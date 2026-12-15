// --benchmark-frames: qué microprogramas de VU1 se arrancaron, el SHA-256 de todo lo enviado por XGKICK, el de la imagen en los
// cuadros 30, 60 y 90 y lo que tardó cada cuadro y el VU1 dentro de él, en un informe JSON.
#pragma once

#include <cstddef>
#include <cstdint>
#include <filesystem>

namespace app::vu1_bench {

void start(const std::filesystem::path &report);
void vu1_start(std::uint64_t key);                              // hilo del VU1
void xgkick(const std::uint8_t *bytes, std::size_t size);  // hilo del VU1
void vu1_end(std::uint64_t key, std::uint64_t ns);              // hilo del VU1
void vblank();                                                                                                     // hilo del juego
void picture(std::uint32_t frame, const std::uint32_t *rgba, std::uint32_t width, std::uint32_t height);  // hilo que dibuja
bool finish();  // escribe el informe; sin start() no hace nada

}
