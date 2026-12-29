// Las imagenes (TIM2 y TIM3) de un archivo del juego, y su PNG.
#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace mods {

struct Image {
    enum Format : std::uint32_t { rgba8888 = 0x00, rgb888 = 0x01, rgba5551 = 0x02, index8 = 0x13, index4 = 0x14 };  // los numeros del GS
    std::uint32_t width = 0, height = 0;
    Format format = index8;
    Format color_format = rgba8888;       // de la paleta
    std::vector<std::uint8_t> pixels;     // por filas, como quedan en la memoria grafica (rgb888: 4 bytes con 0x80 al final)
    std::vector<std::uint32_t> colors;    // la paleta en orden, 16 o 256 colores; vacia si el archivo no trae una completa

    bool indexed() const { return format == index8 || format == index4; }
    // 8 bits por canal y el alfa de la PS2 (0x80 = opaco) llevado a 255. Sin paleta: los indices en gris.
    std::vector<std::uint8_t> rgba() const;
};

// Todas las del archivo ya descomprimido, en orden. Las que estan cortadas o tienen otro formato no salen.
std::vector<Image> images(const std::vector<std::uint8_t> &file);

// Un PNG RGBA de 8 bits. rgba: width * height * 4 bytes, por filas.
std::vector<std::uint8_t> png(const std::vector<std::uint8_t> &rgba, std::uint32_t width, std::uint32_t height);
bool png_size(const std::vector<std::uint8_t> &head, std::uint32_t &width, std::uint32_t &height);  // con los primeros 24 bytes

}  // namespace mods
