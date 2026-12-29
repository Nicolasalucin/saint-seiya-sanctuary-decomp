// fighter: tambaleo y salir despedido, en C++ comun (etapa 4). Lo incluye overrides.cpp.
//
// Un golpe que entra deja a la victima tambaleando (acciones 0x300 a 0x30A) o la manda por el aire (0x400 a 0x40A). Cual de las dos lo deciden
// fighter_start_hit_reaction_002A5C80 y, si se quedo sin vida, fighter_dispatch_heavy_hit_reaction_0029A7B0 (fighter_contact_clean.cpp).
// Las que no pueden ser corrutinas (el desplome y la caida cuadro por cuadro) estan en fighter_stagger_airborne_clean.cpp.
// Como leer estas funciones: el comienzo de fighter_damage_tasks.cpp.

namespace {

using clean::extend_invulnerable, clean::kByte1761, clean::kByte16984, clean::kHalf16964, clean::kMotionByte;
constexpr std::uint32_t kMuteByte = 16972u;  // distinto de 0: sale despedido sin voz

// ---- Tambaleo ----

// fighter_update_stagger_002998B0(a0 = luchador): un cuadro de tambaleo (todos menos el desplome). Termina a los `luchador::duracion_tambaleo` cuadros
// de empezado su movimiento, o cuando el movimiento termina, lo que pase antes; entonces mira al rival y vuelve a quieto. Sin vida espera el final del
// movimiento y pasa a la derrota de pie.
// MOD-HOOK: cuanto dura el tambaleo: duracion_tambaleo, que cada ataque trae en ataque_duracion_tambaleo (dato::ataque_tambaleo_de_fabrica, 20
// MOD-HOOK: cuadros). Un valor mas grande lo alarga. El tope es el largo del movimiento.
// MOD-HOOK: salida del tambaleo: dato::tambaleo_mezcla_reposo (8 cuadros) es la mezcla con quieto. Aca se agrega cualquier otra forma de salir antes.
Task fighter_update_stagger_002998B0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t fighter_argument = g.arg(0);
    const std::uint32_t fighter = u32(fighter_argument);

    const bool dead = clean::less_or_equal(c, g.read_float(fighter + luchador::estado_vida), clean::kZero);
    g.cycles(8);
    if (dead) {
        const std::uint32_t finished = g.read8(fighter + luchador::animacion_terminada);
        clean::leave_in_f0(c, clean::kZero);
        clean::leave_in_v1(c, finished);
        g.cycles(3);
        if (finished == 0u) {
            g.cycles(4);
            co_return c.r[v0].d[0];
        }
        g.cycles(2);
        co_await g.invoke(fn::fighter_enter_standing_defeat_0602_0029E250, 0x002998E4u, fighter_argument);
        g.cycles(5);
        co_return c.r[v0].d[0];
    }

    // Cuadros que le quedan al movimiento cuando se cumple el tambaleo.
    g.cycles(2);
    const Float length = (co_await g.invoke(fn::motion_get_total_frame_count_001520F0, 0x002998F4u, fighter + luchador::reproductor_movimiento)).f0;
    Float left_at_end = g.sub(length, g.read_float(fighter + luchador::duracion_tambaleo));
    const bool longer_than_motion = clean::less(c, left_at_end, clean::kZero);
    if (longer_than_motion) left_at_end = clean::kZero;
    g.cycles(longer_than_motion ? 8 : 7);

    const bool finished = g.read8(fighter + luchador::animacion_terminada) != 0u;
    g.cycles(3);
    if (!finished) {
        g.cycles(3);
        const bool time_up = co_await g.invoke(fn::fighter_blend_out_near_end_0029DFB0, 0x0029992Cu, fighter_argument, left_at_end, left_at_end) != 0u;
        g.cycles(2);
        if (!time_up) {
            g.cycles(4);
            co_return c.r[v0].d[0];
        }
    }
    g.cycles(4);
    co_await g.invoke(fn::fighter_turn_to_rival_usual_angle_0029F3F0, 0x00299944u, fighter_argument, clean::kOne);
    g.cycles(10);
    co_await g.invoke(fn::fighter_enter_idle_0100_0029DE50, 0x00299988u, fighter_argument, 0,
                      Guest::from_int(g.read16(dato::tambaleo_mezcla_reposo)));
    g.cycles(2);
    co_await g.loop(0x002998E4u);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// fighter_update_stagger_0308_002999A0(a0 = luchador): un cuadro del desplome. No se le puede pegar mientras dura; cuando termina el movimiento queda
// tendido en la accion 0x601. A pesar del nombre (tendido_sin_vida), si le queda vida se levanta: lo decide fighter_update_lying_00297160.
// MOD-HOOK: el desplome (0x308): kInvulnerable es la proteccion, que se renueva en cada cuadro. Dura lo que dura su movimiento (1150), sin otro reloj.
// MOD-HOOK: transicion al piso: para que se recupere de pie, llamar aca a fighter_enter_idle_0100_0029DE50 en lugar de poner la accion tendido_sin_vida.
Task fighter_update_stagger_0308_002999A0(Guest &g) {
    constexpr Float kInvulnerable{f32(10.0f)};
    constexpr std::uint32_t kMotionLying = 1120u;
    Cpu &c = *g.c;
    const std::uint64_t fighter_argument = g.arg(0);
    const std::uint32_t fighter = u32(fighter_argument);

    const bool exposed = clean::less(c, g.read_float(fighter + luchador::tiempo_invulnerable), kInvulnerable);
    clean::leave_in_f0(c, kInvulnerable);
    g.cycles(9);
    if (exposed) {
        g.cycles(2);
        g.write_float(fighter + luchador::tiempo_invulnerable, kInvulnerable);
        co_await g.loop(0x002999C4u);
    }
    const std::uint32_t finished = g.read8(fighter + luchador::animacion_terminada);
    clean::leave_in_v1(c, finished);
    g.cycles(3);
    if (finished == 0u) {
        g.cycles(5);
        co_return c.r[v0].d[0];
    }

    g.cycles(7);
    co_await g.invoke(fn::fighter_set_action_0029E440, 0x002999FCu, fighter_argument, estado_accion::tendido, accion_luchador::tendido_sin_vida, 0);
    const clean::HeldObject held = clean::held_object(c, fighter);
    if (held.object != 0u) {
        co_await g.invoke(fn::forward_field3392_slot68_001F9EA0, 0x00299A20u, held.object + clean::kHeldObjectBody, fighter_argument, held.id);
        clean::forget_held_object(c, fighter);
    }
    g.cycles(5);
    co_await g.invoke(fn::fighter_play_motion_002A6AA0, 0x00299A3Cu, fighter_argument, kMotionLying, 1, clean::kZero);
    g.write8(fighter + kMotionByte, 0u);
    g.write8(fighter + luchador::suavizar_orientacion, 0u);
    g.cycles(3);
    co_await g.loop(0x002999D0u);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// ---- Salir despedido ----

// Como sale despedida la victima para cada codigo de reaccion aerea del ataque (los mira en este orden), y el punto de retorno del original.
struct AirborneReaction {
    std::uint32_t code, enter, back;
};
constexpr AirborneReaction kAirborneReactions[] = {
    {22u, fn::fighter_enter_airborne_0409_00299140, 0x00299554u},  // accion 0x409
    {21u, fn::fighter_enter_airborne_0408_00299180, 0x00299544u},  // 0x408
    {8u, fn::fighter_enter_airborne_0407_002991C0, 0x00299534u},   // 0x407
    {7u, fn::fighter_enter_airborne_0406_00299050, 0x00299524u},
    {6u, fn::fighter_enter_airborne_0405_00299200, 0x00299514u},  // 0x405
    {5u, fn::fighter_enter_airborne_0404_00299240, 0x00299504u},  // 0x404
    {4u, fn::fighter_enter_airborne_wall_hit_0403_00298C10, 0x002994F4u},
    {3u, fn::fighter_enter_airborne_0402_00299280, 0x002994E4u},  // 0x402
    {2u, fn::fighter_enter_airborne_0401_002992C0, 0x002994D4u},  // 0x401
    {1u, fn::fighter_enter_airborne_0400_00299300, 0x002994C4u},  // 0x400
};

// fighter_start_airborne_reaction_00299430(a0 = victima, a1 = codigo de reaccion): la hace salir despedida. Devuelve 1, o 0 si el codigo no es aereo y
// entonces no hace nada (quien llama la deja tambaleando).
// MOD-HOOK: que lanzamiento corresponde a cada codigo de ataque: kAirborneReactions. Un lanzamiento nuevo es una fila mas.
Task fighter_start_airborne_reaction_00299430(Guest &g) {
    const std::uint64_t victim = g.arg(0);
    const std::uint32_t code = u32(g.arg(1)) & 0xFFFFu;

    g.cycles(3);
    for (const AirborneReaction &reaction : kAirborneReactions) {
        g.cycles(3);
        if (code != reaction.code) continue;
        g.cycles(2);
        co_await g.invoke(reaction.enter, reaction.back, victim, code);
        g.cycles(reaction.code == kAirborneReactions[0].code ? 4 : 5);
        co_return 1u;
    }
    clean::leave_in_v1(*g.c, 1u);
    g.cycles(4);
    co_return 0u;
}

// fighter_enter_airborne_00299340(a0 = luchador, a1 = accion, a2 = movimiento): sale despedido. Es la entrada comun de 0x400 a 0x409, menos 0x403 (choca
// contra la pared) y 0x406.
// MOD-HOOK: impulso inicial: lo pone update_velocity_002A60C0 con velocidad_horizontal y velocidad_subida, que trae el ataque. Para cambiarlo en todos los
// MOD-HOOK: lanzamientos, modificar vel_x, vel_y y vel_z despues de esa llamada (vel_y negativo es subir).
// MOD-HOOK: proteccion al salir despedido: dato::lanzado_tiempo_invulnerable (3 cuadros). Pasados esos cuadros se le puede volver a pegar en el aire.
Task fighter_enter_airborne_00299340(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t fighter_argument = g.arg(0), motion = g.arg(2);
    const std::uint32_t fighter = u32(fighter_argument);
    const std::uint32_t action = u32(i64(i16(u16(g.arg(1)))));

    g.cycles(9);
    co_await g.invoke(fn::update_velocity_002A60C0, 0x00299364u, fighter_argument);
    g.cycles(8);
    co_await g.invoke(fn::fighter_set_action_0029E440, 0x00299384u, fighter_argument, estado_accion::lanzado, action, 0);
    const clean::HeldObject held = clean::held_object(c, fighter);
    if (held.object != 0u) {
        co_await g.invoke(fn::forward_field3392_slot68_001F9EA0, 0x002993A8u, held.object + clean::kHeldObjectBody, fighter_argument, held.id);
        clean::forget_held_object(c, fighter);
    }
    g.cycles(5);
    co_await g.invoke(fn::fighter_play_motion_002A6AA0, 0x002993C4u, fighter_argument, motion, 0, clean::kZero);
    g.write8(fighter + kMotionByte, 0u);
    g.write8(fighter + kByte1761, 1u);
    g.cycles(9);
    if (extend_invulnerable(g, fighter, g.read_float(dato::lanzado_tiempo_invulnerable))) co_await g.loop(0x002993FCu);

    g.write8(fighter + luchador::detectar_suelo, 0u);
    g.write8(fighter + luchador::suavizar_orientacion, 0u);
    g.write16(fighter + kHalf16964, 0u);
    g.write8(fighter + kByte16984, 0u);
    clean::leave_in_v1(c, 0x00470000u);
    g.cycles(11);
    co_return c.r[v0].d[0];
}

// fighter_enter_airborne_0406_00299050(a0 = luchador): sale despedido con la accion 0x406 (codigo 7). Pone su propia voz y, a diferencia de la entrada
// comun, no toca los campos que esa reinicia al final (detectar_suelo y otros).
// MOD-HOOK: el lanzamiento 0x406: voz (kVoiceType), movimiento (kMotion) y la misma proteccion que los demas (dato::lanzado_tiempo_invulnerable). El
// MOD-HOOK: impulso tambien sale de update_velocity_002A60C0. Para que sea un lanzamiento comun, llamar a la entrada comun con esta accion y movimiento.
Task fighter_enter_airborne_0406_00299050(Guest &g) {
    constexpr std::uint32_t kVoiceType = 2u, kMotion = 1260u;
    Cpu &c = *g.c;
    const std::uint64_t fighter_argument = g.arg(0);
    const std::uint32_t fighter = u32(fighter_argument);

    const bool mute = g.read8(fighter + kMuteByte) != 0u;
    g.cycles(6);
    if (!mute) {
        g.cycles(2);
        co_await g.invoke(fn::fighter_cry_out_002A6B00, 0x00299070u, fighter_argument, kVoiceType);
    }
    g.cycles(mute ? 3 : 4);
    co_await g.invoke(fn::update_velocity_002A60C0, 0x002990ECu, fighter_argument);
    g.cycles(7);
    co_await g.invoke(fn::fighter_set_action_0029E440, 0x00299108u, fighter_argument, estado_accion::lanzado, accion_luchador::lanzado_0 + 6u, 0);

    // Suelta el objeto de la mano. No usa clean::held_object: aca el juego puede cambiar de hilo entre mirar el id y mirar el objeto.
    const std::uint32_t held_id = g.read16(fighter + luchador::id_objeto_adjunto);
    const std::uint32_t held = held_id != 0u ? g.read32(fighter + luchador::objeto_adjunto) : 0u;
    g.cycles(held_id != 0u ? 5 : 3);
    co_await g.loop(held_id != 0u ? 0x00299078u : 0x00299094u);
    if (held_id != 0u) g.cycles(2);
    if (held != 0u) {
        g.cycles(3);
        co_await g.invoke(fn::forward_field3392_slot68_001F9EA0, 0x0029908Cu, held + clean::kHeldObjectBody, fighter_argument, held_id);
        clean::forget_held_object(c, fighter);
    }
    g.cycles(5);
    co_await g.invoke(fn::fighter_play_motion_002A6AA0, 0x002990A8u, fighter_argument, kMotion, 0, clean::kZero);
    clean::leave_in_v1(c, 0x00470000u);
    g.cycles(7);
    if (extend_invulnerable(g, fighter, g.read_float(dato::lanzado_tiempo_invulnerable))) co_await g.loop(0x002990D8u);
    g.write8(fighter + luchador::suavizar_orientacion, 0u);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// ---- En el aire, cuadro por cuadro ----

// fighter_airborne_fall_002989C0 hace la caida; estas miran si toco el suelo y eligen con que golpe contra el suelo sigue. Cada una tiembla la camara al
// tocarlo: la amplitud esta en `shake` y lo que decae por cuadro, kShakeDecay bytes despues (0,4 y 0,1; el 0x402 y el 0x40A, 1,0 y 0,1).
constexpr std::uint32_t kShakeDecay = 8u;
std::uint32_t fight_camera(const Cpu &c) { return clean::current_combat(c) + combate::camara_pelea; }

// Un lanzamiento que tiene un movimiento propio para la bajada. `back_*`: los puntos de retorno del original.
struct ThrowWithFallingMotion {
    std::uint32_t enter_ground, shake, action, falling_motion;
    std::uint32_t back_fall, back_ground, back_shake, back_motion;
};

// Un cuadro de esos lanzamientos (a0 = luchador). Mientras no toca el suelo, fighter_play_motion_if_action_falling_002985C0 cambia al movimiento de bajada
// apenas deja de subir.
// MOD-HOOK: aterrizaje de 0x400, 0x401, 0x402 y 0x407: enter_ground elige el golpe contra el suelo (0x402 usa el mas fuerte, 0x502) y shake el temblor de la
// MOD-HOOK: camara (dato::temblor_aterrizaje_*). Un rebote va en la rama de `landed`, antes de enter_ground.
template <ThrowWithFallingMotion kThrow>
Task airborne_update_with_falling_motion(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t fighter = g.arg(0);
    g.cycles(5);
    const bool landed = co_await g.invoke(fn::fighter_airborne_fall_002989C0, kThrow.back_fall, fighter) != 0u;
    g.cycles(2);
    if (landed) {
        g.cycles(2);
        co_await g.invoke(kThrow.enter_ground, kThrow.back_ground, fighter);
        g.cycles(7);
        co_await g.invoke(fn::fight_camera_shake_00288D30, kThrow.back_shake, fight_camera(c), g.read_float(kThrow.shake),
                          g.read_float(kThrow.shake + kShakeDecay));
        g.cycles(2);
    } else {
        g.cycles(4);
        co_await g.invoke(fn::fighter_play_motion_if_action_falling_002985C0, kThrow.back_motion, fighter, kThrow.action, kThrow.falling_motion);
        g.cycles(1);
    }
    g.cycles(3);
    co_return c.r[v0].d[0];
}
constexpr auto fighter_update_airborne_0400_00298950 = airborne_update_with_falling_motion<ThrowWithFallingMotion{
    fn::fighter_enter_ground_hit_0500_00297840, dato::temblor_aterrizaje_0400, 0x400u, 1041u, 0x00298964u, 0x00298974u, 0x00298990u, 0x002989A8u}>;
constexpr auto fighter_update_airborne_0401_002988E0 = airborne_update_with_falling_motion<ThrowWithFallingMotion{
    fn::fighter_enter_ground_hit_0500_00297840, dato::temblor_aterrizaje_0401, 0x401u, 1051u, 0x002988F4u, 0x00298904u, 0x00298920u, 0x00298938u}>;
constexpr auto fighter_update_airborne_0402_00298870 = airborne_update_with_falling_motion<ThrowWithFallingMotion{
    fn::fighter_enter_ground_hit_0502_00297640, dato::amplitud_temblor_golpe_suelo, 0x402u, 1061u, 0x00298884u, 0x00298894u, 0x002988B0u, 0x002988C8u}>;
constexpr auto fighter_update_airborne_0407_00298750 = airborne_update_with_falling_motion<ThrowWithFallingMotion{
    fn::fighter_enter_ground_hit_0500_00297840, dato::temblor_aterrizaje_0407, 0x407u, 1271u, 0x00298764u, 0x00298774u, 0x00298790u, 0x002987A8u}>;

// Un lanzamiento con un solo movimiento para subir y bajar. `back_*`: los puntos de retorno del original; `leave`, el salto del final.
struct ThrowWithOneMotion {
    std::uint32_t shake;
    bool clears_16984;  // al tocar el suelo borra ese byte (kByte16984)
    std::uint32_t back_fall, back_ground, back_shake, leave;
};

// Un cuadro de esos lanzamientos (a0 = luchador). Todos terminan en el golpe contra el suelo 0x500.
// MOD-HOOK: aterrizaje de 0x405, 0x408 y 0x409: golpe contra el suelo comun (0x500) y temblor de la camara (dato::temblor_aterrizaje_*).
template <ThrowWithOneMotion kThrow>
Task airborne_update_with_camera(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t fighter = g.arg(0);
    g.cycles(5);
    const bool landed = co_await g.invoke(fn::fighter_airborne_fall_002989C0, kThrow.back_fall, fighter) != 0u;
    g.cycles(2);
    if (landed) {
        g.cycles(2);
        co_await g.invoke(fn::fighter_enter_ground_hit_0500_00297840, kThrow.back_ground, fighter);
        g.cycles(7);
        co_await g.invoke(fn::fight_camera_shake_00288D30, kThrow.back_shake, fight_camera(c), g.read_float(kThrow.shake),
                          g.read_float(kThrow.shake + kShakeDecay));
        g.cycles(2);
        if constexpr (kThrow.clears_16984) g.write8(u32(fighter) + kByte16984, 0u);
        co_await g.loop(kThrow.leave);
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}
constexpr auto fighter_update_airborne_0405_002987C0 = airborne_update_with_camera<ThrowWithOneMotion{
    dato::temblor_aterrizaje_0405, false, 0x002987D4u, 0x002987ECu, 0x00298808u, 0x002987DCu}>;
constexpr auto fighter_update_airborne_0408_00298560 = airborne_update_with_camera<ThrowWithOneMotion{
    dato::temblor_aterrizaje_0408, true, 0x00298574u, 0x0029858Cu, 0x002985A8u, 0x0029857Cu}>;
constexpr auto fighter_update_airborne_0409_00298500 = airborne_update_with_camera<ThrowWithOneMotion{
    dato::temblor_aterrizaje_0409, true, 0x00298514u, 0x0029852Cu, 0x00298548u, 0x0029851Cu}>;

// fighter_update_airborne_0404_00298820(a0 = luchador): un cuadro del lanzamiento 0x404. Termina en su propio golpe contra el suelo (0x504), sin temblor de
// camara. Si toca el suelo dentro de los primeros kShortest cuadros sigue en la accion, ya apoyado, hasta que se cumplen.
// MOD-HOOK: aterrizaje de 0x404: kShortest es lo minimo que dura el lanzamiento. El golpe 0x504 es el unico en el que se le puede pegar (ver
// MOD-HOOK: fighter_update_ground_hit_00297490).
Task fighter_update_airborne_0404_00298820(Guest &g) {
    constexpr Float kShortest{f32(10.0f)};
    Cpu &c = *g.c;
    const std::uint64_t fighter = g.arg(0);
    g.cycles(5);
    const bool landed = co_await g.invoke(fn::fighter_airborne_fall_002989C0, 0x00298834u, fighter) != 0u;
    g.cycles(2);
    if (landed) {
        const bool too_soon = clean::less_or_equal(c, g.read_float(u32(fighter) + luchador::tiempo_accion), kShortest);
        clean::leave_in_f0(c, kShortest);
        clean::leave_in_v1(c, kShortest.bits);
        g.cycles(7);
        if (!too_soon) {
            g.cycles(2);
            co_await g.invoke(fn::fighter_enter_ground_hit_0504_00297550, 0x00298860u, fighter);
        }
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// fighter_update_airborne_wall_hit_0403_00298670(a0 = luchador): un cuadro despues de chocar contra la pared (la entrada es
// fighter_enter_airborne_wall_hit_0403_00298C10). Queda pegado a ella kStuck cuadros; despues baja, sin pasar por fighter_airborne_fall_002989C0: la bajada
// la hace quien mueve al luchador (kHalf16964). Cuando esta apoyado y termino su movimiento pasa al golpe contra el suelo 0x501.
// MOD-HOOK: choque contra la pared: kStuck es cuanto queda pegado (35 cuadros). Para que rebote hacia adentro, poner vel_x, vel_y y vel_z cuando se cumple en lugar
// MOD-HOOK: de prender kHalf16964, y volver a una accion de lanzamiento comun.
Task fighter_update_airborne_wall_hit_0403_00298670(Guest &g) {
    constexpr Float kStuck{f32(35.0f)};
    Cpu &c = *g.c;
    const std::uint64_t fighter_argument = g.arg(0);
    const std::uint32_t fighter = u32(fighter_argument);

    g.write8(fighter + luchador::medir_si_esta_quieto, 1u);
    clean::clear_requests(fighter);
    const bool stuck = clean::less(c, g.read_float(fighter + luchador::tiempo_accion), kStuck);
    clean::leave_in_f0(c, kStuck);
    g.cycles(18);
    g.write8(fighter + luchador::detectar_suelo, stuck ? 0u : 1u);
    g.write16(fighter + kHalf16964, stuck ? 0u : 1u);
    if (stuck) {
        clean::leave_in_v1(c, kStuck.bits);
        g.write32(fighter + luchador::vel_y, 0u);
        g.cycles(4);
        co_await g.loop(0x00298710u);
        g.cycles(5);
        co_return c.r[v0].d[0];
    }

    g.cycles(2);
    const clean::Footing footing = clean::check_footing(c, fighter);
    if (footing.may_switch) co_await g.loop(0x002986E8u);
    g.cycles(2);
    if (!footing.grounded) {
        g.cycles(4);
        co_return c.r[v0].d[0];
    }
    const std::uint32_t finished = g.read8(fighter + luchador::animacion_terminada);
    clean::leave_in_v1(c, finished);
    g.cycles(3);
    if (finished == 0u) {
        g.cycles(4);
        co_return c.r[v0].d[0];
    }
    g.write32(fighter + luchador::vel_y, 0u);
    g.cycles(3);
    co_await g.invoke(fn::fighter_spawn_ground_impact_002A0FD0, 0x00298708u, fighter_argument);
    g.cycles(2);
    co_await g.invoke(fn::fighter_enter_ground_hit_0501_00297740, 0x00298710u, fighter_argument);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// Metodos de la tabla virtual que arman la matriz de un nodo del cuerpo, y donde esta la altura en ella (Y crece hacia abajo). Los mismos que
// AirborneFall (fighter_stagger_airborne_clean.cpp).
constexpr std::uint32_t kFirstNodeMethod = 60u, kSecondNodeMethod = 64u, kMatrixY = 52u;

// fighter_update_airborne_040A_002981F0(a0 = luchador): un cuadro del lanzamiento por un golpe suelto (0x40A). Es una caida propia, sin
// fighter_airborne_fall_002989C0: busca el suelo siempre, tambien subiendo, le alcanza con los dos pies apoyados y no mira la pared. Mientras dura no se le puede
// pegar, y termina en el golpe contra el suelo mas fuerte (0x502).
// MOD-HOOK: lanzamiento 0x40A: kInvulnerable es la proteccion, que se renueva en cada cuadro. La gravedad es la de todos (dato::gravedad_de_caida), frenada por
// MOD-HOOK: los efectos 10, 11 y 15.
// MOD-HOOK: aterrizaje de 0x40A: el golpe contra el suelo y el temblor (dato::amplitud_temblor_golpe_suelo) estan en la rama de `grounded`; ahi va un rebote.
Task fighter_update_airborne_040A_002981F0(Guest &g) {
    constexpr std::uint32_t kSecondNode = 64u, kFirstNode = 128u;  // matrices, en el marco de pila
    constexpr Float kInvulnerable{f32(10.0f)};
    constexpr Float kSearchAbove{f32(-10.0f)}, kSearchBelow{f32(3.0f)}, kSearchMargin{f32(2.0f)};
    Cpu &c = *g.c;
    const std::uint64_t fighter_argument = g.arg(0);
    const std::uint32_t fighter = u32(fighter_argument), frame = reg(c, sp);
    const std::uint32_t speed_address = fighter + luchador::vel_y;

    const bool exposed = clean::less(c, g.read_float(fighter + luchador::tiempo_invulnerable), kInvulnerable);
    g.cycles(11);
    if (exposed) {
        g.cycles(2);
        g.write_float(fighter + luchador::tiempo_invulnerable, kInvulnerable);
        co_await g.loop(0x0029821Cu);
    }

    // Busca el suelo alrededor del mas bajo de los dos nodos del cuerpo.
    clean::clear_requests(fighter);
    g.write8(fighter + clean::kByte16990, 0u);
    g.write8(fighter + luchador::detectar_suelo, 1u);
    g.write_float(fighter + luchador::ajuste_limite_inferior, kSearchAbove);
    g.write_float(fighter + luchador::ajuste_limite_superior, kSearchBelow);
    const auto method = [&](std::uint32_t slot) { return g.read32(g.read32(fighter + luchador::tabla_virtual) + slot); };
    const auto node_height = [&](std::uint32_t matrix) {
        return g.sub(g.read_float(matrix + kMatrixY), g.read_float(g.read32(fighter + luchador::puntero_nodo) + kMatrixY));
    };
    g.cycles(18);
    co_await g.invoke(method(kFirstNodeMethod), 0x00298264u, frame + kFirstNode, fighter_argument);
    Float lowest = node_height(frame + kFirstNode);
    g.cycles(10);
    co_await g.invoke(method(kSecondNodeMethod), 0x0029828Cu, frame + kSecondNode, fighter_argument);
    const Float second = node_height(frame + kSecondNode);
    if (clean::less_or_equal(c, lowest, second)) lowest = second;
    const Float shift = g.sub(lowest, kSearchMargin);
    for (const std::uint32_t limit : {luchador::ajuste_limite_inferior, luchador::ajuste_limite_superior}) {
        const Float moved = g.add(g.read_float(fighter + limit), shift);
        g.write_float(fighter + limit, moved);
        clean::leave_in_f0(c, moved);
    }
    g.cycles(18);

    const clean::Footing footing = clean::check_footing(c, fighter);
    if (footing.may_switch) co_await g.loop(0x00298304u);
    g.cycles(2);
    if (footing.grounded) {
        g.cycles(3);
        g.write32(speed_address, 0u);
        co_await g.invoke(fn::fighter_spawn_ground_impact_002A0FD0, 0x00298348u, fighter_argument);
        g.cycles(2);
        co_await g.invoke(fn::fighter_enter_ground_hit_0502_00297640, 0x00298350u, fighter_argument);
        g.cycles(7);
        co_await g.invoke(fn::fight_camera_shake_00288D30, 0x0029836Cu, fight_camera(c), g.read_float(dato::amplitud_temblor_golpe_suelo),
                          g.read_float(dato::temblor_camara_golpe_b));
        g.cycles(2);
        co_await g.loop(0x0029831Cu);
        g.cycles(7);
        co_return c.r[v0].d[0];
    }

    const std::uint32_t suspended = g.read8(fighter + luchador::movimiento_suspendido);
    clean::leave_in_v1(c, suspended);
    g.cycles(3);
    if (suspended == 0u) {
        // vel_y += gravedad * tiempo del cuadro. El efecto 11 le gana al 10, y el 15 se suma a cualquiera de los dos.
        const std::uint32_t status = fighter + luchador::estado;
        Float step = g.read_float(fighter + luchador::dt);
        g.cycles(5);
        const bool slow_11 = co_await g.invoke(fn::fighter_status_has_effect_002B3C50, 0x00298388u, status, clean::kEffectSlow11) != 0u;
        g.cycles(2);
        if (slow_11) {
            step = g.mul(step, g.read_float(dato::escala_tiempo_efecto_11));
            g.cycles(3);
        } else {
            g.cycles(3);
            const bool slow_10 = co_await g.invoke(fn::fighter_status_has_effect_002B3C50, 0x002983ECu, status, clean::kEffectSlow10) != 0u;
            g.cycles(2);
            if (slow_10) {
                step = g.mul(step, g.read_float(dato::escala_tiempo_efecto_10));
                g.cycles(4);
            }
            co_await g.loop(0x0029839Cu);
        }
        g.cycles(3);
        const bool slow_15 = co_await g.invoke(fn::fighter_status_has_effect_002B3C50, 0x002983A8u, status, clean::kEffectSlow15) != 0u;
        g.cycles(2);
        if (slow_15) {
            step = g.mul(step, g.read_float(dato::escala_tiempo_efecto_15));
            g.cycles(3);
        }
        const Float speed = g.mul_add(g.read_float(speed_address), g.read_float(dato::gravedad_de_caida), step);
        clean::leave_in_f0(c, speed);
        clean::leave_in_v1(c, 0x00470000u);
        g.cycles(9);
        g.write_float(speed_address, speed);
        co_await g.loop(0x00298318u);
    }
    g.write32(fighter + clean::kExtraFall, 0u);
    g.cycles(8);
    co_return c.r[v0].d[0];
}

// ---- El golpe contra el suelo ----

// Lo que cambia entre los tres golpes contra el suelo de esta rutina. `back_recover` 0: no intenta caer de pie. Los demas, los puntos de retorno del original.
struct GroundHit {
    std::uint32_t action, motion, back_recover, back_sound, back_action, back_motion, back_vibrate;
};

// a0 = luchador: pega contra el suelo y queda en `action`, con sonido y vibracion del mando. Casi no resbala: el frenado baja a la decima parte.
// MOD-HOOK: caer de pie: fighter_try_ground_recovery_00298100. 0x504 no lo intenta; con un `back_recover` propio no alcanza, porque ese punto no existe en el original.
// MOD-HOOK: cuanto resbala despues del golpe: kSlide. La vibracion: dato::vibracion_golpe_suelo_fuerte.
template <GroundHit kHit>
Task enter_ground_hit(Guest &g) {
    constexpr std::uint32_t kSound = 37u, kVibrateMethod = 220u;  // el metodo, de la tabla virtual del control: a1 = fuerza, f12 = cuadros
    constexpr Float kSlide{f32(0.1f)};
    Cpu &c = *g.c;
    const std::uint64_t fighter_argument = g.arg(0);
    const std::uint32_t fighter = u32(fighter_argument);

    if constexpr (kHit.back_recover != 0u) {
        g.cycles(5);
        const std::uint64_t recovers = co_await g.invoke(fn::fighter_try_ground_recovery_00298100, kHit.back_recover, fighter_argument);
        g.cycles(6);
        if (recovers != 0u) co_return recovers;
    } else {
        g.cycles(7);
    }
    co_await g.invoke(fn::fighter_play_common_sound_002A74B0, kHit.back_sound, fighter_argument, kSound, 1);
    g.cycles(7);
    co_await g.invoke(fn::fighter_set_action_0029E440, kHit.back_action, fighter_argument, estado_accion::tendido, kHit.action, 0);
    g.cycles(5);
    co_await g.invoke(fn::fighter_play_motion_002A6AA0, kHit.back_motion, fighter_argument, kHit.motion, 0, clean::kZero);

    g.write8(fighter + kMotionByte, 0u);
    g.write8(fighter + clean::kByte1761, 1u);
    g.write8(fighter + luchador::puede_resucitar, 0u);
    const Float slide = g.mul(kSlide, g.read_float(fighter + luchador::frenado_horizontal));
    g.write_float(fighter + luchador::frenado_horizontal, slide);
    g.write8(fighter + clean::kByte17104, 1u);
    clean::leave_in_v1(c, word(kSlide.bits));
    clean::leave_in_f0(c, slide);
    const std::uint32_t control = g.read32(fighter + luchador::control);
    g.cycles(15);
    if (control != 0u) {
        const std::uint32_t vibrate = g.read32(g.read32(control + control_peleador::tabla_virtual) + kVibrateMethod);
        const std::uint32_t strength = g.read8(dato::vibracion_golpe_suelo_fuerte), frames = g.read16(dato::vibracion_golpe_suelo_fuerte + 2u);
        g.cycles(12);
        co_await g.invoke(vibrate, kHit.back_vibrate, control, strength, Guest::from_int(frames));
    }
    g.write8(fighter + kByte16984, 0u);
    g.cycles(5);
    co_return c.r[v0].d[0];
}
constexpr auto fighter_enter_ground_hit_0504_00297550 = enter_ground_hit<GroundHit{0x504u, 1240u, 0u, 0x0029756Cu, 0x00297588u, 0x0029759Cu, 0x00297624u}>;
constexpr auto fighter_enter_ground_hit_0501_00297740 = enter_ground_hit<GroundHit{0x501u, 1080u, 0x00297754u, 0x0029776Cu, 0x00297788u, 0x0029779Cu, 0x00297824u}>;
constexpr auto fighter_enter_ground_hit_0500_00297840 = enter_ground_hit<GroundHit{0x500u, 1070u, 0x00297854u, 0x0029786Cu, 0x00297888u, 0x0029789Cu, 0x00297924u}>;

// ---- Levantarse ----

// fighter_update_get_up_00296FE0(a0 = luchador): un cuadro de levantarse (acciones 0x700 y 0x701). No se le puede pegar. Al terminar el movimiento queda quieto, con un rato mas de
// proteccion, o cubierto si la maquina lo pidio mientras se levantaba. Si le falta el piso, cae.
// MOD-HOOK: proteccion al levantarse: kInvulnerable en cada cuadro y dato::levantarse_tiempo_invulnerable al quedar de pie (4 cuadros; 0 la quita).
Task fighter_update_get_up_00296FE0(Guest &g) {
    constexpr std::uint32_t kGuardAsked = 16960u;  // std::uint8_t: cubrirse al terminar; lo prende set_fighter_byte_16960 (set_fighter_byte_16960_00339A60), del control de la maquina
    constexpr Float kInvulnerable{f32(10.0f)}, kBlend{f32(4.0f)};
    Cpu &c = *g.c;
    const std::uint64_t fighter_argument = g.arg(0);
    const std::uint32_t fighter = u32(fighter_argument), protection = fighter + luchador::tiempo_invulnerable;

    const bool exposed = clean::less(c, g.read_float(protection), kInvulnerable);
    g.cycles(9);
    if (exposed) {
        g.write_float(protection, kInvulnerable);
        g.cycles(2);
        co_await g.loop(0x00297004u);
    }
    clean::clear_requests(fighter);
    const Float at_end = g.read_float(dato::levantarse_cuadros_al_terminar), blend = Guest::from_int(g.read16(dato::levantarse_mezcla_reposo));
    g.cycles(15);
    const bool finished = co_await g.invoke(fn::fighter_blend_out_near_end_0029DFB0, 0x0029705Cu, fighter_argument, at_end, blend) != 0u;
    g.cycles(2);
    bool covers = false;
    if (finished) {
        covers = g.read8(fighter + kGuardAsked) != 0u;
        g.cycles(3);
    }
    if (covers) {
        g.cycles(4);
        co_await g.invoke(fn::fighter_enter_guard_010F_0029B740, 0x002970C8u, fighter_argument, 0, 1);
        g.cycles(1);
    } else if (finished) {
        g.cycles(5);
        co_await g.invoke(fn::fighter_enter_idle_0100_0029DE50, 0x00297084u, fighter_argument, 0, kBlend);
        const Float after = g.read_float(dato::levantarse_tiempo_invulnerable), left = g.read_float(protection);
        const bool none = clean::equal(c, clean::kZero, after);
        const bool raise = !none && clean::less(c, left, after);
        if (none || raise) g.write_float(protection, none ? clean::kZero : after);
        clean::leave_in_f0(c, none ? clean::kZero : left);
        g.cycles(none ? 8 : raise ? 13 : 11);
    }

    const clean::Footing footing = clean::check_footing(c, fighter);
    if (footing.may_switch) co_await g.loop(0x00297104u);
    g.cycles(3);
    if (!footing.grounded) {
        g.cycles(2);
        co_await g.invoke(fn::fighter_enter_fall_010D_0029BA40, 0x00297140u, fighter_argument);
        g.cycles(2);
        co_await g.loop(0x00297114u);
    } else {
        g.cycles(1);
    }
    clean::plant_feet(fighter);
    clean::leave_in_v1(c, 1u);
    g.cycles(9);
    co_return c.r[v0].d[0];
}

// ---- El polvo ----

// fighter_spawn_dust_puff_00299750(a0 = luchador, a1 = matriz): una nube de polvo en ese lugar, de un marron mas claro o mas oscuro al azar.
// MOD-HOOK: el color del polvo: kDust (rojo, verde, azul y opacidad). Su medida: kSize. El brillo al azar va de kDarkest a kDarkest + kRange.
Task fighter_spawn_dust_puff_00299750(Guest &g) {
    constexpr std::uint32_t kColor = 64u, kSizeAt = 92u;  // en la pila
    constexpr std::uint32_t kEffect = 13u, kView = 120u;  // el efecto, y lo que recibe del combate quien lo crea
    constexpr std::uint32_t kCreateMethod = 128u, kEffectTable = 144u, kPlaceMethod = 100u, kSetMethod = 88u, kSizeSlot = 5u, kColorSlot = 3u;
    constexpr Float kSize{f32(8.0f)}, kDarkest{f32(0.4f)}, kRange{f32(0.6f)};
    constexpr Float kDust[] = {{0x3F630000u}, {0x3F4B0000u}, {0x3F230000u}, {f32(0.6f)}};  // 0,887; 0,793; 0,637
    Cpu &c = *g.c;
    const std::uint32_t fighter = u32(g.arg(0)), stack = reg(c, sp), combat = clean::current_combat(c), maker = g.read32(combat + combate::gestor_efectos);
    const std::uint64_t matrix = g.arg(1);

    g.write_float(stack + kSizeAt, kSize);
    g.cycles(18);
    const std::uint64_t effect = co_await g.invoke(g.read32(g.read32(maker + tarea_con_modelos::tabla_virtual) + kCreateMethod), 0x00299798u, maker, kEffect, 0, g.read32(combat + kView), 0);
    g.cycles(3);
    if (effect != 0u) {
        const auto method = [&](std::uint32_t which) { return g.read32(g.read32(effect + kEffectTable) + which); };
        g.cycles(4);
        co_await g.invoke(fn::call_member_method52_001F9F90, 0x002997B4u, fighter + luchador::modelo, effect, kEffect);
        g.cycles(5);
        co_await g.invoke(method(kPlaceMethod), 0x002997C8u, effect, matrix);
        g.cycles(6);
        co_await g.invoke(method(kSetMethod), 0x002997E0u, effect, kSizeSlot, stack + kSizeAt);
        g.cycles(2);
        const std::uint64_t drawn = co_await g.invoke(fn::random_next_mt19937_001AF5B0, 0x002997E8u);
        const Float shade = g.mul_add(kDarkest, kRange, clean::random_unit(g, drawn));
        for (std::uint32_t i = 0u; i < 3u; ++i) g.write_float(stack + kColor + 4u * i, g.mul(shade, kDust[i]));
        g.write_float(stack + kColor + 12u, kDust[3]);
        g.cycles(34);
        co_await g.invoke(method(kSetMethod), 0x00299898u, effect, kColorSlot, stack + kColor);
    }
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// ---- Salir despedido, con voz ----

// Ocho de los lanzamientos: solo cambian la voz (1 o 2), la accion y el movimiento. a0 = luchador. `back_voice` y `back_enter`: los puntos de retorno del original.
struct Throw {
    std::uint32_t voice, action, motion, back_voice, back_enter;
};
// MOD-HOOK: el movimiento o la voz de un lanzamiento: su fila, mas abajo.
template <Throw kThrow>
Task enter_airborne_with_voice(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t fighter = g.arg(0);

    const bool mute = g.read8(fighter + kMuteByte) != 0u;
    g.cycles(6);
    if (!mute) {
        g.cycles(2);
        co_await g.invoke(fn::fighter_cry_out_002A6B00, kThrow.back_voice, fighter, kThrow.voice);
    }
    g.cycles(4);
    co_await g.invoke(fn::fighter_enter_airborne_00299340, kThrow.back_enter, fighter, kThrow.action, kThrow.motion);
    g.cycles(4);
    co_return c.r[v0].d[0];
}
constexpr auto fighter_enter_airborne_0409_00299140 = enter_airborne_with_voice<Throw{2u, 0x409u, 1220u, 0x00299160u, 0x00299170u}>;
constexpr auto fighter_enter_airborne_0408_00299180 = enter_airborne_with_voice<Throw{2u, 0x408u, 1210u, 0x002991A0u, 0x002991B0u}>;
constexpr auto fighter_enter_airborne_0407_002991C0 = enter_airborne_with_voice<Throw{2u, 0x407u, 1270u, 0x002991E0u, 0x002991F0u}>;
constexpr auto fighter_enter_airborne_0405_00299200 = enter_airborne_with_voice<Throw{2u, 0x405u, 1250u, 0x00299220u, 0x00299230u}>;
constexpr auto fighter_enter_airborne_0404_00299240 = enter_airborne_with_voice<Throw{2u, 0x404u, 1230u, 0x00299260u, 0x00299270u}>;
constexpr auto fighter_enter_airborne_0402_00299280 = enter_airborne_with_voice<Throw{1u, 0x402u, 1060u, 0x002992A0u, 0x002992B0u}>;
constexpr auto fighter_enter_airborne_0401_002992C0 = enter_airborne_with_voice<Throw{1u, 0x401u, 1050u, 0x002992E0u, 0x002992F0u}>;
constexpr auto fighter_enter_airborne_0400_00299300 = enter_airborne_with_voice<Throw{1u, 0x400u, 1040u, 0x00299320u, 0x00299330u}>;

// ---- Desplomarse por un efecto ----

// fighter_enter_stagger_by_effect_00299A60(a0 = victima, f12 = mezcla con el movimiento anterior): la desploma el golpe de un efecto (effect_hit_apply_damage_and_gauge_001FBFB0), no el
// de un luchador: si despues la levantan por el aire usa el codigo 8 (accion 0x407), y el empuje la frena.
Task fighter_enter_stagger_by_effect_00299A60(Guest &g) {
    constexpr std::uint32_t kAirCode = 8u;  // ver kAirborneReactions
    const std::uint64_t fighter_argument = g.arg(0);
    const std::uint32_t fighter = u32(fighter_argument);

    g.write16(fighter + luchador::codigo_golpe_en_aire, kAirCode);
    g.write8(fighter + luchador::frenar_empuje, 1u);
    g.cycles(9);
    co_await g.invoke(fn::fighter_enter_stagger_0308_00299AA0, 0x00299A84u, fighter_argument);
    g.write8(fighter + kByte16984, 0u);
    g.cycles(5);
    co_return g.c->r[v0].d[0];
}

// ---- El tambaleo ----

// fighter_react_in_air_0029A920(a0 = luchador): el golpe lo encontro en el aire: en lugar de tambalearse sale despedido, con la reaccion que trae el golpe (luchador::codigo_golpe_en_aire)
// o, si esa no tiene, con la 0x400.
Task fighter_react_in_air_0029A920(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t fighter_argument = g.arg(0);
    const std::uint32_t fighter = u32(fighter_argument);
    g.write32(fighter + luchador::velocidad_caida, 0u);
    g.cycles(7);
    const std::uint32_t started = u8(co_await g.invoke(fn::fighter_start_airborne_reaction_00299430, 0x0029A93Cu, fighter_argument, g.read16(fighter + luchador::codigo_golpe_en_aire)));
    clean::leave_in_v1(c, started);
    g.cycles(3);
    if (started == 0u) {
        g.cycles(2);
        co_await g.invoke(fn::fighter_enter_airborne_0400_00299300, 0x0029A958u, fighter_argument);
        g.cycles(2);
        co_await g.loop(0x0029A948u);
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// En que se diferencian las tres formas: `long_reaction` (0x300, 0x306 y 0x307) borra kByte16984 aunque haya salido despedido; `grabbed` (0x303) no mira los pies si a1 trae un 1, y termina
// ahi si salio despedido.
enum class StaggerForm { common, long_reaction, grabbed };
struct Stagger {
    StaggerForm form;
    std::uint32_t action, motion, voice;  // y que grito da (el tipo de fighter_cry_out_002A6B00)
    std::uint32_t foot_down;              // los puntos de retorno del original
    std::uint32_t back_air, back_turn, back_action, back_drop, back_motion, unprotected, back_voice;
    std::uint32_t flew;  // solo en long_reaction
};

// Un golpe lo hace tambalear (a0 = luchador, a1 = 1: aunque no pise; solo en `grabbed`). Con al menos un pie en el suelo suelta lo que tenia en la mano, grita y queda unos cuadros invulnerable;
// sin ninguno sale despedido.
// MOD-HOOK: proteccion entre un golpe y el siguiente: dato::tambaleo_tiempo_invulnerable (2 cuadros), la misma para todos. Solo la sube: si ya tenia mas, queda la que tenia. En 0, la borra.
// MOD-HOOK: el movimiento de cada tambaleo esta en la tabla de abajo; cuanto dura, en luchador::duracion_tambaleo.
template <Stagger kStagger>
Task fighter_enter_stagger(Guest &g) {
    constexpr bool kLong = kStagger.form == StaggerForm::long_reaction, kGrabbed = kStagger.form == StaggerForm::grabbed;
    Cpu &c = *g.c;
    const std::uint64_t fighter_argument = g.arg(0);
    const std::uint32_t fighter = u32(fighter_argument);

    bool staggers = kGrabbed && u8(g.arg(1)) != 0u;
    g.cycles(6);
    if (!staggers) {
        if (kGrabbed) g.cycles(3);
        const bool foot_a = g.read8(fighter + luchador::apoyo_a_en_suelo) != 0u;
        if (foot_a) {
            g.cycles(2);
            co_await g.loop(kStagger.foot_down);
        }
        staggers = foot_a || g.read8(fighter + luchador::apoyo_b_en_suelo) != 0u;
        if (!foot_a) g.cycles(staggers ? 5 : 4);
        g.cycles(kLong ? 2 : 3);
    }

    g.cycles(2);
    if (!staggers) {
        co_await g.invoke(fn::fighter_react_in_air_0029A920, kStagger.back_air, fighter_argument);
        g.cycles(2);
        if (kLong) co_await g.loop(kStagger.flew);
    } else {
        co_await g.invoke(fn::fighter_velocity_rotate_toward_rival_002A61C0, kStagger.back_turn, fighter_argument);
        g.cycles(7);
        co_await g.invoke(fn::fighter_set_action_0029E440, kStagger.back_action, fighter_argument, estado_accion::golpeado, kStagger.action, 0);
        clean::plant_feet(fighter);
        g.cycles(5);
        const clean::HeldObject held = clean::held_object(c, fighter);
        if (held.object != 0u) {
            co_await g.invoke(fn::forward_field3392_slot68_001F9EA0, kStagger.back_drop, held.object + clean::kHeldObjectBody, fighter_argument, held.id);
            clean::forget_held_object(c, fighter);
        }
        g.cycles(5);
        co_await g.invoke(fn::fighter_play_motion_002A6AA0, kStagger.back_motion, fighter_argument, kStagger.motion, 0, clean::kZero);
        g.cycles(7);
        if (clean::extend_invulnerable(g, fighter, g.read_float(dato::tambaleo_tiempo_invulnerable))) co_await g.loop(kStagger.unprotected);
        g.cycles(3);
        co_await g.invoke(fn::fighter_cry_out_002A6B00, kStagger.back_voice, fighter_argument, kStagger.voice);
        g.write8(fighter + luchador::suavizar_orientacion, 0u);
        g.cycles(kLong ? 1 : 4);
    }
    if (kLong || staggers) g.write8(fighter + clean::kByte16984, 0u);
    g.cycles(kLong ? 6 : 3);
    co_return c.r[v0].d[0];
}
constexpr auto fighter_enter_stagger_0300_0029A680 = fighter_enter_stagger<Stagger{
    StaggerForm::long_reaction, accion_luchador::tambaleo_0, 1000u, 0u, 0x0029A6B0u, 0x0029A790u, 0x0029A6C0u, 0x0029A6DCu, 0x0029A714u, 0x0029A730u, 0x0029A760u, 0x0029A76Cu, 0x0029A770u}>;
constexpr auto fighter_enter_stagger_0301_0029A550 = fighter_enter_stagger<Stagger{
    StaggerForm::common, accion_luchador::tambaleo_1, 1010u, 1u, 0x0029A580u, 0x0029A65Cu, 0x0029A594u, 0x0029A5B0u, 0x0029A5E8u, 0x0029A604u, 0x0029A634u, 0x0029A640u, 0u}>;
constexpr auto fighter_enter_stagger_0302_0029A420 = fighter_enter_stagger<Stagger{
    StaggerForm::common, accion_luchador::tambaleo_2, 1020u, 1u, 0x0029A450u, 0x0029A52Cu, 0x0029A464u, 0x0029A480u, 0x0029A4B8u, 0x0029A4D4u, 0x0029A504u, 0x0029A510u, 0u}>;
constexpr auto fighter_enter_stagger_0303_0029A2E0 = fighter_enter_stagger<Stagger{
    StaggerForm::grabbed, accion_luchador::agarrado, 1030u, 0u, 0x0029A31Cu, 0x0029A330u, 0x0029A348u, 0x0029A364u, 0x0029A39Cu, 0x0029A3B8u, 0x0029A3E8u, 0x0029A3F4u, 0u}>;
constexpr auto fighter_enter_stagger_0304_0029A1B0 = fighter_enter_stagger<Stagger{
    StaggerForm::common, accion_luchador::tambaleo_4, 1170u, 0u, 0x0029A1E0u, 0x0029A2BCu, 0x0029A1F4u, 0x0029A210u, 0x0029A248u, 0x0029A264u, 0x0029A294u, 0x0029A2A0u, 0u}>;
constexpr auto fighter_enter_stagger_0305_0029A080 = fighter_enter_stagger<Stagger{
    StaggerForm::common, accion_luchador::tambaleo_5, 1180u, 0u, 0x0029A0B0u, 0x0029A18Cu, 0x0029A0C4u, 0x0029A0E0u, 0x0029A118u, 0x0029A134u, 0x0029A164u, 0x0029A170u, 0u}>;
constexpr auto fighter_enter_stagger_0306_00299F50 = fighter_enter_stagger<Stagger{
    StaggerForm::long_reaction, accion_luchador::tambaleo_6, 1190u, 0u, 0x00299F80u, 0x0029A060u, 0x00299F90u, 0x00299FACu, 0x00299FE4u, 0x0029A000u, 0x0029A030u, 0x0029A03Cu, 0x0029A040u}>;
constexpr auto fighter_enter_stagger_0307_00299E20 = fighter_enter_stagger<Stagger{
    StaggerForm::long_reaction, accion_luchador::tambaleo_7, 1200u, 1u, 0x00299E50u, 0x00299F30u, 0x00299E60u, 0x00299E7Cu, 0x00299EB4u, 0x00299ED0u, 0x00299F00u, 0x00299F0Cu, 0x00299F10u}>;
constexpr auto fighter_enter_stagger_0309_00299CF0 = fighter_enter_stagger<Stagger{
    StaggerForm::common, accion_luchador::tambaleo_9, 1190u, 0u, 0x00299D20u, 0x00299DFCu, 0x00299D34u, 0x00299D50u, 0x00299D88u, 0x00299DA4u, 0x00299DD4u, 0x00299DE0u, 0u}>;
constexpr auto fighter_enter_stagger_030A_00299BC0 = fighter_enter_stagger<Stagger{
    StaggerForm::common, accion_luchador::tambaleo_10, 1190u, 0u, 0x00299BF0u, 0x00299CCCu, 0x00299C04u, 0x00299C20u, 0x00299C58u, 0x00299C74u, 0x00299CA4u, 0x00299CB0u, 0u}>;

}  // namespace
