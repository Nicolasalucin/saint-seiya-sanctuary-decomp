// ai_cpu: funciones limpias (overrides_clean.cpp explica el contrato). Lo incluye overrides_clean.cpp.

namespace clean {

// ai_params_get_float_at_0_0033AC20, ai_params_get_float_at_4_0033ABF0 ... ai_params_get_float_at_52_0033AB30 (14 funciones de dos instrucciones, de 16 en 16 bytes): devuelven en f0 el decimal
// numero `index` (0..13) de una fila que empieza en a0. Por que una fila: el control de la maquina mezcla filas de 14
// parametros decimales (F-0149, ai_control_load_parameters_0033A6E0) y estas 14 leen justo los 14 decimales seguidos de +0 a +52. Que fila recibe cada
// llamada y que significa cada parametro no se midio. Evidencia: traduccion; F-0149. Confianza: media (el nombre), alta (lo que hace).
bool ai_parameter_row_value(Cpu &c, unsigned index) {
    const std::uint32_t row = argument(c, 0);
    cost(c, 2);
    return return_float(c, Float{ld32(row + 4u * index)});
}

// ---- lote 5 (2026-12-13) ----

// FUN_0033AC00: interpolacion lineal de decimales apuntados: *a0 + *a2 * (*a1 - *a0), con las operaciones de la FPU del EE en el
// mismo orden (add.s al acumulador, sub.s, madd.s). Confianza: alta en lo que hace.
bool ai_lerp_0033AC00(Cpu &c) {
    const std::uint32_t from = ld32(argument(c, 0)), to = ld32(argument(c, 1)), t = ld32(argument(c, 2));
    c.facc = fp::ee::add(c.fcr31, 0u, from);
    const std::uint32_t difference = fp::ee::sub(c.fcr31, to, from);
    cost(c, 8);
    return return_float(c, Float{fp::ee::madd(c.fcr31, c.facc, t, difference)});
}

// ---- lote 6 (2026-12-13) ----

// FUN_0033EF60: elige la fila de parametros (+180, la que leen las 14 de ai_params_get_float_at_52_0033AB30..ai_params_get_float_at_0_0033AC20; F-0149) de la
// tabla 0x4795B0: [valor +188][a1 & 0xFFFF][valor +190], filas de 18 bytes, grupos de 6 y elementos de 16 bits. v1 queda con el valor elegido.
// Que son +188 y +190 no se sabe. Confianza: alta en lo que hace; media en el sentido.
// MOD-HOOK: que nivel usa la maquina: control+180 (nivel) = u16 de la tabla 0x4795B0 [control+188][a1][control+190]. Cambiar esos u16
// MOD-HOOK: cambia la fila de parametros que mezcla ai_control_load_parameters_0033A6E0.
bool ai_choose_parameter_row_0033EF60(Cpu &c) {
    constexpr std::uint32_t kTable = 0x00480000u - 27216u;
    const std::uint32_t control = argument(c, 0);
    const std::uint32_t group = u32(c.r[a1].d[0] & 0xFFFFu);
    const std::uint32_t at = kTable + ld16(control + 188u) * 18u + group * 6u + (ld16(control + 190u) << 1);
    const std::uint32_t row = ld16(at);
    c.r[v1].d[0] = row;
    cost(c, 18);
    st16(control + 180u, u16(row));
    return return_nothing(c);
}

// ---- lote 8 (2026-12-14) ----

// Copia palabras al destino de 6 en 6 (lee 6, escribe 6), como el original; f0 queda con la ultima leida.
void copy_words_by_six(Cpu &c, std::uint32_t destination, const std::uint32_t *sources, std::uint32_t count) {
    std::uint32_t buffer[6];
    for (std::uint32_t start = 0; start < count; start += 6) {
        const std::uint32_t n = count - start < 6u ? count - start : 6u;
        for (std::uint32_t i = 0; i < n; ++i) buffer[i] = ld32(sources[start + i]);
        for (std::uint32_t i = 0; i < n; ++i) st32(destination + 4u * (start + i), buffer[i]);
        c.f[0] = buffer[n - 1];
    }
}

// FUN_0033F6C0: arma en a0 tres bloques de 14 palabras seguidos: a1, a2 y a3 (168 bytes). Devuelve a0. Confianza: alta.
bool copy_three_blocks_of_14_words_0033F6C0(Cpu &c) {
    std::uint32_t sources[42];
    for (std::uint32_t block = 0; block < 3; ++block) {
        const std::uint32_t from = argument(c, 1 + static_cast<int>(block));
        for (std::uint32_t i = 0; i < 14; ++i) sources[14 * block + i] = from + 4u * i;
    }
    copy_words_by_six(c, argument(c, 0), sources, 42);
    cost(c, 86);
    return return_self(c);
}

// FUN_0033F820: a0[i] = a1[i] + (a2[i] - a1[i]) * f12 para los 14 decimales (interpolacion lineal). Calcula del ultimo al
// primero con el acumulador (add.s 0 + a, sub.s, madd.s) como el original, lee todo antes de escribir, y deja f0 con el
// elemento 6 y el acumulador con 0 + a1[0]. Confianza: alta en lo que hace.
bool lerp_14_floats_0033F820(Cpu &c) {
    const std::uint32_t out = argument(c, 0), from = argument(c, 1), to = argument(c, 2);
    const std::uint32_t t = c.f[12];
    std::uint32_t result[14];
    for (int i = 13; i >= 0; --i) {
        const std::uint32_t a = ld32(from + 4u * i), b = ld32(to + 4u * i);
        std::uint32_t difference;
        if (i == 0) {  // el original arma el acumulador antes de la resta solo en el primero
            c.facc = fp::ee::add(c.fcr31, 0u, a);
            difference = fp::ee::sub(c.fcr31, b, a);
        } else {
            difference = fp::ee::sub(c.fcr31, b, a);
            c.facc = fp::ee::add(c.fcr31, 0u, a);
        }
        result[i] = fp::ee::madd(c.fcr31, c.facc, t, difference);
    }
    for (std::uint32_t i = 0; i < 14; ++i) st32(out + 4u * i, result[i]);
    c.f[0] = result[6];
    cost(c, 86);
    return return_nothing(c);
}

// ---- Los parametros de la maquina (etapa 4: C++ comun) ----
//
// Una fila de parametros son 14 decimales seguidos: dos filas de dato::tabla_parametros_ia mezcladas segun la vida dan la de ia_luchador::parametros.
// Comprobacion: SS_ROOT=<ps2-native-recomp> python tools/re/etapa4_check.py 33AAD0 33ACF0 33E9D0 33F240 33F640 33F980
constexpr std::uint32_t kRowParameters = 14u;

// ai_parameters_copy_row(a0 = destino, a1 = origen), direcciones 0x0033F640 y 0x0033F980 (el juego tiene la misma funcion dos veces): copia una fila. Devuelve a0.
bool ai_parameters_copy_row(Cpu &c) {
    std::uint32_t sources[kRowParameters];
    for (std::uint32_t i = 0; i < kRowParameters; ++i) sources[i] = argument(c, 1) + 4u * i;
    copy_words_by_six(c, argument(c, 0), sources, kRowParameters);
    cost(c, 30);
    return return_self(c);
}

// ai_parameters_pack_14_floats_0033AAD0(a0 = destino, f12 a f19 y 6 decimales en la pila): arma una fila con sus 14 valores. Devuelve a0.
bool ai_parameters_pack_14_floats_0033AAD0(Cpu &c) {
    constexpr std::uint32_t kInRegisters = 8u, kStackSlot = 8u;  // en la pila cada argumento ocupa 8 bytes
    std::uint32_t row[kRowParameters];
    for (std::uint32_t i = 0; i < kRowParameters; ++i) row[i] = i < kInRegisters ? c.f[12u + i] : ld32(reg(c, sp) + kStackSlot * (i - kInRegisters));
    for (std::uint32_t i = 0; i < kRowParameters; ++i) st32(argument(c, 0) + 4u * i, row[i]);
    leave_in_f0(c, Float{row[kRowParameters - 1u]});
    cost(c, 22);
    return return_self(c);
}

// ai_control_store_clamped_unit_184_0033ACF0(a0 = control, a1 = decimal *): ia_luchador::dificultad, recortada a [0, 1].
bool ai_control_store_clamped_unit_184_0033ACF0(Cpu &c) {
    constexpr std::uint32_t kStore = 0x0033AD20u;
    Float value{ld32(argument(c, 1))};
    leave_in_v1(c, kOne.bits);
    const bool above = !less_or_equal(c, value, kOne);
    const bool below = !above && less(c, value, kZero);
    leave_in_f0(c, above ? kOne : kZero);
    cost(c, above ? 9 : below ? 14 : 12);
    if (above || below) value = above ? kOne : kZero;
    c.f[1] = value.bits;  // si el hilo cambia aca, lo que falta lo guarda la traduccion desde f1
    if ((above || below) && cut_point(c, kStore)) return true;
    st32(argument(c, 0) + ia_luchador::dificultad, value.bits);
    cost(c, 4);
    return return_nothing(c);
}

// ai_classify_code_into_three_classes_0033F240(a0 = nivel, 16 bits): los niveles 43 a 69 vienen de a tres, y cada tanda es de una clase: 0, 1, 2 y otra vez 0. Los demas dan 0.
// Es la tabla de saltos de 0x00479790 (dato::saltos_clase_nivel_ia), fijada aca. La usa fighter_tasks.cpp (0x00389708) para contar las maquinas de la clase 2.
bool ai_classify_code_into_three_classes_0033F240(Cpu &c) {
    constexpr std::uint32_t kFirst = 43u, kPast = 70u, kLevelsPerClass = 3u, kClasses = 3u;
    const std::uint32_t level = u16(argument(c, 0));
    if (level < kFirst || level >= kPast) {
        cost(c, 9);
        return return_unsigned(c, 0u);
    }
    const std::uint32_t kind = (level - kFirst) / kLevelsPerClass % kClasses;
    leave_in_v1(c, dato::saltos_clase_nivel_ia);
    cost(c, kind == 2u ? 15 : 16);
    return return_unsigned(c, kind);
}

// ai_control_distance_to_0033E9D0(a0 = control, a1 = otro luchador): distancia entre los dos, sin contar la altura. Es la que se compara con el alcance de cada decision.
bool ai_control_distance_to_0033E9D0(Cpu &c, std::uint32_t depth) {
    constexpr OriginalFrame kFrame{64u, 0u, 0u};
    constexpr std::uint32_t kGap = 16u, kTarget = 32u, kOwn = 48u;  // en la pila: tres puntos de 16 bytes
    constexpr std::uint32_t kPosition = 48u;                        // la posicion en la matriz del nodo
    Guest g{&c, depth};
    const std::uint32_t target_node = ld32(argument(c, 1) + luchador::puntero_nodo), frame = kFrame.open(c);
    g.copy128(target_node + kPosition, frame + kTarget, v0);
    cost(c, 6);
    if (!call_game(c, depth, fn::control_get_fighter_002B15F0, 0x0033E9E8u)) return true;
    g.copy128(ld32(reg(c, v0) + luchador::puntero_nodo) + kPosition, frame + kOwn, v1);
    g.write_float(frame + kGap, g.sub(g.read_float(frame + kOwn), g.read_float(frame + kTarget)));
    g.write_float(frame + kGap + 4u, g.read_float(reg(c, gp) - gp_::altura_distancia_ia));
    g.write_float(frame + kGap + 8u, g.sub(g.read_float(frame + kOwn + 8u), g.read_float(frame + kTarget + 8u)));
    g.write_float(frame + kGap + 12u, kOne);
    cost(c, 22);
    if (!call_game(c, depth, fn::vec3_length_00323E30, 0x0033EA40u, frame + kGap)) return true;
    cost(c, 3);
    return kFrame.close(c);
}

// ---- La tabla de los niveles ----

// Un juego de parametros: tres filas y lo que le cuesta al original armar cada una (en su orden: la fila 2, la 1 y la 0).
struct LevelParameters {
    float rows[3][kRowParameters];
    std::uint8_t build_cycles[3];
};
#include "ai_cpu_levels.inc"

// ai_parameters_build_default_tables_0049B460(): llena dato::tabla_parametros_ia, 75 niveles x 3 filas x 14 decimales, con los numeros de ai_cpu_levels.inc. Corre una vez, al arrancar. Sin argumentos ni resultado.
// El original es codigo recto, 75 veces lo mismo con otros numeros: cada instruccion cuesta un ciclo y ocupa cuatro bytes, asi que la direccion a la que vuelve cada llamada sale de los mismos ciclos.
// Si el hilo cambia en una llamada o en el cut_point, lo que falta lo hace la traduccion: necesita s0 y las tres filas en la pila.
bool ai_parameters_build_default_tables_0049B460(Cpu &c, std::uint32_t depth) {
    constexpr OriginalFrame kFrame{14480u, 48u, 1u};
    constexpr std::uint32_t kLevels = std::size(kParametersOfLevel), kRows = 3u;
    constexpr std::uint32_t kInRegisters = 8u, kStackSlot = 8u;  // ocho parametros van en registros; los otros seis, en la pila
    constexpr std::uint32_t kRowBytes = 4u * kRowParameters, kLevelBytes = kRows * kRowBytes;
    constexpr std::uint32_t kFirstScratch = 14288u, kScratchRow = 64u, kScratchLevel = kRows * kScratchRow;  // en la pila los niveles van hacia abajo
    Guest g{&c, depth};
    const std::uint32_t frame = kFrame.open(c);
    std::uint32_t at = 0x0049B460u;  // por donde va el original
    const auto advance = [&](int instructions) {
        cost(c, instructions);
        at += 4u * u32(instructions);
    };
    for (std::uint32_t level = 0u; level < kLevels; ++level) {
        const LevelParameters &from = kLevelParameters[kParametersOfLevel[level]];
        const std::uint32_t table = dato::tabla_parametros_ia + kLevelBytes * level, scratch = frame + kFirstScratch - kScratchLevel * level;
        const auto scratch_of = [&](std::uint32_t row) { return scratch + kScratchRow * (kRows - 1u - row); };
        // Arma las tres filas en la pila, de la ultima a la primera.
        for (std::uint32_t turn = 0u; turn < kRows; ++turn) {
            const std::uint32_t row = kRows - 1u - turn;
            for (std::uint32_t i = 0u; i < kRowParameters; ++i) {
                const Float value{std::bit_cast<std::uint32_t>(from.rows[row][i])};
                if (i < kInRegisters) c.f[12u + i] = value.bits;
                else g.write_float(frame + kStackSlot * (i - kInRegisters), value);
            }
            advance(from.build_cycles[turn]);
            if (!call_game(c, depth, fn::ai_parameters_pack_14_floats_0033AAD0, at, scratch_of(row))) return true;
        }
        // Recorre las tres filas de la tabla sin tocarlas: return_argument_unchanged_0033FA00 devuelve lo que recibe.
        advance(2);
        const std::uint32_t loop = at;
        li(c, s0, table);
        for (std::uint32_t row = 0u; row < kRows; ++row) {
            if (row != 0u && cut_point(c, loop)) return true;
            cost(c, 2);
            if (!call_game(c, depth, fn::return_argument_unchanged_0033FA00, loop + 8u, table + kRowBytes * row)) return true;
            li(c, s0, table + kRowBytes * (row + 1u));
            cost(c, 6);
        }
        at = loop + 4u * (2u + 6u);  // sigue despues del bucle
        // Copia las tres filas a la tabla.
        for (std::uint32_t row = 0u; row < kRows; ++row) {
            advance(4);
            if (!call_game(c, depth, fn::copy_fourteen_floats_return_destination_0033F980, at, table + kRowBytes * row, scratch_of(row))) return true;
        }
    }
    cost(c, 4);
    return kFrame.close(c);
}

// ---- El azar de la maquina (lo usan tambien las corrutinas de ai_cpu_tasks.cpp) ----

// Sorteo simple: sale con la probabilidad (0 a 1) que hay en `chance_at`.
bool random_below(Guest &g, std::uint64_t drawn, std::uint32_t chance_at) {
    const Float unit = random_unit(g, drawn), chance = g.read_float(chance_at);
    leave_in_f0(*g.c, chance);
    g.cycles(9);
    return less(*g.c, unit, chance);
}

// Lo que salio en un sorteo por tiempo: la probabilidad contra la que se compara es la de 60 unidades de combate::dt, y en un cuadro toca la parte que le corresponde a `step`.
// Asi la maquina decide igual de seguido a cualquier velocidad.
Float roll_at_step(Guest &g, std::uint64_t drawn, Float step) {
    constexpr Float kPeriod{f32(60.0f)};
    const Float unit = random_unit(g, drawn);
    return g.mul(unit, g.div(kPeriod, step));
}
bool roll_per_step(Guest &g, std::uint64_t drawn, Float step, std::uint32_t chance_at) {
    const Float roll = roll_at_step(g, drawn, step), chance = g.read_float(chance_at);
    leave_in_v1(*g.c, 0x4F800000u);
    leave_in_f0(*g.c, chance);
    g.cycles(12);
    return less(*g.c, roll, chance);
}

// Si la ocasion de atacar es mayor que el peligro. Las dos cuentas las deja en el control ai_threat_evaluate_00339240, en cada cuadro.
bool opening_beats_danger(Guest &g, std::uint64_t control) {
    const Float danger = g.read_float(control + ia_luchador::peligro), opening = g.read_float(control + ia_luchador::ocasion);
    leave_in_f0(*g.c, danger);
    g.cycles(5);
    return !less_or_equal(*g.c, opening, danger);
}

// ---- Decisiones que no son corrutinas (etapa 4: C++ comun) ----
//
// Si el hilo cambia en una llamada o en un cut_point, lo que falta lo hace la traduccion con los registros que se dejaron: por eso el control, el resultado y el rival van en s0 a s2.
// Comprobacion: SS_ROOT=<ps2-native-recomp> python tools/re/etapa4_check.py 33B880 33C310 33D720 33E630

// ai_control_try_special_0033B880(a0 = control): remata con una tecnica: el luchador esta pegando, el rival quedo golpeado o en el aire y esta a menos de kReachFactor veces el alcance, y sale
// probabilidad_tecnica_cercana. La tecnica es una de las cinco de dato::tecnicas_al_azar_ia, todas con la misma probabilidad. Devuelve 1 si el luchador la empezo. Solo los personajes jugables.
// MOD-HOOK: cuando remata la maquina: kReachFactor, los dos estados del rival y probabilidad_tecnica_cercana (parametro 12 del nivel). Repetir un codigo en la tabla lo hace mas probable.
bool ai_control_try_special_0033B880(Cpu &c, std::uint32_t depth) {
    constexpr OriginalFrame kFrame{96u, 16u, 3u};
    constexpr std::uint32_t kOldF20 = 0u, kCodes = 80u;  // en la pila
    constexpr std::uint32_t kTechniques = 5u, kCodeBytes = 2u;
    constexpr Float kReachFactor{f32(1.5f)};
    Guest g{&c, depth};
    std::uint64_t &result = c.r[s0].d[0], &code = c.r[s0].d[0], &self = c.r[s1].d[0];
    std::uint64_t &target = c.r[s2].d[0];  // primero el objetivo del control; despues, el rival
    const std::uint32_t frame = kFrame.open(c);
    g.write32(frame + kOldF20, c.f[20]);
    self = c.r[a0].d[0];
    result = 0u;
    const auto finish = [&](int cycles) {
        cost(c, cycles);
        c.r[v0].d[0] = result;
        c.f[20] = g.read32(frame + kOldF20);
        return kFrame.close(c);
    };

    cost(c, 10);
    if (g.read8(self + ia_luchador::ya_decidio) != 0u) return finish(9);
    cost(c, 2);
    if (!call_game(c, depth, fn::control_get_fighter_002B15F0, 0x0033B8B8u, self)) return true;
    const std::uint32_t character = g.read16(c.r[v0].d[0] + luchador::id_personaje);
    leave_in_v1(c, character);
    cost(c, 4);
    const bool playable = character_group(c, character) == 0u;
    if (playable) {
        c.r[v0].d[0] = 0u;
        if (cut_point(c, 0x0033B8E0u)) return true;
    }
    cost(c, 3);
    if (!playable) return finish(9);

    target = word(g.read32(self + ia_luchador::objetivo));
    cost(c, 3);
    if (!call_game(c, depth, fn::control_get_fighter_002B15F0, 0x0033B8F8u, self)) return true;
    const std::uint32_t own_rival = g.read32(c.r[v0].d[0] + luchador::rival), rival = own_rival != 0u ? own_rival : u32(target);
    cost(c, own_rival != 0u ? 9 : 8);
    if (rival == 0u) {  // target ya es 0
        if (cut_point(c, 0x0033B924u)) return true;
    } else {
        if (!call_game(c, depth, fn::return_self_if_field_84_zero_002B0C30, 0x0033B920u, rival)) return true;
        target = c.r[v0].d[0];
        cost(c, 1);
    }
    cost(c, 2);
    if (target == 0u) return finish(9);

    c.f[20] = g.read32(self + ia_luchador::parametros);
    cost(c, 4);
    if (!call_game(c, depth, fn::ai_control_distance_to_0033E9D0, 0x0033B93Cu, self, target)) return true;
    const bool near = less(c, Float{c.f[0]}, g.mul(kReachFactor, Float{c.f[20]}));
    cost(c, 7);
    if (!near) return finish(9);
    cost(c, 2);
    if (!call_game(c, depth, fn::control_get_fighter_002B15F0, 0x0033B960u, self)) return true;
    cost(c, 3);
    if (g.read8(c.r[v0].d[0] + luchador::tecnicas_bloqueadas) != 0u) return finish(9);
    cost(c, 2);
    if (!call_game(c, depth, fn::control_get_fighter_002B15F0, 0x0033B974u, self)) return true;
    cost(c, 2);
    if (!call_game(c, depth, fn::fighter_flags_set_and_action_is_attack_00296FA0, 0x0033B97Cu, c.r[v0].d[0])) return true;
    cost(c, 2);
    if (c.r[v0].d[0] == 0u) return finish(9);

    const std::uint32_t state = g.read16(target + luchador::estado_accion);
    leave_in_v1(c, state);
    cost(c, state == estado_accion::lanzado ? 4 : 7);
    if (state != estado_accion::lanzado && state != estado_accion::golpeado) return finish(10);
    cost(c, 2);
    if (!call_game(c, depth, fn::random_next_mt19937_001AF5B0, 0x0033B9B0u)) return true;
    cost(c, 2);
    if (!random_below(g, c.r[v0].d[0], u32(self) + ia_luchador::probabilidad_tecnica_cercana)) return finish(9);

    // El juego copia la lista a la pila antes de elegir. Los tres registros dicen por donde va la copia, por si el hilo cambia en el medio.
    cost(c, 4);
    for (std::uint32_t i = 0u; i < kTechniques; ++i) {
        g.write16(frame + kCodes + kCodeBytes * i, g.read16(dato::tecnicas_al_azar_ia + kCodeBytes * i));
        li(c, a0, frame + kCodes + kCodeBytes * (i + 1u));
        li(c, a1, dato::tecnicas_al_azar_ia + kCodeBytes * (i + 1u));
        leave_in_v1(c, kTechniques - 1u - i);
        cost(c, 7);
        if (i + 1u < kTechniques && cut_point(c, 0x0033BA14u)) return true;
    }
    cost(c, 2);
    if (!call_game(c, depth, fn::random_next_mt19937_001AF5B0, 0x0033BA38u)) return true;
    mmi::divu(c, 0, reg(c, v0), kTechniques);
    code = g.read16(frame + kCodes + kCodeBytes * c.hi.w[0]);
    cost(c, 9);
    if (!call_game(c, depth, fn::control_get_fighter_002B15F0, 0x0033BA5Cu, self)) return true;
    cost(c, 4);
    if (!call_game(c, depth, fn::fighter_enter_technique_00295510, 0x0033BA6Cu, c.r[v0].d[0], word(u32(i32(i16(code)))))) return true;
    result = c.r[v0].d[0] & 0xFFu;
    return finish(10);
}

constexpr std::uint32_t kDecisionWeights = 8u;  // las listas de pesos tienen siempre ocho lugares; los que sobran van en 0

// Suma `share` a cada peso que no es 0 (o se la resta). `loop` y `stored` son los dos puntos donde el original puede cortar. false = el hilo cambio.
bool spread_share(Guest &g, std::uint32_t weights, Float share, bool adds, std::uint32_t loop, std::uint32_t stored) {
    Cpu &c = *g.c;
    std::uint64_t &index = c.r[a1].d[0];
    c.f[1] = kZero.bits, c.f[2] = share.bits;
    for (index = 0u; index < kDecisionWeights;) {
        const std::uint32_t at = weights + 4u * u32(index);
        Float weight = g.read_float(at);
        const bool empty = equal(c, weight, kZero);
        cost(c, empty ? 7 : 10);
        if (!empty) weight = adds ? g.add(weight, share) : g.sub(weight, share);
        leave_in_f0(c, weight);
        if (!empty) {
            g.write_float(at, weight);
            if (cut_point(c, stored)) return false;
        }
        ++index;
        cost(c, 5);
        if (index < kDecisionWeights && cut_point(c, loop)) return false;
    }
    leave_in_v1(c, 0u);
    return true;
}

// ai_normalize_eight_weights_to_one_0033C310(a0 = decimal[8]): hace que los pesos de un sorteo sumen 1. Lo que sobra se le resta por igual a los que no son 0, y lo que falta se les suma; no los
// escala, asi que las proporciones cambian y un peso chico puede quedar negativo.
bool ai_normalize_eight_weights_to_one_0033C310(Cpu &c, std::uint32_t depth) {
    constexpr std::uint32_t kReturn = 0x0033C408u;
    Guest g{&c, depth};
    const std::uint32_t weights = argument(c, 0);
    Float sum = kZero, excess = kZero;  // la suma no pasa de 1: lo que se pasa va aparte
    std::uint32_t used = 0u;
    cost(c, 7);
    for (std::uint32_t i = 0u;;) {
        const Float weight = g.read_float(weights + 4u * i);
        const bool empty = equal(c, weight, kZero);
        cost(c, 7);
        if (!empty) {
            sum = g.add(sum, weight);
            ++used;
            const bool fits = less_or_equal(c, sum, kOne);
            cost(c, fits ? 5 : 8);
            if (!fits) {
                excess = g.add(excess, g.sub(sum, kOne));
                sum = kOne;
            }
        }
        ++i;
        cost(c, 5);
        if (i == kDecisionWeights) break;
        // Por si el hilo cambia aca: por donde va, cuantos pesos conto, y 1, 0, la suma y lo que sobra.
        c.r[a1].d[0] = i;
        c.r[a2].d[0] = used;
        c.f[1] = kOne.bits;
        c.f[2] = kZero.bits;
        c.f[3] = sum.bits;
        c.f[4] = excess.bits;
        if (cut_point(c, 0x0033C32Cu)) return true;
    }

    const bool none_left = equal(c, excess, kZero);
    cost(c, 5);
    if (!none_left) {
        cost(c, 10);
        if (!spread_share(g, weights, g.div(excess, Guest::from_int(used)), false, 0x0033C3D4u, 0x0033C3F0u)) return true;
        cost(c, 5);
        return return_nothing(c);
    }
    const bool short_of_one = less(c, sum, kOne);
    cost(c, 6);
    if (short_of_one) {
        cost(c, 10);
        const Float missing = g.sub(kOne, sum);
        if (!spread_share(g, weights, g.div(missing, Guest::from_int(used)), true, 0x0033C47Cu, 0x0033C498u)) return true;
        cost(c, 2);
    } else {
        leave_in_v1(c, kOne.bits);
        leave_in_f0(c, kOne);
    }
    if (cut_point(c, kReturn)) return true;
    cost(c, 4);
    return return_nothing(c);
}

// El primer lugar donde lo acumulado pasa a `drawn`, el numero sorteado. Lo deja en v1, y si no pasa nunca deja kDecisionWeights. `loop` es donde el original puede cortar; false = el hilo cambio.
bool find_weighted_choice(Guest &g, Float drawn, std::uint32_t weights, std::uint32_t loop) {
    Cpu &c = *g.c;
    std::uint64_t &choice = c.r[v1].d[0];
    std::uint32_t &reached = c.f[2];  // por si el hilo cambia en la vuelta
    reached = kZero.bits;
    choice = 0u;
    cost(c, 2);
    while (choice < kDecisionWeights) {
        reached = g.add(Float{reached}, g.read_float(weights + 4u * u32(choice))).bits;
        const bool found = !less(c, Float{reached}, drawn);
        cost(c, found ? 8 : 13);
        if (found) break;
        ++choice;
        if (choice < kDecisionWeights && cut_point(c, loop)) return false;
    }
    return true;
}

// ai_control_try_dash_0033D720(a0 = control): si la embestida ya duro lo suficiente (fighter_action_time_exceeds_limit), sortea entre seguir corriendo (accion_luchador::carrera) o no. Devuelve 1 si empezo a
// correr. Sin rival en la pelea, no.
// MOD-HOOK: cuanto corre la maquina: kDashShare por probabilidad_carrera (parametro 7 del nivel). La lista tiene ocho lugares y el juego usa dos: el 0 es correr; el 1, no.
bool ai_control_try_dash_0033D720(Cpu &c, std::uint32_t depth) {
    constexpr OriginalFrame kFrame{96u, 0u, 3u};
    constexpr std::uint32_t kWeights = 64u;  // en la pila
    constexpr std::uint32_t kDash = 0u, kStay = 1u;
    constexpr std::uint32_t kFinish = 0x0033D78Cu;
    constexpr Float kDashShare{f32(0.5f)};
    Guest g{&c, depth};
    std::uint64_t &result = c.r[s0].d[0], &self = c.r[s1].d[0], &own_target = c.r[s2].d[0];
    const std::uint32_t weights = kFrame.open(c) + kWeights;
    self = c.r[a0].d[0];
    own_target = word(g.read32(self + ia_luchador::objetivo));
    result = 0u;
    const auto finish = [&] {
        cost(c, 8);
        c.r[v0].d[0] = result;
        return kFrame.close(c);
    };

    cost(c, 9);
    if (!call_game(c, depth, fn::control_get_fighter_002B15F0, 0x0033D744u, self)) return true;
    const std::uint32_t own_rival = g.read32(c.r[v0].d[0] + luchador::rival), rival = own_rival != 0u ? own_rival : u32(own_target);
    cost(c, own_rival != 0u ? 9 : 8);
    if (rival == 0u) {
        c.r[v0].d[0] = 0u;
        if (cut_point(c, 0x0033D76Cu)) return true;
    } else {
        if (!call_game(c, depth, fn::return_self_if_field_84_zero_002B0C30, 0x0033D76Cu, rival)) return true;
    }
    cost(c, 2);
    if (c.r[v0].d[0] == 0u) return finish();
    cost(c, 2);
    if (!call_game(c, depth, fn::control_get_fighter_002B15F0, 0x0033D77Cu, self)) return true;
    cost(c, 2);
    if (!call_game(c, depth, fn::fighter_dash_can_become_run_0029C2C0, 0x0033D784u, c.r[v0].d[0])) return true;
    cost(c, 2);
    if (c.r[v0].d[0] == 0u) return finish();

    for (std::uint32_t i = 0u; i < kDecisionWeights; ++i) g.write_float(weights + 4u * i, kZero);
    const Float dash = g.mul(kDashShare, g.read_float(self + ia_luchador::probabilidad_carrera)), stay = g.sub(kOne, dash);
    g.write_float(weights + 4u * kDash, g.add(kZero, dash));
    g.write_float(weights + 4u * kStay, g.add(kZero, stay));
    cost(c, 24);
    if (!call_game(c, depth, fn::ai_normalize_eight_weights_to_one_0033C310, 0x0033D804u, weights)) return true;
    cost(c, 2);
    if (!call_game(c, depth, fn::random_unit_float_0033C2B0, 0x0033D80Cu)) return true;

    if (!find_weighted_choice(g, Float{c.f[0]}, weights, 0x0033D814u)) return true;
    std::uint64_t &choice = c.r[v1].d[0];
    const bool found = choice < kDecisionWeights;
    if (!found) choice = 0u;
    cost(c, found ? 4 : 7);
    if (cut_point(c, 0x0033D850u)) return true;
    cost(c, 3);
    if (choice == kDash) {
        cost(c, 2);
        if (!call_game(c, depth, fn::control_get_fighter_002B15F0, 0x0033D864u, self)) return true;
        cost(c, 2);
        if (!call_game(c, depth, fn::fighter_enter_run_010B_0029BF40, 0x0033D86Cu, c.r[v0].d[0])) return true;
        cost(c, 2);
        result = 1u;
    }
    if (cut_point(c, kFinish)) return true;
    return finish();
}

// ai_control_try_walk_0033E630(a0 = control): si el luchador no tiene rival pero el control si tiene objetivo, y esta a menos de dato::distancia_maxima_al_rival, una de cada diez veces lo toma como rival
// y empieza a caminar hacia el. Devuelve 1 si lo hizo.
// MOD-HOOK: cada cuanto camina la maquina: kChance de kOutOf. La distancia es la misma que usan el limite entre los luchadores y el encuadre de la camara: para cambiar solo esto, cambiar `limit`.
bool ai_control_try_walk_0033E630(Cpu &c, std::uint32_t depth) {
    constexpr OriginalFrame kFrame{112u, 0u, 3u};
    constexpr std::uint32_t kGap = 64u, kTarget = 80u, kOwn = 96u;  // en la pila: tres puntos de 16 bytes
    constexpr std::uint32_t kPosition = 48u;                        // la posicion en la matriz del nodo
    constexpr std::uint32_t kChance = 10u, kOutOf = 100u;
    Guest g{&c, depth};
    std::uint64_t &target = c.r[s0].d[0], &result = c.r[s1].d[0], &self = c.r[s2].d[0];
    const std::uint32_t frame = kFrame.open(c);
    self = c.r[a0].d[0];
    result = 0u;
    cost(c, 8);
    if (!call_game(c, depth, fn::control_get_fighter_002B15F0, 0x0033E650u, self)) return true;
    const bool has_rival = g.read32(c.r[v0].d[0] + luchador::rival) != 0u;
    cost(c, 3);
    if (!has_rival) {
        target = word(g.read32(self + ia_luchador::objetivo));
        cost(c, 3);
        if (target != 0u) {
            g.copy128(g.read32(target + luchador::puntero_nodo) + kPosition, frame + kTarget, v0);
            cost(c, 5);
            if (!call_game(c, depth, fn::control_get_fighter_002B15F0, 0x0033E684u, self)) return true;
            g.copy128(g.read32(c.r[v0].d[0] + luchador::puntero_nodo) + kPosition, frame + kOwn, v0);
            const Float limit = g.read_float(dato::distancia_maxima_al_rival), height = g.read_float(reg(c, gp) - gp_::altura_caminata_ia);
            const Float limit_squared = g.mul(limit, limit), height_squared = g.mul(height, height);
            const Float x = g.sub(g.read_float(frame + kOwn), g.read_float(frame + kTarget)), z = g.sub(g.read_float(frame + kOwn + 8u), g.read_float(frame + kTarget + 8u));
            const Float gap[] = {x, height, z, kOne};
            for (std::uint32_t i = 0u; i < 4u; ++i) g.write_float(frame + kGap + 4u * i, gap[i]);
            const bool near = less(c, g.sum_of_products(height_squared, x, x, z, z), limit_squared);
            leave_in_f0(c, limit_squared);
            leave_in_v1(c, frame + kGap + 4u);
            cost(c, 29);
            if (near) {
                cost(c, 2);
                if (!call_game(c, depth, fn::random_next_mt19937_001AF5B0, 0x0033E700u)) return true;
                leave_in_v1(c, kOutOf);
                mmi::divu(c, 0, reg(c, v0), kOutOf);
                cost(c, 6);
                if (c.hi.w[0] < kChance) {
                    cost(c, 2);
                    if (!call_game(c, depth, fn::control_get_fighter_002B15F0, 0x0033E720u, self)) return true;
                    cost(c, 3);
                    if (!call_game(c, depth, fn::fighter_set_rival_002B0A80, 0x0033E72Cu, c.r[v0].d[0], target)) return true;
                    cost(c, 2);
                    if (!call_game(c, depth, fn::control_get_fighter_002B15F0, 0x0033E734u, self)) return true;
                    cost(c, 2);
                    if (!call_game(c, depth, fn::fighter_enter_ai_walk_0113_0029CFF0, 0x0033E73Cu, c.r[v0].d[0])) return true;
                    cost(c, 2);
                    result = 1u;
                }
            }
        }
        if (cut_point(c, 0x0033E65Cu)) return true;
    }
    cost(c, 8);
    c.r[v0].d[0] = result;
    return kFrame.close(c);
}

// ---- El ataque, el Big Bang Attack y los parametros del nivel ----

// ai_control_pick_attack_0033BE90(a0 = control): si no hay un ataque elegido, sortea una de las ocho filas de luchador::tabla_sorteo_ia y deja en ataque_elegido lo que saca de ella pick_table_value_0033CB00
// (0xFFFF si nada). Todas las filas empiezan con kStart, menos la 0 (casi nada), y suben segun la distancia, la amenaza y lo que hace cada uno; despues se reparten para que sumen 1.
// MOD-HOOK: que fila de ataques prefiere la maquina: kStep es lo que suma cada motivo. Cerca (menos de kNear veces el alcance), las filas 1 y 4; a distancia de golpe (menos de kReach veces), 3, 4 y 6; mas lejos, 6.
// MOD-HOOK: Si lo amenazan, la 2 y la 4 (mucho) o la 1. Tras una guardia justa, la 1; contra un rival que ataca, la 1 con probabilidad_reaccionar; contra uno que se cubre cerca, la 5.
bool ai_control_pick_attack_0033BE90(Cpu &c, std::uint32_t depth) {
    constexpr OriginalFrame kFrame{224u, 16u, 8u, true};
    constexpr std::uint32_t kOldF20 = 0u, kWeights = 176u;  // en la pila
    constexpr Float kStart{f32(0.1f)}, kStep{f32(0.05f)}, kGuardStep{f32(0.1f)}, kFirstRow{0x3BA3D70Bu};  // el ultimo es 0,005
    constexpr Float kNear{f32(0.8f)}, kReach{f32(1.2f)}, kMuchMore{f32(0.2f)};
    constexpr Reg kRowAt[] = {s8, s4, s5, s6, s3, s7, s2};  // el original guarda en estos registros donde esta el peso de cada fila: hacen falta si el hilo cambia
    Guest g{&c, depth};
    std::uint64_t &self = c.r[s0].d[0], &target = c.r[s1].d[0];  // target: primero el objetivo del control; despues, el rival
    std::uint32_t &distance = c.f[20];
    const std::uint32_t frame = kFrame.open(c), weights = frame + kWeights;
    g.write32(frame + kOldF20, c.f[20]);
    const auto finish = [&](int cycles) {
        cost(c, cycles);
        c.f[20] = g.read32(frame + kOldF20);
        return kFrame.close(c);
    };
    const auto raise = [&](std::uint32_t row, Float share) { g.write_float(weights + 4u * row, g.add(g.read_float(weights + 4u * row), share)); };

    self = c.r[a0].d[0];
    leave_in_v1(c, ~0ull);
    cost(c, 16);
    if (g.read16(self + ia_luchador::ataque_elegido) != 0xFFFFu) return finish(13);
    for (std::uint32_t row = 0u; row < kDecisionWeights; ++row) g.write_float(weights + 4u * row, row == 0u ? kZero : kStart);
    for (std::uint32_t row = 0u; row < std::size(kRowAt); ++row) li(c, kRowAt[row], weights + 4u * row);
    target = word(g.read32(self + ia_luchador::objetivo));
    cost(c, 23);
    if (!call_game(c, depth, fn::control_get_fighter_002B15F0, 0x0033BF2Cu, self)) return true;
    const std::uint32_t own_rival = g.read32(c.r[v0].d[0] + luchador::rival), rival = own_rival != 0u ? own_rival : u32(target);
    cost(c, own_rival != 0u ? 9 : 8);
    if (rival == 0u) {  // target ya es 0
        if (cut_point(c, 0x0033BF58u)) return true;
    } else {
        if (!call_game(c, depth, fn::return_self_if_field_84_zero_002B0C30, 0x0033BF54u, rival)) return true;
        target = c.r[v0].d[0];
        cost(c, 1);
    }
    cost(c, 2);
    if (target != 0u) {
        cost(c, 3);
        if (!call_game(c, depth, fn::ai_control_distance_to_0033E9D0, 0x0033BF6Cu, self, target)) return true;
        distance = c.f[0];
        const Float reach = g.read_float(self + ia_luchador::parametros);
        const bool near = less(c, Float{distance}, g.mul(kNear, reach));
        cost(c, 13);
        if (near) {
            raise(1u, kStep);
            raise(4u, kStep);
            cost(c, 10);
        } else if (less(c, Float{distance}, g.mul(kReach, reach))) {
            for (const std::uint32_t row : {3u, 4u, 6u}) raise(row, kStep);
            cost(c, 22);
        } else {
            raise(6u, kStep);
            cost(c, 16);
        }
    } else {
        distance = kZero.bits;
        cost(c, 4);
    }

    if (opening_beats_danger(g, self)) {
        const Float excess = g.sub(g.read_float(self + ia_luchador::ocasion), g.read_float(self + ia_luchador::peligro));
        const bool much = !less_or_equal(c, excess, kMuchMore);
        if (much) {
            raise(2u, kStep);
            raise(4u, kStep);
        } else {
            raise(1u, kStep);
        }
        cost(c, much ? 19 : 15);
    }
    cost(c, 2);
    if (!call_game(c, depth, fn::control_get_fighter_002B15F0, 0x0033C0DCu, self)) return true;
    const bool guarded = g.read16(c.r[v0].d[0] + luchador::accion) == g.read16(reg(c, gp) - gp_::valor_accion_propia_elegir_ia);
    cost(c, 4);
    if (guarded) {
        raise(1u, kStep);
        cost(c, 8);
        if (cut_point(c, 0x0033C0ECu)) return true;
    }
    cost(c, 2);
    if (target != 0u) {
        const bool attacks = g.read16(target + luchador::estado_accion) == g.read16(reg(c, gp) - gp_::valor_estado_rival_ataca_elegir_ia);
        cost(c, 4);
        if (attacks) {
            cost(c, 2);
            if (!call_game(c, depth, fn::random_next_mt19937_001AF5B0, 0x0033C10Cu)) return true;
            cost(c, 2);
            if (random_below(g, c.r[v0].d[0], u32(self) + ia_luchador::probabilidad_reaccionar)) {
                raise(1u, kStep);
                cost(c, 7);
            }
        }
    }
    cost(c, 2);
    if (target != 0u) {
        const bool guards = g.read16(target + luchador::estado_accion) == g.read16(reg(c, gp) - gp_::valor_estado_rival_cubierto_ia);
        cost(c, 4);
        if (guards) {
            const Float limit = g.mul(g.read_float(self + ia_luchador::parametros), g.read_float(self + ia_luchador::probabilidad_no_atacar));
            const bool close = less(c, Float{distance}, limit);
            cost(c, 6);
            if (close) {
                raise(5u, kGuardStep);
                cost(c, 7);
            }
        }
    }

    raise(0u, kFirstRow);
    cost(c, 9);
    if (!call_game(c, depth, fn::ai_normalize_eight_weights_to_one_0033C310, 0x0033C1ECu, weights)) return true;
    cost(c, 2);
    if (!call_game(c, depth, fn::random_unit_float_0033C2B0, 0x0033C1F4u)) return true;
    if (!find_weighted_choice(g, Float{c.f[0]}, weights, 0x0033C1FCu)) return true;
    const std::uint64_t choice = c.r[v1].d[0];
    const bool found = choice < kDecisionWeights;
    cost(c, found ? 8 : 9);
    if (!call_game(c, depth, fn::pick_table_value_0033CB00, 0x0033C254u, self, found ? choice : 0u)) return true;
    g.write16(self + ia_luchador::ataque_elegido, reg(c, v0));
    cost(c, 2);
    if (cut_point(c, 0x0033C020u)) return true;
    return finish(14);
}

// ai_control_try_big_bang_attack_0033AE50(a0 = control): decide si sostiene el boton del Big Bang Attack este cuadro, como hace el jugador (set_byte_12_if_float_8_is_zero prende luchador::tecnicas_bloqueadas, que
// dice que se esta preparando). Lo empieza por sorteo contra probabilidad_iniciativa, con el rival a menos de kReachFactor veces el alcance y mas nivel de cosmo que dato::umbral_nivel_cosmo_pulso_y_bba. Cuando
// ya esta pedido puede soltarlo, si el rival no esta en el suelo: si la ocasion le gana al peligro, o si acaba de hacer una guardia justa. Solo los personajes jugables.
// MOD-HOOK: cada cuanto busca la maquina el Big Bang Attack: kReachFactor, probabilidad_iniciativa (por tiempo) y dato::umbral_nivel_cosmo_pulso_y_bba, que tambien gobierna el pulso del HUD.
// MOD-HOOK: Se arrepiente con probabilidad_iniciativa por la amenaza y con probabilidad_reaccionar por la guardia justa.
bool ai_control_try_big_bang_attack_0033AE50(Cpu &c, std::uint32_t depth) {
    constexpr OriginalFrame kFrame{96u, 16u, 4u};
    constexpr std::uint32_t kOldF20 = 0u;  // en la pila
    constexpr Float kReachFactor{f32(2.0f)};
    Guest g{&c, depth};
    std::uint64_t &holds = c.r[s0].d[0], &self = c.r[s1].d[0], &own_target = c.r[s2].d[0], &rival = c.r[s3].d[0];
    const std::uint32_t frame = kFrame.open(c);
    g.write32(frame + kOldF20, c.f[20]);
    const auto finish = [&](int cycles) {
        cost(c, cycles);
        c.f[20] = g.read32(frame + kOldF20);
        return kFrame.close(c);
    };
    const auto press = [&] {  // sostiene o suelta el boton, y termina
        cost(c, 2);
        if (!call_game(c, depth, fn::control_get_fighter_002B15F0, 0x0033B148u, self)) return true;
        cost(c, 3);
        if (!call_game(c, depth, fn::bba_charge_set_held_00292F80, 0x0033B154u, reg(c, v0) + luchador::bba_personaje, holds)) return true;
        return finish(9);
    };

    self = c.r[a0].d[0];
    holds = 0u;
    const std::uint32_t locked = g.read8(self + ia_luchador::ya_decidio);
    cost(c, 11);
    if (locked != 0u) {
        leave_in_v1(c, locked);
        return finish(8);
    }
    cost(c, 2);
    if (!call_game(c, depth, fn::control_get_fighter_002B15F0, 0x0033AE84u, self)) return true;
    const std::uint32_t character = g.read16(c.r[v0].d[0] + luchador::id_personaje);
    cost(c, 4);
    const bool playable = character_group(c, character) == 0u;
    if (playable) {
        c.r[v0].d[0] = 0u;
        if (cut_point(c, 0x0033AEACu)) return true;
    }
    cost(c, 3);
    if (!playable) return press();

    own_target = word(g.read32(self + ia_luchador::objetivo));
    cost(c, 3);
    if (!call_game(c, depth, fn::control_get_fighter_002B15F0, 0x0033AEC4u, self)) return true;
    rival = word(g.read32(c.r[v0].d[0] + luchador::rival));
    cost(c, rival != 0u ? 7 : 6);
    if (rival == 0u) rival = own_target;
    if (rival == 0u) return finish(8);
    cost(c, 2);
    if (!call_game(c, depth, fn::control_get_fighter_002B15F0, 0x0033AEECu, self)) return true;
    holds = g.read8(c.r[v0].d[0] + luchador::tecnicas_bloqueadas) != 0u ? 1u : 0u;  // si ya lo estaba sosteniendo, sigue
    c.f[20] = g.read32(self + ia_luchador::parametros);
    cost(c, holds != 0u ? 8 : 7);
    if (!call_game(c, depth, fn::ai_control_distance_to_0033E9D0, 0x0033AF0Cu, self, rival)) return true;
    const bool near = less(c, Float{c.f[0]}, g.mul(kReachFactor, Float{c.f[20]}));
    cost(c, 7);
    if (!near) return press();
    cost(c, 2);
    if (!call_game(c, depth, fn::control_get_fighter_002B15F0, 0x0033AF30u, self)) return true;
    const bool enough_cosmo = g.read16(dato::umbral_nivel_cosmo_pulso_y_bba) < g.read16(c.r[v0].d[0] + luchador::estado_nivel_cosmo);
    cost(c, 6);
    if (!enough_cosmo) return press();
    cost(c, 3);
    if (holds == 0u) {
        c.f[20] = g.read32(current_combat(c) + combate::dt);
        cost(c, 3);
        if (!call_game(c, depth, fn::random_next_mt19937_001AF5B0, 0x0033AF60u)) return true;
        cost(c, 2);
        if (roll_per_step(g, c.r[v0].d[0], Float{c.f[20]}, u32(self) + ia_luchador::probabilidad_iniciativa)) {
            holds = 1u;
            cost(c, 1);
        }
    }
    cost(c, 2);
    if (!call_game(c, depth, fn::control_get_fighter_002B15F0, 0x0033AFCCu, self)) return true;
    cost(c, 2);
    if (!call_game(c, depth, fn::fighter_big_bang_is_requested_00292D00, 0x0033AFD4u, c.r[v0].d[0])) return true;
    cost(c, 2);
    if (c.r[v0].d[0] == 0u) return press();

    // Ya esta pedido: ve si le conviene soltarlo.
    own_target = word(g.read32(self + ia_luchador::objetivo));
    cost(c, 3);
    if (!call_game(c, depth, fn::control_get_fighter_002B15F0, 0x0033AFE8u, self)) return true;
    const std::uint32_t own_rival = g.read32(c.r[v0].d[0] + luchador::rival), rival_now = own_rival != 0u ? own_rival : u32(own_target);
    cost(c, own_rival != 0u ? 9 : 8);
    if (rival_now == 0u) {
        c.r[v0].d[0] = 0u;
        if (cut_point(c, 0x0033B010u)) return true;
    } else {
        if (!call_game(c, depth, fn::return_self_if_field_84_zero_002B0C30, 0x0033B010u, rival_now)) return true;
    }
    cost(c, 2);
    if (c.r[v0].d[0] == 0u) return press();
    // El original elige aca con una tabla de saltos (dato::saltos_estado_rival_bba_ia), pero sus seis lugares van al mismo sitio.
    const bool down = g.read16(c.r[v0].d[0] + luchador::estado_accion) >= estado_accion::tendido;
    cost(c, 4);
    if (down) return press();
    cost(c, 9);
    if (holds != 0u && opening_beats_danger(g, self)) {
        cost(c, 2);
        if (!call_game(c, depth, fn::random_next_mt19937_001AF5B0, 0x0033B068u)) return true;
        cost(c, 2);
        if (random_below(g, c.r[v0].d[0], u32(self) + ia_luchador::probabilidad_iniciativa)) {
            holds = 0u;
            cost(c, 1);
        }
    }
    cost(c, 2);
    if (holds == 0u) return press();
    cost(c, 2);
    if (!call_game(c, depth, fn::control_get_fighter_002B15F0, 0x0033B0D0u, self)) return true;
    const bool guarded = g.read16(c.r[v0].d[0] + luchador::accion) == g.read16(reg(c, gp) - gp_::valor_accion_propia_bba_ia);
    cost(c, 4);
    if (!guarded) return press();
    cost(c, 2);
    if (!call_game(c, depth, fn::random_next_mt19937_001AF5B0, 0x0033B0E8u)) return true;
    cost(c, 2);
    if (random_below(g, c.r[v0].d[0], u32(self) + ia_luchador::probabilidad_reaccionar)) {
        holds = 0u;
        cost(c, 1);
    }
    return press();
}

// ai_control_load_parameters_0033A6E0(a0 = control): los 14 parametros de la maquina para este momento, en ia_luchador::parametros. Pide las tres filas de su nivel (vida llena, media y baja, ya mezcladas segun la
// dificultad) y mezcla dos: con la mitad de la vida o mas, la media y la llena; con menos, la baja y la media. Despues prepara el cuadro (refresh_control_state_0033EE00).
// MOD-HOOK: como cambia la maquina al perder vida: kMiddle (la mitad) y kFullLife. Los personajes 29 a 37 usan siempre la dificultad kMiddle, no la del control.
// MOD-HOOK: con menos de la mitad la mezcla se multiplica por kMiddle y no por 2: llega solo a un cuarto de la fila media y en la mitad pega un salto (lo mismo que ai_blend_level_parameters_by_difficulty_0033F290).
bool ai_control_load_parameters_0033A6E0(Cpu &c, std::uint32_t depth) {
    constexpr OriginalFrame kFrame{480u, 96u, 3u};
    // En la pila: los decimales de quien llamo, un resultado que no entra en los registros, la fila mezclada, las tres filas, y la fila de partida escrita al reves (el parametro 0 esta en kFrom) con cuanto se mezcla.
    constexpr std::uint32_t kOldFloats = 48u, kTwelfth = 172u, kMixed = 176u, kRows = 240u, kFrom = 472u, kBlend = 476u;
    constexpr std::uint32_t kKeptFloats = 12u, kInRegisters = 8u, kStackSlot = 8u, kRowBytes = 4u * kRowParameters;
    constexpr std::uint32_t kReaders[kRowParameters] = {
        fn::ai_params_get_float_at_0_0033AC20,  fn::ai_params_get_float_at_4_0033ABF0,  fn::ai_params_get_float_at_8_0033ABE0,  fn::ai_params_get_float_at_12_0033ABD0, fn::ai_params_get_float_at_16_0033ABC0,
        fn::ai_params_get_float_at_20_0033ABB0, fn::ai_params_get_float_at_24_0033ABA0, fn::ai_params_get_float_at_28_0033AB90, fn::ai_params_get_float_at_32_0033AB80, fn::ai_params_get_float_at_36_0033AB70,
        fn::ai_params_get_float_at_40_0033AB60, fn::ai_params_get_float_at_44_0033AB50, fn::ai_params_get_float_at_48_0033AB40, fn::ai_params_get_float_at_52_0033AB30};
    constexpr Float kMiddle{f32(0.5f)}, kTwo{f32(2.0f)}, kFullLife{f32(100.0f)};
    Guest g{&c, depth};
    std::uint64_t &self = c.r[s0].d[0], &from = c.r[s1].d[0], &to = c.r[s2].d[0];
    std::uint32_t &life = c.f[20], &difficulty = c.f[21];
    const std::uint32_t frame = kFrame.open(c);
    for (std::uint32_t i = 0u; i < kKeptFloats; ++i) g.write32(frame + kOldFloats + 4u * i, c.f[20u + i]);
    self = c.r[a0].d[0];
    difficulty = g.read32(self + ia_luchador::dificultad);
    cost(c, 20);
    if (!call_game(c, depth, fn::control_get_fighter_002B15F0, 0x0033A730u, self)) return true;
    const std::uint32_t character = g.read16(c.r[v0].d[0] + luchador::id_personaje);
    cost(c, 4);
    const std::uint32_t group = character_group(c, character);
    if (group == 1u) {
        c.r[v0].d[0] = kMiddle.bits;
        cost(c, 4);
        if (cut_point(c, 0x0033A754u)) return true;
        difficulty = kMiddle.bits;
        cost(c, 1);
    } else {
        cost(c, group == 0u ? 0 : 1);
        if (cut_point(c, 0x0033A758u)) return true;
    }
    cost(c, 2);
    if (!call_game(c, depth, fn::control_get_fighter_002B15F0, 0x0033A760u, self)) return true;
    const Float points = g.read_float(c.r[v0].d[0] + luchador::estado_vida);
    life = less_or_equal(c, points, kFullLife) ? g.div(points, kFullLife).bits : kOne.bits;
    cost(c, 14);
    if (!call_game(c, depth, fn::ai_blend_level_parameters_by_difficulty_0033F290, 0x0033A7A8u, frame + kRows, g.read16(self + ia_luchador::nivel), Float{difficulty})) return true;

    const bool low = less(c, Float{life}, kMiddle);
    g.write_float(frame + kBlend, low ? g.mul(kMiddle, Float{life}) : g.sub(g.mul(kTwo, Float{life}), kOne));
    from = word(frame + kRows + (low ? 1u : 0u) * kRowBytes);
    to = word(u32(from) + kRowBytes);
    cost(c, low ? 10 : 14);
    for (std::uint32_t i = kRowParameters; i-- > 0u;) {  // del ultimo al primero
        cost(c, 3);
        if (!call_game(c, depth, kReaders[i], 0x0033A898u - 12u * i, from)) return true;
        g.write32(frame + kFrom - 4u * i, c.f[0]);
    }
    // Los doce primeros resultados quedan en f31, f30... f20 y el siguiente en la pila, como en el original.
    for (std::uint32_t i = 0u; i < kRowParameters; ++i) {
        cost(c, 5);
        if (!call_game(c, depth, fn::ai_lerp_pointed_floats_0033AC00, 0x0033A8ACu + 20u * i, u32(to) + 4u * i, frame + kFrom - 4u * i, frame + kBlend)) return true;
        if (i < kKeptFloats) c.f[31u - i] = c.f[0];
        if (i == kKeptFloats) g.write32(frame + kTwelfth, c.f[0]);
    }
    for (std::uint32_t i = 0u; i < kInRegisters; ++i) c.f[12u + i] = c.f[31u - i];
    for (std::uint32_t i = kInRegisters; i < kRowParameters; ++i)
        g.write32(frame + kStackSlot * (i - kInRegisters), i < kKeptFloats ? c.f[31u - i] : i == kKeptFloats ? g.read32(frame + kTwelfth) : c.f[0]);
    cost(c, 17);
    if (!call_game(c, depth, fn::ai_parameters_pack_14_floats_0033AAD0, 0x0033A9F4u, frame + kMixed)) return true;
    for (std::uint32_t i = 0u; i < kRowParameters; ++i) g.write32(self + ia_luchador::parametros + 4u * i, g.read32(frame + kMixed + 4u * i));
    cost(c, 30);
    if (!call_game(c, depth, fn::refresh_control_state_0033EE00, 0x0033AA6Cu, self)) return true;
    cost(c, 19);
    for (std::uint32_t i = 0u; i < kKeptFloats; ++i) c.f[20u + i] = g.read32(frame + kOldFloats + 4u * i);
    return kFrame.close(c);
}

// ai_control_face_target_0033EA50(a0 = control): si el luchador no tiene rival pero el control si tiene objetivo, lo gira para que lo mire, sin cambiar la altura a la que esta. No lo hace durante una orden del guion.
bool ai_control_face_target_0033EA50(Cpu &c, std::uint32_t depth) {
    constexpr OriginalFrame kFrame{112u, 0u, 1u};
    constexpr std::uint32_t kTargetFlat = 32u, kOwnFlat = 48u, kOwn = 64u, kDown = 80u, kTarget = 96u;  // en la pila: cinco puntos de 16 bytes
    constexpr std::uint32_t kPosition = 48u, kHeight = 4u;                                              // la posicion en la matriz del nodo
    constexpr std::uint32_t kLastOrder = accion_luchador::guion_orden_1, kOrders = 4u;                  // las cuatro ordenes son numeros seguidos
    constexpr Float kMinusOne{f32(-1.0f)};
    Guest g{&c, depth};
    std::uint64_t &self = c.r[s0].d[0], &node = c.r[s0].d[0];
    const std::uint32_t frame = kFrame.open(c);
    self = c.r[a0].d[0];
    const auto finish = [&](int cycles) {
        cost(c, cycles);
        return kFrame.close(c);
    };

    cost(c, 5);
    if (!call_game(c, depth, fn::control_get_fighter_002B15F0, 0x0033EA64u, self)) return true;
    const std::uint32_t rival = g.read32(c.r[v0].d[0] + luchador::rival);
    leave_in_v1(c, word(rival));
    cost(c, 3);
    if (rival != 0u) return finish(5);
    cost(c, 2);
    if (!call_game(c, depth, fn::control_get_fighter_002B15F0, 0x0033EA80u, self)) return true;
    const std::uint32_t action = g.read16(c.r[v0].d[0] + luchador::accion), order = kLastOrder - action;
    if (order < kOrders) {  // el original las compara de a una, de la ultima a la primera
        leave_in_v1(c, action);
        return finish(8 + 3 * static_cast<int>(order));
    }
    const std::uint32_t target = g.read32(self + ia_luchador::objetivo);
    leave_in_v1(c, word(target));
    cost(c, 16);
    if (target == 0u) return finish(4);

    g.copy128(g.read32(target + luchador::puntero_nodo) + kPosition, frame + kTarget, v0);
    cost(c, 5);
    if (!call_game(c, depth, fn::control_get_fighter_002B15F0, 0x0033EAD4u, self)) return true;
    node = word(g.read32(c.r[v0].d[0] + luchador::puntero_nodo));
    g.copy128(node + kPosition, frame + kOwn, v0);
    for (const std::uint32_t at : {kTarget, kOwn}) {  // los dos puntos, en el plano del piso
        const std::uint32_t flat = at == kTarget ? kTargetFlat : kOwnFlat;
        const Float point[] = {g.read_float(frame + at), kZero, g.read_float(frame + at + 8u), kOne};
        for (std::uint32_t i = 0u; i < 4u; ++i) g.write_float(frame + flat + 4u * i, point[i]);
    }
    constexpr Float kDownwards[] = {kZero, kMinusOne, kZero, kOne};
    for (std::uint32_t i = 0u; i < 4u; ++i) g.write_float(frame + kDown + 4u * i, kDownwards[i]);
    cost(c, 30);
    if (!call_game(c, depth, fn::math_matrix_build_look_direction_basis_00145610, 0x0033EB4Cu, node, frame + kOwnFlat, frame + kTargetFlat, frame + kDown)) return true;
    const Float height = g.read_float(frame + kOwn + kHeight);
    leave_in_f0(c, height);
    g.write_float(node + kPosition + kHeight, height);
    cost(c, 3);
    if (cut_point(c, 0x0033EA70u)) return true;
    return finish(5);
}

// ai_threat_evaluate_00339240(a0 = evaluador, control+80; a1 = luchador, a2 = ia_luchador::parametros; metodo +16): anota los tres rivales y los tres companieros mas cercanos al luchador (evaluador+4 y +16) y calcula con
// ellos el peligro que corre y la ocasion de atacar (evaluador+28 y +32, que son ia_luchador::peligro y ocasion).
bool ai_threat_evaluate_00339240(Cpu &c, std::uint32_t depth) {
    constexpr OriginalFrame kFrame{80u, 0u, 3u};
    constexpr std::uint32_t kPlace = 64u;  // en la pila
    constexpr std::uint32_t kPosition = 48u, kTeamNumber = 60u, kNearest = 3u;
    struct Nearest {
        std::uint32_t list, team, team_back, collected;  // donde van en el evaluador, que equipo, y las dos vueltas
        int cycles;
    };
    constexpr Nearest kLists[] = {{4u, fn::fighter_get_opposite_team_002B0C00, 0x00339294u, 0x003392ACu, 21},  // el equipo contrario
                                  {16u, fn::get_word_at_88_002B0C20, 0x003392C0u, 0x003392D8u, 5}};          // el propio
    constexpr std::uint32_t kScores[][2] = {{fn::ai_score_danger_00338D60, 0x003392E8u}, {fn::ai_score_opening_00338890, 0x003392F8u}};
    Guest g{&c, depth};
    std::uint64_t &parameters = c.r[s0].d[0], &fighter = c.r[s1].d[0], &self = c.r[s2].d[0];
    const std::uint32_t frame = kFrame.open(c);
    self = c.r[a0].d[0], fighter = c.r[a1].d[0], parameters = c.r[a2].d[0];
    g.copy128(g.read32(fighter + luchador::puntero_nodo) + kPosition, frame + kPlace, v0);
    for (const Nearest &nearest : kLists) {
        const std::uint32_t list = u32(self) + nearest.list;
        for (std::uint32_t i = 0u; i < kNearest; ++i) g.write32(list + 4u * i, 0u);
        cost(c, nearest.cycles);
        if (!call_game(c, depth, nearest.team, nearest.team_back, fighter)) return true;
        const std::uint32_t team = g.read16(c.r[v0].d[0] + kTeamNumber);
        cost(c, 6);
        if (!call_game(c, depth, fn::team_collect_fighters_nearest_to_point_0027FF80, nearest.collected, current_combat(c), frame + kPlace, team, list, kNearest)) return true;
    }
    for (const auto &[score, back] : kScores) {
        cost(c, 4);
        if (!call_game(c, depth, score, back, self, fighter, parameters)) return true;
    }
    cost(c, 6);
    return kFrame.close(c);
}

// ---- Cubrirse ----

// Lo que comparten los pasos de ai_control_try_guard_0033CFA0. Todo lo que devuelve bool: false = el hilo cambio, hay que salir sin tocar nada.
struct GuardDecision {
    static constexpr OriginalFrame kFrame{176u, 16u, 6u};
    static constexpr std::uint32_t kOldF20 = 0u, kWeights = 128u;  // en la pila
    static constexpr std::uint32_t kUncovered = 0u, kCovered = 1u;     // los dos pesos que se usan, de los ocho
    static constexpr Float kLittle{f32(0.1f)}, kMost{f32(0.9f)};
    static constexpr std::uint64_t kNoAttack = ~0ull;
    static constexpr std::uint32_t kCounterRow = 7u, kRowBytes = 16u;  // la fila de luchador::tabla_sorteo_ia con la que contesta
    static constexpr std::int32_t kTechniques = 6;                     // los ataques con un numero menor son tecnicas
    static constexpr std::uint32_t kThrow = 5u, kSkippedVariant = 2u;  // luchador::variante del rival que no contesta

    Cpu &c;
    std::uint32_t depth;
    Guest g{&c, depth};
    // Lo que sobrevive a una llamada, donde lo busca la traduccion original.
    std::uint64_t &self = c.r[s4].d[0], &rival = c.r[s2].d[0], &decided = c.r[s3].d[0], &alert = c.r[s5].d[0];
    std::uint64_t &attack = c.r[s0].d[0], &temporary = c.r[s1].d[0];  // hasta elegir el ataque, donde estan los dos pesos que se usan

    std::uint32_t field(std::uint32_t offset) const { return u32(self) + offset; }
    std::uint32_t weight(std::uint32_t which) const { return reg(c, sp) + kWeights + 4u * which; }
    std::uint64_t answer() const { return c.r[v0].d[0]; }
    bool fighter(int cycles, std::uint32_t back) {
        cost(c, cycles);
        return call_game(c, depth, fn::control_get_fighter_002B15F0, back, self);
    }
    bool draw(int cycles, std::uint32_t back) {
        cost(c, cycles);
        if (!call_game(c, depth, fn::random_next_mt19937_001AF5B0, back)) return false;
        cost(c, 2);
        return true;
    }
    // Un sorteo contra probabilidad_defenderse: si sale, prende `flag`. Despues el original salta a `next`.
    bool draw_guard_chance(std::uint32_t back, std::uint64_t &flag, std::uint32_t next) {
        if (!draw(2, back)) return false;
        if (random_below(g, answer(), field(ia_luchador::probabilidad_defenderse))) {
            flag = 1u;
            cost(c, 2);
        }
        return !cut_point(c, next);
    }
    // Un sorteo por tiempo contra `chance`. El paso del juego se lee antes de pedir el numero.
    bool draw_per_step(std::uint32_t back, std::uint32_t chance, bool &won) {
        c.f[20] = g.read32(current_combat(c) + combate::dt);
        if (!draw(3, back)) return false;
        won = roll_per_step(g, answer(), Float{c.f[20]}, field(chance));
        return true;
    }
    void lean(Float uncovered, Float covered) {
        const Float stays = g.read_float(weight(kUncovered)), covers = g.read_float(weight(kCovered));
        const Float more_stays = g.add(stays, uncovered), more_covers = g.add(covers, covered);
        g.write_float(weight(kUncovered), more_stays);
        g.write_float(weight(kCovered), more_covers);
    }
    bool same(std::uint32_t expected, std::uint32_t seen) {
        leave_in_v1(c, expected);
        cost(c, 4);
        return expected == seen;
    }

    // Con quien pelea: el rival del luchador o, si no tiene, el objetivo del control (`own_target`, leido antes). Queda en v0, 0 si nadie sirve. `keep` es lo que cuesta guardarlo.
    bool find_rival(std::uint32_t own_target, std::uint32_t back, std::uint32_t nobody, int keep) {
        const std::uint32_t own_rival = g.read32(answer() + luchador::rival), found = own_rival != 0u ? own_rival : own_target;
        cost(c, own_rival != 0u ? 9 : 8);
        if (found == 0u) {
            c.r[v0].d[0] = 0u;
            return !cut_point(c, nobody);
        }
        if (!call_game(c, depth, fn::return_self_if_field_84_zero_002B0C30, back, found)) return false;
        cost(c, keep);
        return true;
    }

    // El rival esta al alcance. Con mas peligro que ocasion puede ponerse alerta, y entonces casi siempre se cubre. Si no se alerto, un segundo sorteo contra la misma probabilidad hace lo contrario.
    bool weigh_near() {
        const Float danger = g.read_float(field(ia_luchador::peligro)), opening = g.read_float(field(ia_luchador::ocasion));
        leave_in_f0(c, opening);
        const bool in_danger = !less_or_equal(c, danger, opening);
        alert = 0u;
        cost(c, 5);
        if (in_danger && !draw_guard_chance(0x0033D270u, alert, 0x0033D070u)) return false;
        cost(c, 2);
        if (alert != 0u) {
            lean(kLittle, kMost);
            decided = 1u;
            cost(c, 13);
        } else {
            bool won = false;
            if (!draw_per_step(0x0033D2D8u, ia_luchador::probabilidad_defenderse, won)) return false;
            if (won) {
                lean(kMost, kLittle);
                decided = 1u;
                cost(c, 14);
            }
            if (cut_point(c, 0x0033D0ACu)) return false;
        }
        cost(c, 3);
        return decided != 0u || react();
    }
    // Contra un rival que ataca (y otra vez si es un Big Bang Attack), un sorteo. Si alguno sale, se cubre seguro.
    bool react() {
        if (same(g.read16(reg(c, gp) - gp_::valor_estado_rival_ataca_guardia_ia), g.read16(rival + luchador::estado_accion)) && !draw_guard_chance(0x0033D378u, decided, 0x0033D0C8u)) return false;
        if (same(g.read16(reg(c, gp) - gp_::valor_accion_rival_bba_guardia_ia), g.read16(rival + luchador::accion)) && !draw_guard_chance(0x0033D3DCu, decided, 0x0033D0D8u)) return false;
        cost(c, 2);
        if (decided != 0u) {
            g.write_float(weight(kCovered), g.add(g.read_float(weight(kCovered)), kOne));
            cost(c, 6);
        }
        return true;
    }
    // El rival esta lejos: no se cubre casi nunca si hay un ataque suelto en camino, y casi siempre si no hay ninguno. Parece al reves, pero es lo que hace el juego.
    bool weigh_far() {
        bool won = false;
        if (!draw_per_step(0x0033D18Cu, ia_luchador::probabilidad_iniciativa, won)) return false;
        if (won) {
            const bool nothing_coming = g.read16(field(ia_luchador::maximo_tabla_efectos)) == 0xFFFFu;
            if (nothing_coming) lean(kLittle, kMost);
            else lean(kMost, kLittle);
            decided = 1u;
            cost(c, nothing_coming ? 18 : 19);
        }
        return !cut_point(c, 0x0033D0F8u);
    }
    // Reparte los pesos y sortea entre los dos. Lo que salio queda en v1.
    bool choose() {
        cost(c, 2);
        if (!call_game(c, depth, fn::ai_normalize_eight_weights_to_one_0033C310, 0x0033D108u, weight(0u))) return false;
        cost(c, 2);
        if (!call_game(c, depth, fn::random_unit_float_0033C2B0, 0x0033D110u)) return false;
        if (!find_weighted_choice(g, Float{c.f[0]}, weight(0u), 0x0033D118u)) return false;
        std::uint64_t &choice = c.r[v1].d[0];
        const bool found = choice < kDecisionWeights;
        if (!found) choice = kUncovered;
        cost(c, found ? 4 : 7);
        return !cut_point(c, 0x0033D154u);
    }

    // El ataque con el que contestar, en `attack`, o kNoAttack. Solo contra un rival que ataca de cerca, y no con un agarre: uno al azar de la fila kCounterRow. Con las tecnicas bloqueadas, no puede ser una tecnica.
    bool pick_counter() {
        temporary = word(g.read32(field(ia_luchador::objetivo)));
        attack = kNoAttack;
        if (!fighter(4, 0x0033D460u) || !find_rival(u32(temporary), 0x0033D488u, 0x0033D488u, 0)) return false;
        cost(c, 2);
        const std::uint64_t target = answer();
        if (target == 0u || !same(g.read16(target + luchador::estado_accion), g.read16(reg(c, gp) - gp_::valor_estado_rival_ataca_contestar_ia))) return true;
        const std::uint32_t variant = g.read16(target + luchador::variante);
        cost(c, variant == kThrow ? 4 : 7);
        if (variant == kThrow || variant == kSkippedVariant) return true;
        c.f[20] = g.read32(field(ia_luchador::parametros));
        cost(c, 5);
        if (!call_game(c, depth, fn::ai_control_distance_to_0033E9D0, 0x0033D4D0u, self, target)) return false;
        const bool near = less(c, Float{c.f[0]}, Float{c.f[20]});
        cost(c, 3);
        if (!near) return true;

        constexpr std::uint32_t kRow = luchador::tabla_sorteo_ia + kRowBytes * kCounterRow;
        temporary = kCounterRow;
        if (!fighter(3, 0x0033D4E8u)) return false;
        temporary = g.read8(answer() + kRow);  // cuantos hay
        cost(c, 6);
        if (temporary == 0u) return true;
        cost(c, 2);
        if (!call_game(c, depth, fn::random_next_mt19937_001AF5B0, 0x0033D508u)) return false;
        mmi::divu(c, 0, reg(c, v0), u32(temporary));
        temporary = c.hi.w[0];  // y cual toca
        attack = kCounterRow;   // la fila, por si el hilo cambia
        if (!fighter(7, 0x0033D524u)) return false;
        const std::int32_t picked = i8(g.read8(answer() + kRow + 1u + u32(temporary)));
        attack = word(u32(picked));
        cost(c, 12);
        if (picked >= kTechniques) return true;
        if (!fighter(2, 0x0033D55Cu)) return false;
        cost(c, 4);
        const bool playable = character_group(c, g.read16(answer() + luchador::id_personaje)) == 0u;
        if (playable) {
            c.r[v0].d[0] = 0u;
            if (cut_point(c, 0x0033D584u)) return false;
        }
        cost(c, 3);
        if (!playable) return true;
        if (!fighter(2, 0x0033D598u)) return false;
        const bool locked = g.read8(answer() + luchador::tecnicas_bloqueadas) != 0u;
        cost(c, locked ? 5 : 3);
        if (locked) attack = kNoAttack;
        return true;
    }
    // Contesta con `attack`, si sale probabilidad_reaccionar: lo deja anotado y no se cubre.
    bool counter(bool &answered) {
        if (!draw(2, 0x0033D5B4u)) return false;
        answered = random_below(g, answer(), field(ia_luchador::probabilidad_reaccionar));
        if (!answered) return true;
        g.write16(field(ia_luchador::ataque_elegido), u32(attack));
        cost(c, 2);
        return !cut_point(c, 0x0033D168u);
    }
    // Se cubre. Si no estaba ya en guardia, probabilidad_tipo_guardia es la de abrir la ventana de la guardia justa.
    bool cover() {
        constexpr std::uint32_t kStartsMotion = 1u;
        if (!fighter(2, 0x0033D618u)) return false;
        const bool guarding = same(g.read16(reg(c, gp) - gp_::valor_estado_propio_guardia_ia), g.read16(answer() + luchador::estado_accion));
        bool just = false;
        if (guarding) {
            if (!fighter(2, 0x0033D6B4u)) return false;
            cost(c, 4);
        } else {
            if (!draw(2, 0x0033D630u)) return false;
            c.f[20] = random_unit(g, answer()).bits;
            if (!fighter(9, 0x0033D684u)) return false;
            just = less(c, Float{c.f[20]}, g.read_float(field(ia_luchador::probabilidad_tipo_guardia)));  // se lee recien ahora
            cost(c, just ? 7 : 8);
        }
        if (!call_game(c, depth, fn::fighter_enter_guard_010F_0029B740, guarding ? 0x0033D6C4u : 0x0033D6A4u, answer(), just ? 1u : 0u, kStartsMotion)) return false;
        cost(c, 2);
        return !cut_point(c, 0x0033D168u);
    }
    bool finish() {
        cost(c, 12);
        c.r[v0].d[0] = decided;
        c.f[20] = g.read32(reg(c, sp) + kOldF20);
        return kFrame.close(c);
    }

    bool run() {
        g.write32(kFrame.open(c) + kOldF20, c.f[20]);
        self = c.r[a0].d[0];
        decided = 0u;
        const bool blocked = g.read8(field(control_peleador::guardia_bloqueada)) != 0u;
        cost(c, 12);
        if (blocked) return finish();
        attack = word(g.read32(field(ia_luchador::objetivo)));
        rival = 0u;
        if (!fighter(3, 0x0033CFE4u) || !find_rival(u32(attack), 0x0033D00Cu, 0x0033D010u, 1)) return true;
        rival = answer();
        cost(c, 2);
        if (rival == 0u) return finish();

        for (std::uint32_t i = 0u; i < kDecisionWeights; ++i) g.write_float(weight(i), kZero);
        li(c, s0, weight(kCovered));
        li(c, s1, weight(kUncovered));
        c.f[20] = g.read32(field(ia_luchador::parametros));
        cost(c, 14);
        if (!call_game(c, depth, fn::ai_control_distance_to_0033E9D0, 0x0033D050u, self, rival)) return true;
        const bool near = less_or_equal(c, Float{c.f[0]}, Float{c.f[20]});
        cost(c, 3);
        if (!(near ? weigh_near() : weigh_far())) return true;
        cost(c, 2);
        if (decided == 0u) return finish();
        if (!choose()) return true;
        cost(c, 4);
        if (c.r[v1].d[0] != kCovered) {
            decided = 0u;
            cost(c, 1);
            return finish();
        }

        if (!pick_counter()) return true;
        const bool has_counter = u16(attack) != u16(kNoAttack);
        cost(c, has_counter ? 7 : 5);
        if (cut_point(c, has_counter ? 0x0033D5ACu : 0x0033D610u)) return true;
        bool answered = false;
        if (has_counter && !counter(answered)) return true;
        if (!answered && !cover()) return true;
        return finish();
    }
};

// ai_control_try_guard_0033CFA0(a0 = control): decide si se cubre. Devuelve 1 si se cubrio o si, en lugar de cubrirse, dejo anotado un ataque para contestar (ia_luchador::ataque_elegido); 0 si no hizo nada.
// Con el rival al alcance pesan el peligro y la ocasion (ai_threat_evaluate_00339240) y si el rival ataca; lejos, si hay un ataque suelto en camino. Con control_peleador::guardia_bloqueada, nunca.
// MOD-HOOK: cuanto se cubre la maquina: probabilidad_defenderse (de cerca) y probabilidad_iniciativa (de lejos); kLittle y kMost, el reparto entre cubrirse y no. Ojo: de cerca, cuando no se alerto,
// MOD-HOOK: probabilidad_defenderse tambien sortea NO cubrirse. Con que contesta: la fila kCounterRow de luchador::tabla_sorteo_ia y probabilidad_reaccionar. La guardia justa: probabilidad_tipo_guardia.
bool ai_control_try_guard_0033CFA0(Cpu &c, std::uint32_t depth) {
    return GuardDecision{c, depth}.run();
}

// ---- El peligro y la ocasion ----

// De donde sale cada una de las dos cuentas de ai_threat_evaluate_00339240. Los cuatro decimales sueltos van por su distancia a gp.
struct SituationScore {
    std::uint32_t result;                               // donde queda, en el control
    std::uint32_t start, just_guard, invulnerable, effect;  // con que empieza, y lo que suma cada cosa que le pasa al luchador
    std::uint32_t by_state, by_variant;                 // las tablas: lo que pesa un rival segun estado_accion y, si dio el aviso, segun variante
    Float reach;                                        // a esta distancia un rival ya no pesaria nada; el minimo es kLeastShare
    std::uint32_t shift;                                // cuanto mas adelante esta el codigo en el original
};

// Suma `more` a la cuenta y la deja entre 0 y 1. `test` y `after` son ciclos; `cut`, a donde salta el original cuando se pasa. false = el hilo cambio.
bool add_to_score(Guest &g, Float more, std::uint32_t cut, int test, int after) {
    Cpu &c = *g.c;
    const std::uint32_t result = reg(c, s2);
    const Float sum = g.add(more, g.read_float(result));
    const bool above = !less_or_equal(c, sum, kOne), below = !above && less(c, sum, kZero);
    const Float total = above ? kOne : below ? kZero : sum;
    cost(c, above ? 11 : below ? 11 + test : 9 + test);
    if (above || below) {
        c.f[1] = total.bits;
        if (cut_point(c, cut)) return false;
    }
    less(c, total, kZero);  // el juego lo acota otra vez, que ya no cambia nada
    leave_in_f0(c, kZero);
    g.write_float(result, total);
    cost(c, 11 + after);
    return true;
}

// Una cuenta de 0 a 1 de como esta la pelea para el luchador (a1), que queda en el control (a0 = evaluador, control+80). Empieza de cero en cada cuadro. Por cada rival de la lista suma lo que pesa lo que
// esta haciendo, menos cuanto mas lejos esta; y despues, si el luchador acaba de hacer una guardia justa, si es invulnerable y si hay algun ataque suelto en la pelea. Se acota despues de CADA suma.
bool score_situation(Cpu &c, std::uint32_t depth, const SituationScore &score) {
    constexpr OriginalFrame kFrame{288u, 16u, 8u, true};
    constexpr std::uint32_t kOldF20 = 0u, kGap = 176u, kMatrix = 192u, kOther = 256u, kOwn = 272u;  // en la pila
    constexpr std::uint32_t kEvaluator = 80u, kRivals = 4u, kHowMany = 3u;
    constexpr std::uint32_t kPosition = 48u, kPlaceMethod = 60u;  // la posicion en una matriz, y el metodo del luchador que da la suya
    constexpr Float kLeastShare{f32(0.5f)};
    Guest g{&c, depth};
    const auto at = [&](std::uint32_t original) { return original + score.shift; };
    const std::uint32_t frame = kFrame.open(c), base = reg(c, gp);
    g.write32(frame + kOldF20, c.f[20]);
    std::uint64_t &self = c.r[s4].d[0], &fighter = c.r[s5].d[0], &index = c.r[s3].d[0];
    std::uint32_t &weight = c.f[20];
    self = c.r[a0].d[0], fighter = c.r[a1].d[0], index = 0u;
    li(c, s2, reg(c, s4) + score.result - kEvaluator);
    // Donde estan los ejes de los dos puntos, por si el hilo cambia.
    li(c, s6, frame + kOwn + 4u), li(c, s7, frame + kOwn + 8u);
    li(c, s1, frame + kOther + 4u), li(c, s0, frame + kOther + 8u), li(c, s8, frame + kOther + 12u);

    const Float start = g.read_float(base - score.start);
    const bool above = !less_or_equal(c, start, kOne), below = !above && less(c, start, kZero);
    g.write_float(reg(c, s2), above ? kOne : below ? kZero : start);
    g.copy128(g.read32(fighter + luchador::puntero_nodo) + kPosition, frame + kOwn, v0);
    cost(c, above ? 42 : below ? 46 : 47);

    while (index < kHowMany) {
        const std::uint32_t listed = g.read32(self + kRivals + 4u * index);
        cost(c, 6);
        if (listed != 0u) {
            cost(c, 2);
            if (!call_game(c, depth, fn::return_self_if_field_84_zero_002B0C30, at(0x00338974u), listed)) return true;
            const std::uint64_t rival = c.r[v0].d[0];
            cost(c, 2);
            if (rival != 0u) {
                const bool warned = g.read8(rival + luchador::aviso_para_ia) != 0u;
                weight = g.add(kZero, g.read_float(score.by_state + 4u * g.read16(rival + luchador::estado_accion))).bits;
                cost(c, 10);
                if (warned) {
                    weight = g.add(Float{weight}, g.read_float(score.by_variant + 4u * g.read16(rival + luchador::variante))).bits;
                    cost(c, 8);
                }
                cost(c, 5);
                if (!call_game(c, depth, g.read32(g.read32(rival + luchador::tabla_virtual) + kPlaceMethod), at(0x00338C04u), frame + kMatrix, rival)) return true;
                g.copy128(frame + kMatrix + kPosition, frame + kOther, v1);
                for (std::uint32_t axis = 0u; axis < 3u; ++axis) g.write_float(frame + kGap + 4u * axis, g.sub(g.read_float(frame + kOwn + 4u * axis), g.read_float(frame + kOther + 4u * axis)));
                g.write_float(frame + kGap + 12u, kOne);
                cost(c, 26);
                if (!call_game(c, depth, fn::vec3_length_00323E30, at(0x00338C6Cu), frame + kGap)) return true;
                Float share = g.sub(kOne, g.div(Float{c.f[0]}, score.reach));
                const bool far = less(c, share, kLeastShare);
                if (far) share = kLeastShare;
                cost(c, far ? 15 : 13);
                c.f[0] = c.f[1] = share.bits;
                if (cut_point(c, at(far ? 0x003389C8u : 0x003389D0u))) return true;
                cost(c, far ? 2 : 0);
                if (!add_to_score(g, g.mul(Float{weight}, share), at(0x00338A08u), 5, 3)) return true;
            }
        }
        ++index;
        cost(c, 5);
        if (index < kHowMany && cut_point(c, at(0x00338954u))) return true;
    }

    const bool guarded = g.read16(fighter + luchador::accion) == accion_luchador::guardia_justa;
    cost(c, 4);
    if (guarded && !add_to_score(g, g.read_float(base - score.just_guard), at(0x00338A9Cu), 5, 1)) return true;
    const bool untouchable = !less_or_equal(c, g.read_float(fighter + luchador::tiempo_invulnerable), kZero);
    cost(c, 6);
    if (untouchable && !add_to_score(g, g.read_float(base - score.invulnerable), at(0x00338B14u), 3, 1)) return true;

    // El juego busca el equipo contrario y lo pasa, pero effect_table_find_max_half_436_0028B1F0 no lo mira: un ataque suelto propio tambien suma.
    cost(c, 2);
    if (!call_game(c, depth, fn::fighter_get_opposite_team_002B0C00, at(0x00338B4Cu), fighter)) return true;
    cost(c, 4);
    if (!call_game(c, depth, fn::effect_table_find_max_half_436_0028B1F0, at(0x00338B5Cu), current_combat(c) + combate::camara_pelea + camara_pelea::tabla_efectos)) return true;
    const bool any_effect = u16(reg(c, v0)) != 0xFFFFu;
    cost(c, 5);
    if (any_effect) {
        if (!add_to_score(g, g.read_float(base - score.effect), at(0x00338BA8u), 5, 3)) return true;
        leave_in_v1(c, kOne.bits);
    } else {
        cost(c, 1);
        leave_in_v1(c, ~0ull);
    }
    cost(c, 12);
    c.f[20] = g.read32(frame + kOldF20);
    return kFrame.close(c);
}

// ai_score_danger_00338D60(a0 = evaluador, a1 = luchador): cuanto peligro corre (ia_luchador::peligro). Lo suben un rival que ataca y un ataque suelto; lo bajan un rival tendido o que dio el aviso, la guardia justa y ser invulnerable.
// MOD-HOOK: cuan prudente es la maquina: dato::peligro_por_estado, dato::peligro_por_variante y los cuatro valores de 0x4EDC40. Con mas peligro que ocasion se cubre y esquiva.
bool ai_score_danger_00338D60(Cpu &c, std::uint32_t depth) {
    constexpr Float kReach{f32(90.0f)};
    return score_situation(c, depth, {ia_luchador::peligro, gp_::peligro_inicial, gp_::peligro_guardia_justa, gp_::peligro_invulnerable, gp_::peligro_ataque_suelto, dato::peligro_por_estado,
                                      dato::peligro_por_variante, kReach, 0x4D0u});
}

// ai_score_opening_00338890(a0 = evaluador, a1 = luchador): cuanta ocasion tiene de atacar (ia_luchador::ocasion). La misma cuenta con los valores al reves: la suben un rival golpeado, en el aire, tendido o
// que dio el aviso, la guardia justa y ser invulnerable; la bajan un rival que ataca y un ataque suelto.
// MOD-HOOK: cuan agresiva es la maquina: dato::ocasion_por_estado, dato::ocasion_por_variante y los cuatro valores de 0x4EDC50. Con mas ocasion que peligro ataca.
bool ai_score_opening_00338890(Cpu &c, std::uint32_t depth) {
    constexpr Float kReach{f32(120.0f)};
    return score_situation(c, depth, {ia_luchador::ocasion, gp_::ocasion_inicial, gp_::ocasion_guardia_justa, gp_::ocasion_invulnerable, gp_::ocasion_ataque_suelto, dato::ocasion_por_estado,
                                      dato::ocasion_por_variante, kReach, 0u});
}

// ---- Moverse ----

// Lo que comparten los pasos de ai_control_try_sidestep_0033DA80. Todo lo que devuelve bool: false = el hilo cambio, hay que salir sin tocar nada.
struct MoveDecision {
    static constexpr OriginalFrame kFrame{240u, 32u, 8u, true};
    static constexpr std::uint32_t kNoForward = 207u, kWeights = 208u;  // en la pila; de 0 a 16 van f20 a f24 de quien llama
    // Las opciones, en el orden de los pesos. La lista tiene ocho lugares y el juego usa seis.
    static constexpr std::uint32_t kStepForward = 0u, kDashForward = 1u, kStepBack = 2u, kDashBack = 3u, kStepSide = 4u, kDashSide = 5u, kOptions = 6u;
    static constexpr Float kMost{f32(0.75f)}, kSome{f32(0.25f)}, kLittle{f32(0.1f)}, kHalf{f32(0.5f)}, kComing{f32(0.9f)};
    static constexpr Float kFar{f32(1.25f)}, kLongestReach{f32(60.0f)}, kRestTime{f32(45.0f)}, kStillTime{f32(120.0f)};
    static constexpr std::uint32_t kWorst = 2u, kNothing = 0xFFFFu;  // ia_luchador::maximo_tabla_efectos

    Cpu &c;
    std::uint32_t depth;
    Guest g{&c, depth};
    // Lo que sobrevive a una llamada, donde lo busca la traduccion original.
    std::uint64_t &self = c.r[s4].d[0], &rival = c.r[s2].d[0], &moves = c.r[s3].d[0], &dodges = c.r[s7].d[0];
    std::uint64_t &option = c.r[s0].d[0];  // hasta elegir: primero el objetivo del control; despues, donde esta el peso de kDashSide
    std::uint32_t &reach = c.f[22], &distance = c.f[23];

    std::uint32_t field(std::uint32_t offset) const { return u32(self) + offset; }
    std::uint32_t weight(std::uint32_t which) const { return reg(c, sp) + kWeights + 4u * which; }
    std::uint64_t answer() const { return c.r[v0].d[0]; }
    std::uint32_t fixed(std::uint32_t offset) const { return g.read16(reg(c, gp) - offset); }
    bool fighter(int cycles, std::uint32_t back) {
        cost(c, cycles);
        return call_game(c, depth, fn::control_get_fighter_002B15F0, back, self);
    }
    bool draw(int cycles, std::uint32_t back) {
        cost(c, cycles);
        if (!call_game(c, depth, fn::random_next_mt19937_001AF5B0, back)) return false;
        cost(c, 2);
        return true;
    }
    // Sin embestidas: solo quedan los pasos.
    bool no_dashes() {
        cost(c, 3);
        return g.read8(field(control_peleador::impulso_bloqueado)) != 0u;
    }
    void raise(std::uint32_t which, Float share) {
        const Float raised = g.add(g.read_float(weight(which)), share);
        g.write_float(weight(which), raised);
        leave_in_f0(c, raised);
    }
    void raise_product(std::uint32_t which, Float share, Float factor) { g.write_float(weight(which), g.mul_add(g.read_float(weight(which)), share, factor)); }
    // Si el luchador que se acaba de pedir es de los personajes jugables. `cut` es donde el original puede cortar cuando lo es; false = el hilo cambio.
    bool ask_playable(std::uint32_t cut, bool &playable) {
        cost(c, 4);
        playable = character_group(c, g.read16(answer() + luchador::id_personaje)) == 0u;
        if (playable) {
            c.r[v0].d[0] = 0u;
            if (cut_point(c, cut)) return false;
        }
        cost(c, 3);
        return true;
    }

    // Acaba de caminar o correr: hasta kRestTime no prueba otro movimiento.
    bool just_moved(bool &resting) {
        resting = false;
        if (!fighter(20, 0x0033DAD0u)) return false;
        cost(c, 4);
        if (fixed(gp_::valor_estado_propio_en_marcha_ia) != g.read16(answer() + luchador::estado_accion)) return true;
        if (!fighter(2, 0x0033DAE8u)) return false;
        resting = less(c, g.read_float(answer() + luchador::tiempo_accion), kRestTime);
        leave_in_f0(c, kRestTime);
        cost(c, 7);
        return true;
    }
    // Con quien pelea: el rival del luchador o, si no tiene, el objetivo del control. Queda en `rival`, 0 si nadie sirve.
    bool find_rival() {
        option = word(g.read32(field(ia_luchador::objetivo)));
        if (!fighter(3, 0x0033DB18u)) return false;
        const std::uint32_t own_rival = g.read32(answer() + luchador::rival), found = own_rival != 0u ? own_rival : u32(option);
        cost(c, own_rival != 0u ? 9 : 8);
        if (found == 0u) {
            rival = 0u;
            return !cut_point(c, 0x0033DB44u);
        }
        if (!call_game(c, depth, fn::return_self_if_field_84_zero_002B0C30, 0x0033DB40u, found)) return false;
        rival = answer();
        cost(c, 1);
        return true;
    }
    // Los ocho pesos en 0, la distancia y el alcance: el del nivel, algo mas largo si es un personaje jugable al que no le alcanza el cosmo para resucitar, y nunca mas de kLongestReach.
    bool measure() {
        for (std::uint32_t i = 0u; i < kDecisionWeights; ++i) g.write_float(weight(i), kZero);
        constexpr Reg kWeightAt[] = {s1, s5, s6, s8, s0};  // donde el original guarda la direccion de los pesos 1 a 5
        for (std::uint32_t i = 0u; i < std::size(kWeightAt); ++i) li(c, kWeightAt[i], weight(1u + i));
        cost(c, 16);
        if (!call_game(c, depth, fn::ai_control_distance_to_0033E9D0, 0x0033DB8Cu, self, rival)) return false;
        reach = g.read32(field(ia_luchador::parametros));
        distance = c.f[0];
        bool playable = false;
        if (!fighter(4, 0x0033DB9Cu) || !ask_playable(0x0033DBC4u, playable)) return false;
        if (playable) {
            if (!fighter(2, 0x0033DDD0u)) return false;
            cost(c, 2);
            if (!call_game(c, depth, fn::get_float_96_or_default_200_002B4550, 0x0033DDD8u, u32(answer()) + luchador::estado)) return false;
            const bool short_of_cosmo = less(c, Float{c.f[0]}, g.read_float(dato::revivir_cosmo_necesario));
            cost(c, short_of_cosmo ? 9 : 5);
            if (short_of_cosmo) reach = g.mul(Float{reach}, kFar).bits;
            if (cut_point(c, 0x0033DBD0u)) return false;
        }
        const bool fits = less_or_equal(c, Float{reach}, kLongestReach);
        cost(c, fits ? 6 : 7);
        if (!fits) reach = kLongestReach.bits;
        return true;
    }

    // Sorteo por tiempo contra probabilidad_carrera. `step` es el registro donde el original guarda el paso del juego, que se lee antes de pedir el numero.
    bool draw_run(std::uint32_t &step, std::uint32_t back, bool &won) {
        step = g.read32(current_combat(c) + combate::dt);
        if (!draw(3, back)) return false;
        won = roll_per_step(g, answer(), Float{step}, field(ia_luchador::probabilidad_carrera));
        return true;
    }
    // Fuera del alcance: avanza, casi siempre caminando si probabilidad_carrera es alta y embistiendo si es baja, y alguna vez retrocede.
    bool weigh_far() {
        bool won = false;
        if (!draw_run(c.f[20], 0x0033DE08u, won)) return false;
        if (won) {
            const Float chance = g.read_float(field(ia_luchador::probabilidad_carrera));
            raise_product(kStepForward, kMost, chance);
            cost(c, 8);
            if (!no_dashes()) {
                raise_product(kDashForward, kMost, g.sub(kOne, chance));
                cost(c, 10);
                if (cut_point(c, 0x0033DE94u)) return false;
            }
            raise(kStepBack, kSome);
            moves = 1u;
            cost(c, 7);
        }
        return !cut_point(c, 0x0033DC48u);
    }
    // Al alcance. Con mas peligro que ocasion puede esquivar: hacia atras o al costado, casi siempre embistiendo. Si no, un sorteo por tiempo: avanza segun la ocasion y se aparta segun el peligro.
    bool weigh_near() {
        std::uint32_t &danger = c.f[21], &opening = c.f[20];
        danger = g.read32(field(ia_luchador::peligro));
        opening = g.read32(field(ia_luchador::ocasion));
        dodges = 0u;
        const bool in_danger = !less_or_equal(c, Float{danger}, Float{opening});
        cost(c, 5);
        if (in_danger) {
            if (!draw(2, 0x0033DEE0u)) return false;
            if (random_below(g, answer(), field(ia_luchador::probabilidad_esquive))) {
                dodges = 1u;
                cost(c, 2);
            }
            if (cut_point(c, 0x0033DC0Cu)) return false;
        }
        cost(c, 2);
        if (dodges != 0u) {
            if (!no_dashes()) {
                raise(kDashBack, kMost);
                raise(kDashSide, kMost);
                cost(c, 10);
                if (cut_point(c, 0x0033DC20u)) return false;
            }
            raise(kStepBack, kSome);
            raise(kStepSide, kSome);
            moves = 1u;
            cost(c, 10);
            return true;
        }

        bool won = false;
        if (!draw_run(c.f[24], 0x0033DF70u, won)) return false;
        if (won) {
            const Float chance = g.read_float(field(ia_luchador::probabilidad_carrera));
            const Float approach = g.mul(Float{opening}, chance), retreat = g.mul(Float{danger}, g.sub(kOne, chance));
            c.f[5] = approach.bits, c.f[6] = retreat.bits;  // por si el hilo cambia en el medio
            cost(c, 5);
            if (!no_dashes()) {
                const Float most = g.mul(kMost, retreat);
                raise_product(kDashForward, kMost, approach);
                raise(kDashBack, most);
                raise(kDashSide, most);
                cost(c, 16);
                if (cut_point(c, 0x0033DFF0u)) return false;
            }
            const Float some = g.mul(kSome, retreat);
            raise_product(kStepForward, kSome, approach);
            raise(kStepBack, some);
            raise(kStepSide, some);
            moves = 1u;
            cost(c, 17);
        }
        return !cut_point(c, 0x0033DC48u);
    }
    // El rival ataca encima (a menos de probabilidad_no_atacar veces el alcance) y es lo mas peligroso que hay: puede embestir al costado.
    bool weigh_attacked() {
        const bool close = less(c, Float{distance}, g.mul(Float{reach}, g.read_float(field(ia_luchador::probabilidad_no_atacar))));
        cost(c, 5);
        if (!close) return true;
        cost(c, 4);
        if (fixed(gp_::valor_estado_rival_ataca_esquivar_ia) != g.read16(rival + luchador::estado_accion)) return true;
        cost(c, 4);
        if (g.read16(field(ia_luchador::maximo_tabla_efectos)) != kWorst) return true;
        if (no_dashes()) return true;
        if (!draw(2, 0x0033DC90u)) return false;
        if (random_below(g, answer(), field(ia_luchador::probabilidad_especial))) {
            raise(kDashSide, g.read_float(field(ia_luchador::probabilidad_defenderse)));
            moves = 1u;
            cost(c, 5);
        }
        return true;
    }
    // Demasiado cerca: puede embestir hacia atras y, si es jugable, algo al costado. El sorteo se gasta aunque no haya embestidas.
    bool weigh_too_close() {
        if (!draw(2, 0x0033E07Cu)) return false;
        if (random_below(g, answer(), field(ia_luchador::probabilidad_esquive)) && !no_dashes()) {
            raise_product(kDashBack, kLittle, g.read_float(field(ia_luchador::probabilidad_esquive)));
            bool playable = false;
            if (!fighter(10, 0x0033E104u) || !ask_playable(0x0033E12Cu, playable)) return false;
            if (playable) {
                raise(kDashSide, kLittle);
                cost(c, 8);
                if (cut_point(c, 0x0033E138u)) return false;
            }
            moves = 1u;
            cost(c, 2);
        }
        return !cut_point(c, 0x0033DD14u);
    }
    // Lejos del todo: embiste hacia adelante, sin sorteo, y si es jugable, algo al costado.
    bool weigh_too_far() {
        const Float limit = g.mul(kFar, Float{reach});
        leave_in_f0(c, limit);
        const bool within = less_or_equal(c, Float{distance}, limit);
        cost(c, 7);
        if (within || no_dashes()) return true;
        raise(kDashForward, kHalf);
        bool playable = false;
        if (!fighter(7, 0x0033DD58u) || !ask_playable(0x0033DD80u, playable)) return false;
        if (playable) {
            raise(kDashSide, kLittle);
            cost(c, 8);
            if (cut_point(c, 0x0033DD8Cu)) return false;
        }
        moves = 1u;
        cost(c, 1);
        return true;
    }
    // Hay algo peligroso (ia_luchador::maximo_tabla_efectos): puede sumarle mucho a la embestida al costado. No prende `moves`: si nada mas quiso moverse, se pierde, pero el sorteo ya se gasto.
    bool weigh_incoming() {
        const std::uint32_t worst = g.read16(field(ia_luchador::maximo_tabla_efectos));
        leave_in_v1(c, word(u32(i32(i16(worst)))));
        cost(c, 4);
        if (worst == kNothing) return true;
        if (!draw(2, 0x0033E198u)) return false;
        if (random_below(g, answer(), field(ia_luchador::probabilidad_defenderse))) {
            raise(kDashSide, kComing);
            cost(c, 8);
        }
        return !cut_point(c, 0x0033DDA0u);
    }

    // Reparte los pesos y sortea entre ellos. Si ninguno llega, la primera opcion.
    bool choose() {
        cost(c, 2);
        if (!call_game(c, depth, fn::ai_normalize_eight_weights_to_one_0033C310, 0x0033E214u, weight(0u))) return false;
        cost(c, 2);
        if (!call_game(c, depth, fn::random_unit_float_0033C2B0, 0x0033E21Cu)) return false;
        if (!find_weighted_choice(g, Float{c.f[0]}, weight(0u), 0x0033E224u)) return false;
        std::uint64_t &choice = c.r[v1].d[0];
        const bool found = choice < kDecisionWeights;
        if (!found) choice = kStepForward;
        cost(c, found ? 4 : 7);
        if (cut_point(c, 0x0033E260u)) return false;
        option = choice;
        return true;
    }
    // Si quien llama pidio no ir hacia adelante, va al costado.
    void avoid_forward() {
        const bool avoid = g.read8(reg(c, sp) + kNoForward) != 0u;
        cost(c, !avoid ? 4 : option == kStepForward ? 7 : option == kDashForward ? 11 : 10);
        if (!avoid) return;
        if (option == kStepForward) option = kStepSide;
        else if (option == kDashForward) option = kDashSide;
    }
    // Un sorteo contra kMost veces probabilidad_no_atacar, que se lee antes de pedir el numero.
    bool draw_prudent(std::uint32_t back, bool &won) {
        c.f[20] = g.read32(field(ia_luchador::probabilidad_no_atacar));
        if (!draw(2, back)) return false;
        const Float unit = random_unit(g, answer()), limit = g.mul(kMost, Float{c.f[20]});
        won = less(c, unit, limit);
        leave_in_v1(c, 0x4F800000u);
        leave_in_f0(c, limit);
        cost(c, 11);
        return true;
    }
    // Contra un rival que no puede contestar con una tecnica, o que esta en un Big Bang Attack, puede cambiar la embestida por el paso.
    bool prefer_steps() {
        cost(c, 2);
        bool busy = g.read8(rival + luchador::tecnicas_bloqueadas) != 0u;
        if (!busy) {
            busy = fixed(gp_::valor_accion_rival_bba_esquivar_ia) == g.read16(rival + luchador::accion);
            cost(c, 4);
        }
        if (!busy) return true;
        bool won = false;
        if (!draw_prudent(0x0033E498u, won)) return false;
        if (won) {
            cost(c, option == kDashForward || option == kDashBack ? 13 : option == kDashSide ? 14 : 12);
            if (option == kDashForward) option = kStepForward;
            else if (option == kDashBack) option = kStepBack;
            else if (option == kDashSide) option = kStepSide;
        }
        return !cut_point(c, 0x0033E2B0u);
    }
    // Si hace menos de kStillTime que se mueve, puede cambiar adelante y atras por el costado.
    bool prefer_sides() {
        if (!fighter(2, 0x0033E2B8u)) return false;
        const bool still = less(c, g.read_float(answer() + luchador::tiempo_acumulado_movimiento), kStillTime);
        leave_in_f0(c, kStillTime);
        cost(c, 7);
        if (!still) return true;
        bool won = false;
        if (!draw_prudent(0x0033E53Cu, won)) return false;
        if (won) {
            leave_in_v1(c, option);
            cost(c, option == kDashForward || option == kDashBack || option == kStepForward ? 16 : option == kStepBack ? 17 : 15);
            if (option == kDashForward || option == kDashBack) option = kDashSide;
            else if (option == kStepForward || option == kStepBack) option = kStepSide;
        }
        return !cut_point(c, 0x0033E2D4u);
    }

    // Un movimiento, y donde vuelven en el original pedir el luchador y empezarlo.
    struct Move {
        std::uint32_t function, asked, done;
    };
    // Cada opcion: [0] hacia abajo o sin lado, [1] hacia arriba. `coin` es donde vuelve el sorteo del lado; 0 = no lo hay. Sin `dash`, siempre es el paso.
    struct Movement {
        std::uint32_t coin;
        Move step[2], dash[2];
    };
    static constexpr Movement kMovements[kOptions] = {
        {0u, {{fn::fighter_enter_step_forward_0103_0029D630, 0x0033E380u, 0x0033E388u}, {}}, {}},
        {0u, {{fn::fighter_enter_step_forward_0103_0029D630, 0x0033E32Cu, 0x0033E334u}, {}}, {{fn::fighter_enter_dash_forward_0107_0029CCA0, 0x0033E314u, 0x0033E31Cu}, {}}},
        {0u, {{fn::fighter_enter_step_back_0104_0029D580, 0x0033E398u, 0x0033E3A0u}, {}}, {}},
        {0u, {{fn::fighter_enter_step_back_0104_0029D580, 0x0033E368u, 0x0033E370u}, {}}, {{fn::fighter_enter_dash_back_0108_0029CA60, 0x0033E350u, 0x0033E358u}, {}}},
        {0x0033E3B0u,
         {{fn::fighter_enter_step_side_down_0105_0029D420, 0x0033E3DCu, 0x0033E3E4u}, {fn::fighter_enter_step_side_up_0106_0029D4D0, 0x0033E3C4u, 0x0033E3CCu}},
         {}},
        {0x0033E3F4u,
         {{fn::fighter_enter_step_side_down_0105_0029D420, 0x0033E468u, 0x0033E470u}, {fn::fighter_enter_step_side_up_0106_0029D4D0, 0x0033E42Cu, 0x0033E434u}},
         {{fn::fighter_enter_dash_side_down_0109_0029C5E0, 0x0033E450u, 0x0033E458u}, {fn::fighter_enter_dash_side_up_010A_0029C820, 0x0033E414u, 0x0033E41Cu}}},
    };
    // Empieza el movimiento elegido. Si el luchador se niega, no se entera nadie.
    bool move() {
        cost(c, 4);
        if (option < kOptions) {
            cost(c, 7);
            const Movement &chosen = kMovements[option];
            std::uint32_t up = 0u;
            if (chosen.coin != 0u) {
                cost(c, 2);
                if (!call_game(c, depth, fn::random_next_mt19937_001AF5B0, chosen.coin)) return false;
                up = u32(answer()) & 1u;
                cost(c, 3);
            }
            const bool dashes = chosen.dash[up].function != 0u && !no_dashes();
            const Move &made = dashes ? chosen.dash[up] : chosen.step[up];
            if (!fighter(2, made.asked)) return false;
            cost(c, 2);
            if (!call_game(c, depth, made.function, made.done, answer())) return false;
            cost(c, 2);
        }
        return !cut_point(c, 0x0033DDA8u);
    }

    bool finish(std::uint64_t result) {
        const std::uint32_t frame = reg(c, sp);
        cost(c, 19);
        c.r[v0].d[0] = result;
        for (std::uint32_t i = 0u; i < 5u; ++i) c.f[20u + i] = g.read32(frame + 4u * i);
        return kFrame.close(c);
    }
    bool run() {
        const std::uint32_t frame = kFrame.open(c);
        for (std::uint32_t i = 0u; i < 5u; ++i) g.write32(frame + 4u * i, c.f[20u + i]);
        g.write8(frame + kNoForward, reg(c, a1));
        self = c.r[a0].d[0];
        moves = 0u;
        bool resting = false;
        if (!just_moved(resting)) return true;
        if (resting) return finish(0u);
        if (!find_rival()) return true;
        cost(c, 2);
        if (rival == 0u) return finish(0u);
        if (!measure()) return true;

        const bool near = less_or_equal(c, Float{distance}, Float{reach});
        cost(c, 3);
        if (!(near ? weigh_near() : weigh_far()) || !weigh_attacked()) return true;
        const bool too_close = less(c, Float{distance}, g.mul(kMost, Float{reach}));
        cost(c, 7);
        if ((too_close && !weigh_too_close()) || !weigh_too_far() || !weigh_incoming()) return true;
        cost(c, 2);
        if (moves == 0u) return finish(moves);

        if (!choose()) return true;
        avoid_forward();
        if (!prefer_steps() || !prefer_sides() || !move()) return true;
        return finish(moves);
    }
};

// ai_control_try_sidestep_0033DA80(a0 = control, a1 = 1 byte: no ir hacia adelante): elige un movimiento corto, un paso o una embestida, adelante, atras o al costado. Pesa seis opciones segun la distancia,
// el peligro y la ocasion (ai_threat_evaluate_00339240) y lo que hace el rival, sortea una y la empieza. Devuelve 1 si quiso moverse, aunque el luchador se niegue; 0 si no hizo nada.
// Con control_peleador::impulso_bloqueado solo da pasos.
// MOD-HOOK: cuanto se mueve la maquina: probabilidad_carrera (por tiempo) y probabilidad_esquive (cuando corre peligro). Los pesos: kMost y kSome, la embestida y el paso; kLittle, kHalf y kComing, lo demas.
// MOD-HOOK: kLongestReach es el tope del alcance; kFar, desde donde embiste sin sortear; kStillTime, desde cuando deja de preferir el costado. Ojo: weigh_far multiplica el paso por probabilidad_carrera y
// MOD-HOOK: la embestida por lo que falta para 1, asi que subirla hace que embista menos.
bool ai_control_try_sidestep_0033DA80(Cpu &c, std::uint32_t depth) {
    return MoveDecision{c, depth}.run();
}

}  // namespace clean
