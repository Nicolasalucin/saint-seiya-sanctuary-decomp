// mods/characters: un archivo .ini por personaje, con lo que sus golpes le hacen a la armadura del rival (docs/MODDING_PERSONAJES.md).
#pragma once

#include <cstdint>
#include <filesystem>
#include <string>
#include <vector>

namespace mods {

struct Characters {
    std::string table;               // para el runtime (PS2_CHARACTERS); vacia sin personajes
    std::uint64_t id = 0;            // resumen de lo leido, el mismo en dos PC con los mismos datos; 0 sin personajes
    std::vector<std::string> notes;  // que se uso y que no, para el registro
};

// MOD-HOOK: un personaje nuevo o cambiado se agrega como .ini en la carpeta, sin recompilar.
// Los .ini de la carpeta, por nombre. Uno con un error no se usa entero y deja una nota; sin la carpeta, vacio.
Characters read_characters(const std::filesystem::path &folder);
// Con varias carpetas, la primera que define un personaje manda.
Characters read_characters(const std::vector<std::filesystem::path> &folders);

}  // namespace mods
