// Las carpetas de mods/: que archivo reemplaza a cada uno del juego, y la carpeta de ejemplo para armar un mod.
//
// Un mod es una carpeta con las mismas rutas que el juego (las de assets/DATA/AFSDATA, sin ese prefijo). Dentro de ella:
//   RUTA/NOMBRE.EXT        reemplaza el archivo tal cual
//   RUTA/NOMBRE.wav, .ogg o .flac  reemplaza el sonido RUTA/NOMBRE.ADX
//   SE/SE_BATTLEVOICE_05/12.wav, .ogg o .flac  reemplaza la muestra 12 del banco de gritos 05 (docs/SE_BATTLEVOICE_OVERRIDE.md)
//   RUTA/NOMBRE.png        reemplaza la imagen de RUTA/NOMBRE.TPL o .TM2; .1.png, .2.png... las siguientes del mismo archivo
//   RUTA/NOMBRE.EXT.N.png  reemplaza la imagen N de cualquier otro archivo
//   ..._m.png, ..._r.png, ..._e.png  al lado de cualquiera de esas: cuanto tiene de metal, que tan aspero es y que luz propia da (con
//                          --renderer=native, Vulkan o Direct3D 12 y los graficos mejorados; docs/NATIVE_MODS_GUIDE.md)
// Con un mod.json adentro (docs/MODS_V091.md) esas rutas pueden ir tambien en audio/, text/, textures/ o video/.
#pragma once

#include "assets/asset_disc.hpp"

#include <array>
#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <functional>
#include <map>
#include <string>
#include <vector>

namespace mods {

using assets::GameFile;

struct Plan {
    struct Sound {
        std::string key;
        std::filesystem::path original, file;
        std::vector<std::filesystem::path> next;  // los de los mods que siguen, por si `file` esta dañado
    };
    struct Picture {
        std::string key;               // el archivo del juego que la trae
        std::size_t index = 0;         // que imagen es, dentro de el
        std::filesystem::path source;  // de donde sale la imagen que hay que reconocer: el original o el reemplazo
        std::filesystem::path png;     // vacia: solo trae mapas, sobre la imagen del juego
        std::vector<std::filesystem::path> next;
        std::array<std::filesystem::path, 3> maps{};  // _m, _r y _e, cada uno del mod de mas prioridad que lo trae
    };
    struct Bank {
        std::string key;               // el banco de gritos del combate
        std::filesystem::path source;  // el original o el reemplazo entero de otro mod
        std::size_t limit = 0;         // hasta cuantos bytes puede ocupar
        std::map<std::size_t, std::filesystem::path> samples;
        std::map<std::size_t, std::vector<std::filesystem::path>> next;
    };
    std::map<std::string, std::filesystem::path> files;  // clave en minusculas -> archivo que va tal cual
    std::vector<Sound> sounds;
    std::vector<Picture> pictures;
    std::vector<Bank> banks;
    std::vector<std::string> notes;
    bool empty() const { return files.empty() && sounds.empty() && pictures.empty() && banks.empty(); }
};

// Si sirve como nombre de un mod: una carpeta dentro de mods/, nunca otra ruta.
bool good_name(const std::string &name);
std::vector<std::string> split_names(const std::string &list, std::vector<std::string> *bad = nullptr);

// names: los mods activos, el de mas prioridad primero. Lo que ninguno trae queda como esta.
// Solo decide: no escribe nada; lo que no se usa queda explicado en Plan::notes.
Plan plan(const std::vector<GameFile> &game, const std::filesystem::path &folder, const std::vector<std::string> &names);

std::string picture_name(const std::string &key, std::size_t index);  // la ruta del PNG de una imagen del juego

struct Exported {
    std::size_t sounds = 0, pictures = 0, kept = 0, failed = 0;
};
// Escribe cada sonido en WAV y cada imagen en PNG, con las rutas que espera un mod. No pisa lo que ya esta. Lanza si no hay lugar o no se puede escribir.
Exported export_base(const std::vector<GameFile> &game, const std::filesystem::path &folder, unsigned threads,
                     const std::function<void(std::size_t done, std::size_t total)> &progress = {});

// Corre what(i) para cada i, en varios hilos. La primera excepcion para todo y se vuelve a lanzar.
void in_parallel(std::size_t count, unsigned threads, const std::function<void(std::size_t)> &what);
std::vector<std::uint8_t> read_file(const std::filesystem::path &file, std::size_t most = std::size_t(1) << 30);  // lanza
// Suma de todo el contenido (de a 8 bytes, igual en cualquier PC x86-64): para saber si dos jugadores tienen los mismos mods. Lanza si no se puede leer.
std::uint64_t file_sum(const std::filesystem::path &file);

}  // namespace mods
