// Lo mínimo para las pruebas nativas: CHECK sigue después de un fallo y finish() da el código de salida.
#pragma once

#include <cstdio>
#include <string>

inline int g_checks = 0, g_failed = 0;

#define CHECK(condition)                                                                        \
    do {                                                                                        \
        ++g_checks;                                                                             \
        if (!(condition)) ++g_failed, std::printf("%s:%d: %s\n", __FILE__, __LINE__, #condition); \
    } while (0)

// `what` tiene que lanzar una excepción cuyo texto contenga `text`.
template <typename F>
void check_throws(const char *file, int line, const std::string &text, F what) {
    ++g_checks;
    try {
        what();
        ++g_failed, std::printf("%s:%d: no lanzó nada (se esperaba \"%s\")\n", file, line, text.c_str());
    } catch (const std::exception &e) {
        if (std::string(e.what()).find(text) == std::string::npos) ++g_failed, std::printf("%s:%d: lanzó \"%s\" (se esperaba \"%s\")\n", file, line, e.what(), text.c_str());
    }
}
#define CHECK_THROWS(text, ...) check_throws(__FILE__, __LINE__, text, [&] { __VA_ARGS__; })

inline int finish() {
    std::printf("%d comprobaciones, %d fallas\n", g_checks, g_failed);
    return g_failed ? 1 : 0;
}
