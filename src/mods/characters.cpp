#include "characters.hpp"

#include "assets/iso9660.hpp"

#include <algorithm>
#include <array>
#include <cstdio>
#include <fstream>
#include <map>
#include <optional>
#include <sstream>

namespace fs = std::filesystem;

namespace mods {
namespace {

// MOD-HOOK: ids de personaje: 0 a 23 son los del juego, los nuevos llegan hasta kMostId
constexpr int kOriginals = 24, kMostId = 59;  // el juego usa 60 y 64 para otros combos (SAINT/COMBO)

struct Row {
    int id = -1, base = -1, voice = -1;
    std::array<float, 3> metal = {-1, -1, -1};  // -1: el de base
    std::array<std::string, 5> blows = {"-", "-", "-", "-", "-"};
};

std::string trim(const std::string &s) {
    const auto a = s.find_first_not_of(" \t\r"), b = s.find_last_not_of(" \t\r");
    return a == std::string::npos ? "" : s.substr(a, b - a + 1);
}

std::optional<int> number(const std::string &s, int least, int most) {
    if (s.empty() || s.size() > 4 || s.find_first_not_of("0123456789") != std::string::npos) return std::nullopt;
    const int v = std::stoi(s);
    return v < least || v > most ? std::nullopt : std::optional(v);
}

// "aguja 6 8 1 14": etiqueta, cuanto suma (0-15), marcas (0-15), sangra (0-1), pedazos (0-96)
std::optional<std::string> blow(const std::string &text) {
    // MOD-HOOK: etiquetas de golpe (su posicion es el numero que va en la tabla) y el maximo de cada valor
    static const std::array<const char *, 8> tags = {"impacto", "pesado", "aguja", "rayo", "fuego", "hielo", "corte", "mental"};
    static const std::array<int, 4> most = {15, 15, 1, 96};
    std::istringstream in(text);
    std::string word, out;
    in >> word;
    const auto tag = std::ranges::find(tags, word);
    if (tag == tags.end()) return std::nullopt;
    out = std::to_string(tag - tags.begin());
    for (const int m : most) {
        const auto v = in >> word ? number(word, 0, m) : std::nullopt;
        if (!v) return std::nullopt;
        out += "." + std::to_string(*v);
    }
    if (in >> word) return std::nullopt;
    return out;
}

// El error, o vacio
std::string parse(const fs::path &file, Row &row) {
    std::ifstream in(file, std::ios::binary);
    if (!in) return "no se puede leer";
    // MOD-HOOK: claves de golpe del .ini y su columna en la tabla
    static const std::map<std::string, int> blows = {{"normal", 0}, {"tecnica", 1}, {"bba1", 2}, {"bba2", 3}, {"bba3", 4}};
    std::string line;
    for (int n = 1; std::getline(in, line); ++n) {
        line = trim(line.substr(0, line.find_first_of("#;")));
        if (line.empty()) continue;
        const auto equal = line.find('=');
        const std::string key = trim(line.substr(0, equal)), value = equal == std::string::npos ? "" : trim(line.substr(equal + 1));
        bool good = true;
        if (key == "id") good = (row.id = number(value, 0, kMostId).value_or(-1)) >= 0;
        else if (key == "base") good = (row.base = number(value, 0, kOriginals - 1).value_or(-1)) >= 0;
        else if (key == "voz") good = (row.voice = number(value, 0, 99).value_or(-1)) >= 0;
        else if (key == "nombre") good = !value.empty();
        else if (key == "metal") {
            std::istringstream words(value);
            std::string word;
            for (float &c : row.metal) {
                const auto v = words >> word ? number(word, 0, 255) : std::nullopt;
                good = good && v;
                c = static_cast<float>(v.value_or(0)) / 255.f;
            }
            good = good && !(words >> word);
        } else if (const auto at = blows.find(key); at != blows.end()) {
            const auto b = blow(value);
            good = b.has_value();
            if (b) row.blows[static_cast<std::size_t>(at->second)] = *b;
        } else good = false;
        if (!good) return "linea " + std::to_string(n) + " que no se entiende: " + line;
    }
    if (row.id < 0) return "falta id";
    if (row.id < kOriginals && row.base >= 0 && row.base != row.id) return "un personaje del juego (0 a 23) no lleva otra base";
    if (row.id >= kOriginals && row.base < 0) return "falta base: de que personaje del juego hereda colisiones y tiempos";
    if (row.base < 0) row.base = row.id;
    return "";
}

}  // namespace

Characters read_characters(const fs::path &folder) { return read_characters(std::vector<fs::path>{folder}); }

Characters read_characters(const std::vector<fs::path> &folders) {
    Characters out;
    std::vector<fs::path> files;
    for (const fs::path &folder : folders) {
        std::error_code error;
        const auto first = static_cast<std::ptrdiff_t>(files.size());
        for (fs::directory_iterator it(folder, error), end; !error && it != end; it.increment(error))
            if (it->path().extension() == ".ini") files.push_back(it->path());
        std::sort(files.begin() + first, files.end());
    }
    std::map<int, Row> rows;
    for (const fs::path &file : files) {
        const std::string name = assets::utf8(file.filename());
        Row row;
        if (const std::string why = parse(file, row); !why.empty()) out.notes.push_back(name + ": no se usa, " + why);
        else if (!rows.emplace(row.id, row).second) out.notes.push_back(name + ": no se usa, otro archivo ya define el personaje " + std::to_string(row.id));
        else out.notes.push_back(name + ": personaje " + std::to_string(row.id) + (row.id < kOriginals ? "" : ", base " + std::to_string(row.base)));
    }
    std::string all;  // lo que se resume: sin nombres de archivo ni comentarios, en orden de id
    for (const auto &[id, r] : rows) {
        char head[80];
        std::snprintf(head, sizeof head, "%d,%d,%.3f,%.3f,%.3f", id, r.base, r.metal[0], r.metal[1], r.metal[2]);
        if (!out.table.empty()) out.table += ';';
        std::string line = head;
        for (const std::string &b : r.blows) line += "," + b;
        out.table += line;
        all += line + "," + std::to_string(r.voice) + "\n";
    }
    if (rows.empty()) return out;
    out.id = 0xCBF29CE484222325ull;  // FNV-1a de 64 bits; 0 queda reservado para "sin personajes"
    for (const unsigned char c : all) out.id = (out.id ^ c) * 0x100000001B3ull;
    if (!out.id) out.id = 1;
    char sum[60];
    std::snprintf(sum, sizeof sum, "%zu personajes, resumen %016llX", rows.size(), static_cast<unsigned long long>(out.id));
    out.notes.push_back(sum);
    return out;
}

}  // namespace mods
