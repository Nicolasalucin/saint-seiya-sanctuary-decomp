// Núcleo del launcher, sin ventana: las opciones que guarda en saves/saintseiya.ini (el mismo archivo que usa el juego), las teclas del
// jugador 1, los mods, y las órdenes para instalar y jugar. Todo relativo a la carpeta del programa.
#pragma once

#include <filesystem>
#include <map>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#include "mods/manifest.hpp"

namespace launcher {

namespace fs = std::filesystem;

// Una orden lista para lanzar: ejecutable, argumentos (sin el ejecutable), carpeta de trabajo y variables de entorno a agregar.
struct Command {
    std::string exe;
    std::vector<std::string> args;
    std::string cwd;
    std::vector<std::pair<std::string, std::string>> env;
};

std::string quote_windows(const std::string &arg);  // reglas de CommandLineToArgvW
std::string quote_posix(const std::string &arg);

std::string utf8(const fs::path &p);
fs::path from_utf8(const std::string &s);

// La carpeta del programa: saintseiya.exe, launcher.exe, assets/ (lo instalado), saves/ y mods/.
fs::path game_exe(const fs::path &home);
fs::path ini_path(const fs::path &home);
bool installed(const fs::path &home);  // la instalación terminó (assets/disc_manifest.tsv)

// Las opciones de las pestañas. Por omisión, las del juego.
struct Options {
    bool fullscreen = true;
    bool wide = true;          // 16:9 (o auto: en la PC es lo mismo); si no, 4:3
    std::string scale = "1x";  // 1x, 2x, 3x, 4x (o 1.5x si venía así del archivo)
    bool sixty = true;         // 60 FPS (imágenes intermedias); si no, 50 como el original
    bool fps_counter = false;
    bool audio_hd = false;
    std::string particles = "auto";  // auto, todas, menos o pocas (particulas en el ini)
    std::string goal = "auto";  // fps_objetivo: auto, 60, 50 o 25
    std::string saving = "auto";  // ahorro: auto, no, medio o maximo
    bool skip_pictures = true;  // un equipo que no llega muestra menos imagenes y sigue a su velocidad
    bool textures = true;  // usar mods/textures
    bool mods = true;      // usar las demás carpetas de mods/ (audio, subtítulos)
    bool keyboard_p2 = false;
    // Graficos mejorados: dos interruptores independientes (brillo_armaduras, danio_armaduras), sus intensidades y la sangre
    bool armor_sheen = false, armor_damage = false;
    int blood = 2;            // sangre: 0 no, 1 sutil, 2 intensa; se ve con el brillo o el danio encendidos
    bool bba_colors = true;   // bba_colores: la luz de cada Big Bang Attack con el color de su personaje; va con el brillo
    int sheen_percent = 100;  // brillo_intensidad, de 0 a 100
    int damage_percent = 100;  // danio_intensidad, de 0 a 100
    std::string renderer = "auto";  // auto, vulkan, dx12, opengl, gl2 o gl1 (graficos en el ini)
    std::string steps = "auto";     // auto, 50 o 60: pasos del juego por segundo (frecuencia en el ini)
    std::map<std::string, std::string> keys;  // botón -> tecla de SDL, solo las que no son las de fábrica
    bool operator==(const Options &o) const;
    bool operator!=(const Options &o) const { return !(*this == o); }
};

// «PS2 fiel»: sin brillo ni danio (la sangre sola no se ve). choose_look() pasa de un aspecto al otro y no toca nada si ya es ese.
bool faithful(const Options &o);
void choose_look(Options &o, bool improved);

inline constexpr const char *kScales[] = {"1x", "2x", "3x", "4x"};
inline constexpr const char *kTexturesMod = "textures";

// Lo que dejó escrito el juego en saves/ahorro.txt si la última pelea no anduvo fluida: el ahorro que conviene y las imágenes por segundo que se vieron.
struct Advice {
    std::string saving;  // vacío: nada que decir
    int pictures = 0;
};
Advice read_advice(const std::string &text, const std::string &saving_now);  // nada si ya se ahorra eso o más, o si se eligió no ahorrar

// Lee las opciones del texto del ini (lo que falta vale lo de omisión).
Options read_options(const std::string &ini);
// El ini con las opciones nuevas. Cambia solo lo que difiere de lo que el texto ya decía (así sigue valiendo un limite_fps o una escala
// puestos a mano) y deja como estaban las demás líneas (online, imagen, menús...). La lista de mods se escribe siempre, con las carpetas de
// `folders` que correspondan.
std::string write_options(const std::string &ini, const Options &o, const std::vector<std::string> &folders);

// Los mods con mod.json (docs/MODS_V091.md): su orden y su estado se guardan en saves/mods_config.json.
fs::path mods_config_path(const fs::path &home);
struct ModList {
    mods::Catalog catalog;
    std::map<std::size_t, std::string> clashes;  // de mods::conflicts()
};
ModList read_mods(const fs::path &home, const Options &o);
// Con la carpeta sin ningún mod con mod.json no escribe nada. false si no se pudo guardar.
bool save_mods(const fs::path &home, const mods::Catalog &c);
void move_mod(mods::Catalog &c, std::size_t from, int step);  // -1 sube (más prioridad), 1 baja; los que no se pueden usar quedan al final
struct ModState {
    enum Kind { off, ready, blocked, clash, broken } kind;
    std::string text;
};
ModState mod_state(const ModList &list, std::size_t i, const std::string &renderer);

// Carpetas de mods/ sin mod.json (orden alfabético, sin las ocultas): las de siempre, por la clave mods del ini.
std::vector<std::string> mod_folders(const fs::path &home);
// La lista de "mods =" según los interruptores: las de audio y subtítulos primero, las texturas al final.
std::vector<std::string> active_mods(const Options &o, const std::vector<std::string> &folders);

// Las teclas del jugador 1: botón (en el ini, tecla_<boton>), nombre en pantalla y tecla de fábrica (nombre de SDL).
struct KeyButton {
    const char *id, *label, *key;
};
inline constexpr KeyButton kButtons[] = {
    {"arriba", "Arriba", "Up"}, {"abajo", "Abajo", "Down"}, {"izquierda", "Izquierda", "Left"}, {"derecha", "Derecha", "Right"},
    {"cruz", "Cruz", "K"},      {"circulo", "Círculo", "L"}, {"cuadrado", "Cuadrado", "J"},     {"triangulo", "Triángulo", "I"},
    {"l1", "L1", "Q"},          {"r1", "R1", "E"},           {"l2", "L2", "1"},                 {"r2", "R2", "3"},
    {"l3", "L3", "Z"},          {"r3", "R3", "C"},           {"start", "Start", "Return"},      {"select", "Select", "Backspace"}};
// La tecla que tiene ahora un botón ("" si no hay tal botón).
std::string key_of(const Options &o, const std::string &button);
// Las que el juego se reserva: F6 a F11, Alt (Alt+Enter), Escape y W/A/S/D (palanca izquierda).
bool reserved_key(const std::string &name);
// Pone la tecla al botón; si otro botón la tenía, se intercambian. false si la tecla está reservada o no hay tal botón.
bool assign_key(Options &o, const std::string &button, const std::string &name);

// Instalar desde la ISO (el juego la verifica, la extrae a assets/ y va diciendo el avance) y jugar (con lo del ini).
Command install_command(const fs::path &home, const fs::path &iso);
Command play_command(const fs::path &home);
// "[assets] instalando: 42 %" -> 42.
std::optional<int> install_percent(const std::string &line);
// Un error de la instalación, sin el prefijo, para mostrarlo; "" si la línea no lo es.
std::string install_problem(const std::string &line);
bool looks_like_iso(const fs::path &file);  // por la extensión

}  // namespace launcher
