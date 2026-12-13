// Las teclas se guardan con el nombre que da SDL2 (el launcher) y las lee SDL3 (el juego), que comparten la tabla de nombres: las de fábrica
// y cada tecla que se puede pulsar tienen que volver a su código.
#include <SDL.h>

#include <cstdio>
#include <string>

#include "../src/core.h"

int main(int, char **) {
    int failures = 0;
    for (const launcher::KeyButton &b : launcher::kButtons)
        if (SDL_GetScancodeFromName(b.key) == SDL_SCANCODE_UNKNOWN) std::fprintf(stderr, "FALLA: %s no es un nombre de SDL\n", b.key), ++failures;
    int named = 0;
    for (int code = SDL_SCANCODE_A; code < SDL_NUM_SCANCODES; ++code) {
        const std::string name = SDL_GetScancodeName(static_cast<SDL_Scancode>(code));
        if (name.empty()) continue;
        ++named;
        const SDL_Scancode back = SDL_GetScancodeFromName(name.c_str());
        if (back != code && SDL_GetScancodeName(back) != name) std::fprintf(stderr, "FALLA: «%s» vuelve a %d en vez de %d\n", name.c_str(), back, code), ++failures;
    }
    if (named < 100) std::fprintf(stderr, "FALLA: solo %d teclas con nombre\n", named), ++failures;
    if (!failures) std::printf("teclas: %d nombres de ida y vuelta\n", named);
    return failures ? 1 : 0;
}
