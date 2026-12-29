// fighter: guardia y guardia justa, en C++ comun (etapa 4). Lo incluye overrides.cpp.
//
// La guardia justa: al cubrirse (fighter_enter_guard_010F_0029B740) se abre luchador::ventana_guardia_justa. Un golpe que llega mientras esta abierta
// no hace danio y pasa a la victima a la accion guardia_justa. pausa_guardia_justa evita abrir otra ventana enseguida. Los personajes con id 29 en
// adelante no la tienen. A quien llega cada golpe lo decide GuardContact (fighter_contact_clean.cpp).
// Las acciones: guardia (0x10F), golpe_en_guardia (0x110), guardia_justa (0x111) y guardia_rota (0x112). Cada una tiene su entrada (fighter_enter_*) y
// su paso por cuadro (fighter_update_*).
// Como leer estas funciones: el comienzo de fighter_damage_tasks.cpp.

namespace {

// Indices en estado_luchador::efectos que miran estas funciones.
constexpr std::uint32_t kEffectUnbreakableGuard = 1u;  // la guardia no se rompe
constexpr std::uint32_t kEffectAlwaysJustGuard = 2u;   // todo golpe es guardia justa
constexpr std::uint32_t kEffectNoGuard = 17u;         // no se puede cubrir

using clean::extend_invulnerable, clean::kByte16984, clean::kEffectSlow10, clean::kEffectSlow11, clean::kEffectSlow15, clean::kMotionByte;

// Alcanza para una guardia justa? (con el efecto 2 alcanza siempre y no se llega aca). Son dos preguntas y entre una y otra el juego puede cambiar de
// hilo, asi que cada una dice si hizo falta mirar el reloj, y `allowed` queda con la respuesta.
struct JustGuardCheck {
    Guest &g;
    std::uint32_t fighter;
    bool allowed = false;
    std::uint32_t state = 0u;  // luchador::estado_accion

    // Cubierto y con ventana_repetir_guardia abierta (la abre una guardia justa; en el disco dura 0, asi que nunca pasa).
    bool repeats() {
        state = g.read16(fighter + luchador::estado_accion);
        clean::leave_in_v1(*g.c, state);
        const bool guarding = state == g.read16(reg(*g.c, gp) - 30580u);
        if (guarding) allowed = running(luchador::estado + estado_luchador::ventana_repetir_guardia);
        g.cycles(!guarding ? 4 : allowed ? 12 : 10);
        return guarding;
    }
    // Cubierto o quieto y con ventana_guardia_justa abierta.
    bool in_window() {
        const bool ready = state == estado_accion::guardia || state == estado_accion::neutral;
        if (ready) allowed = running(luchador::ventana_guardia_justa);
        g.cycles((state == estado_accion::guardia ? 3 : ready ? 5 : 7) + (!ready ? 0 : allowed ? 8 : 6));
        return ready;
    }
    bool running(std::uint32_t timer) {
        clean::leave_in_f0(*g.c, clean::kZero);
        return !clean::less_or_equal(*g.c, g.read_float(fighter + timer), clean::kZero);
    }
};

// Pies apoyados y sin combo en contra: asi empieza el luchador las acciones de guardia.
void stand_firm(Guest &g, std::uint32_t fighter) {
    g.write8(fighter + kMotionByte, 0u);
    g.write16(fighter + luchador::golpes_seguidos, 0u);
    for (const std::uint32_t foot : {luchador::apoyo_a, luchador::apoyo_a_marca, luchador::apoyo_b, luchador::apoyo_b_marca}) g.write8(fighter + foot, 1u);
}

// Tiempo del luchador a velocidad normal: corta el freno o la aceleracion que tuviera.
void normal_speed(Guest &g, std::uint32_t fighter) {
    g.write32(fighter + luchador::duracion_escala_tiempo, 0u);
    g.write32(fighter + luchador::escala_tiempo_pedida, 0u);
    g.write8(fighter + luchador::escala_tiempo_aplicada, 0u);
    g.write_float(fighter + luchador::escala_tiempo, clean::kOne);
}

constexpr std::uint32_t kMotionGuard = 100u;  // movimiento de quien esta cubierto

// fighter_enter_guard_010F_0029B740(a0 = luchador, a1 = abrir la ventana de la guardia justa, a2 = empezar el movimiento): se cubre (accion 0x10F). No
// hace nada si ya esta cubierto o si el efecto 17 se lo impide.
// MOD-HOOK: entrada a la guardia: cuanto dura la ventana de la guardia justa (dato::guardia_justa_ventana, 16 cuadros) y la pausa hasta poder abrir otra
// MOD-HOOK: (dato::guardia_justa_pausa, 8). Los descuenta fighter_tick_just_guard_timers_002A4B90. Quien no puede cubrirse: kEffectNoGuard.
Task fighter_enter_guard_010F_0029B740(Guest &g) {
    constexpr Float kBlend{f32(3.0f)};  // mezcla con el movimiento anterior
    Cpu &c = *g.c;
    const std::uint64_t fighter_argument = g.arg(0);
    const bool opens_window = g.arg(1) != 0u, starts_motion = g.arg(2) != 0u;
    const std::uint32_t fighter = u32(fighter_argument);

    g.cycles(11);
    const bool forbidden = co_await g.invoke(fn::fighter_status_has_effect_002B3C50, 0x0029B76Cu, fighter + luchador::estado, kEffectNoGuard) != 0u;
    g.cycles(2);
    if (forbidden) {
        g.cycles(6);
        co_return c.r[v0].d[0];
    }
    const std::uint32_t action = g.read16(fighter + luchador::accion);
    g.cycles(4);
    if (action == g.read16(reg(c, gp) - gp_::valor_accion_guardia)) {
        clean::leave_in_v1(c, action);
        g.cycles(7);
        co_return c.r[v0].d[0];
    }

    normal_speed(g, fighter);
    g.cycles(12);
    co_await g.invoke(fn::fighter_set_action_0029E440, 0x0029B7BCu, fighter_argument, estado_accion::guardia, accion_luchador::guardia, 0);
    g.cycles(2);
    if (starts_motion) {
        g.cycles(6);
        co_await g.invoke(fn::fighter_play_motion_002A6AA0, 0x0029B848u, fighter_argument, kMotionGuard, 1, kBlend);
    }
    g.write8(fighter + luchador::bandera_pistas_movimiento, 0u);
    g.cycles(starts_motion ? 2 : 1);
    if (starts_motion) co_await g.loop(0x0029B7C8u);
    stand_firm(g, fighter);
    clean::leave_in_v1(c, 1u);
    g.cycles(8);
    if (!opens_window) {
        g.cycles(6);
        co_return c.r[v0].d[0];
    }

    // La ventana no se abre durante la pausa ni en un Big Bang Attack. La pausa vuelve a empezar siempre, se haya abierto o no.
    const bool paused = !clean::less_or_equal(c, g.read_float(fighter + luchador::pausa_guardia_justa), clean::kZero);
    g.cycles(6);
    if (!paused) {
        const bool cinematic = g.read16(clean::current_combat(c) + combate::camara_pelea + camara_pelea::modo) == modo_camara::big_bang_attack;
        g.cycles(5);
        if (!cinematic) {
            g.write_float(fighter + luchador::ventana_guardia_justa, g.read_float(dato::guardia_justa_ventana));
            g.cycles(3);
        }
    }
    const Float pause = g.read_float(dato::guardia_justa_pausa);
    g.write_float(fighter + luchador::pausa_guardia_justa, pause);
    clean::leave_in_v1(c, 0x00470000u);
    clean::leave_in_f0(c, pause);
    g.cycles(4);
    co_await g.loop(0x0029B784u);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// fighter_update_guard_010F_0029AFA0(a0 = luchador): un cuadro cubierto. Soltar el boton no se mira aca: de eso se ocupa el control del luchador.
// MOD-HOOK: sosten de la guardia: que la termina (control bloqueado, reloj en cero, Big Bang Attack, falta de suelo) y con que mezcla vuelve a quieto.
// MOD-HOOK: el tiempo cubierto se suma al registro de la pelea ya frenado por los efectos 10, 11 y 15 (dato::escala_tiempo_efecto_*).
Task fighter_update_guard_010F_0029AFA0(Guest &g) {
    constexpr Float kBlendLocked{f32(4.0f)}, kBlendTimeUp{f32(3.0f)};
    constexpr std::uint32_t kGuardTime = 1u;  // que tiempo del registro se suma
    Cpu &c = *g.c;
    const std::uint64_t fighter_argument = g.arg(0);
    const std::uint32_t fighter = u32(fighter_argument), status = fighter + luchador::estado;

    // Con el control bloqueado o el reloj en cero, vuelve a quieto.
    const bool locked = g.read8(clean::current_combat(c) + combate::control_bloqueado) != 0u;
    g.cycles(10);
    if (locked) {
        g.cycles(4);
        co_await g.invoke(fn::fighter_enter_idle_0100_0029DE50, 0x0029B134u, fighter_argument, 0, kBlendLocked);
        g.cycles(9);
        co_return c.r[v0].d[0];
    }
    normal_speed(g, fighter);
    const std::uint32_t match_hud = g.read32(clean::current_combat(c) + combate::hud);
    g.cycles(10);
    bool time_up = false;
    if (match_hud != 0u) {
        const std::uint32_t clock = g.read32(match_hud + hud::reloj);
        g.cycles(3);
        if (clock != 0u) {
            g.cycles(2);
            time_up = co_await g.invoke(fn::hud_clock_expired_001C6D00, 0x0029B004u, clock) != 0u;
            g.cycles(time_up ? 3 : 2);
        }
    }
    g.cycles(2);
    if (time_up) {
        g.cycles(5);
        co_await g.invoke(fn::fighter_enter_idle_0100_0029DE50, 0x0029B150u, fighter_argument, 0, kBlendTimeUp);
        g.cycles(2);
        co_await g.loop(0x0029B018u);
        g.cycles(9);
        co_return c.r[v0].d[0];
    }
    g.cycles(2);

    // Sin vida pasa a la derrota de pie, y el resto del cuadro corre igual.
    const bool dead = clean::less_or_equal(c, g.read_float(status + estado_luchador::vida), clean::kZero);
    g.cycles(dead ? 10 : 9);
    if (dead) {
        g.cycles(2);
        co_await g.invoke(fn::fighter_enter_standing_defeat_0602_0029E250, 0x0029B050u, fighter_argument);
    }

    // Tiempo cubierto: el efecto 11 le gana al 10, y el 15 se suma a cualquiera de los dos.
    Float step = g.read_float(fighter + luchador::dt);
    g.cycles(5);
    const bool slow_11 = co_await g.invoke(fn::fighter_status_has_effect_002B3C50, 0x0029B064u, status, kEffectSlow11) != 0u;
    g.cycles(2);
    if (slow_11) {
        step = g.mul(step, g.read_float(dato::escala_tiempo_efecto_11));
        g.cycles(3);
    } else {
        g.cycles(3);
        const bool slow_10 = co_await g.invoke(fn::fighter_status_has_effect_002B3C50, 0x0029B164u, status, kEffectSlow10) != 0u;
        g.cycles(2);
        if (slow_10) {
            step = g.mul(step, g.read_float(dato::escala_tiempo_efecto_10));
            g.cycles(4);
        }
        co_await g.loop(0x0029B078u);
    }
    g.cycles(3);
    const bool slow_15 = co_await g.invoke(fn::fighter_status_has_effect_002B3C50, 0x0029B084u, status, kEffectSlow15) != 0u;
    g.cycles(2);
    if (slow_15) {
        step = g.mul(step, g.read_float(dato::escala_tiempo_efecto_15));
        g.cycles(3);
    }
    g.cycles(4);
    co_await g.invoke(fn::combat_stats_accumulate_side_float_003B5050, 0x0029B0A8u, fighter + luchador::registro_combate, kGuardTime, step);

    g.cycles(2);
    const bool big_bang = co_await g.invoke(fn::fighter_enter_bba_0800_00292B50, 0x0029B0B0u, fighter_argument) != 0u;
    g.cycles(2);
    if (big_bang) {
        g.cycles(7);
        co_return c.r[v0].d[0];
    }

    // Despues de bloquear un golpe, cuando termina ese movimiento vuelve al de la guardia.
    const bool other_motion = g.read16(fighter + luchador::id_movimiento_actual) != kMotionGuard;
    g.cycles(4);
    if (other_motion) {
        const bool finished = g.read8(fighter + luchador::animacion_terminada) != 0u;
        g.cycles(3);
        if (finished) {
            g.cycles(4);
            co_await g.invoke(fn::fighter_play_motion_002A6AA0, 0x0029B0E4u, fighter_argument, kMotionGuard, 1, clean::kZero);
            g.write8(fighter + kMotionByte, 0u);
            g.cycles(1);
        }
    }

    const clean::Footing footing = clean::check_footing(c, fighter);
    if (footing.may_switch) co_await g.loop(0x0029B110u);
    g.cycles(3);
    if (!footing.grounded) {
        g.cycles(2);
        co_await g.invoke(fn::fighter_enter_fall_010D_0029BA40, 0x0029B194u, fighter_argument);
        g.cycles(2);
        co_await g.loop(0x0029B11Cu);
    }
    g.cycles(8);
    co_return c.r[v0].d[0];
}

// fighter_try_enter_just_guard_0029B410(a0 = victima, a1 = parte tocada): si el golpe llega a tiempo, la victima entra en guardia justa. Devuelve 1 si
// quedo en guardia justa (o si ya lo estaba) y 0 si no.
// MOD-HOOK: quien puede hacer guardia justa: el grupo 0 son los ids menores que 29. Las condiciones estan en JustGuardCheck.
Task fighter_try_enter_just_guard_0029B410(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t victim_argument = g.arg(0), part = g.arg(1);
    const std::uint32_t victim = u32(victim_argument);

    g.cycles(12);
    const std::uint32_t group = clean::character_group(c, g.read16(victim + luchador::id_personaje));
    if (group == 0u) co_await g.loop(0x0029B458u);
    g.cycles(3);
    if (group != 0u) {
        g.cycles(9);
        co_return 0u;
    }
    g.cycles(4);
    if (g.read16(victim + luchador::accion) == accion_luchador::guardia_justa) {
        clean::leave_in_v1(c, accion_luchador::guardia_justa);
        g.cycles(10);
        co_return 1u;
    }

    g.cycles(5);
    co_await g.loop(0x0029B498u);
    g.cycles(6);
    const bool always = co_await g.invoke(fn::fighter_status_has_effect_002B3C50, 0x0029B4ECu, victim + luchador::estado, kEffectAlwaysJustGuard) != 0u;
    g.cycles(2);
    JustGuardCheck check{g, victim, always};
    if (always) {
        g.cycles(2);
        co_await g.loop(0x0029B4A8u);
    } else {
        if (check.repeats()) co_await g.loop(check.allowed ? 0x0029B4A8u : 0x0029B504u);
        if (!check.allowed) {
            const bool ready = check.in_window();
            co_await g.loop(ready ? 0x0029B4A4u : 0x0029B4A8u);
            if (ready) g.cycles(1);
        }
    }
    g.cycles(2);
    if (!check.allowed) {
        g.cycles(9);
        co_return 0u;
    }
    g.cycles(3);
    co_await g.invoke(fn::fighter_enter_just_guard_0111_0029B590, 0x0029B4BCu, victim_argument, part);
    g.cycles(11);
    co_return 1u;
}

// fighter_enter_just_guard_0111_0029B590(a0 = victima, a1 = parte tocada): entra en guardia justa (accion 0x111). Frena un momento la pelea, deja a la
// victima invulnerable un rato y le da cosmo y puntos.
// MOD-HOOK: lo que da una guardia justa: freno, tiempo sin control, invulnerabilidad, cosmo y puntos, en dato::guardia_justa_*, cosmo_por_guardia_justa
// MOD-HOOK: y puntos_por_guardia_justa. Con guardia_justa_ventana_repetir mayor que 0, los golpes que siguen son guardia justa sin volver a apretar.
Task fighter_enter_just_guard_0111_0029B590(Guest &g) {
    constexpr std::uint32_t kSound = 43u, kMotion = 140u, kSpark = 19u;
    Cpu &c = *g.c;
    const std::uint64_t victim_argument = g.arg(0), part = g.arg(1);
    const std::uint32_t victim = u32(victim_argument);

    // Freno del tiempo de toda la pelea y de la victima (este dura 0 en el disco), y sonido.
    g.cycles(13);
    co_await g.invoke(fn::time_scale_start_0013EF70, 0x0029B5C4u, clean::current_combat(c) + combate::control_escala_tiempo,
                      g.read_float(dato::guardia_justa_freno_pelea_duracion), g.read_float(dato::guardia_justa_freno_pelea_escala));
    g.cycles(6);
    co_await g.invoke(fn::time_scale_start_0013EF70, 0x0029B5DCu, victim_argument, g.read_float(dato::guardia_justa_freno_propio_duracion),
                      g.read_float(dato::guardia_justa_freno_propio_escala));
    g.cycles(4);
    co_await g.invoke(fn::fighter_play_common_sound_002A74B0, 0x0029B5ECu, victim_argument, kSound, 0);

    g.write_float(victim + luchador::tiempo_sin_control, g.read_float(dato::guardia_justa_tiempo_sin_control));
    g.cycles(9);
    if (extend_invulnerable(g, victim, g.read_float(dato::guardia_justa_tiempo_invulnerable))) co_await g.loop(0x0029B624u);

    // Accion, movimiento y destello en la parte tocada.
    g.cycles(7);
    co_await g.invoke(fn::fighter_set_action_0029E440, 0x0029B640u, victim_argument, estado_accion::guardia, accion_luchador::guardia_justa, 0);
    g.cycles(5);
    co_await g.invoke(fn::fighter_play_motion_002A6AA0, 0x0029B654u, victim_argument, kMotion, 0, clean::kZero);
    g.cycles(5);
    co_await g.invoke(fn::motion_advance_half_step_clear_tracks_001521C0, 0x0029B668u, victim + luchador::reproductor_movimiento, 0, clean::kOne);
    stand_firm(g, victim);
    g.cycles(13);
    co_await g.invoke(fn::fighter_spawn_node_contact_effect_002A18F0, 0x0029B69Cu, victim_argument, part & 0xFFFFu, kSpark, 0, 0);

    const bool rewards = clean::hits_disabled(c) == 0u;
    g.cycles(4);
    if (rewards) {
        g.cycles(4);
        co_await g.invoke(fn::fighter_update_cosmo_002B43A0, 0x0029B6BCu, victim + luchador::estado, g.read_float(dato::cosmo_por_guardia_justa));
        g.cycles(4);
        co_await g.invoke(fn::combat_stats_add_to_valid_total_003B5340, 0x0029B6CCu, victim + luchador::registro_combate,
                          g.read16(dato::puntos_por_guardia_justa));
    }

    g.write_float(victim + luchador::estado + estado_luchador::ventana_repetir_guardia, Guest::from_int(g.read16(dato::guardia_justa_ventana_repetir)));
    g.cycles(12);
    co_await g.invoke(fn::fighter_turn_to_rival_usual_angle_0029F3F0, 0x0029B718u, victim_argument, clean::kOne);
    g.write8(victim + luchador::suavizar_orientacion, 0u);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// fighter_guard_impact_0029B1C0(a0 = victima, a1 = parte tocada, a3 = tipo de bloqueo del ataque): un golpe llega a la guardia. Devuelve 2 si fue guardia
// justa, 1 si se rompio la guardia y 0 si se bloqueo.
// MOD-HOOK: resultado de un golpe contra la guardia: que tipo de bloqueo la rompe (kBreaksGuard) y el efecto que la hace irrompible.
// MOD-HOOK: el empuje al bloquear lo recorta scale_horizontal_velocity_after_002A61C0_002A6150; el tiempo sin control es dato::guardia_tiempo_sin_control.
// MOD-HOOK: el medidor y el danio al bloquear no se tocan aca: los da fighter_take_chip_damage_002A4F80 (lo llama GuardContact::chip_damage).
Task fighter_guard_impact_0029B1C0(Guest &g) {
    constexpr std::uint32_t kBlocked = 0u, kBroken = 1u, kJustGuard = 2u;  // los mismos valores que GuardContact::kImpact*
    constexpr std::uint32_t kBreaksGuard = 1u;                             // estado_luchador::ataque_tipo_bloqueo
    constexpr std::uint32_t kSoundBlock = 41u, kSoundBlockSpecial = 42u, kVoiceBroken = 27u, kMotionBlock = 110u;
    Cpu &c = *g.c;
    const std::uint64_t victim_argument = g.arg(0), part = g.arg(1);
    const std::uint32_t victim = u32(victim_argument);
    const std::uint32_t guard_type = u32(g.arg(3) & 0xFFFFu);

    // Ya esta en guardia justa: los golpes que siguen tambien lo son.
    g.cycles(14);
    if (g.read16(victim + luchador::accion) == accion_luchador::guardia_justa) {
        g.cycles(4);
        co_await g.invoke(fn::fighter_turn_to_rival_usual_angle_0029F3F0, 0x0029B320u, victim_argument, clean::kOne);
        g.write8(victim + luchador::suavizar_orientacion, 0u);
        g.cycles(11);
        co_return kJustGuard;
    }

    // Llega a tiempo para una guardia justa? Las mismas condiciones que fighter_try_enter_just_guard_0029B410.
    g.cycles(4);
    const std::uint32_t group = clean::character_group(c, g.read16(victim + luchador::id_personaje));
    if (group == 0u) co_await g.loop(0x0029B220u);
    g.cycles(3);
    JustGuardCheck check{g, victim};
    if (group != 0u) {
        g.cycles(1);
    } else {
        g.cycles(3);
        check.allowed = co_await g.invoke(fn::fighter_status_has_effect_002B3C50, 0x0029B340u, victim + luchador::estado, kEffectAlwaysJustGuard) != 0u;
        g.cycles(2);
        if (check.allowed) {
            g.cycles(2);
            co_await g.loop(0x0029B230u);
        } else {
            if (check.repeats()) co_await g.loop(check.allowed ? 0x0029B230u : 0x0029B358u);
            if (!check.allowed) {
                const bool ready = check.in_window();
                co_await g.loop(ready ? 0x0029B22Cu : 0x0029B230u);
                if (ready) g.cycles(1);
            }
        }
    }
    g.cycles(2);
    if (check.allowed) {
        g.cycles(3);
        co_await g.invoke(fn::fighter_enter_just_guard_0111_0029B590, 0x0029B3C8u, victim_argument, part);
        g.cycles(2);
        co_await g.loop(0x0029B308u);
        g.cycles(10);
        co_return kJustGuard;
    }

    // Guardia rota, salvo que la victima tenga el efecto que lo impide.
    g.cycles(3);
    const bool unbreakable =
        co_await g.invoke(fn::fighter_status_has_effect_002B3C50, 0x0029B244u, victim + luchador::estado, kEffectUnbreakableGuard) != 0u;
    g.cycles(unbreakable ? 8 : 6);
    if (guard_type == kBreaksGuard && !unbreakable) {
        g.cycles(2);
        co_await g.invoke(fn::fighter_enter_guard_break_0112_0029ABC0, 0x0029B3D8u, victim_argument);
        g.cycles(3);
        co_await g.invoke(fn::fighter_play_voice_002A7080, 0x0029B3E4u, victim_argument, kVoiceBroken);
        g.cycles(2);
        co_await g.loop(0x0029B264u);
        g.cycles(13);
        co_return kBroken;
    }

    // Guardia normal: sonido (otro para los ids 24 a 28), menos empuje y la accion golpe_en_guardia.
    g.cycles(5);
    const bool regular = (co_await g.invoke(fn::is_u16_value_below_24_001D8690, 0x0029B278u, g.read16(victim + luchador::id_personaje)) & 0xFFu) != 0u;
    g.cycles(7);
    co_await g.invoke(fn::fighter_play_common_sound_002A74B0, 0x0029B294u, victim_argument, regular ? kSoundBlock : kSoundBlockSpecial, 0);
    g.cycles(2);
    co_await g.invoke(fn::scale_horizontal_velocity_after_002A61C0_002A6150, 0x0029B29Cu, victim_argument);
    g.write_float(victim + luchador::tiempo_sin_control, g.read_float(dato::guardia_tiempo_sin_control));
    g.cycles(10);
    co_await g.invoke(fn::fighter_set_action_0029E440, 0x0029B2C4u, victim_argument, estado_accion::guardia, accion_luchador::golpe_en_guardia, 0);
    g.cycles(5);
    co_await g.invoke(fn::fighter_play_motion_002A6AA0, 0x0029B2D8u, victim_argument, kMotionBlock, 0, clean::kZero);
    stand_firm(g, victim);
    g.cycles(11);
    co_await g.invoke(fn::fighter_turn_to_rival_usual_angle_0029F3F0, 0x0029B304u, victim_argument, clean::kOne);
    g.write8(victim + luchador::suavizar_orientacion, 0u);
    g.cycles(11);
    co_return kBlocked;
}

// fighter_enter_guard_break_0112_0029ABC0(a0 = luchador): le rompen la guardia (accion 0x112). Queda en estado golpeado, sin guardia y expuesto. No hace
// nada si ya la tenia rota.
// MOD-HOOK: guardia rota: sonido, movimiento (kMotion) y cuanto queda invulnerable (dato::guardia_rota_tiempo_invulnerable, 2 cuadros). Pasado ese
// MOD-HOOK: tiempo se le puede pegar hasta que termine el movimiento. Que ataques la rompen lo decide fighter_guard_impact_0029B1C0.
Task fighter_enter_guard_break_0112_0029ABC0(Guest &g) {
    constexpr std::uint32_t kSound = 40u, kMotion = 1160u;
    Cpu &c = *g.c;
    const std::uint64_t fighter_argument = g.arg(0);
    const std::uint32_t fighter = u32(fighter_argument);

    const std::uint32_t action = g.read16(fighter + luchador::accion);
    clean::leave_in_v1(c, action);
    g.cycles(7);
    if (action == g.read16(reg(c, gp) - gp_::valor_accion_guardia_rota)) {
        g.cycles(5);
        co_return c.r[v0].d[0];
    }

    normal_speed(g, fighter);
    g.cycles(8);
    co_await g.invoke(fn::fighter_play_common_sound_002A74B0, 0x0029AC04u, fighter_argument, kSound, 1);
    g.cycles(7);
    co_await g.invoke(fn::fighter_set_action_0029E440, 0x0029AC20u, fighter_argument, estado_accion::golpeado, accion_luchador::guardia_rota, 0);
    g.cycles(5);
    co_await g.invoke(fn::fighter_play_motion_002A6AA0, 0x0029AC34u, fighter_argument, kMotion, 0, clean::kZero);
    g.cycles(7);
    if (extend_invulnerable(g, fighter, g.read_float(dato::guardia_rota_tiempo_invulnerable))) co_await g.loop(0x0029AC64u);

    g.cycles(2);
    co_await g.invoke(fn::clear_twelve_slot_table_0028F6B0, 0x0029AC6Cu, fighter + luchador::pistas_movimiento);
    g.write8(fighter + luchador::bandera_pistas_movimiento, 1u);
    g.cycles(6);
    co_await g.invoke(fn::fighter_turn_to_rival_usual_angle_0029F3F0, 0x0029AC84u, fighter_argument, clean::kOne);
    g.write8(fighter + luchador::suavizar_orientacion, 0u);
    g.write8(fighter + kByte16984, 0u);
    g.cycles(3);
    co_await g.loop(0x0029ABDCu);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// fighter_update_guard_break_0112_0029AB00(a0 = luchador): un cuadro con la guardia rota. Sin suelo, cae; cuando termina el movimiento, vuelve a quieto.
// MOD-HOOK: recuperacion de la guardia rota: dura lo que dura su movimiento (animacion_terminada), no hay un tiempo aparte ni boton que la corte. La
// MOD-HOOK: mezcla con el movimiento de quieto es dato::guardia_rota_mezcla_reposo.
Task fighter_update_guard_break_0112_0029AB00(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t fighter_argument = g.arg(0);
    const std::uint32_t fighter = u32(fighter_argument);

    g.cycles(2);
    const clean::Footing footing = clean::check_footing(c, fighter);
    if (footing.may_switch) co_await g.loop(0x0029AB30u);
    g.cycles(3);
    if (!footing.grounded) {
        g.cycles(2);
        co_await g.invoke(fn::fighter_enter_fall_010D_0029BA40, 0x0029ABA8u, fighter_argument);
        g.cycles(2);
        co_await g.loop(0x0029AB88u);
        g.cycles(4);
        co_return c.r[v0].d[0];
    }
    const std::uint32_t finished = g.read8(fighter + luchador::animacion_terminada);
    clean::leave_in_v1(c, finished);
    g.cycles(3);
    if (finished == 0u) {
        g.cycles(3);
        co_return c.r[v0].d[0];
    }
    g.cycles(9);
    co_await g.invoke(fn::fighter_enter_idle_0100_0029DE50, 0x0029AB88u, fighter_argument, 0,
                      Guest::from_int(g.read16(dato::guardia_rota_mezcla_reposo)));
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// Un reloj de la guardia justa y los puntos del original donde se lo descuenta.
struct JustGuardTimer {
    std::uint32_t field;
    std::uint32_t after_effect_11, after_effect_10, scaled, after_effect_15;
};
constexpr JustGuardTimer kJustGuardWindow{luchador::ventana_guardia_justa, 0x002A4D40u, 0x002A4DA4u, 0x002A4D54u, 0x002A4D60u};
constexpr JustGuardTimer kJustGuardPause{luchador::pausa_guardia_justa, 0x002A4C50u, 0x002A4DC8u, 0x002A4C64u, 0x002A4C70u};
constexpr JustGuardTimer kJustGuardRepeat{luchador::estado + estado_luchador::ventana_repetir_guardia, 0x002A4CCCu, 0x002A4DECu, 0x002A4CE0u, 0x002A4CECu};

// fighter_tick_just_guard_timers_002A4B90(a0 = luchador): descuenta el tiempo del cuadro a los tres relojes de la guardia justa, sin bajar de 0. Solo
// para ids menores que 29.
// MOD-HOOK: relojes de la guardia justa: la ventana corre siempre; la pausa se queda quieta mientras se cubre y se borra al recibir un golpe en guardia.
// MOD-HOOK: los efectos 10, 11 y 15 los hacen correr mas lento (dato::escala_tiempo_efecto_*): al frenado le dura mas la ventana.
Task fighter_tick_just_guard_timers_002A4B90(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t fighter = u32(g.arg(0)), status = fighter + luchador::estado;

    g.cycles(9);
    const std::uint32_t group = clean::character_group(c, g.read16(fighter + luchador::id_personaje));
    if (group == 0u) co_await g.loop(0x002A4BCCu);
    g.cycles(3);
    if (group != 0u) {
        clean::leave_in_v1(c, group);
        g.cycles(5);
        co_return c.r[v0].d[0];
    }

    for (const JustGuardTimer *timer : {&kJustGuardWindow, &kJustGuardPause, &kJustGuardRepeat}) {
        if (timer == &kJustGuardPause) {
            const std::uint32_t action = g.read16(fighter + luchador::accion);
            const bool guarding = clean::is_one_of(c, action, {accion_luchador::golpe_en_guardia, accion_luchador::guardia_justa, accion_luchador::guardia});
            clean::leave_in_v1(c, guarding ? action : accion_luchador::guardia);
            if (guarding && action != accion_luchador::guardia) {
                g.cycles(2);
                g.write_float(fighter + luchador::pausa_guardia_justa, clean::kZero);
            }
            if (guarding) continue;
        }

        const Float left = g.read_float(fighter + timer->field);
        const bool running = timer == &kJustGuardRepeat ? !clean::less_or_equal(c, left, clean::kZero) : !clean::equal(c, left, clean::kZero);
        clean::leave_in_f0(c, clean::kZero);
        g.cycles(timer == &kJustGuardPause ? 5 : 6);
        if (!running) continue;

        // Tiempo del cuadro: el efecto 11 le gana al 10, y el 15 se suma a cualquiera de los dos.
        Float step = g.read_float(fighter + luchador::dt);
        g.cycles(4);
        const bool slow_11 = co_await g.invoke(fn::fighter_status_has_effect_002B3C50, timer->after_effect_11, status, kEffectSlow11) != 0u;
        g.cycles(2);
        if (slow_11) {
            step = g.mul(step, g.read_float(dato::escala_tiempo_efecto_11));
            g.cycles(3);
        } else {
            g.cycles(3);
            const bool slow_10 = co_await g.invoke(fn::fighter_status_has_effect_002B3C50, timer->after_effect_10, status, kEffectSlow10) != 0u;
            g.cycles(2);
            if (slow_10) {
                step = g.mul(step, g.read_float(dato::escala_tiempo_efecto_10));
                g.cycles(4);
            }
            co_await g.loop(timer->scaled);
        }
        g.cycles(3);
        const bool slow_15 = co_await g.invoke(fn::fighter_status_has_effect_002B3C50, timer->after_effect_15, status, kEffectSlow15) != 0u;
        g.cycles(2);
        if (slow_15) {
            clean::leave_in_v1(c, 0x00470000u);
            step = g.mul(step, g.read_float(dato::escala_tiempo_efecto_15));
            g.cycles(3);
        }

        const Float after = g.sub(g.read_float(fighter + timer->field), step);
        const bool expired = clean::less(c, after, clean::kZero);
        clean::leave_in_f0(c, clean::kZero);
        g.write_float(fighter + timer->field, expired ? clean::kZero : after);
        g.cycles(!expired ? 7 : timer == &kJustGuardPause ? 8 : 9);
        if (timer == &kJustGuardWindow) co_await g.loop(0x002A4BF0u);
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

}  // namespace
