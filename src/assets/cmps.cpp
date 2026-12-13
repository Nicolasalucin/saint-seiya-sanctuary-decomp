#include "assets/cmps.hpp"

#include "assets/iso9660.hpp"

#include <array>
#include <cstring>

namespace assets {

std::vector<std::uint8_t> unpack(const std::vector<std::uint8_t> &file) {
    if (file.size() < 16 || std::memcmp(file.data(), "CMPS", 4) != 0) return file;
    const std::size_t size = le32(&file[8]);
    if (size > 64u << 20) throw Error("archivo comprimido con un largo imposible");
    std::vector<std::uint8_t> out;
    out.reserve(size);
    std::array<std::uint8_t, 4096> ring{};
    std::size_t at = 16, r = 0xFEE;
    const auto next = [&] {
        if (at >= file.size()) throw Error("archivo comprimido cortado");
        return file[at++];
    };
    const auto put = [&](std::uint8_t v) { out.push_back(v), ring[r] = v, r = (r + 1) & 4095; };
    while (out.size() < size) {
        const unsigned flags = next();
        for (int bit = 0; bit < 8 && out.size() < size; ++bit) {
            if (flags >> bit & 1) {
                put(next());
                continue;
            }
            const unsigned low = next(), high = next();
            const std::size_t from = low | (high << 4 & 0xF00), count = (high & 15) + 3;
            for (std::size_t k = 0; k < count && out.size() < size; ++k) put(ring[(from + k) & 4095]);
        }
    }
    return out;
}

}  // namespace assets
