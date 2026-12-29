#include "mods/adx.hpp"

#include <algorithm>
#include <cmath>
#include <numbers>

namespace mods {
namespace {

using Bytes = std::vector<std::uint8_t>;
std::uint32_t be16(const std::uint8_t *p) { return static_cast<std::uint32_t>(p[0] << 8 | p[1]); }
std::uint32_t be32(const std::uint8_t *p) { return be16(p) << 16 | be16(p + 2); }

constexpr std::size_t kBlock = 18, kPerBlock = 32;  // bytes por bloque y por canal; muestras que trae

}  // namespace

bool adx_head(const Bytes &file, Sound &out, std::uint32_t &count) {
    if (file.size() < 0x20 || be16(&file[0]) != 0x8000 || file[4] != 3 || file[5] != kBlock || file[6] != 4) return false;
    out = {};
    out.channels = file[7], out.rate = be32(&file[8]), count = be32(&file[0x0C]);
    // MOD-HOOK: formas de ADX que se aceptan (canales y Hz)
    if (out.channels < 1 || out.channels > 2 || out.rate < 1000 || out.rate > 96000) return false;
    const std::size_t data = be16(&file[2]) + 4;
    if (file[0x12] == 4 && data >= 0x38 && file.size() >= 0x38 && be32(&file[0x24]) == 1) {
        out.loop = true;
        out.loop_start = be32(&file[0x28]), out.loop_end = be32(&file[0x30]);
    }
    return true;
}

bool adx_decode(const Bytes &file, Sound &out) {
    std::uint32_t count = 0;
    if (!adx_head(file, out, count)) return false;
    // coeficientes de prediccion (1/4096) a partir de la frecuencia de corte del encabezado (0x10, en Hz)
    const double z = std::cos(2 * std::numbers::pi * be16(&file[0x10]) / out.rate), a = std::numbers::sqrt2 - z, b = std::numbers::sqrt2 - 1;
    const double c = (a - std::sqrt((a + b) * (a - b))) / b;
    const int c1 = static_cast<int>(std::floor(c * 8192)), c2 = static_cast<int>(std::floor(c * c * -4096));
    const std::size_t data = be16(&file[2]) + 4, step = kBlock * out.channels;
    const std::size_t frames = data < file.size() ? std::min<std::size_t>((file.size() - data) / step, (std::size_t{count} + kPerBlock - 1) / kPerBlock) : 0;
    out.samples.assign(frames * kPerBlock * out.channels, 0);
    for (std::size_t ch = 0; ch < out.channels; ++ch) {
        int h1 = 0, h2 = 0;
        for (std::size_t f = 0; f < frames; ++f) {
            const std::uint8_t *p = &file[data + f * step + ch * kBlock];
            const int scale = static_cast<int>(be16(p) & 0x1FFF) + 1;
            for (std::size_t k = 0; k < kPerBlock; ++k) {
                int v = k & 1 ? p[2 + k / 2] & 15 : p[2 + k / 2] >> 4;
                if (v > 7) v -= 16;
                const int made = std::clamp(v * scale + ((c1 * h1 + c2 * h2) >> 12), -32768, 32767);
                out.samples[(f * kPerBlock + k) * out.channels + ch] = static_cast<std::int16_t>(made);
                h2 = h1, h1 = made;
            }
        }
    }
    out.samples.resize(std::min<std::size_t>(out.samples.size(), std::size_t{count} * out.channels));
    return true;
}

LoopPoints loop_points(const Sound &original, std::uint32_t count, std::uint32_t frames) {
    constexpr auto kStep = static_cast<std::uint32_t>(kPerBlock);
    LoopPoints p{original.loop_start / kStep * kStep, frames};
    // MOD-HOOK: tramo minimo que tiene que quedar para repetir desde el punto original (rate muestras = 1 s)
    if (std::uint64_t{p.start} + original.rate > frames) return {0, frames};  // menos de un segundo para repetir
    if (frames <= std::uint64_t{count} + original.rate) p.end = std::min(frames, original.loop_end);
    return p;
}

Bytes with_loop(const Bytes &adx, LoopPoints points) {
    constexpr std::size_t kSector = 2048, kLeastHead = 0x3E;  // los campos de la repeticion y "(c)CRI"
    Sound head;
    std::uint32_t count = 0;
    if (!adx_head(adx, head, count) || points.end <= points.start || points.end > count || points.start % kPerBlock) return {};
    const std::size_t from = be16(&adx[2]) + 4u, step = kBlock * head.channels, body = (std::size_t{count} + kPerBlock - 1) / kPerBlock * step;
    if (from + body > adx.size()) return {};
    const std::size_t entry = points.start / kPerBlock * step, finish = (std::size_t{points.end} + kPerBlock - 1) / kPerBlock * step;
    std::size_t data = kSector - entry % kSector;
    if (data < kLeastHead) data += kSector;
    const std::size_t total = (data + body + kBlock + kSector - 1) / kSector * kSector;
    Bytes out(total, 0);
    const auto put = [&](std::size_t at, std::size_t v, int n) {
        for (int k = 0; k < n; ++k) out[at + static_cast<std::size_t>(k)] = static_cast<std::uint8_t>(v >> (8 * (n - 1 - k)));
    };
    std::copy_n(adx.begin(), 0x12, out.begin());
    put(2, data - 4, 2);
    out[0x12] = 4;
    put(0x22, 1, 2), put(0x24, 1, 4), put(0x28, points.start, 4), put(0x2C, data + entry, 4), put(0x30, points.end, 4), put(0x34, data + finish, 4);
    std::copy_n("(c)CRI", 6, out.begin() + static_cast<std::ptrdiff_t>(data - 6));
    std::copy_n(adx.begin() + static_cast<std::ptrdiff_t>(from), body, out.begin() + static_cast<std::ptrdiff_t>(data));
    put(data + body, 0x8001, 2), put(data + body + 2, total - data - body - 4, 2);
    return out;
}

std::vector<std::uint8_t> wav(const Sound &s) {
    Bytes out;
    out.reserve(44 + s.samples.size() * 2);
    const auto text = [&](const char *t) { out.insert(out.end(), t, t + 4); };
    const auto put = [&](std::uint32_t v, int n) {
        for (int k = 0; k < n; ++k) out.push_back(static_cast<std::uint8_t>(v >> (k * 8)));
    };
    const auto size = static_cast<std::uint32_t>(s.samples.size() * 2);
    text("RIFF"), put(36 + size, 4), text("WAVE"), text("fmt "), put(16, 4), put(1, 2), put(s.channels, 2), put(s.rate, 4);
    put(s.rate * s.channels * 2, 4), put(s.channels * 2, 2), put(16, 2), text("data"), put(size, 4);
    for (std::int16_t v : s.samples) put(static_cast<std::uint16_t>(v), 2);
    return out;
}

}  // namespace mods
