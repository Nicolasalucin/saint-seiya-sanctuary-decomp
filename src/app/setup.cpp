#include "setup.hpp"

#include "assets/install.hpp"
#ifdef __ANDROID__
#include "platform/android.hpp"
#else
#include "platform/gpu.hpp"
#endif

#include <atomic>
#include <cstdio>
#include <exception>
#include <thread>

namespace app {

namespace {

// MOD-HOOK: titulo de las ventanas de instalacion y avance.
constexpr const char *kTitle = "Saint Seiya: The Sanctuary";

bool install_headless(const std::filesystem::path &iso, const std::filesystem::path &assets_folder) {
    int shown = -1;
    try {
        assets::install(iso, assets_folder, assets::saint_seiya(), [&](double done, const std::string &) {
            if (const int now = static_cast<int>(done * 100); now != shown) std::fprintf(stderr, "[assets] instalando: %d %%\n", shown = now), std::fflush(stderr);
            return true;
        });
        return true;
    } catch (const std::exception &e) {
        std::fprintf(stderr, "[assets] %s\n", e.what());
        return false;
    }
}

#ifdef __ANDROID__
// La barra de avance es del sistema (JuegoActivity.progreso): sin placa ni sombreadores antes de que empiece el juego.
bool bar(platform::Window &window, const std::string &what, const std::function<void(const Progress &)> &work) {
    std::atomic<double> done{0};
    std::atomic<bool> stop{false}, finished{false};
    std::exception_ptr failed;
    std::thread worker([&] {
        try {
            work([&](double d) { return done = d, !stop; });
        } catch (...) {
            failed = std::current_exception();
        }
        finished = true;
    });
    int shown = -1;
    while (!finished) {
        if (!window.poll()) stop = true;
        if (const int now = static_cast<int>(done * 1000); now != shown) platform::android::progress(what, done), shown = now;
        platform::sleep_until(platform::seconds() + 0.03);
    }
    worker.join();
    platform::android::progress(what, -1);
    if (stop) return false;
    if (failed) std::rethrow_exception(failed);
    return true;
}
platform::WindowOptions plain_window() {
    platform::WindowOptions window;
    window.title = kTitle;
    window.fullscreen = true;
    return window;
}
#else
// El trabajo va en otro hilo y la ventana sigue viva, con una barra de avance. Cerrarla cancela.
bool bar(platform::Screen &screen, const std::string &what, const std::function<void(const Progress &)> &work) {
    std::atomic<double> done{0};
    std::atomic<bool> stop{false}, finished{false};
    std::exception_ptr failed;
    std::thread worker([&] {
        try {
            work([&](double d) { return done = d, !stop; });
        } catch (...) {
            failed = std::current_exception();
        }
        finished = true;
    });
    const platform::Matrix flat{{{1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0}, {0, 0, 0, 1}}};
    // Rectangulo centrado en vertical: coordenadas de -1 a 1 (matriz identidad), h = media altura, z menor = delante.
    const auto box = [&](float x0, float x1, float h, std::array<std::uint8_t, 3> c, float z) {
        const auto v = [&](float x, float y) { return platform::Vertex{x, y, z, c[0], c[1], c[2], 255}; };
        const platform::Vertex quad[] = {v(x0, -h), v(x1, -h), v(x1, h), v(x0, -h), v(x1, h), v(x0, h)};
        screen.gpu->draw(platform::Shape::triangles, quad, flat);
    };
    int shown = -1;
    while (!finished) {
        if (!screen.window->poll()) stop = true;
        if (const int now = static_cast<int>(done * 100); now != shown) screen.window->title(std::string(kTitle) + " - " + what + " " + std::to_string(now) + " %"), shown = now;
        // MOD-HOOK: colores y medidas de la barra de avance (fondo, marco, hueco y relleno, en ese orden).
        if (screen.gpu->begin(0.04f, 0.05f, 0.10f)) {
            box(-0.71f, 0.71f, 0.065f, {200, 160, 70}, 0.9f);
            box(-0.70f, 0.70f, 0.050f, {20, 24, 48}, 0.5f);
            box(-0.70f, -0.70f + 1.40f * static_cast<float>(done.load()), 0.050f, {240, 205, 110}, 0.1f);
            screen.gpu->end();
        }
        platform::sleep_until(platform::seconds() + 0.005);  // también con la sincronía vertical apagada
    }
    worker.join();
    if (stop) return false;
    if (failed) std::rethrow_exception(failed);
    return true;
}

bool install_in_window(const std::filesystem::path &iso, const SetupOptions &o, platform::Screen &screen) {
    try {
        return bar(screen, "instalando", [&](const Progress &progress) {
            assets::install(iso, o.assets, assets::saint_seiya(), [&](double d, const std::string &) { return progress(d); });
        });
    } catch (const std::exception &e) {
        std::fprintf(stderr, "[assets] %s\n", e.what());
        platform::message(screen.window.get(), true, "No se pudo instalar", e.what());
        return false;
    }
}

platform::Screen small_window(const std::string &title, const SetupOptions &o) {
    platform::WindowOptions window;
    window.title = title;
    // MOD-HOOK: tamano en pixeles de la ventana de instalacion y avance.
    window.width = 720;
    window.height = 200;
    platform::Screen screen = platform::open_screen(window, o.backend);
    if (!screen.note.empty()) std::fprintf(stderr, "[gpu] %s\n", screen.note.c_str());
    return screen;
}
#endif

}

bool with_progress(const SetupOptions &o, const std::string &what, const std::function<void(const Progress &)> &work) {
    if (!o.headless) {
#ifdef __ANDROID__
        platform::Window window(plain_window());
        return bar(window, what, work);
#else
        platform::Screen screen = small_window(std::string(kTitle) + " - " + what, o);
        return bar(screen, what, work);
#endif
    }
    // Sin ventana: una linea en el registro cada 10 %; no se puede cancelar.
    int shown = 0;
    work([&](double done) {
        if (const int now = static_cast<int>(done * 10); now > shown) std::fprintf(stderr, "[mods] %s: %d %%\n", what.c_str(), (shown = now) * 10);
        return true;
    });
    return true;
}

bool ensure_assets(const SetupOptions &o) {
    if (assets::installed(o.assets)) return true;
    std::optional<std::filesystem::path> iso = o.iso;
    if (!iso) iso = assets::find_iso(o.look_in, assets::saint_seiya());
    if (iso) std::fprintf(stderr, "[assets] falta %s: se instala desde %s\n", assets::utf8(o.assets.filename()).c_str(), assets::utf8(iso->filename()).c_str());
    if (o.headless) {
        if (iso) return install_headless(*iso, o.assets);
        std::fprintf(stderr, "[assets] no hay una instalación en %s ni una ISO del juego cerca: indicala con --iso <archivo>\n", assets::utf8(o.assets).c_str());
        return false;
    }
#ifdef __ANDROID__
    platform::Window window(plain_window());
    for (;;) {
        if (!iso) {
            platform::message(&window, false, "Hace falta tu copia del juego",
                              "Elegí la imagen .iso de tu disco de Saint Seiya: The Sanctuary (PS2 europeo, SLES-53201).\n\n"
                              "Se copia una sola vez a la carpeta de la app (1,7 GB) y después ya no se necesita.");
            iso = platform::ask_for_iso(window, {});
            if (!iso) return false;
        }
        try {
            return bar(window, "Instalando el juego", [&](const Progress &progress) {
                assets::install(*iso, o.assets, assets::saint_seiya(), [&](double d, const std::string &) { return progress(d); });
            });
        } catch (const std::exception &e) {  // otra imagen, una copia cortada o sin espacio: se dice y se puede elegir de nuevo
            std::fprintf(stderr, "[assets] %s\n", e.what());
            platform::message(&window, true, "No se pudo instalar", e.what());
            iso.reset();
        }
    }
#else
    platform::Screen screen = small_window(std::string(kTitle) + " - primera vez", o);
    if (!iso) {
        platform::message(screen.window.get(), false, "Hace falta tu copia del juego",
                          "Elegí la imagen .iso de tu disco de Saint Seiya: The Sanctuary (PS2 europeo, SLES-53201).\n\n"
                          "Se copia una sola vez a la carpeta assets (1,7 GB) y después ya no se necesita.");
        iso = platform::ask_for_iso(*screen.window, o.look_in.empty() ? std::filesystem::path() : o.look_in.front());
        if (!iso) return false;
    }
    return install_in_window(*iso, o, screen);
#endif
}

}
