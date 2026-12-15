#include "app/vu1_bench.hpp"

#include "assets/sha256.hpp"

#include <algorithm>
#include <chrono>
#include <cstdio>
#include <fstream>
#include <map>
#include <mutex>
#include <string>
#include <vector>

namespace app::vu1_bench {

namespace {

struct State {
    std::filesystem::path report;
    std::mutex mutex;  // XGKICK llega del hilo del VU1
    assets::Sha256 kicks;
    std::uint64_t kick_count = 0, kick_bytes = 0, starts = 0;
    struct Program {
        std::uint64_t starts = 0, ns = 0, draws = 0;  // draws: XGKICK con algo más que un tag suelto
    };
    std::map<std::uint64_t, Program> programs;  // por clave
    std::uint64_t current = 0;                  // clave del programa que está corriendo
    std::uint64_t vu1_ns = 0;                   // tiempo de VU1 del cuadro en curso, sin XGKICK
    std::vector<double> frame_times, vu1_times;  // ms de cada cuadro medido
    std::map<std::uint32_t, std::string> pictures;    // cuadro pedido -> SHA-256 de la primera imagen desde ese cuadro
    std::chrono::steady_clock::time_point last{};
    std::uint64_t frames = 0, max_frame = 0;
    double max_ms = 0;
};

State *g_state = nullptr;  // no se libera: el hilo del VU1 no termina nunca

// "max", "average" y "p95" (el valor que solo supera un cuadro de cada veinte) de unos tiempos.
void write_times(std::ostream &f, std::vector<double> values) {
    std::sort(values.begin(), values.end());
    double total = 0;
    for (const double v : values) total += v;
    const std::size_t n = values.size();
    f << "\"max\": " << (n ? values.back() : 0.0) << ", \"average\": " << (n ? total / static_cast<double>(n) : 0.0) << ", \"p95\": "
      << (n ? values[(n * 95 + 99) / 100 - 1] : 0.0);
}

}

void start(const std::filesystem::path &report) {
    g_state = new State;
    g_state->report = report;
}

void vu1_start(std::uint64_t key) {
    if (!g_state) return;
    const std::lock_guard lock(g_state->mutex);
    ++g_state->starts;
    ++g_state->programs[key].starts;
    g_state->current = key;
}

void vu1_end(std::uint64_t key, std::uint64_t ns) {
    if (!g_state) return;
    const std::lock_guard lock(g_state->mutex);
    g_state->vu1_ns += ns;
    g_state->programs[key].ns += ns;
}

void xgkick(const std::uint8_t *bytes, std::size_t size) {
    if (!g_state) return;
    const std::lock_guard lock(g_state->mutex);
    ++g_state->kick_count;
    if (size > 16) ++g_state->programs[g_state->current].draws;
    g_state->kick_bytes += size;
    g_state->kicks.add(bytes, size);
}

void vblank() {
    if (!g_state) return;
    const auto now = std::chrono::steady_clock::now();
    const std::lock_guard lock(g_state->mutex);
    if (g_state->frames++) {
        const double ms = std::chrono::duration<double, std::milli>(now - g_state->last).count();
        g_state->frame_times.push_back(ms);
        g_state->vu1_times.push_back(static_cast<double>(g_state->vu1_ns) / 1e6);
        if (ms > g_state->max_ms) g_state->max_ms = ms, g_state->max_frame = g_state->frames;
    }
    g_state->vu1_ns = 0;
    g_state->last = now;
}

void picture(std::uint32_t frame, const std::uint32_t *rgba, std::uint32_t width, std::uint32_t height) {
    if (!g_state) return;
    for (const std::uint32_t wanted : {30u, 60u, 90u}) {
        if (frame < wanted || g_state->pictures.contains(wanted)) continue;
        assets::Sha256 sum;
        sum.add(rgba, std::size_t{width} * height * 4);
        g_state->pictures[wanted] = sum.hex();
    }
}

bool finish() {
    if (!g_state) return true;
    const std::lock_guard lock(g_state->mutex);
    std::error_code error;
    std::filesystem::create_directories(g_state->report.parent_path(), error);
    std::ofstream f(g_state->report, std::ios::trunc);
    f << "{\n  \"frames\": " << g_state->frames << ",\n  \"vu1_starts\": " << g_state->starts << ",\n  \"programs\": {";
    const char *comma = "";
    for (const auto &[key, program] : g_state->programs) {
        char name[20];
        std::snprintf(name, sizeof name, "%016llX", static_cast<unsigned long long>(key));
        f << comma << "\n    \"" << name << "\": {\"starts\": " << program.starts << ", \"ms\": " << static_cast<double>(program.ns) / 1e6
          << ", \"draws\": " << program.draws << "}";
        comma = ",";
    }
    f << "\n  },\n  \"xgkick\": {\"count\": " << g_state->kick_count << ", \"bytes\": " << g_state->kick_bytes << ", \"sha256\": \"" << assets::Sha256(g_state->kicks).hex()
      << "\"},\n  \"framebuffer_sha256\": {";
    comma = "";
    for (const auto &[frame, hash] : g_state->pictures) {
        f << comma << "\"" << frame << "\": \"" << hash << "\"";
        comma = ", ";
    }
    f << "},\n  \"frame_ms\": {\"max_frame\": " << g_state->max_frame << ", ";
    write_times(f, g_state->frame_times);
    f << "},\n  \"vu1_frame_ms\": {";
    write_times(f, g_state->vu1_times);
    f << "}\n}\n";
    f.flush();
    return static_cast<bool>(f);
}

}
