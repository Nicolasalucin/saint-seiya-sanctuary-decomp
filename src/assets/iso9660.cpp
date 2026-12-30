#include "iso9660.hpp"

#include <algorithm>
#include <cstring>
#include <fstream>
#include <memory>
#include <mutex>
#include <set>
#ifdef __ANDROID__
#include <charconv>
#include <sys/stat.h>
#include <unistd.h>
#endif

namespace assets {

namespace {
constexpr std::uint32_t kMostDirectory = 16u << 20;  // un registro ocupa 34 bytes o más: 16 MB es medio millón de nombres
constexpr int kMostDepth = 16;
}

std::uint32_t le32(const std::uint8_t *p) { return p[0] | p[1] << 8 | p[2] << 16 | static_cast<std::uint32_t>(p[3]) << 24; }

void put_le32(std::uint8_t *p, std::uint32_t v) {
    for (int i = 0; i < 4; ++i) p[i] = static_cast<std::uint8_t>(v >> (8 * i));
}

std::string lower(std::string text) {
    for (char &c : text)
        if (c >= 'A' && c <= 'Z') c = static_cast<char>(c + 32);
    return text;
}

std::string utf8(const std::filesystem::path &path) {
    const std::u8string text = path.generic_u8string();
    return {reinterpret_cast<const char *>(text.data()), text.size()};
}

std::filesystem::path path_of(const std::string &text) {
    return std::filesystem::path(std::u8string(reinterpret_cast<const char8_t *>(text.data()), text.size()));
}

IsoImage::IsoImage(const std::filesystem::path &file) {
#ifdef __ANDROID__
    // Elegido con el selector del sistema (platform::ask_for_iso): un archivo ya abierto, no una ruta.
    if (const std::string name = file.string(); name.rfind("fd:", 0) == 0) {
        int fd = -1;
        struct stat about {};
        if (std::from_chars(name.data() + 3, name.data() + name.size(), fd).ec != std::errc() || fstat(fd, &about) != 0) throw Error("no se puede abrir la imagen elegida");
        bytes_ = static_cast<std::uint64_t>(about.st_size);
        read_ = [fd](std::uint64_t offset, void *out, std::size_t size) -> std::size_t {
            std::size_t done = 0;
            while (done < size) {
                const ssize_t n = pread64(fd, static_cast<char *>(out) + done, size - done, static_cast<off64_t>(offset + done));
                if (n <= 0) break;
                done += static_cast<std::size_t>(n);
            }
            return done;
        };
        index();
        return;
    }
#endif
    std::error_code error;
    bytes_ = std::filesystem::file_size(file, error);
    auto in = std::make_shared<std::ifstream>(file, std::ios::binary);
    if (error || !*in) throw Error("no se puede abrir la imagen " + utf8(file));
    auto lock = std::make_shared<std::mutex>();
    read_ = [in, lock](std::uint64_t offset, void *out, std::size_t size) -> std::size_t {
        const std::lock_guard guard(*lock);
        in->clear();
        in->seekg(static_cast<std::streamoff>(offset));
        if (!*in) return 0;
        in->read(static_cast<char *>(out), static_cast<std::streamsize>(size));
        return static_cast<std::size_t>(in->gcount());
    };
    index();
}

IsoImage::IsoImage(ReadAt read, std::uint64_t bytes) : read_(std::move(read)), bytes_(bytes) { index(); }

void IsoImage::read(std::uint64_t offset, void *out, std::size_t size) const {
    if (offset > bytes_ || size > bytes_ - offset) throw Error("la imagen está cortada: se pidió un dato después de su final");
    if (size && read_(offset, out, size) != size) throw Error("no se pudo leer la imagen (¿disco dañado o archivo en uso?)");
}

std::vector<std::uint8_t> IsoImage::read_file(const IsoEntry &entry, std::size_t limit) const {
    if (entry.size > limit) throw Error(entry.path + ": más grande de lo que debería");
    std::vector<std::uint8_t> out(entry.size);
    read(std::uint64_t{entry.sector} * kSector, out.data(), out.size());
    return out;
}

const IsoEntry *IsoImage::find(const std::string &path) const {
    const std::string key = lower(path);
    for (const IsoEntry &e : files_)
        if (lower(e.path) == key) return &e;
    return nullptr;
}

void IsoImage::index() {
    if (bytes_ % kSector) throw Error("no es una imagen .iso de 2048 bytes por sector (el tamaño no es múltiplo)");
    if (bytes_ < 17ull * kSector) throw Error("el archivo es demasiado chico para ser una imagen de disco");
    std::uint8_t pvd[kSector];
    read(16ull * kSector, pvd, sizeof pvd);
    if (std::memcmp(pvd, "\x01" "CD001", 6) != 0) throw Error("no es una imagen ISO 9660");
    volume_.assign(reinterpret_cast<const char *>(pvd + 40), 32);
    volume_.erase(volume_.find_last_not_of(std::string(" \0", 2)) + 1);

    struct Dir {
        std::string prefix;
        std::uint32_t sector, size;
        int depth;
    };
    std::vector<Dir> todo{{"", le32(pvd + 158), le32(pvd + 166), 0}};
    std::set<std::uint32_t> seen{todo[0].sector};
    std::set<std::string> names;
    while (!todo.empty()) {
        const Dir dir = todo.back();
        todo.pop_back();
        const std::string shown = dir.prefix.empty() ? "/" : dir.prefix;
        if (dir.size > kMostDirectory || dir.depth > kMostDepth) throw Error("directorio imposible en la imagen: " + shown);
        std::vector<std::uint8_t> data((std::size_t{dir.size} + kSector - 1) / kSector * kSector);
        const std::uint64_t base = std::uint64_t{dir.sector} * kSector;
        read(base, data.data(), data.size());
        for (std::size_t at = 0; at < dir.size;) {
            const std::size_t length = data[at];
            if (!length) {  // relleno hasta el final del sector
                at = (at / kSector + 1) * kSector;
                continue;
            }
            const std::uint8_t *rec = &data[at];
            // Un registro no cruza sectores (ECMA-119 6.8.1.1) y tiene 33 bytes más el nombre.
            if (length < 34 || at % kSector + length > kSector || 33u + rec[32] > length) throw Error("registro de directorio dañado en " + shown);
            const std::uint64_t record_at = base + at;
            at += length;
            std::string name(reinterpret_cast<const char *>(rec + 33), rec[32]);
            if (name == std::string(1, '\0') || name == std::string(1, '\1')) continue;  // "." y ".."
            name = name.substr(0, name.find(';'));
            if (name.empty() || name.find_first_of("/\\") != std::string::npos) throw Error("nombre inválido en " + shown);
            const std::string path = dir.prefix + name;
            if (rec[25] & 0x80) throw Error(path + ": archivo en varias partes, no soportado");
            if (!names.insert(lower(path)).second) throw Error("ruta repetida en la imagen: " + path);
            const std::uint32_t sector = le32(rec + 2), size = le32(rec + 10);
            if (std::uint64_t{sector} * kSector + size > bytes_) throw Error(path + ": queda fuera de la imagen (copia incompleta)");
            if (rec[25] & 2) {
                if (!seen.insert(sector).second) throw Error("directorio repetido en la imagen: " + path);
                todo.push_back({path + "/", sector, size, dir.depth + 1});
            } else {
                files_.push_back({path, sector, size, record_at});
            }
        }
    }
    std::sort(files_.begin(), files_.end(), [](const IsoEntry &a, const IsoEntry &b) { return a.sector != b.sector ? a.sector < b.sector : a.path < b.path; });
}

std::string probe_volume(const std::filesystem::path &file) {
    std::ifstream in(file, std::ios::binary);
    char pvd[72] = {};
    if (!in.seekg(16 * kSector) || !in.read(pvd, sizeof pvd) || std::memcmp(pvd, "\x01" "CD001", 6) != 0) return {};
    std::string volume(pvd + 40, 32);
    return volume.erase(volume.find_last_not_of(std::string(" \0", 2)) + 1);
}

}
