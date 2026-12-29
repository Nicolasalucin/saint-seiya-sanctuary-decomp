#include "mods/image.hpp"

#include "assets/iso9660.hpp"

#include <algorithm>
#include <array>
#include <cstring>

namespace mods {
namespace {

using Bytes = std::vector<std::uint8_t>;
using assets::le32;
// MOD-HOOK: lado maximo, en pixeles, de una imagen del juego que se reconoce
constexpr std::uint32_t kMostSide = 1024;

std::uint32_t le16(const std::uint8_t *p) { return static_cast<std::uint32_t>(p[0] | p[1] << 8); }

// Los bytes que ocupa; 0 si no es una imagen que se entienda.
std::size_t read_image(const Bytes &file, std::size_t at, Image &out) {
    const std::uint8_t *h = &file[at];
    const std::size_t colors = le32(h + 20), pixels = le32(h + 24), header = le16(h + 28), room = file.size() - at;
    const std::uint32_t color_type = h[34], type = h[35];
    out.width = le16(h + 36), out.height = le16(h + 38);
    if (header < 48 || header > 4096 || !out.width || !out.height || out.width > kMostSide || out.height > kMostSide) return 0;
    const std::size_t area = std::size_t{out.width} * out.height;
    std::size_t need = 0;
    // MOD-HOOK: formatos de pixel de TIM2/TIM3 que se entienden
    switch (type) {
    case 1: out.format = Image::rgba5551, need = area * 2; break;
    case 2: out.format = Image::rgb888, need = area * 3; break;
    case 3: out.format = Image::rgba8888, need = area * 4; break;
    case 4: out.format = Image::index4, need = (area + 1) / 2; break;
    case 5: out.format = Image::index8, need = area; break;
    default: return 0;
    }
    if (pixels < need || pixels > room || colors > room || 16 + header + pixels + colors > room) return 0;
    const std::uint8_t *from = h + 16 + header;
    if (type == 2) {
        out.pixels.resize(area * 4);
        for (std::size_t i = 0; i < area; ++i) {
            std::copy_n(from + i * 3, 3, &out.pixels[i * 4]);
            out.pixels[i * 4 + 3] = 0x80;
        }
    } else {
        out.pixels.assign(from, from + need);
    }
    if (out.indexed()) {
        const std::size_t count = type == 4 ? 16 : 256, wide = (color_type & 0x3F) == 3 ? 4 : (color_type & 0x3F) == 1 ? 2 : 0;
        out.color_format = wide == 2 ? Image::rgba5551 : Image::rgba8888;
        if (wide && colors >= count * wide) {
            const std::uint8_t *c = from + pixels;
            out.colors.resize(count);
            for (std::size_t i = 0; i < count; ++i) {
                // las de 256 vienen con los grupos de 8 segundo y tercero cambiados en cada 32, salvo las marcadas con 0x80
                const std::size_t group = i >> 3 & 3, k = count < 256 || color_type & 0x80 ? i : group == 1 ? i + 8 : group == 2 ? i - 8 : i;
                out.colors[i] = wide == 4 ? le32(c + k * 4) : le16(c + k * 2);
            }
        }
    }
    return 16 + header + pixels + colors;
}

void put_color(std::uint32_t c, Image::Format format, std::uint8_t *to) {
    if (format == Image::rgba5551) {
        for (int k = 0; k < 3; ++k) {
            const std::uint32_t v = c >> (k * 5) & 31;
            to[k] = static_cast<std::uint8_t>(v << 3 | v >> 2);
        }
        to[3] = c & 0x8000 ? 255 : 0;
        return;
    }
    for (int k = 0; k < 3; ++k) to[k] = static_cast<std::uint8_t>(c >> (k * 8));
    const std::uint32_t a = c >> 24;
    to[3] = static_cast<std::uint8_t>(a >= 128 ? 255 : a * 2);
}

const std::array<std::uint32_t, 256> &crc_table() {
    static const auto table = [] {
        std::array<std::uint32_t, 256> t{};
        for (std::uint32_t n = 0; n < 256; ++n) {
            std::uint32_t c = n;
            for (int k = 0; k < 8; ++k) c = c & 1 ? 0xEDB88320u ^ c >> 1 : c >> 1;
            t[n] = c;
        }
        return t;
    }();
    return table;
}

void be32(Bytes &out, std::uint32_t v) {
    for (int k = 24; k >= 0; k -= 8) out.push_back(static_cast<std::uint8_t>(v >> k));
}

void chunk(Bytes &out, const char *name, const Bytes &data) {
    be32(out, static_cast<std::uint32_t>(data.size()));
    const std::size_t from = out.size();
    out.insert(out.end(), name, name + 4);
    out.insert(out.end(), data.begin(), data.end());
    std::uint32_t c = ~0u;
    for (std::size_t i = from; i < out.size(); ++i) c = crc_table()[(c ^ out[i]) & 255] ^ c >> 8;
    be32(out, ~c);
}

// zlib con los codigos fijos de deflate: alcanza para dibujos, y no hace falta otra biblioteca.
Bytes zlib(const Bytes &in) {
    Bytes out{0x78, 0x01};
    std::uint64_t bits = 0;
    int held = 0;
    const auto put = [&](std::uint32_t v, int n) {
        bits |= std::uint64_t{v} << held, held += n;
        while (held >= 8) out.push_back(static_cast<std::uint8_t>(bits)), bits >>= 8, held -= 8;
    };
    const auto code = [&](std::uint32_t v, int n) {  // los codigos van con el bit mas alto primero
        std::uint32_t r = 0;
        for (int k = 0; k < n; ++k) r = r << 1 | (v >> k & 1);
        put(r, n);
    };
    const auto symbol = [&](std::uint32_t s) {
        if (s < 144) code(0x30 + s, 8);
        else if (s < 256) code(0x190 + s - 144, 9);
        else if (s < 280) code(s - 256, 7);
        else code(0xC0 + s - 280, 8);
    };
    static constexpr int kLength[] = {3, 4, 5, 6, 7, 8, 9, 10, 11, 13, 15, 17, 19, 23, 27, 31, 35, 43, 51, 59, 67, 83, 99, 115, 131, 163, 195, 227, 258};
    static constexpr int kLengthBits[] = {0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 2, 2, 2, 2, 3, 3, 3, 3, 4, 4, 4, 4, 5, 5, 5, 5, 0};
    static constexpr int kFar[] = {1, 2, 3, 4, 5, 7, 9, 13, 17, 25, 33, 49, 65, 97, 129, 193, 257, 385, 513, 769, 1025, 1537, 2049, 3073, 4097, 6145, 8193, 12289, 16385, 24577};
    static constexpr int kFarBits[] = {0, 0, 0, 0, 1, 1, 2, 2, 3, 3, 4, 4, 5, 5, 6, 6, 7, 7, 8, 8, 9, 9, 10, 10, 11, 11, 12, 12, 13, 13};
    put(1, 1), put(1, 2);  // un solo bloque: el ultimo, con codigos fijos
    std::vector<std::size_t> last(1 << 15, ~std::size_t{0});  // por hash de 4 bytes, donde se vieron la ultima vez
    for (std::size_t i = 0; i < in.size();) {
        std::size_t length = 0, far = 0;
        if (i + 4 <= in.size()) {
            const std::uint32_t h = le32(&in[i]) * 2654435761u >> 17;
            const std::size_t from = last[h];
            last[h] = i;
            if (from != ~std::size_t{0} && i - from <= 32768) {
                far = i - from;
                while (length < 258 && i + length < in.size() && in[from + length] == in[i + length]) ++length;
            }
        }
        if (length < 4) {
            symbol(in[i++]);
            continue;
        }
        int l = 28, d = 29;
        while (kLength[l] > static_cast<int>(length)) --l;
        while (kFar[d] > static_cast<int>(far)) --d;
        symbol(257 + static_cast<std::uint32_t>(l)), put(static_cast<std::uint32_t>(length) - kLength[l], kLengthBits[l]);
        code(static_cast<std::uint32_t>(d), 5), put(static_cast<std::uint32_t>(far) - kFar[d], kFarBits[d]);
        i += length;
    }
    symbol(256);
    if (held) put(0, 8 - held);
    std::uint32_t a = 1, b = 0;  // Adler-32, el control que pide zlib
    for (std::uint8_t v : in) a = (a + v) % 65521, b = (b + a) % 65521;
    be32(out, b << 16 | a);
    return out;
}

constexpr std::uint8_t kPng[8] = {0x89, 'P', 'N', 'G', '\r', '\n', 0x1A, '\n'};

}  // namespace

std::vector<std::uint8_t> Image::rgba() const {
    const std::size_t area = std::size_t{width} * height;
    Bytes out(area * 4);
    for (std::size_t i = 0; i < area; ++i) {
        std::uint8_t *to = &out[i * 4];
        if (indexed()) {
            const std::uint32_t v = format == index8 ? pixels[i] : pixels[i / 2] >> (i & 1 ? 4 : 0) & 15;
            if (!colors.empty()) put_color(colors[v], color_format, to);
            else to[0] = to[1] = to[2] = static_cast<std::uint8_t>(format == index8 ? v : v * 17), to[3] = 255;
        } else {
            put_color(format == rgba5551 ? le16(&pixels[i * 2]) : le32(&pixels[i * 4]), format, to);
        }
    }
    return out;
}

std::vector<Image> images(const Bytes &file) {
    std::vector<Image> out;
    for (std::size_t at = 0; at + 64 <= file.size();) {
        const void *found = std::memchr(&file[at], 'T', file.size() - at - 63);
        if (!found) break;
        at = static_cast<std::size_t>(static_cast<const std::uint8_t *>(found) - file.data());
        Image image;
        const bool mark = file[at + 1] == 'I' && file[at + 2] == 'M' && (file[at + 3] == '2' || file[at + 3] == '3');
        const std::size_t size = mark ? read_image(file, at, image) : 0;
        if (size) out.push_back(std::move(image));
        at += size ? size : 1;
    }
    return out;
}

Bytes png(const Bytes &rgba, std::uint32_t width, std::uint32_t height) {
    Bytes out(kPng, kPng + 8), head, rows;
    be32(head, width), be32(head, height);
    head.insert(head.end(), {8, 6, 0, 0, 0});
    chunk(out, "IHDR", head);
    const std::size_t row = std::size_t{width} * 4;
    rows.reserve((row + 1) * height);
    for (std::uint32_t y = 0; y < height; ++y) {
        rows.push_back(0);  // filtro PNG de la fila: ninguno
        rows.insert(rows.end(), rgba.begin() + static_cast<std::ptrdiff_t>(y * row), rgba.begin() + static_cast<std::ptrdiff_t>((y + 1) * row));
    }
    chunk(out, "IDAT", zlib(rows));
    chunk(out, "IEND", {});
    return out;
}

bool png_size(const Bytes &head, std::uint32_t &width, std::uint32_t &height) {
    if (head.size() < 24 || std::memcmp(head.data(), kPng, 8) != 0 || std::memcmp(&head[12], "IHDR", 4) != 0) return false;
    const auto be = [&](std::size_t at) { return std::uint32_t{head[at]} << 24 | head[at + 1] << 16 | head[at + 2] << 8 | head[at + 3]; };
    width = be(16), height = be(20);
    return width && height;
}

}  // namespace mods
