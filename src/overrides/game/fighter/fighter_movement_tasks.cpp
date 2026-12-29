// fighter: quieto, caminar, la embestida, la frenada y el empuje de un golpe, en C++ comun (etapa 4). Lo incluye overrides.cpp.
//
// Cada accion tiene su entrada (fighter_enter_*) y su paso por cuadro (fighter_update_*): quieto (0x100), caminar (0x101), correr libre (0x102), los pasos
// alrededor del rival (0x103 a 0x106), la embestida (0x107 a 0x10A), la carrera (0x10B), la frenada (0x10C) y la caminata de la maquina (0x113). Cual pide el jugador lo decide el control (fighter_control_tasks.cpp).
// Las que no pueden ser corrutinas (entrar a quieto y a la embestida, la carrera, correr libre y los pasos cuadro por cuadro, y aplicar la velocidad) estan en
// fighter_movement_clean.cpp.
// Las de quieto, caminar, correr y embestir no ponen una velocidad: solo eligen la accion y el movimiento. Todo indica que lo que se avanza sale de los datos del movimiento (la
// animacion); falta confirmarlo en pantalla. Las excepciones son
// fighter_move_by_status_speed_scale_002936B0, que empuja con las velocidades de un guion, y las del empuje de un golpe, al final.
// Como leer estas funciones: el comienzo de fighter_damage_tasks.cpp.

namespace {

using clean::kEffectSlow10, clean::kEffectSlow11, clean::kEffectSlow15;

// Mezcla con el movimiento anterior, en cuadros.
constexpr Float kIdleBlend{f32(4.0f)};
constexpr std::uint32_t kMotionIdle = 0u;

// Que tiempo del registro de la pelea se suma: el que paso sin cubrirse y el que paso sin retroceder.
constexpr std::uint32_t kTimeUnguarded = 0u, kTimeNotRetreating = 0u;

// ---- Quieto ----

// Apoya los dos pies al empezar una accion.
void plant_feet(Guest &g, std::uint32_t fighter) {
    for (const std::uint32_t foot : {luchador::apoyo_a, luchador::apoyo_b, luchador::apoyo_a_marca, luchador::apoyo_b_marca}) g.write8(fighter + foot, 1u);
}

// El metodo del modelo que cambia su opacidad: (modelo, direccion del decimal). Los personajes con id 29 en adelante se desvanecen al perder.
std::uint32_t opacity_method(const Guest &g, std::uint32_t fighter) {
    constexpr std::uint32_t kSetOpacity = 212u;
    return g.read32(g.read32(fighter + luchador::tabla_virtual_base_2) + kSetOpacity);
}

// fighter_update_idle_0100_0029DC70(a0 = luchador): un cuadro quieto. Suma tiempo al registro de la pelea, cae si no tiene suelo y, cuando termina el movimiento
// con el que llego, pone el de reposo.
// MOD-HOOK: mientras esta quieto: lo unico que corta la accion aca es fighter_enter_bba_0800_00292B50. Caminar, cubrirse y atacar los pide el control.
// MOD-HOOK: movimiento de reposo: kMotionIdle, con kBlend cuadros de mezcla. Un gesto por estar mucho tiempo quieto va ahi (luchador::tiempo_accion).
Task fighter_update_idle_0100_0029DC70(Guest &g) {
    constexpr Float kBlend{f32(8.0f)};
    // Los dos tiempos del registro que suma, y sus puntos de retorno del original.
    struct Timer {
        std::uint32_t add, which, after_effect_11, after_effect_10, scaled, after_effect_15, added;
    };
    static constexpr Timer kTimers[] = {
        {fn::combat_stats_accumulate_side_float_003B5050, kTimeUnguarded, 0x0029DCA8u, 0x0029DDDCu, 0x0029DCBCu, 0x0029DCC8u, 0x0029DCECu},
        {fn::add_to_timer_60_or_64_003B4FB0, kTimeNotRetreating, 0x0029DD00u, 0x0029DE00u, 0x0029DD14u, 0x0029DD20u, 0x0029DD44u}};
    Cpu &c = *g.c;
    const std::uint64_t fighter_argument = g.arg(0);
    const std::uint32_t fighter = u32(fighter_argument), status = fighter + luchador::estado;

    g.cycles(7);
    const bool big_bang = co_await g.invoke(fn::fighter_enter_bba_0800_00292B50, 0x0029DC8Cu, fighter_argument) != 0u;
    g.cycles(2);
    if (big_bang) {
        g.cycles(6);
        co_return c.r[v0].d[0];
    }

    for (const Timer &timer : kTimers) {
        // Tiempo del cuadro: el efecto 11 le gana al 10, y el 15 se suma a cualquiera de los dos.
        Float step = g.read_float(fighter + luchador::dt);
        g.cycles(5);
        const bool slow_11 = co_await g.invoke(fn::fighter_status_has_effect_002B3C50, timer.after_effect_11, status, kEffectSlow11) != 0u;
        g.cycles(2);
        if (slow_11) {
            step = g.mul(step, g.read_float(dato::escala_tiempo_efecto_11));
            g.cycles(3);
        } else {
            g.cycles(3);
            const bool slow_10 = co_await g.invoke(fn::fighter_status_has_effect_002B3C50, timer.after_effect_10, status, kEffectSlow10) != 0u;
            g.cycles(2);
            if (slow_10) {
                step = g.mul(step, g.read_float(dato::escala_tiempo_efecto_10));
                g.cycles(4);
            }
            co_await g.loop(timer.scaled);
        }
        g.cycles(3);
        const bool slow_15 = co_await g.invoke(fn::fighter_status_has_effect_002B3C50, timer.after_effect_15, status, kEffectSlow15) != 0u;
        g.cycles(2);
        if (slow_15) {
            step = g.mul(step, g.read_float(dato::escala_tiempo_efecto_15));
            g.cycles(3);
        }
        g.cycles(4);
        co_await g.invoke(timer.add, timer.added, fighter + luchador::registro_combate, timer.which, step);
    }

    // Busca el lugar del rival en su equipo y no usa la respuesta.
    const std::uint32_t rival = g.read32(fighter + luchador::rival);
    g.cycles(3);
    if (rival != 0u) {
        g.cycles(2);
        const std::uint64_t team = co_await g.invoke(fn::get_word_at_88_002B0C20, 0x0029DD58u, fighter_argument);
        g.cycles(3);
        co_await g.invoke(fn::team_find_fighter_slot_0028A4C0, 0x0029DD64u, team, rival);
    }

    const clean::Footing footing = clean::check_footing(c, fighter);
    if (footing.may_switch) co_await g.loop(0x0029DD8Cu);
    g.cycles(3);
    std::uint32_t motion;
    if (footing.grounded) {
        motion = g.read16(fighter + luchador::id_movimiento_actual);
        g.cycles(1);
    } else {
        g.cycles(2);
        co_await g.invoke(fn::fighter_enter_fall_010D_0029BA40, 0x0029DE30u, fighter_argument);
        g.cycles(2);
        motion = g.read16(fighter + luchador::id_movimiento_actual);
        co_await g.loop(0x0029DD9Cu);
    }

    g.cycles(2);
    bool finished = false;
    if (motion != kMotionIdle) {
        finished = g.read8(fighter + luchador::animacion_terminada) != 0u;
        g.cycles(3);
    }
    clean::leave_in_v1(c, finished ? 1u : 0u);
    g.cycles(finished ? 6 : 1);
    if (finished) {
        co_await g.invoke(fn::fighter_play_motion_002A6AA0, 0x0029DDC8u, fighter_argument, kMotionIdle, 1, kBlend);
        g.cycles(2);
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// fighter_reset_idle_set_flags_0029E380(a0 = luchador): lo deja quieto y listo para pelear: sin golpes pendientes, apoyado y visible.
// MOD-HOOK: como empieza parado un luchador cada ronda: despues de fighter_enter_idle_0100_0029DE50 se puede poner otro movimiento.
Task fighter_reset_idle_set_flags_0029E380(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t fighter_argument = g.arg(0);
    const std::uint32_t fighter = u32(fighter_argument), model = fighter + luchador::modelo;

    g.cycles(6);
    co_await g.invoke(fn::fighter_reset_14_record_slots_0028DBD0, 0x0029E398u, model);
    g.cycles(5);
    co_await g.invoke(fn::fighter_enter_idle_0100_0029DE50, 0x0029E3ACu, fighter_argument, 0, kIdleBlend);

    g.cycles(4);
    const std::uint32_t group = clean::character_group(c, g.read16(fighter + luchador::id_personaje));
    if (group == 0u) co_await g.loop(0x0029E3D4u);
    g.cycles(5);
    if (group != 0u) {
        const std::uint32_t set_opacity = opacity_method(g, fighter);
        g.cycles(5);
        co_await g.invoke(set_opacity, 0x0029E41Cu, model, reg(c, gp) - gp_::opacidad_completa);
        g.cycles(2);
        co_await g.loop(0x0029E3ECu);
    } else {
        g.cycles(1);
    }
    plant_feet(g, fighter);
    clean::leave_in_v1(c, 1u);
    g.cycles(9);
    co_return c.r[v0].d[0];
}

// fighter_set_capped_value_enter_idle_002A6870(a0 = luchador, f12 = vida): como la anterior, y ademas le pone esa vida (200 como mucho), los factores de danio en
// 1 y ninguna bandera de guion.
// MOD-HOOK: con cuanta vida arranca: f12. kMaxLife es el tope, y esta en el codigo, no en los datos. Los factores de danio de un modo facil o dificil van
// MOD-HOOK: aca (estado_luchador::factor_danio_infligido y factor_danio_recibido).
Task fighter_set_capped_value_enter_idle_002A6870(Guest &g) {
    constexpr Float kMaxLife{f32(200.0f)};
    Cpu &c = *g.c;
    const std::uint64_t fighter_argument = g.arg(0);
    const std::uint32_t fighter = u32(fighter_argument), status = fighter + luchador::estado, model = fighter + luchador::modelo;

    const Float life{c.f[12]};
    const bool capped = !clean::less_or_equal(c, life, kMaxLife);
    g.write_float(status + estado_luchador::vida, capped ? kMaxLife : life);
    g.write_float(status + estado_luchador::factor_danio_infligido, clean::kOne);
    g.write_float(status + estado_luchador::factor_danio_recibido, clean::kOne);
    g.cycles(capped ? 15 : 14);
    co_await g.invoke(fn::fighter_reset_14_record_slots_0028DBD0, 0x002A68ACu, model, capped ? kMaxLife : life);  // no usa la vida: es lo que queda en f12
    g.cycles(5);
    co_await g.invoke(fn::fighter_enter_idle_0100_0029DE50, 0x002A68C0u, fighter_argument, 0, kIdleBlend);

    g.cycles(4);
    const std::uint32_t group = clean::character_group(c, g.read16(fighter + luchador::id_personaje));
    if (group == 0u) co_await g.loop(0x002A68E8u);
    g.cycles(5);
    if (group != 0u) {
        const std::uint32_t set_opacity = opacity_method(g, fighter);
        g.cycles(5);
        co_await g.invoke(set_opacity, 0x002A6934u, model, reg(c, gp) - gp_::opacidad_completa);
        g.cycles(2);
        co_await g.loop(0x002A6900u);
    } else {
        g.cycles(1);
    }
    plant_feet(g, fighter);
    clean::leave_in_v1(c, 1u);
    g.write16(fighter + luchador::banderas_guion, 0u);
    g.cycles(10);
    co_return c.r[v0].d[0];
}

// ---- Caminar ----

constexpr std::uint32_t kMotionWalk = 10u;
constexpr Float kMoveBlend{f32(3.0f)};  // mezcla al empezar a caminar o a correr

// fighter_enter_walk_0101_0029DBF0(a0 = luchador): empieza a caminar (accion 0x101). Si ya camina, no hace nada.
// MOD-HOOK: como camina: el movimiento es kMotionWalk y la mezcla, kMoveBlend. No hay una velocidad de caminata en estas funciones; ver
// MOD-HOOK: fighter_update_walk_0101_0029DA40.
Task fighter_enter_walk_0101_0029DBF0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t fighter_argument = g.arg(0);
    const std::uint32_t fighter = u32(fighter_argument);

    const std::uint32_t action = g.read16(fighter + luchador::accion);
    const bool walking = action == g.read16(reg(c, gp) - gp_::valor_accion_caminar);
    clean::leave_in_v1(c, action);
    g.cycles(7);
    if (!walking) {
        clean::reset_time_scale(fighter);
        g.cycles(11);
        co_await g.invoke(fn::fighter_set_action_0029E440, 0x0029DC40u, fighter_argument, estado_accion::desplazamiento, accion_luchador::caminar, 0);
        g.cycles(6);
        co_await g.invoke(fn::fighter_play_motion_002A6AA0, 0x0029DC58u, fighter_argument, kMotionWalk, 1, kMoveBlend);
        g.write16(fighter + luchador::golpes_seguidos, 0u);
        g.cycles(2);
        co_await g.loop(0x0029DC0Cu);
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// fighter_update_walk_0101_0029DA40(a0 = luchador): un cuadro caminando. Con el reloj de la pelea en cero se queda quieto; sin suelo, cae.
// MOD-HOOK: velocidad de caminata: clean::reset_time_scale deja luchador::escala_tiempo en 1 en cada cuadro. Es el tiempo propio del luchador: con otro valor
// MOD-HOOK: despues de esa llamada todo lo suyo corre mas rapido o mas lento, la caminata incluida.
// MOD-HOOK: que corta la caminata: el fin del reloj y fighter_enter_bba_0800_00292B50. Lo demas lo pide el control (player_control_free_move_002B3260).
Task fighter_update_walk_0101_0029DA40(Guest &g) {
    constexpr Float kBlendTimeUp{f32(3.0f)};
    Cpu &c = *g.c;
    const std::uint64_t fighter_argument = g.arg(0);
    const std::uint32_t fighter = u32(fighter_argument), status = fighter + luchador::estado;

    g.write8(fighter + clean::kByte16990, 0u);
    clean::reset_time_scale(fighter);
    const std::uint32_t match_hud = g.read32(clean::current_combat(c) + combate::hud);
    g.cycles(18);
    bool time_up = false;
    if (match_hud != 0u) {
        const std::uint32_t clock = g.read32(match_hud + hud::reloj);
        g.cycles(3);
        if (clock != 0u) {
            g.cycles(2);
            time_up = co_await g.invoke(fn::hud_clock_expired_001C6D00, 0x0029DA9Cu, clock) != 0u;
            g.cycles(time_up ? 3 : 2);
        }
    }
    g.cycles(2);
    if (time_up) {
        g.cycles(5);
        co_await g.invoke(fn::fighter_enter_idle_0100_0029DE50, 0x0029DAD4u, fighter_argument, 0, kBlendTimeUp);
        g.cycles(2);
        co_await g.loop(0x0029DAB0u);
        g.cycles(10);
        co_return c.r[v0].d[0];
    }

    g.cycles(4);
    const bool big_bang = co_await g.invoke(fn::fighter_enter_bba_0800_00292B50, 0x0029DAE4u, fighter_argument) != 0u;
    g.cycles(2);
    if (big_bang) {
        g.cycles(7);
        co_return c.r[v0].d[0];
    }

    // Tiempo del cuadro: el efecto 11 le gana al 10, y el 15 se suma a cualquiera de los dos.
    Float step = g.read_float(fighter + luchador::dt);
    g.cycles(5);
    const bool slow_11 = co_await g.invoke(fn::fighter_status_has_effect_002B3C50, 0x0029DB00u, status, kEffectSlow11) != 0u;
    g.cycles(2);
    if (slow_11) {
        step = g.mul(step, g.read_float(dato::escala_tiempo_efecto_11));
        g.cycles(3);
    } else {
        g.cycles(3);
        const bool slow_10 = co_await g.invoke(fn::fighter_status_has_effect_002B3C50, 0x0029DB90u, status, kEffectSlow10) != 0u;
        g.cycles(2);
        if (slow_10) {
            step = g.mul(step, g.read_float(dato::escala_tiempo_efecto_10));
            g.cycles(4);
        }
        co_await g.loop(0x0029DB14u);
    }
    g.cycles(3);
    const bool slow_15 = co_await g.invoke(fn::fighter_status_has_effect_002B3C50, 0x0029DB20u, status, kEffectSlow15) != 0u;
    g.cycles(2);
    if (slow_15) {
        step = g.mul(step, g.read_float(dato::escala_tiempo_efecto_15));
        g.cycles(3);
    }
    g.cycles(4);
    co_await g.invoke(fn::combat_stats_accumulate_side_float_003B5050, 0x0029DB44u, fighter + luchador::registro_combate, kTimeUnguarded, step);

    g.write8(fighter + luchador::bandera_pistas_movimiento, 0u);
    g.cycles(1);
    const clean::Footing footing = clean::check_footing(c, fighter);
    if (footing.may_switch) co_await g.loop(0x0029DB70u);
    g.cycles(3);
    if (!footing.grounded) {
        g.cycles(2);
        co_await g.invoke(fn::fighter_enter_fall_010D_0029BA40, 0x0029DBC0u, fighter_argument);
        g.cycles(2);
        co_await g.loop(0x0029DB7Cu);
    }
    g.cycles(9);
    co_return c.r[v0].d[0];
}

// ---- La caminata de la maquina ----

// fighter_enter_ai_walk_0113_0029CFF0(a0 = luchador): la maquina empieza a caminar hacia el rival (accion 0x113). Solo desde quieto, cubierto o en movimiento.
// MOD-HOOK: desde que estados puede caminar la maquina: can_walk. El movimiento es el mismo que el del jugador (kMotionWalk).
Task fighter_enter_ai_walk_0113_0029CFF0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t fighter_argument = g.arg(0);
    const std::uint32_t fighter = u32(fighter_argument);

    const std::uint32_t state = g.read16(fighter + luchador::estado_accion);
    const bool moving = state == estado_accion::desplazamiento, guarding = state == estado_accion::guardia;
    const bool can_walk = moving || guarding || state == estado_accion::neutral;
    g.cycles(moving ? 11 : guarding ? 14 : can_walk ? 16 : 17);
    if (!can_walk) {
        clean::leave_in_v1(c, estado_accion::guardia);
        g.cycles(5);
        co_return c.r[v0].d[0];
    }

    clean::reset_time_scale(fighter);
    g.cycles(12);
    co_await g.invoke(fn::fighter_set_action_0029E440, 0x0029D070u, fighter_argument, estado_accion::desplazamiento, accion_luchador::caminar_maquina, 0);
    g.cycles(6);
    co_await g.invoke(fn::fighter_play_motion_002A6AA0, 0x0029D088u, fighter_argument, kMotionWalk, 1, kMoveBlend);
    g.write8(fighter + luchador::bandera_pistas_movimiento, 0u);
    g.write16(fighter + luchador::golpes_seguidos, 0u);
    g.cycles(3);
    co_await g.loop(0x0029D038u);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// fighter_update_ai_walk_0113_0029CEF0(a0 = luchador): un cuadro de la caminata de la maquina: mira al rival y, pasado kMinimumTime, vuelve a quieto para
// que la maquina decida otra vez.
// MOD-HOOK: cuanto camina la maquina de una vez: kMinimumTime (10 cuadros), fijo en el codigo. La mezcla con quieto es dato::caminar_maquina_mezcla_reposo (8).
Task fighter_update_ai_walk_0113_0029CEF0(Guest &g) {
    constexpr Float kMinimumTime{f32(10.0f)};
    Cpu &c = *g.c;
    const std::uint64_t fighter_argument = g.arg(0);
    const std::uint32_t fighter = u32(fighter_argument);

    g.cycles(5);
    const bool big_bang = co_await g.invoke(fn::fighter_enter_bba_0800_00292B50, 0x0029CF04u, fighter_argument) != 0u;
    g.cycles(2);
    if (big_bang) {
        g.cycles(4);
        co_return c.r[v0].d[0];
    }

    g.cycles(4);
    co_await g.invoke(fn::fighter_turn_to_rival_usual_angle_0029F3F0, 0x0029CF1Cu, fighter_argument, clean::kOne);  // gira hacia el rival
    const clean::Footing footing = clean::check_footing(c, fighter);
    if (footing.may_switch) co_await g.loop(0x0029CF44u);
    g.cycles(3);
    if (!footing.grounded) {
        g.cycles(2);
        co_await g.invoke(fn::fighter_enter_fall_010D_0029BA40, 0x0029CFD0u, fighter_argument);
        g.cycles(2);
        co_await g.loop(0x0029CFB0u);
        g.cycles(5);
        co_return c.r[v0].d[0];
    }

    const bool walking = clean::less_or_equal(c, g.read_float(fighter + luchador::tiempo_accion), kMinimumTime);
    clean::leave_in_v1(c, word(kMinimumTime.bits));
    clean::leave_in_f0(c, kMinimumTime);
    g.cycles(7);
    if (!walking) {
        g.cycles(10);
        co_await g.invoke(fn::fighter_enter_idle_0100_0029DE50, 0x0029CFB0u, fighter_argument, 0,
                          Guest::from_int(g.read16(dato::caminar_maquina_mezcla_reposo)));
        g.cycles(1);
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// ---- Correr libre ----

constexpr std::uint32_t kMotionFreeRun = 90u;

// fighter_enter_free_run_0102_0029D9A0(a0 = luchador): empieza a correr libre (accion 0x102). Si ya corre, no hace nada.
// MOD-HOOK: como corre: el movimiento es kMotionFreeRun y la mezcla, kMoveBlend. Tampoco hay una velocidad aca; ver fighter_update_free_run_0102_0029D6E0.
Task fighter_enter_free_run_0102_0029D9A0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t fighter_argument = g.arg(0);
    const std::uint32_t fighter = u32(fighter_argument);

    const std::uint32_t action = g.read16(fighter + luchador::accion);
    const bool running = action == g.read16(reg(c, gp) - gp_::valor_accion_correr_libre);
    clean::leave_in_v1(c, action);
    g.cycles(7);
    if (!running) {
        clean::reset_time_scale(fighter);
        g.cycles(11);
        co_await g.invoke(fn::fighter_set_action_0029E440, 0x0029D9F0u, fighter_argument, estado_accion::desplazamiento, accion_luchador::correr_libre, 0);
        g.cycles(6);
        co_await g.invoke(fn::fighter_play_motion_002A6AA0, 0x0029DA08u, fighter_argument, kMotionFreeRun, 1, kMoveBlend);
        plant_feet(g, fighter);
        for (const std::uint32_t mark : {luchador::apoyo_a_marca, luchador::apoyo_b_marca}) g.write8(fighter + mark, 0u);
        g.write16(fighter + luchador::golpes_seguidos, 0u);
        clean::leave_in_v1(c, 1u);
        g.cycles(9);
        co_await g.loop(0x0029D9BCu);
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// ---- Empuje de un guion ----

// fighter_move_by_status_speed_scale_002936B0(a0 = luchador): un cuadro del empuje que pidio un guion: avanza hacia donde mira y sube o baja con velocidades
// propias, que no son vel_x, vel_y ni vel_z.
// MOD-HOOK: velocidad de avance por guion: luchador::velocidad_avance_guion x tiempo del cuadro. La vertical (velocidad_vertical_guion) cambia con
// MOD-HOOK: aceleracion_vertical_guion.
// MOD-HOOK: escala por estado: los efectos 10, 11 y 15 frenan el tiempo del cuadro (dato::escala_tiempo_efecto_*: 0,9, 0,8 y 0,5). Las mismas escalas las usan la
// MOD-HOOK: caida, la gravedad y las ventanas de guardia justa: para frenar solo el avance, multiplicar `ahead`.
Task fighter_move_by_status_speed_scale_002936B0(Guest &g) {
    constexpr Float kHalf{f32(0.5f)};
    // En la pila: hacia donde mira (la matriz del nodo sin la posicion) y su copia, y el avance antes y despues de girarlo.
    constexpr std::uint32_t kRotation = 64u, kForward = 128u, kTurned = 144u, kOffset = 160u, kRotationCopy = 176u;
    Cpu &c = *g.c;
    const std::uint32_t fighter = u32(g.arg(0)), status = fighter + luchador::estado;

    // Tiempo del cuadro: el efecto 11 le gana al 10, y el 15 se suma a cualquiera de los dos.
    Float step = g.read_float(fighter + luchador::dt);
    g.cycles(10);
    const bool slow_11 = co_await g.invoke(fn::fighter_status_has_effect_002B3C50, 0x002936D8u, status, kEffectSlow11) != 0u;
    g.cycles(2);
    if (slow_11) {
        step = g.mul(step, g.read_float(dato::escala_tiempo_efecto_11));
        g.cycles(3);
    } else {
        g.cycles(3);
        const bool slow_10 = co_await g.invoke(fn::fighter_status_has_effect_002B3C50, 0x002937F8u, status, kEffectSlow10) != 0u;
        g.cycles(2);
        if (slow_10) {
            step = g.mul(step, g.read_float(dato::escala_tiempo_efecto_10));
            g.cycles(4);
        }
        co_await g.loop(0x002936ECu);
    }
    g.cycles(3);
    const bool slow_15 = co_await g.invoke(fn::fighter_status_has_effect_002B3C50, 0x002936F8u, status, kEffectSlow15) != 0u;
    g.cycles(2);
    if (slow_15) {
        step = g.mul(step, g.read_float(dato::escala_tiempo_efecto_15));
        g.cycles(3);
    }

    // Hacia donde mira.
    const std::uint32_t node = g.read32(fighter + luchador::puntero_nodo), position = node + 48u;
    const std::uint32_t frame = reg(c, sp);
    g.cycles(4);
    co_await g.invoke(fn::mat4_copy_00137CA0, 0x0029371Cu, frame + kRotation, node);
    g.cycles(2);
    const std::uint64_t translation = co_await g.invoke(fn::get_address_at_offset_48_00145530, 0x00293724u, frame + kRotation);
    g.cycles(2);
    co_await g.invoke(fn::vec4_set_origin_00145500, 0x0029372Cu, translation);
    g.cycles(3);
    co_await g.invoke(fn::mat4_copy_00137CA0, 0x00293738u, frame + kRotationCopy, frame + kRotation);

    const Float ahead = g.mul(step, g.read_float(fighter + luchador::velocidad_avance_guion));
    clean::store_origin(frame + kForward);
    g.write_float(frame + kForward + 8u, ahead);
    g.cycles(11);
    co_await g.invoke(fn::vec4_transform_mat4_003239D0, 0x00293764u, frame + kTurned, frame + kForward, frame + kRotationCopy);
    g.copy128(frame + kTurned, frame + kOffset, v1);
    clean::move_by(c, position, frame + kOffset);

    // Arriba y abajo (Y crece hacia abajo): la aceleracion entra con la mitad del paso.
    const std::uint32_t vertical_speed = fighter + luchador::velocidad_vertical_guion;
    const Float half_step = g.mul(kHalf, step);
    g.write_float(position + 4u, g.mul_add(g.read_float(position + 4u), step, g.read_float(vertical_speed)));
    const Float next_speed = g.mul_add(g.read_float(vertical_speed), half_step, g.read_float(fighter + luchador::aceleracion_vertical_guion));
    g.write_float(vertical_speed, next_speed);
    clean::leave_in_f0(c, next_speed);
    g.cycles(40);
    co_return c.r[v0].d[0];
}

// ---- La embestida, cuadro por cuadro ----

// fighter_play_motion_002A6AA0(a0 = luchador, a1 = movimiento, a2 = 1 si se repite, f12 = cuadros de mezcla con el anterior): empieza un movimiento. Si es un ataque (accion 0x200), ademas
// lo hace girar hacia el rival.
// MOD-HOOK: aca pasan todos los movimientos de un luchador, con su numero en a1: para cambiar uno por otro sin tocar cada accion.
Task fighter_play_motion_002A6AA0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t fighter = g.arg(0);
    g.cycles(6);
    co_await g.invoke(fn::model_start_motion_with_blend_tracks_00155F30, 0x002A6AB8u, u32(fighter) + luchador::modelo, g.arg(1), g.arg(2), Float{c.f[12]});
    g.write8(fighter + clean::kMotionByte, 1u);
    g.write8(fighter + clean::kByte1761, 0u);
    const bool attacks = g.read16(fighter + luchador::accion) == accion_luchador::ataque;
    clean::leave_in_v1(c, accion_luchador::ataque);
    g.cycles(7);
    if (attacks) {
        g.cycles(4);
        co_await g.invoke(fn::fighter_turn_to_rival_usual_angle_0029F3F0, 0x002A6AECu, fighter, clean::kOne);
        g.cycles(2);
        co_await g.loop(0x002A6AD4u);
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// fighter_turn_to_free_rival_002A5FC0(a0 = luchador): mientras embiste hacia adelante o ataca (0x200 y los BBA), gira hacia el rival, pero solo si el rival esta en pelea y no esta corriendo ni desplazandose: a quien se
// le escapa de costado no lo sigue. Tampoco gira si ya se lo midio quieto (luchador::medir_si_esta_quieto) o si el rival esta contra la pared.
// MOD-HOOK: que la embestida persiga siempre al rival: sacar kMovingActions. Que tan rapido gira: kTurnShare.
Task fighter_turn_to_free_rival_002A5FC0(Guest &g) {
    constexpr std::uint32_t kOutStates[] = {estado_accion::aparte, estado_accion::levantandose, estado_accion::lanzado, estado_accion::tendido};
    constexpr std::uint32_t kMovingActions[] = {accion_luchador::carrera, accion_luchador::embestida_lateral_arriba, accion_luchador::embestida_lateral_abajo, accion_luchador::paso_lateral_arriba,
                                                 accion_luchador::paso_lateral_abajo, accion_luchador::correr_libre, accion_luchador::caminar};
    constexpr Float kTurnShare{f32(0.5f)};
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t fighter = u32(self);
    // El valor queda en v1, como en el original.
    const auto flag = [&](std::uint32_t field, int cycles) {
        const std::uint32_t value = g.read8(fighter + field);
        clean::leave_in_v1(c, value);
        g.cycles(cycles);
        return value != 0u;
    };
    const auto is_any = [&](std::uint32_t value, const auto &list) {
        g.cycles(1);
        for (const std::uint32_t candidate : list) {
            clean::leave_in_v1(c, candidate);
            g.cycles(3);
            if (value == candidate) return true;
        }
        return false;
    };
    if (!flag(luchador::medir_si_esta_quieto, 6) && !flag(luchador::rival_contra_la_pared, 3)) {
        const std::uint32_t rival = g.read32(fighter + luchador::rival);
        g.cycles(3);
        if (rival != 0u) {
            g.cycles(2);
            const std::uint64_t present = co_await g.invoke(fn::return_self_if_field_84_zero_002B0C30, 0x002A5FF8u, rival);
            g.cycles(2);
            if (present != 0u && !is_any(g.read16(u32(present) + luchador::estado_accion), kOutStates) && !is_any(g.read16(u32(present) + luchador::accion), kMovingActions)) {
                g.cycles(7);
                co_await g.invoke(fn::fighter_turn_to_rival_0029F410, 0x002A60A8u, self, clean::kOne, kTurnShare);
            }
        }
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// fighter_update_dash_0029C340(a0 = luchador): un cuadro de una embestida (0x107 a 0x10A) o de la frenada (0x10C). Las de costado miran al rival todo el tiempo; la de
// adelante lo sigue segun lo que el rival haga; la de atras no gira. Cerca del final del movimiento, vuelve a quieto.
// MOD-HOOK: cuanto dura la embestida: lo que dure su movimiento, menos kFramesLeft (8 cuadros). Para cortarla antes, preguntar aca por luchador::tiempo_accion.
// MOD-HOOK: que la embestida doble hacia el rival: fighter_turn_to_free_rival_002A5FC0 en la de adelante, y el giro completo (kOne) en las de costado.
Task fighter_update_dash_0029C340(Guest &g) {
    constexpr Float kFramesLeft{f32(8.0f)}, kIdleBlendAfterDash{f32(4.0f)};
    // A que embestida se vuelve si la bandera de fin de carrera esta puesta: su entrada, el punto de retorno y lo que gasta la comparacion, antes y despues.
    struct Again {
        std::uint32_t action, enter, back;
        int before, after;
    };
    static constexpr Again kAgain[] = {
        {accion_luchador::embestida_lateral_abajo, fn::fighter_enter_dash_side_down_0109_0029C5E0, 0x0029C53Cu, 4, 0},
        {accion_luchador::embestida_lateral_arriba, fn::fighter_enter_dash_side_up_010A_0029C820, 0x0029C52Cu, 3, 2},
        {accion_luchador::embestida_atras, fn::fighter_enter_dash_back_0108_0029CA60, 0x0029C51Cu, 3, 2},
        {accion_luchador::embestida_adelante, fn::fighter_enter_dash_forward_0107_0029CCA0, 0x0029C50Cu, 3, 2},
    };
    Cpu &c = *g.c;
    const std::uint64_t fighter_argument = g.arg(0);
    const std::uint32_t fighter = u32(fighter_argument);

    const std::uint32_t action = g.read16(fighter + luchador::accion);
    const bool side_up = action == g.read16(reg(c, gp) - gp_::valor_accion_embestida_lateral_arriba);
    const bool side_down = !side_up && action == g.read16(reg(c, gp) - gp_::valor_accion_embestida_lateral_abajo);
    g.cycles(side_up ? 7 : 10);
    Float action_time;
    if (side_up || side_down) {
        g.cycles(4);
        co_await g.invoke(fn::fighter_turn_to_rival_usual_angle_0029F3F0, 0x0029C554u, fighter_argument, clean::kOne);  // gira hacia el rival
        g.cycles(2);
        action_time = g.read_float(fighter + luchador::tiempo_accion);
        co_await g.loop(0x0029C380u);
    } else {
        const bool forward = action == g.read16(reg(c, gp) - gp_::valor_accion_embestida_adelante);
        g.cycles(3);
        if (forward) {
            g.cycles(2);
            co_await g.invoke(fn::fighter_turn_to_free_rival_002A5FC0, 0x0029C37Cu, fighter_argument);
        }
        action_time = g.read_float(fighter + luchador::tiempo_accion);
        g.cycles(1);
    }

    if (!clean::before_guard_allowed(c, action_time)) {
        g.cycles(2);
        g.write8(fighter + luchador::bandera_pistas_movimiento, 0u);
        co_await g.loop(0x0029C438u);
    }

    // Si al movimiento le quedan pocos cuadros, ya se mezcla con el de reposo.
    g.cycles(11);
    const bool ending = co_await g.invoke(fn::fighter_blend_out_near_end_0029DFB0, 0x0029C480u, fighter_argument, kFramesLeft,
                                          Guest::from_int(g.read16(dato::embestida_mezcla_reposo))) != 0u;
    g.cycles(2);
    if (!ending) {
        // Cuando ya podria embestir otra vez, se olvidan las pistas del movimiento.
        g.cycles(2);
        const bool may_dash = co_await g.invoke(fn::fighter_may_dash_again_0029CE40, 0x0029C5A8u, fighter_argument) != 0u;
        g.cycles(2);
        if (may_dash) {
            const bool has_tracks = g.read8(fighter + luchador::bandera_pistas_movimiento) != 0u;
            clean::leave_in_v1(c, has_tracks ? 1u : 0u);
            g.cycles(3);
            if (has_tracks) {
                g.cycles(2);
                co_await g.invoke(fn::clear_twelve_slot_table_0028F6B0, 0x0029C5C4u, fighter + luchador::pistas_movimiento);
                g.cycles(2);
                g.write8(fighter + luchador::bandera_pistas_movimiento, 0u);
                co_await g.loop(0x0029C53Cu);
                g.cycles(1);
            }
        }
        g.cycles(4);
        co_return c.r[v0].d[0];
    }

    const clean::Footing footing = clean::check_footing(c, fighter);
    if (footing.may_switch) co_await g.loop(0x0029C4B0u);
    g.cycles(3);
    if (!footing.grounded) {
        g.cycles(2);
        co_await g.invoke(fn::fighter_enter_fall_010D_0029BA40, 0x0029C57Cu, fighter_argument);
        g.cycles(2);
        co_await g.loop(0x0029C53Cu);
    } else {
        const bool braking = g.read8(fighter + luchador::bandera_fin_carrera) != 0u;
        g.cycles(3);
        if (!braking) {
            g.cycles(5);
            co_await g.invoke(fn::fighter_enter_idle_0100_0029DE50, 0x0029C598u, fighter_argument, 0, kIdleBlendAfterDash);
            g.cycles(2);
            co_await g.loop(0x0029C53Cu);
        } else {
            // La bandera solo la pone la frenada (0x10C), que no esta en la lista: queda en la misma accion. Repetir la embestida no pasa nunca en el juego.
            const std::uint32_t current = g.read16(fighter + luchador::accion);
            const Again *again = nullptr;
            for (const Again &dash : kAgain) {
                g.cycles(dash.before);
                if (current == dash.action) {
                    again = &dash;
                    break;
                }
            }
            clean::leave_in_v1(c, again != nullptr ? again->action : accion_luchador::embestida_adelante);
            g.cycles(2);
            if (again != nullptr) {
                co_await g.invoke(again->enter, again->back, fighter_argument);
                g.cycles(again->after);
            }
        }
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// ---- La frenada ----

// fighter_enter_run_stop_010C_0029BAF0(a0 = luchador): deja de correr: frena (accion 0x10C) si la carrera ya paso el minimo. Los ids 29 en adelante no tienen frenada y
// pasan directo a quieto.
// MOD-HOOK: cuanto hay que correr para poder frenar: dato::carrera_tiempo_minimo_frenada (4 cuadros). Antes de eso, la carrera sigue.
// MOD-HOOK: cuanto patina al frenar: aca no hay una velocidad ni una distancia; el movimiento es kMotionBrake, sin mezcla (0), y lo que avanza parece salir de esa
// MOD-HOOK: animacion. Cuanto dura lo decide fighter_update_dash_0029C340, que tambien atiende la frenada.
Task fighter_enter_run_stop_010C_0029BAF0(Guest &g) {
    constexpr std::uint32_t kMotionRun = 51u, kMotionBrake = 52u, kBrakeSound = 46u;
    Cpu &c = *g.c;
    const std::uint64_t fighter_argument = g.arg(0);
    const std::uint32_t fighter = u32(fighter_argument);

    g.cycles(8);
    const std::uint32_t group = clean::character_group(c, g.read16(fighter + luchador::id_personaje));
    if (group == 0u) co_await g.loop(0x0029BB28u);
    g.cycles(3);
    if (group != 0u) {
        clean::leave_in_v1(c, group);
        g.cycles(10);
        co_await g.invoke(fn::fighter_enter_idle_0100_0029DE50, 0x0029BC14u, fighter_argument, 0, Guest::from_int(g.read16(dato::carrera_mezcla_reposo)));
        g.cycles(2);
        co_await g.loop(0x0029BBC0u);
        g.cycles(5);
        co_return c.r[v0].d[0];
    }

    // Solo desde la carrera, con su movimiento y pasado el tiempo minimo.
    const bool running = g.read16(fighter + luchador::accion) == accion_luchador::carrera;
    clean::leave_in_v1(c, accion_luchador::carrera);
    g.cycles(4);
    if (!running) {
        g.cycles(4);
        co_return c.r[v0].d[0];
    }
    const bool run_motion = g.read16(fighter + luchador::id_movimiento_actual) == kMotionRun;
    clean::leave_in_v1(c, kMotionRun);
    g.cycles(4);
    if (!run_motion) {
        g.cycles(4);
        co_return c.r[v0].d[0];
    }
    const Float minimum = g.read_float(dato::carrera_tiempo_minimo_frenada);
    const bool too_soon = clean::less_or_equal(c, g.read_float(fighter + luchador::tiempo_accion), minimum);
    clean::leave_in_v1(c, 0x00470000u);  // la mitad alta de esa direccion
    clean::leave_in_f0(c, minimum);
    g.cycles(6);
    if (too_soon) {
        g.cycles(4);
        co_return c.r[v0].d[0];
    }

    g.cycles(2);
    co_await g.invoke(fn::clear_twelve_slot_table_0028F6B0, 0x0029BB74u, fighter + luchador::pistas_movimiento);
    g.cycles(7);
    co_await g.invoke(fn::fighter_set_action_0029E440, 0x0029BB90u, fighter_argument, estado_accion::desplazamiento, accion_luchador::frenada, 0);
    g.cycles(6);
    g.write8(fighter + luchador::bandera_pistas_movimiento, 0u);
    co_await g.invoke(fn::fighter_play_motion_002A6AA0, 0x0029BBA8u, fighter_argument, kMotionBrake, 0, clean::kZero);
    g.cycles(4);
    co_await g.invoke(fn::fighter_play_common_sound_002A74B0, 0x0029BBB8u, fighter_argument, kBrakeSound, 0);
    g.write8(fighter + luchador::bandera_fin_carrera, 1u);
    clean::leave_in_v1(c, 1u);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// ---- El empuje de un golpe ----
//
// La velocidad de un empuje la trae el ataque (velocidad_horizontal y velocidad_subida); los factores de aca salen de los datos. La direccion la pone
// fighter_velocity_rotate_toward_rival_002A61C0 (fighter_movement_clean.cpp).

// Multiplica la velocidad de los costados por `factor` y deja en f0 la de z.
void scale_horizontal(Guest &g, std::uint32_t fighter, Float factor) {
    for (const std::uint32_t axis : {luchador::vel_x, luchador::vel_z}) {
        const Float scaled = g.mul(g.read_float(fighter + axis), factor);
        g.write_float(fighter + axis, scaled);
        clean::leave_in_f0(*g.c, scaled);
    }
}

// update_velocity_002A60C0(a0 = luchador): la velocidad con la que sale despedido: la de los costados y la vertical (la de caida menos la de subida). Despues suma a la
// de caida lo que va a restar el proximo lanzamiento. Lo que baja en cada cuadro no se calcula aca (dato::gravedad_de_caida, en los lanzamientos).
// MOD-HOOK: altura y distancia de un lanzamiento: luchador::velocidad_subida y velocidad_horizontal, que las trae el ataque. Para escalarlas en todos, multiplicarlas aca.
// MOD-HOOK: limite de los golpes en el aire: cada lanzamiento seguido sube dato::caida_extra_por_lanzamiento (0,15) menos, si el ataque conserva la caida
// MOD-HOOK: (estado_luchador::ataque_conserva_caida). En 0, todos suben igual.
// MOD-HOOK: con luchador::frenar_empuje, el empuje de los costados vale dato::factor_frenar_empuje (0,36) una sola vez.
Task update_velocity_002A60C0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t fighter_argument = g.arg(0);
    const std::uint32_t fighter = u32(fighter_argument);

    g.cycles(5);
    co_await g.invoke(fn::fighter_velocity_rotate_toward_rival_002A61C0, 0x002A60D4u, fighter_argument);
    const Float upward = clean::negated(g.read_float(fighter + luchador::velocidad_subida));
    g.write_float(fighter + luchador::vel_y, g.add(upward, g.read_float(fighter + luchador::velocidad_caida)));
    const bool weaken = g.read8(fighter + luchador::frenar_empuje) != 0u;
    g.cycles(10);
    if (weaken) {
        g.write8(fighter + luchador::frenar_empuje, 0u);
        scale_horizontal(g, fighter, g.read_float(dato::factor_frenar_empuje));
        g.cycles(10);
        co_await g.loop(0x002A60FCu);
    }
    const Float falling = g.add(g.read_float(fighter + luchador::velocidad_caida), g.read_float(dato::caida_extra_por_lanzamiento));
    g.write_float(fighter + luchador::velocidad_caida, falling);
    clean::leave_in_f0(c, falling);
    clean::leave_in_v1(c, 0x00470000u);  // la mitad alta de esa direccion
    g.cycles(10);
    co_return c.r[v0].d[0];
}

// scale_horizontal_velocity_after_002A61C0(a0 = luchador): el empuje al bloquear un golpe: arma la velocidad de los costados y la deja en la mitad. Un empuje negativo
// cuenta como 0.
// MOD-HOOK: cuanto retrocede quien bloquea: dato::factor_velocidad_xz (0,5 de lo que trae el ataque). En 0 la guardia no se mueve.
Task scale_horizontal_velocity_after_002A61C0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t fighter_argument = g.arg(0);
    const std::uint32_t fighter = u32(fighter_argument);

    const bool negative = clean::less(c, g.read_float(fighter + luchador::velocidad_horizontal), clean::kZero);
    g.cycles(8);
    if (negative) {
        g.write_float(fighter + luchador::velocidad_horizontal, clean::kZero);
        g.cycles(2);
        co_await g.loop(0x002A6170u);
    }
    g.cycles(2);
    co_await g.invoke(fn::fighter_velocity_rotate_toward_rival_002A61C0, 0x002A6178u, fighter_argument);
    scale_horizontal(g, fighter, g.read_float(dato::factor_velocidad_xz));
    clean::leave_in_v1(c, 0x00470000u);  // la mitad alta de esa direccion
    g.cycles(13);
    co_return c.r[v0].d[0];
}

// ---- Caer ----

// fighter_update_fall_010D_0029B870(a0 = luchador): un cuadro cayendo. Busca el suelo hasta kSearchAbove por encima de los pies, por el tiempo del
// cuadro, y al tocarlo aterriza. No pone ninguna velocidad: la entrada la dejo en 0 y lo que baja no sale de aca.
// MOD-HOOK: que pasa mientras cae: aca, en cada cuadro. Una caida mas rapida se logra dandole luchador::vel_y en la entrada (positiva es hacia abajo).
Task fighter_update_fall_010D_0029B870(Guest &g) {
    constexpr Float kSearchAbove{f32(-10.0f)};
    Cpu &c = *g.c;
    const std::uint64_t fighter_argument = g.arg(0);
    const std::uint32_t fighter = u32(fighter_argument), status = fighter + luchador::estado;

    // Tiempo del cuadro: el efecto 11 le gana al 10, y el 15 se suma a cualquiera de los dos.
    Float step = g.read_float(fighter + luchador::dt);
    g.cycles(9);
    const bool slow_11 = co_await g.invoke(fn::fighter_status_has_effect_002B3C50, 0x0029B894u, status, kEffectSlow11) != 0u;
    g.cycles(2);
    if (slow_11) {
        step = g.mul(step, g.read_float(dato::escala_tiempo_efecto_11));
        g.cycles(3);
    } else {
        g.cycles(3);
        const bool slow_10 = co_await g.invoke(fn::fighter_status_has_effect_002B3C50, 0x0029B920u, status, kEffectSlow10) != 0u;
        g.cycles(2);
        if (slow_10) {
            step = g.mul(step, g.read_float(dato::escala_tiempo_efecto_10));
            g.cycles(4);
        }
        co_await g.loop(0x0029B8A8u);
    }
    g.cycles(3);
    const bool slow_15 = co_await g.invoke(fn::fighter_status_has_effect_002B3C50, 0x0029B8B4u, status, kEffectSlow15) != 0u;
    g.cycles(2);
    if (slow_15) {
        step = g.mul(step, g.read_float(dato::escala_tiempo_efecto_15));
        g.cycles(3);
    }

    const Float search_above = g.mul(kSearchAbove, step);
    g.write_float(fighter + luchador::ajuste_limite_inferior, search_above);
    clean::leave_in_f0(c, search_above);
    g.cycles(5);
    const clean::Footing footing = clean::check_footing(c, fighter);
    if (footing.may_switch) co_await g.loop(0x0029B904u);
    g.cycles(2);
    if (footing.grounded) {
        g.cycles(2);
        co_await g.invoke(fn::fighter_enter_landing_010E_0029B970, 0x0029B950u, fighter_argument);
        g.cycles(2);
        co_await g.loop(0x0029B90Cu);
    }
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// fighter_update_scripted_fall_0D01_002938F0(a0 = luchador): un cuadro de la caida que pide un guion (accion 0xD01): invulnerable hasta tocar el suelo, y ahi aterriza.
// La entrada es fighter_enter_scripted_fall_0D01_00293980.
Task fighter_update_scripted_fall_0D01_002938F0(Guest &g) {
    constexpr Float kInvulnerable{f32(10.0f)};  // cuadros; se renueva en cada uno
    Cpu &c = *g.c;
    const std::uint64_t fighter_argument = g.arg(0);
    const std::uint32_t fighter = u32(fighter_argument);

    const bool renew = clean::less(c, g.read_float(fighter + luchador::tiempo_invulnerable), kInvulnerable);
    clean::leave_in_f0(c, kInvulnerable);
    g.cycles(8);
    if (renew) {
        g.write_float(fighter + luchador::tiempo_invulnerable, kInvulnerable);
        g.cycles(2);
        co_await g.loop(0x00293910u);
    }
    const clean::Footing footing = clean::check_footing(c, fighter);
    if (footing.may_switch) co_await g.loop(0x00293938u);
    g.cycles(2);
    if (footing.grounded) {
        g.cycles(2);
        co_await g.invoke(fn::fighter_enter_landing_010E_0029B970, 0x00293968u, fighter_argument);
        g.cycles(2);
        co_await g.loop(0x00293940u);
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// fighter_play_motion_if_action_falling_002985C0(a0 = luchador, a1 = accion, a2 = movimiento): en un lanzamiento, cuando deja de subir y empieza a bajar
// (vel_y positiva es hacia abajo), cambia al movimiento de caida. Solo si sigue en esa accion y todavia no tiene ese movimiento.
// MOD-HOOK: cuando cambia de postura al bajar: la comparacion con vel_y, y dato::lanzamiento_mezcla_caida (8 cuadros de mezcla).
Task fighter_play_motion_if_action_falling_002985C0(Guest &g) {
    constexpr std::uint32_t kByte1064 = 1064u;  // del reproductor del movimiento; no se sabe quien lo lee
    Cpu &c = *g.c;
    const std::uint64_t fighter_argument = g.arg(0), motion_argument = g.arg(2);
    const std::uint32_t fighter = u32(fighter_argument), action = u16(g.arg(1)), motion = u16(motion_argument);

    const bool same_action = g.read16(fighter + luchador::accion) == action;
    clean::leave_in_v1(c, action);
    g.cycles(8);
    if (same_action) {
        const std::uint32_t current = g.read16(fighter + luchador::id_movimiento_actual);
        clean::leave_in_v1(c, current);
        g.cycles(4);
        if (current != motion) {
            const bool rising = clean::less(c, g.read_float(fighter + luchador::vel_y), clean::kZero);
            clean::leave_in_f0(c, clean::kZero);
            g.cycles(6);
            if (!rising) {
                const Float blend = Guest::from_int(g.read16(dato::lanzamiento_mezcla_caida));
                g.write8(fighter + kByte1064, 0u);
                g.cycles(11);
                co_await g.invoke(fn::fighter_play_motion_002A6AA0, 0x00298650u, fighter_argument, motion_argument, 0, blend);
                g.write8(fighter + clean::kMotionByte, 0u);
                g.write8(fighter + clean::kByte1761, 1u);
                g.write8(fighter + clean::kByte16984, 0u);
                clean::leave_in_v1(c, 1u);
                g.cycles(4);
            }
        }
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// ---- Las pistas del movimiento: lo que pasa en cada cuadro de una animacion ----

// Una animacion trae hasta once pistas de registros de 16 bytes en orden de cuadro. Cuando el reloj llega a un registro, casi siempre se lo entrega a un metodo del duenio de las
// pistas (un golpe, un sonido, un efecto...); unos pocos tipos los resuelve la funcion de abajo. Una pista puede abrir una "ventana": mientras dura, guarda hasta quince registros
// en casillas y dispara uno si el jugador hizo lo que ese registro pide.
namespace pista {
constexpr std::uint32_t registros = 0u;    // puntero (0: la animacion no usa esta pista)
constexpr std::uint32_t indice = 4u;       // std::uint16_t: el proximo registro
constexpr std::uint32_t ventana = 8u;      // std::uint8_t: 1 si esta abierta
constexpr std::uint32_t cumplidos = 10u;   // std::uint16_t: los pedidos que ya se cumplieron, un bit cada uno
constexpr std::uint32_t casillas = 12u;    // quince punteros a registros
constexpr std::uint32_t cerrar = 72u;      // std::uint8_t: 1 pide cerrar la ventana
constexpr std::uint32_t pendiente = 76u;   // un registro entero, para la proxima llamada (0xFFFF en el cuadro: ninguno)
}  // namespace pista
namespace registro {
constexpr std::uint32_t cuadro = 0u, tipo = 2u, codigo = 4u, cuadro_destino = 6u, dato_a = 8u, dato_b = 12u;  // cuatro std::uint16_t y dos palabras
}  // namespace registro
namespace tipo_registro {
constexpr std::uint32_t fin = 0u, corta = 1u, abre_ventana = 11u, cierra_ventana = 12u, guarda_en_casilla = 13u, entrega_y_corta = 21u, reinicia_a = 48u, reinicia_b = 50u, posterga_a = 86u,
                        posterga_b = 87u;
}  // namespace tipo_registro

// fighter_motion_events_coroutine_0028E7F0(a0 = las pistas, f12 = cuanto avanzo la animacion): adelanta el reloj y procesa las once pistas hasta donde llegue.
// MOD-HOOK: un tipo de registro propio: otra rama antes de "los demas", que avance el indice y no corte.
// MOD-HOOK: la velocidad con que pasan los sucesos: `elapsed`. No cambia la de la animacion.
// MOD-HOOK: que cualquier registro guardado se dispare en la ventana: `fires` en true.
Task fighter_motion_events_coroutine_0028E7F0(Guest &g) {
    constexpr std::uint32_t kTracks = 12u, kTrackBytes = 92u, kFirstTrack = 8u;  // la 0 no se usa
    constexpr std::uint32_t kStopped = 4u;                                       // del duenio, std::uint8_t: 1 si la animacion no vuelve a empezar
    constexpr std::uint32_t kMethod = 8u;                                        // (duenio, pista, registro, donde contestar)
    constexpr std::uint32_t kRecordBytes = 16u, kSlots = 15u, kSlotsPerTurn = 5u, kNone = 0xFFFFu;
    // Lo que va en la pila: el reloj, dos registros armados y sus respuestas.
    constexpr std::uint32_t kClock = 160u, kLastOffer = 176u, kFirstOffer = 192u, kLastAnswer = 216u, kFirstAnswer = 220u;
    constexpr Float kTwoTo31{0x4F000000u};
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const Float elapsed{c.f[12]};
    const std::uint32_t owner = u32(self), stack = reg(c, sp);
    const auto track_at = [&](std::uint32_t number) { return owner + kTrackBytes * number + kFirstTrack; };
    const auto method = [&] { return g.read32(g.read32(owner + eventos_movimiento_luchador::tabla_virtual) + kMethod); };
    const auto advance = [&](std::uint32_t track) { g.write16(track + pista::indice, g.read16(track + pista::indice) + 1u); };
    const auto close_window = [&](std::uint32_t track) {
        g.write8(track + pista::ventana, 0u);
        g.write16(track + pista::cumplidos, 0u);
    };
    // Las casillas se vacian de a cinco. Despues de cada tanda, menos la ultima, el juego puede cortar: por eso cada lugar tiene su propio bucle.
    const auto empty_five_slots = [&](std::uint32_t track, std::uint32_t slot) {
        for (std::uint32_t i = slot; i < slot + kSlotsPerTurn; ++i) g.write32(track + pista::casillas + 4u * i, 0u);
        g.cycles(12);
        return slot + kSlotsPerTurn < kSlots;
    };
    // Un registro que no viene de la animacion: le pregunta al duenio que pedidos se cumplieron.
    const auto prepare_offer = [&](std::uint32_t at, std::uint32_t answer) {
        g.write16(at + registro::cuadro, 0u);
        g.write16(at + registro::tipo, tipo_registro::abre_ventana);
        g.write16(at + registro::codigo, 0u);
        g.write16(at + registro::cuadro_destino, 0u);
        g.write32(at + registro::dato_a, 0u);
        g.write32(at + registro::dato_b, 0u);
        g.write32(answer, 0u);
        g.cycles(20);
    };
    const auto add_answer = [&](std::uint32_t track, std::uint32_t answer) {
        g.write16(track + pista::cumplidos, g.read16(track + pista::cumplidos) | g.read16(answer));
        g.cycles(5);
    };

    // El reloj solo corre si alguna pista ya entrego su primer registro.
    bool running = false;
    g.cycles(14);
    for (std::uint32_t number = 1u; number < kTracks; ++number) {
        const std::uint32_t track = track_at(number);
        g.cycles(13);
        if (g.read32(track + pista::registros) != 0u) {
            g.cycles(3);
            if (g.read16(track + pista::indice) != 0u) {
                running = true;
                g.cycles(2);
            }
        }
        g.cycles(5);
        if (number + 1u < kTracks) co_await g.loop(0x0028E828u);
    }
    g.write_float(owner, running ? g.add(g.read_float(owner), elapsed) : clean::kZero);
    g.cycles(running ? 6 : 3);

    // De decimal a entero sin signo, y de ahi a 16 bits.
    const Float exact = g.read_float(owner);
    const bool big = clean::less_or_equal(c, kTwoTo31, exact);
    const Float whole{fp::cvt_w_s(big ? g.sub(exact, kTwoTo31).bits : exact.bits)};
    clean::leave_in_f0(c, whole);
    g.write16(stack + kClock, whole.bits);
    const bool stopped = g.read8(owner + kStopped) != 0u;
    g.cycles(big ? 18 : 15);

    for (std::uint32_t number = 1u; number < kTracks; ++number) {
        const std::uint32_t track = track_at(number);
        g.cycles(12);

        // ---- Lo que quedo para esta llamada ----
        if (g.read16(track + pista::pendiente) != kNone) {
            g.cycles(7);
            co_await g.invoke(method(), 0x0028E9E4u, self, number, track + pista::pendiente, 0);
            g.write16(track + pista::pendiente, kNone);
            g.cycles(3);
            co_await g.loop(0x0028E928u);
        }
        const bool used = g.read32(track + pista::registros) != 0u;
        g.cycles(5);
        if (used) {
            // ---- La ventana: se cumplio el pedido de alguna casilla? ----
            bool open = g.read8(track + pista::ventana) != 0u;
            g.cycles(3);
            if (open) {
                prepare_offer(stack + kFirstOffer, stack + kFirstAnswer);
                const bool answered = co_await g.invoke(method(), 0x0028EA40u, self, number, stack + kFirstOffer, stack + kFirstAnswer) != 0u;
                g.cycles(2);
                if (answered) add_answer(track, stack + kFirstAnswer);
                co_await g.loop(0x0028E948u);
            }
            open = g.read8(track + pista::ventana) != 0u;
            g.cycles(3);
            if (open) {
                g.cycles(1);
                bool fired = false;
                for (std::uint32_t slot = 0u; slot < kSlots && !fired; ++slot) {
                    const std::uint32_t record = g.read32(track + pista::casillas + 4u * slot);
                    g.cycles(6);
                    if (record != 0u) {
                        g.cycles(7);
                        bool fires = co_await g.invoke(method(), 0x0028E98Cu, self, number, record, 0) != 0u;
                        g.cycles(2);
                        if (!fires) {
                            const std::uint32_t asked = g.read16(record + registro::codigo);
                            fires = g.read8(track + pista::ventana) != 0u;
                            g.cycles(7);
                            if (fires) {
                                fires = (g.read16(track + pista::cumplidos) & asked) != 0u;
                                g.cycles(4);
                            }
                            if (fires) g.cycles(2);
                        }
                        if (fires) {
                            // Salta al cuadro del registro, cierra la ventana y reinicia las otras pistas. Las que siguen ya usan el reloj nuevo.
                            const std::uint32_t frame = g.read16(record + registro::cuadro_destino);
                            g.write16(stack + kClock, frame);
                            g.cycles(11);
                            co_await g.invoke(fn::fighter_motion_set_frame_and_indices_0028F340, 0x0028EAA8u, self, 0, Guest::from_int(frame));
                            close_window(track);
                            g.cycles(4);
                            for (std::uint32_t i = 0u; i < kSlots; i += kSlotsPerTurn)
                                if (empty_five_slots(track, i)) co_await g.loop(0x0028EAB8u);
                            g.write8(track + pista::cerrar, 0u);
                            g.cycles(5);
                            co_await g.invoke(fn::motion_tracks_reset_others_matching_code_0028F450, 0x0028EAFCu, self, number, g.read16(record + registro::codigo));
                            g.cycles(2);
                            fired = true;
                        }
                    }
                    if (!fired) {
                        g.cycles(5);
                        if (slot + 1u < kSlots) co_await g.loop(0x0028E958u);
                    }
                }
                if (!fired) g.cycles(1);
            }
            const bool must_close = g.read8(track + pista::cerrar) != 0u;
            g.cycles(3);
            if (must_close) {
                close_window(track);
                g.cycles(5);
                for (std::uint32_t i = 0u; i < kSlots; i += kSlotsPerTurn)
                    if (empty_five_slots(track, i)) co_await g.loop(0x0028F060u);
                g.write8(track + pista::cerrar, 0u);
                g.cycles(2);
                co_await g.loop(0x0028EB30u);
            } else {
                g.cycles(1);
            }

            // ---- Los registros a los que ya llego el reloj ----
            const std::uint32_t clock = g.read16(stack + kClock);
            bool more = true;
            g.cycles(4);
            while (more) {
                const std::uint32_t record = g.read32(track + pista::registros) + kRecordBytes * g.read16(track + pista::indice);
                const std::uint32_t frame = g.read16(record + registro::cuadro);
                g.cycles(8);
                const bool reached = frame <= clock;
                const std::uint32_t kind = reached ? g.read16(record + registro::tipo) : 0u;
                g.cycles(reached ? 4 : 2);
                if (!reached) {
                    more = false;
                } else if (kind == tipo_registro::reinicia_a || kind == tipo_registro::reinicia_b) {
                    // Lo entrega, avanza y vacia todas las demas pistas. El original lo tiene escrito dos veces; solo cambian los puntos de retorno.
                    struct Backs { std::uint32_t method, slots, cleared, next; };
                    const Backs at = kind == tipo_registro::reinicia_b ? Backs{0x0028EF0Cu, 0x0028F138u, 0x0028EF40u, 0x0028EF30u} : Backs{0x0028EE9Cu, 0x0028F0C8u, 0x0028EED0u, 0x0028EEC0u};
                    g.cycles(kind == tipo_registro::reinicia_b ? 7 : 10);
                    more = co_await g.invoke(method(), at.method, self, number, record, 0) == 0u;
                    advance(track);
                    g.cycles(more ? 8 : 9);
                    for (std::uint32_t other = 1u; other < kTracks; ++other) {
                        g.cycles(3);
                        if (other != number) {
                            const std::uint32_t cleared = track_at(other);
                            g.write16(cleared + pista::indice, 0u);
                            close_window(cleared);
                            g.cycles(12);
                            for (std::uint32_t i = 0u; i < kSlots; i += kSlotsPerTurn)
                                if (empty_five_slots(cleared, i)) co_await g.loop(at.slots);
                            g.write8(cleared + pista::cerrar, 0u);
                            g.write16(cleared + pista::pendiente, kNone);
                            g.cycles(3);
                            co_await g.loop(at.cleared);
                        } else {
                            g.cycles(1);
                        }
                        g.cycles(5);
                        if (other + 1u < kTracks) co_await g.loop(at.next);
                    }
                    g.cycles(2);
                } else if (kind == tipo_registro::guarda_en_casilla) {
                    g.cycles(9);
                    co_await g.invoke(fn::motion_event_store_in_slot_for_kind_0028F1F0, 0x0028EE6Cu, track + pista::ventana, record);
                    advance(track);
                    g.cycles(4);
                } else if (kind == tipo_registro::cierra_ventana) {  // lo hace la proxima llamada
                    g.write8(track + pista::cerrar, 1u);
                    advance(track);
                    g.cycles(15);
                } else if (kind == tipo_registro::abre_ventana) {
                    close_window(track);
                    g.cycles(16);
                    for (std::uint32_t i = 0u; i < kSlots; i += kSlotsPerTurn)
                        if (empty_five_slots(track, i)) co_await g.loop(0x0028EE00u);
                    g.write8(track + pista::ventana, 1u);
                    advance(track);
                    g.cycles(6);
                } else if (kind == tipo_registro::entrega_y_corta) {  // no avanza: en la proxima llamada lo entrega otra vez
                    g.cycles(22);
                    co_await g.invoke(method(), 0x0028EDE4u, self, number, record, 0);
                    g.cycles(2);
                    more = false;
                } else if (kind == tipo_registro::fin || kind == tipo_registro::corta) {
                    g.cycles(kind == tipo_registro::fin ? 22 : 18);
                    // El fin de la animacion en el cuadro 0: si el duenio acepta, avanza y vacia las pistas cuyo primer registro sea un fin con otro codigo. Si no, vacia esta.
                    bool restarted = false;
                    if (kind == tipo_registro::fin && !stopped) {
                        g.cycles(2);
                        if (clock == 0u) {
                            g.cycles(7);
                            restarted = co_await g.invoke(method(), 0x0028EBFCu, self, number, record, 0) != 0u;
                            g.cycles(2);
                        }
                    }
                    if (restarted) {
                        advance(track);
                        const std::uint32_t code = g.read16(record + registro::codigo);
                        g.cycles(9);
                        for (std::uint32_t other = 1u; other < kTracks; ++other) {
                            g.cycles(3);
                            if (other != number) {
                                const std::uint32_t cleared = track_at(other), first = g.read32(cleared + pista::registros);
                                std::uint32_t other_code = 0u;
                                g.cycles(12);
                                if (first != 0u) {
                                    const std::uint32_t first_kind = g.read16(first + registro::tipo);
                                    if (first_kind == tipo_registro::fin) other_code = g.read16(first + registro::codigo);
                                    g.cycles(first_kind == tipo_registro::entrega_y_corta ? 3 : first_kind == tipo_registro::corta ? 5 : 9);
                                }
                                g.cycles(2);
                                if (other_code != 0u) {
                                    g.cycles(3);
                                    if (other_code != code) {
                                        g.write16(cleared + pista::indice, 0u);
                                        close_window(cleared);
                                        g.cycles(5);
                                        for (std::uint32_t i = 0u; i < kSlots; i += kSlotsPerTurn)
                                            if (empty_five_slots(cleared, i)) co_await g.loop(0x0028ECB8u);
                                        g.write8(cleared + pista::cerrar, 0u);
                                        g.write16(cleared + pista::pendiente, kNone);
                                        g.cycles(2);
                                    }
                                }
                            }
                            g.cycles(5);
                            if (other + 1u < kTracks) co_await g.loop(0x0028EC28u);
                        }
                        g.cycles(1);
                    }
                    if (kind == tipo_registro::fin) g.cycles(3);
                    if (!restarted) {
                        g.write16(track + pista::indice, 0u);
                        close_window(track);
                        g.cycles(kind == tipo_registro::fin ? 5 : 4);
                        for (std::uint32_t i = 0u; i < kSlots; i += kSlotsPerTurn)
                            if (empty_five_slots(track, i)) co_await g.loop(kind == tipo_registro::fin ? 0x0028ED28u : 0x0028ED80u);
                        g.write8(track + pista::cerrar, 0u);
                        g.write16(track + pista::pendiente, kNone);
                        g.cycles(5);
                        more = false;
                    }
                } else if (kind == tipo_registro::posterga_a || kind == tipo_registro::posterga_b) {
                    const std::uint32_t kept = track + pista::pendiente;
                    g.write16(kept + registro::cuadro, frame);
                    for (const std::uint32_t field : {registro::tipo, registro::codigo, registro::cuadro_destino}) g.write16(kept + field, g.read16(record + field));
                    g.write32(kept + registro::dato_a, g.read32(record + registro::dato_a));
                    const Float last = g.read_float(record + registro::dato_b);
                    clean::leave_in_f0(c, last);
                    g.write_float(kept + registro::dato_b, last);
                    advance(track);
                    g.cycles(42);
                    more = false;
                } else {
                    // Los demas: los resuelve el duenio.
                    g.cycles(33);
                    co_await g.invoke(method(), 0x0028F194u, self, number, record, 0);
                    advance(track);
                    g.cycles(4);
                    co_await g.loop(0x0028EFB0u);
                }
                g.cycles(2);
                if (more) co_await g.loop(0x0028EB40u);
            }

            // ---- La ventana quedo abierta: pregunta otra vez, para la proxima llamada ----
            open = g.read8(track + pista::ventana) != 0u;
            g.cycles(3);
            if (open) {
                prepare_offer(stack + kLastOffer, stack + kLastAnswer);
                const bool answered = co_await g.invoke(method(), 0x0028F014u, self, number, stack + kLastOffer, stack + kLastAnswer) != 0u;
                g.cycles(2);
                if (answered) add_answer(track, stack + kLastAnswer);
            }
        }
        g.cycles(5);
        if (number + 1u < kTracks) co_await g.loop(0x0028E8F8u);
    }
    clean::leave_in_v1(c, 0u);
    g.cycles(14);
    co_return c.r[v0].d[0];
}

// fighter_motion_set_frame_and_indices_0028F340(a0 = las pistas, a1 = si ademas dispara lo de ese cuadro, f12 = cuadro): salta a un cuadro de la animacion: cada pista empezada (menos la primera)
// sigue desde el primer registro de ahi en adelante. Lo que queda en el medio no se dispara.
Task fighter_motion_set_frame_and_indices_0028F340(Guest &g) {
    constexpr std::uint32_t kFirstTrack = 8u, kTrackBytes = 92u, kTracks = 12u, kRecordBytes = 16u;
    Cpu &c = *g.c;
    const std::uint64_t tracks = g.arg(0), fires = g.arg(1);
    const Float clock = clean::float_argument(c);
    const std::uint32_t whole = clean::to_whole(c, clock), frame = whole & 0xFFFFu;
    clean::leave_in_f0(c, Float{whole});

    g.cycles(3);
    for (std::uint32_t number = 1u;;) {
        const std::uint32_t track = u32(tracks) + kFirstTrack + kTrackBytes * number, records = g.read32(track + pista::registros);
        g.cycles(13);
        if (records != 0u) {
            g.cycles(3);
            if (g.read16(track + pista::indice) != 0u) {
                std::uint32_t next = 0u;
                g.cycles(2);
                for (;;) {
                    const bool passed = g.read16(records + kRecordBytes * next + registro::cuadro) < frame;
                    g.cycles(7);
                    if (!passed) break;
                    next = u16(next + 1u);
                    g.cycles(3);
                    co_await g.loop(0x0028F3D8u);
                }
                g.cycles(2);
                g.write16(track + pista::indice, next);
                co_await g.loop(0x0028F400u);
            }
        }
        ++number;
        g.cycles(5);
        if (number == kTracks) break;
        co_await g.loop(0x0028F390u);
    }
    clean::leave_in_v1(c, 0u);
    g.cycles(2);
    g.write_float(tracks, clock);
    if (fires != 0u) {
        g.cycles(3);
        co_await g.invoke(fn::fighter_motion_events_coroutine_0028E7F0, 0x0028F43Cu, tracks, clean::kZero);
        g.cycles(2);
        co_await g.loop(0x0028F41Cu);
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// ---- Volver al movimiento de reposo ----

// fighter_play_idle_motion_0029DF70(a0 = luchador, f12 = cuadros de mezcla): pone el movimiento de reposo, si no es el que ya tiene.
Task fighter_play_idle_motion_0029DF70(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t fighter_argument = g.arg(0);
    const Float blend{c.f[12]};
    const std::uint32_t motion = g.read16(u32(fighter_argument) + luchador::id_movimiento_actual);
    clean::leave_in_v1(c, motion);
    g.cycles(5);
    if (motion != kMotionIdle) {
        g.cycles(3);
        co_await g.invoke(fn::fighter_play_motion_002A6AA0, 0x0029DF98u, fighter_argument, kMotionIdle, 1, blend);
        g.cycles(2);
        co_await g.loop(0x0029DF84u);
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// fighter_blend_out_near_end_0029DFB0(a0 = luchador, f12 = cuadros que le tienen que quedar al movimiento, f13 = cuadros de mezcla): cuando al movimiento le queda eso o menos, pasa al de
// reposo y devuelve 1: la accion ya puede terminar.
Task fighter_blend_out_near_end_0029DFB0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t fighter_argument = g.arg(0);
    const Float frames_left{c.f[12]}, blend{c.f[13]};
    g.cycles(12);
    co_await g.invoke(fn::motion_get_remaining_frames_00152150, 0x0029DFE0u, u32(fighter_argument) + luchador::reproductor_movimiento);
    const bool near_end = clean::less_or_equal(c, Float{c.f[0]}, frames_left);
    g.cycles(3);
    if (near_end) {
        g.cycles(4);
        co_await g.invoke(fn::fighter_play_idle_motion_0029DF70, 0x0029E004u, fighter_argument, blend);
        g.cycles(2);
        co_await g.loop(0x0029DFECu);
    }
    g.cycles(9);
    co_return near_end ? 1u : 0u;
}

// ---- Los pasos ----

// `gp_action`: donde esta (restado a gp) la accion con la que compara; en el juego vale lo mismo que `action`. `back_*` y `turned`: los puntos de retorno del original.
struct Step {
    std::uint32_t gp_action, action, motion;
    std::uint32_t back_action, back_motion, back_turn, turned;
};
// Empieza a caminar hacia un lado mirando al rival (a0 = luchador). Si ya estaba dando ese paso no hace nada: por eso se puede pedir en todos los cuadros.
// MOD-HOOK: el movimiento de cada paso esta en la tabla de abajo; la velocidad sale del propio movimiento (fighter_update_motion_002A24B0).
template <Step kStep>
Task fighter_enter_step(Guest &g) {
    constexpr Float kBlend{f32(3.0f)};
    Cpu &c = *g.c;
    const std::uint64_t fighter_argument = g.arg(0);
    const std::uint32_t fighter = u32(fighter_argument), current = g.read16(fighter + luchador::accion);
    const bool already = g.read16(reg(c, gp) - kStep.gp_action) == current;
    clean::leave_in_v1(c, current);
    g.cycles(7);
    if (!already) {
        clean::reset_time_scale(fighter);
        g.cycles(11);
        co_await g.invoke(fn::fighter_set_action_0029E440, kStep.back_action, fighter_argument, estado_accion::desplazamiento, kStep.action, 0);
        g.cycles(6);
        co_await g.invoke(fn::fighter_play_motion_002A6AA0, kStep.back_motion, fighter_argument, kStep.motion, 1, kBlend);
        g.write8(fighter + luchador::bandera_pistas_movimiento, 0u);
        g.write8(fighter + luchador::apoyo_a, 1u);
        g.write8(fighter + luchador::apoyo_b, 1u);
        g.write8(fighter + luchador::apoyo_a_marca, 0u);
        g.write8(fighter + luchador::apoyo_b_marca, 0u);
        g.write16(fighter + luchador::golpes_seguidos, 0u);
        g.cycles(13);
        co_await g.invoke(fn::fighter_turn_to_rival_usual_angle_0029F3F0, kStep.back_turn, fighter_argument, clean::kOne);
        g.cycles(2);
        co_await g.loop(kStep.turned);
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}
constexpr auto fighter_enter_step_side_down_0105_0029D420 = fighter_enter_step<Step{30516u, accion_luchador::paso_lateral_abajo, 40u, 0x0029D470u, 0x0029D488u, 0x0029D4BCu, 0x0029D43Cu}>;
constexpr auto fighter_enter_step_side_up_0106_0029D4D0 = fighter_enter_step<Step{30520u, accion_luchador::paso_lateral_arriba, 30u, 0x0029D520u, 0x0029D538u, 0x0029D56Cu, 0x0029D4ECu}>;
constexpr auto fighter_enter_step_back_0104_0029D580 = fighter_enter_step<Step{30524u, accion_luchador::paso_atras, 20u, 0x0029D5D0u, 0x0029D5E8u, 0x0029D61Cu, 0x0029D59Cu}>;
constexpr auto fighter_enter_step_forward_0103_0029D630 = fighter_enter_step<Step{30528u, accion_luchador::paso_adelante, 10u, 0x0029D680u, 0x0029D698u, 0x0029D6CCu, 0x0029D64Cu}>;

// ---- Hacia donde mira ----

// El angulo hacia donde mira el luchador y el que recibe fighter_turn_angle_and_rebuild_matrix_0029F570 son objetos de dos palabras: el valor y su tabla virtual, con estos metodos.
constexpr std::uint32_t kAngleTable = 4u, kReadAngle = 8u, kWriteAngle = 12u;
std::uint32_t angle_method(const Guest &g, std::uint32_t angle, std::uint32_t slot) { return g.read32(g.read32(angle + kAngleTable) + slot); }

// fighter_turn_angle_and_rebuild_matrix_0029F570(a0 = luchador, a1 = angulo buscado, f12 = cuanto gira): con 1.0 o mas queda mirando ahi en este cuadro; con menos se acerca, hasta f12 x 0,3
// media vuelta por cuadro. Los efectos que frenan al luchador tambien frenan el giro. Despues rehace la matriz de su nodo.
// MOD-HOOK: que tan rapido gira: kTurnSpeed (0,3 media vuelta por cuadro), para todas las acciones que giran de a poco.
Task fighter_turn_angle_and_rebuild_matrix_0029F570(Guest &g) {
    constexpr Float kTurnSpeed{0x3F71463Bu}, kPi{0x40490FDBu}, kMinusPi{0xC0490FDBu}, kFullTurn{0x40C90FDBu};
    constexpr std::uint32_t kRotation = 80u, kTurned = 144u;  // en la pila
    Cpu &c = *g.c;
    const std::uint32_t stack = reg(c, sp), fighter = u32(g.arg(0)), angle = fighter + luchador::angulo_orientacion, status = fighter + luchador::estado;
    const std::uint64_t wanted = g.arg(1);
    const Float amount{c.f[12]};
    const bool gradual = clean::less(c, amount, clean::kOne);
    g.cycles(14);
    if (!gradual) {
        g.cycles(4);
        co_await g.invoke(angle_method(g, u32(wanted), kReadAngle), 0x0029F750u, wanted);
        g.cycles(5);
        co_await g.invoke(angle_method(g, angle, kWriteAngle), 0x0029F764u, angle, Float{c.f[0]});
        g.cycles(2);
        co_await g.loop(0x0029F65Cu);
    } else {
        // El tiempo de este cuadro, frenado: el efecto 11 le gana al 10, y el 15 se suma a cualquiera de los dos.
        Float step = g.read_float(fighter + luchador::dt);
        g.cycles(5);
        const bool slow_11 = co_await g.invoke(fn::fighter_status_has_effect_002B3C50, 0x0029F5BCu, status, kEffectSlow11) != 0u;
        g.cycles(2);
        if (slow_11) {
            step = g.mul(step, g.read_float(dato::escala_tiempo_efecto_11));
            g.cycles(3);
        } else {
            g.cycles(3);
            const bool slow_10 = co_await g.invoke(fn::fighter_status_has_effect_002B3C50, 0x0029F6D8u, status, kEffectSlow10) != 0u;
            g.cycles(2);
            if (slow_10) {
                step = g.mul(step, g.read_float(dato::escala_tiempo_efecto_10));
                g.cycles(4);
            }
            co_await g.loop(0x0029F5D0u);
        }
        g.cycles(3);
        const bool slow_15 = co_await g.invoke(fn::fighter_status_has_effect_002B3C50, 0x0029F5DCu, status, kEffectSlow15) != 0u;
        g.cycles(2);
        if (slow_15) {
            step = g.mul(step, g.read_float(dato::escala_tiempo_efecto_15));
            g.cycles(3);
        }

        g.cycles(8);
        co_await g.invoke(fn::math3d_step_angle_toward_with_limit_00148070, 0x0029F610u, g.read_float(angle), g.read_float(u32(wanted)), g.mul(g.mul(kTurnSpeed, amount), step));

        // Entre menos media vuelta y media vuelta.
        Float turned{c.f[0]};
        const bool past_half = !clean::less_or_equal(c, turned, kPi);
        g.cycles(7);
        if (past_half) {
            g.cycles(5);
            co_await g.invoke(fn::forward_to_fmodf_0011D2A0, 0x0029F704u, g.add(kPi, turned), kFullTurn);
            turned = g.sub(Float{c.f[0]}, kPi);
            g.cycles(5);
            co_await g.loop(0x0029F648u);
        } else {
            const bool before_half = clean::less(c, turned, kMinusPi);
            g.cycles(7);
            if (before_half) {
                g.cycles(5);
                co_await g.invoke(fn::forward_to_fmodf_0011D2A0, 0x0029F72Cu, g.sub(turned, kPi), kFullTurn);
                turned = g.add(kPi, Float{c.f[0]});
                g.cycles(5);
                co_await g.loop(0x0029F648u);
            }
        }
        g.cycles(5);
        co_await g.invoke(angle_method(g, angle, kWriteAngle), 0x0029F65Cu, angle, turned);
    }

    g.cycles(2);
    co_await g.invoke(fn::mat4_set_identity_cached_00137DB0, 0x0029F664u, stack + kRotation);
    g.cycles(3);
    const std::uint64_t rotation = co_await g.invoke(fn::mat4_pre_rotate_a_00137D00, 0x0029F670u, stack + kRotation, angle);
    g.cycles(3);
    co_await g.invoke(fn::mat4_copy_00137CA0, 0x0029F67Cu, stack + kTurned, rotation);
    const std::uint32_t node = g.read32(fighter + luchador::puntero_nodo);
    clean::copy_axes(c, stack + kTurned, node);
    clean::leave_in_v1(c, word(node));
    g.cycles(28);
    co_return c.r[v0].d[0];
}

// fighter_set_heading_to_0029F790(a0 = luchador, a1 = otro): el angulo del luchador pasa a ser el que va hacia el otro. No toca la matriz.
Task fighter_set_heading_to_0029F790(Guest &g) {
    constexpr std::uint32_t kAngle = 40u;  // en la pila
    Cpu &c = *g.c;
    const std::uint32_t fighter = u32(g.arg(0)), other = u32(g.arg(1)), angle = reg(c, sp) + kAngle, heading = fighter + luchador::angulo_orientacion;
    g.cycles(8);
    co_await g.invoke(fn::call_with_two_stack_vec4s_001453D0, 0x0029F7B0u, angle, g.read32(fighter + luchador::puntero_nodo), g.read32(other + luchador::puntero_nodo));
    g.cycles(5);
    co_await g.invoke(angle_method(g, angle, kReadAngle), 0x0029F7C4u, angle);
    g.cycles(5);
    co_await g.invoke(angle_method(g, heading, kWriteAngle), 0x0029F7D8u, heading, Float{c.f[0]});
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// ---- La pista de claves que acompania al movimiento ----

// fighter_follow_key_track_0029FBE0(a0 = luchador, f12 = cuadros que pasaron): si hay una pista en curso (luchador::peticion_sonido) y le quedan claves, la avanza y le da al modelo el registro
// de 768 bytes que corresponde a la clave actual. La cinematica del Big Bang Attack hace lo mismo con las suyas (combat_scene_tasks.cpp). No se probo que se ve con cada registro.
Task fighter_follow_key_track_0029FBE0(Guest &g) {
    constexpr std::uint32_t kTrack = 36u, kDone = 48u, kCount = 50u, kKey = 52u;   // de la pista
    constexpr std::uint32_t kRecords = 916u, kRecord = 952u;                       // del modelo: donde buscarlo y el elegido
    constexpr std::uint32_t kOddCharacter = 104u;                                  // el id que usa otra tabla de claves
    constexpr std::uint32_t kKeyAt = 46u;                                          // en la pila
    Cpu &c = *g.c;
    const std::uint32_t fighter = u32(g.arg(0)), model = fighter + luchador::modelo, stack = reg(c, sp);
    const auto track = [&] { return g.read32(fighter + luchador::peticion_sonido); };

    const std::uint32_t playing = track();
    clean::leave_in_v1(c, word(playing));
    g.cycles(6);
    if (playing != 0u) {
        const std::uint32_t done = g.read16(playing + kDone), count = g.read16(playing + kCount);
        clean::leave_in_v1(c, count);
        g.cycles(6);
        if (done < count) {
            g.cycles(2);
            co_await g.invoke(fn::animation_key_track_advance_0034B0B0, 0x0029FC18u, playing + kTrack);
            g.write16(stack + kKeyAt, g.read16(track() + kKey));
            const bool odd = g.read16(fighter + luchador::id_personaje) == kOddCharacter;
            g.cycles(9);
            const std::uint64_t record = co_await g.invoke(fn::find_keyed_record_with_fallback_0034B7B0, 0x0029FC3Cu, model + kRecords, stack + kKeyAt, odd ? 1u : 0u);
            g.write32(model + kRecord, u32(record));
            g.cycles(1);
        }
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// ---- Una clave de la pista de sucesos, como comando del guion ----

// La clave que hay que cumplir y el comando que se arma con ella en la pila. Las claves son lo que un movimiento trae anotado para un cuadro.
struct EventCommand {
    // De la clave: cinco decimales. El numero de comando y lo que lleva; en los efectos, los tres ultimos son el desplazamiento.
    static constexpr std::uint32_t kKeyNumber = 4u, kKeyFirst = 8u, kKeySecond = 12u, kKeyThird = 16u, kKeyFourth = 20u;
    // En la pila: el comando, y lo que recibe el control para contestar (nadie lo lee despues).
    static constexpr std::uint32_t kCommand = 48u, kReader = 76u;
    static constexpr std::uint32_t kCommandMethod = 400u;  // del luchador: fighter_run_script_command_00295710
    static constexpr std::uint32_t kTrackFighter = 4u, kTrackStart = 8u, kTrackNext = 12u, kTrackClock = 16u;  // de la pista: de quien es, donde empieza, por donde va y su reloj
    // Los comandos que se acomodan distinto y los campos del comando: los mismos de clean::ScriptCommand (fighter_command_clean.cpp), que etapa4_check.py no incluye al probar una corrutina.
    struct Script {
        static constexpr std::uint32_t kPlayMotion = 2u, kEffectAtFighter = 18u, kEffectAtBody = 19u, kTimeScale = 103u, kOpacity = 115u;
        static constexpr std::uint32_t kFirstEffectAtPoint = 24u, kFirstEffectLeftAtPoint = 60u, kLastEffectLeftAtPoint = 82u;
        static constexpr std::uint32_t kNumber = 2u, kFirst = 4u, kSecond = 6u, kThird = 8u, kFourth = 12u;
        static bool is_effect_at_point(std::uint32_t number, std::uint32_t first) { return number >= first && number <= first + 22u && number != first + 13u && number != first + 14u; }
    };

    Guest &g;
    std::uint32_t key;
    Cpu &c = *g.c;
    std::uint32_t command = c.r[sp].w[0] + kCommand;

    Float decimal(std::uint32_t field) const { return g.read_float(key + field); }
    std::uint32_t whole(std::uint32_t field) { return clean::to_u16_points(c, decimal(field)); }
    void write(std::uint32_t first, std::uint32_t second, Float third, Float fourth) {
        g.write16(command + Script::kFirst, first);
        g.write16(command + Script::kSecond, second);
        g.write_float(command + Script::kThird, third);
        g.write_float(command + Script::kFourth, fourth);
    }

    // Los comandos que crean un efecto: en el luchador, en su cuerpo o en uno de los puntos.
    static bool is_effect_at_point(std::uint32_t number) { return Script::is_effect_at_point(number, Script::kFirstEffectAtPoint) || Script::is_effect_at_point(number, Script::kFirstEffectLeftAtPoint); }
    static bool is_effect(std::uint32_t number) { return number == Script::kEffectAtFighter || number == Script::kEffectAtBody || is_effect_at_point(number); }
    // El original compara uno por uno: 19, 18 y despues los de los puntos, del ultimo al primero.
    static int comparisons_before(std::uint32_t number) {
        if (number == Script::kEffectAtBody) return 0;
        if (number == Script::kEffectAtFighter) return 1;
        const bool found = is_effect_at_point(number);
        int count = found ? 2 : 1;
        for (std::uint32_t other = Script::kLastEffectLeftAtPoint; other >= (found ? number + 1u : +Script::kFirstEffectAtPoint); --other) count += is_effect_at_point(other) ? 1 : 0;
        return count;
    }
};

// fighter_timeline_send_typed_event_packet_003BC180(a0 = pista de sucesos del luchador, a1 = clave): le hace cumplir al luchador el comando de guion que trae una clave de la pista: la clave son
// cinco decimales y el comando, un numero con dos enteros y dos decimales. Los efectos, la escala del tiempo y la opacidad los acomoda distinto. Si el comando era poner un movimiento
// (Script::kPlayMotion), la pista queda vacia: es la del movimiento que se corto.
// MOD-HOOK: cambiar o saltear lo que un movimiento dispara en un cuadro: `number` y los campos del comando, antes de la llamada.
Task fighter_timeline_send_typed_event_packet_003BC180(Guest &g) {
    using Event = EventCommand;
    using Script = EventCommand::Script;
    const std::uint32_t track = u32(g.arg(0));
    Event event{g, u32(g.arg(1))};
    const std::uint32_t command = event.command;

    // Lo comun a todos. Los numeros se leen en este orden, que decide las banderas de los decimales.
    const std::uint32_t second = event.whole(Event::kKeySecond), first = event.whole(Event::kKeyFirst), number = event.whole(Event::kKeyNumber);
    g.write16(command, 0u);
    g.write16(command + Script::kNumber, number);
    event.write(first, second, event.decimal(Event::kKeyThird), event.decimal(Event::kKeyFourth));
    g.cycles(22 + 3 * Event::comparisons_before(number));

    if (Event::is_effect(number)) {
        // El desplazamiento: el segundo de los tres va en el lugar del entero.
        event.write(first, fp::cvt_w_s(event.decimal(Event::kKeyThird).bits), event.decimal(Event::kKeySecond), event.decimal(Event::kKeyFourth));
        g.cycles(9);
        co_await g.loop(0x003BC4A8u);
    }
    g.cycles(4);
    if (number == Script::kTimeScale) {
        // De quien, y los dos decimales un lugar antes que en los demas.
        event.write(event.whole(Event::kKeyFirst), second, event.decimal(Event::kKeySecond), event.decimal(Event::kKeyThird));
        g.cycles(7);
    } else {
        g.cycles(3);
        if (number == Script::kOpacity) {
            g.write_float(command + Script::kThird, Guest::from_int(event.whole(Event::kKeyFirst)));  // en la clave es un entero
            g.cycles(9);
        } else {
            g.cycles(2);
        }
    }

    const std::uint32_t fighter = g.read32(track + Event::kTrackFighter);
    g.cycles(6);
    co_await g.invoke(g.read32(g.read32(fighter + luchador::tabla_virtual) + Event::kCommandMethod), 0x003BC5C4u, fighter, 0, command, event.command - Event::kCommand + Event::kReader);
    const bool changed_motion = g.read16(command + Script::kNumber) == Script::kPlayMotion;
    clean::leave_in_v1(*g.c, Script::kPlayMotion);
    g.cycles(4);
    if (changed_motion) {
        for (const std::uint32_t field : {Event::kTrackStart, Event::kTrackNext, Event::kTrackClock}) g.write32(track + field, 0u);
        g.cycles(4);
        co_await g.loop(0x003BC5D4u);
    }
    g.cycles(6);
    co_return g.c->r[v0].d[0];
}

}  // namespace
