#include "install.hpp"

#include "afs.hpp"
#include "sha1.hpp"
#include "sha256.hpp"

#include <algorithm>
#include <chrono>
#include <cstdio>
#include <fstream>
#include <sstream>
#include <thread>

namespace assets {

namespace fs = std::filesystem;

namespace {

struct Row {  // un archivo de assets/: qué sectores del disco ocupa
    std::uint64_t sector;
    std::uint32_t size;
    std::string from, to;  // nombre dentro del disco y ruta dentro de assets/
};

std::string afs_folder(const std::string &afs) { return afs.substr(0, afs.rfind('.')) + "/"; }  // DATA/AFSDATA.AFS -> DATA/AFSDATA/

class Writer {
public:
    explicit Writer(const fs::path &file) : file_(file) {
        std::error_code error;
        fs::create_directories(file.parent_path(), error);
        out_.open(file, std::ios::binary | std::ios::trunc);
        if (!out_) fail();
    }
    void add(const void *data, std::size_t size) {
        if (!out_.write(static_cast<const char *>(data), static_cast<std::streamsize>(size))) fail();
    }
    void close() {
        out_.close();
        if (!out_) fail();
    }

private:
    [[noreturn]] void fail() { throw Error("no se puede escribir " + utf8(file_) + " (¿disco lleno o sin permiso?)"); }
    fs::path file_;
    std::ofstream out_;
};

// Borra solo la carpeta que este programa crea: "<algo>.parcial", nunca la raíz ni una ruta vacía.
void remove_partial(const fs::path &partial) {
    if (partial.extension() != ".parcial" || partial.stem().empty()) return;
    std::error_code error;
    fs::remove_all(partial, error);
}

// Los mods del usuario nunca se borran: si quedaron dentro de la carpeta a medias, vuelven a assets/mods antes de borrarla.
void rescue_mods(const fs::path &partial, const fs::path &target) {
    std::error_code error;
    if (!fs::exists(partial / kMods, error) || fs::is_empty(partial / kMods, error)) return;
    fs::create_directories(target, error);
    fs::rename(partial / kMods, target / kMods, error);
    if (error) throw Error("la instalación falló y tus mods quedaron en " + utf8(partial / kMods) + ": movelos antes de repetir");
}

}

namespace {

// Pone una extracción terminada (con su manifiesto) en su lugar definitivo. Desde acá solo se cambian nombres. Un antivirus o el explorador
// pueden tener algo abierto un momento: se reintenta. Si igual no se puede, la extracción queda en "<carpeta>.parcial" y la próxima
// instalación solo termina este paso; los mods del usuario vuelven a assets/mods.
void finish(const fs::path &partial, const fs::path &target) {
    std::error_code error;
    for (int attempt = 0; attempt < 10; ++attempt) {
        if (attempt) std::this_thread::sleep_for(std::chrono::milliseconds(100));
        if (fs::exists(target / kMods, error)) {
            fs::rename(target / kMods, partial / kMods, error);
            if (error) continue;
        }
        fs::remove(target, error);  // solo puede borrar una carpeta vacía
        fs::rename(partial, target, error);
        if (!error) {
            fs::create_directories(target / kMods, error);
            return;
        }
    }
    const std::string why = error.message();
    rescue_mods(partial, target);
    throw Error("los archivos ya se copiaron, pero no se pudo renombrar " + utf8(partial.filename()) + " a " + utf8(target.filename()) + " (" + why +
                "): cerrá lo que esté usando la carpeta y volvé a abrir el programa");
}

}

bool installed(const fs::path &folder) {
    std::error_code error;
    return fs::is_regular_file(folder / kManifest, error);
}

std::optional<fs::path> find_iso(const std::vector<fs::path> &folders, const KnownDisc &known) {
    for (const fs::path &folder : folders) {
        std::error_code error;
        std::vector<fs::path> found;
        for (fs::directory_iterator it(folder, error), end; !error && it != end; it.increment(error)) {
            std::error_code bad;
            if (it->is_regular_file(bad) && lower(utf8(it->path().extension())) == ".iso") found.push_back(it->path());
        }
        std::sort(found.begin(), found.end());  // el orden del sistema de archivos cambia de una PC a otra
        for (const fs::path &file : found)
            if (probe_volume(file) == known.volume) return file;
    }
    return std::nullopt;
}

void install(const fs::path &iso_file, const fs::path &folder, const KnownDisc &known, const Progress &progress) {
    const IsoImage iso(iso_file);
    if (iso.volume_id() != known.volume)
        throw Error("la imagen es de otro disco (volumen " + iso.volume_id() + "; se espera " + known.volume + ")");
    for (const auto &[path, hash] : known.files)
        if (!iso.find(path)) throw Error("a la imagen le falta " + path);
    for (const IsoEntry &e : iso.files())
        if (!known.files.count(e.path) || !safe_relative(e.path)) throw Error("la imagen tiene un archivo que no es del disco original: " + e.path);

    const auto same_hash = [&](const std::string &path, Sha256 &sum) {
        if (sum.hex() != known.files.at(path)) throw Error(path + " no coincide con el disco original: la copia está dañada o modificada");
    };
    // El ejecutable primero: es chico, dice si la edición es la buena y trae los nombres del AFS.
    const IsoEntry &program = *iso.find(known.program), &container = *iso.find(known.afs);
    const auto program_bytes = iso.read_file(program, 64u << 20);
    Sha256 program_sum;
    program_sum.add(program_bytes.data(), program_bytes.size());
    same_hash(known.program, program_sum);
    if (!known.program_sha1.empty() || !known.program_md5.empty()) {
        Sha1 sha1;
        Md5 md5;
        sha1.add(program_bytes.data(), program_bytes.size()), md5.add(program_bytes.data(), program_bytes.size());
        if ((!known.program_sha1.empty() && sha1.hex() != known.program_sha1) || (!known.program_md5.empty() && md5.hex() != known.program_md5))
            throw Error(known.program + " no coincide con el disco original (sha1/md5): la copia está dañada o modificada");
        std::fprintf(stderr, "[assets] %s: sha256, sha1 y md5 coinciden\n", known.program.c_str());
    }
    const std::uint64_t afs_at = std::uint64_t{container.sector} * kSector;
    const Afs afs = read_afs([&](std::uint64_t at, void *out, std::size_t n) { return iso.read(afs_at + at, out, n), n; }, container.size);
    const auto names = afs_paths(afs, program_bytes);

    std::vector<Row> rows;
    for (const IsoEntry &e : iso.files())
        if (&e != &container) rows.push_back({e.sector, e.size, e.path, e.path});
    for (std::size_t i = 0; i < names.size(); ++i)
        rows.push_back({container.sector + std::uint64_t{afs.entries[i].offset} / kSector, afs.entries[i].size, known.afs + "#" + std::to_string(i), afs_folder(known.afs) + names[i]});
    std::sort(rows.begin(), rows.end(), [](const Row &a, const Row &b) { return a.sector < b.sector; });

    std::error_code error;
    if (installed(folder)) throw Error("ya hay una instalación en " + utf8(folder));
    for (fs::directory_iterator it(folder, error), end; !error && it != end; it.increment(error))
        if (it->path().filename() != kMods) throw Error("la carpeta " + utf8(folder) + " ya existe y tiene otros archivos");
    const fs::path target = fs::absolute(folder).lexically_normal();
    fs::path partial = target;
    partial += ".parcial";
    rescue_mods(partial, target);  // de una instalación cortada justo al final
    if (installed(partial)) {      // ídem: ya estaba todo copiado y comprobado
        finish(partial, target);
        if (progress) progress(1.0, "listo");
        return;
    }
    remove_partial(partial);
    fs::create_directories(partial, error);
    const auto space = fs::space(partial, error);
    if (!error && space.available < iso.sectors() * kSector + (64u << 20)) {
        remove_partial(partial);
        throw Error("falta espacio en el disco: hacen falta " + std::to_string((iso.sectors() * kSector >> 20) + 64) + " MB libres");
    }

    try {
        // Una sola pasada por la imagen, en orden: cada sector va a su archivo o, si no es de ninguno y trae algo, a disc_meta.bin.
        std::ostringstream manifest;
        manifest << "# Instalacion de " << known.volume << ": que sectores del disco ocupa cada archivo. Lo escribe el instalador; no editar.\n"
                 << "TOTAL_SECTORS\t" << iso.sectors() << "\tLAYER1\t0\n"
                 << "PROGRAM\t" << known.program << "\n"
                 << "AFS\t" << known.afs << "\t" << names.size() << "\n";
        Writer meta(partial / kMeta);
        std::uint64_t meta_bytes = 0, loose_from = 0, loose_count = 0;
        const auto close_run = [&] {
            if (loose_count) manifest << "META\t" << loose_from << "\t" << loose_count << "\t" << meta_bytes - loose_count * kSector << "\n";
            loose_count = 0;
        };
        std::vector<std::uint8_t> buffer(4u << 20);
        Sha256 afs_sum;
        const std::uint64_t total = iso.sectors(), afs_end = afs_at + container.size;
        std::uint64_t told = ~0ull;
        const auto tell = [&](std::uint64_t sector, const std::string &what) {
            if (!progress || sector * 1000 / total == told) return;
            told = sector * 1000 / total;
            if (!progress(static_cast<double>(sector) / static_cast<double>(total), what)) throw Error("instalación cancelada");
        };
        const auto count_afs = [&](std::uint64_t at, const std::uint8_t *data, std::size_t size) {  // la parte de este tramo que es del AFS
            const std::uint64_t from = std::max(at, afs_at), to = std::min(at + size, afs_end);
            if (from < to) afs_sum.add(data + (from - at), static_cast<std::size_t>(to - from));
        };
        const auto loose = [&](std::uint64_t sector) {
            iso.read(sector * kSector, buffer.data(), kSector);
            count_afs(sector * kSector, buffer.data(), kSector);
            if (std::all_of(buffer.begin(), buffer.begin() + kSector, [](std::uint8_t b) { return b == 0; })) return close_run();
            if (!loose_count++) loose_from = sector;
            meta.add(buffer.data(), kSector);
            meta_bytes += kSector;
        };
        std::uint64_t at = 0;
        for (const Row &row : rows) {
            if (row.sector < at) throw Error(row.from + ": comparte sectores con otro archivo");
            for (; at < row.sector; ++at) loose(at);
            close_run();
            tell(at, row.to);
            Writer out(partial / path_of(row.to));
            Sha256 sum;
            const bool packed = row.from.find('#') != std::string::npos;
            const std::uint64_t sectors = (std::uint64_t{row.size} + kSector - 1) / kSector;
            for (std::uint64_t done = 0; done < sectors * kSector;) {
                const std::size_t n = static_cast<std::size_t>(std::min<std::uint64_t>(buffer.size(), sectors * kSector - done));
                const std::uint64_t from = row.sector * kSector + done;
                iso.read(from, buffer.data(), n);
                const std::size_t mine = static_cast<std::size_t>(std::min<std::uint64_t>(n, row.size - std::min<std::uint64_t>(done, row.size)));
                if (std::any_of(buffer.begin() + mine, buffer.begin() + n, [](std::uint8_t b) { return b != 0; }))
                    throw Error(row.from + ": hay datos después de su final; no es el disco original");
                out.add(buffer.data(), mine);
                if (packed) count_afs(from, buffer.data(), n);
                else sum.add(buffer.data(), mine);
                done += n;
                tell(row.sector + done / kSector, row.to);
            }
            out.close();
            if (!packed) same_hash(row.from, sum);
            manifest << "FILE\t0\t" << row.sector << "\t" << row.size << "\t" << row.from << "\t" << row.to << "\n";
            at = row.sector + sectors;
        }
        for (; at < iso.sectors(); ++at) loose(at);
        close_run();
        meta.close();
        same_hash(known.afs, afs_sum);

        const std::string text = manifest.str();
        Writer out(partial / kManifest);
        out.add(text.data(), text.size());
        out.close();
    } catch (...) {
        remove_partial(partial);  // a medias y sin nada del usuario: mods/ se mueve recién en finish()
        throw;
    }
    finish(partial, target);
    if (progress) progress(1.0, "listo");
}

}
