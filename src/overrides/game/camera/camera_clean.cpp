// Version limpia de funciones del modulo camera (ver la explicacion en overrides_clean.cpp). Se incluye desde
// overrides_clean.cpp dentro de su espacio de nombres; usa sus ayudantes y los de los modulos incluidos antes.

namespace clean {

// fight_camera_stop_shake_00288D20: apaga el temblor de la camara de pelea (amplitud y caida en 0). Confianza: alta.
bool fight_camera_stop_shake_00288D20(Cpu &c) {
    const std::uint32_t camera = argument(c, 0);
    st32(camera + camara_pelea::temblor, 0u);
    cost(c, 3);
    st32(camera + camara_pelea::temblor_caida, 0u);
    return return_nothing(c);
}

// fight_camera_shake_00288D30: arranca el temblor con amplitud f12 y caida f13. Confianza: alta.
bool fight_camera_shake_00288D30(Cpu &c) {
    const std::uint32_t camera = argument(c, 0);
    st32(camera + camara_pelea::temblor, c.f[12]);
    cost(c, 3);
    st32(camera + camara_pelea::temblor_caida, c.f[13]);
    return return_nothing(c);
}

// FUN_00285F60 (suma) y FUN_00285FA0 (resta): a0 = (a1 +/- a2) en x, y, z con w = 1.0 (v1 queda con 1.0 en bits y
// f0 con x). Lee todo antes de escribir. Confianza: alta.
bool point_add_or_sub(Cpu &c, bool subtract) {
    constexpr std::uint32_t kOne = 0x3F800000u;
    const std::uint32_t out = argument(c, 0), left = argument(c, 1), right = argument(c, 2);
    li(c, v1, kOne);
    std::uint32_t a[3], b[3];
    for (std::uint32_t i = 0; i < 3u; ++i) {
        a[i] = ld32(left + 4u * i);
        b[i] = ld32(right + 4u * i);
    }
    auto combine = [&](std::uint32_t i) {
        return subtract ? fp::ee::sub(c.fcr31, a[i], b[i]) : fp::ee::add(c.fcr31, a[i], b[i]);
    };
    c.f[0] = combine(0);
    const std::uint32_t y = combine(1);
    st32(out, c.f[0]);
    const std::uint32_t z = combine(2);
    st32(out + 4u, y);
    st32(out + 8u, z);
    cost(c, 15);
    st32(out + 12u, kOne);
    return return_nothing(c);
}


// ---- lote pc2-l11 ----

// FUN_001591C0: recorre entradas de 8 bytes desde a0 (clave u16 en +4) mientras la clave no pase el decimal *a2, como mucho
// *a1 entradas, y devuelve la entrada donde paro (v0 = a0; a3 = cuantas avanzo + 1). La rama de clave negativa del original no
// se da (la clave es u16). Punto de corte por vuelta. Confianza: alta en lo que hace.
bool find_key_above_001591C0(Cpu &c) {
    c.r[v0].d[0] = ld16(c.r[a0].w[0] + 4u);
    c.f[1] = ld32(c.r[a2].w[0]);
    cost(c, 4);
    li(c, a3, 0);
    c.f[0] = fp::cvt_s_w(c.r[v0].w[0]);
    cost(c, 3);
    fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
    cost(c, 3);
    if ((c.fcr31 & kFpuCondition) == 0) {
        set32(c.r[a1], ld32(c.r[a1].w[0]));
        cost(c, 1);
        for (;;) {
            set32(c.r[a3], c.r[a3].w[0] + 1u);
            c.r[at].d[0] = c.r[a3].sd[0] < c.r[a1].sd[0] ? 1u : 0u;
            cost(c, 4);
            if (c.r[at].d[0] == 0u) break;
            set32(c.r[a0], c.r[a0].w[0] + 8u);
            c.r[v0].d[0] = ld16(c.r[a0].w[0] + 4u);
            cost(c, 4);
            c.f[0] = fp::cvt_s_w(c.r[v0].w[0]);
            cost(c, 3);
            fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
            cost(c, 3);
            if ((c.fcr31 & kFpuCondition) != 0) {
                cost(c, 1);
                break;
            }
            if (cut_point(c, 0x00159208u)) return true;
        }
    }
    cost(c, 2);
    return return_unsigned(c, c.r[a0].d[0]);
}

// ---- lote 13 (2026-12-14) ----

// FUN_00159270: como find_key_above_001591C0 (contador en t0, punto de corte por vuelta) y despues devuelve en f0 el decimal de la
// entrada donde paro. Si avanzo alguna entrada, a3 no es 0 y ni esa entrada ni la anterior tienen el bit 0 de +6, interpola
// entre la anterior (valor en -8, clave en -4) y esta: anterior + (esta - anterior) * f, con f = (*a2 - clave anterior) /
// (clave - clave anterior) si *a2 no llego a la clave, o 1.0 si llego. La rama de clave negativa del original no se da
// (las claves son u16). Confianza: alta en lo que hace.
bool sample_keyed_float_00159270(Cpu &c) {
    c.r[v0].d[0] = ld16(c.r[a0].w[0] + 4u);
    c.f[1] = ld32(c.r[a2].w[0]);
    cost(c, 4);
    li(c, t0, 0);
    c.f[0] = fp::cvt_s_w(c.r[v0].w[0]);
    cost(c, 3);
    fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
    cost(c, 3);
    if ((c.fcr31 & kFpuCondition) == 0) {
        set32(c.r[a1], ld32(c.r[a1].w[0]));
        cost(c, 1);
        for (;;) {
            set32(c.r[t0], c.r[t0].w[0] + 1u);
            c.r[at].d[0] = c.r[t0].sd[0] < c.r[a1].sd[0] ? 1u : 0u;
            cost(c, 4);
            if (c.r[at].d[0] == 0u) break;
            set32(c.r[a0], c.r[a0].w[0] + 8u);
            c.r[v0].d[0] = ld16(c.r[a0].w[0] + 4u);
            cost(c, 4);
            c.f[0] = fp::cvt_s_w(c.r[v0].w[0]);
            cost(c, 3);
            fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
            cost(c, 3);
            if ((c.fcr31 & kFpuCondition) != 0) {
                cost(c, 1);
                break;
            }
            if (cut_point(c, 0x001592B8u)) return true;
        }
    }
    const std::uint32_t entry = c.r[a0].w[0];
    cost(c, 2);
    if (c.r[t0].d[0] == 0u || c.r[a3].d[0] == 0u) {
        if (c.r[t0].d[0] != 0u) cost(c, 2);
        c.f[0] = ld32(entry);
        cost(c, 3);
        return return_nothing(c);
    }
    cost(c, 2);
    c.r[v0].d[0] = ld16(entry + 6u) & 1u;
    cost(c, 4);
    if (c.r[v0].d[0] == 0u) {
        c.r[v0].d[0] = ld16(entry - 2u) & 1u;
        cost(c, 4);
    }
    if (c.r[v0].d[0] != 0u) {
        cost(c, 2);
        c.f[0] = ld32(entry);
        if (cut_point(c, 0x00159440u)) return true;
        cost(c, 4);
        return return_nothing(c);
    }
    c.r[a2].d[0] = ld16(entry + 4u);
    li(c, v0, 0x3F800000u);
    c.f[2] = 0x3F800000u;
    const std::uint32_t previous = ld32(entry - 8u);
    c.f[3] = previous;
    c.f[0] = fp::cvt_s_w(c.r[a2].w[0]);
    cost(c, 8);
    fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
    cost(c, 3);
    if ((c.fcr31 & kFpuCondition) != 0) {
        c.r[a1].d[0] = ld16(entry - 4u);
        const std::uint32_t previous_key = fp::cvt_s_w(c.r[a1].w[0]);
        c.f[2] = fp::ee::sub(c.fcr31, c.f[1], previous_key);
        c.f[1] = fp::cvt_s_w(c.r[a2].w[0]);
        c.f[0] = fp::ee::sub(c.fcr31, c.f[1], fp::cvt_s_w(c.r[a1].w[0]));
        c.f[2] = fp::ee::div(c.fcr31, c.f[2], c.f[0]);
        cost(c, 19);
    }
    c.f[1] = ld32(entry);
    c.facc = fp::ee::add(c.fcr31, 0u, previous);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[1], previous);
    c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[0], c.f[2]);
    cost(c, 10);
    return return_nothing(c);
}

// FUN_00289950: constructor: tabla virtual 0x4CAF38 en +292; en +72 un objeto con tabla 0x4B97A0 en +76 (+72 en 0) y un
// solo elemento (+80 en 0, +84 con 0x4B97A0); cuaterniones identidad (0, 0, 0, 1.0) en +96, +112, +176, +208, +240, +256 y
// +272; bytes +288 en 0 y +289 en 1. Los bucles de relleno del original (desenrollados de a ocho) dan una sola vuelta con
// estos tamanos fijos, asi que nunca llegan a sus puntos de corte. Devuelve a0; at, v1 y a1 a a3 quedan como en el original.
// Confianza: alta en lo que hace.
bool construct_4caf38(Cpu &c) {
    constexpr std::uint32_t kOne = 0x3F800000u;
    constexpr std::uint32_t kElementTable = 0x004C0000u - 26720u;
    const std::uint32_t object = argument(c, 0);
    st32(object + 292u, 0x004D0000u - 20680u);
    st32(object + 76u, kElementTable);
    st32(object + 72u, 0u);
    st32(object + 80u, 0u);
    st32(object + 84u, kElementTable);
    for (std::uint32_t quat : {96u, 112u, 176u, 208u, 240u, 256u, 272u}) {
        st32(object + quat, 0u);
        st32(object + quat + 4u, 0u);
        st32(object + quat + 8u, 0u);
        st32(object + quat + 12u, kOne);
    }
    st8(object + 288u, 0u);
    st8(object + 289u, 1u);
    li(c, at, 1);
    li(c, v1, 1);
    li(c, a1, kOne);
    li(c, a2, object + 128u);
    li(c, a3, object + 88u);
    cost(c, 95);
    return return_self(c);
}
}  // namespace clean
