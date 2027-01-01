#include "asset_disc.hpp"

#include "install.hpp"

#include <algorithm>
#include <array>
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <fstream>
#include <map>
#include <mutex>
#include <set>
#include <sstream>
#include <system_error>
#include <thread>

namespace assets {

namespace fs = std::filesystem;

namespace {
std::uint64_t whole_sectors(std::uint64_t size) { return (size + kSector - 1) / kSector * kSector; }
constexpr std::uint64_t kMostFile = 1ull << 30;

struct File {
    std::uint64_t sector = 0, size = 0;
    std::string to;   // ruta dentro de assets/
    std::string key;  // ruta del juego: la del AFS o la del disco
    int id = -1;      // entrada del AFS
    fs::path path;
    std::uint64_t now = 0;
};

struct Manifest {
    std::uint64_t total = 0;  // bytes del disco
    std::string afs_name, program;
    std::size_t afs_count = 0;
    std::vector<File> files;
    std::vector<std::array<std::uint64_t, 3>> meta;  // sector, cuántos y dónde están en kMeta
};

Manifest read_manifest(const fs::path &folder) {
    std::ifstream manifest(folder / kManifest);
    if (!manifest) throw Error("no hay una instalación en " + utf8(folder));
    Manifest m;
    std::vector<File> &list = m.files;
    std::string line, afs_prefix;
    std::string &afs_name = m.afs_name;
    while (std::getline(manifest, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty() || line[0] == '#') continue;
        std::istringstream in(line);
        std::string kind, from;
        in >> kind;
        if (kind == "TOTAL_SECTORS") {
            in >> m.total;
            m.total *= kSector;
        } else if (kind == "PROGRAM") {
            in >> m.program;
        } else if (kind == "AFS") {
            in >> afs_name >> m.afs_count;
            afs_prefix = afs_name.substr(0, afs_name.rfind('.')) + "/";
        } else if (kind == "META") {
            std::uint64_t sector = 0, count = 0, at = 0;
            in >> sector >> count >> at;
            m.meta.push_back({sector, count, at});
        } else if (kind == "FILE") {
            File f;
            int layer = 0;
            in >> layer >> f.sector >> f.size >> from >> f.to;
            const std::size_t mark = from.find('#');
            if (mark != std::string::npos) {
                if (from.substr(0, mark) != afs_name || !f.to.starts_with(afs_prefix)) throw Error("el manifiesto de " + utf8(folder) + " está dañado: volvé a instalar");
                f.id = std::atoi(from.c_str() + mark + 1);
                f.key = f.to.substr(afs_prefix.size());
            } else {
                f.key = f.to;
            }
            list.push_back(std::move(f));
        }
        if (in.fail()) throw Error("el manifiesto de " + utf8(folder) + " está dañado: borrá la carpeta (guardá mods/) y volvé a instalar");
    }
    for (const File &f : list)
        if (f.sector * kSector + f.size > m.total || f.sector > m.total / kSector) throw Error("el manifiesto de " + utf8(folder) + " está dañado: volvé a instalar");
    if (!m.total || list.empty()) throw Error("el manifiesto de " + utf8(folder) + " está vacío: volvé a instalar");
    return m;
}
}

std::vector<GameFile> game_files(const fs::path &folder) {
    std::vector<GameFile> out;
    for (const File &f : read_manifest(folder).files) out.push_back({f.key, folder / path_of(f.to)});
    return out;
}

int fighter_of(const std::string &path) {
    std::string p = path;
    std::ranges::transform(p, p.begin(), [](unsigned char c) { return c == '\\' ? '/' : static_cast<char>(std::toupper(c)); });
    const std::string name = p.substr(p.rfind('/') + 1);
    std::size_t at = std::string::npos;
    for (const char *start : {"SE_BATTLEVOICE_", "SE_BATTLE_"})
        if (at == std::string::npos && name.starts_with(start)) at = std::strlen(start);
    if (at == std::string::npos && ("/" + p).find("/SAINT/") != std::string::npos) at = 0;
    const auto digit = [&](std::size_t i) { return i < name.size() && name[i] >= '0' && name[i] <= '9'; };
    if (const std::size_t scene = ("/" + p).find("/SCENE/"); scene != std::string::npos) {  // SCENE/NN/...: las cinematicas de sus golpes
        const std::string_view rest = std::string_view(p).substr(scene + 6);
        if (rest.size() < 3 || rest[0] < '0' || rest[0] > '9' || rest[1] < '0' || rest[1] > '9' || rest[2] != '/') return -1;
        return (rest[0] - '0') * 10 + rest[1] - '0';
    }
    if (at == std::string::npos || !digit(at) || !digit(at + 1) || digit(at + 2)) return -1;
    return (name[at] - '0') * 10 + name[at + 1] - '0';
}

struct AssetDisc::Impl {
    using Clock = std::chrono::steady_clock;
    using Held = std::shared_ptr<const std::vector<std::uint8_t>>;
    struct Span {  // un tramo del disco: de un archivo o de la memoria
        std::uint64_t at = 0, size = 0;
        fs::path file;
        std::uint64_t from = 0;
        std::shared_ptr<const std::vector<std::uint8_t>> bytes;
    };
    struct Open {
        const Span *span = nullptr;
        std::uint64_t used = 0;
        std::ifstream in;
    };

    std::vector<Span> spans;                                                // por posición, sin cruzarse
    std::vector<std::pair<std::uint64_t, std::vector<std::uint8_t>>> patches;  // registros de directorio cambiados
    std::uint64_t total = 0;
    std::vector<std::string> notes;
    std::size_t replaced = 0, files = 0;
    mutable std::mutex lock;
    mutable std::array<Open, 32> open;
    mutable std::uint64_t tick = 0;
    // PS2_TRACE_MODS=1: anota en stderr la primera lectura de cada archivo de mods (para probar que el juego los usa).
    std::map<fs::path, std::string> mod_keys;
    mutable std::set<fs::path> traced;
    const bool trace = std::getenv("PS2_TRACE_MODS") != nullptr;

    // --- la copia en memoria (keep). `slots` va a la par de `spans` y no cambia de tamano despues
    struct Slot {
        Held bytes;
        std::uint64_t used = 0;
        int fighter = -1;
        bool keeps = false;
    };
    std::size_t budget = 0;  // 0: apagada
    mutable std::vector<Slot> slots;
    mutable std::mutex held_lock;
    mutable std::uint64_t held = 0, held_tick = 0;
    mutable std::deque<int> wanted;
    mutable std::condition_variable wake;
    mutable std::set<int> asked;  // luchadores ya pedidos; vuelve a valer si alguno de sus archivos se solto
    bool stop = false;
    std::thread worker;
    const char *const stats = std::getenv("PS2_DISC_STATS");
    const bool counts = stats != nullptr, names = stats && *stats == '2';  // 2: ademas, cada archivo leido del disco
    mutable std::atomic<std::uint64_t> reads{0}, hits{0}, disk_us{0}, worst_us{0}, ahead{0};
    mutable Use shown;  // lo contado hasta la ultima linea de PS2_DISC_STATS
    mutable Clock::time_point last_read = Clock::now();

    ~Impl() {
        {
            const std::lock_guard guard(held_lock);
            stop = true;
        }
        wake.notify_all();
        if (worker.joinable()) worker.join();
    }

    Use use() const {
        const std::lock_guard guard(held_lock);
        return {reads, hits, disk_us, worst_us, held, ahead};
    }

    static Held load(const Span &s) {
        std::ifstream in(s.file, std::ios::binary);
        if (!in) return nullptr;
        auto bytes = std::make_shared<std::vector<std::uint8_t>>(static_cast<std::size_t>(s.size));  // lo que falte queda en cero
        in.seekg(static_cast<std::streamoff>(s.from));
        in.read(reinterpret_cast<char *>(bytes->data()), static_cast<std::streamsize>(bytes->size()));
        return bytes;
    }

    // Con held_lock tomado. Si no entra, suelta lo que hace mas que no se usa.
    void store(std::size_t i, Held bytes) const {
        if (slots[i].bytes || bytes->size() > budget) return;
        while (held + bytes->size() > budget) {
            Slot *old = nullptr;
            for (Slot &s : slots)
                if (s.bytes && (!old || s.used < old->used)) old = &s;
            if (!old) return;
            held -= old->bytes->size(), old->bytes.reset(), asked.erase(old->fighter);
        }
        held += bytes->size(), slots[i].bytes = std::move(bytes), slots[i].used = ++held_tick;
    }

    void want(int fighter) const {  // con held_lock tomado
        if (fighter < 0 || !asked.insert(fighter).second) return;
        wanted.push_back(fighter);
        wake.notify_one();
    }

    void bring() {  // el hilo que trae lo que se va a necesitar
        std::unique_lock guard(held_lock);
        for (;;) {
            wake.wait(guard, [&] { return stop || !wanted.empty(); });
            if (stop) return;
            const int fighter = wanted.front();
            wanted.pop_front();
            for (std::size_t i = 0; i < slots.size() && !stop; ++i) {
                if (slots[i].fighter != fighter || slots[i].bytes) continue;
                guard.unlock();
                Held bytes = load(spans[i]);
                guard.lock();
                if (bytes) store(i, std::move(bytes)), ++ahead;
            }
        }
    }

    Held held_of(const Span &s) const {  // la copia del archivo entero, leida ahora si no estaba
        const std::size_t i = static_cast<std::size_t>(&s - spans.data());
        if (!budget || !slots[i].keeps) return nullptr;
        {
            const std::lock_guard guard(held_lock);
            want(slots[i].fighter);
            if (slots[i].bytes) {
                slots[i].used = ++held_tick, ++hits;
                return slots[i].bytes;
            }
        }
        Held bytes = load(s);
        const std::lock_guard guard(held_lock);
        if (bytes) store(i, bytes);
        return bytes;
    }

    // PS2_DISC_STATS=1: una linea por tanda de lecturas (separadas por medio segundo o mas), para comparar con y sin keep().
    void count(Clock::time_point from) const {
        const auto now = Clock::now();
        const auto us = static_cast<std::uint64_t>(std::chrono::duration_cast<std::chrono::microseconds>(now - from).count());
        const std::lock_guard guard(held_lock);
        if (from - last_read > std::chrono::milliseconds(500) && reads > shown.reads) {
            std::fprintf(stderr, "[disco] tanda: %llu lecturas, %llu de memoria, %.1f ms, la peor %.2f ms; en memoria %.1f MB, %llu archivos traidos antes\n",
                         static_cast<unsigned long long>(reads - shown.reads), static_cast<unsigned long long>(hits - shown.hits), double(disk_us - shown.disk_us) / 1e3,
                         double(worst_us) / 1e3, double(held) / 1048576.0, static_cast<unsigned long long>(ahead.load()));
            shown = {reads, hits, disk_us, 0, held, ahead}, worst_us = 0;
        }
        ++reads, disk_us += us;
        if (us > worst_us) worst_us = us;
        last_read = now;
    }

    void read_span(const Span &s, std::uint64_t at, std::uint8_t *out, std::size_t size) const {
        if (s.bytes) return static_cast<void>(std::memcpy(out, s.bytes->data() + s.from + at, size));
        const auto from = counts ? Clock::now() : Clock::time_point{};
        if (const Held kept = held_of(s)) {
            std::memcpy(out, kept->data() + at, size);
            if (counts) count(from);
            return;
        }
        read_file(s, at, out, size);
        if (counts) count(from);
        if (names) std::fprintf(stderr, "[disco] lee %s +%llu %zu\n", s.file.generic_string().c_str(), static_cast<unsigned long long>(at), size);
    }

    void read_file(const Span &s, std::uint64_t at, std::uint8_t *out, std::size_t size) const {
        const std::lock_guard guard(lock);
        Open *slot = &open[0];
        for (Open &o : open) {
            if (o.span == &s) {
                slot = &o;
                break;
            }
            if (o.used < slot->used) slot = &o;
        }
        if (trace && traced.insert(s.file).second)
            if (const auto key = mod_keys.find(s.file); key != mod_keys.end()) std::fprintf(stderr, "[mods] lee %s\n", key->second.c_str());
        if (slot->span != &s) {
            slot->in = std::ifstream(s.file, std::ios::binary);
            slot->span = &s;
        }
        slot->used = ++tick;
        slot->in.clear();
        slot->in.seekg(static_cast<std::streamoff>(s.from + at));
        slot->in.read(reinterpret_cast<char *>(out), static_cast<std::streamsize>(size));  // lo que falte queda en cero
    }

    std::size_t read(std::uint64_t offset, void *out, std::size_t size) const {
        if (offset >= total) return 0;
        size = static_cast<std::size_t>(std::min<std::uint64_t>(size, total - offset));
        auto *to = static_cast<std::uint8_t *>(out);
        std::memset(to, 0, size);
        const std::uint64_t end = offset + size;
        for (auto it = std::upper_bound(spans.begin(), spans.end(), offset, [](std::uint64_t at, const Span &s) { return at < s.at + s.size; });
             it != spans.end() && it->at < end; ++it) {
            const std::uint64_t a = std::max(offset, it->at), b = std::min(end, it->at + it->size);
            if (a < b) read_span(*it, a - it->at, to + (a - offset), static_cast<std::size_t>(b - a));
        }
        for (const auto &[at, bytes] : patches) {
            const std::uint64_t a = std::max(offset, at), b = std::min(end, at + bytes.size());
            if (a < b) std::memcpy(to + (a - offset), bytes.data() + (a - at), static_cast<std::size_t>(b - a));
        }
        return size;
    }
};

AssetDisc::AssetDisc(const fs::path &folder, const Replacements &first) : impl_(std::make_unique<Impl>()) {
    Impl &d = *impl_;
    const Manifest m = read_manifest(folder);
    std::vector<File> list = m.files;
    const std::string &afs_name = m.afs_name, &program = m.program;
    const std::size_t afs_count = m.afs_count;
    d.total = m.total;
    for (const auto &s : m.meta) d.spans.push_back({s[0] * kSector, s[1] * kSector, folder / kMeta, s[2], {}});

    // mods/<ruta del juego>, sin distinguir mayúsculas. mods/audio lo lee el reemplazo de sonidos por número, no este código.
    std::map<std::string, fs::path> mods;
    std::error_code error;
    for (fs::recursive_directory_iterator it(folder / kMods, error), end; !error && it != end; it.increment(error)) {
        std::error_code bad;
        if (!it->is_regular_file(bad)) continue;
        const std::string key = lower(utf8(it->path().lexically_relative(folder / kMods)));
        if (!key.starts_with("audio/")) mods[key] = it->path();
    }

    for (const auto &[key, path] : first) mods[key] = path;

    bool repack = false;
    std::vector<std::size_t> grown;  // archivos del disco (fuera del AFS) que no entran en su lugar
    for (std::size_t i = 0; i < list.size(); ++i) {
        File &f = list[i];
        f.path = folder / path_of(f.to);
        bool mod = false;
        if (const auto found = mods.find(lower(f.key)); found != mods.end()) {
            // El programa traducido es el original: otro ejecutable en el disco no cambiaría el juego, solo lo rompería.
            if (f.key == program) d.notes.push_back(f.key + ": el ejecutable no se puede reemplazar; se usa el original");
            else f.path = found->second, mod = true, d.mod_keys[f.path] = f.key;
            mods.erase(found);
        }
        f.now = fs::file_size(f.path, error);
        // En un teléfono viejo la memoria compartida contesta mal por un momento (un Galaxy J2 Prime dijo que faltaba un archivo que estaba): se pregunta de nuevo antes de creerle.
        for (int again = 0; error && again < 10; ++again) std::this_thread::sleep_for(std::chrono::milliseconds(50)), f.now = fs::file_size(f.path, error);
        if (error == std::errc::no_such_file_or_directory) throw Error("falta " + utf8(f.path) + ": borrá la carpeta assets (guardá mods/) y volvé a instalar");
        if (error) throw Error("no se puede leer " + utf8(f.path) + " (" + error.message() + "): cerrá el juego y volvé a abrirlo");
        if (f.now > kMostFile) throw Error(utf8(f.path) + ": demasiado grande (más de 1 GB)");
        ++d.files;
        if (!mod && f.now == f.size) continue;
        ++d.replaced;
        d.notes.push_back(f.key + " <- " + utf8(f.path) + " (" + std::to_string(f.size) + " -> " + std::to_string(f.now) + " bytes)");
        if (f.now == f.size) continue;
        if (f.id >= 0) repack = true;
        else grown.push_back(i);
    }
    for (const auto &[key, path] : mods) d.notes.push_back("mods/" + key + ": el juego no tiene un archivo con esa ruta; no se usa");

    const auto sort_spans = [&] {
        std::erase_if(d.spans, [](const Impl::Span &s) { return s.size == 0; });
        std::sort(d.spans.begin(), d.spans.end(), [](const Impl::Span &a, const Impl::Span &b) { return a.at < b.at; });
        for (std::size_t i = 1; i < d.spans.size(); ++i)
            if (d.spans[i].at < d.spans[i - 1].at + d.spans[i - 1].size) throw Error("el manifiesto tiene tramos que se cruzan: volvé a instalar");
        for (Impl::Open &o : d.open) o = {};  // los punteros a tramos cambiaron
    };
    // Primero, el disco con todo en su lugar: de ahí salen los directorios y las tablas del AFS.
    for (const File &f : list)
        if (f.now == f.size || (f.id >= 0 && repack)) d.spans.push_back({f.sector * kSector, std::min(f.now, whole_sectors(f.size)), f.path, 0, {}});
    sort_spans();
    if (!repack && grown.empty()) return;

    const IsoImage iso([this](std::uint64_t at, void *out, std::size_t n) { return impl_->read(at, out, n); }, d.total);
    std::uint64_t end = d.total + 16ull * kSector;
    const auto move_file = [&](const std::string &path, std::uint64_t size) {  // el directorio pasa a decir que está en `end`
        const IsoEntry *e = iso.find(path);
        if (!e) throw Error("el disco no tiene " + path);
        if (end / kSector > 0xFFFFFFFFull || size > 0xFFFFFFFFull) throw Error("los reemplazos son demasiado grandes");
        std::vector<std::uint8_t> record(16);  // +2: sector y +10: tamaño, cada uno en los dos órdenes de bytes
        const auto both = [&](std::size_t at, std::uint32_t v) {
            put_le32(&record[at], v);
            for (int i = 0; i < 4; ++i) record[at + 4 + static_cast<std::size_t>(i)] = static_cast<std::uint8_t>(v >> (24 - 8 * i));
        };
        both(0, static_cast<std::uint32_t>(end / kSector));
        both(8, static_cast<std::uint32_t>(size));
        d.patches.emplace_back(e->record_at + 2, std::move(record));
    };
    std::vector<Impl::Span> added;
    for (const std::size_t i : grown) {
        move_file(list[i].to, list[i].now);
        added.push_back({end, list[i].now, list[i].path, 0, {}});
        end += whole_sectors(list[i].now);
    }
    if (repack) {
        std::vector<const File *> entries(afs_count, nullptr);
        for (const File &f : list)
            if (f.id >= 0 && static_cast<std::size_t>(f.id) < afs_count) entries[static_cast<std::size_t>(f.id)] = &f;
        if (std::find(entries.begin(), entries.end(), nullptr) != entries.end()) throw Error("el manifiesto no tiene todas las entradas del AFS: volvé a instalar");
        const IsoEntry *container = iso.find(afs_name);
        const std::uint64_t afs_at = container ? std::uint64_t{container->sector} * kSector : 0, first_at = entries.empty() ? 0 : entries[0]->sector * kSector;
        if (!container || first_at < afs_at + 16 + afs_count * 8 || first_at - afs_at > container->size) throw Error("el manifiesto no coincide con el disco: volvé a instalar");
        const std::uint64_t first = first_at - afs_at;
        // Cabecera y tabla de nombres originales; cambian las posiciones y los tamaños.
        auto head = std::make_shared<std::vector<std::uint8_t>>(first);
        d.read(afs_at, head->data(), head->size());
        std::uint8_t *names_row = head->data() + 8 + afs_count * 8;
        if (le32(names_row + 4) != afs_count * 48) throw Error("las tablas del AFS están dañadas: volvé a instalar");
        auto names = std::make_shared<std::vector<std::uint8_t>>(le32(names_row + 4));
        d.read(afs_at + le32(names_row), names->data(), names->size());
        std::uint64_t at = first;
        for (std::size_t i = 0; i < afs_count; ++i) {
            put_le32(head->data() + 8 + i * 8, static_cast<std::uint32_t>(at));
            put_le32(head->data() + 12 + i * 8, static_cast<std::uint32_t>(entries[i]->now));
            added.push_back({end + at, entries[i]->now, entries[i]->path, 0, {}});
            at += whole_sectors(entries[i]->now);
        }
        put_le32(names_row, static_cast<std::uint32_t>(at));
        added.push_back({end, first, {}, 0, head});
        added.push_back({end + at, names->size(), {}, 0, names});
        move_file(afs_name, at + names->size());
        end += at + whole_sectors(names->size());
    }
    d.total = end;
    d.spans.insert(d.spans.end(), added.begin(), added.end());
    sort_spans();
}

AssetDisc::~AssetDisc() = default;
AssetDisc::AssetDisc(AssetDisc &&) noexcept = default;
std::uint64_t AssetDisc::bytes() const { return impl_->total; }
std::size_t AssetDisc::read(std::uint64_t offset, void *out, std::size_t size) const { return impl_->read(offset, out, size); }
AssetDisc::Use AssetDisc::use() const { return impl_->use(); }

void AssetDisc::keep(std::size_t megabytes) {
    Impl &d = *impl_;
    if (d.budget || !megabytes) return;
    d.slots.resize(d.spans.size());
    for (std::size_t i = 0; i < d.spans.size(); ++i) {
        const Impl::Span &s = d.spans[i];
        if (s.bytes || s.file.empty() || s.size > (8u << 20)) continue;
        std::string path = "/" + s.file.generic_string();
        std::ranges::transform(path, path.begin(), [](unsigned char c) { return static_cast<char>(std::toupper(c)); });
        const auto in = [&](const char *folder) { return path.find(folder) != std::string::npos; };
        if (in("/BGM/") || in("/COMIC/") || s.file.filename() == kMeta) continue;
        d.slots[i].keeps = true, d.slots[i].fighter = fighter_of(path);
    }
    d.budget = megabytes << 20;
    d.worker = std::thread([&d] { d.bring(); });
}

void AssetDisc::expect(unsigned fighter) {
    Impl &d = *impl_;
    if (!d.budget) return;
    const std::lock_guard guard(d.held_lock);
    d.want(static_cast<int>(fighter));
}

const std::vector<std::string> &AssetDisc::notes() const { return impl_->notes; }
std::size_t AssetDisc::replaced() const { return impl_->replaced; }
std::size_t AssetDisc::files() const { return impl_->files; }

}
