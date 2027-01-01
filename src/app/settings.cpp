#include "settings.hpp"

#include "mods/cascade.hpp"

#include <algorithm>
#include <charconv>
#include <cstdlib>
#include <fstream>
#include <iterator>
#include <sstream>

namespace app {

std::optional<Aspect> parse_aspect(const std::string &text) {
    if (text == "16:9") return Aspect::wide;
    if (text == "4:3") return Aspect::classic;
    if (text == "auto") return Aspect::fit;
    return std::nullopt;
}

std::optional<Menus> parse_menus(const std::string &text) {
    if (text == "completa") return Menus::fill;
    if (text == "clasico") return Menus::classic;
    return std::nullopt;
}

namespace {
// Nombres en saintseiya.ini, en el mismo orden que los enum Limit, Scale y Look: el indice es el valor del enum.
// MOD-HOOK: un limite, escala o modo de imagen nuevo va aqui, en su enum y en limit_rate / scale_code / look_code.
constexpr const char *kLimits[] = {"vsync", "50", "60", "120", "144", "ilimitado"};
constexpr const char *kScales[] = {"1x", "1.5x", "2x", "3x", "4x"};
constexpr const char *kLooks[] = {"nitida", "pixeles", "suave"};
}

std::optional<Look> parse_look(const std::string &text) {
    for (std::size_t i = 0; i < std::size(kLooks); ++i)
        if (text == kLooks[i]) return static_cast<Look>(i);
    return std::nullopt;
}

const char *look_name(Look look) { return kLooks[static_cast<std::size_t>(look)]; }
Look next_look(Look look) { return static_cast<Look>((static_cast<std::size_t>(look) + 1) % std::size(kLooks)); }

std::uint32_t look_code(Look look) {
    constexpr std::uint32_t kCodes[] = {4, 0, 2};  // ps2/video.hpp: bit 2 la cúbica afilada; 0 los pixeles duros; bit 1 el suavizado
    return kCodes[static_cast<std::size_t>(look)];
}

std::optional<Saving> parse_saving(const std::string &text) {
    for (const Saving s : {Saving::automatic, Saving::none, Saving::medium, Saving::most})
        if (text == saving_name(s)) return s;
    return std::nullopt;
}
const char *saving_name(Saving saving) {
    constexpr const char *kNames[] = {"auto", "no", "medio", "maximo"};
    return kNames[static_cast<std::size_t>(saving)];
}
Particles particles_with(Saving saving, Particles particles) {
    if (particles != Particles::automatic) return particles;
    return saving == Saving::most ? Particles::few : saving == Saving::medium ? Particles::fewer : particles;
}
Goal goal_with(Saving saving, Goal goal) { return goal == Goal::automatic && saving == Saving::most ? Goal::fps25 : goal; }
const char *saving_variable(Saving saving) { return saving == Saving::automatic ? "auto" : saving == Saving::none ? "0" : saving == Saving::medium ? "1" : "2"; }

std::optional<Particles> parse_particles(const std::string &text) {
    for (const Particles p : {Particles::automatic, Particles::all, Particles::fewer, Particles::few})
        if (text == particles_name(p)) return p;
    return std::nullopt;
}
const char *particles_name(Particles particles) {
    constexpr const char *kNames[] = {"auto", "todas", "menos", "pocas"};
    return kNames[static_cast<std::size_t>(particles)];
}
int most_refreshes(const std::string &asked, bool skip_pictures) {
    if (!asked.empty()) return std::clamp(std::atoi(asked.c_str()), 0, 8);
    return skip_pictures ? 6 : 0;
}

const char *particles_variable(Particles particles, bool phone, std::uint64_t ram_mb) {
    constexpr std::uint64_t kLittle = 2300;  // MOD-HOOK: los telefonos vendidos como de 2 GB dicen entre 1.800 y 2.000
    if (particles == Particles::automatic) return phone && ram_mb && ram_mb <= kLittle ? "1" : "auto";
    return particles == Particles::few ? "2" : particles == Particles::fewer ? "1" : "0";
}

std::optional<Limit> parse_limit(const std::string &text) {
    for (std::size_t i = 0; i < std::size(kLimits); ++i)
        if (text == kLimits[i]) return static_cast<Limit>(i);
    return std::nullopt;
}

const char *limit_name(Limit limit) { return kLimits[static_cast<std::size_t>(limit)]; }
Limit next_limit(Limit limit) { return static_cast<Limit>((static_cast<std::size_t>(limit) + 1) % std::size(kLimits)); }

namespace {
constexpr const char *kGoals[] = {"auto", "60", "50", "25"};  // en el orden de Goal
}
std::optional<Goal> parse_goal(const std::string &text) {
    for (std::size_t i = 0; i < std::size(kGoals); ++i)
        if (text == kGoals[i]) return static_cast<Goal>(i);
    return std::nullopt;
}
const char *goal_name(Goal goal) { return kGoals[static_cast<std::size_t>(goal)]; }
bool goal_follows(Goal goal, std::string_view native_api, bool by_processor) {
    return goal == Goal::automatic && (kPhone || by_processor || !(native_api == "vulkan" || native_api == "d3d12" || native_api == "metal"));
}

double limit_rate(Limit limit, double refresh) {
    switch (limit) {
    // refresh en Hz; por debajo de 20 se toma como dato no valido del monitor y se usan 60
    case Limit::vsync: return refresh >= 20 ? refresh : 60;
    case Limit::fps50: return 50;
    case Limit::fps60: return 60;
    case Limit::fps120: return 120;
    case Limit::fps144: return 144;
    case Limit::unlimited: break;
    }
    return 0;
}

std::optional<Scale> parse_scale(const std::string &text) {
    for (std::size_t i = 0; i < std::size(kScales); ++i)
        if (text == kScales[i]) return static_cast<Scale>(i);
    return std::nullopt;
}

namespace {
std::optional<std::uint32_t> number(const std::string &text, std::uint32_t largest) {
    std::uint32_t v = 0;
    const char *const end = text.data() + text.size();
    const auto [at, error] = std::from_chars(text.data(), end, v);
    if (error != std::errc() || at != end || v > largest) return std::nullopt;
    return v;
}
}

std::optional<std::uint16_t> parse_port(const std::string &text) {
    const auto v = number(text, 65535);
    if (!v || !*v) return std::nullopt;
    return static_cast<std::uint16_t>(*v);
}

std::optional<std::optional<std::uint32_t>> parse_delay(const std::string &text) {
    if (text == "auto") return std::optional<std::uint32_t>();
    if (const auto v = number(text, 8)) return v;  // net::kMostDelay
    return std::nullopt;
}

std::optional<std::uint32_t> parse_percent(const std::string &text) { return number(text, 100); }

std::optional<std::uint32_t> parse_blood(const std::string &text) {
    if (text == "no") return 0u;
    if (text == "si" || text == "sí") return 2u;
    return text.size() == 1 ? number(text, 2) : std::nullopt;
}

std::vector<std::pair<std::string, std::string>> armor_switches(const Settings &s, bool native) {
    if (!s.armor_sheen && !s.armor_damage) return {};
    std::vector<std::pair<std::string, std::string>> out = {{"PS2_ARMOR_FINE", "1"}};
    // La misma forma de dibujar con la que se probaron las marcas y el brillo. --renderer=native ya dibuja todo con la placa.
    if (!native) out.insert(out.end(), {{"PS2_GPU_HW", "1"}, {"PS2_NATIVE_RENDER", "1"}, {"PS2_NATIVE_VIF", "1"}, {"PS2_NATIVE_MALLAS", "1"}});
    if (s.armor_sheen) out.insert(out.end(), {{"PS2_ARMOR_SHEEN", "1"}, {"PS2_ARMOR_SHEEN_AMOUNT", std::to_string(s.armor_sheen_percent)}});
    if (s.armor_damage) out.insert(out.end(), {{"PS2_ARMOR_DAMAGE", "1"}, {"PS2_ARMOR_DAMAGE_AMOUNT", std::to_string(s.armor_damage_percent)}});
    if (s.blood) out.emplace_back("PS2_BBA_BLOOD", std::to_string(s.blood));
    if (s.armor_sheen && !s.bba_colors) out.emplace_back("PS2_BBA_COLOURS", "0");
    return out;
}

const char *scale_name(Scale scale) { return kScales[static_cast<std::size_t>(scale)]; }

std::uint32_t scale_code(Scale scale) {
    constexpr std::uint32_t kCodes[] = {1, 21, 2, 3, 4};  // 21: 2 a lo ancho por 1 a lo alto (gpu::kScaleWide)
    return kCodes[static_cast<std::size_t>(scale)];
}

float picture_aspect(Aspect aspect, std::uint32_t width, std::uint32_t height, bool fighting) {
    // MOD-HOOK: proporcion minima y maxima en 16:9; subir kWidest abre mas campo visual en monitores ultra anchos. Un telefono queda en 16:9: en 20:9 los menus no
    // llegan a los bordes y se ve lo que el juego deja fuera de cuadro; en las franjas de los lados caen los controles tactiles. En la pelea nada de eso molesta.
    constexpr float kClassic = 4.0f / 3.0f, kWide = 16.0f / 9.0f, kWidest = 21.0f / 9.0f;
    if (aspect == Aspect::classic || !width || !height) return kClassic;
    return std::clamp(static_cast<float>(width) / static_cast<float>(height), kClassic, kPhone && !(aspect == Aspect::fit && fighting) ? kWide : kWidest);
}

std::uint32_t steps_per_second(std::uint32_t hz, std::string_view native_api, bool by_processor) {
    if (hz) return hz == 60 ? 60 : 50;
    return !kPhone && !by_processor && (native_api == "vulkan" || native_api == "d3d12" || native_api == "metal") ? 60 : 50;
}

Settings parse_settings(const std::string &text, std::vector<std::string> &problems) {
    Settings s;
    std::istringstream in(text);
    const auto trim = [](std::string t) {
        const auto a = t.find_first_not_of(" \t\r"), b = t.find_last_not_of(" \t\r");
        return a == std::string::npos ? std::string() : t.substr(a, b - a + 1);
    };
    // Cada rama exige clave y valor validos a la vez: si no, la linea entera termina en `problems`.
    // MOD-HOOK: claves que acepta saintseiya.ini; una nueva suma su rama aqui y su linea en settings_text.
    for (std::string line; std::getline(in, line);) {
        line = trim(line);
        if (line.empty() || line[0] == '#') continue;
        const auto equal = line.find('=');
        const std::string key = trim(line.substr(0, equal)), value = equal == std::string::npos ? "" : trim(line.substr(equal + 1));
        if (key == "pantalla" && (value == "completa" || value == "ventana")) s.fullscreen = kPhone || value == "completa";
        else if (const auto aspect = parse_aspect(value); key == "aspecto" && aspect) s.aspect = *aspect;
        else if (const auto menus = parse_menus(value); key == "menus" && menus) s.menus = *menus;
        else if (const auto backend = platform::parse_backend(value); key == "graficos" && backend) s.backend = *backend;
        else if ((key == "dibujador" && (value == "auto" || value == "clasico" || value == "nuevo")) || (key == "mezcla_en_placa" && (value == "si" || value == "no")))
            continue;  // opciones de antes de la 0.2.1, cuando habia dos dibujadores: un archivo viejo que las trae se lee igual y dibuja native
        else if (key == "interpolacion" && (value == "si" || value == "no")) s.interpolation = value == "si";
        else if (const auto limit = parse_limit(value); key == "limite_fps" && limit) s.limit = *limit;
        else if (const auto goal = parse_goal(value); key == "fps_objetivo" && goal) s.goal = *goal;
        else if (key == "frecuencia" && (value == "auto" || value == "50" || value == "60")) s.hz = value == "auto" ? 0 : value == "60" ? 60 : 50;
        else if (const auto scale = parse_scale(value); key == "escala" && scale) s.scale = *scale;
        else if (const auto look = parse_look(value); key == "imagen" && look) s.look = *look;
        else if (const auto port = parse_port(value); key == "online_puerto" && port) s.online_port = *port;
        else if (const auto delay = parse_delay(value); key == "online_retraso" && delay) s.online_delay = *delay;
        else if (key == "online_direccion" && !value.empty()) s.online_address = value;
        else if ((key == "contador_fps" || key == "audio_hd" || key == "teclado_2p") && (value == "si" || value == "no"))
            (key == "contador_fps" ? s.fps_counter : key == "audio_hd" ? s.audio_hd : s.keyboard_p2) = value == "si";
        else if (const auto particles = parse_particles(value); key == "particulas" && particles) s.particles = *particles;
        else if (const auto saving = parse_saving(value); key == "ahorro" && saving) s.saving = *saving;
        else if (key == "saltar_imagenes" && (value == "auto" || value == "no")) s.skip_pictures = value == "auto";
        else if (key == "pista" && !value.empty() && value.size() <= 200) s.track = value;
        else if (key == "bgm_show_all" && (value == "0" || value == "1" || value == "si" || value == "no")) s.all_tracks = value == "1" || value == "si";
        else if (key == "efectos_ligeros" && (value == "si" || value == "no")) s.particles = value == "si" ? Particles::fewer : Particles::automatic;  // como se llamaba antes
        else if ((key == "brillo_armaduras" || key == "danio_armaduras") && (value == "si" || value == "no"))
            (key == "brillo_armaduras" ? s.armor_sheen : s.armor_damage) = value == "si";
        else if (const auto blood = parse_blood(value); key == "sangre" && blood) s.blood = *blood;
        else if (key == "bba_colores" && (value == "si" || value == "no")) s.bba_colors = value == "si";
        else if (const auto percent = parse_percent(value); (key == "brillo_intensidad" || key == "danio_intensidad") && percent)
            (key == "brillo_intensidad" ? s.armor_sheen_percent : s.armor_damage_percent) = *percent;
        else if (key.rfind("tecla_", 0) == 0 && platform::key_button(key.substr(6)) >= 0 && platform::known_key(value)) s.keys[key.substr(6)] = value;
        else if (key == "mods" && equal != std::string::npos) {
            std::vector<std::string> bad;
            s.mods = mods::split_names(value, &bad);
            for (const std::string &name : bad) problems.push_back("mods = " + name);
        } else problems.push_back(line);
    }
    return s;
}

std::string settings_text(const Settings &s) {
    std::string names;
    for (const std::string &name : s.mods) names += (names.empty() ? "" : ", ") + name;
    std::string keys;
    for (const auto &[button, key] : s.keys) keys += "tecla_" + button + " = " + key + "\n";
    return std::string("# Opciones de saintseiya. Tambien se cambian en el juego: F11 pantalla completa, F10 aspecto, F9 menus, F8 interpolacion, F7 limite de FPS.\n"
                       "# aspecto: 16:9 = la forma de la ventana, hasta 21:9 en la PC; 4:3 = la de la consola; auto = como 16:9 y, en un telefono largo, toda la pantalla en la pelea.\n"
                       "# menus (Menus en 16:9): completa = pantalla completa sin bandas; clasico = 4:3 con bandas a los lados.\n"
                       "# interpolacion: si = imagenes intermedias entre las del juego, que sigue a su velocidad; no = las del juego solas.\n"
                       "# limite_fps (con interpolacion): vsync, 50, 60, 120, 144 o ilimitado.\n"
                       "# fps_objetivo: 60 = las que diga limite_fps; 50 = hasta 50 por segundo; 25 = en la pelea, una cada dos pasos del juego, la mas liviana y pareja (los menus y las cargas, hasta 50); auto = 60 y, en un telefono o con OpenGL, 25 en la pelea mientras no alcance. El juego va a la misma velocidad.\n"
                       "# graficos: con que dibuja la placa. auto = Vulkan o Direct3D 12 y, si no los tiene, OpenGL 3.3, 2.1 y 1.1; vulkan, dx12, opengl (3.3), gl2 (2.1) o gl1 (1.1).\n"
                       "# frecuencia: 50 = la del disco europeo; 60 = la de la version japonesa: el mismo tiempo en pasos mas cortos; auto = 60 en una PC con Vulkan o Direct3D 12, 50 en los telefonos y con OpenGL. Vale al volver a abrir el juego; ONLINE va siempre a 60.\n"
                       "# escala (resolucion interna): 1x la del juego, la mas liviana; 1.5x el doble de detalle a lo ancho; 2x, 3x y 4x esas veces en los dos sentidos.\n"
                       "# imagen (F6): nitida = agrandada con bordes y letras nitidos; pixeles = pixeles duros; suave = suavizada pareja.\n"
                       "# online_puerto: el puerto UDP de la sala que crea este jugador. online_retraso: auto, o de 0 a 8 cuadros (60 por segundo).\n"
                       "# mods: carpetas de mods/ en uso, separadas por comas; la primera tiene prioridad. Ejemplo: mods = DoblajeLatino, TexturasHD\n"
                       "# contador_fps, audio_hd y teclado_2p: si o no. tecla_<boton> = <tecla>: el teclado del jugador 1 (lo arma el launcher).\n"
                       "# brillo_armaduras y danio_armaduras (graficos mejorados): si o no, cada uno por su lado; los dos en no = PS2 fiel.\n"
                       "# sangre (con brillo_armaduras o danio_armaduras en si): 0 = no; 1 = sutil; 2 = intensa.\n"
                       "# brillo_intensidad y danio_intensidad: de 0 a 100. Valen al volver a abrir el juego.\n"
                       "# bba_colores (con brillo_armaduras = si): si = la luz de cada Big Bang Attack con el color de quien lo hace; no = como en la consola.\n"
                       "# particulas: auto (segun la placa y el telefono), todas, menos (la mitad del polvo, el humo y las chispas) o pocas (una de cada cuatro).\n"
                       "# ahorro, para un equipo viejo: no; medio = con OpenGL, la imagen a 3/4 de tamanio, y menos particulas; maximo = a la mitad, pocas particulas y 25 imagenes por segundo; auto = segun la placa. Vale al volver a abrir el juego.\n"
                       "# pista (la musica de las peleas): escenario = la que le toca a cada uno; azar = otra en cada pelea; o la que se eligio en la seleccion de escenario con L1 y R1.\n"
                       "# bgm_show_all: 0 = la lista trae la musica de verdad; 1 = todo lo de la carpeta BGM del disco (escenas, fanfarrias, menus y cortes). Los nombres se cambian en mods/bgm_titulos.json.\n") +
           "pantalla = " + (s.fullscreen ? "completa" : "ventana") + "\n" + "aspecto = " + (s.aspect == Aspect::wide ? "16:9" : s.aspect == Aspect::fit ? "auto" : "4:3") + "\n" +
           "menus = " + (s.menus == Menus::fill ? "completa" : "clasico") + "\n" +
           "graficos = " + platform::backend_name(s.backend) + "\n" +
           "interpolacion = " + (s.interpolation ? "si" : "no") + "\n" + "limite_fps = " + limit_name(s.limit) + "\n" + "fps_objetivo = " + goal_name(s.goal) + "\n" + "frecuencia = " + (s.hz ? std::to_string(s.hz) : "auto") + "\n" + "escala = " + scale_name(s.scale) + "\n" + "imagen = " + look_name(s.look) + "\n" +
           "online_puerto = " + std::to_string(s.online_port) + "\n" + "online_retraso = " + (s.online_delay ? std::to_string(*s.online_delay) : "auto") + "\n" +
           "online_direccion = " + s.online_address + "\n" + "mods = " + names + "\n" + "contador_fps = " + (s.fps_counter ? "si" : "no") + "\n" +
           "audio_hd = " + (s.audio_hd ? "si" : "no") + "\n" + "particulas = " + particles_name(s.particles) + "\n" + "ahorro = " + saving_name(s.saving) + "\n" + "saltar_imagenes = " + (s.skip_pictures ? "auto" : "no") + "\n" + "pista = " + s.track + "\n" + "bgm_show_all = " + (s.all_tracks ? "1" : "0") + "\n" + "teclado_2p = " + (s.keyboard_p2 ? "si" : "no") + "\n" +
           "brillo_armaduras = " + (s.armor_sheen ? "si" : "no") + "\n" + "brillo_intensidad = " + std::to_string(s.armor_sheen_percent) + "\n" +
           "danio_armaduras = " + (s.armor_damage ? "si" : "no") + "\n" + "danio_intensidad = " + std::to_string(s.armor_damage_percent) + "\n" + "sangre = " + std::to_string(s.blood) + "\n" + "bba_colores = " + (s.bba_colors ? "si" : "no") + "\n" +
           keys;
}

Settings load_settings(const std::filesystem::path &file, std::vector<std::string> &problems) {
    std::ifstream in(file);
    return parse_settings(std::string(std::istreambuf_iterator<char>(in), {}), problems);
}

bool save_settings(const std::filesystem::path &file, const Settings &s) {
    std::ofstream out(file, std::ios::trunc);
    out << settings_text(s);
    return static_cast<bool>(out.flush());
}

}
