// Prueba src/interp con una memoria de juego inventada.
#include "check.hpp"
#include "interp/recording.hpp"
#include "interp/timeline.hpp"

#include <cstring>
#include <fstream>

using namespace interp;

static bool near(float a, float b, float e = 1e-4f) { return std::fabs(a - b) <= e; }
static bool near(Vec3 a, Vec3 b, float e = 1e-4f) { return near(a.x, b.x, e) && near(a.y, b.y, e) && near(a.z, b.z, e); }
static bool near(const Mat4 &a, const Mat4 &b, float e = 1e-4f) {
    for (int i = 0; i < 4; ++i)
        for (int j = 0; j < 4; ++j)
            if (!near(a[i][j], b[i][j], e)) return false;
    return true;
}
// Giro sobre y (el de los luchadores): filas como las mide F-0141.
static Mat4 turn_y(float angle, Vec3 move, float scale = 1) {
    const float c = std::cos(angle) * scale, s = std::sin(angle) * scale;
    return {{{c, 0, -s, 0}, {0, scale, 0, 0}, {s, 0, c, 0}, {move.x, move.y, move.z, 1}}};
}
static Mat4 turn_x(float angle) {
    const float c = std::cos(angle), s = std::sin(angle);
    return {{{1, 0, 0, 0}, {0, c, s, 0}, {0, -s, c, 0}, {0, 0, 0, 1}}};
}
static Mat4 view_from(Vec3 eye, float yaw, float pitch) {
    Mat4 move = kIdentity;
    set_row(move, 3, eye * -1);
    return multiply(multiply(move, turn_y(yaw, {})), turn_x(pitch));
}

struct Memory {
    std::vector<std::uint8_t> ram = std::vector<std::uint8_t>(32u << 20);
    static constexpr std::uint32_t kCombat = 0x82EF00, kCamera = 0x8B7280, kOne = 0xC147C0, kTwo = 0x100C500;
    template <typename T>
    void put(std::uint32_t at, const T &v) { std::memcpy(&ram[at], &v, sizeof v); }
    bool read(std::uint32_t at, void *out, std::size_t n) const { return at < ram.size() && n <= ram.size() - at && std::memcpy(out, &ram[at], n); }
    Snapshot take() const { return capture([this](std::uint32_t at, void *out, std::size_t n) { return read(at, out, n); }); }
    void camera(Vec3 eye, float yaw, float pitch) {
        put(kCamera + guest::kCameraVista, view_from(eye, yaw, pitch));
        put(kCamera + guest::kCameraOjo, eye);
    }
    void fighter(int i, Vec3 at, float angle) {
        const std::uint32_t base = i ? kTwo : kOne;
        put(base + guest::kLuchadorPosX, at);
        put(base + guest::kLuchadorMatrizMundo, turn_y(angle, at));
    }
    Memory() {
        put(guest::kCombatPointer, kCombat);
        put(guest::kCameraPointer, kCamera);
        put(kCombat + guest::kCombateEquipos + guest::kEquipoLuchadores, kOne);
        put(kCombat + guest::kCombateEquipos + guest::kEquipoBytes + guest::kEquipoLuchadores, kTwo);
        put(kCombat + guest::kCombateCamaraPelea + guest::kCamaraPeleaModo, std::uint16_t{4});
        put(kOne + guest::kLuchadorIdPersonaje, std::uint16_t{3});
        put(kTwo + guest::kLuchadorIdPersonaje, std::uint16_t{1});
        put(kCamera + guest::kCameraMedioFov, 0.3491f);
        put(kCamera + guest::kCameraProyeccion, kIdentity);
        camera({-40, -14, -220}, 0.3f, 0.1f);
        fighter(0, {-50, 0, -170}, 0.8f);
        fighter(1, {-30, 0, -155}, -2.3f);
    }
};

int main(int argc, char **argv) {
    if (argc != 2) return 2;
    // Cuaterniones: ida y vuelta en las cuatro ramas de la conversión.
    for (const float yaw : {0.0f, 0.7f, 3.1f, -2.9f, 1.6f})
        for (const float pitch : {0.0f, 0.5f, 3.1f, -1.7f}) {
            const Mat4 m = multiply(turn_y(yaw, {}), turn_x(pitch));
            CHECK(near(to_matrix(to_quat(m)), m, 1e-3f));
        }
    const Mat4 a = turn_y(0.2f, {1, 2, 3}), b = turn_y(1.0f, {5, 2, -3}, 2);
    CHECK(blend(a, b, 0) == a && blend(a, b, 1) == b);
    CHECK(near(blend(a, b, 0.5f), turn_y(0.6f, {3, 2, 0}, 1.5f)));
    CHECK(near(blend(a, b, 0.25f), turn_y(0.4f, {2, 2, 1.5f}, 1.25f)));
    // Camino corto: de 170 a -170 grados se pasa por 180, no por 0.
    constexpr float kDegree = 3.14159265f / 180;
    CHECK(near(blend(turn_y(170 * kDegree, {}), turn_y(-170 * kDegree, {}), 0.5f), turn_y(180 * kDegree, {}), 1e-3f));
    CHECK(near(angle_between(to_quat(turn_y(170 * kDegree, {})), to_quat(turn_y(-170 * kDegree, {}))), 20 * kDegree, 1e-3f));
    Mat4 flat = kIdentity;
    flat[1][1] = 0;
    CHECK(!split(flat).ok && blend(flat, b, 0.5f) == b);  // sin giro posible: el estado nuevo, nunca números rotos
    flat[0][0] = NAN;
    CHECK(!split(flat).ok);
    Mat4 mirror = kIdentity;  // una vista con un eje dado vuelta
    mirror[0][0] = -1;
    CHECK(split(mirror).ok && near(join(split(mirror)), mirror));

    // Vista: el ojo va en línea recta aunque la cámara gire.
    const Vec3 e0{10, -5, 0}, e1{20, -5, 10};
    const Mat4 v0 = view_from(e0, 0.1f, 0.2f), v1 = view_from(e1, 0.5f, 0.2f);
    for (const float t : {0.25f, 0.5f, 0.75f}) CHECK(near(transform(lerp(e0, e1, t), blend_view(v0, v1, t)), {0, 0, 0}, 1e-3f));
    CHECK(blend_view(v0, v1, 0) == v0 && blend_view(v0, v1, 1) == v1);
    CHECK(near(multiply(v1, invert_rigid(v1)), kIdentity));

    // Fotos.
    Memory m;
    const Snapshot first = m.take();
    CHECK(first.valid && first.camera_mode == 4 && first.fighters[0].character == 3 && first.fighters[1].address == Memory::kTwo);
    CHECK(near(first.fighters[0].position, {-50, 0, -170}) && first == m.take());
    const auto invalid = [](auto change) {
        Memory w;
        change(w);
        return !w.take().valid;
    };
    CHECK(invalid([](Memory &w) { w.put(guest::kCombatPointer, 0u); }));
    CHECK(invalid([](Memory &w) { w.put(guest::kCameraPointer, 0xFFFFFFF0u); }));
    CHECK(invalid([](Memory &w) { w.put(guest::kCameraPointer, Memory::kCamera + 1); }));
    CHECK(invalid([](Memory &w) { w.put(Memory::kCamera, NAN); }));
    CHECK(invalid([](Memory &w) { w.put(Memory::kCamera + guest::kCameraOjo, Vec3{0, 0, 0}); }));  // el ojo no cierra con la vista
    CHECK(invalid([](Memory &w) { w.put(Memory::kCombat + guest::kCombateEquipos + guest::kEquipoLuchadores, 0x7FFFFFF0u); }));
    CHECK(!invalid([](Memory &w) { w.put(Memory::kCombat + guest::kCombateEquipos + guest::kEquipoLuchadores, 0u); }));  // falta uno: vale igual

    // Línea de tiempo: fotos cada 20 ms, estados nuevos cada 40 (lo que hace el juego).
    Timeline line;
    CHECK(!line.at(0).valid);
    const auto walk = [&](int step) {
        m.fighter(0, {-50.0f + static_cast<float>(step), 0, -170}, 0.8f);
        m.camera({-40.0f + static_cast<float>(step) * 0.5f, -14, -220}, 0.3f, 0.1f);
    };
    for (int frame = 0; frame <= 20; ++frame) {
        walk(frame / 2);
        line.push(m.take(), frame * 0.02);
    }
    CHECK(line.stats().pushed == 21 && line.stats().updates == 11 && line.stats().cuts == 0 && near(static_cast<float>(line.stats().step), 0.04f));
    // El estado 10 llegó en t = 0,40: se va del 9 al 10 durante los 40 ms que siguen.
    CHECK(near(line.at(0.40).state.fighters[0].position.x, -41) && near(line.at(0.41).state.fighters[0].position.x, -40.75f));
    CHECK(near(row(line.at(0.42).state.fighters[0].world, 3).x, -40.5f) && near(line.at(0.42).state.eye.x, -35.25f));
    CHECK(line.at(0.42).moving && !line.at(0.45).moving && near(line.at(0.45).state.fighters[0].position.x, -40));
    CHECK(near(line.at(0.30).state.fighters[0].position.x, -41));  // nunca antes del estado anterior
    // A 120 Hz los pasos son parejos: nada de mover un cuadro y frenar el siguiente.
    {
        Timeline t;
        Memory w;
        float last = 0, least = 1e9f, most = -1e9f;
        int video = 0;
        for (int i = 0; i < 240; ++i) {
            const double now = i / 120.0 + 1e-6;
            for (; video * 0.02 <= now; ++video) {
                w.fighter(0, {-50.0f + static_cast<float>(video / 2) * 0.5f, 0, -170}, 0.8f);
                t.push(w.take(), video * 0.02);
            }
            const float x = t.at(now).state.fighters[0].position.x;
            if (i > 20) least = std::min(least, x - last), most = std::max(most, x - last);
            last = x;
        }
        const float even = 0.5f * 25 / 120;
        CHECK(near(least, even, 1e-3f) && near(most, even, 1e-3f));
    }
    // Después de un rato quieto el movimiento dura un paso normal, no el tiempo que estuvo quieto.
    walk(11);
    line.push(m.take(), 5.0);
    CHECK(near(line.at(5.02).state.fighters[0].position.x, -39.5f));

    // Cortes: se muestra el estado nuevo, sin mezclar.
    const auto cuts = [](auto change) {
        Memory w;
        const Snapshot before = w.take();
        change(w);
        Timeline t;
        t.push(before, 0);
        t.push(before, 0.04);
        Memory nudge = w;
        const Snapshot after = nudge.take();
        t.push(after, 0.08);
        return t.stats().cuts == 1 && t.at(0.081).state == after && !t.at(0.081).moving;
    };
    CHECK(cuts([](Memory &w) { w.put(Memory::kCombat + guest::kCombateCamaraPelea + guest::kCamaraPeleaModo, std::uint16_t{8}); }));
    CHECK(cuts([](Memory &w) { w.camera({-40, -14, -220}, 1.3f, 0.1f); }));
    CHECK(cuts([](Memory &w) { w.camera({80, -14, -120}, 0.3f, 0.1f); }));
    CHECK(cuts([](Memory &w) { w.fighter(1, {-30, 0, 155}, -2.3f); }));
    CHECK(cuts([](Memory &w) { w.put(Memory::kOne + guest::kLuchadorIdPersonaje, std::uint16_t{9}); }));
    CHECK(!cuts([](Memory &w) { w.camera({-39, -14, -219}, 0.32f, 0.1f); }));

    // Grabación: ida y vuelta exacta.
    {
        Recorder r(argv[1]);
        r.add(10, first), r.add(11, first), r.add(12, m.take()), r.add(13, Snapshot{});
    }
    const auto back = load_recording(argv[1]);
    CHECK(back.size() == 2 && back[0].frame == 10 && back[0].state == first && back[1].frame == 12 && back[1].state == m.take());
    std::ofstream(argv[1], std::ios::app) << "14 1 2 3\n";
    CHECK_THROWS("línea 4", load_recording(argv[1]));
    std::ofstream(argv[1]) << "otra cosa\n";
    CHECK_THROWS("no es una grabación", load_recording(argv[1]));
    return finish();
}
