// Los archivos comprimidos del juego (CMPS: LZSS con ventana de 4096). Formato en docs/formats/FORMATOS.md.
#pragma once

#include <cstdint>
#include <vector>

namespace assets {

// Lo que sale de un archivo CMPS; uno que no lo es vuelve igual. Lanza std::runtime_error si esta cortado.
std::vector<std::uint8_t> unpack(const std::vector<std::uint8_t> &file);

}  // namespace assets
