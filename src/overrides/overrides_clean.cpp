// Funciones del juego reescritas a mano en C++ legible: variables con nombre, campos de docs/re/STRUCTS.json, sin goto ni
// registros de trabajo salvo los que el contrato exige. Rama feat/vu1-harness, por lotes desde el 2026-12-13 (F-0188).
//
// NO se compila solo: overrides.cpp lo incluye dentro de su espacio de nombres anonimo (usa reg, li, leave, Float, word...).
// Cada modulo tiene su archivo en game/<modulo>/<modulo>_clean.cpp, dentro del espacio de nombres `clean` (asi no choca con
// los nombres de las automaticas de la misma direccion, que siguen en overrides_auto.inc como respaldo sin usar).
//
// Contrato (el de las "hoja"/"coro" automaticas, modo contrato de tools/re/override_check.py): quien llama ve lo mismo que con el
// original: memoria, v0, v1, f0, s0-s7, gp, sp, fp, ra, f20-f31, hi, lo, sa, fcr31 y el presupuesto de ciclos. Los registros
// de trabajo (at, a0-a3, t0-t9) pueden quedar distintos. Las que tienen un salto hacia atras usan cut_point: si el hilo cambia
// ahi, se sigue desde el original. Las funciones con llamadas son corrutinas (game/graphics_vu/graphics_vu_tasks.cpp).
// Verificacion de cada lote: python tools/re/clean_check.py (comparador en modo contrato) y las puertas 450/450 y 150/150.

namespace clean {

// Lo que cuesta en ciclos el original: el presupuesto del hilo tiene que quedar igual (lo comparan las puertas).
void cost(Cpu &c, int cycles) { c.budget -= cycles; }
// Argumento entero n (a0, a1, ...), como palabra de 32 bits.
std::uint32_t argument(const Cpu &c, int n) { return c.r[a0 + n].w[0]; }
// Primer argumento decimal (f12).
Float float_argument(const Cpu &c) { return Float{c.f[12]}; }
// Suma de decimales del EE (no la de la PC).
Float add(Cpu &c, Float x, Float y) { return Float{fp::ee::add(c.fcr31, x.bits, y.bits)}; }
// Valores de retorno en v0 como los deja el procesador: una palabra cargada con signo extendido; un valor sin signo (carga de
// 8 o 16 bits, comparacion) tal cual. Los decimales van en f0.
bool return_word(Cpu &c, std::uint32_t value) {
    li(c, v0, value);
    return leave(c);
}
bool return_unsigned(Cpu &c, std::uint64_t value) {
    c.r[v0].d[0] = value;
    return leave(c);
}
bool return_float(Cpu &c, Float value) {
    c.f[0] = value.bits;
    return leave(c);
}
bool return_nothing(Cpu &c) { return leave(c); }
// Devuelve a0 tal cual (los 64 bits): asi terminan los constructores y los inicializadores.
bool return_self(Cpu &c) { return return_unsigned(c, c.r[a0].d[0]); }
// El combate en curso: puntero global en gp-28968 (la traduccion lo lee asi en las funciones de combate).
std::uint32_t current_combat(const Cpu &c) { return ld32(reg(c, gp) - gp_::puntero_combate); }

// Accesores de dos instrucciones (lote 3): muchos metodos del juego solo leen o escriben un campo de a0. El desplazamiento va
// como parametro; el nombre del campo, en el comentario del case cuando se sabe.
bool empty_method(Cpu &c) {  // jr ra con un nop: metodo vacio de una tabla virtual
    cost(c, 2);
    return return_nothing(c);
}
bool return_constant(Cpu &c, std::uint32_t value) {
    cost(c, 2);
    return return_word(c, value);
}
bool get_word(Cpu &c, std::uint32_t offset) {
    const std::uint32_t object = argument(c, 0);
    cost(c, 2);
    return return_word(c, ld32(object + offset));
}
bool get_u16(Cpu &c, std::uint32_t offset) {
    const std::uint32_t object = argument(c, 0);
    cost(c, 2);
    return return_unsigned(c, ld16(object + offset));
}
bool set_word(Cpu &c, std::uint32_t offset) {
    st32(argument(c, 0) + offset, argument(c, 1));
    cost(c, 2);
    return return_nothing(c);
}
bool set_u16(Cpu &c, std::uint32_t offset) {
    st16(argument(c, 0) + offset, u16(argument(c, 1)));
    cost(c, 2);
    return return_nothing(c);
}
bool set_float(Cpu &c, std::uint32_t offset) {
    st32(argument(c, 0) + offset, float_argument(c).bits);
    cost(c, 2);
    return return_nothing(c);
}

bool return_second_minus_8(Cpu &c) {
    const std::uint32_t second = argument(c, 1);
    cost(c, 2);
    return return_word(c, second - 8u);
}
bool clear_two_words_8_12(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    st32(object + 12u, 0u);
    st32(object + 8u, 0u);
    cost(c, 3);
    return return_nothing(c);
}
bool clear_two_words_0_4(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    st32(object + 4u, 0u);
    st32(object, 0u);
    cost(c, 3);
    return return_nothing(c);
}
bool set_two_words_0_4(Cpu &c) {  // [a0] = a1, [a0+4] = a2
    const std::uint32_t object = argument(c, 0);
    st32(object + 4u, argument(c, 2));
    st32(object, argument(c, 1));
    cost(c, 3);
    return return_nothing(c);
}
bool clear_globals_004EE02C(Cpu &c) {  // media palabra en gp-29124 y palabra en gp-29120
    st16(reg(c, gp) - gp_::contador_usos_recurso_texto, 0u);
    st32(reg(c, gp) - gp_::puntero_texturas_ventana_texto, 0u);
    cost(c, 3);
    return return_nothing(c);
}
bool set_byte_word_224(Cpu &c) {  // [a0+224] = a1 & 255 (deja el valor en v1)
    const std::uint32_t object = argument(c, 0);
    const std::uint32_t value = argument(c, 1) & 255u;
    li(c, v1, value);
    st32(object + 224u, value);
    cost(c, 3);
    return return_nothing(c);
}
bool get_global_004068B8(Cpu &c) {  // deja 0x00400000 en v1
    li(c, v1, 0x00400000u);
    cost(c, 3);
    return return_word(c, ld32(0x004068B8u));
}
bool get_global_gp_28652(Cpu &c) {
    cost(c, 2);
    return return_word(c, ld32(reg(c, gp) - gp_::puntero_raiz_nodos_corrutina));
}
bool is_equal_14072(Cpu &c) {  // a1 == 14072, comparando los 64 bits
    const std::uint64_t value = c.r[a1].d[0];
    cost(c, 3);
    return return_unsigned(c, (value ^ 14072u) == 0 ? 1u : 0u);
}
bool add_to_self(Cpu &c, std::uint32_t amount) {
    const std::uint32_t object = argument(c, 0);
    cost(c, 2);
    return return_word(c, object + amount);
}
bool clear_three_words_0_4_8(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    st32(object, 0u);
    st32(object + 4u, 0u);
    st32(object + 8u, 0u);
    cost(c, 4);
    return return_nothing(c);
}
bool copy_field_16_to_96_after_set_128(Cpu &c) {  // [a0+128] = a1; v1 = [a1+16]; [a0+96] = v1
    const std::uint32_t object = argument(c, 0);
    const std::uint32_t source = argument(c, 1);
    st32(object + 128u, source);
    const std::uint32_t value = ld32(source + 16u);
    li(c, v1, value);
    st32(object + 96u, value);
    cost(c, 4);
    return return_nothing(c);
}
bool get_through_pointer(Cpu &c, std::uint32_t first, std::uint32_t second) {  // v1 = [a0+first]; v0 = [v1+second]
    const std::uint32_t pointer = ld32(argument(c, 0) + first);
    li(c, v1, pointer);
    cost(c, 3);
    return return_word(c, ld32(pointer + second));
}
bool set_through_pointer(Cpu &c, std::uint32_t first, std::uint32_t second) {  // v0 = [a0+first]; [v0+second] = a1
    const std::uint32_t pointer = ld32(argument(c, 0) + first);
    li(c, v0, pointer);
    st32(pointer + second, argument(c, 1));
    cost(c, 3);
    return return_nothing(c);
}
bool set_global_word(Cpu &c, std::uint32_t address) {  // lui v0, 0x40; [address] = a0
    li(c, v0, 0x00400000u);
    st32(address, argument(c, 0));
    cost(c, 3);
    return return_nothing(c);
}
bool get_global_word(Cpu &c, std::uint32_t address) {  // lui v1, 0x40; v0 = [address]
    li(c, v1, 0x00400000u);
    cost(c, 3);
    return return_word(c, ld32(address));
}
bool set_pair_words(Cpu &c, std::uint32_t first_offset, std::uint32_t second_offset) {  // [a0+second] = a2; [a0+first] = a1
    const std::uint32_t object = argument(c, 0);
    st32(object + second_offset, argument(c, 2));
    st32(object + first_offset, argument(c, 1));
    cost(c, 3);
    return return_nothing(c);
}
bool return_address(Cpu &c, std::uint32_t address) {
    cost(c, 3);
    return return_word(c, address);
}
bool is_word_zero(Cpu &c) {
    const std::uint32_t value = ld32(argument(c, 0));
    cost(c, 3);
    return return_unsigned(c, value == 0u ? 1u : 0u);
}
bool is_word_not_zero(Cpu &c) {
    const std::uint32_t value = ld32(argument(c, 0));
    cost(c, 3);
    return return_unsigned(c, value != 0u ? 1u : 0u);
}
bool is_at_least_6175(Cpu &c) {
    const bool below = i64(c.r[a0].d[0]) < 6175;
    cost(c, 3);
    return return_unsigned(c, below ? 0u : 1u);
}
bool return_35_unless_zero(Cpu &c) {
    const std::uint64_t value = c.r[a0].d[0];
    cost(c, 3);
    return return_unsigned(c, value == 0 ? 0u : 35u);
}
bool get_global_double_00407068(Cpu &c) {
    li(c, v1, 0x00400000u);
    cost(c, 3);
    return return_unsigned(c, ld64(0x00407068u));
}
bool set_global_double_00407068(Cpu &c) {
    li(c, v0, 0x00400000u);
    st64(0x00407068u, c.r[a0].d[0]);
    cost(c, 3);
    return return_nothing(c);
}
bool set_two_bytes_36_37(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    st8(object + 36u, u8(argument(c, 1)));
    st8(object + 37u, u8(argument(c, 2)));
    cost(c, 3);
    return return_nothing(c);
}
bool get_field_36_then_16(Cpu &c) {
    const std::uint32_t pointer = ld32(argument(c, 0) + 36u);
    cost(c, 3);
    return return_word(c, ld32(pointer + 16u));
}
bool set_byte_one_at_4(Cpu &c) {
    li(c, v1, 1u);
    st8(argument(c, 0) + 4u, 1u);
    cost(c, 3);
    return return_nothing(c);
}
bool set_word_4_return_value(Cpu &c) {
    st32(argument(c, 0) + 4u, argument(c, 1));
    cost(c, 3);
    return return_unsigned(c, c.r[a1].d[0]);
}
bool set_global_004068B8_return_zero(Cpu &c) {  // lui v1, 0x40; v0 = 0; [0x4068B8] = a0
    li(c, v1, 0x00400000u);
    st32(0x004068B8u, argument(c, 0));
    cost(c, 4);
    return return_word(c, 0u);
}
bool clear_words_0_12_144(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    st32(object + 144u, 0u);
    st32(object, 0u);
    st32(object + 12u, 0u);
    cost(c, 4);
    return return_nothing(c);
}
bool clear_words_508_512(Cpu &c) {  // a0 += 508; [a0+4] = 0; [a0] = 0
    const std::uint32_t object = argument(c, 0) + 508u;
    li(c, a0, object);
    st32(object + 4u, 0u);
    st32(object, 0u);
    cost(c, 4);
    return return_nothing(c);
}
bool set_pointer_field_124_one(Cpu &c) {  // v1 = [a0+8120]; v0 = 1; [v1+124] = v0
    const std::uint32_t pointer = ld32(argument(c, 0) + 8120u);
    li(c, v1, pointer);
    st32(pointer + 124u, 1u);
    cost(c, 4);
    return return_word(c, 1u);
}
bool pointer_field_4264_nonzero(Cpu &c) {
    const std::uint32_t pointer = ld32(argument(c, 0) + 8120u);
    li(c, v1, pointer);
    const std::uint32_t value = ld32(pointer + 4264u);
    cost(c, 4);
    return return_unsigned(c, value != 0u ? 1u : 0u);
}
bool set_word_76_return_zero(Cpu &c, std::uint32_t value) {  // v1 = value; v0 = 0; [a0+76] = v1
    li(c, v1, value);
    st32(argument(c, 0) + 76u, value);
    cost(c, 4);
    return return_word(c, 0u);
}
bool clear_three_doublewords(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    st64(object + 16u, 0u);
    st64(object, 0u);
    st64(object + 8u, 0u);
    cost(c, 4);
    return return_nothing(c);
}
bool get_indexed_word(Cpu &c, std::uint32_t offset) {  // a1 = a1*4 + a0; v0 = [a1+offset]
    const std::uint32_t address = argument(c, 1) * 4u + argument(c, 0);
    li(c, a1, address);
    cost(c, 4);
    return return_word(c, ld32(address + offset));
}
bool clear_two_set_8(Cpu &c) {  // [a0] = 0; [a0+8] = a1; [a0+4] = 0
    const std::uint32_t object = argument(c, 0);
    st32(object, 0u);
    st32(object + 8u, argument(c, 1));
    st32(object + 4u, 0u);
    cost(c, 4);
    return return_nothing(c);
}
bool set_indexed_word_3368(Cpu &c) {  // a0 += a2*4; [a0+3368] = a1
    const std::uint32_t address = argument(c, 0) + argument(c, 2) * 4u;
    li(c, a2, argument(c, 2) * 4u);
    li(c, a0, address);
    st32(address + 3368u, argument(c, 1));
    cost(c, 4);
    return return_nothing(c);
}
bool clear_words_8_0_4(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    st32(object + 8u, 0u);
    st32(object, 0u);
    st32(object + 4u, 0u);
    cost(c, 4);
    return return_nothing(c);
}
bool set_words_8_0_clear_4(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    st32(object + 8u, argument(c, 2));
    st32(object, argument(c, 1));
    st32(object + 4u, 0u);
    cost(c, 4);
    return return_nothing(c);
}
bool set_pair_at_96(Cpu &c) {  // a0 += 96; [a0+4] = a2; [a0] = a1
    const std::uint32_t object = argument(c, 0) + 96u;
    li(c, a0, object);
    st32(object + 4u, argument(c, 2));
    st32(object, argument(c, 1));
    cost(c, 4);
    return return_nothing(c);
}
bool or_into_word_140(Cpu &c) {  // v1 = [a0+140] | a1; [a0+140] = v1
    const std::uint32_t object = argument(c, 0);
    const std::uint64_t value = u64(i64(i32(ld32(object + 140u)))) | c.r[a1].d[0];
    c.r[v1].d[0] = value;
    st32(object + 140u, u32(value));
    cost(c, 4);
    return return_nothing(c);
}
bool invert_word_16(Cpu &c) {  // v1 = ~[a0+16]; [a0+16] = v1
    const std::uint32_t object = argument(c, 0);
    const std::uint32_t value = ~ld32(object + 16u);
    li(c, v1, value);
    st32(object + 16u, value);
    cost(c, 4);
    return return_nothing(c);
}
bool store_sign_extended_80(Cpu &c) {  // v1 = (int32)a1; [a0+80] = v1 (64 bits)
    const std::uint64_t value = u64(i64(i32(argument(c, 1))));
    c.r[v1].d[0] = value;
    st64(argument(c, 0) + 80u, value);
    cost(c, 4);
    return return_nothing(c);
}
bool set_flag_through_field_256(Cpu &c) {  // a0 = [a0+256]; v1 = 1; [a0+8] = 0 (byte); [a0] = v1
    const std::uint32_t object = ld32(argument(c, 0) + 256u);
    li(c, a0, object);
    li(c, v1, 1u);
    st8(object + 8u, 0u);
    st32(object, 1u);
    cost(c, 5);
    return return_nothing(c);
}
bool increment_pointer_field_32(Cpu &c) {  // v1 = [a0+8052]; v0 = [v1+32] + 1; [v1+32] = v0
    const std::uint32_t pointer = ld32(argument(c, 0) + 8052u);
    li(c, v1, pointer);
    const std::uint32_t value = ld32(pointer + 32u) + 1u;
    st32(pointer + 32u, value);
    cost(c, 5);
    return return_word(c, value);
}
bool copy_flag_to_a1(Cpu &c) {  // v0 = [a0]; v1 = v0 ^ 1; v0 = (v1 != 0) ? 0 : v0; [a1] = v0
    const std::uint32_t value = ld32(argument(c, 0));
    li(c, v1, value ^ 1u);
    const std::uint32_t result = (value ^ 1u) != 0u ? 0u : value;
    st32(argument(c, 1), result);
    cost(c, 5);
    return return_word(c, result);
}
bool copy_two_doublewords(Cpu &c, std::uint32_t first, std::uint32_t second) {
    const std::uint32_t destination = argument(c, 0);
    const std::uint32_t source = argument(c, 1);
    const std::uint64_t low = ld64(source);
    st64(destination + first, low);
    const std::uint64_t high = ld64(source + 8u);
    st64(destination + second, high);
    c.r[v0].d[0] = low;
    c.r[v1].d[0] = high;
    cost(c, 5);
    return return_nothing(c);
}
bool set_four_words_0_4_8_12(Cpu &c) {  // [a0+12] = t0; [a0] = a1; [a0+4] = a2; [a0+8] = a3
    const std::uint32_t object = argument(c, 0);
    st32(object + 12u, u32(c.r[t0].d[0]));
    st32(object, argument(c, 1));
    st32(object + 4u, argument(c, 2));
    st32(object + 8u, argument(c, 3));
    cost(c, 5);
    return return_nothing(c);
}
bool clear_four_words(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    st32(object + 12u, 0u);
    st32(object, 0u);
    st32(object + 4u, 0u);
    st32(object + 8u, 0u);
    cost(c, 5);
    return return_nothing(c);
}
bool set_one_and_two_words(Cpu &c) {  // v0 = 1; [a0+8] = a2; [a0] = 1; [a0+4] = a1
    const std::uint32_t object = argument(c, 0);
    st32(object + 8u, argument(c, 2));
    st32(object, 1u);
    st32(object + 4u, argument(c, 1));
    cost(c, 5);
    return return_word(c, 1u);
}
bool set_three_bytes_at_20(Cpu &c) {  // a0 += 20; [a0+2] = a3; [a0] = a1; [a0+1] = a2
    const std::uint32_t object = argument(c, 0) + 20u;
    li(c, a0, object);
    st8(object + 2u, u8(argument(c, 3)));
    st8(object, u8(argument(c, 1)));
    st8(object + 1u, u8(argument(c, 2)));
    cost(c, 5);
    return return_nothing(c);
}
bool set_globals_406A10(Cpu &c) {  // v0 = 0x406A10; [0x406A14] = a1; [0x406A10] = a0
    st32(0x00406A14u, argument(c, 1));
    st32(0x00406A10u, argument(c, 0));
    cost(c, 5);
    return return_word(c, 0x00406A10u);
}
bool set_two_globals_2048(Cpu &c) {  // v1 = 2048; [gp-28640] = v1; [gp-28636] = v1
    li(c, v1, 2048u);
    st32(reg(c, gp) - 28640u, 2048u);
    st32(reg(c, gp) - 28636u, 2048u);
    cost(c, 4);
    return return_nothing(c);
}
bool clear_five_words(Cpu &c, std::uint32_t first) {  // [a0+first] = 0; [a0], [a0+4], [a0+8], [a0+12] = 0
    const std::uint32_t object = argument(c, 0);
    st32(object + first, 0u);
    st32(object, 0u);
    st32(object + 4u, 0u);
    st32(object + 8u, 0u);
    st32(object + 12u, 0u);
    cost(c, 6);
    return return_nothing(c);
}
bool copy_two_words_172_168(Cpu &c) {  // a0 += 2564; v0 = [a0+172]; [a3] = v0; v1 = [a0+168]; [a2] = v1
    const std::uint32_t object = argument(c, 0) + 2564u;
    li(c, a0, object);
    const std::uint32_t first = ld32(object + 172u);
    li(c, v0, first);
    st32(argument(c, 3), first);
    const std::uint32_t second = ld32(object + 168u);
    li(c, v1, second);
    st32(argument(c, 2), second);
    cost(c, 6);
    return return_nothing(c);
}
bool decrement_counter_4276(Cpu &c) {  // v1 = [a0+8120] + 4264; v0 = [v1+12] - 1; [v1+12] = v0
    const std::uint32_t pointer = ld32(argument(c, 0) + 8120u) + 4264u;
    li(c, v1, pointer);
    const std::uint32_t value = ld32(pointer + 12u) - 1u;
    st32(pointer + 12u, value);
    cost(c, 6);
    return return_word(c, value);
}
bool set_slot_word(Cpu &c, std::uint32_t offset) {  // v0 = a1*68; a0 += v0; [a0+offset] = a2
    const std::uint32_t scaled = argument(c, 1) * 68u;
    const std::uint32_t object = argument(c, 0) + scaled;
    li(c, a0, object);
    st32(object + offset, argument(c, 2));
    cost(c, 6);
    return return_word(c, scaled);
}
bool get_slot_word(Cpu &c, std::uint32_t offset) {  // v0 = a1*68; a0 += v0; v0 = [a0+offset]
    const std::uint32_t object = argument(c, 0) + argument(c, 1) * 68u;
    li(c, a0, object);
    cost(c, 6);
    return return_word(c, ld32(object + offset));
}
bool combine_words_16_shifted_12(Cpu &c) {  // v1 = [a0+16] << 8; v0 = v1 | [a0+12]
    const std::uint32_t object = argument(c, 0);
    const std::uint32_t high = ld32(object + 16u) << 8;
    const std::uint32_t low = ld32(object + 12u);
    li(c, v1, high);
    const std::uint64_t value = u64(i64(i32(high))) |
                                u64(i64(i32(low)));
    cost(c, 5);
    return return_unsigned(c, value);
}
bool increment_doubleword_16(Cpu &c) {  // v1 = [a0+16] + 1 (64 bits); v0 = 0; [a0+16] = v1
    const std::uint32_t object = argument(c, 0);
    const std::uint64_t value = ld64(object + 16u) + 1u;
    c.r[v1].d[0] = value;
    st64(object + 16u, value);
    cost(c, 5);
    return return_word(c, 0u);
}
bool set_592_copy_field_to_640_0032E730(Cpu &c) {  // [a0+592] = a1; v1 = [[a0+592]+16]; [a0+640] = v1
    const std::uint32_t object = argument(c, 0);
    const std::uint32_t source = argument(c, 1);
    st32(object + 592u, source);
    const std::uint32_t value = ld32(source + 16u);
    li(c, v1, value);
    st32(object + 640u, value);
    cost(c, 5);
    return return_nothing(c);
}
bool clear_four_words_byte_16(Cpu &c) {  // [a0..a0+12] = 0; [a0+16] = 0 (byte); v0 = a0
    const std::uint32_t object = argument(c, 0);
    st32(object, 0u);
    st32(object + 4u, 0u);
    st32(object + 8u, 0u);
    st32(object + 12u, 0u);
    st8(object + 16u, 0u);
    cost(c, 7);
    move(c, v0, a0);
    return return_nothing(c);
}
bool init_vector_zero_zero_zero_one(Cpu &c) {  // [a0] = [a0+4] = [a0+8] = 0; [a0+12] = 1.0f; v1 = 1.0f; v0 = a0
    const std::uint32_t object = argument(c, 0);
    st32(object, 0u);
    st32(object + 4u, 0u);
    st32(object + 8u, 0u);
    st32(object + 12u, f32(1.0f));
    li(c, v1, f32(1.0f));
    cost(c, 7);
    move(c, v0, a0);
    return return_nothing(c);
}
bool index_table_entry_272_0014F060(Cpu &c) {  // v1 = (a1 & 0xFFFF) * 272; v0 = [a0+868] + v1
    const std::uint32_t scaled = (argument(c, 1) & 0xFFFFu) * 272u;
    li(c, v1, scaled);
    cost(c, 7);
    return return_word(c, ld32(argument(c, 0) + 868u) + scaled);
}
bool clear_five_words_4_60(Cpu &c) {  // [a0+4] = [a0+60] = [a0+64] = [a0+68] = [a0+72] = 0
    const std::uint32_t object = argument(c, 0);
    st32(object + 4u, 0u);
    st32(object + 60u, 0u);
    st32(object + 64u, 0u);
    st32(object + 68u, 0u);
    st32(object + 72u, 0u);
    cost(c, 6);
    return return_nothing(c);
}
bool extract_field_53(Cpu &c, std::uint32_t offset) {  // v0 = ((doubleword [a0+offset] << 6) >> 53)
    const std::uint64_t value = (ld64(argument(c, 0) + offset) << 6) >> 53;
    cost(c, 6);
    return return_unsigned(c, value);
}
bool clear_four_halfwords(Cpu &c) {  // [a0], [a0+2], [a0+4], [a0+6] = 0 (halfwords); v0 = a0
    const std::uint32_t object = argument(c, 0);
    st16(object, 0u);
    st16(object + 2u, 0u);
    st16(object + 4u, 0u);
    st16(object + 6u, 0u);
    cost(c, 6);
    move(c, v0, a0);
    return return_nothing(c);
}
bool or_signed_into_doubleword_32(Cpu &c) {  // v1 = [a0+32] | sign-extended a1; [a0+32] = v1
    const std::uint32_t object = argument(c, 0);
    const std::uint64_t extended = u64(i64(i32(argument(c, 1))));
    const std::uint64_t value = ld64(object + 32u) | extended;
    c.r[v1].d[0] = value;
    st64(object + 32u, value);
    cost(c, 6);
    return return_nothing(c);
}
bool add_112_unless_null(Cpu &c) {  // v0 = a0 ? a0 + 112 : a0
    const std::uint32_t object = argument(c, 0);
    cost(c, object != 0u ? 6 : 4);
    return return_word(c, object != 0u ? object + 112u : object);
}
bool copy_word_and_halfwords_6(Cpu &c) {  // [a0] = [a1]; [a0+4] = h[a1+4]; [a0+6] = h[a1+6]; v0 = a0
    const std::uint32_t destination = argument(c, 0);
    const std::uint32_t source = argument(c, 1);
    const std::uint32_t word = ld32(source);
    li(c, a3, word);
    const std::uint32_t low = ld16(source + 4u);
    const std::uint32_t high = ld16(source + 6u);
    li(c, v1, high);
    st32(destination, word);
    st16(destination + 4u, u16(low));
    st16(destination + 6u, u16(high));
    cost(c, 8);
    move(c, v0, a0);
    return return_nothing(c);
}
bool init_nine_slots(Cpu &c) {  // [a0] = a1; [a0+4] = a2; [a0+8] = [a0+12] = 0; [a0+76] = [a0+80] = 9; v0 = 9
    const std::uint32_t object = argument(c, 0);
    st32(object, argument(c, 1));
    st32(object + 80u, 9u);
    st32(object + 4u, argument(c, 2));
    st32(object + 8u, 0u);
    st32(object + 12u, 0u);
    st32(object + 76u, 9u);
    cost(c, 8);
    return return_word(c, 9u);
}
bool read_word_4900_116(Cpu &c) {  // v0 = [a0 + a1*116 + 4900]
    const std::uint32_t object = argument(c, 0) + argument(c, 1) * 116u;
    li(c, a0, object);
    cost(c, 8);
    return return_word(c, ld32(object + 4900u));
}
bool read_two_words_3368(Cpu &c) {  // a0 += 3368; v0 = 0; [a1] = [a0+652]; [a2] = [a0+656]
    const std::uint32_t object = argument(c, 0) + 3368u;
    li(c, a0, object);
    const std::uint32_t first = ld32(object + 652u);
    li(c, v1, first);
    st32(argument(c, 1), first);
    const std::uint32_t second = ld32(object + 656u);
    li(c, a1, second);
    st32(argument(c, 2), second);
    cost(c, 7);
    return return_word(c, 0u);
}
bool init_max_signed_doubleword(Cpu &c) {  // [a0+24] = 0; [a0+8] = 2^63-1; [a0] = 0; [a0+16] = 0; v0 = 2^63-1
    const std::uint32_t object = argument(c, 0);
    const std::uint64_t maximum = 0x7FFFFFFFFFFFFFFFull;
    st32(object + 24u, 0u);
    st64(object + 8u, maximum);
    st64(object, 0u);
    st64(object + 16u, 0u);
    cost(c, 7);
    return return_unsigned(c, maximum);
}
bool slot_word_nonzero_7988(Cpu &c) {  // a0 += a1*68; v0 = ([a0+7988] != 0)
    const std::uint32_t object = argument(c, 0) + argument(c, 1) * 68u;
    li(c, a0, object);
    cost(c, 7);
    return return_unsigned(c, ld32(object + 7988u) != 0u ? 1u : 0u);
}
bool store_three_words_and_flag(Cpu &c) {  // v0 = a0+8; v1 = 1; [v0+8] = a2; [v0] = a3; [v0+4] = a1; [a0+4] = 1
    const std::uint32_t object = argument(c, 0);
    const std::uint32_t entry = object + 8u;
    li(c, v0, entry);
    li(c, v1, 1u);
    st32(entry + 8u, argument(c, 2));
    st32(entry, argument(c, 3));
    st32(entry + 4u, argument(c, 1));
    st32(object + 4u, 1u);
    cost(c, 7);
    return return_nothing(c);
}
bool float_difference_136_to_int(Cpu &c) {  // f0 = trunc([a1+136] - [a0+136]); v0 = f0
    const std::uint32_t second = ld32(argument(c, 1) + 136u);
    const std::uint32_t first = ld32(argument(c, 0) + 136u);
    c.f[1] = second;
    const std::uint32_t difference = fp::ee::sub(c.fcr31, second, first);
    const std::uint32_t integer = fp::cvt_w_s(difference);
    c.f[0] = integer;
    cost(c, 7);
    return return_word(c, integer);
}
bool extract_field_53_indirect_36(Cpu &c) {  // v0 = ((doubleword [[a0+36]] << 6) >> 53)
    const std::uint64_t value = (ld64(ld32(argument(c, 0) + 36u)) << 6) >> 53;
    cost(c, 7);
    return return_unsigned(c, value);
}
bool or_signed_into_indirect_16(Cpu &c) {  // v1 = [[a0+36]+16] | sign-extended a1; [[a0+36]+16] = v1
    const std::uint32_t target = ld32(argument(c, 0) + 36u);
    const std::uint64_t extended = u64(i64(i32(argument(c, 1))));
    const std::uint64_t value = ld64(target + 16u) | extended;
    c.r[v1].d[0] = value;
    st64(target + 16u, value);
    cost(c, 7);
    return return_nothing(c);
}
bool and_not_signed_into_doubleword_32(Cpu &c) {  // v1 = [a0+32] & sign-extended ~a1; [a0+32] = v1
    const std::uint32_t object = argument(c, 0);
    const std::uint64_t mask = u64(i64(i32(~argument(c, 1))));
    const std::uint64_t value = ld64(object + 32u) & mask;
    c.r[v1].d[0] = value;
    st64(object + 32u, value);
    cost(c, 7);
    return return_nothing(c);
}
bool init_vtable_4CCA10(Cpu &c) {  // [a0+4] = 0; [a0+14] = 0 (byte); [a0] = 0x4CCA10; v0 = a0
    const std::uint32_t object = argument(c, 0);
    st32(object + 4u, 0u);
    st8(object + 14u, 0u);
    st32(object, 0x004CCA10u);
    cost(c, 7);
    move(c, v0, a0);
    return return_nothing(c);
}
bool read_word_116(Cpu &c, std::uint32_t offset) {  // v0 = [a0 + a1*116 + offset]
    const std::uint32_t object = argument(c, 0) + argument(c, 1) * 116u;
    cost(c, 8);
    return return_word(c, ld32(object + offset));
}
bool write_word_116(Cpu &c, std::uint32_t offset) {  // [a0 + a1*116 + offset] = a2; v0 = a1*116
    const std::uint32_t scaled = argument(c, 1) * 116u;
    st32(argument(c, 0) + scaled + offset, argument(c, 2));
    cost(c, 8);
    return return_word(c, scaled);
}
bool init_minus_three_one(Cpu &c) {  // [a0+8] = -3; [a0+12] = 1; [a0] = [a0+4] = 0; v1 = a0+4; v0 = 1
    const std::uint32_t object = argument(c, 0);
    st32(object + 8u, 0xFFFFFFFDu);
    st32(object + 12u, 1u);
    st32(object, 0u);
    st32(object + 4u, 0u);
    li(c, v1, object + 4u);
    cost(c, 8);
    return return_word(c, 1u);
}
bool init_four_ones_and_zero_16(Cpu &c) {  // [a0+16] = 0; [a0..a0+12] = 1.0f; v1 = 1.0f; v0 = a0
    const std::uint32_t object = argument(c, 0);
    st32(object + 16u, 0u);
    st32(object, f32(1.0f));
    st32(object + 4u, f32(1.0f));
    st32(object + 8u, f32(1.0f));
    st32(object + 12u, f32(1.0f));
    li(c, v1, f32(1.0f));
    cost(c, 8);
    move(c, v0, a0);
    return return_nothing(c);
}
bool init_three_zero_vtable_4CBF78(Cpu &c) {  // [a0] = [a0+4] = [a0+8] = 0; [a0+12] = 0x4CBF78; v0 = a0
    const std::uint32_t object = argument(c, 0);
    st32(object, 0u);
    st32(object + 4u, 0u);
    st32(object + 12u, 0x004CBF78u);
    st32(object + 8u, 0u);
    cost(c, 8);
    move(c, v0, a0);
    return return_nothing(c);
}
bool and_not_signed_into_indirect_16(Cpu &c) {  // v1 = [[a0+36]+16] & sign-extended ~a1; [[a0+36]+16] = v1
    const std::uint32_t target = ld32(argument(c, 0) + 36u);
    const std::uint64_t mask = u64(i64(i32(~argument(c, 1))));
    const std::uint64_t value = ld64(target + 16u) & mask;
    c.r[v1].d[0] = value;
    st64(target + 16u, value);
    cost(c, 8);
    return return_nothing(c);
}
bool init_vtable_4B99F0_and_zeros(Cpu &c) {  // [a0+16] = 0x4B99F0; [a0] = [a0+4] = [a0+12] = 0; [a0+8] = 0 (byte); v0 = a0
    const std::uint32_t object = argument(c, 0);
    st32(object + 16u, dato::tv_objeto_base_desmontable);
    st32(object, 0u);
    st32(object + 4u, 0u);
    st8(object + 8u, 0u);
    st32(object + 12u, 0u);
    cost(c, 9);
    move(c, v0, a0);
    return return_nothing(c);
}
bool copy_three_words_156_to_2352(Cpu &c) {  // [a0+2352..2360] = [a0+156..164]; v1, v0 = last two
    const std::uint32_t source = argument(c, 0) + 152u;
    const std::uint32_t target = argument(c, 0) + 2316u;
    st32(target + 36u, ld32(source + 4u));
    const std::uint32_t second = ld32(source + 8u);
    st32(target + 40u, second);
    li(c, v1, second);
    const std::uint32_t third = ld32(source + 12u);
    st32(target + 44u, third);
    cost(c, 9);
    return return_word(c, third);
}
bool pack_doubleword_32_28_32(Cpu &c) {  // [a0] = (a1 << 32) | ((a2 << 32) >> 4) | (a3 & 0xFFFFFFFF)
    const std::uint64_t high = u64(argument(c, 1)) << 32;
    const std::uint64_t middle = (u64(argument(c, 2)) << 32) >> 4;
    const std::uint64_t low = argument(c, 3);
    st64(argument(c, 0), high | middle | low);
    cost(c, 9);
    return return_nothing(c);
}
bool cut_point(Cpu &c, std::uint32_t resume);  // definida al final
bool leave_to(Cpu &c, std::uint32_t target, std::uint32_t count, std::uint32_t depth) {  // salto de cola: cobra el tramo y sigue
    cost(c, count);
    if (cut_point(c, target)) return true;
    return tail(c, target, depth);
}
bool leap_to(Cpu &c, std::uint32_t target, std::uint32_t count, std::uint32_t depth) {  // salto de cola hacia adelante
    cost(c, count);
    return tail(c, target, depth);
}
bool send_packet_after_header(Cpu &c, std::uint32_t bytes, std::uint32_t tag, std::uint32_t depth) {  // packet_append_block_00325650(a1, objeto + 16, bytes, ...)
    move(c, v0, a0);
    li(c, a2, bytes);
    move(c, a0, a1);
    li(c, a3, 0x13000000u);
    set32(c.r[a1], c.r[v0].w[0] + 16u);
    li(c, v0, 0x50000000u);
    c.r[t0].d[0] = c.r[v0].d[0] | (tag & 0xFu);
    return leave_to(c, 0x00325650u, 8, depth);
}
bool send_fixed_packet_479100(Cpu &c, std::uint32_t depth) {  // packet_append_dma_reference_tag_003255F0(a1, 0x479100, 32, ...)
    move(c, a0, a1);
    li(c, v0, 0x50000000u);
    li(c, a1, 0x00479100u);
    li(c, a2, 32);
    li(c, a3, 0x13000000u);
    c.r[t0].d[0] = c.r[v0].d[0] | 2ull;
    return leave_to(c, 0x003255F0u, 8, depth);
}
bool clear_72_76_then_30dc40(Cpu &c, std::uint32_t depth) {  // [a0+76] = [a0+72] = 0; FUN_0030DC40(a0, 4)
    st64(c.r[sp].w[0] - 16u, c.r[ra].d[0]);
    move(c, v0, a0);
    li(c, a1, 4);
    st32(c.r[v0].w[0] + 76u, 0u);
    st32(c.r[v0].w[0] + 72u, 0u);
    return leap_to(c, 0x0030DC40u, 9, depth);
}
bool clear_four_args_then_30ece8(Cpu &c, std::uint32_t depth) {  // FUN_0030ECE8(a0, 0, 0, 0, 0)
    st64(c.r[sp].w[0] - 16u, c.r[ra].d[0]);
    li(c, a1, 0);
    li(c, a2, 0);
    li(c, a3, 0);
    li(c, t0, 0);
    return leap_to(c, 0x0030ECE8u, 9, depth);
}
bool release_if_present_2cab78(Cpu &c, std::uint32_t depth) {  // si a0 != 0, FUN_002CAB78(a0)
    st64(c.r[sp].w[0] - 16u, c.r[ra].d[0]);
    if (c.r[a0].d[0] == 0) {
        cost(c, 6);
        return return_nothing(c);
    }
    return leave_to(c, 0x002CAB78u, 6, depth);
}
bool lookup_word_20_24_through_120(Cpu &c) {  // v0 = [[a0+232]+..]: [a0+236] si [a0+120] y [a0+232], si no -1
    const std::uint32_t object = argument(c, 0);
    const std::uint32_t first = ld32(object + 120u);
    li(c, v1, first);
    li(c, a0, object + 212u);
    li(c, v0, 0xFFFFFFFFu);
    if (first == 0) {
        cost(c, 6);
        return return_word(c, 0xFFFFFFFFu);
    }
    const std::uint32_t second = ld32(object + 232u);
    li(c, v1, second);
    cost(c, 9);
    return return_word(c, second == 0 ? 0xFFFFFFFFu : ld32(object + 236u));
}
bool flag_unless_max_int_3684(Cpu &c) {  // si [a0+3684] != 0x7FFFFFFF, [a0+3648] = 1; v0 = 1
    const std::uint32_t object = argument(c, 0) + 3648u;
    li(c, a0, object);
    const std::uint32_t value = ld32(object + 36u);
    li(c, v1, value);
    if (value != 0x7FFFFFFFu) {
        st32(object, 1u);
        cost(c, 9);
    } else {
        cost(c, 8);
    }
    return return_word(c, 1u);
}
bool kind_1_to_4_and_word_68_zero(Cpu &c) {  // v0 = [a0+68] == 0 si [a0+72] esta en 1..4; si no, 1
    const std::uint32_t object = argument(c, 0);
    const bool inside = ld32(object + 72u) - 1u < 4u;
    li(c, v1, inside ? 1u : 0u);
    if (!inside) {
        cost(c, 7);
        return return_word(c, 1u);
    }
    cost(c, 9);
    return return_word(c, ld32(object + 68u) == 0 ? 1u : 0u);
}
bool other_kind_is_four_76(Cpu &c) {  // v0 = [a1+716] != -1 && [a0+76] == 4
    const std::uint32_t kind = ld32(argument(c, 1) + 716u);
    li(c, v1, kind);
    li(c, a2, 0xFFFFFFFFu);
    if (kind == 0xFFFFFFFFu) {
        cost(c, 6);
        return return_word(c, 0u);
    }
    cost(c, 9);
    return return_word(c, ld32(argument(c, 0) + 76u) == 4u ? 1u : 0u);
}
bool address_by_byte(Cpu &c, std::uint32_t pointer_at, std::uint32_t byte_at, unsigned shift) {  // v0 = base ? base + (byte * a1 << shift) : 0
    const std::uint32_t object = argument(c, 0);
    const std::uint32_t base = ld32(object + pointer_at);
    li(c, v1, base);
    if (base == 0) {
        cost(c, 5);
        return return_word(c, 0u);
    }
    li(c, v0, ld8(object + byte_at));
    mmi::mult(c, 0, c.r[v0].w[0], u32(argument(c, 1)));
    set32(c.r[v0], u32(c.lo.d[0]) << shift);
    set32(c.r[v0], base + c.r[v0].w[0]);
    cost(c, 9);
    return return_word(c, c.r[v0].w[0]);
}
bool address_by_byte_43(Cpu &c) { return address_by_byte(c, 20u, 43u, 2); }
bool address_by_byte_42(Cpu &c) { return address_by_byte(c, 16u, 42u, 3); }
bool address_by_byte_41(Cpu &c) { return address_by_byte(c, 12u, 41u, 3); }
bool init_zeros_vtable_at_16(Cpu &c, std::uint32_t vtable) {  // [a0..a0+8] = 0, [a0+12] = 0 (byte), [a0+16] = vtable; v0 = a0
    const std::uint32_t object = argument(c, 0);
    st32(object, 0u);
    st32(object + 4u, 0u);
    st32(object + 16u, vtable);
    st32(object + 8u, 0u);
    st8(object + 12u, 0u);
    cost(c, 9);
    move(c, v0, a0);
    return return_nothing(c);
}
bool init_vtable_4CD158_clear_16(Cpu &c) {  // [a0+16] = 0x4CD158, [a0..a0+12] = 0; v0 = a0
    const std::uint32_t object = argument(c, 0);
    st32(object + 16u, 0x004CD158u);
    st32(object, 0u);
    st32(object + 4u, 0u);
    st32(object + 8u, 0u);
    st32(object + 12u, 0u);
    cost(c, 9);
    move(c, v0, a0);
    return return_nothing(c);
}
bool address_by_index_116(Cpu &c) {  // v0 = a0 + [a0+8060] * 116 + 4888
    move(c, v0, a0);
    set32(c.r[a0], ld32(c.r[v0].w[0] + 8060u));
    const std::uint32_t index = c.r[a0].w[0];
    set32(c.r[v1], (index * 7u * 4u + index) * 4u);
    set32(c.r[v0], c.r[v0].w[0] + c.r[v1].w[0] + 4888u);
    cost(c, 10);
    return return_nothing(c);
}
bool reset_links_and_16(Cpu &c) {  // [a0..a0+11] = 0; [a0+16..23] = -1; [a0+28] = -1; [a0+24] = 0
    const std::uint32_t object = argument(c, 0);
    set32(c.r[v0], object + 16u);
    li(c, v1, 0xFFFFFFFFu);
    li(c, a1, 0xFFFFFFFFu);
    st32(object + 8u, 0u);
    st32(object, 0u);
    st32(object + 4u, 0u);
    st64(object + 16u, ~0ull);
    st32(object + 28u, 0xFFFFFFFFu);
    st32(object + 24u, 0u);
    cost(c, 10);
    return return_nothing(c);
}
bool advance_kind_4(Cpu &c, std::uint32_t next) {  // si a0 != 0: [a0] = [a0] == 4 ? next : 0
    if (c.r[a0].d[0] == 0) {
        li(c, v0, 4);
        cost(c, 4);
        return return_nothing(c);
    }
    const std::uint32_t object = argument(c, 0);
    const std::uint32_t kind = ld32(object);
    li(c, v1, kind);
    cost(c, 7);
    if (kind != 4u) {
        li(c, v0, 4);
        st32(object, 0u);
    } else {
        cost(c, 1);
        li(c, v0, next);
        st32(object, next);
    }
    return return_nothing(c);
}
bool tail_2e8b20_base_in_a1(Cpu &c, std::uint32_t depth) {  // FUN_002E8B20(0x5272B0, [a0+8120] + 4304, 72)
    st64(c.r[sp].w[0] - 16u, c.r[ra].d[0]);
    li(c, a2, 72);
    set32(c.r[a1], ld32(argument(c, 0) + 8120u) + 4304u);
    li(c, a0, 0x005272B0u);
    return leave_to(c, 0x002E8B20u, 10, depth);
}
bool tail_2e8b20_base_in_a0(Cpu &c, std::uint32_t depth) {  // FUN_002E8B20([a0+8120] + 4304, 0x5272B0, 72)
    st64(c.r[sp].w[0] - 16u, c.r[ra].d[0]);
    li(c, a1, 0x005272B0u);
    li(c, a2, 72);
    set32(c.r[a0], ld32(argument(c, 0) + 8120u) + 4304u);
    return leave_to(c, 0x002E8B20u, 10, depth);
}
bool clear_words_0_to_30(Cpu &c) {  // [a0..a0+27] = 0; [a0+28] = [a0+30] = 0 (media palabra)
    const std::uint32_t object = argument(c, 0);
    st16(object + 30u, 0u);
    for (std::uint32_t at = 0; at < 28u; at += 4u) st32(object + at, 0u);
    st16(object + 28u, 0u);
    cost(c, 10);
    return return_nothing(c);
}
bool outside_minus_one_to_one(Cpu &c) {  // v0 = [a0] fuera de [-1, 1]; v1 = [a0] < -1
    const std::int32_t value = i32(ld32(argument(c, 0)));
    const bool below = value < -1;
    li(c, v1, below ? 1u : 0u);
    if (value >= 2) {
        cost(c, 7);
        return return_word(c, 1u);
    }
    cost(c, below ? 10 : 9);
    return return_word(c, below ? 1u : 0u);
}
bool clear_and_count_down(Cpu &c, std::uint32_t counter) {  // si a0 != 0: [a0] = 0 y resta uno al contador
    if (c.r[a0].d[0] == 0) {
        cost(c, 4);
        return return_nothing(c);
    }
    st32(argument(c, 0), 0u);
    li(c, v1, counter);
    const std::uint32_t left = ld32(counter) - 1u;
    st32(counter, left);
    cost(c, 10);
    return return_word(c, left);
}
bool bytes_20_22_then_tail(Cpu &c, std::uint32_t target, std::uint32_t depth) {  // destino(a2, [a0+20], [a0+21], [a0+22])
    st64(c.r[sp].w[0] - 16u, c.r[ra].d[0]);
    move(c, v0, a0);
    move(c, a0, a2);
    const std::uint32_t object = c.r[v0].w[0];
    li(c, a3, ld8(object + 22u));
    li(c, a1, ld8(object + 20u));
    li(c, a2, ld8(object + 21u));
    return leave_to(c, target, 10, depth);
}
bool take_from_run(Cpu &c) {  // [a0+8] -= a1; [a0] += [a0+4] * a1 + a2
    const std::uint32_t object = argument(c, 0);
    const std::uint32_t stride = ld32(object + 4u);
    const std::uint32_t base = ld32(object);
    mmi::mult(c, 0, argument(c, 1), stride);
    set32(c.r[a3], u32(c.lo.d[0]));
    const std::uint32_t left = ld32(object + 8u) - argument(c, 1);
    st32(object + 8u, left);
    set32(c.r[v1], base + c.r[a3].w[0] + argument(c, 2));
    st32(object, c.r[v1].w[0]);
    cost(c, 10);
    return return_word(c, left);
}
bool span_between_offsets_20(Cpu &c) {  // v0 = t[i + 1] - t[i], t = [a0+20], i = [a1]
    const std::uint32_t index = ld32(argument(c, 1));
    set32(c.r[a0], ld32(argument(c, 0) + 20u));
    const std::uint32_t table = c.r[a0].w[0];
    const std::uint32_t first = ld32(table + (index << 2));
    const std::uint32_t second = ld32(table + ((index + 1u) << 2));
    li(c, v1, second);
    cost(c, 11);
    return return_word(c, second - first);
}
bool clear_three_quads(Cpu &c) {  // 48 bytes a cero desde a0, de a 16; bucle que el juego puede cortar
    li(c, v0, 2);
    cost(c, 2);
    for (;;) {
        const std::uint32_t at = c.r[a0].w[0];
        set32(c.r[v0], c.r[v0].w[0] - 1u);
        st32(at, 0u);
        st32(at + 4u, 0u);
        st32(at + 8u, 0u);
        st32(at + 12u, 0u);
        set32(c.r[a0], at + 16u);
        cost(c, 7);
        if (i32(c.r[v0].w[0]) < 0) break;
        if (cut_point(c, 0x002FB430u)) return true;
    }
    cost(c, 2);
    return return_nothing(c);
}
bool big_endian_word(Cpu &c) {  // v0 = [a0..a0+3] leidos con el byte alto primero
    const std::uint32_t at = argument(c, 0);
    const std::uint32_t b0 = ld8(at), b1 = ld8(at + 1u), b2 = ld8(at + 2u), b3 = ld8(at + 3u);
    li(c, v1, b1);
    li(c, a1, b2);
    li(c, a2, b3);
    set32(c.r[v0], (((b0 << 8 | b1) << 8 | b2) << 8));
    c.r[v0].d[0] |= b3;
    cost(c, 11);
    return return_nothing(c);
}
// lote 42
bool thunk_this_minus(Cpu &c, std::uint32_t back, std::uint32_t target, std::uint32_t depth) {  // salta a target con a0 - back
    set32(c.r[a0], argument(c, 0) - back);
    return leave_to(c, target, 2, depth);
}
bool thunk_adjusted_this_331010(Cpu &c, std::uint32_t depth) {  // call_0014BAE0_unless_flag_00331010 con a0 - 704 + [a0+416]
    set32(c.r[t9], ld32(argument(c, 0) + 416u));
    set32(c.r[a0], argument(c, 0) - 704u + c.r[t9].w[0]);
    return leave_to(c, 0x00331010u, 4, depth);
}
bool fill_negative_slots(Cpu &c) {  // en [a0+13864]: a1 y a2 van a +3512 y +3516 solo si el campo es negativo
    li(c, v1, ld32(argument(c, 0) + 13864u));
    const std::uint32_t object = c.r[v1].w[0];
    if (object == 0u) {
        cost(c, 5);
        return return_nothing(c);
    }
    li(c, v0, ld32(object + 3512u));
    if (c.r[v0].sd[0] < 0) st32(object + 3512u, argument(c, 1));
    li(c, v0, ld32(object + 3516u));
    if (c.r[v0].sd[0] < 0) st32(object + 3516u, argument(c, 2));
    cost(c, 11);
    return return_nothing(c);
}
bool read_slot_entry_68(Cpu &c) {  // [a2] = [[a0 + a1 * 68 + 7984]], o 0 si no hay entrada
    set32(c.r[v0], argument(c, 1) * 68u + argument(c, 0));
    li(c, v0, ld32(c.r[v0].w[0] + 7984u));
    cost(c, 9);
    if (c.r[v0].d[0] != 0) {
        li(c, v0, ld32(c.r[v0].w[0]));
        st32(argument(c, 2), c.r[v0].w[0]);
    } else {
        st32(argument(c, 2), 0u);
    }
    return return_nothing(c);
}
bool init_identity_2x4(Cpu &c) {  // ceros con 1.0f en +12 y +28; v0 = a0
    const std::uint32_t object = argument(c, 0);
    li(c, v1, f32(1.0f));
    st32(object, 0u);
    st32(object + 4u, 0u);
    move(c, v0, a0);
    st32(object + 8u, 0u);
    st32(object + 12u, f32(1.0f));
    st32(object + 28u, f32(1.0f));
    st32(object + 16u, 0u);
    st32(object + 20u, 0u);
    st32(object + 24u, 0u);
    cost(c, 11);
    return return_nothing(c);
}
bool offset_fixed_point_pair(Cpu &c) {  // [a0+288] = ([a1] + base x) * 16; [a0+292] = ([a1+4] + base y) * 16
    const std::uint32_t pair = argument(c, 1);
    const std::uint32_t x = ld32(pair);
    const std::uint32_t y = ld32(pair + 4u);
    li(c, a3, ld32(reg(c, gp) - 28640u));
    li(c, a1, ld32(reg(c, gp) - 28636u));
    set32(c.r[a2], (c.r[a3].w[0] + x) << 4);
    st32(argument(c, 0) + 288u, c.r[a2].w[0]);
    set32(c.r[v1], (c.r[a1].w[0] + y) << 4);
    st32(argument(c, 0) + 292u, c.r[v1].w[0]);
    cost(c, 11);
    return return_nothing(c);
}
bool pointer_if_count_not_positive(Cpu &c, std::uint32_t member, std::uint32_t holder, std::uint32_t count_at) {
    // v0 = [a0+13864] + member si [[a0+holder]+count_at] <= 0; si no, 0
    li(c, v1, ld32(argument(c, 0) + 13864u));
    const std::uint32_t object = c.r[v1].w[0];
    li(c, v0, 0);
    li(c, a0, ld32(argument(c, 0) + holder));
    set32(c.r[a1], object + member);
    if (object == 0u) {
        cost(c, 7);
        return return_nothing(c);
    }
    li(c, v0, ld32(c.r[a0].w[0] + count_at));
    li(c, v1, c.r[v0].sd[0] > 0 ? 1u : 0u);
    li(c, v0, 0);
    if (c.r[v1].d[0] == 0) move(c, v0, a1);  // movz
    cost(c, 12);
    return return_nothing(c);
}
bool clamp_step_kind(Cpu &c) {  // k = [a0+76]: v0 = [a0+72] si k < 2 o k no es 2..4 ni 6; si no, 2
    const std::uint32_t object = argument(c, 0);
    li(c, v1, ld32(object + 76u));
    li(c, a1, ld32(object + 72u));
    const std::int64_t kind = c.r[v1].sd[0];
    if (kind < 2) {
        cost(c, 7);
    } else if (kind < 5) {
        li(c, a1, 2);
        cost(c, 9);
    } else {
        if (kind == 6) li(c, a1, 2);
        cost(c, 12);
    }
    move(c, v0, a1);
    return return_nothing(c);
}
bool copy_pair_when_ready(Cpu &c) {  // si [a0+24] == 1: [a1] = [a0+28], [a2] = [a0+32]; si no, los dos a 0
    const std::uint32_t record = argument(c, 0) + 24u;
    set32(c.r[a0], record);
    li(c, v1, 1);
    li(c, v0, ld32(record));
    if (c.r[v0].d[0] != c.r[v1].d[0]) {
        st32(argument(c, 1), 0u);
        st32(argument(c, 2), 0u);
        cost(c, 8);
        return return_nothing(c);
    }
    li(c, v0, ld32(record + 8u));
    li(c, v1, ld32(record + 4u));
    st32(argument(c, 2), c.r[v0].w[0]);
    st32(argument(c, 1), c.r[v1].w[0]);
    cost(c, 9);
    return return_nothing(c);
}
bool set_owner_and_flag_64(Cpu &c) {  // [a0+236] = a1; el bit 64 de [a0+140] queda segun a1 != 0
    const std::uint32_t object = argument(c, 0);
    st32(object + 236u, argument(c, 1));
    cost(c, 8);
    if (c.r[a1].d[0] != 0) {
        li(c, v1, ld32(object + 140u));
        c.r[v1].d[0] |= 64u;
        st32(object + 140u, c.r[v1].w[0]);
    } else {
        li(c, a1, ld32(object + 140u));
        li(c, v1, 0xFFFFFFBFu);
        c.r[v1].d[0] &= c.r[a1].d[0];
        st32(object + 140u, c.r[v1].w[0]);
    }
    return return_nothing(c);
}
bool replace_low_bits_of_tag(Cpu &c) {  // doubleword en [[a0+36]+16]: borra los 3 bits bajos y le suma (or) a1
    set32(c.r[a3], ld32(argument(c, 0) + 36u));
    set32(c.r[a1], c.r[a1].w[0]);
    c.r[a2].d[0] = ld64(c.r[a3].w[0] + 16u);
    c.r[v1].d[0] = c.r[a2].d[0] & ~std::uint64_t{7};
    st64(c.r[a3].w[0] + 16u, c.r[v1].d[0]);
    set32(c.r[a0], ld32(argument(c, 0) + 36u));
    c.r[v1].d[0] = ld64(c.r[a0].w[0] + 16u) | c.r[a1].d[0];
    st64(c.r[a0].w[0] + 16u, c.r[v1].d[0]);
    cost(c, 12);
    return return_nothing(c);
}
bool forward_pair_to_30d060(Cpu &c, std::uint32_t depth) {  // si a1 != 0: FUN_0030D060(a0, [a1+20], [a1+24]); si no, 0
    li(c, v0, 0);
    st64(reg(c, sp) - 16u, c.r[ra].d[0]);
    if (c.r[a1].d[0] == 0) {
        cost(c, 7);
        return return_nothing(c);
    }
    const std::uint32_t source = argument(c, 1);
    li(c, a2, ld32(source + 24u));
    li(c, a1, ld32(source + 20u));
    return leap_to(c, 0x0030D060u, 9, depth);
}

// lote 43
bool pack_three_fields(Cpu &c, unsigned second, unsigned third, std::uint32_t at) {  // [a0+at] = a1 | a2 << second | a3 << third
    set32(c.r[t0], c.r[a1].w[0]);
    set32(c.r[v1], c.r[a3].w[0]);
    set32(c.r[a1], c.r[a2].w[0]);
    c.r[a1].d[0] <<= second;
    c.r[v1].d[0] <<= third;
    c.r[a1].d[0] |= c.r[t0].d[0];
    c.r[v1].d[0] |= c.r[a1].d[0];
    st64(argument(c, 0) + at, c.r[v1].d[0]);
    cost(c, 12);
    return return_nothing(c);
}
bool set_record_bit_17(Cpu &c) {  // doubleword [a0+32]: bit 16 a 1, bits 17-18 limpios y (a2 << 17) encima
    c.r[a3].d[0] = ld64(argument(c, 0) + 32u);
    set32(c.r[v1], c.r[a2].w[0]);
    li(c, a2, 0xFFF8FFFFu);
    li(c, a1, 0x00010000u);
    c.r[v1].d[0] <<= 17;
    c.r[a2].d[0] &= c.r[a3].d[0];
    c.r[a1].d[0] |= c.r[a2].d[0];
    c.r[v1].d[0] |= c.r[a1].d[0];
    st64(argument(c, 0) + 32u, c.r[v1].d[0]);
    cost(c, 12);
    return return_nothing(c);
}
bool replace_two_low_fields_at_64(Cpu &c) {  // doubleword [a0+64]: bits 0-3 = a1 | a2 << 2
    c.r[a3].d[0] = ld64(argument(c, 0) + 64u);
    set32(c.r[v1], c.r[a2].w[0]);
    set32(c.r[a1], c.r[a1].w[0]);
    c.r[v1].d[0] <<= 2;
    c.r[a2].d[0] = c.r[a3].d[0] & ~std::uint64_t{15};
    c.r[a1].d[0] |= c.r[a2].d[0];
    c.r[v1].d[0] |= c.r[a1].d[0];
    st64(argument(c, 0) + 64u, c.r[v1].d[0]);
    cost(c, 12);
    return return_nothing(c);
}
bool replace_two_fields_at_32(Cpu &c, unsigned first, unsigned second, std::uint32_t mask) {
    // doubleword [a0+32] = (viejo & mask) | a1 << first | a2 << second
    c.r[a3].d[0] = ld64(argument(c, 0) + 32u);
    set32(c.r[v1], c.r[a1].w[0]);
    c.r[a1].d[0] = c.r[v1].d[0] << first;
    set32(c.r[v1], c.r[a2].w[0]);
    li(c, a2, mask);
    c.r[v1].d[0] <<= second;
    c.r[a2].d[0] &= c.r[a3].d[0];
    c.r[a1].d[0] |= c.r[a2].d[0];
    c.r[v1].d[0] |= c.r[a1].d[0];
    st64(argument(c, 0) + 32u, c.r[v1].d[0]);
    cost(c, 13);
    return return_nothing(c);
}
bool fill_record_if_free(Cpu &c) {  // si [a0+8] == 0: guarda a1, a2, a3 y el byte t0 y devuelve 1
    li(c, v0, ld32(argument(c, 0) + 8u));
    if (c.r[v0].d[0] != 0) {
        li(c, v0, 0);
        cost(c, 7);
        return return_nothing(c);
    }
    st32(argument(c, 0), argument(c, 1));
    li(c, v0, 1);
    st32(argument(c, 0) + 4u, argument(c, 2));
    st32(argument(c, 0) + 8u, argument(c, 3));
    st8(argument(c, 0) + 12u, u8(c.r[t0].w[0]));
    cost(c, 10);
    return return_nothing(c);
}
bool set_target_304_and_flag_64(Cpu &c) {  // [a0+304] = a1; el bit 64 de [a0+140] queda segun a1 != 0
    const std::uint32_t object = argument(c, 0);
    st32(object + 304u, argument(c, 1));
    cost(c, 8);
    if (c.r[a1].d[0] != 0) {
        li(c, v1, ld32(object + 140u));
        c.r[v1].d[0] |= 64u;
        st32(object + 140u, c.r[v1].w[0]);
    } else {
        li(c, a1, ld32(object + 140u));
        li(c, v1, 0xFFFFFFBFu);
        c.r[v1].d[0] &= c.r[a1].d[0];
        st32(object + 140u, c.r[v1].w[0]);
    }
    return return_nothing(c);
}
bool advance_counter_of_116_byte_record(Cpu &c) {  // r = a0 + 116 * a1 + 4888: si [r+36] >= 0, le suma a2
    const std::uint32_t record = argument(c, 0) + 116u * argument(c, 1) + 4888u;
    set32(c.r[a0], record);
    li(c, v0, ld32(record + 36u));
    set32(c.r[v1], c.r[v0].w[0] + argument(c, 2));
    if (c.r[v0].sd[0] < 0) {
        cost(c, 12);
        return return_nothing(c);
    }
    st32(record + 36u, c.r[v1].w[0]);
    cost(c, 13);
    return return_nothing(c);
}
bool add_carry_into_high_word(Cpu &c) {  // v0 = (lo(a0) + (a1 < lo(a0))) << 32 | lo(a1)
    move(c, v0, a0);
    set32(c.r[v1], c.r[v0].w[0]);
    c.r[v0].d[0] = u64(c.r[v0].sd[0] >> 32);
    c.r[v1].d[0] = c.r[a1].d[0] < c.r[v1].d[0] ? 1u : 0u;
    c.r[a1].d[0] = c.r[a1].w[0];
    c.r[v0].d[0] += c.r[v1].d[0];
    c.r[v0].d[0] <<= 32;
    c.r[v0].d[0] |= c.r[a1].d[0];
    cost(c, 13);
    return return_nothing(c);
}
bool copy_four_words_and_three_values(Cpu &c) {  // [a0..] = 4 palabras de a2, +16 = a1, +20 = [a2+16], +32 = a3
    const std::uint32_t to = argument(c, 0), from = argument(c, 2);
    li(c, v1, ld32(from));
    li(c, t0, ld32(from + 16u));
    st32(to, c.r[v1].w[0]);
    li(c, v0, ld32(from + 4u));
    st32(to + 4u, c.r[v0].w[0]);
    li(c, v1, ld32(from + 8u));
    st32(to + 8u, c.r[v1].w[0]);
    li(c, v0, ld32(from + 12u));
    st32(to + 32u, argument(c, 3));
    st32(to + 12u, c.r[v0].w[0]);
    st32(to + 20u, c.r[t0].w[0]);
    st32(to + 16u, argument(c, 1));
    cost(c, 13);
    return return_nothing(c);
}
bool is_state_4_idle(Cpu &c) {  // v0 = [a0+72] == 4 && [a0+80] == 0 && [a0+2412] == 0
    move(c, a1, a0);
    li(c, a0, 4);
    li(c, v1, ld32(c.r[a1].w[0] + 72u));
    li(c, v0, 0);
    set32(c.r[a2], c.r[a1].w[0] + 2384u);
    if (c.r[v1].d[0] != c.r[a0].d[0]) {
        cost(c, 8);
        return return_nothing(c);
    }
    li(c, v1, ld32(c.r[a1].w[0] + 80u));
    if (c.r[v1].d[0] != 0) {
        cost(c, 11);
        return return_nothing(c);
    }
    li(c, v0, ld32(c.r[a2].w[0] + 28u));
    c.r[v0].d[0] = c.r[v0].d[0] == 0 ? 1u : 0u;
    cost(c, 13);
    return return_nothing(c);
}
bool link_row_and_column(Cpu &c) {  // [a0 + 68 * a2 + 7992] = a1; [a0 + 116 * a1 + 4952] = a2
    set32(c.r[v0], 116u * argument(c, 1));
    set32(c.r[v1], argument(c, 0) + 68u * argument(c, 2));
    st32(c.r[v1].w[0] + 7992u, argument(c, 1));
    set32(c.r[a0], argument(c, 0) + c.r[v0].w[0]);
    st32(c.r[a0].w[0] + 4952u, argument(c, 2));
    cost(c, 13);
    return return_nothing(c);
}
bool record_36_if_kind_matches(Cpu &c) {  // v0 = a0+36 si [a0+36] == 0 y el nibble alto de [a0+37] es a1
    const std::uint32_t object = argument(c, 0);
    li(c, v0, ld8(object + 36u));
    if (c.r[v0].d[0] != 0) {
        li(c, v0, 0);
        cost(c, 5);
        return return_nothing(c);
    }
    li(c, v0, ld8(object + 37u));
    c.r[v1].d[0] = c.r[a1].d[0] & 255u;
    c.r[v0].d[0] &= 240u;
    if (c.r[v1].d[0] == c.r[v0].d[0]) {
        set32(c.r[v0], object + 36u);
        cost(c, 12);
    } else {
        li(c, v0, 0);
        cost(c, 11);
    }
    return return_nothing(c);
}
bool push_into_12_slots(Cpu &c) {  // si la cuenta [a0+208] < 12: [a0+160+4*cuenta] = a1 y sube la cuenta
    const std::uint32_t object = argument(c, 0);
    li(c, a3, ld32(object + 208u));
    c.r[v1].d[0] = c.r[a3].sd[0] < 12 ? 1u : 0u;
    set32(c.r[a2], c.r[a3].w[0] + 1u);
    if (c.r[v1].d[0] == 0) {
        cost(c, 8);
        return return_nothing(c);
    }
    set32(c.r[v1], c.r[a3].w[0] << 2);
    st32(object + 208u, c.r[a2].w[0]);
    set32(c.r[v1], c.r[v1].w[0] + object);
    st32(c.r[v1].w[0] + 160u, argument(c, 1));
    cost(c, 9);
    if (cut_point(c, 0x0032CE10u)) return true;  // salto hacia atras del original
    cost(c, 4);
    return return_nothing(c);
}
// lote 44
bool find_116_byte_record(Cpu &c) {  // p = a0+120: si [p] no es 0, v0 = [p+8] + [p+4] * 100; si es 0, v0 = 0
    const std::uint32_t p = argument(c, 0) + 120u;
    const std::uint32_t head = ld32(p);
    set32(c.r[a0], p);
    set32(c.r[v1], head);
    c.r[v0].d[0] = 0;
    if (head == 0u) {
        cost(c, 6);
        return return_nothing(c);
    }
    const std::uint32_t index = ld32(p + 4u);
    const std::uint32_t base = ld32(p + 8u);
    set32(c.r[v1], index);
    set32(c.r[a0], base);
    set32(c.r[v0], index * 100u + base);
    cost(c, 14);
    return return_nothing(c);
}
bool read_rate_pair(Cpu &c) {  // n = [a0+2336]: con 0 deja 0 y 29970; si no, 1000 y la tabla 0x00477FE0[n]
    const std::uint32_t object = argument(c, 0);
    const std::uint32_t n = ld32(object + 2336u);
    set32(c.r[v1], n << 2);
    if (n == 0u) {
        li(c, v0, 29970u);
        st32(argument(c, 1), 0u);
        st32(argument(c, 2), 29970u);
        cost(c, 7);
        return return_nothing(c);
    }
    set32(c.r[v1], ld32((n << 2) + 0x00470000u + 32736u));
    li(c, v0, 1000u);
    st32(argument(c, 1), 1000u);
    st32(argument(c, 2), c.r[v1].w[0]);
    cost(c, 10);
    return return_nothing(c);
}
bool swap_three_word_pairs(Cpu &c) {  // intercambia [4]<->[16], [8]<->[32] y [24]<->[36]; devuelve a0
    const std::uint32_t object = argument(c, 0);
    c.f[5] = ld32(object + 4u);
    move(c, v0, a0);
    c.f[4] = ld32(object + 16u);
    c.f[3] = ld32(object + 8u);
    c.f[2] = ld32(object + 32u);
    c.f[1] = ld32(object + 36u);
    c.f[0] = ld32(object + 24u);
    st32(object + 4u, c.f[4]);
    st32(object + 16u, c.f[5]);
    st32(object + 8u, c.f[2]);
    st32(object + 32u, c.f[3]);
    st32(object + 36u, c.f[0]);
    st32(object + 24u, c.f[1]);
    cost(c, 14);
    return return_nothing(c);
}
bool set_two_bits_14_15(Cpu &c) {  // doubleword [a0+32]: bits 14-15 limpios, mas a1 << 14 y a2 << 15
    c.r[a3].d[0] = ld64(argument(c, 0) + 32u);
    const std::uint32_t second = c.r[a2].w[0];
    set32(c.r[v1], c.r[a1].w[0]);
    c.r[a1].d[0] = c.r[v1].d[0] << 14;
    set32(c.r[v1], second);
    c.r[v1].d[0] <<= 15;
    c.r[a2].d[0] = c.r[a3].d[0] & 0xFFFFFFFFFFFF3FFFull;
    c.r[a1].d[0] |= c.r[a2].d[0];
    c.r[v1].d[0] |= c.r[a1].d[0];
    st64(argument(c, 0) + 32u, c.r[v1].d[0]);
    cost(c, 14);
    return return_nothing(c);
}
bool set_field_at_bit_35(Cpu &c) {  // doubleword [a0+48]: bits 35-36 = a1
    c.r[a3].d[0] = ld64(argument(c, 0) + 48u);
    set32(c.r[v1], c.r[a1].w[0]);
    c.r[a2].d[0] = 0xFFFFFFE700000000ull;
    c.r[a1].d[0] = 0xFFFFFFE7FFFFFFFFull;
    c.r[v1].d[0] <<= 35;
    c.r[a1].d[0] &= c.r[a3].d[0];
    c.r[v1].d[0] |= c.r[a1].d[0];
    st64(argument(c, 0) + 48u, c.r[v1].d[0]);
    cost(c, 14);
    return return_nothing(c);
}
bool step_back_192_and_jump_3178a0(Cpu &c, int depth) {  // FUN_0015EB60
    set32(c.r[a0], argument(c, 0) - 192u);
    return leap_to(c, 0x003178A0u, 2, depth);
}
bool step_back_192_and_jump_2750c0(Cpu &c, int depth) {  // FUN_00275510
    set32(c.r[a0], argument(c, 0) - 192u);
    return leave_to(c, 0x002750C0u, 2, depth);
}
// lote 45
bool texture_construct_0014D5C0(Cpu &c) {  // tabla 0x004BA228 en +60, palabras +0..+32 en 0 salvo +28 = -1; devuelve a0
    const std::uint32_t self = argument(c, 0);
    li(c, v1, 0xFFFFFFFFu);
    st32(self + 60u, 0x004BA228u);
    for (std::uint32_t at = 0; at <= 24u; at += 4u) st32(self + at, 0u);
    st32(self + 28u, 0xFFFFFFFFu);
    st32(self + 32u, 0u);
    cost(c, 15);
    return return_self(c);
}
bool clamp_to_window(Cpu &c) {  // FUN_0030BCF8: con a1 < [a0+660] + [a0+664] devuelve esa suma; si no, a1 acotado o 0x7FFFFFFF
    const std::uint32_t object = argument(c, 0);
    const std::int64_t value = i64(c.r[a1].d[0]);
    move(c, a2, a1);
    const std::uint32_t start = ld32(object + 660u);
    const std::uint32_t first = start + ld32(object + 664u);
    const std::uint32_t second = start + ld32(object + 668u);
    set32(c.r[a1], second);
    if (value < i32(first)) {
        set32(c.r[v1], first);
        set32(c.r[v0], first);
        cost(c, 11);
        return return_nothing(c);
    }
    set32(c.r[v1], value < i32(second) ? second : 0x7FFFFFFFu);
    move(c, v0, v1);
    cost(c, 15);
    return return_nothing(c);
}
bool accumulate_range_sample(Cpu &c) {  // FUN_0030D568: suma a1 en +0, minimo en +8, maximo en +16 y cuenta en +24
    const std::uint32_t object = argument(c, 0);
    const std::int64_t value = i64(c.r[a1].d[0]);
    std::int64_t low = i64(ld64(object + 8u));
    std::int64_t high = i64(ld64(object + 16u));
    const std::uint64_t sum = ld64(object) + u64(value);
    set32(c.r[v1], ld32(object + 24u) + 1u);
    c.r[v0].d[0] = high < value ? 1u : 0u;
    if (high < value) high = value;
    if (value < low) low = value;
    st32(object + 24u, c.r[v1].w[0]);
    st64(object, sum);
    st64(object + 8u, u64(low));
    st64(object + 16u, u64(high));
    cost(c, 15);
    return return_nothing(c);
}
bool link_slot_pair(Cpu &c) {  // FUN_0030DBC8: [a0 + a1*68 + a2*4 + 7996] = a3 y [a0 + a3*116 + 4948] = a1
    const std::uint32_t object = argument(c, 0);
    const std::uint32_t left = argument(c, 1);
    const std::uint32_t slot = argument(c, 2);
    const std::uint32_t right = argument(c, 3);
    set32(c.r[v0], right * 116u);
    set32(c.r[v1], object + left * 68u);
    st32(object + left * 68u + (slot << 2) + 7996u, right);
    st32(object + right * 116u + 4948u, left);
    cost(c, 15);
    return return_nothing(c);
}
bool reset_volume_block(Cpu &c) {  // FUN_00310990
    const std::uint32_t object = argument(c, 0);
    set32(c.r[v0], object + 8u);
    set32(c.r[v1], object + 20u);
    st32(object + 16u, 100u);
    st32(object + 12u, 31u);
    st32(object + 8u, 0u);
    st32(object + 4u, 1u);
    st8(object + 22u, 0x80u);
    st8(object + 21u, 64u);
    st8(object + 20u, 0u);
    cost(c, 15);
    return return_nothing(c);
}
bool identity_quat_basis(Cpu &c) {  // FUN_0031CCD0: matriz 3x4 identidad; devuelve a0
    const std::uint32_t self = argument(c, 0);
    constexpr std::uint32_t one = 0x3F800000u;
    li(c, v1, one);
    for (std::uint32_t at = 0; at < 48u; at += 4u) st32(self + at, at == 12u || at == 28u || at == 44u ? one : 0u);
    cost(c, 15);
    return return_self(c);
}
// Si el campo esta libre y [a1] no es 0, guarda a1, prende el bit 0 de las marcas y devuelve 1.
bool attach_if_free(Cpu &c, std::uint32_t field, std::uint32_t flags) {
    const std::uint32_t object = argument(c, 0);
    const std::uint32_t item = argument(c, 1);
    if (ld32(object + field) != 0u) {
        c.r[v0].d[0] = 0;
        cost(c, 5);
        return return_nothing(c);
    }
    if (ld32(item) == 0u) {
        c.r[v0].d[0] = 0;
        cost(c, 9);
        return return_nothing(c);
    }
    set32(c.r[v1], ld32(object + flags) | 1u);
    li(c, v0, 1);
    st32(object + field, item);
    st32(object + flags, c.r[v1].w[0]);
    cost(c, 14);
    return return_nothing(c);
}
bool tile_is_opaque(Cpu &c) {  // FUN_0032F2C0: 1 si el bit 15 de la media palabra +6 de la celda a1 esta apagado
    const std::uint32_t object = argument(c, 0);
    const std::uint32_t column = argument(c, 1);
    const std::uint32_t paged = (ld16(object + 10u) >> 3) & 1u;
    const std::uint32_t width = ld16(object + 2u);
    mmi::mult(c, 0, paged, width);
    set32(c.r[a2], u32(c.lo.d[0]));
    set32(c.r[v1], ld32(object + 24u) + (c.r[a2].w[0] << 3));
    const std::uint32_t cell = ld16(c.r[v1].w[0] + (column << 3) + 6u);
    c.r[v0].d[0] = (cell & 0x8000u) != 0u ? 0u : 1u;
    cost(c, 15);
    return return_nothing(c);
}
// lote 46
bool clear_entry_flags_001483E0(Cpu &c) {  // recorre los *(u16*)a0 elementos de 96 bytes en *(a0+4) y borra el u16 en +70
    const std::uint32_t list = argument(c, 0);
    set32(c.r[a2], ld32(list + 4u));
    if (c.r[a2].w[0] == 0u) {
        cost(c, 5);
        return return_nothing(c);
    }
    li(c, v1, u32(ld16(list)));
    c.r[at].d[0] = c.r[v1].d[0] != 0u ? 1u : 0u;
    if (c.r[at].d[0] == 0u) {
        li(c, a1, 0u);
        cost(c, 9);
        return return_nothing(c);
    }
    li(c, a1, 0u);
    cost(c, 7);
    for (;;) {
        set32(c.r[v1], c.r[a1].w[0] + 1u);
        st16(c.r[a2].w[0] + 70u, 0);
        li(c, a1, c.r[v1].w[0] & 0xFFFFu);
        li(c, v1, u32(ld16(list)));
        c.r[v1].d[0] = c.r[a1].sd[0] < c.r[v1].sd[0] ? 1u : 0u;
        const bool again = c.r[v1].d[0] != 0u;
        set32(c.r[a2], c.r[a2].w[0] + 96u);
        cost(c, 7);
        if (!again) break;
        if (cut_point(c, 0x001483FCu)) return true;
    }
    cost(c, 2);
    return return_nothing(c);
}
bool find_terminator_002FF0D0(Cpu &c) {  // v0 = 1 si no hay byte distinto de cero en los primeros a1 bytes de a0, 0 si lo hay
    li(c, a2, 0u);
    cost(c, 2);
    if (c.r[a1].sd[0] > 0) {
        li(c, v1, u32(ld8(c.r[a0].w[0])));
        cost(c, 2);
        for (;;) {
            set32(c.r[a0], c.r[a0].w[0] + 1u);
            const bool found = c.r[v1].d[0] != 0u;
            li(c, v0, 0u);
            cost(c, 3);
            if (found) {
                cost(c, 2);
                return return_word(c, 0u);
            }
            set32(c.r[a2], c.r[a2].w[0] + 1u);
            c.r[v0].d[0] = c.r[a2].sd[0] < c.r[a1].sd[0] ? 1u : 0u;
            cost(c, 6);
            if (c.r[v0].d[0] == 0u) break;
            li(c, v1, u32(ld8(c.r[a0].w[0])));
            if (cut_point(c, 0x002FF0E0u)) return true;
        }
    }
    cost(c, 3);
    return return_word(c, 1u);
}
bool find_empty_slot_00309218(Cpu &c) {  // indice del primer cero entre las 8 palabras de 0x4068BC, o -1
    li(c, a1, 0u);
    li(c, a2, 0x004068BCu);
    li(c, v1, ld32(0x004068BCu));
    cost(c, 4);
    for (;;) {
        set32(c.r[a2], c.r[a2].w[0] + 4u);
        c.r[v0].d[0] = c.r[a1].d[0];
        set32(c.r[a1], c.r[a1].w[0] + 1u);
        const bool empty = c.r[v1].d[0] == 0u;
        c.r[a0].d[0] = c.r[a1].sd[0] < 8 ? 1u : 0u;
        cost(c, 5);
        if (empty) {
            cost(c, 2);
            return return_word(c, c.r[v0].w[0]);
        }
        cost(c, 4);
        if (c.r[a0].d[0] == 0u) break;
        set32(c.r[v1], ld32(c.r[a2].w[0]));
        if (cut_point(c, 0x00309228u)) return true;
    }
    c.r[v0].d[0] = ~0ull;
    cost(c, 3);
    return return_word(c, 0xFFFFFFFFu);
}
bool record_is_idle_0030A490(Cpu &c) {  // registro a1 de 116 bytes en a0+4928: 0 si esta libre; si no, !(+8 < +4)
    set32(c.r[v1], argument(c, 1) * 116u);
    set32(c.r[a0], c.r[a0].w[0] + c.r[v1].w[0]);
    set32(c.r[a0], c.r[a0].w[0] + 4928u);
    const std::uint32_t record = c.r[a0].w[0];
    set32(c.r[v1], ld32(record));
    if (c.r[v1].d[0] == 0u) {
        cost(c, 12);
        return return_word(c, 0u);
    }
    set32(c.r[v1], ld32(record + 4u));
    set32(c.r[v0], ld32(record + 8u));
    const std::uint32_t result = c.r[v0].sd[0] < c.r[v1].sd[0] ? 0u : 1u;
    cost(c, 16);
    return return_word(c, result);
}
bool pack_record_doubleword(Cpu &c, unsigned third_shift, unsigned fourth_shift) {  // sd v1, 32(a0)
    const std::uint64_t low = u64(c.r[a1].w[0]);
    const std::int64_t second = i32(c.r[a2].w[0]);
    const std::int64_t third = i32(c.r[a3].w[0]);
    c.r[t1].d[0] = u64(i64(i32(low)));
    c.r[a2].d[0] = c.r[t1].d[0] | (u64(second) << 16);
    c.r[a1].d[0] = (u64(third) << third_shift) | c.r[a2].d[0];
    c.r[v1].d[0] = (u64(c.r[t0].w[0]) << fourth_shift) | c.r[a1].d[0];
    st64(argument(c, 0) + 32u, c.r[v1].d[0]);
    cost(c, 16);
    return return_nothing(c);
}
// lote 47
bool apply_to_current_entry_00150660(Cpu &c) {  // si +266 != 0: la entrada (u16 +264)-1 de la tabla en +272 recibe a1 en +128 y a1[4] en +96
    const std::uint32_t object = argument(c, 0);
    li(c, v1, u32(ld8(object + 266u)));
    if (c.r[v1].d[0] == 0u) {
        cost(c, 5);
        return return_nothing(c);
    }
    li(c, a2, u32(ld16(object + 264u)));
    set32(c.r[v1], ld32(object + 272u));
    li(c, a0, ((c.r[a2].w[0] - 1u) & 0xFFFFu) << 2);
    set32(c.r[v1], c.r[v1].w[0] + c.r[a0].w[0]);
    set32(c.r[a0], ld32(c.r[v1].w[0]));
    if (c.r[a0].w[0] == 0u) {
        cost(c, 14);
        return return_nothing(c);
    }
    st32(c.r[a0].w[0] + 128u, c.r[a1].w[0]);
    set32(c.r[v1], ld32(c.r[a1].w[0] + 16u));
    st32(c.r[a0].w[0] + 96u, c.r[v1].w[0]);
    cost(c, 17);
    return return_nothing(c);
}
bool classify_record_002FB500(Cpu &c) {  // -1 o 0 segun las palabras 4, 0, 8, 12 y 20 del registro
    const std::uint32_t record = argument(c, 0);
    set32(c.r[v1], ld32(record + 4u));
    if (c.r[v1].w[0] == 0u) {
        cost(c, 5);
        return return_word(c, 0xFFFFFFFFu);
    }
    set32(c.r[v0], ld32(record));
    if (c.r[v0].w[0] != 0u) {
        cost(c, 8);
        return return_word(c, 0u);
    }
    set32(c.r[v1], ld32(record + 8u));
    if (c.r[v1].w[0] == 0u) {
        cost(c, 11);
        return return_word(c, 0xFFFFFFFFu);
    }
    set32(c.r[v1], ld32(record + 12u));
    if (c.r[v1].sd[0] <= 0) {
        cost(c, 14);
        return return_word(c, 0xFFFFFFFFu);
    }
    set32(c.r[v1], ld32(record + 20u));
    cost(c, 17);
    return return_word(c, c.r[v1].sd[0] <= 0 ? 0u : 0xFFFFFFFFu);
}
bool find_slot_by_tag_0030F5C0(Cpu &c) {  // direccion de la ranura (64 bytes, desde +384) cuyo u8 en +24 es a1, o 0
    set32(c.r[v1], c.r[a0].w[0] + 384u);
    li(c, a3, 0u);
    li(c, v0, u32(ld8(c.r[v1].w[0] + 24u)));
    li(c, a2, 0u);
    cost(c, 5);
    for (;;) {
        const bool differs = c.r[v0].d[0] != c.r[a1].d[0];
        cost(c, 3);
        if (!differs) {
            c.r[a3].d[0] = c.r[v1].d[0];
            cost(c, 1);
            break;
        }
        set32(c.r[a2], c.r[a2].w[0] + 1u);
        if (cut_point(c, 0x0030F5D8u)) return true;
        set32(c.r[v0], c.r[a2].w[0] << 6);
        c.r[v1].d[0] = c.r[a2].sd[0] < 26 ? 1u : 0u;
        const bool end = c.r[v1].d[0] == 0u;
        set32(c.r[v0], c.r[a0].w[0] + c.r[v0].w[0]);
        cost(c, 4);
        if (end) break;
        set32(c.r[v1], c.r[v0].w[0] + 384u);
        li(c, v0, u32(ld8(c.r[v1].w[0] + 24u)));
        cost(c, 2);
    }
    c.r[v0].d[0] = c.r[a3].d[0];
    cost(c, 2);
    return return_nothing(c);
}
bool map_code_00310840(Cpu &c) {  // 192..223 -> 192, 224..239 -> 224, 189 y 191 -> 189, resto -> 0
    c.r[a1].d[0] = c.r[a0].d[0];
    li(c, v0, 192u);
    set32(c.r[v1], c.r[a1].w[0] - 192u);
    set32(c.r[a0], c.r[a1].w[0] - 224u);
    c.r[v1].d[0] = c.r[v1].d[0] < 32u ? 1u : 0u;
    c.r[a0].d[0] = c.r[a0].d[0] < 16u ? 1u : 0u;
    if (c.r[v1].d[0] != 0u) {
        cost(c, 9);
        return return_word(c, 192u);
    }
    if (c.r[a0].d[0] != 0u) {
        cost(c, 11);
        return return_word(c, 224u);
    }
    li(c, v1, 191u);
    if (c.r[a1].d[0] == 189u) {
        cost(c, 14);
        return return_word(c, 189u);
    }
    if (c.r[a1].d[0] != 191u) {
        cost(c, 16);
        return return_word(c, 0u);
    }
    cost(c, 17);
    return return_word(c, 189u);
}
bool contains_word_00321990(Cpu &c) {  // 1 si a1 esta entre las *(a0+16) palabras de *a0, 0 si no
    const std::uint32_t list = argument(c, 0);
    set32(c.r[v1], ld32(list + 16u));
    c.r[at].d[0] = c.r[v1].sd[0] > 0 ? 1u : 0u;
    li(c, a2, 0u);
    if (c.r[at].d[0] == 0u) {
        cost(c, 7);
        return return_word(c, 0u);
    }
    set32(c.r[a0], ld32(list));
    cost(c, 5);
    for (;;) {
        set32(c.r[v0], ld32(c.r[a0].w[0]));
        const bool differs = c.r[a1].d[0] != c.r[v0].d[0];
        li(c, v0, 1u);
        cost(c, 3);
        if (!differs) {
            cost(c, 4);
            return return_word(c, 1u);
        }
        set32(c.r[a2], c.r[a2].w[0] + 1u);
        c.r[v0].d[0] = c.r[a2].sd[0] < c.r[v1].sd[0] ? 1u : 0u;
        const bool again = c.r[v0].d[0] != 0u;
        set32(c.r[a0], c.r[a0].w[0] + 4u);
        cost(c, 4);
        if (!again) break;
        if (cut_point(c, 0x003219A4u)) return true;
    }
    cost(c, 3);
    return return_word(c, 0u);
}
bool swap_quadword_00321EC0(Cpu &c) {  // intercambia las cuatro palabras de a0 y a1
    const std::uint32_t x = argument(c, 0), y = argument(c, 1);
    set32(c.r[t4], ld32(x));
    set32(c.r[t0], ld32(y));
    set32(c.r[t3], ld32(x + 4u));
    set32(c.r[a3], ld32(y + 4u));
    set32(c.r[t2], ld32(x + 8u));
    set32(c.r[a2], ld32(y + 8u));
    set32(c.r[t1], ld32(x + 12u));
    set32(c.r[v1], ld32(y + 12u));
    st32(x, c.r[t0].w[0]);
    st32(x + 4u, c.r[a3].w[0]);
    st32(y, c.r[t4].w[0]);
    st32(x + 8u, c.r[a2].w[0]);
    st32(y + 4u, c.r[t3].w[0]);
    st32(x + 12u, c.r[v1].w[0]);
    st32(y + 8u, c.r[t2].w[0]);
    st32(y + 12u, c.r[t1].w[0]);
    cost(c, 17);
    return return_nothing(c);
}
// lote 48
static std::uint32_t block16_002FB668(Cpu &c) {  // a0 = a0 + a1*116 + a2*16 + 4888
    set32(c.r[a2], c.r[a2].w[0] << 4);
    set32(c.r[v0], c.r[a1].w[0] * 116u);
    set32(c.r[a0], c.r[a0].w[0] + c.r[v0].w[0] + 4888u + c.r[a2].w[0]);
    return c.r[a0].w[0];
}
bool store_block_16_002FB668(Cpu &c) {  // copia 16 bytes de *a3 a la casilla (a1, a2)
    const std::uint32_t slot = block16_002FB668(c);
    const std::uint32_t from = c.r[a3].w[0];
    ldl(c.r[v0], from + 7u);
    ldr(c.r[v0], from);
    ldl(c.r[v1], from + 15u);
    ldr(c.r[v1], from + 8u);
    sdl(c.r[v0], slot + 7u);
    sdr(c.r[v0], slot);
    sdl(c.r[v1], slot + 15u);
    sdr(c.r[v1], slot + 8u);
    cost(c, 18);
    return return_nothing(c);
}
bool load_block_16_002FB6B0(Cpu &c) {  // copia la casilla (a1, a2) a *a3
    const std::uint32_t slot = block16_002FB668(c);
    const std::uint32_t to = c.r[a3].w[0];
    ldl(c.r[v0], slot + 7u);
    ldr(c.r[v0], slot);
    ldl(c.r[v1], slot + 15u);
    ldr(c.r[v1], slot + 8u);
    sdl(c.r[v0], to + 7u);
    sdr(c.r[v0], to);
    sdl(c.r[v1], to + 15u);
    sdr(c.r[v1], to + 8u);
    cost(c, 18);
    return return_nothing(c);
}
bool find_member_00305DE0(Cpu &c) {  // de 16 elementos de 136 bytes (a0+5808) el que es a1; devuelve su pareja de 232 bytes o 0
    set32(c.r[v0], ld32(argument(c, 0) + 8120u));
    set32(c.r[a0], c.r[a0].w[0] + 5800u);
    li(c, a3, 0u);
    set32(c.r[a2], c.r[v0].w[0] + 384u);
    set32(c.r[v1], c.r[a0].w[0] + 8u);
    cost(c, 6);
    for (;;) {
        set32(c.r[a0], c.r[a0].w[0] + 136u);
        c.r[v0].d[0] = c.r[a2].d[0];
        const bool found = c.r[v1].d[0] == c.r[a1].d[0];
        set32(c.r[a2], c.r[a2].w[0] + 232u);
        cost(c, 4);
        if (found) break;
        set32(c.r[a3], c.r[a3].w[0] + 1u);
        c.r[v0].d[0] = c.r[a3].sd[0] < 16 ? 1u : 0u;
        const bool again = c.r[v0].d[0] != 0u;
        set32(c.r[v1], c.r[a0].w[0] + 8u);
        cost(c, 5);
        if (!again) {
            li(c, v0, 0u);
            cost(c, 1);
            break;
        }
        if (cut_point(c, 0x00305DF8u)) return true;
    }
    cost(c, 2);
    return return_nothing(c);
}
bool find_counted_member_00305E28(Cpu &c) {  // como 00305DE0 pero con la cantidad en bloque+376
    set32(c.r[v0], ld32(argument(c, 0) + 8120u));
    li(c, a3, 0u);
    set32(c.r[a2], ld32(c.r[v0].w[0] + 376u));
    const bool empty = c.r[a2].sd[0] <= 0;
    set32(c.r[v1], c.r[v0].w[0] + 384u);
    cost(c, 5);
    if (!empty) {
        set32(c.r[a0], c.r[a0].w[0] + 5800u);
        cost(c, 1);
        for (;;) {
            c.r[v0].d[0] = c.r[a0].d[0];
            const bool found = c.r[v1].d[0] == c.r[a1].d[0];
            set32(c.r[a0], c.r[a0].w[0] + 136u);
            cost(c, 3);
            if (found) {
                cost(c, 2);
                return return_nothing(c);
            }
            set32(c.r[a3], c.r[a3].w[0] + 1u);
            c.r[v0].d[0] = c.r[a3].sd[0] < c.r[a2].sd[0] ? 1u : 0u;
            const bool again = c.r[v0].d[0] != 0u;
            set32(c.r[v1], c.r[v1].w[0] + 232u);
            cost(c, 6);
            if (!again) break;
            if (cut_point(c, 0x00305E40u)) return true;
        }
    }
    cost(c, 3);
    return return_word(c, 0u);
}
bool current_value_0030B1C8(Cpu &c) {  // palabra de la entrada en curso de la tabla en a0+7976, o -1 si es negativa
    const std::uint32_t object = argument(c, 0);
    set32(c.r[a1], object + 7976u);
    li(c, a2, 0xFFFFFFFFu);
    set32(c.r[v1], ld32(c.r[a1].w[0] + 20u));
    set32(c.r[a0], object + c.r[v1].w[0] * 116u);
    set32(c.r[v1], ld32(c.r[a0].w[0] + 4952u));
    set32(c.r[a1], c.r[a1].w[0] + c.r[v1].w[0] * 68u);
    set32(c.r[v0], ld32(c.r[a1].w[0] + 32u));
    c.r[v1].d[0] = c.r[v0].sd[0] < 0 ? 1u : 0u;
    if (c.r[v1].d[0] != 0u) c.r[v0].d[0] = c.r[a2].d[0];
    cost(c, 18);
    return return_nothing(c);
}
bool init_record_0030D790(Cpu &c) {  // pone a cero +0/+4, +12 = a1, +16..+28 = 8 y +32 = -1
    const std::uint32_t object = argument(c, 0);
    li(c, v0, 8u);
    st32(object + 4u, 0);
    st32(object, 0);
    li(c, v1, 2u);
    st32(object + 12u, c.r[a1].w[0]);
    li(c, a1, 8u);
    st32(object + 16u, 8u);
    set32(c.r[v0], object + 28u);
    cost(c, 8);
    for (;;) {
        set32(c.r[v1], c.r[v1].w[0] - 1u);
        st32(c.r[v0].w[0], c.r[a1].w[0]);
        const bool again = c.r[v1].sd[0] >= 0;
        set32(c.r[v0], c.r[v0].w[0] - 4u);
        cost(c, 7);
        if (!again) break;
        if (cut_point(c, 0x0030D7B0u)) return true;
    }
    li(c, v0, 0xFFFFFFFFu);
    st32(c.r[a0].w[0] + 32u, c.r[v0].w[0]);
    cost(c, 3);
    return return_nothing(c);
}
bool pack_rect_0031DDF0(Cpu &c) {  // dos pares de 16 bits desplazados por a0[4]: origen en +64 y fin en +88
    const std::uint32_t object = argument(c, 0), rect = argument(c, 1);
    set32(c.r[t2], ld32(object + 4u));
    set32(c.r[t1], ld32(rect + 4u));
    set32(c.r[t0], ld32(rect));
    set32(c.r[v1], ld32(rect + 8u));
    set32(c.r[a2], ld32(rect + 12u));
    const std::uint32_t shift = c.r[t2].w[0] & 31u;
    set32(c.r[v1], (c.r[t0].w[0] + c.r[v1].w[0]) << shift);
    set32(c.r[a1], c.r[t1].w[0] << shift);
    c.r[a3].d[0] = c.r[a1].d[0] << 16;
    set32(c.r[a1], c.r[t0].w[0] << shift);
    c.r[a3].d[0] |= c.r[a1].d[0];
    set32(c.r[a1], c.r[t1].w[0] + c.r[a2].w[0]);
    st64(object + 64u, c.r[a3].d[0]);
    set32(c.r[a1], c.r[a1].w[0] << shift);
    c.r[a1].d[0] <<= 16;
    c.r[v1].d[0] |= c.r[a1].d[0];
    st64(object + 88u, c.r[v1].d[0]);
    cost(c, 18);
    return return_nothing(c);
}
bool word_at_index_003219E0(Cpu &c) {  // palabra a1 de la lista (a1 negativo cuenta desde el final), o 0 fuera de rango
    const std::uint32_t list = argument(c, 0);
    cost(c, 2);
    if (c.r[a1].sd[0] < 0) {
        set32(c.r[v0], ld32(list + 16u));
        set32(c.r[a1], c.r[a1].w[0] + c.r[v0].w[0]);
        cost(c, 3);
        if (cut_point(c, 0x003219E8u)) return true;
    }
    set32(c.r[v0], ld32(c.r[a0].w[0] + 16u));
    c.r[at].d[0] = c.r[a1].sd[0] < c.r[v0].sd[0] ? 1u : 0u;
    li(c, v0, 0u);
    cost(c, 4);
    if (c.r[at].d[0] == 0u) {
        cost(c, 2);
        return return_nothing(c);
    }
    cost(c, 2);
    if (c.r[a1].sd[0] < 0) {
        cost(c, 2);
        return return_nothing(c);
    }
    set32(c.r[v0], ld32(c.r[a0].w[0]));
    set32(c.r[v1], c.r[a1].w[0] << 2);
    set32(c.r[v0], c.r[v0].w[0] + c.r[v1].w[0]);
    set32(c.r[v0], ld32(c.r[v0].w[0]));
    cost(c, 7);
    return return_nothing(c);
}
bool queue_dma_tag_003254B0(Cpu &c) {  // agrega 16 bytes a la lista en a0+32: etiqueta (direccion a1, a2/16 qwords) y 0x13000000
    const std::uint32_t object = argument(c, 0);
    c.r[v1].d[0] = u64(c.r[a1].w[0]);
    c.r[a3].d[0] = c.r[v1].d[0] << 32;
    set32(c.r[v1], u32(i32(c.r[a2].w[0]) >> 4));
    set32(c.r[a1], c.r[v1].w[0]);
    c.r[a2].d[0] = c.r[a3].d[0] | 0x50000000u | c.r[a1].d[0];
    set32(c.r[v1], ld32(object + 32u));
    li(c, a1, 0x13000000u);
    st64(c.r[v1].w[0], c.r[a2].d[0]);
    set32(c.r[v1], ld32(object + 32u));
    st64(c.r[v1].w[0] + 8u, c.r[a1].d[0]);
    set32(c.r[v1], ld32(object + 32u));
    set32(c.r[v1], c.r[v1].w[0] + 16u);
    st32(object + 32u, c.r[v1].w[0]);
    cost(c, 18);
    return return_nothing(c);
}
bool construct_0013F640(Cpu &c) {  // tabla en +12, escala 1.0 en +20 y el resto a cero; devuelve a0
    const std::uint32_t object = argument(c, 0);
    li(c, v0, dato::tv_base_subobjeto_con_matriz);
    li(c, a1, dato::tv_objeto_con_partes);
    st32(object + 12u, dato::tv_base_subobjeto_con_matriz);
    li(c, v1, f32(1.0f));
    st32(object, 0);
    c.r[v0].d[0] = c.r[a0].d[0];
    st32(object + 4u, 0);
    st32(object + 8u, 0);
    st32(object + 12u, dato::tv_objeto_con_partes);
    st32(object + 16u, 0);
    st32(object + 20u, f32(1.0f));
    st32(object + 24u, 0);
    st32(object + 28u, 0);
    st32(object + 40u, 0);
    st32(object + 36u, 0);
    st8(object + 32u, 0);
    cost(c, 19);
    return return_nothing(c);
}
// lote 49
bool toggle_query_00303E60(Cpu &c) {  // segun a1 (0..3), si la casilla de a0+2564 esta en cero; 1 para los demas
    const std::uint64_t mode = c.r[a1].d[0];
    set32(c.r[a0], c.r[a0].w[0] + 2564u);
    const std::uint32_t base = c.r[a0].w[0];
    std::uint32_t field = 0;
    if (mode == 2u) { field = base + 12u; cost(c, 7); }
    else if (mode < 3u) {
        if (mode == 1u) { field = base + 8u; cost(c, 12); }
        else { li(c, v0, 1u); cost(c, 13); return return_nothing(c); }
    } else if (mode == 3u) { field = base + 16u; cost(c, 11); }
    else { li(c, v0, 1u); cost(c, 10); return return_nothing(c); }
    li(c, v0, ld32(field) == 0u ? 1u : 0u);
    return return_nothing(c);
}
bool sector_of_003064F0(Cpu &c) {  // sector de a1 dentro del bloque que describe a0; 0 si a1 es el final
    const std::uint32_t object = c.r[a0].w[0];
    li(c, a3, object);
    li(c, v1, 0x0FFFFFFFu);
    set32(c.r[a2], ld32(object + 4u));
    set32(c.r[a0], (ld32(object + 8u) << 4) + c.r[a2].w[0] + 16u);
    c.r[a0].d[0] &= c.r[v1].d[0];
    const bool end = c.r[a1].d[0] == c.r[a0].d[0];
    li(c, v0, 0u);
    if (end) { cost(c, 13); return return_nothing(c); }
    set32(c.r[v0], ld32(object));
    set32(c.r[v0], c.r[a1].w[0] - c.r[v0].w[0]);
    set32(c.r[a0], c.r[v0].w[0] + 2047u);
    li(c, v1, c.r[v0].sd[0] < 0 ? 1u : 0u);
    if (c.r[v1].d[0] != 0u) c.r[v0].d[0] = c.r[a0].d[0];
    set32(c.r[v0], u32(i32(c.r[v0].w[0]) >> 11));
    cost(c, 19);
    return return_nothing(c);
}
bool average_0030E4D0(Cpu &c) {  // promedio entero de las a0[16] palabras que empiezan en a0+24
    set32(c.r[a1], ld32(argument(c, 0) + 16u));
    const bool any = c.r[a1].sd[0] > 0;
    li(c, a2, 0u);
    cost(c, 3);
    if (any) {
        set32(c.r[a0], c.r[a0].w[0] + 24u);
        c.r[v1].d[0] = c.r[a1].d[0];
        cost(c, 3);
        for (;;) {
            set32(c.r[v0], ld32(c.r[a0].w[0]));
            set32(c.r[a0], c.r[a0].w[0] + 4u);
            set32(c.r[v1], c.r[v1].w[0] - 1u);
            set32(c.r[a2], c.r[a2].w[0] + c.r[v0].w[0]);
            cost(c, 7);
            if (c.r[v1].d[0] == 0u) break;
            if (cut_point(c, 0x0030E4E8u)) return true;
        }
    }
    mmi::div(c, 0, c.r[a2].w[0], c.r[a1].w[0]);
    cost(c, 3);
    if (c.r[a1].d[0] == 0u) breakpoint(c, 0x0030E50Cu);  // division por cero: el break del original
    c.r[v0].d[0] = c.lo.d[0];
    cost(c, 3);
    return return_nothing(c);
}
// lote 50
bool merge_field_0031D610(Cpu &c) {  // copia al campo de bits 47..57 de la palabra doble +16 sus bits 47..57 OR a1
    const std::uint32_t object = c.r[a0].w[0];
    c.r[a3].d[0] = u64(i64(c.r[a1].sw[0]));
    c.r[a2].d[0] = ld64(object + 16u);
    c.r[v1].d[0] = 0xFC007FFFFFFFFFFFull;
    c.r[v1].d[0] &= c.r[a2].d[0];
    c.r[a1].d[0] = (((c.r[a2].d[0] << 6) >> 53) | c.r[a3].d[0]) & 2047u;
    c.r[a1].d[0] <<= 47;
    c.r[v1].d[0] |= c.r[a1].d[0];
    st64(object + 16u, c.r[v1].d[0]);
    cost(c, 19);
    return return_nothing(c);
}
bool element_of_0032F7A0(Cpu &c) {  // copia tres decimales del elemento (fila, a2) de la tabla que describe a1 a a0
    const std::uint32_t object = c.r[a1].w[0];
    li(c, a3, ld16(object + 10u));
    li(c, v1, ld16(object + 4u));
    li(c, t0, ld16(object + 6u));
    c.r[a3].d[0] &= 1u;
    mmi::mult(c, 0, c.r[a3].w[0], c.r[v1].w[0]);
    set32(c.r[v1], c.lo.w[0]);
    mmi::mult(c, 0, c.r[t0].w[0], c.r[v1].w[0]);
    set32(c.r[a3], c.lo.w[0]);
    set32(c.r[v1], ld32(object + 12u));
    set32(c.r[a1], c.r[a3].w[0] << 4);
    set32(c.r[a1], c.r[v1].w[0] + c.r[a1].w[0]);
    mmi::mult(c, 1, c.r[a2].w[0], c.r[t0].w[0]);
    set32(c.r[v1], c.lo.w[2]);
    set32(c.r[v1], c.r[v1].w[0] << 4);
    set32(c.r[v1], c.r[a1].w[0] + c.r[v1].w[0]);
    const std::uint32_t element = c.r[v1].w[0], out = c.r[a0].w[0];
    c.f[2] = ld32(element);
    c.f[1] = ld32(element + 4u);
    c.f[0] = ld32(element + 8u);
    st32(out, c.f[2]);
    st32(out + 4u, c.f[1]);
    st32(out + 8u, c.f[0]);
    cost(c, 19);
    return return_nothing(c);
}
bool set_child_value_001506B0(Cpu &c) {  // pone a1 en +80 de cada hijo no nulo de la lista (+272, cuenta +264)
    const std::uint32_t object = c.r[a0].w[0];
    li(c, v1, ld16(object + 264u));
    c.r[1].d[0] = c.r[v1].sd[0] > 0 ? 1u : 0u;
    li(c, a3, 0u);
    cost(c, 4);
    if (c.r[1].d[0] != 0u) {
        for (;;) {
            set32(c.r[v1], ld32(object + 272u));
            c.r[a2].d[0] = c.r[a3].d[0] & 0xFFFFu;
            set32(c.r[a2], c.r[a2].w[0] << 2);
            set32(c.r[v1], c.r[v1].w[0] + c.r[a2].w[0]);
            set32(c.r[v1], ld32(c.r[v1].w[0]));
            cost(c, 7);
            if (c.r[v1].d[0] != 0u) {
                st32(c.r[v1].w[0] + 80u, c.r[a1].w[0]);
                cost(c, 1);
            }
            set32(c.r[v1], c.r[a3].w[0] + 1u);
            c.r[a3].d[0] = c.r[v1].d[0] & 0xFFFFu;
            li(c, v1, ld16(object + 264u));
            c.r[v1].d[0] = c.r[a3].sd[0] < c.r[v1].sd[0] ? 1u : 0u;
            cost(c, 6);
            if (c.r[v1].d[0] == 0u) break;
            if (cut_point(c, 0x001506C0u)) return true;
        }
    }
    cost(c, 2);
    return return_nothing(c);
}
bool copy_settings_00303710(Cpu &c) {  // vuelca a la estructura de a1 los campos +16..+44 y el byte +84 de a0
    const std::uint32_t from = c.r[a0].w[0], to = c.r[a1].w[0];
    set32(c.r[v0], ld32(from + 16u));
    st32(to, c.r[v0].w[0]);
    set32(c.r[v1], ld32(from + 28u));
    st32(to + 4u, c.r[v1].w[0]);
    set32(c.r[v0], ld32(from + 32u));
    st32(to + 8u, c.r[v0].w[0]);
    set32(c.r[v1], ld32(from + 36u));
    st32(to + 12u, c.r[v1].w[0]);
    set32(c.r[v0], ld32(from + 40u));
    st32(to + 16u, c.r[v0].w[0]);
    set32(c.r[v1], ld32(from + 44u));
    st32(to + 20u, c.r[v1].w[0]);
    set32(c.r[a2], ld32(from + 20u));
    st32(to + 24u, c.r[a2].w[0]);
    li(c, v0, ld8(from + 84u));
    st16(to + 30u, 0u);
    set32(c.r[v0], u32(i8(c.r[v0].w[0])));
    st16(to + 28u, u16(c.r[v0].w[0]));
    cost(c, 20);
    return return_nothing(c);
}
bool direction_code_0030C5F8(Cpu &c) {  // 1 si +72 es 4, -4, 6 o -6; si no, deja -1 en *a1, 1 en *a2 y devuelve 0
    set32(c.r[v1], ld32(c.r[a0].w[0] + 72u));
    const std::int64_t value = c.r[v1].sd[0];
    li(c, v0, 4u);
    if (value == 4) { li(c, v0, 1u); cost(c, 6); return return_nothing(c); }
    li(c, v0, 0xFFFFFFFCu);
    if (value == -4) { li(c, v0, 1u); cost(c, 9); return return_nothing(c); }
    li(c, v0, 6u);
    if (value == 6) { li(c, v0, 1u); cost(c, 12); return return_nothing(c); }
    li(c, v0, 0xFFFFFFFAu);
    li(c, v1, 0xFFFFFFFFu);
    if (value == -6) { li(c, v0, 1u); cost(c, 15); return return_nothing(c); }
    li(c, a0, 1u);
    st32(c.r[a1].w[0], c.r[v1].w[0]);
    li(c, v0, 0u);
    st32(c.r[a2].w[0], c.r[a0].w[0]);
    cost(c, 18);
    return return_nothing(c);
}
// lote 51
static std::uint64_t sext_word(std::uint64_t value) { return u64(i64(i32(value))); }
bool construct_00316D30(Cpu &c) {  // tabla en +64, a1 en +48, ceros y 1.0 en +12, +28 y +44; devuelve el objeto
    const std::uint32_t object = c.r[a0].w[0];
    li(c, v0, 0x004CBE70u);
    li(c, v1, f32(1.0f));
    st32(object + 48u, c.r[a1].w[0]);
    st32(object + 64u, 0x004CBE70u);
    st32(object, 0u);
    c.r[v0].d[0] = c.r[a0].d[0];
    st32(object + 4u, 0u);
    st32(object + 8u, 0u);
    st32(object + 12u, f32(1.0f));
    st32(object + 16u, 0u);
    st32(object + 20u, 0u);
    st32(object + 24u, 0u);
    st32(object + 28u, f32(1.0f));
    st32(object + 44u, f32(1.0f));
    st32(object + 32u, 0u);
    st32(object + 36u, 0u);
    st32(object + 40u, 0u);
    st8(object + 52u, 0u);
    cost(c, 20);
    return return_nothing(c);
}
bool merge_field_0031CA10(Cpu &c) {  // en *(a0+36): el campo de bits 47..57 pasa a ser (el actual OR a1)
    li(c, a2, ld32(c.r[a0].w[0] + 36u));
    c.r[a1].d[0] = sext_word(c.r[a1].d[0]);
    const std::uint32_t target = c.r[a2].w[0];
    const std::uint64_t old = ld64(target);
    c.r[a0].d[0] = ((((old << 6) >> 53) | c.r[a1].d[0]) & 2047u) << 47;
    c.r[v1].d[0] = (old & 0xFC007FFFFFFFFFFFull) | c.r[a0].d[0];
    st64(target, c.r[v1].d[0]);
    cost(c, 20);
    return return_nothing(c);
}
bool clear_field_bits_0031D5C0(Cpu &c) {  // en +16: apaga en el campo de bits 47..57 los bits de a1
    const std::uint32_t object = c.r[a0].w[0];
    c.r[a3].d[0] = sext_word(~c.r[a1].d[0]);
    c.r[a2].d[0] = ld64(object + 16u);
    c.r[a1].d[0] = (((c.r[a2].d[0] << 6) >> 53) & c.r[a3].d[0] & 2047u) << 47;
    c.r[v1].d[0] = (c.r[a2].d[0] & 0xFC007FFFFFFFFFFFull) | c.r[a1].d[0];
    st64(object + 16u, c.r[v1].d[0]);
    cost(c, 20);
    return return_nothing(c);
}
bool pack_fields_00327AB0(Cpu &c) {  // junta a1, a2<<2, a3<<4, t0<<6 y t1<<32 en la palabra doble +32
    const std::uint32_t object = c.r[a0].w[0];
    c.r[t2].d[0] = sext_word(c.r[a1].d[0]);
    const std::uint64_t third = sext_word(c.r[a3].d[0]), second = sext_word(c.r[a2].d[0]);
    c.r[a2].d[0] = c.r[t2].d[0] | (second << 2);
    c.r[a1].d[0] = (third << 4) | c.r[a2].d[0];
    c.r[a1].d[0] |= sext_word(c.r[t0].d[0]) << 6;
    c.r[v1].d[0] = (sext_word(c.r[t1].d[0]) << 32) | c.r[a1].d[0];
    st64(object + 32u, c.r[v1].d[0]);
    cost(c, 20);
    return return_nothing(c);
}
bool pack_fields_00327E60(Cpu &c) {  // en +32 conserva los bits 14 en adelante y pone a1, a2<<1, a3<<4 y t0<<12
    const std::uint32_t object = c.r[a0].w[0];
    c.r[t1].d[0] = sext_word(c.r[a1].d[0]);
    const std::uint64_t third = sext_word(c.r[a3].d[0]), second = sext_word(c.r[a2].d[0]);
    const std::uint64_t fourth = sext_word(c.r[t0].d[0]) << 12;
    c.r[t0].d[0] = ld64(object + 32u);
    c.r[a3].d[0] = c.r[t1].d[0] | (c.r[t0].d[0] & 0xFFFFFFFFFFFFC000ull);
    c.r[a2].d[0] = (second << 1) | c.r[a3].d[0];
    c.r[a1].d[0] = (third << 4) | c.r[a2].d[0];
    c.r[v1].d[0] = fourth | c.r[a1].d[0];
    st64(object + 32u, c.r[v1].d[0]);
    cost(c, 20);
    return return_nothing(c);
}
// lote 52
static std::uint64_t field_outside_47_57() { return 0xFC007FFFFFFFFFFFull; }
bool clear_field_48_003195D0(Cpu &c) {  // en +48: apaga en el campo de bits 47..57 los bits de a1 y sus 3 bajos quedan
    const std::uint32_t object = c.r[a0].w[0];
    c.r[a3].d[0] = sext_word(~c.r[a1].d[0] | 7u);
    c.r[a2].d[0] = ld64(object + 48u);
    c.r[a1].d[0] = ((((c.r[a2].d[0] << 6) >> 53) & c.r[a3].d[0]) & 2047u) << 47;
    c.r[v1].d[0] = (c.r[a2].d[0] & field_outside_47_57()) | c.r[a1].d[0];
    st64(object + 48u, c.r[v1].d[0]);
    cost(c, 21);
    return return_nothing(c);
}
bool set_field_48_00319630(Cpu &c) {  // en +48: el campo de bits 47..57 pasa a ser (el actual OR a1 sin sus 3 bajos)
    const std::uint32_t object = c.r[a0].w[0];
    c.r[a3].d[0] = sext_word(c.r[a1].d[0] & ~7ull);
    c.r[a2].d[0] = ld64(object + 48u);
    c.r[a1].d[0] = ((((c.r[a2].d[0] << 6) >> 53) | c.r[a3].d[0]) & 2047u) << 47;
    c.r[v1].d[0] = (c.r[a2].d[0] & field_outside_47_57()) | c.r[a1].d[0];
    st64(object + 48u, c.r[v1].d[0]);
    cost(c, 21);
    return return_nothing(c);
}
bool construct_00319D60(Cpu &c) {  // tabla en +0, ceros en el resto; devuelve el objeto
    const std::uint32_t object = c.r[a0].w[0];
    li(c, v0, 0x004CC000u);
    st32(object + 4u, 0u);
    st32(object + 8u, 0u);
    st32(object, c.r[v0].w[0]);
    c.r[v0].d[0] = c.r[a0].d[0];
    for (std::uint32_t at = 12u; at <= 24u; at += 4u) st32(object + at, 0u);
    for (std::uint32_t at = 28u; at <= 38u; at += 2u) st16(object + at, 0u);
    for (std::uint32_t at = 40u; at <= 43u; ++at) st8(object + at, 0u);
    cost(c, 21);
    return return_nothing(c);
}
bool clear_field_0031C9B0(Cpu &c) {  // en *(a0+36): apaga en el campo de bits 47..57 los bits de a1
    li(c, a2, ld32(c.r[a0].w[0] + 36u));
    c.r[a1].d[0] = sext_word(~c.r[a1].d[0]);
    const std::uint32_t target = c.r[a2].w[0];
    const std::uint64_t old = ld64(target);
    c.r[a0].d[0] = ((((old << 6) >> 53) & c.r[a1].d[0]) & 2047u) << 47;
    c.r[v1].d[0] = (old & field_outside_47_57()) | c.r[a0].d[0];
    st64(target, c.r[v1].d[0]);
    cost(c, 21);
    return return_nothing(c);
}
bool pack_fields_00328270(Cpu &c) {  // en +32: a1 en los 32 bajos, a2 desde el bit 19, a3 en los 32 altos
    const std::uint32_t object = c.r[a0].w[0];
    c.r[t0].d[0] = sext_word(c.r[a1].d[0]);
    const std::uint64_t high = sext_word(c.r[a3].d[0]);
    c.r[t1].d[0] = ld64(object + 32u);
    c.r[a1].d[0] = sext_word(c.r[a2].d[0]) << 19;
    c.r[a3].d[0] = 0xFFFFF00000000000ull;
    c.r[a2].d[0] = (c.r[t1].d[0] & 0xFFFFF000FFE7FFFEull) | c.r[t0].d[0];
    c.r[a1].d[0] |= c.r[a2].d[0];
    c.r[v1].d[0] = (high << 32) | c.r[a1].d[0];
    st64(object + 32u, c.r[v1].d[0]);
    cost(c, 21);
    return return_nothing(c);
}
bool copy_layout_002F8F20(Cpu &c) {  // copia las 7 palabras de a0 a 0x00521710, con tres redondeadas a 32
    const std::uint32_t source = c.r[a0].w[0];
    li(c, v1, ld32(source));
    li(c, a1, 0x00521710u);
    li(c, v0, ld32(source + 8u));
    st32(0x00521710u, c.r[v1].w[0]);
    li(c, a2, 0xFFFFFFE0u);
    li(c, v0, (c.r[v0].w[0] + 31u) & ~31u);
    li(c, v1, ld32(source + 4u));
    st32(0x00521718u, c.r[v0].w[0]);
    st32(0x00521714u, c.r[v1].w[0]);
    li(c, v0, ld32(source + 24u));
    li(c, v1, ld32(source + 12u));
    li(c, v0, c.r[v0].w[0] + 31u);
    st32(0x0052171Cu, c.r[v1].w[0]);
    li(c, v0, c.r[v0].w[0] & ~31u);
    st32(0x00521728u, c.r[v0].w[0]);
    li(c, v1, ld32(source + 16u));
    st32(0x00521720u, c.r[v1].w[0]);
    li(c, v0, ld32(source + 20u));
    st32(0x00521724u, c.r[v0].w[0]);
    cost(c, 22);
    return return_nothing(c);
}
bool build_quad_0031D7D0(Cpu &c) {  // cuatro coordenadas (x,y,ancho,alto de a1) escaladas por *(a0+4), en +64, +88, +112 y +136
    const std::uint32_t object = c.r[a0].w[0], source = c.r[a1].w[0];
    const std::uint32_t shift = ld32(object + 4u), y = ld32(source + 4u), x = ld32(source), width = ld32(source + 8u), height = ld32(source + 12u);
    const auto wide = [](std::uint32_t value) { return sext_word(value); };
    li(c, t2, shift);
    li(c, t1, y);
    const std::uint32_t s = shift & 31u;
    const std::uint64_t left = wide(x << s), top = wide(y << s), right = wide((x + width) << s), bottom = wide((y + height) << s);
    const std::uint64_t high = top << 16, low = bottom << 16;
    li(c, t0, u32(right));
    c.r[a2].d[0] = high;
    c.r[a3].d[0] = bottom;
    c.r[a1].d[0] = left | low;
    c.r[v1].d[0] = right | low;
    st64(object + 64u, left | high);
    st64(object + 88u, right | high);
    st64(object + 112u, left | low);
    st64(object + 136u, right | low);
    cost(c, 22);
    return return_nothing(c);
}
// lote 53
bool compatible_00303CA8(Cpu &c) {  // segun el modo de *(a0+8120)+116: igualdad (modo 3) o a1 en 2..3 (modo 2)
    const std::uint32_t holder = ld32(c.r[a0].w[0] + 8120u);
    const std::uint64_t asked = c.r[a1].d[0];
    c.r[a0].d[0] = asked;
    li(c, v1, 3u);
    li(c, a2, 0u);
    li(c, a1, ld32(holder + 116u));
    if (c.r[a1].d[0] == c.r[v1].d[0]) {
        c.r[a2].d[0] = (asked ^ c.r[a1].d[0]) == 0u ? 1u : 0u;
        c.r[v0].d[0] = c.r[a2].d[0];
        cost(c, 12);
    } else if (c.r[a1].d[0] >= 4u) {
        c.r[v0].d[0] = c.r[a2].d[0];
        cost(c, 11);
    } else {
        li(c, v0, 2u);
        if (c.r[a1].d[0] != 2u) {
            c.r[v0].d[0] = c.r[a2].d[0];
            cost(c, 14);
        } else if (u32(c.r[a0].w[0] - 2u) < 2u) {
            li(c, a2, 1u);
            c.r[v0].d[0] = c.r[a2].d[0];
            cost(c, 19);
        } else {
            c.r[v0].d[0] = c.r[a2].d[0];
            cost(c, 18);
        }
    }
    return return_nothing(c);
}
bool write_quadword_003255F0(Cpu &c) {  // escribe dos palabras dobles armadas con a1..a3 y t0 en *(a0+32) y avanza 16
    const std::uint32_t object = c.r[a0].w[0];
    const std::uint64_t low = u32(c.r[a1].w[0]);
    c.r[t1].d[0] = low << 32;
    c.r[a2].d[0] = sext_word(u32(i32(c.r[a2].w[0]) >> 4));
    c.r[a1].d[0] = (u64(u32(c.r[t0].w[0])) << 32) |
                   u32(c.r[a3].w[0]);
    c.r[a3].d[0] = c.r[t1].d[0] | 0x30000000ull;
    c.r[a2].d[0] |= c.r[a3].d[0];
    st64(ld32(object + 32u), c.r[a2].d[0]);
    st64(ld32(object + 32u) + 8u, c.r[a1].d[0]);
    li(c, v1, ld32(object + 32u) + 16u);
    st32(object + 32u, c.r[v1].w[0]);
    cost(c, 23);
    return return_nothing(c);
}
// lote 55
bool pack_tag_00328160(Cpu &c) {  // junta a1 (<<4), a2 (<<14), a3 (<<24) y t0 (<<34) en el campo de 64 bits +64
    const std::uint32_t object = c.r[a0].w[0];
    c.r[t1].d[0] = sext_word(c.r[a1].d[0]) << 4;
    const std::uint64_t second = sext_word(c.r[a2].d[0]) << 14, third = sext_word(c.r[a3].d[0]) << 24;
    const std::uint64_t fourth = sext_word(c.r[t0].d[0]) << 34;
    c.r[t2].d[0] = ld64(object + 64u);
    c.r[t0].d[0] = 0xFFFFF00000000000ull;
    c.r[a3].d[0] = (c.r[t2].d[0] & (0xFFFFF00000000000ull | 15u)) | c.r[t1].d[0];
    c.r[a2].d[0] = second | c.r[a3].d[0];
    c.r[a1].d[0] = third | c.r[a2].d[0];
    c.r[v1].d[0] = fourth | c.r[a1].d[0];
    st64(object + 64u, c.r[v1].d[0]);
    cost(c, 24);
    return return_nothing(c);
}
bool pack_tag_00328390(Cpu &c) {  // junta a1 (bits 0-1), a2 (<<14), a3 (<<20), t0 (<<26) y t1 (<<30) en el campo de 64 bits +48
    const std::uint32_t object = c.r[a0].w[0];
    const std::uint64_t first = sext_word(c.r[a1].d[0]), second = sext_word(c.r[a2].d[0]) << 14;
    const std::uint64_t third = sext_word(c.r[a3].d[0]) << 20, fourth = sext_word(c.r[t0].d[0]) << 26;
    const std::uint64_t fifth = sext_word(c.r[t1].d[0]) << 30;
    c.r[t2].d[0] = first;
    c.r[t1].d[0] = ld64(object + 48u);
    c.r[t0].d[0] = first | (c.r[t1].d[0] & 0xFFFFFFFC00000000ull);
    c.r[a3].d[0] = second | c.r[t0].d[0];
    c.r[a2].d[0] = third | c.r[a3].d[0];
    c.r[a1].d[0] = fourth | c.r[a2].d[0];
    c.r[v1].d[0] = fifth | c.r[a1].d[0];
    st64(object + 48u, c.r[v1].d[0]);
    cost(c, 25);
    return return_nothing(c);
}
bool offset_in_ranges_00301A58(Cpu &c) {  // desplazamiento de a1 dentro de dos tramos (base, largo) de a0; 0 si no cae en ninguno
    const std::uint32_t table = c.r[a0].w[0];
    const std::uint64_t at_value = c.r[a1].d[0];
    c.r[a3].d[0] = c.r[a0].d[0];
    c.r[a2].d[0] = at_value;
    li(c, v1, ld32(table));
    const bool below = at_value < c.r[v1].d[0];
    c.r[v0].d[0] = below ? 1u : 0u;
    c.r[a0].d[0] = sext_word(at_value - c.r[v1].d[0]);
    int cycles = 6;
    bool first = false;
    if (!below) {
        li(c, v0, ld32(table + 4u));
        c.r[v0].d[0] = sext_word(c.r[v1].d[0] + c.r[v0].d[0]);
        first = at_value < c.r[v0].d[0];
        c.r[v0].d[0] = first ? 1u : 0u;
        cycles += 5;
    }
    if (!first) {
        li(c, a1, ld32(table + 8u));
        const bool before = at_value < c.r[a1].d[0];
        c.r[v0].d[0] = before ? 1u : 0u;
        c.r[a0].d[0] = 0u;
        cycles += 4;
        if (!before) {
            li(c, v0, ld32(table + 12u));
            c.r[v0].d[0] = sext_word(c.r[a1].d[0] + c.r[v0].d[0]);
            const bool inside = at_value < c.r[v0].d[0];
            c.r[v0].d[0] = inside ? 1u : 0u;
            cycles += 5;
            if (inside) {
                li(c, v1, ld32(table + 4u));
                c.r[v0].d[0] = sext_word(at_value - c.r[a1].d[0]);
                c.r[a0].d[0] = sext_word(c.r[v0].d[0] + c.r[v1].d[0]);
                cycles += 3;
            }
        }
    }
    c.r[v0].d[0] = c.r[a0].d[0];
    cost(c, cycles + 2);
    return leave(c);
}
bool set_window_003168E0(Cpu &c) {  // guarda a1-a3 y t0-t1 y arma las tres etiquetas de +96..+104
    const std::uint32_t object = c.r[a0].w[0];
    li(c, v1, 0x00480000u);
    st32(object + 72u, c.r[a1].w[0]);
    li(c, v1, ld32(0x00478CE0u));
    st32(object + 80u, c.r[a3].w[0]);
    const bool small = c.r[a2].d[0] < c.r[v1].d[0];
    c.r[1].d[0] = small ? 1u : 0u;
    st32(object + 76u, c.r[a2].w[0]);
    st32(object + 84u, small ? 0u : c.r[t0].w[0]);
    st32(object + 88u, small ? 0u : c.r[t1].w[0]);
    li(c, v1, 0x00480000u);
    li(c, a2, ld32(object + 72u));
    li(c, a1, ld32(dato::color_cero_por_defecto));
    li(c, a3, 0x14000000u);
    st32(object + 108u, 0u);
    c.r[a2].d[0] |= c.r[a3].d[0];
    li(c, v1, ld32(object + 76u));
    c.r[a1].d[0] |= c.r[a3].d[0];
    st32(object + 96u, c.r[a2].w[0]);
    st32(object + 100u, c.r[a1].w[0]);
    c.r[v1].d[0] |= c.r[a3].d[0];
    st32(object + 104u, c.r[v1].w[0]);
    cost(c, 7 + (small ? 3 : 2) + 13);
    return return_nothing(c);
}
bool forward_00150270_to_14f5c0(Cpu &c, std::uint32_t depth) {
    li(c, a0, argument(c, 0) - 288u);
    return leave_to(c, 0x0014F5C0u, 2, depth);
}
bool forward_0018aa20_to_3216b0(Cpu &c, std::uint32_t depth) {
    li(c, a0, argument(c, 0) - 32u);
    return leap_to(c, 0x003216B0u, 2, depth);
}
bool forward_00220e80_to_220630(Cpu &c, std::uint32_t depth) {
    li(c, a0, argument(c, 0) - 288u);
    return leave_to(c, 0x00220630u, 2, depth);
}
bool forward_00314bb0_to_2ce8e8(Cpu &c, std::uint32_t depth) {
    li(c, a0, argument(c, 1) & 255u);
    return leave_to(c, 0x002CE8E8u, 2, depth);
}
bool forward_00314bd0_to_10f480(Cpu &c, std::uint32_t depth) {
    li(c, a0, ld32(argument(c, 0) + 32u));
    return leave_to(c, 0x0010F480u, 2, depth);
}
bool forward_00314be0_to_10f4a0(Cpu &c, std::uint32_t depth) {
    li(c, a0, ld32(argument(c, 0) + 32u));
    return leave_to(c, 0x0010F4A0u, 2, depth);
}
bool forward_00318bc0_to_3219e0(Cpu &c, std::uint32_t depth) {
    li(c, a0, ld32(argument(c, 0) + 0u));
    return leap_to(c, 0x003219E0u, 2, depth);
}
bool forward_0031ebc0_to_31e4b0(Cpu &c, std::uint32_t depth) {
    li(c, a0, argument(c, 0) - 112u);
    return leave_to(c, 0x0031E4B0u, 2, depth);
}
bool forward_0031ebd0_to_31e840(Cpu &c, std::uint32_t depth) {
    li(c, a0, argument(c, 0) - 256u);
    return leave_to(c, 0x0031E840u, 2, depth);
}
bool forward_0031ec10_to_31e710(Cpu &c, std::uint32_t depth) {
    li(c, a0, argument(c, 0) - 272u);
    return leave_to(c, 0x0031E710u, 2, depth);
}
bool forward_0031ed20_to_10f380(Cpu &c, std::uint32_t depth) {
    return leave_to(c, 0x0010F380u, 2, depth);
}
bool forward_003203b0_to_31fc80(Cpu &c, std::uint32_t depth) {
    li(c, a0, argument(c, 0) - 144u);
    return leave_to(c, 0x0031FC80u, 2, depth);
}
bool forward_003203d0_to_31f9c0(Cpu &c, std::uint32_t depth) {
    li(c, a0, argument(c, 0) - 148u);
    return leave_to(c, 0x0031F9C0u, 2, depth);
}
bool forward_003203f0_to_31f700(Cpu &c, std::uint32_t depth) {
    li(c, a0, argument(c, 0) - 152u);
    return leave_to(c, 0x0031F700u, 2, depth);
}
bool forward_00324980_to_324790(Cpu &c, std::uint32_t depth) {
    li(c, a0, argument(c, 0) - 64u);
    return leave_to(c, 0x00324790u, 2, depth);
}
bool forward_0032fb00_to_32e750(Cpu &c, std::uint32_t depth) {
    li(c, a0, argument(c, 0) - 32u);
    return leave_to(c, 0x0032E750u, 2, depth);
}
bool forward_0031ebf0_to_31e630(Cpu &c, std::uint32_t depth) {
    li(c, a0, argument(c, 0) - 260u);
    return leave_to(c, 0x0031E630u, 2, depth);
}
bool forward_0031ed30_to_10f280(Cpu &c, std::uint32_t depth) {
    move(c, a1, a0);
    li(c, a0, ld32(argument(c, 0) + 48u));
    return leave_to(c, 0x0010F280u, 3, depth);
}
bool forward_0014ca80_to_148690(Cpu &c, std::uint32_t depth) {
    li(c, t9, ld32(argument(c, 0) + 12u));
    li(c, a0, argument(c, 0) - 68u);
    li(c, a0, argument(c, 0) + c.r[t9].w[0]);
    return leave_to(c, 0x00148690u, 4, depth);
}
bool forward_0014eb50_to_14da00(Cpu &c, std::uint32_t depth) {
    li(c, t9, ld32(argument(c, 1) + 280u));
    li(c, a1, argument(c, 1) - 48u);
    li(c, a1, argument(c, 1) + c.r[t9].w[0]);
    return leave_to(c, 0x0014DA00u, 4, depth);
}
bool forward_0014eb60_to_14da30(Cpu &c, std::uint32_t depth) {
    li(c, t9, ld32(argument(c, 0) + 280u));
    li(c, a0, argument(c, 0) - 48u);
    li(c, a0, argument(c, 0) + c.r[t9].w[0]);
    return leave_to(c, 0x0014DA30u, 4, depth);
}
bool forward_0014ebb0_to_14e390(Cpu &c, std::uint32_t depth) {
    li(c, t9, ld32(argument(c, 0) + 416u));
    li(c, a0, argument(c, 0) - 336u);
    li(c, a0, argument(c, 0) + c.r[t9].w[0]);
    return leave_to(c, 0x0014E390u, 4, depth);
}
bool forward_0015b4a0_to_159ef0(Cpu &c, std::uint32_t depth) {
    li(c, t9, ld32(argument(c, 1) + 280u));
    li(c, a1, argument(c, 1) - 112u);
    li(c, a1, argument(c, 1) + c.r[t9].w[0]);
    return leave_to(c, 0x00159EF0u, 4, depth);
}
bool forward_0015b4b0_to_159f20(Cpu &c, std::uint32_t depth) {
    li(c, t9, ld32(argument(c, 0) + 280u));
    li(c, a0, argument(c, 0) - 112u);
    li(c, a0, argument(c, 0) + c.r[t9].w[0]);
    return leave_to(c, 0x00159F20u, 4, depth);
}
bool forward_0015b4f0_to_15a3d0(Cpu &c, std::uint32_t depth) {
    li(c, t9, ld32(argument(c, 0) + 416u));
    li(c, a0, argument(c, 0) - 400u);
    li(c, a0, argument(c, 0) + c.r[t9].w[0]);
    return leave_to(c, 0x0015A3D0u, 4, depth);
}
bool forward_00189200_to_188330(Cpu &c, std::uint32_t depth) {
    li(c, t9, ld32(argument(c, 0) + 400u));
    li(c, a0, argument(c, 0) - 16u);
    li(c, a0, argument(c, 0) + c.r[t9].w[0]);
    return leave_to(c, 0x00188330u, 4, depth);
}
bool forward_00189250_to_188430(Cpu &c, std::uint32_t depth) {
    li(c, t9, ld32(argument(c, 1) + 280u));
    li(c, a1, argument(c, 1) - 448u);
    li(c, a1, argument(c, 1) + c.r[t9].w[0]);
    return leave_to(c, 0x00188430u, 4, depth);
}
bool forward_00189260_to_188460(Cpu &c, std::uint32_t depth) {
    li(c, t9, ld32(argument(c, 0) + 280u));
    li(c, a0, argument(c, 0) - 448u);
    li(c, a0, argument(c, 0) + c.r[t9].w[0]);
    return leave_to(c, 0x00188460u, 4, depth);
}
bool forward_001892a0_to_1886f0(Cpu &c, std::uint32_t depth) {
    li(c, t9, ld32(argument(c, 0) + 416u));
    li(c, a0, argument(c, 0) - 736u);
    li(c, a0, argument(c, 0) + c.r[t9].w[0]);
    return leave_to(c, 0x001886F0u, 4, depth);
}
bool forward_00321470_to_3211a0(Cpu &c, std::uint32_t depth) {
    li(c, a0, argument(c, 0) - 4u);
    return leave_to(c, 0x003211A0u, 2, depth);
}
bool forward_00321480_to_321190(Cpu &c, std::uint32_t depth) {
    li(c, a0, argument(c, 0) - 8u);
    return leave_to(c, 0x00321190u, 2, depth);
}
bool forward_00329ae0_to_31c370(Cpu &c, std::uint32_t depth) {
    move(c, v0, a0);
    move(c, a0, a1);
    move(c, a1, v0);
    return leave_to(c, 0x0031C370u, 4, depth);
}
bool forward_00329ba0_to_31c400(Cpu &c, std::uint32_t depth) {
    move(c, v0, a0);
    move(c, a0, a1);
    move(c, a1, v0);
    return leave_to(c, 0x0031C400u, 4, depth);
}
bool forward_00329cd0_to_31c2f0(Cpu &c, std::uint32_t depth) {
    move(c, v0, a0);
    move(c, a0, a1);
    move(c, a1, v0);
    return leave_to(c, 0x0031C2F0u, 4, depth);
}
bool forward_002f8b70_to_2caac8(Cpu &c, std::uint32_t depth) {
    st64(c.r[sp].w[0] - 16u, c.r[ra].d[0]);
    return leave_to(c, 0x002CAAC8u, 5, depth);
}
bool forward_002f8bb0_to_2cb0a0(Cpu &c, std::uint32_t depth) {
    st64(c.r[sp].w[0] - 16u, c.r[ra].d[0]);
    return leave_to(c, 0x002CB0A0u, 5, depth);
}
bool forward_002f8be0_to_2c9c60(Cpu &c, std::uint32_t depth) {
    st64(c.r[sp].w[0] - 16u, c.r[ra].d[0]);
    return leave_to(c, 0x002C9C60u, 5, depth);
}
bool forward_002f8cc8_to_2ca0a0(Cpu &c, std::uint32_t depth) {
    st64(c.r[sp].w[0] - 16u, c.r[ra].d[0]);
    return leave_to(c, 0x002CA0A0u, 5, depth);
}
bool forward_002f8d30_to_2c9f70(Cpu &c, std::uint32_t depth) {
    st64(c.r[sp].w[0] - 16u, c.r[ra].d[0]);
    return leave_to(c, 0x002C9F70u, 5, depth);
}
bool forward_002fae40_to_2fc550(Cpu &c, std::uint32_t depth) {
    st64(c.r[sp].w[0] - 16u, c.r[ra].d[0]);
    return leap_to(c, 0x002FC550u, 5, depth);
}
bool forward_002fd840_to_30f130(Cpu &c, std::uint32_t depth) {
    st64(c.r[sp].w[0] - 16u, c.r[ra].d[0]);
    return leap_to(c, 0x0030F130u, 5, depth);
}
bool forward_002fe528_to_2fe540(Cpu &c, std::uint32_t depth) {
    st64(c.r[sp].w[0] - 16u, c.r[ra].d[0]);
    return leap_to(c, 0x002FE540u, 5, depth);
}
bool forward_002fe798_to_2dd5d8(Cpu &c, std::uint32_t depth) {
    st64(c.r[sp].w[0] - 16u, c.r[ra].d[0]);
    return leave_to(c, 0x002DD5D8u, 5, depth);
}
bool forward_002fe7b0_to_2dd658(Cpu &c, std::uint32_t depth) {
    st64(c.r[sp].w[0] - 16u, c.r[ra].d[0]);
    return leave_to(c, 0x002DD658u, 5, depth);
}
bool forward_002fe7e8_to_2fd840(Cpu &c, std::uint32_t depth) {
    st64(c.r[sp].w[0] - 16u, c.r[ra].d[0]);
    return leave_to(c, 0x002FD840u, 5, depth);
}
bool forward_002fe810_to_2dfcc8(Cpu &c, std::uint32_t depth) {
    st64(c.r[sp].w[0] - 16u, c.r[ra].d[0]);
    return leave_to(c, 0x002DFCC8u, 5, depth);
}
bool forward_002fe828_to_2dfce0(Cpu &c, std::uint32_t depth) {
    st64(c.r[sp].w[0] - 16u, c.r[ra].d[0]);
    return leave_to(c, 0x002DFCE0u, 5, depth);
}
bool forward_00300600_to_2fe558(Cpu &c, std::uint32_t depth) {
    st64(c.r[sp].w[0] - 16u, c.r[ra].d[0]);
    return leave_to(c, 0x002FE558u, 5, depth);
}
bool forward_00300668_to_2eb5c8(Cpu &c, std::uint32_t depth) {
    st64(c.r[sp].w[0] - 16u, c.r[ra].d[0]);
    return leave_to(c, 0x002EB5C8u, 5, depth);
}
bool forward_003056b8_to_2eeb70(Cpu &c, std::uint32_t depth) {
    st64(c.r[sp].w[0] - 16u, c.r[ra].d[0]);
    return leave_to(c, 0x002EEB70u, 5, depth);
}
bool forward_003080a8_to_30bd38(Cpu &c, std::uint32_t depth) {
    st64(c.r[sp].w[0] - 16u, c.r[ra].d[0]);
    return leap_to(c, 0x0030BD38u, 5, depth);
}
bool forward_0030b298_to_309058(Cpu &c, std::uint32_t depth) {
    st64(c.r[sp].w[0] - 16u, c.r[ra].d[0]);
    return leave_to(c, 0x00309058u, 5, depth);
}
bool forward_0030c2f0_to_30c308(Cpu &c, std::uint32_t depth) {
    st64(c.r[sp].w[0] - 16u, c.r[ra].d[0]);
    return leap_to(c, 0x0030C308u, 5, depth);
}
bool forward_0030c700_to_2e2ab8(Cpu &c, std::uint32_t depth) {
    st64(c.r[sp].w[0] - 16u, c.r[ra].d[0]);
    return leave_to(c, 0x002E2AB8u, 5, depth);
}
bool forward_00311a20_to_312a88(Cpu &c, std::uint32_t depth) {
    st64(c.r[sp].w[0] - 16u, c.r[ra].d[0]);
    return leap_to(c, 0x00312A88u, 5, depth);
}
bool forward_003130f8_to_129090(Cpu &c, std::uint32_t depth) {
    st64(c.r[sp].w[0] - 16u, c.r[ra].d[0]);
    return leave_to(c, 0x00129090u, 5, depth);
}
bool forward_00313508_to_313680(Cpu &c, std::uint32_t depth) {
    st64(c.r[sp].w[0] - 16u, c.r[ra].d[0]);
    return leap_to(c, 0x00313680u, 5, depth);
}
bool forward_002f8bc8_to_2c9bd0(Cpu &c, std::uint32_t depth) {
    st64(c.r[sp].w[0] - 16u, c.r[ra].d[0]);
    li(c, a1, 0u);
    return leave_to(c, 0x002C9BD0u, 6, depth);
}
bool forward_002f9d08_to_2fc428(Cpu &c, std::uint32_t depth) {
    st64(c.r[sp].w[0] - 16u, c.r[ra].d[0]);
    li(c, a1, ld32(argument(c, 0) + 8196u));
    return leap_to(c, 0x002FC428u, 6, depth);
}
bool forward_002f9d20_to_2fc428(Cpu &c, std::uint32_t depth) {
    st64(c.r[sp].w[0] - 16u, c.r[ra].d[0]);
    li(c, a1, ld32(argument(c, 0) + 8200u));
    return leap_to(c, 0x002FC428u, 6, depth);
}
bool forward_00301290_to_2fc428(Cpu &c, std::uint32_t depth) {
    st64(c.r[sp].w[0] - 16u, c.r[ra].d[0]);
    li(c, a1, ld32(argument(c, 0) + 8132u));
    return leave_to(c, 0x002FC428u, 6, depth);
}
bool forward_00302550_to_2fc428(Cpu &c, std::uint32_t depth) {
    st64(c.r[sp].w[0] - 16u, c.r[ra].d[0]);
    li(c, a1, ld32(argument(c, 0) + 8128u));
    return leave_to(c, 0x002FC428u, 6, depth);
}
bool forward_00308348_to_30dc40(Cpu &c, std::uint32_t depth) {
    st64(c.r[sp].w[0] - 16u, c.r[ra].d[0]);
    li(c, a1, 2u);
    return leap_to(c, 0x0030DC40u, 6, depth);
}
bool forward_003096a0_to_30dc40(Cpu &c, std::uint32_t depth) {
    st64(c.r[sp].w[0] - 16u, c.r[ra].d[0]);
    li(c, a1, 3u);
    return leap_to(c, 0x0030DC40u, 6, depth);
}
bool forward_00311000_to_2e2768(Cpu &c, std::uint32_t depth) {
    st64(c.r[sp].w[0] - 16u, c.r[ra].d[0]);
    li(c, a0, ld32(argument(c, 0) + 64u));
    return leave_to(c, 0x002E2768u, 6, depth);
}
bool forward_00311018_to_2e2760(Cpu &c, std::uint32_t depth) {
    st64(c.r[sp].w[0] - 16u, c.r[ra].d[0]);
    li(c, a0, ld32(argument(c, 0) + 64u));
    return leave_to(c, 0x002E2760u, 6, depth);
}
bool forward_00311720_to_312448(Cpu &c, std::uint32_t depth) {
    st64(c.r[sp].w[0] - 16u, c.r[ra].d[0]);
    li(c, a0, ld32(argument(c, 0) + 40u));
    return leap_to(c, 0x00312448u, 6, depth);
}
bool forward_00311770_to_310a90(Cpu &c, std::uint32_t depth) {
    st64(c.r[sp].w[0] - 16u, c.r[ra].d[0]);
    li(c, a0, ld32(argument(c, 0) + 52u));
    return leave_to(c, 0x00310A90u, 6, depth);
}
bool forward_002f9d38_to_2fc408(Cpu &c, std::uint32_t depth) {
    st64(c.r[sp].w[0] - 16u, c.r[ra].d[0]);
    move(c, a2, a1);
    li(c, a1, ld32(argument(c, 0) + 8200u));
    return leap_to(c, 0x002FC408u, 7, depth);
}
bool forward_002fe8a8_to_2fb720(Cpu &c, std::uint32_t depth) {
    st64(c.r[sp].w[0] - 16u, c.r[ra].d[0]);
    move(c, a2, a1);
    li(c, a1, ld32(argument(c, 0) + 7996u));
    return leave_to(c, 0x002FB720u, 7, depth);
}
bool forward_003015b8_to_2fc408(Cpu &c, std::uint32_t depth) {
    st64(c.r[sp].w[0] - 16u, c.r[ra].d[0]);
    move(c, a2, a1);
    li(c, a1, ld32(argument(c, 0) + 8132u));
    return leave_to(c, 0x002FC408u, 7, depth);
}
bool forward_00305470_to_2e8ed0(Cpu &c, std::uint32_t depth) {
    st64(c.r[sp].w[0] - 16u, c.r[ra].d[0]);
    li(c, a1, 4294967295u);
    li(c, a2, 32u);
    return leave_to(c, 0x002E8ED0u, 7, depth);
}
bool forward_0030db28_to_30dc08(Cpu &c, std::uint32_t depth) {
    st64(c.r[sp].w[0] - 16u, c.r[ra].d[0]);
    li(c, a1, 7u);
    li(c, a2, 8u);
    return leap_to(c, 0x0030DC08u, 7, depth);
}
bool forward_0030f058_to_2fc358(Cpu &c, std::uint32_t depth) {
    st64(c.r[sp].w[0] - 16u, c.r[ra].d[0]);
    move(c, a2, a1);
    li(c, a1, ld32(argument(c, 0) + 8400u));
    return leave_to(c, 0x002FC358u, 7, depth);
}
bool forward_00311750_to_311e38(Cpu &c, std::uint32_t depth) {
    st64(c.r[sp].w[0] - 16u, c.r[ra].d[0]);
    li(c, a0, ld32(argument(c, 0) + 40u));
    li(c, a1, ld32(argument(c, 1) + 76u));
    return leap_to(c, 0x00311E38u, 7, depth);
}
bool forward_00310eb0_to_312128(Cpu &c, std::uint32_t depth) {
    st64(c.r[sp].w[0] - 16u, c.r[ra].d[0]);
    li(c, a2, ld32(argument(c, 0) + 64u));
    li(c, a1, ld32(argument(c, 1) + 76u));
    li(c, a0, ld32(argument(c, 0) + 40u));
    return leap_to(c, 0x00312128u, 8, depth);
}
bool forward_00310fa0_to_3109f8(Cpu &c, std::uint32_t depth) {
    st64(c.r[sp].w[0] - 16u, c.r[ra].d[0]);
    li(c, a2, ld32(argument(c, 0) + 64u));
    li(c, a1, ld32(argument(c, 1) + 76u));
    li(c, a0, ld32(argument(c, 0) + 52u));
    return leave_to(c, 0x003109F8u, 8, depth);
}
bool forward_00310fc0_to_310a38(Cpu &c, std::uint32_t depth) {
    st64(c.r[sp].w[0] - 16u, c.r[ra].d[0]);
    li(c, a2, ld32(argument(c, 0) + 64u));
    li(c, a1, ld32(argument(c, 1) + 76u));
    li(c, a0, ld32(argument(c, 0) + 52u));
    return leave_to(c, 0x00310A38u, 8, depth);
}
bool forward_00310fe0_to_310a60(Cpu &c, std::uint32_t depth) {
    st64(c.r[sp].w[0] - 16u, c.r[ra].d[0]);
    li(c, a2, ld32(argument(c, 0) + 64u));
    li(c, a1, ld32(argument(c, 1) + 76u));
    li(c, a0, ld32(argument(c, 0) + 52u));
    return leave_to(c, 0x00310A60u, 8, depth);
}
bool forward_00311a70_to_312c78(Cpu &c, std::uint32_t depth) {
    st64(c.r[sp].w[0] - 16u, c.r[ra].d[0]);
    li(c, a0, argument(c, 0) + 96u);
    li(c, a1, ld32(argument(c, 0) + 4u));
    li(c, a0, ld32(argument(c, 0) + 0u));
    return leap_to(c, 0x00312C78u, 8, depth);
}
bool forward_00311a90_to_312cc0(Cpu &c, std::uint32_t depth) {
    st64(c.r[sp].w[0] - 16u, c.r[ra].d[0]);
    li(c, a0, argument(c, 0) + 96u);
    li(c, a1, ld32(argument(c, 0) + 4u));
    li(c, a0, ld32(argument(c, 0) + 0u));
    return leap_to(c, 0x00312CC0u, 8, depth);
}
bool forward_00311ab0_to_312d00(Cpu &c, std::uint32_t depth) {
    st64(c.r[sp].w[0] - 16u, c.r[ra].d[0]);
    li(c, a0, argument(c, 0) + 96u);
    li(c, a1, ld32(argument(c, 0) + 4u));
    li(c, a0, ld32(argument(c, 0) + 0u));
    return leap_to(c, 0x00312D00u, 8, depth);
}
bool return_two_cycles_self(Cpu &c) {
    cost(c, 2);
    return return_self(c);
}

// Punto de corte del original (lote 9): con el presupuesto agotado el planificador puede cambiar de hilo aca. Si cambia, la
// funcion sale y el resto lo hace la traduccion desde `resume`, asi que antes de llamarlo tiene que estar hecho todo lo que el
// original hace antes de ese punto (y listos los registros que usa lo que falta). Solo se usa donde lo que falta es corto.
bool cut_point(Cpu &c, std::uint32_t resume) {
    if (c.budget < 0 && preempt(c)) {
        c.pc = resume | kUnwind;
        return true;
    }
    return false;
}

}  // namespace clean

#include "game/combat/combat_clean.cpp"
#include "game/fighter/fighter_clean.cpp"
#include "game/ai_cpu/ai_cpu_clean.cpp"
#include "game/combat/combat_event_clean.cpp"
#include "game/combat/combat_round_clean.cpp"
#include "game/combat/combat_scene_clean.cpp"
#include "game/combat/combat_stage_clean.cpp"
#include "game/fighter/fighter_hit_clean.cpp"
#include "game/fighter/fighter_contact_clean.cpp"
#include "game/fighter/fighter_stagger_airborne_clean.cpp"
#include "game/fighter/fighter_update_clean.cpp"
#include "game/fighter/fighter_command_clean.cpp"
#include "game/fighter/fighter_ground_clean.cpp"
#include "game/fighter/fighter_setup_clean.cpp"
#include "game/fighter/fighter_control_clean.cpp"
#include "game/fighter/fighter_movement_clean.cpp"
#include "game/fighter/fighter_script_clean.cpp"
#include "game/fighter/fighter_push_clean.cpp"
#include "game/fighter/fighter_effects_clean.cpp"
#include "game/fighter/fighter_sound_clean.cpp"
#include "game/stage/stage_clean.cpp"
#include "game/ui_menu/ui_menu_clean.cpp"
#include "game/core_engine/core_engine_clean.cpp"
#include "game/dialogue/dialogue_clean.cpp"
#include "game/story_map/story_map_clean.cpp"
#include "game/mode_select/mode_select_clean.cpp"
#include "game/audio/audio_clean.cpp"
#include "game/formats_io/formats_io_clean.cpp"
#include "game/math3d/math3d_clean.cpp"
#include "game/camera/camera_fight_clean.cpp"
#include "game/camera/camera_clean.cpp"
#include "game/hud/hud_clean.cpp"

// Despacho de las funciones limpias. Con c == nullptr solo dice si la direccion es de esta lista (is_relaxed: el comparador las
// mira en modo contrato).
bool run_clean(Cpu *c, std::uint32_t pc, [[maybe_unused]] std::uint32_t depth = 0) {
#define CLEAN(call) return c ? (call) : true
    switch (pc) {
    // ai_cpu: copias de 56 bytes (lote 12)
    case 0x0033F640u: CLEAN(clean::ai_parameters_copy_row(*c));
    case 0x0033F980u: CLEAN(clean::ai_parameters_copy_row(*c));
    case 0x0033AAD0u: CLEAN(clean::ai_parameters_pack_14_floats_0033AAD0(*c));
    // ai_cpu: valores de una fila de 14 parametros de la maquina (F-0149)
    case 0x0033AC20u: CLEAN(clean::ai_parameter_row_value(*c, 0));
    case 0x0033ABF0u: CLEAN(clean::ai_parameter_row_value(*c, 1));
    case 0x0033ABE0u: CLEAN(clean::ai_parameter_row_value(*c, 2));
    case 0x0033ABD0u: CLEAN(clean::ai_parameter_row_value(*c, 3));
    case 0x0033ABC0u: CLEAN(clean::ai_parameter_row_value(*c, 4));
    case 0x0033ABB0u: CLEAN(clean::ai_parameter_row_value(*c, 5));
    case 0x0033ABA0u: CLEAN(clean::ai_parameter_row_value(*c, 6));
    case 0x0033AB90u: CLEAN(clean::ai_parameter_row_value(*c, 7));
    case 0x0033AB80u: CLEAN(clean::ai_parameter_row_value(*c, 8));
    case 0x0033AB70u: CLEAN(clean::ai_parameter_row_value(*c, 9));
    case 0x0033AB60u: CLEAN(clean::ai_parameter_row_value(*c, 10));
    case 0x0033AB50u: CLEAN(clean::ai_parameter_row_value(*c, 11));
    case 0x0033AB40u: CLEAN(clean::ai_parameter_row_value(*c, 12));
    case 0x0033AB30u: CLEAN(clean::ai_parameter_row_value(*c, 13));
    // fighter: el luchador, su control y su estado (estado_luchador)
    case 0x002B15F0u: CLEAN(clean::control_get_fighter_002B15F0(*c));
    case 0x002B0A80u: CLEAN(clean::fighter_set_rival_002B0A80(*c));
    case 0x002A4B40u: CLEAN(clean::fighter_set_invulnerable_time_002A4B40(*c));
    case 0x00295410u: CLEAN(clean::fighter_cosmo_level_at_least_two_00295410(*c));
    case 0x002B42F0u: CLEAN(clean::fighter_status_pending_gauge_002B42F0(*c));
    case 0x002B42D0u: CLEAN(clean::fighter_status_add_pending_gauge_002B42D0(*c));  // fighter_status_add_pending_gauge_002B42D0
    case 0x002B47A0u: CLEAN(clean::fighter_status_drop_life_to_zero_002B47A0(*c));
    case 0x002B3C50u: CLEAN(clean::fighter_status_has_effect_002B3C50(*c));  // fighter_status_has_effect_002B3C50
    case 0x002B3C30u: CLEAN(clean::fighter_status_clear_effect_002B3C30(*c));  // fighter_status_clear_effect_002B3C30
    // lote 2
    case 0x0027B920u: CLEAN(clean::combat_set_words_2216_0027B920(*c));
    case 0x0027B910u: CLEAN(clean::combat_set_word_2224_0027B910(*c));
    case 0x0027B930u: CLEAN(clean::combat_clear_words_2216_0027B930(*c));
    case 0x0027FE20u: CLEAN(clean::combat_count_2244_0027FE20(*c));
    case 0x0027A850u: CLEAN(clean::match_set_bytes_422_0027A850(*c));
    case 0x00277CB0u: CLEAN(clean::match_is_paused_00277CB0(*c));
    case 0x002A1730u: CLEAN(clean::combat_has_entrance_002A1730(*c));
    case 0x00292D00u: CLEAN(clean::fighter_big_bang_requested_00292D00(*c));
    case 0x002B0C30u: CLEAN(clean::object_if_84_clear(*c));
    case 0x00295660u: CLEAN(clean::record_reset_16(*c));
    case 0x0029E7B0u: CLEAN(clean::clear_three_bytes(*c));
    case 0x002B3D20u: CLEAN(clean::fighter_status_set_pair_118_002B3D20(*c));
    case 0x002B3D30u: CLEAN(clean::fighter_status_clear_pair_118(*c));
    case 0x002B4CF0u: CLEAN(clean::fighter_status_set_58(*c));
    case 0x002B4330u: CLEAN(clean::fighter_status_set_float_268_002B4330(*c));
    case 0x002B4320u: CLEAN(clean::fighter_status_set_float_272(*c));
    case 0x002B42E0u: CLEAN(clean::fighter_status_set_floats_284_002B42E0(*c));
    case 0x002B4300u: CLEAN(clean::fighter_status_clear_pending_gauge(*c));
    case 0x002B4CC0u: CLEAN(clean::fighter_status_set_attack_ailment_002B4CC0(*c));
    // lote 3: metodos vacios (jr ra + nop); que esten en tablas virtuales es lo esperable, sin verificar (confianza media)
    case 0x001D1770u: CLEAN(clean::empty_method(*c));
    case 0x001D1BA0u: CLEAN(clean::empty_method(*c));
    case 0x0028CE60u: CLEAN(clean::empty_method(*c));
    case 0x0028D1D0u: CLEAN(clean::empty_method(*c));
    case 0x0028FB60u: CLEAN(clean::empty_method(*c));
    case 0x002A14B0u: CLEAN(clean::empty_method(*c));
    case 0x002A14C0u: CLEAN(clean::empty_method(*c));
    case 0x002B0F10u: CLEAN(clean::empty_method(*c));
    case 0x002B1950u: CLEAN(clean::empty_method(*c));
    // lote 3: metodos que devuelven una constante
    case 0x002B1740u: CLEAN(clean::return_constant(*c, 1u));
    case 0x002B1A20u: CLEAN(clean::return_constant(*c, 0u));
    case 0x002B1D80u: CLEAN(clean::return_constant(*c, 0u));
    case 0x002B1E30u: CLEAN(clean::return_constant(*c, 0u));
    case 0x002B1E40u: CLEAN(clean::return_constant(*c, 0u));
    // lote 3: lecturas de un campo de a0 (significado sin medir salvo donde se dice)
    case 0x00284910u: CLEAN(clean::get_word(*c, 8u));
    case 0x00338850u: CLEAN(clean::get_u16(*c, 4u));
    case 0x0028CC30u: CLEAN(clean::get_u16(*c, 448u));
    case 0x002ACA60u: CLEAN(clean::get_u16(*c, 76u));
    case 0x002B0C20u: CLEAN(clean::get_word(*c, 88u));  // a0: luchador (lo dice la traduccion)
    // lote 3: escrituras de un campo de a0
    case 0x00284920u: CLEAN(clean::set_word(*c, 12u));
    case 0x00284930u: CLEAN(clean::set_word(*c, 8u));
    case 0x00389760u: CLEAN(clean::set_u16(*c, 0u));
    case 0x0033AD40u: CLEAN(clean::set_u16(*c, 180u));  // control de la maquina: la fila de parametros sale de +180 (F-0149)
    case 0x00338840u: CLEAN(clean::set_float(*c, 32u));
    case 0x003B5330u: CLEAN(clean::set_float(*c, 12u));
    // lote 4
    case 0x00283660u: CLEAN(clean::flags_2_test(*c, 4u));
    case 0x00283670u: CLEAN(clean::flags_2_test(*c, 6u));
    case 0x001D4480u: CLEAN(clean::set_words_344_001D4480(*c));
    case 0x0028A550u: CLEAN(clean::team_get_fighter_raw_0028A550(*c));  // team_get_fighter_raw_0028A550
    case 0x0027F910u: CLEAN(clean::value_is_one_0027F910(*c));
    case 0x001DA700u: CLEAN(clean::word_144_unset_or_nonzero_001DA700(*c));
    case 0x001DA6D0u: CLEAN(clean::word_144_unset_or_two(*c));
    case 0x001D8690u: CLEAN(clean::index_below_24(*c));
    case 0x002A9FC0u: CLEAN(clean::copy_float_to_4(*c));
    case 0x0028FBD0u: CLEAN(clean::install_table_124_0028FBD0(*c));
    case 0x002A3B50u: CLEAN(clean::set_pair_minus10_3(*c));
    case 0x003BC850u: CLEAN(clean::clear_16_bytes_003BC850(*c));
    case 0x00292FD0u: CLEAN(clean::record_clear_4_to_16(*c));
    case 0x002B0BE0u: CLEAN(clean::index_92_plus_16_times_002B0BE0(*c));
    case 0x002A93F0u: CLEAN(clean::two_unit_w_vectors(*c, 0u, 16u));
    case 0x002A94C0u: CLEAN(clean::two_unit_w_vectors(*c, 32u, 64u));
    case 0x002A6950u: CLEAN(clean::fighter_is_alive_002A6950(*c));
    // lote 5
    case 0x00352EF0u: CLEAN(clean::global_28616_unset(*c));
    case 0x002B0C40u: CLEAN(clean::identity(*c));
    case 0x0033FA00u: CLEAN(clean::identity(*c));
    case 0x001D57B0u: CLEAN(clean::clear_first_word_001D57B0(*c));
    case 0x00389770u: CLEAN(clean::clear_784_and_combat_832_00389770(*c));
    case 0x00498D60u: CLEAN(clean::set_global_470008(*c));
    case 0x003382E0u: CLEAN(clean::construct_4caf28(*c));
    case 0x00338560u: CLEAN(clean::construct_4caf18(*c));
    case 0x00338860u: CLEAN(clean::record_init_ffff_00338860(*c));
    case 0x00492880u: CLEAN(clean::set_globals_4686d0(*c));
    case 0x003C28D0u: CLEAN(clean::word_table_408680(*c));
    case 0x00333790u: CLEAN(clean::record_from_source_00333790(*c));
    case 0x003337B0u: CLEAN(clean::record_init_two_vectors_003337B0(*c));
    case 0x00352E50u: CLEAN(clean::screen_reset_1800_00352E50(*c));
    case 0x002B4CD0u: CLEAN(clean::fighter_status_reset_hit_stop(*c));  // fighter_status_reset_hit_stop_002B4CD0
    case 0x002B3D40u: CLEAN(clean::fighter_status_gauge_is_full_002B3D40(*c));  // fighter_status_gauge_is_full_002B3D40
    case 0x002B4520u: CLEAN(clean::cosmo_or_200(*c, estado_luchador::medidor, estado_luchador::cosmo));  // fighter_status_effective_cosmo_002B4520
    case 0x002B4550u: CLEAN(clean::cosmo_or_200(*c, estado_luchador::medidor, estado_luchador::cosmo));  // copia de la anterior
    case 0x002B36D0u: CLEAN(clean::thirty_times_capped_300_002B36D0(*c));
    case 0x00296FA0u: CLEAN(clean::fighter_flags_and_action_200_00296FA0(*c));
    case 0x002B4810u: CLEAN(clean::fighter_status_tick_dead_time(*c));  // fighter_status_tick_dead_time_002B4810
    case 0x0033AC00u: CLEAN(clean::ai_lerp_0033AC00(*c));
    // lote 6
    case 0x003B5370u: CLEAN(clean::record_reset_72(*c));
    case 0x0028A690u: CLEAN(clean::combat_opposite_team_0028A690(*c));
    case 0x001D7950u: CLEAN(clean::construct_4bfa10(*c));
    case 0x002AAC90u: CLEAN(clean::unlocked_table_512e82(*c, 6u));
    case 0x002AACD0u: CLEAN(clean::unlocked_table_512e82(*c, 4u));
    case 0x002AAD10u: CLEAN(clean::unlocked_table_512e82(*c, 2u));
    case 0x002AAD50u: CLEAN(clean::unlocked_table_512e82(*c, 0u));
    case 0x002B4740u: CLEAN(clean::fighter_status_hp_fraction_002B4740(*c));  // fighter_status_hp_fraction_002B4740
    case 0x002B47C0u: CLEAN(clean::fighter_status_dead_time_below_limit(*c));  // fighter_status_dead_time_below_limit_002B47C0
    case 0x002B3670u: CLEAN(clean::four_x_times_one_plus_ratio_50(*c));
    case 0x00292F80u: CLEAN(clean::bba_charge_set_held_00292F80(*c));
    case 0x002B0A40u: CLEAN(clean::fighter_is_active_in_team_002B0A40(*c));
    case 0x0033EF60u: CLEAN(clean::ai_choose_parameter_row_0033EF60(*c));
    // lote 7
    case 0x00289BF0u: CLEAN(clean::lerp_clamped_00289BF0(*c));
    case 0x002A9550u: CLEAN(clean::approach_zero_002A9550(*c));
    case 0x002B4340u: CLEAN(clean::fighter_status_cosmo_level_reaches_470050(*c));
    case 0x002950D0u: CLEAN(clean::fighter_action_time_reaches_46fa68(*c));
    case 0x002B4220u: CLEAN(clean::fighter_status_gauge_will_fill(*c));  // fighter_status_gauge_will_fill_002B4220
    case 0x0029C2C0u: CLEAN(clean::fighter_dash_can_become_run_0029C2C0(*c));
    // lote 8
    case 0x0033F6C0u: CLEAN(clean::copy_three_blocks_of_14_words_0033F6C0(*c));
    case 0x0033F820u: CLEAN(clean::lerp_14_floats_0033F820(*c));
    case 0x0027B1C0u: CLEAN(clean::copy_record_70(*c));
    case 0x003B5210u: CLEAN(clean::active_record_raise_float_24(*c));
    case 0x0028E660u: CLEAN(clean::next_entry_value_if_kind_0_or_1(*c));
    case 0x002B4670u: CLEAN(clean::fighter_status_compare_score_002B4670(*c));
    case 0x0028F1F0u: CLEAN(clean::store_in_slot_for_kind_0028F1F0(*c));
    // lote 9 (sesion b2): funciones con un punto de corte (clean::cut_point)
    case 0x0033ACF0u: CLEAN(clean::ai_control_store_clamped_unit_184_0033ACF0(*c));
    case 0x0033E9D0u: CLEAN(clean::ai_control_distance_to_0033E9D0(*c, depth));
    case 0x0033F240u: CLEAN(clean::ai_classify_code_into_three_classes_0033F240(*c));
    case 0x0033B880u: CLEAN(clean::ai_control_try_special_0033B880(*c, depth));
    case 0x0033C310u: CLEAN(clean::ai_normalize_eight_weights_to_one_0033C310(*c, depth));
    case 0x0033D720u: CLEAN(clean::ai_control_try_dash_0033D720(*c, depth));
    case 0x0033E630u: CLEAN(clean::ai_control_try_walk_0033E630(*c, depth));
    case 0x0033DA80u: CLEAN(clean::ai_control_try_sidestep_0033DA80(*c, depth));
    case 0x0049B460u: CLEAN(clean::ai_parameters_build_default_tables_0049B460(*c, depth));
    case 0x0033CFA0u: CLEAN(clean::ai_control_try_guard_0033CFA0(*c, depth));
    case 0x00338D60u: CLEAN(clean::ai_score_danger_00338D60(*c, depth));
    case 0x00338890u: CLEAN(clean::ai_score_opening_00338890(*c, depth));
    case 0x0033BE90u: CLEAN(clean::ai_control_pick_attack_0033BE90(*c, depth));
    case 0x0033AE50u: CLEAN(clean::ai_control_try_big_bang_attack_0033AE50(*c, depth));
    case 0x0033A6E0u: CLEAN(clean::ai_control_load_parameters_0033A6E0(*c, depth));
    case 0x0033EA50u: CLEAN(clean::ai_control_face_target_0033EA50(*c, depth));
    case 0x00339240u: CLEAN(clean::ai_threat_evaluate_00339240(*c, depth));
    case 0x003B2DB0u: CLEAN(clean::record_setup_64_to_72(*c));
    case 0x003B50C0u: CLEAN(clean::active_record_set_u16(*c, 42u, 0x003B50C0u));
    case 0x003B50F0u: CLEAN(clean::active_record_set_u16(*c, 40u, 0x003B50F0u));
    case 0x003B51B0u: CLEAN(clean::active_record_set_u16(*c, 30u, 0x003B51B0u));
    case 0x003B51E0u: CLEAN(clean::active_record_set_u16(*c, 28u, 0x003B51E0u));
    case 0x003B5090u: CLEAN(clean::active_record_add_float_44(*c));
    case 0x003B5120u: CLEAN(clean::active_record_increment_38(*c));
    case 0x0028FBF0u: CLEAN(clean::history_push_u16_0028FBF0(*c));
    case 0x0027C610u: CLEAN(clean::battle_start_run_intro_phase_0027C610(*c));
    case 0x002B3CE0u: CLEAN(clean::fighter_status_set_effect_002B3CE0(*c));  // fighter_status_set_effect_002B3CE0
    case 0x002B3C70u: CLEAN(clean::step_effect_timers(*c));
    case 0x00292140u: CLEAN(clean::set_flag_32_in_children_00292140(*c));
    case 0x002921C0u: CLEAN(clean::set_flag_16_in_children_002921C0(*c));
    case 0x0028BCE0u: CLEAN(clean::remove_object_from_202_table_0028BCE0(*c));
    case 0x002B4270u: CLEAN(clean::step_timer_288(*c));
    // lote pc2-1 (stage): metodos de dos instrucciones; a0 sin tipo conocido
    case 0x00164710u: CLEAN(clean::get_u8(*c, 378u));
    case 0x0016AFD0u: CLEAN(clean::get_u8(*c, 190u));
    case 0x00165AD0u: CLEAN(clean::clear_word(*c, 0u));
    case 0x003488C0u: CLEAN(clean::clear_word(*c, 0u));
    case 0x003488D0u: CLEAN(clean::set_word(*c, 0u));
    case 0x0034A2B0u: CLEAN(clean::set_word(*c, 0u));
    case 0x0034B0A0u: CLEAN(clean::set_word(*c, 0u));
    case 0x00169270u: CLEAN(clean::return_constant(*c, 1u));
    case 0x00348880u: CLEAN(clean::return_constant(*c, 1u));
    case 0x001AFFC0u: CLEAN(clean::empty_method(*c));
    case 0x001B0390u: CLEAN(clean::empty_method(*c));
    case 0x001B03F0u: CLEAN(clean::empty_method(*c));
    case 0x001B7A30u: CLEAN(clean::empty_method(*c));
    case 0x001B7E30u: CLEAN(clean::empty_method(*c));
    case 0x00348890u: CLEAN(clean::empty_method(*c));
    case 0x003488A0u: CLEAN(clean::empty_method(*c));
    case 0x003488B0u: CLEAN(clean::empty_method(*c));
    case 0x003BA3B0u: CLEAN(clean::empty_method(*c));
    // lote pc2-2 (stage)
    case 0x003BA400u: CLEAN(clean::empty_method(*c));
    case 0x003BA8F0u: CLEAN(clean::empty_method(*c));
    case 0x003BABE0u: CLEAN(clean::empty_method(*c));
    case 0x003BAC20u: CLEAN(clean::empty_method(*c));
    case 0x003BA8E0u: CLEAN(clean::return_constant(*c, 1u));
    case 0x003BABD0u: CLEAN(clean::return_constant(*c, 1u));
    case 0x003BAC30u: CLEAN(clean::clear_word(*c, 0u));
    case 0x003BAC40u: CLEAN(clean::set_word(*c, 0u));
    case 0x00330D60u: CLEAN(clean::u16_402_nonzero_00330D60(*c));
    case 0x001F22D0u: CLEAN(clean::clear_two_words_001F22D0(*c));
    case 0x001677B0u: CLEAN(clean::pair_zero_ffff_001677B0(*c));
    case 0x00167100u: CLEAN(clean::construct_with_table(*c, 0x004C0000u - 21216u, 4u));
    case 0x001B8B50u: CLEAN(clean::construct_with_table(*c, 0x004C0000u - 2952u, 68u));
    case 0x00334FD0u: CLEAN(clean::set_four_bytes_00334FD0(*c));
    // lote pc2-3 (modulo stage; ver game/stage/stage_clean.cpp)
    case 0x001F32B0u: CLEAN(clean::clear_three_words_flag_001F32B0(*c));
    case 0x00340E20u: CLEAN(clean::clear_with_one_at_12(*c));
    case 0x00161610u: CLEAN(clean::clear_record_24(*c));
    case 0x001B79C0u: CLEAN(clean::pointed_flag2(*c, false));
    case 0x001B7E40u: CLEAN(clean::pointed_flag2(*c, true));
    case 0x001D8B80u: CLEAN(clean::clear_record_25(*c));
    case 0x0021FD00u: CLEAN(clean::set_entry_field(*c, 56u, true));
    case 0x0021FD20u: CLEAN(clean::set_entry_field(*c, 80u, false));
    case 0x001B9E50u: CLEAN(clean::push_word_418_001B9E50(*c));
    case 0x002AEE60u: CLEAN(clean::element_208_at_480_002AEE60(*c));
    case 0x001670D0u: CLEAN(clean::construct_with_word_001670D0(*c));
    // lotes pc2-4 y pc2-5 (modulo stage)
    case 0x001DE760u: CLEAN(clean::active_and_not_1000_001DE760(*c));
    case 0x00330980u: CLEAN(clean::set_slot_412_if_changed_00330980(*c));
    // lote pc2-6 (modulo stage)
    case 0x00161790u: CLEAN(clean::state_48_not_0_or_4(*c));
    case 0x001B8BA0u: CLEAN(clean::flags_in_three_records(*c, true));
    case 0x001B8BD0u: CLEAN(clean::flags_in_three_records(*c, false));
    case 0x00340E40u: CLEAN(clean::init_from_table_479940(*c));
    case 0x001B4E20u: CLEAN(clean::construct_4bf410(*c));
    case 0x001B7980u: CLEAN(clean::pointed_flag4_by_a1_001B7980(*c));
    case 0x0049B160u: CLEAN(clean::store_vec4_constants(*c, 0x00480000u - 25808u));
    case 0x004A28A0u: CLEAN(clean::store_vec4_constants(*c, 0x00480000u + 2416u));
    case 0x001B5680u: CLEAN(clean::clear_block_130_001B5680(*c));
    case 0x001B72A0u: CLEAN(clean::clear_record_32(*c));
    // lote pc2-7 (modulo stage)
    case 0x001B4D00u: CLEAN(clean::construct_4bf4d0(*c));
    case 0x001B4C20u: CLEAN(clean::construct_derived_4bf4d0(*c, 0x004C0000u - 3024u, 1u));
    case 0x0015EC00u: CLEAN(clean::to_gray_bt601_0015EC00(*c));
    case 0x001677D0u: CLEAN(clean::init_with_four_colors_001677D0(*c));
    case 0x0049B110u: CLEAN(clean::store_static_479ae0(*c));
    // lote pc2-8 (modulo stage)
    case 0x001B4820u: CLEAN(clean::construct_derived_4bf4d0(*c, 0x004C0000u - 2896u, 2u));
    case 0x0049B0B0u: CLEAN(clean::store_static_1200_680(*c, 0x00480000u - 26032u, 0x00480000u));
    case 0x004A2A30u: CLEAN(clean::store_static_1200_680(*c, 0x00490000u - 23920u, 0x00490000u));
    case 0x0049AF60u: CLEAN(clean::store_static_479230(*c));
    case 0x0049B1A0u: CLEAN(clean::store_static_479be0(*c));
    // lote pc2-9 (modulo stage)
    case 0x0015EB90u: CLEAN(clean::invert_color_unless_black_0015EB90(*c));
    // lote pc2-10 (modulo stage)
    case 0x001F3360u: CLEAN(clean::lookup_code_at_12(*c));
    case 0x0015ED20u: CLEAN(clean::unpack_color_to_floats_0015ED20(*c));
    case 0x0049B010u: CLEAN(clean::store_static_4799b0(*c));
    case 0x00165490u: CLEAN(clean::point_to_grid_cell_00165490(*c));
    // lote pc2-10, con puntos de corte
    case 0x00161750u: CLEAN(clean::find_in_table_45c1a0(*c));
    case 0x001694A0u: CLEAN(clean::set_276_and_payload_001694A0(*c));
    case 0x0021FD70u: CLEAN(clean::set_entry_60_96(*c));
    case 0x001B8AF0u: CLEAN(clean::clear_block_4_to_64(*c));
    case 0x001B8170u: CLEAN(clean::find_nth_with_886_001B8170(*c));
    case 0x00167870u: CLEAN(clean::init_identity_and_bytes(*c, 0x001678C0u));
    case 0x00167900u: CLEAN(clean::init_identity_and_bytes(*c, 0x00167950u));
    case 0x001B917Cu: CLEAN(clean::copy_byte_to_records_001B917C(*c));
    // lote pc2-11 (modulo ui_menu)
    case 0x002569B0u: CLEAN(clean::get_u16(*c, ventana_lista::visibles));
    case 0x002569C0u: CLEAN(clean::get_u16(*c, ventana_lista::primera_visible));
    case 0x0025C740u: CLEAN(clean::identity(*c));
    case 0x00359480u: CLEAN(clean::identity(*c));
    case 0x0025C770u: CLEAN(clean::empty_method(*c));
    case 0x0025E2F0u: CLEAN(clean::empty_method(*c));
    case 0x003591A0u: CLEAN(clean::empty_method(*c));
    case 0x002B5760u: CLEAN(clean::return_constant(*c, 2u));
    case 0x00395C20u: CLEAN(clean::return_constant(*c, 1u));
    case 0x0025C750u: CLEAN(clean::field_address(*c, 16u));
    case 0x0025C760u: CLEAN(clean::field_address(*c, 24u));
    case 0x00260FC0u: CLEAN(clean::get_word(*c, 24u));
    case 0x0025D9E0u: CLEAN(clean::set_word(*c, 8u));
    case 0x003AD1B0u: CLEAN(clean::set_u16(*c, 2u));
    case 0x0025F860u: CLEAN(clean::clear_first_byte_0025F860(*c));
    case 0x002B5730u: CLEAN(clean::set_global_u16_28964(*c));
    case 0x0025B3D0u: CLEAN(clean::get_float(*c, 32u));
    case 0x0025D840u: CLEAN(clean::get_float(*c, 16u));
    case 0x0025E990u: CLEAN(clean::get_float(*c, 1984u));
    case 0x0025E9A0u: CLEAN(clean::get_float(*c, 2064u));
    case 0x0025EFA0u: CLEAN(clean::get_float(*c, 1904u));
    case 0x0025EFB0u: CLEAN(clean::get_float(*c, 1824u));
    case 0x00261150u: CLEAN(clean::get_float(*c, 24u));
    case 0x00261210u: CLEAN(clean::get_float(*c, 544u));
    case 0x00261290u: CLEAN(clean::get_float(*c, 16u));
    case 0x002613C0u: CLEAN(clean::get_float(*c, 16u));
    case 0x002615B0u: CLEAN(clean::get_float(*c, 464u));
    case 0x00261D70u: CLEAN(clean::get_float(*c, 2164u));
    case 0x00261D80u: CLEAN(clean::get_float(*c, 2160u));
    // lote pc2-12 (modulo ui_menu)
    case 0x003AD1C0u: CLEAN(clean::get_word(*c, 16u));
    case 0x003AD1D0u: CLEAN(clean::get_u16(*c, 0u));
    case 0x003AEA80u: CLEAN(clean::field_address(*c, 48u));
    case 0x003AF4D0u: CLEAN(clean::empty_method(*c));
    case 0x003AF870u: CLEAN(clean::empty_method(*c));
    case 0x003BDD50u: CLEAN(clean::empty_method(*c));
    case 0x003B18A0u: CLEAN(clean::set_word(*c, 0u));
    case 0x003B2620u: CLEAN(clean::get_u8(*c, 100u));
    case 0x00221920u: CLEAN(clean::store_first_word_return_self(*c, c->r[a1].w[0]));
    case 0x003BEB10u: CLEAN(clean::store_first_word_return_self(*c, 0u));
    case 0x002600A0u: CLEAN(clean::clear_first_byte_return_self(*c));
    case 0x00258220u: CLEAN(clean::set_float_and_return(*c, 52u));
    case 0x00258230u: CLEAN(clean::set_float_and_return(*c, 48u));
    case 0x002582B0u: CLEAN(clean::set_float_pair_16(*c));
    case 0x002612E0u: CLEAN(clean::set_float_16_clear_20(*c));
    case 0x00261410u: CLEAN(clean::set_float_16_clear_20(*c));
    case 0x002614A0u: CLEAN(clean::return_zero_float(*c));
    case 0x002614B0u: CLEAN(clean::return_zero_float(*c));
    case 0x002614C0u: CLEAN(clean::return_zero_float(*c));
    case 0x002614D0u: CLEAN(clean::return_zero_float(*c));
    case 0x00261DA0u: CLEAN(clean::return_zero_float(*c));
    case 0x00261DE0u: CLEAN(clean::return_zero_float(*c));
    case 0x0025D620u: CLEAN(clean::static_address(*c, 0x0046EDC0u));
    case 0x00359190u: CLEAN(clean::static_address(*c, dato::datos_desbloqueos_guardado));
    case 0x003AEA00u: CLEAN(clean::static_address(*c, 0x00480250u));
    case 0x002B5770u: CLEAN(clean::static_word(*c, 0x003E0238u));
    case 0x002B5780u: CLEAN(clean::static_word(*c, 0x003E0228u));
    case 0x0037CBA0u: CLEAN(clean::clear_words_64_68(*c));
    case 0x003BD450u: CLEAN(clean::set_global_object_float_72(*c));
    case 0x003BEB20u: CLEAN(clean::word_64_nonzero_003BEB20(*c));
    case 0x0025FA00u: CLEAN(clean::flag_byte_4_test(*c, 4u));
    case 0x00261120u: CLEAN(clean::flag_byte_4_test(*c, 8u));
    case 0x00261CE0u: CLEAN(clean::flag_byte_4_bit2(*c, false));
    case 0x00261CF0u: CLEAN(clean::flag_byte_4_bit2(*c, true));
    case 0x003AE680u: CLEAN(clean::store_two_through_first_word_003AE680(*c));
    case 0x003AEEE0u: CLEAN(clean::clear_72_set_byte_4(*c));
    case 0x003B0760u: CLEAN(clean::set_bytes_100_and_4(*c));
    case 0x003BD460u: CLEAN(clean::global_object_u16_nonzero_003BD460(*c));
    case 0x003BD470u: CLEAN(clean::set_global_object_word_68_two_003BD470(*c));
    case 0x002238E0u: CLEAN(clean::color_animation_stop_002238E0(*c));
    case 0x002553B0u: CLEAN(clean::copy_pair_132_to_out_002553B0(*c));
    case 0x0025D420u: CLEAN(clean::pointer_table_16_word_0(*c));
    case 0x0025D440u: CLEAN(clean::pointer_table_16_word_4(*c));
    case 0x0025D460u: CLEAN(clean::pointer_table_16_address_8(*c));
    case 0x0025E010u: CLEAN(clean::clear_32_34_and_first_target_0025E010(*c));
    case 0x0025E3F0u: CLEAN(clean::set_child_2140_flag_if_zero_0025E3F0(*c));
    case 0x002B5740u: CLEAN(clean::set_global_u16_pair_002B5740(*c));
    case 0x003AD1E0u: CLEAN(clean::u16_0_not_above_u16_4(*c));
    case 0x003AD4E0u: CLEAN(clean::clear_words_8_to_16_return_self_003AD4E0(*c));
    case 0x003AE660u: CLEAN(clean::first_target_word_48_is_four_003AE660(*c));
    case 0x00255CA0u: CLEAN(clean::copy_pair_to_child_152_00255CA0(*c));
    case 0x003BD430u: CLEAN(clean::set_global_object_80_and_flag_65(*c));
    case 0x00359360u: CLEAN(clean::record_36_word_60_nonzero_00359360(*c));
    case 0x003ADB80u: CLEAN(clean::table_entry_nonzero_003ADB80(*c));
    case 0x003ADFF0u: CLEAN(clean::init_with_4d0880(*c));
    case 0x003B2370u: CLEAN(clean::init_zero_xyz_one_w_003B2370(*c));
    case 0x00221900u: CLEAN(clean::u16_table_offset_address_00221900(*c));
    case 0x00258D20u: CLEAN(clean::set_120_and_optional_124_128_00258D20(*c));
    case 0x00359380u: CLEAN(clean::record_36_word_00359380(*c));
    case 0x003B1790u: CLEAN(clean::float_32_not_below_44(*c));
    case 0x00258240u: CLEAN(clean::set_target_keep_position_00258240(*c));
    case 0x00260180u: CLEAN(clean::set_position_and_target_00260180(*c));
    case 0x003B1A20u: CLEAN(clean::init_header_zero_xyz_one_w_003B1A20(*c));
    case 0x00223550u: CLEAN(clean::color_animation_reset_00223550(*c));
    case 0x00261010u: CLEAN(clean::selected_record_to_float_12(*c));
    case 0x00260720u: CLEAN(clean::flag_byte_4_set(*c, 4u));
    case 0x00260F80u: CLEAN(clean::flag_byte_4_set(*c, 8u));
    case 0x002B7280u: CLEAN(clean::copy_84_to_76_if_flag_92(*c));
    case 0x00260FD0u: CLEAN(clean::select_record_by_code_00260FD0(*c));
    case 0x00395200u: CLEAN(clean::decrement_byte_clamped_00395200(*c));
    case 0x00395240u: CLEAN(clean::increment_byte_clamped_00395240(*c));
    case 0x0025A140u: CLEAN(clean::word_by_mode_106(*c));
    case 0x0025A180u: CLEAN(clean::word_by_mode_106(*c));
    case 0x003BD5D0u: CLEAN(clean::append_to_list_68(*c));
    case 0x003BDB10u: CLEAN(clean::finish_state_64_only_003BDB10(*c));
    case 0x003BDB50u: CLEAN(clean::finish_state_64_and_store_003BDB50(*c));
    case 0x00258270u: CLEAN(clean::set_target_x_and_value_52(*c));
    case 0x002612A0u: CLEAN(clean::set_target_x_and_value_52(*c));
    case 0x002613D0u: CLEAN(clean::set_target_x_and_value_52(*c));
    case 0x00261B20u: CLEAN(clean::fill_three_records_u16_00261B20(*c));
    case 0x001DB240u: CLEAN(clean::clear_324_return_self_001DB240(*c));
    case 0x002581D0u: CLEAN(clean::set_bitmap_bit_002581D0(*c));
    case 0x003C2880u: CLEAN(clean::static_table_408140_entry(*c));
    case 0x00100260u: CLEAN(clean::clear_global_byte_00100260(*c, 29168u));
    case 0x001363C0u: CLEAN(clean::global_word(*c, 29148u));
    case 0x00137920u: CLEAN(clean::global_word(*c, 29144u));
    case 0x0031B060u: CLEAN(clean::global_word(*c, 28684u));
    case 0x00137930u: CLEAN(clean::clear_global_word_00137930(*c, 29144u));
    case 0x00136670u: CLEAN(clean::empty_method(*c));
    case 0x00136680u: CLEAN(clean::empty_method(*c));
    case 0x00137A30u: CLEAN(clean::empty_method(*c));
    case 0x0013A890u: CLEAN(clean::empty_method(*c));
    case 0x0016AF10u: CLEAN(clean::empty_method(*c));
    case 0x002761B0u: CLEAN(clean::empty_method(*c));
    case 0x0031C428u: CLEAN(clean::empty_method(*c));
    case 0x0031C40Cu: CLEAN(clean::empty_after_jump_0031C40C(*c));
    case 0x00136920u: CLEAN(clean::get_word(*c, 8u));
    case 0x00136930u: CLEAN(clean::get_word(*c, 4u));
    case 0x00136CC0u: CLEAN(clean::get_word(*c, 0u));
    case 0x00136CD0u: CLEAN(clean::get_word(*c, 16u));
    case 0x00136CE0u: CLEAN(clean::get_word(*c, 20u));
    case 0x003240A0u: CLEAN(clean::get_word(*c, 0u));
    case 0x00136CB0u: CLEAN(clean::clear_byte_at_second_argument_00136CB0(*c));
    case 0x00137F20u: CLEAN(clean::get_float(*c, 0u));
    case 0x00139420u: CLEAN(clean::set_u8(*c, 8u));
    case 0x00139430u: CLEAN(clean::get_u8(*c, 8u));
    case 0x0015F010u: CLEAN(clean::set_float(*c, 12u));
    case 0x0015F020u: CLEAN(clean::set_float(*c, 8u));
    case 0x0015F030u: CLEAN(clean::set_float(*c, 4u));
    case 0x0015F040u: CLEAN(clean::set_float(*c, 0u));
    case 0x00314EE0u: CLEAN(clean::return_constant(*c, 1u));
    case 0x001378F0u: CLEAN(clean::clear_word_return_self(*c, 12u));
    case 0x0031AA50u: CLEAN(clean::child_68_word(*c, 48u));
    case 0x0031AA60u: CLEAN(clean::child_68_word(*c, 44u));
    case 0x0031AAB0u: CLEAN(clean::queue_28_push_0031AAB0(*c));
    case 0x0031AA80u: CLEAN(clean::queue_40_push_0031AA80(*c));
    case 0x0031AA90u: CLEAN(clean::queue_36_push_and_clear_channels_0031AA90(*c));
    case 0x0031AAA0u: CLEAN(clean::queue_32_push_and_mark_channels_0031AAA0(*c));
    case 0x0031AAC0u: CLEAN(clean::child_68_word(*c, 4u));
    case 0x0031C0E0u: CLEAN(clean::static_address(*c, 0x00479090u));
    case 0x0031C1A0u: CLEAN(clean::static_address(*c, 0x00479098u));
    case 0x0049AC60u: CLEAN(clean::clear_global_word_and_byte_28664(*c));
    case 0x00135C80u: CLEAN(clean::game_task(*c, tareas_base::cargador));
    case 0x00135C90u: CLEAN(clean::game_task(*c, tareas_base::mandos));
    case 0x00136890u: CLEAN(clean::clear_three_words_00136890(*c));
    case 0x00136CA0u: CLEAN(clean::copy_word_return_self(*c));
    case 0x00137130u: CLEAN(clean::clear_byte_0_word_4_return_self_00137130(*c));
    case 0x0031AC58u: CLEAN(clean::restore_s0_s1_pop_48(*c));
    case 0x00352670u: CLEAN(clean::float_constant(*c, 0x44000000u));
    case 0x00352680u: CLEAN(clean::float_constant(*c, 0x44000000u));
    case 0x00352690u: CLEAN(clean::float_constant(*c, 0x43E00000u));
    case 0x003526A0u: CLEAN(clean::float_constant(*c, 0x44000000u));
    case 0x003526B0u: CLEAN(clean::float_constant(*c, 0x43E00000u));
    case 0x003526F0u: CLEAN(clean::float_constant(*c, 0x44000000u));
    case 0x003527C0u: CLEAN(clean::global_word_28620_not_two(*c));
    case 0x0013A8A0u: CLEAN(clean::reset_sequencer_0013A8A0(*c));
    case 0x00352700u: CLEAN(clean::float_constant(*c, 0x3F333333u, 5));
    case 0x0031BA70u: CLEAN(clean::same_word_4(*c));
    case 0x003241D0u: CLEAN(clean::set_vtable_return_self(*c, 0x004CC6D0u));
    case 0x00101BB0u: CLEAN(clean::round_up_to_multiple_00101BB0(*c));
    case 0x00139280u: CLEAN(clean::set_global_bit_29140(*c, true));
    case 0x00139260u: CLEAN(clean::set_global_bit_29140(*c, false));
    case 0x0013B800u: CLEAN(clean::store_vec4_return_self(*c));
    case 0x00137900u: CLEAN(clean::register_global_29144(*c));
    case 0x0013B240u: CLEAN(clean::pad_port_state(*c));
    case 0x0013B260u: CLEAN(clean::pad_port_state(*c));
    case 0x0013B280u: CLEAN(clean::pad_port_byte_3(*c));
    case 0x003526C0u: CLEAN(clean::video_mode_float(*c, 0x44000000u, 0x43E00000u));
    case 0x00352790u: CLEAN(clean::video_mode_float(*c, ps2::g_options.sixty ? 0x42700000u : 0x42480000u, 0x42700000u));
    case 0x001027D0u: CLEAN(clean::push_list_4ee4c8(*c));
    case 0x001388A0u: CLEAN(clean::table_8_entry_byte_1(*c));
    case 0x00139F80u: CLEAN(clean::shift_u16_1272_00139F80(*c));
    case 0x00498D30u: CLEAN(clean::store_4654c8_minus_100(*c));
    case 0x00138AB0u: CLEAN(clean::set_table_8_entry_00138AB0(*c));
    case 0x00138D10u: CLEAN(clean::construct_4b9788(*c));
    case 0x0031B190u: CLEAN(clean::construct_4cc128(*c));
    case 0x0031BAE0u: CLEAN(clean::construct_4cc160_numbered(*c));
    case 0x0013B9E0u: CLEAN(clean::or_bits_u16_and_current_entry(*c, 8u, 16u));
    case 0x0013BA10u: CLEAN(clean::or_bits_u16_and_current_entry(*c, 6u, 14u));
    case 0x0031B510u: CLEAN(clean::queue_28_push_body_0031B510(*c));
    case 0x0031AA10u: CLEAN(clean::reset_bytes_255_and_0(*c));
    case 0x0013B740u: CLEAN(clean::clamp_float_pointed_0013B740(*c));
    case 0x0013CFD0u: CLEAN(clean::construct_4b9668(*c));
    case 0x00140910u: CLEAN(clean::get_word(*c, 512u));
    case 0x00141440u: CLEAN(clean::get_float(*c, 0u));
    case 0x00142370u: CLEAN(clean::get_float(*c, 632u));
    case 0x001428C0u: CLEAN(clean::get_float(*c, 0u));
    case 0x00142960u: CLEAN(clean::get_float(*c, 4u));
    case 0x001429A0u: CLEAN(clean::get_float(*c, 16u));
    case 0x001429E0u: CLEAN(clean::get_float(*c, 4u));
    case 0x00142A00u: CLEAN(clean::get_u8(*c, 12u));
    case 0x00142A10u: CLEAN(clean::get_word(*c, 20u));
    case 0x0015B7C0u: CLEAN(clean::clear_u8(*c, 32u));
    case 0x0015CE50u: CLEAN(clean::set_u8(*c, 0u));
    case 0x001698C0u: CLEAN(clean::set_u16(*c, 42u));
    case 0x00169A60u: CLEAN(clean::get_float(*c, 4u));
    case 0x00169B00u: CLEAN(clean::get_float(*c, 8u));
    case 0x00169B40u: CLEAN(clean::get_float(*c, 20u));
    case 0x0016B3D0u: CLEAN(clean::empty_method(*c));
    case 0x0016B3E0u: CLEAN(clean::empty_method(*c));
    case 0x0016B3F0u: CLEAN(clean::empty_method(*c));
    case 0x0016B400u: CLEAN(clean::empty_method(*c));
    case 0x0016BA50u: CLEAN(clean::empty_method(*c));
    case 0x00189F10u: CLEAN(clean::clear_u16(*c, 940u));
    case 0x001BB780u: CLEAN(clean::set_float(*c, 860u));
    case 0x001BB790u: CLEAN(clean::set_float(*c, 856u));
    case 0x001BB7A0u: CLEAN(clean::empty_method(*c));
    case 0x001C01A0u: CLEAN(clean::clear_u8(*c, 380u));
    case 0x001C1B20u: CLEAN(clean::return_constant(*c, 0u));
    case 0x001D9460u: CLEAN(clean::get_float(*c, 112u));
    case 0x001D9890u: CLEAN(clean::get_word(*c, 12u));
    case 0x001D9900u: CLEAN(clean::get_float(*c, 12u));
    case 0x001D9970u: CLEAN(clean::get_word(*c, 12u));
    case 0x00331A40u: CLEAN(clean::set_u8(*c, 936u));
    case 0x001408F0u: CLEAN(clean::set_u16_constant(*c, ventana_texto::estado, 5500u));
    case 0x00140900u: CLEAN(clean::set_u16_constant(*c, ventana_texto::estado, 6000u));
    case 0x00142A40u: CLEAN(clean::copy_s16_to_810_00142A40(*c));
    case 0x00189F20u: CLEAN(clean::set_u16_constant(*c, 940u, 40u));
    case 0x00189F30u: CLEAN(clean::set_u16_constant(*c, 940u, 20u));
    case 0x00140920u: CLEAN(clean::set_512_and_target_508_00140920(*c));
    case 0x00142620u: CLEAN(clean::copy_byte_return_self_00142620(*c));
    case 0x001429B0u: CLEAN(clean::float_difference(*c, 8u, 0u));
    case 0x001429C0u: CLEAN(clean::float_difference(*c, 12u, 4u));
    case 0x00169B80u: CLEAN(clean::float_difference(*c, 12u, 4u));
    case 0x00169BC0u: CLEAN(clean::float_difference(*c, 16u, 8u));
    case 0x00169BD0u: CLEAN(clean::byte_40_bit_0(*c));
    case 0x0016A050u: CLEAN(clean::set_word_constant(*c, 120u, 0x0016A0B0u));
    case 0x0016A060u: CLEAN(clean::set_word_constant(*c, 116u, 0x0016A0A0u));
    case 0x0016A070u: CLEAN(clean::set_word_constant(*c, 112u, 0x0016A0C0u));
    case 0x0016A080u: CLEAN(clean::set_word_constant(*c, 108u, 0x0016A130u));
    case 0x0016A090u: CLEAN(clean::set_word_constant(*c, 104u, 0x0016A190u));
    case 0x001BED30u: CLEAN(clean::clear_u16_12_word_16_return_self_001BED30(*c));
    case 0x001C01B0u: CLEAN(clean::set_382_and_flag_380_001C01B0(*c));
    case 0x001C1390u: CLEAN(clean::clear_words_0_12_return_self(*c));
    case 0x001C5E00u: CLEAN(clean::copy_word_return_self(*c));
    case 0x001897C0u: CLEAN(clean::set_808_of_pair_184_001897C0(*c));
    case 0x001C01C0u: CLEAN(clean::set_384_one_388_two_001C01C0(*c));
    case 0x001442C0u: CLEAN(clean::clear_416_add_436_to_420_001442C0(*c));
    case 0x0018A7A0u: CLEAN(clean::set_940_ten_and_flag_968_0018A7A0(*c));
    case 0x001C5E40u: CLEAN(clean::init_from_globals_32228(*c));
    case 0x001BFD90u: CLEAN(clean::start_span_348_001BFD90(*c));
    case 0x00142630u: CLEAN(clean::copy_vec4_return_self_00142630(*c));
    case 0x00144420u: CLEAN(clean::add_432_unless_flag_408_00144420(*c));
    case 0x001C0390u: CLEAN(clean::set_34_if_within_36(*c));
    case 0x001C5E10u: CLEAN(clean::fill_bytes_4_to_11_128_001C5E10(*c));
    case 0x00142400u: CLEAN(clean::text_window_set_line_00142400(*c));
    case 0x00144220u: CLEAN(clean::sum_420_440_436_exceeds_168_00144220(*c));
    case 0x001C10F0u: CLEAN(clean::table_29060_entry_word_8(*c));
    case 0x001427F0u: CLEAN(clean::init_36_to_60(*c));
    case 0x0015BCC0u: CLEAN(clean::construct_4baa38(*c));
    case 0x001D9040u: CLEAN(clean::parameter_as_int_001D9040(*c));
    case 0x00142DF0u: CLEAN(clean::set_child_12_flag_8(*c));
    case 0x0016A000u: CLEAN(clean::move_point_24(*c));
    case 0x00376F70u: CLEAN(clean::get_float(*c, 92));
    case 0x00376F80u: CLEAN(clean::get_u16(*c, 14));
    case 0x00376F90u: CLEAN(clean::address_of(*c, 17744));
    case 0x00376FA0u: CLEAN(clean::set_u16(*c, 78));
    case 0x00376FD0u: CLEAN(clean::set_u16(*c, 76));
    case 0x0037B850u: CLEAN(clean::get_word(*c, 68));
    case 0x0038CB60u: CLEAN(clean::clear_u8(*c, 76));
    case 0x0038FE10u: CLEAN(clean::set_u16(*c, 84));
    case 0x0039F080u: CLEAN(clean::set_u8(*c, 80));
    case 0x00377000u: CLEAN(clean::copy_u16_16818(*c));
    case 0x00379AF0u: CLEAN(clean::child_word(*c, 60, 80));
    case 0x00379B00u: CLEAN(clean::child_word(*c, 60, 124));
    case 0x00379B10u: CLEAN(clean::child_word(*c, 60, 60));
    case 0x00379B40u: CLEAN(clean::child_word(*c, 60, 144));
    case 0x0038FDC0u: CLEAN(clean::set_u16_constant(*c, 0, 10));
    case 0x003B9EC0u: CLEAN(clean::pointed_byte(*c, 108));
    case 0x003B9FC0u: CLEAN(clean::clear_word_return_self(*c, 0));
    case 0x00379250u: CLEAN(clean::clear_three_bytes(*c));
    case 0x0037AE50u: CLEAN(clean::clear_three_bytes(*c));
    case 0x0037BE00u: CLEAN(clean::u16_not_100_0037BE00(*c));
    case 0x00194820u: CLEAN(clean::get_float(*c, 24));
    case 0x00194830u: CLEAN(clean::get_float(*c, 20));
    case 0x00194860u: CLEAN(clean::get_float(*c, 16));
    case 0x00194870u: CLEAN(clean::get_float(*c, 8));
    case 0x00194880u: CLEAN(clean::get_float(*c, 4));
    case 0x00194890u: CLEAN(clean::get_float(*c, 0));
    case 0x0019CEF0u: CLEAN(clean::clear_word(*c, 84));
    case 0x00274180u: CLEAN(clean::return_constant(*c, 8293));
    case 0x00274190u: CLEAN(clean::return_constant(*c, 11));
    case 0x002741A0u: CLEAN(clean::return_constant(*c, 0));
    case 0x002741B0u: CLEAN(clean::return_constant(*c, 1));
    case 0x002741C0u: CLEAN(clean::return_constant(*c, 2));
    case 0x002741D0u: CLEAN(clean::return_constant(*c, 3));
    case 0x001947F0u: CLEAN(clean::set_float_and_return(*c, 40));
    case 0x00194800u: CLEAN(clean::set_float_and_return(*c, 36));
    case 0x00194810u: CLEAN(clean::set_float_and_return(*c, 32));
    case 0x002685E0u: CLEAN(clean::clear_32_set_byte_34(*c));
    case 0x002741E0u: CLEAN(clean::return_float_zero_002741E0(*c));
    case 0x00362350u: CLEAN(clean::set_u16_constant(*c, 0, 1000));
    case 0x001946A0u: CLEAN(clean::table_1396_byte_001946A0(*c));
    case 0x002BA788u: CLEAN(clean::clear_u8(*c, 1));
    case 0x002BAAB0u: CLEAN(clean::set_word(*c, 32));
    case 0x001CFCF0u: CLEAN(clean::clear_36_and_byte_42(*c));
    case 0x0021F340u: CLEAN(clean::static_address(*c, 0x0046EB90u));
    case 0x002BC478u: CLEAN(clean::set_static_word(*c, 0x003E0000u, 3452));
    case 0x002BC488u: CLEAN(clean::get_static_word(*c, 0x003E0000u, 3452));
    case 0x001CEDE0u: CLEAN(clean::construct_4bf948(*c));
    case 0x0021F8D0u: CLEAN(clean::reset_pair_minus_one_0021F8D0(*c));
    case 0x002BC1F0u: CLEAN(clean::count_global_3e0d5c(*c));
    case 0x002BC540u: CLEAN(clean::advance_136_and_140_002BC540(*c));
    case 0x001CEDB0u: CLEAN(clean::construct_4bf958(*c));
    case 0x00155090u: CLEAN(clean::get_float(*c, 268));
    case 0x00158820u: CLEAN(clean::empty_method(*c));
    case 0x00274B10u: CLEAN(clean::set_word(*c, 0));
    case 0x00274B70u: CLEAN(clean::clear_word_return_self(*c, 0));
    case 0x00274DD0u: CLEAN(clean::clear_word_return_self(*c, 0));
    case 0x00154760u: CLEAN(clean::file_name_by_id_00154760(*c));
    case 0x00154D40u: CLEAN(clean::file_request_construct(*c));
    case 0x001557F0u: CLEAN(clean::child_968_word_888_001557F0(*c));
    case 0x002AFD00u: CLEAN(clean::id_in_1000_2121_002AFD00(*c));
    case 0x0034C0C0u: CLEAN(clean::clear_header_0034C0C0(*c));
    case 0x00145530u: CLEAN(clean::address_of(*c, 48));
    case 0x00147E50u: CLEAN(clean::set_word(*c, 8));
    case 0x003C3880u: CLEAN(clean::address_of(*c, 8));
    case 0x003C3890u: CLEAN(clean::address_of(*c, 4));
    case 0x003C38A0u: CLEAN(clean::identity(*c));
    case 0x00322DF0u: CLEAN(clean::set_vtable_return_self(*c, 0x004CC6A0u));
    case 0x003C3860u: CLEAN(clean::store_vec4_return_self(*c));
    case 0x001474F0u: CLEAN(clean::set_unit_w(*c));
    case 0x003227F0u: CLEAN(clean::set_diagonal_from_vec3_003227F0(*c));
    case 0x00323FA0u: CLEAN(clean::construct_4cc6b0(*c));
    case 0x00322CB0u: CLEAN(clean::set_matrix_column_00322CB0(*c));
    case 0x00322D30u: CLEAN(clean::set_matrix_16(*c));
    case 0x0015ECB0u: CLEAN(clean::lerp_vec4_0015ECB0(*c));
    case 0x00289940u: CLEAN(clean::empty_method(*c));
    case 0x00289550u: CLEAN(clean::fight_camera_dispatch_mode_00289550(*c, depth));
    case 0x00288C00u: CLEAN(clean::fight_camera_commit_00288C00(*c, depth));
    case 0x002897B0u: CLEAN(clean::fight_camera_commit_still_002897B0(*c, depth));
    case 0x002750C0u: CLEAN(clean::object_resolve_via_table_and_build_matrices_002750C0(*c, depth));
    case 0x00274EF0u: CLEAN(clean::camera_build_projection_and_copy_matrix_00274EF0(*c, depth));
    case 0x0031A480u: CLEAN(clean::mat4_from_six_floats_0031A480(*c, depth));
    case 0x0031A3D0u: CLEAN(clean::camera_build_view_0031A3D0(*c, depth));
    case 0x0015E4C0u: CLEAN(clean::camera_view_set_display_rectangle_0015E4C0(*c, depth));
    case 0x0015E340u: CLEAN(clean::camera_apply_fov_via_method_0015E340(*c, depth));
    case 0x0015E260u: CLEAN(clean::camera_build_projection_matrix_from_fov_0015E260(*c, depth));
    case 0x001597F0u: CLEAN(clean::camera_rig_look_at_001597F0(*c, depth));
    case 0x00158CA0u: CLEAN(clean::camera_rig_sample_animation_00158CA0(*c, depth));
    case 0x00159460u: CLEAN(clean::object_interpolate_vec3_between_entries_00159460(*c));
    case 0x003C1150u: CLEAN(clean::object_fill_and_copy_64_bytes_by_kind_003C1150(*c, depth));
    case 0x00288F70u: CLEAN(clean::fight_camera_fade_blockers_00288F70(*c, depth));
    case 0x00285470u: CLEAN(clean::fight_camera_mode_06_bba_00285470(*c, depth));
    case 0x00289400u: CLEAN(clean::object_dispatch_by_state_value_00289400(*c, depth));
    case 0x003C0A30u: CLEAN(clean::fight_camera_mode_09_closeup_003C0A30(*c, depth));
    case 0x003C1280u: CLEAN(clean::fight_camera_start_closeup_003C1280(*c, depth));
    case 0x00284BA0u: CLEAN(clean::fight_camera_mode_10_00284BA0(*c, depth));
    case 0x002860B0u: CLEAN(clean::fight_camera_mode_05_002860B0(*c, depth));
    case 0x00285340u: CLEAN(clean::fight_camera_start_gauge_full_00285340(*c, depth));
    case 0x00284EF0u: CLEAN(clean::fight_camera_mode_08_gauge_full_00284EF0(*c, depth));
    case 0x002888E0u: CLEAN(clean::fight_camera_place_on_entrance_curve_002888E0(*c, depth));
    case 0x002886C0u: CLEAN(clean::fight_camera_update_rising_entrance_shot_002886C0(*c, depth));
    case 0x002884B0u: CLEAN(clean::fight_camera_mode_02_002884B0(*c, depth));
    case 0x002868F0u: CLEAN(clean::fight_camera_mode_04_pair_002868F0(*c, depth));
    case 0x00285F60u: CLEAN(clean::add_vec3_set_w_one_00285F60(*c));
    case 0x00285FA0u: CLEAN(clean::subtract_vec3_set_w_one_00285FA0(*c));
    case 0x00286490u: CLEAN(clean::object_check_pair_and_update_state_00286490(*c, depth));
    case 0x00286680u: CLEAN(clean::fight_camera_set_team_fighter_codes_00286680(*c, depth));
    case 0x00288D40u: CLEAN(clean::fight_camera_avoid_stage_00288D40(*c, depth));
    case 0x00289870u: CLEAN(clean::object_reset_state_and_notify_00289870(*c, depth));
    case 0x002896C0u: CLEAN(clean::fight_camera_update_002896C0(*c, depth));
    case 0x002873A0u: CLEAN(clean::fight_camera_compute_eye_target_pair_002873A0(*c, depth));
    case 0x00288000u: CLEAN(clean::fight_camera_compute_single_eye_target_00288000(*c, depth));
    case 0x00287CF0u: CLEAN(clean::fight_camera_snap_to_single_fighter_00287CF0(*c, depth));
    case 0x00287B50u: CLEAN(clean::fight_camera_follow_pair_00287B50(*c, depth));
    case 0x002883E0u: CLEAN(clean::fight_camera_follow_single_002883E0(*c, depth));
    case 0x00288D20u: CLEAN(clean::fight_camera_stop_shake_00288D20(*c));
    case 0x00288D30u: CLEAN(clean::fight_camera_shake_00288D30(*c));
    case 0x00287B40u: CLEAN(clean::float_constant(*c, 0x42200000u));
    case 0x001C5F40u: CLEAN(clean::get_word(*c, 36));
    case 0x001C7690u: CLEAN(clean::word_nonzero_001C7690(*c, 88));
    case 0x001C7880u: CLEAN(clean::clear_three_words_return_self_001C7880(*c));
    case 0x00376FB0u: CLEAN(clean::u16_pointed_equal(*c, true));
    case 0x00376FE0u: CLEAN(clean::u16_pointed_equal(*c, false));
    case 0x00379780u: CLEAN(clean::clear_three_bytes_return_self(*c));
    case 0x003797A0u: CLEAN(clean::clear_three_bytes_return_self(*c));
    case 0x0037BE10u: CLEAN(clean::set_340_336_and_200_0037BE10(*c));
    case 0x003783B0u: CLEAN(clean::u16_table_by_field_2(*c));
    case 0x003798B0u: CLEAN(clean::u16_table_47a82e(*c));
    case 0x0039D6E0u: CLEAN(clean::screen_reset_step(*c, false));
    case 0x00379540u: CLEAN(clean::copy_three_bytes_return_self(*c));
    case 0x00379560u: CLEAN(clean::copy_three_bytes_return_self(*c));
    case 0x00379760u: CLEAN(clean::clear_bytes_14_to_19_return_self_00379760(*c));
    case 0x00379B20u: CLEAN(clean::child_60_entry_272_00379B20(*c));
    case 0x00376F40u: CLEAN(clean::set_float_92_at_most_200_00376F40(*c));
    case 0x00334350u: CLEAN(clean::reset_99_255_record_00334350(*c));
    case 0x00379C10u: CLEAN(clean::child_60_table_offset(*c, 128u));
    case 0x001946D0u: CLEAN(clean::set_table_1396_byte_001946D0(*c));
    case 0x001968E0u: CLEAN(clean::set_vec3_16(*c));
    case 0x0019D5D0u: CLEAN(clean::reset_globals_29100(*c));
    case 0x00194660u: CLEAN(clean::set_u16_table_entry(*c, 1388u));
    case 0x00194680u: CLEAN(clean::u16_table_entry(*c, 1388u, true));
    case 0x001946B0u: CLEAN(clean::u16_table_entry(*c, 1392u, false));
    case 0x001946E0u: CLEAN(clean::set_u16_table_entry(*c, 1392u));
    case 0x00194700u: CLEAN(clean::u16_table_entry(*c, 1428u, true));
    case 0x00194840u: CLEAN(clean::set_float_table_56(*c));
    case 0x001968C0u: CLEAN(clean::clear_four_words_return_self_001968C0(*c));
    case 0x0026DC80u: CLEAN(clean::set_unit_w(*c));
    case 0x00222A10u: CLEAN(clean::screen_reset_step(*c, true));
    case 0x0026CA70u: CLEAN(clean::move_point_with_delta_0026CA70(*c));
    case 0x001968F0u: CLEAN(clean::move_point_2d_with_delta_001968F0(*c));
    case 0x0015EC50u: CLEAN(clean::grayscale_color_0015EC50(*c));
    case 0x00155BE0u: CLEAN(clean::select_entry_64_of_944_00155BE0(*c));
    case 0x002242F0u: CLEAN(clean::construct_4ba7d8(*c));
    case 0x002749D0u: CLEAN(clean::header_data_address_002749D0(*c));
    case 0x00154790u: CLEAN(clean::file_request_size_00154790(*c));
    case 0x0025CB30u: CLEAN(clean::remapped_offset_28_32(*c));
    case 0x0025CB70u: CLEAN(clean::remapped_offset_28_32(*c));
    case 0x001587B0u: CLEAN(clean::word_table_by_global_28964(*c));
    case 0x001CCE80u: CLEAN(clean::reset_channel_26(*c));
    case 0x00379C40u: CLEAN(clean::child_60_table_offset(*c, 112u));
    case 0x00379C70u: CLEAN(clean::child_60_table_offset(*c, 108u));
    case 0x0037AE10u: CLEAN(clean::reset_record_20(*c));
    case 0x003794E0u: CLEAN(clean::copy_record_20_return_self_003794E0(*c));
    case 0x0038FDD0u: CLEAN(clean::set_pointer_from_half_table_0038FDD0(*c));
    case 0x00379920u: CLEAN(clean::threshold_47a760(*c));
    case 0x003798D0u: CLEAN(clean::rank_in_thresholds_47a760(*c));
    case 0x00379210u: CLEAN(clean::set_bitmap_bit_u16_00379210(*c));
    case 0x003797C0u: CLEAN(clean::cap_record_float_at_100_003797C0(*c));
    case 0x0039C490u: CLEAN(clean::screen_reset_256_0039C490(*c));
    case 0x0049B360u: CLEAN(clean::set_two_float_quads(*c, 0x00480000u - 22160u, 0x42500000u, 0x42E00000u, 0x42480000u, 0x43E60000u));
    case 0x004A2730u: CLEAN(clean::set_two_float_quads(*c, 0x00480000u - 2480u, 0x43A80000u, 0x43800000u, 0x42700000u, 0x43500000u));
    case 0x004A2840u: CLEAN(clean::set_two_float_quads(*c, 0x00480000u + 1728u, 0x43A80000u, 0x43800000u, 0x42700000u, 0x43500000u));
    case 0x0031B3B0u: CLEAN(clean::push_u16_ring_0031B3B0(*c));
    case 0x0013AC40u: CLEAN(clean::set_byte_64_of_entry_336_0013AC40(*c));
    case 0x001CCFA0u: CLEAN(clean::sound_bank_construct(*c));
    // lote pc2-l11 (dialogue, ui_menu, story_map, mode_select, formats_io, hud, camera)
    case 0x001BFE20u: CLEAN(clean::start_float_transition(*c));
    case 0x0018A590u: CLEAN(clean::construct_4bb040(*c));
    case 0x0016A130u: CLEAN(clean::cubic_pair_0016A130(*c));
    case 0x001D9470u: CLEAN(clean::advance_timer_112_001D9470(*c));
    case 0x0025E9B0u: CLEAN(clean::clear_or_toggle_flag_676(*c, 4u, 0x0025E9E8u));
    case 0x0025EA10u: CLEAN(clean::clear_or_toggle_flag_676(*c, 2u, 0x0025EA48u));
    case 0x00359220u: CLEAN(clean::percent_to_64_100_00359220(*c));
    case 0x003AACE0u: CLEAN(clean::scale_from_flag_bits_003AACE0(*c));
    case 0x0049B3C0u: CLEAN(clean::set_two_float_quads_47a9f0(*c));
    case 0x00492660u: CLEAN(clean::set_three_float_quads_465c80(*c));
    case 0x00191700u: CLEAN(clean::step_menu_cursor_64(*c));
    case 0x0019D120u: CLEAN(clean::mode_flag_1386_0019D120(*c));
    case 0x0034B180u: CLEAN(clean::reset_reader_header(*c));
    case 0x00155C90u: CLEAN(clean::select_record_768_00155C90(*c));
    case 0x00154510u: CLEAN(clean::clear_records_511750(*c));
    case 0x001C9000u: CLEAN(clean::hud_life_bar_set_life_001C9000(*c));
    case 0x001591C0u: CLEAN(clean::find_key_above_001591C0(*c));
    // lote pc2-l12 (formats_io, audio, hud)
    case 0x00154200u: CLEAN(clean::file_id_variant(*c));
    case 0x00223900u: CLEAN(clean::mark_records_57(*c));
    case 0x002BAB10u: CLEAN(clean::set_value_and_blocks_1536_002BAB10(*c));
    case 0x002B85D0u: CLEAN(clean::find_string_end_002B85D0(*c));
    case 0x001C6D00u: CLEAN(clean::clock_expired(*c));
    case 0x0016A0C0u: CLEAN(clean::inverse_cubic_pair_0016A0C0(*c));
    case 0x0016A1E0u: CLEAN(clean::move_two_point_pairs_0016A1E0(*c));
    case 0x001D8FD0u: CLEAN(clean::typed_value_as_float_001D8FD0(*c));
    case 0x001D93F0u: CLEAN(clean::reset_timer_state_5116b0(*c));
    case 0x00359280u: CLEAN(clean::percent_to_75_100_00359280(*c));
    case 0x003AF340u: CLEAN(clean::construct_4ce700(*c));
    case 0x00492750u: CLEAN(clean::load_hud_float_tables_00492750(*c));
    case 0x00159270u: CLEAN(clean::sample_keyed_float_00159270(*c));
    case 0x00289950u: CLEAN(clean::construct_4caf38_00289950(*c));
    case 0x0013AD20u: CLEAN(clean::slot_float_208_0013AD20(*c));
    case 0x0013AD80u: CLEAN(clean::slot_float_204(*c));
    case 0x0013ADE0u: CLEAN(clean::slot_float_200(*c));
    case 0x0013AE40u: CLEAN(clean::slot_float_196(*c));
    case 0x0013B3C0u: CLEAN(clean::any_entry_without_bits_0013B3C0(*c));
    case 0x00154C20u: CLEAN(clean::file_request_by_id_00154C20(*c));
    case 0x001566E0u: CLEAN(clean::relocate_offset_table_001566E0(*c));
    case 0x001CC4C0u: CLEAN(clean::reset_entry_from_source_001CC4C0(*c));
    case 0x002B7BC0u: CLEAN(clean::query_status_3e0280(*c));
    case 0x002B8B88u: CLEAN(clean::claim_free_entry_52(*c));
    case 0x00334380u: CLEAN(clean::init_from_descriptor_88(*c));
    case 0x0039CE10u: CLEAN(clean::copy_record_39(*c));
    case 0x0039D7A0u: CLEAN(clean::clear_record_mark_24(*c));
    case 0x003B3C70u: CLEAN(clean::slow_scale_from_flags_003B3C70(*c));
    case 0x003B3D00u: CLEAN(clean::fast_scale_from_flags_003B3D00(*c));
    case 0x0035BF40u: CLEAN(clean::construct_4ce760(*c));
    case 0x0013B120u: CLEAN(clean::pad_get_repeated_0013B120(*c));
    case 0x0013B180u: CLEAN(clean::pad_get_pressed_0013B180(*c));
    case 0x0013B1E0u: CLEAN(clean::pad_get_held_0013B1E0(*c));
    case 0x0013CAB0u: CLEAN(clean::fill_pairs_1000_at_224_0013CAB0(*c));
    case 0x0049B300u: CLEAN(clean::init_block_47a4e0(*c));
    case 0x0021F9E0u: CLEAN(clean::claim_entry_by_id_16(*c));
    case 0x001CC440u: CLEAN(clean::mark_matching_keys_byte_64(*c));
    case 0x001CFC70u: CLEAN(clean::attach_entries_mark_bits_40(*c));
    case 0x0034B0B0u: CLEAN(clean::advance_key_track_0034B0B0(*c));
    case 0x0034B6C0u: CLEAN(clean::find_sorted_u16_entry_768_0034B6C0(*c));
    case 0x00263410u: CLEAN(clean::wrap_floats_72_by_180_00263410(*c));
    case 0x003AAC50u: CLEAN(clean::flag_scale_byte_1_2(*c));
    case 0x0038FF30u: CLEAN(clean::clear_buffer_80_17_words_0038FF30(*c));
    case 0x00395A10u: CLEAN(clean::init_pointer_table_407e40(*c));
    case 0x003591B0u: CLEAN(clean::level_factor_003591B0(*c));
    case 0x001BEE90u: CLEAN(clean::copy_two_typed_values_001BEE90(*c));
    case 0x004A2680u: CLEAN(clean::init_rects_47f340(*c));
    case 0x004A2790u: CLEAN(clean::copy_points_480160(*c));
    case 0x00379960u: CLEAN(clean::twelve_marked_ids_47a748(*c));
    case 0x00379800u: CLEAN(clean::scale_pair_by_flags_00379800(*c));
    case 0x003780D0u: CLEAN(clean::entry_in_range_3780d0(*c));
    case 0x002B7C18u: CLEAN(clean::read_status_entry_3e0280(*c));
    case 0x002BAC40u: CLEAN(clean::has_pair_11_119_002BAC40(*c));
    case 0x002B9258u: CLEAN(clean::clear_bytes_002B9258(*c));
    case 0x002BAB90u: CLEAN(clean::init_channel_48000(*c));
    case 0x0031B550u: CLEAN(clean::u16_at_slot_pointer_0031B550(*c));
    case 0x00136690u: CLEAN(clean::append_to_list_32(*c));
    case 0x001C0A40u: CLEAN(clean::init_record_001C0A40(*c));
    case 0x00395730u: CLEAN(clean::pointer_table_407e40(*c));
    case 0x003592E0u: CLEAN(clean::percent_factor_3592e0(*c));
    case 0x001CFBA0u: CLEAN(clean::advance_float_36(*c));
    case 0x0013CB10u: CLEAN(clean::float_to_u16_at_4(*c));
    case 0x00136700u: CLEAN(clean::remove_from_list_32(*c));
    case 0x00379130u: CLEAN(clean::reset_record_00379130(*c));
    case 0x003783D0u: CLEAN(clean::table_value_003783D0(*c));
    case 0x003C28F0u: CLEAN(clean::match_sequence_003C28F0(*c));
    case 0x001C03C0u: CLEAN(clean::load_scaled_values_001C03C0(*c));
    case 0x001368A0u: CLEAN(clean::remove_link_from_owner_list_001368A0(*c));
    case 0x0013AC90u: CLEAN(clean::point_pair_0013AC90(*c));
    case 0x0049AEC0u: CLEAN(clean::init_float_table_479120(*c));
    case 0x00102860u: CLEAN(clean::read_varint_00102860(*c));
    case 0x0031B400u: CLEAN(clean::push_u16_0031B400(*c));
    case 0x0031B480u: CLEAN(clean::push_u16_0031B480(*c));
    case 0x00102900u: CLEAN(clean::read_signed_varint_00102900(*c));
    case 0x0025AC20u: CLEAN(clean::unlink_entry_0025AC20(*c));
    case 0x003593A0u: CLEAN(clean::reset_entries_003593A0(*c));
    case 0x0025D480u: CLEAN(clean::has_entry_type_5_0025D480(*c));
    case 0x00292AA0u: CLEAN(clean::fighter_is_not_being_hit_00292AA0(*c));
    case 0x002A9420u: CLEAN(clean::foot_supports_construct_002A9420(*c));
    case 0x002AC340u: CLEAN(clean::pad_apply_shortcut_button_combos_002AC340(*c, depth));
    case 0x002AFA30u: CLEAN(clean::stage_get_fighter_start_position_002AFA30(*c, depth));
    case 0x0028F800u: CLEAN(clean::reset_records_0028F800(*c));
    case 0x0028F6B0u: CLEAN(clean::reset_records_0028F6B0(*c));
    case 0x0029CE40u: CLEAN(clean::fighter_may_dash_again_0029CE40(*c));
    case 0x0029C120u: CLEAN(clean::fighter_action_past_first_frames_0029C120(*c));
    case 0x0029C1F0u: CLEAN(clean::fighter_action_is_early_0029C1F0(*c));
    case 0x002A4200u: CLEAN(clean::fighter_receive_contact_002A4200(*c, depth));
    case 0x002A5C80u: CLEAN(clean::fighter_start_hit_reaction_002A5C80(*c, depth));
    case 0x0029A7B0u: CLEAN(clean::fighter_dispatch_heavy_hit_reaction_0029A7B0(*c, depth));
    case 0x0029AE20u: CLEAN(clean::fighter_update_guard_hit_0110_0029AE20(*c, depth));
    case 0x0029ACB0u: CLEAN(clean::fighter_update_just_guard_0111_0029ACB0(*c, depth));
    case 0x00299AA0u: CLEAN(clean::fighter_enter_stagger_0308_00299AA0(*c, depth));
    case 0x002989C0u: CLEAN(clean::fighter_airborne_fall_002989C0(*c, depth));
    case 0x0027C5A0u: CLEAN(clean::battle_start_run_end_phase_0027C5A0(*c));
    case 0x0027D250u: CLEAN(clean::battle_set_winner_and_loser_0027D250(*c, depth));
    case 0x00280420u: CLEAN(clean::combat_reset_fighters_for_round_00280420(*c, depth));
    case 0x00281200u: CLEAN(clean::battle_update_00281200(*c, depth));
    case 0x0027C640u: CLEAN(clean::battle_phase_win_lose_scene_0027C640(*c, depth));
    case 0x0027E360u: CLEAN(clean::battle_phase_bba_scene_0027E360(*c, depth));
    case 0x001D9A50u: CLEAN(clean::combat_loading_screen_task_update_001D9A50(*c, depth));
    case 0x002791C0u: CLEAN(clean::match_state_01_load_002791C0(*c, depth));
    case 0x0028B2A0u: CLEAN(clean::combat_resolve_hit_objects_vs_fighters_0028B2A0(*c, depth));
    case 0x0027D300u: CLEAN(clean::battle_phase_reborn_scene_0027D300(*c, depth));
    case 0x002B4DB0u: CLEAN(clean::fighter_solve_two_joint_ccd_ik_002B4DB0(*c, depth));
    case 0x001D7190u: CLEAN(clean::scene_build_sprites_and_fades_001D7190(*c, depth));
    case 0x00283FA0u: CLEAN(clean::stage_break_matching_pieces_random_motion_00283FA0(*c, depth));
    case 0x002A8C00u: CLEAN(clean::fighter_construct_002A8C00(*c, depth));
    case 0x0027C070u: CLEAN(clean::battle_phase_event_script_0027C070(*c, depth));
    case 0x00279C50u: CLEAN(clean::match_update_00279C50(*c, depth));
    case 0x00278730u: CLEAN(clean::match_state_03_presentation_00278730(*c, depth));
    case 0x0028DF30u: CLEAN(clean::hit_object_construct_matrices_and_fields_0028DF30(*c, depth));
    case 0x0028ABE0u: CLEAN(clean::collision_set_midpoint_contact_if_parallel_motion_0028ABE0(*c, depth));
    case 0x0028AE40u: CLEAN(clean::collision_resolve_object_clash_by_level_0028AE40(*c, depth));
    case 0x0028B1F0u: CLEAN(clean::effect_table_find_max_half_436_0028B1F0(*c));
    case 0x0028BCA0u: CLEAN(clean::effect_table_clear_half_508_0028BCA0(*c));
    case 0x0028BE40u: CLEAN(clean::effect_table_clear_all_and_count_0028BE40(*c));
    case 0x0028BEA0u: CLEAN(clean::effect_table_construct_clear_return_self_0028BEA0(*c));
    case 0x0028BF00u: CLEAN(clean::collision_test_sphere_against_oriented_quad_0028BF00(*c, depth));
    case 0x0028C0F0u: CLEAN(clean::collision_test_swept_point_against_oriented_quad_0028C0F0(*c, depth));
    case 0x0028C310u: CLEAN(clean::collision_build_oriented_quad_from_matrix_0028C310(*c, depth));
    case 0x0028C540u: CLEAN(clean::collision_test_swept_sphere_against_sphere_0028C540(*c, depth));
    case 0x0028C6C0u: CLEAN(clean::collision_test_sphere_against_capsule_0028C6C0(*c, depth));
    case 0x0028C7E0u: CLEAN(clean::collision_sphere_check_first_divides_vec4_0028C7E0(*c, depth));
    case 0x0028C910u: CLEAN(clean::collision_sphere_check_then_divide_vec4_0028C910(*c, depth));
    case 0x0028CC50u: CLEAN(clean::effect_entries_any_half_is_1_or_2_0028CC50(*c));
    case 0x0028CE70u: CLEAN(clean::effect_entries_release_ten_from_table_0028CE70(*c));
    case 0x0028D1E0u: CLEAN(clean::effect_entries_write_14_enable_bytes_0028D1E0(*c));
    case 0x0028D260u: CLEAN(clean::effect_entries_reset_14_blocks_0028D260(*c));
    case 0x0028D450u: CLEAN(clean::object_setup_entry_with_offset_0028D450(*c, depth));
    case 0x0028D570u: CLEAN(clean::object_adjust_vec3_for_kind_0028D570(*c, depth));
    case 0x0028D730u: CLEAN(clean::effect_entry_setup_with_scaled_offset_0028D730(*c, depth));
    case 0x0028E3B0u: CLEAN(clean::attack_state_set_fields_from_arguments_0028E3B0(*c));
    case 0x0028E480u: CLEAN(clean::motion_read_nth_hit_event_parameters_0028E480(*c));
    case 0x0028E700u: CLEAN(clean::effect_slots_init_12_records_0028E700(*c));
    case 0x0028F450u: CLEAN(clean::motion_tracks_reset_others_matching_code_0028F450(*c));
    case 0x0028F760u: CLEAN(clean::effect_slots_fill_free_record_0028F760(*c));
    case 0x0028F8A0u: CLEAN(clean::motion_tracks_construct_and_clear_0028F8A0(*c));
    case 0x0028FB70u: CLEAN(clean::clear_halfword_buffer_and_half_120_0028FB70(*c));
    case 0x0028FC40u: CLEAN(clean::fighter_dash_input_history_clear_0028FC40(*c));
    case 0x003BC7F0u: CLEAN(clean::fighter_action_lookup_value_by_id_003BC7F0(*c));
    case 0x0027B780u: CLEAN(clean::check_type_and_state_match_0027B780(*c));
    case 0x0027B7C0u: CLEAN(clean::fighter_reset_vectors_and_play_motion_0027B7C0(*c, depth));
    case 0x0027B8A0u: CLEAN(clean::object_snapshot_mat4_and_flags_0027B8A0(*c));
    case 0x0027B9C0u: CLEAN(clean::object_reset_child_and_notify_0027B9C0(*c, depth));
    case 0x0027BA70u: CLEAN(clean::combat_apply_area_hit_to_team_fighters_0027BA70(*c, depth));
    case 0x0027DBF0u: CLEAN(clean::object_copy_fields_and_call_children_0027DBF0(*c, depth));
    case 0x0027F5B0u: CLEAN(clean::combat_update_cutscene_and_play_events_0027F5B0(*c, depth));
    case 0x0027F930u: CLEAN(clean::combat_scene_value_is_negative_0027F930(*c));
    case 0x0027FF80u: CLEAN(clean::team_collect_fighters_nearest_to_point_0027FF80(*c, depth));
    case 0x00388AB0u: CLEAN(clean::camera_fight_aim_at_team_fighter_00388AB0(*c, depth));
    case 0x00388BF0u: CLEAN(clean::camera_request_store_vec4_and_enable_flag_00388BF0(*c));
    case 0x00388C20u: CLEAN(clean::camera_fight_set_eye_target_and_commit_00388C20(*c, depth));
    case 0x00388DE0u: CLEAN(clean::rival_director_assign_levels_00388DE0(*c, depth));
    case 0x00389120u: CLEAN(clean::sort_ai_entries_by_distance_to_point_00389120(*c, depth));
    case 0x003892D0u: CLEAN(clean::collect_ai_controls_from_second_team_003892D0(*c, depth));
    case 0x00389410u: CLEAN(clean::rival_director_fade_rivals_in_view_00389410(*c, depth));
    case 0x00389790u: CLEAN(clean::rival_director_construct_00389790(*c));
    case 0x003B4FB0u: CLEAN(clean::add_to_timer_60_or_64_003B4FB0(*c));
    case 0x003B4FF0u: CLEAN(clean::fighter_count_dash_in_field_56_or_58_003B4FF0(*c));
    case 0x003B5050u: CLEAN(clean::combat_stats_accumulate_side_float_003B5050(*c));
    case 0x003B5150u: CLEAN(clean::fighter_hit_record_count_by_kind_003B5150(*c));
    case 0x003B52A0u: CLEAN(clean::raise_half_20_if_active_003B52A0(*c));
    case 0x003B52D0u: CLEAN(clean::combat_stats_increment_side_counter_003B52D0(*c));
    case 0x003B5340u: CLEAN(clean::combat_stats_add_to_valid_total_003B5340(*c));
    case 0x003B53E0u: CLEAN(clean::count_leading_thresholds_below_value_003B53E0(*c));
    case 0x003B5430u: CLEAN(clean::count_leading_u16_below_value_003B5430(*c));
    case 0x003B5480u: CLEAN(clean::count_leading_thresholds_above_value_003B5480(*c));
    case 0x003B54D0u: CLEAN(clean::count_leading_thresholds_above_value_003B54D0(*c));
    case 0x00278B00u: CLEAN(clean::match_build_combat_and_add_fighters_00278B00(*c, depth));
    case 0x00280CF0u: CLEAN(clean::object_find_flagged_entry_and_call_00280CF0(*c, depth));
    case 0x00280E30u: CLEAN(clean::object_call_virtual_with_vec4_or_default_00280E30(*c, depth));
    case 0x00280F90u: CLEAN(clean::copy_node_matrix_from_object_00280F90(*c, depth));
    case 0x00281DC0u: CLEAN(clean::combat_attacker_and_victim_scenes_are_null_00281DC0(*c));
    case 0x00283680u: CLEAN(clean::broken_piece_emit_periodic_random_effect_00283680(*c, depth));
    case 0x00283F30u: CLEAN(clean::mat4_copy_from_indexed_table_00283F30(*c, depth));
    case 0x00284780u: CLEAN(clean::object_store_vec4_table_entry_and_set_flag_00284780(*c, depth));
    case 0x001D1880u: CLEAN(clean::object_init_children_and_allocate_block_001D1880(*c, depth));
    case 0x001D5EB0u: CLEAN(clean::duel_show_001D5EB0(*c, depth));
    case 0x001D8620u: CLEAN(clean::bba_variant_count_001D8620(*c, depth));
    case 0x001DABA0u: CLEAN(clean::file_load_and_decompress_two_requests_001DABA0(*c, depth));
    case 0x00277CC0u: CLEAN(clean::match_leave_pause_00277CC0(*c));
    case 0x0027A860u: CLEAN(clean::record_reset_with_leading_flag_one_0027A860(*c));
    case 0x00284940u: CLEAN(clean::stage_broken_piece_init_from_node_00284940(*c, depth));
    case 0x0028A210u: CLEAN(clean::store_node_position_minus_offset_0028A210(*c));
    case 0x0028A2F0u: CLEAN(clean::object_copy_vec4_from_80_48_to_112_0028A2F0(*c));
    case 0x0028A4C0u: CLEAN(clean::team_find_fighter_slot_0028A4C0(*c));
    case 0x00330FB0u: CLEAN(clean::object_get_drawing_color_00330FB0(*c));
    case 0x00330FE0u: CLEAN(clean::sprite_set_vec4_192_and_update_alpha_rect_00330FE0(*c, depth));
    case 0x00338160u: CLEAN(clean::team_slot_list_unlink_entry_by_loop_00338160(*c));
    case 0x003381C0u: CLEAN(clean::team_slot_list_link_entry_by_loop_003381C0(*c));
    case 0x003385A0u: CLEAN(clean::record_list_pop_earliest_due_entry_003385A0(*c));
    case 0x00338740u: CLEAN(clean::record_list_add_to_free_slot_00338740(*c));
    case 0x00281640u: CLEAN(clean::battle_dispatch_phase_00281640(*c, depth));
    case 0x00333520u: CLEAN(clean::hud_clock_update_for_fighter_00333520(*c, depth));
    case 0x003B4390u: CLEAN(clean::combat_compute_round_result_scores_003B4390(*c, depth));
    case 0x00276E20u: CLEAN(clean::match_state_09_win_or_lose_00276E20(*c, depth));
    case 0x0027A340u: CLEAN(clean::match_active_fighters_settled_for_finish_0027A340(*c, depth));
    case 0x0027B290u: CLEAN(clean::copy_status_gauge_fields_between_structs_0027B290(*c));
    case 0x002A80B0u: CLEAN(clean::fighter_initialize_state_and_gauges_002A80B0(*c, depth));
    case 0x0029E030u: CLEAN(clean::fighter_enter_gauge_full_0005_0029E030(*c, depth));
    case 0x0028DD80u: CLEAN(clean::hit_object_init_and_reset_attack_status_0028DD80(*c, depth));
    case 0x0028DE40u: CLEAN(clean::hit_object_reset_fields_and_attack_status_0028DE40(*c, depth));
    case 0x00297160u: CLEAN(clean::fighter_update_lying_00297160(*c, depth));
    case 0x00297640u: CLEAN(clean::fighter_enter_ground_hit_0502_00297640(*c, depth));
    case 0x00297940u: CLEAN(clean::fighter_apply_bba_hit_reaction_00297940(*c, depth));
    case 0x002B2030u: CLEAN(clean::fighter_control_check_command_request_002B2030(*c, depth));
    case 0x00295120u: CLEAN(clean::fighter_enter_aura_0900_00295120(*c, depth));
    case 0x00294800u: CLEAN(clean::fighter_enter_revive_0901_00294800(*c, depth));
    case 0x002941E0u: CLEAN(clean::fighter_update_revive_0901_002941E0(*c, depth));
    case 0x002A14D0u: CLEAN(clean::fighter_update_ground_shadow_transform_002A14D0(*c, depth));
    case 0x002A1CD0u: CLEAN(clean::fighter_update_foot_ground_ik_002A1CD0(*c, depth));
    case 0x0029FC50u: CLEAN(clean::fighter_update_0029FC50(*c, depth));
    case 0x00295710u: CLEAN(clean::fighter_run_script_command_00295710(*c, depth));
    case 0x001D0700u: CLEAN(clean::scene_reborn_run_sequence_001D0700(*c, depth));
    case 0x00332530u: CLEAN(clean::event_script_run_00332530(*c, depth));
    case 0x001D2980u: CLEAN(clean::combat_run_camera_intro_sequence_001D2980(*c, depth));
    case 0x00283900u: CLEAN(clean::broken_stage_piece_update_fall_and_land_00283900(*c, depth));
    case 0x002A3120u: CLEAN(clean::fighter_get_ground_normal_or_down_002A3120(*c));
    case 0x002A3190u: CLEAN(clean::fighter_get_ground_point_or_origin_002A3190(*c));
    case 0x002A3B70u: CLEAN(clean::fighter_snap_ground_update_matrices_002A3B70(*c, depth));
    case 0x00293CD0u: CLEAN(clean::fighter_enter_follow_curve_0C00_00293CD0(*c, depth));
    case 0x002931D0u: CLEAN(clean::fighter_enter_scripted_0D03_002931D0(*c, depth));
    case 0x00293830u: CLEAN(clean::fighter_enter_scripted_0D02_00293830(*c, depth));
    case 0x00293980u: CLEAN(clean::fighter_enter_scripted_fall_0D01_00293980(*c, depth));
    case 0x00293A10u: CLEAN(clean::fighter_enter_scripted_0D00_00293A10(*c, depth));
    case 0x002B3710u: CLEAN(clean::defense_factor_by_cosmo_level_002B3710(*c));
    case 0x002B3730u: CLEAN(clean::attack_factor_by_cosmo_level_002B3730(*c));
    case 0x002B3750u: CLEAN(clean::cosmo_gain_by_gauge_level_002B3750(*c));
    case 0x002B3770u: CLEAN(clean::gauge_factor_by_character_002B3770(*c));
    case 0x002B3810u: CLEAN(clean::fighter_get_heavy_hit_reaction_entry_002B3810(*c));
    case 0x002B3860u: CLEAN(clean::free_revive_gauge_002B3860(*c));
    case 0x002A6550u: CLEAN(clean::fighter_stop_moving_002A6550(*c));
    case 0x002A69A0u: CLEAN(clean::fighter_refresh_figure_002A69A0(*c, depth));
    case 0x002A6CA0u: CLEAN(clean::fighter_play_random_voice_002A6CA0(*c, depth));
    case 0x002A6F40u: CLEAN(clean::fighter_start_voice_002A6F40(*c, depth));
    case 0x002A73E0u: CLEAN(clean::fighter_start_common_sound_002A73E0(*c, depth));
    case 0x002B37B0u: CLEAN(clean::fighter_starting_gauge_002B37B0(*c));
    case 0x002B38A0u: CLEAN(clean::gauge_factor_by_stage_002B38A0(*c));
    case 0x002B4580u: CLEAN(clean::fighter_status_set_cosmo_002B4580(*c));
    case 0x002A66C0u: CLEAN(clean::fighter_place_at_002A66C0(*c, depth));
    case 0x002A7080u: CLEAN(clean::fighter_play_voice_002A7080(*c, depth));
    case 0x002A71D0u: CLEAN(clean::fighter_play_own_sound_002A71D0(*c, depth));
    case 0x002A74B0u: CLEAN(clean::fighter_play_common_sound_002A74B0(*c, depth));
    case 0x002A77B0u: CLEAN(clean::fighter_enter_fight_002A77B0(*c, depth));
    case 0x002A2CF0u: CLEAN(clean::fighter_update_push_priority_002A2CF0(*c));
    case 0x002A3200u: CLEAN(clean::fighter_update_stage_cell_collision_002A3200(*c, depth));
    case 0x002A36F0u: CLEAN(clean::fighter_collide_stage_cell_triangles_002A36F0(*c, depth));
    case 0x002A4B50u: CLEAN(clean::fighter_raise_or_clear_invulnerable_time_002A4B50(*c));
    case 0x002A4E20u: CLEAN(clean::fighter_restore_life_after_revive_002A4E20(*c));
    case 0x002B0A00u: CLEAN(clean::fighter_set_body_sphere_002B0A00(*c, depth));
    case 0x002B0A90u: CLEAN(clean::fighter_clear_rival_and_codes_002B0A90(*c));
    case 0x002B0AB0u: CLEAN(clean::fighter_leave_team_002B0AB0(*c));
    case 0x002B0B40u: CLEAN(clean::fighter_join_team_002B0B40(*c));
    case 0x002A0FD0u: CLEAN(clean::fighter_spawn_ground_impact_002A0FD0(*c, depth));
    case 0x002A1130u: CLEAN(clean::fighter_spawn_effect_left_at_point_002A1130(*c, depth));
    case 0x002A1320u: CLEAN(clean::fighter_spawn_effect_at_point_002A1320(*c, depth));
    case 0x002A1750u: CLEAN(clean::fighter_spawn_effect_at_matrix_002A1750(*c, depth));
    case 0x002A18F0u: CLEAN(clean::fighter_spawn_node_contact_effect_002A18F0(*c, depth));
    case 0x002A23F0u: CLEAN(clean::foot_forget_ground_002A23F0(*c));
    case 0x002A24B0u: CLEAN(clean::fighter_update_motion_002A24B0(*c, depth));
    case 0x0029F010u: CLEAN(clean::fighter_review_rival_0029F010(*c, depth));
    case 0x0029F140u: CLEAN(clean::fighter_pick_near_rival_0029F140(*c, depth));
    case 0x0029F2E0u: CLEAN(clean::fighter_set_node_rotation_from_rival_0029F2E0(*c, depth));
    case 0x0029F410u: CLEAN(clean::fighter_turn_to_rival_0029F410(*c, depth));
    case 0x00294A50u: CLEAN(clean::fighter_update_aura_0900_00294A50(*c, depth));
    case 0x00297CB0u: CLEAN(clean::cell_contact_init_point_and_down_normal_00297CB0(*c));
    case 0x00297D00u: CLEAN(clean::fighter_stage_collision_state_reset_00297D00(*c));
    case 0x00299570u: CLEAN(clean::fighter_spawn_dust_cloud_00299570(*c, depth));
    case 0x002928E0u: CLEAN(clean::fighter_take_stage_lights_002928E0(*c, depth));
    case 0x002929E0u: CLEAN(clean::fighter_prepare_for_scene_002929E0(*c, depth));
    case 0x00292FF0u: CLEAN(clean::fighter_update_scripted_0D03_00292FF0(*c, depth));
    case 0x002933E0u: CLEAN(clean::fighter_update_scripted_0D02_002933E0(*c, depth));
    case 0x00293AA0u: CLEAN(clean::fighter_update_follow_curve_0C00_00293AA0(*c, depth));
    case 0x0029E250u: CLEAN(clean::fighter_enter_standing_defeat_0602_0029E250(*c, depth));
    case 0x0029B970u: CLEAN(clean::fighter_enter_landing_010E_0029B970(*c, depth));
    case 0x0029BA40u: CLEAN(clean::fighter_enter_fall_010D_0029BA40(*c, depth));
    case 0x002AFD80u: CLEAN(clean::fighter_pair_push_apart_bodies_002AFD80(*c, depth));
    case 0x002A2DA0u: CLEAN(clean::fighter_limit_rival_distance_002A2DA0(*c, depth));
    case 0x002A62C0u: CLEAN(clean::fighter_integrate_velocity_002A62C0(*c, depth));
    case 0x002A61C0u: CLEAN(clean::fighter_velocity_rotate_toward_rival_002A61C0(*c, depth));
    case 0x0029BC30u: CLEAN(clean::fighter_update_run_010B_0029BC30(*c, depth));
    case 0x0029BF40u: CLEAN(clean::fighter_enter_run_010B_0029BF40(*c, depth));
    case 0x0029C820u: CLEAN(clean::fighter_enter_dash_side_up_010A_0029C820(*c, depth));
    case 0x0029C5E0u: CLEAN(clean::fighter_enter_dash_side_down_0109_0029C5E0(*c, depth));
    case 0x0029CA60u: CLEAN(clean::fighter_enter_dash_back_0108_0029CA60(*c, depth));
    case 0x0029CCA0u: CLEAN(clean::fighter_enter_dash_forward_0107_0029CCA0(*c, depth));
    case 0x0029D0A0u: CLEAN(clean::fighter_update_step_0029D0A0(*c, depth));
    case 0x0029D6E0u: CLEAN(clean::fighter_update_free_run_0102_0029D6E0(*c, depth));
    case 0x0029DE50u: CLEAN(clean::fighter_enter_idle_0100_0029DE50(*c, depth));
    case 0x00298420u: CLEAN(clean::fighter_enter_airborne_040A_00298420(*c, depth));
    case 0x00298C10u: CLEAN(clean::fighter_enter_airborne_wall_hit_0403_00298C10(*c, depth));
    case 0x002A4740u: CLEAN(clean::fighter_guard_contact_002A4740(*c, depth));
    case 0x002A5430u: CLEAN(clean::fighter_take_hit_002A5430(*c, depth));
    case 0x002B4BD0u: CLEAN(clean::fighter_status_initialize_fields_and_gauges_002B4BD0(*c, depth));
    case 0x002B4D00u: CLEAN(clean::fighter_status_reset_attack_002B4D00(*c));
    case 0x002B40B0u: CLEAN(clean::fighter_status_set_gauge_count_levels_002B40B0(*c));
    case 0x002B3AB0u: CLEAN(clean::fighter_status_set_cosmo_and_levels_002B3AB0(*c));
    case 0x00290440u: CLEAN(clean::lookup_effect_index_by_id_00290440(*c));
    case 0x003C38B0u: CLEAN(clean::get_lazy_table_vec4_pair_by_index_003C38B0(*c));
    // lote 26: accesores de dos instrucciones
    case 0x0013D090u: CLEAN(clean::get_word(*c, 8));
    case 0x0013EB80u: CLEAN(clean::set_word(*c, 0));
    case 0x001481D0u: CLEAN(clean::get_word(*c, 8));
    case 0x00148420u: CLEAN(clean::get_word(*c, 8));
    case 0x00148530u: CLEAN(clean::get_word(*c, 8));
    case 0x001489F0u: CLEAN(clean::clear_word(*c, 0));
    case 0x0014AB90u: CLEAN(clean::clear_word(*c, 144));
    case 0x0014B7C0u: CLEAN(clean::clear_word(*c, 160));
    case 0x0014C610u: CLEAN(clean::clear_word(*c, 144));
    case 0x0014CAF0u: CLEAN(clean::empty_method(*c));
    case 0x00153BF0u: CLEAN(clean::get_float(*c, 4));
    case 0x00153C00u: CLEAN(clean::get_float(*c, 0));
    case 0x00153C10u: CLEAN(clean::get_float(*c, 8));
    case 0x00153C20u: CLEAN(clean::get_float(*c, 12));
    case 0x00153D00u: CLEAN(clean::return_two_cycles_self(*c));
    case 0x00173F40u: CLEAN(clean::empty_method(*c));
    case 0x00184480u: CLEAN(clean::get_u8(*c, 132));
    // lote 31: accesores y metodos vacios de dos instrucciones (sin_modulo)
    case 0x00276190u: CLEAN(clean::empty_method(*c));
    case 0x002761A0u: CLEAN(clean::empty_method(*c));
    case 0x002F9128u: CLEAN(clean::empty_method(*c));
    case 0x002FAAD8u: CLEAN(clean::return_constant(*c, 0u));
    case 0x002FAC78u: CLEAN(clean::empty_method(*c));
    case 0x002FAE58u: CLEAN(clean::empty_method(*c));
    case 0x002FCCB0u: CLEAN(clean::return_constant(*c, 0u));
    case 0x002FE800u: CLEAN(clean::empty_method(*c));
    case 0x002FE808u: CLEAN(clean::empty_method(*c));
    case 0x002FE840u: CLEAN(clean::return_constant(*c, 0u));
    case 0x002FEA88u: CLEAN(clean::return_constant(*c, 0u));
    case 0x00300370u: CLEAN(clean::empty_method(*c));
    case 0x003007C8u: CLEAN(clean::empty_method(*c));
    case 0x003010A8u: CLEAN(clean::return_constant(*c, 0u));
    case 0x00305AF8u: CLEAN(clean::return_second_minus_8(*c));
    case 0x00308838u: CLEAN(clean::get_word(*c, 72));
    case 0x0030B9C0u: CLEAN(clean::empty_method(*c));
    case 0x0030D538u: CLEAN(clean::set_word(*c, 4052));
    case 0x0030D540u: CLEAN(clean::get_word(*c, 4052));
    case 0x0030DEC8u: CLEAN(clean::set_word(*c, 0));
    case 0x0030DF48u: CLEAN(clean::set_word(*c, 12));
    case 0x0030EAA8u: CLEAN(clean::return_constant(*c, 0u));
    case 0x0030EB80u: CLEAN(clean::return_constant(*c, 1u));
    case 0x0030EC08u: CLEAN(clean::return_constant(*c, 1u));
    case 0x0030EC10u: CLEAN(clean::return_constant(*c, 0u));
    case 0x0030EDB0u: CLEAN(clean::return_constant(*c, 0u));
    case 0x0030EF60u: CLEAN(clean::return_constant(*c, 1u));
    case 0x0030EF68u: CLEAN(clean::return_constant(*c, 0u));
    case 0x003108E0u: CLEAN(clean::empty_method(*c));
    case 0x00310A88u: CLEAN(clean::get_word(*c, 4));
    case 0x00311120u: CLEAN(clean::return_constant(*c, 17u));
    case 0x00311590u: CLEAN(clean::get_word(*c, 8));
    case 0x00311628u: CLEAN(clean::set_word(*c, 60));
    // lote 32: hojas de entre dos y tres instrucciones (sin_modulo, graphics_vu y luchador)
    case 0x00148970u: CLEAN(clean::clear_two_words_8_12(*c));
    case 0x00153B90u: CLEAN(clean::clear_globals_004EE02C(*c));
    case 0x001D8D00u: CLEAN(clean::set_byte_word_224(*c));
    case 0x002FA220u: CLEAN(clean::get_global_004068B8(*c));
    case 0x002FB658u: CLEAN(clean::clear_two_words_0_4(*c));
    case 0x002FE338u: CLEAN(clean::is_equal_14072(*c));
    case 0x002FE6A0u: CLEAN(clean::set_two_words_0_4(*c));
    case 0x00311C08u: CLEAN(clean::empty_method(*c));
    case 0x00313F40u: CLEAN(clean::get_word(*c, 8));
    case 0x00314BC0u: CLEAN(clean::get_word(*c, 60));
    case 0x003166B0u: CLEAN(clean::return_two_cycles_self(*c));
    case 0x003168D0u: CLEAN(clean::empty_method(*c));
    case 0x00318BA0u: CLEAN(clean::get_word(*c, 16));
    case 0x0031A6F0u: CLEAN(clean::add_to_self(*c, 4u));
    case 0x0031A740u: CLEAN(clean::add_to_self(*c, 36u));
    case 0x0031D850u: CLEAN(clean::set_float(*c, 192));
    case 0x00320AF0u: CLEAN(clean::get_global_gp_28652(*c));
    case 0x00320B10u: CLEAN(clean::get_word(*c, 4));
    case 0x00320D60u: CLEAN(clean::clear_word(*c, 4));
    case 0x00320D70u: CLEAN(clean::get_word(*c, 4));
    case 0x00329460u: CLEAN(clean::get_u8(*c, 14));
    // lote 33: hojas de tres o cuatro instrucciones (sin_modulo y graphics_vu)
    case 0x0013F5B0u: CLEAN(clean::clear_three_words_0_4_8(*c));
    case 0x001507D0u: CLEAN(clean::copy_field_16_to_96_after_set_128(*c));
    case 0x003008C0u: CLEAN(clean::get_through_pointer(*c, 8052, 32));
    case 0x00305E80u: CLEAN(clean::get_through_pointer(*c, 8120, 124));
    case 0x00305E90u: CLEAN(clean::set_through_pointer(*c, 8120, 128));
    case 0x00307070u: CLEAN(clean::set_global_word(*c, 0x004068F0u));
    case 0x00307358u: CLEAN(clean::get_through_pointer(*c, 8120, 4476));
    case 0x003079E0u: CLEAN(clean::get_through_pointer(*c, 8120, 4312));
    case 0x003098F8u: CLEAN(clean::set_global_word(*c, 0x004068B4u));
    case 0x00309908u: CLEAN(clean::get_global_word(*c, 0x004068B4u));
    case 0x0030C140u: CLEAN(clean::set_pair_words(*c, 324, 328));
    case 0x0030F080u: CLEAN(clean::return_address(*c, 0x004782B0u));
    case 0x0030F310u: CLEAN(clean::is_word_zero(*c));
    case 0x00311198u: CLEAN(clean::return_address(*c, 0x00478738u));
    case 0x00311478u: CLEAN(clean::is_at_least_6175(*c));
    case 0x00311518u: CLEAN(clean::set_global_word(*c, 0x00406A1Cu));
    case 0x00312528u: CLEAN(clean::set_global_word(*c, 0x00406DF4u));
    case 0x00312538u: CLEAN(clean::get_global_word(*c, 0x00406DF4u));
    case 0x00312A68u: CLEAN(clean::set_through_pointer(*c, 40, 4));
    case 0x00312AD8u: CLEAN(clean::return_address(*c, 0x00478940u));
    case 0x003131D8u: CLEAN(clean::return_35_unless_zero(*c));
    case 0x00313520u: CLEAN(clean::get_global_double_00407068(*c));
    case 0x00313680u: CLEAN(clean::set_global_double_00407068(*c));
    case 0x0031A6E0u: CLEAN(clean::set_two_bytes_36_37(*c));
    case 0x0031CFF0u: CLEAN(clean::get_field_36_then_16(*c));
    case 0x0031F250u: CLEAN(clean::set_byte_one_at_4(*c));
    case 0x00320B00u: CLEAN(clean::set_word_4_return_value(*c));
    case 0x0032FD30u: CLEAN(clean::is_word_not_zero(*c));
    // lote 34: hojas de cuatro instrucciones (sin_modulo y graphics_vu)
    case 0x002FA4D0u: CLEAN(clean::set_global_004068B8_return_zero(*c));
    case 0x002FD870u: CLEAN(clean::clear_words_0_12_144(*c));
    case 0x002FE470u: CLEAN(clean::clear_words_508_512(*c));
    case 0x00305E70u: CLEAN(clean::set_pointer_field_124_one(*c));
    case 0x00307080u: CLEAN(clean::pointer_field_4264_nonzero(*c));
    case 0x00307ED8u: CLEAN(clean::set_word_76_return_zero(*c, 3u));
    case 0x00309560u: CLEAN(clean::clear_three_doublewords(*c));
    case 0x00309800u: CLEAN(clean::set_word_76_return_zero(*c, 4u));
    case 0x0030B5E0u: CLEAN(clean::get_indexed_word(*c, 2564u));
    case 0x0030B9B0u: CLEAN(clean::clear_two_set_8(*c));
    case 0x0030CA00u: CLEAN(clean::set_indexed_word_3368(*c));
    case 0x0030F270u: CLEAN(clean::clear_words_8_0_4(*c));
    case 0x0030F280u: CLEAN(clean::set_words_8_0_clear_4(*c));
    case 0x00311A50u: CLEAN(clean::set_pair_at_96(*c));
    case 0x00318BB0u: CLEAN(clean::or_into_word_140(*c));
    case 0x00326B70u: CLEAN(clean::invert_word_16(*c));
    case 0x00327AA0u: CLEAN(clean::store_sign_extended_80(*c));
    // lote 35: hojas de cuatro y cinco instrucciones
    case 0x00150640u: CLEAN(clean::set_flag_through_field_256(*c));
    case 0x002FFC58u: CLEAN(clean::increment_pointer_field_32(*c));
    case 0x0030A7E8u: CLEAN(clean::copy_flag_to_a1(*c));
    case 0x0030DED0u: CLEAN(clean::copy_two_doublewords(*c, 312u, 320u));
    case 0x0030DEE8u: CLEAN(clean::copy_two_doublewords(*c, 328u, 336u));
    case 0x0030DF00u: CLEAN(clean::copy_two_doublewords(*c, 344u, 352u));
    case 0x0030DF18u: CLEAN(clean::copy_two_doublewords(*c, 360u, 368u));
    case 0x0030ECE8u: CLEAN(clean::set_four_words_0_4_8_12(*c));
    case 0x0030F290u: CLEAN(clean::clear_four_words(*c));
    case 0x0030F2A8u: CLEAN(clean::set_one_and_two_words(*c));
    case 0x00310AD0u: CLEAN(clean::set_three_bytes_at_20(*c));
    case 0x00311250u: CLEAN(clean::set_globals_406A10(*c));
    case 0x0049ADE0u: CLEAN(clean::set_two_globals_2048(*c));
    // lote 36: hojas de cinco y seis instrucciones
    case 0x002FD858u: CLEAN(clean::clear_five_words(*c, 144u));
    case 0x002FE540u: CLEAN(clean::clear_five_words(*c, 16u));
    case 0x00304108u: CLEAN(clean::copy_two_words_172_168(*c));
    case 0x00307C08u: CLEAN(clean::decrement_counter_4276(*c));
    case 0x0030A070u: CLEAN(clean::clear_five_words(*c, 16u));
    case 0x0030DD28u: CLEAN(clean::set_slot_word(*c, 7976u));
    case 0x0030DD40u: CLEAN(clean::get_slot_word(*c, 7976u));
    case 0x0030DD58u: CLEAN(clean::set_slot_word(*c, 7980u));
    case 0x0030DD70u: CLEAN(clean::get_slot_word(*c, 7980u));
    case 0x003140B0u: CLEAN(clean::combine_words_16_shifted_12(*c));
    case 0x003211B0u: CLEAN(clean::increment_doubleword_16(*c));
    case 0x0032E730u: CLEAN(clean::set_592_copy_field_to_640_0032E730(*c));
    // lote 37: hojas de graphics_vu y sin_modulo
    case 0x00148050u: CLEAN(clean::clear_four_words_byte_16(*c));
    case 0x00148BC0u: CLEAN(clean::init_vector_zero_zero_zero_one(*c));
    case 0x0014F060u: CLEAN(clean::index_table_entry_272_0014F060(*c));
    case 0x00311CB8u: CLEAN(clean::clear_five_words_4_60(*c));
    case 0x00319690u: CLEAN(clean::extract_field_53(*c, 48u));
    case 0x00319850u: CLEAN(clean::clear_four_halfwords(*c));
    case 0x0031D660u: CLEAN(clean::extract_field_53(*c, 16u));
    case 0x0031DCF0u: CLEAN(clean::extract_field_53(*c, 16u));
    case 0x0031E170u: CLEAN(clean::or_signed_into_doubleword_32(*c));
    case 0x0031E610u: CLEAN(clean::add_112_unless_null(*c));
    // lote 38: hojas de siete y ocho instrucciones
    case 0x00153C30u: CLEAN(clean::copy_word_and_halfwords_6(*c));
    case 0x002FB408u: CLEAN(clean::init_nine_slots(*c));
    case 0x002FBC30u: CLEAN(clean::read_word_4900_116(*c));
    case 0x0030C308u: CLEAN(clean::read_two_words_3368(*c));
    case 0x0030D548u: CLEAN(clean::init_max_signed_doubleword(*c));
    case 0x0030DD88u: CLEAN(clean::slot_word_nonzero_7988(*c));
    case 0x00310A90u: CLEAN(clean::store_three_words_and_flag(*c));
    case 0x0031A030u: CLEAN(clean::float_difference_136_to_int(*c));
    case 0x0031CA60u: CLEAN(clean::extract_field_53_indirect_36(*c));
    case 0x0031CFD0u: CLEAN(clean::or_signed_into_indirect_16(*c));
    case 0x0031E150u: CLEAN(clean::and_not_signed_into_doubleword_32(*c));
    case 0x003296A0u: CLEAN(clean::init_vtable_4CCA10(*c));
    // lote 39: hojas de ocho instrucciones
    case 0x002FBC50u: CLEAN(clean::read_word_116(*c, 4924u));
    case 0x002FC3C8u: CLEAN(clean::write_word_116(*c, 4880u));
    case 0x002FC3E8u: CLEAN(clean::read_word_116(*c, 4880u));
    case 0x002FC408u: CLEAN(clean::write_word_116(*c, 4884u));
    case 0x002FC428u: CLEAN(clean::read_word_116(*c, 4884u));
    case 0x0030A4D0u: CLEAN(clean::init_minus_three_one(*c));
    // lote 40: hojas y saltos de cola cortos
    case 0x00316440u: CLEAN(clean::init_four_ones_and_zero_16(*c));
    case 0x00318870u: CLEAN(clean::init_three_zero_vtable_4CBF78(*c));
    case 0x0031CFB0u: CLEAN(clean::and_not_signed_into_indirect_16(*c));
    case 0x0013EF40u: CLEAN(clean::init_vtable_4B99F0_and_zeros(*c));
    case 0x002FE298u: CLEAN(clean::copy_three_words_156_to_2352(*c));
    case 0x00306610u: CLEAN(clean::pack_doubleword_32_28_32(*c));
    case 0x00327760u: CLEAN(clean::send_packet_after_header(*c, 32, 2, depth));
    case 0x003278C0u: CLEAN(clean::send_packet_after_header(*c, 32, 2, depth));
    case 0x00327A50u: CLEAN(clean::send_packet_after_header(*c, 80, 5, depth));
    case 0x00327C20u: CLEAN(clean::send_packet_after_header(*c, 80, 5, depth));
    case 0x00327DD0u: CLEAN(clean::send_packet_after_header(*c, 32, 2, depth));
    case 0x00327FB0u: CLEAN(clean::send_packet_after_header(*c, 32, 2, depth));
    case 0x00328140u: CLEAN(clean::send_packet_after_header(*c, 64, 4, depth));
    case 0x00328AE0u: CLEAN(clean::send_packet_after_header(*c, 32, 2, depth));
    case 0x003284E0u: CLEAN(clean::send_fixed_packet_479100(*c, depth));
    case 0x00309758u: CLEAN(clean::clear_72_76_then_30dc40(*c, depth));
    case 0x0030ECC0u: CLEAN(clean::clear_four_args_then_30ece8(*c, depth));
    case 0x002F8B48u: CLEAN(clean::release_if_present_2cab78(*c, depth));
    case 0x002FE300u: CLEAN(clean::lookup_word_20_24_through_120(*c));
    case 0x003014E8u: CLEAN(clean::flag_unless_max_int_3684(*c));
    case 0x003080C8u: CLEAN(clean::kind_1_to_4_and_word_68_zero(*c));
    case 0x0030BEA0u: CLEAN(clean::other_kind_is_four_76(*c));
    case 0x003196D0u: CLEAN(clean::address_by_byte_43(*c));
    case 0x00319700u: CLEAN(clean::address_by_byte_42(*c));
    case 0x00319730u: CLEAN(clean::address_by_byte_41(*c));
    // lote 41
    case 0x00319760u: CLEAN(clean::address_by_byte(*c, 8u, 40u, 4));
    case 0x003291E0u: CLEAN(clean::init_zeros_vtable_at_16(*c, dato::tv_vertices_con_normales));
    case 0x0032FD40u: CLEAN(clean::init_vtable_4CD158_clear_16(*c));
    case 0x002FF170u: CLEAN(clean::address_by_index_116(*c));
    case 0x00302A00u: CLEAN(clean::reset_links_and_16(*c));
    case 0x00306008u: CLEAN(clean::advance_kind_4(*c, 3u));
    case 0x00306030u: CLEAN(clean::advance_kind_4(*c, 2u));
    case 0x003075F0u: CLEAN(clean::tail_2e8b20_base_in_a1(*c, depth));
    case 0x00307618u: CLEAN(clean::tail_2e8b20_base_in_a0(*c, depth));
    case 0x0030BC30u: CLEAN(clean::clear_words_0_to_30(*c));
    case 0x0030F368u: CLEAN(clean::outside_minus_one_to_one(*c));
    case 0x003109D0u: CLEAN(clean::clear_and_count_down(*c, 0x00406938u));
    case 0x00311CD0u: CLEAN(clean::clear_and_count_down(*c, 0x00406DF0u));
    case 0x00310A38u: CLEAN(clean::bytes_20_22_then_tail(*c, 0x002E22B0u, depth));
    case 0x00310A60u: CLEAN(clean::bytes_20_22_then_tail(*c, 0x002E2508u, depth));
    case 0x00311970u: CLEAN(clean::take_from_run(*c));
    case 0x00153E60u: CLEAN(clean::span_between_offsets_20(*c));
    case 0x002FB428u: CLEAN(clean::clear_three_quads(*c));
    case 0x002FD960u: CLEAN(clean::big_endian_word(*c));
    // lote 42
    case 0x002A9630u: CLEAN(clean::thunk_this_minus(*c, 192u, 0x001DDE50u, depth));
    case 0x002A9670u: CLEAN(clean::thunk_this_minus(*c, 192u, 0x001DDCF0u, depth));
    case 0x002A9680u: CLEAN(clean::thunk_this_minus(*c, 192u, 0x002928B0u, depth));
    case 0x002A96C0u: CLEAN(clean::thunk_this_minus(*c, 15104u, 0x00295710u, depth));
    case 0x003313A0u: CLEAN(clean::thunk_adjusted_this_331010(*c, depth));
    case 0x0030A800u: CLEAN(clean::fill_negative_slots(*c));
    case 0x0030B8E8u: CLEAN(clean::read_slot_entry_68(*c));
    case 0x0031D210u: CLEAN(clean::init_identity_2x4(*c));
    case 0x00325080u: CLEAN(clean::offset_fixed_point_pair(*c));
    case 0x002FA858u: CLEAN(clean::pointer_if_count_not_positive(*c, 3340u, 8188u, 64u));
    case 0x00305C68u: CLEAN(clean::pointer_if_count_not_positive(*c, 2768u, 8120u, 136u));
    case 0x00308360u: CLEAN(clean::clamp_step_kind(*c));
    case 0x003116D0u: CLEAN(clean::copy_pair_when_ready(*c));
    case 0x0031A180u: CLEAN(clean::set_owner_and_flag_64(*c));
    case 0x0031CF80u: CLEAN(clean::replace_low_bits_of_tag(*c));
    case 0x0030D028u: CLEAN(clean::forward_pair_to_30d060(*c, depth));
    // lote 43
    case 0x00327780u: CLEAN(clean::pack_three_fields(*c, 8u, 16u, 32u));
    case 0x00327A70u: CLEAN(clean::pack_three_fields(*c, 15u, 32u, 64u));
    case 0x003285C0u: CLEAN(clean::pack_three_fields(*c, 24u, 32u, 32u));
    case 0x00327DF0u: CLEAN(clean::set_record_bit_17(*c));
    case 0x003281C0u: CLEAN(clean::replace_two_low_fields_at_64(*c));
    case 0x003281F0u: CLEAN(clean::replace_two_fields_at_32(*c, 2u, 9u, 0xFFFFFDE3u));
    case 0x00328230u: CLEAN(clean::replace_two_fields_at_32(*c, 5u, 6u, 0xFFFFFE1Fu));
    case 0x00329110u: CLEAN(clean::fill_record_if_free(*c));
    case 0x0032E4B0u: CLEAN(clean::set_target_304_and_flag_64(*c));
    case 0x002FBD70u: CLEAN(clean::advance_counter_of_116_byte_record(*c));
    case 0x002FC650u: CLEAN(clean::add_carry_into_high_word(*c));
    case 0x003039B0u: CLEAN(clean::copy_four_words_and_three_values(*c));
    case 0x0030BE68u: CLEAN(clean::is_state_4_idle(*c));
    case 0x0030DC08u: CLEAN(clean::link_row_and_column(*c));
    case 0x0031A700u: CLEAN(clean::record_36_if_kind_matches(*c));
    case 0x0032CE00u: CLEAN(clean::push_into_12_slots(*c));
    // lote 44
    case 0x0015EB60u: CLEAN(clean::step_back_192_and_jump_3178a0(*c, depth));
    case 0x00275510u: CLEAN(clean::step_back_192_and_jump_2750c0(*c, depth));
    case 0x002FE2C8u: CLEAN(clean::find_116_byte_record(*c));
    case 0x0030CEE0u: CLEAN(clean::read_rate_pair(*c));
    case 0x003225B0u: CLEAN(clean::swap_three_word_pairs(*c));
    case 0x00327E20u: CLEAN(clean::set_two_bits_14_15(*c));
    case 0x00328350u: CLEAN(clean::set_field_at_bit_35(*c));
    // lote 45
    case 0x0014D5C0u: CLEAN(clean::texture_construct_0014D5C0(*c));
    case 0x0030BCF8u: CLEAN(clean::clamp_to_window(*c));
    case 0x0030D568u: CLEAN(clean::accumulate_range_sample(*c));
    case 0x0030DBC8u: CLEAN(clean::link_slot_pair(*c));
    case 0x00310990u: CLEAN(clean::reset_volume_block(*c));
    case 0x0031CCD0u: CLEAN(clean::identity_quat_basis(*c));
    case 0x00324530u: CLEAN(clean::attach_if_free(*c, 128u, 148u));
    case 0x00326250u: CLEAN(clean::attach_if_free(*c, 240u, 252u));
    case 0x0032F2C0u: CLEAN(clean::tile_is_opaque(*c));
    // lote 46
    case 0x001483E0u: CLEAN(clean::clear_entry_flags_001483E0(*c));
    case 0x002FF0D0u: CLEAN(clean::find_terminator_002FF0D0(*c));
    case 0x00309218u: CLEAN(clean::find_empty_slot_00309218(*c));
    case 0x0030A490u: CLEAN(clean::record_is_idle_0030A490(*c));
    case 0x003278E0u: CLEAN(clean::pack_record_doubleword(*c, 24u, 32u));
    case 0x00327FD0u: CLEAN(clean::pack_record_doubleword(*c, 32u, 48u));
    // lote 47
    case 0x00150660u: CLEAN(clean::apply_to_current_entry_00150660(*c));
    case 0x002FB500u: CLEAN(clean::classify_record_002FB500(*c));
    case 0x0030F5C0u: CLEAN(clean::find_slot_by_tag_0030F5C0(*c));
    case 0x00310840u: CLEAN(clean::map_code_00310840(*c));
    case 0x00321990u: CLEAN(clean::contains_word_00321990(*c));
    case 0x00321EC0u: CLEAN(clean::swap_quadword_00321EC0(*c));
    // lote 48
    case 0x002FB668u: CLEAN(clean::store_block_16_002FB668(*c));
    case 0x002FB6B0u: CLEAN(clean::load_block_16_002FB6B0(*c));
    case 0x00305DE0u: CLEAN(clean::find_member_00305DE0(*c));
    case 0x00305E28u: CLEAN(clean::find_counted_member_00305E28(*c));
    case 0x0030B1C8u: CLEAN(clean::current_value_0030B1C8(*c));
    case 0x0030D790u: CLEAN(clean::init_record_0030D790(*c));
    case 0x0031DDF0u: CLEAN(clean::pack_rect_0031DDF0(*c));
    case 0x003219E0u: CLEAN(clean::word_at_index_003219E0(*c));
    case 0x003254B0u: CLEAN(clean::queue_dma_tag_003254B0(*c));
    case 0x0013F640u: CLEAN(clean::construct_0013F640(*c));
    // lote 49
    case 0x00303E60u: CLEAN(clean::toggle_query_00303E60(*c));
    case 0x003064F0u: CLEAN(clean::sector_of_003064F0(*c));
    case 0x0030E4D0u: CLEAN(clean::average_0030E4D0(*c));
    // lote 50
    case 0x0031D610u: CLEAN(clean::merge_field_0031D610(*c));
    case 0x0031DCA0u: CLEAN(clean::merge_field_0031D610(*c));
    case 0x0032F7A0u: CLEAN(clean::element_of_0032F7A0(*c));
    case 0x001506B0u: CLEAN(clean::set_child_value_001506B0(*c));
    case 0x00303710u: CLEAN(clean::copy_settings_00303710(*c));
    case 0x0030C5F8u: CLEAN(clean::direction_code_0030C5F8(*c));
    // lote 51
    case 0x00316D30u: CLEAN(clean::construct_00316D30(*c));
    case 0x0031CA10u: CLEAN(clean::merge_field_0031CA10(*c));
    case 0x0031D5C0u: CLEAN(clean::clear_field_bits_0031D5C0(*c));
    case 0x0031DC50u: CLEAN(clean::clear_field_bits_0031D5C0(*c));
    case 0x00327AB0u: CLEAN(clean::pack_fields_00327AB0(*c));
    case 0x00327E60u: CLEAN(clean::pack_fields_00327E60(*c));
    // lote 52
    case 0x003195D0u: CLEAN(clean::clear_field_48_003195D0(*c));
    case 0x00319630u: CLEAN(clean::set_field_48_00319630(*c));
    case 0x00319D60u: CLEAN(clean::construct_00319D60(*c));
    case 0x0031C9B0u: CLEAN(clean::clear_field_0031C9B0(*c));
    case 0x00328270u: CLEAN(clean::pack_fields_00328270(*c));
    case 0x002F8F20u: CLEAN(clean::copy_layout_002F8F20(*c));
    case 0x0031D7D0u: CLEAN(clean::build_quad_0031D7D0(*c));
    // lote 53
    case 0x00303CA8u: CLEAN(clean::compatible_00303CA8(*c));
    case 0x003255F0u: CLEAN(clean::write_quadword_003255F0(*c));
    // lote 55
    case 0x00328160u: CLEAN(clean::pack_tag_00328160(*c));
    case 0x00328390u: CLEAN(clean::pack_tag_00328390(*c));
    case 0x00301A58u: CLEAN(clean::offset_in_ranges_00301A58(*c));
    case 0x003168E0u: CLEAN(clean::set_window_003168E0(*c));
    // lote 56
    // lote 57
    case 0x00150270u: CLEAN(clean::forward_00150270_to_14f5c0(*c, depth));
    case 0x0018AA20u: CLEAN(clean::forward_0018aa20_to_3216b0(*c, depth));
    case 0x00220E80u: CLEAN(clean::forward_00220e80_to_220630(*c, depth));
    case 0x00314BB0u: CLEAN(clean::forward_00314bb0_to_2ce8e8(*c, depth));
    case 0x00314BD0u: CLEAN(clean::forward_00314bd0_to_10f480(*c, depth));
    case 0x00314BE0u: CLEAN(clean::forward_00314be0_to_10f4a0(*c, depth));
    case 0x00318BC0u: CLEAN(clean::forward_00318bc0_to_3219e0(*c, depth));
    case 0x0031EBC0u: CLEAN(clean::forward_0031ebc0_to_31e4b0(*c, depth));
    case 0x0031EBD0u: CLEAN(clean::forward_0031ebd0_to_31e840(*c, depth));
    case 0x0031EC10u: CLEAN(clean::forward_0031ec10_to_31e710(*c, depth));
    case 0x0031ED20u: CLEAN(clean::forward_0031ed20_to_10f380(*c, depth));
    case 0x003203B0u: CLEAN(clean::forward_003203b0_to_31fc80(*c, depth));
    case 0x003203D0u: CLEAN(clean::forward_003203d0_to_31f9c0(*c, depth));
    case 0x003203F0u: CLEAN(clean::forward_003203f0_to_31f700(*c, depth));
    case 0x00324980u: CLEAN(clean::forward_00324980_to_324790(*c, depth));
    case 0x0032FB00u: CLEAN(clean::forward_0032fb00_to_32e750(*c, depth));
    case 0x0031EBF0u: CLEAN(clean::forward_0031ebf0_to_31e630(*c, depth));
    case 0x0031ED30u: CLEAN(clean::forward_0031ed30_to_10f280(*c, depth));
    case 0x0014CA80u: CLEAN(clean::forward_0014ca80_to_148690(*c, depth));
    case 0x0014EB50u: CLEAN(clean::forward_0014eb50_to_14da00(*c, depth));
    case 0x0014EB60u: CLEAN(clean::forward_0014eb60_to_14da30(*c, depth));
    case 0x0014EBB0u: CLEAN(clean::forward_0014ebb0_to_14e390(*c, depth));
    case 0x0015B4A0u: CLEAN(clean::forward_0015b4a0_to_159ef0(*c, depth));
    case 0x0015B4B0u: CLEAN(clean::forward_0015b4b0_to_159f20(*c, depth));
    case 0x0015B4F0u: CLEAN(clean::forward_0015b4f0_to_15a3d0(*c, depth));
    case 0x00189200u: CLEAN(clean::forward_00189200_to_188330(*c, depth));
    case 0x00189250u: CLEAN(clean::forward_00189250_to_188430(*c, depth));
    case 0x00189260u: CLEAN(clean::forward_00189260_to_188460(*c, depth));
    case 0x001892A0u: CLEAN(clean::forward_001892a0_to_1886f0(*c, depth));
    case 0x00321470u: CLEAN(clean::forward_00321470_to_3211a0(*c, depth));
    case 0x00321480u: CLEAN(clean::forward_00321480_to_321190(*c, depth));
    case 0x00329AE0u: CLEAN(clean::forward_00329ae0_to_31c370(*c, depth));
    case 0x00329BA0u: CLEAN(clean::forward_00329ba0_to_31c400(*c, depth));
    case 0x00329CD0u: CLEAN(clean::forward_00329cd0_to_31c2f0(*c, depth));
    case 0x002F8B70u: CLEAN(clean::forward_002f8b70_to_2caac8(*c, depth));
    case 0x002F8BB0u: CLEAN(clean::forward_002f8bb0_to_2cb0a0(*c, depth));
    case 0x002F8BE0u: CLEAN(clean::forward_002f8be0_to_2c9c60(*c, depth));
    case 0x002F8CC8u: CLEAN(clean::forward_002f8cc8_to_2ca0a0(*c, depth));
    case 0x002F8D30u: CLEAN(clean::forward_002f8d30_to_2c9f70(*c, depth));
    case 0x002FAE40u: CLEAN(clean::forward_002fae40_to_2fc550(*c, depth));
    case 0x002FD840u: CLEAN(clean::forward_002fd840_to_30f130(*c, depth));
    case 0x002FE528u: CLEAN(clean::forward_002fe528_to_2fe540(*c, depth));
    case 0x002FE798u: CLEAN(clean::forward_002fe798_to_2dd5d8(*c, depth));
    case 0x002FE7B0u: CLEAN(clean::forward_002fe7b0_to_2dd658(*c, depth));
    case 0x002FE7E8u: CLEAN(clean::forward_002fe7e8_to_2fd840(*c, depth));
    case 0x002FE810u: CLEAN(clean::forward_002fe810_to_2dfcc8(*c, depth));
    case 0x002FE828u: CLEAN(clean::forward_002fe828_to_2dfce0(*c, depth));
    case 0x00300600u: CLEAN(clean::forward_00300600_to_2fe558(*c, depth));
    case 0x00300668u: CLEAN(clean::forward_00300668_to_2eb5c8(*c, depth));
    case 0x003056B8u: CLEAN(clean::forward_003056b8_to_2eeb70(*c, depth));
    case 0x003080A8u: CLEAN(clean::forward_003080a8_to_30bd38(*c, depth));
    case 0x0030B298u: CLEAN(clean::forward_0030b298_to_309058(*c, depth));
    case 0x0030C2F0u: CLEAN(clean::forward_0030c2f0_to_30c308(*c, depth));
    case 0x0030C700u: CLEAN(clean::forward_0030c700_to_2e2ab8(*c, depth));
    case 0x00311A20u: CLEAN(clean::forward_00311a20_to_312a88(*c, depth));
    case 0x003130F8u: CLEAN(clean::forward_003130f8_to_129090(*c, depth));
    case 0x00313508u: CLEAN(clean::forward_00313508_to_313680(*c, depth));
    case 0x002F8BC8u: CLEAN(clean::forward_002f8bc8_to_2c9bd0(*c, depth));
    case 0x002F9D08u: CLEAN(clean::forward_002f9d08_to_2fc428(*c, depth));
    case 0x002F9D20u: CLEAN(clean::forward_002f9d20_to_2fc428(*c, depth));
    case 0x00301290u: CLEAN(clean::forward_00301290_to_2fc428(*c, depth));
    case 0x00302550u: CLEAN(clean::forward_00302550_to_2fc428(*c, depth));
    case 0x00308348u: CLEAN(clean::forward_00308348_to_30dc40(*c, depth));
    case 0x003096A0u: CLEAN(clean::forward_003096a0_to_30dc40(*c, depth));
    case 0x00311000u: CLEAN(clean::forward_00311000_to_2e2768(*c, depth));
    case 0x00311018u: CLEAN(clean::forward_00311018_to_2e2760(*c, depth));
    case 0x00311720u: CLEAN(clean::forward_00311720_to_312448(*c, depth));
    case 0x00311770u: CLEAN(clean::forward_00311770_to_310a90(*c, depth));
    case 0x002F9D38u: CLEAN(clean::forward_002f9d38_to_2fc408(*c, depth));
    case 0x002FE8A8u: CLEAN(clean::forward_002fe8a8_to_2fb720(*c, depth));
    case 0x003015B8u: CLEAN(clean::forward_003015b8_to_2fc408(*c, depth));
    case 0x00305470u: CLEAN(clean::forward_00305470_to_2e8ed0(*c, depth));
    case 0x0030DB28u: CLEAN(clean::forward_0030db28_to_30dc08(*c, depth));
    case 0x0030F058u: CLEAN(clean::forward_0030f058_to_2fc358(*c, depth));
    case 0x00311750u: CLEAN(clean::forward_00311750_to_311e38(*c, depth));
    case 0x00310EB0u: CLEAN(clean::forward_00310eb0_to_312128(*c, depth));
    case 0x00310FA0u: CLEAN(clean::forward_00310fa0_to_3109f8(*c, depth));
    case 0x00310FC0u: CLEAN(clean::forward_00310fc0_to_310a38(*c, depth));
    case 0x00310FE0u: CLEAN(clean::forward_00310fe0_to_310a60(*c, depth));
    case 0x00311A70u: CLEAN(clean::forward_00311a70_to_312c78(*c, depth));
    case 0x00311A90u: CLEAN(clean::forward_00311a90_to_312cc0(*c, depth));
    case 0x00311AB0u: CLEAN(clean::forward_00311ab0_to_312d00(*c, depth));
    default: return false;
    }
#undef CLEAN
}
