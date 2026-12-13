// Instalación: de la ISO del usuario a la carpeta assets/ (docs/ARCHITECTURE_NATIVE.md, sección 4).
#pragma once

#include "iso9660.hpp"

#include <map>
#include <optional>

namespace assets {

// Qué disco se espera: volumen y SHA-256 de cada archivo.
struct KnownDisc {
    std::string volume, program, afs;          // program y afs: rutas dentro del disco
    std::map<std::string, std::string> files;  // ruta -> sha256 en minúsculas
    std::string program_sha1, program_md5;     // del ejecutable, como los publica redump; vacíos: no se miran
};
const KnownDisc &saint_seiya();  // SLES-53201, de config/manifest.sha256 (known_disc.cpp, lo arma CMake)

inline constexpr const char *kManifest = "disc_manifest.tsv";
inline constexpr const char *kMeta = "disc_meta.bin";
inline constexpr const char *kMods = "mods";

// true si la carpeta tiene una instalación terminada (el manifiesto se escribe al final).
bool installed(const std::filesystem::path &folder);

// Busca en estas carpetas, en orden, una .iso cuyo volumen sea el esperado.
std::optional<std::filesystem::path> find_iso(const std::vector<std::filesystem::path> &folders, const KnownDisc &known);

// Avance: hecho de 0 a 1 y qué está haciendo. Devolver false cancela.
using Progress = std::function<bool(double done, const std::string &what)>;

// Extrae la imagen en `folder`, que no puede existir con contenido (salvo mods/, que se conserva). Todo se escribe en "<folder>.parcial" y se
// renombra al final. Lanza Error si la imagen no es la esperada, falta espacio, algo no se puede escribir o se cancela.
void install(const std::filesystem::path &iso, const std::filesystem::path &folder, const KnownDisc &known, const Progress &progress = {});

}
