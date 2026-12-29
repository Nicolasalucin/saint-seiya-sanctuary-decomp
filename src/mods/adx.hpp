// Los sonidos ADX del juego, pasados a WAV.
#pragma once

#include <cstdint>
#include <vector>

namespace mods {

struct Sound {
    std::uint32_t channels = 0, rate = 0;
    bool loop = false;
    std::uint32_t loop_start = 0, loop_end = 0;  // en muestras
    std::vector<std::int16_t> samples;           // intercaladas por canal
};

// Solo el encabezado (64 bytes alcanzan); samples queda vacio. false si no es un ADX de los del juego.
bool adx_head(const std::vector<std::uint8_t> &file, Sound &out, std::uint32_t &count);
bool adx_decode(const std::vector<std::uint8_t> &file, Sound &out);
std::vector<std::uint8_t> wav(const Sound &sound);  // PCM de 16 bits; no guarda los puntos de repeticion

// Donde se repite un reemplazo de `frames` muestras de un sonido que se repite: entra en el mismo punto que el original. Si dura como el original o
// menos, vuelve donde volvia el original (o al final, si no llega); si dura mas, al final. start 0: no alcanza a la entrada, se repite entero.
struct LoopPoints {
    std::uint32_t start = 0, end = 0;
};
LoopPoints loop_points(const Sound &original, std::uint32_t count, std::uint32_t frames);
// Un ADX sin repeticion pasa a repetirse entre esos puntos, con el encabezado que usa el disco: el bloque al que se vuelve empieza en un sector y
// la marca de fin completa el ultimo (F-0165). Vacio si no es un ADX o los puntos no entran en el.
std::vector<std::uint8_t> with_loop(const std::vector<std::uint8_t> &adx, LoopPoints points);

}  // namespace mods
