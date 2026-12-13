// Grabación de las fotos de una pelea, para el visor y las pruebas. Texto: una línea por cuadro de video con estado nuevo, y en ella el número de
// cuadro y los campos de Snapshot. Son posiciones del juego del usuario: las grabaciones no se versionan.
#pragma once

#include "snapshot.hpp"

#include <filesystem>
#include <fstream>
#include <vector>

namespace interp {

class Recorder {
public:
    explicit Recorder(const std::filesystem::path &file);  // std::runtime_error si no se puede escribir
    void add(std::uint64_t frame, const Snapshot &s);      // repetidos e inválidos no se guardan

private:
    std::ofstream out_;
    Snapshot last_;
};

struct Recorded {
    std::uint64_t frame = 0;
    Snapshot state;
};
std::vector<Recorded> load_recording(const std::filesystem::path &file);  // std::runtime_error si está dañada

}
