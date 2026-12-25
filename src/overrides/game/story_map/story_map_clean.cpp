// Version limpia de funciones del modulo story_map (ver la explicacion en overrides_clean.cpp). Se incluye desde
// overrides_clean.cpp dentro de su espacio de nombres; usa sus ayudantes y los de los modulos incluidos antes.
// Sin evidencia de que es cada objeto, los nombres dicen lo que hace la funcion y la direccion queda como FUN_xxxxxxxx.

namespace clean {

// FUN_00376F90: devuelve la direccion a0+17744 (un sub-objeto incrustado). Confianza: alta.
bool address_of(Cpu &c, std::uint32_t offset) {
    cost(c, 2);
    return return_word(c, argument(c, 0) + offset);
}

// Palabra +offset del objeto apuntado por a0+child (v0 guarda primero el puntero): FUN_00379AF0 (+80),
// FUN_00379B00 (+124), FUN_00379B10 (+60) y FUN_00379B40 (+144), todas con child = 60. Confianza: alta.
bool child_word(Cpu &c, std::uint32_t child, std::uint32_t offset) {
    set32(c.r[v0], ld32(argument(c, 0) + child));
    cost(c, 3);
    return return_word(c, ld32(c.r[v0].w[0] + offset));
}

// Byte +offset del objeto apuntado por la palabra a0+0: FUN_003B9EC0 (+108). Confianza: alta.
bool pointed_byte(Cpu &c, std::uint32_t offset) {
    set32(c.r[v0], ld32(argument(c, 0)));
    cost(c, 3);
    return return_unsigned(c, ld8(c.r[v0].w[0] + offset));
}

// FUN_00377000: copia el u16 a1+16818 al u16 a0+0 (v1 queda con el valor). Confianza: alta.
bool copy_u16_16818(Cpu &c) {
    c.r[v1].d[0] = ld16(argument(c, 1) + 16818u);
    cost(c, 3);
    st16(argument(c, 0), static_cast<std::uint16_t>(c.r[v1].w[0]));
    return return_nothing(c);
}

// FUN_0037BE00: 1 si el u16 a0+0 es distinto de 100. Confianza: alta.
bool u16_not_100_0037BE00(Cpu &c) {
    const std::uint32_t value = ld16(argument(c, 0));
    cost(c, 4);
    return return_unsigned(c, value != 100u ? 1u : 0u);
}


// Compara los u16 apuntados por a0 y a1 (v1 queda con el de a1): FUN_00376FB0 da 1 si son iguales y FUN_00376FE0 da 1
// si son distintos. Confianza: alta.
bool u16_pointed_equal(Cpu &c, bool equal) {
    c.r[v1].d[0] = ld16(argument(c, 1));
    const std::uint64_t first = ld16(argument(c, 0));
    cost(c, 5);
    const bool same = (c.r[v1].d[0] ^ first) == 0u;
    return return_unsigned(c, same == equal ? 1u : 0u);
}

// Pone en 0 los bytes a0+0, +1 y +2 y devuelve a0: FUN_00379780 y FUN_003797A0. Confianza: alta.
bool clear_three_bytes_return_self(Cpu &c) {
    const std::uint32_t at = argument(c, 0);
    st8(at, 0u);
    st8(at + 1u, 0u);
    cost(c, 5);
    st8(at + 2u, 0u);
    return return_self(c);
}

// Copia los bytes a1+0, +1 y +2 a a0 y devuelve a0 (v1 queda con el tercero): FUN_00379540 y FUN_00379560. Se leen los
// tres antes de escribir, como el original. Confianza: alta.
bool copy_three_bytes_return_self(Cpu &c) {
    const std::uint32_t from = argument(c, 1);
    const std::uint32_t to = argument(c, 0);
    const std::uint8_t first = static_cast<std::uint8_t>(ld8(from));
    const std::uint8_t second = static_cast<std::uint8_t>(ld8(from + 1u));
    c.r[v1].d[0] = ld8(from + 2u);
    st8(to, first);
    st8(to + 1u, second);
    cost(c, 8);
    st8(to + 2u, static_cast<std::uint8_t>(c.r[v1].w[0]));
    return return_self(c);
}

// FUN_00379760: pone en 0 los bytes a0+14 a a0+19 y devuelve a0. Confianza: alta.
bool clear_bytes_14_to_19_return_self_00379760(Cpu &c) {
    const std::uint32_t at = argument(c, 0);
    st8(at + 14u, 0u);
    st8(at + 15u, 0u);
    st8(at + 16u, 0u);
    st8(at + 17u, 0u);
    st8(at + 18u, 0u);
    cost(c, 8);
    st8(at + 19u, 0u);
    return return_self(c);
}

// FUN_0037BE10: float a0+340 = f12, u16 a0+336 = a1 y u16 a0+0 = 200 (v1 queda en 200). Confianza: alta.
bool set_340_336_and_200_0037BE10(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    st32(object + 340u, c.f[12]);
    set32(c.r[v1], 200u);
    st16(object + 336u, static_cast<std::uint16_t>(argument(c, 1)));
    cost(c, 5);
    st16(object, 200u);
    return return_nothing(c);
}

// FUN_003783B0: u16 de la tabla global 0x47A940 indexada por el u16 a0+2 (v1 queda con el indice por 2). Confianza: alta.
bool u16_table_by_field_2(Cpu &c) {
    set32(c.r[v1], ld16(argument(c, 0) + 2u) << 1);
    cost(c, 7);
    return return_unsigned(c, ld16(0x0047A940u + c.r[v1].w[0]));
}

// FUN_003798B0: u16 de la tabla global 0x47A82E indexada por a0 & 0xFFFF (v1 queda con el indice por 2). Confianza: alta.
bool u16_table_47a82e(Cpu &c) {
    set32(c.r[v1], (argument(c, 0) & 0xFFFFu) << 1);
    cost(c, 7);
    return return_unsigned(c, ld16(0x0047A82Eu + c.r[v1].w[0]));
}

// Reinicia una pantalla: u16 +0, paso (+60) y u16 +66 en 0, byte +65 en 0 y byte +64 en 1 (v1 queda en 1).
// FUN_0039D6E0 (story_map) y FUN_00222A10 (mode_select, que ademas pone en 0 el byte +124). Confianza: alta.
bool screen_reset_step(Cpu &c, bool clear_124) {
    const std::uint32_t screen = argument(c, 0);
    st16(screen, 0u);
    set32(c.r[v1], 1u);
    st16(screen + pantalla::paso, 0u);
    if (clear_124) st8(screen + 124u, 0u);
    st8(screen + 65u, 0u);
    st16(screen + 66u, 0u);
    cost(c, clear_124 ? 8 : 7);
    st8(screen + 64u, 1u);
    return return_nothing(c);
}

// FUN_00379B20: direccion de la entrada (a1 & 0xFFFF) de una tabla de registros de 272 bytes que empieza en la palabra
// +148 del hijo a0+60 (v1 queda con el desplazamiento). Confianza: alta.
bool child_60_entry_272_00379B20(Cpu &c) {
    const std::uint32_t child = ld32(argument(c, 0) + 60u);
    set32(c.r[v1], (argument(c, 1) & 0xFFFFu) * 272u);
    cost(c, 8);
    return return_word(c, ld32(child + 148u) + c.r[v1].w[0]);
}

// FUN_00376F40: float a0+92 = min(f12, 200.0) (f0 y v1 quedan con 200.0; c.lt.s f12 <= 200 fija la condicion).
// Confianza: alta.
bool set_float_92_at_most_200_00376F40(Cpu &c) {
    constexpr std::uint32_t kLimit = 0x43480000u;  // 200.0
    std::uint32_t value = c.f[12];
    c.r[v1].sd[0] = static_cast<std::int32_t>(kLimit);
    c.f[0] = kLimit;
    fpu_compare(c, fp::key(value) <= fp::key(c.f[0]));
    cost(c, 6);
    if ((c.fcr31 & kFpuCondition) == 0) {
        value = c.f[0];
        cost(c, 1);
    }
    cost(c, 2);
    st32(argument(c, 0) + 92u, value);
    return return_nothing(c);
}

// FUN_00334350: u16 +0 = 0xFFFF, +2 = 99, +4 = 255, +6 = 0xFFFF y palabra +8 = 0 (v1 queda en -1). Confianza: alta.
bool reset_99_255_record_00334350(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    st16(object, 0xFFFFu);
    st16(object + 2u, 99u);
    st16(object + 4u, 255u);
    set32(c.r[v1], 0u - 1u);
    st16(object + 6u, 0xFFFFu);
    cost(c, 10);
    st32(object + 8u, 0u);
    return return_nothing(c);
}

// FUN_00379C10 (field 128), 00379C40 (112), 00379C70 (108): con t = la palabra `field` del hijo a0+60, devuelve palabra t+24
// + la palabra de la tabla t+20 en el indice (a1 & 0xFFFF) (v1 queda con esa palabra). Confianza: alta.
bool child_60_table_offset(Cpu &c, std::uint32_t field) {
    const std::uint32_t child = ld32(argument(c, 0) + 60u);
    const std::uint32_t index = (argument(c, 1) & 0xFFFFu) << 2;
    const std::uint32_t table = ld32(child + field);
    set32(c.r[v1], ld32(ld32(table + 20u) + index));
    cost(c, 10);
    return return_word(c, ld32(table + 24u) + c.r[v1].w[0]);
}


// ---- lote pc2-l10 ----

// FUN_0037AE10: reinicia el registro de 20 bytes de a0: mitad +0 = 0xFFFF, mitad +2 = 0, palabras +4 y +8 = 0, mitad +12 = 0
// y bytes +14 a +19 = 0 (v1 queda en -1). Es el mismo registro que copian 003794E0 y limpian 00379760. Confianza: alta.
bool reset_record_20(Cpu &c) {
    const std::uint32_t record = argument(c, 0);
    set32(c.r[v1], 0u - 1u);
    st16(record, 0xFFFFu);
    st16(record + 2u, 0u);
    st32(record + 4u, 0u);
    st32(record + 8u, 0u);
    for (std::uint32_t at = 14u; at < 20u; ++at) st8(record + at, 0u);
    cost(c, 13);
    st16(record + 12u, 0u);
    return return_nothing(c);
}

// FUN_003794E0: copia el registro de 20 bytes de a1 a a0 (mitades +0 +2 +12, palabras +4 +8, bytes +14 a +19) en el orden del
// original; devuelve a0. f0 queda con la palabra +8 y v1 con el byte +19. Confianza: alta.
bool copy_record_20_return_self_003794E0(Cpu &c) {
    const std::uint32_t from = argument(c, 1);
    const std::uint32_t to = argument(c, 0);
    const std::uint16_t id = static_cast<std::uint16_t>(ld16(from));
    const std::uint32_t word4 = ld32(from + 4u);
    const std::uint16_t half2 = static_cast<std::uint16_t>(ld16(from + 2u));
    c.f[0] = ld32(from + 8u);
    const std::uint16_t half12 = static_cast<std::uint16_t>(ld16(from + 12u));
    const std::uint8_t byte14 = static_cast<std::uint8_t>(ld8(from + 14u));
    const std::uint8_t byte15 = static_cast<std::uint8_t>(ld8(from + 15u));
    const std::uint8_t byte16 = static_cast<std::uint8_t>(ld8(from + 16u));
    st16(to, id);
    st16(to + 2u, half2);
    st32(to + 4u, word4);
    const std::uint8_t byte17 = static_cast<std::uint8_t>(ld8(from + 17u));
    st32(to + 8u, c.f[0]);
    const std::uint8_t byte18 = static_cast<std::uint8_t>(ld8(from + 18u));
    st16(to + 12u, half12);
    st8(to + 14u, byte14);
    st8(to + 15u, byte15);
    st8(to + 16u, byte16);
    st8(to + 17u, byte17);
    st8(to + 18u, byte18);
    c.r[v1].d[0] = ld8(from + 19u);
    cost(c, 24);
    st8(to + 19u, static_cast<std::uint8_t>(c.r[v1].w[0]));
    return return_self(c);
}

// FUN_0038FDD0: con la tabla de mitades t = palabra a0+68, guarda en la entrada (a1 & 0xFFFF) de la tabla de palabras a0+80 la
// direccion t + 2 * (mitad t + 2*(a2 & 0xFFFF) + 2). v1 queda con la direccion de la entrada. Confianza: alta en lo que hace.
bool set_pointer_from_half_table_0038FDD0(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    const std::uint32_t halves = ld32(object + 68u);
    const std::uint32_t slot = (argument(c, 1) & 0xFFFFu) << 2;
    const std::uint32_t entry = (argument(c, 2) & 0xFFFFu) << 1;
    set32(c.r[v1], ld32(object + 80u) + slot);
    const std::uint32_t value = halves + (static_cast<std::uint32_t>(ld16(halves + entry + 2u)) << 1);
    cost(c, 13);
    st32(c.r[v1].w[0], value);
    return return_nothing(c);
}

// Tabla de 50 umbrales en 0x47A760 (palabras): 00379920 devuelve el umbral n y 003798D0 el primer n con valor < umbral n+1.
constexpr std::uint32_t kThresholds47a760 = 0x00480000u - 22688u;

// FUN_00379920: devuelve la palabra n = (a0 & 0xFFFF) de la tabla 0x47A760, o 99999 si n es 50 (v1 queda en n, o en 4*n).
// Confianza: alta en lo que hace.
bool threshold_47a760(Cpu &c) {
    const std::uint32_t index = argument(c, 0) & 0xFFFFu;
    c.r[v1].d[0] = index;
    cost(c, 4);
    if (index == 50u) {
        cost(c, 5);
        return return_unsigned(c, 99999u);
    }
    li(c, v1, index << 2);
    cost(c, 7);
    return return_word(c, ld32(kThresholds47a760 + c.r[v1].w[0]));
}

// FUN_003798D0: recorre los umbrales 1..50 de la tabla 0x47A760 y devuelve el primer n+1 (de 16 bits) con a0 < umbral n+1, o
// 50 si no hay (comparacion sin signo de 64 bits). a1 queda en el umbral donde paro, a2 en n, at y v1 como en el original.
// Confianza: alta en lo que hace.
bool rank_in_thresholds_47a760(Cpu &c) {
    li(c, a1, kThresholds47a760);
    c.r[v0].d[0] = 50u;
    c.r[a2].d[0] = 0u;
    cost(c, 4);
    for (;;) {
        lw(c, v1, a1, 4u);
        const bool below = c.r[a0].d[0] < c.r[v1].d[0];
        c.r[at].d[0] = below ? 1u : 0u;
        cost(c, 4);
        if (below) {
            li(c, v0, c.r[a2].w[0] + 1u);
            cost(c, 3);
            c.r[v0].d[0] &= 0xFFFFu;
            break;
        }
        li(c, a2, c.r[a2].w[0] + 1u);
        const bool more = c.r[a2].sd[0] < 50;
        c.r[v1].d[0] = more ? 1u : 0u;
        cost(c, 4);
        li(c, a1, c.r[a1].w[0] + 4u);
        if (!more) {
            cost(c, 1);
            break;
        }
        if (cut_point(c, 0x003798E0u)) return true;
    }
    cost(c, 2);
    return return_nothing(c);
}

// FUN_00379210: prende el bit (a1 & 0xFFFF) del mapa de bits que empieza en a0 (byte n/8, bit n%8). v1 queda con el byte
// nuevo. Confianza: alta.
bool set_bitmap_bit_u16_00379210(Cpu &c) {
    const std::uint32_t bit = argument(c, 1) & 0xFFFFu;
    const std::uint32_t at = argument(c, 0) + (bit >> 3);
    c.r[v1].d[0] = ld8(at) | ((1u << (bit & 7u)) & 0xFFu);
    cost(c, 13);
    st8(at, static_cast<std::uint8_t>(c.r[v1].w[0]));
    return return_nothing(c);
}

// FUN_003797C0: pone en 0 los bytes +14 a +16 del registro de 20 bytes, la palabra +8 en 100.0 y baja la +4 a 100.0 si era
// mayor (con un punto de corte). v1 y f1 quedan en 100.0, f0 en la +4 vieja. Confianza: alta en lo que hace.
bool cap_record_float_at_100_003797C0(Cpu &c) {
    constexpr std::uint32_t kHundred = 0x42C80000u;  // 100.0
    const std::uint32_t record = argument(c, 0);
    st8(record + 14u, 0u);
    li(c, v1, kHundred);
    st8(record + 15u, 0u);
    st8(record + 16u, 0u);
    st32(record + 8u, kHundred);
    c.f[1] = ld32(record + 8u);
    c.f[0] = ld32(record + 4u);
    fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[1]));
    cost(c, 10);
    if ((c.fcr31 & kFpuCondition) == 0) {
        cost(c, 2);
        st32(record + 4u, c.f[1]);
        if (cut_point(c, 0x003797E8u)) return true;
    }
    cost(c, 4);
    return return_nothing(c);
}

// FUN_0039C490: guarda a1 en la mitad a0+256 y en a0+64 la palabra global gp-28600 + 120 (si es 0) o + 140; despues pone en 0
// las palabras +144 +152 +100 +104 y las mitades +258 +96, y +108 = 1.0 (v1 queda en 1.0). Confianza: alta en lo que hace.
bool screen_reset_256_0039C490(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    st16(object + 256u, static_cast<std::uint16_t>(argument(c, 1)));
    const bool zero = ld16(object + 256u) == 0u;
    cost(c, zero ? 8 : 7);
    st32(object + 64u, ld32(reg(c, gp) - 28600u) + (zero ? 120u : 140u));
    st32(object + 144u, 0u);
    li(c, v1, 0x3F800000u);
    st32(object + 152u, 0u);
    st16(object + 258u, 0u);
    st16(object + 96u, 0u);
    st32(object + 100u, 0u);
    st32(object + 104u, 0u);
    cost(c, 9);
    st32(object + 108u, 0x3F800000u);
    return return_nothing(c);
}

// FUN_0049B360, 004A2730, 004A2840: guardan dos cuartetos de decimales (x, y, z, 1.0) y (w, y, z, 1.0) seguidos en una
// direccion fija (v1 queda en 0x480000). Confianza: alta en lo que hace.
bool set_two_float_quads(Cpu &c, std::uint32_t at, std::uint32_t x, std::uint32_t y, std::uint32_t z, std::uint32_t w) {
    constexpr std::uint32_t kOne = 0x3F800000u;
    st32(at, x);
    st32(at + 4u, y);
    st32(at + 8u, z);
    st32(at + 12u, kOne);
    st32(at + 16u, w);
    st32(at + 20u, y);
    st32(at + 24u, z);
    st32(at + 28u, kOne);
    li(c, v1, 0x00480000u);
    cost(c, 22);
    return return_nothing(c);
}


// ---- lote pc2-l11 ----

// FUN_003AACE0: mira dos bits de la palabra a0 (la guarda en la pila, sp-4, y lee sus bytes): con el bit 15 devuelve 1.5, si
// no con el bit 19 devuelve 2.0 y si no 1.0 (v0 queda con el mismo decimal y v1 con el byte 2 de a0). Confianza: alta en lo
// que hace; media en el sentido (escala por banderas).
bool scale_from_flag_bits_003AACE0(Cpu &c) {
    const std::uint32_t word = argument(c, 0);
    st32(c.r[sp].w[0] - 4u, word);
    const std::uint32_t byte1 = (word >> 8) & 0xFFu;
    const std::uint32_t byte2 = (word >> 16) & 0xFFu;
    c.r[v1].d[0] = byte2;
    cost(c, 7);
    std::uint32_t scale;
    if ((byte1 & 0x80u) != 0u) {
        scale = 0x3FC00000u;  // 1.5
        cost(c, 2 + 1);
    } else if ((byte2 & 8u) != 0u) {
        scale = 0x40000000u;  // 2.0
        cost(c, 5 + 4);
    } else {
        scale = 0x3F800000u;  // 1.0
        cost(c, 5 + 4 + 1);
    }
    li(c, v0, scale);
    c.f[0] = scale;
    cost(c, 2);
    return return_nothing(c);
}

// Guarda una tabla de decimales seguida en una direccion fija y deja v1 con la parte alta de esa direccion (como el
// original, que la recalcula antes de cada guardado).
template <std::size_t N>
bool store_float_table(Cpu &c, std::uint32_t at, const std::uint32_t (&values)[N], std::uint32_t high, int total) {
    for (std::size_t i = 0; i < N; ++i) st32(at + static_cast<std::uint32_t>(4u * i), values[i]);
    li(c, v1, high);
    cost(c, total);
    return return_nothing(c);
}

// FUN_0049B3C0: como 0049B360, dos cuartetos de decimales (x, y, z, 1.0) en 0x47A9F0 pero con y y z distintos en cada uno
// (-285.4, -161.6, 745.96) y (-283.4, -161.02, 736.18). Confianza: alta en lo que hace.
bool set_two_float_quads_47a9f0(Cpu &c) {
    static constexpr std::uint32_t kValues[] = {0xC38EB437u, 0xC3219E99u, 0x443A7DBAu, 0x3F800000u,
                                                0xC38DB6B8u, 0xC3210517u, 0x44380B94u, 0x3F800000u};
    return store_float_table(c, 0x00480000u - 22032u, kValues, 0x00480000u, 29);
}

// ---- lote 14 (2026-12-14) ----

// FUN_00334380: arma el objeto a0 desde el descriptor a1: copia los u16 +0 a +6 a +88 a +94 y la palabra +8 a +96; pone en
// 0 los bytes +124, +125 y +164 a +166, los u16 +0, +60, +120 y +128 a +142, las palabras +148 a +160, y +144 en 0xFFFF.
// v1 queda en -1. Confianza: alta en lo que hace.
bool init_from_descriptor_88(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    const std::uint32_t source = argument(c, 1);
    std::uint32_t halves[4];
    for (std::uint32_t i = 0; i < 4u; ++i) halves[i] = ld16(source + 2u * i);
    for (std::uint32_t i = 0; i < 4u; ++i) st16(object + 88u + 2u * i, halves[i]);
    st32(object + 96u, ld32(source + 8u));
    st8(object + 124u, 0u);
    st8(object + 125u, 0u);
    for (std::uint32_t at = 148u; at <= 160u; at += 4u) st32(object + at, 0u);
    for (std::uint32_t at = 128u; at <= 142u; at += 2u) st16(object + at, 0u);
    st16(object + 144u, 0xFFFFu);
    for (std::uint32_t at = 164u; at <= 166u; ++at) st8(object + at, 0u);
    st16(object + 120u, 0u);
    st16(object, 0u);
    st16(object + 60u, 0u);
    li(c, v1, 0xFFFFFFFFu);
    cost(c, 33);
    return return_nothing(c);
}

// FUN_0039CE10: copia el registro de 39 bytes a1 en a0 campo por campo (u16 +0 a +16, palabras +20 a +32, bytes +36 a +38;
// no toca +18). Devuelve a0; v1 queda con el byte +38 y f0 con la palabra +32. Confianza: alta en lo que hace.
bool copy_record_39(Cpu &c) {
    const std::uint32_t target = argument(c, 0);
    const std::uint32_t source = argument(c, 1);
    for (std::uint32_t at = 0u; at <= 16u; at += 2u) st16(target + at, ld16(source + at));
    for (std::uint32_t at = 20u; at <= 32u; at += 4u) st32(target + at, ld32(source + at));
    for (std::uint32_t at = 36u; at <= 38u; ++at) st8(target + at, ld8(source + at));
    c.f[0] = ld32(source + 32u);
    c.r[v1].d[0] = ld8(source + 38u);
    cost(c, 34);
    return return_self(c);
}

// FUN_0039D7A0: limpia el registro a0: bytes +0 a +2 y +44 a +46, palabras +4, +28 a +40, +48 y +56, u16 +8 a +22, +52 y
// +60 en 0 y u16 +24 en 0xFFFF. Devuelve a0; v1 queda en -1. Confianza: alta en lo que hace.
bool clear_record_mark_24(Cpu &c) {
    const std::uint32_t record = argument(c, 0);
    for (std::uint32_t at : {0u, 1u, 2u, 44u, 45u, 46u}) st8(record + at, 0u);
    for (std::uint32_t at : {4u, 28u, 32u, 36u, 40u, 48u, 56u}) st32(record + at, 0u);
    for (std::uint32_t at = 8u; at <= 22u; at += 2u) st16(record + at, 0u);
    st16(record + 52u, 0u);
    st16(record + 60u, 0u);
    st16(record + 24u, 0xFFFFu);
    li(c, v1, 0xFFFFFFFFu);
    cost(c, 30);
    return return_self(c);
}

// Escala por banderas como scale_from_flag_bits_003AACE0: guarda la palabra a0 en la pila (sp-4), deja v1 con su byte 0 y devuelve en
// f0 y v0 el decimal elegido, sumando los ciclos del camino.
static bool return_flag_scale(Cpu &c, std::uint32_t scale, int cycles) {
    const std::uint32_t word = argument(c, 0);
    st32(c.r[sp].w[0] - 4u, word);
    c.r[v1].d[0] = word & 0xFFu;
    li(c, v0, scale);
    c.f[0] = scale;
    cost(c, cycles);
    return return_nothing(c);
}

// FUN_003B3C70: con el bit 6 de a0 devuelve 0.75; si no, con el bit 7 0.5; si no, con el bit 8 0.25; si no 1.0.
// Confianza: alta en lo que hace; media en el sentido (escala por banderas).
bool slow_scale_from_flags_003B3C70(Cpu &c) {
    const std::uint32_t word = argument(c, 0);
    if ((word & 0x40u) != 0u) return return_flag_scale(c, 0x3F400000u, 14);
    if ((word & 0x80u) != 0u) return return_flag_scale(c, 0x3F000000u, 16);
    if ((word & 0x100u) != 0u) return return_flag_scale(c, 0x3E800000u, 22);
    return return_flag_scale(c, 0x3F800000u, 23);
}

// FUN_003B3D00: con el bit 3 de a0 devuelve 1.5; si no, con el bit 4 2.0; si no, con el bit 5 3.0; si no 1.0.
// Confianza: alta en lo que hace; media en el sentido (escala por banderas).
bool fast_scale_from_flags_003B3D00(Cpu &c) {
    const std::uint32_t word = argument(c, 0);
    if ((word & 0x08u) != 0u) return return_flag_scale(c, 0x3FC00000u, 14);
    if ((word & 0x10u) != 0u) return return_flag_scale(c, 0x40000000u, 16);
    if ((word & 0x20u) != 0u) return return_flag_scale(c, 0x40400000u, 21);
    return return_flag_scale(c, 0x3F800000u, 22);
}

// FUN_003AAC50: escala segun los bits de a0 (guardado en la pila en sp - 4): bit 11 o bit 15 dan 2/3 (0x3F2AAAAB), bit 19
// da 0.5 y si no 1.0. Devuelve el valor en v0 y f0; v1 queda en el byte 2 de a0. Confianza: alta en lo que hace; el
// significado de los bits no se conoce.
bool flag_scale_byte_1_2(Cpu &c) {
    const std::uint32_t flags = argument(c, 0);
    st32(c.r[sp].w[0] - 4u, flags);
    const std::uint32_t byte_1 = (flags >> 8) & 0xFFu;
    const std::uint32_t byte_2 = (flags >> 16) & 0xFFu;
    c.r[v1].d[0] = byte_2;
    std::uint32_t scale = 0x3F800000u;
    std::int32_t cycles = 23;
    if (byte_1 & 8u) {
        scale = 0x3F2AAAABu;
        cycles = 15;
    } else if (byte_1 & 0x80u) {
        scale = 0x3F2AAAABu;
        cycles = 17;
    } else if (byte_2 & 8u) {
        scale = 0x3F000000u;
        cycles = 22;
    }
    li(c, v0, scale);
    c.f[0] = scale;
    cost(c, cycles);
    return return_nothing(c);
}

// FUN_0038FF30: guarda a1 en el u16 +76 y a2 en el u16 +86, y pone en 0 las 17 palabras del bufer [a0 + 80] (relee el
// puntero antes de cada escritura, como el original). Quedan a1 = 64, a2 = 64, a3 = 16 y v1 = bufer + 64. Confianza: alta
// en lo que hace.
bool clear_buffer_80_17_words_0038FF30(Cpu &c) {
    const std::uint32_t self = argument(c, 0);
    st16(self + 76u, static_cast<std::uint16_t>(c.r[a1].w[0]));
    c.r[a3].d[0] = 0u;
    st16(self + 86u, static_cast<std::uint16_t>(c.r[a2].w[0]));
    c.r[a2].d[0] = 0u;
    cost(c, 4);
    for (;;) {
        li(c, a3, c.r[a3].w[0] + 8u);
        c.r[v1].d[0] = c.r[a3].sd[0] < 9 ? 1u : 0u;
        for (std::uint32_t word = 0; word < 8u; ++word) {
            li(c, a1, ld32(self + 80u) + c.r[a2].w[0]);
            st32(c.r[a1].w[0] + word * 4u, 0u);
        }
        cost(c, 28);
        li(c, a2, c.r[a2].w[0] + 32u);
        if (c.r[v1].d[0] == 0u) break;
        if (cut_point(c, 0x0038FF40u)) return true;
    }
    li(c, a1, c.r[a3].w[0] << 2);
    li(c, v1, ld32(self + 80u) + c.r[a1].w[0]);
    cost(c, 5);
    st32(c.r[v1].w[0], 0u);
    return return_nothing(c);
}

// FUN_004A2680: inicializa en 0x47F340 cuatro rectangulos {x, 256, ancho, 1.0}: (-112, 60), (16, 60), (80, 50) y (208, 50).
// v1 queda en 0x480000. Confianza: alta en lo que hace; el uso de los rectangulos no se conoce.
bool init_rects_47f340(Cpu &c) {
    constexpr std::uint32_t kBase = 0x00480000u - 3264u;
    constexpr std::uint32_t kTop = 0x43800000u;
    constexpr std::uint32_t kOne = 0x3F800000u;
    constexpr std::uint32_t kRects[4][2] = {
        {0xC2E00000u, 0x42700000u}, {0x41800000u, 0x42700000u}, {0x42A00000u, 0x42480000u}, {0x43500000u, 0x42480000u}};
    for (std::uint32_t i = 0; i < 4u; ++i) {
        const std::uint32_t rect = kBase + i * 16u;
        st32(rect + 0u, kRects[i][0]);
        st32(rect + 4u, kTop);
        st32(rect + 8u, kRects[i][1]);
        st32(rect + 12u, kOne);
    }
    li(c, v1, 0x00480000u);
    cost(c, 41);
    return return_nothing(c);
}

// FUN_004A2790: copia dos puntos de 0x47A970 y 0x47A980 a 0x480160 y 0x480170 como vec4 con w = 1.0, corriendo x en +128 y
// -128 (y y z se suman con 0.0, como el original). Quedan f0 = z del segundo y v1 = 0x480000. Confianza: alta en lo que hace.
bool copy_points_480160(Cpu &c) {
    constexpr std::uint32_t kFrom = 0x00480000u - 22160u;
    constexpr std::uint32_t kTo = 0x00480000u + 352u;
    constexpr std::uint32_t kZero = 0u;
    constexpr std::uint32_t kOne = 0x3F800000u;
    constexpr std::uint32_t kShift[2] = {0x43000000u, 0xC3000000u};
    for (std::uint32_t i = 0; i < 2u; ++i) {
        const std::uint32_t from = kFrom + i * 16u;
        const std::uint32_t to = kTo + i * 16u;
        const std::uint32_t x = fp::ee::add(c.fcr31, ld32(from + 0u), kShift[i]);
        const std::uint32_t y = fp::ee::add(c.fcr31, ld32(from + 4u), kZero);
        c.f[0] = fp::ee::add(c.fcr31, ld32(from + 8u), kZero);
        st32(to + 0u, x);
        st32(to + 4u, y);
        st32(to + 8u, c.f[0]);
        st32(to + 12u, kOne);
    }
    li(c, v1, 0x00480000u);
    cost(c, 41);
    return return_nothing(c);
}

// FUN_00379960: recorre la lista de bytes de 0x47A748 (termina en -1) y cuenta los ids que tienen su bit prendido en el
// mapa de bits de 0x527B90 + 813 (el id 24 cuenta siempre); devuelve 1 si la cuenta (byte con signo) llega a 12.
// Registros de trabajo como el original. Confianza: alta en lo que hace; que sean personajes desbloqueados es una suposicion.
bool twelve_marked_ids_47a748(Cpu &c) {
    constexpr std::uint32_t kList = 0x00480000u - 22712u;
    constexpr std::uint32_t kAlwaysCounted = 24u;
    const auto next_id = [&c]() { c.r[v0].sd[0] = static_cast<std::int8_t>(ld8(c.r[t1].w[0])); };
    li(c, t0, 0xFFFFFFFFu);
    c.r[v0].sd[0] = static_cast<std::int8_t>(ld8(kList));
    c.r[t2].d[0] = 0u;
    cost(c, 5);
    if (c.r[v0].sd[0] != -1) {
        li(c, a3, 0x00520000u + 31632u);
        li(c, t1, kList);
        li(c, a0, 1);
        li(c, a1, kAlwaysCounted);
        cost(c, 3 + 4);
        for (;;) {
            next_id();
            c.r[a2].d[0] = c.r[v0].d[0] & 0xFFFFu;
            cost(c, 4);
            if (c.r[a2].d[0] == kAlwaysCounted) {
                cost(c, 2);
                move(c, v0, a0);
            } else {
                li(c, v1, c.r[a3].w[0] + (c.r[a2].w[0] >> 3));
                c.r[v1].d[0] = ld8(c.r[v1].w[0] + 813u);
                const std::uint32_t bit = c.r[a2].w[0] & 7u;
                c.r[v0].d[0] = (c.r[v1].d[0] & (1u << bit)) != 0u ? 1u : 0u;
                cost(c, 5 + 3);
            }
            cost(c, 2);
            if (c.r[v0].d[0] != 0u) {
                li(c, v0, c.r[t2].w[0] + 1u);
                c.r[t2].sd[0] = static_cast<std::int8_t>(c.r[v0].w[0]);
                cost(c, 3);
            }
            li(c, t1, c.r[t1].w[0] + 1u);
            next_id();
            cost(c, 4);
            if (c.r[v0].sd[0] == -1) break;
            if (cut_point(c, 0x00379990u)) return true;
        }
    }
    c.r[v0].d[0] = static_cast<std::int8_t>(c.r[t2].w[0]) < 12 ? 0u : 1u;
    cost(c, 5);
    return return_nothing(c);
}

// FUN_00379800: copia los bytes 0 a 2 de a1 (guardado en un marco de pila de 16 bytes) a +14, +15 y +16 y escala los floats +8 y +4
// por 1.0, o 1.25 / 1.5 / 2.0 segun los bits 0, 1 y 2 del byte 0 (gana el ultimo prendido); despues limita +4 a lo sumo
// +8. Registros de trabajo como el original. Confianza: alta en lo que hace.
bool scale_pair_by_flags_00379800(Cpu &c) {
    const std::uint32_t self = argument(c, 0);
    const std::uint32_t flags = c.r[a1].w[0];
    li(c, sp, c.r[sp].w[0] - 16u);
    st32(c.r[sp].w[0] + 12u, flags);
    c.r[a1].d[0] = flags & 0xFFu;
    c.r[a3].d[0] = (flags >> 8) & 0xFFu;
    c.r[a2].d[0] = (flags >> 16) & 0xFFu;
    st8(self + 14u, static_cast<std::uint8_t>(c.r[a1].w[0]));
    st8(self + 15u, static_cast<std::uint8_t>(c.r[a3].w[0]));
    st8(self + 16u, static_cast<std::uint8_t>(c.r[a2].w[0]));
    c.f[1] = 0x3F800000u;
    constexpr std::uint32_t kScales[3][2] = {{1u, 0x3FA00000u}, {2u, 0x3FC00000u}, {4u, 0x40000000u}};
    std::int32_t test_cost = 13;
    for (const auto &scale : kScales) {
        c.r[v1].d[0] = (c.r[a1].w[0] & scale[0]) != 0u ? 1u : 0u;
        cost(c, test_cost);
        test_cost = 4;
        if (c.r[v1].d[0] != 0u) {
            li(c, v1, scale[1]);
            c.f[1] = scale[1];
            cost(c, 2);
        }
    }
    st32(self + 8u, fp::ee::mul(c.fcr31, ld32(self + 8u), c.f[1]));
    st32(self + 4u, fp::ee::mul(c.fcr31, ld32(self + 4u), c.f[1]));
    c.f[1] = ld32(self + 8u);
    c.f[0] = ld32(self + 4u);
    fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[1]));
    cost(c, 11);
    if (!(c.fcr31 & kFpuCondition)) {
        cost(c, 2);
        st32(self + 4u, c.f[1]);
        if (cut_point(c, 0x00379898u)) return true;
    }
    cost(c, 2);
    li(c, sp, c.r[sp].w[0] + 16u);
    cost(c, 2);
    return return_nothing(c);
}

// FUN_003780D0: 1 si la entrada a0 es valida: id s16 en +0 entre -1 y 23, tipo u16 en +2 igual a 0, 1 o 2, float +4 en
// [0, 200], float +8 no negativo y u16 +12 menor que 5; si no, 0. Confianza: alta en lo que hace.
bool entry_in_range_3780d0(Cpu &c) {
    constexpr std::uint32_t k200 = 0x43480000u;
    constexpr std::uint32_t kZero = 0u;
    const std::uint32_t entry = argument(c, 0);
    const auto reject = [&c](std::int32_t cycles) {
        c.r[v0].d[0] = 0u;
        cost(c, cycles);
        return return_nothing(c);
    };
    c.r[v1].sd[0] = static_cast<std::int16_t>(ld16(entry));
    c.r[v0].d[0] = c.r[v1].sd[0] < -1 ? 1u : 0u;
    cost(c, 4);
    if (c.r[v1].sd[0] < -1) return reject(4);
    cost(c, 3);
    if (c.r[v1].sd[0] >= 24) return reject(4);
    c.r[v1].d[0] = ld16(entry + 2u);
    li(c, v0, 1);
    cost(c, 4);
    if (c.r[v1].d[0] != 1u) {
        li(c, v0, 2);
        cost(c, 3);
        if (c.r[v1].d[0] != 2u) {
            cost(c, 2);
            if (c.r[v1].d[0] != 0u) return reject(4);
        }
    }
    const std::uint32_t first = ld32(entry + 4u);
    fpu_compare(c, fp::key(first) < fp::key(kZero));
    cost(c, 6);
    if (c.fcr31 & kFpuCondition) return reject(4);
    fpu_compare(c, fp::key(first) <= fp::key(k200));
    cost(c, 6);
    if (!(c.fcr31 & kFpuCondition)) return reject(4);
    c.f[0] = ld32(entry + 8u);
    fpu_compare(c, fp::key(c.f[0]) < fp::key(kZero));
    cost(c, 4);
    if (c.fcr31 & kFpuCondition) return reject(3);
    fpu_compare(c, fp::key(first) <= fp::key(k200));
    cost(c, 3);
    if (!(c.fcr31 & kFpuCondition)) return reject(3);
    c.r[v0].d[0] = ld16(entry + 12u) < 5u ? 1u : 0u;
    cost(c, 5);
    return return_nothing(c);
}

// FUN_00379130: reinicia un registro: tabla de 29 u16 en +76 a 0xFFFF (bucle de 3 filas de 8 y 5 sueltos), dos bloques
// en +32 y +52 (u16 0xFFFF en +36/+56, el resto en cero), algunos u16/bytes sueltos en cero, +28 = 0xFFFF y
// +12 = [+16]. Registros de trabajo como el original. Confianza: alta en lo que hace.
bool reset_record_00379130(Cpu &c) {
    const std::uint32_t base = c.r[a0].w[0];
    st16(base + 22u, 0u);
    li(c, v1, 0xFFFFFFFFu);
    st16(base + 2u, 0u);
    c.r[a3].d[0] = 0u;
    st16(base + 6u, 0u);
    move(c, a2, a0);
    st16(base + 28u, 0xFFFFu);
    st16(base + 4u, 0u);
    c.r[a1].d[0] = 0xFFFFu;
    cost(c, 9);
    for (;;) {
        for (std::uint32_t offset = 76u; offset <= 90u; offset += 2u) st16(c.r[a2].w[0] + offset, 0xFFFFu);
        li(c, a3, c.r[a3].w[0] + 8u);
        c.r[v1].d[0] = c.r[a3].sd[0] < 24 ? 1u : 0u;
        cost(c, 12);
        const bool more_rows = c.r[v1].d[0] != 0u;
        li(c, a2, c.r[a2].w[0] + 16u);
        if (!more_rows) break;
        if (cut_point(c, 0x00379154u)) return true;
    }
    for (std::uint32_t offset = 124u; offset <= 132u; offset += 2u) st16(base + offset, 0xFFFFu);
    li(c, v1, 0xFFFFFFFFu);
    for (std::uint32_t block = 32u; block <= 52u; block += 20u) {
        st8(block + base + 0u, 0u);
        st8(block + base + 1u, 0u);
        st8(block + base + 2u, 0u);
        st16(block + base + 4u, 0xFFFFu);
        st16(block + base + 6u, 0u);
        st32(block + base + 8u, 0u);
        st32(block + base + 12u, 0u);
        st16(block + base + 16u, 0u);
        for (std::uint32_t pad = 18u; pad < 24u; ++pad) st8(block + base + pad, 0u);
    }
    lw(c, v1, a0, 16);
    st32(base + 12u, c.r[v1].w[0]);
    cost(c, 35);
    st8(base + 30u, 0u);
    return return_nothing(c);
}

// Marca n (0..4) de 003783D0: si el bit (8 << n) del byte de banderas esta puesto, la variante pasa a 24 + n.
static void apply_variant_flag_3783d0(Cpu &c, std::uint32_t n) {
    constexpr std::uint32_t kFlagByte = 0x00520000u + 32444u + 3u;
    c.r[v1].d[0] = (ld8(kFlagByte) & (8u << n)) != 0u ? 1u : 0u;
    cost(c, 5);
    if (c.r[v1].d[0] != 0u) {
        c.r[v0].d[0] = 24u + n;
        cost(c, 1);
    }
}

// FUN_003783D0: lee el u16 de la tabla 0x47A910 en el indice (s16) [a0]. Con a1 distinto de cero, un valor n de 0 a 4
// se cambia por 24 + n si el bit (8 << n) del byte 0x527EBF esta puesto. Devuelve el valor en v0.
// Confianza: alta en lo que hace.
bool table_value_003783D0(Cpu &c) {
    constexpr std::uint32_t kTable = 0x00480000u - 22256u;
    const std::int16_t index = static_cast<std::int16_t>(ld16(c.r[a0].w[0]));
    li(c, v1, static_cast<std::uint32_t>(static_cast<std::int32_t>(index)) << 1);
    c.r[v0].d[0] = ld16(kTable + c.r[v1].w[0]);
    cost(c, 7);
    if (c.r[a1].d[0] != 0u) {
        c.r[v1].d[0] = c.r[v0].d[0];
        cost(c, 4);
        if (c.r[v0].d[0] == 0u) apply_variant_flag_3783d0(c, 0u);
        for (std::uint32_t n = 1u; n <= 4u; ++n) {
            li(c, v1, n);
            cost(c, 4);
            if (c.r[v0].d[0] == n) apply_variant_flag_3783d0(c, n);
        }
    }
    cost(c, 2);
    return return_nothing(c);
}

// Puntero a la entrada actual de la secuencia de 003C28F0: [a0 + 4] + 4 * u16 [a0], en v1 (a1 queda con 4 * indice).
static void sequence_entry_3c28f0(Cpu &c) {
    c.r[a1].d[0] = ld16(c.r[a0].w[0]);
    lw(c, v1, a0, 4);
    li(c, a1, c.r[a1].w[0] << 2);
    li(c, v1, c.r[v1].w[0] + c.r[a1].w[0]);
}

// Avance de 003C28F0: suma uno al indice u16 [a0].
static void advance_sequence_index_3c28f0(Cpu &c) {
    li(c, v1, ld16(c.r[a0].w[0]) + 1u);
    cost(c, 4);
    st16(c.r[a0].w[0], static_cast<std::uint16_t>(c.r[v1].w[0]));
}

// FUN_003C28F0: compara a1 y a2 (u16) con la secuencia de pares u16 en [a0 + 4]
// (indice u16 en +0). Si coincide avanza el indice; si no, lo vuelve a cero. Al llegar a una entrada cero marca el
// byte +8 con 1. Confianza: alta en lo que hace.
bool match_sequence_003C28F0(Cpu &c) {
    c.r[v1].d[0] = ld8(c.r[a0].w[0] + 8u);
    cost(c, 3);
    if (c.r[v1].d[0] == 0u) {
        c.r[a3].d[0] = c.r[a1].d[0] & 0xFFFFu;
        cost(c, 3);
        if (c.r[a3].d[0] == 0u) {
            c.r[v1].d[0] = c.r[a2].d[0] & 0xFFFFu;
            cost(c, 3);
            if (c.r[v1].d[0] == 0u) {
                cost(c, 2 + 2);
                return return_nothing(c);
            }
            if (cut_point(c, 0x003C2908u)) return true;
        }
        sequence_entry_3c28f0(c);
        cost(c, 5);
        if (c.r[a3].d[0] != 0u) {
            c.r[a1].d[0] = ld16(c.r[v1].w[0]);
            cost(c, 3);
            if (c.r[a1].d[0] != c.r[a3].d[0]) {
                c.r[v1].d[0] = ld16(c.r[v1].w[0] + 2u) & c.r[a3].d[0];
                cost(c, 4);
                if (c.r[v1].d[0] == 0u) {
                    cost(c, 2);
                    st16(c.r[a0].w[0], 0u);
                }
            } else {
                c.r[v1].d[0] = ld16(c.r[v1].w[0] + 2u);
                cost(c, 3);
                if (c.r[v1].d[0] != 0u) {
                    c.r[v1].d[0] |= c.r[a1].d[0];
                    c.r[a1].d[0] = c.r[a2].d[0] & 0xFFFFu;
                    cost(c, 4);
                    if (c.r[a1].d[0] == c.r[v1].d[0]) {
                        advance_sequence_index_3c28f0(c);
                    } else {
                        cost(c, 2);
                        st16(c.r[a0].w[0], 0u);
                    }
                } else {
                    c.r[v1].d[0] = c.r[a2].d[0] & 0xFFFFu;
                    cost(c, 3);
                    if (c.r[v1].d[0] == c.r[a3].d[0]) {
                        advance_sequence_index_3c28f0(c);
                    } else {
                        st16(c.r[a0].w[0], 0u);
                        cost(c, 1);
                    }
                }
            }
        }
        sequence_entry_3c28f0(c);
        c.r[v1].d[0] = ld16(c.r[v1].w[0]);
        cost(c, 7);
        if (c.r[v1].d[0] == 0u) {
            li(c, v1, 1u);
            cost(c, 3);
            st8(c.r[a0].w[0] + 8u, 1u);
            if (cut_point(c, 0x003C29C4u)) return true;
        }
        cost(c, 2);
    }
    cost(c, 2);
    return return_nothing(c);
}
}  // namespace clean
