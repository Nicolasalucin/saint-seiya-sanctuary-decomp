// Pruebas del arnés de rendimiento con datos inventados: el archivo de trazas (ps2/gs_trace.hpp) y el comparador de imágenes y el inspector. Sin nada del juego.
#include "perf/image_diff.hpp"
#include "perf/inspect.hpp"

#include "ps2/gs_trace.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <string>
#include <vector>

namespace {

namespace tf = ps2::gs::trace_file;
constexpr std::uint32_t kPresent = 6;
int g_failed = 0;

void check(bool ok, const char *what) {
    if (ok) return;
    ++g_failed;
    std::printf("FALLA: %s\n", what);
}

std::vector<std::uint8_t> pattern(std::size_t n, unsigned seed) {
    std::vector<std::uint8_t> v(n);
    for (std::size_t i = 0; i < n; ++i) v[i] = static_cast<std::uint8_t>((i * 31 + seed * 17) ^ i >> 5);
    return v;
}

void packing() {
    for (const std::size_t n : {std::size_t{0}, std::size_t{5}, std::size_t{8}, std::size_t{16}, std::size_t{4099}, std::size_t{65536}}) {
        std::vector<std::uint8_t> a = pattern(n, 3), b(n, 0), back;
        for (std::vector<std::uint8_t> v : {a, b}) {
            if (n > 4000) std::memset(&v[1000], 7, 2000);
            const auto small = tf::pack(v);
            check(tf::unpack(small.data(), small.size(), n, back) && back == v, "empaquetar y volver");
            if (n >= 4 && !small.empty()) check(!tf::unpack(small.data(), small.size() - 1, n, back), "empaquetado cortado");
        }
    }
    check(tf::pack(std::vector<std::uint8_t>(4 << 20, 0)).size() == 12, "4 MB de ceros en 12 bytes");
}

tf::Provenance from(std::uint32_t picture, std::uint32_t seq) {
    tf::Provenance p;
    p.vu1_hash = seq == 3 ? 0x1122334455667788ull : 0, p.frame = 600 + picture, p.seq = seq, p.ee_caller_pc = 0x00150000u + seq, p.src_addr = 0x01000000u + picture * 0x100 + seq * 16;
    return p;
}

std::string trace(const std::filesystem::path &dir, std::uint32_t version = tf::kVersion) {
    const std::string file = (dir / ("inventada" + std::to_string(version) + ".gstrace")).string();
    tf::Writer w;
    check(w.open(file, version), "abrir para escribir");
    w.switches({{"PS2_GPU_HW", "1"}, {"PS2_NADA", ""}});
    w.state(pattern(1000, 1));
    const auto big = pattern(256, 2), other = pattern(256, 9);
    const std::uint32_t marks[4] = {1, 2, 3, 4};
    for (std::uint32_t p = 0; p < 3; ++p) {
        w.message(5, 600 + p, 0, nullptr, 0, from(p, 0));
        w.message(1, 1, 16, big.data(), 256, from(p, 1));         // el mismo contenido las tres veces: se escribe una
        w.message(1, 1, 16, p == 1 ? other.data() : big.data(), 256, from(p, 2));
        w.message(1, 2, 1, big.data(), 16, from(p, 3));
        if (p == 1) w.slot(7, marks, sizeof marks);
        w.message(kPresent, 600 + p, 0, big.data(), 48, from(p, 4));
        w.picture_ends();
    }
    check(w.finish(), "cerrar");
    return file;
}

void traces(const std::filesystem::path &dir) {
    const std::string file = trace(dir);
    tf::Trace t;
    std::string why;
    check(tf::load(file, kPresent, t, why), "leer la traza");
    check(t.switches.size() == 2 && t.switches[0].second == "1" && t.switches[1].second.empty(), "las variables");
    check(t.state == pattern(1000, 1), "el estado");
    check(t.pictures.size() == 3 && t.events.size() == 16 && t.pictures.back() == 16, "imagenes y mensajes");
    const auto big = pattern(256, 2), other = pattern(256, 9);
    const auto same = [&](const tf::Event &e, const std::vector<std::uint8_t> &v, std::size_t n) { return e.bytes == n && !std::memcmp(&t.data[e.at], v.data(), n); };
    check(t.events[0].type == 5 && t.events[0].arg0 == 600 && t.events[0].bytes == 0, "un mensaje sin datos");
    check(same(t.events[1], big, 256) && same(t.events[2], big, 256) && t.events[1].at == t.events[2].at, "el contenido repetido apunta al primero");
    check(same(t.events[7], other, 256) && same(t.events[8], big, 16), "el contenido distinto queda aparte");
    check(t.events[8 + 1].kind == tf::Event::Slot && t.events[9].arg0 == 7 && t.events[9].bytes == 16, "las marcas de armadura, en su lugar");
    check(std::filesystem::file_size(file) < 1000 + 3 * (256 + 256 + 16 + 48) + 15 * 24, "lo repetido no ocupa de nuevo");

    check(sizeof(tf::Provenance) == 24 && t.provenance.size() == 15, "un sello de 24 bytes por mensaje");
    bool stamps = t.provenance.size() == 15;
    for (std::uint32_t i = 0; i < 15 && stamps; ++i) {
        const tf::Provenance want = from(i / 5, i % 5);
        stamps = !std::memcmp(&t.provenance[i], &want, sizeof want);
    }
    check(stamps, "los sellos vuelven iguales y en orden");
    check(t.events[9].number == 9 && t.events[10].number == 9 && t.events[15].number == 14, "la marca de armadura no corre el numero de los mensajes");

    std::ifstream in(file, std::ios::binary);
    const std::vector<char> whole((std::istreambuf_iterator<char>(in)), {});
    in.close();
    const std::string broken = (dir / "rota.gstrace").string();
    const auto loads = [&](std::vector<char> bytes) {
        std::ofstream(broken, std::ios::binary).write(bytes.data(), static_cast<std::streamsize>(bytes.size()));
        tf::Trace other_trace;
        return tf::load(broken, kPresent, other_trace, why);
    };
    check(loads(whole), "la copia entera se lee");
    int read = 0;
    for (std::size_t cut = 0; cut < whole.size(); cut += 7) read += loads({whole.begin(), whole.begin() + static_cast<std::ptrdiff_t>(cut)});
    check(read == 0, "ninguna traza cortada se da por buena");
    for (std::size_t at = 0; at < whole.size(); at += 11) {
        std::vector<char> v = whole;
        v[at] = static_cast<char>(v[at] ^ 0x40);
        read += loads(v);
    }
    check(read == 0, "ningun byte cambiado pasa");
    // Los 24 bytes en el archivo: hash, cuadro, orden, quien y de donde, con el byte bajo primero.
    const std::vector<unsigned char> raw = {0x88, 0x77, 0x66, 0x55, 0x44, 0x33, 0x22, 0x11, 0x59, 2, 0, 0, 3, 0, 0, 0, 3, 0, 0x15, 0, 0x30, 1, 0, 1};
    const auto prov = std::search(whole.begin(), whole.end(), std::begin("PROV"), std::end("PROV") - 1);
    check(whole.end() - prov > 16 + 15 * 24 && std::equal(raw.begin(), raw.end(), prov + 16 + 8 * 24, [](unsigned char a, char b) { return a == static_cast<unsigned char>(b); }), "la forma exacta del sello en el archivo");
    std::vector<char> newer = whole;
    newer[8] = 3;
    check(!loads(newer) && why.find("version 3") != std::string::npos, "una version mas nueva se rechaza y se dice cual");
    std::vector<char> bare(whole.begin(), prov);
    bare.insert(bare.end(), whole.end() - 32, whole.end());
    check(!loads(bare), "una traza sin la seccion de los sellos no pasa por buena");
    tf::Trace old;
    check(tf::load(trace(dir, 1), kPresent, old, why) && old.provenance.empty() && old.events.size() == 16 && old.data == t.data, "una traza de la version 1 se lee, sin sellos");
    check(!tf::load((dir / "no_existe.gstrace").string(), kPresent, t, why), "un archivo que no esta");
}

// Un GS inventado: por imagen sube una textura (siempre la misma), carga dos paletas (una repetida) y dibuja tres veces sobre el mismo cuadro.
void put(std::vector<std::uint8_t> &out, std::uint64_t low, std::uint64_t high) {
    for (const std::uint64_t v : {low, high})
        for (int i = 0; i < 8; ++i) out.push_back(static_cast<std::uint8_t>(v >> (i * 8)));
}
std::uint64_t tag(std::uint32_t loops, std::uint32_t format, std::uint32_t names) { return loops | 1ull << 15 | std::uint64_t{format} << 58 | std::uint64_t{names} << 60; }

void inspector() {
    constexpr std::uint64_t kFrame = 0x8Cull | 10ull << 16, kTex0 = 0x2B00ull | 4ull << 14 | 0x13ull << 20 | 8ull << 26 | 7ull << 30 | 0x3FC0ull << 37 | 1ull << 61;
    std::vector<std::uint8_t> setup, image, strip, mesh(16 + 4 * 41, 0);
    put(setup, tag(6, 0, 1), 0xE);
    put(setup, kFrame, 0x4C), put(setup, kTex0, 0x06), put(setup, 0x2B00ull << 32 | 4ull << 48 | 0x13ull << 56, 0x50), put(setup, 0, 0x51), put(setup, 32ull | 32ull << 32, 0x52), put(setup, 0, 0x53);
    put(image, tag(64, 2, 0), 0);
    image.resize(16 + 1024, 0x5A);
    put(strip, tag(4, 0, 2) | 1ull << 46 | 0x14ull << 47, 0x51);
    for (int i = 0; i < 4; ++i) put(strip, 1, 2), put(strip, 100, i < 2 ? 1ull << 47 : 0);
    const std::uint64_t head = tag(4, 0, 3) | 1ull << 46 | 0x14ull << 47;
    std::memcpy(mesh.data(), &head, 8);

    tf::Trace t;
    const auto add = [&](std::uint32_t type, std::uint32_t arg0, std::uint32_t arg1, const std::vector<std::uint8_t> &data, tf::Provenance p) {
        tf::Event e{tf::Event::Message, type, arg0, arg1, static_cast<std::uint32_t>(t.data.size()), static_cast<std::uint32_t>(data.size()), static_cast<std::uint32_t>(t.provenance.size())};
        t.data.insert(t.data.end(), data.begin(), data.end());
        t.events.push_back(e), t.provenance.push_back(p);
    };
    std::vector<tf::Seen> seen;
    for (std::uint32_t i = 0; i < 3; ++i) {
        const std::uint32_t base = i * 6, frame = 700 + i;
        add(1, 2, static_cast<std::uint32_t>(setup.size() / 16), setup, {0, frame, 0, 0x150010, 0x1000000});
        add(1, 3, static_cast<std::uint32_t>(image.size() / 16), image, {0, frame, 1, 0x150020, 0x1200000});
        add(1, 1 | 0x400, 4, mesh, {0xABCDEF0123456789ull, frame, 2, 0x150010, 0x1300000});
        add(1, 1 | 0x400, 4, mesh, {0xABCDEF0123456789ull, frame, 3, 0x150010, 0x1300400});
        add(1, 1, static_cast<std::uint32_t>(strip.size() / 16), strip, {0x1111111111111111ull, frame, 4, 0x150010, 0x1400000});
        add(kPresent, frame, 0, {}, {0, frame, 5, 0, 0});
        t.pictures.push_back(static_cast<std::uint32_t>(t.events.size()));
        const std::uint64_t place = 0x2B00ull | 4ull << 14 | 0x13ull << 20, clut = 0x3FC0ull << 37;
        seen.push_back({tf::Seen::Upload, base + 1, 32 | 32 << 16, 1024, place, 77});
        seen.push_back({tf::Seen::Palette, base + 0, 0, 0, clut, 0});
        seen.push_back({tf::Seen::Palette, base + 4, 0, 0, clut, 0});
        for (const auto &[step, event, target] : {std::array<std::uint32_t, 3>{1, base + 1, 0}, {0, base + 2, 9}, {2, base + 4, 0}, {0, base + 4, 9}, {0, base + 4, 9}, {0, base + 5, 8}, {0, base + 5, 9}})
            seen.push_back({tf::Seen::Step, event, step, 0, target, 0});
    }
    const auto name = [](std::uint32_t s) { return s == 0 ? "draw" : s == 1 ? "upload" : "palette"; };
    const std::string all = perf::summary(t, seen, name, 0);
    const auto has = [](const std::string &s, const char *part) { return s.find(part) != std::string::npos; };
    check(has(all, "2 imagenes medidas"), "resumen: la primera imagen no se mide");
    check(has(all, "iguales: 1.00 de 1.00 por imagen, 100.00 % de los bytes (1.0 KB por imagen)") && has(all, "01200000") && has(all, "32x32 T8 en 2B00"), "resumen: la textura repetida y de donde sale");
    check(has(all, "Cargas de paleta: 2.00 por imagen, 1.00 distintas") && has(all, "1111111111111111"), "resumen: la paleta repetida y su programa");
    check(has(all, "Pases de dibujo: 5.00 por imagen; 2.00 abren una imagen, 1.00 vuelven de otra y 2.00 siguen en la misma"), "resumen: los pases");
    check(has(all, "    palette               1.00 por imagen  50.0 %") && has(all, "otra textura de origen"), "resumen: que corta los pases");
    std::string why;
    const std::string list = perf::frame_list(t, 701, why);
    check(list == perf::frame_list(t, 1, why) && has(list, "cuadro 701 (imagen 1 de la traza): 6 mensajes, 10 vertices, 1.0 KB de texturas, 1 cargas"), "cuadro: por su numero o por su lugar");
    check(has(list, "    2-3        2 malla      1180 CT32     2B00 T8 256x128    3FC0/0   00150010 ABCDEF0123456789 01300000+ 8 v"), "cuadro: las mallas iguales van en un renglon");
    check(has(list, "subida     -> 2B00 T8    32x32") && has(list, "dibujo     1180 CT32") && has(list, "presenta"), "cuadro: cada tipo");
    check(perf::frame_list(t, 99, why).empty() && has(why, "de la 700 a la 702"), "cuadro: uno que no esta");
    const std::string one = perf::event_detail(t, 701, 0, why);
    check(has(one, "ee_caller_pc 00150010   vu1_hash 0000000000000000   src_addr 01000000") && has(one, "TEX0_1") && has(one, "TBP 2B00 TBW 4 PSM T8 256x128") && has(one, "FBP 1180 FBW 10 PSM CT32"), "evento: el sello y los registros");
    const std::string drawn = perf::event_detail(t, 702, 4, why);
    check(has(drawn, "camino 1") && has(drawn, "2 vertices") && has(drawn, "XYZ2 x2 XYZ3 x2") && has(drawn, "con estos registros"), "evento: un dibujo");
    check(perf::event_detail(t, 702, 6, why).empty() && has(why, "llega hasta 5"), "evento: uno que no esta");
    t.provenance.clear();
    check(has(perf::summary(t, seen, name, 0), "version 1") && !perf::frame_list(t, 2, why).empty(), "una traza sin sellos se puede mirar");
}

void images(const std::filesystem::path &dir) {
    perf::Picture a{64, 48, {}};
    for (std::uint32_t i = 0; i < 64 * 48; ++i) a.rgba.push_back(0xFF000000u | (i * 2654435761u >> 8));
    perf::Picture b = a;
    perf::Difference d = perf::compare(a, b);
    check(d.equal() && d.different == 0 && d.mae == 0 && d.ssim == 1, "dos iguales");
    for (std::uint32_t &c : b.rgba) c &= 0xFFFFFFu;
    check(perf::compare(a, b).equal(), "el alfa no cuenta");
    b = a;
    b.rgba[100] ^= 1u;                                                          // un canal, 1
    b.rgba[200] = (b.rgba[200] & 0xFFFF00FFu) | ((b.rgba[200] >> 8 & 255u) < 128 ? (b.rgba[200] & 0xFF00u) + 0x2000u : (b.rgba[200] & 0xFF00u) - 0x2000u);  // verde, 32
    d = perf::compare(a, b);
    check(d.different == 2 && d.max_delta == 32, "dos pixeles");
    check(std::fabs(d.mae - 33.0 / (3 * 64 * 48)) < 1e-12 && std::fabs(d.rmse - std::sqrt(1025.0 / (3 * 64 * 48))) < 1e-12, "MAE y RMSE a mano");
    check(d.ssim < 1 && d.ssim > 0.9, "SSIM baja apenas");
    check(perf::compare(a, b, 1).different == 1 && perf::compare(a, b, 32).different == 0 && perf::compare(a, b, 32).max_delta == 32, "la tolerancia");
    const perf::Picture map = perf::difference_map(a, b);
    check((map.rgba[200] & 0xFFFFFFu) == 0x0000FFu && (map.rgba[100] & 0xFFu) == 0xFFu && (map.rgba[0] & 0xFFu) == (map.rgba[0] >> 8 & 0xFFu), "el mapa: rojo, amarillo y gris");
    perf::Picture small{32, 96, a.rgba};
    check(!perf::compare(a, small).same_size && perf::compare(a, small).percent() == 100 && perf::difference_map(a, small).rgba.empty(), "otra medida");
    std::string why;
    perf::Picture back;
    const std::string ppm = (dir / "a.ppm").string();
    check(perf::save_ppm(ppm, a) && perf::load_ppm(ppm, back, why) && perf::compare(a, back).equal(), "PPM ida y vuelta");
    std::filesystem::resize_file(ppm, 500);
    check(!perf::load_ppm(ppm, back, why), "PPM cortado");
    const std::string png = (dir / "a.png").string();
    check(perf::save_png(png, a) && std::filesystem::file_size(png) == 8 + 25 + 12 + 2 + 5 + (64 * 3 + 1) * 48 + 4 + 12, "PNG con el largo justo");
}

}  // namespace

int main(int argc, char **argv) {
    const std::filesystem::path dir = argc > 1 ? argv[1] : "perf_test";
    std::filesystem::create_directories(dir);
    packing();
    traces(dir);
    inspector();
    images(dir);
    std::printf(g_failed ? "%d fallas\n" : "perf: todo bien\n", g_failed);
    return g_failed ? 1 : 0;
}
