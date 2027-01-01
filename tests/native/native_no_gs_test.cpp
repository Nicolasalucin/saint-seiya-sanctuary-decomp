// --renderer=native sin el juego (docs/NATIVE_NO_GS.md): paquetes inventados que entran por donde entran los del juego.
//   1. ZERO GS: con native encendido nada llega al emulador del GS (gs_calls, gs_draws y gs_passes en 0); si algo lo toca, se cuenta como error y con SS_NATIVE_STRICT=1 corta.
//   2. El lector: materiales, texturas de 32, 24, 16, 8 y 4 bits con paleta, capas, tiras, una sola conversión por textura, y lo desconocido afuera y contado.
//   3. Los triángulos que se salen de la pantalla ancha del juego, cortados donde los corta él.
//   4. Los cuadros intermedios: cámara, huesos, saltos y cortes.
//   5. Los mods: un .png se reconoce por lo que mandó el juego, se ve en lugar del original y va a la placa una sola vez; sus mapas (_m, _r, _e), solo con
//      los gráficos mejorados; shaders/blit.wgsl, con placa, con el bloque de números de siempre y con el largo.
#include "check.hpp"

#include "gs/backend.hpp"
#include "gs/gif.hpp"
#include "gs/gs.hpp"
#include "gs/sheen.hpp"
#include "mods/image.hpp"
#include "native/card.hpp"
#include "native/cosmo.hpp"
#include "native/crowd.hpp"
#include "native/cut.hpp"
#include "native/guard.hpp"
#include "native/looks.hpp"
#include "native/material.hpp"
#include "native/mods.hpp"
#include "native/pose.hpp"
#include "native/scene.hpp"
#include "native/tween.hpp"
#include "pace_time.hpp"
#include "ps2/netplay.hpp"
#include "ps2/os.hpp"
#include "ps2/pace.hpp"
#include "ps2/texture_mods.hpp"

#include <bit>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <memory>
#include <random>
#include <string>
#include <thread>
#include <tuple>
#include <vector>

using namespace ps2;
using namespace ps2::native;
using scene::Picture;

namespace {

// ---- una lista de dibujo inventada
struct List {
    std::vector<std::uint8_t> bytes;
    std::vector<std::pair<std::uint64_t, std::uint64_t>> words;
    void put(std::uint64_t a, std::uint64_t b) {
        const std::size_t at = bytes.size();
        bytes.resize(at + 16);
        std::memcpy(&bytes[at], &a, 8), std::memcpy(&bytes[at + 8], &b, 8);
    }
    void reg(std::uint64_t number, std::uint64_t value) { words.emplace_back(value, number); }
    void close() {  // lo juntado, como un paquete de registros
        if (words.empty()) return;
        put(words.size() | 1ull << 15 | 1ull << 60, 0xE);
        for (const auto &[v, n] : words) put(v, n);
        words.clear();
    }
    void image(std::uint32_t place, std::uint32_t row, std::uint32_t format, std::uint32_t w, std::uint32_t h, std::vector<std::uint8_t> data, std::uint32_t x = 0, std::uint32_t y = 0) {
        reg(0x50, static_cast<std::uint64_t>(place) << 32 | static_cast<std::uint64_t>(row) << 48 | static_cast<std::uint64_t>(format) << 56);
        reg(0x51, static_cast<std::uint64_t>(x) << 32 | static_cast<std::uint64_t>(y) << 48), reg(0x52, w | static_cast<std::uint64_t>(h) << 32), reg(0x53, 0);
        close();
        data.resize((data.size() + 15) & ~std::size_t{15});
        put(data.size() / 16 | 1ull << 15 | 2ull << 58, 0);
        bytes.insert(bytes.end(), data.begin(), data.end());
    }
    void send(int path = 3) {
        close();
        gif::transfer(path, bytes.data(), static_cast<std::uint32_t>(bytes.size() / 16));
        bytes.clear();
    }
};
constexpr std::uint64_t tex0(std::uint32_t place, std::uint32_t row, std::uint32_t format, std::uint32_t tw, std::uint32_t th, std::uint32_t palette = 0) {
    return place | static_cast<std::uint64_t>(row) << 14 | static_cast<std::uint64_t>(format) << 20 | static_cast<std::uint64_t>(tw) << 26 | static_cast<std::uint64_t>(th) << 30 | 1ull << 34 |
           static_cast<std::uint64_t>(palette) << 37 | 1ull << 61;
}
constexpr std::uint64_t kMix = 0x44, kAdd = 0x48, kSubtract = 0x42;  // A, B, C y D de la mezcla
void start(List &l, std::uint64_t blend = kMix) {
    l.reg(0x4C, 0x80 | 8ull << 16), l.reg(0x4E, 0x180ull | 1ull << 32), l.reg(0x18, 0), l.reg(0x40, 511ull << 16 | 511ull << 48), l.reg(0x47, 0x30000), l.reg(0x42, blend), l.reg(0x3B, 0x80ull << 32);
}
void sprite(List &l, std::uint64_t texture, std::uint32_t x, std::uint32_t y, std::uint32_t w, std::uint32_t h) {
    if (texture) l.reg(0x06, texture);
    l.reg(0x00, 6u | (texture ? 1u << 4 : 0u) | 1u << 6 | 1u << 8), l.reg(0x01, 0x80808080u);
    l.reg(0x03, 0), l.reg(0x05, x * 16u | static_cast<std::uint64_t>(y * 16u) << 16);
    l.reg(0x03, (w * 16u) | static_cast<std::uint64_t>(h * 16u) << 16), l.reg(0x05, (x + w) * 16u | static_cast<std::uint64_t>((y + h) * 16u) << 16);
}
std::uint32_t g_frame = 0;
std::vector<std::unique_ptr<Picture>> show() {  // fin de cuadro: lo que recibe el hilo de dibujo
    gs::DisplayRegs r{};
    r.pmode = 1, r.dispfb[0] = 0x80, r.smode2 = 0;
    scene::picture(++g_frame, &r, sizeof r);
    std::vector<std::unique_ptr<Picture>> out;
    for (std::unique_ptr<Picture> p; scene::next(p, g_frame);) out.push_back(std::move(p));
    return out;
}
std::vector<std::uint8_t> noise(std::size_t n, std::uint32_t seed) {
    std::mt19937 rng(seed);
    std::vector<std::uint8_t> v(n);
    for (auto &b : v) b = static_cast<std::uint8_t>(rng());
    return v;
}
std::uint64_t left_out() { return scene::report().left_out.programs; }

// ---- 2. el lector
void reader() {
    // 32 bits: los mismos pixeles, y un rectángulo de dos triángulos
    const auto image = noise(16 * 16 * 4, 1);
    List l;
    start(l), l.image(0x2800, 1, 0, 16, 16, image), sprite(l, tex0(0x2800, 1, 0, 4, 4), 100, 50, 16, 16), l.send();
    auto p = show();
    CHECK(p.size() == 1 && p[0]->drawings.size() == 1 && p[0]->textures.size() == 1);
    if (p.size() != 1 || p[0]->drawings.empty() || p[0]->textures.empty()) return;
    const scene::Drawing &d = p[0]->drawings[0];
    CHECK(d.texture == p[0]->textures[0].id && p[0]->textures[0].pixels.size() == 256 && !std::memcmp(p[0]->textures[0].pixels.data(), image.data(), image.size()));
    CHECK(d.count == 6 && d.material.blend == Blend::Mix && d.material.factor == Factor::Source && d.group == scene::Group::Screen && p[0]->target == 0);
    float x = 0, y = 0;
    std::memcpy(&x, &p[0]->fresh[0].v[0], 4), std::memcpy(&y, &p[0]->fresh[0].v[1], 4);
    CHECK(x == 100 && y == 50);
    const std::uint32_t id = d.texture;
    // La misma imagen, mandada de nuevo en otro cuadro: ni se convierte ni se sube otra vez
    const std::uint64_t made = scene::report().textures;
    start(l, kAdd), l.image(0x2800, 1, 0, 16, 16, image), sprite(l, tex0(0x2800, 1, 0, 4, 4), 0, 0, 16, 16), l.send();
    p = show();
    CHECK(p.size() == 1 && p[0]->textures.empty() && p[0]->drawings.size() == 1 && p[0]->drawings[0].texture == id && scene::report().textures == made);
    CHECK(p.size() == 1 && p[0]->drawings[0].material.blend == Blend::Add);

    // 8 bits con paleta de 256: cada número, por su color, con los dos bits cambiados de lugar
    const auto numbers = noise(32 * 32, 2), colours = noise(256 * 4, 3);
    start(l, kSubtract), l.image(0x2A00, 1, 0, 16, 16, colours), l.image(0x2900, 2, 0x13, 32, 32, numbers), sprite(l, tex0(0x2900, 2, 0x13, 5, 5, 0x2A00), 0, 0, 32, 32), l.send();
    p = show();
    CHECK(p.size() == 1 && p[0]->textures.size() == 1 && p[0]->drawings[0].material.blend == Blend::Subtract);
    bool same = p.size() == 1 && p[0]->textures.size() == 1;
    for (std::size_t i = 0; same && i < numbers.size(); ++i) {
        const std::uint32_t n = numbers[i], at = (n & 0xE7u) | (n & 8u) << 1 | (n & 16u) >> 1;
        same = !std::memcmp(&p[0]->textures[0].pixels[i], &colours[at * 4], 4);
    }
    CHECK(same);

    // Dos imágenes en el mismo lugar: la chica, encima de la grande (la cara de un luchador)
    const auto big = noise(64 * 64 * 4, 4), small = noise(32 * 32 * 4, 5);
    start(l), l.image(0x2C00, 1, 0, 64, 64, big), l.image(0x2C00, 1, 0, 32, 32, small), sprite(l, tex0(0x2C00, 1, 0, 6, 6), 0, 0, 64, 64), l.send();
    p = show();
    same = p.size() == 1 && p[0]->textures.size() == 1 && p[0]->textures[0].width == 64;
    for (std::size_t v = 0; same && v < 64; ++v)
        for (std::size_t u = 0; same && u < 64; ++u) same = !std::memcmp(&p[0]->textures[0].pixels[v * 64 + u], u < 32 && v < 32 ? &small[(v * 32 + u) * 4] : &big[(v * 64 + u) * 4], 4);
    CHECK(same);

    // Solo una parte de la textura (del pixel 8 al 23 a lo ancho): los límites van con el dibujo, en el tamaño de la imagen
    start(l), l.reg(0x08, 2 | 8ull << 4 | 23ull << 14), sprite(l, tex0(0x2C00, 1, 0, 6, 6), 0, 0, 64, 64), l.reg(0x08, 0), l.send();
    p = show();
    CHECK(p.size() == 1 && p[0]->slots.size() == 1 && (p[0]->slots[0].flags & scene::kPart) && p[0]->slots[0].part[0] == 8.5f / 64 && p[0]->slots[0].part[2] == 23.5f / 64 && p[0]->slots[0].part[1] < -1e6f && p[0]->slots[0].part[3] > 1e6f);

    // 24 y 16 bits: el alfa sale de la palabra que lo dice
    const auto deep = noise(16 * 16 * 3, 6), thin = noise(16 * 16 * 2, 7);
    start(l), l.reg(0x3B, 0x33 | 0x77ull << 32), l.image(0x2E00, 1, 1, 16, 16, deep), sprite(l, tex0(0x2E00, 1, 1, 4, 4), 0, 0, 16, 16), l.image(0x2F00, 1, 2, 16, 16, thin), sprite(l, tex0(0x2F00, 1, 2, 4, 4), 0, 0, 16, 16), l.send();
    p = show();
    CHECK(p.size() == 1 && p[0]->textures.size() == 2);
    if (p.size() == 1 && p[0]->textures.size() == 2) {
        const std::uint32_t a = p[0]->textures[0].pixels[5], c = thin[10] | thin[11] << 8;
        CHECK(a == (deep[15] | deep[16] << 8 | deep[17] << 16 | 0x33u << 24));
        CHECK(p[0]->textures[1].pixels[5] == ((c & 31u) << 3 | (c >> 5 & 31u) << 11 | (c >> 10 & 31u) << 19 | (c >> 15 ? 0x77u : 0x33u) << 24));
    }

    // 4 bits con paleta de 16: dos pixeles por byte, primero el de abajo
    const auto halves = noise(32 * 32 / 2, 8), few = noise(8 * 2 * 4, 9);
    start(l), l.image(0x2A40, 1, 0, 8, 2, few), l.image(0x3000, 1, 0x14, 32, 32, halves), sprite(l, tex0(0x3000, 1, 0x14, 5, 5, 0x2A40), 0, 0, 32, 32), l.send();
    p = show();
    same = p.size() == 1 && p[0]->textures.size() == 1 && p[0]->textures[0].pixels.size() == 32 * 32;
    for (std::size_t i = 0; same && i < 32 * 32; ++i) same = !std::memcmp(&p[0]->textures[0].pixels[i], &few[(halves[i / 2] >> (i % 2 * 4) & 15u) * 4u], 4);
    CHECK(same);

    // Una imagen que llega en tiras (las películas): una sola textura, y la misma cuando llega el cuadro que sigue
    std::uint32_t film = 0;
    for (std::uint32_t turn = 0; turn < 2; ++turn) {
        std::vector<std::vector<std::uint8_t>> strips;
        start(l);
        for (std::uint32_t k = 0; k < 4; ++k) strips.push_back(noise(16 * 32 * 4, 20 + turn * 4 + k)), l.image(0x3200, 1, 0, 16, 32, strips.back(), k * 16);
        sprite(l, tex0(0x3200, 1, 0, 6, 5), 0, 0, 64, 32), l.send();
        p = show();
        same = p.size() == 1 && p[0]->textures.size() == 1 && p[0]->textures[0].width == 64 && p[0]->textures[0].height == 32 && p[0]->drawings.size() == 1 && p[0]->drawings[0].texture == p[0]->textures[0].id;
        for (std::size_t i = 0; same && i < 64 * 32; ++i) same = !std::memcmp(&p[0]->textures[0].pixels[i], &strips[i % 64 / 16][(i / 64 * 16 + i % 16) * 4], 4);
        CHECK(same && (!turn || p[0]->textures[0].id == film));
        if (same) film = p[0]->textures[0].id;
    }

    // Una profundidad de más de 24 bits es la más cercana, no lo que sobra de ella (el título sobre su película)
    const auto box = [&](std::uint32_t colour, std::uint32_t at, std::uint64_t depth) {
        l.reg(0x00, 6u | 1u << 6), l.reg(0x01, colour), l.reg(0x05, at * 16u | depth << 32), l.reg(0x05, (at + 16) * 16u | 16ull * 16 << 16 | depth << 32);
    };
    start(l), box(0x80808080u, 0, 0x1000000), l.send();
    p = show();
    float z = 0;
    if (p.size() == 1 && !p[0]->fresh.empty()) std::memcpy(&z, &p[0]->fresh[0].v[2], 4);
    CHECK(z == 16777215.0f / 16777216.0f);

    // Un alfa mayor que 1 (la barra de cosmo llena, 212 sobre 128) va aparte, y no se junta con otro
    start(l), box(0xD4808080u, 0, 5), l.reg(0x3F, 0), box(0x80808080u, 32, 5), l.send();
    p = show();
    CHECK(p.size() == 1 && p[0]->drawings.size() == 1 && p[0]->drawings[0].over);
    start(l), box(0x80808080u, 0, 5), box(0x40808080u, 32, 5), l.send();
    p = show();
    CHECK(p.size() == 1 && p[0]->drawings.size() == 1 && !p[0]->drawings[0].over);

    // Con prueba de alfa: las que no quedan detrás de la anterior, juntas; una que sí, en otro dibujo
    const std::uint64_t kTexts = 1 | 5u << 1 | 0x80u << 4 | 1u << 12 | 5u << 16;
    start(l), l.reg(0x47, kTexts), box(0x80808080u, 0, 5), box(0x40808080u, 8, 5), box(0x80808080u, 4, 6), l.send();
    p = show();
    CHECK(p.size() == 1 && p[0]->drawings.size() == 1 && p[0]->drawings[0].count == 18 && p[0]->drawings[0].material.pass[0].test == Test::None);
    start(l), l.reg(0x47, kTexts), box(0x80808080u, 0, 6), box(0x40808080u, 8, 5), l.send();
    p = show();
    CHECK(p.size() == 1 && p[0]->drawings.size() == 2);

    // El cuadro usado como su propia textura (lo que se dobla detrás de un golpe): se copia antes de dibujar
    start(l), sprite(l, 0, 0, 0, 16, 16), sprite(l, tex0(0x1000, 8, 0, 9, 9), 0, 0, 64, 64), l.send();
    p = show();
    CHECK(p.size() == 1 && p[0]->copies.size() == 1 && p[0]->steps.size() == 3 && p[0]->steps[1].copy && p[0]->copies[0].width == 512 && p[0]->drawings.back().texture == p[0]->copies[0].texture);
    CHECK(left_out() == 0);

    // Lo que no se conoce queda afuera, contado y con nombre: nadie lo dibuja en su lugar
    start(l), sprite(l, tex0(0x3F00, 1, 0, 4, 4), 0, 0, 16, 16), l.send();
    p = show();
    CHECK((p.empty() || p[0]->drawings.empty()) && left_out() == 1);
    bool named = false;
    for (const auto &[name, times] : scene::report().missing) named = named || (name.find("never sent") != std::string::npos && times == 1);
    CHECK(named);
    start(l, 0x06), sprite(l, 0, 0, 0, 16, 16), l.send();  // una mezcla que no tiene equivalente
    show();
    CHECK(left_out() == 2);

    // Ocho tiras de 64 que tapan todo: la imagen no necesita lo que había antes
    start(l);
    for (std::uint32_t i = 0; i < 8; ++i) {
        l.reg(0x00, 6), l.reg(0x01, 0x80000000u), l.reg(0x05, i * 1024u), l.reg(0x05, (i + 1) * 1024u | 512ull * 16 << 16);
    }
    l.send();
    p = show();
    CHECK(p.size() == 1 && p[0]->whole);
    for (auto &q : p) scene::give_back(std::move(q));
}

void materials() {
    CHECK(material(false, kAdd, 0x30000, 0, 0).blend == Blend::Off);
    const Material fixed = material(true, 0x68 | 0x40ull << 32, 0x30000, 0, 0);
    CHECK(fixed.blend == Blend::Add && fixed.factor == Factor::Fixed && fixed.fixed == 0x40);
    // La prueba de alfa que, si falla, igual escribe el color: dos pasadas
    const Material two = material(true, kMix, 1 | 6u << 1 | 0x20u << 4 | 1u << 12 | 5u << 16, 0, 0);
    CHECK(two.passes == 2 && two.pass[0].test == Test::Pass && two.pass[0].depth_write && two.pass[1].test == Test::Fail && !two.pass[1].depth_write && two.reference == 0x20 && two.depth == Depth::NearerOrSame);
    CHECK(material(true, kMix, 0x30000, 0xFFFFFFFFull << 32, 1ull << 32).passes == 0);   // no escribe nada
    // Lo mismo para formas en orden: primero todo el color, después la profundidad de lo que pasa. Si lo que falla no escribe el alfa, no se puede
    Material flat = two, partial = material(true, kMix, 1 | 6u << 1 | 0x20u << 4 | 3u << 12 | 5u << 16, 0, 0);
    CHECK(colours_first(flat) && flat.passes == 2 && flat.pass[0].test == Test::None && flat.pass[0].rgb && !flat.pass[0].depth_write && flat.pass[1].test == Test::Pass && flat.pass[1].depth_write && !flat.pass[1].rgb && !flat.pass[1].alpha);
    CHECK(!colours_first(partial));
    // Suma una sola vez por lugar: el juego lo pide con la prueba del alfa del cuadro
    CHECK(material(true, kAdd, 0x30000 | 3u << 14, 0, 0).once && !material(true, kAdd, 0x30000, 0, 0).once && !material(true, kAdd, 0x30000 | 3u << 14, 0, 0).missing);
    CHECK(material(true, 0x06, 0x30000, 0, 0).missing && !material(true, kMix, 0x30000, 0, 0).missing);
    std::vector<std::uint16_t> t;
    const std::uint8_t skip[6] = {1, 1, 0, 0, 1, 0};
    strip_triangles(skip, 6, t);
    CHECK((t == std::vector<std::uint16_t>{0, 1, 2, 2, 1, 3, 4, 3, 5}));
}

// Una superficie de la que se conocen los alfas, más simple, deja lo mismo que la entera para cada uno de ellos
void known_alphas() {
    struct Left { int colour, alpha, depth; bool operator==(const Left &) const = default; };  // qué queda: 0 lo de antes; colour: 1 mezclado, 2 el nuevo entero
    const auto run = [](const Material &m, int a) {
        Left left{};
        for (std::uint8_t k = 0; k < m.passes; ++k) {
            const Pass &p = m.pass[k];
            const int r = m.reference;
            const bool says[] = {false, true, a < r, a <= r, a == r, a >= r, a > r, a != r};
            if (p.test != Test::None && says[m.compare] != (p.test == Test::Pass)) continue;
            const bool full = m.blend == Blend::Off || (m.blend == Blend::Mix && m.factor == Factor::Source && a >= 127), none = m.blend != Blend::Off && m.factor == Factor::Source && a == 0;
            if (p.rgb && !none) left.colour = full ? 2 : 1;
            left.alpha |= p.alpha, left.depth |= p.depth_write;
        }
        return left;
    };
    std::mt19937 rng(7);
    const auto r = [&](std::uint32_t n) { return static_cast<std::uint32_t>(rng() % n); };
    int same = 0, fewer = 0;
    for (int n = 0; n < 20000; ++n) {
        constexpr std::uint64_t kBlends[] = {kMix, kAdd, kSubtract, 0x54, 0x68 | 0x40ull << 32};
        const Material m = material(r(4) != 0, kBlends[r(5)], r(2) | r(8) << 1 | r(130) << 4 | r(4) << 12 | 1u << 16 | r(4) << 17, r(3) ? 0 : 0xFF000000ull << 32, static_cast<std::uint64_t>(r(2)) << 32);
        const int a = static_cast<int>(r(129)), b = r(2) ? a : a + static_cast<int>(r(static_cast<std::uint32_t>(129 - a)));
        const Material s = settled(m, a, b);
        bool good = s.passes <= m.passes;
        for (int k = a; k <= b; ++k) good = good && run(m, k) == run(s, k);
        same += good, fewer += s.passes < m.passes;
    }
    CHECK(same == 20000 && fewer > 1000);
    const Material solid = settled(material(true, kMix, 0x50000, 0, 0), 127, 128);
    CHECK(solid.blend == Blend::Off && covers(solid) && !covers(material(true, kMix, 0x50000, 0, 0)) && !covers(settled(material(true, kMix, 0x50000, 0, 0), 100, 128)) && !covers(material(false, 0, 0x30000, 0, 0)));
    // El color medio de una textura: ocho lugares repartidos
    std::vector<std::uint32_t> gold(32 * 16, 0x804080FFu);
    const auto mean = mean_of(gold.data(), 32, 16);
    CHECK(std::abs(mean[0] - 1.0f) < 1e-5f && std::abs(mean[1] - 128 / 255.0f) < 1e-5f && std::abs(mean[2] - 64 / 255.0f) < 1e-5f);
}

// El primer dibujo de una pelea borra el cuadro entero: la placa lo hace sola al empezar. Si no lo tapa todo, queda como un dibujo más
void wipes() {
    const auto drawn = [](std::uint32_t height, std::uint32_t strips) {
        List l;
        start(l), l.reg(0x4E, 0x180);
        for (std::uint32_t k = 0; k < strips; ++k) l.reg(0x00, 6), l.reg(0x01, 0x80604020u), l.reg(0x05, static_cast<std::uint64_t>(k * 64 * 16) | 5ull << 32), l.reg(0x05, static_cast<std::uint64_t>((k + 1) * 64 * 16) | static_cast<std::uint64_t>(height * 16) << 16 | 5ull << 32);
        sprite(l, 0, 10, 10, 20, 20), l.send();
        return show();
    };
    auto p = drawn(512, 8);
    CHECK(p.size() == 1 && p[0]->wiped && p[0]->steps.size() == 1 && std::abs(p[0]->wipe[0] - 0x20 / 255.0f) < 1e-5f && std::abs(p[0]->wipe[2] - 0x60 / 255.0f) < 1e-5f && p[0]->wipe[3] == 1.0f);
    p = drawn(512, 7);
    CHECK(p.size() == 1 && !p[0]->wiped);
    p = drawn(300, 8);
    CHECK(p.size() == 1 && !p[0]->wiped);
}

// Los filtros de la pantalla salen de los de siempre cambiando de dónde leen: si aquellos cambian y el cambio no encuentra su lugar, quedan vacíos
void looks() {
    const std::string kept = blit_of_picture("a\nvar<storage, read> pixels: array<u32>;\nb return unpack4x8unorm(pixels[base + cy * blit.width + cx]); c");
    CHECK(kept.find("texture_2d<f32>") != std::string::npos && kept.find("textureLoad(pixels") != std::string::npos && kept.find("unpack4x8unorm") == std::string::npos);
    CHECK(blit_of_picture("otra cosa").empty());
    for (const bool asked : {false, true}) {
        const std::string light = graded_blit(kPhoneBlit, "TOQUE", asked);
        CHECK(light.find("fn shown(in: VertexOut) -> vec4<f32> {") != std::string::npos && light.find("TOQUE") != std::string::npos && light.find(asked ? "ASKED = true" : "ASKED = false") != std::string::npos);
    }
    CHECK(graded_blit("otra cosa", "TOQUE", true).empty());
}

// Paquetes al azar, con etiquetas válidas y datos cualesquiera: no se cae, no toca el GS y lo que no entiende lo cuenta
void any_packet() {
    std::mt19937 rng(20261230);
    const auto r = [&](std::uint32_t n) { return static_cast<std::uint32_t>(rng() % n); };
    constexpr std::uint32_t kFormats[] = {0, 1, 2, 0x0A, 0x13, 0x14, 0x1B, 0x30};
    std::uint64_t pictures = 0;
    for (int frame = 0; frame < 400; ++frame) {
        List l;
        start(l, r(4) ? kMix : r(256));
        for (std::uint32_t k = 2 + r(12); k; --k) {
            const std::uint32_t format = kFormats[r(8)], w = 8u << r(5), h = 8u << r(5), place = 0x2800 + r(40) * 32;
            switch (r(5)) {
            case 0: l.image(place, 1 + r(4), format, w, h, noise(r(3) ? w * h * 4 : r(4096), rng())); break;
            case 1: l.image(place, 1, 0, 16, 16, noise(1024, rng())); break;
            case 2: sprite(l, tex0(place, 1 + r(4), format, r(11), r(11), 0x2800 + r(40) * 32), r(512), r(512), 1 + r(300), 1 + r(300)); break;
            case 3: l.reg(r(0x64), static_cast<std::uint64_t>(rng()) << 32 | rng()); break;
            default:
                l.reg(0x00, r(0x800));
                for (std::uint32_t v = r(9); v; --v) l.reg(0x02, static_cast<std::uint64_t>(rng()) << 32 | rng()), l.reg(4 + r(2), static_cast<std::uint64_t>(rng()) << 32 | rng());
            }
        }
        l.send(2 + static_cast<int>(r(2)));
        for (auto &p : show()) {
            ++pictures;
            bool inside = true;
            for (const scene::Drawing &d : p->drawings) inside = inside && d.first + d.count <= p->corners.size() && d.box[2] <= 512 && d.box[3] <= 512;  // una caja vacía no se dibuja (card.cpp)
            for (const std::uint32_t c : p->corners) inside = inside && c >> 16 < p->slots.size();
            for (const scene::NewTexture &t : p->textures) inside = inside && (t.pixels.empty() || t.pixels.size() == std::size_t{t.width} * t.height);
            CHECK(inside);
            scene::give_back(std::move(p));
        }
    }
    CHECK(pictures > 100);
}

// ---- 3. el borde de la pantalla ancha del juego
void edges() {
    using scene::Word4;
    const Mat4 clip = {Vec4{1, 0, 0, 0}, Vec4{0, 1, 0, 0}, Vec4{0, 0, 1, 1}, Vec4{0, 0, -2, 0}};  // mira hacia z; el borde cercano queda en z = 1
    struct Place { float x, y, z; };
    // Un piso enorme que pasa por debajo de la cámara, uno chico a la vista, uno detrás y uno a un costado
    const std::vector<Place> places = {{-50, -1, -10}, {50, -1, -10}, {0, -1, 100}, {0, 0, 5}, {1, 0, 5}, {0, 1, 5}, {0, 0, -5}, {1, 0, -5}, {0, 1, -5}, {90, 0, 5}, {91, 0, 5}, {90, 1, 5}};
    const std::vector<std::uint16_t> triangles = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11};
    const auto bits = [](float x, float y, float z, float w) { return Word4{{std::bit_cast<std::uint32_t>(x), std::bit_cast<std::uint32_t>(y), std::bit_cast<std::uint32_t>(z), std::bit_cast<std::uint32_t>(w)}}; };
    const auto model = [&](std::vector<Word4> &out) {
        for (const Place &p : places) out.push_back(bits(p.x, p.y, p.z, 0)), out.push_back(bits(2 * p.x + 1, p.z - p.x, 7, p.z));  // un color que sale de la posición
    };
    scene::Cutter cutter;
    CHECK(cutter.look(clip, static_cast<std::uint32_t>(places.size()), [&](std::uint32_t i) { return places[i]; }));
    cutter.cut(triangles, 2, model);
    CHECK((cutter.whole == std::vector<std::uint16_t>{3, 4, 5}) && !cutter.fans.empty() && cutter.fans.size() % 3 == 0);
    const auto real = [&](std::size_t corner, std::size_t word, std::size_t k) { return std::bit_cast<float>(cutter.list[corner * 2 + word].v[k]); };
    bool good = true;
    for (std::size_t i = 0; i < cutter.list.size() / 2; ++i) {  // cada punta nueva: en el piso, adentro y con el color de su lugar
        const float x = real(i, 0, 0), y = real(i, 0, 1), z = real(i, 0, 2), e = 1e-3f * (1 + std::abs(z));
        good = good && std::abs(y + 1) < e && z > 1 - e && std::abs(x) <= z + e && std::abs(real(i, 1, 0) - (2 * x + 1)) < 4 * e && std::abs(real(i, 1, 1) - (z - x)) < 4 * e && std::abs(real(i, 1, 2) - 7) < e;
    }
    CHECK(good);
    // Los pedazos tapan lo que se ve del piso, ni más ni menos
    std::mt19937 rng(5);
    std::uniform_real_distribution<float> any(0, 1);
    int wrong = 0, seen = 0;
    for (int n = 0; n < 20000; ++n) {
        float u = any(rng), v = any(rng);
        if (u + v > 1) u = 1 - u, v = 1 - v;
        const float x = -50 + 100 * u + 50 * v, z = -10 + 110 * v, inside = std::min(z - 1, z - std::abs(x));
        if (std::abs(inside) < 0.05f) continue;
        int covers = 0;
        for (std::size_t t = 0; t < cutter.fans.size(); t += 3) {
            float side[3];
            for (std::size_t k = 0; k < 3; ++k) {
                const std::size_t a = cutter.fans[t + k], b = cutter.fans[t + (k + 1) % 3];
                side[k] = (real(b, 0, 0) - real(a, 0, 0)) * (z - real(a, 0, 2)) - (real(b, 0, 2) - real(a, 0, 2)) * (x - real(a, 0, 0));
            }
            covers += (side[0] > 0 && side[1] > 0 && side[2] > 0) || (side[0] < 0 && side[1] < 0 && side[2] < 0);
        }
        seen += inside > 0, wrong += covers != (inside > 0 ? 1 : 0);
    }
    CHECK(seen > 1000 && wrong < 5);
    // Todo a la vista: no hay nada para cortar. Todo de un mismo lado: no queda nada
    CHECK(!cutter.look(clip, 3, [&](std::uint32_t i) { return places[3 + i]; }));
    CHECK(cutter.look(clip, 3, [&](std::uint32_t i) { return places[9 + i]; }));
    cutter.cut({0, 1, 2}, 2, model);
    CHECK(cutter.whole.empty() && cutter.fans.empty());
}

// ---- 4. los cuadros intermedios
Mat4 turn(float degrees, float x, float y, float z) {  // alrededor del eje y, con las filas como las guarda el juego
    const float a = degrees * 3.14159265f / 180, c = std::cos(a), s = std::sin(a);
    return {Vec4{c, 0, -s, 0}, Vec4{0, 1, 0, 0}, Vec4{s, 0, c, 0}, Vec4{x, y, z, 1}};
}
bool close_to(const Mat4 &a, const Mat4 &b, float by = 1e-3f) {
    for (std::size_t i = 0; i < 4; ++i)
        if (std::abs(a[i].x - b[i].x) > by || std::abs(a[i].y - b[i].y) > by || std::abs(a[i].z - b[i].z) > by || std::abs(a[i].w - b[i].w) > by) return false;
    return true;
}
constexpr std::uint32_t kBones = 51;
Picture take(const Mat4 &eye, const std::vector<Mat4> &bones, std::uint64_t mesh = 77) {
    Picture p;
    p.drawn = p.whole = p.scene = true;
    const auto put = [&](const Mat4 &m) { p.values.insert(p.values.end(), m.begin(), m.end()); };
    const Mat4 view = undo(eye), lens = {Vec4{1.2f, 0, 0, 0}, Vec4{0, 1.6f, 0, 0}, Vec4{0, 0, 1, 1}, Vec4{0, 0, -1, 0}};
    p.cameras = {0};
    put(view), put(lens), put(times(view, lens));
    scene::Slot s;
    s.camera = 0, s.world = 12;
    p.slots = {s};
    for (const Mat4 &m : bones) put(m);
    p.windows = {{12, static_cast<std::uint32_t>(bones.size())}};
    p.parts = {{mesh, 0, 0}};
    return p;
}
Mat4 at(const std::vector<Vec4> &v, std::size_t i) {
    Mat4 m;
    std::memcpy(&m, &v[i], 64);
    return m;
}

void between_pictures() {
    std::vector<Mat4> a, b, half;
    for (std::uint32_t i = 0; i < kBones; ++i) {
        const auto f = static_cast<float>(i);
        a.push_back(turn(f, f, 10, 0)), b.push_back(turn(f + 40, f + 2, 12, 1)), half.push_back(turn(f + 20, f + 1, 11, 0.5f));
    }
    const Picture before = take(turn(0, 0, 50, 200), a), after = take(turn(10, 6, 50, 200), b);
    Tween t;
    CHECK(t.prepare(before, after) && t.found.matched == 1 && t.found.bones == kBones && t.found.cameras == 1 && !t.found.cut);
    std::vector<Vec4> v;
    t.at(0, v);
    bool start = close_to(at(v, 0), at(before.values, 0)), end = true, middle = true;
    for (std::uint32_t i = 0; i < kBones; ++i) start = start && close_to(at(v, 12 + i * 4), a[i]);
    t.at(1, v);
    for (std::uint32_t i = 0; i < kBones; ++i) end = end && close_to(at(v, 12 + i * 4), b[i]);
    end = end && close_to(at(v, 0), at(after.values, 0)) && close_to(at(v, 8), at(after.values, 8));
    t.at(0.5f, v);
    for (std::uint32_t i = 0; i < kBones; ++i) middle = middle && close_to(at(v, 12 + i * 4), half[i]);  // el giro va por el arco: el hueso no se achica
    CHECK(start && end && middle);
    CHECK(close_to(undo(at(v, 0)), turn(5, 3, 50, 200), 2e-2f));                       // la cámara, por donde está el ojo
    CHECK(close_to(at(v, 8), times(at(v, 0), at(v, 4)), 1e-3f));                       // y las tres matrices siguen de acuerdo

    // Un modelo que llega con la cámara ya puesta: se la puede sacar
    const Mat4 lens = {Vec4{550, 0, 0, 0}, Vec4{0, 788, 0, 0}, Vec4{2048, 2048, -254, 1}, Vec4{0, 0, 16777468, 0}}, seen = times(turn(10, 6, 50, 200), lens);
    CHECK(close_to(without(times(half[3], seen), seen), half[3], 1e-3f));

    // Cortes: la cámara gira o se va lejos
    CHECK(!t.prepare(before, take(turn(25, 0, 50, 200), b)) && t.found.cut);
    CHECK(!t.prepare(before, take(turn(0, 0, 50, 280), b)) && t.found.cut);
    // Un hueso que aparece en otro lado no cruza la pantalla: queda donde lo dibuja el juego. El resto sigue
    auto far = b;
    far[7] = turn(47, 500, 12, 1);
    const Picture jumps = take(turn(10, 6, 50, 200), far);
    CHECK(t.prepare(before, jumps) && t.found.jumped == 1 && t.found.bones == kBones - 1);
    t.at(0.5f, v);
    CHECK(close_to(at(v, 12 + 7 * 4), far[7]) && close_to(at(v, 12 + 8 * 4), half[8]));
    // Otro modelo no es el mismo que se movió; sin cámara en común no hay camino
    CHECK(!t.prepare(before, take(turn(10, 6, 50, 200), b, 78)));
    // Un estado que se cargó o una pantalla sin modelos: nada para mezclar
    Picture flat = take(turn(0, 0, 50, 200), a);
    flat.scene = false;
    CHECK(!t.prepare(flat, after) && !t.prepare(before, flat));
}

// ---- 5. los mods
namespace fs = std::filesystem;
struct Folder {  // una carpeta de prueba, que se borra al terminar
    fs::path at = fs::temp_directory_path() / ("native_mods_" + std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
    Folder() { fs::create_directories(at); }
    ~Folder() {
        std::error_code error;
        fs::remove_all(at, error);
    }
    std::string file(const std::string &name, const void *data, std::size_t size) const {
        std::ofstream(at / name, std::ios::binary).write(static_cast<const char *>(data), static_cast<std::streamsize>(size));
        const auto text = (at / name).u8string();
        return {text.begin(), text.end()};
    }
    std::string png(const std::string &name, std::vector<std::uint8_t> rgba, std::uint32_t w, std::uint32_t h) const {
        for (std::size_t i = 3; i < rgba.size(); i += 4) rgba[i] = 255;
        const auto bytes = ::mods::png(rgba, w, h);
        return file(name, bytes.data(), bytes.size());
    }
};
const auto kPlain = noise(16 * 16 * 4, 60), kNumbers = noise(32 * 32, 61), kColours = noise(256 * 4, 62), kOtherColours = noise(256 * 4, 63), kHalves = noise(32 * 16 / 2, 64), kFew = noise(8 * 2 * 4, 65),
           kBad = noise(16 * 16 * 4, 66), kBare = noise(16 * 16 * 4, 67), kLight = noise(32 * 32 * 4, 68), kRough = noise(16 * 16 * 4, 69);
std::vector<std::uint32_t> as_sent(const std::vector<std::uint8_t> &colours) {  // los colores en el orden de los números, como los tiene el archivo del juego
    std::vector<std::uint32_t> out(colours.size() / 4);
    for (std::uint32_t n = 0; n < out.size(); ++n) std::memcpy(&out[n], &colours[(out.size() == 256 ? (n & 0xE7u) | (n & 8u) << 1 | (n & 16u) >> 1 : n) * 4], 4);
    return out;
}
void give_mods(const Folder &dir) {  // antes que nada: native mira la lista una sola vez
    const auto one = [&](const std::string &file, std::uint32_t kind, std::uint32_t w, std::uint32_t h, std::uint32_t times, const std::vector<std::uint8_t> &texels, const std::vector<std::uint8_t> &colours) {
        const std::vector<std::uint32_t> c = as_sent(colours);
        return texture_mods::Picture{file, kind, w, h, w * times, h * times, texture_mods::bytes(texels.data(), texels.size()), c.empty() ? 0 : texture_mods::bytes(c.data(), c.size() * 4)};
    };
    // La primera trae además metal en su mitad derecha (la izquierda, transparente) y luz propia; la última, solo la aspereza, sobre la imagen del juego
    std::vector<std::uint8_t> half(32 * 32 * 4, 200);
    for (std::size_t i = 0; i < 32 * 32; ++i) half[i * 4 + 3] = i % 32 < 16 ? 0 : 255;
    const auto half_metal = ::mods::png(half, 32, 32);
    texture_mods::Picture lit = one(dir.png("color.png", noise(32 * 32 * 4, 70), 32, 32), 0x00, 16, 16, 2, kPlain, {}), bare = one("", 0x00, 16, 16, 0, kBare, {});
    lit.maps[0] = {dir.file("color_m.png", half_metal.data(), half_metal.size()), 32, 32}, lit.maps[2] = {dir.png("color_e.png", kLight, 32, 32), 32, 32};
    bare.maps[1] = {dir.png("sola_r.png", kRough, 16, 16), 16, 16};
    texture_mods::set({lit, one(dir.png("ocho.png", noise(32 * 32 * 4, 71), 32, 32), 0x13, 32, 32, 1, kNumbers, kColours),
                       one(dir.png("cuatro.png", noise(128 * 64 * 4, 72), 128, 64), 0x14, 32, 16, 4, kHalves, kFew), one(dir.file("rota.png", "no es un png", 12), 0x00, 16, 16, 1, kBad, {}),
                       one(dir.png("otra_pantalla.png", noise(16 * 16 * 4, 73), 16, 16), 0x00, 16, 16, 1, noise(16 * 16 * 4, 74), {}), bare});
}
std::vector<std::unique_ptr<Picture>> one_sprite(const std::vector<std::uint8_t> &texels) {
    List l;
    start(l), l.image(0x3500, 1, 0, 16, 16, texels), sprite(l, tex0(0x3500, 1, 0, 4, 4), 0, 0, 16, 16), l.send();
    return show();
}
// Proceso hijo, con los gráficos mejorados: los mapas van en una textura de capas al lado de la imagen; una sola vez y sin tocar el GS
int maps_of_a_mod() {
    const Folder dir;
    give_mods(dir);
    if (!gs::backend::choose("native") || !gs::armor_sheen()) return 2;
    std::vector<std::uint32_t> metal_and_light(32 * 32 * 2), rough(16 * 16);
    for (std::size_t i = 0; i < 32 * 32; ++i) metal_and_light[i] = i % 32 < 16 ? 0u : 0xFF0000C8u, metal_and_light[32 * 32 + i] = 0xFF000000u | kLight[i * 4] | kLight[i * 4 + 1] << 8 | kLight[i * 4 + 2] << 16;
    for (std::size_t i = 0; i < 16 * 16; ++i) rough[i] = 0x00FF0000u | kRough[i * 4] << 8;
    const auto wait_for = [&](const std::vector<std::uint8_t> &texels, std::uint32_t side, std::uint32_t layers, const std::vector<std::uint32_t> &expected) {
        const auto limit = std::chrono::steady_clock::now() + std::chrono::seconds(10);
        while (std::chrono::steady_clock::now() < limit) {
            const auto p = one_sprite(texels);
            if (p.size() != 1 || p[0]->drawings.size() != 1 || !p[0]->drawings[0].texture) return 0u;  // nunca un hueco
            if (const std::uint32_t maps = p[0]->drawings[0].maps)
                for (const scene::NewTexture &t : p[0]->textures)
                    if (t.id == maps) return t.width == side && t.height == side && t.layers == layers && t.pixels == expected ? maps : 0u;
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
        }
        return 0u;
    };
    const std::uint32_t first = wait_for(kPlain, 32, 2, metal_and_light), second = wait_for(kBare, 16, 1, rough);
    if (!first || !second || first == second) return 3;
    for (int i = 0; i < 20; ++i)
        for (const auto &[texels, maps] : {std::pair{&kPlain, first}, std::pair{&kBare, second}}) {
            const auto p = one_sprite(*texels);
            if (p.size() != 1 || p[0]->drawings.size() != 1 || p[0]->drawings[0].maps != maps || !p[0]->textures.empty()) return 4;
        }
    if (const auto p = one_sprite(noise(16 * 16 * 4, 75)); p.size() != 1 || p[0]->drawings[0].maps) return 5;  // la que no tiene mapas no los hereda
    const GsCounts n = gs_counts();
    return native::mods::numbers().maps == 2 && !n.calls && !n.draws && !n.passes && !n.errors ? 0 : 6;
}
void pictures_of_a_mod(const Folder &dir) {
    CHECK(native::mods::any() && native::mods::numbers().pictures == 6);
    struct Case {
        const char *file;
        std::uint32_t format, w, h, times;
        const std::vector<std::uint8_t> *texels, *colours;
        std::uint32_t id;
    } cases[] = {{"color.png", 0x00, 16, 16, 2, &kPlain, nullptr, 0}, {"ocho.png", 0x13, 32, 32, 1, &kNumbers, &kColours, 0}, {"cuatro.png", 0x14, 32, 16, 4, &kHalves, &kFew, 0}};
    List l;
    const auto draw = [&](const Case &c, const std::vector<std::uint8_t> *colours) {  // el juego la manda entera en cada cuadro
        const auto across = static_cast<std::uint32_t>(std::bit_width(c.w - 1)), down = static_cast<std::uint32_t>(std::bit_width(c.h - 1));
        start(l);
        if (colours) l.image(0x3400, 1, 0, colours->size() == 64 ? 8 : 16, colours->size() == 64 ? 2 : 16, *colours);
        l.image(0x3500, 1, c.format, c.w, c.h, *c.texels), sprite(l, tex0(0x3500, 1, c.format, across, down, colours ? 0x3400 : 0), 0, 0, c.w, c.h), l.send();
        return show();
    };
    for (Case &c : cases) {
        std::uint32_t w = 0, h = 0, original = 0;
        std::vector<std::uint32_t> png;
        std::string why;
        CHECK(texture_mods::load_png((dir.at / c.file).string(), w, h, png, why) && w == c.w * c.times && h == c.h * c.times);
        bool always = true, right = false;
        const auto limit = std::chrono::steady_clock::now() + std::chrono::seconds(10);
        while (always && !c.id && std::chrono::steady_clock::now() < limit) {  // mientras se lee en otro hilo, el original; nunca un hueco
            const auto p = draw(c, c.colours);
            always = p.size() == 1 && p[0]->drawings.size() == 1 && p[0]->drawings[0].texture;
            if (!always) break;
            const std::uint32_t now = p[0]->drawings[0].texture;
            for (const scene::NewTexture &t : p[0]->textures)
                if (t.id == now && t.width == w && t.height == h && t.pixels == png) c.id = now, right = true;
            if (!c.id && !original) original = now;
            if (!c.id) always = now == original, std::this_thread::sleep_for(std::chrono::milliseconds(1));
        }
        CHECK(always && right);
    }
    // Puestas: en 50 cuadros más, con el juego mandando el original cada vez, no se convierte ni se sube nada
    const std::uint64_t sent = native::mods::numbers().sent, made = scene::report().textures;
    CHECK(sent == 3);
    bool still = true;
    for (int i = 0; i < 50; ++i)
        for (const Case &c : cases) {
            const auto p = draw(c, c.colours);
            still = still && p.size() == 1 && p[0]->textures.empty() && p[0]->drawings.size() == 1 && p[0]->drawings[0].texture == c.id;
        }
    CHECK(still && native::mods::numbers().sent == sent && scene::report().textures == made);
    // Los mismos números con otros colores son otra imagen (el segundo traje de un luchador): el original
    auto p = draw(cases[1], &kOtherColours);
    CHECK(p.size() == 1 && p[0]->drawings.size() == 1 && p[0]->drawings[0].texture != cases[1].id);
    // Solo una parte: el límite cae en el medio del último pixel de la imagen del mod, que es 2 veces más fina
    start(l), l.reg(0x08, 2 | 4ull << 4 | 11ull << 14), l.image(0x3500, 1, 0, 16, 16, kPlain), sprite(l, tex0(0x3500, 1, 0, 4, 4), 0, 0, 16, 16), l.reg(0x08, 0), l.send();
    p = show();
    CHECK(p.size() == 1 && p[0]->slots.size() == 1 && p[0]->slots[0].part[0] == 4.25f / 16 && p[0]->slots[0].part[2] == 11.75f / 16);
    // Una que no se puede leer: queda el original, y se cuenta una vez
    const Case bad{"rota.png", 0x00, 16, 16, 1, &kBad, nullptr, 0};
    bool there = true;
    const auto limit = std::chrono::steady_clock::now() + std::chrono::seconds(10);
    while (there && !native::mods::numbers().broken && std::chrono::steady_clock::now() < limit) p = draw(bad, nullptr), there = p.size() == 1 && p[0]->drawings.size() == 1, std::this_thread::sleep_for(std::chrono::milliseconds(1));
    for (int i = 0; i < 3; ++i) p = draw(bad, nullptr), there = there && p.size() == 1 && p[0]->drawings.size() == 1 && p[0]->drawings[0].texture;
    const native::mods::Numbers n = native::mods::numbers();
    CHECK(there && n.broken == 1 && n.sent == 3 && n.matched == 4);  // la de otra pantalla ni se pidió
    // Sin los gráficos mejorados ningún mapa se lee ni se manda, y la que solo trae mapas se ve como la del juego
    bool plain = !gs::armor_sheen();
    for (int i = 0; i < 30; ++i)
        for (const auto *texels : {&kPlain, &kBare}) {
            p = one_sprite(*texels);
            plain = plain && p.size() == 1 && p[0]->drawings.size() == 1 && p[0]->drawings[0].texture && !p[0]->drawings[0].maps;
        }
    CHECK(plain && native::mods::numbers().maps == 0 && native::mods::numbers().mapped == 0 && native::mods::numbers().sent == 3);
}
// Proceso hijo: el último paso, con el sombreador de un mod en PS2_BLIT_SHADER o sin él. 77: no hay placa
constexpr char kInverse[] = R"(
struct Blit { width: u32, height: u32, current: u32, previous: u32, blend: u32, out_width: u32, out_height: u32, options: u32 }
@group(0) @binding(0) var<storage, read> pixels: array<u32>;
@group(0) @binding(1) var<uniform> blit: Blit;
struct Out { @builtin(position) at: vec4<f32>, @location(0) uv: vec2<f32> }
@vertex fn vs(@builtin(vertex_index) i: u32) -> Out {
    let p = vec2<f32>(f32((i << 1u) & 2u), f32(i & 2u));
    return Out(vec4<f32>(p * 2.0 - 1.0, 0.0, 1.0), vec2<f32>(p.x, 1.0 - p.y));
}
@fragment fn fs(o: Out) -> @location(0) vec4<f32> {
    let at = vec2<u32>(o.uv * vec2<f32>(f32(blit.width), f32(blit.height)));
    return vec4<f32>(1.0 - unpack4x8unorm(pixels[blit.current + at.y * blit.width + at.x]).rgb, 1.0);
}
)";
// El bloque largo (docs/NATIVE_MODS_GUIDE.md): lo que pide un mod en "parametros" y si están puestos los gráficos mejorados
constexpr char kLong[] = R"(
struct Blit {
    width: u32, height: u32, current: u32, previous: u32, blend: u32, out_width: u32, out_height: u32, options: u32,
    time: f32, improved: f32, attack: f32, impact: f32,
    tint: vec4<f32>, stage: vec4<f32>, user: vec4<f32>, look: vec4<f32>, fight: vec4<f32>,
}
@group(0) @binding(0) var<storage, read> pixels: array<u32>;
@group(0) @binding(1) var<uniform> blit: Blit;
@vertex fn vs(@builtin(vertex_index) i: u32) -> @builtin(position) vec4<f32> {
    return vec4<f32>(vec2<f32>(f32((i << 1u) & 2u), f32(i & 2u)) * 2.0 - 1.0, 0.0, 1.0);
}
@fragment fn fs() -> @location(0) vec4<f32> {
    let still = blit.attack == 0.0 && blit.impact == 0.0 && blit.width == blit.out_width && pixels[blit.current] <= 0xFFFFFFFFu;
    return select(vec4<f32>(0.0), vec4<f32>(blit.user.xy, blit.user.z + 0.2 * blit.improved, 1.0), still);
}
)";
int last_step(const std::string &what) {
    native::g_on = true;
    if (what == "long" && (os::env("PS2_ARMOR_SHEEN") == "1") != (gs::armor_sheen() != 0)) return 6;
    if (!native::card::open(1)) return 77;
    List l;
    start(l), l.image(0x2800, 4, 0, 256, 224, noise(256 * 224 * 4, 80)), sprite(l, tex0(0x2800, 4, 0, 8, 8), 0, 0, 256, 224), l.send();
    const auto p = show();
    if (p.size() != 1) return 2;
    native::card::take(*p[0]), native::card::draw(*p[0]);
    std::vector<std::uint32_t> picture, window;
    std::uint32_t w = 0, h = 0;
    const native::card::Shown s{p[0]->target, 0, 0, 256, 224};
    if (!native::card::read(s, picture, w, h) || w != 256 || h != 224) return 3;
    for (int turn = 0; turn < 2; ++turn) {
        if (!native::card::read_window(s, 256.0 / 224.0, 256, 224, window) || window.size() != picture.size()) return 4;
        std::size_t wrong = 0;
        const std::uint32_t asked = gs::armor_sheen() ? 0xCC6633u : 0x996633u;  // 0.2, 0.4 y 0.6; con los gráficos mejorados, 0.2 más de azul
        for (std::size_t i = 0; i < window.size(); ++i) wrong += (window[i] & 0xFFFFFFu) != (what == "long" ? asked : (what == "good" ? ~picture[i] : picture[i]) & 0xFFFFFFu);
        if (wrong) return std::fprintf(stderr, "%s: %zu pixels\n", what.c_str(), wrong), 5;
    }
    return 0;
}

}  // namespace

// Las partículas que se dejan afuera (PS2_PARTICLES): quién elige, qué se ve, cuánto se saca de más cuando son enormes y que nada parpadee.
void crowds() {
    using namespace crowd;
    CHECK(asked("", kSparse) == kAll && asked("0", kSparse) == kAll && asked("1", kAll) == kFewer && asked("2", kAll) == kSparse && asked("9", kAll) == kNone && asked("5", kAll) == kSparse && asked("-3", kAll) == kAll);
    CHECK(asked("auto", by_level(0)) == kAll && asked("auto", by_level(3)) == kAll && asked("auto", by_level(2)) == kFewer && asked("auto", by_level(1)) == kSparse);
    const Box picture = {1792, 1792, 2304, 2240};
    const auto at = [](float x, float y, float w, float h) { return Box{1792 + x, 1792 + y, 1792 + x + w, 1792 + y + h}; };
    CHECK(seen(at(10, 10, 20, 5), picture, 1) == 100 && seen(at(-10, -10, 20, 20), picture, 1) == 100 && seen(at(-1000, -1000, 5000, 5000), picture, 1) == 512.0f * 448);
    CHECK(seen(at(-30, 10, 20, 20), picture, 1) == 0 && seen(at(600, 10, 20, 20), picture, 1) == 0 && seen(at(10, 449, 20, 20), picture, 1) == 0);  // fuera de la cámara
    CHECK(seen(at(10, 10, 0.5f, 0.5f), picture, 1) == 0 && seen(at(10, 10, 0.5f, 40), picture, 1) > 0 && seen(at(10, 10, 0.5f, 0.5f), picture, 0) > 0);  // diminuta; una chispa larga y fina se queda
    const float nan = std::nanf("");
    CHECK(seen({nan, nan, nan, nan}, picture, 1) == 0);
    // El tope por nivel: más cubre, más se saca, hasta kMost veces; para volver tiene que cubrir bastante menos
    for (const Saving &s : kSavings) {
        std::uint32_t before = 0;
        for (float covers = 0; covers < 40; covers += 0.05f) {
            const std::uint32_t n = halvings(covers, s, 0);
            CHECK(n >= before && n <= kMost && (s.one_in > 1 || n == 0));
            before = n;
        }
        CHECK(s.one_in == 1 || (before == kMost && halvings(s.screens, s, 0) == 0 && halvings(s.screens * 1.01f, s, 0) == 1 && halvings(s.screens * 0.9f, s, 1) == 1 && halvings(s.screens * 0.7f, s, 1) == 0));
        CHECK(halvings(nan, s, 0) == 0);
    }
    // Los lugares: cada parte contiene a la siguiente, y ninguno depende de cuántas partículas viven
    for (std::uint32_t turn = 0; turn < 5; ++turn)
        for (std::uint32_t one_in = 1; one_in <= 16; one_in *= 2) {
            std::uint32_t kept = 0;
            for (std::uint32_t place = 0; place < 64; ++place) {
                kept += stays(place, turn, one_in);
                CHECK(!stays(place, turn, one_in * 2) || stays(place, turn, one_in));
            }
            CHECK(kept == 64 / one_in);
        }
    CHECK(stronger(1, Blend::Add, Factor::Source) == 1 && stronger(4, Blend::Off, Factor::Source) == 1 && stronger(4, Blend::Mix, Factor::Fixed) == 1);
    for (const Blend b : {Blend::Mix, Blend::Add})
        for (std::uint32_t one_in = 1; one_in < 16; one_in *= 2) CHECK(stronger(one_in, b, Factor::Source) < stronger(one_in * 2, b, Factor::Source) && stronger(one_in, b, Factor::Source) <= static_cast<float>(one_in));
}

// Los colores de un Big Bang Attack: cada personaje tiene el suyo, un mod cambia lo que escribe y nada más, y con fuerza 0 no se toca nada.
void palettes() {
    using namespace cosmo;
    Table t;
    for (std::uint32_t f = 0; f < kFighters; ++f) {
        const Colours c = t.at(f, 0);
        CHECK(c.strength == 1 && c == of(f) && t.at(f, 1) == c && t.at(f, 2) == c && t.at(f, 9) == c);
        const float most = std::max({c.main[0], c.main[1], c.main[2]}), least = std::min({c.main[0], c.main[1], c.main[2]});
        CHECK(most == 1.0f || f == 1);                                                             // el jade de Shiryu no llega al tope
        CHECK(most - least > 0.3f);                                                                // la luz de alrededor es un color, no un blanco
        CHECK(std::min({c.core[0], c.core[1], c.core[2]}) > 0.6f && std::max({c.dark[0], c.dark[1], c.dark[2]}) < 0.2f);  // el centro casi blanco y la sombra casi negra
        for (const float much : {0.0f, 0.3f, 1.0f}) {
            const Rgb s = shade(c, much);
            CHECK(std::max({s[0], s[1], s[2]}) == 1.0f && std::min({s[0], s[1], s[2]}) >= 0.3f - 1e-6f && (much > 0 || s == Rgb{1, 1, 1}));
        }
    }
    CHECK(of(0).main != of(2).main && of(1).main != of(3).main && of(4).main != of(5).main && of(14) == of(6) && of(5) == of(19) && of(20) == of(23));
    CHECK(t.at(24, 0) == Colours{} && t.at(255, 0).strength == 0 && shade(Colours{}, 1) == (Rgb{1, 1, 1}));
    // Lo que escribe un mod
    CHECK(read("0,1,ffffff,ff0000,000000,50;3,*,,00ff80,,100", t) == 2);
    CHECK(t.at(0, 1).main == (Rgb{1, 0, 0}) && t.at(0, 1).strength == 0.5f && t.at(0, 0) == of(0) && t.at(0, 2) == of(0));
    for (std::uint32_t a = 0; a < kAttacks; ++a) CHECK(t.at(3, a).main[1] == 1.0f && t.at(3, a).main[0] == 0 && t.at(3, a).core == of(3).core && t.at(3, a).dark == of(3).dark);
    const Table before = t;
    for (const char *bad : {"", ";;", "24,0,ffffff,ffffff,ffffff,100", "0,3,,,,100", "0,0,fffff,,,100", "0,0,gggggg,,,100", "0,0,,,,101", "0,0,,,", "0,0,,,,", "x,0,,,,1", "0,0,,,,1,2", ",,,,,", "-1,0,,,,1"}) CHECK(read(bad, t) == 0);
    for (std::uint32_t f = 0; f < kFighters; ++f)
        for (std::uint32_t a = 0; a < kAttacks; ++a) CHECK(t.at(f, a) == before.at(f, a));
    CHECK(read("0,0,,,,0", t) == 1 && t.at(0, 0).strength == 0 && t.at(0, 0).main == of(0).main && shade(t.at(0, 0), 1) == (Rgb{1, 1, 1}));
}

// Una partida ONLINE empieza cargando el mismo estado en los dos lados. El que venia de los menus con 25 imagenes por segundo, o atrasado, tiene que empezar
// sin ese freno: si no, sostiene su primera imagen y el otro no (F-0307). longest_step() es lo que se ve del freno desde afuera: 4, o mas si esta puesto.
void a_state_lets_go() {
    std::vector<std::uint8_t> state;
    CHECK(netplay::keep(state, true));
    const float free = pace::longest_step();
    pace::follow(8, 3.0, 2);
    CHECK(pace::longest_step() > free);
    CHECK(netplay::put(state, true));
    CHECK(pace::longest_step() == free);
}

// La carga del juego trabaja 192 cuentas del temporizador 0 por imagen, desde el cambio de imagen. Con la espera de un equipo lento en el medio (cuatro refrescos
// de 312) no le quedaba ninguna y la pantalla de carga no se iba nunca (F-0308).
void a_wait_is_not_work() {
    constexpr std::uint32_t kLoad = 192, kRefresh = 312;
    pace::WorkTime time;
    CHECK(time.worked(150, 65500) == 150 && time.worked(500, 3) == 500);  // sin espera, lo que cuenta el juego
    for (const std::uint32_t shown : {0u, 1000u, 65000u}) {                // la ultima da la vuelta al temporizador, que es de 16 bits
        for (const std::uint32_t wait : {1u, 2u, 4u, 8u}) {
            const std::uint32_t on = shown + wait * kRefresh;
            time.picture();
            CHECK(time.worked(wait * kRefresh, on) == wait * kRefresh);
            time.goes_on(on & 0xFFFFu);
            CHECK(time.worked(wait * kRefresh, on & 0xFFFFu) == 0);
            CHECK(time.worked(wait * kRefresh + 100, (on + 100) & 0xFFFFu) == 100);
            CHECK(time.worked(wait * kRefresh + kLoad, (on + kLoad) & 0xFFFFu) == kLoad);
        }
    }
    time.goes_on(500);
    CHECK(time.worked(20, 800) == 20);  // el juego empezo a contar despues de la espera
    time.picture();
    CHECK(time.worked(900, 800) == 900);
}

int main(int argc, char **argv) {
    if (argc > 2 && std::string(argv[1]) == "--screen") return last_step(argv[2]);
    if (argc > 1 && std::string(argv[1]) == "--maps") return maps_of_a_mod();
    if (argc > 1 && std::string(argv[1]) == "--touch") {  // el proceso hijo de abajo: tiene que cortar aca
        native::g_on = true;
        gs::backend::image_begin(gs::State{});
        return 0;
    }
    a_state_lets_go();
    a_wait_is_not_work();
    const Folder dir;
    give_mods(dir);
    // Con ref y fast los contadores cuentan: si no contaran, un 0 no probaría nada
    touch(Gs::Call, "test"), touch(Gs::Draw, "test"), touch(Gs::Pass, "test");
    GsCounts c = gs_counts();
    CHECK(c.calls == 1 && c.draws == 1 && c.passes == 1 && c.errors == 0);
    CHECK(gs::backend::choose("native") && native::on());
    const auto same = [&] {
        const GsCounts n = gs_counts();
        return n.calls == c.calls && n.draws == c.draws && n.passes == c.passes && n.errors == c.errors;
    };
    materials();
    known_alphas();
    looks();
    crowds();
    palettes();
    pictures_of_a_mod(dir);
    CHECK(same());
    reader();
    wipes();
    CHECK(same());
    any_packet();
    CHECK(same());
    edges();
    between_pictures();
    const auto child_of = [&](const std::string &args) {
        const std::string run = "\"" + std::string(argv[0]) + "\" " + args;
#ifdef _WIN32
        return std::system(("\"" + run + "\"").c_str());
#else
        const int status = std::system(run.c_str());
        return status > 255 ? status >> 8 : status;
#endif
    };
    os::set_env("PS2_ARMOR_SHEEN", "1"), os::set_env("SS_RENDERER", "native");  // sin esto último el brillo no se prende
    CHECK(child_of("--maps") == 0);
    // El último paso, un proceso por caso: sin mod, con uno que invierte los colores, con uno que no compila (queda el del programa) y con uno que lee el
    // bloque largo de números, sin y con los gráficos mejorados
    const std::string good = dir.file("good.wgsl", kInverse, std::strlen(kInverse)), wrong = dir.file("bad.wgsl", "esto no compila", 15), more = dir.file("long.wgsl", kLong, std::strlen(kLong));
    os::set_env("PS2_NATIVE_USER", "0.2 0.4 0.6 1");
    for (const auto &[name, file, sheen] : {std::tuple<std::string, std::string, std::string>{"none", "", ""}, {"good", good, ""}, {"bad", wrong, ""}, {"long", more, ""}, {"long", more, "1"}}) {
        os::set_env("PS2_BLIT_SHADER", file), os::set_env("PS2_ARMOR_SHEEN", sheen);
        const int rc = child_of("--screen " + name);
        if (rc == 77) {
            std::fprintf(stderr, "sin placa: shaders/blit.wgsl no se probo\n");
            break;
        }
        CHECK(rc == 0);
    }
    os::set_env("PS2_BLIT_SHADER", ""), os::set_env("PS2_ARMOR_SHEEN", ""), os::set_env("SS_RENDERER", ""), os::set_env("PS2_NATIVE_USER", "");
    // Tocarlo con native es un error que se cuenta y se dice; en Debug y con SS_NATIVE_STRICT=1, el programa corta
#ifdef NDEBUG
    touch(Gs::Call, "test"), touch(Gs::Pass, "test");
    c = gs_counts();
    CHECK(c.calls == 2 && c.passes == 2 && c.errors == 2);
#endif
#ifdef _WIN32
    _putenv_s("SS_NATIVE_STRICT", "1");
    const std::string child = "\"\"" + std::string(argv[0]) + "\" --touch 2>nul\"";
#else
    setenv("SS_NATIVE_STRICT", "1", 1);
    const std::string child = "\"" + std::string(argv[0]) + "\" --touch 2>/dev/null";
#endif
    CHECK(std::system(child.c_str()) != 0);
    return finish();
}
