// Foto del estado que se dibuja: cámara y luchadores. Solo lee la memoria del juego. Los desplazamientos son los de docs/re/STRUCTS.json
// (F-0141, F-0142) y tests/test_native.py comprueba que sigan coincidiendo.
#pragma once

#include "math.hpp"

#include <cstdint>
#include <functional>

namespace interp {

namespace guest {
inline constexpr std::uint32_t kCombatPointer = 0x004EE0C8, kCameraPointer = 0x004EE03C;
// camara
inline constexpr std::uint32_t kCameraVista = 0, kCameraProyeccion = 64, kCameraOjo = 128, kCameraMedioFov = 916;
// combate
inline constexpr std::uint32_t kCombateEquipos = 276, kCombateCamaraPelea = 544;
inline constexpr std::uint32_t kEquipoBytes = 132, kEquipoLuchadores = 64;  // 16 punteros por equipo; el primero es el que pelea
// camara_pelea
inline constexpr std::uint32_t kCamaraPeleaModo = 228;
// luchador
inline constexpr std::uint32_t kLuchadorPosX = 112, kLuchadorMatrizMundo = 480, kLuchadorIdPersonaje = 1078;
}

struct Fighter {
    std::uint32_t address = 0;  // 0: no hay
    std::uint16_t character = 0;
    Vec3 position;
    Mat4 world = kIdentity;
    friend bool operator==(const Fighter &, const Fighter &) = default;
};

struct Snapshot {
    bool valid = false;  // hay un combate, una cámara y números que cierran
    std::uint32_t combat = 0, camera = 0;
    std::uint16_t camera_mode = 0;
    Mat4 view = kIdentity, projection = kIdentity;
    Vec3 eye;
    float half_fov = 0;
    std::array<Fighter, 2> fighters;
    friend bool operator==(const Snapshot &, const Snapshot &) = default;
};

// Copia `size` bytes de la dirección del juego; false si no es memoria válida.
using ReadGuest = std::function<bool(std::uint32_t address, void *out, std::size_t size)>;
Snapshot capture(const ReadGuest &read);

}
