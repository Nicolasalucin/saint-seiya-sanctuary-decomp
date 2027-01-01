// Opciones gráficas del jugador, en saves/saintseiya.ini: una línea "clave = valor" por opción. Ninguna recorta efectos.
#pragma once

#include "platform/platform.hpp"

#include <cstdint>
#include <filesystem>
#include <map>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace app {

// "16:9": toda la ventana, con más campo visual a los lados; "4:3": la imagen original. "auto": lo mismo que 16:9 y, en un teléfono largo, toda la pantalla durante la pelea.
enum class Aspect { wide, classic, fit };

enum class Menus { fill, classic };   // «Menús en 16:9»: las imágenes 2D de pantalla entera sin bandas (recortadas arriba y abajo), o completas en 4:3 con bandas

// Cuántas imágenes por segundo, como mucho, con la interpolación encendida. vsync: las del monitor, sin cortes en la imagen.
enum class Limit { vsync, fps50, fps60, fps120, fps144, unlimited };

// Resolución interna: cuántas muestras se dibujan por cada pixel del juego. x1_5 son 2 a lo ancho y 1 a lo alto: la mitad del trabajo de x2.
enum class Scale { x1, x1_5, x2, x3, x4 };

// Cómo se agranda la imagen hasta la ventana. sharp: cúbica con un afilado suave (bordes y letras nítidos); pixels: pixeles duros; soft: un
// suavizado parejo. Solo cambia lo que se ve en la ventana: las capturas y la pelea son las mismas.
enum class Look { sharp, pixels, soft };

// Cuántas de las partículas de una nube (polvo, humo, chispas, resplandores) se dibujan; las que quedan se ven más fuertes: la mitad o una de cada cuatro (PS2_PARTICLES;
// las muy grandes, una sobre otra, todavía menos, y las que no se llegan a ver, ninguna). `ref` y `fast` conocen una sola forma de sacar (PS2_LIGHT_PARTICLES).
enum class Particles { automatic, all, fewer, few };

// Cuántas imágenes por segundo se buscan (fps_objetivo). automatic: hasta donde llegue la pantalla y, en un teléfono o una placa vieja que no alcanza, 25 parejas, una cada dos
// pasos del juego. Las 25 son solo de la pelea: los menús y las cargas hacen todas sus imágenes (fps_goal.hpp). El juego va a la misma velocidad con cualquiera.
enum class Goal { automatic, fps60, fps50, fps25 };

// Cuánto se resigna para que un equipo viejo vaya más fluido (ahorro). medium: la imagen a 3/4 de tamaño (solo con OpenGL) y menos partículas; most: a la mitad, pocas
// partículas y 25 imágenes parejas por segundo. automatic: lo decide el dibujador según la placa (SS_NATIVE_SAVING, native/gl/gl_card.cpp). `particulas` y `fps_objetivo`
// elegidos a mano valen más. El juego va a la misma velocidad con cualquiera.
enum class Saving { automatic, none, medium, most };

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
    Goal goal = Goal::automatic;  // fps_objetivo; fps60: lo que diga `limit`, sin bajar nunca
    // MOD-HOOK: la frecuencia de fabrica. Pasos de la consola por segundo: 50 el disco europeo, 60 el japones. El juego cuenta el tiempo con ellos: la velocidad es la
    // misma, con mas pasos. 0 es `auto`: lo decide steps_per_second().
    std::uint32_t hz = 0;
    Scale scale = Scale::x1;
    Look look = Look::sharp;
    std::uint16_t online_port = 47201;             // donde espera la sala que crea este jugador (UDP)
    std::optional<std::uint32_t> online_delay;     // cuadros (60 por segundo) entre el mando y el juego; vacío: según el ping
    std::string online_address = "127.0.0.1:47201";  // la última sala a la que se unió
    std::vector<std::string> mods;                   // carpetas activas de mods/, la de más prioridad primero
    bool fps_counter = false;  // contador de imágenes por segundo arriba a la izquierda
    bool audio_hd = false;     // mezcla en coma flotante con limitador suave (PS2_AUDIO_HD); el estado del chip de sonido no cambia
    bool skip_pictures = true;  // saltar_imagenes = auto|no. MOD-HOOK: de fabrica
    Particles particles = Particles::automatic;  // MOD-HOOK: de fabrica; que quiere decir en cada equipo: particles_variable()
    Saving saving = Saving::automatic;  // ahorro. MOD-HOOK: de fabrica
    bool all_tracks = false;          // bgm_show_all: la lista de musica trae tambien las escenas, las fanfarrias y los cortes del disco
    std::string track = "escenario";  // la musica de las peleas: la del escenario, "azar" o el id de una pista (src/music); se elige en la seleccion de escenario
    bool keyboard_p2 = false;  // como --teclado-2p
    // Graficos mejorados. MOD-HOOK: el valor de fabrica de cada uno; sin brillo ni danio el juego se dibuja como en
    // la consola («PS2 fiel», F-0261, F-0268). Necesitan dibujar por la placa: no andan con opengl, gdi ni gl1.
    bool armor_sheen = false;                   // brillo metalico de las armaduras
    std::uint32_t armor_sheen_percent = 100;    // su intensidad, de 0 a 100
    bool armor_damage = false;                  // desgaste, grietas, marcas de los golpes y pedazos que se sueltan
    std::uint32_t armor_damage_percent = 100;   // cuanto se nota, de 0 a 100
    std::uint32_t blood = 2;                    // sangre: 0 no, 1 sutil, 2 intensa; se ve con el brillo o el danio encendidos
    bool bba_colors = true;                     // con el brillo prendido: la luz de cada Big Bang Attack con el color de su personaje
    std::map<std::string, std::string> keys;  // teclas del jugador 1 cambiadas: botón (platform::kKeyButtons) -> nombre de la tecla en SDL
    friend bool operator==(const Settings &, const Settings &) = default;
};

// Lee el texto; lo que no entiende queda en `problems` y vale lo que había.
Settings parse_settings(const std::string &text, std::vector<std::string> &problems);
std::string settings_text(const Settings &s);
Settings load_settings(const std::filesystem::path &file, std::vector<std::string> &problems);  // sin archivo: lo de siempre
bool save_settings(const std::filesystem::path &file, const Settings &s);

// Los pasos por segundo que valen: los que eligio el jugador o, con `auto`, 60 en una PC donde --renderer=native dibuja con Vulkan o Direct3D 12 y una placa de video, y
// 50 en todo lo demas: los telefonos, OpenGL, un equipo sin placa, el juego sin ventana y los otros dibujadores, que se comparan cuadro a cuadro a 50.
std::uint32_t steps_per_second(std::uint32_t hz, std::string_view native_api, bool by_processor);

std::optional<Aspect> parse_aspect(const std::string &text);
std::optional<Menus> parse_menus(const std::string &text);  // "completa" o "clasico"

std::optional<Limit> parse_limit(const std::string &text);  // "vsync", "50", "60", "120", "144" o "ilimitado"
const char *limit_name(Limit limit);
Limit next_limit(Limit limit);
double limit_rate(Limit limit, double refresh);  // imágenes por segundo; 0: sin límite

std::optional<Goal> parse_goal(const std::string &text);  // "auto", "60", "50" o "25"
const char *goal_name(Goal goal);
// Si con `auto` se puede bajar a 25 en la pelea: en los teléfonos, con OpenGL y en un equipo sin placa. En una PC con Vulkan o Direct3D 12 `auto` es 60, como siempre.
bool goal_follows(Goal goal, std::string_view native_api, bool by_processor);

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
std::optional<std::uint32_t> parse_blood(const std::string &text);    // "0", "1" o "2"; los de antes: "no" es 0 y "si", 2
// Las variables del runtime que encienden los graficos mejorados segun las opciones; vacia sin brillo ni danio (la sangre sola no los enciende).
std::vector<std::pair<std::string, std::string>> armor_switches(const Settings &s, bool native = false);

std::optional<Saving> parse_saving(const std::string &text);  // "auto", "no", "medio" o "maximo"
const char *saving_name(Saving saving);
// Lo que `ahorro` decide por las opciones que quedaron en automático; lo elegido a mano queda como está.
Particles particles_with(Saving saving, Particles particles);
Goal goal_with(Saving saving, Goal goal);
// Lo que se le pide al dibujador (SS_NATIVE_SAVING): cuánto se achica la imagen con OpenGL.
const char *saving_variable(Saving saving);

std::optional<Particles> parse_particles(const std::string &text);  // "auto", "todas", "menos" o "pocas"
const char *particles_name(Particles particles);
// Lo que se le pide al dibujador (PS2_PARTICLES). `auto`: menos en un teléfono con poca memoria (`ram_mb`, 0 = no se sabe); en el resto lo decide él según la placa: todas,
// o menos con OpenGL 2 y ES 2, o pocas con OpenGL 1.1 y ES 1.1.
const char *particles_variable(Particles particles, bool phone, std::uint64_t ram_mb);
// Si el equipo no llega: cada cuantos refrescos hace una imagen el juego, como mucho (0: todas). MOD-HOOK: con 6 un telefono de 2016 pelea a velocidad normal con 9 o 10
// imagenes por segundo; el juego original no pasa de unos 3 y ahi se vuelve lento (F-0290). `asked`: PS2_FOLLOW.
int most_refreshes(const std::string &asked, bool skip_pictures);

// La proporción a la que se dibuja: en 4:3, 4/3; en 16:9, la de la ventana entre 4/3 y 21/9 (fuera de eso quedan bandas negras). Un teléfono llega a 16:9 y pasa de ahí solo
// con `auto` y peleando.
float picture_aspect(Aspect aspect, std::uint32_t width, std::uint32_t height, bool fighting = false);

}
