// Version limpia de funciones del modulo dialogue (ver la explicacion en overrides_clean.cpp). Se incluye desde
// overrides_clean.cpp dentro de su espacio de nombres; usa sus ayudantes y los de los modulos incluidos antes.
// Sin evidencia de que es cada objeto, los nombres dicen lo que hace la funcion y la direccion queda como FUN_xxxxxxxx.

namespace clean {

// FUN_0015B7C0: pone en 0 el byte a0+32. Confianza: alta.
bool clear_u8(Cpu &c, std::uint32_t offset) {
    cost(c, 2);
    st8(argument(c, 0) + offset, 0u);
    return return_nothing(c);
}

// Pone en 0 el u16 a0+offset: FUN_00189F10 (+940). Confianza: alta.
bool clear_u16(Cpu &c, std::uint32_t offset) {
    cost(c, 2);
    st16(argument(c, 0) + offset, 0u);
    return return_nothing(c);
}

// Guarda un u16 fijo (li v1 + sh, v1 queda con el valor): el estado de ventana_texto (+604) en 5500 (set_halfword_604_to_5500_001408F0) o 6000
// (set_short_at_604_to_6000_00140900); el u16 +940 en 40 (00189F20) o 20 (00189F30). Confianza: alta.
bool set_u16_constant(Cpu &c, std::uint32_t offset, std::uint32_t value) {
    li(c, v1, value);
    cost(c, 3);
    st16(argument(c, 0) + offset, u16(value));
    return return_nothing(c);
}

// FUN_00142A40: copia el s16 apuntado por a1 al u16 a0+810 (v1 queda con el valor con signo). Confianza: alta.
bool copy_s16_to_810_00142A40(Cpu &c) {
    c.r[v1].sd[0] = i16(ld16(argument(c, 1)));
    cost(c, 3);
    st16(argument(c, 0) + 810u, u16(c.r[v1].w[0]));
    return return_nothing(c);
}

// FUN_00140920: guarda a1 en a0+512 (get_word_at_512_00140910 lo lee) y en la palabra apuntada por a0+508 (queda en v1). Confianza: alta.
bool set_512_and_target_508_00140920(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    const std::uint32_t value = argument(c, 1);
    st32(object + 512u, value);
    set32(c.r[v1], ld32(object + 508u));
    cost(c, 4);
    st32(c.r[v1].w[0], value);
    return return_nothing(c);
}

// FUN_00142620: copia el byte apuntado por a1 al apuntado por a0 (queda en v1) y devuelve a0. Confianza: alta.
bool copy_byte_return_self_00142620(Cpu &c) {
    c.r[v1].d[0] = ld8(argument(c, 1));
    cost(c, 4);
    st8(argument(c, 0), u8(c.r[v1].w[0]));
    return return_self(c);
}

// Diferencia de dos decimales de a0 (+far menos +near): ancho de un rectangulo (+8 - +0 en 001429B0) o alto (+12 - +4 en
// 001429C0 y 00169B80; +16 - +8 en 00169BC0). Confianza: alta en lo que hace.
bool float_difference(Cpu &c, std::uint32_t far, std::uint32_t near) {
    const std::uint32_t object = argument(c, 0);
    cost(c, 4);
    return return_float(c, Float{fp::ee::sub(c.fcr31, ld32(object + far), ld32(object + near))});
}

// FUN_00169BD0: 1 si el bit 0 del byte a0+40 esta prendido. Confianza: alta.
bool byte_40_bit_0(Cpu &c) {
    cost(c, 4);
    return return_unsigned(c, ld8(argument(c, 0) + 40u) & 1u);
}

// Guarda una direccion de codigo fija en a0+offset (lui + addiu, queda en v1): 0016A050..0016A090 instalan las funciones
// 0x16A0B0, 0x16A0A0, 0x16A0C0, 0x16A130 y 0x16A190 en +120, +116, +112, +108 y +104. Confianza: alta en lo que hace.
bool set_word_constant(Cpu &c, std::uint32_t offset, std::uint32_t value) {
    li(c, v1, value);
    cost(c, 4);
    st32(argument(c, 0) + offset, value);
    return return_nothing(c);
}

// scene_node_clear_fields_12_16_001BED30 (u16 +12 y palabra +16) y FUN_001C1390 (palabras +0 y +12): dos campos en 0 y devuelve a0. Confianza: alta.
bool clear_u16_12_word_16_return_self_001BED30(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    st16(object + 12u, 0u);
    cost(c, 4);
    st32(object + 16u, 0u);
    return return_self(c);
}
bool clear_words_0_12_return_self(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    st32(object, 0u);
    cost(c, 4);
    st32(object + 12u, 0u);
    return return_self(c);
}

// FUN_001C01B0: u16 a0+382 = a1 y byte +380 = 1 (001C01A0 lo pone en 0; v1 queda en 1). Confianza: alta.
bool set_382_and_flag_380_001C01B0(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    st16(object + 382u, u16(argument(c, 1)));
    li(c, v1, 1u);
    cost(c, 4);
    st8(object + 380u, 1u);
    return return_nothing(c);
}

// FUN_001897C0: u16 +808 = a1 en los dos objetos apuntados por a0+184 y a0+188 (v1 queda en el segundo). Confianza: alta.
bool set_808_of_pair_184_001897C0(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    const auto value = u16(argument(c, 1));
    set32(c.r[v1], ld32(object + 184u));
    st16(c.r[v1].w[0] + 808u, value);
    set32(c.r[v1], ld32(object + 188u));
    cost(c, 5);
    st16(c.r[v1].w[0] + 808u, value);
    return return_nothing(c);
}

// FUN_001C01C0: byte +384 = 1 y palabra +388 = 2 (v1 queda en 2). Confianza: alta.
bool set_384_one_388_two_001C01C0(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    li(c, v1, 1u);
    st8(object + 384u, 1u);
    li(c, v1, 2u);
    cost(c, 5);
    st32(object + 388u, 2u);
    return return_nothing(c);
}

// FUN_001442C0: pone en 0 la palabra +416 y suma el decimal +436 al +420 (queda en f0). Confianza: alta.
bool clear_416_add_436_to_420_001442C0(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    st32(object + 416u, 0u);
    c.f[0] = fp::ee::add(c.fcr31, ld32(object + 420u), ld32(object + 436u));
    cost(c, 6);
    st32(object + 420u, c.f[0]);
    return return_nothing(c);
}

// FUN_0018A7A0: u16 +940 = 10 (ver set_u16_constant) y prende el bit 0 del byte +968 (v1 queda con el byte). Confianza:
// alta.
bool set_940_ten_and_flag_968_0018A7A0(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    li(c, v1, 10u);
    st16(object + 940u, 10u);
    c.r[v1].d[0] = ld8(object + 968u) | 1u;
    cost(c, 6);
    st8(object + 968u, u8(c.r[v1].w[0]));
    return return_nothing(c);
}

// FUN_001C5E40: copia los valores iniciales globales a a0: s16 gp-32228 a +0, s16 gp-32224 a +2 (queda en v1) y el decimal
// gp-32220 a +4 (queda en f0); devuelve a0. Confianza: alta.
bool init_from_globals_32228(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    const std::uint32_t globals = c.r[gp].w[0];
    st16(object, ld16(globals - 32228u));
    c.r[v1].sd[0] = i16(ld16(globals - 32224u));
    st16(object + 2u, u16(c.r[v1].w[0]));
    c.f[0] = ld32(globals - 32220u);
    cost(c, 8);
    st32(object + 4u, c.f[0]);
    return return_self(c);
}

// FUN_001BFD90: arranca un tramo: +352 = el decimal +348 actual, +356 = f12, +360 = f13, +364 = f14 - f13 (queda en f0) y
// byte +368 = 1 (v1 en 1). Confianza: alta en lo que hace.
bool start_span_348_001BFD90(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    li(c, v1, 1u);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[14], c.f[13]);
    st32(object + 352u, ld32(object + 348u));
    st32(object + 356u, c.f[12]);
    st32(object + 360u, c.f[13]);
    st32(object + 364u, c.f[0]);
    cost(c, 9);
    st8(object + 368u, 1u);
    return return_nothing(c);
}

// FUN_00142630: copia los 4 decimales apuntados por a1 a a0 (el primero queda en f0) y devuelve a0. Confianza: alta.
bool copy_vec4_return_self_00142630(Cpu &c) {
    const std::uint32_t out = argument(c, 0);
    const std::uint32_t in = argument(c, 1);
    std::uint32_t value[4];
    for (std::uint32_t i = 0; i < 4u; ++i) value[i] = ld32(in + 4u * i);  // todo leido antes de escribir, como el original
    c.f[0] = value[0];
    for (std::uint32_t i = 0; i < 4u; ++i) st32(out + 4u * i, value[i]);
    cost(c, 10);
    return return_self(c);
}

// FUN_00144420: f12 mas el decimal +432, o mas 0 si el bit 0 del byte +408 esta prendido (v0 queda con ese bit; la suma
// es la del EE). Confianza: alta.
bool add_432_unless_flag_408_00144420(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    const std::uint32_t flag = ld8(object + 408u) & 1u;
    c.r[v0].d[0] = flag;
    const std::uint32_t addend = flag ? 0u : ld32(object + 432u);
    cost(c, flag ? 9 : 8);
    return return_float(c, Float{fp::ee::add(c.fcr31, c.f[12], addend)});
}

// FUN_001C0390: si a1 (u16) no pasa del u16 +36 (que queda en v1), lo guarda en +34 y devuelve 1; si no, devuelve 0.
// Confianza: alta.
bool set_34_if_within_36(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    const std::uint32_t value = argument(c, 1) & 0xFFFFu;
    c.r[v1].d[0] = ld16(object + 36u);
    cost(c, 9);
    if (c.r[v1].w[0] < value) return return_unsigned(c, 0u);
    st16(object + 34u, u16(value));
    return return_unsigned(c, 1u);
}

// FUN_001C5E10: bytes +4..+11 en 128 (v1 queda en 128) y devuelve a0. Confianza: alta.
bool fill_bytes_4_to_11_128_001C5E10(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    li(c, v1, 128u);
    for (std::uint32_t offset = 4u; offset <= 11u; ++offset) st8(object + offset, 128u);
    cost(c, 11);
    return return_self(c);
}

// FUN_00142400: pone el cursor de texto de ventana_texto en la linea a1: la tabla de lineas tiene en la entrada a1 (u16
// +2 de cada par) el desplazamiento en u16 desde la tabla; el cursor guarda esa direccion en +0 y 0 en el u16 +4 (v1
// queda en el cursor). Confianza: alta en lo que hace.
bool text_window_set_line_00142400(Cpu &c) {
    const std::uint32_t window = argument(c, 0);
    const std::uint32_t lines = ld32(window + ventana_texto::tabla_lineas);
    const std::uint32_t line = argument(c, 1) & 0xFFFFu;
    const std::uint32_t start = lines + 2u * ld16(lines + 2u * line + 2u);
    set32(c.r[v1], ld32(window + ventana_texto::cursor_texto));
    st32(c.r[v1].w[0], start);
    set32(c.r[v1], ld32(window + ventana_texto::cursor_texto));
    cost(c, 12);
    st16(c.r[v1].w[0] + 4u, 0u);
    return return_nothing(c);
}

// FUN_00144220: 1 si +436 + (+420 + +440) pasa del decimal +168 (que queda en f0; la condicion queda en fcr31).
// Confianza: alta en lo que hace.
bool sum_420_440_436_exceeds_168_00144220(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    const std::uint32_t sum = fp::ee::add(c.fcr31, ld32(object + 436u),
                                          fp::ee::add(c.fcr31, ld32(object + 420u), ld32(object + 440u)));
    c.f[0] = ld32(object + 168u);
    fpu_compare(c, fp::key(sum) <= fp::key(c.f[0]));
    const bool within = (c.fcr31 & kFpuCondition) != 0;
    cost(c, within ? 12 : 11);
    return return_unsigned(c, within ? 0u : 1u);
}

// FUN_001C10F0: palabra +8 de la entrada a0 (20 bytes) de la tabla global gp-29060 (queda en v1); 0 si a0 es -1.
// Confianza: alta.
bool table_29060_entry_word_8(Cpu &c) {
    const std::uint64_t index = c.r[a0].d[0];
    if (index == ~0ull) {
        cost(c, 7);
        return return_unsigned(c, 0u);
    }
    set32(c.r[v1], ld32(c.r[gp].w[0] - gp_::puntero_tabla_ranuras_de_escena));
    cost(c, 11);
    return return_word(c, ld32(c.r[v1].w[0] + u32(index) * 20u + 8u));
}

// FUN_001427F0: valores iniciales: byte +36, u16 +38 y palabras +40, +44 en 0; decimales +48 = 100, +52 = 2, +56 = 5 y
// +60 = 0.1 (queda en v1). Confianza: alta en lo que hace.
bool init_36_to_60(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    st8(object + 36u, 0u);
    st16(object + 38u, 0u);
    st32(object + 40u, 0u);
    st32(object + 44u, 0u);
    st32(object + 48u, f32(100.0f));
    st32(object + 52u, f32(2.0f));
    li(c, v1, f32(0.1f));
    st32(object + 56u, f32(5.0f));
    cost(c, 14);
    st32(object + 60u, c.r[v1].w[0]);
    return return_nothing(c);
}

// FUN_0015BCC0: constructor: tabla 0x4BAA38 en +40; 0 en +0, +8..+28, el byte +32 y +36; devuelve a0. Confianza: alta.
bool construct_4baa38(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    st32(object + 40u, 0x004BAA38u);
    for (const std::uint32_t offset : {0u, 8u, 12u, 16u, 20u, 24u, 28u}) st32(object + offset, 0u);
    st8(object + 32u, 0u);
    cost(c, 14);
    st32(object + 36u, 0u);
    return return_self(c);
}

// FUN_001D9040: lee el valor de un parámetro según su tipo (+0): 196 es entero en +12, 194 es
// float en +12 que se trunca a entero; cualquier otro tipo devuelve 0. Confianza: alta.
bool parameter_as_int_001D9040(Cpu &c) {
    const std::uint32_t self = argument(c, 0);
    const std::uint32_t kind = ld32(self);
    li(c, v1, 196);
    if (kind == 196u) {
        set32(c.r[v0], ld32(self + 12u));
        cost(c, 7);
        return return_nothing(c);
    }
    c.r[v0].d[0] = 0;
    li(c, v1, 194);
    if (kind != 194u) {
        cost(c, 11);
        return return_nothing(c);
    }
    c.f[0] = fp::cvt_w_s(ld32(self + 12u));
    set32(c.r[v0], c.f[0]);
    cost(c, 14);
    return return_nothing(c);
}

// FUN_00142DF0: con a1 distinto de cero apaga la marca (+8) del hijo en +12 y limpia +424 si estaba
// prendida; con a1 en cero la prende si estaba apagada. Confianza: alta.
bool set_child_12_flag_8(Cpu &c) {
    const std::uint32_t self = argument(c, 0);
    const bool clear = c.r[a1].d[0] != 0;
    const std::uint32_t child = ld32(self + 12u);
    const std::uint8_t flag = ld8(child + 8u);
    c.r[v1].d[0] = flag;
    if (clear) {
        if (flag != 0) {
            st32(self + 424u, 0u);
            set32(c.r[v1], child);
            st8(child + 8u, 0);
            cost(c, 12);
        } else {
            cost(c, 8);
        }
    } else if (flag == 0) {
        li(c, v1, 1);
        st8(child + 8u, 1);
        cost(c, 10);
    } else {
        cost(c, 8);
    }
    return return_nothing(c);
}

// FUN_0016A000: mueve el punto a (f12, f13). Guarda en +68/+72 el desplazamiento desde +4/+8 y
// corre el extremo +32/+36 lo mismo que se mueve el origen +24/+28. Confianza: alta.
bool move_point_24(Cpu &c) {
    const std::uint32_t self = argument(c, 0);
    const std::uint32_t x = c.f[12];
    const std::uint32_t y = c.f[13];
    st32(self + 68u, fp::ee::sub(c.fcr31, x, ld32(self + 4u)));
    st32(self + 72u, fp::ee::sub(c.fcr31, y, ld32(self + 8u)));
    const std::uint32_t end_x = fp::ee::sub(c.fcr31, ld32(self + 32u), ld32(self + 24u));
    st32(self + 32u, fp::ee::add(c.fcr31, x, end_x));
    st32(self + 24u, x);
    const std::uint32_t end_y = fp::ee::sub(c.fcr31, ld32(self + 36u), ld32(self + 28u));
    c.f[0] = fp::ee::add(c.fcr31, y, end_y);
    st32(self + 36u, c.f[0]);
    st32(self + 28u, y);
    cost(c, 19);
    return return_nothing(c);
}


// ---- lote pc2-l11 ----

// FUN_001BFE20: arranca una transicion de decimales: +184 = valor de partida (+188 si la transicion +192 seguia, si no +172),
// +188 = f12, +176/+180 = f13/f14, +196 = f15 (inicio), +200 = f16 - f15 (duracion) y +192 = 1.0 (v1 queda en 1.0, f0 en
// la duracion). Confianza: media en el sentido; alta en lo que hace.
bool start_float_transition(Cpu &c) {
    constexpr std::uint32_t kOne = 0x3F800000u;
    const std::uint32_t object = argument(c, 0);
    const std::uint32_t target = c.f[12], second = c.f[13], third = c.f[14], start = c.f[15], end = c.f[16];
    c.f[0] = 0u;
    fpu_compare(c, fp::key(ld32(object + 192u)) == fp::key(c.f[0]));
    cost(c, 6);
    if ((c.fcr31 & kFpuCondition) == 0) {
        c.f[0] = ld32(object + 188u);
        cost(c, 3);
    } else {
        c.f[0] = ld32(object + 172u);
        cost(c, 2);
    }
    st32(object + 184u, c.f[0]);
    st32(object + 188u, target);
    li(c, v1, kOne);
    st32(object + 176u, second);
    st32(object + 180u, third);
    c.f[0] = fp::ee::sub(c.fcr31, end, start);
    st32(object + 196u, start);
    st32(object + 200u, c.f[0]);
    cost(c, 9);
    st32(object + 192u, kOne);
    return return_nothing(c);
}

// FUN_0018A590: constructor: tablas virtuales 0x4BB040 en +0 y 0x4B9B30 en +100, palabras +4 a +36 (salvo +20) y +76 a +88
// en 0 y byte +40 en 0. Devuelve a0. Confianza: alta en lo que hace.
bool construct_4bb040(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    st32(object, 0x004C0000u - 20416u);
    st32(object + 100u, 0x004C0000u - 25808u);
    for (std::uint32_t at : {4u, 8u, 12u, 16u, 24u, 28u, 32u, 36u}) st32(object + at, 0u);
    st8(object + 40u, 0u);
    for (std::uint32_t at : {76u, 80u, 84u, 88u}) st32(object + at, 0u);
    cost(c, 21);
    return return_self(c);
}

// FUN_0016A130: con t = p+44 / p+40 (p = a2) guarda en a0 t^3 * p+64 - (p+0 - (p+20 - p+64)) y en a1 lo mismo con p+68,
// p+24 y p+4 (f0 queda con lo de a1). Las cuentas van en el orden del original. Confianza: alta en lo que hace.
bool cubic_pair_0016A130(Cpu &c) {
    const std::uint32_t params = argument(c, 2);
    const std::uint32_t den = ld32(params + 40u);
    const std::uint32_t k0 = ld32(params + 64u);
    const std::uint32_t t = fp::ee::div(c.fcr31, ld32(params + 44u), den);
    std::uint32_t offset = fp::ee::sub(c.fcr31, ld32(params + 20u), k0);
    offset = fp::ee::sub(c.fcr31, ld32(params), offset);
    std::uint32_t value = fp::ee::mul(c.fcr31, k0, t);
    value = fp::ee::mul(c.fcr31, t, value);
    value = fp::ee::mul(c.fcr31, t, value);
    st32(argument(c, 0), fp::ee::sub(c.fcr31, value, offset));
    const std::uint32_t k1 = ld32(params + 68u);
    const std::uint32_t base1 = ld32(params + 24u);
    const std::uint32_t start1 = ld32(params + 4u);
    value = fp::ee::mul(c.fcr31, k1, t);
    value = fp::ee::mul(c.fcr31, t, value);
    offset = fp::ee::sub(c.fcr31, base1, k1);
    value = fp::ee::mul(c.fcr31, t, value);
    offset = fp::ee::sub(c.fcr31, start1, offset);
    c.f[0] = fp::ee::sub(c.fcr31, value, offset);
    cost(c, 24);
    st32(argument(c, 1), c.f[0]);
    return return_nothing(c);
}

// FUN_001D9470: si el byte +116 no es 0 guarda 300.0 en el global 0x5116BC (con un punto de corte; a0 queda en 300.0); si no,
// pone el global en 0 y suma a +112 el producto (1000/60) * +84. v1 queda en 0x510000 o 0x41855555. Confianza: alta en lo
// que hace.
bool advance_timer_112_001D9470(Cpu &c) {
    constexpr std::uint32_t kGlobal = 0x00510000u + 5820u;
    const std::uint32_t object = argument(c, 0);
    c.r[v1].d[0] = ld8(object + 116u);
    cost(c, 3);
    if (c.r[v1].d[0] != 0u) {
        li(c, a0, f32(300.0f));  // 300.0
        li(c, v1, 0x00510000u);
        cost(c, 4);
        st32(kGlobal, f32(300.0f));
        if (cut_point(c, 0x001D94ACu)) return true;
    } else {
        constexpr std::uint32_t kMsPerFrame = 0x41855555u;  // 16.666...
        st32(kGlobal, 0u);
        c.f[3] = 0u;
        c.f[0] = ld32(object + 112u);
        c.f[2] = ld32(object + 84u);
        li(c, v1, kMsPerFrame);
        c.f[1] = kMsPerFrame;
        c.facc = fp::ee::add(c.fcr31, c.f[3], c.f[0]);
        c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[1], c.f[2]);
        st32(object + 112u, c.f[0]);
        cost(c, 12);
    }
    cost(c, 4);
    return return_nothing(c);
}

// ---- lote 13 (2026-12-14) ----

// FUN_0016A0C0: como cubic_pair_0016A130 pero con s = 1 - p+44 / p+40 (p = a2): guarda en a0 (p+20 - p+0) - s^3 * p+64 y en a1 lo
// mismo con p+24, p+4 y p+68 (f0 queda con lo de a1, v1 con 1.0). Las cuentas van en el orden del original. Confianza: alta
// en lo que hace.
bool inverse_cubic_pair_0016A0C0(Cpu &c) {
    constexpr std::uint32_t kOne = 0x3F800000u;
    const std::uint32_t params = argument(c, 2);
    const std::uint32_t t = fp::ee::div(c.fcr31, ld32(params + 44u), ld32(params + 40u));
    std::uint32_t span = fp::ee::sub(c.fcr31, ld32(params + 20u), ld32(params));
    const std::uint32_t s = fp::ee::sub(c.fcr31, kOne, t);
    c.facc = fp::ee::add(c.fcr31, 0u, span);
    std::uint32_t value = fp::ee::mul(c.fcr31, ld32(params + 64u), s);
    value = fp::ee::mul(c.fcr31, s, value);
    st32(argument(c, 0), fp::ee::msub(c.fcr31, c.facc, s, value));
    value = fp::ee::mul(c.fcr31, ld32(params + 68u), s);
    span = fp::ee::sub(c.fcr31, ld32(params + 24u), ld32(params + 4u));
    c.facc = fp::ee::add(c.fcr31, 0u, span);
    value = fp::ee::mul(c.fcr31, s, value);
    c.f[0] = fp::ee::msub(c.fcr31, c.facc, s, value);
    li(c, v1, kOne);
    cost(c, 26);
    st32(argument(c, 1), c.f[0]);
    return return_nothing(c);
}

// FUN_0016A1E0: mueve dos pares de puntos (x = f12, y = f13): en cada par, +12/+16 (y +32/+36) suman la diferencia entre
// la posicion nueva y la anterior (+4/+8 y +24/+28), y la anterior pasa a ser la nueva. f0 queda con la ultima suma.
// Confianza: alta en lo que hace.
bool move_two_point_pairs_0016A1E0(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    const std::uint32_t x = c.f[12];
    const std::uint32_t y = c.f[13];
    const auto shift = [&](std::uint32_t moved, std::uint32_t previous, std::uint32_t now) {
        c.f[0] = fp::ee::sub(c.fcr31, ld32(object + moved), ld32(object + previous));
        c.f[0] = fp::ee::add(c.fcr31, now, c.f[0]);
        st32(object + moved, c.f[0]);
        st32(object + previous, now);
    };
    shift(12u, 4u, x);
    shift(16u, 8u, y);
    shift(32u, 24u, x);
    shift(36u, 28u, y);
    cost(c, 25);
    return return_nothing(c);
}

// FUN_001D8FD0: valor con tipo: si la palabra +0 es 196 devuelve en f0 la palabra +12 como entero sin signo pasado a
// decimal; si es 193, como entero con signo; si no, 0. v1 queda con el tipo (o con la mitad del valor si es negativo) y v0
// con 193, con el valor o con su bit 0, como el original. Confianza: alta en lo que hace.
bool typed_value_as_float_001D8FD0(Cpu &c) {
    const std::uint32_t record = argument(c, 0);
    const std::uint32_t type = ld32(record);
    li(c, v1, type);
    c.f[0] = 0u;
    int cycles = 5;
    if (type == 196u) {
        const std::uint32_t raw = ld32(record + 12u);
        if (i32(raw) >= 0) {
            li(c, v0, raw);
            c.f[0] = fp::cvt_s_w(raw);
            cycles += 6;
        } else {
            const std::uint32_t half = (raw >> 1) | (raw & 1u);
            li(c, v1, half);
            c.r[v0].d[0] = raw & 1u;
            const std::uint32_t converted = fp::cvt_s_w(half);
            c.f[0] = fp::ee::add(c.fcr31, converted, converted);
            cycles += 10;
        }
    } else {
        li(c, v0, 193u);
        cycles += 3;
        if (type == 193u) {
            c.f[0] = fp::cvt_s_w(ld32(record + 12u));
            cycles += 3;
        } else {
            cycles += 2;
        }
    }
    cost(c, cycles + 2);
    return return_nothing(c);
}

// FUN_001D93F0: reinicia el estado global de 0x5116B0 (0x510000 + 5808): +5812 en 1.0, +5808, +5816, +5820, +5828 y +5832
// en 0 y byte +5824 en 0; en el bloque fijo de 0x5116F8 (0x510000 + 5880, no un puntero) pone +20 en 1.0, +16, +24, +28, +36
// y +40 en 0 y byte +32 en 0. Guarda f12 en a0+112.
// v1 queda en 0x510000. Confianza: alta en lo que hace.
bool reset_timer_state_5116b0(Cpu &c) {
    constexpr std::uint32_t kBase = 0x00510000u;
    constexpr std::uint32_t kOne = 0x3F800000u;
    st32(kBase + 5812u, kOne);
    for (std::uint32_t at : {5808u, 5820u, 5816u, 5828u, 5832u}) st32(kBase + at, 0u);
    constexpr std::uint32_t state = kBase + 5880u;
    st8(kBase + 5824u, 0u);
    st32(state + 20u, kOne);
    for (std::uint32_t at : {16u, 24u, 28u, 40u, 36u}) st32(state + at, 0u);
    st8(state + 32u, 0u);
    li(c, v1, kBase);
    cost(c, 26);
    st32(argument(c, 0) + 112u, c.f[12]);
    return return_nothing(c);
}

// FUN_001BEE90: toma la lista de valores de [[a0 + 16] + 20] (con a1 != 0 empieza en el segundo nodo) y copia los dos
// primeros nodos a los floats a0 + 8 y a0 + 12: tipo 194 = float en +12, tipo 193 = entero en +12 convertido, otro tipo o
// sin nodo = 0.0. Cada nodo: +0 tipo, +4 siguiente, +12 valor. v1 queda en el ultimo tipo probado (194 o 193).
// Confianza: alta en lo que hace; el significado de los tipos no se conoce.
static void store_typed_value(Cpu &c, std::uint32_t node, std::uint32_t to) {
    constexpr std::uint32_t kFloat = 194u;
    constexpr std::uint32_t kInteger = 193u;
    const std::uint32_t type = ld32(node);
    li(c, v1, kFloat);
    cost(c, 4);
    if (type == kFloat) {
        c.f[0] = ld32(node + 12u);
        cost(c, 1);
    } else {
        li(c, v1, kInteger);
        cost(c, 3);
        if (type != kInteger) {
            cost(c, 2);
            st32(to, c.f[0]);
            return;
        }
        c.f[0] = fp::cvt_s_w(ld32(node + 12u));
        cost(c, 3);
    }
    st32(to, c.f[0]);
    cost(c, 1);
}
// Copia a a0+8 y a0+12 dos argumentos del comando del nodo a0 (lista en [a0+16]+20; con a1 != 0 salta el primero). Tipo 194 = float, 193 = entero
// convertido a float, otro tipo = 0.0; si falta el argumento no escribe el campo.
bool copy_two_typed_values_001BEE90(Cpu &c) {
    const std::uint32_t self = argument(c, 0);
    li(c, v1, ld32(self + 16u));
    c.f[0] = 0u;
    std::uint32_t node = ld32(c.r[v1].w[0] + 20u);
    cost(c, 4);
    if (c.r[a1].d[0] != 0u) {
        node = ld32(node + 4u);
        cost(c, 1);
    }
    cost(c, 2);
    if (node != 0u) {
        store_typed_value(c, node, self + 8u);
        node = ld32(node + 4u);
        c.f[0] = 0u;
        cost(c, 4);
        if (node != 0u) store_typed_value(c, node, self + 12u);
    }
    cost(c, 2);
    return return_nothing(c);
}

// FUN_001C0A40: inicializa el registro a0: dueno a1 en +0, en +4 [a1 + 140] si a2 no es cero (si no 0), a2 en el byte +378,
// dos bloques de 8 floats {0, 0, 0, 1} x 2 en +224 y +288, -200.0 en +204 y +208, 1.0 en +276, +280 y +348, -1 en +12 y +396 y
// el resto de los campos en cero. Devuelve a0. Confianza: alta en lo que hace; para que sirve el registro no se conoce.
bool init_record_001C0A40(Cpu &c) {
    constexpr std::uint32_t kOne = 0x3F800000u;
    constexpr std::uint32_t kMinus200 = 0xC3480000u;
    constexpr std::uint32_t kNone = 0xFFFFFFFFu;
    const std::uint32_t self = argument(c, 0);
    const std::uint32_t owner = c.r[a1].w[0];
    const std::uint32_t kind = c.r[a2].w[0];
    for (std::uint32_t block : {224u, 288u}) {
        for (std::uint32_t i = 0; i < 8u; ++i) st32(self + block + i * 4u, (i & 3u) == 3u ? kOne : 0u);
    }
    st32(self, owner);
    cost(c, 19);
    if (c.r[a2].d[0] != 0u) {
        st32(self + 4u, ld32(owner + 140u));
        cost(c, 3);
    } else {
        st32(self + 4u, 0u);
        cost(c, 1);
    }
    st16(self + 370u, 0u);
    st16(self + 372u, 0u);
    st32(self + 8u, 0u);
    st32(self + 12u, kNone);
    st32(self + 16u, 0u);
    st32(self + 20u, 0u);
    st8(self + 24u, 0u);
    st32(self + 28u, 0u);
    st8(self + 378u, kind & 0xFFu);
    st16(self + 32u, 0u);
    st16(self + 34u, 0u);
    st32(self + 204u, kMinus200);
    st32(self + 208u, kMinus200);
    st32(self + 172u, 0u);
    st32(self + 192u, 0u);
    st8(self + 256u, 0u);
    st32(self + 276u, kOne);
    st32(self + 280u, kOne);
    st8(self + 320u, 0u);
    st32(self + 348u, kOne);
    st8(self + 368u, 0u);
    st8(self + 379u, 0u);
    st8(self + 380u, 0u);
    st16(self + 382u, 0u);
    st8(self + 384u, 0u);
    st8(self + 392u, 0u);
    st32(self + 396u, kNone);
    li(c, v1, kOne);
    c.r[v0].d[0] = c.r[a0].d[0];
    cost(c, 32);
    return return_nothing(c);
}

// Un valor de 001C03C0: [a0 + 40 + 4 * index] = 1000 * [a1 + 4 * index] (deja el producto en f0).
static void scale_by_1000_1c03c0(Cpu &c, std::uint32_t index) {
    c.f[0] = fp::ee::mul(c.fcr31, c.f[1], ld32(c.r[a1].w[0] + 4u * index));
    st32(c.r[a0].w[0] + 40u + 4u * index, c.f[0]);
}

// FUN_001C03C0: con n = a2 (u16) hasta 32, copia n floats de a1 a a0 + 40 multiplicados por 1000 (de a 8 mientras
// queden mas de 8, despues de a uno), guarda n en +36 y pone en 1 el byte +379; devuelve 1. Con n mayor que 32 no
// hace nada y devuelve 0. Registros de trabajo como el original. Confianza: alta en lo que hace.
bool load_scaled_values_001C03C0(Cpu &c) {
    constexpr std::uint32_t kThousand = 0x447A0000u;
    c.r[t1].d[0] = c.r[a2].d[0] & 0xFFFFu;
    c.r[at].d[0] = c.r[t1].sd[0] < 33 ? 1u : 0u;
    cost(c, 4);
    if (c.r[at].d[0] == 0u) {
        c.r[v0].d[0] = 0u;
        cost(c, 1 + 2);
        return return_nothing(c);
    }
    const std::uint32_t count = c.r[t1].w[0];
    c.r[at].d[0] = count > 0u ? 1u : 0u;
    cost(c, 3);
    c.r[t2].d[0] = 0u;
    if (count > 0u) {
        c.r[at].d[0] = count < 9u ? 1u : 0u;
        cost(c, 3);
        li(c, t0, count - 8u);
        if (count >= 9u) {
            li(c, v0, kThousand);
            c.f[1] = kThousand;
            cost(c, 2);
            for (;;) {
                const std::uint32_t first = c.r[t2].w[0];
                li(c, v1, first << 2);
                c.r[t2].d[0] = (first + 8u) & 0xFFFFu;
                li(c, a3, c.r[a1].w[0] + c.r[v1].w[0]);
                c.r[v0].d[0] = c.r[t2].sd[0] < c.r[t0].sd[0] ? 1u : 0u;
                li(c, v1, c.r[a0].w[0] + c.r[v1].w[0]);
                for (std::uint32_t k = 0u; k < 8u; ++k) scale_by_1000_1c03c0(c, first + k);
                cost(c, 32);
                if (c.r[v0].d[0] == 0u) break;
                if (cut_point(c, 0x001C03F0u)) return true;
            }
        }
        c.r[v0].d[0] = c.r[t2].d[0];
        c.r[at].d[0] = c.r[v0].sd[0] < c.r[t1].sd[0] ? 1u : 0u;
        cost(c, 4);
        if (c.r[at].d[0] != 0u) {
            li(c, v0, kThousand);
            c.f[1] = kThousand;
            cost(c, 2);
            for (;;) {
                const std::uint32_t index = c.r[t2].w[0];
                li(c, v1, index << 2);
                c.r[t2].d[0] = (index + 1u) & 0xFFFFu;
                scale_by_1000_1c03c0(c, index);
                li(c, v1, c.r[a0].w[0] + c.r[v1].w[0]);
                c.r[v0].d[0] = c.r[t2].sd[0] < c.r[t1].sd[0] ? 1u : 0u;
                cost(c, 11);
                if (c.r[v0].d[0] == 0u) break;
                if (cut_point(c, 0x001C0488u)) return true;
            }
            cost(c, 1);
        }
    }
    st16(c.r[a0].w[0] + 36u, u16(c.r[a2].w[0]));
    li(c, v0, 1u);
    cost(c, 4);
    st8(c.r[a0].w[0] + 379u, 1u);
    cost(c, 2);
    return return_nothing(c);
}
}  // namespace clean
