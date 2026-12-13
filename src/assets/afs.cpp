#include "afs.hpp"

#include <cstring>
#include <set>

namespace assets {

Afs read_afs(const ReadAt &read, std::uint64_t bytes) {
    const auto get = [&](std::uint64_t at, std::size_t size) {
        if (at > bytes || size > bytes - at) throw Error("AFS: una tabla queda fuera del archivo");
        std::vector<std::uint8_t> out(size);
        if (read(at, out.data(), size) != size) throw Error("AFS: lectura cortada");
        return out;
    };
    const auto head = get(0, 8);
    if (std::memcmp(head.data(), "AFS\0", 4) != 0) throw Error("AFS: falta la firma");
    const std::uint32_t count = le32(&head[4]);
    if (!count || count > 65535) throw Error("AFS: cantidad de entradas imposible");
    const auto toc = get(8, (std::size_t{count} + 1) * 8);
    Afs afs;
    afs.names_offset = le32(&toc[std::size_t{count} * 8]);
    afs.names_size = le32(&toc[std::size_t{count} * 8 + 4]);
    if (afs.names_size != count * 48u) throw Error("AFS: falta la tabla de nombres");
    const auto names = get(afs.names_offset, afs.names_size);
    std::uint64_t next = 0;
    for (std::uint32_t i = 0; i < count; ++i) {
        AfsEntry e{le32(&toc[i * 8ull]), le32(&toc[i * 8ull + 4]), {}};
        const char *name = reinterpret_cast<const char *>(&names[i * 48ull]);
        e.name.assign(name, strnlen(name, 32));
        if (e.offset % kSector || (i ? e.offset != next : e.offset < 16 + count * 8ull)) throw Error("AFS: las entradas no están pegadas una a otra");
        next = e.offset + (std::uint64_t{e.size} + kSector - 1) / kSector * kSector;
        afs.entries.push_back(std::move(e));
    }
    if (afs.names_offset != next) throw Error("AFS: la tabla de nombres no está detrás de la última entrada");
    return afs;
}

bool safe_relative(const std::string &path) {
    static const std::set<std::string> reserved{"con",  "prn",  "aux",  "nul",  "com1", "com2", "com3", "com4", "com5", "com6", "com7",
                                                "com8", "com9", "lpt1", "lpt2", "lpt3", "lpt4", "lpt5", "lpt6", "lpt7", "lpt8", "lpt9"};
    if (path.empty() || path.size() > 200) return false;
    for (std::size_t at = 0; at <= path.size();) {
        const std::size_t end = std::min(path.find('/', at), path.size());
        const std::string part = path.substr(at, end - at);
        if (part.empty() || part.front() == '.' || part.back() == '.') return false;
        for (const char c : part)
            if (!((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_' || c == '-' || c == '.')) return false;
        if (reserved.count(lower(part.substr(0, part.find('.'))))) return false;
        at = end + 1;
    }
    return true;
}

std::vector<std::string> afs_paths(const Afs &afs, const std::vector<std::uint8_t> &program) {
    std::vector<std::string> out;
    std::set<std::string> seen;
    std::string text;
    for (std::size_t i = 0; i <= program.size() && out.size() < afs.entries.size(); ++i) {
        const std::uint8_t c = i < program.size() ? program[i] : 0;
        if (c >= ' ' && c <= '~') {
            text += static_cast<char>(c == '\\' ? '/' : c);
            continue;
        }
        const std::size_t slash = text.rfind('/');
        if (slash != std::string::npos && lower(text.substr(slash + 1)) == lower(afs.entries[out.size()].name)) {
            if (!safe_relative(text)) throw Error("ruta inválida en el ejecutable: " + text);
            if (!seen.insert(lower(text)).second) throw Error("ruta repetida en el ejecutable: " + text);
            out.push_back(text);
        }
        text.clear();
    }
    if (out.size() != afs.entries.size()) throw Error("el ejecutable no nombra todos los archivos del AFS: no es la edición esperada");
    return out;
}

}
