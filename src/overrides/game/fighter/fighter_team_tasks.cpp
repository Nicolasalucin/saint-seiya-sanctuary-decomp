// fighter: un equipo de la pelea y lo que se le hace a todos los luchadores a la vez, en C++ comun (etapa 4). Lo incluye
// overrides.cpp.
//
// El combate tiene dos equipos seguidos desde combate::equipos, con 16 lugares cada uno. Cada equipo cuelga ademas de una lista de tareas (la de
// combate::control_escala_tiempo) y lleva su propia lista con los luchadores a actualizar.
// Como leer estas funciones: el comienzo de fighter_damage_tasks.cpp.
// Comprobacion: python tools/re/etapa4_check.py 289C50 289D00 289DC0 289E20 289EA0 28A0B0 28A120 28A1A0 28A280 28A300 28A570 28A880 28A930 338040 338250 338300 338360 2802C0 280320 280890 280950 280FE0 281080 276660

namespace {

constexpr std::uint32_t kTeams = 2u, kTeamSlots = 16u;
// Campos de un equipo.
constexpr std::uint32_t kTeamOwnerList = 0u, kTeamNext = 4u;            // la lista de la que cuelga y el que le sigue en ella
constexpr std::uint32_t kTeamUpdateList = 44u;                         // sus luchadores a actualizar
constexpr std::uint32_t kTeamFighters = 64u, kTeamActiveSlot = 128u;    // los 16 punteros y el lugar del que esta peleando
constexpr std::uint32_t kTeamFirstChild = 8u, kTeamTable = 56u, kTeamNumber = 60u;  // el primero de los que cuelgan de el; su segunda tabla virtual; y 0 o 1 (16 bits)
constexpr std::uint32_t kNoSlot = 0xFFFFu;                             // 16 bits, con signo: -1

// ---- Armar un equipo ----

// El tiempo propio de un equipo, recien puesto: a la escala normal y sin ningun pedido. Es la misma pieza que lleva cada luchador (luchador::escala_tiempo y las que siguen).
void start_own_time(Guest &g, std::uint32_t team) {
    for (const std::uint32_t unknown : {16u, 28u}) g.write32(team + unknown, 0u);
    g.write_float(team + luchador::escala_tiempo, clean::kOne);
    g.write32(team + luchador::dt, 0u);
    g.write32(team + luchador::duracion_escala_tiempo, 0u);
    g.write32(team + luchador::escala_tiempo_pedida, 0u);
    g.write8(team + luchador::escala_tiempo_aplicada, 0u);
}

// team_construct_0028A930(a0 = donde): un equipo vacio, sin colgar de nada. Devuelve a0.
Task team_construct_0028A930(Guest &g) {
    constexpr std::uint32_t kClearedAtOnce = 8u;  // el original vacia los lugares de a ocho
    const std::uint64_t self = g.arg(0);
    const std::uint32_t team = u32(self);

    for (const std::uint32_t field : {kTeamOwnerList, kTeamNext, kTeamFirstChild}) g.write32(team + field, 0u);
    g.write32(team + luchador::tabla_virtual, dato::tv_objeto_con_partes);  // la de su clase base; antes el original pone la de la base de esa, que se pisa enseguida
    start_own_time(g, team);
    g.cycles(23);
    co_await g.invoke(fn::slot_entry_construct_zeroed_with_vtable_003382E0, 0x0028A98Cu, team + kTeamUpdateList);
    g.write32(team + luchador::tabla_virtual, dato::tv_equipo);
    g.write32(team + kTeamTable, dato::tv_equipo_en_56);
    g.write16(team + kTeamNumber, kNoSlot);
    g.cycles(9);
    for (std::uint32_t slot = 0u;;) {
        for (const std::uint32_t last = slot + kClearedAtOnce; slot < last; ++slot) g.write32(team + kTeamFighters + 4u * slot, 0u);
        g.cycles(15);
        if (slot == kTeamSlots) break;
        co_await g.loop(0x0028A9B0u);
    }
    g.write16(team + kTeamActiveSlot, kNoSlot);
    clean::leave_in_v1(*g.c, word(0xFFFFFFFFu));
    g.cycles(7);
    co_return self;
}

// team_destroy_00276660(a0 = equipo, a1: positivo en 16 bits = liberar tambien la memoria): saca a sus luchadores y lo descuelga, sin destruirlos. La usa el destructor del combate para los dos.
// Con a0 en 0 no hace nada. Devuelve a0.
Task team_destroy_00276660(Guest &g) {
    constexpr std::uint32_t kLeaveClock = 20u;  // el metodo que lo descuelga del reloj
    const std::uint64_t self = g.arg(0);
    const std::uint32_t team = u32(self);
    const bool release = i16(u32(g.arg(1))) > 0;
    g.cycles(7);
    if (self != 0u) {
        g.write32(team + luchador::tabla_virtual, dato::tv_equipo);
        g.write32(team + kTeamTable, dato::tv_equipo_en_56);
        g.cycles(7);
        co_await g.invoke(fn::team_remove_all_slots_and_unlink_0028A6D0, 0x00276698u, self);
        g.write32(team + kTeamTable, dato::tv_lista_de_lugares);  // la lista de los que se actualizan ocupa desde kTeamUpdateList, y su tabla cae en el mismo lugar que la del equipo
        g.cycles(7);
        co_await g.invoke(fn::list_clear_and_delete_array_00338220, 0x0027670Cu, team + kTeamUpdateList);
        g.cycles(2);
        co_await g.loop(0x002766A4u);

        g.write32(team + luchador::tabla_virtual, dato::tv_objeto_con_partes);
        g.cycles(9);
        co_await g.invoke(g.read32(dato::tv_objeto_con_partes + kLeaveClock), 0x002766C8u, self);
        g.write32(team + luchador::tabla_virtual, dato::tv_base_subobjeto_con_matriz);
        g.cycles(9);
        if (release) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, 0x002766F4u, self);
        }
    }
    g.cycles(7);
    co_return self;
}

// team_hang_from_combat_clock_0028A880(a0 = equipo, a1 = numero de equipo): lo cuelga del tiempo del combate, atras de los que ya estan, y le reserva la lista de lo que tiene que
// repartir. Lo descuelga team_remove_all_slots_and_unlink_0028A6D0.
Task team_hang_from_combat_clock_0028A880(Guest &g) {
    constexpr std::uint32_t kPendingLists = 1024u;  // cuantos luchadores entran en kTeamUpdateList
    Cpu &c = *g.c;
    const std::uint32_t team = u32(g.arg(0)), number = u32(g.arg(1));
    const std::uint32_t parent = clean::current_combat(c) + combate::control_escala_tiempo;

    std::uint32_t link = parent + kTeamFirstChild, last = g.read32(link);
    bool linked = false;
    g.cycles(7);
    if (last != 0u) {
        link = last + kTeamNext;
        last = g.read32(link);
        g.cycles(4);
        if (last != 0u) {
            link = last + kTeamNext;
            last = g.read32(link);
            g.cycles(4);
            while (last != 0u) {
                link = last + kTeamNext;
                last = g.read32(link);
                g.cycles(7);
                if (last != 0u) co_await g.loop(0x0028A8BCu);
            }
            g.write32(link, team);
            g.cycles(1);
            linked = true;
        }
    }
    if (!linked) {
        g.cycles(2);
        g.write32(link, team);
        co_await g.loop(0x0028A8DCu);
    }

    g.write32(team + kTeamOwnerList, parent);
    start_own_time(g, team);
    g.write16(team + kTeamNumber, number);
    g.cycles(13);
    co_await g.invoke(fn::slot_list_allocate_00338250, 0x0028A910u, team + kTeamUpdateList, kPendingLists);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// team_add_fighter_0028A570(a0 = equipo, a1 = luchador): lo pone en el primer lugar libre, le avisa, anota su lista de mensajes para repartirlos y, si nadie estaba
// peleando por el equipo, pasa a ser el. Con los 16 lugares ocupados el original no se detiene: escribe el puntero encima de kTeamNumber.
// MOD-HOOK: que el que entra pelee de inmediato aunque ya haya otro: quitar la condicion de kTeamActiveSlot (kNoSlot es que no hay nadie).
Task team_add_fighter_0028A570(Guest &g) {
    constexpr std::uint32_t kNone = 0xFFFFFFFFu;
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0), fighter = g.arg(1);
    const std::uint32_t team = u32(self), member = u32(fighter);
    const auto slot_address = [&](std::uint32_t slot) { return team + kTeamFighters + 4u * slot; };

    std::uint32_t slot = 0u;
    g.cycles(8);
    for (;;) {
        g.cycles(6);
        if (g.read32(slot_address(slot)) == 0u) {
            g.cycles(3);
            break;
        }
        g.cycles(5);
        if (++slot == kTeamSlots) {
            slot = kNone;
            g.cycles(1);
            break;
        }
        co_await g.loop(0x0028A590u);
    }
    g.cycles(6);
    co_await g.invoke(g.read32(g.read32(member + luchador::tabla_virtual) + clean::FighterMethod::kEnterFight), 0x0028A5E4u, fighter, self, slot & 0xFFFFu);
    g.cycles(8);
    g.write32(slot_address(slot), member);
    co_await g.invoke(fn::team_slot_list_link_entry_by_loop_003381C0, 0x0028A604u, team + kTeamUpdateList, member + luchador::par_de_arreglos_b);

    const std::uint32_t active = g.read16(team + kTeamActiveSlot);
    g.cycles(4);
    if (active == kNoSlot) {
        // En que lugar quedo.
        slot = 0u;
        g.cycles(1);
        for (;;) {
            g.cycles(6);
            if (word(g.read32(slot_address(slot))) == fighter) {
                g.cycles(3);
                break;
            }
            g.cycles(5);
            if (++slot == kTeamSlots) {
                slot = kNone;
                g.cycles(1);
                break;
            }
            co_await g.loop(0x0028A618u);
        }
        g.write16(team + kTeamActiveSlot, slot);
        g.cycles(slot != kNone ? 7 : 6);
    }
    clean::leave_in_v1(c, word(kNone));
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// ---- Vaciar un equipo ----

// team_remove_all_slots_and_unlink_0028A6D0(a0 = equipo): saca a todos los luchadores del equipo y descuelga al equipo de su lista. No los destruye: a cada uno le
// avisa (metodo kLeaveTeam, fighter_release_effects_and_leave_owner_002A7720) y borra su lugar. La llaman al destruir el equipo y al destruir el combate.
// MOD-HOOK: sacar a UN luchador en medio de la pelea: repetir el cuerpo del primer bucle para su lugar, como hace leave_team en team_battle.inc.
Task team_remove_all_slots_and_unlink_0028A6D0(Guest &g) {
    constexpr std::uint32_t kLeaveTeam = 56u, kUpdateNode = 60u;       // metodo del luchador, y su nodo en la lista del equipo
    constexpr std::uint32_t kListFirst = 8u;                           // el primero de la lista de la que cuelga el equipo
    Cpu &c = *g.c;
    const std::uint32_t team = u32(g.arg(0));
    const auto slot_address = [&](std::uint32_t slot) { return team + kTeamFighters + 4u * slot; };

    g.cycles(9);
    for (std::uint32_t slot = 0;;) {
        const std::uint32_t fighter = g.read32(slot_address(slot));
        g.cycles(6);
        if (fighter != 0u) {
            g.cycles(4);
            co_await g.invoke(g.read32(g.read32(fighter + luchador::tabla_virtual) + kLeaveTeam), 0x0028A71Cu, fighter);

            // El aviso pudo cambiar los lugares: se lo busca de nuevo.
            std::uint32_t found = 0;
            g.cycles(1);
            for (;;) {
                g.cycles(6);
                if (g.read32(slot_address(found)) == fighter) {
                    g.cycles(3);
                    break;
                }
                g.cycles(5);
                if (++found == kTeamSlots) {
                    found = kNoSlot;
                    g.cycles(1);
                    break;
                }
                co_await g.loop(0x0028A720u);
            }
            g.cycles(5);
            if (found != kNoSlot) {
                g.write32(slot_address(found), 0u);
                g.cycles(4);
                co_await g.loop(0x0028A778u);
            } else {
                g.cycles(1);
            }
            g.cycles(3);
            co_await g.invoke(fn::team_slot_list_unlink_entry_by_loop_00338160, 0x0028A784u, team + kTeamUpdateList, fighter + kUpdateNode);
            const bool was_active = g.read16(team + kTeamActiveSlot) == found;
            g.cycles(3);
            if (was_active) {
                g.write16(team + kTeamActiveSlot, kNoSlot);
                g.cycles(3);
                co_await g.loop(0x0028A790u);
            }
            g.write32(slot_address(slot), 0u);
            g.cycles(2);
        }
        g.cycles(5);
        if (++slot == kTeamSlots) break;
        co_await g.loop(0x0028A6F4u);
    }
    g.write16(team + kTeamActiveSlot, kNoSlot);

    // Descuelga al equipo: quien apuntaba a el pasa a apuntar al que le sigue. Tiene que estar en la lista: el original no mira donde termina.
    const std::uint32_t list = g.read32(team + kTeamOwnerList);
    g.cycles(5);
    if (list != 0u) {
        std::uint32_t link = list + kListFirst, member = g.read32(link);
        g.cycles(4);
        if (member == team) {
            const std::uint32_t next = g.read32(team + kTeamNext);
            g.cycles(5);
            g.write32(link, next);
        } else {
            link = member + kTeamNext;
            member = g.read32(link);
            g.cycles(4);
            if (member == team) {
                g.cycles(1);
            } else {
                for (;;) {
                    link = member + kTeamNext;
                    member = g.read32(link);
                    g.cycles(7);
                    if (member == team) break;
                    co_await g.loop(0x0028A7E0u);
                }
                g.cycles(2);
            }
            g.write32(link, g.read32(team + kTeamNext));
            g.cycles(1);
        }
    }
    g.write32(team + kTeamNext, 0u);
    g.cycles(4);
    g.write32(team + kTeamOwnerList, 0u);
    co_await g.invoke(fn::list_clear_and_delete_array_00338220, 0x0028A85Cu, team + kTeamUpdateList);
    g.cycles(8);
    co_return c.r[v0].d[0];
}

// ---- Frenar y soltar los controles ----

// Los cuatro permisos de un control. En 1, ese control no acepta: las ordenes (control_bloqueado), la guardia, el aura y el impulso.
void lock_control(Guest &g, std::uint32_t control) {
    g.write8(control + control_peleador::control_bloqueado, 1u);
    g.write8(control + control_peleador::guardia_bloqueada, 1u);
    g.write8(control + control_peleador::aura_bloqueada, 1u);
    g.write8(control + control_peleador::impulso_bloqueado, 1u);
}
void unlock_control(Guest &g, std::uint32_t control) {
    g.write8(control + control_peleador::impulso_bloqueado, 0u);
    g.write8(control + control_peleador::aura_bloqueada, 0u);
    g.write8(control + control_peleador::guardia_bloqueada, 0u);
    g.write8(control + control_peleador::control_bloqueado, 0u);
}

// fighters_set_control_bytes_or_mark_2235_002807B0(a0 = combate): nadie puede moverse. En una pelea sin entrada (combate::sin_entrada) frena el control de cada
// luchador; en las demas alcanza con prender combate::control_bloqueado, que miran todos. La deshace fighters_clear_control_bytes_65_to_68_002806F0.
// MOD-HOOK: que se puede hacer mientras los controles estan frenados (por ejemplo, cubrirse): las cuatro lineas de lock_control, solo en peleas sin entrada.
Task fighters_set_control_bytes_or_mark_2235_002807B0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t combat = u32(g.arg(0));
    const bool each_fighter = g.read8(combat + combate::sin_entrada) != 0u;
    g.cycles(9);
    if (each_fighter) {
        g.write8(combat + combate::control_bloqueado, 0u);
        g.cycles(2);
        for (std::uint32_t team = 0;;) {
            const std::uint32_t team_address = combat + combate::equipos + team * clean::kTeamBytes;
            g.cycles(7);
            for (std::uint32_t slot = 0;;) {
                g.cycles(3);
                const std::uint32_t fighter = u32(co_await g.invoke(fn::team_get_fighter_0028A510, 0x00280804u, team_address, slot));
                g.cycles(2);
                if (fighter != 0u) {
                    const std::uint32_t control = g.read32(fighter + luchador::control);
                    g.cycles(3);
                    if (control != 0u) {
                        lock_control(g, control);
                        g.cycles(6);
                    }
                }
                g.cycles(5);
                if (++slot == kTeamSlots) break;
                co_await g.loop(0x002807F8u);
            }
            g.cycles(5);
            if (++team == kTeams) break;
            co_await g.loop(0x002807DCu);
        }
        clean::leave_in_v1(c, 0u);
    } else {
        g.write8(combat + combate::control_bloqueado, 1u);
        clean::leave_in_v1(c, 1u);
        g.cycles(3);
        co_await g.loop(0x00280858u);
    }
    g.cycles(8);
    co_return c.r[v0].d[0];
}

// fighters_clear_control_bytes_65_to_68_002806F0(a0 = combate): todos pueden moverse otra vez: apaga combate::control_bloqueado y suelta el control de cada luchador.
// MOD-HOOK: cuando se vuelve a aceptar el mando lo deciden quienes la llaman: los estados de la partida (combat_round_tasks.cpp) y los guiones de historia (story_map_auto.inc).
Task fighters_clear_control_bytes_65_to_68_002806F0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t combat = u32(g.arg(0));
    g.write8(combat + combate::control_bloqueado, 0u);
    g.cycles(9);
    for (std::uint32_t team = 0;;) {
        const std::uint32_t team_address = combat + combate::equipos + team * clean::kTeamBytes;
        g.cycles(7);
        for (std::uint32_t slot = 0;;) {
            g.cycles(3);
            const std::uint32_t fighter = u32(co_await g.invoke(fn::team_get_fighter_0028A510, 0x0028073Cu, team_address, slot));
            g.cycles(2);
            if (fighter != 0u) {
                const std::uint32_t control = g.read32(fighter + luchador::control);
                g.cycles(3);
                if (control != 0u) {
                    unlock_control(g, control);
                    g.cycles(4);
                }
            }
            g.cycles(5);
            if (++slot == kTeamSlots) break;
            co_await g.loop(0x00280730u);
        }
        g.cycles(5);
        if (++team == kTeams) break;
        co_await g.loop(0x00280714u);
    }
    clean::leave_in_v1(c, 0u);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// ---- Un cambio en todos los luchadores ----

// fighters_setup_status_all_slots_0027FD70(a0 = combate): deja a los luchadores de los dos equipos listos para otra ronda: sin nada pedido por un guion y con vida, cosmo,
// medidor y efectos de nuevo (fighter_set_starting_status_002A7C20).
// MOD-HOOK: con que vida, cosmo o medidor empieza cada ronda: cambiarlo despues de la llamada, luchador por luchador.
Task fighters_setup_status_all_slots_0027FD70(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t combat = u32(g.arg(0));
    g.cycles(8);
    for (std::uint32_t team = 0;;) {
        const std::uint32_t team_address = combat + combate::equipos + team * clean::kTeamBytes;
        g.cycles(8);
        for (std::uint32_t slot = 0;;) {
            g.cycles(3);
            const std::uint64_t fighter = co_await g.invoke(fn::team_get_fighter_0028A510, 0x0027FDBCu, team_address, slot);
            g.cycles(3);
            if (fighter != 0u) {
                g.cycles(2);
                g.write16(fighter + luchador::banderas_guion, 0u);
                co_await g.invoke(fn::fighter_set_starting_status_002A7C20, 0x0027FDD0u, fighter);
            }
            g.cycles(5);
            if (++slot == kTeamSlots) break;
            co_await g.loop(0x0027FDB0u);
        }
        g.cycles(5);
        if (++team == kTeams) break;
        co_await g.loop(0x0027FD90u);
    }
    clean::leave_in_v1(c, 0u);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// fighters_enter_vanish_and_reset_status_0027FCF0(a0 = combate): hace desaparecer a todo el segundo equipo (accion 0xB00) y lo deja sin vida ni tiempo para resucitar.
// El primero no se toca.
// MOD-HOOK: terminar una pelea sacando al rival: es esta, llamada desde la partida (combat_round_tasks.cpp).
Task fighters_enter_vanish_and_reset_status_0027FCF0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t second_team = u32(g.arg(0)) + combate::equipo_segundo;
    g.cycles(7);
    for (std::uint32_t slot = 0;;) {
        g.cycles(3);
        const std::uint64_t fighter = co_await g.invoke(fn::team_get_fighter_0028A510, 0x0027FD18u, second_team, slot);
        g.cycles(3);
        if (fighter != 0u) {
            g.cycles(3);
            g.write16(fighter + luchador::banderas_guion, 0u);
            co_await g.invoke(fn::fighter_enter_vanish_0B00_00293E80, 0x0027FD30u, fighter);
            g.cycles(2);
            co_await g.invoke(fn::fighter_status_drop_life_to_zero_002B47A0, 0x0027FD38u, u32(fighter) + luchador::estado);
        }
        g.cycles(5);
        if (++slot == kTeamSlots) break;
        co_await g.loop(0x0027FD0Cu);
    }
    clean::leave_in_v1(c, 0u);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// ---- El velo del medidor lleno ----

// combat_trigger_if_gauge_full_0027DE90(a0 = combate): en una pelea sin entrada, si algun luchador tiene el medidor lleno, cubre la pantalla con un velo a medio tapar.
// MOD-HOOK: cuanto tapa el velo: dato::opacidad_velo_medidor_lleno (0,5). Para que no aparezca, no llamarla (combat_round_tasks.cpp).
Task combat_trigger_if_gauge_full_0027DE90(Guest &g) {
    constexpr std::uint32_t kVeil = 132u;                                // del combate: el sprite que tapa la pantalla
    constexpr std::uint32_t kVeilNode = 0u, kVeilSprite = 8u;            // del velo
    constexpr std::uint32_t kNodeObject = 256u, kNodeObjectTable = 16u, kShowMethod = 28u;
    constexpr std::uint32_t kSpriteColor = 192u, kSpriteTable = 8u, kRefreshMethod = 36u;
    Cpu &c = *g.c;
    const std::uint32_t combat = u32(g.arg(0));
    const bool no_entrance = g.read8(combat + combate::sin_entrada) != 0u;
    clean::leave_in_v1(c, 0u);
    g.cycles(9);
    if (no_entrance) {
        const bool fighting = g.read16(combat + combate::fase) == fase_combate::pelea;
        clean::leave_in_v1(c, 1u);
        g.cycles(4);
        if (fighting) {
            g.cycles(1);
            for (std::uint32_t team = 0;;) {
                const std::uint32_t team_address = combat + combate::equipos + team * clean::kTeamBytes;
                g.cycles(8);
                for (std::uint32_t slot = 0;;) {
                    g.cycles(3);
                    const std::uint32_t fighter = u32(co_await g.invoke(fn::team_get_fighter_0028A510, 0x0027DEF4u, team_address, slot));
                    g.cycles(2);
                    if (fighter != 0u) {
                        g.cycles(2);
                        const std::uint64_t full = co_await g.invoke(fn::fighter_status_gauge_is_full_002B3D40, 0x0027DF04u, fighter + luchador::estado);
                        g.cycles(2);
                        if (full != 0u) {
                            const std::uint32_t shown = g.read32(g.read32(g.read32(combat + kVeil) + kVeilNode) + kNodeObject);
                            g.cycles(7);
                            co_await g.invoke(g.read32(g.read32(shown + kNodeObjectTable) + kShowMethod), 0x0027DF28u, shown, 0);
                            const std::uint32_t veil = g.read32(combat + kVeil);
                            g.cycles(6);
                            co_await g.invoke(fn::set_float_at_12_0015F010, 0x0027DF40u, g.read32(veil + kVeilSprite) + kSpriteColor,
                                              g.read_float(dato::opacidad_velo_medidor_lleno));
                            const std::uint32_t sprite = g.read32(veil + kVeilSprite);
                            g.cycles(5);
                            co_await g.invoke(g.read32(g.read32(sprite + kSpriteTable) + kRefreshMethod), 0x0027DF54u, sprite);
                            g.cycles(3);
                            co_await g.invoke(fn::sprite_fade_set_inset_screen_rect_0015A280, 0x0027DF60u, g.read32(combat + kVeil),
                                              c.r[gp].w[0] - gp_::margen_velo_medidor_lleno);
                            g.cycles(8);
                            co_return c.r[v0].d[0];
                        }
                    }
                    g.cycles(5);
                    if (++slot == kTeamSlots) break;
                    co_await g.loop(0x0027DEE8u);
                }
                g.cycles(5);
                if (++team == kTeams) break;
                co_await g.loop(0x0027DEC8u);
            }
            clean::leave_in_v1(c, 0u);
        }
    }
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// ---- Avisarle algo a todo el equipo ----

// Llama al metodo `Method` de cada luchador del equipo (a0 = equipo) con lo que vino en a1. El original recorre siempre los 16 lugares.
template <std::uint32_t Method, std::uint32_t Back, std::uint32_t Again>
Task team_tell_fighters(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t team = u32(g.arg(0));
    const std::uint64_t argument = g.arg(1);

    g.cycles(8);
    for (std::uint32_t slot = 0u;;) {
        const std::uint32_t fighter = g.read32(team + kTeamFighters + 4u * slot);
        g.cycles(6);
        if (fighter != 0u) {
            g.cycles(4);
            co_await g.invoke(g.read32(g.read32(fighter + luchador::tabla_virtual) + Method), Back, fighter, argument);
        }
        g.cycles(5);
        if (++slot == kTeamSlots) break;
        co_await g.loop(Again);
    }
    clean::leave_in_v1(c, 0u);
    g.cycles(6);
    co_return c.r[v0].d[0];
}
// Metodo 40 (fighter_load_table_notify_subobject_001FA0C0): carga lo que el modelo del luchador necesita. Metodo 44 (fighter_reset_notify_child_3392_001FA070): lo suelta.
constexpr auto team_load_models_0028A430 = team_tell_fighters<40u, 0x0028A478u, 0x0028A450u>;
constexpr auto team_reset_models_0028A3A0 = team_tell_fighters<44u, 0x0028A3E8u, 0x0028A3C0u>;

// Lo mismo, sin nada en a1, para lo que se hace en cada cuadro. Con `Deliver` (un punto de retorno del original), ademas, al terminar reparte los mensajes del equipo.
template <std::uint32_t Method, std::uint32_t Back, std::uint32_t Again, std::uint32_t Deliver = 0u>
Task team_step_fighters(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t team = u32(self);

    g.cycles(6);
    for (std::uint32_t slot = 0u;;) {
        const std::uint32_t fighter = g.read32(team + kTeamFighters + 4u * slot);
        g.cycles(6);
        if (fighter != 0u) {
            if constexpr (Method == clean::FighterMethod::kForgetRival) {
                g.cycles(2);
                co_await g.invoke(fn::fighter_clear_rival_and_codes_002B0A90, Back, fighter);
            } else {
                g.cycles(4);
                co_await g.invoke(g.read32(g.read32(fighter + luchador::tabla_virtual) + Method), Back, fighter);
            }
        }
        g.cycles(5);
        if (++slot == kTeamSlots) break;
        co_await g.loop(Again);
    }
    if constexpr (Deliver != 0u) {
        g.cycles(2);
        co_await g.invoke(fn::team_deliver_due_messages_0028A0B0, Deliver, self);
    } else {
        clean::leave_in_v1(c, 0u);
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}
// Que cada uno se olvide de a quien apunta y de los golpes pedidos. Las otras cuatro son el cuadro de un luchador, en este orden: anota donde esta, se actualiza, mira si acerto un
// golpe y se mueve. Los mensajes se reparten despues de que se actualizaron todos.
constexpr auto team_forget_rivals_00289DC0 = team_step_fighters<clean::FighterMethod::kForgetRival, 0x00289DF8u, 0x00289DD8u>;
constexpr auto team_note_positions_0028A280 = team_step_fighters<clean::FighterMethod::kNotePlace, 0x0028A2C0u, 0x0028A298u>;
constexpr auto team_update_and_deliver_messages_0028A1A0 = team_step_fighters<clean::FighterMethod::kUpdate, 0x0028A1E0u, 0x0028A1B8u, 0x0028A1FCu>;
constexpr auto team_check_close_attacks_0028A120 = team_step_fighters<clean::FighterMethod::kCloseAttack, 0x0028A160u, 0x0028A138u>;
constexpr auto team_update_motion_00289E20 = team_step_fighters<clean::FighterMethod::kUpdateMotion, 0x00289E60u, 0x00289E38u>;

// ---- Preguntarle algo a todo el equipo ----

// Cuantos de los que estan en juego contestan que si al metodo `Method` (a0 = equipo).
template <std::uint32_t Method, std::uint32_t BackPlaying, std::uint32_t Back, std::uint32_t Again>
Task team_count_fighters(Guest &g) {
    const std::uint32_t team = u32(g.arg(0));
    std::uint32_t count = 0u;

    g.cycles(8);
    for (std::uint32_t slot = 0u;;) {
        const std::uint32_t member = g.read32(team + kTeamFighters + 4u * slot);
        std::uint64_t fighter = 0u;
        g.cycles(member != 0u ? 8 : 7);
        if (member != 0u) {
            fighter = co_await g.invoke(fn::return_self_if_field_84_zero_002B0C30, BackPlaying, member);
            g.cycles(2);
        }
        g.cycles(2);
        if (fighter != 0u) {
            const std::uint32_t ask = g.read32(g.read32(fighter + luchador::tabla_virtual) + Method);
            g.cycles(4);
            const std::uint64_t yes = co_await g.invoke(ask, Back, fighter);
            g.cycles(2);
            if (yes != 0u) {
                ++count;
                g.cycles(2);
            }
        }
        g.cycles(5);
        if (++slot == kTeamSlots) break;
        co_await g.loop(Again);
    }
    g.cycles(7);
    co_return count;
}
// Los que estan vivos, y los que ademas de esos acaban de caer (fighter_dead_time_below_limit): con estos se decide si el equipo perdio.
constexpr auto team_count_alive_00289C50 = team_count_fighters<clean::FighterMethod::kIsAlive, 0x00289C90u, 0x00289CB4u, 0x00289C70u>;
constexpr auto team_count_able_to_fight_00289D00 = team_count_fighters<clean::FighterMethod::kCanFight, 0x00289D40u, 0x00289D64u, 0x00289D20u>;

// team_are_all_slots_ready_0028A300(a0 = equipo): 1 si ya se cargo lo que pidio team_load_models_0028A430 para todos. Es el metodo +20 de dato::tv_equipo_en_56.
Task team_are_all_slots_ready_0028A300(Guest &g) {
    const std::uint32_t team = u32(g.arg(0));
    bool ready = true;

    g.cycles(8);
    for (std::uint32_t slot = 0u;;) {
        const std::uint32_t fighter = g.read32(team + kTeamFighters + 4u * slot);
        g.cycles(6);
        if (fighter != 0u) {
            g.cycles(4);
            const std::uint64_t answer = co_await g.invoke(g.read32(g.read32(fighter + luchador::tabla_virtual) + clean::FighterMethod::kIsReady), 0x0028A348u, fighter);
            g.cycles(3);
            if ((answer & 0xFFu) == 0u) {
                ready = false;
                g.cycles(1);
            }
        }
        g.cycles(5);
        if (++slot == kTeamSlots) break;
        co_await g.loop(0x0028A320u);
    }
    g.cycles(7);
    co_return ready ? 1u : 0u;
}

// ---- Los mensajes de un luchador a otro del equipo ----
//
// Cada luchador lleva dos listas de mensajes (registro_pendiente): los que recibio (luchador::par_de_arreglos_a) y los que mando (par_de_arreglos_b). El equipo saca de las de salida los
// que ya vencieron, en orden, y los pasa a la de entrada de su destinatario.

// Copia registro_pendiente::datos como el original: de a dos bytes, y el juego puede cortar entre uno y otro par.
struct MessageData {
    static constexpr std::uint32_t kPairs = 8u;
    static void copy_pair(Guest &g, std::uint32_t from, std::uint32_t to, std::uint32_t pair) {
        const std::uint32_t source = from + clean::registro_pendiente::datos + 2u * pair, target = to + clean::registro_pendiente::datos + 2u * pair;
        const std::uint32_t first = g.read8(source), second = g.read8(source + 1u);
        g.write8(target, first);
        g.write8(target + 1u, second);
        g.cycles(8);
    }
};

// message_lists_pop_due_00338040(a0 = donde, a1 = lista de listas, f12 = ahora): el primer mensaje vencido de la primera lista que tenga uno. Si no hay ninguno, un
// registro libre, con `datos` como estaba.
Task message_lists_pop_due_00338040(Guest &g) {
    using namespace clean::registro_pendiente;
    constexpr std::uint32_t kMessage = 80u;  // en la pila
    Cpu &c = *g.c;
    const std::uint32_t out = u32(g.arg(0)), lists = u32(g.arg(1)), message = reg(c, sp) + kMessage;
    const Float now{c.f[12]};
    bool found = false;

    const bool any = g.read16(lists + clean::lista_fija::cuantos) != 0u;
    g.cycles(13);
    if (any) {
        for (std::uint32_t index = 0u;;) {
            const std::uint32_t list = g.read32(g.read32(lists + clean::lista_fija::lugares) + 4u * index);
            g.cycles(7);
            if (list != 0u) {
                g.cycles(3);
                co_await g.invoke(fn::record_list_pop_earliest_due_entry_003385A0, 0x0033809Cu, message, list, now);
                g.cycles(4);
                found = g.read16(message + clase) != libre;
                if (found) break;
            }
            index = (index + 1u) & 0xFFFFu;
            g.cycles(6);
            if (index >= g.read16(lists + clean::lista_fija::cuantos)) break;
            co_await g.loop(0x00338074u);
        }
    }
    if (found) {
        for (const std::uint32_t field : {clase, segundo, lugar}) g.write16(out + field, g.read16(message + field));
        g.cycles(8);
        for (std::uint32_t pair = 0u;;) {
            MessageData::copy_pair(g, message, out, pair);
            if (++pair == MessageData::kPairs) break;
            co_await g.loop(0x003380CCu);
        }
        clean::leave_in_v1(c, u64(i8(g.read8(message + datos + 2u * MessageData::kPairs - 1u))));
        for (const std::uint32_t field : {decimal, vence, enviado}) g.write32(out + field, g.read32(message + field));
        clean::leave_in_f0(c, g.read_float(message + enviado));
        g.cycles(7);
    } else {
        g.write16(out + clase, libre);
        g.write16(out + segundo, segundo_libre);
        g.write16(out + lugar, libre);
        for (const std::uint32_t field : {decimal, vence, enviado}) g.write32(out + field, 0u);
        clean::leave_in_v1(c, word(0xFFFFFFFEu));
        g.cycles(8);
    }
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// team_give_message_to_fighter_00289EA0(a0 = equipo, a1 = registro_pendiente): se lo da al luchador que esta en registro_pendiente::lugar, con la hora de ahora en `enviado`. Si
// ahi no hay nadie, se pierde. El original tiene ademas como mandarselo a todos (lugar -1) o a nadie (-2), pero compara un numero sin signo de 16 bits con esos dos y no se
// cumple nunca: con 65535 leeria un puntero de afuera del equipo.
// MOD-HOOK: para que un mensaje con lugar 65535 llegue a todo el equipo, que es lo que el original queria hacer, repetir lo de abajo en los 16 lugares.
Task team_give_message_to_fighter_00289EA0(Guest &g) {
    using namespace clean::registro_pendiente;
    constexpr std::uint32_t kCopy = 160u;  // en la pila
    Cpu &c = *g.c;
    const std::uint32_t team = u32(g.arg(0)), copy = reg(c, sp) + kCopy;
    const std::uint64_t message = g.arg(1);

    g.cycles(15);
    co_await g.invoke(fn::team_entry_get_halfword_at_4_00338850, 0x00289EDCu, message);  // lo pide cuatro veces: por cada comparacion y para usarlo
    g.cycles(11);
    co_await g.invoke(fn::team_entry_get_halfword_at_4_00338850, 0x00289FD4u, message);
    g.cycles(2);
    co_await g.invoke(fn::team_entry_get_halfword_at_4_00338850, 0x00289FDCu, message);
    g.cycles(2);
    const std::uint32_t slot = u32(co_await g.invoke(fn::team_entry_get_halfword_at_4_00338850, 0x00289FE4u, message)) & 0xFFFFu;
    const std::uint32_t fighter = g.read32(team + kTeamFighters + 4u * slot);
    clean::leave_in_v1(c, word(team + 4u * slot));
    g.cycles(6);
    if (fighter != 0u) {
        const std::uint32_t kind = g.read16(message + clase), second = g.read16(message + segundo), place = g.read16(message + lugar);
        g.write16(copy + clase, kind);
        g.write16(copy + segundo, second);
        g.write16(copy + lugar, place);
        g.cycles(9);
        for (std::uint32_t pair = 0u;;) {
            MessageData::copy_pair(g, u32(message), copy, pair);
            if (++pair == MessageData::kPairs) break;
            co_await g.loop(0x0028A020u);
        }
        for (const std::uint32_t field : {decimal, vence, enviado}) g.write32(copy + field, g.read32(message + field));
        g.cycles(10);
        co_await g.invoke(fn::team_entry_set_float_at_32_00338840, 0x0028A068u, copy, g.read_float(clean::current_combat(c) + clean::kPhaseClock));
        g.cycles(3);
        co_await g.invoke(fn::record_list_add_to_free_slot_00338740, 0x0028A074u, fighter + luchador::par_de_arreglos_a, copy);
    }
    g.cycles(12);
    co_return c.r[v0].d[0];
}

// team_deliver_due_messages_0028A0B0(a0 = equipo): reparte todos los mensajes que ya vencieron. Es lo ultimo de team_step_fighters con clean::FighterMethod::kUpdate.
Task team_deliver_due_messages_0028A0B0(Guest &g) {
    constexpr std::uint32_t kMessage = 48u;  // en la pila
    Cpu &c = *g.c;
    const std::uint64_t team = g.arg(0);
    const std::uint32_t message = reg(c, sp) + kMessage;
    const Float now = g.read_float(clean::current_combat(c) + clean::kPhaseClock);

    g.cycles(8);
    for (;;) {
        g.cycles(3);
        co_await g.invoke(fn::message_lists_pop_due_00338040, 0x0028A0DCu, message, u32(team) + kTeamUpdateList, now);
        g.cycles(5);
        if (g.read16(message + clean::registro_pendiente::clase) == clean::registro_pendiente::libre) break;
        g.cycles(3);
        co_await g.invoke(fn::team_give_message_to_fighter_00289EA0, 0x0028A0FCu, team, message);
        g.cycles(2);
        co_await g.loop(0x0028A0D0u);
    }
    clean::leave_in_v1(c, 0u);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// ---- Las listas de lugares fijos: pedirlas y devolverlas ----

// slot_list_allocate_00338250(a0 = lista_fija, a1 = cuantos lugares): le reserva los lugares, vacios; cada uno, un puntero.
Task slot_list_allocate_00338250(Guest &g) {
    using namespace clean::lista_fija;
    Cpu &c = *g.c;
    const std::uint32_t list = u32(g.arg(0));

    g.write16(list + cuantos, u32(g.arg(1)));
    g.cycles(8);
    const std::uint32_t block = u32(co_await g.invoke(fn::operator_new_array_00100480, 0x00338270u, 4u * g.read16(list + cuantos)));
    g.write32(list + lugares, block);
    g.cycles(4);
    if (block != 0u) {
        const bool any = g.read16(list + cuantos) != 0u;
        g.cycles(4);
        if (any) {
            for (std::uint32_t index = 0u;;) {
                g.write32(g.read32(list + lugares) + 4u * index, 0u);
                index = (index + 1u) & 0xFFFFu;
                g.cycles(11);
                if (index >= g.read16(list + cuantos)) break;
                co_await g.loop(0x00338290u);
            }
            g.cycles(1);
        }
    }
    clean::leave_in_v1(c, 0u);
    g.write16(list + ocupados, 0u);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// Las dos listas de mensajes de un luchador van seguidas, desde luchador::par_de_arreglos_a; entre una y otra, kPairStep.
constexpr std::uint32_t kPairStep = luchador::par_de_arreglos_b - luchador::par_de_arreglos_a;

// fighter_allocate_message_lists_00338360(a0 = las dos listas, a1 = cuantos mensajes entran en cada una): les reserva los lugares, libres.
// MOD-HOOK: cuantos mensajes puede tener pendientes un luchador: a1, que lo pone fighter_subobject_construct_with_matrix_002B0C50.
Task fighter_allocate_message_lists_00338360(Guest &g) {
    using namespace clean::registro_pendiente;
    using namespace clean::lista_fija;
    constexpr std::uint32_t kArrayHeader = 16u;  // lo que construct_new_array_001022A0 guarda delante del primero
    constexpr std::uint32_t kConstructMessage = 0x00338860u;  // record_init_ffff_00338860: un mensaje libre
    // Los puntos de retorno del original, y lo que cuesta en cada una empezar y terminar.
    struct List {
        std::uint32_t at, back_memory, back_construct, back_store, back_free;
        int enter, leave_filled, leave;
    };
    static constexpr List kLists[] = {{0u, 0x003383A8u, 0x00338500u, 0x003383B0u, 0x003383E4u, 18, 1, 0}, {kPairStep, 0x00338454u, 0x00338528u, 0x0033845Cu, 0x00338490u, 9, 0, 11}};
    Cpu &c = *g.c;
    const std::uint32_t pair = u32(g.arg(0)), asked = u32(g.arg(1));

    for (const List &row : kLists) {
        const std::uint32_t list = pair + row.at;
        g.write16(list + cuantos, asked);
        const std::uint32_t size = g.read16(list + cuantos);
        g.cycles(row.enter);
        std::uint64_t block = co_await g.invoke(fn::operator_new_array_00100480, row.back_memory, bytes * size + kArrayHeader);
        g.cycles(2);
        if (block != 0u) {
            g.cycles(8);
            block = co_await g.invoke(fn::construct_new_array_001022A0, row.back_construct, block, kConstructMessage, 0, bytes, size);
            g.cycles(2);
            co_await g.loop(row.back_store);
        }
        g.write32(list + lugares, u32(block));
        g.cycles(4);
        if (u32(block) != 0u) {
            const bool any = g.read16(list + cuantos) != 0u;
            g.cycles(4);
            if (any) {
                g.cycles(5);
                for (std::uint32_t index = 0u;;) {
                    const std::uint32_t message = g.read32(list + lugares) + bytes * index;
                    g.write16(message + clase, libre);
                    g.write16(message + segundo, segundo_libre);
                    g.write16(message + lugar, libre);
                    for (const std::uint32_t field : {decimal, vence, enviado}) g.write32(message + field, 0u);
                    index = (index + 1u) & 0xFFFFu;
                    g.cycles(18);
                    if (index >= g.read16(list + cuantos)) break;
                    co_await g.loop(row.back_free);
                }
                g.cycles(row.leave_filled);
            }
        }
        g.write16(list + ocupados, 0u);
        g.cycles(row.leave);
    }
    clean::leave_in_v1(c, 0u);
    co_return c.r[v0].d[0];
}

// fighter_free_message_lists_00338300(a0 = las dos listas): devuelve sus lugares. Los mensajes que tuvieran se pierden.
Task fighter_free_message_lists_00338300(Guest &g) {
    using namespace clean::lista_fija;
    constexpr std::uint32_t kArrayHeader = 16u;
    struct List {
        std::uint32_t at, back;
        int enter;
    };
    static constexpr List kLists[] = {{0u, 0x00338324u, 7}, {kPairStep, 0x00338340u, 5}};
    Cpu &c = *g.c;
    const std::uint32_t pair = u32(g.arg(0));

    for (const List &row : kLists) {
        const std::uint32_t list = pair + row.at;
        g.write16(list + cuantos, 0u);
        const std::uint32_t block = g.read32(list + lugares);
        clean::leave_in_v1(c, word(block));
        g.cycles(row.enter);
        if (block != 0u) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_array_00100380, row.back, block - kArrayHeader);
        }
        g.write32(list + lugares, 0u);
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// ---- Salir de la pelea ----

// fighter_leave_fight_002A7720(a0 = luchador): deja la pelea: suelta los efectos que tenia reservados y sale de su equipo. No lo destruye. Es lo contrario de fighter_enter_fight_002A77B0.
Task fighter_leave_fight_002A7720(Guest &g) {
    constexpr std::uint32_t kNobody = 0xFFFFFFFFu;
    Cpu &c = *g.c;
    const std::uint64_t fighter = g.arg(0);
    const std::uint32_t model = u32(fighter) + luchador::modelo;
    const auto effects = [&] { return clean::current_combat(c) + combate::camara_pelea + camara_pelea::tabla_efectos; };

    g.write32(fighter + clean::kSoundOwner, kNobody);
    g.cycles(10);
    co_await g.invoke(fn::effect_entries_release_ten_from_table_0028CE70, 0x002A7748u, model, effects());
    g.cycles(4);
    const std::uint32_t group = clean::character_group(c, g.read16(fighter + luchador::id_personaje));
    if (group == 0u) co_await g.loop(0x002A7770u);
    g.cycles(3);
    if (group == 0u) {
        g.cycles(4);
        co_await g.invoke(fn::fighter_effect_slot_empty_hook_0028CE60, 0x002A778Cu, model, effects());
    }
    g.cycles(2);
    co_await g.invoke(fn::fighter_leave_team_002B0AB0, 0x002A7794u, fighter);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// ---- Lo que el combate les hace a sus dos equipos ----

// teams_forget_rivals_002802C0(a0 = combate): los luchadores de los dos equipos quedan sin rival (team_forget_rivals_00289DC0, equipo por equipo). Se los vuelve a dar
// teams_give_missing_rivals_00280320.
Task teams_forget_rivals_002802C0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t combat = u32(g.arg(0));
    g.cycles(6);
    for (std::uint32_t team = 0;;) {
        g.cycles(7);
        co_await g.invoke(fn::team_forget_rivals_00289DC0, 0x002802F4u, combat + combate::equipos + team * clean::kTeamBytes);
        g.cycles(5);
        if (++team == kTeams) break;
        co_await g.loop(0x002802D8u);
    }
    clean::leave_in_v1(c, 0u);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// teams_give_missing_rivals_00280320(a0 = combate): en una pelea sin entrada (combate::sin_entrada), le da un rival a cada luchador que no lo tenga: el que esta peleando en el equipo
// contrario. Si el otro equipo no tiene a nadie peleando, no hace nada. En la carrera entre casas tampoco.
// MOD-HOOK: a quien mira cada luchador en una pelea de varios: el rival que recibe fighter_set_rival_002B0A80.
Task teams_give_missing_rivals_00280320(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t combat = u32(g.arg(0));
    const bool plain_fight = g.read8(combat + combate::sin_entrada) != 0u;
    g.cycles(10);
    if (plain_fight) {
        g.cycles(1);
        for (std::uint32_t team = 0;;) {
            const std::uint32_t team_address = combat + combate::equipos + team * clean::kTeamBytes;
            g.cycles(8);
            const std::uint32_t opposite = u32(co_await g.invoke(fn::combat_get_opposite_team_0028A690, 0x0028036Cu, team_address));
            const std::int32_t active = i16(g.read16(opposite + kTeamActiveSlot));
            const std::uint32_t rival = active == -1 ? 0u : g.read32(opposite + kTeamFighters + 4u * u32(active));
            g.cycles(active == -1 ? 8 : 9);
            if (rival != 0u) {
                g.cycles(1);
                for (std::uint32_t slot = 0;;) {
                    g.cycles(3);
                    const std::uint64_t fighter = co_await g.invoke(fn::team_get_fighter_raw_0028A550, 0x002803A8u, team_address, slot);
                    g.cycles(3);
                    if (fighter != 0u) {
                        const bool alone = g.read32(fighter + luchador::rival) == 0u;
                        g.cycles(3);
                        if (alone) {
                            g.cycles(2);
                            co_await g.invoke(fn::fighter_set_rival_002B0A80, 0x002803C8u, fighter, rival);
                        }
                    }
                    g.cycles(5);
                    if (++slot == kTeamSlots) break;
                    co_await g.loop(0x0028039Cu);
                }
                g.cycles(1);
            }
            g.cycles(5);
            if (++team == kTeams) break;
            co_await g.loop(0x0028034Cu);
        }
    }
    clean::leave_in_v1(c, 0u);
    g.cycles(8);
    co_return c.r[v0].d[0];
}

// teams_set_living_fighters_idle_00280890(a0 = combate): deja quietos y listos para pelear a los luchadores que siguen con vida (fighter_reset_idle_set_flags_0029E380).
Task teams_set_living_fighters_idle_00280890(Guest &g) {
    constexpr std::uint32_t kIsAlive = 96u;  // metodo del luchador
    Cpu &c = *g.c;
    const std::uint32_t combat = u32(g.arg(0));
    g.cycles(9);
    for (std::uint32_t team = 0;;) {
        const std::uint32_t team_address = combat + combate::equipos + team * clean::kTeamBytes;
        g.cycles(7);
        for (std::uint32_t slot = 0;;) {
            g.cycles(3);
            const std::uint64_t fighter = co_await g.invoke(fn::team_get_fighter_0028A510, 0x002808DCu, team_address, slot);
            g.cycles(3);
            if (fighter != 0u) {
                g.cycles(4);
                const std::uint64_t alive = co_await g.invoke(g.read32(g.read32(fighter + luchador::tabla_virtual) + kIsAlive), 0x002808F8u, fighter);
                g.cycles(2);
                if (alive != 0u) {
                    g.cycles(2);
                    co_await g.invoke(fn::fighter_reset_idle_set_flags_0029E380, 0x00280908u, fighter);
                }
            }
            g.cycles(5);
            if (++slot == kTeamSlots) break;
            co_await g.loop(0x002808D0u);
        }
        g.cycles(5);
        if (++team == kTeams) break;
        co_await g.loop(0x002808B4u);
    }
    clean::leave_in_v1(c, 0u);
    g.cycles(8);
    co_return c.r[v0].d[0];
}

// teams_set_time_scale_00280950(a0 = combate, f12 = escala): todos los luchadores pasan a moverse a esa velocidad (1 es la normal), y se olvida el cambio que tuvieran a medias.
// MOD-HOOK: camara lenta o rapida para los luchadores y no para el resto: es esta escala, que cada uno guarda en luchador::escala_tiempo.
Task teams_set_time_scale_00280950(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t combat = u32(g.arg(0));
    const Float scale{c.f[12]};
    g.cycles(10);
    for (std::uint32_t team = 0;;) {
        const std::uint32_t team_address = combat + combate::equipos + team * clean::kTeamBytes;
        g.cycles(8);
        for (std::uint32_t slot = 0;;) {
            g.cycles(3);
            const std::uint64_t fighter = co_await g.invoke(fn::team_get_fighter_raw_0028A550, 0x002809A4u, team_address, slot);
            g.cycles(2);
            if (fighter != 0u) {
                g.write32(fighter + luchador::duracion_escala_tiempo, 0u);
                g.write32(fighter + luchador::escala_tiempo_pedida, 0u);
                g.write8(fighter + luchador::escala_tiempo_aplicada, 0u);
                g.write_float(fighter + luchador::escala_tiempo, scale);
                g.cycles(5);
            }
            g.cycles(5);
            if (++slot == kTeamSlots) break;
            co_await g.loop(0x00280998u);
        }
        g.cycles(5);
        if (++team == kTeams) break;
        co_await g.loop(0x00280978u);
    }
    clean::leave_in_v1(c, 0u);
    g.cycles(8);
    co_return c.r[v0].d[0];
}

// fighters_clear_bba_attacker_00280FE0(a0 = combate): se olvida de quien conecto un Big Bang Attack: ningun luchador queda esperando que se abra su escena.
Task fighters_clear_bba_attacker_00280FE0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t combat = u32(g.arg(0));
    g.cycles(8);
    for (std::uint32_t team = 0;;) {
        const std::uint32_t team_address = combat + combate::equipos + team * clean::kTeamBytes;
        g.cycles(8);
        for (std::uint32_t slot = 0;;) {
            g.cycles(3);
            const std::uint64_t fighter = co_await g.invoke(fn::team_get_fighter_0028A510, 0x0028102Cu, team_address, slot);
            g.cycles(2);
            if (fighter != 0u) {
                g.write32(fighter + luchador::bba_atacante, 0u);
                g.cycles(1);
            }
            g.cycles(5);
            if (++slot == kTeamSlots) break;
            co_await g.loop(0x00281020u);
        }
        g.cycles(5);
        if (++team == kTeams) break;
        co_await g.loop(0x00281000u);
    }
    clean::leave_in_v1(c, 0u);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// battle_check_bba_hits_00281080(a0 = combate): si en este cuadro un Big Bang Attack o un agarre alcanzo a alguien, abre su escena. Cada luchador alcanzado sabe quien lo ataco
// (luchador::bba_atacante); vale si el atacante sigue en la accion de Big Bang Attack o en la de ataque (el agarre es su variante 5): gp_::escena_accion_primera y _segunda. Gana el primero, en orden de
// equipo y de lugar; a los demas los olvida. Con el juego detenido no mira nada, y nadie se olvida.
// MOD-HOOK: que un Big Bang Attack no abra su escena: no llamar a battle_start_bba_scene_0027F7B0. Que la abran tambien otras acciones: opens_scene.
// MOD-HOOK: que variante recibe y cuanto danio hace: luchador::bba_recibido y luchador::bba_danio del alcanzado, que se pasan ahi.
Task battle_check_bba_hits_00281080(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t combat = g.arg(0);
    const Float game_speed = g.read_float(dato::escala_tiempo_del_juego);
    const bool stopped = clean::equal(c, clean::kZero, game_speed);
    g.cycles(13);
    if (stopped) {
        clean::leave_in_v1(c, 0x00510000u);  // la mitad alta de la direccion de la escala
        c.f[0] = game_speed.bits;
        g.cycles(8);
        co_return c.r[v0].d[0];
    }
    const auto opens_scene = [&](std::uint32_t attacker) {
        const std::uint32_t action = g.read16(attacker + luchador::accion);
        g.cycles(4);
        if (action == g.read16(c.r[gp].w[0] - gp_::escena_accion_primera)) return true;
        const bool second = action == g.read16(c.r[gp].w[0] - gp_::escena_accion_segunda);
        g.cycles(second ? 4 : 3);
        return second;
    };

    bool opened = false;
    g.cycles(2);
    for (std::uint32_t team = 0;;) {
        const std::uint32_t team_address = u32(combat) + combate::equipos + team * clean::kTeamBytes;
        g.cycles(7);
        for (std::uint32_t slot = 0;;) {
            g.cycles(3);
            if (!opened) {
                g.cycles(3);
                const std::uint64_t reached = co_await g.invoke(fn::team_get_fighter_0028A510, 0x00281184u, team_address, slot);
                g.cycles(2);
                if (reached != 0u) {
                    const std::uint32_t attacker = g.read32(reached + luchador::bba_atacante);
                    g.cycles(3);
                    if (attacker != 0u && opens_scene(attacker)) {
                        g.cycles(5);
                        co_await g.invoke(fn::battle_start_bba_scene_0027F7B0, 0x002811CCu, combat, attacker, reached, g.read16(reached + luchador::bba_recibido),
                                          g.read_float(reached + luchador::bba_danio));
                        g.cycles(2);
                        opened = true;
                    }
                }
                co_await g.loop(0x002810E8u);
            } else {
                g.cycles(1);
            }
            g.cycles(5);
            if (++slot == kTeamSlots) break;
            co_await g.loop(0x002810D8u);
        }
        g.cycles(5);
        if (++team == kTeams) break;
        co_await g.loop(0x002810BCu);
    }

    // Lo mismo que fighters_clear_bba_attacker_00280FE0, escrito otra vez en el original.
    g.cycles(1);
    for (std::uint32_t team = 0;;) {
        const std::uint32_t team_address = u32(combat) + combate::equipos + team * clean::kTeamBytes;
        g.cycles(7);
        for (std::uint32_t slot = 0;;) {
            g.cycles(3);
            const std::uint64_t fighter = co_await g.invoke(fn::team_get_fighter_0028A510, 0x0028113Cu, team_address, slot);
            g.cycles(2);
            if (fighter != 0u) {
                g.write32(fighter + luchador::bba_atacante, 0u);
                g.cycles(1);
            }
            g.cycles(5);
            if (++slot == kTeamSlots) break;
            co_await g.loop(0x00281130u);
        }
        g.cycles(5);
        if (++team == kTeams) break;
        co_await g.loop(0x00281114u);
    }
    clean::leave_in_v1(c, 0u);
    g.cycles(10);
    co_return c.r[v0].d[0];
}

}  // namespace
