// Primer arranque: conseguir la ISO e instalar assets/.
#pragma once

#include "platform/platform.hpp"

#include <filesystem>
#include <functional>
#include <optional>
#include <string>
#include <vector>

namespace app {

struct SetupOptions {
    std::filesystem::path assets;              // carpeta de destino
    std::optional<std::filesystem::path> iso;  // --iso
    std::vector<std::filesystem::path> look_in;  // dónde buscar una ISO si no se dio
    bool headless = false;                     // sin ventanas: si falta la ISO, es un error
    platform::Backend backend = platform::Backend::automatic;
};

// true si assets/ quedó lista (o ya lo estaba). false si se canceló o falló; el motivo ya se mostró.
bool ensure_assets(const SetupOptions &options);

// Hace `work` en otro hilo con una ventana de avance (sin ventanas: en el registro). `work` llama a su argumento con lo hecho, de 0 a 1; devuelve false
// si se cerro la ventana. Falso si se cancelo; si `work` lanza, se vuelve a lanzar aca.
using Progress = std::function<bool(double)>;
bool with_progress(const SetupOptions &options, const std::string &what, const std::function<void(const Progress &)> &work);

}
