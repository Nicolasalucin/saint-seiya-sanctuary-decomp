#include "mods/swdm.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstring>
#include <numbers>
#include <optional>

namespace mods {
namespace {

using Bytes = std::vector<std::uint8_t>;

// filtros de prediccion del ADPCM del SPU, en 1/64
constexpr std::array<std::array<int, 2>, 5> kCoef{{{0, 0}, {60, 0}, {115, -52}, {98, -55}, {122, -60}}};
// en bytes: donde empiezan los registros del swdm, cuanto mide uno y un bloque ADPCM; kFrames: muestras por bloque
constexpr std::size_t kRecords = 0x60, kRecord = 32, kBlock = 16, kFrames = 28;
constexpr std::size_t kTuning = 10;  // en el registro: s16, 256 por semitono respecto de 48000 Hz
constexpr std::size_t kTicks = 192;  // tics de seds por segundo (docs/SE_BATTLEVOICE_OVERRIDE.md)

std::size_t u16(const Bytes &b, std::size_t at) { return at + 2 <= b.size() ? static_cast<std::size_t>(b[at] | b[at + 1] << 8) : 0; }
std::size_t u32(const Bytes &b, std::size_t at) { return u16(b, at) | u16(b, at + 2) << 16; }
void put(Bytes &b, std::size_t at, std::size_t v, std::size_t n) {
    for (std::size_t k = 0; k < n; ++k) b[at + k] = static_cast<std::uint8_t>(v >> (8 * k));
}

// 0xEF06 (-4346) son 18000 Hz; 0, los 48000 Hz del chip.
std::uint32_t rate_of(const Bytes &swdm, std::size_t sample) {
    const auto tuning = static_cast<std::int16_t>(u16(swdm, kRecords + sample * kRecord + kTuning));
    return static_cast<std::uint32_t>(std::lround(48000.0 * std::exp2(tuning / 3072.0)));  // 3072 = 12 semitonos de 256
}

struct Bank {
    Bytes head, tail;
    std::vector<Bytes> entries;
    std::size_t waves = 0, data_at = 0;
    std::vector<Bytes> samples;  // vacio: registro vacio
};

std::optional<Bank> parse(const Bytes &file) {
    if (file.size() < 16 || std::memcmp(file.data(), "FJF", 4) != 0) return {};
    Bank b;
    const std::size_t count = u16(file, 4);
    if (!count || 8 + 4 * (count + 1) > file.size()) return {};
    for (std::size_t i = 0, at = u32(file, 8); i < count; ++i) {
        const std::size_t end = u32(file, 12 + 4 * i);
        if (at < 8 + 4 * (count + 1) || end < at || end > file.size()) return {};
        if (!i) b.head.assign(file.begin(), file.begin() + static_cast<std::ptrdiff_t>(at));
        b.entries.emplace_back(file.begin() + static_cast<std::ptrdiff_t>(at), file.begin() + static_cast<std::ptrdiff_t>(end));
        at = end;
    }
    b.tail.assign(file.begin() + static_cast<std::ptrdiff_t>(u32(file, 8 + 4 * count)), file.end());
    const auto found = std::ranges::find_if(b.entries, [](const Bytes &e) { return e.size() >= kRecords && std::memcmp(e.data(), "swdm", 4) == 0; });
    if (found == b.entries.end()) return {};
    b.waves = static_cast<std::size_t>(found - b.entries.begin());
    const Bytes &e = *found;
    const std::size_t n = u32(e, 0x38), size = u32(e, 0x48);
    b.data_at = u32(e, 0x4C);
    // MOD-HOOK: maximo de muestras por banco que se acepta (4096)
    if (n > 4096 || b.data_at < kRecords + n * kRecord || b.data_at > e.size() || size > e.size() - b.data_at) return {};
    b.samples.resize(n);
    // de atras para adelante: cada registro solo guarda donde empieza, el fin es el comienzo del siguiente
    for (std::size_t i = n, end = size; i-- > 0;) {
        const std::size_t at = kRecords + i * kRecord;
        // Un registro vacio tiene en cero el offset y los ajustes: no ocupa datos.
        if (std::all_of(e.begin() + static_cast<std::ptrdiff_t>(at), e.begin() + static_cast<std::ptrdiff_t>(at + 16), [](std::uint8_t x) { return !x; }) && n > 1) {
            if (i) continue;
        }
        const std::size_t from = u32(e, at);
        if (from > end) return {};
        const auto data = e.begin() + static_cast<std::ptrdiff_t>(b.data_at);
        b.samples[i].assign(data + static_cast<std::ptrdiff_t>(from), data + static_cast<std::ptrdiff_t>(end));
        end = from;
        if (!i && from) return {};
    }
    return b;
}

// Los primeros [+0x14] bytes de cada entrada suman 0, de a palabras: la de +0x10 es el ajuste. SSD.IRX (0xC184) lo
// comprueba al cargar y, si no da, rechaza la entrada (-3): el banco entero queda mudo.
void seal(Bytes &e) {
    const std::size_t covers = u32(e, 0x14) & ~std::size_t(3);
    if (covers < 0x14 || covers > e.size()) return;
    put(e, 0x10, 0, 4);
    std::uint32_t sum = 0;
    for (std::size_t at = 0; at < covers; at += 4) sum += static_cast<std::uint32_t>(u32(e, at));
    put(e, 0x10, std::uint32_t(0) - sum, 4);
}

Bytes build(Bank b) {
    Bytes &old = b.entries[b.waves];
    Bytes out(old.begin(), old.begin() + static_cast<std::ptrdiff_t>(b.data_at));
    for (std::size_t i = 0; i < b.samples.size(); ++i) {
        if (b.samples[i].empty()) continue;
        put(out, kRecords + i * kRecord, out.size() - b.data_at, 4);
        out.insert(out.end(), b.samples[i].begin(), b.samples[i].end());
    }
    put(out, 0x48, out.size() - b.data_at, 4);
    out.resize((out.size() + 15) & ~std::size_t(15));
    put(out, 0x08, out.size(), 4);
    old = std::move(out);
    for (Bytes &e : b.entries)
        if (e.size() >= 0x18 && (std::memcmp(e.data(), "swdm", 4) == 0 || std::memcmp(e.data(), "seds", 4) == 0)) seal(e);
    Bytes file = std::move(b.head);
    for (std::size_t i = 0; i < b.entries.size(); ++i) {
        put(file, 8 + 4 * i, file.size(), 4);
        file.insert(file.end(), b.entries[i].begin(), b.entries[i].end());
    }
    put(file, 8 + 4 * b.entries.size(), file.size(), 4);
    file.insert(file.end(), b.tail.begin(), b.tail.end());
    return file;
}

// Bytes de argumento de cada orden 0x80..0xFF de una pista de seds; -1: no existe.
int arguments(std::uint8_t op) {
    static const std::array<signed char, 128> table = [] {
        std::array<signed char, 128> t;
        t.fill(-1);
        const auto set = [&](signed char n, std::initializer_list<int> ops) {
            for (const int o : ops) t[static_cast<std::size_t>(o - 0x80)] = n;
        };
        set(0, {0x80, 0x81, 0x90, 0x91, 0x96, 0x97, 0x99, 0x9A, 0xB0, 0xC0, 0xC1, 0xC2, 0xC3, 0xC6, 0xC7, 0xCA, 0xCB, 0xDA, 0xDB, 0xDD, 0xE6, 0xE7, 0xEE, 0xEF, 0xF8});
        set(1, {0x82, 0x83, 0x84, 0x94, 0x95, 0x98, 0x9C, 0x9D, 0xA4, 0xA8, 0xA9, 0xAA, 0xAC, 0xAD, 0xB2, 0xB3, 0xB4, 0xB5, 0xB6, 0xB8, 0xB9, 0xBA, 0xBB,
                0xBC, 0xBD, 0xBE, 0xBF, 0xC4, 0xC5, 0xD0, 0xD1, 0xD2, 0xD7, 0xDF, 0xE0, 0xE1, 0xE3, 0xE8, 0xE9, 0xEB, 0xF6, 0xF7, 0xF9, 0xFE});
        set(2, {0x85, 0x88, 0x89, 0x92, 0xA0, 0xA1, 0xA6, 0xB7, 0xC9, 0xD3, 0xD4, 0xF2, 0xFB});
        set(3, {0x86, 0x93, 0xAB, 0xAE, 0xB1, 0xC8, 0xD5, 0xD8, 0xD9, 0xE2, 0xE4, 0xE5, 0xEA, 0xEC, 0xED, 0xF0, 0xF1, 0xFA});
        return t;
    }();
    return table[op - 0x80];
}

// La nota corta la muestra cuando se le acaba la duracion: las que tocan `sample` pasan a durar al menos `frames`.
void stretch(Bytes &seds, std::size_t sample, std::size_t frames, std::size_t rate) {
    // MOD-HOOK: el + 8 es la cola, en tics, que se deja sonar despues del final de la muestra
    const std::size_t need = (frames * kTicks + rate - 1) / rate + 8;
    for (std::size_t s = 0, sounds = u16(seds, 0x32); s < sounds; ++s) {
        const std::size_t sound = u16(seds, 0x40 + 2 * s);
        if (!sound || sound + 8 > seds.size()) continue;
        for (std::size_t t = 0; t < seds[sound + 3]; ++t) {
            std::size_t playing = ~std::size_t(0);
            for (std::size_t at = sound + u16(seds, sound + 8 + 2 * t); at + 3 <= seds.size();) {
                const std::uint8_t op = seds[at];
                if (op < 0x80) {
                    const std::size_t note = at + 1;
                    std::size_t lasts = u16(seds, note);
                    for (at += 3; at + 3 <= seds.size() && seds[at] == 0x89; at += 3) lasts += u16(seds, at + 1);  // ligaduras
                    if (playing == sample && lasts < need) put(seds, note, std::min<std::size_t>(u16(seds, note) + need - lasts, 0xFFFF), 2);
                    continue;
                }
                if (op == 0x90 || arguments(op) < 0) break;
                if (op == 0xAA) playing = seds[at + 1];
                at += 1 + static_cast<std::size_t>(arguments(op));
            }
        }
    }
}

}  // namespace

std::vector<std::int16_t> spu_decode(const std::uint8_t *data, std::size_t size) {
    std::vector<std::int16_t> out;
    int s1 = 0, s2 = 0;
    for (std::size_t b = 0; b + kBlock <= size; b += kBlock) {
        if (data[b + 1] == 7) break;  // el bloque de cierre no suena
        const int shift = data[b] & 15;
        const auto &[k0, k1] = kCoef[std::min<std::size_t>(data[b] >> 4, 4)];
        for (std::size_t j = 0; j < kFrames; ++j) {
            const int nibble = data[b + 2 + j / 2] >> (4 * (j & 1)) & 15;
            const int v = std::clamp(((nibble >= 8 ? nibble - 16 : nibble) * 4096 >> shift) + ((s1 * k0 + s2 * k1 + 32) >> 6), -32768, 32767);
            out.push_back(static_cast<std::int16_t>(v));
            s2 = s1, s1 = v;
        }
        if (data[b + 1] & 1) break;
    }
    return out;
}

Bytes spu_encode(const std::vector<std::int16_t> &samples) {
    // Como cada muestra del disco: un bloque mudo, el que marca la vuelta (4), los demas, el que corta (1) y el de cierre.
    const std::size_t blocks = std::max<std::size_t>((samples.size() + kFrames - 1) / kFrames, 2);
    Bytes out(kBlock * (blocks + 1));
    std::int64_t s1 = 0, s2 = 0;
    for (std::size_t b = 0; b < blocks; ++b) {
        std::array<int, kFrames> in{};
        for (std::size_t j = 0; j < kFrames && b * kFrames + j < samples.size(); ++j) in[j] = samples[b * kFrames + j];
        std::int64_t best = -1, b1 = 0, b2 = 0;
        std::uint8_t *const to = out.data() + kBlock * (b + 1);
        for (std::size_t filter = 0; filter < kCoef.size(); ++filter) {
            for (int shift = 0; shift <= 12; ++shift) {
                std::int64_t t1 = s1, t2 = s2, error = 0;
                std::array<std::uint8_t, kFrames> nibbles;
                std::size_t j = 0;
                for (; j < kFrames && (best < 0 || error < best); ++j) {
                    const std::int64_t guess = (t1 * kCoef[filter][0] + t2 * kCoef[filter][1] + 32) >> 6;
                    const std::int64_t q = std::clamp<std::int64_t>(((in[j] - guess) * (std::int64_t(1) << shift) + 2048) >> 12, -8, 7);
                    const std::int64_t v = std::clamp<std::int64_t>((q * 4096 >> shift) + guess, -32768, 32767);
                    error += (in[j] - v) * (in[j] - v);
                    nibbles[j] = static_cast<std::uint8_t>(q & 15);
                    t2 = t1, t1 = v;
                }
                if (j < kFrames || (best >= 0 && error >= best)) continue;
                best = error, b1 = t1, b2 = t2;
                to[0] = static_cast<std::uint8_t>(filter << 4 | static_cast<std::size_t>(shift));
                for (std::size_t k = 0; k < kFrames / 2; ++k) to[2 + k] = static_cast<std::uint8_t>(nibbles[2 * k] | nibbles[2 * k + 1] << 4);
            }
        }
        s1 = b1, s2 = b2;
        to[1] = b + 1 == blocks ? 1 : b == 0 ? 4 : 0;
    }
    out.push_back(0), out.push_back(7);
    out.insert(out.end(), 14, 0x77);
    return out;
}

std::vector<std::int16_t> resample(const std::vector<std::int16_t> &in, std::uint32_t from, std::uint32_t to) {
    if (from == to || !from || !to || in.empty()) return in;
    // MOD-HOOK: calidad del cambio de frecuencia: mas lobulos, corte mas fino y mas lento; 0.96 es la fraccion de la banda que pasa
    constexpr double kLobes = 24;  // seno cardinal con ventana de Hann
    const double step = static_cast<double>(from) / to, cut = 0.96 * std::min(1.0, 1 / step), reach = kLobes / cut;
    const auto size = static_cast<std::ptrdiff_t>(in.size());
    std::vector<std::int16_t> out(static_cast<std::size_t>((static_cast<std::uint64_t>(in.size()) * to + from / 2) / from));
    for (std::size_t i = 0; i < out.size(); ++i) {
        const double where = static_cast<double>(i) * step;
        double sum = 0, weight = 0;
        for (auto k = static_cast<std::ptrdiff_t>(std::ceil(where - reach)); static_cast<double>(k) <= where + reach; ++k) {
            const double x = static_cast<double>(k) - where, a = std::numbers::pi * x * cut;
            const double w = (std::abs(a) < 1e-9 ? 1 : std::sin(a) / a) * (0.5 + 0.5 * std::cos(std::numbers::pi * x / reach));
            weight += w;
            if (k >= 0 && k < size) sum += w * in[static_cast<std::size_t>(k)];
        }
        out[i] = static_cast<std::int16_t>(std::clamp<std::int64_t>(std::llround(sum / weight), -32768, 32767));
    }
    return out;
}

std::vector<BankSample> bank_samples(const Bytes &file) {
    std::vector<BankSample> out;
    const std::optional<Bank> bank = parse(file);
    if (!bank) return out;
    for (std::size_t i = 0; i < bank->samples.size(); ++i) {
        const auto name = bank->entries[bank->waves].begin() + static_cast<std::ptrdiff_t>(kRecords + i * kRecord + 16);
        out.push_back({std::string(name, std::find(name, name + 16, 0)), spu_decode(bank->samples[i].data(), bank->samples[i].size()).size(), rate_of(bank->entries[bank->waves], i)});
    }
    return out;
}

Bytes bank_replace(const Bytes &file, std::vector<BankChange> &changes, std::size_t limit) {
    std::optional<Bank> bank = parse(file);
    if (!bank) return {};
    struct Ready {
        BankChange *change;
        Bytes data;
        std::ptrdiff_t growth;
    };
    std::vector<Ready> order;
    for (BankChange &c : changes) {
        c.why.clear();
        if (c.index >= bank->samples.size() || bank->samples[c.index].empty()) c.why = "el banco no tiene esa muestra";
        else if (c.samples.empty()) c.why = "no tiene sonido";
        else if (c.samples.size() > limit * 2) c.why = "es demasiado largo para un banco";
        else {
            Bytes data = spu_encode(c.samples);
            const auto growth = static_cast<std::ptrdiff_t>(data.size()) - static_cast<std::ptrdiff_t>(bank->samples[c.index].size());
            order.push_back({&c, std::move(data), growth});
        }
    }
    // MOD-HOOK: orden de entrada de las muestras cuando no entran todas en `limit`
    std::ranges::stable_sort(order, {}, &Ready::growth);
    std::ptrdiff_t room = static_cast<std::ptrdiff_t>(limit) - static_cast<std::ptrdiff_t>(file.size());
    bool any = changes.empty();
    for (Ready &r : order) {
        const std::size_t rate = rate_of(bank->entries[bank->waves], r.change->index);
        if (r.growth > 0 && r.growth > room) {
            const std::ptrdiff_t over = r.growth - std::max<std::ptrdiff_t>(room, 0);
            // 1750 = 28 muestras cada 16 bytes, por 1000 ms
            r.change->why = "no entra en el banco: sobran " + std::to_string(over) + " bytes (" + std::to_string(over * 1750 / static_cast<std::ptrdiff_t>(rate) + 1) + " ms)";
            continue;
        }
        room -= r.growth;
        bank->samples[r.change->index] = std::move(r.data);
        for (Bytes &e : bank->entries)
            if (e.size() > 0x40 && std::memcmp(e.data(), "seds", 4) == 0) stretch(e, r.change->index, r.change->samples.size(), rate);
        any = true;
    }
    return any ? build(std::move(*bank)) : Bytes{};
}

}  // namespace mods
