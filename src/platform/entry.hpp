#pragma once

#include <filesystem>

// Lo define cada programa (src/app). Los argumentos llegan en UTF-8.
int platform_main(int argc, char **argv);

namespace platform {

std::filesystem::path program_folder();
// Si el programa no tiene dónde escribir sus mensajes (doble clic en Windows), los manda a este archivo.
void log_to(const std::filesystem::path &file);

}
