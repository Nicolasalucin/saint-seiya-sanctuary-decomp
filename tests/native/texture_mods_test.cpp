// La parte del runtime (patches/ps2-native-recomp/texture-mods.patch) que lee el PNG de un mod y lo lleva al tamano de la textura. Sin GPU.
#include "check.hpp"
#include "mods/image.hpp"
#include "ps2/texture_mods.hpp"

#include <filesystem>
#include <fstream>

namespace textures = ps2::texture_mods;
using Bytes = std::vector<std::uint8_t>;
using Words = std::vector<std::uint32_t>;

int main(int argc, char **argv) {
    const std::filesystem::path dir = argc > 1 ? argv[1] : "texture_mods_test";
    std::filesystem::create_directories(dir);
    const auto load = [&](const Bytes &png, std::uint32_t &w, std::uint32_t &h, Words &words) {
        const std::filesystem::path file = dir / "a.png";
        std::ofstream(file, std::ios::binary).write(reinterpret_cast<const char *>(png.data()), static_cast<std::streamsize>(png.size()));
        std::string why;
        return textures::load_png(file.string(), w, h, words, why) ? std::string() : why;
    };
    std::uint32_t w = 0, h = 0;
    Words words;

    // El alfa 255 es el 0x80 (opaco) de la PS2, 0 sigue siendo 0, y el orden es rojo, verde, azul.
    const Bytes rgba = {1, 2, 3, 255, 4, 5, 6, 0, 7, 8, 9, 128, 10, 11, 12, 255, 13, 14, 15, 255, 16, 17, 18, 255};
    const Bytes good = mods::png(rgba, 3, 2);
    CHECK(load(good, w, h, words).empty() && w == 3 && h == 2 && words.size() == 6);
    CHECK(words[0] == 0x80030201u && words[1] == 0x00060504u && words[2] == 0x40090807u && words[5] == 0x80121110u);

    // Todos los alfas de la PS2 vuelven iguales despues de pasar por un PNG de 8 bits.
    for (std::uint32_t a = 0; a <= 128; ++a) {
        mods::Image one;
        one.width = one.height = 1, one.format = mods::Image::rgba8888;
        one.pixels = {1, 2, 3, static_cast<std::uint8_t>(a)};
        CHECK(load(mods::png(one.rgba(), 1, 1), w, h, words).empty() && words.size() == 1 && words[0] >> 24 == a);
    }

    // Lo que no es un PNG entero se rechaza sin leer fuera del archivo.
    for (std::size_t n = 0; n + 12 < good.size(); ++n) CHECK(!load(Bytes(good.begin(), good.begin() + static_cast<std::ptrdiff_t>(n)), w, h, words).empty());
    Bytes bad = good;
    bad[16] = 0x7F;  // 2 mil millones de columnas
    CHECK(!load(bad, w, h, words).empty());
    bad = good, bad[28] = 1;
    CHECK(load(bad, w, h, words).find("interlaced") != std::string::npos);
    for (std::size_t i = 8; i < good.size(); ++i) bad = good, bad[i] ^= 0xFF, load(bad, w, h, words);  // roto en cualquier byte: no se cae
    std::string why;
    CHECK(!textures::load_png((dir / "no_esta.png").string(), w, h, words, why) && !why.empty());

    // El mismo tamano pasa igual, y el borde se repite en lo que sobra.
    const Words two = {0x80000001u, 0x80000002u, 0x80000003u, 0x80000004u};
    CHECK(textures::fit(two, 2, 2, 2, 2, 3, 3) == Words({0x80000001u, 0x80000002u, 0x80000002u, 0x80000003u, 0x80000004u, 0x80000004u, 0x80000003u, 0x80000004u, 0x80000004u}));
    // Agrandar o achicar un color parejo no lo cambia; lo transparente no tine a lo opaco.
    const Words flat(16, 0x80204060u);
    CHECK(textures::fit(flat, 4, 4, 8, 8, 8, 8) == Words(64, 0x80204060u) && textures::fit(flat, 4, 4, 2, 2, 2, 2) == Words(4, 0x80204060u));
    for (const std::uint32_t v : textures::fit({0x80204060u, 0x000000FFu}, 2, 1, 4, 1, 4, 1)) CHECK(v >> 24 == 0 || (v & 0xFFFFFFu) == 0x204060u);

    // El hash depende del largo y de cada byte, y nunca es 0 (0 quiere decir "sin paleta").
    const Bytes a = {1, 2, 3, 4, 5, 6, 7, 8, 9}, zero(9);
    Bytes b = a;
    b[8] ^= 1;
    CHECK(textures::bytes(a.data(), 9) == textures::bytes(Bytes(a).data(), 9) && textures::bytes(a.data(), 9) != textures::bytes(b.data(), 9));
    CHECK(textures::bytes(zero.data(), 8) != textures::bytes(zero.data(), 9) && textures::bytes(zero.data(), 0) != 0);
    return finish();
}
