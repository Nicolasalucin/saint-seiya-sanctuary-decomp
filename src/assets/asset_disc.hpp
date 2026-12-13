// El disco que ve el juego, armado con los archivos sueltos de assets/ y con los reemplazos de mods/.
#pragma once

#include "iso9660.hpp"

#include <map>
#include <memory>

namespace assets {

struct GameFile {
    std::string key;             // ruta del juego: la del AFS o la del disco
    std::filesystem::path path;  // el original, dentro de assets/
};
std::vector<GameFile> game_files(const std::filesystem::path &folder);  // todos los de la instalación. Error si no la hay

class AssetDisc {
public:
    using Replacements = std::map<std::string, std::filesystem::path>;  // ruta del juego en minúsculas -> archivo
    // `first` manda sobre los reemplazos de la propia instalación (assets/mods). Error si falta la instalación o un archivo suyo.
    explicit AssetDisc(const std::filesystem::path &folder, const Replacements &first = {});
    ~AssetDisc();
    AssetDisc(AssetDisc &&) noexcept;

    std::uint64_t bytes() const;
    // Lo que no es de ningún archivo se lee como ceros. Se puede llamar desde varios hilos.
    std::size_t read(std::uint64_t offset, void *out, std::size_t size) const;
    const std::vector<std::string> &notes() const;  // qué mods se usan y cuáles no, para el registro
    std::size_t replaced() const;                   // archivos distintos de los originales
    std::size_t files() const;

private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
};

}
