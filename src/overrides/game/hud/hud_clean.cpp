// Version limpia de funciones del modulo hud (ver la explicacion en overrides_clean.cpp). Se incluye desde
// overrides_clean.cpp dentro de su espacio de nombres; usa sus ayudantes y los de los modulos incluidos antes.
// Sin evidencia de que es cada objeto, los nombres dicen lo que hace la funcion y la direccion queda como FUN_xxxxxxxx.

namespace clean {

// FUN_001C7690: 1 si la palabra a0+88 no es 0. Confianza: alta.
bool word_nonzero_001C7690(Cpu &c, std::uint32_t offset) {
    set32(c.r[v0], ld32(argument(c, 0) + offset));
    cost(c, 3);
    return return_unsigned(c, c.r[v0].d[0] != 0 ? 1u : 0u);
}

// FUN_001C7880: pone en 0 las palabras +0, +4 y +8 y devuelve a0. Confianza: alta.
bool clear_three_words_return_self_001C7880(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    st32(object, 0u);
    st32(object + 4u, 0u);
    cost(c, 5);
    st32(object + 8u, 0u);
    return return_self(c);
}


// ---- lote pc2-l11 ----

// hud_life_bar_set_life_001C9000(a0 = barra_vida_hud_2, a1 = vida, float *): la vida que muestra la barra, entre 0 y 200. Si cambio, lo que se acaba de perder (vida_mostrada) vuelve a empezar desde la de
// antes; salvo que ya estuviera quieto (bajada_activa y velocidad_bajada en 0): ahi queda donde estaba.
// MOD-HOOK: la vida mas alta que muestra: kMaxLife. Es solo lo que se dibuja, no la vida del luchador.
bool hud_life_bar_set_life_001C9000(Cpu &c) {
    constexpr Float kMaxLife{f32(200.0f)};
    const std::uint32_t bar = argument(c, 0);
    const Float life{ld32(argument(c, 1))}, before{ld32(bar + barra_vida_hud_2::vida_objetivo)};
    const bool same = equal(c, before, life);
    cost(c, 5);
    if (!same) {
        const bool empty = less_or_equal(c, life, kZero);
        st32(bar + barra_vida_hud_2::vida_objetivo, life.bits);
        leave_in_f0(c, empty ? kZero : kMaxLife);
        cost(c, empty ? 7 : 11);
        if (empty) {
            st32(bar + barra_vida_hud_2::vida_objetivo, kZero.bits);
            c.f[2] = before.bits;  // si se corta aca, sigue el original, que la espera en f2
            if (cut_point(c, 0x001C9044u)) return true;
        } else if (!less_or_equal(c, life, kMaxLife)) {
            st32(bar + barra_vida_hud_2::vida_objetivo, kMaxLife.bits);
            cost(c, 1);
        }
        const std::uint32_t falling = ld8(bar + barra_vida_hud_2::bajada_activa);
        leave_in_v1(c, falling);
        cost(c, 3);
        if (falling == 0u) {
            leave_in_f0(c, kZero);
            cost(c, 8);
            if (less_or_equal(c, Float{ld32(bar + barra_vida_hud_2::velocidad_bajada)}, kZero)) return return_nothing(c);
        } else {
            cost(c, 1);
        }
        st8(bar + barra_vida_hud_2::bajada_activa, 0u);
        st32(bar + barra_vida_hud_2::vida_mostrada, before.bits);
        st32(bar + barra_vida_hud_2::velocidad_bajada, kZero.bits);
        cost(c, 2);
    }
    cost(c, 2);
    return return_nothing(c);
}

// ---- lote pc2-l12 ----

// hud_clock_expired_001C6D00(a0 = reloj_combate): v0 = si se acabo el tiempo: el reloj no esta parado y le queda menos de un segundo.
// MOD-HOOK: de esto depende que la ronda termine por tiempo: kStopped (el bit que lo para) y el segundo que tiene que quedar.
bool clock_expired(Cpu &c) {
    constexpr std::uint32_t kStopped = 1u;
    const std::uint32_t clock = argument(c, 0);
    bool expired = (ld16(clock + reloj_combate::banderas) & kStopped) == 0u;
    cost(c, 7);
    if (expired) {
        expired = less(c, Float{ld32(clock + reloj_combate::segundos)}, kOne);
        leave_in_f0(c, kOne);
        cost(c, expired ? 7 : 8);
    }
    c.r[v0].d[0] = expired;
    cost(c, 2);
    return return_nothing(c);
}

// ---- lote 13 (2026-12-14) ----

// FUN_00492750: carga las tablas de decimales del hud en 0x4680D0: (51, 64, 4032, 1.0, 462, 64, 4032, 1.0) y, desde
// 0x468100, 24 valores entre 0, 0.1, 0.5, 0.9 y 1.0. v1 queda en 1.0. Confianza: alta en lo que hace; el uso de cada valor
// no esta visto.
bool load_hud_float_tables_00492750(Cpu &c) {
    constexpr std::uint32_t kOne = 0x3F800000u;
    constexpr std::uint32_t kNineTenths = 0x3F666666u;  // 0.9
    constexpr std::uint32_t kHalf = 0x3F000000u;
    constexpr std::uint32_t kTenth = 0x3DCCCCCDu;
    static constexpr std::uint32_t kFirst[] = {0x424C0000u, 0x42800000u, 0x457C0000u, kOne,
                                               0x43E70000u, 0x42800000u, 0x457C0000u, kOne};
    static constexpr std::uint32_t kSecond[] = {kNineTenths, 0u,   0u,    kOne, kNineTenths, 0u, 0u,    kOne,
                                                0u,     0u,   kOne,  kOne, 0u,     0u, kHalf, kOne,
                                                0u,     kOne, 0u,    kOne, kTenth, kHalf, 0u, kOne};
    constexpr std::uint32_t kFirstAt = 0x00470000u - 32560u;
    constexpr std::uint32_t kSecondAt = 0x00470000u - 32512u;
    for (std::uint32_t i = 0; i < 8u; ++i) st32(kFirstAt + 4u * i, kFirst[i]);
    for (std::uint32_t i = 0; i < 24u; ++i) st32(kSecondAt + 4u * i, kSecond[i]);
    li(c, v1, kOne);
    cost(c, 75);
    return return_nothing(c);
}
}  // namespace clean
