#include "timeline.hpp"

#include <algorithm>

namespace interp {

namespace {
// Límites por paso de 40 ms, medidos en una pelea entera (F-0157). En el medio del hueco entre lo más rápido que se mueve la pelea y lo
// más chico que salta un cambio de toma: giro 0,324 y 0,553; ojo 0,316 y 0,528; luchador 8,1 y 60,3.
constexpr float kMostTurn = 0.43f;  // radianes que gira la cámara
constexpr float kMostMove = 0.42f;  // cuánto se mueve el ojo, en distancias al luchador más lejano
constexpr float kMostWalk = 20.0f;  // cuánto se mueve un luchador, en unidades del juego
}

bool is_cut(const Snapshot &a, const Snapshot &b) {
    if (!a.valid || !b.valid || a.combat != b.combat || a.camera != b.camera || a.camera_mode != b.camera_mode) return true;
    const Parts p = split(a.view), q = split(b.view);
    if (angle_between(p.turn, q.turn) > kMostTurn) return true;
    float reach = 0;
    for (int i = 0; i < 2; ++i) {
        const Fighter &f = a.fighters[i], &g = b.fighters[i];
        if (f.address != g.address || f.character != g.character) return true;
        if (!f.address) continue;
        if (length(row(g.world, 3) - row(f.world, 3)) > kMostWalk) return true;
        reach = std::max(reach, length(row(g.world, 3) - b.eye));
    }
    return length(b.eye - a.eye) > kMostMove * std::max(reach, 1.0f);
}

Snapshot blend(const Snapshot &a, const Snapshot &b, float t) {
    if (t >= 1) return b;
    Snapshot out = b;
    out.view = blend_view(a.view, b.view, t);
    out.eye = lerp(a.eye, b.eye, t);
    out.half_fov = lerp(a.half_fov, b.half_fov, t);
    for (int i = 0; i < 4; ++i)
        for (int j = 0; j < 4; ++j) out.projection[i][j] = lerp(a.projection[i][j], b.projection[i][j], t);
    for (int i = 0; i < 2; ++i) {
        out.fighters[i].position = lerp(a.fighters[i].position, b.fighters[i].position, t);
        out.fighters[i].world = blend(a.fighters[i].world, b.fighters[i].world, t);
    }
    return out;
}

void Timeline::push(const Snapshot &s, double now) {
    const std::lock_guard guard(lock_);
    ++stats_.pushed;
    if (s == current_) return;  // el juego no actualizó en este cuadro
    const double step = now - since_;
    joined_ = step > 0 && !is_cut(current_, s);
    if (s.valid && current_.valid && !joined_) ++stats_.cuts;
    // Después de una quietud el intervalo es largo, pero el movimiento que empieza dura lo que un paso normal.
    if (step <= kLongestStep) step_ = step;
    stats_.step = step_;
    previous_ = current_;
    current_ = s;
    since_ = now;
    ++stats_.updates;
}

Frame Timeline::at(double now) const {
    const std::lock_guard guard(lock_);
    Frame f;
    f.valid = current_.valid;
    if (!f.valid) return f;
    f.alpha = joined_ && step_ > 0 ? static_cast<float>(std::clamp((now - since_) / step_, 0.0, 1.0)) : 1.0f;
    f.moving = f.alpha < 1;
    f.state = blend(previous_, current_, f.alpha);
    return f;
}

Stats Timeline::stats() const {
    const std::lock_guard guard(lock_);
    return stats_;
}

}
