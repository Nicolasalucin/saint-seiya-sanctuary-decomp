// Los bancos de gritos del combate (SE/SE_BATTLEVOICE_NN.BIN): un FJF con `seds` (que muestra toca cada sonido y cuanto dura) y `swdm`
// (las muestras, en ADPCM del SPU). Formato en docs/SE_BATTLEVOICE_OVERRIDE.md.
#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace mods {

struct BankSample {
    std::string name;        // el que trae el disco, en cp932
    std::size_t frames = 0;  // 0: registro vacio
    std::uint32_t rate = 0;  // a la que suena, en Hz: sale del ajuste de tono de su registro (gritos: casi todas 18000)
};
// Vacio si el archivo no es un FJF con un swdm bien formado.
std::vector<BankSample> bank_samples(const std::vector<std::uint8_t> &bank);

struct BankChange {
    std::size_t index = 0;
    std::vector<std::int16_t> samples;  // mono, a la `rate` de esa muestra
    std::string why;                    // por que no entro; vacio si se uso
};
// El banco con esas muestras cambiadas, de hasta `limit` bytes: entran primero las que menos lo agrandan. Las notas mas cortas que su
// muestra nueva se alargan. Vacio si el archivo no es un banco o no entro ninguna. Sin cambios devuelve los mismos bytes.
std::vector<std::uint8_t> bank_replace(const std::vector<std::uint8_t> &bank, std::vector<BankChange> &changes, std::size_t limit);

// Cambia la frecuencia de un sonido mono con un filtro que corta lo que no cabe en la nueva: al bajar de 48000 a 18000 Hz, lo agudo no
// se vuelve ruido.
std::vector<std::int16_t> resample(const std::vector<std::int16_t> &in, std::uint32_t from, std::uint32_t to);

std::vector<std::uint8_t> spu_encode(const std::vector<std::int16_t> &samples);  // como las guarda el disco, con los bloques de inicio y de fin
std::vector<std::int16_t> spu_decode(const std::uint8_t *data, std::size_t size);  // size en bytes; bloques de 16 con 28 muestras

}  // namespace mods
