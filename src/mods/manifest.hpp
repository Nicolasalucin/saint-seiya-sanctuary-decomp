// Los mods que se sueltan en mods/: mod.json (o mod.toml), el orden que eligio el jugador (saves/mods_config.json) y cuales se pueden usar.
// Lo comparten el juego y el launcher: solo la biblioteca estandar de C++17, sin nada mas del proyecto. Nada de aca lanza ni escribe en mods/.
// El formato, para quien arma un mod: docs/NATIVE_MODS_GUIDE.md y docs/MODS_V091.md.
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
// La numeracion del juego volvio a 0.x despues de la v1.1. La de los mods sigue la cuenta de antes: comparado con 0.2, uno que pide ">=0.9.1" no cargaria.
inline constexpr const char *kModsVersion = "1.1";  // con esta se compara game_version
inline constexpr const char *kReleaseName = "0.2.1";  // la que se muestra
inline constexpr const char *kManifest = "mod.json";
inline constexpr const char *kManifestToml = "mod.toml";  // lo mismo escrito en TOML; si estan los dos vale mod.json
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
// Un archivo TOML con lo que hace falta aca: clave = valor, [tabla], textos de una linea, numeros, true/false y listas. Fechas, claves con punto y
// listas de tablas no.
std::optional<Json> parse_toml(const std::string &text, std::string &why);
std::string json_text(const std::string &s);                                // entre comillas y escapado
// El archivo entero, o nada con el motivo (no esta, no se puede leer, pasa de `most`).
std::optional<std::string> read_small(const std::filesystem::path &file, std::size_t most, std::string &why);

// ---- mod.json ----
struct Manifest {
    std::string id, name, version, author, description, game_version, category, conflict_group;
    int priority = 100;                  // de 0 a 1000; el mas alto va primero mientras el jugador no ordene la lista
    std::vector<std::string> renderers;  // vulkan, d3d12, opengl, gdi, gl1; vacia: cualquiera
    std::vector<std::string> provides;
    std::vector<std::string> features;   // lo que dice que usa (material_maps, soundtrack...): para avisar lo que no se va a ver
    bool locks_1x = false;
    bool online_safe = true;
    bool enabled = false;                // como empieza mientras el jugador no lo prenda ni lo apague
};
// Solo id, name y version son obligatorias.
std::optional<Manifest> parse_manifest(const std::string &text, std::string &why);
std::optional<Manifest> parse_manifest(const Json &json, std::string &why);
std::filesystem::path manifest_file(const std::filesystem::path &mod);  // su mod.json o su mod.toml; vacia si no tiene
std::optional<Manifest> read_manifest(const std::filesystem::path &mod, std::string &why);
// De lo que el mod dice que usa, lo que con esta API no se ve o esta version no conoce; "" si nada. No impide cargarlo.
std::string limits(const Manifest &m, const std::string &renderer);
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
    std::vector<Mod> mods;             // las carpetas con mod.json o mod.toml, la de mas prioridad primero
    std::vector<std::string> legacy;   // las que no lo tienen: las de siempre, por la clave mods del ini
    std::vector<std::string> notes;    // avisos (mods_config.json roto...)
    bool config_ok = true;
    const Mod *find(const std::string &folder) const;
};
// config: el texto de mods_config.json, o nada si no existe. ini: los nombres de la clave mods; vale para un mod que la configuracion no nombra.
// Un mod nuevo empieza apagado (o como diga su `enabled`) y entra en la lista segun su `priority`.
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
