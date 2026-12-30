// Punto de entrada de los programas con ventana: SDL resuelve el de cada sistema (WinMain, Android) y entrega los argumentos en UTF-8.
#include "entry.hpp"

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include <cstdio>
#ifdef _WIN32
#include <io.h>
#endif
#ifdef __ANDROID__
#include "android.hpp"
#endif

namespace platform {

std::filesystem::path program_folder() {
#ifdef __ANDROID__
    return android::files();
#else
    const char *base = SDL_GetBasePath();
    const std::string text = base ? base : "./";
    return std::filesystem::path(std::u8string(text.begin(), text.end()));
#endif
}

void log_to(const std::filesystem::path &file) {
#ifdef _WIN32
    // Un programa de ventana abierto con doble clic no tiene salida de errores; desde una consola o con redirección, sí.
    if (_fileno(stderr) >= 0 && _get_osfhandle(_fileno(stderr)) >= 0) return;
    std::error_code error;
    std::filesystem::create_directories(file.parent_path(), error);
    if (_wfreopen(file.c_str(), L"w", stderr)) std::setvbuf(stderr, nullptr, _IONBF, 0);
#elif defined(__ANDROID__)
    android::log_to(file);
#else
    (void)file;
#endif
}

}

int main(int argc, char **argv) {
    const int code = platform_main(argc, argv);
    SDL_Quit();
    return code;
}
