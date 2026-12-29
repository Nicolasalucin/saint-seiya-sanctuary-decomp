// ai_cpu: que decide la maquina que pelea (corrutinas con Guest). Lo incluye overrides.cpp; el despacho (start con el marco del original), is_clean y los retornos en kCleanReturns estan alla.
// Las listas de decisiones, los sorteos, las decisiones, los parametros del nivel, los destructores y los envoltorios cortos del final estan en C++ comun (etapa 4).
// Comprobacion: SS_ROOT=<ps2-native-recomp> python tools/re/etapa4_check.py 33C2B0 3395D0 339950 3397E0 3396E0 33A0A0 33A120 33A2F0 33A3C0 33A1F0 33A4C0 33A5E0 339AA0 33EE00 33BD80 33D8B0 339C00 33CB00
// 33CD20 33E760 33BAB0 33B530 33F290 33B190 33EB70 33C4D0 339460 33F0B0 33AD50 339330 339360 339430 339A40 339A60 339BD0 339E60 339ED0 339F40 339FB0 33A020 33A100 33A1D0 33A490 33AC30 33EFC0
// Registros: v0, v1 y f0 quedan como en el original. co_await g.loop(destino) es el punto donde el original salta hacia atras
// (ahi el juego puede cortar la ejecucion).

namespace {

// ---- Lo que comparten las decisiones ----

// El control de la maquina (ia_luchador). Cada llamada lleva la direccion de retorno del original.
struct Machine {
    Guest &g;
    std::uint64_t argument;  // el a0 entero con el que se llamo

    std::uint32_t field(std::uint32_t offset) const { return u32(argument) + offset; }
    Guest::Call ask(std::uint32_t function, std::uint32_t back) const { return g.invoke(function, back, argument); }  // otra funcion del control
    Guest::Call fighter(std::uint32_t back) const { return ask(fn::control_get_fighter_002B15F0, back); }
    // Un numero nuevo del generador del juego. Es uno solo para toda la pelea: pedir uno de mas o de menos cambia todo lo que sigue.
    Guest::Call random(std::uint32_t back) const { return g.invoke(fn::random_next_mt19937_001AF5B0, back); }
    // Quien es el rival: el del luchador o, si no tiene, el objetivo del control (`own_target`, leido antes de preguntar por el luchador).
    std::uint32_t rival_or(std::uint64_t fighter, std::uint32_t own_target) const {
        const std::uint32_t rival = g.read32(fighter + luchador::rival);
        g.cycles(rival != 0u ? 7 : 6);
        return rival != 0u ? rival : own_target;
    }
    Float game_step() const { return g.read_float(clean::current_combat(*g.c) + combate::dt); }
};
// Las decisiones contestan en el byte bajo.
std::uint64_t decided(std::uint64_t value) { return value & 0xFFu; }

// Grupo del personaje: 0 los que se eligen en el menu (id menor que 29), 1 y 2 los demas (clean::character_group).
constexpr std::uint32_t kPlayable = 0u;
std::uint32_t fighter_group(Guest &g, std::uint64_t fighter) {
    const std::uint32_t character = g.read16(fighter + luchador::id_personaje);
    clean::leave_in_v1(*g.c, character);
    g.cycles(4);
    return clean::character_group(*g.c, character);
}

// ---- El azar ----

using clean::random_below;
using clean::random_unit;
using clean::roll_at_step;
using clean::roll_per_step;
using clean::opening_beats_danger;

// Resto de dividir el numero sorteado (sin signo). Usa la division del procesador porque lo que deja en hi y lo tambien se compara.
std::uint32_t remainder(Cpu &c, std::uint64_t drawn, std::uint32_t divisor) {
    mmi::divu(c, 0, u32(drawn), divisor);
    return c.hi.w[0];
}

// random_unit_float_0033C2B0(): un decimal al azar entre 0 y 1, en f0.
Task random_unit_float_0033C2B0(Guest &g) {
    constexpr std::uint32_t kLeftInV0 = 0x4F800000u;  // 2^32 como decimal: nadie lo mira
    const Machine none{g, 0u};
    g.cycles(4);
    const std::uint64_t drawn = co_await none.random(0x0033C2C0u);
    g.cycles(2);
    clean::leave_in_f0(*g.c, random_unit(g, drawn));
    g.cycles(8);
    co_return kLeftInV0;
}

// choose_zero_one_two_003395D0(a0 = control; metodo +216): si se recupera al tocar el suelo, y como (lo pregunta fighter_try_ground_recovery_00298100: 1 da la accion 0x410 y 2 la 0x411). La mitad de las veces, 0. Si no, 1 con probabilidad_defenderse, y si no sale, 2 con probabilidad_reaccionar o 0.
// MOD-HOOK: gasta uno, dos o tres numeros del generador segun lo que vaya saliendo.
Task choose_zero_one_two_003395D0(Guest &g) {
    const Machine self{g, g.arg(0)};
    std::uint64_t choice = 0u;
    g.cycles(7);
    const bool stays = ((co_await self.random(0x003395ECu)) & 1u) != 0u;
    g.cycles(3);
    if (!stays) {
        g.cycles(2);
        const std::uint64_t first = co_await self.random(0x00339608u);
        g.cycles(4);
        if (random_below(g, first, self.field(ia_luchador::probabilidad_defenderse))) {
            choice = 1u;
        } else {
            const std::uint64_t second = co_await self.random(0x0033966Cu);
            g.cycles(2);
            if (random_below(g, second, self.field(ia_luchador::probabilidad_reaccionar))) {
                g.cycles(2);
                choice = 2u;
            }
        }
        co_await g.loop(0x003395F8u);
    }
    g.cycles(7);
    co_return choice;
}

// ---- Sorteos que dependen del nivel de la maquina (ia_luchador::nivel, la entrada de dato::tabla_parametros_ia) ----

// Los niveles 70 a 74 son los ultimos de la tabla y se tratan aparte. Que peleas los usan no se midio.
bool is_last_levels(Guest &g, std::uint32_t level) {
    constexpr std::uint32_t kFirst = 70u, kPast = 75u;
    g.cycles(level < kFirst ? 4 : 7);
    return level >= kFirst && level < kPast;
}

// decide_by_counter_and_chance_00339950(a0 = control, f12; metodo +204): contesta a un Big Bang Attack en su escena, donde un jugador aprieta circulo? 1 o 0. Con f12 en 0 o menos, no. Lo comun es 1 de 16. En los niveles 70 a 74: con menos de 30 de vida, siempre;
// si no, 2 de 16 con mas de 150 de cosmo.
// MOD-HOOK: kCommon y kRich son las probabilidades, de 16.
Task decide_by_counter_and_chance_00339950(Guest &g) {
    constexpr Float kLowLife{f32(30.0f)}, kMuchCosmo{f32(150.0f)};
    constexpr std::uint32_t kCommon = 1u, kRich = 2u;
    Cpu &c = *g.c;
    const Machine self{g, g.arg(0)};
    clean::leave_in_f0(c, clean::kZero);
    const bool no_reason = clean::less_or_equal(c, clean::float_argument(c), clean::kZero);
    g.cycles(7);
    if (no_reason) {
        g.cycles(5);
        co_return 0u;
    }
    std::uint32_t chances = kCommon, back = 0x003399BCu;
    if (is_last_levels(g, g.read16(self.field(ia_luchador::nivel)))) {
        g.cycles(2);
        const std::uint64_t fighter = co_await self.fighter(0x00339990u);
        const bool dying = clean::less(c, g.read_float(fighter + luchador::estado_vida), kLowLife);
        g.cycles(7);
        if (dying) {
            clean::leave_in_f0(c, kLowLife);
            g.cycles(6);
            co_return 1u;
        }
        g.cycles(2);
        const std::uint64_t owner = co_await self.fighter(0x003399D4u);
        g.cycles(2);
        const Float cosmo = (co_await g.invoke(fn::get_float_96_or_default_200_002B4550, 0x003399DCu, u32(owner) + luchador::estado)).f0;
        const bool rich = !clean::less_or_equal(c, cosmo, kMuchCosmo);
        g.cycles(6);
        chances = rich ? kRich : kCommon;
        back = rich ? 0x003399FCu : 0x00339A10u;
    }
    g.cycles(2);
    const std::uint64_t drawn = co_await self.random(back);
    g.cycles(8);
    co_return (drawn & 15u) < chances ? 1u : 0u;
}

// decide_by_parameter_chance_003397E0(a0 = control; metodo +208): aprieta un boton este cuadro, en el forcejeo de un Big Bang Attack? 1 o 0. En los niveles 70 a 74: siempre con menos de 50 de vida, y si no 14 de 16. En los demas sale de probabilidad_iniciativa:
// de 0,85 para arriba, 14 de 16; por debajo, de 6 a 10 de 16.
// MOD-HOOK: cuan rapido aprieta la maquina en el forcejeo: kBase (de 16) es el piso y kSteps cuanto le suma el parametro. Con 0,85 pega un salto (kBonus contra kPenalty).
Task decide_by_parameter_chance_003397E0(Guest &g) {
    constexpr Float kHalfLife{f32(50.0f)}, kBold{f32(0.85f)}, kBonus{f32(0.08f)}, kPenalty{f32(0.4f)}, kSteps{f32(9.0f)}, kTwoTo31{0x4F000000u};
    constexpr std::uint32_t kAlways = 16u, kOften = 14u, kMostSteps = 9u, kBase = 5u;
    Cpu &c = *g.c;
    const Machine self{g, g.arg(0)};
    g.cycles(2);
    if (is_last_levels(g, g.read16(self.field(ia_luchador::nivel)))) {
        g.cycles(2);
        const std::uint64_t fighter = co_await self.fighter(0x0033980Cu);
        const bool weak = clean::less(c, g.read_float(fighter + luchador::estado_vida), kHalfLife);
        g.cycles(9);
        const std::uint64_t drawn = co_await self.random(weak ? 0x00339830u : 0x00339844u);  // con poca vida lo pide igual, aunque no lo use
        g.cycles(weak ? 8 : 7);
        co_return (drawn & 15u) < (weak ? kAlways : kOften) ? 1u : 0u;
    }
    const Float initiative = g.read_float(self.field(ia_luchador::probabilidad_iniciativa));
    const bool timid = clean::less(c, initiative, kBold);
    g.cycles(13);
    Float share = timid ? g.sub(initiative, kPenalty) : g.add(initiative, kBonus);
    const bool negative = clean::less(c, share, clean::kZero);
    g.cycles(negative ? 6 : 5);
    if (negative) share = clean::kZero;

    // Parte entera, 16 bits. De 2^31 para arriba la conversion del procesador no alcanza y el juego resta antes.
    const Float scaled = g.mul(kSteps, share);
    const bool huge = clean::less_or_equal(c, kTwoTo31, scaled);
    g.cycles(huge ? 20 : 17);
    std::uint32_t steps = u16(fp::cvt_w_s(huge ? g.sub(scaled, kTwoTo31).bits : scaled.bits));
    if (steps > kMostSteps) {
        steps = kMostSteps;
        g.cycles(1);
    }
    g.cycles(2);
    const std::uint64_t drawn = co_await self.random(0x00339920u);
    clean::leave_in_v1(c, steps);
    g.cycles(9);
    co_return (drawn & 15u) <= steps + kBase ? 1u : 0u;
}

// decide_by_times_revived_003396E0(a0 = control; metodo +212): aprieta un boton este cuadro, para resucitar? 1 o 0. Sale 1 de cada N, y N tambien se sortea. En los niveles 3 y 6, entre 1 y veces_resucitado + 2; en 7 y 18, entre 1 y
// (veces_resucitado + 1) / 2 + 2. En los demas N es 1: siempre. O sea que en esos cuatro niveles, cuanto mas resucito, mas le cuesta.
// MOD-HOOK: gasta dos numeros del generador, o tres en esos cuatro niveles. El primero no se usa (el juego pide el resto de dividirlo por 1).
Task decide_by_times_revived_003396E0(Guest &g) {
    constexpr std::uint32_t kFullLevels[] = {6u, 3u}, kHalfLevels[] = {18u, 7u}, kExtra = 2u;
    Cpu &c = *g.c;
    const Machine self{g, g.arg(0)};
    g.cycles(7);
    co_await self.random(0x003396FCu);
    g.cycles(7);
    const std::uint64_t fighter = co_await self.fighter(0x00339718u);
    const std::uint32_t times = g.read16(fighter + luchador::veces_resucitado), level = g.read16(self.field(ia_luchador::nivel));
    const bool half = level == kHalfLevels[0] || level == kHalfLevels[1], full = level == kFullLevels[0] || level == kFullLevels[1];
    // El original compara de a uno, en este orden: 18, 7, 6 y 3.
    g.cycles(level == kHalfLevels[0] ? 5 : level == kHalfLevels[1] ? 8 : level == kFullLevels[0] ? 11 : full ? 14 : 16);
    std::uint32_t range = 1u;
    if (half || full) {
        g.cycles(2);
        const std::uint64_t drawn = co_await self.random(half ? 0x00339788u : 0x00339760u);
        range = u16(remainder(c, drawn, (half ? (times + 1u) / 2u : times) + kExtra) + 1u);
        g.cycles(half ? 9 : 8);
    }
    g.cycles(2);
    const std::uint64_t drawn = co_await self.random(0x003397B4u);
    clean::leave_in_v1(c, range);
    g.cycles(11);
    co_return remainder(c, drawn, range) == 0u ? 1u : 0u;
}

// ---- Las listas de decisiones ----
//
// Que prueba la maquina segun lo que este haciendo su luchador: acciones en orden, hasta que una sale (contesta distinto de 0). Son los metodos +80 a +168 de la tabla virtual del control
// (0x004CD760); los elige la accion del luchador en fighter_control_dispatch_by_fighter_action_002B0F20 (kActionInputs, en fighter_control_tasks.cpp), igual que con un jugador, que en
// el mismo lugar de su tabla tiene una funcion que mira el mando. Las siete de aca estan escritas como datos y las recorre `run_list`.
// MOD-HOOK: que prefiere hacer la maquina: el orden de `options`. Las direcciones van con su funcion: al mover una opcion se mueve el renglon entero. Cada opcion que se
// MOD-HOOK: prueba gasta numeros del generador, asi que cambiar el orden cambia tambien lo que sale despues.

struct Option {
    std::uint32_t function, back;  // a quien se le pregunta y donde vuelve en el original
    std::uint32_t again = 0u;      // a donde salta el original despues (ahi puede cambiar el hilo); 0 = sigue de largo
    int sidestep = -1;             // a1 de ai_control_try_sidestep: 1 = no ir hacia adelante
    std::uint32_t picked = 0u, thrown = 0u;  // si no son 0, la opcion es atacar: donde vuelven elegir el ataque y lanzarlo
    bool needs_time = false;       // solo si la accion del luchador ya duro lo suficiente (DecisionList::time_asked)
};
constexpr Option attack(std::uint32_t tried, std::uint32_t picked, std::uint32_t thrown, std::uint32_t again) {
    return {fn::ai_control_try_attack_0033C4D0, tried, again, -1, picked, thrown};
}
constexpr Option sidestep(int how, std::uint32_t back, std::uint32_t again) { return {fn::ai_control_try_sidestep_0033DA80, back, again, how}; }
constexpr Option when_ready(Option option) {
    option.needs_time = true;
    return option;
}

struct DecisionList {
    Option first;       // se prueba siempre
    Option options[7];  // despues, hasta que una sale; termina en la primera vacia
    bool answers;       // false: contesta 0 aunque haya hecho algo
    int entry, exit;    // ciclos del principio y del final
    bool leaves_v1 = true;
    std::uint32_t guard_asked = 0u;              // si no es 0, `first` es soltar la guardia y solo se prueba con la guardia ya sostenida lo minimo (dato::guardia_tiempo_minimo)
    std::uint32_t fighter_asked = 0u, time_asked = 0u;  // si no son 0, despues de `first` se pregunta fighter_action_past_first_frames_0029C120
};

Task run_list(Guest &g, const DecisionList &list) {
    Cpu &c = *g.c;
    const Machine self{g, g.arg(0)};
    std::uint64_t done = 0u;
    bool tries_first = true, has_time = false;
    g.cycles(list.entry);
    if (list.guard_asked != 0u) {
        const std::uint64_t fighter = co_await self.fighter(list.guard_asked);
        tries_first = !clean::less(c, g.read_float(fighter + luchador::tiempo_accion), g.read_float(dato::guardia_tiempo_minimo));
        g.cycles(tries_first ? 8 : 6);
    }
    if (tries_first) {
        done = decided(co_await self.ask(list.first.function, list.first.back));
        if (list.first.again != 0u) {
            g.cycles(2);
            co_await g.loop(list.first.again);
        }
    }
    if (list.time_asked != 0u) {
        g.cycles(3);
        const std::uint64_t fighter = co_await self.fighter(list.fighter_asked);
        g.cycles(2);
        has_time = co_await g.invoke(fn::fighter_action_past_first_frames_0029C120, list.time_asked, fighter) != 0u;
        g.cycles(2);
    }

    bool tried_last = true;
    for (const Option &option : list.options) {
        if (option.function == 0u) break;
        if (option.needs_time && !has_time) continue;
        g.cycles(3);
        tried_last = done == 0u;
        if (!tried_last) continue;
        if (option.thrown == 0u) {
            g.cycles(option.sidestep < 0 ? 2 : 3);
            done = decided(option.sidestep < 0 ? co_await self.ask(option.function, option.back) : co_await g.invoke(option.function, option.back, self.argument, option.sidestep));
            g.cycles(option.again != 0u ? 2 : 1);
            if (option.again != 0u) co_await g.loop(option.again);
            continue;
        }
        // Atacar son tres llamadas: si conviene, con que, y lanzarlo. La ultima corre siempre: puede haber quedado un ataque elegido de antes.
        const bool already = g.read8(self.field(ia_luchador::ya_decidio)) != 0u;
        g.cycles(5);
        if (already) continue;
        const bool wants = co_await self.ask(option.function, option.back) != 0u;
        g.cycles(2);
        if (wants) {
            g.cycles(2);
            co_await self.ask(fn::ai_control_pick_attack_0033BE90, option.picked);
        }
        g.cycles(2);
        done = decided(co_await self.ask(fn::ai_control_throw_attack_0033BD80, option.thrown));
        g.cycles(2);
        co_await g.loop(option.again);
        g.cycles(1);
    }
    if (list.leaves_v1 && !tried_last) clean::leave_in_v1(c, done);
    g.cycles(list.exit);
    co_return list.answers ? done : 0u;
}

// try_bab0_special_revive_0033A0A0 (metodo +116, atacando): tecnica al azar, tecnica especial, revivir.
Task try_bab0_special_revive_0033A0A0(Guest &g) {
    static constexpr DecisionList kList{.first = {fn::ai_roll_chance_to_trigger_special_0033BAB0, 0x0033A0B4u},
                                        .options = {{fn::ai_control_try_special_0033B880, 0x0033A0DCu, 0x0033A0C0u}, {fn::ai_control_try_revive_0033B190, 0x0033A0ECu, 0x0033A0CCu}},
                                        .answers = true, .entry = 5, .exit = 5};
    return run_list(g, kList);
}

// decide_walk_revive_attack_sidestep_0033A120 (+108, guardia justa): caminar, revivir, atacar, esquivar de costado. Contesta siempre 0.
Task decide_walk_revive_attack_sidestep_0033A120(Guest &g) {
    static constexpr DecisionList kList{.first = {fn::ai_control_try_walk_0033E630, 0x0033A134u},
                                        .options = {{fn::ai_control_try_revive_0033B190, 0x0033A17Cu, 0x0033A140u},
                                                    attack(0x0033A18Cu, 0x0033A19Cu, 0x0033A1A4u, 0x0033A15Cu),
                                                    sidestep(0, 0x0033A1B8u, 0x0033A16Cu)},
                                        .answers = false, .entry = 5, .exit = 6};
    return run_list(g, kList);
}

// decide_charge_revive_attack_guard_0033A2F0 (+96, carrera y frenada): cargar cosmo, revivir, atacar, cubrirse, esquivar de costado.
Task decide_charge_revive_attack_guard_0033A2F0(Guest &g) {
    static constexpr DecisionList kList{.first = {fn::ai_control_try_charge_cosmo_0033E760, 0x0033A304u},
                                        .options = {{fn::ai_control_try_revive_0033B190, 0x0033A358u, 0x0033A310u},
                                                    attack(0x0033A368u, 0x0033A378u, 0x0033A380u, 0x0033A32Cu),
                                                    {fn::ai_control_try_guard_0033CFA0, 0x0033A390u, 0x0033A33Cu},
                                                    sidestep(1, 0x0033A3A4u, 0x0033A348u)},
                                        .answers = true, .entry = 5, .exit = 5};
    return run_list(g, kList);
}

// decide_revive_attack_guard_dash_0033A3C0 (+92, embestida): revivir; si lo que estaba haciendo ya duro lo suficiente, atacar y cubrirse; y si nada salio, correr.
Task decide_revive_attack_guard_dash_0033A3C0(Guest &g) {
    static constexpr DecisionList kList{.first = {fn::ai_control_try_revive_0033B190, 0x0033A3D8u},
                                        .options = {when_ready(attack(0x0033A448u, 0x0033A458u, 0x0033A460u, 0x0033A410u)),
                                                    when_ready({fn::ai_control_try_guard_0033CFA0, 0x0033A428u}),
                                                    {fn::ai_control_try_dash_0033D720, 0x0033A470u, 0x0033A438u}},
                                        .answers = true, .entry = 6, .exit = 7, .leaves_v1 = false,
                                        .fighter_asked = 0x0033A3E4u, .time_asked = 0x0033A3ECu};
    return run_list(g, kList);
}

// decide_charge_revive_attack_cosmo_0033A1F0 (+100, guardia): soltarla, si ya duro lo minimo; despues cargar cosmo, revivir, atacar y usar el cosmo.
Task decide_charge_revive_attack_cosmo_0033A1F0(Guest &g) {
    static constexpr DecisionList kList{.first = {fn::decide_release_by_target_state_0033CD20, 0x0033A278u, 0x0033A224u},
                                        .options = {{fn::ai_control_try_charge_cosmo_0033E760, 0x0033A288u, 0x0033A230u},
                                                    {fn::ai_control_try_revive_0033B190, 0x0033A298u, 0x0033A23Cu},
                                                    attack(0x0033A2A8u, 0x0033A2B8u, 0x0033A2C0u, 0x0033A258u),
                                                    {fn::ai_control_try_cosmo_0033B530, 0x0033A2D0u, 0x0033A268u}},
                                        .answers = true, .entry = 7, .exit = 7, .leaves_v1 = false, .guard_asked = 0x0033A20Cu};
    return run_list(g, kList);
}

// decide_full_list_0033A4C0 (+84, caminar y correr): cargar cosmo, caminar, revivir, cubrirse, usar el cosmo, atacar, esquivar de costado y volver a quieto. Contesta siempre 0.
Task decide_full_list_0033A4C0(Guest &g) {
    static constexpr DecisionList kList{.first = {fn::ai_control_try_charge_cosmo_0033E760, 0x0033A4D4u},
                                        .options = {{fn::ai_control_try_walk_0033E630, 0x0033A54Cu, 0x0033A4E0u},
                                                    {fn::ai_control_try_revive_0033B190, 0x0033A55Cu, 0x0033A4ECu},
                                                    {fn::ai_control_try_guard_0033CFA0, 0x0033A56Cu, 0x0033A4F8u},
                                                    {fn::ai_control_try_cosmo_0033B530, 0x0033A57Cu, 0x0033A504u},
                                                    attack(0x0033A58Cu, 0x0033A59Cu, 0x0033A5A4u, 0x0033A520u),
                                                    sidestep(0, 0x0033A5B8u, 0x0033A530u),
                                                    {fn::ai_control_return_to_idle_0033D8B0, 0x0033A5C8u, 0x0033A53Cu}},
                                        .answers = false, .entry = 5, .exit = 6};
    return run_list(g, kList);
}

// ai_control_decide_0033A5E0 (+80, quieto): la misma sin volver a quieto, y contesta si hizo algo.
Task ai_control_decide_0033A5E0(Guest &g) {
    static constexpr DecisionList kList{.first = {fn::ai_control_try_charge_cosmo_0033E760, 0x0033A5F4u},
                                        .options = {{fn::ai_control_try_walk_0033E630, 0x0033A660u, 0x0033A600u},
                                                    {fn::ai_control_try_revive_0033B190, 0x0033A670u, 0x0033A60Cu},
                                                    {fn::ai_control_try_guard_0033CFA0, 0x0033A680u, 0x0033A618u},
                                                    {fn::ai_control_try_cosmo_0033B530, 0x0033A690u, 0x0033A624u},
                                                    attack(0x0033A6A0u, 0x0033A6B0u, 0x0033A6B8u, 0x0033A640u),
                                                    sidestep(0, 0x0033A6CCu, 0x0033A650u)},
                                        .answers = true, .entry = 5, .exit = 5};
    return run_list(g, kList);
}

// ---- Destruir el control ----

// Los tres tipos de control de la maquina, de la ultima clase derivada a la primera, y las dos bases que comparten con los demas controles.
struct MachineTables {
    std::uint32_t own, base_1, base_2;  // para +56, +20 y +36
    std::uint32_t parameters;           // para +116, la tabla de ia_luchador::parametros
};
constexpr MachineTables kMachineClasses[] = {{0x004CD760u, 0x004CD768u, 0x004CD774u, 0x004CD844u},
                                             {0x004CD860u, 0x004CD868u, 0x004CD874u, 0x004CD944u},
                                             {0x004CD950u, 0x004CD958u, 0x004CD964u, 0x004CDA34u}};
constexpr MachineTables kByRequests{dato::tv_tarea_control_por_pedidos, dato::tv_tarea_control_por_pedidos_base_1, dato::tv_tarea_control_por_pedidos_base_2, 0u};
constexpr MachineTables kAnyControl{dato::tv_tarea_control_luchador, dato::tv_tarea_control_luchador_base_1, dato::tv_tarea_control, 0u};

void wear_tables(Guest &g, std::uint32_t object, const MachineTables &tables) {
    g.write32(object + tarea_control_luchador::tabla_virtual, tables.own);
    g.write32(object + tarea_control_luchador::tabla_virtual_secundaria, tables.base_1);
    g.write32(object + tarea_control_luchador::tabla_virtual_terciaria, tables.base_2);
}

struct DestroyReturns {
    std::uint32_t release, release_base, task, free;
};

// destroy_control(a0 = control de la maquina, a1 = positivo si se libera la memoria): como lo escribe el compilador, va poniendo las tablas virtuales de cada clase desde kFirst
// hasta la base, y en las dos comunes llama a "soltar". Devuelve a0.
template <std::size_t kFirst, DestroyReturns kAt>
Task destroy_control(Guest &g) {
    constexpr std::uint32_t kRelease = 180u, kParametersTable = 116u;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t object = u32(self);
    const bool frees = i16(g.arg(1)) > 0;
    g.cycles(7);
    if (self != 0u) {
        for (std::size_t level = kFirst; level < std::size(kMachineClasses); ++level) {
            wear_tables(g, object, kMachineClasses[level]);
            g.write32(object + kParametersTable, kMachineClasses[level].parameters);
            g.cycles(13);
        }
        wear_tables(g, object, kByRequests);
        g.cycles(13);
        co_await g.invoke(g.read32(kByRequests.own + kRelease), kAt.release, self);
        wear_tables(g, object, kAnyControl);
        g.cycles(15);
        co_await g.invoke(g.read32(kAnyControl.own + kRelease), kAt.release_base, self);
        g.cycles(3);
        co_await g.invoke(fn::task_destruct_00136DC0, kAt.task, self, 0);
        g.cycles(4);
        if (frees) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, kAt.free, self);
        }
    }
    g.cycles(6);
    co_return self;
}
constexpr auto destroy_control_00339460 = destroy_control<0u, DestroyReturns{0x0033954Cu, 0x00339588u, 0x00339594u, 0x003395ACu}>;
constexpr auto destroy_control_0033F0B0 = destroy_control<1u, DestroyReturns{0x0033F168u, 0x0033F1A4u, 0x0033F1B0u, 0x0033F1C8u}>;
constexpr auto destroy_control_0033AD50 = destroy_control<2u, DestroyReturns{0x0033ADD4u, 0x0033AE10u, 0x0033AE1Cu, 0x0033AE34u}>;

// ---- Una decision a la vez ----

// decide_revive_near_target_00339AA0(a0 = control; metodo +156, por el aire): 1 si puso al luchador en accion_luchador::revive (0x0901). Solo con el rival mas cerca que el primer parametro
// (la distancia) y si sale el sorteo por tiempo contra probabilidad_iniciativa.
Task decide_revive_near_target_00339AA0(Guest &g) {
    Cpu &c = *g.c;
    const Machine self{g, g.arg(0)};
    const std::uint32_t own_target = g.read32(self.field(ia_luchador::objetivo));
    std::uint64_t acted = 0u, target = 0u;
    g.cycles(10);
    const std::uint32_t rival = self.rival_or(co_await self.fighter(0x00339AC8u), own_target);
    g.cycles(2);
    if (rival == 0u) {
        co_await g.loop(0x00339AF0u);
    } else {
        target = co_await g.invoke(fn::return_self_if_field_84_zero_002B0C30, 0x00339AF0u, rival);
    }
    g.cycles(2);
    if (target != 0u) {
        const Float reach = g.read_float(self.field(ia_luchador::parametros));
        g.cycles(4);
        const Float distance = (co_await g.invoke(fn::ai_control_distance_to_0033E9D0, 0x00339B08u, self.argument, target)).f0;
        const bool near = clean::less(c, distance, reach);
        g.cycles(3);
        if (near) {
            const Float step = self.game_step();
            g.cycles(3);
            const std::uint64_t drawn = co_await self.random(0x00339B20u);
            g.cycles(2);
            if (roll_per_step(g, drawn, step, self.field(ia_luchador::probabilidad_iniciativa))) {
                g.cycles(2);
                const std::uint64_t fighter = co_await self.fighter(0x00339B88u);
                g.cycles(3);
                co_await g.invoke(fn::fighter_enter_revive_0901_00294800, 0x00339B94u, fighter, 0);
                acted = 1u;
                g.cycles(1);
            }
        }
    }
    g.cycles(9);
    co_return acted;
}

// refresh_control_state_0033EE00(a0 = control): lo que se prepara en cada cuadro, antes de decidir. Mide la amenaza (el evaluador de +80 deja los dos numeros que compara
// decide_release_by_target_state_0033CD20), pone los factores de danio del nivel y anota en maximo_tabla_efectos si viene algo peligroso: 2 es lo peor, y un rival que
// lanza un Big Bang Attack cuenta como 2.
// MOD-HOOK: ventaja de la maquina: en los escenarios comunes (combate::sin_entrada), el danio que hace y el que recibe se multiplican por los parametros 1 y 2 de su nivel. Si llegar aca cada
// MOD-HOOK: cuadro los multiplica una y otra vez depende de quien repone los valores base (estado +276 y +280), que aca solo se leen.
Task refresh_control_state_0033EE00(Guest &g) {
    constexpr std::uint32_t kEvaluator = 80u, kEvaluate = 16u;                    // el objeto que mide la amenaza y su metodo
    constexpr std::uint32_t kWorst = 2u, kBigBangVariant = 5u;                    // luchador::variante de un Big Bang Attack
    struct Factor {
        std::uint32_t base, parameter, setter, asked, asked_again, set;  // valor base en el estado, parametro del control, quien lo pone y las tres vueltas
    };
    static constexpr Factor kFactors[] = {
        {276u, ia_luchador::parametros + 4u, fn::fighter_status_set_float_268_002B4330, 0x0033EE50u, 0x0033EE5Cu, 0x0033EE70u},     // danio que hace
        {280u, ia_luchador::parametros + 8u, 0x002B4320u, 0x0033EE78u, 0x0033EE84u, 0x0033EE98u}};  // danio que recibe
    Cpu &c = *g.c;
    const Machine self{g, g.arg(0)};
    g.cycles(6);
    co_await self.ask(fn::empty_control_refresh_stub_002B1950, 0x0033EE18u);
    g.cycles(2);
    const std::uint64_t own = co_await self.fighter(0x0033EE20u);
    const std::uint32_t evaluate = g.read32(g.read32(self.field(kEvaluator)) + kEvaluate);
    g.cycles(6);
    co_await g.invoke(evaluate, 0x0033EE38u, self.field(kEvaluator), own, self.field(ia_luchador::parametros));

    const bool no_entrance = g.read8(clean::current_combat(c) + combate::sin_entrada) != 0u;
    g.cycles(4);
    if (no_entrance) {
        for (const Factor &factor : kFactors) {
            g.cycles(2);
            const std::uint32_t status = u32(co_await self.fighter(factor.asked)) + luchador::estado;
            g.cycles(3);
            const std::uint32_t same_status = u32(co_await self.fighter(factor.asked_again)) + luchador::estado;
            const Float value = g.mul(g.read_float(self.field(factor.parameter)), g.read_float(status + factor.base));
            g.cycles(5);
            co_await g.invoke(factor.setter, factor.set, same_status, value);
        }
    }

    g.cycles(2);
    const std::uint64_t fighter = co_await self.fighter(0x0033EEA0u);
    g.cycles(2);
    co_await g.invoke(fn::fighter_get_opposite_team_002B0C00, 0x0033EEA8u, fighter);  // el equipo rival: el original lo pasa a la que sigue, que no lo mira
    const std::uint32_t effects = clean::current_combat(c) + combate::camara_pelea + camara_pelea::tabla_efectos;
    g.cycles(4);
    const std::uint64_t worst = co_await g.invoke(fn::effect_table_find_max_half_436_0028B1F0, 0x0033EEB8u, effects);
    g.write16(self.field(ia_luchador::maximo_tabla_efectos), u32(worst));
    g.cycles(5);
    if (u16(worst) == kWorst) {
        clean::leave_in_v1(c, kWorst);
        g.cycles(5);
        co_return worst;
    }

    const std::uint32_t own_target = g.read32(self.field(ia_luchador::objetivo));
    g.cycles(3);
    const std::uint64_t asker = co_await self.fighter(0x0033EED8u);
    const std::uint32_t rival = self.rival_or(asker, own_target);
    g.cycles(2);
    if (rival == 0u) {
        co_await g.loop(0x0033EF04u);
        g.cycles(7);
        co_return asker;
    }
    const std::uint64_t target = co_await g.invoke(fn::return_self_if_field_84_zero_002B0C30, 0x0033EF00u, rival);
    g.cycles(3);
    if (target != 0u) {
        const std::uint32_t state = g.read16(target + luchador::estado_accion);
        clean::leave_in_v1(c, state);
        g.cycles(4);
        if (state == g.read16(reg(c, gp) - gp_::valor_estado_rival_lanza_bba)) {
            clean::leave_in_v1(c, kBigBangVariant);
            g.cycles(4);
            if (g.read16(target + luchador::variante) == kBigBangVariant) {
                g.write16(self.field(ia_luchador::maximo_tabla_efectos), kWorst);
                clean::leave_in_v1(c, kWorst);
                g.cycles(3);
            }
        }
    }
    g.cycles(5);
    co_return target;
}

// ai_control_throw_attack_0033BD80(a0 = control): lanza ia_luchador::ataque_elegido y lo borra. Devuelve 1 si salio. Los numeros 1 a 6 de los personajes jugables son tecnicas y
// van derecho al luchador; los demas (golpes comunes) quedan anotados en accion_anotada, que el guion del golpe pide solo.
// MOD-HOOK: que tecnica es cada numero: el 2 es la tecnica 1, el 3 la 2 y asi; el 1 (que caeria en el Big Bang Attack) tambien da la 5, como el 6. 0xFFFF = nada elegido.
Task ai_control_throw_attack_0033BD80(Guest &g) {
    constexpr std::uint32_t kNothing = 0xFFFFu, kTechniqueNumbers = 6u;
    Cpu &c = *g.c;
    const Machine self{g, g.arg(0)};
    const std::uint32_t chosen_at = self.field(ia_luchador::ataque_elegido), noted_at = self.field(ia_luchador::accion_anotada);
    bool started = false;
    g.cycles(10);
    if (g.read16(chosen_at) == kNothing) {
        clean::leave_in_v1(c, word(0xFFFFFFFFu));
    } else {
        g.cycles(2);
        g.write16(noted_at, kNothing);
        const std::uint32_t group = fighter_group(g, co_await self.fighter(0x0033BDB0u));
        if (group == kPlayable) co_await g.loop(0x0033BDD8u);
        const std::uint32_t chosen = g.read16(chosen_at), slot = u16(chosen - 1u);
        g.cycles(11);
        if (group == kPlayable && slot < kTechniqueNumbers) {
            g.cycles(slot == 0u ? 8 : 7);
            const std::uint64_t fighter = co_await self.fighter(0x0033BE24u);
            g.cycles(4);
            const std::uint32_t action = slot == 0u ? accion_luchador::tecnica_5 : accion_luchador::big_bang_attack + slot;
            started = co_await g.invoke(fn::fighter_enter_technique_00295510, 0x0033BE34u, fighter, action) != 0u;
            g.cycles(started ? 3 : 2);
        } else {
            const std::uint32_t noted = g.read16(noted_at);
            clean::leave_in_v1(c, word(u32(i32(i16(noted)))));
            started = noted == kNothing;
            g.cycles(started ? 7 : 4);
            if (started) g.write16(noted_at, chosen);
            co_await g.loop(0x0033BE40u);
        }
        g.write16(chosen_at, kNothing);
        g.cycles(2);
    }
    g.cycles(8);
    co_return started ? 1u : 0u;
}

// ai_control_return_to_idle_0033D8B0(a0 = control): 1 si puso quieto al luchador. Sin rival, siempre. Con rival, despues de kLongEnough en lo mismo y si sale el sorteo por tiempo
// contra probabilidad_carrera; si el rival esta lejos hace falta que salga dos veces.
// MOD-HOOK: soltar al rival y volver a quieto: kLongEnough es cuanto tiene que durar la accion; kBlend, los cuadros de mezcla de la animacion.
Task ai_control_return_to_idle_0033D8B0(Guest &g) {
    constexpr Float kLongEnough{f32(45.0f)}, kBlend{f32(4.0f)};
    Cpu &c = *g.c;
    const Machine self{g, g.arg(0)};
    const std::uint32_t own_target = g.read32(self.field(ia_luchador::objetivo)), chance = self.field(ia_luchador::probabilidad_carrera);
    bool leaves = false;
    g.cycles(11);
    const std::uint32_t target = self.rival_or(co_await self.fighter(0x0033D8DCu), own_target);
    g.cycles(2);
    if (target == 0u) {
        leaves = true;
        co_await g.loop(0x0033D9ACu);
    } else {
        const std::uint64_t fighter = co_await self.fighter(0x0033D904u);
        const bool too_soon = clean::less(c, g.read_float(fighter + luchador::tiempo_accion), kLongEnough);
        clean::leave_in_f0(c, kLongEnough);
        g.cycles(7);
        if (!too_soon) {
            const Float step = self.game_step();
            g.cycles(3);
            const std::uint64_t drawn = co_await self.random(0x0033D92Cu);
            g.cycles(2);
            if (roll_per_step(g, drawn, step, chance)) {
                const Float reach = g.read_float(self.field(ia_luchador::parametros));
                g.cycles(4);
                const Float distance = (co_await g.invoke(fn::ai_control_distance_to_0033E9D0, 0x0033D99Cu, self.argument, target)).f0;
                leaves = clean::less(c, distance, reach);
                g.cycles(leaves ? 4 : 3);
                if (!leaves) {
                    const Float step_again = self.game_step();
                    g.cycles(3);
                    const std::uint64_t drawn_again = co_await self.random(0x0033D9D0u);
                    g.cycles(2);
                    leaves = roll_per_step(g, drawn_again, step_again, chance);
                    g.cycles(leaves ? 2 : 0);
                    co_await g.loop(0x0033D9ACu);
                }
            }
        }
    }
    g.cycles(2);
    if (leaves) {
        g.cycles(2);
        const std::uint64_t fighter = co_await self.fighter(0x0033DA40u);
        g.cycles(5);
        co_await g.invoke(fn::fighter_enter_idle_0100_0029DE50, 0x0033DA54u, fighter, 0, kBlend);
        g.cycles(2);
        co_await g.loop(0x0033D9B4u);
    }
    g.cycles(10);
    co_return leaves ? 1u : 0u;
}

// Cuadros de mezcla con los que se vuelve a quieto desde el cosmo (dato::mezcla_reposo_ia).
Float idle_blend(Guest &g) {
    const Float blend = Guest::from_int(g.read16(dato::mezcla_reposo_ia));
    g.cycles(10);
    return blend;
}

// decide_idle_or_cosmo_00339C00(a0 = control; metodo +144): que hacer mientras se carga cosmo (accion_luchador::aura_cosmo). Pasado el tiempo minimo, un personaje jugable vuelve a quieto si lleva mas de kLongEnough y ya junto
// kPlenty de cosmo, o si sale el sorteo por tiempo contra probabilidad_iniciativa; si no, sigue con ai_control_try_cosmo. Contesta si hizo algo.
// Con los personajes 29 en adelante no hace nada.
// MOD-HOOK: hasta cuando carga cosmo la maquina: kLongEnough y kPlenty.
Task decide_idle_or_cosmo_00339C00(Guest &g) {
    constexpr Float kLongEnough{f32(40.0f)}, kPlenty{f32(200.0f)};
    Cpu &c = *g.c;
    const Machine self{g, g.arg(0)};
    std::uint64_t acted = 0u;
    g.cycles(8);
    const std::uint64_t charging = co_await self.fighter(0x00339C20u);
    g.cycles(2);
    const bool minimum = co_await g.invoke(fn::fighter_action_time_reaches_minimum_002950D0, 0x00339C28u, charging) != 0u;
    g.cycles(2);
    if (!minimum) {
        g.cycles(8);
        co_return 0u;
    }
    const bool blocked = g.read8(self.field(control_peleador::aura_bloqueada)) != 0u;
    g.cycles(blocked ? 4 : 5);
    if (!blocked) {
        const std::uint32_t group = fighter_group(g, co_await self.fighter(0x00339C60u));
        if (group == kPlayable) co_await g.loop(0x00339C88u);
        g.cycles(3);
        if (group == kPlayable) {
            g.cycles(2);
            const std::uint64_t timed = co_await self.fighter(0x00339CACu);
            const bool long_enough = !clean::less_or_equal(c, g.read_float(timed + luchador::tiempo_accion), kLongEnough);
            g.cycles(7);
            if (long_enough) {
                g.cycles(2);
                const std::uint64_t owner = co_await self.fighter(0x00339CECu);
                g.cycles(2);
                const Float cosmo = (co_await g.invoke(fn::get_float_96_or_default_200_002B4550, 0x00339CF4u, u32(owner) + luchador::estado)).f0;
                const bool plenty = !clean::less(c, cosmo, kPlenty);
                g.cycles(plenty ? 9 : 10);
                if (!plenty) {
                    g.cycles(2);
                    const std::uint64_t fighter = co_await self.fighter(0x00339DF0u);
                    co_await g.invoke(fn::fighter_enter_idle_0100_0029DE50, 0x00339E34u, fighter, 0, idle_blend(g));
                    g.cycles(2);
                    acted = 1u;
                    co_await g.loop(0x00339D1Cu);
                }
                g.cycles(3);
                if (acted == 0u) {
                    const Float step = self.game_step();
                    g.cycles(3);
                    const std::uint64_t drawn = co_await self.random(0x00339D34u);
                    g.cycles(2);
                    if (roll_per_step(g, drawn, step, self.field(ia_luchador::probabilidad_iniciativa))) {
                        g.cycles(2);
                        const std::uint64_t fighter = co_await self.fighter(0x00339D9Cu);
                        co_await g.invoke(fn::fighter_enter_idle_0100_0029DE50, 0x00339DE0u, fighter, 0, idle_blend(g));
                        g.cycles(2);
                        acted = 1u;
                    }
                }
                co_await g.loop(0x00339CC8u);
            }
            g.cycles(3);
            if (acted == 0u) {
                g.cycles(2);
                acted = decided(co_await self.ask(fn::ai_control_try_cosmo_0033B530, 0x00339CDCu));
                g.cycles(2);
            }
            co_await g.loop(0x00339C94u);
        }
        g.cycles(2);
        co_await g.loop(0x00339C40u);
    }
    g.cycles(acted == 0u ? 12 : 11);
    co_return acted;
}

// pick_table_value_0033CB00(a0 = control, a1 = fila): un ataque al azar de esa fila de luchador::tabla_sorteo_ia, o -1 si esta vacia. Con un personaje jugable, un numero menor que 6
// (una tecnica) se puede descartar: siempre si las tecnicas estan bloqueadas; y si no, por sorteo.
// MOD-HOOK: que ataques usa la maquina: cada fila tiene 16 bytes, cuantos hay y la lista; repetir un numero lo hace mas probable. El descarte es contra probabilidad_defenderse y, con
// MOD-HOOK: el nivel de cosmo alto (dato::umbral_nivel_cosmo), al reves: el parametro de +160 es la probabilidad de quedarse con la tecnica.
Task pick_table_value_0033CB00(Guest &g) {
    constexpr std::uint32_t kRowBytes = 16u, kKeepsTechnique = 160u;
    constexpr std::int32_t kNothing = -1, kTechniques = 6;
    Cpu &c = *g.c;
    const Machine self{g, g.arg(0)};
    const std::uint32_t row = u16(g.arg(1)) * kRowBytes + luchador::tabla_sorteo_ia;
    std::int32_t value = kNothing;
    g.cycles(12);
    const std::uint32_t count = g.read8(co_await self.fighter(0x0033CB30u) + row);
    clean::leave_in_v1(c, row - luchador::tabla_sorteo_ia);
    g.cycles(6);
    if (count != 0u) {
        g.cycles(2);
        const std::uint32_t slot = remainder(c, co_await self.random(0x0033CB6Cu), count);
        g.cycles(8);
        value = i8(g.read8(co_await self.fighter(0x0033CB8Cu) + row + 1u + slot));
        clean::leave_in_v1(c, slot);
        g.cycles(10);
        co_await g.loop(0x0033CB48u);
    }
    g.cycles(5);
    if (value != kNothing) {
        g.cycles(2);
        const std::uint32_t group = fighter_group(g, co_await self.fighter(0x0033CBBCu));
        if (group == kPlayable) co_await g.loop(0x0033CBE4u);
        g.cycles(group == kPlayable ? 6 : 3);
        if (group == kPlayable && value < kTechniques) {
            g.cycles(2);
            bool dropped = g.read8(co_await self.fighter(0x0033CC04u) + luchador::tecnicas_bloqueadas) != 0u;
            g.cycles(5);
            if (!dropped) {
                const std::uint64_t fighter = co_await self.fighter(0x0033CC28u);
                g.cycles(2);
                const bool much_cosmo = decided(co_await g.invoke(fn::fighter_has_halfword_82_above_one_002B4340, 0x0033CC30u, u32(fighter) + luchador::estado)) != 0u;
                g.cycles(5);
                const std::uint64_t drawn = co_await self.random(much_cosmo ? 0x0033CCA8u : 0x0033CC44u);
                g.cycles(2);
                if (much_cosmo) {
                    const Float unit = random_unit(g, drawn), keeps = g.read_float(self.field(kKeepsTechnique));
                    clean::leave_in_f0(c, keeps);
                    dropped = !clean::less_or_equal(c, unit, keeps);
                    g.cycles(9);
                } else {
                    dropped = random_below(g, drawn, self.field(ia_luchador::probabilidad_defenderse));
                }
                g.cycles(dropped ? 2 : 0);
            }
            if (dropped) value = kNothing;
        }
        co_await g.loop(0x0033CB5Cu);
    }
    g.cycles(9);
    co_return word(u32(value));
}

// decide_release_by_target_state_0033CD20(a0 = control): soltar la guardia. La llama decide_charge_revive_attack_cosmo_0033A1F0. Despues de lo minimo que dura (dato::guardia_tiempo_minimo) y con un rival, la suelta salvo que:
// el peligro sea mayor que la ocasion y salga el sorteo; el rival este atacando; o este en un Big Bang Attack y salga el sorteo. Con lo mas peligroso en camino
// (maximo_tabla_efectos en 2) puede soltarla igual. Los tres sorteos son contra probabilidad_defenderse. Devuelve 1 si la solto.
// MOD-HOOK: cuanto aguanta la guardia la maquina: probabilidad_defenderse (0 a 1) y ese tiempo minimo. kBlend, los cuadros de mezcla al volver a quieto.
Task decide_release_by_target_state_0033CD20(Guest &g) {
    constexpr Float kBlend{f32(4.0f)};
    constexpr std::uint32_t kWorst = 2u;
    Cpu &c = *g.c;
    const Machine self{g, g.arg(0)};
    const std::uint32_t chance = self.field(ia_luchador::probabilidad_defenderse);
    g.cycles(9);
    const std::uint64_t holding = co_await self.fighter(0x0033CD44u);
    const Float shortest = g.read_float(dato::guardia_tiempo_minimo);
    const bool too_soon = clean::less(c, g.read_float(holding + luchador::tiempo_accion), shortest);
    clean::leave_in_f0(c, shortest);
    g.cycles(6);
    if (too_soon) {
        g.cycles(9);
        co_return 0u;
    }
    const std::uint32_t own_target = g.read32(self.field(ia_luchador::objetivo));
    g.cycles(3);
    const std::uint32_t rival = self.rival_or(co_await self.fighter(0x0033CD70u), own_target);
    g.cycles(2);
    std::uint64_t target = 0u;
    if (rival == 0u) {
        co_await g.loop(0x0033CD9Cu);
    } else {
        target = co_await g.invoke(fn::return_self_if_field_84_zero_002B0C30, 0x0033CD98u, rival);
        g.cycles(1);
    }
    g.cycles(2);
    if (target == 0u) {
        g.cycles(9);
        co_return 0u;
    }

    const Float danger = g.read_float(self.field(ia_luchador::peligro)), opening = g.read_float(self.field(ia_luchador::ocasion));
    clean::leave_in_f0(c, opening);
    const bool threatened = !clean::less_or_equal(c, danger, opening);
    bool leaves = true;
    g.cycles(5);
    if (threatened) {
        g.cycles(2);
        const std::uint64_t drawn = co_await self.random(0x0033CEB8u);
        g.cycles(2);
        leaves = !random_below(g, drawn, chance);
        g.cycles(leaves ? 0 : 2);
        co_await g.loop(0x0033CDB8u);
    }
    g.cycles(leaves ? 8 : 7);
    if (leaves) {
        leaves = g.read16(target + luchador::estado_accion) != g.read16(reg(c, gp) - gp_::valor_estado_rival_ataca_ia);
        g.cycles(leaves ? 4 : 5);
    }
    const bool worst = g.read16(self.field(ia_luchador::maximo_tabla_efectos)) == kWorst;
    g.cycles(4);
    if (worst) {
        g.cycles(2);
        const std::uint64_t drawn = co_await self.random(0x0033CF1Cu);
        g.cycles(2);
        if (random_below(g, drawn, chance)) {
            g.cycles(2);
            leaves = true;
        }
        co_await g.loop(0x0033CDFCu);
    }
    clean::leave_in_v1(c, leaves ? 1u : 0u);
    g.cycles(4);
    if (leaves) {
        const bool big_bang = g.read16(target + luchador::accion) == g.read16(reg(c, gp) - gp_::valor_accion_rival_bba_ia);
        g.cycles(4);
        if (big_bang) {
            g.cycles(2);
            const std::uint64_t drawn = co_await self.random(0x0033CE24u);
            g.cycles(2);
            leaves = !random_below(g, drawn, chance);
            g.cycles(leaves ? 0 : 1);
        }
    }
    g.cycles(2);
    if (leaves) {
        g.cycles(2);
        const std::uint64_t fighter = co_await self.fighter(0x0033CE8Cu);
        g.cycles(5);
        co_await g.invoke(fn::fighter_enter_idle_0100_0029DE50, 0x0033CEA0u, fighter, 0, kBlend);
    }
    g.cycles(9);
    co_return leaves ? 1u : 0u;
}

// ---- El cosmo y los golpes contra un rival que ataca ----

// Un dato fijo contra lo que hay en el juego. Los datos fijos se releen cada vez, como en el original.
bool matches(Guest &g, std::uint64_t seen, std::uint64_t expected) {
    clean::leave_in_v1(*g.c, seen);
    g.cycles(4);
    return seen == expected;
}

// ai_control_try_charge_cosmo_0033E760(a0 = control): dos decisiones de los personajes jugables, con un rival en la pelea. La primera: con menos de kEnough de cosmo y el rival tendido en el suelo, se pone a juntar
// cosmo (no, si control_peleador::aura_bloqueada no es 0). La segunda, si no hay nada decidido ni anotado: contra un ataque peligroso que no es un Big Bang Attack, y con el rival al alcance, anota
// el golpe 7 (el evento 7, que el guion pide solo). Devuelve 1 si hizo algo.
// MOD-HOOK: juntar cosmo con el rival en el suelo: kEnough, y kRarer divide probabilidad_reaccionar. El golpe 7 sale con probabilidad_especial (parametro 13 del nivel).
Task ai_control_try_charge_cosmo_0033E760(Guest &g) {
    constexpr Float kEnough{f32(200.0f)}, kRarer{f32(3.0f)};
    constexpr std::uint32_t kWorst = 2u, kAnswer = 7u;
    constexpr std::uint64_t kNothing = ~0ull;  // 0xFFFF con signo
    Cpu &c = *g.c;
    const Machine self{g, g.arg(0)};
    const std::uint32_t own_target = g.read32(self.field(ia_luchador::objetivo));
    std::uint64_t target = 0u;
    bool acted = false;
    g.cycles(10);
    const std::uint32_t rival = self.rival_or(co_await self.fighter(0x0033E788u), own_target);
    g.cycles(2);
    if (rival == 0u) {
        co_await g.loop(0x0033E7B4u);
    } else {
        target = co_await g.invoke(fn::return_self_if_field_84_zero_002B0C30, 0x0033E7B0u, rival);
        g.cycles(1);
    }
    g.cycles(2);
    if (target == 0u) {
        g.cycles(9);
        co_return 0u;
    }
    g.cycles(2);
    const std::uint32_t group = fighter_group(g, co_await self.fighter(0x0033E7C4u));
    if (group == kPlayable) co_await g.loop(0x0033E7ECu);
    g.cycles(3);
    if (group != kPlayable) {
        g.cycles(9);
        co_return 0u;
    }

    const bool skips_cosmo = g.read8(self.field(control_peleador::aura_bloqueada)) != 0u;
    g.cycles(3);
    if (!skips_cosmo) {
        g.cycles(2);
        const std::uint64_t owner = co_await self.fighter(0x0033E8F4u);
        g.cycles(2);
        const Float cosmo = (co_await g.invoke(fn::get_float_96_or_default_200_002B4550, 0x0033E8FCu, u32(owner) + luchador::estado)).f0;
        const bool low = clean::less(c, cosmo, kEnough);
        clean::leave_in_v1(c, low ? 0u : 1u);
        g.cycles(low ? 10 : 9);
        if (low && matches(g, g.read16(reg(c, gp) - gp_::valor_estado_rival_tendido_ia), g.read16(target + luchador::estado_accion))) {
            g.cycles(2);
            const std::uint64_t drawn = co_await self.random(0x0033E93Cu);
            g.cycles(2);
            const Float roll = g.mul(kRarer, random_unit(g, drawn));
            clean::leave_in_v1(c, 0x4F800000u);
            clean::leave_in_f0(c, roll);
            g.cycles(11);
            if (clean::less(c, roll, g.read_float(self.field(ia_luchador::probabilidad_reaccionar)))) {
                g.cycles(2);
                const std::uint64_t fighter = co_await self.fighter(0x0033E9A0u);
                g.cycles(2);
                co_await g.invoke(fn::fighter_enter_aura_0900_00295120, 0x0033E9A8u, fighter);
                g.cycles(2);
                acted = true;
            }
        }
        co_await g.loop(0x0033E804u);
    }

    const bool free = g.read8(self.field(ia_luchador::ya_decidio)) == 0u;
    g.cycles(3);
    if (free && matches(g, word(u32(i32(i16(g.read16(self.field(ia_luchador::accion_anotada)))))), kNothing) &&
        matches(g, g.read16(reg(c, gp) - gp_::valor_estado_rival_golpe_7_ia), g.read16(target + luchador::estado_accion)) &&
        matches(g, word(u32(i32(i16(g.read16(self.field(ia_luchador::maximo_tabla_efectos)))))), kWorst) &&
        !matches(g, g.read16(reg(c, gp) - gp_::valor_accion_rival_sin_golpe_7_ia), g.read16(target + luchador::accion))) {
        const Float reach = g.read_float(self.field(ia_luchador::parametros));
        g.cycles(4);
        const Float distance = (co_await g.invoke(fn::ai_control_distance_to_0033E9D0, 0x0033E860u, self.argument, target)).f0;
        const bool near = clean::less(c, distance, reach);
        g.cycles(3);
        if (near) {
            g.cycles(2);
            const std::uint64_t drawn = co_await self.random(0x0033E874u);
            g.cycles(2);
            if (random_below(g, drawn, self.field(ia_luchador::probabilidad_especial))) {
                g.write16(self.field(ia_luchador::accion_anotada), kAnswer);
                g.cycles(3);
                acted = true;
            }
        }
    }
    g.cycles(9);
    co_return acted ? 1u : 0u;
}

// ai_roll_chance_to_trigger_special_0033BAB0(a0 = control): mientras esta pegando, decide si encadena otro golpe: deja en control_eventos_base::accion_pendiente un 1 o un 2 (los dos botones, mitad y mitad), que
// el guion del golpe pide solo (fighter_control_consume_pending_event_002B1860). Devuelve 1 si lo dejo. Sale con kShare de probabilidad_iniciativa y, si la ocasion le gana al peligro, tiene otra
// oportunidad con kShare de probabilidad_reaccionar. Despues puede arrepentirse, con probabilidad_defenderse: una vez si el rival esta ocupado en algo (guardia, ataque o en el suelo) y otra si esta a mas de
// kReachFactor veces el alcance.
// MOD-HOOK: cuanto encadena golpes la maquina: kShare (mas alto, cadenas mas largas). Gasta entre uno y cinco numeros del generador.
Task ai_roll_chance_to_trigger_special_0033BAB0(Guest &g) {
    constexpr Float kShare{f32(0.75f)}, kReachFactor{f32(1.5f)};
    Cpu &c = *g.c;
    const Machine self{g, g.arg(0)};
    const auto rolls = [&](std::uint64_t drawn, Float chance) {  // contra kShare de esa probabilidad, que se leyo antes de pedir el numero
        const Float unit = random_unit(g, drawn), limit = g.mul(kShare, chance);
        clean::leave_in_v1(c, 0x4F800000u);
        clean::leave_in_f0(c, limit);
        g.cycles(11);
        return clean::less(c, unit, limit);
    };
    const bool decided_already = g.read8(self.field(ia_luchador::ya_decidio)) != 0u;
    g.cycles(10);
    if (decided_already) {
        g.cycles(9);
        co_return 0u;
    }
    const Float initiative = g.read_float(self.field(ia_luchador::probabilidad_iniciativa));
    g.cycles(2);
    const std::uint64_t first = co_await self.random(0x0033BAE8u);
    g.cycles(2);
    bool goes = rolls(first, initiative);
    g.cycles(goes ? 1 : 0);
    if (opening_beats_danger(g, self.argument)) {
        const Float reaction = g.read_float(self.field(ia_luchador::probabilidad_reaccionar));
        g.cycles(2);
        const std::uint64_t second = co_await self.random(0x0033BCD8u);
        g.cycles(2);
        if (rolls(second, reaction)) {
            g.cycles(2);
            goes = true;
        }
        co_await g.loop(0x0033BB5Cu);
    }

    g.cycles(2);
    if (goes) {
        const std::uint32_t own_target = g.read32(self.field(ia_luchador::objetivo));
        std::uint64_t target = 0u;
        g.cycles(3);
        const std::uint32_t rival = self.rival_or(co_await self.fighter(0x0033BB70u), own_target);
        g.cycles(2);
        if (rival == 0u) {
            co_await g.loop(0x0033BB9Cu);
        } else {
            target = co_await g.invoke(fn::return_self_if_field_84_zero_002B0C30, 0x0033BB98u, rival);
            g.cycles(1);
        }
        g.cycles(2);
        if (target != 0u) {
            const std::uint32_t state = g.read16(target + luchador::estado_accion);
            clean::leave_in_v1(c, state);
            // El original compara de a uno, en este orden: lanzado, golpeado, desplazamiento y neutral.
            g.cycles(state == estado_accion::lanzado ? 4 : state == estado_accion::golpeado ? 7 : state == estado_accion::desplazamiento ? 10 : 12);
            if (state != estado_accion::lanzado && state != estado_accion::golpeado && state != estado_accion::desplazamiento && state != estado_accion::neutral) {
                g.cycles(2);
                const std::uint64_t drawn = co_await self.random(0x0033BBDCu);
                g.cycles(2);
                if (random_below(g, drawn, self.field(ia_luchador::probabilidad_defenderse))) {
                    goes = false;
                    g.cycles(1);
                }
            }
            const Float reach = g.read_float(self.field(ia_luchador::parametros));
            g.cycles(4);
            const Float distance = (co_await g.invoke(fn::ai_control_distance_to_0033E9D0, 0x0033BC44u, self.argument, target)).f0;
            const bool far = !clean::less_or_equal(c, distance, g.mul(kReachFactor, reach));
            g.cycles(7);
            if (far) {
                g.cycles(2);
                const std::uint64_t drawn = co_await self.random(0x0033BC68u);
                g.cycles(2);
                if (random_below(g, drawn, self.field(ia_luchador::probabilidad_defenderse))) {
                    goes = false;
                    g.cycles(1);
                }
            }
        }
    }
    g.cycles(2);
    if (goes) {
        g.cycles(2);
        g.write16(self.field(control_eventos_base::accion_pendiente), ((co_await self.random(0x0033BD4Cu)) & 1u) + 1u);
        g.cycles(4);
        co_await g.loop(0x0033BCC8u);
    }
    g.cycles(9);
    co_return goes ? 1u : 0u;
}

// ai_control_try_cosmo_0033B530(a0 = control): ponerse a juntar cosmo (accion_luchador::aura_cosmo). Solo los personajes jugables con menos de kEnough, y si control_peleador::aura_bloqueada es 0. Devuelve 1 si empezo. Hay dos maneras:
// si sale el sorteo por tiempo contra probabilidad_iniciativa y el rival esta fuera del alcance, con probabilidad_reaccionar cuando la ocasion le gana al peligro, y si no, mas seguido cuanto MENOS
// se defiende el nivel; o con el rival tendido en el suelo, contra probabilidad_iniciativa.
// MOD-HOOK: cada cuanto junta cosmo la maquina: kEnough es hasta cuanto le interesa, y kRarer divide probabilidad_iniciativa en los dos sorteos (mas chico, mas seguido).
Task ai_control_try_cosmo_0033B530(Guest &g) {
    constexpr Float kEnough{f32(200.0f)}, kRarer{f32(10.0f)};
    Cpu &c = *g.c;
    const Machine self{g, g.arg(0)};
    const bool skips = g.read8(self.field(control_peleador::aura_bloqueada)) != 0u;
    g.cycles(10);
    if (skips) {
        g.cycles(9);
        co_return 0u;
    }
    g.cycles(2);
    const std::uint32_t group = fighter_group(g, co_await self.fighter(0x0033B560u));
    if (group == kPlayable) co_await g.loop(0x0033B588u);
    g.cycles(3);
    if (group != kPlayable) {
        g.cycles(9);
        co_return 0u;
    }
    g.cycles(2);
    const std::uint64_t owner = co_await self.fighter(0x0033B59Cu);
    g.cycles(2);
    const Float cosmo = (co_await g.invoke(fn::get_float_96_or_default_200_002B4550, 0x0033B5A4u, u32(owner) + luchador::estado)).f0;
    const bool low = clean::less(c, cosmo, kEnough);
    clean::leave_in_v1(c, low ? 0u : 1u);
    g.cycles(low ? 10 : 9);
    if (!low) {
        g.cycles(9);
        co_return 0u;
    }

    bool starts = false;
    const Float step = self.game_step();
    g.cycles(3);
    const std::uint64_t drawn = co_await self.random(0x0033B5D8u);
    g.cycles(2);
    const Float roll = g.mul(kRarer, roll_at_step(g, drawn, step)), initiative = g.read_float(self.field(ia_luchador::probabilidad_iniciativa));
    clean::leave_in_f0(c, initiative);
    g.cycles(15);
    if (clean::less(c, roll, initiative)) {
        const std::uint32_t own_target = g.read32(self.field(ia_luchador::objetivo));
        g.cycles(3);
        const std::uint32_t rival = self.rival_or(co_await self.fighter(0x0033B650u), own_target);
        if (rival != 0u) {
            const Float reach = g.read_float(self.field(ia_luchador::parametros));
            g.cycles(3);
            const Float distance = (co_await g.invoke(fn::ai_control_distance_to_0033E9D0, 0x0033B67Cu, self.argument, rival)).f0;
            const bool far = !clean::less_or_equal(c, distance, reach);
            g.cycles(3);
            if (far && opening_beats_danger(g, self.argument)) {
                g.cycles(2);
                const std::uint64_t reacts = co_await self.random(0x0033B6A4u);
                g.cycles(2);
                starts = random_below(g, reacts, self.field(ia_luchador::probabilidad_reaccionar));
                g.cycles(starts ? 2 : 0);
            } else if (far) {
                const Float step_again = self.game_step();
                g.cycles(3);
                const std::uint64_t careless = co_await self.random(0x0033B70Cu);
                g.cycles(2);
                const Float roll_again = roll_at_step(g, careless, step_again), defense = g.read_float(self.field(ia_luchador::probabilidad_defenderse));
                clean::leave_in_v1(c, 0x4F800000u);
                clean::leave_in_f0(c, defense);
                starts = !clean::less_or_equal(c, roll_again, defense);
                g.cycles(starts ? 13 : 12);
            }
        }
    }
    g.cycles(3);

    if (!starts) {
        const std::uint32_t own_target = g.read32(self.field(ia_luchador::objetivo));
        std::uint64_t target = 0u;
        g.cycles(3);
        const std::uint32_t rival = self.rival_or(co_await self.fighter(0x0033B788u), own_target);
        g.cycles(2);
        if (rival == 0u) {
            co_await g.loop(0x0033B7B0u);
        } else {
            target = co_await g.invoke(fn::return_self_if_field_84_zero_002B0C30, 0x0033B7B0u, rival);
        }
        g.cycles(2);
        if (target != 0u && matches(g, g.read16(reg(c, gp) - gp_::valor_estado_rival_tendido_aura_ia), g.read16(target + luchador::estado_accion))) {
            g.cycles(2);
            const std::uint64_t down = co_await self.random(0x0033B7D0u);
            g.cycles(2);
            const Float roll_down = g.mul(kRarer, random_unit(g, down)), chance = g.read_float(self.field(ia_luchador::probabilidad_iniciativa));
            clean::leave_in_v1(c, 0x4F800000u);
            clean::leave_in_f0(c, chance);
            starts = clean::less(c, roll_down, chance);
            g.cycles(starts ? 12 : 11);
        }
    }
    g.cycles(2);
    if (starts) {
        g.cycles(2);
        const std::uint64_t fighter = co_await self.fighter(0x0033B840u);
        g.cycles(2);
        co_await g.invoke(fn::fighter_enter_aura_0900_00295120, 0x0033B848u, fighter);
    }
    g.cycles(9);
    co_return starts ? 1u : 0u;
}

// ---- Los parametros del nivel, segun la dificultad ----

// Una tabla de tres filas (con la vida llena, media y baja) que el juego arma la primera vez que la necesita: escribe las filas en la pila y las copia a su lugar.
// Los 14 parametros, en orden: 0 alcance, 1 danio que hace, 2 danio que recibe, 3 no atacar, 4 iniciativa, 5 reaccionar, 6 defenderse, 7 carrera, 8 sin nombre, 9 esquive, 10 quedarse con la tecnica,
// 11 tipo de guardia, 12 tecnica cercana, 13 especial (los campos de ia_luchador desde parametros).
struct FixedRows {
    std::uint32_t rows, scratch;  // donde queda y donde esta en la pila la primera fila; las otras dos, antes
    int cycles;
    std::uint32_t visited, next, copied[3], ready;  // direcciones del original
    Float values[3][clean::kRowParameters];
};
constexpr std::uint32_t kRowBytes = 4u * clean::kRowParameters, kLifeRows = 3u;
constexpr Float k01{f32(0.1f)}, k05{f32(0.5f)}, k07{f32(0.7f)}, k08{f32(0.8f)}, k09{f32(0.9f)}, k1{f32(1.0f)}, k20{f32(20.0f)};
constexpr FixedRows kEasiest{dato::filas_ia_faciles, 608u, 48, 0x0033F494u, 0x0033F48Cu, {0x0033F4BCu, 0x0033F4CCu, 0x0033F4DCu}, 0x0033F2C0u,
                             {{k20, k1, k1, k01, k01, k01, k01, k01, k01, k01, k01, k01, k01, k01},
                              {k20, k1, k1, k01, k01, k01, k01, k01, k01, k01, k01, k01, k01, k01},
                              {k20, k1, k1, k01, k01, k01, k01, k01, k01, k01, k01, k01, k01, k01}}};
constexpr FixedRows kHardest{dato::filas_ia_dificiles, 416u, 55, 0x0033F5CCu, 0x0033F5C4u, {0x0033F5F4u, 0x0033F604u, 0x0033F614u}, 0x0033F2CCu,
                             {{k20, k1, k1, k1, k09, k09, k09, k01, k01, k07, k08, k05, k05, k07},
                              {k20, k1, k1, k1, k09, k09, k09, k07, k07, k07, k08, k08, k09, k08},
                              {k20, k1, k1, k1, k1, k1, k1, k09, k09, k07, k09, k09, k09, k09}}};

// ai_blend_level_parameters_by_difficulty_0033F290(a0 = destino, a1 = nivel, f12 = dificultad de 0 a 1): las tres filas de parametros de ese nivel (dato::tabla_parametros_ia), mezcladas con la tabla mas facil
// si la dificultad es menor que kMiddle o con la mas dificil si no. El alcance no se mezcla: es siempre el del nivel.
// MOD-HOOK: que tan buena es la maquina: kEasiest y kHardest (los extremos) y dato::tabla_parametros_ia (cada nivel, 168 bytes). Las dos primeras se arman una sola vez por partida.
// MOD-HOOK: por debajo de kMiddle la mezcla llega solo hasta un cuarto del nivel (kMiddle por la dificultad), y en kMiddle pega un salto y es el nivel justo; para que fuera parejo habria que multiplicar por 2.
Task ai_blend_level_parameters_by_difficulty_0033F290(Guest &g) {
    constexpr Float kMiddle{f32(0.5f)}, kTwo{f32(2.0f)};
    constexpr std::uint32_t kScratchStep = 64u, kMixed = 672u;                                          // en la pila: cada fila ocupa 64 bytes; las tres mezcladas van juntas en kMixed
    constexpr std::uint32_t kBlended[] = {224u, 160u, 96u};                                             // y sueltas, aca
    constexpr std::uint32_t kBlendBacks[] = {0x0033F34Cu, 0x0033F360u, 0x0033F374u}, kCopyBacks[] = {0x0033F3ACu, 0x0033F3B8u, 0x0033F3C4u};
    Cpu &c = *g.c;
    const std::uint64_t destination = g.arg(0);
    const std::uint32_t level = u16(g.arg(1)), frame = reg(c, sp);
    const Float difficulty = clean::float_argument(c);

    g.cycles(9);
    for (const FixedRows *fixed : {&kEasiest, &kHardest}) {
        const std::uint32_t ready_at = fixed == &kEasiest ? reg(c, gp) - gp_::filas_ia_faciles_listas : reg(c, gp) - gp_::filas_ia_dificiles_listas;
        const bool ready = g.read8(ready_at) != 0u;
        g.cycles(3);
        if (ready) continue;
        for (std::uint32_t row = 0u; row < kLifeRows; ++row)
            for (std::uint32_t i = 0u; i < clean::kRowParameters; ++i) g.write_float(frame + fixed->scratch - kScratchStep * row + 4u * i, fixed->values[row][i]);
        g.cycles(fixed->cycles);
        for (std::uint32_t row = 0u; row < kLifeRows; ++row) {  // el constructor de cada fila, que no hace nada
            g.cycles(2);
            co_await g.invoke(fn::return_argument_unchanged_0033FA00, fixed->visited, fixed->rows + kRowBytes * row);
            g.cycles(6);
            if (row + 1u < kLifeRows) co_await g.loop(fixed->next);
        }
        for (std::uint32_t row = 0u; row < kLifeRows; ++row) {
            g.cycles(4);
            co_await g.invoke(fn::copy_fourteen_floats_return_destination_0033F980, fixed->copied[row], fixed->rows + kRowBytes * row, frame + fixed->scratch - kScratchStep * row);
        }
        g.cycles(3);
        g.write8(ready_at, 1u);
        co_await g.loop(fixed->ready);
    }

    const std::uint32_t own_rows = dato::tabla_parametros_ia + kLifeRows * kRowBytes * level;
    const bool easy = clean::less(c, difficulty, kMiddle);
    const std::uint32_t from = easy ? dato::filas_ia_faciles : own_rows, to = easy ? own_rows : dato::filas_ia_dificiles;
    const Float blend = easy ? g.mul(kMiddle, difficulty) : g.sub(g.mul(kTwo, difficulty), clean::kOne);
    g.cycles(easy ? 18 : 22);
    for (std::uint32_t row = 0u; row < kLifeRows; ++row) {
        g.cycles(5);
        co_await g.invoke(fn::ai_parameters_lerp_14_floats_0033F820, kBlendBacks[row], frame + kBlended[row], from + kRowBytes * row, to + kRowBytes * row, blend);
    }
    g.cycles(5);
    co_await g.invoke(fn::ai_parameters_copy_three_blocks_0033F6C0, 0x0033F388u, frame + kMixed, frame + kBlended[0], frame + kBlended[1], frame + kBlended[2]);
    for (std::uint32_t row = 0u; row < kLifeRows; ++row) g.write_float(frame + kMixed + kRowBytes * row, g.read_float(own_rows + kRowBytes * row));
    g.cycles(6);
    std::uint64_t last = 0u;
    for (std::uint32_t row = 0u; row < kLifeRows; ++row) {
        g.cycles(3);
        last = co_await g.invoke(fn::copy_fourteen_floats_block_0033F640, kCopyBacks[row], row == 0u ? destination : word(u32(destination) + kRowBytes * row), frame + kMixed + kRowBytes * row);
    }
    g.cycles(9);
    co_return last;
}

// ---- Resucitar y el cuadro de la maquina ----

// ai_control_try_revive_0033B190(a0 = control): junta cosmo para resucitar (accion_luchador 0x901) si el luchador puede (luchador::puede_resucitar) y hay un rival. Solo los personajes jugables. Devuelve lo que
// contesta fighter_enter_revive_0901_00294800 (el byte bajo), o 0 si no lo intento. Con el rival al alcance: contra probabilidad_iniciativa y, ademas, probabilidad_reaccionar a la mitad de seguido (kRarer), si la
// ocasion le gana al peligro; o contra probabilidad_especial si el rival ataca con lo mas peligroso. Si nada de eso salio, cuando ya le pegaron seguido mas de kBeaten, contra probabilidad_defenderse.
// MOD-HOOK: cada cuanto intenta resucitar la maquina: kRarer y kBeaten. Los cuatro sorteos son por tiempo: salen igual de seguido a cualquier velocidad.
Task ai_control_try_revive_0033B190(Guest &g) {
    constexpr Float kRarer{f32(2.0f)}, kBeaten{f32(210.0f)};
    constexpr std::uint64_t kWorst = 2u;
    Cpu &c = *g.c;
    const Machine self{g, g.arg(0)};
    g.cycles(9);
    const bool can = g.read8((co_await self.fighter(0x0033B1B4u)) + luchador::puede_resucitar) != 0u;
    g.cycles(3);
    if (can) g.cycles(3);
    if (!can || g.read8(self.field(ia_luchador::ya_decidio)) != 0u) {
        g.cycles(9);
        co_return 0u;
    }
    g.cycles(2);
    const std::uint32_t group = fighter_group(g, co_await self.fighter(0x0033B1E4u));
    if (group == kPlayable) co_await g.loop(0x0033B20Cu);
    g.cycles(3);
    if (group != kPlayable) {
        g.cycles(9);
        co_return 0u;
    }
    const std::uint32_t own_target = g.read32(self.field(ia_luchador::objetivo));
    std::uint64_t target = 0u;
    g.cycles(3);
    const std::uint32_t rival = self.rival_or(co_await self.fighter(0x0033B224u), own_target);
    g.cycles(2);
    if (rival == 0u) {
        co_await g.loop(0x0033B250u);
    } else {
        target = co_await g.invoke(fn::return_self_if_field_84_zero_002B0C30, 0x0033B24Cu, rival);
        g.cycles(1);
    }
    g.cycles(2);
    if (target == 0u) {
        g.cycles(9);
        co_return 0u;
    }

    bool goes = false;
    const Float reach = g.read_float(self.field(ia_luchador::parametros));
    g.cycles(4);
    const Float distance = (co_await g.invoke(fn::ai_control_distance_to_0033E9D0, 0x0033B268u, self.argument, target)).f0;
    const bool near = clean::less(c, distance, reach);
    g.cycles(3);
    if (near) {
        const Float step = self.game_step();
        g.cycles(3);
        const std::uint64_t first = co_await self.random(0x0033B2CCu);
        g.cycles(2);
        if (roll_per_step(g, first, step, self.field(ia_luchador::probabilidad_iniciativa)) && opening_beats_danger(g, self.argument)) {
            const Float step_again = self.game_step();
            g.cycles(3);
            const std::uint64_t second = co_await self.random(0x0033B34Cu);
            g.cycles(2);
            const Float roll = g.mul(kRarer, roll_at_step(g, second, step_again));
            goes = clean::less(c, roll, g.read_float(self.field(ia_luchador::probabilidad_reaccionar)));
            g.cycles(goes ? 16 : 15);
        }
        g.cycles(3);
        if (!goes && matches(g, g.read16(reg(c, gp) - gp_::valor_estado_rival_resucitar_ia), g.read16(target + luchador::estado_accion)) &&
            matches(g, word(u32(i32(i16(g.read16(self.field(ia_luchador::maximo_tabla_efectos)))))), kWorst)) {
            const Float reach_again = g.read_float(self.field(ia_luchador::parametros));
            g.cycles(4);
            const Float distance_again = (co_await g.invoke(fn::ai_control_distance_to_0033E9D0, 0x0033B3F8u, self.argument, target)).f0;
            const bool still_near = clean::less(c, distance_again, reach_again);
            g.cycles(3);
            if (still_near) {
                const Float step_last = self.game_step();
                g.cycles(3);
                const std::uint64_t third = co_await self.random(0x0033B410u);
                g.cycles(2);
                goes = roll_per_step(g, third, step_last, self.field(ia_luchador::probabilidad_especial));
                g.cycles(goes ? 2 : 0);
            }
        }
        co_await g.loop(0x0033B274u);
    }

    g.cycles(3);
    if (!goes) {
        g.cycles(2);
        const std::uint64_t fighter = co_await self.fighter(0x0033B480u);
        const bool beaten = !clean::less_or_equal(c, g.read_float(fighter + luchador::tiempo_golpes_seguidos), kBeaten);
        clean::leave_in_f0(c, kBeaten);
        g.cycles(7);
        if (beaten) {
            const Float step = self.game_step();
            g.cycles(3);
            const std::uint64_t drawn = co_await self.random(0x0033B4A8u);
            g.cycles(2);
            goes = roll_per_step(g, drawn, step, self.field(ia_luchador::probabilidad_defenderse));
            g.cycles(goes ? 2 : 0);
        }
        co_await g.loop(0x0033B280u);
    }
    std::uint64_t started = 0u;
    g.cycles(2);
    if (goes) {
        g.cycles(2);
        const std::uint64_t fighter = co_await self.fighter(0x0033B290u);
        g.cycles(3);
        started = decided(co_await g.invoke(fn::fighter_enter_revive_0901_00294800, 0x0033B29Cu, fighter, 0));
        g.cycles(1);
    }
    g.cycles(9);
    co_return started;
}

// La espera hasta la proxima decision: entre `shortest` y `shortest` + `spread` (en unidades de combate::dt), al azar, por `share`.
Float draw_wait(Guest &g, std::uint64_t drawn, Float shortest, Float spread, Float share) {
    const Float unit = random_unit(g, drawn);
    return g.mul(g.mul_add(shortest, spread, unit), share);
}

// ai_control_update_0033EB70(a0 = control): un cuadro de la maquina. Primero saca de la lista de ordenes del luchador (par_de_arreglos_a) las que ya vencieron, sin mirarlas: la maquina no las usa. Despues, si el
// luchador le hace caso al control, baja espera_decision. Cuando llega a 0, y hasta que haga algo, en cada cuadro: ve si sostiene el Big Bang Attack, mezcla los parametros del nivel, gira hacia el objetivo y prueba
// la lista de decisiones de la accion en curso, salvo que tenga pedido un Big Bang Attack y ya haya soltado el boton. Si hizo algo, sortea la espera siguiente.
// MOD-HOOK: ritmo de la maquina: entre kShortest y kShortest + kSpread, multiplicado por 1 - probabilidad_no_atacar (o sea que ese parametro, cuanto mas alto, mas rapida la hace). Con los personajes 29 a 37, si su
// MOD-HOOK: dificultad no es kMiddle, manda ella: entre kBossShortest y kBossShortest + kBossSpread, por 1 - dificultad, y gasta otro numero del generador.
Task ai_control_update_0033EB70(Guest &g) {
    constexpr Float kShortest{f32(10.0f)}, kSpread{f32(50.0f)}, kBossShortest{f32(30.0f)}, kBossSpread{f32(70.0f)}, kMiddle{f32(0.5f)};
    constexpr std::uint32_t kEntry = 64u, kNoEntry = 0xFFFFu;  // en la pila: la orden que se saca de la lista
    constexpr std::uint32_t kBosses = 1u;                      // el grupo de los personajes 29 a 37
    Cpu &c = *g.c;
    const Machine self{g, g.arg(0)};
    const std::uint32_t wait_at = self.field(ia_luchador::espera_decision), entry = reg(c, sp) + kEntry;
    g.cycles(6);
    for (;;) {
        g.cycles(2);
        const std::uint64_t fighter = co_await self.fighter(0x0033EB90u);
        g.cycles(4);
        co_await g.invoke(fn::record_list_pop_earliest_due_entry_003385A0, 0x0033EBA0u, entry, u32(fighter) + luchador::par_de_arreglos_a, clean::kZero);
        g.cycles(5);
        if (g.read16(entry) == kNoEntry) break;
        co_await g.loop(0x0033EB88u);
    }
    g.cycles(2);
    const std::uint64_t accepts = co_await self.ask(fn::fighter_control_can_accept_input_002B14F0, 0x0033EBBCu);
    g.cycles(2);
    if (accepts == 0u) {
        g.cycles(6);
        co_return 0u;
    }

    // La espera baja con el reloj del combate y no pasa de 0. Se relee cada vez, como en el original: el hilo puede cambiar en el medio.
    const Float wait = g.read_float(wait_at);
    const bool waiting = !clean::less_or_equal(c, wait, clean::kZero);
    g.cycles(6);
    if (waiting) {
        clean::leave_in_v1(c, word(clean::current_combat(c)));
        g.write_float(wait_at, g.sub(wait, self.game_step()));
        g.cycles(5);
        co_await g.loop(0x0033EBDCu);
    }
    const bool past = clean::less(c, g.read_float(wait_at), clean::kZero);
    g.cycles(6);
    if (past) {
        g.write_float(wait_at, clean::kZero);
        g.cycles(2);
        co_await g.loop(0x0033EBF4u);
    }
    const bool now = clean::equal(c, clean::kZero, g.read_float(wait_at));
    clean::leave_in_f0(c, clean::kZero);
    g.cycles(6);
    if (!now) {
        g.cycles(6);
        co_return accepts;
    }

    g.cycles(2);
    co_await self.ask(fn::ai_control_try_big_bang_attack_0033AE50, 0x0033EC14u);
    g.cycles(2);
    co_await self.ask(fn::ai_control_load_parameters_0033A6E0, 0x0033EC1Cu);
    g.cycles(2);
    co_await self.ask(fn::ai_control_face_target_0033EA50, 0x0033EC24u);
    g.cycles(3);
    const std::uint64_t fighter = co_await self.fighter(0x0033EC30u);
    g.cycles(2);
    const bool requested = co_await g.invoke(fn::fighter_big_bang_is_requested_00292D00, 0x0033EC38u, fighter) != 0u;
    g.cycles(2);
    bool released = false;
    std::uint64_t left = 0u;  // lo que queda en v0: nadie lo mira
    if (requested) {
        g.cycles(2);
        left = co_await self.fighter(0x0033EDC8u);
        released = g.read8(left + luchador::tecnicas_bloqueadas) == 0u;
        g.cycles(released ? 5 : 3);
        co_await g.loop(0x0033EC40u);
    }
    g.cycles(3);
    if (released) {
        clean::leave_in_v1(c, 1u);
        g.cycles(6);
        co_return left;
    }
    g.cycles(2);
    const bool acted = co_await self.ask(fn::fighter_control_dispatch_by_fighter_action_002B0F20, 0x0033EC54u) != 0u;
    g.cycles(2);
    if (!acted) {
        g.cycles(6);
        co_return 0u;
    }

    const Float hurry = g.read_float(self.field(ia_luchador::probabilidad_no_atacar));
    g.cycles(2);
    const std::uint64_t drawn = co_await self.random(0x0033EC64u);
    g.cycles(2);
    g.write_float(wait_at, draw_wait(g, drawn, kShortest, kSpread, g.sub(clean::kOne, hurry)));
    g.cycles(18);
    left = co_await self.fighter(0x0033ECDCu);
    const std::uint32_t group = fighter_group(g, left);
    clean::leave_in_v1(c, group == kPlayable ? 1u : 0u);
    g.cycles(group == kPlayable ? 0 : 1);
    if (group == kBosses) {
        const bool ordinary = clean::equal(c, kMiddle, g.read_float(self.field(ia_luchador::dificultad)));
        clean::leave_in_v1(c, kMiddle.bits);
        clean::leave_in_f0(c, kMiddle);
        g.cycles(7);
        if (!ordinary) {
            g.cycles(2);
            left = co_await self.random(0x0033ED28u);
            g.cycles(2);
            const Float next = draw_wait(g, left, kBossShortest, kBossSpread, g.sub(clean::kOne, g.read_float(self.field(ia_luchador::dificultad))));
            g.write_float(wait_at, next);
            clean::leave_in_v1(c, clean::kOne.bits);
            clean::leave_in_f0(c, next);
            g.cycles(24);
            co_return left;
        }
    }
    g.cycles(6);
    co_return left;
}

// ---- Atacar ----

// Un numero nuevo para un sorteo, y si sale contra la probabilidad que hay en `chance_at` (se lee despues de pedir el numero).
Guest::Call draw(const Machine &self, std::uint32_t back) {
    self.g.cycles(2);
    return self.random(back);
}
bool wins(Guest &g, std::uint64_t drawn, std::uint32_t chance_at) {
    g.cycles(2);
    return random_below(g, drawn, chance_at);
}

// ai_control_try_attack_0033C4D0(a0 = control): la maquina quiere atacar ahora? 1 o 0; con que lo elige despues ai_control_pick_attack_0033BE90. Con un ataque ya elegido contesta 0 (se lanza igual) y, si el luchador se
// quedo sin rival, lo borra. Las ganas salen de probabilidad_iniciativa y probabilidad_reaccionar cuando la ocasion le gana al peligro (ai_threat_evaluate_00339240), del ataque peligroso o del aviso del rival. Despues
// las frenan: que este lejos, tendido, embistiendo, invulnerable o preparando un Big Bang Attack. Tras una guardia justa puede volver a querer aunque algo lo haya frenado.
// MOD-HOOK: cuanto ataca la maquina: las tres probabilidades de arriba y probabilidad_especial. Lo que la frena es probabilidad_no_atacar, que se sortea hasta cuatro veces (la ultima, por kHalf): lejos es a mas de
// MOD-HOOK: kFar veces el alcance. Todas van de 0 a 1. Gasta de 0 a 10 numeros del generador, y los dos primeros siempre juntos.
Task ai_control_try_attack_0033C4D0(Guest &g) {
    constexpr Float kFar{f32(1.5f)}, kHalf{f32(0.5f)};
    constexpr std::uint32_t kNothing = 0xFFFFu, kWorst = 2u;
    Cpu &c = *g.c;
    const Machine self{g, g.arg(0)};
    const std::uint32_t brake = self.field(ia_luchador::probabilidad_no_atacar), react = self.field(ia_luchador::probabilidad_reaccionar);
    bool wants = false;
    const auto change = [&](bool answer) {
        wants = answer;
        g.cycles(1);
    };
    g.cycles(14);
    if (g.read16(self.field(ia_luchador::ataque_elegido)) != kNothing) {
        const bool alone = g.read32(co_await self.fighter(0x0033C934u) + luchador::rival) == 0u;
        g.cycles(3);
        if (alone) {
            g.write16(self.field(ia_luchador::ataque_elegido), kNothing);
            g.write16(self.field(ia_luchador::accion_anotada), kNothing);
            g.cycles(3);
        }
        g.cycles(10);
        co_return 0u;
    }

    const bool has_rival = g.read32(co_await self.fighter(0x0033C508u) + luchador::rival) != 0u;
    g.cycles(3);
    if (has_rival) {
        const Float opening = g.read_float(self.field(ia_luchador::ocasion)), danger = g.read_float(self.field(ia_luchador::peligro));  // no se releen
        g.cycles(1);
        if (wins(g, co_await draw(self, 0x0033C520u), self.field(ia_luchador::probabilidad_iniciativa))) {
            g.cycles(3);
            if (!clean::less_or_equal(c, opening, danger)) change(true);
        }
        if (wins(g, co_await draw(self, 0x0033C58Cu), react)) {
            g.cycles(3);
            if (!clean::less(c, opening, danger)) change(true);  // aca alcanza con que sean iguales
        }
    }

    const std::uint32_t own_target = g.read32(self.field(ia_luchador::objetivo));
    g.cycles(3);
    const std::uint32_t rival = self.rival_or(co_await self.fighter(0x0033C5FCu), own_target);
    g.cycles(2);
    std::uint64_t target = 0u;
    if (rival == 0u) {
        co_await g.loop(0x0033C628u);
    } else {
        target = co_await g.invoke(fn::return_self_if_field_84_zero_002B0C30, 0x0033C624u, rival);
        g.cycles(1);
    }
    g.cycles(2);
    if (target != 0u) {  // sin rival nada la frena: si ya queria, quiere
        const auto state = [&] { return g.read16(target + luchador::estado_accion); };
        const auto action = [&] { return g.read16(target + luchador::accion); };
        g.cycles(4);
        if (wants && matches(g, g.read16(reg(c, gp) - gp_::valor_estado_rival_ataca_atacar_ia), state()) && wins(g, co_await draw(self, 0x0033C658u), self.field(ia_luchador::probabilidad_defenderse))) change(false);
        g.cycles(3);
        if (!wants) {
            const bool worst = g.read16(self.field(ia_luchador::maximo_tabla_efectos)) == kWorst;
            g.cycles(4);
            if (worst && wins(g, co_await draw(self, 0x0033C6D4u), self.field(ia_luchador::probabilidad_especial))) change(true);
        }
        g.cycles(3);
        if (!wants) {
            const bool warned = g.read8(target + luchador::aviso_para_ia) != 0u;
            g.cycles(3);
            if (warned && wins(g, co_await draw(self, 0x0033C74Cu), react)) change(true);
        }

        g.cycles(4);
        if (wants) {
            g.cycles(3);
            const Float distance = (co_await g.invoke(fn::ai_control_distance_to_0033E9D0, 0x0033C968u, self.argument, target)).f0;
            const bool far = !clean::less_or_equal(c, distance, g.mul(kFar, g.read_float(self.field(ia_luchador::parametros))));
            g.cycles(8);
            if (far && wins(g, co_await draw(self, 0x0033C990u), brake)) {
                wants = false;
                g.cycles(2);
            }
            co_await g.loop(0x0033C7B4u);
        }
        g.cycles(4);
        if (wants && matches(g, g.read16(reg(c, gp) - gp_::valor_estado_rival_tendido_atacar_ia), state())) change(false);  // este, sin sorteo
        g.cycles(4);
        if (wants) {
            const std::uint32_t seen = action();
            const bool past_first = seen >= accion_luchador::embestida_adelante, rushes = past_first && seen <= accion_luchador::carrera;
            g.cycles(rushes ? 10 : past_first ? 9 : 6);
            if (rushes && wins(g, co_await draw(self, 0x0033C818u), brake)) change(false);
        }
        g.cycles(4);
        if (wants) {
            const bool untouchable = !clean::less_or_equal(c, g.read_float(target + luchador::tiempo_invulnerable), clean::kZero);
            clean::leave_in_f0(c, clean::kZero);
            g.cycles(6);
            if (untouchable && wins(g, co_await draw(self, 0x0033C8A0u), brake)) change(false);
        }
        g.cycles(4);
        if (wants) {
            const bool locked = g.read8(target + luchador::tecnicas_bloqueadas) != 0u;
            g.cycles(3);
            if (locked || matches(g, g.read16(reg(c, gp) - gp_::valor_accion_rival_bba_atacar_ia), action())) {
                const Float chance = g.read_float(brake);  // aca se lee antes de pedir el numero
                g.cycles(locked ? 1 : 2);
                const std::uint64_t drawn = co_await draw(self, 0x0033C9F8u);
                g.cycles(2);
                const Float unit = random_unit(g, drawn), half = g.mul(kHalf, chance);
                clean::leave_in_v1(c, 0x4F800000u);
                clean::leave_in_f0(c, half);
                g.cycles(11);
                if (clean::less(c, unit, half)) change(false);
            }
        }
    }

    g.cycles(3);
    if (!wants) {
        g.cycles(2);
        const std::uint32_t own_action = g.read16(co_await self.fighter(0x0033CA6Cu) + luchador::accion);
        if (matches(g, g.read16(reg(c, gp) - gp_::valor_accion_propia_atacar_ia), own_action) && wins(g, co_await draw(self, 0x0033CA84u), react)) {
            wants = true;
            g.cycles(2);
        }
    }
    co_await g.loop(0x0033C94Cu);
    g.cycles(10);
    co_return wants ? 1u : 0u;
}

}  // namespace

// ---- Envoltorios cortos ----

namespace {

// Lo que anota la maquina para el ataque que viene y no tiene nombre en ia_luchador (alla +178 es ataque_elegido y +180, en otra clase, el nivel).
constexpr std::uint32_t kPlannedCounter = 180u;  // u16; 0: hay que elegirlo

// try_revive_step(a0 = control) -> v0 = si revivio (un byte): el paso que solo intenta revivir a su luchador.
template <std::uint32_t Back>
Task try_revive_step(Guest &g) {
    g.cycles(4);
    const std::uint64_t revived = co_await g.invoke(fn::ai_control_try_revive_0033B190, Back);
    g.cycles(4);
    co_return decided(revived);
}
constexpr auto try_revive_step_00339A40 = try_revive_step<0x00339A50u>;
constexpr auto try_revive_step_00339BD0 = try_revive_step<0x00339BE0u>;
constexpr auto try_revive_step_0033A100 = try_revive_step<0x0033A110u>;
constexpr auto try_revive_step_0033A1D0 = try_revive_step<0x0033A1E0u>;

// Llama a un metodo virtual de a0 con los mismos argumentos y devuelve lo que devuelve: la tabla esta en a0 + Table y el metodo en tabla + Method.
template <std::uint32_t Table, std::uint32_t Method, std::uint32_t Back>
Task forward_to_method(Guest &g) {
    const std::uint32_t method = g.read32(g.read32(g.arg(0) + Table) + Method);
    g.cycles(6);
    const std::uint64_t result = co_await g.invoke(method, Back);
    g.cycles(3);
    co_return result;
}
constexpr auto call_method_12_00339330 = forward_to_method<0u, 12u, 0x00339348u>;
constexpr auto call_method_16_00339430 = forward_to_method<0u, 16u, 0x00339448u>;
constexpr auto call_method_84_0033A490 = forward_to_method<56u, 84u, 0x0033A4A8u>;

// set_fighter_byte_16960(a0 = control), en 0x00339A60: prende el byte +16960 de su luchador y contesta 1. Para que sirve ese byte no se sabe.
Task set_fighter_byte_16960(Guest &g) {
    constexpr std::uint32_t kByte = 16960u;
    g.cycles(4);
    const std::uint64_t fighter = co_await g.invoke(fn::control_get_fighter_002B15F0, 0x00339A70u);
    g.write8(u32(fighter) + kByte, 1u);
    clean::leave_in_v1(*g.c, 1u);
    g.cycles(6);
    co_return 1u;
}

// notify_revive_step(a0 = control) -> v0 = si revivio (un byte). Si este cuadro todavia no decidio, antes le pregunta a su luchador si puede cortar la tecnica, y no usa la respuesta.
template <std::uint32_t Start>
Task notify_revive_step(Guest &g) {
    const Machine self{g, g.arg(0)};
    const bool already_decided = g.read8(self.field(ia_luchador::ya_decidio)) != 0u;
    g.cycles(6);
    if (!already_decided) {
        g.cycles(2);
        const std::uint64_t fighter = co_await self.fighter(Start + 0x38u);
        g.cycles(2);
        co_await g.invoke(fn::fighter_can_cancel_technique_00296EF0, Start + 0x40u, fighter);
        g.cycles(2);
        co_await g.loop(Start + 0x1Cu);
    } else {
        g.cycles(1);
    }
    g.cycles(5);
    const std::uint64_t revived = co_await self.ask(fn::ai_control_try_revive_0033B190, Start + 0x50u);
    g.cycles(2);
    co_await g.loop(Start + 0x28u);
    g.cycles(5);
    co_return decided(revived);
}
constexpr auto notify_revive_step_00339E60 = notify_revive_step<0x00339E60u>;
constexpr auto notify_revive_step_00339ED0 = notify_revive_step<0x00339ED0u>;
constexpr auto notify_revive_step_00339F40 = notify_revive_step<0x00339F40u>;
constexpr auto notify_revive_step_00339FB0 = notify_revive_step<0x00339FB0u>;
constexpr auto notify_revive_step_0033A020 = notify_revive_step<0x0033A020u>;

// choose_counter_180(a0 = control): olvida el ataque elegido y, si el numero de +180 es 0, elige uno: con un personaje del menu, el suyo (el de base, si es una variante)
// mas kFirstOwn; con los demas, uno al azar entre kFirstAny y kFirstAny + kAny - 1. La segunda (Shift 4: su codigo esta 4 bytes corrido) ademas pone en 0 la espera de decision.
template <std::uint32_t Start, std::uint32_t Shift>
Task choose_counter_180(Guest &g) {
    constexpr std::uint32_t kNoAttack = 0xFFFFu, kFirstOwn = 19u, kFirstAny = 43u, kAny = 26u;
    constexpr std::uint32_t kBack = Start + Shift;
    Cpu &c = *g.c;
    const Machine self{g, g.arg(0)};
    if constexpr (Shift != 0u) g.write32(self.field(ia_luchador::espera_decision), 0u);
    g.write16(self.field(ia_luchador::ataque_elegido), kNoAttack);
    const std::uint32_t planned = g.read16(self.field(kPlannedCounter));
    g.cycles(Shift != 0u ? 9 : 8);
    if (planned != 0u) {
        clean::leave_in_v1(c, planned);
        g.cycles(5);
        co_return c.r[v0].d[0];
    }
    g.cycles(2);
    const std::uint32_t group = fighter_group(g, co_await self.fighter(kBack + 0x30u));
    if (group == kPlayable) co_await g.loop(kBack + 0x58u);
    g.cycles(3);
    std::uint32_t counter = 0u;
    if (group == kPlayable) {
        g.cycles(2);
        const std::uint64_t fighter = co_await self.fighter(kBack + 0x6Cu);
        g.cycles(2);
        const std::uint64_t base = co_await g.invoke(fn::map_variant_character_id_to_base_001D8740, kBack + 0x74u, g.read16(fighter + luchador::id_personaje));
        counter = u16(base) + kFirstOwn;
        g.cycles(4);
    } else {
        g.cycles(2);
        counter = remainder(c, co_await self.random(kBack + 0x8Cu), kAny) + kFirstAny;
        g.cycles(6);
    }
    g.write16(self.field(kPlannedCounter), counter);
    clean::leave_in_v1(c, counter);
    co_await g.loop(kBack + 0x20u);
    g.cycles(5);
    co_return c.r[v0].d[0];
}
constexpr auto choose_counter_180_0033AC30 = choose_counter_180<0x0033AC30u, 0u>;
constexpr auto choose_counter_180_00339360 = choose_counter_180<0x00339360u, 4u>;

// construct_control_tables(a0 = control) -> v0 = a0, en 0x0033EFC0: el constructor del control de la maquina. Cada clase de la que hereda pone sus cinco tablas virtuales, una arriba de la otra: quedan
// las de la ultima. Que son las del medio no se sabe.
Task construct_control_tables(Guest &g) {
    struct Write { std::uint32_t field, value; };
    static constexpr Write kInherited[] = {
        {116u, 0x004CD850u}, {80u, 0x004CD740u}, {ia_luchador::peligro, 0u}, {ia_luchador::ocasion, 0u}, {56u, 0x004CD950u}, {20u, 0x004CD958u}, {36u, 0x004CD964u},
        {116u, 0x004CDA34u}, {56u, 0x004CD860u}, {20u, 0x004CD868u}, {36u, 0x004CD874u}, {116u, 0x004CD944u}};
    static constexpr Write kOwn[] = {{56u, 0x004CD760u}, {20u, 0x004CD768u}, {36u, 0x004CD774u}, {116u, 0x004CD844u}};
    const Machine self{g, g.arg(0)};
    g.cycles(5);
    co_await g.invoke(fn::control_construct_for_orders_002B19B0, 0x0033EFD4u);
    for (const Write &one : kInherited) g.write32(self.field(one.field), one.value);
    g.write32(self.field(ia_luchador::dificultad), 0u);
    for (const std::uint32_t half : {ia_luchador::nivel, 188u, 190u, 192u}) g.write16(self.field(half), 0u);
    for (const Write &one : kOwn) g.write32(self.field(one.field), one.value);
    clean::leave_in_v1(*g.c, 0x004CD844u);
    g.cycles(54);
    co_return self.argument;
}

}  // namespace
