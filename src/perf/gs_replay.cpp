// ss_gs_replay: dibuja de nuevo una traza del GS (SS_GS_TRACE_OUT) sin arrancar el juego, mide y compara los dos dibujadores (docs/PERF_PHASE1_BASELINE.md).
#include "perf/image_diff.hpp"
#include "perf/inspect.hpp"

#include "ps2/gs_replay.hpp"
#include "ps2/system.hpp"
#include "ps2/texture_mods.hpp"

#include <algorithm>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <map>
#include <string>
#include <vector>

#ifdef _WIN32
#include <process.h>
#else
#include <sys/wait.h>
#include <unistd.h>
#endif

namespace {

namespace replay = ps2::gs::replay;
using Clock = std::chrono::steady_clock;

constexpr std::uint32_t kPresent = 6;  // gs/queue.hpp: el mensaje que cierra una imagen

int usage() {
    std::fprintf(stderr,
                 "ss_gs_replay <traza> [opciones]\n"
                 "  --renderer ref|fast|both  con cuál dibujar (both: los dos, y compara sus imágenes)\n"
                 "  --repeat <n>              pasadas de medición por dibujador (3)\n"
                 "  --tolerance <n>           cuánto puede cambiar un canal sin contar como distinto (0)\n"
                 "  --set NOMBRE=valor        cambia una variable de la traza (se puede repetir)\n"
                 "  --texture-mods <lista>    con los mods de texturas que anotó el juego (SS_TEXTURE_MODS_OUT)\n"
                 "  --out <carpeta>           ahí van el informe, las imágenes con --images y los mapas de diferencias\n"
                 "  --images                  guarda las imágenes\n"
                 "ss_gs_replay <traza> --inspect --summary | --frame <cuadro> | --event <cuadro>:<seq>\n"
                 "  quien pidio cada cosa: --summary dibuja una vuelta y agrupa las texturas y paletas repetidas y los cortes de pase;\n"
                 "  --frame y --event solo leen la traza (cuadro: el numero de la consola o el de la imagen, desde 0)\n"
                 "ss_gs_replay --compare <a.ppm> <b.ppm> [--tolerance <n>] [--out <carpeta>]\n");
    return 2;
}

double at_share(std::vector<double> v, double share) {
    if (v.empty()) return 0;
    std::sort(v.begin(), v.end());
    return v[std::min(v.size() - 1, static_cast<std::size_t>(share * static_cast<double>(v.size() - 1) + 0.5))];
}

struct Run {
    std::string name;
    std::vector<perf::Picture> images;
    std::vector<double> drawing, finished, gpu;
    std::map<std::string, double> counts;  // por imagen
    double seconds = 0, vram_mb = 0;
};

// Los dibujadores reparten la memoria de la placa al empezar y cada uno a su manera: con `both`, `fast` corre en otro proceso (el mismo programa con
// --result) y deja ahi lo medido y sus imagenes.
template <class T> bool put(std::FILE *f, const T *v, std::size_t n) { return std::fwrite(v, sizeof *v, n, f) == n; }
template <class T> bool get(std::FILE *f, T *v, std::size_t n) { return std::fread(v, sizeof *v, n, f) == n; }
bool put(std::FILE *f, const std::vector<double> &v) {
    const std::uint64_t n = v.size();
    return put(f, &n, 1) && put(f, v.data(), v.size());
}
bool get(std::FILE *f, std::vector<double> &v) {
    std::uint64_t n = 0;
    if (!get(f, &n, 1) || n > 1u << 24) return false;
    v.resize(static_cast<std::size_t>(n));
    return get(f, v.data(), v.size());
}
bool write_result(const std::string &file, const Run &r) {
    std::FILE *f = std::fopen(file.c_str(), "wb");
    if (!f) return false;
    const double head[2] = {r.seconds, r.vram_mb};
    bool good = put(f, head, 2) && put(f, r.drawing) && put(f, r.finished) && put(f, r.gpu);
    std::vector<double> numbers;
    for (const auto &[name, n] : r.counts) numbers.push_back(n);  // los mismos nombres en el mismo orden: es el mismo programa
    const std::uint64_t images = r.images.size();
    good = good && put(f, numbers) && put(f, &images, 1);
    for (const auto &[name, n] : r.counts) {
        char text[64] = {};
        std::snprintf(text, sizeof text, "%s", name.c_str());
        good = good && put(f, text, sizeof text);
    }
    for (const perf::Picture &p : r.images) {
        const std::uint32_t size[2] = {p.width, p.height};
        good = good && put(f, size, 2) && put(f, p.rgba.data(), p.rgba.size());
    }
    return !std::fclose(f) && good;
}
bool read_result(const std::string &file, Run &r) {
    std::FILE *f = std::fopen(file.c_str(), "rb");
    if (!f) return false;
    double head[2];
    std::vector<double> numbers;
    std::uint64_t images = 0;
    bool good = get(f, head, 2) && get(f, r.drawing) && get(f, r.finished) && get(f, r.gpu) && get(f, numbers) && get(f, &images, 1) && images < 100000;
    if (good) r.seconds = head[0], r.vram_mb = head[1];
    for (std::size_t i = 0; i < numbers.size() && good; ++i) {
        char text[64];
        good = get(f, text, sizeof text);
        if (good) text[63] = 0, r.counts[text] = numbers[i];
    }
    for (std::uint64_t i = 0; i < images && good; ++i) {
        std::uint32_t size[2];
        good = get(f, size, 2) && size[0] <= 8192 && size[1] <= 8192;
        if (!good) break;
        perf::Picture p{size[0], size[1], std::vector<std::uint32_t>(std::size_t{size[0]} * size[1])};
        good = get(f, p.rgba.data(), p.rgba.size());
        r.images.push_back(std::move(p));
    }
    std::fclose(f);
    return good;
}
int run_again(const char *self, std::vector<std::string> args) {
    args.insert(args.begin(), self);
#ifdef _WIN32
    for (std::string &a : args) a = '"' + a + '"';  // _spawnv junta los argumentos con espacios
#endif
    std::vector<const char *> v;
    for (const std::string &a : args) v.push_back(a.c_str());
    v.push_back(nullptr);
    std::fflush(nullptr);
#ifdef _WIN32
    return static_cast<int>(_spawnv(_P_WAIT, self, v.data()));
#else
    int status = 1;
    if (const pid_t pid = fork(); !pid) execv(self, const_cast<char *const *>(v.data())), _exit(127);
    else if (pid > 0) waitpid(pid, &status, 0);
    return status;
#endif
}

void say(const perf::Difference &d) {
    std::printf("%llu de %llu pixeles (%.4f %%), max %d, MAE %.5f, RMSE %.5f, SSIM %.6f", static_cast<unsigned long long>(d.different), static_cast<unsigned long long>(d.pixels), d.percent(), d.max_delta, d.mae,
                d.rmse, d.ssim);
}

// Las diferencias de cada imagen; guarda el mapa de las que pasan la tolerancia. Devuelve cuántas son.
std::size_t compare(const Run &a, const std::vector<perf::Picture> &b, const char *what, int tolerance, const std::string &out) {
    std::size_t bad = 0, touched = 0;
    perf::Difference worst;
    for (std::size_t i = 0; i < a.images.size(); ++i) {
        const perf::Difference d = perf::compare(a.images[i], b[i], tolerance);
        touched += !d.equal();
        if (d.different >= worst.different && !d.equal()) worst = d;
        if (d.same_size && !d.different) continue;
        ++bad;
        if (!out.empty() && bad <= 16) perf::save_png(out + "/dif_" + what + "_" + std::to_string(i) + ".png", perf::difference_map(a.images[i], b[i]));
    }
    std::printf("%s: %zu de %zu imagenes distintas", what, touched, a.images.size());
    if (touched) std::printf(" (%zu pasan la tolerancia); la peor: ", bad), say(worst);
    std::printf("\n");
    return bad;
}

}  // namespace

int main(int argc, char **argv) {
    std::string file, out, which = "both", other, mods, frame, event, result;
    std::vector<std::pair<std::string, std::string>> over;
    int repeat = 3, tolerance = 0;
    bool images = false, only_compare = false, inspect = false, summary = false;
    for (int i = 1; i < argc; ++i) {
        const std::string a = argv[i];
        const bool more = i + 1 < argc;
        if (a == "--renderer" && more) which = argv[++i];
        else if (a == "--repeat" && more) repeat = std::max(1, std::atoi(argv[++i]));
        else if (a == "--tolerance" && more) tolerance = std::atoi(argv[++i]);
        else if (a == "--out" && more) out = argv[++i];
        else if (a == "--texture-mods" && more) mods = argv[++i];
        else if (a == "--result" && more) result = argv[++i];  // solo lo usa `both`
        else if (a == "--images") images = true;
        else if (a == "--inspect") inspect = true;
        else if (a == "--summary") summary = true;
        else if (a == "--frame" && more) frame = argv[++i];
        else if (a == "--event" && more) event = argv[++i];
        else if (a == "--compare") only_compare = true;
        else if (a == "--set" && more) {
            const std::string v = argv[++i];
            const std::size_t eq = v.find('=');
            if (eq == std::string::npos || !eq) return usage();
            over.emplace_back(v.substr(0, eq), v.substr(eq + 1));
        } else if (a[0] == '-') return usage();
        else if (file.empty()) file = a;
        else if (only_compare && other.empty()) other = a;
        else return usage();
    }
    if (file.empty() || (which != "ref" && which != "fast" && which != "both") || only_compare == other.empty() || inspect != (summary + !frame.empty() + !event.empty() == 1)) return usage();
    if (!out.empty()) std::filesystem::create_directories(std::filesystem::path(std::u8string(out.begin(), out.end())));
    std::string why;
    if (only_compare) {
        perf::Picture a, b;
        if (!perf::load_ppm(file, a, why) || !perf::load_ppm(other, b, why)) {
            std::fprintf(stderr, "%s\n", why.c_str());
            return 2;
        }
        const perf::Difference d = perf::compare(a, b, tolerance);
        say(d);
        std::printf("\n");
        if (d.different && d.same_size && !out.empty()) perf::save_png(out + "/dif.png", perf::difference_map(a, b));
        return d.different || !d.same_size;
    }

    const auto started = Clock::now();
    const auto seconds = [](Clock::time_point from) { return std::chrono::duration<double>(Clock::now() - from).count(); };
    ps2::gs::trace_file::Trace trace;
    if (!ps2::gs::trace_file::load(file, kPresent, trace, why)) {
        std::fprintf(stderr, "la traza no sirve: %s\n", why.c_str());
        return 2;
    }
    if (inspect && !summary) {
        const std::size_t colon = event.find(':');
        if (!event.empty() && colon == std::string::npos) return usage();
        const auto number = [](const std::string &s) { return static_cast<std::uint32_t>(std::strtoul(s.c_str(), nullptr, 10)); };
        const std::string text = event.empty() ? perf::frame_list(trace, number(frame), why) : perf::event_detail(trace, number(event.substr(0, colon)), number(event.substr(colon + 1)), why);
        std::fputs(text.empty() ? (why + "\n").c_str() : text.c_str(), text.empty() ? stderr : stdout);
        return text.empty() ? 2 : 0;
    }
    std::vector<std::string> child;
    if (which == "both" && !summary) {
        result = (out.empty() ? std::string(".") : out) + "/fast.tmp";
        child = {file, "--renderer", "fast", "--repeat", std::to_string(repeat), "--result", result};
        for (const auto &[name, value] : over) child.insert(child.end(), {"--set", name + "=" + value});
        if (!mods.empty()) child.insert(child.end(), {"--texture-mods", mods});
    }
    const std::string own = which == "fast" ? "fast" : "ref";  // el que dibuja este proceso
    over.emplace_back("SS_RENDERER", own);
    over.insert(over.begin(), {{"SS_PROF_COARSE", summary ? "2" : "1"}, {"SS_PROF_FROM", "0"}, {"SS_PROF_FRAMES", "4000000000"}, {"SS_PROF_OUT", !result.empty() && child.empty() ? result + ".json" : out.empty() ? "ss_gs_replay_prof.json" : out + "/prof.json"}});
    if (!mods.empty() && !ps2::texture_mods::read_list(mods)) {
        std::fprintf(stderr, "la lista de mods no trae ninguna imagen\n");
        return 2;
    }
    replay::apply_switches(trace, over);
    if (!replay::open(why)) {
        std::fprintf(stderr, "no se puede dibujar: %s\n", why.c_str());
        return 2;
    }
    const std::size_t count = trace.pictures.size();
    std::size_t texture_messages = 0;
    for (const auto &e : trace.events) texture_messages += e.kind == ps2::gs::trace_file::Event::Message;
    std::printf("traza: %zu imagenes, %zu mensajes, %.1f MB\n", count, texture_messages, static_cast<double>(trace.data.size()) / 1048576.0);

    const auto pass = [&](const char *name, std::vector<perf::Picture> *pictures, Run *timed) {
        replay::renderer(name);
        if (!replay::rewind(trace, why)) return false;
        for (std::size_t i = 0; i < count; ++i) {
            replay::Image image;
            const replay::Timing t = replay::picture(trace, i, pictures ? &image : nullptr);
            if (pictures) pictures->push_back({image.width, image.height, std::move(image.rgba)});
            if (timed) {
                timed->drawing.push_back(t.drawing_ms), timed->finished.push_back(t.finished_ms);
                timed->vram_mb = std::max(timed->vram_mb, static_cast<double>(replay::graphics_memory()) / 1048576.0);
            }
        }
        return true;
    };
    if (summary) {
        replay::look(true);
        if (!pass(own.c_str(), nullptr, nullptr)) {
            std::fprintf(stderr, "la traza no sirve: %s\n", why.c_str());
            return 2;
        }
        std::uint32_t draw = 0;
        while (std::strcmp(replay::step_name(draw), "draw") && std::strcmp(replay::step_name(draw), "?")) ++draw;
        std::fputs(perf::summary(trace, replay::seen(), replay::step_name, draw).c_str(), stdout);
        std::fflush(nullptr);
        std::_Exit(0);
    }
    std::vector<Run> runs{{own, {}, {}, {}, {}, {}, 0, 0}};
    bool good = pass(runs[0].name.c_str(), nullptr, nullptr);  // la primera vuelta arma los programas de la placa
    for (Run &r : runs) {
        good = good && pass(r.name.c_str(), &r.images, nullptr);
        replay::gpu_ms();
        const auto before = replay::counts();
        const auto from = Clock::now();
        for (int k = 0; k < repeat && good; ++k) good = pass(r.name.c_str(), nullptr, &r);
        r.seconds = seconds(from);
        const auto after = replay::counts();
        for (std::size_t i = 0; i < after.size(); ++i) r.counts[after[i].first] = static_cast<double>(after[i].second - before[i].second) / static_cast<double>(count * static_cast<std::size_t>(repeat));
        r.gpu = replay::gpu_ms();
    }
    if (!good) {
        std::fprintf(stderr, "la traza no sirve: %s\n", why.c_str());
        return 2;
    }
    if (!result.empty() && child.empty()) {
        const bool written = write_result(result, runs[0]);
        std::fflush(nullptr);
        std::_Exit(written ? 0 : 2);
    }
    std::vector<perf::Picture> again;
    good = pass(runs[0].name.c_str(), &again, nullptr);
    if (!child.empty()) {
        Run fast{"fast", {}, {}, {}, {}, {}, 0, 0};
        const int rc = run_again(argv[0], child);
        const bool read = !rc && read_result(result, fast) && fast.images.size() == count;
        std::remove(result.c_str());
        std::remove((result + ".json").c_str());
        if (!read) {
            std::fprintf(stderr, "el segundo dibujador no termino bien (%d)\n", rc);
            std::fflush(nullptr);
            std::_Exit(2);
        }
        runs.push_back(std::move(fast));
    }

    std::printf("| dibujador | pasada s | CPU ms p50 | p95 | hasta que termina la placa p50 | p95 | placa ms p50 | p95 | pases | draws | texturas subidas | MB | paletas | copias | VRAM MB | subidas a la placa | KB | paletas a la placa |\n");
    std::printf("|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|\n");
    for (Run &r : runs)
        std::printf("| %s | %.2f | %.2f | %.2f | %.2f | %.2f | %.2f | %.2f | %.1f | %.1f | %.1f | %.2f | %.1f | %.1f | %.0f | %.1f | %.1f | %.1f |\n", r.name.c_str(), r.seconds / repeat, at_share(r.drawing, 0.5), at_share(r.drawing, 0.95),
                    at_share(r.finished, 0.5), at_share(r.finished, 0.95), at_share(r.gpu, 0.5), at_share(r.gpu, 0.95), r.counts["render_passes"] + r.counts["compute_passes"], r.counts["draw_calls"],
                    r.counts["uploads"], r.counts["upload_bytes"] / 1048576.0, r.counts["palette_loads"], r.counts["local_copies"], r.vram_mb,
                    r.counts["card_uploads"], r.counts["card_upload_bytes"] / 1024.0, r.counts["card_palettes"]);
    std::size_t bad = compare(runs[0], again, "misma_dos_veces", tolerance, out);
    if (runs.size() == 2) bad += compare(runs[0], runs[1].images, "ref_fast", tolerance, out);
    if (images && !out.empty())
        for (const Run &r : runs)
            for (std::size_t i = 0; i < r.images.size(); ++i) perf::save_png(out + "/" + r.name + "_" + std::to_string(i) + ".png", r.images[i]);
    replay::close();
    std::printf("%s en %.1f s\n", bad ? "HAY DIFERENCIAS" : "sin diferencias", seconds(started));
    std::fflush(nullptr);
    std::_Exit(bad ? 1 : 0);  // los hilos ayudantes del dibujador no terminan solos
}
