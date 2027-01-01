// La regla de los sprites de pantalla ancha (src/overrides/aspect.inc) sobre una memoria de mentira: sin el juego ni el runtime.
// Los rectangulos son los que arma el juego (F-0160): paquete de 96 bytes, UV en +48 y +72, XYZ2 en +64 y +88, un color en +80.
#include "check.hpp"

#include <algorithm>
#include <atomic>
#include <bit>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <unordered_map>
#include <utility>
#include <vector>

namespace {

constexpr std::uint32_t kRamSize = 0x02000000u;
std::vector<std::uint8_t> g_memory(kRamSize);
std::uint8_t *const g_ram = g_memory.data();
std::atomic<float> g_picture_aspect{0.0f};
std::atomic<bool> g_picture_fill{true}, g_picture_room{false};
std::uint64_t g_frame = 100;
std::uint64_t frames_run() { return g_frame; }

struct Cpu {
    struct { std::uint32_t w[4]; std::int64_t *sd; } r[32];
    std::uint32_t f[32];
    std::int64_t budget;
};
enum Reg { zero, at, v0, v1, a0, a1, a2, a3, ra = 31 };
template <class T> T load(std::uint32_t p) { T v; std::memcpy(&v, g_ram + p, sizeof v); return v; }
template <class T> void store(std::uint32_t p, T v) { std::memcpy(g_ram + p, &v, sizeof v); }
std::uint32_t ld32(std::uint32_t p) { return load<std::uint32_t>(p); }
std::uint16_t ld16(std::uint32_t p) { return load<std::uint16_t>(p); }
void st16(std::uint32_t p, std::uint16_t v) { store(p, v); }
void st8(std::uint32_t p, std::uint8_t v) { store(p, v); }
void st32(std::uint32_t p, std::uint32_t v) { store(p, v); }

struct Box { int left, right, top, bottom; };  // en dieciseisavos de pixel, desde el origen de la pantalla
constexpr std::uint32_t kContext = 0x200000u, kPacket = 0x210000u, kSprite = 0x220000u, kTexture = 0x221000u, kRound = 0x222000u;
constexpr int kOrigin = 0x7000;
std::vector<Box> g_apart;  // lo que mando por su cuenta: las franjas negras
Box box() { return {ld16(kPacket + 64) - kOrigin, ld16(kPacket + 88) - kOrigin, ld16(kPacket + 66) - kOrigin, ld16(kPacket + 90) - kOrigin}; }
struct Corner { int x, y; float t; bool operator==(const Corner &) const = default; };
using Mesh = std::vector<Corner>;
bool g_mesh = false;
std::vector<Mesh> g_copies;  // las mallas que mando por su cuenta
Mesh corners() {
    Mesh m;
    for (std::uint32_t p = kPacket + 64; p < kPacket + 160; p += 24) m.push_back({ld16(p) - kOrigin, ld16(p + 2) - kOrigin, load<float>(p - 12)});
    return m;
}
void call(Cpu &, std::uint32_t, std::uint32_t) {
    if (g_mesh) return g_copies.push_back(corners());
    g_apart.push_back(box());
    CHECK(ld16(kPacket + 80) == 0 && g_ram[kPacket + 82] == 0 && g_ram[kPacket + 83] == 0x80);  // negro, con la transparencia del original
}

// Los nombres cortos de src/overrides/overrides.cpp que usa aspect.inc
using u8 = std::uint8_t;
using u16 = std::uint16_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;
using i16 = std::int16_t;
using i32 = std::int32_t;
std::uint32_t reg(const Cpu &c, Reg r) { return c.r[r].w[0]; }
#include "../../src/overrides/game/datos.inc"
#include "../../src/overrides/game/fn_names.inc"
#include "../../src/overrides/aspect.inc"

Cpu g_cpu;
void enter(std::uint32_t pc, std::uint32_t back) {
    g_cpu.r[a0].w[0] = pc == aspect::kSpriteDraw ? kSprite : kContext;
    g_cpu.r[a1].w[0] = kPacket, g_cpu.r[a2].w[0] = 96, g_cpu.r[ra].w[0] = back;
    aspect::entry(g_cpu, pc);
}
void place(Box b) {
    for (const auto &[p, v] : {std::pair{64u, b.left}, {66u, b.top}, {88u, b.right}, {90u, b.bottom}}) st16(kPacket + p, static_cast<std::uint16_t>(v + kOrigin));
}
// Un sprite con textura, en pixeles, como lo hace el juego: todo menos las UV, que quedan de la vez anterior.
Box textured(int left, int right, int top, int bottom, bool screen = false, std::uint32_t back = 0) {
    g_apart.clear();
    enter(aspect::kSpriteDraw, 0);
    store(kTexture + 8, screen ? 0u : 0x300000u);
    enter(aspect::kSpriteDraw, back);
    place({left * 16, right * 16, top * 16, bottom * 16});
    store(kPacket + 80, 0x80808080u);
    enter(aspect::kSendPacket, aspect::kTextured);
    return box();
}
// Una malla de cuatro vertices con textura (S y T decimales), como las piezas del marco VS. T va de 0 arriba a 1 abajo.
Mesh mesh(int left, int right, int top, int bottom) {
    g_copies.clear();
    for (std::uint32_t i = 0; i < 4; ++i) {
        const std::uint32_t p = kPacket + 64 + i * 24;
        st16(p, static_cast<std::uint16_t>((i & 1 ? right : left) * 16 + kOrigin)), st16(p + 2, static_cast<std::uint16_t>((i & 2 ? bottom : top) * 16 + kOrigin));
        store(p - 12, i & 2 ? 1.0f : 0.0f);
    }
    g_mesh = true;
    g_cpu.r[a0].w[0] = kContext, g_cpu.r[a1].w[0] = kPacket, g_cpu.r[a2].w[0] = 48 + 4 * 24, g_cpu.r[ra].w[0] = aspect::kTextureMesh;
    aspect::entry(g_cpu, aspect::kSendPacket);
    g_mesh = false;
    return corners();
}
bool same(const Mesh &m, double left, double right, double top, double bottom, float above, float below) {
    bool good = m.size() == 4;
    for (std::size_t i = 0; good && i < 4; ++i) {
        good = std::abs(m[i].x - (i & 1 ? right : left) * 16) <= 1.0 && m[i].y == (i & 2 ? bottom : top) * 16 && std::abs(m[i].t - (i & 2 ? below : above)) < 1e-6f;
    }
    return good;
}
Box flat(int left, int right, int top, int bottom) {
    const auto p = [&](std::uint32_t o, int v) { st16(kPacket + o, static_cast<std::uint16_t>(v * 16 + kOrigin)); };
    p(24, left), p(26, top), p(40, right), p(42, bottom);
    enter(aspect::kFlat, 0);
    enter(aspect::kSendPacket, 0);
    return {ld16(kPacket + 24) - kOrigin, ld16(kPacket + 40) - kOrigin, ld16(kPacket + 26) - kOrigin, ld16(kPacket + 42) - kOrigin};
}
bool same(Box b, double left, double right, double top, double bottom) {
    const auto near = [](int a, double w) { return std::abs(a - w * 16) <= 1.0; };
    return near(b.left, left) && near(b.right, right) && near(b.top, top) && near(b.bottom, bottom);
}
// Una lamina de cuatro vertices en 3D, centrada, a 1 de la camara. La proyeccion lleva X = 1 al borde del cuadro de 4:3 (256 pixeles).
constexpr std::uint32_t kCamera = 0x230000u, kGroupAt = 0x231000u, kPart = 0x232000u, kCorners = 0x233010u, kBone = 0x234000u, kWrite = 0x235000u;
void matrix(std::uint32_t p, float x, float y, float z, float last) {  // diagonal, con la distancia en la ultima fila
    const float m[16] = {x, 0, 0, 0, 0, y, 0, 0, 0, 0, z, 0, 0, 0, last, 1};
    std::memcpy(g_ram + p, m, sizeof m);
}
// Cuanto se ensancho: el primer termino de la matriz que viaja al VU1, con 1 de entrada. Las esquinas, en +-wide y +-tall; `slant` aleja el lado derecho;
// con mas de cuatro vertices, los demas van al centro y `bump` los saca del plano.
float plate(bool skinned, float wide, float tall, float slant = 0.0f, std::uint32_t count = 4, float bump = 0.0f) {
    matrix(kCamera, 1, 1, 1, 0);
    const float screen[16] = {256, 0, 0, 0, 0, 256, 0, 0, 2048.0f, 2048.0f, 0, 1, 0, 0, 0, 0};
    auto &known = aspect::state().cameras[kCamera];
    known.scale = aspect::scale();
    std::memcpy(known.classic, screen, sizeof screen);
    for (int i = 0; i < 4; ++i) {
        const float corner[4] = {i & 1 ? wide : -wide, i & 2 ? tall : -tall, i & 1 ? slant : 0.0f, 1.0f};
        std::memcpy(g_ram + kCorners + i * 16, corner, sizeof corner);
    }
    for (std::uint32_t i = 4; i < count; ++i) {
        const float inner[4] = {0, 0, bump, 1};
        std::memcpy(g_ram + kCorners + i * 16, inner, sizeof inner);
    }
    store(kCorners - 16, 16u), store(kCorners - 12, count), store(kPart + 8, kCorners), store(kPart + 208, 1u);
    store(kPart, skinned ? aspect::kSkinned : 0x4CCC40u), store(kGroupAt + 36, kPart), store(kContext + 32, 0x30000000u | kWrite);
    matrix(kBone, 1, 1, 1, 1), matrix(kWrite + 48, 1, 1, 1, 1);
    const auto send = [](std::uint32_t pc, std::uint32_t first, std::uint32_t second, std::uint32_t back) {
        g_cpu.r[a0].w[0] = first, g_cpu.r[a1].w[0] = second, g_cpu.r[ra].w[0] = back;
        aspect::entry(g_cpu, pc);
    };
    send(aspect::kDrawCamera, kCamera, 0, 0);
    send(aspect::kSendPacket, kContext, kBone, aspect::kObjectMatrix);
    if (skinned) send(aspect::kMeshPart, kPart, 0, 0);
    else send(aspect::kGroup, kGroupAt, kContext, 0);
    send(aspect::kSendMatrix, kContext, kBone, skinned ? aspect::kPartMatrix : aspect::kGroupMatrix);
    const float got = load<float>(skinned ? kBone : kWrite + 48), other = load<float>(skinned ? kWrite + 48 : kBone);
    CHECK(other == 1.0f && load<float>((skinned ? kBone : kWrite + 48) + 20) == 1.0f);  // la otra matriz, y el alto, no se tocan
    send(aspect::kGroup, kGroupAt, kContext, 0);
    CHECK(load<float>(kBone) == 1.0f);  // la del juego vuelve a su valor
    return got;
}
void mode(std::uint32_t m) { store(0x4EE014u, kRound), store(kRound + 24, kRound + 64), store(kRound + 68, kRound + 128), store(kRound + 188, m); }

}

int main() {
    store(kContext + 288, static_cast<std::uint32_t>(kOrigin)), store(kContext + 292, static_cast<std::uint32_t>(kOrigin));
    store(kSprite + 160, kTexture);
    const auto uv = [] { store(kPacket + 48, 0x00080008u), store(kPacket + 72, 0x1C002000u); };
    uv(), mode(12);

    g_picture_aspect = 4.0f / 3.0f;  // en 4:3 no cambia nada, ni las UV
    CHECK(same(textured(0, 512, 0, 512), 0, 512, 0, 512) && same(textured(100, 200, 50, 90), 100, 200, 50, 90) && g_apart.empty());
    CHECK(ld32(kPacket + 48) == 0x00080008u && ld32(kPacket + 72) == 0x1C002000u);

    g_picture_aspect = 16.0f / 9.0f;
    // Interfaz: con su proporcion, hacia el centro. Lo que esta en el centro se queda.
    CHECK(same(textured(0, 128, 50, 90), 64, 160, 50, 90) && same(textured(192, 320, 50, 90), 208, 304, 50, 90));
    // Destello del sol: ya esta en su lugar, se angosta sobre su propio centro.
    CHECK(same(textured(0, 128, 50, 178, false, aspect::kFlareReturn), 16, 112, 50, 178));
    // Retrato de arriba a abajo pegado a un borde: sigue pegado a ese borde. Si no toca ninguno, es interfaz.
    CHECK(same(textured(52, 512, 0, 526), 167, 512, 0, 526) && same(textured(0, 460, 0, 526), 0, 345, 0, 526));
    // Pasado del borde: en la historia entra desde afuera y sigue pegado; en los demas modos es un retrato de la seleccion y queda centrado.
    const std::uint32_t was = aspect::game_mode();
    mode(aspect::kStory);
    CHECK(same(textured(112, 572, 0, 526), 212, 557, 0, 526));
    mode(11);
    CHECK(same(textured(112, 572, 0, 526), 148, 493, 0, 526) && same(textured(52, 512, 0, 526), 167, 512, 0, 526));
    mode(was);
    CHECK(same(textured(52, 460, 0, 526), 103, 409, 0, 526));
    // Fondo: cubre el ancho, sin franjas, y crece en alto lo mismo que en ancho (4/3).
    CHECK(same(textured(0, 512, 0, 512), 0, 512, -256 / 3.0, 512 + 256 / 3.0) && g_apart.empty());
    CHECK(same(textured(-128, 640, -128, 640), -128, 640, -256, 768));
    // Clasico: entero, con una franja negra a cada lado.
    g_picture_fill = false;
    CHECK(same(textured(0, 512, 0, 512), 64, 448, 0, 512) && g_apart.size() == 2 && same(g_apart[0], 0, 64, 0, 512) && same(g_apart[1], 448, 512, 0, 512));
    g_picture_fill = true;
    // Logos del arranque: enteros siempre.
    mode(6);
    CHECK(same(textured(0, 512, 0, 512), 64, 448, 0, 512));
    // Panel de lado a lado, y sus bordes de 16 pixeles por fuera de la pantalla.
    mode(15);
    CHECK(same(textured(0, 512, 329, 503), 0, 512, 329, 503) && same(textured(-16, 0, 329, 503), -16, 0, 329, 503) && same(textured(512, 528, 329, 503), 512, 528, 329, 503));
    // El acercamiento del logo pasa de ancho pero no cubre el alto: es interfaz.
    CHECK(same(textured(-96, 608, -140, 436), -8, 520, -140, 436) && g_apart.empty());
    // Lisos: fundidos y columnas de borrado quedan; una caja chica se angosta.
    CHECK(same(flat(0, 512, 0, 512), 0, 512, 0, 512) && same(flat(64, 128, 0, 512), 64, 128, 0, 512) && same(flat(0, 128, 10, 20), 64, 160, 10, 20));
    // Lo que usa de textura la propia pantalla no se toca.
    CHECK(same(textured(0, 512, 0, 512, true), 0, 512, 0, 512) && same(textured(10, 500, 10, 500, true), 10, 500, 10, 500));

    // Marco de la pantalla VS, igual en Versus y en la historia: cada columna sigue pegada a su borde, llega hasta la mitad de la pantalla y una copia en
    // espejo completa el lado. Los escalones no se duplican.
    for (const std::uint32_t m : {aspect::kSelect, aspect::kStory}) {
        mode(m);
        const float left_cut = 247 / 292.0f, right_cut = 46 / 292.0f;
        CHECK(same(mesh(8, 112, 9, 301), 6, 84, 9, 256, 0, left_cut) && g_copies.size() == 1 && same(g_copies[0], 6, 84, 503, 256, 0, left_cut));
        CHECK(same(mesh(400, 504, 210, 502), 428, 506, 256, 502, right_cut, 1) && g_copies.size() == 1 && same(g_copies[0], 428, 506, 256, 10, right_cut, 1));
        CHECK(same(mesh(72, 328, 9, 146), 54, 310, 9, 146, 0, 1) && g_copies.empty());
        CHECK(same(mesh(8, 112, 20, 301), 70, 148, 20, 301, 0, 1) && g_copies.empty());  // otro rectangulo: malla comun
        // El Seiya de las pantallas de carga conserva su margen con el borde derecho.
        CHECK(same(textured(420, 484, 342, 489), 443, 491, 342, 489) && same(textured(420, 484, 300, 447), 379, 427, 300, 447));
        g_picture_fill = false;  // clasico: todo como en 4:3
        CHECK(same(mesh(8, 112, 9, 301), 70, 148, 9, 301, 0, 1) && g_copies.empty() && same(textured(420, 484, 342, 489), 379, 427, 342, 489));
        g_picture_fill = true;
        g_picture_aspect = 4.0f / 3.0f;
        CHECK(same(mesh(8, 112, 9, 301), 8, 112, 9, 301, 0, 1) && g_copies.empty() && same(textured(420, 484, 342, 489), 420, 484, 342, 489));
        g_picture_aspect = 16.0f / 9.0f;
    }
    mode(15);
    CHECK(same(mesh(8, 112, 9, 301), 70, 148, 9, 301, 0, 1) && g_copies.empty());

    // Lugar para la franja de la musica: en la seleccion de escenario, lo de la mitad de abajo sube 32 pixeles, sin cambiar de tamaño ni de X. Lo de arriba y lo que va de arriba a abajo, no.
    mode(aspect::kSelect);
    constexpr std::uint32_t kTasks = 0x240000u, kNode = 0x240100u, kTask = 0x240200u;
    store(aspect::kTaskLists, kTasks), store(kTasks, kTasks + 32), store(kTasks + 32 + 16, kNode), store(kNode + 4, kNode + 32), store(kNode + 12, kTask), store(kTask + 36, 0x123456u);
    store(kNode + 32 + 4, kTasks + 32 + 12), store(kNode + 32 + 12, kTask + 64);
    const auto stage = [&](bool on) { store(kTask + 64 + 36, on ? aspect::kStageSelection : 0u); };
    for (const float shape : {16.0f / 9.0f, 4.0f / 3.0f, 0.0f}) {
        g_picture_aspect = shape;
        const double left = shape > 1.5f ? 208 : 192, right = shape > 1.5f ? 304 : 320;
        for (const bool room : {false, true})
            for (const bool on : {false, true}) {
                g_picture_room = room, stage(on);
                const double up = room && on ? 32 : 0;
                CHECK(same(textured(192, 320, 400, 480), left, right, 400 - up, 480 - up) && same(textured(192, 320, 50, 90), left, right, 50, 90) && same(textured(192, 320, 200, 250), left, right, 200, 250));
                CHECK(same(flat(192, 320, 440, 450), left, right, 440 - up, 450 - up));
                CHECK(textured(0, 512, 0, 512).top == (shape > 1.5f ? textured(0, 512, 0, 512).top : 0));
            }
    }
    g_picture_room = false, stage(false), g_picture_aspect = 16.0f / 9.0f;

    // Titulo: los personajes se reparten; el que toca un borde lo sigue tocando. Sin fondo en el mismo fotograma, es interfaz.
    mode(8);
    g_frame = 200;
    CHECK(same(textured(0, 192, 200, 512), 64, 208, 200, 512));
    textured(0, 512, 0, 512);
    // Los que tocan un borde se agrandan 1,2 alrededor de su punto fijo (el borde exterior, en x) y de la base de la pantalla (en y): sin agrandar
    // serian 0..144 y 350..512, y la del medio 1960/11 mas 120. La que no toca ningun borde (el logo) no cambia.
    CHECK(same(textured(0, 192, 200, 512), 0, 144 * 1.2, 512 - 312 * 1.2, 512) && same(textured(296, 512, 0, 400), 512 - 162 * 1.2, 512, 512 - 512 * 1.2, 512 - 112 * 1.2) &&
          same(textured(107, 411, 24, 270), 144.25, 372.25, 24, 270));
    CHECK(same(textured(160, 320, 300, 512), 1840 / 11.0, 1840 / 11.0 + 144, 512 - 212 * 1.2, 512));  // toca solo el borde de abajo: su punto fijo es 2560/11

    // Mas ancho que 16:9: el fondo crece hasta 4/3 y lo que falta son franjas; los personajes se quedan adentro de la imagen.
    g_picture_aspect = 21.0f / 9.0f;
    const double side = (512 - 512 * 16 / 21.0) / 2;
    CHECK(same(textured(0, 512, 0, 512), side, 512 - side, -256 / 3.0, 512 + 256 / 3.0) && g_apart.size() == 2);
    CHECK(std::abs(textured(0, 192, 200, 512).left - side * 16) <= 1.0 && std::abs(textured(296, 512, 0, 400).right - (512 - side) * 16) <= 1.0);

    // Las UV se recortan medio texel solo mientras se envia: el paquete se reusa y no se puede acumular (error #137).
    g_picture_aspect = 16.0f / 9.0f;
    uv();
    for (int i = 0; i < 500; ++i) {
        textured(107, 411, 24, 270);
        CHECK(ld16(kPacket + 72) == 0x2000u - 8u && ld16(kPacket + 48) == 8u);
    }
    enter(aspect::kSpriteDraw, 0);
    CHECK(ld32(kPacket + 72) == 0x1C002000u);

    // Fondos de efecto en 3D: la lamina justa para 4:3 se ensancha hasta cubrir 16:9 (4/3, con el tope); la que ya sobra, menos o nada.
    for (const bool skinned : {false, true}) {
        const auto is = [&](float got, float wanted) { return std::abs(got - wanted) < 0.005f; };
        CHECK(is(plate(skinned, 1, 1), 4 / 3.0f) && is(plate(skinned, 1.2f, 1.2f), 1.02f / 0.75f / 1.2f) && is(plate(skinned, 2, 2), 1));
        CHECK(is(plate(skinned, 0.5f, 1), 1) && is(plate(skinned, 1, 0.5f), 1));  // no cubre el cuadro: es un objeto de la escena
        CHECK(is(plate(skinned, 1.2f, 1.6f, 1.0f), 1));  // una pared en perspectiva
        CHECK(is(plate(skinned, 1, 1, 0, 8), 4 / 3.0f) && is(plate(skinned, 1, 1, 0, 8, 0.1f), 4 / 3.0f));  // una cuadricula plana; una algo curvada
        CHECK(is(plate(skinned, 1, 1, 0, 8, 0.8f), 1) && is(plate(skinned, 2, 2, 1.8f), 1));  // una malla con relieve; un piso muy en perspectiva
        CHECK(is(plate(skinned, 2, 2, 0.8f), 1.02f / 0.75f / (2 / 1.8f)));  // un fondo inclinado que cubria justo
        g_picture_aspect = 4.0f / 3.0f;
        CHECK(plate(skinned, 1, 1) == 1.0f);
        g_picture_aspect = 16.0f / 9.0f;
    }
    return finish();
}
