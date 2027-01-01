// La hoja de texturas del camino corto (gs/gpu/atlas.hpp): ningún lugar se pisa con otro, ninguno se sale de la hoja y, al devolverlos todos, vuelve entera.
#include "check.hpp"

#include "gs/gpu/atlas.hpp"

#include <cstdint>
#include <random>
#include <vector>

using namespace ps2::gs::gpu;

namespace {
constexpr std::uint32_t kSide = 1u << kAtlasBits, kBlock = 16;  // se anota de a cuadrados de 16: alcanza para las formas de 16 para arriba
struct Place {
    std::uint32_t offset, tw, th;
};

// Suma o resta uno en cada cuadrado que ocupa; false si se sale de la hoja o cae sobre otro
bool stamp(std::vector<std::uint8_t> &map, const Place &p, int add) {
    const std::uint32_t at = atlas_at(p.offset), x = at & (kSide - 1), y = at >> kAtlasBits & (kSide - 1), sheet = at >> (2 * kAtlasBits);
    if (sheet > 1 || x + (1u << p.tw) > kSide || y + (1u << p.th) > kSide || x % kBlock || y % kBlock) return false;
    bool ok = true;
    for (std::uint32_t j = 0; j < (1u << p.th) / kBlock; ++j)
        for (std::uint32_t i = 0; i < (1u << p.tw) / kBlock; ++i) {
            std::uint8_t &m = map[(sheet * kSide / kBlock + y / kBlock + j) * (kSide / kBlock) + x / kBlock + i];
            ok = ok && (add < 0 || !m);
            m = static_cast<std::uint8_t>(m + add);
        }
    return ok;
}
}  // namespace

int main() {
    bool back = true;
    for (std::uint32_t i = 0; i < 4096; ++i) {
        const std::uint32_t x = i * 2654435761u >> 20, y = i * 40503u & 4095u;
        back = back && atlas_at(place_of(x, y)) == (x | y << kAtlasBits);
    }
    CHECK(back);  // de x, y al lugar y vuelta
    // Las anchas y las altas comparten bloque; una cuadrada es un bloque entero
    CHECK(atlas_pieces(8, 5) >= 4 && atlas_pieces(8, 5) * 256 * 32 <= 1u << atlas_order(8, 5));
    CHECK(atlas_pieces(5, 8) >= 4 && atlas_pieces(5, 8) * 256 * 32 <= 1u << atlas_order(5, 8));
    CHECK(atlas_pieces(7, 7) == 1 && atlas_order(7, 7) == 14);

    Squares s;
    s.blocks[2 * kAtlasBits].insert(0);
    s.blocks[2 * kAtlasBits].insert(1u << 2 * kAtlasBits);
    std::vector<std::uint8_t> map(2 * (kSide / kBlock) * (kSide / kBlock));
    std::vector<Place> live;
    std::mt19937 rng(7);
    bool apart = true;
    int full = 0;
    for (int n = 0; n < 60000; ++n) {
        if (live.empty() || rng() % 100 < 55) {
            Place p{0, 4 + rng() % 7, 4 + rng() % 7};
            if (!s.take(p.tw, p.th, p.offset)) {
                ++full;
                continue;
            }
            apart = stamp(map, p, 1) && apart;
            live.push_back(p);
        } else {
            const std::size_t k = rng() % live.size();
            stamp(map, live[k], -1);
            s.give(live[k].offset, live[k].tw, live[k].th);
            live[k] = live.back(), live.pop_back();
        }
    }
    CHECK(apart);     // ningún lugar se pisa con otro ni se sale
    CHECK(full > 0);  // y la prueba llega a llenar la hoja
    for (const Place &p : live) s.give(p.offset, p.tw, p.th);
    CHECK(s.blocks[2 * kAtlasBits].size() == 2 && s.used.empty());  // devueltos todos, vuelve entera
    return finish();
}
