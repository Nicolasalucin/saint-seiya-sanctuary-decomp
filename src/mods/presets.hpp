// Lo que un mod con mod.json trae en config/: opciones de graficos y rendimiento, tiempos de Big Bang Attack y personajes; y en shaders/ y latino/.
// Todo son datos con una lista cerrada de claves (docs/MODS_V091.md): lo que no se conoce se avisa y no se usa.
#pragma once

#include <array>
#include <cstdint>
#include <filesystem>
#include <optional>
#include <string>
#include <vector>

namespace mods {

// Las opciones que puede fijar un preset. Vacias: vale lo que eligio el jugador. No se guardan nunca en saintseiya.ini.
struct Preset {
    std::optional<bool> sheen, damage, bba_colors, audio_hd, low_power;
    std::optional<std::uint32_t> blood;                          // 0 no, 1 sutil, 2 intensa
    std::optional<std::uint32_t> sheen_percent, damage_percent;  // 0 a 100
    std::optional<std::string> scale;            // "1x", "1.5x", "2x", "3x" o "4x"
    std::optional<std::string> particles;        // "auto", "todas", "menos" o "pocas"
    std::optional<int> disc_ram_mb;              // 0 a 1024
    std::optional<double> bloom, contrast, saturation, tones;  // la imagen final de los graficos mejorados con --renderer=native
    std::optional<std::array<double, 4>> numbers;              // "parametros": cuatro numeros para el shaders/blit.wgsl del mod
};
// Suma a `to` lo que falte: el primer mod que fija una opcion manda. Un valor malo se avisa y no tapa al del mod siguiente.
void read_preset(const std::string &text, const std::string &from, Preset &to, std::vector<std::string> &notes);
// Lo que lee el motor: PS2_NATIVE_LOOK ("bloom contraste saturacion tonos") y PS2_NATIVE_USER. Vacios: ningun mod pide nada.
std::string look_text(const Preset &p);
std::string numbers_text(const Preset &p);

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

// config/bba_palettes.json: los colores de los Big Bang Attack en los graficos mejorados de --renderer=native. Un color que falta es el de fabrica.
struct BbaPalette {
    int character = 0, attack = -1;  // 0 a 23; 0 a 2, o -1 para los tres
    std::string core, color, dark;   // rrggbb: el centro, la luz de alrededor y la sombra
    int strength = 100;              // 0 a 100; con 0, el ataque se ve como en la consola
};
bool read_palettes(const std::string &text, std::vector<BbaPalette> &out, std::string &why);  // todo o nada
std::string palette_table(const std::vector<BbaPalette> &palettes);  // PS2_BBA_PALETTES: "0,1,fff2c8,4899ff,050d29,100;..."; el ultimo de cada ataque manda

// Todo lo de los mods activos con mod.json, el de mas prioridad primero.
struct Extras {
    Preset preset;
    std::vector<BbaScript> bba;
    std::vector<BbaPalette> palettes;                        // el mod de mas prioridad, al final: es el que manda
    std::vector<std::filesystem::path> characters;           // carpetas config/characters
    std::vector<std::filesystem::path> gs_shaders, screens;  // shaders/gs.wgsl y shaders/blit.wgsl, en orden: si el primero no compila, el que sigue
    std::filesystem::path latino;                            // carpeta latino/ (textos), vacia si nadie la trae
    std::vector<std::string> online_unsafe;                  // los que dicen online_safe: false
    std::vector<std::string> notes;
};
Extras read_extras(const std::filesystem::path &folder, const std::vector<std::string> &active);

// shaders/gs.wgsl es el programa con que la placa imita al GS. Con `renderer` = native no hay GS que imitar: ese archivo no se prueba ni se usa, y
// cada uno queda dicho en `notes`. Con los otros dibujadores vuelven todos. Los demas archivos del mod valen igual en los tres.
std::vector<std::filesystem::path> gs_shaders_for(const std::string &renderer, const std::vector<std::filesystem::path> &files, std::vector<std::string> &notes);

}  // namespace mods
