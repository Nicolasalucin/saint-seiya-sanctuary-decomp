// Version limpia de funciones del modulo mode_select (ver la explicacion en overrides_clean.cpp). Se incluye desde
// overrides_clean.cpp dentro de su espacio de nombres; usa sus ayudantes y los de los modulos incluidos antes.
// Sin evidencia de que es cada objeto, los nombres dicen lo que hace la funcion y la direccion queda como FUN_xxxxxxxx.

namespace clean {

// FUN_002741E0: devuelve 0.0 en f0 (mtc1 zero, sin tocar v0). Confianza: alta.
bool return_float_zero_002741E0(Cpu &c) {
    cost(c, 3);
    return return_float(c, Float{0u});
}

// FUN_002685E0: pone en 0 el u16 a0+32 y guarda a1 en el byte a0+34. Confianza: alta.
bool clear_32_set_byte_34(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    st16(object + 32u, 0u);
    cost(c, 3);
    st8(object + 34u, u8(argument(c, 1)));
    return return_nothing(c);
}

// FUN_001946A0: byte a0+1396+(a1 & 0xFFFF), una tabla de bytes indexada por un u16. Confianza: alta.
bool table_1396_byte_001946A0(Cpu &c) {
    set32(c.r[v0], (argument(c, 1) & 0xFFFFu) + argument(c, 0));
    cost(c, 4);
    return return_unsigned(c, ld8(c.r[v0].w[0] + 1396u));
}


// FUN_001946D0: byte a0+1396+(a1 & 0xFFFF) = a2, la escritura de la tabla que lee menu_get_byte_table_1396_entry_001946A0. Confianza: alta.
bool set_table_1396_byte_001946D0(Cpu &c) {
    set32(c.r[v1], (argument(c, 1) & 0xFFFFu) + argument(c, 0));
    cost(c, 4);
    st8(c.r[v1].w[0] + 1396u, u8(argument(c, 2)));
    return return_nothing(c);
}

// Escribe a2 en la tabla de u16 que empieza en a0+base, en el indice (a1 & 0xFFFF) (v1 queda con la direccion menos
// base): set_halfword_array_1388_entry_00194660 (base 1388) y set_short_array_item_at_1392_001946E0 (base 1392). Confianza: alta.
bool set_u16_table_entry(Cpu &c, std::uint32_t base) {
    set32(c.r[v1], ((argument(c, 1) & 0xFFFFu) << 1) + argument(c, 0));
    cost(c, 5);
    st16(c.r[v1].w[0] + base, u16(argument(c, 2)));
    return return_nothing(c);
}

// Lee la entrada (a1 & 0xFFFF) de la tabla de u16 en a0+base: get_short_array_element_at_1388_00194680 (1388, con signo), menu_get_half_at_1392_by_index_001946B0 (1392) y
// get_short_array_item_at_1428_00194700 (1428, con signo). Confianza: alta.
bool u16_table_entry(Cpu &c, std::uint32_t base, bool is_signed) {
    const std::uint32_t at = ((argument(c, 1) & 0xFFFFu) << 1) + argument(c, 0) + base;
    cost(c, 5);
    if (is_signed) {
        c.r[v0].sd[0] = i16(ld16(at));
        return return_nothing(c);
    }
    return return_unsigned(c, ld16(at));
}

// FUN_001968E0: guarda el vector (f12, f13, f14) en a0+16, +20 y +24. Confianza: alta.
bool set_vec3_16(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    st32(object + 16u, c.f[12]);
    st32(object + 20u, c.f[13]);
    cost(c, 4);
    st32(object + 24u, c.f[14]);
    return return_nothing(c);
}

// FUN_0019D5D0: globales gp-29100 = 0 y u16 gp-29104 = 0xFFFF (v1 queda en -1). Confianza: alta.
bool reset_globals_29100(Cpu &c) {
    set32(c.r[v1], 0u - 1u);
    st32(c.r[gp].w[0] - gp_::puntero_arreglo_seleccion_personaje, 0u);
    cost(c, 4);
    st16(c.r[gp].w[0] - gp_::indice_seleccion_compartido, 0xFFFFu);
    return return_nothing(c);
}

// FUN_00194840: float a0+56+4*a1 = f12 (f0 tambien queda con f12, v0 con la direccion menos 56). Confianza: alta.
bool set_float_table_56(Cpu &c) {
    set32(c.r[v0], (argument(c, 1) << 2) + argument(c, 0));
    c.f[0] = c.f[12];
    cost(c, 5);
    st32(c.r[v0].w[0] + 56u, c.f[12]);
    return return_nothing(c);
}

// FUN_0026CA70: mueve un punto a (f12, f13, f14): guarda en +56, +60 y +64 la diferencia con el vector anterior de +16,
// +20 y +24 y en +32, +36 y +40 la posicion nueva (f0 queda con la ultima diferencia). Confianza: alta.
bool move_point_with_delta_0026CA70(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    const std::uint32_t x = c.f[12], y = c.f[13], z = c.f[14];
    c.f[0] = fp::ee::sub(c.fcr31, x, ld32(object + 16u));
    st32(object + 56u, c.f[0]);
    c.f[0] = fp::ee::sub(c.fcr31, y, ld32(object + 20u));
    st32(object + 60u, c.f[0]);
    c.f[0] = fp::ee::sub(c.fcr31, z, ld32(object + 24u));
    st32(object + 64u, c.f[0]);
    st32(object + 32u, x);
    st32(object + 36u, y);
    cost(c, 13);
    st32(object + 40u, z);
    return return_nothing(c);
}

// FUN_001968F0: como menu_point_3d_move_with_delta_0026CA70 pero solo en x e y: diferencias en +56 y +60, posicion en +32 y +36, palabra +48 = 0,
// float +52 = f14 y activa el bit 2 del byte +0 (v1 queda con el byte nuevo). Confianza: alta.
bool move_point_2d_with_delta_001968F0(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    const std::uint32_t x = c.f[12], y = c.f[13];
    c.f[0] = fp::ee::sub(c.fcr31, x, ld32(object + 16u));
    st32(object + 56u, c.f[0]);
    c.f[0] = fp::ee::sub(c.fcr31, y, ld32(object + 20u));
    st32(object + 60u, c.f[0]);
    st32(object + 32u, x);
    st32(object + 36u, y);
    st32(object + 48u, 0u);
    st32(object + 52u, c.f[14]);
    c.r[v1].d[0] = ld8(object) | 2u;
    cost(c, 14);
    st8(object, u8(c.r[v1].w[0]));
    return return_nothing(c);
}

// FUN_0015EC50: color en gris: luminancia 0.299*R + 0.587*G + 0.114*B (pesos de la norma BT.601) del color float de a1,
// escrita en R, G y B de a0; el alfa (+12) se copia (f0 queda con el alfa, v1 con los bits de 0.587, facc con
// 0.587*G + 0.299*R). Confianza: alta.
bool grayscale_color_0015EC50(Cpu &c) {
    constexpr std::uint32_t kRed = 0x3E991687u;    // 0.299
    constexpr std::uint32_t kGreen = 0x3F1645A2u;  // 0.587
    constexpr std::uint32_t kBlue = 0x3DE978D5u;   // 0.114
    const std::uint32_t out = argument(c, 0);
    const std::uint32_t color = argument(c, 1);
    const std::uint32_t green = ld32(color + 4u);
    c.r[v1].sd[0] = i32(kGreen);
    const std::uint32_t red = ld32(color);
    const std::uint32_t blue = ld32(color + 8u);
    c.facc = fp::ee::mul(c.fcr31, kGreen, green);
    c.f[0] = ld32(color + 12u);
    c.facc = fp::ee::madd(c.fcr31, c.facc, kRed, red);
    const std::uint32_t gray = fp::ee::madd(c.fcr31, c.facc, kBlue, blue);
    st32(out, gray);
    st32(out + 4u, gray);
    st32(out + 8u, gray);
    cost(c, 21);
    st32(out + 12u, c.f[0]);
    return return_nothing(c);
}

// FUN_001968C0: pone en 0 las palabras a0+0 a a0+12 y devuelve a0. Confianza: alta.
bool clear_four_words_return_self_001968C0(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    st32(object, 0u);
    st32(object + 4u, 0u);
    st32(object + 8u, 0u);
    cost(c, 6);
    st32(object + 12u, 0u);
    return return_self(c);
}


// ---- lote pc2-l11 ----

// FUN_00492660: tres cuartetos de decimales (x, y, 0, 1.0) en 0x465C80: (0, 0), (50, 40) y (50, 20) (v1 queda en 0x460000).
// Usa store_float_table de story_map. Confianza: alta en lo que hace.
bool set_three_float_quads_465c80(Cpu &c) {
    static constexpr std::uint32_t kValues[] = {0u,          0u,          0u, 0x3F800000u,
                                                0x42480000u, 0x42200000u, 0u, 0x3F800000u,
                                                0x42480000u, 0x41A00000u, 0u, 0x3F800000u};
    return store_float_table(c, 0x00460000u + 23680u, kValues, 0x00460000u, 29);
}

// FUN_00191700: mueve el cursor +64 de un menu una posicion (a1 = 0 atras, si no adelante) dando la vuelta sobre la cantidad
// u16 en (+68)+1424; guarda el cursor anterior en +184, la espera +188 (10 atras, 20 adelante), +316 = 1/60 (a2 = 0) o
// 0.05 y pone en 0 +180 (byte), +84, +176 y +192 (byte). Tiene dos puntos de corte. Confianza: media en el sentido.
bool step_menu_cursor_64(Cpu &c) {
    const std::uint32_t menu = argument(c, 0);
    lw(c, v1, a0, 64);
    cost(c, 3);
    const bool forward = c.r[a1].d[0] != 0u;
    st32(menu + 184u, c.r[v1].w[0]);
    if (!forward) {
        set32(c.r[v1], ld32(menu + 64u) - 1u);
        st32(menu + 64u, c.r[v1].w[0]);
        lw(c, v1, a0, 64);
        cost(c, 6);
        if (c.r[v1].sd[0] < 0) {
            c.r[v1].d[0] = ld16(ld32(menu + 68u) + 1424u);
            set32(c.r[v1], c.r[v1].w[0] - 1u);
            cost(c, 5);
            st32(menu + 64u, c.r[v1].w[0]);
            if (cut_point(c, 0x00191724u)) return true;
        }
        li(c, v1, 10);
        cost(c, 3);
        st32(menu + 188u, c.r[v1].w[0]);
    } else {
        set32(c.r[v1], ld32(menu + 64u) + 1u);
        st32(menu + 64u, c.r[v1].w[0]);
        lw(c, a1, a0, 64);
        c.r[v1].d[0] = ld16(ld32(menu + 68u) + 1424u);
        c.r[at].d[0] = c.r[a1].sd[0] < c.r[v1].sd[0] ? 1u : 0u;
        cost(c, 9);
        if (c.r[at].d[0] == 0u) {
            cost(c, 2);
            st32(menu + 64u, 0u);
            if (cut_point(c, 0x00191754u)) return true;
        }
        li(c, v1, 20);
        st32(menu + 188u, c.r[v1].w[0]);
        cost(c, 2);
    }
    cost(c, 2);
    if (c.r[a2].d[0] == 0u) {
        li(c, v1, 0x3C888889u);  // 1/60
        cost(c, 4);
    } else {
        li(c, v1, f32(0.05f));  // 0.05
        cost(c, 3);
    }
    st32(menu + 316u, c.r[v1].w[0]);
    st8(menu + 180u, 0u);
    st32(menu + 84u, 0u);
    st32(menu + 176u, 0u);
    st8(menu + 192u, 0u);
    cost(c, 7);
    return return_nothing(c);
}

// FUN_0019D120: v0 = 1 si el bit a1 (0 a 4) de la u16 en a0+1386 esta prendido, si no 0. El original compara a1 con 0..4
// en cadena (v0 va tomando esos valores y con a1 = 1 el bit queda en v1); tiene un punto de corte por cada bit apagado.
// Confianza: alta en lo que hace.
bool mode_flag_1386_0019D120(Cpu &c) {
    static constexpr std::uint32_t kResume[] = {0x0019D128u, 0x0019D134u, 0x0019D140u, 0x0019D14Cu};
    const std::uint32_t flags = argument(c, 0) + 1386u;
    const std::uint64_t which = c.r[a1].d[0];
    cost(c, 2);
    for (std::uint32_t bit = 0; bit <= 4u; ++bit) {
        if (bit != 0u) {
            li(c, v0, bit);
            cost(c, 3);
        }
        if (which != bit) continue;
        const std::uint64_t value = ld16(flags) & (1u << bit);
        c.r[bit == 1u ? v1 : v0].d[0] = value;
        cost(c, 4);
        if (value != 0u) {
            li(c, v0, 1);
            cost(c, 4);
            return return_nothing(c);
        }
        if (bit < 4u && cut_point(c, kResume[bit])) return true;
    }
    li(c, v0, 0);
    cost(c, 3);
    return return_nothing(c);
}
}  // namespace clean
