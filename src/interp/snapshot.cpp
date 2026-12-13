#include "snapshot.hpp"

namespace interp {

namespace {

bool finite(const Mat4 &m) {
    for (const auto &r : m)
        for (const float v : r)
            if (!std::isfinite(v) || std::fabs(v) > 1e7f) return false;
    return true;
}

}

Snapshot capture(const ReadGuest &read) {
    using namespace guest;
    Snapshot s;
    bool ok = true;
    const auto get = [&](std::uint32_t at, auto &out) { ok = ok && read(at, &out, sizeof out); };
    const auto pointer = [&](std::uint32_t at) {
        std::uint32_t v = 0;
        get(at, v);
        return v & 3u ? 0u : v;
    };
    s.combat = pointer(kCombatPointer);
    s.camera = pointer(kCameraPointer);
    if (!ok || !s.combat || !s.camera) return s;
    get(s.camera + kCameraVista, s.view);
    get(s.camera + kCameraProyeccion, s.projection);
    get(s.camera + kCameraOjo, s.eye);
    get(s.camera + kCameraMedioFov, s.half_fov);
    get(s.combat + kCombateCamaraPelea + kCamaraPeleaModo, s.camera_mode);
    for (std::uint32_t i = 0; i < 2 && ok; ++i) {
        Fighter &f = s.fighters[i];
        f.address = pointer(s.combat + kCombateEquipos + i * kEquipoBytes + kEquipoLuchadores);
        if (!f.address) continue;
        get(f.address + kLuchadorPosX, f.position);
        get(f.address + kLuchadorMatrizMundo, f.world);
        get(f.address + kLuchadorIdPersonaje, f.character);
        ok = ok && finite(f.world);
    }
    if (!ok || !finite(s.view) || !finite(s.projection) || !std::isfinite(s.half_fov) || !split(s.view).ok) return s;
    // El ojo tiene que caer en el origen de la cámara: si no, la estructura no es la que se cree y no se interpola.
    s.valid = length(transform(s.eye, s.view)) <= 0.01f * (1 + length(s.eye));
    return s;
}

}
