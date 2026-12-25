// combat: funciones limpias (overrides_clean.cpp explica el contrato). Lo incluye overrides_clean.cpp.
// Los campos con nombre (combate::) son los de docs/re/STRUCTS.json; los demas se nombran por su desplazamiento: no se sabe que son.

namespace clean {

// Tres palabras seguidas del combate, de +2216 a +2224, que se fijan y se borran juntas. Que guardan no se sabe.
constexpr std::uint32_t kCombatWords2216 = 2216u, kCombatWords2220 = 2220u, kCombatWord2224 = 2224u;

// FUN_0027B920: combate+2216 = a1, combate+2220 = a2. Evidencia: traduccion. Confianza: alta en lo que hace.
bool combat_set_words_2216_0027B920(Cpu &c) {
    const std::uint32_t combat = argument(c, 0);
    st32(combat + kCombatWords2216, argument(c, 1));
    cost(c, 3);
    st32(combat + kCombatWords2220, argument(c, 2));
    return return_nothing(c);
}

// FUN_0027B910: combate+2224 = a1. Confianza: alta en lo que hace.
bool combat_set_word_2224_0027B910(Cpu &c) {
    st32(argument(c, 0) + kCombatWord2224, argument(c, 1));
    cost(c, 2);
    return return_nothing(c);
}

// FUN_0027B930: pone en 0 las tres palabras de +2216 a +2224. Confianza: alta en lo que hace.
bool combat_clear_words_2216_0027B930(Cpu &c) {
    const std::uint32_t combat = argument(c, 0);
    st32(combat + kCombatWords2216, 0u);
    st32(combat + kCombatWords2220, 0u);
    cost(c, 4);
    st32(combat + kCombatWord2224, 0u);
    return return_nothing(c);
}

// FUN_0027FE20: borra el byte combate+2239 y suma 1 al contador de 16 bits combate+2244. v1 queda con la cuenta nueva (sin
// recortar a 16 bits), como en el original. Que cuenta no se sabe. Confianza: alta en lo que hace.
bool combat_count_2244_0027FE20(Cpu &c) {
    const std::uint32_t combat = argument(c, 0);
    st8(combat + 2239u, 0u);
    const std::uint32_t count = ld16(combat + 2244u) + 1u;
    li(c, v1, count);
    cost(c, 5);
    st16(combat + 2244u, static_cast<std::uint16_t>(count));
    return return_nothing(c);
}

// FUN_0027A850: marca a0+422 = 1 y guarda el byte bajo de a1 en a0+423. v1 queda en 1. a0 es la estructura que la traduccion
// llama "partida"; que significan los dos bytes no se sabe. Confianza: alta en lo que hace.
bool match_set_bytes_422_0027A850(Cpu &c) {
    const std::uint32_t match = argument(c, 0);
    li(c, v1, 1u);
    st8(match + 422u, 1u);
    cost(c, 4);
    st8(match + 423u, static_cast<std::uint8_t>(argument(c, 1)));
    return return_nothing(c);
}

// FUN_00277CB0: 1 si el valor de 16 bits de a0+420 es 20, si no 0. Confianza: alta en lo que hace.
bool combat_value_420_is_20(Cpu &c) {
    const std::uint32_t value = ld16(argument(c, 0) + 420u);
    cost(c, 4);
    return return_unsigned(c, value == 20u ? 1u : 0u);
}

// ---- lote 4 (2026-12-13) ----

// FUN_00283660 y FUN_00283670: si el valor de 16 bits de a0+2 tiene el bit 2 (mascara 4) o alguno de los bits 1-2 (mascara 6).
// Que banderas son no se sabe. Confianza: alta en lo que hace.
bool flags_2_test(Cpu &c, std::uint32_t mask) {
    const std::uint32_t flags = ld16(argument(c, 0) + 2u);
    cost(c, 4);
    return return_unsigned(c, (flags & mask) != 0u ? 1u : 0u);
}

// FUN_001D4480: a0+344 = a1 y a0+348 = a2. Confianza: alta en lo que hace.
bool set_words_344_001D4480(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    st32(object + 344u, argument(c, 1));
    cost(c, 3);
    st32(object + 348u, argument(c, 2));
    return return_nothing(c);
}

// FUN_0028A550: el luchador del hueco a1 (16 bits bajos) de un equipo: la palabra de equipo+64+4*hueco (combate::equipos: 2
// equipos con punteros a luchador en +64). v0 queda con la palabra cargada. Confianza: alta en lo que hace; el equipo, media.
bool team_get_fighter_raw_0028A550(Cpu &c) {
    const std::uint32_t team = argument(c, 0);
    const std::uint32_t slot = static_cast<std::uint32_t>(c.r[a1].d[0] & 0xFFFFu);
    cost(c, 5);
    return return_word(c, ld32(team + 4u * slot + 64u));
}

// FUN_0027F910: 1 si el valor de 16 bits de a0 es 1, si no 0. v1 queda en 1. Confianza: alta en lo que hace.
bool value_is_one_0027F910(Cpu &c) {
    const bool one = ld16(argument(c, 0)) == 1u;
    li(c, v1, 1u);
    cost(c, one ? 7 : 6);
    return return_unsigned(c, one ? 1u : 0u);
}

// FUN_001DA700 y FUN_001DA6D0: miran la palabra a0+144. Si es -1 (sin valor) las dos dan 1; si no, la primera da 1 si no es 0
// y la segunda si es 2. v1 queda con la palabra. Que guarda +144 no se sabe. Confianza: alta en lo que hace.
bool word_144_unset_or_nonzero_001DA700(Cpu &c) {
    const std::uint32_t word = ld32(argument(c, 0) + 144u);
    li(c, v1, word);
    if (word == 0xFFFFFFFFu) {
        cost(c, 7);
        return return_word(c, 1u);
    }
    cost(c, 8);
    return return_unsigned(c, word != 0u ? 1u : 0u);
}
bool word_144_unset_or_two(Cpu &c) {
    const std::uint32_t word = ld32(argument(c, 0) + 144u);
    li(c, v1, word);
    if (word == 0xFFFFFFFFu) {
        cost(c, 7);
        return return_word(c, 1u);
    }
    cost(c, 9);
    return return_unsigned(c, word == 2u ? 1u : 0u);
}

// ---- lote 5 (2026-12-13) ----

// FUN_00352EF0: pone 0xFFFF en el valor de 16 bits de gp-28616 (v1 queda en 0xFFFF). Que es no se sabe. Confianza: alta en lo que hace.
bool global_28616_unset(Cpu &c) {
    c.r[v1].d[0] = 0xFFFFu;
    cost(c, 3);
    st16(reg(c, gp) - 28616u, 0xFFFFu);
    return return_nothing(c);
}

// FUN_002B0C40 y FUN_0033FA00: devuelven a0 sin tocar nada. Confianza: alta.
bool identity(Cpu &c) {
    cost(c, 2);
    return return_self(c);
}

// FUN_001D57B0: pone en 0 la palabra de a0 y devuelve a0. Confianza: alta en lo que hace.
bool clear_first_word_001D57B0(Cpu &c) {
    st32(argument(c, 0), 0u);
    cost(c, 3);
    return return_self(c);
}

// FUN_00389770: borra los valores de 16 bits de a0 y a0+784 y el byte +832 del combate en curso. v1 queda con el combate.
// Confianza: alta en lo que hace.
bool clear_784_and_combat_832_00389770(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    st16(object, 0u);
    st16(object + 784u, 0u);
    const std::uint32_t combat = current_combat(c);
    li(c, v1, combat);
    cost(c, 5);
    st8(combat + 832u, 0u);
    return return_nothing(c);
}

// FUN_00498D60: guarda el decimal 0x3EB2B8C3 (~0.349) en 0x470008. v1 queda en 0x470000. Confianza: alta en lo que hace.
bool set_global_470008(Cpu &c) {
    li(c, v1, 0x00470000u);
    cost(c, 5);
    st32(0x00470008u, 0x3EB2B8C3u);
    return return_nothing(c);
}

// FUN_003382E0 y FUN_00338560: constructores. Ponen la tabla de metodos (0x4CAF28; o 0x4CAF18 en +32 y 0x4CAF08 en +12 y +28)
// y borran los campos; devuelven a0. Confianza: alta en lo que hace; que sean tablas virtuales, media.
bool construct_4caf28(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    st32(object + 12u, 0x004CAF28u);
    st16(object, 0u);
    cost(c, 7);
    st32(object + 4u, 0u);
    return return_self(c);
}
bool construct_4caf18(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    li(c, v1, 0x004CAF08u);
    st32(object + 32u, 0x004CAF18u);
    st32(object + 12u, 0x004CAF08u);
    st16(object, 0u);
    st32(object + 4u, 0u);
    st32(object + 28u, 0x004CAF08u);
    st16(object + 16u, 0u);
    cost(c, 13);
    st32(object + 20u, 0u);
    return return_self(c);
}

// FUN_00338860: inicializa un registro: +0 = 0xFFFF, +2 = 0xFFFE, +4 = 0xFFFF (16 bits) y +24..+32 = 0; devuelve a0. v1 queda en
// 0xFFFF. Confianza: alta en lo que hace.
bool record_init_ffff_00338860(Cpu &c) {
    const std::uint32_t record = argument(c, 0);
    c.r[v1].d[0] = 0xFFFFu;
    st16(record, 0xFFFFu);
    st16(record + 2u, 0xFFFEu);
    st16(record + 4u, 0xFFFFu);
    st32(record + 24u, 0u);
    st32(record + 28u, 0u);
    cost(c, 10);
    st32(record + 32u, 0u);
    return return_self(c);
}

// FUN_00492880: escribe (1.0, -10.0, 0, 1.0) en 0x4686D0..0x4686DC. v1 queda en 0x470000. Confianza: alta en lo que hace.
bool set_globals_4686d0(Cpu &c) {
    constexpr std::uint32_t kOne = 0x3F800000u, kMinusTen = 0xC1200000u, kBase = 0x00470000u - 31024u;
    st32(kBase, kOne);
    st32(kBase + 4u, kMinusTen);
    st32(kBase + 8u, 0u);
    li(c, v1, 0x00470000u);
    cost(c, 11);
    st32(kBase + 12u, kOne);
    return return_nothing(c);
}

// FUN_003C28D0: la palabra de la tabla 0x408680 por indice (16 bits bajos de a0). v1 queda con 4 * indice. Confianza: alta.
bool word_table_408680(Cpu &c) {
    const std::uint32_t offset = static_cast<std::uint32_t>(c.r[a0].d[0] & 0xFFFFu) << 2;
    li(c, v1, offset);
    cost(c, 7);
    return return_word(c, ld32(0x00408680u + offset));
}

// FUN_00333790: arma un registro desde a1: +0 = a1, +4 = palabra a1+28, +16 = 1 y +22 = 0 (16 bits). v1 queda en 1.
// Confianza: alta en lo que hace.
bool record_from_source_00333790(Cpu &c) {
    const std::uint32_t record = argument(c, 0), source = argument(c, 1);
    st32(record, source);
    li(c, v1, 1u);
    st32(record + 4u, ld32(source + 28u));
    st16(record + 16u, 1u);
    cost(c, 7);
    st16(record + 22u, 0u);
    return return_nothing(c);
}

// FUN_003337B0: inicializa: +0 y +4 = 0, byte +12 = 1 y dos vectores (0, 0, 0, 1.0) en +32 y +48; devuelve a0. v1 queda en 1.0.
// Confianza: alta en lo que hace.
bool record_init_two_vectors_003337B0(Cpu &c) {
    constexpr std::uint32_t kOne = 0x3F800000u;
    const std::uint32_t record = argument(c, 0);
    st32(record, 0u);
    st32(record + 4u, 0u);
    li(c, v1, kOne);
    st8(record + 12u, 1u);
    for (const std::uint32_t vector : {32u, 48u}) {
        st32(record + vector, 0u);
        st32(record + vector + 4u, 0u);
        st32(record + vector + 8u, 0u);
        st32(record + vector + 12u, kOne);
    }
    cost(c, 15);
    return return_self(c);
}

// FUN_00352E50: prepara una pantalla: estado de 16 bits en 0, pantalla::paso en 0, +72 = 1800.0, +64 = a1 (16 bits), byte +76
// = 0. v1 queda con 1800.0. Confianza: alta en lo que hace; que +72 sea un tiempo, baja.
bool screen_reset_1800_00352E50(Cpu &c) {
    constexpr std::uint32_t k1800 = 0x44E10000u;
    const std::uint32_t screen = argument(c, 0);
    st16(screen, 0u);
    li(c, v1, k1800);
    st16(screen + pantalla::paso, 0u);
    st32(screen + 72u, k1800);
    st16(screen + 64u, static_cast<std::uint16_t>(argument(c, 1)));
    cost(c, 7);
    st8(screen + 76u, 0u);
    return return_nothing(c);
}

// ---- lote 6 (2026-12-13) ----

// FUN_003B5340: si el registro esta activo (byte a0+0 distinto de 0) y su palabra +8 no es -1, le suma a1. v1 queda con el byte,
// con -1 o con la suma, segun el camino, como en el original. Confianza: alta en lo que hace.
bool active_record_add_to_8(Cpu &c) {
    const std::uint32_t record = argument(c, 0);
    const std::uint32_t active = ld8(record);
    c.r[v1].d[0] = active;
    if (active == 0u) {
        cost(c, 5);
        return return_nothing(c);
    }
    const std::uint32_t value = ld32(record + 8u);
    if (value == 0xFFFFFFFFu) {
        li(c, v1, 0xFFFFFFFFu);
        cost(c, 9);
        return return_nothing(c);
    }
    const std::uint32_t sum = value + argument(c, 1);
    li(c, v1, sum);
    st32(record + 8u, sum);
    cost(c, 11);
    return return_nothing(c);
}

// FUN_003B5370: vacia un registro de 72 bytes: palabras y valores de 16 bits en 0 salvo +40 = 5, y el byte +1 = 0. v1 queda en 5.
// Que es el 5 no se sabe. Confianza: alta en lo que hace.
bool record_reset_72(Cpu &c) {
    const std::uint32_t record = argument(c, 0);
    st32(record + 12u, 0u);
    li(c, v1, 5u);
    for (const std::uint32_t at : {16u, 18u, 20u}) st16(record + at, 0u);
    st32(record + 24u, 0u);
    for (const std::uint32_t at : {28u, 30u, 32u, 34u, 36u, 38u}) st16(record + at, 0u);
    st16(record + 40u, 5u);
    st16(record + 42u, 0u);
    for (const std::uint32_t at : {44u, 48u, 52u}) st32(record + at, 0u);
    st16(record + 56u, 0u);
    st16(record + 58u, 0u);
    st32(record + 60u, 0u);
    st32(record + 64u, 0u);
    st16(record + 68u, 0u);
    st32(record + 8u, 0u);
    cost(c, 25);
    st8(record + 1u, 0u);
    return return_nothing(c);
}

// FUN_0028A690: el equipo contrario: combate::equipos del combate en curso + 132 * ((indice + 1) & 1), con el indice de 16 bits en
// a0+60. Que a0 sea un equipo y +60 su indice se deduce de que el resultado es un equipo (2 de 132 bytes); no se comprobo.
// v1 queda con 132 * indice contrario. La rama del original para un indice negativo no puede darse (es un valor de 16 bits + 1).
// Confianza: alta en lo que hace; media en el sentido.
bool combat_opposite_team_0028A690(Cpu &c) {
    const std::uint32_t other = (ld16(argument(c, 0) + 60u) + 1u) & 1u;
    const std::uint32_t offset = other * 132u;
    li(c, v1, offset);
    cost(c, 11);
    return return_word(c, current_combat(c) + offset + combate::equipos);
}

// FUN_001D7950: constructor: tabla de metodos 0x4BFA10 en +116, campos en 0, +76 = 1.0 y byte +114 = 0; devuelve a0. v1 queda en
// 1.0. Confianza: alta en lo que hace; que sea una tabla virtual, media.
bool construct_4bfa10(Cpu &c) {
    constexpr std::uint32_t kOne = 0x3F800000u;
    const std::uint32_t object = argument(c, 0);
    li(c, v1, kOne);
    st32(object + 116u, 0x004BFA10u);
    for (const std::uint32_t at : {0u, 4u, 8u, 12u, 16u, 20u, 32u, 36u, 40u, 44u, 48u, 52u, 56u, 64u, 68u, 72u}) st32(object + at, 0u);
    st32(object + 76u, kOne);
    cost(c, 24);
    st8(object + 114u, 0u);
    return return_self(c);
}

// FUN_0027B780: 1 si la fase (combate::fase, si a0 es el combate) es 1 y el valor de 16 bits de a0+772 es 4 o 3; si no, 0. v1 queda
// con la ultima constante comparada. Confianza: alta en lo que hace; que a0 sea el combate, media (funcion vecina de las de combate).
bool phase_one_and_772_is_4_or_3(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    li(c, v1, 1u);
    if (ld16(object + combate::fase) != fase_combate::pelea) {
        cost(c, 6);
        return return_unsigned(c, 0u);
    }
    const std::uint32_t value = ld16(object + 772u);
    li(c, v1, 4u);
    if (value == 4u) {
        cost(c, 11);
        return return_unsigned(c, 1u);
    }
    li(c, v1, 3u);
    cost(c, value == 3u ? 14 : 15);
    return return_unsigned(c, value == 3u ? 1u : 0u);
}

// FUN_00277CC0: si la fase de a0 es 6 y su valor +420 es 20: pone +426 = -1, +420 = 11 y prepara el registro global 0x5116F8 (+20
// = 1.0, +36 y +40 = 0, byte +32 = 0); devuelve 1. Si no, 0. Parece la otra mitad de FUN_00277CB0 (pregunta lo mismo, +420 == 20; sin otra evidencia). Que son los estados
// no se sabe. v0/v1 como el original. Confianza: alta en lo que hace.
bool phase_six_advance_420_00277CC0(Cpu &c) {
    constexpr std::uint32_t kOne = 0x3F800000u, kRecord = 0x00510000u + 5880u;
    const std::uint32_t object = argument(c, 0);
    li(c, v1, 6u);
    if (ld16(object) != 6u) {
        cost(c, 6);
        return return_unsigned(c, 0u);
    }
    li(c, v1, 20u);
    if (ld16(object + 420u) != 20u) {
        cost(c, 10);
        return return_unsigned(c, 0u);
    }
    st16(object + 426u, 0xFFFFu);
    st32(kRecord + 20u, kOne);
    st32(kRecord + 40u, 0u);
    st32(kRecord + 36u, 0u);
    st8(kRecord + 32u, 0u);
    li(c, v1, 11u);
    st16(object + 420u, 11u);
    cost(c, 22);
    return return_unsigned(c, 1u);
}

// FUN_0027F930: 1 si la fase del combate es 2, hay escena (combate::escena), su byte +334 no es 0 y el decimal +84 del objeto de su
// palabra +240 es negativo (c.lt.s con la FPU); si no, 0. v1 y f0 quedan como en el original. Que son esos campos no se sabe.
// Confianza: alta en lo que hace; media en que a0 sea el combate.
bool combat_scene_value_negative_0027F930(Cpu &c) {
    const std::uint32_t combat = argument(c, 0);
    li(c, v1, 2u);
    if (ld16(combat + combate::fase) != fase_combate::escena_bba) {
        cost(c, 6);
        return return_unsigned(c, 0u);
    }
    const std::uint32_t scene = ld32(combat + combate::escena);
    if (scene == 0u) {
        cost(c, 9);
        return return_unsigned(c, 0u);
    }
    const std::uint32_t flag = ld8(scene + 334u);
    c.r[v1].d[0] = flag;
    if (flag == 0u) {
        cost(c, 12);
        return return_unsigned(c, 0u);
    }
    const std::uint32_t object = ld32(scene + reproductor_escena::guion);
    li(c, v1, object);
    c.f[0] = 0u;
    const bool negative = fp::key(ld32(object + 84u)) < fp::key(0u);
    fpu_compare(c, negative);
    cost(c, negative ? 19 : 18);
    return return_unsigned(c, negative ? 1u : 0u);
}

// ---- lote 7 (2026-12-13) ----

// FUN_00289BF0: interpolacion con t = *a2 recortado: t <= 0 da *a1, t >= 1 da *a0 y en el medio *a1 + (*a0 - *a1) * t (add.s al
// acumulador, sub.s y madd.s como el original). v0 queda en 1.0 si t > 0. Confianza: alta en lo que hace.
bool lerp_clamped_00289BF0(Cpu &c) {
    constexpr std::uint32_t kOne = 0x3F800000u;
    const std::uint32_t t = ld32(argument(c, 2));
    const bool not_positive = fp::key(t) <= fp::key(0u);
    fpu_compare(c, not_positive);
    if (not_positive) {
        cost(c, 10);
        return return_float(c, Float{ld32(argument(c, 1))});
    }
    li(c, v0, kOne);
    const bool below_one = fp::key(t) < fp::key(kOne);
    fpu_compare(c, below_one);
    if (!below_one) {
        cost(c, 15);
        return return_float(c, Float{ld32(argument(c, 0))});
    }
    const std::uint32_t from = ld32(argument(c, 1)), to = ld32(argument(c, 0));
    c.facc = fp::ee::add(c.fcr31, 0u, from);
    const std::uint32_t difference = fp::ee::sub(c.fcr31, to, from);
    cost(c, 20);
    return return_float(c, Float{fp::ee::madd(c.fcr31, c.facc, difference, t)});
}

// ---- lote 8 (2026-12-14) ----

// FUN_0027B1C0: copia un registro de 70 bytes campo por campo de a1 a a0 (bytes 0 y 1; palabras 8, 12, 24, 44, 48, 52, 60 y 64;
// mitades 16..42 de dos en dos, 56, 58 y 68) y devuelve a0. v1 queda con la mitad +68 y f0 con la palabra +64. Los bytes
// 2..7 y los huecos no se copian. Supone origen y destino sin solaparse (el original intercala lecturas y escrituras).
// Confianza: alta en lo que hace; que registro es no se sabe.
bool copy_record_70(Cpu &c) {
    const std::uint32_t to = argument(c, 0), from = argument(c, 1);
    st8(to, ld8(from));
    st8(to + 1u, ld8(from + 1u));
    for (std::uint32_t offset : {8u, 12u}) st32(to + offset, ld32(from + offset));
    for (std::uint32_t offset : {16u, 18u, 20u}) st16(to + offset, static_cast<std::uint16_t>(ld16(from + offset)));
    st32(to + 24u, ld32(from + 24u));
    for (std::uint32_t offset = 28u; offset <= 42u; offset += 2u)
        st16(to + offset, static_cast<std::uint16_t>(ld16(from + offset)));
    for (std::uint32_t offset : {44u, 48u, 52u}) st32(to + offset, ld32(from + offset));
    for (std::uint32_t offset : {56u, 58u}) st16(to + offset, static_cast<std::uint16_t>(ld16(from + offset)));
    const std::uint32_t last_float = ld32(from + 64u);
    const std::uint32_t last_half = ld16(from + 68u);
    st32(to + 60u, ld32(from + 60u));
    st32(to + 64u, last_float);
    st16(to + 68u, static_cast<std::uint16_t>(last_half));
    c.f[0] = last_float;
    c.r[v1].d[0] = last_half;
    cost(c, 50);
    return return_self(c);
}

// ---- lote 9 (2026-12-14) ----

// FUN_00281DC0: 1 si las palabras a0+1992 y a0+1996 son las dos 0; si no, 0 (con un punto de corte al final). v1 queda con la
// ultima leida. Confianza: alta en lo que hace; que son no se sabe.
bool words_1992_1996_both_zero_00281DC0(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    const std::uint32_t first = ld32(object + combate::escena_atacante);
    li(c, v1, first);
    int cycles = 3;
    if (first == 0u) {
        const std::uint32_t second = ld32(object + combate::escena_victima);
        li(c, v1, second);
        cycles += 3;
        if (second == 0u) {
            cost(c, cycles + 4);
            return return_unsigned(c, 1u);
        }
    }
    c.r[v0].d[0] = 0u;
    cost(c, cycles + 2);
    if (cut_point(c, 0x00281DD8u)) return true;
    cost(c, 4);
    return return_nothing(c);
}

// FUN_003B2DB0: prepara un registro: +70 = a1 y +72 = a2 (16 bits); con a3 distinto de 0, +64 = a3 y el byte +68 = 1; con a3 = 0,
// +68 = 0 (+64 no se toca) y un punto de corte. Al final pone a 0 la mitad +0. v1 queda en 1 si a3 no es 0. Confianza: alta en
// lo que hace.
bool record_setup_64_to_72(Cpu &c) {
    const std::uint32_t record = argument(c, 0);
    st16(record + 70u, static_cast<std::uint16_t>(argument(c, 1)));
    st16(record + 72u, static_cast<std::uint16_t>(argument(c, 2)));
    if (c.r[a3].d[0] == 0u) {
        st8(record + 68u, 0u);
        cost(c, 5);
        if (cut_point(c, 0x003B2DC8u)) return true;
    } else {
        st32(record + 64u, argument(c, 3));
        li(c, v1, 1u);
        st8(record + 68u, 1u);
        cost(c, 6);
    }
    cost(c, 2);
    st16(record, 0u);
    cost(c, 2);
    return return_nothing(c);
}

// FUN_003B50C0, FUN_003B50F0, FUN_003B51B0 y FUN_003B51E0: si el registro esta activo (byte a0+0), guarda a1 en la mitad +42,
// +40, +30 o +28 (con un punto de corte despues, en la funcion + 0xC). v1 queda con el byte. Confianza: alta en lo que hace.
bool active_record_set_u16(Cpu &c, std::uint32_t offset, std::uint32_t function) {
    const std::uint32_t record = argument(c, 0);
    const std::uint32_t active = ld8(record);
    c.r[v1].d[0] = active;
    cost(c, 3);
    if (active != 0u) {
        cost(c, 2);
        st16(record + offset, static_cast<std::uint16_t>(argument(c, 1)));
        if (cut_point(c, function + 0xCu)) return true;
    }
    cost(c, 4);
    return return_nothing(c);
}

// ---- lote 10 (2026-12-14, pc1) ----

// FUN_0028A4C0: el hueco (0..15) del equipo cuyo luchador (palabra equipo+64+4*hueco, con signo extendido) es a1 (los 64 bits),
// o -1 si no esta. Recorre los 16 huecos con un punto de corte al final de cada vuelta (v1 = hueco siguiente, v0 = 1). v1 queda
// con el hueco encontrado o 16. Es la busqueda inversa de FUN_0028A550. Confianza: alta en lo que hace; el equipo, media.
bool team_find_fighter_slot_0028A4C0(Cpu &c) {
    const std::uint32_t team = argument(c, 0);
    const std::uint64_t fighter = c.r[a1].d[0];
    cost(c, 1);
    for (std::uint32_t slot = 0;;) {
        cost(c, 6);
        if (word(ld32(team + 64u + 4u * slot)) == fighter) {
            cost(c, 3 + 2);
            c.r[v1].d[0] = slot;
            return return_unsigned(c, slot);
        }
        ++slot;
        cost(c, 5);
        c.r[v1].d[0] = slot;
        if (slot >= 16u) break;
        c.r[v0].d[0] = 1u;
        if (cut_point(c, 0x0028A4C4u)) return true;
    }
    cost(c, 1 + 2);
    return return_word(c, 0xFFFFFFFFu);
}

// FUN_003B53E0 y FUN_003B5480: cuantos de los primeros 5 decimales desde a0 vienen seguidos cumpliendo la condicion contra f12
// (003B53E0: menores que f12, sigue mientras no sea f12 <= x; 003B5480: mayores, sigue mientras f12 < x). Punto de corte al final
// de cada vuelta (a1 = indice siguiente, v0 = cuenta, v1 = 1). f0 queda con el ultimo leido y el bit de condicion con su
// comparacion; v1 con la direccion del que corto o 0 si pasaron los 5. Confianza: alta en lo que hace; de que son, no se sabe.
bool count_leading_floats(Cpu &c, bool greater, std::uint32_t resume) {
    const std::uint32_t values = argument(c, 0);
    const std::uint32_t limit = c.f[12];
    std::uint32_t count = 0;
    c.r[a1].d[0] = 0u;
    cost(c, 2);
    for (std::uint32_t i = 0;; ) {
        const std::uint32_t address = values + 4u * i;
        c.f[0] = ld32(address);
        const bool condition = greater ? fp::key(limit) < fp::key(c.f[0]) : fp::key(limit) <= fp::key(c.f[0]);
        fpu_compare(c, condition);
        cost(c, 7);
        if (condition != greater) {  // corta: no cumple
            li(c, v1, address);
            break;
        }
        ++i;
        count = (count + 1u) & 0xFFFFu;
        c.r[a1].d[0] = i;
        c.r[v0].d[0] = count;
        cost(c, 6);
        if (i >= 5u) {
            c.r[v1].d[0] = 0u;
            cost(c, 1);
            break;
        }
        c.r[v1].d[0] = 1u;
        if (cut_point(c, resume)) return true;
    }
    cost(c, 2);
    return return_unsigned(c, count);
}

// FUN_003B5430: cuantos de los primeros 5 valores de 16 bits desde a1 vienen seguidos menores que a0 (16 bits bajos). Deja a0
// recortado a 16 bits, como el original. Punto de corte al final de cada vuelta (a2 = indice siguiente, v0 = cuenta, v1 = 1). v1
// queda con el valor que corto o 0 si pasaron los 5. Confianza: alta en lo que hace; de que es, no se sabe.
bool count_leading_u16_below_003B5430(Cpu &c) {
    const std::uint32_t limit = static_cast<std::uint32_t>(c.r[a0].d[0] & 0xFFFFu);
    const std::uint32_t values = argument(c, 1);
    c.r[a0].d[0] = limit;
    std::uint32_t count = 0;
    c.r[a2].d[0] = 0u;
    cost(c, 3);
    for (std::uint32_t i = 0;;) {
        const std::uint32_t value = ld16(values + 2u * i);
        cost(c, 7);
        if (value >= limit) {
            c.r[v1].d[0] = value;
            break;
        }
        ++i;
        count = (count + 1u) & 0xFFFFu;
        c.r[a2].d[0] = i;
        c.r[v0].d[0] = count;
        cost(c, 6);
        if (i >= 5u) {
            c.r[v1].d[0] = 0u;
            break;
        }
        c.r[v1].d[0] = 1u;
        if (cut_point(c, 0x003B543Cu)) return true;
    }
    cost(c, 2);
    return return_unsigned(c, count);
}

// FUN_0027C610 (battle_start_run_intro_phase_0027C610, F-0152): si el byte a0+2237 esta puesto, lo baja, pone la fase (mitad a0+0) en 5 y
// la mitad a0+60 en 0 (con un punto de corte despues). v1 queda con el byte o con 5. Confianza: alta en lo que hace.
bool battle_start_run_intro_phase_0027C610(Cpu &c) {
    const std::uint32_t battle = argument(c, 0);
    const std::uint32_t pending = ld8(battle + combate::entrada_pendiente);
    c.r[v1].d[0] = pending;
    cost(c, 3);
    if (pending != 0u) {
        st8(battle + combate::entrada_pendiente, 0u);
        li(c, v1, 5u);
        st16(battle, 5u);
        cost(c, 5);
        st16(battle + combate::paso, 0u);
        if (cut_point(c, 0x0027C61Cu)) return true;
    }
    cost(c, 4);
    return return_nothing(c);
}

// FUN_00338740: agrega un registro a una lista. a0: +0 = capacidad (16 bits), +4 = entradas de 36 bytes, +8 = cuenta (16 bits).
// Busca la primera entrada con 0xFFFF en +0 y le copia desde a1 tres campos de 16 bits, 16 bytes desde +6 y tres palabras
// desde +24. La cuenta sube aunque no haya lugar. Confianza: alta en lo que hace.
bool add_record_to_free_slot_00338740(Cpu &c) {
    const std::uint32_t list = argument(c, 0);
    const std::uint32_t source = argument(c, 1);
    c.r[t0].d[0] = ld16(list);
    c.r[at].d[0] = c.r[t0].d[0] != 0u ? 1u : 0u;
    c.r[t1].d[0] = 0u;
    cost(c, 4);
    if (c.r[t0].d[0] != 0u) {
        lw(c, a3, a0, 4);
        cost(c, 1);
        for (;;) {
            c.r[a2].d[0] = c.r[t1].d[0] & 65535u;
            const std::uint32_t index = c.r[a2].w[0];
            set32(c.r[t3], c.r[a3].w[0] + index * 36u);
            const std::uint32_t entry = c.r[t3].w[0];
            const bool occupied = ld16(entry) != 0xFFFFu;
            c.r[v1].d[0] = occupied ? 1u : 0u;
            cost(c, 10);
            if (!occupied) {
                c.r[t2].d[0] = ld16(source);
                set32(c.r[t1], source + 6u);
                c.r[a2].sd[0] = static_cast<std::int16_t>(ld16(source + 2u));
                set32(c.r[t0], entry + 6u);
                c.r[v1].d[0] = ld16(source + 4u);
                li(c, a3, 8);
                st16(entry, static_cast<std::uint16_t>(c.r[t2].w[0]));
                st16(entry + 2u, static_cast<std::uint16_t>(c.r[a2].w[0]));
                st16(entry + 4u, static_cast<std::uint16_t>(c.r[v1].w[0]));
                cost(c, 9);
                for (;;) {
                    c.r[a2].sd[0] = static_cast<std::int8_t>(ld8(c.r[t1].w[0]));
                    set32(c.r[a3], c.r[a3].w[0] - 1u);
                    c.r[v1].sd[0] = static_cast<std::int8_t>(ld8(c.r[t1].w[0] + 1u));
                    st8(c.r[t0].w[0], static_cast<std::uint8_t>(c.r[a2].w[0]));
                    st8(c.r[t0].w[0] + 1u, static_cast<std::uint8_t>(c.r[v1].w[0]));
                    set32(c.r[t1], c.r[t1].w[0] + 2u);
                    cost(c, 8);
                    const bool again = c.r[a3].sd[0] > 0;
                    set32(c.r[t0], c.r[t0].w[0] + 2u);
                    if (!again) break;
                    if (cut_point(c, 0x003387A0u)) return true;
                }
                c.f[2] = ld32(source + 24u);
                c.f[1] = ld32(source + 28u);
                c.f[0] = ld32(source + 32u);
                st32(entry + 24u, c.f[2]);
                st32(entry + 28u, c.f[1]);
                cost(c, 7);
                st32(entry + 32u, c.f[0]);
                break;
            }
            set32(c.r[v1], c.r[t1].w[0] + 1u);
            c.r[t1].d[0] = c.r[v1].d[0] & 65535u;
            const bool more = c.r[t1].sd[0] < c.r[t0].sd[0];
            c.r[v1].d[0] = more ? 1u : 0u;
            cost(c, 5);
            if (!more) break;
            if (cut_point(c, 0x00338754u)) return true;
        }
    }
    c.r[v1].d[0] = ld16(list + 8u);
    set32(c.r[v1], c.r[v1].w[0] + 1u);
    cost(c, 4);
    st16(list + 8u, static_cast<std::uint16_t>(c.r[v1].w[0]));
    return return_nothing(c);
}

}  // namespace clean
