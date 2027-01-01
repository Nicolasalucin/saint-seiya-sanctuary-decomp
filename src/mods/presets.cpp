#include "mods/presets.hpp"

#include "mods/manifest.hpp"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <system_error>

namespace mods {

namespace fs = std::filesystem;
using Kind = Json::Kind;

namespace {

constexpr int kFullBeat = 64;               // damage y marks del ultimo momento: el ataque completo
constexpr std::size_t kMostAttacks = 180;   // 60 personajes por 3 ataques

}  // namespace

// MOD-HOOK: las claves que admiten config/graphics.json y config/performance.json, con sus rangos.
void read_preset(const std::string &text, const std::string &from, Preset &to, std::vector<std::string> &notes) {
    std::string why;
    const auto json = parse_json(text, why);
    if (!json || !json->is(Kind::object)) {
        notes.push_back(from + ": no se usa, " + (json ? "tiene que empezar con {" : why));
        return;
    }
    for (const auto &[key, v] : json->members) {
        const auto flag = [&](std::optional<bool> &o) {
            if (!v.is(Kind::boolean)) return false;
            if (!o) o = v.boolean;
            return true;
        };
        const auto whole = [&](int most) { return v.is(Kind::number) && v.number >= 0 && v.number <= most && v.number == std::floor(v.number); };
        const auto level = [&](std::optional<double> &o, double least, double most) {
            if (!v.is(Kind::number) || !(v.number >= least && v.number <= most)) return false;
            if (!o) o = v.number;
            return true;
        };
        bool good = true;
        if (key == "brillo_armaduras") good = flag(to.sheen);
        else if (key == "danio_armaduras") good = flag(to.damage);
        else if (key == "bba_colores") good = flag(to.bba_colors);
        else if (key == "audio_hd") good = flag(to.audio_hd);
        else if (key == "placa_bajo_consumo") good = flag(to.low_power);
        else if (key == "brillo_intensidad" || key == "danio_intensidad") {
            std::optional<std::uint32_t> &percent = key == "brillo_intensidad" ? to.sheen_percent : to.damage_percent;
            if ((good = whole(100)) && !percent) percent = static_cast<std::uint32_t>(v.number);
        } else if (key == "sangre") {  // true y false son los valores de antes
            if ((good = v.is(Kind::boolean) || whole(2)) && !to.blood) to.blood = v.is(Kind::number) ? static_cast<std::uint32_t>(v.number) : v.boolean ? 2u : 0u;
        } else if (key == "disco_en_ram_mb") {
            if ((good = whole(1024)) && !to.disc_ram_mb) to.disc_ram_mb = static_cast<int>(v.number);
        } else if (key == "escala") {
            good = v.is(Kind::text) && (v.text == "1x" || v.text == "1.5x" || v.text == "2x" || v.text == "3x" || v.text == "4x");
            if (good && !to.scale) to.scale = v.text;
        } else if (key == "particulas") {
            good = v.is(Kind::text) && (v.text == "auto" || v.text == "todas" || v.text == "menos" || v.text == "pocas");
            if (good && !to.particles) to.particles = v.text;
        } else if (key == "efectos_ligeros") {  // como se llamaba antes
            if ((good = v.is(Kind::boolean)) && !to.particles) to.particles = v.boolean ? "menos" : "auto";
        } else if (key == "bloom" || key == "tonos") {
            good = level(key == "bloom" ? to.bloom : to.tones, 0, 1);
        } else if (key == "contraste") {
            good = level(to.contrast, 0.5, 1.5);
        } else if (key == "saturacion") {
            good = level(to.saturation, 0, 2);
        } else if (key == "parametros") {
            good = v.is(Kind::list) && v.list.size() == 4 && std::ranges::all_of(v.list, [](const Json &n) { return n.is(Kind::number) && std::abs(n.number) <= 1e6; });
            if (good && !to.numbers) to.numbers = {v.list[0].number, v.list[1].number, v.list[2].number, v.list[3].number};
        } else if (key != "comentario") {
            notes.push_back(from + ": \"" + key + "\" no es una opcion conocida; no se usa");
        }
        if (!good) notes.push_back(from + ": el valor de " + key + " no sirve; no se usa");
    }
}

namespace {
std::string four(const std::array<double, 4> &n) {
    char text[128];
    std::snprintf(text, sizeof text, "%g %g %g %g", n[0], n[1], n[2], n[3]);
    return text;
}
}  // namespace
std::string look_text(const Preset &p) {
    if (!p.bloom && !p.contrast && !p.saturation && !p.tones) return {};
    return four({p.bloom.value_or(0), p.contrast.value_or(1), p.saturation.value_or(1), p.tones.value_or(0)});
}
std::string numbers_text(const Preset &p) { return p.numbers ? four(*p.numbers) : std::string(); }

bool read_bba(const std::string &text, std::vector<BbaScript> &out, std::string &why) {
    const auto json = parse_json(text, why);
    if (!json) return false;
    const Json *list = json->find("attacks");
    if (!list || !list->is(Kind::list) || list->list.empty() || list->list.size() > kMostAttacks) return why = "falta la lista attacks", false;
    const auto number = [](const Json &of, const char *key, double least, double most, double &v) {
        const Json *j = of.find(key);
        if (!j || !j->is(Kind::number) || j->number < least || j->number > most) return false;
        v = j->number;
        return true;
    };
    const auto whole = [&](const Json &of, const char *key, int least, int most, int &to) {
        double v = 0;
        if (!number(of, key, least, most, v) || v != std::floor(v)) return false;
        to = static_cast<int>(v);
        return true;
    };
    std::vector<BbaScript> made;
    for (const Json &a : list->list) {
        BbaScript s;
        const std::string where = "ataque " + std::to_string(made.size() + 1) + ": ";
        if (!whole(a, "character", 0, 59, s.character) || !whole(a, "attack", 0, 2, s.attack)) return why = where + "character va de 0 a 59 y attack de 0 a 2", false;
        if (std::ranges::any_of(made, [&](const BbaScript &o) { return o.character == s.character && o.attack == s.attack; })) return why = where + "repetido", false;
        const Json *beats = a.find("beats");
        if (!beats || !beats->is(Kind::list) || beats->list.empty() || beats->list.size() > kMostBeats) return why = where + "beats lleva de 1 a 11 momentos", false;
        BbaBeat last;
        for (const Json &b : beats->list) {
            BbaBeat n;
            double at = 0;
            // MOD-HOOK: rangos de cada momento (at, damage, marks).
            if (!number(b, "at", 0.1, 5000, at) || !whole(b, "damage", 1, kFullBeat, n.damage) || !whole(b, "marks", 0, kFullBeat, n.marks))
                return why = where + "cada momento lleva at (0.1 a 5000), damage (1 a 64) y marks (0 a 64)", false;
            n.at = static_cast<float>(at);
            if (!(n.at > last.at) || n.damage <= last.damage || n.marks < last.marks) return why = where + "los momentos tienen que avanzar en at y damage, y marks no puede bajar", false;
            s.beats.push_back(last = n);
        }
        if (last.damage != kFullBeat || last.marks != kFullBeat) return why = where + "el ultimo momento tiene que ser damage 64 y marks 64", false;
        made.push_back(std::move(s));
    }
    out = std::move(made);
    return true;
}

std::string bba_table(const std::vector<BbaScript> &scripts) {
    std::string out;
    for (const BbaScript &s : scripts) {
        out += (out.empty() ? "" : ";") + std::to_string(s.character) + "," + std::to_string(s.attack) + ",";
        for (std::size_t i = 0; i < s.beats.size(); ++i) {
            char beat[48];
            std::snprintf(beat, sizeof beat, "%s%g:%d:%d", i ? "|" : "", static_cast<double>(s.beats[i].at), s.beats[i].damage, s.beats[i].marks);
            out += beat;
        }
    }
    return out;
}

bool read_palettes(const std::string &text, std::vector<BbaPalette> &out, std::string &why) {
    const auto json = parse_json(text, why);
    if (!json) return false;
    const Json *list = json->find("attacks");
    if (!list || !list->is(Kind::list) || list->list.empty() || list->list.size() > kMostAttacks) return why = "falta la lista attacks", false;
    std::vector<BbaPalette> made;
    for (const Json &a : list->list) {
        BbaPalette p;
        const std::string where = "ataque " + std::to_string(made.size() + 1) + ": ";
        const auto whole = [&](const char *key, int most, int &to) {  // lo que no esta queda como estaba
            const Json *j = a.find(key);
            if (!j) return true;
            if (!j->is(Kind::number) || j->number < 0 || j->number > most || j->number != std::floor(j->number)) return false;
            to = static_cast<int>(j->number);
            return true;
        };
        const auto colour = [&](const char *key, std::string &to) {
            const Json *j = a.find(key);
            if (!j) return true;
            if (!j->is(Kind::text) || j->text.size() != 7 || j->text[0] != '#' || j->text.find_first_not_of("0123456789abcdefABCDEF", 1) != std::string::npos) return false;
            to = j->text.substr(1);
            return true;
        };
        // MOD-HOOK: claves y rangos de config/bba_palettes.json.
        if (!a.is(Kind::object) || !a.find("character") || !whole("character", 23, p.character) || !whole("attack", 2, p.attack)) return why = where + "character va de 0 a 23 y attack de 0 a 2", false;
        if (!colour("core", p.core) || !colour("color", p.color) || !colour("dark", p.dark)) return why = where + "un color se escribe \"#rrggbb\"", false;
        if (!whole("strength", 100, p.strength)) return why = where + "strength va de 0 a 100", false;
        made.push_back(std::move(p));
    }
    out = std::move(made);
    return true;
}

std::string palette_table(const std::vector<BbaPalette> &palettes) {
    std::string out;
    for (const BbaPalette &p : palettes)
        out += (out.empty() ? "" : ";") + std::to_string(p.character) + "," + (p.attack < 0 ? "*" : std::to_string(p.attack)) + "," + p.core + "," + p.color + "," + p.dark + "," + std::to_string(p.strength);
    return out;
}

Extras read_extras(const fs::path &folder, const std::vector<std::string> &active) {
    Extras out;
    for (const std::string &name : active) {
        const fs::path root = folder / utf8_path(name);
        std::error_code error;
        std::string why;
        const auto info = read_manifest(root, why);
        if (!info) continue;  // sin mod.json solo cambia archivos del juego, como en la v0.9
        if (!info->online_safe) out.online_unsafe.push_back(info->name);
        if (info->locks_1x && !out.preset.scale) out.preset.scale = "1x";
        // MOD-HOOK: archivos de preset de un mod, en orden: graphics.json manda sobre performance.json.
        for (const char *file : {"config/graphics.json", "config/performance.json"})
            if (fs::exists(root / file, error)) {
                if (const auto t = read_small(root / file, kMostManifest, why)) read_preset(*t, name + "/" + file, out.preset, out.notes);
                else out.notes.push_back(name + "/" + file + ": no se usa, " + why);
            }
        if (const fs::path file = root / "config" / "bba_timings.json"; fs::exists(file, error)) {
            std::vector<BbaScript> scripts;
            const auto t = read_small(file, kMostManifest, why);
            if (!t || !read_bba(*t, scripts, why)) out.notes.push_back(name + "/config/bba_timings.json: no se usa, " + why);
            for (BbaScript &s : scripts)
                if (std::ranges::none_of(out.bba, [&](const BbaScript &o) { return o.character == s.character && o.attack == s.attack; })) out.bba.push_back(std::move(s));
        }
        if (const fs::path file = root / "config" / "bba_palettes.json"; fs::exists(file, error)) {
            std::vector<BbaPalette> palettes;
            const auto t = read_small(file, kMostManifest, why);
            if (!t || !read_palettes(*t, palettes, why)) out.notes.push_back(name + "/config/bba_palettes.json: no se usa, " + why);
            out.palettes.insert(out.palettes.begin(), palettes.begin(), palettes.end());
        }
        if (const fs::path dir = root / "config" / "characters"; fs::is_directory(dir, error)) out.characters.push_back(dir);
        if (const fs::path file = root / "shaders" / "gs.wgsl"; fs::is_regular_file(file, error)) out.gs_shaders.push_back(file);
        if (const fs::path file = root / "shaders" / "blit.wgsl"; fs::is_regular_file(file, error)) out.screens.push_back(file);
        if (const fs::path dir = root / "latino"; out.latino.empty() && fs::is_directory(dir, error) && !fs::is_empty(dir, error)) out.latino = dir;
        if (const fs::path dir = root / "plugins"; fs::is_directory(dir, error) && !fs::is_empty(dir, error)) out.notes.push_back(name + "/plugins: esta version no carga programas; no se usa");
    }
    return out;
}

std::vector<fs::path> gs_shaders_for(const std::string &renderer, const std::vector<fs::path> &files, std::vector<std::string> &notes) {
    if (renderer != "native") return files;
    for (const fs::path &file : files)
        notes.push_back(path_utf8(file.parent_path().parent_path().filename()) + "/shaders/gs.wgsl: no se usa con --renderer=native, que dibuja sin emular el GS; el resto del mod si");
    return {};
}

}  // namespace mods
