#include "phone_mods.hpp"

#include "../mods/manifest.hpp"

#include <algorithm>
#include <fstream>
#include <iterator>
#include <optional>

namespace app {

namespace {
std::string clean(std::string s) {  // un renglon de la lista: sin tabuladores ni saltos
    std::replace_if(s.begin(), s.end(), [](char c) { return c == '\t' || c == '\n' || c == '\r'; }, ' ');
    return s;
}
}

std::string phone_mods(const std::filesystem::path &folder, const std::filesystem::path &config, std::vector<std::string> &names, const std::string &asked) {
    mods::Catalog list = mods::scan_with(folder, config, names);
    if (const auto space = asked.find(' '); space != std::string::npos) {
        const std::string what = asked.substr(0, space), which = asked.substr(space + 1);
        const auto named = std::find(names.begin(), names.end(), which);
        const auto at = std::find_if(list.mods.begin(), list.mods.end(), [&](const mods::Mod &m) { return m.folder == which; });
        if (at != list.mods.end()) {
            if (what == "sube" && at != list.mods.begin()) std::iter_swap(at, at - 1);
            else if (what != "sube") at->enabled = what == "si";
            if (named != names.end()) names.erase(named);  // desde ahora manda mods_config.json
            std::optional<std::string> before;
            if (std::ifstream in(config, std::ios::binary); in) before.emplace(std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>());
            const std::filesystem::path fresh = config.string() + ".nuevo";
            std::error_code error;
            std::filesystem::create_directories(config.parent_path(), error);
            const bool written = static_cast<bool>(std::ofstream(fresh, std::ios::binary) << mods::config_text(list, before) << std::flush);
            if (written) std::filesystem::rename(fresh, config, error);
        } else if (std::find(list.legacy.begin(), list.legacy.end(), which) != list.legacy.end()) {
            if (what == "si" && named == names.end()) names.push_back(which);
            else if (what == "no" && named != names.end()) names.erase(named);
            else if (what == "sube" && named != names.end() && named != names.begin()) std::iter_swap(named, named - 1);
        }
    }
    std::string out;
    for (const mods::Mod &m : list.mods) {
        std::string detail = m.info.version.empty() ? "" : "versión " + m.info.version;
        if (!m.info.author.empty()) detail += (detail.empty() ? "" : " · ") + m.info.author;
        if (!m.info.description.empty()) detail += (detail.empty() ? "" : " · ") + m.info.description;
        out += m.folder + '\t' + (m.enabled ? "si" : "no") + '\t' + clean(m.info.name) + '\t' + clean(detail) + '\t' + clean(mods::blocked(m, "vulkan")) + '\n';
    }
    for (const std::string &name : list.legacy)
        out += name + '\t' + (std::find(names.begin(), names.end(), name) != names.end() ? "si" : "no") + '\t' + name + "\tcarpeta sin mod.json\t\n";
    return out;
}

}
