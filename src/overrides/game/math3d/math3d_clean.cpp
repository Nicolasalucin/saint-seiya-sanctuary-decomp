// Version limpia de funciones del modulo math3d (ver la explicacion en overrides_clean.cpp). Se incluye desde
// overrides_clean.cpp dentro de su espacio de nombres; usa sus ayudantes y los de los modulos incluidos antes.
// Sin evidencia de que es cada objeto, los nombres dicen lo que hace la funcion y la direccion queda como FUN_xxxxxxxx.

namespace clean {

// FUN_001474F0: escribe el vector (0, 0, 0, 1.0) en a0 (v1 queda con 1.0 en bits) y devuelve a0. Confianza: alta.
bool set_unit_w(Cpu &c) {
    constexpr std::uint32_t kOne = 0x3F800000u;
    const std::uint32_t out = argument(c, 0);
    st32(out, 0u);
    li(c, v1, kOne);
    st32(out + 4u, 0u);
    st32(out + 8u, 0u);
    cost(c, 7);
    st32(out + 12u, kOne);
    return return_self(c);
}

// FUN_003227F0: copia el vec3 de a1 a la diagonal de la matriz 4x4 a0 (+0, +20, +40; f0 queda con z). Devuelve a0.
// Confianza: alta.
bool set_diagonal_from_vec3_003227F0(Cpu &c) {
    const std::uint32_t matrix = argument(c, 0);
    const std::uint32_t from = argument(c, 1);
    const std::uint32_t x = ld32(from), y = ld32(from + 4u);
    c.f[0] = ld32(from + 8u);
    st32(matrix, x);
    st32(matrix + 20u, y);
    cost(c, 8);
    st32(matrix + 40u, c.f[0]);
    return return_self(c);
}

// FUN_00323FA0: constructor; 0 en +0, 4 en +4 (queda en v1) y vtable 0x4CC6B0 en +8. Devuelve a0. Confianza: alta.
bool construct_4cc6b0(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    li(c, v1, 4);
    st32(object, 0u);
    st32(object + 8u, 0x004CC6B0u);
    cost(c, 8);
    st32(object + 4u, 4u);
    return return_self(c);
}

// FUN_00322CB0: escribe el vec4 de a1 en la columna a2 de la matriz 4x4 a0 (filas de 16 bytes; v1 queda con la
// direccion de la columna y f0 con el cuarto valor). Confianza: alta.
bool set_matrix_column_00322CB0(Cpu &c) {
    const std::uint32_t from = argument(c, 1);
    set32(c.r[v1], argument(c, 0) + (argument(c, 2) << 2));
    const std::uint32_t column = c.r[v1].w[0];
    const std::uint32_t x = ld32(from), y = ld32(from + 4u), z = ld32(from + 8u);
    c.f[0] = ld32(from + 12u);
    st32(column, x);
    st32(column + 16u, y);
    st32(column + 32u, z);
    cost(c, 11);
    st32(column + 48u, c.f[0]);
    return return_nothing(c);
}

// FUN_00322D30: llena la matriz 4x4 a0 con f12..f19 (primeras ocho) y los ocho decimales pasados en la pila (sp+0,
// +8, ..., +56); f0 queda con el ultimo. Devuelve a0. Confianza: alta.
bool set_matrix_16(Cpu &c) {
    const std::uint32_t matrix = argument(c, 0);
    const std::uint32_t stack = c.r[sp].w[0];
    std::uint32_t rest[8];
    for (std::uint32_t i = 0; i < 8u; ++i) rest[i] = ld32(stack + 8u * i);
    c.f[0] = rest[7];
    for (std::uint32_t i = 0; i < 8u; ++i) st32(matrix + 4u * i, c.f[12 + i]);
    for (std::uint32_t i = 0; i < 8u; ++i) st32(matrix + 32u + 4u * i, rest[i]);
    cost(c, 26);
    return return_self(c);
}

// FUN_0015ECB0: interpolacion lineal de vec4: a0 = a1 + f12 * (a2 - a1), con add.s al acumulador, sub.s y madd.s en el
// orden del original (w, z, y, x; el acumulador queda con 0 + a1.x y f0 con x). Lee todo antes de escribir.
// Confianza: alta.
bool lerp_vec4_0015ECB0(Cpu &c) {
    const std::uint32_t out = argument(c, 0), from = argument(c, 1), to = argument(c, 2);
    const std::uint32_t t = c.f[12];
    std::uint32_t result[4];
    for (int i = 3; i >= 0; --i) {
        const std::uint32_t a = ld32(from + 4u * i), b = ld32(to + 4u * i);
        std::uint32_t difference;
        if (i == 3 || i == 1) {
            c.facc = fp::ee::add(c.fcr31, 0u, a);
            difference = fp::ee::sub(c.fcr31, b, a);
        } else {
            difference = fp::ee::sub(c.fcr31, b, a);
            c.facc = fp::ee::add(c.fcr31, 0u, a);
        }
        result[i] = fp::ee::madd(c.fcr31, c.facc, t, difference);
    }
    c.f[0] = result[0];
    for (std::uint32_t i = 0; i < 4u; ++i) st32(out + 4u * i, result[i]);
    cost(c, 26);
    return return_nothing(c);
}

}  // namespace clean
