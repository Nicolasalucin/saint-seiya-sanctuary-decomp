// Contenedor AFS (CRI): "AFS\0", cantidad, tabla (posición, tamaño) y tabla de nombres de 48 bytes por entrada (F-0008).
#pragma once

#include "iso9660.hpp"

namespace assets {

struct AfsEntry {
    std::uint32_t offset = 0, size = 0;  // desde el principio del AFS
    std::string name;                    // sin carpeta; se repite entre entradas
};

struct Afs {
    std::vector<AfsEntry> entries;
    std::uint32_t names_offset = 0, names_size = 0;
};

// Lee las tablas con `read` (posiciones desde el principio del AFS). Exige lo que cumple el del juego: entradas en orden, alineadas a
// sector, sin huecos, y la tabla de nombres detrás de la última. Con eso se puede rearmar con archivos de otro tamaño.
Afs read_afs(const ReadAt &read, std::uint64_t bytes);

// La ruta de cada entrada, sacada de la lista de rutas del ejecutable: están en el mismo orden, y las que sobran se saltan. Error si alguna
// entrada queda sin ruta, si dos comparten la misma o si una no sirve como ruta de archivo.
std::vector<std::string> afs_paths(const Afs &afs, const std::vector<std::uint8_t> &program);

// Ruta relativa segura para crear en cualquier sistema: sin "..", absolutas, ":", espacios, nombres reservados de Windows ni puntos finales.
bool safe_relative(const std::string &path);

}
