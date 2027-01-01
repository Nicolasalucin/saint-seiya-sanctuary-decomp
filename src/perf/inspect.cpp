#include "perf/inspect.hpp"

#include <algorithm>
#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <map>
#include <set>
#include <unordered_map>
#include <unordered_set>

namespace perf {

namespace {

// gs/queue.hpp y gs/gif.cpp del motor
constexpr std::uint32_t kGif = 1;
constexpr std::uint32_t kEndPacket = 0x100, kMesh = 0x400;
constexpr const char *kMessages[] = {"?", "gif", "corte del GIF", "reinicio", "reinicio GIF", "cuadro", "presenta", "lectura", "vif", "vif", "reinicio VU", "estado", "espera", "lectura", "gif libre", "lectura", "vif", "lectura", "marca"};

std::string text(const char *format, ...) {
    char line[512];
    va_list args;
    va_start(args, format);
    std::vsnprintf(line, sizeof line, format, args);
    va_end(args);
    return line;
}

template <typename T>
T load(const std::uint8_t *p) {
    T v;
    std::memcpy(&v, p, sizeof v);
    return v;
}

std::uint32_t bits(std::uint64_t v, unsigned from, unsigned count) { return static_cast<std::uint32_t>(v >> from & ((1ull << count) - 1)); }

// Los registros que una entrada PACKED o REGLIST nombra con 4 bits; 0xFF los que no escriben nada
constexpr std::uint8_t kNamed[16] = {0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0xFF, 0x0C, 0x0D, 0xFF, 0xFF};

struct Name {
    std::uint8_t address;
    const char *name;
};
constexpr Name kNames[] = {{0x00, "PRIM"},     {0x01, "RGBAQ"},    {0x02, "ST"},         {0x03, "UV"},        {0x04, "XYZF2"},     {0x05, "XYZ2"},      {0x06, "TEX0_1"},    {0x07, "TEX0_2"},    {0x08, "CLAMP_1"}, {0x09, "CLAMP_2"},
                           {0x0A, "FOG"},      {0x0C, "XYZF3"},    {0x0D, "XYZ3"},       {0x14, "TEX1_1"},    {0x15, "TEX1_2"},    {0x16, "TEX2_1"},    {0x17, "TEX2_2"},    {0x18, "XYOFFSET_1"}, {0x19, "XYOFFSET_2"}, {0x1A, "PRMODECONT"},
                           {0x1B, "PRMODE"},   {0x1C, "TEXCLUT"},  {0x22, "SCANMSK"},    {0x34, "MIPTBP1_1"}, {0x35, "MIPTBP1_2"}, {0x36, "MIPTBP2_1"}, {0x37, "MIPTBP2_2"}, {0x3B, "TEXA"},      {0x3D, "FOGCOL"},  {0x3F, "TEXFLUSH"},
                           {0x40, "SCISSOR_1"}, {0x41, "SCISSOR_2"}, {0x42, "ALPHA_1"},  {0x43, "ALPHA_2"},   {0x44, "DIMX"},      {0x45, "DTHE"},      {0x46, "COLCLAMP"},  {0x47, "TEST_1"},    {0x48, "TEST_2"},  {0x49, "PABE"},
                           {0x4A, "FBA_1"},    {0x4B, "FBA_2"},    {0x4C, "FRAME_1"},    {0x4D, "FRAME_2"},   {0x4E, "ZBUF_1"},    {0x4F, "ZBUF_2"},    {0x50, "BITBLTBUF"}, {0x51, "TRXPOS"},    {0x52, "TRXREG"},  {0x53, "TRXDIR"},
                           {0x54, "HWREG"},    {0x60, "SIGNAL"},   {0x61, "FINISH"},     {0x62, "LABEL"}};

std::string target_text(const Row &r) {
    if (!r.vertices) return r.image_bytes ? text("-> %04X %s", bits(r.bitbltbuf, 32, 14), format_name(bits(r.bitbltbuf, 56, 6))) : "-";
    return text("%04X %s", bits(r.frame, 0, 9) * 32, format_name(bits(r.frame, 24, 6)));
}
std::string texture_text(const Row &r) {
    if (!r.vertices && r.image_bytes) return text("%ux%u", bits(r.trxreg, 0, 12), bits(r.trxreg, 32, 12));
    if (!r.vertices || !r.textured) return "-";
    return text("%04X %s %ux%u", bits(r.tex0, 0, 14), format_name(bits(r.tex0, 20, 6)), 1u << std::min(bits(r.tex0, 26, 4), 10u), 1u << std::min(bits(r.tex0, 30, 4), 10u));
}
bool indexed(std::uint32_t psm) { return psm == 0x13 || psm == 0x14 || psm == 0x1B || psm == 0x24 || psm == 0x2C; }
std::string palette_text(const Row &r) { return r.vertices && r.textured && indexed(bits(r.tex0, 20, 6)) ? text("%04X/%u", bits(r.tex0, 37, 14), bits(r.tex0, 56, 5)) : "-"; }

const tf::Provenance &from_of(const tf::Trace &t, std::uint32_t message) {
    static const tf::Provenance none{};
    return message < t.provenance.size() ? t.provenance[message] : none;
}

// Suma por clave y saca las de más peso.
struct Tally {
    struct Line {
        std::uint64_t count = 0, bytes = 0;
        std::map<std::string, std::uint64_t> notes;
    };
    std::map<std::string, Line> lines;
    std::uint64_t count = 0, bytes = 0;
    void add(const std::string &key, std::uint64_t n, const std::string &note) {
        Line &l = lines[key];
        ++l.count, ++count, l.bytes += n, bytes += n;
        if (!note.empty()) ++l.notes[note];
    }
    std::string table(const char *title, std::size_t top, double pictures) const {
        std::vector<std::pair<std::string, const Line *>> order;
        for (const auto &[key, l] : lines) order.emplace_back(key, &l);
        std::stable_sort(order.begin(), order.end(), [this](const auto &a, const auto &b) { return bytes ? a.second->bytes > b.second->bytes : a.second->count > b.second->count; });
        std::string out = text("  por %s (%zu distintos)\n", title, order.size());
        for (std::size_t i = 0; i < order.size() && i < top; ++i) {
            const Line &l = *order[i].second;
            out += text("    %-18s %7.2f por imagen %5.1f %%", order[i].first.c_str(), static_cast<double>(l.count) / pictures,
                        100.0 * (bytes ? static_cast<double>(l.bytes) / static_cast<double>(bytes) : static_cast<double>(l.count) / static_cast<double>(count)));
            if (bytes) out += text(" %8.1f KB", static_cast<double>(l.bytes) / pictures / 1024.0);
            std::vector<std::pair<std::string, std::uint64_t>> notes(l.notes.begin(), l.notes.end());
            std::stable_sort(notes.begin(), notes.end(), [](const auto &a, const auto &b) { return a.second > b.second; });
            for (std::size_t k = 0; k < notes.size() && k < 2; ++k) out += (k ? ", " : "  ") + notes[k].first;
            if (notes.size() > 2) out += text(" y %zu mas", notes.size() - 2);
            out += "\n";
        }
        return out;
    }
};

std::string program_name(std::uint64_t hash) { return hash ? text("%016llX", static_cast<unsigned long long>(hash)) : "0"; }

// user: el programa del primer dibujo que viene después. Lo que manda la cadena DMA derecho al GS lleva vu1_hash 0: así se ve para quién era.
struct Three {
    Tally caller, program, user, source;
    void add(const tf::Provenance &p, std::uint64_t next_program, std::uint64_t bytes, const std::string &note) {
        caller.add(text("%08X", p.ee_caller_pc), bytes, "");
        program.add(program_name(p.vu1_hash), bytes, "");
        user.add(program_name(next_program), bytes, "");
        source.add(text("%08X", p.src_addr), bytes, note);
    }
    std::string tables(std::size_t top, double pictures) const {
        if (!caller.count) return "  ninguna\n";
        return caller.table("ee_caller_pc", top, pictures) + program.table("vu1_hash", top, pictures) + user.table("vu1_hash del dibujo que sigue", top, pictures) + source.table("src_addr", top, pictures);
    }
};

// La imagen de la traza que se pide: su número en la consola o su lugar en la traza.
bool find_picture(const tf::Trace &t, std::uint32_t frame, std::size_t &picture, std::string &why) {
    for (std::size_t i = 0; i < t.pictures.size(); ++i)
        if (from_of(t, t.events[t.pictures[i] - 1].number).frame == frame && !t.provenance.empty()) return picture = i, true;
    if (frame < t.pictures.size()) return picture = frame, true;
    why = text("el cuadro %u no esta en la traza: tiene %zu imagenes", frame, t.pictures.size());
    if (!t.provenance.empty()) why += text(", de la %u a la %u", t.provenance.front().frame, t.provenance.back().frame);
    return false;
}

}  // namespace

const char *register_name(std::uint8_t address) {
    for (const Name &n : kNames)
        if (n.address == address) return n.name;
    return "?";
}

const char *format_name(std::uint32_t psm) {
    switch (psm) {
    case 0x00: return "CT32";
    case 0x01: return "CT24";
    case 0x02: return "CT16";
    case 0x0A: return "CT16S";
    case 0x13: return "T8";
    case 0x14: return "T4";
    case 0x1B: return "T8H";
    case 0x24: return "T4HL";
    case 0x2C: return "T4HH";
    case 0x30: return "Z32";
    case 0x31: return "Z24";
    case 0x32: return "Z16";
    case 0x3A: return "Z16S";
    default: return "?";
    }
}

std::string register_fields(std::uint8_t a, std::uint64_t v) {
    switch (a) {
    case 0x00: return text("PRIM %u TME %u FGE %u ABE %u AA1 %u FST %u CTXT %u", bits(v, 0, 3), bits(v, 4, 1), bits(v, 5, 1), bits(v, 6, 1), bits(v, 7, 1), bits(v, 8, 1), bits(v, 9, 1));
    case 0x06: case 0x07:
        return text("TBP %04X TBW %u PSM %s %ux%u TCC %u TFX %u CBP %04X CPSM %s CSM %u CSA %u CLD %u", bits(v, 0, 14), bits(v, 14, 6), format_name(bits(v, 20, 6)), 1u << std::min(bits(v, 26, 4), 10u), 1u << std::min(bits(v, 30, 4), 10u),
                    bits(v, 34, 1), bits(v, 35, 2), bits(v, 37, 14), format_name(bits(v, 51, 4)), bits(v, 55, 1), bits(v, 56, 5), bits(v, 61, 3));
    case 0x16: case 0x17: return text("PSM %s CBP %04X CPSM %s CSM %u CSA %u CLD %u", format_name(bits(v, 20, 6)), bits(v, 37, 14), format_name(bits(v, 51, 4)), bits(v, 55, 1), bits(v, 56, 5), bits(v, 61, 3));
    case 0x40: case 0x41: return text("X %u-%u Y %u-%u", bits(v, 0, 11), bits(v, 16, 11), bits(v, 32, 11), bits(v, 48, 11));
    case 0x42: case 0x43: return text("A %u B %u C %u D %u FIX %u", bits(v, 0, 2), bits(v, 2, 2), bits(v, 4, 2), bits(v, 6, 2), bits(v, 32, 8));
    case 0x47: case 0x48: return text("ATE %u ATST %u AREF %u AFAIL %u DATE %u DATM %u ZTE %u ZTST %u", bits(v, 0, 1), bits(v, 1, 3), bits(v, 4, 8), bits(v, 12, 2), bits(v, 14, 1), bits(v, 15, 1), bits(v, 16, 1), bits(v, 17, 2));
    case 0x4C: case 0x4D: return text("FBP %04X FBW %u PSM %s FBMSK %08X", bits(v, 0, 9) * 32, bits(v, 16, 6), format_name(bits(v, 24, 6)), bits(v, 32, 32));
    case 0x4E: case 0x4F: return text("ZBP %04X PSM %s ZMSK %u", bits(v, 0, 9) * 32, format_name(bits(v, 24, 4) | 0x30u), bits(v, 32, 1));
    case 0x50: return text("SBP %04X SBW %u SPSM %s DBP %04X DBW %u DPSM %s", bits(v, 0, 14), bits(v, 16, 6), format_name(bits(v, 24, 6)), bits(v, 32, 14), bits(v, 48, 6), format_name(bits(v, 56, 6)));
    case 0x51: return text("desde %u,%u hasta %u,%u DIR %u", bits(v, 0, 11), bits(v, 16, 11), bits(v, 32, 11), bits(v, 48, 11), bits(v, 59, 2));
    case 0x52: return text("%ux%u", bits(v, 0, 12), bits(v, 32, 12));
    case 0x53: return bits(v, 0, 2) == 0 ? "de la memoria al GS" : bits(v, 0, 2) == 1 ? "del GS a la memoria" : bits(v, 0, 2) == 2 ? "del GS al GS" : "nada";
    default: return "";
    }
}

void Reader::write(std::uint8_t address, std::uint64_t value, bool draws, Row &row, std::vector<Write> *writes) {
    const std::uint8_t a = address & 0x7F;
    if (writes && writes->size() < 4096) writes->push_back({a, value});
    if (a == 0x16 || a == 0x17) {  // TEX2 cambia el formato y la paleta de TEX0
        constexpr std::uint64_t kMask = 0x3Full << 20 | ~0ull << 37;
        regs_[a - 0x10] = (regs_[a - 0x10] & ~kMask) | (value & kMask);
    }
    regs_[a] = value;
    if ((a == 0x06 || a == 0x07 || a == 0x16 || a == 0x17) && value >> 61) ++row.palettes;
    if (a == 0x53) row.bitbltbuf = regs_[0x50], row.trxreg = regs_[0x52];
    if ((a == 0x04 || a == 0x05) && draws) {
        const std::uint64_t prim = regs_[0x1A] & 1 ? regs_[0x00] : (regs_[0x00] & 7) | (regs_[0x1B] & ~7ull);
        const unsigned context = prim >> 9 & 1;
        ++row.vertices, row.frame = regs_[0x4C + context], row.tex0 = regs_[0x06 + context], row.textured = prim >> 4 & 1;
    }
}

void Reader::packet(Path &p, const std::uint8_t *data, std::uint32_t qwc, Row &row, std::vector<Write> *writes) {
    for (std::uint32_t i = 0; i < qwc;) {
        const std::uint8_t *q = data + std::size_t{i} * 16;
        if (!p.active) {
            const auto low = load<std::uint64_t>(q);
            p.names = load<std::uint64_t>(q + 8);
            p.loops = bits(low, 0, 15), p.format = std::min(bits(low, 58, 2), 2u), p.regs = bits(low, 60, 4) ? bits(low, 60, 4) : 16, p.at = 0;
            p.active = p.loops != 0;
            if (p.format == 0 && low >> 46 & 1 && p.active) write(0x00, bits(low, 47, 11), false, row, writes);
            ++i;
            continue;
        }
        if (p.format == 2) {
            const std::uint32_t n = std::min(p.loops - p.at, qwc - i);
            if (!row.image_bytes) row.bitbltbuf = regs_[0x50], row.trxreg = regs_[0x52];
            row.image_bytes += n * 16, p.at += n, i += n;
            p.active = p.at < p.loops;
            continue;
        }
        const std::uint32_t total = p.loops * p.regs;
        if (p.format == 1) {
            for (int half = 0; half < 2 && p.at < total; ++half, ++p.at) {
                const std::uint8_t name = kNamed[p.names >> (p.at % p.regs * 4) & 15];
                if (name != 0xFF) write(name, load<std::uint64_t>(q + half * 8), true, row, writes);
            }
        } else {
            const unsigned code = p.names >> (p.at++ % p.regs * 4) & 15;
            const auto low = load<std::uint64_t>(q), high = load<std::uint64_t>(q + 8);
            if (code == 14) write(static_cast<std::uint8_t>(high), low, true, row, writes);
            else if (code == 0) write(0x00, low & 0x7FF, false, row, writes);
            else if (code == 1) write(0x01, (low & 0xFF) | (low >> 32 & 0xFF) << 8 | (high & 0xFF) << 16 | (high >> 32 & 0xFF) << 24, false, row, writes);
            else if (code == 4) write(high >> 47 & 1 ? 0x0C : 0x04, (low & 0xFFFF) | (low >> 32 & 0xFFFF) << 16 | (high >> 4 & 0xFFFFFF) << 32 | (high >> 36 & 0xFF) << 56, true, row, writes);
            else if (code == 5) write(high >> 47 & 1 ? 0x0D : 0x05, (low & 0xFFFF) | (low >> 32 & 0xFFFF) << 16 | (high & 0xFFFFFFFF) << 32, true, row, writes);
            else if (code == 3) write(0x03, (low & 0x3FFF) | (low >> 32 & 0x3FFF) << 16, false, row, writes);
            else if (kNamed[code] != 0xFF) write(kNamed[code], low, true, row, writes);
        }
        ++i;
        p.active = p.at < total;
    }
}

Row Reader::next(std::uint32_t event, std::vector<Write> *writes) {
    const tf::Event &e = trace_.events[event];
    Row r;
    r.event = event;
    if (e.kind == tf::Event::Slot) return r.kind = "marca", r;
    if (e.type != kGif) return r.kind = e.type < std::size(kMessages) ? kMessages[e.type] : "?", r;
    const std::uint8_t *data = trace_.data.data() + e.at;
    if (e.arg0 & kEndPacket) return paths_[e.arg0 & 3].active = false, r.kind = "corte del GIF", r;
    if (e.arg0 & kMesh) {  // el motor ya armó la tira: el tag, los vértices y un byte por vértice (1: cierra un triángulo)
        if (e.bytes >= 16) write(0x00, load<std::uint64_t>(data) >> 47 & 0x7FF, false, r, writes);
        const std::uint64_t prim = regs_[0x00];
        const unsigned context = prim >> 9 & 1;
        r.kind = "malla", r.vertices = e.arg1, r.frame = regs_[0x4C + context], r.tex0 = regs_[0x06 + context], r.textured = prim >> 4 & 1;
        return r;
    }
    packet(paths_[e.arg0 & 3], data, std::min(e.arg1, e.bytes / 16), r, writes);
    r.kind = r.vertices ? "dibujo" : r.image_bytes ? "subida" : r.palettes ? "paleta" : "registros";
    return r;
}

std::string summary(const tf::Trace &t, const std::vector<tf::Seen> &seen, const StepName &step_name, std::uint32_t draw_step, std::size_t top) {
    std::string out;
    if (t.provenance.empty()) out += "esta traza es de la version 1: no dice quien pidio cada cosa\n";
    // La primera imagen sólo llena lo ya visto: no se cuenta.
    // Tampoco los cuadros en los que el juego no dibuja nada: una pelea hace una imagen cada dos, y en
    // el otro cuadro a veces manda sólo unos registros.
    std::vector<std::uint32_t> picture_of;       // por mensaje: la imagen, desde 0
    std::vector<std::uint64_t> next_program;     // por mensaje: el del primer dibujo desde ahí
    std::uint32_t drawn_pictures = 0;
    {
        Reader reader(t);
        std::vector<std::uint32_t> waiting;
        for (std::uint32_t i = 0, e = 0; i < t.pictures.size(); ++i) {
            bool draws = false;
            for (; e < t.pictures[i]; ++e) {
                const Row r = reader.next(e);
                if (t.events[e].kind != tf::Event::Message) continue;
                picture_of.push_back(drawn_pictures), next_program.push_back(0);
                waiting.push_back(t.events[e].number);
                if (!r.vertices) continue;
                draws = true;
                for (const std::uint32_t w : waiting) next_program[w] = from_of(t, t.events[e].number).vu1_hash;
                waiting.clear();
            }
            drawn_pictures += draws;
        }
    }
    if (drawn_pictures < 2) return "la traza tiene una sola imagen dibujada: no hay contra que comparar\n";
    const double pictures = static_cast<double>(drawn_pictures - 1);
    const auto user = [&](std::uint32_t message) { return message < next_program.size() ? next_program[message] : 0; };
    const auto picture = [&](std::uint32_t message) { return message < picture_of.size() ? picture_of[message] : 0u; };

    Three uploads, small, palettes, cuts;
    std::unordered_set<std::uint64_t> content;
    std::set<std::pair<std::uint64_t, std::uint64_t>> loaded;
    std::uint64_t upload_bytes = 0, upload_count = 0, small_count = 0, palette_count = 0, palette_distinct = 0, palette_next = 0, passes = 0, first = 0, back = 0;
    std::pair<std::uint64_t, std::uint64_t> last_palette{~0ull, ~0ull};
    std::uint32_t palette_picture = 0, step_picture = 0;
    std::set<std::uint64_t> drawn;
    std::uint64_t target = 0;
    std::vector<const tf::Seen *> between;
    Tally causes, by_palette;
    for (const tf::Seen &s : seen) {
        const std::uint32_t at = picture(s.event);
        const tf::Provenance &p = from_of(t, s.event);
        if (s.kind == tf::Seen::Upload) {
            const std::uint32_t w = s.step & 0xFFFF, h = s.step >> 16;
            const bool repeated = !content.insert(s.data ^ (std::uint64_t{s.step} * 0x9E3779B97F4A7C15ull)).second;
            if (!at) continue;
            const bool one_palette = w * h <= 256;
            (one_palette ? small_count : upload_count) += 1;
            if (!one_palette) upload_bytes += s.bytes;
            if (repeated) (one_palette ? small : uploads).add(p, user(s.event), s.bytes, text("%ux%u %s en %04X", w, h, format_name(bits(s.place, 20, 6)), bits(s.place, 0, 14)));
        } else if (s.kind == tf::Seen::Palette) {
            if (at != palette_picture) palette_picture = at, loaded.clear();
            const std::pair<std::uint64_t, std::uint64_t> id{s.place >> 37, s.data};
            const bool fresh = loaded.insert(id).second, next = id == last_palette;
            last_palette = id;
            if (!at) continue;
            ++palette_count, palette_distinct += fresh, palette_next += next;
            const std::string which = text("%04X/%u", bits(s.place, 37, 14), bits(s.place, 56, 5));
            if (!fresh) palettes.add(p, user(s.event), 0, which), by_palette.add(which, 0, "");
        } else {
            if (at != step_picture) step_picture = at, drawn.clear(), target = 0, between.clear();
            if (s.step != draw_step) {
                between.push_back(&s);
                continue;
            }
            if (at) {
                ++passes;
                if (drawn.insert(s.place).second) ++first;
                else if (s.place != target) ++back;
                else {
                    std::set<std::string> what;
                    for (const tf::Seen *b : between) what.insert(step_name(b->step));
                    std::string cause;
                    for (const std::string &w : what) cause += (cause.empty() ? "" : "+") + w;
                    if (cause.empty()) cause = "otra textura de origen";
                    causes.add(cause, 0, "");
                    // Lo primero que obligó a cerrar el pase; un envío a la placa sólo si no hay otra cosa.
                    const auto real = std::find_if(between.begin(), between.end(), [&](const tf::Seen *b) { return std::strcmp(step_name(b->step), "submit") != 0; });
                    const std::uint32_t by = between.empty() ? s.event : (real == between.end() ? between.front() : *real)->event;
                    cuts.add(from_of(t, by), user(by), 0, cause);
                }
            }
            target = s.place, between.clear();
        }
    }
    out += text("%u imagenes medidas (la primera solo sirve de referencia), en %zu cuadros de la consola\n", drawn_pictures - 1, t.pictures.size());
    const auto share = [](std::uint64_t a, std::uint64_t b) { return b ? 100.0 * static_cast<double>(a) / static_cast<double>(b) : 0.0; };
    out += text("\n1. Texturas que ya se habian subido iguales: %.2f de %.2f por imagen, %.2f %% de los bytes (%.1f KB por imagen)\n", static_cast<double>(uploads.caller.count) / pictures, static_cast<double>(upload_count) / pictures,
                share(uploads.caller.bytes, upload_bytes), static_cast<double>(uploads.caller.bytes) / pictures / 1024.0);
    out += uploads.tables(top, pictures);
    out += text("\n   Paletas subidas iguales: %.2f de %.2f por imagen\n", static_cast<double>(small.caller.count) / pictures, static_cast<double>(small_count) / pictures);
    out += small.tables(top / 2, pictures);
    out += text("\n2. Cargas de paleta: %.2f por imagen, %.2f distintas, %.2f iguales a la anterior. Las repetidas:\n", static_cast<double>(palette_count) / pictures, static_cast<double>(palette_distinct) / pictures,
                static_cast<double>(palette_next) / pictures);
    if (by_palette.count) out += by_palette.table("paleta (CBP/CSA)", top, pictures);
    out += palettes.tables(top, pictures);
    out += text("\n3. Pases de dibujo: %.2f por imagen; %.2f abren una imagen, %.2f vuelven de otra y %.2f siguen en la misma. Estos ultimos:\n", static_cast<double>(passes) / pictures, static_cast<double>(first) / pictures,
                static_cast<double>(back) / pictures, static_cast<double>(cuts.caller.count) / pictures);
    if (causes.count) out += causes.table("lo que hay en medio", top, pictures);
    out += cuts.tables(top, pictures);
    return out;
}

std::string frame_list(const tf::Trace &t, std::uint32_t frame, std::string &why) {
    std::size_t picture = 0;
    if (!find_picture(t, frame, picture, why)) return "";
    const std::uint32_t from = picture ? t.pictures[picture - 1] : 0, to = t.pictures[picture];
    Reader reader(t);
    for (std::uint32_t i = 0; i < from; ++i) reader.next(i);
    struct Line {
        Row row;
        std::string rest, origin;  // rest: todo menos el número y las cuentas
        std::uint32_t first = 0, last = 0, times = 0;
        std::string source;
        bool one_source = true;
    };
    std::vector<Line> lines;
    std::uint32_t vertices = 0, image_bytes = 0, palettes = 0, messages = 0;
    const std::uint32_t base = t.events[from].number;
    for (std::uint32_t i = from; i < to; ++i) {
        const Row r = reader.next(i);
        if (t.events[i].kind == tf::Event::Slot) continue;
        const tf::Provenance &p = from_of(t, t.events[i].number);
        const std::uint32_t seq = t.events[i].number - base;
        ++messages, vertices += r.vertices, image_bytes += r.image_bytes, palettes += r.palettes;
        const std::string origin = text("%08X %016llX", p.ee_caller_pc, static_cast<unsigned long long>(p.vu1_hash));
        const std::string rest = text("%-10s %-13s %-18s %-8s ", r.kind.c_str(), target_text(r).c_str(), texture_text(r).c_str(), palette_text(r).c_str()) + origin;
        const std::string source = text("%08X", p.src_addr);
        if (r.kind == "registros" && !lines.empty() && lines.back().row.kind != "cuadro" && lines.back().origin == origin) {  // va con el dibujo o la paleta de antes
            lines.back().last = seq, ++lines.back().times;
            continue;
        }
        if (!lines.empty() && lines.back().rest == rest) {
            Line &l = lines.back();
            l.last = seq, ++l.times, l.row.vertices += r.vertices, l.row.image_bytes += r.image_bytes, l.row.palettes += r.palettes, l.one_source &= l.source == source;
        } else {
            lines.push_back({r, rest, origin, seq, seq, 1, source, true});
        }
    }
    std::string out = text("cuadro %u (imagen %zu de la traza): %u mensajes, %u vertices, %.1f KB de texturas, %u cargas de paleta pedidas\n", from_of(t, t.events[to - 1].number).frame, picture, messages, vertices, image_bytes / 1024.0, palettes);
    out += "        seq veces tipo       destino       textura            paleta   ee_caller_pc y vu1_hash   src_addr  vertices o bytes\n";
    for (const Line &l : lines) {
        out += text("%5u", l.first) + (l.last != l.first ? text("-%-5u", l.last) : "      ") + text(" %4u ", l.times) + l.rest + " " + l.source + (l.one_source ? "  " : "+ ");
        out += (l.row.vertices ? text("%u v", l.row.vertices) : l.row.image_bytes ? text("%u B", l.row.image_bytes) : "") + "\n";
    }
    return out;
}

std::string event_detail(const tf::Trace &t, std::uint32_t frame, std::uint32_t seq, std::string &why) {
    std::size_t picture = 0;
    if (!find_picture(t, frame, picture, why)) return "";
    const std::uint32_t from = picture ? t.pictures[picture - 1] : 0, to = t.pictures[picture];
    const std::uint32_t wanted = t.events[from].number + seq;
    Reader reader(t);
    for (std::uint32_t i = 0; i < to; ++i) {
        const tf::Event &e = t.events[i];
        if (e.kind != tf::Event::Message || e.number != wanted) {
            reader.next(i);
            continue;
        }
        std::vector<Write> writes;
        const Row r = reader.next(i, &writes);
        const tf::Provenance &p = from_of(t, e.number);
        std::string out = text("cuadro %u, seq %u: %s\n", p.frame ? p.frame : frame, seq, r.kind.c_str());
        out += text("  ee_caller_pc %08X   vu1_hash %016llX   src_addr %08X\n", p.ee_caller_pc, static_cast<unsigned long long>(p.vu1_hash), p.src_addr);
        if (e.type == kGif) out += text("  camino %u, %u bytes, %u vertices, %u bytes de textura, %u cargas de paleta pedidas\n", e.arg0 & 3, e.bytes, r.vertices, r.image_bytes, r.palettes);
        else out += text("  argumentos %08X %08X, %u bytes\n", e.arg0, e.arg1, e.bytes);
        if (r.image_bytes) out += "  destino " + target_text(r) + ", " + text("%ux%u\n", bits(r.trxreg, 0, 12), bits(r.trxreg, 32, 12));
        std::map<std::uint8_t, std::uint32_t> vertex_data;
        std::size_t shown = 0;
        for (const Write &w : writes) {
            if ((w.address >= 0x01 && w.address <= 0x05) || w.address == 0x0C || w.address == 0x0D || w.address == 0x0A) {
                ++vertex_data[w.address];
                continue;
            }
            if (++shown <= 64) out += text("  %-10s %016llX  ", register_name(w.address), static_cast<unsigned long long>(w.value)) + register_fields(w.address, w.value) + "\n";
        }
        if (shown > 64) out += text("  y %zu escrituras mas\n", shown - 64);
        if (!vertex_data.empty()) {
            out += "  por vertice:";
            for (const auto &[a, n] : vertex_data) out += text(" %s x%u", register_name(a), n);
            out += "\n";
        }
        if (r.vertices) {
            const unsigned c = reader.reg(0x00) >> 9 & 1;
            out += "  con estos registros:\n";
            for (const std::uint8_t a : {0x4C, 0x4E, 0x06, 0x42, 0x47, 0x40}) {
                const auto address = static_cast<std::uint8_t>(a + c);
                out += text("  %-10s %016llX  ", register_name(address), static_cast<unsigned long long>(reader.reg(address))) + register_fields(address, reader.reg(address)) + "\n";
            }
        }
        return out;
    }
    why = text("el cuadro %u no tiene un mensaje %u: llega hasta %u", frame, seq, t.events[to - 1].number - t.events[from].number);
    return "";
}

}  // namespace perf
