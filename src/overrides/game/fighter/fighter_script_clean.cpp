// fighter: las entradas que pide un guion (acciones 0xD00 a 0xD03), seguir una curva (0xC00), el aura del cosmo (0x900) y resucitar (0x901), en C++ comun (etapa 4,
// juego original). Lo incluye overrides_clean.cpp, despues de fighter_clean.cpp.
//
// Los guiones de la historia mueven al luchador sin el control: cada orden entra por aca y despues la sigue, cuadro por cuadro, su fighter_update_*.
// Sus puntos de retorno no estan en config/overrides.txt: lo que sobrevive a una llamada va en los registros y la pila del original (ver "Funciones que
// llaman a otras sin ser corrutinas" en fighter_clean.cpp).
// Comprobacion: python tools/re/etapa4_check.py 293A10 293980 293830 2931D0 293CD0 295120 294800 2941E0 2A4E20

namespace clean {

// ---- Las ordenes de un guion ----

// Las dos que solo cambian de accion y de movimiento, y se quedan en el lugar.
struct ScriptedPose {
    std::uint32_t state, action, motion, option;  // `option`: tercer argumento de fighter_play_motion_002A6AA0
    std::uint32_t back_action, back_motion;     // puntos de retorno del original
};
bool enter_scripted_pose(Cpu &c, std::uint32_t depth, const ScriptedPose &pose) {
    static constexpr OriginalFrame kFrame{64u, 0u, 1u};
    constexpr std::uint32_t kStill = 32u;  // en la pila
    std::uint64_t &fighter = c.r[s0].d[0];

    const std::uint64_t fighter_argument = c.r[a0].d[0];
    const std::uint32_t frame = kFrame.open(c);
    fighter = fighter_argument;
    reset_time_scale(u32(fighter));
    cost(c, 15);
    if (!call_game(c, depth, fn::fighter_set_action_0029E440, pose.back_action, fighter, pose.state, pose.action, 0)) return true;
    cost(c, 5);
    if (!call_game(c, depth, fn::fighter_play_motion_002A6AA0, pose.back_motion, fighter, pose.motion, pose.option, kZero)) return true;
    stand_still(c, u32(fighter), frame + kStill);
    cost(c, 13);
    return kFrame.close(c);
}

// fighter_enter_scripted_0D00_00293A10(a0 = luchador): un guion lo deja en la pose de aterrizar (accion 0xD00, movimiento 180).
// MOD-HOOK: poses de un guion: el movimiento de cada una es el tercer dato de su ScriptedPose.
bool fighter_enter_scripted_0D00_00293A10(Cpu &c, std::uint32_t depth) {
    static constexpr ScriptedPose kLanded{estado_accion::desplazamiento, accion_luchador::guion_orden_2, 180u, 0u, 0x00293A4Cu, 0x00293A60u};
    return enter_scripted_pose(c, depth, kLanded);
}

// fighter_enter_scripted_fall_0D01_00293980(a0 = luchador): un guion lo deja caer hasta el suelo (accion 0xD01, movimiento 170). La sigue
// fighter_update_scripted_fall_0D01_002938F0 (fighter_movement_tasks.cpp).
bool fighter_enter_scripted_fall_0D01_00293980(Cpu &c, std::uint32_t depth) {
    static constexpr ScriptedPose kFalling{estado_accion::aparte, accion_luchador::guion_orden_3, 170u, 1u, 0x002939BCu, 0x002939D0u};
    return enter_scripted_pose(c, depth, kFalling);
}

// fighter_enter_scripted_0D02_00293830(a0 = luchador, f12 = velocidad de avance, f13 = velocidad vertical, f14 = aceleracion vertical): un guion lo hace saltar
// (accion 0xD02, movimiento 2000). El empuje lo da fighter_move_by_status_speed_scale_002936B0.
// MOD-HOOK: salto de un guion: las tres velocidades las trae el guion y quedan en luchador::velocidad_avance_guion, velocidad_vertical_guion y
// MOD-HOOK: aceleracion_vertical_guion; escalarlas aca cambia todos esos saltos.
bool fighter_enter_scripted_0D02_00293830(Cpu &c, std::uint32_t depth) {
    static constexpr OriginalFrame kFrame{80u, 16u, 1u};
    constexpr std::uint32_t kStill = 48u;  // en la pila; f20, f21 y f22 van al principio
    constexpr std::uint32_t kMotionJump = 2000u;
    std::uint64_t &fighter = c.r[s0].d[0];
    std::uint32_t &acceleration = c.f[20], &vertical = c.f[21], &forward = c.f[22];

    const std::uint64_t fighter_argument = c.r[a0].d[0];
    const std::uint32_t frame = kFrame.open(c);
    for (const std::uint32_t kept : {0u, 1u, 2u}) st32(frame + 4u * kept, c.f[20u + kept]);
    fighter = fighter_argument;
    forward = c.f[12];
    vertical = c.f[13];
    acceleration = c.f[14];
    reset_time_scale(u32(fighter));
    cost(c, 21);
    if (!call_game(c, depth, fn::fighter_set_action_0029E440, 0x00293884u, fighter, estado_accion::aparte, accion_luchador::guion_orden_4, 0)) return true;
    cost(c, 5);
    if (!call_game(c, depth, fn::fighter_play_motion_002A6AA0, 0x00293898u, fighter, kMotionJump, 0, kZero)) return true;
    stand_still(c, u32(fighter), frame + kStill);
    st32(u32(fighter) + luchador::velocidad_avance_guion, forward);
    st32(u32(fighter) + luchador::velocidad_vertical_guion, vertical);
    st32(u32(fighter) + luchador::aceleracion_vertical_guion, acceleration);
    st16(u32(fighter) + luchador::estado + estado_luchador::paso_escena_guion, fase_salto_guion::inicia_salto);
    st16(u32(fighter) + kHalf16964, 0u);
    for (const std::uint32_t kept : {0u, 1u, 2u}) c.f[20u + kept] = ld32(frame + 4u * kept);
    cost(c, 21);
    return kFrame.close(c);
}

// fighter_enter_scripted_0D03_002931D0(a0 = luchador, a1 = lugar, un vector de 4 decimales): un guion lo manda corriendo hasta un lugar (accion 0xD03, movimiento 90,
// el de correr libre). Lo pone mirando hacia ahi, atraviesa el escenario y no conserva ninguna inclinacion. Llega cuando la distancia deja de bajar
// (fighter_update_scripted_0D03_00292FF0): por eso la previa empieza en el mayor decimal que existe.
// Usa los mismos tres campos que el salto (0xD02), pero aca son las coordenadas x, y, z del lugar y no velocidades.
// MOD-HOOK: a donde corre en una escena: el vector de a1. Que no atraviese paredes: quitar la escritura de luchador::bandera_choque_escenario_activo.
bool fighter_enter_scripted_0D03_002931D0(Cpu &c, std::uint32_t depth) {
    static constexpr OriginalFrame kFrame{272u, 64u, 2u};
    // En la pila.
    constexpr std::uint32_t kPose = 112u, kTarget = 176u, kEye = 192u, kPosition = 208u, kStill = 224u, kUp = 240u;
    constexpr std::uint32_t kMotionFreeRun = 90u;
    constexpr Float kFarthest{0x7F7FFFFFu}, kUpwards{f32(-1.0f)};  // la altura crece hacia abajo
    constexpr std::uint32_t kPlaceX = luchador::velocidad_avance_guion, kPlaceZ = luchador::aceleracion_vertical_guion;
    Guest g{&c, depth};
    std::uint64_t &fighter = c.r[s0].d[0];
    std::uint64_t &place = c.r[s1].d[0], &node = c.r[s1].d[0];  // primero el lugar; despues, el nodo del luchador
    const auto field = [&](std::uint32_t offset) { return u32(fighter) + offset; };

    const std::uint64_t fighter_argument = c.r[a0].d[0], place_argument = c.r[a1].d[0];
    const std::uint32_t frame = kFrame.open(c);
    fighter = fighter_argument;
    place = place_argument;
    reset_time_scale(u32(fighter));
    cost(c, 17);
    if (!call_game(c, depth, fn::fighter_set_action_0029E440, 0x00293214u, fighter, estado_accion::aparte, accion_luchador::guion_orden_1, 0)) return true;
    cost(c, 5);
    if (!call_game(c, depth, fn::fighter_play_motion_002A6AA0, 0x00293228u, fighter, kMotionFreeRun, 1, kZero)) return true;

    stand_still(c, u32(fighter), frame + kStill);
    st8(field(luchador::bandera_choque_escenario_activo), 0u);
    g.copy128(place, field(kPlaceX), v1);
    st32(field(luchador::distancia_previa_guion), kFarthest.bits);

    // Mira hacia el lugar sin inclinarse: los dos puntos van a la misma altura, y despues repone la del luchador.
    const auto store_flat = [&](std::uint32_t at, Float x, Float z) {
        g.write_float(at, x);
        g.write_float(at + 4u, kZero);
        g.write_float(at + 8u, z);
        g.write_float(at + 12u, kOne);
    };
    store_origin(frame + kUp);
    g.write_float(frame + kUp + 4u, kUpwards);
    node = word(ld32(field(luchador::puntero_nodo)));
    g.copy128(node + matriz_de_nodo::traslacion, frame + kPosition, v0);
    store_flat(frame + kTarget, g.read_float(field(kPlaceX)), g.read_float(field(kPlaceZ)));
    store_flat(frame + kEye, g.read_float(frame + kPosition), g.read_float(frame + kPosition + 8u));
    cost(c, 44);
    if (!call_game(c, depth, fn::math_matrix_build_look_direction_basis_00145610, 0x002932D8u, node, frame + kEye, frame + kTarget, frame + kUp)) return true;
    st32(u32(node) + matriz_de_nodo::traslacion_y, ld32(frame + kPosition + 4u));
    cost(c, 4);
    if (!refresh_model(c, depth, fighter, frame, kPose, 0x002932E8u)) return true;
    cost(c, 6);
    return kFrame.close(c);
}

// ---- Seguir una curva ----

// fighter_enter_follow_curve_0C00_00293CD0(a0 = luchador, a1 = curva, a2 = un byte que se guarda en +17040): entra a una escena corriendo por una curva (accion 0xC00).
// Lo pone al principio de la curva, y atraviesa el escenario.
// MOD-HOOK: entrada por una curva: la curva es a1 y el movimiento, kMotionFreeRun. Cuanto falta: longitud_curva y distancia_recorrida_curva (estado_luchador).
bool fighter_enter_follow_curve_0C00_00293CD0(Cpu &c, std::uint32_t depth) {
    static constexpr OriginalFrame kFrame{112u, 0u, 2u};
    constexpr std::uint32_t kStill = 48u, kStart = 80u;  // en la pila
    constexpr std::uint32_t kByte17040 = 17040u;         // nadie de las funciones del luchador lo lee
    constexpr std::uint32_t kMotionFreeRun = 90u;
    Guest g{&c, depth};
    std::uint64_t &fighter = c.r[s1].d[0], &curve = c.r[s0].d[0];
    const auto field = [&](std::uint32_t offset) { return u32(fighter) + offset; };
    const auto position = [&] { return ld32(field(luchador::puntero_nodo)) + matriz_de_nodo::traslacion; };

    const std::uint64_t fighter_argument = c.r[a0].d[0], curve_argument = c.r[a1].d[0];
    const std::uint32_t frame = kFrame.open(c);
    fighter = fighter_argument;
    curve = curve_argument;
    st8(field(kByte17040), u8(c.r[a2].w[0]));
    reset_time_scale(u32(fighter));
    cost(c, 18);
    if (!call_game(c, depth, fn::fighter_set_action_0029E440, 0x00293D18u, fighter, estado_accion::desplazamiento, accion_luchador::sigue_curva, 0)) return true;
    cost(c, 5);
    if (!call_game(c, depth, fn::fighter_play_motion_002A6AA0, 0x00293D2Cu, fighter, kMotionFreeRun, 1, kZero)) return true;
    stand_still(c, u32(fighter), frame + kStill);
    st8(field(luchador::bandera_choque_escenario_activo), 0u);
    st32(field(luchador::curva_seguida), u32(curve));
    cost(c, 13);
    if (!call_game(c, depth, fn::math_curve_measure_segment_lengths_00147890, 0x00293D60u, ld32(field(luchador::curva_seguida)))) return true;
    st32(field(luchador::estado + estado_luchador::longitud_curva), c.f[0]);
    cost(c, 4);
    if (!call_game(c, depth, fn::math_curve_init_point_and_vec4_00147860, 0x00293D70u, frame + kStart, ld32(field(luchador::curva_seguida)))) return true;
    g.copy128(frame + kStart, position(), v1);
    cost(c, 5);
    if (!call_game(c, depth, fn::fighter_snap_ground_update_matrices_002A3B70, 0x00293D84u, fighter)) return true;
    st32(field(luchador::estado + estado_luchador::distancia_recorrida_curva), 0u);
    g.copy128(position(), field(luchador::estado + estado_luchador::posicion_previa_curva_x), v1);
    cost(c, 9);
    return kFrame.close(c);
}

// ---- El aura del cosmo ----

// fighter_enter_aura_0900_00295120(a0 = luchador): se planta a juntar cosmo (accion 0x900): suelta el aura en el suelo, bajo sus pies, y otros dos efectos. Si ya
// esta en el aura, solo vuelve su tiempo a la escala normal. luchador::puede_resucitar queda en 0 hasta la accion siguiente.
// MOD-HOOK: empezar a juntar cosmo: movimiento kMotionAura con kBlend cuadros de mezcla. Tamanio del aura del suelo: kAuraWidth. Cuanto cosmo da no se decide aca.
bool fighter_enter_aura_0900_00295120(Cpu &c, std::uint32_t depth) {
    static constexpr OriginalFrame kFrame{336u, 0u, 2u};
    constexpr std::uint32_t kScaling = 48u, kPlaced = 112u, kScale = 176u, kScalingCopy = 192u, kEffectMatrix = 256u;  // en la pila
    constexpr std::uint32_t kMotionAura = 120u, kGroundAura = 17u, kFirstEffect = 19u, kSecondEffect = 47u;
    constexpr Float kBlend{f32(10.0f)}, kAuraWidth{f32(1.8f)};
    Guest g{&c, depth};
    std::uint64_t &fighter = c.r[s0].d[0], &node = c.r[s1].d[0];
    const auto field = [&](std::uint32_t offset) { return u32(fighter) + offset; };
    const auto call_here = [&](std::uint32_t target, std::uint32_t back, auto... values) { return call_game(c, depth, target, back, values...); };

    const std::uint64_t fighter_argument = c.r[a0].d[0];
    const std::uint32_t frame = kFrame.open(c);
    fighter = fighter_argument;
    reset_time_scale(u32(fighter));
    const std::uint32_t action = ld16(field(luchador::accion));
    const bool in_aura = action == ld16(reg(c, gp) - gp_::valor_accion_aura_cosmo);
    leave_in_v1(c, action);
    cost(c, 13);
    if (!in_aura) {
        cost(c, 6);
        if (!call_here(fn::fighter_set_action_0029E440, 0x00295174u, fighter, estado_accion::neutral, accion_luchador::aura_cosmo, 0)) return true;
        cost(c, 6);
        if (!call_here(fn::fighter_play_motion_002A6AA0, 0x0029518Cu, fighter, kMotionAura, 1, kBlend)) return true;
        st8(field(kMotionByte), 0u);
        st8(field(luchador::puede_resucitar), 0u);
        st16(field(luchador::golpes_seguidos), 0u);
        plant_feet(u32(fighter));

        // El aura del suelo: donde esta el luchador, mas ancha que el.
        node = word(ld32(field(luchador::puntero_nodo)));
        const Float scale[] = {kAuraWidth, kOne, kAuraWidth, kOne};
        for (std::uint32_t i = 0u; i < 4u; ++i) g.write_float(frame + kScale + 4u * i, scale[i]);
        cost(c, 18);
        if (!call_here(fn::mat4_set_identity_cached_00137DB0, 0x002951D4u, frame + kScaling)) return true;
        cost(c, 3);
        if (!call_here(fn::matrix_apply_scale_from_vector_0019EEF0, 0x002951E0u, frame + kScaling, frame + kScale)) return true;
        cost(c, 3);
        if (!call_here(fn::mat4_copy_00137CA0, 0x002951ECu, frame + kScalingCopy, c.r[v0].d[0])) return true;
        cost(c, 4);
        if (!call_here(fn::mat4_multiply_00322740, 0x002951FCu, frame + kPlaced, frame + kScalingCopy, node)) return true;
        cost(c, 2);
        if (!call_here(fn::mat4_set_identity_00322CE0, 0x00295204u, frame + kEffectMatrix)) return true;
        copy_matrix(g, frame + kPlaced, frame + kEffectMatrix, {t1, t0, v1, v0});
        cost(c, 14);
        if (!call_here(fn::fighter_spawn_effect_at_matrix_002A1750, 0x0029523Cu, fighter, frame + kEffectMatrix, kGroundAura, 0)) return true;

        cost(c, 3);
        if (!call_here(fn::fighter_start_voice_002A6F40, 0x00295248u, fighter, kFirstEffect)) return true;
        cost(c, 3);
        if (!call_here(fn::fighter_start_common_sound_002A73E0, 0x00295254u, fighter, kSecondEffect)) return true;
        cost(c, 2);
        if (cut_point(c, 0x00295154u)) return true;
    }
    cost(c, 6);
    return kFrame.close(c);
}

// Un entero de 16 bits de los datos, como decimal.
Float data_u16(std::uint32_t address) { return Guest::from_int(ld16(address)); }

// Un cuadro de juntar cosmo, en pasos. Cada paso devuelve false si hubo un corte: hay que salir sin tocar nada mas. Los puntos de retorno son los del original.
struct AuraUpdate {
    static constexpr std::uint32_t kSaved20 = 0u, kSaved21 = 4u;  // en la pila, como todo lo que sigue
    static constexpr std::uint32_t kTurn = 80u, kGlowTurn = 144u, kSource = 208u, kPlace = 224u, kSparkMatrix = 240u, kGlowPlace = 304u, kGlowMatrix = 320u, kColor = 384u, kFlag = 415u;
    static constexpr std::uint32_t kGlow = 27u, kSpark = 28u;                                                 // los dos efectos que suelta de a uno
    static constexpr std::uint32_t kCreateMethod = 128u, kView = 120u;                                        // de quien los crea, y lo que recibe del combate
    static constexpr std::uint32_t kEffectTable = 144u, kPlaceMethod = 100u, kSetMethod = 88u, kColorSlot = 3u, kFlagSlot = 1000u;
    static constexpr std::uint32_t kVariant = 1084u;  // del luchador: un traje o una version del personaje

    Guest g;
    std::uint32_t frame;
    Cpu &c = *g.c;
    // Lo que sobrevive a una llamada, donde lo busca la traduccion.
    std::uint64_t &effect = c.r[s0].d[0], &left = c.r[s1].d[0], &fighter = c.r[s2].d[0];
    std::uint32_t &step = c.f[20], &scale = c.f[21];

    template <class... A> bool call_game(std::uint32_t target, std::uint32_t back, A... values) { return clean::call_game(c, g.depth, target, back, values...); }
    std::uint32_t field(std::uint32_t offset) const { return u32(fighter) + offset; }
    std::uint64_t answer() const { return c.r[v0].d[0]; }
    bool idle(std::uint32_t back, Float blend) { return call_game(fn::fighter_enter_idle_0100_0029DE50, back, fighter, 0, blend); }

    // Se acabo el tiempo de la ronda? Entonces deja de juntar cosmo (`left` en 1).
    bool check_clock() {
        constexpr Float kBlend{f32(3.0f)};
        reset_time_scale(u32(fighter));
        left = 0u;
        std::uint64_t &time_up = c.r[s0].d[0];
        time_up = 0u;
        const std::uint32_t screen = ld32(current_combat(c) + combate::hud);
        cost(c, 10);
        if (screen != 0u) {
            const std::uint32_t clock = ld32(screen + hud::reloj);
            cost(c, 3);
            if (clock != 0u) {
                cost(c, 2);
                if (!call_game(fn::hud_clock_expired_001C6D00, 0x00294AB8u, clock)) return false;
                time_up = answer() != 0u ? 1u : 0u;
                cost(c, time_up != 0u ? 3 : 2);
            }
        }
        cost(c, 2);
        if (time_up != 0u) {
            cost(c, 5);
            if (!idle(0x00294B08u, kBlend)) return false;
            left = 1u;
            cost(c, 2);
            if (cut_point(c, 0x00294ACCu)) return false;
        }
        cost(c, 2);
        return true;
    }

    // El mando vibra y siguen los dos efectos que empezaron con el aura.
    bool keep_effects() {
        constexpr std::uint32_t kVibrateMethod = 220u, kFirstEffect = 19u, kSecondEffect = 47u;
        const std::uint32_t control = ld32(field(luchador::control));
        cost(c, 3);
        if (control != 0u) {
            const std::uint32_t vibrate = ld32(ld32(control + control_peleador::tabla_virtual) + kVibrateMethod);
            cost(c, 12);
            if (!call_game(vibrate, 0x00294B78u, control, ld8(dato::vibracion_aura_cosmo), data_u16(dato::vibracion_aura_cosmo + 2u))) return false;
            cost(c, 2);
        } else {
            cost(c, 1);
        }
        cost(c, 2);
        if (!call_game(fn::fighter_tick_effect_status_scaled_dt_002A6E50, 0x00295038u, fighter, kFirstEffect)) return false;
        cost(c, 3);
        return call_game(fn::fighter_keep_common_sound_002A72F0, 0x00295044u, fighter, kSecondEffect);
    }

    // El cosmo que gana en este cuadro. Con poca vida gana mas: la parte de vida que le queda, entre un piso y un techo, se resta de 1.
    bool gain_cosmo() {
        constexpr Float kFull{f32(200.0f)};
        const std::uint32_t status = field(luchador::estado);
        cost(c, 2);
        if (!call_game(fn::get_float_96_or_default_200_002B4550, 0x00294B88u, status)) return false;
        const bool room = less(c, Float{c.f[0]}, kFull);
        cost(c, room ? 10 : 9);
        if (!room) return true;

        step = ld32(field(luchador::dt));
        cost(c, 4);
        if (!slow_step(c, g.depth, u32(fighter), {0x00294BC0u, 0x00295068u, 0x00294BD4u, 0x00294BE0u})) return false;
        cost(c, 2);
        if (!call_game(fn::fighter_status_hp_fraction_002B4740, 0x00294BFCu, status)) return false;
        const Float life{c.f[0]}, most = g.read_float(dato::aura_vida_techo), least = g.read_float(dato::aura_vida_piso);
        const bool over = !less_or_equal(c, life, most);
        const Float capped = over ? most : life;
        const bool under = less(c, capped, least);
        scale = (under ? least : capped).bits;
        cost(c, 19 + (over ? 1 : 0) + (under ? 1 : 0));
        if (!call_game(fn::libm_fabsf_0011CF48, 0x00294C50u, g.sub(g.read_float(dato::aura_cosmo_resta_a), g.read_float(dato::aura_cosmo_resta_b)))) return false;
        const Float rate = g.mul(g.sub(kOne, Float{scale}), Float{c.f[0]});
        cost(c, 8);
        return call_game(fn::fighter_update_cosmo_002B43A0, 0x00294C70u, status, g.mul(rate, Float{step}));
    }

    // Cada cuantos cuadros suelta los otros dos efectos. `due`: en este.
    bool tick_effect_clock(bool &due) {
        constexpr Float kEvery{f32(10.0f)};
        const std::uint32_t clock = field(luchador::reloj_efecto);
        step = ld32(field(luchador::dt));
        cost(c, 4);
        if (!slow_step(c, g.depth, u32(fighter), {0x00294C80u, 0x0029508Cu, 0x00294C94u, 0x00294CA0u})) return false;
        Float elapsed = g.add(g.read_float(clock), Float{step});
        g.write_float(clock, elapsed);
        due = !less_or_equal(c, elapsed, kEvery);
        leave_in_v1(c, word(kEvery.bits));
        leave_in_f0(c, elapsed);
        cost(c, 8);
        if (due) {
            c.r[a0].d[0] = 1u;  // `due` y el periodo: si el juego corta en el bucle, la traduccion los busca en a0 y en f1
            c.f[1] = kEvery.bits;
            cost(c, 3);
            while (!less_or_equal(c, elapsed = g.sub(g.read_float(clock), kEvery), kEvery)) {
                g.write_float(clock, elapsed);
                cost(c, 7);
                if (cut_point(c, 0x00294CE0u)) return false;
            }
            g.write_float(clock, elapsed);
            cost(c, 8);
        }
        cost(c, 2);
        return true;
    }

    bool create(std::uint32_t kind, std::uint32_t back_create, std::uint32_t back_owner) {
        const std::uint32_t combat = current_combat(c), maker = ld32(combat + combate::gestor_efectos);
        cost(c, 9);
        if (!call_game(ld32(ld32(maker + tarea_con_modelos::tabla_virtual) + kCreateMethod), back_create, maker, kind, 0, ld32(combat + kView), 0)) return false;
        effect = answer();
        cost(c, 3);
        if (effect == 0u) return true;
        cost(c, 4);
        return call_game(fn::call_member_method52_001F9F90, back_owner, field(luchador::modelo), effect, kind);
    }
    std::uint32_t method(std::uint32_t which) const { return ld32(ld32(u32(effect) + kEffectTable) + which); }
    // Lo pone derecho, sin girar, en el punto `place`. `turn` y `matrix`: donde el original arma la matriz, en la pila.
    bool put(std::uint32_t turn, std::uint32_t place, std::uint32_t matrix, std::uint32_t back_identity, std::uint32_t back_place, std::uint32_t back_copy, std::uint32_t back_put) {
        if (!call_game(fn::mat4_set_identity_cached_00137DB0, back_identity, frame + turn)) return false;
        cost(c, 3);
        if (!call_game(fn::set_vec4_48_return_object_00160E00, back_place, frame + turn, frame + place)) return false;
        cost(c, 3);
        if (!call_game(fn::mat4_copy_00137CA0, back_copy, frame + matrix, answer())) return false;
        cost(c, 5);
        if (!call_game(method(kPlaceMethod), back_put, effect, frame + matrix)) return false;
        cost(c, 2);
        return true;
    }

    // El resplandor: en el cuerpo y del color del aura del personaje. La version 2 lleva una bandera prendida.
    bool glow() {
        if (!create(kGlow, 0x00294D2Cu, 0x00294D48u)) return false;
        if (effect == 0u) return true;
        g.copy128(ld32(field(luchador::puntero_nodo)) + matriz_de_nodo::traslacion, frame + kGlowPlace, v0);
        cost(c, 10);
        if (!put(kGlowTurn, kGlowPlace, kGlowMatrix, 0x00294D70u, 0x00294D7Cu, 0x00294D88u, 0x00294D9Cu)) return false;
        if (!call_game(fn::get_fighter_aura_table_vector_001F6830, 0x00294DA4u, field(luchador::modelo))) return false;
        g.copy128(answer(), frame + kColor, v0);
        cost(c, 13);
        if (!call_game(method(kSetMethod), 0x00294DD8u, effect, kColorSlot, frame + kColor)) return false;
        const std::uint32_t variant = ld32(field(kVariant));
        st8(frame + kFlag, variant == 2u || variant > 3u ? 1u : 0u);
        cost(c, variant == 2u ? 15 : variant == 3u ? 18 : variant == 1u ? 21 : variant == 0u ? 23 : 24);
        return call_game(method(kSetMethod), 0x00294E4Cu, effect, kFlagSlot, frame + kFlag);
    }

    // Una chispa en un lugar al azar cerca del cuerpo: hasta media kAcross para cada lado, y de 0 a kDown hacia abajo.
    bool spark() {
        constexpr Float kAcross{f32(14.0f)}, kToCenter{f32(-7.0f)}, kDown{f32(3.0f)};
        if (!create(kSpark, 0x00294E70u, 0x00294E8Cu)) return false;
        if (effect == 0u) {
            cost(c, 1);
            return true;
        }
        cost(c, 2);
        if (!call_game(fn::random_next_mt19937_001AF5B0, 0x00294E94u)) return false;
        scale = random_unit(g, answer()).bits;
        cost(c, 10);
        if (!call_game(fn::random_next_mt19937_001AF5B0, 0x00294EE4u)) return false;
        step = random_unit(g, answer()).bits;
        cost(c, 10);
        if (!call_game(fn::random_next_mt19937_001AF5B0, 0x00294F34u)) return false;
        const Float drawn[] = {random_unit(g, answer()), Float{step}, Float{scale}};  // para x, y, z
        g.copy128(ld32(field(luchador::puntero_nodo)) + matriz_de_nodo::traslacion, frame + kSource, a2);
        for (std::uint32_t i = 0u; i < 3u; ++i) {
            const Float offset = i == 1u ? g.mul_add(kZero, kDown, drawn[i]) : g.mul_add(kToCenter, kAcross, drawn[i]);
            g.write_float(frame + kPlace + 4u * i, g.add(g.read_float(frame + kSource + 4u * i), offset));
        }
        g.write_float(frame + kPlace + 12u, kOne);
        cost(c, 39);
        if (!put(kTurn, kPlace, kSparkMatrix, 0x00294FF8u, 0x00295004u, 0x00295010u, 0x00295024u)) return false;
        cost(c, 1);
        return true;
    }
};

// fighter_update_aura_0900_00294A50(a0 = luchador): un cuadro de juntar cosmo (accion 0x900). La corta que el control se bloquee, que se acabe el tiempo o un Big Bang Attack. Cuando
// lo suelta el jugador lo decide su control.
// MOD-HOOK: cuanto cosmo junta: gain_cosmo. Lo que da por cuadro es |dato::aura_cosmo_resta_a - dato::aura_cosmo_resta_b| (0,66) por la vida que le falta (de 0,1 a 0,8).
// MOD-HOOK: que juntar cosmo no dependa de la vida: `scale` fijo en gain_cosmo.
bool fighter_update_aura_0900_00294A50(Cpu &c, std::uint32_t depth) {
    static constexpr OriginalFrame kFrame{416u, 16u, 3u};
    constexpr Float kBlend{f32(4.0f)};
    const std::uint64_t argument = c.r[a0].d[0];
    const std::uint32_t frame = kFrame.open(c);
    AuraUpdate aura{{&c, depth}, frame};
    st32(frame + AuraUpdate::kSaved20, c.f[20]);
    st32(frame + AuraUpdate::kSaved21, c.f[21]);
    aura.fighter = argument;
    const auto finish = [&](int cycles) {
        c.f[21] = ld32(frame + AuraUpdate::kSaved21);
        c.f[20] = ld32(frame + AuraUpdate::kSaved20);
        cost(c, cycles);
        return kFrame.close(c);
    };

    const bool blocked = ld8(current_combat(c) + combate::control_bloqueado) != 0u;
    cost(c, 11);
    if (blocked) {
        cost(c, 4);
        return aura.idle(0x00294AECu, kBlend) ? finish(10) : true;
    }
    if (!aura.check_clock()) return true;
    if (aura.left != 0u) return finish(9);
    cost(c, 2);
    if (!aura.call_game(fn::fighter_enter_bba_0800_00292B50, 0x00294B18u, aura.fighter)) return true;
    cost(c, 2);
    if (c.r[v0].d[0] != 0u) return finish(8);

    if (!aura.keep_effects()) return true;
    const bool no_gain = hits_disabled(c) != 0u;
    cost(c, no_gain ? 4 : 6);
    if (cut_point(c, no_gain ? 0x00294C70u : 0x00294B80u)) return true;
    if (!no_gain && !aura.gain_cosmo()) return true;
    bool due = false;
    if (!aura.tick_effect_clock(due)) return true;
    if (due && !(aura.glow() && aura.spark())) return true;
    return finish(due ? 7 : 8);
}

// ---- Resucitar ----

// fighter_enter_revive_0901_00294800(a0 = luchador, a1 = gratis): se levanta de nuevo (accion 0x901). Pagando exige dato::revivir_cosmo_necesario (70) y suma puntos al registro
// de la pelea; gratis (a1 distinto de 0) no mira el cosmo y ademas le regala medidor, mas cuantas mas veces resucito. Devuelve 1 si resucita. Lo que gasta y la onda expansiva
// vienen despues, en fighter_update_revive_0901.
// MOD-HOOK: condicion para resucitar: `paid`. Otro costo, un limite de veces (luchador::veces_resucitado) o prohibirlo van ahi. El cosmo: dato::revivir_cosmo_necesario.
// MOD-HOOK: premio de resucitar gratis: el medidor que da free_revive_gauge_002B3860 segun las veces que ya resucito (0, 50, 100 y 300).
// MOD-HOOK: proteccion al resucitar: dato::revivir_tiempo_invulnerable (36 cuadros; 0 la quita).
bool fighter_enter_revive_0901_00294800(Cpu &c, std::uint32_t depth) {
    static constexpr OriginalFrame kFrame{96u, 0u, 3u};
    constexpr std::uint32_t kStill = 64u;  // en la pila
    constexpr std::uint32_t kMotionRevive = 130u, kVariant = 4u;
    constexpr std::uint32_t kEffectsCured[] = {15u, 16u, 17u}, kCureReturns[] = {0x00294A10u, 0x00294A1Cu, 0x00294A28u};
    Guest g{&c, depth};
    std::uint64_t &paid = c.r[s0].d[0], &revived = c.r[s1].d[0], &fighter = c.r[s2].d[0];
    const auto field = [&](std::uint32_t offset) { return u32(fighter) + offset; };
    const auto call_here = [&](std::uint32_t target, std::uint32_t back, auto... values) { return call_game(c, depth, target, back, values...); };

    const std::uint64_t fighter_argument = c.r[a0].d[0];
    const bool free_of_charge = (c.r[a1].d[0] & 0xFFu) != 0u;
    const std::uint32_t frame = kFrame.open(c);
    fighter = fighter_argument;
    paid = revived = 0u;
    cost(c, 10);

    if (free_of_charge) {
        cost(c, 2);
        if (!call_here(fn::fighter_snap_ground_update_matrices_002A3B70, 0x0029488Cu, fighter)) return true;
        cost(c, 9);
        if (!call_here(fn::fighter_status_set_floats_284_288_002B42E0, 0x002948CCu, field(luchador::estado), data_u16(dato::revivir_espera_medidor))) return true;
        cost(c, 2);
        if (!call_here(fn::free_revive_gauge_002B3860, 0x002948D4u, ld16(field(luchador::veces_resucitado)))) return true;
        cost(c, 7);
        if (!call_here(fn::fighter_status_add_pending_gauge_002B42D0, 0x0029490Cu, field(luchador::estado), Guest::from_int(reg(c, v0)))) return true;
        paid = 1u;
        st8(field(luchador::bandera_revivir_sin_cosmo), 1u);
        cost(c, 4);
        if (cut_point(c, 0x0029483Cu)) return true;
    } else {
        const std::uint32_t reviving = ld16(reg(c, gp) - gp_::valor_accion_revive);
        leave_in_v1(c, reviving);
        cost(c, 4);
        if (reviving != ld16(field(luchador::accion))) {
            cost(c, 2);
            if (!call_here(fn::get_float_96_or_default_200_002B4550, 0x00294854u, field(luchador::estado))) return true;
            const bool too_little = less(c, Float{c.f[0]}, Float{ld32(dato::revivir_cosmo_necesario)});
            cost(c, 5);
            if (too_little) {
                if (cut_point(c, 0x00294838u)) return true;
            } else {
                paid = 1u;
                cost(c, 5);
                if (!call_here(fn::combat_stats_add_to_valid_total_003B5340, 0x0029487Cu, field(luchador::registro_combate), ld16(dato::revivir_puntos))) return true;
            }
        }
        st8(field(luchador::bandera_revivir_sin_cosmo), 0u);
        cost(c, paid != 0u ? 2 : 1);
        if (paid != 0u && cut_point(c, 0x0029483Cu)) return true;
    }

    cost(c, 2);
    if (paid != 0u) {
        reset_time_scale(u32(fighter));
        cost(c, 10);
        if (!call_here(fn::fighter_set_action_0029E440, 0x00294944u, fighter, estado_accion::ataque, accion_luchador::revive, kVariant)) return true;
        cost(c, 5);
        if (!call_here(fn::fighter_play_motion_002A6AA0, 0x00294958u, fighter, kMotionRevive, 0, kZero)) return true;
        cost(c, 2);
        if (!call_here(fn::clear_twelve_slot_table_0028F6B0, 0x00294960u, field(luchador::pistas_movimiento))) return true;
        st8(field(luchador::bandera_pistas_movimiento), 1u);
        revived = 1u;
        st8(field(luchador::puede_resucitar), 0u);
        st16(field(luchador::golpes_seguidos), 0u);
        plant_feet(u32(fighter));
        stand_still(c, u32(fighter), frame + kStill);
        cost(c, 29);
        if (extend_invulnerable(g, u32(fighter), data_u16(dato::revivir_tiempo_invulnerable)) && cut_point(c, 0x00294A04u)) return true;
        for (std::uint32_t i = 0u; i < std::size(kEffectsCured); ++i) {
            cost(c, 3);
            if (!call_here(fn::fighter_status_clear_effect_002B3C30, kCureReturns[i], field(luchador::estado), kEffectsCured[i])) return true;
        }
        st8(field(kByte16984), 0u);
        cost(c, 2);
        if (cut_point(c, 0x00294844u)) return true;
    }
    c.r[v0].d[0] = revived;
    cost(c, 8);
    return kFrame.close(c);
}

// La onda expansiva de quien resucita. Pagando es un golpe: ocupa la parte golpeable 10, pega dato::revivir_onda_danio y solo la para la guardia justa si es una carrera. Gratis no
// quita vida: lanza a todos los rivales que esten cerca.
struct ReviveWave {
    static constexpr OriginalFrame kFrame{336u, 16u, 4u};
    // En la pila. La medida y el corrimiento de la onda van en otro lugar en la carrera.
    static constexpr std::uint32_t kNear = 96u, kAuraColor = 240u, kPoint = 256u, kUpright = 272u, kTarget = 224u;
    static constexpr std::uint32_t kAxes = 144u;  // los tres ejes, del x al z hacia abajo
    static constexpr std::uint32_t kPart = 10u, kPartBytes = 560u;
    // De la parte: la reaccion que el golpe le deja al objeto que toca, parado y en el aire (la copia ContactSweep, en fighter_contact_clean.cpp).
    static constexpr std::uint32_t kStandingCode = 498u, kAirCode = 500u, kWaveCode = 8u;
    static constexpr std::uint32_t kAttacks = 2u;                          // objeto_golpe::clase: pega y no recibe golpes
    static constexpr std::uint32_t kOnlyJustGuard = 2u;                    // estado_luchador::ataque_tipo_bloqueo
    static constexpr std::uint32_t kEffect = 21u;

    Guest g;
    std::uint32_t frame;
    Cpu &c = *g.c;
    // Lo que sobrevive a las llamadas (y donde lo busca la traduccion).
    std::uint64_t &body = c.r[s0].d[0], &effect = c.r[s0].d[0];  // primero el nodo del luchador; despues, el efecto
    std::uint64_t &ended = c.r[s1].d[0], &launched = c.r[s2].d[0];  // direcciones de revivir_onda_terminada y revivir_onda_lanzada
    std::uint64_t &fighter = c.r[s3].d[0];

    template <class... A> bool call_game(std::uint32_t target, std::uint32_t back, A... values) { return clean::call_game(c, g.depth, target, back, values...); }
    std::uint32_t field(std::uint32_t offset) const { return u32(fighter) + offset; }
    std::uint32_t status() const { return field(luchador::estado); }
    std::uint32_t part(std::uint32_t offset) const { return field(luchador::partes_golpeables + kPart * kPartBytes + offset); }
    bool is_free() const { return ld8(field(luchador::bandera_revivir_sin_cosmo)) != 0u; }
    std::uint32_t body_position() const { return ld32(field(luchador::puntero_nodo)) + matriz_de_nodo::traslacion; }

    // Los pasos. Cada uno devuelve false si hubo un corte: hay que salir sin tocar nada mas.

    // Sonido, voz y vibracion del mando.
    bool announce() {
        constexpr std::uint32_t kSound = 48u, kVoice = 20u, kVibrateMethod = 220u;  // el metodo, de la tabla virtual del control: a1 = fuerza, f12 = cuadros
        cost(c, 4);
        if (!call_game(fn::fighter_play_common_sound_002A74B0, 0x00294270u, fighter, kSound, 0)) return false;
        cost(c, 3);
        if (!call_game(fn::fighter_play_voice_002A7080, 0x0029427Cu, fighter, kVoice)) return false;
        const std::uint32_t control = ld32(field(luchador::control));
        cost(c, 3);
        if (control == 0u) {
            cost(c, 1);
            return true;
        }
        const std::uint32_t vibrate = ld32(ld32(control + control_peleador::tabla_virtual) + kVibrateMethod);
        cost(c, 12);
        if (!call_game(vibrate, 0x002942D4u, control, ld8(dato::vibracion_al_resucitar), data_u16(dato::vibracion_al_resucitar + 2u))) return false;
        cost(c, 2);
        return true;
    }
    // Resucitar pagando gasta todo el cosmo, o la mitad con el efecto de estado 4. Gratis, o con los golpes anulados, nada.
    bool pay() {
        constexpr std::uint32_t kEffectHalfCost = 4u;
        constexpr Float kHalf{f32(0.5f)};
        cost(c, 2);
        if (is_free()) {
            if (cut_point(c, 0x0029432Cu)) return false;
            cost(c, 1);
            return true;
        }
        const std::uint32_t combat = current_combat(c);
        li(c, v0, combat);  // lo usa la traduccion despues del corte
        cost(c, 2);
        if (cut_point(c, 0x002942DCu)) return false;
        const bool nothing_counts = ld8(combat + combate::golpes_anulados) != 0u;
        cost(c, 3);
        if (!nothing_counts) {
            cost(c, 3);
            if (!call_game(fn::fighter_status_has_effect_002B3C50, 0x002942F4u, status(), kEffectHalfCost)) return false;
            const bool half_cost = c.r[v0].d[0] != 0u;
            cost(c, 2);
            if (half_cost) {
                cost(c, 2);
                if (!call_game(fn::get_float_96_or_default_200_002B4550, 0x00294304u, status())) return false;
                cost(c, 5);
                if (!call_game(fn::fighter_status_set_cosmo_002B4580, 0x00294318u, status(), g.mul(kHalf, Float{c.f[0]}))) return false;
                cost(c, 2);
                return true;
            }
            cost(c, 3);
            if (!call_game(fn::fighter_status_set_cosmo_002B4580, 0x0029432Cu, status(), kZero)) return false;
        }
        cost(c, 1);
        return true;
    }
    // El efecto que se ve: derecho, donde esta el luchador y con el color de su aura.
    bool show_effect() {
        constexpr std::uint32_t kEffectTable = 144u, kPlaceMethod = 100u, kColorMethod = 88u, kColorSlot = 3u;
        body = word(ld32(field(luchador::puntero_nodo)));
        cost(c, 2);
        if (!call_game(fn::mat4_set_identity_00322CE0, 0x00294338u, frame + kUpright)) return false;
        for (std::uint32_t row = 0u; row < 3u; ++row) {
            const std::uint32_t axis = frame + kAxes - 16u * row;
            for (std::uint32_t i = 0u; i < 4u; ++i) g.write_float(axis + 4u * i, i == row ? kOne : kZero);
            g.copy128(axis, frame + kUpright + 16u * row, v1);
        }
        g.copy128(u32(body) + matriz_de_nodo::traslacion, frame + kUpright + matriz_de_nodo::traslacion, v1);
        g.copy128(frame + kUpright + matriz_de_nodo::traslacion, frame + kPoint, v1);
        cost(c, 40);
        if (!call_game(fn::effect_create_at_point_0028FDD0, 0x002943D8u, ld32(current_combat(c) + combate::gestor_efectos), frame + kPoint, kEffect, 0)) return false;
        effect = c.r[v0].d[0];
        cost(c, 3);
        if (effect == 0u) return true;
        const auto method = [&](std::uint32_t offset) { return ld32(ld32(u32(effect) + kEffectTable) + offset); };
        cost(c, 4);
        if (!call_game(fn::call_member_method52_001F9F90, 0x002943F4u, field(luchador::modelo), effect, kEffect)) return false;
        cost(c, 5);
        if (!call_game(method(kPlaceMethod), 0x00294408u, effect, frame + kUpright)) return false;
        cost(c, 2);
        if (!call_game(fn::get_fighter_aura_table_vector_001F6830, 0x00294410u, field(luchador::modelo))) return false;
        g.copy128(c.r[v0].d[0], frame + kAuraColor, v0);
        cost(c, 13);
        return call_game(method(kColorMethod), 0x00294444u, effect, kColorSlot, frame + kAuraColor);
    }
    // Rompe los objetos del escenario que esten a menos de kRadius (30).
    bool break_stage() {
        constexpr Float kRadius{f32(30.0f)};
        const std::uint32_t stage = ld32(current_combat(c) + combate::escenario);
        cost(c, 4);
        if (stage == 0u) {
            cost(c, 1);
            return true;
        }
        g.copy128(body_position(), frame + kNear, v0);
        cost(c, 12);
        if (!call_game(fn::object_scan_entries_near_point_002AE9A0, 0x00294484u, stage, frame + kNear, kRadius)) return false;
        cost(c, 2);
        return true;
    }
    // Un cubo centrado en el luchador, del doble de lado en la carrera.
    bool set_hit_zone() {
        constexpr Float kHalf{f32(0.5f)};
        const bool is_race = ld8(current_combat(c) + combate::sin_entrada) == 0u;
        cost(c, is_race ? 3 : 5);
        if (!is_race) li(c, v0, 0x00470000u);  // lo usa la traduccion despues del corte
        if (cut_point(c, is_race ? 0x00294504u : 0x0029448Cu)) return false;
        const Float size{ld32(is_race ? dato::revivir_onda_medida_carrera : dato::revivir_onda_medida)}, offset = g.mul(kHalf, negated(size));
        const std::uint32_t size_at = frame + (is_race ? 160u : 192u), offset_at = size_at + 16u;
        for (const std::uint32_t axis : {0u, 4u, 8u}) {
            g.write_float(size_at + axis, size);
            g.write_float(offset_at + axis, offset);
        }
        g.write_float(size_at + 12u, kOne);
        g.write_float(offset_at + 12u, kOne);
        cost(c, is_race ? 20 : 19);
        if (!call_game(fn::object_setup_entry_with_offset_0028D450, is_race ? 0x00294554u : 0x002944D8u, field(luchador::modelo), kPart, offset_at, size_at)) return false;
        st16(part(objeto_golpe::clase), u16(kAttacks));
        st16(part(objeto_golpe::contacto_pendiente), 0u);
        st16(part(kStandingCode), u16(kWaveCode));
        st16(part(kAirCode), u16(kWaveCode));
        const bool only_just_guard = is_race || is_free();
        cost(c, is_race ? 7 : only_just_guard ? 11 : 9);
        if (only_just_guard) st16(status() + estado_luchador::ataque_tipo_bloqueo, u16(kOnlyJustGuard));
        st8(part(objeto_golpe::efecto_activo), 1u);
        return true;
    }
    // Los datos del golpe. Gratis, la parte 10 queda sin danio: lo que lanza a los rivales es hit_everyone.
    bool set_attack() {
        st32(status() + estado_luchador::ataque_danio, is_free() ? kZero.bits : ld32(dato::revivir_onda_danio));
        cost(c, 10);
        if (!call_game(fn::fighter_status_reset_hit_stop_002B4CD0, 0x002945A4u, status())) return false;
        c.f[23] = ld32(dato::revivir_onda_velocidad_horizontal);
        c.f[22] = ld32(dato::revivir_onda_velocidad_subida);
        c.f[21] = ld32(dato::revivir_onda_freno_escala);
        c.f[20] = ld32(dato::revivir_onda_freno_duracion);
        st32(status() + estado_luchador::ataque_velocidad_horizontal, c.f[23]);
        st32(status() + estado_luchador::ataque_frenado_horizontal, ld32(dato::revivir_onda_frenado));
        st32(status() + estado_luchador::ataque_velocidad_subida, c.f[22]);
        st32(status() + estado_luchador::ataque_freno_escala, c.f[21]);
        st32(status() + estado_luchador::ataque_freno_duracion, c.f[20]);
        st32(status() + estado_luchador::ataque_duracion_tambaleo, ld32(dato::revivir_onda_tambaleo));
        cost(c, 28);
        return true;
    }
    // Gratis: lanza a todo el equipo contrario que este dentro del radio, sin quitarle vida.
    bool hit_everyone() {
        constexpr std::uint32_t kTeamIndex = 60u;
        constexpr Float kNoDamage{fp::kSign};  // -0,0
        cost(c, 2);
        if (!call_game(fn::get_word_at_88_002B0C20, 0x00294748u, fighter)) return false;
        cost(c, 2);
        if (!call_game(fn::combat_get_opposite_team_0028A690, 0x00294750u, c.r[v0].d[0])) return false;
        const std::uint32_t rivals = ld16(reg(c, v0) + kTeamIndex);
        g.copy128(body_position(), frame + kTarget, v0);
        cost(c, 22);
        if (!call_game(fn::combat_apply_area_hit_to_team_fighters_0027BA70, 0x002947A8u, current_combat(c), rivals, frame + kTarget, 0, 1, Float{ld32(dato::revivir_onda_medida)},
                       kNoDamage, Float{c.f[20]}, Float{c.f[21]}, Float{c.f[23]}, Float{c.f[22]}))
            return false;
        cost(c, 2);
        li(c, v0, 1u);  // lo usa la traduccion despues del corte
        return !cut_point(c, 0x0029462Cu);
    }
    // Pagando: la pantalla destella en blanco.
    bool flash() {
        constexpr Float kFlashSpeed{f32(0.04f)};
        cost(c, 5);
        if (!call_game(fn::object_reset_child_and_notify_0027B9C0, 0x00294628u, current_combat(c), kFlashSpeed)) return false;
        cost(c, 1);
        return true;
    }
    bool launch() {
        if (!announce() || !pay() || !show_effect() || !break_stage() || !set_hit_zone() || !set_attack()) return false;
        if (!(is_free() ? hit_everyone() : flash())) return false;
        st8(u32(launched), 1u);
        cost(c, 1);
        return true;
    }
    void end() {
        st8(part(objeto_golpe::efecto_activo), 0u);
        st8(u32(ended), 1u);
        cost(c, 3);
    }
    // Paso el luchador mas de ese tiempo en la accion?
    bool after(std::uint32_t frames) {
        cost(c, 10);
        return !less_or_equal(c, g.read_float(field(luchador::tiempo_accion)), data_u16(frames));
    }
};

// fighter_update_revive_0901_002941E0(a0 = luchador): un cuadro de la accion de resucitar (0x901). A los 26 cuadros paga el cosmo y suelta la onda expansiva, a los 36 la apaga, y
// cuando al movimiento le quedan 4 vuelve a quieto.
// MOD-HOOK: cuanto cosmo cuesta resucitar: ReviveWave::pay (todo, o la mitad con el efecto 4).
// MOD-HOOK: la onda expansiva: cuando empieza y termina (dato::revivir_onda_inicio y revivir_onda_fin), medida (revivir_onda_medida, y _carrera), danio pagando
// MOD-HOOK: (revivir_onda_danio, 3) y como lanza (revivir_onda_velocidad_*). Resucitar sin onda: volver antes de set_hit_zone. Curar al resucitar: en `launch`.
bool fighter_update_revive_0901_002941E0(Cpu &c, std::uint32_t depth) {
    constexpr std::uint32_t kSavedFloats = 4u;  // f20 a f23, al principio del marco
    constexpr Float kBlend{f32(4.0f)};
    const std::uint64_t fighter_argument = c.r[a0].d[0];
    const std::uint32_t frame = ReviveWave::kFrame.open(c);
    for (std::uint32_t i = 0u; i < kSavedFloats; ++i) st32(frame + 4u * i, c.f[20u + i]);
    ReviveWave wave{Guest{&c, depth}, frame};
    wave.fighter = fighter_argument;
    wave.launched = word(wave.field(luchador::revivir_onda_lanzada));
    wave.ended = word(wave.field(luchador::revivir_onda_terminada));
    cost(c, 15);

    if (ld8(u32(wave.launched)) == 0u && wave.after(dato::revivir_onda_inicio) && !wave.launch()) return true;
    cost(c, 3);
    if (ld8(u32(wave.ended)) == 0u && wave.after(dato::revivir_onda_fin)) wave.end();

    cost(c, 16);
    if (!call_game(c, depth, fn::fighter_blend_out_near_end_0029DFB0, 0x00294704u, wave.fighter, data_u16(dato::revivir_cuadros_al_terminar), data_u16(dato::revivir_mezcla_reposo)))
        return true;
    const bool finished = c.r[v0].d[0] != 0u;
    cost(c, 2);
    if (finished) {
        cost(c, 5);
        if (!call_game(c, depth, fn::fighter_enter_idle_0100_0029DE50, 0x002947C4u, wave.fighter, 0, kBlend)) return true;
        cost(c, 2);
        if (cut_point(c, 0x0029470Cu)) return true;
    }
    for (std::uint32_t i = 0u; i < kSavedFloats; ++i) c.f[20u + i] = ld32(frame + 4u * i);
    cost(c, 12);
    return ReviveWave::kFrame.close(c);
}

// fighter_restore_life_after_revive_002A4E20(a0 = luchador): con cuanta vida vuelve quien se levanta. Son dos partes: una segun las veces que ya resucito y otra segun el cosmo que tenia:
//   vida = (5 + 35 x factor de esa vez) + (5 + 25 x cosmo / 200), con los numeros del disco: 0,9; 0,6; 0,4 y 0,2 de factor.
// Si habia quedado con vida negativa, ese resto se le descuenta. Nunca menos que los dos minimos juntos (10) ni mas que 200.
// MOD-HOOK: cuanta vida da resucitar: dato::limites_vida_al_resucitar y dato::factor_vida_por_resurreccion. Para que vuelva siempre con lo mismo, escribir `life` con un numero fijo.
bool fighter_restore_life_after_revive_002A4E20(Cpu &c) {
    constexpr std::uint32_t kStep = 8u;  // los cuatro limites van de a ocho bytes: menos y mas por las veces, menos y mas por el cosmo
    constexpr Float kFullCosmo{f32(200.0f)}, kMostLife{f32(200.0f)};
    Guest g{&c, 0u};
    const std::uint32_t fighter = argument(c, 0), times = ld16(fighter + luchador::veces_resucitado);
    const auto bound = [](std::uint32_t which) -> std::uint32_t { return ld16(dato::limites_vida_al_resucitar + kStep * which); };
    const std::uint32_t least_by_times = bound(0u), least_by_cosmo = bound(2u);

    const Float factor = g.read_float(dato::factor_vida_por_resurreccion + 4u * times);
    const Float by_times = g.mul_add(Guest::from_int(least_by_times), Guest::from_int(bound(1u) - least_by_times), factor);
    const Float cosmo_share = g.div(g.read_float(fighter + luchador::estado_cosmo), kFullCosmo);
    const Float by_cosmo = g.mul_add(Guest::from_int(least_by_cosmo), Guest::from_int(bound(3u) - least_by_cosmo), cosmo_share);
    cost(c, 48);

    const Float before = g.read_float(fighter + luchador::estado_vida);
    std::uint32_t &life = c.f[1];  // la traduccion la busca ahi despues del corte
    life = g.add(less(c, before, kZero) ? before : kZero, g.add(by_times, by_cosmo)).bits;
    const Float least = Guest::from_int(least_by_times + least_by_cosmo);
    cost(c, 8);
    if (less(c, Float{life}, least)) {
        life = least.bits;
        cost(c, 2);
    }
    cost(c, 6);
    if (!less_or_equal(c, Float{life}, kMostLife)) {
        life = kMostLife.bits;
        cost(c, 2);
    }
    leave_in_v1(c, word(kMostLife.bits));
    leave_in_f0(c, kMostLife);
    if (cut_point(c, 0x002A4F48u)) return true;
    g.write_float(fighter + luchador::estado_vida, Float{life});
    cost(c, 4);
    return return_nothing(c);
}

// ---- Un cuadro de las ordenes de un guion ----

// Mientras dura la orden nadie le pega: le quedan siempre 10 cuadros de invulnerable, por lo menos. Devuelve false si hubo un corte.
bool stay_invulnerable(Cpu &c, std::uint32_t fighter, std::uint32_t back) {
    constexpr Float kInvulnerable{f32(10.0f)};
    const bool renew = less(c, Float{ld32(fighter + luchador::tiempo_invulnerable)}, kInvulnerable);
    leave_in_f0(c, kInvulnerable);
    if (!renew) return true;
    st32(fighter + luchador::tiempo_invulnerable, kInvulnerable.bits);
    cost(c, 2);
    return !cut_point(c, back);
}

// Gira el nodo del luchador hacia un lugar sin inclinarlo: los dos puntos van a la misma altura, y despues repone la que tenia. `node`: el registro donde sobrevive a la
// llamada. Usa 80 bytes del marco desde kFaceTarget. Devuelve false si hubo un corte.
constexpr std::uint32_t kFaceTarget = 64u, kFaceEye = 80u, kFacePosition = 96u, kFaceUp = 128u;  // en la pila
bool face_flat(Cpu &c, std::uint32_t depth, const std::uint64_t &node, std::uint32_t frame, Float x, Float z, std::uint32_t back) {
    constexpr Float kUpwards{f32(-1.0f)};  // la altura crece hacia abajo
    Guest g{&c, depth};
    const auto store = [&](std::uint32_t at, Float px, Float py, Float pz) {
        const Float point[] = {px, py, pz, kOne};
        for (std::uint32_t i = 0u; i < 4u; ++i) g.write_float(frame + at + 4u * i, point[i]);
    };
    store(kFaceUp, kZero, kUpwards, kZero);
    g.copy128(node + matriz_de_nodo::traslacion, frame + kFacePosition, v0);
    store(kFaceTarget, x, kZero, z);
    store(kFaceEye, g.read_float(frame + kFacePosition), kZero, g.read_float(frame + kFacePosition + 8u));
    cost(c, 30);
    if (!call_game(c, depth, fn::math_matrix_build_look_direction_basis_00145610, back, node, frame + kFaceEye, frame + kFaceTarget, frame + kFaceUp)) return false;
    const Float height = g.read_float(frame + kFacePosition + 4u);
    g.write_float(node + matriz_de_nodo::traslacion_y, height);
    leave_in_f0(c, height);
    return true;
}

// fighter_update_scripted_0D03_00292FF0(a0 = luchador): un cuadro de correr hasta un lugar (accion 0xD03; la entrada es fighter_enter_scripted_0D03_002931D0). Lo mantiene
// mirando hacia ahi y termina cuando, ya cerca, la distancia deja de bajar: vuelve a quieto, y los ids 29 en adelante vuelven a verse opacos.
// MOD-HOOK: a que distancia puede dar por terminada la carrera de una escena: kNear.
bool fighter_update_scripted_0D03_00292FF0(Cpu &c, std::uint32_t depth) {
    static constexpr OriginalFrame kFrame{144u, 0u, 2u};
    constexpr std::uint32_t kLeft = 48u, kPosition = 112u;  // en la pila
    constexpr std::uint32_t kPlaceX = luchador::velocidad_avance_guion, kPlaceZ = luchador::aceleracion_vertical_guion, kOpacityMethod = 212u;
    constexpr Float kNear{f32(10.0f)}, kBlend{f32(4.0f)};
    Guest g{&c, depth};
    std::uint64_t &fighter = c.r[s0].d[0], &node = c.r[s1].d[0];
    const auto field = [&](std::uint32_t offset) { return u32(fighter) + offset; };

    const std::uint64_t argument = c.r[a0].d[0];
    const std::uint32_t frame = kFrame.open(c);
    fighter = argument;
    cost(c, 10);
    if (!stay_invulnerable(c, u32(fighter), 0x00293018u)) return true;

    node = word(ld32(field(luchador::puntero_nodo)));
    if (!face_flat(c, depth, node, frame, g.read_float(field(kPlaceX)), g.read_float(field(kPlaceZ)), 0x00293090u)) return true;

    // Cuanto falta, sin contar la altura.
    g.copy128(ld32(field(luchador::puntero_nodo)) + matriz_de_nodo::traslacion, frame + kPosition, v1);
    g.write_float(frame + kLeft + 4u, Float{ld32(reg(c, gp) - gp_::limite_rival_altura)});
    g.write_float(frame + kLeft + 8u, g.sub(g.read_float(frame + kPosition + 8u), g.read_float(field(kPlaceZ))));
    g.write_float(frame + kLeft, g.sub(g.read_float(frame + kPosition), g.read_float(field(kPlaceX))));
    g.write_float(frame + kLeft + 12u, kOne);
    cost(c, 24);
    if (!call_game(c, depth, fn::vec3_length_00323E30, 0x002930F0u, frame + kLeft)) return true;
    const Float distance{c.f[0]};
    const bool is_near = less(c, distance, kNear);
    leave_in_v1(c, word(kNear.bits));
    cost(c, 6);
    bool passed = false;
    if (is_near) {
        passed = less(c, g.read_float(field(luchador::distancia_previa_guion)), distance);
        cost(c, 4);
    }
    if (!passed) {
        g.write_float(field(luchador::distancia_previa_guion), distance);
        cost(c, 2);
        if (cut_point(c, 0x00293184u)) return true;
        cost(c, 6);
        return kFrame.close(c);
    }

    cost(c, 2);
    if (!call_game(c, depth, fn::fighter_reset_14_record_slots_0028DBD0, 0x00293120u, field(luchador::modelo))) return true;
    cost(c, 5);
    if (!call_game(c, depth, fn::fighter_enter_idle_0100_0029DE50, 0x00293134u, fighter, 0, kBlend)) return true;
    const std::uint32_t character = ld16(field(luchador::id_personaje));
    cost(c, 4);
    const std::uint32_t group = character_group(c, character);
    leave_in_v1(c, group);
    if (character < 29u && cut_point(c, 0x0029315Cu)) return true;
    cost(c, 5);
    if (group != 0u) {
        cost(c, 5);
        if (!call_game(c, depth, ld32(ld32(field(luchador::tabla_virtual_base_2)) + kOpacityMethod), 0x002931B0u, field(luchador::modelo), reg(c, gp) - gp_::opacidad_completa)) return true;
        leave_in_v1(c, 1u);
        cost(c, 2);
        if (cut_point(c, 0x00293174u)) return true;
    } else {
        leave_in_v1(c, 1u);
        cost(c, 1);
    }
    plant_feet(u32(fighter));
    cost(c, 10);
    return kFrame.close(c);
}

// Un cuadro del salto que pide un guion (accion 0xD02), segun estado_luchador::paso_escena_guion: agacharse, subir, caer y aterrizar.
struct ScriptedJump {
    static constexpr OriginalFrame kFrame{128u, 16u, 3u};  // f20 va al principio
    static constexpr std::uint32_t kStill = 80u, kFrom = 96u, kFloorHit = 112u;  // en la pila
    static constexpr std::uint32_t kMotionRise = 2010u, kMotionFall = 2020u, kMotionLand = 2030u;

    Cpu &c;
    std::uint32_t depth, frame;
    std::uint64_t &phase = c.r[s0].d[0];   // direccion de paso_escena_guion
    std::uint64_t &landed = c.r[s1].d[0];
    std::uint64_t &fighter = c.r[s2].d[0];
    std::uint32_t &step = c.f[20];

    std::uint32_t field(std::uint32_t offset) const { return u32(fighter) + offset; }
    template <class... A> bool to_game(std::uint32_t target, std::uint32_t back, A... values) { return clean::call_game(c, depth, target, back, values...); }
    bool close(int cycles) {
        step = ld32(frame);
        cost(c, cycles);
        return kFrame.close(c);
    }
    void next_phase() {
        const std::uint32_t next = ld16(u32(phase)) + 1u;
        leave_in_v1(c, next);
        st16(u32(phase), u16(next));
    }
    bool motion_finished() {
        const std::uint32_t finished = ld8(field(luchador::animacion_terminada));
        leave_in_v1(c, finished);
        return finished != 0u;
    }
    // Las que siguen devuelven lo que devuelve la funcion entera: true, haya terminado o haya un corte.
    bool crouch() {
        st8(field(luchador::bandera_choque_escenario_activo), 0u);
        const bool finished = motion_finished();
        cost(c, 4);
        if (!finished) return close(7);
        cost(c, 5);
        if (!to_game(fn::fighter_play_motion_002A6AA0, 0x0029346Cu, fighter, kMotionRise, 0, kZero)) return true;
        next_phase();
        return close(12);
    }
    bool rise() {
        st8(field(luchador::bandera_choque_escenario_activo), 0u);
        cost(c, 3);
        if (!to_game(fn::fighter_move_by_status_speed_scale_002936B0, 0x00293488u, fighter)) return true;
        const Float speed{ld32(field(luchador::velocidad_vertical_guion))};
        const bool going_up = less(c, speed, kZero);  // la altura crece hacia abajo
        leave_in_f0(c, speed);
        cost(c, 6);
        if (going_up) return close(7);
        cost(c, 4);
        if (!to_game(fn::fighter_play_motion_002A6AA0, 0x002934B0u, fighter, kMotionFall, 0, kZero)) return true;
        next_phase();
        return close(12);
    }
    bool fall() {
        constexpr Float kFloorReach{f32(-10.0f)}, kProbe{f32(100.0f)};
        st8(field(luchador::bandera_choque_escenario_activo), 0u);
        cost(c, 3);
        if (!to_game(fn::fighter_move_by_status_speed_scale_002936B0, 0x002934CCu, fighter)) return true;
        step = ld32(field(luchador::dt));
        cost(c, 4);
        if (!slow_step(c, depth, u32(fighter), {0x002934DCu, 0x00293660u, 0x002934F0u, 0x002934FCu})) return true;
        Guest g{&c, depth};
        g.write_float(field(luchador::ajuste_limite_inferior), g.mul(kFloorReach, Float{step}));

        landed = 0u;
        cost(c, 5);
        const Footing footing = check_footing(c, u32(fighter));
        li(c, v0, footing.grounded ? 1u : 0u);  // lo usa la traduccion despues del corte
        if (footing.may_switch && cut_point(c, 0x0029354Cu)) return true;
        cost(c, footing.grounded ? 3 : 2);
        if (footing.grounded) landed = 1u;

        // El piso del escenario, si ya lo paso: lo sube hasta ahi.
        store_origin(frame + kFloorHit);
        g.copy128(ld32(field(luchador::puntero_nodo)) + matriz_de_nodo::traslacion, frame + kFrom, v1);
        cost(c, 19);
        if (!to_game(fn::stage_grid_find_nearest_vertical_surface_hit_002AD810, 0x002935A4u, ld32(current_combat(c) + combate::escenario), frame + kFrom, frame + kFloorHit, kProbe))
            return true;
        cost(c, 2);
        if (c.r[v0].d[0] != 0u) {
            const std::uint32_t node = ld32(field(luchador::puntero_nodo));
            const Float floor = g.read_float(frame + kFloorHit + 4u), height = g.read_float(node + matriz_de_nodo::traslacion_y);
            const bool above = less_or_equal(c, height, floor);
            leave_in_v1(c, word(node));
            leave_in_f0(c, height);
            cost(c, 6);
            if (!above) {
                g.write_float(node + matriz_de_nodo::traslacion_y, floor);
                landed = 1u;
                cost(c, 2);
            }
        }
        cost(c, 2);
        if (landed == 0u) return close(7);
        cost(c, 5);
        if (!to_game(fn::fighter_play_motion_002A6AA0, 0x002935E8u, fighter, kMotionLand, 0, kZero)) return true;
        cost(c, 2);
        if (!to_game(fn::fighter_snap_ground_update_matrices_002A3B70, 0x002935F0u, fighter)) return true;
        stand_still(c, u32(fighter), frame + kStill);
        next_phase();
        return close(21);
    }
    bool land() {
        constexpr Float kBlend{f32(4.0f)};
        const bool finished = motion_finished();
        cost(c, 3);
        if (!finished) return close(7);
        cost(c, 5);
        if (!to_game(fn::fighter_enter_idle_0100_0029DE50, 0x00293644u, fighter, 0, kBlend)) return true;
        return close(8);
    }
};

// fighter_update_scripted_0D02_002933E0(a0 = luchador): un cuadro del salto que pide un guion (accion 0xD02; la entrada es fighter_enter_scripted_0D02_00293830). El empuje lo
// da fighter_move_by_status_speed_scale_002936B0. Es invulnerable todo el salto y atraviesa el escenario, menos el piso al caer.
// MOD-HOOK: los movimientos de cada parte del salto: ScriptedJump::kMotionRise, kMotionFall y kMotionLand. Una quinta parte va en el switch, con su paso en fase_salto_guion.
bool fighter_update_scripted_0D02_002933E0(Cpu &c, std::uint32_t depth) {
    const std::uint64_t argument = c.r[a0].d[0];
    ScriptedJump jump{c, depth, ScriptedJump::kFrame.open(c)};
    st32(jump.frame, c.f[20]);
    jump.fighter = argument;
    cost(c, 12);
    if (!stay_invulnerable(c, u32(jump.fighter), 0x00293410u)) return true;

    jump.phase = word(jump.field(luchador::estado + estado_luchador::paso_escena_guion));
    const std::uint32_t phase = ld16(u32(jump.phase));
    leave_in_v1(c, fase_salto_guion::subida);
    cost(c, 4);
    if (phase == fase_salto_guion::aterrizaje) return jump.land();
    cost(c, 3);
    if (phase == fase_salto_guion::caida) return jump.fall();
    cost(c, 3);
    if (phase == fase_salto_guion::subida) return jump.rise();
    cost(c, 2);
    if (phase == fase_salto_guion::inicia_salto) return jump.crouch();
    return jump.close(10);
}

// fighter_update_follow_curve_0C00_00293AA0(a0 = luchador): un cuadro de entrar corriendo por una curva (accion 0xC00; la entrada es fighter_enter_follow_curve_0C00_00293CD0).
// Mide cuanto camino hizo, y con eso en que parte de la curva esta (0 a 1) y hacia donde tiene que mirar: al punto que viene. Al llegar al final sigue doce cuadros mas y queda
// quieto. Que avance lo da el propio movimiento de correr.
// MOD-HOOK: que tan adelante mira al doblar: kAhead. Cuanto sigue corriendo al final: kAfterTheEnd.
bool fighter_update_follow_curve_0C00_00293AA0(Cpu &c, std::uint32_t depth) {
    static constexpr OriginalFrame kFrame{208u, 16u, 2u};  // f20 va al principio
    constexpr std::uint32_t kMoved = 112u, kPosition = 160u, kNextPoint = 176u, kPoint = 192u;  // en la pila
    constexpr std::uint32_t kPrevious = luchador::estado + estado_luchador::posicion_previa_curva_x, kTravelled = luchador::estado + estado_luchador::distancia_recorrida_curva;
    constexpr Float kAhead{f32(0.1f)}, kAfterTheEnd{f32(12.0f)}, kBlend{f32(4.0f)};
    Guest g{&c, depth};
    std::uint64_t &fighter = c.r[s0].d[0], &node = c.r[s1].d[0];
    std::uint32_t &saved = c.f[20];  // primero, la parte de la curva que mira; al final, el paso del cuadro
    const auto field = [&](std::uint32_t offset) { return u32(fighter) + offset; };
    const auto position = [&] { return ld32(field(luchador::puntero_nodo)) + matriz_de_nodo::traslacion; };

    const std::uint64_t argument = c.r[a0].d[0];
    const std::uint32_t frame = kFrame.open(c);
    st32(frame, saved);
    fighter = argument;
    g.copy128(position(), frame + kPosition, v0);
    for (const std::uint32_t axis : {8u, 4u, 0u}) g.write_float(frame + kMoved + axis, g.sub(g.read_float(field(kPrevious + axis)), g.read_float(frame + kPosition + axis)));
    g.write_float(frame + kMoved + 12u, kOne);
    cost(c, 29);
    if (!call_game(c, depth, fn::vec3_length_00323E30, 0x00293B14u, frame + kMoved)) return true;
    g.write_float(field(kTravelled), g.add(g.read_float(field(kTravelled)), Float{c.f[0]}));
    g.copy128(position(), field(kPrevious), v0);
    const Float per_unit = g.div(kOne, g.read_float(field(luchador::estado + estado_luchador::longitud_curva)));
    const Float done = g.mul(per_unit, g.read_float(field(kTravelled))), ahead = g.add(kAhead, done);
    saved = ahead.bits;
    const bool follows = less(c, ahead, kOne);
    cost(c, 20);

    if (follows) {
        constexpr std::int32_t kWholeCurve = -1;
        cost(c, 4);
        if (!call_game(c, depth, fn::math_curve_evaluate_point_at_param_001479B0, 0x00293BF8u, frame + kPoint, ld32(field(luchador::curva_seguida)), kWholeCurve, done)) return true;
        cost(c, 5);
        if (!call_game(c, depth, fn::math_curve_evaluate_point_at_param_001479B0, 0x00293C0Cu, frame + kNextPoint, ld32(field(luchador::curva_seguida)), kWholeCurve, Float{saved}))
            return true;
        node = word(ld32(field(luchador::puntero_nodo)));
        if (!face_flat(c, depth, node, frame, g.read_float(frame + kNextPoint), g.read_float(frame + kNextPoint + 8u), 0x00293C84u)) return true;
        st32(field(luchador::reloj_efecto), 0u);
        cost(c, 4);
        if (cut_point(c, 0x00293BE0u)) return true;
    } else {
        saved = ld32(field(luchador::dt));
        cost(c, 4);
        if (!slow_step(c, depth, u32(fighter), {0x00293B74u, 0x00293CA0u, 0x00293B88u, 0x00293B94u})) return true;
        const Float clock = g.add(g.read_float(field(luchador::reloj_efecto)), Float{saved});
        const bool waits = less_or_equal(c, clock, kAfterTheEnd);
        g.write_float(field(luchador::reloj_efecto), clock);
        leave_in_v1(c, word(kAfterTheEnd.bits));
        leave_in_f0(c, kAfterTheEnd);
        cost(c, 8);
        if (waits) {
            saved = ld32(frame);
            cost(c, 6);
            return kFrame.close(c);
        }
        cost(c, 5);
        if (!call_game(c, depth, fn::fighter_enter_idle_0100_0029DE50, 0x00293BDCu, fighter, 0, kBlend)) return true;
        st32(field(luchador::curva_seguida), 0u);
        cost(c, 1);
    }
    saved = ld32(frame);
    cost(c, 7);
    return kFrame.close(c);
}

}  // namespace clean
