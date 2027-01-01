// Los mods activos, listos para el juego: los sonidos .ogg y .wav pasados al formato del disco y las imágenes .png reconocidas en la GPU.
#pragma once

#include "app/setup.hpp"
#include "assets/asset_disc.hpp"
#include "mods/cascade.hpp"
#include "music/jukebox.hpp"

#include <cstdint>
#include <filesystem>
#include <memory>
#include <string>
#include <vector>

namespace app {

struct ActiveMods {
    mods::Plan plan;
    assets::AssetDisc::Replacements files;  // para AssetDisc: los archivos que van tal cual y los sonidos convertidos
    std::uint64_t id = 0;                   // de todo lo que cambia el disco (las imágenes no): los dos jugadores de ONLINE tienen que tener el mismo. 0: nada
};

// Cada sonido se convierte una vez, con los canales y la frecuencia del original, y queda en `cache`. Lo que no se puede usar se anota y queda el original.
// Con `purge`, borra de `cache` lo que ya no usa nadie. false si el jugador cerró la ventana de avance.
bool prepare_mods(const SetupOptions &options, const std::filesystem::path &folder, const std::vector<std::string> &names, const std::filesystem::path &cache, bool purge,
                  ActiveMods &out);

// La musica que se puede elegir en la seleccion de escenario (src/music): la del disco, tal como la dejan los mods, y la de la carpeta bgm/ de cada mod activo.
// chosen: la clave `pista` del ini. everything: la clave `bgm_show_all`. longest: segundos de cada pista que se cargan en memoria (0,2 MB por segundo).
// Los titulos se pueden cambiar en <folder>/bgm_titulos.json.
std::unique_ptr<music::Jukebox> make_jukebox(const std::filesystem::path &assets, const std::filesystem::path &folder, const std::vector<std::string> &names, const ActiveMods &mods,
                                             const std::string &chosen, bool everything, std::uint32_t longest);

// MOD-HOOK: la preparacion de sonidos, bancos de gritos e imagenes de los mods esta en mods_host.cpp.
// Le pasa a la GPU las imágenes .png de los mods. Antes de ps2::init_graphics().
void use_pictures(const mods::Plan &plan);

// Voz «Latino» (F-0172): si <memcard>.voz dice «latino», los mods de `folder` con el archivo VOZ_LATINA pasan al frente de
// `names` (y se agregan si faltaban). Con otra voz o sin elegir, `names` queda igual. `off`: los que el jugador apago en el launcher.
void latino_voice(const std::filesystem::path &card, const std::filesystem::path &folder, std::vector<std::string> &names, const std::vector<std::string> &off = {});

// true si el TITLE/MSG_OPTION.BIN de los mods trae en cada idioma la línea 66 («Latino»): entonces Opciones > Voz la ofrece.
bool latino_voice_label(const ActiveMods &mods);

// --export-mod-base. false si se canceló.
bool export_mods(const SetupOptions &options, const std::filesystem::path &folder);

}
