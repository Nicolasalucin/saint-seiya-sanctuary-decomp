// fighter: funciones limpias (overrides_clean.cpp explica el contrato). Lo incluye overrides_clean.cpp.
// Los campos (luchador::, estado_luchador::) son los de docs/re/STRUCTS.json.

namespace clean {

// FUN_002B15F0: el luchador de un control (jugador o maquina): la palabra de control+60. El luchador apunta a su control en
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
// STRUCTS.json (FUN_002A40E0 solo mira golpes si es <= 0). Confianza: alta en lo que hace, media en el nombre del campo.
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
std::uint32_t effect_slot(std::uint32_t status, std::uint64_t index) { return status + (static_cast<std::uint32_t>(index & 0xFFFFu) << 3); }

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
    const bool clear = ld16(static_cast<std::uint32_t>(object) + 84u) == 0u;
    cost(c, 4);
    return return_unsigned(c, clear ? object : 0u);
}

// FUN_002B0A90: borra el rival del luchador y copia en luchador+108 y +110 los dos valores de 16 bits de gp-30352 y gp-30348.
// v1 queda con el segundo. Que son no se sabe. Confianza: alta en lo que hace.
bool fighter_reset_rival_002B0A90(Cpu &c) {
    const std::uint32_t fighter = argument(c, 0);
    st32(fighter + luchador::rival, 0u);
    st16(fighter + 108u, static_cast<std::uint16_t>(ld16(reg(c, gp) - 30352u)));
    const std::uint32_t second = ld16(reg(c, gp) - 30348u);
    c.r[v1].d[0] = second;
    cost(c, 6);
    st16(fighter + 110u, static_cast<std::uint16_t>(second));
    return return_nothing(c);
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

// FUN_002B3D20 y FUN_002B3D30: el par estado+118 (16 bits) y estado+120 (palabra): uno lo fija con a1 y a2, el otro lo borra.
// Que guarda no se sabe. Confianza: alta en lo que hace.
bool fighter_status_set_pair_118_002B3D20(Cpu &c) {
    const std::uint32_t status = argument(c, 0);
    st16(status + 118u, static_cast<std::uint16_t>(argument(c, 1)));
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
    st16(argument(c, 0) + 58u, static_cast<std::uint16_t>(argument(c, 1)));
    cost(c, 2);
    return return_nothing(c);
}

// FUN_002B4330 y FUN_002B4320: guardan f12 en estado+268 y estado+272. Que son no se sabe. Confianza: alta en lo que hace.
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

// FUN_002B42E0: guarda f12 en estado+284 y estado+288. FUN_002B4300 borra esos dos, el medidor pendiente y el byte +296: los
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
    st16(status + estado_luchador::ataque_estado_alterado, static_cast<std::uint16_t>(argument(c, 1)));
    cost(c, 3);
    st32(status + estado_luchador::ataque_estado_duracion, float_argument(c).bits);
    return return_nothing(c);
}

// ---- lote 4 (2026-12-13) ----

// FUN_001D8690: 1 si los 16 bits bajos de a0 son menos de 24, si no 0. Hay 24 personajes con Big Bang Attack (F-0145), pero que
// esta funcion pregunte eso no se comprobo. Confianza: alta en lo que hace, baja en el sentido.
bool index_below_24(Cpu &c) {
    const std::uint32_t index = static_cast<std::uint32_t>(c.r[a0].d[0] & 0xFFFFu);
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
    st32(static_cast<std::uint32_t>(object) + 124u, 0x004CB298u);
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

// FUN_002B3710, 002B3730, 002B3750: un decimal de una tabla de 0x470000 por nivel (16 bits bajos de a0): tablas en
// 0x470000-1456 (factor de defensa), -1488 (factor de ataque) y -1520 (sin nombre). v0 queda con la direccion leida y v1 con
// 4 * nivel. Los nombres de las dos primeras son los de config/symbols. Confianza: alta en lo que hace.
bool float_table_by_level(Cpu &c, std::uint32_t table) {
    const std::uint32_t offset = static_cast<std::uint32_t>(c.r[a0].d[0] & 0xFFFFu) << 2;
    li(c, v1, offset);
    li(c, v0, table + offset);
    cost(c, 7);
    return return_float(c, Float{ld32(table + offset)});
}

// FUN_002A93F0 y FUN_002A94C0: escriben dos vectores (0, 0, 0, 1.0) en a0: en +0 y +16, o en +32 y +64. Devuelven a0; v1 queda con
// 1.0. Confianza: alta en lo que hace.
bool two_unit_w_vectors(Cpu &c, std::uint32_t first, std::uint32_t second) {
    constexpr std::uint32_t kOne = 0x3F800000u;
    const std::uint64_t object = c.r[a0].d[0];
    const std::uint32_t at = static_cast<std::uint32_t>(object);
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

// FUN_002B4CD0 (fighter_status_reset_hit_stop): vuelve el freno del golpe a sus valores de fabrica: escala = 0x4700A0, duracion
// = 0x4700A8, y lo apaga. v1 queda en 0x470000 y f0 con la duracion. Confianza: alta en lo que hace; los nombres, media (STRUCTS.json).
bool fighter_status_reset_hit_stop(Cpu &c) {
    const std::uint32_t status = argument(c, 0);
    li(c, v1, 0x00470000u);
    const std::uint32_t scale = ld32(0x004700A0u), duration = ld32(0x004700A8u);
    c.f[0] = duration;
    st32(status + estado_luchador::ataque_freno_escala, scale);
    st32(status + estado_luchador::ataque_freno_duracion, duration);
    cost(c, 8);
    st16(status + estado_luchador::ataque_freno_activo, 0u);
    return return_nothing(c);
}

// FUN_002B3D40 (fighter_status_gauge_is_full_002B3D40): 1 si el medidor llego al maximo (0x4700D8), si no 0. Compara con la FPU como el
// original (c.lt.s medidor, maximo; f0 = maximo, v1 = 0x470000). Confianza: alta en lo que hace.
bool fighter_status_gauge_is_full_002B3D40(Cpu &c) {
    li(c, v1, 0x00470000u);
    const std::uint32_t gauge = ld32(argument(c, 0) + estado_luchador::medidor), full = ld32(0x004700D8u);
    c.f[0] = full;
    const bool below = fp::key(gauge) < fp::key(full);
    fpu_compare(c, below);
    cost(c, below ? 9 : 8);
    return return_word(c, below ? 0u : 1u);
}

// FUN_002B4520 (fighter_status_effective_cosmo) y FUN_002B4550: con el medidor por debajo del maximo (0x4700D8) devuelven el
// cosmo; con el medidor lleno, 200.0 (la segunda es una copia: mismos campos). v0 queda en
// 0x470000, o en 200.0 si el medidor esta lleno. Confianza: alta en lo que hace.
bool cosmo_or_200(Cpu &c, std::uint32_t gauge_offset, std::uint32_t cosmo_offset) {
    constexpr std::uint32_t k200 = 0x43480000u;
    const std::uint32_t object = argument(c, 0);
    li(c, v0, 0x00470000u);
    const bool below = fp::key(ld32(object + gauge_offset)) < fp::key(ld32(0x004700D8u));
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

// FUN_002B3770: un decimal de la tabla 0x46F9B0 por personaje (16 bits bajos de a0) si es menor que 24; si no, 1.0. v0 y v1 quedan
// como en el original. Confianza: alta en lo que hace.
bool float_table_46f9b0_or_one(Cpu &c) {
    constexpr std::uint32_t kOne = 0x3F800000u, kTable = 0x00470000u - 1616u;
    const std::uint32_t index = static_cast<std::uint32_t>(c.r[a0].d[0] & 0xFFFFu);
    if (index < 24u) {
        li(c, v1, index << 2);
        li(c, v0, kTable + (index << 2));
        cost(c, 13);
        return return_float(c, Float{ld32(kTable + (index << 2))});
    }
    c.r[v0].d[0] = index;
    li(c, v1, kOne);
    cost(c, 8);
    return return_float(c, Float{kOne});
}

// FUN_00296FA0: 1 si los bytes luchador+16954 y +16955 no son 0 y la accion (luchador::accion) es 0x200; si no, 0. Que son los
// dos bytes y la accion 0x200 no se sabe. Confianza: alta en lo que hace.
bool fighter_flags_and_action_200_00296FA0(Cpu &c) {
    const std::uint32_t fighter = argument(c, 0);
    cost(c, 4);
    bool result = ld8(fighter + 16954u) != 0u;
    if (result) {
        result = ld8(fighter + 16955u) != 0u;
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

// FUN_002B4810 (fighter_status_tick_dead_time): sin vida (estado_luchador::vida <= 0) suma f12 al tiempo sin vida; con vida lo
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
    const std::uint32_t row = static_cast<std::uint32_t>(c.r[a0].d[0] & 0xFFFFu) * 24u;
    li(c, v1, row);
    cost(c, 14);
    return return_unsigned(c, ld16(0x00512E82u + column + row));
}

// FUN_003B4FB0 y FUN_003B5050: si el registro esta activo (byte a0+0), suma f12 al primer decimal (a1 distinto de 0) o al segundo
// (a1 = 0) de un par: +60/+64 o +48/+52. f0 queda con la suma; v1 con el byte. Confianza: alta en lo que hace.
bool active_record_add_float(Cpu &c, std::uint32_t first, std::uint32_t second) {
    const std::uint32_t record = argument(c, 0);
    const std::uint32_t active = ld8(record);
    c.r[v1].d[0] = active;
    if (active == 0u) {
        cost(c, 5);
        return return_nothing(c);
    }
    const bool to_first = c.r[a1].d[0] != 0u;
    const std::uint32_t at = record + (to_first ? first : second);
    const std::uint32_t sum = add(c, Float{ld32(at)}, float_argument(c)).bits;
    c.f[0] = sum;
    st32(at, sum);
    cost(c, to_first ? 11 : 10);
    return return_nothing(c);
}

// FUN_003B52A0: si el registro esta activo (byte a0+0), sube el valor de 16 bits +20 hasta a1 (16 bits bajos) cuando es menor:
// guarda el maximo. v1 queda con el byte o con a1 & 0xFFFF. Confianza: alta en lo que hace.
bool active_record_raise_20(Cpu &c) {
    const std::uint32_t record = argument(c, 0);
    const std::uint32_t active = ld8(record);
    c.r[v1].d[0] = active;
    if (active == 0u) {
        cost(c, 5);
        return return_nothing(c);
    }
    const std::uint64_t limit = c.r[a1].d[0] & 0xFFFFu;
    c.r[v1].d[0] = limit;
    if (ld16(record + 20u) < limit) {
        st16(record + 20u, static_cast<std::uint16_t>(limit));
        cost(c, 11);
    } else {
        cost(c, 10);
    }
    return return_nothing(c);
}

// FUN_002B4740 (fighter_status_hp_fraction_002B4740): la vida (estado_luchador::vida) recortada a 0..100 y dividida por 100, con las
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

// FUN_002B47C0 (fighter_status_dead_time_below_limit): 1 si el luchador tiene vida, o si no la tiene pero el tiempo sin vida
// (estado_luchador::tiempo_sin_vida) no llego al limite de 0x470118; 0 si llego. Compara con la FPU como el original (f0 queda
// con 0 o con el limite; v0 = 1 o 0). Confianza: alta.
bool fighter_status_dead_time_below_limit(Cpu &c) {
    const std::uint32_t status = argument(c, 0);
    c.f[0] = 0u;
    const bool dead = fp::key(ld32(status + estado_luchador::vida)) <= fp::key(0u);
    fpu_compare(c, dead);
    if (!dead) {
        cost(c, 9);
        return return_word(c, 1u);
    }
    li(c, v0, 0x00470000u);
    const std::uint32_t limit = ld32(0x00470118u);
    c.f[0] = limit;
    const bool below = fp::key(ld32(status + estado_luchador::tiempo_sin_vida)) < fp::key(limit);
    fpu_compare(c, below);
    if (below) {
        cost(c, 15);
        return return_word(c, 1u);
    }
    cost(c, 16);
    return return_unsigned(c, 0u);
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

// FUN_002B3810: puntero a una fila de 12 bytes de la tabla 0x46FEF0 para los identificadores 768 a 778 (16 bits bajos de a0); con
// otro identificador, la fila 0. v1 queda como en el original. Confianza: alta en lo que hace.
bool table_46fef0_row(Cpu &c) {
    constexpr std::uint32_t kTable = 0x00470000u - 272u;
    const std::uint64_t id = c.r[a0].d[0] & 0xFFFFu;
    if (id >= 768u && id < 779u) {
        const std::uint32_t offset = (static_cast<std::uint32_t>(id) - 768u) * 12u;
        li(c, v1, offset);
        cost(c, 17);
        return return_word(c, kTable + offset);
    }
    c.r[v1].d[0] = id;
    cost(c, id < 768u ? 8 : 11);
    return return_word(c, kTable);
}

// FUN_00292F80: si el registro tiene valor (+0, 16 bits con signo, distinto de -1), su byte +12 pasa a 1 cuando a1 no es 0 y el
// decimal +8 es 0 (c.eq.s con la FPU), y a 0 si no. Parece ir con FUN_00295660, que vacia un registro igual (+0 = -1); sin otra evidencia. v1 y f0 como el original.
// Confianza: alta en lo que hace.
bool record_update_flag_12(Cpu &c) {
    const std::uint32_t record = argument(c, 0);
    li(c, v1, 0xFFFFFFFFu);
    if (static_cast<std::int16_t>(ld16(record)) == -1) {
        cost(c, 6);
        return return_nothing(c);
    }
    if (c.r[a1].d[0] == 0u) {
        st8(record + 12u, 0u);
        cost(c, 9);
        return return_nothing(c);
    }
    c.f[0] = 0u;
    const bool zero = fp::key(0u) == fp::key(ld32(record + 8u));
    fpu_compare(c, zero);
    if (zero) {
        li(c, v1, 1u);
        st8(record + 12u, 1u);
        cost(c, 17);
    } else {
        st8(record + 12u, 0u);
        cost(c, 16);
    }
    return return_nothing(c);
}

// FUN_002B0A40: 1 si a0 es el luchador activo de su equipo: el equipo es la palabra a0+88, su hueco activo el valor de 16 bits con
// signo +128 (-1: ninguno) y los luchadores estan en +64 (como en FUN_0028A550). Compara los 64 bits del registro, como el
// original. v1 queda con el hueco. Confianza: alta en lo que hace; media en el sentido (equipo y hueco activo).
bool fighter_is_active_in_team_002B0A40(Cpu &c) {
    const std::uint64_t fighter = c.r[a0].d[0];
    const std::uint32_t team = ld32(static_cast<std::uint32_t>(fighter) + 88u);
    const std::int16_t slot = static_cast<std::int16_t>(ld16(team + 128u));
    c.r[v1].sd[0] = slot;
    std::uint64_t active = 0u;
    if (slot == -1) {
        cost(c, 10);
    } else {
        active = static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(
            ld32(team + (static_cast<std::uint32_t>(slot) << 2) + 64u))));
        cost(c, 11);
    }
    return return_unsigned(c, active == fighter ? 1u : 0u);
}

// FUN_002B3860: copia a la pila los cuatro valores de 16 bits de gp-30272..gp-30266 y devuelve el de la posicion a0 (16 bits
// bajos). Como el original, lee de la copia en la pila aunque la posicion pase de 3. v1 queda con el cuarto valor (con signo).
// Confianza: alta en lo que hace.
bool gp_30272_halfword(Cpu &c) {
    const std::uint32_t frame = reg(c, sp) - 16u;
    const std::uint32_t globals = reg(c, gp) - 30272u;
    for (std::uint32_t i = 0; i < 4u; ++i) st16(frame + 8u + 2u * i, ld16(globals + 2u * i));
    c.r[v1].sd[0] = static_cast<std::int16_t>(ld16(globals + 6u));
    const std::uint32_t index = static_cast<std::uint32_t>(c.r[a0].d[0] & 0xFFFFu);
    li(c, sp, reg(c, sp));  // el original baja y sube sp con addiu: queda extendido de 32 bits
    cost(c, 15);
    return return_unsigned(c, ld16(frame + 8u + 2u * index));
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

// FUN_002B37B0: el valor de 16 bits de la tabla 0x46F980 por personaje (16 bits bajos de a0) pasado a decimal si es menor que 24;
// si no, 0.0. La rama del original para un valor negativo no puede darse (es un valor de 16 bits sin signo). v0 y v1 como el
// original. Confianza: alta en lo que hace.
bool character_u16_as_float_002B37B0(Cpu &c) {
    constexpr std::uint32_t kTable = 0x00470000u - 1664u;
    const std::uint64_t index = c.r[a0].d[0] & 0xFFFFu;
    if (index >= 24u) {
        c.r[v0].d[0] = index;
        cost(c, 7);
        return return_float(c, Float{0u});
    }
    const std::uint32_t value = ld16(kTable + 2u * static_cast<std::uint32_t>(index));
    li(c, v1, 2u * static_cast<std::uint32_t>(index));
    c.r[v0].d[0] = value;
    cost(c, 17);
    return return_float(c, Float{fp::cvt_s_w(value)});
}

// FUN_002B4340: 1 si el nivel de cosmo (estado_luchador::nivel_cosmo, como decimal) llega al umbral de 0x470050; si no, 0.
// v1 queda en 0x470000 y f0 con el umbral. Confianza: alta en lo que hace.
bool fighter_status_cosmo_level_reaches_470050(Cpu &c) {
    const std::uint32_t level = ld16(argument(c, 0) + estado_luchador::nivel_cosmo);
    c.r[v0].d[0] = level;
    const std::uint32_t as_float = fp::cvt_s_w(level);
    li(c, v1, 0x00470000u);
    const std::uint32_t threshold = ld32(0x00470050u);
    c.f[0] = threshold;
    const bool below = fp::key(as_float) < fp::key(threshold);
    fpu_compare(c, below);
    cost(c, below ? 14 : 13);
    return return_word(c, below ? 0u : 1u);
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

// FUN_002B4220 (fighter_status_gauge_will_fill): 1 si el luchador tiene vida y el medidor mas lo pendiente (estado_luchador::medidor
// + medidor_pendiente) llega al maximo de 0x4700D8; si no, 0. Con la FPU como el original (f0 queda con 0 o con el maximo).
// Confianza: alta.
bool fighter_status_gauge_will_fill(Cpu &c) {
    const std::uint32_t status = argument(c, 0);
    c.f[0] = 0u;
    const bool dead = fp::key(ld32(status + estado_luchador::vida)) <= fp::key(0u);
    fpu_compare(c, dead);
    if (dead) {
        cost(c, 11);
        return return_unsigned(c, 0u);
    }
    li(c, v1, 0x00470000u);
    const std::uint32_t full = ld32(0x004700D8u);
    c.f[0] = full;
    const std::uint32_t total = fp::ee::add(c.fcr31, ld32(status + estado_luchador::medidor), ld32(status + estado_luchador::medidor_pendiente));
    const bool below = fp::key(total) < fp::key(full);
    fpu_compare(c, below);
    cost(c, below ? 19 : 18);
    return return_word(c, below ? 0u : 1u);
}

// FUN_003B4FF0 y FUN_003B52D0: si el registro esta activo (byte a0+0), suma 1 a uno de dos contadores de 16 bits (el primero si a1
// no es 0, si no el segundo) sin pasar de 0xFFFF: +56/+58 o +16/+18. v1 queda con el byte, el valor leido o el nuevo.
// Confianza: alta en lo que hace.
bool active_record_count(Cpu &c, std::uint32_t first, std::uint32_t second) {
    const std::uint32_t record = argument(c, 0);
    const std::uint32_t active = ld8(record);
    c.r[v1].d[0] = active;
    if (active == 0u) {
        cost(c, 5);
        return return_nothing(c);
    }
    const bool to_first = c.r[a1].d[0] != 0u;
    const std::uint32_t at = record + (to_first ? first : second);
    const std::uint32_t count = ld16(at);
    c.r[v1].d[0] = count;
    if (count >= 0xFFFFu) {
        cost(c, 12);
        return return_nothing(c);
    }
    li(c, v1, count + 1u);
    st16(at, static_cast<std::uint16_t>(count + 1u));
    cost(c, to_first ? 15 : 14);
    return return_nothing(c);
}

// FUN_003B5150: si el registro esta activo (byte a0+0), cuenta un suceso de la clase a1 (16 bits bajos): 2 en +36, 1 en +34 y
// cualquier otra en +32 (contadores de 16 bits, sin tope). v1 queda con el byte o con la cuenta nueva. Que son las clases no se
// sabe. Confianza: alta en lo que hace.
bool active_record_count_kind_003B5150(Cpu &c) {
    const std::uint32_t record = argument(c, 0);
    const std::uint32_t active = ld8(record);
    c.r[v1].d[0] = active;
    if (active == 0u) {
        cost(c, 5);
        return return_nothing(c);
    }
    const std::uint64_t kind = c.r[a1].d[0] & 0xFFFFu;
    const std::uint32_t at = record + (kind == 2u ? 36u : kind == 1u ? 34u : 32u);
    const std::uint32_t count = ld16(at) + 1u;
    li(c, v1, count);
    st16(at, static_cast<std::uint16_t>(count));
    cost(c, kind == 2u ? 12 : 16);
    return return_nothing(c);
}

// FUN_0029C2C0: 1 si el tiempo de la accion (luchador::tiempo_accion) pasado a entero de 16 bits supera el valor de 16 bits de
// 0x470020 y la accion (luchador::accion) es la de gp-30480; si no, 0. Convierte como el original: cvt.w.s directo por debajo de
// 2^31 y restando 2^31 por encima. v0, v1 y f0 como el original. Confianza: alta en lo que hace; que son los valores no se sabe.
bool fighter_action_time_above_and_action_0029C2C0(Cpu &c) {
    constexpr std::uint32_t kTwo31 = 0x4F000000u;
    const std::uint32_t fighter = argument(c, 0);
    const std::uint32_t time = ld32(fighter + luchador::tiempo_accion);
    const bool large = fp::key(kTwo31) <= fp::key(time);
    fpu_compare(c, large);
    std::uint32_t frames;
    if (!large) {
        c.f[0] = fp::cvt_w_s(time);
        frames = c.f[0] & 0xFFFFu;
        cost(c, 11);
    } else {
        c.f[0] = fp::cvt_w_s(fp::ee::sub(c.fcr31, time, kTwo31));
        frames = c.f[0] & 0xFFFFu;
        cost(c, 14);
    }
    c.r[v1].d[0] = frames;
    const bool above = ld16(0x00470020u) < frames;
    cost(c, 6);
    std::uint64_t result = above ? 1u : 0u;
    if (above) {
        const std::uint32_t action = ld16(fighter + luchador::accion);
        c.r[v1].d[0] = action;
        result = ld16(reg(c, gp) - 30480u) == action ? 1u : 0u;
        cost(c, 4);
    }
    cost(c, 2);
    return return_unsigned(c, result);
}

// ---- lote 8 (2026-12-14) ----

// a1 (registro entero de 64 bits) a decimal como lo convierte el compilador un entero sin signo de 32 bits: directo si el
// registro no es negativo; si no, la mitad con el bit 0 pegado, convertida y doblada (v1 queda con ese bit). Suma los ciclos.
static std::uint32_t a1_as_unsigned_float(Cpu &c, int &cycles) {
    const std::uint64_t value = c.r[a1].d[0];
    if (static_cast<std::int64_t>(value) >= 0) {
        cycles += 3;
        return fp::cvt_s_w(static_cast<std::uint32_t>(value));
    }
    c.r[v1].d[0] = value & 1u;
    const std::uint32_t half = (static_cast<std::uint32_t>(value) >> 1) | static_cast<std::uint32_t>(value & 1u);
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
        st16(record + 38u, static_cast<std::uint16_t>(count));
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
    st16(history + 2u * ld16(history + 120u), static_cast<std::uint16_t>(argument(c, 1)));
    const std::uint32_t next = (ld16(history + 120u) + 1u) & 0xFFFFu;
    st16(history + 120u, static_cast<std::uint16_t>(next));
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

// FUN_002A4B50: con f12 = 0 pone a 0 luchador::tiempo_invulnerable (con un punto de corte despues); si no, lo sube a f12 cuando
// es menor (guarda el maximo). f0 queda en 0 o con el valor leido. Confianza: alta en lo que hace, media en el nombre del campo.
bool fighter_raise_invulnerable_time_002A4B50(Cpu &c) {
    const std::uint32_t fighter = argument(c, 0);
    const std::uint32_t time = c.f[12];
    c.f[0] = 0u;
    const bool zero = fp::key(0u) == fp::key(time);
    fpu_compare(c, zero);
    cost(c, 5);
    if (zero) {
        cost(c, 2);
        st32(fighter + luchador::tiempo_invulnerable, 0u);
        if (cut_point(c, 0x002A4B78u)) return true;
        cost(c, 4);
        return return_nothing(c);
    }
    c.f[0] = ld32(fighter + luchador::tiempo_invulnerable);
    const bool raise = fp::key(c.f[0]) < fp::key(time);
    fpu_compare(c, raise);
    if (raise) {
        st32(fighter + luchador::tiempo_invulnerable, time);
        cost(c, 9);
    } else {
        cost(c, 6);
    }
    return return_nothing(c);
}

// FUN_0028BCA0: recorre los 202 punteros desde a0 y pone en 0 la mitad +508 de cada objeto no nulo (con un punto de corte entre
// vueltas). a1 queda en 202 y v1 en 0. Confianza: alta en lo que hace; que son los objetos, no se sabe.
bool clear_half_508_of_202_objects_0028BCA0(Cpu &c) {
    const std::uint32_t table = c.r[a0].w[0];
    c.r[a1].d[0] = 0u;
    cost(c, 1);
    for (;;) {
        set32(c.r[v1], (c.r[a1].w[0] & 0xFFFFu) << 2);
        set32(c.r[v1], table + c.r[v1].w[0]);
        set32(c.r[v1], ld32(c.r[v1].w[0]));
        cost(c, 6);
        if (c.r[v1].d[0] != 0u) {
            st16(c.r[v1].w[0] + 508u, 0u);
            cost(c, 1);
        }
        set32(c.r[v1], c.r[a1].w[0] + 1u);
        c.r[a1].d[0] = c.r[v1].d[0] & 0xFFFFu;
        c.r[v1].d[0] = c.r[a1].sd[0] < 202 ? 1u : 0u;
        cost(c, 5);
        if (c.r[v1].d[0] == 0u) break;
        if (cut_point(c, 0x0028BCA4u)) return true;
    }
    cost(c, 2);
    return return_nothing(c);
}

// FUN_002B3CE0 (F-0142): activa el efecto a1 (ranuras de 8 bytes desde a0+124): pone el byte en 1 y, si el decimal de la ranura
// no es negativo, lo cambia por f12 (con un punto de corte despues). a0 y v1 quedan en la ranura. Confianza: alta en lo que hace.
bool fighter_status_set_effect_002B3CE0(Cpu &c) {
    set32(c.r[a1], (c.r[a1].w[0] & 0xFFFFu) << 3);
    set32(c.r[v1], 1u);
    set32(c.r[a0], c.r[a0].w[0] + c.r[a1].w[0]);
    st8(c.r[a0].w[0] + 124u, static_cast<std::uint8_t>(c.r[v1].w[0]));
    c.f[0] = 0u;
    c.f[1] = ld32(c.r[a0].w[0] + 128u);
    fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
    cost(c, 10);
    set32(c.r[v1], c.r[a0].w[0] + 124u);
    if ((c.fcr31 & kFpuCondition) == 0) {
        cost(c, 2);
        st32(c.r[v1].w[0] + 4u, c.f[12]);
        if (cut_point(c, 0x002B3D08u)) return true;
    }
    cost(c, 4);
    return return_nothing(c);
}

// FUN_0028BCE0: busca a1 entre los 202 punteros desde a0 y lo pone en 0 (si no esta, la original escribe un 0 en la direccion
// 0). En los dos casos deja la mitad +494 de a1 en 0xFFFF y resta 1 a la cuenta +808. Punto de corte entre vueltas.
bool remove_object_from_202_table_0028BCE0(Cpu &c) {
    c.r[a2].d[0] = 0u;
    cost(c, 1);
    for (;;) {
        set32(c.r[v1], (c.r[a2].w[0] & 0xFFFFu) << 2);
        set32(c.r[a3], c.r[a0].w[0] + c.r[v1].w[0]);
        set32(c.r[v1], ld32(c.r[a3].w[0]));
        cost(c, 6);
        if (c.r[v1].d[0] == c.r[a1].d[0]) {
            cost(c, 2);
            st32(c.r[a3].w[0], 0u);
            break;
        }
        set32(c.r[v1], c.r[a2].w[0] + 1u);
        c.r[a2].d[0] = c.r[v1].d[0] & 0xFFFFu;
        c.r[v1].d[0] = c.r[a2].sd[0] < 202 ? 1u : 0u;
        cost(c, 5);
        if (c.r[v1].d[0] == 0u) {
            c.r[a3].d[0] = 0u;
            st32(0u, 0u);
            cost(c, 2);
            break;
        }
        if (cut_point(c, 0x0028BCE4u)) return true;
    }
    c.r[v1].d[0] = 0xFFFFu;
    st16(c.r[a1].w[0] + 494u, 0xFFFFu);
    c.r[v1].d[0] = ld16(c.r[a0].w[0] + 808u);
    set32(c.r[v1], c.r[v1].w[0] - 1u);
    cost(c, 6);
    st16(c.r[a0].w[0] + 808u, static_cast<std::uint16_t>(c.r[v1].w[0]));
    return return_nothing(c);
}

// FUN_0028BE40: pone en 0 las 202 palabras desde a0 (de a 8, con punto de corte entre vueltas) y la mitad +808.
bool clear_202_words_and_count_0028BE40(Cpu &c) {
    c.r[a2].d[0] = 0u;
    cost(c, 1);
    for (;;) {
        c.r[a1].d[0] = c.r[a2].d[0] & 0xFFFFu;
        set32(c.r[v1], c.r[a2].w[0] + 8u);
        set32(c.r[a1], c.r[a1].w[0] << 2);
        c.r[a2].d[0] = c.r[v1].d[0] & 0xFFFFu;
        set32(c.r[a1], c.r[a0].w[0] + c.r[a1].w[0]);
        c.r[v1].d[0] = c.r[a2].sd[0] < 194 ? 1u : 0u;
        for (std::uint32_t offset = 0; offset < 32u; offset += 4u) st32(c.r[a1].w[0] + offset, 0u);
        cost(c, 15);
        if (c.r[v1].d[0] == 0u) break;
        if (cut_point(c, 0x0028BE44u)) return true;
    }
    set32(c.r[v1], c.r[a2].w[0] << 2);
    set32(c.r[v1], c.r[a0].w[0] + c.r[v1].w[0]);
    st32(c.r[v1].w[0], 0u);
    st32(c.r[v1].w[0] + 4u, 0u);
    cost(c, 6);
    st16(c.r[a0].w[0] + 808u, 0u);
    return return_nothing(c);
}

// FUN_0028BEA0: lo mismo que FUN_0028BE40 con otros registros, y devuelve a0.
bool clear_202_words_and_count_return_self_0028BEA0(Cpu &c) {
    c.r[a1].d[0] = 0u;
    cost(c, 1);
    for (;;) {
        c.r[v1].d[0] = c.r[a1].d[0] & 0xFFFFu;
        set32(c.r[v0], c.r[a1].w[0] + 8u);
        set32(c.r[v1], c.r[v1].w[0] << 2);
        c.r[a1].d[0] = c.r[v0].d[0] & 0xFFFFu;
        set32(c.r[v1], c.r[a0].w[0] + c.r[v1].w[0]);
        c.r[v0].d[0] = c.r[a1].sd[0] < 194 ? 1u : 0u;
        for (std::uint32_t offset = 0; offset < 32u; offset += 4u) st32(c.r[v1].w[0] + offset, 0u);
        cost(c, 15);
        if (c.r[v0].d[0] == 0u) break;
        if (cut_point(c, 0x0028BEA4u)) return true;
    }
    set32(c.r[v1], c.r[a1].w[0] << 2);
    c.r[v0].d[0] = c.r[a0].d[0];
    set32(c.r[v1], c.r[a0].w[0] + c.r[v1].w[0]);
    st32(c.r[v1].w[0], 0u);
    st32(c.r[v1].w[0] + 4u, 0u);
    cost(c, 7);
    st16(c.r[a0].w[0] + 808u, 0u);
    return return_nothing(c);
}

// FUN_0028FB70 y FUN_0028FC40 (cambia solo el punto de corte): pone en 0 las 60 mitades desde a0 (de a 8, con punto de corte entre vueltas) y la mitad +120.
bool clear_60_halves_and_count(Cpu &c, std::uint32_t resume) {
    c.r[a2].d[0] = 0u;
    cost(c, 1);
    for (;;) {
        c.r[a1].d[0] = c.r[a2].d[0] & 0xFFFFu;
        set32(c.r[v1], c.r[a2].w[0] + 8u);
        set32(c.r[a1], c.r[a1].w[0] << 1);
        c.r[a2].d[0] = c.r[v1].d[0] & 0xFFFFu;
        set32(c.r[a1], c.r[a0].w[0] + c.r[a1].w[0]);
        c.r[v1].d[0] = c.r[a2].sd[0] < 52 ? 1u : 0u;
        for (std::uint32_t offset = 0; offset < 16u; offset += 2u) st16(c.r[a1].w[0] + offset, 0u);
        cost(c, 15);
        if (c.r[v1].d[0] == 0u) break;
        if (cut_point(c, resume)) return true;
    }
    set32(c.r[v1], c.r[a2].w[0] << 1);
    set32(c.r[v1], c.r[a0].w[0] + c.r[v1].w[0]);
    for (std::uint32_t offset = 0; offset < 8u; offset += 2u) st16(c.r[v1].w[0] + offset, 0u);
    cost(c, 8);
    st16(c.r[a0].w[0] + 120u, 0u);
    return return_nothing(c);
}

// FUN_002B4270: contador en el decimal +288. Si vale 0, el byte +296 queda en 1 cuando +292 no es 0; si no, le resta f12 y,
// cuando baja de 0, lo deja en 0 y el byte en 1. En los demas casos el byte queda en 0.
bool step_timer_288(Cpu &c) {
    c.f[0] = ld32(c.r[a0].w[0] + 288u);
    c.f[1] = 0u;
    fpu_compare(c, fp::key(c.f[1]) == fp::key(c.f[0]));
    cost(c, 6);
    const bool stopped = (c.fcr31 & kFpuCondition) != 0;
    c.r[v0].d[0] = 0u;
    if (stopped) {
        c.f[0] = ld32(c.r[a0].w[0] + 292u);
        fpu_compare(c, fp::key(c.f[1]) == fp::key(c.f[0]));
        cost(c, 4);
        if ((c.fcr31 & kFpuCondition) == 0) {
            cost(c, 2);
            c.r[v0].d[0] = 1u;
        }
        if (cut_point(c, 0x002B42A4u)) return true;
    } else {
        c.f[0] = ld32(c.r[a0].w[0] + 288u);
        c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[12]);
        fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[1]));
        cost(c, 5);
        const bool expired = (c.fcr31 & kFpuCondition) != 0;
        st32(c.r[a0].w[0] + 288u, c.f[0]);
        if (expired) {
            st32(c.r[a0].w[0] + 288u, c.f[1]);
            c.r[v0].d[0] = 1u;
            cost(c, 2);
        }
    }
    cost(c, 2);
    st8(c.r[a0].w[0] + 296u, static_cast<std::uint8_t>(c.r[v0].w[0]));
    cost(c, 2);
    return return_nothing(c);
}

// FUN_003BC7F0: pone en 0 +8, +12 y +16 y busca a1 (16 bits) en la tabla de a0+0 (entradas de 8 bytes: id de 16 bits, valor en
// +4, termina en 0xFFFF); si esta, deja el valor en +12 y +8. Punto de corte entre entradas.
bool load_value_by_id_from_table_003BC7F0(Cpu &c) {
    st32(c.r[a0].w[0] + 8u, 0u);
    st32(c.r[a0].w[0] + 12u, 0u);
    st32(c.r[a0].w[0] + 16u, 0u);
    set32(c.r[t0], ld32(c.r[a0].w[0]));
    cost(c, 6);
    if (c.r[t0].d[0] != 0u) {
        c.r[a3].d[0] = ld16(c.r[t0].w[0]);
        c.r[a2].d[0] = 0xFFFFu;
        cost(c, 4);
        if (c.r[a3].d[0] != c.r[a2].d[0]) {
            c.r[v1].d[0] = c.r[a1].d[0] & 0xFFFFu;
            cost(c, 1);
            for (;;) {
                cost(c, 2);
                if (c.r[a3].d[0] == c.r[v1].d[0]) {
                    set32(c.r[v1], ld32(c.r[t0].w[0] + 4u));
                    st32(c.r[a0].w[0] + 12u, c.r[v1].w[0]);
                    cost(c, 4);
                    st32(c.r[a0].w[0] + 8u, c.r[v1].w[0]);
                    break;
                }
                set32(c.r[t0], c.r[t0].w[0] + 8u);
                c.r[a3].d[0] = ld16(c.r[t0].w[0]);
                cost(c, 4);
                if (c.r[a3].d[0] == c.r[a2].d[0]) {
                    cost(c, 1);
                    break;
                }
                if (cut_point(c, 0x003BC81Cu)) return true;
            }
        }
    }
    cost(c, 2);
    return return_nothing(c);
}

// FUN_002B3C70: resta f12 a los 18 contadores de efectos (ranuras de 8 bytes desde a0+124) que esten activos y no sean
// negativos; al bajar de 0 quedan en 0 y el byte en 0. Punto de corte entre vueltas.
bool step_effect_timers(Cpu &c) {
    c.r[a3].d[0] = 0u;
    c.f[1] = 0u;
    cost(c, 2);
    for (;;) {
        set32(c.r[v1], (c.r[a3].w[0] & 0xFFFFu) << 3);
        set32(c.r[a2], c.r[a0].w[0] + c.r[v1].w[0]);
        c.r[v1].d[0] = ld8(c.r[a2].w[0] + 124u);
        cost(c, 6);
        const bool active = c.r[v1].d[0] != 0u;
        set32(c.r[a1], c.r[a2].w[0] + 124u);
        if (active) {
            c.f[0] = ld32(c.r[a2].w[0] + 128u);
            fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[1]));
            cost(c, 4);
            const bool negative = (c.fcr31 & kFpuCondition) != 0;
            set32(c.r[v1], c.r[a2].w[0] + 128u);
            if (!negative) {
                c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[12]);
                fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[1]));
                cost(c, 4);
                const bool expired = (c.fcr31 & kFpuCondition) != 0;
                st32(c.r[v1].w[0], c.f[0]);
                if (expired) {
                    st32(c.r[v1].w[0], c.f[1]);
                    st8(c.r[a1].w[0], 0u);
                    cost(c, 2);
                }
            }
        }
        set32(c.r[v1], c.r[a3].w[0] + 1u);
        c.r[a3].d[0] = c.r[v1].d[0] & 0xFFFFu;
        c.r[v1].d[0] = c.r[a3].sd[0] < 18 ? 1u : 0u;
        cost(c, 5);
        if (c.r[v1].d[0] == 0u) break;
        if (cut_point(c, 0x002B3C78u)) return true;
    }
    cost(c, 2);
    return return_nothing(c);
}

// FUN_0028D1E0: para i de 0 a 13 escribe en +7424 + 560*i un 1 si a1 != 0 y un 0 si no. Punto de corte entre
// vueltas.
bool write_14_entry_bytes_0028D1E0(Cpu &c) {
    c.r[t0].d[0] = 0u;
    c.r[a3].d[0] = 1u;
    cost(c, 2);
    for (;;) {
        cost(c, 2);
        const bool set = c.r[a1].d[0] != 0u;
        c.r[a2].d[0] = c.r[t0].d[0] & 0xFFFFu;
        set32(c.r[v1], c.r[a2].w[0] << 3);
        set32(c.r[a2], c.r[v1].w[0] - c.r[a2].w[0]);
        set32(c.r[v1], c.r[a2].w[0] << 2);
        set32(c.r[v1], c.r[a2].w[0] + c.r[v1].w[0]);
        set32(c.r[v1], c.r[v1].w[0] << 4);
        set32(c.r[v1], c.r[a0].w[0] + c.r[v1].w[0]);
        st8(c.r[v1].w[0] + 7424u, set ? static_cast<std::uint8_t>(c.r[a3].w[0]) : std::uint8_t{0});
        cost(c, set ? 9 : 8);
        set32(c.r[v1], c.r[t0].w[0] + 1u);
        c.r[t0].d[0] = c.r[v1].d[0] & 0xFFFFu;
        c.r[v1].d[0] = c.r[t0].sd[0] < 14 ? 1u : 0u;
        cost(c, 5);
        if (c.r[v1].d[0] == 0u) break;
        if (cut_point(c, 0x0028D1E8u)) return true;
    }
    cost(c, 2);
    return return_nothing(c);
}

// FUN_0028CC50: recorre las medias de +7440 + 560*i (i de 0 a 13); devuelve 1 si alguna vale 1 o 2 y 0 si ninguna.
bool any_entry_half_is_1_or_2_0028CC50(Cpu &c) {
    c.r[t1].d[0] = 0u;
    c.r[v1].d[0] = 2u;
    c.r[a3].d[0] = 1u;
    c.r[a2].d[0] = 1u;
    cost(c, 4);
    for (;;) {
        c.r[a1].d[0] = c.r[t1].d[0] & 0xFFFFu;
        set32(c.r[v0], c.r[a1].w[0] << 3);
        set32(c.r[a1], c.r[v0].w[0] - c.r[a1].w[0]);
        set32(c.r[v0], c.r[a1].w[0] << 2);
        set32(c.r[v0], c.r[a1].w[0] + c.r[v0].w[0]);
        set32(c.r[v0], c.r[v0].w[0] << 4);
        set32(c.r[v0], c.r[a0].w[0] + c.r[v0].w[0]);
        c.r[v0].d[0] = ld16(c.r[v0].w[0] + 7440u);
        cost(c, 10);
        const bool first = c.r[v0].d[0] == c.r[a3].d[0];
        c.r[t0].d[0] = c.r[a2].d[0];
        if (!first) {
            cost(c, 2);
            if (c.r[v0].d[0] != c.r[v1].d[0]) {
                c.r[t0].d[0] = 0u;
                cost(c, 2);
            }
        }
        cost(c, 2);
        if (c.r[t0].d[0] != 0u) {
            c.r[v0].d[0] = 1u;
            cost(c, 1);
            break;
        }
        set32(c.r[v0], c.r[t1].w[0] + 1u);
        c.r[t1].d[0] = c.r[v0].d[0] & 0xFFFFu;
        c.r[v0].d[0] = c.r[t1].sd[0] < 14 ? 1u : 0u;
        cost(c, 5);
        if (c.r[v0].d[0] != 0u) {
            if (cut_point(c, 0x0028CC60u)) return true;
            continue;
        }
        cost(c, 2);
        c.r[v0].d[0] = 0u;
        break;
    }
    cost(c, 2);
    return return_nothing(c);
}

// FUN_00292140 y FUN_002921C0: en los objetos de +76, +80 y +84 que no sean 0, pone Set en la media +66 y despues le aplica Keep.
template <std::uint32_t Set, std::uint32_t Keep>
bool update_child_flags_66(Cpu &c) {
    const std::uint32_t self = c.r[a0].w[0];
    const auto update = [&](int reg) {
        cost(c, 3);
        if (c.r[reg].d[0] != 0u) {
            const std::uint32_t flags = c.r[reg].w[0] + 66u;
            c.r[v1].d[0] = ld16(flags) | Set;
            st16(flags, static_cast<std::uint16_t>(c.r[v1].w[0]));
            c.r[v1].d[0] = ld16(flags) & Keep;
            st16(flags, static_cast<std::uint16_t>(c.r[v1].w[0]));
            cost(c, 6);
        }
    };
    set32(c.r[a1], ld32(self + 76u));
    update(a1);
    set32(c.r[a1], ld32(self + 80u));
    update(a1);
    set32(c.r[a0], ld32(self + 84u));
    update(a0);
    cost(c, 2);
    return return_nothing(c);
}

bool set_flag_32_in_children_00292140(Cpu &c) { return update_child_flags_66<32u, 65519u>(c); }
bool set_flag_16_in_children_002921C0(Cpu &c) { return update_child_flags_66<16u, 65503u>(c); }

// FUN_002B0AB0: si la palabra en +0 no es 0, recorre las palabras en +8 y +4 hasta la que apunta a a0 y escribe ahi la palabra
// en +4 de a0; despues pone a cero +0, +4 y +88 y escribe 65535 en la media +92.
bool unlink_002B0AB0(Cpu &c) {
    const std::uint32_t self = c.r[a0].w[0];
    const auto clear = [&] {
        st32(self + 4u, 0u);
        c.r[v1].d[0] = 65535u;
        st32(self, 0u);
        st32(self + 88u, 0u);
        cost(c, 6);
        st16(self + 92u, static_cast<std::uint16_t>(c.r[v1].w[0]));
        return leave(c);
    };
    set32(c.r[v1], ld32(self));
    cost(c, 3);
    if (c.r[v1].d[0] == 0u) return clear();
    set32(c.r[a1], c.r[v1].w[0] + 8u);
    lw(c, v1, v1, 8);
    cost(c, 4);
    if (c.r[v1].d[0] == c.r[a0].d[0]) {
        lw(c, v1, a0, 4);
        cost(c, 3);
        const bool linked = c.r[v1].d[0] != 0u;
        cost(c, 2);
        st32(c.r[a1].w[0], linked ? c.r[v1].w[0] : 0u);
        return clear();
    }
    set32(c.r[a1], c.r[v1].w[0] + 4u);
    lw(c, v1, v1, 4);
    cost(c, 4);
    if (c.r[v1].d[0] == c.r[a0].d[0]) {
        lw(c, v1, a0, 4);
        cost(c, 1);
    } else {
        bool again;
        do {
            set32(c.r[a1], c.r[v1].w[0] + 4u);
            lw(c, v1, v1, 4);
            cost(c, 7);
            again = c.r[v1].d[0] != c.r[a0].d[0];
            if (again && cut_point(c, 0x002B0ADCu)) return true;
        } while (again);
        cost(c, 2);
        lw(c, v1, a0, 4);
    }
    st32(c.r[a1].w[0], c.r[v1].w[0]);
    cost(c, 1);
    return clear();
}

// FUN_00292AA0: v0 = 1 si la media en +16816 es 7, 3, 2, 1 o 0, o si la media en +16818 es la de gp-30436; vuelve a 0 si esa
// media es la de gp-30616 o la de gp-30612.
bool match_halves_00292AA0(Cpu &c) {
    c.r[a1].d[0] = ld16(c.r[a0].w[0] + 16816u);
    set32(c.r[v1], 7u);
    cost(c, 4);
    const bool seven = c.r[a1].d[0] == c.r[v1].d[0];
    c.r[v0].d[0] = 0u;
    bool other = false;
    if (!seven) {
        set32(c.r[v1], 3u);
        cost(c, 3);
        if (c.r[a1].d[0] != c.r[v1].d[0]) {
            set32(c.r[v1], 2u);
            cost(c, 3);
            if (c.r[a1].d[0] != c.r[v1].d[0]) {
                set32(c.r[v1], 1u);
                cost(c, 3);
                if (c.r[a1].d[0] != c.r[v1].d[0]) {
                    cost(c, 2);
                    other = c.r[a1].d[0] != 0u;
                }
            }
        }
    }
    if (!other) c.r[v0].d[0] = 1u;
    c.r[a0].d[0] = ld16(c.r[a0].w[0] + 16818u);
    cost(c, 2);
    c.r[v1].d[0] = ld16(c.r[gp].w[0] - 30436u);
    cost(c, 3);
    if (c.r[v1].d[0] == c.r[a0].d[0]) {
        c.r[v0].d[0] = 1u;
        cost(c, 1);
    }
    c.r[v1].d[0] = ld16(c.r[gp].w[0] - 30616u);
    c.r[v1].d[0] = c.r[v1].d[0] ^ c.r[a0].d[0];
    c.r[v1].d[0] = c.r[v1].d[0] < 1u ? 1u : 0u;
    cost(c, 5);
    if (c.r[v1].d[0] == 0u) {
        c.r[v1].d[0] = ld16(c.r[gp].w[0] - 30612u);
        c.r[v1].d[0] = c.r[v1].d[0] ^ c.r[a0].d[0];
        c.r[v1].d[0] = c.r[v1].d[0] < 1u ? 1u : 0u;
        cost(c, 3);
    }
    cost(c, 2);
    if (c.r[v1].d[0] != 0u) {
        c.r[v0].d[0] = 0u;
        cost(c, 1);
    }
    cost(c, 2);
    return leave(c);
}

// FUN_0028CE70: para 10 bloques de 560 bytes busca en la tabla de a1 (202 palabras) la que apunta a +6944 del bloque
// y la pone a 0, escribe 65535 en la media +7438 y resta 1 a la media en a1+808.
bool clear_entries_0028CE70(Cpu &c) {
    c.r[t3].d[0] = 0u;
    c.r[a3].d[0] = 65535u;
    cost(c, 2);
    bool again;
    do {
        c.r[a2].d[0] = c.r[t3].d[0] & 65535u;
        c.r[t1].d[0] = 0u;
        set32(c.r[v1], c.r[a2].w[0] << 3);
        set32(c.r[a2], c.r[v1].w[0] - c.r[a2].w[0]);
        set32(c.r[v1], c.r[a2].w[0] << 2);
        set32(c.r[v1], c.r[a2].w[0] + c.r[v1].w[0]);
        set32(c.r[v1], c.r[v1].w[0] << 4);
        set32(c.r[t0], c.r[a0].w[0] + c.r[v1].w[0]);
        set32(c.r[a2], c.r[t0].w[0] + 6944u);
        cost(c, 10);
        for (;;) {
            c.r[v1].d[0] = c.r[t1].d[0] & 65535u;
            set32(c.r[v1], c.r[v1].w[0] << 2);
            set32(c.r[t2], c.r[a1].w[0] + c.r[v1].w[0]);
            set32(c.r[v1], ld32(c.r[t2].w[0]));
            cost(c, 6);
            if (c.r[v1].d[0] == c.r[a2].d[0]) {
                cost(c, 2);
                break;
            }
            set32(c.r[v1], c.r[t1].w[0] + 1u);
            c.r[t1].d[0] = c.r[v1].d[0] & 65535u;
            c.r[v1].d[0] = c.r[t1].sd[0] < 202 ? 1u : 0u;
            cost(c, 5);
            if (c.r[v1].d[0] != 0u) {
                if (cut_point(c, 0x0028CEA0u)) return true;
                continue;
            }
            c.r[t2].d[0] = 0u;
            cost(c, 1);
            break;
        }
        st32(c.r[t2].w[0], 0u);
        st16(c.r[t0].w[0] + 7438u, static_cast<std::uint16_t>(c.r[a3].w[0]));
        set32(c.r[v1], c.r[t3].w[0] + 1u);
        c.r[a2].d[0] = ld16(c.r[a1].w[0] + 808u);
        c.r[t3].d[0] = c.r[v1].d[0] & 65535u;
        c.r[v1].d[0] = c.r[t3].sd[0] < 10 ? 1u : 0u;
        set32(c.r[a2], c.r[a2].w[0] - 1u);
        cost(c, 9);
        again = c.r[v1].d[0] != 0u;
        st16(c.r[a1].w[0] + 808u, static_cast<std::uint16_t>(c.r[a2].w[0]));
        if (again && cut_point(c, 0x0028CE78u)) return true;
    } while (again);
    cost(c, 2);
    return leave(c);
}

// FUN_002A9420: en a0 y en el registro de 80 bytes que sigue, pone +16..+60 a cero salvo +28, +44 y +60, que quedan
// en 1.0. Devuelve a0.
bool init_records_002A9420(Cpu &c) {
    const auto reset = [&](std::uint32_t record) {
        for (std::uint32_t offset = 16u; offset <= 60u; offset += 4u) {
            const bool one = offset == 28u || offset == 44u || offset == 60u;
            st32(record + offset, one ? c.r[a1].w[0] : 0u);
        }
    };
    c.r[a1].sd[0] = static_cast<std::int32_t>(0x3F800000u);
    set32(c.r[a2], c.r[a0].w[0] + 80u);
    set32(c.r[v1], c.r[a0].w[0] + 160u);
    c.r[at].d[0] = c.r[a2].d[0] < c.r[v1].d[0] ? 1u : 0u;
    reset(c.r[a0].w[0]);
    cost(c, 17);
    if (c.r[at].d[0] != 0u) {
        c.r[at].d[0] = c.r[a2].d[0] < c.r[v1].d[0] ? 1u : 0u;
        cost(c, 3);
        if (c.r[at].d[0] != 0u) {
            bool again;
            do {
                reset(c.r[a2].w[0]);
                set32(c.r[a2], c.r[a2].w[0] + 80u);
                c.r[v0].d[0] = c.r[a2].d[0] < c.r[v1].d[0] ? 1u : 0u;
                cost(c, 16);
                again = c.r[v0].d[0] != 0u;
                if (again && cut_point(c, 0x002A9470u)) return true;
            } while (again);
        }
    }
    cost(c, 2);
    move(c, v0, a0);
    return leave(c);
}

// FUN_002B0B40: guarda a1 en +88, enlaza a0 al final de la lista que empieza en +8 de a1 (encadenada por +4), escribe a1 en +0,
// pone +16..+40 (1.0 en +20) y el byte +32, y guarda a2 en la media +92.
bool append_002B0B40(Cpu &c) {
    st32(c.r[a0].w[0] + 88u, c.r[a1].w[0]);
    lw(c, a3, a0, 88);
    lw(c, v1, a3, 8);
    cost(c, 5);
    if (c.r[v1].d[0] == 0u) {
        cost(c, 2);
        st32(c.r[a3].w[0] + 8u, c.r[a0].w[0]);
        if (cut_point(c, 0x002B0B94u)) return true;
    } else {
        set32(c.r[a1], c.r[v1].w[0] + 4u);
        lw(c, v1, v1, 4);
        cost(c, 4);
        if (c.r[v1].d[0] == 0u) {
            cost(c, 2);
            st32(c.r[a1].w[0], c.r[a0].w[0]);
            if (cut_point(c, 0x002B0B94u)) return true;
        } else {
            set32(c.r[a1], c.r[v1].w[0] + 4u);
            lw(c, v1, v1, 4);
            cost(c, 4);
            if (c.r[v1].d[0] != 0u) {
                bool again;
                do {
                    set32(c.r[a1], c.r[v1].w[0] + 4u);
                    lw(c, v1, v1, 4);
                    cost(c, 7);
                    again = c.r[v1].d[0] != 0u;
                    if (again && cut_point(c, 0x002B0B74u)) return true;
                } while (again);
            }
            st32(c.r[a1].w[0], c.r[a0].w[0]);
            cost(c, 1);
        }
    }
    const std::uint32_t self = c.r[a0].w[0];
    st32(self, c.r[a3].w[0]);
    c.r[v1].sd[0] = static_cast<std::int32_t>(0x3F800000u);
    st32(self + 16u, 0u);
    st32(self + 20u, c.r[v1].w[0]);
    st32(self + 24u, 0u);
    st32(self + 28u, 0u);
    st32(self + 40u, 0u);
    st32(self + 36u, 0u);
    st8(self + 32u, 0u);
    cost(c, 11);
    st16(self + 92u, static_cast<std::uint16_t>(c.r[a2].w[0]));
    cost(c, 2);
    return leave(c);
}

// FUN_0028F760: busca entre 12 registros de 92 bytes el primero con la palabra +8 a 0; escribe ahi a1 y pone a cero +12..+18 y
// +20..+79, el byte +80 a 0 y 65535 en la media +84.
bool fill_free_record_0028F760(Cpu &c) {
    c.r[t1].d[0] = 0u;
    cost(c, 1);
    for (;;) {
        c.r[a2].d[0] = c.r[t1].d[0] & 65535u;
        set32(c.r[v1], c.r[a2].w[0] << 1);
        set32(c.r[v1], c.r[v1].w[0] + c.r[a2].w[0]);
        set32(c.r[v1], c.r[v1].w[0] << 3);
        set32(c.r[v1], c.r[v1].w[0] - c.r[a2].w[0]);
        set32(c.r[t0], c.r[v1].w[0] << 2);
        set32(c.r[a3], c.r[a0].w[0] + c.r[t0].w[0]);
        lw(c, v1, a3, 8);
        cost(c, 10);
        const bool used = c.r[v1].d[0] != 0u;
        set32(c.r[a2], c.r[a3].w[0] + 8u);
        if (!used) {
            st32(c.r[a2].w[0], c.r[a1].w[0]);
            st16(c.r[a3].w[0] + 12u, 0u);
            c.r[a2].d[0] = 0u;
            st8(c.r[a3].w[0] + 16u, 0u);
            st16(c.r[a3].w[0] + 18u, 0u);
            cost(c, 5);
            bool again;
            do {
                c.r[a1].d[0] = c.r[a2].d[0] & 65535u;
                set32(c.r[v1], c.r[a2].w[0] + 5u);
                set32(c.r[a1], c.r[a1].w[0] << 2);
                c.r[a2].d[0] = c.r[v1].d[0] & 65535u;
                set32(c.r[a1], c.r[a3].w[0] + c.r[a1].w[0]);
                c.r[v1].d[0] = c.r[a2].sd[0] < 15 ? 1u : 0u;
                for (std::uint32_t offset = 20u; offset <= 32u; offset += 4u) st32(c.r[a1].w[0] + offset, 0u);
                cost(c, 12);
                again = c.r[v1].d[0] != 0u;
                st32(c.r[a1].w[0] + 36u, 0u);
                if (again && cut_point(c, 0x0028F7A0u)) return true;
            } while (again);
            set32(c.r[a0], c.r[t0].w[0] + c.r[a0].w[0]);
            c.r[v1].d[0] = 65535u;
            st8(c.r[a0].w[0] + 80u, 0u);
            cost(c, 5);
            st16(c.r[a0].w[0] + 84u, static_cast<std::uint16_t>(c.r[v1].w[0]));
        } else {
            set32(c.r[v1], c.r[t1].w[0] + 1u);
            c.r[t1].d[0] = c.r[v1].d[0] & 65535u;
            c.r[v1].d[0] = c.r[t1].sd[0] < 12 ? 1u : 0u;
            cost(c, 5);
            if (c.r[v1].d[0] != 0u) {
                if (cut_point(c, 0x0028F764u)) return true;
                continue;
            }
        }
        break;
    }
    cost(c, 2);
    return leave(c);
}

// FUN_0028F800 y FUN_0028F6B0: recorren los 12 registros de 92 bytes: ponen a cero +12..+18 y +20..+79, el byte +80 a 0 y 65535
// en la media +84. 0028F800 pone ademas a 0 la palabra +8; 0028F6B0 termina poniendo a 0 la palabra +0 y el byte +4 de a0.
template <bool ClearWord8, std::uint32_t InnerBack, std::uint32_t OuterBack>
bool reset_records(Cpu &c) {
    c.r[v1].d[0] = 0u;
    c.r[a2].d[0] = 65535u;
    cost(c, 2);
    bool outer;
    do {
        c.r[t1].d[0] = c.r[v1].d[0] & 65535u;
        c.r[t2].d[0] = 0u;
        set32(c.r[a1], c.r[t1].w[0] << 1);
        set32(c.r[a1], c.r[a1].w[0] + c.r[t1].w[0]);
        set32(c.r[a1], c.r[a1].w[0] << 3);
        set32(c.r[a1], c.r[a1].w[0] - c.r[t1].w[0]);
        set32(c.r[a1], c.r[a1].w[0] << 2);
        set32(c.r[t0], c.r[a0].w[0] + c.r[a1].w[0]);
        if constexpr (ClearWord8) st32(c.r[t0].w[0] + 8u, 0u);
        st16(c.r[t0].w[0] + 12u, 0u);
        st8(c.r[t0].w[0] + 16u, 0u);
        st16(c.r[t0].w[0] + 18u, 0u);
        cost(c, 12);
        bool again;
        do {
            c.r[a1].d[0] = c.r[t2].d[0] & 65535u;
            set32(c.r[a3], c.r[a1].w[0] << 2);
            set32(c.r[a3], c.r[t0].w[0] + c.r[a3].w[0]);
            set32(c.r[a1], c.r[t2].w[0] + 5u);
            st32(c.r[a3].w[0] + 20u, 0u);
            c.r[t2].d[0] = c.r[a1].d[0] & 65535u;
            st32(c.r[a3].w[0] + 24u, 0u);
            c.r[a1].d[0] = c.r[t2].sd[0] < 15 ? 1u : 0u;
            st32(c.r[a3].w[0] + 28u, 0u);
            st32(c.r[a3].w[0] + 32u, 0u);
            cost(c, 12);
            again = c.r[a1].d[0] != 0u;
            st32(c.r[a3].w[0] + 36u, 0u);
            if (again && cut_point(c, InnerBack)) return true;
        } while (again);
        set32(c.r[a1], c.r[t1].w[0] << 1);
        set32(c.r[v1], c.r[v1].w[0] + 1u);
        set32(c.r[a1], c.r[a1].w[0] + c.r[t1].w[0]);
        c.r[v1].d[0] = c.r[v1].d[0] & 65535u;
        set32(c.r[a3], c.r[a1].w[0] << 3);
        set32(c.r[a3], c.r[a3].w[0] - c.r[t1].w[0]);
        c.r[a1].d[0] = c.r[v1].sd[0] < 12 ? 1u : 0u;
        set32(c.r[a3], c.r[a3].w[0] << 2);
        set32(c.r[a3], c.r[a0].w[0] + c.r[a3].w[0]);
        st8(c.r[a3].w[0] + 80u, 0u);
        cost(c, 12);
        outer = c.r[a1].d[0] != 0u;
        st16(c.r[a3].w[0] + 84u, static_cast<std::uint16_t>(c.r[a2].w[0]));
        if (outer && cut_point(c, OuterBack)) return true;
    } while (outer);
    if constexpr (ClearWord8) {
        cost(c, 2);
    } else {
        st32(c.r[a0].w[0], 0u);
        cost(c, 3);
        st8(c.r[a0].w[0] + 4u, 0u);
    }
    return leave(c);
}
bool reset_records_0028F800(Cpu &c) { return reset_records<true, 0x0028F838u, 0x0028F808u>(c); }
bool reset_records_0028F6B0(Cpu &c) { return reset_records<false, 0x0028F6E8u, 0x0028F6B8u>(c); }

// FUN_002A2CF0: pone a 0 el byte +166 y escribe en la media +164: 2 si la media en +1078 es 29 o mas; si es menor, 1, salvo que
// combate+sin_entrada no sea 0 y la media en +16816 sea 3, y entonces 2.
bool set_half_164_002A2CF0(Cpu &c) {
    st8(c.r[a0].w[0] + 166u, 0u);
    c.r[a1].d[0] = ld16(c.r[a0].w[0] + 1078u);
    c.r[v1].d[0] = c.r[a1].sd[0] < 29 ? 1u : 0u;
    cost(c, 5);
    if (c.r[v1].d[0] != 0u) {
        cost(c, 2);
        c.r[v1].d[0] = 0u;
        if (cut_point(c, 0x002A2D1Cu)) return true;
    } else {
        c.r[at].d[0] = c.r[a1].sd[0] < 38 ? 1u : 0u;
        cost(c, 3);
        if (c.r[at].d[0] != 0u) {
            cost(c, 2);
            c.r[v1].d[0] = 1u;
        } else {
            c.r[v1].d[0] = 2u;
            cost(c, 1);
        }
    }
    c.r[v1].d[0] = c.r[v1].d[0] & 65535u;
    c.r[v1].d[0] = c.r[v1].d[0] < 1u ? 1u : 0u;
    cost(c, 5);
    const auto store = [&] { st16(c.r[a0].w[0] + 164u, static_cast<std::uint16_t>(c.r[v1].w[0])); };
    if (c.r[v1].d[0] == 0u) {
        li(c, v1, 2);
        cost(c, 3);
        store();
        if (cut_point(c, 0x002A2D64u)) return true;
    } else {
        set32(c.r[v1], ld32(c.r[gp].w[0] - 28968u));
        c.r[v1].d[0] = ld8(c.r[v1].w[0] + combate::sin_entrada);
        cost(c, 4);
        if (c.r[v1].d[0] == 0u) {
            li(c, v1, 1);
            cost(c, 3);
            store();
            if (cut_point(c, 0x002A2D64u)) return true;
        } else {
            c.r[a1].d[0] = ld16(c.r[a0].w[0] + 16816u);
            li(c, v1, 3);
            cost(c, 4);
            if (c.r[a1].d[0] == c.r[v1].d[0]) {
                li(c, v1, 2);
                cost(c, 3);
                store();
            } else {
                li(c, v1, 1);
                store();
                cost(c, 2);
            }
        }
    }
    cost(c, 2);
    cost(c, 2);
    return leave(c);
}

// FUN_0028B1F0: entre los 202 punteros de a0 devuelve el mayor de las medias con signo +436 de los que tienen los bytes +480 y
// +352 distintos de 0 y la media +496 igual a 1 o 2 (-1 si no hay); vuelve en cuanto el nuevo mayor es 2.
bool scan_max_half_436_0028B1F0(Cpu &c) {
    set32(c.r[t2], 0u - 1u);
    c.r[t1].d[0] = 0u;
    li(c, a1, 2);
    li(c, a3, 1);
    c.r[a2].d[0] = 1u;
    cost(c, 5);
    bool again;
    do {
        c.r[v0].d[0] = c.r[t1].d[0] & 65535u;
        set32(c.r[v0], c.r[v0].w[0] << 2);
        set32(c.r[v0], c.r[a0].w[0] + c.r[v0].w[0]);
        set32(c.r[v1], ld32(c.r[v0].w[0]));
        cost(c, 6);
        if (c.r[v1].d[0] != 0u) {
            c.r[v0].d[0] = ld8(c.r[v1].w[0] + 480u);
            cost(c, 3);
            if (c.r[v0].d[0] != 0u) {
                c.r[v0].d[0] = ld16(c.r[v1].w[0] + 496u);
                cost(c, 3);
                const bool first = c.r[v0].d[0] == c.r[a3].d[0];
                move(c, t0, a2);
                if (!first) {
                    cost(c, 2);
                    if (c.r[v0].d[0] != c.r[a1].d[0]) {
                        c.r[t0].d[0] = 0u;
                        cost(c, 1);
                    }
                }
                cost(c, 2);
                if (c.r[t0].d[0] != 0u) {
                    c.r[v0].d[0] = ld8(c.r[v1].w[0] + 352u);
                    cost(c, 3);
                    if (c.r[v0].d[0] != 0u) {
                        c.r[v0].sd[0] = static_cast<std::int16_t>(ld16(c.r[v1].w[0] + 436u));
                        c.r[v1].d[0] = c.r[t2].d[0] << 48;
                        c.r[v1].d[0] = static_cast<std::uint64_t>(c.r[v1].sd[0] >> 48);
                        c.r[at].d[0] = c.r[v1].sd[0] < c.r[v0].sd[0] ? 1u : 0u;
                        cost(c, 6);
                        if (c.r[at].d[0] != 0u) {
                            cost(c, 2);
                            const bool more = c.r[v0].d[0] != c.r[a1].d[0];
                            move(c, t2, v0);
                            if (!more) {
                                cost(c, 2);
                                cost(c, 2);
                                return leave(c);
                            }
                        }
                    }
                }
            }
        }
        set32(c.r[v0], c.r[t1].w[0] + 1u);
        c.r[t1].d[0] = c.r[v0].d[0] & 65535u;
        c.r[v0].d[0] = c.r[t1].sd[0] < 202 ? 1u : 0u;
        cost(c, 5);
        again = c.r[v0].d[0] != 0u;
        if (again && cut_point(c, 0x0028B204u)) return true;
    } while (again);
    move(c, v0, t2);
    cost(c, 1);
    cost(c, 2);
    return leave(c);
}

// FUN_0029CE40: con estado_accion en 2 carga en f1 la palabra de 0x0046F960, F968 o F970 segun la accion (265, 266, 264 o
// 263); v0 = 1 si f1 es cero o si +16868 es mayor que f1.
bool pick_limit_0029CE40(Cpu &c) {
    c.r[a1].d[0] = ld16(c.r[a0].w[0] + luchador::estado_accion);
    c.f[1] = 0u;
    li(c, v1, 2);
    cost(c, 5);
    const bool other = c.r[a1].d[0] != c.r[v1].d[0];
    c.r[v0].d[0] = 0u;
    if (!other) {
        const auto load = [&](std::uint32_t back) {
            c.r[v1].sd[0] = static_cast<std::int32_t>(0x00470000u);
            cost(c, 3);
            c.f[1] = ld32(c.r[v1].w[0] - back);
        };
        const auto last = [&] {
            c.r[v1].sd[0] = static_cast<std::int32_t>(0x00470000u);
            c.f[1] = ld32(c.r[v1].w[0] - 1680u);
            cost(c, 2);
        };
        c.r[a1].d[0] = ld16(c.r[a0].w[0] + luchador::accion);
        li(c, v1, accion_luchador::embestida_lateral_abajo);
        cost(c, 4);
        if (c.r[a1].d[0] != c.r[v1].d[0]) {
            li(c, v1, accion_luchador::embestida_lateral_arriba);
            cost(c, 3);
            if (c.r[a1].d[0] != c.r[v1].d[0]) {
                li(c, v1, 264);
                cost(c, 3);
                if (c.r[a1].d[0] != c.r[v1].d[0]) {
                    li(c, v1, 263);
                    cost(c, 3);
                    if (c.r[a1].d[0] != c.r[v1].d[0]) {
                        cost(c, 2);
                    } else {
                        load(1696u);
                    }
                } else {
                    load(1688u);
                }
            } else {
                last();
            }
        } else {
            last();
        }
    }
    c.f[0] = 0u;
    fpu_compare(c, fp::key(c.f[1]) == fp::key(c.f[0]));
    cost(c, 5);
    if ((c.fcr31 & kFpuCondition) != 0u) {
        cost(c, 2);
        c.r[v0].d[0] = 1u;
        if (cut_point(c, 0x0029CED8u)) return true;
    } else {
        c.f[0] = ld32(c.r[a0].w[0] + 16868u);
        fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[1]));
        cost(c, 4);
        if ((c.fcr31 & kFpuCondition) != 0u) {
            cost(c, 2);
            return leave(c);
        }
        c.r[v0].d[0] = 1u;
        cost(c, 1);
    }
    cost(c, 2);
    cost(c, 2);
    return leave(c);
}

// FUN_0029C120: convierte el float en +16868 a entero, se queda con los 16 bits bajos y lo compara como float con la media
// en 0x0046F958; v0 = 1 si no es menor.
bool at_least_half_0029C120(Cpu &c) {
    std::uint64_t value = c.r[a0].d[0];
    std::uint32_t real = ld32(static_cast<std::uint32_t>(value) + 16868u);
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x4F000000u);
    c.f[0] = c.r[v0].w[0];
    fpu_compare(c, fp::key(c.f[0]) <= fp::key(real));
    cost(c, 7);
    if ((c.fcr31 & kFpuCondition) == 0u) {
        c.f[0] = fp::cvt_w_s(real);
        value = word(c.f[0]);
        cost(c, 4);
        value &= 0xFFFFu;
    } else {
        c.f[0] = fp::ee::sub(c.fcr31, real, c.f[0]);
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x80000000u);
        c.f[0] = fp::cvt_w_s(c.f[0]);
        value = word(c.f[0]);
        value |= c.r[v0].d[0];
        value &= 0xFFFFu;
        cost(c, 7);
    }
    cost(c, 2);
    if (static_cast<std::int64_t>(value) >= 0) {
        c.f[0] = static_cast<std::uint32_t>(value);
        cost(c, 3);
        real = fp::cvt_s_w(c.f[0]);
    } else {
        set32(c.r[v1], static_cast<std::uint32_t>(value) >> 1);
        c.r[v0].d[0] = value & 1u;
        c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
        c.f[0] = c.r[v1].w[0];
        real = fp::cvt_s_w(c.f[0]);
        real = fp::ee::add(c.fcr31, real, real);
        cost(c, 7);
    }
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x00470000u);
    c.r[v0].d[0] = ld16(c.r[v0].w[0] - 1704u);
    cost(c, 4);
    if (c.r[v0].sd[0] >= 0) {
        c.f[0] = c.r[v0].w[0];
        cost(c, 3);
        c.f[0] = fp::cvt_s_w(c.f[0]);
    } else {
        set32(c.r[v1], c.r[v0].w[0] >> 1);
        c.r[v0].d[0] = c.r[v0].d[0] & 1u;
        c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
        c.f[0] = c.r[v1].w[0];
        c.f[0] = fp::cvt_s_w(c.f[0]);
        c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[0]);
        cost(c, 7);
    }
    fpu_compare(c, fp::key(real) < fp::key(c.f[0]));
    cost(c, 3);
    const bool take = (c.fcr31 & kFpuCondition) == 0u;
    set32(c.r[v0], 1u);
    if (!take) {
        c.r[v0].d[0] = 0u;
        cost(c, 1);
    }
    cost(c, 2);
    return leave(c);
}

// FUN_0029C1F0: convierte el float en +16868 a entero, se queda con los 16 bits bajos y lo compara como float con la media
// en 0x00470018; v0 = 1 si es menor.
bool below_half_0029C1F0(Cpu &c) {
    std::uint64_t value = c.r[a0].d[0];
    std::uint32_t real = ld32(static_cast<std::uint32_t>(value) + 16868u);
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x4F000000u);
    c.f[0] = c.r[v0].w[0];
    fpu_compare(c, fp::key(c.f[0]) <= fp::key(real));
    cost(c, 7);
    if ((c.fcr31 & kFpuCondition) == 0u) {
        c.f[0] = fp::cvt_w_s(real);
        value = word(c.f[0]);
        cost(c, 4);
        value &= 0xFFFFu;
    } else {
        c.f[0] = fp::ee::sub(c.fcr31, real, c.f[0]);
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x80000000u);
        c.f[0] = fp::cvt_w_s(c.f[0]);
        value = word(c.f[0]);
        value |= c.r[v0].d[0];
        value &= 0xFFFFu;
        cost(c, 7);
    }
    cost(c, 2);
    if (static_cast<std::int64_t>(value) >= 0) {
        c.f[0] = static_cast<std::uint32_t>(value);
        cost(c, 3);
        real = fp::cvt_s_w(c.f[0]);
    } else {
        set32(c.r[v1], static_cast<std::uint32_t>(value) >> 1);
        c.r[v0].d[0] = value & 1u;
        c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
        c.f[0] = c.r[v1].w[0];
        real = fp::cvt_s_w(c.f[0]);
        real = fp::ee::add(c.fcr31, real, real);
        cost(c, 7);
    }
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x00470000u);
    c.r[v0].d[0] = ld16(c.r[v0].w[0] + 24u);
    cost(c, 4);
    if (c.r[v0].sd[0] >= 0) {
        c.f[0] = c.r[v0].w[0];
        cost(c, 3);
        c.f[0] = fp::cvt_s_w(c.f[0]);
    } else {
        set32(c.r[v1], c.r[v0].w[0] >> 1);
        c.r[v0].d[0] = c.r[v0].d[0] & 1u;
        c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
        c.f[0] = c.r[v1].w[0];
        c.f[0] = fp::cvt_s_w(c.f[0]);
        c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[0]);
        cost(c, 7);
    }
    fpu_compare(c, fp::key(real) < fp::key(c.f[0]));
    cost(c, 3);
    const bool take = (c.fcr31 & kFpuCondition) != 0u;
    set32(c.r[v0], 1u);
    if (!take) {
        c.r[v0].d[0] = 0u;
        cost(c, 1);
    }
    cost(c, 2);
    return leave(c);
}

// FUN_0028D260: recorre 14 elementos de 560 bytes, siete por vuelta, y en cada uno escribe 0 y 1 en las medias de un
// bloque (desde +7440 del primero de la vuelta).
bool clear_blocks_0028D260(Cpu &c) {
    c.r[t0].d[0] = 0u;
    li(c, a1, 1);
    cost(c, 2);
    bool again;
    do {
        c.r[a2].d[0] = c.r[t0].d[0] & 0xFFFFu;
        set32(c.r[v1], c.r[t0].w[0] + 7u);
        c.r[t0].d[0] = c.r[v1].d[0] & 0xFFFFu;
        set32(c.r[v1], c.r[a2].w[0] << 3);
        set32(c.r[a3], c.r[v1].w[0] - c.r[a2].w[0]);
        set32(c.r[a2], c.r[a3].w[0] << 2);
        c.r[v1].d[0] = c.r[t0].sd[0] < 14 ? 1u : 0u;
        set32(c.r[a2], c.r[a3].w[0] + c.r[a2].w[0]);
        set32(c.r[a2], c.r[a2].w[0] << 4);
        set32(c.r[a2], c.r[a0].w[0] + c.r[a2].w[0]);
        const std::uint32_t item = c.r[a2].w[0];
        const std::uint16_t one = static_cast<std::uint16_t>(c.r[a1].w[0]);
        for (std::uint32_t base : {7440u, 8000u, 8560u, 9120u, 9680u, 10240u}) {
            st16(item + base, 0u);
            st16(item + base + 12u, 0u);
            st16(item + base + 2u, 0u);
            st16(item + base + 4u, one);
            st16(item + base + 6u, 0u);
            st16(item + base + 8u, one);
        }
        st16(item + 10800u, 0u);
        st16(item + 10812u, 0u);
        st16(item + 10802u, 0u);
        st16(item + 10804u, one);
        st16(item + 10806u, 0u);
        cost(c, 53);
        again = c.r[v1].d[0] != 0u;
        st16(item + 10808u, one);
        if (again && cut_point(c, 0x0028D268u)) return true;
    } while (again);
    cost(c, 2);
    return leave(c);
}

// FUN_0028E700: inicia 12 elementos de 92 bytes (media +12, byte +16 y media +18 a cero, palabras +20..+79 a cero,
// byte +80 a cero y 65535 en la media +84), pone a cero +0 y +4 de a0 y, si la palabra +8 del elemento de indice
// a1+1 no es cero, suma 1 a su media +12.
bool init_slots_0028E700(Cpu &c) {
    c.r[v0].d[0] = c.r[a1].d[0] & 0xFFFFu;
    c.r[t1].d[0] = 0u;
    set32(c.r[v0], c.r[v0].w[0] + 1u);
    c.r[a3].d[0] = c.r[v0].d[0] & 0xFFFFu;
    c.r[v1].d[0] = 65535u;
    cost(c, 5);
    bool outer;
    do {
        c.r[a1].d[0] = c.r[t1].d[0] & 0xFFFFu;
        c.r[t0].d[0] = 0u;
        set32(c.r[v0], c.r[a1].w[0] << 1);
        set32(c.r[v0], c.r[v0].w[0] + c.r[a1].w[0]);
        set32(c.r[v0], c.r[v0].w[0] << 3);
        set32(c.r[v0], c.r[v0].w[0] - c.r[a1].w[0]);
        set32(c.r[v0], c.r[v0].w[0] << 2);
        set32(c.r[v0], c.r[a0].w[0] + c.r[v0].w[0]);
        st16(c.r[v0].w[0] + 12u, 0u);
        set32(c.r[a2], c.r[v0].w[0] + 8u);
        st8(c.r[v0].w[0] + 16u, 0u);
        st16(c.r[v0].w[0] + 18u, 0u);
        cost(c, 13);
        bool again;
        do {
            c.r[v0].d[0] = c.r[t0].d[0] & 0xFFFFu;
            set32(c.r[a1], c.r[v0].w[0] << 2);
            set32(c.r[a1], c.r[a2].w[0] + c.r[a1].w[0]);
            set32(c.r[v0], c.r[t0].w[0] + 5u);
            st32(c.r[a1].w[0] + 12u, 0u);
            c.r[t0].d[0] = c.r[v0].d[0] & 0xFFFFu;
            st32(c.r[a1].w[0] + 16u, 0u);
            c.r[v0].d[0] = c.r[t0].sd[0] < 15 ? 1u : 0u;
            st32(c.r[a1].w[0] + 20u, 0u);
            st32(c.r[a1].w[0] + 24u, 0u);
            cost(c, 12);
            again = c.r[v0].d[0] != 0u;
            st32(c.r[a1].w[0] + 28u, 0u);
            if (again && cut_point(c, 0x0028E748u)) return true;
        } while (again);
        set32(c.r[v0], c.r[t1].w[0] + 1u);
        st8(c.r[a2].w[0] + 72u, 0u);
        c.r[t1].d[0] = c.r[v0].d[0] & 0xFFFFu;
        c.r[v0].d[0] = c.r[t1].sd[0] < 12 ? 1u : 0u;
        cost(c, 6);
        outer = c.r[v0].d[0] != 0u;
        st16(c.r[a2].w[0] + 76u, static_cast<std::uint16_t>(c.r[v1].w[0]));
        if (outer && cut_point(c, 0x0028E714u)) return true;
    } while (outer);
    c.r[v1].d[0] = c.r[a3].d[0] & 0xFFFFu;
    st32(c.r[a0].w[0], 0u);
    set32(c.r[v0], c.r[v1].w[0] << 1);
    st8(c.r[a0].w[0] + 4u, 0u);
    set32(c.r[v0], c.r[v0].w[0] + c.r[v1].w[0]);
    set32(c.r[v0], c.r[v0].w[0] << 3);
    set32(c.r[v0], c.r[v0].w[0] - c.r[v1].w[0]);
    set32(c.r[v0], c.r[v0].w[0] << 2);
    set32(c.r[v1], c.r[a0].w[0] + c.r[v0].w[0]);
    lw(c, v0, v1, 8);
    c.r[v0].d[0] = c.r[v0].d[0] < 1u ? 1u : 0u;
    cost(c, 14);
    if (c.r[v0].d[0] == 0u) {
        c.r[v0].d[0] = ld16(c.r[v1].w[0] + 12u);
        set32(c.r[v0], c.r[v0].w[0] + 1u);
        cost(c, 4);
        st16(c.r[v1].w[0] + 12u, static_cast<std::uint16_t>(c.r[v0].w[0]));
        if (cut_point(c, 0x0028E7C8u)) return true;
    }
    cost(c, 2);
    c.r[v0].d[0] = 0u;
    cost(c, 2);
    return leave(c);
}

// FUN_002B4580: limita f12 a [0, 200] y lo guarda en +96. Si +104 no es menor que el float en 0x004700D8 pone 4 en +82; si
// no, pone +82 en 0 y lo incrementa mientras +96 no sea menor que el elemento de la tabla de u16 en 0x004700C8 (hasta 5).
bool func_002B4580(Cpu &c) {
    c.f[0] = 0u;
    fpu_compare(c, fp::key(c.f[12]) < fp::key(c.f[0]));
    cost(c, 5);
    if ((c.fcr31 & kFpuCondition) != 0u) {
        c.f[12] = c.f[0];
        cost(c, 1);
    }
    c.r[v1].sd[0] = static_cast<std::int32_t>(0x43480000u);
    c.f[0] = c.r[v1].w[0];
    fpu_compare(c, fp::key(c.f[12]) <= fp::key(c.f[0]));
    cost(c, 6);
    if ((c.fcr31 & kFpuCondition) == 0u) {
        c.f[12] = c.f[0];
        cost(c, 1);
    }
    st32(c.r[a0].w[0] + 96u, c.f[12]);
    c.r[v1].sd[0] = static_cast<std::int32_t>(0x00470000u);
    c.f[0] = ld32(c.r[v1].w[0] + 216u);
    c.f[1] = ld32(c.r[a0].w[0] + 104u);
    fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
    cost(c, 7);
    if ((c.fcr31 & kFpuCondition) == 0u) {
        li(c, v1, 4);
        cost(c, 3);
        st16(c.r[a0].w[0] + 82u, static_cast<std::uint16_t>(c.r[v1].w[0]));
        if (cut_point(c, 0x002B4650u)) {
            return true;
        }
    } else {
        c.r[a2].sd[0] = static_cast<std::int32_t>(0x00470000u);
        st16(c.r[a0].w[0] + 82u, 0u);
        c.r[a3].d[0] = 0u;
        set32(c.r[a2], c.r[a2].w[0] + 200u);
        cost(c, 4);
        for (;;) {
            c.r[v1].d[0] = c.r[a3].d[0] & 65535u;
            set32(c.r[v1], c.r[v1].w[0] << 1);
            set32(c.r[v1], c.r[a2].w[0] + c.r[v1].w[0]);
            c.r[v1].d[0] = ld16(c.r[v1].w[0]);
            cost(c, 6);
            // El elemento viene de una carga sin signo: la conversion es directa.
            c.f[0] = c.r[v1].w[0];
            cost(c, 3);
            c.f[1] = fp::cvt_s_w(c.f[0]);
            c.f[0] = ld32(c.r[a0].w[0] + 96u);
            fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[1]));
            cost(c, 4);
            if ((c.fcr31 & kFpuCondition) == 0u) {
                c.r[a1].d[0] = ld16(c.r[a0].w[0] + 82u);
                set32(c.r[v1], c.r[a3].w[0] + 1u);
                c.r[a3].d[0] = c.r[v1].d[0] & 65535u;
                c.r[v1].d[0] = c.r[a3].sd[0] < 5 ? 1u : 0u;
                set32(c.r[a1], c.r[a1].w[0] + 1u);
                cost(c, 7);
                const bool more = c.r[v1].d[0] != 0u;
                st16(c.r[a0].w[0] + 82u, static_cast<std::uint16_t>(c.r[a1].w[0]));
                if (more) {
                    if (cut_point(c, 0x002B45E0u)) {
                        return true;
                    }
                    continue;
                }
                cost(c, 1);
            }
            break;
        }
    }
    cost(c, 2);
    cost(c, 2);
    c.pc = c.r[ra].w[0];
    return true;
}

// FUN_002B38A0: con (a0 & 0xFFFF) - 16 menor que 10 (sin signo) salta por la tabla en 0x00470190; cada destino conocido deja
// una constante en v0 y f0. Fuera de rango deja f0 = 1.0.
bool func_002B38A0(Cpu &c, std::uint32_t depth) {
    for (;;) {
        set32(c.r[v0], (c.r[a0].w[0] & 65535u) - 16u);
        li(c, v1, 0x3F800000u);
        c.f[0] = 0x3F800000u;
        cost(c, 7);
        if (c.r[v0].d[0] >= 10u) {
            cost(c, 2);
            return leave(c);
        }
        li(c, v1, 0x00470190u);
        const std::uint32_t target = ld32((c.r[v0].w[0] << 2) + 0x00470190u);
        li(c, v0, target);
        cost(c, 7);
        c.pc = target;
        std::uint32_t value = 0u;
        int cycles = 5;
        switch (target) {
        case 0x002B38A0u: continue;
        case 0x002B38D8u:
        case 0x002B38ECu:
        case 0x002B3900u: value = 0x3E75C28Fu; break;
        case 0x002B3914u: value = 0x3E570A3Du; break;
        case 0x002B3928u:
        case 0x002B3964u: value = 0x3E4CCCCDu; break;
        case 0x002B393Cu:
        case 0x002B3978u: value = 0x3E19999Au; break;
        case 0x002B3950u: value = 0x3E3851ECu; break;
        case 0x002B398Cu:
            value = 0x3E19999Au;
            cycles = 3;
            break;
        case 0x002B3998u:
            cost(c, 2);
            return leave(c);
        default: return tail(c, target, depth);
        }
        li(c, v0, value);
        c.f[0] = value;
        cost(c, cycles);
        cost(c, 2);
        return leave(c);
    }
}

// FUN_002A4E20: arma un valor con la tabla de floats en 0x004701D0 (indice +16524), los u16 en 0x0046FE80..0x0046FE98 y
// el float +16320 / 200; le suma +16316 si es negativo, le pone como piso la suma de los dos u16, lo limita por arriba
// a 200, y lo guarda en +16316. Los u16 se cargan sin signo, asi que la conversion a float es directa.
bool func_002A4E20(Cpu &c) {
    c.r[v1].sd[0] = 0x00470000;
    c.r[a2].d[0] = ld16(c.r[a0].w[0] + 16524u);
    c.r[a3].d[0] = ld16(c.r[v1].w[0] - 384u);
    c.r[a1].sd[0] = 0x00470000;
    set32(c.r[a1], c.r[a1].w[0] + 464u);
    set32(c.r[a2], c.r[a2].w[0] << 2);
    c.r[v1].sd[0] = 0x00470000;
    set32(c.r[a1], c.r[a1].w[0] + c.r[a2].w[0]);
    c.r[v1].d[0] = ld16(c.r[v1].w[0] - 376u);
    c.f[3] = ld32(c.r[a1].w[0]);
    set32(c.r[v1], c.r[v1].w[0] - c.r[a3].w[0]);
    c.f[0] = c.r[v1].w[0];
    cost(c, 14);
    c.f[2] = fp::cvt_s_w(c.f[0]);
    c.f[0] = c.r[a3].w[0];
    cost(c, 3);
    c.f[1] = fp::cvt_s_w(c.f[0]);
    c.r[v1].sd[0] = 0x00470000;
    c.r[a2].d[0] = ld16(c.r[v1].w[0] - 368u);
    c.f[0] = 0u;
    c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
    c.f[0] = ld32(c.r[a0].w[0] + 16320u);
    c.f[5] = fp::ee::madd(c.fcr31, c.facc, c.f[2], c.f[3]);
    c.r[v1].sd[0] = 0x00470000;
    c.r[a1].d[0] = ld16(c.r[v1].w[0] - 360u);
    c.r[v1].sd[0] = 0x43480000;
    c.f[1] = c.r[v1].w[0];
    c.f[3] = fp::ee::div(c.fcr31, c.f[0], c.f[1]);
    set32(c.r[v1], c.r[a1].w[0] - c.r[a2].w[0]);
    c.f[2] = c.r[v1].w[0];
    cost(c, 19);
    c.f[4] = fp::cvt_s_w(c.f[2]);
    c.f[0] = c.r[a2].w[0];
    cost(c, 3);
    c.f[2] = fp::cvt_s_w(c.f[0]);
    c.f[1] = ld32(c.r[a0].w[0] + 16316u);
    c.f[0] = 0u;
    c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[2]);
    fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
    cost(c, 7);
    c.f[2] = fp::ee::madd(c.fcr31, c.facc, c.f[4], c.f[3]);
    if ((c.fcr31 & kFpuCondition) == 0u) {
        c.f[1] = c.f[0];
    }
    c.f[0] = fp::ee::add(c.fcr31, c.f[5], c.f[2]);
    cost(c, 2);
    set32(c.r[v1], c.r[a3].w[0] + c.r[a2].w[0]);
    c.f[1] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
    c.f[0] = c.r[v1].w[0];
    c.f[0] = fp::cvt_s_w(c.f[0]);
    fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
    cost(c, 8);
    if ((c.fcr31 & kFpuCondition) != 0u) {
        cost(c, 2);
        c.f[1] = c.f[0];
    }
    c.r[v1].sd[0] = 0x43480000;
    c.f[0] = c.r[v1].w[0];
    fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
    cost(c, 6);
    if ((c.fcr31 & kFpuCondition) == 0u) {
        cost(c, 2);
        c.f[1] = c.f[0];
    }
    if (cut_point(c, 0x002A4F48u)) {
        return true;
    }
    cost(c, 2);
    st32(c.r[a0].w[0] + 16316u, c.f[1]);
    cost(c, 2);
    return leave(c);
}

// FUN_002B40B0: guarda f12 (no menor que 0) como medidor, limita +104 al float en 0x004700D8, cuenta en +86 cuantos de los
// 7 u16 de 0x004700E0 no superan +104 y pone en +82 el 4 o el indice segun la tabla de u16 en 0x004700C8.
bool func_002B40B0(Cpu &c) {
    c.f[0] = 0u;
    fpu_compare(c, fp::key(c.f[12]) < fp::key(c.f[0]));
    cost(c, 5);
    const bool negative = (c.fcr31 & kFpuCondition) != 0u;
    st32(c.r[a0].w[0] + estado_luchador::medidor, c.f[12]);
    if (negative) {
        cost(c, 2);
        st32(c.r[a0].w[0] + estado_luchador::medidor, c.f[0]);
        if (cut_point(c, 0x002B40C4u)) {
            return true;
        }
    }
    c.r[v1].sd[0] = 0x00470000;
    c.r[a1].sd[0] = 0x00470000;
    c.f[0] = ld32(c.r[v1].w[0] + 216u);
    c.f[1] = ld32(c.r[a0].w[0] + 104u);
    fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
    cost(c, 7);
    const bool over = (c.fcr31 & kFpuCondition) == 0u;
    c.f[2] = ld32(c.r[a1].w[0] + 216u);
    if (over) {
        cost(c, 2);
        st32(c.r[a0].w[0] + 104u, c.f[2]);
        if (cut_point(c, 0x002B40E0u)) {
            return true;
        }
    }
    c.r[a2].sd[0] = 0x00470000;
    st16(c.r[a0].w[0] + 86u, 0u);
    c.r[a3].d[0] = 0u;
    set32(c.r[a2], c.r[a2].w[0] + 224u);
    cost(c, 4);
    bool more = true;
    while (more) {
        c.r[v1].d[0] = c.r[a3].d[0] & 65535u;
        set32(c.r[v1], c.r[v1].w[0] << 1);
        set32(c.r[v1], c.r[a2].w[0] + c.r[v1].w[0]);
        c.r[v1].d[0] = ld16(c.r[v1].w[0]);
        cost(c, 6);
        c.f[0] = c.r[v1].w[0];
        cost(c, 3);
        c.f[1] = fp::cvt_s_w(c.f[0]);
        c.f[0] = ld32(c.r[a0].w[0] + 104u);
        fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[1]));
        cost(c, 4);
        if ((c.fcr31 & kFpuCondition) == 0u) {
            c.r[v1].d[0] = ld16(c.r[a0].w[0] + 86u);
            set32(c.r[v1], c.r[v1].w[0] + 1u);
            cost(c, 4);
            st16(c.r[a0].w[0] + 86u, static_cast<std::uint16_t>(c.r[v1].w[0]));
            if (cut_point(c, 0x002B4140u)) {
                return true;
            }
        }
        set32(c.r[v1], c.r[a3].w[0] + 1u);
        c.r[a3].d[0] = c.r[v1].d[0] & 65535u;
        c.r[v1].d[0] = c.r[a3].sd[0] < 7 ? 1u : 0u;
        cost(c, 5);
        more = c.r[v1].d[0] != 0u;
        if (more && cut_point(c, 0x002B40F0u)) {
            return true;
        }
    }
    c.f[0] = ld32(c.r[a0].w[0] + 104u);
    fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[2]));
    cost(c, 4);
    if ((c.fcr31 & kFpuCondition) == 0u) {
        li(c, v1, 4);
        cost(c, 3);
        st16(c.r[a0].w[0] + 82u, static_cast<std::uint16_t>(c.r[v1].w[0]));
        if (cut_point(c, 0x002B41E0u)) {
            return true;
        }
    } else {
        c.r[a2].sd[0] = 0x00470000;
        st16(c.r[a0].w[0] + 82u, 0u);
        c.r[a3].d[0] = 0u;
        set32(c.r[a2], c.r[a2].w[0] + 200u);
        cost(c, 4);
        for (;;) {
            c.r[v1].d[0] = c.r[a3].d[0] & 65535u;
            set32(c.r[v1], c.r[v1].w[0] << 1);
            set32(c.r[v1], c.r[a2].w[0] + c.r[v1].w[0]);
            c.r[v1].d[0] = ld16(c.r[v1].w[0]);
            cost(c, 6);
            c.f[0] = c.r[v1].w[0];
            cost(c, 3);
            c.f[1] = fp::cvt_s_w(c.f[0]);
            c.f[0] = ld32(c.r[a0].w[0] + 96u);
            fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[1]));
            cost(c, 4);
            if ((c.fcr31 & kFpuCondition) == 0u) {
                c.r[a1].d[0] = ld16(c.r[a0].w[0] + 82u);
                set32(c.r[v1], c.r[a3].w[0] + 1u);
                c.r[a3].d[0] = c.r[v1].d[0] & 65535u;
                c.r[v1].d[0] = c.r[a3].sd[0] < 5 ? 1u : 0u;
                set32(c.r[a1], c.r[a1].w[0] + 1u);
                cost(c, 7);
                const bool again = c.r[v1].d[0] != 0u;
                st16(c.r[a0].w[0] + 82u, static_cast<std::uint16_t>(c.r[a1].w[0]));
                if (again) {
                    if (cut_point(c, 0x002B4174u)) {
                        return true;
                    }
                    continue;
                }
            }
            break;
        }
    }
    cost(c, 2);
    cost(c, 2);
    return leave(c);
}

// FUN_002B3AB0: deja en a0+104 el f12 recortado a [0, float 0x4700D8]; pone en +86 cuantos de los 7 u16 de 0x4700E0
// quedan debajo de +104 y en +82 el indice de los 5 de 0x4700C8 que alcanza +96; copia +104 en +108. Con +104 en el
// maximo, +82 = 4.
bool func_002B3AB0(Cpu &c) {
    c.f[0] = 0u;
    fpu_compare(c, fp::key(c.f[12]) < fp::key(c.f[0]));
    cost(c, 5);
    const bool negative = (c.fcr31 & kFpuCondition) != 0;
    st32(c.r[a0].w[0] + 104u, c.f[12]);
    if (negative) {
        cost(c, 2);
        st32(c.r[a0].w[0] + 104u, c.f[0]);
        if (cut_point(c, 0x002B3AC4u)) return true;
    }
    c.r[v1].sd[0] = 0x00470000;
    c.r[a1].sd[0] = 0x00470000;
    c.f[0] = ld32(c.r[v1].w[0] + 216u);
    c.f[1] = ld32(c.r[a0].w[0] + 104u);
    fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
    cost(c, 7);
    const bool above = !(c.fcr31 & kFpuCondition);
    c.f[2] = ld32(c.r[a1].w[0] + 216u);
    if (above) {
        cost(c, 2);
        st32(c.r[a0].w[0] + 104u, c.f[2]);
        if (cut_point(c, 0x002B3AE0u)) return true;
    }
    c.r[a2].sd[0] = 0x00470000;
    st16(c.r[a0].w[0] + 86u, 0u);
    c.r[a3].d[0] = 0u;
    set32(c.r[a2], c.r[a2].w[0] + 224u);
    cost(c, 4);
    // El u16 de la tabla a2 + 2*a3 como float en f1.
    const auto entry = [&c]() {
        c.r[v1].d[0] = c.r[a3].d[0] & 65535u;
        set32(c.r[v1], c.r[v1].w[0] << 1);
        set32(c.r[v1], c.r[a2].w[0] + c.r[v1].w[0]);
        c.r[v1].d[0] = ld16(c.r[v1].w[0]);
        cost(c, 6);
        if (c.r[v1].sd[0] >= 0) {
            c.f[0] = c.r[v1].w[0];
            cost(c, 3);
            c.f[1] = fp::cvt_s_w(c.f[0]);
        } else {
            set32(c.r[a1], c.r[v1].w[0] >> 1);
            c.r[v1].d[0] &= 1u;
            c.r[a1].d[0] |= c.r[v1].d[0];
            c.f[0] = c.r[a1].w[0];
            c.f[1] = fp::cvt_s_w(c.f[0]);
            c.f[1] = fp::ee::add(c.fcr31, c.f[1], c.f[1]);
            cost(c, 7);
        }
    };
    bool again = false;
    do {
        entry();
        c.f[0] = ld32(c.r[a0].w[0] + 104u);
        fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[1]));
        cost(c, 4);
        if (!(c.fcr31 & kFpuCondition)) {
            c.r[v1].d[0] = ld16(c.r[a0].w[0] + 86u);
            set32(c.r[v1], c.r[v1].w[0] + 1u);
            cost(c, 4);
            st16(c.r[a0].w[0] + 86u, static_cast<std::uint16_t>(c.r[v1].w[0]));
            if (cut_point(c, 0x002B3B40u)) return true;
        }
        set32(c.r[v1], c.r[a3].w[0] + 1u);
        c.r[a3].d[0] = c.r[v1].d[0] & 65535u;
        c.r[v1].d[0] = c.r[a3].sd[0] < 7 ? 1u : 0u;
        cost(c, 5);
        again = c.r[v1].d[0] != 0u;
        if (again && cut_point(c, 0x002B3AF0u)) return true;
    } while (again);
    c.f[0] = ld32(c.r[a0].w[0] + 104u);
    fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[2]));
    cost(c, 4);
    if (!(c.fcr31 & kFpuCondition)) {
        li(c, v1, 4);
        cost(c, 3);
        st16(c.r[a0].w[0] + 82u, static_cast<std::uint16_t>(c.r[v1].w[0]));
        if (cut_point(c, 0x002B3BE0u)) return true;
    } else {
        c.r[a2].sd[0] = 0x00470000;
        st16(c.r[a0].w[0] + 82u, 0u);
        c.r[a3].d[0] = 0u;
        set32(c.r[a2], c.r[a2].w[0] + 200u);
        cost(c, 4);
        for (;;) {
            entry();
            c.f[0] = ld32(c.r[a0].w[0] + 96u);
            fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[1]));
            cost(c, 4);
            if ((c.fcr31 & kFpuCondition) == 0) {
                c.r[a1].d[0] = ld16(c.r[a0].w[0] + 82u);
                set32(c.r[v1], c.r[a3].w[0] + 1u);
                c.r[a3].d[0] = c.r[v1].d[0] & 65535u;
                c.r[v1].d[0] = c.r[a3].sd[0] < 5 ? 1u : 0u;
                set32(c.r[a1], c.r[a1].w[0] + 1u);
                cost(c, 7);
                const bool more = c.r[v1].d[0] != 0u;
                st16(c.r[a0].w[0] + 82u, static_cast<std::uint16_t>(c.r[a1].w[0]));
                if (more) {
                    if (cut_point(c, 0x002B3B74u)) return true;
                    continue;
                }
            }
            break;
        }
    }
    c.f[0] = ld32(c.r[a0].w[0] + 104u);
    cost(c, 3);
    st32(c.r[a0].w[0] + 108u, c.f[0]);
    cost(c, 2);
    return return_nothing(c);
}

}  // namespace clean
