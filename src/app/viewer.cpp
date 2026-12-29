// saintseiya_viewer: reproduce la cámara y los luchadores de una pelea grabada (saintseiya --record) al ritmo de la pantalla, con y sin
// interpolación. Sirve para ver y medir src/interp y los dos backends de GPU antes de que el juego dibuje por este camino (etapa C).
#include "interp/recording.hpp"
#include "interp/timeline.hpp"
#include "platform/entry.hpp"
#include "platform/gpu.hpp"

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

namespace {

using interp::Vec3;
using platform::Vertex;

constexpr double kVideoFrame = 0.02;  // segundos por cuadro, PAL (50 Hz)
constexpr double kLongestGap = 0.5;   // las pausas de la grabación se acortan a esto

struct Color {
    std::uint8_t r, g, b, a = 255;
};
Vertex at(Vec3 p, Color c) { return {p.x, p.y, p.z, c.r, c.g, c.b, c.a}; }

// Caja en el espacio del luchador, con un color por cara y una «nariz» que marca hacia dónde mira (+z). El eje y del juego crece hacia abajo.
void box(std::vector<Vertex> &out, const interp::Mat4 &world, Vec3 low, Vec3 high, Color c) {
    const auto corner = [&](int i) { return interp::transform({i & 1 ? high.x : low.x, i & 2 ? high.y : low.y, i & 4 ? high.z : low.z}, world); };
    static constexpr int faces[6][4] = {{0, 1, 3, 2}, {5, 4, 6, 7}, {4, 0, 2, 6}, {1, 5, 7, 3}, {4, 5, 1, 0}, {2, 3, 7, 6}};
    static constexpr int shade[6] = {75, 100, 85, 85, 110, 50};
    for (int f = 0; f < 6; ++f) {
        const auto dim = [&](int v) { return static_cast<std::uint8_t>(std::min(255, v * shade[f] / 100)); };
        const Color tone{dim(c.r), dim(c.g), dim(c.b)};
        for (const int i : {0, 1, 2, 0, 2, 3}) out.push_back(at(corner(faces[f][i]), tone));
    }
}

// La proyección del juego es 1 / (2 tan) en vertical (F-0142); acá se usa la mitad del campo visual con la proporción de la ventana.
platform::Matrix projection(float half_fov, float aspect) {
    // MOD-HOOK: planos de recorte cercano y lejano del visor, en unidades del juego; half_fov en radianes.
    const float y = 1 / std::tan(half_fov), near = 2, far = 4000;
    return {{{y / aspect, 0, 0, 0}, {0, -y, 0, 0}, {0, 0, far / (far - near), 1}, {0, 0, -near * far / (far - near), 0}}};
}

int usage() {
    std::fprintf(stderr,
                 "saintseiya_viewer <grabación> [--backend auto|opengl] [--fps <límite>] [--interpolation on|off] [--seconds <n>] [--from <cuadro>]\n"
                 "  La grabación la hace: saintseiya --record <archivo>. --fps 0 quita el límite; sin --fps va al ritmo de la pantalla.\n"
                 "  Teclas: I interpolación, Espacio pausa. --seconds termina solo y escribe la medición.\n");
    return 2;
}

}

int platform_main(int argc, char **argv) {
    std::string file;
    platform::Backend backend = platform::Backend::automatic;
    double limit = -1, seconds = 0;
    std::uint64_t from = 0;
    bool interpolate = true;
    for (int i = 1; i < argc; ++i) {
        const std::string a = argv[i];
        const bool more = i + 1 < argc;
        if (a == "--backend" && more) {
            const auto b = platform::parse_backend(argv[++i]);
            if (!b) return usage();
            backend = *b;
        } else if (a == "--fps" && more) limit = std::atof(argv[++i]);
        else if (a == "--seconds" && more) seconds = std::atof(argv[++i]);
        else if (a == "--from" && more) from = std::strtoull(argv[++i], nullptr, 10);
        else if (a == "--interpolation" && more) interpolate = std::string(argv[++i]) != "off";
        else if (a.starts_with("--") || !file.empty()) return usage();
        else file = a;
    }
    if (file.empty()) return usage();

    try {
        const std::vector<interp::Recorded> fight = interp::load_recording(std::filesystem::path(std::u8string(file.begin(), file.end())));
        if (fight.empty()) throw std::runtime_error("la grabación está vacía");
        std::vector<double> when;  // a qué hora de la reproducción llega cada estado
        for (std::size_t i = 0; i < fight.size(); ++i)
            when.push_back(i ? when.back() + std::min(static_cast<double>(fight[i].frame - fight[i - 1].frame) * kVideoFrame, kLongestGap) : 0.0);
        double start = 0;
        for (std::size_t i = 0; i < fight.size() && fight[i].frame <= from; ++i) start = when[i];

        platform::WindowOptions options;
        options.title = "Interpolación";
        platform::Screen screen = platform::open_screen(options, backend);
        if (!screen.note.empty()) std::fprintf(stderr, "[gpu] %s\n", screen.note.c_str());
        const bool synced = screen.gpu->vsync(limit < 0);
        std::fprintf(stderr, "[gpu] %s; pantalla de %.0f Hz; sincronía vertical %s%s\n", screen.gpu->name().c_str(), screen.window->refresh_rate(),
                     limit < 0 ? "sí" : "no", synced ? "" : " (el sistema no dejó cambiarla)");

        interp::Timeline timeline;
        std::size_t next = 0;
        double clock = start, last = platform::seconds(), due = last;
        const double began = last;
        bool paused = false, first = true;
        std::uint64_t pictures = 0, changed = 0;
        interp::Frame shown;
        std::vector<Vertex> lines, solid;
        double told = last;
        std::uint64_t told_pictures = 0;
        while (screen.window->poll()) {
            const double now = platform::seconds();
            if (seconds > 0 && now - began >= seconds) break;
            if (screen.window->key_pressed("I")) interpolate = !interpolate;
            if (screen.window->key_pressed("Space")) paused = !paused;
            if (!paused) clock += now - last;
            last = now;
            if (clock > when.back() + 1) {  // vuelve a empezar
                clock = start;
                next = 0;
                first = true;
            }
            if (first) {
                while (next < when.size() && when[next] < clock) ++next;
                first = false;
            }
            for (; next < when.size() && when[next] <= clock; ++next) timeline.push(fight[next].state, when[next]);

            interp::Frame f = timeline.at(clock);
            if (f.valid && !interpolate) f = timeline.at(1e18);  // el último estado, tal cual: lo que muestra el juego hoy
            if (screen.gpu->begin(0.05f, 0.06f, 0.12f)) {
                if (f.valid) {
                    if (f.state.view != shown.state.view || !(f.state.fighters == shown.state.fighters)) ++changed;
                    lines.clear();
                    solid.clear();
                    const Vec3 middle = (interp::row(f.state.fighters[0].world, 3) + interp::row(f.state.fighters[1].world, 3)) * 0.5f;
                    const float cx = std::round(middle.x / 10) * 10, cz = std::round(middle.z / 10) * 10;
                    // Piso: lineas cada 10 unidades hasta 200 a cada lado, una de cada cinco mas clara.
                    for (int i = -20; i <= 20; ++i) {
                        const Color c = i % 5 ? Color{46, 54, 92} : Color{80, 92, 150};
                        const float d = static_cast<float>(i) * 10;
                        lines.push_back(at({cx + d, 0, cz - 200}, c)), lines.push_back(at({cx + d, 0, cz + 200}, c));
                        lines.push_back(at({cx - 200, 0, cz + d}, c)), lines.push_back(at({cx + 200, 0, cz + d}, c));
                    }
                    // MOD-HOOK: color y cajas de cada luchador (cuerpo, cabeza y nariz) en el visor.
                    constexpr Color tones[2] ={{232, 96, 96}, {92, 180, 240}};
                    for (std::size_t i = 0; i < 2; ++i) {
                        if (!f.state.fighters[i].address) continue;
                        const interp::Mat4 &world = f.state.fighters[i].world;
                        box(solid, world, {-2, -15, -1.2f}, {2, 0, 1.2f}, tones[i]);
                        box(solid, world, {-1.2f, -18, -1.2f}, {1.2f, -15.3f, 1.2f}, {236, 206, 170});
                        box(solid, world, {-0.4f, -17, 1.2f}, {0.4f, -16, 2.4f}, {250, 240, 120});
                    }
                    std::uint32_t w = 1, h = 1;
                    screen.window->size(w, h);
                    const platform::Matrix see = interp::multiply(f.state.view, projection(f.state.half_fov, static_cast<float>(w) / static_cast<float>(std::max(h, 1u))));
                    screen.gpu->draw(platform::Shape::lines, lines, see);
                    screen.gpu->draw(platform::Shape::triangles, solid, see);
                    shown = f;
                }
                screen.gpu->end();
                ++pictures;
            }
            if (limit > 0) {
                due = std::max(due + 1 / limit, platform::seconds() - 1 / limit);
                platform::sleep_until(due);
            }
            if (now - told >= 0.5) {
                char title[160];
                std::snprintf(title, sizeof title, "%.0f cuadros por segundo - interpolación %s (I) - %s", static_cast<double>(pictures - told_pictures) / (now - told),
                              interpolate ? "encendida" : "apagada", screen.gpu->name().c_str());
                screen.window->title(title);
                told = now, told_pictures = pictures;
            }
        }
        const double total = platform::seconds() - began;
        std::fprintf(stderr, "[viewer] interpolación %s: %.1f cuadros por segundo, %.1f distintos por segundo, %llu cortes\n", interpolate ? "encendida" : "apagada",
                     static_cast<double>(pictures) / total, static_cast<double>(changed) / total, static_cast<unsigned long long>(timeline.stats().cuts));
        return 0;
    } catch (const std::exception &e) {
        std::fprintf(stderr, "error: %s\n", e.what());
        return 1;
    }
}
