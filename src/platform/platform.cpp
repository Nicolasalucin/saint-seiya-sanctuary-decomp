#include "platform.hpp"
#include "sound_queue.hpp"

#include <SDL3/SDL.h>
#ifdef __ANDROID__
#include "android.hpp"
#endif

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <mutex>
#include <set>
#include <stdexcept>
#include <utility>
#include <vector>
#include <iterator>

namespace platform {

namespace {

enum Bit { kSelect, kL3, kR3, kStart, kUp, kRight, kDown, kLeft, kL2, kR2, kL1, kR1, kTriangle, kCircle, kCross, kSquare };
constexpr std::uint16_t bit(Bit b) { return static_cast<std::uint16_t>(1u << b); }

// SDL nombra los cuatro botones por su lugar (sur, este, oeste, norte): el mapa sirve para cualquier marca de mando.
constexpr std::pair<SDL_GamepadButton, Bit> kPadButtons[] = {
    {SDL_GAMEPAD_BUTTON_SOUTH, kCross},       {SDL_GAMEPAD_BUTTON_EAST, kCircle},    {SDL_GAMEPAD_BUTTON_WEST, kSquare},
    {SDL_GAMEPAD_BUTTON_NORTH, kTriangle},    {SDL_GAMEPAD_BUTTON_BACK, kSelect},    {SDL_GAMEPAD_BUTTON_START, kStart},
    {SDL_GAMEPAD_BUTTON_LEFT_STICK, kL3},     {SDL_GAMEPAD_BUTTON_RIGHT_STICK, kR3}, {SDL_GAMEPAD_BUTTON_LEFT_SHOULDER, kL1},
    {SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER, kR1}, {SDL_GAMEPAD_BUTTON_DPAD_UP, kUp},     {SDL_GAMEPAD_BUTTON_DPAD_DOWN, kDown},
    {SDL_GAMEPAD_BUTTON_DPAD_LEFT, kLeft},    {SDL_GAMEPAD_BUTTON_DPAD_RIGHT, kRight}};

// Por lugar en el teclado, no por letra. Flechas: cruceta; WASD: palanca izquierda.
constexpr std::pair<SDL_Scancode, Bit> kKeys[] = {
    {SDL_SCANCODE_UP, kUp},    {SDL_SCANCODE_DOWN, kDown}, {SDL_SCANCODE_LEFT, kLeft},  {SDL_SCANCODE_RIGHT, kRight},
    {SDL_SCANCODE_K, kCross},  {SDL_SCANCODE_L, kCircle},  {SDL_SCANCODE_J, kSquare},   {SDL_SCANCODE_I, kTriangle},
    {SDL_SCANCODE_Q, kL1},     {SDL_SCANCODE_E, kR1},      {SDL_SCANCODE_1, kL2},       {SDL_SCANCODE_3, kR2},
    {SDL_SCANCODE_Z, kL3},     {SDL_SCANCODE_C, kR3},      {SDL_SCANCODE_RETURN, kStart}, {SDL_SCANCODE_BACKSPACE, kSelect}};

constexpr Bit kButtonBits[] = {kUp, kDown, kLeft, kRight, kCross, kCircle, kSquare, kTriangle, kL1, kR1, kL2, kR2, kL3, kR3, kStart, kSelect};
static_assert(std::size(kButtonBits) == std::size(kKeyButtons));

// Las teclas de fábrica con los cambios del jugador: la tecla nueva deja de hacer lo que hacía y el botón deja sus teclas viejas.
std::vector<std::pair<SDL_Scancode, Bit>> key_table(const std::map<std::string, std::string> &changes) {
    std::vector<std::pair<SDL_Scancode, Bit>> table(std::begin(kKeys), std::end(kKeys));
    for (const auto &[button, name] : changes) {
        const int at = key_button(button);
        const SDL_Scancode key = SDL_GetScancodeFromName(name.c_str());
        if (at < 0 || key == SDL_SCANCODE_UNKNOWN) continue;
        const Bit b = kButtonBits[at];
        std::erase_if(table, [&](const auto &e) { return e.second == b || e.first == key; });
        table.emplace_back(key, b);
    }
    return table;
}

[[noreturn]] void fail(const std::string &what) { throw std::runtime_error(what + ": " + SDL_GetError()); }

}

std::uint64_t ram_mb() { return static_cast<std::uint64_t>(std::max(SDL_GetSystemRAM(), 0)); }

std::optional<Backend> parse_backend(const std::string &text) {
    if (text == "auto") return Backend::automatic;
    if (text == "opengl" || text == "gl") return Backend::opengl;
    if (text == "vulkan") return Backend::vulkan;
    if (text == "dx12" || text == "d3d12") return Backend::dx12;
    if (text == "gdi") return Backend::gdi;
    if (text == "gl1") return Backend::gl1;
    if (text == "gl2") return Backend::gl2;
    return std::nullopt;
}

const char *backend_name(Backend backend) {
    switch (backend) {
    case Backend::opengl: return "opengl";
    case Backend::vulkan: return "vulkan";
    case Backend::dx12: return "dx12";
    case Backend::gdi: return "gdi";
    case Backend::gl1: return "gl1";
    case Backend::gl2: return "gl2";
    default: return "auto";
    }
}

int key_button(const std::string &name) {
    for (std::size_t i = 0; i < std::size(kKeyButtons); ++i)
        if (name == kKeyButtons[i]) return static_cast<int>(i);
    return -1;
}

bool known_key(const std::string &key_name) { return !key_name.empty() && SDL_GetScancodeFromName(key_name.c_str()) != SDL_SCANCODE_UNKNOWN; }

std::uint8_t axis_byte(int value) {
    constexpr int kDead = 3500;  // de 32767
    if (std::abs(value) <= kDead) return 0x80;
    const double v = (std::abs(value) - kDead) / double(32767 - kDead) * (value < 0 ? -1 : 1);
    return static_cast<std::uint8_t>(std::clamp(static_cast<int>(std::lround(128 + v * 127.5)), 0, 255));
}

struct Window::Impl {
    SDL_Window *window = nullptr;
    SDL_Gamepad *pads[2] = {};
    Pad state[2];
    double rumbled[2][2] = {};
    std::uint64_t rumble_at[2] = {};
    std::set<SDL_Scancode> pressed;
    bool resized = false, typing = false, keyboard_p2 = false, by_keyboard = true;
    std::vector<std::pair<SDL_Scancode, Bit>> keys{std::begin(kKeys), std::end(kKeys)};
    std::string typed;
#ifdef __ANDROID__
    std::uint64_t enter_until = 0;  // el Enter del teclado en pantalla baja y sube en el mismo instante: se sostiene un poco para que el juego lo vea
#endif
    SDL_MetalView metal = nullptr;

    void open(SDL_JoystickID id) {
        for (SDL_Gamepad *slot : pads)
            if (slot && SDL_GetGamepadID(slot) == id) return;
        for (SDL_Gamepad *&slot : pads) {
            if (slot) continue;
            if ((slot = SDL_OpenGamepad(id))) by_keyboard = false, SDL_Log("[pad] %d: %s", static_cast<int>(&slot - pads) + 1, SDL_GetGamepadName(slot));
            return;
        }
    }
    void close(SDL_JoystickID id) {
        for (SDL_Gamepad *&slot : pads)
            if (slot && SDL_GetGamepadID(slot) == id) {
                SDL_CloseGamepad(slot);
                slot = nullptr;
            }
    }
    void read() {
        const int keyboard = keyboard_p2 && pads[0] ? 1 : 0;  // --teclado-2p: con un mando, el teclado pasa al jugador 2
        if (!pads[0] && !pads[1]) by_keyboard = true;
        for (int port = 0; port < 2; ++port) {
            Pad p;
            p.connected = port == 0 || keyboard_p2;  // el primero siempre está: es también el teclado
            if (SDL_Gamepad *g = pads[port]) {
                p.connected = true;
                for (const auto &[from, to] : kPadButtons)
                    if (SDL_GetGamepadButton(g, from)) p.buttons |= bit(to);
                p.axes = {axis_byte(SDL_GetGamepadAxis(g, SDL_GAMEPAD_AXIS_RIGHTX)), axis_byte(SDL_GetGamepadAxis(g, SDL_GAMEPAD_AXIS_RIGHTY)),
                          axis_byte(SDL_GetGamepadAxis(g, SDL_GAMEPAD_AXIS_LEFTX)), axis_byte(SDL_GetGamepadAxis(g, SDL_GAMEPAD_AXIS_LEFTY))};
                p.l2 = static_cast<std::uint8_t>(SDL_GetGamepadAxis(g, SDL_GAMEPAD_AXIS_LEFT_TRIGGER) >> 7);
                p.r2 = static_cast<std::uint8_t>(SDL_GetGamepadAxis(g, SDL_GAMEPAD_AXIS_RIGHT_TRIGGER) >> 7);
                if (p.l2 > 30) p.buttons |= bit(kL2);
                if (p.r2 > 30) p.buttons |= bit(kR2);
                if (p.buttons || std::any_of(p.axes.begin(), p.axes.end(), [](std::uint8_t a) { return a < 0x40 || a > 0xC0; })) by_keyboard = false;
            }
            if (port == 0 && typing) {  // las letras son texto
                const bool *keys = SDL_GetKeyboardState(nullptr);
                constexpr std::pair<SDL_Scancode, Bit> kTyping[] = {{SDL_SCANCODE_UP, kUp},        {SDL_SCANCODE_DOWN, kDown},     {SDL_SCANCODE_LEFT, kLeft},
                                                                    {SDL_SCANCODE_RIGHT, kRight},  {SDL_SCANCODE_RETURN, kCross},  {SDL_SCANCODE_KP_ENTER, kCross},
                                                                    {SDL_SCANCODE_ESCAPE, kCircle}};
                for (const auto &[from, to] : kTyping)
                    if (keys[from]) p.buttons |= bit(to);
#ifdef __ANDROID__
                if (SDL_GetTicks() < enter_until) p.buttons |= bit(kCross);
#endif
            } else if (port == keyboard && !(keyboard == 1 && typing)) {
                const bool *keys = SDL_GetKeyboardState(nullptr);
                const bool alt = keys[SDL_SCANCODE_LALT] || keys[SDL_SCANCODE_RALT];
                for (const auto &[from, to] : this->keys)
                    if (keys[from] && !(alt && from == SDL_SCANCODE_RETURN)) p.buttons |= bit(to), by_keyboard = true;
                if ((p.buttons & bit(kL2)) && p.l2 <= 30) p.l2 = 255;
                if ((p.buttons & bit(kR2)) && p.r2 <= 30) p.r2 = 255;
                const int x = keys[SDL_SCANCODE_D] - keys[SDL_SCANCODE_A], y = keys[SDL_SCANCODE_S] - keys[SDL_SCANCODE_W];
                if (x) p.axes[2] = x < 0 ? 0x00 : 0xFF;
                if (y) p.axes[3] = y < 0 ? 0x00 : 0xFF;
            }
#ifdef __ANDROID__
            if (port == 0) android::touch(p);
#endif
            state[port] = p;
        }
    }
};

namespace {
#ifndef __ANDROID__
// Una ventana con borde que no entra en la pantalla (sin la barra de tareas) se achica con su misma proporcion y queda centrada.
void keep_inside(SDL_Window *window) {
    if (SDL_GetWindowFlags(window) & (SDL_WINDOW_FULLSCREEN | SDL_WINDOW_MAXIMIZED | SDL_WINDOW_MINIMIZED)) return;
    SDL_Rect room{};
    int top = 0, left = 0, bottom = 0, right = 0, x = 0, y = 0;
    WindowSize now;
    if (!SDL_GetDisplayUsableBounds(SDL_GetDisplayForWindow(window), &room) || !SDL_GetWindowSize(window, &now.width, &now.height)) return;
    SDL_GetWindowBordersSize(window, &top, &left, &bottom, &right);
    const WindowSize inside{room.w - left - right, room.h - top - bottom}, size = fit_window(now, inside);
    if (!(size == now)) SDL_SetWindowSize(window, size.width, size.height);
    SDL_GetWindowPosition(window, &x, &y);
    if (x < room.x + left || y < room.y + top || x + size.width > room.x + room.w - right || y + size.height > room.y + room.h - bottom)
        SDL_SetWindowPosition(window, room.x + left + std::max(0, inside.width - size.width) / 2, room.y + top + std::max(0, inside.height - size.height) / 2);
}
#endif
}  // namespace

Window::Window(const WindowOptions &o) : impl_(std::make_unique<Impl>()) {
#ifdef __ANDROID__
    SDL_SetHint(SDL_HINT_ORIENTATIONS, "LandscapeLeft LandscapeRight");  // si no, SDL deja girar la ventana con el telefono
    SDL_SetHint(SDL_HINT_ANDROID_TRAP_BACK_BUTTON, "1");
#endif
    if (!SDL_InitSubSystem(SDL_INIT_VIDEO | SDL_INIT_GAMEPAD)) fail("no se puede iniciar SDL");
    SDL_WindowFlags flags = SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIGH_PIXEL_DENSITY;
    if (o.fullscreen) flags |= SDL_WINDOW_FULLSCREEN;
    if (o.opengl) {
        SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
        SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
        SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
        SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);
        flags |= SDL_WINDOW_OPENGL;
    }
#ifdef __APPLE__
    else flags |= SDL_WINDOW_METAL;
#endif
    impl_->keyboard_p2 = o.keyboard_p2;
    impl_->keys = key_table(o.keys);
    if (!(impl_->window = SDL_CreateWindow(o.title.c_str(), o.width, o.height, flags))) fail("no se puede abrir la ventana");
#ifndef __ANDROID__
    keep_inside(impl_->window);
#endif
    SDL_RaiseWindow(impl_->window);
    if (o.fullscreen) SDL_HideCursor();
    int count = 0;
    if (SDL_JoystickID *ids = SDL_GetGamepads(&count)) {
        for (int i = 0; i < count; ++i) impl_->open(ids[i]);
        SDL_free(ids);
    }
    impl_->read();
}

Window::~Window() {
    for (SDL_Gamepad *g : impl_->pads)
        if (g) SDL_CloseGamepad(g);
    if (impl_->metal) SDL_Metal_DestroyView(impl_->metal);
    SDL_ShowCursor();
    SDL_DestroyWindow(impl_->window);
}

bool Window::poll() {
    impl_->pressed.clear();
    bool open = true;
    for (SDL_Event e; SDL_PollEvent(&e);) {
        switch (e.type) {
        case SDL_EVENT_QUIT:
        case SDL_EVENT_WINDOW_CLOSE_REQUESTED: open = false; break;
        case SDL_EVENT_GAMEPAD_ADDED: impl_->open(e.gdevice.which); break;
        case SDL_EVENT_GAMEPAD_REMOVED: impl_->close(e.gdevice.which); break;
        case SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED: impl_->resized = true; break;
        case SDL_EVENT_WINDOW_ENTER_FULLSCREEN: SDL_HideCursor(); break;
        case SDL_EVENT_WINDOW_LEAVE_FULLSCREEN:
            SDL_ShowCursor();
#ifndef __ANDROID__
            keep_inside(impl_->window);
#endif
            break;
        case SDL_EVENT_TEXT_INPUT:
            if (impl_->typing) impl_->typed += e.text.text;
            break;
        case SDL_EVENT_KEY_DOWN:
            if (impl_->typing && e.key.scancode == SDL_SCANCODE_BACKSPACE) impl_->typed += '\b';  // también al repetir
            if (impl_->typing && e.key.scancode == SDL_SCANCODE_V && (e.key.mod & SDL_KMOD_CTRL) && !e.key.repeat) {
                impl_->typed += copied_text();
            }
#ifdef __ANDROID__
            if (impl_->typing && (e.key.scancode == SDL_SCANCODE_RETURN || e.key.scancode == SDL_SCANCODE_KP_ENTER)) impl_->enter_until = SDL_GetTicks() + 100;
#endif
            if (e.key.repeat) break;
            impl_->pressed.insert(e.key.scancode);
            if (e.key.scancode == SDL_SCANCODE_F11 || (e.key.scancode == SDL_SCANCODE_RETURN && (e.key.mod & SDL_KMOD_ALT)))
                SDL_SetWindowFullscreen(impl_->window, !fullscreen());
            break;
        default: break;
        }
    }
    impl_->read();
    return open;
}

const Pad &Window::pad(int port) const { return impl_->state[port & 1]; }
bool Window::keyboard() const { return impl_->by_keyboard; }

void Window::rumble(int port, double strong, double weak) {
    port &= 1;
    SDL_Gamepad *g = impl_->pads[port];
    const std::uint64_t now = SDL_GetTicks();
    double *was = impl_->rumbled[port];
    // La orden dura 250 ms: se repite mientras siga y se manda enseguida cuando cambia.
    const bool same = strong == was[0] && weak == was[1], quiet = strong == 0 && weak == 0;
    if (!g || (same && (quiet || now - impl_->rumble_at[port] < 150))) return;
    was[0] = strong, was[1] = weak, impl_->rumble_at[port] = now;
    const auto level = [](double v) { return static_cast<Uint16>(std::clamp(v, 0.0, 1.0) * 65535); };
    SDL_RumbleGamepad(g, level(strong), level(weak), 250);
}

bool Window::key_pressed(const char *name) const { return impl_->pressed.count(SDL_GetScancodeFromName(name)) != 0; }

void Window::typing(bool on) {
    if (on == impl_->typing) return;
    impl_->typing = on;
    impl_->typed.clear();
#ifdef __ANDROID__
    // El teclado del telefono tapa la mitad de abajo: el sistema sube la imagen hasta que se vea esta parte, la del aviso que esta debajo del renglon de JOIN.
    int w = 0, h = 0;
    SDL_GetWindowSize(impl_->window, &w, &h);
    const SDL_Rect visible{w / 4, h * 6 / 10, w / 2, h / 10};
    if (on) SDL_SetTextInputArea(impl_->window, &visible, 0);
#endif
    if (on) SDL_StartTextInput(impl_->window);
    else SDL_StopTextInput(impl_->window);
}

bool Window::typing() const { return impl_->typing; }

std::string Window::typed() { return std::exchange(impl_->typed, {}); }

void copy_text(const std::string &text) { SDL_SetClipboardText(text.c_str()); }
std::string copied_text() {
    std::string out;
    if (char *text = SDL_GetClipboardText()) {
        out = text;
        SDL_free(text);
    }
    return out;
}

void Window::size(std::uint32_t &width, std::uint32_t &height) const {
    int w = 0, h = 0;
    SDL_GetWindowSizeInPixels(impl_->window, &w, &h);
#ifdef __ANDROID__
    // La imagen del juego tiene 512x448: con 720 renglones alcanza, y el sistema la estira a toda la pantalla sin costo para la placa.
    constexpr int kLines = 720;
    if (h > kLines) w = (w * kLines / h + 4) / 8 * 8, h = kLines;
#endif
    width = static_cast<std::uint32_t>(w), height = static_cast<std::uint32_t>(h);
}

bool Window::resized() { return std::exchange(impl_->resized, false); }

bool Window::fullscreen() const { return (SDL_GetWindowFlags(impl_->window) & SDL_WINDOW_FULLSCREEN) != 0; }

double Window::refresh_rate() const {
    const SDL_DisplayMode *mode = SDL_GetCurrentDisplayMode(SDL_GetDisplayForWindow(impl_->window));
    return mode ? static_cast<double>(mode->refresh_rate) : 0.0;
}

NativeWindow Window::native() {
    NativeWindow n;
    const SDL_PropertiesID p = SDL_GetWindowProperties(impl_->window);
#ifdef __ANDROID__
    if (void *surface = SDL_GetPointerProperty(p, SDL_PROP_WINDOW_ANDROID_WINDOW_POINTER, nullptr)) n = {NativeWindow::android, nullptr, 0, surface};
    return n;
#endif
    if (void *hwnd = SDL_GetPointerProperty(p, SDL_PROP_WINDOW_WIN32_HWND_POINTER, nullptr)) {
        n = {NativeWindow::win32, SDL_GetPointerProperty(p, SDL_PROP_WINDOW_WIN32_INSTANCE_POINTER, nullptr), 0, hwnd};
    } else if (void *surface = SDL_GetPointerProperty(p, SDL_PROP_WINDOW_WAYLAND_SURFACE_POINTER, nullptr)) {
        n = {NativeWindow::wayland, SDL_GetPointerProperty(p, SDL_PROP_WINDOW_WAYLAND_DISPLAY_POINTER, nullptr), 0, surface};
    } else if (void *display = SDL_GetPointerProperty(p, SDL_PROP_WINDOW_X11_DISPLAY_POINTER, nullptr)) {
        n = {NativeWindow::x11, display, static_cast<std::uint64_t>(SDL_GetNumberProperty(p, SDL_PROP_WINDOW_X11_WINDOW_NUMBER, 0)), nullptr};
    }
#ifdef __APPLE__
    else if (impl_->metal || (impl_->metal = SDL_Metal_CreateView(impl_->window))) {
        n = {NativeWindow::metal, nullptr, 0, SDL_Metal_GetLayer(impl_->metal)};
    }
#endif
    return n;
}

void Window::title(const std::string &text) { SDL_SetWindowTitle(impl_->window, text.c_str()); }
SDL_Window *Window::sdl() const { return impl_->window; }

std::optional<std::filesystem::path> ask_for_iso(Window &window, const std::filesystem::path &folder) {
    struct Answer {
        std::mutex lock;
        bool done = false;
        std::string path;
    };
    // El cuadro puede contestar desde otro hilo y después de que esta función terminó: la respuesta vive por su cuenta.
    auto answer = std::make_shared<Answer>();
    static const SDL_DialogFileFilter filters[] = {{"Imagen de disco (*.iso)", "iso"}, {"Todos los archivos", "*"}};
    const std::u8string where = folder.u8string();
#ifdef __ANDROID__
    constexpr int kFilters = 0;  // hay administradores de archivos que no conocen el tipo de una .iso y la dejan gris
#else
    constexpr int kFilters = 2;
#endif
    SDL_ShowOpenFileDialog(
        [](void *data, const char *const *files, int) {
            const std::unique_ptr<std::shared_ptr<Answer>> a(static_cast<std::shared_ptr<Answer> *>(data));
            const std::lock_guard guard((*a)->lock);
            if (files && files[0]) (*a)->path = files[0];
            (*a)->done = true;
        },
        new std::shared_ptr<Answer>(answer), window.sdl(), kFilters ? filters : nullptr, kFilters, reinterpret_cast<const char *>(where.c_str()), false);
    for (;;) {
        const bool open = window.poll();
        {
            const std::lock_guard guard(answer->lock);
            if (answer->done) {
                if (answer->path.empty()) return std::nullopt;
#ifdef __ANDROID__
                SDL_IOStream *stream = SDL_IOFromFile(answer->path.c_str(), "rb");  // content://...; queda abierto hasta que termina el programa
                auto *file = stream ? static_cast<std::FILE *>(SDL_GetPointerProperty(SDL_GetIOProperties(stream), SDL_PROP_IOSTREAM_STDIO_FILE_POINTER, nullptr)) : nullptr;
                if (!file) {
                    std::fprintf(stderr, "[assets] no se pudo abrir lo elegido: %s\n", SDL_GetError());
                    return std::nullopt;
                }
                return std::filesystem::path("fd:" + std::to_string(fileno(file)));
#endif
                return std::filesystem::path(std::u8string(answer->path.begin(), answer->path.end()));
            }
        }
        if (!open) return std::nullopt;
        SDL_Delay(10);
    }
}

void quit() { SDL_Quit(); }

void message(Window *window, bool error, const std::string &title, const std::string &text) {
    SDL_ShowSimpleMessageBox(error ? SDL_MESSAGEBOX_ERROR : SDL_MESSAGEBOX_INFORMATION, title.c_str(), text.c_str(), window ? window->sdl() : nullptr);
}

struct Audio::Impl {
    SDL_AudioStream *stream = nullptr;
    std::string why;
    SoundQueue queue = refill();      // solo el hilo que emula
    double ends = 0;                  // cuando termina lo que ya se mando, en seconds()
    std::vector<std::int16_t> held;   // lo que espera a que se junte bastante
    std::atomic<std::uint64_t> dry{0}, heard{0};
    bool loud = false, cut = false;   // si el ultimo tramo mandado terminaba con sonido; si despues se vacio la cola
    std::atomic<double> held_ms{0}, silent_ms{0};
    static SoundQueue refill() {  // SS_SOUND_REFILL=0 (pruebas): como antes, cada tramo suena apenas llega
        const char *ms = std::getenv("SS_SOUND_REFILL");
        return ms ? SoundQueue(std::atof(ms)) : SoundQueue();
    }
};

Audio::Audio() : impl_(std::make_unique<Impl>()) {
    const SDL_AudioSpec spec{SDL_AUDIO_S16, 2, 48000};
    if (SDL_InitSubSystem(SDL_INIT_AUDIO)) impl_->stream = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec, nullptr, nullptr);
    if (!impl_->stream || !SDL_ResumeAudioStreamDevice(impl_->stream)) impl_->why = SDL_GetError();
}
Audio::~Audio() { SDL_DestroyAudioStream(impl_->stream); }
bool Audio::ok() const { return impl_->stream && impl_->why.empty(); }
const std::string &Audio::why() const { return impl_->why; }
void Audio::push(const std::int16_t *samples, std::size_t frames) {
    if (!ok()) return;
    constexpr double kPerMs = 48.0;
    const double waiting = SDL_GetAudioStreamQueued(impl_->stream) / 4 / kPerMs;
    const std::uint64_t before = impl_->queue.dry();
    const SoundQueue::Do what = impl_->queue.take(waiting, static_cast<double>(frames) / kPerMs);
    impl_->dry.store(impl_->queue.dry(), std::memory_order_relaxed), impl_->held_ms.store(impl_->queue.held_ms(), std::memory_order_relaxed);
    if (impl_->queue.dry() != before) impl_->cut = true;
    if (what == SoundQueue::Do::Hold) impl_->held.insert(impl_->held.end(), samples, samples + frames * 2);
    if (what != SoundQueue::Do::Play) return;
    const auto any = [](const std::int16_t *at, std::size_t n) { return std::any_of(at, at + n, [](std::int16_t v) { return v > 32 || v < -32; }); };
    if (std::exchange(impl_->cut, false) && (impl_->loud || any(samples, frames * 2) || any(impl_->held.data(), impl_->held.size()))) impl_->heard.fetch_add(1, std::memory_order_relaxed);
    impl_->loud = any(samples, frames * 2);
    const double now = seconds(), long_s = (static_cast<double>(frames) + static_cast<double>(impl_->held.size() / 2)) / kPerMs / 1000;
    if (impl_->ends > 0 && now > impl_->ends) impl_->silent_ms.store(impl_->silent_ms.load(std::memory_order_relaxed) + (now - impl_->ends) * 1000, std::memory_order_relaxed);
    impl_->ends = std::max(now, impl_->ends) + long_s;
    if (!impl_->held.empty()) {
        constexpr std::size_t kRise = 96;  // dos milisegundos para subir, sin chasquido
        for (std::size_t i = 0; i < kRise * 2 && i < impl_->held.size(); ++i) impl_->held[i] = static_cast<std::int16_t>(impl_->held[i] * static_cast<int>(i / 2) / static_cast<int>(kRise));
        SDL_PutAudioStreamData(impl_->stream, impl_->held.data(), static_cast<int>(impl_->held.size() * sizeof(std::int16_t)));
        impl_->held.clear();
    }
    SDL_PutAudioStreamData(impl_->stream, samples, static_cast<int>(frames * 4));
}
std::uint64_t Audio::dry() const { return impl_->dry.load(std::memory_order_relaxed); }
std::uint64_t Audio::heard() const { return impl_->heard.load(std::memory_order_relaxed); }
double Audio::silent_ms() const { return impl_->silent_ms.load(std::memory_order_relaxed); }
double Audio::queued_ms() const { return ok() ? SDL_GetAudioStreamQueued(impl_->stream) / 4 / 48.0 + impl_->held_ms.load(std::memory_order_relaxed) : 0.0; }

double seconds() { return static_cast<double>(SDL_GetTicksNS()) * 1e-9; }
void sleep_until(double when) {
    const double left = when - seconds();
    if (left > 0) SDL_DelayPrecise(static_cast<Uint64>(left * 1e9));
}

}
