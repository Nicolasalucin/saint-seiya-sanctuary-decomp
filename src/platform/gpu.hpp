// La GPU de la plataforma: lo mínimo para dibujar mallas con una matriz. Dos implementaciones detrás de la misma interfaz:
// SDL_GPU (Vulkan, Direct3D 12 o Metal, lo elige SDL) y OpenGL 3.3 para equipos que no tengan ninguna de las tres.
#pragma once

#include "platform.hpp"

#include <span>

namespace platform {

struct Vertex {
    float x, y, z;
    std::uint8_t r, g, b, a;
};
using Matrix = std::array<std::array<float, 4>, 4>;  // vectores fila; profundidad de recorte 0 a 1
enum class Shape { lines, triangles };

class GpuDevice {
public:
    virtual ~GpuDevice() = default;
    virtual std::string name() const = 0;  // "SDL_GPU vulkan", "OpenGL 4.6 (...)"
    virtual bool vsync(bool on) = 0;       // false si el sistema no deja cambiarlo
    // begin() da false si ahora no se puede dibujar (ventana minimizada); entonces no se llama a draw() ni a end().
    virtual bool begin(float r, float g, float b) = 0;
    virtual void draw(Shape shape, std::span<const Vertex> vertices, const Matrix &transform) = 0;
    virtual void end() = 0;
};

// Abre ventana y GPU juntas. Con `automatic`, si SDL_GPU no puede, se vuelve a abrir con OpenGL y `note` dice por qué.
// std::runtime_error si no hay ninguna forma.
struct Screen {
    std::unique_ptr<Window> window;
    std::unique_ptr<GpuDevice> gpu;  // se destruye antes que la ventana
    std::string note;
};
Screen open_screen(WindowOptions options, Backend backend);

// Implementaciones (gpu_sdl.cpp, gpu_gl.cpp).
std::unique_ptr<GpuDevice> open_sdl_gpu(Window &window);
std::unique_ptr<GpuDevice> open_opengl(Window &window);

}
