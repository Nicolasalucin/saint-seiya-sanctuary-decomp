// combat: rondas, reloj y K.O.: cuando termina una ronda, quien gano, la camara lenta del final y lo que se anota del resultado, en C++ comun (etapa 4,
// juego original). Lo incluye overrides.cpp. Lo que no puede ser corrutina esta en combat_round_clean.cpp.
//
// El camino: match_check_round_end mira en cada cuadro si la ronda termino y bloquea los controles; match_state_07_round_end espera a que los luchadores queden quietos,
// decide el resultado (match_resolve_round_end_type) y lo anota; despues la partida pasa a la pose del ganador o repite.
// Hay dos clases de pelea: la comun (combate::sin_entrada en 1) y la carrera entre casas (en 0), donde el primer equipo corre solo contra un guion.
// Como leer estas funciones: el comienzo de fighter_damage_tasks.cpp.
// Comprobacion: python tools/re/etapa4_check.py 276B40 277230 2783C0 279EF0 27A0F0 27D160 27DFB0 27F7B0 27DDB0 276730 276280 27BCB0 277F60 3B4C50

namespace {

// Metodos de la tabla virtual del luchador. El primero sigue dando 1 un rato despues de quedarse sin vida: mientras se puede resucitar.
constexpr std::uint32_t kCanFightMethod = 92u, kIsAliveMethod = 96u;

// El velo que tapa la pantalla (en el combate) y como se lo muestra o se lo esconde: el metodo recibe 1 para esconderlo y 0 para mostrarlo.
constexpr std::uint32_t kVeil = 132u, kVeilNode = 0u, kNodeObject = 256u, kNodeObjectTable = 16u, kHideMethod = 28u;

// El fundido de la pantalla, en el combate: un puntero a donde esta el puntero al objeto.
constexpr std::uint32_t kFade = 128u;
std::uint32_t screen_fade(Guest &g, std::uint32_t combat) { return g.read32(g.read32(combat + kFade)); }

// ---- Termino la ronda? ----

// match_check_round_end_00279EF0(a0 = partida): 1 si la ronda termino. En una pelea comun, cuando todos los de un equipo estan sin vida; en la carrera, cuando el guion llega al
// final o el que corre ya no puede resucitar. En las dos, tambien cuando se acaba el reloj, y eso queda anotado en partida::tiempo_agotado. Al terminar bloquea los controles.
// MOD-HOOK: que es un K.O.: `everyone_down`, por equipo. Un equipo sin nadie tambien cuenta como caido.
// MOD-HOOK: el tiempo agotado: `time_up`. Para jugar sin limite de tiempo, dejarlo siempre en false. Quien gana se decide en match_resolve_round_end_type_0027A0F0.
Task match_check_round_end_00279EF0(Guest &g) {
    constexpr std::uint32_t kTeams = 2u, kSlots = 16u;
    constexpr std::uint32_t kEndsRace = 2239u;  // byte del combate: distinto de 0 tambien termina la carrera; lo prende fighter_reset_after_vanish_00293EE0
    Cpu &c = *g.c;
    const std::uint32_t match = u32(g.arg(0));
    const auto combat = [&] { return g.read32(match + partida::combate); };
    bool over = false;

    const std::uint32_t phase = g.read16(combat());
    const bool fighting = phase == fase_combate::pelea;
    clean::leave_in_v1(c, phase);
    g.cycles(16);
    if (fighting) {
        const bool is_race = g.read8(combat() + combate::sin_entrada) == 0u;
        g.cycles(3);
        if (is_race) {
            g.cycles(2);
            const bool running = co_await g.invoke(fn::check_type_and_state_match_0027B780, 0x0027A04Cu, combat()) != 0u;
            g.cycles(2);
            if (running) {
                clean::leave_in_v1(c, word(combat()));
                const bool script_ended = g.read8(combat() + combate::saltar_entrada) != 0u;
                g.cycles(4);
                over = script_ended;
                if (!over) {
                    over = g.read8(combat() + kEndsRace) != 0u;
                    g.cycles(3);
                }
                if (!over) {
                    g.cycles(3);
                    const std::uint64_t runner = co_await g.invoke(fn::team_get_fighter_0028A510, 0x0027A08Cu, combat() + combate::equipos, 0);
                    g.cycles(4);
                    const std::uint64_t can_fight = co_await g.invoke(g.read32(g.read32(runner + luchador::tabla_virtual) + kCanFightMethod), 0x0027A09Cu, runner);
                    g.cycles(3);
                    over = (can_fight & 0xFFu) == 0u;
                }
                if (over) g.cycles(2);
            }
            co_await g.loop(0x00279FF0u);
        } else {
            g.cycles(2);
            for (std::uint32_t team = 0;;) {
                std::uint32_t present = 0, down = 0;
                g.cycles(7);
                for (std::uint32_t slot = 0;;) {
                    g.cycles(5);
                    const std::uint64_t fighter =
                        co_await g.invoke(fn::team_get_fighter_0028A510, 0x00279F74u, combat() + combate::equipos + team * clean::kTeamBytes, slot);
                    g.cycles(2);
                    if (fighter != 0u) {
                        ++present;
                        g.cycles(6);
                        const std::uint64_t alive = co_await g.invoke(g.read32(g.read32(fighter + luchador::tabla_virtual) + kIsAliveMethod), 0x00279F94u, fighter);
                        g.cycles(3);
                        if ((alive & 0xFFu) == 0u) {
                            ++down;
                            g.cycles(2);
                        }
                    }
                    g.cycles(5);
                    if (++slot == kSlots) break;
                    co_await g.loop(0x00279F60u);
                }
                clean::leave_in_v1(c, present);
                g.cycles(4);
                const bool everyone_down = present == down;
                if (everyone_down) {
                    over = true;
                    g.cycles(1);
                }
                g.cycles(5);
                if (++team == kTeams) break;
                co_await g.loop(0x00279F44u);
            }
            g.cycles(over ? 3 : 2);
        }

        bool time_up = false;
        const std::uint32_t hud_object = g.read32(combat() + combate::hud);
        g.cycles(4);
        if (hud_object != 0u) {
            const std::uint32_t clock = g.read32(hud_object + hud::reloj);
            g.cycles(3);
            if (clock != 0u) {
                g.cycles(2);
                time_up = co_await g.invoke(fn::hud_clock_expired_001C6D00, 0x0027A014u, clock) != 0u;
                g.cycles(time_up ? 3 : 2);
            }
        }
        g.cycles(2);
        if (time_up) {
            over = true;
            g.write8(match + partida::tiempo_agotado, 1u);
            g.cycles(3);
        }
    }

    g.cycles(2);
    if (over) {
        clean::leave_in_v1(c, 1u);
        g.cycles(4);
        g.write8(combat() + combate::control_bloqueado, 1u);
        co_await g.loop(0x0027A03Cu);
    }
    g.cycles(13);
    co_return over ? 1u : 0u;
}

// ---- Quien gano ----

// match_resolve_round_end_type_0027A0F0(a0 = partida): deja el resultado en partida::tipo_fin, y la vida y las veces que resucito cada uno. En una pelea comun gana el que queda con
// vida; si los dos tienen (se acabo el tiempo), el que mas puntaje saca en fighter_status_compare_life_score_002B4670. En la carrera gana el que corre solo si sigue en pie, le quedaba
// tiempo y el guion llego al final. Un K.O. apaga partida::tiempo_agotado aunque el reloj haya llegado a 0 en el mismo cuadro.
// MOD-HOOK: quien gana cada pelea: `result`. El empate por tiempo es `score == 0`; el doble K.O., los dos sin vida.
// MOD-HOOK: una regla para la carrera (llegar con menos vida, por ejemplo) va en la condicion de `reached_the_end`.
Task match_resolve_round_end_type_0027A0F0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t match = u32(g.arg(0));
    const auto combat = [&] { return g.read32(match + partida::combate); };
    const auto out_of_life = [&](std::uint64_t fighter) { return clean::less_or_equal(c, g.read_float(fighter + luchador::estado_vida), clean::kZero); };

    g.cycles(10);
    const std::uint64_t first = co_await g.invoke(fn::team_get_fighter_0028A510, 0x0027A118u, combat() + combate::equipos, 0);
    g.cycles(5);
    const std::uint64_t second = co_await g.invoke(fn::team_get_fighter_0028A510, 0x0027A12Cu, combat() + combate::equipo_segundo, 0);

    // Suelta el Big Bang Attack que tuvieran preparado; el segundo, solo si su personaje tiene (id menor que 29).
    g.cycles(2);
    if (first != 0u) {
        g.cycles(2);
        co_await g.invoke(fn::clear_fields_from_4_to_15_00292FD0, 0x0027A13Cu, u32(first) + luchador::bba_personaje);
    }
    g.cycles(2);
    if (second != 0u) {
        g.cycles(4);
        const std::uint32_t group = clean::character_group(c, g.read16(second + luchador::id_personaje));
        if (group == 0u) co_await g.loop(0x0027A16Cu);
        g.cycles(3);
        if (group == 0u) {
            g.cycles(2);
            co_await g.invoke(fn::clear_fields_from_4_to_15_00292FD0, 0x0027A180u, u32(second) + luchador::bba_personaje);
        }
    }

    const bool is_race = g.read8(combat() + combate::sin_entrada) == 0u;
    g.cycles(4);
    if (is_race) {
        g.write_float(match + partida::vida_final_1, g.read_float(first + luchador::estado_vida));
        g.write16(match + partida::veces_resucitado_1, g.read16(first + luchador::veces_resucitado));
        g.write32(match + partida::tipo_fin, fin_ronda::gana_equipo_2);
        clean::leave_in_f0(c, g.read_float(first + luchador::estado_vida));
        g.cycles(10);
        bool reached_the_end = co_await g.invoke(g.read32(g.read32(first + luchador::tabla_virtual) + kCanFightMethod), 0x0027A2F4u, first) != 0u;
        g.cycles(2);
        if (reached_the_end) {
            reached_the_end = g.read8(match + partida::tiempo_agotado) == 0u;
            clean::leave_in_v1(c, g.read8(match + partida::tiempo_agotado));
            g.cycles(3);
        }
        if (reached_the_end) {
            reached_the_end = g.read8(combat() + combate::saltar_entrada) != 0u;
            clean::leave_in_v1(c, 0u);
            g.cycles(4);
        }
        if (!reached_the_end) {
            g.cycles(6);
            co_return c.r[v0].d[0];
        }
        clean::leave_in_v1(c, fin_ronda::gana_equipo_1);
        g.cycles(3);
        g.write32(match + partida::tipo_fin, fin_ronda::gana_equipo_1);
        co_await g.loop(0x0027A220u);
        g.cycles(7);
        co_return c.r[v0].d[0];
    }

    g.write_float(match + partida::vida_final_1, g.read_float(first + luchador::estado_vida));
    g.write_float(match + partida::vida_final_2, g.read_float(second + luchador::estado_vida));
    g.write16(match + partida::veces_resucitado_1, g.read16(first + luchador::veces_resucitado));
    g.write16(match + partida::veces_resucitado_2, g.read16(second + luchador::veces_resucitado));
    clean::leave_in_f0(c, clean::kZero);

    std::uint32_t result = fin_ronda::sin_decidir;
    const bool first_down = out_of_life(first);
    g.cycles(first_down ? 18 : 17);
    if (first_down) {
        const bool second_down = out_of_life(second);
        g.cycles(second_down ? 10 : 9);
        if (second_down) {
            result = fin_ronda::doble_ko;
            g.cycles(4);
            g.write8(match + partida::tiempo_agotado, 0u);
        } else {
            co_await g.loop(0x0027A1D8u);
        }
    }
    if (result == fin_ronda::sin_decidir) {
        bool knock_out = out_of_life(first);
        g.cycles(5);
        if (!knock_out) {
            knock_out = out_of_life(second);
            clean::leave_in_f0(c, g.read_float(second + luchador::estado_vida));
            g.cycles(4);
        }
        if (knock_out) {
            g.write8(match + partida::tiempo_agotado, 0u);
            clean::leave_in_f0(c, clean::kZero);
            result = out_of_life(first) ? fin_ronda::gana_equipo_2 : fin_ronda::gana_equipo_1;
            g.cycles(9);
        } else {
            const std::uint32_t status_1 = u32(first) + luchador::estado, status_2 = u32(second) + luchador::estado;
            g.cycles(3);
            const std::int16_t score = i16(u16(co_await g.invoke(fn::fighter_status_compare_life_score_002B4670, 0x0027A208u, status_1, status_2)));
            g.cycles(4);
            if (score == 0) {
                clean::leave_in_v1(c, fin_ronda::empate);
                g.write32(match + partida::tipo_fin, fin_ronda::empate);
                g.cycles(9);
                co_return c.r[v0].d[0];
            }
            g.cycles(3);
            const std::int16_t score_again = i16(u16(co_await g.invoke(fn::fighter_status_compare_life_score_002B4670, 0x0027A274u, status_1, status_2)));
            result = score_again == 1 ? fin_ronda::gana_equipo_1 : fin_ronda::gana_equipo_2;
            g.cycles(score_again == 1 ? 7 : 8);
        }
    }
    clean::leave_in_v1(c, result);
    g.write32(match + partida::tipo_fin, result);
    co_await g.loop(0x0027A220u);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// ---- El estado de la partida al terminar la ronda ----

// match_record_round_end_result_values_00276B40(a0 = partida): anota como termino la ronda en partida+72: primero todo en cero, despues los puntajes que calcula
// combat_compute_round_result_scores_003B4390 con lo que hizo el primer luchador, los segundos del reloj y, en la carrera, cuantos rivales vencio.
// MOD-HOOK: lo que cuenta para el puntaje de la ronda: cosmo, danio recibido, veces que resucito y medidor del primer luchador, en ese orden.
Task match_record_round_end_result_values_00276B40(Guest &g) {
    constexpr std::uint32_t kResult = 72u;  // de la partida: las notas y puntos de la ronda
    constexpr std::uint32_t kResultSeconds = 6u, kResultBeaten = 8u, kResultNote = 16u, kNoNote = 0xFFFFu;
    constexpr std::uint32_t kClockSeconds = 84u;  // del reloj: el decimal que se anota (no es reloj_combate::segundos)
    constexpr std::uint32_t kDemonFist = 2u, kStory = 1u;
    Cpu &c = *g.c;
    const std::uint32_t match = u32(g.arg(0)), result = match + kResult;
    const auto combat = [&] { return g.read32(match + partida::combate); };

    for (std::uint32_t at = 0; at < kResultNote; at += 2u) g.write16(result + at, 0u);
    g.write16(result + kResultNote, kNoNote);
    for (const std::uint32_t at : {20u, 24u, 28u, 32u}) g.write32(result + at, 0u);
    for (const std::uint32_t at : {36u, 37u, 38u}) g.write8(result + at, 0u);
    g.cycles(28);
    const std::uint32_t fighter = u32(co_await g.invoke(fn::team_get_fighter_0028A510, 0x00276BB0u, combat() + combate::equipos, 0));
    const std::uint32_t record = fighter + luchador::registro_combate;
    const std::uint32_t kind = g.read32(match + partida::tipo_partida);
    const bool is_race = kind == tipo_partida::carrera;
    g.cycles(kind == kDemonFist ? 9 : kind == kStory ? 12 : 16);

    const Float cosmo = (co_await g.invoke(fn::get_float_96_or_default_200_002B4550, 0x00276BF8u, fighter + luchador::estado)).f0;
    g.cycles(3);
    co_await g.invoke(fn::set_float_at_12_003B5330, 0x00276C04u, record, cosmo);
    g.cycles(3);
    const std::uint32_t damage = clean::to_u16_points(c, g.read_float(fighter + luchador::estado_danio_acumulado));
    co_await g.invoke(fn::set_short_at_28_if_byte_0_set_003B51E0, 0x00276C54u, record, damage);
    g.cycles(3);
    co_await g.invoke(fn::set_short_at_30_if_byte_0_set_003B51B0, 0x00276C60u, record, g.read16(fighter + luchador::veces_resucitado));
    g.cycles(3);
    const std::uint32_t gauge = clean::to_u16_points(c, g.read_float(fighter + luchador::estado + estado_luchador::medidor));
    co_await g.invoke(fn::set_short_at_42_if_byte_0_set_003B50C0, 0x00276CB0u, record, gauge);
    g.cycles(4);
    co_await g.invoke(fn::combat_compute_round_result_scores_003B4390, 0x00276CC0u, record, is_race ? 1 : 0, result);

    const std::uint32_t clock = g.read32(g.read32(combat() + combate::hud) + hud::reloj);
    g.cycles(5);
    const Float seconds = g.read_float(clock + kClockSeconds);
    g.write16(result + kResultSeconds, clean::to_u16_points(c, seconds));
    // Lo que el original deja en v1 y f0 al convertir; de 2^31 en adelante convierte lo que pasa de ahi.
    constexpr std::uint32_t kTwoTo31 = 0x4F000000u;
    const bool huge = (c.fcr31 & kFpuCondition) != 0u;
    clean::leave_in_v1(c, word(huge ? 0x80000000u : clock));
    clean::leave_in_f0(c, Float{fp::cvt_w_s(huge ? g.sub(seconds, Float{kTwoTo31}).bits : seconds.bits)});
    if (is_race) {
        const std::uint32_t beaten = g.read16(g.read32(combat() + combate::guion) + guion_eventos_combate::luchadores_resueltos);
        clean::leave_in_v1(c, beaten);
        g.write16(result + kResultBeaten, beaten);
        g.cycles(5);
        co_await g.loop(0x00276D18u);
    }
    g.cycles(8);
    co_return c.r[v0].d[0];
}

// match_state_07_round_end_00277230(a0 = partida): el estado 7 de la partida, un paso por cuadro (partida::paso). Si marca_salida_a_estado_7 esta prendida, primero la camara lenta
// (combat_update_timer_with_periodic_sound_0027DFB0); despues espera a que los luchadores queden quietos, deja pasar dato::fin_ronda_espera (60 cuadros), decide quien
// gano y pasa al estado que sigue. Los pasos 10, 11 y 12 son de aca: no tienen que ver con los estados 10, 11 y 12.
// MOD-HOOK: la pausa entre el ultimo golpe y el resultado: dato::fin_ronda_espera (60). Cuenta desde que los dos estan quietos.
// MOD-HOOK: adonde va la partida segun el resultado (pose del ganador, repetir, tiempo agotado): `next`, en el paso kStepFinish.
Task match_state_07_round_end_00277230(Guest &g) {
    constexpr std::uint32_t kStepStart = 0u, kStepSlowMotion = 1u, kStepResetWait = 10u, kStepWait = 11u, kStepFinish = 12u;
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t match = u32(self);
    const auto combat = [&] { return g.read32(match + partida::combate); };
    const auto next_step = [&] {
        const std::uint32_t next = g.read16(match + partida::paso) + 1u;
        g.write16(match + partida::paso, next);
        g.cycles(4);
        return next;
    };

    const std::uint32_t step = g.read16(match + partida::paso);
    g.cycles(step == kStepFinish ? 8 : step == kStepWait ? 11 : step == kStepResetWait ? 14 : step == kStepSlowMotion ? 17 : 19);
    clean::leave_in_v1(c, step == kStepFinish ? kStepFinish : step == kStepWait ? kStepWait : step == kStepResetWait ? kStepResetWait : kStepSlowMotion);
    switch (step) {
    case kStepStart: {
        g.write8(combat() + combate::control_bloqueado, 1u);
        g.cycles(4);
        co_await g.invoke(fn::combat_reset_veil_time_and_sound_0027E220, 0x00277294u, combat());
        const bool slow_motion = g.read8(match + partida::marca_salida_a_estado_7) != 0u;
        g.cycles(3);
        if (slow_motion) {
            clean::leave_in_v1(c, next_step());
        } else {
            clean::leave_in_v1(c, kStepResetWait);
            g.write16(match + partida::paso, kStepResetWait);
            g.cycles(3);
        }
        break;
    }
    case kStepSlowMotion: {
        g.cycles(2);
        const bool finished = co_await g.invoke(fn::combat_update_timer_with_periodic_sound_0027DFB0, 0x002772C4u, combat()) != 0u;
        g.cycles(2);
        if (!finished) {
            g.cycles(4);
            co_return c.r[v0].d[0];
        }
        const std::uint32_t veil = g.read32(g.read32(g.read32(combat() + kVeil) + kVeilNode) + kNodeObject);
        g.cycles(8);
        co_await g.invoke(g.read32(g.read32(veil + kNodeObjectTable) + kHideMethod), 0x002772ECu, veil, 1);
        clean::leave_in_v1(c, kStepResetWait);
        g.write16(match + partida::paso, kStepResetWait);
        g.cycles(3);
        break;
    }
    case kStepResetWait:
        g.write_float(match + partida::espera, clean::kZero);
        next_step();
        [[fallthrough]];
    case kStepWait: {
        g.cycles(2);
        const bool settled = co_await g.invoke(fn::match_active_fighters_settled_for_finish_0027A340, 0x00277310u, self) != 0u;
        g.cycles(2);
        if (!settled) {
            g.cycles(4);
            co_return c.r[v0].d[0];
        }
        const Float waited = g.add(g.read_float(match + partida::espera), g.read_float(combat() + combate::dt));
        const Float pause = g.read_float(dato::fin_ronda_espera);
        const bool waiting = clean::less(c, waited, pause);
        g.write_float(match + partida::espera, waited);
        clean::leave_in_v1(c, 0x00470000u);  // la mitad alta de la direccion de la pausa
        clean::leave_in_f0(c, pause);
        g.cycles(9);
        if (waiting) {
            g.cycles(4);
            co_return c.r[v0].d[0];
        }
        g.cycles(2);
        co_await g.invoke(fn::match_resolve_round_end_type_0027A0F0, 0x00277344u, self);
        clean::leave_in_v1(c, next_step());
        break;
    }
    case kStepFinish: {
        const bool time_up = g.read8(match + partida::tiempo_agotado) != 0u;
        g.cycles(3);
        std::uint32_t next = paso_partida::espera_sonido;
        if (!time_up) {
            const std::uint32_t result = g.read32(match + partida::tipo_fin);
            const bool has_winner = result == fin_ronda::gana_equipo_1 || result == fin_ronda::gana_equipo_2;
            next = has_winner ? paso_partida::victoria_o_derrota : paso_partida::sonido_cierre;
            // El original compara de a uno: empate, doble K.O., sin decidir, gana el segundo, gana el primero.
            g.cycles(result == fin_ronda::empate ? 8 : result == fin_ronda::doble_ko ? 11 : result == fin_ronda::sin_decidir ? 13 : result == fin_ronda::gana_equipo_2 ? 17 : 20);
        }
        g.write16(match + partida::estado, next);
        g.write16(match + partida::paso, subpaso_partida::inicia_estado);
        g.write8(match + partida::marca_salida_a_estado_7, 0u);
        if (time_up) {
            g.cycles(5);
            co_await g.loop(0x002773C8u);
        }
        g.cycles(2);
        co_await g.invoke(fn::match_record_round_end_result_values_00276B40, 0x002773D0u, self);
        break;
    }
    default:  // un paso que no existe
        g.cycles(2);
        break;
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// ---- El ganador y el perdedor ----

// match_set_winner_loser_from_teams_0027D160(a0 = combate, a1 = equipo que gana, a2 = musica del final): pasa el combate a la pose de victoria con el luchador en juego de cada equipo.
// MOD-HOOK: que musica suena al final: `a2`, que queda en combate::voz_final (1 WIN.ADX, 0 FAIL.ADX). La elige el estado 9 de la partida (match_state_09_win_or_lose_00276E20).
Task match_set_winner_loser_from_teams_0027D160(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t combat = u32(self), winner_team = g.arg(1) & 0xFFFFu, loser_team = (winner_team + 1u) & 1u;
    const std::uint32_t music = u32(g.arg(2));
    const auto fighter_of = [&](std::uint32_t team) { return clean::active_fighter(c, combat + combate::equipos + team * clean::kTeamBytes); };

    g.cycles(25);
    const std::uint32_t winner = fighter_of(winner_team);
    g.cycles(4);
    const std::uint32_t loser = fighter_of(loser_team);
    g.cycles(2);
    const std::uint64_t usable_winner = co_await g.invoke(fn::return_self_if_field_84_zero_002B0C30, 0x0027D210u, winner);
    g.cycles(3);
    const std::uint64_t usable_loser = co_await g.invoke(fn::return_self_if_field_84_zero_002B0C30, 0x0027D21Cu, loser);
    g.cycles(4);
    co_await g.invoke(fn::battle_set_winner_and_loser_0027D250, 0x0027D22Cu, self, usable_winner, usable_loser);
    g.write8(combat + combate::voz_final, music);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// ---- La camara lenta del final ----

// combat_update_timer_with_periodic_sound_0027DFB0(a0 = combate): un cuadro de la camara lenta que cierra una pelea. El combate va a dato::camara_lenta_escala (un decimo) y, mientras
// dura, un sonido se repite cada vez mas bajo y un velo oscurece la pantalla de a poco. Devuelve 1 al terminar, con el tiempo de vuelta a lo normal. Todas las duraciones
// estan en cuadros de tiempo real: se multiplican por la escala porque combate::dt ya viene frenado.
// MOD-HOOK: cuanto dura la camara lenta y que tan lenta es: dato::camara_lenta_duracion (180 cuadros) y dato::camara_lenta_escala (0,1).
// MOD-HOOK: el velo: entre que cuadros aparece (dato::camara_lenta_velo_desde y camara_lenta_velo_hasta, 10 y 80) y cuanto tapa (camara_lenta_velo_opacidad, 0,65).
// MOD-HOOK: el sonido: cada cuanto (dato::camara_lenta_sonido_cada, 20) y el volumen, que baja de 127 a la mitad (`volume`).
Task combat_update_timer_with_periodic_sound_0027DFB0(Guest &g) {
    constexpr std::uint32_t kSoundFighter = 2216u, kFighterSound = 2220u, kCommonSound = 2224u;  // del combate: quien suena, que sonido suyo y que sonido comun (0: ninguno)
    constexpr std::uint32_t kPan = 64u;                                                         // al centro
    constexpr std::uint32_t kVeilSprite = 8u, kSpriteColor = 192u, kSpriteTable = 8u, kRefreshMethod = 36u;
    constexpr Float kHalf{f32(0.5f)}, kFullVolume{f32(127.0f)};
    // Los puntos de retorno del original al mostrar el velo: mientras aparece y ya entero.
    struct VeilReturns {
        std::uint32_t opacity, refresh, show;
    };
    constexpr VeilReturns kGrowing{0x0027E0B4u, 0x0027E0C8u, 0x0027E0E4u}, kWhole{0x0027E110u, 0x0027E124u, 0x0027E140u};
    Cpu &c = *g.c;
    const std::uint32_t combat = u32(g.arg(0));
    const auto set_time_scale = [&](Float scale) {
        g.write_float(combat + combate::duracion_escala_tiempo, clean::kZero);
        g.write_float(combat + combate::escala_tiempo_pedida, clean::kZero);
        g.write8(combat + combate::escala_tiempo_aplicada, 0u);
        g.write_float(combat + combate::escala_tiempo, scale);
    };

    const Float scale = g.read_float(dato::camara_lenta_escala);
    set_time_scale(scale);
    const Float duration = g.mul(g.read_float(dato::camara_lenta_duracion), scale);
    const Float elapsed = g.add(g.read_float(combat + combate::tiempo_acumulado), g.read_float(combat + combate::dt));
    const bool running = clean::less_or_equal(c, elapsed, duration);
    g.write_float(combat + combate::tiempo_acumulado, elapsed);
    g.cycles(32);
    if (!running) {
        set_time_scale(clean::kOne);
        clean::leave_in_f0(c, elapsed);
        g.cycles(6);
        co_await g.loop(0x0027E140u);
        g.cycles(9);
        co_return 1u;
    }

    // El sonido.
    const std::uint32_t sound_clock = combat + combate::camara_pelea + camara_pelea::reloj_sonido_periodico;
    const Float period = g.mul(g.read_float(dato::camara_lenta_sonido_cada), scale);
    const Float since_last = g.add(g.read_float(sound_clock), g.read_float(combat + combate::dt));
    const bool sound_due = !clean::less_or_equal(c, since_last, period);
    g.write_float(sound_clock, since_last);
    g.cycles(9);
    if (sound_due) {
        g.write_float(sound_clock, g.sub(since_last, period));
        const Float left = g.sub(clean::kOne, g.div(g.read_float(combat + combate::tiempo_acumulado), duration));
        const Float volume = g.mul_add(kHalf, kHalf, left);
        const auto midi_volume = [&] { return fp::cvt_w_s(g.mul(kFullVolume, volume).bits); };
        const std::uint32_t fighter = g.read32(combat + kSoundFighter);
        g.cycles(12);
        if (fighter != 0u) {
            const std::uint32_t sound = g.read32(combat + kFighterSound);
            g.cycles(3);
            if (sound != 0u) {
                const std::uint32_t bank = g.read32(fighter + luchador::banco_sonidos);
                g.cycles(3);
                if (bank != 0u) {
                    g.cycles(8);
                    co_await g.invoke(fn::sound_bank_play_001CC8C0, 0x0027E1CCu, bank, sound, midi_volume(), kPan);
                }
            }
        }
        const std::uint32_t common_sound = g.read32(combat + kCommonSound);
        g.cycles(3);
        if (common_sound != 0u) {
            g.cycles(9);
            co_await g.invoke(fn::sound_bank_play_001CC8C0, 0x0027E1FCu, g.read32(combat + combate::banco_sonidos), common_sound, midi_volume(), kPan);
            g.cycles(2);
        }
        co_await g.loop(0x0027E054u);
    }

    // El velo: nada al principio, despues crece y al final queda entero.
    const Float now = g.read_float(combat + combate::tiempo_acumulado);
    const Float from = g.mul(g.read_float(dato::camara_lenta_velo_desde), scale), to = g.mul(g.read_float(dato::camara_lenta_velo_hasta), scale);
    const bool not_yet = clean::less(c, now, from);
    clean::leave_in_v1(c, 0x00470000u);  // la mitad alta de la direccion de los datos
    clean::leave_in_f0(c, to);
    g.cycles(11);
    bool growing = false, whole = false;
    if (!not_yet) {
        growing = clean::less(c, now, to);
        g.cycles(3);
    }
    if (!growing) {
        whole = !clean::less(c, now, to);
        g.cycles(3);
    }
    if (growing || whole) {
        const VeilReturns &at = growing ? kGrowing : kWhole;
        const std::uint32_t veil = g.read32(combat + kVeil);
        Float opacity = g.read_float(dato::camara_lenta_velo_opacidad);
        if (growing) opacity = g.mul(opacity, g.div(g.sub(now, from), g.sub(to, from)));
        g.cycles(growing ? 10 : 6);
        co_await g.invoke(fn::set_float_at_12_0015F010, at.opacity, g.read32(veil + kVeilSprite) + kSpriteColor, opacity);
        const std::uint32_t sprite = g.read32(veil + kVeilSprite);
        g.cycles(5);
        co_await g.invoke(g.read32(g.read32(sprite + kSpriteTable) + kRefreshMethod), at.refresh, sprite);
        const std::uint32_t shown = g.read32(g.read32(g.read32(combat + kVeil) + kVeilNode) + kNodeObject);
        g.cycles(7);
        co_await g.invoke(g.read32(g.read32(shown + kNodeObjectTable) + kHideMethod), at.show, shown, 0);
    }
    g.cycles(growing ? 10 : 9);
    co_return 0u;
}

// ---- Preparar la ronda ----

// match_state_04_prepare_round_002783C0(a0 = partida): el estado 4 de la partida, en un solo cuadro: limpia el escenario, pone el reloj, deja a cada participante como dice su
// configuracion (cosmo, medidor, vida y factores de danio), vuelve a poner a los luchadores en su lugar, reinicia guion, puntajes, musica y fundido, y pasa al estado 5 (la entrada).
// MOD-HOOK: el tiempo de la ronda: partida::tiempo, en segundos; con 0 el reloj se esconde y no hay limite.
// MOD-HOOK: con que vida, cosmo y medidor empieza cada participante: su configuracion (kCosmo, kGauge, configuracion_partida::vida_inicial). La vida no pasa de kMaxLife.
// MOD-HOOK: ventajas por participante: kDamageDealt y kDamageTaken son los factores de danio con los que empieza la ronda.
Task match_state_04_prepare_round_002783C0(Guest &g) {
    constexpr std::uint32_t kEntranceState = 5u;  // el estado de la partida que sigue
    constexpr std::uint32_t kDemonFist = 2u, kStory = 1u;  // partida::tipo_partida, ademas de los que tienen nombre
    constexpr std::uint32_t kSlots = 32u, kParticipantBytes = 448u, kFighters = 160u, kNoCharacter = 255u;  // kFighters: de la partida, un luchador por participante
    constexpr std::uint32_t kCosmo = 16u, kGauge = 120u, kDamageDealt = 420u, kDamageTaken = 424u;       // de la configuracion de un participante
    constexpr std::uint32_t kFirstDamageDealt = 276u, kFirstDamageTaken = 280u;  // de estado_luchador: copia de los dos factores como empezaron
    constexpr std::uint32_t kClockWasSet = 64u, kClockHidden = 2u;               // bits de reloj_combate::banderas
    constexpr Float kAlmostOne{0x3F7D70A4u}, kMaxLife{f32(200.0f)};              // 0,99
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t match = u32(self);
    const auto combat = [&] { return g.read32(match + partida::combate); };

    const std::uint32_t step = g.read16(match + partida::paso);
    clean::leave_in_v1(c, step);
    g.cycles(11);
    if (step != subpaso_partida::inicia_estado) {
        g.cycles(10);
        co_return c.r[v0].d[0];
    }
    g.cycles(2);
    const std::uint32_t loading_game = u32(co_await g.invoke(fn::get_game_001363C0, 0x002783FCu));
    g.write8(loading_game + juego::carga_en_curso, 1u);
    const std::uint32_t stage = g.read32(combat() + combate::escenario);
    g.cycles(5);
    if (stage != 0u) {
        g.cycles(2);
        co_await g.invoke(fn::stage_grid_clear_field_70_all_cells_00160640, 0x00278418u, stage);
        g.cycles(2);
        co_await g.invoke(fn::stage_reset_elements_before_round_002AEDD0, 0x00278420u, stage);
    }

    // El reloj.
    const std::uint32_t seconds = g.read16(match + partida::tiempo);
    g.cycles(3);
    if (seconds == 0u) {
        g.cycles(4);
        co_await g.invoke(fn::hud_clock_place_hidden_001C6D50, 0x00278628u, g.read32(g.read32(combat() + combate::hud) + hud::reloj));
        g.cycles(2);
        co_await g.loop(0x00278500u);
    } else {
        const std::uint32_t clock = g.read32(g.read32(combat() + combate::hud) + hud::reloj);
        g.write16(clock + reloj_combate::banderas, g.read16(clock + reloj_combate::banderas) | kClockWasSet);
        g.cycles(10);
        // Segundos enteros y casi uno mas, para que el primero se vea completo.
        const Float whole = Guest::from_int(clean::to_u16_points(c, Guest::from_int(seconds)));
        g.write_float(clock + reloj_combate::segundos, g.add(kAlmostOne, whole));
        g.cycles(12);
    }
    const std::uint32_t shown_clock = g.read32(g.read32(combat() + combate::hud) + hud::reloj);
    g.write16(shown_clock + reloj_combate::banderas, g.read16(shown_clock + reloj_combate::banderas) & ~kClockHidden);
    g.cycles(7);

    // Cada participante, como dice su configuracion.
    co_await g.invoke(fn::fighters_setup_status_all_slots_0027FD70, 0x0027851Cu, combat());
    g.cycles(1);
    for (std::uint32_t index = 0;;) {
        const std::uint32_t settings = match + partida::participantes + index * kParticipantBytes;
        const std::uint32_t character = g.read16(settings + configuracion_partida::personaje);
        g.cycles(9);
        if (character == kNoCharacter) {
            g.cycles(1);
        } else {
            const std::uint64_t status = word(g.read32(match + kFighters + 4u * index) + luchador::estado);
            g.cycles(6);
            const Float cosmo = (co_await g.invoke(fn::get_float_96_or_default_200_002B4550, 0x00278648u, settings + kCosmo)).f0;
            g.cycles(3);
            co_await g.invoke(fn::fighter_update_cosmo_002B43A0, 0x00278654u, status, cosmo);
            const Float gauge = g.read_float(settings + kGauge);
            const bool default_gauge = clean::equal(c, gauge, clean::kZero);
            g.cycles(6);
            if (default_gauge) {  // el que le toca al personaje
                g.cycles(3);
                co_await g.invoke(fn::fighter_status_set_gauge_level_002B3F20, 0x002786DCu, status, g.read16(settings + configuracion_partida::personaje), gauge);
                g.cycles(2);
                co_await g.loop(0x00278678u);
            } else {
                g.cycles(2);
                co_await g.invoke(fn::fighter_status_set_gauge_count_levels_002B40B0, 0x00278674u, status, gauge);
                g.cycles(1);
            }
            Float life = g.read_float(settings + configuracion_partida::vida_inicial);
            g.cycles(7);
            if (!clean::less_or_equal(c, life, kMaxLife)) {
                life = kMaxLife;
                g.cycles(1);
            }
            g.write_float(status + estado_luchador::vida, life);
            g.cycles(5);
            co_await g.invoke(fn::fighter_status_set_float_268_002B4330, 0x002786ACu, status, g.read_float(settings + kDamageDealt));
            g.cycles(4);
            co_await g.invoke(fn::set_float_at_272_002B4320, 0x002786BCu, status, g.read_float(settings + kDamageTaken));
            g.write_float(status + kFirstDamageDealt, g.read_float(settings + kDamageDealt));
            g.write_float(status + kFirstDamageTaken, g.read_float(settings + kDamageTaken));
            g.cycles(5);
            co_await g.loop(0x00278548u);
        }
        g.cycles(5);
        if (++index == kSlots) break;
        co_await g.loop(0x00278520u);
    }

    // El combate, el guion y los luchadores en su lugar.
    g.write8(combat() + combate::saltar_entrada, 0u);
    g.write8(combat() + combate::camara_pelea + camara_pelea::guion_pide_fin_combate, 0u);
    g.write16(combat() + combate::camara_pelea + camara_pelea::indice_colocacion_escena, 0u);
    const std::uint32_t script = g.read32(combat() + combate::guion);
    g.cycles(10);
    if (script != 0u) {
        g.cycles(2);
        co_await g.invoke(fn::event_script_start_00333740, 0x0027858Cu, script);
    }
    g.cycles(2);
    co_await g.invoke(fn::combat_reset_fighters_for_round_00280420, 0x00278594u, combat());

    // Los tipos de partida que llevan puntaje.
    const std::uint32_t kind = g.read32(match + partida::tipo_partida);
    const bool is_race = kind == tipo_partida::carrera, is_demon_fist = kind == kDemonFist;
    g.cycles(is_race ? 4 : is_demon_fist ? 7 : 10);
    if (is_race || is_demon_fist || kind == kStory) {
        g.cycles(4);
        const std::uint32_t first = u32(co_await g.invoke(fn::team_get_fighter_0028A510, 0x002786F8u, combat() + combate::equipos, 0));
        const std::uint32_t record = first + luchador::registro_combate;
        g.cycles(3);
        co_await g.invoke(fn::match_result_reset_round_fields_003B5370, 0x00278704u, record);
        g.cycles(3);
        g.write8(record, 1u);
        co_await g.loop(0x002785BCu);
    }

    // La musica desde el principio, el fundido que abre la imagen y el estado que sigue.
    g.cycles(2);
    co_await g.invoke(fn::combat_restart_stream_from_file_00281900, 0x002785C4u, combat());
    g.cycles(2);
    const std::uint32_t game = u32(co_await g.invoke(fn::get_game_001363C0, 0x002785CCu));
    std::uint32_t camera_tasks = g.read32(game + juego::camara_principal);
    g.cycles(3);
    if (camera_tasks != 0u) {
        camera_tasks += camara::gestor_tareas;
        g.cycles(1);
    }
    g.cycles(6);
    co_await g.invoke(fn::object_reset_rows_and_notify_00189000, 0x002785F4u, screen_fade(g, combat()), camera_tasks,
                      g.read_float(dato::paso_fundido_pantalla));
    g.write8(combat() + combate::control_bloqueado, 1u);
    g.write8(match + partida::participantes + configuracion_partida::bandera_recorrido, 0u);
    g.write16(match + partida::estado, kEntranceState);
    g.write16(match + partida::paso, subpaso_partida::inicia_estado);
    clean::leave_in_v1(c, kEntranceState);
    g.cycles(9);
    g.write8(match + partida::marca_salida_a_estado_7, 0u);
    co_await g.loop(0x002783ECu);
    g.cycles(10);
    co_return c.r[v0].d[0];
}

// ---- Salir de la partida ----

// match_step_end_fade_and_state_14_00276730(a0 = partida): los tres pasos para salir de una partida a medio jugar (el estado 13: la pausa, una leccion o una escena piden terminar).
// Empieza a oscurecer la imagen, corta la musica y anota como quedaron los luchadores; espera a que la imagen termine de oscurecerse; y cuando el combate esta en la fase de pelea
// da la partida por terminada (estado 14).
// MOD-HOOK: salir sin anotar nada: no llamar a match_record_round_end_result_values_00276B40. El tiempo del fundido: dato::paso_fundido_pantalla.
Task match_step_end_fade_and_state_14_00276730(Guest &g) {
    constexpr std::uint32_t kStart = 0u, kFinish = 2u;  // el 1 espera el fundido (partida::paso)
    constexpr std::uint32_t kScale = 20u, kScaleApplied = 32u, kScaleAsked = 36u, kScaleLength = 40u;  // de dato::nodo_tiempo_combate, como los de un luchador
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t match = u32(self);
    const auto combat = [&] { return g.read32(match + partida::combate); };

    const bool frozen = g.read8(match + partida::congela_al_salir) != 0u;
    g.cycles(7);
    if (frozen) {
        g.write32(dato::nodo_tiempo_combate + kScaleLength, 0u);
        g.write32(dato::nodo_tiempo_combate + kScaleAsked, 0u);
        g.write8(dato::nodo_tiempo_combate + kScaleApplied, 0u);
        g.write32(dato::nodo_tiempo_combate + kScale, 0u);
        g.cycles(7);
        co_await g.loop(0x0027674Cu);
    }

    const std::uint32_t step = g.read16(match + partida::paso);
    g.cycles(4);
    if (step == kFinish) {
        const bool fighting = g.read16(combat()) == fase_combate::pelea;
        g.cycles(5);
        if (!fighting) {
            clean::leave_in_v1(c, 1u);
            g.cycles(5);
            co_return c.r[v0].d[0];
        }
        g.write16(match + partida::estado, paso_partida::terminada);
        g.write16(match + partida::paso, kStart);
        g.write8(match + partida::marca_salida_a_estado_7, 0u);
        clean::leave_in_v1(c, paso_partida::terminada);
        g.cycles(10);
        co_return c.r[v0].d[0];
    }
    g.cycles(3);
    if (step > kFinish) {
        clean::leave_in_v1(c, 1u);
        g.cycles(10);
        co_return c.r[v0].d[0];
    }

    if (step == kStart) {
        g.cycles(4);
        const std::uint32_t game = u32(co_await g.invoke(fn::get_game_001363C0, 0x00276780u));
        std::uint32_t camera_tasks = g.read32(game + juego::camara_principal);
        g.cycles(3);
        if (camera_tasks != 0u) {
            camera_tasks += camara::gestor_tareas;
            g.cycles(2);
        }
        g.cycles(6);
        co_await g.invoke(fn::screen_fade_start_00188F20, 0x0027687Cu, screen_fade(g, combat()), camera_tasks, g.read_float(dato::paso_fundido_pantalla));
        g.cycles(4);
        co_await g.invoke(fn::combat_stop_stream_and_sound_bank_00281850, 0x0027688Cu, combat(), g.read_float(dato::duracion_fundido_audio_un_tercio));
        g.write8(match + partida::hubo_continuar, 0u);
        g.write8(match + partida::tiempo_agotado, 0u);
        g.write8(match + partida::va_a_continuar, 0u);
        g.write32(match + partida::tipo_fin, fin_ronda::sin_decidir);

        // Como quedaron: la vida y las veces que resucito cada uno. En la carrera hay uno solo.
        g.cycles(8);
        const std::uint32_t first = u32(co_await g.invoke(fn::team_get_fighter_0028A510, 0x002768ACu, combat() + combate::equipos, 0));
        g.cycles(5);
        const std::uint32_t second = u32(co_await g.invoke(fn::team_get_fighter_0028A510, 0x002768C0u, combat() + combate::equipo_segundo, 0));
        const bool is_race = g.read8(combat() + combate::sin_entrada) == 0u;
        g.cycles(4);
        if (is_race) {
            co_await g.loop(0x002767B8u);
            g.write_float(match + partida::vida_final_1, g.read_float(first + luchador::estado_vida));
            g.write16(match + partida::veces_resucitado_1, g.read16(first + luchador::veces_resucitado));
            g.cycles(4);
        } else {
            const Float first_life = g.read_float(first + luchador::estado_vida);
            g.cycles(2);
            co_await g.loop(0x00276798u);
            g.write_float(match + partida::vida_final_1, first_life);
            g.write_float(match + partida::vida_final_2, g.read_float(second + luchador::estado_vida));
            g.write16(match + partida::veces_resucitado_1, g.read16(first + luchador::veces_resucitado));
            const std::uint32_t second_revived = g.read16(second + luchador::veces_resucitado);
            g.cycles(8);
            g.write16(match + partida::veces_resucitado_2, second_revived);
        }
        g.cycles(2);
        co_await g.invoke(fn::match_record_round_end_result_values_00276B40, 0x002767D0u, self);
        g.write16(match + partida::paso, g.read16(match + partida::paso) + 1u);
        g.cycles(3);
    }

    // Espera a que la imagen termine de oscurecerse.
    g.cycles(6);
    co_await g.invoke(fn::screen_fade_update_00188AC0, 0x002767F4u, screen_fade(g, combat()), g.read_float(dato::paso_tiempo_por_cuadro));
    g.cycles(4);
    const std::uint64_t dark = co_await g.invoke(fn::screen_fade_is_done_00188A10, 0x00276804u, screen_fade(g, combat()));
    g.cycles(2);
    if (dark == 0u) {
        g.cycles(5);
        co_return dark;
    }
    const std::uint32_t next_step = g.read16(match + partida::paso) + 1u;
    clean::leave_in_v1(c, next_step);
    g.cycles(4);
    g.write16(match + partida::paso, next_step);
    g.cycles(6);
    co_return dark;
}

// match_step_teardown_by_state_420_00276280(a0 = partida): el estado 14 de la partida: desarmarla, un paso por cuadro (partida::paso). Avisa a todos que se termina y corta el sonido;
// espera a que no quede ningun archivo cargando ni sonando; borra las partes del combate, despues el combate, y al final los participantes y la partida misma.
// MOD-HOOK: lo que un mod haya creado para la pelea se suelta en kAnnounce (el combate todavia existe) o en kDeleteParts.
Task match_step_teardown_by_state_420_00276280(Guest &g) {
    constexpr std::uint32_t kAnnounce = 0u, kWaitIdle = 1u, kDeleteParts = 2u, kDeleteCombat = 3u, kDeleteMatch = 4u;  // partida::paso
    constexpr std::uint32_t kTable = 56u;                                                                              // de la partida, del combate y de cualquier tarea
    constexpr std::uint32_t kEndingMethod = 84u, kIsIdleMethod = 88u;                                                  // de la partida
    constexpr std::uint32_t kDestroyMethod = 44u, kFreeMemory = 1u, kCloseMethod = 104u;
    constexpr std::uint32_t kParticipants = 288u, kParticipantCount = 32u;  // de la partida: la tarea que cargo a cada uno
    constexpr std::uint32_t kFadeEntryBytes = 40u, kEndStage = 3u;          // de una entrada del reproductor de flujos; lo que queda en partida::etapa_inicio
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t match = u32(self);
    const auto combat = [&] { return g.read32(match + partida::combate); };
    const auto method = [&](std::uint32_t object, std::uint32_t offset) { return g.read32(g.read32(object + kTable) + offset); };
    const auto next_step = [&](std::uint32_t next) {
        clean::leave_in_v1(c, next);
        g.write16(match + partida::paso, next);
    };

    const std::uint32_t step = g.read16(match + partida::paso);
    c.r[a1].d[0] = step;  // sobra del original: no se comprobo que los metodos de abajo no lo lean
    if (step == kDeleteMatch) {
        g.cycles(13);
        co_await g.invoke(fn::match_delete_loaded_members_0027A8A0, 0x0027649Cu, self);
        g.cycles(2);
        co_await g.invoke(fn::call_136980_if_set_then_136cf0_00136940, 0x002764A4u, self);
    } else if (step == kDeleteCombat) {
        g.cycles(17);
        if (combat() != 0u) {
            g.cycles(6);
            co_await g.invoke(method(combat(), kDestroyMethod), 0x00276480u, combat(), kFreeMemory);
            g.write32(match + partida::combate, 0u);
            g.cycles(1);
        }
        g.cycles(4);
        next_step(g.read16(match + partida::paso) + 1u);
    } else if (step == kDeleteParts) {
        g.cycles(20);
        if (combat() != 0u) {
            g.cycles(2);
            co_await g.invoke(fn::combat_drop_scene_parts_00283350, 0x0027644Cu, combat());
        }
        g.cycles(4);
        next_step(g.read16(match + partida::paso) + 1u);
    } else if (step == kWaitIdle) {
        g.cycles(24);
        const std::uint64_t idle = co_await g.invoke(method(match, kIsIdleMethod), 0x002763ECu, self);
        g.cycles(2);
        if (idle == 0u) {
            g.cycles(8);
            co_return idle;
        }
        g.cycles(2);
        co_await g.invoke(fn::get_game_001363C0, 0x002763FCu);
        g.cycles(2);
        std::uint32_t game = u32(co_await g.invoke(fn::get_game_001363C0, 0x00276404u));
        g.cycles(2);
        const std::uint64_t silent = co_await g.invoke(fn::entries_idle_001CE750, 0x0027640Cu, g.read32(game + juego::reproductor_flujos));
        g.cycles(2);
        if (silent == 0u) {
            g.cycles(8);
            co_return silent;
        }
        g.cycles(3);
        g.write32(match + partida::etapa_inicio, kEndStage);
        game = u32(co_await g.invoke(fn::get_game_001363C0, 0x00276420u));
        g.cycles(2);
        co_await g.invoke(fn::delete_member_48_0025CA60, 0x00276428u, g.read32(game));
        g.cycles(4);
        next_step(g.read16(match + partida::paso) + 1u);
    } else if (step == kAnnounce) {
        // Con una escena en curso, esperar.
        g.cycles(25);
        if (combat() != 0u) {
            g.cycles(2);
            const std::uint64_t no_scene = co_await g.invoke(fn::combat_attacker_and_victim_scenes_are_null_00281DC0, 0x002762F4u, combat());
            g.cycles(1);
            if ((no_scene & 0xFFu) == 0u) {
                clean::leave_in_v1(c, 0u);
                g.cycles(10);
                co_return no_scene;
            }
        }
        g.cycles(6);
        co_await g.invoke(method(match, kEndingMethod), 0x00276310u, self);

        // El combate y los participantes dejan de actualizarse.
        g.cycles(3);
        if (combat() != 0u) {
            g.cycles(2);
            co_await g.invoke(fn::call_136980_if_set_then_136cf0_00136940, 0x00276324u, combat());
            g.cycles(1);
            for (std::uint32_t i = 0;;) {
                const std::uint32_t participant = g.read32(match + kParticipants + 4u * i);
                g.cycles(6);
                if (participant != 0u) {
                    g.cycles(2);
                    co_await g.invoke(fn::call_136980_if_set_then_136cf0_00136940, 0x00276348u, participant);
                }
                g.cycles(5);
                if (++i == kParticipantCount) break;
                co_await g.loop(0x00276328u);
            }
            g.cycles(2);
            co_await g.invoke(fn::combat_release_fighters_and_effects_0027F980, 0x00276364u, combat());
        }
        g.cycles(3);
        if (const std::uint32_t intro = g.read32(match + partida::dibujo_demostracion_1); intro != 0u) {
            g.cycles(4);
            co_await g.invoke(method(intro, kCloseMethod), 0x00276380u, intro);
        }
        g.cycles(3);
        if (const std::uint32_t intro = g.read32(match + partida::dibujo_demostracion_2); intro != 0u) {
            g.cycles(4);
            co_await g.invoke(method(intro, kCloseMethod), 0x0027639Cu, intro);
        }

        // Todo lo que suena se corta: un paso de fundido de 0 cuadros.
        const std::uint32_t no_time = c.r[sp].w[0] + 108u;
        g.cycles(2);
        g.write_float(no_time, clean::kZero);
        co_await g.invoke(fn::get_game_001363C0, 0x002763A4u);
        g.cycles(2);
        const std::uint32_t game = u32(co_await g.invoke(fn::get_game_001363C0, 0x002763ACu));
        const std::int32_t entries = i32(g.read32(dato::cantidad_entradas_fundido));
        const std::uint32_t streams = g.read32(game + juego::reproductor_flujos);
        g.cycles(8);
        std::uint32_t next = 0u;
        if (entries > 0) {
            g.cycles(1);
            for (std::int32_t i = 0;;) {
                g.cycles(4);
                co_await g.invoke(fn::update_fade_001CF3B0, 0x002764C0u, g.read32(streams + 4u) + kFadeEntryBytes * u32(i), no_time);
                g.cycles(4);
                if (++i == entries) break;
                co_await g.loop(0x002764B0u);
            }
            next = g.read16(match + partida::paso) + 1u;
            g.cycles(2);
            co_await g.loop(0x002763D0u);
        } else {
            next = g.read16(match + partida::paso) + 1u;
            g.cycles(1);
        }
        g.cycles(3);
        next_step(next);
    } else {
        clean::leave_in_v1(c, 1u);
        g.cycles(24);
    }
    g.cycles(9);
    co_return c.r[v0].d[0];
}

// ---- La charla con que termina la carrera ----

// El gestor de tareas de la camara principal, o 0 si no hay camara: donde se cuelgan el fundido y la ventana de la charla.
std::uint32_t main_camera_tasks(Guest &g, std::uint32_t game) {
    const std::uint32_t camera = g.read32(game + juego::camara_principal);
    g.cycles(3);
    if (camera == 0u) return 0u;
    g.cycles(1);
    return camera + camara::gestor_tareas;
}

// battle_phase_run_end_talk_0027BCB0(a0 = combate): la fase charla_fin_carrera. El que corrio llega y dice una frase, con voz y una ventana de texto; cuando la voz termina la imagen
// se oscurece y el combate avisa que la fase termino (combate::fin_fase_6). La pelea se sigue actualizando todo el tiempo.
// MOD-HOOK: que dice cada personaje: dato::voces_fin_carrera, un archivo por id. Solo hay cuatro (0 a 3): para que corra otro hay que elegirle voz aca.
// MOD-HOOK: la linea de texto que se muestra: kLine. Con que se oscurece la imagen: dato::paso_fundido_pantalla.
Task battle_phase_run_end_talk_0027BCB0(Guest &g) {
    constexpr std::uint32_t kStart = paso_fase_combate::inicio_fase, kWaitVoice = 1u, kWaitFade = 2u, kFinish = 3u;  // combate::paso
    constexpr std::uint32_t kStreamBytes = 40u, kNoVoice = 0xFFFFFFFFu;                                             // de una entrada del reproductor de flujos; combate::voz_charla
    constexpr std::uint32_t kWindowClosedMethod = 364u, kOpenWindowMethod = 372u, kCloseWindowMethod = 376u;
    constexpr std::uint32_t kLine = 1u;
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t combat = u32(self);
    const auto hud = [&] { return g.read32(combat + combate::hud); };
    const auto window = [&] { return g.read32(combat + combate::ventana_charla); };
    const auto window_method = [&](std::uint32_t offset) { return g.read32(g.read32(window() + ventana_de_dialogo::tabla_virtual) + offset); };
    const auto stream = [&](std::uint32_t streams, std::uint32_t voice) { return g.read32(streams + 4u) + kStreamBytes * voice; };
    const auto next_step = [&] {
        const std::uint32_t next = g.read16(combat + combate::paso) + 1u;
        clean::leave_in_v1(c, next);
        g.cycles(4);
        g.write16(combat + combate::paso, next);
    };

    g.cycles(7);
    co_await g.invoke(fn::battle_update_00281200, 0x0027BCCCu, self);
    g.cycles(3);
    const std::uint64_t fighter = co_await g.invoke(fn::team_get_fighter_0028A510, 0x0027BCD8u, combat + combate::equipos, 0);
    const std::uint32_t step = g.read16(combat + combate::paso);
    g.cycles(4);
    if (step == kFinish) {
        clean::leave_in_v1(c, 1u);
        g.write8(combat + combate::fin_fase_6, 1u);
        g.write16(combat + combate::fase, fase_combate::pelea);
        g.write16(combat + combate::paso, paso_fase_combate::inicio_fase);
        g.cycles(4);
    } else if (step == kWaitFade) {
        g.cycles(8);
        co_await g.invoke(fn::screen_fade_update_00188AC0, 0x0027BFFCu, screen_fade(g, combat), g.read_float(dato::paso_tiempo_combate));
        g.cycles(3);
        const std::uint64_t dark = co_await g.invoke(fn::screen_fade_is_done_00188A10, 0x0027C008u, screen_fade(g, combat));
        g.cycles(2);
        if (dark != 0u) {
            g.cycles(5);
            const std::uint64_t closed = co_await g.invoke(window_method(kWindowClosedMethod), 0x0027C024u, window());
            g.cycles(2);
            if (closed != 0u) next_step();
        }
    } else if (step == kWaitVoice) {
        g.cycles(9);
        const std::uint64_t message_open = co_await g.invoke(fn::hud_message_has_word_88_001C7690, 0x0027BF3Cu, g.read32(hud() + hud::mensaje_tutorial)) & 0xFFu;
        clean::leave_in_v1(c, message_open);
        g.cycles(3);
        if (message_open == 0u) {
            g.cycles(2);
            co_await g.invoke(fn::get_game_001363C0, 0x0027BF50u);
            g.cycles(2);
            std::uint32_t game = u32(co_await g.invoke(fn::get_game_001363C0, 0x0027BF58u));
            const std::uint32_t voice = g.read32(combat + combate::voz_charla), streams = g.read32(game + juego::reproductor_flujos);
            bool finished = true;
            g.cycles(3);
            if (i32(voice) >= 0) {
                g.cycles(6);
                finished = (co_await g.invoke(fn::stream_voice_release_if_finished_001CF210, 0x0027BF7Cu, stream(streams, voice)) & 0xFFu) != 0u;
                g.cycles(2);
            } else {
                g.cycles(1);
            }
            clean::leave_in_v1(c, 0u);
            g.cycles(3);
            if (finished) {
                g.cycles(5);
                co_await g.invoke(window_method(kCloseWindowMethod), 0x0027BFA8u, window());
                g.cycles(3);
                g.write32(combat + combate::voz_charla, kNoVoice);
                game = u32(co_await g.invoke(fn::get_game_001363C0, 0x0027BFB4u));
                const std::uint32_t camera_tasks = main_camera_tasks(g, game);
                g.cycles(5);
                co_await g.invoke(fn::screen_fade_start_00188F20, 0x0027BFD8u, screen_fade(g, combat), camera_tasks, g.read_float(dato::paso_fundido_pantalla));
                next_step();
            }
        }
    } else if (step == kStart) {
        // Esconde el HUD: el retrato de las dos barras, las veces que resucito (en 0 no se dibuja nada) y el reloj.
        struct Bar {
            std::uint32_t at, revived_at, hide_back, number_back;  // donde esta en el hud, donde se arma el numero en la pila y los puntos de retorno del original
        };
        constexpr Bar kBars[] = {{hud::barra_vida_1, 76u, 0x0027BD34u, 0x0027BD7Cu}, {hud::barra_vida_2, 72u, 0x0027BDA0u, 0x0027BDE8u}};
        constexpr std::uint32_t kPortrait = 88u, kRevivals = 96u, kBarFlags = 66u, kVisible = 2u, kHidden = 4u;  // de una barra
        constexpr std::uint32_t kClockRuns = 2u;                                                                 // de reloj_combate::banderas
        g.cycles(8);
        for (const Bar &bar : kBars) {
            const std::uint32_t object = g.read32(hud() + bar.at);
            g.cycles(4);
            if (object == 0u) continue;
            const std::uint32_t portrait = g.read32(object + kPortrait), revived_at = c.r[sp].w[0] + bar.revived_at;
            g.cycles(3);
            if (portrait != 0u) {
                g.cycles(2);
                co_await g.invoke(fn::hud_toggle_element_flag_visibility_001C9A50, bar.hide_back, portrait, 1);
            }
            g.write32(revived_at, 0u);
            const std::uint32_t flags = g.read16(object + kBarFlags);
            const bool visible = (flags & kVisible) != 0u, shown = visible && (flags & kHidden) == 0u;
            g.cycles(shown ? 13 : visible ? 12 : 7);
            if (!shown) continue;
            const std::uint32_t revivals = g.read32(object + kRevivals);
            g.cycles(3);
            if (revivals != 0u) {
                g.cycles(2);
                co_await g.invoke(fn::hud_number_show_two_digits_001C96B0, bar.number_back, revivals, revived_at);
            }
        }
        g.cycles(2);
        co_await g.invoke(fn::update_flags_of_three_children_00292140, 0x0027BDF0u, hud());
        const std::uint32_t clock = g.read32(hud() + hud::reloj);
        g.write16(clock + reloj_combate::banderas, g.read16(clock + reloj_combate::banderas) & ~kClockRuns);

        // El tiempo del combate, normal; y el que corrio se para a hablar.
        g.write32(combat + combate::duracion_escala_tiempo, 0u);
        g.write32(combat + combate::escala_tiempo_pedida, 0u);
        g.write8(combat + combate::escala_tiempo_aplicada, 0u);
        g.write_float(combat + combate::escala_tiempo, clean::kOne);
        g.cycles(14);
        co_await g.invoke(fn::hud_tutorial_message_create_if_needed_001C7420, 0x0027BE28u, g.read32(hud() + hud::mensaje_tutorial), c.r[gp].w[0] - gp_::mensaje_fin_carrera);
        g.cycles(4);
        const std::uint64_t can_act = co_await g.invoke(g.read32(g.read32(fighter + luchador::tabla_virtual) + kCanFightMethod), 0x0027BE38u, fighter);
        g.cycles(2);
        if (can_act != 0u) {
            g.cycles(2);
            co_await g.invoke(fn::fighter_enter_action_0004_0029E310, 0x0027BE48u, fighter);
        }

        // La voz, en el idioma elegido, desde el volumen entero y sin fundido.
        const std::uint32_t character = g.read16(fighter + luchador::id_personaje), language = g.read16(c.r[gp].w[0] - gp_::idioma_voces);
        g.cycles(3);
        co_await g.invoke(fn::get_game_001363C0, 0x0027BE54u);
        g.cycles(2);
        std::uint32_t game = u32(co_await g.invoke(fn::get_game_001363C0, 0x0027BE5Cu));
        std::uint32_t streams = g.read32(game + juego::reproductor_flujos);
        g.cycles(11);
        const std::uint64_t file = co_await g.invoke(fn::file_id_variant_00154200, 0x0027BE88u, g.read32(dato::voces_fin_carrera + 4u * character), dato::tabla_voces_por_idioma, language);
        g.cycles(3);
        const std::uint32_t voice = u32(co_await g.invoke(fn::stream_player_play_file_001CEAA0, 0x0027BE94u, streams, file));
        g.write32(combat + combate::voz_charla, voice);
        g.cycles(3);
        co_await g.invoke(fn::get_game_001363C0, 0x0027BEA0u);
        g.cycles(2);
        game = u32(co_await g.invoke(fn::get_game_001363C0, 0x0027BEA8u));
        streams = g.read32(game + juego::reproductor_flujos);
        g.cycles(2);
        if (i32(voice) >= 0) {
            g.cycles(5);
            co_await g.invoke(fn::stream_set_volume_scaled_001CE930, 0x0027BEC4u, streams, voice, clean::kOne);
            g.cycles(8);
            co_await g.invoke(fn::stream_fade_001CF5B0, 0x0027BEE4u, stream(streams, voice), 0, clean::kZero);
        }

        // Y la ventana con el texto.
        g.cycles(4);
        co_await g.invoke(fn::text_window_show_line_00142380, 0x0027BEF4u, window(), kLine, 1);
        g.cycles(2);
        game = u32(co_await g.invoke(fn::get_game_001363C0, 0x0027BEFCu));
        const std::uint32_t camera_tasks = main_camera_tasks(g, game);
        g.cycles(5);
        co_await g.invoke(window_method(kOpenWindowMethod), 0x0027BF20u, window(), camera_tasks);
        next_step();
    } else {
        clean::leave_in_v1(c, kWaitFade);
        g.cycles(9);
    }
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// ---- Abrir la escena de la resurreccion ----

// battle_start_reborn_scene_0027DDB0(a0 = combate, a1 = el que sigue con vida, a2 = el caido): anota los dos, guarda el cosmo de cada uno, bloquea los controles y pasa el combate a la
// fase 3, donde el caido mueve la palanca para volver. Devuelve 1 si la abrio.
// MOD-HOOK: a quien se le ofrece resucitar con la escena: `may_revive`. Hoy, a los ids menores que 29 que no tengan kNoScene. Sin escena: devolver 0 antes de escribir nada.
Task battle_start_reborn_scene_0027DDB0(Guest &g) {
    constexpr std::uint32_t kSceneKind = 1088u;  // u16 del luchador, de los datos de la partida (match_state_01_load_002791C0): que escena le toca
    constexpr std::uint32_t kNoScene = 3u;
    Cpu &c = *g.c;
    const std::uint32_t combat = u32(g.arg(0)), survivor = u32(g.arg(1)), fallen = u32(g.arg(2));
    const bool camera_busy = g.read8(combat + combate::camara_pelea + camara_pelea::bandera_escena_llamada) != 0u;
    g.cycles(7);
    if (camera_busy) {
        g.cycles(7);
        co_return 0u;
    }
    g.cycles(4);
    const std::uint32_t group = clean::character_group(c, g.read16(fallen + luchador::id_personaje));
    clean::leave_in_v1(c, group);
    if (group == 0u) co_await g.loop(0x0027DDF4u);
    g.cycles(3);
    bool may_revive = group == 0u;
    if (may_revive) {
        may_revive = g.read16(fallen + kSceneKind) != kNoScene;
        clean::leave_in_v1(c, kNoScene);
        g.cycles(4);
    }
    if (!may_revive) {
        g.cycles(5);
        co_return 0u;
    }

    g.write32(combat + combate::escena_atacante, survivor);
    g.write32(combat + combate::escena_victima, fallen);
    const std::uint32_t survivor_status = g.read32(combat + combate::escena_atacante) + luchador::estado;
    g.cycles(6);
    g.write_float(survivor_status + estado_luchador::cosmo_al_iniciar_bba, (co_await g.invoke(fn::get_float_96_or_default_200_002B4550, 0x0027DE28u, survivor_status)).f0);
    const std::uint32_t fallen_status = g.read32(combat + combate::escena_victima) + luchador::estado;
    g.cycles(5);
    g.write_float(fallen_status + estado_luchador::cosmo_al_iniciar_bba, (co_await g.invoke(fn::get_float_96_or_default_200_002B4550, 0x0027DE3Cu, fallen_status)).f0);
    g.write8(combat + combate::control_bloqueado, 1u);
    g.write16(combat + combate::fase, fase_combate::escena_resurreccion);
    g.write16(combat + combate::paso, paso_fase_combate::inicio_fase);
    g.cycles(13);
    co_return 1u;
}

// ---- Abrir la escena de un Big Bang Attack ----

// battle_start_bba_scene_0027F7B0(a0 = combate, a1 = el que ataca, a2 = la victima, a3 = variante, f12 = danio): anota los datos de la escena, pasa el combate a la fase 2 con los
// controles bloqueados, cancela los primeros planos y los Big Bang Attack pendientes de los dos y le da al que ataca el medidor del golpe. El danio lo quita la escena.
// MOD-HOOK: aca empieza la escena de un Big Bang Attack (y de los agarres). Para que pegue sin escena, volver antes de escribir nada, como con kNoScenes.
// MOD-HOOK: el danio con el que sale la escena: combate::escena_danio. De el sale tambien el medidor que gana el que ataca.
Task battle_start_bba_scene_0027F7B0(Guest &g) {
    constexpr std::uint32_t kBlocked = 2231u;    // byte del combate: con el prendido no hay escena; no se sabe quien lo prende
    constexpr std::uint32_t kNoScenes = 2236u;   // byte del combate: lo prenden las lecciones del tutorial
    constexpr std::uint32_t kSkipScene = 2230u;  // byte del combate: pide terminar la escena
    constexpr std::uint32_t kNone = 0xFFFFu;     // ningun primer plano
    constexpr Float kParameterF16{f32(0.01f)};
    Cpu &c = *g.c;
    const std::uint32_t combat = u32(g.arg(0));
    const auto at = [&](std::uint32_t offset) { return combat + offset; };

    const std::uint32_t blocked = g.read8(at(kBlocked));
    clean::leave_in_v1(c, blocked);
    g.cycles(8);
    if (blocked != 0u) {
        g.cycles(6);
        co_return c.r[v0].d[0];
    }
    const std::uint32_t no_scenes = g.read8(at(kNoScenes));
    clean::leave_in_v1(c, no_scenes);
    g.cycles(3);
    if (no_scenes != 0u) {
        g.cycles(7);
        co_return c.r[v0].d[0];
    }

    const Float slow_time = g.read_float(dato::primer_plano_freno_duracion_de_fabrica), slow_scale = g.read_float(dato::primer_plano_freno_escala_de_fabrica);
    g.write32(at(combate::escena_atacante), u32(g.arg(1)));
    g.write32(at(combate::escena_victima), u32(g.arg(2)));
    g.write16(at(combate::escena_variante), u32(g.arg(3)));
    g.write_float(at(combate::escena_danio), Float{c.f[12]});
    g.write8(at(combate::control_bloqueado), 1u);
    g.write16(at(combate::fase), fase_combate::escena_bba);
    g.write16(at(combate::paso), paso_fase_combate::inicio_fase);
    g.write32(at(combate::tiempo_acumulado), 0u);
    for (const std::uint32_t who : {combate::escena_atacante, combate::escena_victima}) g.write8(g.read32(at(who)) + luchador::bandera_pistas_movimiento, 1u);

    // Ningun primer plano pedido, con los valores de fabrica del proximo, y ningun Big Bang Attack al impactar.
    const auto cancel_requests = [&](std::uint32_t fighter) {
        g.write16(fighter + luchador::primer_plano_id, kNone);
        g.write16(fighter + luchador::primer_plano_duracion, 0u);
        g.write8(fighter + luchador::primer_plano_pedido, 1u);
        g.write32(fighter + luchador::primer_plano_parametro_f12, 0u);
        g.write32(fighter + luchador::primer_plano_parametro_f13, 0u);
        g.write_float(fighter + luchador::primer_plano_dur_escala, slow_time);
        g.write_float(fighter + luchador::primer_plano_escala_tiempo, slow_scale);
        g.write8(fighter + luchador::primer_plano_corte_final, 1u);
        g.write_float(fighter + luchador::primer_plano_parametro_f16, kParameterF16);
        for (const std::uint32_t field : {luchador::primer_plano_giro_b, luchador::primer_plano_vel_distancia, luchador::primer_plano_vel_altura}) g.write32(fighter + field, 0u);
        g.write16(fighter + luchador::bba_al_impactar, clean::kNoBigBang);
    };
    const std::uint32_t attacker = g.read32(at(combate::escena_atacante));
    cancel_requests(attacker);
    g.cycles(38);
    co_await g.invoke(fn::reset_record_id_minus_one_and_flags_00295660, 0x0027F87Cu, attacker + luchador::ventana_tipo);
    const std::uint32_t victim = g.read32(at(combate::escena_victima));
    cancel_requests(victim);
    g.cycles(21);
    co_await g.invoke(fn::reset_record_id_minus_one_and_flags_00295660, 0x0027F8D0u, victim + luchador::ventana_tipo);
    g.cycles(6);
    co_await g.invoke(fn::fighter_apply_gauge_gain_002940A0, 0x0027F8E8u, g.read32(at(combate::escena_atacante)), g.read_float(at(combate::escena_danio)), clean::kOne, clean::kOne);
    g.write8(at(kSkipScene), 0u);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// ---- La pelea ----

// Los pasos del estado 6 de la partida (partida::paso).
namespace paso_pelea {
constexpr std::uint32_t prepara = 0u, espera_mensaje = 1u, habilita = 10u, pelea = 11u, pausa = 20u, espera_resurreccion = 30u;
}  // namespace paso_pelea

// A que velocidad corre el tiempo de la pelea: 1 es lo normal y 0, detenido. Borra cualquier camara lenta que hubiera pedida.
void set_fight_time(Guest &g, Float scale) {
    constexpr std::uint32_t kScale = 20u, kScaleApplied = 32u, kScaleAsked = 36u, kScaleLength = 40u;  // de dato::nodo_tiempo_combate, como los de un luchador
    g.write_float(dato::nodo_tiempo_combate + kScale, scale);
    g.write32(dato::nodo_tiempo_combate + kScaleLength, 0u);
    g.write32(dato::nodo_tiempo_combate + kScaleAsked, 0u);
    g.write8(dato::nodo_tiempo_combate + kScaleApplied, 0u);
}

// Pasa la partida a otro estado, desde su primer paso. `marked` queda en partida::marca_salida_a_estado_7: la pelea termino con alguien caido y sin escena de resurreccion.
void leave_fight(Guest &g, std::uint32_t match, std::uint32_t state, bool marked = false) {
    clean::leave_in_v1(*g.c, marked ? 1u : state);
    g.write16(match + partida::estado, state);
    g.write16(match + partida::paso, subpaso_partida::inicia_estado);
    g.write8(match + partida::marca_salida_a_estado_7, marked ? 1u : 0u);
    g.cycles(marked ? 6 : 5);
}

// Sigue con vida? El original vuelve a comparar cada vez, y `before` son los ciclos de lo que hizo antes de comparar.
bool still_alive(Guest &g, Float life, int before) {
    Cpu &c = *g.c;
    clean::leave_in_f0(c, clean::kZero);
    const bool alive = !clean::less_or_equal(c, life, clean::kZero);
    clean::leave_in_v1(c, alive ? 1u : 0u);
    g.cycles(before + (alive ? 3 : 4));
    return alive;
}

// El reloj de la pelea corre mientras tenga esta bandera.
void run_clock(Guest &g, std::uint32_t combat, bool runs) {
    constexpr std::uint32_t kRuns = 2u;
    const std::uint32_t flags = g.read32(g.read32(combat + combate::hud) + hud::reloj) + reloj_combate::banderas;
    g.write16(flags, runs ? g.read16(flags) | kRuns : g.read16(flags) & ~kRuns);
}

// match_state_06_fight_00277400(a0 = partida): la pelea. Prepara a los luchadores y muestra el mensaje, espera a que se vaya, los deja pegar y, desde ahi, mira en cada cuadro si alguien
// pidio salir, si hay un medidor lleno, si apretaron pausa y si la ronda termino. Cuando alguien cae ofrece la escena de la resurreccion o pasa al estado 7; en el tutorial, lo revive.
// MOD-HOOK: quien puede resucitar: `outcome`. Con Outcome::finish en lugar de los dos offer_*, nadie resucita.
// MOD-HOOK: que nadie pierda, como en el tutorial: `is_tutorial` siempre en true.
// MOD-HOOK: la velocidad de toda la pelea: el kOne de set_fight_time en los pasos 11 y 30.
Task match_state_06_fight_00277400(Guest &g) {
    constexpr std::uint32_t kEnd = 0x00277834u;               // adonde van todos los cortes menos dos: el final de la funcion
    constexpr std::uint32_t kDuelWithMessage = 2u;            // partida::tipo_partida: Demon Fist, el unico que cambia el texto del mensaje
    constexpr std::uint32_t kMessageText = 84u;               // del mensaje: puntero al texto
    constexpr std::uint32_t kMessageVoices0 = 0x003DFED8u;    // puntero al texto con las voces del idioma 0 ...
    constexpr std::uint32_t kMessageVoicesOther = 0x003DFEFCu;  // ... y con las otras
    constexpr std::uint32_t kSettleTime = 0x00470038u;        // float: cuanto se espera, ya quietos, antes de terminar
    constexpr std::uint32_t kPauseButton = 8u;
    constexpr std::uint32_t kScriptSkipped = 12u, kScriptOrder = 4u, kOrderWithEntrance = 11u;  // del guion de la carrera: byte, puntero a la orden y su numero
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t match = u32(self);
    const auto combat = [&] { return g.read32(match + partida::combate); };
    const auto message = [&] { return g.read32(g.read32(combat() + combate::hud) + hud::mensaje_tutorial); };
    const auto go_to = [&](std::uint32_t step) {
        clean::leave_in_v1(c, step);
        g.write16(match + partida::paso, step);
    };
    const auto is_kind = [&](std::uint32_t kind) {
        clean::leave_in_v1(c, kind);
        g.cycles(4);
        return g.read32(match + partida::tipo_partida) == kind;
    };
    const auto revive = [&](std::uint64_t fighter) {
        g.write_float(fighter + luchador::estado_vida, clean::kOne);
        g.write8(fighter + luchador::marcado_por_bba, 0u);
    };
    const auto free_control = [&] {
        clean::leave_in_v1(c, word(combat()));
        g.write8(combat() + combate::control_bloqueado, 0u);
    };
    const auto allow_hits = [&] {
        clean::leave_in_v1(c, word(combat()));
        g.write8(combat() + combate::golpes_anulados, 0u);
    };

    std::uint32_t step = g.read16(match + partida::paso);
    g.cycles(9);

    // ---- Paso 30: la escena de la resurreccion ----
    if (step == paso_pelea::espera_resurreccion) {
        set_fight_time(g, clean::kOne);
        run_clock(g, combat(), false);
        const bool in_scene = g.read16(combat() + combate::fase) == fase_combate::escena_resurreccion;
        clean::leave_in_v1(c, in_scene ? 1u : 0u);
        g.cycles(19);
        if (in_scene) {
            g.cycles(5);
            co_return c.r[v0].d[0];
        }
        g.cycles(3);
        const std::uint64_t first = co_await g.invoke(fn::team_get_fighter_0028A510, 0x00277798u, combat() + combate::equipos, 0);
        g.cycles(5);
        const std::uint64_t second = co_await g.invoke(fn::team_get_fighter_0028A510, 0x002777ACu, combat() + combate::equipo_segundo, 0);
        if (is_kind(tipo_partida::tutorial)) {
            g.write_float(first + luchador::estado_vida, clean::kOne);
            go_to(paso_pelea::habilita);
            run_clock(g, combat(), true);
            free_control();
            g.cycles(13);
            co_await g.loop(kEnd);
        } else if (still_alive(g, g.read_float(first + luchador::estado_vida), 6) && still_alive(g, g.read_float(second + luchador::estado_vida), 6)) {
            go_to(paso_pelea::habilita);
            run_clock(g, combat(), true);
            free_control();
            g.cycles(10);
        } else {
            // Alguien no volvio: cuando los dos quedan quietos, un rato mas y termina.
            g.cycles(2);
            const bool settled = co_await g.invoke(fn::match_active_fighters_settled_for_finish_0027A340, 0x00277C54u, self) != 0u;
            g.cycles(2);
            if (settled) {
                const Float limit = g.read_float(kSettleTime);
                const Float waited = g.add(g.read_float(match + partida::espera_fin), g.read_float(combat() + combate::dt));
                clean::leave_in_v1(c, kSettleTime & 0xFFFF0000u);
                clean::leave_in_f0(c, limit);
                const bool keep_waiting = clean::less(c, waited, limit);
                g.write_float(match + partida::espera_fin, waited);
                g.cycles(9);
                if (keep_waiting) {
                    g.cycles(5);
                    co_return c.r[v0].d[0];
                }
                leave_fight(g, match, paso_partida::fin_pelea);
            } else {
                g.write32(match + partida::espera_fin, 0u);
                g.cycles(2);
            }
            co_await g.loop(kEnd);
        }
        g.cycles(6);
        co_return c.r[v0].d[0];
    }

    // ---- Paso 20: la pausa ----
    g.cycles(3);
    if (step == paso_pelea::pausa) {
        set_fight_time(g, clean::kZero);
        const bool must_leave = g.read8(match + partida::pedido_estado_13) != 0u;
        g.cycles(9);
        if (must_leave) {
            g.write8(match + partida::pedido_estado_13, 0u);
            g.cycles(3);
            co_await g.invoke(fn::combat_cut_scene_on_exit_0027B940, 0x00277C04u, combat());
            leave_fight(g, match, paso_partida::salida_pedida);
            co_await g.loop(kEnd);
            g.cycles(6);
            co_return c.r[v0].d[0];
        }
        bool resumes = g.read8(match + partida::admite_pausa) != 0u;
        clean::leave_in_v1(c, resumes ? 1u : 0u);
        g.cycles(3);
        if (resumes) {
            const std::uint64_t who = u64(i16(g.read16(match + partida::mando_pausa)));  // solo quien la puso puede sacarla
            g.cycles(2);
            const std::uint64_t pads = co_await g.invoke(fn::get_pads_00135C90, 0x002776D4u);
            g.cycles(3);
            const std::uint64_t pressed = co_await g.invoke(fn::pad_get_pressed_0013B180, 0x002776E0u, pads, who);
            resumes = (pressed & kPauseButton) != 0u;
            clean::leave_in_v1(c, pressed & kPauseButton);
            g.cycles(4);
        }
        // Mientras se leia el mando la partida pudo cambiar de estado o de paso.
        if (resumes) {
            clean::leave_in_v1(c, paso_partida::pelea);
            resumes = g.read16(match + partida::estado) == paso_partida::pelea;
            g.cycles(4);
        }
        if (resumes) {
            clean::leave_in_v1(c, paso_pelea::pausa);
            resumes = g.read16(match + partida::paso) == paso_pelea::pausa;
            g.cycles(4);
        }
        if (!resumes) {
            g.cycles(5);
            co_return c.r[v0].d[0];
        }
        g.write16(match + partida::mando_pausa, 0xFFFFu);
        set_fight_time(g, clean::kOne);
        go_to(paso_pelea::pelea);
        g.cycles(18);
        co_return c.r[v0].d[0];
    }

    // ---- Pasos 0 y 1: preparar y mostrar el mensaje ----
    g.cycles(3);
    if (step != paso_pelea::pelea) g.cycles(3);
    if (step != paso_pelea::pelea && step != paso_pelea::habilita) {
        g.cycles(3);
        if (step == paso_pelea::espera_mensaje) {
            g.cycles(4);
            const std::uint64_t showing = co_await g.invoke(fn::hud_message_has_word_88_001C7690, 0x00277578u, message()) & 0xFFu;
            clean::leave_in_v1(c, showing);
            g.cycles(3);
            if (showing != 0u) {
                g.cycles(5);
                co_return c.r[v0].d[0];
            }
            go_to(paso_pelea::habilita);
            g.cycles(9);
            co_return c.r[v0].d[0];
        }
        g.cycles(2);
        if (step != paso_pelea::prepara) {
            clean::leave_in_v1(c, paso_pelea::espera_mensaje);
            g.cycles(8);
            co_return c.r[v0].d[0];
        }
        bool skips_message = is_kind(tipo_partida::tutorial);
        if (!skips_message) {
            skips_message = g.read32(match + partida::tipo_partida) == tipo_partida::demostracion;
            g.cycles(3);
        }
        if (!skips_message) {
            skips_message = g.read16(combat() + combate::camara_pelea + camara_pelea::indice_colocacion_escena) != 0u;
            g.cycles(4);
        }
        if (skips_message) {
            go_to(paso_pelea::habilita);
            g.cycles(3);
            co_await g.loop(kEnd);
            g.cycles(6);
            co_return c.r[v0].d[0];
        }
        g.cycles(2);
        co_await g.invoke(fn::fighters_set_control_bytes_or_mark_2235_002807B0, 0x00277498u, combat());
        g.cycles(4);
        co_await g.invoke(fn::teams_set_time_scale_00280950, 0x002774A8u, combat(), clean::kOne);
        const bool has_own_text = g.read32(match + partida::tipo_partida) == kDuelWithMessage;
        g.cycles(4);
        if (has_own_text) {
            const bool first_language = g.read16(reg(c, gp) - gp_::idioma_voces) == 0u;
            g.write32(message() + kMessageText, g.read32(first_language ? kMessageVoices0 : kMessageVoicesOther));
            g.cycles(first_language ? 9 : 8);
        }
        g.cycles(4);
        co_await g.invoke(fn::pick_label_001C7520, 0x002774F8u, message());

        // Sin resultados todavia.
        g.write8(match + partida::hubo_continuar, 0u);
        g.write8(match + partida::tiempo_agotado, 0u);
        g.write32(match + partida::tipo_fin, fin_ronda::sin_decidir);
        for (const std::uint32_t life : {partida::vida_final_1, partida::vida_final_2}) g.write32(match + life, 0u);
        for (const std::uint32_t times : {partida::veces_resucitado_1, partida::veces_resucitado_2}) g.write16(match + times, 0u);
        for (std::uint32_t field = 72u; field < 88u; field += 2u) g.write16(match + field, 0u);
        g.write16(match + 88u, 0xFFFFu);
        for (std::uint32_t field = 92u; field < 108u; field += 4u) g.write32(match + field, 0u);
        for (std::uint32_t field = 108u; field < 111u; ++field) g.write8(match + field, 0u);
        go_to(g.read16(match + partida::paso) + 1u);
        g.cycles(34);
        co_return c.r[v0].d[0];
    }

    // ---- Paso 10: dejar pegar y largar el reloj. Sigue de largo al 11 ----
    if (step == paso_pelea::habilita) {
        g.cycles(4);
        co_await g.invoke(fn::teams_set_time_scale_00280950, 0x002775A0u, combat(), clean::kOne);
        allow_hits();
        const bool is_tutorial = g.read32(match + partida::tipo_partida) == tipo_partida::tutorial;
        g.cycles(6);
        if (!is_tutorial) {
            g.cycles(2);
            co_await g.invoke(fn::fighters_clear_control_bytes_65_to_68_002806F0, 0x00277850u, combat());
            run_clock(g, combat(), true);
            g.cycles(7);
            co_await g.loop(0x002775B8u);
        }
        go_to(paso_pelea::pelea);
        g.cycles(2);
    }

    // ---- Paso 11: la pelea ----
    set_fight_time(g, clean::kOne);
    const std::uint32_t must_leave = g.read8(match + partida::pedido_estado_13);
    c.r[v0].d[0] = must_leave;
    g.cycles(10);
    if (must_leave != 0u) {
        g.write8(match + partida::pedido_estado_13, 0u);
        g.cycles(3);
        co_await g.invoke(fn::combat_cut_scene_on_exit_0027B940, 0x00277878u, combat());
        leave_fight(g, match, paso_partida::salida_pedida);
        co_await g.loop(kEnd);
        g.cycles(6);
        co_return c.r[v0].d[0];
    }
    g.cycles(2);
    co_await g.invoke(fn::combat_trigger_if_gauge_full_0027DE90, 0x002775F0u, combat());
    if (!is_kind(tipo_partida::demostracion)) {
        const bool checks_pause = g.read8(match + partida::revisa_boton_pausa) != 0u;
        g.cycles(3);
        if (checks_pause) {
            g.cycles(2);
            co_await g.invoke(fn::match_check_pause_button_input_00277D20, 0x00277614u, self);
        }
    }
    if (is_kind(tipo_partida::demostracion)) {
        g.cycles(5);
        co_return c.r[v0].d[0];
    }
    g.cycles(2);
    const bool round_over = co_await g.invoke(fn::match_check_round_end_00279EF0, 0x0027762Cu, self) != 0u;
    g.cycles(2);
    if (!round_over) {
        g.cycles(5);
        co_return c.r[v0].d[0];
    }
    g.write8(combat() + combate::golpes_anulados, 1u);
    const bool is_race = g.read8(combat() + combate::sin_entrada) == 0u;
    g.cycles(7);

    // ---- Termino la carrera entre casas: llego al final, o cayo el que corre ----
    if (is_race) {
        g.cycles(3);
        const std::uint64_t runner = co_await g.invoke(fn::team_get_fighter_0028A510, 0x00277B0Cu, combat() + combate::equipos, 0);
        bool arrived = still_alive(g, g.read_float(runner + luchador::estado_vida), 6);
        if (arrived) {
            arrived = g.read8(match + partida::tiempo_agotado) == 0u;
            g.cycles(3);
        }
        if (!arrived) {
            g.cycles(3);
            co_await g.invoke(fn::event_script_settle_group_00333340, 0x00277BE4u, g.read32(combat() + combate::guion));
            leave_fight(g, match, paso_partida::fin_pelea);
            co_await g.loop(kEnd);
            g.cycles(6);
            co_return c.r[v0].d[0];
        }
        const std::uint32_t skipping = g.read8(combat() + combate::saltar_entrada);
        clean::leave_in_v1(c, skipping);
        g.cycles(4);
        bool leaves = skipping == 0u;
        if (leaves) {
            leaves = g.read8(combat() + combate::camara_pelea + camara_pelea::guion_pide_fin_combate) != 0u;
            clean::leave_in_v1(c, leaves ? 1u : 0u);
            g.cycles(3);
        }
        if (!leaves) {
            g.cycles(5);
            co_return c.r[v0].d[0];
        }
        g.cycles(2);
        co_await g.invoke(fn::combat_clear_byte_and_increment_count_2244_0027FE20, 0x00277B64u, combat());
        const std::uint32_t script = g.read32(combat() + combate::guion);
        g.cycles(4);
        if (script != 0u) {
            g.cycles(2);
            co_await g.invoke(fn::event_script_skip_group_00333410, 0x00277B7Cu, script);
            g.write8(script + kScriptSkipped, 1u);
            const std::uint32_t order = g.read32(script + kScriptOrder);
            g.cycles(5);
            bool has_entrance = true;
            if (order != 0u) {
                has_entrance = g.read16(order) == kOrderWithEntrance;
                g.cycles(3);
            }
            g.write8(match + partida::participantes + configuracion_partida::bandera_recorrido, has_entrance ? 1u : 0u);
            g.cycles(1);
        }
        leave_fight(g, match, paso_partida::charla_entrada);
        g.cycles(1);
        co_await g.invoke(fn::fighters_clear_bba_attacker_00280FE0, 0x00277BB8u, combat());
        g.write8(combat() + combate::control_bloqueado, 1u);
        g.cycles(6);
        co_await g.invoke(fn::update_flags_of_three_children_00292140, 0x00277BD0u, g.read32(combat() + combate::hud));
        g.cycles(2);
        co_await g.loop(kEnd);
        g.cycles(6);
        co_return c.r[v0].d[0];
    }

    // ---- Termino una pelea comun: por tiempo ----
    bool time_up = false;
    const std::uint32_t screen = g.read32(combat() + combate::hud);
    g.cycles(3);
    if (screen != 0u) {
        const std::uint32_t clock = g.read32(screen + hud::reloj);
        g.cycles(3);
        if (clock != 0u) {
            g.cycles(2);
            time_up = co_await g.invoke(fn::hud_clock_expired_001C6D00, 0x00277670u, clock) != 0u;
            g.cycles(time_up ? 3 : 2);
        }
    }
    g.cycles(3);
    if (time_up) {
        leave_fight(g, match, paso_partida::fin_pelea);
        g.cycles(6);
        co_return c.r[v0].d[0];
    }

    // ---- ... o porque alguien cayo ----
    g.cycles(4);
    const std::uint64_t first = co_await g.invoke(fn::team_get_fighter_0028A510, 0x0027789Cu, combat() + combate::equipos, 0);
    g.cycles(5);
    const std::uint64_t second = co_await g.invoke(fn::team_get_fighter_0028A510, 0x002778B0u, combat() + combate::equipo_segundo, 0);
    enum class Outcome { finish, finish_marked, revive_first, revive_second, revive_both, offer_first, offer_second };
    Outcome outcome = Outcome::finish;
    const Float first_life = g.read_float(first + luchador::estado_vida);  // se lee una vez sola, aunque se compare dos
    const auto second_life = [&] { return g.read_float(second + luchador::estado_vida); };
    const auto marked = [&](std::uint64_t fighter) {  // lo volteo un Big Bang Attack: no hay escena
        g.cycles(3);
        return g.read8(fighter + luchador::marcado_por_bba) != 0u;
    };
    const auto unless_tutorial = [&](Outcome otherwise, Outcome in_tutorial) {
        const bool is_tutorial = is_kind(tipo_partida::tutorial);
        return is_tutorial ? in_tutorial : otherwise;
    };
    bool both_down = false;
    if (!still_alive(g, first_life, 7)) {
        both_down = !still_alive(g, second_life(), 6);
        if (!both_down) co_await g.loop(0x002778DCu);
    }
    if (both_down)
        outcome = unless_tutorial(Outcome::finish_marked, Outcome::revive_both);
    else if (!still_alive(g, first_life, 5))
        outcome = marked(first) ? unless_tutorial(Outcome::finish_marked, Outcome::revive_first) : Outcome::offer_first;  // aca no pregunta por el tutorial
    else if (still_alive(g, second_life(), 6))
        outcome = Outcome::finish;
    else
        outcome = marked(second) ? unless_tutorial(Outcome::finish_marked, Outcome::revive_second) : unless_tutorial(Outcome::offer_second, Outcome::revive_second);

    if (outcome == Outcome::offer_first || outcome == Outcome::offer_second) {
        const bool falls_first = outcome == Outcome::offer_first;
        g.cycles(falls_first ? 4 : 3);
        const bool offered = co_await g.invoke(fn::battle_start_reborn_scene_0027DDB0, falls_first ? 0x00277A88u : 0x00277AC0u, combat(), falls_first ? second : first,
                                               falls_first ? first : second) != 0u;
        g.cycles(2);
        if (offered) {
            go_to(paso_pelea::espera_resurreccion);
            g.cycles(3);
        } else {
            outcome = Outcome::finish_marked;
        }
    }
    if (outcome == Outcome::finish || outcome == Outcome::finish_marked) leave_fight(g, match, paso_partida::fin_pelea, outcome == Outcome::finish_marked);
    if (outcome == Outcome::revive_first || outcome == Outcome::revive_second || outcome == Outcome::revive_both) {
        if (outcome != Outcome::revive_second) revive(first);
        if (outcome != Outcome::revive_first) revive(second);
        free_control();
        allow_hits();
        g.cycles(outcome == Outcome::revive_both ? 10 : 8);
    }
    co_await g.loop(kEnd);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// ---- La entrada de los luchadores ----

// Los pasos del estado 5 de la partida (partida::paso). El ultimo es subpaso_partida::cierra_entrada.
namespace paso_entrada {
constexpr std::uint32_t prepara = 0u, empieza = 1u, espera = 2u;
}  // namespace paso_entrada

// match_state_05_entrance_00277F60(a0 = partida): la entrada, antes de pelear. Prepara a los luchadores y la camara; si el escenario tiene un recorrido, el primero entra caminando por el
// (accion 0x0C00) y la camara lo acompana; si no, pasa derecho al cierre. Termina en el estado 6 (la pelea) o, si se salteo la entrada, en el 7.
// Los escenarios con combate::sin_entrada muestran a los dos luchadores de una vez; en los demas el segundo equipo esta escondido y manda el guion de eventos.
// MOD-HOOK: pelear sin entrada: en el paso 0, dejar partida::paso en subpaso_partida::cierra_entrada sin mirar el recorrido.
// MOD-HOOK: que recorrido se usa: camara_pelea::indice_colocacion_escena, el numero que recibe stage_build_point_array_from_table_entry_002ACED0.
Task match_state_05_entrance_00277F60(Guest &g) {
    constexpr std::uint32_t kActive = 128u, kMembers = 64u, kNobody = 0xFFFFFFFFu;     // de un equipo: que lugar esta peleando (s16) y los punteros a sus luchadores
    constexpr std::uint32_t kTeamStart = 0u, kEverySound = 250u;                       // lo que recibe stop_entry_001CC730
    constexpr std::uint32_t kScriptRuns = 12u;                                         // del guion de eventos: 1 mientras corre solo
    constexpr std::uint32_t kScale = 20u, kScaleApplied = 32u, kScaleAsked = 36u, kScaleLength = 40u;  // de dato::nodo_tiempo_combate
    Cpu &c = *g.c;
    const std::uint32_t match = u32(g.arg(0));
    const auto field = [&](std::uint32_t which) { return g.read32(match + which); };
    const auto combat = [&] { return field(partida::combate); };
    const auto settings_flag = [&] { return g.read8(match + partida::participantes + configuracion_partida::bandera_recorrido); };
    const auto without_entrance = [&] { return g.read8(combat() + combate::sin_entrada) != 0u; };
    const auto active_place = [&](std::uint32_t team) { return u32(i32(i16(g.read16(combat() + team + kActive)))); };
    const auto fighter_at = [&](std::uint32_t team, std::uint32_t place, int before) {
        g.cycles(before + (place == kNobody ? 2 : 3));
        return place == kNobody ? 0u : g.read32(combat() + team + kMembers + 4u * place);
    };
    const auto go_to = [&](std::uint32_t step, int before) {
        clean::leave_in_v1(c, step);
        g.write16(match + partida::paso, step);
        g.cycles(before + 8);
    };
    const auto leave_state = [&](std::uint32_t state) {
        g.write32(match + partida::recorrido, 0u);
        g.write16(match + partida::estado, state);
        g.write16(match + partida::paso, subpaso_partida::inicia_estado);
        g.write8(match + partida::marca_salida_a_estado_7, 0u);
    };

    const std::uint64_t camera = word(combat() + combate::camara_pelea);
    const std::uint32_t step = g.read16(match + partida::paso);
    // El original compara en este orden: 100, 2, 1 y 0.
    g.cycles(step == subpaso_partida::cierra_entrada ? 12 : step == paso_entrada::espera ? 15 : step == paso_entrada::empieza ? 18 : 20);

    // ---- Paso 100: a pelear ----
    if (step == subpaso_partida::cierra_entrada) {
        g.cycles(3);
        co_await g.invoke(fn::array_holder_destruct_00147FE0, 0x002782A8u, field(partida::recorrido), 1);
        leave_state(paso_partida::pelea);
        const std::uint32_t script = g.read32(combat() + combate::guion);
        g.cycles(9);
        if (script != 0u) {
            g.write8(script + kScriptRuns, 0u);
            g.cycles(1);
        }
        const bool is_tutorial = field(partida::tipo_partida) == tipo_partida::tutorial;
        g.cycles(4);
        if (is_tutorial) {
            g.cycles(3);
            co_await g.invoke(fn::update_flags_of_three_children_00292140, 0x00278398u, g.read32(combat() + combate::hud));
            g.cycles(2);
            co_await g.loop(0x002782FCu);
        } else {
            const bool hud_waits = settings_flag() != 0u;
            g.cycles(3);
            if (!hud_waits) {
                g.cycles(3);
                co_await g.invoke(fn::battle_update_three_object_flags_002921C0, 0x002782F8u, g.read32(combat() + combate::hud));
            }
            g.cycles(1);
        }
        g.write8(camera + camara_pelea::bandera_recien_iniciada, 1u);
        clean::leave_in_v1(c, word(combat()));
        g.write8(combat() + combate::camara_pelea + camara_pelea::entrada_en_curso, 0u);
        g.cycles(11);
        co_return c.r[v0].d[0];
    }

    // ---- Paso 2: espera a que termine de entrar ----
    if (step == paso_entrada::espera) {
        g.cycles(3);
        const std::uint64_t first = co_await g.invoke(fn::team_get_fighter_0028A510, 0x002781F4u, combat() + combate::equipos, 0);
        const std::uint32_t action = g.read16(first + luchador::accion);
        const bool walking = action == g.read16(c.r[gp].w[0] - gp_::accion_del_que_entra);
        g.cycles(4);
        if (walking) {
            clean::leave_in_v1(c, action);
            g.cycles(7);
            co_return c.r[v0].d[0];
        }
        const bool can_skip = !without_entrance();
        g.cycles(4);
        if (can_skip) {
            const bool skipped = g.read8(combat() + combate::saltar_entrada) != 0u;
            g.cycles(3);
            if (skipped) {
                g.cycles(3);
                co_await g.invoke(fn::array_holder_destruct_00147FE0, 0x0027822Cu, field(partida::recorrido), 1);
                leave_state(paso_partida::fin_pelea);
                clean::leave_in_v1(c, paso_partida::fin_pelea);
                g.cycles(14);
                co_return c.r[v0].d[0];
            }
        }
        const bool talking = g.read16(combat() + combate::fase) == fase_combate::charla_carrera;
        g.cycles(5);
        if (talking) {
            clean::leave_in_v1(c, 1u);
            g.cycles(7);
            co_return c.r[v0].d[0];
        }
        g.write16(match + partida::paso, subpaso_partida::cierra_entrada);
        const std::uint32_t shown = fighter_at(combate::equipos, active_place(combate::equipos), 8);
        g.cycles(2);
        co_await g.invoke(fn::fight_camera_follow_single_002883E0, 0x00278294u, camera, shown);
        g.cycles(10);
        co_return c.r[v0].d[0];
    }

    // ---- Paso 1: la charla de la carrera, si toca ----
    if (step == paso_entrada::empieza) {
        const bool plain = without_entrance();
        g.cycles(3);
        if (!plain) {
            g.cycles(2);
            co_await g.invoke(fn::battle_start_run_intro_phase_0027C610, 0x00278384u, combat());
            g.write_float(match + partida::espera, clean::kZero);
            g.cycles(2);
            co_await g.loop(0x002781D8u);
        } else {
            g.write_float(match + partida::espera, clean::kZero);
            g.cycles(1);
        }
        go_to(g.read16(match + partida::paso) + 1u, 4);
        co_return c.r[v0].d[0];
    }
    if (step != paso_entrada::prepara) {
        clean::leave_in_v1(c, paso_entrada::empieza);  // el ultimo numero con el que compara el original
        g.cycles(10);
        co_return c.r[v0].d[0];
    }

    // ---- Paso 0: los luchadores ----
    g.write_float(dato::nodo_tiempo_combate + kScale, clean::kOne);
    for (const std::uint32_t none : {kScaleLength, kScaleAsked}) g.write32(dato::nodo_tiempo_combate + none, 0u);
    g.write8(dato::nodo_tiempo_combate + kScaleApplied, 0u);
    g.write_float(combat() + combate::escala_tiempo, clean::kOne);
    for (const std::uint32_t none : {combate::duracion_escala_tiempo, combate::escala_tiempo_pedida}) g.write32(combat() + none, 0u);
    g.write8(combat() + combate::escala_tiempo_aplicada, 0u);
    g.cycles(14);
    co_await g.invoke(fn::combat_release_fighters_and_effects_0027F980, 0x00277FF0u, combat());
    g.cycles(2);
    co_await g.invoke(fn::combat_create_entrance_effects_0027FA90, 0x00277FF8u, combat());
    g.cycles(4);
    co_await g.invoke(fn::teams_set_time_scale_00280950, 0x00278008u, combat(), clean::kOne);
    g.cycles(2);
    co_await g.invoke(fn::teams_set_living_fighters_idle_00280890, 0x00278010u, combat());
    g.write8(combat() + combate::control_bloqueado, 1u);
    g.cycles(5);
    co_await g.invoke(fn::teams_forget_rivals_002802C0, 0x00278024u, combat());
    g.cycles(5);
    co_await g.invoke(fn::stop_entry_001CC730, 0x00278038u, g.read32(combat() + combate::banco_sonidos), kTeamStart, kEverySound);
    g.write8(combat() + combate::camara_pelea + camara_pelea::entrada_en_curso, 1u);
    const bool both_wait = without_entrance();
    g.cycles(7);
    if (!both_wait) {
        g.cycles(2);
        co_await g.invoke(fn::fighters_enter_vanish_and_reset_status_0027FCF0, 0x0027805Cu, combat());
        const std::uint64_t script = word(g.read32(combat() + combate::guion));
        g.cycles(4);
        if (script != 0u) {
            g.write8(script + kScriptRuns, 0u);
            g.cycles(4);
            co_await g.invoke(fn::event_script_run_00332530, 0x0027807Cu, script, clean::kZero);
            g.write8(script + kScriptRuns, 1u);
            g.cycles(3);
        }
    }

    // La camara.
    g.cycles(2);
    co_await g.invoke(fn::object_reset_state_and_notify_00289870, 0x00278318u, camera);
    g.write8(camera + camara_pelea::la_mueve_otro, 0u);
    const bool shows_both = without_entrance();
    g.cycles(5);
    if (shows_both) {
        const std::uint32_t first_place = active_place(combate::equipos);
        g.cycles(2);
        co_await g.loop(0x0027808Cu);
        const std::uint32_t first = fighter_at(combate::equipos, first_place, 3);
        const std::uint32_t second = fighter_at(combate::equipo_segundo, active_place(combate::equipo_segundo), 5);
        g.cycles(2);
        co_await g.invoke(fn::fighter_set_rival_002B0A80, 0x002780DCu, first, second);
        const bool is_tutorial = field(partida::tipo_partida) == tipo_partida::tutorial;
        g.cycles(7);
        if (is_tutorial) {
            co_await g.invoke(fn::fight_camera_start_mode_10_00284E50, 0x0027810Cu, camera, first);
            g.cycles(3);
        } else {
            co_await g.invoke(fn::fight_camera_follow_pair_00287B50, 0x002780F8u, camera, first);
            g.cycles(4);
        }
        g.write8(camera + camara_pelea::bandera_recien_iniciada, 1u);
    } else {
        co_await g.loop(0x00278118u);
        const std::uint32_t first = fighter_at(combate::equipos, active_place(combate::equipos), 5);
        g.cycles(2);
        co_await g.invoke(fn::fight_camera_start_mode_02_00288A80, 0x00278148u, camera, first);
        g.write8(camera + camara_pelea::bandera_recien_iniciada, 0u);
        g.cycles(1);
    }
    g.cycles(2);
    co_await g.invoke(fn::object_dispatch_by_state_value_00289400, 0x00278154u, camera);
    g.cycles(2);
    co_await g.invoke(fn::fight_camera_commit_still_002897B0, 0x0027815Cu, camera);

    // El recorrido, si el escenario tiene uno.
    const std::uint32_t stage = g.read32(combat() + combate::escenario);
    bool enters = false;
    g.cycles(4);
    if (stage != 0u) {
        g.cycles(2);
        co_await g.invoke(fn::stage_call_on_each_208byte_element_002AE7D0, 0x00278174u, stage);
        g.cycles(4);
        const std::uint32_t path = u32(co_await g.invoke(fn::stage_build_point_array_from_table_entry_002ACED0, 0x00278184u, stage,
                                                         g.read16(combat() + combate::camara_pelea + camara_pelea::indice_colocacion_escena)));
        g.write32(match + partida::recorrido, path);
        enters = path != 0u;
        g.cycles(enters ? 5 : 4);
    }
    const bool has_path = field(partida::recorrido) != 0u;  // sin escenario puede quedar uno de antes: se usa, pero la entrada se saltea igual
    g.cycles(3);
    if (has_path) {
        g.cycles(4);
        const std::uint64_t walker = co_await g.invoke(fn::team_get_fighter_0028A510, 0x00278344u, combat() + combate::equipos, 0);
        g.cycles(4);
        co_await g.invoke(fn::fighter_enter_follow_curve_0C00_00293CD0, 0x00278354u, walker, field(partida::recorrido), settings_flag());
        g.cycles(4);
        const std::uint64_t followed = co_await g.invoke(fn::team_get_fighter_raw_0028A550, 0x00278364u, combat() + combate::equipos, 0);
        g.cycles(4);
        co_await g.invoke(fn::fight_camera_place_on_entrance_curve_002888E0, 0x00278374u, camera, followed, field(partida::recorrido));
        g.cycles(2);
        co_await g.loop(0x002781A4u);
    }
    g.cycles(2);
    if (enters) {
        go_to(g.read16(match + partida::paso) + 1u, 4);
    } else {
        go_to(subpaso_partida::cierra_entrada, 3);
    }
    co_return c.r[v0].d[0];
}

// ---- La nota de estilo ----

// combat_rate_fighting_style_003B4C50(a0 = registro de la pelea del luchador, resultado_ronda_combate) -> v0: la nota de estilo, de 0 (la mejor) a 5: la tercera de las que da
// combat_compute_round_result_scores_003B4390. Suma cinco parciales de 0 a 5: el ultimo ataque, el medidor que quedo, el cosmo que gano (kCosmoGained), los impulsos hacia atras (vale
// doble) y el tiempo retrocediendo. Si la historia corto la pelea, los dos ultimos valen lo peor.
// Rareza del original: tambien pide el parcial del tiempo en guardia, y no lo suma.
// MOD-HOOK: que se premia: dato::puntaje_medidor_final, puntaje_cosmo_ganado, puntaje_impulsos_atras y puntaje_retroceso; hasta que suma llega cada nota: dato::umbrales_rango_puntaje.
Task combat_rate_fighting_style_003B4C50(Guest &g) {
    constexpr std::uint32_t kCosmoGained = 44u, kTimeGuarded = 48u, kTimeUnguarded = 52u;                          // float
    constexpr std::uint32_t kDashesBack = 56u, kDashesForward = 58u;                                              // std::uint16_t
    constexpr std::uint32_t kTimeRetreating = 60u, kTimeAdvancing = 64u, kWorst = 5u, kMarks = 5u;                // los dos primeros, float
    Cpu &c = *g.c;
    const std::uint32_t record = u32(g.arg(0));
    const auto half = [](std::uint64_t value) { return u32(value) & 0xFFFFu; };

    const std::uint32_t last_attack = g.read16(record + resultado_ronda_combate::ultimo_ataque);
    g.cycles(13);
    const std::uint32_t gauge_left = half(co_await g.invoke(fn::count_leading_thresholds_above_value_003B54D0, 0x003B4C84u, g.read16(record + resultado_ronda_combate::medidor),
                                                            dato::puntaje_medidor_final));
    const std::uint32_t gained = clean::to_u16_points(c, g.read_float(record + kCosmoGained));
    g.cycles(5);
    const std::uint32_t cosmo_gained = half(co_await g.invoke(fn::count_leading_thresholds_above_value_003B54D0, 0x003B4CDCu, gained, dato::puntaje_cosmo_ganado));

    const Float guarded = g.read_float(record + kTimeGuarded), guard_total = g.add(guarded, g.read_float(record + kTimeUnguarded));
    g.cycles(8);
    if (!clean::equal(c, clean::kZero, guard_total)) {
        g.cycles(7);
        co_await g.invoke(fn::count_leading_thresholds_below_value_003B53E0, 0x003B4D18u, dato::puntaje_tiempo_en_guardia, g.div(guarded, guard_total));  // y no lo usa
    }

    const std::uint32_t dashes_back = g.read16(record + kDashesBack), dashes = half(dashes_back + g.read16(record + kDashesForward));
    std::uint32_t dash_mark = kWorst, retreat_mark = kWorst;
    g.cycles(6);
    if (dashes != 0u) {
        g.cycles(17);
        dash_mark = half(co_await g.invoke(fn::count_leading_thresholds_below_value_003B53E0, 0x003B4DACu, dato::puntaje_impulsos_atras,
                                           g.div(Guest::from_int(i32(dashes_back)), Guest::from_int(i32(dashes)))));
        g.cycles(2);
    } else {
        g.cycles(1);
    }
    const Float retreating = g.read_float(record + kTimeRetreating), walk_total = g.add(retreating, g.read_float(record + kTimeAdvancing));
    g.cycles(8);
    if (!clean::equal(c, clean::kZero, walk_total)) {
        g.cycles(7);
        retreat_mark = half(co_await g.invoke(fn::count_leading_thresholds_below_value_003B53E0, 0x003B4DF4u, dato::puntaje_retroceso, g.div(retreating, walk_total)));
        g.cycles(2);
    } else {
        g.cycles(1);
    }
    const bool interrupted = g.read8(record + resultado_ronda_combate::pelea_interrumpida) != 0u;
    if (interrupted) dash_mark = retreat_mark = kWorst;
    g.cycles(interrupted ? 6 : 4);

    // El original suma en decimales; con numeros de 16 bits da lo mismo.
    const std::uint32_t total = last_attack + gauge_left + cosmo_gained + 2u * dash_mark + retreat_mark;
    clean::leave_in_f0(c, Float{total});
    clean::leave_in_v1(c, half(total));
    g.cycles(40);
    std::uint32_t note = 0u;
    for (;;) {
        const bool fits = half(total) <= g.read16(dato::umbrales_rango_puntaje + 2u * note);
        g.cycles(fits ? 6 : 4);
        if (fits) break;
        ++note;
        g.cycles(note < kMarks ? 4 : 5);
        if (note >= kMarks) break;
        co_await g.loop(0x003B4F60u);
    }
    g.cycles(8);
    co_return note;
}

}  // namespace
