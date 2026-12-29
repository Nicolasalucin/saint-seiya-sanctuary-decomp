// fighter: funciones limpias (overrides_clean.cpp explica el contrato). Lo incluye overrides_clean.cpp.
// Los campos (luchador::, estado_luchador::) son los de docs/re/STRUCTS.json.

namespace clean {

// FUN_002B15F0: el luchador de un control (jugador o maquina): la palabra de control+60 (luchador). El luchador apunta a su control en
// luchador::control. Evidencia: F-0145. Confianza: media.
bool control_get_fighter_002B15F0(Cpu &c) {
    const std::uint32_t control = argument(c, 0);
    cost(c, 2);
    return return_word(c, ld32(control + 60u));
}

// FUN_002B0A80: fija el rival del luchador (luchador::rival = a1). Evidencia: traduccion; el campo, STRUCTS.json. Confianza: alta.
bool fighter_set_rival_002B0A80(Cpu &c) {
    const std::uint32_t fighter = argument(c, 0), rival = argument(c, 1);
    st32(fighter + luchador::rival, rival);
    cost(c, 2);
    return return_nothing(c);
}

// FUN_002A4B40: fija el tiempo de invulnerabilidad (luchador::tiempo_invulnerable = f12). Evidencia: traduccion; el campo,
// STRUCTS.json (fighter_check_hits_002A40E0 solo mira golpes si es <= 0). Confianza: alta en lo que hace, media en el nombre del campo.
bool fighter_set_invulnerable_time_002A4B40(Cpu &c) {
    const std::uint32_t fighter = argument(c, 0);
    st32(fighter + luchador::tiempo_invulnerable, float_argument(c).bits);
    cost(c, 2);
    return return_nothing(c);
}

// FUN_00295410: 1 si el nivel de cosmo del luchador (luchador::estado_nivel_cosmo, 16 bits sin signo) es 2 o mas, si no 0.
// Evidencia: traduccion (sltiu < 2 y xori 1). Confianza: alta.
bool fighter_cosmo_level_at_least_two_00295410(Cpu &c) {
    const std::uint32_t fighter = argument(c, 0);
    const std::uint32_t level = ld16(fighter + luchador::estado_nivel_cosmo);
    cost(c, 4);
    return return_unsigned(c, level >= 2u ? 1u : 0u);
}

// FUN_002B42F0: el medidor pendiente del estado (estado_luchador::medidor_pendiente), en f0. Confianza: alta.
bool fighter_status_pending_gauge_002B42F0(Cpu &c) {
    const std::uint32_t status = argument(c, 0);
    cost(c, 2);
    return return_float(c, Float{ld32(status + estado_luchador::medidor_pendiente)});
}

// FUN_002B42D0: suma f12 al medidor pendiente del estado y deja la suma tambien en f0 (es lo que suma al pegar, STRUCTS.json).
// Confianza: alta.
bool fighter_status_add_pending_gauge_002B42D0(Cpu &c) {
    const std::uint32_t status = argument(c, 0);
    const Float total = add(c, Float{ld32(status + estado_luchador::medidor_pendiente)}, float_argument(c));
    cost(c, 4);
    st32(status + estado_luchador::medidor_pendiente, total.bits);
    c.f[0] = total.bits;
    return return_nothing(c);
}

// FUN_002B47A0: deja la vida del estado en 0 y el tiempo sin vida (estado_luchador::tiempo_sin_vida) en el decimal de
// 0x470118, que tambien queda en f0. v1 queda con la base 0x470000, como en el original. Que valor tiene 0x470118 no se miro.
// Confianza: alta en lo que hace; el nombre dice solo lo que hace.
bool fighter_status_drop_life_to_zero_002B47A0(Cpu &c) {
    constexpr std::uint32_t kTable = 0x00470000u;
    const std::uint32_t status = argument(c, 0);
    li(c, v1, kTable);
    st32(status + estado_luchador::vida, 0u);
    const Float time = Float{ld32(kTable + 280u)};
    cost(c, 5);
    st32(status + estado_luchador::tiempo_sin_vida, time.bits);
    return return_float(c, time);
}

// Los efectos alterados del estado: una tabla de 8 bytes por efecto desde estado_luchador::efectos ({u8 activo; float duracion
// en +4}). El indice llega en a1 y se toman sus 16 bits bajos.
std::uint32_t effect_slot(std::uint32_t status, std::uint64_t index) { return status + (u32(index & 0xFFFFu) << 3); }

// FUN_002B3C50: si el efecto a1 esta activo (su byte activo, sin signo). Confianza: alta.
bool fighter_status_has_effect_002B3C50(Cpu &c) {
    const std::uint32_t slot = effect_slot(argument(c, 0), c.r[a1].d[0]);
    cost(c, 5);
    return return_unsigned(c, ld8(slot + estado_luchador::efectos));
}

// FUN_002B3C30: apaga el efecto a1 (activo = 0, duracion = 0). v1 queda con la direccion de su fila, como en el original.
// Confianza: alta.
bool fighter_status_clear_effect_002B3C30(Cpu &c) {
    const std::uint32_t slot = effect_slot(argument(c, 0), c.r[a1].d[0]);
    li(c, v1, slot);
    st8(slot + estado_luchador::efectos, 0u);
    cost(c, 6);
    st32(slot + estado_luchador::efectos + 4u, 0u);
    return return_nothing(c);
}

// ---- lote 2 (2026-12-13) ----

// FUN_002A1730: 1 si el combate en curso tiene entrada (combate::sin_entrada en 0), si no 0. v1 queda con el byte leido, como
// en el original. Confianza: alta en lo que hace; el nombre del campo, media (STRUCTS.json).
bool combat_has_entrance_002A1730(Cpu &c) {
    const std::uint32_t skip = ld8(current_combat(c) + combate::sin_entrada);
    c.r[v1].d[0] = skip;
    cost(c, skip != 0u ? 6 : 7);
    return return_unsigned(c, skip == 0u ? 1u : 0u);
}

// FUN_00292D00: 1 si el byte luchador+16914 no es 0 y hay un Big Bang Attack pedido (luchador::bba_pedido > 0), si no 0. Que es
// el byte +16914 no se sabe. Confianza: alta en lo que hace; media en bba_pedido (STRUCTS.json).
bool fighter_big_bang_requested_00292D00(Cpu &c) {
    const std::uint32_t fighter = argument(c, 0);
    const bool armed = ld8(fighter + 16914u) != 0u;
    cost(c, 4);
    std::uint32_t requested = 0;
    if (armed) {
        requested = ld16(fighter + luchador::bba_pedido) > 0u ? 1u : 0u;
        cost(c, 2);
    }
    cost(c, 2);
    return return_unsigned(c, armed ? requested : 0u);
}

// FUN_002B0C30: devuelve a0 tal cual (los 64 bits) si el valor de 16 bits de a0+84 es 0; si no, 0. Confianza: alta en lo que hace.
bool object_if_84_clear(Cpu &c) {
    const std::uint64_t object = c.r[a0].d[0];
    const bool clear = ld16(u32(object) + 84u) == 0u;
    cost(c, 4);
    return return_unsigned(c, clear ? object : 0u);
}

// FUN_00295660: vacia un registro de 16 bytes: +0 = 0xFFFF (16 bits), +4 = 0, bytes +12 y +13 = 0. v1 queda en -1.
// Confianza: alta en lo que hace.
bool record_reset_16(Cpu &c) {
    const std::uint32_t record = argument(c, 0);
    li(c, v1, 0xFFFFFFFFu);
    st16(record, 0xFFFFu);
    st32(record + 4u, 0u);
    st8(record + 12u, 0u);
    cost(c, 6);
    st8(record + 13u, 0u);
    return return_nothing(c);
}

// FUN_0029E7B0: pone en 0 los tres bytes de a0. Confianza: alta.
bool clear_three_bytes(Cpu &c) {
    const std::uint32_t at = argument(c, 0);
    st8(at, 0u);
    st8(at + 1u, 0u);
    cost(c, 4);
    st8(at + 2u, 0u);
    return return_nothing(c);
}

// fighter_status_set_pair_118_002B3D20 y FUN_002B3D30: el par estado+118 (16 bits) y estado+120 (palabra): uno lo fija con a1 y a2, el otro lo borra.
// Que guarda no se sabe. Confianza: alta en lo que hace.
bool fighter_status_set_pair_118_002B3D20(Cpu &c) {
    const std::uint32_t status = argument(c, 0);
    st16(status + 118u, u16(argument(c, 1)));
    cost(c, 3);
    st32(status + 120u, argument(c, 2));
    return return_nothing(c);
}
bool fighter_status_clear_pair_118(Cpu &c) {
    const std::uint32_t status = argument(c, 0);
    st16(status + 118u, 0u);
    cost(c, 3);
    st32(status + 120u, 0u);
    return return_nothing(c);
}

// FUN_002B4CF0: estado+58 = a1 (16 bits). Confianza: alta en lo que hace.
bool fighter_status_set_58(Cpu &c) {
    st16(argument(c, 0) + 58u, u16(argument(c, 1)));
    cost(c, 2);
    return return_nothing(c);
}

// fighter_status_set_float_268_002B4330 y FUN_002B4320: guardan f12 en estado+268 y estado+272. Que son no se sabe. Confianza: alta en lo que hace.
bool fighter_status_set_float_268_002B4330(Cpu &c) {
    st32(argument(c, 0) + 268u, float_argument(c).bits);
    cost(c, 2);
    return return_nothing(c);
}
bool fighter_status_set_float_272(Cpu &c) {
    st32(argument(c, 0) + 272u, float_argument(c).bits);
    cost(c, 2);
    return return_nothing(c);
}

// FUN_002B42E0: guarda f12 en estado+284 y estado+288. hud_gauge_clear_drain_state_002B4300 borra esos dos, el medidor pendiente y el byte +296: los
// cuatro van juntos con el medidor pendiente (estado_luchador::medidor_pendiente = +292). Confianza: alta en lo que hace.
bool fighter_status_set_floats_284_002B42E0(Cpu &c) {
    const std::uint32_t status = argument(c, 0);
    const std::uint32_t value = float_argument(c).bits;
    st32(status + 284u, value);
    cost(c, 3);
    st32(status + 288u, value);
    return return_nothing(c);
}
bool fighter_status_clear_pending_gauge(Cpu &c) {
    const std::uint32_t status = argument(c, 0);
    st32(status + 284u, 0u);
    st32(status + 288u, 0u);
    st32(status + estado_luchador::medidor_pendiente, 0u);
    cost(c, 5);
    st8(status + 296u, 0u);
    return return_nothing(c);
}

// FUN_002B4CC0: a0+60 = a1 (16 bits) y a0+64 = f12. Si a0 es un estado_luchador, son el estado alterado del ataque y su
// duracion (estado_luchador::ataque_estado_alterado y ataque_estado_duracion); que a0 lo sea no se comprobo. Confianza: alta en
// lo que hace, baja en el significado.
bool fighter_status_set_attack_ailment_002B4CC0(Cpu &c) {
    const std::uint32_t status = argument(c, 0);
    st16(status + estado_luchador::ataque_estado_alterado, u16(argument(c, 1)));
    cost(c, 3);
    st32(status + estado_luchador::ataque_estado_duracion, float_argument(c).bits);
    return return_nothing(c);
}

// ---- lote 4 (2026-12-13) ----

// FUN_001D8690: 1 si los 16 bits bajos de a0 son menos de 24, si no 0. Hay 24 personajes con Big Bang Attack (F-0145), pero que
// esta funcion pregunte eso no se comprobo. Confianza: alta en lo que hace, baja en el sentido.
bool index_below_24(Cpu &c) {
    const std::uint32_t index = u32(c.r[a0].d[0] & 0xFFFFu);
    cost(c, 3);
    return return_unsigned(c, index < 24u ? 1u : 0u);
}

// FUN_002A9FC0: copia el decimal de *a1 en a0+4 (y queda en f0). Confianza: alta en lo que hace.
bool copy_float_to_4(Cpu &c) {
    const Float value{ld32(argument(c, 1))};
    c.f[0] = value.bits;
    cost(c, 3);
    st32(argument(c, 0) + 4u, value.bits);
    return return_nothing(c);
}

// FUN_0028FBD0: pone en a0+124 la direccion 0x4CB298 (una tabla de metodos: es lo que hace un constructor) y devuelve a0.
// Confianza: alta en lo que hace; que sea una tabla virtual, media.
bool install_table_124_0028FBD0(Cpu &c) {
    const std::uint64_t object = c.r[a0].d[0];
    st32(u32(object) + 124u, dato::tv_historial_entradas);
    cost(c, 5);
    return return_unsigned(c, object);
}

// FUN_002A3B50: a0 = (-10.0, 3.0) como dos decimales. v1 queda con 3.0. Confianza: alta en lo que hace.
bool set_pair_minus10_3(Cpu &c) {
    constexpr std::uint32_t kMinusTen = 0xC1200000u, kThree = 0x40400000u;
    const std::uint32_t at = argument(c, 0);
    st32(at, kMinusTen);
    li(c, v1, kThree);
    cost(c, 5);
    st32(at + 4u, kThree);
    return return_nothing(c);
}

// FUN_003BC850: pone en 0 los 16 bytes de a0 (cuatro palabras). Confianza: alta.
bool clear_16_bytes_003BC850(Cpu &c) {
    const std::uint32_t at = argument(c, 0);
    st32(at, 0u);
    st32(at + 4u, 0u);
    st32(at + 12u, 0u);
    cost(c, 5);
    st32(at + 8u, 0u);
    return return_nothing(c);
}

// FUN_00292FD0: vacia un registro: +4 y +8 = 0 (palabras), bytes +12 y +13 = 0, +14 = 0 (16 bits). Confianza: alta en lo que hace.
bool record_clear_4_to_16(Cpu &c) {
    const std::uint32_t record = argument(c, 0);
    st32(record + 4u, 0u);
    st32(record + 8u, 0u);
    st8(record + 12u, 0u);
    st8(record + 13u, 0u);
    cost(c, 6);
    st16(record + 14u, 0u);
    return return_nothing(c);
}

// FUN_002B0BE0: (valor de 16 bits de a0+92) + 16 * (valor de 16 bits de (*(a0+88))+60), recortado a 16 bits. v1 queda con el
// segundo sumando. a0 es un luchador para la traduccion; que son los campos no se sabe. Confianza: alta en lo que hace.
bool index_92_plus_16_times_002B0BE0(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    const std::uint32_t base = ld16(object + 92u);
    const std::uint32_t row = ld16(ld32(object + 88u) + 60u) << 4;
    li(c, v1, row);
    cost(c, 7);
    return return_unsigned(c, (base + row) & 0xFFFFu);
}

// construct_two_vectors_at_0_16_002A93F0 y FUN_002A94C0: escriben dos vectores (0, 0, 0, 1.0) en a0: en +0 y +16, o en +32 y +64. Devuelven a0; v1 queda con
// 1.0. Confianza: alta en lo que hace.
bool two_unit_w_vectors(Cpu &c, std::uint32_t first, std::uint32_t second) {
    constexpr std::uint32_t kOne = 0x3F800000u;
    const std::uint64_t object = c.r[a0].d[0];
    const std::uint32_t at = u32(object);
    li(c, v1, kOne);
    for (const std::uint32_t vector : {first, second}) {
        st32(at + vector, 0u);
        st32(at + vector + 4u, 0u);
        st32(at + vector + 8u, 0u);
        st32(at + vector + 12u, kOne);
    }
    cost(c, 11);
    return return_unsigned(c, object);
}

// FUN_002A6950: 1 si al luchador le queda vida (luchador::estado_vida > 0), si no 0. Compara con la FPU (c.le.s vida, 0) como
// el original: deja la condicion en fcr31 y f0 = 0. Confianza: alta.
bool fighter_is_alive_002A6950(Cpu &c) {
    const std::uint32_t life = ld32(argument(c, 0) + luchador::estado_vida);
    c.f[0] = 0u;
    const bool dead = fp::key(life) <= fp::key(0u);
    fpu_compare(c, dead);
    cost(c, dead ? 9 : 8);
    return return_word(c, dead ? 0u : 1u);
}

// ---- lote 5 (2026-12-13) ----

// fighter_status_reset_hit_stop_002B4CD0 (fighter_status_reset_hit_stop): vuelve el freno del golpe a sus valores de fabrica: escala = 0x4700A0, duracion
// = 0x4700A8, y lo apaga. v1 queda en 0x470000 y f0 con la duracion. Confianza: alta en lo que hace; los nombres, media (STRUCTS.json).
// MOD-HOOK: valores de fabrica del freno del golpe (hit stop): escala en 0x4700A0 y duracion en 0x4700A8; lo deja apagado.
// MOD-HOOK: un ataque puede fijar luego otros valores en estado_luchador::ataque_freno_escala y ataque_freno_duracion.
bool fighter_status_reset_hit_stop(Cpu &c) {
    const std::uint32_t status = argument(c, 0);
    li(c, v1, 0x00470000u);
    const std::uint32_t scale = ld32(dato::freno_golpe_escala), duration = ld32(dato::freno_golpe_duracion);
    c.f[0] = duration;
    st32(status + estado_luchador::ataque_freno_escala, scale);
    st32(status + estado_luchador::ataque_freno_duracion, duration);
    cost(c, 8);
    st16(status + estado_luchador::ataque_freno_activo, 0u);
    return return_nothing(c);
}

// fighter_status_gauge_is_full_002B3D40 (fighter_status_gauge_is_full_002B3D40): 1 si el medidor llego al maximo (0x4700D8), si no 0. Compara con la FPU como el
// original (c.lt.s medidor, maximo; f0 = maximo, v1 = 0x470000). Confianza: alta en lo que hace.
bool fighter_status_gauge_is_full_002B3D40(Cpu &c) {
    li(c, v1, 0x00470000u);
    const std::uint32_t gauge = ld32(argument(c, 0) + estado_luchador::medidor), full = ld32(dato::medidor_maximo);
    c.f[0] = full;
    const bool below = fp::key(gauge) < fp::key(full);
    fpu_compare(c, below);
    cost(c, below ? 9 : 8);
    return return_word(c, below ? 0u : 1u);
}

// fighter_status_effective_cosmo_002B4520 (fighter_status_effective_cosmo) y FUN_002B4550: con el medidor por debajo del maximo (0x4700D8) devuelven el
// cosmo; con el medidor lleno, 200.0 (la segunda es una copia: mismos campos). v0 queda en
// 0x470000, o en 200.0 si el medidor esta lleno. Confianza: alta en lo que hace.
bool cosmo_or_200(Cpu &c, std::uint32_t gauge_offset, std::uint32_t cosmo_offset) {
    constexpr std::uint32_t k200 = 0x43480000u;
    const std::uint32_t object = argument(c, 0);
    li(c, v0, 0x00470000u);
    const bool below = fp::key(ld32(object + gauge_offset)) < fp::key(ld32(dato::medidor_maximo));
    fpu_compare(c, below);
    if (below) {
        cost(c, 8);
        return return_float(c, Float{ld32(object + cosmo_offset)});
    }
    li(c, v0, k200);
    cost(c, 10);
    return return_float(c, Float{k200});
}

// FUN_002B36D0: min(30 * f12, 300.0) con la FPU (mul.s y c.le.s como el original). v0 queda en 300.0. Si f12 son segundos,
// son cuadros a 30 por segundo con tope de 10 s; no se comprobo. Confianza: alta en lo que hace.
bool thirty_times_capped_300_002B36D0(Cpu &c) {
    constexpr std::uint32_t k30 = 0x41F00000u, k300 = 0x43960000u;
    const std::uint32_t product = fp::ee::mul(c.fcr31, k30, float_argument(c).bits);
    li(c, v0, k300);
    const bool within = fp::key(product) <= fp::key(k300);
    fpu_compare(c, within);
    cost(c, within ? 12 : 13);
    return return_float(c, Float{within ? product : k300});
}

// FUN_00296FA0: 1 si los bytes luchador+16954 y +16955 no son 0 y la accion (luchador::accion) es 0x200; si no, 0. Que son los
// dos bytes y la accion 0x200 no se sabe. Confianza: alta en lo que hace.
bool fighter_flags_and_action_200_00296FA0(Cpu &c) {
    const std::uint32_t fighter = argument(c, 0);
    cost(c, 4);
    bool result = ld8(fighter + 16954u) != 0u;
    if (result) {
        result = ld8(fighter + luchador::marca_golpe_conectado) != 0u;
        cost(c, 2);
    }
    cost(c, 2);
    if (result) {
        result = ld16(fighter + luchador::accion) == accion_luchador::ataque;
        cost(c, 3);
    }
    cost(c, 2);
    return return_unsigned(c, result ? 1u : 0u);
}

// fighter_status_tick_dead_time_002B4810 (fighter_status_tick_dead_time): sin vida (estado_luchador::vida <= 0) suma f12 al tiempo sin vida; con vida lo
// pone en 0. Queda en f0. Compara y suma con la FPU como el original. Confianza: alta en lo que hace.
bool fighter_status_tick_dead_time(Cpu &c) {
    const std::uint32_t status = argument(c, 0);
    const bool dead = fp::key(ld32(status + estado_luchador::vida)) <= fp::key(0u);
    fpu_compare(c, dead);
    std::uint32_t time = 0u;
    if (dead) {
        time = add(c, Float{ld32(status + estado_luchador::tiempo_sin_vida)}, float_argument(c)).bits;
        cost(c, 10);
    } else {
        cost(c, 7);
    }
    c.f[0] = time;
    st32(status + estado_luchador::tiempo_sin_vida, time);
    cost(c, 2);
    return return_nothing(c);
}

// ---- lote 6 (2026-12-13) ----

// FUN_002AAC90, 002AACD0, 002AAD10, 002AAD50: con el control del combate libre (combate::control_bloqueado en 0), un valor de 16
// bits de una fila de 24 bytes de la tabla 0x512E82 (fila = 16 bits bajos de a0; columna +6, +4, +2 o +0); con el control
// bloqueado, 0. v1 queda con 24 * fila. Que guarda la tabla no se sabe. Confianza: alta en lo que hace.
bool unlocked_table_512e82(Cpu &c, std::uint32_t column) {
    const std::uint32_t locked = ld8(current_combat(c) + combate::control_bloqueado);
    if (locked != 0u) {
        cost(c, 8);
        return return_unsigned(c, 0u);
    }
    const std::uint32_t row = u32(c.r[a0].d[0] & 0xFFFFu) * 24u;
    li(c, v1, row);
    cost(c, 14);
    return return_unsigned(c, ld16(0x00512E82u + column + row));
}

// fighter_status_hp_fraction_002B4740 (fighter_status_hp_fraction_002B4740): la vida (estado_luchador::vida) recortada a 0..100 y dividida por 100, con las
// comparaciones y la division de la FPU como el original. v0 queda en 100.0. Confianza: alta.
bool fighter_status_hp_fraction_002B4740(Cpu &c) {
    constexpr std::uint32_t k100 = 0x42C80000u;
    std::uint32_t life = ld32(argument(c, 0) + estado_luchador::vida);
    const bool negative = fp::key(life) < fp::key(0u);
    fpu_compare(c, negative);
    cost(c, negative ? 7 : 6);
    if (negative) life = 0u;
    li(c, v0, k100);
    const bool within = fp::key(life) <= fp::key(k100);
    fpu_compare(c, within);
    cost(c, within ? 6 : 7);
    if (!within) life = k100;
    cost(c, 8);
    return return_float(c, Float{fp::ee::div(c.fcr31, life, k100)});
}

// FUN_002B3670: 4 * x * (1 + min(x / 50, 1)) con x = f12, en el orden de la FPU del original (c.le.s, div.s, add.s, dos mul.s).
// v0 queda en 4.0 y v1 en 1.0. Que mide no se sabe. Confianza: alta en lo que hace.
bool four_x_times_one_plus_ratio_50(Cpu &c) {
    constexpr std::uint32_t k50 = 0x42480000u, kOne = 0x3F800000u, kFour = 0x40800000u;
    const std::uint32_t x = float_argument(c).bits;
    const bool small = fp::key(x) <= fp::key(k50);
    fpu_compare(c, small);
    const std::uint32_t ratio = small ? fp::ee::div(c.fcr31, x, k50) : kOne;
    li(c, v1, kOne);
    li(c, v0, kFour);
    const std::uint32_t scaled = fp::ee::mul(c.fcr31, x, fp::ee::add(c.fcr31, ratio, kOne));
    cost(c, 18);
    return return_float(c, Float{fp::ee::mul(c.fcr31, kFour, scaled)});
}

// FUN_002B0A40: 1 si a0 es el luchador activo de su equipo: el equipo es la palabra a0+88, su hueco activo el valor de 16 bits con
// signo +128 (-1: ninguno) y los luchadores estan en +64 (como en team_get_fighter_raw_0028A550). Compara los 64 bits del registro, como el
// original. v1 queda con el hueco. Confianza: alta en lo que hace; media en el sentido (equipo y hueco activo).
bool fighter_is_active_in_team_002B0A40(Cpu &c) {
    const std::uint64_t fighter = c.r[a0].d[0];
    const std::uint32_t team = ld32(u32(fighter) + 88u);
    const std::int16_t slot = i16(ld16(team + 128u));
    c.r[v1].sd[0] = slot;
    std::uint64_t active = 0u;
    if (slot == -1) {
        cost(c, 10);
    } else {
        active = u64(i64(i32(
            ld32(team + (u32(slot) << 2) + 64u))));
        cost(c, 11);
    }
    return return_unsigned(c, active == fighter ? 1u : 0u);
}

// ---- lote 7 (2026-12-13) ----

// FUN_002A9550: acerca *a0 a 0 en *a1 sin pasarse: si es positivo resta (y queda en 0 si cruza), si es negativo suma (idem).
// Devuelve el resultado en f0; no lo guarda. Compara y opera con la FPU como el original. Confianza: alta en lo que hace.
bool approach_zero_002A9550(Cpu &c) {
    const std::uint32_t value = ld32(argument(c, 0)), step = ld32(argument(c, 1));
    const bool negative = fp::key(value) < fp::key(0u);
    fpu_compare(c, negative);
    std::uint32_t result;
    if (!negative) {
        result = fp::ee::sub(c.fcr31, value, step);
        const bool crossed = fp::key(result) < fp::key(0u);
        fpu_compare(c, crossed);
        if (crossed) result = 0u;
        cost(c, crossed ? 15 : 13);
    } else {
        result = fp::ee::add(c.fcr31, value, step);
        const bool still_negative = fp::key(result) < fp::key(0u);
        fpu_compare(c, still_negative);
        if (!still_negative) result = 0u;
        cost(c, still_negative ? 13 : 14);
    }
    return return_float(c, Float{result});
}

// fighter_starting_gauge_002B37B0(a0 = personaje): con cuanto medidor empieza un personaje. De 24 en adelante, con 0.
// MOD-HOOK: el medidor inicial de cada personaje: dato::medidor_inicial_por_personaje (0 los de bronce, 500 los dorados, 750 Saga, 333 Sagitario, 250 Marin,
// MOD-HOOK: Shaina y el 20, y 0 del 21 al 23).
bool fighter_starting_gauge_002B37B0(Cpu &c) {
    constexpr std::uint32_t kCharacters = 24u;
    const std::uint32_t character = u32(c.r[a0].d[0] & 0xFFFFu);
    if (character >= kCharacters) {
        c.r[v0].d[0] = character;
        cost(c, 7);
        return return_float(c, Float{0u});
    }
    const std::uint32_t gauge = ld16(dato::medidor_inicial_por_personaje + 2u * character);
    c.r[v1].d[0] = 2u * character;
    c.r[v0].d[0] = gauge;
    cost(c, 17);
    return return_float(c, Guest::from_int(gauge));
}

// gauge_factor_by_stage_002B38A0(a0 = escenario): por cuanto se multiplica lo que se suma al medidor. En los escenarios 16 a 25, los de la carrera, es mucho menos; en los demas, 1.
// MOD-HOOK: que tan rapido se llena el medidor en la carrera: kFactors, uno por escenario.
bool gauge_factor_by_stage_002B38A0(Cpu &c) {
    constexpr std::uint32_t kFirst = 16u;
    constexpr Float kFactors[] = {Float{f32(0.24f)}, Float{f32(0.24f)}, Float{f32(0.24f)}, Float{f32(0.21f)}, Float{f32(0.2f)},
                                  Float{f32(0.15f)}, Float{f32(0.18f)}, Float{f32(0.2f)},  Float{f32(0.15f)}, Float{f32(0.15f)}};
    constexpr std::uint32_t kStages = 10u;
    const std::uint32_t index = (reg(c, a0) & 0xFFFFu) - kFirst;
    if (index >= kStages) {
        c.r[v0].d[0] = word(index);
        c.r[v1].d[0] = f32(1.0f);
        cost(c, 9);
        return return_float(c, Float{f32(1.0f)});
    }
    const Float factor = kFactors[index];
    c.r[v0].d[0] = factor.bits;
    c.r[v1].d[0] = dato::tabla_saltos_ids_16;
    cost(c, index + 1u == kStages ? 19 : 21);
    return return_float(c, factor);
}

// FUN_002950D0: 1 si el tiempo de la accion (luchador::tiempo_accion) llega al valor de 16 bits de 0x46FA68 (como decimal); si no,
// 0. f0 queda con ese valor como decimal. Confianza: alta en lo que hace; que es el valor no se sabe.
bool fighter_action_time_reaches_46fa68(Cpu &c) {
    const std::uint32_t limit = fp::cvt_s_w(ld16(0x00470000u - 1432u));
    c.f[0] = limit;
    const bool below = fp::key(ld32(argument(c, 0) + luchador::tiempo_accion)) < fp::key(limit);
    fpu_compare(c, below);
    cost(c, below ? 13 : 12);
    return return_word(c, below ? 0u : 1u);
}

// ---- lote 8 (2026-12-14) ----

// a1 (registro entero de 64 bits) a decimal como lo convierte el compilador un entero sin signo de 32 bits: directo si el
// registro no es negativo; si no, la mitad con el bit 0 pegado, convertida y doblada (v1 queda con ese bit). Suma los ciclos.
static std::uint32_t a1_as_unsigned_float(Cpu &c, int &cycles) {
    const std::uint64_t value = c.r[a1].d[0];
    if (i64(value) >= 0) {
        cycles += 3;
        return fp::cvt_s_w(u32(value));
    }
    c.r[v1].d[0] = value & 1u;
    const std::uint32_t half = (u32(value) >> 1) | u32(value & 1u);
    const std::uint32_t converted = fp::cvt_s_w(half);
    cycles += 7;
    return fp::ee::add(c.fcr31, converted, converted);
}

// FUN_003B5210: si el registro esta activo (byte a0+0), sube el decimal +24 hasta a1 (entero sin signo pasado a decimal) cuando
// es menor: guarda el maximo, como active_record_raise_20 con un decimal. Convierte a1 dos veces si guarda, como el original.
// f0 queda con a1 convertido; v1 con el byte o con el bit 0 de a1. Confianza: alta en lo que hace.
bool active_record_raise_float_24(Cpu &c) {
    const std::uint32_t record = argument(c, 0);
    const std::uint32_t active = ld8(record);
    c.r[v1].d[0] = active;
    if (active == 0u) {
        cost(c, 5);
        return return_nothing(c);
    }
    const std::uint32_t current = ld32(record + 24u);
    int cycles = 5;
    std::uint32_t value = a1_as_unsigned_float(c, cycles);
    cycles += 3;
    const bool raise = fp::key(current) < fp::key(value);
    fpu_compare(c, raise);
    if (raise) {
        cycles += 2;
        value = a1_as_unsigned_float(c, cycles);
        st32(record + 24u, value);
        cycles += 1;
    }
    c.f[0] = value;
    cost(c, cycles + 2);
    return return_nothing(c);
}

// FUN_0028E660: tabla de entradas de 92 bytes en a0 con un puntero en +8; i = 16 bits bajos de a1. Si la entrada i y la i+1
// tienen puntero, y el objeto de la i+1 es de tipo (mitad +2) 1 o 0, devuelve su mitad +6; si no (puntero nulo, tipo 21 u
// otro), 0. v1 como el original (1, o 21 con el tipo 21). Confianza: alta en lo que hace; que tabla es no se sabe.
bool next_entry_value_if_kind_0_or_1(Cpu &c) {
    constexpr std::uint32_t kEntrySize = 92u;
    const std::uint32_t table = argument(c, 0);
    const std::uint32_t index = argument(c, 1) & 0xFFFFu;
    li(c, v1, 1u);
    if (ld32(table + kEntrySize * index + 8u) == 0u) {
        cost(c, 14);
        return return_unsigned(c, 0u);
    }
    const std::uint32_t next = ld32(table + kEntrySize * (index + 1u) + 8u);
    if (next == 0u) {
        cost(c, 27);
        return return_unsigned(c, 0u);
    }
    const std::uint32_t kind = ld16(next + 2u);
    if (kind == 21u) {
        li(c, v1, 21u);
        cost(c, 31);
        return return_unsigned(c, 0u);
    }
    if (kind == 1u || kind == 0u) {
        cost(c, kind == 1u ? 35 : 37);
        return return_unsigned(c, ld16(next + 6u));
    }
    cost(c, 37);
    return return_unsigned(c, 0u);
}

// FUN_002B4670: compara dos estados de luchador (a0 y a1) por vida - 200 * (mitad +300) con el acumulador (add.s 0 + vida,
// msub.s) como el original: 0 si son iguales, -1 si el de a0 es menor, 1 si es mayor. f0 queda con el puntaje de a1. La rama
// del original para un valor negativo no puede darse (+300 es de 16 bits sin signo). Confianza: alta en lo que hace; que es
// +300 no se sabe.
bool fighter_status_compare_score_002B4670(Cpu &c) {
    constexpr std::uint32_t kTwoHundred = 0x43480000u;
    const std::uint32_t first = argument(c, 0), second = argument(c, 1);
    const std::uint32_t count_first = fp::cvt_s_w(ld16(first + 300u));
    c.facc = fp::ee::add(c.fcr31, 0u, ld32(first + estado_luchador::vida));
    const std::uint32_t score_first = fp::ee::msub(c.fcr31, c.facc, kTwoHundred, count_first);
    const std::uint32_t count_second = fp::cvt_s_w(ld16(second + 300u));
    c.facc = fp::ee::add(c.fcr31, 0u, ld32(second + estado_luchador::vida));
    const std::uint32_t score_second = fp::ee::msub(c.fcr31, c.facc, kTwoHundred, count_second);
    c.f[0] = score_second;
    cost(c, 27);
    const bool equal = fp::key(score_first) == fp::key(score_second);
    fpu_compare(c, equal);
    if (equal) {
        cost(c, 3);
        return return_word(c, 0u);
    }
    const bool less = fp::key(score_first) <= fp::key(score_second);
    fpu_compare(c, less);
    cost(c, less ? 8 : 9);
    return return_word(c, less ? 0xFFFFFFFFu : 1u);
}

// FUN_0028F1F0: guarda a1 en la casilla de a0 (palabras desde a0+4) que corresponde al tipo de a1 (mitad +4): 96 -> 14,
// 129 -> 13, 65 -> 12, 33 -> 11, 17 -> 10, 512 -> 9, 256 -> 8 y 128..1 (potencias de 2) -> 7..0; un tipo que no esta va a la
// casilla 0xFFFF, como el original. v1 queda con a0 + 4 * casilla. Confianza: alta en lo que hace; que son los tipos no se sabe.
bool store_in_slot_for_kind_0028F1F0(Cpu &c) {
    static constexpr std::uint32_t kKinds[15] = {96u, 129u, 65u, 33u, 17u, 512u, 256u, 128u, 64u, 32u, 16u, 8u, 4u, 2u, 1u};
    const std::uint32_t table = argument(c, 0), object = argument(c, 1);
    const std::uint32_t kind = ld16(object + 4u);
    std::uint32_t slot = 0xFFFFu;
    int cycles = 53;  // ningun tipo coincide
    for (std::uint32_t i = 0; i < 15; ++i) {
        if (kKinds[i] == kind) {
            slot = 14u - i;
            cycles = i == 0 ? 11 : 12 + 3 * static_cast<int>(i);
            break;
        }
    }
    const std::uint32_t at = table + 4u * slot;
    li(c, v1, at);
    st32(at + 4u, object);
    cost(c, cycles);
    return return_nothing(c);
}

// ---- lote 9 (2026-12-14) ----

// FUN_003B5090: si el registro esta activo (byte a0+0), suma f12 al decimal +44 (con un punto de corte despues). f0 queda con
// la suma; v1 con el byte. Confianza: alta en lo que hace.
bool active_record_add_float_44(Cpu &c) {
    const std::uint32_t record = argument(c, 0);
    const std::uint32_t active = ld8(record);
    c.r[v1].d[0] = active;
    cost(c, 3);
    if (active != 0u) {
        const std::uint32_t sum = add(c, Float{ld32(record + 44u)}, float_argument(c)).bits;
        c.f[0] = sum;
        cost(c, 4);
        st32(record + 44u, sum);
        if (cut_point(c, 0x003B509Cu)) return true;
    }
    cost(c, 4);
    return return_nothing(c);
}

// FUN_003B5120: si el registro esta activo (byte a0+0), suma 1 a la mitad +38 (sin tope; con un punto de corte despues). v1
// queda con el byte o con el valor nuevo. Confianza: alta en lo que hace.
bool active_record_increment_38(Cpu &c) {
    const std::uint32_t record = argument(c, 0);
    const std::uint32_t active = ld8(record);
    c.r[v1].d[0] = active;
    cost(c, 3);
    if (active != 0u) {
        const std::uint32_t count = ld16(record + 38u) + 1u;
        li(c, v1, count);
        cost(c, 4);
        st16(record + 38u, u16(count));
        if (cut_point(c, 0x003B512Cu)) return true;
    }
    cost(c, 4);
    return return_nothing(c);
}

// FUN_0028FBF0: historial circular de 60 valores de 16 bits desde a0 con la posicion en la mitad a0+120: guarda a1 en la
// posicion actual y avanza; al llegar a 60 vuelve a 0 (con un punto de corte despues). Relee la posicion despues de guardar,
// como el original. v1 queda con la posicion nueva antes de volver a 0. Confianza: alta en lo que hace; de que es no se sabe.
bool history_push_u16_0028FBF0(Cpu &c) {
    const std::uint32_t history = argument(c, 0);
    st16(history + 2u * ld16(history + 120u), u16(argument(c, 1)));
    const std::uint32_t next = (ld16(history + 120u) + 1u) & 0xFFFFu;
    st16(history + 120u, u16(next));
    c.r[v1].d[0] = next;
    cost(c, 11);
    if (next >= 60u) {
        cost(c, 2);
        st16(history + 120u, 0u);
        if (cut_point(c, 0x0028FC1Cu)) return true;
    }
    cost(c, 4);
    return return_nothing(c);
}

// remove_object_from_202_table_0028BCE0(a0 = tabla, a1 = objeto): saca un objeto de una tabla de 202 lugares, como camara_pelea::tabla_efectos: borra su lugar, le
// quita el numero de lugar y resta 1 a la cuenta. La inversa es combat_register_object_in_kind_slot_0028BD40.
// Si el objeto no esta, el original igual resta 1 y ademas escribe un 0 en la direccion 0: se conserva.
bool remove_object_from_202_table_0028BCE0(Cpu &c) {
    constexpr std::uint32_t kPlaces = 202u, kCount = 808u;                // la tabla: 202 punteros y cuantos hay
    constexpr std::uint32_t kPlaceOfObject = 494u, kNoPlace = 0xFFFFu;    // en el objeto: su lugar en la tabla
    const std::uint32_t table = argument(c, 0), object = argument(c, 1);
    std::uint64_t &place = c.r[a2].d[0];  // si el hilo se corta, el original sigue desde este registro

    std::uint32_t found_at = 0u;
    place = 0u;
    cost(c, 1);
    for (;;) {
        const std::uint32_t address = table + 4u * u32(place);
        cost(c, 6);
        if (ld32(address) == object) {
            found_at = address;
            break;
        }
        ++place;
        cost(c, 5);
        if (place == kPlaces) break;
        c.r[v1].d[0] = 1u;
        if (cut_point(c, 0x0028BCE4u)) return true;
    }
    cost(c, 2);
    st32(found_at, 0u);
    st16(object + kPlaceOfObject, kNoPlace);
    li(c, v1, ld16(table + kCount) - 1u);
    cost(c, 6);
    st16(table + kCount, u16(c.r[v1].w[0]));
    return return_nothing(c);
}

// En las dos barras y en el reloj del HUD (a0 = hud_reloj_y_barras; los que no existen se saltean) prende la bandera Set y apaga la otra. Son las banderas que usa
// hud_show_002924D0 (combat_hud_tasks.cpp): 0x10, a la vista; 0x20, escondido.
template <std::uint32_t Set, std::uint32_t Clear>
bool switch_hud_flags(Cpu &c) {
    constexpr std::uint32_t kElementFlags = 66u;
    const std::uint32_t hud = argument(c, 0);
    for (const std::uint32_t member : {hud_reloj_y_barras::barra_vida_1, hud_reloj_y_barras::barra_vida_2, hud_reloj_y_barras::reloj}) {
        const std::uint32_t element = ld32(hud + member);
        cost(c, 3);
        if (element == 0u) continue;
        st16(element + kElementFlags, u16(ld16(element + kElementFlags) | Set));
        const std::uint32_t flags = ld16(element + kElementFlags) & ~Clear & 0xFFFFu;
        st16(element + kElementFlags, u16(flags));
        c.r[v1].d[0] = flags;
        cost(c, 6);
    }
    cost(c, 2);
    return return_nothing(c);
}

// update_flags_of_three_children_00292140: esconde las dos barras y el reloj. battle_update_three_object_flags_002921C0: los vuelve a mostrar.
constexpr auto set_flag_32_in_children_00292140 = switch_hud_flags<0x20u, 0x10u>;
constexpr auto set_flag_16_in_children_002921C0 = switch_hud_flags<0x10u, 0x20u>;


// Vacia los doce registros de luchador::pistas_movimiento (a0): quince palabras y unos pocos campos en 0, y en +84 65535, que quiere decir libre. `WithWord8` borra ademas la
// palabra +8 de cada uno; sin eso, borra las dos banderas del comienzo de la tabla. Los registros son los que la traduccion busca despues de un corte.
template <bool WithWord8, std::uint32_t WordsBack, std::uint32_t SlotsBack>
bool empty_motion_tracks(Cpu &c) {
    constexpr std::uint32_t kSlots = 12u, kSlotBytes = 92u, kWords = 15u, kWordsPerTurn = 5u, kFirstWord = 20u, kFree = 0xFFFFu;
    const std::uint32_t tracks = argument(c, 0);
    std::uint64_t &slot = c.r[v1].d[0], &same_slot = c.r[t1].d[0], &record = c.r[t0].d[0], &index = c.r[t2].d[0];
    c.r[a2].d[0] = kFree;
    slot = 0u;
    cost(c, 2);
    for (;;) {
        same_slot = slot;
        record = word(tracks + u32(slot) * kSlotBytes);
        const std::uint32_t at = u32(record);
        if constexpr (WithWord8) st32(at + 8u, 0u);
        st16(at + 12u, 0u);
        st8(at + 16u, 0u);
        st16(at + 18u, 0u);
        cost(c, 12);
        index = 0u;
        for (;;) {
            for (std::uint32_t i = 0u; i < kWordsPerTurn; ++i) st32(at + kFirstWord + 4u * (u32(index) + i), 0u);
            index += kWordsPerTurn;
            cost(c, 12);
            if (index >= kWords) break;
            if (cut_point(c, WordsBack)) return true;
        }
        st8(at + 80u, 0u);
        st16(at + 84u, u16(kFree));
        cost(c, 12);
        if (++slot == kSlots) break;
        if (cut_point(c, SlotsBack)) return true;
    }
    if constexpr (!WithWord8) {
        st32(tracks, 0u);
        st8(tracks + 4u, 0u);
    }
    cost(c, WithWord8 ? 2 : 3);
    return leave(c);
}
// fighter_id_tables_clear_12_entries_0028F800, al crear el luchador, y clear_twelve_slot_table_0028F6B0, cada vez que cambia de accion.
constexpr auto reset_records_0028F800 = empty_motion_tracks<true, 0x0028F838u, 0x0028F808u>;
constexpr auto reset_records_0028F6B0 = empty_motion_tracks<false, 0x0028F6E8u, 0x0028F6B8u>;


// ---- Cosmo y medidor (etapa 4: C++ comun; las que llaman a otras estan en fighter_damage_tasks.cpp) ----

// Comparaciones de decimales de la PS2. La respuesta queda tambien en la bandera de condicion, como en el original.
bool less(Cpu &c, Float x, Float y) {
    const bool result = fp::key(x.bits) < fp::key(y.bits);
    fpu_compare(c, result);
    return result;
}
bool less_or_equal(Cpu &c, Float x, Float y) {
    const bool result = fp::key(x.bits) <= fp::key(y.bits);
    fpu_compare(c, result);
    return result;
}
bool equal(Cpu &c, Float x, Float y) {
    const bool result = fp::key(x.bits) == fp::key(y.bits);
    fpu_compare(c, result);
    return result;
}
constexpr Float kZero{f32(0.0f)}, kOne{f32(1.0f)};
Float negated(Float x) { return Float{x.bits ^ fp::kSign}; }
// Lo que el original deja en v1 o f0 al volver sin que sea un resultado: se conserva porque el contrato con quien llama lo incluye.
void leave_in_v1(Cpu &c, std::uint64_t value) { c.r[v1].d[0] = value; }
void leave_in_f0(Cpu &c, Float value) { c.f[0] = value.bits; }

// ---- Funciones que llaman a otras sin ser corrutinas ----
//
// Si el hilo cambia dentro de una llamada (o en un cut_point), estas salen y lo que falta lo hace la traduccion original desde el punto de retorno.
// Por eso abren el mismo marco de pila que el original y lo que tiene que sobrevivir a una llamada se guarda en los registros s0-s4, f20 y f21,
// que es donde la traduccion lo busca. No hace falta enganchar sus puntos de retorno (config/overrides.txt) ni retraducir el juego.

// Pone los argumentos (enteros en a0, a1...; Float en f12, f13...) y llama. false = no volvio: hay que salir con `return true` sin tocar nada.
template <class... A> bool call_game(Cpu &c, std::uint32_t depth, std::uint32_t target, std::uint32_t back, A... values) {
    Guest g{&c, depth};
    int integers = 0, floats = 0;
    (g.pass(integers, floats, Guest::normalise(values)), ...);
    return jal(c, target, back, depth);
}

// Marco de pila del original: ra y los primeros `kept` registros desde s0 (16 bytes cada uno, desde `first`; ra, a continuacion). `keeps_s8`: entre los dos va s8.
struct OriginalFrame {
    std::uint32_t size, first, kept;
    bool keeps_s8 = false;

    constexpr std::uint32_t ra_at() const { return first + 16u * (kept + (keeps_s8 ? 1u : 0u)); }

    std::uint32_t open(Cpu &c) const {  // devuelve el sp nuevo
        li(c, sp, reg(c, sp) - size);
        const std::uint32_t base = reg(c, sp);
        st64(base + ra_at(), c.r[ra].d[0]);
        if (keeps_s8) st128(align16(base + first + 16u * kept), c.r[s8]);
        for (std::uint32_t i = 0u; i < kept; ++i) st128(align16(base + first + 16u * i), c.r[s0 + i]);
        return base;
    }
    bool close(Cpu &c) const {  // repone los registros y vuelve a quien llamo
        const std::uint32_t base = reg(c, sp);
        c.r[ra].d[0] = ld64(base + ra_at());
        if (keeps_s8) ld128(align16(base + first + 16u * kept), c.r[s8]);
        for (std::uint32_t i = 0u; i < kept; ++i) ld128(align16(base + first + 16u * i), c.r[s0 + i]);
        return leave(c, size);
    }
};

// ---- Ayudantes del golpe (los usan fighter_damage_tasks.cpp, fighter_contact_tasks.cpp y fighter_hit_clean.cpp) ----

// Metodo +396 de la tabla virtual del luchador (en el juego, fighter_add_hp_002A5340): suma `f12` a la vida (negativo = danio).
std::uint32_t change_life_method(std::uint32_t fighter) {
    constexpr std::uint32_t kChangeLifeMethod = 396u;
    return ld32(ld32(fighter + luchador::tabla_virtual) + kChangeLifeMethod);
}

// combate::golpes_anulados del combate en curso: distinto de 0, los golpes no quitan vida ni dan cosmo o medidor.
std::uint32_t hits_disabled(const Cpu &c) { return ld8(current_combat(c) + combate::golpes_anulados); }

// Grupo del personaje para los factores especiales: 0 si el id es menor que 29, 1 de 29 a 37, 2 desde 38. Dentro del grupo 0 los factores
// solo valen para los ids 24 a 28 (is_u16_value_below_24_001D8690 da 0).
std::uint32_t character_group(Cpu &c, std::uint32_t character) {
    if (character < 29u) {
        cost(c, 2);
        return 0u;
    }
    const bool middle = character < 38u;
    cost(c, middle ? 5 : 4);
    return middle ? 1u : 2u;
}

// El valor esta en la lista? El original compara de a uno: 4 ciclos el primero, 3 cada uno de los que siguen y 2 si no es ninguno.
bool is_one_of(Cpu &c, std::uint32_t value, std::initializer_list<std::uint32_t> list) {
    cost(c, 1);
    for (const std::uint32_t candidate : list) {
        cost(c, 3);
        if (value == candidate) return true;
    }
    cost(c, 2);
    return false;
}

// Apoyado en el suelo: con el cuerpo o con los dos puntos de apoyo. Lo deja en v1. `may_switch`: en ese camino el original salta y ahi el juego puede
// cambiar de hilo, asi que quien llama pone el g.loop o el cut_point.
struct Footing {
    bool grounded, may_switch;
};
Footing check_footing(Cpu &c, std::uint32_t fighter) {
    const bool body = ld8(fighter + luchador::toca_suelo) != 0u;
    const bool point_a = body || ld8(fighter + luchador::apoyo_a_en_suelo) != 0u;
    const bool point_b = body || (point_a && ld8(fighter + luchador::apoyo_b_en_suelo) != 0u);
    const bool grounded = point_a && point_b;
    leave_in_v1(c, grounded ? 1u : 0u);
    cost(c, body ? 5 : !point_a ? 8 : grounded ? 10 : 11);
    return {grounded, body || !grounded};
}

// Lo que un estado_luchador lleva de una copia a otra ademas de los datos del ataque y del registro de la pelea. Lo usan fighter_status_copy_gauge_fields_002B4850 y participant_copy_0027AFE0.
// MOD-HOOK: lo que un luchador conserva al pasar de un estado a otro. Un dato nuevo del estado que tenga que viajar con el va aca.
struct StatusCopy {
    static constexpr std::uint32_t kEffects = 18u, kEffectBytes = 8u;
    static constexpr std::uint32_t kHalf80 = 80u;  // no se sabe que es, y tampoco los que van aca abajo con su numero
    Guest &g;
    std::uint32_t to, from;

    void halves(std::initializer_list<std::uint32_t> fields) const { for (const std::uint32_t at : fields) g.write16(to + at, g.read16(from + at)); }
    void words(std::initializer_list<std::uint32_t> fields) const { for (const std::uint32_t at : fields) g.write32(to + at, g.read32(from + at)); }
    void byte(std::uint32_t at) const { g.write8(to + at, g.read8(from + at)); }

    void life_and_gauges() const {
        halves({kHalf80, estado_luchador::nivel_cosmo, 84u, estado_luchador::nivel_medidor});
        words({estado_luchador::vida_max, estado_luchador::vida, estado_luchador::cosmo, estado_luchador::cosmo_al_iniciar_bba, estado_luchador::medidor, estado_luchador::medidor_anterior,
               estado_luchador::danio_acumulado});
        byte(116u);
        halves({118u});
        words({120u});
        g.cycles(31);
    }
    void effect(std::uint32_t number) const {
        const std::uint32_t slot = estado_luchador::efectos + kEffectBytes * number;
        words({slot, slot + 4u});
        g.cycles(8);
    }
    void factors_and_times() const {
        words({estado_luchador::factor_danio_infligido, estado_luchador::factor_danio_recibido, 276u, 280u, 284u, 288u, estado_luchador::medidor_pendiente});
        byte(296u);
        halves({298u, 300u, estado_luchador::contador_veces_victima});
        words({estado_luchador::tiempo_sin_vida});
        g.cycles(27);
    }
};

// ---- El azar ----

// Una tarea apunta tres veces a su tabla virtual: entera y desde las partes que heredan sus dos bases.
void set_task_tables(Guest &g, std::uint64_t task, std::uint32_t table) {
    g.write32(task + 56u, table);
    g.write32(task + 20u, table + 8u);
    g.write32(task + 36u, table + 20u);
}

// Un entero sin signo a decimal. Los que no entran con signo pasan por la mitad, como hace el compilador del juego.
Float unsigned_to_float(Guest &g, std::uint64_t value) {
    if (i64(value) >= 0) {
        g.cycles(3);
        return Guest::from_int(u32(value));
    }
    g.cycles(7);
    const Float half = Guest::from_int(u32(value) >> 1 | u32(value & 1u));
    return g.add(half, half);
}

// Numero del generador (32 bits sin signo) llevado a [0, 1]. Con el bit alto prendido, el juego lo parte al medio sin perder el ultimo bit, lo convierte y lo duplica.
Float random_unit(Guest &g, std::uint64_t drawn) {
    constexpr Float kTwoTo32{0x4F800000u};
    if (i64(drawn) >= 0) {
        g.cycles(3);
        return g.div(Guest::from_int(u32(drawn)), kTwoTo32);
    }
    const std::uint64_t half = word(u32(drawn) >> 1) | (drawn & 1u);
    leave_in_v1(*g.c, half);
    const Float converted = Guest::from_int(u32(half));
    g.cycles(7);
    return g.div(g.add(converted, converted), kTwoTo32);
}

// ---- Ayudantes de las reacciones (guardia, tambaleo y salir despedido) ----

// Campos del luchador que todavia no tienen nombre seguro.
constexpr std::uint32_t kSoundOwner = 7120u;  // su equipo (16 bits altos) y su lugar en el, o -1 sin equipo: con eso el banco distingue de quien es un sonido que se sostiene
constexpr std::uint32_t kMotionByte = 1760u;  // fighter_play_motion_002A6AA0 lo deja en 1 y las entradas a una accion lo vuelven a 0; no se sabe quien lo lee
constexpr std::uint32_t kByte16984 = 16984u;  // lo borran las entradas a una accion; lo lee fighter_update_0029FC50 si hay rival
constexpr std::uint32_t kByte16990 = 16990u;  // lo borra cada cuadro en el aire
constexpr std::uint32_t kByte1761 = 1761u;    // las entradas a un lanzamiento lo ponen en 1; no se sabe quien lo lee
constexpr std::uint32_t kHalf16964 = 16964u;  // la lee la rutina que mueve al luchador: con ella en 1 baja aparte de vel_y, con la velocidad de +16832
constexpr std::uint32_t kExtraFall = 16832u;  // esa otra velocidad de bajada
constexpr std::uint32_t kLyingRadius = 17105u;  // en 1 (golpe contra el suelo y tendido), el choque contra el escenario usa el radio de +104 y no kStageRadius
constexpr std::uint32_t kByte17104 = 17104u;    // se prende con el anterior; no se sabe quien lo lee
constexpr std::uint32_t kStageRadius = 17076u;  // a que distancia de la pared choca (5 en el aire, 0,2 pegado a ella); lo lee fighter_update_motion_002A24B0

// El tiempo invulnerable sube hasta `limit`, sin acortar uno mas largo; si `limit` es 0, se borra (y ahi el original salta: true = falta el g.loop). Deja
// en f0 lo que habia, o 0 si se borro.
bool extend_invulnerable(Guest &g, std::uint32_t fighter, Float limit) {
    const std::uint32_t timer = fighter + luchador::tiempo_invulnerable;
    if (equal(*g.c, kZero, limit)) {
        leave_in_f0(*g.c, kZero);
        g.write_float(timer, kZero);
        g.cycles(2);
        return true;
    }
    const Float current = g.read_float(timer);
    const bool longer = less(*g.c, current, limit);
    leave_in_f0(*g.c, current);
    if (longer) g.write_float(timer, limit);
    g.cycles(longer ? 5 : 4);
    return false;
}

// fighter_raise_or_clear_invulnerable_time_002A4B50(a0 = luchador, f12 = cuadros): lo mismo que extend_invulnerable, para quien lo llama desde afuera.
bool fighter_raise_or_clear_invulnerable_time_002A4B50(Cpu &c) {
    Guest g{&c, 0u};
    const std::uint32_t timer = argument(c, 0) + luchador::tiempo_invulnerable;
    const Float limit = float_argument(c);
    leave_in_f0(c, kZero);
    cost(c, 5);
    if (equal(c, kZero, limit)) {
        g.write_float(timer, kZero);
        cost(c, 2);
        if (cut_point(c, 0x002A4B78u)) return true;
        cost(c, 4);
        return return_nothing(c);
    }
    const Float current = g.read_float(timer);
    leave_in_f0(c, current);
    const bool longer = less(c, current, limit);
    if (longer) g.write_float(timer, limit);
    cost(c, longer ? 9 : 6);
    return return_nothing(c);
}

// Efectos de estado que frenan el tiempo del luchador (indices en estado_luchador::efectos).
constexpr std::uint32_t kEffectSlow10 = 10u, kEffectSlow11 = 11u, kEffectSlow15 = 15u;

// Para las funciones limpias: frena el paso del cuadro, que esta en f20, segun los efectos. El 11 le gana al 10, y el 15 se suma a cualquiera de los dos.
// Devuelve false si hubo un corte: hay que salir con `return true`. `at`: los puntos de retorno del original.
struct SlowStepReturns {
    std::uint32_t slow_11, slow_10, scaled, slow_15;
};
bool slow_step(Cpu &c, std::uint32_t depth, std::uint32_t fighter, const SlowStepReturns &at) {
    Guest g{&c, depth};
    std::uint32_t &step = c.f[20];
    const auto slow_down = [&](std::uint32_t scale) { step = g.mul(Float{step}, g.read_float(scale)).bits; };
    const auto affected = [&] { return c.r[v0].d[0] != 0u; };
    const std::uint32_t status = fighter + luchador::estado;
    if (!call_game(c, depth, fn::fighter_status_has_effect_002B3C50, at.slow_11, status, kEffectSlow11)) return false;
    cost(c, 2);
    if (affected()) {
        slow_down(dato::escala_tiempo_efecto_11);
        cost(c, 3);
    } else {
        cost(c, 3);
        if (!call_game(c, depth, fn::fighter_status_has_effect_002B3C50, at.slow_10, status, kEffectSlow10)) return false;
        cost(c, 2);
        if (affected()) {
            slow_down(dato::escala_tiempo_efecto_10);
            cost(c, 4);
        }
        if (cut_point(c, at.scaled)) return false;
    }
    cost(c, 3);
    if (!call_game(c, depth, fn::fighter_status_has_effect_002B3C50, at.slow_15, status, kEffectSlow15)) return false;
    cost(c, 2);
    if (affected()) {
        slow_down(dato::escala_tiempo_efecto_15);
        cost(c, 3);
    }
    return true;
}

// El tiempo propio del luchador vuelve a la escala normal: sin freno por impacto ni otro pedido.
void reset_time_scale(std::uint32_t fighter) {
    st32(fighter + luchador::duracion_escala_tiempo, 0u);
    st32(fighter + luchador::escala_tiempo_pedida, 0u);
    st8(fighter + luchador::escala_tiempo_aplicada, 0u);
    st32(fighter + luchador::escala_tiempo, kOne.bits);
}

// Copia en `frame + rotation` y en `frame + copy` hacia donde mira un nodo (su matriz sin la posicion), para girar con ella un desplazamiento. Devuelve
// false si hubo un corte. `at`: los puntos de retorno del original.
struct NodeRotationReturns {
    std::uint32_t matrix, position, origin, copy;
};
bool copy_node_rotation(Cpu &c, std::uint32_t depth, std::uint32_t node, std::uint32_t frame, std::uint32_t rotation, std::uint32_t copy,
                        const NodeRotationReturns &at) {
    if (!call_game(c, depth, fn::mat4_copy_00137CA0, at.matrix, frame + rotation, node)) return false;
    cost(c, 2);
    if (!call_game(c, depth, fn::get_address_at_offset_48_00145530, at.position, frame + rotation)) return false;
    cost(c, 2);
    if (!call_game(c, depth, fn::vec4_set_origin_00145500, at.origin, c.r[v0].d[0])) return false;
    cost(c, 3);
    return call_game(c, depth, fn::mat4_copy_00137CA0, at.copy, frame + copy, frame + rotation);
}
// Copia hacia donde mira una matriz (sus ejes, sin la posicion) en un nodo. Deja en f0 el ultimo valor.
void copy_axes(Cpu &c, std::uint32_t from, std::uint32_t node) {
    for (std::uint32_t axis = 0u; axis < 3u; ++axis)
        for (std::uint32_t row = 0u; row < 3u; ++row) st32(node + 16u * row + 4u * axis, ld32(from + 16u * row + 4u * axis));
    leave_in_f0(c, Float{ld32(from + 40u)});
}

// position += offset, en x, y, z. Deja en f0 la z.
void move_by(Cpu &c, std::uint32_t position, std::uint32_t offset) {
    for (const std::uint32_t axis : {0u, 4u, 8u}) {
        const Float moved = add(c, Float{ld32(position + axis)}, Float{ld32(offset + axis)});
        st32(position + axis, moved.bits);
        leave_in_f0(c, moved);
    }
}

// La carga del Big Bang Attack, desde luchador::bba_personaje: cuanto lleva, hace cuantos cuadros solto el boton, si lo sostiene, si lo sostenia en el cuadro anterior y a que
// nivel llego. Los dos ultimos lugares con nombre son luchador::tecnicas_bloqueadas (mientras carga no hay tecnicas) y luchador::bba_pedido.
constexpr std::uint32_t kChargeAmount = 4u, kChargeReleased = 8u, kChargeHeld = 12u, kChargeWasHeld = 13u, kChargeLevel = 14u;

// En cada cuadro de una reaccion larga: pierde lo que tenia cargado para el Big Bang Attack, y puede volver a usar tecnicas.
void clear_requests(std::uint32_t fighter) {
    st32(fighter + luchador::bba_personaje + kChargeAmount, 0u);
    st32(fighter + luchador::bba_personaje + kChargeReleased, 0u);
    st8(fighter + luchador::tecnicas_bloqueadas, 0u);
    st8(fighter + luchador::bba_personaje + kChargeWasHeld, 0u);
    st16(fighter + luchador::bba_pedido, 0u);
}

// Ningun primer plano pedido, con los valores de fabrica del proximo.
void clear_closeup_request(std::uint32_t fighter) {
    constexpr std::uint32_t kNoCloseup = 0xFFFFu;
    constexpr Float kParameterF16{f32(0.01f)};
    st16(fighter + luchador::primer_plano_id, kNoCloseup);
    st16(fighter + luchador::primer_plano_duracion, 0u);
    st8(fighter + luchador::primer_plano_pedido, 1u);
    st32(fighter + luchador::primer_plano_parametro_f12, 0u);
    st32(fighter + luchador::primer_plano_parametro_f13, 0u);
    st32(fighter + luchador::primer_plano_dur_escala, ld32(dato::primer_plano_freno_duracion_de_fabrica));
    st32(fighter + luchador::primer_plano_escala_tiempo, ld32(dato::primer_plano_freno_escala_de_fabrica));
    st8(fighter + luchador::primer_plano_corte_final, 1u);
    st32(fighter + luchador::primer_plano_parametro_f16, kParameterF16.bits);
    for (const std::uint32_t at : {luchador::primer_plano_giro_b, luchador::primer_plano_vel_distancia, luchador::primer_plano_vel_altura}) st32(fighter + at, 0u);
}

// El objeto que el luchador tiene en la mano. Al empezar una reaccion lo suelta: forward_field3392_slot68_001F9EA0(object + kHeldObjectBody, luchador, id) y
// despues forget_held_object. `object` 0: no hay nada que soltar.
constexpr std::uint32_t kHeldObjectBody = 192u;
struct HeldObject {
    std::uint32_t id, object;
};
HeldObject held_object(Cpu &c, std::uint32_t fighter) {
    const std::uint32_t id = ld16(fighter + luchador::id_objeto_adjunto);
    const std::uint32_t object = id != 0u ? ld32(fighter + luchador::objeto_adjunto) : 0u;
    cost(c, id == 0u ? 3 : object == 0u ? 6 : 9);
    return {id, object};
}
void forget_held_object(Cpu &c, std::uint32_t fighter) {
    st16(fighter + luchador::id_objeto_adjunto, 0u);
    st32(fighter + luchador::objeto_adjunto, 0u);
    cost(c, 2);
}

// El decimal como entero sin signo (de 2^31 en adelante, sin el bit de arriba, que quien llama siempre recorta).
std::uint32_t to_whole(Cpu &c, Float value) {
    constexpr Float kTwoTo31{0x4F000000u};
    const bool big = less_or_equal(c, kTwoTo31, value);
    cost(c, big ? 13 : 10);
    return fp::cvt_w_s(big ? fp::ee::sub(c.fcr31, value.bits, kTwoTo31.bits) : value.bits);
}
// Recortado a 16 bits: asi guarda los puntos el registro de la pelea.
std::uint32_t to_u16_points(Cpu &c, Float value) { return to_whole(c, value) & 0xFFFFu; }

// En los primeros cuadros de la embestida y de la carrera no se puede cubrir y se conservan las pistas del movimiento. Compara cuadros enteros.
bool before_guard_allowed(Cpu &c, Float action_time) {
    const Float frames = Guest::from_int(to_u16_points(c, action_time)), limit = Guest::from_int(ld16(dato::embestida_cuadros_sin_guardia));
    cost(c, 15);
    return less(c, frames, limit);
}

constexpr std::uint32_t kNoBigBang = 0xFFFFu;  // luchador::bba_al_impactar: el golpe no abre ninguno

// Un luchador anotado en una palabra (equipo en los 16 bits altos, lugar en los bajos), como lo pide team_get_fighter_raw_0028A550.
struct FighterSlot {
    std::uint32_t team, index;
};
constexpr std::uint32_t kTeamBytes = 132u;  // lo que ocupa un equipo desde combate::equipos
// El luchador en juego de un equipo, o 0 si no tiene. Deja en v1 su lugar (-1 sin ninguno).
std::uint32_t active_fighter(Cpu &c, std::uint32_t team) {
    constexpr std::uint32_t kMembers = 64u, kActive = 128u;
    const std::int16_t slot = i16(ld16(team + kActive));
    leave_in_v1(c, u64(i64(slot)));
    cost(c, slot == -1 ? 2 : 3);
    return slot == -1 ? 0u : ld32(team + kMembers + 4u * u32(i32(slot)));
}
FighterSlot fighter_slot(const Cpu &c, std::uint32_t packed) {
    return {current_combat(c) + combate::equipos + (packed >> 16) * kTeamBytes, packed & 0xFFFFu};
}

// Datos del ataque que hizo contacto: los de un golpe suelto (un proyectil) van en el propio golpe; los del cuerpo a cuerpo, en quien pega.
std::uint32_t attack_data(std::uint32_t loose_hit, std::uint32_t attacker) {
    return loose_hit != 0u ? loose_hit + objeto_golpe::estado_ataque : attacker + luchador::estado;
}

// Valores de estado_luchador::ataque_freno_activo: a quien le frena el tiempo el impacto. Con cualquier otro, a los dos.
constexpr std::uint32_t kSlowOnlyAttacker = 0u;  // la victima lo mira en fighter_start_hit_reaction_002A5C80
constexpr std::uint32_t kSlowOnlyVictim = 1u;    // el que pega, en fighter_apply_contact_cosmo_time_scale_0029F7F0

// Copia a la pila los 72 bytes de datos del ataque: la victima puede cambiar los originales antes de que se terminen de usar. false = no volvio.
bool copy_attack(Cpu &c, std::uint32_t depth, std::uint32_t from, std::uint32_t to, std::uint32_t back) {
    for (const std::uint32_t at : {0u, 4u, 8u, 12u, 16u}) st32(to + at, ld32(from + at));
    for (const std::uint32_t at : {20u, 22u, 24u}) st16(to + at, ld16(from + at));
    cost(c, 19);
    if (!call_game(c, depth, fn::vec4_assign_with_origin_first_0016AA80, back, to + estado_luchador::ataque_vector, from + estado_luchador::ataque_vector))
        return false;
    for (const std::uint32_t at : {48u, 52u, 64u}) st32(to + at, ld32(from + at));
    for (const std::uint32_t at : {56u, 58u, 60u, 68u}) st16(to + at, ld16(from + at));
    for (const std::uint32_t at : {70u, 71u}) st8(to + at, ld8(from + at));
    cost(c, 22);
    return true;
}

// ---- El tiempo de la pelea, los metodos de un luchador y sus mensajes ----

constexpr std::uint32_t kPhaseClock = 108u;  // del combate: float; cuadros desde que termino la carga (los suma battle_update_00281200)

// Metodos de la tabla virtual de un luchador (luchador::tabla_virtual), los que se le piden a todo un equipo.
struct FighterMethod {
    static constexpr std::uint32_t kForgetRival = 0u;  // no esta en la tabla: es fighter_clear_rival_and_codes_002B0A90
    static constexpr std::uint32_t kIsReady = 48u, kEnterFight = 52u;                                          // si ya se cargo; y (equipo, lugar): entra a la pelea
    static constexpr std::uint32_t kUpdateMotion = 76u, kNotePlace = 80u, kUpdate = 84u, kCloseAttack = 88u;  // lo de cada cuadro
    static constexpr std::uint32_t kCanFight = 92u, kIsAlive = 96u;                                            // el primero tambien dice que si de quien acaba de caer
};

// Una lista con lugares reservados al crearla: cuantos son (16 bits), donde estan y cuantos hay ocupados (16 bits).
namespace lista_fija {
constexpr std::uint32_t cuantos = 0u, lugares = 4u, ocupados = 8u;
}  // namespace lista_fija

// Un mensaje de un luchador a otro de su equipo (36 bytes), que espera en una lista_fija hasta que vence: a quien (el lugar en el equipo), cuando vence y cuando se envio, en cuadros de
// pelea (kPhaseClock). De los demas datos no se sabe que son: se copian enteros.
namespace registro_pendiente {
constexpr std::uint32_t clase = 0u, segundo = 2u, lugar = 4u, datos = 6u, decimal = 24u, vence = 28u, enviado = 32u, bytes = 36u;
constexpr std::uint32_t libre = 0xFFFFu, segundo_libre = 0xFFFEu;  // clase y lugar cuando no hay ninguno, y segundo
}  // namespace registro_pendiente

// ---- Datos del ataque en el estado ----

void store_origin(std::uint32_t vector) {  // (0, 0, 0, 1)
    st32(vector, 0u);
    st32(vector + 4u, 0u);
    st32(vector + 8u, 0u);
    st32(vector + 12u, f32(1.0f));
}

// Lo detiene: la velocidad queda en (0, 0, 0). `scratch`: donde el original arma el vector, en la pila. Deja en f0 la cuarta componente y en v1 un 0.
void stand_still(Cpu &c, std::uint32_t fighter, std::uint32_t scratch) {
    store_origin(scratch);
    Guest{&c, 0u}.copy128(scratch, fighter + luchador::vel_x, v1);
    const Float still_w{ld32(reg(c, gp) - gp_::velocidad_w_inicial_luchador)};
    st32(fighter + luchador::vel_w, still_w.bits);
    leave_in_f0(c, still_w);
}

// Apoya los dos pies al empezar una accion.
void plant_feet(std::uint32_t fighter) {
    for (const std::uint32_t foot : {luchador::apoyo_a, luchador::apoyo_b, luchador::apoyo_a_marca, luchador::apoyo_b_marca}) st8(fighter + foot, 1u);
}

// Deja los datos del ataque como de fabrica (menos el estado alterado): sin danio, efecto ni sonidos, velocidades y freno en 1.0. `scratch` es donde el original arma el
// vector (0, 0, 0, 1) en su pila.
void write_default_attack(Cpu &c, std::uint32_t status, std::uint32_t scratch) {
    constexpr std::uint32_t kOneBits = f32(1.0f);
    const Float stagger{fp::cvt_s_w(ld16(dato::ataque_tambaleo_de_fabrica))};
    st32(status + estado_luchador::ataque_danio, 0u);
    st32(status + 4u, kOneBits);
    st32(status + 12u, kOneBits);
    st32(status + estado_luchador::ataque_duracion_tambaleo, stagger.bits);
    st16(status + estado_luchador::ataque_efecto, 0u);
    st16(status + estado_luchador::ataque_sonido, 0u);
    st16(status + estado_luchador::ataque_sonido_banco2, 0u);
    store_origin(scratch);
    store_origin(align16(status + estado_luchador::ataque_vector));
    st32(status + estado_luchador::ataque_freno_escala, kOneBits);
    st32(status + estado_luchador::ataque_freno_duracion, 0u);
    st16(status + estado_luchador::ataque_freno_activo, 0u);
    st16(status + estado_luchador::ataque_id_objeto_adjunto, 0u);
    st16(status + estado_luchador::ataque_tipo_bloqueo, 0u);
    st8(status + estado_luchador::ataque_quita_vida_en_guardia, 0u);
    st8(status + 71u, 1u);
    leave_in_f0(c, stagger);
}

// fighter_status_reset_attack_002B4D00(a0 = estado): borra los datos del ataque.
// MOD-HOOK: valores de fabrica de un ataque: lo que un golpe no define queda asi (write_default_attack).
bool fighter_status_reset_attack_002B4D00(Cpu &c) {
    const std::uint32_t status = argument(c, 0);
    write_default_attack(c, status, reg(c, sp) - 16u);
    st16(status + estado_luchador::ataque_estado_alterado, 0u);
    st32(status + estado_luchador::ataque_estado_duracion, 0u);
    leave_in_v1(c, 1u);
    cost(c, 34);
    return return_nothing(c);
}

// fighter_status_initialize_fields_and_gauges_002B4BD0(a0 = estado): estado recien creado: ataque de fabrica, vida maxima 100 y, al final, lo mismo
// que al empezar una ronda (fighter_status_initialize_gauges_002B49A0). Devuelve el estado.
// MOD-HOOK: vida maxima con la que nace un luchador (100.0).
bool fighter_status_initialize_fields_and_gauges_002B4BD0(Cpu &c, std::uint32_t depth) {
    constexpr OriginalFrame kFrame{48u, 0u, 1u};
    const std::uint32_t status = argument(c, 0);
    const std::uint32_t frame = kFrame.open(c);
    std::uint64_t &kept_status = c.r[s0].d[0];
    kept_status = c.r[a0].d[0];

    store_origin(status + estado_luchador::ataque_vector);  // el original lo escribe dos veces; la segunda, redondeando la direccion a 16
    write_default_attack(c, status, frame + 32u);
    st32(status + 8u, f32(1.0f));
    st32(status + estado_luchador::vida_max, f32(100.0f));
    st16(status + 298u, 0u);
    st32(status + estado_luchador::tabla_virtual_registro, dato::tv_registro_combate);
    st8(status + estado_luchador::registro_combate, 0u);
    cost(c, 47);
    if (!call_game(c, depth, fn::fighter_status_initialize_gauges_002B49A0, 0x002B4CA8u, kept_status)) return true;
    c.r[v0].d[0] = kept_status;
    cost(c, 5);
    return kFrame.close(c);
}

// copy_status_gauge_fields_between_structs_0027B290(a0 = destino, a1 = origen): copia los 72 bytes de datos de un ataque (los campos ataque_* de estado_luchador) y
// devuelve el destino. El nombre engania: no copia el medidor.
bool copy_status_gauge_fields_between_structs_0027B290(Cpu &c) {
    const std::uint32_t to = argument(c, 0), from = argument(c, 1);
    for (const std::uint32_t at : {estado_luchador::ataque_danio, estado_luchador::ataque_velocidad_horizontal, estado_luchador::ataque_frenado_horizontal,
                                   estado_luchador::ataque_velocidad_subida, estado_luchador::ataque_duracion_tambaleo})
        st32(to + at, ld32(from + at));
    for (const std::uint32_t at : {estado_luchador::ataque_efecto, estado_luchador::ataque_sonido, estado_luchador::ataque_sonido_banco2}) st16(to + at, ld16(from + at));
    Guest{&c, 0u}.copy128(from + estado_luchador::ataque_vector, to + estado_luchador::ataque_vector, t3);
    for (const std::uint32_t at : {estado_luchador::ataque_freno_escala, estado_luchador::ataque_freno_duracion}) st32(to + at, ld32(from + at));
    for (const std::uint32_t at : {estado_luchador::ataque_freno_activo, estado_luchador::ataque_id_objeto_adjunto, estado_luchador::ataque_estado_alterado})
        st16(to + at, ld16(from + at));
    const Float ailment_time{ld32(from + estado_luchador::ataque_estado_duracion)};
    st32(to + estado_luchador::ataque_estado_duracion, ailment_time.bits);
    st16(to + estado_luchador::ataque_tipo_bloqueo, ld16(from + estado_luchador::ataque_tipo_bloqueo));
    const std::uint32_t keeps_fall = ld8(from + estado_luchador::ataque_conserva_caida);
    st8(to + estado_luchador::ataque_quita_vida_en_guardia, ld8(from + estado_luchador::ataque_quita_vida_en_guardia));
    st8(to + estado_luchador::ataque_conserva_caida, keeps_fall);
    leave_in_f0(c, ailment_time);
    leave_in_v1(c, keeps_fall);
    c.r[v0].d[0] = c.r[a0].d[0];
    cost(c, 38);
    return return_nothing(c);
}

// ---- Preguntas al estado ----

// fighter_status_dead_time_below_limit_002B47C0(a0 = estado): 1 si tiene vida o se quedo sin ella hace menos de dato::limite_tiempo_sin_vida (110 cuadros): todavia
// puede levantarse. 0 si ya paso ese tiempo.
// MOD-HOOK: cuanto tiempo hay para resucitar: dato::limite_tiempo_sin_vida.
bool fighter_status_dead_time_below_limit(Cpu &c) {
    const std::uint32_t status = argument(c, 0);
    leave_in_f0(c, kZero);
    if (!less_or_equal(c, Float{ld32(status + estado_luchador::vida)}, kZero)) {
        cost(c, 9);
        return return_word(c, 1u);
    }
    const Float limit{ld32(dato::limite_tiempo_sin_vida)};
    leave_in_f0(c, limit);
    const bool in_time = less(c, Float{ld32(status + estado_luchador::tiempo_sin_vida)}, limit);
    cost(c, in_time ? 15 : 16);
    return return_word(c, in_time ? 1u : 0u);
}

// fighter_status_gauge_will_fill_002B4220(a0 = estado): 1 si tiene vida y el medidor, con lo que falta sumarle (medidor_pendiente), llega al maximo.
// MOD-HOOK: cuando se da por lleno el medidor: dato::medidor_maximo (1000), el mismo que mira fighter_status_gauge_is_full_002B3D40.
bool fighter_status_gauge_will_fill(Cpu &c) {
    const std::uint32_t status = argument(c, 0);
    leave_in_f0(c, kZero);
    if (less_or_equal(c, Float{ld32(status + estado_luchador::vida)}, kZero)) {
        cost(c, 11);
        return return_word(c, 0u);
    }
    leave_in_v1(c, 0x00470000u);  // la mitad alta de la direccion del maximo
    const Float full{ld32(dato::medidor_maximo)};
    leave_in_f0(c, full);
    const Float total = add(c, Float{ld32(status + estado_luchador::medidor)}, Float{ld32(status + estado_luchador::medidor_pendiente)});
    const bool below = less(c, total, full);
    cost(c, below ? 19 : 18);
    return return_word(c, below ? 0u : 1u);
}

// fighter_status_cosmo_level_reaches_470050(a0 = estado), direccion 0x002B4340: 1 si el nivel de cosmo llega a dato::umbral_nivel_cosmo (2).
// MOD-HOOK: nivel de cosmo que se pide: dato::umbral_nivel_cosmo. Es un decimal: 1.5 pide lo mismo que 2.
bool fighter_status_cosmo_level_reaches_470050(Cpu &c) {
    const Float level = Guest::from_int(ld16(argument(c, 0) + estado_luchador::nivel_cosmo));
    const Float asked{ld32(dato::umbral_nivel_cosmo)};
    leave_in_v1(c, 0x00470000u);  // la mitad alta de la direccion del umbral
    leave_in_f0(c, asked);
    const bool below = less(c, level, asked);
    cost(c, below ? 14 : 13);
    return return_word(c, below ? 0u : 1u);
}

// fighter_status_set_effect_002B3CE0(a0 = estado, a1 = efecto, f12 = duracion en cuadros): enciende un efecto de estado. Si estaba puesto para siempre (duracion
// negativa) le deja esa duracion; si no, le pone la nueva, aunque sea mas corta que la que le quedaba.
// MOD-HOOK: duracion de cualquier efecto: f12. Una duracion negativa lo deja puesto hasta que alguien lo apague (fighter_status_clear_effect_002B3C30).
bool fighter_status_set_effect_002B3CE0(Cpu &c) {
    constexpr std::uint32_t kDuration = 4u;
    const std::uint32_t slot = effect_slot(argument(c, 0), c.r[a1].d[0]) + estado_luchador::efectos;
    st8(slot, 1u);
    leave_in_f0(c, kZero);
    leave_in_v1(c, word(slot));
    const bool permanent = less(c, Float{ld32(slot + kDuration)}, kZero);
    cost(c, 10);
    if (!permanent) {
        cost(c, 2);
        st32(slot + kDuration, c.f[12]);
        if (cut_point(c, 0x002B3D08u)) return true;
    }
    cost(c, 4);
    return return_nothing(c);
}

// step_effect_timers(a0 = estado, f12 = cuadros que pasaron), direccion 0x002B3C70: descuenta la duracion de los efectos de estado encendidos y apaga los que se terminan. Una duracion
// negativa es para siempre: no se toca.
// MOD-HOOK: cuantos efectos de estado hay: kEffects (la tabla estado_luchador::efectos llega justo hasta factor_danio_infligido). Un efecto dura mientras la cuenta no baje de 0.
bool step_effect_timers(Cpu &c) {
    constexpr std::uint32_t kEffects = 18u, kDuration = 4u;
    const std::uint32_t status = argument(c, 0);
    const Float step = float_argument(c);
    std::uint64_t &effect = c.r[a3].d[0];  // este y el 0 de f1 los busca el original si el hilo cambia en el corte
    effect = 0u;
    c.f[1] = kZero.bits;
    cost(c, 2);
    for (;;) {
        const std::uint32_t slot = effect_slot(status, effect) + estado_luchador::efectos;
        cost(c, 6);
        if (ld8(slot) != 0u) {
            Float left{ld32(slot + kDuration)};
            const bool forever = less(c, left, kZero);
            cost(c, 4);
            if (!forever) {
                left = Guest{&c, 0u}.sub(left, step);
                const bool over = less(c, left, kZero);
                st32(slot + kDuration, over ? kZero.bits : left.bits);
                cost(c, 4);
                if (over) {
                    st8(slot, 0u);
                    cost(c, 2);
                }
            }
            leave_in_f0(c, left);
        }
        ++effect;
        cost(c, 5);
        if (effect == kEffects) break;
        if (cut_point(c, 0x002B3C78u)) return true;
    }
    leave_in_v1(c, 0u);
    cost(c, 2);
    return return_nothing(c);
}

// step_timer_288(a0 = estado, f12 = cuadros que pasaron), direccion 0x002B4270: la espera antes de sumar al medidor lo ganado (medidor_pendiente). Devuelve 1, y lo anota en kReady,
// cuando se termina o si no hay espera y quedo algo por sumar. El que suma es hud_update_life_and_cosmo_gauges_00280A10.
// MOD-HOOK: para que el medidor suba en el acto, que devuelva 1 siempre que medidor_pendiente no sea 0.
bool step_timer_288(Cpu &c) {
    constexpr std::uint32_t kWait = 288u, kReady = 296u;  // del estado: float y byte; los borra hud_gauge_clear_drain_state_002B4300
    const std::uint32_t status = argument(c, 0);
    const Float wait{ld32(status + kWait)};
    std::uint64_t &ready = c.r[v0].d[0];
    ready = 0u;
    const bool no_wait = equal(c, kZero, wait);
    cost(c, 6);
    if (no_wait) {
        const Float pending{ld32(status + estado_luchador::medidor_pendiente)};
        leave_in_f0(c, pending);
        const bool nothing = equal(c, kZero, pending);
        cost(c, 4);
        if (!nothing) {
            ready = 1u;
            cost(c, 2);
        }
        if (cut_point(c, 0x002B42A4u)) return true;
    } else {
        const Float left = Guest{&c, 0u}.sub(wait, float_argument(c));
        leave_in_f0(c, left);
        const bool over = less(c, left, kZero);
        st32(status + kWait, over ? kZero.bits : left.bits);
        cost(c, 5);
        if (over) {
            ready = 1u;
            cost(c, 2);
        }
    }
    st8(status + kReady, u8(u32(ready)));
    cost(c, 4);
    return return_nothing(c);
}

constexpr std::uint32_t kGaugeSteps = 7u;  // umbrales de dato::umbrales_nivel_medidor
constexpr std::uint32_t kCosmoSteps = 5u;  // umbrales de dato::umbrales_nivel_cosmo
constexpr std::uint32_t kFullGaugeCosmoLevel = 4u;  // nivel de cosmo con el medidor lleno

// Si el decimal de `value_at` llega al umbral `step` de una tabla de enteros de 16 bits. f0 queda con el decimal y v1 con el umbral.
bool reaches_step(Cpu &c, std::uint32_t value_at, std::uint32_t table, std::uint32_t step) {
    const std::uint32_t threshold = ld16(table + 2u * step);
    const Float value{ld32(value_at)};
    leave_in_v1(c, threshold);
    leave_in_f0(c, value);
    cost(c, 13);
    return !less(c, value, Float{fp::cvt_s_w(threshold)});
}

// nivel_medidor = cuantos umbrales alcanza el medidor. Se borra y se sube de a un escalon porque entre uno y otro el juego puede cambiar de
// hilo. raise_gauge_level devuelve si subio; hay que mirar los kGaugeSteps escalones.
void clear_gauge_level(Cpu &c, std::uint32_t status) {
    st16(status + estado_luchador::nivel_medidor, 0u);
    cost(c, 4);
}
bool raise_gauge_level(Cpu &c, std::uint32_t status, std::uint32_t step) {
    if (!reaches_step(c, status + estado_luchador::medidor, dato::umbrales_nivel_medidor, step)) return false;
    st16(status + estado_luchador::nivel_medidor, u16(ld16(status + estado_luchador::nivel_medidor) + 1u));
    cost(c, 4);
    return true;
}

// nivel_cosmo = cuantos umbrales seguidos alcanza el cosmo, o kFullGaugeCosmoLevel con el medidor lleno. raise_cosmo_level devuelve si hay que
// mirar el escalon siguiente.
bool gauge_is_full(Cpu &c, std::uint32_t status, Float full) {
    const Float gauge{ld32(status + estado_luchador::medidor)};
    leave_in_f0(c, gauge);
    cost(c, 4);
    return !less(c, gauge, full);
}
void set_full_gauge_cosmo_level(Cpu &c, std::uint32_t status) {
    leave_in_v1(c, kFullGaugeCosmoLevel);
    st16(status + estado_luchador::nivel_cosmo, u16(kFullGaugeCosmoLevel));
    cost(c, 3);
}
void clear_cosmo_level(Cpu &c, std::uint32_t status) {
    st16(status + estado_luchador::nivel_cosmo, 0u);
    cost(c, 4);
}
bool raise_cosmo_level(Cpu &c, std::uint32_t status, std::uint32_t step) {
    if (!reaches_step(c, status + estado_luchador::cosmo, dato::umbrales_nivel_cosmo, step)) return false;
    st16(status + estado_luchador::nivel_cosmo, u16(ld16(status + estado_luchador::nivel_cosmo) + 1u));
    const bool more = step + 1u < kCosmoSteps;
    leave_in_v1(c, more ? 1u : 0u);
    cost(c, 7);
    return more;
}

// fighter_status_set_cosmo_002B4580(a0 = estado, f12 = valor): fija el cosmo, entre 0 y kMost, y recalcula su nivel. Con el medidor lleno el nivel es siempre kFullGaugeCosmoLevel.
// MOD-HOOK: el tope del cosmo: kMost (200).
bool fighter_status_set_cosmo_002B4580(Cpu &c) {
    constexpr Float kMost{f32(200.0f)};
    const std::uint32_t status = argument(c, 0);
    Float cosmo = float_argument(c);
    cost(c, 5);
    if (less(c, cosmo, kZero)) {
        cosmo = kZero;
        cost(c, 1);
    }
    cost(c, 6);
    if (!less_or_equal(c, cosmo, kMost)) {
        cosmo = kMost;
        cost(c, 1);
    }
    st32(status + estado_luchador::cosmo, cosmo.bits);
    const Float full{ld32(dato::medidor_maximo)};
    cost(c, 3);
    if (gauge_is_full(c, status, full)) {
        leave_in_f0(c, full);
        set_full_gauge_cosmo_level(c, status);
        if (cut_point(c, 0x002B4650u)) return true;
    } else {
        clear_cosmo_level(c, status);
        for (std::uint32_t step = 0u; raise_cosmo_level(c, status, step); ++step) {
            if (cut_point(c, 0x002B45E0u)) {
                li(c, a2, dato::umbrales_nivel_cosmo);  // la traduccion los busca ahi
                li(c, a3, step + 1u);
                return true;
            }
        }
        if (ld16(status + estado_luchador::nivel_cosmo) == kCosmoSteps) cost(c, 1);
    }
    cost(c, 4);
    return return_nothing(c);
}

// ---- Tablas del danio, el cosmo y el medidor ----

// Un decimal de una tabla, por nivel (16 bits bajos de a0). El original deja en v0 la direccion leida y en v1 cuanto se corrio.
template <std::uint32_t kTable>
bool factor_by_level(Cpu &c) {
    const std::uint32_t offset = 4u * u16(reg(c, a0));
    li(c, v1, offset);
    li(c, v0, kTable + offset);
    cost(c, 7);
    return return_float(c, Float{ld32(kTable + offset)});
}
// Por nivel de cosmo, los usa fighter_compute_damage_002A5AF0: por cuanto se multiplica el danio que recibe la victima (de 1 a 0,8) y el que hace el atacante (de 1 a 2).
// MOD-HOOK: cuanto pesa el cosmo en el danio: las tablas dato::danio_factor_defensa_cosmo y dato::danio_factor_ataque_cosmo, un decimal por nivel (de 0 a 4).
constexpr auto defense_factor_by_cosmo_level_002B3710 = factor_by_level<dato::danio_factor_defensa_cosmo>;
constexpr auto attack_factor_by_cosmo_level_002B3730 = factor_by_level<dato::danio_factor_ataque_cosmo>;
// Por nivel del medidor, lo usa fighter_update_cosmo_002B43A0: por cuanto se multiplica el cosmo que se gana (de 1 a 2). Lo que se gasta no cambia.
// MOD-HOOK: que el cosmo suba mas rapido con el medidor cargado: la tabla dato::cosmo_factor_por_nivel_medidor, un decimal por nivel (de 0 a 6).
constexpr auto cosmo_gain_by_gauge_level_002B3750 = factor_by_level<dato::cosmo_factor_por_nivel_medidor>;

// gauge_factor_by_character_002B3770(a0 = personaje): por cuanto se multiplica el medidor que gana. Los personajes 24 en adelante no estan en la tabla: 1.
// MOD-HOOK: que tan rapido llena el medidor cada personaje: la tabla dato::factor_medidor_por_personaje, un decimal por personaje.
bool gauge_factor_by_character_002B3770(Cpu &c) {
    constexpr std::uint32_t kInTable = 24u;
    const std::uint32_t character = u16(reg(c, a0));
    if (character >= kInTable) {
        c.r[v0].d[0] = character;
        leave_in_v1(c, kOne.bits);
        cost(c, 8);
        return return_float(c, kOne);
    }
    const std::uint32_t at = dato::factor_medidor_por_personaje + 4u * character;
    leave_in_v1(c, 4u * character);
    li(c, v0, at);
    cost(c, 13);
    return return_float(c, Float{ld32(at)});
}

// fighter_get_heavy_hit_reaction_entry_002B3810(a0 = accion de tambaleo): donde esta la fila de ese tambaleo en dato::tabla_filas_ids_768, con la que un golpe fuerte manda a volar a quien
// ya estaba tambaleando. Con otra accion, la primera fila.
bool fighter_get_heavy_hit_reaction_entry_002B3810(Cpu &c) {
    constexpr std::uint32_t kFirst = accion_luchador::tambaleo_0, kRows = 11u, kRowBytes = 12u;
    const std::uint32_t action = u16(reg(c, a0));
    if (action < kFirst || action >= kFirst + kRows) {
        leave_in_v1(c, action);
        cost(c, action < kFirst ? 8 : 11);
        return return_word(c, dato::tabla_filas_ids_768);
    }
    const std::uint32_t offset = kRowBytes * (action - kFirst);
    leave_in_v1(c, offset);
    cost(c, 17);
    return return_word(c, dato::tabla_filas_ids_768 + offset);
}

// La fila de un mando en dato::tabla_mandos_luchador: por cada orden, la mascara de los botones que la dan. La usan los controles y las preguntas de fighter_input_tasks.cpp.
constexpr std::uint32_t kPadRow = 24u;
namespace pad_column {
constexpr std::uint32_t kRevive1 = 2u, kRevive2 = 4u, kGuard = 6u, kTechnique = 8u, kNextRival = 10u, kDropRival = 12u, kDash = 14u;
constexpr std::uint32_t kShortcuts = 16u;  // cuatro seguidas: los botones que dan varias ordenes a la vez (pad_apply_shortcut_button_combos_002AC340)
}  // namespace pad_column
std::uint32_t pad_row(std::uint32_t pad) { return dato::tabla_mandos_luchador + kPadRow * pad; }

// Los comandos: una mascara de lo que se le pide al mando, vista desde el luchador. La arma fighter_build_input_mask_from_flags_002ACC20 con los botones.
namespace command {
constexpr std::uint32_t kForward = 1u, kBack = 2u, kUp = 4u, kDown = 8u;  // la palanca
constexpr std::uint32_t kButton1 = 16u, kButton2 = 64u;  // columnas +2 y +4 de la fila del mando: juntos cargan cosmo y resucitan (pad_column::kRevive*)
constexpr std::uint32_t kGuard = 32u, kTechnique = 128u;  // columnas +6 y +8
constexpr std::uint32_t kUnused1 = 256u, kUnused2 = 512u;  // se pueden pedir, pero la mascara nunca los trae
constexpr std::uint32_t kButtons = kButton1 | kGuard | kButton2 | kTechnique;
}  // namespace command

// free_revive_gauge_002B3860(a0 = cuantas veces resucito ya): cuanto medidor se regala al resucitar gratis: 0, 50, 100 o 300. El original copia la lista a la pila y lee de ahi, sin mirar
// que el lugar exista: despues del cuarto lee lo que haya en la pila.
// MOD-HOOK: el premio de resucitar gratis: los cuatro numeros de gp_::medidor_por_revivir.
bool free_revive_gauge_002B3860(Cpu &c) {
    constexpr std::uint32_t kFrame = 16u, kListAt = 8u, kCount = 4u;
    const std::uint32_t list = reg(c, sp) - kFrame + kListAt;
    for (std::uint32_t i = 0u; i < kCount; ++i) {
        const std::uint32_t gauge = ld16(reg(c, gp) - gp_::medidor_por_revivir + 2u * i);
        st16(list + 2u * i, gauge);
        leave_in_v1(c, u64(i64(i16(gauge))));
    }
    li(c, sp, reg(c, sp));  // el original baja y sube la pila
    cost(c, 15);
    return return_unsigned(c, ld16(list + 2u * u16(reg(c, a0))));
}

// Puntos de corte de store_gauge_and_levels: a donde sigue el original si el juego cambia de hilo ahi.
struct GaugeCuts {
    std::uint32_t was_negative, was_over, next_gauge_step, gauge_raised, next_cosmo_step, full;
};

// Guarda `gauge` en el medidor, entre 0 y dato::medidor_maximo, y recalcula nivel_medidor y nivel_cosmo. Devuelve true si hubo un corte: el resto
// lo hace el original, que espera el estado en a0, la tabla en a2, el escalon en a3 y el maximo en f2.
bool store_gauge_and_levels(Cpu &c, std::uint32_t status, Float gauge, const GaugeCuts &at) {
    constexpr Float kEmpty{0u};
    Float full{};
    const auto cut = [&](std::uint32_t resume, std::uint32_t table, std::uint32_t step) {
        if (!cut_point(c, resume)) return false;
        c.f[2] = full.bits;
        li(c, a2, table);
        li(c, a3, step);
        return true;
    };

    st32(status + estado_luchador::medidor, gauge.bits);
    cost(c, 5);
    if (less(c, gauge, kEmpty)) {
        st32(status + estado_luchador::medidor, kEmpty.bits);
        cost(c, 2);
        if (cut(at.was_negative, 0u, 0u)) return true;
    }
    full = Float{ld32(dato::medidor_maximo)};
    cost(c, 7);
    if (!less_or_equal(c, Float{ld32(status + estado_luchador::medidor)}, full)) {
        st32(status + estado_luchador::medidor, full.bits);
        cost(c, 2);
        if (cut(at.was_over, 0u, 0u)) return true;
    }

    clear_gauge_level(c, status);
    for (std::uint32_t step = 0u; step < kGaugeSteps; ++step) {
        if (step > 0u && cut(at.next_gauge_step, dato::umbrales_nivel_medidor, step)) return true;
        if (raise_gauge_level(c, status, step) && cut(at.gauge_raised, dato::umbrales_nivel_medidor, step)) return true;
        cost(c, 5);
    }

    if (gauge_is_full(c, status, full)) {
        set_full_gauge_cosmo_level(c, status);
        return cut(at.full, 0u, 0u);
    }
    clear_cosmo_level(c, status);
    for (std::uint32_t step = 0u; raise_cosmo_level(c, status, step); ++step)
        if (cut(at.next_cosmo_step, dato::umbrales_nivel_cosmo, step + 1u)) return true;
    return false;
}

// fighter_status_set_gauge_count_levels_002B40B0(a0 = estado, f12 = valor): fija el medidor y recalcula sus niveles.
// MOD-HOOK: fija el medidor en un valor exacto (0 a dato::medidor_maximo) sin factores.
bool fighter_status_set_gauge_count_levels_002B40B0(Cpu &c) {
    constexpr GaugeCuts kCuts{0x002B40C4u, 0x002B40E0u, 0x002B40F0u, 0x002B4140u, 0x002B4174u, 0x002B41E0u};
    if (store_gauge_and_levels(c, argument(c, 0), float_argument(c), kCuts)) return true;
    cost(c, 4);
    return return_nothing(c);
}

// fighter_status_set_cosmo_and_levels_002B3AB0(a0 = estado, f12 = valor): como la anterior, y copia el medidor a medidor_anterior: el cuadro
// que viene no lo toma como recien llenado (fighter_update_0029FC50 compara los dos para lanzar la accion de medidor lleno).
bool fighter_status_set_cosmo_and_levels_002B3AB0(Cpu &c) {
    constexpr GaugeCuts kCuts{0x002B3AC4u, 0x002B3AE0u, 0x002B3AF0u, 0x002B3B40u, 0x002B3B74u, 0x002B3BE0u};
    const std::uint32_t status = argument(c, 0);
    if (store_gauge_and_levels(c, status, float_argument(c), kCuts)) return true;
    const Float gauge{ld32(status + estado_luchador::medidor)};
    st32(status + estado_luchador::medidor_anterior, gauge.bits);
    cost(c, 5);
    return return_float(c, gauge);
}

// ---- Los choques con el escenario ----

// Olvida los choques con el escenario que hay anotados en `state` (luchador::choque_escenario). `scratch`: donde el original arma el vector, en la pila. Devuelve false si hubo un corte.
struct ForgetContact {
    Reg index;  // donde la traduccion lleva la cuenta de las banderas, y por donde pasa el vector
    int cycles;
    std::uint32_t loop;
};
bool forget_stage_contact(Guest &g, std::uint32_t state, std::uint32_t scratch, const ForgetContact &at) {
    constexpr std::uint32_t kHead = 7u, kFlags = 14u, kPerTurn = 7u;  // siete bytes sueltos y catorce banderas
    constexpr std::uint32_t kNearest = 21u, kNearestB = 22u, kNone = 255u, kDirection = 32u, kCount = 48u;
    Cpu &c = *g.c;
    for (std::uint32_t i = 0u; i < kHead; ++i) g.write8(state + i, 0u);
    cost(c, at.cycles);
    for (std::uint32_t done = 0u; done < kFlags;) {
        for (std::uint32_t i = 0u; i < kPerTurn; ++i) g.write8(state + kHead + done + i, 0u);
        done += kPerTurn;
        c.r[at.index].d[0] = done;  // si el juego corta aca, la traduccion sigue desde este indice
        cost(c, 32);
        if (done < kFlags && cut_point(c, at.loop)) return false;
    }
    store_origin(scratch);
    g.write8(state + kNearest, kNone);
    g.write8(state + kNearestB, kNone);
    g.copy128(scratch, state + kDirection, at.index);
    g.write16(state + kCount, 0u);
    cost(c, 13);
    return true;
}

// ---- La figura del luchador despues de moverlo ----

// Copia una matriz de 16 decimales. El original pasa cada fila por estos registros, y despues los deja como estan.
void copy_matrix(Guest &g, std::uint32_t from, std::uint32_t to, const Reg (&through)[4]) {
    for (std::uint32_t row = 0u; row < 4u; ++row) g.copy128(from + 16u * row, to + 16u * row, through[row]);
}

// Pone la figura donde quedo el nodo, sin ninguna inclinacion. `fighter`: el registro donde sobrevive a las llamadas; `pose`: lugar para una matriz en el marco de pila; `at`: los puntos de
// retorno del original. Devuelve false si hubo un corte.
struct StandModelReturns {
    std::uint32_t ready, identity, placed, made;
};
bool stand_model(Cpu &c, std::uint32_t depth, const std::uint64_t &fighter, std::uint32_t frame, std::uint32_t pose, const StandModelReturns &at) {
    constexpr std::uint32_t kPlaceBodyMethod = 144u;  // de la tabla virtual del modelo: (modelo, matriz, 0)
    Guest g{&c, depth};
    // La matriz identidad de todo el juego: la arma el primero que la necesita.
    const bool ready = ld8(reg(c, gp) - gp_::bandera_matriz_estatica_iniciada) != 0u;
    cost(c, 3);
    if (!ready) {
        // Los primeros ocho van en f12 a f19; los otros ocho, en la pila, uno cada 8 bytes.
        constexpr Float kLastRows[] = {kZero, kZero, kOne, kZero, kZero, kZero, kZero, kOne};
        for (std::uint32_t i = 0u; i < 8u; ++i) g.write_float(frame + 8u * i, kLastRows[i]);
        cost(c, 20);
        if (!call_game(c, depth, fn::set_matrix_from_sixteen_floats_00322D30, at.made, dato::matriz_identidad_cacheada, kOne, kZero, kZero, kZero, kZero, kOne, kZero, kZero)) return false;
        st8(reg(c, gp) - gp_::bandera_matriz_estatica_iniciada, 1u);
        cost(c, 3);
        if (cut_point(c, at.ready)) return false;
    }
    cost(c, 2);
    if (!call_game(c, depth, fn::mat4_set_identity_00322CE0, at.identity, frame + pose)) return false;
    copy_matrix(g, dato::matriz_identidad_cacheada, frame + pose, {t0, a3, v1, v0});
    const std::uint32_t place_body = ld32(ld32(u32(fighter) + luchador::tabla_virtual_base_2) + kPlaceBodyMethod);
    cost(c, 16);
    return call_game(c, depth, place_body, at.placed, u32(fighter) + luchador::modelo, frame + pose, 0);
}

// Los 14 efectos que el luchador lleva colgados siguen a la figura. Devuelve false si hubo un corte.
bool update_hanging_effects(Cpu &c, std::uint32_t depth, const std::uint64_t &fighter, std::uint32_t back) {
    const bool invulnerable = !less_or_equal(c, Float{ld32(u32(fighter) + luchador::tiempo_invulnerable)}, kZero);
    cost(c, invulnerable ? 8 : 9);
    return call_game(c, depth, fn::fighter_update_14_attached_record_matrices_0028D350, back, u32(fighter) + luchador::modelo, invulnerable ? 1u : 0u);
}

// Las dos cosas. `back`: el primer punto de retorno (los demas estan a la misma distancia en todas las que terminan asi).
bool refresh_model(Cpu &c, std::uint32_t depth, const std::uint64_t &fighter, std::uint32_t frame, std::uint32_t pose, std::uint32_t back) {
    return call_game(c, depth, fn::object_copy_mat4_from_880_then_call_00156540, back, u32(fighter) + luchador::modelo) &&
           stand_model(c, depth, fighter, frame, pose, {back + 0xCu, back + 0x14u, back + 0x54u, back + 0xD0u}) && update_hanging_effects(c, depth, fighter, back + 0x78u);
}

// ---- Datos escritos en el codigo: indice de los efectos y lugar por personaje ----

// Los efectos que existen: el numero con el que los nombran los ataques y los guiones, y su indice en la lista de efectos. De 5000 para arriba son los
// comunes (indices 1 a 47); los demas, los propios (48 a 382). El orden es el de las comparaciones del original, y de el dependen los ciclos.
struct EffectIndex { std::uint16_t id, index; };
constexpr EffectIndex kEffectIndices[] = {
    {2312, 382}, {2311, 379}, {2310, 378}, {2309, 377}, {2308, 376}, {2307, 375}, {2306, 374}, {2305, 381}, {2304, 380}, {2303, 373},
    {2302, 372}, {2301, 371}, {2300, 370}, {2209, 366}, {2208, 369}, {2207, 364}, {2206, 363}, {2205, 368}, {2204, 367}, {2203, 362},
    {2202, 361}, {2201, 360}, {2200, 359}, {2110, 358}, {2109, 357}, {2108, 356}, {2107, 355}, {2106, 354}, {2105, 353}, {2104, 352},
    {2103, 351}, {2102, 350}, {2101, 349}, {2100, 348}, {2009, 345}, {2008, 344}, {2007, 343}, {2006, 347}, {2005, 346}, {2004, 340},
    {2003, 339}, {2002, 338}, {2001, 337}, {2000, 336}, {1915, 335}, {1914, 326}, {1913, 327}, {1912, 325}, {1911, 334}, {1910, 333},
    {1909, 332}, {1908, 331}, {1907, 330}, {1906, 329}, {1905, 328}, {1904, 324}, {1903, 323}, {1902, 322}, {1901, 321}, {1900, 320},
    {1814, 319}, {1813, 312}, {1812, 311}, {1811, 310}, {1810, 309}, {1809, 317}, {1808, 316}, {1807, 315}, {1806, 314}, {1805, 313},
    {1804, 308}, {1803, 318}, {1802, 307}, {1801, 306}, {1800, 305}, {1707, 304}, {1706, 303}, {1705, 302}, {1704, 301}, {1703, 300},
    {1702, 299}, {1701, 298}, {1710, 297}, {1700, 296}, {1618, 295}, {1617, 290}, {1616, 289}, {1615, 288}, {1614, 286}, {1613, 285},
    {1612, 284}, {1611, 292}, {1610, 291}, {1609, 293}, {1608, 287}, {1606, 283}, {1605, 282}, {1604, 281}, {1603, 280}, {1600, 279},
    {1516, 276}, {1515, 278}, {1514, 277}, {1513, 273}, {1512, 272}, {1511, 271}, {1510, 270}, {1509, 268}, {1508, 266}, {1507, 265},
    {1506, 264}, {1505, 263}, {1503, 274}, {1502, 269}, {1501, 275}, {1500, 267}, {1419, 262}, {1418, 261}, {1416, 247}, {1415, 253},
    {1414, 252}, {1413, 251}, {1412, 260}, {1411, 259}, {1410, 258}, {1409, 257}, {1408, 256}, {1407, 255}, {1406, 254}, {1405, 250},
    {1404, 249}, {1403, 248}, {1401, 246}, {1400, 245}, {1319, 244}, {1318, 243}, {1317, 242}, {1316, 241}, {1315, 240}, {1314, 239},
    {1313, 238}, {1312, 237}, {1311, 236}, {1310, 235}, {1309, 234}, {1308, 233}, {1307, 232}, {1306, 231}, {1305, 230}, {1304, 229},
    {1303, 228}, {1302, 227}, {1301, 226}, {1300, 225}, {1214, 219}, {1213, 224}, {1212, 223}, {1211, 222}, {1210, 221}, {1209, 220},
    {1208, 218}, {1207, 217}, {1206, 216}, {1205, 215}, {1204, 214}, {1203, 213}, {1202, 212}, {1201, 211}, {1200, 210}, {1114, 209},
    {1113, 208}, {1112, 206}, {1111, 205}, {1110, 204}, {1109, 203}, {1108, 202}, {1107, 201}, {1106, 200}, {1105, 207}, {1104, 199},
    {1103, 198}, {1102, 197}, {1101, 196}, {1100, 195}, {1017, 182}, {1016, 181}, {1015, 193}, {1014, 192}, {1013, 191}, {1012, 190},
    {1011, 189}, {1010, 188}, {1009, 187}, {1008, 186}, {1007, 185}, {1006, 184}, {1005, 183}, {1004, 180}, {1003, 179}, {1002, 178},
    {1001, 177}, {1000, 176}, {913, 175}, {912, 168}, {911, 168}, {910, 172}, {909, 171}, {908, 170}, {907, 173}, {906, 174},
    {904, 167}, {903, 166}, {902, 165}, {901, 164}, {900, 163}, {812, 162}, {811, 161}, {810, 160}, {809, 159}, {807, 158},
    {806, 157}, {805, 156}, {804, 155}, {803, 154}, {802, 153}, {801, 152}, {800, 151}, {711, 150}, {710, 149}, {709, 148},
    {708, 146}, {707, 144}, {706, 147}, {705, 145}, {703, 143}, {702, 142}, {701, 141}, {700, 140}, {614, 130}, {613, 134},
    {612, 133}, {611, 132}, {609, 138}, {608, 137}, {607, 136}, {606, 135}, {605, 131}, {604, 139}, {603, 129}, {602, 128},
    {601, 127}, {600, 126}, {511, 125}, {510, 124}, {509, 123}, {508, 122}, {507, 121}, {506, 120}, {505, 119}, {504, 118},
    {503, 117}, {502, 116}, {501, 115}, {500, 114}, {418, 109}, {417, 108}, {416, 107}, {415, 106}, {414, 113}, {413, 112},
    {412, 111}, {411, 110}, {410, 105}, {409, 104}, {408, 103}, {407, 102}, {405, 101}, {401, 100}, {400, 99}, {307, 93},
    {306, 92}, {305, 98}, {304, 97}, {303, 96}, {302, 95}, {301, 94}, {300, 91}, {215, 85}, {214, 90}, {213, 89},
    {212, 88}, {211, 87}, {210, 86}, {209, 84}, {208, 83}, {207, 82}, {206, 81}, {205, 80}, {204, 79}, {203, 78},
    {202, 77}, {201, 76}, {200, 75}, {109, 74}, {108, 73}, {107, 72}, {106, 71}, {105, 70}, {104, 69}, {103, 68},
    {102, 67}, {101, 66}, {100, 65}, {16, 64}, {15, 50}, {14, 52}, {13, 51}, {12, 63}, {11, 62}, {10, 61},
    {9, 60}, {8, 59}, {7, 58}, {6, 57}, {5, 56}, {4, 55}, {3, 54}, {2, 53}, {1, 49}, {0, 48},
    {5101, 47}, {5100, 46}, {5034, 29}, {5032, 31}, {5031, 30}, {5030, 28}, {5029, 27}, {5028, 26}, {5027, 25}, {5025, 24},
    {5024, 23}, {5023, 22}, {5022, 21}, {5020, 20}, {5019, 19}, {5017, 17}, {5015, 16}, {5012, 13}, {5011, 12}, {5010, 11},
    {5009, 10}, {5008, 9}, {5007, 8}, {5006, 7}, {5005, 6}, {5004, 5}, {5003, 4}, {5002, 3}, {5001, 2}, {5000, 1},
};

// FUN_00290440: indice (v0) del efecto numero a0, del que solo cuentan 16 bits; 65535 si no existe. Evidencia: traduccion. Confianza: alta.
bool lookup_effect_index_by_id_00290440(Cpu &c) {
    constexpr std::uint32_t kUnknown = 0xFFFFu, kCount = u32(std::size(kEffectIndices)), kFirstShared = 5000u;
    const std::uint32_t id = reg(c, a0) & 0xFFFFu;
    std::uint32_t place = 0u;
    bool after_zero = false;
    while (place < kCount && kEffectIndices[place].id != id) after_zero |= kEffectIndices[place++].id == 0u;
    const bool known = place < kCount;

    // Tres ciclos por comparacion, menos la del 0, que no necesita cargar ninguna constante; al salir, uno menos si es la primera o si no se encontro.
    const std::uint32_t compared = known ? place : kCount - 1u;
    cost(c, 7u + 3u * compared - (after_zero || id == 0u ? 1u : 0u) + (known && place != 0u ? 5u : 4u));

    // En v1 queda el ultimo numero que el original cargo ahi, que casi siempre es el buscado: los demas los compara en otros registros.
    std::uint32_t last = id;
    if (!known || id == 0u || id >= kFirstShared) last = 1u;
    else if (id == 16u) last = 100u;
    else if (id >= 2u && id <= 13u) last = 14u;
    li(c, v1, last);
    li(c, v0, known ? kEffectIndices[place].index : kUnknown);
    return leave(c);
}

// Lo que el juego tiene escrito en su codigo para cada personaje, por id: el centro (un vector) y el radio (un decimal) de la esfera con la que empuja a los demas. Los copia al luchador
// fighter_set_body_sphere_002B0A00.
struct CharacterPlace { float x, y, z, w, value; };
constexpr CharacterPlace kCharacterPlaces[] = {
    {0.0f, 0.0f, 0.5f, 1.0f, 3.5f},  // 0
    {0.0f, 0.0f, 0.0f, 1.0f, 3.5f},  // 1
    {0.0f, 0.0f, 0.0f, 1.0f, 3.5f},  // 2
    {1.0f, 0.0f, 0.0f, 1.0f, 3.3f},  // 3
    {0.0f, 0.0f, 0.0f, 1.0f, 3.3f},  // 4
    {0.0f, 0.0f, 1.0f, 1.0f, 3.5f},  // 5
    {0.0f, 0.0f, 0.0f, 1.0f, 3.3f},  // 6
    {0.0f, 0.0f, 0.5f, 1.0f, 3.5f},  // 7
    {0.0f, 0.0f, 0.0f, 1.0f, 3.5f},  // 8
    {0.0f, 0.0f, 0.0f, 1.0f, 3.0f},  // 9
    {0.0f, 0.0f, 0.0f, 1.0f, 3.0f},  // 10
    {0.0f, 0.0f, 0.0f, 1.0f, 3.5f},  // 11
    {0.0f, 0.0f, 0.0f, 1.0f, 3.0f},  // 12
    {0.0f, 0.0f, 0.0f, 1.0f, 3.3f},  // 13
    {0.0f, 0.0f, 0.0f, 1.0f, 3.3f},  // 14
    {0.0f, 0.0f, 0.0f, 1.0f, 3.0f},  // 15
    {0.0f, 0.0f, 0.0f, 1.0f, 3.3f},  // 16
    {0.0f, 0.0f, 0.0f, 1.0f, 3.0f},  // 17
    {0.0f, 0.0f, 0.0f, 1.0f, 3.5f},  // 18
    {0.0f, 0.0f, 1.0f, 1.0f, 3.5f},  // 19
    {0.0f, 0.0f, 0.0f, 1.0f, 3.0f},  // 20
    {0.0f, 0.0f, 0.0f, 1.0f, 3.5f},  // 21
    {0.0f, 0.0f, 0.0f, 1.0f, 3.5f},  // 22
    {0.0f, 0.0f, 0.0f, 1.0f, 3.5f},  // 23
    {0.0f, 0.0f, 1.0f, 1.0f, 3.5f},  // 24
    {0.0f, 0.0f, 0.0f, 1.0f, 3.5f},  // 25
    {0.0f, 0.0f, 0.0f, 1.0f, 3.5f},  // 26
    {1.0f, 0.0f, 0.0f, 1.0f, 3.3f},  // 27
    {0.0f, 0.0f, 0.0f, 1.0f, 3.3f},  // 28
    {0.0f, 0.0f, 0.0f, 1.0f, 3.0f},  // 29
    {0.0f, 0.0f, 0.0f, 1.0f, 3.0f},  // 30
    {0.0f, 0.0f, 0.0f, 1.0f, 3.0f},  // 31
    {0.0f, 0.0f, 0.0f, 1.0f, 3.0f},  // 32
    {0.0f, 0.0f, 0.0f, 1.0f, 3.0f},  // 33
    {0.0f, 0.0f, 0.0f, 1.0f, 3.0f},  // 34
    {0.0f, 0.0f, 0.0f, 1.0f, 3.0f},  // 35
    {0.0f, 0.0f, 0.0f, 1.0f, 3.0f},  // 36
    {0.0f, 0.0f, 0.0f, 1.0f, 3.0f},  // 37
};

// FUN_003C38B0: direccion (v0) del lugar del personaje a0 en dato::lugares_por_personaje. La primera vez la llena entera. No controla que el id sea menor
// que 38. Evidencia: traduccion. Confianza: alta.
bool get_lazy_table_vec4_pair_by_index_003C38B0(Cpu &c) {
    constexpr std::uint32_t kPlaceBytes = 32u, kFrame = 1072u;
    cost(c, 13);
    if (ld8(reg(c, gp) - gp_::bandera_lugares_por_personaje_armada) == 0u) {
        // Si el hilo cambia en el corte, lo que falta lo hace la traduccion, que repone s0-s8 de su marco: hay que dejarselos.
        constexpr Reg kSaved[] = {s0, s1, s2, s3, s4, s5, s6, s7, s8};
        li(c, sp, reg(c, sp) - kFrame);
        for (std::uint32_t i = 0; i < std::size(kSaved); ++i) save(c, kSaved[i], 16u * i);

        std::uint32_t to = dato::lugares_por_personaje;
        for (const CharacterPlace &place : kCharacterPlaces) {  // los 12 bytes finales de cada lugar no se tocan
            const float words[] = {place.x, place.y, place.z, place.w, place.value};
            for (std::uint32_t i = 0; i < std::size(words); ++i) st32(to + 4u * i, std::bit_cast<std::uint32_t>(words[i]));
            to += kPlaceBytes;
        }
        st8(reg(c, gp) - gp_::bandera_lugares_por_personaje_armada, 1u);
        cost(c, 695);
        if (cut_point(c, 0x003C38E4u)) return true;
        li(c, sp, reg(c, sp) + kFrame);
    }
    const std::uint32_t offset = (reg(c, a0) & 0xFFFFu) * kPlaceBytes;
    li(c, v1, offset);  // quien llama lo puede ver
    li(c, v0, dato::lugares_por_personaje + offset);
    cost(c, 17);
    return leave(c);
}

// bba_charge_set_held_00292F80(a0 = carga, a1 = 1 si el boton sigue apretado): anota si el luchador esta cargando su Big Bang Attack. Despues de soltar el boton no puede
// seguir hasta que lo cargado se pierda: con el reloj de kChargeReleased andando, un 1 vale como un 0. Quien no tiene Big Bang Attack (-1) no carga.
// MOD-HOOK: poder retomar la carga despues de soltar el boton: no mirar kChargeReleased.
bool bba_charge_set_held_00292F80(Cpu &c) {
    const std::uint32_t charge = argument(c, 0);
    const bool pressed = c.r[a1].d[0] != 0u;
    leave_in_v1(c, ~std::uint64_t{0});
    if (i16(ld16(charge)) == -1) {
        cost(c, 6);
        return return_nothing(c);
    }
    bool held = false;
    if (pressed) {
        held = equal(c, kZero, Float{ld32(charge + kChargeReleased)});
        leave_in_f0(c, kZero);
        if (held) leave_in_v1(c, 1u);
    }
    st8(charge + kChargeHeld, held ? 1u : 0u);
    cost(c, !pressed ? 9 : held ? 17 : 16);
    return return_nothing(c);
}

// fighter_is_not_being_hit_00292AA0(a0 = luchador): 1 si no le estan pegando: quieto, en guardia, moviendose, atacando o levantandose, o con el aura del cosmo. Recuperarse en
// el piso (0x410 y 0x411) todavia cuenta como que le pegan. La usa el HUD para los golpes seguidos.
// MOD-HOOK: hasta cuando sigue un combo en pantalla: aca, sacar o agregar un estado.
bool fighter_is_not_being_hit_00292AA0(Cpu &c) {
    const std::uint32_t fighter = argument(c, 0), state = ld16(fighter + luchador::estado_accion), action = ld16(fighter + luchador::accion);
    const auto action_is = [&](std::uint32_t global) { return action == ld16(reg(c, gp) - global); };

    bool is_free = is_one_of(c, state, {estado_accion::levantandose, estado_accion::ataque, estado_accion::desplazamiento, estado_accion::guardia});
    is_free = is_free || state == estado_accion::neutral;
    cost(c, 5);
    if (action_is(gp_::valor_accion_aura_no_pegan)) {
        is_free = true;
        cost(c, 1);
    }
    bool recovers = action_is(gp_::valor_accion_recuperacion_1);
    cost(c, 7);
    if (!recovers) {
        recovers = action_is(gp_::valor_accion_recuperacion_2);
        cost(c, 3);
    }
    leave_in_v1(c, recovers ? 1u : 0u);
    cost(c, recovers ? 3 : 2);
    return return_unsigned(c, is_free && !recovers ? 1u : 0u);
}

}  // namespace clean
