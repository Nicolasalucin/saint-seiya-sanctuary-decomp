// combat: la pelea de demostracion, la que se juega sola cuando nadie toca nada en el titulo, en C++ comun (etapa 4). Lo incluye overrides.cpp.
//
// Es una tarea que arma una partida de tipo "demostracion" con dos luchadores manejados por la maquina, espera a que cargue, la deja correr hasta un K.O. o hasta que alguien aprieta
// Start, y la borra. Los personajes y el escenario salen de una tabla (dato::peleas_demostracion) o de un sorteo.
// Como leer estas funciones: el comienzo de fighter_damage_tasks.cpp.
// Comprobacion: python tools/re/etapa4_check.py 352830 3528D0 352A00 352DB0 352E70 27AA20

namespace {

struct DemoFight {
    static constexpr std::uint32_t kState = 0u, kStep = 60u, kChoice = 64u;                       // std::uint16_t: que hace, el paso de kBuilding, y como se elige la pelea
    static constexpr std::uint32_t kTimeLeft = 72u, kButtonPressed = 76u;                         // float: baja en cada cuadro, aca nadie lo mira; std::uint8_t
    static constexpr std::uint32_t kBuilding = 0u, kFighting = 1u, kLeaving = 2u;                 // kState
    static constexpr std::uint32_t kTaskState = 48u, kTaskTable = 56u, kTaskFinished = 4u;        // de la partida, que tambien es una tarea
    static constexpr std::uint32_t kDestroyMethod = 44u, kFreeMemory = 1u;

    static std::uint32_t match(Guest &g, std::uint32_t demo) { return g.read32(demo + pelea_demostracion::partida); }
};

// demo_fight_construct_00352E70(a0 = donde): recien creada, sin partida. Devuelve a0.
Task demo_fight_construct_00352E70(Guest &g) {
    constexpr std::uint32_t kTaskPriority = 1536u;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t demo = u32(self);

    g.cycles(6);
    co_await g.invoke(fn::task_construct_00136ED0, 0x00352E88u, self, kTaskPriority);
    clean::set_task_tables(g, self, dato::tv_capa_de_pantalla);
    g.write16(demo + DemoFight::kStep, 0u);
    clean::set_task_tables(g, self, dato::tv_pelea_demostracion);
    g.write32(demo + pelea_demostracion::partida, 0u);
    clean::leave_in_v1(*g.c, word(dato::tv_pelea_demostracion + 20u));
    g.cycles(25);
    co_return self;
}

// demo_fight_destruct_00352830(a0 = tarea, o 0; a1 = positivo, 16 bits, para liberar tambien su memoria): su destructor. La partida ya no esta: la borro demo_fight_update. Devuelve a0.
Task demo_fight_destruct_00352830(Guest &g) {
    const std::uint64_t self = g.arg(0);
    const bool free_memory = i16(g.arg(1)) > 0;

    g.cycles(7);
    if (self != 0u) {
        clean::set_task_tables(g, self, dato::tv_pelea_demostracion);
        clean::set_task_tables(g, self, dato::tv_capa_de_pantalla);
        g.cycles(21);
        co_await g.invoke(fn::task_destruct_00136DC0, 0x003528A0u, self, 0);
        g.cycles(4);
        if (free_memory) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, 0x003528B8u, self);
        }
    }
    g.cycles(6);
    co_return self;
}

// demo_fight_update_00352DB0(a0 = tarea): un cuadro. Cuando la partida termino de irse, la borra y se borra a si misma.
Task demo_fight_update_00352DB0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t demo = u32(self);

    const std::uint32_t state = g.read16(demo + DemoFight::kState);
    g.cycles(7);
    if (state == DemoFight::kLeaving) {
        const std::uint32_t match = DemoFight::match(g, demo);
        const bool finished = g.read32(match + DemoFight::kTaskState) == DemoFight::kTaskFinished;
        clean::leave_in_v1(c, DemoFight::kTaskFinished);
        g.cycles(5);
        if (finished) {
            g.cycles(2);
            if (match != 0u) {
                g.cycles(4);
                co_await g.invoke(g.read32(g.read32(match + DemoFight::kTaskTable) + DemoFight::kDestroyMethod), 0x00352E34u, match, DemoFight::kFreeMemory);
            }
            g.write32(demo + pelea_demostracion::partida, 0u);
            g.cycles(3);
            co_await g.invoke(fn::call_136980_if_set_then_136cf0_00136940, 0x00352E40u, self);
        }
    } else if (state == DemoFight::kFighting) {
        g.cycles(5);
        co_await g.invoke(fn::demo_fight_watch_003528D0, 0x00352E00u, self);
        g.cycles(2);
    } else if (state == DemoFight::kBuilding) {
        g.cycles(7);
        co_await g.invoke(fn::demo_fight_start_00352A00, 0x00352DF0u, self);
        g.cycles(2);
    } else {
        clean::leave_in_v1(c, DemoFight::kFighting);
        g.cycles(6);
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// demo_fight_watch_003528D0(a0 = tarea): mientras se pelea. La corta (match_set_flag_and_byte_422_423_0027A850) si alguien apreto Start en algun mando o si el primero de alguno de
// los dos equipos ya no puede seguir. Cuando la partida termina de irse pasa a kLeaving.
// MOD-HOOK: que corta la demostracion: `ends`. El reloj kTimeLeft baja pero nadie lo mira: para que dure un tiempo fijo, compararlo con 0 aca.
Task demo_fight_watch_003528D0(Guest &g) {
    constexpr std::uint32_t kStartButton = 8u, kTeams = 2u, kIsAliveMethod = 96u;  // el metodo, de la tabla virtual del luchador
    Cpu &c = *g.c;
    const std::uint32_t demo = u32(g.arg(0));

    g.cycles(7);
    const std::uint64_t pads = co_await g.invoke(fn::get_pads_00135C90, 0x003528ECu);
    g.cycles(3);
    const std::uint64_t pressed = co_await g.invoke(fn::pad_get_pressed_0013B180, 0x003528F8u, pads, -1);  // -1: cualquier mando
    g.cycles(4);
    if ((pressed & kStartButton) != 0u) {
        g.write8(demo + DemoFight::kButtonPressed, 1u);
        g.cycles(3);
        co_await g.loop(0x00352908u);
    }
    const Float time_left = g.sub(g.read_float(demo + DemoFight::kTimeLeft), g.read_float(dato::paso_tiempo_por_cuadro));
    g.write_float(demo + DemoFight::kTimeLeft, time_left);
    clean::leave_in_f0(c, time_left);

    const std::uint32_t match = DemoFight::match(g, demo);
    const bool finished = g.read32(match + DemoFight::kTaskState) == DemoFight::kTaskFinished;
    g.cycles(10);
    if (finished) {
        g.write16(demo + DemoFight::kState, DemoFight::kLeaving);
        g.write16(demo + DemoFight::kStep, 0u);
        clean::leave_in_v1(c, DemoFight::kLeaving);
        g.cycles(4);
        co_await g.loop(0x003529C4u);
        g.cycles(7);
        co_return c.r[v0].d[0];
    }

    bool ends = g.read8(demo + DemoFight::kButtonPressed) != 0u;
    g.cycles(ends ? 7 : 6);
    if (g.read32(match + partida::combate) != 0u) {
        g.cycles(1);
        for (std::uint32_t team = 0u;;) {
            const std::uint32_t combat = g.read32(DemoFight::match(g, demo) + partida::combate);
            g.cycles(10);
            const std::uint64_t fighter = co_await g.invoke(fn::team_get_fighter_0028A510, 0x00352978u, combat + combate::equipos + team * clean::kTeamBytes, 0);
            g.cycles(4);
            const std::uint64_t alive = co_await g.invoke(g.read32(g.read32(u32(fighter) + luchador::tabla_virtual) + kIsAliveMethod), 0x00352988u, fighter);
            g.cycles(3);
            if ((alive & 0xFFu) == 0u) {
                ends = true;
                g.cycles(1);
            }
            g.cycles(5);
            if (++team >= kTeams) break;
            co_await g.loop(0x00352950u);
        }
        g.cycles(1);
    }
    clean::leave_in_v1(c, 0u);
    g.cycles(2);
    if (!ends) {
        g.cycles(6);
        co_return c.r[v0].d[0];
    }
    g.cycles(3);
    co_await g.invoke(fn::match_set_flag_and_byte_422_423_0027A850, 0x003529C4u, DemoFight::match(g, demo), 0);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// demo_fight_start_00352A00(a0 = tarea): arma la pelea y, en los cuadros siguientes, espera a que cargue. En la pila prepara una configuracion_partida con los 32 lugares libres, sienta a
// los dos luchadores, crea la partida y se la copia.
// kChoice: 0 = una fila de dato::peleas_demostracion que no sea la de la vez pasada; 1 = todo sorteado, con dos personajes distintos (las versiones de un mismo personaje no valen);
// cualquier otro = nadie en ningun lugar.
// MOD-HOOK: que peleas se ven en la demostracion: dato::peleas_demostracion; cuantas filas entran en el sorteo segun lo que se gano: kRowsAtFirst, kRowsLater y kRowsWithAll.
// MOD-HOOK: el nivel con el que pelea cada uno: kFirstDemoLevel mas el numero del personaje.
Task demo_fight_start_00352A00(Guest &g) {
    constexpr std::uint32_t kSettings = 64u;                                                  // en la pila
    constexpr std::uint32_t kPlaces = 32u, kPlaceBytes = 448u, kNobody = 255u, kNoStage = 65535u;
    constexpr std::uint32_t kConstructPlace = fn::participant_construct_00222450, kDestroyPlace = fn::participant_destroy_002223E0;
    // De cada participante, ademas de configuracion_partida. De los que dicen kUnknown no se sabe que son.
    constexpr std::uint32_t kGivenControl = 4u, kPad = 10u, kStatus = 16u, kLevel = 404u, kMachine = 1u;  // el ultimo, un valor de configuracion_partida::clase_control
    constexpr std::uint32_t kUnknown400 = 400u, kUnknown402 = 402u, kUnknown416 = 416u, kUnknown420 = 420u, kUnknown424 = 424u, kFlags = 428u, kFlagCount = 6u;
    constexpr Float kFullLife{f32(100.0f)};
    constexpr std::uint32_t kBuild = 0u, kWaitLoad = 1u;                                      // kStep
    constexpr std::uint32_t kFromTable = 0u, kDrawn = 1u;                                     // kChoice
    constexpr std::uint32_t kRowsAtFirst = 4u, kRowsLater = 10u, kRowsWithAll = 11u, kRowBytes = 6u, kEverythingFlag = 2u;
    constexpr std::uint32_t kStages = 14u, kCharacters = 29u, kFirstDemoLevel = 19u;          // los que entran en el sorteo
    constexpr std::uint32_t kMatchBytes = 14832u, kDemonstration = 3u, kStageReady = 2u;      // partida::tipo_partida y partida::etapa_inicio
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t demo = u32(self);

    const std::uint32_t step = g.read16(demo + DemoFight::kStep);
    g.cycles(10);
    if (step == kWaitLoad) {
        g.cycles(2);
        co_await g.invoke(fn::get_game_001363C0, 0x00352D68u);  // no usa lo que devuelve
        const bool ready = g.read32(DemoFight::match(g, demo) + partida::etapa_inicio) == kStageReady;
        clean::leave_in_v1(c, kStageReady);
        g.cycles(5);
        if (ready) {
            g.write16(demo + DemoFight::kState, DemoFight::kFighting);
            g.write16(demo + DemoFight::kStep, kBuild);
            g.cycles(5);
            co_await g.invoke(fn::clear_global_flag_bit_by_index_00139260, 0x00352D90u, 0);
        }
        g.cycles(6);
        co_return c.r[v0].d[0];
    }
    if (step != kBuild) {
        clean::leave_in_v1(c, kWaitLoad);
        g.cycles(9);
        co_return c.r[v0].d[0];
    }

    // Los 32 lugares, libres.
    const std::uint32_t settings = reg(c, sp) + kSettings;
    const auto place = [&](std::uint32_t number) { return settings + kPlaceBytes * number; };
    g.cycles(11);
    co_await g.invoke(fn::construct_array_001020B0, 0x00352A5Cu, settings, kConstructPlace, kDestroyPlace, kPlaceBytes, kPlaces);
    g.cycles(1);
    for (std::uint32_t number = 0u;;) {
        const std::uint32_t at = place(number);
        g.write16(at + configuracion_partida::personaje, kNobody);
        g.write32(at + kGivenControl, 0u);
        for (const std::uint32_t half : {configuracion_partida::clase_control, configuracion_partida::equipo, kPad, kUnknown400, kUnknown402, kLevel}) g.write16(at + half, 0u);
        g.write_float(at + configuracion_partida::vida_maxima, kFullLife);
        g.write_float(at + configuracion_partida::vida_inicial, kFullLife);
        g.write32(at + kUnknown416, 0u);
        g.write_float(at + kUnknown420, clean::kOne);
        g.write_float(at + kUnknown424, clean::kOne);
        for (std::uint32_t flag = 0u; flag < kFlagCount; ++flag) g.write8(at + kFlags + flag, 0u);
        g.cycles(29);
        co_await g.invoke(fn::fighter_status_initialize_gauges_002B49A0, 0x00352AD4u, at + kStatus);
        g.cycles(5);
        if (++number >= kPlaces) break;
        co_await g.loop(0x00352A60u);
    }
    g.write16(settings + configuracion_partida::tiempo, 0u);
    g.write16(settings + configuracion_partida::escenario, kNoStage);
    const std::uint32_t choice = g.read16(demo + DemoFight::kChoice);
    g.cycles(7);

    // La cuenta la hace la division del procesador: queda en hi y lo.
    const auto one_of = [&](std::uint64_t drawn, std::uint32_t count) {
        mmi::divu(c, 0, u32(drawn), count);
        return u32(c.hi.d[0]) & 0xFFFFu;
    };
    const auto character = [&](std::uint32_t number) { return g.read16(place(number) + configuracion_partida::personaje); };
    const auto seat = [&](std::uint32_t number, std::uint32_t who) {  // el lugar 0 va al primer equipo y el 1, al segundo
        g.write16(place(number) + configuracion_partida::equipo, number);
        g.write16(place(number) + configuracion_partida::personaje, who);
        g.write16(place(number) + configuracion_partida::clase_control, kMachine);
    };
    const auto set_level = [&](std::uint32_t number, std::uint64_t base) {
        g.write16(place(number) + kUnknown400, 3u);
        g.write16(place(number) + kLevel, (u32(base) & 0xFFFFu) + kFirstDemoLevel);
        g.write16(place(number) + kUnknown402, 1u);
    };
    if (choice == kFromTable) {
        const bool progressed = g.read8(dato::contador_byte_progreso_guardado) != 0u;
        const bool everything = (g.read8(dato::banderas_progreso_guardadas) & kEverythingFlag) != 0u;
        const std::uint32_t rows = everything ? kRowsWithAll : progressed ? kRowsLater : kRowsAtFirst;
        g.cycles(13 + (progressed ? 1 : 0) + (everything ? 1 : 0));
        std::uint32_t chosen = 0u;
        for (;;) {
            g.cycles(2);
            chosen = one_of(co_await g.invoke(fn::random_next_mt19937_001AF5B0, 0x00352B50u), rows);
            const bool same_as_last = chosen == g.read16(reg(c, gp) - gp_::ultima_pelea_demostracion);
            g.cycles(6);
            if (!same_as_last) break;
            co_await g.loop(0x00352B48u);
        }
        g.write16(reg(c, gp) - gp_::ultima_pelea_demostracion, chosen);
        const std::uint32_t row = dato::peleas_demostracion + kRowBytes * chosen;  // escenario y los dos personajes
        g.write16(settings + configuracion_partida::escenario, g.read16(row));
        seat(0u, g.read16(row + 2u));
        g.cycles(19);
        set_level(0u, co_await g.invoke(fn::map_variant_character_id_to_base_001D8740, 0x00352BB4u, character(0u)));
        seat(1u, g.read16(row + 4u));
        g.cycles(17);
        set_level(1u, co_await g.invoke(fn::map_variant_character_id_to_base_001D8740, 0x00352BF8u, character(1u)));
        g.cycles(9);
    } else if (choice == kDrawn) {
        g.cycles(2);
        g.write16(settings + configuracion_partida::escenario, one_of(co_await g.invoke(fn::random_next_mt19937_001AF5B0, 0x00352C20u), kStages));
        g.cycles(6);
        seat(0u, one_of(co_await g.invoke(fn::random_next_mt19937_001AF5B0, 0x00352C38u), kCharacters));
        g.cycles(10);
        set_level(0u, co_await g.invoke(fn::map_variant_character_id_to_base_001D8740, 0x00352C60u, character(0u)));
        g.cycles(8);
        for (;;) {
            g.cycles(2);
            const std::uint32_t who = one_of(co_await g.invoke(fn::random_next_mt19937_001AF5B0, 0x00352C88u), kCharacters);
            g.write16(place(1u) + configuracion_partida::personaje, who);
            g.cycles(7);
            const std::uint64_t second = co_await g.invoke(fn::map_variant_character_id_to_base_001D8740, 0x00352CA4u, character(1u));
            g.cycles(3);
            const std::uint64_t first = co_await g.invoke(fn::map_variant_character_id_to_base_001D8740, 0x00352CB0u, character(0u));
            g.cycles(3);
            if (((first ^ second) & 0xFFFFu) != 0u) break;
            co_await g.loop(0x00352C80u);
        }
        seat(1u, character(1u));
        g.cycles(5);
        set_level(1u, co_await g.invoke(fn::map_variant_character_id_to_base_001D8740, 0x00352CD0u, character(1u)));
        g.cycles(8);
    } else {
        g.cycles(4);
    }

    // La partida.
    g.write16(settings + configuracion_partida::tiempo, 0u);
    g.cycles(2);
    const std::uint64_t made = co_await g.invoke(fn::operator_new_00100590, 0x00352CF8u, kMatchBytes);
    g.cycles(2);
    if (made != 0u) {
        g.cycles(2);
        co_await g.invoke(fn::match_construct_0027B330, 0x00352D08u, made);
    }
    g.write32(demo + pelea_demostracion::partida, u32(made));
    g.cycles(5);
    co_await g.invoke(fn::match_copy_settings_0027AEB0, 0x00352D1Cu, DemoFight::match(g, demo), settings, 0);
    g.write32(DemoFight::match(g, demo) + partida::tipo_partida, kDemonstration);
    g.cycles(6);
    co_await g.invoke(fn::task_add_child_00137320, 0x00352D34u, self, DemoFight::match(g, demo));
    g.write16(demo + DemoFight::kStep, g.read16(demo + DemoFight::kStep) + 1u);
    g.cycles(9);
    co_await g.invoke(fn::destroy_array_00102030, 0x00352D58u, settings, kDestroyPlace, kPlaceBytes, kPlaces);
    g.cycles(8);
    co_return c.r[v0].d[0];
}

// glow_task_destroy_0027AA20(a0 = tarea, a1 = 1 si se libera la memoria): destruye el dibujo que brilla y se apaga (partida::dibujo_demostracion_2; lo arma maybe_ConstructGlowTask_003530E0, y
// tambien lo usa el menu de idiomas). Es una clase que hereda de otra: primero va con sus tablas y despues con las de esa. Devuelve a0.
Task glow_task_destroy_0027AA20(Guest &g) {
    const std::uint64_t task = g.arg(0);
    const bool release = i16(g.arg(1)) > 0;
    g.cycles(7);
    if (task != 0u) {
        clean::set_task_tables(g, task, dato::tv_dibujo_que_brilla_en_56);
        g.cycles(10);
        co_await g.invoke(fn::maybe_EmptyMethod2_00353080, 0x0027AA64u, task);
        clean::set_task_tables(g, task, dato::tv_dibujo_con_textura_en_56);
        g.cycles(13);
        co_await g.invoke(fn::maybe_ReleaseChildren_003537A0, 0x0027AA98u, task);
        g.cycles(3);
        co_await g.invoke(fn::task_destruct_00136DC0, 0x0027AAA4u, task, 0);
        g.cycles(4);
        if (release) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, 0x0027AABCu, task);
        }
    }
    g.cycles(6);
    co_return task;
}

}  // namespace
