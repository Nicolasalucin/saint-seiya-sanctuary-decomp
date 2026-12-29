#include "online/art.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstring>
#include <span>
#include <stdexcept>
#include <unordered_map>

namespace online {
namespace {

// MOD-HOOK: de que imagenes de CHARSELPARTS salen el marco, el fondo y las letras de las placas.
constexpr std::uint32_t kPlaque = 97,kStage = 70, kDueling = 0, kStageTitle = 4;  // en CHARSELPARTS: "1P vs 2P", "Random" y dos titulos

std::uint32_t u16(std::span<const std::uint8_t> b, std::size_t at) {
    if (at + 2 > b.size()) throw std::runtime_error("imagen del menu cortada");
    return static_cast<std::uint32_t>(b[at] | b[at + 1] << 8);
}
std::uint32_t u32(std::span<const std::uint8_t> b, std::size_t at) { return u16(b, at) | u16(b, at + 2) << 16; }

struct Tim {
    std::uint32_t width, height, kind;
    std::span<const std::uint8_t> file, pixels, colors;
};

// La TIM2 numero `index` de un archivo FJF: u16 cantidad en +4 y posiciones desde +8.
Tim tim(std::span<const std::uint8_t> b, std::uint32_t index) {
    if (index >= u16(b, 4)) throw std::runtime_error("falta una imagen del menu");
    const std::size_t at = u32(b, 8 + std::size_t{index} * 4);
    if (at + 64 > b.size() || std::memcmp(&b[at], "TIM", 3) != 0) throw std::runtime_error("imagen del menu con otro formato");
    const std::size_t total = u32(b, at + 16), colors = u32(b, at + 20), pixels = u32(b, at + 24), header = u16(b, at + 28);
    const Tim t{u16(b, at + 36), u16(b, at + 38), b[at + 35], {}, {}, {}};
    const std::size_t need = t.kind == 5 ? std::size_t{t.width} * t.height : t.kind == 4 ? std::size_t{t.width} * t.height / 2 : ~std::size_t{0};
    if (pixels < need || pixels > b.size() || colors > b.size() || header > 4096 || at + 16 + header + pixels + colors > b.size() ||
        total < header + pixels + colors)
        throw std::runtime_error("imagen del menu cortada");
    return {t.width, t.height, t.kind, b.subspan(at, 16 + header + pixels + colors), b.subspan(at + 16 + header, pixels),
            b.subspan(at + 16 + header + pixels, colors)};
}

// La paleta de 256 colores viene con los grupos de 8 segundo y tercero cambiados en cada 32.
std::size_t swizzled(std::size_t i) {
    const std::size_t group = i >> 3 & 3;
    return group == 1 ? i + 8 : group == 2 ? i - 8 : i;
}

// El lugar de cada letra en FONT.BIN, por su codigo Unicode; -1 si no esta.
int glyph(char32_t ch) {
    static constexpr std::u32string_view kOrder =
        U" !\"'()*+,-./0123456789:?ABCDEFGHIJKLMNOPQRSTUVWXYZ[]abcdefghijklmnopqrstuvwxyz¡°º¿ÁÄÇÈÉÌÍÑÓÖÚÜßàáâäçèéêëìíîïñòóôöùúûü—…→";
    const std::size_t at = kOrder.find(ch);
    return at == std::u32string_view::npos ? -1 : static_cast<int>(at);
}

std::u32string decode_utf8(std::string_view s) {
    std::u32string out;
    for (std::size_t i = 0; i < s.size();) {
        const unsigned char c = static_cast<unsigned char>(s[i++]);
        const int more = c >= 0xF0 ? 3 : c >= 0xE0 ? 2 : c >= 0xC0 ? 1 : 0;
        char32_t v = more == 3 ? c & 7u : more == 2 ? c & 15u : more == 1 ? c & 31u : c;
        for (int k = 0; k < more && i < s.size() && (static_cast<unsigned char>(s[i]) & 0xC0) == 0x80; ++k) v = v << 6 | (static_cast<unsigned char>(s[i++]) & 63u);
        out += v;
    }
    return out;
}

}  // namespace

void Art::over(Color &under, const Color &top) {
    const float a = top.a + under.a * (1.0f - top.a);
    if (a <= 0.0f) return;
    const auto mix = [&](float t, float u) { return (t * top.a + u * under.a * (1.0f - top.a)) / a; };
    under = {mix(top.r, under.r), mix(top.g, under.g), mix(top.b, under.b), a};
}

Art::Image Art::decode(const std::vector<std::uint8_t> &file, std::uint32_t index) {
    const Tim t = tim(file, index);
    if (t.kind != 5 || t.colors.size() < 1024) throw std::runtime_error("imagen del menu con otro formato");
    Image out{static_cast<int>(t.width), static_cast<int>(t.height), {}};
    out.at.resize(std::size_t{t.width} * t.height);
    for (std::size_t i = 0; i < out.at.size(); ++i) {
        const std::uint8_t *c = &t.colors[swizzled(t.pixels[i]) * 4];
        out.at[i] = {float(c[0]), float(c[1]), float(c[2]), std::min(1.0f, float(c[3]) / 128.0f)};
    }
    return out;
}

Art::Art(const std::vector<std::uint8_t> &packed, const std::vector<std::uint8_t> &font) : font_(unpack(font)) {
    const std::vector<std::uint8_t> parts = unpack(packed);
    const Tim shell = tim(parts, kPlaque);
    const Image plaque = decode(parts, kPlaque), stage = decode(parts, kStage);
    title_ = decode(parts, kDueling), letters_ = decode(parts, kStageTitle);
    if (plaque.width != kWidth || plaque.height != kHeight || stage.width < 120 || stage.height < 56 || title_.width != 328 || title_.height != 32 ||
        letters_.width != 328 || letters_.height != 32)
        throw std::runtime_error("las imagenes del menu no son las de esta version del juego");
    if (tim(font_, 120).kind != 4) throw std::runtime_error("la fuente no es la de esta version del juego");
    shell_.assign(shell.file.begin(), shell.file.end());
    for (std::size_t i = 0; i < 256; ++i) {
        const std::uint8_t *c = &shell.colors[swizzled(i) * 4];
        palette_.push_back({float(c[0]), float(c[1]), float(c[2]), std::min(1.0f, float(c[3]) / 128.0f)});
    }
    // El marco sin el "VS": la mitad de arriba sale del lado izquierdo y la de abajo del derecho (donde la moldura es recta), espejadas.
    blank_ = plaque;
    for (int y = 0; y < kHeight; ++y)
        for (int x = 0; x < kWidth; ++x) {
            const int half = std::min(x, kWidth - 1 - x);  // distancia al borde mas cercano
            const int along = half < 82 ? half : half - 50;  // mas adentro ya asoman los rayos del emblema
            blank_(x, y) = y < 32 ? plaque(along, y) : plaque(kWidth - 1 - along, y);
        }
    // Los ladrillos del fondo, de la placa de escenario que tiene la mayor parte vacia; en espejo para que no se note el corte.
    constexpr int kLeft = 13, kTop = 11, kBottom = 51, kBrickX = 22, kBrickY = 23, kBrickW = 84, kBrickH = 27;
    const auto mirror = [](int v, int n) { v %= 2 * n; return v < n ? v : 2 * n - 1 - v; };
    for (int y = kTop; y < kBottom; ++y)
        for (int x = kLeft; x < kWidth - kLeft; ++x) {
            Color c = stage(kBrickX + mirror(x - kLeft, kBrickW), kBrickY + mirror(y - kTop, kBrickH));
            const int edge = std::min({x - kLeft, kWidth - 1 - kLeft - x, y - kTop, kBottom - 1 - y});
            const float shade = edge < 4 ? 0.4f + 0.15f * edge : 1.0f;  // la sombra del marco
            blank_(x, y) = {c.r * shade, c.g * shade, c.b * shade, 1.0f};
        }
}

std::vector<std::uint8_t> Art::encode(const Image &image) const {
    std::vector<std::uint8_t> out = shell_;
    const std::size_t pixels = 16 + (out[28] | out[29] << 8);
    std::unordered_map<std::uint32_t, std::uint8_t> known;
    for (std::size_t i = 0; i < image.at.size(); ++i) {
        const Color &c = image.at[i];
        const auto key = static_cast<std::uint32_t>(c.r) | static_cast<std::uint32_t>(c.g) << 8 | static_cast<std::uint32_t>(c.b) << 16 |
                         static_cast<std::uint32_t>(c.a * 255.0f) << 24;
        const auto [it, fresh] = known.try_emplace(key, std::uint8_t{0});
        if (fresh) {
            float best = 1e30f;
            for (std::size_t k = 0; k < palette_.size(); ++k) {
                const Color &p = palette_[k];
                const float da = (p.a - c.a) * 400.0f, dr = (p.r - c.r) * c.a, dg = (p.g - c.g) * c.a, db = (p.b - c.b) * c.a;
                const float d = da * da + dr * dr + dg * dg + db * db;
                if (d < best) best = d, it->second = static_cast<std::uint8_t>(k);
            }
        }
        out[pixels + i] = it->second;
    }
    return out;
}

std::vector<std::uint8_t> Art::online() const {
    struct Piece {
        const Image &from;
        int left, width;
    };
    // O y N de "STAGE SELECTION"; L, I, N y E de "DUELING": cada una con su sombra.
    // MOD-HOOK: la palabra ONLINE se arma con estos recortes {imagen, columna inicial, ancho} en pixeles.
    const std::array<Piece, 6> word{{{letters_, 258, 21}, {letters_, 279, 22}, {title_, 160, 18}, {title_, 178, 10}, {title_, 187, 22}, {title_, 141, 19}}};
    int width = 0;
    for (const Piece &p : word) width += p.width + 2;
    Image out = blank_;
    int x = (kWidth - width + 3) / 2;
    for (const Piece &p : word) {
        for (int v = 0; v < 32; ++v)
            for (int u = 0; u < p.width; ++u)
                if (x + u < kWidth) over(out(x + u, v + 16), p.from(p.left + u, v));
        x += p.width + 2;
    }
    return encode(out);
}

std::vector<std::uint8_t> Art::text(std::string_view words, Tone tone, int bright) const {
    Label label;
    label.words = words, label.tone = tone, label.bright = bright;
    return compose({label});
}

std::vector<std::uint8_t> Art::compose(const std::vector<Label> &labels) const {
    Image out = blank_;
    for (const Label &label : labels) write(out, label);
    return encode(out);
}

void Art::write(Image &out, const Label &label) const {
    constexpr int kGlyph = 24, kAccent = 6;  // las mayusculas con acento son hasta 6 filas mas altas, hacia arriba
    // Una tira con las letras tal como estan en la fuente: 0..4 es el borde negro, hasta 15 la letra.
    std::vector<std::pair<Tim, int>> line;
    int width = 0;
    for (const char32_t ch : decode_utf8(label.words)) {
        const int at = glyph(ch);
        const Tim t = tim(font_, static_cast<std::uint32_t>(at < 0 ? glyph(U'?') : at));
        if (t.kind != 4 || t.height < kGlyph || t.height > kGlyph + kAccent || t.width == 0 || t.width > 32) throw std::runtime_error("letra con otro formato");
        line.emplace_back(t, width);
        width += static_cast<int>(t.width);
    }
    const float scale = std::clamp(label.scale, 0.25f, 1.0f);
    if (!width || label.width <= 0) return;
    // Cuantos pixeles de la fuente por cada uno de la placa: a lo ancho, ademas, lo que no entra se angosta.
    const float across = std::max(1.0f / scale, float(width) / float(label.width)), down = 1.0f / scale;
    const int shown = static_cast<int>(std::ceil(width / across));
    const int left = label.align == Align::left ? label.x : label.align == Align::right ? label.x + label.width - shown : label.x + (label.width - shown) / 2;
    const int bright = label.bright;
    const auto ink = [&](int x, int y, bool &lit) {
        if (y >= kGlyph) return 0.0f;
        for (std::size_t i = line.size(); i-- > 0;)
            if (x >= line[i].second) {
                const Tim &t = line[i].first;
                const int u = x - line[i].second;
                lit = static_cast<int>(i) == bright;
                if (u >= static_cast<int>(t.width)) return 0.0f;
                y += static_cast<int>(t.height) - kGlyph;
                if (y < 0) return 0.0f;
                const std::size_t at = static_cast<std::size_t>(y) * t.width + static_cast<std::size_t>(u);
                return float(t.pixels[at / 2] >> (at & 1 ? 4 : 0) & 15);
            }
        return 0.0f;
    };
    // Una fila de la fuente, entre dos columnas.
    const auto row = [&](int y, float at, bool &lit) {
        const float low = std::floor(at), part = at - low;
        bool other = false;
        const float v = ink(std::max(0, int(low)), y, lit) * (1.0f - part) + (part > 0.0f ? ink(std::min(width - 1, int(low) + 1), y, other) * part : 0.0f);
        if (part > 0.5f) lit = other;
        return v;
    };
    const int first = static_cast<int>(std::floor(-kAccent * scale)), last = static_cast<int>(std::ceil(kGlyph * scale));
    for (int oy = first; oy < last; ++oy) {
        const int py = label.y + oy;
        if (py < 0 || py >= kHeight) continue;
        const float sy = (oy + 0.5f) * down - 0.5f, ylow = std::floor(sy), ypart = sy - ylow;
        for (int x = 0; x < shown; ++x) {
            const int px = left + x;
            if (px < 0 || px >= kWidth) continue;
            const float sx = (x + 0.5f) * across - 0.5f;
            bool lit = false, below = false;
            float v = row(int(ylow), sx, lit);
            if (ypart > 0.0f) v = v * (1.0f - ypart) + row(int(ylow) + 1, sx, below) * ypart;
            // El degrade de las letras del menu: blanco lila arriba, dorado abajo.
            // MOD-HOOK: colores del texto (degrade, atenuado, caracter en edicion y su subrayado).
            const float fall = std::clamp((sy - 2.0f) / 17.0f, 0.0f, 1.0f);
            Color top{236, 226, 226, 1}, middle{232, 196, 160, 1}, low_color{190, 112, 52, 1};
            const float k = fall < 0.5f ? fall * 2.0f : fall * 2.0f - 1.0f;
            const Color &a = fall < 0.5f ? top : middle, &b = fall < 0.5f ? middle : low_color;
            Color c{a.r + (b.r - a.r) * k, a.g + (b.g - a.g) * k, a.b + (b.b - a.b) * k, 1.0f};
            if (label.tone == Tone::dim) c = {c.r * 0.55f, c.g * 0.55f, c.b * 0.6f, 1.0f};
            if (lit) c = {255, 255, 255, 1.0f};
            else if (bright >= 0) c = {c.r * 0.75f, c.g * 0.75f, c.b * 0.75f, 1.0f};
            const float core = std::clamp((v - 4.0f) / 11.0f, 0.0f, 1.0f), cover = std::clamp(v / 4.0f, 0.0f, 1.0f);
            over(out(px, py), {c.r * core, c.g * core, c.b * core, cover});
            if (lit && sy >= 20.0f && sy < 22.0f) out(px, py) = {240, 200, 140, 1.0f};  // subraya el caracter que se edita
        }
    }
}

}  // namespace online
