#include "perf/image_diff.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>

namespace perf {

namespace {

std::filesystem::path path_of(const std::string &file) { return std::filesystem::path(std::u8string(file.begin(), file.end())); }

double luma(std::uint32_t c) { return 0.299 * (c & 255u) + 0.587 * (c >> 8 & 255u) + 0.114 * (c >> 16 & 255u); }

double similarity(const Picture &a, const Picture &b) {
    constexpr std::uint32_t kSide = 8;
    constexpr double c1 = 6.5025, c2 = 58.5225;  // (0,01 * 255)^2 y (0,03 * 255)^2
    double sum = 0;
    std::uint64_t blocks = 0;
    for (std::uint32_t y = 0; y < a.height; y += kSide)
        for (std::uint32_t x = 0; x < a.width; x += kSide) {
            const std::uint32_t x1 = std::min(a.width, x + kSide), y1 = std::min(a.height, y + kSide);
            double sa = 0, sb = 0, saa = 0, sbb = 0, sab = 0, n = 0;
            for (std::uint32_t v = y; v < y1; ++v)
                for (std::uint32_t u = x; u < x1; ++u) {
                    const std::size_t i = std::size_t{v} * a.width + u;
                    const double p = luma(a.rgba[i]), q = luma(b.rgba[i]);
                    sa += p, sb += q, saa += p * p, sbb += q * q, sab += p * q, ++n;
                }
            const double ma = sa / n, mb = sb / n, va = saa / n - ma * ma, vb = sbb / n - mb * mb, cov = sab / n - ma * mb;
            sum += (2 * ma * mb + c1) * (2 * cov + c2) / ((ma * ma + mb * mb + c1) * (va + vb + c2));
            ++blocks;
        }
    return blocks ? sum / static_cast<double>(blocks) : 1.0;
}

void big(std::vector<std::uint8_t> &out, std::uint32_t v) {
    for (int shift = 24; shift >= 0; shift -= 8) out.push_back(static_cast<std::uint8_t>(v >> shift));
}

std::uint32_t crc_of(const std::uint8_t *p, std::size_t n) {
    static const std::array<std::uint32_t, 256> table = [] {
        std::array<std::uint32_t, 256> t{};
        for (std::uint32_t i = 0; i < 256; ++i) {
            std::uint32_t c = i;
            for (int k = 0; k < 8; ++k) c = c & 1u ? 0xEDB88320u ^ c >> 1 : c >> 1;
            t[i] = c;
        }
        return t;
    }();
    std::uint32_t c = ~0u;
    for (; n; --n, ++p) c = table[(c ^ *p) & 255u] ^ c >> 8;
    return ~c;
}

bool write(const std::string &file, const std::vector<std::uint8_t> &bytes) {
    std::ofstream out(path_of(file), std::ios::binary);
    out.write(reinterpret_cast<const char *>(bytes.data()), static_cast<std::streamsize>(bytes.size()));
    return out.good();
}

}  // namespace

Difference compare(const Picture &a, const Picture &b, int tolerance) {
    Difference d;
    d.same_size = a.width == b.width && a.height == b.height && a.rgba.size() == b.rgba.size() && a.rgba.size() == std::size_t{a.width} * a.height;
    d.pixels = std::max(a.rgba.size(), b.rgba.size());
    if (!d.same_size) {
        d.different = d.pixels, d.max_delta = 255, d.ssim = 0;
        return d;
    }
    std::uint64_t sum = 0, squares = 0;
    for (std::size_t i = 0; i < a.rgba.size(); ++i) {
        const std::uint32_t p = a.rgba[i], q = b.rgba[i];
        if (((p ^ q) & 0xFFFFFFu) == 0) continue;
        int most = 0;
        for (int shift = 0; shift < 24; shift += 8) {
            const int delta = std::abs(static_cast<int>(p >> shift & 255u) - static_cast<int>(q >> shift & 255u));
            most = std::max(most, delta);
            sum += static_cast<std::uint64_t>(delta), squares += static_cast<std::uint64_t>(delta) * static_cast<std::uint64_t>(delta);
        }
        d.max_delta = std::max(d.max_delta, most);
        d.different += most > tolerance;
    }
    const double channels = std::max(1.0, 3.0 * static_cast<double>(d.pixels));
    d.mae = static_cast<double>(sum) / channels;
    d.rmse = std::sqrt(static_cast<double>(squares) / channels);
    if (d.max_delta) d.ssim = similarity(a, b);
    return d;
}

Picture difference_map(const Picture &a, const Picture &b) {
    Picture out;
    if (a.width != b.width || a.height != b.height || a.rgba.size() != b.rgba.size()) return out;
    out.width = a.width, out.height = a.height;
    out.rgba.reserve(a.rgba.size());
    for (std::size_t i = 0; i < a.rgba.size(); ++i) {
        int most = 0;
        for (int shift = 0; shift < 24; shift += 8) most = std::max(most, std::abs(static_cast<int>(a.rgba[i] >> shift & 255u) - static_cast<int>(b.rgba[i] >> shift & 255u)));
        const auto grey = static_cast<std::uint32_t>(luma(a.rgba[i]) / 4);
        const auto green = static_cast<std::uint32_t>(255 - std::min(most, 32) * 255 / 32);
        out.rgba.push_back(0xFF000000u | (most ? 255u | green << 8 : grey | grey << 8 | grey << 16));
    }
    return out;
}

bool save_png(const std::string &file, const Picture &p) {
    std::vector<std::uint8_t> out = {0x89, 'P', 'N', 'G', '\r', '\n', 0x1A, '\n'};
    const auto chunk = [&](const char *name, const std::vector<std::uint8_t> &data) {
        big(out, static_cast<std::uint32_t>(data.size()));
        const std::size_t from = out.size();
        out.insert(out.end(), name, name + 4);
        out.insert(out.end(), data.begin(), data.end());
        big(out, crc_of(&out[from], out.size() - from));
    };
    std::vector<std::uint8_t> head;
    big(head, p.width), big(head, p.height);
    head.insert(head.end(), {8, 2, 0, 0, 0});  // 8 bits por canal, RGB
    std::vector<std::uint8_t> rows;
    rows.reserve(p.rgba.size() * 3 + p.height);
    for (std::uint32_t y = 0; y < p.height; ++y) {
        rows.push_back(0);
        for (std::uint32_t x = 0; x < p.width; ++x)
            for (int shift = 0; shift < 24; shift += 8) rows.push_back(static_cast<std::uint8_t>(p.rgba[std::size_t{y} * p.width + x] >> shift));
    }
    std::vector<std::uint8_t> data = {0x78, 0x01};
    std::uint32_t s1 = 1, s2 = 0;
    for (const std::uint8_t b : rows) s1 = (s1 + b) % 65521, s2 = (s2 + s1) % 65521;
    for (std::size_t at = 0; at < rows.size() || at == 0;) {  // bloques guardados tal cual, de hasta 65535 bytes
        const std::size_t n = std::min<std::size_t>(rows.size() - at, 65535);
        data.push_back(at + n == rows.size());
        for (const std::size_t v : {n, ~n}) data.push_back(static_cast<std::uint8_t>(v)), data.push_back(static_cast<std::uint8_t>(v >> 8));
        data.insert(data.end(), rows.begin() + static_cast<std::ptrdiff_t>(at), rows.begin() + static_cast<std::ptrdiff_t>(at + n));
        at += n;
        if (!n) break;
    }
    big(data, s2 << 16 | s1);
    chunk("IHDR", head);
    chunk("IDAT", data);
    chunk("IEND", {});
    return write(file, out);
}

bool save_ppm(const std::string &file, const Picture &p) {
    const std::string head = "P6\n" + std::to_string(p.width) + " " + std::to_string(p.height) + "\n255\n";
    std::vector<std::uint8_t> out(head.begin(), head.end());
    for (const std::uint32_t c : p.rgba)
        for (int shift = 0; shift < 24; shift += 8) out.push_back(static_cast<std::uint8_t>(c >> shift));
    return write(file, out);
}

bool load_ppm(const std::string &file, Picture &p, std::string &why) {
    std::ifstream in(path_of(file), std::ios::binary);
    std::string kind;
    std::uint32_t width = 0, height = 0, top = 0;
    if (!(in >> kind >> width >> height >> top) || kind != "P6" || top != 255 || !width || !height || width > 16384 || height > 16384) {
        why = "no es un PPM P6 de 8 bits: " + file;
        return false;
    }
    in.get();
    std::vector<std::uint8_t> rows(std::size_t{width} * height * 3);
    if (!in.read(reinterpret_cast<char *>(rows.data()), static_cast<std::streamsize>(rows.size()))) {
        why = "está cortado: " + file;
        return false;
    }
    p.width = width, p.height = height;
    p.rgba.resize(std::size_t{width} * height);
    for (std::size_t i = 0; i < p.rgba.size(); ++i) p.rgba[i] = 0xFF000000u | rows[i * 3] | std::uint32_t{rows[i * 3 + 1]} << 8 | std::uint32_t{rows[i * 3 + 2]} << 16;
    return true;
}

}  // namespace perf
