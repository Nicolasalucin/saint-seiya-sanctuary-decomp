// La escalera de APIs de --renderer=native, sin el juego (docs/NATIVE_NO_GS.md): Vulkan, Direct3D 12, OpenGL 3.3, 2.1 y 1.1; en el telefono Vulkan, OpenGL ES 3, 2 y 1.1.
//   Sin argumentos, y sin placa: los nombres, el orden de los intentos y hasta donde baja, como siguen las esquinas a los 51 huesos segun lo que ofrece la placa, el tamaño de
//   las texturas y las esquinas calculadas por el procesador contra la misma cuenta en doble precision.
//   --draw <caso>: abre ese nivel, dibuja una imagen inventada (mezclas, una textura, los 51 huesos y una textura que no es potencia de 2), mira sus colores y exige ZERO GS.
//   --fall <caso>: hace fallar los niveles de arriba y mira en cual queda. 77: esta PC no puede abrir ese nivel.
#include "check.hpp"

#include "gs/backend.hpp"
#include "gs/gif.hpp"
#include "gs/gs.hpp"
#include "native/card.hpp"
#include "native/gl/corners.hpp"
#include "native/gl/gl_card.hpp"
#include "native/gl/ladder.hpp"
#include "native/guard.hpp"
#include "native/scene.hpp"
#include "ps2/os.hpp"

#include <algorithm>
#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <memory>
#include <random>
#include <set>
#include <string>
#include <vector>

using namespace ps2;
using namespace ps2::native;
using ladder::Backend, ladder::System, ladder::Try;
using scene::Picture;

namespace {

constexpr Backend kEvery[] = {Backend::Auto, Backend::Vulkan, Backend::D3d12, Backend::Metal, Backend::Gl3, Backend::Gl2, Backend::Gl1, Backend::Gles3, Backend::Gles2, Backend::Gles1};

void names() {
    for (const Backend b : kEvery) {
        Backend got = Backend::kCount;
        CHECK(ladder::parse(ladder::name(b), got) && got == b);
        std::string loud = ladder::name(b);
        for (char &c : loud) c = c >= 'a' && c <= 'z' ? static_cast<char>(c - 32) : c;
        CHECK(ladder::parse(loud, got) && got == b);
    }
    // Los nombres de --backend y del launcher
    for (const auto &[text, is] : {std::pair{"", Backend::Auto}, {"dx12", Backend::D3d12}, {"opengl", Backend::Gl3}, {"gl", Backend::Gl3}, {"gles", Backend::Gles3}, {"gdi", Backend::Gl1}}) {
        Backend got = Backend::kCount;
        CHECK(ladder::parse(text, got) && got == is);
    }
    for (const char *text : {"gl4", "moltenvk", "vulkan ", "gl33", "ref"}) {
        Backend got = Backend::Gl2;
        CHECK(!ladder::parse(text, got) && got == Backend::Gl2);
    }
    for (const Backend b : kEvery) {
        const std::string n = ladder::name(b);
        CHECK(ladder::modern(b) == (n == "vulkan" || n == "d3d12" || n == "metal") && ladder::phone_api(b) == n.starts_with("gles"));
        CHECK(ladder::level(b) == (n.starts_with("gl") ? n.back() - '0' : 0));
    }
    // ahorro: lo que se pide vale en cualquier nivel; `auto` depende de la placa y de si el programa es de 32 bits; sin pedir nada, la imagen entera
    for (const int level : {0, 1, 2, 3})
        for (const bool small : {false, true}) {
            CHECK(ladder::saving(level, "0", small) == 0 && ladder::saving(level, "1", small) == 1 && ladder::saving(level, "2", small) == 2 && ladder::saving(level, "", small) == 0);
            CHECK(ladder::saving(level, "auto", small) == (level == 0 ? 0 : level == 1 || small ? 2 : level == 2 ? 1 : 0));
        }
}

std::string text_of(const std::vector<Try> &tries) {
    std::string t;
    for (const Try &x : tries) t += (t.empty() ? "" : " ") + std::string(ladder::name(x.backend)) + (x.software ? "*" : "");
    return t;
}
// El primero de la cadena que abre en una PC donde solo anda lo que se nombra ("d3d12*": con el procesador). "": ninguno.
std::string lands(Backend asked, System system, const std::set<std::string> &works) {
    for (const Try &t : ladder::chain(asked, system)) {
        const std::string n = ladder::name(t.backend);
        if (works.contains(n)) return n;
        if (t.software && works.contains(n + "*")) return n + "*";
    }
    return "";
}
void chains() {
    // *: vale tambien un controlador que dibuja con el procesador
    CHECK(text_of(ladder::chain(Backend::Auto, System::Windows)) == "vulkan d3d12 gl3 gl2 gl1* vulkan* d3d12*");
    CHECK(text_of(ladder::chain(Backend::Vulkan, System::Windows)) == "vulkan* d3d12 gl3 gl2 gl1* d3d12*");
    CHECK(text_of(ladder::chain(Backend::D3d12, System::Windows)) == "d3d12* vulkan gl3 gl2 gl1* vulkan*");
    CHECK(text_of(ladder::chain(Backend::Gl3, System::Windows)) == "gl3* gl2* gl1*");
    CHECK(text_of(ladder::chain(Backend::Gl2, System::Windows)) == "gl2* gl1*");
    CHECK(text_of(ladder::chain(Backend::Gl1, System::Windows)) == "gl1*");
    CHECK(text_of(ladder::chain(Backend::Auto, System::Android)) == "vulkan* gles3* gles2* gles1*");
    CHECK(text_of(ladder::chain(Backend::Gles3, System::Android)) == "gles3* gles2* gles1*");
    CHECK(text_of(ladder::chain(Backend::Gles2, System::Android)) == "gles2* gles1*");
    CHECK(text_of(ladder::chain(Backend::Gles1, System::Android)) == "gles1*");
    // macOS e iOS (EXPERIMENTAL, sin probar en uno de verdad): Metal; MoltenVK, que es el Vulkan de ahi, solo si se pide por su nombre. En lo demas no hay Metal
    for (const Backend asked : kEvery) CHECK(text_of(ladder::chain(asked, System::Apple)) == (asked == Backend::Vulkan ? "vulkan* metal*" : "metal*"));
    for (const System system : {System::Windows, System::Android, System::Other}) CHECK(ladder::chain(Backend::Metal, system) == ladder::chain(Backend::Auto, system));
    // El nombre del otro sistema es el mismo nivel de este
    for (int k = 0; k < 3; ++k) {
        const Backend pc[] = {Backend::Gl3, Backend::Gl2, Backend::Gl1}, phone[] = {Backend::Gles3, Backend::Gles2, Backend::Gles1};
        CHECK(ladder::chain(pc[k], System::Android) == ladder::chain(phone[k], System::Android) && ladder::chain(phone[k], System::Windows) == ladder::chain(pc[k], System::Windows));
    }
    for (const System system : {System::Windows, System::Android, System::Other})
        for (const Backend asked : kEvery) {
            const std::vector<Try> all = ladder::chain(asked, system);
            CHECK(!all.empty());
            for (std::size_t i = 0; i < all.size(); ++i) {
                CHECK(std::count(all.begin(), all.end(), all[i]) == 1 && all[i].backend != Backend::Auto);
                CHECK(system == System::Android ? all[i].backend == Backend::Vulkan || ladder::phone_api(all[i].backend) : !ladder::phone_api(all[i].backend));
                // Nunca sube de un OpenGL a otro mas nuevo, y quien pide OpenGL no recibe Vulkan ni Direct3D 12
                if (i && ladder::level(all[i].backend) && ladder::level(all[i - 1].backend)) CHECK(ladder::level(all[i].backend) < ladder::level(all[i - 1].backend));
                if (system != System::Other && ladder::level(asked)) CHECK(!ladder::modern(all[i].backend));
            }
            // El piso es OpenGL 1.1 u OpenGL ES 1.1: detras solo quedan Vulkan y Direct3D 12 dibujando con el procesador, mas lentos
            const auto floor = std::find_if(all.begin(), all.end(), [](const Try &t) { return ladder::level(t.backend) == 1; });
            CHECK(system == System::Other || (floor != all.end() && std::all_of(floor + 1, all.end(), [](const Try &t) { return ladder::modern(t.backend) && t.software; })));
        }
    // Donde queda cada equipo
    const std::set<std::string> modern{"vulkan", "d3d12", "gl3", "gl2", "gl1", "d3d12*"}, ivy{"gl3", "gl2", "gl1", "d3d12*"}, sandy{"gl2", "gl1", "d3d12*"}, gma{"gl2", "gl1"}, none{"d3d12*", "gl1*"}, old_none{"gl1*"};
    CHECK(lands(Backend::Auto, System::Windows, modern) == "vulkan" && lands(Backend::D3d12, System::Windows, modern) == "d3d12" && lands(Backend::Gl2, System::Windows, modern) == "gl2");
    CHECK(lands(Backend::Auto, System::Windows, ivy) == "gl3" && lands(Backend::Vulkan, System::Windows, ivy) == "gl3");
    CHECK(lands(Backend::Auto, System::Windows, sandy) == "gl2" && lands(Backend::Gl3, System::Windows, sandy) == "gl2");
    CHECK(lands(Backend::Auto, System::Windows, gma) == "gl2" && lands(Backend::Auto, System::Windows, {"gl1"}) == "gl1");
    CHECK(lands(Backend::Auto, System::Windows, none) == "gl1*" && lands(Backend::Auto, System::Windows, {"d3d12*"}) == "d3d12*" && lands(Backend::Auto, System::Windows, old_none) == "gl1*" && lands(Backend::Auto, System::Windows, {}).empty());
    CHECK(lands(Backend::Auto, System::Android, {"vulkan", "gles3", "gles2", "gles1"}) == "vulkan" && lands(Backend::Auto, System::Android, {"gles3", "gles2", "gles1"}) == "gles3");
    CHECK(lands(Backend::Auto, System::Android, {"gles2", "gles1"}) == "gles2" && lands(Backend::Auto, System::Android, {"gles1"}) == "gles1");
}

void bones() {
    CHECK(ladder::bones_for(128) == ladder::Bones::Processor && ladder::bones_for(0) == ladder::Bones::Processor);  // lo que prometen OpenGL 2.1 y ES 2.0
    CHECK(ladder::bones_for(184) == ladder::Bones::Processor && ladder::bones_for(185) == ladder::Bones::Mat4x3);
    CHECK(ladder::bones_for(235) == ladder::Bones::Mat4x3 && ladder::bones_for(236) == ladder::Bones::Mat4);
    CHECK(ladder::bones_for(256) == ladder::Bones::Mat4 && ladder::bones_for(1024) == ladder::Bones::Mat4 && ladder::bones_for(4096) == ladder::Bones::Mat4);
    for (int n = 0; n <= 1100; ++n) {  // nunca mas numeros de los que hay
        const ladder::Bones b = ladder::bones_for(n);
        const int uses = b == ladder::Bones::Mat4 ? 51 * 4 + 32 : b == ladder::Bones::Mat4x3 ? 51 * 3 + 32 : 0;
        CHECK(uses <= n);
    }
}

void sizes() {
    CHECK(ladder::power_of_two(0) == 1 && ladder::power_of_two(1) == 1 && ladder::power_of_two(3) == 4 && ladder::power_of_two(64) == 64 && ladder::power_of_two(65) == 128 && ladder::power_of_two(0xFFFFFFFFu) == 0x80000000u);
    using ladder::Size;
    CHECK((ladder::texture_size(300, 200, true, 4096) == Size{300, 200}) && (ladder::texture_size(300, 200, false, 4096) == Size{512, 256}) && (ladder::texture_size(256, 128, false, 4096) == Size{256, 128}));
    CHECK((ladder::texture_size(3000, 20, true, 1024) == Size{750, 20}) && (ladder::texture_size(3000, 20, false, 1024) == Size{1024, 32}) && (ladder::texture_size(0, 0, false, 64) == Size{1, 1}));
    for (const std::uint32_t most : {64u, 1024u, 2048u})
        for (std::uint32_t w = 1; w < 5000; w += 37)
            for (const bool any : {false, true}) {
                const Size s = ladder::texture_size(w, 5000 - w, any, most);
                CHECK(s.width && s.height && s.width <= most && s.height <= most && (any || (std::has_single_bit(s.width) && std::has_single_bit(s.height))));
            }
    // Los pixeles que entran cuando un borde pasa por su centro: los del juego (y Vulkan) son los de despues; si la placa elige otros, las esquinas van 1/32 antes
    const auto square = [](int right, int down) {
        std::array<std::uint32_t, 64> seen{};
        for (int y = 2; y < 6; ++y)
            for (int x = 2; x < 6; ++x) seen[static_cast<std::size_t>((y + down) * 8 + x + right)] = 0xFFFFFFFFu;
        return seen;
    };
    CHECK(ladder::edges_as_the_game(square(0, 0).data()) && !ladder::edges_as_the_game(square(1, 0).data()) && !ladder::edges_as_the_game(square(0, 1).data()));
    CHECK(!ladder::edges_as_the_game(square(1, 1).data()) && !ladder::edges_as_the_game(std::array<std::uint32_t, 64>{}.data()));
    for (const std::uint32_t side : {512u, 1024u, 4096u}) {
        const float whole = ladder::half_pixel(side, true) * static_cast<float>(side) / 2, less = ladder::half_pixel(side, false) * static_cast<float>(side) / 2;
        CHECK(whole == 0.5f && std::abs(less - (0.5f - 1.0f / 32)) < 1e-6f);
        CHECK(ladder::middle_of(0, side) == 1.0f / static_cast<float>(side) - 1 && ladder::middle_of(static_cast<int>(side) - 1, side) == 1 - 1.0f / static_cast<float>(side));
    }
    // Cambiada de tamaño: la misma si no cambia, un color solo queda igual, y ningun canal se sale de lo que habia
    std::mt19937 rng(3);
    std::vector<std::uint32_t> image(24 * 40);
    for (std::uint32_t &c : image) c = static_cast<std::uint32_t>(rng());
    CHECK(ladder::resized(image.data(), {24, 40}, {24, 40}) == image);
    const std::vector<std::uint32_t> one(24 * 40, 0x80AA5511u), larger = ladder::resized(one.data(), {24, 40}, {32, 64});
    CHECK(larger.size() == 32 * 64 && std::all_of(larger.begin(), larger.end(), [](std::uint32_t c) { return c == 0x80AA5511u; }));
    const std::uint32_t two[2] = {0x00000000u, 0x80FF4020u};
    const std::vector<std::uint32_t> wide = ladder::resized(two, {2, 1}, {8, 1});
    CHECK(wide.front() == two[0] && wide.back() == two[1]);
    for (std::size_t i = 1; i < wide.size(); ++i)
        for (int k = 0; k < 32; k += 8) CHECK((wide[i] >> k & 255u) >= (wide[i - 1] >> k & 255u));
}

void words() {
    CHECK(ladder::has_word("GL_ARB_multitexture GL_EXT_bgra", "GL_EXT_bgra") && ladder::has_word("GL_EXT_bgra", "GL_EXT_bgra") && !ladder::has_word("GL_EXT_bgra_x GL_XEXT_bgra", "GL_EXT_bgra") && !ladder::has_word("", "GL_EXT_bgra"));
    CHECK(ladder::version_of("3.3.0 Core Profile") == 33 && ladder::version_of("OpenGL ES 3.2 V@0502.0") == 32 && ladder::version_of("OpenGL ES-CM 1.1") == 11 && ladder::version_of("1.1.0") == 11 && ladder::version_of("nada") == 0 && ladder::version_of(".") == 0);
    CHECK(ladder::draws_by_processor("GDI Generic") && ladder::draws_by_processor("Microsoft Basic Render Driver") && ladder::draws_by_processor("llvmpipe (LLVM 15.0, 256 bits)") && !ladder::draws_by_processor("AMD Radeon(TM) Graphics") && !ladder::draws_by_processor("Adreno (TM) 610"));
}

// ---- una imagen con los 51 huesos: cada uno pone su triangulo en un cuadrado de 64 x 64, de a ocho por fila, y los impares lo dan vuelta
constexpr float kHalf = 1.0f / 512;  // medio pixel de una imagen de 512, de -1 a 1
constexpr std::uint32_t kBones = 51, kGround = 0xFF503C28u;
std::array<float, 4> colour_of(std::uint32_t bone) { return {static_cast<float>((bone * 37 + 11) % 256), static_cast<float>((bone * 73 + 5) % 256), static_cast<float>((bone * 151 + 3) % 256), 128}; }
scene::Word4 word(float a, float b, float c, float d) { return {{std::bit_cast<std::uint32_t>(a), std::bit_cast<std::uint32_t>(b), std::bit_cast<std::uint32_t>(c), std::bit_cast<std::uint32_t>(d)}}; }
void camera(std::vector<Vec4> &values) {  // de los pixeles de la imagen a la pantalla del juego
    for (int part = 0; part < 3; ++part) {
        const float at = part == 2 ? 1792.0f : 0.0f;
        values.push_back({1, 0, 0, 0}), values.push_back({0, 1, 0, 0}), values.push_back({0, 0, 1, 0}), values.push_back({at, at, part == 2 ? 8388608.0f : 0.0f, 1});
    }
}
void window(Picture &p, std::uint32_t bones) { p.windows.push_back({static_cast<std::uint32_t>(p.values.size()) - bones * 4, bones}); }
Picture skeleton() {
    Picture p;
    p.number = p.frame = 1, p.drawn = p.whole = p.wiped = p.scene = true;
    for (int k = 0; k < 3; ++k) p.wipe[k] = static_cast<float>(kGround >> (k * 8) & 255u) / 255;
    p.wipe[3] = 1;
    scene::NewMesh mesh;
    for (std::uint32_t b = 0; b < kBones; ++b) {
        const float x = static_cast<float>(b % 8 * 64), y = static_cast<float>(b / 8 * 64);
        if (b & 1) p.values.push_back({0, 64, 0, 0}), p.values.push_back({64, 0, 0, 0});
        else p.values.push_back({64, 0, 0, 0}), p.values.push_back({0, 64, 0, 0});
        p.values.push_back({0, 0, 1, 0}), p.values.push_back({x, y, 0, 1});
        const auto c = colour_of(b);
        for (int k = 0; k < 3; ++k) {
            scene::Word4 at = word(k == 1 ? 1.0f : 0.0f, k == 2 ? 1.0f : 0.0f, 0, 0);
            at.v[3] = b * 4;
            mesh.words.push_back(at), mesh.words.push_back(word(0, 0, 0, 0)), mesh.words.push_back(word(c[0], c[1], c[2], c[3]));
            p.corners.push_back(b * 3 + static_cast<std::uint32_t>(k));
        }
    }
    window(p, kBones);
    p.meshes.push_back(mesh);
    scene::Slot s;
    s.flags = scene::kFlat, s.world = 0, s.camera = static_cast<std::uint32_t>(p.values.size());
    for (float &t : s.tint) t = 1;
    p.slots.push_back(s);
    camera(p.values), p.cameras.push_back(s.camera);
    scene::Drawing d;
    d.count = static_cast<std::uint32_t>(p.corners.size());
    d.material.depth = Depth::Always, d.material.passes = 1, d.material.pass[0] = {Test::None, true, true, true};
    d.group = scene::Group::Fighter, d.look = s.flags & scene::kLook;
    p.drawings.push_back(d), p.steps.push_back({false, 0});
    return p;
}
// Un cuadrado mas, de un color y su alfa (128: todo), abajo a la derecha de los huesos
scene::Drawing &quad(Picture &p, float x, float y, float w, float h, const std::array<float, 4> &c, std::uint32_t flags = 0, std::uint32_t texture = scene::kNoTexture) {
    scene::Slot s = p.slots[0];
    s.flags |= flags, s.mesh = static_cast<std::uint32_t>(p.meshes[0].words.size()), s.world = static_cast<std::uint32_t>(p.values.size());
    for (int k = 0; k < 4; ++k) {
        const float u = static_cast<float>(k & 1), v = static_cast<float>(k >> 1);
        scene::Word4 at = word(x + u * w, y + v * h, 0, 0);
        at.v[3] = 0;
        p.meshes[0].words.push_back(at), p.meshes[0].words.push_back(word(u, v, 0, 0)), p.meshes[0].words.push_back(word(c[0], c[1], c[2], c[3]));
    }
    p.values.push_back({1, 0, 0, 0}), p.values.push_back({0, 1, 0, 0}), p.values.push_back({0, 0, 1, 0}), p.values.push_back({0, 0, 0, 1});
    window(p, 1);
    scene::Drawing d = p.drawings[0];
    d.first = static_cast<std::uint32_t>(p.corners.size()), d.count = 6, d.texture = texture, d.look = s.flags & scene::kLook;
    for (const std::uint32_t k : {0u, 1u, 2u, 1u, 2u, 3u}) p.corners.push_back(static_cast<std::uint32_t>(p.slots.size()) << 16 | k);
    p.slots.push_back(s), p.steps.push_back({false, static_cast<std::uint32_t>(p.drawings.size())});
    return p.drawings.emplace_back(d);
}
// Una textura de 24 x 40: una placa vieja solo toma potencias de 2
constexpr std::uint32_t kOdd = 0x80306090u;
void odd_texture(Picture &p) {
    p.textures.push_back({1, 24, 40, std::vector<std::uint32_t>(24 * 40, kOdd)});
    quad(p, 384, 384, 128, 64, {128, 128, 128, 128}, scene::kTextured | scene::kTextureAlpha, 1);
}
// La sombra de un luchador: su silueta es el alfa de un pedazo de la imagen, que se copia a una textura y oscurece el piso. Al lado, algo sin niebla como lo pide el juego: con
// la niebla puesta y numeros enormes. (El OpenGL por procesador de Windows pierde el alfa al copiar, y con esos numeros pintaba todo de negro.)
constexpr std::uint32_t kClear = 0xC8783Cu;
void shadow(Picture &p) {
    p.textures.push_back({2, 64, 64, {}});
    const auto part = [](std::uint32_t c, int k) { return static_cast<float>(c >> (k * 8) & 255u); };
    for (const float half : {0.0f, 1.0f}) quad(p, 192 + 32 * half, 384, 32, 64, {part(kGround, 0), part(kGround, 1), part(kGround, 2), 64 - 64 * half});
    scene::Copy c;
    c.texture = 2, c.from = c.to = p.target, c.x = 192, c.y = 384, c.width = c.height = 64;
    p.steps.push_back({true, static_cast<std::uint32_t>(p.copies.size())}), p.copies.push_back(c);
    Material &m = quad(p, 256, 384, 64, 64, {0, 0, 0, 128}, scene::kTextured | scene::kTextureAlpha | scene::kCopied, 2).material;
    m.blend = Blend::Mix, m.factor = Factor::Source;
    quad(p, 320, 384, 64, 64, {part(kClear, 0), part(kClear, 1), part(kClear, 2), 128}, scene::kFogged);
    p.slots.back().fog_add = 6.4e10f, p.slots.back().fog[0] = 255;
}

// Las esquinas por el procesador: lo que hace una placa que no puede con los huesos
void corners() {
    Picture p = skeleton();
    std::mt19937 rng(7);
    std::uniform_real_distribution<float> any(-0.2f, 0.2f);
    for (std::uint32_t b = 0; b < kBones; ++b)  // huesos de verdad: giran, estiran e inclinan
        for (int r = 0; r < 3; ++r) {
            Vec4 &v = p.values[b * 4 + static_cast<std::uint32_t>(r)];
            v.x += 64 * any(rng), v.y += 64 * any(rng), v.z += any(rng);
        }
    gl::Corners c;
    c.keep(p);
    c.work_out(p, p.values.data(), kHalf);
    CHECK(c.left_out == 0 && c.points.size() == kBones * 3 && c.indices.size() == kBones * 3 && c.runs.size() == 1 && c.of.size() == 1 && c.of[0] == (std::pair{0u, 1u}));
    double farthest = 0;
    bool painted = true;
    for (std::uint32_t k = 0; k < c.points.size() && k < kBones * 3; ++k) {
        const std::uint32_t b = k / 3;
        const Vec4 *m = &p.values[b * 4];
        const double x = k % 3 == 1, y = k % 3 == 2;
        const double at[2] = {x * static_cast<double>(m[0].x) + y * static_cast<double>(m[1].x) + static_cast<double>(m[3].x), x * static_cast<double>(m[0].y) + y * static_cast<double>(m[1].y) + static_cast<double>(m[3].y)};
        const double is[2] = {(static_cast<double>(c.points[k].x) + 1) * 256 - 0.5, (static_cast<double>(c.points[k].y) + 1) * 256 - 0.5};
        for (int j = 0; j < 2; ++j) farthest = std::max(farthest, std::abs(is[j] - std::floor(at[j] * 16) / 16));
        const auto want = colour_of(b);
        for (int j = 0; j < 4; ++j) painted = painted && c.points[k].colour[j] == static_cast<std::uint8_t>(want[static_cast<std::size_t>(j)]);
    }
    CHECK(painted && farthest <= 1.0 / 16);  // la consola pone las esquinas en dieciseisavos de pixel
    // Los huesos que puede la placa van sin calcular; los otros, si
    const std::vector<std::uint8_t> itself{1};
    c.work_out(p, p.values.data(), kHalf, &itself);
    CHECK(c.points.empty() && c.runs.size() == 1 && c.runs[0].page == gl::kMesh && c.runs[0].slot == 0 && c.runs[0].count == kBones * 3);
    // Un hueso detras del ojo: su triangulo queda afuera. Uno fuera de la pantalla ancha del juego: solo si el dibujo lo pide
    p = skeleton();
    p.values[3].w = -1;
    c.work_out(p, p.values.data(), kHalf);
    CHECK(c.left_out == 1 && c.indices.size() == (kBones - 1) * 3);
    p = skeleton();
    p.values[3].x = 5000;
    c.work_out(p, p.values.data(), kHalf);
    CHECK(c.left_out == 0);
    p.drawings[0].drops = true;
    c.work_out(p, p.values.data(), kHalf);
    CHECK(c.left_out == 1);
    // Mas de 65536 esquinas: los numeros de 16 bits (todo lo que tienen ES 2.0 y OpenGL 1.1) alcanzan, de a paginas
    p = skeleton();
    p.corners.clear(), p.drawings[0].count = 0;
    constexpr std::uint32_t kLong = 30000;
    p.meshes[0].words.assign(kLong * 3, word(0, 0, 0, 0));
    for (std::uint32_t k = 0; k < kLong; ++k) p.meshes[0].words[k * 3] = word(static_cast<float>(k % 512) / 64, static_cast<float>(k / 512) / 64, 0, 0), p.meshes[0].words[k * 3].v[3] = 0;
    for (std::uint32_t s = 1; s < 4; ++s) p.slots.push_back(p.slots[0]);
    for (std::uint32_t s = 0; s < 4; ++s)
        for (std::uint32_t k = 0; k < kLong; ++k) p.corners.push_back(s << 16 | k);
    p.drawings[0].count = static_cast<std::uint32_t>(p.corners.size());
    gl::Corners many;
    many.keep(p), many.work_out(p, p.values.data(), kHalf);
    CHECK(many.indices.size() == kLong * 4 && many.runs.size() == 2 && many.left_out == 0);
    bool right = many.indices.size() == p.corners.size();
    for (const gl::Run &run : many.runs)
        for (std::uint32_t k = run.first; right && k < run.first + run.count; ++k) {
            const std::size_t at = std::size_t{run.page} * 65536 + many.indices[k];
            const std::uint32_t corner = p.corners[k] & 0xFFFFu;
            right = at < many.points.size() && std::abs((many.points[at].x + 1) * 256 - 0.5f - static_cast<float>(corner % 512)) < 0.07f && std::abs((many.points[at].y + 1) * 256 - 0.5f - static_cast<float>(corner / 512)) < 0.07f;
        }
    CHECK(right);
}

// ---- con la placa
struct List {  // una lista de dibujo del juego
    std::vector<std::uint8_t> bytes;
    std::vector<std::pair<std::uint64_t, std::uint64_t>> held;
    void put(std::uint64_t a, std::uint64_t b) {
        const std::size_t at = bytes.size();
        bytes.resize(at + 16);
        std::memcpy(&bytes[at], &a, 8), std::memcpy(&bytes[at + 8], &b, 8);
    }
    void reg(std::uint64_t number, std::uint64_t value) { held.emplace_back(value, number); }
    void close() {
        if (held.empty()) return;
        put(held.size() | 1ull << 15 | 1ull << 60, 0xE);
        for (const auto &[v, n] : held) put(v, n);
        held.clear();
    }
    void send() { close(), gif::transfer(3, bytes.data(), static_cast<std::uint32_t>(bytes.size() / 16)), bytes.clear(); }
    void box(std::uint32_t colour, std::uint32_t x, std::uint32_t y, std::uint32_t w, std::uint32_t h, bool textured = false) {
        reg(0x00, 6u | (textured ? 1u << 4 : 0u) | 1u << 6 | 1u << 8), reg(0x01, colour);
        reg(0x03, 0), reg(0x05, x * 16u | static_cast<std::uint64_t>(y * 16u) << 16);
        reg(0x03, (w * 16u) | static_cast<std::uint64_t>(h * 16u) << 16), reg(0x05, (x + w) * 16u | static_cast<std::uint64_t>((y + h) * 16u) << 16);
    }
};
std::vector<std::uint32_t> g_noise;
std::unique_ptr<Picture> mixes() {
    List l;
    l.reg(0x4C, 0x80 | 8ull << 16), l.reg(0x4E, 0x180ull | 1ull << 32), l.reg(0x18, 0), l.reg(0x40, 511ull << 16 | 511ull << 48), l.reg(0x47, 0x30000), l.reg(0x3B, 0x80ull << 32), l.reg(0x42, 0x44);
    l.box((kGround & 0xFFFFFFu) | 0x80000000u, 0, 0, 512, 448);
    const std::uint32_t c = 0x40143264u;  // 100, 50, 20 y la mitad de alfa
    l.box((c & 0xFFFFFFu) | 0x80000000u, 0, 0, 32, 32), l.box(c, 32, 0, 32, 32), l.reg(0x42, 0x48), l.box(c, 64, 0, 32, 32), l.reg(0x42, 0x42), l.box(c, 96, 0, 32, 32), l.reg(0x42, 0x44);
    std::mt19937 rng(11);
    g_noise.resize(64 * 64);
    for (std::uint32_t &t : g_noise) t = (static_cast<std::uint32_t>(rng()) & 0xFFFFFFu) | 0x80000000u;
    l.reg(0x50, 0x2800ull << 32 | 1ull << 48), l.reg(0x51, 0), l.reg(0x52, 64 | 64ull << 32), l.reg(0x53, 0), l.close();
    l.put(g_noise.size() / 4 | 1ull << 15 | 2ull << 58, 0);
    const std::size_t at = l.bytes.size();
    l.bytes.resize(at + g_noise.size() * 4), std::memcpy(&l.bytes[at], g_noise.data(), g_noise.size() * 4);
    l.reg(0x06, 0x2800ull | 1ull << 14 | 6ull << 26 | 6ull << 30 | 1ull << 34 | 1ull << 61), l.box(0x80808080u, 128, 0, 64, 64, true);
    l.box(0x80FFFFFFu, 192, 0, 64, 64, true);  // casi el doble de su color, hasta el blanco
    l.reg(0x42, 0x48), l.reg(0x47, 0x3C000), l.box(c, 0, 64, 32, 32), l.box(c, 16, 64, 32, 32), l.send();  // lo que brilla una sola vez, aunque se tape a si mismo
    gs::DisplayRegs r{};
    r.pmode = 1, r.dispfb[0] = 0x80;
    scene::picture(1, &r, sizeof r);
    std::unique_ptr<Picture> p;
    return scene::next(p, 1) ? std::move(p) : nullptr;
}
struct Seen {
    std::vector<std::uint32_t> rgba;
    std::uint32_t width = 0, height = 0;
    int farthest = 0;  // de lo esperado, en niveles
    void at(std::uint32_t x, std::uint32_t y, std::uint32_t want, const char *what, int tolerance) {
        const std::uint32_t is = rgba[std::size_t{y} * width + x];
        int off = 0;
        for (int k = 0; k < 24; k += 8) off = std::max(off, std::abs(static_cast<int>(is >> k & 255u) - static_cast<int>(want >> k & 255u)));
        farthest = std::max(farthest, off);
        ++g_checks;
        if (off > tolerance) ++g_failed, std::printf("%s en %u, %u: %06X y no %06X\n", what, x, y, is & 0xFFFFFFu, want & 0xFFFFFFu);
    }
};
bool no_gs() {
    const GsCounts n = gs_counts();
    return !n.calls && !n.draws && !n.passes && !n.errors;
}
bool is(const std::string &text, const char *part) { return text.find(part) != std::string::npos; }

int draw(const std::string &name) {
    // el caso -> la API pedida y lo que se le hace creer
    std::string api = name.substr(0, name.find('-'));
    os::set_env("SS_NATIVE_BACKEND", api);
    if (is(name, "-cpu")) os::set_env("SS_NATIVE_GL_UNIFORMS", "128");
    if (is(name, "-mat4x3")) os::set_env("SS_NATIVE_GL_UNIFORMS", "200");
    if (is(name, "-bare")) os::set_env("SS_NATIVE_GL_BARE", "1");
    if (is(name, "-gdi")) os::set_env("SS_NATIVE_GL_GENERIC", "1");
    CHECK(gs::backend::choose("native") && native::on());
    if (!card::open(1) || card::backend() != api) return std::fprintf(stderr, "sin %s en este equipo: no se probo\n", api.c_str()), 77;
    const bool fixed = api == "gl1";
    CHECK(card::plain() == (api.starts_with("gl")) && card::by_processor() == ladder::draws_by_processor(gl::on() ? gl::name() : std::string()));
    if (is(name, "-cpu") || fixed) CHECK(std::string(gl::way()) == "CPU");
    if (is(name, "-mat4x3")) CHECK(std::string(gl::way()) == "mat4x3");
    const int near = is(name, "-gdi") ? 6 : fixed ? 3 : 1;  // el OpenGL por software de Windows mezcla con 4 niveles de menos por capa
    Seen s;
    const auto read = [&](const Picture &p) { return card::read({p.target, 0, 0, 512, 448}, s.rgba, s.width, s.height) && s.width == 512 && s.height == 448 && s.rgba.size() == 512 * 448; };
    // Las mezclas del juego y una textura, pixel por pixel
    const std::unique_ptr<Picture> p = mixes();
    CHECK(p && !p->drawings.empty());
    if (!p) return finish();
    card::take(*p), card::draw(*p);
    CHECK(read(*p));
    if (s.rgba.empty()) return finish();
    s.at(300, 300, kGround, "el fondo", near), s.at(16, 16, 0x143264, "sin mezcla", near), s.at(48, 16, 0x323746, "la mezcla", near), s.at(80, 16, 0x5A555A, "la suma", near);
    s.at(112, 16, 0x462300, "la resta", near);
    for (const std::uint32_t x : {8u, 24u, 40u}) s.at(x, 80, 0x5A555A, "la suma de una sola vez", near);
    for (const std::uint32_t by : {128u, 255u}) {
        int wrong = 0;
        for (std::uint32_t y = 0; y < 64; ++y)
            for (std::uint32_t x = 0; x < 64; ++x)
                for (int k = 0; k < 24; k += 8) wrong += std::abs(static_cast<int>(s.rgba[y * 512 + (by == 128 ? 128 : 192) + x] >> k & 255u) - static_cast<int>(std::min((g_noise[y * 64 + x] >> k & 255u) * by >> 7, 255u))) > near;
        CHECK(wrong == 0);
        if (wrong) std::printf("la textura por %u: %d numeros mal\n", by, wrong);
    }
    // Los 51 huesos y la textura de un tamaño cualquiera
    Picture b = skeleton();
    odd_texture(b), shadow(b);
    card::take(b), card::draw(b);
    CHECK(read(b));
    for (std::uint32_t k = 0; k < kBones; ++k) {
        const auto c = colour_of(k);
        const std::uint32_t x = k % 8 * 64, y = k / 8 * 64, want = static_cast<std::uint32_t>(c[0]) | static_cast<std::uint32_t>(c[1]) << 8 | static_cast<std::uint32_t>(c[2]) << 16;
        s.at(x + 16, y + 16, want, "un hueso", near), s.at(x + 4, y + 50, want, "un hueso", near), s.at(x + 60, y + 60, kGround, "al lado de un hueso", near);
    }
    for (const std::uint32_t x : {386u, 448u, 509u}) s.at(x, 386, kOdd, "la textura de 24 x 40", near), s.at(x, 445, kOdd, "la textura de 24 x 40", near);
    s.at(272, 416, kGround >> 1 & 0x7F7F7Fu, "la sombra", near), s.at(304, 416, kGround, "al lado de la sombra", near), s.at(352, 416, kClear, "lo que no tiene niebla", near);
    // Una imagen entre dos del juego: los mismos dibujos con los huesos en otro lugar (OpenGL 1.1 no las tiene)
    if (!fixed) {
        std::vector<Vec4> moved = b.values;
        for (std::uint32_t k = 0; k < kBones; ++k) moved[k * 4 + 3].x += 8;
        card::draw(b, true, &moved);
        CHECK(card::read({2, 0, 0, 512, 448}, s.rgba, s.width, s.height));
        for (std::uint32_t k = 0; k < kBones; ++k) {
            const auto c = colour_of(k);
            const std::uint32_t x = k % 8 * 64, y = k / 8 * 64;
            s.at(x + 24, y + 16, static_cast<std::uint32_t>(c[0]) | static_cast<std::uint32_t>(c[1]) << 8 | static_cast<std::uint32_t>(c[2]) << 16, "un hueso corrido", near), s.at(x + 4, y + 16, kGround, "donde estaba", near);
        }
    }
    CHECK(no_gs());
    std::printf("%s: %s, %d niveles como mucho, ZERO GS\n", name.c_str(), gl::on() ? (gl::name() + ", huesos " + gl::way()).c_str() : card::api().c_str(), s.farthest);
    return finish();
}

// --fall gl2: con auto, y sin que abran los de mas arriba, queda en gl2; "none": no abre ninguno y nadie sigue con el GS
int fall(const std::string &where) {
    static constexpr const char *kAll[] = {"vulkan", "d3d12", "gl3", "gl2", "gl1"};
    std::string without;
    for (const char *n : kAll) {
        if (where == n) break;
        without += (without.empty() ? "" : ",") + std::string(n);
    }
    os::set_env("SS_NATIVE_WITHOUT", without), os::set_env("SS_NATIVE_BACKEND", "auto");
    CHECK(gs::backend::choose("native") && native::on());
    const bool open = card::open(1);
    if (where == "none") CHECK(!open && !card::ready() && std::string(card::backend()).empty());
    else {
        if (!open || card::backend() != where) return std::fprintf(stderr, "sin %s en este equipo: no se probo\n", where.c_str()), 77;
        CHECK(card::ready() && card::plain() == where.starts_with("gl"));
    }
    CHECK(no_gs());
    return finish();
}

}  // namespace

int main(int argc, char **argv) {
    if (argc == 3 && std::string(argv[1]) == "--draw") return draw(argv[2]);
    if (argc == 3 && std::string(argv[1]) == "--fall") return fall(argv[2]);
    names(), chains(), bones(), sizes(), words(), corners();
    return finish();
}
