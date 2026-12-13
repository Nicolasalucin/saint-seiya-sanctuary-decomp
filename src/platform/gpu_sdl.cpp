#include "gpu.hpp"

#include "shaders/color_shaders.hpp"

#include <SDL3/SDL.h>

#include <cstring>
#include <stdexcept>
#include <vector>

namespace platform {

namespace {

// Metal: lo mismo que shaders/color.hlsl. Sin probar: no hay una Mac en el proyecto.
constexpr char kMetal[] = R"(#include <metal_stdlib>
using namespace metal;
struct V { float3 position [[attribute(0)]]; float4 color [[attribute(1)]]; };
struct P { float4 position [[position]]; float4 color; };
vertex P vertex_main(V v [[stage_in]], constant float4x4 &m [[buffer(0)]]) { return { m * float4(v.position, 1.0), v.color }; }
fragment float4 pixel_main(P p [[stage_in]]) { return p.color; }
)";

struct Draw {
    Shape shape;
    Uint32 first, count;
    Matrix transform;
};

class SdlGpu final : public GpuDevice {
public:
    explicit SdlGpu(Window &window) : window_(window.sdl()) {
        device_ = SDL_CreateGPUDevice(SDL_GPU_SHADERFORMAT_SPIRV | SDL_GPU_SHADERFORMAT_DXIL | SDL_GPU_SHADERFORMAT_MSL, false, nullptr);
        if (!device_) fail("no hay Vulkan, Direct3D 12 ni Metal");
        if (!SDL_ClaimWindowForGPUDevice(device_, window_)) fail("la ventana no acepta la GPU");
        claimed_ = true;
        const SDL_GPUShaderFormat formats = SDL_GetGPUShaderFormats(device_);
        const auto shader = [&](SDL_GPUShaderFormat f, const void *code, std::size_t size, bool is_vertex) {
            SDL_GPUShaderCreateInfo info{};
            info.code = static_cast<const Uint8 *>(code);
            info.code_size = size;
            info.entrypoint = is_vertex ? "vertex_main" : "pixel_main";
            info.format = f;
            info.stage = is_vertex ? SDL_GPU_SHADERSTAGE_VERTEX : SDL_GPU_SHADERSTAGE_FRAGMENT;
            info.num_uniform_buffers = is_vertex ? 1 : 0;
            return SDL_CreateGPUShader(device_, &info);
        };
        SDL_GPUShader *vertex = nullptr, *pixel = nullptr;
        if (formats & SDL_GPU_SHADERFORMAT_SPIRV) {
            vertex = shader(SDL_GPU_SHADERFORMAT_SPIRV, shaders::kVertexSpirv, sizeof shaders::kVertexSpirv, true);
            pixel = shader(SDL_GPU_SHADERFORMAT_SPIRV, shaders::kPixelSpirv, sizeof shaders::kPixelSpirv, false);
        } else if (formats & SDL_GPU_SHADERFORMAT_DXIL) {
            vertex = shader(SDL_GPU_SHADERFORMAT_DXIL, shaders::kVertexDxil, sizeof shaders::kVertexDxil, true);
            pixel = shader(SDL_GPU_SHADERFORMAT_DXIL, shaders::kPixelDxil, sizeof shaders::kPixelDxil, false);
        } else {
            vertex = shader(SDL_GPU_SHADERFORMAT_MSL, kMetal, sizeof kMetal, true);
            pixel = shader(SDL_GPU_SHADERFORMAT_MSL, kMetal, sizeof kMetal, false);
        }
        bool ok = vertex && pixel;
        for (const Shape shape : {Shape::lines, Shape::triangles})
            if (ok) ok = (pipelines_[static_cast<int>(shape)] = pipeline(vertex, pixel, shape)) != nullptr;
        const std::string why = SDL_GetError();
        if (vertex) SDL_ReleaseGPUShader(device_, vertex);
        if (pixel) SDL_ReleaseGPUShader(device_, pixel);
        if (!ok) {
            SDL_SetError("%s", why.c_str());
            fail("no se pudieron preparar los sombreadores");
        }
    }
    ~SdlGpu() override { release(); }

    std::string name() const override { return std::string("SDL_GPU ") + SDL_GetGPUDeviceDriver(device_); }

    bool vsync(bool on) override {
        const SDL_GPUPresentMode mode = on ? SDL_GPU_PRESENTMODE_VSYNC : SDL_GPU_PRESENTMODE_IMMEDIATE;
        return SDL_WindowSupportsGPUPresentMode(device_, window_, mode) &&
               SDL_SetGPUSwapchainParameters(device_, window_, SDL_GPU_SWAPCHAINCOMPOSITION_SDR, mode);
    }

    bool begin(float r, float g, float b) override {
        clear_ = {r, g, b, 1};
        commands_ = SDL_AcquireGPUCommandBuffer(device_);
        if (!commands_) return false;
        Uint32 w = 0, h = 0;
        // Sin imagen (ventana minimizada) no es un error: se manda la orden vacía y se espera un poco, para no girar en vacío.
        if (!SDL_WaitAndAcquireGPUSwapchainTexture(commands_, window_, &target_, &w, &h) || !target_) {
            SDL_SubmitGPUCommandBuffer(commands_);
            SDL_Delay(10);
            return false;
        }
        if (w != width_ || h != height_ || !depth_) {
            if (depth_) SDL_ReleaseGPUTexture(device_, depth_);
            SDL_GPUTextureCreateInfo info{};
            info.type = SDL_GPU_TEXTURETYPE_2D;
            info.format = kDepthFormat;
            info.usage = SDL_GPU_TEXTUREUSAGE_DEPTH_STENCIL_TARGET;
            info.width = w;
            info.height = h;
            info.layer_count_or_depth = 1;
            info.num_levels = 1;
            depth_ = SDL_CreateGPUTexture(device_, &info);
            width_ = w, height_ = h;
        }
        vertices_.clear();
        draws_.clear();
        return true;
    }

    void draw(Shape shape, std::span<const Vertex> v, const Matrix &transform) override {
        if (v.empty()) return;
        draws_.push_back({shape, static_cast<Uint32>(vertices_.size()), static_cast<Uint32>(v.size()), transform});
        vertices_.insert(vertices_.end(), v.begin(), v.end());
    }

    void end() override {
        if (!vertices_.empty() && !upload()) draws_.clear();
        SDL_GPUColorTargetInfo color{};
        color.texture = target_;
        color.clear_color = clear_;
        color.load_op = SDL_GPU_LOADOP_CLEAR;
        color.store_op = SDL_GPU_STOREOP_STORE;
        SDL_GPUDepthStencilTargetInfo depth{};
        depth.texture = depth_;
        depth.clear_depth = 1;
        depth.load_op = SDL_GPU_LOADOP_CLEAR;
        depth.store_op = SDL_GPU_STOREOP_DONT_CARE;
        depth.cycle = true;
        if (SDL_GPURenderPass *pass = SDL_BeginGPURenderPass(commands_, &color, 1, &depth)) {
            if (!draws_.empty()) {
                const SDL_GPUBufferBinding binding{buffer_, 0};
                SDL_BindGPUVertexBuffers(pass, 0, &binding, 1);
            }
            for (const Draw &d : draws_) {
                SDL_BindGPUGraphicsPipeline(pass, pipelines_[static_cast<int>(d.shape)]);
                SDL_PushGPUVertexUniformData(commands_, 0, &d.transform, sizeof d.transform);
                SDL_DrawGPUPrimitives(pass, d.count, 1, d.first, 0);
            }
            SDL_EndGPURenderPass(pass);
        }
        SDL_SubmitGPUCommandBuffer(commands_);
    }

private:
    static constexpr SDL_GPUTextureFormat kDepthFormat = SDL_GPU_TEXTUREFORMAT_D32_FLOAT;

    SDL_GPUGraphicsPipeline *pipeline(SDL_GPUShader *vertex, SDL_GPUShader *pixel, Shape shape) {
        const SDL_GPUVertexBufferDescription buffer{0, sizeof(Vertex), SDL_GPU_VERTEXINPUTRATE_VERTEX, 0};
        const SDL_GPUVertexAttribute attributes[] = {{0, 0, SDL_GPU_VERTEXELEMENTFORMAT_FLOAT3, 0}, {1, 0, SDL_GPU_VERTEXELEMENTFORMAT_UBYTE4_NORM, 12}};
        SDL_GPUColorTargetDescription color{};
        color.format = SDL_GetGPUSwapchainTextureFormat(device_, window_);
        color.blend_state.enable_blend = true;
        color.blend_state.src_color_blendfactor = color.blend_state.src_alpha_blendfactor = SDL_GPU_BLENDFACTOR_SRC_ALPHA;
        color.blend_state.dst_color_blendfactor = color.blend_state.dst_alpha_blendfactor = SDL_GPU_BLENDFACTOR_ONE_MINUS_SRC_ALPHA;
        color.blend_state.color_blend_op = color.blend_state.alpha_blend_op = SDL_GPU_BLENDOP_ADD;
        SDL_GPUGraphicsPipelineCreateInfo info{};
        info.vertex_shader = vertex;
        info.fragment_shader = pixel;
        info.vertex_input_state.vertex_buffer_descriptions = &buffer;
        info.vertex_input_state.num_vertex_buffers = 1;
        info.vertex_input_state.vertex_attributes = attributes;
        info.vertex_input_state.num_vertex_attributes = 2;
        info.primitive_type = shape == Shape::lines ? SDL_GPU_PRIMITIVETYPE_LINELIST : SDL_GPU_PRIMITIVETYPE_TRIANGLELIST;
        info.rasterizer_state.enable_depth_clip = true;
        info.depth_stencil_state.compare_op = SDL_GPU_COMPAREOP_LESS_OR_EQUAL;
        info.depth_stencil_state.enable_depth_test = info.depth_stencil_state.enable_depth_write = true;
        info.target_info.color_target_descriptions = &color;
        info.target_info.num_color_targets = 1;
        info.target_info.depth_stencil_format = kDepthFormat;
        info.target_info.has_depth_stencil_target = true;
        return SDL_CreateGPUGraphicsPipeline(device_, &info);
    }

    bool upload() {
        const Uint32 bytes = static_cast<Uint32>(vertices_.size() * sizeof(Vertex));
        if (bytes > room_ || !buffer_ || !transfer_) {
            if (buffer_) SDL_ReleaseGPUBuffer(device_, buffer_);
            if (transfer_) SDL_ReleaseGPUTransferBuffer(device_, transfer_);
            room_ = bytes * 2;
            SDL_GPUBufferCreateInfo buffer{};
            buffer.usage = SDL_GPU_BUFFERUSAGE_VERTEX;
            buffer.size = room_;
            SDL_GPUTransferBufferCreateInfo transfer{};
            transfer.usage = SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD;
            transfer.size = room_;
            buffer_ = SDL_CreateGPUBuffer(device_, &buffer);
            transfer_ = SDL_CreateGPUTransferBuffer(device_, &transfer);
            if (!buffer_ || !transfer_) return false;
        }
        void *to = SDL_MapGPUTransferBuffer(device_, transfer_, true);
        if (!to) return false;
        std::memcpy(to, vertices_.data(), bytes);
        SDL_UnmapGPUTransferBuffer(device_, transfer_);
        SDL_GPUCopyPass *copy = SDL_BeginGPUCopyPass(commands_);
        const SDL_GPUTransferBufferLocation from{transfer_, 0};
        const SDL_GPUBufferRegion region{buffer_, 0, bytes};
        SDL_UploadToGPUBuffer(copy, &from, &region, true);
        SDL_EndGPUCopyPass(copy);
        return true;
    }

    void release() {
        if (!device_) return;
        SDL_WaitForGPUIdle(device_);
        for (SDL_GPUGraphicsPipeline *p : pipelines_)
            if (p) SDL_ReleaseGPUGraphicsPipeline(device_, p);
        if (depth_) SDL_ReleaseGPUTexture(device_, depth_);
        if (buffer_) SDL_ReleaseGPUBuffer(device_, buffer_);
        if (transfer_) SDL_ReleaseGPUTransferBuffer(device_, transfer_);
        if (claimed_) SDL_ReleaseWindowFromGPUDevice(device_, window_);
        SDL_DestroyGPUDevice(device_);
        device_ = nullptr;
    }
    [[noreturn]] void fail(const std::string &what) {
        const std::string why = what + ": " + SDL_GetError();
        release();
        throw std::runtime_error(why);
    }

    SDL_Window *window_;
    SDL_GPUDevice *device_ = nullptr;
    bool claimed_ = false;
    SDL_GPUGraphicsPipeline *pipelines_[2] = {};
    SDL_GPUTexture *target_ = nullptr, *depth_ = nullptr;
    SDL_GPUBuffer *buffer_ = nullptr;
    SDL_GPUTransferBuffer *transfer_ = nullptr;
    SDL_GPUCommandBuffer *commands_ = nullptr;
    Uint32 width_ = 0, height_ = 0, room_ = 0;
    SDL_FColor clear_{};
    std::vector<Vertex> vertices_;
    std::vector<Draw> draws_;
};

}

std::unique_ptr<GpuDevice> open_sdl_gpu(Window &window) { return std::make_unique<SdlGpu>(window); }

Screen open_screen(WindowOptions options, Backend backend) {
    Screen s;
    if (backend == Backend::automatic) {
        try {
            options.opengl = false;
            s.window = std::make_unique<Window>(options);
            s.gpu = open_sdl_gpu(*s.window);
            return s;
        } catch (const std::runtime_error &e) {
            s.note = std::string(e.what()) + "; se usa OpenGL";
        }
    }
    options.opengl = true;
    s.window.reset();  // una ventana no puede cambiar de API: se abre otra
    s.window = std::make_unique<Window>(options);
    s.gpu = open_opengl(*s.window);
    return s;
}

}
