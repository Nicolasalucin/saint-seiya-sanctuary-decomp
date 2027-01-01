#include "mods/manifest.hpp"

#include <algorithm>
#include <array>
#include <cctype>
#include <cstdlib>
#include <fstream>
#include <iterator>
#include <set>
#include <system_error>

namespace mods {

namespace fs = std::filesystem;

namespace {

// MOD-HOOK: topes de lo que admite un mod.json o un nombre de carpeta; los mensajes de error repiten algunos de estos numeros.
constexpr int kMostJsonDepth = 16;    // listas y objetos anidados
constexpr int kMostIdLength = 64;     // bytes del id
constexpr int kMostFolderName = 100;  // bytes en UTF-8
constexpr int kMostPriority = 1000;
constexpr int kMostWords = 32;        // entradas de provides y requires_renderer
constexpr int kMostWordLength = 32;   // bytes de cada entrada; lo que sobra se corta

std::string lower(std::string s) {
    for (char &c : s)
        if (c >= 'A' && c <= 'Z') c = static_cast<char>(c - 'A' + 'a');
    return s;
}
bool starts(const std::string &s, const std::string &with) { return s.compare(0, with.size(), with) == 0; }
bool ends(const std::string &s, const std::string &with) { return s.size() >= with.size() && s.compare(s.size() - with.size(), with.size(), with) == 0; }

class Reader {
public:
    explicit Reader(const std::string &s) : s_(s) {}
    bool document(Json &out) {
        if (starts(s_, "\xEF\xBB\xBF")) at_ = 3;
        space();
        if (!value(out, 0)) return false;
        space();
        return at_ == s_.size() || fail("sobra texto después del final");
    }
    std::string why() const { return "línea " + std::to_string(1 + std::count(s_.begin(), s_.begin() + static_cast<std::ptrdiff_t>(std::min(at_, s_.size())), '\n')) + ": " + why_; }

private:
    const std::string &s_;
    std::size_t at_ = 0;
    std::string why_;

    bool fail(const char *what) {
        if (why_.empty()) why_ = what;
        return false;
    }
    void space() {
        while (at_ < s_.size() && (s_[at_] == ' ' || s_[at_] == '\t' || s_[at_] == '\n' || s_[at_] == '\r')) ++at_;
    }
    bool take(char c) {
        if (at_ >= s_.size() || s_[at_] != c) return false;
        ++at_;
        return true;
    }
    bool word(const char *w) {
        if (s_.compare(at_, std::char_traits<char>::length(w), w) != 0) return fail("valor que no se entiende");
        at_ += std::char_traits<char>::length(w);
        return true;
    }
    bool hex(unsigned &v) {
        v = 0;
        for (int i = 0; i < 4; ++i, ++at_) {
            const char c = at_ < s_.size() ? s_[at_] : ' ';
            const int d = c >= '0' && c <= '9' ? c - '0' : c >= 'a' && c <= 'f' ? c - 'a' + 10 : c >= 'A' && c <= 'F' ? c - 'A' + 10 : -1;
            if (d < 0) return fail("\\u necesita cuatro cifras hexadecimales");
            v = v * 16 + static_cast<unsigned>(d);
        }
        return true;
    }
    // Agrega el punto de codigo v en UTF-8 (de 1 a 4 bytes).
    static void put(std::string &out, unsigned v) {
        const auto add = [&](unsigned b) { out += static_cast<char>(b); };
        if (v < 0x80) add(v);
        else if (v < 0x800) add(0xC0 | v >> 6), add(0x80 | (v & 63));
        else if (v < 0x10000) add(0xE0 | v >> 12), add(0x80 | (v >> 6 & 63)), add(0x80 | (v & 63));
        else add(0xF0 | v >> 18), add(0x80 | (v >> 12 & 63)), add(0x80 | (v >> 6 & 63)), add(0x80 | (v & 63));
    }
    bool text(std::string &out) {
        if (!take('"')) return fail("falta una comilla");
        while (at_ < s_.size()) {
            const char c = s_[at_++];
            if (c == '"') return true;
            if (static_cast<unsigned char>(c) < 32) return --at_, fail("texto sin cerrar");
            if (c != '\\') {
                out += c;
                continue;
            }
            const char e = at_ < s_.size() ? s_[at_++] : ' ';
            unsigned v = 0, low = 0;
            switch (e) {
            case '"': case '\\': case '/': out += e; break;
            case 'b': out += '\b'; break;
            case 'f': out += '\f'; break;
            case 'n': out += '\n'; break;
            case 'r': out += '\r'; break;
            case 't': out += '\t'; break;
            case 'u':
                if (!hex(v)) return false;
                // Par sustituto de UTF-16: los dos \u forman un solo punto de codigo; uno suelto es error.
                if (v >= 0xD800 && v < 0xDC00) {
                    if (!take('\\') || !take('u') || !hex(low) || low < 0xDC00 || low > 0xDFFF) return fail("\\u incompleto");
                    v = 0x10000 + ((v - 0xD800) << 10) + (low - 0xDC00);
                } else if (v >= 0xDC00 && v < 0xE000) {
                    return fail("\\u incompleto");
                }
                put(out, v);
                break;
            default: return fail("barra invertida: para una carpeta usa / o \\\\");
            }
        }
        return fail("texto sin cerrar");
    }
    bool digits() {
        const std::size_t from = at_;
        while (at_ < s_.size() && s_[at_] >= '0' && s_[at_] <= '9') ++at_;
        return at_ > from;
    }
    bool number(Json &out) {
        const std::size_t from = at_;
        take('-');
        if (!digits()) return fail("valor que no se entiende");
        if (take('.') && !digits()) return fail("número que no se entiende");
        if (at_ < s_.size() && (s_[at_] == 'e' || s_[at_] == 'E')) {
            ++at_;
            if (!take('+')) take('-');
            if (!digits()) return fail("número que no se entiende");
        }
        if (at_ - from > 40) return fail("número demasiado largo");
        out.kind = Json::Kind::number;
        out.number = std::strtod(s_.substr(from, at_ - from).c_str(), nullptr);
        return true;
    }
    bool value(Json &out, int depth) {
        if (depth > kMostJsonDepth) return fail("demasiados niveles");
        if (at_ >= s_.size()) return fail("falta un valor");
        switch (s_[at_]) {
        case '{':
            ++at_, out.kind = Json::Kind::object;
            for (space(); !take('}'); space()) {
                if (!out.members.empty() && !take(',')) return fail("falta una coma o }");
                space();
                std::pair<std::string, Json> m;
                if (!text(m.first)) return false;
                if (out.find(m.first)) return fail("clave repetida");
                space();
                if (!take(':')) return fail("faltan los dos puntos");
                space();
                if (!value(m.second, depth + 1)) return false;
                out.members.push_back(std::move(m));
            }
            return true;
        case '[':
            ++at_, out.kind = Json::Kind::list;
            for (space(); !take(']'); space()) {
                if (!out.list.empty() && !take(',')) return fail("falta una coma o ]");
                space();
                out.list.emplace_back();
                if (!value(out.list.back(), depth + 1)) return false;
            }
            return true;
        case '"': out.kind = Json::Kind::text; return text(out.text);
        case 't': out.kind = Json::Kind::boolean, out.boolean = true; return word("true");
        case 'f': out.kind = Json::Kind::boolean; return word("false");
        case 'n': return word("null");
        default: return number(out);
        }
    }
};

// mod.toml pasado a Json: cada valor se escribe como JSON y lo lee el mismo lector, con sus mismos topes.
class Toml {
public:
    explicit Toml(const std::string &s) : s_(s) {}
    bool document(Json &out) {
        if (starts(s_, "\xEF\xBB\xBF")) at_ = 3;
        out.kind = Json::Kind::object;
        std::string table;  // las claves que siguen van adentro de esta; "": afuera de todas
        for (; skip(); ) {
            if (s_[at_] == '[') {
                if (at_ + 1 < s_.size() && s_[at_ + 1] == '[') return fail("listas de tablas ([[...]]) no se admiten");
                ++at_;
                if (!key(table) || !take(']')) return fail("tabla que no se entiende");
                if (out.find(table)) return fail("tabla repetida");
                Json t;
                t.kind = Json::Kind::object;
                out.members.emplace_back(table, std::move(t));
                if (!line_ends()) return fail("sobra texto después de la tabla");
                continue;
            }
            std::string name, json, why;
            if (!key(name)) return fail("clave que no se entiende");
            blank();
            if (!take('=')) return fail("falta el signo igual");
            const std::size_t line = at_;
            if (!value(json)) return false;
            auto v = parse_json(json, why);
            if (!v) return at_ = line, fail(why.substr(why.find(": ") + 2));
            Json &to = table.empty() ? out : out.members.back().second;
            if (to.find(name)) return at_ = line, fail("clave repetida");
            to.members.emplace_back(name, std::move(*v));
        }
        return why_.empty();
    }
    std::string why() const { return "línea " + std::to_string(1 + std::count(s_.begin(), s_.begin() + static_cast<std::ptrdiff_t>(std::min(at_, s_.size())), '\n')) + ": " + why_; }

private:
    const std::string &s_;
    std::size_t at_ = 0;
    std::string why_;

    bool fail(const std::string &what) {
        if (why_.empty()) why_ = what;
        return false;
    }
    void blank() {
        while (at_ < s_.size() && (s_[at_] == ' ' || s_[at_] == '\t' || s_[at_] == '\r')) ++at_;
    }
    void comment() {
        while (at_ < s_.size() && s_[at_] != '\n') ++at_;
    }
    bool skip() {  // hasta lo proximo que diga algo
        for (;;) {
            blank();
            if (at_ < s_.size() && s_[at_] == '#') comment();
            if (at_ >= s_.size()) return false;
            if (s_[at_] != '\n') return true;
            ++at_;
        }
    }
    bool take(char c) {
        blank();
        if (at_ >= s_.size() || s_[at_] != c) return false;
        ++at_;
        return true;
    }
    bool line_ends() {
        blank();
        if (at_ < s_.size() && s_[at_] == '#') comment();
        return at_ >= s_.size() || s_[at_] == '\n';
    }
    bool key(std::string &out) {
        blank();
        out.clear();
        if (at_ < s_.size() && (s_[at_] == '"' || s_[at_] == '\'')) {
            const std::size_t end = s_.find(s_[at_], at_ + 1);
            if (end == std::string::npos) return false;
            out = s_.substr(at_ + 1, end - at_ - 1), at_ = end + 1;
        } else {
            while (at_ < s_.size() && ((s_[at_] >= 'a' && s_[at_] <= 'z') || (s_[at_] >= 'A' && s_[at_] <= 'Z') || (s_[at_] >= '0' && s_[at_] <= '9') || s_[at_] == '_' || s_[at_] == '-')) out += s_[at_++];
        }
        return !out.empty() && out.find('\n') == std::string::npos;
    }
    static bool digit(char c) { return c >= '0' && c <= '9'; }
    bool value(std::string &json) {  // hasta el final del renglon, o de la lista si es una
        int depth = 0;
        for (; at_ < s_.size(); ++at_) {
            const char c = s_[at_];
            if (c == '#') comment();
            if (at_ >= s_.size()) break;
            if (s_[at_] == '\n') {
                if (!depth) break;
                json += ' ';
            } else if (c == '"' || c == '\'') {
                if (s_.compare(at_, 3, std::string(3, c)) == 0) return fail("los textos van en un solo renglón");
                std::size_t end = at_ + 1;
                while (end < s_.size() && s_[end] != c && s_[end] != '\n') end += c == '"' && s_[end] == '\\' ? 2 : 1;
                if (end >= s_.size() || s_[end] != c) return fail("texto sin cerrar");
                json += c == '"' ? s_.substr(at_, end + 1 - at_) : json_text(s_.substr(at_ + 1, end - at_ - 1));
                at_ = end;
            } else if (c == '[') {
                ++depth, json += c;
            } else if (c == ']') {
                while (!json.empty() && json.back() == ' ') json.pop_back();
                if (!json.empty() && json.back() == ',') json.pop_back();  // TOML deja una coma al final
                --depth, json += c;
            } else if (c == '{') {
                return fail("tablas en un renglón ({...}) no se admiten");
            } else if (c == '_' && !json.empty() && digit(json.back()) && at_ + 1 < s_.size() && digit(s_[at_ + 1])) {
                continue;  // 1_000
            } else if (c != '\r') {
                json += c == '\t' ? ' ' : c;
            }
        }
        return depth == 0 || fail("lista sin cerrar");
    }
};

// Lo que se muestra en el launcher y en el registro: sin saltos ni caracteres de control, y corto.
std::string shown(const std::string &s, std::size_t most) {
    std::string out;
    for (const char c : s) out += static_cast<unsigned char>(c) < 32 || c == 127 ? ' ' : c;
    if (out.size() > most) {
        out.resize(most);
        while (!out.empty() && (static_cast<unsigned char>(out.back()) & 0xC0) == 0x80) out.pop_back();  // sin cortar una letra por la mitad
        if (!out.empty() && static_cast<unsigned char>(out.back()) >= 0xC0) out.pop_back();
    }
    return out;
}

bool good_id(const std::string &id) {
    if (id.empty() || id.size() > kMostIdLength) return false;
    return std::all_of(id.begin(), id.end(), [](char c) { return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_' || c == '-' || c == '.'; });
}

// "0.9.1" -> {0, 9, 1}; lo que falta vale 0
std::optional<std::array<int, 3>> version_of(const std::string &s) {
    std::array<int, 3> v{};
    std::size_t part = 0, digits = 0;
    for (const char c : s) {
        if (c == '.') {
            if (!digits || ++part > 2) return std::nullopt;
            digits = 0;
        } else if (c >= '0' && c <= '9' && ++digits < 6) {
            v[part] = v[part] * 10 + (c - '0');
        } else {
            return std::nullopt;
        }
    }
    return digits ? std::optional(v) : std::nullopt;
}

// MOD-HOOK: alias de renderizador que acepta requires_renderer y la opcion de graficos.
std::string renderer_id(std::string s) {
    s = lower(s);
    return s == "dx12" ? "d3d12" : s == "gl" || s == "gl33" ? "opengl" : s == "gl11" ? "gl1" : s;
}

// Los nombres que admite la clave mods del ini (mods::good_name, que no se puede usar desde el launcher).
bool good_folder(const std::string &name) {
    if (name.empty() || name.size() > kMostFolderName ||name.front() == '.' || name.back() == '.') return false;
    return std::none_of(name.begin(), name.end(), [](char c) { return static_cast<unsigned char>(c) < 32 || std::string("/\\:*?\"<>|,").find(c) != std::string::npos; });
}

struct Saved {
    std::string id;
    bool enabled = false;
};
std::vector<Saved> saved_list(const std::string &text, std::string &why) {
    std::vector<Saved> out;
    const auto json = parse_json(text, why);
    if (!json) return out;
    const Json *list = json->find("mods");
    if (!list || !list->is(Json::Kind::list)) return why = "falta la lista mods", out;
    std::set<std::string> seen;
    for (const Json &m : list->list) {
        const Json *id = m.find("id"), *on = m.find("enabled");
        if (!id || !id->is(Json::Kind::text) || !good_id(id->text) || !seen.insert(lower(id->text)).second) continue;  // una entrada rota no arrastra a las demas
        out.push_back({id->text, on && on->is(Json::Kind::boolean) && on->boolean});
    }
    return out;
}

}  // namespace

std::string path_utf8(const fs::path &p) {
    const auto s = p.generic_u8string();
    return std::string(s.begin(), s.end());
}
fs::path utf8_path(const std::string &s) {
#if defined(__cpp_char8_t)
    return fs::path(std::u8string(s.begin(), s.end()));
#else
    return fs::u8path(s);
#endif
}

const Json *Json::find(const std::string &key) const {
    for (const auto &m : members)
        if (m.first == key) return &m.second;
    return nullptr;
}

std::optional<Json> parse_json(const std::string &text, std::string &why) {
    Json out;
    Reader r(text);
    if (r.document(out)) return out;
    why = r.why();
    return std::nullopt;
}

std::optional<Json> parse_toml(const std::string &text, std::string &why) {
    Json out;
    Toml t(text);
    if (t.document(out)) return out;
    why = t.why();
    return std::nullopt;
}

std::string json_text(const std::string &s) {
    static const char *const kHex = "0123456789abcdef";
    std::string out = "\"";
    for (const char c : s) {
        const auto b = static_cast<unsigned char>(c);
        if (c == '"' || c == '\\') out += '\\', out += c;
        else if (b < 32) out += "\\u00", out += kHex[b >> 4], out += kHex[b & 15];
        else out += c;
    }
    return out + '"';
}

std::optional<std::string> read_small(const fs::path &file, std::size_t most, std::string &why) {
    std::error_code error;
    const auto size = fs::is_regular_file(file, error) ? fs::file_size(file, error) : 0;
    if (error || !fs::is_regular_file(file, error)) return why = "no se puede leer", std::nullopt;
    if (size > most) return why = "demasiado grande", std::nullopt;
    std::ifstream in(file, std::ios::binary);
    std::string text((std::istreambuf_iterator<char>(in)), {});
    if (!in.is_open() || in.bad() || text.size() != size) return why = "no se puede leer", std::nullopt;
    return text;
}

std::optional<bool> version_fits(const std::string &version, const std::string &wanted) {
    const auto have = version_of(version);
    if (!have) return std::nullopt;
    bool fits = true, any = false;
    for (std::size_t at = 0; at < wanted.size();) {
        if (wanted[at] == ' ' || wanted[at] == ',') {
            ++at;
            continue;
        }
        std::string op, number;
        while (at < wanted.size() && std::string("<>=").find(wanted[at]) != std::string::npos) op += wanted[at++];
        while (at < wanted.size() && wanted[at] == ' ') ++at;
        while (at < wanted.size() && wanted[at] != ' ' && wanted[at] != ',') number += wanted[at++];
        const auto v = version_of(number);
        if (!v || op.size() > 2) return std::nullopt;
        if (op == ">=") fits = fits && *have >= *v;
        else if (op == ">") fits = fits && *have > *v;
        else if (op == "<=") fits = fits && *have <= *v;
        else if (op == "<") fits = fits && *have < *v;
        else if (op.empty() || op == "=" || op == "==") fits = fits && *have == *v;
        else return std::nullopt;
        any = true;
    }
    return any ? std::optional(fits) : std::nullopt;
}

std::optional<Manifest> parse_manifest(const std::string &text, std::string &why) {
    const auto json = parse_json(text, why);
    return json ? parse_manifest(*json, why) : std::nullopt;
}
std::optional<Manifest> parse_manifest(const Json &read, std::string &why) {
    using Kind = Json::Kind;
    const Json *const json = &read;
    if (!json->is(Kind::object)) return why = "tiene que empezar con {", std::nullopt;
    const auto bad = [&](const std::string &what) { return why = what, std::nullopt; };
    Manifest m;
    struct Field {
        const char *key;
        std::string *to;
        std::size_t most;
        bool needed;
    };
    // MOD-HOOK: claves de texto de mod.json: clave, destino, tope en bytes (se corta lo que sobra) y si es obligatoria.
    const Field fields[] = {{"id", &m.id, 64, true},           {"name", &m.name, 80, true},          {"version", &m.version, 32, true},       {"author", &m.author, 80, false},
                            {"description", &m.description, 400, false}, {"game_version", &m.game_version, 64, false}, {"category", &m.category, 32, false}, {"conflict_group", &m.conflict_group, 64, false}};
    for (const Field &f : fields) {
        const Json *v = json->find(f.key);
        if (!v || v->is(Kind::null)) {
            if (f.needed) return bad(std::string("falta ") + f.key);
            continue;
        }
        if (!v->is(Kind::text) || (f.needed && v->text.empty())) return bad(std::string(f.key) + " tiene que ser un texto");
        *f.to = f.to == &m.id ? v->text : shown(v->text, f.most);
    }
    if (!good_id(m.id)) return bad("id: solo letras sin tilde, números, punto, guion y guion bajo (hasta 64)");
    if (!m.game_version.empty() && !version_fits(kModsVersion, m.game_version)) return bad("game_version no se entiende; por ejemplo \">=0.9.1\"");
    if (const Json *v = json->find("priority")) {
        if (!v->is(Kind::number) || v->number < 0 || v->number > kMostPriority ||v->number != static_cast<int>(v->number)) return bad("priority va de 0 a 1000, sin decimales");
        m.priority = static_cast<int>(v->number);
    }
    const std::pair<const char *, bool *> flags[] = {{"locks_resolution_1x", &m.locks_1x}, {"online_safe", &m.online_safe}, {"enabled", &m.enabled}};
    for (const auto &f : flags)
        if (const Json *v = json->find(f.first)) {
            if (!v->is(Kind::boolean)) return bad(std::string(f.first) + " tiene que ser true o false");
            *f.second = v->boolean;
        }
    const auto words = [&](const char *key, std::vector<std::string> &to) {
        const Json *v = json->find(key);
        if (!v) return true;
        if (!v->is(Kind::list) || v->list.size() > kMostWords) return false;
        for (const Json &w : v->list) {
            if (!w.is(Kind::text)) return false;
            to.push_back(shown(w.text, kMostWordLength));
        }
        return true;
    };
    if (!words("provides", m.provides) || !words("capabilities", m.provides)) return bad("provides tiene que ser una lista de textos");
    if (!words("features", m.features)) return bad("features tiene que ser una lista de textos");
    if (!words("requires_renderer", m.renderers)) return bad("requires_renderer tiene que ser una lista de textos");
    bool any = false;
    for (std::string &r : m.renderers) {
        r = renderer_id(r);
        if (r == "any") any = true;
        else if (r != "vulkan" && r != "d3d12" && r != "opengl" && r != "gdi" && r != "gl1") return bad("requires_renderer no conoce \"" + r + "\"");
    }
    if (any) m.renderers.clear();
    return m;
}

fs::path manifest_file(const fs::path &mod) {
    std::error_code error;
    for (const char *name : {kManifest, kManifestToml})
        if (fs::exists(mod / name, error)) return mod / name;
    return {};
}
std::optional<Manifest> read_manifest(const fs::path &mod, std::string &why) {
    const fs::path file = manifest_file(mod);
    if (file.empty()) return why = "no está", std::nullopt;
    const auto text = read_small(file, kMostManifest, why);
    if (!text) return std::nullopt;
    if (file.filename() == kManifest) return parse_manifest(*text, why);
    const auto json = parse_toml(*text, why);
    return json ? parse_manifest(*json, why) : std::nullopt;
}

// MOD-HOOK: los nombres que se pueden poner en features; `card`: hace falta Vulkan o Direct3D 12 (y casi todo eso, tambien los graficos mejorados).
struct Feature {
    const char *name;
    bool card;
};
constexpr Feature kFeatures[] = {{"textures", false}, {"audio", false},         {"text", false},       {"video", false},       {"voice", false},       {"soundtrack", false}, {"performance", false},
                                 {"graphics", true},  {"material_maps", true}, {"screen_shader", true}, {"bba_palettes", true}, {"armor_damage", true}};
std::string limits(const Manifest &m, const std::string &renderer) {
    const std::string api = renderer_id(renderer);
    const bool card = api != "opengl" && api != "gdi" && api != "gl1";
    std::string unseen, strange;
    for (const std::string &f : m.features) {
        const auto *const at = std::find_if(std::begin(kFeatures), std::end(kFeatures), [&](const Feature &k) { return lower(f) == k.name; });
        if (at == std::end(kFeatures)) strange += (strange.empty() ? "" : ", ") + f;
        else if (at->card && !card) unseen += (unseen.empty() ? "" : ", ") + f;
    }
    std::string out;
    if (!unseen.empty()) out = unseen + ": solo con Vulkan o Direct3D 12; con esta API el resto del mod se usa igual";
    if (!strange.empty()) out += (out.empty() ? "" : "; ") + std::string("features que esta versión no conoce: ") + strange;
    return out;
}

const Mod *Catalog::find(const std::string &folder) const {
    for (const Mod &m : mods)
        if (lower(m.folder) == lower(folder)) return &m;
    return nullptr;
}

Catalog scan(const fs::path &folder, const std::optional<std::string> &config, const std::vector<std::string> &ini) {
    Catalog out;
    std::vector<std::string> names;
    std::error_code error;
    for (fs::directory_iterator it(folder, error), end; !error && it != end; it.increment(error)) {
        std::error_code bad;
        const std::string name = path_utf8(it->path().filename());
        if (it->is_directory(bad) && !name.empty() && name[0] != '.') names.push_back(name);
        else if (ends(lower(name), ".zip") && it->is_regular_file(bad)) out.notes.push_back(shown(name, 80) + ": está comprimido; hay que sacarlo a una carpeta dentro de mods/");
    }
    std::sort(names.begin(), names.end(), [](const std::string &a, const std::string &b) { return lower(a) != lower(b) ? lower(a) < lower(b) : a < b; });

    std::vector<Mod> found;
    std::map<std::string, std::string> ids;  // id -> carpeta
    for (const std::string &name : names) {
        const fs::path file = manifest_file(folder / utf8_path(name));
        if (file.empty()) {
            if (good_folder(name)) out.legacy.push_back(name);
            continue;
        }
        Mod m;
        m.folder = name;
        std::string why;
        if (const auto info = read_manifest(folder / utf8_path(name), why)) m.info = *info;
        else m.problem = path_utf8(file.filename()) + ": " + why;
        if (m.problem.empty() && !good_folder(name)) m.problem = "el nombre de la carpeta no sirve: sin comas, barras ni puntos en las puntas";
        if (m.problem.empty())
            if (const auto [it, fresh] = ids.emplace(lower(m.info.id), name); !fresh) m.problem = "el id " + m.info.id + " ya lo usa la carpeta " + it->second;
        if (m.info.name.empty()) m.info.name = shown(name, 80);
        found.push_back(std::move(m));
    }

    std::vector<Saved> list;
    if (config) {
        std::string why;
        list = saved_list(*config, why);
        if (!why.empty()) out.config_ok = false, out.notes.push_back("mods_config.json: " + why + "; no se usa");
    }
    std::vector<Mod> broken, fresh;
    std::map<std::string, Mod> known;
    for (Mod &m : found) {
        if (!m.problem.empty()) {
            broken.push_back(std::move(m));
            continue;
        }
        const std::string id = lower(m.info.id);
        if (std::any_of(list.begin(), list.end(), [&](const Saved &s) { return lower(s.id) == id; })) {
            known.emplace(id, std::move(m));
        } else {
            m.enabled = m.info.enabled || std::any_of(ini.begin(), ini.end(), [&](const std::string &n) { return lower(n) == lower(m.folder); });
            fresh.push_back(std::move(m));
        }
    }
    for (const Saved &s : list)
        if (const auto it = known.find(lower(s.id)); it != known.end()) it->second.enabled = s.enabled, out.mods.push_back(std::move(it->second));
    // Los que la configuracion no nombra: delante del primero con menos prioridad, sin mover a los que el jugador ya ordeno.
    std::stable_sort(fresh.begin(), fresh.end(), [](const Mod &a, const Mod &b) { return a.info.priority > b.info.priority; });
    for (Mod &m : fresh) {
        const auto at = std::find_if(out.mods.begin(), out.mods.end(), [&](const Mod &o) { return o.info.priority < m.info.priority; });
        out.mods.insert(at, std::move(m));
    }
    for (Mod &m : broken) out.mods.push_back(std::move(m));
    return out;
}

Catalog scan_with(const fs::path &folder, const fs::path &config, const std::vector<std::string> &ini) {
    std::error_code error;
    std::string why;
    const bool there = fs::exists(config, error);
    const auto text = there ? read_small(config, kMostConfig, why) : std::nullopt;
    Catalog out = scan(folder, text, ini);
    if (there && !text) out.config_ok = false, out.notes.push_back("mods_config.json: " + why + "; no se usa");
    return out;
}

std::string config_text(const Catalog &c, const std::optional<std::string> &before) {
    std::vector<Saved> list;
    const auto has = [&](const std::string &id) { return std::any_of(list.begin(), list.end(), [&](const Saved &s) { return lower(s.id) == lower(id); }); };
    for (const Mod &m : c.mods)
        if (m.problem.empty() && !has(m.info.id)) list.push_back({m.info.id, m.enabled});
    std::string why;
    if (before)
        for (const Saved &s : saved_list(*before, why))
            if (!has(s.id)) list.push_back(s);
    std::string out = "{\n  \"version\": 1,\n  \"mods\": [";
    for (std::size_t i = 0; i < list.size(); ++i)
        out += std::string(i ? "," : "") + "\n    {\"id\": " + json_text(list[i].id) + ", \"enabled\": " + (list[i].enabled ? "true" : "false") + "}";
    return out + (list.empty() ? "" : "\n  ") + "]\n}\n";
}

bool renderer_fits(const Manifest &m, const std::string &renderer) {
    if (m.renderers.empty()) return true;
    const auto has = [&](const char *r) { return std::find(m.renderers.begin(), m.renderers.end(), r) != m.renderers.end(); };
    const std::string id = renderer_id(renderer);
    return id == "auto" ? has("vulkan") && has("d3d12") : has(id.c_str());  // auto puede elegir cualquiera de los dos
}

std::string renderer_names(const Manifest &m) {
    static const std::pair<const char *, const char *> kNames[] = {{"vulkan", "Vulkan"}, {"d3d12", "Direct3D 12"}, {"opengl", "GL 3.3"}, {"gdi", "GDI"}, {"gl1", "GL 1.1"}};
    std::string out;
    for (const auto &n : kNames)
        if (std::find(m.renderers.begin(), m.renderers.end(), n.first) != m.renderers.end()) out += (out.empty() ? "" : " o ") + std::string(n.second);
    return out;
}

std::string blocked(const Mod &m, const std::string &renderer) {
    if (!m.problem.empty()) return m.problem;
    if (!m.info.game_version.empty() && !version_fits(kModsVersion, m.info.game_version).value_or(false)) return "pide la versión " + m.info.game_version + " del juego (esta es la " + kReleaseName + ", que para los mods cuenta como " + kModsVersion + ")";
    if (!renderer_fits(m.info, renderer)) return "requiere " + renderer_names(m.info);
    return "";
}

std::vector<std::string> active(const Catalog &c, const std::string &renderer, const std::vector<std::string> &ini, std::vector<std::string> *notes) {
    std::vector<std::string> out;
    for (const Mod &m : c.mods) {
        const std::string why = blocked(m, renderer);
        if (m.enabled && why.empty()) {
            out.push_back(m.folder);
            if (const std::string less = limits(m.info, renderer); notes && !less.empty()) notes->push_back(m.folder + ": " + less);
        }
        else if (notes && (m.enabled || !m.problem.empty())) notes->push_back(m.folder + ": no se carga, " + why);
    }
    for (const std::string &name : ini)
        if (!c.find(name)) out.push_back(name);  // sin mod.json, como en la v0.9
    return out;
}

std::string strip_kind(const std::string &path) {
    const std::string l = lower(path);
    for (const char *kind : {"audio/", "text/", "textures/", "video/"})
        if (starts(l, kind)) return path.substr(std::char_traits<char>::length(kind));
    return path;
}

// MOD-HOOK: que carpetas y extensiones de un mod cuentan para los conflictos; .wav, .ogg y .flac compiten con el .adx del mismo nombre.
std::string target_of(const std::string &path) {
    std::string key = lower(path);
    if (starts(key, "plugins/")) return "";  // no se cargan
    const auto slash = key.rfind('/'), dot = key.rfind('.');
    const std::string name = slash == std::string::npos ? key : key.substr(slash + 1), ext = dot == std::string::npos || (slash != std::string::npos && dot < slash) ? "" : key.substr(dot);
    if (name.empty() || name[0] == '.' || name == "thumbs.db" || name == "desktop.ini") return "";
    if (starts(key, "shaders/") || starts(key, "config/") || starts(key, "latino/")) return ends(key, ".txt") || ends(key, ".md") ? "" : key;
    if (ext.empty() || ext == ".txt" || ext == ".md" || ext == ".json" || ext == ".ini" || ext == ".url" || ext == ".jpg" || ext == ".toml") return "";
    if (starts(key, "bgm/")) return "";  // la banda sonora de un mod se suma a la de los otros: no reemplaza nada
    key = strip_kind(key);
    for (const char *prefix : {"assets/", "data/afsdata/"})
        if (starts(key, prefix)) key.erase(0, std::char_traits<char>::length(prefix));
    if (ext == ".wav" || ext == ".ogg" || ext == ".flac") {
        key.erase(key.size() - ext.size());
        if (!ends(key, ".adx")) key += ".adx";
    }
    return key;
}

std::map<std::size_t, std::string> conflicts(const fs::path &folder, const Catalog &c, const std::string &renderer) {
    std::map<std::size_t, std::string> out;
    std::map<std::string, std::size_t> owner, group;
    std::map<std::pair<std::size_t, std::size_t>, std::size_t> shared;  // (el que gana, el que pierde) -> archivos
    std::vector<std::pair<std::size_t, std::size_t>> declared;
    for (std::size_t i = 0; i < c.mods.size(); ++i) {
        const Mod &m = c.mods[i];
        if (!m.enabled || !blocked(m, renderer).empty()) continue;
        if (!m.info.conflict_group.empty())
            if (const auto [it, fresh] = group.emplace(lower(m.info.conflict_group), i); !fresh) declared.emplace_back(it->second, i);
        const fs::path root = folder / utf8_path(m.folder);
        std::set<std::string> mine;
        std::error_code error;
        for (fs::recursive_directory_iterator it(root, error), end; !error && it != end; it.increment(error)) {
            std::error_code bad;
            if (!it->is_symlink(bad) && it->is_regular_file(bad))
                if (const std::string t = target_of(path_utf8(it->path().lexically_relative(root))); !t.empty()) mine.insert(t);
        }
        for (const std::string &t : mine)
            if (const auto [it, fresh] = owner.emplace(t, i); !fresh) ++shared[{it->second, i}];
    }
    const auto say = [&](std::size_t i, const std::string &text) { out[i] += (out[i].empty() ? "" : "; ") + text; };
    for (const auto &[pair, count] : shared) {
        const std::string files = count == 1 ? "1 archivo" : std::to_string(count) + " archivos";
        say(pair.first, "cambia " + files + " que también trae " + c.mods[pair.second].info.name + ": gana este");
        say(pair.second, files + " los cambia antes " + c.mods[pair.first].info.name);
    }
    for (const auto &[first, second] : declared)
        if (!shared.count({first, second})) {
            say(first, "mismo grupo que " + c.mods[second].info.name + ": este va primero");
            say(second, "mismo grupo que " + c.mods[first].info.name + ", que va primero");
        }
    return out;
}

}  // namespace mods
