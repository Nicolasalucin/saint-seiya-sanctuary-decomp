#include "settings.hpp"

#include "mods/cascade.hpp"

#include <algorithm>
#include <charconv>
#include <fstream>
#include <iterator>
#include <sstream>

namespace app {

std::optional<Aspect> parse_aspect(const std::string &text) {
    if (text == "16:9") return Aspect::wide;
    if (text == "4:3") return Aspect::classic;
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

std::optional<Limit> parse_limit(const std::string &text) {
    for (std::size_t i = 0; i < std::size(kLimits); ++i)
        if (text == kLimits[i]) return static_cast<Limit>(i);
    return std::nullopt;
}

const char *limit_name(Limit limit) { return kLimits[static_cast<std::size_t>(limit)]; }
Limit next_limit(Limit limit) { return static_cast<Limit>((static_cast<std::size_t>(limit) + 1) % std::size(kLimits)); }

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

std::vector<std::pair<std::string, std::string>> armor_switches(const Settings &s) {
    if (!s.armor_sheen && !s.armor_damage && !s.blood) return {};
    // La misma forma de dibujar con la que se probaron las marcas y el brillo.
    std::vector<std::pair<std::string, std::string>> out = {{"PS2_GPU_HW", "1"}, {"PS2_NATIVE_RENDER", "1"}, {"PS2_NATIVE_VIF", "1"}, {"PS2_NATIVE_MALLAS", "1"}, {"PS2_ARMOR_FINE", "1"}};
    if (s.armor_sheen) out.insert(out.end(), {{"PS2_ARMOR_SHEEN", "1"}, {"PS2_ARMOR_SHEEN_AMOUNT", std::to_string(s.armor_sheen_percent)}});
    if (s.armor_damage) out.insert(out.end(), {{"PS2_ARMOR_DAMAGE", "1"}, {"PS2_ARMOR_DAMAGE_AMOUNT", std::to_string(s.armor_damage_percent)}});
    if (s.blood) out.emplace_back("PS2_BBA_BLOOD", "1");
    if (s.card_mix) out.emplace_back("PS2_INTERP_GPU", "1");
    return out;
}

const char *scale_name(Scale scale) { return kScales[static_cast<std::size_t>(scale)]; }

std::uint32_t scale_code(Scale scale) {
    constexpr std::uint32_t kCodes[] = {1, 21, 2, 3, 4};  // 21: 2 a lo ancho por 1 a lo alto (gpu::kScaleWide)
    return kCodes[static_cast<std::size_t>(scale)];
}

float picture_aspect(Aspect aspect, std::uint32_t width, std::uint32_t height) {
    // MOD-HOOK: proporcion minima y maxima en 16:9; subir kWidest abre mas campo visual en monitores ultra anchos. Un telefono queda en 16:9: en 20:9 los menus no
    // llegan a los bordes y se ve lo que el juego deja fuera de cuadro; en las franjas de los lados caen los controles tactiles.
    constexpr float kClassic = 4.0f / 3.0f, kWidest = kPhone ? 16.0f / 9.0f : 21.0f / 9.0f;
    if (aspect == Aspect::classic || !width || !height) return kClassic;
    return std::clamp(static_cast<float>(width) / static_cast<float>(height), kClassic, kWidest);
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
        else if (key == "interpolacion" && (value == "si" || value == "no")) s.interpolation = value == "si";
        else if (const auto limit = parse_limit(value); key == "limite_fps" && limit) s.limit = *limit;
        else if (key == "frecuencia" && (value == "50" || value == "60")) s.hz = value == "60" ? 60 : 50;
        else if (const auto scale = parse_scale(value); key == "escala" && scale) s.scale = *scale;
        else if (const auto look = parse_look(value); key == "imagen" && look) s.look = *look;
        else if (const auto port = parse_port(value); key == "online_puerto" && port) s.online_port = *port;
        else if (const auto delay = parse_delay(value); key == "online_retraso" && delay) s.online_delay = *delay;
        else if (key == "online_direccion" && !value.empty()) s.online_address = value;
        else if ((key == "contador_fps" || key == "audio_hd" || key == "efectos_ligeros" || key == "teclado_2p") && (value == "si" || value == "no"))
            (key == "contador_fps" ? s.fps_counter : key == "audio_hd" ? s.audio_hd : key == "efectos_ligeros" ? s.light_particles : s.keyboard_p2) = value == "si";
        else if ((key == "brillo_armaduras" || key == "danio_armaduras" || key == "sangre") && (value == "si" || value == "no"))
            (key == "brillo_armaduras" ? s.armor_sheen : key == "danio_armaduras" ? s.armor_damage : s.blood) = value == "si";
        else if (key == "mezcla_en_placa" && (value == "si" || value == "no")) s.card_mix = value == "si";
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
                       "# menus (Menus en 16:9): completa = pantalla completa sin bandas; clasico = 4:3 con bandas a los lados.\n"
                       "# interpolacion: si = imagenes intermedias entre las del juego, que sigue a su velocidad; no = las del juego solas.\n"
                       "# limite_fps (con interpolacion): vsync, 50, 60, 120, 144 o ilimitado.\n"
                       "# frecuencia: 50 = la del disco europeo; 60 = la de la version japonesa: el mismo tiempo en pasos mas cortos. Vale al volver a abrir el juego; ONLINE va siempre a 60.\n"
                       "# escala (resolucion interna): 1x la del juego, la mas liviana; 1.5x el doble de detalle a lo ancho; 2x, 3x y 4x esas veces en los dos sentidos.\n"
                       "# imagen (F6): nitida = agrandada con bordes y letras nitidos; pixeles = pixeles duros; suave = suavizada pareja.\n"
                       "# online_puerto: el puerto UDP de la sala que crea este jugador. online_retraso: auto, o de 0 a 8 cuadros (60 por segundo).\n"
                       "# mods: carpetas de mods/ en uso, separadas por comas; la primera tiene prioridad. Ejemplo: mods = DoblajeLatino, TexturasHD\n"
                       "# contador_fps, audio_hd, efectos_ligeros y teclado_2p: si o no. tecla_<boton> = <tecla>: el teclado del jugador 1 (lo arma el launcher).\n"
                       "# brillo_armaduras, danio_armaduras y sangre (graficos mejorados): si o no, cada uno por su lado; los tres en no = PS2 fiel.\n"
                       "# brillo_intensidad y danio_intensidad: de 0 a 100. Valen al volver a abrir el juego.\n"
                       "# mezcla_en_placa (experimental): si o no. La placa arma los cuadros intermedios; solo con graficos mejorados a 120 FPS o mas (F7), hasta 1,8 GB de VRAM.\n") +
           "pantalla = " + (s.fullscreen ? "completa" : "ventana") + "\n" + "aspecto = " + (s.aspect == Aspect::wide ? "16:9" : "4:3") + "\n" +
           "menus = " + (s.menus == Menus::fill ? "completa" : "clasico") + "\n" +
           "graficos = " + platform::backend_name(s.backend) + "\n" +
           "interpolacion = " + (s.interpolation ? "si" : "no") + "\n" + "limite_fps = " + limit_name(s.limit) + "\n" + "frecuencia = " + std::to_string(s.hz) + "\n" + "escala = " + scale_name(s.scale) + "\n" + "imagen = " + look_name(s.look) + "\n" +
           "online_puerto = " + std::to_string(s.online_port) + "\n" + "online_retraso = " + (s.online_delay ? std::to_string(*s.online_delay) : "auto") + "\n" +
           "online_direccion = " + s.online_address + "\n" + "mods = " + names + "\n" + "contador_fps = " + (s.fps_counter ? "si" : "no") + "\n" +
           "audio_hd = " + (s.audio_hd ? "si" : "no") + "\n" + "efectos_ligeros = " + (s.light_particles ? "si" : "no") + "\n" + "teclado_2p = " + (s.keyboard_p2 ? "si" : "no") + "\n" +
           "brillo_armaduras = " + (s.armor_sheen ? "si" : "no") + "\n" + "brillo_intensidad = " + std::to_string(s.armor_sheen_percent) + "\n" +
           "danio_armaduras = " + (s.armor_damage ? "si" : "no") + "\n" + "danio_intensidad = " + std::to_string(s.armor_damage_percent) + "\n" + "sangre = " + (s.blood ? "si" : "no") + "\n" +
           "mezcla_en_placa = " + (s.card_mix ? "si" : "no") + "\n" + keys;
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
