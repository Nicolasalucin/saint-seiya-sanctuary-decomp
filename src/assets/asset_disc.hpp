// El disco que ve el juego, armado con los archivos sueltos de assets/ y con los reemplazos de mods/.
#pragma once

#include "iso9660.hpp"

#include <map>
#include <memory>

namespace assets {

int fighter_of(const std::string &path);  // SAINT/MODEL/05S.GMI, SE/FR/SE_BATTLEVOICE_05.BIN: 5. -1 si no es de un luchador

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
    // Guarda en memoria hasta `megabytes` de los archivos que se lean (menos musica, escenas e historieta), y con el primero de un luchador trae
    // en otro hilo el resto de los suyos. El juego recibe los mismos bytes y espera los mismos ciclos: solo se ahorra el disco de la PC.
    void keep(std::size_t megabytes);
    void expect(unsigned fighter);  // este luchador va a hacer falta (relevos de 3V3). Nada sin keep()
    struct Use {
        std::uint64_t reads = 0, hits = 0, disk_us = 0, worst_us = 0, held = 0, ahead = 0;  // held: bytes en memoria; ahead: archivos traidos antes
    };
    Use use() const;
    const std::vector<std::string> &notes() const;  // qué mods se usan y cuáles no, para el registro
    std::size_t replaced() const;                   // archivos distintos de los originales
    std::size_t files() const;

private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
};

}
