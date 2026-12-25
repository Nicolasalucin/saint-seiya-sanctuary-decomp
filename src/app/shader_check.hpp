// Los sombreadores que trae un mod (shaders/): un error en el texto cerraria el juego al dibujar, asi que se prueban antes de usarlos.
#pragma once

#include "app/setup.hpp"
#include "platform/platform.hpp"

#include <filesystem>
#include <functional>
#include <string>
#include <vector>

namespace app {

// El primero de `files` que sirve, o vacio (queda el del programa). Lo que no sirve se avisa en el registro.
// gs.wgsl: corre unos cuadros en otro proceso de este programa; lo que paso la prueba queda anotado en `cache` y no se repite.
// `set` le dice al juego que archivo usar (vacio: el del programa); la prueba lo hereda.
std::filesystem::path usable_gs_shader(const SetupOptions &options, const std::vector<std::filesystem::path> &files, const std::filesystem::path &cache,
                                       const std::function<void(const std::string &)> &set);
// blit.wgsl (el ultimo paso, hasta la ventana): se arma aca mismo con la placa.
std::filesystem::path usable_screen_shader(const SetupOptions &options, const std::vector<std::filesystem::path> &files, bool low_power);

}  // namespace app
