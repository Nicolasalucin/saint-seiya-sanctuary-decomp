// Opciones gráficas del jugador, en saves/saintseiya.ini: una línea "clave = valor" por opción. Ninguna recorta efectos.
#pragma once

#include "platform/platform.hpp"

#include <cstdint>
#include <filesystem>
#include <map>
#include <optional>
#include <string>
#include <utility>
#include <vector>

namespace app {

enum class Aspect { wide, classic };  // "16:9": toda la ventana, con más campo visual a los lados; "4:3": la imagen original

enum class Menus { fill, classic };   // «Menús en 16:9»: las imágenes 2D de pantalla entera sin bandas (recortadas arriba y abajo), o completas en 4:3 con bandas

// Cuántas imágenes por segundo, como mucho, con la interpolación encendida. vsync: las del monitor, sin cortes en la imagen.
enum class Limit { vsync, fps50, fps60, fps120, fps144, unlimited };

// Resolución interna: cuántas muestras se dibujan por cada pixel del juego. x1_5 son 2 a lo ancho y 1 a lo alto: la mitad del trabajo de x2.
enum class Scale { x1, x1_5, x2, x3, x4 };

// Cómo se agranda la imagen hasta la ventana. sharp: cúbica con un afilado suave (bordes y letras nítidos); pixels: pixeles duros; soft: un
// suavizado parejo. Solo cambia lo que se ve en la ventana: las capturas y la pelea son las mismas.
enum class Look { sharp, pixels, soft };

#ifdef __ANDROID__
inline constexpr bool kPhone = true;
#else
inline constexpr bool kPhone = false;
#endif

// MOD-HOOK: valores de fabrica de cada opcion; rigen cuando saintseiya.ini no existe o no trae la clave.
// Una opcion nueva se agrega aca y en parse_settings / settings_text (settings.cpp).
struct Settings {
    bool fullscreen = true;
    Aspect aspect = Aspect::wide;
    Menus menus = Menus::fill;  // no cambia nada con aspecto 4:3
    platform::Backend backend = platform::Backend::automatic;
    bool interpolation = true;  // imágenes intermedias; el juego sigue a su cadencia
    Limit limit = kPhone ? Limit::fps60 : Limit::vsync;
    std::uint32_t hz = 50;  // pasos de la consola por segundo: 50 el disco europeo, 60 el japones. El juego cuenta el tiempo con ellos: la velocidad es la misma, con mas pasos
    Scale scale = Scale::x1;
    Look look = Look::sharp;
    std::uint16_t online_port = 47201;             // donde espera la sala que crea este jugador (UDP)
    std::optional<std::uint32_t> online_delay;     // cuadros (60 por segundo) entre el mando y el juego; vacío: según el ping
    std::string online_address = "127.0.0.1:47201";  // la última sala a la que se unió
    std::vector<std::string> mods;                   // carpetas activas de mods/, la de más prioridad primero
    bool fps_counter = false;  // contador de imágenes por segundo arriba a la izquierda
    bool audio_hd = false;     // mezcla en coma flotante con limitador suave (PS2_AUDIO_HD); el estado del chip de sonido no cambia
    bool light_particles = false;  // como --light-particles: polvo y escombros mas livianos (PS2_LIGHT_PARTICLES)
    bool keyboard_p2 = false;  // como --teclado-2p
    // Graficos mejorados: tres interruptores independientes. MOD-HOOK: el valor de fabrica de cada uno; con los tres apagados el juego se dibuja como en
    // la consola («PS2 fiel», F-0261, F-0268). Necesitan dibujar por la placa: no andan con opengl, gdi ni gl1.
    bool armor_sheen = false;                   // brillo metalico de las armaduras
    std::uint32_t armor_sheen_percent = 100;    // su intensidad, de 0 a 100
    bool armor_damage = false;                  // desgaste, grietas, marcas de los golpes y pedazos que se sueltan
    std::uint32_t armor_damage_percent = 100;   // cuanto se nota, de 0 a 100
    bool blood = false;                         // sangre de los ataques que hacen sangrar
    bool card_mix = false;                      // experimental (F-0270): la placa mezcla los cuadros intermedios; solo con alguno de los tres y mas de 60 FPS
    std::map<std::string, std::string> keys;  // teclas del jugador 1 cambiadas: botón (platform::kKeyButtons) -> nombre de la tecla en SDL
    friend bool operator==(const Settings &, const Settings &) = default;
};

// Lee el texto; lo que no entiende queda en `problems` y vale lo que había.
Settings parse_settings(const std::string &text, std::vector<std::string> &problems);
std::string settings_text(const Settings &s);
Settings load_settings(const std::filesystem::path &file, std::vector<std::string> &problems);  // sin archivo: lo de siempre
bool save_settings(const std::filesystem::path &file, const Settings &s);

std::optional<Aspect> parse_aspect(const std::string &text);
std::optional<Menus> parse_menus(const std::string &text);  // "completa" o "clasico"

std::optional<Limit> parse_limit(const std::string &text);  // "vsync", "50", "60", "120", "144" o "ilimitado"
const char *limit_name(Limit limit);
Limit next_limit(Limit limit);
double limit_rate(Limit limit, double refresh);  // imágenes por segundo; 0: sin límite

std::optional<std::uint16_t> parse_port(const std::string &text);                  // 1 a 65535
std::optional<std::optional<std::uint32_t>> parse_delay(const std::string &text);  // "auto" o de 0 a 8

std::optional<Scale> parse_scale(const std::string &text);  // "1x", "1.5x", "2x", "3x" o "4x"
const char *scale_name(Scale scale);
std::uint32_t scale_code(Scale scale);  // lo que espera ps2::set_video_scale

std::optional<Look> parse_look(const std::string &text);  // "nitida", "pixeles" o "suave"
const char *look_name(Look look);
Look next_look(Look look);
std::uint32_t look_code(Look look);  // lo que espera ps2::set_video_options

std::optional<std::uint32_t> parse_percent(const std::string &text);  // de 0 a 100
// Las variables del runtime que encienden el mod de graficos segun las opciones; vacia con los tres apagados.
std::vector<std::pair<std::string, std::string>> armor_switches(const Settings &s);

// La proporción a la que se dibuja: en 4:3, 4/3; en 16:9, la de la ventana entre 4/3 y 21/9 (fuera de eso quedan bandas negras).
float picture_aspect(Aspect aspect, std::uint32_t width, std::uint32_t height);

}
