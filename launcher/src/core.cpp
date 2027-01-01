#include "core.h"

#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <fstream>
#include <sstream>

namespace launcher {

std::string quote_windows(const std::string &arg) {
    // Reglas de CommandLineToArgvW: comillas si hay espacio, tab o comillas o está vacío; las barras antes de una comilla se duplican.
    if (!arg.empty() && arg.find_first_of(" \t\"") == std::string::npos) return arg;
    std::string out = "\"";
    size_t slashes = 0;
    for (char c : arg) {
        if (c == '\\') {
            ++slashes;
            continue;
        }
        if (c == '"') out.append(slashes * 2 + 1, '\\');
        else out.append(slashes, '\\');
        slashes = 0;
        out.push_back(c);
    }
    out.append(slashes * 2, '\\');
    out.push_back('"');
    return out;
}

std::string quote_posix(const std::string &arg) {
    if (!arg.empty() && arg.find_first_not_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-+=./:,@%") == std::string::npos) return arg;
    std::string out = "'";
    for (char c : arg) {
        if (c == '\'') out += "'\\''";
        else out.push_back(c);
    }
    return out + "'";
}

std::string utf8(const fs::path &p) {
    const auto s = p.u8string();
    return std::string(s.begin(), s.end());
}

fs::path from_utf8(const std::string &s) {
#if defined(__cpp_char8_t)
    return fs::path(std::u8string(s.begin(), s.end()));
#else
    return fs::u8path(s);
#endif
}

// MOD-HOOK: nombre del ejecutable del juego que lanza el launcher (tiene que estar en la misma carpeta).
fs::path game_exe(const fs::path &home) {
#ifdef _WIN32
    return home / "saintseiya.exe";
#else
    return home / "saintseiya";
#endif
}

fs::path ini_path(const fs::path &home) { return home / "saves" / "saintseiya.ini"; }

bool installed(const fs::path &home) {
    std::error_code error;
    return fs::is_regular_file(home / "assets" / "disc_manifest.tsv", error);
}

bool Options::operator==(const Options &o) const {
    return fullscreen == o.fullscreen && wide == o.wide && scale == o.scale && sixty == o.sixty && fps_counter == o.fps_counter && audio_hd == o.audio_hd && particles == o.particles && saving == o.saving && goal == o.goal && skip_pictures == o.skip_pictures &&
           textures == o.textures && mods == o.mods && keyboard_p2 == o.keyboard_p2 && renderer == o.renderer && steps == o.steps && keys == o.keys &&
           armor_sheen == o.armor_sheen && armor_damage == o.armor_damage && blood == o.blood && bba_colors == o.bba_colors && sheen_percent == o.sheen_percent && damage_percent == o.damage_percent;
}

bool faithful(const Options &o) { return !o.armor_sheen && !o.armor_damage; }

void choose_look(Options &o, bool improved) {
    if (improved == !faithful(o)) return;
    // MOD-HOOK: lo que enciende «Mejorado».
    constexpr int kSheen = 70, kDamage = 100, kBlood = 2;
    o.armor_sheen = o.armor_damage = improved;
    if (improved) o.sheen_percent = kSheen, o.damage_percent = kDamage;
    o.blood = improved ? kBlood : 0;
}

namespace {

constexpr int kMaxLookPercent = 100;    // tope de brillo_intensidad y danio_intensidad (%)
constexpr int kMaxInstallPercent = 100;  // un avance mayor se descarta (%)
constexpr int kMaxPercentDigits = 4;     // uno más que "100": así un número demasiado largo falla el tope en vez de recortarse

std::string trim(const std::string &t) {
    const auto a = t.find_first_not_of(" \t\r"), b = t.find_last_not_of(" \t\r");
    return a == std::string::npos ? std::string() : t.substr(a, b - a + 1);
}

std::string lower(std::string s) {
    for (char &c : s) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return s;
}

// Las líneas "clave = valor" del ini, en orden (las repetidas: vale la última, como en el juego).
std::vector<std::pair<std::string, std::string>> entries(const std::string &ini) {
    std::vector<std::pair<std::string, std::string>> out;
    std::istringstream in(ini);
    for (std::string line; std::getline(in, line);) {
        line = trim(line);
        if (line.empty() || line[0] == '#') continue;
        const auto equal = line.find('=');
        if (equal != std::string::npos) out.emplace_back(trim(line.substr(0, equal)), trim(line.substr(equal + 1)));
    }
    return out;
}

std::vector<std::string> split_list(const std::string &list) {
    std::vector<std::string> out;
    std::istringstream in(list);
    for (std::string name; std::getline(in, name, ',');)
        if (!(name = trim(name)).empty()) out.push_back(name);
    return out;
}

const KeyButton *find_button(const std::string &id) {
    for (const KeyButton &b : kButtons)
        if (id == b.id) return &b;
    return nullptr;
}

std::string yes_no(bool b) { return b ? "si" : "no"; }

}  // namespace

Advice read_advice(const std::string &text, const std::string &saving_now) {
    Advice a;
    for (const auto &[key, value] : entries(text)) {
        if (key == "sugerido" && (value == "medio" || value == "maximo")) a.saving = value;
        if (key == "imagenes") a.pictures = std::clamp(std::atoi(value.c_str()), 0, 999);
    }
    if (saving_now == "no" || saving_now == "maximo" || saving_now == a.saving) a = {};
    return a;
}

// Lo que no se reconoce (clave o valor) se ignora y queda el valor de fábrica.
// MOD-HOOK: claves y valores del ini que entiende el launcher; una opción nueva va acá, en write_options y en Options::operator==.
Options read_options(const std::string &ini) {
    Options o;
    for (const auto &[key, value] : entries(ini)) {
        if (key == "pantalla" && (value == "completa" || value == "ventana")) o.fullscreen = value == "completa";
        else if (key == "aspecto" && (value == "16:9" || value == "auto" || value == "4:3")) o.wide = value != "4:3";
        else if (key == "escala" && (value == "1x" || value == "1.5x" || value == "2x" || value == "3x" || value == "4x")) o.scale = value;
        else if (key == "interpolacion" && (value == "si" || value == "no")) o.sixty = value == "si";
        else if (key == "graficos" && (value == "auto" || value == "vulkan" || value == "dx12" || value == "opengl" || value == "gl2" || value == "gdi" || value == "gl1")) o.renderer = value == "gdi" ? "gl1" : value;  // gdi: de cuando dibujaba el procesador
        else if (key == "frecuencia" && (value == "auto" || value == "50" || value == "60")) o.steps = value;
        else if ((key == "contador_fps" || key == "audio_hd" || key == "teclado_2p") && (value == "si" || value == "no"))
            (key == "contador_fps" ? o.fps_counter : key == "audio_hd" ? o.audio_hd : o.keyboard_p2) = value == "si";
        else if (key == "particulas" && (value == "auto" || value == "todas" || value == "menos" || value == "pocas")) o.particles = value;
        else if (key == "ahorro" && (value == "auto" || value == "no" || value == "medio" || value == "maximo")) o.saving = value;
        else if (key == "fps_objetivo" && (value == "auto" || value == "60" || value == "50" || value == "25")) o.goal = value;
        else if (key == "saltar_imagenes" && (value == "auto" || value == "no")) o.skip_pictures = value == "auto";
        else if (key == "efectos_ligeros" && (value == "si" || value == "no")) o.particles = value == "si" ? "menos" : "auto";  // como se llamaba antes
        else if ((key == "brillo_armaduras" || key == "danio_armaduras") && (value == "si" || value == "no"))
            (key == "brillo_armaduras" ? o.armor_sheen : o.armor_damage) = value == "si";
        else if (key == "sangre" && (value == "0" || value == "1" || value == "2")) o.blood = value[0] - '0';
        else if (key == "sangre" && (value == "no" || value == "si" || value == "sí")) o.blood = value == "no" ? 0 : 2;  // como se guardaba antes
        else if (key == "bba_colores" && (value == "si" || value == "no")) o.bba_colors = value == "si";
        else if ((key == "brillo_intensidad" || key == "danio_intensidad") && !value.empty() && value.size() <= 3 && value.find_first_not_of("0123456789") == std::string::npos && std::stoi(value) <= kMaxLookPercent)
            (key == "brillo_intensidad" ? o.sheen_percent : o.damage_percent) = std::stoi(value);
        else if (key.rfind("tecla_", 0) == 0 && find_button(key.substr(6)) && !value.empty()) o.keys[key.substr(6)] = value;
        else if (key == "mods") {
            o.textures = o.mods = false;
            for (const std::string &name : split_list(value)) (lower(name) == kTexturesMod ? o.textures : o.mods) = true;
        }
    }
    // Sin lista (primera vez) quedan las dos en sí. Las teclas iguales a las de fábrica no cuentan como cambio.
    for (auto it = o.keys.begin(); it != o.keys.end();) it = it->second == find_button(it->first)->key ? o.keys.erase(it) : std::next(it);
    return o;
}

// Solo las carpetas sin mod.json, ordenadas sin distinguir mayúsculas. Se saltan las ocultas y las que tienen coma (la lista del ini
// va separada por comas).
std::vector<std::string> mod_folders(const fs::path &home) {
    std::vector<std::string> out;
    std::error_code error;
    for (fs::directory_iterator it(home / "mods", error), end; !error && it != end; it.increment(error)) {
        std::error_code bad;
        const std::string name = utf8(it->path().filename());
        if (it->is_directory(bad) && !name.empty() && name[0] != '.' && name.find(',') == std::string::npos && mods::manifest_file(it->path()).empty()) out.push_back(name);
    }
    std::sort(out.begin(), out.end(), [](const std::string &a, const std::string &b) { return lower(a) < lower(b); });
    return out;
}

fs::path mods_config_path(const fs::path &home) { return home / "saves" / "mods_config.json"; }

ModList read_mods(const fs::path &home, const Options &o) {
    std::string why;
    const auto ini = mods::read_small(ini_path(home), mods::kMostConfig, why);
    std::vector<std::string> names;  // un mod que ya estaba en uso antes de tener mod.json sigue encendido
    if (ini)
        for (const auto &[key, value] : entries(*ini))
            if (key == "mods") names = split_list(value);
    ModList out;
    out.catalog = mods::scan_with(home / "mods", mods_config_path(home), names);
    out.clashes = mods::conflicts(home / "mods", out.catalog, o.renderer);
    return out;
}

// No escribe si el texto no cambió; escribe en un temporal y lo renombra para no dejar el archivo a medias.
bool save_mods(const fs::path &home, const mods::Catalog &c) {
    if (c.mods.empty()) return true;
    const fs::path file = mods_config_path(home);
    std::string why;
    const auto before = mods::read_small(file, mods::kMostConfig, why);
    const std::string text = mods::config_text(c, before);
    if (before && *before == text) return true;
    std::error_code error;
    fs::create_directories(file.parent_path(), error);
    const fs::path temp = fs::path(file).concat(".nuevo");
    {
        std::ofstream out(temp, std::ios::binary | std::ios::trunc);
        if (!(out << text) || !out.flush()) return false;
    }
    fs::rename(temp, file, error);
    return !error;
}

void move_mod(mods::Catalog &c, std::size_t from, int step) {
    const std::size_t to = from + static_cast<std::size_t>(step);
    if (from < c.mods.size() && to < c.mods.size() && c.mods[from].problem.empty() && c.mods[to].problem.empty()) std::swap(c.mods[from], c.mods[to]);
}

ModState mod_state(const ModList &list, std::size_t i, const std::string &renderer) {
    const mods::Mod &m = list.catalog.mods[i];
    if (!m.problem.empty()) return {ModState::broken, "No se puede usar: " + m.problem};
    std::string why = mods::blocked(m, renderer);
    if (!why.empty()) {
        if (why.rfind("requiere ", 0) == 0) why = "Requiere " + why.substr(9);
        else why[0] = static_cast<char>(std::toupper(static_cast<unsigned char>(why[0])));
        return {ModState::blocked, why};
    }
    if (!m.enabled) return {ModState::off, "Desactivado"};
    if (const auto it = list.clashes.find(i); it != list.clashes.end()) return {ModState::clash, "Conflicto: " + it->second};
    return {ModState::ready, "Compatible"};
}

// MOD-HOOK: orden de carga de las carpetas sin mod.json en la clave "mods" del ini (la de texturas va siempre al final).
std::vector<std::string> active_mods(const Options &o, const std::vector<std::string> &folders) {
    std::vector<std::string> out;
    for (const std::string &name : folders)
        if (lower(name) != kTexturesMod && o.mods) out.push_back(name);
    for (const std::string &name : folders)
        if (lower(name) == kTexturesMod && o.textures) out.push_back(name);
    return out;
}

std::string write_options(const std::string &ini, const Options &o, const std::vector<std::string> &folders) {
    const Options was = read_options(ini);
    std::vector<std::pair<std::string, std::string>> set;  // lo que se escribe, en el orden en que va al final si falta
    if (o.fullscreen != was.fullscreen) set.emplace_back("pantalla", o.fullscreen ? "completa" : "ventana");
    if (o.wide != was.wide) set.emplace_back("aspecto", o.wide ? "16:9" : "4:3");
    if (o.scale != was.scale) set.emplace_back("escala", o.scale);
    if (o.sixty != was.sixty) {
        set.emplace_back("interpolacion", yes_no(o.sixty));
        if (o.sixty) set.emplace_back("limite_fps", "60");
    }
    if (o.renderer != was.renderer) set.emplace_back("graficos", o.renderer);
    if (o.steps != was.steps) set.emplace_back("frecuencia", o.steps);
    if (o.fps_counter != was.fps_counter) set.emplace_back("contador_fps", yes_no(o.fps_counter));
    if (o.audio_hd != was.audio_hd) set.emplace_back("audio_hd", yes_no(o.audio_hd));
    if (o.particles != was.particles) set.emplace_back("particulas", o.particles);
    if (o.goal != was.goal) set.emplace_back("fps_objetivo", o.goal);
    if (o.saving != was.saving) set.emplace_back("ahorro", o.saving);
    if (o.skip_pictures != was.skip_pictures) set.emplace_back("saltar_imagenes", o.skip_pictures ? "auto" : "no");
    if (o.keyboard_p2 != was.keyboard_p2) set.emplace_back("teclado_2p", yes_no(o.keyboard_p2));
    if (o.armor_sheen != was.armor_sheen) set.emplace_back("brillo_armaduras", yes_no(o.armor_sheen));
    if (o.sheen_percent != was.sheen_percent) set.emplace_back("brillo_intensidad", std::to_string(o.sheen_percent));
    if (o.armor_damage != was.armor_damage) set.emplace_back("danio_armaduras", yes_no(o.armor_damage));
    if (o.damage_percent != was.damage_percent) set.emplace_back("danio_intensidad", std::to_string(o.damage_percent));
    if (o.blood != was.blood) set.emplace_back("sangre", std::to_string(o.blood));
    if (o.bba_colors != was.bba_colors) set.emplace_back("bba_colores", yes_no(o.bba_colors));
    std::string names;
    for (const std::string &name : active_mods(o, folders)) names += (names.empty() ? "" : ", ") + name;
    set.emplace_back("mods", names);

    std::string out;
    std::vector<bool> done(set.size());
    std::istringstream in(ini);
    for (std::string line; std::getline(in, line);) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        const std::string t = trim(line);
        const auto equal = t.find('=');
        if (!t.empty() && t[0] != '#' && equal != std::string::npos) {
            const std::string key = trim(t.substr(0, equal));
            if (key.rfind("tecla_", 0) == 0) continue;  // las teclas se escriben todas al final
            const auto it = std::find_if(set.begin(), set.end(), [&](const auto &kv) { return kv.first == key; });
            if (it != set.end()) {
                const size_t i = static_cast<size_t>(it - set.begin());
                if (!done[i]) out += key + " = " + it->second + "\n";
                done[i] = true;
                continue;
            }
        }
        out += line + "\n";
    }
    for (size_t i = 0; i < set.size(); ++i)
        if (!done[i]) out += set[i].first + " = " + set[i].second + "\n";
    for (const KeyButton &b : kButtons)
        if (const auto it = o.keys.find(b.id); it != o.keys.end() && it->second != b.key) out += std::string("tecla_") + b.id + " = " + it->second + "\n";
    return out;
}

std::string key_of(const Options &o, const std::string &button) {
    const KeyButton *b = find_button(button);
    if (!b) return {};
    const auto it = o.keys.find(button);
    return it != o.keys.end() ? it->second : b->key;
}

bool reserved_key(const std::string &name) {
    // MOD-HOOK: teclas que no se pueden asignar a un botón (nombres de SDL): teclas F y sistema del juego, y WASD (palanca izquierda).
    static const char *const kReserved[] = {"f6", "f7", "f8", "f9", "f10", "f11", "left alt", "right alt", "escape", "w", "a", "s", "d"};
    const std::string n = lower(name);
    return n.empty() || std::any_of(std::begin(kReserved), std::end(kReserved), [&](const char *r) { return n == r; });
}

bool assign_key(Options &o, const std::string &button, const std::string &name) {
    if (!find_button(button) || reserved_key(name)) return false;
    const std::string old = key_of(o, button);
    for (const KeyButton &b : kButtons)
        if (button != b.id && lower(key_of(o, b.id)) == lower(name)) o.keys[b.id] = old;  // la tenía otro botón: se cambian
    o.keys[button] = name;
    for (auto it = o.keys.begin(); it != o.keys.end();) it = it->second == find_button(it->first)->key ? o.keys.erase(it) : std::next(it);
    return true;
}

Command install_command(const fs::path &home, const fs::path &iso) {
    return Command{utf8(game_exe(home)), {"--headless", "--install-only", "--iso", utf8(iso)}, utf8(home), {}};
}

Command play_command(const fs::path &home) { return Command{utf8(game_exe(home)), {}, utf8(home), {}}; }

std::optional<int> install_percent(const std::string &line) {
    // MOD-HOOK: formato de las líneas de avance que imprime el juego al instalar; si cambia allá, cambia acá.
    static const std::string kPrefix = "[assets] instalando: ";
    if (line.rfind(kPrefix, 0) != 0) return std::nullopt;
    int n = 0, digits = 0;
    for (size_t i = kPrefix.size(); i < line.size() && std::isdigit(static_cast<unsigned char>(line[i])) && digits < kMaxPercentDigits; ++i, ++digits) n = n * 10 + (line[i] - '0');
    if (!digits || n > kMaxInstallPercent) return std::nullopt;
    return n;
}

std::string install_problem(const std::string &line) {
    static const std::string kPrefix = "[assets] ";
    if (line.rfind(kPrefix, 0) != 0 || install_percent(line)) return {};
    std::string what = trim(line.substr(kPrefix.size()));
    if (what.find("coinciden") != std::string::npos || what.rfind("falta ", 0) == 0) return {};  // avisos de que todo va bien
    return what;
}

bool looks_like_iso(const fs::path &file) { return lower(utf8(file.extension())) == ".iso"; }

}  // namespace launcher
