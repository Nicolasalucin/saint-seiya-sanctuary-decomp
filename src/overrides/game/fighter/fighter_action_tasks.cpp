// fighter: las entradas a un ataque, una tecnica, el Big Bang Attack y dos acciones de escena, y el reparto de cada accion a su rutina, en C++ comun (etapa 4). Lo incluye
// overrides.cpp.
//
// El control o la maquina piden el ataque; estas funciones dicen si se puede y ponen la accion (0x200, 0x800 a 0x805). Que golpe sale lo dice luchador::variante.
// Como leer estas funciones: el comienzo de fighter_damage_tasks.cpp.

namespace {

constexpr std::uint32_t kMayStart = 16914u;  // en este cuadro se puede pedir un Big Bang Attack: lo borra el reparto y lo lee fighter_big_bang_requested_00292D00

// ---- Atacar ----

// fighter_enter_attack_0200_00296E60(a0 = luchador): empieza un ataque (accion 0x200). Apoya los pies, busca un rival si no tenia y se da vuelta hacia el. Tambien
// cierra la ventana para encadenar: la vuelven a abrir los datos del movimiento.
// MOD-HOOK: empezar cualquier ataque comun: aca. Que cueste cosmo, que no gire hacia el rival (kFullTurn) o que arranque protegido van en esta funcion.
Task fighter_enter_attack_0200_00296E60(Guest &g) {
    constexpr std::uint32_t kFirstVariant = 1u, kNoWindow = 0xFFFFu;
    constexpr Float kFullTurn{f32(1.0f)};
    Cpu &c = *g.c;
    const std::uint64_t fighter_argument = g.arg(0);
    const std::uint32_t fighter = u32(fighter_argument);

    g.cycles(8);
    co_await g.invoke(fn::fighter_set_action_0029E440, 0x00296E80u, fighter_argument, estado_accion::ataque, accion_luchador::ataque, kFirstVariant);
    clean::plant_feet(fighter);
    const bool alone = g.read32(fighter + luchador::rival) == 0u;
    g.cycles(8);
    if (alone) {
        g.cycles(2);
        co_await g.invoke(fn::fighter_pick_near_rival_0029F140, 0x00296ED0u, fighter_argument);
        g.cycles(2);
        co_await g.loop(0x00296EA4u);
    } else {
        g.cycles(1);
    }
    g.cycles(3);
    co_await g.invoke(fn::fighter_turn_to_rival_usual_angle_0029F3F0, 0x00296EB0u, fighter_argument, kFullTurn);
    g.write16(fighter + luchador::ventana_tipo, kNoWindow);
    g.write32(fighter + luchador::ventana_tiempo, 0u);
    g.write8(fighter + luchador::ventana_acertada, 0u);
    g.write8(fighter + luchador::ventana_recien_abierta, 0u);
    clean::leave_in_v1(c, ~std::uint64_t{0});
    g.cycles(10);
    co_return c.r[v0].d[0];
}

// ---- Las tecnicas ----

// fighter_enter_technique_00295510(a0 = luchador, a1 = accion, de 0x801 a 0x805): empieza esa tecnica. Devuelve 1 si pudo. Los ids 29 en adelante no tienen tecnicas.
// MOD-HOOK: quien puede usar una tecnica: el grupo del personaje, su casilla en kTechniqueSlots (distinta de 0; la llena la carga del personaje) y
// MOD-HOOK: luchador::tecnicas_bloqueadas. Un costo de cosmo o de medidor va despues de esas tres preguntas.
Task fighter_enter_technique_00295510(Guest &g) {
    constexpr std::uint32_t kTechniqueSlots = 17624u;  // un byte por tecnica: la 1 en +17625
    constexpr std::uint32_t kFirstVariant = 1u;
    constexpr Float kFullTurn{f32(1.0f)};
    Cpu &c = *g.c;
    const std::uint64_t fighter_argument = g.arg(0);
    const std::uint32_t fighter = u32(fighter_argument), action = u16(g.arg(1)), status = fighter + luchador::estado;

    const std::uint32_t character = g.read16(fighter + luchador::id_personaje);
    clean::leave_in_v1(c, character);
    g.cycles(11);
    const std::uint32_t group = clean::character_group(c, character);
    if (group == 0u) co_await g.loop(0x00295554u);
    g.cycles(3);
    bool allowed = group == 0u;
    if (allowed) {
        allowed = g.read8(fighter + kTechniqueSlots + u16(action - accion_luchador::big_bang_attack)) != 0u;
        g.cycles(9);
    }
    if (allowed) {
        const std::uint32_t big_bang_attack = g.read16(reg(c, gp) - gp_::valor_accion_big_bang_attack);
        allowed = action != big_bang_attack;
        clean::leave_in_v1(c, big_bang_attack);
        g.cycles(4);
    }
    if (allowed) {
        allowed = g.read8(fighter + luchador::tecnicas_bloqueadas) == 0u;
        g.cycles(3);
    }
    if (!allowed) {
        g.cycles(8);
        co_return 0u;
    }

    const bool alone = g.read32(fighter + luchador::rival) == 0u;
    g.cycles(3);
    if (alone) {
        g.cycles(2);
        co_await g.invoke(fn::fighter_pick_near_rival_0029F140, 0x00295640u, fighter_argument);
        g.cycles(2);
    }
    // Lo mismo que reset_time_scale, pero aca el original puede cambiar de hilo despues de la primera escritura.
    g.write32(fighter + luchador::duracion_escala_tiempo, 0u);
    if (alone) {
        co_await g.loop(0x002955B0u);
    } else {
        g.cycles(1);
    }
    g.write32(fighter + luchador::escala_tiempo_pedida, 0u);
    g.write8(fighter + luchador::escala_tiempo_aplicada, 0u);
    g.write_float(fighter + luchador::escala_tiempo, clean::kOne);
    g.cycles(10);
    co_await g.invoke(fn::fighter_set_action_0029E440, 0x002955D8u, fighter_argument, estado_accion::ataque, u64(i64(i16(action))), kFirstVariant);
    g.cycles(4);
    co_await g.invoke(fn::fighter_turn_to_rival_usual_angle_0029F3F0, 0x002955E8u, fighter_argument, kFullTurn);
    g.cycles(2);
    co_await g.invoke(fn::fighter_snap_ground_update_matrices_002A3B70, 0x002955F0u, fighter_argument);
    g.write16(fighter + luchador::golpes_seguidos, 0u);
    clean::plant_feet(fighter);

    // Con nivel de cosmo 2 o mas suma puntos en el registro de la pelea.
    g.cycles(8);
    const bool scores = co_await g.invoke(fn::fighter_has_halfword_82_above_one_002B4340, 0x00295610u, status) != 0u;
    g.cycles(2);
    if (scores) {
        const std::uint32_t points = g.read16(dato::puntos_por_tecnica);
        g.cycles(4);
        co_await g.invoke(fn::combat_stats_add_to_valid_total_003B5340, 0x00295628u, fighter + luchador::registro_combate, points);
    }
    g.cycles(8);
    co_return 1u;
}

// Un cuadro de una tecnica (a0 = luchador). El primero elige el golpe: la entrada kTechnique de las pistas del movimiento. Los que siguen son un ataque comun.
// `back_*`: los puntos de retorno del original.
// MOD-HOOK: las tecnicas quitan vida aunque se bloqueen: ataque_quita_vida_en_guardia se pone en 1 en cada cuadro. En 0, se bloquean como un golpe comun.
struct TechniqueReturns {
    std::uint32_t back_tracks, back_variant, back_attack;
};
template <std::uint32_t kTechnique, TechniqueReturns kAt>
Task fighter_update_technique(Guest &g) {
    constexpr std::uint32_t kStep = 16916u;  // 0 al entrar a la accion (fighter_set_action_0029E440), 1 con el golpe elegido
    constexpr std::uint32_t kChoose = 0u, kAttack = 1u;
    Cpu &c = *g.c;
    const std::uint64_t fighter_argument = g.arg(0);
    const std::uint32_t fighter = u32(fighter_argument), tracks = fighter + luchador::pistas_movimiento;

    g.write8(fighter + luchador::estado + estado_luchador::ataque_quita_vida_en_guardia, 1u);
    const std::uint32_t step = g.read16(fighter + kStep);
    clean::leave_in_v1(c, step);
    g.cycles(8);
    if (step == kAttack) {
        g.cycles(2);
        co_await g.invoke(fn::fighter_update_attack_0200_00296E40, kAt.back_attack, fighter_argument);
    } else if (step == kChoose) {
        g.cycles(kTechnique == 1u ? 4 : 5);
        co_await g.invoke(fn::effect_slots_init_12_records_0028E700, kAt.back_tracks, tracks, kTechnique);
        g.cycles(3);
        const std::uint64_t variant = co_await g.invoke(fn::get_next_entry_half_6_if_kind_0_or_1_0028E660, kAt.back_variant, tracks, kTechnique);
        g.write16(fighter + luchador::variante, u32(variant));
        const std::uint32_t next = g.read16(fighter + kStep) + 1u;
        g.write16(fighter + kStep, next);
        clean::leave_in_v1(c, next);
        g.cycles(5);
    } else {
        g.cycles(3);
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}
constexpr auto fighter_update_technique_0801_002954A0 = fighter_update_technique<1u, TechniqueReturns{0x002954D8u, 0x002954E4u, 0x00295500u}>;
constexpr auto fighter_update_technique_0802_00295420 = fighter_update_technique<2u, TechniqueReturns{0x0029545Cu, 0x00295468u, 0x00295484u}>;
constexpr auto fighter_update_technique_0803_00295370 = fighter_update_technique<3u, TechniqueReturns{0x002953ACu, 0x002953B8u, 0x002953D4u}>;
constexpr auto fighter_update_technique_0804_002952F0 = fighter_update_technique<4u, TechniqueReturns{0x0029532Cu, 0x00295338u, 0x00295354u}>;
constexpr auto fighter_update_technique_0805_00295270 = fighter_update_technique<5u, TechniqueReturns{0x002952ACu, 0x002952B8u, 0x002952D4u}>;

// ---- El Big Bang Attack ----

// fighter_enter_bba_0800_00292B50(a0 = luchador): si hay un Big Bang Attack pedido y se puede, lo empieza (accion 0x800). Devuelve 1 si empezo. Las acciones desde
// las que se puede lanzar la llaman en cada cuadro, y con eso solo ya queda anotado (kMayStart) que en este cuadro se puede pedir.
// MOD-HOOK: quien puede lanzarlo: luchador::bba_personaje distinto de -1, luchador::tecnicas_bloqueadas en 0 y que la camara no este ya en otro Big Bang Attack.
// MOD-HOOK: Lo que cuesta no se cobra aca; se anota el cosmo que tenia en estado_luchador::cosmo_al_iniciar_bba.
Task fighter_enter_bba_0800_00292B50(Guest &g) {
    constexpr std::uint32_t kNoCharacter = 0xFFFFu, kVariant = 5u;
    constexpr Float kFullTurn{f32(1.0f)};
    Cpu &c = *g.c;
    const std::uint64_t fighter_argument = g.arg(0);
    const std::uint32_t fighter = u32(fighter_argument), tracks = fighter + luchador::pistas_movimiento, stats = fighter + luchador::registro_combate;

    g.write8(fighter + kMayStart, 1u);
    bool allowed = g.read16(clean::current_combat(c) + combate::camara_pelea + camara_pelea::modo) != modo_camara::big_bang_attack;
    g.cycles(13);
    if (allowed) {
        allowed = g.read16(fighter + luchador::bba_personaje) != kNoCharacter;
        g.cycles(3);
    }
    if (allowed) {
        allowed = g.read8(fighter + luchador::tecnicas_bloqueadas) == 0u;
        g.cycles(3);
    }
    std::int32_t which = -1;  // cual de sus Big Bang Attacks, desde 0; negativo: ninguno
    if (allowed) {
        const std::uint32_t requested = g.read16(fighter + luchador::bba_pedido);  // desde 1; 0: no hay pedido
        if (requested != 0u) which = i16(requested - 1u);
        g.cycles(requested != 0u ? 6 : 3);
    }
    g.cycles(4);
    if (which < 0) {
        clean::leave_in_v1(c, word(u32(which)));
        g.cycles(5);
        co_return 0u;
    }

    clean::clear_requests(fighter);
    const bool alone = g.read32(fighter + luchador::rival) == 0u;
    g.cycles(8);
    if (alone) {
        g.cycles(2);
        co_await g.invoke(fn::fighter_pick_near_rival_0029F140, 0x00292C80u, fighter_argument);
        g.cycles(2);
        co_await g.loop(0x00292BE8u);
    } else {
        g.cycles(1);
    }
    g.cycles(4);
    co_await g.invoke(fn::fighter_set_action_0029E440, 0x00292BF8u, fighter_argument, estado_accion::ataque, accion_luchador::big_bang_attack, kVariant);
    g.cycles(4);
    co_await g.invoke(fn::fighter_turn_to_rival_usual_angle_0029F3F0, 0x00292C08u, fighter_argument, kFullTurn);
    g.write16(fighter + luchador::golpes_seguidos, 0u);
    clean::plant_feet(fighter);
    g.write16(fighter + luchador::bba_variante, u32(which));
    g.cycles(10);
    co_await g.invoke(fn::effect_slots_init_12_records_0028E700, 0x00292C30u, tracks, 0);
    g.cycles(3);
    const std::uint64_t variant = co_await g.invoke(fn::get_next_entry_half_6_if_kind_0_or_1_0028E660, 0x00292C3Cu, tracks, 0);
    g.write16(fighter + luchador::variante, u32(variant));
    const std::uint32_t camera = clean::current_combat(c) + combate::camara_pelea;
    g.cycles(5);
    co_await g.invoke(fn::fight_camera_start_bba_00285FE0, 0x00292C50u, camera, fighter_argument);
    const std::uint32_t points = g.read16(dato::puntos_por_big_bang_attack);
    g.cycles(4);
    co_await g.invoke(fn::combat_stats_add_to_valid_total_003B5340, 0x00292C60u, stats, points);
    g.cycles(2);
    const Float cosmo = (co_await g.invoke(fn::get_float_96_or_default_200_002B4550, 0x00292C68u, fighter + luchador::estado)).f0;
    g.write_float(fighter + luchador::estado + estado_luchador::cosmo_al_iniciar_bba, cosmo);
    g.cycles(8);
    co_return 1u;
}

// ---- Dos acciones de escena ----

// fighter_enter_action_0004_0029E310(a0 = luchador): se para a hablar al terminar la carrera entre casas (accion 4).
Task fighter_enter_action_0004_0029E310(Guest &g) {
    constexpr std::uint32_t kMotionTalk = 2120u;
    constexpr Float kBlend{f32(5.0f)};
    Cpu &c = *g.c;
    const std::uint64_t fighter_argument = g.arg(0);
    const std::uint32_t fighter = u32(fighter_argument);

    g.cycles(10);
    co_await g.invoke(fn::fighter_set_action_0029E440, 0x0029E338u, fighter_argument, estado_accion::aparte, accion_luchador::fin_carrera, 0);
    g.cycles(6);
    co_await g.invoke(fn::fighter_play_motion_002A6AA0, 0x0029E350u, fighter_argument, kMotionTalk, 1, kBlend);
    clean::plant_feet(fighter);
    clean::leave_in_v1(c, 1u);
    g.cycles(9);
    co_return c.r[v0].d[0];
}

// fighter_enter_vanish_0B00_00293E80(a0 = luchador): empieza a desvanecerse (accion 0xB00), como hacen al perder los ids 29 en adelante. No cambia de movimiento.
// MOD-HOOK: quien se desvanece en lugar de quedar en el piso lo decide quien la llama; lo que se borra al empezar esta en fighter_reset_after_vanish_00293EE0.
Task fighter_enter_vanish_0B00_00293E80(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t fighter_argument = g.arg(0);
    const std::uint32_t fighter = u32(fighter_argument);

    clean::reset_time_scale(fighter);
    g.cycles(15);
    co_await g.invoke(fn::fighter_set_action_0029E440, 0x00293EBCu, fighter_argument, estado_accion::aparte, accion_luchador::desvanecerse, 0);
    g.write8(fighter + clean::kByte16984, 0u);
    g.cycles(3);
    co_await g.invoke(fn::fighter_reset_after_vanish_00293EE0, 0x00293EC8u, fighter_argument);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// ---- El reparto: de la accion a la rutina que la actualiza ----

// Una accion, su rutina (0: ninguna) y la direccion a la que vuelve. El orden es el de las comparaciones del original, y de el dependen los ciclos.
struct ActionRoute { std::uint32_t action, routine, back; };
constexpr ActionRoute kActionRoutes[] = {
    {0xF01u, 0u, 0u},  // nada
    {0xF00u, 0u, 0u},  // nada
    {accion_luchador::guion_orden_1, fn::fighter_update_scripted_0D03_00292FF0, 0x0029EFE4u},
    {accion_luchador::guion_orden_4, fn::fighter_update_scripted_0D02_002933E0, 0x0029EFD4u},
    {accion_luchador::guion_orden_3, fn::fighter_update_scripted_fall_0D01_002938F0, 0x0029EFC4u},
    {accion_luchador::guion_orden_2, 0u, 0u},  // se resuelve en la corrutina
    {accion_luchador::sigue_curva, fn::fighter_update_follow_curve_0C00_00293AA0, 0x0029EF70u},
    {accion_luchador::desvanecerse, fn::fighter_update_vanish_0B00_00293DB0, 0x0029EF60u},
    {accion_luchador::escena_bba_victima, 0u, 0u},  // nada
    {accion_luchador::escena_bba_atacante, 0u, 0u},  // nada
    {accion_luchador::revive, fn::fighter_update_revive_0901_002941E0, 0x0029EF50u},
    {accion_luchador::aura_cosmo, fn::fighter_update_aura_0900_00294A50, 0x0029EF40u},
    {accion_luchador::tecnica_5, fn::fighter_update_technique_0805_00295270, 0x0029EF30u},
    {accion_luchador::tecnica_4, fn::fighter_update_technique_0804_002952F0, 0x0029EF20u},
    {accion_luchador::tecnica_3, fn::fighter_update_technique_0803_00295370, 0x0029EF10u},
    {accion_luchador::tecnica_2, fn::fighter_update_technique_0802_00295420, 0x0029EF00u},
    {accion_luchador::tecnica_1, fn::fighter_update_technique_0801_002954A0, 0x0029EEF0u},
    {accion_luchador::big_bang_attack, fn::fighter_update_bba_0800_00292B30, 0x0029EEE0u},
    {accion_luchador::levantarse_sin_vida, fn::fighter_update_get_up_00296FE0, 0x0029EED0u},
    {accion_luchador::levantarse, fn::fighter_update_get_up_00296FE0, 0x0029EED0u},
    {accion_luchador::tendido_sin_vida, fn::fighter_update_lying_00297160, 0x0029EEC0u},
    {accion_luchador::tendido, fn::fighter_update_lying_00297160, 0x0029EEC0u},
    {accion_luchador::choca_suelo_4, fn::fighter_update_ground_hit_00297490, 0x0029EEB0u},
    {0x502u, fn::fighter_update_ground_hit_00297490, 0x0029EEB0u},
    {0x501u, fn::fighter_update_ground_hit_00297490, 0x0029EEB0u},
    {accion_luchador::choca_suelo_0, fn::fighter_update_ground_hit_00297490, 0x0029EEB0u},
    {accion_luchador::recuperacion_2, fn::fighter_update_ground_recovery_0411_00297DE0, 0x0029EEA0u},
    {accion_luchador::recuperacion_1, fn::fighter_update_ground_recovery_0410_00297E70, 0x0029EE90u},
    {accion_luchador::lanzado_por_objeto, fn::fighter_update_airborne_040A_002981F0, 0x0029EE80u},
    {0x409u, fn::fighter_update_airborne_0409_00298500, 0x0029EE70u},
    {0x408u, fn::fighter_update_airborne_0408_00298560, 0x0029EE60u},
    {0x407u, fn::fighter_update_airborne_0407_00298750, 0x0029EE50u},
    {0x406u, 0u, 0u},  // se resuelve en la corrutina
    {0x405u, fn::fighter_update_airborne_0405_002987C0, 0x0029EDFCu},
    {0x404u, fn::fighter_update_airborne_0404_00298820, 0x0029EDECu},
    {accion_luchador::choca_pared, fn::fighter_update_airborne_wall_hit_0403_00298670, 0x0029EDDCu},
    {0x402u, fn::fighter_update_airborne_0402_00298870, 0x0029EDCCu},
    {0x401u, fn::fighter_update_airborne_0401_002988E0, 0x0029EDBCu},
    {accion_luchador::lanzado_0, fn::fighter_update_airborne_0400_00298950, 0x0029EDACu},
    {accion_luchador::desplome, fn::fighter_update_stagger_0308_002999A0, 0x0029ED9Cu},
    {accion_luchador::tambaleo_10, fn::fighter_update_stagger_002998B0, 0x0029ED8Cu},
    {accion_luchador::tambaleo_9, fn::fighter_update_stagger_002998B0, 0x0029ED8Cu},
    {accion_luchador::tambaleo_7, fn::fighter_update_stagger_002998B0, 0x0029ED8Cu},
    {accion_luchador::tambaleo_6, fn::fighter_update_stagger_002998B0, 0x0029ED8Cu},
    {accion_luchador::tambaleo_5, fn::fighter_update_stagger_002998B0, 0x0029ED8Cu},
    {accion_luchador::tambaleo_4, fn::fighter_update_stagger_002998B0, 0x0029ED8Cu},
    {accion_luchador::agarrado, fn::fighter_update_stagger_002998B0, 0x0029ED8Cu},
    {accion_luchador::tambaleo_2, fn::fighter_update_stagger_002998B0, 0x0029ED8Cu},
    {accion_luchador::tambaleo_1, fn::fighter_update_stagger_002998B0, 0x0029ED8Cu},
    {accion_luchador::tambaleo_0, fn::fighter_update_stagger_002998B0, 0x0029ED8Cu},
    {accion_luchador::ataque, fn::fighter_update_attack_0200_00296E40, 0x0029ED7Cu},
    {accion_luchador::caminar_maquina, fn::fighter_update_ai_walk_0113_0029CEF0, 0x0029ED6Cu},
    {accion_luchador::guardia_rota, fn::fighter_update_guard_break_0112_0029AB00, 0x0029ED5Cu},
    {accion_luchador::guardia_justa, fn::fighter_update_just_guard_0111_0029ACB0, 0x0029ED4Cu},
    {accion_luchador::golpe_en_guardia, fn::fighter_update_guard_hit_0110_0029AE20, 0x0029ED3Cu},
    {accion_luchador::guardia, fn::fighter_update_guard_010F_0029AFA0, 0x0029ED2Cu},
    {accion_luchador::aterrizaje, 0u, 0u},  // se resuelve en la corrutina
    {accion_luchador::caida, fn::fighter_update_fall_010D_0029B870, 0x0029ECC4u},
    {accion_luchador::frenada, 0u, 0u},  // se resuelve en la corrutina
    {accion_luchador::carrera, fn::fighter_update_run_010B_0029BC30, 0x0029EC5Cu},
    {accion_luchador::embestida_lateral_arriba, fn::fighter_update_dash_0029C340, 0x0029EC4Cu},
    {accion_luchador::embestida_lateral_abajo, fn::fighter_update_dash_0029C340, 0x0029EC4Cu},
    {accion_luchador::embestida_atras, fn::fighter_update_dash_0029C340, 0x0029EC4Cu},
    {accion_luchador::embestida_adelante, fn::fighter_update_dash_0029C340, 0x0029EC4Cu},
    {accion_luchador::paso_lateral_arriba, fn::fighter_update_step_0029D0A0, 0x0029EC3Cu},
    {accion_luchador::paso_lateral_abajo, fn::fighter_update_step_0029D0A0, 0x0029EC3Cu},
    {accion_luchador::paso_atras, fn::fighter_update_step_0029D0A0, 0x0029EC3Cu},
    {accion_luchador::paso_adelante, fn::fighter_update_step_0029D0A0, 0x0029EC3Cu},
    {accion_luchador::correr_libre, fn::fighter_update_free_run_0102_0029D6E0, 0x0029EC2Cu},
    {accion_luchador::caminar, fn::fighter_update_walk_0101_0029DA40, 0x0029EC1Cu},
    {accion_luchador::quieto, fn::fighter_update_idle_0100_0029DC70, 0x0029EC0Cu},
    {accion_luchador::medidor_lleno, 0u, 0u},  // se resuelve en la corrutina
    {accion_luchador::derrotado, fn::fighter_update_standing_defeat_0029E1A0, 0x0029EB80u},
    {0x003u, fn::fighter_update_standing_defeat_0029E1A0, 0x0029EB80u},
    {0x002u, fn::fighter_update_standing_defeat_0029E1A0, 0x0029EB80u},
    {0x001u, fn::fighter_update_standing_defeat_0029E1A0, 0x0029EB80u},
    {0x000u, fn::fighter_update_standing_defeat_0029E1A0, 0x0029EB80u},
};
constexpr std::uint32_t kRoutes = u32(std::size(kActionRoutes));

// Lo que tarda el original en encontrar la accion del lugar `place`: tres ciclos por comparacion. Las dos ultimas (0x001 y 0x000) y no encontrarla ahorran uno o dos.
constexpr int search_cycles(std::uint32_t place) {
    const int compared = static_cast<int>(place < kRoutes ? place : kRoutes - 1u);
    return 10 + 3 * compared - (place + 2u == kRoutes ? 1 : place + 1u >= kRoutes ? 2 : 0) + (place == kRoutes ? 1 : 0);
}

// Deja luchador::tiempo_invulnerable en 10 cuadros por lo menos. Devuelve si tuvo que subirlo: ahi el original puede ceder el turno.
bool keep_invulnerable(Guest &g, std::uint32_t fighter) {
    constexpr Float kAtLeast{f32(10.0f)};
    Cpu &c = *g.c;
    const bool raised = clean::less(c, g.read_float(fighter + luchador::tiempo_invulnerable), kAtLeast);
    clean::leave_in_f0(c, kAtLeast);
    g.cycles(7);
    if (raised) {
        g.write_float(fighter + luchador::tiempo_invulnerable, kAtLeast);
        g.cycles(2);
    }
    return raised;
}

// Pasa a quieto mezclando el movimiento durante `blend` cuadros.
Guest::Call back_to_idle(Guest &g, std::uint64_t fighter_argument, std::uint32_t back, Float blend) {
    return g.invoke(fn::fighter_enter_idle_0100_0029DE50, back, fighter_argument, 0u, blend);
}

// fighter_dispatch_action_0029E7C0(a0 = luchador): una vez por cuadro, corre la rutina de la accion en curso y da por vigente el codigo pendiente.
// MOD-HOOK: que rutina atiende cada accion: kActionRoutes. Una accion que no esta en la tabla no hace nada: para agregar una, ponerla al final.
Task fighter_dispatch_action_0029E7C0(Guest &g) {
    constexpr Float kScriptedBlend{f32(4.0f)};
    Cpu &c = *g.c;
    const std::uint64_t fighter_argument = g.arg(0);
    const std::uint32_t fighter = u32(fighter_argument);
    const auto animation_finished = [&] { return g.read8(fighter + luchador::animacion_terminada) != 0u; };
    const auto blend_at = [&](std::uint32_t address) { return Guest::from_int(g.read16(address)); };

    g.write8(fighter + kMayStart, 0u);
    g.write8(fighter + clean::kByte16990, 1u);
    const std::uint32_t action = g.read16(fighter + luchador::accion);
    std::uint32_t place = 0u;
    while (place < kRoutes && kActionRoutes[place].action != action) ++place;
    g.cycles(search_cycles(place));

    switch (action) {
    case accion_luchador::medidor_lleno: {  // espera a que la camara termine de mostrarlo
        if (keep_invulnerable(g, fighter)) co_await g.loop(0x0029EBA4u);
        const bool showing = g.read16(clean::current_combat(c) + combate::camara_pelea + camara_pelea::modo) == modo_camara::medidor_lleno;
        g.cycles(5);
        if (showing) break;
        g.cycles(10);
        co_await back_to_idle(g, fighter_argument, 0x0029EBFCu, blend_at(dato::medidor_lleno_mezcla_reposo));
        g.cycles(2);
        break;
    }
    case accion_luchador::frenada:
    case accion_luchador::aterrizaje: {
        const bool landing = action == accion_luchador::aterrizaje, finished = animation_finished();
        g.cycles(3);
        if (!finished) break;
        g.cycles(10);
        co_await back_to_idle(g, fighter_argument, landing ? 0x0029ED1Cu : 0x0029ECB4u, blend_at(landing ? dato::aterrizaje_mezcla_reposo : dato::carrera_mezcla_reposo));
        g.cycles(2);
        break;
    }
    case 0x406u: {  // por el aire: pierde lo que tenia cargado y termina tendido
        clean::clear_requests(fighter);
        const bool finished = animation_finished();
        g.cycles(8);
        if (!finished) break;
        g.cycles(7);
        co_await g.invoke(fn::fighter_set_action_0029E440, 0x0029EE40u, fighter_argument, estado_accion::tendido, accion_luchador::tendido_sin_vida, 0);
        g.cycles(2);
        break;
    }
    case accion_luchador::guion_orden_2: {
        if (keep_invulnerable(g, fighter)) co_await g.loop(0x0029EF94u);
        const bool finished = animation_finished();
        g.cycles(3);
        if (!finished) break;
        g.cycles(5);
        co_await back_to_idle(g, fighter_argument, 0x0029EFB4u, kScriptedBlend);
        g.cycles(2);
        break;
    }
    default:
        if (place == kRoutes || kActionRoutes[place].routine == 0u) break;
        g.cycles(2);
        co_await g.invoke(kActionRoutes[place].routine, kActionRoutes[place].back, fighter_argument);
        if (action != accion_luchador::guion_orden_1) g.cycles(2);
        break;
    }

    const std::uint32_t pending_code = g.read16(fighter + luchador::codigo_pendiente);
    clean::leave_in_v1(c, pending_code);
    g.write16(fighter + luchador::codigo_vigente, pending_code);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// ---- La carga del Big Bang Attack ----
//
// Con el boton sostenido la carga sube, dato::bba_carga_por_nivel (60) por nivel, y luchador::bba_pedido dice a que nivel llego: ese es el ataque que sale. Cuantos segundos
// lleva cada nivel es de cada personaje. Si suelta el boton, lo cargado se conserva dato::bba_carga_cuadros_guardada cuadros y despues se pierde. Estas funciones reciben la
// direccion de luchador::bba_personaje, donde empieza la carga (kCharge* en fighter_clean.cpp).

// bba_charge_progress_00292D20(a0 = carga): devuelve en f0 cuanto lleva del nivel en curso, de 0 a 1. Es lo que muestra el HUD. Sin Big Bang Attack, 0.
Task bba_charge_progress_00292D20(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t charge = u32(g.arg(0));

    const std::uint64_t character = u64(i64(i16(g.read16(charge))));
    const bool has_one = i64(character) != -1;
    clean::leave_in_v1(c, character);
    clean::leave_in_f0(c, clean::kZero);
    g.cycles(7);
    if (!has_one) {
        g.cycles(5);
        co_return ~std::uint64_t{0};
    }
    const Float per_level = g.read_float(dato::bba_carga_por_nivel);
    g.cycles(5);
    const Float extra = (co_await g.invoke(fn::forward_to_fmodf_0011D2A0, 0x00292D58u, g.read_float(charge + clean::kChargeAmount), per_level)).f0;
    clean::leave_in_f0(c, g.div(extra, per_level));
    g.cycles(7);
    co_await g.loop(0x00292D3Cu);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

void clear_charge(Guest &g, std::uint32_t charge) {
    g.write32(charge + clean::kChargeAmount, 0u);
    g.write32(charge + clean::kChargeReleased, 0u);
    g.write8(charge + clean::kChargeHeld, 0u);
    g.write8(charge + clean::kChargeWasHeld, 0u);
    g.write16(charge + clean::kChargeLevel, 0u);
}

// bba_charge_tick_00292D80(a0 = carga, f12 = cuadros que pasaron, f13 = rapidez): un cuadro de la carga. Devuelve 1 si acaba de empezar a sostener el boton, 2 si lo sigue
// sosteniendo y 0 si no, o si todavia no llego al primer nivel.
// MOD-HOOK: que tan rapido se carga: f13 (la pone fighter_update_0029FC50; con el efecto 7, mas rapido), y los segundos de cada nivel en dato::bba_segundos_por_nivel.
// MOD-HOOK: que la carga no se pierda al soltar el boton: no llamar a clear_charge cuando vence kChargeReleased.
Task bba_charge_tick_00292D80(Guest &g) {
    constexpr std::uint32_t kLevelsPerCharacter = 7u;  // decimales por personaje en la tabla
    constexpr std::uint64_t kNothing = 0u, kStarted = 1u, kHolding = 2u;
    constexpr Float kFramesPerSecond{f32(60.0f)};
    Cpu &c = *g.c;
    const std::uint32_t charge = u32(g.arg(0));
    const Float elapsed{c.f[12]}, speed{c.f[13]};
    std::uint64_t answer = kNothing;

    const bool has_one = i16(g.read16(charge)) != -1;
    g.cycles(14);
    if (has_one) {
        const bool held = g.read8(charge + clean::kChargeHeld) != 0u;
        g.cycles(3);
        if (held) {
            const Float per_level = g.read_float(dato::bba_carga_por_nivel);
            g.cycles(4);
            const std::uint64_t levels = co_await g.invoke(fn::bba_variant_count_001D8620, 0x00292E20u, g.read16(charge));
            g.cycles(2);
            const Float level_count = clean::unsigned_to_float(g, levels), full = g.mul(g.read_float(dato::bba_carga_por_nivel), level_count);
            const Float amount = g.read_float(charge + clean::kChargeAmount);
            const bool below = clean::less(c, amount, full);
            g.cycles(7);
            if (below) {
                const std::uint32_t character = u32(i32(i16(g.read16(charge)))), level = g.read16(charge + clean::kChargeLevel);
                const Float seconds = g.read_float(dato::bba_segundos_por_nivel + 4u * (character * kLevelsPerCharacter + level));
                const Float per_frame = g.div(per_level, g.mul(kFramesPerSecond, seconds));
                const Float charged = g.mul_add(amount, g.mul(elapsed, per_frame), speed);
                g.write_float(charge + clean::kChargeAmount, charged);
                const bool fits = clean::less_or_equal(c, charged, full);
                g.cycles(fits ? 22 : 24);
                if (!fits) g.write_float(charge + clean::kChargeAmount, full);
                co_await g.loop(0x00292E6Cu);
            }
            const std::uint32_t whole = clean::to_whole(c, g.div(g.read_float(charge + clean::kChargeAmount), per_level)), reached = whole & 0xFFFFu;
            clean::leave_in_f0(c, Float{whole});
            g.write16(charge + clean::kChargeLevel, reached);
            g.write32(charge + clean::kChargeReleased, 0u);
            g.cycles(9);
            if (reached > 0u) {
                answer = g.read8(charge + clean::kChargeWasHeld) == 0u ? kStarted : kHolding;
                g.cycles(5);
            }
            co_await g.loop(0x00292E00u);
        } else {
            const bool has_level = g.read16(charge + clean::kChargeLevel) != 0u;
            g.cycles(3);
            if (has_level) {
                const Float kept = g.read_float(dato::bba_carga_cuadros_guardada), released = g.add(g.read_float(charge + clean::kChargeReleased), elapsed);
                g.write_float(charge + clean::kChargeReleased, released);
                const bool still_kept = clean::less_or_equal(c, released, kept);
                clean::leave_in_f0(c, kept);
                g.cycles(7);
                if (!still_kept) {
                    clear_charge(g, charge);
                    g.cycles(5);
                }
            } else {
                clear_charge(g, charge);
                g.cycles(6);
                co_await g.loop(0x00292E00u);
            }
        }
    }
    const std::uint32_t held_now = g.read8(charge + clean::kChargeHeld);
    clean::leave_in_v1(c, held_now);
    g.write8(charge + clean::kChargeWasHeld, held_now);
    g.cycles(12);
    co_return answer;
}

// fighter_reset_after_vanish_00293EE0(a0 = luchador): lo que pierde al empezar y al terminar de desvanecerse: queda sin vida, con su tiempo en la escala normal y sin golpes
// seguidos. En la carrera entre casas avisa ademas al combate, y si un guion lo habia pedido (banderas_guion, bit 0) la carrera termina.
// MOD-HOOK: que pasa cuando uno de los que se desvanecen ya no esta: aca, al final. kEndsRace es lo que cierra la carrera.
Task fighter_reset_after_vanish_00293EE0(Guest &g) {
    constexpr std::uint32_t kModelMethod = 184u;                     // (modelo, 1); no se sabe que hace
    constexpr std::uint32_t kPerFighter = 140u, kTable = 144u, kMethod = 76u;  // del combate: un objeto por luchador (no se sabe cual), y su metodo (objeto, 1)
    constexpr std::uint32_t kEndsRace = 2239u;                       // del combate, std::uint8_t; lo mira match_check_round_end_00279EF0
    Cpu &c = *g.c;
    const std::uint64_t fighter_argument = g.arg(0);
    const std::uint32_t fighter = u32(fighter_argument);

    clean::reset_time_scale(fighter);
    g.write_float(fighter + luchador::estado_vida, clean::kZero);
    g.write16(fighter + luchador::golpes_seguidos, 0u);
    g.write16(fighter + luchador::golpes_seguidos_dados, 0u);
    g.cycles(21);
    co_await g.invoke(g.read32(g.read32(fighter + luchador::tabla_virtual_base_2) + kModelMethod), 0x00293F34u, fighter + luchador::modelo, 1);
    const bool in_race = g.read8(clean::current_combat(c) + combate::sin_entrada) == 0u;
    g.cycles(4);
    std::uint32_t combat = 0u;
    if (in_race) {
        g.cycles(2);
        const std::uint32_t place = u32(co_await g.invoke(fn::fighter_index_from_half_92_row_002B0BE0, 0x00293F80u, fighter_argument)) & 0xFFFFu;
        const std::uint32_t object = g.read32(clean::current_combat(c) + kPerFighter + 4u * place);
        g.cycles(9);
        co_await g.invoke(g.read32(g.read32(object + kTable) + kMethod), 0x00293FA4u, object, 1);
        g.cycles(2);
        combat = clean::current_combat(c);
        co_await g.loop(0x00293F48u);
    } else {
        combat = clean::current_combat(c);
        g.cycles(1);
    }
    const std::uint32_t no_race = g.read8(combat + combate::sin_entrada);
    clean::leave_in_v1(c, no_race);
    g.cycles(3);
    if (no_race == 0u) {
        const std::uint32_t asked = g.read16(fighter + luchador::banderas_guion) & 1u;
        clean::leave_in_v1(c, asked);
        g.cycles(4);
        if (asked != 0u) {
            g.write8(combat + kEndsRace, 1u);
            g.cycles(2);
        }
        g.write16(fighter + luchador::banderas_guion, 0u);
        g.cycles(3);
    } else {
        g.cycles(1);
    }
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// fighter_update_vanish_0B00_00293DB0(a0 = luchador): un cuadro de desvanecerse (accion 0xB00). Los ids 29 en adelante se van poniendo transparentes durante kFrames cuadros.
// MOD-HOOK: cuanto tarda en desvanecerse: kFrames.
Task fighter_update_vanish_0B00_00293DB0(Guest &g) {
    constexpr std::uint32_t kOpacity = 44u;         // en la pila
    constexpr std::uint32_t kOpacityMethod = 212u;  // del modelo: (modelo, direccion del decimal)
    constexpr Float kFrames{f32(60.0f)};
    Cpu &c = *g.c;
    const std::uint64_t fighter_argument = g.arg(0);
    const std::uint32_t fighter = u32(fighter_argument), opacity = reg(c, sp) + kOpacity;

    const std::uint32_t character = g.read16(fighter + luchador::id_personaje);
    g.cycles(8);
    const std::uint32_t group = clean::character_group(c, character);
    if (group == 0u) co_await g.loop(0x00293DE8u);
    g.cycles(5);
    Float elapsed = g.read_float(fighter + luchador::tiempo_accion);
    if (group != 0u) {
        g.write_float(opacity, g.div(g.sub(kFrames, elapsed), kFrames));
        g.cycles(11);
        co_await g.invoke(g.read32(g.read32(fighter + luchador::tabla_virtual_base_2) + kOpacityMethod), 0x00293E54u, fighter + luchador::modelo, opacity);
        g.cycles(2);
        elapsed = g.read_float(fighter + luchador::tiempo_accion);
        co_await g.loop(0x00293E00u);
    } else {
        g.cycles(1);
    }
    const bool done = !clean::less_or_equal(c, elapsed, kFrames);
    clean::leave_in_v1(c, word(kFrames.bits));
    clean::leave_in_f0(c, kFrames);
    g.cycles(6);
    if (done) {
        g.cycles(2);
        co_await g.invoke(fn::fighter_reset_after_vanish_00293EE0, 0x00293E64u, fighter_argument);
        g.cycles(2);
        co_await g.loop(0x00293E18u);
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// fighter_can_cancel_technique_00296EF0(a0 = luchador): 1 si puede cortar la tecnica que esta haciendo con una embestida o con otra tecnica: el medidor lleno, la tecnica ya en el
// punto en que se puede encadenar y la accion entre 0x801 y 0x805. Un Big Bang Attack (0x800) no se corta. La usan el control del jugador y el de la maquina.
// MOD-HOOK: quien puede cortar una tecnica: sin la pregunta del medidor, todos. Las acciones que se pueden cortar son la lista de is_one_of.
Task fighter_can_cancel_technique_00296EF0(Guest &g) {
    constexpr std::uint32_t kMayChain = 16954u;  // std::uint8_t: lo borra cada movimiento nuevo (kByte16954 en fighter_command_clean.cpp)
    Cpu &c = *g.c;
    const std::uint32_t fighter = u32(g.arg(0));

    g.cycles(8);
    const bool gauge_full = co_await g.invoke(fn::fighter_status_gauge_is_full_002B3D40, 0x00296F10u, fighter + luchador::estado) != 0u;
    g.cycles(2);
    bool may_chain = false, allowed = false;
    if (gauge_full) {
        may_chain = g.read8(fighter + kMayChain) != 0u;
        clean::leave_in_v1(c, 0u);
        g.cycles(may_chain ? 6 : 5);
    }
    if (may_chain) {
        const std::uint32_t action = g.read16(fighter + luchador::accion);
        clean::leave_in_v1(c, action);
        allowed = clean::is_one_of(c, action, {accion_luchador::tecnica_5, accion_luchador::tecnica_4, accion_luchador::tecnica_3, accion_luchador::tecnica_2, accion_luchador::tecnica_1});
        if (allowed) g.cycles(1);
    }
    g.cycles(may_chain && !allowed ? 5 : 6);
    co_return allowed ? 1u : 0u;
}

// ---- Cambiar de accion ----

// fighter_set_action_0029E440(a0 = luchador, a1 = estado_accion, a2 = accion_luchador, a3 = variante): por aca pasa toda accion nueva. Guarda las tres, pone el reloj de la accion en 0 y deja
// como de fabrica lo que cada accion puede cambiar: el primer plano, el Big Bang Attack al impactar, la ventana para encadenar, los apoyos, las velocidades y los choques. El movimiento y la
// proteccion los pone despues quien llama.
// MOD-HOOK: enterarse de que un luchador cambia de accion: aca, con la vieja en luchador::accion (antes de `is_attack`) y la nueva en `action`.
// MOD-HOOK: lo que una accion nueva reinicia: la lista de abajo. Para que algo dure entre acciones, sacarlo de ahi.
Task fighter_set_action_0029E440(Guest &g) {
    constexpr std::uint32_t kStopEffects = 184u, kActionChanged = 72u, kSetOpacity = 212u, kPlace = 44u;  // de tres tablas virtuales: el modelo, el luchador y el objeto que lo acompania
    constexpr std::uint32_t kFullOpacity = 30544u;                                                        // de gp: 1.0
    constexpr std::uint32_t kNone = 0xFFFFu, kSlots = 14u, kSlotsPerTurn = 7u;
    constexpr Float kLowerMargin{f32(-10.0f)}, kUpperMargin{f32(3.0f)}, kFromTheWall{f32(5.0f)};
    constexpr std::uint32_t kOrigin = 96u;  // (0, 0, 0, 1), en la pila
    // Campos del luchador que todavia no tienen nombre seguro.
    constexpr std::uint32_t kPlayerByte = 1064u, kCompanion = 3584u, kCompanionTable = 168u, kActionValues = 16624u;
    constexpr std::uint32_t kByte16913 = 16913u, kStep = 16916u, kStepByte = 16918u, kByte16926 = 16926u, kMayChain = 16954u, kGuardAsked = 16960u, kMuteByte = 16972u;
    constexpr std::uint32_t kThrowValue = 16976u, kThrower = 16980u, kByte16987 = 16987u, kFootValue = 64u, kKeepsVariant = 17620u;
    Cpu &c = *g.c;
    const std::uint64_t fighter_argument = g.arg(0);
    const std::uint32_t fighter = u32(fighter_argument), state = u32(g.arg(1)), action = u32(g.arg(2)), variant = u32(g.arg(3)), stack = reg(c, sp), model = fighter + luchador::modelo;
    const auto method = [&](std::uint32_t table, std::uint32_t slot) { return g.read32(g.read32(fighter + table) + slot); };
    const auto clear = [&](std::initializer_list<std::uint32_t> bytes) {
        for (const std::uint32_t at : bytes) g.write8(fighter + at, 0u);
    };

    g.cycles(15);
    co_await g.invoke(method(luchador::tabla_virtual_base_2, kStopEffects), 0x0029E47Cu, model, 0);
    const bool is_attack = clean::is_one_of(c, g.read16(fighter + luchador::accion),
                                            {accion_luchador::tecnica_5, accion_luchador::tecnica_4, accion_luchador::tecnica_3, accion_luchador::tecnica_2, accion_luchador::tecnica_1,
                                             accion_luchador::big_bang_attack, accion_luchador::ataque});
    if (is_attack) {
        g.cycles(2);
        co_await g.invoke(fn::call_member_method56_001F9F60, 0x0029E4E4u, model);
    }

    g.write16(fighter + luchador::estado_accion, state);
    g.write16(fighter + luchador::accion, action);
    g.write16(fighter + luchador::variante, variant);
    g.write32(fighter + luchador::tiempo_accion, 0u);
    g.write8(fighter + luchador::bandera_pistas_movimiento, 1u);
    clean::clear_closeup_request(fighter);
    clean::leave_in_f0(c, g.read_float(dato::primer_plano_freno_escala_de_fabrica));
    g.write16(fighter + luchador::bba_al_impactar, kNone);
    g.write16(fighter + luchador::ventana_tipo, kNone);
    g.write32(fighter + luchador::ventana_tiempo, 0u);
    clear({luchador::ventana_acertada, luchador::ventana_recien_abierta, luchador::aviso_para_ia});
    g.write8(fighter + kKeepsVariant, 1u);
    g.cycles(38);
    co_await g.invoke(method(luchador::tabla_virtual, kActionChanged), 0x0029E57Cu, fighter_argument);

    g.write16(fighter + kStep, 0u);
    g.write32(fighter + luchador::reloj_efecto, 0u);
    clear({kStepByte, luchador::revivir_onda_lanzada, luchador::revivir_onda_terminada, kByte16926, kByte16926 + 1u});
    g.write8(fighter + luchador::puede_resucitar, 1u);
    g.write_float(fighter + luchador::velocidad_horizontal, clean::kOne);
    g.write_float(fighter + luchador::velocidad_subida, clean::kOne);
    g.cycles(13);
    for (std::uint32_t slot = 0u; slot < kSlots; ++slot) {
        g.write8(fighter + luchador::temporizador_ranuras + slot, 0u);
        if (slot % kSlotsPerTurn != kSlotsPerTurn - 1u) continue;
        g.cycles(32);
        if (slot + 1u < kSlots) co_await g.loop(0x0029E5B0u);
    }
    clear({kMayChain});
    g.cycles(3);
    co_await g.invoke(fn::fighter_clear_three_leading_bytes_0029E7B0, 0x0029E63Cu, fighter + luchador::marca_golpe_conectado);

    g.write16(fighter + luchador::codigo_golpe_en_aire, 1u);
    g.write16(fighter + luchador::bba_variante, kNone);
    g.write16(fighter + clean::kHalf16964, 1u);
    g.write_float(fighter + luchador::escala_animacion, clean::kOne);
    g.write32(fighter + kThrowValue, 0u);
    g.write32(fighter + kThrower, 0u);
    for (const std::uint32_t at : {luchador::suavizar_orientacion, luchador::ataque_agarrable, clean::kByte16984, luchador::detectar_suelo, luchador::bandera_choque_escenario_activo, kByte16913})
        g.write8(fighter + at, 1u);
    clear({kGuardAsked, kMuteByte, luchador::rival_contra_la_pared, luchador::movimiento_suspendido, kByte16987, luchador::estado + estado_luchador::recibe_contraataque});
    g.write_float(fighter + luchador::ajuste_limite_inferior, kLowerMargin);
    g.write_float(fighter + luchador::ajuste_limite_superior, kUpperMargin);
    clear({luchador::apoyo_a, luchador::apoyo_b, luchador::apoyo_a_marca, luchador::apoyo_b_marca, clean::kByte17104, clean::kLyingRadius});
    g.write32(fighter + luchador::apoyo_a + kFootValue, 0u);
    g.write32(fighter + luchador::apoyo_b + kFootValue, 0u);
    g.cycles(35);
    co_await g.invoke(fn::object_init_with_converted_u16_b_003BA410, 0x0029E6C8u, fighter + luchador::parametros_guion);

    // Los personajes que se desvanecen (id 29 en adelante) conservan la opacidad que tenian.
    g.write_float(fighter + clean::kStageRadius, kFromTheWall);
    g.write8(fighter + kPlayerByte, 1u);
    g.cycles(8);
    const bool always_solid = clean::character_group(c, g.read16(fighter + luchador::id_personaje)) == 0u;
    if (always_solid) co_await g.loop(0x0029E700u);
    g.cycles(3);
    if (always_solid) {
        g.cycles(5);
        co_await g.invoke(method(luchador::tabla_virtual_base_2, kSetOpacity), 0x0029E780u, model, reg(c, gp) - kFullOpacity);
        g.cycles(2);
        co_await g.loop(0x0029E710u);
    } else {
        g.cycles(1);
    }
    clean::store_origin(stack + kOrigin);
    const std::uint32_t companion = g.read32(fighter + kCompanion);
    g.cycles(8);
    if (companion != 0u) {
        g.cycles(4);
        co_await g.invoke(g.read32(g.read32(companion + kCompanionTable) + kPlace), 0x0029E740u, companion, stack + kOrigin, clean::kZero);
    }
    const std::uint32_t action_values = g.read32(fighter + kActionValues);
    g.cycles(3);
    if (action_values != 0u) {
        g.cycles(2);
        co_await g.invoke(fn::fighter_action_lookup_value_by_id_003BC7F0, 0x0029E754u, action_values, action & 0xFFFFu);
    }
    clear({luchador::frenar_empuje});
    g.write8(fighter + clean::kByte16984, 1u);
    clean::leave_in_v1(c, 1u);
    g.cycles(11);
    co_return c.r[v0].d[0];
}

// ---- La derrota de pie ----

// fighter_update_standing_defeat_0029E1A0(a0 = luchador): actualizacion de la accion 0x602. Cuando termina de caer queda tendido sin vida (0x601).
Task fighter_update_standing_defeat_0029E1A0(Guest &g) {
    constexpr std::uint32_t kLyingMotion = 1120u;
    constexpr Float kIdleBlend{f32(4.0f)};
    Cpu &c = *g.c;
    const std::uint64_t fighter_argument = g.arg(0);
    const std::uint32_t fighter = u32(fighter_argument);

    g.cycles(6);
    co_await g.invoke(fn::clear_twelve_slot_table_0028F6B0, 0x0029E1B8u, fighter + luchador::pistas_movimiento);
    g.write8(fighter + luchador::bandera_pistas_movimiento, 1u);
    const std::uint32_t finished = g.read8(fighter + luchador::animacion_terminada);
    clean::leave_in_v1(c, finished);
    g.cycles(5);
    if (finished != 0u) {
        const std::uint32_t action = g.read16(fighter + luchador::accion);
        clean::leave_in_v1(c, accion_luchador::derrotado);
        g.cycles(4);
        if (action == accion_luchador::derrotado) {
            g.cycles(7);
            co_await g.invoke(fn::fighter_set_action_0029E440, 0x0029E224u, fighter_argument, estado_accion::tendido, accion_luchador::tendido_sin_vida, 0);
            g.cycles(5);
            co_await g.invoke(fn::fighter_play_motion_002A6AA0, 0x0029E238u, fighter_argument, kLyingMotion, 1, clean::kZero);
            g.write8(fighter + clean::kMotionByte, 0u);
            g.cycles(1);
        } else if (action == 0u) {
            g.cycles(7);
            co_await g.invoke(fn::fighter_enter_idle_0100_0029DE50, 0x0029E200u, fighter_argument, 0, kIdleBlend);
            g.cycles(2);
        } else {
            g.cycles(3);
        }
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

}  // namespace
