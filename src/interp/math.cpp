#include "math.hpp"

#include <algorithm>

namespace interp {

Quat normalize(Quat q) {
    const float n = std::sqrt(dot(q, q));
    return n > 0 ? Quat{q.w / n, q.x / n, q.y / n, q.z / n} : Quat{};
}

// Vectores fila: la matriz es la traspuesta de la habitual, así que los signos de x, y, z van al revés que en los libros.
Quat to_quat(const Mat4 &m) {
    const float trace = m[0][0] + m[1][1] + m[2][2];
    Quat q;
    if (trace > 0) {
        const float s = std::sqrt(trace + 1) * 2;
        q = {s / 4, (m[1][2] - m[2][1]) / s, (m[2][0] - m[0][2]) / s, (m[0][1] - m[1][0]) / s};
    } else if (m[0][0] > m[1][1] && m[0][0] > m[2][2]) {
        const float s = std::sqrt(1 + m[0][0] - m[1][1] - m[2][2]) * 2;
        q = {(m[1][2] - m[2][1]) / s, s / 4, (m[0][1] + m[1][0]) / s, (m[2][0] + m[0][2]) / s};
    } else if (m[1][1] > m[2][2]) {
        const float s = std::sqrt(1 + m[1][1] - m[0][0] - m[2][2]) * 2;
        q = {(m[2][0] - m[0][2]) / s, (m[0][1] + m[1][0]) / s, s / 4, (m[1][2] + m[2][1]) / s};
    } else {
        const float s = std::sqrt(1 + m[2][2] - m[0][0] - m[1][1]) * 2;
        q = {(m[0][1] - m[1][0]) / s, (m[2][0] + m[0][2]) / s, (m[1][2] + m[2][1]) / s, s / 4};
    }
    return normalize(q);
}

Mat4 to_matrix(Quat q) {
    const auto [w, x, y, z] = q;
    return {{{1 - 2 * (y * y + z * z), 2 * (x * y + w * z), 2 * (x * z - w * y), 0},
             {2 * (x * y - w * z), 1 - 2 * (x * x + z * z), 2 * (y * z + w * x), 0},
             {2 * (x * z + w * y), 2 * (y * z - w * x), 1 - 2 * (x * x + y * y), 0},
             {0, 0, 0, 1}}};
}

Quat slerp(Quat a, Quat b, float t) {
    float d = dot(a, b);
    if (d < 0) b = {-b.w, -b.x, -b.y, -b.z}, d = -d;
    float wa = 1 - t, wb = t;
    if (d < 0.9995f) {  // más cerca que eso, la lineal normalizada da lo mismo y no divide por casi cero
        const float angle = std::acos(d), s = std::sin(angle);
        wa = std::sin((1 - t) * angle) / s, wb = std::sin(t * angle) / s;
    }
    return normalize({wa * a.w + wb * b.w, wa * a.x + wb * b.x, wa * a.y + wb * b.y, wa * a.z + wb * b.z});
}

float angle_between(Quat a, Quat b) { return 2 * std::acos(std::min(1.0f, std::fabs(dot(a, b)))); }

Parts split(const Mat4 &m) {
    Parts p;
    for (const auto &r : m)
        for (const float v : r)
            if (!std::isfinite(v)) return p;
    p.move = row(m, 3);
    p.scale = {length(row(m, 0)), length(row(m, 1)), length(row(m, 2))};
    if (p.scale.x < 1e-6f || p.scale.y < 1e-6f || p.scale.z < 1e-6f) return p;
    Mat4 r = kIdentity;
    set_row(r, 0, row(m, 0) * (1 / p.scale.x));
    set_row(r, 1, row(m, 1) * (1 / p.scale.y));
    set_row(r, 2, row(m, 2) * (1 / p.scale.z));
    if (dot(cross(row(r, 0), row(r, 1)), row(r, 2)) < 0) {  // espejada: el signo va a un eje de la escala
        p.scale.x = -p.scale.x;
        set_row(r, 0, row(r, 0) * -1);
    }
    const float skew = std::max({std::fabs(dot(row(r, 0), row(r, 1))), std::fabs(dot(row(r, 0), row(r, 2))), std::fabs(dot(row(r, 1), row(r, 2)))});
    if (skew > 0.01f) return p;
    p.turn = to_quat(r);
    p.ok = true;
    return p;
}

Mat4 join(const Parts &p) {
    Mat4 m = to_matrix(p.turn);
    set_row(m, 0, row(m, 0) * p.scale.x);
    set_row(m, 1, row(m, 1) * p.scale.y);
    set_row(m, 2, row(m, 2) * p.scale.z);
    set_row(m, 3, p.move);
    return m;
}

Mat4 blend(const Mat4 &a, const Mat4 &b, float t) {
    if (t <= 0) return a;
    if (t >= 1) return b;
    const Parts p = split(a), q = split(b);
    if (!p.ok || !q.ok) return b;
    return join({true, lerp(p.move, q.move, t), lerp(p.scale, q.scale, t), slerp(p.turn, q.turn, t)});
}

Mat4 invert_rigid(const Mat4 &m) {
    Mat4 out = kIdentity;
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j) out[i][j] = m[j][i];
    const Vec3 move = row(m, 3);
    for (int j = 0; j < 3; ++j) out[3][j] = -dot(move, row(m, j));
    return out;
}

Mat4 blend_view(const Mat4 &a, const Mat4 &b, float t) {
    if (t <= 0) return a;
    if (t >= 1) return b;
    // Los reflejos de una vista no cambian entre dos cuadros: se separan en la escala y la cámara queda como una rotación pura.
    const Parts p = split(a), q = split(b);
    if (!p.ok || !q.ok) return b;
    const Mat4 from = invert_rigid(a), to = invert_rigid(b);
    Mat4 view = join({true, {}, lerp(p.scale, q.scale, t), slerp(p.turn, q.turn, t)});
    const Vec3 eye = lerp(row(from, 3), row(to, 3), t);
    set_row(view, 3, {});
    const Vec3 moved = transform(eye, view);
    set_row(view, 3, moved * -1);
    return view;
}

}
