// combat: rondas, reloj y K.O., las funciones que no pueden ser corrutinas, en C++ comun (etapa 4). Lo incluye overrides_clean.cpp, despues
// de fighter_clean.cpp. El resto de las rondas esta en combat_round_tasks.cpp.
//
// Sus puntos de retorno no estan en config/overrides.txt: lo que sobrevive a una llamada va en los registros y la pila del original (ver "Funciones que
// llaman a otras sin ser corrutinas" en fighter_clean.cpp).
// Comprobacion: python tools/re/etapa4_check.py 276E20 27A340 27C5A0 27D250 280420 281200 281640 333520 3B4390 279C50 278730 388AB0 388BF0 388C20 3B4FB0 3B5050 3B4FF0 3B52D0 3B5150 3B52A0 3B5340 3B53E0 3B5480 3B5430 3B54D0 389790 3892D0 389120 388DE0 389410 280F90 281DC0 280CF0 280E30 278B00 277CC0

namespace clean {

// ---- Ya se puede cerrar la ronda? ----

// Un luchador ya esta quieto, segun luchador::estado_accion? El original lo resuelve con las tablas de saltos 0x46F280 (un equipo) y 0x46F260 (dos), que son iguales.
bool is_settled(Cpu &c, std::uint32_t state, bool can_fight, bool time_up, std::uint32_t jump_table) {
    cost(c, 5);
    if (state >= estado_accion::aparte) return false;
    leave_in_v1(c, jump_table);
    cost(c, 7);
    switch (state) {
    case estado_accion::tendido:
        cost(c, 2);
        return true;
    case estado_accion::neutral:
    case estado_accion::guardia:
    case estado_accion::desplazamiento:
        // Sin vida y de pie todavia tiene que caer, salvo que la ronda termine por tiempo.
        cost(c, time_up ? 4 : can_fight ? 7 : 6);
        return time_up || can_fight;
    default:  // ataca, lo golpean, esta en el aire o se levanta: hay que esperar
        return false;
    }
}

// match_active_fighters_settled_for_finish_0027A340(a0 = partida): 1 si los luchadores en juego ya estan quietos y la ronda se puede cerrar. En la carrera mira solo al primer
// equipo. Un equipo sin luchador en juego no hace esperar. Que la ronda no termine en el medio de un golpe sale de aca.
// MOD-HOOK: que hay que esperar antes de cerrar la ronda: is_settled, por estado. Para cortar en el acto, que devuelva siempre true.
bool match_active_fighters_settled_for_finish_0027A340(Cpu &c, std::uint32_t depth) {
    constexpr OriginalFrame kFrame{80u, 0u, 4u};
    constexpr std::uint32_t kTeams = 2u, kCanFightMethod = 92u;
    std::uint64_t &time_up = c.r[s0].d[0], &match = c.r[s2].d[0];
    const auto finish = [&](bool settled) {
        cost(c, 9);
        c.r[v0].d[0] = settled ? 1u : 0u;
        return kFrame.close(c);
    };
    // Mira a un luchador. false = no volvio. `state` es el registro donde el original guarda su estado.
    const auto look_at = [&](std::uint32_t fighter, std::uint64_t &state, std::uint32_t back_self, std::uint32_t back_method, std::uint32_t jump_table,
                             bool &settled) {
        cost(c, 2);
        if (!call_game(c, depth, fn::return_first_argument_unchanged_002B0C40, back_self, fighter)) return false;
        const std::uint64_t self = c.r[v0].d[0];
        state = ld16(u32(self) + luchador::estado_accion);
        time_up = ld8(u32(match) + partida::tiempo_agotado);
        cost(c, 6);
        if (!call_game(c, depth, ld32(ld32(u32(self) + luchador::tabla_virtual) + kCanFightMethod), back_method, self)) return false;
        settled = is_settled(c, u32(state), (c.r[v0].d[0] & 0xFFu) != 0u, time_up != 0u, jump_table);
        cost(c, 3);
        return true;
    };

    const std::uint64_t argument = c.r[a0].d[0];
    const std::uint32_t combat = ld32(u32(argument) + partida::combate);
    const bool is_race = ld8(combat + combate::sin_entrada) == 0u;
    kFrame.open(c);
    match = argument;
    cost(c, 10);
    bool settled = true;

    if (is_race) {
        std::uint64_t &state = c.r[s1].d[0];
        cost(c, 5);
        const std::uint32_t fighter = active_fighter(c, combat + combate::equipos);
        cost(c, 2);
        if (fighter != 0u && !look_at(fighter, state, 0x0027A3A0u, 0x0027A3B8u, 0x0046F280u, settled)) return true;
        return finish(settled);
    }

    std::uint64_t &team = c.r[s1].d[0], &state = c.r[s3].d[0];
    team = 0u;
    cost(c, 1);
    for (;;) {
        cost(c, 11);
        const std::uint32_t fighter = active_fighter(c, ld32(u32(match) + partida::combate) + combate::equipos + u32(team) * kTeamBytes);
        cost(c, 2);
        if (fighter != 0u) {
            if (!look_at(fighter, state, 0x0027A47Cu, 0x0027A494u, 0x0046F260u, settled)) return true;
            if (!settled) return finish(false);
        }
        ++team;
        cost(c, 5);
        if (team == kTeams) break;
        if (cut_point(c, 0x0027A42Cu)) return true;
    }
    cost(c, 2);
    if (cut_point(c, 0x0027A420u)) return true;
    return finish(true);
}

// ---- Las fases del combate que cierran la pelea ----

constexpr std::uint32_t kFade = 128u;  // del combate: el objeto del fundido de pantalla (no es el velo de +132); su primera palabra es el fundido
constexpr std::uint32_t kFadeProgress = 0u, kFadeSpeed = 4u, kFadeColor = 16u, kFadeFrom = 32u, kFadeTo = 48u;  // del fundido (screen_fade_update_00188AC0)

std::uint32_t screen_fade(std::uint32_t combat) { return ld32(ld32(combat + kFade)); }

// Pasa el combate a otra fase, desde su primer paso y con los controles bloqueados, y corta el fundido de pantalla: queda en blanco del todo transparente y quieto.
// `scratch`: donde el original arma el color, en la pila. Busca el fundido de nuevo cada vez, como el original.
void start_phase_without_fade(Cpu &c, std::uint32_t combat, std::uint32_t phase, std::uint32_t scratch) {
    st8(combat + combate::control_bloqueado, 1u);
    st16(combat + combate::fase, u16(phase));
    st16(combat + combate::paso, u16(paso_fase_combate::inicio_fase));
    for (const std::uint32_t channel : {0u, 4u, 8u}) st32(scratch + channel, kOne.bits);
    st32(scratch + 12u, kZero.bits);
    auto clear_white = c.r[v1];
    ld128(align16(scratch), clear_white);
    st128(align16(screen_fade(combat) + kFadeTo), clear_white);
    std::uint32_t fade = screen_fade(combat);
    Guest{&c, 0u}.copy128(fade + kFadeTo, fade + kFadeFrom, v1);
    st32(fade + kFadeProgress, 0u);
    st128(align16(fade + kFadeColor), clear_white);
    fade = screen_fade(combat);
    st32(fade + kFadeSpeed, 0u);
    leave_in_v1(c, word(fade));
}

// battle_start_run_end_phase_0027C5A0(a0 = combate): empieza la charla del final de la carrera (fase 6). La partida espera a que combate::fin_fase_6 se prenda.
// MOD-HOOK: para saltear la charla del final de la carrera, prender aca combate::fin_fase_6.
bool battle_start_run_end_phase_0027C5A0(Cpu &c) {
    constexpr std::uint32_t kFrameBytes = 16u;
    const std::uint32_t combat = argument(c, 0);
    li(c, sp, reg(c, sp) - kFrameBytes);
    start_phase_without_fade(c, combat, fase_combate::charla_fin_carrera, reg(c, sp));
    st8(combat + combate::fin_fase_6, 0u);
    cost(c, 27);
    return leave(c, kFrameBytes);
}

// battle_set_winner_and_loser_0027D250(a0 = combate, a1 = ganador, a2 = perdedor): empieza la pose de victoria (fase 4). Con camara_pelea::bandera_escena_llamada prendida no hace nada.
// MOD-HOOK: quien posa y quien queda en el piso: combate::ganador y combate::perdedor. El resultado de la partida no cambia (partida::tipo_fin).
bool battle_set_winner_and_loser_0027D250(Cpu &c, std::uint32_t depth) {
    constexpr OriginalFrame kFrame{48u, 0u, 1u};
    constexpr std::uint32_t kColor = 32u;     // en la pila
    constexpr std::uint32_t kByte832 = 832u;  // del combate, camara_pelea+288: con el prendido fight_camera_update_002896C0 no elige el modo de la camara
    std::uint64_t &combat = c.r[s0].d[0];
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t winner = argument(c, 1), loser = argument(c, 2);
    const std::uint32_t frame = kFrame.open(c);
    const std::uint32_t scene_running = ld8(u32(self) + combate::camara_pelea + camara_pelea::bandera_escena_llamada);
    combat = self;
    leave_in_v1(c, scene_running);
    cost(c, 6);
    if (scene_running == 0u) {
        st32(u32(combat) + combate::ganador, winner);
        st32(u32(combat) + combate::perdedor, loser);
        start_phase_without_fade(c, u32(combat), fase_combate::victoria, frame + kColor);
        cost(c, 29);
        if (!call_game(c, depth, fn::screen_fade_update_00188AC0, 0x0027D2DCu, screen_fade(u32(combat)), kOne)) return true;
        leave_in_v1(c, 1u);
        st8(u32(combat) + kByte832, 1u);
        cost(c, 2);
    }
    cost(c, 4);
    return kFrame.close(c);
}

// ---- El guion de la carrera ----

// hud_clock_update_for_fighter_00333520(a0 = guion de eventos): lo que hace una instruccion del guion al llegar a ella. La llama event_script_run_00332530 cada vez que
// pasa a la siguiente. El nombre es de una sola de las seis, la que pone el reloj. Las demas instrucciones no necesitan nada al empezar.
// MOD-HOOK: como termina una carrera: kScriptEnd prende combate::saltar_entrada, que es lo que match_check_round_end_00279EF0 toma como haber llegado.
// MOD-HOOK: el tiempo de la carrera: kSetClock, con los segundos en la propia instruccion (+8).
bool hud_clock_update_for_fighter_00333520(Cpu &c, std::uint32_t depth) {
    constexpr OriginalFrame kFrame{64u, 0u, 3u};
    constexpr std::uint32_t kWaitTime = 5u, kWaitForGroup = 9u, kEndCombat = 10u, kScriptEnd = 11u, kSetClock = 12u, kCameraShot = 14u;  // instrucciones
    constexpr std::uint32_t kSeconds = 8u;                              // de la instruccion kSetClock
    constexpr std::uint32_t kClockWasSet = 64u;                         // bit de reloj_combate::banderas
    constexpr std::uint32_t kCurrentView = 1988u, kEye = 800u, kTarget = 816u;  // del combate: el objeto con la vista actual, y sus dos puntos
    constexpr std::uint32_t kSlots = 16u, kCanFightMethod = 92u;
    constexpr Float kAlmostOne{0x3F7D70A4u};  // 0,99
    std::uint64_t &slot = c.r[s0].d[0], &standing = c.r[s1].d[0], &script = c.r[s2].d[0];
    const auto field = [&](std::uint32_t offset) { return u32(script) + offset; };

    const std::uint64_t self = c.r[a0].d[0];
    kFrame.open(c);
    script = self;
    const std::uint32_t instruction = ld32(field(guion_eventos_combate::instruccion_actual));
    const std::uint32_t kind = ld16(instruction);
    cost(c, 11);
    switch (kind) {
    case kScriptEnd:
        st8(current_combat(c) + combate::saltar_entrada, 1u);
        leave_in_v1(c, word(current_combat(c)));
        cost(c, 3);
        break;
    case kWaitForGroup: {
        // Los rivales del grupo que ya no pueden seguir pasan de pendientes a vencidos.
        const std::uint32_t pending = ld16(field(guion_eventos_combate::luchadores_pendientes));
        cost(c, 6);
        if (pending != 0u) {
            standing = 0u;
            slot = 0u;
            cost(c, 2);
            for (;;) {
                const std::uint32_t team = current_combat(c) + combate::equipos + ld16(field(guion_eventos_combate::indice_equipo)) * kTeamBytes;
                cost(c, 9);
                if (!call_game(c, depth, fn::team_get_fighter_0028A510, 0x003336C0u, team, slot)) return true;
                const std::uint64_t fighter = c.r[v0].d[0];
                cost(c, 3);
                if (fighter != 0u) {
                    cost(c, 4);
                    if (!call_game(c, depth, ld32(ld32(u32(fighter) + luchador::tabla_virtual) + kCanFightMethod), 0x003336DCu, fighter)) return true;
                    cost(c, 2);
                    if (c.r[v0].d[0] != 0u) {
                        ++standing;
                        cost(c, 3);
                    }
                }
                ++slot;
                cost(c, 4);
                if (slot == kSlots) break;
                if (cut_point(c, 0x0033369Cu)) return true;
            }
            const std::uint32_t beaten = (ld16(field(guion_eventos_combate::luchadores_pendientes)) - u32(standing)) & 0xFFFFu;
            st16(field(guion_eventos_combate::luchadores_resueltos), u16(ld16(field(guion_eventos_combate::luchadores_resueltos)) + beaten));
            st16(field(guion_eventos_combate::luchadores_pendientes), 0u);
            cost(c, 9);
            if (cut_point(c, 0x00333670u)) return true;
        }
        const std::uint32_t groups = ld16(field(guion_eventos_combate::contador_resoluciones)) + 1u;
        leave_in_v1(c, groups);
        st16(field(guion_eventos_combate::contador_resoluciones), u16(groups));
        cost(c, 4);
        break;
    }
    case kEndCombat:
        leave_in_v1(c, word(current_combat(c)));
        st8(current_combat(c) + combate::camara_pelea + camara_pelea::guion_pide_fin_combate, 1u);
        cost(c, 10);
        break;
    case kCameraShot: {
        const std::uint32_t view = ld32(current_combat(c) + kCurrentView);
        Guest g{&c, depth};
        g.copy128(view + kEye, field(guion_eventos_combate::ojo_inicial), v1);
        g.copy128(view + kTarget, field(guion_eventos_combate::objetivo_inicial), v1);
        st32(field(guion_eventos_combate::tiempo_guion), 0u);
        cost(c, 20);
        break;
    }
    case kWaitTime:
        leave_in_v1(c, kWaitTime);
        st32(field(guion_eventos_combate::tiempo_guion), 0u);
        cost(c, 11);
        break;
    case kSetClock: {
        const std::uint32_t clock = ld32(ld32(current_combat(c) + combate::hud) + hud::reloj);
        st16(clock + reloj_combate::banderas, u16(ld16(clock + reloj_combate::banderas) | kClockWasSet));
        // Segundos enteros y casi uno mas, para que el primero se vea completo.
        const Float whole = Guest::from_int(to_u16_points(c, Float{ld32(instruction + kSeconds)}));
        const Float seconds = add(c, kAlmostOne, whole);
        st32(clock + reloj_combate::segundos, seconds.bits);
        leave_in_v1(c, kAlmostOne.bits);
        leave_in_f0(c, seconds);
        cost(c, 32);
        break;
    }
    default:
        leave_in_v1(c, kSetClock);
        cost(c, 17);
        break;
    }
    cost(c, 7);
    return kFrame.close(c);
}

// ---- El cuadro del combate ----

constexpr std::uint32_t kRivalDirector = 1988u;  // del combate: puntero al reparto de los rivales de la carrera, o 0 (camera_fight_aim_at_team_fighter_00388AB0 y vecinas)

// battle_update_00281200(a0 = combate): un cuadro de pelea. La llaman la fase 1 y, para que el combate siga vivo atras, las escenas y las charlas. El orden importa:
//   fundido, efectos, rivales y guion -> contactos (quien toca a quien) -> los luchadores -> Big Bang Attack -> empujones y movimiento -> camara -> escenario -> HUD.
// MOD-HOOK: el orden de un cuadro de pelea. Algo que tenga que ver el golpe de este cuadro va despues de combat_resolve_hit_objects_vs_fighters_0028B2A0.
// MOD-HOOK: el Big Bang Attack abre su escena en battle_check_bba_hits_00281080; sin esa llamada pega sin escena.
bool battle_update_00281200(Cpu &c, std::uint32_t depth) {
    constexpr OriginalFrame kFrame{144u, 16u, 4u};  // f20 va abajo de todo
    constexpr std::uint32_t kTableVector = 112u, kVector = 128u;  // en la pila
    constexpr std::uint32_t kTeams = 2u, kSlots = 16u;
    // Del luchador: un bit por cada objeto de camara_pelea::tabla_efectos (202) que ya lo toco en este cuadro. La lee combat_resolve_hit_objects_vs_fighters_0028B2A0.
    constexpr std::uint32_t kTouchedBy = 14976u, kTouchedByBytes = 26u;
    constexpr std::uint32_t kStageUpdateMethod = 152u;
    std::uint64_t &combat = c.r[s0].d[0];
    const auto at = [&](std::uint32_t offset) { return u32(combat) + offset; };
    const auto team_at = [&](std::uint64_t team) { return at(combate::equipos + u32(team) * kTeamBytes); };

    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t frame = kFrame.open(c);
    st32(frame, c.f[20]);
    combat = self;
    const Float dt{ld32(at(combate::dt))};
    c.f[20] = dt.bits;
    st32(at(kPhaseClock), add(c, Float{ld32(at(kPhaseClock))}, dt).bits);
    cost(c, 17);
    if (!call_game(c, depth, fn::screen_fade_update_00188AC0, 0x00281244u, screen_fade(u32(combat)), Float{ld32(dato::paso_tiempo_combate)})) return true;

    const std::uint32_t effects = ld32(at(kRivalDirector));
    cost(c, 3);
    if (effects != 0u) {
        cost(c, 2);
        if (!call_game(c, depth, fn::rival_director_update_00388C80, 0x00281258u, effects, Float{c.f[20]})) return true;
    }
    cost(c, 2);
    if (!call_game(c, depth, fn::teams_give_missing_rivals_00280320, 0x00281260u, combat)) return true;
    const std::uint32_t script = ld32(at(combate::guion));
    cost(c, 3);
    if (script != 0u) {
        cost(c, 2);
        if (!call_game(c, depth, fn::event_script_run_00332530, 0x00281274u, script, Float{ld32(at(combate::dt))})) return true;
    }

    // Nadie toco a nadie todavia en este cuadro.
    {
        std::uint64_t &team_address = c.r[s1].d[0], &slot = c.r[s2].d[0], &team = c.r[s3].d[0];
        team = 0u;
        cost(c, 1);
        for (;;) {
            slot = 0u;
            team_address = word(team_at(team));
            cost(c, 8);
            for (;;) {
                cost(c, 3);
                if (!call_game(c, depth, fn::team_get_fighter_0028A510, 0x002812A4u, team_address, slot)) return true;
                cost(c, 2);
                const std::uint32_t fighter = reg(c, v0);
                if (c.r[v0].d[0] != 0u) {
                    std::uint64_t &done = c.r[a1].d[0];
                    done = 0u;
                    cost(c, 1);
                    for (;;) {  // de a 8 bytes
                        for (std::uint32_t i = 0u; i < 8u; ++i) st8(fighter + kTouchedBy + u32(done) + i, 0u);
                        done += 8u;
                        cost(c, 12);
                        if (done >= kTouchedByBytes - 8u) break;
                        if (cut_point(c, 0x002812B0u)) return true;
                    }
                    for (std::uint32_t i = u32(done); i < kTouchedByBytes; ++i) st8(fighter + kTouchedBy + i, 0u);
                    cost(c, 4);
                }
                ++slot;
                cost(c, 5);
                if (slot == kSlots) break;
                if (cut_point(c, 0x00281298u)) return true;
            }
            ++team;
            cost(c, 5);
            if (team == kTeams) break;
            if (cut_point(c, 0x00281278u)) return true;
        }
    }
    cost(c, 2);
    if (!call_game(c, depth, fn::effect_table_clear_half_508_0028BCA0, 0x00281320u, at(combate::camara_pelea + camara_pelea::tabla_efectos))) return true;
    cost(c, 2);
    if (!call_game(c, depth, fn::combat_resolve_hit_objects_vs_fighters_0028B2A0, 0x00281328u, at(combate::camara_pelea + camara_pelea::tabla_efectos))) return true;

    // Le pide algo a cada equipo. false = no volvio. `top` es el comienzo de la vuelta en el original.
    const auto each_team = [&](std::uint32_t target, std::uint32_t back, std::uint32_t top) {
        std::uint64_t &team = c.r[s1].d[0];
        team = 0u;
        cost(c, 1);
        for (;;) {
            cost(c, 7);
            if (!call_game(c, depth, target, back, team_at(team))) return false;
            ++team;
            cost(c, 5);
            if (team == kTeams) return true;
            if (cut_point(c, top)) return false;
        }
    };
    if (!each_team(fn::team_note_positions_0028A280, 0x00281348u, 0x0028132Cu)) return true;
    if (!each_team(fn::team_update_and_deliver_messages_0028A1A0, 0x0028137Cu, 0x00281360u)) return true;
    if (!each_team(fn::team_check_close_attacks_0028A120, 0x002813B0u, 0x00281394u)) return true;
    cost(c, 2);
    if (!call_game(c, depth, fn::battle_check_bba_hits_00281080, 0x002813CCu, combat)) return true;
    cost(c, 2);
    if (!call_game(c, depth, fn::combat_push_every_pair_apart_0027FE40, 0x002813D4u, combat)) return true;
    if (!each_team(fn::team_update_motion_00289E20, 0x002813F4u, 0x002813D8u)) return true;

    // La camara: sigue a uno en la carrera; en una pelea comun solo se la corrige si se habia quedado con uno solo. Ni en la entrada ni en un Big Bang Attack.
    const std::uint32_t entrance_running = ld8(at(combate::camara_pelea + camara_pelea::entrada_en_curso));
    cost(c, 3);
    bool followed_runner = false;
    if (entrance_running == 0u) {
        const std::uint32_t mode = ld16(current_combat(c) + combate::camara_pelea + camara_pelea::modo);
        cost(c, 5);
        if (mode != modo_camara::big_bang_attack) {
            cost(c, 3);
            if (!call_game(c, depth, fn::team_get_fighter_0028A510, 0x00281434u, at(combate::equipos), 0)) return true;
            const std::uint64_t fighter = c.r[v0].d[0];
            const std::uint32_t fight_camera = current_combat(c) + combate::camara_pelea;
            const bool is_race = ld8(at(combate::sin_entrada)) == 0u;
            cost(c, 3);
            if (is_race) {
                cost(c, 4);
                if (!call_game(c, depth, fn::fight_camera_follow_single_002883E0, 0x00281548u, fight_camera, fighter)) return true;
                cost(c, 2);
                li(c, a0, at(combate::camara_pelea));
                if (cut_point(c, 0x00281464u)) return true;
                followed_runner = true;
            } else {
                const bool alone = ld16(fight_camera + camara_pelea::modo) == modo_camara::un_luchador;
                cost(c, 6);
                if (alone) {
                    cost(c, 2);
                    if (!call_game(c, depth, fn::fight_camera_follow_pair_00287B50, 0x00281460u, fight_camera, fighter)) return true;
                }
            }
        }
    }
    cost(c, followed_runner ? 2 : 3);
    if (!call_game(c, depth, fn::fight_camera_update_002896C0, 0x0028146Cu, at(combate::camara_pelea), Float{c.f[20]})) return true;

    const std::uint32_t stage_task = ld32(at(combate::escenario));
    cost(c, 3);
    if (stage_task != 0u) {
        cost(c, 4);
        if (!call_game(c, depth, ld32(ld32(stage_task + tarea_escenario::tabla_virtual) + kStageUpdateMethod), 0x00281488u, stage_task, Float{c.f[20]})) return true;
    }

    // tarea_escenario::vector_camara, otra vez en cada cuadro: el que trae el archivo del escenario (con 0,01 donde haya un cero) o, si no trae, uno de una tabla. Que mueve
    // no se sabe.
    const std::uint32_t stage = ld32(at(combate::escenario)), vector = frame + kVector;
    for (const std::uint32_t offset : {0u, 4u, 8u}) st32(vector + offset, 0u);
    st32(vector + 12u, kOne.bits);
    li(c, v1, vector + 4u);
    li(c, v0, vector + 8u);
    cost(c, 12);
    if (ld16(stage + tarea_escenario::cantidad_vectores_camara) == 0u) {
        constexpr std::uint32_t kEntryBytes = 28u;
        constexpr Float kMoveX{f32(0.01f)}, kMoveY{f32(600.0f)}, kMoveZ{f32(800.0f)};
        const std::uint32_t entry = dato::vectores_por_escenario + ld16(stage + tarea_escenario::id_escenario) * kEntryBytes, table_vector = frame + kTableVector;
        for (std::uint32_t axis = 0u; axis < 3u; ++axis)
            st32(table_vector + 4u * axis, Guest::from_int(u32(i32(i16(ld16(entry + 2u * axis))))).bits);
        st32(table_vector + 12u, kOne.bits);
        Guest g{&c, depth};
        g.copy128(table_vector, vector, a0);
        st32(vector, g.add(g.read_float(vector), kMoveX).bits);
        st32(vector + 8u, g.sub(g.read_float(vector + 8u), kMoveZ).bits);
        st32(vector + 4u, g.sub(g.read_float(vector + 4u), kMoveY).bits);
        cost(c, 45);
        if (cut_point(c, 0x0028150Cu)) return true;
    } else {
        Guest{&c, depth}.copy128(ld32(stage + tarea_escenario::puntero_vectores_camara), vector, a0);
        cost(c, 7);
        if (equal(c, kZero, Float{ld32(vector)})) {
            st32(vector, ld32(reg(c, gp) - gp_::vector_escenario_x_si_es_cero));
            cost(c, 3);
            if (cut_point(c, 0x002814D4u)) return true;
        }
        cost(c, 6);
        if (equal(c, kZero, Float{ld32(vector + 4u)})) {
            st32(vector + 4u, ld32(reg(c, gp) - gp_::vector_escenario_y_si_es_cero));
            cost(c, 3);
            if (cut_point(c, 0x002814ECu)) return true;
        }
        cost(c, 6);
        if (equal(c, kZero, Float{ld32(vector + 8u)})) {
            st32(vector + 8u, ld32(reg(c, gp) - gp_::vector_escenario_z_si_es_cero));
            cost(c, 2);
        }
    }
    Guest{&c, depth}.copy128(vector, ld32(at(combate::escenario)) + tarea_escenario::vector_camara, v1);
    cost(c, 5);
    if (!call_game(c, depth, fn::hud_update_life_and_cosmo_gauges_00280A10, 0x00281520u, combat)) return true;
    cost(c, 2);
    if (!call_game(c, depth, fn::object_call_virtual_with_vec4_or_default_00280E30, 0x00281528u, combat)) return true;
    cost(c, 2);
    if (!call_game(c, depth, fn::object_find_flagged_entry_and_call_00280CF0, 0x00281530u, combat)) return true;
    cost(c, 9);
    c.f[20] = ld32(frame);
    return kFrame.close(c);
}

// battle_dispatch_phase_00281640(a0 = combate): un cuadro del combate, segun combate::fase. En la fase 0 espera a que terminen las cuatro cargas (sonidos, escenario, efectos y
// escenas); entonces reserva los objetos, le presenta los luchadores al escenario y pasa a la fase 1. Las demas fases son una llamada cada una.
// MOD-HOOK: las fases del combate: kPhases, en el orden de fase_combate. Una fase nueva se agrega al final; con un numero de mas el combate no hace nada en ese cuadro.
// MOD-HOOK: que hay que esperar para empezar a pelear: `pending`. Una carga nueva suma 1 mientras no termine.
bool battle_dispatch_phase_00281640(Cpu &c, std::uint32_t depth) {
    constexpr OriginalFrame kFrame{48u, 0u, 2u};
    struct Phase {
        std::uint32_t update, back;
    };
    // El original los toma de la tabla de saltos dato::tabla_fases_combate.
    static constexpr Phase kPhases[] = {{0u, 0u},  // fase_combate::carga: abajo
                                        {fn::battle_update_00281200, 0x002817C4u},
                                        {fn::battle_phase_bba_scene_0027E360, 0x002817D4u},
                                        {fn::battle_phase_reborn_scene_0027D300, 0x002817E4u},
                                        {fn::battle_phase_win_lose_scene_0027C640, 0x002817F4u},
                                        {fn::battle_phase_event_script_0027C070, 0x00281804u},
                                        {fn::battle_phase_run_end_talk_0027BCB0, 0x00281814u}};
    // La direccion de esa tabla queda de sobra en a1. No se comprobo que nadie la lea (la escena del Big Bang Attack llama a metodos sin pisarla), asi que se pasa igual.
    constexpr std::uint32_t kLeftoverInA1 = dato::tabla_fases_combate;
    constexpr std::uint32_t kLastPhase = fase_combate::charla_fin_carrera;
    constexpr std::uint32_t kTableOfTask = 56u, kStageLoadingMethod = 120u, kEffectsLoadingMethod = 108u;  // metodos: distinto de 0 mientras cargan
    constexpr std::uint32_t kSkipScene = 2230u;       // byte del combate: lo mira battle_phase_bba_scene_0027E360 para terminar la escena; lo prende el tutorial
    constexpr std::uint32_t kHalf2232 = 2232u;        // no se sabe que cuenta
    std::uint64_t &combat = c.r[s0].d[0], &pending = c.r[s1].d[0];
    const auto at = [&](std::uint32_t offset) { return u32(combat) + offset; };

    const std::uint64_t self = c.r[a0].d[0];
    kFrame.open(c);
    combat = self;
    const std::uint32_t phase = ld16(at(combate::fase));
    leave_in_v1(c, phase);
    cost(c, 8);
    if (phase > kLastPhase) {
        cost(c, 5);
        return kFrame.close(c);
    }
    cost(c, 7);
    if (phase != fase_combate::carga) {
        cost(c, 2);
        if (phase == fase_combate::pelea) st8(at(kSkipScene), 0u);
        if (!call_game(c, depth, kPhases[phase].update, kPhases[phase].back, combat, kLeftoverInA1)) return true;
        cost(c, phase == kLastPhase ? 6 : 8);
        return kFrame.close(c);
    }

    // Cuantas cargas faltan.
    const std::uint32_t loading_stage = ld32(at(combate::escenario));
    pending = 0u;
    cost(c, 3);
    if (loading_stage != 0u) {
        cost(c, 4);
        const std::uint32_t loading = ld32(ld32(loading_stage + kTableOfTask) + kStageLoadingMethod);
        if (!call_game(c, depth, loading, 0x00281698u, loading_stage, kLeftoverInA1)) return true;
        cost(c, 2);
        if (c.r[v0].d[0] != 0u) {
            ++pending;
            cost(c, 3);
        }
    }
    cost(c, 2);
    if (!call_game(c, depth, fn::sound_bank_load_step_return_pending_001CC980, 0x00281824u, ld32(at(combate::banco_sonidos)))) return true;
    cost(c, 2);
    if (c.r[v0].d[0] != 0u) {
        cost(c, 2);
        li(c, v0, u32(pending) + 1u);
        if (cut_point(c, 0x002816B0u)) return true;
        ++pending;
        cost(c, 1);
    } else if (cut_point(c, 0x002816B4u)) {
        return true;
    }
    const std::uint32_t effects = ld32(at(combate::gestor_efectos));
    cost(c, 5);
    if (!call_game(c, depth, ld32(ld32(effects + kTableOfTask) + kEffectsLoadingMethod), 0x002816C8u, effects)) return true;
    cost(c, 2);
    if (c.r[v0].d[0] != 0u) {
        ++pending;
        cost(c, 2);
    }
    cost(c, 2);
    if (!call_game(c, depth, fn::cutscene_are_files_loading_001D4EA0, 0x002816E0u, ld32(at(combate::escena)))) return true;
    cost(c, 2);
    if (c.r[v0].d[0] != 0u) {
        ++pending;
        cost(c, 2);
    }
    leave_in_v1(c, pending);
    cost(c, 3);
    if (pending != 0u) {
        cost(c, 5);
        return kFrame.close(c);
    }

    // Todo cargado.
    cost(c, 2);
    if (!call_game(c, depth, fn::battle_reserve_objects_0028FEC0, 0x00281704u, ld32(at(combate::gestor_efectos)))) return true;
    cost(c, 3);
    st16(at(kHalf2232), 0u);
    if (!call_game(c, depth, fn::combat_create_entrance_effects_0027FA90, 0x00281710u, combat)) return true;
    const std::uint32_t stage = ld32(at(combate::escenario));
    cost(c, 3);
    if (stage != 0u) {
        cost(c, 2);
        if (!call_game(c, depth, fn::stage_is_halfword_402_nonzero_00330D60, 0x00281724u, stage)) return true;
        cost(c, 2);
        if (c.r[v0].d[0] != 0u) {
            // El escenario quiere saber quienes pelean.
            struct Side {
                std::uint32_t team, back_self, back_register;
            };
            static constexpr Side kSides[] = {{combate::equipos, 0x00281758u, 0x00281768u}, {combate::equipo_segundo, 0x00281794u, 0x002817A4u}};
            for (std::uint32_t side = 0u; side < 2u; ++side) {
                cost(c, 4);
                const std::uint32_t fighter = active_fighter(c, at(kSides[side].team));
                cost(c, 2);
                if (!call_game(c, depth, fn::return_first_argument_unchanged_002B0C40, kSides[side].back_self, fighter)) return true;
                cost(c, 4);
                const std::uint32_t body = reg(c, v0) + luchador::modelo;
                if (!call_game(c, depth, fn::stage_register_owner_word_1700_in_slot_003315D0, kSides[side].back_register, body, ld32(at(combate::escenario)), side)) return true;
            }
        }
    }
    st32(at(kPhaseClock), 0u);
    const std::uint32_t next_phase = ld16(at(combate::fase)) + 1u;
    leave_in_v1(c, next_phase);
    st16(at(combate::fase), u16(next_phase));
    st16(at(combate::paso), u16(paso_fase_combate::inicio_fase));
    cost(c, 12);
    return kFrame.close(c);
}

// ---- Volver a poner a los luchadores para otra ronda ----

// combat_reset_fighters_for_round_00280420(a0 = combate): en dos vueltas. Primero pone a cada uno en su lugar de salida del escenario, quieto, y corta sus sonidos; despues, con
// todos ya en su lugar, lo gira hacia el rival y lo deja en guardia neutral. Mira al primer luchador del otro equipo aunque ese lado tenga mas.
// MOD-HOOK: donde empieza cada uno: stage_get_fighter_start_position_002AFA30, por escenario y equipo. Todos los de un equipo salen del mismo punto.
bool combat_reset_fighters_for_round_00280420(Cpu &c, std::uint32_t depth) {
    constexpr OriginalFrame kFrame{272u, 0u, 8u, true};
    constexpr std::uint32_t kPassAt = 176u, kTeamAt = 160u, kTarget = 192u, kEye = 208u, kPosition = 224u, kUp = 240u, kStart = 256u;  // en la pila
    constexpr std::uint32_t kPlace = 0u, kPasses = 2u;  // vueltas: la 0 ubica y la 1 gira
    constexpr std::uint32_t kTeams = 2u, kSlots = 16u, kFirstSlot = 0u;
    constexpr std::uint32_t kByte1764 = 1764u;  // del luchador; no se sabe quien lo lee
    constexpr std::uint32_t kAllSounds = 0u, kStopTime = 250u;
    constexpr std::uint32_t kMethod84 = 84u, kModelMethod232 = 232u;  // no se sabe como se llaman
    constexpr Float kBlend{f32(4.0f)};  // cuadros que tarda en pasar a la pose neutral
    std::uint64_t &node = c.r[s0].d[0], &fighter = c.r[s1].d[0], &slot = c.r[s2].d[0], &rival = c.r[s3].d[0], &team = c.r[s4].d[0], &combat = c.r[s5].d[0], &pass = c.r[s6].d[0];
    const auto of = [&](std::uint32_t offset) { return u32(fighter) + offset; };
    const auto team_at = [&](std::uint64_t index) { return u32(combat) + combate::equipos + u32(index) * kTeamBytes; };

    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t frame = kFrame.open(c);
    combat = self;
    const std::uint32_t effects = ld32(u32(combat) + kRivalDirector);
    cost(c, 15);
    if (effects != 0u) {
        cost(c, 2);
        if (!call_game(c, depth, fn::combat_clear_byte_832_and_two_counters_00389770, 0x00280464u, effects)) return true;
    }
    st16(frame + kPassAt, 0u);
    li(c, s7, frame + kPosition + 4u);
    li(c, s8, frame + kPosition + 8u);
    cost(c, 3);
    for (;;) {
        team = 0u;
        pass = ld16(frame + kPassAt);
        cost(c, 4);
        for (;;) {
            cost(c, 10);
            if (!call_game(c, depth, fn::team_get_fighter_raw_0028A550, 0x002804A8u, team_at((team + 1u) % kTeams), kFirstSlot)) return true;
            rival = c.r[v0].d[0];
            slot = 0u;
            st32(frame + kTeamAt, team_at(team));
            cost(c, 10);
            for (;;) {
                cost(c, 3);
                if (!call_game(c, depth, fn::team_get_fighter_0028A510, 0x002804DCu, ld32(frame + kTeamAt), slot)) return true;
                fighter = c.r[v0].d[0];
                cost(c, 3);
                if (fighter != 0u) {
                    cost(c, 2);
                    if (pass == kPlace) {
                        const std::uint32_t has_stage = ld32(u32(combat) + combate::escenario);
                        cost(c, 3);
                        if (has_stage != 0u) {
                            cost(c, 2);
                            if (!call_game(c, depth, fn::mat4_set_identity_00322CE0, 0x0028069Cu, ld32(of(luchador::puntero_nodo)))) return true;
                            const std::uint32_t stage_id = ld16(ld32(u32(combat) + combate::escenario) + tarea_escenario::id_escenario);
                            cost(c, 5);
                            if (!call_game(c, depth, fn::stage_get_fighter_start_position_002AFA30, 0x002806B0u, frame + kStart, stage_id, team)) return true;
                            Guest{&c, depth}.copy128(frame + kStart, ld32(of(luchador::puntero_nodo)) + matriz_de_nodo::traslacion, v1);
                            cost(c, 4);
                            if (cut_point(c, 0x00280500u)) return true;
                        } else {
                            cost(c, 1);
                        }
                        cost(c, 2);
                        if (!call_game(c, depth, fn::fighter_stop_moving_002A6550, 0x00280508u, fighter)) return true;
                        cost(c, 3);
                        st32(of(kExtraFall), 0u);
                        if (!call_game(c, depth, fn::fighter_snap_ground_update_matrices_002A3B70, 0x00280514u, fighter)) return true;
                        cost(c, 4);
                        st8(of(kByte1764), 0u);
                        if (!call_game(c, depth, fn::effect_entries_write_14_enable_bytes_0028D1E0, 0x00280524u, of(luchador::modelo), 1)) return true;
                        const std::uint32_t sounds = ld32(of(luchador::banco_sonidos));
                        cost(c, 3);
                        if (sounds != 0u) {
                            cost(c, 3);
                            if (!call_game(c, depth, fn::stop_entry_001CC730, 0x0028053Cu, sounds, kAllSounds, kStopTime)) return true;
                            cost(c, 2);
                        }
                    } else {
                        cost(c, 2);
                        if (rival != 0u) {
                            // Lo gira hacia el rival mirando solo x y z: la altura de los dos queda en 0 para la cuenta y despues repone la suya.
                            const auto vector = [&](std::uint32_t at, std::uint32_t x, std::uint32_t y, std::uint32_t z) {
                                st32(frame + at, x);
                                st32(frame + at + 4u, y);
                                st32(frame + at + 8u, z);
                                st32(frame + at + 12u, kOne.bits);
                            };
                            const std::uint32_t rival_node = ld32(u32(rival) + luchador::puntero_nodo);
                            node = word(ld32(of(luchador::puntero_nodo)));
                            Guest{&c, depth}.copy128(u32(node) + matriz_de_nodo::traslacion, frame + kPosition, v0);
                            vector(kUp, 0u, negated(kOne).bits, 0u);  // hacia arriba es negativo
                            vector(kTarget, ld32(rival_node + matriz_de_nodo::traslacion), 0u, ld32(rival_node + matriz_de_nodo::traslacion + 8u));
                            vector(kEye, ld32(frame + kPosition), 0u, ld32(frame + kPosition + 8u));
                            cost(c, 41);
                            if (!call_game(c, depth, fn::math_matrix_build_look_direction_basis_00145610, 0x002805F4u, node, frame + kEye, frame + kTarget, frame + kUp)) return true;
                            st32(u32(node) + matriz_de_nodo::traslacion_y, ld32(frame + kPosition + 4u));
                            cost(c, 5);
                            if (!call_game(c, depth, fn::fighter_set_heading_to_0029F790, 0x00280608u, fighter, rival)) return true;
                        }
                        cost(c, 5);
                        if (!call_game(c, depth, fn::fighter_enter_idle_0100_0029DE50, 0x0028061Cu, fighter, 0, kBlend)) return true;
                        cost(c, 2);
                        if (!call_game(c, depth, fn::fighter_refresh_figure_002A69A0, 0x00280624u, fighter)) return true;
                        cost(c, 4);
                        if (!call_game(c, depth, ld32(ld32(of(luchador::tabla_virtual)) + kMethod84), 0x00280634u, fighter)) return true;
                        cost(c, 1);
                    }
                    cost(c, 4);
                    if (!call_game(c, depth, ld32(ld32(of(luchador::tabla_virtual_base_2)) + kModelMethod232), 0x00280648u, of(luchador::modelo))) return true;
                }
                ++slot;
                cost(c, 5);
                if (slot == kSlots) break;
                if (cut_point(c, 0x002804D0u)) return true;
            }
            ++team;
            cost(c, 5);
            if (team == kTeams) break;
            if (cut_point(c, 0x00280480u)) return true;
        }
        const std::uint32_t next_pass = ld16(frame + kPassAt) + 1u;
        st16(frame + kPassAt, u16(next_pass));
        cost(c, 7);
        if (next_pass == kPasses) break;
        if (cut_point(c, 0x00280470u)) return true;
    }
    leave_in_v1(c, 0u);
    cost(c, 14);
    return kFrame.close(c);
}

// ---- El festejo del ganador (estado 9 de la partida) ----

struct VictoryPose {
    static constexpr OriginalFrame kFrame{64u, 0u, 3u};
    // partida::paso en este estado.
    static constexpr std::uint32_t kStepChooseWinner = 0u, kStepScene = 1u, kStepPause = 2u, kStepStartFade = 3u, kStepFade = 4u, kStepLeave = 5u;
    static constexpr std::uint32_t kStory = 1u, kDemonFist = 2u;  // partida::tipo_partida
    static constexpr std::uint32_t kFailMusic = 0u, kWinMusic = 1u;  // combate::voz_final
    // Bytes de la partida. No se encontro quien prende ninguno de los cuatro.
    static constexpr std::uint32_t kFadeNeedsPermission = 428u, kFadeAllowed = 429u, kFadeWaiting = 430u, kSkipPose = 434u;
    static constexpr Float kPauseFrames{f32(30.0f)};
    // La direccion de la tabla de saltos del original queda de sobra en a1. No se comprobo que nadie la lea (los llamados usan metodos sin pisarla), asi que se pasa igual.
    static constexpr std::uint32_t kLeftoverInA1 = dato::tabla_pasos_festejo;

    Cpu &c;
    std::uint32_t depth;

    // Lo que sobrevive a las llamadas (y donde lo busca la traduccion).
    std::uint64_t &first_is_player = c.r[s0].d[0];
    std::uint64_t &winner = c.r[s1].d[0];  // equipo: 0 el primero, 1 el segundo
    std::uint64_t &self = c.r[s2].d[0];    // la partida

    std::uint32_t at(std::uint32_t offset) const { return u32(self) + offset; }
    std::uint32_t combat() const { return ld32(at(partida::combate)); }
    template <class... A> bool call_game(std::uint32_t target, std::uint32_t back, A... values) { return clean::call_game(c, depth, target, back, values...); }

    // Los pasos. Cada uno devuelve false si hubo un corte: hay que salir sin tocar nada mas.

    bool next_step() {
        const std::uint32_t next = ld16(at(partida::paso)) + 1u;
        leave_in_v1(c, next);
        st16(at(partida::paso), u16(next));
        cost(c, 11);
        return true;
    }
    bool wait_for_scene() {
        st32(at(partida::espera), 0u);
        cost(c, 1);
        return next_step();
    }
    bool stay() {
        cost(c, 6);
        return true;
    }
    // El corredor perdio: no hay festejo, sigue el final de la carrera.
    bool go_to_race_end() {
        leave_in_v1(c, paso_partida::fin_carrera);
        st16(at(partida::estado), u16(paso_partida::fin_carrera));
        st16(at(partida::paso), u16(subpaso_partida::inicia_estado));
        st8(at(partida::marca_salida_a_estado_7), 0u);
        cost(c, 11);
        return true;
    }

    // Al luchador en juego de un equipo lo maneja un jugador? En el control de la maquina el metodo da siempre 0; en el del jugador, su valor +76.
    bool is_player(std::uint32_t team, std::uint32_t fighter_back, std::uint32_t method_back) {
        constexpr std::uint32_t kTableOfControl = 56u, kPlayerMethod = 196u;
        if (!call_game(fn::team_get_fighter_0028A510, fighter_back, combat() + combate::equipos + team * kTeamBytes, 0)) return false;
        const std::uint32_t control = ld32(reg(c, v0) + luchador::control);
        cost(c, 5);
        return call_game(ld32(ld32(control + kTableOfControl) + kPlayerMethod), method_back, control);
    }
    // Fija el ganador y la musica, y pasa a esperar la escena. `may_switch`: en ese camino el original salta y ahi el juego puede cambiar de hilo.
    bool celebrate(std::uint32_t back, std::uint64_t team, std::uint32_t music, bool may_switch = false) {
        if (!call_game(fn::match_set_winner_loser_from_teams_0027D160, back, combat(), team, music)) return false;
        cost(c, 2);
        if (may_switch && cut_point(c, 0x00276FD4u)) return false;
        return wait_for_scene();
    }

    // Un duelo: contra la maquina suena la derrota si gano ella; entre dos jugadores, o entre dos maquinas, siempre la victoria.
    bool duel() {
        cost(c, 4);
        if (!is_player(0u, 0x00276EDCu, 0x00276EF0u)) return false;
        first_is_player = c.r[v0].d[0] != 0u;
        cost(c, 5);
        if (!is_player(1u, 0x00276F04u, 0x00276F18u)) return false;
        const bool second_is_player = c.r[v0].d[0] != 0u;
        leave_in_v1(c, second_is_player);
        cost(c, 2);

        if ((first_is_player != 0u) == second_is_player) {
            if (second_is_player) {
                cost(c, 3);
            } else {
                cost(c, 8);
                c.r[a0].d[0] = word(combat());
                if (cut_point(c, 0x002771BCu)) return false;
            }
            cost(c, 3);
            return celebrate(0x002771C8u, winner, kWinMusic, true);
        }
        if (first_is_player != 0u) {
            cost(c, 2);
            if (cut_point(c, 0x00276F20u)) return false;
            cost(c, 11);
            return celebrate(0x00276F4Cu, winner, winner == 0u ? kWinMusic : kFailMusic);
        }
        cost(c, 6);
        if (cut_point(c, 0x00276F2Cu)) return false;
        cost(c, 8);
        return celebrate(0x00276F6Cu, winner, winner == 1u ? kWinMusic : kFailMusic);
    }

    // Corta el sonido y empieza el fundido.
    bool start_fade(std::uint32_t leftover, std::uint32_t sound_back, std::uint32_t game_back, std::uint32_t fade_back) {
        cost(c, 4);
        if (!call_game(fn::combat_stop_stream_and_sound_bank_00281850, sound_back, combat(), leftover, Float{ld32(dato::duracion_fundido_audio_un_tercio)})) return false;
        cost(c, 2);
        if (!call_game(fn::get_game_001363C0, game_back)) return false;
        std::uint32_t tasks = ld32(reg(c, v0) + juego::camara_principal);
        cost(c, 3);
        if (tasks != 0u) {
            tasks += camara::gestor_tareas;
            cost(c, 1);
        }
        cost(c, 6);
        return call_game(fn::screen_fade_start_00188F20, fade_back, screen_fade(combat()), tasks, Float{ld32(dato::paso_fundido_pantalla)});
    }

    // Paso 0. Con kSkipPose, derecho al fundido.
    bool choose_winner() {
        const std::uint32_t skip = ld8(at(kSkipPose));
        cost(c, 3);
        if (skip != 0u) {
            if (!start_fade(kLeftoverInA1, 0x00277144u, 0x0027714Cu, 0x00277174u)) return false;
            leave_in_v1(c, tipo_partida::carrera);
            st16(at(partida::paso), u16(kStepStartFade));
            cost(c, 6);
            if (ld32(at(partida::tipo_partida)) != tipo_partida::carrera) return stay();
            leave_in_v1(c, fin_ronda::gana_equipo_2);
            cost(c, 4);
            return ld32(at(partida::tipo_fin)) == fin_ronda::gana_equipo_2 ? go_to_race_end() : stay();
        }

        const std::uint32_t result = ld32(at(partida::tipo_fin)), kind = ld32(at(partida::tipo_partida));
        winner = result == fin_ronda::gana_equipo_2 ? 1u : 0u;
        cost(c, result == fin_ronda::gana_equipo_2 ? 6 : result == fin_ronda::gana_equipo_1 ? 8 : 9);
        cost(c, 3);
        if (kind == tipo_partida::carrera) {
            leave_in_v1(c, winner);
            cost(c, 3);
            if (winner != 0u) return go_to_race_end();
            cost(c, 4);
            return celebrate(0x002771F4u, 0u, kWinMusic, true);
        }
        cost(c, 3);
        if (kind == kDemonFist || kind == kStory) {  // el jugador es siempre el primer equipo
            cost(c, kind == kDemonFist ? 6 : 9);
            return celebrate(kind == kDemonFist ? 0x00276FACu : 0x00276F8Cu, winner, winner == 0u ? kWinMusic : kFailMusic);
        }
        cost(c, 5);
        if (kind == tipo_partida::duelo) return duel();
        cost(c, 1);  // la demostracion y el tutorial no festejan
        return wait_for_scene();
    }

    // Paso 1: termino la escena?
    bool wait_scene() {
        const std::uint32_t finished = ld8(combat() + combate::fin_escena_victoria);
        leave_in_v1(c, finished);
        cost(c, 4);
        return finished == 0u ? stay() : next_step();
    }

    // Paso 2
    bool pause() {
        const Float waited{fp::ee::add(c.fcr31, ld32(at(partida::espera)), ld32(combat() + combate::dt))};
        const bool waiting = less(c, waited, kPauseFrames);
        st32(at(partida::espera), waited.bits);
        leave_in_v1(c, kPauseFrames.bits);
        leave_in_f0(c, kPauseFrames);
        cost(c, 9);
        return waiting ? stay() : next_step();
    }

    // Paso 3. Si hace falta permiso, avisa que lo espera y lo gasta al recibirlo.
    bool fade_when_allowed() {
        const bool needs_permission = ld8(at(kFadeNeedsPermission)) != 0u;
        cost(c, 4);
        if (needs_permission) {
            const std::uint32_t allowed = ld8(at(kFadeAllowed));
            leave_in_v1(c, allowed);
            cost(c, 3);
            if (allowed == 0u) {
                st8(at(kFadeWaiting), 1u);
                cost(c, 4);
                return stay();
            }
            st8(at(kFadeAllowed), 0u);
            st8(at(kFadeWaiting), 0u);
            cost(c, 3);
        }
        cost(c, 2);
        constexpr std::uint32_t kReady = 1u;  // tambien queda de sobra en a1
        if (!start_fade(kReady, 0x00277084u, 0x0027708Cu, 0x002770B4u)) return false;
        return next_step();
    }

    // Paso 4
    bool fade() {
        cost(c, 6);
        if (!call_game(fn::screen_fade_update_00188AC0, 0x002770DCu, screen_fade(combat()), kLeftoverInA1, Float{ld32(dato::paso_tiempo_combate)})) return false;
        cost(c, 4);
        if (!call_game(fn::screen_fade_is_done_00188A10, 0x002770ECu, screen_fade(combat()))) return false;
        cost(c, 2);
        if (c.r[v0].d[0] == 0u) return stay();
        st8(combat() + combate::fin_escena_victoria, 0u);
        cost(c, 2);
        return next_step();
    }

    // Paso 5: cuando el combate dejo la pose, lo que sigue segun el tipo de partida.
    bool leave_state() {
        const bool still_posing = ld16(combat() + combate::fase) == fase_combate::victoria;
        leave_in_v1(c, still_posing);
        cost(c, 6);
        if (still_posing) return stay();
        cost(c, 2);
        if (!call_game(fn::match_after_result_00276D50, 0x0027712Cu, self, kLeftoverInA1)) return false;
        cost(c, 7);
        return true;
    }
};

// match_state_09_win_or_lose_00276E20(a0 = partida): el estado 9 de la partida, un paso por cuadro (partida::paso): elige al ganador y la musica, espera la escena del festejo y 30
// cuadros mas, funde la pantalla y sigue segun el tipo de partida (match_after_result_00276D50). En la carrera, si gana el segundo equipo, pasa derecho al estado 10.
// MOD-HOOK: que musica suena al final segun el tipo de partida y quien juega: `duel` y `choose_winner` de VictoryPose (kWinMusic o kFailMusic).
// MOD-HOOK: la pausa entre el festejo y el fundido: kPauseFrames (30 cuadros).
bool match_state_09_win_or_lose_00276E20(Cpu &c, std::uint32_t depth) {
    const std::uint64_t self = c.r[a0].d[0];
    VictoryPose::kFrame.open(c);
    VictoryPose pose{c, depth};
    pose.self = self;
    const std::uint32_t step = ld16(pose.at(partida::paso));
    cost(c, 9);
    bool finished = true;
    if (step > VictoryPose::kStepLeave) {
        leave_in_v1(c, step);
        cost(c, 6);
    } else {
        cost(c, 7);
        switch (step) {
        case VictoryPose::kStepChooseWinner: finished = pose.choose_winner(); break;
        case VictoryPose::kStepScene: finished = pose.wait_scene(); break;
        case VictoryPose::kStepPause: finished = pose.pause(); break;
        case VictoryPose::kStepStartFade: finished = pose.fade_when_allowed(); break;
        case VictoryPose::kStepFade: finished = pose.fade(); break;
        default: finished = pose.leave_state(); break;  // kStepLeave
        }
    }
    if (!finished) return true;
    return VictoryPose::kFrame.close(c);
}

// ---- El puntaje de la ronda ----

struct RoundScore {
    // La pila guarda ademas, en `kGlobalBonusAt` y `kNoteBonusAt`, copias de las dos tablas de puntos.
    static constexpr OriginalFrame kFrame{160u, 0u, 7u};
    static constexpr std::uint32_t kGlobalBonusAt = 128u, kNoteBonusAt = 144u;
    static constexpr std::uint32_t kWorst = 5u;  // una nota o un parcial va de 0 (el mejor) a 5 (el peor)
    // El resultado: los campos que escribe esta funcion.
    static constexpr std::uint32_t kResultTwelve = 6u, kResultField68 = 8u, kResultAttack = 10u, kResultDefense = 12u, kResultStyle = 14u, kResultGlobal = 16u;
    static constexpr std::uint32_t kField68 = 68u;  // del registro: no se sabe que cuenta; pasa tal cual al resultado
    static constexpr std::uint32_t kResultPoints = 20u, kResultCosmo = 28u, kResultGauge = 32u;

    Guest g;
    Cpu &c = *g.c;
    std::uint32_t frame = 0u;

    // Lo que sobrevive a las llamadas (y donde lo busca la traduccion).
    std::uint64_t &attack = c.r[s0].d[0], &defense = c.r[s1].d[0], &style = c.r[a3].d[0];  // las tres notas
    std::uint64_t &hit_partial = c.r[s0].d[0], &blocked_partial = c.r[s1].d[0], &cosmo_partial = c.r[s2].d[0];        // parciales de la primera
    std::uint64_t &revived_partial = c.r[s1].d[0], &damage_partial = c.r[s2].d[0], &guard_partial = c.r[s6].d[0];     // y de la segunda
    std::uint64_t &contacts = c.r[s5].d[0], &just_guard_partial = c.r[s5].d[0];
    std::uint64_t &result = c.r[s3].d[0], &record = c.r[s4].d[0];

    std::uint32_t of(std::uint32_t offset) const { return u32(record) + offset; }
    std::uint32_t out(std::uint32_t offset) const { return u32(result) + offset; }
    std::uint32_t count(std::uint32_t offset) const { return ld16(of(offset)); }

    // Un entero de 16 bits como decimal.
    Float number(std::uint64_t value) {
        g.cycles(3);
        return Guest::from_int(u32(value));
    }

    // Los pasos. Cada uno devuelve false si hubo un corte: hay que salir sin tocar nada mas.

    // Un parcial: cuantos de los cinco umbrales de la tabla son mayores que el valor (cuanto mas alto el valor, mejor).
    bool rate_count(std::uint32_t value, std::uint32_t limits, std::uint32_t back) {
        return call_game(c, g.depth, fn::count_leading_thresholds_above_value_003B54D0, back, value, limits);
    }
    bool rate_share(Float share, std::uint32_t limits, std::uint32_t back) {
        return call_game(c, g.depth, fn::count_leading_thresholds_above_value_003B5480, back, limits, share);
    }
    std::uint64_t rated() const { return c.r[v0].d[0] & 0xFFFFu; }

    // Una nota: cuantos de los cinco limites de la tabla son menores que la suma. Tres registros llevan la cuenta por si el hilo cambia entre dos vueltas.
    struct Registers {
        int limit, step, sum;
    };
    bool grade(std::uint32_t sum, std::uint32_t limits, std::uint32_t next_step, const Registers &at, std::uint32_t &note) {
        c.r[at.sum].d[0] = sum;
        c.r[at.step].d[0] = 0u;
        for (note = 0u;;) {
            const bool over = ld16(limits + 2u * note) < sum;
            g.cycles(4);
            if (!over) {
                g.cycles(2);
                return true;
            }
            ++note;
            g.cycles(4);
            if (note == kWorst) {
                g.cycles(1);
                return true;
            }
            c.r[at.step].d[0] = note;
            c.r[at.limit].d[0] = word(limits + 2u * note);
            if (cut_point(c, next_step)) return false;
        }
    }
    static constexpr Registers kFirstNotes{a0, a1, v1}, kGlobalNote{a1, a2, a0};

    // Primera nota, el ataque: cosmo que quedo, golpes que el rival cubrio, mejor serie y mejor golpe.
    bool rate_attack() {
        const bool cosmo_counts = count(resultado_ronda_combate::ultimo_ataque) != 0u;
        g.cycles(3);
        if (cosmo_counts) {
            const std::uint32_t cosmo = to_u16_points(c, g.read_float(of(resultado_ronda_combate::cosmo)));
            g.cycles(4);
            if (!rate_count(cosmo, dato::puntaje_cosmo, 0x003B442Cu)) return false;
            cosmo_partial = rated();
            g.cycles(1);
        } else {
            cosmo_partial = 0u;
            g.cycles(2);
        }

        const std::uint32_t blocked = count(resultado_ronda_combate::golpes_cubiertos_por_rival);
        const Float total = Guest::from_int(count(resultado_ronda_combate::golpes_acertados) + blocked);
        Float share = kZero;
        g.cycles(11);
        const bool no_hits = equal(c, kZero, total);
        g.cycles(2);
        if (!no_hits) {
            share = g.div(number(blocked), total);
            g.cycles(4);
        }
        g.cycles(3);
        if (!rate_share(share, dato::puntaje_golpes_cubiertos, 0x003B44B0u)) return false;
        blocked_partial = rated();
        g.cycles(5);
        if (!rate_count(count(resultado_ronda_combate::mejor_serie), dato::puntaje_mejor_serie, 0x003B44C4u)) return false;
        const Float strongest = g.read_float(of(resultado_ronda_combate::mejor_golpe));
        hit_partial = rated();
        const std::uint32_t hit = to_u16_points(c, strongest);
        g.cycles(5);
        if (!rate_count(hit, dato::puntaje_mejor_golpe, 0x003B451Cu)) return false;
        const std::uint64_t strength_partial = rated();

        g.cycles(18);
        Float sum = g.add(number(cosmo_partial), number(blocked_partial));
        sum = g.add(number(hit_partial), sum);
        sum = g.add(number(strength_partial), sum);
        std::uint32_t note = 0u;
        if (!grade(fp::cvt_w_s(sum.bits) & 0xFFFFu, dato::limites_nota_ataque, 0x003B4604u, kFirstNotes, note)) return false;
        attack = note;
        return true;
    }

    // Segunda nota, la defensa: danio recibido, resurrecciones (valen doble), golpes cubiertos, guardias justas y ataques esquivados.
    bool rate_defense() {
        constexpr std::uint32_t kInterruptedRevived = 3u;  // si la historia corto la pelea, estos dos parciales son fijos (el del danio, el peor)
        constexpr Float kTwo{f32(2.0f)};
        const auto defended = [&] { return count(resultado_ronda_combate::golpes_cubiertos) + count(resultado_ronda_combate::guardias_justas); };
        contacts = (count(resultado_ronda_combate::golpes_recibidos) + defended()) & 0xFFFFu;
        g.cycles(11);
        if (!call_game(c, g.depth, fn::count_leading_u16_below_value_003B5430, 0x003B465Cu, count(resultado_ronda_combate::danio_recibido), dato::puntaje_danio_recibido)) return false;
        damage_partial = rated();
        revived_partial = std::min(count(resultado_ronda_combate::veces_resucitado), kWorst);
        g.cycles(9);

        const Float all = Guest::from_int(u32(contacts));
        if (contacts != 0u) {
            g.cycles(16);
            if (!rate_share(g.div(Guest::from_int(defended()), all), dato::puntaje_golpes_defendidos, 0x003B46E4u)) return false;
            guard_partial = rated();
            g.cycles(22);
            if (!rate_share(g.div(Guest::from_int(count(resultado_ronda_combate::guardias_justas)), all), dato::puntaje_guardias_justas, 0x003B4778u)) return false;
            just_guard_partial = rated();
            g.cycles(2);
        } else {  // no lo tocaron: el peor parcial en los dos
            guard_partial = kWorst;
            just_guard_partial = kWorst;
            g.cycles(4);
        }

        const std::uint32_t attacks = count(resultado_ronda_combate::ataques_del_rival);
        std::uint64_t dodge_partial = kWorst;
        g.cycles(3);
        if (attacks != 0u) {
            g.cycles(20);
            const Float landed = g.div(Guest::from_int(count(resultado_ronda_combate::golpes_recibidos)), Guest::from_int(attacks));
            if (!rate_share(g.sub(kOne, landed), dato::puntaje_ataques_esquivados, 0x003B4818u)) return false;
            dodge_partial = rated();
            g.cycles(2);
        } else {
            g.cycles(1);
        }
        g.cycles(4);
        if (ld8(of(resultado_ronda_combate::pelea_interrumpida)) != 0u) {
            revived_partial = kInterruptedRevived;
            damage_partial = kWorst;
            g.cycles(2);
        }

        g.cycles(25);
        const Float revived = number(revived_partial), damage = number(damage_partial);
        Float sum = g.mul_add(damage, kTwo, revived);
        sum = g.add(number(guard_partial), sum);
        sum = g.add(number(just_guard_partial), sum);
        sum = g.add(number(dodge_partial), sum);
        std::uint32_t note = 0u;
        if (!grade(fp::cvt_w_s(sum.bits) & 0xFFFFu, dato::limites_nota_defensa, 0x003B4968u, kFirstNotes, note)) return false;
        defense = note;
        return true;
    }

    // Tercera nota, el estilo (combat_rate_fighting_style_003B4C50), y la global, con la suma de las tres.
    bool rate_global(std::uint32_t &note) {
        g.cycles(3);
        if (!call_game(c, g.depth, fn::combat_rate_fighting_style_003B4C50, 0x003B49A0u, record)) return false;
        style = rated();
        g.cycles(6);
        Float sum = g.add(number(attack), number(defense));
        sum = g.add(number(style), sum);
        const std::uint32_t notes = to_u16_points(c, sum);
        g.cycles(5);
        return grade(notes, dato::limites_nota_global, 0x003B4A88u, kGlobalNote, note);
    }

    // Copia a la pila una tabla de puntos, de a dos valores. Tres registros llevan la cuenta por si el hilo cambia entre dos vueltas.
    struct CopyRegisters {
        int from, to, left;
    };
    bool copy_bonus(std::uint32_t from, std::uint32_t to, std::uint32_t next_step, const CopyRegisters &at) {
        constexpr std::uint32_t kPairs = 3u;
        for (std::uint32_t left = kPairs;;) {
            const std::uint32_t first = ld16(from), second = ld16(from + 2u);
            st16(to, u16(first));
            st16(to + 2u, u16(second));
            from += 4u;
            to += 4u;
            --left;
            g.cycles(8);
            if (left == 0u) return true;
            c.r[at.from].d[0] = word(from);
            c.r[at.to].d[0] = word(to);
            c.r[at.left].d[0] = left;
            if (cut_point(c, next_step)) return false;
        }
    }
    void add_points(std::uint32_t points) {
        const std::uint32_t total = ld32(out(kResultPoints)) + points;
        leave_in_v1(c, word(total));
        st32(out(kResultPoints), total);
    }

    // El resultado: una letra por nota, y los puntos: los que junto en la pelea mas un premio por cada nota.
    bool write_result(std::uint32_t global) {
        constexpr std::uint32_t kTwelve = 12u;  // no se sabe que es
        const std::uint32_t attack_at = 2u * u32(attack), defense_at = 2u * u32(defense), style_at = 2u * u32(style), global_at = 2u * global;
        const auto letter = [](std::uint32_t at) { return ld16(dato::codigos_de_nota + at); };
        st16(out(kResultTwelve), u16(kTwelve));
        const Float cosmo = g.read_float(of(resultado_ronda_combate::cosmo));
        st16(out(kResultField68), u16(count(kField68)));
        st16(out(kResultAttack), letter(attack_at));
        st16(out(kResultDefense), letter(defense_at));
        st16(out(kResultStyle), letter(style_at));
        const Float gauge = Guest::from_int(count(resultado_ronda_combate::medidor));
        st16(out(kResultGlobal), letter(global_at));
        g.write_float(out(kResultCosmo), cosmo);
        g.write_float(out(kResultGauge), gauge);
        leave_in_f0(c, gauge);
        st32(out(kResultPoints), 0u);
        add_points(ld32(of(resultado_ronda_combate::puntos)));
        g.cycles(43);

        // Lo que falta sumar, donde lo busca la traduccion.
        c.r[a2].d[0] = word(attack_at);
        c.r[a1].d[0] = word(defense_at);
        c.r[a0].d[0] = word(style_at);
        leave_in_v1(c, word(global_at));
        if (!copy_bonus(dato::puntos_por_nota, frame + kNoteBonusAt, 0x003B4B7Cu, {t3, t2, t1})) return false;
        const std::uint32_t attack_bonus = ld16(frame + kNoteBonusAt + attack_at), defense_bonus = ld16(frame + kNoteBonusAt + defense_at);
        const std::uint32_t style_bonus = ld16(frame + kNoteBonusAt + style_at);
        add_points(attack_bonus);
        add_points(defense_bonus);
        add_points(style_bonus);
        g.cycles(19);
        leave_in_v1(c, word(global_at));
        if (!copy_bonus(dato::puntos_por_nota_global, frame + kGlobalBonusAt, 0x003B4BE8u, {t0, a3, a2})) return false;
        add_points(ld16(frame + kGlobalBonusAt + global_at));
        g.cycles(5);
        return true;
    }
};

// combat_compute_round_result_scores_003B4390(a0 = registro de la pelea del luchador, a2 = resultado de la partida): califica la ronda con tres notas (ataque, defensa y estilo)
// y una global. Cada nota suma parciales de 0 (el mejor) a 5 (el peor), asi que menos es mejor. Con el registro apagado (byte +0) no hace nada.
// MOD-HOOK: que tan dificil es cada parcial: las tablas dato::puntaje_* (cinco escalones cada una).
// MOD-HOOK: que suma da cada nota: dato::limites_nota_ataque, dato::limites_nota_defensa y dato::limites_nota_global.
// MOD-HOOK: los puntos que da cada nota: dato::puntos_por_nota (30 a 1) y dato::puntos_por_nota_global (500 a 10).
bool combat_compute_round_result_scores_003B4390(Cpu &c, std::uint32_t depth) {
    const std::uint64_t record = c.r[a0].d[0], result = c.r[a2].d[0];
    const std::uint32_t frame = RoundScore::kFrame.open(c), active = ld8(u32(record));
    RoundScore score{Guest{&c, depth}};
    score.frame = frame;
    score.record = record;
    score.result = result;
    leave_in_v1(c, active);
    cost(c, 13);
    if (active != 0u) {
        std::uint32_t global = 0u;
        if (!score.rate_attack()) return true;
        if (!score.rate_defense()) return true;
        if (!score.rate_global(global)) return true;
        if (!score.write_result(global)) return true;
    }
    cost(c, 10);
    return RoundScore::kFrame.close(c);
}

// ---- La carga de la partida (estado 1 de la partida) ----

struct MatchLoad {
    static constexpr OriginalFrame kFrame{160u, 0u, 8u};
    static constexpr std::uint32_t kGreetedAt = 156u;  // en la pila: un byte por equipo, si ya se marco a uno de los suyos
    // partida::paso en este estado. Los demas no hacen nada.
    static constexpr std::uint32_t kTalk = 0u, kWaitTalk = 1u, kStage = 2u, kWaitStage = 3u, kFighter = 10u, kWaitFighter = 11u, kReleaseBuffers = 12u, kEndTalk = 20u, kDropTalk = 21u, kLeave = 22u;
    static constexpr std::uint32_t kMaxFighters = 32u, kNobody = 255u, kParticipantBytes = 448u;
    static constexpr std::uint32_t kFighters = 160u;     // de la partida: puntero al luchador de cada participante
    static constexpr std::uint32_t kTexturePair = 1152u;  // del combate: sus dos texturas de 256 x 256 (combat_create_texture_pair_00282AE0), que usan la charla y cada luchador
    static constexpr std::uint32_t kLoadPending = 452u;  // del luchador: palabra; con 0 todavia usa los datos con los que se cargo
    static constexpr std::uint32_t kFirstTwin = 29u, kAfterTwins = 38u;  // los personajes 29 a 37 solo se comparten con uno igual
    static constexpr Float kFull{f32(200.0f)}, kTwoTo31{0x4F000000u};

    Cpu &c;
    std::uint32_t depth, frame;

    // Lo que sobrevive a las llamadas (y donde lo busca la traduccion).
    std::uint64_t &made = c.r[s0].d[0];       // lo recien creado
    std::uint64_t &look = c.r[s1].d[0];       // el personaje cuyo aspecto se busca entre los ya creados
    std::uint64_t &earlier = c.r[s2].d[0];    // el participante anterior que se mira
    std::uint64_t &shared = c.r[s3].d[0];     // 1: ya tomo todo de otro igual
    std::uint64_t &character = c.r[s4].d[0];
    std::uint64_t &self = c.r[s5].d[0];       // la partida
    std::uint64_t &source = c.r[s6].d[0];     // el luchador del que se copian los modelos, o 0
    std::uint64_t &earlier_at = c.r[s7].d[0];

    std::uint32_t at(std::uint32_t field) const { return u32(self) + field; }
    std::uint32_t get(std::uint32_t field) const { return ld32(at(field)); }
    std::uint32_t combat(std::uint32_t field) const { return ld32(get(partida::combate) + field); }
    std::uint32_t turn() const { return ld16(at(partida::participantes + configuracion_partida::participante_a_cargar)); }
    std::uint32_t fighter_at(std::uint32_t index) const { return at(kFighters + 4u * index); }
    std::uint32_t fighter() const { return ld32(fighter_at(turn())); }
    std::uint32_t setting(std::uint32_t field) const { return at(partida::participantes + turn() * kParticipantBytes + field); }
    std::uint64_t answer() const { return c.r[v0].d[0]; }
    static std::uint32_t method(std::uint32_t object, std::uint32_t table, std::uint32_t which) { return ld32(ld32(object + table) + which); }

    // Todo lo que devuelve bool: false = una llamada no volvio o hubo un corte, hay que salir sin tocar nada.
    template <class... A> bool ask(int cycles, std::uint32_t target, std::uint32_t back, A... values) {
        cost(c, cycles);
        return call_game(c, depth, target, back, values...);
    }
    bool jump(std::uint32_t resume) { return !cut_point(c, resume); }  // saltos del original donde el juego puede cortar
    bool stay() {
        cost(c, 11);
        return true;
    }
    bool leave_with(int cycles) {
        cost(c, cycles + 12);
        return true;
    }
    void advance(std::uint32_t steps = 1u) {
        const std::uint32_t next = ld16(at(partida::paso)) + steps;
        leave_in_v1(c, next);
        st16(at(partida::paso), u16(next));
    }
    bool go_to(std::uint32_t step, int cycles) {
        leave_in_v1(c, step);
        st16(at(partida::paso), u16(step));
        return leave_with(cycles);
    }
    void next_participant() { st16(at(partida::participantes + configuracion_partida::participante_a_cargar), u16(turn() + 1u)); }
    // Reserva memoria y, si hay, construye el objeto. Queda en `made`.
    template <class... A> bool make(std::uint32_t bytes, std::uint32_t back, int cycles, std::uint32_t construct, std::uint32_t construct_back, A... values) {
        if (!ask(2, fn::operator_new_00100590, back, bytes)) return false;
        made = answer();
        cost(c, 2);
        return made == 0u || ask(cycles, construct, construct_back, made, values...);
    }

    // Paso 0: con charla en este escenario, espera los sonidos y la empieza a cargar; sin charla, derecho al escenario.
    bool start_talk() {
        constexpr std::uint32_t kTalkBytes = 152u;
        const std::uint32_t talks = ld8(dato::es_pelea_comun_por_escenario + ld16(at(partida::escenario)));
        cost(c, 7);
        if (talks == 0u) {
            if (!ask(2, fn::copy_loading_flag_003BD480, 0x00279520u) || !ask(3, fn::scene_set_global_word_80_and_flag_65_003BD430, 0x0027952Cu, combat(kTexturePair))) return false;
            advance(kStage - kTalk);
            cost(c, 4);
            if (!jump(0x00279510u)) return false;
            return leave_with(0);
        }
        if (!ask(3, fn::sound_bank_load_step_return_pending_001CC980, 0x00279294u, combat(combate::banco_sonidos))) return false;
        cost(c, 2);
        if (answer() != 0u) return stay();
        if (!ask(2, fn::get_game_001363C0, 0x002792A4u)) return false;
        st8(u32(answer()) + juego::carga_en_curso, 0u);
        cost(c, 1);
        if (!make(kTalkBytes, 0x002792B0u, 2, fn::loading_screen_construct_001DAB10, 0x002792C0u)) return false;
        st32(at(partida::tarea_charla), u32(made));
        if (!ask(10, fn::loading_screen_open_001DA960, 0x002792E8u, get(partida::tarea_charla), ld16(at(partida::id_charla_1)), 0, ld16(at(partida::id_charla_2)), 0,
                 combat(combate::banco_sonidos), combat(kTexturePair)))
            return false;
        if (!ask(3, fn::task_add_child_00137320, 0x002792F4u, self, get(partida::tarea_charla))) return false;
        advance();
        return leave_with(4);
    }
    // Paso 1: cuando la charla ya se puede mostrar, sigue con el escenario en el mismo cuadro.
    bool wait_talk() {
        if (!ask(2, fn::combat_word_144_is_unset_or_nonzero_001DA700, 0x0027930Cu, get(partida::tarea_charla))) return false;
        cost(c, 2);
        if (answer() == 0u) return stay();
        advance();
        cost(c, 3);
        return load_stage();
    }
    // Paso 2: crea el escenario y le dice cual es. Sigue en el mismo cuadro.
    bool load_stage() {
        constexpr std::uint32_t kStageBytes = 496u;
        if (!make(kStageBytes, 0x00279328u, 2, fn::construct_002AF3A0, 0x00279338u)) return false;
        st32(at(partida::objeto_escenario), u32(made));
        if (!ask(4, fn::set_value_002AF360, 0x00279348u, get(partida::objeto_escenario), ld16(at(partida::escenario)))) return false;
        advance();
        cost(c, 3);
        return wait_stage();
    }
    // Paso 3: espera que termine de cargar.
    bool wait_stage() {
        constexpr std::uint32_t kStageIsLoading = 120u;
        const std::uint32_t stage = get(partida::objeto_escenario);
        if (!ask(5, method(stage, tarea_escenario::tabla_virtual, kStageIsLoading), 0x00279368u, stage)) return false;
        cost(c, 2);
        return answer() != 0u ? stay() : go_to(kFighter, 3);
    }

    // Paso 10: crea al participante que toca, salteando los lugares libres. Despues del ultimo, cierra la charla o termina.
    bool next_fighter() {
        st8(frame + kGreetedAt, 0u);
        st8(frame + kGreetedAt + 1u, 0u);
        cost(c, 2);
        for (;;) {
            const std::uint32_t index = turn();
            cost(c, 4);
            if (index >= kMaxFighters) return get(partida::tarea_charla) != 0u ? go_to(kEndTalk, 6) : go_to(kLeave, 6);
            character = ld16(setting(configuracion_partida::personaje));
            cost(c, 8);
            if (character != kNobody) return create_fighter();
            next_participant();
            cost(c, 6);
            if (!jump(0x00279384u)) return false;
        }
    }
    bool create_fighter() {
        constexpr std::uint32_t kFighterBytes = 17920u, kSharedTexturePair = 1712u, kEnabled = 1708u;
        if (!make(kFighterBytes, 0x00279544u, 3, fn::fighter_construct_002A8C00, 0x00279944u, 1)) return false;
        if (made != 0u) {
            cost(c, 2);
            if (!jump(0x00279550u)) return false;
        } else {
            cost(c, 1);
        }
        shared = 0u;
        st32(fighter_at(turn()), u32(made));
        const std::uint32_t pair = combat(kTexturePair), one = fighter();
        st32(one + kSharedTexturePair, pair);
        st8(one + kEnabled, 1u);
        source = 0u;
        cost(c, 17);
        const std::uint32_t index = turn();
        if (index != 0u && !find_twin(index)) return false;
        cost(c, 3);
        if (shared == 0u && !load_models()) return false;
        return apply_settings();
    }
    // Busca entre los anteriores uno del que tomar los modelos: de los personajes 29 a 37, uno igual (`shared`); de los demas, uno con el mismo aspecto (`source`).
    bool find_twin(std::uint32_t index) {
        look = character;
        const bool exact = look >= kFirstTwin && look < kAfterTwins;
        cost(c, look < kFirstTwin ? 6 : exact ? 13 : 9);
        li(c, a0, index);
        if (exact) return jump(0x002795B8u) && find_same(index);
        return jump(0x00279630u) && find_look();
    }
    bool find_same(std::uint32_t index) {
        constexpr std::uint32_t kShareWith = 376u;
        leave_in_v1(c, index);
        cost(c, 4);
        for (std::uint32_t other = 0u;;) {
            li(c, a2, other);
            const std::uint32_t before = ld32(fighter_at(other));
            cost(c, 7);
            if (ld16(before + luchador::id_personaje) == character) {
                const std::uint32_t one = ld32(fighter_at(index));
                shared = 1u;
                if (!ask(8, method(one, luchador::tabla_virtual, kShareWith), 0x00279604u, one, before)) return false;
                break;
            }
            li(c, a2, ++other);
            cost(c, 5);
            if (other == index) break;
            if (!jump(0x002795C8u)) return false;
        }
        cost(c, 2);
        return true;
    }
    bool find_look() {
        cost(c, 4);
        for (earlier = 0u;;) {
            earlier_at = word(fighter_at(u32(earlier)));
            if (!ask(7, fn::character_base_id_with_sagittarius_as_seiya_001D8700, 0x0027965Cu, ld16(ld32(u32(earlier_at)) + luchador::id_personaje))) return false;
            made = answer() & 0xFFFFu;
            if (!ask(3, fn::character_base_id_with_sagittarius_as_seiya_001D8700, 0x00279668u, look)) return false;
            cost(c, 3);
            if (made == (answer() & 0xFFFFu)) {
                source = word(ld32(u32(earlier_at)));
                cost(c, 2);
                return true;
            }
            ++earlier;
            cost(c, 6);
            if (earlier >= turn()) return true;
            if (!jump(0x00279640u)) return false;
        }
    }
    // Los modelos de quien no los comparte: de `source`, o propios. Con charla, marca al primero de cada equipo.
    bool load_models() {
        constexpr std::uint32_t kField1088 = 400u, kBigBangSlot = 402u;  // del participante
        constexpr std::uint32_t kFighterField1088 = 1088u;
        const std::uint32_t talks = ld8(dato::es_pelea_comun_por_escenario + ld16(at(partida::escenario)));
        cost(c, 12);
        if (talks != 0u) {
            const std::uint32_t greeted = frame + ld16(setting(configuracion_partida::equipo)) + kGreetedAt;
            const bool first = ld8(greeted) == 0u;
            cost(c, 6);
            if (first) {
                st8(greeted, 1u);
                if (!ask(7, fn::match_set_flag_byte_1697_003318A0, 0x00279708u, fighter() + luchador::modelo)) return false;
            }
        }
        st16(fighter() + kFighterField1088, ld16(setting(kField1088)));
        if (!ask(21, fn::fighter_start_loading_002A8950, 0x0027975Cu, fighter(), character, ld16(setting(kBigBangSlot)))) return false;
        cost(c, 2);
        if (source == 0u) {
            if (!ask(5, fn::fighter_create_resource_load_objects_002A85D0, 0x00279974u, fighter())) return false;
            cost(c, 2);
            return jump(0x00279780u);
        }
        if (!ask(6, fn::fighter_create_load_objects_from_rival_002A8330, 0x0027977Cu, fighter(), source)) return false;
        cost(c, 1);
        return true;
    }
    // Lo que eligio la partida para el participante. La vida maxima queda entre 0 y 200; la inicial solo tiene tope: una negativa pasa.
    bool apply_settings() {
        constexpr std::uint32_t kStatus = 16u, kField16522 = 416u, kEffectBytes = 428u;  // del participante
        constexpr std::uint32_t kFighterField16522 = 16522u;
        constexpr std::uint32_t kFighterEffectBytes = 17760u;  // seis bytes: los efectos de estado con los que empieza (los pone fighter_status_set_effects_from_bits_002A7940)
        if (!ask(11, fn::fighter_status_copy_gauge_fields_002B4850, 0x002797ACu, fighter() + luchador::estado, setting(kStatus))) return false;
        Float most{ld32(setting(configuracion_partida::vida_maxima))};
        cost(c, 19);
        if (less(c, most, kZero)) {
            most = kZero;
            cost(c, 2);
        }
        if (!less_or_equal(c, most, kFull)) {
            most = kFull;
            cost(c, 2);
        }
        st32(fighter() + luchador::estado_vida_max, most.bits);
        Float life{ld32(setting(configuracion_partida::vida_inicial))};
        cost(c, 15);
        if (!less_or_equal(c, life, kFull)) {
            life = kFull;
            cost(c, 1);
        }
        st32(fighter() + luchador::estado_vida, life.bits);

        // De decimal a entero sin signo, en dos partes; quedan los 16 bits de abajo.
        Float amount{ld32(setting(kField16522))};
        const bool huge = less_or_equal(c, kTwoTo31, amount);
        cost(c, huge ? 19 : 16);
        if (huge) amount = Float{fp::ee::sub(c.fcr31, amount.bits, kTwoTo31.bits)};
        const std::uint32_t whole = fp::cvt_w_s(amount.bits);
        leave_in_f0(c, Float{whole});
        const std::uint32_t one = fighter(), chosen = setting(kEffectBytes);
        st16(one + kFighterField16522, u16(whole));
        for (std::uint32_t i = 0u; i < 6u; ++i) st8(one + kFighterEffectBytes + i, ld8(chosen + i));
        advance();
        leave_in_v1(c, 0u);
        cost(c, 37);
        if (!jump(0x002793E8u)) return false;
        return leave_with(4);
    }

    // Paso 11: espera que el luchador termine de cargar.
    bool wait_fighter() {
        constexpr std::uint32_t kIsLoading = 380u;
        made = word(fighter());
        if (!ask(8, method(u32(made), luchador::tabla_virtual, kIsLoading), 0x00279418u, made)) return false;
        cost(c, 3);
        if ((answer() & 0xFFu) != 0u) {
            const std::uint32_t ready = ld32(u32(made) + kLoadPending);
            leave_in_v1(c, ready);
            cost(c, 3);
            if (ready == 0u) return stay();
            cost(c, 2);
        }
        advance();
        cost(c, 4);
        if (!jump(0x00279510u)) return false;
        return leave_with(0);
    }
    // Paso 12: suelta los datos con los que se cargo, si los sigue usando, y pasa al siguiente.
    bool release_buffers() {
        constexpr std::uint32_t kModelMethod = 44u, kModelArgument = 32u;
        const std::uint32_t one = fighter();
        cost(c, 8);
        if (ld32(one + kLoadPending) == 0u) {
            if (!ask(8, fn::release_buffers_00157E90, 0x002799B0u, one + luchador::modelo, 1, 0, 1, 0, 1, 0)) return false;
            const std::uint32_t same = fighter();
            if (!ask(9, method(same, luchador::tabla_virtual_base_2, kModelMethod), 0x002799D4u, same + luchador::modelo, kModelArgument)) return false;
            li(c, a0, turn());
            cost(c, 2);
            if (!jump(0x0027945Cu)) return false;
        } else {
            cost(c, 1);
        }
        next_participant();
        return go_to(kFighter, 5);
    }

    // Paso 20: cuando la charla termino, le pide que se cierre.
    bool end_talk() {
        constexpr std::uint32_t kClose = 1000u;  // el paso con el que la charla empieza a cerrarse
        if (!ask(2, fn::is_field_144_minus_one_or_two_001DA6D0, 0x00279478u, get(partida::tarea_charla))) return false;
        cost(c, 2);
        if (answer() == 0u) return stay();
        st16(get(partida::tarea_charla), u16(kClose));
        advance();
        return leave_with(7);
    }
    // Paso 21: cuando se cerro, la destruye y termina en el mismo cuadro.
    bool drop_talk() {
        constexpr std::uint32_t kTaskState = 48u, kFinished = 4u, kTaskTable = 56u, kDestroy = 44u;
        const std::uint32_t talk = get(partida::tarea_charla);
        leave_in_v1(c, kFinished);
        cost(c, 5);
        if (ld32(talk + kTaskState) != kFinished) return stay();
        cost(c, 2);
        if (talk != 0u && !ask(4, method(talk, kTaskTable, kDestroy), 0x002794C8u, talk, 1)) return false;
        st32(at(partida::tarea_charla), 0u);
        made = 1u;
        if (!ask(3, fn::get_game_001363C0, 0x002794D4u)) return false;
        st8(u32(answer()) + juego::carga_en_curso, 1u);
        advance();
        cost(c, 4);
        return leave_state();
    }
    // Paso 22: una demostracion y una carrera van a la presentacion; las demas cargan antes el estado 2.
    bool leave_state() {
        const std::uint32_t kind = get(partida::tipo_partida);
        const bool straight = kind == tipo_partida::demostracion || kind == tipo_partida::carrera;
        const std::uint32_t next = straight ? paso_partida::presentacion : paso_partida::presentacion_luchadores;
        leave_in_v1(c, next);
        st16(at(partida::estado), u16(next));
        st16(at(partida::paso), u16(subpaso_partida::inicia_estado));
        st8(at(partida::marca_salida_a_estado_7), 0u);
        cost(c, kind == tipo_partida::demostracion ? 9 : straight ? 12 : 11);
        if (straight && !jump(0x00279510u)) return false;
        return leave_with(0);
    }
};

// match_state_01_load_002791C0(a0 = partida): el estado 1 de la partida, un paso (partida::paso) por cuadro: la charla previa si el escenario tiene, el escenario, y los hasta 32 participantes
// de a uno. Quien repite el aspecto de uno anterior toma sus modelos. Al terminar sigue el estado 2, o el 3 en una demostracion o una carrera.
// MOD-HOOK: que escenarios son de pelea comun y cuales de la carrera: la tabla dato::es_pelea_comun_por_escenario. MOD-HOOK: con cuanta vida empieza cada uno, hasta 200: `apply_settings`.
// MOD-HOOK: quien puede compartir los modelos de otro: `find_twin`.
bool match_state_01_load_002791C0(Cpu &c, std::uint32_t depth) {
    const std::uint64_t self = c.r[a0].d[0];
    MatchLoad load{c, depth, MatchLoad::kFrame.open(c)};
    load.self = self;
    const auto run = [&](int cycles, bool (MatchLoad::*part)()) {
        cost(c, cycles);
        return (load.*part)();
    };
    bool finished = true;
    switch (ld16(load.at(partida::paso))) {  // el original compara de 22 para abajo: por eso cada paso cuesta distinto
    case MatchLoad::kLeave: finished = run(15, &MatchLoad::leave_state); break;
    case MatchLoad::kDropTalk: finished = run(18, &MatchLoad::drop_talk); break;
    case MatchLoad::kEndTalk: finished = run(21, &MatchLoad::end_talk); break;
    case MatchLoad::kReleaseBuffers: finished = run(24, &MatchLoad::release_buffers); break;
    case MatchLoad::kWaitFighter: finished = run(27, &MatchLoad::wait_fighter); break;
    case MatchLoad::kFighter: finished = run(30, &MatchLoad::next_fighter); break;
    case MatchLoad::kWaitStage: finished = run(33, &MatchLoad::wait_stage); break;
    case MatchLoad::kStage: finished = run(36, &MatchLoad::load_stage); break;
    case MatchLoad::kWaitTalk: finished = run(39, &MatchLoad::wait_talk); break;
    case MatchLoad::kTalk: finished = run(41, &MatchLoad::start_talk); break;
    default:
        leave_in_v1(c, 1u);
        cost(c, 55);
        break;
    }
    if (!finished) return true;
    return MatchLoad::kFrame.close(c);
}

// ---- El cuadro de la partida ----

// La partida (el arbitro del combate) hace por cuadro lo que dice partida::estado. Casi todos los estados son otra funcion; el 8, el 10 y el 11 se resuelven aca, con partida::paso:
//   8   pide el cartel del final de la pelea y lo espera: con ganador sigue el 9; si no, el 11
//   10  la charla del final de la carrera: la empieza y espera combate::fin_fase_6
//   11  un cartel segun como termino, y lo espera
// El 10 y el 11 terminan en match_after_result_00276D50, que decide como sigue la partida.
struct MatchUpdate {
    static constexpr OriginalFrame kFrame{32u, 0u, 1u};
    static constexpr std::uint32_t kStepStart = subpaso_partida::inicia_estado, kStepWait = 1u;
    static constexpr std::uint32_t kFirstWins = fin_ronda::gana_equipo_1, kSecondWins = fin_ronda::gana_equipo_2, kOtherMessageEnd = fin_ronda::empate;  // partida::tipo_fin
    static constexpr std::uint32_t kMessageOther = gp_::mensaje_cierre_empate, kMessage = gp_::mensaje_cierre;                 // gp-N: que cartel muestra el estado 11, con kOtherMessageEnd y con los demas finales

    Cpu &c;
    std::uint32_t depth;
    std::uint64_t &self = c.r[s0].d[0];  // sobrevive a las llamadas donde la traduccion lo busca

    std::uint32_t at(std::uint32_t field) const { return u32(self) + field; }
    std::uint32_t combat() const { return ld32(at(partida::combate)); }
    std::uint32_t message() const { return ld32(ld32(combat() + combate::hud) + hud::mensaje_tutorial); }
    // false = la llamada no volvio: hay que salir sin tocar nada.
    template <class... A> bool ask(int cycles, std::uint32_t target, std::uint32_t back, A... values) {
        cost(c, cycles);
        return call_game(c, depth, target, back, values...);
    }
    bool leave_after(int cycles) {
        cost(c, cycles + 4);
        return kFrame.close(c);
    }

    // Un estado que es otra funcion.
    bool run_state(std::uint32_t function, std::uint32_t back, int cycles_after = 2) {
        if (!ask(2, function, back, self)) return true;
        return leave_after(cycles_after);
    }

    enum class Step { kStart, kWait, kNothing };
    Step step() {
        const std::uint32_t now = ld16(at(partida::paso));
        leave_in_v1(c, kStepWait);
        cost(c, now == kStepWait ? 4 : 6);
        if (now != kStepWait && now != kStepStart) cost(c, 2);
        return now == kStepWait ? Step::kWait : now == kStepStart ? Step::kStart : Step::kNothing;
    }
    void next_step() {
        const std::uint32_t next = ld16(at(partida::paso)) + 1u;
        st16(at(partida::paso), u16(next));
        leave_in_v1(c, next);
    }
    bool go_to(std::uint32_t state, int cycles) {
        leave_in_v1(c, state);
        st16(at(partida::estado), u16(state));
        st16(at(partida::paso), u16(kStepStart));
        st8(at(partida::marca_salida_a_estado_7), 0u);
        return leave_after(cycles);
    }
    // Contesta en `showing` si el cartel sigue en pantalla. Cuentan ocho bits.
    bool ask_message(std::uint32_t back, bool &showing) {
        if (!ask(4, fn::hud_message_has_word_88_001C7690, back, message())) return false;
        leave_in_v1(c, c.r[v0].d[0] & 0xFFu);
        showing = c.r[v1].d[0] != 0u;
        cost(c, 3);
        return true;
    }

    bool end_message() {
        const Step now = step();
        if (now == Step::kNothing) return leave_after(0);
        if (now == Step::kStart) {
            if (!ask(4, fn::pick_label_001C74E0, 0x00279D38u, message())) return true;
            next_step();
            return leave_after(4);
        }
        bool showing = false;
        if (!ask_message(0x00279D58u, showing)) return true;
        if (showing) return leave_after(0);
        const std::uint32_t end = ld32(at(partida::tipo_fin));
        if (end == kSecondWins) return go_to(paso_partida::victoria_o_derrota, 9);
        if (end == kFirstWins) return go_to(paso_partida::victoria_o_derrota, 12);
        return go_to(paso_partida::sonido_cierre, 13);
    }
    bool career_end() {
        const Step now = step();
        if (now == Step::kNothing) return leave_after(0);
        if (now == Step::kStart) {
            if (!ask(2, fn::battle_start_run_end_phase_0027C5A0, 0x00279DE4u, combat())) return true;
            next_step();
            cost(c, 3);
        }
        const std::uint32_t finished = ld8(combat() + combate::fin_fase_6);
        leave_in_v1(c, finished);
        cost(c, 4);
        if (finished == 0u) return leave_after(0);
        return run_state(fn::match_after_result_00276D50, 0x00279E08u);
    }
    bool closing_message() {
        const Step now = step();
        if (now == Step::kNothing) return leave_after(0);
        if (now == Step::kStart) {
            const bool other = ld32(at(partida::tipo_fin)) == kOtherMessageEnd;
            if (!ask(other ? 9 : 10, fn::hud_tutorial_message_create_if_needed_001C7420, other ? 0x00279E74u : 0x00279E58u, message(), reg(c, gp) - (other ? kMessageOther : kMessage))) return true;
            next_step();
            return leave_after(other ? 4 : 5);
        }
        bool showing = false;
        if (!ask_message(0x00279E94u, showing)) return true;
        if (showing) return leave_after(0);
        return run_state(fn::match_after_result_00276D50, 0x00279EA8u);
    }
};

// match_update_00279C50(a0 = partida): un cuadro de la partida: lo que toca segun partida::estado (paso_partida). Un estado de mas de 14 hace lo mismo que el 0: crear el combate.
// MOD-HOOK: que pasa despues de una pelea sin ganador: `end_message`. MOD-HOOK: los carteles del estado 11: kMessage y kMessageOther (0 a 10, los de hud_tutorial_message_create_if_needed).
bool match_update_00279C50(Cpu &c, std::uint32_t depth) {
    const std::uint64_t self = c.r[a0].d[0];
    MatchUpdate::kFrame.open(c);
    MatchUpdate match{c, depth};
    match.self = self;
    const std::uint32_t state = ld16(match.at(partida::estado));
    cost(c, state <= paso_partida::terminada ? 14 : 7);
    switch (state) {  // el original salta con dato::tabla_estados_partida, en este mismo orden
    case paso_partida::carga: return match.run_state(fn::match_state_01_load_002791C0, 0x00279CA0u);
    case paso_partida::presentacion_luchadores: return match.run_state(fn::match_state_02_introduce_fighters_00278E90, 0x00279CB0u);
    case paso_partida::presentacion: return match.run_state(fn::match_state_03_presentation_00278730, 0x00279CC0u);
    case paso_partida::prepara_asalto: return match.run_state(fn::match_state_04_prepare_round_002783C0, 0x00279CD0u);
    case paso_partida::charla_entrada: return match.run_state(fn::match_state_05_entrance_00277F60, 0x00279CE0u);
    case paso_partida::pelea: return match.run_state(fn::match_state_06_fight_00277400, 0x00279CF0u);
    case paso_partida::fin_pelea: return match.run_state(fn::match_state_07_round_end_00277230, 0x00279D00u);
    case paso_partida::espera_sonido: return match.end_message();
    case paso_partida::victoria_o_derrota: return match.run_state(fn::match_state_09_win_or_lose_00276E20, 0x00279DB4u);
    case paso_partida::fin_carrera: return match.career_end();
    case paso_partida::sonido_cierre: return match.closing_message();
    case paso_partida::continuar: return match.run_state(fn::match_state_12_continue_002768F0, 0x00279EB8u);
    case paso_partida::salida_pedida: return match.run_state(fn::match_step_end_fade_and_state_14_00276730, 0x00279EC8u);
    case paso_partida::terminada: return match.run_state(fn::match_step_teardown_by_state_420_00276280, 0x00279ED8u, 0);
    default: return match.run_state(fn::match_state_00_create_battle_00279A20, 0x00279C90u, 1);  // paso_partida::crea_combate
    }
}

// ---- La presentacion de la partida ----

// El estado 3 (paso_partida::presentacion): crea el combate con sus luchadores y espera a que el escenario y el hud esten listos. Un paso por cuadro (partida::paso).
struct MatchPresentation {
    enum Step : std::uint32_t {
        kCreate = 0u,
        kWaitStage = 1u,    // solo la carrera y la demostracion: las demas partidas ya lo cargaron y pasan al 2
        kWaitVersus = 2u,
        kPause = 3u,        // dos cuadros, y cuelga el combate de la partida
        kLeave = 4u         // cuando el combate arranco, suelta la presentacion y pasa a paso_partida::prepara_asalto
    };
    static constexpr OriginalFrame kFrame{80u, 0u, 2u};
    static constexpr std::uint32_t kPlaces = 32u, kPlaceBytes = 448u, kNobody = 255u, kFighters = 160u;  // los participantes; kFighters: de la partida, un puntero por lugar
    static constexpr std::uint32_t kHudReady = 32u, kCombatRunning = 1u, kStartedStage = 2u;             // primer dato del hud, combate::fase y partida::etapa_inicio
    static constexpr std::uint32_t kFirstBytes = 84u, kSecondBytes = 80u, kTexturePair = 1152u;             // los dos dibujos de la demostracion, y del combate, las texturas que usan
    static constexpr std::uint32_t kStageIsLoading = 120u, kStartMethod = 80u, kDrawingMethod = 100u;       // metodos del escenario, de la partida y de los dos dibujos
    static constexpr std::uint32_t kTableAt = 56u, kDepthAt = 60u;                                       // de los dos dibujos
    static constexpr std::uint32_t kEye = 64u, kTarget = 48u;                                            // en la pila
    static constexpr std::uint32_t kScale = 20u, kScaleApplied = 32u, kScaleAsked = 36u, kScaleLength = 40u;  // de dato::nodo_tiempo_combate, como los de un luchador
    static constexpr Float kPauseFrames{f32(2.0f)}, kFarDepth{f32(16777215.0f)};
    static constexpr Float kEyeHeight{f32(10000.0f)}, kTargetHeight{f32(20000.0f)};  // la camara empieza lejos de todo, mirando para arriba

    Guest g;
    std::uint32_t frame;
    Cpu &c = *g.c;
    // Lo que sobrevive a las llamadas, donde lo busca la traduccion.
    std::uint64_t &self = c.r[s1].d[0], &kept = c.r[s0].d[0];

    std::uint32_t at(std::uint32_t field) const { return u32(self) + field; }
    std::uint32_t field(std::uint32_t which) const { return ld32(at(which)); }
    std::uint32_t combat() const { return field(partida::combate); }
    std::uint64_t answer() const { return c.r[v0].d[0]; }
    // false = la llamada no volvio: hay que salir sin tocar nada (tambien en las que siguen).
    template <class... A> bool ask(int cycles, std::uint32_t target, std::uint32_t back, A... values) {
        cost(c, cycles);
        return call_game(c, g.depth, target, back, values...);
    }
    bool ask_method(int cycles, std::uint64_t object, std::uint32_t method, std::uint32_t back) { return ask(cycles, ld32(ld32(u32(object) + kTableAt) + method), back, object); }

    // Las tres maneras de terminar el cuadro.
    void next_step(int cycles) {
        const std::uint32_t next = ld16(at(partida::paso)) + 1u;
        leave_in_v1(c, next);
        cost(c, cycles);
        st16(at(partida::paso), u16(next));
    }
    bool leave_after(int cycles) {
        cost(c, cycles + 4);
        return kFrame.close(c);
    }
    bool advance(int cycles) {
        next_step(cycles);
        return leave_after(2);
    }

    // ---- Paso 0 ----

    // Prepara a cada luchador (metodo +164 de su objeto +192).
    bool prepare_fighters() {
        cost(c, 1);
        for (kept = 0u; kept < kPlaces;) {
            const std::uint32_t place = u32(kept);
            const bool taken = ld16(at(partida::participantes) + kPlaceBytes * place) != kNobody;
            cost(c, 9);
            if (taken) {
                if (!ask(4, fn::fighter_hang_objects_002A7CD0, 0x00278A3Cu, field(kFighters + 4u * place))) return false;
                cost(c, 2);
                if (cut_point(c, 0x002787B8u)) return false;
            } else {
                cost(c, 1);
            }
            kept = place + 1u;
            cost(c, 5);
            if (kept < kPlaces && cut_point(c, 0x00278790u)) return false;
        }
        return true;
    }
    // El tiempo sin ningun efecto, y la camara quieta en un lugar vacio.
    bool reset_time_and_camera() {
        for (const std::uint32_t none : {kScaleLength, kScaleAsked}) st32(dato::nodo_tiempo_combate + none, 0u);
        st8(dato::nodo_tiempo_combate + kScaleApplied, 0u);
        st32(dato::nodo_tiempo_combate + kScale, 0u);
        const auto put_point = [&](std::uint32_t where, Float height) {
            const Float point[] = {kZero, height, kZero, kOne};
            for (std::uint32_t i = 0u; i < 4u; ++i) g.write_float(frame + where + 4u * i, point[i]);
        };
        put_point(kTarget, kTargetHeight);
        put_point(kEye, kEyeHeight);
        const std::uint32_t started = combat();
        for (const std::uint32_t none : {combate::duracion_escala_tiempo, combate::escala_tiempo_pedida, combate::escala_tiempo}) st32(started + none, 0u);
        st8(started + combate::escala_tiempo_aplicada, 0u);
        g.copy128(frame + kEye, combat() + combate::camara_pelea + camara_pelea::ojo, a0);
        g.copy128(frame + kTarget, combat() + combate::camara_pelea + camara_pelea::objetivo, v1);
        return ask(33, fn::fight_camera_commit_still_002897B0, 0x00278850u, combat() + combate::camara_pelea);
    }
    bool set_view_angle(int cycles, std::uint32_t camera, std::uint32_t back) {
        cost(c, cycles);
        return camera == 0u || ask(3, fn::camera_set_half_fov_0015E490, back, camera, g.read_float(dato::semiangulo_camara_combate));
    }
    // Pide memoria y, si hay, construye ahi. El objeto (o 0) queda en `kept`.
    bool create(std::uint32_t bytes, int cycles, std::uint32_t back_new, std::uint32_t construct, std::uint32_t back_construct) {
        if (!ask(cycles, fn::operator_new_00100590, back_new, bytes)) return false;
        kept = answer();
        cost(c, 2);
        return kept == 0u || ask(2, construct, back_construct, kept);
    }
    // Los dos dibujos que la demostracion pone encima.
    bool create_demo_drawings() {
        if (!create(kFirstBytes, 2, 0x00278A50u, fn::maybe_ConstructTask_003534C0, 0x00278A60u)) return false;
        st32(at(partida::dibujo_demostracion_1), u32(kept));
        if (!create(kSecondBytes, 3, 0x00278A6Cu, fn::maybe_ConstructGlowTask_003530E0, 0x00278A7Cu)) return false;
        st32(at(partida::dibujo_demostracion_2), u32(kept));
        kept = word(ld32(combat() + kTexturePair));
        if (!ask(6, fn::maybe_CreateChildInHeap5_00353090, 0x00278A94u, field(partida::dibujo_demostracion_2), kept)) return false;
        if (!ask(3, fn::maybe_CreateInHeap_00353470, 0x00278AA0u, field(partida::dibujo_demostracion_1), kept)) return false;
        for (const std::uint32_t drawing : {partida::dibujo_demostracion_2, partida::dibujo_demostracion_1}) g.write_float(field(drawing) + kDepthAt, kFarDepth);
        if (!ask(9, fn::task_add_child_00137320, 0x00278AC4u, self, field(partida::dibujo_demostracion_1))) return false;
        if (!ask(3, fn::task_add_child_00137320, 0x00278AD0u, self, field(partida::dibujo_demostracion_2))) return false;
        cost(c, 2);
        c.r[a0].d[0] = word(field(partida::tipo_partida));  // ya leido cuando el juego puede cortar
        return !cut_point(c, 0x00278898u);
    }
    bool create_combat() {
        if (!ask(2, fn::match_build_combat_and_add_fighters_00278B00, 0x0027878Cu, self)) return true;
        if (!prepare_fighters() || !reset_time_and_camera()) return true;
        kept = word(combat());
        if (!set_view_angle(4, ld32(u32(kept) + combate::camara_vista), 0x0027886Cu)) return true;
        if (!set_view_angle(3, ld32(u32(kept) + combate::camara), 0x00278884u)) return true;
        const bool demo = field(partida::tipo_partida) == tipo_partida::demostracion;
        cost(c, 4);
        if (demo) {
            if (!create_demo_drawings()) return true;
        } else {
            cost(c, 1);
        }
        const std::uint32_t kind = field(partida::tipo_partida);
        const bool waits_stage = kind == tipo_partida::demostracion || kind == tipo_partida::carrera;
        cost(c, kind == tipo_partida::demostracion ? 3 : 6);
        if (waits_stage) {
            next_step(4);
            if (cut_point(c, 0x00278A24u)) return true;
        } else {
            leave_in_v1(c, kWaitVersus);
            st16(at(partida::paso), kWaitVersus);
            cost(c, 3);
        }
        return leave_after(2);
    }

    // ---- Los demas pasos ----

    bool wait_stage() {
        leave_in_v1(c, word(combat()));
        kept = word(ld32(combat() + combate::escenario));
        cost(c, 4);
        if (kept == 0u) return leave_after(1);
        if (!ask_method(4, kept, kStageIsLoading, 0x002788DCu)) return true;
        const std::uint64_t loading = answer() & 0xFFu;  // cuentan ocho bits
        leave_in_v1(c, loading);
        cost(c, 3);
        if (loading != 0u) return leave_after(1);
        if (!ask(2, fn::forward_stage_allocate_init_elements_002AF2E0, 0x002788F0u, kept)) return true;
        if (!ask(2, fn::set_global_object_word_68_two_003BD470, 0x002788F8u)) return true;
        return advance(4);
    }
    bool wait_versus() {
        if (!ask(2, fn::global_object_u16_is_nonzero_003BD460, 0x00278910u)) return true;
        const std::uint64_t busy = answer() & 0xFFu;
        leave_in_v1(c, busy);
        cost(c, 3);
        if (busy != 0u) return leave_after(1);
        const bool ready = ld16(ld32(combat() + combate::hud)) == kHudReady;
        leave_in_v1(c, kHudReady);
        cost(c, 6);
        if (!ready) return leave_after(1);
        g.write_float(at(partida::espera), kZero);
        return advance(5);
    }
    bool pause() {
        const Float waited = g.add(g.read_float(at(partida::espera)), kOne);
        const bool too_soon = less_or_equal(c, waited, kPauseFrames);
        leave_in_v1(c, word(kPauseFrames.bits));
        leave_in_f0(c, kPauseFrames);
        g.write_float(at(partida::espera), waited);
        cost(c, 10);
        if (too_soon) return leave_after(1);
        kept = word(ld32(combat() + combate::escenario));
        cost(c, 4);
        if (kept != 0u) {
            if (!ask(2, fn::operator_delete_00100400, 0x00278988u, ld32(u32(kept) + tarea_escenario::bufer_liberado_al_salir))) return true;
            st32(u32(kept) + tarea_escenario::bufer_liberado_al_salir, 0u);
            cost(c, 1);
        }
        st32(at(partida::etapa_inicio), kStartedStage);
        if (!ask(5, fn::task_add_child_00137320, 0x002789A0u, self, combat())) return true;
        return advance(4);
    }
    bool leave_state() {
        const bool running = ld16(combat() + combate::fase) == kCombatRunning;
        leave_in_v1(c, kCombatRunning);
        cost(c, 5);
        if (!running) return leave_after(1);
        if (!ask_method(4, self, kStartMethod, 0x002789D4u)) return true;
        const std::uint32_t drawings[] = {partida::dibujo_demostracion_1, partida::dibujo_demostracion_2}, backs[] = {0x002789F0u, 0x00278A0Cu};
        for (std::uint32_t i = 0u; i < 2u; ++i) {
            const std::uint32_t drawing = field(drawings[i]);
            cost(c, 3);
            if (drawing != 0u && !ask_method(4, word(drawing), kDrawingMethod, backs[i])) return true;
        }
        st16(at(partida::estado), paso_partida::prepara_asalto);
        st16(at(partida::paso), subpaso_partida::inicia_estado);
        st8(at(partida::marca_salida_a_estado_7), 0u);
        if (!ask(6, fn::combat_reset_fighters_for_round_00280420, 0x00278A24u, combat())) return true;
        return leave_after(2);
    }

    bool run() {
        const std::uint32_t step = ld16(at(partida::paso));
        // El original compara de atras para adelante: 4, 3, 2, 1 y 0.
        cost(c, step == kLeave ? 8 : step == kPause ? 11 : step == kWaitVersus ? 14 : step == kWaitStage ? 17 : 19);
        switch (step) {
        case kLeave: return leave_state();
        case kPause: return pause();
        case kWaitVersus: return wait_versus();
        case kWaitStage: return wait_stage();
        case kCreate: return create_combat();
        default:
            leave_in_v1(c, kWaitStage);  // el ultimo numero con el que compara el original
            cost(c, 2);
            return leave_after(2);
        }
    }
};

// match_state_03_presentation_00278730(a0 = partida): el estado 3 de la partida: crea el combate y sus luchadores, deja la camara en un lugar vacio y espera al escenario. En la demostracion
// ademas pone dos dibujos encima. Termina en el estado 4 (match_state_04_prepare_round_002783C0).
// MOD-HOOK: cuanto se espera antes de mostrar el combate: kPauseFrames (2 cuadros). MOD-HOOK: el angulo de la camara: dato::semiangulo_camara_combate.
bool match_state_03_presentation_00278730(Cpu &c, std::uint32_t depth) {
    const std::uint64_t self = c.r[a0].d[0];
    MatchPresentation presentation{{&c, depth}, MatchPresentation::kFrame.open(c)};
    presentation.self = self;
    return presentation.run();
}

// ---- La camara puesta por el guion (lote 23 de la auditoria) ----

// toma_camara_pelea: quieta en dos puntos, o quieta mirando a un luchador. Mientras dura, la camara de la pelea no se mueve sola (camara_pelea::la_mueve_otro).
struct CameraTake {
    static constexpr std::uint32_t kKind = 0u, kTimeLeft = 52u;               // std::uint16_t y float (en cuadros)
    static constexpr std::uint32_t kNone = 0u, kStill = 1u, kLookAt = 2u;     // valores de kKind
    static constexpr OriginalFrame kFrame{160u, 16u, 3u};                     // f20 va abajo de todo
    static constexpr std::uint32_t kPose = 80u;                               // en la pila: la matriz del luchador
    static constexpr std::uint32_t kCanFightMethod = 92u, kPoseMethod = 60u;  // de la tabla virtual del luchador; el segundo: (donde, luchador)

    Guest g;
    Cpu &c = *g.c;
    std::uint64_t &over = c.r[s0].d[0], &self = c.r[s1].d[0], &fighter = c.r[s2].d[0];  // donde los busca la traduccion

    std::uint32_t at(std::uint32_t field) const { return u32(self) + field; }
    std::uint32_t camera() const { return current_combat(c) + combate::camara_pelea; }
    std::uint32_t method(std::uint32_t offset) const { return ld32(ld32(u32(fighter) + luchador::tabla_virtual) + offset); }

    // Descuenta el cuadro (f20). true = se acabo.
    bool run_out(Float &left) {
        left = g.sub(g.read_float(at(kTimeLeft)), Float{c.f[20]});
        const bool ended = less_or_equal(c, left, kZero);
        g.write_float(at(kTimeLeft), left);
        return ended;
    }
    bool hold_still() {
        const std::uint32_t view = camera();
        g.copy128(at(toma_camara_pelea::posicion_ojo), view + camara_pelea::ojo, v1);
        g.copy128(at(toma_camara_pelea::posicion_objetivo), view + camara_pelea::objetivo, v1);
        Float left;
        const bool ended = run_out(left);
        leave_in_f0(c, kZero);
        cost(c, ended ? 13 : 14);
        return ended;
    }
    // Deja en `over` si termino: tambien cuando el luchador ya no esta o ya no pelea. false = el hilo cambio.
    bool look_at_fighter(std::uint32_t frame) {
        over = 1u;
        cost(c, 5);
        if (!call_game(c, g.depth, fn::team_get_fighter_0028A510, 0x00388B40u, current_combat(c) + combate::equipo_segundo, ld16(at(toma_camara_pelea::indice_luchador)))) return false;
        fighter = c.r[v0].d[0];
        cost(c, 3);
        if (fighter == 0u) return true;
        cost(c, 4);
        if (!call_game(c, g.depth, method(kCanFightMethod), 0x00388B5Cu, fighter)) return false;
        cost(c, 2);
        if (c.r[v0].d[0] == 0u) return true;
        cost(c, 5);
        if (!call_game(c, g.depth, method(kPoseMethod), 0x00388B78u, frame + kPose, fighter)) return false;
        const std::uint32_t view = camera();
        g.copy128(at(toma_camara_pelea::posicion_ojo), view + camara_pelea::ojo, v1);
        g.copy128(frame + kPose + matriz_de_nodo::traslacion, view + camara_pelea::objetivo, a1);
        Float left;
        if (!run_out(left)) over = 0u;
        leave_in_f0(c, left);
        cost(c, over != 0u ? 12 : 13);
        return true;
    }
};

// camera_fight_aim_at_team_fighter_00388AB0(a0 = toma_camara_pelea, f12 = paso de tiempo): un cuadro de la toma que pidio el guion. Pone el ojo y el objetivo de la camara de la pelea y,
// cuando se acaba el tiempo o el luchador que miraba ya no pelea, le devuelve la camara a la pelea.
bool camera_fight_aim_at_team_fighter_00388AB0(Cpu &c, std::uint32_t depth) {
    const std::uint64_t take = c.r[a0].d[0];
    CameraTake shot{{&c, depth}};
    const std::uint32_t frame = CameraTake::kFrame.open(c);
    st32(frame, c.f[20]);
    shot.self = take;
    c.f[20] = c.f[12];
    leave_in_v1(c, CameraTake::kLookAt);
    const std::uint32_t kind = ld16(shot.at(CameraTake::kKind));
    cost(c, 12);
    bool ended = false;
    if (kind == CameraTake::kLookAt) {
        if (!shot.look_at_fighter(frame)) return true;
        ended = shot.over != 0u;
        cost(c, 1);
    } else if (kind == CameraTake::kStill) {
        cost(c, 3);
        ended = shot.hold_still();
    } else {
        cost(c, 5);
    }
    cost(c, 2);
    if (ended) {
        st16(shot.at(CameraTake::kKind), CameraTake::kNone);
        leave_in_v1(c, word(current_combat(c)));
        cost(c, 4);
        st8(shot.camera() + camara_pelea::la_mueve_otro, 0u);
        if (cut_point(c, 0x00388BB8u)) return true;
    }
    c.f[20] = ld32(frame);
    cost(c, 8);
    return CameraTake::kFrame.close(c);
}

// camera_request_store_vec4_and_enable_flag_00388BF0(a0 = toma_camara_pelea, a1 = ojo, a2 = lugar en el segundo equipo, f12 = cuadros): pide una toma quieta que mira a un luchador.
bool camera_request_store_vec4_and_enable_flag_00388BF0(Cpu &c) {
    Guest g{&c, 0u};
    const std::uint32_t take = argument(c, 0), eye = argument(c, 1);
    ld128(align16(eye), c.r[v1]);
    st16(take + CameraTake::kKind, CameraTake::kLookAt);
    g.write_float(take + CameraTake::kTimeLeft, float_argument(c));
    st128(align16(take + toma_camara_pelea::posicion_ojo), c.r[v1]);
    st16(take + toma_camara_pelea::indice_luchador, u16(argument(c, 2)));
    const std::uint32_t combat = current_combat(c);
    leave_in_v1(c, word(combat));
    st8(combat + combate::camara_pelea + camara_pelea::la_mueve_otro, 1u);
    cost(c, 10);
    return return_nothing(c);
}

// camera_fight_set_eye_target_and_commit_00388C20(a0 = toma_camara_pelea, a1 = ojo, a2 = objetivo, f12 = cuadros): pide una toma quieta entre dos puntos y la pone ya mismo.
bool camera_fight_set_eye_target_and_commit_00388C20(Cpu &c, std::uint32_t depth) {
    constexpr OriginalFrame kFrame{16u, 0u, 0u};
    Guest g{&c, depth};
    const std::uint32_t take = argument(c, 0), eye = argument(c, 1), target = argument(c, 2);
    const std::uint32_t own_eye = take + toma_camara_pelea::posicion_ojo, own_target = take + toma_camara_pelea::posicion_objetivo;
    ld128(align16(eye), c.r[v1]);
    ld128(align16(target), c.r[v0]);
    kFrame.open(c);
    st16(take + CameraTake::kKind, CameraTake::kStill);
    g.write_float(take + CameraTake::kTimeLeft, float_argument(c));
    st128(align16(own_eye), c.r[v1]);
    st128(align16(own_target), c.r[v0]);
    const std::uint32_t view = current_combat(c) + combate::camara_pelea;
    g.copy128(own_eye, view + camara_pelea::ojo, v0);
    g.copy128(own_target, view + camara_pelea::objetivo, v0);
    cost(c, 17);
    if (!call_game(c, depth, fn::fight_camera_commit_still_002897B0, 0x00388C64u, view)) return true;
    const std::uint32_t combat = current_combat(c);
    leave_in_v1(c, word(combat));
    st8(combat + combate::camara_pelea + camara_pelea::la_mueve_otro, 1u);
    cost(c, 6);
    return kFrame.close(c);
}

// ---- El registro de la pelea: lo que se anota de cada luchador para el puntaje (lote 23 de la auditoria) ----

// luchador::registro_combate (resultado_ronda_combate). Los campos que ese struct todavia no tiene:
struct FightRecord {
    static constexpr std::uint32_t kActive = 0u;                                 // std::uint8_t: en 0 no se anota nada
    static constexpr std::uint32_t kTimeGuarded = 48u, kTimeUnguarded = 52u;     // float
    static constexpr std::uint32_t kDashesBack = 56u, kDashesForward = 58u;      // std::uint16_t
    static constexpr std::uint32_t kTimeRetreating = 60u, kTimeAdvancing = 64u;  // float; el segundo: todo el que no retrocede
    static constexpr std::uint32_t kNoPoints = 0xFFFFFFFFu;                      // en resultado_ronda_combate::puntos: no se cuentan
    static constexpr std::uint32_t kMostCount = 0xFFFFu;

    // Si se esta anotando. Deja la bandera en v1; si no se anota, ya cobro todo.
    static bool active(Cpu &c, std::uint32_t record) {
        const std::uint32_t recording = ld8(record + kActive);
        leave_in_v1(c, recording);
        if (recording == 0u) cost(c, 5);
        return recording != 0u;
    }
    // Suma f12 a uno de dos tiempos: `yes` si a1 no es 0.
    static bool add_time(Cpu &c, std::uint32_t yes, std::uint32_t no) {
        const std::uint32_t record = argument(c, 0);
        if (!active(c, record)) return return_nothing(c);
        const bool first = c.r[a1].d[0] != 0u;
        const std::uint32_t time = record + (first ? yes : no);
        leave_in_f0(c, add(c, Float{ld32(time)}, float_argument(c)));
        st32(time, c.f[0]);
        cost(c, first ? 11 : 10);
        return return_nothing(c);
    }
    // Suma 1 a uno de dos contadores, sin pasar de 65535.
    static bool count_one(Cpu &c, std::uint32_t yes, std::uint32_t no) {
        const std::uint32_t record = argument(c, 0);
        if (!active(c, record)) return return_nothing(c);
        const bool first = c.r[a1].d[0] != 0u;
        const std::uint32_t counter = record + (first ? yes : no), count = ld16(counter);
        const bool full = count == kMostCount;
        leave_in_v1(c, full ? count : count + 1u);
        if (!full) st16(counter, u16(count + 1u));
        cost(c, full ? 12 : first ? 15 : 14);
        return return_nothing(c);
    }
};

// add_to_timer_60_or_64_003B4FB0(a0 = registro, a1 = retrocede, f12 = paso de tiempo): cuanto camino hacia atras, y cuanto no.
bool add_to_timer_60_or_64_003B4FB0(Cpu &c) {
    return FightRecord::add_time(c, FightRecord::kTimeRetreating, FightRecord::kTimeAdvancing);
}

// combat_stats_accumulate_side_float_003B5050(a0 = registro, a1 = se cubre, f12 = paso de tiempo): cuanto estuvo cubierto, y cuanto no.
bool combat_stats_accumulate_side_float_003B5050(Cpu &c) {
    return FightRecord::add_time(c, FightRecord::kTimeGuarded, FightRecord::kTimeUnguarded);
}

// fighter_count_dash_in_field_56_or_58_003B4FF0(a0 = registro, a1 = hacia atras): una embestida mas.
bool fighter_count_dash_in_field_56_or_58_003B4FF0(Cpu &c) {
    return FightRecord::count_one(c, FightRecord::kDashesBack, FightRecord::kDashesForward);
}

// combat_stats_increment_side_counter_003B52D0(a0 = registro del que pega, a1 = llego): un golpe mas, que llego o que el rival cubrio.
bool combat_stats_increment_side_counter_003B52D0(Cpu &c) {
    return FightRecord::count_one(c, resultado_ronda_combate::golpes_acertados, resultado_ronda_combate::golpes_cubiertos_por_rival);
}

// fighter_hit_record_count_by_kind_003B5150(a0 = registro del que recibe, a1 = como termino, 16 bits): un golpe mas recibido (0 y cualquier otro valor), cubierto (1) o con guardia justa (2).
// Sin tope: despues de 65535 vuelve a 0.
bool fighter_hit_record_count_by_kind_003B5150(Cpu &c) {
    constexpr std::uint64_t kGuarded = 1u, kJustGuard = 2u;
    const std::uint32_t record = argument(c, 0);
    if (!FightRecord::active(c, record)) return return_nothing(c);
    const std::uint64_t how = c.r[a1].d[0] & 0xFFFFu;
    const std::uint32_t counter = record + (how == kJustGuard ? resultado_ronda_combate::guardias_justas : how == kGuarded ? resultado_ronda_combate::golpes_cubiertos : resultado_ronda_combate::golpes_recibidos);
    const std::uint32_t count = ld16(counter) + 1u;
    leave_in_v1(c, count);
    st16(counter, u16(count));
    cost(c, how == kJustGuard ? 12 : 16);
    return return_nothing(c);
}

// raise_half_20_if_active_003B52A0(a0 = registro, a1 = golpes seguidos, 16 bits): guarda la serie si es la mejor hasta ahora.
bool raise_half_20_if_active_003B52A0(Cpu &c) {
    const std::uint32_t record = argument(c, 0);
    if (!FightRecord::active(c, record)) return return_nothing(c);
    const std::uint32_t streak = argument(c, 1) & 0xFFFFu;
    const bool best = streak > ld16(record + resultado_ronda_combate::mejor_serie);
    leave_in_v1(c, streak);
    if (best) st16(record + resultado_ronda_combate::mejor_serie, u16(streak));
    cost(c, best ? 11 : 10);
    return return_nothing(c);
}

// combat_stats_add_to_valid_total_003B5340(a0 = registro, a1 = puntos): los suma, si esta pelea da puntos.
bool combat_stats_add_to_valid_total_003B5340(Cpu &c) {
    const std::uint32_t record = argument(c, 0);
    if (!FightRecord::active(c, record)) return return_nothing(c);
    const std::uint32_t points = ld32(record + resultado_ronda_combate::puntos);
    const bool counted = points != FightRecord::kNoPoints;
    const std::uint32_t total = counted ? points + argument(c, 1) : points;
    leave_in_v1(c, word(total));
    if (counted) st32(record + resultado_ronda_combate::puntos, total);
    cost(c, counted ? 11 : 9);
    return return_nothing(c);
}

// ---- Los escalones del puntaje (lote 23 de la auditoria) ----

// Cuantos de los cinco escalones de una tabla se cumplen seguidos desde el primero: 0 es la mejor nota y 5 la peor. `index` es el registro donde la traduccion lleva la vuelta;
// `passes(i)` compara el escalon i y deja en v1 lo que deja el original cuando no se cumple.
template <class Passes> bool count_leading_steps(Cpu &c, Reg index, std::uint32_t again, int all_passed, Passes passes) {
    constexpr std::uint32_t kSteps = 5u;
    std::uint32_t passed = 0u;
    c.r[index].d[0] = 0u;
    for (;;) {
        cost(c, 7);
        if (!passes(passed)) break;
        ++passed;
        cost(c, 6);
        if (passed == kSteps) {
            leave_in_v1(c, 0u);
            cost(c, all_passed);
            break;
        }
        c.r[index].d[0] = passed;
        c.r[v0].d[0] = passed;
        if (cut_point(c, again)) return true;
    }
    cost(c, 2);
    return return_unsigned(c, passed);
}
// Con decimales: a0 = tabla, f12 = valor. Con enteros de 16 bits: a0 = valor, a1 = tabla.
template <class Holds> bool count_float_steps(Cpu &c, std::uint32_t again, Holds holds) {
    const std::uint32_t steps = argument(c, 0);
    cost(c, 2);
    return count_leading_steps(c, a1, again, 1, [&](std::uint32_t i) {
        const Float step{ld32(steps + 4u * i)};
        leave_in_f0(c, step);
        const bool held = holds(step, float_argument(c));
        if (!held) leave_in_v1(c, word(steps + 4u * i));
        return held;
    });
}
template <class Holds> bool count_u16_steps(Cpu &c, std::uint32_t again, Holds holds) {
    const std::uint32_t value = argument(c, 0) & 0xFFFFu, steps = argument(c, 1);
    c.r[a0].d[0] = value;
    cost(c, 3);
    return count_leading_steps(c, a2, again, 0, [&](std::uint32_t i) {
        const std::uint32_t step = ld16(steps + 2u * i);
        leave_in_v1(c, step);
        return holds(step, value);
    });
}

// count_leading_thresholds_below_value_003B53E0(a0 = cinco decimales, f12 = valor) -> v0: cuantos seguidos son menores que el valor.
bool count_leading_thresholds_below_value_003B53E0(Cpu &c) {
    return count_float_steps(c, 0x003B53E8u, [&](Float step, Float value) { return !less_or_equal(c, value, step); });
}

// count_leading_thresholds_above_value_003B5480(a0 = cinco decimales, f12 = valor) -> v0: cuantos seguidos son mayores que el valor.
bool count_leading_thresholds_above_value_003B5480(Cpu &c) {
    return count_float_steps(c, 0x003B5488u, [&](Float step, Float value) { return less(c, value, step); });
}

// count_leading_u16_below_value_003B5430(a0 = valor, 16 bits; a1 = cinco enteros de 16 bits) -> v0: cuantos seguidos son menores que el valor.
bool count_leading_u16_below_value_003B5430(Cpu &c) {
    return count_u16_steps(c, 0x003B543Cu, [](std::uint32_t step, std::uint32_t value) { return step < value; });
}

// count_leading_thresholds_above_value_003B54D0(a0 = valor, 16 bits; a1 = cinco enteros de 16 bits) -> v0: cuantos seguidos son mayores que el valor.
bool count_leading_thresholds_above_value_003B54D0(Cpu &c) {
    return count_u16_steps(c, 0x003B54DCu, [](std::uint32_t step, std::uint32_t value) { return step > value; });
}

// ---- El reparto de los rivales de la carrera (lote 23 de la auditoria) ----

// El objeto de combate +1988: a cuantos rivales de la maquina se los deja atacar de verdad y con que nivel pelea cada uno. Adentro lleva la toma de camara del guion.
struct RivalDirector {
    static constexpr std::uint32_t kAttackers = 0u, kRivals = 2u;  // std::uint16_t: cuantos atacan a la vez, y cuantos hay en pie
    static constexpr std::uint32_t kEntries = 16u, kEntryBytes = 48u, kSlots = 16u;
    static constexpr std::uint32_t kControl = 0u, kPlace = 16u, kDistance = 32u, kAssigned = 36u;  // de cada lugar: puntero, Vec4, float (al cuadrado) y std::uint8_t
    static constexpr std::uint32_t kTake = 784u, kTable = 848u;                                    // toma_camara_pelea y la tabla virtual
    static constexpr std::uint32_t kCanFightMethod = 92u;                                          // de la tabla virtual del luchador
    static constexpr std::uint32_t kMachineMethod = 200u;                                          // de la del control: devuelve a la maquina, o 0
    static constexpr std::uint32_t kOpacityMethod = 212u;                                          // de la del modelo: (modelo, donde esta el valor)
    static constexpr std::uint32_t kEasyRow = 0u, kMiddleRow = 1u;                                 // fila de ai_choose_parameter_row_0033EF60; la 2 es la de los que atacan

    static std::uint32_t entry(std::uint64_t self, std::uint64_t slot) { return u32(self) + kEntries + kEntryBytes * u32(slot); }
};

// rival_director_construct_00389790(a0 = donde) -> v0 = a0: construye el reparto, vacio, y le devuelve la camara a la pelea.
bool rival_director_construct_00389790(Cpu &c) {
    constexpr std::uint32_t kUnrolled = 8u;  // despues del primer lugar el original hace ocho de una vez y los siete que faltan de a uno
    const std::uint32_t self = argument(c, 0), end = RivalDirector::entry(self, RivalDirector::kSlots);
    const auto clear = [](std::uint32_t point) { for (std::uint32_t i = 0u; i < 4u; ++i) st32(point + 4u * i, (i < 3u ? kZero : kOne).bits); };
    std::uint64_t &next = c.r[t1].d[0];  // donde lo busca la traduccion, con el final en a1
    st32(self + RivalDirector::kTable, dato::tv_reparto_rivales);
    for (std::uint32_t slot = 0u; slot <= kUnrolled; ++slot) clear(RivalDirector::entry(self, slot) + RivalDirector::kPlace);
    mmi::mult(c, 0, 0x2AAAAAABu, end - RivalDirector::entry(self, 1u) + RivalDirector::kEntryBytes - 1u);  // la division por 48 que cuenta los que faltan: queda en hi y lo
    cost(c, 73);
    next = word(RivalDirector::entry(self, 1u + kUnrolled));
    c.r[a1].d[0] = word(end);
    leave_in_v1(c, word(kOne.bits));
    for (;;) {
        clear(u32(next) + RivalDirector::kPlace);
        next = word(u32(next) + RivalDirector::kEntryBytes);
        cost(c, 8);
        if (u32(next) == end) break;
        if (cut_point(c, 0x003898B4u)) return true;
    }
    cost(c, 1);
    const std::uint32_t take = self + RivalDirector::kTake;
    clear(take + toma_camara_pelea::posicion_ojo);
    clear(take + toma_camara_pelea::posicion_objetivo);
    st16(self + RivalDirector::kAttackers, 0u);
    st16(take + CameraTake::kKind, CameraTake::kNone);
    const std::uint32_t combat = current_combat(c);
    leave_in_v1(c, word(combat));
    st8(combat + combate::camara_pelea + camara_pelea::la_mueve_otro, 0u);
    cost(c, 15);
    return return_self(c);
}

// collect_ai_controls_from_second_team_003892D0(a0 = reparto) -> v0: junta los controles de la maquina del segundo equipo que siguen peleando, con el lugar de cada luchador, y dice cuantos son.
bool collect_ai_controls_from_second_team_003892D0(Cpu &c, std::uint32_t depth) {
    constexpr OriginalFrame kFrame{112u, 0u, 5u};
    constexpr std::uint32_t kUnrolled = 8u;  // el original vacia los lugares de a ocho
    Guest g{&c, depth};
    std::uint64_t &entry = c.r[s0].d[0], &team = c.r[s1].d[0], &slot = c.r[s2].d[0], &found = c.r[s3].d[0], &self = c.r[s4].d[0];  // donde los busca la traduccion
    std::uint64_t &fighter = c.r[s0].d[0], &cleared = c.r[a0].d[0];
    const std::uint64_t director = c.r[a0].d[0];
    kFrame.open(c);
    self = director;
    cost(c, 9);
    for (cleared = 0u;;) {
        for (std::uint32_t i = 0u; i < kUnrolled; ++i) st32(RivalDirector::entry(self, cleared + i) + RivalDirector::kControl, 0u);
        cleared += kUnrolled;
        cost(c, 17);
        if (cleared == RivalDirector::kSlots) break;
        if (cut_point(c, 0x003892F4u)) return true;
    }
    team = word(current_combat(c) + combate::equipo_segundo);
    found = 0u;
    slot = 0u;
    cost(c, 4);
    // El control de la maquina de ese lugar queda en v0; 0 si no hay luchador, no pelea o lo maneja un jugador.
    const auto look = [&] {
        cost(c, 3);
        if (!call_game(c, depth, fn::team_get_fighter_0028A510, 0x00389354u, team, slot)) return false;
        fighter = c.r[v0].d[0];
        cost(c, 3);
        if (fighter == 0u) return true;
        cost(c, 4);
        if (!call_game(c, depth, ld32(ld32(u32(fighter) + luchador::tabla_virtual) + RivalDirector::kCanFightMethod), 0x00389370u, fighter)) return false;
        cost(c, 2);
        if (c.r[v0].d[0] == 0u) return true;
        const std::uint32_t control = ld32(u32(fighter) + luchador::control);
        cost(c, 3);
        c.r[v0].d[0] = 0u;
        if (control == 0u) return true;
        cost(c, 4);
        if (!call_game(c, depth, ld32(ld32(control + control_peleador::tabla_virtual) + RivalDirector::kMachineMethod), 0x00389394u, control)) return false;
        cost(c, 2);
        return true;
    };
    for (;;) {
        if (!look()) return true;
        if (c.r[v0].d[0] != 0u) {
            entry = word(RivalDirector::entry(self, found));
            found = (found + 1u) & 0xFFFFu;
            st32(u32(entry) + RivalDirector::kControl, reg(c, v0));
            cost(c, 11);
            if (!call_game(c, depth, fn::control_get_fighter_002B15F0, 0x003893C8u, ld32(u32(entry) + RivalDirector::kControl))) return true;
            g.copy128(ld32(reg(c, v0) + luchador::puntero_nodo) + matriz_de_nodo::traslacion, u32(entry) + RivalDirector::kPlace, v0);
            st8(u32(entry) + RivalDirector::kAssigned, 0u);
            cost(c, 4);
        }
        ++slot;
        cost(c, 5);
        if (slot == RivalDirector::kSlots) break;
        if (cut_point(c, 0x00389348u)) return true;
    }
    c.r[v0].d[0] = found;
    cost(c, 9);
    return kFrame.close(c);
}

// sort_ai_entries_by_distance_to_point_00389120(a0 = reparto, a1 = cuantos, 16 bits; a2 = Vec4): ordena los rivales del mas cercano al mas lejano. A igual distancia no los cambia.
// Los puntos de corte buscan en los registros las direcciones de la pila donde arma el cambio.
struct RivalSort {
    static constexpr std::uint32_t kFrameBytes = 80u;                                                     // solo guarda s0: no llama a nadie
    static constexpr std::uint32_t kHeldControl = 16u, kHeldPlace = 32u, kHeldDistance = 48u, kHeldAssigned = 52u, kWay = 64u;  // en la pila

    Guest g;
    std::uint32_t frame;
    Cpu &c = *g.c;
    std::uint64_t &self = c.r[a0].d[0], &last = c.r[t3].d[0], &index = c.r[t4].d[0];

    std::uint32_t entry(std::uint64_t slot) const { return RivalDirector::entry(self, slot); }

    bool measure(std::uint32_t point) {
        const Float x = g.read_float(point), y = g.read_float(point + 4u), z = g.read_float(point + 8u);
        c.f[1] = x.bits;
        c.f[3] = y.bits;
        c.f[5] = z.bits;
        c.r[a1].d[0] = word(kOne.bits);
        for (std::uint32_t i = 0u; i < 3u; ++i) li(c, static_cast<Reg>(t2 - i), frame + kWay + 4u + 4u * i);
        for (index = 0u;;) {
            const std::uint32_t one = entry(index), place = one + RivalDirector::kPlace;
            const Float dy = g.sub(g.read_float(place + 4u), y), dx = g.sub(g.read_float(place), x), dz = g.sub(g.read_float(place + 8u), z);
            c.facc = g.mul(dy, dy).bits;
            c.facc = fp::ee::madd(c.fcr31, c.facc, dx.bits, dx.bits);
            const Float far{fp::ee::madd(c.fcr31, c.facc, dz.bits, dz.bits)};
            const Float way[] = {dx, dy, dz, kOne};
            for (std::uint32_t i = 0u; i < 4u; ++i) g.write_float(frame + kWay + 4u * i, way[i]);
            g.write_float(one + RivalDirector::kDistance, far);
            ++index;
            cost(c, 23);
            if (index == last) return true;
            if (cut_point(c, 0x0038915Cu)) return false;
        }
    }
    // Cambia de lugar dos rivales, por la pila y en el orden del original.
    void swap(std::uint32_t near, std::uint32_t far) {
        const std::uint32_t distance = ld32(far + RivalDirector::kDistance), control = ld32(far + RivalDirector::kControl);
        const std::uint8_t assigned = ld8(far + RivalDirector::kAssigned);
        ld128(align16(far + RivalDirector::kPlace), c.r[t6]);
        const std::uint32_t moved = ld32(near + RivalDirector::kControl);
        st32(frame + kHeldDistance, distance);
        st8(frame + kHeldAssigned, assigned);
        st32(far + RivalDirector::kControl, moved);
        ld128(align16(near + RivalDirector::kPlace), c.r[t5]);
        st32(frame + kHeldControl, control);
        st128(align16(frame + kHeldPlace), c.r[t6]);
        st128(align16(far + RivalDirector::kPlace), c.r[t5]);
        st32(far + RivalDirector::kDistance, ld32(near + RivalDirector::kDistance));
        st8(far + RivalDirector::kAssigned, ld8(near + RivalDirector::kAssigned));
        st32(near + RivalDirector::kControl, control);
        st128(align16(near + RivalDirector::kPlace), c.r[t6]);
        st32(near + RivalDirector::kDistance, distance);
        st8(near + RivalDirector::kAssigned, assigned);
        cost(c, 26);
    }
    // Despues de cada cambio empieza de nuevo.
    bool sort() {
        constexpr Reg kAddresses[] = {t2, t1, t0, a3, a2, a1};
        --last;
        for (std::uint32_t i = 0u; i < 6u; ++i) li(c, kAddresses[i], frame + kHeldPlace + 4u * i);
        c.r[t9].d[0] = 1u;
        cost(c, 12);
        for (index = 0u;;) {
            const std::uint32_t near = entry(index), far = near + RivalDirector::kEntryBytes;
            const Float near_distance = g.read_float(near + RivalDirector::kDistance), far_distance = g.read_float(far + RivalDirector::kDistance);
            leave_in_f0(c, far_distance);
            const bool sorted = less_or_equal(c, near_distance, far_distance);
            cost(c, sorted ? 21 : 20);
            if (!sorted) {
                swap(near, far);
                if (cut_point(c, 0x003891DCu)) return false;
                index = 0u;
                cost(c, 3);
                continue;
            }
            ++index;
            cost(c, 5);
            if (index == last) break;
            if (cut_point(c, 0x003891E8u)) return false;
        }
        cost(c, 1);
        return true;
    }
};
bool sort_ai_entries_by_distance_to_point_00389120(Cpu &c, std::uint32_t depth) {
    const std::uint32_t point = argument(c, 2), rivals = argument(c, 1) & 0xFFFFu;
    li(c, sp, reg(c, sp) - RivalSort::kFrameBytes);
    RivalSort order{{&c, depth}, reg(c, sp)};
    st128(align16(order.frame), c.r[s0]);
    order.last = rivals;
    cost(c, 5);
    if (rivals >= 2u) {
        cost(c, 10);
        if (!order.measure(point) || !order.sort()) return true;
    }
    leave_in_v1(c, rivals >= 2u ? 0u : 1u);
    cost(c, 3);
    return leave(c, RivalSort::kFrameBytes);
}

// rival_director_assign_levels_00388DE0(a0 = reparto): reparte los niveles en cada cuadro. Los `kAttackers` mas cercanos al jugador atacan (rival_director_start_free_entries_00389010);
// de los demas, el 70 % mas cercano espera con el nivel del medio y el resto, con el mas bajo. Los que esperan quedan con las ordenes bloqueadas y la guardia libre; los que atacan, al reves.
// MOD-HOOK: cuantos rivales pelean con el nivel del medio: kMiddleShare.
struct RivalLevels {
    static constexpr OriginalFrame kFrame{144u, 0u, 7u};
    static constexpr std::uint32_t kPlayerPlace = 128u;  // en la pila
    static constexpr Float kMiddleShare{0x3F333333u};    // 0,7

    Guest g;
    std::uint32_t frame;
    Cpu &c = *g.c;
    std::uint64_t &self = c.r[s0].d[0], &slot = c.r[s4].d[0], &given = c.r[s5].d[0];
    // Lo que cada vuelta tiene en registros distintos.
    struct Pass {
        Reg most, entry, assigned;
        std::uint32_t row, chosen, again;
    };

    // Les da `row` a los primeros `most` que no tengan nivel, y los deja esperando.
    bool give(const Pass &pass) {
        std::uint64_t &entry = c.r[pass.entry].d[0], &assigned = c.r[pass.assigned].d[0];
        given = 0u;
        cost(c, 3);
        for (slot = 0u;;) {
            cost(c, 4);
            if (given < c.r[pass.most].d[0]) {
                entry = word(RivalDirector::entry(self, slot));
                assigned = word(u32(entry) + RivalDirector::kAssigned);
                cost(c, 8);
                if (ld8(u32(assigned)) == 0u) {
                    const auto control = [&] { return ld32(u32(entry) + RivalDirector::kControl); };
                    const std::uint32_t machine = control();
                    cost(c, 3);
                    if (machine != 0u) {
                        cost(c, 3);
                        if (!call_game(c, g.depth, fn::ai_choose_parameter_row_0033EF60, pass.chosen, machine, pass.row)) return false;
                        st8(u32(assigned), 1u);
                        ++given;
                        st8(control() + control_peleador::control_bloqueado, 1u);
                        st8(control() + control_peleador::guardia_bloqueada, 0u);
                        cost(c, 8);
                    }
                }
            }
            ++slot;
            cost(c, 5);
            if (slot == RivalDirector::kSlots) return true;
            if (cut_point(c, pass.again)) return false;
        }
    }
};
bool rival_director_assign_levels_00388DE0(Cpu &c, std::uint32_t depth) {
    const std::uint64_t director = c.r[a0].d[0];
    RivalLevels levels{{&c, depth}, RivalLevels::kFrame.open(c)};
    Guest &g = levels.g;
    std::uint64_t &found = c.r[s1].d[0], &middle = c.r[s3].d[0], &low = c.r[s6].d[0];
    levels.self = director;
    cost(c, 11);
    if (!call_game(c, depth, fn::collect_ai_controls_from_second_team_003892D0, 0x00388E0Cu, director)) return true;
    found = c.r[v0].d[0] & 0xFFFFu;
    cost(c, 5);
    if (!call_game(c, depth, fn::team_get_fighter_0028A510, 0x00388E20u, current_combat(c) + combate::equipos, 0)) return true;
    const std::uint32_t player_place = levels.frame + RivalLevels::kPlayerPlace;
    g.copy128(ld32(reg(c, v0) + luchador::puntero_nodo) + matriz_de_nodo::traslacion, player_place, v0);
    cost(c, 12);
    if (!call_game(c, depth, fn::sort_ai_entries_by_distance_to_point_00389120, 0x00388E50u, levels.self, found, player_place)) return true;

    const std::uint32_t attackers = ld16(u32(levels.self) + RivalDirector::kAttackers), rivals = ld16(u32(levels.self) + RivalDirector::kRivals);
    const Float share = g.mul(RivalLevels::kMiddleShare, Guest::from_int(rivals - attackers));
    fpu_compare(c, false);  // el original pregunta si pasa de 2 a la 31, para convertirlo sin signo: con dos numeros de 16 bits no puede
    const std::uint32_t in_middle = fp::cvt_w_s(share.bits) & 0xFFFFu;
    low = (rivals - attackers - in_middle) & 0xFFFFu;
    found = in_middle;
    cost(c, 26);
    if (!call_game(c, depth, fn::rival_director_start_free_entries_00389010, 0x00388ED4u, levels.self, attackers)) return true;
    middle = found;
    if (!levels.give({s3, s1, s2, RivalDirector::kMiddleRow, 0x00388F28u, 0x00388EE0u})) return true;
    c.r[s2].d[0] = low;
    if (!levels.give({s2, s3, s1, RivalDirector::kEasyRow, 0x00388FB0u, 0x00388F68u})) return true;
    leave_in_v1(c, 0u);
    cost(c, 10);
    return RivalLevels::kFrame.close(c);
}

// rival_director_fade_rivals_in_view_00389410(a0 = reparto, no lo usa): los rivales que quedan entre la camara y el jugador se dibujan transparentes: la mitad de lo que hay de la
// camara a ellos sobre lo que hay hasta el jugador, entre 0,4 y 1. Los demas, opacos.
// MOD-HOOK: que tan transparentes: kNearShare y kLeastOpacity. Desde donde: kMargin.
struct RivalFade {
    static constexpr OriginalFrame kFrame{352u, 16u, 8u, true};  // f20 va abajo de todo
    // En la pila. De cada uno: su lugar en el mundo, el resultado de la cuenta y su copia.
    static constexpr std::uint32_t kPlayerPlace = 192u, kPlayerSeen = 208u, kPlayerCopy = 224u, kRivalSeen = 176u, kRivalCopy = 240u, kRivalPlace = 256u;
    static constexpr std::uint32_t kView = 272u, kOpacity = 348u;
    static constexpr Float kMargin{f32(4.0f)}, kNearShare{f32(0.5f)}, kLeastOpacity{0x3ECCCCCDu};  // 0,4

    Guest g;
    std::uint32_t frame;
    Cpu &c = *g.c;
    std::uint64_t &slot = c.r[s0].d[0], &team = c.r[s4].d[0], &fighter = c.r[s5].d[0];

    std::uint32_t place_of(std::uint32_t who) const { return ld32(who + luchador::puntero_nodo) + matriz_de_nodo::traslacion; }
    // Todo lo que devuelve bool: false = el hilo cambio.
    template <class... A> bool ask(int cycles, std::uint32_t target, std::uint32_t back, A... values) {
        cost(c, cycles);
        return call_game(c, g.depth, target, back, values...);
    }

    bool see_player(std::uint32_t camera) {
        if (!ask(16, fn::mat4_set_identity_00322CE0, 0x00389450u, frame + kView)) return false;
        const std::uint32_t combat = current_combat(c);
        for (std::uint32_t row = 0u; row < 4u; ++row) g.copy128(camera + camara::vista + 16u * row, frame + kView + 16u * row, v0);
        if (!ask(13, fn::team_get_fighter_0028A510, 0x00389484u, combat + combate::equipos, 0)) return false;
        g.copy128(place_of(reg(c, v0)), frame + kPlayerPlace, v0);
        if (!ask(12, fn::vec4_transform_mat4_003239D0, 0x003894B4u, frame + kPlayerSeen, frame + kPlayerPlace, frame + kView)) return false;
        g.copy128(frame + kPlayerSeen, frame + kPlayerCopy, v1);
        c.f[20] = ld32(frame + kPlayerCopy + 8u);
        team = word(current_combat(c) + combate::equipo_segundo);
        slot = 0u;
        // Donde la traduccion busca los otros tres numeros de los dos vectores del rival.
        constexpr Reg kCopy[] = {s3, s2, s1}, kPlace[] = {s6, s7, s8};
        for (std::uint32_t i = 0u; i < 3u; ++i) {
            li(c, kCopy[i], frame + kRivalCopy + 4u + 4u * i);
            li(c, kPlace[i], frame + kRivalPlace + 4u + 4u * i);
        }
        cost(c, 17);
        return true;
    }
    bool choose_opacity() {
        const std::uint32_t opacity = frame + kOpacity;
        g.copy128(frame + kRivalSeen, frame + kRivalCopy, v0);
        const Float player{c.f[20]}, rival = g.read_float(frame + kRivalCopy + 8u);  // lo que hay desde la camara
        const bool in_front = less(c, rival, g.sub(player, kMargin));
        g.write_float(opacity, kOne);
        cost(c, 14);
        if (in_front) {
            g.write_float(opacity, g.mul(g.div(rival, player), kNearShare));
            cost(c, 9);
            if (cut_point(c, 0x00389590u)) return false;
        }
        const bool fits = less_or_equal(c, g.read_float(opacity), kOne);
        cost(c, fits ? 8 : 9);
        if (!fits) {
            g.write_float(opacity, kOne);
            if (cut_point(c, 0x003895B0u)) return false;
        }
        const bool too_faint = less(c, g.read_float(opacity), kLeastOpacity);
        cost(c, too_faint ? 10 : 8);
        if (too_faint) {
            g.write_float(opacity, kLeastOpacity);
            if (cut_point(c, 0x003895D0u)) return false;
        }
        return true;
    }
    bool fade_rival() {
        if (!ask(3, fn::team_get_fighter_0028A510, 0x00389504u, team, slot)) return false;
        fighter = c.r[v0].d[0];
        cost(c, 3);
        if (fighter == 0u) return true;
        if (!ask(4, ld32(ld32(u32(fighter) + luchador::tabla_virtual) + RivalDirector::kCanFightMethod), 0x00389520u, fighter)) return false;
        cost(c, 2);
        if (c.r[v0].d[0] == 0u) return true;
        g.copy128(place_of(u32(fighter)), frame + kRivalPlace, v0);
        if (!ask(12, fn::vec4_transform_mat4_003239D0, 0x00389558u, frame + kRivalSeen, frame + kRivalPlace, frame + kView) || !choose_opacity()) return false;
        if (!ask(5, ld32(ld32(u32(fighter) + luchador::tabla_virtual_base_2) + RivalDirector::kOpacityMethod), 0x003895E4u, u32(fighter) + luchador::modelo, frame + kOpacity)) return false;
        cost(c, 1);
        return true;
    }
};
bool rival_director_fade_rivals_in_view_00389410(Cpu &c, std::uint32_t depth) {
    RivalFade fade{{&c, depth}, RivalFade::kFrame.open(c)};
    st32(fade.frame, c.f[20]);
    const std::uint32_t camera = ld32(current_combat(c) + combate::camara);
    c.r[s0].d[0] = word(camera);
    if (!fade.see_player(camera)) return true;
    for (;;) {
        if (!fade.fade_rival()) return true;
        ++fade.slot;
        cost(c, 5);
        if (fade.slot == RivalDirector::kSlots) break;
        if (cut_point(c, 0x003894F8u)) return true;
    }
    leave_in_v1(c, 0u);
    c.f[20] = ld32(fade.frame);
    cost(c, 15);
    return RivalFade::kFrame.close(c);
}

// ---- Dos consultas (lotes 8 y 9 de la auditoria) ----

// copy_node_matrix_from_object_00280F90(a0 = donde, a1 = objeto): la matriz del nodo del objeto (luchador::puntero_nodo).
bool copy_node_matrix_from_object_00280F90(Cpu &c, std::uint32_t depth) {
    constexpr OriginalFrame kFrame{48u, 0u, 2u};
    Guest g{&c, depth};
    std::uint64_t &node = c.r[s0].d[0], &out = c.r[s1].d[0];  // donde los busca la traduccion
    const std::uint64_t result = c.r[a0].d[0];
    const std::uint32_t object = argument(c, 1);
    kFrame.open(c);
    node = word(ld32(object + luchador::puntero_nodo));
    out = result;
    cost(c, 7);
    if (!call_game(c, depth, fn::mat4_set_identity_00322CE0, 0x00280FACu, out)) return true;
    copy_matrix(g, u32(node), u32(out), {v1, v1, v1, v1});
    cost(c, 13);
    return kFrame.close(c);
}

// combat_attacker_and_victim_scenes_are_null_00281DC0(a0 = combate) -> v0: 1 si no hay ninguna escena en curso (ni atacante ni victima).
bool combat_attacker_and_victim_scenes_are_null_00281DC0(Cpu &c) {
    const std::uint32_t combat = argument(c, 0);
    for (const std::uint32_t who : {combate::escena_atacante, combate::escena_victima}) {
        const std::uint32_t fighter = ld32(combat + who);
        leave_in_v1(c, word(fighter));
        cost(c, 3);
        if (fighter == 0u) continue;
        c.r[v0].d[0] = 0u;
        cost(c, 2);
        if (cut_point(c, 0x00281DD8u)) return true;
        cost(c, 4);
        return return_nothing(c);
    }
    cost(c, 4);
    return return_unsigned(c, 1u);
}

// ---- Las dos marcas que siguen a un rival (lotes 8 y 9 de la auditoria) ----

// combate::efecto_creado_primero (efecto 38) y combate::efecto_creado_segundo (efecto 44). En los escenarios de la carrera (combate::sin_entrada) no se crean. En cada cuadro se ponen
// sobre un rival o, si no hay a quien marcar, a la altura mas grande que entra en un decimal: fuera de la vista.
struct RivalMark {
    static constexpr Float kNowhere{0x7F7FFFFFu};
    static constexpr std::uint32_t kEffectTable = 144u, kPlaceMethod = 100u;  // del efecto: (efecto, matriz)
    static constexpr std::uint32_t kCanFightMethod = 96u;                     // de la tabla virtual del luchador
    static constexpr std::uint32_t kNowherePoint = 80u, kFighterPlace = 96u, kAway = 176u, kPlace = 240u;  // en la pila: un Vec4 y tres matrices

    Guest g;
    std::uint32_t frame, mark;  // mark: el campo del combate donde esta el efecto
    Cpu &c = *g.c;

    // false = la llamada no volvio: hay que salir sin tocar nada (tambien en las que siguen).
    template <class... A> bool ask(int cycles, std::uint32_t target, std::uint32_t back, A... values) {
        cost(c, cycles);
        return call_game(c, g.depth, target, back, values...);
    }
    void store_point(std::uint32_t point, Float height) {
        const Float values[] = {kZero, height, kZero, kOne};
        for (std::uint32_t i = 0u; i < 4u; ++i) g.write_float(point + 4u * i, values[i]);
    }
    static std::uint32_t method(std::uint64_t fighter, std::uint32_t offset) { return ld32(ld32(u32(fighter) + luchador::tabla_virtual) + offset); }
    bool can_fight(std::uint64_t fighter, std::uint32_t back) {
        if (!ask(4, method(fighter, kCanFightMethod), back, fighter)) return false;
        cost(c, 2);
        return true;
    }
    bool place(int cycles, std::uint32_t back, std::uint64_t combat, std::uint32_t matrix) {
        const std::uint32_t effect = ld32(u32(combat) + mark);
        if (!ask(cycles, ld32(ld32(effect + kEffectTable) + kPlaceMethod), back, effect, matrix)) return false;
        cost(c, 2);
        return true;
    }
    bool send_away(std::uint32_t back_identity, std::uint32_t back_place, std::uint64_t combat) {
        if (!ask(2, fn::mat4_set_identity_00322CE0, back_identity, frame + kAway)) return false;
        store_point(frame + kNowherePoint, kNowhere);
        g.copy128(frame + kNowherePoint, frame + kAway + matriz_de_nodo::traslacion, v0);
        return place(14, back_place, combat, frame + kAway);
    }
};

// object_find_flagged_entry_and_call_00280CF0(a0 = combate): la segunda marca sigue al primero del segundo equipo que puede pelear y que el guion marco (luchador::banderas_guion, bit 0).
bool object_find_flagged_entry_and_call_00280CF0(Cpu &c, std::uint32_t depth) {
    constexpr OriginalFrame kFrame{304u, 0u, 4u};
    constexpr std::uint32_t kPlaces = 16u, kScripted = 1u, kMatrixMethod = 60u;  // el metodo: (donde, luchador)
    std::uint64_t &index = c.r[s0].d[0], &chosen = c.r[s1].d[0], &self = c.r[s2].d[0], &fighter = c.r[s3].d[0];  // donde los busca la traduccion
    const std::uint64_t combat = c.r[a0].d[0];
    RivalMark mark{{&c, depth}, kFrame.open(c), combate::efecto_creado_segundo};
    self = combat;
    const std::uint32_t effect = ld32(u32(self) + mark.mark);
    leave_in_v1(c, word(effect));
    cost(c, 9);
    if (effect != 0u) {
        chosen = 0u;
        index = 0u;
        cost(c, 2);
        for (;;) {
            if (!mark.ask(3, fn::team_get_fighter_0028A510, 0x00280D30u, u32(self) + combate::equipo_segundo, index)) return true;
            fighter = c.r[v0].d[0];
            cost(c, 3);
            if (fighter != 0u) {
                if (!mark.can_fight(fighter, 0x00280D4Cu)) return true;
                if (c.r[v0].d[0] != 0u) {
                    cost(c, 4);
                    if ((ld16(u32(fighter) + luchador::banderas_guion) & kScripted) != 0u) {
                        chosen = fighter;
                        cost(c, 1);
                        break;
                    }
                }
            }
            index = (index + 1u) & 0xFFFFu;
            cost(c, 5);
            if (index < kPlaces) {
                if (cut_point(c, 0x00280D24u)) return true;
                continue;
            }
            cost(c, 2);
            if (cut_point(c, 0x00280D68u)) return true;
            break;
        }
        cost(c, 2);
        if (chosen != 0u) {
            const std::uint32_t matrix = mark.frame + RivalMark::kPlace, from = mark.frame + RivalMark::kFighterPlace;
            if (!mark.ask(2, fn::mat4_set_identity_00322CE0, 0x00280D78u, matrix)) return true;
            if (!mark.ask(5, RivalMark::method(chosen, kMatrixMethod), 0x00280D8Cu, from, chosen)) return true;
            mark.g.copy128(from + matriz_de_nodo::traslacion, matrix + matriz_de_nodo::traslacion, v0);
            if (!mark.place(8, 0x00280DACu, self, matrix)) return true;
        } else if (!mark.send_away(0x00280DD8u, 0x00280E10u, self)) {
            return true;
        }
        if (cut_point(c, 0x00280D14u)) return true;
    }
    cost(c, 8);
    return kFrame.close(c);
}

// object_call_virtual_with_vec4_or_default_00280E30(a0 = combate): la primera marca sigue al rival del primer luchador del primer equipo, si puede pelear.
// MOD-HOOK: cuanto mas arriba del rival va la marca: kAbove (la altura crece hacia abajo).
bool object_call_virtual_with_vec4_or_default_00280E30(Cpu &c, std::uint32_t depth) {
    constexpr OriginalFrame kFrame{320u, 0u, 4u};
    constexpr Float kAbove{f32(3.0f)};
    constexpr std::uint32_t kPoint = 304u, kY = 4u, kPointMethod = 64u;  // kPoint, en la pila; el metodo: (donde, luchador)
    std::uint64_t &height = c.r[s0].d[0], &self = c.r[s1].d[0], &rival = c.r[s2].d[0], &found = c.r[s3].d[0];  // donde los busca la traduccion; height, la direccion de la altura
    const std::uint64_t combat = c.r[a0].d[0];
    RivalMark mark{{&c, depth}, kFrame.open(c), combate::efecto_creado_primero};
    Guest &g = mark.g;
    self = combat;
    const std::uint32_t effect = ld32(u32(self) + mark.mark);
    leave_in_v1(c, word(effect));
    cost(c, 9);
    if (effect != 0u) {
        const std::uint32_t point = mark.frame + kPoint;
        height = word(point + kY);
        mark.store_point(point, kZero);
        found = 0u;
        const auto look = [&] {
            if (!mark.ask(10, fn::team_get_fighter_0028A510, 0x00280E84u, u32(self) + combate::equipos, 0)) return false;
            cost(c, 2);
            if (c.r[v0].d[0] == 0u) return true;
            rival = word(ld32(reg(c, v0) + luchador::rival));
            cost(c, 3);
            if (rival == 0u) return true;
            if (!mark.can_fight(rival, 0x00280EA8u)) return false;
            if (c.r[v0].d[0] == 0u) return true;
            const std::uint32_t from = mark.frame + RivalMark::kFighterPlace;
            if (!mark.ask(5, RivalMark::method(rival, kPointMethod), 0x00280EC4u, from, rival)) return false;
            g.copy128(from + matriz_de_nodo::traslacion, point, v1);
            g.write_float(height, g.sub(g.read_float(height), kAbove));
            found = 1u;
            cost(c, 10);
            return true;
        };
        if (!look()) return true;
        cost(c, 2);
        if (found == 0u) {
            if (cut_point(c, 0x00280F18u)) return true;
            if (!mark.send_away(0x00280F20u, 0x00280F58u, self)) return true;
        } else {
            cost(c, 2);
            if (cut_point(c, 0x00280EECu)) return true;
            const std::uint32_t matrix = mark.frame + RivalMark::kPlace;
            if (!mark.ask(2, fn::mat4_set_identity_00322CE0, 0x00280EF4u, matrix)) return true;
            g.copy128(point, matrix + matriz_de_nodo::traslacion, v0);
            if (!mark.place(7, 0x00280F10u, self, matrix)) return true;
        }
        if (cut_point(c, 0x00280E54u)) return true;
    }
    cost(c, 8);
    return kFrame.close(c);
}

// ---- Armar el combate de la partida (lotes 8 y 9 de la auditoria, con 278B00) ----

struct CombatBuild {
    static constexpr OriginalFrame kFrame{144u, 0u, 7u};
    static constexpr std::uint32_t kDifficulty = 140u;  // en la pila: el decimal que se pasa por direccion
    // De la partida.
    static constexpr std::uint32_t kBuilt = 433u, kLongScript = 436u;                                    // std::uint8_t: ya se armo; y el que pone kScriptValue
    static constexpr std::uint32_t kStartScript = 132u;                                                  // lo recibe el constructor del combate
    static constexpr std::uint32_t kFighters = 160u, kControls = 288u;                                   // un puntero por lugar
    static constexpr std::uint32_t kPlaces = 32u, kPlaceBytes = 448u, kNobody = 255u;                    // los participantes
    // De cada participante, ademas de configuracion_partida.
    static constexpr std::uint32_t kGivenControl = 4u, kPad = 10u, kLevel = 404u;     // std::uint16_t, puntero, std::uint16_t y std::uint16_t
    static constexpr std::uint32_t kMachine = 1u, kGiven = 2u;                                           // valores de configuracion_partida::clase_control; cualquier otro, un jugador
    // Del combate y su hud.
    static constexpr std::uint32_t kGaugeFullForbidden = 2229u, kScriptAt = 2196u, kScriptValue = 105u;
    static constexpr std::uint32_t kLifeOne = 88u, kLifeTwo = 92u;                                       // del hud: la vida con la que empieza cada barra
    static constexpr std::uint32_t kNormal = 0u, kRace = 1u, kTutorial = 2u;                             // que combate se construye
    static constexpr std::uint32_t kPlayerBytes = 208u, kMachineBytes = 200u;
    static constexpr std::uint32_t kAttachMethod = 176u;                                                 // de la tabla virtual del control: (control, luchador, mando)
    // Del luchador: dos objetos que tienen que conocerlo a el o a la escena.
    static constexpr std::uint32_t kFollower = 3584u, kSceneUser = 1164u, kSceneAt = 48u;                // kSceneAt: del primer objeto del juego
    static constexpr std::uint32_t kDemonFist = 2u;                                                      // partida::tipo_partida
    static constexpr std::uint32_t kFirstWeaker = 29u, kAfterWeaker = 38u;                               // los personajes que la maquina maneja un poco peor
    static constexpr Float kHalf{f32(0.5f)}, kWeaker{0x3F4CCCCDu};                                       // 0,5 y 0,8

    Guest g;
    Cpu &c = *g.c;
    // Lo que sobrevive a las llamadas, donde lo busca la traduccion. Al enlazar, `record` pasa a ser el lugar del control y `slot`, el del luchador.
    std::uint64_t &record = c.r[s0].d[0], &index = c.r[s1].d[0], &self = c.r[s2].d[0], &slot = c.r[s3].d[0];
    std::uint64_t &place = c.r[s4].d[0], &control = c.r[s5].d[0], &fighter_at = c.r[s6].d[0];

    std::uint32_t at(std::uint32_t field) const { return u32(self) + field; }
    std::uint32_t combat() const { return ld32(at(partida::combate)); }
    std::uint32_t setting(std::uint32_t field) const { return ld16(u32(record) + field); }
    // false = la llamada no volvio: hay que salir sin tocar nada (tambien en las que siguen).
    template <class... A> bool ask(int cycles, std::uint32_t target, std::uint32_t back, A... values) {
        cost(c, cycles);
        return call_game(c, g.depth, target, back, values...);
    }

    bool build_combat() {
        const std::uint32_t stage = ld32(at(partida::objeto_escenario));
        cost(c, 3);
        if (stage != 0u) {  // el escenario ya cargado pasa a ser del combate
            st32(combat() + combate::escenario, stage);
            st32(at(partida::objeto_escenario), 0u);
            cost(c, 3);
        }
        const std::uint32_t match_kind = ld32(at(partida::tipo_partida));
        c.r[a1].d[0] = kNormal;  // en a1: despues del corte lo busca la traduccion
        cost(c, 4);
        if (match_kind == tipo_partida::carrera) {
            c.r[a1].d[0] = kRace;
            cost(c, 2);
            if (cut_point(c, 0x00278B68u)) return false;
        } else {
            cost(c, 3);
            if (match_kind == tipo_partida::tutorial) {
                c.r[a1].d[0] = kTutorial;
                cost(c, 1);
            }
        }
        if (!ask(6, fn::combat_construct_battle_from_params_00281ED0, 0x00278B80u, combat(), c.r[a1].d[0], ld16(at(partida::id_charla_1)), ld16(at(partida::id_charla_2)),
                 ld16(at(partida::escenario)), ld32(at(kStartScript)))) return false;
        for (std::uint32_t side = 0u; side < 2u; ++side) {
            const Float life = g.read_float(at(partida::participantes + kPlaceBytes * side + configuracion_partida::vida_inicial));
            g.write_float(ld32(combat() + combate::hud) + (side == 0u ? kLifeOne : kLifeTwo), life);
        }
        const std::uint32_t now = ld32(at(partida::tipo_partida));
        cost(c, 13);
        if (now == tipo_partida::tutorial || now == tipo_partida::carrera) {
            st8(combat() + kGaugeFullForbidden, 1u);
            cost(c, 4);
            if (cut_point(c, 0x00278BB4u)) return false;
        }
        cost(c, 3);
        if (ld8(at(kLongScript)) != 0u) {
            st32(combat() + kScriptAt, kScriptValue);
            cost(c, 4);
            if (cut_point(c, 0x00278BC0u)) return false;
        }
        return true;
    }

    // Una dificultad entre 0 y 1: la de las opciones, o 0,5 en Demon Fist; a los personajes 29 a 37 se les baja la que pase de 0,5.
    bool set_difficulty() {
        if (!ask(2, fn::maybe_get_global_config_block_pointer_00359190, 0x00278CC8u)) return false;
        if (!ask(2, fn::menu_factor_from_level_index_003591B0, 0x00278CD0u, c.r[v0].d[0])) return false;
        Float hard{c.f[0]};
        cost(c, 4);
        if (ld32(at(partida::tipo_partida)) == kDemonFist) {
            hard = kHalf;
            cost(c, 2);
        }
        const std::uint32_t character = setting(configuracion_partida::personaje);
        const bool weaker = character >= kFirstWeaker && character < kAfterWeaker;
        cost(c, character < kFirstWeaker ? 4 : weaker ? 9 : 7);
        cost(c, weaker ? 4 : 2);
        leave_in_f0(c, hard);  // en cada corte, en f0
        if (cut_point(c, weaker ? 0x00278D10u : 0x00278D40u)) return false;
        if (weaker) {
            cost(c, 6);
            if (!less_or_equal(c, hard, kHalf)) {
                hard = g.mul(hard, kWeaker);
                cost(c, 6);
            }
        }
        const bool above = !less_or_equal(c, hard, kOne);
        cost(c, above ? 8 : 11);
        const bool below = !above && less(c, hard, kZero);
        if (above || below) {
            hard = above ? kOne : kZero;
            if (below) cost(c, 2);
            leave_in_f0(c, hard);
            if (cut_point(c, 0x00278D70u)) return false;
        } else {
            cost(c, 1);
        }
        const std::uint32_t passed = reg(c, sp) + kDifficulty;
        g.write_float(passed, hard);
        if (!ask(4, fn::ai_control_store_clamped_unit_184_0033ACF0, 0x00278D80u, control, passed)) return false;
        cost(c, 2);
        return true;
    }
    // Reserva el control y, si hubo memoria, lo construye.
    bool create_machine() {
        if (!ask(2, fn::operator_new_00100590, 0x00278CA0u, kMachineBytes)) return false;
        control = c.r[v0].d[0];
        cost(c, 2);
        if (control != 0u && !ask(2, fn::construct_control_tables_0033EFC0, 0x00278CB0u, control)) return false;
        st32(u32(slot) + kControls, u32(control));
        if (!ask(4, fn::set_short_at_180_0033AD40, 0x00278CC0u, control, setting(kLevel))) return false;
        return set_difficulty();
    }
    bool create_player() {
        if (!ask(3, fn::operator_new_00100590, 0x00278C88u, kPlayerBytes)) return false;
        control = c.r[v0].d[0];
        cost(c, 2);
        if (control != 0u) {
            if (!ask(2, fn::player_control_construct_002B35F0, 0x00278E40u, control)) return false;
            cost(c, 2);
            if (cut_point(c, 0x00278C90u)) return false;
        }
        st32(u32(slot) + kControls, u32(control));
        cost(c, 2);
        return true;
    }

    bool add_fighter() {
        slot = word(at(4u * u32(place)));
        fighter_at = word(u32(slot) + kFighters);
        if (!ask(7, fn::combat_add_fighter_to_team_00281E90, 0x00278C60u, combat(), setting(configuracion_partida::equipo), ld32(u32(fighter_at)))) return false;
        const std::uint32_t kind = setting(configuracion_partida::clase_control);
        cost(c, 4);
        if (kind == kGiven) {
            st32(u32(slot) + kControls, ld32(u32(record) + kGivenControl));
            cost(c, 2);
        } else {
            cost(c, 3);
            if (!(kind == kMachine ? create_machine() : create_player())) return false;
        }

        // El control conoce al luchador, y a los dos objetos del luchador se les dice quien es y en que escena esta.
        const std::uint32_t pad = setting(kPad), mine = at(4u * u32(place)), chosen = ld32(mine + kControls);
        slot = word(mine + kFighters);
        record = word(mine + kControls);
        if (!ask(10, ld32(ld32(chosen + control_peleador::tabla_virtual) + kAttachMethod), 0x00278DB8u, chosen, ld32(u32(slot)), pad)) return false;
        if (!ask(3, fn::task_add_child_00137320, 0x00278DC4u, self, ld32(u32(record)))) return false;
        const std::uint32_t fighter = ld32(u32(slot)), follower = ld32(fighter + kFollower);
        cost(c, 4);
        if (follower != 0u) {
            if (!ask(2, fn::scene_object_set_word_field_164_001FB660, 0x00278DDCu, follower, fighter)) return false;
            cost(c, 1);
        }
        if (!ask(2, fn::get_game_001363C0, 0x00278DE8u)) return false;  // el juego se pide dos veces
        if (!ask(2, fn::get_game_001363C0, 0x00278DF0u)) return false;
        const std::uint32_t user = ld32(ld32(u32(fighter_at)) + kSceneUser), scene = ld32(ld32(reg(c, v0)) + kSceneAt);
        cost(c, 5);
        if (user != 0u) {
            if (!ask(2, fn::object_bind_source_cache_field_16_0032E730, 0x00278E0Cu, user, scene)) return false;
            cost(c, 1);
        }
        if (!ask(2, fn::get_game_001363C0, 0x00278E18u)) return false;
        const std::uint32_t scene_now = ld32(ld32(reg(c, v0)) + kSceneAt);
        if (!ask(5, fn::fighter_call_attached_object_method80_001F62D0, 0x00278E2Cu, ld32(u32(fighter_at)) + luchador::modelo, scene_now)) return false;
        cost(c, 2);
        return !cut_point(c, 0x00278BF0u);
    }
};

// match_build_combat_and_add_fighters_00278B00(a0 = partida): arma el combate una sola vez: lo construye con el escenario ya cargado, suma a cada participante a su equipo y le da un control:
// el de la maquina, uno que ya venia hecho o el de un jugador. Al final crea lo que reproduce las escenas.
// MOD-HOOK: cuantos pelean y quien maneja a cada uno: los participantes de la partida (hasta kPlaces) y configuracion_partida::clase_control.
// MOD-HOOK: la dificultad de la maquina: set_difficulty. El medidor lleno prohibido en el tutorial y la carrera: kGaugeFullForbidden.
bool match_build_combat_and_add_fighters_00278B00(Cpu &c, std::uint32_t depth) {
    const std::uint64_t match = c.r[a0].d[0];
    CombatBuild build{{&c, depth}};
    CombatBuild::kFrame.open(c);
    build.self = match;
    const std::uint32_t built = ld8(build.at(CombatBuild::kBuilt));
    leave_in_v1(c, built);
    cost(c, 12);
    if (built == 0u) {
        if (!build.build_combat()) return true;
        build.index = 0u;
        cost(c, 1);
        for (;;) {
            build.place = build.index;
            build.record = word(build.at(partida::participantes + CombatBuild::kPlaceBytes * u32(build.place)));
            const bool nobody = build.setting(configuracion_partida::personaje) == CombatBuild::kNobody;
            cost(c, 10);
            if (nobody) cost(c, 1);
            else if (!build.add_fighter()) return true;
            build.index = (build.index + 1u) & 0xFFFFu;
            cost(c, 5);
            if (build.index >= CombatBuild::kPlaces) break;
            if (cut_point(c, 0x00278BC4u)) return true;
        }
        if (!build.ask(2, fn::combat_create_cutscene_player_00281DF0, 0x00278C0Cu, build.combat())) return true;
        st8(build.at(CombatBuild::kBuilt), 1u);
        leave_in_v1(c, 1u);
        cost(c, 4);
    }
    cost(c, 10);
    return CombatBuild::kFrame.close(c);
}

// ---- Sacar la pausa (ultimas limpias de la auditoria) ----

// match_leave_pause_00277CC0(a0 = partida) -> v0: 1 si la pelea estaba en pausa y la saco: nadie la tiene puesta, sigue el paso de la pelea y el tiempo vuelve a correr.
bool match_leave_pause_00277CC0(Cpu &c) {
    constexpr std::uint32_t kFight = 6u, kFighting = 11u, kPaused = 20u, kNobody = 0xFFFFu;             // partida::estado; dos de sus pasos; y partida::mando_pausa
    constexpr std::uint32_t kScale = 20u, kScaleApplied = 32u, kScaleAsked = 36u, kScaleLength = 40u;  // de dato::nodo_tiempo_combate, como los de un luchador
    const std::uint32_t match = argument(c, 0);
    leave_in_v1(c, kFight);
    if (ld16(match + partida::estado) != kFight) {
        cost(c, 6);
        return return_unsigned(c, 0u);
    }
    leave_in_v1(c, kPaused);
    if (ld16(match + partida::paso) != kPaused) {
        cost(c, 10);
        return return_unsigned(c, 0u);
    }
    st16(match + partida::mando_pausa, kNobody);
    st32(dato::nodo_tiempo_combate + kScale, kOne.bits);
    for (const std::uint32_t none : {kScaleLength, kScaleAsked}) st32(dato::nodo_tiempo_combate + none, 0u);
    st8(dato::nodo_tiempo_combate + kScaleApplied, 0u);
    leave_in_v1(c, kFighting);
    st16(match + partida::paso, kFighting);
    cost(c, 22);
    return return_unsigned(c, 1u);
}

}  // namespace clean
