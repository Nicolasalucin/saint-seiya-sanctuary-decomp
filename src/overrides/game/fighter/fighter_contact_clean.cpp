// fighter: como se resuelve un contacto, en C++ comun (etapa 4). Lo incluye overrides_clean.cpp, despues de
// fighter_hit_clean.cpp. Los dos que empiezan todo estan en fighter_contact_tasks.cpp.
//
// Como fighter_hit_clean.cpp: no son corrutinas. Si el hilo cambia, lo que falta lo hace la traduccion original, y por eso lo que sobrevive a una
// llamada son los campos con nombre de cada struct, que estan en los registros donde ella los busca.
// Comprobacion: python tools/re/etapa4_check.py 2A4200 2A4740 2A5C80 29A7B0 29AE20 29ACB0 28ABE0 28AE40 28C310 28BF00 28C0F0 28C540 28C6C0 28C7E0 28C910 28B1F0 28BCA0 28BE40 28BEA0 28CC50 28CE70 28D1E0 28D260

namespace clean {

constexpr std::uint32_t kGrabCode = 18u;  // objeto_golpe::codigo_reaccion de un agarre
// Segundo argumento de fighter_hit_record_count_by_kind_003B5150 (registro de la victima) y de combat_stats_increment_side_counter_003B52D0 (del que pega).
constexpr std::uint32_t kReceived = 0u, kBlocked = 1u, kJustGuarded = 2u;
constexpr std::uint32_t kStopped = 0u, kLanded = 1u;

// Anota un golpe que llego en los registros de la pelea de los dos. `back` son los tres puntos de retorno del original. false = no volvio.
struct RecordReturns {
    std::uint32_t victim, attacker, action;
};
bool record_landed_hit(Cpu &c, std::uint32_t depth, std::uint64_t victim, std::uint64_t attacker, std::uint32_t hit, const RecordReturns &back) {
    if (!call_game(c, depth, fn::fighter_hit_record_count_by_kind_003B5150, back.victim, u32(victim) + luchador::registro_combate, kReceived)) return false;
    cost(c, 3);
    if (!call_game(c, depth, fn::combat_stats_increment_side_counter_003B52D0, back.attacker, u32(attacker) + luchador::registro_combate, kLanded))
        return false;
    const std::uint32_t grab = ld16(hit + objeto_golpe::codigo_reaccion) == kGrabCode ? 1u : 0u;
    cost(c, 6);
    return call_game(c, depth, fn::fighter_note_last_hit_00293FC0, back.action, attacker, 0, grab);
}
// La victima suma un golpe seguido.
void count_combo_hit(std::uint32_t victim) { st16(victim + luchador::golpes_seguidos, u16(ld16(victim + luchador::golpes_seguidos) + 1u)); }

struct GuardContact {
    static constexpr OriginalFrame kFrame{224u, 0u, 8u};
    static constexpr std::uint32_t kAttack = 144u;  // copia de los datos del ataque en la pila
    // Valores de estado_luchador::ataque_tipo_bloqueo.
    static constexpr std::uint32_t kGuardable = 0u, kBreaksGuard = 1u, kOnlyJustGuard = 2u, kIgnoresGuard = 3u;
    // Lo que devuelve fighter_guard_impact_0029B1C0.
    static constexpr std::uint32_t kImpactBlocked = 0u, kImpactBroken = 1u, kImpactJustGuard = 2u;
    static constexpr std::uint32_t kEffectNoGuard = 17u;  // efecto de estado: la guardia normal no le sirve
    static constexpr std::uint32_t kSparkBlocked = 10u, kSparkBroken = 11u;

    Guest g;
    Cpu &c = *g.c;
    std::uint32_t depth = g.depth;
    std::uint32_t frame = 0u;

    // Lo que sobrevive a las llamadas (y donde lo busca la traduccion).
    std::uint64_t &attack = c.r[s0].d[0];     // datos del ataque, mientras se copian
    std::uint64_t &same_impact = c.r[s0].d[0];  // despues: otra copia de `impact`
    std::uint64_t &loose_hit = c.r[s1].d[0];  // golpe suelto; 0 si pego con el cuerpo
    std::uint64_t &hit = c.r[s2].d[0];        // objeto_golpe que hizo contacto
    std::uint64_t &attacker = c.r[s3].d[0];
    std::uint64_t &part = c.r[s4].d[0];  // parte tocada de la victima
    std::uint64_t &victim = c.r[s5].d[0];
    std::uint64_t &impact = c.r[s6].d[0];  // resultado de la guardia
    std::uint64_t &guard_type_at = c.r[s7].d[0];

    template <class... A> bool call_game(std::uint32_t target, std::uint32_t back, A... values) {
        return clean::call_game(c, depth, target, back, values...);
    }
    std::uint32_t victim_record() const { return u32(victim) + luchador::registro_combate; }
    std::uint32_t attacker_record() const { return u32(attacker) + luchador::registro_combate; }
    bool is_grab() const { return ld16(u32(hit) + objeto_golpe::codigo_reaccion) == kGrabCode; }

    // Los pasos. Cada uno devuelve false si hubo un corte: hay que salir sin tocar nada mas.

    // Copia los datos del ataque y decide como se lo puede bloquear.
    bool read_guard_type(std::uint32_t &type) {
        attack = word(attack_data(u32(loose_hit), u32(attacker)));
        g.cycles(loose_hit != 0u ? 1 : 2);
        if (!copy_attack(c, depth, u32(attack), frame + kAttack, 0x002A47DCu)) return false;
        guard_type_at = word(frame + kAttack + estado_luchador::ataque_tipo_bloqueo);
        if (!call_game(fn::fighter_status_has_effect_002B3C50, 0x002A4834u, u32(victim) + luchador::estado, kEffectNoGuard)) return false;
        g.cycles(2);
        if (c.r[v0].d[0] != 0u) {
            g.cycles(3);
            g.write16(u32(guard_type_at), kOnlyJustGuard);
            if (cut_point(c, 0x002A483Cu)) return false;
        }
        type = g.read16(u32(guard_type_at));
        g.cycles(type == kIgnoresGuard ? 4 : type == kOnlyJustGuard ? 7 : type == kBreaksGuard ? 10 : type == kGuardable ? 12 : 14);
        return true;
    }

    // La victima aguanta el golpe con la guardia: normal, justa o rota (kImpact*).
    bool hold_guard(std::uint32_t type, std::uint32_t back) {
        g.cycles(4);
        if (!call_game(fn::fighter_guard_impact_0029B1C0, back, victim, part, attacker, type)) return false;
        impact = c.r[v0].d[0] & 0xFFFFu;
        return true;
    }
    bool chip_damage(std::uint32_t back) {
        g.cycles(loose_hit != 0u ? 7 : 6);
        return call_game(fn::fighter_take_chip_damage_002A4F80, back, victim, attacker, attack_data(u32(loose_hit), u32(attacker)));
    }
    bool guard_spark(std::uint32_t effect, std::uint32_t back) {
        g.cycles(6);
        return call_game(fn::fighter_spawn_node_contact_effect_002A18F0, back, victim, part & 0xFFFFu, effect, 0, 0);
    }

    // Ataque que se bloquea: el golpe no cuenta para el combo. Con guardia normal quita algo de vida.
    bool guardable_attack() {
        if (!hold_guard(kGuardable, 0x002A4884u)) return false;
        g.write16(u32(victim) + luchador::golpes_seguidos, 0u);
        g.cycles(6);
        if (!call_game(fn::fighter_turn_to_rival_usual_angle_0029F3F0, 0x002A489Cu, victim, kOne)) return false;
        same_impact = impact;
        g.cycles(3);
        if (impact == kImpactBlocked) {
            g.cycles(3);
            if (!call_game(fn::fighter_hit_record_count_by_kind_003B5150, 0x002A48B4u, victim_record(), kBlocked) || !chip_damage(0x002A48D4u)) return false;
        }
        g.cycles(3);
        if (impact != kImpactJustGuard) {
            if (!guard_spark(kSparkBlocked, 0x002A48F8u)) return false;
            g.cycles(2);
        } else {
            g.cycles(2);
            if (!call_game(fn::fighter_hit_record_count_by_kind_003B5150, 0x002A4908u, victim_record(), kJustGuarded)) return false;
            g.cycles(1);
        }
        g.cycles(2);
        if (!call_game(fn::combat_stats_increment_side_counter_003B52D0, 0x002A4914u, attacker_record(), kStopped)) return false;
        g.cycles(6);
        if (!call_game(fn::fighter_note_last_hit_00293FC0, 0x002A492Cu, attacker, 1, is_grab() ? 1u : 0u)) return false;
        g.cycles(3);
        return true;
    }

    // Ataque que rompe la guardia: cuenta como golpe recibido.
    bool guard_breaking_attack() {
        if (!hold_guard(kBreaksGuard, 0x002A4944u)) return false;
        count_combo_hit(u32(victim));
        g.cycles(5);
        if (impact == kImpactBlocked) {
            if (!chip_damage(0x002A4B04u)) return false;
            g.cycles(2);
            c.r[a0].d[0] = word(victim_record());  // la traduccion lo espera ahi si hay corte
            if (cut_point(c, 0x002A4980u)) return false;
        } else {
            g.cycles(3);
            if (impact == kImpactBroken && !guard_spark(kSparkBroken, 0x002A497Cu)) return false;
            g.cycles(1);
        }
        g.cycles(2);
        return record_landed_hit(c, depth, victim, attacker, u32(hit), {0x002A4988u, 0x002A4994u, 0x002A49ACu}) && mark_contact();
    }

    // Ataque que solo para la guardia justa; si no la hubo, entra como un golpe normal.
    bool just_guard_only_attack() {
        g.cycles(3);
        if (!call_game(fn::fighter_try_enter_just_guard_0029B410, 0x002A49C4u, victim, part)) return false;
        const bool guarded = (c.r[v0].d[0] & 0xFFu) != 0u;
        g.cycles(3);
        if (guarded) {
            g.write16(u32(victim) + luchador::golpes_seguidos, 0u);
            g.cycles(4);
            if (!call_game(fn::fighter_hit_record_count_by_kind_003B5150, 0x002A4A50u, victim_record(), kJustGuarded)) return false;
            g.cycles(3);
            if (!call_game(fn::combat_stats_increment_side_counter_003B52D0, 0x002A4A5Cu, attacker_record(), kStopped)) return false;
            g.cycles(3);
            return true;
        }
        g.cycles(6);
        if (!call_game(fn::fighter_start_hit_reaction_002A5C80, 0x002A49E8u, victim, g.read16(u32(hit) + objeto_golpe::codigo_reaccion), part & 0xFFFFu,
                       attacker, frame + kAttack))
            return false;
        if (!take_hit(0x002A4A04u)) return false;
        g.cycles(3);
        return record_landed_hit(c, depth, victim, attacker, u32(hit), {0x002A4A10u, 0x002A4A1Cu, 0x002A4A34u}) && mark_contact();
    }

    // Ataque que pasa la guardia: golpea siempre y la victima queda agarrada.
    bool unblockable_attack() {
        if (!take_hit(0x002A4A80u)) return false;
        g.cycles(3);
        if (!call_game(fn::fighter_hit_record_count_by_kind_003B5150, 0x002A4A8Cu, victim_record(), kReceived)) return false;
        g.cycles(3);
        if (!call_game(fn::combat_stats_increment_side_counter_003B52D0, 0x002A4A98u, attacker_record(), kLanded)) return false;
        g.cycles(4);
        if (!call_game(fn::fighter_note_last_hit_00293FC0, 0x002A4AA8u, attacker, 0, 1)) return false;
        g.cycles(3);
        if (!call_game(fn::fighter_enter_stagger_0303_0029A2E0, 0x002A4AB4u, victim, 0)) return false;
        g.cycles(1);
        return true;
    }

    bool take_hit(std::uint32_t back) {
        count_combo_hit(u32(victim));
        g.cycles(7);
        return call_game(fn::fighter_take_hit_002A5430, back, victim, hit, loose_hit);
    }
    bool mark_contact() {
        const std::uint32_t mark = g.read8(frame + kAttack + estado_luchador::ataque_quita_vida_en_guardia);
        g.write8(u32(victim) + luchador::estado + estado_luchador::marca_contacto_recibido, mark);
        g.cycles(4);
        return true;
    }
};

// fighter_guard_contact_002A4740(a0 = victima, a1 = parte tocada, a2 = atacante, a3 = objeto_golpe que hizo contacto, t0 = golpe suelto o 0): un
// golpe contra una victima en guardia (o con el efecto 3, que la cubre sola). Que pasa depende del tipo de bloqueo del ataque.
// MOD-HOOK: guardia: cada tipo de bloqueo es una funcion de GuardContact; vida que se pierde al bloquear en chip_damage; el efecto 17 (kEffectNoGuard)
// MOD-HOOK: hace que solo sirva la guardia justa; que se bloquea, se rompe o es justa lo decide fighter_guard_impact_0029B1C0.
bool fighter_guard_contact_002A4740(Cpu &c, std::uint32_t depth) {
    const std::uint64_t victim = c.r[a0].d[0], part = c.r[a1].d[0], attacker = c.r[a2].d[0], hit = c.r[a3].d[0], loose_hit = c.r[t0].d[0];
    const std::uint32_t frame = GuardContact::kFrame.open(c);

    GuardContact contact{Guest{&c, depth}};
    contact.frame = frame;
    contact.victim = victim;
    contact.part = part;
    contact.attacker = attacker;
    contact.hit = hit;
    contact.loose_hit = loose_hit;
    contact.impact = 0u;
    cost(c, 17);

    std::uint32_t type = 0u;
    if (!contact.read_guard_type(type)) return true;
    bool finished = true;  // con cualquier otro tipo el golpe no hace nada
    switch (type) {
        case GuardContact::kGuardable: finished = contact.guardable_attack(); break;
        case GuardContact::kBreaksGuard: finished = contact.guard_breaking_attack(); break;
        case GuardContact::kOnlyJustGuard: finished = contact.just_guard_only_attack(); break;
        case GuardContact::kIgnoresGuard: finished = contact.unblockable_attack(); break;
    }
    if (!finished) return true;

    const std::uint32_t just_guard = contact.impact == GuardContact::kImpactJustGuard ? 1u : 0u;
    cost(c, 6);
    if (!contact.call_game(fn::fighter_apply_contact_cosmo_time_scale_0029F7F0, 0x002A4AD0u, attacker, victim, just_guard, loose_hit)) return true;
    cost(c, 12);
    return GuardContact::kFrame.close(c);
}

struct HitReaction {
    static constexpr OriginalFrame kFrame{96u, 0u, 5u};
    static constexpr std::uint32_t kEffectsWithSpark = 48u;  // solo los destellos con indice menor se crean aca

    // A que tambaleo entra la victima y el punto de retorno de esa llamada.
    struct Stagger {
        std::uint32_t code, enter, back;
    };
    // Segun el codigo del golpe, en el orden en que los compara el original.
    static constexpr Stagger kByCode[] = {
        {20u, fn::fighter_enter_stagger_030A_00299BC0, 0x002A5EB0u}, {19u, fn::fighter_enter_stagger_0309_00299CF0, 0x002A5EA0u},
        {17u, fn::fighter_enter_stagger_0308_00299AA0, 0x002A5E90u}, {16u, fn::fighter_enter_stagger_0307_00299E20, 0x002A5E7Cu},
        {15u, fn::fighter_enter_stagger_0306_00299F50, 0x002A5E6Cu}, {14u, fn::fighter_enter_stagger_0305_0029A080, 0x002A5E5Cu},
        {13u, fn::fighter_enter_stagger_0304_0029A1B0, 0x002A5E4Cu}, {12u, fn::fighter_enter_stagger_0303_0029A2E0, 0x002A5E3Cu},
        {11u, fn::fighter_enter_stagger_0302_0029A420, 0x002A5E28u}, {10u, fn::fighter_enter_stagger_0301_0029A550, 0x002A5E18u},
        {9u, fn::fighter_enter_stagger_0300_0029A680, 0x002A5E08u}};
    // El codigo 0 depende de la parte tocada (es la tabla de saltos de 0x46F6D0); desde la parte 10, kOtherPart.
    static constexpr Stagger kByPart[] = {
        {0u, fn::fighter_enter_stagger_0300_0029A680, 0x002A5DD8u}, {0u, fn::fighter_enter_stagger_0306_00299F50, 0x002A5DE8u},
        {0u, fn::fighter_enter_stagger_0305_0029A080, 0x002A5DA8u}, {0u, fn::fighter_enter_stagger_0305_0029A080, 0x002A5DA8u},
        {0u, fn::fighter_enter_stagger_0304_0029A1B0, 0x002A5DB8u}, {0u, fn::fighter_enter_stagger_0304_0029A1B0, 0x002A5DB8u},
        {0u, fn::fighter_enter_stagger_0306_00299F50, 0x002A5DC8u}, {0u, fn::fighter_enter_stagger_0306_00299F50, 0x002A5DC8u},
        {0u, fn::fighter_enter_stagger_0306_00299F50, 0x002A5DC8u}, {0u, fn::fighter_enter_stagger_0306_00299F50, 0x002A5DC8u}};
    static constexpr Stagger kOtherPart{0u, fn::fighter_enter_stagger_0300_0029A680, 0x002A5DF8u};

    Guest g;
    Cpu &c = *g.c;
    std::uint32_t depth = g.depth;

    // Lo que sobrevive a las llamadas (y donde lo busca la traduccion).
    std::uint64_t &victim = c.r[s0].d[0];
    std::uint64_t &code = c.r[s1].d[0];           // codigo de reaccion del golpe
    std::uint64_t &attack_vector = c.r[s1].d[0];  // despues: vector del ataque, para el destello
    std::uint64_t &attack = c.r[s2].d[0];         // datos del ataque
    std::uint64_t &attacker = c.r[s3].d[0];
    std::uint64_t &part = c.r[s4].d[0];  // parte tocada

    template <class... A> bool call_game(std::uint32_t target, std::uint32_t back, A... values) {
        return clean::call_game(c, depth, target, back, values...);
    }
    std::uint32_t attack_u16(std::uint32_t field) { return g.read16(u32(attack) + field); }

    // Los pasos. Cada uno devuelve false si hubo un corte: hay que salir sin tocar nada mas.

    // Prueba primero la reaccion aerea (codigos 1 a 8, 21 y 22): `airborne` queda en true si la victima salio volando.
    bool try_airborne(bool &airborne) {
        const bool keeps_fall_speed = g.read8(u32(attack) + estado_luchador::ataque_conserva_caida) != 0u;
        g.cycles(14);
        if (!keeps_fall_speed) {
            g.write_float(u32(victim) + luchador::velocidad_caida, kZero);
            g.cycles(2);
            if (cut_point(c, 0x002A5CB8u)) return false;
        }
        g.cycles(3);
        if (!call_game(fn::fighter_start_airborne_reaction_00299430, 0x002A5CC4u, victim, code)) return false;
        airborne = (c.r[v0].d[0] & 0xFFu) != 0u;
        g.cycles(3);
        return true;
    }

    // Reaccion de pie: un tambaleo segun el codigo del golpe. Un codigo que no esta en la lista no mueve a la victima.
    bool stagger() {
        const std::uint32_t wanted = u32(code & 0xFFFFu);
        for (const Stagger &option : kByCode) {
            g.cycles(3);
            if (option.code == wanted) return enter(option);
        }
        g.cycles(2);
        if (wanted != 0u) {
            g.cycles(1);
            return true;
        }
        const std::uint32_t touched = u32(part & 0xFFFFu);
        const bool listed = touched < std::size(kByPart);
        g.cycles(listed ? 11 : 4);
        return enter(listed ? kByPart[touched] : kOtherPart);
    }
    bool enter(const Stagger &option) {
        g.cycles(2);
        bool returned;
        if (option.enter == fn::fighter_enter_stagger_0303_0029A2E0) {
            g.cycles(1);
            returned = call_game(option.enter, option.back, victim, 0);
        } else if (option.enter == fn::fighter_enter_stagger_0308_00299AA0) {
            g.cycles(1);
            returned = call_game(option.enter, option.back, victim, kZero);
        } else {
            returned = call_game(option.enter, option.back, victim);
        }
        if (returned && option.enter != fn::fighter_enter_stagger_030A_00299BC0) g.cycles(2);
        return returned;
    }

    // Destello en la parte tocada.
    bool spark() {
        const std::uint32_t effect_id = attack_u16(estado_luchador::ataque_efecto);
        attack_vector = word(u32(attack) + estado_luchador::ataque_vector);
        g.cycles(3);
        if (!call_game(fn::lookup_effect_index_by_id_00290440, 0x002A5EBCu, effect_id)) return false;
        const std::uint32_t effect = u32(c.r[v0].d[0] & 0xFFFFu);
        g.cycles(4);
        if (effect >= kEffectsWithSpark) {
            g.cycles(1);
            return true;
        }
        g.cycles(6);
        if (!call_game(fn::fighter_spawn_node_contact_effect_002A18F0, 0x002A5F44u, victim, part, effect, attack_vector, 0)) return false;
        g.cycles(2);
        return !cut_before_reading(0x002A5ED0u, estado_luchador::ataque_sonido);
    }

    // Los dos sonidos del golpe, que salen del que pega.
    bool sounds() {
        const std::uint32_t common = attack_u16(estado_luchador::ataque_sonido);
        g.cycles(2);
        if (common != 0u) {
            g.cycles(4);
            if (!call_game(fn::fighter_play_common_sound_002A74B0, 0x002A5F5Cu, attacker, common, 1)) return false;
            g.cycles(2);
            if (cut_before_reading(0x002A5EDCu, estado_luchador::ataque_sonido_banco2)) return false;
        } else {
            g.cycles(1);
        }
        const std::uint32_t second = attack_u16(estado_luchador::ataque_sonido_banco2);
        g.cycles(2);
        if (second == 0u) {
            g.cycles(1);
            return true;
        }
        g.cycles(4);
        if (!call_game(fn::fighter_play_own_sound_002A71D0, 0x002A5F74u, attacker, second, 1)) return false;
        g.cycles(2);
        return !cut_before_reading(0x002A5EE8u, estado_luchador::ataque_freno_activo);
    }
    // La traduccion sigue despues del corte con el campo ya leido en v1.
    bool cut_before_reading(std::uint32_t resume, std::uint32_t field) {
        leave_in_v1(c, attack_u16(field));
        return cut_point(c, resume);
    }

    // Freno del tiempo de la victima por el impacto; si el ataque no lo pide, su tiempo vuelve al normal.
    bool slow_time() {
        const bool slows = attack_u16(estado_luchador::ataque_freno_activo) != kSlowOnlyAttacker;
        g.cycles(2);
        if (slows) {
            g.cycles(4);
            if (!call_game(fn::time_scale_start_0013EF70, 0x002A5F8Cu, victim, g.read_float(u32(attack) + estado_luchador::ataque_freno_duracion),
                           g.read_float(u32(attack) + estado_luchador::ataque_freno_escala)))
                return false;
            g.cycles(2);
            return !cut_point(c, 0x002A5F1Cu);
        }
        g.write_float(u32(victim) + luchador::duracion_escala_tiempo, kZero);
        g.write_float(u32(victim) + luchador::escala_tiempo_pedida, kZero);
        g.write8(u32(victim) + luchador::escala_tiempo_aplicada, 0u);
        g.write_float(u32(victim) + luchador::escala_tiempo, kOne);
        leave_in_v1(c, word(kOne.bits));
        g.cycles(6);
        return true;
    }
};

// fighter_start_hit_reaction_002A5C80(a0 = victima, a1 = codigo de reaccion, a2 = parte tocada, a3 = atacante, t0 = datos del ataque): como se mueve
// la victima al recibir un golpe (vuela, se tambalea o queda agarrada), con su destello, sus sonidos y su freno del tiempo. No quita vida.
// MOD-HOOK: aturdimiento: que tambaleo da cada codigo de golpe en HitReaction::kByCode, y segun la parte tocada en kByPart.
// MOD-HOOK: destello en spark, sonidos en sounds, freno del tiempo de la victima en slow_time.
bool fighter_start_hit_reaction_002A5C80(Cpu &c, std::uint32_t depth) {
    const std::uint64_t victim = c.r[a0].d[0], code = c.r[a1].d[0], part = c.r[a2].d[0], attacker = c.r[a3].d[0], attack = c.r[t0].d[0];
    HitReaction::kFrame.open(c);

    HitReaction reaction{Guest{&c, depth}};
    reaction.victim = victim;
    reaction.code = code;
    reaction.part = part;
    reaction.attacker = attacker;
    reaction.attack = attack;

    bool airborne = false;
    if (!reaction.try_airborne(airborne)) return true;
    if (!airborne) {
        cost(c, 4);
        if ((code & 0xFFFFu) == kGrabCode) {  // agarre: ni destello ni sonidos ni freno
            cost(c, 3);
            if (!reaction.call_game(fn::fighter_enter_stagger_0303_0029A2E0, 0x002A5F14u, victim, 1)) return true;
            cost(c, 9);
            return HitReaction::kFrame.close(c);
        }
        if (!reaction.stagger()) return true;
    }
    if (!reaction.spark() || !reaction.sounds() || !reaction.slow_time()) return true;
    cost(c, 10);
    return HitReaction::kFrame.close(c);
}

struct Contact {
    static constexpr OriginalFrame kFrame{128u, 0u, 7u};
    static constexpr std::uint32_t kStates = 8u;          // con un estado_accion mayor (secuencias) el contacto no hace nada
    static constexpr std::uint32_t kVariantWithoutWindow = 7u;  // luchador::variante del ataque que, al ser agarrado, no puede usar la ventana especial
    static constexpr std::uint32_t kEffectAutoGuard = 3u;  // efecto de estado: quieto o caminando, se cubre solo
    // Codigos de golpe que mandan a volar, en el orden en que los compara el original.
    static constexpr std::initializer_list<std::uint32_t> kLaunching = {22u, 21u, 8u, 7u, 6u, 5u, 4u, 3u, 2u, 1u};

    Guest g;
    Cpu &c = *g.c;
    std::uint32_t depth = g.depth;

    // Lo que sobrevive a las llamadas (y donde lo busca la traduccion).
    std::uint64_t &window_disabled = c.r[s0].d[0];     // 1 si a la victima la agarran en un ataque de variante 7
    std::uint64_t &attack = c.r[s0].d[0];         // despues: datos del ataque
    std::uint64_t &loose_hit = c.r[s1].d[0];      // golpe suelto; 0 si pego con el cuerpo
    std::uint64_t &hit = c.r[s2].d[0];            // objeto_golpe que hizo contacto
    std::uint64_t &attacker = c.r[s3].d[0];
    std::uint64_t &victim = c.r[s4].d[0];
    std::uint64_t &part = c.r[s5].d[0];           // parte tocada de la victima
    std::uint64_t &interrupted = c.r[s6].d[0];    // 1 si el golpe la agarro atacando: recibe 5 % mas danio

    template <class... A> bool call_game(std::uint32_t target, std::uint32_t back, A... values) {
        return clean::call_game(c, depth, target, back, values...);
    }
    std::uint32_t victim_u8(std::uint32_t field) { return g.read8(u32(victim) + field); }
    std::uint32_t victim_u16(std::uint32_t field) { return g.read16(u32(victim) + field); }
    std::uint32_t hit_u16(std::uint32_t field) { return g.read16(u32(hit) + field); }

    // Los pasos. Cada uno devuelve false si hubo un corte: hay que salir sin tocar nada mas.

    // Si la victima tambien iba a abrir un Big Bang Attack con un golpe activo, queda anotado: fighter_take_hit no conecta ninguno de los dos.
    void note_big_bang_clash() {
        const bool asks = victim_u16(luchador::bba_al_impactar) != kNoBigBang;
        const bool clash = asks && victim_u8(luchador::tiene_golpe_activo) != 0u;
        g.write8(u32(victim) + luchador::chocan_bba, clash ? 1u : 0u);
        g.cycles(asks ? 4 : 2);
    }

    // Un agarre (cuerpo a cuerpo, codigo 18) no entra si la victima es invulnerable, si esta en el aire, golpeada o en el piso, en plena guardia
    // que no sea la normal, o en medio de un ataque que no se puede agarrar.
    bool try_grab(bool &avoided) {
        avoided = false;
        window_disabled = 0u;
        if (loose_hit != 0u) return true;
        const bool grab = hit_u16(objeto_golpe::codigo_reaccion) == kGrabCode;
        g.cycles(4);
        if (grab) {
            const std::uint32_t state = victim_u16(luchador::estado_accion);
            leave_in_v1(c, state);
            g.cycles(4);
            if (state < kStates && !grab_by_state(state, avoided)) return false;
            leave_in_f0(c, kZero);
            const bool vulnerable = less_or_equal(c, g.read_float(u32(victim) + luchador::tiempo_invulnerable), kZero);
            g.cycles(vulnerable ? 6 : 8);
            avoided = avoided || !vulnerable;
        }
        return !cut_with(avoided, 0x002A4260u);
    }
    bool grab_by_state(std::uint32_t state, bool &avoided) {
        leave_in_v1(c, word(g.read32(dato::tabla_agarre_por_estado + 4u * state)));  // el original salta por esa tabla y la deja en v1
        g.cycles(7);
        switch (state) {
            case estado_accion::neutral:
            case estado_accion::desplazamiento: return true;
            case estado_accion::guardia:
                avoided = victim_u16(luchador::accion) != accion_luchador::guardia;
                leave_in_v1(c, accion_luchador::guardia);
                g.cycles(avoided ? 6 : 4);
                return true;
            case estado_accion::ataque: {
                const std::uint32_t can_be_grabbed = victim_u8(luchador::ataque_agarrable);
                leave_in_v1(c, can_be_grabbed);
                g.cycles(3);
                if (can_be_grabbed == 0u) {
                    avoided = true;
                    g.cycles(2);
                    return !cut_with(avoided, 0x002A467Cu);
                }
                window_disabled = victim_u16(luchador::variante) == kVariantWithoutWindow ? 1u : 0u;
                leave_in_v1(c, kVariantWithoutWindow);
                g.cycles(window_disabled != 0u ? 6 : 4);
                return true;
            }
            default:
                avoided = true;
                g.cycles(1);
                return true;
        }
    }
    // La traduccion sigue con el resultado en v0.
    bool cut_with(bool result, std::uint32_t resume) {
        c.r[v0].d[0] = result ? 1u : 0u;
        return cut_point(c, resume);
    }

    // La ventana especial de la victima (luchador::ventana_tipo) puede anular el golpe: queda invulnerable un momento y el que pego pierde sus
    // golpes activos. No sirve contra un golpe que abre un Big Bang Attack ni con window_disabled.
    bool try_window(bool &absorbed) {
        absorbed = false;
        const std::uint32_t big_bang = g.read16(u32(attacker) + luchador::bba_al_impactar);
        g.cycles(big_bang != kNoBigBang ? 7 : 4);
        if (big_bang != kNoBigBang && big_bang != 0u) return true;
        g.cycles(3);
        if (!call_game(fn::fighter_hit_window_00295680, 0x002A4290u, victim, 0)) return false;
        g.cycles(2);
        if (c.r[v0].d[0] == 0u) return true;
        g.cycles(3);
        if (window_disabled != 0u) return true;

        absorbed = true;
        const std::uint32_t time_at = u32(victim) + luchador::tiempo_invulnerable;
        const Float minimum = g.read_float(dato::ventana_tiempo_invulnerable);
        const bool none = fp::key(kZero.bits) == fp::key(minimum.bits);
        fpu_compare(c, none);
        g.cycles(7);
        if (none) {
            leave_in_f0(c, kZero);
            g.write_float(time_at, kZero);
            g.cycles(2);
            if (cut_point(c, 0x002A42D4u)) return false;
        } else {
            const Float time = g.read_float(time_at);
            leave_in_f0(c, time);
            g.cycles(4);
            if (less(c, time, minimum)) {
                g.write_float(time_at, minimum);
                g.cycles(1);
            }
        }
        g.cycles(2);
        if (loose_hit != 0u) return true;
        const std::uint32_t model = u32(attacker) + luchador::modelo;
        g.cycles(2);
        if (!call_game(fn::effect_entries_reset_14_blocks_0028D260, 0x002A46BCu, model)) return false;
        g.cycles(2);
        if (!call_game(fn::fighter_empty_hook_stub_0028D1D0, 0x002A46C4u, model)) return false;
        g.cycles(2);
        return !cut_point(c, 0x002A42DCu);
    }

    // El golpe entro: que hace depende de en que esta la victima (luchador::estado_accion).
    bool resolve_by_state() {
        g.cycles(2);
        if (!call_game(fn::clear_twelve_slot_table_0028F6B0, 0x002A42ECu, u32(victim) + luchador::pistas_movimiento)) return false;
        attack = word(attack_data(u32(loose_hit), u32(attacker)));
        interrupted = 0u;
        const std::uint32_t state = victim_u16(luchador::estado_accion);
        g.cycles(loose_hit != 0u ? 7 : 8);
        if (state >= kStates) return true;
        g.cycles(7);
        switch (state) {
            case estado_accion::guardia:
                if (!guard(0x002A4344u)) return false;
                g.cycles(1);
                return true;
            case estado_accion::ataque:
                interrupted = 1u;
                g.cycles(6);
                return hit_on_ground();
            case estado_accion::neutral:
            case estado_accion::desplazamiento: return hit_unless_auto_guard(state);
            case estado_accion::golpeado: return hit_on_ground();
            case estado_accion::lanzado: return hit_in_air();
            case estado_accion::tendido: {  // en el piso solo le pegan mientras todavia rebota
                const std::uint32_t bouncing = g.read16(reg(c, gp) - gp_::valor_accion_rebota);
                leave_in_v1(c, bouncing);
                g.cycles(4);
                if (bouncing != victim_u16(luchador::accion)) return true;
                return !cut_point(c, 0x002A434Cu) && hit_in_air();
            }
            default: leave_in_v1(c, dato::tabla_contacto_por_estado); return true;  // levantandose: nada (v1, como lo deja el original)
        }
    }

    bool guard(std::uint32_t back) {
        g.cycles(6);
        return call_game(fn::fighter_guard_contact_002A4740, back, victim, part, attacker, hit, loose_hit);
    }

    // Quieta o caminando: con el efecto 3 se cubre sola.
    bool hit_unless_auto_guard(std::uint32_t state) {
        g.cycles(state == estado_accion::desplazamiento ? 6 : 8);
        if (!call_game(fn::fighter_status_has_effect_002B3C50, 0x002A46E4u, u32(victim) + luchador::estado, kEffectAutoGuard)) return false;
        g.cycles(2);
        if (c.r[v0].d[0] == 0u) return !cut_point(c, 0x002A451Cu) && hit_on_ground();
        if (!guard(0x002A4704u)) return false;
        g.cycles(2);
        return !cut_point(c, 0x002A45F4u);
    }

    // Golpe a una victima que no esta en el aire ni en el piso.
    bool hit_on_ground() {
        bool standing = victim_u8(luchador::apoyo_a_en_suelo) != 0u;
        g.cycles(3);
        if (standing) {
            g.cycles(2);
            if (cut_with(true, 0x002A4540u)) return false;
        } else {
            standing = victim_u8(luchador::apoyo_b_en_suelo) != 0u;
            g.cycles(standing ? 5 : 4);
        }
        g.cycles(3);
        if (!standing) {
            g.write8(u32(victim) + luchador::frenar_empuje, 1u);
            g.cycles(2);
        }
        g.write16(u32(victim) + luchador::codigo_golpe_en_aire, hit_u16(objeto_golpe::codigo_reaccion_aerea));
        g.cycles(8);
        if (!start_reaction(hit_u16(objeto_golpe::codigo_reaccion), 0x002A4574u)) return false;
        g.write8(u32(victim) + luchador::estado + estado_luchador::recibe_contraataque, u32(interrupted));
        g.cycles(5);
        if (!call_game(fn::fighter_take_hit_002A5430, 0x002A4588u, victim, hit, loose_hit)) return false;
        return finish_hit(0x002A45A8u, {0x002A45B4u, 0x002A45C0u, 0x002A45D8u});
    }

    // Golpe a una victima en el aire: vuelve a volar solo si su codigo aereo la lanza; si no, cae.
    bool hit_in_air() {
        g.cycles(1);
        const bool launches = is_one_of(c, hit_u16(objeto_golpe::codigo_reaccion), kLaunching);
        g.cycles(launches ? 4 : 2);
        const std::uint32_t air_code = hit_u16(objeto_golpe::codigo_reaccion_aerea);
        if (!launches) {
            g.write8(u32(victim) + luchador::frenar_empuje, 1u);
            g.cycles(3);
            c.r[a0].d[0] = air_code;  // la traduccion lo espera ahi si hay corte
            if (cut_point(c, 0x002A43E4u)) return false;
        }
        const bool relaunches = is_one_of(c, air_code, kLaunching);
        g.cycles(relaunches ? 3 : 2);
        if (relaunches) {
            g.cycles(5);
            if (!start_reaction(air_code, 0x002A4488u)) return false;
            g.cycles(2);
        } else {
            g.cycles(2);
            if (!call_game(fn::fighter_enter_airborne_0400_00299300, 0x002A4498u, victim)) return false;
            g.cycles(1);
        }
        g.cycles(3);
        if (!call_game(fn::fighter_take_hit_002A5430, 0x002A44A8u, victim, hit, loose_hit)) return false;
        return finish_hit(0x002A44C8u, {0x002A44D4u, 0x002A44E0u, 0x002A44F8u});
    }

    bool start_reaction(std::uint32_t code, std::uint32_t back) {
        return call_game(fn::fighter_start_hit_reaction_002A5C80, back, victim, code, part & 0xFFFFu, attacker, attack);
    }

    // Lo que deja un golpe que llego: suma al combo, le da lo suyo al que pego y queda en los registros de los dos.
    bool finish_hit(std::uint32_t back, const RecordReturns &records) {
        count_combo_hit(u32(victim));
        g.cycles(8);
        if (!call_game(fn::fighter_apply_contact_cosmo_time_scale_0029F7F0, back, attacker, victim, 0, loose_hit)) return false;
        g.cycles(3);
        if (!record_landed_hit(c, depth, victim, attacker, u32(hit), records)) return false;
        g.write8(u32(victim) + luchador::estado + estado_luchador::marca_contacto_recibido,
                 g.read8(u32(attack) + estado_luchador::ataque_quita_vida_en_guardia));
        g.cycles(3);
        return true;
    }
};

// fighter_receive_contact_002A4200(a0 = victima, a1 = parte tocada, a2 = atacante, a3 = objeto_golpe que hizo contacto, t0 = golpe suelto o 0):
// resuelve un contacto de punta a punta y devuelve 1. Primero lo que puede evitarlo (agarre que no entra, ventana especial) y despues segun el
// estado de la victima: la guardia (fighter_guard_contact_002A4740), o reaccion y golpe (fighter_start_hit_reaction_002A5C80 y
// fighter_take_hit_002A5430).
// MOD-HOOK: reglas de impacto: resolve_by_state decide que pasa en cada estado de la victima; un estado nuevo o una inmunidad van aca.
// MOD-HOOK: a quien se puede agarrar, en grab_by_state; que golpes hacen volar a alguien en el aire, en kLaunching.
bool fighter_receive_contact_002A4200(Cpu &c, std::uint32_t depth) {
    const std::uint64_t victim = c.r[a0].d[0], part = c.r[a1].d[0], attacker = c.r[a2].d[0], hit = c.r[a3].d[0], loose_hit = c.r[t0].d[0];
    Contact::kFrame.open(c);

    Contact contact{Guest{&c, depth}};
    contact.victim = victim;
    contact.part = part;
    contact.attacker = attacker;
    contact.hit = hit;
    contact.loose_hit = loose_hit;
    cost(c, 20);

    contact.note_big_bang_clash();
    bool avoided = false;
    if (!contact.try_grab(avoided)) return true;
    cost(c, 2);
    if (!avoided) {
        bool absorbed = false;
        if (!contact.try_window(absorbed)) return true;
        if (!absorbed && !contact.resolve_by_state()) return true;
    }
    cost(c, 12);
    c.r[v0].d[0] = 1u;
    return Contact::kFrame.close(c);
}

// Como sale despedida la victima de un golpe fuerte, para cada codigo de la tabla dato::tabla_filas_ids_768, y el punto de retorno del original.
struct ThrownReaction {
    std::uint32_t code, enter, back;
};
constexpr ThrownReaction kThrownReactions[] = {
    {0x400u, fn::fighter_enter_airborne_0400_00299300, 0x0029A87Cu},      {0x401u, fn::fighter_enter_airborne_0401_002992C0, 0x0029A88Cu},
    {0x402u, fn::fighter_enter_airborne_0402_00299280, 0x0029A89Cu},      {0x403u, fn::fighter_enter_airborne_wall_hit_0403_00298C10, 0x0029A8ACu},
    {0x404u, fn::fighter_enter_airborne_0404_00299240, 0x0029A8BCu},      {0x405u, fn::fighter_enter_airborne_0405_00299200, 0x0029A8CCu},
    {0x406u, fn::fighter_enter_airborne_0406_00299050, 0x0029A8DCu},  {0x407u, fn::fighter_enter_airborne_0407_002991C0, 0x0029A8ECu},
    {0x408u, fn::fighter_enter_airborne_0408_00299180, 0x0029A8FCu},      {0x409u, fn::fighter_enter_airborne_0409_00299140, 0x0029A90Cu},
};

// fighter_dispatch_heavy_hit_reaction_0029A7B0(a0 = victima): reaccion de quien se quedo sin vida. Si ya va por el aire no hace nada; si no, sale
// despedido segun el tambaleo en que estaba, o se desploma si a ese tambaleo no le toca ninguno.
// MOD-HOOK: golpe fuerte: a cada tambaleo (acciones 0x300 a 0x30A) la tabla dato::tabla_filas_ids_768 le da un codigo y las dos velocidades; que hace
// MOD-HOOK: cada codigo esta en kThrownReactions. Un codigo que no este ahi (0 en el disco) es el desplome.
bool fighter_dispatch_heavy_hit_reaction_0029A7B0(Cpu &c, std::uint32_t depth) {
    constexpr OriginalFrame kFrame{64u, 0u, 1u};
    constexpr std::uint32_t kEntry = 40u;  // copia en la pila de la fila: codigo, velocidad horizontal y velocidad de subida
    constexpr std::uint32_t kFinish = 0x0029A7F8u;
    constexpr Float kCollapseBlend{f32(3.0f)};  // mezcla con el movimiento anterior
    std::uint64_t &victim = c.r[s0].d[0];

    const std::uint64_t argument = c.r[a0].d[0];
    const std::uint32_t frame = kFrame.open(c);
    victim = argument;
    const std::uint32_t action = ld16(u32(victim) + luchador::accion);
    const bool airborne = action >= accion_luchador::lanzado_0 && action <= accion_luchador::lanzado_por_objeto;
    cost(c, action < accion_luchador::lanzado_0 ? 14 : airborne ? 18 : 17);
    if (airborne) {
        leave_in_v1(c, 1u);
        cost(c, 5);
        return kFrame.close(c);
    }

    cost(c, 2);
    if (!call_game(c, depth, fn::fighter_get_heavy_hit_reaction_entry_002B3810, 0x0029A808u, action)) return true;
    const std::uint32_t entry = reg(c, v0);
    for (const std::uint32_t at : {0u, 4u, 8u}) st32(frame + kEntry + at, ld32(entry + at));
    const std::uint32_t code = ld16(frame + kEntry);
    st8(u32(victim) + luchador::frenar_empuje, 0u);
    st32(u32(victim) + luchador::velocidad_caida, 0u);
    st32(u32(victim) + luchador::velocidad_horizontal, ld32(frame + kEntry + 4u));
    st32(u32(victim) + luchador::velocidad_subida, ld32(frame + kEntry + 8u));
    cost(c, 14);

    const auto thrown = std::find_if(std::begin(kThrownReactions), std::end(kThrownReactions), [&](const ThrownReaction &r) { return r.code == code; });
    if (thrown != std::end(kThrownReactions)) {
        cost(c, 9);
        if (!call_game(c, depth, thrown->enter, thrown->back, victim)) return true;
    } else {
        cost(c, 4);
        if (!call_game(c, depth, fn::fighter_enter_stagger_0308_00299AA0, 0x0029A86Cu, victim, kCollapseBlend)) return true;
    }
    cost(c, 2);
    if (cut_point(c, kFinish)) return true;
    cost(c, 5);
    return kFrame.close(c);
}

// ---- Mientras dura un golpe en guardia (0x110) o una guardia justa (0x111) ----
//
// Las dos hacen lo mismo por cuadro y solo cambia cuando terminan. Estan aca, y no con las demas acciones de la guardia (fighter_guard_tasks.cpp),
// porque sus puntos de retorno no estan en config/overrides.txt y una corrutina los necesita.
struct GuardRecovery {
    // Puntos de retorno del original.
    struct Returns {
        SlowStepReturns slow;
        std::uint32_t recorded, footing, fall, guard, finish;
    };
    static constexpr OriginalFrame kFrame{80u, 16u, 2u};
    static constexpr std::uint32_t kStill = 64u;  // velocidad (0, 0, 0, 1) que se arma en la pila
    static constexpr std::uint32_t kGuardTime = 1u;  // que tiempo del registro de la pelea se suma

    Guest g;
    const Returns &at;
    std::uint32_t frame;
    // Lo que sobrevive a las llamadas (y donde lo busca la traduccion).
    std::uint64_t &fighter, &record;  // s0 y s1, o al reves
    Cpu &c = *g.c;
    std::uint32_t &step = c.f[20];  // tiempo del cuadro

    template <class... A> bool call_game(std::uint32_t target, std::uint32_t back, A... values) {
        return clean::call_game(c, g.depth, target, back, values...);
    }
    std::uint32_t field(std::uint32_t offset) const { return u32(fighter) + offset; }

    // Los pasos. Cada uno devuelve false si hubo un corte: hay que salir sin tocar nada mas.

    // Suma el tiempo del cuadro, frenado por los efectos, al que paso cubierto.
    bool record_time() {
        if (!slow_step(c, g.depth, u32(fighter), at.slow)) return false;
        g.cycles(4);
        return call_game(fn::combat_stats_accumulate_side_float_003B5050, at.recorded, record, kGuardTime, Float{step});
    }

    bool on_ground(bool &grounded) {
        const Footing footing = check_footing(c, u32(fighter));
        if (footing.may_switch && cut_point(c, at.footing)) return false;
        g.cycles(3);
        grounded = footing.grounded;
        return true;
    }

    // Los tres finales. Devuelven siempre true (haya corte o no), que es lo que tiene que devolver la funcion.

    // Sin suelo, cae: la reaccion se corta aunque le quede tiempo.
    bool fall() {
        g.cycles(2);
        if (!call_game(fn::fighter_enter_fall_010D_0029BA40, at.fall, fighter)) return true;
        g.cycles(2);
        return cut_point(c, at.finish) || finish(2);
    }

    // Termino la reaccion: se queda quieto y vuelve a cubrirse, sin abrir otra ventana de guardia justa.
    bool back_to_guard(bool starts_motion) {
        for (const std::uint32_t axis : {0u, 4u, 8u}) st32(frame + kStill + axis, 0u);
        st32(frame + kStill + 12u, kOne.bits);
        g.copy128(frame + kStill, field(luchador::vel_x), v0);
        st32(field(luchador::vel_w), ld32(reg(c, gp) - gp_::velocidad_w_inicial_luchador));
        g.cycles(13);
        if (!call_game(fn::fighter_enter_guard_010F_0029B740, at.guard, fighter, 0, starts_motion ? 1 : 0)) return true;
        return finish(2);
    }

    // Repone los registros y vuelve a quien llamo.
    bool finish(int cycles) {
        step = ld32(frame);
        g.cycles(cycles + 5);
        return kFrame.close(c);
    }
};

// fighter_update_guard_hit_0110_0029AE20(a0 = luchador): un cuadro despues de bloquear un golpe. Al agotarse luchador::tiempo_sin_control vuelve a la
// guardia, y el movimiento del golpe sigue hasta terminar (fighter_update_guard_010F_0029AFA0 pone despues el de la guardia).
// MOD-HOOK: cuanto dura el golpe en guardia: tiempo_sin_control, que carga fighter_guard_impact_0029B1C0 con dato::guardia_tiempo_sin_control (16).
// MOD-HOOK: aca no se mira ningun ataque ni salto: cancelar el bloqueo antes de tiempo se agrega antes de comprobar `stunned`.
bool fighter_update_guard_hit_0110_0029AE20(Cpu &c, std::uint32_t depth) {
    static constexpr GuardRecovery::Returns kReturns{{0x0029AE5Cu, 0x0029AF44u, 0x0029AE70u, 0x0029AE7Cu}, 0x0029AEA0u,
                                                     0x0029AEC8u, 0x0029AF74u, 0x0029AF30u, 0x0029AF30u};
    const std::uint64_t argument = c.r[a0].d[0];
    const std::uint32_t frame = GuardRecovery::kFrame.open(c);
    st32(frame, c.f[20]);
    GuardRecovery guard{Guest{&c, depth}, kReturns, frame, c.r[s1].d[0], c.r[s0].d[0]};
    guard.fighter = argument;
    cost(c, 8);
    if (!guard.call_game(fn::clear_twelve_slot_table_0028F6B0, 0x0029AE40u, guard.field(luchador::pistas_movimiento))) return true;
    st8(guard.field(luchador::bandera_pistas_movimiento), 1u);
    guard.step = ld32(guard.field(luchador::dt));
    guard.record = word(guard.field(luchador::registro_combate));
    cost(c, 7);

    bool grounded = false;
    if (!guard.record_time() || !guard.on_ground(grounded)) return true;
    if (!grounded) return guard.fall();

    const bool stunned = !less_or_equal(c, Float{ld32(guard.field(luchador::tiempo_sin_control))}, kZero);
    leave_in_f0(c, kZero);
    leave_in_v1(c, stunned ? 1u : 0u);
    cost(c, stunned ? 9 : 10);
    return stunned ? guard.finish(1) : guard.back_to_guard(false);
}

// fighter_update_just_guard_0111_0029ACB0(a0 = luchador): un cuadro de la guardia justa. Dura 15 cuadros y vuelve a la guardia; mientras tanto se puede
// encadenar un Big Bang Attack.
// MOD-HOOK: contraataque: lo unico que corta la guardia justa es fighter_enter_bba_0800_00292B50. Otro ataque se agrega al lado, al principio.
// MOD-HOOK: cuanto dura la accion: kDuration. El tiempo sin control es aparte: dato::guardia_justa_tiempo_sin_control (8).
bool fighter_update_just_guard_0111_0029ACB0(Cpu &c, std::uint32_t depth) {
    static constexpr GuardRecovery::Returns kReturns{{0x0029ACE8u, 0x0029ADC8u, 0x0029ACFCu, 0x0029AD08u}, 0x0029AD2Cu,
                                                     0x0029AD58u, 0x0029ADF8u, 0x0029ADB4u, 0x0029ADB4u};
    constexpr Float kDuration{f32(15.0f)};
    const std::uint64_t argument = c.r[a0].d[0];
    const std::uint32_t frame = GuardRecovery::kFrame.open(c);
    st32(frame, c.f[20]);
    GuardRecovery guard{Guest{&c, depth}, kReturns, frame, c.r[s0].d[0], c.r[s1].d[0]};
    guard.fighter = argument;
    cost(c, 7);
    if (!guard.call_game(fn::fighter_enter_bba_0800_00292B50, 0x0029ACCCu, guard.fighter)) return true;
    cost(c, 2);
    const bool big_bang = c.r[v0].d[0] != 0u;
    if (big_bang) return guard.finish(1);
    guard.step = ld32(guard.field(luchador::dt));
    guard.record = word(guard.field(luchador::registro_combate));
    cost(c, 5);

    if (!guard.record_time()) return true;
    st8(guard.field(luchador::bandera_pistas_movimiento), 0u);
    cost(c, 1);
    bool grounded = false;
    if (!guard.on_ground(grounded)) return true;
    if (!grounded) return guard.fall();

    const bool lasting = less(c, Float{ld32(guard.field(luchador::tiempo_accion))}, kDuration);
    leave_in_f0(c, kDuration);
    leave_in_v1(c, word(kDuration.bits));
    cost(c, 7);
    return lasting ? guard.finish(1) : guard.back_to_guard(true);
}

// ---- Quien toca a quien en este cuadro ----

struct ContactSweep {
    // En la pila: un bit por objeto que hay que dar por usado, y las sobras que el original guarda entre llamadas.
    static constexpr OriginalFrame kFrame{272u, 0u, 8u, true};
    static constexpr std::uint32_t kSpentAt = 240u, kSpentBytes = 26u, kLooseAt = 160u, kByteAt = 176u, kPlaceAt = 192u, kOwnerAt = 220u, kOtherAt = 224u;
    static constexpr std::uint32_t kPlaces = 202u;       // los de camara_pelea::tabla_efectos
    static constexpr std::uint32_t kTouchedBy = 14976u;  // del luchador: un bit por cada objeto que ya lo toco en este cuadro (lo borra battle_update_00281200)
    // objeto_golpe::clase: 0 solo recibe, 1 pega y recibe, 2 pega y no recibe.
    static constexpr std::uint32_t kReceives = 0u, kHitsAndReceives = 1u, kOnlyHits = 2u;
    // Del objeto. kLoose es objeto_golpe::bandera_ataque_activo: aca distingue un golpe suelto (1) de una parte del cuerpo (0).
    static constexpr std::uint32_t kLoose = objeto_golpe::bandera_ataque_activo, kSparesOwner = 450u, kStandingCode = 498u, kAirCode = 500u, kClash = 510u;
    static constexpr std::uint32_t kSolidFirst = 10u, kSolidLast = 13u;  // objeto_golpe::indice_parte: las cuatro que no reciben golpes
    // Metodos del objeto.
    static constexpr std::uint32_t kGetType = 16u, kStrike = 32u, kCanReceive = 40u, kGetLevel = 44u, kGetFlags = 52u, kSetFlags = 56u, kTouches = 64u;

    Cpu &c;
    std::uint32_t depth, frame;

    // Lo que sobrevive a las llamadas (y donde lo busca la traduccion). `cross_unarmed` usa los mismos registros para otra cosa.
    std::uint64_t &mark = c.r[s0].d[0];   // el byte de kSpentAt donde esta `one`
    std::uint64_t &bit = c.r[s1].d[0];    // y su bit
    std::uint64_t &one = c.r[s2].d[0];    // el que pega
    std::uint64_t &two = c.r[s3].d[0];    // el otro
    std::uint64_t &table = c.r[s4].d[0];
    std::uint64_t &other = c.r[s5].d[0];  // el lugar de `two`; despues, el byte de kTouchedBy de su luchador
    std::uint64_t &owner = c.r[s6].d[0];  // el luchador de `two`
    std::uint64_t &two_loose = c.r[s7].d[0];
    std::uint64_t &place = c.r[s8].d[0];  // el lugar de `one`

    std::uint32_t object_at(std::uint64_t index) const { return ld32(u32(table) + 4u * u32(index)); }
    std::uint64_t answer() const { return c.r[v0].d[0]; }
    std::uint32_t method(std::uint64_t object, std::uint32_t which) const { return ld32(ld32(u32(object) + objeto_golpe::tabla_virtual) + which); }
    std::uint32_t kind_of(std::uint64_t object) const { return ld16(u32(object) + objeto_golpe::clase); }
    std::uint32_t owner_of_one() const { return ld32(frame + kOwnerAt); }
    // El original guarda registros enteros en la pila y los relee en v1.
    void keep(std::uint32_t where, Reg r) { st128(align16(frame + where), c.r[r]); }
    std::uint64_t recall(std::uint32_t where) {
        ld128(align16(frame + where), c.r[v1]);
        return c.r[v1].d[0];
    }

    // Todo lo que devuelve bool: false = una llamada no volvio o hubo un corte, hay que salir sin tocar nada.
    template <class... A> bool ask(int cycles, std::uint32_t target, std::uint32_t back, A... values) {
        cost(c, cycles);
        return call_game(c, depth, target, back, values...);
    }
    bool jump(std::uint32_t resume) { return !cut_point(c, resume); }  // saltos del original donde el juego puede cortar
    bool ask_owner(int cycles, std::uint64_t object, std::uint32_t back) {
        const FighterSlot slot = fighter_slot(c, ld32(u32(object) + objeto_golpe::luchador_propio));
        return ask(cycles, fn::team_get_fighter_raw_0028A550, back, slot.team, slot.index);
    }

    static void set_bits(std::uint32_t address, std::uint64_t bits) { st8(address, u8(ld8(address) | u32(bits))); }
    void spend_one() { set_bits(u32(mark), bit); }
    void spend(std::uint64_t index) { set_bits(frame + kSpentAt + u32(index) / 8u, 1u << (index % 8u)); }
    static void count_contact(std::uint64_t object) {
        const std::uint32_t count = u32(object) + objeto_golpe::contacto_pendiente;
        st16(count, u16(ld16(count) + 1u));
    }
    void set_clash(std::uint32_t of_one, std::uint32_t of_two) {
        st8(u32(one) + kClash, u8(of_one));
        st8(u32(two) + kClash, u8(of_two));
    }
    bool same_team(std::uint64_t x, std::uint64_t y) {
        cost(c, 9);
        return (ld32(u32(x) + objeto_golpe::luchador_propio) ^ ld32(u32(y) + objeto_golpe::luchador_propio)) < 0x10000u;
    }
    bool is_invulnerable(std::uint64_t fighter) {
        const bool open = less_or_equal(c, Float{ld32(u32(fighter) + luchador::tiempo_invulnerable)}, kZero);
        leave_in_f0(c, kZero);
        cost(c, open ? 10 : 9);
        return !open;
    }
    // Es una de las cuatro partes 10 a 13? El original compara de 13 para abajo; `found`: lo que cuesta anotar que si.
    bool is_solid(std::uint64_t object, int found) {
        const std::uint32_t part = ld16(u32(object) + objeto_golpe::indice_parte);
        const bool solid = part >= kSolidFirst && part <= kSolidLast;
        cost(c, (solid ? 4 + 3 * i32(kSolidLast - part) + found : 15) + 2);
        return solid;
    }
    // Al golpe suelto que choco contra una de esas partes: si ya no le queda nivel, lo da por terminado (`ended`).
    bool strike_loose(std::uint64_t object, const std::uint32_t (&backs)[4], bool &ended) {
        constexpr std::uint32_t kEnded = 1u;
        if (!ask(4, method(object, kGetLevel), backs[0], object)) return false;
        ended = (answer() & 0xFFFFu) == 0u;
        cost(c, 3);
        if (!ended) return true;
        if (!ask(5, method(object, kStrike), backs[1], object, 1) || !ask(4, method(object, kGetFlags), backs[2], object)) return false;
        if (!ask(7, method(object, kSetFlags), backs[3], object, (answer() & 0xFFFFu) | kEnded)) return false;
        cost(c, 2);
        return true;
    }
    // El luchador de `two` ya fue tocado por `one`? Deja en `other` el byte donde se anota.
    bool already_touched() {
        other = word(u32(recall(kByteAt)) + u32(owner) + kTouchedBy);
        cost(c, 8);
        return (ld8(u32(other)) & bit) != 0u;
    }

    bool clear_spent() {
        std::uint32_t at = frame + kSpentAt;
        for (std::uint32_t done = 0u; done < kSpentBytes - 2u;) {
            for (std::uint32_t i = 0u; i < 8u; ++i) st8(at + i, 0u);
            done += 8u;
            at += 8u;
            li(c, a0, at);
            li(c, a1, done);
            cost(c, 12);
            if (done < 18u && !jump(0x0028B2D8u)) return false;
        }
        st8(at, 0u);
        st8(at + 1u, 0u);
        cost(c, 6);
        return true;
    }

    // Una parte del cuerpo contra otra: quien pega se queda con el rival, y el otro recibe el golpe si este no lo habia tocado.
    bool body_hits_body() {
        cost(c, 4);
        if (kind_of(one) != kOnlyHits) {
            spend_one();
            cost(c, 5);
            if (!jump(0x0028B6E4u)) return false;
        }
        if (!ask(4, fn::fighter_copy_position_and_set_status_002A3FC0, 0x0028B6F4u, owner_of_one(), 1, owner)) return false;
        if (!already_touched()) {
            count_contact(two);
            if (!ask(7, fn::fighter_copy_position_and_set_status_002A3FC0, 0x0028B750u, owner, 0, owner_of_one())) return false;
            cost(c, 2);
            if (answer() != 0u) {
                set_bits(u32(other), bit);
                cost(c, 5);
            }
            if (!jump(0x0028B714u)) return false;
        }
        set_clash(0u, 0u);
        cost(c, 3);
        return jump(0x0028B620u);
    }
    // Una parte del cuerpo contra un golpe suelto.
    bool body_hits_loose() {
        const bool only_hits = kind_of(one) == kOnlyHits;
        cost(c, only_hits ? 5 : 7);
        if (!only_hits) {
            if (ld8(u32(one) + kSparesOwner) == 0u) {
                spend_one();
                if (!ask(7, fn::fighter_copy_position_and_set_status_002A3FC0, 0x0028B7B4u, owner_of_one(), 1, owner)) return false;
                cost(c, 2);
            } else {
                cost(c, 1);
            }
        }
        const bool spares = ld8(u32(one) + kSparesOwner) != 0u;
        cost(c, 2);
        if (!spares) {
            if (!jump(0x0028B850u)) return false;
        } else {
            const std::uint32_t kind = kind_of(two);
            li(c, a0, kind);
            cost(c, 2);
            if (!jump(0x0028B7BCu)) return false;
            cost(c, 3);
            if (kind != kOnlyHits) {
                if (is_solid(one, 1)) {
                    bool ended = false;
                    if (!strike_loose(two, {0x0028B884u, 0x0028B8A4u, 0x0028B8B4u, 0x0028B8D0u}, ended)) return false;
                    if (ended) {
                        leave_in_v1(c, 1u);
                        if (!jump(0x0028B854u)) return false;
                        set_clash(1u, 0u);
                        cost(c, 3);
                        return jump(0x0028B620u);
                    }
                    if (!jump(0x0028B850u)) return false;
                } else {
                    spend(other);
                    count_contact(two);
                    cost(c, 13);
                }
            }
        }
        set_clash(1u, 0u);
        cost(c, 4);
        return jump(0x0028B620u);
    }
    // Un golpe suelto contra una parte del cuerpo.
    bool loose_hits_body() {
        bool ended = false;
        if (!already_touched()) {
            if (!ask(4, fn::fighter_try_receive_contact_from_source_002A3E70, 0x0028B8E8u, owner, one, two)) return false;
            cost(c, 2);
            if (answer() != 0u) {
                set_bits(u32(other), bit);
                cost(c, 8);
                if (kind_of(one) != kOnlyHits) {
                    if (is_solid(two, 1)) {
                        if (!strike_loose(one, {0x0028B988u, 0x0028B9A8u, 0x0028B9B8u, 0x0028B9D4u}, ended)) return false;
                    } else {
                        count_contact(one);
                        spend_one();
                        cost(c, 8);
                    }
                }
            }
            if (ended) {
                st8(u32(one) + kClash, 0u);
                if (!jump(0x0028B618u)) return false;
            } else if (!jump(0x0028B614u)) {
                return false;
            }
        }
        set_clash(0u, 1u);
        cost(c, ended ? 2 : 3);
        return true;
    }
    // Dos golpes sueltos (o cualquier otra combinacion): cada uno se gasta segun el nivel del otro.
    bool loose_hits_loose() {
        if (!ask(4, fn::collision_resolve_object_clash_by_level_0028AE40, 0x0028B9ECu, table, one, two)) return false;
        cost(c, 2);
        if (answer() != 0u) {
            spend_one();
            cost(c, 5);
            if (!jump(0x0028B9F4u)) return false;
        }
        if (!ask(4, fn::collision_resolve_object_clash_by_level_0028AE40, 0x0028BA04u, table, two, one)) return false;
        cost(c, 2);
        if (answer() != 0u) {
            spend(other);
            cost(c, 11);
            if (!jump(0x0028BA0Cu)) return false;
        }
        set_clash(1u, 1u);
        cost(c, 4);
        return jump(0x0028B620u);
    }

    // `one` contra el del lugar kOtherAt.
    bool cross_pair() {
        other = ld16(frame + kOtherAt);
        const bool itself = recall(kPlaceAt) == other;
        cost(c, 5);
        if (itself) return true;
        two = word(object_at(other));
        cost(c, 5);
        if (two == 0u) return true;
        cost(c, 3);
        if (ld8(u32(two) + objeto_golpe::efecto_activo) == 0u || same_team(one, two)) return true;
        if (!ask_owner(10, two, 0x0028B428u)) return false;
        owner = answer();
        const std::uint32_t kind = kind_of(two);
        cost(c, kind == kReceives ? 7 : kind == kHitsAndReceives ? 9 : 10);
        if (kind > kHitsAndReceives || is_invulnerable(owner)) return true;
        if (is_solid(one, 2) && is_solid(two, 2)) return true;

        const std::uint32_t one_loose = ld8(u32(one) + kLoose);
        c.r[a0].d[0] = one_loose;
        keep(kLooseAt, a0);
        two_loose = ld8(u32(two) + kLoose);
        cost(c, 4);
        if (one_loose == 0u) {
            cost(c, 3);
            if (two_loose == 0u) {  // dos golpes con el cuerpo no se cruzan
                cost(c, kind == kHitsAndReceives ? 6 : 8);
                if (kind == kHitsAndReceives) return true;
            }
        }
        if (!ask(5, method(one, kTouches), 0x0028B560u, one, two)) return false;
        cost(c, 2);
        if (answer() == 0u) return true;

        count_contact(one);
        st16(u32(two) + objeto_golpe::codigo_reaccion, ld16(u32(one) + kStandingCode));
        st16(u32(two) + objeto_golpe::codigo_reaccion_aerea, ld16(u32(one) + kAirCode));
        st32(u32(one) + objeto_golpe::luchador_que_toco, ld32(u32(two) + objeto_golpe::luchador_propio));
        st32(u32(two) + objeto_golpe::luchador_que_toco, ld32(u32(one) + objeto_golpe::luchador_propio));
        if (!ask_owner(22, one, 0x0028B5C0u)) return false;
        st32(frame + kOwnerAt, u32(answer()));
        const bool body = recall(kLooseAt) == 0u;
        cost(c, 3);
        if (body) {
            cost(c, 3);
            if (two_loose == 0u) return body_hits_body();
            if (!jump(0x0028B5CCu)) return false;
        }
        recall(kLooseAt);
        cost(c, 3);
        if (body) {
            cost(c, 4);
            if (two_loose == 1u) return body_hits_loose();
            if (!jump(0x0028B5D8u)) return false;
        }
        const bool loose = recall(kLooseAt) == 1u;
        cost(c, 4);
        if (loose) {
            cost(c, 3);
            if (two_loose == 0u) return loose_hits_body();
        }
        return loose_hits_loose();
    }
    // Uno que pega (clases 1 y 2) contra todos.
    bool cross_attacker() {
        const std::uint32_t index = u32(place);
        st16(frame + kOtherAt, 0u);
        c.r[v1].d[0] = index;
        keep(kPlaceAt, v1);
        c.r[v1].d[0] = index / 8u;
        keep(kByteAt, v1);
        bit = 1u << (index % 8u);
        mark = word(u32(recall(kByteAt)) + frame + kSpentAt);
        cost(c, 12);
        for (;;) {
            if (!cross_pair()) return false;
            const std::uint32_t next = ld16(frame + kOtherAt) + 1u;
            st16(frame + kOtherAt, u16(next));
            cost(c, 7);
            if (next >= kPlaces) return true;
            if (!jump(0x0028B3A8u)) return false;
        }
    }

    // Uno que no pega, pero es de los que chocan igual (tipo 1, nivel 2), contra todos los que reciben. Los registros cambian de papel.
    bool cross_unarmed() {
        constexpr std::uint32_t kClashingType = 1u, kClashingLevel = 2u;
        std::uint64_t &index = c.r[s0].d[0], &target = c.r[s1].d[0], &next = c.r[s3].d[0], &own_mark = c.r[s5].d[0], &own_place = c.r[s6].d[0], &own_bit = c.r[s7].d[0];
        if (!ask(4, method(one, kGetType), 0x0028BA78u, one)) return false;
        cost(c, 4);
        if ((answer() & 0xFFFFu) != kClashingType) return skip();
        if (!ask(4, method(one, kGetLevel), 0x0028BA98u, one)) return false;
        cost(c, 4);
        if ((answer() & 0xFFFFu) != kClashingLevel) return skip();
        own_place = place;
        own_bit = 1u << (place % 8u);
        own_mark = word(frame + kSpentAt + u32(place) / 8u);
        next = 0u;
        cost(c, 9);
        for (;;) {
            index = next;
            cost(c, 3);
            if (own_place != index) {
                target = word(object_at(index));
                cost(c, 5);
                if (target != 0u && !cross_unarmed_pair(target, own_mark, own_bit, index)) return false;
            }
            ++next;
            cost(c, 5);
            if (next >= kPlaces) break;
            if (!jump(0x0028BAD8u)) return false;
        }
        cost(c, 2);
        leave_in_v1(c, place + 1u);
        return jump(0x0028B640u);
    }
    bool cross_unarmed_pair(std::uint64_t target, std::uint64_t own_mark, std::uint64_t own_bit, std::uint64_t index) {
        cost(c, 3);
        if (ld8(u32(target) + objeto_golpe::efecto_activo) == 0u || same_team(one, target)) return true;
        if (!ask_owner(10, target, 0x0028BB50u)) return false;
        const std::uint32_t kind = kind_of(target);
        cost(c, kind == kReceives ? 6 : kind == kHitsAndReceives ? 8 : 10);
        if (kind > kHitsAndReceives || is_invulnerable(answer())) return true;
        if (!ask(4, method(target, kCanReceive), 0x0028BBB0u, target)) return false;
        cost(c, 2);
        if (answer() == 0u) return true;
        if (!ask(5, method(one, kTouches), 0x0028BBCCu, one, target)) return false;
        cost(c, 2);
        if (answer() == 0u) return true;
        if (!ask(4, fn::collision_resolve_object_clash_by_level_0028AE40, 0x0028BBE4u, table, one, target)) return false;
        cost(c, 2);
        if (answer() != 0u) {
            set_bits(u32(own_mark), own_bit);
            cost(c, 5);
            if (!jump(0x0028BBF0u)) return false;
        } else {
            cost(c, 1);
        }
        if (!ask(4, fn::collision_resolve_object_clash_by_level_0028AE40, 0x0028BC00u, table, target, one)) return false;
        cost(c, 2);
        if (answer() == 0u) return true;
        spend(index);
        cost(c, 11);
        return true;
    }
    bool skip() {
        if (!jump(0x0028B63Cu)) return false;
        cost(c, 1);
        return true;
    }

    bool cross_all() {
        for (place = 0u;;) {
            mark = place;  // de ahi lo toma la traduccion si se corta en los primeros metodos
            one = word(object_at(place));
            cost(c, 6);
            const bool there = one != 0u;
            if (there) cost(c, 3);
            if (there && ld8(u32(one) + objeto_golpe::efecto_activo) != 0u) {
                const std::uint32_t kind = kind_of(one);
                cost(c, kind == kHitsAndReceives ? 6 : kind == kOnlyHits ? 9 : 10);
                if (kind == kHitsAndReceives || kind == kOnlyHits) {
                    if (!cross_attacker()) return false;
                    cost(c, 1);
                } else {
                    c.r[a1].d[0] = 0u;
                    if (!cross_unarmed()) return false;
                }
            } else {
                cost(c, 1);
            }
            ++place;
            cost(c, 4);
            if (place >= kPlaces) return true;
            if (!jump(0x0028B320u)) return false;
        }
    }
    // Los gastados dejan de pegar y olvidan sus contactos.
    bool retire_spent() {
        std::uint64_t &index = c.r[a3].d[0];
        index = 0u;
        cost(c, 2);
        for (;;) {
            const bool spent = (ld8(frame + kSpentAt + u32(index) / 8u) >> (index % 8u) & 1u) != 0u;
            cost(c, 11);
            if (spent) {
                const std::uint32_t object = object_at(index);
                cost(c, 5);
                if (object != 0u) {
                    st16(object + objeto_golpe::clase, u16(kReceives));
                    st16(object + objeto_golpe::contacto_pendiente, 0u);
                    cost(c, 2);
                }
            }
            ++index;
            cost(c, 5);
            if (index >= kPlaces) break;
            li(c, a0, 1u);
            if (!jump(0x0028B658u)) return false;
        }
        leave_in_v1(c, 0u);
        cost(c, 14);
        return true;
    }
};

// combat_resolve_hit_objects_vs_fighters_0028B2A0(a0 = camara_pelea::tabla_efectos): los contactos de un cuadro. Cruza cada objeto que pega con los 202 lugares de la tabla, menos los de su equipo
// y los de luchadores invulnerables, y segun sean partes del cuerpo o golpes sueltos avisa a los duenos, anota quien toco a quien y gasta los golpes. Al final, los gastados dejan de pegar.
// MOD-HOOK: que pega con que: `cross_pair` (dos golpes con el cuerpo no se cruzan). MOD-HOOK: que reaccion provoca un golpe: kStandingCode y kAirCode del objeto que pega.
// MOD-HOOK: golpes de varios toques: `already_touched` es lo que impide que el mismo objeto pegue dos veces en un cuadro.
bool combat_resolve_hit_objects_vs_fighters_0028B2A0(Cpu &c, std::uint32_t depth) {
    const std::uint64_t table = c.r[a0].d[0];
    ContactSweep sweep{c, depth, ContactSweep::kFrame.open(c)};
    sweep.table = table;
    cost(c, 14);
    if (!sweep.clear_spent() || !sweep.cross_all() || !sweep.retire_spent()) return true;
    return ContactSweep::kFrame.close(c);
}

// ---- Golpes y colisiones entre dos objetos (lote 11) ----

// La tabla virtual de los objetos que se tocan, sean partes del cuerpo o golpes sueltos (la misma de ContactSweep, mas tres metodos).
constexpr std::uint32_t kTouchMethodRefresh = 16u;     // las pruebas lo llaman dos veces por objeto antes de leer donde esta; que hace no se miro
constexpr std::uint32_t kTouchMethodPart = 20u;        // el objeto con el que hay que probar, o 0
constexpr std::uint32_t kTouchMethodStrike = 32u;      // (objeto, 1): pierde contra el otro
constexpr std::uint32_t kTouchMethodStops = 36u;       // distinto de 0: hay que llevarlo al punto de contacto
constexpr std::uint32_t kTouchMethodLevel = 44u;       // su nivel, en los 16 bits de abajo
constexpr std::uint32_t kTouchMethodGetFlags = 52u;    // las marcas de contra que choco, en los 16 bits de abajo
constexpr std::uint32_t kTouchMethodSetFlags = 56u;    // (objeto, marcas)

// Dos objetos que se prueban. Cada uno vive en el registro donde lo busca la traduccion.
struct TouchCall {
    Guest g;
    Cpu &c = *g.c;

    std::uint32_t method(std::uint64_t object, std::uint32_t slot) const { return ld32(ld32(u32(object) + objeto_golpe::tabla_virtual) + slot); }
    std::uint64_t answer() const { return c.r[v0].d[0]; }
    // false = la llamada no volvio: hay que salir sin tocar nada (tambien en las que siguen).
    template <class... A> bool ask(int cycles, std::uint32_t target, std::uint32_t back, A... values) {
        cost(c, cycles);
        return call_game(c, g.depth, target, back, values...);
    }
    // El metodo kTouchMethodRefresh, dos veces a cada uno.
    bool refresh_pair(std::uint64_t first, std::uint64_t second, int cycles, const std::uint32_t (&backs)[4]) {
        return ask(cycles, method(first, kTouchMethodRefresh), backs[0], first) && ask(4, method(first, kTouchMethodRefresh), backs[1], first) &&
               ask(4, method(second, kTouchMethodRefresh), backs[2], second) && ask(4, method(second, kTouchMethodRefresh), backs[3], second);
    }
    // El punto medio de donde estan dos objetos. En la pila, desde `at`: una copia de cada punto, la suma y el resultado.
    static constexpr std::uint32_t kMiddleSum = 32u, kMiddle = 48u;
    bool ask_middle(std::uint32_t at, std::uint32_t first, std::uint32_t second, std::uint32_t back) {
        g.copy128(first + colision_por_distancia::posicion, at, v1);
        g.copy128(second + colision_por_distancia::posicion, at + 16u, v1);
        for (const std::uint32_t axis : {0u, 4u, 8u}) st32(at + kMiddleSum + axis, add(c, Float{ld32(at + 16u + axis)}, Float{ld32(at + axis)}).bits);
        st32(at + kMiddleSum + 12u, kOne.bits);
        return ask(31, fn::vec4_divide_copy_00323A50, back, at + kMiddle, at + kMiddleSum, Float{f32(2.0f)});
    }
};

// camara_pelea::tabla_efectos: 202 lugares con un objeto que pega, o 0, y cuantos hay.
constexpr std::uint32_t kHitTablePlaces = 202u, kHitTableCount = 808u;

// ---- Dos golpes que chocan (lote 11) ----

struct MeetingPoint : TouchCall {
    static constexpr OriginalFrame kFrame{320u, 0u, 4u};
    static constexpr std::uint32_t kSecondWay = 80u, kFirstWay = 96u, kMiddleAt = 112u;    // en la pila: hacia donde va cada uno, y el punto medio
    static constexpr std::uint32_t kSecondMove = 176u, kFirstMove = 224u;                  // donde estaba, donde esta y la diferencia
    static constexpr std::uint32_t kSecondCopy = 288u, kFirstCopy = 304u;                  // las direcciones que se comparan
    static constexpr Float kParallel{f32(0.99f)};

    std::uint32_t frame;
    std::uint64_t &first = c.r[s3].d[0], &second = c.r[s2].d[0];

    // Hacia donde se movio en este cuadro, de largo 1.
    bool ask_way(std::uint64_t object, std::uint32_t move, std::uint32_t way, int cycles, std::uint32_t back) {
        g.copy128(u32(object) + objeto_golpe::posicion_anterior, frame + move, v1);
        g.copy128(u32(object) + colision_por_distancia::posicion, frame + move + 16u, v1);
        for (const std::uint32_t axis : {0u, 4u, 8u}) st32(frame + move + 32u + axis, g.sub(Float{ld32(frame + move + 16u + axis)}, Float{ld32(frame + move + axis)}).bits);
        st32(frame + move + 44u, kOne.bits);
        g.copy128(frame + move + 32u, frame + way, v1);
        return ask(cycles, fn::vec3_normalize_00323F00, back, frame + way);
    }
    bool run() {
        if (!ask_way(first, kFirstMove, kFirstWay, 43, 0x0028AC8Cu)) return true;
        g.copy128(frame + kFirstWay, frame + kFirstCopy, v1);
        if (!ask_way(second, kSecondMove, kSecondWay, 41, 0x0028AD30u)) return true;
        g.copy128(frame + kSecondWay, frame + kSecondCopy, v1);
        if (!ask(10, fn::vec3_dot_00323DD0, 0x0028AD58u, frame + kFirstCopy, frame + kSecondCopy)) return true;
        const Float alike{c.f[0]};
        cost(c, 7);
        if (less_or_equal(c, alike, kParallel)) {
            cost(c, 7);
            if (!less(c, alike, negated(kParallel))) {
                leave_in_v1(c, word(negated(kParallel).bits));
                cost(c, 8);
                return kFrame.close(c);
            }
        }
        if (!ask_middle(frame + kMiddleAt, u32(second), u32(first), 0x0028AE14u)) return true;
        g.copy128(frame + kMiddleAt + kMiddle, u32(first) + objeto_golpe::punto_contacto, v1);
        g.copy128(frame + kMiddleAt + kMiddle, u32(second) + objeto_golpe::punto_contacto, v1);
        cost(c, 4);
        if (cut_point(c, 0x0028AD90u)) return true;
        cost(c, 8);
        return kFrame.close(c);
    }
};

// collision_set_midpoint_contact_if_parallel_motion_0028ABE0(a0 = tabla, que no mira; a1 y a2 = dos golpes): si se movieron en la misma linea, de frente o uno detras del otro (el
// coseno del angulo pasa de 0,99 o no llega a -0,99), los dos se tocan en el punto medio. Si no, no cambia nada.
bool collision_set_midpoint_contact_if_parallel_motion_0028ABE0(Cpu &c, std::uint32_t depth) {
    const std::uint64_t one = c.r[a1].d[0], other = c.r[a2].d[0];
    MeetingPoint meeting{{{&c, depth}}, MeetingPoint::kFrame.open(c)};
    meeting.first = one;
    meeting.second = other;
    // La traduccion guarda aca donde esta cada uno.
    li(c, s1, u32(one) + colision_por_distancia::posicion);
    li(c, s0, u32(other) + colision_por_distancia::posicion);
    return meeting.run();
}

struct ObjectClash : TouchCall {
    static constexpr OriginalFrame kFrame{560u, 0u, 4u};
    enum Level : std::uint32_t { kEnded = 0u, kWeak = 1u, kMedium = 2u, kStrong = 3u, kStrongest = 4u };
    // Donde arma cada nivel la matriz para llevar el golpe al punto de contacto, y sus retornos.
    struct Placing {
        std::uint32_t turn, offset, offset_copy, matrix, contact, built;  // en la pila
        std::uint32_t backs[8];
    };
    static constexpr Placing kPlaceWeak{240u, 304u, 320u, 336u, 480u, 496u, {0x0028AF70u, 0x0028AF7Cu, 0x0028AF84u, 0x0028AF94u, 0x0028AFA4u, 0x0028AFB0u, 0x0028AFBCu, 0x0028AFC8u}};
    static constexpr Placing kPlaceMedium{80u, 144u, 160u, 176u, 400u, 416u, {0x0028B0A0u, 0x0028B0ACu, 0x0028B0B4u, 0x0028B0C4u, 0x0028B0D4u, 0x0028B0E0u, 0x0028B0ECu, 0x0028B0F8u}};

    std::uint32_t frame;
    std::uint64_t &table = c.r[s3].d[0], &self = c.r[s2].d[0], &other = c.r[s1].d[0];
    std::uint64_t &spent = c.r[s0].d[0];      // el resultado
    std::uint64_t &translation = c.r[s3].d[0];  // al llevarlo al punto de contacto, que ya no usa la tabla

    std::uint32_t half() const { return u32(answer()) & 0xFFFFu; }
    bool strike(std::uint32_t back, int cycles = 5) { return ask(cycles, method(self, kTouchMethodStrike), back, self, 1); }
    bool ask_level(std::uint64_t object, std::uint32_t back) { return ask(4, method(object, kTouchMethodLevel), back, object); }
    // Le anota al otro contra que nivel choco.
    bool mark_other(std::uint32_t mark, std::uint32_t back_get, std::uint32_t back_set) {
        return ask(4, method(other, kTouchMethodGetFlags), back_get, other) && ask(7, method(other, kTouchMethodSetFlags), back_set, other, half() | mark);
    }
    // Si hay que hacerlo, lo lleva a donde se tocaron: ahi, sin girar, mas su desplazamiento.
    bool place_at_contact(std::uint32_t back, const Placing &at) {
        if (!ask(4, method(self, kTouchMethodStops), back, self)) return false;
        cost(c, 2);
        if (answer() == 0u) return true;
        g.copy128(u32(self) + objeto_golpe::punto_contacto, frame + at.contact, v0);
        if (!ask(10, fn::object_init_once_and_copy_mat4_001E4230, at.backs[0], frame + at.built, frame + at.contact)) return false;
        if (!ask(3, fn::mat4_copy_00137CA0, at.backs[1], frame + at.matrix, frame + at.built)) return false;
        if (!ask(2, fn::get_address_at_offset_48_00145530, at.backs[2], frame + at.matrix)) return false;
        translation = answer();
        if (!ask(4, fn::mat4_copy_without_translation_001FD0E0, at.backs[3], frame + at.turn, frame + at.matrix)) return false;
        if (!ask(4, fn::vec4_transform_mat4_003239D0, at.backs[4], frame + at.offset, u32(self) + objeto_golpe::desplazamiento_efecto, frame + at.turn)) return false;
        if (!ask(3, fn::vec4_copy_001FD0B0, at.backs[5], frame + at.offset_copy, frame + at.offset)) return false;
        if (!ask(3, fn::op_vec3_add_in_place_001FD070, at.backs[6], translation, answer())) return false;
        return ask(3, fn::object_set_matrix_and_notify_001FD020, at.backs[7], self, frame + at.matrix);
    }

    bool against_ended() {
        cost(c, 2);
        if (!strike(0x0028AECCu, 4) || !mark_other(1u, 0x0028AEDCu, 0x0028AEF8u)) return false;
        spent = 1u;
        cost(c, 2);
        return true;
    }
    bool as_weak() {
        if (!ask_level(other, 0x0028AF10u)) return false;
        cost(c, 3);
        if (half() > kEnded && !strike(0x0028AF30u)) return false;
        if (!place_at_contact(0x0028AF40u, kPlaceWeak) || !mark_other(2u, 0x0028AFD8u, 0x0028AFF4u)) return false;
        cost(c, 2);
        return true;
    }
    bool as_medium() {
        if (!ask_level(other, 0x0028B00Cu)) return false;
        cost(c, 4);
        if (half() >= kMedium && !strike(0x0028B030u)) return false;
        if (!ask_level(other, 0x0028B040u)) return false;
        cost(c, 4);
        if (half() == kMedium && !ask(4, fn::collision_set_midpoint_contact_if_parallel_motion_0028ABE0, 0x0028B060u, table, self, other)) return false;
        if (!place_at_contact(0x0028B070u, kPlaceMedium) || !mark_other(4u, 0x0028B108u, 0x0028B124u)) return false;
        cost(c, 2);
        return true;
    }
    bool as_strong() {
        if (!ask_level(other, 0x0028B13Cu)) return false;
        cost(c, 4);
        if (half() >= kStrongest) {
            if (!strike(0x0028B160u)) return false;
            spent = 1u;
            cost(c, 1);
        }
        if (!mark_other(8u, 0x0028B174u, 0x0028B190u)) return false;
        cost(c, 2);
        return true;
    }
    bool resolve() {
        if (!ask(14, method(self, kTouchMethodLevel), 0x0028AE78u, self)) return false;
        switch (half()) {
        case kStrongest: cost(c, 4); return mark_other(16u, 0x0028B1A8u, 0x0028B1C4u);
        case kStrong: cost(c, 7); return as_strong();
        case kMedium: cost(c, 10); return as_medium();
        case kWeak: cost(c, 13); return as_weak();
        case kEnded: cost(c, 13); return against_ended();
        default:
            leave_in_v1(c, half());
            cost(c, 16);
            return true;
        }
    }
};

// collision_resolve_object_clash_by_level_0028AE40(a0 = tabla, a1 = un golpe, a2 = el otro) -> v0: lo que le pasa al primero cuando chocan, segun su nivel: pierde (metodo +32) contra uno
// de nivel igual o mayor (el de nivel 3, solo contra 4 o mas), y al otro le queda anotado contra que nivel choco. Los de nivel 1 y 2 se llevan ademas al punto de contacto. Devuelve 1 si quien llama (ContactSweep) tiene que
// gastarlo: el de nivel 0 siempre, y el de nivel 3 contra uno de 4 o mas. ContactSweep la llama dos veces, una por cada uno.
// MOD-HOOK: quien le gana a quien cuando chocan dos tecnicas: las comparaciones de as_weak, as_medium y as_strong.
bool collision_resolve_object_clash_by_level_0028AE40(Cpu &c, std::uint32_t depth) {
    const std::uint64_t table = c.r[a0].d[0], self = c.r[a1].d[0], other = c.r[a2].d[0];
    ObjectClash clash{{{&c, depth}}, ObjectClash::kFrame.open(c)};
    clash.table = table;
    clash.self = self;
    clash.other = other;
    clash.spent = 0u;
    if (!clash.resolve()) return true;
    c.r[v0].d[0] = clash.spent;
    cost(c, 8);
    return ObjectClash::kFrame.close(c);
}

// ---- Contra un golpe cuadrado (lote 11) ----

struct SquareBuild : TouchCall {
    static constexpr OriginalFrame kFrame{272u, 16u, 3u};
    static constexpr std::uint32_t kOldF20 = 0u, kOldF21 = 4u;  // en la pila
    static constexpr std::uint32_t kCorners = 3u;
    // En la pila, de cada punta: donde esta sin girar, girada, una copia y ya en su lugar.
    static constexpr std::uint32_t kFlat[kCorners] = {176u, 128u, 80u}, kTurned[kCorners] = {192u, 144u, 96u}, kCopy[kCorners] = {208u, 160u, 112u}, kPlaced[kCorners] = {256u, 240u, 224u};
    static constexpr std::uint32_t kBacks[kCorners] = {0x0028C364u, 0x0028C3D4u, 0x0028C444u};

    std::uint32_t frame;
    std::uint64_t &square = c.r[s1].d[0], &center = c.r[s0].d[0], &matrix = c.r[s2].d[0];
    std::uint32_t &half_side = c.f[21], &minus_half = c.f[20];

    void place(std::uint32_t corner) {
        g.copy128(frame + kTurned[corner], frame + kCopy[corner], v0);
        for (const std::uint32_t axis : {8u, 4u, 0u}) st32(frame + kPlaced[corner] + axis, add(c, Float{ld32(u32(center) + axis)}, Float{ld32(frame + kCopy[corner] + axis)}).bits);
        st32(frame + kPlaced[corner] + 12u, kOne.bits);
    }
    bool run() {
        for (std::uint32_t corner = 0u; corner < kCorners; ++corner) {
            const std::uint32_t flat = frame + kFlat[corner];
            st32(flat, corner == 1u ? half_side : minus_half);
            st32(flat + 4u, corner == 2u ? half_side : minus_half);
            st32(flat + 8u, 0u);
            st32(flat + 12u, kOne.bits);
            if (!ask(corner == 0u ? 21 : 28, fn::vec4_transform_mat4_003239D0, kBacks[corner], frame + kTurned[corner], flat, matrix)) return true;
            place(corner);
        }
        const std::uint32_t out = u32(square), normal = out + caja_colision_puntos::normal_caja;
        store_origin(out);  // esta y las del bucle se pisan al final; se conservan porque otro hilo las puede ver en el corte. Si falta esta primera, override_check.cpp no lo ve
        cost(c, 31);
        for (std::uint32_t corner = out + caja_colision_puntos::vertice_segundo; corner < normal; corner += 16u) {
            store_origin(corner);
            cost(c, 8);
            // Si se corta, la traduccion sigue con la punta que viene, la normal y el 1.
            li(c, a1, corner + 16u);
            li(c, v1, normal);
            li(c, a0, kOne.bits);
            if (corner + 16u < normal && cut_point(c, 0x0028C4C0u)) return true;
        }
        store_origin(normal);
        for (std::uint32_t corner = 0u; corner < kCorners; ++corner) g.copy128(frame + kPlaced[corner], out + 16u * corner, v1);
        if (!ask(13, fn::math_build_box_frame_from_cross_00147510, 0x0028C514u, square)) return true;
        c.f[20] = ld32(frame + kOldF20);
        c.f[21] = ld32(frame + kOldF21);
        cost(c, 8);
        return kFrame.close(c);
    }
};

// collision_build_oriented_quad_from_matrix_0028C310(a0 = caja_colision_puntos, a1 no se usa, a2 = el centro, a3 = matriz, f12 = medio lado): arma un cuadrado alrededor del centro,
// acostado en el plano x-y de la matriz: tres de sus puntas, (-, -), (+, -) y (-, +). Los ejes y la normal los saca math_build_box_frame_from_cross_00147510.
bool collision_build_oriented_quad_from_matrix_0028C310(Cpu &c, std::uint32_t depth) {
    const std::uint64_t square = c.r[a0].d[0], center = c.r[a2].d[0], matrix = c.r[a3].d[0];
    SquareBuild build{{{&c, depth}}, SquareBuild::kFrame.open(c)};
    st32(build.frame + SquareBuild::kOldF20, c.f[20]);
    st32(build.frame + SquareBuild::kOldF21, c.f[21]);
    build.square = square;
    build.center = center;
    build.matrix = matrix;
    build.half_side = c.f[12];
    build.minus_half = negated(Float{c.f[12]}).bits;
    return build.run();
}

// Un objeto contra otro que pega con un cuadrado: el que lleva parado en su matriz, con su radio como medio lado.
struct SquareTest : TouchCall {
    struct Returns {
        std::uint32_t refresh[4], identity, copied, corner, cleared, turn, built;
    };
    static constexpr std::uint32_t kOldF20 = 0u, kMatrix = 64u, kPoint = 128u;  // en la pila
    static constexpr std::uint32_t kTurn = 64u, kCenter = 128u, kSquare = 144u;  // en la pila, desde `whole`

    std::uint32_t frame;
    std::uint32_t whole;  // en la pila: la matriz del otro, y despues sin la posicion, su centro y el cuadrado
    std::uint64_t &self = c.r[s1].d[0], &other = c.r[s0].d[0];
    std::uint32_t &half_side = c.f[20];

    void open(std::uint64_t one, std::uint64_t two) {
        st32(frame + kOldF20, c.f[20]);
        self = one;
        other = two;
    }
    bool build_square(const Returns &at) {
        if (!refresh_pair(self, other, 10, at.refresh)) return false;
        half_side = ld32(u32(other) + colision_por_distancia::radio);
        if (!ask(3, fn::mat4_set_identity_00322CE0, at.identity, whole)) return false;
        copy_matrix(g, u32(other) + objeto_golpe::matriz_primera, whole, {v0, v0, v0, v0});
        if (!ask(11, fn::mat4_copy_00137CA0, at.copied, frame + kMatrix, whole)) return false;
        if (!ask(2, fn::get_address_at_offset_48_00145530, at.corner, frame + kMatrix)) return false;
        if (!ask(2, fn::vec4_set_origin_00145500, at.cleared, answer())) return false;
        if (!ask(3, fn::mat4_copy_00137CA0, at.turn, whole + kTurn, frame + kMatrix)) return false;
        g.copy128(u32(other) + colision_por_distancia::posicion, whole + kCenter, v0);
        return ask(13, fn::collision_build_oriented_quad_from_matrix_0028C310, at.built, whole + kSquare, self, whole + kCenter, whole + kTurn, Float{half_side});
    }
    bool finish(const OriginalFrame &kept) {
        c.f[20] = ld32(frame + kOldF20);
        cost(c, 7);
        return kept.close(c);
    }
};

// collision_test_sphere_against_oriented_quad_0028BF00(a0 = quien prueba, a1 = el del cuadrado) -> v0: se tocan la esfera de a0 y el cuadrado de a1? El punto queda en a0.
bool collision_test_sphere_against_oriented_quad_0028BF00(Cpu &c, std::uint32_t depth) {
    static constexpr OriginalFrame kFrame{352u, 16u, 2u};
    static constexpr SquareTest::Returns kReturns{{0x0028BF28u, 0x0028BF38u, 0x0028BF48u, 0x0028BF58u}, 0x0028BF64u, 0x0028BF90u, 0x0028BF98u, 0x0028BFA0u, 0x0028BFACu, 0x0028BFE0u};
    const std::uint64_t one = c.r[a0].d[0], two = c.r[a1].d[0];
    const std::uint32_t frame = kFrame.open(c);
    SquareTest test{{{&c, depth}}, frame, frame + 144u};
    test.open(one, two);
    if (!test.build_square(kReturns)) return true;
    const std::uint32_t self = u32(test.self), sphere = frame + SquareTest::kPoint;
    test.g.copy128(self + colision_por_distancia::posicion, sphere, v0);
    if (!test.ask(12, fn::test_or_transform_001467C0, 0x0028C010u, test.whole + SquareTest::kSquare, sphere, self + objeto_golpe::punto_contacto, Float{ld32(self + colision_por_distancia::radio)})) return true;
    c.r[v0].d[0] = test.answer() & 0xFFu;
    return test.finish(kFrame);
}

// collision_test_swept_point_against_oriented_quad_0028C0F0(a0 = quien prueba, a1 = el del cuadrado) -> v0: el punto de a0 atraveso en este cuadro el cuadrado de a1? Si es asi, los dos
// se quedan con el punto. El radio de a0 no cuenta.
bool collision_test_swept_point_against_oriented_quad_0028C0F0(Cpu &c, std::uint32_t depth) {
    static constexpr OriginalFrame kFrame{368u, 16u, 2u};
    static constexpr SquareTest::Returns kReturns{{0x0028C118u, 0x0028C128u, 0x0028C138u, 0x0028C148u}, 0x0028C154u, 0x0028C180u, 0x0028C188u, 0x0028C190u, 0x0028C19Cu, 0x0028C1D0u};
    static constexpr std::uint32_t kBefore = 144u;  // en la pila: donde estaba
    const std::uint64_t one = c.r[a0].d[0], two = c.r[a1].d[0];
    const std::uint32_t frame = kFrame.open(c);
    SquareTest test{{{&c, depth}}, frame, frame + 160u};
    test.open(one, two);
    if (!test.build_square(kReturns)) return true;
    const std::uint32_t self = u32(test.self), now = frame + SquareTest::kPoint, before = frame + kBefore, touched = self + objeto_golpe::punto_contacto;
    test.g.copy128(self + colision_por_distancia::posicion, now, v0);
    test.g.copy128(self + objeto_golpe::posicion_anterior, before, v0);
    if (!test.ask(19, fn::test_or_transform_00146E10, 0x0028C21Cu, test.whole + SquareTest::kSquare, before, now, touched, 0)) return true;
    c.r[v0].d[0] = test.answer() & 0xFFu;
    cost(c, 3);
    if (test.answer() != 0u) {
        test.g.copy128(touched, u32(test.other) + objeto_golpe::punto_contacto, v1);
        cost(c, 3);
        if (cut_point(c, 0x0028C228u)) return true;
    }
    return test.finish(kFrame);
}

// ---- Esferas (lote 11) ----

// Una esfera contra un segmento con grosor: de donde estaba (o la otra punta) a donde esta uno de los dos.
struct SegmentTest : TouchCall {
    static constexpr OriginalFrame kFrame{128u, 0u, 2u};
    static constexpr std::uint32_t kSphere = 48u, kNow = 64u, kBefore = 80u, kSegment = 96u;  // en la pila

    std::uint32_t frame;
    std::uint64_t &self = c.r[s1].d[0], &other = c.r[s0].d[0];

    // El punto queda en `self`. La traduccion pone antes los dos extremos en (0, 0, 0, 1), con un corte que no se alcanza: son solo dos.
    bool ask_touch(std::uint64_t segment_of, std::uint64_t sphere_of, std::uint32_t back) {
        g.copy128(u32(segment_of) + colision_por_distancia::posicion, frame + kNow, v0);
        g.copy128(u32(segment_of) + colision_por_distancia::extremo_segmento, frame + kBefore, v0);
        g.copy128(frame + kBefore, frame + kSegment, v0);
        g.copy128(frame + kNow, frame + kSegment + 16u, v0);
        g.copy128(u32(sphere_of) + colision_por_distancia::posicion, frame + kSphere, v0);
        const Float reach = add(c, Float{ld32(u32(self) + colision_por_distancia::radio)}, Float{ld32(u32(other) + colision_por_distancia::radio)});
        return ask(43, fn::math_test_sphere_against_segment_00147610, back, frame + kSegment, frame + kSphere, u32(self) + colision_por_distancia::punto_resultado, reach);
    }
};

// collision_test_swept_sphere_against_sphere_0028C540(a0 = quien prueba, a1 = el otro) -> v0: a0, que en este cuadro fue de un lugar a otro, toco a a1? Los dos se quedan con el punto,
// lo hayan hecho o no.
bool collision_test_swept_sphere_against_sphere_0028C540(Cpu &c, std::uint32_t depth) {
    const std::uint64_t one = c.r[a0].d[0], two = c.r[a1].d[0];
    SegmentTest test{{{&c, depth}}, SegmentTest::kFrame.open(c)};
    test.self = one;
    test.other = two;
    if (!test.refresh_pair(one, two, 9, {0x0028C564u, 0x0028C574u, 0x0028C584u, 0x0028C594u}) || !test.ask_touch(one, two, 0x0028C640u)) return true;
    test.g.copy128(u32(one) + objeto_golpe::punto_contacto, u32(two) + objeto_golpe::punto_contacto, v1);
    c.r[v0].d[0] = test.answer() & 0xFFu;
    cost(c, 8);
    return SegmentTest::kFrame.close(c);
}

// collision_test_sphere_against_capsule_0028C6C0(a0 = una esfera, a1 = una capsula) -> v0: se tocan? El punto queda en a0.
bool collision_test_sphere_against_capsule_0028C6C0(Cpu &c, std::uint32_t depth) {
    const std::uint64_t sphere = c.r[a0].d[0], capsule = c.r[a1].d[0];
    SegmentTest test{{{&c, depth}}, SegmentTest::kFrame.open(c)};
    test.self = sphere;
    test.other = capsule;
    if (!test.refresh_pair(sphere, capsule, 9, {0x0028C6E4u, 0x0028C6F4u, 0x0028C704u, 0x0028C714u}) || !test.ask_touch(capsule, sphere, 0x0028C7C0u)) return true;
    c.r[v0].d[0] = test.answer() & 0xFFu;
    cost(c, 6);
    return SegmentTest::kFrame.close(c);
}

// Un golpe suelto contra la parte que le ofrece el otro (metodo +20): primero las dos esferas y, si no se tocan, la esfera contra la capsula.
struct PartTest : TouchCall {
    static constexpr OriginalFrame kFrame{144u, 0u, 3u};
    static constexpr std::uint32_t kMiddleAt = 64u;                                    // en la pila
    // Antes de gp: la cuarta componente del punto de contacto (1,0 las dos), una para cada funcion.
    static constexpr std::uint32_t kPointWFirst = gp_::punto_contacto_w_golpe, kPointWThen = gp_::punto_contacto_w_parte;

    // Se tocan las dos esferas: el punto medio entre el otro y quien prueba queda en `keeper`.
    bool touch_at_middle(std::uint64_t self, std::uint64_t other, const std::uint64_t &keeper, std::uint32_t point_w, std::uint32_t back) {
        const std::uint32_t at = reg(c, sp) + kMiddleAt;
        if (!ask_middle(at, u32(other), u32(self), back)) return false;
        const std::uint32_t point = u32(keeper) + objeto_golpe::punto_contacto;
        g.copy128(at + kMiddle, point, v1);
        const Float w{ld32(reg(c, gp) - point_w)};
        st32(point + 12u, w.bits);
        leave_in_f0(c, w);
        c.r[v0].d[0] = 1u;
        cost(c, 12);
        return true;
    }
    bool no_part() {  // y v0 queda en 0, como contesto el metodo
        cost(c, 7);
        return kFrame.close(c);
    }
    bool ask_capsule(std::uint64_t sphere, std::uint64_t capsule, std::uint32_t back) {
        if (!ask(3, fn::collision_test_sphere_against_capsule_0028C6C0, back, sphere, capsule)) return false;
        cost(c, 7);
        return true;
    }
};

// collision_sphere_check_first_divides_vec4_0028C7E0(a0 = quien prueba, a1 = el otro) -> v0: a0 toca la parte de a1? El punto queda en a0 si se tocan las esferas y en la parte si solo la
// toca la capsula. Si a0 ya choco contra algo de nivel 4 o mas (marca 16), va directo a la capsula.
bool collision_sphere_check_first_divides_vec4_0028C7E0(Cpu &c, std::uint32_t depth) {
    constexpr std::uint32_t kMetStrongest = 16u;
    PartTest test{{{&c, depth}}};
    std::uint64_t &self = c.r[s0].d[0], &part = c.r[s1].d[0], &other = c.r[s2].d[0];
    const std::uint64_t one = c.r[a0].d[0], two = c.r[a1].d[0];
    PartTest::kFrame.open(c);
    self = one;
    other = two;
    if (!test.ask(11, test.method(other, kTouchMethodPart), 0x0028C80Cu, other)) return true;
    part = test.answer();
    cost(c, 3);
    if (part == 0u) return test.no_part();
    if (!test.ask(4, test.method(self, kTouchMethodGetFlags), 0x0028C828u, self)) return true;
    cost(c, 4);
    if ((test.answer() & kMetStrongest) == 0u) {
        if (!test.ask(3, fn::vec3_sq_distance_less_than_sq_sum_of_f144_0016AE70, 0x0028C844u, part, self)) return true;
        cost(c, 2);
        if (test.answer() != 0u) {
            if (!test.touch_at_middle(self, other, self, PartTest::kPointWFirst, 0x0028C8C8u)) return true;
            return PartTest::kFrame.close(c);
        }
    }
    if (!test.ask_capsule(part, self, 0x0028C8ECu)) return true;
    return PartTest::kFrame.close(c);
}

// collision_sphere_check_then_divide_vec4_0028C910(a0 = quien prueba, a1 = el otro) -> v0: lo mismo al reves: la esfera es a0 y la capsula, la parte de a1. El punto queda en la parte si
// se tocan las esferas y en a0 si solo la toca la capsula.
bool collision_sphere_check_then_divide_vec4_0028C910(Cpu &c, std::uint32_t depth) {
    PartTest test{{{&c, depth}}};
    std::uint64_t &part = c.r[s0].d[0], &other = c.r[s1].d[0], &self = c.r[s2].d[0];
    const std::uint64_t one = c.r[a0].d[0], two = c.r[a1].d[0];
    PartTest::kFrame.open(c);
    self = one;
    other = two;
    if (!test.ask(11, test.method(other, kTouchMethodPart), 0x0028C93Cu, other)) return true;
    part = test.answer();
    cost(c, 3);
    if (part == 0u) return test.no_part();
    if (!test.ask(3, fn::vec3_sq_distance_less_than_sq_sum_of_f144_0016AE70, 0x0028C954u, self, part)) return true;
    cost(c, 2);
    const bool came_back = test.answer() == 0u ? test.ask_capsule(self, part, 0x0028C968u) : test.touch_at_middle(self, other, part, PartTest::kPointWThen, 0x0028C9ECu);
    if (!came_back) return true;
    return PartTest::kFrame.close(c);
}

// ---- La tabla de objetos que pegan (lote 11) ----

constexpr std::uint32_t kHitTableRound = 8u, kHitTableRounds = kHitTablePlaces / kHitTableRound;  // el original la vacia de a ocho

// effect_table_find_max_half_436_0028B1F0(a0 = la tabla) -> v0: el nivel mas alto (con signo) de los golpes sueltos encendidos que pegan, o -1. Si llega a 2 justo
// deja de buscar, aunque despues haya uno de mas. No distingue equipos: `ai_cpu` le pasa el contrario en a1 y no lo mira.
bool effect_table_find_max_half_436_0028B1F0(Cpu &c) {
    constexpr std::uint32_t kHits = 1u, kOnlyHits = 2u;         // de objeto_golpe::clase
    constexpr std::uint32_t kLevel = objeto_golpe::estado_ataque + 68u;
    constexpr i32 kEnough = 2;
    const std::uint32_t table = argument(c, 0);
    i32 best = -1;
    cost(c, 5);
    for (std::uint32_t place = 0u;;) {
        const std::uint32_t object = ld32(table + 4u * place);
        leave_in_v1(c, word(object));
        cost(c, 6);
        bool counts = object != 0u;
        if (counts) {
            counts = ld8(object + objeto_golpe::efecto_activo) != 0u;
            cost(c, 3);
        }
        if (counts) {
            const std::uint32_t kind = ld16(object + objeto_golpe::clase);
            counts = kind == kHits || kind == kOnlyHits;
            cost(c, kind == kHits ? 5 : kind == kOnlyHits ? 7 : 8);
        }
        if (counts) {
            counts = ld8(object + objeto_golpe::bandera_ataque_activo) != 0u;
            cost(c, 3);
        }
        if (counts) {
            const i32 level = i16(ld16(object + kLevel));
            leave_in_v1(c, word(u32(best)));
            cost(c, 6);
            if (best < level) {
                best = level;
                cost(c, 2);
                if (level == kEnough) {
                    cost(c, 4);
                    return return_word(c, u32(best));
                }
            }
        }
        cost(c, 5);
        if (++place == kHitTablePlaces) break;
        // Si se corta, la traduccion sigue con el lugar que viene, el mejor hasta ahora y los valores que compara.
        li(c, t1, place);
        li(c, t2, u32(best));
        li(c, a1, kOnlyHits);
        li(c, a2, 1u);
        li(c, a3, kHits);
        if (cut_point(c, 0x0028B204u)) return true;
    }
    cost(c, 3);
    return return_word(c, u32(best));
}

// effect_table_clear_half_508_0028BCA0(a0 = la tabla): ninguno tiene ya un contacto pendiente.
bool effect_table_clear_half_508_0028BCA0(Cpu &c) {
    const std::uint32_t table = argument(c, 0);
    cost(c, 1);
    for (std::uint32_t place = 0u;;) {
        const std::uint32_t object = ld32(table + 4u * place);
        if (object != 0u) st16(object + objeto_golpe::contacto_pendiente, 0u);
        cost(c, object != 0u ? 12 : 11);
        if (++place == kHitTablePlaces) break;
        li(c, a1, place);  // por donde sigue la traduccion si se corta
        if (cut_point(c, 0x0028BCA4u)) return true;
    }
    leave_in_v1(c, 0u);
    cost(c, 2);
    return return_nothing(c);
}

// Vacia la tabla. Deja en v1 la direccion de los dos ultimos lugares. `counter`: donde lleva la traduccion el lugar, por si se corta en `resume`.
bool empty_hit_table(Cpu &c, Reg counter, std::uint32_t resume) {
    const std::uint32_t table = argument(c, 0);
    std::uint32_t place = 0u;
    cost(c, 1);
    for (std::uint32_t round = 1u;; ++round) {
        for (std::uint32_t i = 0u; i < kHitTableRound; ++i) st32(table + 4u * place++, 0u);
        cost(c, 15);
        if (round == kHitTableRounds) break;
        li(c, counter, place);
        if (cut_point(c, resume)) return false;
    }
    leave_in_v1(c, word(table + 4u * place));
    for (; place < kHitTablePlaces; ++place) st32(table + 4u * place, 0u);
    st16(table + kHitTableCount, 0u);
    cost(c, 6);
    return true;
}

// effect_table_clear_all_and_count_0028BE40(a0 = la tabla): la vacia.
bool effect_table_clear_all_and_count_0028BE40(Cpu &c) {
    if (!empty_hit_table(c, a2, 0x0028BE44u)) return true;
    return return_nothing(c);
}

// effect_table_construct_clear_return_self_0028BEA0(a0 = la tabla) -> v0 = a0: el constructor, que la vacia.
bool effect_table_construct_clear_return_self_0028BEA0(Cpu &c) {
    if (!empty_hit_table(c, a1, 0x0028BEA4u)) return true;
    cost(c, 1);
    return return_self(c);
}

// ---- Las partes del cuerpo que pegan (lote 11) ----

// Un objeto_golpe por parte, en el modelo del luchador: son luchador::partes_golpeables vistas desde luchador::modelo.
constexpr std::uint32_t kBodyParts = 14u, kBodyPartBytes = 560u, kBodyPartsAt = luchador::partes_golpeables - luchador::modelo;
constexpr std::uint32_t body_part(std::uint32_t model, std::uint32_t part) { return model + kBodyPartsAt + kBodyPartBytes * part; }

// effect_entries_any_half_is_1_or_2_0028CC50(a0 = modelo) -> v0: alguna parte del cuerpo esta pegando? (objeto_golpe::clase 1 o 2; es luchador::tiene_golpe_activo)
bool effect_entries_any_half_is_1_or_2_0028CC50(Cpu &c) {
    constexpr std::uint32_t kHits = 1u, kOnlyHits = 2u;
    const std::uint32_t model = argument(c, 0);
    cost(c, 4);
    leave_in_v1(c, kOnlyHits);
    for (std::uint32_t part = 0u;;) {
        const std::uint32_t kind = ld16(body_part(model, part) + objeto_golpe::clase);
        cost(c, kind == kHits ? 12 : kind == kOnlyHits ? 14 : 16);
        if (kind == kHits || kind == kOnlyHits) {
            cost(c, 3);
            return return_unsigned(c, 1u);
        }
        cost(c, 5);
        if (++part == kBodyParts) break;
        li(c, t1, part);  // si se corta, la traduccion sigue con la parte que viene y los valores que compara
        li(c, a2, 1u);
        li(c, a3, kHits);
        if (cut_point(c, 0x0028CC60u)) return true;
    }
    cost(c, 4);
    return return_unsigned(c, 0u);
}

// effect_entries_release_ten_from_table_0028CE70(a0 = modelo, a1 = la tabla de objetos que pegan): saca de la tabla las diez partes del cuerpo que reciben golpes. Si alguna no estaba, el
// original escribe un 0 en la direccion 0 y la descuenta igual.
bool effect_entries_release_ten_from_table_0028CE70(Cpu &c) {
    constexpr std::uint32_t kReleased = 10u, kNoPlace = 0xFFFFu;
    constexpr std::uint32_t kPlace = 494u;  // de objeto_golpe: su lugar en la tabla
    const std::uint32_t model = argument(c, 0), table = argument(c, 1);
    cost(c, 2);
    li(c, a3, kNoPlace);  // esto y lo que sigue en registros: con lo que sigue la traduccion si se corta
    for (std::uint32_t part = 0u;;) {
        const std::uint32_t object = body_part(model, part);
        std::uint32_t found = 0u;
        cost(c, 10);
        for (std::uint32_t place = 0u;;) {
            const std::uint32_t at = table + 4u * place;
            cost(c, 6);
            if (ld32(at) == object) {
                found = at;
                cost(c, 2);
                break;
            }
            cost(c, 5);
            if (++place == kHitTablePlaces) {
                cost(c, 1);
                break;
            }
            li(c, t1, place);
            li(c, t3, part);
            li(c, a2, object);
            li(c, t0, object - kBodyPartsAt);
            if (cut_point(c, 0x0028CEA0u)) return true;
        }
        st32(found, 0u);
        st16(object + kPlace, u16(kNoPlace));
        st16(table + kHitTableCount, u16(ld16(table + kHitTableCount) - 1u));
        cost(c, 9);
        if (++part == kReleased) break;
        li(c, t3, part);
        if (cut_point(c, 0x0028CE78u)) return true;
    }
    leave_in_v1(c, 0u);
    cost(c, 2);
    return return_nothing(c);
}

// effect_entries_write_14_enable_bytes_0028D1E0(a0 = modelo, a1 = si o no, los 64 bits): enciende o apaga todas las partes.
bool effect_entries_write_14_enable_bytes_0028D1E0(Cpu &c) {
    const std::uint32_t model = argument(c, 0);
    const bool on = c.r[a1].d[0] != 0u;
    cost(c, 2);
    li(c, a3, 1u);  // para la traduccion, si se corta; tambien t0
    for (std::uint32_t part = 0u;;) {
        st8(body_part(model, part) + objeto_golpe::efecto_activo, on ? 1u : 0u);
        cost(c, on ? 16 : 15);
        if (++part == kBodyParts) break;
        li(c, t0, part);
        if (cut_point(c, 0x0028D1E8u)) return true;
    }
    leave_in_v1(c, 0u);
    cost(c, 2);
    return return_nothing(c);
}

// effect_entries_reset_14_blocks_0028D260(a0 = modelo): ninguna parte pega: solo reciben, sin contacto pendiente y con las reacciones de fabrica.
bool effect_entries_reset_14_blocks_0028D260(Cpu &c) {
    constexpr std::uint32_t kStandingCode = 498u, kAirCode = 500u;  // de objeto_golpe: la reaccion que deja al que toca, parado y en el aire
    constexpr std::uint32_t kRound = 7u;                            // el original va de a siete
    const std::uint32_t model = argument(c, 0);
    cost(c, 2);
    for (std::uint32_t part = 0u;;) {
        for (std::uint32_t i = 0u; i < kRound; ++i, ++part) {
            const std::uint32_t object = body_part(model, part);
            st16(object + objeto_golpe::clase, 0u);
            st16(object + objeto_golpe::contacto_pendiente, 0u);
            st16(object + kStandingCode, 0u);
            st16(object + kAirCode, 1u);
            st16(object + objeto_golpe::codigo_reaccion, 0u);
            st16(object + objeto_golpe::codigo_reaccion_aerea, 1u);
        }
        cost(c, 53);
        if (part == kBodyParts) break;
        li(c, t0, part);  // por donde sigue la traduccion si se corta
        li(c, a1, 1u);
        if (cut_point(c, 0x0028D268u)) return true;
    }
    leave_in_v1(c, 0u);
    cost(c, 2);
    return return_nothing(c);
}

}  // namespace clean
