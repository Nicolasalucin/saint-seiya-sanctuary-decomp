// Vectores, cuaterniones y matrices para la interpolación. Convención del juego: vectores fila y traslación en la última fila (m[3]).
// Esto solo produce imágenes: no reemplaza a la aritmética de la consola ni vuelve a la memoria del juego.
#pragma once

#include <array>
#include <cmath>

namespace interp {

struct Vec3 {
    float x = 0, y = 0, z = 0;
    friend Vec3 operator+(Vec3 a, Vec3 b) { return {a.x + b.x, a.y + b.y, a.z + b.z}; }
    friend Vec3 operator-(Vec3 a, Vec3 b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }
    friend Vec3 operator*(Vec3 a, float s) { return {a.x * s, a.y * s, a.z * s}; }
    friend bool operator==(const Vec3 &, const Vec3 &) = default;
};
inline float dot(Vec3 a, Vec3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline Vec3 cross(Vec3 a, Vec3 b) { return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x}; }
inline float length(Vec3 a) { return std::sqrt(dot(a, a)); }
// Exacto en los dos extremos: con t = 1 da b, sin error de redondeo.
inline float lerp(float a, float b, float t) { return t >= 1 ? b : a + (b - a) * t; }
inline Vec3 lerp(Vec3 a, Vec3 b, float t) { return {lerp(a.x, b.x, t), lerp(a.y, b.y, t), lerp(a.z, b.z, t)}; }

using Mat4 = std::array<std::array<float, 4>, 4>;
inline constexpr Mat4 kIdentity{{{1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0}, {0, 0, 0, 1}}};

inline Mat4 multiply(const Mat4 &a, const Mat4 &b) {
    Mat4 out{};
    for (int i = 0; i < 4; ++i)
        for (int j = 0; j < 4; ++j)
            for (int k = 0; k < 4; ++k) out[i][j] += a[i][k] * b[k][j];
    return out;
}
inline Vec3 row(const Mat4 &m, int i) { return {m[i][0], m[i][1], m[i][2]}; }
inline void set_row(Mat4 &m, int i, Vec3 v) { m[i][0] = v.x, m[i][1] = v.y, m[i][2] = v.z; }
inline Vec3 transform(Vec3 p, const Mat4 &m) { return row(m, 0) * p.x + row(m, 1) * p.y + row(m, 2) * p.z + row(m, 3); }

struct Quat {
    float w = 1, x = 0, y = 0, z = 0;
};
inline float dot(Quat a, Quat b) { return a.w * b.w + a.x * b.x + a.y * b.y + a.z * b.z; }
Quat normalize(Quat q);
Quat to_quat(const Mat4 &rotation);  // filas ortonormales, determinante 1
Mat4 to_matrix(Quat q);
Quat slerp(Quat a, Quat b, float t);  // por el camino corto
float angle_between(Quat a, Quat b);  // radianes, 0 a pi

// Una matriz afín partida en traslación, giro y escala por eje. ok = false si no se puede (eje nulo, ejes no perpendiculares, NaN).
struct Parts {
    bool ok = false;
    Vec3 move, scale;
    Quat turn;
};
Parts split(const Mat4 &m);
Mat4 join(const Parts &p);

// Interpola dos matrices afines: traslación y escala lineales, giro esférico. Si alguna no se puede partir, devuelve b.
// Con t <= 0 devuelve a y con t >= 1 devuelve b, tal cual (los bits del juego).
Mat4 blend(const Mat4 &a, const Mat4 &b, float t);
// Lo mismo para una vista (mundo -> cámara): interpola la cámara en el mundo, no la matriz, para que el ojo vaya en línea recta.
Mat4 blend_view(const Mat4 &a, const Mat4 &b, float t);
Mat4 invert_rigid(const Mat4 &m);

}
