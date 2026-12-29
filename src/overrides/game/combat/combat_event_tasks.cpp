// combat: moverse por el guion de eventos de la carrera sin correrlo cuadro a cuadro, en C++ comun (etapa 4). Lo incluye overrides.cpp.
//
// Lo que hace cada instruccion esta en combat_event_clean.cpp (event_script_run_00332530), y lo que pasa al llegar a una, en hud_clock_update_for_fighter_00333520.
// Como leer estas funciones: el comienzo de fighter_damage_tasks.cpp.
// Comprobacion: python tools/re/etapa4_check.py 333740 333410 333340

namespace {

// Donde va un guion (guion_eventos_combate), para avanzarlo a mano.
struct ScriptCursor {
    static constexpr std::uint32_t kCount = 16u, kFirst = 28u;  // de guion_eventos_combate::archivo: cuantas instrucciones trae, y la primera (puntero)
    static constexpr std::uint32_t kLength = 2u;                // de una instruccion: cuanto ocupa
    Guest &g;
    std::uint32_t script;

    std::uint32_t field(std::uint32_t offset) const { return script + offset; }
    std::uint32_t instruction() const { return g.read32(field(guion_eventos_combate::instruccion_actual)); }
    void finish() { g.write32(field(guion_eventos_combate::instruccion_actual), 0u); }
    // Cuenta una instruccion mas. false = esa era la ultima.
    bool count() {
        const std::uint32_t read = (g.read16(field(guion_eventos_combate::instrucciones_leidas)) + 1u) & 0xFFFFu;
        g.write16(field(guion_eventos_combate::instrucciones_leidas), read);
        clean::leave_in_v1(*g.c, read);
        g.cycles(9);
        return read < g.read32(g.read32(field(guion_eventos_combate::archivo)) + kCount);
    }
    void go_to_next() {
        const std::uint32_t at = instruction();
        g.write32(field(guion_eventos_combate::instruccion_actual), at + g.read16(at + kLength));
        g.cycles(6);
    }
};

// event_script_start_00333740(a0 = guion_eventos_combate): lo pone en su primera instruccion. Queda detenido: lo suelta quien lo corre.
Task event_script_start_00333740(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    ScriptCursor cursor{g, u32(self)};

    g.write32(cursor.field(guion_eventos_combate::tiempo_guion), 0u);
    g.write8(cursor.field(guion_eventos_combate::detenido), 1u);
    for (const std::uint32_t count : {guion_eventos_combate::instrucciones_leidas, guion_eventos_combate::contador_resoluciones, guion_eventos_combate::luchadores_pendientes})
        g.write16(cursor.field(count), 0u);
    const std::uint32_t file = g.read32(cursor.field(guion_eventos_combate::archivo));
    clean::leave_in_v1(c, word(file));
    g.cycles(11);
    if (file != 0u) {
        g.cycles(3);
        g.write32(cursor.field(guion_eventos_combate::instruccion_actual), g.read32(file + ScriptCursor::kFirst));
        co_await g.invoke(fn::hud_clock_update_for_fighter_00333520, 0x00333778u, self);
    }
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// event_script_skip_group_00333410(a0 = guion_eventos_combate): pasa el grupo de rivales que falta: saltea instrucciones hasta despues de la proxima kWaitForGroup, o hasta que no
// queden. De las que saltea hace solo lo que se hace al llegar. Devuelve donde esta guion_eventos_combate::contador_resoluciones, que cuenta los grupos.
// MOD-HOOK: para saltear de una vez todos los grupos, no detenerse en kWaitForGroup.
Task event_script_skip_group_00333410(Guest &g) {
    constexpr std::uint32_t kWaitForGroup = 9u, kScriptEnd = 11u;
    const std::uint64_t self = g.arg(0);
    ScriptCursor cursor{g, u32(self)};
    const auto kind_of = [&](std::uint32_t instruction) {
        const std::uint32_t kind = g.read16(instruction);
        clean::leave_in_v1(*g.c, kind);
        g.cycles(4);
        return kind;
    };

    g.cycles(5);
    std::uint32_t at = cursor.instruction();
    for (;;) {
        g.cycles(4);
        if (at == 0u) break;
        const std::uint32_t kind = kind_of(at);
        if (kind == kWaitForGroup) break;
        g.cycles(5);
        if (kind == kScriptEnd || !cursor.count()) {
            g.cycles(2);
            cursor.finish();
            co_await g.loop(0x00333420u);
            at = cursor.instruction();
            g.cycles(1);
        } else {
            cursor.go_to_next();
            co_await g.invoke(fn::hud_clock_update_for_fighter_00333520, 0x00333494u, self);
            g.cycles(2);
            at = cursor.instruction();
            co_await g.loop(0x00333424u);
        }
    }

    // La que lo detuvo.
    g.cycles(2);
    if (at != 0u) {
        kind_of(at);  // es kWaitForGroup: el original vuelve a preguntar si es la ultima, y no puede serlo
        if (cursor.count()) {
            cursor.go_to_next();
            co_await g.invoke(fn::hud_clock_update_for_fighter_00333520, 0x003334FCu, self);
            g.cycles(6);
            co_return word(cursor.field(guion_eventos_combate::contador_resoluciones));
        }
        cursor.finish();
        g.cycles(1);
    }
    g.cycles(5);
    co_return word(cursor.field(guion_eventos_combate::contador_resoluciones));
}

// event_script_settle_group_00333340(a0 = guion_eventos_combate): cierra la cuenta del grupo de rivales que salio a la carrera: los que ya no pueden pelear pasan a
// guion_eventos_combate::luchadores_resueltos, y no queda ninguno pendiente. Los que siguen en pie no se cuentan.
Task event_script_settle_group_00333340(Guest &g) {
    constexpr std::uint32_t kSlots = 16u;
    Cpu &c = *g.c;
    const ScriptCursor cursor{g, u32(g.arg(0))};
    const std::uint32_t pending = cursor.field(guion_eventos_combate::luchadores_pendientes), settled = cursor.field(guion_eventos_combate::luchadores_resueltos);

    const bool any = g.read16(pending) != 0u;
    clean::leave_in_v1(c, 0u);
    g.cycles(8);
    if (any) {
        std::uint32_t standing = 0u;
        g.cycles(2);
        for (std::uint32_t slot = 0u;;) {
            const std::uint32_t team = clean::current_combat(c) + combate::equipos + g.read16(cursor.field(guion_eventos_combate::indice_equipo)) * clean::kTeamBytes;
            g.cycles(9);
            const std::uint64_t fighter = co_await g.invoke(fn::team_get_fighter_0028A510, 0x00333394u, team, slot);
            g.cycles(3);
            if (fighter != 0u) {
                g.cycles(4);
                const std::uint64_t able = co_await g.invoke(g.read32(g.read32(fighter + luchador::tabla_virtual) + clean::FighterMethod::kCanFight), 0x003333B0u, fighter);
                g.cycles(2);
                if (able != 0u) {
                    ++standing;
                    g.cycles(2);
                }
            }
            g.cycles(4);
            if (++slot == kSlots) break;
            co_await g.loop(0x00333370u);
        }
        const std::uint32_t total = g.read16(settled) + ((g.read16(pending) - standing) & 0xFFFFu);
        g.write16(settled, total);
        g.write16(pending, 0u);
        clean::leave_in_v1(c, total);
        g.cycles(9);
        co_await g.loop(0x00333360u);
    }
    g.cycles(7);
    co_return c.r[v0].d[0];
}

}  // namespace
