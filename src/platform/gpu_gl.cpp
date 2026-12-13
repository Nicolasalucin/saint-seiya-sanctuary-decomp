#include "gpu.hpp"

#include <SDL3/SDL.h>
#include <SDL3/SDL_opengl.h>

#include <stdexcept>
#include <utility>

namespace platform {

namespace {

// La profundidad de la interfaz va de 0 a 1 y la de OpenGL de -1 a 1: se corrige acá. La matriz llega por filas y GLSL la lee por columnas,
// o sea traspuesta: justo lo que hace falta para multiplicar un vector fila.
constexpr char kVertexCode[] = R"(#version 330 core
layout(location = 0) in vec3 position;
layout(location = 1) in vec4 color;
uniform mat4 transform;
out vec4 shade;
void main() {
    gl_Position = transform * vec4(position, 1.0);
    gl_Position.z = gl_Position.z * 2.0 - gl_Position.w;
    shade = color;
}
)";
constexpr char kPixelCode[] = R"(#version 330 core
in vec4 shade;
out vec4 color;
void main() { color = shade; }
)";

#define GL_FUNCTIONS(X)                                                  \
    X(PFNGLCREATESHADERPROC, CreateShader)                               \
    X(PFNGLSHADERSOURCEPROC, ShaderSource)                               \
    X(PFNGLCOMPILESHADERPROC, CompileShader)                             \
    X(PFNGLDELETESHADERPROC, DeleteShader)                               \
    X(PFNGLCREATEPROGRAMPROC, CreateProgram)                             \
    X(PFNGLATTACHSHADERPROC, AttachShader)                               \
    X(PFNGLLINKPROGRAMPROC, LinkProgram)                                 \
    X(PFNGLGETPROGRAMIVPROC, GetProgramiv)                               \
    X(PFNGLDELETEPROGRAMPROC, DeleteProgram)                             \
    X(PFNGLUSEPROGRAMPROC, UseProgram)                                   \
    X(PFNGLGETUNIFORMLOCATIONPROC, GetUniformLocation)                   \
    X(PFNGLUNIFORMMATRIX4FVPROC, UniformMatrix4fv)                       \
    X(PFNGLGENBUFFERSPROC, GenBuffers)                                   \
    X(PFNGLDELETEBUFFERSPROC, DeleteBuffers)                             \
    X(PFNGLBINDBUFFERPROC, BindBuffer)                                   \
    X(PFNGLBUFFERDATAPROC, BufferData)                                   \
    X(PFNGLGENVERTEXARRAYSPROC, GenVertexArrays)                         \
    X(PFNGLDELETEVERTEXARRAYSPROC, DeleteVertexArrays)                   \
    X(PFNGLBINDVERTEXARRAYPROC, BindVertexArray)                         \
    X(PFNGLENABLEVERTEXATTRIBARRAYPROC, EnableVertexAttribArray)         \
    X(PFNGLVERTEXATTRIBPOINTERPROC, VertexAttribPointer)                 \
    X(EnableProc, Enable)                                                \
    X(EnableProc, DepthFunc)                                             \
    X(BlendProc, BlendFunc)                                              \
    X(ViewportProc, Viewport)                                            \
    X(ColorProc, ClearColor)                                             \
    X(ClearProc, Clear)                                                  \
    X(DrawProc, DrawArrays)                                              \
    X(StringProc, GetString)

using EnableProc = void(APIENTRY *)(GLenum);
using BlendProc = void(APIENTRY *)(GLenum, GLenum);
using ViewportProc = void(APIENTRY *)(GLint, GLint, GLsizei, GLsizei);
using ColorProc = void(APIENTRY *)(GLfloat, GLfloat, GLfloat, GLfloat);
using ClearProc = void(APIENTRY *)(GLbitfield);
using DrawProc = void(APIENTRY *)(GLenum, GLint, GLsizei);
using StringProc = const GLubyte *(APIENTRY *)(GLenum);

class OpenGl final : public GpuDevice {
public:
    explicit OpenGl(Window &window) : window_(window) {
        context_ = SDL_GL_CreateContext(window.sdl());
        if (!context_) throw std::runtime_error(std::string("no hay OpenGL 3.3: ") + SDL_GetError());
        bool ok = true;
#define X(type, function) ok = (function = reinterpret_cast<type>(SDL_GL_GetProcAddress("gl" #function))) != nullptr && ok;
        GL_FUNCTIONS(X)
#undef X
        if (!ok) fail("al controlador le faltan funciones de OpenGL 3.3");
        program_ = CreateProgram();
        for (const auto &[kind, code] : {std::pair<GLenum, const char *>{GL_VERTEX_SHADER, kVertexCode}, {GL_FRAGMENT_SHADER, kPixelCode}}) {
            const GLuint shader = CreateShader(kind);
            ShaderSource(shader, 1, &code, nullptr);
            CompileShader(shader);
            AttachShader(program_, shader);
            DeleteShader(shader);  // sigue vivo mientras el programa lo use
        }
        LinkProgram(program_);
        GLint linked = 0;
        GetProgramiv(program_, GL_LINK_STATUS, &linked);
        if (!linked) fail("el controlador de OpenGL rechazó los sombreadores");
        transform_ = GetUniformLocation(program_, "transform");
        GenVertexArrays(1, &array_);
        BindVertexArray(array_);
        GenBuffers(1, &buffer_);
        BindBuffer(GL_ARRAY_BUFFER, buffer_);
        EnableVertexAttribArray(0);
        EnableVertexAttribArray(1);
        VertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), nullptr);
        VertexAttribPointer(1, 4, GL_UNSIGNED_BYTE, GL_TRUE, sizeof(Vertex), reinterpret_cast<const void *>(12));
        UseProgram(program_);
        Enable(GL_DEPTH_TEST);
        DepthFunc(GL_LEQUAL);
        Enable(GL_BLEND);
        BlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    }
    ~OpenGl() override {
        DeleteBuffers(1, &buffer_);
        DeleteVertexArrays(1, &array_);
        DeleteProgram(program_);
        SDL_GL_DestroyContext(context_);
    }
    std::string name() const override {
        return std::string("OpenGL ") + reinterpret_cast<const char *>(GetString(GL_VERSION)) + " (" + reinterpret_cast<const char *>(GetString(GL_RENDERER)) + ")";
    }
    bool vsync(bool on) override { return SDL_GL_SetSwapInterval(on ? 1 : 0); }
    bool begin(float r, float g, float b) override {
        std::uint32_t w = 0, h = 0;
        window_.size(w, h);
        if (!w || !h || (SDL_GetWindowFlags(window_.sdl()) & SDL_WINDOW_MINIMIZED)) {
            SDL_Delay(10);
            return false;
        }
        Viewport(0, 0, static_cast<GLsizei>(w), static_cast<GLsizei>(h));
        ClearColor(r, g, b, 1);
        Clear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        return true;
    }
    void draw(Shape shape, std::span<const Vertex> v, const Matrix &transform) override {
        if (v.empty()) return;
        BufferData(GL_ARRAY_BUFFER, static_cast<GLsizeiptr>(v.size_bytes()), v.data(), GL_STREAM_DRAW);
        UniformMatrix4fv(transform_, 1, GL_FALSE, transform[0].data());
        DrawArrays(shape == Shape::lines ? GL_LINES : GL_TRIANGLES, 0, static_cast<GLsizei>(v.size()));
    }
    void end() override { SDL_GL_SwapWindow(window_.sdl()); }

private:
    [[noreturn]] void fail(const char *why) {
        SDL_GL_DestroyContext(context_);
        throw std::runtime_error(why);
    }
#define X(type, function) type function = nullptr;
    GL_FUNCTIONS(X)
#undef X
    Window &window_;
    SDL_GLContext context_ = nullptr;
    GLuint program_ = 0, array_ = 0, buffer_ = 0;
    GLint transform_ = -1;
};

}

std::unique_ptr<GpuDevice> open_opengl(Window &window) { return std::make_unique<OpenGl>(window); }

}
