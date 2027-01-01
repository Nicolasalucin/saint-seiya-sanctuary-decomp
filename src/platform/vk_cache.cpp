// El caché de programas de la placa, en Android. La biblioteca gráfica (wgpu-native) pide cada programa a Vulkan sin caché, y el driver de Adreno no guarda uno por su cuenta: los
// compilaba todos otra vez en cada arranque (cuatro segundos, y tirones en la partida mientras seguía). Acá se le agrega un VkPipelineCache que vive en un archivo de la aplicación.
//
// wgpu-native busca `vkGetInstanceProcAddr` con dlsym; el enlazador le da el dlsym de acá (-Wl,--wrap=dlsym), y desde esa función salen las demás.
#include "android.hpp"

#include <dlfcn.h>
#include <vulkan/vulkan.h>

#include <atomic>
#include <chrono>
#include <condition_variable>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <mutex>
#include <string_view>
#include <thread>
#include <vector>

extern "C" void *__real_dlsym(void *handle, const char *name);

namespace {

PFN_vkGetInstanceProcAddr g_instance_proc = nullptr;
PFN_vkGetDeviceProcAddr g_device_proc = nullptr;
PFN_vkCreateGraphicsPipelines g_graphics = nullptr;
PFN_vkCreateComputePipelines g_compute = nullptr;
PFN_vkDestroyDevice g_destroy_device = nullptr;
PFN_vkGetPipelineCacheData g_get_data = nullptr;
PFN_vkDestroyPipelineCache g_destroy_cache = nullptr;

std::mutex g_mutex;  // protege lo que sigue; no se toma mientras el driver compila
std::condition_variable g_wake;
VkDevice g_device = VK_NULL_HANDLE;
VkPipelineCache g_cache = VK_NULL_HANDLE;
std::uint64_t g_made = 0;  // programas pedidos
bool g_saver = false;

// El archivo: marca, tamaño y suma de los datos, para no darle al driver uno cortado o dañado. Que sea de esta placa y de este driver lo mira Vulkan.
struct Header {
    char mark[8] = {'S', 'S', 'V', 'K', 'C', '0', '0', '1'};
    std::uint64_t size = 0, sum = 0;
};
std::uint64_t sum_of(const std::vector<char> &data) {
    std::uint64_t h = 1469598103934665603ull;
    for (const char c : data) h = (h ^ static_cast<unsigned char>(c)) * 1099511628211ull;
    return h;
}
std::filesystem::path file() { return platform::android::files() / "programas_placa.cache"; }

std::vector<char> read_file() {
    std::ifstream in(file(), std::ios::binary);
    Header h;
    const Header want;
    if (!in.read(reinterpret_cast<char *>(&h), sizeof h) || std::memcmp(h.mark, want.mark, sizeof h.mark) != 0 || h.size > (64u << 20)) return {};
    std::vector<char> data(static_cast<std::size_t>(h.size));
    if (!in.read(data.data(), static_cast<std::streamsize>(data.size())) || sum_of(data) != h.sum) return {};
    return data;
}

// Con g_mutex tomado: el dispositivo no se puede destruir mientras tanto.
std::vector<char> take_locked() {
    std::size_t size = 0;
    if (!g_cache || g_get_data(g_device, g_cache, &size, nullptr) != VK_SUCCESS || !size) return {};
    std::vector<char> data(size);
    if (g_get_data(g_device, g_cache, &size, data.data()) != VK_SUCCESS) return {};
    data.resize(size);
    return data;
}
void write_file(const std::vector<char> &data) {
    static std::mutex one;
    const std::lock_guard<std::mutex> lock(one);
    if (data.empty()) return;
    Header h;
    h.size = data.size(), h.sum = sum_of(data);
    std::filesystem::path part = file();
    part += ".parte";
    {
        std::ofstream out(part, std::ios::binary | std::ios::trunc);
        out.write(reinterpret_cast<const char *>(&h), sizeof h);
        out.write(data.data(), static_cast<std::streamsize>(data.size()));
        if (!out.flush()) return;
    }
    std::error_code e;
    std::filesystem::rename(part, file(), e);
}

// Duerme hasta que haya programas nuevos, espera a que dejen de llegar y guarda. Si no dejan (los de las armaduras mejoradas se hacen uno atrás de otro durante un minuto), guarda igual
// cada ocho segundos: el que cierra el juego antes de que terminen no los paga otra vez.
void saver() {
    std::uint64_t saved = 0;
    std::unique_lock<std::mutex> lock(g_mutex);
    for (;;) {
        g_wake.wait(lock, [&] { return g_made != saved && g_cache; });
        std::uint64_t seen = ~std::uint64_t{0};
        for (int i = 0; i < 4 && seen != g_made; ++i) {
            seen = g_made;
            lock.unlock();
            std::this_thread::sleep_for(std::chrono::seconds(2));
            lock.lock();
        }
        saved = g_made;
        const std::vector<char> data = take_locked();
        lock.unlock();
        write_file(data);
        lock.lock();
    }
}

VkPipelineCache cache_of(VkDevice device) {
    const std::lock_guard<std::mutex> lock(g_mutex);
    if (g_device == device) return g_cache;
    if (g_device) return VK_NULL_HANDLE;  // un segundo dispositivo: sin caché
    g_device = device;
    const auto create = reinterpret_cast<PFN_vkCreatePipelineCache>(g_device_proc(device, "vkCreatePipelineCache"));
    g_get_data = reinterpret_cast<PFN_vkGetPipelineCacheData>(g_device_proc(device, "vkGetPipelineCacheData"));
    g_destroy_cache = reinterpret_cast<PFN_vkDestroyPipelineCache>(g_device_proc(device, "vkDestroyPipelineCache"));
    if (!create || !g_get_data || !g_destroy_cache) return VK_NULL_HANDLE;
    const std::vector<char> data = read_file();
    VkPipelineCacheCreateInfo info{};
    info.sType = VK_STRUCTURE_TYPE_PIPELINE_CACHE_CREATE_INFO;
    info.initialDataSize = data.size(), info.pInitialData = data.empty() ? nullptr : data.data();
    if (create(device, &info, nullptr, &g_cache) != VK_SUCCESS) g_cache = VK_NULL_HANDLE;
    std::fprintf(stderr, "[placa] programas guardados: %zu KB\n", data.size() >> 10);
    if (g_cache && !g_saver) g_saver = true, std::thread(saver).detach();
    return g_cache;
}
void made(std::uint32_t n) {
    {
        const std::lock_guard<std::mutex> lock(g_mutex);
        g_made += n;
    }
    g_wake.notify_one();
}

VKAPI_ATTR VkResult VKAPI_CALL graphics(VkDevice device, VkPipelineCache cache, std::uint32_t n, const VkGraphicsPipelineCreateInfo *infos, const VkAllocationCallbacks *alloc,
                                        VkPipeline *out) {
    const VkResult r = g_graphics(device, cache ? cache : cache_of(device), n, infos, alloc, out);
    made(n);
    return r;
}
VKAPI_ATTR VkResult VKAPI_CALL compute(VkDevice device, VkPipelineCache cache, std::uint32_t n, const VkComputePipelineCreateInfo *infos, const VkAllocationCallbacks *alloc,
                                       VkPipeline *out) {
    const VkResult r = g_compute(device, cache ? cache : cache_of(device), n, infos, alloc, out);
    made(n);
    return r;
}
VKAPI_ATTR void VKAPI_CALL destroy_device(VkDevice device, const VkAllocationCallbacks *alloc) {
    {
        const std::lock_guard<std::mutex> lock(g_mutex);
        if (device == g_device) {
            if (g_cache) write_file(take_locked()), g_destroy_cache(device, g_cache, nullptr);
            g_cache = VK_NULL_HANDLE, g_device = VK_NULL_HANDLE;
        }
    }
    g_destroy_device(device, alloc);
}

template <class F>
PFN_vkVoidFunction swap_in(PFN_vkVoidFunction real, F &kept, F mine) {
    if (!real) return nullptr;
    kept = reinterpret_cast<F>(real);
    return reinterpret_cast<PFN_vkVoidFunction>(mine);
}
VKAPI_ATTR PFN_vkVoidFunction VKAPI_CALL device_proc(VkDevice device, const char *name) {
    const PFN_vkVoidFunction real = g_device_proc(device, name);
    const std::string_view n = name;
    if (n == "vkCreateGraphicsPipelines") return swap_in(real, g_graphics, &graphics);
    if (n == "vkCreateComputePipelines") return swap_in(real, g_compute, &compute);
    if (n == "vkDestroyDevice") return swap_in(real, g_destroy_device, &destroy_device);
    return real;
}
VKAPI_ATTR PFN_vkVoidFunction VKAPI_CALL instance_proc(VkInstance instance, const char *name) {
    const PFN_vkVoidFunction real = g_instance_proc(instance, name);
    if (std::string_view(name) == "vkGetDeviceProcAddr") return swap_in(real, g_device_proc, &device_proc);
    return real;
}

}  // namespace

extern "C" void *__wrap_dlsym(void *handle, const char *name) {
    void *const real = __real_dlsym(handle, name);
    if (!real || std::strcmp(name, "vkGetInstanceProcAddr") != 0) return real;
    const char *const off = std::getenv("PS2_VK_CACHE");  // =0: como antes, para medir
    if (off && off[0] == '0') return real;
    g_instance_proc = reinterpret_cast<PFN_vkGetInstanceProcAddr>(real);
    return reinterpret_cast<void *>(&instance_proc);
}
