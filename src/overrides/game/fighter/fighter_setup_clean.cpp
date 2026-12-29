// fighter: como empieza un luchador, un golpe suelto y la accion de medidor lleno, en C++ comun (etapa 4). Lo incluye
// overrides_clean.cpp, despues de fighter_clean.cpp.
//
// Sus puntos de retorno no estan en config/overrides.txt: lo que sobrevive a una llamada va en los registros y la pila del original (ver "Funciones que
// llaman a otras sin ser corrutinas" en fighter_clean.cpp).
// Comprobacion: python tools/re/etapa4_check.py 2A80B0 29E030 28DD80 28DE40 2B0A00 2B0A90 2B0AB0 2B0B40 2A66C0 2A77B0 28DF30 2A6550 2A69A0 2A9420

namespace clean {

// ---- El luchador al empezar una pelea ----

// Lleva un angulo a la vuelta de -pi a pi. Queda en f12, donde lo busca el original si el hilo cambia. Devuelve false si hubo un corte.
bool wrap_angle_in_f12(Cpu &c, std::uint32_t depth, Float angle) {
    constexpr Float kPi{f32(3.1415927f)}, kFullTurn{f32(6.2831855f)};
    constexpr std::uint32_t kWrapped = 0x002A8108u;
    Guest g{&c, depth};
    c.f[12] = angle.bits;
    const bool above = !less_or_equal(c, angle, kPi);
    cost(c, 8);
    if (above) {
        cost(c, 5);
        if (!call_game(c, depth, fn::forward_to_fmodf_0011D2A0, 0x002A82D8u, g.add(kPi, angle), kFullTurn)) return false;
        cost(c, 5);
        c.f[12] = g.sub(Float{c.f[0]}, kPi).bits;
        return !cut_point(c, kWrapped);
    }
    const bool below = less(c, angle, negated(kPi));
    cost(c, 7);
    if (below) {
        cost(c, 5);
        if (!call_game(c, depth, fn::forward_to_fmodf_0011D2A0, 0x002A8300u, g.sub(angle, kPi), kFullTurn)) return false;
        cost(c, 5);
        c.f[12] = g.add(kPi, Float{c.f[0]}).bits;
        return !cut_point(c, kWrapped);
    }
    return true;
}

// Todos los relojes, marcas y cuentas de la pelea en 0.
void clear_fight_marks(std::uint32_t fighter) {
    constexpr std::uint32_t kNoWindow = 0xFFFFu;  // luchador::ventana_tipo: -1
    // No se sabe que son; 16608 y 16609 los cambia la carga del luchador, y 17680 y 17684 los usa fighter_update_0029FC50.
    constexpr std::uint32_t kByte16608 = 16608u, kByte16609 = 16609u, kHalf16888 = 16888u, kWord17680 = 17680u, kWord17684 = 17684u;
    const std::uint32_t status = fighter + luchador::estado;

    st16(fighter + luchador::bba_al_impactar, kNoBigBang);
    st16(fighter + luchador::ventana_tipo, kNoWindow);
    st32(fighter + luchador::ventana_tiempo, 0u);
    st8(fighter + luchador::ventana_acertada, 0u);
    st8(fighter + luchador::ventana_recien_abierta, 0u);
    for (const std::uint32_t clock : {luchador::tiempo_invulnerable, luchador::tiempo_sin_control, luchador::tiempo_tendido}) st32(fighter + clock, 0u);
    st16(fighter + kHalf16888, 0u);
    st16(fighter + luchador::id_objeto_adjunto, 0u);
    st32(fighter + luchador::objeto_adjunto, 0u);
    st16(fighter + luchador::golpes_seguidos, 0u);
    st32(fighter + luchador::tiempo_golpes_seguidos, 0u);
    st8(status + estado_luchador::recibe_contraataque, 0u);
    st32(fighter + luchador::ventana_guardia_justa, 0u);
    st32(fighter + luchador::pausa_guardia_justa, 0u);
    st32(status + estado_luchador::ventana_repetir_guardia, 0u);
    st32(fighter + kWord17680, 0u);
    st32(fighter + kWord17684, 0u);
    st8(fighter + luchador::frenar_empuje, 0u);
    st16(fighter + luchador::banderas_guion, 0u);
    st32(fighter + luchador::bba_personaje + kChargeAmount, 0u);
    st32(fighter + luchador::bba_personaje + kChargeReleased, 0u);
    st8(fighter + luchador::tecnicas_bloqueadas, 0u);
    st8(fighter + luchador::bba_personaje + kChargeWasHeld, 0u);
    st16(fighter + luchador::bba_pedido, 0u);
    st8(fighter + kByte16608, 1u);
    st8(fighter + kByte16609, 0u);
    st32(status + estado_luchador::reloj_medidor_lleno, 0u);
    st32(fighter + luchador::bba_atacante, 0u);
}

// fighter_initialize_state_and_gauges_002A80B0(a0 = luchador): lo deja como al empezar una pelea: vida, cosmo y medidor (fighter_status_initialize_gauges_002B49A0),
// mirando al frente, quieto, sin nada pedido y con todos los relojes en 0. Crea ademas los eventos de su linea de tiempo.
// MOD-HOOK: con que empieza un luchador. La vida, el cosmo y el medidor se cambian despues de la primera llamada; un campo nuevo que haya que borrar en cada pelea va en
// MOD-HOOK: clear_fight_marks.
bool fighter_initialize_state_and_gauges_002A80B0(Cpu &c, std::uint32_t depth) {
    constexpr OriginalFrame kFrame{96u, 0u, 2u};
    constexpr std::uint32_t kNoTint = 48u, kStill = 64u;  // en la pila: el tinte y la velocidad, los dos (0, 0, 0, 1)
    constexpr std::uint32_t kEventsBytes = 20u, kSetAngleMethod = 12u;
    std::uint64_t &fighter = c.r[s0].d[0], &events = c.r[s1].d[0];
    const auto field = [&](std::uint32_t offset) { return u32(fighter) + offset; };
    const auto to_game = [&](std::uint32_t target, std::uint32_t back, auto... values) { return call_game(c, depth, target, back, values...); };

    const std::uint64_t argument = c.r[a0].d[0];
    const std::uint32_t frame = kFrame.open(c);
    fighter = argument;
    cost(c, 7);
    if (!to_game(fn::fighter_status_initialize_gauges_002B49A0, 0x002A80CCu, field(luchador::estado))) return true;
    if (!wrap_angle_in_f12(c, depth, Float{ld32(reg(c, gp) - gp_::angulo_inicial_luchador)})) return true;
    const std::uint32_t set_angle = ld32(ld32(field(luchador::tabla_virtual_valor_nodo)) + kSetAngleMethod);
    cost(c, 4);
    if (!to_game(set_angle, 0x002A8118u, field(luchador::angulo_orientacion), Float{c.f[12]})) return true;
    cost(c, 2);
    if (!to_game(fn::mat4_set_identity_00322CE0, 0x002A8120u, ld32(field(luchador::puntero_nodo)))) return true;
    st16(field(luchador::codigo_vigente), 0u);
    st16(field(luchador::codigo_pendiente), 0u);
    stand_still(c, u32(fighter), frame + kStill);
    cost(c, 14);

    if (!to_game(fn::operator_new_00100590, 0x002A8158u, kEventsBytes)) return true;
    events = c.r[v0].d[0];
    cost(c, 2);
    if (events != 0u) {
        cost(c, 2);
        if (!to_game(fn::fighter_clear_16_byte_record_003BC850, 0x002A8168u, events)) return true;
    }
    st32(field(luchador::estado + estado_luchador::eventos_linea_tiempo), u32(events));
    cost(c, 4);
    if (!to_game(fn::fighter_timeline_construct_003BC870, 0x002A8178u, u32(events), fighter)) return true;

    // El suelo y las paredes.
    constexpr std::uint32_t kByte17081 = 17081u;
    st32(field(kStageRadius), ld32(dato::radio_choque_de_fabrica));
    st8(field(luchador::detectar_suelo), 1u);
    st8(field(luchador::bandera_choque_escenario_activo), 1u);
    st8(field(luchador::toca_suelo), 0u);
    st8(field(kByte17081), 1u);
    st8(field(luchador::estado + estado_luchador::bandera_luz_por_celda), 0u);
    cost(c, 11);
    if (!to_game(fn::vec4_set_origin_00145500, 0x002A81A4u, field(luchador::punto_triangulo_celda))) return true;
    st8(field(kByte17104), 0u);
    st8(field(kLyingRadius), 0u);
    cost(c, 4);
    if (!to_game(fn::fighter_init_float_pair_minus_10_and_3_002A3B50, 0x002A81B4u, field(luchador::ajuste_limite_inferior))) return true;
    cost(c, 2);
    if (!to_game(fn::fighter_stage_collision_state_reset_00297D00, 0x002A81BCu, field(luchador::choque_escenario))) return true;
    st32(field(luchador::tiempo_acumulado_movimiento), 0u);
    cost(c, 3);
    if (!to_game(fn::feet_reset_002A2490, 0x002A81C8u, field(luchador::apoyo_a))) return true;
    cost(c, 2);
    if (!to_game(fn::cell_contact_init_point_and_down_normal_00297CB0, 0x002A81D0u, field(luchador::vector_celda))) return true;
    st32(field(luchador::estado + estado_luchador::apoyo_b_reloj), 0u);
    st32(field(luchador::estado + estado_luchador::apoyo_a_reloj), 0u);

    clear_closeup_request(u32(fighter));
    clear_fight_marks(u32(fighter));
    store_origin(frame + kNoTint);
    Guest{&c, depth}.copy128(frame + kNoTint, field(luchador::color_tinte_efecto), v1);
    leave_in_f0(c, Float{ld32(dato::primer_plano_freno_escala_de_fabrica)});
    cost(c, 66);
    return kFrame.close(c);
}

// ---- Medidor lleno ----

// fighter_enter_gauge_full_0005_0029E030(a0 = luchador): se le lleno el medidor: lo festeja (accion 0x005) con movimiento, sonido y camara, y suma puntos.
// No lo festeja, y el medidor queda 1 por debajo del maximo, si en una pelea sin entrada ya no queda ningun rival o si el combate lo prohibe (kGaugeFullForbidden).
// Sin vida no hace nada.
// MOD-HOOK: que pasa al llenarse el medidor: movimiento (kMotion), sonido (kSound), puntos (dato::puntos_por_medidor_lleno) y la camara. Un efecto propio va antes del final.
bool fighter_enter_gauge_full_0005_0029E030(Cpu &c, std::uint32_t depth) {
    constexpr OriginalFrame kFrame{64u, 0u, 1u};
    constexpr std::uint32_t kStill = 32u;  // en la pila
    constexpr std::uint32_t kMotion = 130u, kSound = 56u;
    constexpr std::uint32_t kGaugeFullForbidden = 2229u;  // del combate: lo prende la partida (combat_round_clean.cpp) en algunos modos; no se miro en cuales
    std::uint64_t &fighter = c.r[s0].d[0];
    const auto field = [&](std::uint32_t offset) { return u32(fighter) + offset; };
    const auto to_game = [&](std::uint32_t target, std::uint32_t back, auto... values) { return call_game(c, depth, target, back, values...); };
    const auto almost_full = [&] { return Guest{&c, depth}.sub(Float{ld32(dato::medidor_maximo)}, kOne); };

    const std::uint64_t argument = c.r[a0].d[0];
    const std::uint32_t frame = kFrame.open(c);
    fighter = argument;
    const bool no_entrance = ld8(current_combat(c) + combate::sin_entrada) != 0u;
    cost(c, 7);
    if (no_entrance) {
        cost(c, 2);
        if (!to_game(fn::get_word_at_88_002B0C20, 0x0029E120u, fighter)) return true;
        cost(c, 2);
        if (!to_game(fn::combat_get_opposite_team_0028A690, 0x0029E128u, c.r[v0].d[0])) return true;
        cost(c, 2);
        if (!to_game(fn::team_count_alive_00289C50, 0x0029E130u, c.r[v0].d[0])) return true;
        const bool rivals_left = u16(reg(c, v0)) != 0u;
        cost(c, 3);
        if (!rivals_left) {
            cost(c, 7);
            if (!to_game(fn::fighter_status_set_gauge_count_levels_002B40B0, 0x0029E158u, field(luchador::estado), almost_full())) return true;
            cost(c, 5);
            return kFrame.close(c);
        }
        if (cut_point(c, 0x0029E04Cu)) return true;
    }

    const std::uint32_t forbidden = ld8(current_combat(c) + kGaugeFullForbidden);
    leave_in_v1(c, forbidden);
    cost(c, 4);
    if (forbidden != 0u) {
        cost(c, 7);
        if (!to_game(fn::fighter_status_set_gauge_count_levels_002B40B0, 0x0029E17Cu, field(luchador::estado), almost_full())) return true;
        cost(c, 2);
        if (cut_point(c, 0x0029E110u)) return true;
    } else {
        leave_in_f0(c, kZero);
        const bool dead = less_or_equal(c, Float{ld32(field(luchador::estado_vida))}, kZero);
        cost(c, 6);
        if (!dead) {
            reset_time_scale(u32(fighter));
            cost(c, 12);
            if (!to_game(fn::fighter_set_action_0029E440, 0x0029E0A4u, fighter, estado_accion::aparte, accion_luchador::medidor_lleno, 0)) return true;
            cost(c, 5);
            if (!to_game(fn::fighter_play_motion_002A6AA0, 0x0029E0B8u, fighter, kMotion, 0, kZero)) return true;
            stand_still(c, u32(fighter), frame + kStill);
            cost(c, 11);
            if (!to_game(fn::fighter_snap_ground_update_matrices_002A3B70, 0x0029E0E4u, fighter)) return true;
            cost(c, 4);
            if (!to_game(fn::combat_stats_add_to_valid_total_003B5340, 0x0029E0F4u, field(luchador::registro_combate), ld16(dato::puntos_por_medidor_lleno))) return true;
            cost(c, 4);
            if (!to_game(fn::fight_camera_start_gauge_full_00285340, 0x0029E104u, current_combat(c) + combate::camara_pelea, fighter)) return true;
            cost(c, 3);
            if (!to_game(fn::fighter_start_common_sound_002A73E0, 0x0029E110u, fighter, kSound)) return true;
        }
    }
    st8(field(kByte16984), 0u);
    cost(c, 6);
    return kFrame.close(c);
}

// ---- Un golpe suelto ----

// Deja un objeto_golpe sin duenio, sin contacto y con las reacciones de fabrica. `scratch`: donde el original arma el vector (0, 0, 0, 1), en la pila.
// No toca los datos del ataque (objeto_golpe::estado_ataque), solo lo apaga.
// MOD-HOOK: reaccion de fabrica de un golpe suelto: kStandingReaction y kAirReaction. Quien lo lanza las cambia despues.
void reset_hit_object(Cpu &c, std::uint32_t object, std::uint32_t scratch) {
    constexpr std::uint32_t kNobody = 0xFFFFFFFFu, kNoPlace = 0xFFFFu;   // sin luchador, y sin lugar en camara_pelea::tabla_efectos
    constexpr std::uint32_t kPlaceInTable = 494u;
    constexpr std::uint32_t kHalf448 = 448u, kByte450 = 450u, kHalf498 = 498u, kHalf500 = 500u;  // no se sabe que son
    constexpr std::uint32_t kStandingReaction = 0u, kAirReaction = 1u;
    st8(object + objeto_golpe::bandera_ataque_activo, 0u);
    st16(object + kPlaceInTable, kNoPlace);
    st16(object + kHalf448, 0u);
    st8(object + kByte450, 1u);
    store_origin(scratch);
    Guest{&c, 0u}.copy128(scratch, object + objeto_golpe::desplazamiento_efecto, a0);
    st8(object + objeto_golpe::efecto_activo, 0u);
    st16(object + objeto_golpe::contacto_pendiente, 0u);
    st16(object + objeto_golpe::clase, 0u);
    st16(object + kHalf498, 0u);
    st16(object + kHalf500, 1u);
    st16(object + objeto_golpe::codigo_reaccion, kStandingReaction);
    st16(object + objeto_golpe::codigo_reaccion_aerea, kAirReaction);
    st32(object + objeto_golpe::luchador_propio, kNobody);
    st32(object + objeto_golpe::luchador_que_toco, kNobody);
    leave_in_v1(c, word(kNobody));
}

// hit_object_init_and_reset_attack_status_0028DD80(a0 = objeto_golpe): constructor: arma sus matrices (hit_object_construct_matrices_and_fields_0028DF30) y lo deja sin
// usar. Devuelve el objeto. El original, ademas, borra los datos del ataque si estaba activo, pero lo mira justo despues de apagarlo: esa rama no se escribio.
bool hit_object_init_and_reset_attack_status_0028DD80(Cpu &c, std::uint32_t depth) {
    constexpr OriginalFrame kFrame{48u, 0u, 1u};
    constexpr std::uint32_t kVector = 32u;  // en la pila
    constexpr std::uint32_t kHalf544 = 544u;  // no se sabe que es
    std::uint64_t &object = c.r[s0].d[0];
    const std::uint64_t argument = c.r[a0].d[0];
    const std::uint32_t frame = kFrame.open(c);
    object = argument;
    cost(c, 5);
    if (!call_game(c, depth, fn::hit_object_construct_matrices_and_fields_0028DF30, 0x0028DD94u, object)) return true;
    st32(u32(object) + objeto_golpe::tabla_virtual, dato::tv_objeto_golpe);
    st16(u32(object) + kHalf544, 0xFFFFu);
    reset_hit_object(c, u32(object), frame + kVector);
    c.r[v0].d[0] = object;
    cost(c, 37);
    return kFrame.close(c);
}

// hit_object_reset_fields_and_attack_status_0028DE40(a0 = objeto_golpe): lo deja sin usar, para el proximo golpe. Igual que el constructor, el original mira si el ataque
// estaba activo despues de apagarlo: esa rama no se escribio.
bool hit_object_reset_fields_and_attack_status_0028DE40(Cpu &c, [[maybe_unused]] std::uint32_t depth) {
    constexpr OriginalFrame kFrame{48u, 0u, 1u};
    constexpr std::uint32_t kVector = 32u;  // en la pila
    const std::uint32_t object = argument(c, 0);
    const std::uint32_t frame = kFrame.open(c);
    reset_hit_object(c, object, frame + kVector);
    cost(c, 34);
    return kFrame.close(c);
}

// fighter_prepare_for_scene_002929E0(a0 = luchador): lo deja limpio para una escena (Big Bang Attack, resurreccion o resultado): sin los efectos de estado 15, 16 y 17, sin
// tinte, con las luces del escenario y del todo opaco.
// MOD-HOOK: que se le saca a un luchador antes de una escena: kEffectsAway.
bool fighter_prepare_for_scene_002929E0(Cpu &c, std::uint32_t depth) {
    static constexpr OriginalFrame kFrame{48u, 0u, 1u};
    constexpr std::uint32_t kNoTint = 32u;  // en la pila
    constexpr std::uint32_t kAgain = 16u;   // el original vuelve a sacar este despues de borrar el tinte
    constexpr std::uint32_t kCompanion = 3520u, kCompanionTable = 56u, kCompanionMethod = 132u, kOpacityMethod = 212u;
    struct EffectAway {
        std::uint32_t effect, back;
        int cycles;
    };
    static constexpr EffectAway kEffectsAway[] = {{15u, 0x002929FCu, 7}, {16u, 0x00292A08u, 3}, {17u, 0x00292A14u, 3}};
    std::uint64_t &fighter = c.r[s0].d[0];
    const auto field = [&](std::uint32_t offset) { return u32(fighter) + offset; };

    const std::uint64_t argument = c.r[a0].d[0];
    const std::uint32_t frame = kFrame.open(c);
    fighter = argument;
    for (const EffectAway &away : kEffectsAway) {
        cost(c, away.cycles);
        if (!call_game(c, depth, fn::fighter_status_clear_effect_002B3C30, away.back, field(luchador::estado), away.effect)) return true;
    }
    store_origin(frame + kNoTint);
    Guest{&c, depth}.copy128(frame + kNoTint, field(luchador::color_tinte_efecto), v0);
    cost(c, 10);
    if (!call_game(c, depth, fn::fighter_status_clear_effect_002B3C30, 0x00292A3Cu, field(luchador::estado), kAgain)) return true;
    cost(c, 2);
    if (!call_game(c, depth, fn::fighter_take_stage_lights_002928E0, 0x00292A44u, fighter)) return true;

    const std::uint32_t companion = ld32(field(kCompanion));
    cost(c, 3);
    if (companion != 0u) {
        cost(c, 4);
        if (!call_game(c, depth, ld32(ld32(companion + kCompanionTable) + kCompanionMethod), 0x00292A60u, companion, 0)) return true;
    }
    cost(c, 5);
    if (!call_game(c, depth, ld32(ld32(field(luchador::tabla_virtual_base_2)) + kOpacityMethod), 0x00292A74u, field(luchador::modelo), reg(c, gp) - gp_::opacidad_en_escena)) return true;
    cost(c, 2);
    if (!call_game(c, depth, fn::clear_fields_118_and_120_002B3D30, 0x00292A7Cu, field(luchador::estado))) return true;
    cost(c, 2);
    if (!call_game(c, depth, fn::call_member_method72_001F9E60, 0x00292A84u, field(luchador::modelo))) return true;
    cost(c, 4);
    return kFrame.close(c);
}

// ---- Construir un luchador ----

struct FighterBuild {
    static constexpr OriginalFrame kFrame{272u, 0u, 3u};
    static constexpr std::uint32_t kY = 4u, kZ = 8u, kW = 12u;

    // Las tablas virtuales de sus otras bases y la de la base virtual.
    static constexpr std::uint32_t kTableBase1 = dato::tabla_virtual_luchador_base_1, kTableBase2 = dato::tabla_virtual_luchador_base_2, kTableBase3 = dato::tabla_virtual_luchador_base_3;
    static constexpr std::uint32_t kTableBase4 = dato::tabla_virtual_luchador_base_4, kTableBase5 = dato::tabla_virtual_luchador_base_5;
    static constexpr std::uint32_t kTableVirtualBase = dato::tabla_virtual_luchador_base_virtual;
    static constexpr std::uint32_t kVirtualBaseTable = 16u, kVirtualBaseOffset = 20u;  // de la base virtual: su tabla, y a cuanto quedo del objeto que apunta puntero_base_virtual

    // Las dos luces propias del luchador, seguidas en filtros_vector_celda.
    struct Light {
        std::uint32_t color, spare, vtable, direction;
    };
    static constexpr Light kLight{0u, 16u, 32u, 48u};  // `spare`: cuatro palabras; el que la construye solo llena la primera
    static constexpr std::uint32_t kLightBytes = 64u, kLights = 2u, kBuildLight = 0x002A94F0u, kDestroyLight = 0x001986C0u;
    // Una luz: donde la arma en la pila, que color y direccion lleva, y sus retornos.
    struct LightSetup {
        std::uint32_t light, color, direction;
        Float tone, y, z;
        int cycles;
        std::uint32_t back_build, back_destroy, cut;
    };
    static constexpr LightSetup kShade{192u, 80u, 256u, {0x3ECCCCCDu}, {0x3F428F5Cu}, {0x3F428F5Cu}, 102, 0x002A908Cu, 0x002A9294u, 0x002A90D0u};  // gris al 40 %, en diagonal (0,76 y 0,76)
    static constexpr LightSetup kMain{112u, 64u, 176u, kOne, {f32(-10.0f)}, kZero, 13, 0x002A9104u, 0x002A92ACu, 0x002A9148u};                   // blanca, en vertical
    static constexpr std::uint32_t kAmbient = 96u;
    static constexpr Float kAmbientTone{0x3E99999Au};  // 0,3

    // Del luchador, sin nombre en datos.inc.
    static constexpr std::uint32_t kFlags16608 = 16608u, kFlags17760 = 17760u, kHalf16916 = 16916u, kByte16918 = 16918u, kBytes16926 = 16926u, kByte16954 = 16954u;
    static constexpr std::uint32_t kByte16960 = 16960u, kHalf16964 = 16964u, kWords16976 = 16976u, kByte16984 = 16984u;
    static constexpr std::uint32_t kSlots = 14u, kSlotsPerTurn = 7u, kNone = 0xFFFFu;

    Guest g;
    std::uint32_t frame;
    Cpu &c = *g.c;
    std::uint64_t &fighter = c.r[s2].d[0], &scene_light = c.r[s0].d[0];  // donde los busca la traduccion

    std::uint32_t at(std::uint32_t field) const { return u32(fighter) + field; }
    std::uint32_t status(std::uint32_t field) const { return at(luchador::estado) + field; }
    // false = la llamada no volvio: hay que salir sin tocar nada (tambien en las que siguen).
    template <class... A> bool ask(int cycles, std::uint32_t target, std::uint32_t back, A... values) {
        cost(c, cycles);
        return call_game(c, g.depth, target, back, values...);
    }
    static void store_vector(std::uint32_t vector, Float x, Float y, Float z, Float w) {
        st32(vector, x.bits);
        st32(vector + kY, y.bits);
        st32(vector + kZ, z.bits);
        st32(vector + kW, w.bits);
    }
    void origin(std::uint32_t field) { store_vector(at(field), kZero, kZero, kZero, kOne); }
    void clear_bytes(std::uint32_t field, std::uint32_t count) {
        for (std::uint32_t i = 0u; i < count; ++i) st8(at(field) + i, 0u);
    }
    void clear_words(std::initializer_list<std::uint32_t> fields) {
        for (const std::uint32_t field : fields) st32(at(field), 0u);
    }

    // El nodo y la base virtual van adentro del propio luchador. Si a este lo construye una clase que hereda de el, ya los puso ella.
    bool build_virtual_base() {
        const std::uint32_t node = status(estado_luchador::nodo_propio);
        st32(at(luchador::puntero_nodo), node);
        st32(at(luchador::puntero_nodo_copia), node);
        st32(at(luchador::puntero_base_virtual), status(estado_luchador::objeto_base_virtual));
        if (!ask(16, fn::mat4_set_identity_00322CE0, 0x002A9274u, node)) return false;
        if (!ask(2, fn::construct_object_clear_fields_set_table_0013EF40, 0x002A927Cu, status(estado_luchador::objeto_base_virtual))) return false;
        c.r[a0].d[0] = fighter;  // el argumento de la que sigue, que va despues del corte
        cost(c, 2);
        return !cut_point(c, 0x002A8C2Cu);
    }
    bool build_parts() {
        if (!ask(3, fn::fighter_construct_base_002B0C50, 0x002A8C38u, fighter, 0, 0)) return false;
        if (!ask(3, fn::fighter_construct_matrices_and_clear_flags_0028DA90, 0x002A8C44u, at(luchador::modelo), 0)) return false;
        if (!ask(2, fn::motion_tracks_construct_and_clear_0028F8A0, 0x002A8C4Cu, at(luchador::pistas_movimiento))) return false;
        return ask(2, fn::fighter_status_initialize_fields_and_gauges_002B4BD0, 0x002A8C54u, at(luchador::estado));
    }
    void set_tables() {
        st32(at(luchador::tabla_virtual), dato::tabla_virtual_luchador);
        st32(at(luchador::tabla_virtual_base_1), kTableBase1);
        st32(at(luchador::tabla_virtual_base_2), kTableBase2);
        st32(ld32(at(luchador::puntero_base_virtual)) + kVirtualBaseTable, kTableVirtualBase);
        st32(at(luchador::tabla_virtual_base_3), kTableBase3);
        st32(at(luchador::tabla_virtual_base_4), kTableBase4);
        st32(at(luchador::tabla_virtual_base_5), kTableBase5);
        const std::uint32_t base = ld32(at(luchador::puntero_base_virtual));
        st32(base + kVirtualBaseOffset, status(estado_luchador::objeto_base_virtual) - base);
    }
    bool build_lights() {
        clear_bytes(kFlags16608, 2u);
        clear_words({luchador::banco_sonidos, luchador::banco_voces, luchador::control, luchador::estado + estado_luchador::eventos_linea_tiempo, luchador::bufer_sonido,
                     luchador::peticion_sonido});
        scene_light = word(status(estado_luchador::objeto_vector_luz));
        store_vector(frame + kAmbient, kAmbientTone, kAmbientTone, kAmbientTone, kOne);
        if (!ask(45, fn::construct_00329C10, 0x002A8D08u, scene_light, frame + kAmbient)) return false;
        st32(u32(scene_light) + objeto_con_vector::tabla_virtual, dato::tv_bloque_vec4_secundaria);
        return ask(11, fn::construct_array_001020B0, 0x002A8D34u, status(estado_luchador::filtros_vector_celda), kBuildLight, kDestroyLight, kLightBytes, kLights);
    }
    // Quieto, sin ninguna accion, y todo lo que mira el piso y los choques en cero.
    bool clear_movement() {
        st16(at(luchador::estado_accion), estado_accion::neutral);
        st16(at(luchador::accion), 0u);
        st16(at(luchador::variante), 0u);
        st32(at(luchador::tabla_virtual_valor_nodo), dato::tv_angulo);
        clear_words({luchador::angulo_orientacion, luchador::curva_seguida});
        origin(luchador::vel_x);
        origin(luchador::estado + estado_luchador::posicion_previa_curva_x);
        if (!ask(19, fn::init_zero_vector_with_unit_w_001474F0, 0x002A8D80u, at(luchador::punto_triangulo_celda))) return false;
        if (!ask(2, fn::construct_two_vectors_at_32_64_002A94C0, 0x002A8D88u, at(luchador::choque_escenario))) return false;
        if (!ask(2, fn::foot_supports_construct_002A9420, 0x002A8D90u, at(luchador::apoyo_a))) return false;
        if (!ask(2, fn::construct_two_vectors_at_0_16_002A93F0, 0x002A8D98u, at(luchador::vector_celda))) return false;
        for (const std::uint32_t field : {luchador::posicion_previa, luchador::posicion_buscada, luchador::velocidad_avance_guion, luchador::distancia_previa_guion}) origin(field);
        st16(at(luchador::bba_personaje), kNone);
        clear_bytes(kFlags17760, 6u);
        origin(luchador::color_luz_ambiente);
        origin(luchador::color_tinte_efecto);
        return true;
    }
    // Arma una luz en la pila, la copia a su lugar y destruye la de la pila.
    bool set_light(std::uint32_t index, const LightSetup &setup) {
        const std::uint32_t light = frame + setup.light, own = status(estado_luchador::filtros_vector_celda) + kLightBytes * index;
        store_vector(frame + setup.color, setup.tone, setup.tone, setup.tone, kZero);
        store_vector(frame + setup.direction, kZero, setup.y, setup.z, kOne);
        if (!ask(setup.cycles, fn::object_init_with_vec4_00329B50, setup.back_build, light, frame + setup.color, frame + setup.direction)) return false;
        st32(light + kLight.vtable, dato::tv_bloque_vec4_principal);
        g.copy128(light + kLight.color, own + kLight.color, v0);
        for (std::uint32_t i = 0u; i < 16u; i += 4u) st32(own + kLight.spare + i, ld32(light + kLight.spare + i));
        g.copy128(light + kLight.direction, own + kLight.direction, v0);
        return ask(21, fn::destroy_00329AF0, setup.back_destroy, light, 0);
    }
    bool set_lights() {
        if (!set_light(0u, kShade)) return false;
        cost(c, 2);
        c.r[v0].d[0] = word(kMain.y.bits);  // la altura de la segunda luz ya esta puesta cuando el juego puede cortar
        if (cut_point(c, kShade.cut)) return false;
        if (!set_light(1u, kMain)) return false;
        cost(c, 2);
        return !cut_point(c, kMain.cut);
    }
    bool clear_fight() {
        if (!ask(2, fn::fighter_clear_rival_and_codes_002B0A90, 0x002A9150u, fighter)) return false;
        st16(at(kHalf16916), 0u);
        st8(at(kByte16918), 0u);
        st32(at(luchador::reloj_efecto), 0u);
        st8(at(luchador::revivir_onda_lanzada), 0u);
        st8(at(luchador::revivir_onda_terminada), 0u);
        clear_bytes(kBytes16926, 2u);
        st8(at(luchador::puede_resucitar), 1u);
        st32(at(luchador::velocidad_horizontal), kOne.bits);
        st32(at(luchador::velocidad_subida), kOne.bits);
        cost(c, 13);
        for (std::uint32_t slot = 0u;;) {
            clear_bytes(luchador::temporizador_ranuras + slot, kSlotsPerTurn);
            slot += kSlotsPerTurn;
            cost(c, 32);
            if (slot >= kSlots) break;
            c.r[v0].d[0] = slot;
            if (cut_point(c, 0x002A9184u)) return false;
        }
        st8(at(kByte16954), 0u);
        return ask(3, fn::fighter_clear_three_leading_bytes_0029E7B0, 0x002A9210u, at(luchador::marca_golpe_conectado));
    }
    void clear_attack() {
        for (const std::uint32_t field : {luchador::codigo_golpe_en_aire, kHalf16964}) st16(at(field), 1u);
        for (const std::uint32_t field : {luchador::suavizar_orientacion, luchador::ataque_agarrable, kByte16984}) st8(at(field), 1u);
        st16(at(luchador::bba_variante), kNone);
        st32(at(luchador::escala_animacion), kOne.bits);
        clear_words({kWords16976, kWords16976 + 4u});
        for (const std::uint32_t field : {kByte16960, luchador::rival_contra_la_pared, luchador::movimiento_suspendido, luchador::estado + estado_luchador::marca_golpe_bba,
                                          luchador::estado + estado_luchador::marca_contacto_recibido})
            st8(at(field), 0u);
    }
};

// fighter_construct_002A8C00(a0 = donde va, a1 = 1 si es el objeto entero, 0 si lo construye una clase que hereda de el): deja listo un luchador vacio, sin personaje, sin control y sin
// sonidos. Devuelve a0. Solo cuentan los 16 bits bajos de a1.
// MOD-HOOK: las dos luces propias del luchador (color y direccion): kShade y kMain; la que recibe del ambiente: kAmbientTone.
// MOD-HOOK: valores con los que arranca todo luchador (velocidades, escala de la animacion, si puede resucitar): clear_fight y clear_attack. El personaje los puede pisar despues.
bool fighter_construct_002A8C00(Cpu &c, std::uint32_t depth) {
    const std::uint64_t self = c.r[a0].d[0];
    const bool whole = (c.r[a1].w[0] & 0xFFFFu) != 0u;
    FighterBuild build{{&c, depth}, FighterBuild::kFrame.open(c)};
    build.fighter = self;
    if (whole) {
        if (!build.build_virtual_base()) return true;
    } else {
        cost(c, 11);
    }
    if (!build.build_parts()) return true;
    build.set_tables();
    if (!build.build_lights() || !build.clear_movement() || !build.set_lights() || !build.clear_fight()) return true;
    build.clear_attack();
    leave_in_v1(c, word(kOne.bits));
    c.r[v0].d[0] = build.fighter;
    cost(c, 25);
    return FighterBuild::kFrame.close(c);
}

// ---- El lugar del luchador en su equipo ----

// Los luchadores de un equipo forman una lista: el equipo sabe cual es el primero y cada uno, cual sigue.
struct TeamList {
    static constexpr std::uint32_t kTeam = 0u, kNext = 4u;       // del luchador: su equipo (tambien en luchador::puntero_equipo) y el que sigue
    static constexpr std::uint32_t kPlace = 92u, kNoPlace = 0xFFFFu;  // del luchador: su lugar en el equipo
    static constexpr std::uint32_t kFirst = 8u;                  // del equipo
};

// fighter_leave_team_002B0AB0(a0 = luchador): lo saca de la lista de su equipo, si esta en alguna, y lo deja sin lugar.
bool fighter_leave_team_002B0AB0(Cpu &c) {
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t fighter = u32(self), team = ld32(fighter + TeamList::kTeam);
    cost(c, 3);
    if (team != 0u) {
        std::uint32_t link = team + TeamList::kFirst, current = ld32(link);  // `link`: donde esta escrito `current`
        cost(c, 4);
        if (word(current) == self) {
            cost(c, 5);
        } else {
            link = current + TeamList::kNext;
            current = ld32(link);
            cost(c, 4);
            if (word(current) != self) {
                for (;;) {
                    link = current + TeamList::kNext;
                    current = ld32(link);
                    cost(c, 7);
                    if (word(current) == self) break;
                    leave_in_v1(c, word(current));
                    if (cut_point(c, 0x002B0ADCu)) return true;
                }
                cost(c, 1);
            }
            cost(c, 2);
        }
        st32(link, ld32(fighter + TeamList::kNext));
    }
    for (const std::uint32_t field : {TeamList::kNext, TeamList::kTeam, luchador::puntero_equipo}) st32(fighter + field, 0u);
    st16(fighter + TeamList::kPlace, u16(TeamList::kNoPlace));
    leave_in_v1(c, TeamList::kNoPlace);
    cost(c, 6);
    return return_nothing(c);
}

// fighter_join_team_002B0B40(a0 = luchador, a1 = equipo, a2 = lugar): lo agrega al final de la lista del equipo, con su tiempo a velocidad normal.
bool fighter_join_team_002B0B40(Cpu &c) {
    constexpr std::uint32_t kWord16 = 16u, kWord28 = 28u;  // no se sabe que son
    const std::uint32_t fighter = argument(c, 0), place = argument(c, 2);
    std::uint64_t &team = c.r[a3].d[0];  // la traduccion lo busca ahi despues de un corte
    st32(fighter + luchador::puntero_equipo, argument(c, 1));
    team = word(ld32(fighter + luchador::puntero_equipo));

    std::uint32_t link = u32(team) + TeamList::kFirst, next = ld32(link);
    cost(c, 5);
    leave_in_v1(c, word(next));
    int links = 0;  // cuantos paso; el original tiene los dos primeros escritos aparte del bucle
    while (next != 0u) {
        link = next + TeamList::kNext;
        next = ld32(link);
        cost(c, ++links < 3 ? 4 : 7);
        leave_in_v1(c, word(next));
        if (links >= 3 && next != 0u && cut_point(c, 0x002B0B74u)) return true;
    }
    st32(link, fighter);
    cost(c, links < 2 ? 2 : 1);
    if (links < 2 && cut_point(c, 0x002B0B94u)) return true;

    st32(fighter + TeamList::kTeam, u32(team));
    for (const std::uint32_t field : {kWord16, luchador::dt, kWord28}) st32(fighter + field, 0u);
    reset_time_scale(fighter);
    st16(fighter + TeamList::kPlace, u16(place));
    leave_in_v1(c, word(kOne.bits));
    cost(c, 13);
    return return_nothing(c);
}

// fighter_clear_rival_and_codes_002B0A90(a0 = luchador): sin rival, y con los dos codigos en su valor de fabrica (0).
bool fighter_clear_rival_and_codes_002B0A90(Cpu &c) {
    const std::uint32_t fighter = argument(c, 0), globals = reg(c, gp);
    st32(fighter + luchador::rival, 0u);
    st16(fighter + luchador::codigo_vigente, u16(ld16(globals - gp_::codigo_vigente_de_fabrica)));
    const std::uint32_t pending = ld16(globals - gp_::codigo_pendiente_de_fabrica);
    st16(fighter + luchador::codigo_pendiente, u16(pending));
    leave_in_v1(c, pending);
    cost(c, 6);
    return return_nothing(c);
}

// fighter_set_body_sphere_002B0A00(a0 = luchador, a1 = personaje): la esfera con la que empuja y lo empujan, que es de cada personaje: el centro (visto desde el luchador) y el radio.
// MOD-HOOK: que tan ancho es un personaje al chocar con otro: kCharacterPlaces (fighter_clean.cpp).
bool fighter_set_body_sphere_002B0A00(Cpu &c, std::uint32_t depth) {
    constexpr OriginalFrame kFrame{32u, 0u, 1u};
    constexpr std::uint32_t kCentre = 144u, kRadiusInRow = 16u;
    const std::uint64_t self = c.r[a0].d[0], character = c.r[a1].d[0];
    Guest g{&c, depth};
    kFrame.open(c);
    std::uint64_t &fighter = c.r[s0].d[0];
    fighter = self;
    cost(c, 6);
    if (!call_game(c, depth, fn::get_lazy_table_vec4_pair_by_index_003C38B0, 0x002B0A18u, character)) return true;
    const std::uint32_t row = reg(c, v0);
    g.copy128(row, u32(fighter) + kCentre, v1);
    const Float radius = g.read_float(row + kRadiusInRow);
    g.write_float(u32(fighter) + luchador::radio_cuerpo, radius);
    leave_in_f0(c, radius);
    cost(c, 8);
    return kFrame.close(c);
}

// fighter_enter_fight_002A77B0(a0 = luchador, a1 = equipo, a2 = lugar): entra a la pelea: a su equipo, con sus efectos reservados y la figura donde esta parado. Lo contrario es
// fighter_leave_fight_002A7720.
bool fighter_enter_fight_002A77B0(Cpu &c, std::uint32_t depth) {
    constexpr OriginalFrame kFrame{176u, 64u, 2u};
    constexpr std::uint32_t kTeamNumber = 60u, kPose = 112u;  // del equipo, y en la pila
    const std::uint64_t self = c.r[a0].d[0], joined = c.r[a1].d[0], place = c.r[a2].d[0];
    const std::uint32_t frame = kFrame.open(c);
    std::uint64_t &fighter = c.r[s0].d[0], &team = c.r[s1].d[0];
    fighter = self;
    team = joined;
    const auto model = [&] { return u32(fighter) + luchador::modelo; };
    const auto effects = [&] { return current_combat(c) + combate::camara_pelea + camara_pelea::tabla_efectos; };
    const auto ask = [&](int cycles, std::uint32_t target, std::uint32_t back, auto... values) {
        cost(c, cycles);
        return call_game(c, depth, target, back, values...);
    };

    if (!ask(7, fn::fighter_join_team_002B0B40, 0x002A77CCu, self, joined, place)) return true;
    st32(u32(fighter) + kSoundOwner, ld16(u32(team) + kTeamNumber) << 16 | ld16(u32(fighter) + TeamList::kPlace));
    if (!ask(7, fn::fighter_parts_number_and_fit_boxes_0028D9D0, 0x002A77E8u, model())) return true;
    if (!ask(2, fn::fighter_parts_fit_factory_boxes_0028D970, 0x002A77F0u, model())) return true;
    if (!ask(4, fn::fighter_register_ten_objects_in_slots_0028D080, 0x002A7800u, model(), effects())) return true;
    cost(c, 4);
    const std::uint32_t group = character_group(c, ld16(u32(fighter) + luchador::id_personaje));
    c.r[v0].d[0] = group;
    if (group == 0u && cut_point(c, 0x002A7828u)) return true;
    cost(c, 3);
    if (group == 0u && !ask(4, fn::fighter_register_four_blocks_in_slots_0028CF10, 0x002A7844u, model(), effects())) return true;

    if (!ask(2, fn::object_copy_mat4_from_880_then_call_00156540, 0x002A784Cu, model())) return true;
    if (!stand_model(c, depth, fighter, frame, kPose, {0x002A7858u, 0x002A7860u, 0x002A78A0u, 0x002A7924u})) return true;
    if (!update_hanging_effects(c, depth, fighter, 0x002A78C4u)) return true;
    cost(c, 6);
    return kFrame.close(c);
}

// fighter_place_at_002A66C0(a0 = luchador, a1 = lugar, a2 = angulo (float *), a3 = 1 si ademas se lo apoya en el piso): lo pone quieto en un lugar, mirando hacia donde dice el angulo.
// MOD-HOOK: llevar a un luchador a cualquier lugar del escenario: llamarla con un Vec4 y un angulo en radianes.
bool fighter_place_at_002A66C0(Cpu &c, std::uint32_t depth) {
    constexpr OriginalFrame kFrame{368u, 64u, 5u};
    constexpr std::uint32_t kStraight = 160u, kPose = 224u, kStill = 288u, kTurned = 304u;  // en la pila: tres matrices y, en kStill, la velocidad
    const std::uint64_t self = c.r[a0].d[0], where = c.r[a1].d[0], turn = c.r[a2].d[0], on_floor = c.r[a3].d[0];
    Guest g{&c, depth};
    const std::uint32_t frame = kFrame.open(c);
    std::uint64_t &place = c.r[s4].d[0], &angle = c.r[s3].d[0], &fighter = c.r[s2].d[0], &grounds = c.r[s1].d[0], &node = c.r[s0].d[0];
    place = where;
    angle = turn;
    fighter = self;
    grounds = on_floor;
    node = word(ld32(u32(fighter) + luchador::puntero_nodo));
    const auto ask = [&](int cycles, std::uint32_t target, std::uint32_t back, auto... values) {
        cost(c, cycles);
        return call_game(c, depth, target, back, values...);
    };

    if (!ask(14, fn::mat4_set_identity_cached_00137DB0, 0x002A66F8u, frame + kStraight)) return true;
    if (!ask(3, fn::mat4_pre_rotate_a_00137D00, 0x002A6704u, frame + kStraight, angle)) return true;
    if (!ask(3, fn::mat4_copy_00137CA0, 0x002A6710u, frame + kTurned, c.r[v0].d[0])) return true;
    ld128(align16(u32(place)), c.r[v1]);  // se lee antes de tocar el nodo: puede ser el mismo lugar
    for (std::uint32_t row = 0u; row < 48u; row += 16u) g.copy128(frame + kTurned + row, u32(node) + row, a0);
    st128(align16(u32(node) + matriz_de_nodo::traslacion), c.r[v1]);
    stand_still(c, u32(fighter), frame + kStill);
    st32(u32(fighter) + kExtraFall, 0u);
    cost(c, 19);
    if (grounds != 0u && !ask(2, fn::fighter_snap_ground_update_matrices_002A3B70, 0x002A6764u, fighter)) return true;
    cost(c, 2);
    if (!refresh_model(c, depth, fighter, frame, kPose, 0x002A676Cu)) return true;
    cost(c, 9);
    return kFrame.close(c);
}

// ---- Construir un golpe suelto ----

struct HitObjectBuild {
    static constexpr OriginalFrame kFrame{112u, 32u, 1u};  // f20 va aparte, en kOldF20
    static constexpr std::uint32_t kOldF20 = 16u, kColor = 64u, kScratch = 80u, kUnit = 96u;  // en la pila
    static constexpr std::uint32_t kTableBase = dato::tv_colision_por_distancia, kTableHit = dato::tv_objeto_golpe_base;  // tablas virtuales mientras se arma: la de la base y la suya
    static constexpr std::uint32_t kStartMethod = 8u;                                  // de la base
    static constexpr std::uint32_t kVector = 16u;                                      // lo que ocupa cada uno
    static constexpr std::uint32_t kFirstTrail = 160u, kFirstTrailEnd = 288u, kSecondTrail = 288u, kSecondTrailEnd = 336u;  // dos listas de puntos: ocho y tres

    Guest g;
    std::uint32_t frame;
    Cpu &c = *g.c;
    std::uint64_t &object = c.r[s0].d[0];  // donde lo busca la traduccion

    std::uint32_t at(std::uint32_t field) const { return u32(object) + field; }
    // false = la llamada no volvio: hay que salir sin tocar nada (tambien en las que siguen).
    template <class... A> bool ask(int cycles, std::uint32_t target, std::uint32_t back, A... values) {
        cost(c, cycles);
        return call_game(c, g.depth, target, back, values...);
    }

    // Pone en (0, 0, 0, 1) los puntos de una lista. El juego puede cortar entre uno y otro: ahi la traduccion sigue con a2 (el que viene), a0 (el final) y v1 (el 1).
    // El original tiene ademas una vuelta de a ocho, que con estos tamanios no corre nunca.
    bool clear_trail(std::uint32_t first, std::uint32_t end, int cycles, std::uint32_t resume) {
        store_origin(at(first));
        cost(c, cycles);
        for (std::uint32_t point = first + kVector; point < end; point += kVector) {
            store_origin(at(point));
            cost(c, 8);
            c.r[a2].d[0] = word(at(point + kVector));
            c.r[a0].d[0] = word(at(end));
            c.r[v1].d[0] = word(kOne.bits);
            if (point + kVector < end && cut_point(c, resume)) return false;
        }
        cost(c, 1);
        return true;
    }
    // La parte que comparte con lo que choca por distancia (colision_por_distancia).
    bool build_base() {
        for (std::uint32_t i = 0u; i < 4u; ++i) st32(frame + kUnit + 4u * i, kOne.bits);
        st32(at(colision_por_distancia::tabla_virtual), kTableBase);
        store_origin(at(0u));
        if (!ask(19, fn::mat4_set_identity_00322CE0, 0x0028DF7Cu, at(objeto_golpe::matriz_primera))) return false;
        if (!ask(2, fn::mat4_set_identity_00322CE0, 0x0028DF84u, at(objeto_golpe::matriz_segunda))) return false;
        if (!clear_trail(kFirstTrail, kFirstTrailEnd, 25, 0x0028E094u)) return false;
        if (!clear_trail(kSecondTrail, kSecondTrailEnd, 25, 0x0028E1CCu)) return false;
        if (!ask(3, fn::object_store_middle_float_and_call_0016AF20, 0x0028E1FCu, object, frame + kUnit)) return false;
        return ask(4, ld32(ld32(at(objeto_golpe::tabla_virtual)) + kStartMethod), 0x0028E20Cu, object);
    }
    // Los datos del ataque como de fabrica: sin danio, con todas las escalas en 1.
    bool build_attack() {
        c.f[20] = Guest::from_int(ld16(dato::ataque_tambaleo_de_fabrica)).bits;
        st8(at(objeto_golpe::bandera_ataque_activo), 0u);
        if (!ask(14, fn::op_set_vec4_components_from_floats_0013B800, 0x0028E260u, frame + kColor, kZero, kZero, kZero, kOne)) return false;
        const std::uint64_t vector = c.r[v0].d[0];
        st64(frame, 0u);  // los dos ultimos argumentos van por la pila
        st64(frame + 8u, 1u);
        return ask(20, fn::attack_state_set_fields_from_arguments_0028E3B0, 0x0028E2B0u, at(objeto_golpe::estado_ataque), 0, 0, 0, vector, 0, 0, 0, kZero, kOne, kOne, kOne, Float{c.f[20]}, kOne, kZero);
    }
    void finish() {
        st32(at(objeto_golpe::tabla_virtual), kTableHit);
        for (const std::uint32_t point : {objeto_golpe::desplazamiento_efecto, objeto_golpe::posicion_anterior, objeto_golpe::punto_contacto}) store_origin(at(point));
        st16(at(objeto_golpe::indice_parte), 0u);
        reset_hit_object(c, u32(object), frame + kScratch);
        leave_in_v1(c, 0u);
        c.r[v0].d[0] = object;
        c.f[20] = ld32(frame + kOldF20);
        cost(c, 54);
    }
};

// hit_object_construct_matrices_and_fields_0028DF30(a0 = objeto_golpe): construye un golpe suelto (lo que se lanza, o una parte del cuerpo que pega): sus dos matrices, las dos listas de
// puntos, los datos del ataque de fabrica y nadie a quien pegarle. Devuelve a0. Quien hereda de el pone despues su propia tabla virtual.
// El original mira dos veces si el ataque estaba activo justo despues de apagarlo, para borrar sus datos (fighter_status_reset_attack_002B4D00): esas ramas no se escribieron.
// MOD-HOOK: cuanto tambalea de fabrica un golpe suelto: dato::ataque_tambaleo_de_fabrica. La reaccion de fabrica: reset_hit_object.
bool hit_object_construct_matrices_and_fields_0028DF30(Cpu &c, std::uint32_t depth) {
    const std::uint64_t self = c.r[a0].d[0];
    HitObjectBuild build{{&c, depth}, HitObjectBuild::kFrame.open(c)};
    st32(build.frame + HitObjectBuild::kOldF20, c.f[20]);
    build.object = self;
    if (!build.build_base() || !build.build_attack()) return true;
    build.finish();
    return HitObjectBuild::kFrame.close(c);
}

// fighter_stop_moving_002A6550(a0 = luchador): lo deja quieto: su velocidad queda en (0, 0, 0).
bool fighter_stop_moving_002A6550(Cpu &c) {
    constexpr std::uint32_t kFrame = 16u;
    li(c, sp, reg(c, sp) - kFrame);
    stand_still(c, reg(c, a0), reg(c, sp));
    cost(c, 12);
    return leave(c, kFrame);
}

// fighter_refresh_figure_002A69A0(a0 = luchador): despues de moverlo, acomoda la figura y los efectos que lleva colgados.
bool fighter_refresh_figure_002A69A0(Cpu &c, std::uint32_t depth) {
    constexpr OriginalFrame kFrame{160u, 64u, 1u};
    constexpr std::uint32_t kPose = 96u;  // en la pila
    const std::uint64_t argument = c.r[a0].d[0];
    std::uint64_t &fighter = c.r[s0].d[0];
    const std::uint32_t frame = kFrame.open(c);
    fighter = argument;
    cost(c, 6);
    if (!refresh_model(c, depth, fighter, frame, kPose, 0x002A69B8u)) return true;
    cost(c, 5);
    return kFrame.close(c);
}

// foot_supports_construct_002A9420(a0 = los dos apoyos, 80 bytes cada uno: luchador::apoyo_a y apoyo_b): sus tres vectores quedan en (0, 0, 0, 1). Devuelve a0. El original lo hace con un bucle que da una
// sola vuelta (el corte 0x002A9470 no se alcanza).
bool foot_supports_construct_002A9420(Cpu &c) {
    constexpr std::uint32_t kSupports = 2u, kSupportBytes = 80u, kFirstVector = 16u, kVectors = 3u, kVectorBytes = 16u;
    const std::uint32_t supports = argument(c, 0);
    for (std::uint32_t i = 0u; i < kSupports; ++i)
        for (std::uint32_t vector = 0u; vector < kVectors; ++vector) store_origin(supports + kSupportBytes * i + kFirstVector + kVectorBytes * vector);
    leave_in_v1(c, word(supports + kSupports * kSupportBytes));
    cost(c, 38);
    return return_self(c);
}

}  // namespace clean
