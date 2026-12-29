// fighter: el piso (golpe contra el suelo, tendido y recuperarse), en C++ comun (etapa 4). Lo incluye overrides.cpp.
//
// El que toca el suelo despues de un lanzamiento pasa por un golpe contra el suelo (acciones 0x500 a 0x504), queda tendido (0x600 o 0x601, segun la postura) y
// se levanta (0x700 o 0x701). Con el boton justo se recupera antes, de pie (0x410 y 0x411).
// Las que no pueden ser corrutinas (tendido cuadro por cuadro, la entrada 0x502 y la reaccion al Big Bang Attack) estan en fighter_ground_clean.cpp.
// Como leer estas funciones: el comienzo de fighter_damage_tasks.cpp.

namespace {

using clean::kByte16984, clean::kMotionByte;

// Las dos posturas en el piso. `back_*`: los puntos de retorno del original.
struct LyingPose {
    std::uint32_t action, motion, back_action, back_motion;
};

// Queda tendido (a0 = luchador). Cuanto tiempo lo pone el golpe (luchador::tiempo_tendido) y lo descuenta fighter_update_lying_00297160.
// MOD-HOOK: quedar tendido: aca empieza. Para que se levante enseguida, poner luchador::tiempo_tendido en 0; para que quede mas, subirlo.
template <LyingPose kPose>
Task fighter_enter_lying(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t fighter_argument = g.arg(0);
    const std::uint32_t fighter = u32(fighter_argument);
    g.cycles(10);
    co_await g.invoke(fn::fighter_set_action_0029E440, kPose.back_action, fighter_argument, estado_accion::tendido, kPose.action, 0);
    g.cycles(5);
    co_await g.invoke(fn::fighter_play_motion_002A6AA0, kPose.back_motion, fighter_argument, kPose.motion, 1, clean::kZero);
    g.write8(fighter + kMotionByte, 0u);
    g.write8(fighter + luchador::puede_resucitar, 0u);
    g.write8(fighter + clean::kByte17104, 1u);
    g.write8(fighter + clean::kLyingRadius, 1u);
    g.write8(fighter + kByte16984, 0u);
    clean::leave_in_v1(c, 1u);
    g.cycles(10);
    co_return c.r[v0].d[0];
}
constexpr auto fighter_enter_lying_0600_00297420 =
    fighter_enter_lying<LyingPose{accion_luchador::tendido, 1110u, 0x00297448u, 0x0029745Cu}>;
constexpr auto fighter_enter_lying_0601_002973B0 =
    fighter_enter_lying<LyingPose{accion_luchador::tendido_sin_vida, 1120u, 0x002973D8u, 0x002973ECu}>;

// fighter_update_ground_hit_00297490(a0 = luchador): un cuadro de los golpes contra el suelo (0x500 a 0x504). Cuando termina el movimiento queda tendido: de
// un 0x500, en la postura 0x600; de 0x501, 0x502 y 0x504, en la 0x601. El 0x503 no esta en la lista: ninguna entrada conocida lo usa.
// MOD-HOOK: proteccion en el golpe contra el suelo: kInvulnerable se renueva en cada cuadro, menos en el 0x504, que se puede seguir pegando.
// MOD-HOOK: rebote contra el suelo: va cuando `finished` es verdadero, en lugar de quedar tendido.
Task fighter_update_ground_hit_00297490(Guest &g) {
    constexpr Float kInvulnerable{f32(10.0f)};
    Cpu &c = *g.c;
    const std::uint64_t fighter_argument = g.arg(0);
    const std::uint32_t fighter = u32(fighter_argument);
    const std::uint32_t action = g.read16(fighter + luchador::accion);
    g.cycles(6);
    if (action != accion_luchador::choca_suelo_4) {
        const std::uint32_t timer = fighter + luchador::tiempo_invulnerable;
        const bool exposed = clean::less(c, g.read_float(timer), kInvulnerable);
        clean::leave_in_f0(c, kInvulnerable);
        if (exposed) g.write_float(timer, kInvulnerable);
        g.cycles(exposed ? 8 : 7);
    }
    clean::clear_requests(fighter);
    g.write8(fighter + clean::kLyingRadius, 1u);
    const std::uint32_t finished = g.read8(fighter + luchador::animacion_terminada);
    clean::leave_in_v1(c, finished);
    g.cycles(10);
    if (finished == 0u) {
        g.cycles(3);
        co_return c.r[v0].d[0];
    }

    // Los mira en este orden, a 3 ciclos cada uno.
    g.cycles(4);
    for (const std::uint32_t hit : {0x501u, accion_luchador::choca_suelo_4, 0x502u}) {
        if (action == hit) {
            g.cycles(2);
            co_await g.invoke(fn::fighter_enter_lying_0601_002973B0, 0x00297544u, fighter_argument);
            g.cycles(3);
            co_return c.r[v0].d[0];
        }
        g.cycles(3);
    }
    clean::leave_in_v1(c, accion_luchador::choca_suelo_0);
    g.cycles(2);
    if (action != accion_luchador::choca_suelo_0) {
        g.cycles(2);
        co_return c.r[v0].d[0];
    }
    co_await g.invoke(fn::fighter_enter_lying_0600_00297420, 0x00297534u, fighter_argument);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// fighter_try_ground_recovery_00298100(a0 = luchador): al tocar el suelo, se recupera de pie en lugar de golpearse? Devuelve 1 si entro en la recuperacion. La
// llaman las entradas a los golpes contra el suelo 0x500 y 0x501. Hace falta tener vida, llevar en el aire mas de dato::tiempo_accion_recuperacion cuadros (15) y que lo
// pida el control: su metodo contesta 2 (accion 0x411), 1 (0x410) o 0.
// MOD-HOOK: recuperacion al caer: bajar dato::tiempo_accion_recuperacion permite recuperarse antes; vale para jugador y maquina.
// MOD-HOOK: para que cueste cosmo o medidor, mirarlo donde se compara `asked`, antes de entrar a la recuperacion.
Task fighter_try_ground_recovery_00298100(Guest &g) {
    constexpr std::uint32_t kAskRecoveryMethod = 216u;  // de la tabla virtual del control
    Cpu &c = *g.c;
    const std::uint64_t fighter_argument = g.arg(0);
    const std::uint32_t fighter = u32(fighter_argument);

    const bool dead = clean::less_or_equal(c, g.read_float(fighter + luchador::estado_vida), clean::kZero);
    clean::leave_in_f0(c, clean::kZero);
    g.cycles(10);
    if (dead) {
        g.cycles(6);
        co_return 0u;
    }
    const Float minimum = Guest::from_int(g.read16(dato::tiempo_accion_recuperacion));
    const bool too_soon = clean::less_or_equal(c, g.read_float(fighter + luchador::tiempo_accion), minimum);
    clean::leave_in_f0(c, minimum);
    g.cycles(10);
    if (too_soon) {
        g.cycles(6);
        co_return 0u;
    }
    const std::uint32_t control = g.read32(fighter + luchador::control);
    g.cycles(3);
    if (control == 0u) {
        g.cycles(6);
        co_return 0u;
    }

    const std::uint32_t ask = g.read32(g.read32(control + control_peleador::tabla_virtual) + kAskRecoveryMethod);
    g.cycles(4);
    const std::uint32_t asked = u32((co_await g.invoke(ask, 0x00298188u, control)).v0 & 0xFFFFu);
    g.cycles(4);
    if (asked == 2u) {
        g.cycles(2);
        co_await g.invoke(fn::fighter_enter_ground_recovery_0411_00297F00, 0x002981CCu, fighter_argument);
        g.cycles(7);
        co_return 1u;
    }
    g.cycles(3);
    if (asked == 1u) {
        g.cycles(2);
        co_await g.invoke(fn::fighter_enter_ground_recovery_0410_00298000, 0x002981BCu, fighter_argument);
        g.cycles(8);
        co_return 1u;
    }
    clean::leave_in_v1(c, asked);
    g.cycles(asked == 0u ? 8 : 9);
    co_return 0u;
}

// Las dos recuperaciones, una por cada boton (fighter_try_ground_recovery_00298100). `invulnerable`: el dato con su proteccion. `back_*` y `protected_loop`: los
// puntos de retorno del original.
struct GroundRecovery {
    std::uint32_t action, invulnerable;
    std::uint32_t back_sound, back_action, back_motion, protected_loop, back_effect;
};

// Se recupera de pie al tocar el suelo (a0 = luchador): suena, suelta un efecto y queda unos cuadros invulnerable. luchador::puede_resucitar queda en 0
// hasta la accion siguiente.
// MOD-HOOK: proteccion al recuperarse: dato::recuperacion_1_tiempo_invulnerable y recuperacion_2_tiempo_invulnerable (10 cuadros cada una). Solo la sube: si ya
// MOD-HOOK: tenia mas, queda la que tenia. En 0, la borra.
template <GroundRecovery kRecovery>
Task fighter_enter_ground_recovery(Guest &g) {
    constexpr std::uint32_t kSound = 43u, kMotion = 190u;
    constexpr std::uint32_t kEffectNode = 1u, kEffect = 47u;
    Cpu &c = *g.c;
    const std::uint64_t fighter_argument = g.arg(0);
    const std::uint32_t fighter = u32(fighter_argument);

    clean::reset_time_scale(fighter);
    g.cycles(12);
    co_await g.invoke(fn::fighter_play_common_sound_002A74B0, kRecovery.back_sound, fighter_argument, kSound, 0);
    g.cycles(7);
    co_await g.invoke(fn::fighter_set_action_0029E440, kRecovery.back_action, fighter_argument, estado_accion::desplazamiento, kRecovery.action, 0);
    g.cycles(5);
    co_await g.invoke(fn::fighter_play_motion_002A6AA0, kRecovery.back_motion, fighter_argument, kMotion, 0, clean::kZero);

    const Float protection = Guest::from_int(g.read16(kRecovery.invulnerable));
    g.write8(fighter + luchador::puede_resucitar, 0u);
    g.cycles(12);
    if (clean::extend_invulnerable(g, fighter, protection)) co_await g.loop(kRecovery.protected_loop);
    g.cycles(6);
    co_await g.invoke(fn::fighter_spawn_node_contact_effect_002A18F0, kRecovery.back_effect, fighter_argument, kEffectNode, kEffect, 0, 0);
    g.cycles(5);
    co_return c.r[v0].d[0];
}
constexpr auto fighter_enter_ground_recovery_0411_00297F00 = fighter_enter_ground_recovery<GroundRecovery{
    accion_luchador::recuperacion_2, dato::recuperacion_2_tiempo_invulnerable, 0x00297F30u, 0x00297F4Cu, 0x00297F60u, 0x00297FC0u, 0x00297FD8u}>;
constexpr auto fighter_enter_ground_recovery_0410_00298000 = fighter_enter_ground_recovery<GroundRecovery{
    accion_luchador::recuperacion_1, dato::recuperacion_1_tiempo_invulnerable, 0x00298030u, 0x0029804Cu, 0x00298060u, 0x002980C0u, 0x002980D8u}>;

// Cuando termina cada recuperacion: los cuadros que le quedan al movimiento y con cuantos se mezcla con el de reposo. Los demas son los puntos de retorno del original.
struct RecoveryEnd {
    std::uint32_t frames_left, blend;
    std::uint32_t back_near_end, back_idle, idle;
};
// Actualizacion de las dos recuperaciones (a0 = luchador): cuando el movimiento esta por terminar, queda quieto.
// MOD-HOOK: cuanto dura la recuperacion: con dato::recuperacion_1_cuadros_al_terminar y recuperacion_2_cuadros_al_terminar mas altos termina antes.
template <RecoveryEnd kEnd>
Task fighter_update_ground_recovery(Guest &g) {
    constexpr Float kIdleBlendFrames{f32(4.0f)};
    Cpu &c = *g.c;
    const std::uint64_t fighter_argument = g.arg(0);
    g.cycles(14);
    const bool near_end = co_await g.invoke(fn::fighter_blend_out_near_end_0029DFB0, kEnd.back_near_end, fighter_argument, Guest::from_int(g.read16(kEnd.frames_left)),
                                            g.read_float(kEnd.blend)) != 0u;
    g.cycles(2);
    if (near_end) {
        g.cycles(5);
        co_await g.invoke(fn::fighter_enter_idle_0100_0029DE50, kEnd.back_idle, fighter_argument, 0, kIdleBlendFrames);
        g.cycles(2);
        co_await g.loop(kEnd.idle);
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}
constexpr auto fighter_update_ground_recovery_0411_00297DE0 =
    fighter_update_ground_recovery<RecoveryEnd{dato::recuperacion_2_cuadros_al_terminar, dato::recuperacion_2_mezcla_reposo, 0x00297E34u, 0x00297E58u, 0x00297E3Cu}>;
constexpr auto fighter_update_ground_recovery_0410_00297E70 =
    fighter_update_ground_recovery<RecoveryEnd{dato::recuperacion_1_cuadros_al_terminar, dato::recuperacion_1_mezcla_reposo, 0x00297EC4u, 0x00297EE8u, 0x00297ECCu}>;

}  // namespace
