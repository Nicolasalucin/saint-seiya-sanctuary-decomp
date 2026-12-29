// ui_menu: funciones limpias (overrides_clean.cpp explica el contrato). Lo incluye overrides_clean.cpp.
// Casi todas son metodos de dos instrucciones de tablas virtuales de los menus; salvo ventana_lista (overrides.cpp), que objeto
// es a0 no se sabe y los campos van por su desplazamiento.

namespace clean {

// ---- lote pc2-11 (2026-12-14) ----

// Devuelve en f0 el decimal a0+offset (lwc1 + jr ra). Evidencia: traduccion. Confianza: alta en lo que hace.
bool get_float(Cpu &c, std::uint32_t offset) {
    const std::uint32_t object = argument(c, 0);
    cost(c, 2);
    return return_float(c, Float{ld32(object + offset)});
}

// Devuelve la direccion a0+offset (un subobjeto dentro de a0). Confianza: alta en lo que hace.
bool field_address(Cpu &c, std::uint32_t offset) {
    const std::uint32_t object = argument(c, 0);
    cost(c, 2);
    return return_word(c, object + offset);
}

// FUN_0025F860: pone a 0 el primer byte de a0 (en una cadena, la deja vacia). Confianza: alta en lo que hace.
bool clear_first_byte_0025F860(Cpu &c) {
    st8(argument(c, 0), 0u);
    cost(c, 2);
    return return_nothing(c);
}

// FUN_002B5730: guarda a0 en la mitad global gp-28964. Que guarda no se sabe. Confianza: alta en lo que hace.
bool set_global_u16_28964(Cpu &c) {
    st16(reg(c, gp) - gp_::idioma_voces, u16(argument(c, 0)));
    cost(c, 2);
    return return_nothing(c);
}

// ---- lote pc2-12 (2026-12-14) ----

// set_word_at_0_return_self_00221920 (a1), construct_with_cleared_first_word_003BEB10 (0): guardan una palabra en a0+0 y devuelven a0. FUN_002600A0: igual con el byte 0 (cadena
// vacia). Confianza: alta en lo que hace.
bool store_first_word_return_self(Cpu &c, std::uint32_t value) {
    st32(argument(c, 0), value);
    cost(c, 3);
    return return_self(c);
}
bool clear_first_byte_return_self(Cpu &c) {
    st8(argument(c, 0), 0u);
    cost(c, 3);
    return return_self(c);
}

// set_float_at_52_return_value_00258220 (+52) y set_float_at_48_return_value_00258230 (+48): guardan el decimal f12 en a0+offset y lo devuelven en f0. Confianza: alta.
bool set_float_and_return(Cpu &c, std::uint32_t offset) {
    const Float value = float_argument(c);
    cost(c, 3);
    st32(argument(c, 0) + offset, value.bits);
    return return_float(c, value);
}

// FUN_002582B0: guarda f12 y f13 en a0+16 y a0+20 (un par de decimales). Confianza: alta en lo que hace.
bool set_float_pair_16(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    st32(object + 16u, c.f[12]);
    st32(object + 20u, c.f[13]);
    cost(c, 3);
    return return_nothing(c);
}

// FUN_002612E0 y FUN_00261410: guardan f12 en a0+16 y 0 en a0+20. Confianza: alta en lo que hace.
bool set_float_16_clear_20(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    st32(object + 16u, c.f[12]);
    st32(object + 20u, 0u);
    cost(c, 3);
    return return_nothing(c);
}

// Metodos que devuelven el decimal 0.0 (mtc1 zero + jr ra). Confianza: alta.
bool return_zero_float(Cpu &c) {
    cost(c, 3);
    return return_float(c, Float{0u});
}

// Devuelve una direccion fija (lui + addiu): FUN_0025D620 0x46EDC0, maybe_get_global_config_block_pointer_00359190 0x527B90, FUN_003AEA00 0x480250. Que objeto
// global es cada una no se sabe. Confianza: alta en lo que hace.
bool static_address(Cpu &c, std::uint32_t address) {
    cost(c, 3);
    return return_word(c, address);
}

// Devuelve la palabra global en address (lui + lw): save_card_get_second_global_word_002B5770 0x3E0238 y save_card_get_first_global_word_002B5780 0x3E0228. Confianza: alta.
bool static_word(Cpu &c, std::uint32_t address) {
    cost(c, 3);
    return return_word(c, ld32(address));
}

// FUN_0037CBA0: pone a 0 las palabras a0+68 y a0+64. Confianza: alta en lo que hace.
bool clear_words_64_68(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    st32(object + 68u, 0u);
    st32(object + 64u, 0u);
    cost(c, 3);
    return return_nothing(c);
}

// FUN_003BD450: guarda f12 en +72 del objeto global apuntado por gp-28456. v1 queda en ese puntero. Confianza: alta.
bool set_global_object_float_72(Cpu &c) {
    lw(c, v1, gp, 0u - 28456u);
    cost(c, 3);
    st32(c.r[v1].w[0] + 72u, c.f[12]);
    return return_nothing(c);
}

// FUN_003BEB20: 1 si la palabra a0+64 no es 0 (comparacion sin signo con 0), si no 0. Confianza: alta.
bool word_64_nonzero_003BEB20(Cpu &c) {
    const std::uint32_t value = ld32(argument(c, 0) + 64u);
    cost(c, 3);
    return return_unsigned(c, value != 0u ? 1u : 0u);
}

// FUN_0025FA00 (bit 4) y is_bit_3_set_at_byte_4_00261120 (bit 8): 1 si el bit esta puesto en el byte a0+4. Confianza: alta en lo que hace.
bool flag_byte_4_test(Cpu &c, std::uint32_t mask) {
    const std::uint32_t flags = ld8(argument(c, 0) + 4u);
    cost(c, 4);
    return return_unsigned(c, (flags & mask) != 0u ? 1u : 0u);
}

// FUN_00261CE0 (apaga) y set_bit_1_at_byte_4_00261CF0 (prende): el bit 2 del byte a0+4. v1 queda en el byte nuevo. Confianza: alta.
bool flag_byte_4_bit2(Cpu &c, bool on) {
    const std::uint32_t address = argument(c, 0) + 4u;
    const std::uint32_t flags = ld8(address);
    c.r[v1].d[0] = on ? (flags | 2u) : (flags & 253u);
    cost(c, 4);
    st8(address, u8(c.r[v1].w[0]));
    return return_nothing(c);
}

// FUN_003AE680: escribe el u16 2 en la direccion guardada en la primera palabra de a0. v1 queda en esa direccion.
// Confianza: alta en lo que hace.
bool store_two_through_first_word_003AE680(Cpu &c) {
    lw(c, v1, a0, 0u);
    cost(c, 4);
    st16(c.r[v1].w[0], 2u);
    return return_nothing(c);
}

// FUN_003AEEE0: limpia el byte a0+72 y pone 1 en el byte a0+4. v1 queda en 1. Confianza: alta.
bool clear_72_set_byte_4(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    st8(object + 72u, 0u);
    set32(c.r[v1], 1u);
    cost(c, 4);
    st8(object + 4u, 1u);
    return return_nothing(c);
}

// FUN_003B0760: pone 1 en los bytes a0+100 y a0+4. v1 queda en 1. Confianza: alta.
bool set_bytes_100_and_4(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    set32(c.r[v1], 1u);
    st8(object + 100u, 1u);
    cost(c, 4);
    st8(object + 4u, 1u);
    return return_nothing(c);
}

// FUN_003BD460: 1 si el u16 al inicio del objeto global de gp-28456 no es 0, si no 0. Confianza: alta.
bool global_object_u16_nonzero_003BD460(Cpu &c) {
    const std::uint32_t value = ld16(ld32(c.r[gp].w[0] - gp_::puntero_bloque_registrado_menu));
    cost(c, 4);
    return return_unsigned(c, value != 0u ? 1u : 0u);
}

// FUN_003BD470: guarda 2 en +68 del objeto global de gp-28456. v1 queda en ese puntero. Confianza: alta.
bool set_global_object_word_68_two_003BD470(Cpu &c) {
    lw(c, v1, gp, 0u - 28456u);
    cost(c, 4);
    st32(c.r[v1].w[0] + 68u, 2u);
    return return_nothing(c);
}

// FUN_002238E0: limpia el byte +0, el u16 +2 y las palabras +48 y +52 de a0. Confianza: alta.
bool color_animation_stop_002238E0(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    st8(object, 0u);
    st16(object + 2u, 0u);
    st32(object + 48u, 0u);
    cost(c, 5);
    st32(object + 52u, 0u);
    return return_nothing(c);
}

// FUN_002553B0: copia las palabras a1+132 y a1+136 a a0+0 y a0+4. f0 queda en la segunda. Confianza: alta.
bool copy_pair_132_to_out_002553B0(Cpu &c) {
    const std::uint32_t out = argument(c, 0);
    const std::uint32_t source = argument(c, 1);
    const std::uint32_t first = ld32(source + 132u);
    c.f[0] = ld32(source + 136u);
    st32(out, first);
    cost(c, 5);
    st32(out + 4u, c.f[0]);
    return return_nothing(c);
}

// Direccion de la entrada `index` de la tabla de punteros que empieza en a0+16. Comun a get_first_word_of_indexed_entry_0025D420/get_word_4_of_indexed_pointer_at_16_0025D440/get_indexed_entry_address_plus_8_0025D460.
std::uint32_t pointer_table_16_entry(Cpu &c) {
    return ld32(argument(c, 0) + (argument(c, 1) << 2) + 16u);
}

// FUN_0025D420: primera palabra del objeto apuntado por la entrada a1 de la tabla en a0+16. Confianza: alta.
bool pointer_table_16_word_0(Cpu &c) {
    const std::uint32_t entry = pointer_table_16_entry(c);
    cost(c, 5);
    return return_word(c, ld32(entry));
}

// FUN_0025D440: segunda palabra (+4) del objeto apuntado por la entrada a1 de la tabla en a0+16. Confianza: alta.
bool pointer_table_16_word_4(Cpu &c) {
    const std::uint32_t entry = pointer_table_16_entry(c);
    cost(c, 5);
    return return_word(c, ld32(entry + 4u));
}

// FUN_0025D460: direccion +8 del objeto apuntado por la entrada a1 de la tabla en a0+16. Confianza: alta.
bool pointer_table_16_address_8(Cpu &c) {
    const std::uint32_t entry = pointer_table_16_entry(c);
    cost(c, 5);
    return return_word(c, entry + 8u);
}

// FUN_0025E010: limpia el u16 +32 y el byte +34 de a0 y el u16 apuntado por su primera palabra (queda en v1).
// Confianza: alta en lo que hace.
bool clear_32_34_and_first_target_0025E010(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    st16(object + 32u, 0u);
    st8(object + 34u, 0u);
    lw(c, v1, a0, 0u);
    cost(c, 5);
    st16(c.r[v1].w[0], 0u);
    return return_nothing(c);
}

// FUN_0025E3F0: en el objeto apuntado por a0+2140 pone el byte +8 en 1 si a1 es 0 y en 0 si no. v1 queda en ese valor.
// Confianza: alta.
bool set_child_2140_flag_if_zero_0025E3F0(Cpu &c) {
    const std::uint32_t child = ld32(argument(c, 0) + 2140u);
    c.r[v1].d[0] = c.r[a1].d[0] == 0ull ? 1ull : 0ull;
    cost(c, 5);
    st8(child + 8u, u8(c.r[v1].w[0]));
    return return_nothing(c);
}

// FUN_002B5740: pone los u16 globales gp-28964 en 1 y gp-28960 en 2. v1 queda en 2. Confianza: alta.
// MOD-HOOK: valores de arranque: voz (gp-28964) = 1, que es frances (0 = japones), e idioma de textos (gp-28960) = 2.
bool set_global_u16_pair_002B5740(Cpu &c) {
    const std::uint32_t globals = c.r[gp].w[0];
    st16(globals - 28964u, 1u);
    set32(c.r[v1], 2u);
    cost(c, 5);
    st16(globals - 28960u, 2u);
    return return_nothing(c);
}

// FUN_003AD1E0: 1 si el u16 +0 de a0 no supera al u16 +4 (con signo sobre 64 bits), si no 0. v1 queda en el u16 +4.
// Confianza: alta.
bool u16_0_not_above_u16_4(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    c.r[v1].d[0] = ld16(object + 4u);
    const std::uint32_t first = ld16(object);
    cost(c, 5);
    return return_unsigned(c, first <= c.r[v1].w[0] ? 1u : 0u);
}

// FUN_003AD4E0: limpia las palabras +8, +12 y +16 de a0 y devuelve a0. Confianza: alta.
bool clear_words_8_to_16_return_self_003AD4E0(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    st32(object + 8u, 0u);
    st32(object + 12u, 0u);
    st32(object + 16u, 0u);
    cost(c, 5);
    return return_self(c);
}

// FUN_003AE660: 1 si la palabra +48 del objeto apuntado por a0 vale 4, si no 0. Confianza: alta.
bool first_target_word_48_is_four_003AE660(Cpu &c) {
    const std::uint32_t value = ld32(ld32(argument(c, 0)) + 48u);
    cost(c, 5);
    return return_unsigned(c, value == 4u ? 1u : 0u);
}

// FUN_00255CA0: copia los dos decimales de a1 a +48 y +52 del objeto apuntado por a0+152. v1 queda en ese objeto,
// f0 en el segundo decimal. Confianza: alta.
bool copy_pair_to_child_152_00255CA0(Cpu &c) {
    lw(c, v1, a0, 152u);
    const std::uint32_t source = argument(c, 1);
    const std::uint32_t first = ld32(source);
    c.f[0] = ld32(source + 4u);
    st32(c.r[v1].w[0] + 48u, first);
    cost(c, 6);
    st32(c.r[v1].w[0] + 52u, c.f[0]);
    return return_nothing(c);
}

// FUN_003BD430: en el objeto global de gp-28456 guarda a0 en +80 y 1 en el byte +65. v1 queda en ese puntero.
// Confianza: alta.
bool set_global_object_80_and_flag_65(Cpu &c) {
    lw(c, v1, gp, 0u - 28456u);
    st32(c.r[v1].w[0] + 80u, argument(c, 0));
    lw(c, v1, gp, 0u - 28456u);
    cost(c, 6);
    st8(c.r[v1].w[0] + 65u, 1u);
    return return_nothing(c);
}

// FUN_00359360: 1 si la palabra +60 del registro a1 (de 36 bytes) de a0 no es 0, si no 0. Confianza: alta.
bool record_36_word_60_nonzero_00359360(Cpu &c) {
    const std::uint32_t value = ld32(argument(c, 0) + argument(c, 1) * 36u + 60u);
    cost(c, 7);
    return return_unsigned(c, value != 0u ? 1u : 0u);
}

// FUN_003ADB80: 1 si la entrada (a1 & 0xFFFF) de la tabla de palabras apuntada por a0 no es 0, si no 0. v1 queda en el
// desplazamiento de la entrada. Confianza: alta.
bool table_entry_nonzero_003ADB80(Cpu &c) {
    const std::uint32_t index = c.r[a1].w[0] & 0xFFFFu;
    set32(c.r[v1], index << 2);
    const std::uint32_t value = ld32(ld32(argument(c, 0)) + c.r[v1].w[0]);
    cost(c, 7);
    return return_unsigned(c, value != 0u ? 1u : 0u);
}

// FUN_003ADFF0: inicializa a0 con 0, 0 y la direccion fija 0x4D0880 en +8, y lo devuelve. Confianza: alta.
bool init_with_4d0880(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    st32(object + 8u, 0x004D0880u);
    st32(object, 0u);
    st32(object + 4u, 0u);
    cost(c, 7);
    return return_self(c);
}

// FUN_003B2370: pone +16, +20 y +24 de a0 en 0 y +28 en 1.0, y lo devuelve. v1 queda en 1.0. Confianza: alta.
bool init_zero_xyz_one_w_003B2370(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    st32(object + 16u, 0u);
    set32(c.r[v1], f32(1.0f));
    st32(object + 20u, 0u);
    st32(object + 24u, 0u);
    cost(c, 7);
    st32(object + 28u, f32(1.0f));
    return return_self(c);
}

// FUN_00221900: base + 2 * u16 de la entrada (a1 & 0xFFFF) + 1 de la tabla de u16 en base, con base = primera palabra
// de a0. v1 queda en base. Confianza: alta en lo que hace.
bool u16_table_offset_address_00221900(Cpu &c) {
    lw(c, v1, a0, 0u);
    const std::uint32_t base = c.r[v1].w[0];
    const std::uint32_t index = c.r[a1].w[0] & 0xFFFFu;
    const std::uint32_t offset = ld16(base + (index << 1) + 2u);
    cost(c, 8);
    return return_word(c, base + (offset << 1));
}

// FUN_00258D20: guarda a1 como u16 en +120; a2 en +124 y a3 en +128 solo si no son 0. Confianza: alta.
bool set_120_and_optional_124_128_00258D20(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    const std::uint64_t second = c.r[a2].d[0];
    const std::uint64_t third = c.r[a3].d[0];
    st16(object + 120u, u16(argument(c, 1)));
    cost(c, 6);
    if (second != 0ull) {
        st32(object + 124u, u32(second));
        cost(c, 1);
    }
    if (third != 0ull) {
        st32(object + 128u, u32(third));
        cost(c, 1);
    }
    return return_nothing(c);
}

// FUN_00359380: palabra a2 desde +28 del registro a1 (de 36 bytes) de a0. v1 queda en la direccion del registro.
// Confianza: alta.
bool record_36_word_00359380(Cpu &c) {
    const std::uint32_t record_index = argument(c, 1);
    set32(c.r[v1], argument(c, 0) + record_index * 36u);
    const std::uint32_t address = (argument(c, 2) << 2) + c.r[v1].w[0];
    cost(c, 8);
    return return_word(c, ld32(address + 28u));
}

// FUN_003B1790: 0 si el decimal +32 de a0 es menor que el +44, si no 1. f0 queda en el +44. Confianza: alta.
bool float_32_not_below_44(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    const std::uint32_t current = ld32(object + 32u);
    c.f[0] = ld32(object + 44u);
    fpu_compare(c, fp::key(current) < fp::key(c.f[0]));
    cost(c, 7);
    if (c.fcr31 & kFpuCondition) {
        cost(c, 1);
        return return_unsigned(c, 0u);
    }
    return return_unsigned(c, 1u);
}

// Guarda en +56/+60 la diferencia entre (f12, f13) y la posicion de +16/+20, y (f12, f13) en +32/+36. f0 queda en la
// segunda diferencia. Comun a set_target_position_and_delta_00258240 y menu_object_set_position_and_target_00260180.
void store_target_and_delta(Cpu &c, std::uint32_t object) {
    const std::uint32_t x = c.f[12];
    const std::uint32_t y = c.f[13];
    c.f[0] = fp::ee::sub(c.fcr31, x, ld32(object + 16u));
    st32(object + 56u, c.f[0]);
    c.f[0] = fp::ee::sub(c.fcr31, y, ld32(object + 20u));
    st32(object + 60u, c.f[0]);
    st32(object + 32u, x);
    st32(object + 36u, y);
}

// FUN_00258240: destino (f12, f13) en +32/+36 y su distancia a la posicion +16/+20 en +56/+60. Confianza: alta.
bool set_target_keep_position_00258240(Cpu &c) {
    store_target_and_delta(c, argument(c, 0));
    cost(c, 9);
    return return_nothing(c);
}

// FUN_00260180: como set_target_position_and_delta_00258240, pero antes mueve la posicion +16/+20 a (f12, f13) (la distancia queda en 0).
// Confianza: alta.
bool set_position_and_target_00260180(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    st32(object + 16u, c.f[12]);
    st32(object + 20u, c.f[13]);
    store_target_and_delta(c, object);
    cost(c, 11);
    return return_nothing(c);
}

// FUN_003B1A20: pone +0, +4, +16, +20 y +24 de a0 en 0 y +28 en 1.0, y lo devuelve. v1 queda en 1.0. Confianza: alta.
bool init_header_zero_xyz_one_w_003B1A20(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    set32(c.r[v1], f32(1.0f));
    for (const std::uint32_t offset : {16u, 20u, 24u}) st32(object + offset, 0u);
    st32(object + 28u, f32(1.0f));
    st32(object, 0u);
    st32(object + 4u, 0u);
    cost(c, 9);
    return return_self(c);
}

// FUN_00223550: limpia el byte +0 y pone (0, 0, 0, 1.0) en +16 y en +32, y devuelve a0. v1 queda en 1.0.
// Confianza: alta.
bool color_animation_reset_00223550(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    st8(object, 0u);
    set32(c.r[v1], f32(1.0f));
    for (const std::uint32_t vector : {16u, 32u}) {
        st32(object + vector, 0u);
        st32(object + vector + 4u, 0u);
        st32(object + vector + 8u, 0u);
        st32(object + vector + 12u, f32(1.0f));
    }
    cost(c, 12);
    return return_self(c);
}

// FUN_00261010: convierte a decimal la primera palabra del registro de 12 bytes elegido por el s16 +16 en la tabla de
// +20, y la guarda en +12. v1 queda en la direccion del registro, f0 en el decimal. Confianza: alta.
bool selected_record_to_float_12(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    const std::int32_t index = i16(ld16(object + 16u));
    set32(c.r[v1], ld32(object + 20u) + u32(index) * 12u);
    c.f[0] = fp::cvt_s_w(ld32(c.r[v1].w[0]));
    cost(c, 10);
    st32(object + 12u, c.f[0]);
    return return_nothing(c);
}

// set_or_clear_bit_2_at_byte_4_00260720 (bit 4) y FUN_00260F80 (bit 8): prende el bit del byte a0+4 si a1 no es 0 y lo apaga si es 0. v1 queda
// en el byte nuevo. Confianza: alta.
bool flag_byte_4_set(Cpu &c, std::uint32_t mask) {
    const std::uint32_t address = argument(c, 0) + 4u;
    const bool on = c.r[a1].d[0] != 0ull;
    const std::uint32_t flags = ld8(address);
    c.r[v1].d[0] = on ? (flags | mask) : (flags & (~mask & 255u));
    st8(address, u8(c.r[v1].w[0]));
    cost(c, on ? 8 : 7);
    return return_nothing(c);
}

// FUN_002B7280: si el byte +92 no es 0, copia el decimal +84 a +76. v1 queda en el byte, f0 en el decimal si se copio.
// Confianza: alta.
bool copy_84_to_76_if_flag_92(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    c.r[v1].d[0] = ld8(object + 92u);
    cost(c, 3);
    if (c.r[v1].d[0] != 0ull) {
        c.f[0] = ld32(object + 84u);
        cost(c, 3);
        st32(object + 76u, c.f[0]);
        if (cut_point(c, 0x002B728Cu)) return true;
    }
    cost(c, 4);
    return return_nothing(c);
}

// FUN_00260FD0: busca en la tabla de registros de 12 bytes de a0+20 el que tiene la palabra +8 igual a a1 (s16) y guarda
// su indice como u16 en +16 y 0 en +12. No hay tope: el valor tiene que estar. a1 queda extendido, a2 en el registro
// encontrado, a3 en el indice y v1 en la palabra comparada. Confianza: alta en lo que hace.
bool select_record_by_code_00260FD0(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    lw(c, a2, a0, 20u);
    c.r[a1].d[0] = u64(i64(i16(c.r[a1].w[0])));
    c.r[a3].d[0] = 0ull;
    cost(c, 4);
    for (;;) {
        lw(c, v1, a2, 8u);
        cost(c, 3);
        if (c.r[v1].d[0] == c.r[a1].d[0]) break;
        set32(c.r[a2], c.r[a2].w[0] + 12u);
        cost(c, 3);
        set32(c.r[a3], c.r[a3].w[0] + 1u);
        if (cut_point(c, 0x00260FE0u)) return true;
    }
    st16(object + 16u, u16(c.r[a3].w[0]));
    cost(c, 3);
    st32(object + 12u, 0u);
    return return_nothing(c);
}

// FUN_00395200: resta 1 al byte de a0 sin bajar de 0. a1 queda en el byte restado (& 255), v1 en 255.
// Confianza: alta.
bool decrement_byte_clamped_00395200(Cpu &c) {
    const std::uint32_t address = argument(c, 0);
    set32(c.r[a1], ld8(address) - 1u);
    set32(c.r[v1], 255u);
    st8(address, u8(c.r[a1].w[0]));
    c.r[a1].d[0] &= 255ull;
    cost(c, 7);
    if (c.r[a1].d[0] == 255ull) {
        cost(c, 2);
        st8(address, 0u);
        if (cut_point(c, 0x0039521Cu)) return true;
    }
    cost(c, 4);
    return return_nothing(c);
}

// FUN_00395240: suma 1 al byte de a0 sin pasar de 255. v1 queda en el byte sumado (& 255), o en 255 si se paso.
// Confianza: alta.
bool increment_byte_clamped_00395240(Cpu &c) {
    const std::uint32_t address = argument(c, 0);
    set32(c.r[v1], ld8(address) + 1u);
    st8(address, u8(c.r[v1].w[0]));
    c.r[v1].d[0] &= 255ull;
    cost(c, 6);
    if (c.r[v1].d[0] == 0ull) {
        set32(c.r[v1], 255u);
        cost(c, 3);
        st8(address, 255u);
        if (cut_point(c, 0x00395258u)) return true;
    }
    cost(c, 4);
    return return_nothing(c);
}

// dialogue_get_value_by_type_at_106_0025A140 y get_word_108_112_by_mode_0025A180 (iguales): segun el u16 +106 devuelve la palabra +112 (modo 2), la +108 (modo 1) o 0.
// v1 queda en el ultimo modo comparado. Confianza: alta en lo que hace.
bool word_by_mode_106(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    const std::uint32_t mode = ld16(object + 106u);
    set32(c.r[v1], 2u);
    cost(c, 4);
    std::uint32_t result = 0u;
    if (mode == 2u) {
        result = ld32(object + 112u);
        cost(c, 1);
    } else {
        set32(c.r[v1], 1u);
        cost(c, 5);
        if (mode == 1u) result = ld32(object + 108u);
    }
    cost(c, 2);
    return return_word(c, result);
}

// FUN_003BD5D0: agrega a1 al final de la lista enlazada (siguiente en +68) que empieza en el objeto +60 del objeto
// apuntado por a0+64. a0 queda en el ultimo nodo, v1 en 0. Confianza: alta en lo que hace.
bool append_to_list_68(Cpu &c) {
    lw(c, v1, a0, 64u);
    lw(c, a0, v1, 60u);
    lw(c, v1, a0, 68u);
    cost(c, 5);
    while (c.r[v1].d[0] != 0ull) {
        move(c, a0, v1);
        lw(c, v1, v1, 68u);
        cost(c, 7);
        if (c.r[v1].d[0] != 0ull && cut_point(c, 0x003BD5E4u)) return true;
    }
    cost(c, 2);
    st32(c.r[a0].w[0] + 68u, c.r[a1].w[0]);
    return return_nothing(c);
}

// Si el estado +64 no es 0 ni 3 y la palabra +72 no es 0, pasa el estado a 3 y limpia los u16 +0 y +60. v1 queda en la
// ultima palabra leida. Comun a finish_state_64_only_003BDB10 y finish_state_64_and_store_words_76_84_003BDB50.
void finish_state_64(Cpu &c, std::uint32_t object) {
    lw(c, v1, a0, 64u);
    cost(c, 3);
    if (c.r[v1].d[0] == 0ull) return;
    cost(c, 3);
    if (c.r[v1].d[0] == 3ull) return;
    set32(c.r[v1], ld32(object + 72u));
    cost(c, 3);
    if (c.r[v1].d[0] == 0ull) return;
    st32(object + 64u, 3u);
    st16(object, 0u);
    st16(object + 60u, 0u);
    cost(c, 3);
}

// FUN_003BDB10: ver finish_state_64. Confianza: alta en lo que hace.
bool finish_state_64_only_003BDB10(Cpu &c) {
    finish_state_64(c, argument(c, 0));
    cost(c, 2);
    return return_nothing(c);
}

// FUN_003BDB50: finish_state_64 y despues guarda a1 en +76 y a2 en +84. Confianza: alta en lo que hace.
bool finish_state_64_and_store_003BDB50(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    finish_state_64(c, object);
    st32(object + 76u, argument(c, 1));
    cost(c, 3);
    st32(object + 84u, argument(c, 2));
    return return_nothing(c);
}

// menu_panel_start_offset_animation_00258270, FUN_002612A0 y FUN_002613D0 (iguales): destino (f12, 0) en +32/+36 con su distancia a la posicion
// +16/+20 en +56/+60, f13 en +52, 0 en +48 y el bit 2 del byte +0 prendido. v1 queda en ese byte, f0 en la segunda
// distancia. Confianza: alta en lo que hace.
bool set_target_x_and_value_52(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    const std::uint32_t x = c.f[12];
    const std::uint32_t value = c.f[13];
    st32(object + 56u, fp::ee::sub(c.fcr31, x, ld32(object + 16u)));
    c.f[0] = fp::ee::sub(c.fcr31, 0u, ld32(object + 20u));
    st32(object + 60u, c.f[0]);
    st32(object + 32u, x);
    st32(object + 36u, 0u);
    st32(object + 48u, 0u);
    st32(object + 52u, value);
    c.r[v1].d[0] = ld8(object) | 2u;
    cost(c, 16);
    st8(object, u8(c.r[v1].w[0]));
    return return_nothing(c);
}

// FUN_00261B20: pone a1 en los u16 +690, +770, +850 y +930 de los 3 registros de 320 bytes de a0. a2 queda en el
// ultimo registro, a3 en 3 y v1 en 0. Confianza: alta en lo que hace.
bool fill_three_records_u16_00261B20(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    const auto value = u16(c.r[a1].w[0]);
    c.r[a3].d[0] = 0ull;
    cost(c, 1);
    for (;;) {
        const auto index = u32(i16(c.r[a3].w[0]));
        set32(c.r[a3], c.r[a3].w[0] + 1u);
        set32(c.r[a2], object + index * 320u);
        c.r[v1].d[0] = c.r[a3].sd[0] < 3 ? 1ull : 0ull;
        for (const std::uint32_t offset : {690u, 770u, 850u, 930u}) st16(c.r[a2].w[0] + offset, value);
        cost(c, 13);
        if (c.r[v1].d[0] == 0ull) break;
        if (cut_point(c, 0x00261B24u)) return true;
    }
    cost(c, 2);
    return return_nothing(c);
}

// FUN_001DB240: limpia 324 bytes de a0 (la palabra +320 y luego 10 bloques de 32) y devuelve a0. a1 queda en 80, v1 en
// a0+320. Confianza: alta.
bool clear_324_return_self_001DB240(Cpu &c) {
    st32(argument(c, 0) + 320u, 0u);
    c.r[a1].d[0] = 0ull;
    move(c, v1, a0);
    cost(c, 3);
    for (;;) {
        for (std::uint32_t offset = 0u; offset < 32u; offset += 4u) st32(c.r[v1].w[0] + offset, 0u);
        set32(c.r[a1], c.r[a1].w[0] + 8u);
        c.r[v0].d[0] = c.r[a1].sd[0] < 80 ? 1ull : 0ull;
        cost(c, 12);
        set32(c.r[v1], c.r[v1].w[0] + 32u);
        if (c.r[v0].d[0] == 0ull) break;
        if (cut_point(c, 0x001DB24Cu)) return true;
    }
    cost(c, 2);
    return return_self(c);
}

// FUN_002581D0: prende el bit a1 del mapa de bits de a0 (byte a1 / 8, bit a1 % 8). Con a1 negativo copia la division
// con signo del original. v1 queda en el byte nuevo. Confianza: alta en lo que hace.
bool set_bitmap_bit_002581D0(Cpu &c) {
    const std::uint32_t bitmap = argument(c, 0);
    const std::uint32_t bit_index = c.r[a1].w[0];
    const bool negative = c.r[a1].sd[0] < 0;
    std::uint32_t bit = bit_index & 7u;
    cost(c, 2);
    if (negative) {
        cost(c, 2);
        if (bit != 0u) {
            bit -= 8u;
            cost(c, 1);
        }
    }
    const std::uint32_t mask = (1u << (bit & 31u)) & 255u;
    std::uint32_t byte_index = u32(i32(bit_index) >> 3);
    cost(c, 5);
    if (negative) {
        byte_index = u32(i32(bit_index + 7u) >> 3);
        cost(c, 2);
    }
    const std::uint32_t address = bitmap + byte_index;
    c.r[v1].d[0] = ld8(address) | mask;
    cost(c, 5);
    st8(address, u8(c.r[v1].w[0]));
    return return_nothing(c);
}

// FUN_003C2880: copia la tabla fija de 43 palabras de 0x408140 a la pila (176 bytes) y devuelve la entrada a0. Deja
// la copia en la memoria debajo de sp como el original; a1 y a2 quedan pasado el final de la copia y de la tabla, v1 en 0.
// Confianza: alta en lo que hace.
bool static_table_408140_entry(Cpu &c) {
    set32(c.r[sp], c.r[sp].w[0] - 176u);
    set32(c.r[a2], 0x00408140u);
    set32(c.r[a1], c.r[sp].w[0]);
    set32(c.r[v1], 43u);
    cost(c, 5);
    for (;;) {
        set32(c.r[v0], ld32(c.r[a2].w[0]));
        set32(c.r[v1], c.r[v1].w[0] - 1u);
        st32(c.r[a1].w[0], c.r[v0].w[0]);
        set32(c.r[a2], c.r[a2].w[0] + 4u);
        set32(c.r[a1], c.r[a1].w[0] + 4u);
        cost(c, 7);
        if (c.r[v1].sd[0] <= 0) break;
        if (cut_point(c, 0x003C2894u)) return true;
    }
    const std::uint32_t entry = ld32((argument(c, 0) << 2) + c.r[sp].w[0]);
    cost(c, 5);
    set32(c.r[sp], c.r[sp].w[0] + 176u);
    return return_word(c, entry);
}


// ---- lote pc2-l11 ----

// menu_toggle_or_clear_flag_bit_at_676_0025E9B0 (bit 4), toggle_or_clear_bit_1_at_byte_676_0025EA10 (bit 2): con a1 = 0 apaga el bit del byte a0+676 (con un punto de corte); si no, lo invierte.
// v1 queda con el byte nuevo. Confianza: alta en lo que hace.
bool clear_or_toggle_flag_676(Cpu &c, std::uint32_t mask, std::uint32_t resume) {
    const std::uint32_t flags = argument(c, 0) + 676u;
    cost(c, 2);
    if (c.r[a1].d[0] == 0u) {
        c.r[v1].d[0] = ld8(flags) & (~mask & 0xFFu);
        cost(c, 4);
        st8(flags, u8(c.r[v1].w[0]));
        if (cut_point(c, resume)) return true;
    } else {
        const bool was_set = (ld8(flags) & mask) != 0u;
        cost(c, 5);
        if (was_set) {
            c.r[v1].d[0] = ld8(flags) & (~mask & 0xFFu);
            cost(c, 4);
        } else {
            c.r[v1].d[0] = ld8(flags) | mask;
            cost(c, 3);
        }
        st8(flags, u8(c.r[v1].w[0]));
    }
    cost(c, 4);
    return return_nothing(c);
}

// FUN_00359220: f0 = palabra entera a0+20 / 100.0 y, si es mayor que 0, 0.64 + 0.36 * f0. v0 queda en 100.0 (o 0.64) y v1
// en 0.36 si paso por la cuenta. Confianza: alta en lo que hace.
// MOD-HOOK: curva del volumen de voces en streaming: 0.64 + 0.36 * opcion/100 (opcion en a0+20); con 0 queda mudo.
bool percent_to_64_100_00359220(Cpu &c) {
    constexpr std::uint32_t kHundred = 0x42C80000u, kBase = 0x3F23D70Au, kScale = 0x3EB851ECu;
    li(c, v0, kHundred);
    c.f[0] = fp::ee::div(c.fcr31, fp::cvt_s_w(ld32(argument(c, 0) + 20u)), kHundred);
    fpu_compare(c, fp::key(c.f[0]) <= fp::key(0u));
    cost(c, 11);
    if ((c.fcr31 & kFpuCondition) == 0) {
        li(c, v0, kBase);
        li(c, v1, kScale);
        c.facc = fp::ee::add(c.fcr31, 0u, kBase);
        c.f[0] = fp::ee::madd(c.fcr31, c.facc, kScale, c.f[0]);
        cost(c, 9);
    }
    cost(c, 2);
    return return_nothing(c);
}

// ---- lote 13 (2026-12-14) ----

// FUN_00359280: como percent_to_64_100_00359220: pasa el entero +12 (porcentaje) a decimal y devuelve en f0 0.75 + 0.25 * valor / 100,
// o 0 si el valor no pasa de 0.1. v0 queda en 0.1 y v1 en 0.75. Confianza: alta en lo que hace.
// MOD-HOOK: curva del volumen de musica: 0.75 + 0.25 * opcion/100 (opcion en a0+12); si la opcion no pasa de 0.1 queda 0.
bool percent_to_75_100_00359280(Cpu &c) {
    constexpr std::uint32_t kQuarter = 0x3E800000u;
    constexpr std::uint32_t kHundred = 0x42C80000u;
    constexpr std::uint32_t kTenth = 0x3DCCCCCDu;
    constexpr std::uint32_t kThreeQuarters = 0x3F400000u;
    const std::uint32_t value = fp::cvt_s_w(ld32(argument(c, 0) + 12u));
    li(c, v0, kTenth);
    li(c, v1, kThreeQuarters);
    fpu_compare(c, fp::key(value) <= fp::key(kTenth));
    const std::uint32_t ratio = fp::ee::div(c.fcr31, value, kHundred);
    c.facc = fp::ee::add(c.fcr31, 0u, kThreeQuarters);
    c.f[0] = fp::ee::madd(c.fcr31, c.facc, kQuarter, ratio);
    int cycles = 22;
    if (c.fcr31 & kFpuCondition) {
        c.f[0] = 0u;
        cycles += 1;
    }
    cost(c, cycles);
    return return_nothing(c);
}

// FUN_003AF340: constructor: tabla virtual 0x4CE700 en +76, +44 en 1.0, palabras +0, +8 a +16, +32 a +40 y +48 a +68 en 0
// y bytes +4 y +72 en 0. Devuelve a0; v1 queda en 1.0. Confianza: alta en lo que hace.
bool construct_4ce700(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    st32(object + 76u, 0x004D0000u - 6400u);
    st32(object, 0u);
    st8(object + 4u, 0u);
    for (std::uint32_t at : {8u, 12u, 16u, 32u, 36u, 40u}) st32(object + at, 0u);
    st32(object + 44u, f32(1.0f));
    for (std::uint32_t at : {48u, 52u, 56u, 60u, 64u, 68u}) st32(object + at, 0u);
    st8(object + 72u, 0u);
    li(c, v1, f32(1.0f));
    cost(c, 22);
    return return_self(c);
}

// FUN_0035BF40: constructor con la base en linea: +16 recibe primero la tabla virtual 0x4CE850 (base) y despues 0x4CE760
// (derivada); +0 queda en 4, palabras +4 a +12, +20 a +28, +44 a +60 y +72 en 0, bytes +64 y +65 en 0. Devuelve a0; v1 queda
// en 4. Confianza: alta en lo que hace; el tipo del objeto no se conoce.
bool construct_4ce760(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    st32(object + 16u, 0x004D0000u - 6064u);
    for (std::uint32_t at : {4u, 8u, 12u}) st32(object + at, 0u);
    st32(object + 16u, 0x004D0000u - 6304u);
    for (std::uint32_t at : {20u, 24u, 28u, 44u, 48u, 52u, 56u, 60u}) st32(object + at, 0u);
    st8(object + 64u, 0u);
    st8(object + 65u, 0u);
    st32(object + 72u, 0u);
    st32(object, 4u);
    li(c, v1, 4u);
    cost(c, 25);
    return return_self(c);
}

constexpr std::uint32_t kPointerTable407e40 = 0x00400000u + 32320u;

// La primera vez (byte gp - 28580 en 0) arma la tabla de 6 punteros de 0x407E40 (paso de 8 bytes) con a0 + 0, 56, 115, 241,
// 281 y 324 y marca el byte. Quedan a1 = a0 + 281, v1 = a0 + 324 y v0 = 1 si la armo. Devuelve true si se corto en resume.
static bool fill_pointer_table_407e40(Cpu &c, std::uint32_t resume) {
    const std::uint32_t done_flag = c.r[gp].w[0] - gp_::bandera_tabla_desbloqueos_armada;
    const std::uint32_t base = argument(c, 0);
    cost(c, 3);
    if (ld8(done_flag) != 0u) return false;
    std::uint32_t slot = kPointerTable407e40;
    for (std::uint32_t offset : {0u, 56u, 115u, 241u, 281u, 324u}) {
        st32(slot, base + offset);
        slot += 8u;
    }
    li(c, a1, base + 281u);
    li(c, v1, base + 324u);
    li(c, v0, 1);
    cost(c, 20);
    st8(done_flag, 1u);
    return cut_point(c, resume);
}

// FUN_00395A10: arma la tabla de 0x407E40 si hace falta (fill_pointer_table_407e40) y devuelve 1.
// Confianza: alta en lo que hace; que sean textos o bloques del menu no se sabe.
bool init_pointer_table_407e40(Cpu &c) {
    if (fill_pointer_table_407e40(c, 0x00395A1Cu)) return true;
    cost(c, 4);
    li(c, v0, 1);
    return return_nothing(c);
}

// FUN_00395730: arma la tabla de 0x407E40 si hace falta (fill_pointer_table_407e40) y devuelve su direccion.
// Confianza: alta en lo que hace.
bool pointer_table_407e40(Cpu &c) {
    if (fill_pointer_table_407e40(c, 0x0039573Cu)) return true;
    cost(c, 5);
    li(c, v0, kPointerTable407e40);
    return return_nothing(c);
}

// FUN_003591B0: factor segun el entero [a0]: 3 -> 1.0, 2 -> 0.8, 1 -> 0.5 y cualquier otro -> 0.2. Lo devuelve en v0 y f0.
// Confianza: alta en lo que hace.
bool level_factor_003591B0(Cpu &c) {
    li(c, v1, ld32(argument(c, 0)));
    const std::int32_t level = i32(c.r[v1].w[0]);
    std::uint32_t factor = 0x3E4CCCCDu;
    std::int32_t cycles = 17;
    if (level == 3) {
        factor = 0x3F800000u;
        cycles = 8;
    } else if (level == 2) {
        factor = 0x3F4CCCCDu;
        cycles = 14;
    } else if (level == 1) {
        factor = 0x3F000000u;
        cycles = 16;
    }
    li(c, v0, factor);
    c.f[0] = factor;
    cost(c, cycles);
    return return_nothing(c);
}

// FUN_003592E0: factor a partir del entero [a0 + 16] tomado como porcentaje: f0 = p / 100 y, si p > 0, 0.05 + 0.95 * f0; el
// resultado se limita a 1.0. Quedan v0 = 1.0 y, si p > 0, v1 = 0.95. Confianza: alta en lo que hace.
// MOD-HOOK: curva del volumen de efectos de banco: 0.05 + 0.95 * opcion/100 (opcion en a0+16), tope 1.0; con 0 queda mudo.
bool percent_factor_3592e0(Cpu &c) {
    constexpr std::uint32_t kHundred = 0x42C80000u;
    constexpr std::uint32_t kZero = 0u;
    constexpr std::uint32_t kFloor = 0x3D4CCCCDu;
    constexpr std::uint32_t kSlope = 0x3F733333u;
    constexpr std::uint32_t kOne = 0x3F800000u;
    const std::uint32_t percent = fp::cvt_s_w(ld32(argument(c, 0) + 16u));
    c.f[0] = fp::ee::div(c.fcr31, percent, kHundred);
    fpu_compare(c, fp::key(percent) <= fp::key(kZero));
    cost(c, 11);
    if ((c.fcr31 & kFpuCondition) == 0u) {
        li(c, v1, kSlope);
        c.facc = fp::ee::add(c.fcr31, kZero, kFloor);
        c.f[0] = fp::ee::madd(c.fcr31, c.facc, kSlope, c.f[0]);
        cost(c, 9);
    }
    li(c, v0, kOne);
    fpu_compare(c, fp::key(c.f[0]) <= fp::key(kOne));
    cost(c, 6);
    if ((c.fcr31 & kFpuCondition) == 0u) {
        c.f[0] = kOne;
        cost(c, 1);
    }
    cost(c, 2);
    return return_nothing(c);
}

// FUN_0025AC20: saca el enlace a0 + 60 = {dueno, siguiente +64} de la lista de su dueno (cabeza en dueno + 8, siguiente
// en +4 de cada enlace): le pone [a0 + 64] al enlace que lo apuntaba y deja en cero +64 y +60. Registros de trabajo
// como el original. Confianza: alta en lo que hace.
bool unlink_entry_0025AC20(Cpu &c) {
    lw(c, v1, a0, 60);
    cost(c, 3);
    if (c.r[v1].d[0] != 0u) {
        lw(c, a1, v1, 8);
        li(c, a2, c.r[v1].w[0] + 8u);
        li(c, v1, c.r[a0].w[0] + nodo_de_lista_con_duenio::lista_duenia);
        cost(c, 5);
        if (c.r[a1].d[0] == c.r[v1].d[0]) {
            lw(c, v1, a0, 64);
            st32(c.r[a2].w[0], c.r[v1].w[0]);
            st32(c.r[a0].w[0] + nodo_de_lista_con_duenio::siguiente_enlace, 0u);
            st32(c.r[a0].w[0] + nodo_de_lista_con_duenio::lista_duenia, 0u);
            cost(c, 3 + 2 + 3);
            return return_nothing(c);
        }
        li(c, a2, c.r[a1].w[0] + 4u);
        lw(c, a1, a1, 4);
        cost(c, 4);
        if (c.r[a1].d[0] == c.r[v1].d[0]) {
            cost(c, 1);
        } else {
            for (;;) {
                li(c, a2, c.r[a1].w[0] + 4u);
                lw(c, a1, a1, 4);
                cost(c, 7);
                if (c.r[a1].d[0] == c.r[v1].d[0]) break;
                if (cut_point(c, 0x0025AC50u)) return true;
            }
            cost(c, 2);
        }
        lw(c, v1, a0, 64);
        st32(c.r[a2].w[0], c.r[v1].w[0]);
        cost(c, 1);
    }
    st32(c.r[a0].w[0] + 64u, 0u);
    st32(c.r[a0].w[0] + 60u, 0u);
    cost(c, 3);
    return return_nothing(c);
}

// FUN_003593A0: recorre dos entradas de 36 bytes desde a0 y a la elegida por a1 (s16; -1 = las dos) le carga los
// valores fijos 1, 2, 4, 7, 3, 0, 5, 0, 1 en +28..+60. Registros de trabajo como el original. Confianza: alta en lo que hace.
bool reset_entries_003593A0(Cpu &c) {
    c.r[t4].sd[0] = i16(c.r[a1].w[0] & 0xFFFFu);
    c.r[t5].d[0] = 0u;
    li(c, t1, 4u);
    li(c, t0, 2u);
    li(c, a3, 1u);
    li(c, a2, 7u);
    li(c, a1, 3u);
    li(c, v1, 5u);
    li(c, t3, 0xFFFFFFFFu);
    cost(c, 10);
    for (;;) {
        cost(c, 2);
        bool selected = c.r[t4].d[0] == c.r[t3].d[0];
        if (!selected) {
            cost(c, 2);
            selected = c.r[t5].d[0] == c.r[t4].d[0];
        }
        if (selected) {
            const std::uint32_t entry = c.r[a0].w[0];
            const std::uint32_t values[9] = {1u, 2u, 4u, 7u, 3u, 0u, 5u, 0u, 1u};
            for (std::uint32_t i = 0u; i < 9u; ++i) st32(entry + 28u + 4u * i, values[i]);
            cost(c, 10);
            if (cut_point(c, 0x003593D8u)) return true;
        }
        li(c, t5, c.r[t5].w[0] + 1u);
        c.r[t2].d[0] = c.r[t5].sd[0] < 2 ? 1u : 0u;
        li(c, a0, c.r[a0].w[0] + 36u);
        cost(c, 5);
        if (c.r[t2].d[0] == 0u) break;
        if (cut_point(c, 0x003593C8u)) return true;
    }
    cost(c, 2 + 2);
    return return_nothing(c);
}

// FUN_0025D480: busca en la tabla [a0 + 16 + 4 * a1] (cuenta en +0, grupos de 12 bytes desde +8 con puntero en +4) una
// entrada de tipo 5. Cada grupo apunta a {cuenta, entradas {tipo, n, n palabras}}. Devuelve 1 si la encuentra y 0 si no.
// Registros de trabajo como el original. Confianza: alta en lo que hace.
bool has_entry_type_5_0025D480(Cpu &c) {
    li(c, v0, (c.r[a1].w[0] << 2) + c.r[a0].w[0]);
    c.r[t2].d[0] = 0u;
    lw(c, v0, v0, 16);
    lw(c, a2, v0, 0);
    c.r[at].d[0] = c.r[a2].sd[0] > 0 ? 1u : 0u;
    li(c, a3, c.r[v0].w[0] + 8u);
    cost(c, 8);
    if (c.r[at].d[0] != 0u) {
        li(c, a0, 5u);
        cost(c, 1);
        for (;;) {
            lw(c, v0, a3, 4);
            c.r[t0].d[0] = 0u;
            lw(c, a1, v0, 0);
            c.r[at].d[0] = c.r[a1].sd[0] > 0 ? 1u : 0u;
            li(c, t1, c.r[v0].w[0] + 4u);
            cost(c, 6);
            if (c.r[at].d[0] != 0u) {
                cost(c, 1);
                for (;;) {
                    lw(c, v0, t1, 0);
                    cost(c, 3);
                    if (c.r[v0].d[0] == c.r[a0].d[0]) {
                        li(c, v0, 1u);
                        cost(c, 2 + 2);
                        return return_nothing(c);
                    }
                    lw(c, v1, t1, 4);
                    li(c, t0, c.r[t0].w[0] + 1u);
                    c.r[v0].d[0] = c.r[t0].sd[0] < c.r[a1].sd[0] ? 1u : 0u;
                    li(c, v1, (c.r[v1].w[0] + 2u) << 2);
                    cost(c, 7);
                    const bool more_entries = c.r[v0].d[0] != 0u;
                    li(c, t1, c.r[t1].w[0] + c.r[v1].w[0]);
                    if (!more_entries) break;
                    if (cut_point(c, 0x0025D4C0u)) return true;
                }
            }
            li(c, t2, c.r[t2].w[0] + 1u);
            c.r[v0].d[0] = c.r[t2].sd[0] < c.r[a2].sd[0] ? 1u : 0u;
            cost(c, 4);
            const bool more_groups = c.r[v0].d[0] != 0u;
            li(c, a3, c.r[a3].w[0] + 12u);
            if (!more_groups) break;
            if (cut_point(c, 0x0025D4A4u)) return true;
        }
    }
    c.r[v0].d[0] = 0u;
    cost(c, 1 + 2);
    return return_nothing(c);
}
}  // namespace clean
