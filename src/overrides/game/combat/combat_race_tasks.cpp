// combat: el reparto de los rivales en la carrera entre casas: cuantos hay, cuales atacan y con que nivel, en C++ comun (etapa 4). Lo incluye overrides.cpp.
//
// En la carrera el jugador corre solo contra varios rivales de la maquina. En cada cuadro rival_director_update_00388C80 los cuenta, le da a cada uno su nivel segun lo cerca que esta
// (rival_director_assign_levels_00388DE0), hace esperar a los demas si uno ya esta atacando, vuelve transparentes a los que tapan al jugador y apunta la toma del guion.
// Lo que no puede ser corrutina esta en combat_round_clean.cpp (struct RivalDirector: que guarda el reparto).
// Como leer estas funciones: el comienzo de fighter_damage_tasks.cpp.
// Comprobacion: python tools/re/etapa4_check.py 388C80 388D00 389010 389670

namespace {

struct RaceRivals {
    static constexpr std::uint32_t kStanding = 2u, kHardest = 4u;                                // std::uint16_t: cuantos rivales hay en pie, y cuantos de la clase mas dificil
    static constexpr std::uint32_t kEntries = 16u, kEntryBytes = 48u, kSlots = 16u;              // un lugar por rival
    static constexpr std::uint32_t kControl = 0u, kAssigned = 36u;                               // de cada lugar: puntero a la maquina, y std::uint8_t: ya tiene nivel en este cuadro
    static constexpr std::uint32_t kTake = 784u;                                                 // toma_camara_pelea
    static constexpr std::uint32_t kCanFightMethod = 92u, kMachineMethod = 200u;                 // de la tabla del luchador, y de la del control: devuelve a la maquina, o 0

    static std::uint32_t team(Cpu &c) { return clean::current_combat(c) + combate::equipo_segundo; }
    static std::uint32_t can_fight(Guest &g, std::uint64_t fighter) { return g.read32(g.read32(u32(fighter) + luchador::tabla_virtual) + kCanFightMethod); }
    static std::uint32_t get_machine(Guest &g, std::uint32_t control) { return g.read32(g.read32(control + control_peleador::tabla_virtual) + kMachineMethod); }
};

// rival_director_update_00388C80(a0 = reparto, f12 = paso de tiempo): un cuadro del reparto. Solo mientras se pelea o se charla en la carrera; en las escenas no hace nada.
Task rival_director_update_00388C80(Guest &g) {
    struct Step {
        std::uint32_t target, back;
    };
    static constexpr Step kSteps[] = {{fn::rival_director_count_rivals_00389670, 0x00388CC4u},
                                      {fn::rival_director_assign_levels_00388DE0, 0x00388CCCu},
                                      {fn::rival_director_one_attacks_at_a_time_00388D00, 0x00388CD4u},
                                      {fn::rival_director_fade_rivals_in_view_00389410, 0x00388CDCu}};
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const Float step_time = clean::float_argument(c);

    const std::uint32_t phase = g.read16(clean::current_combat(c) + combate::fase);
    g.cycles(phase == fase_combate::pelea ? 10 : 13);
    if (phase != fase_combate::pelea && phase != fase_combate::charla_carrera) {
        clean::leave_in_v1(c, fase_combate::charla_carrera);
        g.cycles(6);
        co_return c.r[v0].d[0];
    }
    for (const Step &step : kSteps) {
        g.cycles(2);
        co_await g.invoke(step.target, step.back, self);
    }
    g.cycles(3);
    co_await g.invoke(fn::camera_fight_aim_at_team_fighter_00388AB0, 0x00388CE8u, u32(self) + RaceRivals::kTake, step_time);
    g.cycles(2);
    co_await g.loop(0x00388CB4u);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// rival_director_count_rivals_00389670(a0 = reparto): cuenta los rivales en pie que maneja la maquina, y cuantos de ellos son de la clase mas dificil.
Task rival_director_count_rivals_00389670(Guest &g) {
    constexpr std::uint32_t kHardestClass = 2u;  // de ai_classify_code_into_three_classes_0033F240
    Cpu &c = *g.c;
    const std::uint32_t self = u32(g.arg(0));
    const auto count_one = [&](std::uint32_t field) { g.write16(self + field, g.read16(self + field) + 1u); };

    g.write16(self + RaceRivals::kStanding, 0u);
    g.write16(self + RaceRivals::kHardest, 0u);
    const std::uint32_t team = RaceRivals::team(c);
    g.cycles(12);
    for (std::uint32_t slot = 0u;;) {
        g.cycles(3);
        const std::uint64_t fighter = co_await g.invoke(fn::team_get_fighter_0028A510, 0x003896ACu, team, slot);
        g.cycles(3);
        if (fighter != 0u) {
            g.cycles(4);
            const std::uint64_t can_fight = co_await g.invoke(RaceRivals::can_fight(g, fighter), 0x003896C8u, fighter);
            g.cycles(2);
            if (can_fight != 0u) {
                const std::uint32_t control = g.read32(u32(fighter) + luchador::control);
                g.cycles(3);
                if (control != 0u) {
                    g.cycles(4);
                    const std::uint64_t machine = co_await g.invoke(RaceRivals::get_machine(g, control), 0x003896ECu, control);
                    g.cycles(2);
                    if (machine != 0u) {
                        count_one(RaceRivals::kStanding);
                        g.cycles(5);
                        const std::uint64_t level_class =
                            co_await g.invoke(fn::ai_classify_code_into_three_classes_0033F240, 0x00389708u, g.read16(u32(machine) + ia_luchador::nivel));
                        g.cycles(4);
                        if ((level_class & 0xFFFFu) == kHardestClass) {
                            count_one(RaceRivals::kHardest);
                            g.cycles(4);
                        }
                    }
                }
            }
        }
        g.cycles(5);
        if (++slot >= RaceRivals::kSlots) break;
        co_await g.loop(0x003896A0u);
    }
    clean::leave_in_v1(c, 0u);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// rival_director_one_attacks_at_a_time_00388D00(): recorre a los rivales en orden; en cuanto encuentra a uno atacando, a todos los que siguen les manda esperar en este cuadro
// (control_peleador::control_bloqueado). El que esta antes en la lista tiene ventaja: si no ataca, no se entera.
// MOD-HOOK: cuantos rivales pueden atacar a la vez en la carrera: comparar `attacking` con ese numero en vez de con 0.
Task rival_director_one_attacks_at_a_time_00388D00(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t team = RaceRivals::team(c);
    std::uint32_t attacking = 0u;

    g.cycles(10);
    for (std::uint32_t slot = 0u;;) {
        g.cycles(3);
        const std::uint64_t found = co_await g.invoke(fn::team_get_fighter_0028A510, 0x00388D34u, team, slot);
        const std::uint32_t fighter = u32(found);
        g.cycles(3);
        if (found != 0u) {
            g.cycles(4);
            const std::uint64_t can_fight = co_await g.invoke(RaceRivals::can_fight(g, found), 0x00388D50u, found);
            g.cycles(2);
            if (can_fight != 0u) {
                const std::uint32_t control = g.read32(fighter + luchador::control);
                g.cycles(3);
                if (control != 0u) {
                    g.cycles(4);
                    const std::uint64_t machine = co_await g.invoke(RaceRivals::get_machine(g, control), 0x00388D74u, control);
                    g.cycles(2);
                    if (machine != 0u) {
                        g.cycles(3);
                        if (attacking > 0u) {
                            g.write8(u32(machine) + control_peleador::control_bloqueado, 1u);
                            g.cycles(2);
                        }
                    }
                }
                const bool attacks = g.read16(fighter + luchador::estado_accion) == g.read16(reg(c, gp) - gp_::estado_que_hace_esperar);
                g.cycles(4);
                if (attacks) {
                    ++attacking;
                    g.cycles(2);
                }
            }
        }
        g.cycles(5);
        if (++slot >= RaceRivals::kSlots) break;
        co_await g.loop(0x00388D28u);
    }
    clean::leave_in_v1(c, 0u);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// rival_director_start_free_entries_00389010(a0 = reparto, a1 = cuantos, 16 bits) -> v0: a cuantos les dio el nivel. Hasta esa cantidad de los que todavia no lo tienen pasan a pelear
// en serio: la fila de los que atacan, sin esperar y sin cubrirse. Los que tienen kFirstNumber en
// kNoLimit no gastan lugar (de esos atacan todos), pero se cuentan en v0.
// MOD-HOOK: con que nivel pelean los que atacan en la carrera: kAttackRow (fila de ai_choose_parameter_row_0033EF60).
Task rival_director_start_free_entries_00389010(Guest &g) {
    constexpr std::uint32_t kAttackRow = 2u;
    constexpr std::uint32_t kFirstNumber = 188u, kNoLimit = 2u;  // de la maquina: el primero de los tres numeros que eligen su nivel (fighter_set_machine_level_002A6660)
    Cpu &c = *g.c;
    const std::uint32_t self = u32(g.arg(0)), most = u32(g.arg(1)) & 0xFFFFu;
    std::uint32_t started = 0u, unlimited = 0u;

    g.cycles(14);
    for (std::uint32_t slot = 0u;;) {
        g.cycles(4);
        if (started < most) {
            const std::uint32_t entry = self + RaceRivals::kEntries + RaceRivals::kEntryBytes * slot;
            const auto machine = [&] { return g.read32(entry + RaceRivals::kControl); };
            const bool assigned = g.read8(entry + RaceRivals::kAssigned) != 0u;
            g.cycles(8);
            if (!assigned) {
                g.cycles(3);
                if (machine() != 0u) {
                    g.cycles(3);
                    co_await g.invoke(fn::ai_choose_parameter_row_0033EF60, 0x00389090u, machine(), kAttackRow);
                    g.write8(entry + RaceRivals::kAssigned, 1u);
                    g.write8(machine() + control_peleador::control_bloqueado, 0u);
                    g.write8(machine() + control_peleador::guardia_bloqueada, 1u);
                    const bool free_place = g.read16(machine() + kFirstNumber) == kNoLimit;
                    g.cycles(free_place ? 13 : 14);
                    ++(free_place ? unlimited : started);
                }
            }
        }
        g.cycles(5);
        if (++slot >= RaceRivals::kSlots) break;
        co_await g.loop(0x00389048u);
    }
    clean::leave_in_v1(c, started);
    g.cycles(14);
    co_return started + unlimited;
}

}  // namespace
