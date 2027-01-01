#include "app/shader_check.hpp"

#include "assets/iso9660.hpp"
#include "mods/cascade.hpp"
#include "mods/manifest.hpp"
#include "online/process.hpp"

#include <webgpu/webgpu.h>
#include <webgpu/wgpu.h>

#include <chrono>
#include <cstdio>
#include <fstream>
#include <stdexcept>
#include <thread>

namespace app {
namespace {

namespace fs = std::filesystem;
// MOD-HOOK: tamano maximo en bytes de un .wgsl de mod (4 MiB).
constexpr std::size_t kMostShader = 4u << 20;
constexpr int kCardWaitMs = 5000;  // espera maxima por el adaptador y por el dispositivo (una vuelta = 1 ms de sueno)

void refuse(const fs::path &file, const std::string &why) { std::fprintf(stderr, "[mods] %s no se usa: %s\n", assets::utf8(file).c_str(), why.c_str()); }

std::string text_of(WGPUStringView v) {
    if (!v.data) return "";
    const std::string s = v.length == WGPU_STRLEN ? std::string(v.data) : std::string(v.data, v.length);
    return s.substr(0, 600);  // el mensaje de la placa se corta para el registro
}
WGPUStringView view(const std::string &s) { return {s.data(), s.size()}; }

// Todo lo que se pide y se suelta para armar el programa de la ventana una vez.
struct Card {
    WGPUInstance instance = nullptr;
    WGPUAdapter adapter = nullptr;
    WGPUDevice device = nullptr;
    ~Card() {
        if (device) wgpuDeviceRelease(device);
        if (adapter) wgpuAdapterRelease(adapter);
        if (instance) wgpuInstanceRelease(instance);
    }
    bool open(platform::Backend backend, bool low_power) {
        instance = wgpuCreateInstance(nullptr);
        if (!instance) return false;
        WGPURequestAdapterOptions options = WGPU_REQUEST_ADAPTER_OPTIONS_INIT;
        options.powerPreference = low_power ? WGPUPowerPreference_LowPower : WGPUPowerPreference_HighPerformance;
        if (backend == platform::Backend::vulkan) options.backendType = WGPUBackendType_Vulkan;
        if (backend == platform::Backend::dx12) options.backendType = WGPUBackendType_D3D12;
        bool done = false;
        WGPURequestAdapterCallbackInfo a = WGPU_REQUEST_ADAPTER_CALLBACK_INFO_INIT;
        a.mode = WGPUCallbackMode_AllowSpontaneous;
        a.callback = [](WGPURequestAdapterStatus status, WGPUAdapter got, WGPUStringView, void *to, void *flag) {
            if (status == WGPURequestAdapterStatus_Success) *static_cast<WGPUAdapter *>(to) = got;
            *static_cast<bool *>(flag) = true;
        };
        a.userdata1 = &adapter, a.userdata2 = &done;
        wgpuInstanceRequestAdapter(instance, &options, a);
        for (int i = 0; i < kCardWaitMs && !done; ++i) wgpuInstanceProcessEvents(instance), std::this_thread::sleep_for(std::chrono::milliseconds(1));
        if (!adapter) return false;
        done = false;
        WGPURequestDeviceCallbackInfo d = WGPU_REQUEST_DEVICE_CALLBACK_INFO_INIT;
        d.mode = WGPUCallbackMode_AllowSpontaneous;
        d.callback = [](WGPURequestDeviceStatus status, WGPUDevice got, WGPUStringView, void *to, void *flag) {
            if (status == WGPURequestDeviceStatus_Success) *static_cast<WGPUDevice *>(to) = got;
            *static_cast<bool *>(flag) = true;
        };
        d.userdata1 = &device, d.userdata2 = &done;
        WGPUDeviceDescriptor descriptor = WGPU_DEVICE_DESCRIPTOR_INIT;
        descriptor.uncapturedErrorCallbackInfo.callback = [](WGPUDevice const *, WGPUErrorType, WGPUStringView message, void *to, void *) {
            if (auto *s = static_cast<std::string *>(to); s->empty()) *s = text_of(message);
        };
        descriptor.uncapturedErrorCallbackInfo.userdata1 = &error;
        wgpuAdapterRequestDevice(adapter, &descriptor, d);
        for (int i = 0; i < kCardWaitMs && !done; ++i) wgpuInstanceProcessEvents(instance), std::this_thread::sleep_for(std::chrono::milliseconds(1));
        return device != nullptr;
    }
    std::string error;  // el primero que dio la placa

    // Las mismas entradas y la misma forma que usa el motor (gs/gpu/gpu.cpp, paso de la ventana). "" si se arma.
    std::string screen(const std::string &code) {
        error.clear();
        WGPUShaderSourceWGSL source = WGPU_SHADER_SOURCE_WGSL_INIT;
        source.code = view(code);
        WGPUShaderModuleDescriptor md = WGPU_SHADER_MODULE_DESCRIPTOR_INIT;
        md.nextInChain = &source.chain;
        const WGPUShaderModule module = wgpuDeviceCreateShaderModule(device, &md);
        wgpuDevicePoll(device, true, nullptr);
        if (!module || !error.empty()) {
            if (module) wgpuShaderModuleRelease(module);
            return error.empty() ? "no compila" : error;
        }
        // MOD-HOOK: lo que un blit.wgsl de mod puede usar: binding 0 = storage de solo lectura, 1 = uniform (ambos en fragment),
        // entradas "vs" y "fs", salida BGRA8. Cambiarlo exige cambiar tambien el paso de la ventana del motor.
        WGPUBindGroupLayoutEntry le[2] ={WGPU_BIND_GROUP_LAYOUT_ENTRY_INIT, WGPU_BIND_GROUP_LAYOUT_ENTRY_INIT};
        le[0].binding = 0, le[0].visibility = WGPUShaderStage_Fragment, le[0].buffer.type = WGPUBufferBindingType_ReadOnlyStorage;
        le[1].binding = 1, le[1].visibility = WGPUShaderStage_Fragment, le[1].buffer.type = WGPUBufferBindingType_Uniform;
        WGPUBindGroupLayoutDescriptor ld = WGPU_BIND_GROUP_LAYOUT_DESCRIPTOR_INIT;
        ld.entryCount = 2, ld.entries = le;
        const WGPUBindGroupLayout layout = wgpuDeviceCreateBindGroupLayout(device, &ld);
        WGPUPipelineLayoutDescriptor pd = WGPU_PIPELINE_LAYOUT_DESCRIPTOR_INIT;
        pd.bindGroupLayoutCount = 1, pd.bindGroupLayouts = &layout;
        const WGPUPipelineLayout whole = wgpuDeviceCreatePipelineLayout(device, &pd);
        WGPUColorTargetState color = WGPU_COLOR_TARGET_STATE_INIT;
        color.format = WGPUTextureFormat_BGRA8Unorm;
        const std::string vs = "vs", fs_name = "fs";
        WGPUFragmentState fragment = WGPU_FRAGMENT_STATE_INIT;
        fragment.module = module, fragment.entryPoint = view(fs_name), fragment.targetCount = 1, fragment.targets = &color;
        WGPURenderPipelineDescriptor rd = WGPU_RENDER_PIPELINE_DESCRIPTOR_INIT;
        rd.layout = whole, rd.vertex.module = module, rd.vertex.entryPoint = view(vs), rd.fragment = &fragment;
        const WGPURenderPipeline pipeline = wgpuDeviceCreateRenderPipeline(device, &rd);
        wgpuDevicePoll(device, true, nullptr);
        const std::string why = !error.empty() ? error : pipeline ? "" : "no compila";
        if (pipeline) wgpuRenderPipelineRelease(pipeline);
        wgpuPipelineLayoutRelease(whole), wgpuBindGroupLayoutRelease(layout), wgpuShaderModuleRelease(module);
        return why;
    }
};

}  // namespace

fs::path usable_screen_shader(const SetupOptions &options, const std::vector<fs::path> &files, bool low_power) {
    if (files.empty()) return {};
    Card card;
    if (!card.open(options.backend, low_power)) return refuse(files.front(), "no hay una placa con Vulkan o Direct3D 12 para probarlo"), fs::path();
    for (const fs::path &file : files) {
        std::string why;
        const auto code = mods::read_small(file, kMostShader, why);
        if (code) why = code->empty() ? "esta vacio" : card.screen(*code);
        if (why.empty()) return std::fprintf(stderr, "[mods] paso final de la imagen: %s\n", assets::utf8(file).c_str()), file;
        refuse(file, why);
    }
    return {};
}

fs::path usable_gs_shader(const SetupOptions &options, const std::vector<fs::path> &files, const fs::path &cache, const std::function<void(const std::string &)> &set) {
    for (const fs::path &file : files) {
        try {
            std::string why;
            const auto code = mods::read_small(file, kMostShader, why);
            if (!code || code->empty()) {
                refuse(file, code ? "esta vacio" : why);
                continue;
            }
            // La marca de "probado" depende del contenido del archivo, el backend y la version del juego: si cambia uno, se repite la prueba.
            char name[80];
            std::snprintf(name, sizeof name, "%016llx-%s-%s.ok", static_cast<unsigned long long>(mods::file_sum(file)), platform::backend_name(options.backend), mods::kReleaseName);
            std::error_code error;
            if (!fs::is_regular_file(cache / name, error)) {
                fs::create_directories(cache, error);
                int result = -1;
                const bool whole = with_progress(options, "probando el sombreador del mod", [&](const Progress &progress) {
                    online::Process trial;
                    set(assets::utf8(file));
                    // MOD-HOOK: la prueba de gs.wgsl: cuantos cuadros corre (--frames) y cuanto se espera (1200 vueltas de 50 ms = 60 s).
                    const bool started = trial.start({"--headless", "--mods", "", "--backend", platform::backend_name(options.backend), "--assets", assets::utf8(options.assets), "--saves", assets::utf8(cache / "prueba"),
                                                      "--frames", "300"});
                    set("");
                    if (!started) throw std::runtime_error("no se pudo abrir la prueba");
                    for (int i = 0; trial.running(); ++i) {
                        if (i > 1200) throw std::runtime_error("la prueba no termino en un minuto");
                        if (!progress(std::min(0.95, i / 100.0))) throw std::runtime_error("prueba cancelada");
                        std::this_thread::sleep_for(std::chrono::milliseconds(50));
                    }
                    result = trial.result();
                });
                fs::remove_all(cache / "prueba", error);
                if (!whole || result != 0) {
                    refuse(file, "la prueba se cerro con el codigo " + std::to_string(result) + "; queda el dibujo del programa");
                    continue;
                }
                std::ofstream(cache / name) << "ok\n";
            }
            std::fprintf(stderr, "[mods] dibujo del juego: %s\n", assets::utf8(file).c_str());
            return file;
        } catch (const std::exception &e) {
            refuse(file, e.what());
        }
    }
    return {};
}

}  // namespace app
