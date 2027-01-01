#include "app/track_bar.hpp"

#include <algorithm>
#include <cmath>

namespace app {

int TrackKeys::step(std::uint16_t buttons, double frames_per_second) {
    constexpr std::uint16_t kL2 = 1u << 8, kR2 = 1u << 9, kL1 = 1u << 10, kR1 = 1u << 11;  // los bits del mando de la consola
    constexpr double kFirst = 0.4, kEvery = 0.12;                                           // segundos
    const auto now = static_cast<std::uint16_t>(buttons & (kL1 | kR1 | kL2 | kR2)), fresh = static_cast<std::uint16_t>(now & ~before_);
    held_ = now && now == before_ ? held_ + 1 : 0;
    before_ = now;
    const int first = static_cast<int>(kFirst * frames_per_second), every = std::max(1, static_cast<int>(kEvery * frames_per_second));
    const unsigned act = fresh ? fresh : held_ > first && (held_ - first) % every == 0 ? now : 0u;
    return ((act & kR1) != 0) - ((act & kL1) != 0) + 10 * (((act & kR2) != 0) - ((act & kL2) != 0));
}

BarPicture bar_picture(const online::Art &art, const music::Bar &bar, std::uint32_t width, std::uint32_t height, float aspect, const std::string &left, const std::string &right, bool touch) {
    if (!width || !height || !(aspect > 0)) return {};
    const float high = std::min(static_cast<float>(height), static_cast<float>(width) / aspect), wide = high * aspect;
    // MOD-HOOK: el tamaño y el lugar de la franja: centrada, abajo, en el lugar que dejan el cartel y el marco de la vista (kRoom, en src/overrides/aspect.inc), al ancho de la imagen de 4:3.
    const float tall = touch ? 0.080f : 0.066f, below = touch ? 0.004f : 0.011f, across = 0.98f;
    const int h = std::max(20, static_cast<int>(std::lround(high * tall))), w = std::max(200, static_cast<int>(std::lround(std::min(wide, high * 4 / 3) * across)));
    online::Art::Strip what;
    what.title = bar.note.empty() ? "♪ " + bar.title : bar.note;
    if (!bar.fixed) what.place = bar.place, what.left = left, what.right = right;
    what.arrows = !bar.fixed;
    BarPicture p;
    p.rgba = art.strip(w, h, what);
    p.width = static_cast<std::uint32_t>(w), p.height = static_cast<std::uint32_t>(h);
    p.x = (width - std::min(width, p.width)) / 2, p.y = static_cast<std::uint32_t>(std::max(0.0f, (static_cast<float>(height) + high) / 2 - static_cast<float>(h) - high * below));
    return p;
}

}  // namespace app
