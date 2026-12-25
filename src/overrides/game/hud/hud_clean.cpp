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

// hud_life_bar_set_life_001C9000: pone la vida de la barra +100 en *a1 recortada a [0, 200]. Si cambio y la barra no estaba
// marcada (+120) con el contador +108 en 0 o menos, sale ahi; si no, borra la marca, guarda la vida anterior en +104 y pone
// +108 en 0. Tiene un punto de corte cuando la vida queda en 0. Confianza: media en el sentido de +104/+108.
bool hud_life_bar_set_life_001C9000(Cpu &c) {
    constexpr std::uint32_t kMaxLife = 0x43480000u;  // 200.0
    const std::uint32_t bar = argument(c, 0);
    c.f[1] = ld32(c.r[a1].w[0]);
    c.f[2] = ld32(bar + 100u);
    fpu_compare(c, fp::key(c.f[2]) == fp::key(c.f[1]));
    cost(c, 5);
    if ((c.fcr31 & kFpuCondition) == 0) {
        c.f[0] = 0u;
        fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
        cost(c, 5);
        const bool empty = (c.fcr31 & kFpuCondition) != 0;
        st32(bar + 100u, c.f[1]);
        if (empty) {
            cost(c, 2);
            st32(bar + 100u, c.f[0]);
            if (cut_point(c, 0x001C9044u)) return true;
        } else {
            li(c, v1, kMaxLife);
            c.f[0] = kMaxLife;
            fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
            cost(c, 6);
            if ((c.fcr31 & kFpuCondition) == 0) {
                st32(bar + 100u, c.f[0]);
                cost(c, 1);
            }
        }
        c.r[v1].d[0] = ld8(bar + 120u);
        cost(c, 3);
        if (c.r[v1].d[0] == 0u) {
            c.f[1] = ld32(bar + 108u);
            c.f[0] = 0u;
            fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
            cost(c, 6);
            if ((c.fcr31 & kFpuCondition) != 0) {
                cost(c, 2);
                return return_nothing(c);
            }
            cost(c, 2);
        } else {
            cost(c, 1);
        }
        st8(bar + 120u, 0u);
        st32(bar + 104u, c.f[2]);
        st32(bar + 108u, 0u);
        cost(c, 2);
    }
    cost(c, 2);
    return return_nothing(c);
}

// ---- lote pc2-l12 ----

// hud_clock_expired_001C6D00: v0 = 1 si el reloj no esta parado (bit 0 de banderas apagado) y le queda menos de 1.0
// segundo; si no 0 (f0 queda en 1.0 si miro los segundos). Confianza: alta en lo que hace.
bool clock_expired(Cpu &c) {
    const std::uint32_t clock = argument(c, 0);
    c.r[v0].d[0] = (ld16(clock + reloj_combate::banderas) & 1u) == 0u ? 1u : 0u;
    cost(c, 7);
    if (c.r[v0].d[0] != 0u) {
        constexpr std::uint32_t kOne = 0x3F800000u;
        c.f[0] = kOne;
        fpu_compare(c, fp::key(ld32(clock + reloj_combate::segundos)) < fp::key(kOne));
        cost(c, 7);
        li(c, v0, 1);
        if ((c.fcr31 & kFpuCondition) == 0) {
            li(c, v0, 0);
            cost(c, 1);
        }
    }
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
