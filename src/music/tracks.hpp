// Las pistas que se pueden elegir en la selección de escenario: las del disco del jugador y las que agregan los mods (mods/<mod>/bgm/). Acá no hay sonido: qué archivo es
// cada una, cómo se llama, dónde se repite y qué archivos de música del juego se pueden cambiar.
#pragma once

#include <cstdint>
#include <filesystem>
#include <map>
#include <string>
#include <vector>

namespace music {

struct Track {
    std::string id;     // no cambia y no lleva rutas: "disco:B100" o "<id del mod>:<pista>". Es lo que se guarda en el ini y lo que viaja en ONLINE
    std::string title;  // lo que se lee en la barra
    std::filesystem::path file;
    double loop_start = 0, loop_end = 0;  // segundos; loop_end 0: los puntos del propio archivo, o entero si no los trae
    double volume = 0;                    // 0: se la empareja sola con la música del disco; si no, de 0 a 2
    bool draws = true;                    // entra en el sorteo de «Aleatorio»
    bool listed = true;                   // está en la lista de todos los días; las demás, con bgm_show_all. Una que no está se puede pedir igual por su id
};

// ---- la música del juego: su lugar en DATA/AFSDATA.AFS, contando desde 1 -------------------------------------------------------------------------------
constexpr std::uint32_t kMenu = 62, kSelection = 63, kTitle = 102;  // B01, B02 (la selección de personajes y la de escenario) y B50
constexpr bool of_a_menu(std::uint32_t file) { return file == kMenu || file == kSelection || file == kTitle; }
// Las que suenan de fondo en una pelea: B150 a B153, B03 a B31 y B51 a B54. MOD-HOOK: cuáles se cambian por la pista elegida; las escenas, los finales, el título y los
// menús quedan como son.
constexpr bool of_a_fight(std::uint32_t file) { return (file >= 49 && file <= 52) || (file >= 64 && file <= 101) || (file >= 103 && file <= 106); }

// Primero la música de fondo de verdad (16 pistas: se repiten, duran 45 segundos o más y no son copia de otra) y después las otras 157, sin `listed`: escenas, fanfarrias, menús, cortes.
// `bgm`: la carpeta DATA/AFSDATA/BGM de la instalación. `replaced`: lo que cambian los mods (ruta del juego en minúsculas -> archivo): la lista suena como suena el juego.
std::vector<Track> disc_tracks(const std::filesystem::path &bgm, const std::map<std::string, std::filesystem::path> &replaced = {});

// Las de un mod. `mod`: su carpeta; `id`: su nombre estable. Sin tracks.json, cada sonido de bgm/ es una pista con el nombre del archivo. Lo que no sirve se saltea y se
// dice en `notes`; nunca corta.
std::vector<Track> mod_tracks(const std::filesystem::path &mod, const std::string &id, std::vector<std::string> &notes);

// mods/bgm_titulos.json: {"B18": "Mi título", "mi-mod:pista": "Otro"}. Cambia lo que se lee en la barra; los nombres son los del disco o los ids. Si no está, nada.
void rename_tracks(std::vector<Track> &tracks, const std::filesystem::path &file, std::vector<std::string> &notes);

constexpr std::size_t kMostTracks = 500;  // por mod

}  // namespace music
