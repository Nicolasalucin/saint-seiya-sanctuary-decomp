// saintseiya: el juego recompilado sobre el host propio (docs/ARCHITECTURE_NATIVE.md). Es el único archivo que conoce a la vez el runtime
// (ps2/...) y la plataforma. Corre en modo exacto salvo que se pida --light-particles (opcional, apagado por defecto).
#include "app/mods_host.hpp"
#include "app/shader_check.hpp"
#include "app/settings.hpp"
#include "app/setup.hpp"
#include "app/vu1_bench.hpp"
#include "assets/asset_disc.hpp"
#include "assets/install.hpp"
#include "interp/recording.hpp"
#include "interp/timeline.hpp"
#include "mods/characters.hpp"
#include "mods/manifest.hpp"
#include "mods/presets.hpp"
#include "net/code.hpp"
#include "online/play.hpp"
#include "overrides/online_menu.hpp"
#include "platform/entry.hpp"
#include "platform/gpu.hpp"
#include "platform/platform.hpp"
#ifdef __ANDROID__
#include "app/phone_mods.hpp"
#include "platform/android.hpp"
#endif

#include "big_stack_thread.hpp"
#include "ps2/aspect.hpp"
#include "ps2/disc.hpp"
#include "ps2/memory.hpp"
#include "ps2/os.hpp"
#include "ps2/system.hpp"
#include "ps2/video.hpp"
#include "ps2/vu_harness.hpp"

#include <atomic>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>
#include <fstream>
#include <iterator>
#include <memory>
#include <optional>
#include <string>
#include <thread>
#include <vector>

void register_generated_code();
void register_generated_vu();

namespace ps2::gs::gpu {
// Del runtime (gs/gpu/gpu.cpp): una imagen RGBA encima de la del juego, en pixeles de la ventana; sin imagen se saca. Desde el hilo que dibuja.
void set_overlay(const std::uint32_t *rgba, std::uint32_t width, std::uint32_t height, std::uint32_t x, std::uint32_t y);
bool present_again();  // la ultima imagen otra vez, con el cartel de ahora: para cuando el juego esta detenido
}

namespace {

namespace fs = std::filesystem;

constexpr double kPalFps = 50.0;        // cuadros por segundo del juego en PAL
constexpr int kDefaultDiscRamMb = 256;  // PS2_DISC_RAM=1
constexpr int kMostDiscRamMb = 1024;

struct Args {
    fs::path assets, saves;
    app::SetupOptions setup;
    app::Settings settings;
    std::optional<fs::path> settings_file;  // dónde guardar lo que se cambie jugando; vacío en las pruebas
    bool install_only = false;
    std::string record;
    fs::path online_prepare;  // proceso auxiliar: dejar ahí el estado con el que empiezan las peleas online
    bool online_menu = false;
    online::Options online;
    fs::path mods;                        // la carpeta de los mods
    std::optional<fs::path> export_base;  // --export-mod-base
    std::uint64_t mods_id = 0, characters_id = 0;
    std::vector<std::string> active_mods;  // las carpetas que de verdad se usan, en orden (mod.json, launcher y la clave mods del ini)
    std::string online_off;                // por que ONLINE queda apagado con los mods de ahora; vacio: anda
    bool keyboard_p2 = false;  // --teclado-2p
    bool light_particles = false;  // --light-particles
    std::optional<std::uint32_t> worker;  // --worker-id: registro, partidas y capturas en tmp/vu1_workers/w_N
    std::uint64_t benchmark = 0;          // --benchmark-frames
};

int usage(int code) {
    std::fprintf(stderr,
                 "saintseiya [opciones]\n"
                 "  --iso <archivo>           imagen del disco para la primera instalación (si no, se busca al lado del programa o se pregunta)\n"
                 "  --assets <carpeta>        dónde está o va la instalación (por omisión, assets junto al programa)\n"
                 "  --saves <carpeta>         memory card, estados y registro (por omisión, saves junto al programa)\n"
                 "  --install-only            instalar y salir\n"
                 "  --backend auto|vulkan|dx12|opengl|gdi|gl1  auto: WebGPU (Direct3D 12 o Vulkan) y, si no hay, OpenGL 3.3; vulkan o dx12: WebGPU solo con esa API; opengl: el juego se dibuja por software y se muestra con OpenGL 3.3 (igual que PS2_GPU_BACKEND=vulkan|dx12|opengl); gdi (solo Windows): software mostrado con StretchDIBits, sin OpenGL ni WebGPU (PS2_GPU_BACKEND=gdi); gl1 (solo Windows): la placa dibuja con OpenGL 1.1 de funcion fija, para placas muy viejas, y se muestra con GDI; sin contexto de OpenGL queda igual que gdi (PS2_GPU_BACKEND=gl1)\n"
                 "  --teclado-2p              el jugador 2 siempre enchufado (quieto si no hay otro mando); con un mando, el teclado es el jugador 2\n"
                 "  --fullscreen, --windowed  pantalla completa sin bordes (por omisión) o ventana; jugando, F11 o Alt+Intro\n"
                 "  --aspect 16:9|4:3         16:9 (por omisión) llena la ventana y muestra más arena a los lados; 4:3 es la imagen original. Jugando, F10\n"
                 "  --menus completa|clasico  Menús en 16:9: título, video e ilustraciones en pantalla completa sin bandas (por omisión), o en 4:3 clásico. Jugando, F9\n"
                 "  --interpolation on|off    imágenes intermedias entre las del juego, que sigue a su velocidad (por omisión, on). Jugando, F8\n"
                 "  --hz 50|60                50: el disco europeo (por omisión); 60: los pasos de la versión japonesa, a la misma velocidad\n"
                 "  --fps-limit <límite>      vsync (por omisión), 50, 60, 120, 144 o ilimitado; con interpolación. Jugando, F7\n"
                 "  --scale 1x|1.5x|2x|3x|4x  resolución interna (por omisión, 1x); 2x pide una placa de video con cuatro veces más capacidad\n"
                 "  --look nitida|pixeles|suave   cómo se agranda la imagen hasta la ventana (por omisión, nitida: bordes y letras nítidos). Jugando, F6\n"
                 "  --brillo on|off|0..100    brillo metálico de las armaduras, y con qué intensidad (por omisión, off)\n"
                 "  --danio on|off|0..100     desgaste, grietas, marcas de los golpes y pedazos de armadura, y cuánto se notan (por omisión, off)\n"
                 "  --sangre on|off           sangre de los ataques que hacen sangrar (por omisión, off)\n"
                 "  --mods <nombre,nombre>    carpetas de mods/ en uso, la de más prioridad primero; \"\" es ninguna\n"
                 "  --export-mod-base [carpeta]    escribir los sonidos en WAV y las imágenes en PNG (por omisión, en mod_templates) y salir\n"
                 "  --online-port <puerto>    puerto UDP de la sala de ONLINE (por omisión, 47201)\n"
                 "  --online-address <codigo|ip[:puerto]>   lo que propone JOIN\n"
                 "  --online-delay auto|0..8 cuadros (60 por segundo) entre el mando y el juego, en una pelea online (por omisión, según el ping)\n"
                 "  --online-battle 1v1|3v3   con qué abre la sala la regla BATTLE (por omisión, 1v1)\n"
                 "  --online-revives off|1|2|3   con qué abre la sala la regla REVIVES (por omisión, off)\n"
                 "Pantalla, aspecto, menús, interpolación, límite, escala, imagen, brillo, daño, sangre, mods y API se guardan en saves/saintseiya.ini; lo que se pide acá vale solo para esta vez.\n"
                 "En el mismo archivo: contador_fps, audio_hd, efectos_ligeros, teclado_2p y las teclas del jugador 1 (tecla_<boton>), que arma launcher.exe.\n"
                 "Para pruebas:\n"
                 "  --headless                sin ventana ni sonido, a toda velocidad, en 4:3 salvo que se pida --aspect\n"
                 "  --frames <n>              terminar después de n cuadros\n"
                 "  --press <cuadro:boton[+boton][:cuadros]>   entrada programada\n"
                 "  --frames-dir <carpeta> --frame-every <n>   guardar capturas (con --headless)\n"
                 "  --memcard <archivo>       otra memory card\n"
                 "  --online-menu             la opción ONLINE también sin ventana\n"
                 "  --online-press <cuadro:boton[+boton][:cuadros]>   entrada programada, contando desde que empieza la pelea online\n"
                 "  --online-check <n>        comparar y anotar toda la memoria cada n cuadros de la pelea online\n"
                 "  --online-frames <n>       dejar la pelea online en ese cuadro\n"
                 "  --record <archivo>        guardar las fotos de cámara y luchadores para saintseiya_viewer \n"
                 "  --worker-id <n>           aislar registro, partidas e informe en tmp/vu1_workers/w_<n> (varias a la vez)\n"
                 "  --benchmark-frames <m>    correr m cuadros sin ventana y escribir vu1_report.json (VU1, XGKICK, imagen y tiempos)\n");
    return code;
}

// Lo que pasa al final de cada cuadro de video del juego, en el hilo del juego.
struct Watcher {
    interp::Timeline timeline;
    std::unique_ptr<interp::Recorder> recorder;
    void frame(double now) {
        const interp::Snapshot s = interp::capture([](std::uint32_t at, void *out, std::size_t size) {
            if (at >= ps2::kRamSize || size > ps2::kRamSize - at) return false;
            std::memcpy(out, ps2::g_ram + at, size);
            return true;
        });
        timeline.push(s, now);
        if (recorder) recorder->add(ps2::frames_run(), s);
    }
    void report() const {
        const interp::Stats s = timeline.stats();
        std::fprintf(stderr, "[interp] %llu fotos, %llu estados nuevos, %llu cortes, último paso %.1f ms\n", static_cast<unsigned long long>(s.pushed),
                     static_cast<unsigned long long>(s.updates), static_cast<unsigned long long>(s.cuts), s.step * 1000);
    }
};

#ifdef __ANDROID__
void show_text(const char *text) { platform::android::notice(text); }  // lo escribe el telefono, con su letra
void hide_text() { platform::android::notice(""); }
#else
void hide_text() { ps2::gs::gpu::set_overlay(nullptr, 0, 0, 0, 0); }
// Un cartel encima del juego: una letra de 3x5 agrandada, en un recuadro oscuro arriba a la izquierda.
void show_text(const char *text) {
    // MOD-HOOK: la letra del contador (3x5, fila por fila, 1 = pixel encendido), su tamanio, colores (0xAABBGGRR) y posicion.
    static const std::pair<char, const char *> kGlyphs[] = {
        {'0', "111101101101111"}, {'1', "010110010010111"}, {'2', "111001111100111"}, {'3', "111001111001111"}, {'4', "101101111001001"},
        {'5', "111100111001111"}, {'6', "111100111101111"}, {'7', "111001001001001"}, {'8', "111101111101111"}, {'9', "111101111001111"},
        {'F', "111100110100100"}, {'P', "111101111100100"}, {'S', "111100111001111"}, {' ', "000000000000000"},
        {'A', "010101111101101"}, {'C', "111100100100111"}, {'D', "110101101101110"}, {'E', "111100110100111"}, {'I', "111010010010111"},
        {'L', "100100100100111"}, {'N', "110101101101101"}, {'O', "111101101101111"}, {'R', "110101110101101"}, {'T', "111010010010010"},
        {'V', "101101101101010"}, {'X', "101101010101101"}, {':', "000010000010000"}};
    constexpr std::uint32_t kZoom = 3, kPad = 6;
    const std::uint32_t chars = static_cast<std::uint32_t>(std::strlen(text)), w = chars * 4 * kZoom - kZoom + 2 * kPad, h = 5 * kZoom + 2 * kPad;
    std::vector<std::uint32_t> rgba(std::size_t{w} * h, 0xB0000000u);  // negro al 70 %
    for (std::uint32_t c = 0; c < chars; ++c)
        for (const auto &[letter, bits] : kGlyphs)
            if (letter == text[c])
                for (std::uint32_t i = 0; i < 15; ++i)
                    if (bits[i] == '1')
                        for (std::uint32_t dy = 0; dy < kZoom; ++dy)
                            for (std::uint32_t dx = 0; dx < kZoom; ++dx)
                                rgba[std::size_t{kPad + (i / 3) * kZoom + dy} * w + kPad + c * 4 * kZoom + (i % 3) * kZoom + dx] = 0xFF6EE6F0u;  // amarillo claro
    ps2::gs::gpu::set_overlay(rgba.data(), w, h, 12, 12);
}
#endif

void show_fps(double fps) {  // contador_fps = si
    char text[16];
    std::snprintf(text, sizeof text, "%d FPS", static_cast<int>(std::lround(std::clamp(fps, 0.0, 999.0))));
    show_text(text);
}

double frames_per_second() { return ps2::g_options.sixty ? 60.0 : ps2::g_options.pal ? kPalFps : 60000 / 1001.0; }

// El juego va a su velocidad: un cuadro cada 20 ms (PAL), o cada 16,7 con frecuencia = 60. La cola de sonido corrige el período hasta 1 % para no quedarse corta ni crecer.
class Pace {
public:
    void wait(const platform::Audio &audio) {
        // MOD-HOOK: cuanto sonido se busca tener en cola; mas cola aguanta mejor los tirones y atrasa el sonido.
        constexpr double kQueueMs = 60;
        const double steer = audio.ok() ? std::clamp((audio.queued_ms() - kQueueMs) / kQueueMs * 0.02, -0.01, 0.01) : 0.0;
        const double period = 1 / frames_per_second() * (1 + steer), now = platform::seconds();
        if (next_ && now < next_ + 2 * period) platform::sleep_until(next_ += period);
        else next_ = now;  // más de dos cuadros tarde (una carga): se cuenta desde acá en vez de correr para alcanzar
    }

private:
    double next_ = 0;
};

int emulate() {
    std::string program, why;
    std::vector<std::uint8_t> elf;
    if (!ps2::disc::read_boot_elf(program, elf, why)) {
        std::fprintf(stderr, "[elf] %s\n", why.c_str());
        return 1;
    }
    ps2::g_options.program_path = program;
    std::uint32_t entry = 0;
    if (!ps2::load_elf(std::span<const std::uint8_t>(elf), entry)) return 1;
    std::vector<std::uint8_t>().swap(elf);
    ps2::boot(entry, {program});
#ifdef __ANDROID__
    // Para medir (tools/android/adb_diag.py): empezar desde un estado guardado en la PC con ps2run --save-state.
    if (const std::string state = ps2::os::env("PS2_LOAD_STATE"); !state.empty() && !ps2::load_state(state)) return 1;
#endif
    const int result = ps2::run();
    ps2::flush_memory_card();
    return result;
}

void save_picture(const std::string &folder, const std::uint32_t *rgba, std::uint32_t width, std::uint32_t height) {
    if (!ps2::frame_capture_requested(ps2::picture_frame())) return;
    char name[48];
    std::snprintf(name, sizeof name, "/frame_%05u.ppm", ps2::picture_frame());
    std::FILE *f = ps2::os::open(folder + name, "wb");
    if (!f) return;
    std::vector<std::uint8_t> rows;
    rows.reserve(std::size_t{width} * height * 3);
    for (std::size_t i = 0; i < std::size_t{width} * height; ++i)
        for (int shift = 0; shift < 24; shift += 8) rows.push_back(static_cast<std::uint8_t>(rgba[i] >> shift));
    std::fprintf(f, "P6\n%u %u\n255\n", width, height);
    std::fwrite(rows.data(), 1, rows.size(), f);
    std::fclose(f);
}

void start_threads() {
    ps2::start_render_thread();
    ps2::start_vu_thread();
    std::thread(ps2::run_vu_thread).detach();
}

int run_headless(Watcher *watcher) {
    ps2::init_graphics();
    ps2::g_options.on_vblank = [watcher] {
        ps2::post_present();
        app::vu1_bench::vblank();
        if (watcher) watcher->frame(static_cast<double>(ps2::frames_run()) / frames_per_second());
    };
    const std::string folder = std::exchange(ps2::g_options.frames_dir, {});  // las capturas las guarda este hilo, no el del juego
    ps2::g_options.sync_pictures = true;
    start_threads();
    std::atomic<bool> done{false};
    int result = 0;
    ps2::host::BigStackThread game([&] {
        result = emulate();
        done = true;
        ps2::wake_render_thread();
    });
    std::function<void(const std::uint32_t *, std::uint32_t, std::uint32_t)> save;
    if (!folder.empty())
        save = [&](const std::uint32_t *rgba, std::uint32_t w, std::uint32_t h) {
            app::vu1_bench::picture(ps2::picture_frame(), rgba, w, h);
            save_picture(folder, rgba, w, h);
        };
    // Sin capturas igual se lee cada imagen: esa lectura es lo unico que hace esperar a la placa sin ventana. Sin ella, en Direct3D 12
    // el trabajo encolado crecia sin tope (de 1,4 a 7 GB en 40 s) hasta "Parent device is lost" (error #149).
    else save = [](const std::uint32_t *rgba, std::uint32_t w, std::uint32_t h) { app::vu1_bench::picture(ps2::picture_frame(), rgba, w, h); };
    while (!done)
        if (ps2::render_pending(false, save, nullptr, 8.0) == ps2::Rendered::idle) ps2::wait_render_work(4);
    game.join();
    return result;
}

// PS2_GPU_BACKEND=opengl (o gl) o --backend opengl: el juego se dibuja por software y la ventana lo muestra con OpenGL 3.3, sin WebGPU.
bool opengl_asked(platform::Backend backend) {
    std::string v = ps2::os::env("PS2_GPU_BACKEND");
    for (char &c : v) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return backend == platform::Backend::opengl || v == "opengl" || v == "gl";
}
// PS2_GPU_BACKEND=gdi o --backend gdi: software mostrado con GDI (StretchDIBits); la ventana se abre sin contexto de OpenGL.
bool gdi_asked(platform::Backend backend) { return backend == platform::Backend::gdi || ps2::os::env("PS2_GPU_BACKEND") == "gdi"; }
// PS2_GPU_BACKEND=gl1 o --backend gl1: dibuja OpenGL 1.1 de funcion fija (runtime, gs/gl1.cpp) en su propia ventana oculta y la imagen se
// muestra con GDI. Si no hay contexto de OpenGL, el runtime dibuja por software: lo mismo que gdi.
bool gl1_asked(platform::Backend backend) { return backend == platform::Backend::gl1 || ps2::os::env("PS2_GPU_BACKEND") == "gl1"; }

bool attach(platform::Window &window) {
    const platform::NativeWindow n = window.native();
    ps2::WindowTarget t;
    switch (n.kind) {
    case platform::NativeWindow::win32: t.kind = ps2::WindowTarget::Win32; break;
    case platform::NativeWindow::x11: t.kind = ps2::WindowTarget::X11; break;
    case platform::NativeWindow::wayland: t.kind = ps2::WindowTarget::Wayland; break;
    case platform::NativeWindow::metal: t.kind = ps2::WindowTarget::Metal; break;
    case platform::NativeWindow::android: t.kind = ps2::WindowTarget::Android; break;
    case platform::NativeWindow::none: return false;
    }
    t.display = n.display;
    t.window = n.window;
    t.surface = n.surface;
    window.size(t.width, t.height);
    return ps2::attach_window(t);
}

void give_pads(platform::Window &window) {
    for (int port = 0; port < 2; ++port) {
        const platform::Pad &p = window.pad(port);
        ps2::set_pad_connected(port, p.connected);
        ps2::set_pad_buttons(p.buttons, port);
        for (int axis = 0; axis < 4; ++axis) ps2::set_pad_axis(axis, p.axes[static_cast<std::size_t>(axis)], port);
        ps2::set_pad_pressure(8, p.l2, port);
        ps2::set_pad_pressure(9, p.r2, port);
        // Byte alto: motor grande (0 a 255, por debajo de 16 no vibra); bit 0: motor chico, solo encendido o apagado.
        const std::uint16_t motors = ps2::pad_rumble(port);
        window.rumble(port, (motors >> 8) < 16 ? 0.0 : std::sqrt((motors >> 8) / 255.0), motors & 1u ? 0.6 : 0.0);
    }
}

// La opción ONLINE. Sus carteles salen de los archivos del juego del usuario; si no se pueden armar, el menú queda como el original.
std::unique_ptr<online::Play> make_online(const Args &args) {
    const auto bytes = [&](const char *name) {
        std::ifstream in(args.assets / name, std::ios::binary);
        return std::vector<std::uint8_t>(std::istreambuf_iterator<char>(in), {});
    };
    if (!args.online_off.empty()) {
        std::fprintf(stderr, "[online] apagado con estos mods: %s\n", args.online_off.c_str());
        return nullptr;
    }
    try {
        std::string program, why;
        std::vector<std::uint8_t> elf;
        if (!ps2::disc::read_boot_elf(program, elf, why)) throw std::runtime_error(why);
        online::Options o = args.online;
        o.assets = args.assets, o.saves = args.saves;
        o.build = online::build_id(elf, args.assets, args.mods_id);
        o.characters = args.characters_id;
        o.mods = args.active_mods;
        o.port = args.settings.online_port, o.delay = args.settings.online_delay, o.address = args.settings.online_address;
        if (app::kPhone && o.address.rfind("127.0.0.1", 0) == 0) o.address.clear();  // el valor de fabrica: en el telefono JOIN empieza vacio
        o.shares = app::kPhone && o.presses.empty();  // en una prueba nadie elige a quien mandarlo
        return std::make_unique<online::Play>(std::move(o), online::Art(bytes("DATA/AFSDATA/CHARSEL/CHARSELPARTS_UK.TPL"), bytes("DATA/AFSDATA/FONT/FONT.BIN")));
    } catch (const std::exception &e) {
        std::fprintf(stderr, "[online] sin la opción ONLINE: %s\n", e.what());
        return nullptr;
    }
}

int run_window(const Args &args, Watcher *watcher, online::Play *play) {
    platform::WindowOptions options;
    app::Settings settings = args.settings;
    options.fullscreen = settings.fullscreen;
    options.keyboard_p2 = args.keyboard_p2 || settings.keyboard_p2;
    options.keys = settings.keys;
    if (settings.aspect == app::Aspect::wide) options.width = 1280;
    const bool forced_gl1 = gl1_asked(settings.backend);
    const bool forced_gdi = forced_gl1 || gdi_asked(settings.backend);
    const bool forced_gl = !forced_gdi && opengl_asked(settings.backend);
    options.opengl = forced_gl;
    std::optional<platform::Window> slot;  // se vuelve a abrir con OpenGL si WebGPU no puede: la referencia sigue valiendo
    slot.emplace(options);
    platform::Window &window = *slot;
    // La imagen toma la forma de la ventana. Con un tamaño imposible (un sistema que informa cualquier cosa) se deja la anterior.
    const auto shape = [&] {
        constexpr std::uint32_t kLargest = 8192;  // lo más grande que garantiza una GPU con WebGPU
        std::uint32_t w = 0, h = 0;
        window.size(w, h);
        if (!w || !h || w > kLargest || h > kLargest) return;
        ps2::resize_window(w, h);
        if (play && play->in_match()) return;  // los dos lados juegan con el aspecto de la sala
        const float aspect = app::picture_aspect(settings.aspect, w, h);
        if (ps2::g_picture_aspect.exchange(aspect) != aspect)
            std::fprintf(stderr, "[window] %ux%u, imagen de %.3f:1 (%s)\n", w, h, static_cast<double>(aspect), settings.aspect == app::Aspect::wide ? "16:9" : "4:3");
    };
    shape();
    ps2::g_picture_fill = settings.menus == app::Menus::fill;
#ifdef __ANDROID__
    ps2::set_window_turn(platform::android::turn());
#endif
    ps2::init_graphics();
    // Sin WebGPU (ni Direct3D 12 ni Vulkan) o con PS2_GPU_BACKEND=opengl: el juego se dibuja por software y cada imagen se sube como textura
    // a OpenGL 3.3 (sin sombreadores de computo).
    std::unique_ptr<platform::PictureScreen> picture;
    std::uint64_t gl_pictures = 0;
    if (forced_gl || forced_gdi || !attach(window)) {
        if (!forced_gl && !forced_gdi) {
            std::fprintf(stderr, "[gpu] WebGPU no pudo usar la placa (Direct3D 12 / Vulkan): se dibuja por software y se muestra con OpenGL 3.3\n");
            options.opengl = true;
            slot.reset();  // una ventana no puede cambiar de API: se abre otra
            slot.emplace(options);
            shape();
        }
        try {
            picture = forced_gdi ? platform::open_gdi_picture(window) : platform::open_opengl_picture(window);
        } catch (const std::runtime_error &e) {
            std::fprintf(stderr, "[gpu] %s\n", e.what());
            platform::message(&window, true, options.title, forced_gdi ? "No se pudo usar GDI para mostrar la imagen." : "No se encontró una tarjeta gráfica con Vulkan, Direct3D 12 u OpenGL 3.3.\n\nSi la placa es muy vieja, elegí «GL 1.1» o «GDI» en launcher.exe (Video, Renderizador).");
            return 1;
        }
        picture->vsync(false);  // el ritmo lo lleva el juego; esperar al monitor frenaria el dibujo por software
        picture->smooth(settings.look != app::Look::pixels);
        std::fprintf(stderr, "[gpu] %s: dibujo por software%s\n", picture->name().c_str(), forced_gl1 ? " u OpenGL 1.1 (pedido con PS2_GPU_BACKEND=gl1 o --backend gl1)" : forced_gl ? " (pedido con PS2_GPU_BACKEND=opengl o --backend opengl)" : forced_gdi ? " (pedido con PS2_GPU_BACKEND=gdi o --backend gdi)" : "");
    }
    const auto pictures_shown = [&] { return picture ? gl_pictures : ps2::pictures_shown(); };
    platform::Audio audio;
    if (audio.ok()) ps2::set_audio_sink([&](const std::int16_t *s, std::size_t n) { audio.push(s, n); });
    else std::fprintf(stderr, "[audio] sin sonido: %s\n", audio.why().c_str());
    std::fprintf(stderr, "[window] SDL3, pantalla de %.0f Hz\n", window.refresh_rate());
    Pace pace;
    // PS2_NO_LIMIT=1 (para medir, como en ps2run): sin espera de reloj; el sonido sale desfasado. "0" o sin la variable: el tope de siempre.
    const std::string no_limit_text = ps2::os::env("PS2_NO_LIMIT");
    const bool no_limit = !no_limit_text.empty() && no_limit_text != "0";
    if (no_limit) std::fprintf(stderr, "[pace] PS2_NO_LIMIT: sin tope de velocidad (salvo en una partida online); el sonido sale desfasado\n");
    // PS2_INTERP_FPS=1|0 fuerza la interpolacion (gs/gpu/motion.cpp: solo el hilo de dibujo repite el dibujo con vertices mezclados entre las dos ultimas imagenes del
    // juego; la emulacion, sus ciclos y su ritmo no cambian) y PS2_TARGET_FPS=<n> su tope de imagenes por segundo (0: sin tope), sin tocar las opciones guardadas.
    // Con cualquiera de las dos, cada 5 s una linea [interp] con los intervalos entre imagenes presentadas. Sin ellas, nada cambia.
    const std::string interp_text = ps2::os::env("PS2_INTERP_FPS"), target_text = ps2::os::env("PS2_TARGET_FPS");
    const int interp_forced = interp_text.empty() ? -1 : interp_text != "0";
    const double target_fps = target_text.empty() ? -1 : std::max(0.0, std::atof(target_text.c_str()));
    const bool interp_log = interp_forced >= 0 || target_fps >= 0;
    const bool telemetry = std::getenv("PS2_TELEMETRY") != nullptr;  // cada 5 s: ritmo de las imagenes y cortes de sonido
    std::vector<double> gap_list;
    double pace_at = platform::seconds();
    std::uint64_t pace_shown = 0;
    if (interp_log) std::fprintf(stderr, "[interp] PS2_INTERP_FPS=%s PS2_TARGET_FPS=%s\n", interp_text.c_str(), target_text.c_str());
#ifdef __ANDROID__
    // En segundo plano el juego queda quieto y la superficie se suelta; al volver se toma la nueva. Lo que hay en la placa no se pierde.
    std::atomic<bool> held{false};
    platform::android::on_background([&](bool away) {
        if (away) held = true, ps2::detach_window();
        std::fprintf(stderr, "[window] %s\n", away ? "en segundo plano: el juego espera" : "de vuelta");
    });
    bool lost = false;
#endif
    ps2::g_options.on_vblank = [&] {
#ifdef __ANDROID__
        while ((held || (platform::android::menu_open() && !(play && play->in_match()))) && !ps2::halted()) std::this_thread::sleep_for(std::chrono::milliseconds(10));
#endif
        ps2::post_present();
        if (watcher) watcher->frame(platform::seconds());
        if (!no_limit || (play && play->in_match())) pace.wait(audio);
    };
    start_threads();
    std::atomic<bool> done{false};
    int result = 0;
    ps2::host::BigStackThread game([&] {
        result = emulate();
        done = true;
        ps2::wake_render_thread();
    });
    const bool scripted = !ps2::g_options.presses.empty();  // con entrada programada el teclado no se mezcla
    double told_at = platform::seconds(), fps_at = told_at;
    std::uint64_t fps_shown = pictures_shown();
    std::uint64_t told_frames = 0, told_shown = pictures_shown();
    std::uint64_t gap_shown = told_shown, gaps = 0;  // [interp]: intervalos entre imagenes presentadas, vistos desde este bucle
    double gap_at = told_at, gap_sum = 0, gap_sq = 0, gap_max = 0;
    // La interpolación (gs/gpu/motion.cpp) dibuja entre dos imágenes del juego; el límite solo cuenta con ella encendida.
    bool paced = false;
    // En el telefono, con 60 pasos por segundo (ONLINE o `frecuencia = 60`) no hay tiempo para las dos cosas: la pelea bajaba a 56 y frenaba al rival.
    const auto interpolating = [&] { return interp_forced >= 0 ? interp_forced == 1 : settings.interpolation && !(app::kPhone && ps2::g_options.sixty); };
    bool smoothed = false;
    const auto smooth = [&] {
        // Con PS2_NO_LIMIT tampoco vale el límite de imágenes de la interpolación: presentar al ritmo de la pantalla frenaba al juego en 60.
        const double refresh = window.refresh_rate(), rate = no_limit ? 0 : target_fps >= 0 ? target_fps : app::limit_rate(settings.limit, refresh);
        ps2::set_motion(interpolating());
        smoothed = interpolating();
        ps2::set_motion_rate(rate);
        // Apagada desde el arranque, la ventana presenta como eligió el runtime (PS2_NO_LIMIT y PS2_PRESENT_MODE incluidos).
        if (interpolating() || paced) ps2::set_tear_free(!interpolating() || (rate > 0 && rate <= refresh + 1));
        paced = paced || interpolating();
    };
    smooth();
    ps2::set_video_options(app::look_code(settings.look));
#ifdef __ANDROID__
    platform::android::tell_options(app::settings_text(settings));
#endif
    bool closing = false;
    app::Settings saved = settings;
    bool matched = false;
    int waiting = 0;  // el aviso de ONLINE que se esta mostrando: segundos que quedan
    while (!done) {
        if (play) window.typing(play->typing() && !play->in_match());  // antes de poll(): el texto de este cuadro ya va como texto
        if (!window.poll() && !closing) {
            closing = true;
            ps2::halt("se cerró la ventana");
        }
#ifdef __ANDROID__
        if (held && !closing) {
            if (attach(window)) shape(), held = false, lost = false;
            else if (!lost) lost = true, std::fprintf(stderr, "[window] sin superficie todavia\n");
            if (held) {
                platform::sleep_until(platform::seconds() + 0.02);
                continue;
            }
        }
#endif
        const bool match = play && play->in_match();
#ifdef __ANDROID__
        ps2::set_window_turn(platform::android::turn());
        platform::android::fast_network(play && play->on_network());
        if (const std::string asked = platform::android::take_options(); !asked.empty()) {
            std::vector<std::string> problems;
            const app::Settings before = settings;
            settings = app::parse_settings(app::settings_text(settings) + asked, problems);
            for (const std::string &p : problems) std::fprintf(stderr, "[opciones] %s\n", p.c_str());
            if (match) settings.aspect = before.aspect, settings.menus = before.menus;  // los dos lados juegan con el aspecto de la sala
            if (settings.aspect != before.aspect) shape();
            ps2::g_picture_fill = settings.menus == app::Menus::fill;
            ps2::set_video_options(app::look_code(settings.look));
            if (!settings.fps_counter) platform::android::notice("");
            smooth();
            platform::android::tell_options(app::settings_text(settings));
            if (platform::android::menu_open() && !match) ps2::gs::gpu::present_again();  // el juego espera: el cambio se ve igual
        }
#endif
        if (play && !match) {
            if (const std::string typed = window.typed(); !typed.empty()) play->type(typed);
            if (const std::string copy = play->take_copy(); !copy.empty()) {
                platform::copy_text(copy);
#ifdef __ANDROID__
                if (play->shares()) platform::android::share(copy);
#endif
            }
            if (play->take_wish()) play->offer(platform::copied_text());
            settings.online_address = play->address();
        }
        if (matched && !match) {
            shape();
            ps2::g_picture_fill = settings.menus == app::Menus::fill;
        }
        if (matched != match || (app::kPhone && smoothed != interpolating())) smooth();  // la pelea ONLINE va a 60 pasos por segundo: el ritmo de las imagenes se vuelve a medir
        matched = match;
        // ONLINE detenido por un corte: el juego no dibuja, asi que se repite la ultima imagen con el aviso. El titulo sirve para cualquier API.
        if (const int left = match ? play->waiting() : 0; left != waiting) {
            waiting = left;
            const std::string text = "SIN CONEXION: ESPERANDO AL OTRO " + std::to_string(left) + " S";
            window.title(left ? options.title + " - sin conexión: esperando al otro jugador (" + std::to_string(left) + " s)" : options.title);
            if (!picture) {
                if (left) show_text(text.c_str());
                else hide_text();
                if (left) ps2::gs::gpu::present_again();
            }
        }
        if (window.key_pressed("F10") && !match) {
            settings.aspect = settings.aspect == app::Aspect::wide ? app::Aspect::classic : app::Aspect::wide;
            shape();
        }
        if (window.key_pressed("F9") && !match) {
            settings.menus = settings.menus == app::Menus::fill ? app::Menus::classic : app::Menus::fill;
            ps2::g_picture_fill = settings.menus == app::Menus::fill;
            std::fprintf(stderr, "[window] menús en 16:9: %s\n", settings.menus == app::Menus::fill ? "pantalla completa sin bandas" : "4:3 clásico");
        }
        if (window.key_pressed("F6")) {
            settings.look = app::next_look(settings.look);
            ps2::set_video_options(app::look_code(settings.look));
            if (picture) picture->smooth(settings.look != app::Look::pixels);
            std::fprintf(stderr, "[window] imagen: %s\n", app::look_name(settings.look));
        }
        if (window.key_pressed("F8") || window.key_pressed("F7")) {
            if (window.key_pressed("F8")) settings.interpolation = !settings.interpolation;
            else settings.limit = app::next_limit(settings.limit);
            smooth();
            std::fprintf(stderr, "[window] interpolación: %s, límite de FPS: %s\n", settings.interpolation ? "encendida" : "apagada", app::limit_name(settings.limit));
        }
        settings.fullscreen = window.fullscreen();
        if (settings != saved && args.settings_file) {
            if (!app::save_settings(*args.settings_file, settings)) std::fprintf(stderr, "[opciones] no se pudo guardar %s\n", assets::utf8(*args.settings_file).c_str());
        }
        saved = settings;
        if (!scripted) give_pads(window);
        if (window.resized()) shape();
        const double next = interpolating() ? ps2::motion_tick() : 0.004;
        if (picture) {
            // la imagen del juego en la CPU, en este mismo hilo (el del contexto de OpenGL)
            const auto show = [&](const std::uint32_t *rgba, std::uint32_t w, std::uint32_t h) {
                if (picture->show(rgba, w, h, ps2::g_picture_aspect.load())) ++gl_pictures;
            };
            if (ps2::render_pending(false, show, nullptr, 8.0) == ps2::Rendered::idle) ps2::wait_render_work(4);
        } else if (ps2::render_pending(true, nullptr, nullptr, interpolating() ? 2.0 : 8.0) == ps2::Rendered::idle)
            ps2::wait_render_work(std::min(4, static_cast<int>(next * 1000)));
        if (const double now = platform::seconds(); settings.fps_counter && !waiting && now - fps_at >= 1) {
            const std::uint64_t shown = pictures_shown();
            show_fps(static_cast<double>(shown - fps_shown) / (now - fps_at));
            fps_at = now, fps_shown = shown;
        }
        if (interp_log) {
            if (const std::uint64_t shown = pictures_shown(); shown != gap_shown) {
                const double now = platform::seconds(), gap = (now - gap_at) * 1000.0;
                gap_sum += gap, gap_sq += gap * gap, gap_max = std::max(gap_max, gap), ++gaps;
                gap_at = now, gap_shown = shown;
            }
        }
        if (telemetry) {
            if (const std::uint64_t shown = pictures_shown(); shown != pace_shown) {
                const double now = platform::seconds();
                gap_list.push_back((now - pace_at) * 1000.0);
                pace_at = now, pace_shown = shown;
            }
        }
        if (const double now = platform::seconds(); now - told_at >= 5) {
            if (telemetry && !gap_list.empty()) {
                // p50/p95 de lo que tarda en llegar cada imagen; lento: más de tres V-blanks de 20 ms
                std::sort(gap_list.begin(), gap_list.end());
                const auto at = [&](double part) { return gap_list[static_cast<std::size_t>(part * static_cast<double>(gap_list.size() - 1))]; };
                const auto late = std::count_if(gap_list.begin(), gap_list.end(), [](double ms) { return ms > 60.0; });
                std::fprintf(stderr, "[ritmo] cuadro %llu: %zu imagenes, p50 %.1f ms, p95 %.1f ms, p99 %.1f ms, maximo %.1f ms, %lld lentas, cortes de sonido %llu\n", static_cast<unsigned long long>(ps2::frames_run()),
                             gap_list.size(), at(0.5), at(0.95), at(0.99), gap_list.back(), static_cast<long long>(late), static_cast<unsigned long long>(audio.dry()));
                gap_list.clear();
#ifdef __ANDROID__
                platform::android::tell_threads(ps2::frames_run());
#endif
#ifdef PS2_PGO_GEN
                platform::android::write_profile();
#endif
            }
            if (interp_log && gaps) {
                const double mean = gap_sum / static_cast<double>(gaps), sd = std::sqrt(std::max(0.0, gap_sq / static_cast<double>(gaps) - mean * mean));
                std::fprintf(stderr, "[interp] cuadro %llu: %llu imagenes, intervalo medio %.2f ms, desvio %.2f ms, maximo %.2f ms\n", static_cast<unsigned long long>(ps2::frames_run()),
                             static_cast<unsigned long long>(gaps), mean, sd, gap_max);
                gaps = 0, gap_sum = gap_sq = gap_max = 0;
            }
            const std::uint64_t frames = ps2::frames_run();
            const std::uint64_t shown = pictures_shown();
            std::fprintf(stderr, "[window] cuadro %llu: %.2f por segundo, %.1f imágenes por segundo en pantalla, %.0f ms de sonido en espera\n", static_cast<unsigned long long>(frames),
                         static_cast<double>(frames > told_frames ? frames - told_frames : 0) / (now - told_at), static_cast<double>(shown - told_shown) / (now - told_at), audio.queued_ms());
            told_at = now, told_frames = frames, told_shown = shown;
        }
    }
    game.join();
#ifdef __ANDROID__
    platform::android::on_background({});
#endif
    ps2::set_audio_sink(nullptr);
    return result;
}

}

int platform_main(int argc, char **argv) {
    const fs::path home = platform::program_folder();
    Args args;
    args.assets = home / "assets";
    args.saves = home / "saves";
    args.mods = home / "mods";
    std::string memcard;
    std::optional<bool> fullscreen;
    std::optional<app::Aspect> aspect;
    std::optional<app::Menus> menus;
    std::optional<platform::Backend> backend;
    std::optional<bool> interpolation;
    std::optional<app::Limit> limit;
    std::optional<std::uint32_t> hz;
    std::optional<app::Scale> scale;
    std::optional<app::Look> look;
    std::optional<bool> sheen, damage, blood;
    std::optional<std::uint32_t> sheen_percent, damage_percent;
    std::optional<std::uint16_t> online_port;
    std::optional<std::optional<std::uint32_t>> online_delay;
    std::string online_address;
    std::optional<std::vector<std::string>> mod_names;
    for (int i = 1; i < argc; ++i) {
        const std::string a = argv[i];
        const bool more = i + 1 < argc;
        if (a == "--help" || a == "-h") return usage(0);
        else if (a == "--iso" && more) args.setup.iso = assets::path_of(argv[++i]);
        else if (a == "--assets" && more) args.assets = assets::path_of(argv[++i]);
        else if (a == "--saves" && more) args.saves = assets::path_of(argv[++i]);
        else if (a == "--memcard" && more) memcard = argv[++i];
        else if (a == "--install-only") args.install_only = true;
        else if (a == "--teclado-2p") args.keyboard_p2 = true;
        else if (a == "--light-particles") args.light_particles = true;
        else if (a == "--headless") args.setup.headless = true;
        else if (a == "--fullscreen" || a == "--windowed") fullscreen = a == "--fullscreen";
        else if (a == "--aspect" && more) {
            aspect = app::parse_aspect(argv[++i]);
            if (!aspect) return usage(2);
        }
        else if (a == "--menus" && more) {
            menus = app::parse_menus(argv[++i]);
            if (!menus) return usage(2);
        }
        else if (a == "--frames" && more) ps2::g_options.max_frames = std::strtoull(argv[++i], nullptr, 10);
        else if (a == "--frames-dir" && more) ps2::g_options.frames_dir = argv[++i];
        else if (a == "--frame-every" && more) ps2::g_options.frame_every = static_cast<std::uint32_t>(std::strtoul(argv[++i], nullptr, 10));
        else if (a == "--record" && more) args.record = argv[++i];
        else if (a == "--worker-id" && more) {
            char *end = nullptr;
            const unsigned long n = std::strtoul(argv[++i], &end, 10);
            if (!*argv[i] || *end || n > 9999) return usage(2);
            args.worker = static_cast<std::uint32_t>(n);
        } else if (a == "--benchmark-frames" && more) {
            args.benchmark = std::strtoull(argv[++i], nullptr, 10);
            if (!args.benchmark) return usage(2);
        }
        else if (a == "--interpolation" && more) {
            const std::string v = argv[++i];
            if (v != "on" && v != "off") return usage(2);
            interpolation = v == "on";
        } else if (a == "--hz" && more) {
            const std::string v = argv[++i];
            if (v != "50" && v != "60") return usage(2);
            hz = v == "60" ? 60 : 50;
        } else if (a == "--fps-limit" && more) {
            limit = app::parse_limit(argv[++i]);
            if (!limit) return usage(2);
        } else if (a == "--scale" && more) {
            scale = app::parse_scale(argv[++i]);
            if (!scale) return usage(2);
        } else if (a == "--look" && more) {
            look = app::parse_look(argv[++i]);
            if (!look) return usage(2);
        } else if ((a == "--brillo" || a == "--danio") && more) {
            const std::string v = argv[++i];
            const auto percent = app::parse_percent(v);
            if (!percent && v != "on" && v != "off") return usage(2);
            (a == "--brillo" ? sheen_percent : damage_percent) = percent;
            (a == "--brillo" ? sheen : damage) = v != "off" && percent != 0u;
        } else if (a == "--sangre" && more) {
            const std::string v = argv[++i];
            if (v != "on" && v != "off") return usage(2);
            blood = v == "on";
        } else if (a == "--backend" && more) {
            backend = platform::parse_backend(argv[++i]);
            if (!backend) return usage(2);
        } else if (a == "--mods" && more) {
            std::vector<std::string> bad;
            mod_names = mods::split_names(argv[++i], &bad);
            if (!bad.empty()) return usage(2);
        } else if (a == "--export-mod-base") {
            args.export_base = more && argv[i + 1][0] != '-' ? assets::path_of(argv[++i]) : home / "mod_templates";
        } else if (a == "--online-port" && more) {
            online_port = app::parse_port(argv[++i]);
            if (!online_port) return usage(2);
        } else if (a == "--online-delay" && more) {
            online_delay = app::parse_delay(argv[++i]);
            if (!online_delay) return usage(2);
        } else if (a == "--online-address" && more) {
            online_address = argv[++i];
            if (!net::parse_target(online_address, online::kDefaultPort)) return usage(2);
        } else if (a == "--online-battle" && more) {
            const std::string v = argv[++i];
            if (v != "1v1" && v != "3v3") return usage(2);
            args.online.team = v == "3v3" ? 3 : 1;
        } else if (a == "--online-revives" && more) {
            const std::string v = argv[++i];
            if (v != "off" && v != "0" && v != "1" && v != "2" && v != "3") return usage(2);
            args.online.revives = static_cast<std::uint8_t>(v == "off" ? 0 : v[0] - '0');
        } else if (a == "--online-prepare" && more) args.online_prepare = assets::path_of(argv[++i]);
        else if (a == "--online-menu") args.online_menu = true;
        else if (a == "--online-check" && more) args.online.check = static_cast<std::uint32_t>(std::strtoul(argv[++i], nullptr, 10));
        else if (a == "--online-frames" && more) args.online.frames = static_cast<std::uint32_t>(std::strtoul(argv[++i], nullptr, 10));
        else if (a == "--online-press" && more) {
            ps2::Press press;
            if (!ps2::parse_press(argv[++i], press)) return usage(2);
            args.online.presses.push_back(press);
        } else if (a == "--press" && more) {
            ps2::Press press;
            if (!ps2::parse_press(argv[++i], press)) return usage(2);
            ps2::g_options.presses.push_back(press);
        } else {
            std::fprintf(stderr, "opción desconocida o incompleta: %s\n", a.c_str());
            return usage(2);
        }
    }
    if (args.benchmark) {
        args.setup.headless = true;
        ps2::g_options.max_frames = args.benchmark;
    }
    const fs::path work = args.worker ? fs::path("tmp") / "vu1_workers" / ("w_" + std::to_string(*args.worker)) : fs::path("tmp");
    if ((args.worker || args.benchmark) && args.saves == home / "saves") args.saves = work / "saves";
    if (!ps2::g_options.frames_dir.empty() && !args.setup.headless) return usage(2);
    platform::log_to(args.saves / "saintseiya.log");
    std::fprintf(stderr, "[version] %s (para los mods, %s)\n", mods::kReleaseName, mods::kModsVersion);

    std::error_code error;
    const fs::path options_file = args.saves / "saintseiya.ini";
    std::vector<std::string> problems;
    args.settings = app::load_settings(options_file, problems);
    for (const std::string &line : problems) std::fprintf(stderr, "[opciones] %s: no se entiende «%s»\n", assets::utf8(options_file.filename()).c_str(), line.c_str());
    // Lo pedido en la línea de órdenes manda, y entonces nada de esta corrida se guarda.
    if (!fullscreen && !aspect && !menus && !backend && !interpolation && !limit && !hz && !scale && !look && !sheen && !damage && !blood && !mod_names && !online_port && !online_delay && online_address.empty()) args.settings_file = options_file;
    if (fullscreen) args.settings.fullscreen = *fullscreen;
    if (aspect) args.settings.aspect = *aspect;
    if (menus) args.settings.menus = *menus;
    if (backend) args.settings.backend = *backend;
    if (interpolation) args.settings.interpolation = *interpolation;
    if (limit) args.settings.limit = *limit;
    if (hz) args.settings.hz = *hz;
    ps2::g_options.sixty = args.settings.hz == 60;
    if (scale) args.settings.scale = *scale;
    if (look) args.settings.look = *look;
    if (sheen) args.settings.armor_sheen = *sheen;
    if (sheen_percent) args.settings.armor_sheen_percent = *sheen_percent;
    if (damage) args.settings.armor_damage = *damage;
    if (damage_percent) args.settings.armor_damage_percent = *damage_percent;
    if (blood) args.settings.blood = *blood;
    if (mod_names) args.settings.mods = *mod_names;
    if (online_port) args.settings.online_port = *online_port;
    if (online_delay) args.settings.online_delay = *online_delay;
    if (!online_address.empty()) args.settings.online_address = online_address;
    if (args.setup.headless && aspect) ps2::g_picture_aspect = app::picture_aspect(*aspect, 16, 9), ps2::g_picture_fill = args.settings.menus == app::Menus::fill;
    args.setup.backend = args.settings.backend;
    args.setup.assets = args.assets;
    args.setup.look_in = {home, home / "iso", fs::current_path(error), fs::current_path(error) / "iso"};
    try {
        if (!app::ensure_assets(args.setup)) return 1;
        if (args.install_only) return 0;
#ifdef __ANDROID__
        platform::android::on_mods([names = args.settings.mods, folder = args.mods, config = args.saves / "mods_config.json"](const std::string &asked) mutable {
            const std::vector<std::string> before = names;
            const std::string list = app::phone_mods(folder, config, names, asked);
            if (names != before) {
                std::string line = "mods = ";
                for (std::size_t i = 0; i < names.size(); ++i) line += (i ? ", " : "") + names[i];
                platform::android::ask_options(line);
            }
            return list;
        });
#endif
        if (args.export_base) return app::export_mods(args.setup, *args.export_base) ? 0 : 1;
        // El proceso auxiliar de ONLINE comparte los sonidos ya convertidos del que lo llamó (saves/online/<sala>).
        const bool helper = !args.online_prepare.empty();
        const fs::path cache = (helper ? args.online_prepare.parent_path().parent_path() : args.saves) / "cache" / "audio";
        app::ActiveMods active_mods;
        // Voz «Latino» elegida en Opciones: el auxiliar de ONLINE recibe la lista ya ordenada (o.mods).
        // Las carpetas de mods/ con mod.json, en el orden del launcher (saves/mods_config.json), y despues las de la clave mods del ini.
        // Con --mods, solo las pedidas. El auxiliar recibe la lista ya hecha.
        args.active_mods = args.settings.mods;
        if (!helper) {
            const std::string api = gl1_asked(args.setup.backend) ? "gl1" : gdi_asked(args.setup.backend) ? "gdi" : opengl_asked(args.setup.backend) ? "opengl" : platform::backend_name(args.setup.backend);
            const mods::Catalog catalog = mod_names ? mods::scan(args.mods, std::nullopt, {}) : mods::scan_with(args.mods, args.saves / "mods_config.json", args.settings.mods);
            std::vector<std::string> notes = catalog.notes, off;
            if (mod_names) {
                std::erase_if(args.active_mods, [&](const std::string &name) {
                    const mods::Mod *m = catalog.find(name);
                    const std::string why = m ? mods::blocked(*m, api) : "";
                    if (!why.empty()) notes.push_back(name + ": no se carga, " + why);
                    return !why.empty();
                });
            } else {
                args.active_mods = mods::active(catalog, api, args.settings.mods, &notes);
                for (const mods::Mod &m : catalog.mods)
                    if (std::ranges::find(args.active_mods, m.folder) == args.active_mods.end()) off.push_back(m.folder);
            }
            for (const std::string &note : notes) std::fprintf(stderr, "[mods] %s\n", note.c_str());
            app::latino_voice(memcard.empty() ? args.saves / "memcard.ps2" : ps2::os::path(memcard), args.mods, args.active_mods, off);
            if (catalog.mods.empty()) args.settings.mods = args.active_mods;
        }
        const mods::Extras extras = mods::read_extras(args.mods, args.active_mods);
        for (const std::string &note : extras.notes) std::fprintf(stderr, "[mods] %s\n", note.c_str());
        for (const std::string &name : extras.online_unsafe) args.online_off += (args.online_off.empty() ? "" : ", ") + name;
        // Los presets de los mods, solo por esta vez y debajo de lo pedido en la linea de ordenes: el ini conserva lo que eligio el jugador.
        app::Settings shown = args.settings;
        // MOD-HOOK: que opciones puede fijar un preset de mod y quien gana frente a la linea de ordenes y a las variables de entorno.
        if (const mods::Preset &p = extras.preset; !helper) {
            if (p.sheen && !sheen) shown.armor_sheen = *p.sheen;
            if (p.sheen_percent && !sheen_percent) shown.armor_sheen_percent = *p.sheen_percent;
            if (p.damage && !damage) shown.armor_damage = *p.damage;
            if (p.damage_percent && !damage_percent) shown.armor_damage_percent = *p.damage_percent;
            if (p.blood && !blood) shown.blood = *p.blood;
            if (p.light_particles) shown.light_particles = *p.light_particles;
            if (p.audio_hd) shown.audio_hd = *p.audio_hd;
            if (const auto s = p.scale ? app::parse_scale(*p.scale) : std::nullopt; s && !scale) shown.scale = *s;
            if (p.disc_ram_mb && ps2::os::env("PS2_DISC_RAM").empty()) ps2::os::set_env("PS2_DISC_RAM", std::to_string(*p.disc_ram_mb));
            if (p.low_power.value_or(false) && ps2::os::env("PS2_GPU_LOW_POWER").empty()) ps2::os::set_env("PS2_GPU_LOW_POWER", "1");
        }
        if (!extras.bba.empty()) {
            if (ps2::os::env("PS2_BBA_SCRIPTS").empty()) ps2::os::set_env("PS2_BBA_SCRIPTS", mods::bba_table(extras.bba));
            std::fprintf(stderr, "[mods] tiempos de %zu Big Bang Attack leidos; el motor de la %s todavia no los usa\n", extras.bba.size(), mods::kModsVersion);
        }
        if (!app::prepare_mods(args.setup, args.mods, args.active_mods, cache, !helper, active_mods)) return 0;
        args.mods_id = active_mods.id;
        if (!helper) app::use_pictures(active_mods.plan);
        auto disc = std::make_shared<assets::AssetDisc>(args.assets, active_mods.files);
        for (const std::string &note : disc->notes()) std::fprintf(stderr, "[mods] %s\n", note.c_str());
        // PS2_DISC_RAM=1 (256 MB) o =<MB>: los archivos del combate quedan en memoria para los relevos y las revanchas.
        if (const int mb = std::atoi(ps2::os::env("PS2_DISC_RAM").c_str()); mb > 0) {
            disc->keep(mb == 1 ? kDefaultDiscRamMb : static_cast<std::size_t>(std::min(mb, kMostDiscRamMb)));
            static assets::AssetDisc *kept = disc.get();
            ps2online::g_expect_fighter = [](unsigned id) { kept->expect(id); };
        }
        // mods/characters: que hace cada golpe en la armadura (docs/MODDING_PERSONAJES.md). ONLINE exige los mismos en las dos PC.
        // MOD-HOOK: orden de carga de personajes: config/characters de los mods activos y al final mods/characters.
        std::vector<fs::path> character_folders = extras.characters;
        character_folders.push_back(args.mods / "characters");
        const mods::Characters characters = mods::read_characters(character_folders);
        for (const std::string &note : characters.notes) std::fprintf(stderr, "[personajes] %s\n", note.c_str());
        args.characters_id = characters.id;
        if (!characters.table.empty()) ps2::os::set_env("PS2_CHARACTERS", characters.table);
        if (app::latino_voice_label(active_mods)) ps2::os::set_env("PS2_VOZ_LATINA", "1");  // Opciones > Voz ofrece «Latino»
        // Paquete del idioma «Latino» (salida de tools/latino/build.py) en latino/ junto al programa: bandera mexicana en la
        // pantalla de idiomas y subtítulos (F-0119). Las voces latinas vienen de los mods de doblaje (VOZ_LATINA).
        if (const fs::path pack = extras.latino.empty() ? home / "latino" : extras.latino; ps2::os::env("PS2_LATINO").empty() && fs::is_directory(pack, error) && !fs::is_empty(pack, error))
            ps2::os::set_env("PS2_LATINO", assets::utf8(pack));
        // Doblaje por número de entrada: lo resuelve el runtime, que sabe convertir .wav y .ogg al formato del juego.
        if (const fs::path dub = args.assets / assets::kMods / "audio"; fs::is_directory(dub, error) && !fs::is_empty(dub, error) && ps2::os::env("PS2_CUSTOM_AUDIO").empty())
            ps2::os::set_env("PS2_CUSTOM_AUDIO", assets::utf8(dub));
        if (!ps2::disc::open("assets", disc->bytes(), [disc](std::uint64_t at, void *out, std::size_t n) { return disc->read(at, out, n); })) return 1;

        fs::create_directories(args.saves, error);
        ps2::g_options.disc_program = true;
        ps2::g_options.game_dir = ps2::g_options.quick_dir = assets::utf8(args.saves);
        ps2::g_options.memcard_path = memcard.empty() ? assets::utf8(args.saves / "memcard.ps2") : memcard;
        if (ps2::os::env("PS2_OVERRIDES").empty()) ps2::os::set_env("PS2_OVERRIDES", "1");
        if ((args.light_particles || shown.light_particles) && ps2::os::env("PS2_LIGHT_PARTICLES").empty()) ps2::os::set_env("PS2_LIGHT_PARTICLES", "1");
        if (shown.audio_hd && !args.setup.headless && ps2::os::env("PS2_AUDIO_HD").empty()) ps2::os::set_env("PS2_AUDIO_HD", "1");
        if (gl1_asked(args.setup.backend) && ps2::os::env("PS2_GS").empty()) ps2::os::set_env("PS2_GS", "gl1");
        // Con OpenGL pedido, el dibujo del juego va por software desde el arranque (PS2_GS se respeta si ya viene puesto).
        if (!args.setup.headless && (opengl_asked(args.setup.backend) || gdi_asked(args.setup.backend)) && ps2::os::env("PS2_GS").empty()) ps2::os::set_env("PS2_GS", "software");
        // Vulkan o Direct3D 12 elegidos en el launcher: se le pasan a WebGPU (PS2_GPU_BACKEND se respeta si ya viene puesto).
        if ((args.setup.backend == platform::Backend::vulkan || args.setup.backend == platform::Backend::dx12) && ps2::os::env("PS2_GPU_BACKEND").empty())
            ps2::os::set_env("PS2_GPU_BACKEND", platform::backend_name(args.setup.backend));
        // En un telefono dibuja siempre la placa: el pintor exacto por computo tarda medio segundo por imagen en una Adreno 610.
        if constexpr (app::kPhone)
            for (const char *name : {"PS2_GPU_HW", "PS2_NATIVE_RENDER", "PS2_NATIVE_RENDER_TEX", "PS2_NATIVE_MALLAS", "PS2_NATIVE_VIF"})
                if (ps2::os::env(name).empty()) ps2::os::set_env(name, "1");
        // Y cada programa se arma cuando hace falta: mientras se arma en otro hilo dibujaria ese pintor.
        if (app::kPhone && ps2::os::env("PS2_GPU_HW_ASYNC").empty()) ps2::os::set_env("PS2_GPU_HW_ASYNC", "0");
        if (app::kPhone && ps2::os::env("PS2_DEFER_LATE").empty()) ps2::os::set_env("PS2_DEFER_LATE", "1");  // los destellos responden una imagen despues; en ONLINE no se usa
#ifdef __ANDROID__
        if (ps2::os::env("PS2_INTERP_WARP").empty()) ps2::os::set_env("PS2_INTERP_WARP", "1");  // los cuadros intermedios salen de las dos imagenes terminadas (gs/gpu/warp.inc del motor)
        if (!helper && ps2::os::env("PS2_HW_PIPELINES").empty()) ps2::os::set_env("PS2_HW_PIPELINES", assets::utf8(platform::android::card_programs(args.saves, !app::armor_switches(shown).empty())));
#endif
        // Graficos mejorados: solo con la placa dibujando. Una variable que ya viene puesta manda, como en las demas opciones.
        if (const auto switches = app::armor_switches(shown); !switches.empty()) {
            const std::string gs = ps2::os::env("PS2_GS");
            const bool by_card = !opengl_asked(args.setup.backend) && !gdi_asked(args.setup.backend) && !gl1_asked(args.setup.backend) && (gs.empty() || gs == "gpu");
            if (!by_card) std::fprintf(stderr, "[graficos] brillo, daño y sangre necesitan Vulkan o Direct3D 12: quedan apagados con esta API\n");
            for (const auto &[name, value] : switches)
                if (by_card && ps2::os::env(name.c_str()).empty()) ps2::os::set_env(name.c_str(), value);
            if (by_card)
                std::fprintf(stderr, "[graficos] brillo %s (%u), daño %s (%u), sangre %s; la resolución interna queda en 1x\n", shown.armor_sheen ? "si" : "no", shown.armor_sheen_percent,
                             shown.armor_damage ? "si" : "no", shown.armor_damage_percent, shown.blood ? "si" : "no");
        }
        // shaders/ de los mods: solo con la placa por WebGPU, y ya probados. El de la ventana no hace falta sin ventana.
        if (const std::string gs = ps2::os::env("PS2_GS"); !helper && (gs.empty() || gs == "gpu") && !opengl_asked(args.setup.backend) && !gdi_asked(args.setup.backend) && !gl1_asked(args.setup.backend)) {
            if (ps2::os::env("PS2_GS_SHADER").empty())
                if (const fs::path file = app::usable_gs_shader(args.setup, extras.gs_shaders, args.saves / "cache" / "shaders", [](const std::string &file) { ps2::os::set_env("PS2_GS_SHADER", file); }); !file.empty()) {
                    ps2::os::set_env("PS2_GS_SHADER", assets::utf8(file));
                    // Lo dibujado puede volver a la memoria del juego: con otro dibujo, las dos PC de ONLINE no serian iguales.
                    args.online_off += (args.online_off.empty() ? "" : ", ") + assets::utf8(file.parent_path().parent_path().filename()) + " (shaders/gs.wgsl)";
                }
            if (!args.setup.headless && ps2::os::env("PS2_BLIT_SHADER").empty())
                if (const fs::path file = app::usable_screen_shader(args.setup, extras.screens, !ps2::os::env("PS2_GPU_LOW_POWER").empty()); !file.empty()) ps2::os::set_env("PS2_BLIT_SHADER", assets::utf8(file));
        }
        ps2::read_switches();
        // Sin ventana, 1x salvo que se pida: las pruebas comparan con las imágenes del juego.
        if (scale || (!args.setup.headless && ps2::os::env("PS2_SCALE").empty())) ps2::set_video_scale(app::scale_code(shown.scale));
        register_generated_code();
        register_generated_vu();

        Watcher watcher;
        if (!args.record.empty()) watcher.recorder = std::make_unique<interp::Recorder>(assets::path_of(args.record));
        Watcher *const active = watcher.recorder ? &watcher : nullptr;
        std::unique_ptr<online::Prepare> prepare;
        std::unique_ptr<online::Play> play;
        if (!args.online_prepare.empty()) {
            prepare = std::make_unique<online::Prepare>(args.online_prepare);
            ps2::netplay::set_host(prepare.get());
            ps2::netplay::together(true);  // el estado comun tiene que salir igual en las dos maquinas
        } else if ((!args.setup.headless || args.online_menu) && (play = make_online(args))) {
            ps2online::g_panel = play.get();
            ps2::netplay::set_host(play.get());
        }
        if (args.benchmark) {
            app::vu1_bench::start(work / "vu1_report.json");
            ps2::vu::harness::observe([](std::uint64_t key, std::uint32_t) { app::vu1_bench::vu1_start(key); }, app::vu1_bench::xgkick, app::vu1_bench::vu1_end);
        }
        int result = args.setup.headless ? run_headless(active) : run_window(args, active, play.get());
        if (!app::vu1_bench::finish()) result = 1;
        if (prepare) result = prepare->done() ? 0 : 1;
        play.reset();  // corta el proceso auxiliar y se despide del otro jugador
        if (active) watcher.report();
        watcher.recorder.reset();
        ps2::flush_memory_card();
        std::fflush(nullptr);
#ifdef __ANDROID__
        if (!args.setup.headless) platform::android::leave();
        platform::android::log_flush();
#endif
        std::_Exit(result);  // el hilo del VU1 no termina nunca: no se lo puede esperar
    } catch (const std::exception &e) {
        std::fprintf(stderr, "error: %s\n", e.what());
        if (!args.setup.headless) platform::message(nullptr, true, "Saint Seiya: The Sanctuary", e.what());
        return 1;
    }
}
