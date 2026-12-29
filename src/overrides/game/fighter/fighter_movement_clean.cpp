// fighter: quieto, correr libre, los pasos, la embestida, la carrera, la velocidad, el limite de distancia, a que rival mira y cuanto lleva la accion, las cajas del cuerpo que pegan, las pistas de un movimiento y sus registros, las funciones que no pueden ser corrutinas, en C++ comun (etapa 4). Lo incluye
// overrides_clean.cpp, despues de fighter_clean.cpp. El resto del movimiento esta en fighter_movement_tasks.cpp.
//
// Sus puntos de retorno no estan en config/overrides.txt: lo que sobrevive a una llamada va en los registros y la pila del original (ver "Funciones que
// llaman a otras sin ser corrutinas" en fighter_clean.cpp).
// Comprobacion: python tools/re/etapa4_check.py 29DE50 29D6E0 29D0A0 29CCA0 29CA60 29C5E0 29C820 29BF40 29BC30 2A61C0 2A62C0 2A2DA0 29C120 29C1F0 29C2C0 29CE40 29F010 29F140 29F2E0 29F410 2A24B0 28D450 28D570 28D730 28E3B0 28E700 28F450 28F760 28F8A0 28E480 28FB70 28FC40 3BC7F0 28A210 28A2F0 28A4C0 27A860

namespace clean {

// fighter_enter_idle_0100_0029DE50(a0 = luchador, a1 = dejar el movimiento como esta, f12 = cuadros de mezcla con el movimiento anterior): se queda quieto
// (accion 0x100). Es a donde vuelven casi todas las acciones. Sin vida, pasa a la derrota de pie.
// MOD-HOOK: lo que se reinicia al quedar quieto: la velocidad, el tiempo tendido, la duracion del tambaleo, los golpes seguidos y los apoyos. Para conservar
// MOD-HOOK: el envion al soltar la palanca, no copiar la velocidad en cero (kStill).
bool fighter_enter_idle_0100_0029DE50(Cpu &c, std::uint32_t depth) {
    constexpr OriginalFrame kFrame{96u, 16u, 2u};
    constexpr std::uint32_t kStill = 64u;       // velocidad (0, 0, 0, 1) que se arma en la pila
    constexpr std::uint32_t kHalf16888 = 16888u;  // lo borran varias entradas; no se sabe quien lo lee
    std::uint64_t &fighter = c.r[s1].d[0], &keep_motion = c.r[s0].d[0];
    std::uint32_t &blend = c.f[20];
    const auto field = [&](std::uint32_t offset) { return u32(fighter) + offset; };

    const std::uint64_t fighter_argument = c.r[a0].d[0], keep_argument = c.r[a1].d[0];
    const std::uint32_t frame = kFrame.open(c);
    st32(frame, blend);
    fighter = fighter_argument;
    keep_motion = keep_argument;
    blend = float_argument(c).bits;

    reset_time_scale(u32(fighter));
    const bool dead = less_or_equal(c, Float{ld32(field(luchador::estado_vida))}, kZero);
    cost(c, dead ? 22 : 21);
    if (dead) {
        cost(c, 2);
        if (!call_game(c, depth, fn::fighter_enter_standing_defeat_0602_0029E250, 0x0029DF4Cu, fighter)) return true;
        cost(c, 2);
        if (cut_point(c, 0x0029DF3Cu)) return true;
    } else {
        cost(c, 7);
        if (!call_game(c, depth, fn::fighter_set_action_0029E440, 0x0029DEC4u, fighter, estado_accion::neutral, accion_luchador::quieto, 0)) return true;
        cost(c, 3);
        if (u8(keep_motion) == 0u) {
            cost(c, 3);
            if (!call_game(c, depth, fn::fighter_play_idle_motion_0029DF70, 0x0029DEDCu, fighter, Float{blend})) return true;
            st8(field(kMotionByte), 0u);
            st8(field(kByte1761), 0u);
            cost(c, 2);
        }
        cost(c, 2);
        if (!call_game(c, depth, fn::clear_twelve_slot_table_0028F6B0, 0x0029DEECu, field(luchador::pistas_movimiento))) return true;
        st8(field(luchador::bandera_pistas_movimiento), 0u);
        st32(field(luchador::tiempo_tendido), 0u);
        st32(field(luchador::duracion_tambaleo), 0u);
        st16(field(kHalf16888), 0u);
        st16(field(luchador::golpes_seguidos), 0u);
        for (const std::uint32_t foot : {luchador::apoyo_a, luchador::apoyo_b, luchador::apoyo_a_marca, luchador::apoyo_b_marca}) st8(field(foot), 1u);
        store_origin(frame + kStill);
        Guest{&c, depth}.copy128(frame + kStill, field(luchador::vel_x), v1);
        const Float still_w{ld32(reg(c, gp) - gp_::velocidad_w_inicial_luchador)};
        st32(field(luchador::vel_w), still_w.bits);
        leave_in_f0(c, still_w);
        st32(field(luchador::velocidad_caida), 0u);
        cost(c, 20);
    }
    blend = ld32(frame);
    cost(c, 7);
    return kFrame.close(c);
}

// ---- Lo que comparten correr libre, los pasos y la carrera ----

// Pregunta si el reloj de la pelea llego a cero. Sin marcador o sin reloj, no. Devuelve false si hubo un corte.
bool check_clock(Cpu &c, std::uint32_t depth, std::uint32_t back, std::uint64_t &time_up) {
    time_up = 0u;
    const std::uint32_t match_hud = ld32(current_combat(c) + combate::hud);
    if (match_hud == 0u) return true;
    const std::uint32_t clock = ld32(match_hud + hud::reloj);
    cost(c, 3);
    if (clock == 0u) return true;
    cost(c, 2);
    if (!call_game(c, depth, fn::hud_clock_expired_001C6D00, back, clock)) return false;
    time_up = c.r[v0].d[0] != 0u ? 1u : 0u;
    cost(c, time_up != 0u ? 3 : 2);
    return true;
}

// Arma en la pila la direccion de `from` a `to`, los dos ya copiados ahi, con la altura fija que trae el dato.
void store_direction(Guest &g, std::uint32_t out, std::uint32_t from, std::uint32_t to, Float height) {
    const Float x = g.sub(g.read_float(to), g.read_float(from)), z = g.sub(g.read_float(to + 8u), g.read_float(from + 8u));
    g.write_float(out, x);
    g.write_float(out + 4u, height);
    g.write_float(out + 8u, z);
    g.write_float(out + 12u, kOne);
}

// Si el luchador esta a menos de 30 unidades de `target`, sin contar la altura. Usa la pila del original desde `frame` + 80.
// MOD-HOOK: a que distancia frenan los ids 29 en adelante, corriendo libre y en la carrera: kNearSquared, el cuadrado de 30 unidades, fijo en el codigo.
bool near_target(Guest &g, std::uint32_t fighter, std::uint32_t target, std::uint32_t frame) {
    constexpr std::uint32_t kAway = 80u, kTarget = 96u, kOwn = 112u;  // en la pila
    constexpr Float kNearSquared{f32(900.0f)};
    Cpu &c = *g.c;
    const Float height{ld32(reg(c, gp) - gp_::distancia_libre_altura)};
    g.copy128(ld32(fighter + luchador::puntero_nodo) + 48u, frame + kOwn, v1);
    g.copy128(ld32(target + luchador::puntero_nodo) + 48u, frame + kTarget, a0);
    store_direction(g, frame + kAway, frame + kTarget, frame + kOwn, height);
    const Float x{ld32(frame + kAway)}, z{ld32(frame + kAway + 8u)};
    c.facc = fp::ee::mul(c.fcr31, height.bits, height.bits);
    c.facc = fp::ee::madd(c.fcr31, c.facc, x.bits, x.bits);
    const Float distance_squared{fp::ee::madd(c.fcr31, c.facc, z.bits, z.bits)};
    const bool near = less(c, distance_squared, kNearSquared);
    leave_in_f0(c, kNearSquared);
    cost(c, 35);
    return near;
}

// ---- Correr libre y los pasos, cuadro por cuadro ----
//
// Las dos empiezan igual: con el control bloqueado o el reloj en cero vuelven a quieto; si no, suman tiempo al registro de la pelea y miran si hay suelo.
struct FreeMovement {
    // Puntos de retorno del original.
    struct Returns {
        std::uint32_t locked, clock, time_up, time_up_done, big_bang;
        SlowStepReturns slow;
        std::uint32_t recorded, footing;
    };
    // Que tiempo del registro de la pelea se suma: el que paso sin cubrirse.
    static constexpr std::uint32_t kTimeUnguarded = 0u;
    static constexpr Float kBlendLocked{f32(4.0f)}, kBlendTimeUp{f32(3.0f)};

    Guest g;
    const OriginalFrame &layout;
    const Returns &at;
    std::uint32_t frame;
    Cpu &c = *g.c;
    // Lo que sobrevive a las llamadas (y donde lo busca la traduccion).
    std::uint64_t &fighter = c.r[s2].d[0];
    std::uint64_t &ended = c.r[s1].d[0];    // primero, si ya volvio a quieto por el reloj
    std::uint64_t &time_up = c.r[s0].d[0];  // y si el reloj llego a cero
    std::uint64_t &record = c.r[s0].d[0];   // despues, el registro de la pelea
    std::uint32_t &step = c.f[20];          // tiempo del cuadro

    template <class... A> bool call_game(std::uint32_t target, std::uint32_t back, A... values) {
        return clean::call_game(c, g.depth, target, back, values...);
    }
    std::uint32_t field(std::uint32_t offset) const { return u32(fighter) + offset; }

    // Los pasos. Cada uno devuelve false si no hay que seguir: hubo un corte o la funcion ya termino.

    // Abre el marco y mira si este cuadro se puede mover.
    bool begin() {
        const std::uint64_t argument = c.r[a0].d[0];
        frame = layout.open(c);
        st32(frame, step);
        fighter = argument;
        const bool locked = ld8(current_combat(c) + combate::control_bloqueado) != 0u;
        g.cycles(10);
        if (locked) {
            g.cycles(4);
            if (call_game(fn::fighter_enter_idle_0100_0029DE50, at.locked, fighter, 0, kBlendLocked)) finish(3);
            return false;
        }

        st8(field(luchador::estado + estado_luchador::escala_tiempo_activa), 0u);
        reset_time_scale(u32(fighter));
        ended = 0u;
        g.cycles(11);
        if (!check_clock(c, g.depth, at.clock, time_up)) return false;
        g.cycles(2);
        if (time_up != 0u) {
            g.cycles(5);
            if (!call_game(fn::fighter_enter_idle_0100_0029DE50, at.time_up, fighter, 0, kBlendTimeUp)) return false;
            g.cycles(2);
            ended = 1u;
            if (cut_point(c, at.time_up_done)) return false;
            g.cycles(4);
            finish(0);
            return false;
        }

        g.cycles(4);
        if (!call_game(fn::fighter_enter_bba_0800_00292B50, at.big_bang, fighter)) return false;
        g.cycles(2);
        const bool big_bang = c.r[v0].d[0] != 0u;
        if (big_bang) finish(1);
        return !big_bang;
    }

    // Suma el tiempo del cuadro, frenado por los efectos, al que paso sin cubrirse.
    bool record_time() {
        step = ld32(field(luchador::dt));
        record = word(field(luchador::registro_combate));
        g.cycles(5);
        if (!slow_step(c, g.depth, u32(fighter), at.slow)) return false;
        g.cycles(4);
        return call_game(fn::combat_stats_accumulate_side_float_003B5050, at.recorded, record, kTimeUnguarded, Float{step});
    }

    // Si pisa el suelo. La traduccion lo busca en v0 o en v1 (`answer`).
    bool on_ground(bool &grounded, Reg answer) {
        const Footing footing = check_footing(c, u32(fighter));
        c.r[answer].d[0] = footing.grounded ? 1u : 0u;
        if (footing.may_switch && cut_point(c, at.footing)) return false;
        g.cycles(3);
        grounded = footing.grounded;
        return true;
    }

    // Repone los registros y vuelve a quien llamo. Siempre true: es lo que tiene que devolver la funcion.
    bool finish(int cycles) {
        step = ld32(frame);
        g.cycles(cycles + 6);
        return layout.close(c);
    }
};

// fighter_update_free_run_0102_0029D6E0(a0 = luchador): un cuadro corriendo libre. Los ids 29 en adelante frenan solos al llegar cerca del primer luchador del
// primer equipo.
// MOD-HOOK: velocidad de carrera: FreeMovement::begin deja luchador::escala_tiempo en 1 en cada cuadro. Es el tiempo propio del luchador: con otro valor despues de
// MOD-HOOK: esa llamada todo lo suyo corre mas rapido o mas lento, la carrera incluida.
bool fighter_update_free_run_0102_0029D6E0(Cpu &c, std::uint32_t depth) {
    static constexpr OriginalFrame kFrame{128u, 16u, 3u};
    static constexpr FreeMovement::Returns kReturns{0x0029D77Cu, 0x0029D748u, 0x0029D798u, 0x0029D75Cu, 0x0029D7A8u,
                                                    {0x0029D7C4u, 0x0029D890u, 0x0029D7D8u, 0x0029D7E4u}, 0x0029D808u, 0x0029D834u};
    constexpr Float kBlend{f32(4.0f)};
    FreeMovement run{Guest{&c, depth}, kFrame, kReturns, 0u};
    if (!run.begin() || !run.record_time()) return true;

    st8(run.field(luchador::bandera_pistas_movimiento), 0u);
    cost(c, 1);
    bool grounded = false;
    if (!run.on_ground(grounded, v1)) return true;
    if (!grounded) {
        cost(c, 2);
        if (!run.call_game(fn::fighter_enter_fall_010D_0029BA40, 0x0029D8C0u, run.fighter)) return true;
        cost(c, 1);
    }
    const std::uint32_t character = ld16(run.field(luchador::id_personaje));
    c.r[a0].d[0] = character;  // lo mira la traduccion despues del corte
    cost(c, 1);
    if (!grounded && cut_point(c, 0x0029D844u)) return true;

    cost(c, 3);
    const std::uint32_t group = character_group(c, character);
    leave_in_v1(c, group);
    if (group == 0u && cut_point(c, 0x0029D868u)) return true;
    cost(c, 5);
    if (group == 0u) {
        leave_in_v1(c, 1u);
        return run.finish(3);
    }

    // Que tan lejos esta del primer luchador del primer equipo, sin contar la altura.
    cost(c, 4);
    if (!run.call_game(fn::team_get_fighter_0028A510, 0x0029D8E0u, current_combat(c) + combate::equipos, 0)) return true;
    if (near_target(run.g, u32(run.fighter), u32(c.r[v0].d[0]), run.frame)) {
        cost(c, 5);
        if (!run.call_game(fn::fighter_enter_idle_0100_0029DE50, 0x0029D980u, run.fighter, 0, kBlend)) return true;
    }
    return run.finish(1);
}

// fighter_update_step_0029D0A0(a0 = luchador): un cuadro de un paso alrededor del rival (0x103 a 0x106). Mientras lo tenga por delante, sigue girando hacia el. Sin
// rival, pasa a correr libre.
// MOD-HOOK: velocidad del paso: FreeMovement::begin deja luchador::escala_tiempo en 1 en cada cuadro. Es el tiempo propio del luchador: con otro valor despues de
// MOD-HOOK: esa llamada todo lo suyo corre mas rapido o mas lento, el paso incluido.
// MOD-HOOK: seguir al rival durante el paso: la ultima llamada lo gira. Sin ella, el paso no corrige hacia donde mira.
// MOD-HOOK: esquivar: aca no se da invulnerabilidad. Para darla, subir luchador::tiempo_invulnerable (clean::extend_invulnerable).
bool fighter_update_step_0029D0A0(Cpu &c, std::uint32_t depth) {
    static constexpr OriginalFrame kFrame{304u, 16u, 3u};
    static constexpr FreeMovement::Returns kReturns{0x0029D13Cu, 0x0029D108u, 0x0029D158u, 0x0029D11Cu, 0x0029D168u,
                                                    {0x0029D184u, 0x0029D390u, 0x0029D198u, 0x0029D1A4u}, 0x0029D1C8u, 0x0029D258u};
    static constexpr SlowStepReturns kSlowAgain{0x0029D1ECu, 0x0029D3B4u, 0x0029D200u, 0x0029D20Cu};
    static constexpr NodeRotationReturns kRotationReturns{0x0029D27Cu, 0x0029D284u, 0x0029D28Cu, 0x0029D298u};
    // En la pila: hacia donde mira (la matriz del nodo sin la posicion) y su copia, las dos posiciones, y las dos direcciones que se comparan.
    constexpr std::uint32_t kRotation = 80u, kOwn = 144u, kRival = 160u, kRotationCopy = 176u, kForward = 240u, kTurned = 256u, kToRival = 272u, kFacing = 288u;
    FreeMovement move{Guest{&c, depth}, kFrame, kReturns, 0u};
    Guest &g = move.g;
    if (!move.begin() || !move.record_time()) return true;

    // El tiempo retrocediendo va aparte en el registro de la pelea. Lo que sobrevive a las llamadas cambia de lugar.
    std::uint64_t &record = c.r[s1].d[0], &retreating = c.r[s0].d[0];
    const std::uint32_t action = ld16(move.field(luchador::accion));
    move.step = ld32(move.field(luchador::dt));
    record = word(move.field(luchador::registro_combate));
    retreating = action == ld16(reg(c, gp) - gp_::valor_accion_paso_atras_registro) ? 1u : 0u;
    cost(c, 9);
    if (!slow_step(c, depth, u32(move.fighter), kSlowAgain)) return true;
    cost(c, 4);
    if (!move.call_game(fn::add_to_timer_60_or_64_003B4FB0, 0x0029D230u, record, retreating, Float{move.step})) return true;

    bool grounded = false;
    if (!move.on_ground(grounded, v0)) return true;
    if (!grounded) {
        cost(c, 2);
        if (!move.call_game(fn::fighter_enter_fall_010D_0029BA40, 0x0029D3E4u, move.fighter)) return true;
        cost(c, 1);
    }
    const std::uint32_t rival = ld32(move.field(luchador::rival));
    c.r[v0].d[0] = word(rival);  // lo mira la traduccion despues del corte
    cost(c, 1);
    if (!grounded && cut_point(c, 0x0029D268u)) return true;
    cost(c, 2);
    if (rival == 0u) {
        cost(c, 2);
        if (!move.call_game(fn::fighter_enter_free_run_0102_0029D9A0, 0x0029D3F4u, move.fighter)) return true;
        cost(c, 2);
        if (cut_point(c, 0x0029D37Cu)) return true;
        return move.finish(3);
    }

    // Hacia donde mira, y hacia donde esta el rival sin contar la altura.
    const std::uint32_t frame = move.frame;
    cost(c, 3);
    if (!copy_node_rotation(c, depth, ld32(move.field(luchador::puntero_nodo)), frame, kRotation, kRotationCopy, kRotationReturns)) return true;
    store_origin(frame + kForward);
    st32(frame + kForward + 8u, kOne.bits);
    cost(c, 9);
    if (!move.call_game(fn::vec4_transform_mat4_003239D0, 0x0029D2BCu, frame + kTurned, frame + kForward, frame + kRotationCopy)) return true;
    const Float height{ld32(reg(c, gp) - gp_::direccion_al_rival_altura)};
    g.copy128(frame + kTurned, frame + kFacing, v1);
    g.copy128(ld32(move.field(luchador::puntero_nodo)) + 48u, frame + kOwn, v1);
    g.copy128(ld32(ld32(move.field(luchador::rival)) + luchador::puntero_nodo) + 48u, frame + kRival, v1);
    store_direction(g, frame + kToRival, frame + kOwn, frame + kRival, height);
    cost(c, 36);
    if (!move.call_game(fn::vec3_normalize_00323F00, 0x0029D34Cu, frame + kToRival)) return true;
    cost(c, 3);
    if (!move.call_game(fn::vec3_dot_00323DD0, 0x0029D358u, frame + kFacing, frame + kToRival)) return true;
    const bool behind = less_or_equal(c, Float{c.f[0]}, kZero);
    cost(c, 5);
    if (behind) return move.finish(1);
    cost(c, 4);
    if (!move.call_game(fn::fighter_turn_to_rival_usual_angle_0029F3F0, 0x0029D37Cu, move.fighter, kOne)) return true;
    return move.finish(3);
}

// ---- La embestida ----
//
// Ninguna de estas funciones pone una velocidad: eligen la accion y el movimiento, giran al luchador y sueltan el efecto del suelo.

// Suelta el efecto del suelo (el 20) con la posicion y el giro de `matrix`. `scratch`: donde el original arma su copia, en la pila. `turned`: es la matriz girada, y
// el original la copia con otros registros. Devuelve false si hubo un corte.
struct GroundEffectReturns {
    std::uint32_t scratch, placed;
};
bool place_ground_effect(Guest &g, std::uint64_t fighter, std::uint32_t matrix, std::uint32_t scratch, bool turned, const GroundEffectReturns &at) {
    constexpr std::uint32_t kEffect = 20u;
    if (!call_game(*g.c, g.depth, fn::mat4_set_identity_00322CE0, at.scratch, scratch)) return false;
    constexpr Reg kThrough[] = {t1, t0, v1, v0};
    for (std::uint32_t row = 0u; row < 4u; ++row) g.copy128(matrix + 16u * row, scratch + 16u * row, turned ? kThrough[row] : v0);
    g.cycles(turned ? 14 : 13);
    return call_game(*g.c, g.depth, fn::fighter_spawn_effect_at_matrix_002A1750, at.placed, fighter, scratch, kEffect, 0);
}

// Una de las cuatro embestidas. Hacia adelante no gira el efecto ni protege: `sideways` va vacio.
struct DashKind {
    // Puntos de retorno del original.
    struct Returns {
        std::uint32_t allowed, sound, tracks, action, motion;
        std::uint32_t face_rival, team, opposite_team, opponent, heading, turned;
        GroundEffectReturns effect;
        std::uint32_t recorded, snapped, done;
    };
    struct Sideways {
        std::uint32_t invulnerable_time;  // de donde sale: dato::embestida_*_tiempo_invulnerable
        std::uint32_t identity, rotated, copied, multiplied, protection;
    };
    OriginalFrame layout;
    std::uint32_t target_at, effect_at, heading_at;  // en la pila: a quien mira, la matriz del efecto y el angulo
    std::uint32_t action, motion;
    Returns at;
    Sideways sideways;
};

// Empieza una embestida, si la anterior ya duro lo suficiente (dato::tiempo_minimo_de_embestida, 32 cuadros). `effect_turn`: direccion del giro del efecto del
// suelo, o 0. Deja en v0 si salio.
bool enter_dash(Cpu &c, std::uint32_t depth, const DashKind &kind, std::uint32_t effect_turn) {
    constexpr std::uint32_t kDashSound = 44u;
    constexpr std::uint32_t kTurn = 48u, kTurned = 112u, kTurnCopy = 176u;  // en la pila, las tres matrices del giro del efecto
    constexpr std::uint32_t kTeamIndex = 60u, kSecondTeam = 1u;
    constexpr Float kBlend{f32(3.0f)};
    Guest g{&c, depth};
    const DashKind::Returns &at = kind.at;
    // Lo que sobrevive a las llamadas (y donde lo busca la traduccion).
    std::uint64_t &fighter = c.r[s0].d[0];
    std::uint64_t &dashed = c.r[s1].d[0];  // al principio y al final, si salio
    std::uint64_t &node = c.r[s1].d[0];    // en el medio, el nodo del luchador
    const auto field = [&](std::uint32_t offset) { return u32(fighter) + offset; };
    const auto call_here = [&](std::uint32_t target, std::uint32_t back, auto... values) { return call_game(c, depth, target, back, values...); };

    const std::uint64_t fighter_argument = c.r[a0].d[0];
    const std::uint32_t frame = kind.layout.open(c);
    fighter = fighter_argument;
    dashed = 0u;
    cost(c, 7);
    if (!call_here(fn::fighter_may_dash_again_0029CE40, at.allowed, fighter)) return true;
    cost(c, 2);
    if (c.r[v0].d[0] != 0u) {
        reset_time_scale(u32(fighter));
        cost(c, 9);
        if (!call_here(fn::fighter_play_common_sound_002A74B0, at.sound, fighter, kDashSound, 0)) return true;
        cost(c, 2);
        if (!call_here(fn::clear_twelve_slot_table_0028F6B0, at.tracks, field(luchador::pistas_movimiento))) return true;
        cost(c, 7);
        if (!call_here(fn::fighter_set_action_0029E440, at.action, fighter, estado_accion::desplazamiento, kind.action, 0)) return true;
        cost(c, 6);
        if (!call_here(fn::fighter_play_motion_002A6AA0, at.motion, fighter, kind.motion, 1, kBlend)) return true;
        st8(field(luchador::bandera_fin_carrera), 0u);
        st16(field(luchador::golpes_seguidos), 0u);

        // Gira de una vez hacia el rival. Sin combate::sin_entrada solo gira el segundo equipo, hacia el primer luchador del otro.
        const bool face_rival = ld8(current_combat(c) + combate::sin_entrada) != 0u;
        cost(c, 6);
        if (face_rival) {
            cost(c, 4);
            if (!call_here(fn::fighter_turn_to_rival_usual_angle_0029F3F0, at.face_rival, fighter, kOne)) return true;
            cost(c, 2);
        } else {
            cost(c, 2);
            if (!call_here(fn::get_word_at_88_002B0C20, at.team, fighter)) return true;
            const bool second_team = ld16(reg(c, v0) + kTeamIndex) == kSecondTeam;
            cost(c, 4);
            if (second_team) {
                cost(c, 2);
                if (!call_here(fn::fighter_get_opposite_team_002B0C00, at.opposite_team, fighter)) return true;
                cost(c, 3);
                if (!call_here(fn::team_get_fighter_0028A510, at.opponent, c.r[v0].d[0], 0)) return true;
                g.copy128(ld32(reg(c, v0) + luchador::puntero_nodo) + 48u, frame + kind.target_at, v0);
                cost(c, 12);
                if (!call_here(fn::math_set_heading_with_unit_w_00145430, at.heading, frame + kind.heading_at, ld32(field(luchador::puntero_nodo)),
                          frame + kind.target_at))
                    return true;
                cost(c, 5);
                if (!call_here(fn::fighter_turn_angle_and_rebuild_matrix_0029F570, at.turned, fighter, frame + kind.heading_at, kOne)) return true;
            }
            cost(c, 1);
        }
        node = word(ld32(field(luchador::puntero_nodo)));

        // El efecto del suelo se gira segun hacia donde embiste.
        cost(c, 2);
        const DashKind::Sideways &sideways = kind.sideways;
        std::uint32_t effect_matrix = u32(node);
        if (effect_turn != 0u) {
            if (!call_here(fn::mat4_set_identity_cached_00137DB0, sideways.identity, frame + kTurn)) return true;
            cost(c, 3);
            if (!call_here(fn::mat4_pre_rotate_a_00137D00, sideways.rotated, frame + kTurn, effect_turn)) return true;
            cost(c, 3);
            if (!call_here(fn::mat4_copy_00137CA0, sideways.copied, frame + kTurnCopy, c.r[v0].d[0])) return true;
            cost(c, 4);
            if (!call_here(fn::mat4_multiply_00322740, sideways.multiplied, frame + kTurned, frame + kTurnCopy, node)) return true;
            cost(c, 2);
            effect_matrix = frame + kTurned;
        }
        if (!place_ground_effect(g, fighter, effect_matrix, frame + kind.effect_at, effect_turn != 0u, at.effect)) return true;

        cost(c, 3);
        const std::uint32_t backwards = kind.action == accion_luchador::embestida_atras ? 1u : 0u;
        if (!call_here(fn::fighter_count_dash_in_field_56_or_58_003B4FF0, at.recorded, field(luchador::registro_combate), backwards)) return true;
        if (sideways.invulnerable_time != 0u) {
            const Float protection = Guest::from_int(ld16(sideways.invulnerable_time));
            cost(c, 12);
            if (extend_invulnerable(g, u32(fighter), protection) && cut_point(c, sideways.protection)) return true;
        }
        cost(c, 2);
        if (!call_here(fn::fighter_snap_ground_update_matrices_002A3B70, at.snapped, fighter)) return true;
        cost(c, 2);
        dashed = 1u;
        if (cut_point(c, at.done)) return true;
    }
    c.r[v0].d[0] = dashed;
    cost(c, 7);
    return kind.layout.close(c);
}

// Las tres que no van hacia adelante usan la misma pila.
constexpr OriginalFrame kDashTurnedFrame{352u, 0u, 2u};
constexpr std::uint32_t kDashTurnedTarget = 240u, kDashTurnedEffect = 256u, kDashTurnedHeading = 328u;

// fighter_enter_dash_forward_0107_0029CCA0(a0 = luchador): embiste hacia adelante (accion 0x107). Es la unica que puede pasar a la carrera.
// MOD-HOOK: velocidad de la embestida: aca no hay ninguna; el movimiento es el 50, y lo que avanza parece salir de esa animacion. luchador::escala_tiempo queda
// MOD-HOOK: en 1 al entrar (reset_time_scale) y no se vuelve a tocar: con otro valor despues de esa llamada, toda la embestida corre mas rapido o mas lento.
// MOD-HOOK: invulnerable al embestir hacia adelante: no tiene. Para darsela, llenar `sideways.invulnerable_time` y `sideways.protection`.
// MOD-HOOK: cada cuanto se puede embestir: dato::tiempo_minimo_de_embestida, 32 cuadros para cada direccion.
bool fighter_enter_dash_forward_0107_0029CCA0(Cpu &c, std::uint32_t depth) {
    static constexpr DashKind kForward{
        {160u, 0u, 2u}, 48u, 64u, 136u, accion_luchador::embestida_adelante, 50u,
        {0x0029CCBCu, 0x0029CCF0u, 0x0029CCF8u, 0x0029CD14u, 0x0029CD2Cu, 0x0029CD54u, 0x0029CD64u, 0x0029CD7Cu, 0x0029CD88u, 0x0029CDB8u, 0x0029CDCCu,
         {0x0029CDD8u, 0x0029CE0Cu}, 0x0029CE18u, 0x0029CE20u, 0x0029CCC4u},
        {}};
    return enter_dash(c, depth, kForward, 0u);
}

// fighter_enter_dash_back_0108_0029CA60(a0 = luchador): embiste hacia atras (accion 0x108), invulnerable los primeros cuadros.
// MOD-HOOK: esquivar hacia atras: dato::embestida_atras_tiempo_invulnerable (8 cuadros). El movimiento es el 60.
bool fighter_enter_dash_back_0108_0029CA60(Cpu &c, std::uint32_t depth) {
    static constexpr DashKind kBack{
        kDashTurnedFrame, kDashTurnedTarget, kDashTurnedEffect, kDashTurnedHeading, accion_luchador::embestida_atras, 60u,
        {0x0029CA7Cu, 0x0029CAB0u, 0x0029CAB8u, 0x0029CAD4u, 0x0029CAECu, 0x0029CB14u, 0x0029CB24u, 0x0029CB3Cu, 0x0029CB48u, 0x0029CB78u, 0x0029CB8Cu,
         {0x0029CBC8u, 0x0029CC00u}, 0x0029CC0Cu, 0x0029CC74u, 0x0029CA84u},
        {dato::embestida_atras_tiempo_invulnerable, 0x0029CB98u, 0x0029CBA4u, 0x0029CBB0u, 0x0029CBC0u, 0x0029CC6Cu}};
    return enter_dash(c, depth, kBack, reg(c, gp) - gp_::giro_efecto_embestida_atras);
}

// fighter_enter_dash_side_down_0109_0029C5E0(a0 = luchador): embiste hacia el costado de abajo (accion 0x109), invulnerable los primeros cuadros.
// MOD-HOOK: esquivar hacia un costado: dato::embestida_lateral_tiempo_invulnerable (8 cuadros), el mismo para los dos lados. El movimiento es el 80.
bool fighter_enter_dash_side_down_0109_0029C5E0(Cpu &c, std::uint32_t depth) {
    static constexpr DashKind kSideDown{
        kDashTurnedFrame, kDashTurnedTarget, kDashTurnedEffect, kDashTurnedHeading, accion_luchador::embestida_lateral_abajo, 80u,
        {0x0029C5FCu, 0x0029C630u, 0x0029C638u, 0x0029C654u, 0x0029C66Cu, 0x0029C694u, 0x0029C6A4u, 0x0029C6BCu, 0x0029C6C8u, 0x0029C6F8u, 0x0029C70Cu,
         {0x0029C748u, 0x0029C780u}, 0x0029C78Cu, 0x0029C7F4u, 0x0029C604u},
        {dato::embestida_lateral_tiempo_invulnerable, 0x0029C718u, 0x0029C724u, 0x0029C730u, 0x0029C740u, 0x0029C7ECu}};
    return enter_dash(c, depth, kSideDown, reg(c, gp) - gp_::giro_efecto_embestida_lateral_abajo);
}

// fighter_enter_dash_side_up_010A_0029C820(a0 = luchador): lo mismo hacia el costado de arriba (accion 0x10A), con el movimiento 70.
bool fighter_enter_dash_side_up_010A_0029C820(Cpu &c, std::uint32_t depth) {
    static constexpr DashKind kSideUp{
        kDashTurnedFrame, kDashTurnedTarget, kDashTurnedEffect, kDashTurnedHeading, accion_luchador::embestida_lateral_arriba, 70u,
        {0x0029C83Cu, 0x0029C870u, 0x0029C878u, 0x0029C894u, 0x0029C8ACu, 0x0029C8D4u, 0x0029C8E4u, 0x0029C8FCu, 0x0029C908u, 0x0029C938u, 0x0029C94Cu,
         {0x0029C988u, 0x0029C9C0u}, 0x0029C9CCu, 0x0029CA34u, 0x0029C844u},
        {dato::embestida_lateral_tiempo_invulnerable, 0x0029C958u, 0x0029C964u, 0x0029C970u, 0x0029C980u, 0x0029CA2Cu}};
    return enter_dash(c, depth, kSideUp, reg(c, gp) - gp_::giro_efecto_embestida_lateral_arriba);
}

// ---- La carrera ----

// fighter_enter_run_010B_0029BF40(a0 = luchador): pasa de la embestida a la carrera (accion 0x10B). Si ya corre, no hace nada. Los ids 29 en adelante usan el
// movimiento de correr libre, sin sonido ni efecto en el suelo.
// MOD-HOOK: velocidad de la carrera: aca no hay ninguna; el movimiento es kMotionRun (51) o kMotionFreeRun (90), y lo que avanza parece salir de esa animacion.
// MOD-HOOK: cuanto gira hacia el rival al empezar: kFull, de una vez, si el coseno con el rival llega a kMinimumCosine (0,25).
bool fighter_enter_run_010B_0029BF40(Cpu &c, std::uint32_t depth) {
    static constexpr OriginalFrame kFrame{128u, 0u, 2u};
    static constexpr GroundEffectReturns kEffectReturns{0x0029C060u, 0x0029C094u};
    constexpr std::uint32_t kEffectMatrix = 48u;  // en la pila
    constexpr std::uint32_t kMotionRun = 51u, kMotionFreeRun = 90u, kRunSound = 45u;
    constexpr Float kBlend{f32(3.0f)}, kFull{f32(1.0f)}, kMinimumCosine{f32(0.25f)};
    Guest g{&c, depth};
    std::uint64_t &fighter = c.r[s0].d[0], &node = c.r[s1].d[0];
    const auto field = [&](std::uint32_t offset) { return u32(fighter) + offset; };

    const std::uint64_t fighter_argument = c.r[a0].d[0];
    const std::uint32_t frame = kFrame.open(c);
    fighter = fighter_argument;
    const std::uint32_t action = ld16(field(luchador::accion));
    const bool running = action == ld16(reg(c, gp) - gp_::valor_accion_carrera);
    leave_in_v1(c, action);
    cost(c, 9);
    if (running) {
        cost(c, 6);
        return kFrame.close(c);
    }

    reset_time_scale(u32(fighter));
    cost(c, 7);
    if (!call_game(c, depth, fn::clear_twelve_slot_table_0028F6B0, 0x0029BF88u, field(luchador::pistas_movimiento))) return true;
    cost(c, 7);
    if (!call_game(c, depth, fn::fighter_set_action_0029E440, 0x0029BFA4u, fighter, estado_accion::desplazamiento, accion_luchador::carrera, 0)) return true;

    cost(c, 4);
    std::uint32_t group = character_group(c, ld16(field(luchador::id_personaje)));
    c.r[v0].d[0] = group;  // lo mira la traduccion despues del corte
    if (group == 0u && cut_point(c, 0x0029BFCCu)) return true;
    cost(c, 9);
    if (group == 0u) {
        if (!call_game(c, depth, fn::fighter_play_motion_002A6AA0, 0x0029BFF0u, fighter, kMotionRun, 1, kBlend)) return true;
        cost(c, 3);
        if (!call_game(c, depth, fn::fighter_start_common_sound_002A73E0, 0x0029BFFCu, fighter, kRunSound)) return true;
    } else {
        if (!call_game(c, depth, fn::fighter_play_motion_002A6AA0, 0x0029C0BCu, fighter, kMotionFreeRun, 1, kBlend)) return true;
        for (const std::uint32_t foot : {luchador::apoyo_a, luchador::apoyo_b}) st8(field(foot), 1u);
        for (const std::uint32_t mark : {luchador::apoyo_a_marca, luchador::apoyo_b_marca}) st8(field(mark), 0u);
        cost(c, 8);
        if (cut_point(c, 0x0029BFFCu)) return true;
    }
    cost(c, 2);
    if (!call_game(c, depth, fn::clear_twelve_slot_table_0028F6B0, 0x0029C004u, field(luchador::pistas_movimiento))) return true;
    st8(field(luchador::bandera_pistas_movimiento), 0u);
    st8(field(luchador::bandera_fin_carrera), 0u);
    st16(field(luchador::golpes_seguidos), 0u);

    const bool face_rival = ld8(current_combat(c) + combate::sin_entrada) != 0u;
    cost(c, 7);
    if (face_rival) {
        cost(c, 6);
        if (!call_game(c, depth, fn::fighter_turn_to_rival_0029F410, 0x0029C0F4u, fighter, kFull, kMinimumCosine)) return true;
        cost(c, 2);
    } else {
        cost(c, 1);
    }
    const std::uint32_t character = ld16(field(luchador::id_personaje));
    c.r[a0].d[0] = character;  // lo mira la traduccion despues del corte
    if (face_rival && cut_point(c, 0x0029C024u)) return true;

    cost(c, 3);
    group = character_group(c, character);
    leave_in_v1(c, group);
    if (group == 0u && cut_point(c, 0x0029C048u)) return true;
    cost(c, 3);
    if (group != 0u) {
        cost(c, 5);
        return kFrame.close(c);
    }
    node = word(ld32(field(luchador::puntero_nodo)));
    cost(c, 3);
    if (!place_ground_effect(g, fighter, u32(node), frame + kEffectMatrix, false, kEffectReturns)) return true;
    cost(c, 2);
    if (cut_point(c, 0x0029BF64u)) return true;
    cost(c, 6);
    return kFrame.close(c);
}

// fighter_update_run_010B_0029BC30(a0 = luchador): un cuadro de la carrera. Junta los motivos para frenar y, si hay alguno, llama a la frenada al final.
// MOD-HOOK: velocidad de la carrera: reset_time_scale deja luchador::escala_tiempo en 1 en cada cuadro. Es el tiempo propio del luchador: con otro valor despues de
// MOD-HOOK: esa llamada todo lo suyo corre mas rapido o mas lento, la carrera incluida.
// MOD-HOOK: que frena la carrera: cada brake_if. Para que dure un tiempo maximo, agregar uno con luchador::tiempo_accion.
bool fighter_update_run_010B_0029BC30(Cpu &c, std::uint32_t depth) {
    static constexpr OriginalFrame kFrame{128u, 0u, 4u};
    constexpr std::uint32_t kRunSound = 45u;
    constexpr Float kBlendTimeUp{f32(3.0f)};
    Guest g{&c, depth};
    std::uint64_t &fighter = c.r[s3].d[0], &brakes = c.r[s2].d[0], &ended = c.r[s1].d[0], &time_up = c.r[s0].d[0];
    const auto field = [&](std::uint32_t offset) { return u32(fighter) + offset; };
    const auto brake_if = [&](bool reason) {
        if (!reason) return;
        brakes = 1u;
        cost(c, 1);
    };

    const std::uint64_t fighter_argument = c.r[a0].d[0];
    const std::uint32_t frame = kFrame.open(c);
    fighter = fighter_argument;
    brakes = 0u;
    ended = 0u;
    reset_time_scale(u32(fighter));
    cost(c, 18);
    if (!check_clock(c, depth, 0x0029BC8Cu, time_up)) return true;
    cost(c, 2);
    if (time_up != 0u) {
        cost(c, 5);
        if (!call_game(c, depth, fn::fighter_enter_idle_0100_0029DE50, 0x0029BE40u, fighter, 0, kBlendTimeUp)) return true;
        cost(c, 2);
        ended = 1u;
        if (cut_point(c, 0x0029BCA0u)) return true;
    }
    cost(c, 2);
    brake_if(ended != 0u);

    // Aunque ya haya vuelto a quieto por el reloj, sigue con el resto.
    cost(c, 2);
    if (!call_game(c, depth, fn::fighter_enter_bba_0800_00292B50, 0x0029BCB4u, fighter)) return true;
    cost(c, 2);
    brake_if(c.r[v0].d[0] != 0u);

    cost(c, 1);
    if (!before_guard_allowed(c, Float{ld32(field(luchador::tiempo_accion))})) {
        cost(c, 2);
        st8(field(luchador::bandera_pistas_movimiento), 0u);
        if (cut_point(c, 0x0029BD7Cu)) return true;
    }

    // El sonido de la carrera, que los ids 29 en adelante no tienen.
    cost(c, 4);
    std::uint32_t group = character_group(c, ld16(field(luchador::id_personaje)));
    leave_in_v1(c, group);
    if (group == 0u && cut_point(c, 0x0029BDA4u)) return true;
    cost(c, 3);
    if (group == 0u) {
        cost(c, 3);
        if (!call_game(c, depth, fn::fighter_keep_common_sound_002A72F0, 0x0029BE64u, fighter, kRunSound)) return true;
        cost(c, 2);
    } else {
        cost(c, 1);
    }
    const std::uint32_t hit_stage = ld8(field(luchador::choque_escenario));
    leave_in_v1(c, hit_stage);
    if (group == 0u && cut_point(c, 0x0029BDB4u)) return true;

    cost(c, 2);
    brake_if(hit_stage != 0u);
    cost(c, 3);
    brake_if(ld8(field(luchador::cuerpos_en_contacto)) != 0u);
    cost(c, 3);
    brake_if(ld8(field(luchador::lejos_del_rival)) != 0u);

    // Los ids 29 en adelante frenan solos cerca del primer luchador del primer equipo, igual que corriendo libre.
    cost(c, 4);
    group = character_group(c, ld16(field(luchador::id_personaje)));
    leave_in_v1(c, group);
    if (group == 0u && cut_point(c, 0x0029BE08u)) return true;
    cost(c, 5);
    if (group != 0u) {
        cost(c, 4);
        if (!call_game(c, depth, fn::team_get_fighter_0028A510, 0x0029BE84u, current_combat(c) + combate::equipos, 0)) return true;
        const bool near = near_target(g, u32(fighter), u32(c.r[v0].d[0]), frame);
        cost(c, near ? 1 : 0);
        brake_if(near);
        if (cut_point(c, 0x0029BE1Cu)) return true;
    } else {
        leave_in_v1(c, 1u);
    }

    cost(c, 2);
    if (brakes == 0u) {
        cost(c, 8);
        return kFrame.close(c);
    }
    cost(c, 2);
    if (!call_game(c, depth, fn::fighter_enter_run_stop_010C_0029BAF0, 0x0029BF20u, fighter)) return true;
    cost(c, 7);
    return kFrame.close(c);
}

// ---- La velocidad ----
//
// Un empuje (golpe, guardia, lanzamiento) deja en el luchador velocidad_horizontal y velocidad_subida; estas funciones lo pasan a vel_x, vel_y y vel_z, y
// fighter_integrate_velocity_002A62C0 lo aplica a la posicion en cada cuadro. vel_y positiva es hacia abajo. Caminar, correr y embestir no pasan por aca.

// Borra la velocidad de los costados y deja la vertical. `scratch`: donde el original arma el vector (0, 0, 0, 1), en la pila.
void stop_horizontal(Guest &g, std::uint32_t fighter, std::uint32_t scratch) {
    Cpu &c = *g.c;
    store_origin(scratch);
    const Float vertical = g.read_float(fighter + luchador::vel_y);
    g.copy128(scratch, fighter + luchador::vel_x, v1);
    const Float still_w{ld32(reg(c, gp) - gp_::velocidad_w_inicial_luchador)};
    g.write_float(fighter + luchador::vel_w, still_w);
    g.write_float(fighter + luchador::vel_y, vertical);
    leave_in_f0(c, still_w);
}

// fighter_velocity_rotate_toward_rival_002A61C0(a0 = luchador): lo pone de cara al rival y arma la velocidad que lo aleja: luchador::velocidad_horizontal hacia su
// espalda. La vertical queda en 0. Si el rival esta en un Big Bang Attack (0x800), se pone de frente
// segun hacia donde mira el rival (su giro mas media vuelta) y no segun donde esta.
// MOD-HOOK: direccion y fuerza de todo empuje: kBackwards x luchador::velocidad_horizontal. Con 1,0 los golpes atraen en vez de alejar; con 0,5 empujan la mitad.
bool fighter_velocity_rotate_toward_rival_002A61C0(Cpu &c, std::uint32_t depth) {
    constexpr OriginalFrame kFrame{208u, 0u, 2u};
    constexpr std::uint32_t kRotation = 48u, kTurned = 112u, kRotationCopy = 128u, kPush = 192u;  // en la pila
    static constexpr NodeRotationReturns kRotationReturns{0x002A6254u, 0x002A625Cu, 0x002A6264u, 0x002A6270u};
    constexpr Float kBackwards{f32(-1.0f)};
    Guest g{&c, depth};
    std::uint64_t &fighter = c.r[s0].d[0], &rival_in_bba = c.r[s1].d[0];
    const auto field = [&](std::uint32_t offset) { return u32(fighter) + offset; };

    const std::uint64_t fighter_argument = c.r[a0].d[0];
    const std::uint32_t frame = kFrame.open(c);
    fighter = fighter_argument;
    rival_in_bba = 0u;
    const std::uint32_t rival = ld32(field(luchador::rival));
    cost(c, 8);
    if (rival != 0u) {
        cost(c, 2);
        if (!call_game(c, depth, fn::return_self_if_field_84_zero_002B0C30, 0x002A61E8u, rival)) return true;
        cost(c, 2);
        if (c.r[v0].d[0] != 0u) {
            const bool same = ld16(reg(c, v0) + luchador::accion) == ld16(reg(c, gp) - gp_::valor_accion_bba_del_rival);
            cost(c, same ? 6 : 4);
            if (same) rival_in_bba = 1u;
        }
    }

    cost(c, 3);
    if (u8(rival_in_bba) != 0u) {
        if (cut_point(c, 0x002A621Cu)) return true;
        cost(c, 2);
        if (!call_game(c, depth, fn::fighter_set_node_rotation_from_rival_0029F2E0, 0x002A6224u, fighter)) return true;
        cost(c, 1);
    } else {
        cost(c, 2);
        c.r[v0].d[0] = word(kOne.bits);  // lo mira la traduccion despues del corte
        if (cut_point(c, 0x002A6208u)) return true;
        cost(c, 3);
        if (!call_game(c, depth, fn::fighter_turn_to_rival_usual_angle_0029F3F0, 0x002A6214u, fighter, kOne)) return true;
        cost(c, 2);
    }

    // (0, 0, -velocidad) girado como el luchador.
    const Float push = g.mul(kBackwards, g.read_float(field(luchador::velocidad_horizontal)));
    store_origin(frame + kPush);
    g.write_float(frame + kPush + 8u, push);
    cost(c, 11);
    if (!copy_node_rotation(c, depth, ld32(field(luchador::puntero_nodo)), frame, kRotation, kRotationCopy, kRotationReturns)) return true;
    cost(c, 4);
    if (!call_game(c, depth, fn::vec4_transform_mat4_003239D0, 0x002A6280u, frame + kTurned, frame + kPush, frame + kRotationCopy)) return true;
    g.copy128(frame + kTurned, frame + kPush, v1);
    g.copy128(frame + kTurned, field(luchador::vel_x), v1);
    const Float still_w{ld32(reg(c, gp) - gp_::velocidad_w_inicial_luchador)};
    g.write_float(field(luchador::vel_w), still_w);
    leave_in_f0(c, still_w);
    cost(c, 11);
    return kFrame.close(c);
}

// fighter_integrate_velocity_002A62C0(a0 = luchador): un cuadro de la velocidad: suma vel_x, vel_y y vel_z por el tiempo del cuadro a la posicion, borra la de los
// costados si choco con el escenario, y frena al que no esta en el aire hasta detenerlo.
// MOD-HOOK: cuanto patina quien recibe un empuje: luchador::frenado_horizontal, lo que pierde de velocidad por unidad de tiempo. Mas alto, se detiene antes.
// MOD-HOOK: camara lenta de un estado: los efectos 10, 11 y 15 achican el paso del cuadro (dato::escala_tiempo_efecto_*: 0,9, 0,8 y 0,5).
// MOD-HOOK: rebotar en la pared: la rama de luchador::choque_escenario borra la velocidad de los costados; invertirla ahi hace que rebote.
bool fighter_integrate_velocity_002A62C0(Cpu &c, std::uint32_t depth) {
    static constexpr OriginalFrame kFrame{144u, 16u, 3u};
    static constexpr SlowStepReturns kSlowReturns{0x002A6304u, 0x002A63D4u, 0x002A6318u, 0x002A6324u};
    constexpr std::uint32_t kStill = 80u, kMoved = 96u, kMovedCopy = 112u, kBrakeZ = 136u, kBrakeX = 140u;  // en la pila
    Guest g{&c, depth};
    std::uint64_t &fighter = c.r[s0].d[0];
    std::uint64_t &position = c.r[s1].d[0];                                // al principio
    std::uint64_t &velocity_z = c.r[s1].d[0], &velocity_x = c.r[s2].d[0];  // al frenar, donde estan
    std::uint32_t &step = c.f[20];                                         // tiempo del cuadro
    std::uint32_t &share_z = c.f[21], &share_x = c.f[22];                  // que parte de la velocidad va en cada eje
    const auto field = [&](std::uint32_t offset) { return u32(fighter) + offset; };
    const auto finish = [&](std::uint32_t frame, int cycles) {
        share_x = ld32(frame + 8u);
        share_z = ld32(frame + 4u);
        step = ld32(frame);
        cost(c, cycles);
        return kFrame.close(c);
    };

    const std::uint64_t fighter_argument = c.r[a0].d[0];
    const std::uint32_t frame = kFrame.open(c);
    st32(frame + 8u, share_x);
    st32(frame + 4u, share_z);
    st32(frame, step);
    fighter = fighter_argument;
    const Float w{ld32(reg(c, gp) - gp_::velocidad_w_al_mover)};
    st32(field(luchador::vel_w), w.bits);
    leave_in_f0(c, w);
    const std::uint32_t suspended = ld8(field(luchador::movimiento_suspendido));
    leave_in_v1(c, suspended);
    cost(c, 13);
    if (suspended != 0u) return finish(frame, 9);

    step = ld32(field(luchador::dt));
    cost(c, 4);
    if (!slow_step(c, depth, u32(fighter), kSlowReturns)) return true;

    position = word(ld32(field(luchador::puntero_nodo)) + 48u);
    cost(c, 6);
    if (!call_game(c, depth, fn::vec4_scale_00323B10, 0x002A6350u, frame + kMoved, field(luchador::vel_x), Float{step})) return true;
    store_origin(frame + kMovedCopy);
    g.copy128(frame + kMoved, frame + kMovedCopy, v1);
    move_by(c, u32(position), frame + kMovedCopy);
    cost(c, 24);
    if (ld8(field(luchador::choque_escenario)) != 0u) {
        stop_horizontal(g, u32(fighter), frame + kStill);
        cost(c, 11);
        if (cut_point(c, 0x002A63B0u)) return true;
    }

    // En el aire no se frena.
    const std::uint32_t state = ld16(field(luchador::estado_accion));
    leave_in_v1(c, state);
    const bool airborne = state == ld16(reg(c, gp) - gp_::valor_estado_aire);
    cost(c, 4);
    if (airborne) return finish(frame, 10);

    velocity_x = word(field(luchador::vel_x));
    velocity_z = word(field(luchador::vel_z));
    const Float x = g.read_float(velocity_x), z = g.read_float(velocity_z);
    c.facc = fp::ee::mul(c.fcr31, z.bits, z.bits);
    const Float speed{fp::ee::sqrt(c.fcr31, fp::ee::madd(c.fcr31, c.facc, x.bits, x.bits))};
    share_z = speed.bits;  // el original usa ese registro para las dos cosas
    const bool stopped = less_or_equal(c, speed, kZero);
    leave_in_f0(c, kZero);
    cost(c, 14);
    if (!stopped) {
        // Reparte el frenado entre los dos ejes, para que no cambie la direccion.
        cost(c, 7);
        if (!call_game(c, depth, fn::libm_fabsf_0011CF48, 0x002A64BCu, g.div(x, speed))) return true;
        share_x = c.f[0];
        cost(c, 7);
        if (!call_game(c, depth, fn::libm_fabsf_0011CF48, 0x002A64D8u, g.div(g.read_float(velocity_z), Float{share_z}))) return true;
        share_z = c.f[0];
        step = g.mul(Float{step}, g.read_float(field(luchador::frenado_horizontal))).bits;
        g.write_float(frame + kBrakeX, g.mul(Float{step}, Float{share_x}));
        cost(c, 8);
        if (!call_game(c, depth, fn::fighter_velocity_approach_zero_002A9550, 0x002A64F8u, velocity_x, frame + kBrakeX)) return true;
        g.write_float(velocity_x, Float{c.f[0]});
        g.write_float(frame + kBrakeZ, g.mul(Float{step}, Float{share_z}));
        cost(c, 6);
        if (!call_game(c, depth, fn::fighter_velocity_approach_zero_002A9550, 0x002A6510u, velocity_z, frame + kBrakeZ)) return true;
        g.write_float(velocity_z, Float{c.f[0]});
        cost(c, 2);
        if (cut_point(c, 0x002A6450u)) return true;
    }

    // Con un pie en el suelo no sigue bajando.
    const bool foot_a = ld8(field(luchador::apoyo_a_en_suelo)) != 0u;
    const bool grounded = foot_a || ld8(field(luchador::apoyo_b_en_suelo)) != 0u;
    leave_in_v1(c, grounded ? 1u : 0u);  // lo mira la traduccion despues del corte
    cost(c, foot_a ? 5 : grounded ? 8 : 7);
    if (foot_a && cut_point(c, 0x002A6474u)) return true;
    cost(c, 2);
    if (grounded) {
        const bool rising = less(c, g.read_float(field(luchador::vel_y)), kZero);
        leave_in_f0(c, kZero);
        cost(c, 6);
        if (!rising) {
            const Float resting{ld32(reg(c, gp) - gp_::velocidad_vertical_apoyado)};
            g.write_float(field(luchador::vel_y), resting);
            leave_in_f0(c, resting);
            cost(c, 3);
            if (cut_point(c, 0x002A63C0u)) return true;
            return finish(frame, 10);
        }
    }
    return finish(frame, 9);
}

// ---- El limite de distancia con el rival ----

// Cuanto hay que girar para mirar de `own` a `rival`, sin contar la altura, entre -pi y pi: el angulo con (0, 0, -1), con el signo segun de que lado esta. Deja en 0 el
// angulo si los dos estan en el mismo lugar. Devuelve false si hubo un corte.
struct PlaneAngle {
    // Puntos de retorno del original.
    struct Returns {
        std::uint32_t direction, normalized, reference, dot, clamped, angle, widened, checked, done;
    };
    static constexpr std::uint32_t kReference = 144u, kDirection = 160u, kNormalized = 176u, kCosine = 396u;  // en la pila
    static constexpr Returns kAt{0x002A3054u, 0x002A3060u, 0x002A3080u, 0x002A308Cu, 0x002A30A0u, 0x002A30ACu, 0x002A30B8u, 0x002A30C0u, 0x002A2F4Cu};
    Cpu &c;
    std::uint32_t depth, frame;
    // Lo que sobrevive a las llamadas (y donde lo busca la traduccion).
    std::uint32_t &unsigned_angle = c.f[21], &angle = c.f[22], &rival_x = c.f[23], &own_x = c.f[24];  // las dos x, con el signo cambiado

    template <class... A> bool call_game(std::uint32_t target, std::uint32_t back, A... values) {
        return clean::call_game(c, depth, target, back, values...);
    }

    bool measure(std::uint32_t own, std::uint32_t rival) {
        constexpr Float kMinusOne{f32(-1.0f)};
        angle = 0u;
        const Float own_z{ld32(own + 8u)}, rival_z{ld32(rival + 8u)};
        rival_x = negated(Float{ld32(rival)}).bits;
        own_x = negated(Float{ld32(own)}).bits;
        const bool same_x = equal(c, Float{own_x}, Float{rival_x});
        cost(c, 13);
        if (same_x) {
            cost(c, 3);
            if (equal(c, own_z, rival_z)) return true;
        }

        const Float z{fp::ee::sub(c.fcr31, rival_z.bits, own_z.bits)}, x{fp::ee::sub(c.fcr31, rival_x, own_x)};
        cost(c, 7);
        if (!call_game(fn::op_set_vec4_components_from_floats_0013B800, kAt.direction, frame + kDirection, x, z, kZero, kOne)) return false;
        cost(c, 3);
        if (!call_game(fn::vec4_normalized_copy_0013B7A0, kAt.normalized, frame + kNormalized, c.r[v0].d[0])) return false;
        cost(c, 8);
        if (!call_game(fn::op_set_vec4_components_from_floats_0013B800, kAt.reference, frame + kReference, kZero, kMinusOne, kZero, kOne)) return false;
        cost(c, 3);
        if (!call_game(fn::call_vec3_dot_0013B780, kAt.dot, frame + kNormalized, c.r[v0].d[0])) return false;
        st32(frame + kCosine, c.f[0]);
        cost(c, 5);
        if (!call_game(fn::float_clamp_pointed_value_to_range_0013B740, kAt.clamped, frame + kCosine, reg(c, gp) - gp_::coseno_minimo_al_rival,
                       reg(c, gp) - gp_::coseno_maximo_al_rival))
            return false;
        st32(frame + kCosine, c.f[0]);
        cost(c, 3);
        if (!call_game(fn::maybe_forward_angle_double_math_call_0011D270, kAt.angle, Float{c.f[0]})) return false;
        unsigned_angle = c.f[0];
        cost(c, 3);
        if (!call_game(fn::convert_float_to_double_0011F118, kAt.widened, Float{unsigned_angle})) return false;
        cost(c, 2);
        if (!call_game(fn::double_is_nan_0011CB60, kAt.checked, c.r[v0].d[0])) return false;
        cost(c, 2);
        if (c.r[v0].d[0] == 0u) {
            if (less(c, Float{rival_x}, Float{own_x})) unsigned_angle = negated(Float{unsigned_angle}).bits;
            angle = unsigned_angle;
            cost(c, 7);
        }
        return !cut_point(c, kAt.done);
    }
};

// fighter_limit_rival_distance_002A2DA0(a0 = luchador): no deja que se aleje demasiado del rival: si lo que se movio en este cuadro mas la distancia entre los dos pasa
// de dato::distancia_maxima_al_rival (70), lo acerca lo mismo que se movio y le borra la velocidad de los costados. Solo con combate::sin_entrada y si es el
// luchador en juego de su equipo. La llama fighter_update_motion_002A24B0 antes de mirar los choques con el escenario.
// MOD-HOOK: que tan lejos pueden estar los dos luchadores: dato::distancia_maxima_al_rival (70). La camara y las tecnicas a distancia cuentan con ese limite.
bool fighter_limit_rival_distance_002A2DA0(Cpu &c, std::uint32_t depth) {
    constexpr OriginalFrame kFrame{400u, 32u, 2u};
    // En la pila: los tres giros, la velocidad en 0, lo que se movio, la distancia, el paso de vuelta sin girar y girado, las dos posiciones y el angulo con su tabla.
    constexpr std::uint32_t kTurn = 80u, kStill = 192u, kMoved = 208u, kAway = 224u, kTurnCopy = 240u, kStep = 304u, kTurned = 320u, kRival = 336u, kOwn = 352u,
                            kTurnedCopy = 368u, kAngle = 384u;
    constexpr std::uint32_t kAngleTable = dato::tv_angulo, kAngleTableAt = 4u, kSetAngle = 12u;  // el angulo se guarda entre -pi y pi
    constexpr Float kHalfTurn{f32(3.14159274f)};
    Guest g{&c, depth};
    std::uint64_t &fighter = c.r[s1].d[0], &rival = c.r[s0].d[0];
    std::uint32_t &moved = c.f[20];
    const auto field = [&](std::uint32_t offset) { return u32(fighter) + offset; };
    const auto finish = [&](std::uint32_t frame, int cycles) {
        for (std::uint32_t i = 0u; i < 5u; ++i) c.f[20u + i] = ld32(frame + 4u * i);
        cost(c, cycles);
        return kFrame.close(c);
    };
    // El luchador en juego del equipo que quedo en v0, o 0. Deja en v1 lo que deja el original.
    const auto active_fighter = [&] {
        constexpr std::uint32_t kMembers = 64u, kActive = 128u, kNobody = 0xFFFFu;
        const std::uint32_t team = reg(c, v0), active = ld16(team + kActive);
        cost(c, active == kNobody ? 8 : 9);
        const std::uint32_t slot = team + 4u * u32(i32(std::int16_t(active)));
        leave_in_v1(c, active == kNobody ? word(~0u) : word(slot));
        return active == kNobody ? 0u : ld32(slot + kMembers);
    };

    const std::uint64_t fighter_argument = c.r[a0].d[0];
    const std::uint32_t frame = kFrame.open(c);
    for (std::uint32_t i = 0u; i < 5u; ++i) st32(frame + 4u * i, c.f[20u + i]);
    st8(u32(fighter_argument) + luchador::lejos_del_rival, 0u);
    const std::uint32_t no_entrance = ld8(current_combat(c) + combate::sin_entrada);
    leave_in_v1(c, no_entrance);
    fighter = fighter_argument;
    cost(c, 14);
    if (no_entrance == 0u) return finish(frame, 10);

    cost(c, 2);
    if (!call_game(c, depth, fn::get_word_at_88_002B0C20, 0x002A2DE0u, fighter)) return true;
    const std::uint64_t own_active = word(active_fighter());
    leave_in_v1(c, own_active);
    if (own_active != fighter) return finish(frame, 10);
    cost(c, 2);
    if (!call_game(c, depth, fn::fighter_get_opposite_team_002B0C00, 0x002A2E14u, fighter)) return true;
    rival = word(active_fighter());
    if (rival == 0u) return finish(frame, 10);

    // Lo que se movio en este cuadro y la distancia al rival, sin contar la altura.
    store_direction(g, frame + kMoved, field(luchador::posicion_buscada), field(luchador::posicion_previa), Float{ld32(reg(c, gp) - gp_::limite_rival_altura)});
    cost(c, 15);
    if (!call_game(c, depth, fn::vec3_length_00323E30, 0x002A2E7Cu, frame + kMoved)) return true;
    moved = c.f[0];
    g.copy128(ld32(u32(rival) + luchador::puntero_nodo) + 48u, frame + kRival, a1);
    g.copy128(ld32(field(luchador::puntero_nodo)) + 48u, frame + kOwn, v1);
    store_direction(g, frame + kAway, frame + kRival, frame + kOwn, Float{ld32(reg(c, gp) - gp_::limite_rival_altura)});
    cost(c, 30);
    if (!call_game(c, depth, fn::vec3_length_00323E30, 0x002A2EF4u, frame + kAway)) return true;
    const Float reach = g.add(Float{moved}, Float{c.f[0]}), limit = g.read_float(dato::distancia_maxima_al_rival);
    const bool near = less_or_equal(c, reach, limit);
    leave_in_v1(c, dato::distancia_maxima_al_rival);
    leave_in_f0(c, limit);
    cost(c, 6);
    if (near) return finish(frame, 10);

    // Demasiado lejos: un paso hacia el rival, del mismo largo que lo que se movio.
    st8(field(luchador::lejos_del_rival), 1u);
    PlaneAngle toward{c, depth, frame};
    if (!toward.measure(ld32(field(luchador::puntero_nodo)) + 48u, ld32(u32(rival) + luchador::puntero_nodo) + 48u)) return true;
    st32(frame + kAngle + kAngleTableAt, kAngleTable);
    cost(c, 11);
    if (!call_game(c, depth, ld32(ld32(frame + kAngle + kAngleTableAt) + kSetAngle), 0x002A2F78u, frame + kAngle, g.add(kHalfTurn, Float{toward.angle}))) return true;
    cost(c, 2);
    if (!call_game(c, depth, fn::mat4_set_identity_cached_00137DB0, 0x002A2F80u, frame + kTurn)) return true;
    cost(c, 3);
    if (!call_game(c, depth, fn::mat4_pre_rotate_a_00137D00, 0x002A2F8Cu, frame + kTurn, frame + kAngle)) return true;
    cost(c, 3);
    if (!call_game(c, depth, fn::mat4_copy_00137CA0, 0x002A2F98u, frame + kTurnCopy, c.r[v0].d[0])) return true;
    store_origin(frame + kStep);
    g.write_float(frame + kStep + 8u, Float{moved});
    cost(c, 9);
    if (!call_game(c, depth, fn::vec4_transform_mat4_003239D0, 0x002A2FBCu, frame + kTurned, frame + kStep, frame + kTurnCopy)) return true;
    store_origin(frame + kTurnedCopy);
    g.copy128(frame + kTurned, frame + kTurnedCopy, a0);
    stop_horizontal(g, u32(fighter), frame + kStill);
    move_by(c, field(luchador::posicion_buscada), frame + kTurnedCopy);
    return finish(frame, 40);
}

// ---- Caer y aterrizar ----

// fighter_enter_fall_010D_0029BA40(a0 = luchador): se queda sin suelo y cae (accion 0x10D). Si ya cae, no hace nada. Cada cuadro lo sigue
// fighter_update_fall_010D_0029B870.
// MOD-HOOK: caerse de un borde: kMotionFall con kBlend cuadros de mezcla. El envion se pierde aca (stand_still): para que caiga hacia adelante, quitar esa llamada.
bool fighter_enter_fall_010D_0029BA40(Cpu &c, std::uint32_t depth) {
    static constexpr OriginalFrame kFrame{64u, 0u, 1u};
    constexpr std::uint32_t kStill = 32u;  // en la pila
    constexpr std::uint32_t kMotionFall = 170u;
    constexpr Float kBlend{f32(3.0f)};
    std::uint64_t &fighter = c.r[s0].d[0];

    const std::uint64_t fighter_argument = c.r[a0].d[0];
    const std::uint32_t frame = kFrame.open(c);
    const std::uint32_t action = ld16(u32(fighter_argument) + luchador::accion);
    const bool falling = action == ld16(reg(c, gp) - gp_::valor_accion_caida);
    leave_in_v1(c, action);
    fighter = fighter_argument;
    cost(c, 7);
    if (!falling) {
        reset_time_scale(u32(fighter));
        cost(c, 11);
        if (!call_game(c, depth, fn::fighter_set_action_0029E440, 0x0029BA90u, fighter, estado_accion::desplazamiento, accion_luchador::caida, 0)) return true;
        cost(c, 6);
        if (!call_game(c, depth, fn::fighter_play_motion_002A6AA0, 0x0029BAA8u, fighter, kMotionFall, 1, kBlend)) return true;
        stand_still(c, u32(fighter), frame + kStill);
        st16(u32(fighter) + luchador::golpes_seguidos, 0u);
        st8(u32(fighter) + kByte16984, 0u);
        cost(c, 12);
        if (cut_point(c, 0x0029BA5Cu)) return true;
    }
    cost(c, 5);
    return kFrame.close(c);
}

// fighter_enter_landing_010E_0029B970(a0 = luchador): toca el suelo despues de caer (accion 0x10E): suena, se detiene y apoya los pies. Si ya aterriza, no hace nada.
// MOD-HOOK: aterrizar: sonido kSound y movimiento kMotionLanding, sin mezcla. Un danio por caida va aca, al principio.
bool fighter_enter_landing_010E_0029B970(Cpu &c, std::uint32_t depth) {
    static constexpr OriginalFrame kFrame{64u, 0u, 1u};
    constexpr std::uint32_t kStill = 32u;  // en la pila
    constexpr std::uint32_t kSound = 51u, kMotionLanding = 180u;
    std::uint64_t &fighter = c.r[s0].d[0];

    const std::uint64_t fighter_argument = c.r[a0].d[0];
    const std::uint32_t frame = kFrame.open(c);
    const std::uint32_t action = ld16(u32(fighter_argument) + luchador::accion);
    const bool landing = action == ld16(reg(c, gp) - gp_::valor_accion_aterrizaje);
    leave_in_v1(c, action);
    fighter = fighter_argument;
    cost(c, 7);
    if (!landing) {
        reset_time_scale(u32(fighter));
        cost(c, 8);
        if (!call_game(c, depth, fn::fighter_play_common_sound_002A74B0, 0x0029B9B4u, fighter, kSound, 0)) return true;
        cost(c, 7);
        if (!call_game(c, depth, fn::fighter_set_action_0029E440, 0x0029B9D0u, fighter, estado_accion::desplazamiento, accion_luchador::aterrizaje, 0)) return true;
        cost(c, 5);
        if (!call_game(c, depth, fn::fighter_play_motion_002A6AA0, 0x0029B9E4u, fighter, kMotionLanding, 0, kZero)) return true;
        stand_still(c, u32(fighter), frame + kStill);
        st16(u32(fighter) + luchador::golpes_seguidos, 0u);
        plant_feet(u32(fighter));
        st8(u32(fighter) + kByte16984, 0u);
        leave_in_v1(c, 1u);
        cost(c, 17);
        if (cut_point(c, 0x0029B98Cu)) return true;
    }
    cost(c, 5);
    return kFrame.close(c);
}

// ---- Cuanto lleva la accion ----
//
// Las preguntan el control del jugador y el de la maquina. Comparan cuadros enteros: luchador::tiempo_accion sin la fraccion y recortado a 16 bits.

// `kLimit`: la direccion del limite. Contesta 1 si todavia no llego (`kBefore`) o si ya llego.
template <std::uint32_t kLimit, bool kBefore>
bool compare_action_frames(Cpu &c) {
    const Float frames = Guest::from_int(to_u16_points(c, Float{ld32(argument(c, 0) + luchador::tiempo_accion)})), limit = Guest::from_int(ld16(kLimit));
    const bool answer = less(c, frames, limit) == kBefore;
    leave_in_f0(c, limit);
    cost(c, answer ? 18 : 19);
    return return_unsigned(c, answer ? 1u : 0u);
}
// Si ya pasaron los primeros cuadros de la embestida o de la carrera, en los que no se puede cubrir (20).
constexpr auto fighter_action_past_first_frames_0029C120 = compare_action_frames<dato::embestida_cuadros_sin_guardia, false>;
// Si la accion recien empieza (menos de 24 cuadros).
constexpr auto fighter_action_is_early_0029C1F0 = compare_action_frames<dato::umbral_tiempo_accion_corto, true>;

// fighter_dash_can_become_run_0029C2C0(a0 = luchador): 1 si embiste hacia adelante hace mas de dato::embestida_cuadros_hasta_carrera cuadros (10). Que ademas haya que sostener el boton
// lo mira quien pregunta.
// MOD-HOOK: que otra embestida pueda pasar a carrera: gp_::accion_gp_30480 es la unica accion que sirve (0x107, hacia adelante).
bool fighter_dash_can_become_run_0029C2C0(Cpu &c) {
    const std::uint32_t fighter = argument(c, 0), whole = to_whole(c, Float{ld32(fighter + luchador::tiempo_accion)}), frames = whole & 0xFFFFu;
    const bool long_enough = frames > ld16(dato::embestida_cuadros_hasta_carrera);
    const std::uint32_t action = long_enough ? ld16(fighter + luchador::accion) : 0u;
    leave_in_f0(c, Float{whole});
    leave_in_v1(c, long_enough ? action : frames);
    cost(c, long_enough ? 13 : 9);
    return return_unsigned(c, long_enough && action == ld16(reg(c, gp) - gp_::accion_gp_30480) ? 1u : 0u);
}

// fighter_may_dash_again_0029CE40(a0 = luchador): 1 si puede empezar otra embestida. Solo la frena estar en una que lleva dato::tiempo_minimo_de_embestida cuadros o menos (32; hay un
// valor por direccion, y con 0 no espera).
// MOD-HOOK: encadenar embestidas: el tiempo de cada direccion esta en kDashes.
bool fighter_may_dash_again_0029CE40(Cpu &c) {
    struct Dash {
        std::uint32_t action, least_frames;  // y donde esta el tiempo minimo
        int cycles;
    };
    constexpr std::uint32_t kFirst = dato::tiempo_minimo_de_embestida;
    constexpr Dash kDashes[] = {{accion_luchador::embestida_lateral_abajo, kFirst + 16u, 6}, {accion_luchador::embestida_lateral_arriba, kFirst + 16u, 9},
                                {accion_luchador::embestida_atras, kFirst + 8u, 13}, {accion_luchador::embestida_adelante, kFirst, 16}};
    const std::uint32_t fighter = argument(c, 0), state = ld16(fighter + luchador::estado_accion);
    const bool moving = state == estado_accion::desplazamiento;
    const std::uint32_t action = moving ? ld16(fighter + luchador::accion) : state;
    Float least = kZero;
    int cycles = moving ? 15 : 0;
    leave_in_v1(c, moving ? accion_luchador::embestida_adelante : estado_accion::desplazamiento);
    for (const Dash &dash : kDashes) {
        if (!moving || action != dash.action) continue;
        least = Float{ld32(dash.least_frames)};
        cycles = dash.cycles;
        leave_in_v1(c, 0x00470000u);
    }
    c.r[a1].d[0] = action;
    c.f[1] = least.bits;
    leave_in_f0(c, kZero);
    cost(c, 10 + cycles);
    if (equal(c, least, kZero)) {
        cost(c, 2);
        c.r[v0].d[0] = 1u;
        if (cut_point(c, 0x0029CED8u)) return true;
        cost(c, 4);
        return return_unsigned(c, 1u);
    }
    const Float time{ld32(fighter + luchador::tiempo_accion)};
    const bool long_enough = !less_or_equal(c, time, least);
    leave_in_f0(c, time);
    cost(c, long_enough ? 9 : 6);
    return return_unsigned(c, long_enough ? 1u : 0u);
}

// ---- A que rival mira ----
//
// En la carrera entre casas hay varios rivales y se puede quedar sin ninguno (luchador::rival en 0). En una pelea comun (combate::sin_entrada) el que habia no se suelta.

constexpr std::uint32_t kPoseMethod = 60u;  // de la tabla virtual del luchador: copia su matriz en a0

// Si dos puntos, ya copiados en la pila, estan a menos de dato::distancia_maxima_al_rival (70), sin contar la altura. Arma en `scratch` la direccion que los une. Deja en f0 esa distancia al
// cuadrado.
bool within_rival_reach(Cpu &c, std::uint32_t scratch, std::uint32_t one, std::uint32_t other) {
    Guest g{&c, 0u};
    store_direction(g, scratch, other, one, g.read_float(reg(c, gp) - gp_::distancia_libre_altura));
    const Float farthest = g.read_float(dato::distancia_maxima_al_rival), x = g.read_float(scratch), height = g.read_float(scratch + 4u), z = g.read_float(scratch + 8u);
    const Float limit = g.mul(farthest, farthest);
    c.facc = fp::ee::mul(c.fcr31, height.bits, height.bits);
    c.facc = fp::ee::madd(c.fcr31, c.facc, x.bits, x.bits);
    leave_in_f0(c, limit);
    cost(c, 29);
    return less(c, Float{fp::ee::madd(c.fcr31, c.facc, z.bits, z.bits)}, limit);
}
// Si en este combate se puede cambiar de rival. Deja en v1 el byte que mira.
bool may_change_rival(Cpu &c) {
    const std::uint32_t fixed = ld8(current_combat(c) + combate::sin_entrada);
    leave_in_v1(c, fixed);
    cost(c, 4);
    return fixed == 0u;
}

// fighter_review_rival_0029F010(a0 = luchador): en cada cuadro, si el rival quedo lejos (solo en la carrera) o su metodo +96 contesta que ya no cuenta, busca otro.
bool fighter_review_rival_0029F010(Cpu &c, std::uint32_t depth) {
    static constexpr OriginalFrame kFrame{208u, 0u, 1u};
    constexpr std::uint32_t kDirection = 32u, kRivalPose = 48u, kPose = 112u, kRivalPlace = 176u, kPlace = 192u;  // en la pila
    constexpr std::uint32_t kStillCountsMethod = 96u;
    std::uint64_t &fighter = c.r[s0].d[0];
    Guest g{&c, depth};
    const auto rival = [&] { return ld32(u32(fighter) + luchador::rival); };
    const auto method = [](std::uint32_t object, std::uint32_t slot) { return ld32(ld32(object + luchador::tabla_virtual) + slot); };

    const std::uint64_t fighter_argument = c.r[a0].d[0];
    const std::uint32_t frame = kFrame.open(c);
    fighter = fighter_argument;
    cost(c, 6);
    if (rival() == 0u) {
        leave_in_v1(c, 0u);
        cost(c, 5);
        return kFrame.close(c);
    }
    cost(c, 5);
    if (!call_game(c, depth, method(u32(fighter), kPoseMethod), 0x0029F044u, frame + kPose, fighter)) return true;
    g.copy128(frame + kPose + matriz_de_nodo::traslacion, frame + kPlace, v0);
    cost(c, 8);
    if (!call_game(c, depth, method(rival(), kPoseMethod), 0x0029F064u, frame + kRivalPose, rival())) return true;
    g.copy128(frame + kRivalPose + matriz_de_nodo::traslacion, frame + kRivalPlace, a1);

    const bool near = within_rival_reach(c, frame + kDirection, frame + kPlace, frame + kRivalPlace);
    bool change;
    if (near) {
        cost(c, 5);
        if (!call_game(c, depth, method(rival(), kStillCountsMethod), 0x0029F10Cu, rival())) return true;
        const std::uint32_t counts = u8(c.r[v0].d[0]);
        leave_in_v1(c, counts);
        cost(c, 3);
        change = counts == 0u;
    } else {
        change = may_change_rival(c);
    }
    if (change) {
        cost(c, 2);
        if (!call_game(c, depth, fn::fighter_pick_near_rival_0029F140, near ? 0x0029F120u : 0x0029F0F0u, fighter)) return true;
        cost(c, 2);
        if (cut_point(c, 0x0029F028u)) return true;
    }
    cost(c, change ? 5 : 4);
    return kFrame.close(c);
}

// fighter_pick_near_rival_0029F140(a0 = luchador): toma por rival al mas cercano del otro equipo que este a menos de 70 unidades; si es el que ya tenia y hay otro, a ese otro. Si no
// queda ninguno, en la carrera se queda sin rival. Tambien la llaman los ataques cuando empiezan sin rival.
// MOD-HOOK: como se elige el rival: aca. Los dos mas cercanos quedan en `candidates`, en orden.
bool fighter_pick_near_rival_0029F140(Cpu &c, std::uint32_t depth) {
    static constexpr OriginalFrame kFrame{256u, 0u, 3u};
    constexpr std::uint32_t kDirection = 64u, kCandidatePose = 80u, kCandidatePlace = 144u, kPose = 160u, kPlace = 224u, kCandidates = 248u;  // en la pila
    constexpr std::uint32_t kTeamNumber = 60u, kMost = 2u;
    std::uint64_t &changed = c.r[s0].d[0], &chosen = c.r[s1].d[0], &fighter = c.r[s2].d[0];  // en `changed` va primero el rival que tenia
    Guest g{&c, depth};
    const auto pose_method = [](std::uint32_t object) { return ld32(ld32(object + luchador::tabla_virtual) + kPoseMethod); };

    const std::uint64_t fighter_argument = c.r[a0].d[0];
    const std::uint32_t frame = kFrame.open(c), candidates = frame + kCandidates;
    fighter = fighter_argument;
    chosen = 0u;
    changed = word(ld32(u32(fighter) + luchador::rival));
    cost(c, 13);
    if (!call_game(c, depth, pose_method(u32(fighter)), 0x0029F174u, frame + kPose, fighter)) return true;
    g.copy128(frame + kPose + matriz_de_nodo::traslacion, frame + kPlace, v0);
    cost(c, 10);
    if (!call_game(c, depth, fn::fighter_get_opposite_team_002B0C00, 0x0029F19Cu, fighter)) return true;
    const std::uint32_t other_team = ld16(u32(c.r[v0].d[0]) + kTeamNumber);
    cost(c, 6);
    if (!call_game(c, depth, fn::team_collect_fighters_nearest_to_point_0027FF80, 0x0029F1B4u, current_combat(c), frame + kPlace, other_team, candidates, kMost)) return true;

    const std::uint32_t found = u32(c.r[v0].d[0]) & 0xFFFFu;
    cost(c, 4);
    if (found == 1u) {
        const std::uint64_t only = word(ld32(candidates));
        const bool is_new = only != changed;
        if (is_new) chosen = only;
        cost(c, is_new ? 5 : 3);
    } else {
        cost(c, 2);
        if (found != 0u) {
            chosen = word(ld32(candidates));
            cost(c, 4);
            if (chosen == changed) {
                chosen = word(ld32(candidates + 4u));
                cost(c, 2);
                if (cut_point(c, 0x0029F1F4u)) return true;
            }
        }
    }

    changed = 0u;
    cost(c, 2);
    if (chosen != 0u) {
        cost(c, 5);
        if (!call_game(c, depth, pose_method(u32(chosen)), 0x0029F210u, frame + kCandidatePose, chosen)) return true;
        g.copy128(frame + kCandidatePose + matriz_de_nodo::traslacion, frame + kCandidatePlace, a1);
        if (within_rival_reach(c, frame + kDirection, frame + kPlace, frame + kCandidatePlace)) {
            cost(c, 3);
            if (!call_game(c, depth, fn::fighter_set_rival_002B0A80, 0x0029F290u, fighter, chosen)) return true;
            changed = 1u;
            cost(c, 1);
        }
    }
    leave_in_v1(c, changed);
    cost(c, 3);
    if (changed == 0u && may_change_rival(c)) {
        cost(c, 2);
        if (!call_game(c, depth, fn::fighter_clear_rival_and_codes_002B0A90, 0x0029F2B8u, fighter)) return true;
        cost(c, 1);
    }
    cost(c, 6);
    return kFrame.close(c);
}

// ---- Girar hacia el rival ----

// fighter_set_node_rotation_from_rival_0029F2E0(a0 = luchador): queda mirando justo al reves que el rival, de una vez. Sin rival no hace nada. La usa el empuje de un golpe cuando el
// rival esta en un Big Bang Attack: ahi importa hacia donde mira, no donde esta.
bool fighter_set_node_rotation_from_rival_0029F2E0(Cpu &c, std::uint32_t depth) {
    static constexpr OriginalFrame kFrame{432u, 0u, 2u};
    constexpr std::uint32_t kRotation = 48u, kTurn = 112u, kTurned = 176u, kTurnCopy = 240u, kRotationCopy = 304u, kResult = 368u;  // en la pila
    constexpr std::uint32_t kHalfTurn = 30548u;  // de gp: el angulo que se gira, pi
    std::uint64_t &fighter = c.r[s0].d[0], &rival = c.r[s1].d[0];
    Guest g{&c, depth};
    const auto ask = [&](int cycles, std::uint32_t target, std::uint32_t back, auto... values) {
        cost(c, cycles);
        return call_game(c, depth, target, back, values...);
    };

    const std::uint64_t fighter_argument = c.r[a0].d[0];
    const std::uint32_t frame = kFrame.open(c);
    rival = word(ld32(u32(fighter_argument) + luchador::rival));
    fighter = fighter_argument;
    cost(c, 7);
    if (rival != 0u) {
        if (!ask(2, fn::mat4_set_identity_cached_00137DB0, 0x0029F304u, frame + kTurn)) return true;
        if (!ask(3, fn::mat4_pre_rotate_a_00137D00, 0x0029F310u, frame + kTurn, reg(c, gp) - kHalfTurn)) return true;
        if (!ask(3, fn::mat4_copy_00137CA0, 0x0029F31Cu, frame + kTurnCopy, c.r[v0].d[0])) return true;
        cost(c, 3);
        if (!copy_node_rotation(c, depth, ld32(u32(rival) + luchador::puntero_nodo), frame, kRotation, kRotationCopy, {0x0029F328u, 0x0029F330u, 0x0029F338u, 0x0029F344u})) return true;
        if (!ask(4, fn::mat4_multiply_00322740, 0x0029F354u, frame + kTurned, frame + kRotationCopy, frame + kTurnCopy)) return true;
        if (!ask(2, fn::mat4_set_identity_00322CE0, 0x0029F35Cu, frame + kResult)) return true;
        copy_matrix(g, frame + kTurned, frame + kResult, {a2, a1, a0, v1});
        const std::uint32_t node = ld32(u32(fighter) + luchador::puntero_nodo);
        copy_axes(c, frame + kResult, node);
        leave_in_v1(c, word(node));
        cost(c, 29);
    }
    cost(c, 5);
    return kFrame.close(c);
}

// fighter_turn_to_rival_0029F410(a0 = luchador, f12 = cuanto gira: 1.0 = todo, f13 = coseno minimo): gira hacia el rival, sin contar la altura. Si el coseno del angulo que los separa es
// menor que f13 (lo tiene muy de costado o atras) no gira. Sin rival no hace nada.
// MOD-HOOK: que los ataques busquen menos al rival: dato::coseno_minimo_giro_al_rival, hoy -1.0 (gira siempre). Con 0.0 solo gira hacia lo que tiene adelante.
bool fighter_turn_to_rival_0029F410(Cpu &c, std::uint32_t depth) {
    static constexpr OriginalFrame kFrame{304u, 16u, 2u};
    constexpr std::uint32_t kRotation = 64u, kOwn = 128u, kRival = 144u, kRotationCopy = 160u, kForward = 224u, kTurned = 240u, kAway = 256u, kFacing = 272u, kAngle = 296u;  // en la pila
    constexpr std::uint32_t kHeight = 30552u;  // de gp: lo que va en lugar de la altura, 0
    std::uint64_t &rival = c.r[s0].d[0], &fighter = c.r[s1].d[0];
    std::uint32_t &least_cosine = c.f[20], &amount = c.f[21];
    Guest g{&c, depth};
    const auto ask = [&](int cycles, std::uint32_t target, std::uint32_t back, auto... values) {
        cost(c, cycles);
        return call_game(c, depth, target, back, values...);
    };
    const auto node = [](std::uint64_t who) { return ld32(u32(who) + luchador::puntero_nodo); };

    const std::uint64_t fighter_argument = c.r[a0].d[0];
    const std::uint32_t frame = kFrame.open(c);
    st32(frame + 4u, amount);
    st32(frame, least_cosine);
    fighter = fighter_argument;
    rival = word(ld32(u32(fighter) + luchador::rival));
    amount = c.f[12];
    least_cosine = c.f[13];
    cost(c, 11);
    if (rival != 0u) {
        // Hacia donde mira: el eje z del luchador, girado como su nodo.
        cost(c, 3);
        if (!copy_node_rotation(c, depth, node(fighter), frame, kRotation, kRotationCopy, {0x0029F448u, 0x0029F450u, 0x0029F458u, 0x0029F464u})) return true;
        store_origin(frame + kForward);
        g.write_float(frame + kForward + 8u, kOne);
        if (!ask(9, fn::vec4_transform_mat4_003239D0, 0x0029F488u, frame + kTurned, frame + kForward, frame + kRotationCopy)) return true;
        g.copy128(frame + kTurned, frame + kFacing, v1);
        // Hacia donde esta el rival.
        const Float height = g.read_float(reg(c, gp) - kHeight);
        g.copy128(node(fighter) + matriz_de_nodo::traslacion, frame + kOwn, a1);
        g.copy128(node(rival) + matriz_de_nodo::traslacion, frame + kRival, v1);
        store_direction(g, frame + kAway, frame + kOwn, frame + kRival, height);
        if (!ask(35, fn::vec3_normalize_00323F00, 0x0029F514u, frame + kAway)) return true;
        if (!ask(3, fn::vec3_dot_00323DD0, 0x0029F520u, frame + kFacing, frame + kAway)) return true;
        const bool too_far_around = less(c, Float{c.f[0]}, Float{least_cosine});
        cost(c, 3);
        if (!too_far_around) {
            if (!ask(4, fn::call_with_two_stack_vec4s_001453D0, 0x0029F53Cu, frame + kAngle, node(fighter), node(rival))) return true;
            if (!ask(4, fn::fighter_turn_angle_and_rebuild_matrix_0029F570, 0x0029F54Cu, fighter, frame + kAngle, Float{amount})) return true;
        }
    }
    amount = ld32(frame + 4u);
    least_cosine = ld32(frame);
    cost(c, 7);
    return kFrame.close(c);
}

// ---- El cuadro de movimiento: de donde queria ir a donde quedo ----
//
// Al llegar aca, el nodo del luchador ya esta en el lugar nuevo (lo movieron la animacion, el empujon o la carrera). Lo que falta: que no se aleje del rival, que no atraviese el escenario,
// girarlo de a poco, ponerle la figura encima, apoyar los pies y arreglar la sombra y lo que lleva colgado.

struct MoveFrame {
    static constexpr OriginalFrame kFrame{768u, 80u, 7u};
    // En la pila: f20; vectores; y las matrices.
    static constexpr std::uint32_t kSavedStep = 64u, kScratch = 208u, kAway = 224u, kShadowPoint = 240u, kHangingPoint = 256u, kFinalPose = 272u, kFirstPose = 336u;
    static constexpr std::uint32_t kTurned = 400u, kTurnedCopy = 528u, kWanted = 592u, kStopped = 656u, kFrom = 672u, kTo = 688u, kBones = 704u, kOwn = 752u;

    static constexpr std::uint32_t kHeldTable = 16u, kIsHeldMethod = 32u;  // de luchador::puntero_base_virtual: si a este luchador lo mueve otro
    static constexpr std::uint32_t kGroundPointMethod = 404u;              // del luchador: fighter_get_ground_point_or_origin_002A3190
    static constexpr std::uint32_t kReach = 104u;                          // del luchador: que tan lejos del centro llega el cuerpo; tendido, choca con el escenario a esa distancia
    static constexpr std::uint32_t kBonePosition = 112u, kBoneHeight = 116u, kPelvis = 1u;
    static constexpr std::uint32_t kScriptIgnoresStage = 2u;  // bit de luchador::banderas_guion

    static constexpr Float kReachFollow{f32(0.5f)}, kLeastReach{0x3DCCCCCDu}, kMostReach{f32(20.0f)};  // que parte de lo que falta cambia por cuadro; 0,1
    static constexpr Float kHighestSweep{f32(-9.0f)};  // la altura crece hacia abajo
    static constexpr Float kSweep13{f32(2.0f)};        // f13 del choque con el escenario
    static constexpr Float kTurnPart{0x3E19999Au};     // 0,15

    Cpu &c;
    std::uint32_t depth, frame;
    Guest g{&c, depth};
    // Lo que sobrevive a una llamada, donde lo busca la traduccion original.
    std::uint64_t &fighter = c.r[s4].d[0];
    std::uint32_t &step = c.f[20];  // segun la parte: el alcance mas largo, lo que sube el barrido o los cuadros de este luchador

    std::uint32_t at(std::uint32_t offset) const { return u32(fighter) + offset; }
    Float value(std::uint32_t offset) const { return Float{ld32(at(offset))}; }
    std::uint32_t node() const { return ld32(at(luchador::puntero_nodo)); }

    // Todo lo que devuelve bool: false = una llamada no volvio, hay que salir sin tocar nada.
    template <class... A> bool ask(int cycles, std::uint32_t target, std::uint32_t back, A... values) {
        cost(c, cycles);
        return call_game(c, depth, target, back, values...);
    }
    bool finish(int cycles) {
        step = ld32(frame + kSavedStep);
        cost(c, cycles);
        return kFrame.close(c);
    }
    // Los cuadros que pasaron para este luchador, con los efectos que lo frenan.
    bool own_step(int cycles, const SlowStepReturns &back) {
        step = ld32(at(luchador::dt));
        cost(c, cycles);
        return slow_step(c, depth, u32(fighter), back);
    }

    // Que tan lejos del centro llega el cuerpo, visto desde arriba: el mas lejano de tres huesos. Cambia de a poco (kReachFollow), sin pasar de kMostReach.
    bool measure_reach() {
        struct Bone {
            std::uint32_t number;
            int cycles;
            std::uint32_t get, back;
        };
        static constexpr Bone kEnds[] = {{kPelvis, 21, fn::get_272_byte_element_at_868_0014F060, 0x002A254Cu}, {7u, 5, fn::forward_entry1582_00155F00, 0x002A2560u},
                                         {9u, 5, fn::forward_entry1582_00155F00, 0x002A2574u}};
        constexpr std::uint32_t kCount = 3u;
        std::uint64_t &bone = c.r[s3].d[0];
        const std::uint32_t own = frame + kOwn, away = frame + kAway;
        li(c, s1, own + 8u);
        li(c, s2, own + 4u);
        g.copy128(node() + matriz_de_nodo::traslacion, own, v0);
        for (std::uint32_t i = 0u; i < kCount; ++i) store_origin(frame + kBones + 16u * i);
        for (std::uint32_t i = 0u; i < kCount; ++i) {
            if (!ask(kEnds[i].cycles, kEnds[i].get, kEnds[i].back, at(luchador::modelo), kEnds[i].number)) return false;
            g.copy128(reg(c, v0) + kBonePosition, frame + kBones + 16u * i, v0);
        }
        g.write_float(own + 4u, g.read_float(reg(c, gp) - gp_::alcance_altura_propia));
        std::uint32_t &longest = c.f[20];
        longest = 0u;
        bone = 0u;
        li(c, s0, away + 4u);
        li(c, s5, away + 8u);
        li(c, s6, away + 12u);
        cost(c, 9);
        for (bool again = true; again;) {
            const std::uint32_t point = frame + kBones + 16u * (u32(bone) & 0xFFFFu);
            const Float height = g.read_float(reg(c, gp) - gp_::alcance_altura_hueso);
            g.write_float(point + 4u, height);
            g.write_float(away, g.sub(g.read_float(own), g.read_float(point)));
            g.write_float(away + 4u, g.sub(g.read_float(own + 4u), height));
            g.write_float(away + 8u, g.sub(g.read_float(own + 8u), g.read_float(point + 8u)));
            g.write_float(away + 12u, kOne);
            if (!ask(21, fn::vec3_length_00323E30, 0x002A25ECu, away)) return false;
            const bool longer = less(c, Float{longest}, Float{c.f[0]});
            if (longer) longest = c.f[0];
            cost(c, longer ? 5 : 3);
            bone = (bone + 1u) & 0xFFFFu;
            cost(c, 5);
            again = bone < kCount;
            if (again && cut_point(c, 0x002A2598u)) return false;
        }
        const Float before = value(kReach);
        Float reach = g.mul_add(before, kReachFollow, g.sub(Float{longest}, before));
        const bool nothing = less_or_equal(c, reach, kZero);
        if (nothing) reach = kLeastReach;
        cost(c, nothing ? 13 : 10);
        const bool fits = less(c, reach, kMostReach);
        if (!fits) reach = kMostReach;
        cost(c, fits ? 6 : 7);
        g.write_float(at(kReach), reach);
        return true;
    }

    // Si el camino de este cuadro choca con el escenario, se queda donde toca. El barrido se hace a la altura de la pelvis y despues vuelve a la del nodo.
    bool stop_at_stage() {
        cost(c, 3);
        if ((ld16(at(luchador::banderas_guion)) & kScriptIgnoresStage) != 0u) return true;
        cost(c, 3);
        if (ld8(at(luchador::bandera_choque_escenario_activo)) == 0u) return true;
        const std::uint32_t stage = ld32(current_combat(c) + combate::escenario);
        li(c, s0, stage);
        cost(c, 4);
        if (stage == 0u) return true;

        if (!ask(3, fn::get_272_byte_element_at_868_0014F060, 0x002A2784u, at(luchador::modelo), kPelvis)) return false;
        std::uint32_t &raise = c.f[20];
        raise = g.sub(g.read_float(reg(c, v0) + kBoneHeight), g.read_float(node() + matriz_de_nodo::traslacion + 4u)).bits;
        const bool low = less_or_equal(c, Float{raise}, kHighestSweep);
        if (!low) raise = kHighestSweep.bits;
        cost(c, low ? 13 : 14);
        const bool lying = ld8(at(kLyingRadius)) != 0u;
        const Float radius = value(lying ? kReach : kStageRadius);
        cost(c, lying ? 1 : 0);

        const std::uint32_t from = frame + kFrom, to = frame + kTo, stopped = frame + kStopped;
        g.copy128(at(luchador::posicion_previa), from, t1);
        g.copy128(at(luchador::posicion_buscada), to, v0);
        for (const std::uint32_t point : {from, to}) g.write_float(point + 4u, g.add(g.read_float(point + 4u), Float{raise}));
        store_origin(stopped);
        li(c, s0, stopped + 4u);
        if (!ask(34, fn::stage_grid_sweep_movement_resolve_collisions_002AD070, 0x002A2848u, stage, at(luchador::choque_escenario), 0, from, stopped, radius, kSweep13)) return false;
        cost(c, 2);
        if (c.r[v0].d[0] != 0u) {
            g.write_float(stopped + 4u, g.sub(g.read_float(stopped + 4u), Float{raise}));
            g.copy128(stopped, at(luchador::posicion_buscada), v0);
            cost(c, 5);
        }
        return true;
    }

    // Cuanto hace que no choca con el escenario.
    bool count_free_time() {
        cost(c, 3);
        const std::uint32_t counter = at(luchador::tiempo_acumulado_movimiento);
        if (ld8(at(luchador::choque_escenario)) != 0u) {
            st32(counter, 0u);
            cost(c, 1);
            return true;
        }
        if (!own_step(4, {0x002A2B50u, 0x002A2BA0u, 0x002A2B64u, 0x002A2B70u})) return false;
        g.write_float(counter, g.add(g.read_float(counter), Float{step}));
        cost(c, 4);
        return !cut_point(c, 0x002A2874u);
    }

    // Pone el nodo en su lugar y la matriz del luchador donde quedo el nodo. Con luchador::suavizar_orientacion no gira de golpe: se acerca kTurnPart por cuadro.
    bool place_and_turn() {
        const std::uint32_t world = at(luchador::matriz_mundo), wanted = frame + kWanted, turned = frame + kTurnedCopy;
        g.copy128(at(luchador::posicion_buscada), node() + matriz_de_nodo::traslacion, v1);
        li(c, s0, node());
        if (!ask(6, fn::mat4_set_identity_00322CE0, 0x002A288Cu, wanted)) return false;
        copy_matrix(g, reg(c, s0), wanted, {v0, v0, v0, v0});
        cost(c, 12);
        if (ld8(at(luchador::suavizar_orientacion)) == 0u) {
            copy_matrix(g, wanted, world, {v0, v0, v0, v0});
            return ask(10, fn::node_tree_mark_dirty_bit_recursive_003189D0, 0x002A29C0u, world);
        }
        if (!ask(2, fn::mat4_set_identity_00322CE0, 0x002A28C4u, turned)) return false;
        copy_matrix(g, world, turned, {v0, v0, v0, v0});
        if (!own_step(13, {0x002A28F8u, 0x002A2BC4u, 0x002A290Cu, 0x002A2918u})) return false;
        if (!ask(8, fn::mat4_build_from_two_params_00145540, 0x002A294Cu, frame + kTurned, turned, wanted, g.mul(kTurnPart, Float{step}))) return false;
        copy_matrix(g, frame + kTurned, turned, {a2, a1, v1, v0});
        copy_matrix(g, turned, world, {a2, v0, v0, v0});
        if (!ask(17, fn::node_tree_mark_dirty_bit_recursive_003189D0, 0x002A2990u, world)) return false;
        cost(c, 1);
        return true;
    }

    // Le pasa al modelo la altura del piso que tiene debajo. `scratch`: donde queda el punto, en la pila.
    bool tell_ground(std::uint32_t scratch, std::uint32_t back_point, std::uint32_t target, std::uint32_t back) {
        return ask(5, ld32(ld32(at(luchador::tabla_virtual)) + kGroundPointMethod), back_point, frame + scratch, fighter) &&
               ask(4, target, back, at(luchador::modelo), g.read_float(frame + scratch + 4u));
    }
    // La figura va dos veces: la primera para saber donde caen los pies, la segunda con las piernas ya dobladas.
    bool draw_figure() {
        return stand_model(c, depth, fighter, frame, kFirstPose, {0x002A29CCu, 0x002A29D4u, 0x002A2A14u, 0x002A2C2Cu}) &&
               ask(2, fn::fighter_update_foot_ground_ik_002A1CD0, 0x002A2A1Cu, fighter) &&
               stand_model(c, depth, fighter, frame, kFinalPose, {0x002A2A28u, 0x002A2A30u, 0x002A2A70u, 0x002A2C88u}) && update_hanging_effects(c, depth, fighter, 0x002A2A94u) &&
               tell_ground(kHangingPoint, 0x002A2AA8u, fn::fighter_attachment_clamp_height_limit_001F97B0, 0x002A2AB8u) &&
               tell_ground(kShadowPoint, 0x002A2ACCu, fn::fighter_attachment_reset_position_set_y_001F9740, 0x002A2ADCu) &&
               ask(2, fn::fighter_update_ground_shadow_transform_002A14D0, 0x002A2AE4u, fighter);
    }
};

// fighter_update_motion_002A24B0(a0 = luchador): una vez por cuadro, despues de moverlo: lo deja en su lugar definitivo y pone la figura ahi. Si lo mueve otro (un agarre, una escena) no
// hace nada.
// MOD-HOOK: atravesar las paredes: que stop_at_stage no haga nada (o luchador::bandera_choque_escenario_activo en 0). A que distancia choca: kStageRadius, que pone cada accion.
// MOD-HOOK: que tan rapido gira la figura al cambiar de lado: kTurnPart. Un giro inmediato: luchador::suavizar_orientacion en 0.
bool fighter_update_motion_002A24B0(Cpu &c, std::uint32_t depth) {
    const std::uint64_t fighter_argument = c.r[a0].d[0];
    MoveFrame move{c, depth, MoveFrame::kFrame.open(c)};
    Guest &g = move.g;
    st32(move.frame + MoveFrame::kSavedStep, c.f[20]);
    move.fighter = fighter_argument;

    const std::uint32_t mover = ld32(move.at(luchador::puntero_base_virtual));
    if (!move.ask(16, ld32(ld32(mover + MoveFrame::kHeldTable) + MoveFrame::kIsHeldMethod), 0x002A24F0u, mover)) return true;
    const bool held = c.r[v0].d[0] != 0u;
    cost(c, 2);
    if (held) return move.finish(11);

    if (!move.measure_reach()) return true;
    g.copy128(move.node() + matriz_de_nodo::traslacion, move.at(luchador::posicion_buscada), v0);
    if (!move.ask(6, fn::fighter_limit_rival_distance_002A2DA0, 0x002A267Cu, move.fighter)) return true;
    if (!forget_stage_contact(g, move.at(luchador::choque_escenario), move.frame + MoveFrame::kScratch, {v0, 8, 0x002A269Cu})) return true;
    if (!move.stop_at_stage() || !move.count_free_time() || !move.place_and_turn() || !move.draw_figure()) return true;
    if (!move.own_step(4, {0x002A2AF4u, 0x002A2CA0u, 0x002A2B08u, 0x002A2B14u})) return true;
    if (!move.ask(4, fn::character_call_method28_if_flag_bit0_001FAB20, 0x002A2B38u, move.at(luchador::modelo), g.mul(move.value(luchador::escala_animacion), Float{move.step}))) return true;
    return move.finish(12);
}

// ---- Donde pega cada parte del cuerpo, y los datos del ataque (lotes 12 y 13) ----

// Las catorce partes del cuerpo que pegan son catorce objeto_golpe seguidos dentro del luchador. Cada una es una caja: su tamanio (Vec4, en +0) y su centro (desplazamiento_efecto),
// medido desde un nodo del modelo. Las cajas de fabrica estan en una tabla por personaje: una esquina y el tamanio.
struct PartBox {
    static constexpr std::uint32_t kParts = 6944u, kPartBytes = 560u;  // en el luchador
    static constexpr std::uint32_t kOwner = 6928u;                     // en el luchador: equipo << 16 | lugar
    static constexpr std::uint32_t kCharacter = 886u;                  // luchador::id_personaje, std::uint16_t
    static constexpr std::uint32_t kNode = 544u;                       // en la parte, std::uint16_t: el nodo del modelo que sigue
    static constexpr std::uint32_t kBoxes = dato::cajas_golpe_por_personaje, kCharacterBytes = 448u, kBoxBytes = 32u, kBoxSize = 16u;  // 38 personajes, 14 cajas {esquina, tamanio}
    static constexpr std::uint32_t kNodeNameOfPart = dato::nodo_por_parte_golpe;  // 14 std::uint16_t: lugar en la lista de nombres
    static constexpr std::uint32_t kNodeNames = dato::nombres_nodo_esqueleto;     // 23 punteros a nombres
    static constexpr std::uint32_t kFirstWholeShift = 10u, kLastWholeShift = 13u;  // las partes que se corren la caja entera y no la mitad
    static constexpr Float kHalf{f32(0.5f)};

    Guest g;
    std::uint32_t frame;
    Cpu &c = *g.c;

    static std::uint32_t part_of(std::uint64_t fighter, std::uint64_t number) { return u32(fighter) + kParts + kPartBytes * (u32(number) & 0xFFFFu); }
    static std::uint32_t factory_box(std::uint64_t fighter, std::uint64_t number) {
        return kBoxes + kCharacterBytes * ld16(u32(fighter) + kCharacter) + kBoxBytes * (u32(number) & 0xFFFFu);
    }
    // false = la llamada no volvio: hay que salir sin tocar nada (tambien en las que siguen).
    template <class... A> bool ask(int cycles, std::uint32_t target, std::uint32_t back, A... values) {
        cost(c, cycles);
        return call_game(c, g.depth, target, back, values...);
    }
    // Las tres primeras componentes. `to` puede ser uno de los dos.
    void subtract(std::uint32_t to, std::uint32_t from, std::uint32_t what) {
        Float result[3];
        for (std::uint32_t i = 0u; i < 3u; ++i) result[i] = g.sub(Float{ld32(from + 4u * i)}, Float{ld32(what + 4u * i)});
        for (std::uint32_t i = 0u; i < 3u; ++i) st32(to + 4u * i, result[i].bits);
    }
    // Si es una de las cuatro ultimas partes, que cuelgan al reves. El original compara de a una, desde la 13.
    bool shifts_whole(std::uint64_t number) {
        const std::uint32_t part = u32(number) & 0xFFFFu;
        const bool whole = part >= kFirstWholeShift && part <= kLastWholeShift;
        cost(c, whole ? 3 + 3 * static_cast<int>(kLastWholeShift - part) : 13);
        return whole;
    }
};

// object_setup_entry_with_offset_0028D450(a0 = luchador, a1 = parte, a2 = esquina, a3 = tamanio): la cuelga del nodo que le toca, pone el centro en esquina + tamanio / 2 y la enciende.
// Quien llama ya puso el tamanio en la parte, si cambia. MOD-HOOK: el alcance de un golpe del cuerpo: `size` agranda la caja sin tocar el modelo.
bool object_setup_entry_with_offset_0028D450(Cpu &c, std::uint32_t depth) {
    constexpr OriginalFrame kFrame{128u, 0u, 4u};
    constexpr std::uint32_t kHalfSize = 80u, kCenter = 96u, kHalfCopy = 112u;  // en la pila
    const std::uint64_t number = c.r[a1].d[0];
    PartBox box{{&c, depth}, kFrame.open(c)};
    // Donde los busca la traduccion.
    std::uint64_t &part = c.r[s0].d[0], &size = c.r[s1].d[0], &corner = c.r[s2].d[0], &fighter = c.r[s3].d[0];
    fighter = c.r[a0].d[0];
    corner = c.r[a2].d[0];
    size = c.r[a3].d[0];
    part = word(PartBox::part_of(fighter, number));
    const std::uint32_t name = ld32(PartBox::kNodeNames + 4u * ld16(PartBox::kNodeNameOfPart + 2u * (u32(number) & 0xFFFFu)));
    if (!box.ask(28, fn::model_find_part_by_32_bytes_0014F080, 0x0028D4C0u, fighter, name)) return true;
    st16(u32(part) + PartBox::kNode, u16(u32(c.r[v0].d[0])));
    if (!box.ask(6, fn::vec4_scale_00323B10, 0x0028D4D8u, box.frame + kHalfSize, size, PartBox::kHalf)) return true;
    const std::uint32_t half = box.frame + kHalfCopy, center = box.frame + kCenter;
    box.g.copy128(box.frame + kHalfSize, half, v0);
    Float sum[3];
    for (const std::uint32_t i : {2u, 1u, 0u}) sum[i] = box.g.add(Float{ld32(u32(corner) + 4u * i)}, Float{ld32(half + 4u * i)});
    for (std::uint32_t i = 0u; i < 3u; ++i) st32(center + 4u * i, sum[i].bits);
    st32(center + 12u, kOne.bits);
    box.g.copy128(center, u32(part) + objeto_golpe::desplazamiento_efecto, v0);
    if (!box.ask(25, fn::object_store_middle_float_and_call_0016AF20, 0x0028D53Cu, part, half)) return true;
    st8(u32(part) + objeto_golpe::efecto_activo, 1u);
    const std::uint32_t owner = ld32(u32(fighter) + PartBox::kOwner);
    leave_in_v1(c, word(owner));
    st32(u32(part) + objeto_golpe::luchador_propio, owner);
    cost(c, 11);
    return kFrame.close(c);
}

// object_adjust_vec3_for_kind_0028D570(a0 = luchador, a1 = parte, a2 = esquina): cambia de lugar la caja de una parte sin cambiarle el tamanio.
bool object_adjust_vec3_for_kind_0028D570(Cpu &c, std::uint32_t depth) {
    constexpr OriginalFrame kFrame{192u, 0u, 5u};
    constexpr std::uint32_t kSize = 96u, kSizeCopy = 112u, kHalfSize = 128u, kHalfCopy = 144u, kCorner = 160u, kFactorySize = 176u;  // en la pila
    PartBox box{{&c, depth}, kFrame.open(c)};
    // Donde los busca la traduccion.
    std::uint64_t &number = c.r[s0].d[0], &fighter = c.r[s1].d[0], &part = c.r[s2].d[0];
    const std::uint32_t frame = box.frame, given = argument(c, 2);
    number = c.r[a1].d[0];
    fighter = c.r[a0].d[0];
    part = word(PartBox::part_of(fighter, number));
    li(c, s3, frame + kCorner + 8u);
    li(c, s4, frame + kCorner + 4u);
    box.g.copy128(given, frame + kCorner, a1);
    box.g.copy128(PartBox::factory_box(fighter, number) + PartBox::kBoxSize, frame + kFactorySize, a2);  // el original no lo usa
    cost(c, 45);
    if (box.shifts_whole(number)) {
        box.g.copy128(part, frame + kSizeCopy, v0);
        if (!box.ask(12, fn::vec4_scale_00323B10, 0x0028D6C4u, frame + kHalfSize, frame + kSizeCopy, PartBox::kHalf)) return true;
        box.g.copy128(frame + kHalfSize, frame + kHalfCopy, v0);
        box.subtract(frame + kCorner, frame + kCorner, frame + kHalfCopy);
        cost(c, 20);
        if (cut_point(c, 0x0028D65Cu)) return true;
    }
    box.g.copy128(part, frame + kSize, v0);
    if (!box.ask(12, fn::object_setup_entry_with_offset_0028D450, 0x0028D68Cu, fighter, number, frame + kCorner, frame + kSize)) return true;
    cost(c, 9);
    return kFrame.close(c);
}

// effect_entry_setup_with_scaled_offset_0028D730(a0 = luchador, a1 = parte, f12 = escala): la caja de fabrica de su personaje, agrandada desde el centro; en las cuatro ultimas partes, desde
// el otro extremo. MOD-HOOK: el tamanio de las cajas de un personaje: `scale`, o la tabla kBoxes.
bool effect_entry_setup_with_scaled_offset_0028D730(Cpu &c, std::uint32_t depth) {
    constexpr OriginalFrame kFrame{240u, 0u, 5u};
    constexpr std::uint32_t kHalfAgain = 96u, kHalfAgainCopy = 112u, kHalfGrowth = 128u, kHalfCopy = 144u, kScaled = 160u, kGrowth = 176u, kScaledCopy = 192u, kCorner = 208u, kSize = 224u;
    const Float scale{c.f[12]};
    PartBox box{{&c, depth}, kFrame.open(c)};
    // Donde los busca la traduccion.
    std::uint64_t &number = c.r[s3].d[0], &fighter = c.r[s4].d[0];
    const std::uint32_t frame = box.frame, factory = PartBox::factory_box(c.r[a0].d[0], c.r[a1].d[0]);
    fighter = c.r[a0].d[0];
    number = c.r[a1].d[0];
    li(c, s0, frame + kCorner + 8u);
    li(c, s1, frame + kCorner + 4u);
    li(c, s2, frame + kSize);
    box.g.copy128(factory, frame + kCorner, v1);
    box.g.copy128(factory + PartBox::kBoxSize, frame + kSize, v0);
    if (!box.ask(38, fn::vec4_scale_00323B10, 0x0028D7C8u, frame + kScaled, frame + kSize, scale)) return true;
    box.g.copy128(frame + kScaled, frame + kScaledCopy, v0);
    box.subtract(frame + kGrowth, frame + kScaledCopy, frame + kSize);
    st32(frame + kGrowth + 12u, kOne.bits);
    box.g.copy128(frame + kScaledCopy, frame + kSize, v0);
    if (!box.ask(27, fn::vec4_scale_00323B10, 0x0028D834u, frame + kHalfGrowth, frame + kGrowth, PartBox::kHalf)) return true;
    box.g.copy128(frame + kHalfGrowth, frame + kHalfCopy, a0);
    box.subtract(frame + kCorner, frame + kCorner, frame + kHalfCopy);
    cost(c, 23);
    if (box.shifts_whole(number)) {
        if (!box.ask(5, fn::vec4_scale_00323B10, 0x0028D8F8u, frame + kHalfAgain, frame + kGrowth, PartBox::kHalf)) return true;
        box.g.copy128(frame + kHalfAgain, frame + kHalfAgainCopy, v0);
        box.subtract(frame + kCorner, frame + kCorner, frame + kHalfAgainCopy);
        cost(c, 20);
        if (cut_point(c, 0x0028D8C8u)) return true;
    }
    if (!box.ask(5, fn::object_setup_entry_with_offset_0028D450, 0x0028D8DCu, fighter, number, frame + kCorner, frame + kSize)) return true;
    cost(c, 9);
    return kFrame.close(c);
}

// attack_state_set_fields_from_arguments_0028E3B0(a0 = los datos de un ataque; el resto, en el orden de abajo): los llena todos menos el estado alterado. Devuelve a0.
bool attack_state_set_fields_from_arguments_0028E3B0(Cpu &c) {
    namespace campo = estado_luchador;
    const std::uint32_t attack = argument(c, 0), stack = reg(c, sp);  // los dos ultimos argumentos van por la pila
    st32(attack + campo::ataque_danio, c.f[12]);
    ld128(align16(reg(c, t0)), c.r[t4]);  // el vector, antes que lo demas: podria ser parte de estos mismos datos
    st32(attack + campo::ataque_velocidad_horizontal, c.f[13]);
    st32(attack + campo::ataque_frenado_horizontal, c.f[14]);
    st32(attack + campo::ataque_velocidad_subida, c.f[15]);
    st32(attack + campo::ataque_duracion_tambaleo, c.f[16]);
    st16(attack + campo::ataque_efecto, u16(argument(c, 1)));
    st16(attack + campo::ataque_sonido, u16(argument(c, 2)));
    st16(attack + campo::ataque_sonido_banco2, u16(argument(c, 3)));
    store_origin(attack + campo::ataque_vector);  // solo se ve si los datos no estan alineados a 16 bytes
    st128(align16(attack + campo::ataque_vector), c.r[t4]);
    st32(attack + campo::ataque_freno_escala, c.f[17]);
    st32(attack + campo::ataque_freno_duracion, c.f[18]);
    st16(attack + campo::ataque_freno_activo, u16(reg(c, t1)));
    st16(attack + campo::ataque_id_objeto_adjunto, u16(reg(c, t2)));
    st16(attack + campo::ataque_tipo_bloqueo, u16(reg(c, t3)));
    st8(attack + campo::ataque_quita_vida_en_guardia, u8(ld8(stack)));
    leave_in_v1(c, ld8(stack + 8u));
    st8(attack + campo::ataque_conserva_caida, u8(reg(c, v1)));
    cost(c, 26);
    return return_self(c);
}

// ---- Vaciar y reiniciar las pistas de un movimiento (lotes 12 y 13) ----

// luchador::pistas_movimiento: el reloj (+0), la marca de que no se repite (+4) y doce pistas de 92 bytes desde +8 (la 0 no se usa). Lo que hace cada campo: fighter_motion_events_coroutine_0028E7F0.
struct MotionTracks {
    static constexpr std::uint32_t kClock = 0u, kStopped = 4u, kFirst = 8u, kBytes = 92u, kCount = 12u;
    static constexpr std::uint32_t kRecords = 0u, kNext = 4u, kWindow = 8u, kDone = 10u, kSlots = 12u, kClose = 72u, kPending = 76u;  // de cada pista
    static constexpr std::uint32_t kSlotCount = 15u, kSlotsPerTurn = 5u, kNone = 0xFFFFu;

    Cpu &c;

    static std::uint32_t track(std::uint32_t tracks, std::uint64_t number) { return tracks + kFirst + kBytes * u32(number); }
    // Vuelve al primer registro y cierra la ventana.
    static void rewind(std::uint32_t at) {
        st16(at + kNext, 0u);
        st8(at + kWindow, 0u);
        st16(at + kDone, 0u);
    }
    // Las quince casillas de la ventana, de a cinco. `slot`: el registro donde la traduccion lleva la cuenta. false = hubo un corte.
    bool empty_slots(std::uint32_t at, std::uint64_t &slot, std::uint32_t resume) {
        slot = 0u;
        for (;;) {
            for (std::uint32_t i = 0u; i < kSlotsPerTurn; ++i) st32(at + kSlots + 4u * (u32(slot) + i), 0u);
            slot += kSlotsPerTurn;
            cost(c, 12);
            if (slot >= kSlotCount) return true;
            if (cut_point(c, resume)) return false;
        }
    }
    static void forget_pending(std::uint32_t at) {
        st8(at + kClose, 0u);
        st16(at + kPending, u16(kNone));
    }
    // Las doce. `forget_records`: ademas se queda sin registros. false = hubo un corte.
    bool empty_all(std::uint32_t tracks, bool forget_records, int cycles, std::uint64_t &number, std::uint64_t &slot, std::uint32_t slots_back, std::uint32_t tracks_back) {
        leave_in_v1(c, kNone);
        number = 0u;
        for (;;) {
            const std::uint32_t at = track(tracks, number);
            li(c, a2, at);
            if (forget_records) st32(at + kRecords, 0u);
            rewind(at);
            cost(c, cycles);
            if (!empty_slots(at, slot, slots_back)) return false;
            forget_pending(at);
            cost(c, 6);
            if (++number == kCount) return true;
            if (cut_point(c, tracks_back)) return false;
        }
    }
    // El registro que quedo para la proxima llamada: ninguno, y sin datos.
    static void construct_pending(std::uint32_t at) {
        st16(at + kPending, u16(kNone));
        st16(at + kPending + 2u, u16(kNone));
        st16(at + kPending + 4u, 0u);
        st16(at + kPending + 6u, 0u);
        st32(at + kPending + 8u, 0u);
        st32(at + kPending + 12u, 0u);
    }
};

// effect_slots_init_12_records_0028E700(a0 = las pistas, a1 = pista - 1): las reinicia sin soltar sus registros, y en la elegida (si tiene) se saltea el primero.
bool effect_slots_init_12_records_0028E700(Cpu &c) {
    MotionTracks run{c};
    const std::uint32_t tracks = argument(c, 0);
    std::uint64_t &chosen = c.r[a3].d[0];
    chosen = (argument(c, 1) + 1u) & 0xFFFFu;
    cost(c, 5);
    if (!run.empty_all(tracks, false, 13, c.r[t1].d[0], c.r[t0].d[0], 0x0028E748u, 0x0028E714u)) return true;
    st32(tracks + MotionTracks::kClock, 0u);
    st8(tracks + MotionTracks::kStopped, 0u);
    const std::uint32_t at = MotionTracks::track(tracks, chosen);
    leave_in_v1(c, word(at - MotionTracks::kFirst));
    cost(c, 14);
    if (ld32(at + MotionTracks::kRecords) != 0u) {
        st16(at + MotionTracks::kNext, u16(ld16(at + MotionTracks::kNext) + 1u));
        cost(c, 4);
        if (cut_point(c, 0x0028E7C8u)) return true;
    }
    cost(c, 4);
    return return_word(c, 0u);
}

// motion_tracks_reset_others_matching_code_0028F450(a0 = las pistas, a1 = la que disparo, a2 = el comando): en las demas que tengan la ventana abierta y un registro guardado para ese comando,
// vuelve al principio. Asi un mismo comando no dispara dos pistas.
bool motion_tracks_reset_others_matching_code_0028F450(Cpu &c) {
    // Los quince comandos, desde la ultima casilla hasta la primera: en ese orden los prueba el original. Los de dos bits van arriba.
    static constexpr std::uint32_t kCommands[] = {96u, 129u, 65u, 33u, 17u, 512u, 256u, 128u, 64u, 32u, 16u, 8u, 4u, 2u, 1u};
    constexpr std::uint32_t kLastSlot = 14u, kFrame = 144u, kKept = 8u;
    // Lo que la traduccion tiene en registros durante todo el bucle.
    struct Constant {
        Reg reg;
        std::uint32_t value;
    };
    static constexpr Constant kConstants[] = {{s8, 4u}, {s7, 8u}, {a2, 16u}, {a3, 32u}, {t0, 64u}, {t1, 128u}, {t2, 256u}, {t3, 512u}, {t4, 17u},
                                              {t5, 33u}, {t6, 65u}, {t7, 129u}, {t8, 96u}, {t9, MotionTracks::kNone}, {s0, MotionTracks::kNone}, {a1, 1u}};
    MotionTracks run{c};
    const std::uint32_t tracks = argument(c, 0), command = argument(c, 2) & 0xFFFFu;
    const std::uint64_t fired = c.r[a1].d[0] & 0xFFFFu;
    li(c, sp, reg(c, sp) - kFrame);  // sin guardar ra: no llama a nadie
    for (std::uint32_t i = 0u; i < kKept; ++i) save(c, static_cast<Reg>(s0 + i), 16u * i);
    save(c, s8, 16u * kKept);
    std::uint64_t &number = c.r[s5].d[0], &slot = c.r[s4].d[0];  // donde los busca la traduccion
    c.r[s3].d[0] = fired;
    c.r[s2].d[0] = command;
    for (const Constant &one : kConstants) li(c, one.reg, one.value);
    cost(c, 29);

    std::uint32_t wanted = MotionTracks::kNone;  // un comando que no esta en la lista: el original mira la casilla 65535, muy lejos de la pista
    int search = 32;                             // lo que tarda en encontrarlo
    for (std::uint32_t i = 0u; i <= kLastSlot; ++i)
        if (command == kCommands[i]) {
            wanted = kLastSlot - i;
            search = 2 + 2 * static_cast<int>(i) + (i == 13u ? 1 : i == 14u ? 2 : 0);
        }
    for (number = 1u;;) {
        cost(c, 3);
        if (number != fired) {
            const std::uint32_t at = MotionTracks::track(tracks, number);
            li(c, s1, at);
            cost(c, 12);
            if (ld32(at + MotionTracks::kRecords) != 0u) {
                cost(c, 3);
                if (ld8(at + MotionTracks::kWindow) != 0u) {
                    cost(c, 2 + search + 6);
                    if (ld32(at + MotionTracks::kSlots + 4u * wanted) != 0u) {
                        MotionTracks::rewind(at);
                        cost(c, 4);
                        if (!run.empty_slots(at, slot, 0x0028F638u)) return true;
                        MotionTracks::forget_pending(at);
                        cost(c, 2);
                    }
                }
            }
        }
        cost(c, 5);
        if (++number == MotionTracks::kCount) break;
        if (cut_point(c, 0x0028F4C4u)) return true;
    }
    leave_in_v1(c, 0u);
    for (std::uint32_t i = 0u; i < kKept; ++i) restore(c, static_cast<Reg>(s0 + i), 16u * i);
    restore(c, s8, 16u * kKept);
    cost(c, 11);
    return leave(c, kFrame);
}

// effect_slots_fill_free_record_0028F760(a0 = las pistas, a1 = una lista de registros): se la da a la primera pista libre. Si no queda ninguna, no hace nada.
bool effect_slots_fill_free_record_0028F760(Cpu &c) {
    MotionTracks run{c};
    const std::uint32_t tracks = argument(c, 0), records = argument(c, 1);
    std::uint64_t &number = c.r[t1].d[0];
    cost(c, 1);
    for (number = 0u;;) {
        const std::uint32_t at = MotionTracks::track(tracks, number);
        cost(c, 10);
        if (ld32(at + MotionTracks::kRecords) == 0u) {
            st32(at + MotionTracks::kRecords, records);
            MotionTracks::rewind(at);
            cost(c, 5);
            li(c, t0, at - MotionTracks::kFirst - tracks);  // estos dos, para la traduccion
            li(c, a3, at - MotionTracks::kFirst);
            if (!run.empty_slots(at, c.r[a2].d[0], 0x0028F7A0u)) return true;
            MotionTracks::forget_pending(at);
            leave_in_v1(c, MotionTracks::kNone);
            cost(c, 5);
            break;
        }
        cost(c, 5);
        leave_in_v1(c, 0u);
        if (++number == MotionTracks::kCount) break;
        if (cut_point(c, 0x0028F764u)) return true;
    }
    cost(c, 2);
    return leave(c);
}

// motion_tracks_construct_and_clear_0028F8A0(a0 = las pistas): el constructor. Las vacia dos veces, porque las dos funciones que las vacian (con y sin soltar los registros) quedaron
// adentro. Devuelve a0. El original decide con una division cuantas construir de a ocho; con doce pistas son siempre ocho y tres, y la vuelta de a ocho no se repite.
bool motion_tracks_construct_and_clear_0028F8A0(Cpu &c) {
    constexpr std::uint32_t kUnrolled = 8u;
    MotionTracks run{c};
    const std::uint32_t tracks = argument(c, 0), end = tracks + eventos_movimiento_luchador::tabla_virtual;
    st32(end, dato::tv_eventos_movimiento);
    for (std::uint32_t i = 0u; i <= kUnrolled; ++i) MotionTracks::construct_pending(MotionTracks::track(tracks, i));
    mmi::mult(c, 0, 0xB21642C9u, end - MotionTracks::track(tracks, 1u) + MotionTracks::kBytes - 1u);  // la division por 92: queda en hi y lo
    cost(c, 93);
    li(c, a1, end);
    leave_in_v1(c, MotionTracks::kNone);
    for (std::uint32_t i = kUnrolled + 1u; i < MotionTracks::kCount; ++i) {
        const std::uint32_t at = MotionTracks::track(tracks, i);
        MotionTracks::construct_pending(at);
        li(c, t2, at + MotionTracks::kBytes);
        cost(c, 10);
        if (i + 1u < MotionTracks::kCount && cut_point(c, 0x0028FA14u)) return true;
    }
    cost(c, 3);
    if (!run.empty_all(tracks, true, 14, c.r[t0].d[0], c.r[a3].d[0], 0x0028FA80u, 0x0028FA48u)) return true;
    cost(c, 2);
    if (!run.empty_all(tracks, false, 12, c.r[t0].d[0], c.r[a3].d[0], 0x0028FB00u, 0x0028FAD0u)) return true;
    st32(tracks + MotionTracks::kClock, 0u);
    st8(tracks + MotionTracks::kStopped, 0u);
    cost(c, 4);
    return return_self(c);
}

// ---- Buscar un golpe en un movimiento, el historial del mando y una tabla por numero (lotes 12 y 13) ----

// Los registros con que un movimiento describe sus golpes, en la pista 0 (los reconoce por el tipo, no por el cuadro). Cada golpe son hasta cuatro, uno de cada tipo.
namespace registro_golpe {
constexpr std::uint32_t kBytes = 16u, kType = 2u;
constexpr std::uint32_t kFirstType = 111u, kReaction = 111u, kStartFrame = 112u, kOffset = 113u, kSpeeds = 114u, kLastType = 114u;
constexpr std::uint32_t kEnd = 21u;  // el tipo que entrega y corta
constexpr std::uint32_t kValue = 4u;                                                                   // kReaction y kStartFrame: std::uint16_t. kOffset: tres float
constexpr std::uint32_t kBrakingHundredths = 4u, kStagger = 6u, kHorizontalSpeed = 8u, kUpSpeed = 12u;  // kSpeeds: dos std::uint16_t y dos float
}  // namespace registro_golpe
namespace golpe_leido {
constexpr std::uint32_t reaccion = 0u, cuadro_inicial = 2u, desplazamiento = 16u, velocidad_horizontal = 32u, frenado = 36u, velocidad_subida = 40u, tambaleo = 44u;
}  // namespace golpe_leido

// motion_read_nth_hit_event_parameters_0028E480(a0 = las pistas, a1 = numero de golpe desde 0, a2 = donde escribir): recorre los registros hasta el que corta. Devuelve siempre 1,
// lo haya encontrado o no: quien llama tiene que haber puesto antes los valores de fabrica.
bool motion_read_nth_hit_event_parameters_0028E480(Cpu &c) {
    using namespace registro_golpe;
    constexpr std::uint32_t kFrame = 48u, kVector = 16u, kSeen = 40u, kFirstTrack = 8u;  // en la pila: el vector que arma y cuantos paso de cada tipo
    constexpr Float kHundred{f32(100.0f)};
    // Lo que la traduccion tiene en registros durante todo el bucle.
    struct Constant {
        Reg reg;
        std::uint32_t value;
    };
    static constexpr Constant kConstants[] = {{v0, f32(1.0f)}, {v1, kReaction}, {a0, kStartFrame}, {a1, kOffset}, {a3, kSpeeds}, {t1, kEnd}};
    const std::uint32_t wanted = argument(c, 1) & 0xFFFFu, out = argument(c, 2), records = ld32(argument(c, 0) + kFirstTrack);
    Guest g{&c, 0u};
    li(c, sp, reg(c, sp) - kFrame);  // sin guardar ra: no llama a nadie
    const std::uint32_t stack = reg(c, sp), vector = stack + kVector;
    save(c, s0, 0u);
    for (std::uint32_t type = kFirstType; type <= kLastType; ++type) st16(stack + kSeen + 2u * (type - kFirstType), 0u);
    for (const Constant &one : kConstants) li(c, one.reg, one.value);
    for (const std::uint32_t i : {1u, 2u, 3u}) li(c, static_cast<Reg>(t7 - i), vector + 4u * i);
    li(c, t3, records);
    c.r[t7].d[0] = wanted;
    c.f[2] = kHundred.bits;
    std::uint64_t &number = c.r[t8].d[0], &passed = c.r[s0].d[0];  // donde los tiene la traduccion
    cost(c, 21);
    for (number = 0u;;) {
        const std::uint32_t record = records + kBytes * u32(number), type = ld16(record + kType);
        cost(c, 6);
        if (type == kEnd) break;
        cost(c, type < kFirstType ? 3 : 6);
        if (type >= kFirstType && type <= kLastType) {
            const std::uint32_t seen = stack + kSeen + 2u * (type - kFirstType);
            passed = ld16(seen);
            cost(c, 8);
            if (passed == wanted) {
                if (type == kSpeeds) {
                    const Float braking = g.div(Guest::from_int(ld16(record + kBrakingHundredths)), kHundred);
                    st32(out + golpe_leido::velocidad_horizontal, ld32(record + kHorizontalSpeed));
                    st32(out + golpe_leido::frenado, braking.bits);
                    st32(out + golpe_leido::velocidad_subida, ld32(record + kUpSpeed));
                    leave_in_f0(c, Guest::from_int(ld16(record + kStagger)));
                    st32(out + golpe_leido::tambaleo, c.f[0]);
                    cost(c, 24);
                } else if (type == kOffset) {
                    leave_in_f0(c, Float{ld32(record + kValue)});
                    for (const std::uint32_t i : {2u, 1u, 0u}) st32(vector + 4u * i, ld32(record + kValue + 4u * i));
                    st32(vector + 12u, kOne.bits);
                    g.copy128(vector, out + golpe_leido::desplazamiento, t2);
                    cost(c, 14);
                } else {
                    const bool frame = type == kStartFrame;
                    st16(out + (frame ? golpe_leido::cuadro_inicial : golpe_leido::reaccion), u16(ld16(record + kValue)));
                    cost(c, frame ? 9 : 11);
                }
            }
            st16(seen, u16(ld16(seen) + 1u));
            cost(c, 4);
        }
        cost(c, 3);
        number = (number + 1u) & 0xFFFFu;
        if (cut_point(c, 0x0028E4D4u)) return true;
    }
    restore(c, s0, 0u);
    li(c, v0, 1u);
    cost(c, 4);
    return leave(c, kFrame);
}

// El historial de botones del mando: sesenta cuadros (std::uint16_t cada uno) y cuantos hay, todo en 0. La cuenta la lleva a2, como en la traduccion.
template <std::uint32_t kResume>
bool clear_input_history(Cpu &c) {
    constexpr std::uint32_t kFrames = 60u, kPerTurn = 8u, kLastTurn = 56u, kCount = 120u;
    const std::uint32_t history = argument(c, 0);
    std::uint64_t &next = c.r[a2].d[0];
    next = 0u;
    cost(c, 1);
    for (;;) {
        for (std::uint32_t i = 0u; i < kPerTurn; ++i) st16(history + 2u * (u32(next) + i), 0u);
        next += kPerTurn;
        cost(c, 15);
        if (next == kLastTurn) break;
        if (cut_point(c, kResume)) return true;
    }
    for (std::uint32_t i = kLastTurn; i < kFrames; ++i) st16(history + 2u * i, 0u);
    st16(history + kCount, 0u);
    leave_in_v1(c, word(history + 2u * kLastTurn));
    cost(c, 8);
    return return_nothing(c);
}
// La misma funcion dos veces en el juego: al preparar el control, y despues de un paso o una embestida, para que los mismos botones no la repitan.
constexpr auto clear_halfword_buffer_and_half_120_0028FB70 = clear_input_history<0x0028FB74u>;
constexpr auto fighter_dash_input_history_clear_0028FC40 = clear_input_history<0x0028FC44u>;

// fighter_action_lookup_value_by_id_003BC7F0(a0 = {tabla, -, valor, valor inicial, -}, a1 = numero): busca en la tabla (un std::uint16_t y, en +4, su valor; 65535 la termina) y deja el valor
// en los dos lugares, o 0 si no esta.
bool fighter_action_lookup_value_by_id_003BC7F0(Cpu &c) {
    constexpr std::uint32_t kValue = 8u, kStart = 12u, kElapsed = 16u, kEntryBytes = 8u, kEntryValue = 4u, kEnd = 0xFFFFu;
    const std::uint32_t object = argument(c, 0), wanted = argument(c, 1) & 0xFFFFu;
    for (const std::uint32_t at : {kValue, kStart, kElapsed}) st32(object + at, 0u);
    std::uint64_t &entry = c.r[t0].d[0], &id = c.r[a3].d[0];  // donde los busca la traduccion
    entry = word(ld32(object));
    cost(c, 6);
    if (entry != 0u) {
        id = ld16(u32(entry));
        c.r[a2].d[0] = kEnd;
        cost(c, 4);
        if (id != kEnd) {
            leave_in_v1(c, wanted);
            cost(c, 1);
            for (;;) {
                cost(c, 2);
                if (id == wanted) {
                    const std::uint32_t value = ld32(u32(entry) + kEntryValue);
                    leave_in_v1(c, word(value));
                    st32(object + kStart, value);
                    st32(object + kValue, value);
                    cost(c, 4);
                    break;
                }
                entry = word(u32(entry) + kEntryBytes);
                id = ld16(u32(entry));
                cost(c, 4);
                if (id == kEnd) {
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

// ---- Donde esta cada luchador (ultimas limpias de la auditoria) ----

// store_node_position_minus_offset_0028A210(a0 = luchador): cuanto se movio en este cuadro: la posicion de su nodo menos la que tenia anotada. Va antes que object_copy_vec4_from_80_48_to_112_0028A2F0_0028A2F0, que anota la nueva.
bool store_node_position_minus_offset_0028A210(Cpu &c) {
    constexpr std::uint32_t kFrame = 32u, kPlace = 0u, kMoved = 16u;  // en la pila, sin guardar ra: no llama a nadie
    const std::uint32_t fighter = argument(c, 0), stack = reg(c, sp) - kFrame, moved = stack + kMoved;
    Guest g{&c, 0u};
    g.copy128(ld32(fighter + luchador::puntero_nodo) + matriz_de_nodo::traslacion, stack + kPlace, v1);
    g.write_float(moved + 12u, kOne);
    for (const std::uint32_t axis : {8u, 4u, 0u}) {
        const Float delta = g.sub(g.read_float(stack + kPlace + axis), g.read_float(fighter + luchador::pos_x + axis));
        g.write_float(moved + axis, delta);
        leave_in_f0(c, delta);
    }
    g.copy128(moved, fighter + luchador::delta_x, v1);
    cost(c, 26);
    return return_nothing(c);
}

// object_copy_vec4_from_80_48_to_112_0028A2F0(a0 = luchador): anota donde esta: la posicion de su nodo pasa a luchador::pos_x.
bool object_copy_vec4_from_80_48_to_112_0028A2F0(Cpu &c) {
    const std::uint32_t fighter = argument(c, 0);
    Guest{&c, 0u}.copy128(ld32(fighter + luchador::puntero_nodo) + matriz_de_nodo::traslacion, fighter + luchador::pos_x, v1);
    cost(c, 4);
    return return_nothing(c);
}

// team_find_fighter_slot_0028A4C0(a0 = equipo, a1 = luchador) -> v0: en que lugar del equipo esta, de 0 a 15; -1 si no esta.
bool team_find_fighter_slot_0028A4C0(Cpu &c) {
    constexpr std::uint32_t kFighters = 64u, kSlots = 16u;  // del equipo
    const std::uint32_t team = argument(c, 0);
    const std::uint64_t fighter = c.r[a1].d[0];
    std::uint64_t &slot = c.r[v1].d[0];  // donde lo busca la traduccion
    cost(c, 1);
    for (slot = 0u;;) {
        cost(c, 6);
        if (word(ld32(team + kFighters + 4u * u32(slot))) == fighter) {
            cost(c, 5);
            return return_unsigned(c, slot);
        }
        ++slot;
        cost(c, 5);
        if (slot >= kSlots) break;
        if (cut_point(c, 0x0028A4C4u)) return true;
    }
    cost(c, 3);
    return return_word(c, 0xFFFFFFFFu);
}

// ---- Los valores de fabrica de un golpe (ultimas limpias de la auditoria) ----

// record_reset_with_leading_flag_one_0027A860(a0 = donde): lo que vale un golpe si el movimiento no dice otra cosa. Se llama antes de leerlo (motion_read_nth_hit_event_parameters_0028E480): reaccion 1, desde el
// cuadro 0, sin desplazamiento, sin empuje y sin tambaleo.
bool record_reset_with_leading_flag_one_0027A860(Cpu &c) {
    constexpr std::uint32_t kReaction = 0u, kStartFrame = 2u, kOffset = 16u, kSpeeds = 32u;  // los de golpe_leido; desde kSpeeds, cuatro decimales
    constexpr std::uint32_t kFrame = 16u;                                                     // la pila: un Vec4 en cero
    const std::uint32_t hit = argument(c, 0), zeros = reg(c, sp) - kFrame;
    st16(hit + kReaction, 1u);
    st16(hit + kStartFrame, 0u);
    for (std::uint32_t i = 0u; i < 16u; i += 4u) st32(zeros + i, 0u);
    Guest{&c, 0u}.copy128(zeros, hit + kOffset, v1);
    for (std::uint32_t i = 0u; i < 16u; i += 4u) st32(hit + kSpeeds + i, 0u);
    cost(c, 16);
    return return_nothing(c);
}

}  // namespace clean
