// FLAC (RFC 9639) a PCM de 16 bits, para los reemplazos de sonido. El runtime lo toma por ps2::custom_audio::add_decoder.
#pragma once

#include "mods/adx.hpp"

#include <string>

namespace mods {

// De 8 a 24 bits y hasta 8 canales; con mas de 16 bits se redondea. false, con el motivo en why, si no es un FLAC o esta danado.
// most: duracion maxima, en segundos.
bool flac_decode(const std::vector<std::uint8_t> &file, Sound &out, std::string &why, std::uint32_t most = 20 * 60);

}  // namespace mods
