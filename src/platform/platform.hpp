// Ventana, entrada y sonido sobre SDL3. Único módulo, junto con gpu.hpp, que conoce SDL: hacia afuera solo hay tipos propios.
#pragma once

#include <algorithm>
#include <numeric>
#include <array>
#include <cstdint>
#include <filesystem>
#include <map>
#include <memory>
#include <optional>
#include <string>

struct SDL_Window;

namespace platform {

#ifdef __ANDROID__
inline constexpr bool kPhone = true;
#else
inline constexpr bool kPhone = false;
#endif
std::uint64_t ram_mb();  // la memoria del equipo entero; 0 si no se sabe

enum class Backend { automatic, opengl, vulkan, dx12, gdi, gl1, gl2 };
std::optional<Backend> parse_backend(const std::string &text);  // "auto", "opengl" (o "gl"), "vulkan", "dx12" (o "d3d12"), "gl2", "gl1", "gdi"
const char *backend_name(Backend backend);                       // el nombre que va en el ini: auto, opengl, vulkan, dx12, gdi o gl1

// Estado de un mando, ya en el orden de bits de la consola (0 select, 1 L3, 2 R3, 3 start, 4 arriba, 5 derecha, 6 abajo, 7 izquierda, 8 L2,
// 9 R2, 10 L1, 11 R1, 12 triángulo, 13 círculo, 14 equis, 15 cuadrado). Ejes: derecho x, y; izquierdo x, y; centro 0x80.
struct Pad {
    bool connected = false;
    std::uint16_t buttons = 0;
    std::array<std::uint8_t, 4> axes{0x80, 0x80, 0x80, 0x80};
    std::uint8_t l2 = 0, r2 = 0;  // presión de los gatillos
};
// Un eje de -32768 a 32767 como lo da la consola, con una zona muerta chica alrededor del centro.
std::uint8_t axis_byte(int value);

struct NativeWindow {
    enum Kind { none, x11, wayland, win32, metal, android } kind = none;
    void *display = nullptr;   // Display*, wl_display* o HINSTANCE
    std::uint64_t window = 0;  // ventana de X11
    void *surface = nullptr;   // wl_surface*, HWND, CAMetalLayer* o ANativeWindow*
};

// Los botones que se pueden pasar a otra tecla del teclado (el jugador 1), por su nombre en saintseiya.ini (tecla_<nombre>).
inline constexpr const char *kKeyButtons[] = {"arriba", "abajo", "izquierda", "derecha", "cruz", "circulo", "cuadrado", "triangulo",
                                              "l1", "r1", "l2", "r2", "l3", "r3", "start", "select"};
int key_button(const std::string &name);      // su lugar en kKeyButtons, o -1
bool known_key(const std::string &key_name);  // SDL conoce la tecla por ese nombre ("K", "Return", "Left Shift")

struct WindowSize {
    int width = 0, height = 0;
    bool operator==(const WindowSize &) const = default;
};
// La ventana mas grande con la misma proporcion exacta que entra en `room`, sin pasar de lo pedido.
constexpr WindowSize fit_window(WindowSize wanted, WindowSize room) {
    if (wanted.width <= 0 || wanted.height <= 0 || room.width <= 0 || room.height <= 0 || (wanted.width <= room.width && wanted.height <= room.height)) return wanted;
    const int unit = std::gcd(wanted.width, wanted.height), across = wanted.width / unit, down = wanted.height / unit;
    const int times = std::min(room.width / across, room.height / down);
    return times > 0 ? WindowSize{across * times, down * times} : wanted;
}

struct WindowOptions {
    std::string title = "Saint Seiya: The Sanctuary";
    int width = 960, height = 720;
    bool fullscreen = false;  // sin bordes, a la resolución del escritorio
    bool opengl = false;  // la ventana tiene que poder tener un contexto de OpenGL
    bool keyboard_p2 = false;  // el mando 2 siempre enchufado; con un mando conectado, el teclado maneja al jugador 2
    std::map<std::string, std::string> keys;  // botón de kKeyButtons -> nombre de la tecla en SDL; el resto queda como viene
};

class Window {
public:
    explicit Window(const WindowOptions &options);  // std::runtime_error si no se puede
    ~Window();
    Window(const Window &) = delete;

    // Atiende lo pendiente. false: hay que cerrar. F11 o Alt+Intro cambian a pantalla completa.
    bool poll();
    const Pad &pad(int port) const;                                // el teclado maneja el primero
    bool keyboard() const;                                         // lo último que se usó para jugar es el teclado (sin ningún mando, siempre)
    void rumble(int port, double strong, double weak);             // 0 a 1
    bool key_pressed(const char *name) const;                      // se apretó en el último poll() (nombre de SDL: "I", "Space")
    // Escribir texto: el teclado deja de ser mando salvo las flechas, Intro (equis) y Escape (círculo); typed() da lo escrito o pegado
    // (Ctrl+V) desde el último poll(), con '\b' por cada Retroceso.
    void typing(bool on);
    bool typing() const;
    std::string typed();
    void size(std::uint32_t &width, std::uint32_t &height) const;  // en píxeles
    bool resized();                                                // cambió el tamaño desde la última pregunta
    bool fullscreen() const;
    double refresh_rate() const;                                   // 0 si no se sabe
    NativeWindow native();
    void title(const std::string &text);
    SDL_Window *sdl() const;

private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
};

// Cuadro del sistema para elegir la ISO. Vacío si se cancela o no hay cuadro disponible. En Android es el selector de archivos y la respuesta,
// "fd:<n>": el archivo ya abierto, porque la app no puede abrirlo por su ruta (la entiende assets::IsoImage).
std::optional<std::filesystem::path> ask_for_iso(Window &window, const std::filesystem::path &folder);
void message(Window *window, bool error, const std::string &title, const std::string &text);
void quit();  // suelta los mandos y lo demas de SDL; una ventana nueva lo vuelve a pedir

// Sonido de 48 kHz, 16 bits, estéreo.
class Audio {
public:
    Audio();  // si no hay dispositivo queda callado y ok() da false
    ~Audio();
    bool ok() const;
    const std::string &why() const;  // por qué no hay sonido
    void push(const std::int16_t *samples, std::size_t frames);
    double queued_ms() const;
    std::uint64_t dry() const;  // veces que la cola se vació: un silencio cada una (sound_queue.hpp)
    std::uint64_t heard() const;  // de esas, las que cortaron algo que sonaba: en una carga, casi siempre no hay nada sonando
    double silent_ms() const;     // cuanto duraron entre todas

private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
};

void copy_text(const std::string &text);  // al portapapeles
std::string copied_text();                 // lo que hay en el portapapeles

double seconds();               // reloj monótono
void sleep_until(double when);  // en la escala de seconds()

}
