#pragma once
// Compara dos imágenes en la CPU: la usan ss_gs_replay (ref contra fast) y las pruebas. Sin dependencias.
#include <cstdint>
#include <string>
#include <vector>

namespace perf {

struct Picture {
    std::uint32_t width = 0, height = 0;
    std::vector<std::uint32_t> rgba;  // R en los 8 bits bajos; el alfa no se compara
};

struct Difference {
    bool same_size = false;
    std::uint64_t pixels = 0, different = 0;  // different: algún canal cambia más que la tolerancia
    int max_delta = 0;                        // el canal que más cambia, con o sin tolerancia
    double mae = 0, rmse = 0;                 // por canal, de 0 a 255
    double ssim = 1;                          // de la luminancia, en cuadros de 8 x 8: 1 = iguales
    double percent() const { return pixels ? 100.0 * static_cast<double>(different) / static_cast<double>(pixels) : 0.0; }
    bool equal() const { return same_size && max_delta == 0; }
};

Difference compare(const Picture &a, const Picture &b, int tolerance = 0);
// Gris donde son iguales; de amarillo (1) a rojo (32 o más) donde cambian. Vacío si no miden lo mismo.
Picture difference_map(const Picture &a, const Picture &b);

bool save_png(const std::string &file, const Picture &p);  // sin comprimir
bool save_ppm(const std::string &file, const Picture &p);
bool load_ppm(const std::string &file, Picture &p, std::string &why);  // P6 de 8 bits

}  // namespace perf
