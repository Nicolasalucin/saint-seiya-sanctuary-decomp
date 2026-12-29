// fighter: el piso, las funciones que no pueden ser corrutinas, en C++ comun (etapa 4). Lo incluye overrides_clean.cpp, despues de
// fighter_clean.cpp. El resto del piso esta en fighter_ground_tasks.cpp.
//
// Sus puntos de retorno no estan en config/overrides.txt: lo que sobrevive a una llamada va en los registros y la pila del original (ver "Funciones que
// llaman a otras sin ser corrutinas" en fighter_clean.cpp).
// Comprobacion: python tools/re/etapa4_check.py 297640 297160 297940 2A3120 2A3190 2A3B70 2A14D0 2A1CD0 2A23F0 2A36F0 2A3200

namespace clean {

// fighter_enter_ground_hit_0502_00297640(a0 = luchador): el golpe contra el suelo mas fuerte (accion 0x502): clavado en el lugar, con sonido, voz y
// vibracion del mando. Llegan aca los lanzamientos 0x402 y 0x40A. No deja recuperarse de pie, como si hacen 0x500 y 0x501.
// MOD-HOOK: impacto fuerte contra el suelo: movimiento (kMotion), sonido (kSound), voz (kVoice) y vibracion (dato::vibracion_golpe_suelo_fuerte). Un danio al
// MOD-HOOK: caer va al principio, llamando a change_life_method con f12 negativo. Para que rebote, poner vel_y negativo en lugar de la velocidad en cero.
bool fighter_enter_ground_hit_0502_00297640(Cpu &c, std::uint32_t depth) {
    constexpr OriginalFrame kFrame{64u, 0u, 1u};
    constexpr std::uint32_t kStill = 32u;  // velocidad (0, 0, 0, 1) que se arma en la pila
    constexpr std::uint32_t kAction = 0x502u, kMotion = 1090u, kSound = 36u, kVoice = 23u;
    constexpr std::uint32_t kVibrateMethod = 220u;  // de la tabla virtual del control: a1 = fuerza, f12 = cuadros
    std::uint64_t &fighter = c.r[s0].d[0];
    const auto field = [&](std::uint32_t offset) { return u32(fighter) + offset; };

    const std::uint64_t argument = c.r[a0].d[0];
    const std::uint32_t frame = kFrame.open(c);
    fighter = argument;
    cost(c, 10);
    if (!call_game(c, depth, fn::fighter_set_action_0029E440, 0x00297668u, fighter, estado_accion::tendido, kAction, 0)) return true;
    cost(c, 5);
    if (!call_game(c, depth, fn::fighter_play_motion_002A6AA0, 0x0029767Cu, fighter, kMotion, 0, kZero)) return true;

    st8(field(kMotionByte), 1u);
    st8(field(kByte1761), 1u);
    st8(field(luchador::puede_resucitar), 0u);
    store_origin(frame + kStill);
    Guest{&c, depth}.copy128(frame + kStill, field(luchador::vel_x), v0);
    st32(field(luchador::vel_w), ld32(reg(c, gp) - gp_::velocidad_w_inicial_luchador));
    cost(c, 16);
    if (!call_game(c, depth, fn::fighter_play_common_sound_002A74B0, 0x002976BCu, fighter, kSound, 1)) return true;
    cost(c, 3);
    if (!call_game(c, depth, fn::fighter_play_voice_002A7080, 0x002976C8u, fighter, kVoice)) return true;

    const std::uint32_t control = ld32(field(luchador::control));
    cost(c, 3);
    if (control != 0u) {
        const std::uint32_t vibrate = ld32(ld32(control + control_peleador::tabla_virtual) + kVibrateMethod);
        const std::uint32_t strength = ld8(dato::vibracion_golpe_suelo_fuerte), frames = ld16(dato::vibracion_golpe_suelo_fuerte + 2u);
        cost(c, 12);
        if (!call_game(c, depth, vibrate, 0x00297720u, control, strength, Guest::from_int(frames))) return true;
    }
    st8(field(kByte16984), 0u);
    cost(c, 5);
    return kFrame.close(c);
}

// ---- Tendido ----

struct Lying {
    static constexpr OriginalFrame kFrame{96u, 0u, 1u};
    static constexpr std::uint32_t kStill = 32u;  // velocidad (0, 0, 0, 1) que se arma en la pila
    static constexpr Float kInvulnerable{f32(10.0f)};

    Guest g;
    std::uint32_t frame;
    std::uint64_t &fighter = g.c->r[s0].d[0];  // sobrevive a las llamadas (y ahi lo busca la traduccion)
    Cpu &c = *g.c;

    template <class... A> bool call_game(std::uint32_t target, std::uint32_t back, A... values) {
        return clean::call_game(c, g.depth, target, back, values...);
    }
    std::uint32_t field(std::uint32_t offset) const { return u32(fighter) + offset; }

    // Los pasos. Cada uno devuelve false si hubo un corte: hay que salir sin tocar nada mas.

    // No se le puede pegar: la proteccion se renueva en cada cuadro.
    bool protect() {
        const bool exposed = less(c, g.read_float(field(luchador::tiempo_invulnerable)), kInvulnerable);
        cost(c, 9);
        if (!exposed) return true;
        cost(c, 2);
        g.write_float(field(luchador::tiempo_invulnerable), kInvulnerable);
        return !cut_point(c, 0x00297184u);
    }
    // Queda quieto y descuenta el tiempo tendido, hasta 0. `over`: ya se cumplio.
    bool count_down(bool &over) {
        const std::uint32_t timer = field(luchador::tiempo_tendido);
        clear_requests(u32(fighter));
        store_origin(frame + kStill);
        g.copy128(frame + kStill, field(luchador::vel_x), v1);
        st32(field(luchador::vel_w), ld32(reg(c, gp) - gp_::velocidad_w_inicial_luchador));
        const Float left = g.sub(g.read_float(timer), g.read_float(field(luchador::dt)));
        g.write_float(timer, left);
        const bool below_zero = less(c, left, kZero);
        cost(c, 21);
        if (below_zero) {
            cost(c, 2);
            g.write_float(timer, kZero);
            if (cut_point(c, 0x002971D8u)) return false;
        }
        over = less_or_equal(c, g.read_float(timer), kZero);
        leave_in_f0(c, kZero);
        cost(c, over ? 10 : 9);
        return true;
    }

    // Como se levanta de cada postura en el piso, y los puntos de retorno del original.
    struct GetUp {
        std::uint32_t action, motion, back_action, back_turn, back_motion, back_voice;
    };
    static constexpr GetUp kFromPose600{accion_luchador::levantarse, 1130u, 0x00297258u, 0x00297268u, 0x0029727Cu, 0x00297294u};
    static constexpr GetUp kFromPose601{accion_luchador::levantarse_sin_vida, 1140u, 0x002972B8u, 0x002972C8u, 0x002972DCu, 0x002972F4u};

    // Se levanta mirando al rival, con una de dos voces al azar. Recien aca vuelven a contar de cero los golpes seguidos.
    bool get_up(const GetUp &way) {
        constexpr std::uint32_t kVoice = 21u, kOtherVoice = 22u;
        cost(c, 7);
        if (!call_game(fn::fighter_set_action_0029E440, way.back_action, fighter, estado_accion::levantandose, way.action, 0)) return false;
        cost(c, 4);
        if (!call_game(fn::fighter_turn_to_rival_usual_angle_0029F3F0, way.back_turn, fighter, kOne)) return false;
        cost(c, 5);
        if (!call_game(fn::fighter_play_motion_002A6AA0, way.back_motion, fighter, way.motion, 0, kZero)) return false;
        cost(c, 6);
        if (!call_game(fn::fighter_play_random_voice_002A6CA0, way.back_voice, fighter, kVoice, kOtherVoice, 0, 0)) return false;
        st16(field(luchador::golpes_seguidos), 0u);
        cost(c, 2);
        return true;
    }
    // Sin vida: los personajes 29 en adelante se desvanecen (accion 0xB00); los demas quedan en el piso. `stays`: se queda.
    bool vanish(bool &stays) {
        constexpr std::uint32_t kVanishState = 8u;  // luchador::estado_accion
        cost(c, 2);
        if (!call_game(fn::effect_entries_reset_14_blocks_0028D260, 0x00297314u, field(luchador::modelo))) return false;
        cost(c, 3);
        if (!call_game(fn::effect_entries_write_14_enable_bytes_0028D1E0, 0x00297320u, field(luchador::modelo), 0)) return false;
        cost(c, 4);
        const std::uint32_t group = character_group(c, ld16(field(luchador::id_personaje)));
        stays = group == 0u;
        if (stays) {
            leave_in_v1(c, 0u);  // el grupo: lo mira la traduccion despues del corte
            if (cut_point(c, 0x00297348u)) return false;
        }
        cost(c, 5);
        if (stays) {
            leave_in_v1(c, 1u);
            return true;
        }
        reset_time_scale(u32(fighter));
        cost(c, 12);
        if (!call_game(fn::fighter_set_action_0029E440, 0x0029738Cu, fighter, kVanishState, accion_luchador::desvanecerse, 0)) return false;
        st8(field(kByte16984), 0u);
        cost(c, 1);
        return true;
    }
};

// fighter_update_lying_00297160(a0 = luchador): un cuadro tendido (0x600 y 0x601). Cuando se cumple luchador::tiempo_tendido, quien tiene vida se levanta (0x700 o
// 0x701, segun la postura) y quien no, queda en el piso o se desvanece.
// MOD-HOOK: cuanto queda en el piso: luchador::tiempo_tendido, que suman los golpes (dato::tiempo_tendido_por_danio, tiempo_tendido_por_distancia y
// MOD-HOOK: tiempo_tendido_maximo, 40 cuadros). Los efectos que frenan al luchador no lo alargan: corre con luchador::dt.
// MOD-HOOK: pegarle en el piso: quitar la llamada a protect(). Levantarse antes con un boton: poner `over` en verdadero despues de count_down.
// MOD-HOOK: levantarse: get_up() elige accion, movimiento y voces; una proteccion al levantarse va ahi (luchador::tiempo_invulnerable).
bool fighter_update_lying_00297160(Cpu &c, std::uint32_t depth) {
    const std::uint64_t argument = c.r[a0].d[0];
    const std::uint32_t frame = Lying::kFrame.open(c);
    Lying lying{Guest{&c, depth}, frame};
    lying.fighter = argument;

    bool over = false;
    if (!lying.protect() || !lying.count_down(over)) return true;
    if (!over) {
        leave_in_v1(c, 1u);
        cost(c, 4);
        return Lying::kFrame.close(c);
    }

    const bool dead = less_or_equal(c, Float{ld32(lying.field(luchador::estado_vida))}, kZero);
    cost(c, 6);
    if (dead) {
        bool stays = false;
        if (!lying.vanish(stays)) return true;
        cost(c, stays ? 4 : 5);
        return Lying::kFrame.close(c);
    }
    const std::uint32_t action = ld16(lying.field(luchador::accion));
    cost(c, 4);
    if (action == accion_luchador::tendido_sin_vida) {
        if (!lying.get_up(Lying::kFromPose601)) return true;
    } else {
        cost(c, 3);
        if (action == accion_luchador::tendido) {
            if (!lying.get_up(Lying::kFromPose600)) return true;
        } else {
            leave_in_v1(c, accion_luchador::tendido);
            cost(c, 2);
        }
    }
    cost(c, 5);
    return Lying::kFrame.close(c);
}

// ---- La reaccion a un Big Bang Attack ----

struct BbaHitReaction {
    static constexpr OriginalFrame kFrame{320u, 0u, 5u};
    // Lugares del marco de pila: matrices y vectores, y los datos del golpe que lee motion_read_nth_hit_event_parameters_0028E480.
    static constexpr std::uint32_t kRotation = 96u, kRotationCopy = 160u, kTurned = 224u, kPush = 256u, kHit = 272u;
    static constexpr std::uint32_t kHitCode = kHit, kHitStartFrame = kHit + 2u, kHitOffset = kHit + 16u, kHitHorizontalSpeed = kHit + 32u;
    static constexpr std::uint32_t kHitBraking = kHit + 36u, kHitUpSpeed = kHit + 40u, kHitStagger = kHit + 44u;
    static constexpr std::uint32_t kPosition = 48u, kPositionY = 52u;  // la posicion, en la matriz de un nodo

    // Que tambaleo da cada codigo que no es un lanzamiento (del 9 al 17), y el punto de retorno del original.
    struct Stagger {
        std::uint32_t enter, back;
    };
    static constexpr std::uint32_t kFirstStaggerCode = 9u, kGrabbed = 3u, kCollapse = 8u;
    static constexpr Stagger kStaggers[] = {
        {fn::fighter_enter_stagger_0300_0029A680, 0x00297BECu}, {fn::fighter_enter_stagger_0301_0029A550, 0x00297BFCu},
        {fn::fighter_enter_stagger_0302_0029A420, 0x00297C0Cu}, {fn::fighter_enter_stagger_0303_0029A2E0, 0x00297C20u},
        {fn::fighter_enter_stagger_0304_0029A1B0, 0x00297C30u}, {fn::fighter_enter_stagger_0305_0029A080, 0x00297C40u},
        {fn::fighter_enter_stagger_0306_00299F50, 0x00297C50u}, {fn::fighter_enter_stagger_0307_00299E20, 0x00297C60u},
        {fn::fighter_enter_stagger_0308_00299AA0, 0x00297C74u},
    };

    Guest g;
    std::uint32_t frame;
    // Lo que sobrevive a las llamadas (y donde lo busca la traduccion).
    std::uint64_t &offset = g.c->r[s0].d[0];  // direccion de kHitOffset
    std::uint64_t &reacted = g.c->r[s1].d[0];
    std::uint64_t &hit_number = g.c->r[s2].d[0];
    std::uint64_t &victim_position = g.c->r[s2].d[0];  // al final, direccion de la posicion de su nodo
    std::uint64_t &attacker = g.c->r[s3].d[0];
    std::uint64_t &victim = g.c->r[s4].d[0];
    Cpu &c = *g.c;

    template <class... A> bool call_game(std::uint32_t target, std::uint32_t back, A... values) {
        return clean::call_game(c, g.depth, target, back, values...);
    }
    std::uint32_t field(std::uint32_t at) const { return u32(victim) + at; }

    // Los pasos. Cada uno devuelve false si hubo un corte: hay que salir sin tocar nada mas.

    // Busca los datos del golpe en el movimiento del que ataca.
    bool read_hit(bool &found) {
        store_origin(frame + kHitOffset);
        cost(c, 19);
        if (!call_game(fn::record_reset_with_leading_flag_one_0027A860, 0x0029798Cu, frame + kHit)) return false;
        cost(c, 4);
        if (!call_game(fn::motion_read_nth_hit_event_parameters_0028E480, 0x0029799Cu, u32(attacker) + luchador::pistas_movimiento, hit_number, frame + kHit))
            return false;
        found = c.r[v0].d[0] != 0u;
        cost(c, 2);
        return true;
    }
    // La victima sale de la escena como recien puesta en la pelea: sin freno del tiempo, sin apoyos y con los choques de fabrica.
    bool reset_victim() {
        reset_time_scale(u32(victim));
        st32(field(luchador::velocidad_caida), 0u);
        st8(field(luchador::detectar_suelo), 1u);
        st8(field(luchador::bandera_choque_escenario_activo), 1u);
        st32(field(kStageRadius), ld32(dato::radio_choque_de_fabrica));
        st8(field(luchador::toca_suelo), 0u);
        st8(field(17081u), 1u);
        st8(field(luchador::estado + estado_luchador::bandera_luz_por_celda), 0u);
        cost(c, 17);
        if (!call_game(fn::vec4_set_origin_00145500, 0x002979FCu, field(luchador::punto_triangulo_celda))) return false;
        st8(field(kByte17104), 0u);
        st8(field(kLyingRadius), 0u);
        cost(c, 4);
        if (!call_game(fn::fighter_init_float_pair_minus_10_and_3_002A3B50, 0x00297A0Cu, field(luchador::ajuste_limite_inferior))) return false;
        cost(c, 2);
        if (!call_game(fn::fighter_stage_collision_state_reset_00297D00, 0x00297A14u, field(luchador::choque_escenario))) return false;
        st32(field(luchador::tiempo_acumulado_movimiento), 0u);
        cost(c, 3);
        if (!call_game(fn::feet_reset_002A2490, 0x00297A20u, field(luchador::apoyo_a))) return false;
        cost(c, 2);
        return call_game(fn::cell_contact_init_point_and_down_normal_00297CB0, 0x00297A28u, field(luchador::vector_celda));
    }
    // Primero prueba si el codigo es de un lanzamiento; si no, tambalea, apoyada en los dos pies. `reacted` queda en 0 si no es ninguno de los dos.
    bool react() {
        st8(field(luchador::estado + estado_luchador::marca_golpe_bba), 1u);
        reacted = 1u;
        cost(c, 6);
        if (!call_game(fn::fighter_start_airborne_reaction_00299430, 0x00297A40u, victim, ld16(frame + kHitCode))) return false;
        const bool thrown = (c.r[v0].d[0] & 0xFFu) != 0u;
        cost(c, 3);
        if (thrown) return true;

        st8(field(luchador::apoyo_b_en_suelo), 1u);
        st8(field(luchador::apoyo_a_en_suelo), 1u);
        const std::uint32_t kind = ld16(frame + kHitCode) - kFirstStaggerCode;
        cost(c, 8);
        if (kind < std::size(kStaggers)) {
            const Stagger &stagger = kStaggers[kind];
            cost(c, kind == kGrabbed || kind == kCollapse ? 10 : 9);
            const bool back = kind == kGrabbed    ? call_game(stagger.enter, stagger.back, victim, 0)
                              : kind == kCollapse ? call_game(stagger.enter, stagger.back, victim, kZero)
                                                  : call_game(stagger.enter, stagger.back, victim);
            if (!back) return false;
        } else {
            reacted = 0u;
        }
        cost(c, 2);
        return !cut_point(c, 0x00297A4Cu);
    }
    // El impulso y la duracion del tambaleo salen del golpe. Lanzada, la velocidad se toma como en cualquier golpe; tambaleando, hacia el rival.
    bool set_speed() {
        for (const auto &[to, from] : {std::pair{luchador::velocidad_horizontal, kHitHorizontalSpeed}, std::pair{luchador::frenado_horizontal, kHitBraking},
                                       std::pair{luchador::velocidad_subida, kHitUpSpeed}, std::pair{luchador::duracion_tambaleo, kHitStagger}})
            st32(field(to), ld32(frame + from));
        st8(field(luchador::frenar_empuje), 0u);
        st8(field(luchador::apoyo_b_en_suelo), 0u);
        st8(field(luchador::apoyo_a_en_suelo), 0u);
        st8(field(luchador::toca_suelo), 0u);
        const bool thrown = ld16(reg(c, gp) - 30452u) == ld16(field(luchador::estado_accion));  // el dato vale 5 (estado_accion::lanzado)
        cost(c, 18);
        if (thrown) {
            if (!call_game(fn::update_velocity_002A60C0, 0x00297A9Cu, victim)) return false;
            cost(c, 2);
        } else {
            if (!call_game(fn::fighter_velocity_rotate_toward_rival_002A61C0, 0x00297AACu, victim)) return false;
            cost(c, 1);
        }
        return true;
    }
    // El movimiento de la reaccion puede empezar ya avanzado, para seguir donde lo dejo la escena.
    void skip_to_start_frame() {
        constexpr std::uint32_t kMotionFrames = 16u, kCurrentFrame = 28u;
        const Float start = Guest::from_int(ld16(frame + kHitStartFrame));
        const bool has_motion = ld16(ld32(field(luchador::datos_movimiento_actual)) + kMotionFrames) != 0u;
        cost(c, 9);
        if (!has_motion) return;
        const std::uint32_t playing = ld32(field(luchador::datos_accion_actual));
        cost(c, playing != 0u ? 4 : 3);
        if (playing != 0u) g.write_float(playing + kCurrentFrame, start);
    }
    // La corre lo que diga el golpe: la altura tal cual, y el costado y el frente segun hacia donde mira el que ataca.
    bool move_victim() {
        const std::uint32_t body = ld32(field(luchador::puntero_nodo));
        victim_position = word(body + kPosition);
        g.write_float(body + kPositionY, g.add(g.read_float(body + kPositionY), g.read_float(u32(offset) + 4u)));
        store_origin(frame + kPush);
        st32(frame + kPush, ld32(u32(offset)));
        st32(frame + kPush + 8u, ld32(u32(offset) + 8u));
        cost(c, 16);
        const std::uint32_t attacker_body = ld32(u32(attacker) + luchador::puntero_nodo);
        if (!copy_node_rotation(c, g.depth, attacker_body, frame, kRotation, kRotationCopy, {0x00297B40u, 0x00297B48u, 0x00297B50u, 0x00297B5Cu})) return false;
        cost(c, 4);
        if (!call_game(fn::vec4_transform_mat4_003239D0, 0x00297B6Cu, frame + kTurned, frame + kPush, frame + kRotationCopy)) return false;
        g.copy128(frame + kTurned, frame + kPush, v1);
        move_by(c, u32(victim_position), frame + kPush);
        cost(c, 15);
        return !cut_point(c, 0x002979A4u);
    }
    // Sin datos del golpe, o con un codigo que no se conoce: cae al suelo.
    bool fall_down() {
        cost(c, 5);
        if (!call_game(fn::fighter_enter_ground_hit_0501_00297740, 0x00297C8Cu, victim)) return false;
        cost(c, 2);
        return !cut_point(c, 0x002979B0u);
    }
};

// fighter_apply_bba_hit_reaction_00297940(a0 = victima, a1 = atacante, a2 = numero de golpe): como queda la victima al terminar la escena de un Big Bang
// Attack. Los datos los trae el movimiento del que ataca: codigo de reaccion, cuadro de inicio, corrimiento, impulso y duracion del tambaleo. El danio
// no se toca aca: lo hace fighter_take_direct_hit_002A51D0.
// MOD-HOOK: final de un Big Bang Attack: que codigo da que reaccion esta en kAirborneReactions (fighter_stagger_airborne_tasks.cpp, codigos 1 a 8, 21 y 22) y en
// MOD-HOOK: BbaHitReaction::kStaggers (codigos 9 a 17). Para cambiar el impulso de todos, set_speed().
bool fighter_apply_bba_hit_reaction_00297940(Cpu &c, std::uint32_t depth) {
    const std::uint64_t victim_argument = c.r[a0].d[0], attacker_argument = c.r[a1].d[0], number_argument = c.r[a2].d[0];
    const std::uint32_t frame = BbaHitReaction::kFrame.open(c);
    BbaHitReaction hit{Guest{&c, depth}, frame};
    hit.victim = victim_argument;
    hit.attacker = attacker_argument;
    hit.hit_number = number_argument;
    hit.offset = word(frame + BbaHitReaction::kHitOffset);
    hit.reacted = 0u;

    bool found = false;
    if (!hit.read_hit(found)) return true;
    if (found) {
        if (!hit.reset_victim() || !hit.react()) return true;
        cost(c, 2);
        if (hit.reacted == 0u && cut_point(c, 0x002979A4u)) return true;
    }
    if (hit.reacted != 0u) {
        if (!hit.set_speed()) return true;
        hit.skip_to_start_frame();
        if (!hit.move_victim()) return true;
        leave_in_v1(c, 1u);
        cost(c, 3);
    } else if (!hit.fall_down()) {
        return true;
    }
    cost(c, 9);
    return BbaHitReaction::kFrame.close(c);
}

// fighter_enter_standing_defeat_0602_0029E250(a0 = luchador): pierde de pie (accion 0x602): se detiene, apoya los pies y cae solo. Con vida no hace nada. La llama
// fighter_enter_idle_0100_0029DE50 cuando el que vuelve a quieto ya no tiene vida.
// MOD-HOOK: perder de pie: movimiento kMotionDefeat, con kBlend cuadros de mezcla. Una segunda oportunidad (seguir con un poco de vida) va antes de preguntar `alive`.
bool fighter_enter_standing_defeat_0602_0029E250(Cpu &c, std::uint32_t depth) {
    static constexpr OriginalFrame kFrame{64u, 0u, 1u};
    constexpr std::uint32_t kStill = 32u;  // en la pila
    constexpr std::uint32_t kMotionDefeat = 1150u;
    constexpr Float kBlend{f32(10.0f)};
    std::uint64_t &fighter = c.r[s0].d[0];

    const std::uint64_t fighter_argument = c.r[a0].d[0];
    const std::uint32_t frame = kFrame.open(c);
    const bool alive = !less_or_equal(c, Float{ld32(u32(fighter_argument) + luchador::estado_vida)}, kZero);
    leave_in_f0(c, kZero);
    leave_in_v1(c, alive ? 1u : 0u);
    fighter = fighter_argument;
    cost(c, alive ? 12 : 13);
    if (!alive) {
        cost(c, 7);
        if (!call_game(c, depth, fn::fighter_set_action_0029E440, 0x0029E2A8u, fighter, estado_accion::aparte, accion_luchador::derrotado, 0)) return true;
        cost(c, 6);
        if (!call_game(c, depth, fn::fighter_play_motion_002A6AA0, 0x0029E2C0u, fighter, kMotionDefeat, 0, kBlend)) return true;
        stand_still(c, u32(fighter), frame + kStill);
        plant_feet(u32(fighter));
        leave_in_v1(c, 1u);
        cost(c, 15);
        if (cut_point(c, 0x0029E284u)) return true;
    }
    cost(c, 5);
    return kFrame.close(c);
}

// ---- Que hay debajo ----

// fighter_update_stage_cell_collision_002A3200 busca en cada cuadro el triangulo del escenario que el luchador tiene debajo y guarda su punto (luchador::vector_celda), hacia donde
// mira (normal_celda) y si lo encontro (sobre_celda). Estas dos los devuelven para quien los pida, y solo durante la pelea; si no, un valor de fabrica.
// `scratch`: el vector que arma el original en la pila.
bool return_ground_vector(Cpu &c, std::uint32_t scratch, std::uint32_t source) {
    Guest g{&c, 0u};
    const std::uint32_t result = argument(c, 0), fighter = argument(c, 1), combat = current_combat(c);
    if (combat != 0u) {
        const bool fighting = ld16(combat) == fase_combate::pelea;
        cost(c, 4);
        if (fighting) {
            const bool found = ld8(fighter + luchador::sobre_celda) != 0u;
            cost(c, 3);
            if (found) {
                g.copy128(fighter + source, scratch, v1);
                cost(c, 2);
            }
        }
    }
    store_origin(result);
    g.copy128(scratch, result, v1);
    cost(c, 9);
    li(c, sp, reg(c, sp));  // el original baja y sube sp con addiu: queda extendido de 32 bits
    return return_nothing(c);
}

// fighter_get_ground_normal_or_down_002A3120(a0 = resultado, a1 = luchador): hacia donde mira el piso que tiene debajo, para inclinar los efectos. Sin piso: (0, -1, 0, 1), recto
// hacia arriba (la altura crece hacia abajo).
bool fighter_get_ground_normal_or_down_002A3120(Cpu &c) {
    const std::uint32_t scratch = reg(c, sp) - 16u;
    store_origin(scratch);
    st32(scratch + 4u, f32(-1.0f));
    cost(c, 9);
    return return_ground_vector(c, scratch, luchador::normal_celda);
}

// fighter_get_ground_point_or_origin_002A3190(a0 = resultado, a1 = luchador): el punto del piso que tiene debajo. Sin piso: el origen, (0, 0, 0, 1).
// MOD-HOOK: donde aparecen los efectos que van en el piso (polvo, ondas): este punto.
bool fighter_get_ground_point_or_origin_002A3190(Cpu &c) {
    const std::uint32_t scratch = reg(c, sp) - 16u;
    store_origin(scratch);
    cost(c, 8);
    return return_ground_vector(c, scratch, luchador::vector_celda);
}

// ---- Apoyarlo en el piso ----

struct SnapToGround {
    static constexpr OriginalFrame kFrame{352u, 64u, 7u};
    // En la pila: un tramo vertical que pasa por el luchador, donde toca un triangulo, y su casilla en la grilla del escenario.
    static constexpr std::uint32_t kPose = 192u, kPoint = 256u, kHit = 272u, kDirection = 288u, kBottom = 304u, kTop = 320u, kSecondCell = 344u, kFirstCell = 348u;
    static constexpr Float kAbove{f32(-30.0f)}, kBelow{f32(100.0f)};  // de donde a donde llega el tramo (la altura crece hacia abajo)
    static constexpr std::uint32_t kTriangleBytes = 96u, kKind = 64u, kFloor = 0x00010000u, kState = 70u, kDisabled = 1u;  // de un triangulo
    static constexpr std::uint32_t kByte1764 = 1764u;

    Guest g;
    std::uint32_t frame;
    Cpu &c = *g.c;
    // Lo que sobrevive a las llamadas (y donde lo busca la traduccion).
    std::uint64_t &stage = c.r[s0].d[0], &hit_y = c.r[s0].d[0];  // primero el escenario; despues, la direccion de kHit + 4
    std::uint64_t &list = c.r[s1].d[0], &index = c.r[s2].d[0], &triangle = c.r[s3].d[0], &fighter = c.r[s4].d[0];
    std::uint64_t &hit_z = c.r[s5].d[0], &hit_w = c.r[s6].d[0];

    std::uint32_t node_position() const { return ld32(u32(fighter) + luchador::puntero_nodo) + matriz_de_nodo::traslacion; }

    // Los triangulos de la casilla donde esta. `any`: hay. Devuelve false si hubo un corte.
    bool find_cell(bool &any) {
        store_origin(frame + kPoint);
        g.copy128(node_position(), frame + kPoint, v0);
        cost(c, 13);
        if (!call_game(c, g.depth, fn::grid_cell_00165350, 0x002A3BD8u, stage, frame + kPoint, frame + kFirstCell, frame + kSecondCell)) return false;
        const std::int32_t first = i16(ld16(frame + kFirstCell)), second = i16(ld16(frame + kSecondCell));
        cost(c, 4);
        if (!call_game(c, g.depth, fn::cell_address_00160590, 0x002A3BE8u, stage, first, second)) return false;
        const std::uint32_t cell = reg(c, v0);
        any = c.r[v0].d[0] != 0u;
        cost(c, 2);
        if (!any) return true;
        list = word(ld32(cell));
        any = list != 0u;
        cost(c, 3);
        return true;
    }
    // El tramo vertical: desde un poco mas arriba del luchador hasta bastante mas abajo.
    void build_segment() {
        const std::uint32_t top = frame + kTop, bottom = frame + kBottom, direction = frame + kDirection;
        g.copy128(node_position(), top, v0);
        g.copy128(top, bottom, v0);
        g.write_float(top + 4u, g.add(g.read_float(top + 4u), kAbove));
        g.write_float(bottom + 4u, g.add(g.read_float(bottom + 4u), kBelow));
        for (const std::uint32_t axis : {0u, 8u, 4u}) g.write_float(direction + axis, g.sub(g.read_float(bottom + axis), g.read_float(top + axis)));
        g.write_float(direction + 12u, kOne);
    }
    // Lo pone a la altura del triangulo que toco, con los dos pies apoyados.
    void land() {
        const auto field = [&](std::uint32_t offset) { return u32(fighter) + offset; };
        st32(ld32(field(luchador::puntero_nodo)) + matriz_de_nodo::traslacion_y, ld32(u32(hit_y)));
        st8(field(kByte1764), 0u);
        g.copy128(u32(triangle) + triangulo_de_colision::normal, field(luchador::punto_triangulo_celda), v1);
        st8(field(luchador::apoyo_b_en_suelo), 1u);
        st8(field(luchador::apoyo_a_en_suelo), 1u);
        st8(field(luchador::toca_suelo), 1u);
        cost(c, 11);
    }
    // El primer triangulo de piso que cruza el tramo. Devuelve false si hubo un corte.
    bool land_on_first_floor() {
        build_segment();
        const std::uint32_t count = ld16(u32(list));
        triangle = word(ld32(u32(list) + 4u));
        index = 0u;
        cost(c, 43);
        if (count == 0u) return true;
        hit_y = word(frame + kHit + 4u);
        hit_z = word(frame + kHit + 8u);
        hit_w = word(frame + kHit + 12u);
        cost(c, 3);
        for (;;) {
            const bool disabled = (ld16(u32(triangle) + kState) & kDisabled) != 0u;
            cost(c, 5);
            if (!disabled) {
                const bool is_floor = (ld32(u32(triangle) + kKind) & kFloor) != 0u;
                cost(c, 6);
                if (is_floor) {
                    store_origin(frame + kHit);
                    cost(c, 11);
                    if (!call_game(c, g.depth, fn::math_test_segment_against_triangle_00146EA0, 0x002A3D0Cu, triangle, frame + kTop, frame + kBottom, frame + kHit, frame + kDirection))
                        return false;
                    const bool crosses = (c.r[v0].d[0] & 0xFFu) != 0u;
                    cost(c, 3);
                    if (crosses) {
                        land();
                        return true;
                    }
                }
            }
            index = (index + 1u) & 0xFFFFu;
            triangle = word(u32(triangle) + kTriangleBytes);
            const bool more = index < ld16(u32(list));
            cost(c, 6);
            if (!more) return true;
            if (cut_point(c, 0x002A3CB4u)) return false;
        }
    }
};

// fighter_snap_ground_update_matrices_002A3B70(a0 = luchador): lo apoya en el piso que tiene debajo y acomoda la figura ahi. La llaman quienes lo ponen en un lugar nuevo: el
// comienzo de la ronda, las escenas, el agarre y las entradas a una accion. Sin piso cerca lo deja a la altura que estaba. Toma el primer triangulo que sirva, no el mas alto.
// MOD-HOOK: desde donde y hasta donde busca el piso: kAbove (30 arriba) y kBelow (100 abajo). Con plataformas una encima de otra, buscar la mas cercana en land_on_first_floor.
// MOD-HOOK: a que altura queda: land(). Para que flote, restarle a la altura de kHit (la altura crece hacia abajo).
bool fighter_snap_ground_update_matrices_002A3B70(Cpu &c, std::uint32_t depth) {
    const std::uint64_t fighter_argument = c.r[a0].d[0];
    SnapToGround snap{{&c, depth}, SnapToGround::kFrame.open(c)};
    snap.stage = word(ld32(current_combat(c) + combate::escenario));
    snap.fighter = fighter_argument;
    cost(c, 13);
    if (snap.stage != 0u) {
        bool any = false;
        if (!snap.find_cell(any)) return true;
        if (any && !snap.land_on_first_floor()) return true;
    }
    st32(u32(snap.fighter) + kExtraFall, 0u);
    cost(c, 3);
    if (!refresh_model(c, depth, snap.fighter, snap.frame, SnapToGround::kPose, 0x002A3D68u)) return true;
    cost(c, 11);
    return SnapToGround::kFrame.close(c);
}

// ---- La sombra de la carrera ----

// fighter_update_ground_shadow_transform_002A14D0(a0 = luchador): en la carrera entre casas acuesta la sombra del luchador sobre el piso que tiene debajo, apenas levantada, y la
// agranda cuanto mas separados estan dos huesos de la figura (6 y 8). Sin piso debajo la esconde. En una pelea comun no hace nada.
// MOD-HOOK: el tamanio de la sombra: kSmallest, kLargest y kUnit (la separacion que da el tamanio 1). Cuanto se levanta del piso: kLift.
bool fighter_update_ground_shadow_transform_002A14D0(Cpu &c, std::uint32_t depth) {
    static constexpr OriginalFrame kFrame{416u, 16u, 3u};
    // En la pila; f20 va al principio.
    constexpr std::uint32_t kTurn = 80u, kScaling = 144u, kGap = 208u, kEye = 224u, kSecond = 240u, kFirst = 256u, kTurnCopy = 272u, kUp = 336u, kPlaced = 352u;
    constexpr std::uint32_t kPlacedPosition = kPlaced + matriz_de_nodo::traslacion;
    constexpr std::uint32_t kShadows = 140u;                                       // del combate: una por luchador
    constexpr std::uint32_t kTable = 144u, kHideMethod = 76u, kPlaceMethod = 100u;  // de la sombra: su tabla virtual y dos metodos
    constexpr std::uint32_t kFirstBone = 6u, kSecondBone = 8u, kBonePosition = 112u;
    constexpr Float kSmallest{f32(9.0f)}, kLargest{f32(13.0f)}, kUnit{f32(8.0f)}, kLift{f32(0.5f)};
    Guest g{&c, depth};
    std::uint64_t &shadow = c.r[s0].d[0], &fighter = c.r[s1].d[0], &first_bone = c.r[s2].d[0];
    std::uint32_t &size = c.f[20];
    const auto call_here = [&](std::uint32_t target, std::uint32_t back, auto... values) { return call_game(c, depth, target, back, values...); };
    const auto method = [&](std::uint32_t offset) { return ld32(ld32(u32(shadow) + kTable) + offset); };

    const std::uint64_t fighter_argument = c.r[a0].d[0];
    const std::uint32_t frame = kFrame.open(c);
    st32(frame, size);
    const auto finish = [&](std::uint32_t count) {
        size = ld32(frame);
        cost(c, count);
        return kFrame.close(c);
    };
    const std::uint32_t no_race = ld8(current_combat(c) + combate::sin_entrada);
    leave_in_v1(c, no_race);
    fighter = fighter_argument;
    cost(c, 10);
    if (no_race != 0u) return finish(7);

    cost(c, 2);
    if (!call_here(fn::fighter_index_from_half_92_row_002B0BE0, 0x002A1500u, fighter)) return true;
    const std::uint32_t slot = reg(c, v0) & 0xFFFFu;
    const bool on_ground = ld8(u32(fighter) + luchador::sobre_celda) != 0u;
    shadow = word(ld32(current_combat(c) + kShadows + 4u * slot));
    cost(c, 7);
    if (!on_ground) {
        cost(c, 5);
        if (!call_here(method(kHideMethod), 0x002A170Cu, shadow, 1)) return true;
        cost(c, 2);
        if (cut_point(c, 0x002A16F0u)) return true;
        return finish(8);
    }

    // Mira hacia donde mira el piso, y acostada.
    cost(c, 2);
    if (!call_here(fn::mat4_set_identity_00322CE0, 0x002A1524u, frame + kPlaced)) return true;
    cost(c, 2);
    if (!call_here(fn::mat4_set_identity_00322CE0, 0x002A152Cu, frame + kPlaced)) return true;
    store_origin(frame + kUp);
    st32(frame + kUp + 4u, f32(-1.0f));
    g.copy128(frame + kPlacedPosition, frame + kEye, v0);
    cost(c, 17);
    if (!call_here(fn::math_matrix_build_look_direction_basis_00145610, 0x002A1570u, frame + kPlaced, frame + kEye, u32(fighter) + luchador::normal_celda, frame + kUp)) return true;
    cost(c, 2);
    if (!call_here(fn::mat4_set_identity_cached_00137DB0, 0x002A1578u, frame + kTurn)) return true;
    cost(c, 3);
    if (!call_here(fn::mat4_pre_rotate_b_0019EE40, 0x002A1584u, frame + kTurn, reg(c, gp) - gp_::giro_sombra_suelo)) return true;
    cost(c, 3);
    if (!call_here(fn::mat4_copy_00137CA0, 0x002A1590u, frame + kTurnCopy, c.r[v0].d[0])) return true;
    cost(c, 4);
    if (!call_here(fn::multiply_matrices_with_interrupts_off_001063A0, 0x002A15A0u, frame + kPlaced, frame + kPlaced, frame + kTurnCopy)) return true;

    // El tamanio.
    cost(c, 3);
    if (!call_here(fn::forward_entry1582_00155F00, 0x002A15ACu, u32(fighter) + luchador::modelo, kFirstBone)) return true;
    first_bone = c.r[v0].d[0];
    cost(c, 4);
    if (!call_here(fn::forward_entry1582_00155F00, 0x002A15BCu, u32(fighter) + luchador::modelo, kSecondBone)) return true;
    g.copy128(reg(c, v0) + kBonePosition, frame + kSecond, v1);
    g.copy128(u32(first_bone) + kBonePosition, frame + kFirst, v0);
    for (const std::uint32_t axis : {0u, 4u, 8u}) g.write_float(frame + kGap + axis, g.sub(g.read_float(frame + kFirst + axis), g.read_float(frame + kSecond + axis)));
    g.write_float(frame + kGap + 12u, kOne);
    cost(c, 28);
    if (!call_here(fn::vec3_length_00323E30, 0x002A162Cu, frame + kGap)) return true;
    Float apart{c.f[0]};
    cost(c, 6);
    if (!less_or_equal(c, apart, kLargest)) {
        apart = kLargest;
        cost(c, 1);
    }
    cost(c, 6);
    if (less(c, apart, kSmallest)) {
        apart = kSmallest;
        cost(c, 1);
    }
    size = g.div(apart, kUnit).bits;
    cost(c, 9);
    if (!call_here(fn::mat4_set_identity_00322CE0, 0x002A1688u, frame + kScaling)) return true;
    cost(c, 2);
    if (!call_here(fn::mat4_set_identity_00322CE0, 0x002A1690u, frame + kScaling)) return true;
    st32(frame + kScaling, size);
    st32(frame + kScaling + matriz_de_nodo::eje_y_y, 0u);  // chata
    st32(frame + kScaling + matriz_de_nodo::eje_z_z, size);
    cost(c, 7);
    if (!call_here(fn::multiply_matrices_with_interrupts_off_001063A0, 0x002A16ACu, frame + kPlaced, frame + kPlaced, frame + kScaling)) return true;

    // El lugar: un poco mas arriba que el piso.
    g.copy128(u32(fighter) + luchador::vector_celda, frame + kPlacedPosition, v1);
    g.write_float(frame + kPlacedPosition + 4u, g.sub(g.read_float(frame + kPlacedPosition + 4u), kLift));
    cost(c, 12);
    if (!call_here(method(kPlaceMethod), 0x002A16DCu, shadow, frame + kPlaced)) return true;
    cost(c, 5);
    if (!call_here(method(kHideMethod), 0x002A16F0u, shadow, 0)) return true;
    return finish(8);
}

// ---- Los pies ----
//
// Cada pie tiene un registro de kBytes desde luchador::apoyo_a. El pie que el movimiento marca como apoyado (kPlanted) se acomoda a la altura del piso que tiene debajo, doblando la
// pierna: asi no se hunde ni flota en una escalera. Son dos vueltas por los dos pies: primero que piso hay debajo de cada uno, despues doblar las piernas.

struct FeetOnGround {
    static constexpr OriginalFrame kFrame{496u, 48u, 8u, true};
    // En la pila: f20 a f24; la direccion de tres bytes del pie; vectores; y las dos mitades de una casilla del escenario.
    static constexpr std::uint32_t kSavedFloats = 16u, kVeryNearAt = 208u, kNearAt = 224u, kFoundAt = 240u;
    static constexpr std::uint32_t kGap = 256u, kDistance = 272u, kBendAxis = 288u, kBendScale = 304u, kGoal = 336u, kStance = 352u, kRoot = 368u;
    static constexpr std::uint32_t kHit = 384u, kDirection = 400u, kBottom = 416u, kTop = 432u, kTips = 448u, kSecondCell = 488u, kFirstCell = 492u;
    // Del registro de un pie.
    static constexpr std::uint32_t kFeet = 2u, kBytes = 80u;
    static constexpr std::uint32_t kPlanted = 0u, kOnFloor = 2u, kVeryNear = 3u, kFound = 4u, kWasOnFloor = 5u, kWasFound = 6u;
    static constexpr std::uint32_t kPoint = 16u, kHeldPoint = 32u, kNormal = 48u, kRaise = 64u;  // el piso, donde quedo plantado, hacia donde mira el piso y cuanto se lo sube ahora
    static constexpr std::uint32_t kY = 4u, kZ = 8u, kW = 12u;
    static constexpr std::uint32_t kBonePosition = 112u;
    static constexpr Float kAbove{f32(-4.0f)}, kBelow{f32(20.0f)};              // de donde a donde se busca el piso, desde la punta del pie (la altura crece hacia abajo)
    static constexpr Float kNear2{f32(16.0f)}, kVeryNear2{f32(4.0f)};           // distancias al cuadrado: a menos de 4 el pie esta en el piso
    static constexpr Float kHold2{f32(3.0f)};                                   // lo mismo: hasta donde sigue clavado en el punto de antes
    static constexpr Float kFollow{0x3E2E147Bu}, kMaxRaise{f32(4.0f)};          // 0,17: que parte de lo que falta sube por cuadro; con mas de kMaxRaise no se acomoda
    static constexpr Float kTolerance{0x3D4CCCCDu};                             // 0,05
    static constexpr std::uint32_t kTries = 20u;
    static constexpr std::uint32_t kTriangleBytes = 96u, kKind = 64u, kFloor = 0x00010000u, kState = 70u, kDisabled = 1u;  // de un triangulo

    Guest g;
    std::uint32_t frame;
    Cpu &c = *g.c;
    std::uint64_t &fighter = c.r[s2].d[0];
    // Buscar el piso. Lo que sobrevive a las llamadas (y donde lo busca la traduccion).
    std::uint64_t &foot = c.r[s5].d[0], &stage = c.r[s6].d[0], &foot_again = c.r[s0].d[0], &list = c.r[s0].d[0], &bone = c.r[s1].d[0], &tip = c.r[s1].d[0];
    std::uint64_t &record = c.r[s3].d[0], &normal = c.r[s3].d[0], &triangle = c.r[s4].d[0], &index = c.r[s7].d[0], &point = c.r[s8].d[0];
    // Doblar las piernas.
    std::uint64_t &leg = c.r[s1].d[0], &leg_again = c.r[s4].d[0], &leg_record = c.r[s0].d[0], &raise = c.r[s3].d[0];
    std::uint64_t &goal_y = c.r[s6].d[0], &stance_y = c.r[s7].d[0], &root_y = c.r[s8].d[0];
    std::uint32_t &slow_15 = c.f[20], &slow_10 = c.f[21], &slow_11 = c.f[22], &dt = c.f[23], &wanted = c.f[24];

    template <class... A> bool ask_game(std::uint32_t target, std::uint32_t back, A... values) { return call_game(c, g.depth, target, back, values...); }
    std::uint32_t record_of(std::uint64_t which) const { return u32(fighter) + luchador::apoyo_a + kBytes * u32(which); }
    Float component(std::uint32_t vector, std::uint32_t axis) const { return g.read_float(vector + axis); }
    // x * x + y * y + z * z, en el orden del original.
    Float squared_length(Float x, Float y, Float z) {
        c.facc = fp::ee::mul(c.fcr31, y.bits, y.bits);
        c.facc = fp::ee::madd(c.fcr31, c.facc, x.bits, x.bits);
        return Float{fp::ee::madd(c.fcr31, c.facc, z.bits, z.bits)};
    }
    void keep_address(std::uint32_t slot, std::uint32_t address) {
        li(c, v1, address);
        st128(align16(frame + slot), c.r[v1]);
    }
    std::uint32_t kept_address(std::uint32_t slot) {
        ld128(align16(frame + slot), c.r[v1]);
        return reg(c, v1);
    }

    // Un triangulo que toca el tramo: que tan lejos esta la punta del pie, y si es el piso mas alto hasta ahora. Devuelve false si hubo un corte (tambien las que siguen).
    bool touch() {
        st8(kept_address(kFoundAt), 1u);
        const std::uint32_t hit = frame + kHit, distance = frame + kDistance, from = u32(tip);
        const Float x = g.sub(component(from, 0u), component(hit, 0u));
        const Float z = g.sub(component(from, kZ), component(hit, kZ));
        const Float y = g.sub(component(from, kY), component(hit, kY));
        g.write_float(distance, x);
        g.write_float(distance + kY, y);
        g.write_float(distance + kZ, z);
        g.write_float(distance + kW, kOne);
        const Float apart = squared_length(x, y, z);
        c.f[1] = apart.bits;  // la traduccion la busca ahi despues de un corte
        cost(c, 29);
        if (less(c, apart, kNear2)) {
            st8(kept_address(kNearAt), 1u);
            cost(c, 3);
            if (cut_point(c, 0x002A2024u)) return false;
        }
        cost(c, 6);
        if (less(c, apart, kVeryNear2)) {
            st8(kept_address(kVeryNearAt), 1u);
            cost(c, 4);
            if (cut_point(c, 0x002A203Cu)) return false;
        }
        const Float height = component(hit, kY);
        leave_in_f0(c, height);
        cost(c, 6);
        if (!less_or_equal(c, component(u32(point), kY), height)) {
            g.copy128(hit, u32(point), v1);
            g.copy128(u32(triangle) + triangulo_de_colision::normal, u32(normal), v1);
            cost(c, 4);
        }
        return true;
    }
    // Los triangulos de piso de la casilla donde esta el pie.
    bool test_triangles() {
        for (;;) {
            const bool is_floor = (ld32(u32(triangle) + kKind) & kFloor) != 0u;
            cost(c, 6);
            if (is_floor) {
                const bool disabled = (ld16(u32(triangle) + kState) & kDisabled) != 0u;
                cost(c, 5);
                if (!disabled) {
                    store_origin(frame + kHit);
                    cost(c, 14);
                    if (!ask_game(fn::math_test_segment_against_triangle_00146EA0, 0x002A1FA4u, triangle, frame + kTop, frame + kBottom, frame + kHit, frame + kDirection)) return false;
                    cost(c, 3);
                    if ((c.r[v0].d[0] & 0xFFu) != 0u && !touch()) return false;
                }
            }
            index = (index + 1u) & 0xFFFFu;
            triangle = word(u32(triangle) + kTriangleBytes);
            const bool more = index < ld16(u32(list));
            cost(c, 6);
            if (!more) return true;
            if (cut_point(c, 0x002A1F40u)) return false;
        }
    }
    // Que piso hay debajo de la punta del pie `foot`.
    bool find_floor() {
        const std::uint32_t at = record_of(foot), top = frame + kTop, bottom = frame + kBottom, direction = frame + kDirection;
        foot_again = foot;
        bone = foot == 0u ? 7u : 9u;  // los mismos que cierran las dos filas de dato::huesos_de_las_piernas
        record = word(at - luchador::apoyo_a);
        st8(at + kFound, 0u);
        g.write_float(at + kPoint + kY, g.read_float(reg(c, gp) - gp_::altura_sin_piso));
        cost(c, 15);
        if (!ask_game(fn::forward_entry1582_00155F00, 0x002A1DECu, u32(fighter) + luchador::modelo, bone)) return false;
        cost(c, 3);
        if (!ask_game(fn::object_apply_mat4_via_virtual_0013F7F0, 0x002A1DF8u, c.r[v0].d[0], 0)) return false;
        cost(c, 3);
        if (!ask_game(fn::forward_entry1582_00155F00, 0x002A1E04u, u32(fighter) + luchador::modelo, bone)) return false;
        const std::uint32_t position = reg(c, v0) + kBonePosition;
        tip = word(frame + kTips + 16u * u32(foot));
        for (const std::uint32_t to : {top, u32(tip), bottom}) g.copy128(position, to, v0);
        g.write_float(top + kY, g.add(component(top, kY), kAbove));
        g.write_float(bottom + kY, g.add(component(bottom, kY), kBelow));
        for (const std::uint32_t axis : {0u, kY, kZ}) g.write_float(direction + axis, g.sub(component(bottom, axis), component(top, axis)));
        g.write_float(direction + kW, kOne);
        cost(c, 57);
        if (!ask_game(fn::grid_cell_00165350, 0x002A1EE8u, stage, top, frame + kFirstCell, frame + kSecondCell)) return false;
        const std::int32_t first = i16(ld16(frame + kFirstCell)), second = i16(ld16(frame + kSecondCell));
        cost(c, 4);
        if (!ask_game(fn::cell_address_00160590, 0x002A1EF8u, stage, first, second)) return false;
        cost(c, 2);
        if (c.r[v0].d[0] == 0u) return true;
        list = word(ld32(reg(c, v0)));
        cost(c, 3);
        if (list == 0u) return true;
        const std::uint32_t count = ld16(u32(list));
        triangle = word(ld32(u32(list) + 4u));
        index = 0u;
        cost(c, 5);
        if (count == 0u) return true;
        keep_address(kFoundAt, at + kFound);
        point = word(at + kPoint);
        keep_address(kNearAt, at + kOnFloor);
        keep_address(kVeryNearAt, at + kVeryNear);
        normal = word(at + kNormal);
        cost(c, 8);
        return test_triangles();
    }

    // Donde tiene que ir el pie: la punta como esta en la animacion, subida o bajada lo que el piso difiere de la altura del luchador, de a poco.
    bool set_goal() {
        const std::uint32_t at = record_of(leg), stance = frame + kStance, gap = frame + kGap, goal = frame + kGoal;
        store_origin(stance);
        const Float y = g.sub(component(at + kHeldPoint, kY), component(at + kPoint, kY));
        const Float x = g.sub(component(at + kHeldPoint, 0u), component(at + kPoint, 0u));
        const Float z = g.sub(component(at + kHeldPoint, kZ), component(at + kPoint, kZ));
        g.write_float(gap, x);
        g.write_float(gap + kY, y);
        g.write_float(gap + kZ, z);
        g.write_float(gap + kW, kOne);
        const bool holds = less_or_equal(c, squared_length(x, y, z), kHold2);
        cost(c, 32);
        if (holds) {
            g.copy128(at + kHeldPoint, stance, v0);
            cost(c, 2);
        } else {
            g.copy128(at + kPoint, stance, v0);
            g.copy128(at + kPoint, at + kHeldPoint, v0);
            cost(c, 5);
        }
        g.copy128(frame + kTips + 16u * u32(leg_again), goal, v0);
        raise = word(at + kRaise);
        dt = ld32(u32(fighter) + luchador::dt);
        wanted = g.sub(g.read_float(stance_y), g.read_float(root_y)).bits;
        cost(c, 19);

        // El paso del cuadro, frenado por los efectos de estado: el 11 le gana al 10, y el 15 se suma.
        const auto slow_down = [&](std::uint32_t scale) { dt = g.mul(Float{dt}, Float{scale}).bits; };
        const std::uint32_t status = u32(fighter) + luchador::estado;
        if (!ask_game(fn::fighter_status_has_effect_002B3C50, 0x002A2234u, status, kEffectSlow11)) return false;
        cost(c, 2);
        if (c.r[v0].d[0] != 0u) {
            slow_down(slow_11);
            cost(c, 1);
        } else {
            cost(c, 3);
            if (!ask_game(fn::fighter_status_has_effect_002B3C50, 0x002A237Cu, status, kEffectSlow10)) return false;
            cost(c, 2);
            if (c.r[v0].d[0] != 0u) {
                slow_down(slow_10);
                cost(c, 2);
            }
            if (cut_point(c, 0x002A2240u)) return false;
        }
        cost(c, 3);
        if (!ask_game(fn::fighter_status_has_effect_002B3C50, 0x002A224Cu, status, kEffectSlow15)) return false;
        cost(c, 2);
        if (c.r[v0].d[0] != 0u) {
            slow_down(slow_15);
            cost(c, 1);
        }

        const Float now = g.read_float(raise);
        const Float next = g.mul_add(now, g.mul(kFollow, g.sub(Float{wanted}, now)), Float{dt});
        g.write_float(raise, next);
        cost(c, 12);
        if (!ask_game(fn::libm_fabsf_0011CF48, 0x002A2288u, next)) return false;
        cost(c, 6);
        if (less(c, Float{c.f[0]}, kMaxRaise)) {
            g.write_float(goal_y, g.add(g.read_float(goal_y), g.read_float(raise)));
            cost(c, 5);
            if (cut_point(c, 0x002A22A0u)) return false;
        }
        return true;
    }
    // Dobla la pierna `leg` hasta que la punta llegue a kGoal. Cada hueso queda en el registro que usaba el que ya no hace falta.
    bool bend_leg() {
        std::uint64_t &hip = c.r[s5].d[0], &knee = c.r[s4].d[0], &ankle = c.r[s3].d[0], &bones = c.r[s3].d[0];
        const std::uint32_t model = u32(fighter) + luchador::modelo, axis = frame + kBendAxis, scale = frame + kBendScale;
        const auto bone_of = [&](std::uint32_t part) { return ld16(u32(bones) + 2u * part); };
        st32(axis, 0u);
        st32(axis + kY, 0u);
        for (const std::uint32_t at : {axis + kZ, axis + kW, scale, scale + kY, scale + kZ, scale + kW}) st32(at, kOne.bits);
        bones = word(dato::huesos_de_las_piernas + 8u * u32(leg_again));
        cost(c, 22);
        if (!ask_game(fn::forward_entry1582_00155F00, 0x002A22F8u, model, bone_of(0u))) return false;
        hip = c.r[v0].d[0];
        cost(c, 4);
        if (!ask_game(fn::forward_entry1582_00155F00, 0x002A2308u, model, bone_of(1u))) return false;
        knee = c.r[v0].d[0];
        cost(c, 4);
        if (!ask_game(fn::forward_entry1582_00155F00, 0x002A2318u, model, bone_of(2u))) return false;
        const std::uint32_t tip_bone = bone_of(3u);
        ankle = c.r[v0].d[0];
        cost(c, 4);
        if (!ask_game(fn::forward_entry1582_00155F00, 0x002A2328u, model, tip_bone)) return false;
        st64(frame, word(axis));  // los argumentos noveno y decimo, por la pila
        st64(frame + 8u, word(frame + kStance));
        cost(c, 16);
        return ask_game(fn::fighter_solve_two_joint_ccd_ik_002B4DB0, 0x002A2368u, kTries, hip, knee, ankle, c.r[v0].d[0], frame + kGoal, u32(leg_record) + luchador::apoyo_a + kNormal, scale, kTolerance);
    }
};

// fighter_update_foot_ground_ik_002A1CD0(a0 = luchador): apoya los pies en el piso, una vez por cuadro. Anota si cada pie esta en el piso (kOnFloor, a menos de 4) y dobla la pierna
// del pie apoyado para que siga la altura del escenario. Toma el piso mas alto que cruce el tramo, no el primero. Los personajes desde el 29 no doblan las piernas: sus pies estan
// en el piso si el cuerpo lo esta.
// MOD-HOOK: que tan rapido acompania el piso: kFollow (0,17 de lo que falta por cuadro). Hasta que escalon: kMaxRaise (4).
// MOD-HOOK: desde donde y hasta donde busca el piso cada pie: kAbove y kBelow. A que distancia cuenta como apoyado (pasos, polvo): kNear2, al cuadrado.
// MOD-HOOK: que personajes lo usan: `group`. Un modelo nuevo tiene que tener las piernas en los huesos de dato::huesos_de_las_piernas.
// MOD-HOOK: kHold2 clavaria el pie donde piso, pero no hace nada: kHeldPoint se borra al empezar cada cuadro (feet_forget_ground_002A2460).
bool fighter_update_foot_ground_ik_002A1CD0(Cpu &c, std::uint32_t depth) {
    using Feet = FeetOnGround;
    const std::uint64_t fighter_argument = c.r[a0].d[0];
    Feet feet{{&c, depth}, Feet::kFrame.open(c)};
    feet.fighter = fighter_argument;
    const std::uint32_t frame = feet.frame;
    for (std::uint32_t i = 0; i < 5u; ++i) st32(frame + Feet::kSavedFloats + 4u * i, c.f[20 + i]);
    const auto finish = [&] {
        for (std::uint32_t i = 0; i < 5u; ++i) c.f[20 + i] = ld32(frame + Feet::kSavedFloats + 4u * i);
        cost(c, 17);
        return Feet::kFrame.close(c);
    };
    const auto current_stage = [&] {
        const std::uint32_t stage = ld32(current_combat(c) + combate::escenario);
        leave_in_v1(c, stage);
        cost(c, 4);
        return stage;
    };

    for (std::uint32_t i = 0; i < Feet::kFeet; ++i) {
        store_origin(frame + Feet::kTips + 16u * i);
        const std::uint32_t at = feet.record_of(i);
        st8(at + Feet::kWasOnFloor, ld8(at + Feet::kOnFloor));
        st8(at + Feet::kWasFound, ld8(at + Feet::kFound));
    }
    cost(c, 36);
    if (!feet.ask_game(fn::feet_forget_ground_002A2460, 0x002A1D60u, feet.record_of(0u))) return true;

    const std::uint32_t group = character_group(c, ld16(u32(feet.fighter) + luchador::id_personaje));
    leave_in_v1(c, group);
    cost(c, 4);
    if (group == 0u && cut_point(c, 0x002A1D88u)) return true;
    cost(c, 5);
    if (group != 0u) {
        const std::uint32_t on_ground = ld8(u32(feet.fighter) + luchador::toca_suelo);
        leave_in_v1(c, on_ground);
        for (std::uint32_t i = 0; i < Feet::kFeet; ++i) st8(feet.record_of(i) + Feet::kOnFloor, u8(on_ground));
        cost(c, 4);
        return finish();
    }

    feet.stage = word(current_stage());
    if (feet.stage != 0u) {
        feet.foot = 0u;
        cost(c, 1);
        for (;;) {
            if (!feet.find_floor()) return true;
            ++feet.foot;
            cost(c, 5);
            if (feet.foot == Feet::kFeet) break;
            if (cut_point(c, 0x002A1DB0u)) return true;
        }
    }
    if (current_stage() != 0u) {
        feet.g.copy128(ld32(u32(feet.fighter) + luchador::puntero_nodo) + matriz_de_nodo::traslacion, frame + Feet::kRoot, a0);
        feet.root_y = word(frame + Feet::kRoot + Feet::kY);
        feet.stance_y = word(frame + Feet::kStance + Feet::kY);
        feet.goal_y = word(frame + Feet::kGoal + Feet::kY);
        feet.slow_11 = ld32(dato::escala_tiempo_efecto_11);
        feet.slow_10 = ld32(dato::escala_tiempo_efecto_10);
        feet.slow_15 = ld32(dato::escala_tiempo_efecto_15);
        feet.leg = 0u;
        cost(c, 13);
        for (;;) {
            feet.leg_again = feet.leg;
            feet.leg_record = word(feet.record_of(feet.leg) - luchador::apoyo_a);
            const bool planted = ld8(feet.record_of(feet.leg) + Feet::kPlanted) != 0u;
            cost(c, 8);
            if (planted) {
                if (!feet.set_goal() || !feet.bend_leg()) return true;
                cost(c, 2);
                if (cut_point(c, 0x002A20F8u)) return true;
            } else {
                cost(c, 1);
            }
            ++feet.leg;
            cost(c, 5);
            if (feet.leg == Feet::kFeet) break;
            if (cut_point(c, 0x002A20D4u)) return true;
        }
        leave_in_v1(c, 0u);
        cost(c, 1);
    }
    cost(c, 2);
    return finish();
}

// ---- El piso que tiene debajo, en cada cuadro ----

// Busca el primer triangulo de piso que cruza un tramo vertical. Los cuatro primeros campos son lugares de la pila; los seis registros, donde busca la traduccion lo que sobrevive a las llamadas.
struct FloorSearch {
    std::uint32_t hit, direction, bottom, top;
    Reg list, index, triangle, hit_y, hit_z, hit_w;
    int cycles;  // de armar el tramo y mirar la lista
    std::uint32_t back, cut;
};
enum class Floor { none, found, gone };  // gone: hubo un corte: hay que salir sin tocar nada

// El tramo: desde el lugar del luchador mas `above` hasta el mismo lugar mas `below` (sin `below`, hasta el lugar justo). La altura crece hacia abajo.
void build_segment(Guest &g, std::uint32_t frame, const FloorSearch &s, std::uint32_t place, Float above, const Float *below) {
    const std::uint32_t top = frame + s.top, bottom = frame + s.bottom, direction = frame + s.direction;
    g.copy128(place, top, v0);
    g.copy128(place, bottom, v1);
    g.write_float(top + 4u, g.add(g.read_float(top + 4u), above));
    if (below != nullptr) g.write_float(bottom + 4u, g.add(g.read_float(bottom + 4u), *below));
    for (const std::uint32_t axis : {0u, 8u, 4u}) {
        const Float length = g.sub(g.read_float(bottom + axis), g.read_float(top + axis));
        g.write_float(direction + axis, length);
        leave_in_f0(*g.c, length);
    }
    g.write_float(direction + 12u, kOne);
}
Floor find_floor(Guest &g, std::uint32_t frame, const FloorSearch &s) {
    using Triangle = SnapToGround;
    Cpu &c = *g.c;
    const std::uint32_t list = c.r[s.list].w[0], count = ld16(list);
    std::uint64_t &index = c.r[s.index].d[0], &triangle = c.r[s.triangle].d[0];
    triangle = word(ld32(list + 4u));
    index = 0u;
    cost(c, s.cycles);
    if (count == 0u) return Floor::none;
    c.r[s.hit_y].d[0] = word(frame + s.hit + 4u);
    c.r[s.hit_z].d[0] = word(frame + s.hit + 8u);
    c.r[s.hit_w].d[0] = word(frame + s.hit + 12u);
    cost(c, 3);
    for (;;) {
        const bool disabled = (ld16(u32(triangle) + Triangle::kState) & Triangle::kDisabled) != 0u;
        cost(c, 5);
        if (!disabled) {
            const std::uint32_t kind = ld32(u32(triangle) + Triangle::kKind);
            const bool is_floor = (kind & Triangle::kFloor) != 0u;
            leave_in_v1(c, word(kind));
            cost(c, 6);
            if (is_floor) {
                store_origin(frame + s.hit);
                cost(c, 11);
                if (!call_game(c, g.depth, fn::math_test_segment_against_triangle_00146EA0, s.back, triangle, frame + s.top, frame + s.bottom, frame + s.hit, frame + s.direction)) return Floor::gone;
                cost(c, 3);
                if ((c.r[v0].d[0] & 0xFFu) != 0u) return Floor::found;
            }
        }
        index = (index + 1u) & 0xFFFFu;
        triangle = word(u32(triangle) + Triangle::kTriangleBytes);
        const bool more = index < ld16(list);
        cost(c, 6);
        if (!more) return Floor::none;
        if (cut_point(c, s.cut)) return Floor::gone;
    }
}

struct CellFloor {
    static constexpr OriginalFrame kFrame{320u, 16u, 7u};
    static constexpr std::uint32_t kSavedF20 = 0u, kNewLight = 144u, kStageLight = 240u;  // en la pila
    static constexpr FloorSearch kBelow{256u, 272u, 288u, 304u, s1, s2, s3, s0, s5, s6, 43, 0x002A3868u, 0x002A3810u};
    static constexpr FloorSearch kStanding{176u, 192u, 208u, 224u, s1, s3, s5, s2, s0, s6, 41, 0x002A3AACu, 0x002A3A54u};
    static constexpr Float kFromAbove{f32(-3.0f)}, kDownTo{f32(100.0f)};  // de donde a donde mira que tiene debajo
    static constexpr Float kLightShare{0x3E4CCCCDu};                      // 0,2: que parte de lo que falta para la luz del escenario cambia por cuadro
    static constexpr std::uint32_t kStageLightBytes = 176u;               // de cada escenario en dato::luces_por_escenario; primero va el color del ambiente
    static constexpr SlowStepReturns kSlowStep{0x002A38E8u, 0x002A3B00u, 0x002A38FCu, 0x002A3908u};

    Guest g;
    std::uint32_t frame;
    Cpu &c = *g.c;
    std::uint64_t &fighter = c.r[s4].d[0], &list = c.r[s1].d[0];  // donde los busca la traduccion

    std::uint32_t at(std::uint32_t field) const { return u32(fighter) + field; }
    std::uint32_t place() const { return ld32(at(luchador::puntero_nodo)) + matriz_de_nodo::traslacion; }

    // Los triangulos de la casilla. `any`: hay. Devuelve false si hubo un corte (tambien los que siguen).
    bool find_list(std::uint64_t stage, std::int32_t first, std::int32_t second, bool &any) {
        cost(c, 18);
        if (!call_game(c, g.depth, fn::cell_address_00160590, 0x002A3738u, stage, first, second)) return false;
        any = c.r[v0].d[0] != 0u;
        cost(c, 2);
        if (!any) return true;
        list = word(ld32(reg(c, v0)));
        any = list != 0u;
        cost(c, 3);
        return true;
    }
    // La luz del ambiente del luchador se acerca de a poco a la del escenario.
    bool approach_stage_light() {
        store_origin(frame + kStageLight);
        const std::uint32_t stage = ld32(current_combat(c) + combate::escenario);
        cost(c, 14);
        if (stage != 0u) {
            g.copy128(dato::luces_por_escenario + kStageLightBytes * ld16(stage + tarea_escenario::id_escenario), frame + kStageLight, v0);
            cost(c, 11);
        }
        c.f[20] = ld32(at(luchador::dt));
        cost(c, 4);
        if (!slow_step(c, g.depth, u32(fighter), kSlowStep)) return false;
        const Float share = g.mul(kLightShare, Float{c.f[20]});
        for (const std::uint32_t channel : {0u, 4u, 8u}) {
            const Float now = g.read_float(at(luchador::color_luz_ambiente) + channel);
            g.write_float(frame + kNewLight + channel, g.mul_add(now, share, g.sub(g.read_float(frame + kStageLight + channel), now)));
        }
        g.write_float(frame + kNewLight + 12u, kOne);
        g.copy128(frame + kNewLight, at(luchador::color_luz_ambiente), v0);
        cost(c, 28);
        return true;
    }
    // Que piso tiene debajo, aunque este en el aire: lo usan la sombra y los efectos. Se busca una vez por cuadro.
    bool look_below() {
        const bool known = ld8(at(luchador::sobre_celda)) != 0u;
        cost(c, 3);
        if (known) return true;
        build_segment(g, frame, kBelow, place(), kFromAbove, &kDownTo);
        const Floor floor = find_floor(g, frame, kBelow);
        if (floor != Floor::found) return floor == Floor::none;
        st8(at(luchador::sobre_celda), 1u);
        g.copy128(frame + kBelow.hit, at(luchador::vector_celda), v0);
        g.copy128(u32(c.r[kBelow.triangle].d[0]) + triangulo_de_colision::normal, at(luchador::normal_celda), v0);
        return approach_stage_light();
    }
    // Lo apoya en el piso, si lo hay entre los dos ajustes del luchador.
    bool stand(bool &standing) {
        const Float below = g.read_float(at(luchador::ajuste_limite_superior));
        build_segment(g, frame, kStanding, place(), g.read_float(at(luchador::ajuste_limite_inferior)), &below);
        const Floor floor = find_floor(g, frame, kStanding);
        standing = floor == Floor::found;
        if (!standing) return floor == Floor::none;
        g.copy128(u32(c.r[kStanding.triangle].d[0]) + triangulo_de_colision::normal, at(luchador::punto_triangulo_celda), v1);
        const Float height = g.read_float(frame + kStanding.hit + 4u);
        leave_in_v1(c, word(ld32(at(luchador::puntero_nodo))));
        leave_in_f0(c, height);
        g.write_float(place() + 4u, height);
        cost(c, 7);
        return true;
    }
};

// fighter_collide_stage_cell_triangles_002A36F0(a0 = luchador, a1 = escenario, a2 y a3 = casilla): anota que piso tiene debajo y, si lo pisa, lo pone a esa altura. Devuelve 1 si quedo apoyado.
// De paso acerca la luz del luchador a la del escenario; si no hay ningun piso debajo, la luz no cambia. Toma el primer triangulo que sirva, no el mas alto.
// MOD-HOOK: que tan rapido toma la luz del escenario: kLightShare. Hasta donde se busca el piso para la sombra y los efectos: kDownTo.
bool fighter_collide_stage_cell_triangles_002A36F0(Cpu &c, std::uint32_t depth) {
    const std::uint64_t fighter = c.r[a0].d[0], stage = c.r[a1].d[0];
    const std::int32_t first = i16(argument(c, 2)), second = i16(argument(c, 3));
    CellFloor cell{{&c, depth}, CellFloor::kFrame.open(c)};
    st32(cell.frame + CellFloor::kSavedF20, c.f[20]);
    cell.fighter = fighter;
    bool any = false, standing = false;
    if (!cell.find_list(stage, first, second, any)) return true;
    if (any && (!cell.look_below() || !cell.stand(standing))) return true;
    if (!standing) cost(c, 2);
    c.r[v0].d[0] = standing ? 1u : 0u;
    c.f[20] = ld32(cell.frame + CellFloor::kSavedF20);
    cost(c, 11);
    return CellFloor::kFrame.close(c);
}

struct KeepOnStage {
    static constexpr OriginalFrame kFrame{336u, 16u, 8u};
    static constexpr std::uint32_t kSavedF20 = 0u, kStill = 160u, kStart = 176u;  // en la pila
    // De dato::limites_por_escenario: seis numeros de 16 bits por escenario.
    enum Limit : std::uint32_t { kLeastX, kMostX, kUnused, kLowest, kLeastZ, kMostZ, kLimits };
    static constexpr Float kFallPerFrame{0x3DCCCCCDu}, kFastestFall{f32(20.0f)};  // 0,1
    static constexpr Float kFromFarAbove{f32(-300.0f)};
    static constexpr std::uint32_t kStageSwitch = 17081u;                          // se prende en los cuadros en que no se busca el piso; no se sabe quien lo lee
    static constexpr std::uint32_t kVeryNear = FeetOnGround::kVeryNear;
    static constexpr std::uint32_t kPlaceInTeam = 60u;                             // del equipo: cual de los dos es
    // Mirar la casilla donde esta: un vector y los dos numeros de la casilla en la pila, y los dos retornos.
    struct CellLook {
        std::uint32_t place, first, second;
        int cycles;
        std::uint32_t back_cell, back_floor;
    };
    static constexpr CellLook kNotLooking{224u, 332u, 328u, 16, 0x002A3324u, 0x002A3338u}, kLooking{208u, 324u, 320u, 13, 0x002A3374u, 0x002A3388u}, kFallen{192u, 316u, 312u, 12, 0x002A34ACu, 0x002A34C0u};
    static constexpr FloorSearch kFromTop{240u, 256u, 272u, 288u, s0, s1, s2, s5, s6, s7, 37, 0x002A35DCu, 0x002A3584u};

    Guest g;
    std::uint32_t frame;
    Cpu &c = *g.c;
    // Lo que sobrevive a las llamadas y a los cortes (y donde lo busca la traduccion).
    std::uint64_t &fighter = c.r[s4].d[0], &stage = c.r[s0].d[0], &list = c.r[s0].d[0], &rescued = c.r[s3].d[0], &moved = c.r[a2].d[0];
    std::uint32_t &dt = c.f[20], &most_x = c.f[3], &least_z = c.f[4], &most_z = c.f[1];

    std::uint32_t at(std::uint32_t field) const { return u32(fighter) + field; }
    std::uint32_t place() const { return ld32(at(luchador::puntero_nodo)) + matriz_de_nodo::traslacion; }
    void find_stage() { stage = word(ld32(current_combat(c) + combate::escenario)); }
    Float limit(Limit which) const {
        const std::uint32_t row = dato::limites_por_escenario + 2u * kLimits * ld16(u32(stage) + tarea_escenario::id_escenario);
        return Guest::from_int(u32(std::int32_t{i16(ld16(row + 2u * which))}));
    }

    // Lo devuelve adentro del escenario, a lo largo y a lo ancho. Devuelve false si hubo un corte (tambien los que siguen).
    bool keep_inside() {
        moved = word(place());
        const Float least_x = limit(kLeastX);
        most_x = limit(kMostX).bits;
        least_z = limit(kLeastZ).bits;
        most_z = limit(kMostZ).bits;
        const std::uint32_t x = u32(moved), z = x + 8u;
        const auto put = [&](std::uint32_t axis, Float value, std::uint32_t cut) {
            cost(c, 2);
            g.write_float(axis, value);
            return !cut_point(c, cut);
        };
        cost(c, 25);
        if (less(c, g.read_float(x), least_x) && !put(x, least_x, 0x002A32A8u)) return false;
        cost(c, 4);
        if (!less_or_equal(c, g.read_float(x), Float{most_x}) && !put(x, Float{most_x}, 0x002A32B8u)) return false;
        cost(c, 4);
        if (less(c, g.read_float(z), Float{least_z}) && !put(z, Float{least_z}, 0x002A32C8u)) return false;
        cost(c, 4);
        return less_or_equal(c, g.read_float(z), Float{most_z}) || put(z, Float{most_z}, 0x002A32D8u);
    }
    // El piso de la casilla donde esta. La respuesta de fighter_collide_stage_cell_triangles_002A36F0 queda en v0.
    bool look_at_cell(const CellLook &look) {
        const std::uint32_t covered = frame + look.place;
        store_origin(covered);
        g.copy128(place(), covered, v0);
        cost(c, look.cycles);
        if (!call_game(c, g.depth, fn::grid_cell_00165350, look.back_cell, stage, covered, frame + look.first, frame + look.second)) return false;
        cost(c, 5);
        return call_game(c, g.depth, fn::fighter_collide_stage_cell_triangles_002A36F0, look.back_floor, fighter, stage, ld32(frame + look.first), ld32(frame + look.second));
    }
    // Sin luchador::detectar_suelo (saltos y caidas) mira igual que hay debajo, pero no cuenta como pisar.
    bool look_for_floor() {
        const bool looks = ld8(at(luchador::detectar_suelo)) != 0u;
        cost(c, 3);
        if (!looks) {
            st8(at(luchador::toca_suelo), 0u);
            st8(at(kStageSwitch), 1u);
            if (!look_at_cell(kNotLooking)) return false;
            cost(c, 2);
            return true;
        }
        if (!look_at_cell(kLooking)) return false;
        st8(at(luchador::toca_suelo), u8(reg(c, v0)));
        cost(c, 2);
        return true;
    }
    // Apoyado: pisa el suelo, o tiene los dos pies casi tocandolo.
    bool check_standing(bool &standing) {
        const auto decide = [&](bool result, int cycles) {
            standing = result;
            leave_in_v1(c, result ? 1u : 0u);
            cost(c, cycles);
        };
        const bool touches = ld8(at(luchador::toca_suelo)) != 0u;
        cost(c, 2);
        if (touches) {
            decide(true, 2);
            return !cut_point(c, 0x002A33B4u);
        }
        for (const std::uint32_t foot : {luchador::apoyo_a, luchador::apoyo_b}) {
            const bool near = ld8(at(foot + kVeryNear)) != 0u;
            cost(c, 3);
            if (!near) {
                decide(false, 2);
                return !cut_point(c, 0x002A33B4u);
            }
        }
        decide(true, 1);
        return true;
    }
    // La bajada aparte de vel_y (kExtraFall): cada vez mas rapida, hasta kFastestFall. Es la que lo hace seguir una rampa o una escalera.
    bool sink(bool standing) {
        const std::uint32_t speed = at(kExtraFall);
        cost(c, 2);
        if (standing) {
            cost(c, 2);
            st32(speed, 0u);
            return !cut_point(c, 0x002A3420u);
        }
        const bool sinks = ld16(at(kHalf16964)) != 0u;
        cost(c, 3);
        if (!sinks) {
            st32(speed, 0u);
            cost(c, 1);
            return true;
        }
        const std::uint32_t height = place() + 4u;
        const Float before = g.read_float(speed);
        g.write_float(height, g.mul_add(g.read_float(height), before, Float{dt}));
        const Float faster = g.mul_add(g.read_float(speed), kFallPerFrame, Float{dt});
        g.write_float(speed, faster);
        cost(c, 19);
        if (!less(c, faster, kFastestFall)) {
            cost(c, 2);
            g.write_float(speed, kFastestFall);
        }
        return true;
    }
    // Quedo mas abajo que el fondo del escenario? Sin escenario, el fondo es 0.
    bool fell_through() {
        Float lowest = kZero;
        find_stage();
        cost(c, 5);
        if (stage != 0u) {
            lowest = limit(kLowest);
            cost(c, 11);
        }
        const std::uint32_t node = ld32(at(luchador::puntero_nodo));
        const Float height = g.read_float(node + matriz_de_nodo::traslacion_y);
        leave_in_v1(c, word(node));
        leave_in_f0(c, height);
        cost(c, 5);
        return !less_or_equal(c, height, lowest);
    }
    // Se cayo del escenario: lo sube al piso que haya encima de el, buscando desde muy arriba. `rescued`: lo encontro.
    bool rescue_from_above() {
        rescued = 0u;
        cost(c, 2);
        if (stage == 0u) return true;
        if (!look_at_cell(kFallen)) return false;
        const std::int32_t first = i16(ld16(frame + kFallen.first)), second = i16(ld16(frame + kFallen.second));
        cost(c, 4);
        if (!call_game(c, g.depth, fn::cell_address_00160590, 0x002A34D0u, stage, first, second)) return false;
        const bool has_cell = c.r[v0].d[0] != 0u;
        cost(c, 2);
        if (!has_cell) return true;
        list = word(ld32(reg(c, v0)));
        cost(c, 3);
        if (list == 0u) return true;
        build_segment(g, frame, kFromTop, place(), kFromFarAbove, nullptr);
        const Floor floor = find_floor(g, frame, kFromTop);
        if (floor != Floor::found) return floor == Floor::none;
        const Float height = g.read_float(frame + kFromTop.hit + 4u);
        leave_in_f0(c, height);
        g.write_float(place() + 4u, height);
        rescued = 1u;
        cost(c, 5);
        return true;
    }
    // Tampoco hay piso encima: vuelve quieto al lugar donde empezo la pelea.
    bool put_at_start() {
        cost(c, 2);
        if (!call_game(c, g.depth, fn::get_word_at_88_002B0C20, 0x002A3628u, fighter)) return false;
        const std::uint32_t team = ld16(reg(c, v0) + kPlaceInTeam), stage_id = ld16(ld32(current_combat(c) + combate::escenario) + tarea_escenario::id_escenario);
        cost(c, 6);
        if (!call_game(c, g.depth, fn::stage_get_fighter_start_position_002AFA30, 0x002A3640u, frame + kStart, stage_id, team)) return false;
        store_origin(frame + kStill);
        g.copy128(frame + kStart, place(), a2);
        st32(at(kExtraFall), 0u);
        g.copy128(frame + kStill, at(luchador::vel_x), a0);
        const Float still_w = g.read_float(reg(c, gp) - gp_::velocidad_w_inicial_luchador);
        g.write_float(at(luchador::vel_w), still_w);
        st8(at(luchador::toca_suelo), 1u);
        leave_in_v1(c, 1u);
        leave_in_f0(c, still_w);
        cost(c, 17);
        return true;
    }
    bool close(int cycles) {
        c.f[20] = ld32(frame + kSavedF20);
        cost(c, cycles);
        return kFrame.close(c);
    }
};

// fighter_update_stage_cell_collision_002A3200(a0 = luchador, f12 = paso del cuadro): lo mantiene sobre el escenario. No lo deja salir por los costados, busca el piso que tiene debajo, lo hace
// bajar si no pisa nada y, si termina debajo del escenario, lo devuelve arriba: al piso que tenga encima o, si no hay, al lugar donde empezo la pelea.
// MOD-HOOK: hasta donde se puede caminar en cada escenario y a que altura se lo da por caido: la tabla dato::limites_por_escenario. En el disco x y z van de -1000 a 1000 casi siempre: a los
// MOD-HOOK: bordes de verdad los pone el choque con las paredes.
// MOD-HOOK: que tan rapido baja al dejar de pisar: kFallPerFrame y kFastestFall. Para un escenario con precipicios, cambiar rescue_from_above y put_at_start.
bool fighter_update_stage_cell_collision_002A3200(Cpu &c, std::uint32_t depth) {
    const std::uint64_t fighter = c.r[a0].d[0];
    const Float dt = float_argument(c);
    KeepOnStage keep{{&c, depth}, KeepOnStage::kFrame.open(c)};
    st32(keep.frame + KeepOnStage::kSavedF20, c.f[20]);
    keep.fighter = fighter;
    st8(keep.at(luchador::sobre_celda), 0u);
    keep.find_stage();
    keep.dt = dt.bits;
    cost(c, 17);
    if (keep.stage != 0u) {
        if (!keep.keep_inside() || !keep.look_for_floor()) return true;
    } else {
        cost(c, 1);
    }
    bool standing = false;
    if (!keep.check_standing(standing) || !keep.sink(standing)) return true;
    if (!keep.fell_through()) return keep.close(12);
    if (!keep.rescue_from_above()) return true;
    leave_in_v1(c, keep.rescued);
    cost(c, 3);
    if (keep.rescued != 0u) return keep.close(12);
    if (!keep.put_at_start()) return true;
    return keep.close(11);
}

// ---- El choque contra el escenario, de fabrica ----

// cell_contact_init_point_and_down_normal_00297CB0(a0 = luchador::vector_celda): todavia no toco ningun piso: el punto queda muy abajo (1000; la y crece hacia abajo) y la normal, para arriba.
bool cell_contact_init_point_and_down_normal_00297CB0(Cpu &c) {
    constexpr std::uint32_t kFrameBytes = 32u, kNormalScratch = 0u, kPointScratch = 16u;  // el original arma los dos vectores en su pila
    constexpr Float kFar{f32(1000.0f)}, kUp{f32(-1.0f)};
    const std::uint32_t contact = argument(c, 0), stack = reg(c, sp) - kFrameBytes;
    Guest g{&c, 0u};

    store_origin(stack + kPointScratch);
    g.write_float(stack + kPointScratch + 4u, kFar);
    store_origin(stack + kNormalScratch);
    g.write_float(stack + kNormalScratch + 4u, kUp);
    g.copy128(stack + kPointScratch, contact, a1);
    g.copy128(stack + kNormalScratch, contact + 16u, v1);
    cost(c, 18);
    return return_nothing(c);
}

// foot_forget_ground_002A23F0(a0 = registro de un pie): ningun piso debajo. Sus tres vectores quedan en (0, 0, 0, 1).
bool foot_forget_ground_002A23F0(Cpu &c) {
    constexpr std::uint32_t kFrameBytes = 48u;
    struct Vector {
        std::uint32_t field, scratch;
        Reg through;
    };
    constexpr Vector kVectors[] = {{FeetOnGround::kPoint, 32u, a2}, {FeetOnGround::kHeldPoint, 16u, a1}, {FeetOnGround::kNormal, 0u, v1}};
    Guest g{&c, 0u};
    const std::uint32_t foot = argument(c, 0);
    li(c, sp, reg(c, sp) - kFrameBytes);
    for (const std::uint32_t flag : {FeetOnGround::kOnFloor, FeetOnGround::kVeryNear, FeetOnGround::kFound}) g.write8(foot + flag, 0u);
    for (const Vector &vector : kVectors) {
        store_origin(reg(c, sp) + vector.scratch);
        g.copy128(reg(c, sp) + vector.scratch, foot + vector.field, vector.through);
    }
    cost(c, 25);
    return leave(c, kFrameBytes);
}

// fighter_stage_collision_state_reset_00297D00(a0 = luchador::choque_escenario): sin ningun choque anotado.
bool fighter_stage_collision_state_reset_00297D00(Cpu &c) {
    constexpr std::uint32_t kFrameBytes = 16u;
    const std::uint32_t state = argument(c, 0);
    Guest g{&c, 0u};
    li(c, sp, reg(c, sp) - kFrameBytes);
    if (!forget_stage_contact(g, state, reg(c, sp), {v1, 9, 0x00297D24u})) return true;
    return leave(c, kFrameBytes);
}

// ---- La polvareda ----

// fighter_spawn_dust_cloud_00299570(a0 = luchador): diez nubes de polvo repartidas a su alrededor. Rompe ademas los objetos del escenario que tenga cerca.
// MOD-HOOK: cuanto polvo levanta: kPuffs; que tan repartido: kSpread. A que distancia rompe el escenario: kBreakRadius.
bool fighter_spawn_dust_cloud_00299570(Cpu &c, std::uint32_t depth) {
    static constexpr OriginalFrame kFrame{224u, 16u, 7u};
    constexpr std::uint32_t kSaved20 = 0u, kSaved21 = 4u, kCenter = 144u, kMatrix = 160u, kPlace = kMatrix + matriz_de_nodo::traslacion;  // en la pila
    constexpr std::uint32_t kPuffs = 10u;
    constexpr Float kSpread{f32(16.0f)}, kToCenter{f32(-8.0f)}, kRise{f32(4.0f)}, kBreakRadius{f32(30.0f)};
    Guest g{&c, depth};
    // Donde los busca la traduccion si el hilo cambia: ademas de estos, s1, s2, s5 y s6 guardan direcciones de la pila y f20 y f21, los dos decimales del reparto.
    std::uint64_t &node = c.r[s0].d[0], &puffs = c.r[s3].d[0], &fighter = c.r[s4].d[0];

    const std::uint64_t argument = c.r[a0].d[0];
    const std::uint32_t frame = kFrame.open(c);
    g.write32(frame + kSaved20, c.f[20]);
    g.write32(frame + kSaved21, c.f[21]);
    fighter = argument;
    puffs = 0u;
    li(c, s2, frame + kMatrix);
    li(c, s5, frame + kPlace);
    li(c, s1, frame + kPlace + 4u);
    li(c, s6, frame + kPlace + 8u);
    c.f[20] = kToCenter.bits;
    c.f[21] = kSpread.bits;
    cost(c, 21);

    // Corre el lugar al azar hasta media kSpread para cada lado.
    const auto scatter = [&](std::uint32_t axis) {
        const Float offset = g.mul_add(kToCenter, kSpread, random_unit(g, c.r[v0].d[0]));
        g.write_float(frame + kPlace + axis, g.add(g.read_float(frame + kPlace + axis), offset));
    };
    for (;;) {
        node = word(ld32(u32(fighter) + luchador::puntero_nodo));
        cost(c, 3);
        if (!call_game(c, depth, fn::mat4_set_identity_00322CE0, 0x002995D0u, frame + kMatrix)) return true;
        for (std::uint32_t row = 0u; row < 64u; row += 16u) g.copy128(u32(node) + row, frame + kMatrix + row, v0);
        g.write_float(frame + kPlace + 4u, g.sub(g.read_float(frame + kPlace + 4u), kRise));
        cost(c, 14);
        if (!call_game(c, depth, fn::random_next_mt19937_001AF5B0, 0x00299608u)) return true;
        scatter(0u);
        cost(c, 13);
        if (!call_game(c, depth, fn::random_next_mt19937_001AF5B0, 0x00299664u)) return true;
        scatter(8u);
        cost(c, 15);
        if (!call_game(c, depth, fn::fighter_spawn_dust_puff_00299750, 0x002996C8u, fighter, frame + kMatrix)) return true;
        puffs = (puffs + 1u) & 0xFFFFu;
        cost(c, 5);
        if (puffs >= kPuffs) break;
        if (cut_point(c, 0x002995C4u)) return true;
    }

    const std::uint32_t combat = current_combat(c), stage = ld32(combat + combate::escenario);
    leave_in_v1(c, word(combat));
    cost(c, 4);
    if (stage != 0u) {
        const std::uint32_t place = ld32(u32(fighter) + luchador::puntero_nodo);
        g.copy128(place + matriz_de_nodo::traslacion, frame + kCenter, v0);
        cost(c, 12);
        if (!call_game(c, depth, fn::object_scan_entries_near_point_002AE9A0, 0x0029971Cu, stage, frame + kCenter, place, kBreakRadius)) return true;
    }
    c.f[21] = ld32(frame + kSaved21);
    c.f[20] = ld32(frame + kSaved20);
    cost(c, 12);
    return kFrame.close(c);
}

// ---- Doblar una pierna para que el pie llegue a un punto ----

struct LegSolver {
    static constexpr OriginalFrame kFrame{1568u, 16u, 8u, true};
    static constexpr std::uint32_t kSavedF20 = 0u, kSavedF21 = 4u, kKneeScaleAt = kFrame.size;  // el noveno argumento llega por la pila de quien llama
    // De un hueso: su matriz (se puede cambiar) y la que ya incluye a los de arriba.
    static constexpr std::uint32_t kWorld = 64u, kWorldPlace = kWorld + matriz_de_nodo::traslacion;
    static constexpr Float kFarAway{f32(2.0f)};  // si termina mas lejos que esto, no se dobla nada
    static constexpr std::uint64_t kBent = ~0ull, kGaveUp = ~1ull;  // -1 y -2

    // En la pila.
    static constexpr std::uint32_t kLastGap = 336u, kGap = 544u, kLastPlace = 560u, kTipAt = 1056u, kAnkleAt = 1072u, kNow = 1408u, kGoal = 1424u, kKneeBefore = 1440u, kHipBefore = 1504u;
    static constexpr std::uint32_t kY = 4u, kZ = 8u, kW = 12u;

    // Girar uno de los dos huesos: lo que usa de la pila y sus retornos.
    struct Turn {
        std::uint32_t bone_world, to_local;                                    // la matriz del hueso y la inversa
        std::uint32_t pivot_world, pivot_out, pivot;                           // el hueso, visto desde el mismo
        std::uint32_t ankle_world, ankle_out, ankle;                           // el tobillo
        std::uint32_t goal_out, goal;                                          // adonde tiene que ir
        std::uint32_t to_ankle_gap, to_ankle, from, to_goal_gap, to_goal, to;  // las dos direcciones, desde el hueso
        std::uint32_t cross, axis, scaled, angles, limited, rotation, turn;    // el giro
        std::uint32_t back_world, back_invert, back_local, back_pivot, back_ankle, back_goal, back_to_ankle, back_to_goal, back_dot, back_cross, back_scale, back_limit, back_identity, back_build, back_copy,
            back_mark, back_multiply, back_apply;
    };
    static constexpr Turn kKnee{480u, 1344u, 1024u, 1040u, 1328u, 992u, 1008u, 1312u, 976u, 1296u, 960u, 464u, 1280u, 944u, 448u, 1264u, 320u, 912u, 928u, 1248u, 880u, 240u, 816u,
                                0x002B4FBCu, 0x002B4FE4u, 0x002B4FF0u, 0x002B5048u, 0x002B508Cu, 0x002B50A4u, 0x002B512Cu, 0x002B51D0u, 0x002B5204u, 0x002B5218u, 0x002B5250u, 0x002B5288u, 0x002B5298u,
                                0x002B52A4u, 0x002B52B0u, 0x002B52B8u, 0x002B52C8u, 0x002B52D4u};
    static constexpr Turn kHip{384u, 1184u, 784u, 800u, 1168u, 752u, 768u, 1152u, 736u, 1136u, 720u, 368u, 1120u, 704u, 352u, 1104u, 304u, 672u, 688u, 1088u, 640u, 176u, 576u,
                               0x002B52DCu, 0x002B5304u, 0x002B5310u, 0x002B5368u, 0x002B53A8u, 0x002B53C0u, 0x002B5448u, 0x002B54ECu, 0x002B5520u, 0x002B5534u, 0x002B556Cu, 0x002B55A4u, 0x002B55B4u,
                               0x002B55C0u, 0x002B55CCu, 0x002B55D4u, 0x002B55E4u, 0x002B55F0u};

    Guest g;
    std::uint32_t frame;
    Cpu &c = *g.c;
    // Lo que sobrevive a las llamadas (y donde lo busca la traduccion).
    std::uint64_t &hip = c.r[s5].d[0], &knee = c.r[s4].d[0], &ankle = c.r[s3].d[0], &tip = c.r[s2].d[0], &wanted = c.r[s0].d[0], &hip_scale = c.r[s8].d[0];
    std::uint64_t &tries_argument = c.r[s1].d[0], &ankle_place = c.r[s1].d[0], &ankle_place_again = c.r[s6].d[0];
    std::uint64_t &tries = c.r[s7].d[0], &tried = c.r[s2].d[0], &local = c.r[s0].d[0], &result = c.r[s0].d[0];
    std::uint32_t &tolerance = c.f[20], &aligned = c.f[21];

    // false = la llamada no volvio: hay que salir sin tocar nada (tambien en las que siguen).
    template <class... A> bool ask(int cycles, std::uint32_t target, std::uint32_t back, A... values) {
        cost(c, cycles);
        return call_game(c, g.depth, target, back, values...);
    }
    void copy_place(std::uint32_t from, std::uint32_t to) { g.copy128(from, to, v0); }
    // to = one - other, de a un eje.
    void store_gap(std::uint32_t one, std::uint32_t other, std::uint32_t to) {
        for (const std::uint32_t axis : {0u, kY, kZ}) g.write_float(to + axis, g.sub(g.read_float(one + axis), g.read_float(other + axis)));
        g.write_float(to + kW, kOne);
    }
    bool mark_changed(int cycles, std::uint32_t back, std::uint64_t bone) { return ask(cycles, fn::node_tree_mark_dirty_bit_recursive_003189D0, back, bone); }

    // Guarda como estaban los dos huesos y calcula adonde tiene que ir el tobillo: el punto pedido, menos lo que hay del tobillo a la punta del pie.
    bool prepare() {
        if (!ask(23, fn::mat4_set_identity_00322CE0, 0x002B4E0Cu, frame + kHipBefore)) return false;
        copy_matrix(g, u32(hip), frame + kHipBefore, {v0, v0, v0, v0});
        if (!ask(11, fn::mat4_set_identity_00322CE0, 0x002B4E38u, frame + kKneeBefore)) return false;
        copy_matrix(g, u32(knee), frame + kKneeBefore, {v0, v0, v0, v0});
        if (!ask(12, fn::object_apply_mat4_via_virtual_0013F7F0, 0x002B4E68u, hip, 0)) return false;
        copy_place(u32(tip) + kWorldPlace, frame + kTipAt);
        copy_place(u32(ankle) + kWorldPlace, frame + kAnkleAt);
        store_gap(frame + kAnkleAt, frame + kTipAt, frame + kGoal);
        for (const std::uint32_t axis : {0u, kY, kZ}) g.write_float(frame + kGoal + axis, g.add(g.read_float(u32(wanted) + axis), g.read_float(frame + kGoal + axis)));
        tries = tries_argument & 0xFFFFu;
        ankle_place = word(u32(ankle) + kWorldPlace);
        tried = 0u;
        cost(c, 39);
        return true;
    }
    // Lleva `world` a los ejes del hueso; pasa por `in` y `out` y queda en `kept`.
    bool to_bone_axes(int cycles, const Turn &t, std::uint32_t back, std::uint32_t in, std::uint32_t out, std::uint32_t kept) {
        if (!ask(cycles, fn::vec4_transform_mat4_003239D0, back, frame + out, frame + in, frame + t.to_local)) return false;
        copy_place(frame + out, frame + kept);
        return true;
    }
    bool unit_direction(int cycles, std::uint32_t back, std::uint32_t end, std::uint32_t start, std::uint32_t gap, std::uint32_t working, std::uint32_t kept) {
        store_gap(frame + end, frame + start, frame + gap);
        copy_place(frame + gap, frame + working);
        if (!ask(cycles, fn::vec3_normalize_00323F00, back, frame + working)) return false;
        copy_place(frame + working, frame + kept);
        return true;
    }
    // Gira `bone` para que el tobillo apunte al lugar pedido. `scale`: cuanto puede girar en cada eje.
    bool turn(const Turn &t, std::uint64_t &bone, std::uint32_t scale_from_stack) {
        if (!ask(2, fn::mat4_set_identity_00322CE0, t.back_world, frame + t.bone_world)) return false;
        copy_matrix(g, u32(bone) + kWorld, frame + t.bone_world, {v0, v0, v0, v0});
        if (!ask(10, fn::mat4_invert_rigid_003225F0, t.back_invert, frame + t.bone_world)) return false;
        local = c.r[v0].d[0];
        if (!ask(3, fn::mat4_set_identity_00322CE0, t.back_local, frame + t.to_local)) return false;
        copy_matrix(g, u32(local), frame + t.to_local, {v0, v0, v0, v0});

        copy_place(u32(bone) + kWorldPlace, frame + t.pivot_world);
        if (!to_bone_axes(22, t, t.back_pivot, t.pivot_world, t.pivot_out, t.pivot)) return false;
        const bool first = scale_from_stack != 0u;
        if (first) ankle_place_again = word(u32(ankle) + kWorldPlace);
        copy_place(u32(ankle_place_again), frame + t.ankle_world);
        if (!to_bone_axes(first ? 17 : 16, t, t.back_ankle, t.ankle_world, t.ankle_out, t.ankle)) return false;
        if (!to_bone_axes(6, t, t.back_goal, kGoal, t.goal_out, t.goal)) return false;
        if (!unit_direction(34, t.back_to_ankle, t.ankle, t.pivot, t.to_ankle_gap, t.to_ankle, t.from)) return false;
        if (!unit_direction(41, t.back_to_goal, t.goal, t.pivot, t.to_goal_gap, t.to_goal, t.to)) return false;

        // El giro es el producto vectorial por el coseno, y no por el angulo: con mas de 90 grados va para el otro lado, y con 90 justos no gira.
        if (!ask(13, fn::vec3_dot_00323DD0, t.back_dot, frame + t.from, frame + t.to)) return false;
        aligned = c.f[0];
        if (!ask(5, fn::vec3_cross_00323CF0, t.back_cross, frame + t.cross, frame + t.from, frame + t.to)) return false;
        copy_place(frame + t.cross, frame + t.axis);
        if (!ask(14, fn::vec4_scale_00323B10, t.back_scale, frame + t.scaled, frame + t.axis, Float{aligned})) return false;
        copy_place(frame + t.scaled, frame + t.angles);
        const std::uint64_t scale = first ? word(ld32(scale_from_stack)) : hip_scale;
        if (!ask(14, fn::vec4_mul_components_00323C90, t.back_limit, frame + t.limited, frame + t.angles, scale)) return false;
        copy_place(frame + t.limited, frame + t.angles);

        if (!ask(4, fn::mat4_set_identity_cached_00137DB0, t.back_identity, frame + t.rotation)) return false;
        if (!ask(3, fn::mat4_pre_multiply_by_built_00155710, t.back_build, frame + t.rotation, frame + t.angles)) return false;
        if (!ask(3, fn::mat4_copy_00137CA0, t.back_copy, frame + t.turn, c.r[v0].d[0])) return false;
        if (!mark_changed(2, t.back_mark, bone)) return false;
        if (!ask(4, fn::multiply_matrices_with_interrupts_off_001063A0, t.back_multiply, bone, bone, frame + t.turn)) return false;
        return ask(3, fn::object_apply_mat4_via_virtual_0013F7F0, t.back_apply, bone, 0);
    }
    // No llego: los deja como estaban, salvo que haya quedado cerca.
    bool settle() {
        copy_place(u32(ankle_place), frame + kLastPlace);
        store_gap(frame + kGoal, frame + kLastPlace, frame + kLastGap);
        result = kBent;
        if (!ask(23, fn::vec3_length_00323E30, 0x002B5664u, frame + kLastGap)) return false;
        cost(c, 6);
        if (!less(c, Float{c.f[0]}, kFarAway)) {
            if (!mark_changed(2, 0x002B5694u, hip)) return false;
            copy_matrix(g, frame + kHipBefore, u32(hip), {v0, v0, v0, v0});
            if (!mark_changed(10, 0x002B56BCu, knee)) return false;
            copy_matrix(g, frame + kKneeBefore, u32(knee), {v0, v0, v0, v0});
            result = kGaveUp;
            cost(c, 10);
            if (cut_point(c, 0x002B567Cu)) return false;
        }
        return mark_changed(2, 0x002B5684u, hip);
    }
    bool close(int cycles, std::uint64_t value) {
        c.r[v0].d[0] = value;
        c.f[20] = ld32(frame + kSavedF20);
        c.f[21] = ld32(frame + kSavedF21);
        cost(c, cycles);
        return kFrame.close(c);
    }
};

// fighter_solve_two_joint_ccd_ik_002B4DB0(a0 = intentos, a1 = cadera, a2 = rodilla, a3 = tobillo, t0 = punta del pie, t1 = adonde tiene que ir la punta, t2 = normal del piso, t3 = cuanto
// puede girar la cadera en cada eje, f12 = tolerancia; por la pila, lo mismo para la rodilla): dobla la pierna para que el pie quede apoyado. En cada intento gira la rodilla y despues la cadera
// hacia el objetivo (CCD). Contesta en cuantos intentos llego; -1 si no llego a la tolerancia pero quedo a menos de kFarAway; -2 si quedo mas lejos, y entonces la pierna vuelve a como estaba.
// La normal del piso no se usa. Los intentos y lo que contesta son de 16 bits.
// MOD-HOOK: cuando se da por vencida: kFarAway. Los intentos, la tolerancia y los limites los pone quien llama (FeetOnGround::bend_leg).
bool fighter_solve_two_joint_ccd_ik_002B4DB0(Cpu &c, std::uint32_t depth) {
    using Leg = LegSolver;
    const std::uint64_t bones[] = {c.r[a1].d[0], c.r[a2].d[0], c.r[a3].d[0], c.r[t0].d[0]}, goal = c.r[t1].d[0], hip_scale = c.r[t3].d[0], tries = c.r[a0].d[0];
    const Float tolerance = float_argument(c);
    Leg leg{{&c, depth}, Leg::kFrame.open(c)};
    st32(leg.frame + Leg::kSavedF21, c.f[21]);
    st32(leg.frame + Leg::kSavedF20, c.f[20]);
    leg.hip = bones[0];
    leg.knee = bones[1];
    leg.ankle = bones[2];
    leg.tip = bones[3];
    leg.wanted = goal;
    leg.hip_scale = hip_scale;
    leg.tries_argument = tries;
    leg.tolerance = tolerance.bits;
    if (!leg.prepare()) return true;
    if (leg.tries != 0u) {
        do {
            leg.copy_place(u32(leg.ankle_place), leg.frame + Leg::kNow);
            leg.store_gap(leg.frame + Leg::kGoal, leg.frame + Leg::kNow, leg.frame + Leg::kGap);
            if (!leg.ask(32, fn::vec3_length_00323E30, 0x002B4F84u, leg.frame + Leg::kGap)) return true;
            const bool reached = less_or_equal(c, Float{c.f[0]}, Float{leg.tolerance});
            cost(c, reached ? 6 : 7);
            if (reached) {
                if (!leg.mark_changed(2, 0x002B4FA8u, leg.hip)) return true;
                return leg.close(17, u64(i64(i16(leg.tried))));
            }
            if (!leg.turn(Leg::kKnee, leg.knee, leg.frame + Leg::kKneeScaleAt) || !leg.turn(Leg::kHip, leg.hip, 0u)) return true;
            leg.tried = (leg.tried + 1u) & 0xFFFFu;
            cost(c, 5);
            if (leg.tried < leg.tries && cut_point(c, 0x002B4F04u)) return true;
        } while (leg.tried < leg.tries);
        cost(c, 1);
    }
    if (!leg.settle()) return true;
    return leg.close(16, leg.result);
}

}  // namespace clean
