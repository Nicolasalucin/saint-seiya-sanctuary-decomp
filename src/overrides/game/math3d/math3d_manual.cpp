// Modulo math3d: funciones a mano. Lo incluye overrides_manual.cpp; rango de direcciones y evidencia en config/modules.csv.

// ---- bloque 3: matrices, listas de vectores y paquetes ---------------------------------------------------------------

// Copia 64 bytes (cuatro filas) de from a to pasando por v1.
void copy_rows_via_v1(Cpu &c, Mat4 from, Mat4 to) {
    for (unsigned i = 0; i < 4; ++i) {
        ld128(from.row(i).at & ~15u, c.r[v1]);
        st128(to.row(i).at & ~15u, c.r[v1]);
    }
}

// FUN_001FD0E0: *out = *src con la fila 3 cambiada por (0, 0, 0, 1) (a0 = out, a1 = src, Mat4): arma la copia en la pila,
// deja out en identidad (FUN_00322CE0) y copia encima. La fila 3 es la traslacion (la usa mat4_invert_rigid en +48..+56).
// Evidencia: traduccion de 0x1FD0E0. Confianza: media.
bool mat4_copy_without_translation(Cpu &c, std::uint32_t depth) {
    enter(c, 128, 32);
    save(c, s1, 16);
    save(c, s0, 0);
    move(c, s1, a0);
    move(c, s0, a1);
    c.budget -= 8;
    li(c, a0, reg(c, sp) + 64u);
    CALL(0x00322CE0u, 0x001FD100u);
    const Mat4 src{reg(c, s0)}, temp{reg(c, sp) + 64u};
    li(c, v0, 0x3F800000u);
    st32(reg(c, sp) + 48u, 0u);
    st32(reg(c, sp) + 52u, 0u);
    li(c, t0, temp.at);
    ld128(src.row(3).at & ~15u, c.r[v1]);
    move(c, a0, s1);
    ld128(src.row(0).at & ~15u, c.r[a3]);
    ld128(src.row(1).at & ~15u, c.r[a2]);
    ld128(src.row(2).at & ~15u, c.r[a1]);
    st32(reg(c, sp) + 60u, reg(c, v0));
    st32(reg(c, sp) + 56u, 0u);
    ld128((reg(c, sp) + 48u) & ~15u, c.r[v0]);
    st128(temp.row(3).at & ~15u, c.r[v1]);
    st128(temp.row(0).at & ~15u, c.r[a3]);
    st128(temp.row(1).at & ~15u, c.r[a2]);
    st128(temp.row(2).at & ~15u, c.r[a1]);
    c.budget -= 18;
    st128((reg(c, sp) + 112u) & ~15u, c.r[v0]);  // fila 3 = (0, 0, 0, 1)
    CALL(0x00322CE0u, 0x001FD148u);
    li(c, a0, temp.at);
    copy_rows_via_v1(c, temp, Mat4{reg(c, s1)});
    restore_ra(c, 32);
    restore(c, s1, 16);
    restore(c, s0, 0);
    c.budget -= 14;
    return leave(c, 128);
}

// FUN_00137D00 y FUN_0019EE40: m = R x m  (a0 = Mat4 m, a1 = puntero a un float: el angulo). Arma una identidad en la pila,
// pasa el angulo en f12 a la funcion que construye la rotacion (rotation_matrix_about_y_00322BF0 en la primera,
// rotation_matrix_about_x_00322C50 en la segunda; F-0153), multiplica (mat4_multiply_00322740: pila = R x m) y copia el
// resultado a m. Evidencia: traduccion y lectura de las dos rotaciones. Confianza: alta.
bool mat4_pre_rotate(Cpu &c, std::uint32_t depth, std::uint32_t rotation_builder, const std::uint32_t (&backs)[4]) {
    enter(c, 240, 32);
    save(c, s1, 16);
    save(c, s0, 0);
    move(c, s1, a1);
    move(c, s0, a0);
    c.budget -= 8;
    li(c, a0, reg(c, sp) + 48u);
    CALL(0x00322CE0u, backs[0]);
    c.f[12] = ld32(reg(c, s1));
    c.budget -= 3;
    li(c, a0, reg(c, sp) + 48u);
    CALL(rotation_builder, backs[1]);
    move(c, a1, v0);
    li(c, a0, reg(c, sp) + 112u);
    c.budget -= 4;
    move(c, a2, s0);
    CALL(0x00322740u, backs[2]);
    c.budget -= 2;
    li(c, a0, reg(c, sp) + 176u);
    CALL(0x00322CE0u, backs[3]);
    const Mat4 product{reg(c, sp) + 112u}, scratch{reg(c, sp) + 176u}, m{reg(c, s0)};
    li(c, v1, product.at);
    li(c, a3, scratch.at);
    ld128(product.row(0).at & ~15u, c.r[a2]);
    move(c, v0, s0);
    ld128(product.row(1).at & ~15u, c.r[a1]);
    ld128(product.row(2).at & ~15u, c.r[a0]);
    st128(scratch.row(0).at & ~15u, c.r[a2]);
    st128(scratch.row(1).at & ~15u, c.r[a1]);
    ld128(product.row(3).at & ~15u, c.r[v1]);
    st128(scratch.row(2).at & ~15u, c.r[a0]);
    st128(scratch.row(3).at & ~15u, c.r[v1]);
    copy_rows_via_v1(c, scratch, m);
    restore_ra(c, 32);
    restore(c, s1, 16);
    restore(c, s0, 0);
    c.budget -= 24;
    return leave(c, 240);
}

bool mat4_pre_rotate_a(Cpu &c, std::uint32_t depth) {
    static constexpr std::uint32_t backs[4] = {0x00137D20u, 0x00137D2Cu, 0x00137D3Cu, 0x00137D44u};
    return mat4_pre_rotate(c, depth, 0x00322BF0u, backs);
}

// FUN_00137BF0: igual sobre el eje z (rotation_matrix_about_z_00322B90).
bool mat4_pre_rotate_c(Cpu &c, std::uint32_t depth) {
    static constexpr std::uint32_t backs[4] = {0x00137C10u, 0x00137C1Cu, 0x00137C2Cu, 0x00137C34u};
    return mat4_pre_rotate(c, depth, 0x00322B90u, backs);
}

bool mat4_pre_rotate_b(Cpu &c, std::uint32_t depth) {
    static constexpr std::uint32_t backs[4] = {0x0019EE60u, 0x0019EE6Cu, 0x0019EE7Cu, 0x0019EE84u};
    return mat4_pre_rotate(c, depth, 0x00322C50u, backs);
}

// FUN_001FD7B0: *out = Mat4 que esta 64 bytes despues de lo que devuelve FUN_0014F060(obj + 192, u16 en obj + 1056)
// (a0 = out, a1 = obj); deja out en identidad antes de copiar. Evidencia: traduccion. Confianza: baja.
bool mat4_from_table_entry_impl(Cpu &c, std::uint32_t depth, std::uint32_t index_offset, std::uint32_t back1, std::uint32_t back2) {
    enter(c, 48, 32);
    save(c, s1, 16);
    move(c, s1, a0);
    li(c, a0, reg(c, a1) + 192u);
    c.r[a1].d[0] = ld16(reg(c, a1) + index_offset);
    c.budget -= 8;
    save(c, s0, 0);
    CALL(0x0014F060u, back1);
    move(c, s0, v0);
    c.budget -= 3;
    move(c, a0, s1);
    CALL(0x00322CE0u, back2);
    const Mat4 entry{reg(c, s0) + 64u}, out{reg(c, s1)};
    copy_rows_via_v1(c, entry, out);
    restore_ra(c, 32);
    restore(c, s1, 16);
    restore(c, s0, 0);
    c.budget -= 13;
    return leave(c, 48);
}

bool mat4_from_table_entry(Cpu &c, std::uint32_t depth) { return mat4_from_table_entry_impl(c, depth, 1056, 0x001FD7D0u, 0x001FD7DCu); }

// FUN_00292800: igual con el indice u16 en +1772.
bool mat4_from_table_entry_b(Cpu &c, std::uint32_t depth) { return mat4_from_table_entry_impl(c, depth, 1772, 0x00292820u, 0x0029282Cu); }

// FUN_00155710: m = M x m, con M armada por FUN_003229D0(sp+176, a1) (a0 = Mat4 m, a1 = parametros). Deja una identidad en
// la pila antes (dos veces, como el original), multiplica con mat4_multiply_00322740 y copia el resultado a m. Confianza: baja.
bool mat4_pre_multiply_by_built(Cpu &c, std::uint32_t depth) {
    enter(c, 240, 32);
    save(c, s1, 16);
    save(c, s0, 0);
    move(c, s1, a1);
    move(c, s0, a0);
    c.budget -= 8;
    li(c, a0, reg(c, sp) + 176u);
    CALL(0x00322CE0u, 0x00155730u);
    c.budget -= 2;
    li(c, a0, reg(c, sp) + 176u);
    CALL(0x00322CE0u, 0x00155738u);
    move(c, a1, s1);
    c.budget -= 3;
    li(c, a0, reg(c, sp) + 176u);
    CALL(0x003229D0u, 0x00155744u);
    li(c, a0, reg(c, sp) + 48u);
    li(c, a1, reg(c, sp) + 176u);
    c.budget -= 4;
    move(c, a2, s0);
    CALL(0x00322740u, 0x00155754u);
    c.budget -= 2;
    li(c, a0, reg(c, sp) + 112u);
    CALL(0x00322CE0u, 0x0015575Cu);
    const Mat4 product{reg(c, sp) + 48u}, scratch{reg(c, sp) + 112u}, m{reg(c, s0)};
    li(c, v1, product.at);
    li(c, a3, scratch.at);
    ld128(product.row(0).at & ~15u, c.r[a2]);
    move(c, v0, s0);
    ld128(product.row(1).at & ~15u, c.r[a1]);
    ld128(product.row(2).at & ~15u, c.r[a0]);
    st128(scratch.row(0).at & ~15u, c.r[a2]);
    st128(scratch.row(1).at & ~15u, c.r[a1]);
    ld128(product.row(3).at & ~15u, c.r[v1]);
    st128(scratch.row(2).at & ~15u, c.r[a0]);
    st128(scratch.row(3).at & ~15u, c.r[v1]);
    copy_rows_via_v1(c, scratch, m);
    restore_ra(c, 32);
    restore(c, s1, 16);
    restore(c, s0, 0);
    c.budget -= 24;
    return leave(c, 240);
}

// FUN_00137CA0: *dst = *src (Mat4) y devuelve dst  (a0 = dst, a1 = src). Primero deja dst en identidad (FUN_00322CE0) y despues
// lo pisa con las cuatro filas de src, pasando por a2, a1, a0 y v1.
// Evidencia: traduccion de 0x137CA0. Confianza: media.
bool mat4_copy_impl(Cpu &c, std::uint32_t depth, std::uint32_t back) {
    enter(c, 48, 32);
    save(c, s1, 16);
    save(c, s0, 0);
    move(c, s1, a0);
    c.budget -= 7;
    move(c, s0, a1);
    CALL(0x00322CE0u, back);
    const Mat4 src{reg(c, s0)}, dst{reg(c, s1)};
    ld128(src.row(0).at & ~15u, c.r[a2]);
    move(c, v0, s1);
    ld128(src.row(1).at & ~15u, c.r[a1]);
    ld128(src.row(2).at & ~15u, c.r[a0]);
    ld128(src.row(3).at & ~15u, c.r[v1]);
    st128(dst.row(0).at & ~15u, c.r[a2]);
    st128(dst.row(1).at & ~15u, c.r[a1]);
    st128(dst.row(2).at & ~15u, c.r[a0]);
    st128(dst.row(3).at & ~15u, c.r[v1]);
    restore_ra(c, 32);
    restore(c, s1, 16);
    restore(c, s0, 0);
    c.budget -= 14;
    return leave(c, 48);
}

bool mat4_copy_00137CA0(Cpu &c, std::uint32_t depth) { return mat4_copy_impl(c, depth, 0x00137CBCu); }

// FUN_00159950: copia de mat4_copy_00137CA0 con otro retorno.
bool mat4_copy_b_00159950(Cpu &c, std::uint32_t depth) { return mat4_copy_impl(c, depth, 0x0015996Cu); }

// FUN_00137DB0: *m = identidad (a0 = Mat4). La primera vez arma en la pila 16 floats (1 en la diagonal) y llama a
// FUN_00322D30 con ellos para llenar la matriz global de 0x408FF0, y pone en 1 el byte de gp - 29164; despues copia esa
// matriz global a *m (tras dejar *m en identidad con FUN_00322CE0). Evidencia: traduccion de 0x137DB0. Confianza: baja
// (que 0x408FF0 sea la identidad se deduce de los argumentos, no se miro su contenido).
bool mat4_set_identity_cached(Cpu &c, std::uint32_t depth) {
    constexpr std::uint32_t kGlobal = 0x00410000u - 30736u;
    li(c, sp, reg(c, sp) - 96u);
    st64(reg(c, sp) + 80u, c.r[ra].d[0]);
    save(c, s0, 64);
    c.r[v0].sd[0] = static_cast<std::int8_t>(ld8(reg(c, gp) - 29164u));
    c.budget -= 6;
    move(c, s0, a0);
    bool copy_now = c.r[v0].d[0] != 0ull;
    for (;;) {
        if (!copy_now) {
            st32(reg(c, sp), 0u);
            c.f[13] = 0u;
            li(c, v0, 0x3F800000u);
            st32(reg(c, sp) + 8u, 0u);
            st32(reg(c, sp) + 16u, reg(c, v0));
            c.f[12] = c.r[v0].w[0];
            st32(reg(c, sp) + 24u, 0u);
            li(c, a0, 0x00410000u);
            st32(reg(c, sp) + 32u, 0u);
            li(c, a0, reg(c, a0) - 30736u);
            st32(reg(c, sp) + 40u, 0u);
            c.f[14] = c.f[13];
            st32(reg(c, sp) + 48u, 0u);
            c.f[15] = c.f[13];
            c.f[16] = c.f[13];
            st32(reg(c, sp) + 56u, reg(c, v0));
            c.f[17] = c.f[12];
            c.f[18] = c.f[13];
            c.budget -= 20;
            c.f[19] = c.f[13];
            CALL(0x00322D30u, 0x00137E4Cu);
            li(c, v0, 1u);
            c.budget -= 3;
            st8(reg(c, gp) - 29164u, static_cast<std::uint8_t>(reg(c, v0)));
            if (c.budget < 0 && preempt(c)) {
                c.pc = 0x00137DC8u | kUnwind;
                return true;
            }
        }
        c.budget -= 2;
        move(c, a0, s0);
        CALL(0x00322CE0u, 0x00137DD0u);
        li(c, a0, kGlobal);
        const Mat4 global{kGlobal}, m{reg(c, s0)};
        for (unsigned i = 0; i < 3; ++i) {
            ld128(global.row(i).at & ~15u, c.r[v1]);
            st128(m.row(i).at & ~15u, c.r[v1]);
        }
        ld128(global.row(3).at & ~15u, c.r[v1]);
        c.budget -= 11;
        st128(m.row(3).at & ~15u, c.r[v1]);
        break;
    }
    restore_ra(c, 80);
    restore(c, s0, 64);
    c.budget -= 4;
    return leave(c, 96);
}

// FUN_001453D0: copia *(a2 + 48) a sp + 16 y *(a1 + 48) a sp + 32 (los st32 previos de ceros y 1.0 los pisan los st128) y
// llama a FUN_00145AE0(a0, sp + 32, sp + 16). Confianza: baja.
bool call_with_two_stack_vec4s(Cpu &c, std::uint32_t depth) {
    li(c, sp, reg(c, sp) - 48u);
    const std::uint32_t t = reg(c, sp);
    ld128((reg(c, a2) + 48u) & ~15u, c.r[v1]);
    st64(t, c.r[ra].d[0]);
    li(c, v0, 0x3F800000u);
    st32(t + 28u, reg(c, v0));
    st32(t + 44u, reg(c, v0));
    ld128((reg(c, a1) + 48u) & ~15u, c.r[v0]);
    st32(t + 16u, 0u);
    st32(t + 20u, 0u);
    li(c, a2, t + 16u);
    st32(t + 24u, 0u);
    st32(t + 32u, 0u);
    st32(t + 36u, 0u);
    st32(t + 40u, 0u);
    li(c, a1, t + 32u);
    st128((t + 16u) & ~15u, c.r[v1]);
    c.budget -= 18;
    st128((t + 32u) & ~15u, c.r[v0]);
    CALL(0x00145AE0u, 0x00145418u);
    restore_ra(c, 0);
    c.budget -= 3;
    return leave(c, 48);
}

// FUN_00145430: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 145AE0. Evidencia: traduccion. Confianza: baja.
bool vec_func_00145430(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 32u); sp0 = reg(c, sp);
    c.r[v0].sd[0] = sx(0x3F800000u);
    st64((sp0), c.r[ra].d[0]);
    st32((sp0 + 28u), reg(c, v0));
    ld128((reg(c, a1) + 48u) & ~15u, c.r[v0]);
    st32((sp0 + 16u), 0u);
    st32((sp0 + 20u), 0u);
    st32((sp0 + 24u), 0u);
    st128((sp0 + 16u) & ~15u, c.r[v0]);
    c.budget -= 11;
    li(c, a1, sp0 + 16u); CALL(0x00145AE0u, 0x0014545Cu);
    c.r[ra].d[0] = ld64((sp0));
    c.budget -= 3;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 32u);  c.pc = to; return true; }
}

// FUN_00145470: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 137CA0, 145500, 145530, 3239D0. Evidencia: traduccion. Confianza: baja.
bool vec_func_00145470(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 192u); sp0 = reg(c, sp);
    c.r[v0].sd[0] = sx(0x3F800000u);
    st64((sp0 + 16u), c.r[ra].d[0]);
    st128((sp0) & ~15u, c.r[s0]);
    c.r[s0].d[0] = c.r[a0].d[0] + 0ull;
    st32((sp0 + 184u), reg(c, v0));
    li(c, a0, sp0 + 32u);
    st32((sp0 + 188u), reg(c, v0));
    st32((sp0 + 176u), 0u);
    c.budget -= 11;
    st32((sp0 + 180u), 0u); CALL(0x00137CA0u, 0x0014549Cu);
    c.budget -= 2;
    li(c, a0, sp0 + 32u); CALL(0x00145530u, 0x001454A4u);
    c.budget -= 2;
    c.r[a0].d[0] = c.r[v0].d[0] + 0ull; CALL(0x00145500u, 0x001454ACu);
    li(c, a0, sp0 + 112u);
    c.budget -= 3;
    li(c, a1, sp0 + 32u); CALL(0x00137CA0u, 0x001454B8u);
    li(c, a0, sp0 + 96u);
    li(c, a1, sp0 + 176u);
    c.budget -= 4;
    li(c, a2, sp0 + 112u); CALL(0x003239D0u, 0x001454C8u);
    ld128((sp0 + 96u) & ~15u, c.r[a0]);
    c.r[v1].sd[0] = sx(0x3F800000u);
    st128((sp0 + 176u) & ~15u, c.r[a0]);
    st32((reg(c, s0)), 0u);
    st32((reg(c, s0) + 4u), 0u);
    st32((reg(c, s0) + 8u), 0u);
    st32((reg(c, s0) + 12u), reg(c, v1));
    ld128((sp0 + 176u) & ~15u, c.r[v1]);
    st128((reg(c, s0)) & ~15u, c.r[v1]);
    c.r[ra].d[0] = ld64((sp0 + 16u));
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 13;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 192u);  c.pc = to; return true; }
}

// FUN_00145500: *out = (0, 0, 0, 1) y devuelve out  (a0 = out). Pasa por una Vec4 en la pila.
// Evidencia: traduccion de 0x145500. Confianza: media.
bool vec4_set_origin(Cpu &c, std::uint32_t) {
    li(c, sp, reg(c, sp) - 16u);
    li(c, v0, 0x3F800000u);
    st32(reg(c, sp) + 12u, reg(c, v0));
    st32(reg(c, sp), 0u);
    move(c, v0, a0);
    st32(reg(c, sp) + 4u, 0u);
    st32(reg(c, sp) + 8u, 0u);
    ld128(reg(c, sp) & ~15u, c.r[v1]);
    st128(reg(c, a0) & ~15u, c.r[v1]);
    c.budget -= 11;
    return leave(c, 16);
}

// FUN_00145540: arma con FUN_00145890 dos Mat4 de la pila (a partir de a1 y a2), las combina con FUN_00144E40 (f12 se conserva
// por f20) y FUN_001450F0 (mat4_from_quaternion, segun el nombre de ese override), pone *(a2 + 48) en la fila 3 y copia la
// Mat4 de la pila a a0 despues de FUN_00322CE0. Evidencia: traduccion. Confianza: baja.
bool mat4_build_from_two_params(Cpu &c, std::uint32_t depth) {
    enter(c, 272, 64);
    save(c, s2, 48);
    save(c, s1, 32);
    move(c, s2, a1);
    save(c, s0, 16);
    move(c, s1, a2);
    const std::uint32_t t = reg(c, sp);
    st32(t, c.f[20]);
    move(c, s0, a0);
    c.f[20] = c.f[12];
    c.budget -= 12;
    li(c, a0, t + 208u);
    CALL(0x00322CE0u, 0x00145570u);
    move(c, a1, s2);
    c.budget -= 3;
    li(c, a0, t + 192u);
    CALL(0x00145890u, 0x0014557Cu);
    li(c, a0, t + 176u);
    c.budget -= 3;
    move(c, a1, s1);
    CALL(0x00145890u, 0x00145588u);
    c.f[12] = c.f[20];
    li(c, a0, t + 160u);
    li(c, a1, t + 192u);
    c.budget -= 5;
    li(c, a2, t + 176u);
    CALL(0x00144E40u, 0x0014559Cu);
    li(c, a0, t + 96u);
    c.budget -= 3;
    li(c, a1, t + 160u);
    CALL(0x001450F0u, 0x001455A8u);
    ld128((reg(c, s1) + 48u) & ~15u, c.r[v0]);
    move(c, a0, s0);
    ld128((t + 96u) & ~15u, c.r[a2]);
    ld128((t + 112u) & ~15u, c.r[a1]);
    ld128((t + 128u) & ~15u, c.r[v1]);
    st128((t + 256u) & ~15u, c.r[v0]);
    st128((t + 208u) & ~15u, c.r[a2]);
    st128((t + 224u) & ~15u, c.r[a1]);
    c.budget -= 10;
    st128((t + 240u) & ~15u, c.r[v1]);
    CALL(0x00322CE0u, 0x001455D0u);
    li(c, a0, t + 208u);
    for (unsigned i = 0; i < 4; ++i) {
        ld128((reg(c, a0) + 16u * i) & ~15u, c.r[v1]);
        st128((reg(c, s0) + 16u * i) & ~15u, c.r[v1]);
    }
    restore_ra(c, 64);
    c.f[20] = ld32(t);
    restore(c, s2, 48);
    restore(c, s1, 32);
    restore(c, s0, 16);
    c.budget -= 16;
    return leave(c, 272);
}

// FUN_00145610: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 322CE0, 322D30, 323CF0, 323F00. Evidencia: traduccion. Confianza: baja.
bool vec_func_00145610(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 352u); sp0 = reg(c, sp);
    st64((sp0 + 128u), c.r[ra].d[0]);
    st128((sp0 + 112u) & ~15u, c.r[s3]);
    st128((sp0 + 96u) & ~15u, c.r[s2]);
    c.r[s3].d[0] = c.r[a2].d[0] + 0ull;
    st128((sp0 + 80u) & ~15u, c.r[s1]);
    c.r[s2].d[0] = c.r[a3].d[0] + 0ull;
    st128((sp0 + 64u) & ~15u, c.r[s0]);
    c.r[s1].d[0] = c.r[a0].d[0] + 0ull;
    c.budget -= 11;
    c.r[s0].d[0] = c.r[a1].d[0] + 0ull; CALL(0x00322CE0u, 0x0014563Cu);
    c.f[5] = ld32((reg(c, s3) + 8u));
    c.r[v0].sd[0] = sx(0x3F800000u);
    c.f[4] = ld32((reg(c, s0) + 8u));
    st32((sp0 + 348u), reg(c, v0));
    c.f[3] = ld32((reg(c, s3) + 4u));
    li(c, a0, sp0 + 336u);
    c.f[2] = ld32((reg(c, s0) + 4u));
    c.f[1] = ld32((reg(c, s3)));
    c.f[0] = ld32((reg(c, s0)));
    c.f[4] = fp::ee::sub(c.fcr31, c.f[5], c.f[4]);
    c.f[2] = fp::ee::sub(c.fcr31, c.f[3], c.f[2]);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
    st32((sp0 + 344u), c.f[4]);
    st32((sp0 + 340u), c.f[2]);
    c.budget -= 16;
    st32((sp0 + 336u), c.f[0]); CALL(0x00323F00u, 0x0014567Cu);
    c.f[0] = ld32((sp0 + 336u));
    c.f[13] = 0u;
    fpu_compare(c, fp::key(c.f[13]) == fp::key(c.f[0]));
    c.budget -= 6;
    if (!(!(c.fcr31 & kFpuCondition))) {
        c.f[0] = ld32((sp0 + 344u));
        fpu_compare(c, fp::key(c.f[13]) == fp::key(c.f[0]));
        c.budget -= 4;
        if (!(!(c.fcr31 & kFpuCondition))) {
            c.f[0] = ld32((sp0 + 340u));
            fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[13]));
            c.budget -= 4;
            if (!(c.fcr31 & kFpuCondition)) {
                c.r[v1].sd[0] = sx(0x3F800000u);
                c.r[v0].sd[0] = sx(0xBF800000u);
                st32((sp0), c.f[13]);
                li(c, a0, sp0 + 240u);
                st32((sp0 + 8u), reg(c, v1));
                c.f[12] = reg(c, v1);
                st32((sp0 + 16u), c.f[13]);
                st32((sp0 + 24u), c.f[13]);
                st32((sp0 + 32u), c.f[13]);
                st32((sp0 + 40u), c.f[13]);
                st32((sp0 + 48u), c.f[13]);
                c.f[18] = reg(c, v0);
                st32((sp0 + 56u), reg(c, v1));
                c.f[14] = c.f[13];
                c.f[15] = c.f[13];
                c.f[16] = c.f[13];
                c.f[17] = c.f[13];
                c.budget -= 20;
                c.f[19] = c.f[13]; CALL(0x00322D30u, 0x001457D4u);
                ld128((sp0 + 240u) & ~15u, c.r[v0]);
                st128((reg(c, s1)) & ~15u, c.r[v0]);
                ld128((sp0 + 256u) & ~15u, c.r[v0]);
                st128((reg(c, s1) + 16u) & ~15u, c.r[v0]);
                ld128((sp0 + 272u) & ~15u, c.r[v0]);
                st128((reg(c, s1) + 32u) & ~15u, c.r[v0]);
                ld128((sp0 + 288u) & ~15u, c.r[v0]);
                c.budget -= 9;
                st128((reg(c, s1) + 48u) & ~15u, c.r[v0]);
                if (c.budget < 0 && preempt(c)) { c.pc = 0x001456C8u | kUnwind; return true; }
            } else {
                fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[13]));
                c.budget -= 3;
                if ((c.fcr31 & kFpuCondition) != 0) {
                    st32((sp0), c.f[13]);
                    c.r[v0].sd[0] = sx(0xBF800000u);
                    st32((sp0 + 8u), reg(c, v0));
                    li(c, a0, sp0 + 176u);
                    st32((sp0 + 16u), c.f[13]);
                    c.r[v0].sd[0] = sx(0x3F800000u);
                    st32((sp0 + 24u), c.f[13]);
                    st32((sp0 + 32u), c.f[13]);
                    st32((sp0 + 40u), c.f[13]);
                    c.f[12] = reg(c, v0);
                    st32((sp0 + 48u), c.f[13]);
                    c.f[14] = c.f[13];
                    st32((sp0 + 56u), reg(c, v0));
                    c.f[15] = c.f[13];
                    c.f[16] = c.f[13];
                    c.f[17] = c.f[13];
                    c.f[19] = c.f[13];
                    c.budget -= 20;
                    c.f[18] = c.f[12]; CALL(0x00322D30u, 0x00145848u);
                    ld128((sp0 + 176u) & ~15u, c.r[v0]);
                    st128((reg(c, s1)) & ~15u, c.r[v0]);
                    ld128((sp0 + 192u) & ~15u, c.r[v0]);
                    st128((reg(c, s1) + 16u) & ~15u, c.r[v0]);
                    ld128((sp0 + 208u) & ~15u, c.r[v0]);
                    st128((reg(c, s1) + 32u) & ~15u, c.r[v0]);
                    ld128((sp0 + 224u) & ~15u, c.r[v0]);
                    c.budget -= 9;
                    st128((reg(c, s1) + 48u) & ~15u, c.r[v0]);
                    if (c.budget < 0 && preempt(c)) { c.pc = 0x001456C8u | kUnwind; return true; }
                } else {
                    c.budget -= 2;
                    c.r[a0].d[0] = c.r[s1].d[0] + 0ull; CALL(0x00322CE0u, 0x001456C8u);
                }
            }
            ld128((reg(c, s0)) & ~15u, c.r[v1]);
            c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
            c.budget -= 4;
            st128((reg(c, s1) + 48u) & ~15u, c.r[v1]);
            c.r[ra].d[0] = ld64((sp0 + 128u));
            ld128((sp0 + 112u) & ~15u, c.r[s3]);
            ld128((sp0 + 96u) & ~15u, c.r[s2]);
            ld128((sp0 + 80u) & ~15u, c.r[s1]);
            ld128((sp0 + 64u) & ~15u, c.r[s0]);
            c.budget -= 7;
            { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 352u);  c.pc = to; return true; }
        }
    }
    c.r[a2].d[0] = c.r[s2].d[0] + 0ull;
    li(c, a0, sp0 + 160u);
    c.budget -= 4;
    li(c, a1, sp0 + 336u); CALL(0x00323CF0u, 0x001456E8u);
    c.r[v0].sd[0] = sx(0x3F800000u);
    st32((sp0 + 320u), 0u);
    st32((sp0 + 332u), reg(c, v0));
    li(c, a0, sp0 + 320u);
    ld128((sp0 + 160u) & ~15u, c.r[v0]);
    st32((sp0 + 324u), 0u);
    st32((sp0 + 328u), 0u);
    c.budget -= 9;
    st128((sp0 + 320u) & ~15u, c.r[v0]); CALL(0x00323F00u, 0x0014570Cu);
    li(c, a0, sp0 + 144u);
    li(c, a1, sp0 + 336u);
    c.budget -= 4;
    li(c, a2, sp0 + 320u); CALL(0x00323CF0u, 0x0014571Cu);
    c.r[v0].sd[0] = sx(0x3F800000u);
    st32((sp0 + 304u), 0u);
    st32((sp0 + 316u), reg(c, v0));
    c.f[0] = ld32((sp0 + 320u));
    ld128((sp0 + 144u) & ~15u, c.r[v0]);
    st32((sp0 + 308u), 0u);
    st32((sp0 + 312u), 0u);
    st32((reg(c, s1)), c.f[0]);
    st128((sp0 + 304u) & ~15u, c.r[v0]);
    c.f[3] = ld32((sp0 + 324u));
    c.f[2] = ld32((sp0 + 304u));
    c.f[1] = ld32((sp0 + 308u));
    c.f[0] = ld32((sp0 + 312u));
    st32((reg(c, s1) + 4u), c.f[3]);
    c.f[3] = ld32((sp0 + 328u));
    st32((reg(c, s1) + 8u), c.f[3]);
    st32((reg(c, s1) + 16u), c.f[2]);
    st32((reg(c, s1) + 20u), c.f[1]);
    st32((reg(c, s1) + 24u), c.f[0]);
    c.f[0] = ld32((sp0 + 336u));
    st32((reg(c, s1) + 32u), c.f[0]);
    c.f[0] = ld32((sp0 + 340u));
    st32((reg(c, s1) + 36u), c.f[0]);
    c.f[0] = ld32((sp0 + 344u));
    c.budget -= 26;
    st32((reg(c, s1) + 40u), c.f[0]);
    if (c.budget < 0 && preempt(c)) { c.pc = 0x001456C8u | kUnwind; return true; }
    ld128((reg(c, s0)) & ~15u, c.r[v1]);
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 4;
    st128((reg(c, s1) + 48u) & ~15u, c.r[v1]);
    c.r[ra].d[0] = ld64((sp0 + 128u));
    ld128((sp0 + 112u) & ~15u, c.r[s3]);
    ld128((sp0 + 96u) & ~15u, c.r[s2]);
    ld128((sp0 + 80u) & ~15u, c.r[s1]);
    ld128((sp0 + 64u) & ~15u, c.r[s0]);
    c.budget -= 7;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 352u);  c.pc = to; return true; }
}

// FUN_00145890: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 323550, 323890. Evidencia: traduccion. Confianza: baja.
bool vec_func_00145890(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 96u); sp0 = reg(c, sp);
    c.r[v0].sd[0] = sx(0x3F800000u);
    c.f[2] = ld32((reg(c, a1) + 20u));
    st64((sp0 + 16u), c.r[ra].d[0]);
    c.f[1] = ld32((reg(c, a1)));
    st128((sp0) & ~15u, c.r[s0]);
    c.f[5] = ld32((reg(c, a1) + 40u));
    c.r[s0].d[0] = c.r[a0].d[0] + 0ull;
    c.f[4] = 0u;
    st32((sp0 + 48u), 0u);
    c.f[3] = reg(c, v0);
    st32((sp0 + 52u), 0u);
    st32((sp0 + 56u), 0u);
    c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[2]);
    c.f[0] = fp::ee::add(c.fcr31, c.f[5], c.f[0]);
    fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[4]));
    c.budget -= 18;
    { const bool t = !(c.fcr31 & kFpuCondition); st32((sp0 + 60u), reg(c, v0));
        if (t) {
            c.f[0] = fp::ee::add(c.fcr31, c.f[3], c.f[0]);
            c.r[v0].sd[0] = sx(0x3F000000u);
            c.f[2] = fp::ee::sqrt(c.fcr31, c.f[0]);
            c.f[1] = reg(c, v0);
            c.f[5] = ld32((reg(c, a1) + 24u));
            c.f[6] = fp::ee::div(c.fcr31, c.f[1], c.f[2]);
            c.f[0] = fp::ee::mul(c.fcr31, c.f[1], c.f[2]);
            st32((sp0 + 60u), c.f[0]);
            c.f[4] = ld32((reg(c, a1) + 36u));
            c.f[1] = ld32((reg(c, a1) + 4u));
            c.f[0] = ld32((reg(c, a1) + 16u));
            c.f[3] = ld32((reg(c, a1) + 32u));
            c.f[2] = ld32((reg(c, a1) + 8u));
            c.f[4] = fp::ee::sub(c.fcr31, c.f[5], c.f[4]);
            c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
            c.f[1] = fp::ee::mul(c.fcr31, c.f[6], c.f[4]);
            c.f[0] = fp::ee::mul(c.fcr31, c.f[6], c.f[0]);
            c.f[2] = fp::ee::sub(c.fcr31, c.f[3], c.f[2]);
            st32((sp0 + 48u), c.f[1]);
            c.f[1] = fp::ee::mul(c.fcr31, c.f[6], c.f[2]);
            st32((sp0 + 52u), c.f[1]);
            c.budget -= 23;
            st32((sp0 + 56u), c.f[0]);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x00145A30u | kUnwind; return true; }
        } else {
            fpu_compare(c, fp::key(c.f[2]) <= fp::key(c.f[1]));
            c.r[a0].sd[0] = sx(0x003D0000u);
            c.r[v1].sd[0] = sx(0x003D0000u);
            c.r[v0].sd[0] = sx(0x003D0000u);
            c.f[2] = ld32((reg(c, a0) + 31360u));
            c.f[1] = ld32((reg(c, v1) + 31364u));
            c.f[0] = ld32((reg(c, v0) + 31368u));
            c.r[a0].d[0] = 0ull + 0ull;
            st32((sp0 + 64u), c.f[2]);
            st32((sp0 + 68u), c.f[1]);
            c.budget -= 12;
            { const bool t = (c.fcr31 & kFpuCondition) != 0; st32((sp0 + 72u), c.f[0]);
                if (!t) {
                    li(c, a0, 0u + 1u);
                    c.budget -= 1;
                }
            }
            li(c, v1, reg(c, a0) << 4);
            li(c, v0, reg(c, a0) << 2);
            li(c, v1, reg(c, a1) + reg(c, v1));
            li(c, v0, reg(c, v1) + reg(c, v0));
            c.f[0] = ld32((reg(c, v0)));
            fpu_compare(c, fp::key(c.f[5]) <= fp::key(c.f[0]));
            c.budget -= 8;
            if ((c.fcr31 & kFpuCondition) == 0) {
                li(c, a0, 0u + 2u);
                c.budget -= 1;
            }
            li(c, v0, reg(c, a0) << 4);
            li(c, t2, reg(c, a0) << 2);
            li(c, a2, reg(c, a1) + reg(c, v0));
            li(c, t1, reg(c, t2) + sp0);
            li(c, v0, reg(c, a2) + reg(c, t2));
            li(c, v1, ld32((reg(c, t1) + 64u)));
            c.f[3] = ld32((reg(c, v0)));
            c.f[0] = 0u;
            li(c, t0, reg(c, v1) << 2);
            c.r[v0].sd[0] = sx(0x3F800000u);
            c.f[2] = reg(c, v0);
            c.r[v0].sd[0] = sx(0x3F000000u);
            c.f[1] = reg(c, v0);
            li(c, v0, reg(c, v1) << 4);
            li(c, v1, reg(c, a1) + reg(c, v0));
            li(c, v0, reg(c, t0) + sp0);
            li(c, a0, ld32((reg(c, v0) + 64u)));
            li(c, v0, reg(c, v1) + reg(c, t0));
            li(c, a3, reg(c, a0) << 2);
            c.f[5] = ld32((reg(c, v0)));
            li(c, v0, reg(c, a0) << 4);
            li(c, a1, reg(c, a1) + reg(c, v0));
            li(c, v0, reg(c, a1) + reg(c, a3));
            c.f[4] = ld32((reg(c, v0)));
            c.f[4] = fp::ee::add(c.fcr31, c.f[5], c.f[4]);
            c.f[3] = fp::ee::sub(c.fcr31, c.f[3], c.f[4]);
            c.f[2] = fp::ee::add(c.fcr31, c.f[2], c.f[3]);
            c.f[6] = fp::ee::sqrt(c.fcr31, c.f[2]);
            fpu_compare(c, fp::key(c.f[0]) == fp::key(c.f[6]));
            c.f[0] = fp::ee::mul(c.fcr31, c.f[1], c.f[6]);
            c.budget -= 32;
            { const bool t = (c.fcr31 & kFpuCondition) != 0; st32((reg(c, t1) + 80u), c.f[0]);
                if (!t) {
                    c.f[6] = fp::ee::div(c.fcr31, c.f[1], c.f[6]);
                    c.budget -= 3;
                }
            }
            li(c, v0, reg(c, v1) + reg(c, a3));
            li(c, a0, reg(c, a1) + reg(c, t2));
            li(c, v1, reg(c, v1) + reg(c, t2));
            li(c, a1, reg(c, a1) + reg(c, t0));
            c.f[3] = ld32((reg(c, v1)));
            c.f[5] = ld32((reg(c, v0)));
            c.f[4] = ld32((reg(c, a1)));
            c.f[1] = ld32((reg(c, a0)));
            li(c, v1, reg(c, a2) + reg(c, a3));
            c.f[0] = ld32((reg(c, v1)));
            li(c, v0, reg(c, a2) + reg(c, t0));
            c.f[2] = ld32((reg(c, v0)));
            li(c, a1, reg(c, t0) + sp0);
            c.f[4] = fp::ee::sub(c.fcr31, c.f[5], c.f[4]);
            c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
            li(c, v0, reg(c, a3) + sp0);
            c.f[1] = fp::ee::mul(c.fcr31, c.f[6], c.f[4]);
            c.f[2] = fp::ee::add(c.fcr31, c.f[3], c.f[2]);
            st32((sp0 + 60u), c.f[1]);
            c.f[1] = fp::ee::mul(c.fcr31, c.f[6], c.f[2]);
            c.f[0] = fp::ee::mul(c.fcr31, c.f[6], c.f[0]);
            st32((reg(c, a1) + 80u), c.f[1]);
            st32((reg(c, v0) + 80u), c.f[0]);
            c.f[2] = ld32((sp0 + 80u));
            c.f[1] = ld32((sp0 + 84u));
            c.f[0] = ld32((sp0 + 88u));
            st32((sp0 + 48u), c.f[2]);
            st32((sp0 + 52u), c.f[1]);
            st32((sp0 + 56u), c.f[0]);
            c.budget -= 29;
        }
    }
    c.budget -= 2;
    li(c, a0, sp0 + 48u); CALL(0x00323550u, 0x00145A38u);
    c.f[12] = c.f[0];
    li(c, a0, sp0 + 32u);
    c.budget -= 4;
    li(c, a1, sp0 + 48u); CALL(0x00323890u, 0x00145A48u);
    ld128((sp0 + 32u) & ~15u, c.r[a0]);
    c.r[v1].sd[0] = sx(0x3F800000u);
    st128((sp0 + 48u) & ~15u, c.r[a0]);
    st32((reg(c, s0)), 0u);
    st32((reg(c, s0) + 4u), 0u);
    st32((reg(c, s0) + 8u), 0u);
    st32((reg(c, s0) + 12u), reg(c, v1));
    ld128((sp0 + 48u) & ~15u, c.r[v1]);
    c.budget -= 10;
    st128((reg(c, s0)) & ~15u, c.r[v1]);
    c.r[ra].d[0] = ld64((sp0 + 16u));
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 4;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 96u);  c.pc = to; return true; }
}

// ---- bloque 43 ---------------------------------------------------------------------------------------------------------

// FUN_00145C40(a0, a1, f12): d = *a0 - *a1 por componente (x, y, z) en sp+160 con w = 1.0, y f20 = FUN_00323E30(sp+160). Si f12 < f20: llama
// FUN_00322CE0(sp+304) dos veces, copia la Vec4 *a0 a sp+352 y sp+144, arma una Vec4 (0, -1.0, 0, 1.0) en sp+272 y llama FUN_00145610(sp+304,
// sp+144, a1, sp+272); luego FUN_00137CA0(sp+80, sp+304), FUN_00145530(sp+80), FUN_00145500(r), FUN_00137CA0(sp+176, sp+80), FUN_003239D0(sp+256,
// sp+240, sp+176) con sp+240 = (0, 0, f20 - f12, 1.0) y suma las componentes x, y, z de sp+256 a *a0 (floats con la FPU). Devuelve 1 si f12 < f20,
// si no 0. Evidencia: traduccion. Confianza: baja.
bool object_offset_vec3_by_distance(Cpu &c, std::uint32_t depth) {
    enter(c, 368, 64);
    li(c, v0, 0x3F800000u);
    c.f[4] = ld32(reg(c, a1) + 8u);
    save(c, s2, 48);
    c.f[2] = ld32(reg(c, a1) + 4u);
    save(c, s1, 32);
    c.f[0] = ld32(reg(c, a1));
    save(c, s0, 16);
    const std::uint32_t t = reg(c, sp);
    move(c, s1, a0);
    st32(t + 4u, c.f[21]);
    move(c, s2, a1);
    st32(t, c.f[20]);
    li(c, s0, 0u);
    c.f[5] = ld32(reg(c, a0) + 8u);
    c.f[3] = ld32(reg(c, a0) + 4u);
    c.f[1] = ld32(reg(c, a0));
    c.f[21] = c.f[12];
    c.f[4] = fp::ee::sub(c.fcr31, c.f[5], c.f[4]);
    st32(t + 172u, reg(c, v0));
    li(c, a0, t + 160u);
    c.f[2] = fp::ee::sub(c.fcr31, c.f[3], c.f[2]);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
    st32(t + 168u, c.f[4]);
    st32(t + 164u, c.f[2]);
    c.budget -= 27;
    st32(t + 160u, c.f[0]);
    CALL(0x00323E30u, 0x00145CACu);
    c.f[20] = c.f[0];
    fpu_compare(c, fp::key(c.f[21]) < fp::key(c.f[20]));
    c.budget -= 4;
    if ((c.fcr31 & kFpuCondition) != 0) {
        li(c, a0, t + 304u);
        c.budget -= 3;
        li(c, s0, 1u);
        CALL(0x00322CE0u, 0x00145CD0u);
        c.budget -= 2;
        li(c, a0, t + 304u);
        CALL(0x00322CE0u, 0x00145CD8u);
        ld128(reg(c, s1) & ~15u, c.r[t0]);
        li(c, v0, 0x3F800000u);
        li(c, v1, 0xBF800000u);
        move(c, a2, s2);
        li(c, a0, t + 304u);
        li(c, a1, t + 144u);
        li(c, a3, t + 272u);
        st32(t + 156u, reg(c, v0));
        st32(t + 144u, 0u);
        st32(t + 148u, 0u);
        st32(t + 152u, 0u);
        st32(t + 276u, reg(c, v1));
        st128((t + 352u) & ~15u, c.r[t0]);
        st32(t + 284u, reg(c, v0));
        st128((t + 144u) & ~15u, c.r[t0]);
        st32(t + 272u, 0u);
        c.budget -= 18;
        st32(t + 280u, 0u);
        CALL(0x00145610u, 0x00145D20u);
        li(c, a0, t + 80u);
        c.budget -= 3;
        li(c, a1, t + 304u);
        CALL(0x00137CA0u, 0x00145D2Cu);
        c.budget -= 2;
        li(c, a0, t + 80u);
        CALL(0x00145530u, 0x00145D34u);
        c.budget -= 2;
        move(c, a0, v0);
        CALL(0x00145500u, 0x00145D3Cu);
        li(c, a0, t + 176u);
        c.budget -= 3;
        li(c, a1, t + 80u);
        CALL(0x00137CA0u, 0x00145D48u);
        c.f[0] = fp::ee::sub(c.fcr31, c.f[20], c.f[21]);
        li(c, v0, 0x3F800000u);
        st32(t + 252u, reg(c, v0));
        li(c, a0, t + 256u);
        li(c, a1, t + 240u);
        li(c, a2, t + 176u);
        st32(t + 240u, 0u);
        st32(t + 248u, c.f[0]);
        c.budget -= 10;
        st32(t + 244u, 0u);
        CALL(0x003239D0u, 0x00145D70u);
        li(c, v0, 0x3F800000u);
        st32(t + 288u, 0u);
        st32(t + 300u, reg(c, v0));
        c.f[3] = ld32(reg(c, s1));
        ld128((t + 256u) & ~15u, c.r[v0]);
        st32(t + 292u, 0u);
        st32(t + 296u, 0u);
        st128((t + 288u) & ~15u, c.r[v0]);
        c.f[2] = ld32(t + 288u);
        c.f[1] = ld32(t + 292u);
        c.f[0] = ld32(t + 296u);
        c.f[2] = fp::ee::add(c.fcr31, c.f[3], c.f[2]);
        st32(reg(c, s1), c.f[2]);
        c.f[2] = ld32(reg(c, s1) + 4u);
        c.f[1] = fp::ee::add(c.fcr31, c.f[2], c.f[1]);
        st32(reg(c, s1) + 4u, c.f[1]);
        c.f[1] = ld32(reg(c, s1) + 8u);
        c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
        c.budget -= 20;
        st32(reg(c, s1) + 8u, c.f[0]);
        if (c.budget < 0 && preempt(c)) {
            c.pc = 0x00145CBCu | kUnwind;
            return true;
        }
    }
    // 0x145CBC
    c.budget -= 2;
    move(c, v0, s0);
    restore_ra(c, 64);
    c.f[21] = ld32(t + 4u);
    restore(c, s2, 48);
    c.f[20] = ld32(t);
    restore(c, s1, 32);
    restore(c, s0, 16);
    c.budget -= 8;
    return leave(c, 368);
}

// ---- bloque 44 ---------------------------------------------------------------------------------------------------------

// FUN_001460A0(a0, a1, f12, f13): como FUN_00145C40 con tres diferencias vistas en la traduccion: f21 = f12 + f13, la condicion es f20 < f21 (f20 = FUN_00323E30 de
// *a0 - *a1) y sp+248 recibe el negativo de (f21 - f20) en vez de (f20 - f12). Si se cumple, repite la misma cadena de llamadas (FUN_00322CE0 x2, FUN_00145610,
// FUN_00137CA0, FUN_00145530, FUN_00145500, FUN_00137CA0, FUN_003239D0) y suma el Vec3 resultante a *a0. Devuelve 1 si se cumple, si no 0.
// Evidencia: traduccion. Confianza: baja.
bool object_offset_vec3_by_negative_distance(Cpu &c, std::uint32_t depth) {
    enter(c, 368, 64);
    li(c, v0, 0x3F800000u);
    c.f[4] = ld32(reg(c, a1) + 8u);
    save(c, s2, 48);
    c.f[2] = ld32(reg(c, a1) + 4u);
    save(c, s1, 32);
    c.f[0] = ld32(reg(c, a1));
    save(c, s0, 16);
    const std::uint32_t t = reg(c, sp);
    move(c, s1, a0);
    st32(t + 4u, c.f[21]);
    move(c, s2, a1);
    st32(t, c.f[20]);
    li(c, s0, 0u);
    c.f[5] = ld32(reg(c, a0) + 8u);
    c.f[3] = ld32(reg(c, a0) + 4u);
    c.f[1] = ld32(reg(c, a0));
    c.f[21] = fp::ee::add(c.fcr31, c.f[12], c.f[13]);
    c.f[4] = fp::ee::sub(c.fcr31, c.f[5], c.f[4]);
    st32(t + 172u, reg(c, v0));
    li(c, a0, t + 160u);
    c.f[2] = fp::ee::sub(c.fcr31, c.f[3], c.f[2]);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
    st32(t + 168u, c.f[4]);
    st32(t + 164u, c.f[2]);
    c.budget -= 27;
    st32(t + 160u, c.f[0]);
    CALL(0x00323E30u, 0x0014610Cu);
    c.f[20] = c.f[0];
    fpu_compare(c, fp::key(c.f[20]) < fp::key(c.f[21]));
    c.budget -= 4;
    if ((c.fcr31 & kFpuCondition) != 0) {
        li(c, a0, t + 304u);
        c.budget -= 3;
        li(c, s0, 1u);
        CALL(0x00322CE0u, 0x00146130u);
        c.budget -= 2;
        li(c, a0, t + 304u);
        CALL(0x00322CE0u, 0x00146138u);
        ld128(reg(c, s1) & ~15u, c.r[t0]);
        li(c, v0, 0x3F800000u);
        li(c, v1, 0xBF800000u);
        move(c, a2, s2);
        li(c, a0, t + 304u);
        li(c, a1, t + 144u);
        li(c, a3, t + 272u);
        st32(t + 156u, reg(c, v0));
        st32(t + 144u, 0u);
        st32(t + 148u, 0u);
        st32(t + 152u, 0u);
        st32(t + 276u, reg(c, v1));
        st128((t + 352u) & ~15u, c.r[t0]);
        st32(t + 284u, reg(c, v0));
        st128((t + 144u) & ~15u, c.r[t0]);
        st32(t + 272u, 0u);
        c.budget -= 18;
        st32(t + 280u, 0u);
        CALL(0x00145610u, 0x00146180u);
        li(c, a0, t + 80u);
        c.budget -= 3;
        li(c, a1, t + 304u);
        CALL(0x00137CA0u, 0x0014618Cu);
        c.budget -= 2;
        li(c, a0, t + 80u);
        CALL(0x00145530u, 0x00146194u);
        c.budget -= 2;
        move(c, a0, v0);
        CALL(0x00145500u, 0x0014619Cu);
        li(c, a0, t + 176u);
        c.budget -= 3;
        li(c, a1, t + 80u);
        CALL(0x00137CA0u, 0x001461A8u);
        c.f[0] = fp::ee::sub(c.fcr31, c.f[21], c.f[20]);
        c.f[0] = c.f[0] ^ fp::kSign;
        li(c, v0, 0x3F800000u);
        st32(t + 252u, reg(c, v0));
        li(c, a0, t + 256u);
        li(c, a1, t + 240u);
        li(c, a2, t + 176u);
        st32(t + 240u, 0u);
        st32(t + 244u, 0u);
        c.budget -= 11;
        st32(t + 248u, c.f[0]);
        CALL(0x003239D0u, 0x001461D4u);
        li(c, v0, 0x3F800000u);
        st32(t + 288u, 0u);
        st32(t + 300u, reg(c, v0));
        c.f[3] = ld32(reg(c, s1));
        ld128((t + 256u) & ~15u, c.r[v0]);
        st32(t + 292u, 0u);
        st32(t + 296u, 0u);
        st128((t + 288u) & ~15u, c.r[v0]);
        c.f[2] = ld32(t + 288u);
        c.f[1] = ld32(t + 292u);
        c.f[0] = ld32(t + 296u);
        c.f[2] = fp::ee::add(c.fcr31, c.f[3], c.f[2]);
        st32(reg(c, s1), c.f[2]);
        c.f[2] = ld32(reg(c, s1) + 4u);
        c.f[1] = fp::ee::add(c.fcr31, c.f[2], c.f[1]);
        st32(reg(c, s1) + 4u, c.f[1]);
        c.f[1] = ld32(reg(c, s1) + 8u);
        c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
        c.budget -= 20;
        st32(reg(c, s1) + 8u, c.f[0]);
        if (c.budget < 0 && preempt(c)) {
            c.pc = 0x0014611Cu | kUnwind;
            return true;
        }
    }
    // 0x14611C
    c.budget -= 2;
    move(c, v0, s0);
    restore_ra(c, 64);
    c.f[21] = ld32(t + 4u);
    restore(c, s2, 48);
    c.f[20] = ld32(t);
    restore(c, s1, 32);
    restore(c, s0, 16);
    c.budget -= 8;
    return leave(c, 368);
}

// FUN_00146840: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 11CF48, 323B10, 323C30, 323CF0, 323DD0. Evidencia: traduccion. Confianza: baja.
bool vec_func_00146840(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 528u); sp0 = reg(c, sp);
    st64((sp0 + 160u), c.r[ra].d[0]);
    st128((sp0 + 144u) & ~15u, c.r[s8]);
    st128((sp0 + 128u) & ~15u, c.r[s7]);
    st128((sp0 + 112u) & ~15u, c.r[s6]);
    st128((sp0 + 96u) & ~15u, c.r[s5]);
    st128((sp0 + 80u) & ~15u, c.r[s4]);
    st128((sp0 + 64u) & ~15u, c.r[s3]);
    c.r[s4].d[0] = c.r[a0].d[0] + 0ull;
    st128((sp0 + 48u) & ~15u, c.r[s2]);
    c.r[s3].d[0] = c.r[a1].d[0] + 0ull;
    st128((sp0 + 32u) & ~15u, c.r[s1]);
    li(c, a0, reg(c, s4) + 48u);
    st128((sp0 + 16u) & ~15u, c.r[s0]);
    c.r[a1].d[0] = c.r[s4].d[0] + 0ull;
    st32((sp0 + 4u), c.f[21]);
    st32((sp0 + 188u), reg(c, a2));
    c.f[21] = c.f[12];
    c.budget -= 20;
    st32((sp0), c.f[20]); CALL(0x00323DD0u, 0x00146890u);
    c.f[20] = c.f[0];
    c.r[a0].d[0] = c.r[s3].d[0] + 0ull;
    c.budget -= 4;
    li(c, a1, reg(c, s4) + 48u); CALL(0x00323DD0u, 0x001468A0u);
    c.f[1] = c.f[20] ^ fp::kSign;
    c.f[20] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
    c.budget -= 4;
    c.f[12] = c.f[20]; CALL(0x0011CF48u, 0x001468B0u);
    fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[21]));
    c.budget -= 3;
    { const bool t = !(c.fcr31 & kFpuCondition); c.r[v0].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
        if (!t) {
            c.r[v0].d[0] = 0ull + 0ull;
            c.budget -= 1;
        }
    }
    c.budget -= 2;
    if (c.r[v0].d[0] != 0ull) {
        c.budget -= 2;
        c.r[v0].d[0] = 0ull + 0ull;
    } else {
        c.r[v0].sd[0] = sx(0x3F800000u);
        st32((sp0 + 464u), 0u);
        st32((sp0 + 468u), 0u);
        c.r[s8].d[0] = 0ull + 0ull;
        st32((sp0 + 472u), 0u);
        c.r[s2].d[0] = 0ull + 0ull;
        st32((sp0 + 476u), reg(c, v0));
        st32((sp0 + 480u), 0u);
        st32((sp0 + 484u), 0u);
        st32((sp0 + 488u), 0u);
        st32((sp0 + 492u), reg(c, v0));
        st32((sp0 + 508u), reg(c, v0));
        st32((sp0 + 496u), 0u);
        st32((sp0 + 500u), 0u);
        st32((sp0 + 504u), 0u);
        c.budget -= 15;
        { bool again;
        do {
            c.r[s1].d[0] = c.r[s2].d[0] & 65535ull;
            li(c, v0, 0u + 3u);
            li(c, s5, reg(c, s1) << 4);
            li(c, v1, reg(c, s1) + 1u);
            li(c, s0, reg(c, s4) + reg(c, s5));
            li(c, s6, reg(c, s0) + 8u);
            mmi::div(c, 0, reg(c, v1), reg(c, v0));
            c.r[a0].d[0] = c.hi.d[0];
            c.r[v1].sd[0] = sx(0x3F800000u);
            li(c, v0, sp0 + 428u);
            li(c, a2, reg(c, s4) + 48u);
            st32((reg(c, v0)), reg(c, v1));
            c.f[2] = ld32((reg(c, s0) + 4u));
            li(c, v1, reg(c, a0) << 4);
            li(c, v0, reg(c, s5) + sp0);
            li(c, v1, reg(c, s4) + reg(c, v1));
            li(c, a1, reg(c, v0) + 464u);
            c.f[3] = ld32((reg(c, v1) + 4u));
            li(c, v0, sp0 + 420u);
            c.f[4] = ld32((reg(c, s0) + 8u));
            li(c, a0, sp0 + 192u);
            c.f[5] = ld32((reg(c, v1) + 8u));
            li(c, s7, reg(c, s0) + 4u);
            c.f[1] = ld32((reg(c, v1)));
            c.f[0] = ld32((reg(c, s0)));
            c.f[2] = fp::ee::sub(c.fcr31, c.f[3], c.f[2]);
            c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
            st32((reg(c, v0)), c.f[2]);
            c.f[4] = fp::ee::sub(c.fcr31, c.f[5], c.f[4]);
            li(c, v0, sp0 + 424u);
            st32((sp0 + 416u), c.f[0]);
            st32((reg(c, v0)), c.f[4]);
            ld128((sp0 + 416u) & ~15u, c.r[v0]);
            c.budget -= 35;
            st128((reg(c, a1)) & ~15u, c.r[v0]); CALL(0x00323CF0u, 0x00146998u);
            c.f[2] = ld32((reg(c, s7)));
            li(c, v0, sp0 + 452u);
            c.f[3] = ld32((reg(c, s3) + 4u));
            st32((reg(c, v0)), 0u);
            c.f[4] = ld32((reg(c, s6)));
            li(c, v0, sp0 + 456u);
            c.f[5] = ld32((reg(c, s3) + 8u));
            st32((reg(c, v0)), 0u);
            c.f[0] = ld32((reg(c, s0)));
            c.r[a0].sd[0] = sx(0x3F800000u);
            c.f[1] = ld32((reg(c, s3)));
            li(c, v0, sp0 + 460u);
            st32((reg(c, v0)), reg(c, a0));
            li(c, a1, sp0 + 400u);
            li(c, v0, sp0 + 412u);
            ld128((sp0 + 192u) & ~15u, c.r[v1]);
            st32((reg(c, v0)), reg(c, a0));
            c.f[2] = fp::ee::sub(c.fcr31, c.f[3], c.f[2]);
            li(c, v0, sp0 + 404u);
            st32((sp0 + 448u), 0u);
            li(c, a0, sp0 + 448u);
            c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
            st128((sp0 + 448u) & ~15u, c.r[v1]);
            st32((reg(c, v0)), c.f[2]);
            c.f[4] = fp::ee::sub(c.fcr31, c.f[5], c.f[4]);
            li(c, v0, sp0 + 408u);
            st32((sp0 + 400u), c.f[0]);
            c.budget -= 29;
            st32((reg(c, v0)), c.f[4]); CALL(0x00323DD0u, 0x00146A0Cu);
            c.f[1] = 0u;
            fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[1]));
            c.budget -= 5;
            if ((c.fcr31 & kFpuCondition) == 0) {
                c.r[s8].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
                c.budget -= 2;
            }
            li(c, v0, reg(c, s5) + sp0);
            li(c, v1, reg(c, v0) + 464u);
            c.f[3] = ld32((reg(c, v1) + 4u));
            c.r[v0].sd[0] = sx(0x38D10000u);
            c.f[2] = ld32((reg(c, v1)));
            c.r[v0].d[0] = c.r[v0].d[0] | 46871ull;
            c.f[1] = ld32((reg(c, v1) + 8u));
            c.f[0] = reg(c, v0);
            c.facc = fp::ee::mul(c.fcr31, c.f[3], c.f[3]);
            c.facc = fp::ee::madd(c.fcr31, c.facc, c.f[2], c.f[2]);
            c.f[1] = fp::ee::madd(c.fcr31, c.facc, c.f[1], c.f[1]);
            fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
            c.budget -= 14;
            { const bool t = (c.fcr31 & kFpuCondition) != 0;  if (t) { goto L_00146CA0; } }
            c.f[1] = fp::ee::sqrt(c.fcr31, c.f[1]);
            li(c, v0, reg(c, s1) << 2);
            li(c, v1, reg(c, v0) + sp0);
            li(c, a0, sp0 + 368u);
            li(c, v0, reg(c, s1) << 4);
            li(c, v1, reg(c, v1) + 512u);
            li(c, v0, reg(c, v0) + sp0);
            li(c, s0, reg(c, v0) + 464u);
            c.r[v0].sd[0] = sx(0x3F800000u);
            c.r[a1].d[0] = c.r[s0].d[0] + 0ull;
            c.f[0] = reg(c, v0);
            st32((reg(c, v1)), c.f[1]);
            c.f[12] = fp::ee::div(c.fcr31, c.f[0], c.f[1]);
            c.budget -= 20;
            CALL(0x00323B10u, 0x00146AB0u);
            ld128((sp0 + 368u) & ~15u, c.r[v1]);
            li(c, v0, reg(c, s2) + 1u);
            c.r[s2].d[0] = c.r[v0].d[0] & 65535ull;
            c.r[v0].d[0] = c.r[s2].sd[0] < 3ll ? 1ull : 0ull;
            c.budget -= 6;
            again = c.r[v0].d[0] != 0ull; st128((reg(c, s0)) & ~15u, c.r[v1]);
            if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0014690Cu | kUnwind; return true; } }
        } while (again); }
        c.r[v0].d[0] = c.r[s8].d[0] & 255ull;
        c.budget -= 3;
        if (c.r[v0].d[0] == 0ull) {
            li(c, a1, reg(c, s4) + 48u);
            li(c, a0, sp0 + 320u);
            c.budget -= 4;
            c.f[12] = c.f[20]; CALL(0x00323B10u, 0x00146CB8u);
            ld128((sp0 + 320u) & ~15u, c.r[v1]);
            c.r[v0].sd[0] = sx(0x3F800000u);
            st32((sp0 + 336u), 0u);
            c.f[5] = ld32((reg(c, s3) + 8u));
            st32((sp0 + 340u), 0u);
            c.f[3] = ld32((reg(c, s3) + 4u));
            st32((sp0 + 344u), 0u);
            c.f[1] = ld32((reg(c, s3)));
            st32((sp0 + 348u), reg(c, v0));
            st32((sp0 + 364u), reg(c, v0));
            st128((sp0 + 336u) & ~15u, c.r[v1]);
            li(c, v0, 0u + 1u);
            c.f[4] = ld32((sp0 + 344u));
            li(c, v1, ld32((sp0 + 188u)));
            c.f[2] = ld32((sp0 + 340u));
            c.f[0] = ld32((sp0 + 336u));
            c.f[4] = fp::ee::sub(c.fcr31, c.f[5], c.f[4]);
            c.f[2] = fp::ee::sub(c.fcr31, c.f[3], c.f[2]);
            c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
            st32((sp0 + 360u), c.f[4]);
            st32((sp0 + 356u), c.f[2]);
            st32((sp0 + 352u), c.f[0]);
            ld128((sp0 + 352u) & ~15u, c.r[a0]);
            st128((reg(c, v1)) & ~15u, c.r[a0]);
            c.f[0] = ld32((reg(c, gp) - 32668u));
            c.budget -= 27;
            st32((reg(c, v1) + 12u), c.f[0]);
            c.r[ra].d[0] = ld64((sp0 + 160u));
            c.f[21] = ld32((sp0 + 4u));
            ld128((sp0 + 144u) & ~15u, c.r[s8]);
            c.f[20] = ld32((sp0));
            ld128((sp0 + 128u) & ~15u, c.r[s7]);
            ld128((sp0 + 112u) & ~15u, c.r[s6]);
            ld128((sp0 + 96u) & ~15u, c.r[s5]);
            ld128((sp0 + 80u) & ~15u, c.r[s4]);
            ld128((sp0 + 64u) & ~15u, c.r[s3]);
            ld128((sp0 + 48u) & ~15u, c.r[s2]);
            ld128((sp0 + 32u) & ~15u, c.r[s1]);
            ld128((sp0 + 16u) & ~15u, c.r[s0]);
            c.budget -= 14;
            { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 528u);  c.pc = to; return true; }
        }
        c.f[21] = fp::ee::mul(c.fcr31, c.f[21], c.f[21]);
        c.r[s2].d[0] = 0ull + 0ull;
        li(c, s7, sp0 + 292u);
        li(c, s8, sp0 + 296u);
        c.budget -= 4;
L_00146AE4:;
        c.r[v1].sd[0] = sx(0x3F800000u);
        li(c, v0, sp0 + 316u);
        c.r[s0].d[0] = c.r[s2].d[0] & 65535ull;
        st32((reg(c, v0)), reg(c, v1));
        li(c, v0, reg(c, s0) << 4);
        li(c, a0, sp0 + 304u);
        li(c, v1, reg(c, s4) + reg(c, v0));
        c.f[3] = ld32((reg(c, s3) + 4u));
        li(c, v0, reg(c, v0) + sp0);
        c.f[2] = ld32((reg(c, v1) + 4u));
        li(c, s1, reg(c, v0) + 464u);
        c.f[5] = ld32((reg(c, s3) + 8u));
        li(c, v0, sp0 + 308u);
        c.f[4] = ld32((reg(c, v1) + 8u));
        li(c, s5, reg(c, v1) + 8u);
        c.f[0] = ld32((reg(c, v1)));
        li(c, s6, reg(c, v1) + 4u);
        c.f[1] = ld32((reg(c, s3)));
        c.r[a1].d[0] = c.r[s1].d[0] + 0ull;
        c.f[2] = fp::ee::sub(c.fcr31, c.f[3], c.f[2]);
        c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
        st32((reg(c, v0)), c.f[2]);
        c.f[4] = fp::ee::sub(c.fcr31, c.f[5], c.f[4]);
        li(c, v0, sp0 + 312u);
        st32((sp0 + 304u), c.f[0]);
        c.budget -= 27;
        st32((reg(c, v0)), c.f[4]); CALL(0x00323DD0u, 0x00146B50u);
        c.f[20] = c.f[0];
        c.f[0] = 0u;
        fpu_compare(c, fp::key(c.f[20]) < fp::key(c.f[0]));
        c.budget -= 6;
        { const bool t = (c.fcr31 & kFpuCondition) != 0;  if (t) { goto L_00146D24; } }
        li(c, v0, reg(c, s0) << 2);
        li(c, v0, reg(c, v0) + sp0);
        c.f[0] = ld32((reg(c, v0) + 512u));
        fpu_compare(c, fp::key(c.f[20]) <= fp::key(c.f[0]));
        c.budget -= 6;
        { const bool t = !(c.fcr31 & kFpuCondition);  if (t) { goto L_00146D24; } }
        c.r[a1].d[0] = c.r[s1].d[0] + 0ull;
        li(c, a0, sp0 + 272u);
        c.budget -= 4;
        c.f[12] = c.f[20]; CALL(0x00323B10u, 0x00146B90u);
        c.r[v1].sd[0] = sx(0x3F800000u);
        li(c, v0, sp0 + 300u);
        st32((reg(c, v0)), reg(c, v1));
        li(c, s0, reg(c, s0) << 4);
        li(c, v0, sp0 + 444u);
        st32((sp0 + 288u), 0u);
        st32((reg(c, v0)), reg(c, v1));
        c.f[4] = ld32((reg(c, s3)));
        li(c, v0, sp0 + 268u);
        st32((reg(c, s7)), 0u);
        st32((reg(c, v0)), reg(c, v1));
        c.f[8] = ld32((reg(c, s3) + 8u));
        li(c, v0, reg(c, s4) + reg(c, s0));
        st32((reg(c, s8)), 0u);
        c.f[0] = ld32((reg(c, v0)));
        c.f[2] = ld32((reg(c, s5)));
        c.f[6] = ld32((reg(c, s3) + 4u));
        c.f[1] = ld32((reg(c, s6)));
        ld128((sp0 + 272u) & ~15u, c.r[v0]);
        st128((sp0 + 288u) & ~15u, c.r[v0]);
        c.f[3] = ld32((sp0 + 288u));
        li(c, v0, sp0 + 440u);
        c.f[7] = ld32((reg(c, s8)));
        c.f[5] = ld32((reg(c, s7)));
        c.f[3] = fp::ee::sub(c.fcr31, c.f[4], c.f[3]);
        c.f[7] = fp::ee::sub(c.fcr31, c.f[8], c.f[7]);
        c.f[0] = fp::ee::sub(c.fcr31, c.f[3], c.f[0]);
        st32((reg(c, v0)), c.f[7]);
        c.f[5] = fp::ee::sub(c.fcr31, c.f[6], c.f[5]);
        li(c, v0, sp0 + 264u);
        c.f[2] = fp::ee::sub(c.fcr31, c.f[7], c.f[2]);
        st32((sp0 + 256u), c.f[0]);
        st32((reg(c, v0)), c.f[2]);
        li(c, v0, sp0 + 436u);
        st32((reg(c, v0)), c.f[5]);
        c.f[0] = fp::ee::sub(c.fcr31, c.f[5], c.f[1]);
        li(c, v0, sp0 + 260u);
        st32((reg(c, v0)), c.f[0]);
        ld128((sp0 + 256u) & ~15u, c.r[v0]);
        st32((sp0 + 432u), c.f[3]);
        st128((sp0 + 432u) & ~15u, c.r[v0]);
        li(c, v0, sp0 + 436u);
        c.f[2] = ld32((reg(c, v0)));
        c.f[0] = ld32((sp0 + 432u));
        li(c, v0, sp0 + 440u);
        c.facc = fp::ee::mul(c.fcr31, c.f[2], c.f[2]);
        c.f[1] = ld32((reg(c, v0)));
        c.facc = fp::ee::madd(c.fcr31, c.facc, c.f[0], c.f[0]);
        c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[1], c.f[1]);
        fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[21]));
        c.budget -= 52;
        { const bool t = !(c.fcr31 & kFpuCondition);  if (t) { goto L_00146D24; } }
        li(c, v0, reg(c, s0) + sp0);
        li(c, a0, sp0 + 208u);
        c.f[12] = c.f[20];
        c.budget -= 5;
        li(c, a1, reg(c, v0) + 464u); CALL(0x00323B10u, 0x00146C74u);
        li(c, a2, reg(c, s4) + reg(c, s0));
        li(c, a0, sp0 + 224u);
        c.budget -= 4;
        li(c, a1, sp0 + 208u); CALL(0x00323C30u, 0x00146C84u);
        ld128((sp0 + 224u) & ~15u, c.r[a0]);
        li(c, v0, 0u + 1u);
        li(c, v1, ld32((sp0 + 188u)));
        st128((reg(c, v1)) & ~15u, c.r[a0]);
        c.f[0] = ld32((reg(c, gp) - 32664u));
        c.budget -= 7;
        st32((reg(c, v1) + 12u), c.f[0]);
        c.r[ra].d[0] = ld64((sp0 + 160u));
        c.f[21] = ld32((sp0 + 4u));
        ld128((sp0 + 144u) & ~15u, c.r[s8]);
        c.f[20] = ld32((sp0));
        ld128((sp0 + 128u) & ~15u, c.r[s7]);
        ld128((sp0 + 112u) & ~15u, c.r[s6]);
        ld128((sp0 + 96u) & ~15u, c.r[s5]);
        ld128((sp0 + 80u) & ~15u, c.r[s4]);
        ld128((sp0 + 64u) & ~15u, c.r[s3]);
        ld128((sp0 + 48u) & ~15u, c.r[s2]);
        ld128((sp0 + 32u) & ~15u, c.r[s1]);
        ld128((sp0 + 16u) & ~15u, c.r[s0]);
        c.budget -= 14;
        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 528u);  c.pc = to; return true; }
L_00146CA0:;
        c.budget -= 2;
        c.r[v0].d[0] = 0ull + 0ull;
        c.r[ra].d[0] = ld64((sp0 + 160u));
        c.f[21] = ld32((sp0 + 4u));
        ld128((sp0 + 144u) & ~15u, c.r[s8]);
        c.f[20] = ld32((sp0));
        ld128((sp0 + 128u) & ~15u, c.r[s7]);
        ld128((sp0 + 112u) & ~15u, c.r[s6]);
        ld128((sp0 + 96u) & ~15u, c.r[s5]);
        ld128((sp0 + 80u) & ~15u, c.r[s4]);
        ld128((sp0 + 64u) & ~15u, c.r[s3]);
        ld128((sp0 + 48u) & ~15u, c.r[s2]);
        ld128((sp0 + 32u) & ~15u, c.r[s1]);
        ld128((sp0 + 16u) & ~15u, c.r[s0]);
        c.budget -= 14;
        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 528u);  c.pc = to; return true; }
L_00146D24:;
        li(c, v0, reg(c, s2) + 1u);
        c.r[s2].d[0] = c.r[v0].d[0] & 65535ull;
        c.r[v0].d[0] = c.r[s2].sd[0] < 3ll ? 1ull : 0ull;
        c.budget -= 5;
        { const bool t = c.r[v0].d[0] != 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00146AE4u | kUnwind; return true; } goto L_00146AE4; } }
        c.f[5] = ld32((reg(c, s3) + 8u));
        c.r[a2].d[0] = 0ull + 0ull;
        c.f[4] = ld32((reg(c, s3) + 4u));
        li(c, v1, 0u + 1u);
        c.f[3] = ld32((reg(c, s3)));
        c.budget -= 5;
        for (;;) {
            c.r[a0].d[0] = c.r[a2].d[0] & 65535ull;
            li(c, a1, reg(c, a0) << 4);
            li(c, a0, reg(c, s4) + reg(c, a1));
            c.f[1] = ld32((reg(c, a0) + 4u));
            c.f[0] = ld32((reg(c, a0)));
            c.f[2] = ld32((reg(c, a0) + 8u));
            c.f[1] = fp::ee::sub(c.fcr31, c.f[4], c.f[1]);
            c.f[0] = fp::ee::sub(c.fcr31, c.f[3], c.f[0]);
            c.facc = fp::ee::mul(c.fcr31, c.f[1], c.f[1]);
            c.f[2] = fp::ee::sub(c.fcr31, c.f[5], c.f[2]);
            c.facc = fp::ee::madd(c.fcr31, c.facc, c.f[0], c.f[0]);
            c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[2], c.f[2]);
            fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[21]));
            c.budget -= 15;
            { const bool t = (c.fcr31 & kFpuCondition) != 0; c.r[v0].d[0] = c.r[v1].d[0] + 0ull;
                if (!t) {
                    c.r[v0].d[0] = 0ull + 0ull;
                    c.budget -= 1;
                }
            }
            c.r[v0].d[0] = c.r[v0].d[0] ^ 1ull;
            c.budget -= 3;
            if (c.r[v0].d[0] == 0ull) {
                li(c, v1, reg(c, s4) + reg(c, a1));
                li(c, v0, 0u + 1u);
                ld128((reg(c, v1)) & ~15u, c.r[a0]);
                li(c, v1, ld32((sp0 + 188u)));
                st128((reg(c, v1)) & ~15u, c.r[a0]);
                c.f[0] = ld32((reg(c, gp) - 32660u));
                c.budget -= 8;
                st32((reg(c, v1) + 12u), c.f[0]);
            } else {
                li(c, v0, reg(c, a2) + 1u);
                c.r[a2].d[0] = c.r[v0].d[0] & 65535ull;
                c.r[v0].d[0] = c.r[a2].sd[0] < 3ll ? 1ull : 0ull;
                c.budget -= 5;
                if (c.r[v0].d[0] != 0ull) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00146D4Cu | kUnwind; return true; } continue; }
                c.r[v0].d[0] = 0ull + 0ull;
                c.budget -= 1;
            }
            break;
        }
    }
    c.r[ra].d[0] = ld64((sp0 + 160u));
    c.f[21] = ld32((sp0 + 4u));
    ld128((sp0 + 144u) & ~15u, c.r[s8]);
    c.f[20] = ld32((sp0));
    ld128((sp0 + 128u) & ~15u, c.r[s7]);
    ld128((sp0 + 112u) & ~15u, c.r[s6]);
    ld128((sp0 + 96u) & ~15u, c.r[s5]);
    ld128((sp0 + 80u) & ~15u, c.r[s4]);
    ld128((sp0 + 64u) & ~15u, c.r[s3]);
    ld128((sp0 + 48u) & ~15u, c.r[s2]);
    ld128((sp0 + 32u) & ~15u, c.r[s1]);
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.budget -= 14;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 528u);  c.pc = to; return true; }
}

// FUN_00146EA0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 323B10, 323C30, 323C90, 323CF0, 323DD0. Evidencia: traduccion. Confianza: baja.
bool vec_func_00146EA0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 512u); sp0 = reg(c, sp);
    c.r[v0].sd[0] = sx(0x3F800000u);
    st64((sp0 + 80u), c.r[ra].d[0]);
    c.f[0] = reg(c, v0);
    st128((sp0 + 64u) & ~15u, c.r[s3]);
    st128((sp0 + 48u) & ~15u, c.r[s2]);
    c.r[s3].d[0] = c.r[a0].d[0] + 0ull;
    st128((sp0 + 32u) & ~15u, c.r[s1]);
    c.r[s2].d[0] = c.r[a3].d[0] + 0ull;
    st128((sp0 + 16u) & ~15u, c.r[s0]);
    st32((sp0 + 4u), c.f[21]);
    c.r[s0].d[0] = c.r[a1].d[0] + 0ull;
    c.budget -= 14;
    { const bool t = c.r[t0].d[0] == 0ull; st32((sp0), c.f[20]);
        if (t) {
            st32((sp0 + 428u), c.f[0]);
            c.f[5] = ld32((reg(c, a2) + 8u));
            c.f[4] = ld32((reg(c, s0) + 8u));
            c.f[3] = ld32((reg(c, a2) + 4u));
            c.f[2] = ld32((reg(c, s0) + 4u));
            c.f[1] = ld32((reg(c, a2)));
            c.f[0] = ld32((reg(c, s0)));
            c.f[4] = fp::ee::sub(c.fcr31, c.f[5], c.f[4]);
            c.f[2] = fp::ee::sub(c.fcr31, c.f[3], c.f[2]);
            c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
            st32((sp0 + 424u), c.f[4]);
            st32((sp0 + 420u), c.f[2]);
            st32((sp0 + 416u), c.f[0]);
            ld128((sp0 + 416u) & ~15u, c.r[v0]);
            c.budget -= 16;
            st128((sp0 + 496u) & ~15u, c.r[v0]);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x00146EE0u | kUnwind; return true; }
        } else {
            ld128((reg(c, t0)) & ~15u, c.r[v0]);
            st128((sp0 + 496u) & ~15u, c.r[v0]);
            c.budget -= 2;
        }
    }
    c.f[9] = ld32((reg(c, s3) + 52u));
    c.r[v0].sd[0] = sx(0xBF800000u);
    c.f[4] = ld32((reg(c, s3) + 4u));
    li(c, a0, reg(c, s3) + 48u);
    c.f[8] = ld32((reg(c, s3) + 48u));
    li(c, a1, sp0 + 496u);
    c.f[5] = ld32((reg(c, s3)));
    c.f[7] = ld32((reg(c, s3) + 56u));
    c.f[6] = ld32((reg(c, s3) + 8u));
    c.f[0] = ld32((reg(c, s0) + 4u));
    c.facc = fp::ee::mul(c.fcr31, c.f[9], c.f[4]);
    c.f[1] = ld32((reg(c, s0)));
    c.facc = fp::ee::madd(c.fcr31, c.facc, c.f[8], c.f[5]);
    c.f[3] = reg(c, v0);
    c.f[4] = fp::ee::madd(c.fcr31, c.facc, c.f[7], c.f[6]);
    c.facc = fp::ee::mul(c.fcr31, c.f[0], c.f[9]);
    c.f[2] = ld32((reg(c, s0) + 8u));
    c.facc = fp::ee::madd(c.fcr31, c.facc, c.f[1], c.f[8]);
    c.f[21] = fp::ee::mul(c.fcr31, c.f[3], c.f[4]);
    c.budget -= 21;
    c.f[20] = fp::ee::madd(c.fcr31, c.facc, c.f[2], c.f[7]); CALL(0x00323DD0u, 0x00146F34u);
    c.f[1] = fp::ee::add(c.fcr31, c.f[20], c.f[21]);
    c.f[1] = c.f[1] ^ fp::kSign;
    c.f[12] = fp::ee::div(c.fcr31, c.f[1], c.f[0]);
    c.f[0] = 0u;
    fpu_compare(c, fp::key(c.f[12]) < fp::key(c.f[0]));
    c.budget -= 9;
    if ((c.fcr31 & kFpuCondition) == 0) {
        c.r[v0].sd[0] = sx(0x3F800000u);
        c.f[0] = reg(c, v0);
        fpu_compare(c, fp::key(c.f[12]) <= fp::key(c.f[0]));
        c.budget -= 6;
        if (!(!(c.fcr31 & kFpuCondition))) {
            li(c, a0, sp0 + 384u);
            c.budget -= 3;
            li(c, a1, sp0 + 496u); CALL(0x00323B10u, 0x00146F7Cu);
            c.r[a2].d[0] = c.r[s0].d[0] + 0ull;
            li(c, a0, sp0 + 400u);
            c.budget -= 4;
            li(c, a1, sp0 + 384u); CALL(0x00323C30u, 0x00146F8Cu);
            c.f[5] = ld32((reg(c, s3) + 8u));
            c.r[v0].sd[0] = sx(0x3F800000u);
            c.f[2] = ld32((reg(c, s3) + 24u));
            st32((sp0 + 492u), reg(c, v0));
            st32((sp0 + 316u), reg(c, v0));
            c.f[4] = ld32((reg(c, s3) + 4u));
            st32((sp0 + 332u), reg(c, v0));
            c.f[1] = ld32((reg(c, s3) + 20u));
            st32((sp0 + 348u), reg(c, v0));
            c.f[3] = ld32((reg(c, s3)));
            ld128((sp0 + 400u) & ~15u, c.r[v0]);
            c.f[0] = ld32((reg(c, s3) + 16u));
            st32((sp0 + 480u), 0u);
            li(c, s1, sp0 + 488u);
            c.f[2] = fp::ee::sub(c.fcr31, c.f[2], c.f[5]);
            st32((sp0 + 484u), 0u);
            st32((sp0 + 488u), 0u);
            li(c, s0, sp0 + 484u);
            st32((sp0 + 336u), 0u);
            li(c, a0, sp0 + 128u);
            st32((sp0 + 340u), 0u);
            li(c, a1, sp0 + 336u);
            st128((sp0 + 480u) & ~15u, c.r[v0]);
            st32((sp0 + 328u), c.f[2]);
            c.f[1] = fp::ee::sub(c.fcr31, c.f[1], c.f[4]);
            st32((sp0 + 344u), 0u);
            li(c, a2, sp0 + 304u);
            c.f[2] = ld32((sp0 + 480u));
            st32((sp0 + 324u), c.f[1]);
            c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[3]);
            st32((sp0 + 320u), c.f[0]);
            c.f[1] = fp::ee::sub(c.fcr31, c.f[2], c.f[3]);
            ld128((sp0 + 320u) & ~15u, c.r[v0]);
            st32((sp0 + 304u), c.f[1]);
            c.f[1] = ld32((reg(c, s1)));
            c.f[0] = ld32((reg(c, s0)));
            st128((sp0 + 336u) & ~15u, c.r[v0]);
            c.f[1] = fp::ee::sub(c.fcr31, c.f[1], c.f[5]);
            c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[4]);
            st32((sp0 + 312u), c.f[1]);
            c.budget -= 42;
            st32((sp0 + 308u), c.f[0]); CALL(0x00323CF0u, 0x00147034u);
            c.r[v0].sd[0] = sx(0x3F800000u);
            st32((sp0 + 352u), 0u);
            st32((sp0 + 364u), reg(c, v0));
            li(c, a0, sp0 + 368u);
            ld128((sp0 + 128u) & ~15u, c.r[v0]);
            li(c, a1, sp0 + 352u);
            st32((sp0 + 356u), 0u);
            li(c, a2, reg(c, s3) + 48u);
            st32((sp0 + 360u), 0u);
            c.budget -= 11;
            st128((sp0 + 352u) & ~15u, c.r[v0]); CALL(0x00323C90u, 0x00147060u);
            ld128((sp0 + 368u) & ~15u, c.r[v1]);
            c.r[v0].sd[0] = sx(0x3F800000u);
            st32((sp0 + 464u), 0u);
            c.f[2] = reg(c, v0);
            st32((sp0 + 476u), reg(c, v0));
            c.f[8] = 0u;
            c.r[v0].sd[0] = sx(0xBC230000u);
            st32((sp0 + 468u), 0u);
            st32((sp0 + 472u), 0u);
            c.r[v0].d[0] = c.r[v0].d[0] | 55050ull;
            c.f[1] = reg(c, v0);
            st128((sp0 + 464u) & ~15u, c.r[v1]);
            c.f[0] = ld32((sp0 + 464u));
            fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[1]));
            c.budget -= 16;
            if ((c.fcr31 & kFpuCondition) != 0) {
                c.budget -= 2;
                c.r[v0].d[0] = 0ull + 0ull;
                c.r[ra].d[0] = ld64((sp0 + 80u));
                c.f[21] = ld32((sp0 + 4u));
                ld128((sp0 + 64u) & ~15u, c.r[s3]);
                c.f[20] = ld32((sp0));
                ld128((sp0 + 48u) & ~15u, c.r[s2]);
                ld128((sp0 + 32u) & ~15u, c.r[s1]);
                ld128((sp0 + 16u) & ~15u, c.r[s0]);
                c.budget -= 9;
                { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 512u);  c.pc = to; return true; }
            }
            c.f[0] = ld32((sp0 + 468u));
            fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[1]));
            c.budget -= 4;
            if ((c.fcr31 & kFpuCondition) != 0) {
                c.budget -= 2;
                c.r[v0].d[0] = 0ull + 0ull;
                c.r[ra].d[0] = ld64((sp0 + 80u));
                c.f[21] = ld32((sp0 + 4u));
                ld128((sp0 + 64u) & ~15u, c.r[s3]);
                c.f[20] = ld32((sp0));
                ld128((sp0 + 48u) & ~15u, c.r[s2]);
                ld128((sp0 + 32u) & ~15u, c.r[s1]);
                ld128((sp0 + 16u) & ~15u, c.r[s0]);
                c.budget -= 9;
                { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 512u);  c.pc = to; return true; }
            }
            c.f[0] = ld32((sp0 + 472u));
            fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[1]));
            c.budget -= 4;
            if ((c.fcr31 & kFpuCondition) != 0) {
                c.budget -= 2;
                c.r[v0].d[0] = 0ull + 0ull;
                c.r[ra].d[0] = ld64((sp0 + 80u));
                c.f[21] = ld32((sp0 + 4u));
                ld128((sp0 + 64u) & ~15u, c.r[s3]);
                c.f[20] = ld32((sp0));
                ld128((sp0 + 48u) & ~15u, c.r[s2]);
                ld128((sp0 + 32u) & ~15u, c.r[s1]);
                ld128((sp0 + 16u) & ~15u, c.r[s0]);
                c.budget -= 9;
                { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 512u);  c.pc = to; return true; }
            }
            c.f[4] = ld32((reg(c, s3) + 20u));
            li(c, a0, sp0 + 112u);
            c.f[0] = ld32((reg(c, s3) + 36u));
            li(c, a1, sp0 + 256u);
            st32((sp0 + 236u), c.f[2]);
            li(c, a2, sp0 + 224u);
            st32((sp0 + 252u), c.f[2]);
            st32((sp0 + 268u), c.f[2]);
            c.f[3] = ld32((reg(c, s3) + 16u));
            c.f[2] = ld32((sp0 + 480u));
            c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[4]);
            st32((sp0 + 244u), c.f[0]);
            c.f[0] = fp::ee::sub(c.fcr31, c.f[2], c.f[3]);
            st32((sp0 + 224u), c.f[0]);
            c.f[0] = ld32((reg(c, s3) + 32u));
            c.f[7] = ld32((reg(c, s3) + 24u));
            c.f[1] = ld32((reg(c, s3) + 40u));
            c.f[6] = ld32((reg(c, s1)));
            c.f[5] = ld32((reg(c, s0)));
            st32((sp0 + 256u), c.f[8]);
            c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[3]);
            c.f[1] = fp::ee::sub(c.fcr31, c.f[1], c.f[7]);
            st32((sp0 + 248u), c.f[1]);
            st32((sp0 + 240u), c.f[0]);
            c.f[6] = fp::ee::sub(c.fcr31, c.f[6], c.f[7]);
            ld128((sp0 + 240u) & ~15u, c.r[v0]);
            c.f[1] = fp::ee::sub(c.fcr31, c.f[5], c.f[4]);
            st32((sp0 + 260u), c.f[8]);
            st32((sp0 + 264u), c.f[8]);
            st32((sp0 + 232u), c.f[6]);
            st128((sp0 + 256u) & ~15u, c.r[v0]);
            c.budget -= 33;
            st32((sp0 + 228u), c.f[1]); CALL(0x00323CF0u, 0x00147144u);
            c.r[v0].sd[0] = sx(0x3F800000u);
            st32((sp0 + 272u), 0u);
            st32((sp0 + 284u), reg(c, v0));
            li(c, a0, sp0 + 288u);
            ld128((sp0 + 112u) & ~15u, c.r[v0]);
            li(c, a1, sp0 + 272u);
            st32((sp0 + 276u), 0u);
            li(c, a2, reg(c, s3) + 48u);
            st32((sp0 + 280u), 0u);
            c.budget -= 11;
            st128((sp0 + 272u) & ~15u, c.r[v0]); CALL(0x00323C90u, 0x00147170u);
            ld128((sp0 + 288u) & ~15u, c.r[v1]);
            c.r[v0].sd[0] = sx(0x3F800000u);
            st32((sp0 + 448u), 0u);
            c.f[2] = reg(c, v0);
            st32((sp0 + 460u), reg(c, v0));
            c.f[3] = 0u;
            c.r[v0].sd[0] = sx(0xBC230000u);
            st32((sp0 + 452u), 0u);
            st32((sp0 + 456u), 0u);
            c.r[v0].d[0] = c.r[v0].d[0] | 55050ull;
            c.f[1] = reg(c, v0);
            st128((sp0 + 448u) & ~15u, c.r[v1]);
            c.f[0] = ld32((sp0 + 448u));
            fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[1]));
            c.budget -= 16;
            if ((c.fcr31 & kFpuCondition) != 0) {
                c.budget -= 2;
                c.r[v0].d[0] = 0ull + 0ull;
                c.r[ra].d[0] = ld64((sp0 + 80u));
                c.f[21] = ld32((sp0 + 4u));
                ld128((sp0 + 64u) & ~15u, c.r[s3]);
                c.f[20] = ld32((sp0));
                ld128((sp0 + 48u) & ~15u, c.r[s2]);
                ld128((sp0 + 32u) & ~15u, c.r[s1]);
                ld128((sp0 + 16u) & ~15u, c.r[s0]);
                c.budget -= 9;
                { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 512u);  c.pc = to; return true; }
            }
            c.f[0] = ld32((sp0 + 452u));
            fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[1]));
            c.budget -= 4;
            if ((c.fcr31 & kFpuCondition) != 0) {
                c.budget -= 2;
                c.r[v0].d[0] = 0ull + 0ull;
                c.r[ra].d[0] = ld64((sp0 + 80u));
                c.f[21] = ld32((sp0 + 4u));
                ld128((sp0 + 64u) & ~15u, c.r[s3]);
                c.f[20] = ld32((sp0));
                ld128((sp0 + 48u) & ~15u, c.r[s2]);
                ld128((sp0 + 32u) & ~15u, c.r[s1]);
                ld128((sp0 + 16u) & ~15u, c.r[s0]);
                c.budget -= 9;
                { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 512u);  c.pc = to; return true; }
            }
            c.f[0] = ld32((sp0 + 456u));
            fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[1]));
            c.budget -= 4;
            if ((c.fcr31 & kFpuCondition) != 0) {
                c.budget -= 2;
                c.r[v0].d[0] = 0ull + 0ull;
                c.r[ra].d[0] = ld64((sp0 + 80u));
                c.f[21] = ld32((sp0 + 4u));
                ld128((sp0 + 64u) & ~15u, c.r[s3]);
                c.f[20] = ld32((sp0));
                ld128((sp0 + 48u) & ~15u, c.r[s2]);
                ld128((sp0 + 32u) & ~15u, c.r[s1]);
                ld128((sp0 + 16u) & ~15u, c.r[s0]);
                c.budget -= 9;
                { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 512u);  c.pc = to; return true; }
            }
            st32((sp0 + 156u), c.f[2]);
            li(c, a0, sp0 + 96u);
            st32((sp0 + 172u), c.f[2]);
            li(c, a1, sp0 + 176u);
            st32((sp0 + 188u), c.f[2]);
            li(c, a2, sp0 + 144u);
            c.f[8] = ld32((reg(c, s3) + 40u));
            c.f[2] = ld32((reg(c, s3) + 8u));
            c.f[5] = ld32((reg(c, s3) + 36u));
            c.f[1] = ld32((reg(c, s3) + 4u));
            c.f[4] = ld32((reg(c, s3) + 32u));
            c.f[0] = ld32((reg(c, s3)));
            c.f[7] = ld32((reg(c, s1)));
            c.f[2] = fp::ee::sub(c.fcr31, c.f[2], c.f[8]);
            c.f[1] = fp::ee::sub(c.fcr31, c.f[1], c.f[5]);
            c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[4]);
            c.f[7] = fp::ee::sub(c.fcr31, c.f[7], c.f[8]);
            st32((sp0 + 176u), c.f[3]);
            st32((sp0 + 180u), c.f[3]);
            st32((sp0 + 184u), c.f[3]);
            c.f[6] = ld32((reg(c, s0)));
            st32((sp0 + 168u), c.f[2]);
            c.f[3] = ld32((sp0 + 480u));
            st32((sp0 + 164u), c.f[1]);
            st32((sp0 + 160u), c.f[0]);
            ld128((sp0 + 160u) & ~15u, c.r[v0]);
            st32((sp0 + 152u), c.f[7]);
            c.f[2] = fp::ee::sub(c.fcr31, c.f[6], c.f[5]);
            c.f[1] = fp::ee::sub(c.fcr31, c.f[3], c.f[4]);
            st128((sp0 + 176u) & ~15u, c.r[v0]);
            st32((sp0 + 148u), c.f[2]);
            c.budget -= 33;
            st32((sp0 + 144u), c.f[1]); CALL(0x00323CF0u, 0x00147254u);
            c.r[v0].sd[0] = sx(0x3F800000u);
            st32((sp0 + 192u), 0u);
            st32((sp0 + 204u), reg(c, v0));
            li(c, a2, reg(c, s3) + 48u);
            ld128((sp0 + 96u) & ~15u, c.r[v0]);
            li(c, a0, sp0 + 208u);
            st32((sp0 + 196u), 0u);
            li(c, a1, sp0 + 192u);
            st32((sp0 + 200u), 0u);
            c.budget -= 11;
            st128((sp0 + 192u) & ~15u, c.r[v0]); CALL(0x00323C90u, 0x00147280u);
            c.r[v0].sd[0] = sx(0x3F800000u);
            st32((sp0 + 432u), 0u);
            st32((sp0 + 444u), reg(c, v0));
            c.r[v0].sd[0] = sx(0xBC230000u);
            st32((sp0 + 436u), 0u);
            c.r[v0].d[0] = c.r[v0].d[0] | 55050ull;
            st32((sp0 + 440u), 0u);
            c.f[1] = reg(c, v0);
            ld128((sp0 + 208u) & ~15u, c.r[v0]);
            st128((sp0 + 432u) & ~15u, c.r[v0]);
            c.f[0] = ld32((sp0 + 432u));
            fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[1]));
            c.budget -= 14;
            if ((c.fcr31 & kFpuCondition) != 0) {
                c.r[v0].d[0] = 0ull + 0ull;
                c.budget -= 1;
                c.r[ra].d[0] = ld64((sp0 + 80u));
                c.f[21] = ld32((sp0 + 4u));
                ld128((sp0 + 64u) & ~15u, c.r[s3]);
                c.f[20] = ld32((sp0));
                ld128((sp0 + 48u) & ~15u, c.r[s2]);
                ld128((sp0 + 32u) & ~15u, c.r[s1]);
                ld128((sp0 + 16u) & ~15u, c.r[s0]);
                c.budget -= 9;
                { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 512u);  c.pc = to; return true; }
            }
            c.f[0] = ld32((sp0 + 436u));
            fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[1]));
            c.budget -= 4;
            if ((c.fcr31 & kFpuCondition) != 0) {
                c.r[v0].d[0] = 0ull + 0ull;
                c.budget -= 1;
                c.r[ra].d[0] = ld64((sp0 + 80u));
                c.f[21] = ld32((sp0 + 4u));
                ld128((sp0 + 64u) & ~15u, c.r[s3]);
                c.f[20] = ld32((sp0));
                ld128((sp0 + 48u) & ~15u, c.r[s2]);
                ld128((sp0 + 32u) & ~15u, c.r[s1]);
                ld128((sp0 + 16u) & ~15u, c.r[s0]);
                c.budget -= 9;
                { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 512u);  c.pc = to; return true; }
            }
            c.f[0] = ld32((sp0 + 440u));
            fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[1]));
            c.budget -= 4;
            if ((c.fcr31 & kFpuCondition) != 0) {
                c.r[v0].d[0] = 0ull + 0ull;
                c.budget -= 1;
                c.r[ra].d[0] = ld64((sp0 + 80u));
                c.f[21] = ld32((sp0 + 4u));
                ld128((sp0 + 64u) & ~15u, c.r[s3]);
                c.f[20] = ld32((sp0));
                ld128((sp0 + 48u) & ~15u, c.r[s2]);
                ld128((sp0 + 32u) & ~15u, c.r[s1]);
                ld128((sp0 + 16u) & ~15u, c.r[s0]);
                c.budget -= 9;
                { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 512u);  c.pc = to; return true; }
            }
            c.budget -= 2;
            if (c.r[s2].d[0] != 0ull) {
                ld128((sp0 + 480u) & ~15u, c.r[v0]);
                st128((reg(c, s2)) & ~15u, c.r[v0]);
                c.f[0] = ld32((reg(c, gp) - 32672u));
                st32((reg(c, s2) + 12u), c.f[0]);
                c.budget -= 4;
            }
            c.budget -= 2;
            li(c, v0, 0u + 1u);
            c.r[ra].d[0] = ld64((sp0 + 80u));
            c.f[21] = ld32((sp0 + 4u));
            ld128((sp0 + 64u) & ~15u, c.r[s3]);
            c.f[20] = ld32((sp0));
            ld128((sp0 + 48u) & ~15u, c.r[s2]);
            ld128((sp0 + 32u) & ~15u, c.r[s1]);
            ld128((sp0 + 16u) & ~15u, c.r[s0]);
            c.budget -= 9;
            { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 512u);  c.pc = to; return true; }
        }
    }
    c.budget -= 2;
    c.r[v0].d[0] = 0ull + 0ull;
    c.r[ra].d[0] = ld64((sp0 + 80u));
    c.f[21] = ld32((sp0 + 4u));
    ld128((sp0 + 64u) & ~15u, c.r[s3]);
    c.f[20] = ld32((sp0));
    ld128((sp0 + 48u) & ~15u, c.r[s2]);
    ld128((sp0 + 32u) & ~15u, c.r[s1]);
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.budget -= 9;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 512u);  c.pc = to; return true; }
}

bool vec4_assign_001474E0(Cpu &c, std::uint32_t) {
    ld128(reg(c, a1) & ~15u, c.r[v1]);
    move(c, v0, a0);
    c.budget -= 4;
    const std::uint32_t back = reg(c, ra);
    st128(reg(c, a0) & ~15u, c.r[v1]);
    c.pc = back;
    return true;
}

// FUN_00147510: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 323CF0, 323F00. Evidencia: traduccion. Confianza: baja.
bool vec_func_00147510(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 160u); sp0 = reg(c, sp);
    c.r[v1].sd[0] = sx(0x3F800000u);
    st64((sp0 + 16u), c.r[ra].d[0]);
    li(c, a1, sp0 + 144u);
    st128((sp0) & ~15u, c.r[s0]);
    li(c, a2, sp0 + 128u);
    c.f[5] = ld32((reg(c, a0) + 24u));
    st32((sp0 + 108u), reg(c, v1));
    c.f[4] = ld32((reg(c, a0) + 8u));
    st32((sp0 + 92u), reg(c, v1));
    c.f[3] = ld32((reg(c, a0) + 20u));
    c.r[s0].d[0] = c.r[a0].d[0] + 0ull;
    c.f[2] = ld32((reg(c, a0) + 4u));
    c.f[1] = ld32((reg(c, a0) + 16u));
    c.f[0] = ld32((reg(c, a0)));
    c.f[4] = fp::ee::sub(c.fcr31, c.f[5], c.f[4]);
    c.f[2] = fp::ee::sub(c.fcr31, c.f[3], c.f[2]);
    st32((sp0 + 144u), 0u);
    st32((sp0 + 148u), 0u);
    st32((sp0 + 152u), 0u);
    st32((sp0 + 156u), reg(c, v1));
    c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
    st32((sp0 + 104u), c.f[4]);
    st32((sp0 + 100u), c.f[2]);
    st32((sp0 + 96u), c.f[0]);
    ld128((sp0 + 96u) & ~15u, c.r[v0]);
    st128((sp0 + 144u) & ~15u, c.r[v0]);
    c.f[5] = ld32((reg(c, a0) + 40u));
    c.f[4] = ld32((reg(c, a0) + 24u));
    c.f[3] = ld32((reg(c, a0) + 36u));
    c.f[2] = ld32((reg(c, a0) + 20u));
    c.f[1] = ld32((reg(c, a0) + 32u));
    c.f[0] = ld32((reg(c, a0) + 16u));
    c.f[4] = fp::ee::sub(c.fcr31, c.f[5], c.f[4]);
    c.f[2] = fp::ee::sub(c.fcr31, c.f[3], c.f[2]);
    st32((sp0 + 140u), reg(c, v1));
    st32((sp0 + 128u), 0u);
    li(c, a0, sp0 + 48u);
    st32((sp0 + 132u), 0u);
    st32((sp0 + 136u), 0u);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
    st32((sp0 + 88u), c.f[4]);
    st32((sp0 + 84u), c.f[2]);
    st32((sp0 + 80u), c.f[0]);
    ld128((sp0 + 80u) & ~15u, c.r[v0]);
    c.budget -= 47;
    st128((sp0 + 128u) & ~15u, c.r[v0]); CALL(0x00323CF0u, 0x001475CCu);
    c.r[v0].sd[0] = sx(0x3F800000u);
    st32((sp0 + 32u), 0u);
    st32((sp0 + 44u), reg(c, v0));
    li(c, a0, sp0 + 32u);
    ld128((sp0 + 48u) & ~15u, c.r[v0]);
    st32((sp0 + 36u), 0u);
    st32((sp0 + 40u), 0u);
    c.budget -= 9;
    st128((sp0 + 32u) & ~15u, c.r[v0]); CALL(0x00323F00u, 0x001475F0u);
    ld128((sp0 + 32u) & ~15u, c.r[v1]);
    st128((reg(c, s0) + 48u) & ~15u, c.r[v1]);
    c.r[ra].d[0] = ld64((sp0 + 16u));
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 6;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 160u);  c.pc = to; return true; }
}

// FUN_00147610: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 323B10, 323C30, 323DD0. Evidencia: traduccion. Confianza: baja.
bool vec_func_00147610(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 208u); sp0 = reg(c, sp);
    c.r[v0].sd[0] = sx(0x3F800000u);
    st64((sp0 + 112u), c.r[ra].d[0]);
    c.f[6] = ld32((reg(c, a0) + 8u));
    st128((sp0 + 96u) & ~15u, c.r[s5]);
    c.f[0] = ld32((reg(c, a1) + 8u));
    st128((sp0 + 80u) & ~15u, c.r[s4]);
    c.f[5] = ld32((reg(c, a0) + 24u));
    st128((sp0 + 64u) & ~15u, c.r[s3]);
    c.f[1] = ld32((reg(c, a0) + 16u));
    st128((sp0 + 48u) & ~15u, c.r[s2]);
    c.f[2] = ld32((reg(c, a0)));
    st128((sp0 + 32u) & ~15u, c.r[s1]);
    c.f[3] = ld32((reg(c, a0) + 20u));
    st128((sp0 + 16u) & ~15u, c.r[s0]);
    c.f[4] = ld32((reg(c, a0) + 4u));
    st32((sp0 + 4u), c.f[21]);
    c.r[s5].d[0] = c.r[a0].d[0] + 0ull;
    st32((sp0), c.f[20]);
    c.r[s4].d[0] = c.r[a1].d[0] + 0ull;
    c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[6]);
    c.r[s3].d[0] = c.r[a2].d[0] + 0ull;
    st32((sp0 + 204u), reg(c, v0));
    c.r[s2].d[0] = 0ull + 0ull;
    st32((sp0 + 188u), reg(c, v0));
    li(c, a0, sp0 + 192u);
    st32((sp0 + 184u), c.f[0]);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[2]);
    st32((sp0 + 192u), c.f[0]);
    c.f[1] = ld32((reg(c, a1) + 4u));
    c.f[0] = ld32((reg(c, a1)));
    c.f[5] = fp::ee::sub(c.fcr31, c.f[5], c.f[6]);
    c.f[3] = fp::ee::sub(c.fcr31, c.f[3], c.f[4]);
    li(c, a1, sp0 + 176u);
    c.f[1] = fp::ee::sub(c.fcr31, c.f[1], c.f[4]);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[2]);
    c.f[20] = c.f[12];
    st32((sp0 + 200u), c.f[5]);
    st32((sp0 + 196u), c.f[3]);
    st32((sp0 + 180u), c.f[1]);
    c.budget -= 42;
    st32((sp0 + 176u), c.f[0]); CALL(0x00323DD0u, 0x001476B8u);
    li(c, s1, sp0 + 196u);
    li(c, s0, sp0 + 200u);
    c.f[3] = ld32((reg(c, s1)));
    li(c, a0, sp0 + 128u);
    c.f[1] = ld32((sp0 + 192u));
    li(c, a1, sp0 + 192u);
    c.f[2] = ld32((reg(c, s0)));
    c.facc = fp::ee::mul(c.fcr31, c.f[3], c.f[3]);
    c.facc = fp::ee::madd(c.fcr31, c.facc, c.f[1], c.f[1]);
    c.f[1] = fp::ee::madd(c.fcr31, c.facc, c.f[2], c.f[2]);
    c.f[12] = fp::ee::div(c.fcr31, c.f[0], c.f[1]);
    c.budget -= 15;
    CALL(0x00323B10u, 0x001476F4u);
    c.r[a2].d[0] = c.r[s5].d[0] + 0ull;
    li(c, a0, sp0 + 144u);
    c.budget -= 4;
    li(c, a1, sp0 + 128u); CALL(0x00323C30u, 0x00147704u);
    c.r[v0].sd[0] = sx(0x3F800000u);
    st32((sp0 + 160u), 0u);
    st32((sp0 + 172u), reg(c, v0));
    c.f[4] = ld32((reg(c, s4) + 4u));
    ld128((sp0 + 144u) & ~15u, c.r[v0]);
    c.f[2] = ld32((reg(c, s4)));
    st32((sp0 + 164u), 0u);
    c.f[6] = ld32((reg(c, s4) + 8u));
    st32((sp0 + 168u), 0u);
    c.f[0] = fp::ee::mul(c.fcr31, c.f[20], c.f[20]);
    st128((sp0 + 160u) & ~15u, c.r[v0]);
    c.f[3] = ld32((sp0 + 164u));
    c.f[1] = ld32((sp0 + 160u));
    c.f[5] = ld32((sp0 + 168u));
    c.f[3] = fp::ee::sub(c.fcr31, c.f[4], c.f[3]);
    c.f[1] = fp::ee::sub(c.fcr31, c.f[2], c.f[1]);
    c.facc = fp::ee::mul(c.fcr31, c.f[3], c.f[3]);
    c.f[5] = fp::ee::sub(c.fcr31, c.f[6], c.f[5]);
    c.facc = fp::ee::madd(c.fcr31, c.facc, c.f[1], c.f[1]);
    c.f[1] = fp::ee::madd(c.fcr31, c.facc, c.f[5], c.f[5]);
    fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
    c.budget -= 23;
    { const bool t = (c.fcr31 & kFpuCondition) != 0;  if (t) { goto L_00147768; } }
L_00147760:;
    c.budget -= 2;
    c.r[v0].d[0] = c.r[s2].d[0] + 0ull;
    c.r[ra].d[0] = ld64((sp0 + 112u));
    c.f[21] = ld32((sp0 + 4u));
    ld128((sp0 + 96u) & ~15u, c.r[s5]);
    c.f[20] = ld32((sp0));
    ld128((sp0 + 80u) & ~15u, c.r[s4]);
    ld128((sp0 + 64u) & ~15u, c.r[s3]);
    ld128((sp0 + 48u) & ~15u, c.r[s2]);
    ld128((sp0 + 32u) & ~15u, c.r[s1]);
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.budget -= 11;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 208u);  c.pc = to; return true; }
L_00147768:;
    li(c, a0, sp0 + 176u);
    c.budget -= 3;
    c.r[a1].d[0] = c.r[a0].d[0] + 0ull; CALL(0x00323DD0u, 0x00147774u);
    c.f[21] = c.f[0];
    li(c, a0, sp0 + 192u);
    c.budget -= 4;
    li(c, a1, sp0 + 176u); CALL(0x00323DD0u, 0x00147784u);
    c.f[1] = c.f[0] ^ fp::kSign;
    c.f[0] = fp::ee::mul(c.fcr31, c.f[1], c.f[1]);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[21]);
    c.f[3] = 0u;
    c.facc = fp::ee::add(c.fcr31, c.f[3], c.f[0]);
    c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[20], c.f[20]);
    fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[3]));
    c.budget -= 10;
    { const bool t = (c.fcr31 & kFpuCondition) != 0;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00147760u | kUnwind; return true; } goto L_00147760; } }
    c.f[2] = fp::ee::sqrt(c.fcr31, c.f[0]);
    c.f[0] = c.f[1] ^ fp::kSign;
    c.f[1] = fp::ee::add(c.fcr31, c.f[0], c.f[2]);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[2]);
    fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[3]));
    c.budget -= 9;
    if (!(!(c.fcr31 & kFpuCondition))) {
        fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[3]));
        c.budget -= 3;
        { const bool t = (c.fcr31 & kFpuCondition) != 0;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00147760u | kUnwind; return true; } goto L_00147760; } }
    }
    c.f[3] = ld32((sp0 + 180u));
    c.f[0] = ld32((sp0 + 176u));
    c.f[1] = ld32((sp0 + 184u));
    c.f[5] = ld32((reg(c, s1)));
    c.f[2] = ld32((sp0 + 192u));
    c.f[4] = ld32((reg(c, s0)));
    c.facc = fp::ee::mul(c.fcr31, c.f[3], c.f[3]);
    c.facc = fp::ee::madd(c.fcr31, c.facc, c.f[0], c.f[0]);
    c.f[1] = fp::ee::madd(c.fcr31, c.facc, c.f[1], c.f[1]);
    c.facc = fp::ee::mul(c.fcr31, c.f[5], c.f[5]);
    c.facc = fp::ee::madd(c.fcr31, c.facc, c.f[2], c.f[2]);
    c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[4], c.f[4]);
    fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
    c.budget -= 15;
    { const bool t = !(c.fcr31 & kFpuCondition);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00147760u | kUnwind; return true; } goto L_00147760; } }
    ld128((sp0 + 160u) & ~15u, c.r[v0]);
    c.r[s2].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.budget -= 4;
    st128((reg(c, s3)) & ~15u, c.r[v0]);
    if (c.budget < 0 && preempt(c)) { c.pc = 0x00147760u | kUnwind; return true; }
    c.budget -= 2;
    c.r[v0].d[0] = c.r[s2].d[0] + 0ull;
    c.r[ra].d[0] = ld64((sp0 + 112u));
    c.f[21] = ld32((sp0 + 4u));
    ld128((sp0 + 96u) & ~15u, c.r[s5]);
    c.f[20] = ld32((sp0));
    ld128((sp0 + 80u) & ~15u, c.r[s4]);
    ld128((sp0 + 64u) & ~15u, c.r[s3]);
    ld128((sp0 + 48u) & ~15u, c.r[s2]);
    ld128((sp0 + 32u) & ~15u, c.r[s1]);
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.budget -= 11;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 208u);  c.pc = to; return true; }
}

// FUN_00147860: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: ninguna. Evidencia: traduccion. Confianza: baja.
bool vec_func_00147860(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    const std::uint32_t sp0 = reg(c, sp);
    li(c, a1, ld32((reg(c, a1) + 12u)));
    c.r[v1].sd[0] = sx(0x3F800000u);
    st32((reg(c, a0)), 0u);
    st32((reg(c, a0) + 4u), 0u);
    st32((reg(c, a0) + 8u), 0u);
    st32((reg(c, a0) + 12u), reg(c, v1));
    ld128((reg(c, a1) + 16u) & ~15u, c.r[v1]);
    c.budget -= 9;
    { const std::uint32_t to = reg(c, ra); st128((reg(c, a0)) & ~15u, c.r[v1]);  c.pc = to; return true; }
}

// FUN_00147890: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 323E30. Evidencia: traduccion. Confianza: baja.
bool vec_func_00147890(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 176u); sp0 = reg(c, sp);
    li(c, v0, ld32((reg(c, a0) + 4u)));
    st64((sp0 + 128u), c.r[ra].d[0]);
    c.r[v1].sd[0] = sx(0x3F800000u);
    st128((sp0 + 112u) & ~15u, c.r[s6]);
    st128((sp0 + 96u) & ~15u, c.r[s5]);
    st128((sp0 + 80u) & ~15u, c.r[s4]);
    c.r[s5].d[0] = c.r[a0].d[0] + 0ull;
    st128((sp0 + 64u) & ~15u, c.r[s3]);
    c.r[s4].d[0] = 0ull + 0ull;
    st128((sp0 + 48u) & ~15u, c.r[s2]);
    li(c, s3, sp0 + 164u);
    st128((sp0 + 32u) & ~15u, c.r[s1]);
    li(c, s2, sp0 + 168u);
    st128((sp0 + 16u) & ~15u, c.r[s0]);
    c.r[at].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
    st32((sp0), c.f[20]);
    st32((sp0 + 160u), 0u);
    c.f[20] = 0u;
    st32((reg(c, s3)), 0u);
    st32((reg(c, s2)), 0u);
    c.budget -= 23;
    { const bool t = c.r[at].d[0] == 0ull; st32((sp0 + 172u), reg(c, v1));
        if (!t) {
            li(c, s1, sp0 + 148u);
            li(c, s0, sp0 + 152u);
            li(c, s6, sp0 + 156u);
            c.budget -= 3;
            { bool again;
            do {
                li(c, v0, ld32((reg(c, s5) + 12u)));
                c.r[a0].d[0] = c.r[s4].d[0] & 65535ull;
                li(c, v1, reg(c, a0) << 6);
                c.budget -= 5;
                { const bool t = c.r[a0].d[0] != 0ull; li(c, v1, reg(c, v0) + reg(c, v1));
                    if (t) {
                        c.f[5] = ld32((reg(c, s2)));
                        c.r[v0].sd[0] = sx(0x3F800000u);
                        c.f[4] = ld32((reg(c, v1) + 24u));
                        li(c, a0, sp0 + 144u);
                        c.f[0] = ld32((sp0 + 160u));
                        c.f[1] = ld32((reg(c, v1) + 16u));
                        c.f[2] = ld32((reg(c, v1) + 20u));
                        c.f[3] = ld32((reg(c, s3)));
                        c.f[4] = fp::ee::sub(c.fcr31, c.f[5], c.f[4]);
                        st32((reg(c, s6)), reg(c, v0));
                        c.f[2] = fp::ee::sub(c.fcr31, c.f[3], c.f[2]);
                        c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
                        st32((sp0 + 144u), c.f[0]);
                        st32((reg(c, s1)), c.f[2]);
                        c.budget -= 16;
                        st32((reg(c, s0)), c.f[4]); CALL(0x00323E30u, 0x00147978u);
                        c.budget -= 2;
                        { const bool t = 0ull == 0ull; c.f[20] = fp::ee::add(c.fcr31, c.f[20], c.f[0]);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00147918u | kUnwind; return true; } goto L_00147918; } }
                    }
                }
                ld128((reg(c, v1) + 16u) & ~15u, c.r[v0]);
                st128((sp0 + 160u) & ~15u, c.r[v0]);
                c.budget -= 3;
L_00147918:;
                li(c, v0, reg(c, s4) + 1u);
                c.r[s4].d[0] = c.r[v0].d[0] & 65535ull;
                li(c, v0, ld32((reg(c, s5) + 4u)));
                c.r[v0].d[0] = c.r[s4].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
                c.budget -= 6;
                again = c.r[v0].d[0] != 0ull;
                if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x001478F8u | kUnwind; return true; } }
            } while (again); }
        }
    }
    c.budget -= 2;
    c.f[0] = c.f[20];
    c.r[ra].d[0] = ld64((sp0 + 128u));
    ld128((sp0 + 112u) & ~15u, c.r[s6]);
    c.f[20] = ld32((sp0));
    ld128((sp0 + 96u) & ~15u, c.r[s5]);
    ld128((sp0 + 80u) & ~15u, c.r[s4]);
    ld128((sp0 + 64u) & ~15u, c.r[s3]);
    ld128((sp0 + 48u) & ~15u, c.r[s2]);
    ld128((sp0 + 32u) & ~15u, c.r[s1]);
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.budget -= 11;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 176u);  c.pc = to; return true; }
}

// FUN_001479B0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 323B10, 323C30. Evidencia: traduccion. Confianza: baja.
bool vec_func_001479B0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 240u); sp0 = reg(c, sp);
    st64((sp0 + 80u), c.r[ra].d[0]);
    st128((sp0 + 64u) & ~15u, c.r[s3]);
    c.r[s3].d[0] = c.r[a0].d[0] + 0ull;
    st128((sp0 + 48u) & ~15u, c.r[s2]);
    li(c, a0, ld32((reg(c, a1))));
    c.r[s2].d[0] = c.r[a1].d[0] + 0ull;
    st128((sp0 + 32u) & ~15u, c.r[s1]);
    st128((sp0 + 16u) & ~15u, c.r[s0]);
    st32((sp0 + 8u), c.f[22]);
    st32((sp0 + 4u), c.f[21]);
    c.budget -= 13;
    { const bool t = c.r[a0].d[0] == 0ull; st32((sp0), c.f[20]);
        if (t) {
            st32((reg(c, s3)), 0u);
            c.r[v1].sd[0] = sx(0x3F800000u);
            st32((reg(c, s3) + 4u), 0u);
            st32((reg(c, s3) + 8u), 0u);
            c.budget -= 6;
            st32((reg(c, s3) + 12u), reg(c, v1));
        } else {
            li(c, v1, 0u + 1u);
            c.budget -= 3;
            if (c.r[a0].d[0] == c.r[v1].d[0]) {
                li(c, a0, ld32((reg(c, s2) + 12u)));
                c.r[v1].sd[0] = sx(0x3F800000u);
                st32((reg(c, s3)), 0u);
                st32((reg(c, s3) + 4u), 0u);
                st32((reg(c, s3) + 8u), 0u);
                st32((reg(c, s3) + 12u), reg(c, v1));
                ld128((reg(c, a0) + 16u) & ~15u, c.r[v1]);
                c.budget -= 9;
                st128((reg(c, s3)) & ~15u, c.r[v1]);
            } else {
                c.r[v0].sd[0] = sx(0x3F800000u);
                c.f[0] = reg(c, v0);
                fpu_compare(c, fp::key(c.f[12]) <= fp::key(c.f[0]));
                c.budget -= 6;
                if ((c.fcr31 & kFpuCondition) == 0) {
                    c.f[12] = c.f[0];
                    c.budget -= 1;
                }
                li(c, v0, 0u - 1u);
                c.budget -= 3;
                { const bool t = c.r[a2].d[0] == c.r[v0].d[0];  if (t) { goto L_00147B4C; } }
L_00147A18:;
                c.r[v1].sd[0] = sx(0x3F800000u);
                c.r[v0].sd[0] = sx(0x40400000u);
                c.f[1] = reg(c, v1);
                c.f[0] = reg(c, v0);
                c.f[2] = fp::ee::sub(c.fcr31, c.f[1], c.f[12]);
                li(c, v1, reg(c, a2) + 1u);
                li(c, v0, ld32((reg(c, s2))));
                c.f[1] = fp::ee::mul(c.fcr31, c.f[0], c.f[12]);
                c.f[3] = fp::ee::mul(c.fcr31, c.f[12], c.f[12]);
                c.f[0] = fp::ee::mul(c.fcr31, c.f[0], c.f[2]);
                c.f[21] = fp::ee::mul(c.fcr31, c.f[3], c.f[0]);
                c.f[0] = fp::ee::mul(c.fcr31, c.f[2], c.f[2]);
                c.f[20] = fp::ee::mul(c.fcr31, c.f[3], c.f[12]);
                c.f[22] = fp::ee::mul(c.fcr31, c.f[1], c.f[0]);
                c.budget -= 17;
                { const bool t = c.r[v1].d[0] != c.r[v0].d[0]; c.f[12] = fp::ee::mul(c.fcr31, c.f[0], c.f[2]);
                    if (!t) {
                        c.r[v1].d[0] = 0ull + 0ull;
                        c.budget -= 1;
                    }
                }
                li(c, v0, ld32((reg(c, s2) + 12u)));
                li(c, s0, reg(c, a2) << 6);
                li(c, s1, reg(c, v1) << 6);
                li(c, a0, sp0 + 144u);
                li(c, v0, reg(c, v0) + reg(c, s0));
                c.budget -= 7;
                li(c, a1, reg(c, v0) + 16u); CALL(0x00323B10u, 0x00147A7Cu);
                li(c, v0, ld32((reg(c, s2) + 12u)));
                c.f[12] = c.f[22];
                li(c, a0, sp0 + 128u);
                c.budget -= 5;
                li(c, a1, reg(c, v0) + reg(c, s0)); CALL(0x00323B10u, 0x00147A90u);
                li(c, a0, sp0 + 160u);
                li(c, a1, sp0 + 144u);
                c.budget -= 4;
                li(c, a2, sp0 + 128u); CALL(0x00323C30u, 0x00147AA0u);
                li(c, v0, ld32((reg(c, s2) + 12u)));
                c.f[12] = c.f[21];
                li(c, a0, sp0 + 112u);
                li(c, v0, reg(c, v0) + reg(c, s1));
                c.budget -= 6;
                li(c, a1, reg(c, v0) + 32u); CALL(0x00323B10u, 0x00147AB8u);
                li(c, a0, sp0 + 176u);
                li(c, a1, sp0 + 160u);
                c.budget -= 4;
                li(c, a2, sp0 + 112u); CALL(0x00323C30u, 0x00147AC8u);
                li(c, v0, ld32((reg(c, s2) + 12u)));
                c.f[12] = c.f[20];
                li(c, a0, sp0 + 96u);
                li(c, v0, reg(c, v0) + reg(c, s1));
                c.budget -= 6;
                li(c, a1, reg(c, v0) + 16u); CALL(0x00323B10u, 0x00147AE0u);
                li(c, a0, sp0 + 192u);
                li(c, a1, sp0 + 176u);
                c.budget -= 4;
                li(c, a2, sp0 + 96u); CALL(0x00323C30u, 0x00147AF0u);
                ld128((sp0 + 192u) & ~15u, c.r[v1]);
                c.r[a0].sd[0] = sx(0x3F800000u);
                st32((reg(c, s3)), 0u);
                st32((reg(c, s3) + 4u), 0u);
                st32((reg(c, s3) + 8u), 0u);
                st32((reg(c, s3) + 12u), reg(c, a0));
                c.budget -= 8;
                st128((reg(c, s3)) & ~15u, c.r[v1]);
                c.r[ra].d[0] = ld64((sp0 + 80u));
                c.f[22] = ld32((sp0 + 8u));
                ld128((sp0 + 64u) & ~15u, c.r[s3]);
                c.f[21] = ld32((sp0 + 4u));
                ld128((sp0 + 48u) & ~15u, c.r[s2]);
                c.f[20] = ld32((sp0));
                ld128((sp0 + 32u) & ~15u, c.r[s1]);
                ld128((sp0 + 16u) & ~15u, c.r[s0]);
                c.budget -= 10;
                { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 240u);  c.pc = to; return true; }
L_00147B4C:;
                li(c, v1, ld32((reg(c, s2) + 8u)));
                li(c, v0, 0u + 1u);
                c.budget -= 4;
                { const bool t = c.r[v1].d[0] == c.r[v0].d[0]; c.r[a1].d[0] = 0ull + 0ull;
                    if (!t) {
                        c.budget -= 2;
                        if (c.r[v1].d[0] != 0ull) {
                            c.budget -= 2;
                        } else {
                            c.budget -= 2;
                            li(c, a1, reg(c, a0) - 1u);
                        }
                    } else {
                        c.r[a1].d[0] = c.r[a0].d[0] + 0ull;
                        c.budget -= 1;
                    }
                }
                c.f[0] = reg(c, a1);
                c.r[v0].sd[0] = sx(0x3F800000u);
                c.f[2] = reg(c, v0);
                c.r[a2].d[0] = 0ull + 0ull;
                c.f[0] = fp::cvt_s_w(c.f[0]);
                c.f[12] = fp::ee::mul(c.fcr31, c.f[12], c.f[0]);
                c.f[0] = 0u;
                c.budget -= 7;
                for (;;) {
                    c.f[1] = fp::ee::sub(c.fcr31, c.f[12], c.f[2]);
                    fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
                    c.budget -= 4;
                    if ((c.fcr31 & kFpuCondition) == 0) {
                        c.f[12] = c.f[1];
                        c.budget -= 3;
                        li(c, a2, reg(c, a2) + 1u);
                        if (c.budget < 0 && preempt(c)) { c.pc = 0x00147B94u | kUnwind; return true; } continue;
                    }
                    break;
                }
                c.r[v0].d[0] = c.r[a2].sd[0] < c.r[a1].sd[0] ? 1ull : 0ull;
                c.budget -= 3;
                { const bool t = c.r[v0].d[0] != 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00147A18u | kUnwind; return true; } goto L_00147A18; } }
                li(c, a2, reg(c, a1) - 1u);
                c.budget -= 3;
                { const bool t = 0ull == 0ull; c.f[12] = c.f[2];  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00147A18u | kUnwind; return true; } goto L_00147A18; } }
            }
        }
    }
    c.r[ra].d[0] = ld64((sp0 + 80u));
    c.f[22] = ld32((sp0 + 8u));
    ld128((sp0 + 64u) & ~15u, c.r[s3]);
    c.f[21] = ld32((sp0 + 4u));
    ld128((sp0 + 48u) & ~15u, c.r[s2]);
    c.f[20] = ld32((sp0));
    ld128((sp0 + 32u) & ~15u, c.r[s1]);
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.budget -= 10;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 240u);  c.pc = to; return true; }
}

// FUN_00147BF0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 323B10. Evidencia: traduccion. Confianza: baja.
bool vec_func_00147BF0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 192u); sp0 = reg(c, sp);
    li(c, a2, reg(c, a1) - 1u);
    st64((sp0 + 48u), c.r[ra].d[0]);
    li(c, v1, reg(c, a1) + 1u);
    st128((sp0 + 32u) & ~15u, c.r[s2]);
    st128((sp0 + 16u) & ~15u, c.r[s1]);
    c.budget -= 8;
    { const bool t = c.r[a2].sd[0] < 0; st128((sp0) & ~15u, c.r[s0]);
        if (t) {
            li(c, v0, ld32((reg(c, a0))));
            c.budget -= 3;
            li(c, a2, reg(c, v0) - 1u);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x00147C10u | kUnwind; return true; }
        }
    }
    li(c, v0, ld32((reg(c, a0))));
    c.r[v0].d[0] = c.r[v1].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
    c.budget -= 4;
    if (c.r[v0].d[0] == 0ull) {
        c.r[v1].d[0] = 0ull + 0ull;
        c.budget -= 1;
    }
    li(c, a3, ld32((reg(c, a0) + 12u)));
    li(c, a2, reg(c, a2) << 6);
    li(c, v1, reg(c, v1) << 6);
    c.r[v0].sd[0] = sx(0x3F800000u);
    li(c, s1, reg(c, a3) + reg(c, a2));
    li(c, s0, reg(c, a3) + reg(c, v1));
    c.f[5] = ld32((reg(c, s1) + 24u));
    li(c, a0, reg(c, a1) << 6);
    c.f[4] = ld32((reg(c, s0) + 24u));
    li(c, s2, reg(c, a3) + reg(c, a0));
    c.f[3] = ld32((reg(c, s1) + 20u));
    li(c, a1, sp0 + 128u);
    c.f[2] = ld32((reg(c, s0) + 20u));
    c.f[1] = ld32((reg(c, s1) + 16u));
    c.f[0] = ld32((reg(c, s0) + 16u));
    c.f[4] = fp::ee::sub(c.fcr31, c.f[5], c.f[4]);
    c.f[2] = fp::ee::sub(c.fcr31, c.f[3], c.f[2]);
    st32((sp0 + 140u), reg(c, v0));
    c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
    st32((sp0 + 136u), c.f[4]);
    st32((sp0 + 132u), c.f[2]);
    st32((sp0 + 128u), c.f[0]);
    c.f[12] = ld32((reg(c, s2) + 48u));
    c.budget -= 25;
    li(c, a0, sp0 + 144u); CALL(0x00323B10u, 0x00147C88u);
    ld128((sp0 + 144u) & ~15u, c.r[v0]);
    c.r[v1].sd[0] = sx(0x3F800000u);
    st32((sp0 + 160u), 0u);
    c.f[5] = ld32((reg(c, s2) + 24u));
    st32((sp0 + 164u), 0u);
    c.f[3] = ld32((reg(c, s2) + 20u));
    st32((sp0 + 168u), 0u);
    c.f[1] = ld32((reg(c, s2) + 16u));
    st32((sp0 + 172u), reg(c, v1));
    li(c, a0, sp0 + 80u);
    st32((sp0 + 188u), reg(c, v1));
    st128((sp0 + 160u) & ~15u, c.r[v0]);
    c.f[4] = ld32((sp0 + 168u));
    c.f[2] = ld32((sp0 + 164u));
    c.f[0] = ld32((sp0 + 160u));
    c.f[4] = fp::ee::add(c.fcr31, c.f[5], c.f[4]);
    c.f[2] = fp::ee::add(c.fcr31, c.f[3], c.f[2]);
    c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
    st32((sp0 + 184u), c.f[4]);
    st32((sp0 + 180u), c.f[2]);
    st32((sp0 + 176u), c.f[0]);
    ld128((sp0 + 176u) & ~15u, c.r[v0]);
    st128((reg(c, s2) + 32u) & ~15u, c.r[v0]);
    c.f[5] = ld32((reg(c, s0) + 24u));
    c.f[4] = ld32((reg(c, s1) + 24u));
    c.f[3] = ld32((reg(c, s0) + 20u));
    c.f[2] = ld32((reg(c, s1) + 20u));
    c.f[1] = ld32((reg(c, s0) + 16u));
    c.f[0] = ld32((reg(c, s1) + 16u));
    c.f[4] = fp::ee::sub(c.fcr31, c.f[5], c.f[4]);
    c.f[2] = fp::ee::sub(c.fcr31, c.f[3], c.f[2]);
    st32((sp0 + 76u), reg(c, v1));
    c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
    st32((sp0 + 72u), c.f[4]);
    st32((sp0 + 68u), c.f[2]);
    st32((sp0 + 64u), c.f[0]);
    c.f[12] = ld32((reg(c, s2) + 52u));
    c.budget -= 39;
    li(c, a1, sp0 + 64u); CALL(0x00323B10u, 0x00147D24u);
    c.r[v1].sd[0] = sx(0x3F800000u);
    st32((sp0 + 96u), 0u);
    st32((sp0 + 108u), reg(c, v1));
    c.f[5] = ld32((reg(c, s2) + 24u));
    st32((sp0 + 124u), reg(c, v1));
    c.f[3] = ld32((reg(c, s2) + 20u));
    ld128((sp0 + 80u) & ~15u, c.r[v1]);
    c.f[1] = ld32((reg(c, s2) + 16u));
    st32((sp0 + 100u), 0u);
    st32((sp0 + 104u), 0u);
    st128((sp0 + 96u) & ~15u, c.r[v1]);
    c.f[4] = ld32((sp0 + 104u));
    c.f[2] = ld32((sp0 + 100u));
    c.f[0] = ld32((sp0 + 96u));
    c.f[4] = fp::ee::add(c.fcr31, c.f[5], c.f[4]);
    c.f[2] = fp::ee::add(c.fcr31, c.f[3], c.f[2]);
    c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
    st32((sp0 + 120u), c.f[4]);
    st32((sp0 + 116u), c.f[2]);
    st32((sp0 + 112u), c.f[0]);
    ld128((sp0 + 112u) & ~15u, c.r[v1]);
    c.budget -= 23;
    st128((reg(c, s2)) & ~15u, c.r[v1]);
    c.r[ra].d[0] = ld64((sp0 + 48u));
    ld128((sp0 + 32u) & ~15u, c.r[s2]);
    ld128((sp0 + 16u) & ~15u, c.r[s1]);
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 6;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 192u);  c.pc = to; return true; }
}

// FUN_00147DB0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 147BF0. Evidencia: traduccion. Confianza: baja.
bool vec_func_00147DB0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 32u); sp0 = reg(c, sp);
    li(c, v1, 0u + 1u);
    st64((sp0 + 16u), c.r[ra].d[0]);
    st128((sp0) & ~15u, c.r[s0]);
    li(c, a1, ld32((reg(c, a0) + 8u)));
    c.budget -= 7;
    { const bool t = c.r[a1].d[0] == c.r[v1].d[0]; c.r[s0].d[0] = c.r[a0].d[0] + 0ull;
        if (!t) {
            c.budget -= 2;
            if (c.r[a1].d[0] != 0ull) {
                c.budget -= 2;
                li(c, v1, 0u + 1u);
                st8((reg(c, s0) + 17u), static_cast<std::uint8_t>(reg(c, v1)));
                c.r[ra].d[0] = ld64((sp0 + 16u));
                ld128((sp0) & ~15u, c.r[s0]);
                c.budget -= 5;
                { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 32u);  c.pc = to; return true; }
            }
            li(c, a0, ld32((reg(c, s0) + 12u)));
            ld128((reg(c, a0) + 16u) & ~15u, c.r[v1]);
            st128((reg(c, a0) + 32u) & ~15u, c.r[v1]);
            ld128((reg(c, a0) + 16u) & ~15u, c.r[v1]);
            st128((reg(c, a0)) & ~15u, c.r[v1]);
            li(c, a0, ld32((reg(c, s0))));
            li(c, v1, ld32((reg(c, s0) + 12u)));
            li(c, a0, reg(c, a0) - 1u);
            li(c, a0, reg(c, a0) << 6);
            li(c, a0, reg(c, v1) + reg(c, a0));
            ld128((reg(c, a0) + 16u) & ~15u, c.r[v1]);
            st128((reg(c, a0) + 32u) & ~15u, c.r[v1]);
            ld128((reg(c, a0) + 16u) & ~15u, c.r[v1]);
            c.budget -= 15;
            st128((reg(c, a0)) & ~15u, c.r[v1]);
        } else {
            c.budget -= 2;
            c.r[a1].d[0] = 0ull + 0ull; CALL(0x00147BF0u, 0x00147E20u);
            li(c, v0, ld32((reg(c, s0))));
            c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
            c.budget -= 4;
            li(c, a1, reg(c, v0) - 1u); CALL(0x00147BF0u, 0x00147E30u);
        }
    }
    li(c, v1, 0u + 1u);
    c.budget -= 1;
    st8((reg(c, s0) + 17u), static_cast<std::uint8_t>(reg(c, v1)));
    c.r[ra].d[0] = ld64((sp0 + 16u));
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 5;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 32u);  c.pc = to; return true; }
}

// FUN_00147E60: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 147BF0. Evidencia: traduccion. Confianza: baja.
bool vec_func_00147E60(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 32u); sp0 = reg(c, sp);
    ld128((reg(c, a1)) & ~15u, c.r[v1]);
    st64((sp0 + 16u), c.r[ra].d[0]);
    st128((sp0) & ~15u, c.r[s0]);
    li(c, a2, ld32((reg(c, a0))));
    c.r[s0].d[0] = c.r[a0].d[0] + 0ull;
    li(c, a1, ld32((reg(c, a0) + 12u)));
    li(c, a2, reg(c, a2) << 6);
    li(c, a1, reg(c, a1) + reg(c, a2));
    st128((reg(c, a1) + 32u) & ~15u, c.r[v1]);
    st128((reg(c, a1) + 16u) & ~15u, c.r[v1]);
    st128((reg(c, a1)) & ~15u, c.r[v1]);
    st32((reg(c, a1) + 48u), c.f[12]);
    st32((reg(c, a1) + 52u), c.f[13]);
    li(c, a1, ld32((reg(c, a0))));
    li(c, v1, reg(c, a1) + 1u);
    c.r[at].d[0] = c.r[a1].sd[0] < 2ll ? 1ull : 0ull;
    c.budget -= 19;
    { const bool t = c.r[at].d[0] == 0ull; st32((reg(c, a0)), reg(c, v1));
        if (t) {
            c.budget -= 2;
            li(c, a1, reg(c, a1) - 1u); CALL(0x00147BF0u, 0x00147EBCu);
            c.budget -= 2;
            if (c.budget < 0 && preempt(c)) { c.pc = 0x00147EACu | kUnwind; return true; }
        }
    }
    c.budget -= 2;
    st8((reg(c, s0) + 17u), static_cast<std::uint8_t>(0u));
    c.r[ra].d[0] = ld64((sp0 + 16u));
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 4;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 32u);  c.pc = to; return true; }
}

// *out = *(a1 + Off) (Vec4), despues de escribir (0, 0, 0, 1) en out como el original; a1 queda en 1.0f.
// Instancias: FUN_0014ECA0 (Off 512) y FUN_001E4330 (Off 48). Las hermanas con otro orden de registros van aparte:
// FUN_0016AA80 (vec4_assign_with_origin_first_0016AA80), FUN_0014DA00 (vec4_get_from_child_224) y FUN_00159EF0 (vec4_get_from_child_192).
template <std::uint32_t Off, int Budget>
bool vec4_get_at(Cpu &c, std::uint32_t) {
    ld128((reg(c, a1) + Off) & ~15u, c.r[v1]);
    st32(reg(c, a0), 0u);
    st32(reg(c, a0) + 4u, 0u);
    st32(reg(c, a0) + 8u, 0u);
    li(c, a1, 0x3F800000u);
    st32(reg(c, a0) + 12u, reg(c, a1));
    c.budget -= Budget;
    const std::uint32_t back = reg(c, ra);
    st128(reg(c, a0) & ~15u, c.r[v1]);
    c.pc = back;
    return true;
}

// FUN_00159920: *out = *src (Mat4) y devuelve out (a0 = out, a1 = src). Pasa por t0, a3, a2 y v1.
bool mat4_copy_plain_00159920(Cpu &c, std::uint32_t) {
    const Mat4 src{reg(c, a1)}, out{reg(c, a0)};
    ld128(src.row(0).at & ~15u, c.r[t0]);
    move(c, v0, a0);
    ld128(src.row(1).at & ~15u, c.r[a3]);
    ld128(src.row(2).at & ~15u, c.r[a2]);
    ld128(src.row(3).at & ~15u, c.r[v1]);
    st128(out.row(0).at & ~15u, c.r[t0]);
    st128(out.row(1).at & ~15u, c.r[a3]);
    st128(out.row(2).at & ~15u, c.r[a2]);
    c.budget -= 10;
    const std::uint32_t back = reg(c, ra);
    st128(out.row(3).at & ~15u, c.r[v1]);
    c.pc = back;
    return true;
}

bool vec4_assign_with_origin_first_0016AA80(Cpu &c, std::uint32_t) {  // FUN_0016AA80
    ld128(reg(c, a1) & ~15u, c.r[v1]);
    move(c, v0, a0);
    st32(reg(c, a0), 0u);
    st32(reg(c, a0) + 4u, 0u);
    st32(reg(c, a0) + 8u, 0u);
    li(c, a1, 0x3F800000u);
    st32(reg(c, a0) + 12u, reg(c, a1));
    c.budget -= 9;
    const std::uint32_t back = reg(c, ra);
    st128(reg(c, a0) & ~15u, c.r[v1]);
    c.pc = back;
    return true;
}

// FUN_00198E10: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 322740, 322CE0. Evidencia: traduccion. Confianza: baja.
bool vec_func_00198E10(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 96u); sp0 = reg(c, sp);
    st64((sp0 + 16u), c.r[ra].d[0]);
    st128((sp0) & ~15u, c.r[s0]);
    c.r[s0].d[0] = c.r[a0].d[0] + 0ull;
    c.budget -= 6;
    li(c, a0, sp0 + 32u); CALL(0x00322740u, 0x00198E28u);
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x00322CE0u, 0x00198E30u);
    li(c, a0, sp0 + 32u);
    ld128((reg(c, a0)) & ~15u, c.r[v1]);
    st128((reg(c, s0)) & ~15u, c.r[v1]);
    ld128((reg(c, a0) + 16u) & ~15u, c.r[v1]);
    st128((reg(c, s0) + 16u) & ~15u, c.r[v1]);
    ld128((reg(c, a0) + 32u) & ~15u, c.r[v1]);
    st128((reg(c, s0) + 32u) & ~15u, c.r[v1]);
    ld128((reg(c, a0) + 48u) & ~15u, c.r[v1]);
    st128((reg(c, s0) + 48u) & ~15u, c.r[v1]);
    c.r[ra].d[0] = ld64((sp0 + 16u));
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 13;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 96u);  c.pc = to; return true; }
}

// FUN_0019D5E0 y FUN_0019D610: *out = (x, y, z, 0) y (x, y, z, 1) con xyz leidos de los tres floats en *src (a0 = out, a1 = src).
// Evidencia: traduccion. Confianza: media.
bool vec4_from_vec3_w0_0019D5E0(Cpu &c, std::uint32_t) {
    li(c, sp, reg(c, sp) - 16u);
    c.f[2] = ld32(reg(c, a1) + 8u);
    st32(reg(c, sp) + 12u, 0u);
    c.f[1] = ld32(reg(c, a1) + 4u);
    c.f[0] = ld32(reg(c, a1));
    st32(reg(c, sp) + 8u, c.f[2]);
    st32(reg(c, sp) + 4u, c.f[1]);
    st32(reg(c, sp), c.f[0]);
    ld128(reg(c, sp) & ~15u, c.r[v1]);
    st128(reg(c, a0) & ~15u, c.r[v1]);
    c.budget -= 12;
    return leave(c, 16);
}

bool vec4_from_vec3_w1_0019D610(Cpu &c, std::uint32_t) {
    li(c, sp, reg(c, sp) - 16u);
    li(c, v1, 0x3F800000u);
    c.f[2] = ld32(reg(c, a1) + 8u);
    st32(reg(c, sp) + 12u, reg(c, v1));
    c.f[1] = ld32(reg(c, a1) + 4u);
    c.f[0] = ld32(reg(c, a1));
    st32(reg(c, sp) + 8u, c.f[2]);
    st32(reg(c, sp) + 4u, c.f[1]);
    st32(reg(c, sp), c.f[0]);
    ld128(reg(c, sp) & ~15u, c.r[v1]);
    st128(reg(c, a0) & ~15u, c.r[v1]);
    c.budget -= 13;
    return leave(c, 16);
}

// *(a0 + Off) = *a1 y despues llama a `target`(a0, ...) (FUN_0019EE20: 336 -> 0x21C6F0; FUN_0019DC10: 1296 -> 0x21DAF0;
// FUN_0025B4B0: 0 -> 0x25B890). Confianza: baja.
template <std::uint32_t Off>
bool set_vec4_then_call(Cpu &c, std::uint32_t depth, std::uint32_t target, std::uint32_t back) {
    li(c, sp, reg(c, sp) - 16u);
    ld128(reg(c, a1) & ~15u, c.r[v0]);
    st64(reg(c, sp), c.r[ra].d[0]);
    c.budget -= 5;
    st128((reg(c, a0) + Off) & ~15u, c.r[v0]);
    CALL(target, back);
    restore_ra(c, 0);
    c.budget -= 3;
    return leave(c, 16);
}

bool set_vec4_336_then_call(Cpu &c, std::uint32_t d) { return set_vec4_then_call<336>(c, d, 0x0021C6F0u, 0x0019EE34u); }

bool set_vec4_1296_then_call(Cpu &c, std::uint32_t d) { return set_vec4_then_call<1296>(c, d, 0x0021DAF0u, 0x0019DC24u); }

bool set_vec4_0_then_call_0025B4B0(Cpu &c, std::uint32_t d) { return set_vec4_then_call<0>(c, d, 0x0025B890u, 0x0025B4C4u); }

// FUN_001D79B0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: ninguna. Evidencia: traduccion. Confianza: baja.
bool vec3_copy_w0_001D79B0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 16u); sp0 = reg(c, sp);
    c.f[2] = ld32((reg(c, a1) + 8u));
    st32((sp0 + 12u), 0u);
    c.f[1] = ld32((reg(c, a1) + 4u));
    c.f[0] = ld32((reg(c, a1)));
    st32((sp0 + 8u), c.f[2]);
    st32((sp0 + 4u), c.f[1]);
    st32((sp0), c.f[0]);
    ld128((sp0) & ~15u, c.r[v1]);
    st128((reg(c, a0)) & ~15u, c.r[v1]);
    c.budget -= 12;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 16u);  c.pc = to; return true; }
}

// FUN_001FD0B0: *out = *src y devuelve out  (a0 = out, a1 = src). Escribe primero (0, 0, 0, 1) en out y recien despues copia
// (el original lo hace asi: ese orden se ve en la memoria). a1 queda en 1.0f.
// Evidencia: traduccion de 0x1FD0B0. Confianza: media.
bool vec4_copy_001FD0B0(Cpu &c, std::uint32_t) {
    ld128(reg(c, a1) & ~15u, c.r[v1]);
    move(c, v0, a0);
    st32(reg(c, a0), 0u);
    st32(reg(c, a0) + 4u, 0u);
    st32(reg(c, a0) + 8u, 0u);
    li(c, a1, 0x3F800000u);
    st32(reg(c, a0) + 12u, reg(c, a1));
    c.budget -= 9;
    const std::uint32_t back = reg(c, ra);
    st128(reg(c, a0) & ~15u, c.r[v1]);
    c.pc = back;
    return true;
}

// FUN_0025AE20: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 14C5C0; 1 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec4_copy_0025AE20(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 32u); sp0 = reg(c, sp);
    ld128((reg(c, a1)) & ~15u, c.r[v1]);
    st64((sp0 + 16u), c.r[ra].d[0]);
    st128((sp0) & ~15u, c.r[s0]);
    c.r[s0].d[0] = c.r[a0].d[0] + 0ull;
    st128((reg(c, s0)) & ~15u, c.r[v1]);
    li(c, a0, ld32((reg(c, a0) + 864u)));
    c.budget -= 9;
    if (c.r[a0].d[0] != 0ull) {
        c.budget -= 2;
        CALL(0x0014C5C0u, 0x0025AE4Cu);
        li(c, a0, ld32((reg(c, s0) + 864u)));
        li(c, t9, ld32((reg(c, a0) + 8u)));
        li(c, t9, ld32((reg(c, t9) + 36u)));
        c.budget -= 5;
        VCALL(0x0025AE60u);
    }
    c.r[ra].d[0] = ld64((sp0 + 16u));
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 4;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 32u);  c.pc = to; return true; }
}

// FUN_002A9FD0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 322CE0. Evidencia: traduccion. Confianza: baja.
bool mat4_copy_002A9FD0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 48u); sp0 = reg(c, sp);
    st64((sp0 + 32u), c.r[ra].d[0]);
    st128((sp0 + 16u) & ~15u, c.r[s1]);
    st128((sp0) & ~15u, c.r[s0]);
    c.r[s1].d[0] = c.r[a0].d[0] + 0ull;
    c.budget -= 7;
    c.r[s0].d[0] = c.r[a1].d[0] + 0ull; CALL(0x00322CE0u, 0x002A9FECu);
    ld128((reg(c, s0)) & ~15u, c.r[a2]);
    ld128((reg(c, s0) + 16u) & ~15u, c.r[a1]);
    ld128((reg(c, s0) + 32u) & ~15u, c.r[a0]);
    ld128((reg(c, s0) + 48u) & ~15u, c.r[v1]);
    st128((reg(c, s1)) & ~15u, c.r[a2]);
    st128((reg(c, s1) + 16u) & ~15u, c.r[a1]);
    st128((reg(c, s1) + 32u) & ~15u, c.r[a0]);
    st128((reg(c, s1) + 48u) & ~15u, c.r[v1]);
    c.r[ra].d[0] = ld64((sp0 + 32u));
    ld128((sp0 + 16u) & ~15u, c.r[s1]);
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 13;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 48u);  c.pc = to; return true; }
}

// FUN_003226E0: *a = *a x *b (a0 = a, a1 = b): multiplica con mat4_multiply_00322740 hacia la pila y copia el resultado a *a.
// Evidencia: traduccion de 0x3226E0. Confianza: media.
bool mat4_multiply_in_place(Cpu &c, std::uint32_t depth) {
    li(c, sp, reg(c, sp) - 96u);
    move(c, a2, a1);
    st64(reg(c, sp) + 16u, c.r[ra].d[0]);
    save(c, s0, 0);
    move(c, s0, a0);
    li(c, a0, reg(c, sp) + 32u);
    c.budget -= 8;
    move(c, a1, s0);
    CALL(0x00322740u, 0x00322700u);
    const Mat4 temp{reg(c, sp) + 32u}, a{reg(c, s0)};
    ld128(temp.row(0).at & ~15u, c.r[a2]);
    move(c, v0, s0);
    ld128(temp.row(1).at & ~15u, c.r[a1]);
    ld128(temp.row(2).at & ~15u, c.r[a0]);
    ld128(temp.row(3).at & ~15u, c.r[v1]);
    st128(a.row(0).at & ~15u, c.r[a2]);
    st128(a.row(1).at & ~15u, c.r[a1]);
    st128(a.row(2).at & ~15u, c.r[a0]);
    st128(a.row(3).at & ~15u, c.r[v1]);
    restore_ra(c, 16);
    restore(c, s0, 0);
    c.budget -= 13;
    return leave(c, 96);
}

// FUN_00322740: Mat4 *out = *left x *right  (a0 = out, a1 = left, a2 = right). Cada fila de `left` se multiplica por las
// cuatro filas de `right` (mulabc/maddabc con x, y, z, w) y el resultado va primero a una Mat4 temporal en la pila (sp+64);
// al final se copia a `out`, asi que out puede ser left o right.
// Evidencia: traduccion de 0x322740. Confianza: media (orden de operandos por el patron fila x matriz, sin caso de prueba con numeros).
bool mat4_multiply_00322740(Cpu &c, std::uint32_t depth) {
    enter(c, 128, 48);
    save(c, s2, 32);
    save(c, s1, 16);
    move(c, s2, a1);
    save(c, s0, 0);
    move(c, s1, a2);
    c.budget -= 9;
    move(c, s0, a0);
    CALL(kVuEnter, 0x00322764u);
    const Mat4 out{reg(c, s0)}, right{reg(c, s1)};
    Mat4 left{reg(c, s2)};
    const Mat4 temp{reg(c, sp) + 64u};
    li(c, v1, temp.at);
    for (unsigned i = 0; i < 4; ++i) right.row(i).load_into(c, vf::kMatRow0 + i);
    li(c, v0, 4);
    c.budget -= 6;
    for (;;) {
        left.row(0).load_into(c, vf::kInputRow);
        const Reg128 &in = c.vu0.vf[vf::kInputRow];
        vu::mulabc4<0>(c.vu0, vf::kXYZW, vf::kMatRow0, in.w[0]);
        vu::maddabc4<0>(c.vu0, vf::kXYZW, vf::kMatRow1, in.w[1]);
        vu::maddabc4<0>(c.vu0, vf::kXYZW, vf::kMatRow2, in.w[2]);
        vu::maddbc4<1>(c.vu0, vf::kXYZW, vf::kOutputRow, vf::kMatRow3, in.w[3]);
        Vec4{reg(c, v1)}.store_from(c, vf::kOutputRow);
        li(c, v0, reg(c, v0) - 1u);
        li(c, v1, reg(c, v1) + 16u);
        c.budget -= 10;
        const bool again = c.r[v0].d[0] != 0ull;
        left.at += 16u;
        li(c, s2, left.at);
        if (!again) break;
        if (c.budget < 0 && preempt(c)) {
            c.pc = 0x0032277Cu | kUnwind;
            return true;
        }
    }
    c.budget -= 2;
    CALL(kVuLeave, 0x003227ACu);
    // Copia de la temporal a `out` pasando por a2, a1, a0 y v1 como lo hace el original.
    ld128((reg(c, sp) + 64u) & ~15u, c.r[a2]);
    ld128((reg(c, sp) + 80u) & ~15u, c.r[a1]);
    ld128((reg(c, sp) + 96u) & ~15u, c.r[a0]);
    ld128((reg(c, sp) + 112u) & ~15u, c.r[v1]);
    st128(out.row(0).at & ~15u, c.r[a2]);
    st128(out.row(1).at & ~15u, c.r[a1]);
    st128(out.row(2).at & ~15u, c.r[a0]);
    st128(out.row(3).at & ~15u, c.r[v1]);
    restore_ra(c, 48);
    restore(c, s2, 32);
    restore(c, s1, 16);
    restore(c, s0, 0);
    c.budget -= 14;
    return leave(c, 128);
}

// FUN_003229D0 y FUN_00322810: construyen en a0 una Mat4 a partir de tres floats leidos por FUN_00323630(a1, ...) en la pila:
// arman tres matrices de 3 filas (+352, +288, +224) con (1, 0, 0) / (0, 1, 0) / (0, 0, 1) rotados por mr32 en modo macro de VU0
// y con signos cambiados en algunos floats, multiplican con mat4_multiply_00322740 (dos veces) y copian el resultado a a0.
// La segunda usa otro orden de las matrices en la ultima multiplicacion (Swap). Parecen constructores de rotaciones por
// ejes (hipotesis: el nombre no se afirma). Evidencia: traduccion. Confianza: media en la cuenta, baja en el significado.
bool mat4_build_from_angles_impl(Cpu &c, std::uint32_t depth, std::uint32_t b, bool swap) {
    enter(c, 448, 80);
    save(c, s4, 64);
    save(c, s3, 48);
    save(c, s2, 32);
    save(c, s1, 16);
    save(c, s0, 0);
    const std::uint32_t t = reg(c, sp);
    li(c, v0, 0x3F800000u);
    li(c, a2, t + 416u);
    move(c, s4, a0);
    move(c, a0, a1);
    li(c, s2, t + 440u);
    li(c, s1, t + 420u);
    li(c, s0, t + 436u);
    li(c, s3, t + 424u);
    st32(t + 444u, reg(c, v0));
    li(c, a1, t + 432u);
    st32(t + 428u, reg(c, v0));
    st32(t + 432u, 0u);
    st32(t + 416u, 0u);
    st32(reg(c, s0), 0u);
    st32(reg(c, s2), 0u);
    st32(reg(c, s1), 0u);
    c.budget -= 25;
    st32(reg(c, s3), 0u);
    CALL(0x00323630u, b + 0x64u);
    c.budget -= 2;
    CALL(kVuEnter, b + 0x6Cu);
    auto build_rows = [&](std::uint32_t at) {
        li(c, v0, at);
        const Mat4 out{reg(c, v0)};
        vu::mr32_4(c.vu0, vf::kXYZW, vf::kA, vf::kZeroOneW);
        vu::mr32_4(c.vu0, vf::kXYZW, vf::kB, vf::kA);
        vu::mr32_4(c.vu0, vf::kXYZW, vf::kC, vf::kB);
        out.row(3).store_from(c, vf::kZeroOneW);
        out.row(2).store_from(c, vf::kA);
        out.row(1).store_from(c, vf::kB);
        c.budget -= 9;
        out.row(0).store_from(c, vf::kC);
    };
    build_rows(t + 352u);
    CALL(kVuLeave, b + 0x90u);
    c.f[0] = ld32(reg(c, s2));
    li(c, v1, t + 352u);
    c.f[1] = ld32(reg(c, s3));
    li(c, v0, t + 368u);
    st32(reg(c, v1) + 4u, c.f[0]);
    c.f[0] = c.f[0] ^ fp::kSign;
    st32(reg(c, v1), c.f[1]);
    st32(reg(c, v0) + 4u, c.f[1]);
    c.budget -= 10;
    st32(reg(c, v0), c.f[0]);
    CALL(kVuEnter, b + 0xB8u);
    build_rows(t + 288u);
    CALL(kVuLeave, b + 0xDCu);
    c.f[0] = ld32(reg(c, s0));
    li(c, v0, t + 320u);
    c.f[1] = ld32(reg(c, s1));
    li(c, v1, t + 288u);
    st32(reg(c, v0), c.f[0]);
    c.f[0] = c.f[0] ^ fp::kSign;
    st32(reg(c, v1), c.f[1]);
    st32(reg(c, v0) + 8u, c.f[1]);
    c.budget -= 10;
    st32(reg(c, v1) + 8u, c.f[0]);
    CALL(kVuEnter, b + 0x104u);
    build_rows(t + 224u);
    CALL(kVuLeave, b + 0x128u);
    c.f[0] = ld32(t + 432u);
    li(c, v1, t + 240u);
    c.f[1] = ld32(t + 416u);
    li(c, v0, t + 256u);
    li(c, a0, t + 96u);
    li(c, a1, swap ? t + 352u : t + 224u);
    li(c, a2, t + 288u);
    st32(reg(c, v1) + 8u, c.f[0]);
    c.f[0] = c.f[0] ^ fp::kSign;
    st32(reg(c, v1) + 4u, c.f[1]);
    st32(reg(c, v0) + 8u, c.f[1]);
    c.budget -= 13;
    st32(reg(c, v0) + 4u, c.f[0]);
    CALL(0x00322740u, b + 0x15Cu);
    li(c, a0, t + 160u);
    li(c, a1, t + 96u);
    c.budget -= 4;
    li(c, a2, swap ? t + 224u : t + 352u);
    CALL(0x00322740u, b + 0x16Cu);
    li(c, a3, t + 160u);
    ld128((reg(c, s4) + 48u) & ~15u, c.r[a2]);
    ld128(reg(c, a3) & ~15u, c.r[a1]);
    move(c, v0, s4);
    ld128((reg(c, a3) + 16u) & ~15u, c.r[a0]);
    ld128((reg(c, a3) + 32u) & ~15u, c.r[v1]);
    st128((reg(c, a3) + 48u) & ~15u, c.r[a2]);
    st128(reg(c, s4) & ~15u, c.r[a1]);
    st128((reg(c, s4) + 16u) & ~15u, c.r[a0]);
    st128((reg(c, s4) + 32u) & ~15u, c.r[v1]);
    st128((reg(c, s4) + 48u) & ~15u, c.r[a2]);
    restore_ra(c, 80);
    restore(c, s4, 64);
    restore(c, s3, 48);
    restore(c, s2, 32);
    restore(c, s1, 16);
    restore(c, s0, 0);
    c.budget -= 19;
    return leave(c, 448);
}

bool mat4_build_from_angles_a(Cpu &c, std::uint32_t d) { return mat4_build_from_angles_impl(c, d, 0x003229D0u, false); }

bool mat4_build_from_angles_b(Cpu &c, std::uint32_t d) { return mat4_build_from_angles_impl(c, d, 0x00322810u, true); }

// FUN_00322CE0: Mat4 *out = identidad. Con vf0 = (0,0,0,1) y la rotacion mr32 sale (0,0,1,0), (0,1,0,0), (1,0,0,0): se
// guardan al reves, asi que la fila 0 queda (1,0,0,0) y la 3 (0,0,0,1).
// Evidencia: traduccion de 0x322CE0 (mr32 x3 y cuatro sq). Confianza: media (nombre inferido de lo que escribe).
bool mat4_set_identity_00322CE0(Cpu &c, std::uint32_t depth) {
    enter(c, 32, 16);
    save(c, s0, 0);
    c.budget -= 5;
    move(c, s0, a0);
    CALL(kVuEnter, 0x00322CF4u);
    const Mat4 out{reg(c, s0)};
    vu::mr32_4(c.vu0, vf::kXYZW, vf::kA, vf::kZeroOneW);
    vu::mr32_4(c.vu0, vf::kXYZW, vf::kB, vf::kA);
    vu::mr32_4(c.vu0, vf::kXYZW, vf::kC, vf::kB);
    out.row(3).store_from(c, vf::kZeroOneW);
    out.row(2).store_from(c, vf::kA);
    out.row(1).store_from(c, vf::kB);
    c.budget -= 8;
    out.row(0).store_from(c, vf::kC);
    CALL(kVuLeave, 0x00322D14u);
    restore_ra(c, 16);
    restore(c, s0, 0);
    c.budget -= 4;
    return leave(c, 32);
}

// ---- bloque 33 ---------------------------------------------------------------------------------------------------------

// FUN_003232C0: copia a sp+144 los 16 bytes de *a2 y a sp+160 los de *a1 (antes escribe w = 1.0, que el st128 posterior sobrescribe), llama FUN_00323D60(sp+160, sp+144) y
// compara el float f0 devuelto con 0.0: si es menor llama FUN_00323900(sp+128, sp+144, f12 = -1.0), copia sp+128 a sp+144 y vuelve a llamar
// FUN_00323D60(sp+160, sp+144). Luego, si f0 < 1.0: llama FUN_0011D270, FUN_0011D110, FUN_00323900, FUN_0011D110, FUN_00323900,
// FUN_00323970, FUN_0011D110 y FUN_00323890 (f12 de FUN_0011D110 = f20 - f21 (tras f21 = f20 * f21), luego f21 y luego f20; f12 de FUN_00323900 y FUN_00323890 = f0 de la llamada
// anterior; operan sobre sp+160, sp+144 y copias en la pila). En todos los casos termina escribiendo en la direccion a0 los 16 bytes de sp+160 (antes pone
// (0, 0, 0, 1.0) alli). Evidencia: traduccion. Confianza: baja.
bool object_normalize_pair_and_chain(Cpu &c, std::uint32_t depth) {
    enter(c, 176, 32);
    ld128(reg(c, a2) & ~15u, c.r[v0]);
    li(c, v1, 0x3F800000u);
    save(c, s0, 16);
    const std::uint32_t t = reg(c, sp);
    st32(t + 4u, c.f[21]);
    move(c, s0, a0);
    st32(t, c.f[20]);
    li(c, a0, t + 160u);
    st32(t + 156u, reg(c, v1));
    c.f[21] = c.f[12];
    st32(t + 144u, 0u);
    st32(t + 148u, 0u);
    st32(t + 152u, 0u);
    st128((t + 144u) & ~15u, c.r[v0]);
    ld128(reg(c, a1) & ~15u, c.r[v0]);
    st32(t + 160u, 0u);
    st32(t + 164u, 0u);
    st32(t + 168u, 0u);
    st32(t + 172u, reg(c, v1));
    st128((t + 160u) & ~15u, c.r[v0]);
    c.budget -= 23;
    li(c, a1, t + 144u);
    CALL(0x00323D60u, 0x0032331Cu);
    c.f[1] = 0u;
    fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[1]));
    c.budget -= 5;
    li(c, v0, 0xBF800000u);
    if ((c.fcr31 & kFpuCondition) == 0) {
        li(c, v1, 0x3F800000u);
        c.budget -= 1;
    } else {
        // 0x323368
        li(c, a0, t + 128u);
        c.f[12] = reg(c, v0);
        c.budget -= 4;
        li(c, a1, t + 144u);
        CALL(0x00323900u, 0x00323378u);
        ld128((t + 128u) & ~15u, c.r[v0]);
        li(c, a0, t + 160u);
        li(c, a1, t + 144u);
        c.budget -= 5;
        st128((t + 144u) & ~15u, c.r[v0]);
        CALL(0x00323D60u, 0x0032338Cu);
        c.budget -= 2;
        li(c, v1, 0x3F800000u);
        if (c.budget < 0 && preempt(c)) {
            c.pc = 0x00323334u | kUnwind;
            return true;
        }
    }
    // 0x323334
    c.f[1] = reg(c, v1);
    fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[1]));
    c.budget -= 5;
    c.f[12] = c.f[0];
    if ((c.fcr31 & kFpuCondition) != 0) {
        c.budget -= 2;
        CALL(0x0011D270u, 0x0032339Cu);
        c.f[20] = c.f[0];
        c.f[21] = fp::ee::mul(c.fcr31, c.f[20], c.f[21]);
        c.budget -= 4;
        c.f[12] = fp::ee::sub(c.fcr31, c.f[20], c.f[21]);
        CALL(0x0011D110u, 0x003233ACu);
        c.f[12] = c.f[0];
        li(c, a0, t + 112u);
        c.budget -= 4;
        li(c, a1, t + 160u);
        CALL(0x00323900u, 0x003233BCu);
        ld128((t + 112u) & ~15u, c.r[v0]);
        c.f[12] = c.f[21];
        c.budget -= 4;
        st128((t + 160u) & ~15u, c.r[v0]);
        CALL(0x0011D110u, 0x003233CCu);
        c.f[12] = c.f[0];
        li(c, a0, t + 96u);
        c.budget -= 4;
        li(c, a1, t + 144u);
        CALL(0x00323900u, 0x003233DCu);
        ld128((t + 96u) & ~15u, c.r[v0]);
        li(c, a0, t + 48u);
        li(c, a1, t + 160u);
        li(c, a2, t + 144u);
        c.budget -= 6;
        st128((t + 144u) & ~15u, c.r[v0]);
        CALL(0x00323970u, 0x003233F4u);
        ld128((t + 48u) & ~15u, c.r[v0]);
        c.f[12] = c.f[20];
        c.budget -= 4;
        st128((t + 160u) & ~15u, c.r[v0]);
        CALL(0x0011D110u, 0x00323404u);
        c.f[12] = c.f[0];
        li(c, a0, t + 64u);
        c.budget -= 4;
        li(c, a1, t + 160u);
        CALL(0x00323890u, 0x00323414u);
        ld128((t + 64u) & ~15u, c.r[v1]);
        c.budget -= 3;
        st128((t + 160u) & ~15u, c.r[v1]);
        if (c.budget < 0 && preempt(c)) {
            c.pc = 0x00323348u | kUnwind;
            return true;
        }
    }
    // 0x323348
    li(c, v1, 0x3F800000u);
    st32(reg(c, s0), 0u);
    st32(reg(c, s0) + 12u, reg(c, v1));
    st32(reg(c, s0) + 4u, 0u);
    st32(reg(c, s0) + 8u, 0u);
    ld128((t + 160u) & ~15u, c.r[v1]);
    c.budget -= 8;
    st128(reg(c, s0) & ~15u, c.r[v1]);
    restore_ra(c, 32);
    c.f[21] = ld32(t + 4u);
    restore(c, s0, 16);
    c.f[20] = ld32(t);
    c.budget -= 6;
    return leave(c, 176);
}

// FUN_00323440: *out (Mat4) = matriz de rotacion del cuaternion *q = (x, y, z, w) en +0, +4, +8, +12 (a0 = out, a1 = q); la
// fila 3 queda (0, 0, 0, 1). Es el desarrollo de 2*(xy -+ zw), 1 - 2*(x*x + y*y)... con la FPU del EE (mul/add/sub/msub
// con el acumulador, 66 ciclos). Los registros f se escriben como los deja la traduccion (se leen despues: son los de
// trabajo de la FPU). Evidencia: traduccion de 0x323440. Confianza: media (que sea un cuaternion sale de la forma de las
// cuentas; no se probo con un caso numerico conocido).
bool quaternion_to_mat4(Cpu &c, std::uint32_t) {
    using namespace fp::ee;
    auto &f = c.f;
    const std::uint32_t q = reg(c, a1), out = reg(c, a0);
    li(c, sp, reg(c, sp) - 64u);
    const std::uint32_t t = reg(c, sp);
    li(c, v1, 0x40000000u);  // 2.0f
    f[6] = ld32(q);          // x
    st32(t, 0u);
    f[12] = ld32(q + 4u);    // y
    st32(t + 4u, 0u);
    f[1] = ld32(q + 8u);     // z
    st32(t + 8u, 0u);
    f[0] = ld32(q + 12u);    // w
    st32(t + 28u, 0u);
    f[2] = c.r[v1].w[0];     // 2.0f
    st32(t + 44u, 0u);
    f[4] = 0u;
    st32(t + 60u, 0u);
    f[13] = mul(c.fcr31, f[6], f[6]);   // xx
    li(c, a1, 0x3F800000u);
    st32(t + 12u, reg(c, a1));
    f[8] = mul(c.fcr31, f[1], f[6]);    // zx
    ld128(t & ~15u, c.r[v1]);
    f[7] = mul(c.fcr31, f[6], f[12]);   // xy
    st128((out + 48u) & ~15u, c.r[v1]); // fila 3 = (0, 0, 0, 1)
    f[5] = mul(c.fcr31, f[0], f[1]);    // wz
    f[6] = mul(c.fcr31, f[0], f[6]);    // wx
    f[10] = mul(c.fcr31, f[1], f[1]);   // zz
    f[9] = mul(c.fcr31, f[12], f[1]);   // yz
    f[0] = mul(c.fcr31, f[0], f[12]);   // wy
    f[1] = add(c.fcr31, f[8], f[0]);
    f[0] = sub(c.fcr31, f[8], f[0]);
    f[0] = mul(c.fcr31, f[2], f[0]);
    f[1] = mul(c.fcr31, f[2], f[1]);
    st32(t + 56u, f[0]);
    f[0] = add(c.fcr31, f[9], f[6]);
    st32(t + 16u, f[1]);
    f[1] = sub(c.fcr31, f[9], f[6]);
    f[0] = mul(c.fcr31, f[2], f[0]);
    f[1] = mul(c.fcr31, f[2], f[1]);
    f[3] = c.r[a1].w[0];                // 1.0f
    st32(t + 20u, f[1]);
    f[11] = mul(c.fcr31, f[12], f[12]); // yy
    st32(t + 40u, f[0]);
    f[0] = add(c.fcr31, f[13], f[11]);
    c.facc = add(c.fcr31, f[4], f[3]);
    f[0] = msub(c.fcr31, c.facc, f[2], f[0]);
    st32(t + 24u, f[0]);
    ld128((t + 16u) & ~15u, c.r[v1]);
    f[1] = add(c.fcr31, f[10], f[13]);
    c.facc = add(c.fcr31, f[4], f[3]);
    f[1] = msub(c.fcr31, c.facc, f[2], f[1]);
    st32(t + 36u, f[1]);
    st128((out + 32u) & ~15u, c.r[v1]);
    f[1] = sub(c.fcr31, f[7], f[5]);
    f[1] = mul(c.fcr31, f[2], f[1]);
    st32(t + 32u, f[1]);
    ld128((t + 32u) & ~15u, c.r[v1]);
    f[0] = add(c.fcr31, f[11], f[10]);
    c.facc = add(c.fcr31, f[4], f[3]);
    f[0] = msub(c.fcr31, c.facc, f[2], f[0]);
    st32(t + 48u, f[0]);
    st128((out + 16u) & ~15u, c.r[v1]);
    f[0] = add(c.fcr31, f[7], f[5]);
    f[0] = mul(c.fcr31, f[2], f[0]);
    st32(t + 52u, f[0]);
    ld128((t + 48u) & ~15u, c.r[a1]);
    st128(out & ~15u, c.r[a1]);
    c.budget -= 66;
    return leave(c, 64);
}

// FUN_00323550: f0 = longitud de *v con las cuatro componentes (raiz de x*x + y*y + z*z + w*w)  (a0 = v).
// Evidencia: traduccion de 0x323550 (mul4 de 15, tres sumas de x, sqrt de VU; el resultado queda en vf5). Confianza: media.
bool vec4_length(Cpu &c, std::uint32_t depth) {
    enter(c, 48, 32);
    save(c, s0, 16);
    move(c, s0, a0);
    c.budget -= 6;
    save_float(c, 0);
    CALL(kVuEnter, 0x00323568u);
    const Vec4 v{reg(c, s0)};
    v.load_into(c, vf::kA);
    vu::mul4<0>(c.vu0, vf::kXYZW, vf::kB, vf::kA, vf::kA);
    for (unsigned lane = 1; lane <= 3; ++lane) vu::addbc4<0>(c.vu0, vf::kX, vf::kB, vf::kB, c.vu0.vf[vf::kB].w[lane]);
    vu::sqrt(c.vu0, c.vu0.vf[vf::kB].w[0]);
    vu::addbc4<1>(c.vu0, vf::kX, vf::kB, vf::kZeroOneW, c.vu0.q);
    c.r[v0] = c.vu0.vf[vf::kB];
    c.f[20] = c.r[v0].w[0];
    c.budget -= 12;
    CALL(kVuLeave, 0x00323598u);
    c.f[0] = c.f[20];
    restore_ra(c, 32);
    restore(c, s0, 16);
    restore_float(c, 0);
    c.budget -= 6;
    return leave(c, 48);
}

// FUN_00323630: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 1184A0, 1184F8. Evidencia: traduccion. Confianza: baja.
bool vec_func_00323630(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 176u); sp0 = reg(c, sp);
    c.r[v0].sd[0] = sx(0x3FA20000u);
    st64((sp0 + 112u), c.r[ra].d[0]);
    c.r[v0].d[0] = c.r[v0].d[0] | 63875ull;
    st128((sp0 + 96u) & ~15u, c.r[s5]);
    c.budget -= 5;
    st128((sp0 + 80u) & ~15u, c.r[s4]);
    c.r[s5].d[0] = c.r[a0].d[0] + 0ull;
    st128((sp0 + 64u) & ~15u, c.r[s3]);
    c.r[s4].d[0] = c.r[a1].d[0] + 0ull;
    st128((sp0 + 48u) & ~15u, c.r[s2]);
    c.r[s3].d[0] = c.r[a2].d[0] + 0ull;
    st128((sp0 + 32u) & ~15u, c.r[s1]);
    st128((sp0 + 16u) & ~15u, c.r[s0]);
    li(c, s1, sp0 + 164u);
    st32((sp0 + 4u), c.f[21]);
    st32((sp0), c.f[20]);
    c.f[20] = reg(c, v0);
    c.budget -= 14;
    li(c, s0, sp0 + 168u); CALL(0x001184A0u, 0x0032367Cu);
    li(c, v1, c.f[20]);
    li(c, v0, sp0 + 160u);
    c.vu0.vf[5] = c.r[v1];
    ld128((reg(c, s5)) & ~15u, c.vu0.vf[4]);
    vu::mulbc4<1>(c.vu0, 14u, 3u, 4u, c.vu0.vf[5].w[0]);
    vu::ftoi4(c.vu0, 14u, 2u, 3u, 0);
    c.budget -= 8;
    st128((reg(c, v0)) & ~15u, c.vu0.vf[2]); CALL(0x001184F8u, 0x0032369Cu);
    c.r[v0].sd[0] = sx(0x3F800000u);
    li(c, a2, ld32((sp0 + 160u)));
    c.f[20] = reg(c, v0);
    li(c, a0, ld32((reg(c, s1))));
    li(c, v1, ld32((reg(c, s0))));
    li(c, a1, 0u - 2u);
    c.r[v0].sd[0] = sx(0x3F490000u);
    li(c, s2, sp0 + 160u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
    c.f[21] = reg(c, v0);
    li(c, v0, static_cast<std::uint32_t>(sx(reg(c, a2)) >> 31));
    li(c, a2, reg(c, a2) + reg(c, v0));
    li(c, v0, static_cast<std::uint32_t>(sx(reg(c, a0)) >> 31));
    li(c, v0, reg(c, a0) + reg(c, v0));
    li(c, v0, reg(c, v0) + 1u);
    li(c, a0, reg(c, a2) + 1u);
    c.r[v0].d[0] = c.r[v0].d[0] & c.r[a1].d[0];
    c.r[a0].d[0] = c.r[a0].d[0] & c.r[a1].d[0];
    st32((reg(c, s1)), reg(c, v0));
    li(c, v0, static_cast<std::uint32_t>(sx(reg(c, v1)) >> 31));
    st32((sp0 + 160u), reg(c, a0));
    li(c, v0, reg(c, v1) + reg(c, v0));
    li(c, v0, reg(c, v0) + 1u);
    c.r[v0].d[0] = c.r[v0].d[0] & c.r[a1].d[0];
    c.budget -= 26;
    st32((reg(c, s0)), reg(c, v0)); CALL(0x001184A0u, 0x00323704u);
    c.r[v1].sd[0] = sx(0x00480000u);
    c.r[v0].sd[0] = sx(0x00480000u);
    c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
    li(c, a2, sp0 + 128u);
    li(c, a1, sp0 + 144u);
    li(c, v1, reg(c, v1) - 28448u);
    li(c, v0, reg(c, v0) - 28464u);
    ld128((reg(c, a0)) & ~15u, c.vu0.vf[5]);
    vu::itof(c.vu0, 14u, 5u, 5u, 0);
    li(c, a0, c.f[21]);
    c.vu0.vf[6] = c.r[a0];
    vu::mulbc4<1>(c.vu0, 14u, 2u, 5u, c.vu0.vf[6].w[0]);
    ld128((reg(c, s5)) & ~15u, c.vu0.vf[4]);
    vu::addabc4<0>(c.vu0, 14u, 0u, c.vu0.vf[0].w[3]);
    vu::sub4<1>(c.vu0, 14u, 4u, 4u, 2u);
    c.budget -= 16;
    ld128((reg(c, v1)) & ~15u, c.vu0.vf[6]);
    vu::mul4<1>(c.vu0, 14u, 8u, 4u, 4u);
    ld128((reg(c, v0)) & ~15u, c.vu0.vf[7]);
    vu::mul4<0>(c.vu0, 14u, 9u, 8u, 4u);
    vu::mul4<0>(c.vu0, 14u, 10u, 8u, 8u);
    vu::maddabc4<0>(c.vu0, 14u, 8u, c.vu0.vf[6].w[0]);
    vu::mul4<0>(c.vu0, 14u, 11u, 9u, 8u);
    vu::mul4<0>(c.vu0, 14u, 12u, 9u, 9u);
    vu::mul4<0>(c.vu0, 14u, 13u, 10u, 9u);
    vu::mul4<0>(c.vu0, 14u, 14u, 10u, 10u);
    vu::mul4<0>(c.vu0, 14u, 15u, 11u, 10u);
    vu::maddabc4<0>(c.vu0, 14u, 10u, c.vu0.vf[6].w[1]);
    vu::maddabc4<0>(c.vu0, 14u, 12u, c.vu0.vf[6].w[2]);
    vu::maddbc4<0>(c.vu0, 14u, 2u, 14u, c.vu0.vf[6].w[3]);
    vu::addabc4<0>(c.vu0, 14u, 4u, c.vu0.vf[0].w[0]);
    vu::maddabc4<0>(c.vu0, 14u, 9u, c.vu0.vf[7].w[0]);
    vu::maddabc4<0>(c.vu0, 14u, 11u, c.vu0.vf[7].w[1]);
    vu::maddabc4<0>(c.vu0, 14u, 13u, c.vu0.vf[7].w[2]);
    vu::maddbc4<1>(c.vu0, 14u, 3u, 15u, c.vu0.vf[7].w[3]);
    st128((reg(c, a2)) & ~15u, c.vu0.vf[2]);
    c.budget -= 22;
    st128((reg(c, a1)) & ~15u, c.vu0.vf[3]); CALL(0x001184F8u, 0x0032379Cu);
    c.r[t1].d[0] = 0ull + 0ull;
    li(c, t0, sp0 + 128u);
    c.r[a3].d[0] = c.r[s4].d[0] + 0ull;
    li(c, a2, sp0 + 144u);
    c.r[a1].d[0] = c.r[s3].d[0] + 0ull;
    c.budget -= 5;
    { bool again;
    do {
        li(c, a0, ld32((reg(c, s2))));
        c.r[v1].d[0] = c.r[a0].d[0] & 2ull;
        c.budget -= 4;
        { const bool t = c.r[v1].d[0] == 0ull; c.r[v1].d[0] = c.r[a0].d[0] & 4ull;
            if (!t) {
                c.budget -= 2;
                if (c.r[v1].d[0] != 0ull) {
                    c.f[1] = ld32((reg(c, t0)));
                    c.f[0] = ld32((reg(c, a2)));
                    c.f[1] = c.f[1] ^ fp::kSign;
                    st32((reg(c, a3)), c.f[1]);
                    c.budget -= 6;
                    { const bool t = 0ull == 0ull; st32((reg(c, a1)), c.f[0]);  if (t) { goto L_00323830; } }
                }
                c.f[1] = ld32((reg(c, t0)));
                c.f[0] = ld32((reg(c, a2)));
                st32((reg(c, a3)), c.f[1]);
                c.f[0] = c.f[0] ^ fp::kSign;
                c.budget -= 6;
                st32((reg(c, a1)), c.f[0]);
            } else {
                c.r[v1].d[0] = c.r[a0].d[0] & 4ull;
                c.budget -= 3;
                if (c.r[v1].d[0] != 0ull) {
                    c.f[1] = ld32((reg(c, a2)));
                    c.f[0] = ld32((reg(c, t0)));
                    c.f[1] = c.f[1] ^ fp::kSign;
                    st32((reg(c, a3)), c.f[1]);
                    c.f[0] = c.f[0] ^ fp::kSign;
                    c.budget -= 7;
                    st32((reg(c, a1)), c.f[0]);
                } else {
                    c.f[1] = ld32((reg(c, a2)));
                    c.f[0] = ld32((reg(c, t0)));
                    st32((reg(c, a3)), c.f[1]);
                    st32((reg(c, a1)), c.f[0]);
                    c.budget -= 4;
                }
            }
        }
L_00323830:;
        li(c, t1, reg(c, t1) + 1u);
        c.r[v1].d[0] = c.r[t1].sd[0] < 3ll ? 1ull : 0ull;
        li(c, s2, reg(c, s2) + 4u);
        li(c, t0, reg(c, t0) + 4u);
        li(c, a3, reg(c, a3) + 4u);
        li(c, a2, reg(c, a2) + 4u);
        c.budget -= 8;
        again = c.r[v1].d[0] != 0ull; li(c, a1, reg(c, a1) + 4u);
        if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x003237B0u | kUnwind; return true; } }
    } while (again); }
    st32((reg(c, s3) + 12u), c.f[20]);
    st32((reg(c, s4) + 12u), c.f[20]);
    c.r[ra].d[0] = ld64((sp0 + 112u));
    c.f[21] = ld32((sp0 + 4u));
    ld128((sp0 + 96u) & ~15u, c.r[s5]);
    c.f[20] = ld32((sp0));
    ld128((sp0 + 80u) & ~15u, c.r[s4]);
    ld128((sp0 + 64u) & ~15u, c.r[s3]);
    ld128((sp0 + 48u) & ~15u, c.r[s2]);
    ld128((sp0 + 32u) & ~15u, c.r[s1]);
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.budget -= 13;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 176u);  c.pc = to; return true; }
}

// ---- plantillas de las funciones de un vector -----------------------------------------------------------------------
// Estas funciones comparten forma: guardan ra y los registros s que usan, copian los argumentos a s0.., llaman a kVuEnter,
// hacen su cuenta en vf y llaman a kVuLeave. Cambian las direcciones de retorno (cada copia del juego tiene las suyas) y
// la cuenta, por eso la forma va una vez y cada funcion pasa sus retornos y su operacion.

struct Backs { std::uint32_t after_enter, after_leave; };

// *out = op(*a, *b)  (a0 = out, a1 = a, a2 = b); el resultado pasa por una Vec4 temporal en la pila (sp+64).
// `op` carga lo que necesite en vf y deja el resultado en vf::kC (o vf::kOutputRow). `mid` = ciclos del tramo vectorial.
template <class Op>
bool vec4_binary(Cpu &c, std::uint32_t depth, Backs backs, std::uint32_t mid, unsigned result, Op op) {
    enter(c, 80, 48);
    save(c, s2, 32);
    save(c, s1, 16);
    move(c, s2, a0);
    save(c, s0, 0);
    move(c, s1, a1);
    c.budget -= 9;
    move(c, s0, a2);
    CALL(kVuEnter, backs.after_enter);
    const Vec4 out{reg(c, s2)}, a{reg(c, s1)}, b{reg(c, s0)};
    li(c, v0, reg(c, sp) + 64u);
    op(c, a, b);
    c.budget -= mid;
    Vec4{reg(c, v0)}.store_from(c, result);
    CALL(kVuLeave, backs.after_leave);
    ld128((reg(c, sp) + 64u) & ~15u, c.r[v1]);
    st128(out.at & ~15u, c.r[v1]);
    restore_ra(c, 48);
    restore(c, s2, 32);
    restore(c, s1, 16);
    restore(c, s0, 0);
    c.budget -= 8;
    return leave(c, 80);
}

// *out = *in * s  (a0 = out, a1 = in, f12 = escala; las cuatro componentes).
bool vec4_scale_impl(Cpu &c, std::uint32_t depth, Backs backs) {
    enter(c, 80, 48);
    save(c, s1, 32);
    save(c, s0, 16);
    move(c, s1, a0);
    save_float(c, 0);
    move(c, s0, a1);
    c.budget -= 9;
    c.f[20] = c.f[12];
    CALL(kVuEnter, backs.after_enter);
    const Vec4 out{reg(c, s1)}, in{reg(c, s0)};
    li(c, v0, reg(c, sp) + 64u);
    in.load_into(c, vf::kA);
    li(c, v1, c.f[20]);
    c.vu0.vf[vf::kB] = c.r[v1];
    vu::mulbc4<1>(c.vu0, vf::kXYZW, vf::kC, vf::kA, c.vu0.vf[vf::kB].w[0]);
    c.budget -= 8;
    Vec4{reg(c, v0)}.store_from(c, vf::kC);
    CALL(kVuLeave, backs.after_leave);
    ld128((reg(c, sp) + 64u) & ~15u, c.r[v1]);
    st128(out.at & ~15u, c.r[v1]);
    restore_ra(c, 48);
    restore_float(c, 0);
    restore(c, s1, 32);
    restore(c, s0, 16);
    c.budget -= 8;
    return leave(c, 80);
}

// *out = *in / s  (a0 = out, a1 = in, f12 = divisor): q = 1 / s con la division de VU y se multiplica por q.
bool vec4_divide_impl(Cpu &c, std::uint32_t depth, Backs backs) {
    enter(c, 80, 48);
    save(c, s1, 32);
    save(c, s0, 16);
    move(c, s1, a0);
    save_float(c, 0);
    move(c, s0, a1);
    c.budget -= 9;
    c.f[20] = c.f[12];
    CALL(kVuEnter, backs.after_enter);
    const Vec4 out{reg(c, s1)}, in{reg(c, s0)};
    li(c, v1, c.f[20]);
    li(c, v0, reg(c, sp) + 64u);
    c.vu0.vf[vf::kA] = c.r[v1];
    vu::div(c.vu0, c.vu0.vf[vf::kZeroOneW].w[3], c.vu0.vf[vf::kA].w[0]);
    in.load_into(c, vf::kB);
    vu::mulbc4<1>(c.vu0, vf::kXYZW, vf::kC, vf::kB, c.vu0.q);
    c.budget -= 9;
    Vec4{reg(c, v0)}.store_from(c, vf::kC);
    CALL(kVuLeave, backs.after_leave);
    ld128((reg(c, sp) + 64u) & ~15u, c.r[v1]);
    st128(out.at & ~15u, c.r[v1]);
    restore_ra(c, 48);
    restore_float(c, 0);
    restore(c, s1, 32);
    restore(c, s0, 16);
    c.budget -= 8;
    return leave(c, 80);
}

// f0 = escalar de una cuenta sobre *a y *b  (a0 = a, a1 = b): el resultado queda en el x de vf::kC y se lleva a f0.
template <class Op>
bool vec4_scalar_of_two(Cpu &c, std::uint32_t depth, Backs backs, std::uint32_t mid, Op op) {
    enter(c, 64, 48);
    save(c, s1, 32);
    save(c, s0, 16);
    move(c, s1, a0);
    move(c, s0, a1);
    c.budget -= 8;
    save_float(c, 0);
    CALL(kVuEnter, backs.after_enter);
    const Vec4 a{reg(c, s1)}, b{reg(c, s0)};
    a.load_into(c, vf::kA);
    b.load_into(c, vf::kB);
    op(c);
    c.r[v0] = c.vu0.vf[vf::kC];
    c.f[20] = c.r[v0].w[0];
    c.budget -= mid;
    CALL(kVuLeave, backs.after_leave);
    c.f[0] = c.f[20];
    restore_ra(c, 48);
    restore(c, s1, 32);
    restore_float(c, 0);
    restore(c, s0, 16);
    c.budget -= 7;
    return leave(c, 64);
}

// ---- funciones de un vector ----------------------------------------------------------------------------------------

// FUN_00323B10 y FUN_00323900 (copias): *out = *in * s. Evidencia: traduccion (mulbc4 con la x de vf5 = f12). Confianza: media.
bool vec4_scale_00323B10(Cpu &c, std::uint32_t depth) { return vec4_scale_impl(c, depth, {0x00323B34u, 0x00323B54u}); }

bool vec4_scale_copy_00323900(Cpu &c, std::uint32_t depth) { return vec4_scale_impl(c, depth, {0x00323924u, 0x00323944u}); }

// FUN_00323890 y FUN_00323A50 (copias): *out = *in / s. Evidencia: traduccion (div de VU, mulbc4 por q). Confianza: media.
bool vec4_divide(Cpu &c, std::uint32_t depth) { return vec4_divide_impl(c, depth, {0x003238B4u, 0x003238D8u}); }

bool vec4_divide_copy(Cpu &c, std::uint32_t depth) { return vec4_divide_impl(c, depth, {0x00323A74u, 0x00323A98u}); }

// FUN_00323C90: *out = *a * *b componente a componente. Evidencia: traduccion (mul4 de las cuatro). Confianza: media.
bool vec4_mul_components_00323C90(Cpu &c, std::uint32_t depth) {
    return vec4_binary(c, depth, {0x00323CB4u, 0x00323CCCu}, 6, vf::kC, [](Cpu &c, Vec4 a, Vec4 b) {
        a.load_into(c, vf::kA);
        b.load_into(c, vf::kB);
        vu::mul4<1>(c.vu0, vf::kXYZW, vf::kC, vf::kA, vf::kB);
    });
}

// FUN_00323C30 y FUN_00323970 (copias): *out = *a + *b (las cuatro componentes). Evidencia: traduccion (add4). Confianza: media.
template <class = void>
bool vec4_add_impl(Cpu &c, std::uint32_t depth, Backs backs) {
    return vec4_binary(c, depth, backs, 6, vf::kC, [](Cpu &c, Vec4 a, Vec4 b) {
        a.load_into(c, vf::kA);
        b.load_into(c, vf::kB);
        vu::add4<1>(c.vu0, vf::kXYZW, vf::kC, vf::kA, vf::kB);
    });
}

bool vec4_add_00323C30(Cpu &c, std::uint32_t depth) { return vec4_add_impl(c, depth, {0x00323C54u, 0x00323C6Cu}); }

bool vec4_add_copy_00323970(Cpu &c, std::uint32_t depth) { return vec4_add_impl(c, depth, {0x00323994u, 0x003239ACu}); }

// FUN_00323CF0: *out = *a x *b, producto vectorial de xyz con w = 1. opmula/opmsub son las dos mitades del producto
// vectorial de VU; move4 con dest = w copia el 1 de vf0. Confianza: media (orden de a y b sin probar con numeros reales).
bool vec3_cross_00323CF0(Cpu &c, std::uint32_t depth) {
    return vec4_binary(c, depth, {0x00323D14u, 0x00323D34u}, 8, vf::kC, [](Cpu &c, Vec4 a, Vec4 b) {
        a.load_into(c, vf::kA);
        b.load_into(c, vf::kB);
        vu::opmula4<0>(c.vu0, vf::kA, vf::kB);
        vu::opmsub4<1>(c.vu0, vf::kC, vf::kB, vf::kA);
        vu::move4(c.vu0, vf::kW, vf::kC, vf::kZeroOneW);
    });
}

// FUN_003239D0: *out = *vec x *mat (a0 = out, a1 = vec de 4, a2 = Mat4): cada componente de vec pesa una fila de la matriz
// (mulabc/maddabc con x, y, z y maddbc con w); la matriz se usa por filas, vec por la izquierda.
// Evidencia: traduccion de 0x3239D0. Confianza: media.
bool vec4_transform_mat4(Cpu &c, std::uint32_t depth) {
    return vec4_binary(c, depth, {0x003239F4u, 0x00323A24u}, 12, vf::kOutputRow, [](Cpu &c, Vec4 vec, Vec4 mat) {
        const Mat4 m{mat.at};
        vec.load_into(c, vf::kA);
        for (unsigned i = 0; i < 4; ++i) m.row(i).load_into(c, vf::kB + i);
        const Reg128 &in = c.vu0.vf[vf::kA];
        vu::mulabc4<0>(c.vu0, vf::kXYZW, vf::kB, in.w[0]);
        vu::maddabc4<0>(c.vu0, vf::kXYZW, vf::kB + 1, in.w[1]);
        vu::maddabc4<0>(c.vu0, vf::kXYZW, vf::kB + 2, in.w[2]);
        vu::maddbc4<1>(c.vu0, vf::kXYZW, vf::kOutputRow, vf::kB + 3, in.w[3]);
    });
}

// FUN_00323D60: f0 = producto escalar de *a y *b con las cuatro componentes. Evidencia: traduccion. Confianza: media.
bool vec4_dot_00323D60(Cpu &c, std::uint32_t depth) {
    return vec4_scalar_of_two(c, depth, {0x00323D80u, 0x00323DA8u}, 10, [](Cpu &c) {
        vu::mul4<0>(c.vu0, vf::kXYZW, vf::kC, vf::kA, vf::kB);
        vu::addbc4<0>(c.vu0, vf::kX, vf::kC, vf::kC, c.vu0.vf[vf::kC].w[1]);
        vu::addbc4<0>(c.vu0, vf::kX, vf::kC, vf::kC, c.vu0.vf[vf::kC].w[2]);
        vu::addbc4<1>(c.vu0, vf::kX, vf::kC, vf::kC, c.vu0.vf[vf::kC].w[3]);
    });
}

// FUN_00323DD0: f0 = producto escalar de *a y *b con xyz (sin w). Evidencia: traduccion. Confianza: media.
bool vec3_dot_00323DD0(Cpu &c, std::uint32_t depth) {
    return vec4_scalar_of_two(c, depth, {0x00323DF0u, 0x00323E14u}, 9, [](Cpu &c) {
        vu::mul4<0>(c.vu0, vf::kXYZ, vf::kC, vf::kA, vf::kB);
        vu::addbc4<0>(c.vu0, vf::kX, vf::kC, vf::kC, c.vu0.vf[vf::kC].w[1]);
        vu::addbc4<1>(c.vu0, vf::kX, vf::kC, vf::kC, c.vu0.vf[vf::kC].w[2]);
    });
}

// FUN_00323B80: *out = *a - *b (las cuatro componentes). Evidencia: traduccion (sub4). Confianza: media.
bool vec4_subtract_00323B80(Cpu &c, std::uint32_t depth) {
    return vec4_binary(c, depth, {0x00323BA4u, 0x00323BBCu}, 6, vf::kC, [](Cpu &c, Vec4 a, Vec4 b) {
        a.load_into(c, vf::kA);
        b.load_into(c, vf::kB);
        vu::sub4<1>(c.vu0, vf::kXYZW, vf::kC, vf::kA, vf::kB);
    });
}

// FUN_00323AC0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 1184A0, 1184F8. Evidencia: traduccion. Confianza: baja.
bool vec4_scale_inplace_00323AC0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 48u); sp0 = reg(c, sp);
    st64((sp0 + 32u), c.r[ra].d[0]);
    st128((sp0 + 16u) & ~15u, c.r[s0]);
    st32((sp0), c.f[20]);
    c.r[s0].d[0] = c.r[a0].d[0] + 0ull;
    c.budget -= 7;
    c.f[20] = c.f[12]; CALL(0x001184A0u, 0x00323ADCu);
    ld128((reg(c, s0)) & ~15u, c.vu0.vf[4]);
    li(c, v0, c.f[20]);
    c.vu0.vf[5] = c.r[v0];
    vu::mulbc4<1>(c.vu0, 15u, 6u, 4u, c.vu0.vf[5].w[0]);
    c.budget -= 7;
    st128((reg(c, s0)) & ~15u, c.vu0.vf[6]); CALL(0x001184F8u, 0x00323AF8u);
    c.r[v0].d[0] = c.r[s0].d[0] + 0ull;
    c.r[ra].d[0] = ld64((sp0 + 32u));
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.f[20] = ld32((sp0));
    c.budget -= 6;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 48u);  c.pc = to; return true; }
}

// ---- bloque 4 ---------------------------------------------------------------------------------------------------

// FUN_00323BE0: *a += *b (las cuatro componentes) y devuelve a  (a0 = a, a1 = b). Evidencia: traduccion. Confianza: media.
bool vec4_add_in_place_00323BE0(Cpu &c, std::uint32_t depth) {
    enter(c, 48, 32);
    save(c, s1, 16);
    save(c, s0, 0);
    move(c, s1, a0);
    c.budget -= 7;
    move(c, s0, a1);
    CALL(kVuEnter, 0x00323BFCu);
    const Vec4 a{reg(c, s1)}, b{reg(c, s0)};
    a.load_into(c, vf::kA);
    b.load_into(c, vf::kB);
    vu::add4<1>(c.vu0, vf::kXYZW, vf::kC, vf::kA, vf::kB);
    c.budget -= 5;
    a.store_from(c, vf::kC);
    CALL(kVuLeave, 0x00323C10u);
    move(c, v0, s1);
    restore_ra(c, 32);
    restore(c, s1, 16);
    restore(c, s0, 0);
    c.budget -= 6;
    return leave(c, 48);
}

// FUN_00323E30: f0 = longitud de *v (raiz de x*x + y*y + z*z)  (a0 = v).
// Evidencia: traduccion de 0x323E30 (mul4 de xyz, suma de x+y+z, sqrt de VU, resultado en x). Confianza: media.
bool vec3_length_00323E30(Cpu &c, std::uint32_t depth) {
    enter(c, 48, 32);
    save(c, s0, 16);
    move(c, s0, a0);
    c.budget -= 6;
    save_float(c, 0);
    CALL(kVuEnter, 0x00323E48u);
    const Vec4 v{reg(c, s0)};
    v.load_into(c, vf::kA);
    vu::mul4<0>(c.vu0, vf::kXYZ, vf::kB, vf::kA, vf::kA);
    vu::addbc4<0>(c.vu0, vf::kX, vf::kB, vf::kB, c.vu0.vf[vf::kB].w[1]);
    vu::addbc4<0>(c.vu0, vf::kX, vf::kB, vf::kB, c.vu0.vf[vf::kB].w[2]);
    vu::sqrt(c.vu0, c.vu0.vf[vf::kB].w[0]);
    vu::addbc4<1>(c.vu0, vf::kX, vf::kC, vf::kZeroOneW, c.vu0.q);
    c.r[v0] = c.vu0.vf[vf::kC];
    c.f[20] = c.r[v0].w[0];
    c.budget -= 11;
    CALL(kVuLeave, 0x00323E74u);
    c.f[0] = c.f[20];
    restore_ra(c, 32);
    restore(c, s0, 16);
    restore_float(c, 0);
    c.budget -= 6;
    return leave(c, 48);
}

// FUN_00323E90: acota cada componente de *v entre f12 (minimo) y f13 (maximo), en sitio, y devuelve v  (a0 = v).
// Evidencia: traduccion de 0x323E90 (maxbc con f12, minibc con f13). Confianza: media (cual es minimo y cual maximo sale del
// orden max-luego-min).
bool vec4_clamp(Cpu &c, std::uint32_t depth) {
    enter(c, 48, 32);
    save(c, s0, 16);
    st32(reg(c, sp) + 4u, c.f[21]);
    move(c, s0, a0);
    save_float(c, 0);
    c.f[21] = c.f[12];
    c.budget -= 9;
    c.f[20] = c.f[13];
    CALL(kVuEnter, 0x00323EB4u);
    const Vec4 v{reg(c, s0)};
    v.load_into(c, vf::kA);
    li(c, v0, c.f[21]);
    c.vu0.vf[vf::kB] = c.r[v0];
    li(c, v0, c.f[20]);
    c.vu0.vf[vf::kC] = c.r[v0];
    vu::maxbc4(c.vu0, vf::kXYZW, 7, vf::kA, c.vu0.vf[vf::kB].w[0]);
    vu::minibc4(c.vu0, vf::kXYZW, 8, 7, c.vu0.vf[vf::kC].w[0]);
    c.budget -= 11;
    v.store_from(c, 8);
    CALL(kVuLeave, 0x00323EE0u);
    move(c, v0, s0);
    restore_ra(c, 32);
    restore(c, s0, 16);
    c.f[21] = ld32(reg(c, sp) + 4u);
    restore_float(c, 0);
    c.budget -= 7;
    return leave(c, 48);
}

// FUN_00323F00: normaliza *v en sitio (xyz por 1/raiz de x*x + y*y + z*z; w queda con el producto q de VU) y devuelve v
// en v0  (a0 = v).
// Evidencia: traduccion de 0x323F00 (mul4 de xyz, suma, rsqrt con vf0.w, mulbc4 de xyz por q). Confianza: media.
bool vec3_normalize_00323F00(Cpu &c, std::uint32_t depth) {
    enter(c, 32, 16);
    save(c, s0, 0);
    c.budget -= 5;
    move(c, s0, a0);
    CALL(kVuEnter, 0x00323F14u);
    const Vec4 v{reg(c, s0)};
    v.load_into(c, vf::kA);
    vu::mul4<0>(c.vu0, vf::kXYZ, vf::kB, vf::kA, vf::kA);
    vu::addbc4<0>(c.vu0, vf::kX, vf::kB, vf::kB, c.vu0.vf[vf::kB].w[1]);
    vu::addbc4<0>(c.vu0, vf::kX, vf::kB, vf::kB, c.vu0.vf[vf::kB].w[2]);
    vu::rsqrt(c.vu0, c.vu0.vf[vf::kZeroOneW].w[3], c.vu0.vf[vf::kB].w[0]);
    vu::mulbc4<1>(c.vu0, vf::kXYZ, vf::kA, vf::kA, c.vu0.q);
    c.budget -= 9;
    v.store_from(c, vf::kA);
    CALL(kVuLeave, 0x00323F38u);
    move(c, v0, s0);
    restore_ra(c, 16);
    restore(c, s0, 0);
    c.budget -= 5;
    return leave(c, 32);
}
