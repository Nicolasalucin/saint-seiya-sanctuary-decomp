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

// La imagen ya hecha por el dibujo por software: una textura RGBA que se estira a la ventana con un rectangulo armado en el sombreador
// (sin buffers). Solo OpenGL 3.3 core: ni sombreadores de computo ni nada de 4.x.
constexpr char kPictureVertexCode[] = R"(#version 330 core
uniform vec2 scale;
out vec2 spot;
void main() {
    vec2 corner = vec2(float(gl_VertexID & 1), float((gl_VertexID >> 1) & 1));
    spot = vec2(corner.x, 1.0 - corner.y);
    gl_Position = vec4((corner * 2.0 - 1.0) * scale, 0.0, 1.0);
}
)";
constexpr char kPicturePixelCode[] = R"(#version 330 core
uniform sampler2D picture;
in vec2 spot;
out vec4 color;
void main() { color = vec4(texture(picture, spot).rgb, 1.0); }
)";

#define GL_PICTURE_FUNCTIONS(X)                                          \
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
    X(PFNGLUNIFORM1IPROC, Uniform1i)                                     \
    X(PFNGLUNIFORM2FPROC, Uniform2f)                                     \
    X(PFNGLGENVERTEXARRAYSPROC, GenVertexArrays)                         \
    X(PFNGLDELETEVERTEXARRAYSPROC, DeleteVertexArrays)                   \
    X(PFNGLBINDVERTEXARRAYPROC, BindVertexArray)                         \
    X(PFNGLACTIVETEXTUREPROC, ActiveTexture)                             \
    X(GenTexturesProc, GenTextures)                                      \
    X(GenTexturesProc, DeleteTextures)                                   \
    X(BindTextureProc, BindTexture)                                      \
    X(TexParameterProc, TexParameteri)                                   \
    X(TexImageProc, TexImage2D)                                          \
    X(TexSubImageProc, TexSubImage2D)                                    \
    X(PixelStoreProc, PixelStorei)                                       \
    X(ViewportProc, Viewport)                                            \
    X(ColorProc, ClearColor)                                             \
    X(ClearProc, Clear)                                                  \
    X(DrawProc, DrawArrays)                                              \
    X(StringProc, GetString)

using GenTexturesProc = void(APIENTRY *)(GLsizei, GLuint *);
using BindTextureProc = void(APIENTRY *)(GLenum, GLuint);
using TexParameterProc = void(APIENTRY *)(GLenum, GLenum, GLint);
using TexImageProc = void(APIENTRY *)(GLenum, GLint, GLint, GLsizei, GLsizei, GLint, GLenum, GLenum, const void *);
using TexSubImageProc = void(APIENTRY *)(GLenum, GLint, GLint, GLint, GLsizei, GLsizei, GLenum, GLenum, const void *);
using PixelStoreProc = void(APIENTRY *)(GLenum, GLint);

class OpenGlPicture final : public PictureScreen {
public:
    explicit OpenGlPicture(Window &window) : window_(window) {
        context_ = SDL_GL_CreateContext(window.sdl());
        if (!context_) throw std::runtime_error(std::string("no hay OpenGL 3.3: ") + SDL_GetError());
        bool ok = true;
#define X(type, function) ok = (function = reinterpret_cast<type>(SDL_GL_GetProcAddress("gl" #function))) != nullptr && ok;
        GL_PICTURE_FUNCTIONS(X)
#undef X
        if (!ok) fail("al controlador le faltan funciones de OpenGL 3.3");
        program_ = CreateProgram();
        for (const auto &[kind, code] : {std::pair<GLenum, const char *>{GL_VERTEX_SHADER, kPictureVertexCode}, {GL_FRAGMENT_SHADER, kPicturePixelCode}}) {
            const GLuint shader = CreateShader(kind);
            ShaderSource(shader, 1, &code, nullptr);
            CompileShader(shader);
            AttachShader(program_, shader);
            DeleteShader(shader);
        }
        LinkProgram(program_);
        GLint linked = 0;
        GetProgramiv(program_, GL_LINK_STATUS, &linked);
        if (!linked) fail("el controlador de OpenGL rechazo los sombreadores");
        UseProgram(program_);
        scale_ = GetUniformLocation(program_, "scale");
        Uniform1i(GetUniformLocation(program_, "picture"), 0);
        GenVertexArrays(1, &array_);  // core pide uno atado aunque no tenga atributos
        BindVertexArray(array_);
        ActiveTexture(GL_TEXTURE0);
        GenTextures(1, &texture_);
        BindTexture(GL_TEXTURE_2D, texture_);
        TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        PixelStorei(GL_UNPACK_ALIGNMENT, 4);
        smooth(true);
    }
    ~OpenGlPicture() override {
        DeleteTextures(1, &texture_);
        DeleteVertexArrays(1, &array_);
        DeleteProgram(program_);
        SDL_GL_DestroyContext(context_);
    }
    std::string name() const override {
        return std::string("OpenGL ") + reinterpret_cast<const char *>(GetString(GL_VERSION)) + " (" + reinterpret_cast<const char *>(GetString(GL_RENDERER)) + ")";
    }
    bool vsync(bool on) override { return SDL_GL_SetSwapInterval(on ? 1 : 0); }
    void smooth(bool on) override {
        const GLint filter = on ? GL_LINEAR : GL_NEAREST;
        TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, filter);
        TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, filter);
    }
    bool show(const std::uint32_t *rgba, std::uint32_t width, std::uint32_t height, float aspect) override {
        std::uint32_t w = 0, h = 0;
        window_.size(w, h);
        if (!w || !h || (SDL_GetWindowFlags(window_.sdl()) & SDL_WINDOW_MINIMIZED)) return false;
        if (rgba && width && height) {
            // RGBA de 8 bits por canal: el rojo en el byte bajo, igual que lo deja el dibujo por software
            if (width != width_ || height != height_) {
                TexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, static_cast<GLsizei>(width), static_cast<GLsizei>(height), 0, GL_RGBA, GL_UNSIGNED_BYTE, rgba);
                width_ = width, height_ = height;
            } else
                TexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, static_cast<GLsizei>(width), static_cast<GLsizei>(height), GL_RGBA, GL_UNSIGNED_BYTE, rgba);
        }
        Viewport(0, 0, static_cast<GLsizei>(w), static_cast<GLsizei>(h));
        ClearColor(0, 0, 0, 1);
        Clear(GL_COLOR_BUFFER_BIT);
        if (width_ && height_) {
            // bandas negras para respetar el aspecto pedido (o el de la imagen si no se pide ninguno)
            const float want = aspect > 0 ? aspect : static_cast<float>(width_) / static_cast<float>(height_);
            const float have = static_cast<float>(w) / static_cast<float>(h);
            Uniform2f(scale_, have > want ? want / have : 1.0f, have > want ? 1.0f : have / want);
            DrawArrays(GL_TRIANGLE_STRIP, 0, 4);
        }
        SDL_GL_SwapWindow(window_.sdl());
        return true;
    }

private:
    [[noreturn]] void fail(const char *why) {
        SDL_GL_DestroyContext(context_);
        throw std::runtime_error(why);
    }
#define X(type, function) type function = nullptr;
    GL_PICTURE_FUNCTIONS(X)
#undef X
    Window &window_;
    SDL_GLContext context_ = nullptr;
    GLuint program_ = 0, array_ = 0, texture_ = 0;
    GLint scale_ = -1;
    std::uint32_t width_ = 0, height_ = 0;
};

}

std::unique_ptr<GpuDevice> open_opengl(Window &window) { return std::make_unique<OpenGl>(window); }
std::unique_ptr<PictureScreen> open_opengl_picture(Window &window) { return std::make_unique<OpenGlPicture>(window); }

}
