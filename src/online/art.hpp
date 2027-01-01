// Las placas de la opcion ONLINE, armadas en la PC del jugador con las imagenes de su propio juego: el marco de piedra del menu de duelos, las
// letras de los titulos y la fuente de los dialogos. Aca no hay ninguna imagen, solo donde esta cada parte.
#pragma once

#include "assets/cmps.hpp"

#include <cstddef>
#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

namespace online {

using assets::unpack;

enum class Tone { normal, dim, marked };
enum class Align { left, center, right };

// Un texto dentro de una placa: en la franja [x, x + width), con la fila de arriba de las letras sin acento en `y`, achicado por `scale`.
// Lo que no entra en la franja se angosta.
struct Label {
    std::string words;  // UTF-8
    int x = 17, width = 190, y = 20;
    float scale = 1.0f;
    Align align = Align::center;
    Tone tone = Tone::normal;
    int bright = -1;  // el caracter que se esta editando, o -1
};

class Art {
public:
    static constexpr int kWidth = 224, kHeight = 64;  // pixeles de la placa, fijos por la imagen del juego

    // parts: CHARSELPARTS_UK.TPL; font: FONT.BIN, los dos como vienen en el disco. Lanza std::runtime_error si no son los esperados.
    Art(const std::vector<std::uint8_t> &parts, const std::vector<std::uint8_t> &font);

    // Placas listas para el juego: una imagen TIM completa, del mismo tamaño y paleta que "1P vs 2P".
    std::vector<std::uint8_t> online() const;  // con las letras de los titulos
    // Con la fuente de los dialogos, en UTF-8. bright: el caracter que se esta editando, o -1.
    std::vector<std::uint8_t> text(std::string_view words, Tone tone = Tone::normal, int bright = -1) const;
    // Varios textos en la misma placa (la sala: dos columnas).
    std::vector<std::uint8_t> compose(const std::vector<Label> &labels) const;

    // Lo que lleva la franja de la música.
    struct Strip {
        std::string title, place;  // UTF-8. place: «3/18», a la derecha; vacío, no va
        std::string left, right;   // el botón de cada lado («L1», «Q»); vacíos, solo las flechas
        bool arrows = true;        // sin flechas: ahora no se puede cambiar
    };
    // Una franja para poner encima de la imagen del juego, de cualquier tamaño: RGBA de 8 bits, rojo en el byte bajo. Los ladrillos, el filo de piedra, los postes y las flechas salen de las
    // mismas imágenes que el cartel del escenario; las letras son las de src/online/serif.inc, con los colores de ese cartel.
    std::vector<std::uint32_t> strip(int width, int height, const Strip &what) const;

private:
    struct Color {
        float r = 0, g = 0, b = 0, a = 0;
    };
    struct Image {
        int width = 0, height = 0;
        std::vector<Color> at;
        const Color &operator()(int x, int y) const { return at[static_cast<std::size_t>(y) * width + x]; }
        Color &operator()(int x, int y) { return at[static_cast<std::size_t>(y) * width + x]; }
    };
    static Image decode(const std::vector<std::uint8_t> &file, std::uint32_t index);
    static void over(Color &under, const Color &top);
    std::vector<std::uint8_t> encode(const Image &image) const;
    void write(Image &out, const Label &label) const;

    std::vector<std::uint8_t> font_, shell_;  // shell_: la TIM2 de "1P vs 2P", de donde salen el encabezado y la paleta
    std::vector<Color> palette_;
    Image blank_, title_, letters_, stage_, post_, arrow_;
};

}  // namespace online
