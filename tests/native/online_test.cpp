// Las placas de ONLINE: lo que tiene que pasar con archivos que no son los del juego. Con los de verdad se prueba en el juego.
#include "check.hpp"
#include "online/art.hpp"

#include <functional>
#include <stdexcept>

namespace {

using Bytes = std::vector<std::uint8_t>;

bool refuses(const std::function<void()> &work) {
    try {
        work();
    } catch (const std::runtime_error &) {
        return true;
    }
    return false;
}

// Encabezado CMPS: largo descomprimido en +8 y los datos desde +16.
Bytes packed(std::uint32_t size, const Bytes &body) {
    Bytes out = {'C', 'M', 'P', 'S', 0, 0, 0, 0, std::uint8_t(size), std::uint8_t(size >> 8), std::uint8_t(size >> 16), std::uint8_t(size >> 24), 0, 0, 0, 0};
    out.insert(out.end(), body.begin(), body.end());
    return out;
}

}  // namespace

int main() {
    using online::Art;
    using online::unpack;
    const Bytes plain = {'n', 'o', ' ', 'v', 'a', ' ', 'c', 'o', 'm', 'p', 'r', 'i', 'm', 'i', 'd', 'o', '.'};
    CHECK(unpack(plain) == plain);
    // Tres letras sueltas (bits 0 a 2) y una copia desde donde se escribio la primera (0xFEE), de 3 + 3 letras: se lee a si misma.
    CHECK(unpack(packed(9, {0x07, 'a', 'b', 'c', 0xEE, 0xF3})) == (Bytes{'a', 'b', 'c', 'a', 'b', 'c', 'a', 'b', 'c'}));
    CHECK(unpack(packed(0, {})).empty());
    CHECK(refuses([] { unpack(packed(9, {0x07, 'a', 'b'})); }));         // falta una letra
    CHECK(refuses([] { unpack(packed(9, {0x07, 'a', 'b', 'c', 0xEE})); }));  // falta media copia
    CHECK(refuses([] { unpack(packed(0x7FFFFFFF, {0xFF, 'a'})); }));     // largo imposible
    CHECK(refuses([] { Art({}, {}); }));
    CHECK(refuses([&] { Art(plain, plain); }));
    Bytes tiny(1024);  // un FJF que dice tener 200 imagenes fuera del archivo
    tiny[4] = 200;
    for (std::size_t i = 8; i < tiny.size(); ++i) tiny[i] = 0xFF;
    CHECK(refuses([&] { Art(tiny, tiny); }));
    return finish();
}
