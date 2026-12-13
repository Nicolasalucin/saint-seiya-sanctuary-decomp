// SHA-1 (FIPS 180-4) y MD5 (RFC 1321), por partes: solo para comparar el ejecutable del disco con los valores que publican los catálogos de
// discos (redump), no como protección.
#pragma once

#include <array>
#include <bit>
#include <cstdint>
#include <cstring>
#include <string>

namespace assets {

// Lo común de los tres: bloques de 64 bytes y el largo al final en 64 bits (grande o chico según el algoritmo).
template <class Self, bool kBigEndian> class Digest64 {
public:
    void add(const void *data, std::size_t size) {
        auto *p = static_cast<const std::uint8_t *>(data);
        total_ += size;
        if (held_) {
            const std::size_t n = std::min(size, sizeof block_ - held_);
            std::memcpy(block_ + held_, p, n);
            held_ += n, p += n, size -= n;
            if (held_ < sizeof block_) return;
            static_cast<Self *>(this)->round(block_);
            held_ = 0;
        }
        for (; size >= sizeof block_; p += sizeof block_, size -= sizeof block_) static_cast<Self *>(this)->round(p);
        if (size) std::memcpy(block_, p, size);
        held_ = size;
    }

protected:
    void finish() {
        const std::uint64_t bits = total_ * 8;
        const std::uint8_t one = 0x80, zero = 0;
        add(&one, 1);
        while (held_ != 56) add(&zero, 1);
        std::uint8_t length[8];
        for (int i = 0; i < 8; ++i) length[i] = static_cast<std::uint8_t>(bits >> (kBigEndian ? 56 - 8 * i : 8 * i));
        add(length, 8);
    }
    static void put(std::string &out, std::uint32_t h) {
        for (int i = 0; i < 4; ++i) {
            const unsigned byte = h >> (kBigEndian ? 24 - 8 * i : 8 * i) & 0xff;
            out += "0123456789abcdef"[byte >> 4], out += "0123456789abcdef"[byte & 15];
        }
    }

private:
    std::uint8_t block_[64] = {};
    std::size_t held_ = 0;
    std::uint64_t total_ = 0;
};

class Sha1 : public Digest64<Sha1, true> {
public:
    std::string hex() {
        finish();
        std::string out;
        for (const std::uint32_t h : state_) put(out, h);
        return out;
    }
    void round(const std::uint8_t *p) {
        std::uint32_t w[80];
        for (int i = 0; i < 16; ++i) w[i] = static_cast<std::uint32_t>(p[4 * i]) << 24 | p[4 * i + 1] << 16 | p[4 * i + 2] << 8 | p[4 * i + 3];
        for (int i = 16; i < 80; ++i) w[i] = std::rotl(w[i - 3] ^ w[i - 8] ^ w[i - 14] ^ w[i - 16], 1);
        auto [a, b, c, d, e] = state_;
        for (int i = 0; i < 80; ++i) {
            const std::uint32_t f = i < 20 ? (b & c) | (~b & d) : i < 40 ? b ^ c ^ d : i < 60 ? (b & c) | (b & d) | (c & d) : b ^ c ^ d;
            const std::uint32_t k = i < 20 ? 0x5a827999 : i < 40 ? 0x6ed9eba1 : i < 60 ? 0x8f1bbcdc : 0xca62c1d6;
            const std::uint32_t t = std::rotl(a, 5) + f + e + k + w[i];
            e = d, d = c, c = std::rotl(b, 30), b = a, a = t;
        }
        state_[0] += a, state_[1] += b, state_[2] += c, state_[3] += d, state_[4] += e;
    }

private:
    std::array<std::uint32_t, 5> state_{0x67452301, 0xefcdab89, 0x98badcfe, 0x10325476, 0xc3d2e1f0};
};

class Md5 : public Digest64<Md5, false> {
public:
    std::string hex() {
        finish();
        std::string out;
        for (const std::uint32_t h : state_) put(out, h);
        return out;
    }
    void round(const std::uint8_t *p) {
        static constexpr std::uint8_t s[64] = {7, 12, 17, 22, 7, 12, 17, 22, 7, 12, 17, 22, 7, 12, 17, 22, 5, 9,  14, 20, 5, 9,  14, 20, 5, 9,  14, 20, 5, 9,  14, 20,
                                               4, 11, 16, 23, 4, 11, 16, 23, 4, 11, 16, 23, 4, 11, 16, 23, 6, 10, 15, 21, 6, 10, 15, 21, 6, 10, 15, 21, 6, 10, 15, 21};
        static constexpr std::array<std::uint32_t, 64> k{
            0xd76aa478, 0xe8c7b756, 0x242070db, 0xc1bdceee, 0xf57c0faf, 0x4787c62a, 0xa8304613, 0xfd469501, 0x698098d8, 0x8b44f7af, 0xffff5bb1, 0x895cd7be, 0x6b901122,
            0xfd987193, 0xa679438e, 0x49b40821, 0xf61e2562, 0xc040b340, 0x265e5a51, 0xe9b6c7aa, 0xd62f105d, 0x02441453, 0xd8a1e681, 0xe7d3fbc8, 0x21e1cde6, 0xc33707d6,
            0xf4d50d87, 0x455a14ed, 0xa9e3e905, 0xfcefa3f8, 0x676f02d9, 0x8d2a4c8a, 0xfffa3942, 0x8771f681, 0x6d9d6122, 0xfde5380c, 0xa4beea44, 0x4bdecfa9, 0xf6bb4b60,
            0xbebfbc70, 0x289b7ec6, 0xeaa127fa, 0xd4ef3085, 0x04881d05, 0xd9d4d039, 0xe6db99e5, 0x1fa27cf8, 0xc4ac5665, 0xf4292244, 0x432aff97, 0xab9423a7, 0xfc93a039,
            0x655b59c3, 0x8f0ccc92, 0xffeff47d, 0x85845dd1, 0x6fa87e4f, 0xfe2ce6e0, 0xa3014314, 0x4e0811a1, 0xf7537e82, 0xbd3af235, 0x2ad7d2bb, 0xeb86d391};
        std::uint32_t m[16];
        for (int i = 0; i < 16; ++i) m[i] = p[4 * i] | p[4 * i + 1] << 8 | p[4 * i + 2] << 16 | static_cast<std::uint32_t>(p[4 * i + 3]) << 24;
        auto [a, b, c, d] = state_;
        for (int i = 0; i < 64; ++i) {
            std::uint32_t f;
            int g;
            if (i < 16) f = (b & c) | (~b & d), g = i;
            else if (i < 32) f = (d & b) | (~d & c), g = (5 * i + 1) % 16;
            else if (i < 48) f = b ^ c ^ d, g = (3 * i + 5) % 16;
            else f = c ^ (b | ~d), g = 7 * i % 16;
            f += a + k[i] + m[g];
            a = d, d = c, c = b, b += std::rotl(f, s[i]);
        }
        state_[0] += a, state_[1] += b, state_[2] += c, state_[3] += d;
    }

private:
    std::array<std::uint32_t, 4> state_{0x67452301, 0xefcdab89, 0x98badcfe, 0x10325476};
};

}
