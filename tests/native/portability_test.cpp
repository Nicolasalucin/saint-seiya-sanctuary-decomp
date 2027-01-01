// MoltenVK (EXPERIMENTAL, docs/APPLE_MOLTENVK.md): que extensiones y banderas se piden segun lo que dice tener el controlador, y la consulta entera contra
// un Vulkan inventado que se queja como manda la especificacion. No usa ninguna placa ni prueba nada en una Mac o un iPhone.
#include "check.hpp"

#include "native/portability.hpp"

#include <algorithm>

using namespace ps2::native::portability;

namespace {

using Names = std::vector<std::string>;
Names of(const Ask &a) { return Names(a.extensions.begin(), a.extensions.end()); }

void decisions() {
    const Names loader{"VK_KHR_device_group_creation", kSurface, kMetalSurface, kEnumeration, "VK_EXT_debug_utils"};
    CHECK(of(of_instance(loader, true)) == (Names{kSurface, kMetalSurface, kEnumeration}) && of_instance(loader, true).flags == kEnumeratePortability);
    // Sin el cargador (MoltenVK enlazado en el programa) puede no estar la enumeracion: entonces tampoco va la bandera
    const Names alone{kSurface, kMetalSurface};
    CHECK(of(of_instance(alone, true)) == alone && of_instance(alone, true).flags == 0);
    CHECK(of(of_instance({}, true)).empty() && of_instance({}, true).flags == 0);
    // Un nombre que solo empieza igual no cuenta
    CHECK(of(of_instance({"VK_KHR_portability_enumeration2", "VK_KHR_surface_maintenance1"}, true)).empty() && of_instance({"VK_KHR_portability_enumeration2"}, true).flags == 0);
    // Fuera de Apple no cambia nada, aunque el cargador de la PC la tenga
    CHECK(of(of_instance(loader, false)).empty() && of_instance(loader, false).flags == 0);

    CHECK(of(of_device({kSubset, "VK_KHR_maintenance1", kSwapchain})) == (Names{kSwapchain, kSubset}) && of_device({kSubset}).flags == 0);
    CHECK(of(of_device({kSwapchain})) == Names{kSwapchain} && of(of_device({})).empty() && of(of_device({"VK_KHR_portability_subset_x"})).empty());
}

// ---- un Vulkan inventado -------------------------------------------------------------------------------------------------------------------
struct Fake {
    Names instance, device;
    int devices = 1;
    bool strict = true;  // un cargador: sin la bandera, un controlador incompleto no aparece
    int alive = 0, made = 0;
    std::uint32_t flags = 0;
    Names asked{};
} g_fake;
int g_thing = 0;  // a donde apuntan la instancia y la placa inventadas

std::int32_t give(const Names &from, std::uint32_t *count, ExtensionProperties *to) {
    if (!to) return *count = static_cast<std::uint32_t>(from.size()), 0;
    const auto n = std::min<std::uint32_t>(*count, static_cast<std::uint32_t>(from.size()));
    for (std::uint32_t i = 0; i < n; ++i) std::snprintf(to[i].name, sizeof to[i].name, "%s", from[i].c_str()), to[i].version = 1;
    *count = n;
    return n < from.size() ? 5 : 0;  // VK_INCOMPLETE
}
std::int32_t PS2_VULKAN_CALL enumerate(const char *, std::uint32_t *count, ExtensionProperties *to) { return give(g_fake.instance, count, to); }
std::int32_t PS2_VULKAN_CALL create(const InstanceCreateInfo *info, const void *, void **out) {
    g_fake.flags = info->flags, g_fake.asked.assign(info->extensions, info->extensions + info->extension_count);
    CHECK(info->type == 1 && !info->next && info->application && info->application->type == 0 && info->application->api == 1u << 22 && info->layer_count == 0);
    for (const std::string &e : g_fake.asked)
        if (!offers(g_fake.instance, e)) return -7;  // VK_ERROR_EXTENSION_NOT_PRESENT
    if ((info->flags & kEnumeratePortability) && !offers(g_fake.asked, kEnumeration)) return -3;
    if (g_fake.strict && !(info->flags & kEnumeratePortability)) return -9;  // VK_ERROR_INCOMPATIBLE_DRIVER
    ++g_fake.alive, ++g_fake.made;
    return *out = &g_thing, 0;
}
void PS2_VULKAN_CALL destroy(void *instance, const void *) {
    CHECK(instance == &g_thing);
    --g_fake.alive;
}
std::int32_t PS2_VULKAN_CALL devices(void *, std::uint32_t *count, void **out) {
    const auto n = std::min<std::uint32_t>(*count, static_cast<std::uint32_t>(g_fake.devices));
    if (n) out[0] = &g_thing;
    *count = n;
    return static_cast<int>(n) < g_fake.devices ? 5 : 0;
}
void PS2_VULKAN_CALL properties(void *, void *to) {
    const std::uint32_t five[] = {1u << 22 | 3u << 12, 10300, 0x106B, 1, 1};
    std::memcpy(to, five, sizeof five), std::strcpy(static_cast<char *>(to) + sizeof five, "Placa inventada");
}
std::int32_t PS2_VULKAN_CALL device_extensions(void *, const char *, std::uint32_t *count, ExtensionProperties *to) { return give(g_fake.device, count, to); }
Function PS2_VULKAN_CALL get(void *instance, const char *name) {
    const std::string n = name;
    if (n == "vkEnumerateInstanceExtensionProperties") return reinterpret_cast<Function>(enumerate);
    if (n == "vkCreateInstance") return reinterpret_cast<Function>(create);
    if (!instance) return nullptr;
    if (n == "vkDestroyInstance") return reinterpret_cast<Function>(destroy);
    if (n == "vkEnumeratePhysicalDevices") return reinterpret_cast<Function>(devices);
    if (n == "vkGetPhysicalDeviceProperties") return reinterpret_cast<Function>(properties);
    if (n == "vkEnumerateDeviceExtensionProperties") return reinterpret_cast<Function>(device_extensions);
    return nullptr;
}
Function PS2_VULKAN_CALL empty(void *, const char *) { return nullptr; }

void looks() {
    // El cargador del Vulkan SDK con MoltenVK detras
    g_fake = {{kSurface, kMetalSurface, kEnumeration}, {kSwapchain, kSubset}};
    Seen s = look(get, true);
    CHECK(s.why.empty() && s.device == "Placa inventada" && s.api == (1u << 22 | 3u << 12) && g_fake.flags == kEnumeratePortability && of(s.of_device) == (Names{kSwapchain, kSubset}));
    CHECK(g_fake.made == 1 && g_fake.alive == 0);
    CHECK(s.text() == "Placa inventada, Vulkan 1.3; instance: VK_KHR_surface VK_EXT_metal_surface VK_KHR_portability_enumeration (+ENUMERATE_PORTABILITY); device: VK_KHR_swapchain VK_KHR_portability_subset");
    // El mismo, sin pedirle nada: por eso hace falta la bandera
    s = look(get, false);
    CHECK(s.why.find("-9") != std::string::npos && g_fake.flags == 0 && g_fake.asked.empty() && g_fake.alive == 0);
    // MoltenVK solo, sin cargador
    g_fake = {{kSurface, kMetalSurface}, {kSwapchain, kSubset}, 2, false};
    s = look(get, true);
    CHECK(s.why.empty() && g_fake.flags == 0 && of(s.instance) == (Names{kSurface, kMetalSurface}) && of(s.of_device) == (Names{kSwapchain, kSubset}) && g_fake.alive == 0);
    // Un Vulkan entero no tiene el subconjunto: no se pide
    g_fake = {{kSurface}, {kSwapchain}, 1, false};
    s = look(get, true);
    CHECK(s.why.empty() && of(s.of_device) == Names{kSwapchain} && s.text().find("portability") == std::string::npos);
    // Lo que puede faltar
    g_fake = {{kSurface, kEnumeration}, {}, 0};
    s = look(get, true);
    CHECK(s.why == "its Vulkan has no device" && g_fake.made == 1 && g_fake.alive == 0);
    CHECK(look(nullptr, true).why == "there is no Vulkan library" && look(empty, true).why == "its Vulkan library does not answer");
}

}  // namespace

int main() {
    decisions();
    looks();
    return finish();
}
