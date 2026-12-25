// ss_mods_cli: la carpeta de ejemplo para armar un mod, y lo que cambia una lista de mods, sin abrir el juego.
#include "mods/cascade.hpp"

#include "assets/iso9660.hpp"
#include "mods/adx.hpp"

#include <algorithm>
#include <cstdio>
#include <map>
#include <thread>

int main(int argc, char **argv) {
    const std::string what = argc > 1 ? argv[1] : "";
    const unsigned threads = std::clamp(std::thread::hardware_concurrency() / 2, 1u, 8u);
    try {
        if (what == "export" && argc == 4) {
            const mods::Exported e = mods::export_base(assets::game_files(assets::path_of(argv[2])), assets::path_of(argv[3]), threads, [](std::size_t done, std::size_t total) {
                std::printf("\r%zu de %zu", done, total);
                std::fflush(stdout);
            });
            std::printf("\r%zu sonidos y %zu imagenes; %zu ya estaban, %zu no se entienden\n", e.sounds, e.pictures, e.kept, e.failed);
            return 0;
        }
        if (what == "plan" && argc == 5) {
            const mods::Plan p = mods::plan(assets::game_files(assets::path_of(argv[2])), assets::path_of(argv[3]), mods::split_names(argv[4]));
            for (const auto &[key, path] : p.files) std::printf("archivo\t%s\t%s\n", key.c_str(), assets::utf8(path).c_str());
            for (const auto &s : p.sounds) std::printf("sonido\t%s\t%s\n", s.key.c_str(), assets::utf8(s.file).c_str());
            for (const auto &s : p.pictures) std::printf("imagen\t%s\t%zu\t%s\n", s.key.c_str(), s.index, assets::utf8(s.png).c_str());
            for (const auto &b : p.banks)
                for (const auto &[index, path] : b.samples) std::printf("banco\t%s\t%zu\t%s\n", b.key.c_str(), index, assets::utf8(path).c_str());
            for (const std::string &note : p.notes) std::printf("nota\t%s\n", note.c_str());
            return 0;
        }
        if (what == "sounds" && argc == 3) {  // cuantos hay de cada forma
            std::map<std::string, int> shapes;
            for (const mods::GameFile &f : assets::game_files(assets::path_of(argv[2]))) {
                if (!assets::lower(f.key).ends_with(".adx")) continue;
                mods::Sound s;
                std::uint32_t count = 0;
                if (!mods::adx_head(mods::read_file(f.path), s, count)) ++shapes["no se entiende"];
                else ++shapes[std::to_string(s.channels) + " canales, " + std::to_string(s.rate) + " Hz" + (s.loop ? s.loop_start ? ", repite desde el medio" : ", repite entero" : "")];
            }
            for (const auto &[shape, count] : shapes) std::printf("%6d  %s\n", count, shape.c_str());
            return 0;
        }
    } catch (const std::exception &e) {
        std::fprintf(stderr, "error: %s\n", e.what());
        return 1;
    }
    std::fprintf(stderr, "ss_mods_cli export <assets> <carpeta>\nss_mods_cli plan <assets> <mods> <nombre,nombre>\nss_mods_cli sounds <assets>\n");
    return 2;
}
