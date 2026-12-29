#include "mods/flac.hpp"

#include <algorithm>
#include <array>
#include <bit>
#include <cstring>
#include <stdexcept>

namespace mods {
namespace {

struct Bad : std::runtime_error {
    using std::runtime_error::runtime_error;
};

struct Bits {
    const std::uint8_t *p;
    std::size_t total, pos = 0;  // en bits
    std::uint32_t read(unsigned n) {  // hasta 32
        if (!n) return 0;
        if (n > total - pos) throw Bad("el FLAC esta cortado");
        const std::size_t byte = pos >> 3, off = pos & 7, need = (off + n + 7) >> 3;
        std::uint64_t v = 0;
        for (std::size_t i = 0; i < need; ++i) v = v << 8 | p[byte + i];
        pos += n;
        return static_cast<std::uint32_t>(v >> (need * 8 - off - n) & ((std::uint64_t(1) << n) - 1));
    }
    std::int64_t read_signed(unsigned n) {
        const std::uint32_t v = read(n);
        return n && v >> (n - 1) ? static_cast<std::int64_t>(v) - (std::int64_t(1) << n) : v;
    }
    std::uint32_t unary() {
        for (std::uint32_t q = 0;;) {
            if (pos >= total) throw Bad("el FLAC esta cortado");
            const unsigned off = pos & 7;
            const auto b = static_cast<std::uint8_t>(p[pos >> 3] << off);
            const unsigned zeros = std::min<unsigned>(static_cast<unsigned>(std::countl_zero(b)), 8 - off);
            q += zeros, pos += zeros;
            if (b) return ++pos, q;
        }
    }
    void align() { pos = (pos + 7) & ~std::size_t(7); }
};

// Cada muestra entra en 32 bits; una cuenta que se pasa solo puede salir de un archivo danado.
std::int32_t fit(std::int64_t v) {
    if (v < INT32_MIN || v > INT32_MAX) throw Bad("el FLAC esta danado");
    return static_cast<std::int32_t>(v);
}

void residual(Bits &r, std::vector<std::int32_t> &s, std::size_t order) {  // deja el resto en s[order..]
    const std::uint32_t method = r.read(2);
    if (method > 1) throw Bad("el FLAC esta danado");
    const unsigned width = method ? 5 : 4, parts = r.read(4);
    const std::size_t size = s.size() >> parts;
    if (size < order || size << parts != s.size()) throw Bad("el FLAC esta danado");
    std::size_t at = order;
    for (std::size_t p = 0; p < std::size_t(1) << parts; ++p) {
        const std::size_t end = size * (p + 1);
        const std::uint32_t k = r.read(width);
        if (k == (1u << width) - 1) {
            const unsigned raw = r.read(5);
            for (; at < end; ++at) s[at] = static_cast<std::int32_t>(r.read_signed(raw));
        } else {
            for (; at < end; ++at) {
                const std::uint64_t v = static_cast<std::uint64_t>(r.unary()) << k | r.read(k);
                s[at] = fit(v & 1 ? -static_cast<std::int64_t>(v >> 1) - 1 : static_cast<std::int64_t>(v >> 1));
            }
        }
    }
}

void subframe(Bits &r, std::vector<std::int32_t> &s, unsigned bits) {
    if (r.read(1)) throw Bad("el FLAC esta danado");
    const std::uint32_t kind = r.read(6);
    const unsigned wasted = r.read(1) ? r.unary() + 1 : 0;
    if (wasted >= bits) throw Bad("el FLAC esta danado");
    bits -= wasted;
    const auto warm = [&](std::size_t order) {
        if (order > s.size()) throw Bad("el FLAC esta danado");
        for (std::size_t i = 0; i < order; ++i) s[i] = static_cast<std::int32_t>(r.read_signed(bits));
    };
    if (kind == 0) {
        std::ranges::fill(s, static_cast<std::int32_t>(r.read_signed(bits)));
    } else if (kind == 1) {
        warm(s.size());
    } else if (kind >= 8 && kind <= 12) {
        static constexpr int kFixed[5][4] = {{}, {1}, {2, -1}, {3, -3, 1}, {4, -6, 4, -1}};
        const std::size_t order = kind - 8;
        warm(order), residual(r, s, order);
        for (std::size_t i = order; i < s.size(); ++i) {
            std::int64_t v = s[i];
            for (std::size_t j = 0; j < order; ++j) v += std::int64_t(kFixed[order][j]) * s[i - 1 - j];
            s[i] = fit(v);
        }
    } else if (kind >= 32) {
        const std::size_t order = kind - 31;
        warm(order);
        const unsigned precision = r.read(4) + 1;
        const std::int64_t shift = r.read_signed(5);
        if (precision == 16 || shift < 0) throw Bad("el FLAC esta danado");
        std::array<std::int64_t, 32> coef;
        for (std::size_t j = 0; j < order; ++j) coef[j] = r.read_signed(precision);
        residual(r, s, order);
        for (std::size_t i = order; i < s.size(); ++i) {
            std::int64_t sum = 0;
            for (std::size_t j = 0; j < order; ++j) sum += coef[j] * s[i - 1 - j];
            s[i] = fit((sum >> shift) + s[i]);
        }
    } else {
        throw Bad("el FLAC esta danado");
    }
    if (wasted)
        for (std::int32_t &v : s) v = fit(static_cast<std::int64_t>(v) * (std::int64_t(1) << wasted));
}

// CRC sin reflejar, de `width` bits (8 para la cabecera de cada cuadro, 16 para el cuadro entero)
std::uint32_t crc(const std::uint8_t *p, std::size_t n, unsigned width, std::uint32_t poly) {
    std::uint32_t c = 0;
    const std::uint32_t top = 1u << (width - 1), mask = (top << 1) - 1;
    for (std::size_t i = 0; i < n; ++i) {
        c ^= static_cast<std::uint32_t>(p[i]) << (width - 8);
        for (int k = 0; k < 8; ++k) c = (c & top ? c << 1 ^ poly : c << 1) & mask;
    }
    return c;
}

void decode(const std::vector<std::uint8_t> &file, Sound &out, std::uint32_t most) {
    if (file.size() < 42 || std::memcmp(file.data(), "fLaC", 4) != 0) throw Bad("no es un FLAC");
    Bits r{file.data(), file.size() * 8, 32};
    unsigned stream_bits = 0;
    std::uint64_t frames = 0;
    for (bool last = false, first = true; !last; first = false) {
        last = r.read(1);
        const std::uint32_t type = r.read(7);
        const std::size_t end = r.pos + 24 + std::size_t(r.read(24)) * 8;
        if (end > r.total || first != (type == 0)) throw Bad("el FLAC esta danado");
        if (first) {
            r.read(32), r.read(32), r.read(16);  // tamanos de bloque y de cuadro
            out.rate = r.read(20), out.channels = r.read(3) + 1, stream_bits = r.read(5) + 1;
            frames = std::uint64_t(r.read(4)) << 32;
            frames |= r.read(32);
        }
        r.pos = end;
    }
    // MOD-HOOK: frecuencias (Hz) y bits por muestra que se aceptan en un reemplazo FLAC
    if (out.rate < 1000 || out.rate > 384000 || stream_bits < 8 || stream_bits > 24) throw Bad("forma de FLAC no soportada");
    // `most` esta en segundos; `longest`, en muestras por canal
    const std::uint64_t longest = std::uint64_t(out.rate) * most;
    if (frames > longest) throw Bad("dura demasiado");
    static constexpr std::array<unsigned, 8> kBits{0, 8, 12, 0, 16, 20, 24, 0};
    std::vector<std::vector<std::int32_t>> ch(out.channels);
    std::uint64_t done = 0;
    while (frames ? done < frames : r.total - r.pos >= 64) {
        const std::size_t start = r.pos >> 3;
        if (r.read(15) != 0x7FFC) throw Bad("el FLAC esta danado");
        r.read(1);
        const std::uint32_t size = r.read(4), rate = r.read(4), layout = r.read(4), depth = r.read(3);
        r.read(1);
        for (std::uint32_t lead = r.read(8), n = static_cast<std::uint32_t>(std::countl_one(static_cast<std::uint8_t>(lead))); n > 1; --n) r.read(8);
        std::size_t block = size == 1 ? 192 : size >= 2 && size <= 5 ? 576u << (size - 2) : size >= 8 ? 256u << (size - 8) : 0;
        if (size == 6) block = r.read(8) + 1;
        if (size == 7) block = r.read(16) + 1;
        if (rate == 12) r.read(8);
        if (rate == 13 || rate == 14) r.read(16);
        const std::size_t head = r.pos / 8 - start;
        if (r.read(8) != crc(file.data() + start, head, 8, 0x07)) throw Bad("el FLAC esta danado");
        const unsigned bits = depth ? kBits[depth] : stream_bits;
        if (!block || bits != stream_bits || layout > 10 || (layout < 8 ? layout + 1 : 2) != out.channels) throw Bad("el FLAC esta danado");
        for (std::size_t c = 0; c < ch.size(); ++c) {
            ch[c].resize(block);
            subframe(r, ch[c], bits + ((layout == 8 && c == 1) || (layout == 9 && c == 0) || (layout == 10 && c == 1)));
        }
        r.align();
        const std::size_t body = r.pos / 8 - start;
        if (r.read(16) != crc(file.data() + start, body, 16, 0x8005)) throw Bad("el FLAC esta danado");
        for (std::size_t i = 0; layout >= 8 && i < block; ++i) {
            std::int64_t a = ch[0][i], b = ch[1][i];
            if (layout == 8) b = a - b;
            else if (layout == 9) a = a + b;
            else {
                const std::int64_t mid = a * 2 + (b & 1);
                a = (mid + b) >> 1, b = (mid - b) >> 1;
            }
            ch[0][i] = fit(a), ch[1][i] = fit(b);
        }
        // la salida es siempre de 16 bits: con mas se redondea, con menos se escala
        const std::size_t take = frames ? static_cast<std::size_t>(std::min<std::uint64_t>(block, frames - done)) : block;
        for (std::size_t i = 0; i < take; ++i)
            for (const auto &c : ch) {
                const std::int64_t v = bits > 16 ? (std::int64_t(c[i]) + (1 << (bits - 17))) >> (bits - 16) : std::int64_t(c[i]) * (1 << (16 - bits));
                out.samples.push_back(static_cast<std::int16_t>(std::clamp<std::int64_t>(v, -32768, 32767)));
            }
        done += take;
        if (done > longest) throw Bad("dura demasiado");
    }
    if (!done) throw Bad("no tiene sonido");
}

}  // namespace

bool flac_decode(const std::vector<std::uint8_t> &file, Sound &out, std::string &why, std::uint32_t most) {
    out = {};
    try {
        decode(file, out, most);
        return true;
    } catch (const Bad &e) {
        why = e.what();
        out = {};
        return false;
    }
}

}  // namespace mods
