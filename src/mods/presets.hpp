// Lo que un mod con mod.json trae en config/: opciones de graficos y rendimiento, tiempos de Big Bang Attack y personajes; y en shaders/ y latino/.
// Todo son datos con una lista cerrada de claves (docs/MODS_V091.md): lo que no se conoce se avisa y no se usa.
#pragma once

#include <cstdint>
#include <filesystem>
#include <optional>
#include <string>
#include <vector>

namespace mods {

// Las opciones que puede fijar un preset. Vacias: vale lo que eligio el jugador. No se guardan nunca en saintseiya.ini.
struct Preset {
    std::optional<bool> sheen, damage, blood, light_particles, audio_hd, low_power;
    std::optional<std::uint32_t> sheen_percent, damage_percent;  // 0 a 100
    std::optional<std::string> scale;            // "1x", "1.5x", "2x", "3x" o "4x"
    std::optional<int> disc_ram_mb;              // 0 a 1024
};
// Suma a `to` lo que falte: el primer mod que fija una opcion manda. Un valor malo se avisa y no tapa al del mod siguiente.
void read_preset(const std::string &text, const std::string &from, Preset &to, std::vector<std::string> &notes);

// config/bba_timings.json: en que momento de la cinematica de un Big Bang Attack se ve cada parte del danio. Lo mismo que la tabla kScripts del
// prototipo de danio progresivo (F-0264): 1 a 11 momentos que avanzan en tiempo y en danio y terminan en 64 y 64.
struct BbaBeat {
    float at = 0;
    int damage = 0, marks = 0;
};
struct BbaScript {
    int character = 0, attack = 0;  // id del personaje (0 a 59) y cual de sus tres (0 a 2)
    std::vector<BbaBeat> beats;
};
// MOD-HOOK: momentos por ataque en bba_timings.json; el mensaje de error de read_bba repite el 11.
inline constexpr std::size_t kMostBeats = 11;
bool read_bba(const std::string &text, std::vector<BbaScript> &out, std::string &why);  // todo o nada
std::string bba_table(const std::vector<BbaScript> &scripts);                          // "10,1,230:16:22|256:34:43|...;..."

// Todo lo de los mods activos con mod.json, el de mas prioridad primero.
struct Extras {
    Preset preset;
    std::vector<BbaScript> bba;
    std::vector<std::filesystem::path> characters;           // carpetas config/characters
    std::vector<std::filesystem::path> gs_shaders, screens;  // shaders/gs.wgsl y shaders/blit.wgsl, en orden: si el primero no compila, el que sigue
    std::filesystem::path latino;                            // carpeta latino/ (textos), vacia si nadie la trae
    std::vector<std::string> online_unsafe;                  // los que dicen online_safe: false
    std::vector<std::string> notes;
};
Extras read_extras(const std::filesystem::path &folder, const std::vector<std::string> &active);

}  // namespace mods
