#include "music/tracks.hpp"

#include "assets/iso9660.hpp"
#include "mods/manifest.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <optional>
#include <set>

namespace music {
namespace fs = std::filesystem;
namespace {

std::string lower(std::string s) {
    for (char &c : s) c = c >= 'A' && c <= 'Z' ? static_cast<char>(c + 32) : c;
    return s;
}
bool is_sound(const fs::path &file) {
    const std::string e = lower(assets::utf8(file.extension()));
    return e == ".adx" || e == ".ogg" || e == ".flac" || e == ".wav";
}

// MOD-HOOK: las pistas del disco que se ven en la lista, en orden, y cómo se llaman. Las ocho primeras llevan el escenario donde suenan (la tabla 0x408780 del juego); de las otras no se
// sabe el nombre. Son las que tienen puntos de repetición, duran 45 segundos o más y no son copia de otra.
struct Named {
    const char *file, *title;
};
constexpr Named kMusic[] = {{"b14", "Casa de Aries"}, {"b09", "Tauro, Leo y Escorpio"}, {"b11", "Géminis, Cáncer y Virgo"}, {"b08", "Libra y Sagitario"}, {"b53", "Capricornio, Acuario y Piscis"},
                            {"b12", "Salón del Patriarca"}, {"b13", "Mundo de Hades"}, {"b52", "Gran Arena"}, {"b15", "Tema 15"}, {"b17", "Tema 17"}, {"b18", "Tema 18"}, {"b25", "Tema 25"},
                            {"b30", "Tema 30"}, {"b31", "Tema 31"}, {"b54", "Tema 54"}, {"b150", "Tema 150"}};
constexpr Named kOthers[] = {{"b01", "Menú"}, {"b02", "Selección de personajes"}, {"b50", "Título"}};

bool of_a_number(const std::string &low, std::size_t from) { return low.size() > from && std::all_of(low.begin() + static_cast<std::ptrdiff_t>(from), low.end(), [](char c) { return c >= '0' && c <= '9'; }); }
std::string title_of(const std::string &stem) {
    const std::string low = lower(stem);
    for (const Named &n : kMusic)
        if (low == n.file) return n.title;
    for (const Named &n : kOthers)
        if (low == n.file) return n.title;
    if (low.starts_with("bgm_") && of_a_number(low, 4)) return "Escena " + stem.substr(4);
    if (low.starts_with("b") && of_a_number(low, 1)) return "Tema " + stem.substr(1);
    if (low.starts_with("j") && of_a_number(low, 1)) return "Fanfarria " + stem.substr(1);
    return stem;
}

// Un nombre de archivo como título: "02_mi-tema" -> "02 mi tema"
std::string spaced(std::string s) {
    std::replace(s.begin(), s.end(), '_', ' ');
    return s;
}
std::string short_title(std::string s) {
    if (s.size() <= 80) return s;
    std::size_t end = 80;
    while (end && (static_cast<unsigned char>(s[end]) & 0xC0) == 0x80) --end;  // no cortar una letra con acento por la mitad
    return s.resize(end), s;
}
// Lo que puede ir en un id: sin rutas, sin comas ni signos del ini
bool plain(const std::string &s) {
    return !s.empty() && s.size() <= 64 && std::all_of(s.begin(), s.end(), [](char c) { return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '-' || c == '_' || c == '.' || c == ' '; }) &&
           s.front() != ' ' && s.back() != ' ' && s.front() != '.';
}

}  // namespace

std::vector<Track> disc_tracks(const fs::path &bgm, const std::map<std::string, fs::path> &replaced) {
    std::vector<Track> music(std::size(kMusic)), others, scenes, endings;
    std::error_code error;
    std::vector<fs::path> files;
    for (fs::directory_iterator it(bgm, error), end; !error && it != end; it.increment(error))
        if (it->is_regular_file(error) && lower(assets::utf8(it->path().extension())) == ".adx") files.push_back(it->path());
    std::sort(files.begin(), files.end());
    for (const fs::path &file : files) {
        const std::string stem = assets::utf8(file.stem()), low = lower(stem);
        const auto other = replaced.find("data/afsdata/bgm/" + low + ".adx");
        Track t;
        t.id = "disco:" + stem, t.title = title_of(stem), t.file = other == replaced.end() ? file : other->second;
        t.volume = 1;
        const auto place = std::find_if(std::begin(kMusic), std::end(kMusic), [&](const Named &n) { return low == n.file; });
        t.listed = t.draws = place != std::end(kMusic);
        if (t.listed) music[static_cast<std::size_t>(place - std::begin(kMusic))] = std::move(t);
        else (low.starts_with("b") && of_a_number(low, 1) ? others : low.starts_with("bgm_") ? scenes : endings).push_back(std::move(t));
    }
    std::erase_if(music, [](const Track &t) { return t.id.empty(); });
    for (std::vector<Track> *more : {&others, &scenes, &endings}) std::move(more->begin(), more->end(), std::back_inserter(music));
    return music;
}

void rename_tracks(std::vector<Track> &tracks, const fs::path &file, std::vector<std::string> &notes) {
    using Kind = mods::Json::Kind;
    std::error_code error;
    if (!fs::exists(file, error)) return;
    std::string why;
    const auto text = mods::read_small(file, 1 << 20, why);
    const auto json = text ? mods::parse_json(*text, why) : std::nullopt;
    if (!json || !json->is(Kind::object)) return notes.push_back("mods/" + assets::utf8(file.filename()) + " no se usa: " + (json ? "tiene que ser {\"B18\": \"Mi título\"}" : why));
    for (Track &t : tracks) {
        const std::string low = lower(t.id);
        for (const auto &[name, value] : json->members)
            if (value.is(Kind::text) && !value.text.empty() && (lower(name) == low || "disco:" + lower(name) == low)) t.title = short_title(value.text);
    }
}

std::vector<Track> mod_tracks(const fs::path &mod, const std::string &id, std::vector<std::string> &notes) {
    using Kind = mods::Json::Kind;
    std::vector<Track> out;
    std::error_code error;
    const fs::path folder = mod / "bgm";
    if (!fs::is_directory(folder, error)) return out;
    const auto note = [&](const std::string &what) { notes.push_back("mods/" + assets::utf8(mod.filename()) + "/bgm: " + what); };
    std::set<std::string> seen;
    const auto add = [&](Track t, const std::string &name) {
        if (out.size() >= kMostTracks) return;
        if (!seen.insert(lower(name)).second) return note("la pista \"" + name + "\" esta dos veces: queda la primera");
        t.id = id + ":" + name;
        out.push_back(std::move(t));
    };
    const fs::path list = folder / "tracks.json";
    if (!fs::exists(list, error)) {
        std::vector<fs::path> files;
        for (fs::directory_iterator it(folder, error), end; !error && it != end; it.increment(error))
            if (it->is_regular_file(error) && is_sound(it->path())) files.push_back(it->path());
        std::sort(files.begin(), files.end());
        for (const fs::path &file : files) {
            std::string name = assets::utf8(file.stem());
            Track t;
            t.title = spaced(name), t.file = file;
            for (char &c : name)
                if (!plain(std::string("a") + c + "a")) c = '-';  // los acentos y los signos no van en el id
            if (!plain(name)) name = "pista-" + std::to_string(out.size() + 1);
            add(std::move(t), name);
        }
        return out;
    }
    std::string why;
    const auto text = mods::read_small(list, 1 << 20, why);
    const auto json = text ? mods::parse_json(*text, why) : std::nullopt;
    if (!json) return note("tracks.json no se usa: " + why), out;
    const mods::Json *const tracks = json->is(Kind::list) ? &*json : json->find("tracks");
    if (!tracks || !tracks->is(Kind::list)) return note("tracks.json no se usa: falta la lista \"tracks\""), out;
    std::size_t place = 0;
    for (const mods::Json &one : tracks->list) {
        const std::string which = "la pista " + std::to_string(++place);
        const auto words = [&](const char *key) {
            const mods::Json *const v = one.find(key);
            return v && v->is(Kind::text) ? v->text : std::string();
        };
        const auto number = [&](const char *key, double least, double most, double &to) {
            const mods::Json *const v = one.find(key);
            if (!v) return true;
            if (!v->is(Kind::number) || !(v->number >= least && v->number <= most)) return false;
            return to = v->number, true;
        };
        if (!one.is(Kind::object)) {
            note(which + " no es un objeto {...}");
            continue;
        }
        Track t;
        const std::string file = words("file");
        const fs::path relative = assets::path_of(file);
        const bool inside = !file.empty() && relative.is_relative() && std::none_of(relative.begin(), relative.end(), [](const fs::path &p) { return p == ".."; }) && file.find(':') == std::string::npos;
        t.file = folder / relative;
        std::string name = words("id");
        if (name.empty()) name = assets::utf8(relative.stem());
        t.title = words("title").empty() ? spaced(name) : words("title");
        if (!inside || !is_sound(t.file)) note(which + ": \"file\" tiene que ser un .ogg, .flac, .wav o .adx de esta carpeta");
        else if (!fs::is_regular_file(t.file, error)) note(which + ": falta " + file);
        else if (!plain(name)) note(which + ": \"id\" lleva letras sin acento, numeros, espacios, punto, guion y guion bajo (hasta 64)");
        else if (!number("loop_start", 0, 1200, t.loop_start) || !number("loop_end", 0, 1200, t.loop_end) || (t.loop_end > 0 && t.loop_end < t.loop_start + 1)) note(which + ": loop_start y loop_end van en segundos, y entre los dos hay por lo menos uno");
        else if (!number("volume", 0.05, 2, t.volume)) note(which + ": volume va de 0.05 a 2");
        else {
            t.title = short_title(std::move(t.title));
            add(std::move(t), name);
        }
    }
    return out;
}

}  // namespace music
