// Version limpia de funciones del modulo core_engine (ver la explicacion en overrides_clean.cpp). Se incluye desde
// overrides_clean.cpp dentro de su espacio de nombres; usa sus ayudantes y los de los modulos incluidos antes.
// Sin evidencia de que es cada objeto, los nombres dicen lo que hace la funcion y la direccion queda como FUN_xxxxxxxx.

namespace clean {

// Ver una palabra global (desplazamiento negativo desde gp): get_game_001363C0 (gp-29148), maybe_task_get_current_global_pointer_00137920 (gp-29144), pad_get_global_state_word_0031B060
// (gp-28684). Confianza: alta en lo que hace.
bool global_word(Cpu &c, std::uint32_t below_gp) {
    cost(c, 2);
    return return_word(c, ld32(c.r[gp].w[0] - below_gp));
}

// FUN_00137930: pone en 0 la palabra global gp-29144 (la que lee maybe_task_get_current_global_pointer_00137920). Confianza: alta.
bool clear_global_word_00137930(Cpu &c, std::uint32_t below_gp) {
    cost(c, 2);
    st32(c.r[gp].w[0] - below_gp, 0u);
    return return_nothing(c);
}

// FUN_00100260: pone en 0 el byte global gp-29168. Confianza: alta.
bool clear_global_byte_00100260(Cpu &c, std::uint32_t below_gp) {
    cost(c, 2);
    st8(c.r[gp].w[0] - below_gp, 0u);
    return return_nothing(c);
}

// FUN_0031C40C: vuelve sin hacer nada, con dos saltos (costo 4). Confianza: alta.
bool empty_after_jump_0031C40C(Cpu &c) {
    cost(c, 4);
    return return_nothing(c);
}

// FUN_00136CB0: pone en 0 el byte apuntado por a1 (a0 no se usa). Confianza: alta.
bool clear_byte_at_second_argument_00136CB0(Cpu &c) {
    cost(c, 2);
    st8(argument(c, 1), 0u);
    return return_nothing(c);
}

// FUN_00139420: guarda a1 como byte en a0+8 (00139430 lo lee). Confianza: alta.
bool set_u8(Cpu &c, std::uint32_t offset) {
    cost(c, 2);
    st8(argument(c, 0) + offset, u8(argument(c, 1)));
    return return_nothing(c);
}

// FUN_001378F0: pone en 0 la palabra a0+12 y devuelve a0. Confianza: alta.
bool clear_word_return_self(Cpu &c, std::uint32_t offset) {
    st32(argument(c, 0) + offset, 0u);
    cost(c, 3);
    return return_self(c);
}

// get_word_48_via_pointer_68_0031AA50 (+48) y get_word_44_via_pointer_68_0031AA60 (+44): palabra del objeto apuntado por a0+68. Confianza: alta.
bool child_68_word(Cpu &c, std::uint32_t offset) {
    set32(c.r[v0], ld32(argument(c, 0) + 68u));
    cost(c, 3);
    return return_word(c, ld32(c.r[v0].w[0] + offset));
}

// Cola circular de u16 del objeto apuntado por a0+68: n = palabra +20, base = palabra +24. Hay cuatro punteros de
// escritura, cada uno con su tramo de la memoria de base: +28 en [base, base+2n), +32 en [base+2n, base+4n), +36 en
// [base+4n, base+6n) y +40 en [base+6n, base+8n). Avanzar guarda el puntero mas 2 y, si llego al final del tramo, lo vuelve
// al principio (el corte de ese caso es el del original). Devuelve true si hay que salir por el corte.
bool advance_queue_pointer(Cpu &c, std::uint32_t slot, Reg advanced, Reg end, Reg start, std::uint32_t resume) {
    const bool wrap = c.r[advanced].d[0] == c.r[end].d[0];
    st32(c.r[a0].w[0] + slot, c.r[advanced].w[0]);
    if (!wrap) return false;
    cost(c, 2);
    st32(c.r[a0].w[0] + slot, c.r[start].w[0]);
    return cut_point(c, resume);
}

// FUN_0031B510: el cuerpo de queue_28_push_0031AAB0, con a0 ya en el objeto de la cola (queue_28_push_value_0031AAB0 salta aca). Confianza: alta.
bool queue_28_push_body_0031B510(Cpu &c) {
    lw(c, v1, a0, 20u);
    lw(c, a3, a0, 28u);
    lw(c, a2, a0, 24u);
    set32(c.r[v1], c.r[v1].w[0] << 1);
    set32(c.r[a3], c.r[a3].w[0] + 2u);
    set32(c.r[v1], c.r[a2].w[0] + c.r[v1].w[0]);
    cost(c, 8);
    if (advance_queue_pointer(c, 28u, a3, v1, a2, 0x0031B530u)) return true;
    lw(c, v1, a0, 28u);
    cost(c, 3);
    st16(c.r[v1].w[0], u16(c.r[a1].w[0]));
    cost(c, 2);
    return return_nothing(c);
}

// FUN_0031AAB0: escribe a1 en la cola +28 (ver advance_queue_pointer). a0 queda en el objeto de la cola, a2 en base,
// a3 en el puntero avanzado y v1 en el puntero usado. Confianza: alta en lo que hace.
bool queue_28_push_0031AAB0(Cpu &c) {
    cost(c, 2);
    lw(c, a0, a0, 68u);
    return queue_28_push_body_0031B510(c);
}

// FUN_0031AA80: escribe a1 en la cola +40. a2 queda en base+6n, a3 en 2n, t0 en el puntero avanzado y v1 en el usado.
// Confianza: alta en lo que hace.
bool queue_40_push_0031AA80(Cpu &c) {
    cost(c, 2);
    lw(c, a0, a0, 68u);
    lw(c, a3, a0, 40u);
    lw(c, a2, a0, 20u);
    lw(c, v1, a0, 24u);
    set32(c.r[t0], c.r[a3].w[0] + 2u);
    set32(c.r[a3], c.r[a2].w[0] << 1);
    set32(c.r[a2], (c.r[a3].w[0] + c.r[a2].w[0]) << 1);
    set32(c.r[a2], c.r[v1].w[0] + c.r[a2].w[0]);
    set32(c.r[v1], c.r[a2].w[0] + c.r[a3].w[0]);
    cost(c, 11);
    if (advance_queue_pointer(c, 40u, t0, v1, a2, 0x0031B3DCu)) return true;
    lw(c, v1, a0, 40u);
    cost(c, 3);
    st16(c.r[v1].w[0], u16(c.r[a1].w[0]));
    cost(c, 2);
    return return_nothing(c);
}

// FUN_0031AA90: escribe a1 en la cola +36 y, por cada bit prendido de los 16 de a1, pone en 0 la palabra +72 del canal
// (16 palabras desde +72 del objeto de la cola). a0 queda 64 bytes adelante, a1 en 1, a2 en el u16 de a1, a3 en 16, t0
// en el puntero avanzado y v1 en 0. Confianza: alta en lo que hace.
bool queue_36_push_and_clear_channels_0031AA90(Cpu &c) {
    cost(c, 2);
    lw(c, a0, a0, 68u);
    lw(c, a2, a0, 36u);
    lw(c, a3, a0, 20u);
    lw(c, v1, a0, 24u);
    set32(c.r[t0], c.r[a2].w[0] + 2u);
    set32(c.r[a2], c.r[v1].w[0] + (c.r[a3].w[0] << 2));
    set32(c.r[v1], c.r[a2].w[0] + (c.r[a3].w[0] << 1));
    cost(c, 10);
    if (advance_queue_pointer(c, 36u, t0, v1, a2, 0x0031B428u)) return true;
    lw(c, v1, a0, 36u);
    c.r[a2].d[0] = c.r[a1].d[0] & 0xFFFFull;
    c.r[a3].d[0] = 0ull;
    st16(c.r[v1].w[0], u16(c.r[a1].w[0]));
    set32(c.r[a1], 1u);
    cost(c, 5);
    for (;;) {
        set32(c.r[v1], 1u << (c.r[a3].w[0] & 31u));
        c.r[v1].d[0] &= c.r[a2].d[0];
        cost(c, 4);
        if (c.r[v1].d[0] != 0ull) {
            cost(c, 2);
            st32(c.r[a0].w[0] + 72u, 0u);
            if (cut_point(c, 0x0031B450u)) return true;
        } else {
            cost(c, 1);
        }
        set32(c.r[a3], c.r[a3].w[0] + 1u);
        c.r[v1].d[0] = c.r[a3].d[0] < 16ull ? 1ull : 0ull;
        cost(c, 4);
        set32(c.r[a0], c.r[a0].w[0] + 4u);
        if (c.r[v1].d[0] == 0ull) break;
        if (cut_point(c, 0x0031B43Cu)) return true;
    }
    cost(c, 4);
    return return_nothing(c);
}

// FUN_0031AAA0: escribe a1 en la cola +32 y, por cada bit prendido de los 16 de a1, si la palabra +72 del canal esta en 0
// le pone la palabra global de 0x5277E0. a3 queda en esa palabra global; el resto como queue_36_push_and_clear_channels_0031AA90 (t0 cuenta los bits).
// Confianza: alta en lo que hace.
bool queue_32_push_and_mark_channels_0031AAA0(Cpu &c) {
    cost(c, 2);
    lw(c, a0, a0, 68u);
    lw(c, a3, a0, 32u);
    lw(c, a2, a0, 20u);
    lw(c, v1, a0, 24u);
    set32(c.r[t0], c.r[a3].w[0] + 2u);
    set32(c.r[a3], c.r[a2].w[0] << 1);
    set32(c.r[a2], c.r[v1].w[0] + c.r[a3].w[0]);
    set32(c.r[v1], c.r[a2].w[0] + c.r[a3].w[0]);
    cost(c, 9);
    if (advance_queue_pointer(c, 32u, t0, v1, a2, 0x0031B4A4u)) return true;
    lw(c, a3, a0, 32u);
    set32(c.r[v1], 0x00520000u);
    c.r[a2].d[0] = c.r[a1].d[0] & 0xFFFFull;
    c.r[t0].d[0] = 0ull;
    st16(c.r[a3].w[0], u16(c.r[a1].w[0]));
    lw(c, a3, v1, 30688u);
    set32(c.r[a1], 1u);
    cost(c, 7);
    for (;;) {
        set32(c.r[v1], 1u << (c.r[t0].w[0] & 31u));
        c.r[v1].d[0] &= c.r[a2].d[0];
        cost(c, 4);
        if (c.r[v1].d[0] != 0ull) {
            lw(c, v1, a0, 72u);
            cost(c, 3);
            if (c.r[v1].d[0] == 0ull) {
                st32(c.r[a0].w[0] + 72u, c.r[a3].w[0]);
                cost(c, 1);
            }
        }
        set32(c.r[t0], c.r[t0].w[0] + 1u);
        c.r[v1].d[0] = c.r[t0].d[0] < 16ull ? 1ull : 0ull;
        cost(c, 4);
        set32(c.r[a0], c.r[a0].w[0] + 4u);
        if (c.r[v1].d[0] == 0ull) break;
        if (cut_point(c, 0x0031B4C0u)) return true;
    }
    cost(c, 4);
    return return_nothing(c);
}

// Lote ce2.

// FUN_0049AC60: pone en 0 la palabra global gp-28664 y el byte gp-28660. Confianza: alta.
bool clear_global_word_and_byte_28664(Cpu &c) {
    st32(c.r[gp].w[0] - gp_::candado_global_interrupciones, 0u);
    cost(c, 3);
    st8(c.r[gp].w[0] - 28660u, 0u);
    return return_nothing(c);
}

// La tarea de la tabla del juego (puntero global gp-29148, ver juego::tareas): file_get_word_from_global_chain_00135C80 devuelve el cargador de archivos
// y get_pads_00135C90 los mandos. Confianza: alta.
bool game_task(Cpu &c, std::uint32_t task) {
    set32(c.r[v0], ld32(c.r[gp].w[0] - gp_::puntero_juego));
    set32(c.r[v0], ld32(c.r[v0].w[0] + juego::tareas));
    cost(c, 4);
    return return_word(c, ld32(c.r[v0].w[0] + task));
}

// FUN_00136890: pone en 0 las palabras +0, +4 y +8 de a0. Confianza: alta.
bool clear_three_words_00136890(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    st32(object, 0u);
    st32(object + 4u, 0u);
    cost(c, 4);
    st32(object + 8u, 0u);
    return return_nothing(c);
}

// FUN_00136CA0: copia la palabra apuntada por a1 a la apuntada por a0 (queda en v1) y devuelve a0. Confianza: alta.
bool copy_word_return_self(Cpu &c) {
    set32(c.r[v1], ld32(argument(c, 1)));
    cost(c, 4);
    st32(argument(c, 0), c.r[v1].w[0]);
    return return_self(c);
}

// FUN_00137130: pone en 0 el byte +0 y la palabra +4 de a0 y devuelve a0. Confianza: alta.
bool clear_byte_0_word_4_return_self_00137130(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    st8(object, 0u);
    cost(c, 4);
    st32(object + 4u, 0u);
    return return_self(c);
}

// FUN_0031AC58: cola compartida de un epilogo: recupera s1 (sp+16) y s0 (sp+0) y libera 48 bytes de pila. Confianza: alta.
bool restore_s0_s1_pop_48(Cpu &c) {
    restore(c, s1, 16u);
    restore(c, s0, 0u);
    cost(c, 4);
    set32(c.r[sp], c.r[sp].w[0] + 48u);
    return return_nothing(c);
}

// Devuelve un decimal fijo (lui v0 + mtc1, v0 queda con los bits): 512.0 en return_float_512_00352670, get_constant_512_float_00352680, return_float_512_003526A0 y get_screen_width_512_float_003526F0; 448.0
// en get_screen_height_448_float_00352690 y return_float_constant_448_003526B0 (parecen ancho y alto de pantalla; sin evidencia directa); 0.7 en camera_get_constant_fov_0_7_00352700 (lui+ori, costo 5).
// Confianza: alta en lo que hace.
bool float_constant(Cpu &c, std::uint32_t bits, std::int32_t steps = 4) {
    li(c, v0, bits);
    cost(c, steps);
    return return_float(c, Float{bits});
}

// FUN_003527C0: 1 si la palabra global gp-28620 no vale 2 (el modo de video: con 2, video_mode_screen_height_003526C0 da alto 512 y video_mode_frames_per_second_00352790 50
// cuadros por segundo; ver video_mode_float). Confianza: alta.
bool global_word_28620_not_two(Cpu &c) {
    cost(c, 4);
    return return_unsigned(c, ld32(c.r[gp].w[0] - gp_::modo_video) != 2u ? 1u : 0u);
}

// FUN_0013A8A0: reinicia el secuenciador: modo 1, paso 0 y 0 vueltas de demostracion (v1 queda en 1). Confianza: alta.
bool reset_sequencer_0013A8A0(Cpu &c) {
    const std::uint32_t sequencer = argument(c, 0);
    li(c, v1, 1u);
    st32(sequencer + secuenciador::modo, modo_juego::inicio_b);
    st16(sequencer + secuenciador::paso, paso_modo::preparar_modo);
    cost(c, 5);
    st16(sequencer + secuenciador::demostraciones, 0u);
    return return_nothing(c);
}

// Lote ce3.

// FUN_0031BA70: 1 si las palabras +4 de a0 y de a1 son iguales (v1 queda con la de a0). Confianza: alta.
bool same_word_4(Cpu &c) {
    set32(c.r[v1], ld32(argument(c, 0) + 4u));
    const std::uint32_t other = ld32(argument(c, 1) + 4u);
    cost(c, 5);
    return return_unsigned(c, c.r[v1].w[0] == other ? 1u : 0u);
}

// Constructor minimo: guarda la tabla virtual en +0 y devuelve a0. FUN_003241D0 con 0x4CC6D0. Confianza: alta.
bool set_vtable_return_self(Cpu &c, std::uint32_t vtable) {
    st32(argument(c, 0), vtable);
    cost(c, 5);
    return return_self(c);
}

// FUN_00101BB0: redondea a0 hacia arriba al multiplo de a1: ((a0 + a1 - 1) / a1) * a1 (divu y mult, hi y lo como el
// original). Confianza: alta.
bool round_up_to_multiple_00101BB0(Cpu &c) {
    const std::uint32_t value = argument(c, 0);
    const std::uint32_t step = argument(c, 1);
    mmi::divu(c, 0, value + step - 1u, step);
    const std::uint32_t quotient = c.lo.w[0];
    cost(c, 6);
    mmi::mult(c, 0, step, quotient);
    return return_unsigned(c, c.lo.d[0]);
}

// Mascara de bits global gp-29140: set_bit_in_global_flag_word_00139280 prende el bit a0 y clear_global_flag_bit_by_index_00139260 lo apaga (v1 queda con la mascara nueva).
// Confianza: alta.
bool set_global_bit_29140(Cpu &c, bool on) {
    const std::uint32_t bit = 1u << (argument(c, 0) & 31u);
    set32(c.r[v1], 1u);
    const std::uint32_t mask = ld32(c.r[gp].w[0] - gp_::mascara_banderas_globales);
    set32(c.r[v1], on ? (mask | bit) : (mask & ~bit));
    cost(c, on ? 6 : 7);
    st32(c.r[gp].w[0] - gp_::mascara_banderas_globales, c.r[v1].w[0]);
    return return_nothing(c);
}

// FUN_0013B800: guarda f12..f15 en a0+0..12 (un Vec4) y devuelve a0. Confianza: alta.
bool store_vec4_return_self(Cpu &c) {
    const std::uint32_t out = argument(c, 0);
    for (std::uint32_t i = 0; i < 4u; ++i) st32(out + 4u * i, c.f[12 + i]);
    cost(c, 6);
    return return_self(c);
}

// FUN_00137900: inicializa el objeto unico de gp-29144 (maybe_task_get_current_global_pointer_00137920 lo lee, task_clear_current_global_word_00137930 lo borra): tabla 0x4B9718 en +12, 0 en
// +0 y +8, se registra en gp-29144 y devuelve a0. Confianza: alta.
bool register_global_29144(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    st32(object + 12u, 0x004B9718u);
    st32(object, 0u);
    st32(object + 8u, 0u);
    cost(c, 8);
    st32(c.r[gp].w[0] - 29144u, object);
    return return_self(c);
}

// Estado del puerto a1 de los mandos (ver mandos::puerto_0, 336 bytes por puerto): pad_get_port_state_0013B240 y get_record_336_address_at_60_0013B260 devuelven
// su direccion, get_record_336_byte_at_63_0013B280 su byte +3. v1 queda en 7 * a1, como en el original. Confianza: alta.
std::uint32_t pad_port(Cpu &c) {
    const std::uint32_t port = argument(c, 1);
    set32(c.r[v1], port * 7u);
    cost(c, 8);
    return argument(c, 0) + mandos::puerto_0 + port * 336u;
}
bool pad_port_state(Cpu &c) { return return_word(c, pad_port(c)); }
bool pad_port_byte_3(Cpu &c) { return return_unsigned(c, ld8(pad_port(c) + 3u)); }

// Lote ce4.

// Elige un decimal segun el modo de video (palabra global gp-28620, queda en v1): con 2 el primero, si no el segundo. Asi
// video_mode_screen_height_003526C0 da el alto de pantalla (512 o 448) y video_mode_frames_per_second_00352790 los cuadros por segundo (50 o 60). Confianza: alta.
bool video_mode_float(Cpu &c, std::uint32_t if_two, std::uint32_t otherwise) {
    set32(c.r[v1], ld32(c.r[gp].w[0] - gp_::modo_video));
    const bool two = c.r[v1].w[0] == 2u;
    const std::uint32_t bits = two ? if_two : otherwise;
    li(c, v0, bits);
    cost(c, two ? 8 : 10);
    return return_float(c, Float{bits});
}

// FUN_001027D0: agrega el nodo a2 al principio de la lista de la cabeza fija 0x4EE4C8: nodo +0 = cabeza anterior, +4 = a1,
// +8 = a0; devuelve a0 (v1 queda en 0x4F0000). Confianza: alta en lo que hace.
bool push_list_4ee4c8(Cpu &c) {
    const std::uint32_t node = argument(c, 2);
    li(c, v1, 0x004F0000u);
    st32(node, ld32(dato::cabeza_lista_destructores_globales));
    st32(node + 4u, argument(c, 1));
    st32(node + 8u, argument(c, 0));
    cost(c, 9);
    st32(dato::cabeza_lista_destructores_globales, node);
    return return_self(c);
}

// FUN_001388A0: byte +1 de la entrada (12 bytes) de la tabla a0+8, con el indice u16 +70 del objeto a0+12 (v1 queda en
// indice * 12). Confianza: alta en lo que hace.
bool table_8_entry_byte_1(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    const std::uint32_t index = ld16(ld32(object + 12u) + 70u);
    set32(c.r[v1], index * 12u);
    const std::uint32_t entry = ld32(object + 8u) + c.r[v1].w[0];
    cost(c, 9);
    return return_unsigned(c, ld8(entry + 1u));
}

// FUN_00139F80: u16 +1274 = u16 +1272 anterior, +1272 = u16 global gp-32732 (queda en v1); 0 en +1276, +1278, +1280 y
// +1286. Confianza: alta en lo que hace.
bool shift_u16_1272_00139F80(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    st16(object + 1276u, 0u);
    st16(object + 1274u, ld16(object + 1272u));
    c.r[v1].d[0] = ld16(c.r[gp].w[0] - 32732u);
    st16(object + 1272u, u16(c.r[v1].w[0]));
    for (const std::uint32_t offset : {1278u, 1280u, 1286u}) st16(object + offset, 0u);
    cost(c, 9);
    return return_nothing(c);
}

// FUN_00498D30: el decimal fijo 0x46F2A8 = el de 0x4654C8 menos 100 (f0 queda con el resultado, v1 en 0x470000).
// Confianza: alta.
bool store_4654c8_minus_100(Cpu &c) {
    li(c, v1, f32(100.0f));
    c.f[0] = c.r[v1].w[0];
    c.f[0] = fp::ee::sub(c.fcr31, ld32(dato::profundidad_base_sprites), c.f[0]);
    li(c, v1, 0x00470000u);
    cost(c, 9);
    st32(dato::profundidad_base_menos_cien, c.f[0]);
    return return_nothing(c);
}

// FUN_00138AB0: activa la entrada a1 (12 bytes) de la tabla a0+8: byte +0 = 1, +4 = a2, +8 = a3 (v1 queda en 1).
// Confianza: alta en lo que hace.
bool set_table_8_entry_00138AB0(Cpu &c) {
    const std::uint32_t entry = ld32(argument(c, 0) + 8u) + argument(c, 1) * 12u;
    li(c, v1, 1u);
    st32(entry + 4u, argument(c, 2));
    st32(entry + 8u, argument(c, 3));
    cost(c, 10);
    st8(entry, 1u);
    return return_nothing(c);
}

// FUN_00138D10: constructor: tabla 0x4B9788 en +24, a1 en +0, 0 en +8 y +12, byte +20 = 1; devuelve a0 (v1 en 1).
// Confianza: alta en lo que hace.
bool construct_4b9788(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    li(c, v1, 1u);
    st32(object + 24u, 0x004B9788u);
    st32(object, argument(c, 1));
    st32(object + 8u, 0u);
    st32(object + 12u, 0u);
    cost(c, 10);
    st8(object + 20u, 1u);
    return return_self(c);
}

// FUN_0031B190: constructor: tabla 0x4CC128 en +0, 15 en +4 y +8, 0 en +12 y +16; devuelve a0 (v1 en 15). Confianza: alta.
bool construct_4cc128(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    li(c, v1, 15u);
    st32(object + 12u, 0u);
    st32(object, 0x004CC128u);
    st32(object + 16u, 0u);
    st32(object + 4u, 15u);
    cost(c, 10);
    st32(object + 8u, 15u);
    return return_self(c);
}

// FUN_0031BAE0: constructor: tabla 0x4CC160 en +0 y en +4 el contador global gp-30256, que sube en 1 (v1 queda con el
// valor nuevo); devuelve a0. Confianza: alta.
bool construct_4cc160_numbered(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    st32(object, 0x004CC160u);
    st32(object + 4u, ld32(c.r[gp].w[0] - 30256u));
    set32(c.r[v1], ld32(c.r[gp].w[0] - 30256u) + 1u);
    cost(c, 10);
    st32(c.r[gp].w[0] - 30256u, c.r[v1].w[0]);
    return return_self(c);
}

// fighter_input_set_bits_8_16_0013B9E0 (u16 +8 y +16 de la entrada) y fighter_input_set_bits_6_14_0013BA10 (+6 y +14): prende los bits a1 en un u16 del objeto y en el
// de la entrada actual (indice u16 +134, 6 bytes por entrada). v1 queda con el ultimo valor (con los 64 bits de a1).
// Confianza: alta en lo que hace.
bool or_bits_u16_and_current_entry(Cpu &c, std::uint32_t own, std::uint32_t in_entry) {
    const std::uint32_t object = argument(c, 0);
    const std::uint64_t bits = c.r[a1].d[0];
    st16(object + own, u16(ld16(object + own) | bits));
    set32(c.r[v1], ld16(object + 134u) * 6u);
    const std::uint32_t entry = object + c.r[v1].w[0];
    c.r[v1].d[0] = ld16(entry + in_entry) | bits;
    cost(c, 12);
    st16(entry + in_entry, u16(c.r[v1].w[0]));
    return return_nothing(c);
}

// Lote ce5.

// FUN_0031AA10: bytes +6, +7, +38 y +39 en 255; +8..+11 y +40..+43 en 0 (v1 queda en 255). Confianza: alta.
bool reset_bytes_255_and_0(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    li(c, v1, 255u);
    for (const std::uint32_t offset : {6u, 7u, 38u, 39u}) st8(object + offset, 255u);
    for (const std::uint32_t offset : {8u, 9u, 10u, 11u, 40u, 41u, 42u, 43u}) st8(object + offset, 0u);
    cost(c, 14);
    return return_nothing(c);
}

// FUN_0013B740: acota el decimal *a0 entre *a1 y *a2 y lo devuelve en f0 (con las dos comparaciones del original, que
// dejan su condicion en fcr31). Confianza: alta.
bool clamp_float_pointed_0013B740(Cpu &c) {
    const std::uint32_t value = ld32(argument(c, 0));
    const std::uint32_t low = ld32(argument(c, 1));
    fpu_compare(c, fp::key(value) < fp::key(low));
    if (c.fcr31 & kFpuCondition) {
        cost(c, 9);
        return return_float(c, Float{low});
    }
    const std::uint32_t high = ld32(argument(c, 2));
    fpu_compare(c, fp::key(value) <= fp::key(high));
    if (c.fcr31 & kFpuCondition) {
        cost(c, 12);
        return return_float(c, Float{value});
    }
    cost(c, 13);
    return return_float(c, Float{high});
}

// FUN_0013CFD0: constructor: tabla 0x4B9668 en +332, u16 +0 = 0xFFFF, bytes +2 y +3 en 0 y +4 en 1, 0 en +152..+164 y
// +328; devuelve a0 (v1 queda en 1). Confianza: alta en lo que hace.
bool construct_4b9668(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    li(c, v1, 1u);
    st32(object + 332u, 0x004B9668u);
    st16(object, 0xFFFFu);
    st8(object + 2u, 0u);
    st8(object + 3u, 0u);
    st8(object + 4u, 1u);
    for (const std::uint32_t offset : {152u, 156u, 160u, 164u, 328u}) st32(object + offset, 0u);
    cost(c, 16);
    return return_self(c);
}


// ---- lote pc2-l10, funciones con un punto de corte (clean::cut_point): dejan todos los registros como el original ----

// FUN_0031B3B0: agrega la mitad a1 a un anillo: el cursor de a0+40 avanza 2 bytes y, si llega a fin = palabra +24 + 8*n
// (n = palabra +20), vuelve a palabra +24 + 6*n (con un punto de corte); guarda a1 donde quedo. t0 queda en cursor viejo + 2,
// a3 en 2*n, a2 en el inicio del anillo y v1 en el cursor. Confianza: alta en lo que hace.
bool push_u16_ring_0031B3B0(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    lw(c, a3, a0, 40u);
    lw(c, a2, a0, 20u);
    lw(c, v1, a0, 24u);
    li(c, t0, c.r[a3].w[0] + 2u);
    const std::uint32_t count = c.r[a2].w[0];
    li(c, a3, count << 1);
    li(c, a2, c.r[v1].w[0] + count * 6u);
    li(c, v1, c.r[a2].w[0] + c.r[a3].w[0]);
    cost(c, 11);
    const bool at_end = c.r[t0].d[0] == c.r[v1].d[0];
    st32(object + 40u, c.r[t0].w[0]);
    if (at_end) {
        cost(c, 2);
        st32(object + 40u, c.r[a2].w[0]);
        if (cut_point(c, 0x0031B3DCu)) return true;
    }
    lw(c, v1, a0, 40u);
    cost(c, 3);
    st16(c.r[v1].w[0], u16(argument(c, 1)));
    cost(c, 2);
    return return_nothing(c);
}

// FUN_0013AC40: guarda el byte a1 en +64 del registro de 336 bytes n = a2 (16 bits con signo) de a0; con n = -1 lo guarda en
// los registros 0 y 1 (+64 y +400, con un punto de corte). a2 queda en n extendido (o 7*n) y v1 en -1 (o a0 + 336*n).
// Confianza: alta en lo que hace.
bool set_byte_64_of_entry_336_0013AC40(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    const std::uint8_t value = u8(argument(c, 1));
    c.r[a2].d[0] = u64(i64(i16(c.r[a2].w[0])));
    set32(c.r[v1], 0u - 1u);
    cost(c, 5);
    if (c.r[a2].d[0] == c.r[v1].d[0]) {
        st8(object + 64u, value);
        cost(c, 3);
        st8(object + 400u, value);
        if (cut_point(c, 0x0013AC70u)) return true;
    } else {
        const std::uint32_t index = c.r[a2].w[0];
        li(c, a2, index * 7u);
        li(c, v1, object + index * 336u);
        st8(c.r[v1].w[0] + 64u, value);
        cost(c, 7);
    }
    cost(c, 4);
    return return_nothing(c);
}


// ---- lote 14 (2026-12-14) ----

// Ranuras de 336 bytes desde a0: con el indice a1 (16 bits con signo) devuelve en f0 el decimal `field` de esa ranura; con
// -1 devuelve la suma de las dos primeras (0 + ranura 0, mas ranura 1; f1 queda con la primera), con un punto de corte.
// f2 queda en 0; v0 y v1 como el original (-1, o la direccion de la ranura y 7 * indice).
static bool slot_float_or_total(Cpu &c, std::uint32_t field, std::uint32_t resume) {
    constexpr std::uint32_t kSlotSize = 336u;
    const std::uint32_t base = c.r[a0].w[0];
    const std::int16_t slot = i16(c.r[a1].w[0]);
    li(c, v0, 0xFFFFFFFFu);
    c.r[v1].sd[0] = slot;
    c.f[2] = 0u;
    cost(c, 6);
    if (slot == -1) {
        c.f[1] = fp::ee::add(c.fcr31, 0u, ld32(base + field));
        c.f[0] = fp::ee::add(c.fcr31, c.f[1], ld32(base + kSlotSize + field));
        cost(c, 5);
        if (cut_point(c, resume)) return true;
    } else {
        const std::uint32_t index = u32(i32(slot));
        li(c, v1, index * 7u);
        li(c, v0, base + index * kSlotSize);
        c.f[0] = ld32(c.r[v0].w[0] + field);
        cost(c, 7);
    }
    cost(c, 4);
    return return_nothing(c);
}

// camera_get_slot_float_208_or_sum_0013AD20, camera_get_slot_float_204_or_sum_0013AD80, camera_get_slot_float_200_or_sum_0013ADE0 y FUN_0013AE40: slot_float_or_total con los campos +208, +204, +200 y +196.
// Confianza: alta en lo que hace.
bool slot_float_208_0013AD20(Cpu &c) { return slot_float_or_total(c, 208u, 0x0013AD54u); }
bool slot_float_204(Cpu &c) { return slot_float_or_total(c, 204u, 0x0013ADB4u); }
bool slot_float_200(Cpu &c) { return slot_float_or_total(c, 200u, 0x0013AE14u); }
bool slot_float_196(Cpu &c) { return slot_float_or_total(c, 196u, 0x0013AE74u); }

// FUN_0013B3C0: recorre 20 entradas de 6 bytes desde a0 (u16 de banderas en +0) y devuelve 1 en cuanto una no tiene ninguno
// de los bits de a1 (16 bits); si todas los tienen devuelve 0. a2 queda con el indice, v1 con el ultimo revisado. Punto de
// corte por vuelta. Confianza: alta en lo que hace.
bool any_entry_without_bits_0013B3C0(Cpu &c) {
    constexpr std::uint32_t kEntrySize = 6u;
    constexpr std::int64_t kEntries = 20;
    c.r[a1].d[0] &= 0xFFFFu;
    c.r[a2].d[0] = 0u;
    cost(c, 2);
    for (;;) {
        c.r[v1].d[0] = c.r[a2].d[0] & 0xFFFFu;
        const std::uint32_t flags = ld16(c.r[a0].w[0] + c.r[v1].w[0] * kEntrySize);
        cost(c, 9);
        if ((flags & c.r[a1].w[0]) == 0u) {
            cost(c, 2);
            li(c, v0, 1);
            break;
        }
        c.r[a2].d[0] = (c.r[a2].w[0] + 1u) & 0xFFFFu;
        cost(c, 5);
        if (c.r[a2].sd[0] >= kEntries) {
            c.r[v0].d[0] = 0u;
            cost(c, 1);
            break;
        }
        c.r[v0].d[0] = 1u;
        if (cut_point(c, 0x0013B3C8u)) return true;
    }
    cost(c, 2);
    return return_nothing(c);
}

// pad_get_repeated_0013B120, pad_get_pressed_0013B180 y pad_get_held_0013B1E0: botones del puerto a1 (u16 con signo) de los
// mandos en a0. Con a1 == -1 devuelven el OR de los dos puertos (field y field_1, ver mandos::); si no, el campo del puerto
// a1 (336 bytes por puerto). v1 queda en -1, o en a1 * 7 por la cuenta del puerto. Confianza: alta.
static bool pad_buttons(Cpu &c, std::uint32_t field, std::uint32_t field_1, std::uint32_t resume) {
    constexpr std::uint32_t kPortSize = 336u;
    const std::uint32_t pads = argument(c, 0);
    c.r[a1].sd[0] = i16(c.r[a1].w[0]);
    li(c, v1, 0xFFFFFFFFu);
    c.r[v0].d[0] = 0u;
    cost(c, 5);
    if (c.r[a1].sd[0] == -1) {
        c.r[a1].d[0] = ld16(pads + field);
        c.r[v1].d[0] = ld16(pads + field_1);
        c.r[v0].d[0] = (c.r[a1].d[0] | c.r[v1].d[0]) & 0xFFFFu;
        cost(c, 7);
        if (cut_point(c, resume)) return true;
    } else {
        const std::uint32_t port = c.r[a1].w[0];
        li(c, v1, port * 7u);
        c.r[v0].d[0] = ld16(pads + port * kPortSize + field);
        cost(c, 7);
    }
    cost(c, 4);
    return return_nothing(c);
}
bool pad_get_repeated_0013B120(Cpu &c) { return pad_buttons(c, mandos::con_repeticion, mandos::con_repeticion_1, 0x0013B150u); }
bool pad_get_pressed_0013B180(Cpu &c) { return pad_buttons(c, mandos::recien_apretados, mandos::recien_apretados_1, 0x0013B1B0u); }
bool pad_get_held_0013B1E0(Cpu &c) { return pad_buttons(c, mandos::apretados, mandos::apretados_1, 0x0013B210u); }

// FUN_0013CAB0: llena 12 pares {1000.0f, 0} desde a0 + 224, seis por vuelta. Quedan a1 = 1000.0f, a2 = a0 + 48, a3 = 12 y
// v1 = 0. Confianza: alta en lo que hace; el significado del bloque no se conoce.
bool fill_pairs_1000_at_224_0013CAB0(Cpu &c) {
    constexpr std::uint32_t kThousand = 0x447A0000u;
    c.r[a3].d[0] = 0u;
    li(c, a1, kThousand);
    cost(c, 2);
    for (;;) {
        li(c, a2, argument(c, 0) + (c.r[a3].w[0] & 0xFFFFu) * 8u);
        c.r[a3].d[0] = (c.r[a3].w[0] + 6u) & 0xFFFFu;
        c.r[v1].d[0] = c.r[a3].sd[0] < 12 ? 1u : 0u;
        for (std::uint32_t pair = 0; pair < 6u; ++pair) {
            st32(c.r[a2].w[0] + 224u + pair * 8u, kThousand);
            st32(c.r[a2].w[0] + 228u + pair * 8u, 0u);
        }
        cost(c, 19);
        if (c.r[v1].d[0] == 0u) break;
        if (cut_point(c, 0x0013CAB8u)) return true;
    }
    cost(c, 2);
    return return_nothing(c);
}

// FUN_0049B300: inicializa el bloque fijo de 0x47A4E0 con 16.0, 272.0, 10.0 + [0x46F2A8], 1.0, 480.0 y 160.0 (seis floats
// seguidos). v1 queda en 0x480000. Confianza: alta en lo que hace; el uso de los valores no se conoce.
bool init_block_47a4e0(Cpu &c) {
    constexpr std::uint32_t kBase = 0x00480000u - 23328u;
    st32(kBase + 0u, f32(16.0f));
    st32(kBase + 4u, f32(272.0f));
    c.f[0] = ld32(0x00470000u - 3416u);
    st32(kBase + 12u, f32(1.0f));
    c.f[0] = fp::ee::add(c.fcr31, 0x41200000u, c.f[0]);
    st32(kBase + 16u, f32(480.0f));
    st32(kBase + 20u, f32(160.0f));
    st32(kBase + 8u, c.f[0]);
    li(c, v1, 0x00480000u);
    cost(c, 23);
    return return_nothing(c);
}

// FUN_0031B550: a1 elige uno de cuatro punteros de a0 (0 -> +28, 1 -> +32, 2 -> +36, 3 -> +40) y devuelve el u16 al que
// apunta; con otro valor devuelve 0. Confianza: alta en lo que hace; que guardan esos u16 no se conoce.
bool u16_at_slot_pointer_0031B550(Cpu &c) {
    const std::uint32_t self = argument(c, 0);
    const std::uint64_t slot = c.r[a1].d[0];
    constexpr int kCostBySlot[4] = {3 + 2 + 3 + 2 + 3, 3 + 2 + 3 + 3, 3 + 2 + 3, 3 + 2};
    if (slot < 4u) {
        c.r[v0].d[0] = ld16(ld32(self + 28u + u32(slot) * 4u));
        cost(c, kCostBySlot[slot]);
    } else {
        c.r[v0].d[0] = 0u;
        cost(c, 3 + 2 + 3 + 2 + 2);
    }
    cost(c, 2);
    return return_nothing(c);
}

// FUN_00136690: agrega a1 al final de la lista de a0 (cabeza en +32, siguiente en +28) y guarda a0 como dueno en a1 + 24.
// Registros de trabajo como el original. Confianza: alta en lo que hace.
bool append_to_list_32(Cpu &c) {
    lw(c, v1, a0, 32);
    cost(c, 3);
    if (c.r[v1].d[0] == 0u) {
        cost(c, 2);
        st32(c.r[a0].w[0] + 32u, c.r[a1].w[0]);
        if (cut_point(c, 0x001366DCu)) return true;
    } else {
        li(c, a2, c.r[v1].w[0] + 28u);
        lw(c, v1, v1, 28);
        cost(c, 4);
        if (c.r[v1].d[0] == 0u) {
            cost(c, 2);
            st32(c.r[a2].w[0], c.r[a1].w[0]);
            if (cut_point(c, 0x001366DCu)) return true;
        } else {
            li(c, a2, c.r[v1].w[0] + 28u);
            lw(c, v1, v1, 28);
            cost(c, 4);
            while (c.r[v1].d[0] != 0u) {
                li(c, a2, c.r[v1].w[0] + 28u);
                lw(c, v1, v1, 28);
                cost(c, 7);
                if (c.r[v1].d[0] != 0u && cut_point(c, 0x001366BCu)) return true;
            }
            st32(c.r[a2].w[0], c.r[a1].w[0]);
            cost(c, 1);
        }
    }
    cost(c, 2);
    st32(c.r[a1].w[0] + 24u, c.r[a0].w[0]);
    cost(c, 2);
    return return_nothing(c);
}

// FUN_0013CB10: convierte el float [a0 + 4] a u16: negativo da 0; desde 2^31 se le resta 2^31 antes de truncar (como un
// cvt sin signo). Devuelve los 16 bits bajos en v0 (v1 igual cuando no es negativo). Confianza: alta en lo que hace.
bool float_to_u16_at_4(Cpu &c) {
    constexpr std::uint32_t kTwoTo31 = 0x4F000000u;
    const std::uint32_t value = ld32(argument(c, 0) + 4u);
    c.f[0] = 0u;
    fpu_compare(c, fp::key(value) < fp::key(c.f[0]));
    cost(c, 6);
    if ((c.fcr31 & kFpuCondition) != 0u) {
        cost(c, 2);
        c.r[v0].d[0] = 0u;
    } else {
        c.f[0] = kTwoTo31;
        fpu_compare(c, fp::key(c.f[0]) <= fp::key(value));
        cost(c, 6);
        if ((c.fcr31 & kFpuCondition) == 0u) {
            c.f[0] = fp::cvt_w_s(value);
            cost(c, 4);
        } else {
            c.f[0] = fp::cvt_w_s(fp::ee::sub(c.fcr31, value, kTwoTo31));
            cost(c, 7);
        }
        c.r[v1].d[0] = c.f[0] & 0xFFFFu;
        c.r[v0].d[0] = c.r[v1].d[0];
        cost(c, 1);
    }
    cost(c, 2);
    return return_nothing(c);
}

// FUN_00136700: saca a0 de la lista de su dueno [a0 + 24] (cabeza en dueno + 32, siguiente en +28; ver append_to_list_32):
// busca el enlace que apunta a a0, le pone [a0 + 28] y deja en cero +28 y +24 de a0. Registros de trabajo como el original.
// Confianza: alta en lo que hace.
bool remove_from_list_32(Cpu &c) {
    lw(c, v1, a0, 24);
    cost(c, 3);
    if (c.r[v1].d[0] != 0u) {
        li(c, a1, c.r[v1].w[0] + 32u);
        lw(c, v1, v1, 32);
        cost(c, 4);
        if (c.r[v1].d[0] == c.r[a0].d[0]) {
            lw(c, v1, a0, 28);
            st32(c.r[a1].w[0], c.r[v1].w[0]);
            st32(c.r[a0].w[0] + 28u, 0u);
            st32(c.r[a0].w[0] + 24u, 0u);
            cost(c, 3 + 2 + 3);
            return return_nothing(c);
        }
        li(c, a1, c.r[v1].w[0] + 28u);
        lw(c, v1, v1, 28);
        cost(c, 4);
        if (c.r[v1].d[0] == c.r[a0].d[0]) {
            cost(c, 1);
        } else {
            for (;;) {
                li(c, a1, c.r[v1].w[0] + 28u);
                lw(c, v1, v1, 28);
                cost(c, 7);
                if (c.r[v1].d[0] == c.r[a0].d[0]) break;
                if (cut_point(c, 0x0013672Cu)) return true;
            }
            cost(c, 2);
        }
        lw(c, v1, a0, 28);
        st32(c.r[a1].w[0], c.r[v1].w[0]);
        cost(c, 1);
    }
    st32(c.r[a0].w[0] + 28u, 0u);
    st32(c.r[a0].w[0] + 24u, 0u);
    cost(c, 3);
    return return_nothing(c);
}

// FUN_001368A0: variante de remove_from_list_32 para un enlace a0 = {dueno +0, siguiente +4}: busca en la lista del
// dueno (cabeza en dueno + 32, siguiente en +28 de cada elemento) el enlace que apunta a a1, le pone [a0 + 4] y deja en
// cero +4 y +0 de a0. Registros de trabajo como el original. Confianza: alta en lo que hace.
bool remove_link_from_owner_list_001368A0(Cpu &c) {
    lw(c, v1, a0, 0);
    cost(c, 3);
    if (c.r[v1].d[0] != 0u) {
        li(c, a2, c.r[v1].w[0] + 32u);
        lw(c, v1, v1, 32);
        cost(c, 4);
        if (c.r[v1].d[0] == c.r[a1].d[0]) {
            lw(c, v1, a0, 4);
            st32(c.r[a2].w[0], c.r[v1].w[0]);
            st32(c.r[a0].w[0] + 4u, 0u);
            st32(c.r[a0].w[0], 0u);
            cost(c, 3 + 2 + 3);
            return return_nothing(c);
        }
        li(c, a2, c.r[v1].w[0] + 28u);
        lw(c, v1, v1, 28);
        cost(c, 4);
        if (c.r[v1].d[0] == c.r[a1].d[0]) {
            cost(c, 1);
        } else {
            for (;;) {
                li(c, a2, c.r[v1].w[0] + 28u);
                lw(c, v1, v1, 28);
                cost(c, 7);
                if (c.r[v1].d[0] == c.r[a1].d[0]) break;
                if (cut_point(c, 0x001368CCu)) return true;
            }
            cost(c, 2);
        }
        lw(c, v1, a0, 4);
        st32(c.r[a2].w[0], c.r[v1].w[0]);
        cost(c, 1);
    }
    st32(c.r[a0].w[0] + 4u, 0u);
    st32(c.r[a0].w[0], 0u);
    cost(c, 3);
    return return_nothing(c);
}

// FUN_0013AC90: escribe en a0 un par de floats de a1. Con a2 (s16) = -1, el par es el punto medio entre la mitad de
// (+212, +216) y (+548, +552), en la forma 0.5 * (0.5 * x + y); si no, (+212, +216) de la entrada a1 + 336 * a2.
// Registros de trabajo como el original. Confianza: alta en lo que hace.
bool point_pair_0013AC90(Cpu &c) {
    constexpr std::uint32_t kHalf = 0x3F000000u;
    c.r[a2].sd[0] = i16(c.r[a2].w[0] & 0xFFFFu);
    li(c, v1, 0xFFFFFFFFu);
    cost(c, 5);
    const std::uint32_t source = c.r[a1].w[0];
    if (c.r[a2].d[0] == c.r[v1].d[0]) {
        li(c, v1, kHalf);
        c.f[5] = 0u;
        c.f[4] = kHalf;
        c.f[3] = fp::ee::mul(c.fcr31, kHalf, fp::ee::add(c.fcr31, 0u, ld32(source + 216u)));
        c.f[2] = fp::ee::mul(c.fcr31, kHalf, fp::ee::add(c.fcr31, 0u, ld32(source + 212u)));
        c.f[1] = fp::ee::mul(c.fcr31, kHalf, fp::ee::add(c.fcr31, c.f[3], ld32(source + 552u)));
        c.f[0] = fp::ee::mul(c.fcr31, kHalf, fp::ee::add(c.fcr31, c.f[2], ld32(source + 548u)));
        cost(c, 16);
        if (cut_point(c, 0x0013ACC4u)) return true;
    } else {
        const std::uint32_t index = c.r[a2].w[0];
        li(c, a2, index * 7u);
        li(c, v1, source + index * 336u);
        c.f[0] = ld32(c.r[v1].w[0] + 212u);
        c.f[1] = ld32(c.r[v1].w[0] + 216u);
        cost(c, 8);
    }
    st32(c.r[a0].w[0], c.f[0]);
    st32(c.r[a0].w[0] + 4u, c.f[1]);
    cost(c, 3 + 2);
    return return_nothing(c);
}

// FUN_0049AEC0: carga valores fijos en la tabla de floats 0x479120 (16, 16, 480, 160, 480, 184 en +0..+20; 16, 272,
// 0x4B7FFFFE, 1.0, 16, 256, 0x4B7FFFFE, 1.0 en +48..+76). Es una de las entradas de la tabla de F-0012
// (constructores estaticos).
// Confianza: alta en lo que hace.
bool init_float_table_479120(Cpu &c) {
    constexpr std::uint32_t kTable = 0x00480000u - 28384u;
    constexpr std::uint32_t kSixteen = 0x41800000u;
    constexpr std::uint32_t kOne = 0x3F800000u;
    constexpr std::uint32_t kLarge = 0x4B7FFFFEu;
    const std::uint32_t head[6] = {kSixteen, kSixteen, 0x43F00000u, 0x43200000u, 0x43F00000u, 0x43380000u};
    const std::uint32_t tail[8] = {kSixteen, 0x43880000u, kLarge, kOne, kSixteen, 0x43800000u, kLarge, kOne};
    for (std::uint32_t i = 0u; i < 6u; ++i) st32(kTable + 4u * i, head[i]);
    for (std::uint32_t i = 0u; i < 8u; ++i) st32(kTable + 48u + 4u * i, tail[i]);
    li(c, v1, 0x00480000u);
    cost(c, 38);
    return return_nothing(c);
}

// Lector comun de exception_decode_packed_unsigned_int_00102860 / 00102900: numero de largo variable en a0, guardado en [a1]. Los bits bajos del primer byte
// dicen el largo: xxxxxxx0 = 1 byte (7 bits), xxxxxx01 = 2 bytes (14 bits), xxxxx011 = 3 bytes (21 bits),
// xxxxx111 = 4 bytes (29 bits), en orden grande primero; con signo, el primer byte se extiende como s8. Devuelve en
// v0 el puntero al byte siguiente y deja el valor en v1.
static bool read_varint(Cpu &c, bool is_signed) {
    const std::uint32_t source = c.r[a0].w[0];
    const std::uint32_t first = is_signed ? u32(i8(ld8(source))) : ld8(source);
    const auto high_bits = [&](std::uint32_t shift) {
        return is_signed ? u32(i32(first) >> shift) : first >> shift;
    };
    std::uint32_t length = 1u;
    std::uint32_t value = high_bits(1u);
    cost(c, 4);
    if ((first & 1u) != 0u) {
        cost(c, 3);
        if ((first & 2u) == 0u) {
            length = 2u;
            value = (high_bits(2u) << 8) | ld8(source + 1u);
            cost(c, 5);
        } else if ((first & 4u) == 0u) {
            length = 3u;
            value = (high_bits(3u) << 16) | (ld8(source + 1u) << 8) | ld8(source + 2u);
            cost(c, 11);
        } else {
            length = 4u;
            value = (high_bits(3u) << 24) | (ld8(source + 1u) << 16) | (ld8(source + 2u) << 8) | ld8(source + 3u);
            cost(c, 14);
        }
    } else {
        cost(c, 4);
    }
    li(c, v1, value);
    li(c, v0, source + length);
    st32(c.r[a1].w[0], value);
    cost(c, 2);
    return return_nothing(c);
}

// FUN_00102860: lee un numero de largo variable sin signo (ver read_varint). Confianza: alta en lo que hace.
bool read_varint_00102860(Cpu &c) { return read_varint(c, false); }

// FUN_00102900: lee un numero de largo variable con signo (ver read_varint). Confianza: alta en lo que hace.
bool read_signed_varint_00102900(Cpu &c) { return read_varint(c, true); }

// FUN_0031B400: guarda a1 (u16) en el puntero de escritura [a0 + 36] avanzado 2 bytes, que vuelve a base + 4n al llegar
// a base + 6n (base [a0 + 24], n [a0 + 20]); despues, por cada bit k de a1 puesto (de 0 a 15), pone en cero
// [a0 + 72 + 4k]. Registros de trabajo como el original (a0 termina 64 bytes mas adelante). Confianza: alta en lo que hace.
bool push_u16_0031B400(Cpu &c) {
    lw(c, a2, a0, 36);
    lw(c, a3, a0, 20);
    lw(c, v1, a0, 24);
    li(c, t0, c.r[a2].w[0] + 2u);
    li(c, a2, c.r[v1].w[0] + (c.r[a3].w[0] << 2));
    li(c, v1, c.r[a2].w[0] + (c.r[a3].w[0] << 1));
    cost(c, 10);
    st32(c.r[a0].w[0] + 36u, c.r[t0].w[0]);
    if (c.r[t0].d[0] == c.r[v1].d[0]) {
        cost(c, 2);
        st32(c.r[a0].w[0] + 36u, c.r[a2].w[0]);
        if (cut_point(c, 0x0031B428u)) return true;
    }
    lw(c, v1, a0, 36);
    c.r[a2].d[0] = c.r[a1].d[0] & 0xFFFFu;
    c.r[a3].d[0] = 0u;
    st16(c.r[v1].w[0], u16(c.r[a1].w[0]));
    li(c, a1, 1u);
    cost(c, 5);
    for (;;) {
        li(c, v1, 1u << (c.r[a3].w[0] & 31u));
        c.r[v1].d[0] &= c.r[a2].d[0];
        cost(c, 4);
        if (c.r[v1].d[0] != 0u) {
            cost(c, 2);
            st32(c.r[a0].w[0] + 72u, 0u);
            if (cut_point(c, 0x0031B450u)) return true;
        } else {
            cost(c, 1);
        }
        li(c, a3, c.r[a3].w[0] + 1u);
        c.r[v1].d[0] = c.r[a3].d[0] < 16u ? 1u : 0u;
        cost(c, 4);
        const bool more_bits = c.r[v1].d[0] != 0u;
        li(c, a0, c.r[a0].w[0] + 4u);
        if (!more_bits) break;
        if (cut_point(c, 0x0031B43Cu)) return true;
    }
    cost(c, 2 + 2);
    return return_nothing(c);
}

// FUN_0031B480: como push_u16_0031B400 con el puntero en [a0 + 32] (vuelve a base + 2n al llegar a base + 4n); por cada
// bit k de a1 puesto, si [a0 + 72 + 4k] esta en cero le pone la palabra de 0x5277E0.
// Registros de trabajo como el original. Confianza: alta en lo que hace.
bool push_u16_0031B480(Cpu &c) {
    lw(c, a3, a0, 32);
    lw(c, a2, a0, 20);
    lw(c, v1, a0, 24);
    li(c, t0, c.r[a3].w[0] + 2u);
    li(c, a3, c.r[a2].w[0] << 1);
    li(c, a2, c.r[v1].w[0] + c.r[a3].w[0]);
    li(c, v1, c.r[a2].w[0] + c.r[a3].w[0]);
    cost(c, 9);
    st32(c.r[a0].w[0] + 32u, c.r[t0].w[0]);
    if (c.r[t0].d[0] == c.r[v1].d[0]) {
        cost(c, 2);
        st32(c.r[a0].w[0] + 32u, c.r[a2].w[0]);
        if (cut_point(c, 0x0031B4A4u)) return true;
    }
    lw(c, a3, a0, 32);
    li(c, v1, 0x00520000u);
    c.r[a2].d[0] = c.r[a1].d[0] & 0xFFFFu;
    c.r[t0].d[0] = 0u;
    st16(c.r[a3].w[0], u16(c.r[a1].w[0]));
    lw(c, a3, v1, 30688);
    li(c, a1, 1u);
    cost(c, 7);
    for (;;) {
        li(c, v1, 1u << (c.r[t0].w[0] & 31u));
        c.r[v1].d[0] &= c.r[a2].d[0];
        cost(c, 4);
        if (c.r[v1].d[0] != 0u) {
            lw(c, v1, a0, 72);
            cost(c, 3);
            if (c.r[v1].d[0] == 0u) {
                st32(c.r[a0].w[0] + 72u, c.r[a3].w[0]);
                cost(c, 1);
            }
        }
        li(c, t0, c.r[t0].w[0] + 1u);
        c.r[v1].d[0] = c.r[t0].d[0] < 16u ? 1u : 0u;
        cost(c, 4);
        const bool more_bits = c.r[v1].d[0] != 0u;
        li(c, a0, c.r[a0].w[0] + 4u);
        if (!more_bits) break;
        if (cut_point(c, 0x0031B4C0u)) return true;
    }
    cost(c, 2 + 2);
    return return_nothing(c);
}
}  // namespace clean
