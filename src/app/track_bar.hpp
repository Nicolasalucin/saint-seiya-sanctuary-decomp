// La barra de la música en la selección de escenario: los botones que la cambian y su dibujo. No conoce el juego ni la ventana.
#pragma once

#include "music/jukebox.hpp"
#include "online/art.hpp"

#include <cstdint>
#include <string>
#include <vector>

namespace app {

// Cuánto avanza la lista con lo que está apretado; se llama una vez por cuadro del juego. L1 y R1 van de a una pista y, sostenidos, siguen; L2 y R2, de a diez.
// MOD-HOOK: qué botones cambian la pista y a qué ritmo se repiten.
class TrackKeys {
public:
    int step(std::uint16_t buttons, double frames_per_second);

private:
    std::uint16_t before_ = 0;
    int held_ = 0;  // cuadros
};

struct BarPicture {
    std::vector<std::uint32_t> rgba;  // rojo en el byte bajo
    std::uint32_t width = 0, height = 0, x = 0, y = 0;  // en pixeles de la ventana
};
// En una ventana de `width` x `height` con la imagen del juego (`aspect`: ancho sobre alto) en el medio. `left` y `right`: el botón de cada lado («L1» o «Q»); vacíos, solo las flechas.
// `touch`: para una pantalla que se toca, un poco más alta.
BarPicture bar_picture(const online::Art &art, const music::Bar &bar, std::uint32_t width, std::uint32_t height, float aspect, const std::string &left, const std::string &right, bool touch = false);

}  // namespace app
