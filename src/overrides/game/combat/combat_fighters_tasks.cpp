// combat: lo que el combate les hace a todos los luchadores a la vez: los efectos con los que nacen, soltarlos, separar los cuerpos que se encimaron, y las dos formas de cortar
// lo que esta pasando (una escena, o el final de una ronda), en C++ comun (etapa 4). Lo incluye overrides.cpp.
//
// Son 32 lugares: dos equipos de 16. team_get_fighter_0028A510 devuelve solo a quien esta en juego; team_get_fighter_raw_0028A550, a cualquiera que ocupe el lugar.
// Como leer estas funciones: el comienzo de fighter_damage_tasks.cpp.
// Comprobacion: python tools/re/etapa4_check.py 27B940 27E220 27F980 27FA90 27FE40

namespace {

struct EveryFighter {
    static constexpr std::uint32_t kTeams = 2u, kSlots = 16u, kPlaces = kTeams * kSlots;
    static constexpr std::uint32_t kEffects = 140u;    // del combate: el efecto de entrada de cada lugar (puntero, o 0); las siguen combate::efecto_creado_primero y _segundo
    static constexpr std::uint32_t kClearedAtOnce = 8u;  // el original vacia esa lista de a ocho

    static std::uint32_t team(std::uint32_t combat, std::uint32_t number) { return combat + combate::equipos + number * clean::kTeamBytes; }
    static void clear_effects(Guest &g, std::uint32_t combat, std::uint32_t first) {
        for (std::uint32_t place = first; place < first + kClearedAtOnce; ++place) g.write32(combat + kEffects + 4u * place, 0u);
        g.cycles(15);
    }
};

// ---- Cortar lo que esta pasando ----

// combat_cut_scene_on_exit_0027B940(a0 = combate): lo que se hace al salir de la pelea desde la pausa. Si habia una escena (Big Bang Attack o agarre) le avisa que termine; siempre deja
// anotado camara_pelea::bandera_escena_llamada.
Task combat_cut_scene_on_exit_0027B940(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t combat = u32(g.arg(0));

    const std::uint32_t phase = g.read16(combat + combate::fase);
    g.cycles(8);
    if (phase == fase_combate::escena_bba) {
        const std::uint32_t scene = g.read32(combat + combate::escena);
        g.cycles(9);
        if (scene != 0u) {
            g.cycles(2);
            co_await g.invoke(fn::cutscene_cancel_001D06D0, 0x0027B9A0u, scene);
        }
        g.cycles(6);
    } else {
        g.cycles(phase == fase_combate::victoria ? 6 : phase == fase_combate::escena_resurreccion ? 9 : phase == fase_combate::pelea ? 15 : 16);
    }
    g.write8(combat + combate::camara_pelea + camara_pelea::bandera_escena_llamada, 1u);
    clean::leave_in_v1(c, 1u);
    co_return c.r[v0].d[0];
}

// combat_reset_veil_time_and_sound_0027E220(a0 = combate): deja todo como para empezar otra ronda: el velo transparente y escondido, las barras y el reloj a la vista, el tiempo en
// camara lenta (dato::camara_lenta_escala; quien la llama lo devuelve a 1), la voz que sonaba apagandose y los sonidos comunes cortados.
// MOD-HOOK: cuanto tarda en apagarse la voz: dato::duracion_fundido_audio_un_tercio (segundos).
Task combat_reset_veil_time_and_sound_0027E220(Guest &g) {
    constexpr std::uint32_t kVeil = 132u, kVeilNode = 0u, kVeilSprite = 8u, kSpriteOpacity = 192u;       // del combate, y del velo
    constexpr std::uint32_t kSpriteTable = 8u, kRefreshMethod = 36u;                                    // del dibujo del velo
    constexpr std::uint32_t kNodeObject = 256u, kNodeObjectTable = 16u, kHideMethod = 28u;              // del nodo que lo muestra; el metodo recibe 1 para esconder
    constexpr std::uint32_t kClockShown = 2u;                                                           // bit de reloj_combate::banderas
    constexpr std::uint32_t kStreams = 4u, kStreamBytes = 40u, kNoStream = 0xFFFFFFFFu, kFadeAt = 60u;  // del reproductor de flujos; kFadeAt, en la pila
    constexpr std::uint32_t kBankTable = 68u, kStopAllMethod = 116u;                                    // del banco de sonidos
    Cpu &c = *g.c;
    const std::uint32_t combat = u32(g.arg(0)), camera = combat + combate::camara_pelea;
    const auto field = [&](std::uint32_t offset) { return g.read32(combat + offset); };
    const auto method = [&](std::uint32_t object, std::uint32_t table, std::uint32_t offset) { return g.read32(g.read32(object + table) + offset); };

    // El velo.
    const std::uint32_t veil = field(kVeil);
    const Float clear = g.read_float(reg(c, gp) - gp_::velo_transparente);
    g.cycles(10);
    co_await g.invoke(fn::set_float_at_12_0015F010, 0x0027E248u, g.read32(veil + kVeilSprite) + kSpriteOpacity, clear);
    const std::uint32_t sprite = g.read32(veil + kVeilSprite);
    g.cycles(5);
    co_await g.invoke(method(sprite, kSpriteTable, kRefreshMethod), 0x0027E25Cu, sprite);
    const std::uint32_t shown = g.read32(g.read32(field(kVeil) + kVeilNode) + kNodeObject);
    g.cycles(7);
    co_await g.invoke(method(shown, kNodeObjectTable, kHideMethod), 0x0027E278u, shown, 1);
    g.cycles(3);
    co_await g.invoke(fn::sprite_fade_set_inset_screen_rect_0015A280, 0x0027E284u, field(kVeil), reg(c, gp) - gp_::velo_margen);

    // El reloj, las barras y el tiempo.
    g.cycles(2);
    co_await g.invoke(fn::update_flags_of_three_children_00292140, 0x0027E28Cu, field(combate::hud));
    const Float slow = g.read_float(dato::camara_lenta_escala);
    const std::uint32_t clock = g.read32(field(combate::hud) + hud::reloj);
    g.write16(clock + reloj_combate::banderas, g.read16(clock + reloj_combate::banderas) & ~kClockShown);
    g.write32(combat + combate::tiempo_acumulado, 0u);
    g.write32(camera + camara_pelea::reloj_sonido_periodico, 0u);
    g.write32(combat + combate::duracion_escala_tiempo, 0u);
    g.write32(combat + combate::escala_tiempo_pedida, 0u);
    g.write8(combat + combate::escala_tiempo_aplicada, 0u);
    g.write_float(combat + combate::escala_tiempo, slow);
    clean::leave_in_f0(c, slow);
    clean::leave_in_v1(c, word(kNoStream));
    g.cycles(17);

    // La voz que se estaba oyendo.
    if (field(combate::camara_pelea + camara_pelea::id_flujo) != kNoStream) {
        const std::uint32_t fade = reg(c, sp) + kFadeAt;
        g.write_float(fade, g.read_float(dato::duracion_fundido_audio_un_tercio));
        const std::uint32_t stream = field(combate::camara_pelea + camara_pelea::id_flujo);
        g.cycles(5);
        co_await g.invoke(fn::get_game_001363C0, 0x0027E2F8u);
        g.cycles(2);
        const std::uint32_t game = u32(co_await g.invoke(fn::get_game_001363C0, 0x0027E300u));
        if (i32(stream) >= 0) {
            g.cycles(9);
            co_await g.invoke(fn::update_fade_001CF3B0, 0x0027E330u, g.read32(g.read32(game + juego::reproductor_flujos) + kStreams) + stream * kStreamBytes, fade);
            g.cycles(2);
            co_await g.loop(0x0027E30Cu);
        } else {
            g.cycles(3);
        }
        g.cycles(2);
        g.write32(camera + camara_pelea::id_flujo, kNoStream);
        clean::leave_in_v1(c, word(kNoStream));
        co_await g.loop(0x0027E2D0u);
    }

    const std::uint32_t bank = field(combate::banco_sonidos);
    g.cycles(3);
    if (bank != 0u) {
        g.cycles(4);
        co_await g.invoke(method(bank, kBankTable, kStopAllMethod), 0x0027E348u, bank, 1);
        g.cycles(2);
        co_await g.loop(0x0027E2DCu);
    }
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// ---- Los efectos con los que nacen ----

// combat_release_fighters_and_effects_0027F980(a0 = combate): suelta lo que cada luchador lleva colgado y todos los efectos, y olvida los de entrada. Lo que sigue es desarmar la
// pelea o crear los efectos de nuevo (combat_create_entrance_effects_0027FA90).
Task combat_release_fighters_and_effects_0027F980(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t combat = u32(g.arg(0));

    g.cycles(9);
    for (std::uint32_t team = 0u;;) {
        g.cycles(7);
        for (std::uint32_t slot = 0u;;) {
            g.cycles(3);
            const std::uint64_t fighter = co_await g.invoke(fn::team_get_fighter_0028A510, 0x0027F9CCu, EveryFighter::team(combat, team), slot);
            g.cycles(3);
            if (fighter != 0u) {
                g.cycles(2);
                co_await g.invoke(fn::fighter_slot_release_empty_hook_002A14B0, 0x0027F9E0u, fighter);
                g.cycles(2);
                co_await g.invoke(fn::fighter_stop_attached_clear_timer_001F61A0, 0x0027F9E8u, u32(fighter) + luchador::modelo);
            }
            g.cycles(5);
            if (++slot >= EveryFighter::kSlots) break;
            co_await g.loop(0x0027F9C0u);
        }
        g.cycles(5);
        if (++team >= EveryFighter::kTeams) break;
        co_await g.loop(0x0027F9A4u);
    }

    g.cycles(2);
    co_await g.invoke(fn::call_00183D00_with_global_120_0028FE40, 0x0027FA18u, g.read32(combat + combate::gestor_efectos));
    g.cycles(1);
    for (std::uint32_t place = 0u;;) {
        EveryFighter::clear_effects(g, combat, place);
        place += EveryFighter::kClearedAtOnce;
        if (place >= EveryFighter::kPlaces) break;
        co_await g.loop(0x0027FA1Cu);
    }
    g.write32(combat + combate::efecto_creado_primero, 0u);
    g.write32(combat + combate::efecto_creado_segundo, 0u);
    g.cycles(5);
    co_await g.invoke(fn::forward_if_member_88_001C7660, 0x0027FA6Cu, g.read32(g.read32(combat + combate::hud) + hud::mensaje_tutorial));
    g.cycles(8);
    co_return c.r[v0].d[0];
}

// combat_create_entrance_effects_0027FA90(a0 = combate): crea, escondidos, los efectos que la pelea tiene siempre a mano: uno por cada luchador de los que tienen entrada
// (kEntranceEffect) y, en la carrera, los dos que marcan a los rivales (kMarks). En una pelea comun no hay marcas. Quien los muestra es otro.
// MOD-HOOK: que efecto acompania la entrada de un luchador: kEntranceEffect; y las dos marcas de la carrera: kMarks. Son numeros del juego de efectos que cargo el gestor.
Task combat_create_entrance_effects_0027FA90(Guest &g) {
    constexpr std::uint32_t kCreateMethod = 128u;                  // del gestor: (gestor, efecto, nodo que sigue, donde se dibuja, a quien sigue)
    constexpr std::uint32_t kEffectTable = 144u, kHideMethod = 76u;  // del efecto; el metodo recibe 1 para esconderlo
    constexpr std::uint32_t kViewA = 116u, kViewB = 120u;          // del combate: las dos vistas en las que se dibuja
    constexpr std::uint32_t kEntranceEffect = 15u;
    struct Mark {
        std::uint32_t effect, view, field, back_create, back_hide;
    };
    static constexpr Mark kMarks[] = {{38u, kViewA, combate::efecto_creado_primero, 0x0027FC64u, 0x0027FC84u}, {44u, kViewB, combate::efecto_creado_segundo, 0x0027FCA4u, 0x0027FCC4u}};
    Cpu &c = *g.c;
    const std::uint32_t combat = u32(g.arg(0));
    const auto manager = [&] { return g.read32(combat + combate::gestor_efectos); };
    const auto create = [&] { return g.read32(g.read32(manager() + tarea_con_modelos::tabla_virtual) + kCreateMethod); };
    const auto hide = [&](std::uint32_t effect) { return g.read32(g.read32(effect + kEffectTable) + kHideMethod); };

    g.cycles(8);
    for (std::uint32_t place = 0u;;) {
        EveryFighter::clear_effects(g, combat, place);
        place += EveryFighter::kClearedAtOnce;
        if (place >= EveryFighter::kPlaces) break;
        co_await g.loop(0x0027FAB0u);
    }

    g.cycles(1);
    for (std::uint32_t place = 0u;;) {
        g.cycles(12);
        const std::uint64_t anyone = co_await g.invoke(fn::team_get_fighter_raw_0028A550, 0x0027FB2Cu, EveryFighter::team(combat, place / EveryFighter::kSlots), place % EveryFighter::kSlots);
        g.cycles(2);
        if (anyone != 0u) {
            g.cycles(2);
            const std::uint64_t fighter = co_await g.invoke(fn::return_self_if_field_84_zero_002B0C30, 0x0027FB3Cu, anyone);
            g.cycles(3);
            if (fighter != 0u) {
                g.cycles(2);
                const std::uint64_t has_entrance = co_await g.invoke(fn::combat_has_entrance_enabled_002A1730, 0x0027FB50u, fighter);
                g.cycles(2);
                if (has_entrance != 0u) {
                    g.cycles(2);
                    const std::uint32_t own_place = u32(co_await g.invoke(fn::fighter_index_from_half_92_row_002B0BE0, 0x0027FB60u, fighter)) & 0xFFFFu;
                    g.cycles(12);
                    const std::uint32_t effect = u32(co_await g.invoke(create(), 0x0027FB90u, manager(), kEntranceEffect, 0, g.read32(combat + kViewA), 0));
                    g.write32(combat + EveryFighter::kEffects + 4u * own_place, effect);
                    g.cycles(6);
                    co_await g.invoke(hide(effect), 0x0027FBA8u, effect, 1);
                }
            }
        }
        g.cycles(5);
        if (++place >= EveryFighter::kPlaces) break;
        co_await g.loop(0x0027FAF0u);
    }

    // Una llamada que quedo vacia, a cada luchador en juego.
    g.cycles(1);
    for (std::uint32_t team = 0u;;) {
        g.cycles(8);
        for (std::uint32_t slot = 0u;;) {
            g.cycles(3);
            const std::uint64_t fighter = co_await g.invoke(fn::team_get_fighter_0028A510, 0x0027FBECu, EveryFighter::team(combat, team), slot);
            g.cycles(3);
            if (fighter != 0u) {
                g.cycles(2);
                co_await g.invoke(fn::empty_stub_for_fighter_resources_002A14C0, 0x0027FC00u, fighter);
            }
            g.cycles(5);
            if (++slot >= EveryFighter::kSlots) break;
            co_await g.loop(0x0027FBE0u);
        }
        g.cycles(5);
        if (++team >= EveryFighter::kTeams) break;
        co_await g.loop(0x0027FBC0u);
    }

    const std::uint32_t common_fight = g.read8(combat + combate::sin_entrada);
    g.cycles(3);
    if (common_fight != 0u) {
        for (const Mark &mark : kMarks) g.write32(combat + mark.field, 0u);
        clean::leave_in_v1(c, common_fight);
        g.cycles(10);
        co_return c.r[v0].d[0];
    }
    bool last_made = false;
    for (const Mark &mark : kMarks) {
        g.cycles(8);
        const std::uint32_t effect = u32(co_await g.invoke(create(), mark.back_create, manager(), mark.effect, 0, g.read32(combat + mark.view), 0));
        g.write32(combat + mark.field, effect);
        g.cycles(4);
        last_made = effect != 0u;
        if (last_made) {
            g.cycles(4);
            co_await g.invoke(hide(effect), mark.back_hide, effect, 1);
        }
    }
    if (last_made) {
        g.cycles(2);
        co_await g.loop(0x0027FC3Cu);
        g.cycles(2);
    } else {
        g.cycles(1);
    }
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// ---- Los cuerpos ----

// combat_push_every_pair_apart_0027FE40(a0 = combate): separa los cuerpos que se encimaron: cada luchador contra todos los demas, de los dos equipos. Cada pareja pasa dos veces, una
// en cada orden.
// MOD-HOOK: para que los companeros no se empujen entre ellos, saltear la llamada cuando `team` es `other_team`.
Task combat_push_every_pair_apart_0027FE40(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t combat = u32(g.arg(0));

    g.cycles(12);
    for (std::uint32_t team = 0u;;) {
        g.cycles(8);
        for (std::uint32_t slot = 0u;;) {
            g.cycles(3);
            const std::uint64_t fighter = co_await g.invoke(fn::team_get_fighter_raw_0028A550, 0x0027FE9Cu, EveryFighter::team(combat, team), slot);
            g.cycles(3);
            if (fighter != 0u) {
                g.cycles(2);
                for (std::uint32_t other_team = 0u;;) {
                    g.cycles(8);
                    for (std::uint32_t other_slot = 0u;;) {
                        g.cycles(3);
                        const std::uint64_t other = co_await g.invoke(fn::team_get_fighter_raw_0028A550, 0x0027FEDCu, EveryFighter::team(combat, other_team), other_slot);
                        g.cycles(other != 0u ? 5 : 3);
                        if (other != 0u && other != fighter) {
                            g.cycles(2);
                            co_await g.invoke(fn::fighter_pair_push_apart_bodies_002AFD80, 0x0027FEF8u, fighter, other);
                        }
                        g.cycles(5);
                        if (++other_slot >= EveryFighter::kSlots) break;
                        co_await g.loop(0x0027FED0u);
                    }
                    g.cycles(5);
                    if (++other_team >= EveryFighter::kTeams) break;
                    co_await g.loop(0x0027FEB0u);
                }
            }
            g.cycles(5);
            if (++slot >= EveryFighter::kSlots) break;
            co_await g.loop(0x0027FE90u);
        }
        g.cycles(5);
        if (++team >= EveryFighter::kTeams) break;
        co_await g.loop(0x0027FE70u);
    }
    clean::leave_in_v1(c, 0u);
    g.cycles(11);
    co_return c.r[v0].d[0];
}

}  // namespace
