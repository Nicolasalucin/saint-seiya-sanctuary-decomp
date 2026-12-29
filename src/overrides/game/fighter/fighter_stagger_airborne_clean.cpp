// fighter: las reacciones al golpe que no pueden ser corrutinas, en C++ comun (etapa 4). Lo incluye overrides_clean.cpp,
// despues de fighter_clean.cpp. El resto del tambaleo y de salir despedido esta en fighter_stagger_airborne_tasks.cpp.
//
// Sus puntos de retorno no estan en config/overrides.txt: lo que sobrevive a una llamada va en los registros y la pila del original (ver "Funciones que
// llaman a otras sin ser corrutinas" en fighter_clean.cpp).
// Comprobacion: python tools/re/etapa4_check.py 299AA0 2989C0 298420 298C10

namespace clean {

// fighter_enter_stagger_0308_00299AA0(a0 = luchador, f12 = mezcla con el movimiento anterior): se desploma donde esta (accion 0x308), sin empuje. Si no
// tiene ningun pie en el suelo, sale despedido segun el ultimo golpe.
// MOD-HOOK: entrada al desplome: a quien le toca lo decide la tabla del golpe fuerte (kThrownReactions, fighter_contact_clean.cpp). Aca estan su movimiento
// MOD-HOOK: (kMotion), su voz (kVoice) y que la victima quede clavada: para que se deslice, no poner la velocidad en cero.
bool fighter_enter_stagger_0308_00299AA0(Cpu &c, std::uint32_t depth) {
    constexpr OriginalFrame kFrame{80u, 16u, 1u};
    constexpr std::uint32_t kStill = 48u;  // velocidad (0, 0, 0, 1) que se arma en la pila
    constexpr std::uint32_t kMotion = 1150u, kVoice = 25u;
    std::uint64_t &fighter = c.r[s0].d[0];
    std::uint32_t &blend = c.f[20];
    const auto field = [&](std::uint32_t offset) { return u32(fighter) + offset; };

    const std::uint64_t argument = c.r[a0].d[0];
    const std::uint32_t frame = kFrame.open(c);
    st32(frame, blend);
    fighter = argument;
    blend = float_argument(c).bits;

    const bool foot_a = ld8(field(luchador::apoyo_a_en_suelo)) != 0u;
    const bool standing = foot_a || ld8(field(luchador::apoyo_b_en_suelo)) != 0u;
    c.r[v0].d[0] = standing ? 1u : 0u;  // lo mira la traduccion despues del corte
    cost(c, foot_a ? 10 : standing ? 13 : 12);
    if (foot_a && cut_point(c, 0x00299AD8u)) return true;
    cost(c, 2);
    if (!standing) {
        cost(c, 2);
        if (!call_game(c, depth, fn::fighter_react_in_air_0029A920, 0x00299B9Cu, fighter)) return true;
        cost(c, 2);
        if (cut_point(c, 0x00299B84u)) return true;
    } else {
        cost(c, 7);
        if (!call_game(c, depth, fn::fighter_set_action_0029E440, 0x00299AFCu, fighter, estado_accion::golpeado, accion_luchador::desplome, 0)) return true;
        for (const std::uint32_t foot : {luchador::apoyo_a, luchador::apoyo_b, luchador::apoyo_a_marca, luchador::apoyo_b_marca}) st8(field(foot), 1u);
        cost(c, 5);
        const HeldObject held = held_object(c, u32(fighter));
        if (held.object != 0u) {
            if (!call_game(c, depth, fn::forward_field3392_slot68_001F9EA0, 0x00299B34u, held.object + kHeldObjectBody, fighter, held.id)) return true;
            forget_held_object(c, u32(fighter));
        }
        cost(c, 5);
        if (!call_game(c, depth, fn::fighter_play_motion_002A6AA0, 0x00299B50u, fighter, kMotion, 0, Float{blend})) return true;

        store_origin(frame + kStill);
        Guest{&c, depth}.copy128(frame + kStill, field(luchador::vel_x), v0);
        st32(field(luchador::vel_w), ld32(reg(c, gp) - gp_::velocidad_w_inicial_luchador));
        cost(c, 12);
        if (!call_game(c, depth, fn::fighter_play_voice_002A7080, 0x00299B80u, fighter, kVoice)) return true;
        st8(field(luchador::suavizar_orientacion), 0u);
        cost(c, 1);
    }
    st8(field(kByte16984), 0u);
    blend = ld32(frame);
    cost(c, 7);
    return kFrame.close(c);
}

// ---- La caida ----

struct AirborneFall {
    // Lugares del marco de pila: las matrices de los dos nodos del cuerpo.
    static constexpr OriginalFrame kFrame{192u, 16u, 2u};
    static constexpr std::uint32_t kSecondNode = 64u, kFirstNode = 128u;
    static constexpr std::uint32_t kMatrixY = 52u;  // la altura, en una matriz (Y crece hacia abajo)
    // Metodos de la tabla virtual que arman la matriz de un nodo: el de indice_nodo_contacto y el de la mitad +1772.
    static constexpr std::uint32_t kFirstNodeMethod = 60u, kSecondNodeMethod = 64u;
    // Alturas entre las que se busca el suelo: subiendo no se mira por debajo de los pies.
    static constexpr Float kSearchAbove{f32(-10.0f)}, kSearchBelow{f32(3.0f)}, kSearchMargin{f32(2.0f)};
    static constexpr Float kRadiusInAir{f32(5.0f)};  // kStageRadius

    Guest g;
    std::uint32_t frame;
    // Lo que sobrevive a las llamadas (y donde lo busca la traduccion).
    std::uint64_t &speed_address = g.c->r[s0].d[0];  // direccion de luchador::vel_y
    std::uint64_t &fighter = g.c->r[s1].d[0];
    std::uint32_t &lowest = g.c->f[20];  // primero, altura del nodo mas bajo respecto del luchador
    std::uint32_t &step = g.c->f[20];    // despues, tiempo del cuadro
    Cpu &c = *g.c;

    template <class... A> bool call_game(std::uint32_t target, std::uint32_t back, A... values) {
        return clean::call_game(c, g.depth, target, back, values...);
    }
    std::uint32_t field(std::uint32_t offset) const { return u32(fighter) + offset; }
    bool rising() {  // vel_y negativo
        const bool up = less(c, Float{ld32(u32(speed_address))}, kZero);
        leave_in_f0(c, kZero);
        cost(c, 6);
        return up;
    }

    // Los pasos. Cada uno devuelve false si hubo un corte: hay que salir sin tocar nada mas.

    // Altura de un nodo del cuerpo respecto del luchador.
    bool build_node(std::uint32_t method, std::uint32_t back, std::uint32_t matrix) {
        return call_game(ld32(ld32(field(luchador::tabla_virtual)) + method), back, matrix, fighter);
    }
    Float node_height(std::uint32_t matrix) {
        return g.sub(g.read_float(matrix + kMatrixY), g.read_float(ld32(field(luchador::puntero_nodo)) + kMatrixY));
    }
    // Cayendo, busca el suelo alrededor del nodo mas bajo del cuerpo y no de los pies: el luchador puede ir dado vuelta.
    bool search_ground_below() {
        st32(field(luchador::ajuste_limite_inferior), kSearchAbove.bits);
        st32(field(luchador::ajuste_limite_superior), kSearchBelow.bits);
        cost(c, 9);
        if (!build_node(kFirstNodeMethod, 0x00298AA4u, frame + kFirstNode)) return false;
        lowest = node_height(frame + kFirstNode).bits;
        cost(c, 10);
        if (!build_node(kSecondNodeMethod, 0x00298ACCu, frame + kSecondNode)) return false;
        leave_in_v1(c, word(frame + kSecondNode));
        const Float second = node_height(frame + kSecondNode);
        if (less_or_equal(c, Float{lowest}, second)) lowest = second.bits;
        const Float shift = g.sub(Float{lowest}, kSearchMargin);
        for (const std::uint32_t limit : {luchador::ajuste_limite_inferior, luchador::ajuste_limite_superior})
            g.write_float(field(limit), g.add(g.read_float(field(limit)), shift));
        cost(c, 19);
        return !cut_point(c, 0x00298A28u);
    }
    // Subiendo puede chocar contra una pared y pasar a la accion choca_pared.
    bool try_wall(bool &hit_wall) {
        const bool touching = ld8(field(luchador::choque_escenario)) != 0u;
        cost(c, 3);
        if (touching) {
            cost(c, 2);
            if (!call_game(fn::fighter_enter_airborne_wall_hit_0403_00298C10, 0x00298B34u, fighter)) return false;
            cost(c, 2);
            hit_wall = c.r[v0].d[0] != 0u;
        }
        return hit_wall || !cut_point(c, 0x00298A40u);
    }
    // Toca el suelo: se queda sin velocidad vertical y apoyado.
    bool land() {
        st32(u32(speed_address), 0u);
        cost(c, 3);
        if (!call_game(fn::fighter_snap_ground_update_matrices_002A3B70, 0x00298A70u, fighter)) return false;
        cost(c, 2);
        if (!call_game(fn::fighter_spawn_ground_impact_002A0FD0, 0x00298A78u, fighter)) return false;
        cost(c, 2);
        return true;
    }
    // vel_y += gravedad * tiempo del cuadro, frenado por los efectos 10, 11 y 15.
    bool apply_gravity() {
        static constexpr SlowStepReturns kSlow{0x00298B78u, 0x00298BDCu, 0x00298B8Cu, 0x00298B98u};
        step = ld32(field(luchador::dt));
        cost(c, 5);
        if (!slow_step(c, g.depth, u32(fighter), kSlow)) return false;
        const Float speed = g.mul_add(g.read_float(u32(speed_address)), g.read_float(dato::gravedad_de_caida), Float{step});
        leave_in_f0(c, speed);
        cost(c, 9);
        g.write_float(u32(speed_address), speed);
        return !cut_point(c, 0x00298B58u);
    }

    // Repone los registros y vuelve a quien llamo.
    bool finish(bool landed) {
        c.r[v0].d[0] = landed ? 1u : 0u;
        step = ld32(frame);
        cost(c, 6);
        return kFrame.close(c);
    }
};

// fighter_airborne_fall_002989C0(a0 = luchador): un cuadro en el aire, comun a todos los lanzamientos. Devuelve 1 si toco el suelo (quien llama elige el
// golpe contra el suelo o el rebote) y 0 si sigue en el aire o choco contra una pared.
// MOD-HOOK: gravedad: vel_y += dato::gravedad_de_caida (0,028) x dt, con vel_y positivo hacia abajo. Mas alta, los lanzamientos son mas cortos. Los efectos
// MOD-HOOK: 10, 11 y 15 la frenan: apply_gravity. La velocidad inicial la pone fighter_enter_airborne_00299340.
// MOD-HOOK: aterrizaje: land(). Que pasa despues lo decide quien llama (fighter_update_airborne_*): ahi va un rebote. Solo se aterriza bajando.
// MOD-HOOK: choque contra la pared: try_wall(). Solo se mira mientras sube.
bool fighter_airborne_fall_002989C0(Cpu &c, std::uint32_t depth) {
    const std::uint64_t argument = c.r[a0].d[0];
    const std::uint32_t frame = AirborneFall::kFrame.open(c);
    st32(frame, c.f[20]);
    AirborneFall fall{Guest{&c, depth}, frame};
    fall.fighter = argument;
    fall.speed_address = word(fall.field(luchador::vel_y));

    clear_requests(u32(argument));
    st8(fall.field(kByte16990), 0u);
    const bool going_up = less(c, Float{ld32(u32(fall.speed_address))}, kZero);
    st8(fall.field(luchador::detectar_suelo), going_up ? 0u : 1u);
    cost(c, going_up ? 23 : 22);
    if (going_up) {
        st32(fall.field(luchador::ajuste_limite_inferior), AirborneFall::kSearchAbove.bits);
        st32(fall.field(luchador::ajuste_limite_superior), 0u);
        cost(c, 3);
    } else if (!fall.search_ground_below()) {
        return true;
    }

    if (fall.rising()) {
        bool hit_wall = false;
        if (!fall.try_wall(hit_wall)) return true;
        if (hit_wall) {
            cost(c, 2);
            return fall.finish(false);
        }
    }
    if (!fall.rising()) {
        const bool grounded = ld8(fall.field(luchador::toca_suelo)) != 0u;
        cost(c, 3);
        if (grounded) {
            if (!fall.land()) return true;
            return fall.finish(true);
        }
    }

    st32(fall.field(kStageRadius), AirborneFall::kRadiusInAir.bits);
    const bool suspended = ld8(fall.field(luchador::movimiento_suspendido)) != 0u;
    cost(c, 5);
    if (!suspended && !fall.apply_gravity()) return true;
    st32(fall.field(kExtraFall), 0u);
    cost(c, 3);
    return fall.finish(false);
}

// ---- Entradas que no pueden ser corrutinas ----

// fighter_enter_airborne_040A_00298420(a0 = victima, a1 = atacante, f12 = dato que se guarda en +16976): la hace caer de un golpe suelto (0x40A), sin impulso
// y sin invulnerabilidad: la vuelve a dar cada cuadro fighter_update_airborne_040A_002981F0. La llama el objeto de escena effect_entry_update_apply_fighter_damage_00204F80.
// MOD-HOOK: entrada a 0x40A: para que el golpe suelto la despida, poner vel_x, vel_y y vel_z (negativo es subir) en lugar de la velocidad en cero.
bool fighter_enter_airborne_040A_00298420(Cpu &c, std::uint32_t depth) {
    constexpr OriginalFrame kFrame{96u, 16u, 2u};
    constexpr std::uint32_t kStill = 64u;  // velocidad (0, 0, 0, 1) que se arma en la pila
    constexpr std::uint32_t kMotion = 1061u;  // el de la bajada de 0x402
    constexpr std::uint32_t kThrower = 16980u, kThrowValue = 16976u;  // nadie los lee, que se sepa
    std::uint64_t &attacker = c.r[s0].d[0], &fighter = c.r[s1].d[0];
    std::uint32_t &value = c.f[20];
    const auto field = [&](std::uint32_t offset) { return u32(fighter) + offset; };

    const std::uint64_t victim_argument = c.r[a0].d[0], attacker_argument = c.r[a1].d[0];
    const std::uint32_t frame = kFrame.open(c);
    st32(frame, value);
    fighter = victim_argument;
    attacker = attacker_argument;
    value = float_argument(c).bits;

    store_origin(frame + kStill);
    Guest{&c, depth}.copy128(frame + kStill, field(luchador::vel_x), v0);
    st32(field(luchador::vel_w), ld32(reg(c, gp) - gp_::velocidad_w_inicial_luchador));
    st32(field(luchador::tiempo_invulnerable), 0u);
    cost(c, 24);
    if (!call_game(c, depth, fn::fighter_set_action_0029E440, 0x00298480u, fighter, estado_accion::lanzado, accion_luchador::lanzado_por_objeto, 0))
        return true;
    const HeldObject held = held_object(c, u32(fighter));
    if (held.object != 0u) {
        if (!call_game(c, depth, fn::forward_field3392_slot68_001F9EA0, 0x002984A4u, held.object + kHeldObjectBody, fighter, held.id)) return true;
        forget_held_object(c, u32(fighter));
    }
    cost(c, 5);
    if (!call_game(c, depth, fn::fighter_play_motion_002A6AA0, 0x002984C0u, fighter, kMotion, 0, kZero)) return true;

    st8(field(kMotionByte), 0u);
    st8(field(kByte1761), 1u);
    st8(field(luchador::suavizar_orientacion), 0u);
    st16(field(kHalf16964), 0u);
    st32(field(kThrower), u32(attacker));
    st32(field(kThrowValue), value);
    st8(field(luchador::puede_resucitar), 0u);
    st8(field(kByte16984), 0u);
    leave_in_v1(c, 1u);
    value = ld32(frame);
    cost(c, 15);
    return kFrame.close(c);
}

// El choque contra la pared: primero rompe las piezas del escenario que toco y despues lo pega a la pared, mirando hacia afuera.
struct WallHit {
    static constexpr OriginalFrame kFrame{432u, 16u, 5u};
    // Lugares del marco de pila: los vectores y matrices que arma el original.
    static constexpr std::uint32_t kRotation = 112u, kNodePosition = 176u, kStill = 192u, kUp = 208u, kNodePosition2 = 224u, kLookAt = 240u;
    static constexpr std::uint32_t kRotationCopy = 256u, kForward = 320u, kTurned = 336u, kSecondPoint = 352u, kFirstPoint = 368u, kWallNormal = 384u, kPush = 400u;
    // Campos sin nombre seguro.
    static constexpr std::uint32_t kIgnoreWall = 17124u;     // en 1, el choque de este cuadro no cuenta; nadie lo prende por su direccion
    static constexpr std::uint32_t kTouchedNormal = 17152u;  // Vec4: hacia donde mira la pared tocada
    static constexpr std::uint32_t kField28 = 28u;           // al lado de la escala de tiempo
    static constexpr std::uint32_t kNoPiece = 255u;
    static constexpr std::uint32_t kPosition = 48u, kPositionY = 52u;  // la posicion, en la matriz de un nodo
    static constexpr std::uint32_t kBreakSound = 38u, kMotion = 1100u, kVoice = 24u;
    static constexpr Float kRadiusOnWall{f32(0.2f)};

    Guest g;
    std::uint32_t frame;
    // Lo que sobrevive a las llamadas (y donde lo busca la traduccion).
    std::uint64_t &fighter = g.c->r[s0].d[0];
    std::uint64_t &second_piece = g.c->r[s1].d[0];   // en la primera mitad
    std::uint64_t &node_position = g.c->r[s1].d[0];  // despues, direccion de la posicion de su nodo
    std::uint64_t &node = g.c->r[s1].d[0];           // y al final, el nodo
    std::uint64_t &first_piece = g.c->r[s2].d[0];
    std::uint64_t &stage = g.c->r[s3].d[0];
    std::uint64_t &something_broke = g.c->r[s4].d[0];
    std::uint32_t &distance = g.c->f[20];  // cuanto falta para que quede pegado a la pared
    Cpu &c = *g.c;

    template <class... A> bool call_game(std::uint32_t target, std::uint32_t back, A... values) {
        return clean::call_game(c, g.depth, target, back, values...);
    }
    std::uint32_t field(std::uint32_t offset) const { return u32(fighter) + offset; }
    std::uint32_t node_field(std::uint32_t offset) const { return ld32(field(luchador::puntero_nodo)) + offset; }

    // Los pasos. Cada uno devuelve false si hubo un corte: hay que salir sin tocar nada mas.

    // Que piezas del escenario toco: `any` si alguna (tambien en v0).
    bool find_pieces(bool &any) {
        const std::uint32_t first = ld8(field(luchador::estado + estado_luchador::indice_choque_primero));
        const std::uint32_t second = ld8(field(luchador::estado + estado_luchador::indice_choque_segundo));
        any = first != kNoPiece || second != kNoPiece;
        c.r[v0].d[0] = any ? 1u : 0u;  // lo mira la traduccion despues del corte
        if (first != kNoPiece) {
            cost(c, 6);
            if (cut_point(c, 0x00298C80u)) return false;
        } else {
            cost(c, second != kNoPiece ? 9 : 8);
        }
        cost(c, 2);
        if (!any) return true;
        first_piece = first;
        second_piece = second;
        something_broke = 0u;
        cost(c, 5);
        return true;
    }
    bool try_break(std::uint64_t piece, std::uint32_t point, std::uint32_t back, std::uint32_t resume) {
        g.copy128(node_field(kPosition), frame + point, v0);
        if (!call_game(fn::object_try_activate_entry_002AECB0, back, stage, piece, frame + point)) return false;
        cost(c, 2);
        if (c.r[v0].d[0] != 0u) {
            cost(c, 2);
            something_broke = 1u;
        }
        return !cut_point(c, resume);
    }
    bool break_pieces() {
        if (first_piece != kNoPiece) {
            cost(c, 12);
            if (!try_break(first_piece, kFirstPoint, 0x00298F80u, 0x00298C9Cu)) return false;
        }
        cost(c, 4);
        if (second_piece != kNoPiece) {
            cost(c, 11);
            if (!try_break(second_piece, kSecondPoint, 0x00298FBCu, 0x00298CACu)) return false;
        }
        cost(c, 2);
        if (something_broke != 0u) {
            cost(c, 4);
            if (!call_game(fn::fighter_play_common_sound_002A74B0, 0x00298FDCu, fighter, kBreakSound, 1)) return false;
            cost(c, 2);
            c.r[v0].d[0] = kNoPiece;  // lo mira la traduccion despues del corte
            if (cut_point(c, 0x00298CB8u)) return false;
        } else {
            cost(c, 1);
        }
        cost(c, 2);
        return true;
    }

    // Accion, movimiento y voz. Suelta lo que tiene en la mano sin held_object: aca el juego puede cambiar de hilo entre mirar el id y mirar el objeto.
    bool start_action() {
        cost(c, 7);
        if (!call_game(fn::fighter_set_action_0029E440, 0x00299008u, fighter, estado_accion::lanzado, accion_luchador::choca_pared, 0)) return false;
        const std::uint32_t held_id = ld16(field(luchador::id_objeto_adjunto));
        c.r[a2].d[0] = held_id;  // lo usa la traduccion despues del corte
        cost(c, 3);
        if (held_id == 0u) {
            if (cut_point(c, 0x00298CFCu)) return false;
        } else {
            const std::uint32_t held = ld32(field(luchador::objeto_adjunto));
            li(c, v0, held);
            cost(c, 2);
            if (cut_point(c, 0x00298CE0u)) return false;
            cost(c, 2);
            if (held != 0u) {
                cost(c, 3);
                if (!call_game(fn::forward_field3392_slot68_001F9EA0, 0x00298CF4u, held + kHeldObjectBody, fighter, held_id)) return false;
                forget_held_object(c, u32(fighter));
            }
        }
        cost(c, 5);
        if (!call_game(fn::fighter_play_motion_002A6AA0, 0x00298D10u, fighter, kMotion, 0, kZero)) return false;
        cost(c, 3);
        return call_game(fn::fighter_play_voice_002A7080, 0x00298D1Cu, fighter, kVoice);
    }
    // Queda quieto, con unos cuadros de proteccion, y tiembla la camara.
    bool stop_and_shake() {
        st8(field(kMotionByte), 1u);
        st8(field(kByte1761), 1u);
        reset_time_scale(u32(fighter));
        st32(field(kField28), f32(14.0f));
        store_origin(frame + kStill);
        g.copy128(frame + kStill, field(luchador::vel_x), v0);
        st32(field(luchador::vel_w), ld32(reg(c, gp) - gp_::velocidad_w_inicial_luchador));
        cost(c, 25);
        if (!call_game(fn::fight_camera_shake_00288D30, 0x00298D80u, current_combat(c) + combate::camara_pelea, g.read_float(dato::temblor_choque_pared),
                       g.read_float(dato::temblor_choque_pared + 8u)))
            return false;
        cost(c, 7);
        if (extend_invulnerable(g, u32(fighter), g.read_float(dato::lanzado_tiempo_invulnerable)) && cut_point(c, 0x00298DB0u)) return false;
        st16(field(kHalf16964), 0u);
        return true;
    }
    // Lo corre hacia adelante lo que le faltaba para tocarla.
    bool push_to_wall() {
        distance = g.sub(g.read_float(field(kStageRadius)), kRadiusOnWall).bits;
        const std::uint32_t body = node_field(0u);
        node_position = word(body + kPosition);
        cost(c, 10);
        if (!copy_node_rotation(c, g.depth, body, frame, kRotation, kRotationCopy, {0x00298DD8u, 0x00298DE0u, 0x00298DE8u, 0x00298DF4u})) return false;
        store_origin(frame + kForward);
        g.write_float(frame + kForward + 8u, negated(Float{distance}));
        cost(c, 10);
        if (!call_game(fn::vec4_transform_mat4_003239D0, 0x00298E1Cu, frame + kTurned, frame + kForward, frame + kRotationCopy)) return false;
        g.copy128(frame + kTurned, frame + kPush, v0);
        move_by(c, u32(node_position), frame + kPush);
        return true;
    }
    // Lo gira de espaldas a la pared: mira hacia donde mira ella, sin inclinarse (la altura de la direccion sale de los datos, y es 0).
    bool face_away() {
        node = word(node_field(0u));
        g.copy128(field(kTouchedNormal), frame + kWallNormal, v0);
        st32(frame + kWallNormal + 4u, ld32(reg(c, gp) - 30456u));
        cost(c, 31);
        if (!call_game(fn::vec3_normalize_00323F00, 0x00298E98u, frame + kWallNormal)) return false;

        store_origin(frame + kUp);
        g.write_float(frame + kUp + 4u, negated(kOne));  // Y crece hacia abajo
        g.copy128(u32(node) + kPosition, frame + kNodePosition2, v0);
        store_origin(frame + kLookAt);
        for (const std::uint32_t axis : {0u, 4u, 8u})
            g.write_float(frame + kLookAt + axis, g.add(g.read_float(frame + kNodePosition2 + axis), g.read_float(frame + kWallNormal + axis)));
        g.copy128(u32(node) + kPosition, frame + kNodePosition, v0);
        cost(c, 36);
        return call_game(fn::math_matrix_build_look_direction_basis_00145610, 0x00298F28u, node, frame + kNodePosition, frame + kLookAt, frame + kUp);
    }

    // Repone los registros y vuelve a quien llamo.
    bool finish(bool hit) {
        c.r[v0].d[0] = hit ? 1u : 0u;
        distance = ld32(frame);
        cost(c, 9);
        return kFrame.close(c);
    }
};

// fighter_enter_airborne_wall_hit_0403_00298C10(a0 = luchador): choca contra la pared (accion 0x403) y devuelve 1. Devuelve 0, y no entra, si el choque no
// cuenta (kIgnoreWall) o si lo unico que toco es la segunda pieza del escenario: la rompe y sigue volando. Si no toco ninguna pared (la llaman tambien los
// codigos de golpe) entra igual, donde este.
// MOD-HOOK: choque contra la pared: no quita vida. Un danio va en WallHit::stop_and_shake, llamando a change_life_method con f12 negativo. La proteccion es
// MOD-HOOK: dato::lanzado_tiempo_invulnerable (3 cuadros) y cuanto queda pegado, kStuck en fighter_update_airborne_wall_hit_0403_00298670.
// MOD-HOOK: rotura del escenario: WallHit::break_pieces rompe las piezas tocadas; el sonido es kBreakSound.
bool fighter_enter_airborne_wall_hit_0403_00298C10(Cpu &c, std::uint32_t depth) {
    const std::uint64_t argument = c.r[a0].d[0];
    const std::uint32_t frame = WallHit::kFrame.open(c);
    st32(frame, c.f[20]);
    WallHit hit{Guest{&c, depth}, frame};
    hit.fighter = argument;

    cost(c, 11);
    if (ld8(hit.field(luchador::choque_escenario)) != 0u) {
        const bool ignored = ld8(hit.field(WallHit::kIgnoreWall)) != 0u;
        cost(c, 3);
        if (ignored) {
            cost(c, 2);
            return hit.finish(false);
        }
        hit.stage = word(ld32(current_combat(c) + combate::escenario));
        cost(c, 4);
        bool any = false;
        if (hit.stage != 0u && !hit.find_pieces(any)) return true;
        if (any) {
            if (!hit.break_pieces()) return true;
            if (hit.first_piece == WallHit::kNoPiece) {
                cost(c, 2);
                return hit.finish(false);
            }
            reset_time_scale(u32(hit.fighter));
            st32(hit.field(WallHit::kField28), f32(5.0f));
            cost(c, 8);
        }
    }

    if (!hit.start_action() || !hit.stop_and_shake() || !hit.push_to_wall() || !hit.face_away()) return true;
    st32(hit.field(kStageRadius), WallHit::kRadiusOnWall.bits);
    leave_in_v1(c, WallHit::kRadiusOnWall.bits);
    st8(hit.field(kByte16984), 0u);
    cost(c, 6);
    return hit.finish(true);
}

}  // namespace clean
