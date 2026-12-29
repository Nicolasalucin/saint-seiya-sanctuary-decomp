// Los mods que se sueltan en mods/: mod.json, el orden que eligio el jugador (saves/mods_config.json) y cuales se pueden usar.
// Lo comparten el juego y el launcher: solo la biblioteca estandar de C++17, sin nada mas del proyecto. Nada de aca lanza ni escribe en mods/.
// El formato, para quien arma un mod: docs/MODS_V091.md.
#pragma once

#include <cstddef>
#include <filesystem>
#include <map>
#include <optional>
#include <string>
#include <utility>
#include <vector>

namespace mods {

// MOD-HOOK: la version que ven los mods en game_version; subirla deja afuera a los que piden otro rango.
inline constexpr const char *kModsVersion = "1.0";  // con esta se compara game_version
inline constexpr const char *kReleaseName = "1.1-nightly";  // solo para mostrar: los mods siguen viendo kModsVersion
inline constexpr const char *kManifest = "mod.json";
// Topes en bytes: mod.json y los archivos de config/ de un mod (64 KiB); mods_config.json (1 MiB).
inline constexpr std::size_t kMostManifest = 64u << 10, kMostConfig = 1u << 20;

// ---- JSON, el minimo para leer estos archivos: estricto, con tope de profundidad y sin claves repetidas ----
struct Json {
    enum class Kind { null, boolean, number, text, list, object };
    Kind kind = Kind::null;
    bool boolean = false;
    double number = 0;
    std::string text;
    std::vector<Json> list;
    std::vector<std::pair<std::string, Json>> members;  // en el orden del archivo
    const Json *find(const std::string &key) const;
    bool is(Kind k) const { return kind == k; }
};
std::optional<Json> parse_json(const std::string &text, std::string &why);  // why: "linea 3: ..."
std::string json_text(const std::string &s);                                // entre comillas y escapado
// El archivo entero, o nada con el motivo (no esta, no se puede leer, pasa de `most`).
std::optional<std::string> read_small(const std::filesystem::path &file, std::size_t most, std::string &why);

// ---- mod.json ----
struct Manifest {
    std::string id, name, version, author, description, game_version, category, conflict_group;
    int priority = 100;                  // de 0 a 1000; el mas alto va primero mientras el jugador no ordene la lista
    std::vector<std::string> renderers;  // vulkan, d3d12, opengl, gdi, gl1; vacia: cualquiera
    std::vector<std::string> provides;
    bool locks_1x = false;
    bool online_safe = true;
};
std::optional<Manifest> parse_manifest(const std::string &text, std::string &why);
// "0.9.1" contra ">=0.9.1", ">=0.9, <1.0", "0.9.1"... Vacio si no se entiende la condicion.
std::optional<bool> version_fits(const std::string &version, const std::string &wanted);

// ---- La carpeta mods/ ----
struct Mod {
    std::string folder;   // el nombre de la carpeta, en UTF-8
    Manifest info;
    std::string problem;  // no vacio: no se puede usar (mod.json roto, id repetido...)
    bool enabled = false;
};
struct Catalog {
    std::vector<Mod> mods;             // las carpetas con mod.json, la de mas prioridad primero
    std::vector<std::string> legacy;   // las que no lo tienen: las de siempre, por la clave mods del ini
    std::vector<std::string> notes;    // avisos (mods_config.json roto...)
    bool config_ok = true;
    const Mod *find(const std::string &folder) const;
};
// config: el texto de mods_config.json, o nada si no existe. ini: los nombres de la clave mods; vale para un mod que la configuracion no nombra.
// Un mod nuevo empieza apagado y entra en la lista segun su `priority`.
Catalog scan(const std::filesystem::path &folder, const std::optional<std::string> &config, const std::vector<std::string> &ini);
// Lo mismo, leyendo la configuracion de su archivo.
Catalog scan_with(const std::filesystem::path &folder, const std::filesystem::path &config, const std::vector<std::string> &ini);
// El mods_config.json de esa lista. Los mods de `before` cuya carpeta no esta ahora conservan su lugar y su estado.
std::string config_text(const Catalog &c, const std::optional<std::string> &before);

// Por que no va a cargar uno encendido, o "" si va. renderer: el de la opcion graficos (auto, vulkan, dx12, opengl, gdi, gl1).
std::string blocked(const Mod &m, const std::string &renderer);
bool renderer_fits(const Manifest &m, const std::string &renderer);
std::string renderer_names(const Manifest &m);  // "Vulkan o Direct3D 12"
// Los que se usan, en orden: los encendidos de la lista y despues las carpetas de siempre que nombra el ini.
std::vector<std::string> active(const Catalog &c, const std::string &renderer, const std::vector<std::string> &ini, std::vector<std::string> *notes = nullptr);

// Que cambia un archivo de un mod con mod.json, para comparar con otro mod y para buscarlo en el juego: sin la carpeta de tipo (audio/,
// text/, textures/, video/) ni el prefijo de assets/, en minusculas. "" si no cambia nada (mod.json, textos de ayuda...).
std::string target_of(const std::string &path);
std::string strip_kind(const std::string &path);  // solo saca audio/, text/, textures/ o video/
// Con que otro mod choca cada uno: indice en c.mods -> texto. Solo entre los que cargan.
std::map<std::size_t, std::string> conflicts(const std::filesystem::path &folder, const Catalog &c, const std::string &renderer);

std::string path_utf8(const std::filesystem::path &p);
std::filesystem::path utf8_path(const std::string &s);

}  // namespace mods
