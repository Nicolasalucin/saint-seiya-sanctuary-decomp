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
constexpr std::uint32_t kPlaque = 97, kStage = 70, kDueling = 0, kStageTitle = 4, kArrow = 110;  // en CHARSELPARTS: "1P vs 2P", "Random", dos titulos y la flecha dorada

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
    if (ch == U'&') ch = U'+';
    else if (ch == U'_' || ch == U'\u00A0' || ch == U'|') ch = U' ';
    else if (ch == U'\u2019' || ch == U'\u2018' || ch == U'`') ch = U'\'';
    else if (ch == U'\u201C' || ch == U'\u201D') ch = U'"';
    else if (ch == U'\u2013') ch = U'-';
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

#include "online/serif.inc"
constexpr float kSerifBase = 37, kSerifTall = 26.5f;  // la fila donde se apoyan y las filas de una mayuscula

const SerifGlyph &serif(char32_t ch) {
    if (ch == U'\u00A0' || ch == U'_' || ch == U'|') ch = U' ';
    else if (ch == U'\u2019' || ch == U'\u2018' || ch == U'`') ch = U'\'';
    else if (ch == U'\u201C' || ch == U'\u201D' || ch == U'\u00AB' || ch == U'\u00BB') ch = U'"';
    else if (ch == U'\u2013') ch = U'-';
    const std::size_t at = kSerifOrder.find(ch);
    return kSerif[at == std::u32string_view::npos ? kSerifOrder.find(U'?') : at];
}
float serif_width(std::u32string_view words) {  // en columnas de la tabla
    float n = 0;
    for (const char32_t ch : words) n += static_cast<float>(serif(ch).next) / 8;
    return n;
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
    title_ = decode(parts, kDueling), letters_ = decode(parts, kStageTitle), arrow_ = decode(parts, kArrow);
    if (plaque.width != kWidth || plaque.height != kHeight || stage.width < 120 || stage.height < 56 || title_.width != 328 || title_.height != 32 ||
        letters_.width != 328 || letters_.height != 32 || stage.width != 288 || stage.height != 64 || arrow_.width != 24 || arrow_.height != 24)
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
    stage_ = stage, post_ = plaque;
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

std::vector<std::uint32_t> Art::strip(int width, int height, const Strip &what) const {
    Image out{width, height, std::vector<Color>(static_cast<std::size_t>(width) * static_cast<std::size_t>(height))};
    // MOD-HOOK: la franja, en pixeles del juego: el alto total, el del filo de piedra, el ancho de los postes, el alto de una mayuscula, el de una flecha y el de un boton.
    constexpr float kTall = 42, kEdge = 6, kPost = 7, kCapital = 16.5f, kPoint = 22, kButton = 20;
    // MOD-HOOK: de que lugar de las imagenes sale cada parte {columna, fila, ancho, alto}.
    struct Patch {
        const Image &from;
        int x, y, width, height;
    };
    const Patch stone{stage_, 6, 58, 276, 6}, bricks{stage_, 22, 23, 84, 27}, post{post_, 5, 12, 7, 38}, point{arrow_, 0, 0, 24, 24};
    const float wide = static_cast<float>(width), high = static_cast<float>(height), s = high / kTall, edge = kEdge * s, side = kPost * s;

    // Un punto entre cuatro pixeles de una parte; afuera se repite en espejo, para que no se note el corte.
    const auto sample = [](const Patch &p, float u, float v) {
        const auto mirror = [](int at, int n) { return at = (at % (2 * n) + 2 * n) % (2 * n), at < n ? at : 2 * n - 1 - at; };
        u -= 0.5f, v -= 0.5f;
        const int x = static_cast<int>(std::floor(u)), y = static_cast<int>(std::floor(v));
        const float across = u - static_cast<float>(x), down = v - static_cast<float>(y);
        Color c;
        for (int k = 0; k < 4; ++k) {
            const Color &from = p.from(p.x + mirror(x + (k & 1), p.width), p.y + mirror(y + (k >> 1), p.height));
            const float part = (k & 1 ? across : 1 - across) * (k >> 1 ? down : 1 - down) * from.a;
            c.r += from.r * part, c.g += from.g * part, c.b += from.b * part, c.a += part;
        }
        return c.a > 0 ? Color{c.r / c.a, c.g / c.a, c.b / c.a, c.a} : Color{};
    };
    for (int y = 0; y < height; ++y)
        for (int x = 0; x < width; ++x) {
            const float px = static_cast<float>(x) + 0.5f, py = static_cast<float>(y) + 0.5f, near = std::min(px, wide - px);  // near: al extremo mas cercano
            const float along = px < wide / 2 ? px / s : static_cast<float>(stone.width) - (wide - px) / s;                   // las puntas del filo son las suyas
            Color &c = out(x, y);
            if (py < edge) c = sample(stone, along, py / s);
            else if (py >= high - edge) c = sample(stone, along, (py - high + edge) / s);
            else if (near < side) c = sample(post, near / s, (py - edge) / s);
            else {
                c = sample(bricks, (px - side) / s, (py - edge) / s);
                const float in = std::min({near - side, py - edge, high - edge - py}) / s, shade = in < 4 ? 0.4f + 0.15f * in : 1.0f;  // la sombra del marco
                c.r *= shade, c.g *= shade, c.b *= shade;
            }
            c.a = 1;
        }

    // ---- las letras: una sombra que las despega del fondo y, encima, el degrade del cartel, mas claro del lado de la luz
    struct Ink {
        Color top, middle, bottom;
        float shadow = 0.9f;
    };
    // MOD-HOOK: los colores de las letras, arriba, en el medio y abajo: el titulo, el numero de pista y la letra de un boton.
    constexpr Ink kGold{{255, 251, 238, 1}, {250, 216, 170, 1}, {204, 128, 56, 1}}, kSilver{{214, 218, 222, 1}, {172, 180, 188, 1}, {126, 136, 146, 1}}, kDark{{20, 22, 28, 1}, {20, 22, 28, 1}, {34, 38, 46, 1}, 0};
    const auto words_in = [&](std::u32string words, float left, float right, float base, float size, Align align, const Ink &ink) {
        const float down = size / kSerifTall, room = right - left;
        if (words.empty() || room <= 0) return;
        const float across = std::clamp(room / std::max(1.0f, serif_width(words) * down), 0.75f, 1.0f) * down;  // lo que no entra se angosta un poco
        if (serif_width(words) * across > room) {                                                               // y si no alcanza, se corta
            while (!words.empty() && (words.back() == U' ' || serif_width(words + U"…") * across > room)) words.pop_back();
            words += U'…';
        }
        const float total = serif_width(words) * across;
        float at = align == Align::left ? left : align == Align::right ? right - total : left + (room - total) / 2;
        // Cuanto tapa la tinta cada pixel, en un recuadro con un margen para la sombra.
        const int reach = std::max(1, static_cast<int>(std::lround(size * 0.075f))), margin = 2 * reach + 2;
        const int x0 = static_cast<int>(std::floor(at)) - margin, y0 = static_cast<int>(std::floor(base - kSerifBase * down)) - margin;
        const int w = static_cast<int>(std::ceil(total)) + 2 * margin + 4, h = static_cast<int>(std::ceil(static_cast<float>(kSerifHigh) * down)) + 2 * margin;
        std::vector<float> cover(static_cast<std::size_t>(w) * static_cast<std::size_t>(h)), dark(cover.size());
        const auto of = [w, h](const std::vector<float> &from, int x, int y) { return x < 0 || y < 0 || x >= w || y >= h ? 0.0f : from[static_cast<std::size_t>(y) * static_cast<std::size_t>(w) + static_cast<std::size_t>(x)]; };
        const int fine = std::clamp(static_cast<int>(std::ceil(1.5f / across)), 1, 4);  // puntos por lado de cada pixel
        for (const char32_t ch : words) {
            const SerifGlyph &g = serif(ch);
            std::vector<std::uint8_t> dots;
            for (std::size_t i = g.at; dots.size() < std::size_t{g.width} * kSerifHigh; ++i) {
                const int n = kSerifInk[i] - (kSerifInk[i] < 92 ? 35 : 36);
                dots.insert(dots.end(), static_cast<std::size_t>((n & 7) + 1), static_cast<std::uint8_t>(n >> 3));
            }
            const auto dot = [&](int x, int y) { return x < 0 || y < 0 || x >= g.width || y >= kSerifHigh ? 0.0f : static_cast<float>(dots[static_cast<std::size_t>(y) * g.width + static_cast<std::size_t>(x)]); };
            const float gx = at + static_cast<float>(g.left) * across, gy = base - kSerifBase * down;
            for (int y = 0; g.width && y < h; ++y)
                for (int x = std::max(0, static_cast<int>(gx) - x0 - 1); x < std::min(w, static_cast<int>(gx + static_cast<float>(g.width) * across) - x0 + 2); ++x) {
                    float sum = 0;
                    for (int k = 0; k < fine * fine; ++k) {
                        const float u = (static_cast<float>(x0 + x) + (static_cast<float>(k % fine) + 0.5f) / static_cast<float>(fine) - gx) / across - 0.5f;
                        const float v = (static_cast<float>(y0 + y) + (static_cast<float>(k / fine) + 0.5f) / static_cast<float>(fine) - gy) / down - 0.5f;
                        const int ux = static_cast<int>(std::floor(u)), vy = static_cast<int>(std::floor(v));
                        const float a = u - static_cast<float>(ux), b = v - static_cast<float>(vy);
                        sum += (dot(ux, vy) * (1 - a) + dot(ux + 1, vy) * a) * (1 - b) + (dot(ux, vy + 1) * (1 - a) + dot(ux + 1, vy + 1) * a) * b;
                    }
                    float &c = cover[static_cast<std::size_t>(y) * static_cast<std::size_t>(w) + static_cast<std::size_t>(x)];
                    c = std::min(1.0f, c + sum / static_cast<float>(7 * fine * fine));
                }
            at += static_cast<float>(g.next) / 8 * across;
        }
        for (int y = 0; y < h; ++y)
            for (int x = 0; x < w; ++x) {
                float most = 0;
                for (int k = -reach; k <= reach; ++k)
                    for (int j = -reach; j <= reach; ++j)
                        if (j * j + k * k <= reach * reach + 1) most = std::max(most, of(cover, x + j - reach / 2, y + k - (reach + 1) / 2));
                dark[static_cast<std::size_t>(y) * static_cast<std::size_t>(w) + static_cast<std::size_t>(x)] = most;
            }
        for (int y = std::max(0, -y0); y < h && y0 + y < height; ++y)
            for (int x = std::max(0, -x0); x < w && x0 + x < width; ++x) {
                Color &under = out(x0 + x, y0 + y);
                if (const float d = of(dark, x, y) * ink.shadow; d > 0) over(under, {0, 0, 0, d});
                const float c = of(cover, x, y);
                if (c <= 0) continue;
                const float fall = std::clamp((static_cast<float>(y0 + y) + 0.5f - base + size) / size, 0.0f, 1.0f) * 2, light = of(cover, x + 1, y) - of(cover, x - 1, y);  // light: 1 en el borde izquierdo
                const Color &from = fall < 1 ? ink.top : ink.middle, &to = fall < 1 ? ink.middle : ink.bottom;
                const float k = fall < 1 ? fall : fall - 1;
                const auto mix = [&](float p, float q) { return std::clamp((p + (q - p) * k) * (1 + (ink.shadow > 0 ? 0.22f : 0.0f) * light), 0.0f, 255.0f); };
                over(under, {mix(from.r, to.r), mix(from.g, to.g), mix(from.b, to.b), c});
            }
    };

    // ---- lo que lleva: [boton] flecha | titulo | lugar | flecha [boton]
    const float middle = high / 2, base = middle + kCapital * s * 0.5f, gap = 6 * s;
    float left = side + gap, right = wide - side - gap;
    const auto button = [&](const std::string &name, bool first) {
        if (name.empty()) return;
        const std::u32string words = decode_utf8(name);
        const float tall = kButton * s, size = tall * 0.56f, w = std::max(tall, serif_width(words) * size / kSerifTall + tall * 0.6f), x0 = first ? left : right - w, y0 = middle - tall / 2, round = 4 * s;
        for (int y = static_cast<int>(y0) - 1; y < static_cast<int>(y0 + tall) + 2; ++y)
            for (int x = static_cast<int>(x0) - 1; x < static_cast<int>(x0 + w) + 2; ++x) {
                if (x < 0 || y < 0 || x >= width || y >= height) continue;
                const float px = static_cast<float>(x) + 0.5f, py = static_cast<float>(y) + 0.5f;
                const float dx = std::max(std::abs(px - x0 - w / 2) - w / 2 + round, 0.0f), dy = std::max(std::abs(py - middle) - tall / 2 + round, 0.0f), out_by = std::hypot(dx, dy) - round;
                const float cover = std::clamp(0.5f - out_by, 0.0f, 1.0f), rim = std::clamp((out_by + 1.6f * s) / s + 0.5f, 0.0f, 1.0f), fall = (py - y0) / tall;
                if (cover <= 0) continue;
                const float gray = 232 - 96 * fall;  // plateado, mas claro arriba, con el borde negro
                over(out(x, y), {gray * (1 - rim), (gray + 3) * (1 - rim), (gray + 7) * (1 - rim), cover});
            }
        words_in(words, x0, x0 + w, middle + size * 0.5f, size, Align::center, kDark);
        (first ? left : right) += first ? w + gap : -w - gap;
    };
    const auto arrow = [&](bool first) {
        const float size = kPoint * s * 24 / 22, x0 = first ? left - size * 0.08f : right - size * 0.92f, y0 = middle - size / 2;
        for (int y = std::max(0, static_cast<int>(y0)); y < std::min(height, static_cast<int>(y0 + size) + 1); ++y)
            for (int x = std::max(0, static_cast<int>(x0)); x < std::min(width, static_cast<int>(x0 + size) + 1); ++x) {
                const float u = (static_cast<float>(x) + 0.5f - x0) / size * 24, v = (static_cast<float>(y) + 0.5f - y0) / size * 24;
                if (u > 0 && u < 24 && v > 0 && v < 24) over(out(x, y), sample(point, first ? u : 24 - u, v));
            }
        (first ? left : right) += (first ? 1.0f : -1.0f) * (size * 0.72f + gap);
    };
    button(what.left, true), button(what.right, false);
    if (what.arrows) arrow(true), arrow(false);
    if (!what.place.empty()) {
        const std::u32string place = decode_utf8(what.place);
        const float size = kCapital * 0.72f * s, w = std::max(serif_width(place), serif_width(U"000/000") * 0.8f) * size / kSerifTall;
        words_in(place, right - w, right, middle + size * 0.5f, size, Align::right, kSilver);
        right -= w + gap;
    }
    // El titulo va en el medio de la franja; si es largo, en el medio de lo que queda.
    const std::u32string title = decode_utf8(what.title);
    const float need = serif_width(title) * kCapital * s / kSerifTall, half = std::min(wide / 2 - left, right - wide / 2);
    if (need <= 2 * half) left = wide / 2 - half, right = wide / 2 + half;
    words_in(title, left, right, base, kCapital * s, Align::center, kGold);

    std::vector<std::uint32_t> rgba(out.at.size());
    for (std::size_t i = 0; i < rgba.size(); ++i) {
        const auto byte = [](float v) { return static_cast<std::uint32_t>(std::lround(std::clamp(v, 0.0f, 255.0f))); };
        const Color &p = out.at[i];
        rgba[i] = byte(p.r) | byte(p.g) << 8 | byte(p.b) << 16 | byte(p.a * 255.0f) << 24;
    }
    return rgba;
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
    const float scale = std::clamp(label.scale, 0.25f, 4.0f);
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
        if (py < 0 || py >= out.height) continue;
        const float sy = (oy + 0.5f) * down - 0.5f, ylow = std::floor(sy), ypart = sy - ylow;
        for (int x = 0; x < shown; ++x) {
            const int px = left + x;
            if (px < 0 || px >= out.width) continue;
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
