#include "mods/cascade.hpp"

#include "assets/cmps.hpp"
#include "assets/iso9660.hpp"
#include "mods/adx.hpp"
#include "mods/image.hpp"
#include "mods/manifest.hpp"

#include <algorithm>
#include <atomic>
#include <bit>
#include <cstring>
#include <exception>
#include <fstream>
#include <mutex>
#include <string_view>
#include <thread>
#include <unordered_map>

namespace mods {
namespace {

namespace fs = std::filesystem;
using assets::lower;
using assets::path_of;
using assets::utf8;

constexpr std::size_t kMostNotes = 40;  // avisos que se guardan; el resto solo se cuenta
// MOD-HOOK: tope de bytes de un archivo en el que export_base busca imagenes; subirlo hace exportar mas lento
constexpr std::uintmax_t kMostScanned = 64u << 20;  // los archivos mas grandes son video: no traen imagenes sueltas

struct Name {
    std::string stem, ext;  // en minusculas; ext con su punto
};
Name split(const std::string &key) {
    const std::size_t slash = key.rfind('/'), dot = key.rfind('.');
    if (dot == std::string::npos || (slash != std::string::npos && dot < slash)) return {key, ""};
    return {key.substr(0, dot), key.substr(dot)};
}

bool picture_file(const std::string &ext) { return ext == ".tpl" || ext == ".tm2"; }

void write_file(const fs::path &to, const std::vector<std::uint8_t> &bytes) {
    fs::create_directories(to.parent_path());
    fs::path part = to;
    part += ".part";
    {
        std::ofstream out(part, std::ios::binary);
        out.write(reinterpret_cast<const char *>(bytes.data()), static_cast<std::streamsize>(bytes.size()));
        if (!out.flush()) throw assets::Error("no se puede escribir " + utf8(to));
    }
    fs::rename(part, to);
}

// MOD-HOOK: texto del LEEME.txt que queda junto a la carpeta exportada
constexpr const char *kReadme =
    "Plantilla para armar un mod de Saint Seiya: The Sanctuary\r\n"
    "=========================================================\r\n\r\n"
    "Estos archivos salieron de TU copia del juego: usalos como base, no los publiques.\r\n\r\n"
    "1. Crea una carpeta mods/<NombreDelMod>/ al lado del juego.\r\n"
    "2. Copia ahi, con la misma ruta, SOLO los archivos que vas a cambiar.\r\n"
    "3. Sonidos: WAV (16, 24 o 32 bits), OGG Vorbis o FLAC, con el mismo nombre.\r\n"
    "4. Imagenes: PNG con el mismo nombre, al tamano original o a 2x, 4x u 8x. Conserva la transparencia del original.\r\n"
    "   Los textos de los menus tambien son imagenes (TITLE/SELECTLANGUAGE, por ejemplo): a 2x o 4x quedan nitidos.\r\n"
    "5. En saves/saintseiya.ini escribi: mods = NombreDelMod\r\n"
    "   Con varios, separados por comas, el primero tiene prioridad.\r\n\r\n"
    "Limites: PNG de hasta 8192 x 8192, sin entrelazar. No estan las imagenes sin colores propios (las fuentes, por\r\n"
    "ejemplo). La musica repite desde el mismo punto que la original: conserva su largo y su compas.\r\n"
    "Para jugar online, los dos jugadores necesitan los mismos mods de sonido.\r\n";

}  // namespace

std::vector<std::uint8_t> read_file(const fs::path &file, std::size_t most) {
    std::ifstream in(file, std::ios::binary | std::ios::ate);
    const std::streamoff size = in ? static_cast<std::streamoff>(in.tellg()) : -1;
    if (size < 0) throw assets::Error("no se puede leer " + utf8(file));
    if (static_cast<std::uintmax_t>(size) > most) throw assets::Error(utf8(file) + ": demasiado grande");
    std::vector<std::uint8_t> out(static_cast<std::size_t>(size));
    in.seekg(0);
    if (!in.read(reinterpret_cast<char *>(out.data()), size)) throw assets::Error("no se puede leer " + utf8(file));
    return out;
}

std::uint64_t file_sum(const fs::path &file) {
    std::ifstream in(file, std::ios::binary);
    if (!in) throw assets::Error("no se puede leer " + utf8(file));
    std::vector<char> block(1u << 20);
    std::error_code error;
    const auto expected = fs::file_size(file, error);
    if (error) throw assets::Error("no se puede leer " + utf8(file));  // un error a mitad de archivo puede verse como el final: se compara con el largo
    std::uint64_t h = 0xCBF29CE484222325ull, size = 0;
    for (;;) {
        in.read(block.data(), static_cast<std::streamsize>(block.size()));
        const std::size_t got = static_cast<std::size_t>(in.gcount());
        std::size_t at = 0;
        for (; at + 8 <= got; at += 8) {
            std::uint64_t word;
            std::memcpy(&word, block.data() + at, 8);
            // Como una vuelta de xxHash64: la palabra se multiplica y se rota antes de entrar, asi cualquier bit cambiado llega a todos los demas.
            h ^= std::rotl(word * 0xC2B2AE3D27D4EB4Full, 31) * 0x9E3779B185EBCA87ull;
            h = std::rotl(h, 27) * 0x9E3779B185EBCA87ull + 0x85EBCA77C2B2AE63ull;
        }
        for (; at < got; ++at) h = std::rotl(h ^ static_cast<std::uint8_t>(block[at]) * 0x27D4EB2F165667C5ull, 11) * 0x9E3779B185EBCA87ull;
        size += got;
        if (got < block.size()) break;
    }
    if (in.bad() || size != expected) throw assets::Error("no se puede leer " + utf8(file));
    h ^= size * 0x9E3779B97F4A7C15ull;
    h = (h ^ (h >> 33)) * 0xC2B2AE3D27D4EB4Full;  // mezcla final
    return h ^ (h >> 29);
}

void in_parallel(std::size_t count, unsigned threads, const std::function<void(std::size_t)> &what) {
    std::atomic<std::size_t> next{0};
    std::exception_ptr error;
    std::mutex lock;
    const auto work = [&] {
        for (std::size_t i; (i = next++) < count;) {
            try {
                what(i);
            } catch (...) {
                const std::lock_guard guard(lock);
                if (!error) error = std::current_exception();
                next = count;
            }
        }
    };
    std::vector<std::thread> pool;
    for (std::size_t t = 1; t < std::min<std::size_t>(threads, count); ++t) pool.emplace_back(work);
    work();
    for (std::thread &t : pool) t.join();
    if (error) std::rethrow_exception(error);
}

bool good_name(const std::string &name) {
    // hasta 100 bytes, sin punto al principio ni al final, sin caracteres de control, separadores de ruta ni coma (separa la lista)
    if (name.empty() || name.size() > 100 || name.front() == '.' || name.back() == '.') return false;
    return std::ranges::none_of(name, [](char c) { return static_cast<unsigned char>(c) < 32 || std::string_view("/\\:*?\"<>|,").find(c) != std::string_view::npos; });
}

std::vector<std::string> split_names(const std::string &list, std::vector<std::string> *bad) {
    std::vector<std::string> out;
    for (std::size_t at = 0; at <= list.size();) {
        const std::size_t end = std::min(list.find(',', at), list.size());
        std::size_t a = at, b = end;
        while (a < b && (list[a] == ' ' || list[a] == '\t')) ++a;
        while (b > a && (list[b - 1] == ' ' || list[b - 1] == '\t' || list[b - 1] == '\r')) --b;
        const std::string name = list.substr(a, b - a);
        if (good_name(name)) {
            if (std::ranges::none_of(out, [&](const std::string &o) { return lower(o) == lower(name); })) out.push_back(name);
        } else if (!name.empty() && bad) {
            bad->push_back(name);
        }
        at = end + 1;
    }
    return out;
}

std::string picture_name(const std::string &key, std::size_t index) {
    const Name n = split(key);
    if (!picture_file(lower(n.ext))) return key + "." + std::to_string(index) + ".png";
    return n.stem + (index ? "." + std::to_string(index) : "") + ".png";
}

namespace {
constexpr std::string_view kVoiceBank = "se_battlevoice_";

bool digits(std::string_view s) { return !s.empty() && s.size() < 6 && std::ranges::all_of(s, [](char c) { return c >= '0' && c <= '9'; }); }

// Cuanto puede ocupar un banco de gritos: en la RAM de sonido va junto al de golpes del mismo personaje, y ninguno pasa de lo que ya
// entra en el juego: ni del banco de gritos mas grande ni del par mas grande de su carpeta.
std::size_t bank_limit(const std::unordered_map<std::string, const GameFile *> &by_key, const std::map<std::string, fs::path> &files, const std::string &key) {
    const auto size = [&](const std::string &of) -> std::size_t {
        const auto it = by_key.find(of);
        std::error_code error;
        const std::uintmax_t n = it == by_key.end() ? 0 : fs::file_size(it->second->path, error);
        return error ? 0 : static_cast<std::size_t>(n);
    };
    const std::size_t name = key.rfind(kVoiceBank);
    const std::string folder = key.substr(0, name), number = key.substr(name + kVoiceBank.size());
    std::size_t voice = 0, pair = 0;
    for (const auto &[other, file] : by_key) {
        if (!other.starts_with(folder + std::string(kVoiceBank))) continue;
        const std::size_t n = size(other), hits = size("se/se_battle_" + other.substr(folder.size() + kVoiceBank.size()));
        voice = std::max(voice, n);
        if (hits) pair = std::max(pair, n + hits);
    }
    std::size_t hits = size("se/se_battle_" + number);
    if (const auto mod = files.find("se/se_battle_" + number); mod != files.end()) {
        std::error_code error;
        if (const std::uintmax_t n = fs::file_size(mod->second, error); !error) hits = static_cast<std::size_t>(n);
    }
    return hits ? std::min(voice, pair > hits ? pair - hits : 0) : voice;
}

// Grupo de tomas intercambiables (START/NN, VOICE/THOUSAND/JP/SELNN, VOICE/WIN/WINNN): la ruta sin el «_XX» final.
// Vacio para cualquier otro sonido.
std::string take_group(const std::string &stem) {
    // MOD-HOOK: carpetas cuyas tomas un doblaje puede repetir para completar las que no trae
    if (stem.find("/start/") == std::string::npos && stem.find("/voice/thousand/jp/") == std::string::npos &&
        stem.find("/voice/win/") == std::string::npos)
        return {};
    const std::size_t cut = stem.rfind('_');
    return cut == std::string::npos ? std::string{} : stem.substr(0, cut);
}

// Mod de doblaje (VOZ_LATINA): el juego elige al azar un indice de START/SEL/WIN; uno que el mod no trae sonaria en
// japones (o mudo) entre los latinos. Se completa con las tomas del mismo grupo que el mod si trae, por turno (F-0174).
std::size_t fill_dub(const std::unordered_map<std::string, const GameFile *> &by_sound, std::unordered_map<std::string, bool> &sounds,
                     const std::unordered_map<std::string, std::size_t> &from, std::vector<Plan::Sound> &list, std::size_t first) {
    std::map<std::string, std::vector<fs::path>> mine;
    for (std::size_t i = first; i < list.size(); ++i)
        if (const std::string g = take_group(split(lower(list[i].key)).stem); !g.empty()) mine[g].push_back(list[i].file);
    if (mine.empty()) return 0;
    std::map<std::string, const GameFile *> slots(by_sound.begin(), by_sound.end());  // en orden: la corrida no depende del hash
    std::map<std::string, std::size_t> turn;
    std::size_t added = 0;
    for (const auto &[stem, file] : slots) {
        const std::string g = take_group(stem);
        const auto it = mine.find(g);
        const std::string key = lower(file->key);
        if (it == mine.end() || from.contains(key) || sounds.contains(key)) continue;
        sounds.emplace(key, true);
        list.push_back({file->key, file->path, it->second[turn[g]++ % it->second.size()], {}}), ++added;
    }
    return added;
}
}  // namespace

namespace {
// Un archivo entero que se ve roto sin abrir el juego: vacio, o sin el comienzo que tiene ese tipo. "" si pasa.
std::string damage(const std::string &ext, const fs::path &original, const fs::path &file) {
    const auto head = [](const fs::path &p, std::uint8_t (&b)[4]) {
        std::ifstream in(p, std::ios::binary);
        in.read(reinterpret_cast<char *>(b), 4);
        return in.gcount() == 4;
    };
    std::uint8_t a[4] = {}, b[4] = {};
    if (!head(file, a)) return "vacio, cortado o no se puede leer";
    if (ext == ".adx") return a[0] == 0x80 && a[1] == 0 ? "" : "no es un sonido ADX";
    if (ext == ".sfd") return a[0] == 0 && a[1] == 0 && a[2] == 1 && a[3] == 0xBA ? "" : "no es un video SFD";
    if (head(original, b) && std::memcmp(b, "FJF", 3) == 0 && std::memcmp(a, "FJF", 3) != 0) return "no es un archivo de textos del juego";
    return "";
}
}  // namespace

Plan plan(const std::vector<GameFile> &game, const fs::path &folder, const std::vector<std::string> &names) {
    Plan out;
    std::size_t silent = 0;
    const auto note = [&](std::string text) {
        if (out.notes.size() < kMostNotes) out.notes.push_back(std::move(text));
        else ++silent;
    };
    std::unordered_map<std::string, const GameFile *> by_key, by_picture, by_sound;
    for (const GameFile &f : game) {
        const std::string key = lower(f.key);
        const Name n = split(key);
        by_key[key] = &f;
        if (picture_file(n.ext)) by_picture[n.stem] = &f;
        if (n.ext == ".adx") by_sound[n.stem] = &f;
    }
    std::unordered_map<std::string, bool> sounds;             // claves ya decididas
    std::unordered_map<std::string, std::size_t> sound_at;    // clave -> puesto en out.sounds
    std::unordered_map<std::string, std::size_t> from;        // clave -> puesto del mod que la reemplaza entera
    std::map<std::pair<std::string, std::size_t>, std::size_t> pictures;  // -> puesto en seen
    struct Seen {
        Plan::Picture picture;
        std::size_t rank;
        std::vector<std::size_t> ranks;  // de cada picture.next
    };
    std::vector<Seen> seen;
    std::map<std::pair<std::string, std::size_t>, std::array<std::pair<fs::path, std::size_t>, 3>> beside;  // archivo e imagen -> sus mapas, cada uno con el lugar de su mod
    // La imagen del juego que nombra un PNG: por su archivo, o por su archivo y su numero.
    const auto pictured = [&](const std::string &stem, std::size_t &index) -> const GameFile * {
        index = 0;
        if (const auto it = by_picture.find(stem); it != by_picture.end()) return it->second;
        const Name m = split(stem);
        if (m.ext.size() < 2 || m.ext.size() > 6 || !std::all_of(m.ext.begin() + 1, m.ext.end(), [](char c) { return c >= '0' && c <= '9'; })) return nullptr;
        index = static_cast<std::size_t>(std::stoul(m.ext.substr(1)));
        if (const auto tpl = by_picture.find(m.stem); tpl != by_picture.end()) return tpl->second;
        const auto any = by_key.find(m.stem);
        return any == by_key.end() ? nullptr : any->second;
    };
    struct Shout {
        fs::path file;
        std::size_t rank;
        std::vector<std::pair<fs::path, std::size_t>> next;
    };
    std::map<std::string, std::map<std::size_t, Shout>> shouts;  // banco -> muestra -> con que se cambia
    for (std::size_t rank = 0; rank < names.size(); ++rank) {
        const fs::path root = folder / path_of(names[rank]);
        std::error_code error;
        if (!good_name(names[rank]) || !fs::is_directory(root, error)) {
            note(names[rank] + ": no existe la carpeta " + utf8(root));
            continue;
        }
        std::map<std::string, fs::path> have;  // en orden, para que la corrida no dependa del disco
        for (fs::recursive_directory_iterator it(root, error), end; !error && it != end; it.increment(error)) {
            std::error_code bad;
            // Un enlace no: podría traer al mod (y a la suma de ONLINE) un archivo de afuera de su carpeta.
            if (!it->is_symlink(bad) && it->is_regular_file(bad)) have[lower(utf8(it->path().lexically_relative(root)))] = it->path();
        }
        if (error) note(names[rank] + ": no se puede leer la carpeta entera (" + error.message() + ")");
        std::size_t used = 0;
        const bool described = !manifest_file(root).empty();  // con mod.json o mod.toml: carpetas por tipo y los archivos dañados se saltean
        const auto whole = [&](const std::string &key, const fs::path &path) {  // el archivo tal cual
            if (from.contains(key)) return;
            if (described)
                if (const std::string why = damage(split(key).ext, by_key.at(key)->path, path); !why.empty()) return note(names[rank] + "/" + key + ": no se usa, " + why);
            if (sounds.contains(key)) {
                if (const auto it = sound_at.find(key); it != sound_at.end()) out.sounds[it->second].next.push_back(path);
                return;
            }
            out.files[key] = path, from[key] = rank, ++used;
        };
        std::vector<std::pair<std::string, fs::path>> rest;
        const std::size_t first = out.sounds.size();  // los sonidos de este mod empiezan aca
        for (const auto &[found, path] : have) {
            std::string key = found;
            if (described) {
                // MOD-HOOK: lo que un mod con mod.json trae y no reemplaza archivos del juego
                if (key == kManifest || key == kManifestToml || key == "voz_latina" || key.starts_with("bgm/") || key.starts_with("shaders/") || key.starts_with("config/") || key.starts_with("plugins/") || key.starts_with("latino/")) continue;
                if (!by_key.contains(key)) key = strip_kind(key);
            }
            for (const char *prefix : {"data/afsdata/", "assets/data/afsdata/"})
                if (key.starts_with(prefix) && !by_key.contains(key)) key.erase(0, std::string_view(prefix).size());
            if (by_key.contains(key)) whole(key, path);
            else rest.emplace_back(key, path);
        }
        for (const auto &[key, path] : rest) {
            const Name n = split(key);
            // MOD-HOOK: formatos de sonido que se aceptan como reemplazo
            if (n.ext == ".wav" || n.ext == ".ogg" || n.ext == ".flac") {
                auto it = by_sound.find(n.stem);
                if (it == by_sound.end()) it = by_sound.find(split(n.stem).ext == ".adx" ? split(n.stem).stem : "");
                if (it != by_sound.end()) {
                    const std::string game_key = lower(it->second->key);
                    if (from.contains(game_key)) continue;
                    if (!sounds.emplace(game_key, true).second) {  // si estan las tres valen en este orden: .flac, .ogg, .wav
                        if (const auto at = sound_at.find(game_key); at != sound_at.end()) out.sounds[at->second].next.push_back(path);
                        continue;
                    }
                    sound_at[game_key] = out.sounds.size();
                    out.sounds.push_back({it->second->key, it->second->path, path, {}}), ++used;
                    continue;
                }
                if (const std::size_t cut = n.stem.rfind('/'); cut != std::string::npos && digits(std::string_view(n.stem).substr(cut + 1))) {
                    const std::string bank = n.stem.substr(0, cut) + ".bin";
                    const std::size_t name = bank.rfind('/') + 1;
                    if (by_key.contains(bank) && bank.compare(name, kVoiceBank.size(), kVoiceBank) == 0) {
                        const auto [at, fresh] = shouts[bank].try_emplace(std::stoul(n.stem.substr(cut + 1)), Shout{path, rank, {}});
                        if (fresh) ++used;
                        else at->second.next.emplace_back(path, rank);
                        continue;
                    }
                }
            } else if (n.ext == ".png") {
                std::size_t index = 0;
                if (const GameFile *const file = pictured(n.stem, index)) {
                    if (const auto [at, fresh] = pictures.emplace(std::pair{lower(file->key), index}, seen.size()); fresh) seen.push_back({{file->key, index, file->path, path, {}}, rank, {}}), ++used;
                    else seen[at->second].picture.next.push_back(path), seen[at->second].ranks.push_back(rank);
                    continue;
                }
                // MOD-HOOK: los mapas que acompañan a una imagen, por el final de su nombre. Una imagen del juego que se llama asi es antes ella misma.
                static constexpr std::string_view kMaps[] = {"_m", "_r", "_e"};
                const std::size_t size = n.stem.size();
                const auto which = size < 3 ? std::end(kMaps) : std::find(std::begin(kMaps), std::end(kMaps), std::string_view(n.stem).substr(size - 2));
                if (const GameFile *const file = which == std::end(kMaps) ? nullptr : pictured(n.stem.substr(0, size - 2), index)) {
                    auto &map = beside[{lower(file->key), index}][static_cast<std::size_t>(which - std::begin(kMaps))];
                    if (map.first.empty()) map = {path, rank}, ++used;
                    continue;
                }
            } else if (n.ext == ".txt" || n.ext == ".md" || n.ext == ".ini" || n.ext == ".url" || n.ext == ".jpg") {
                continue;  // lo que suele acompañar a un mod
            }
            note(names[rank] + "/" + key + ": el juego no tiene un archivo con esa ruta; no se usa");
        }
        if (std::error_code bad; fs::is_regular_file(root / "VOZ_LATINA", bad)) used += fill_dub(by_sound, sounds, from, out.sounds, first);
        note(names[rank] + ": " + std::to_string(used) + " archivos en uso");
    }
    for (const auto &[at, maps] : beside)  // sin PNG propio: van sobre la imagen del juego
        if (pictures.emplace(at, seen.size()).second) seen.push_back({{by_key.at(at.first)->key, at.second, by_key.at(at.first)->path, {}, {}}, 0, {}});
    for (Seen &s : seen) {
        const auto it = from.find(lower(s.picture.key));
        if (const auto maps = beside.find({lower(s.picture.key), s.picture.index}); maps != beside.end())
            for (std::size_t k = 0; k < 3; ++k)  // uno de un mod con menos prioridad que el que cambio el archivo entero no vale: era para otra imagen
                if (it == from.end() || maps->second[k].second <= it->second) s.picture.maps[k] = maps->second[k].first;
        if (it != from.end()) {
            if (it->second < s.rank) continue;  // un mod con mas prioridad ya cambio el archivo entero
            s.picture.source = out.files.at(it->first);
            std::size_t keep = 0;  // los que vienen despues del archivo entero ya no valen
            while (keep < s.ranks.size() && s.ranks[keep] <= it->second) ++keep;
            s.picture.next.resize(keep);
        }
        if (s.picture.png.empty() && std::ranges::all_of(s.picture.maps, [](const fs::path &p) { return p.empty(); })) continue;
        out.pictures.push_back(std::move(s.picture));
    }
    for (const auto &[key, samples] : shouts) {
        const auto it = from.find(key);
        Plan::Bank bank{by_key.at(key)->key, it == from.end() ? by_key.at(key)->path : out.files.at(key), bank_limit(by_key, out.files, key), {}, {}};
        for (const auto &[index, shout] : samples)
            if (it == from.end() || it->second >= shout.rank) {
                bank.samples.emplace(index, shout.file);
                for (const auto &[file, rank] : shout.next)
                    if (it == from.end() || it->second >= rank) bank.next[index].push_back(file);
            }
        if (!bank.samples.empty()) out.banks.push_back(std::move(bank));
    }
    if (silent) out.notes.push_back("y " + std::to_string(silent) + " avisos mas");
    return out;
}

Exported export_base(const std::vector<GameFile> &game, const fs::path &folder, unsigned threads, const std::function<void(std::size_t, std::size_t)> &progress) {
    fs::create_directories(folder);
    std::uintmax_t need = 2048ull << 20;  // las imagenes, con margen
    for (const GameFile &f : game)  // en WAV, cada 18 bytes de ADX pasan a ser 64 (32 muestras de 16 bits)
        if (split(lower(f.key)).ext == ".adx") need += fs::file_size(f.path) * 64 / 18;
    std::error_code error;
    if (const fs::space_info room = fs::space(folder, error); !error && room.available < need)
        throw assets::Error("hacen falta unos " + std::to_string((need >> 30) + 1) + " GB libres en " + utf8(folder));
    write_file(folder / "LEEME.txt", {kReadme, kReadme + std::string_view(kReadme).size()});
    std::atomic<std::size_t> sounds{0}, pictures{0}, kept{0}, failed{0}, done{0};
    std::mutex lock;
    in_parallel(game.size(), threads, [&](std::size_t i) {
        const GameFile &f = game[i];
        const Name n = split(f.key);
        const std::string ext = lower(n.ext);
        std::vector<std::uint8_t> bytes;
        if (ext == ".adx") {
            const fs::path to = folder / path_of(n.stem + ".wav");
            if (fs::exists(to)) {
                ++kept;
            } else if (Sound s; adx_decode(read_file(f.path), s)) {
                write_file(to, wav(s)), ++sounds;
            } else {
                ++failed;
            }
        } else if (fs::file_size(f.path) <= kMostScanned) {
            try {
                bytes = assets::unpack(read_file(f.path));
            } catch (const assets::Error &) {
                ++failed;
            }
            const std::vector<Image> found = images(bytes);
            for (std::size_t k = 0; k < found.size(); ++k) {
                const fs::path to = folder / path_of(picture_name(f.key, k));
                if (fs::exists(to)) ++kept;
                else write_file(to, png(found[k].rgba(), found[k].width, found[k].height)), ++pictures;
            }
        }
        const std::size_t now = ++done;
        if (progress && now % 100 == 0) {
            const std::lock_guard guard(lock);
            progress(now, game.size());
        }
    });
    return {sounds, pictures, kept, failed};
}

}  // namespace mods
