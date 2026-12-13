// Lector ISO 9660 de solo lectura (sectores de 2048 bytes, una capa), sin dependencias. La imagen es un dato no confiable: todo
// tamaño, posición y nombre se comprueba, y ante algo que no cierra se lanza assets::Error en vez de seguir con datos a medias.
#pragma once

#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <functional>
#include <stdexcept>
#include <string>
#include <vector>

namespace assets {

inline constexpr std::uint32_t kSector = 2048;

struct Error : std::runtime_error {
    using std::runtime_error::runtime_error;
};

// Lee `size` bytes en `offset`; devuelve cuántos leyó.
using ReadAt = std::function<std::size_t(std::uint64_t offset, void *out, std::size_t size)>;

struct IsoEntry {
    std::string path;             // con "/", sin ";1", tal como está en el disco
    std::uint32_t sector = 0;
    std::uint32_t size = 0;
    std::uint64_t record_at = 0;  // posición en la imagen de su registro de directorio (para cambiarlo de lugar)
};

class IsoImage {
public:
    explicit IsoImage(const std::filesystem::path &file);
    IsoImage(ReadAt read, std::uint64_t bytes);

    const std::string &volume_id() const { return volume_; }
    std::uint64_t sectors() const { return bytes_ / kSector; }
    const std::vector<IsoEntry> &files() const { return files_; }  // ordenados por sector
    const IsoEntry *find(const std::string &path) const;           // sin distinguir mayúsculas
    void read(std::uint64_t offset, void *out, std::size_t size) const;  // todo o Error
    std::vector<std::uint8_t> read_file(const IsoEntry &entry, std::size_t limit) const;

private:
    void index();
    ReadAt read_;
    std::uint64_t bytes_ = 0;
    std::string volume_;
    std::vector<IsoEntry> files_;
};

// El nombre del volumen si `file` parece una imagen ISO 9660; vacío si no (no lanza).
std::string probe_volume(const std::filesystem::path &file);

std::uint32_t le32(const std::uint8_t *p);
void put_le32(std::uint8_t *p, std::uint32_t v);
std::string lower(std::string text);      // solo ASCII
std::string utf8(const std::filesystem::path &path);
std::filesystem::path path_of(const std::string &utf8_text);

}
