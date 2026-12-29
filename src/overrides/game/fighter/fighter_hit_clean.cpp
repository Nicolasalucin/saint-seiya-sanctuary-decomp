// fighter: el golpe normal, en C++ comun (etapa 4). Lo incluye overrides_clean.cpp, despues de fighter_clean.cpp.
//
// No es una corrutina: si el hilo cambia en una llamada o en un corte, lo que falta lo hace la traduccion original (ver "Funciones que llaman a otras
// sin ser corrutinas" en fighter_clean.cpp). Por eso lo que sobrevive a una llamada esta en los registros y en la pila donde ella lo busca:
// son los campos de TakeHit, con nombre.
// Comprobacion: python tools/re/etapa4_check.py 2A5430 1D8620

namespace clean {

struct TakeHit {
    // Lugares del marco de pila (240 bytes).
    static constexpr OriginalFrame kFrame{240u, 16u, 5u};
    static constexpr std::uint32_t kDistance = 112u, kVictimPosition = 128u, kAttackerPosition = 144u, kAttack = 160u;
    // Efectos de estado que mira el golpe.
    static constexpr std::uint32_t kEffectReflect = 5u, kEffectRevive = 8u;
    static constexpr Float kMaxLifeOnRevive{f32(200.0f)};

    Guest g;
    Cpu &c = *g.c;
    std::uint32_t depth = g.depth;
    std::uint32_t frame = 0u;

    // Lo que sobrevive a las llamadas (y donde lo busca la traduccion).
    std::uint64_t &victim = c.r[s0].d[0];
    std::uint64_t &attack = c.r[s1].d[0];       // datos del ataque, mientras se copian
    std::uint64_t &time_over = c.r[s1].d[0];    // despues: 1 si el reloj llego a 0
    std::uint64_t &was_alive = c.r[s1].d[0];    // y al final: 1 si tenia vida antes del golpe
    std::uint64_t &variant = c.r[s1].d[0];      // variante del Big Bang Attack, mientras se lo busca
    std::uint64_t &attacker = c.r[s2].d[0];
    std::uint64_t &big_bang = c.r[s3].d[0];     // 1 si el golpe abre un Big Bang Attack
    std::uint64_t &loose_hit = c.r[s4].d[0];    // objeto_golpe de un golpe suelto; 0 si pego con el cuerpo
    std::uint32_t &damage = c.f[20];
    std::uint32_t &lying_time = c.f[21];

    std::uint32_t victim_status() const { return u32(victim) + luchador::estado; }
    std::uint32_t attacker_status() const { return u32(attacker) + luchador::estado; }
    template <class... A> bool call_game(std::uint32_t target, std::uint32_t back, A... values) {
        return clean::call_game(c, depth, target, back, values...);
    }
    bool returned_zero() const { return c.r[v0].d[0] == 0u; }
    Float returned_float() const { return Float{c.f[0]}; }
    // Corte despues de character_group: la traduccion sigue con el grupo (0) en v1 y el personaje en a0.
    bool cut_with_group_zero(std::uint32_t resume, std::uint32_t character) {
        leave_in_v1(c, 0u);
        c.r[a0].d[0] = character;
        return cut_point(c, resume);
    }
    bool has_life() { return !less_or_equal(c, g.read_float(u32(victim) + luchador::estado_vida), kZero); }

    // Los pasos del golpe. Cada uno devuelve false si hubo un corte: hay que salir sin tocar nada mas.

    // El que pego: la parte tocada lo tiene anotado.
    bool find_attacker(std::uint32_t part) {
        const FighterSlot slot = fighter_slot(c, g.read32(part + objeto_golpe::luchador_que_toco));
        g.cycles(22);
        if (!call_game(fn::team_get_fighter_raw_0028A550, 0x002A5488u, slot.team, slot.index)) return false;
        attacker = c.r[v0].d[0];
        return true;
    }

    // Copia los datos del ataque a la pila: los de un golpe suelto van en el propio golpe; los del cuerpo a cuerpo, en el estado del atacante.
    bool copy_attack() {
        attack = word(loose_hit != 0u ? u32(loose_hit) + objeto_golpe::estado_ataque : attacker_status());
        g.cycles(loose_hit != 0u ? 4 : 3);
        return clean::copy_attack(c, depth, u32(attack), frame + kAttack, 0x002A54E8u);
    }

    // La formula del danio, por un factor mas para victimas con id 24 a 28.
    bool compute_damage() {
        const Float base = g.read_float(frame + kAttack + estado_luchador::ataque_danio);
        if (!call_game(fn::fighter_compute_damage_002A5AF0, 0x002A5540u, attacker, victim, base)) return false;
        damage = returned_float().bits;

        const std::uint32_t character = g.read16(u32(victim) + luchador::id_personaje);
        g.cycles(4);
        const std::uint32_t group = character_group(c, character);
        if (group == 0u && cut_with_group_zero(0x002A5568u, character)) return false;
        g.cycles(3);
        if (group == 0u) {
            g.cycles(2);
            if (!call_game(fn::is_u16_value_below_24_001D8690, 0x002A5710u, character)) return false;
            const bool ordinary = (c.r[v0].d[0] & 0xFFu) != 0u;
            g.cycles(3);
            if (!ordinary) {
                damage = g.mul(Float{damage}, g.read_float(dato::factor_46fad0)).bits;
                g.cycles(4);
            }
            if (cut_point(c, 0x002A5574u)) return false;
        }
        return true;
    }

    // Tiempo que la victima pasara tendida si cae: crece con el danio y, cuerpo a cuerpo, con la distancia. Se acumula entre golpes mientras no
    // este ya en el suelo.
    bool add_lying_time() {
        lying_time = g.mul(Float{damage}, g.read_float(dato::tiempo_tendido_por_danio)).bits;
        g.cycles(4);
        if (loose_hit == 0u) {
            constexpr std::uint32_t kPositionInNode = 48u;  // cuarta fila de la matriz
            const std::uint32_t from = frame + kVictimPosition, to = frame + kAttackerPosition, difference = frame + kDistance;
            g.copy128(g.read32(u32(victim) + luchador::puntero_nodo) + kPositionInNode, from, v1);
            g.copy128(g.read32(u32(attacker) + luchador::puntero_nodo) + kPositionInNode, to, v0);
            for (const std::uint32_t axis : {0u, 4u, 8u}) g.write_float(difference + axis, g.sub(g.read_float(to + axis), g.read_float(from + axis)));
            g.write_float(difference + 12u, kOne);
            g.cycles(30);
            if (!call_game(fn::vec3_length_00323E30, 0x002A57A4u, difference)) return false;
            lying_time = g.mul_add(Float{lying_time}, returned_float(), g.read_float(dato::tiempo_tendido_por_distancia)).bits;
            g.cycles(7);
            if (cut_point(c, 0x002A5584u)) return false;
        }

        const bool lying = g.read16(reg(c, gp) - gp_::valor_estado_tendido) == g.read16(u32(victim) + luchador::estado_accion);
        g.cycles(4);
        if (lying) return true;
        const std::uint32_t total_at = u32(victim) + luchador::tiempo_tendido;
        const Float limit = g.read_float(dato::tiempo_tendido_maximo);
        const Float total = g.add(g.read_float(total_at), Float{lying_time});
        g.write_float(total_at, total);
        g.cycles(9);
        if (!less_or_equal(c, total, limit)) {
            g.write_float(total_at, limit);
            g.cycles(2);
            if (cut_point(c, 0x002A57E4u)) return false;
        }
        g.cycles(6);
        if (less(c, g.read_float(total_at), kZero)) {
            g.write_float(total_at, kZero);
            g.cycles(2);
        }
        return !cut_point(c, 0x002A5594u);
    }

    // Un golpe cuerpo a cuerpo de un personaje jugable (id menor que 29) puede abrir su Big Bang Attack. big_bang queda en 1 si lo abre.
    bool look_for_big_bang() {
        big_bang = 0u;
        g.cycles(2);
        if (loose_hit != 0u) return true;
        g.cycles(2);
        if (!call_game(fn::value_u16_equals_one_0027F910, 0x002A5814u, current_combat(c))) return false;
        g.cycles(2);
        if (!returned_zero()) {
            const std::uint32_t character = g.read16(u32(attacker) + luchador::id_personaje);
            g.cycles(4);
            const std::uint32_t group = character_group(c, character);
            if (group == 0u && cut_with_group_zero(0x002A5844u, character)) return false;
            g.cycles(3);
            if (group == 0u) {
                const bool opens = g.read16(u32(attacker) + luchador::bba_al_impactar) != kNoBigBang;
                g.cycles(4);
                if (opens) {
                    if (!connect_big_bang()) return false;
                    g.cycles(2);
                    if (big_bang != 0u) {
                        g.write_float(u32(victim) + luchador::tiempo_tendido, kZero);
                        g.cycles(2);
                    }
                }
            }
        }
        return !cut_point(c, 0x002A559Cu);
    }

    // Anota en la victima quien le abre el Big Bang Attack, cual y con cuanto danio. Si los dos lo abren a la vez, ninguno conecta: tiembla la
    // camara y el tiempo se frena.
    bool connect_big_bang() {
        constexpr std::uint32_t kDamagesPerCharacter = 7u;  // el del ataque base y uno por variante
        const std::uint32_t character = g.read16(u32(attacker) + luchador::id_personaje);
        const auto note = [&](std::uint32_t which) {
            g.write32(u32(victim) + luchador::bba_atacante, u32(attacker));
            g.write16(u32(victim) + luchador::bba_recibido, which);
        };
        const auto note_damage = [&](std::uint32_t column) {
            const std::uint32_t base_character = u32(c.r[v0].d[0] & 0xFFFFu);  // lo que devolvio map_variant_character_id_to_base
            const Float amount = g.read_float(dato::danio_bba_por_personaje + 4u * (base_character * kDamagesPerCharacter + column));
            g.write_float(u32(victim) + luchador::bba_danio, amount);
            leave_in_f0(c, amount);
            big_bang = 1u;
        };

        const std::uint32_t requested = g.read16(u32(attacker) + luchador::bba_al_impactar);
        g.cycles(3);
        if (requested != 0u) {
            note(requested);
            g.cycles(4);
            if (!call_game(fn::map_variant_character_id_to_base_001D8740, 0x002A595Cu, character)) return false;
            note_damage(0u);
            g.cycles(11);
            return !cut_point(c, 0x002A58F4u);
        }

        const bool clash = g.read8(u32(victim) + luchador::chocan_bba) != 0u;
        g.cycles(3);
        if (clash) {
            g.cycles(7);
            if (!call_game(fn::fight_camera_shake_00288D30, 0x002A5928u, current_combat(c) + combate::camara_pelea,
                           g.read_float(dato::choque_bba_temblor_amplitud), g.read_float(dato::choque_bba_temblor_caida)))
                return false;
            g.cycles(7);
            if (!call_game(fn::time_scale_start_0013EF70, 0x002A5944u, current_combat(c) + combate::control_escala_tiempo,
                           g.read_float(dato::choque_bba_freno_duracion), g.read_float(dato::choque_bba_freno_escala)))
                return false;
            g.cycles(2);
            return !cut_point(c, 0x002A58F4u);
        }

        const std::int32_t chosen = i16(g.read16(u32(attacker) + luchador::bba_variante));  // negativo: ninguna
        g.cycles(8);
        if (less(c, Guest::from_int(u32(chosen)), kZero)) return true;
        variant = word(u32(chosen));
        g.cycles(3);
        if (!call_game(fn::bba_variant_count_001D8620, 0x002A58A4u, character)) return false;
        const std::uint32_t count = u32(c.r[v0].d[0] & 0xFFFFu);
        g.cycles(4);
        if (u32(variant) >= count) return true;
        g.cycles(2);
        if (!call_game(fn::map_variant_character_id_to_base_001D8740, 0x002A58BCu, g.read16(u32(attacker) + luchador::id_personaje))) return false;
        note(u32(variant));
        note_damage(1u + u32(variant));
        g.cycles(14);
        return true;
    }

    // Quita la vida (salvo con el reloj en 0 o los golpes anulados) y, si la victima cae con el efecto 8, la levanta. Despues, si murio, la derriba.
    bool lose_life() {
        const std::uint32_t screen = g.read32(current_combat(c) + combate::hud);
        time_over = 0u;
        g.cycles(4);
        if (screen != 0u) {
            const std::uint32_t clock = g.read32(screen + hud::reloj);
            g.cycles(3);
            if (clock != 0u) {
                g.cycles(2);
                if (!call_game(fn::hud_clock_expired_001C6D00, 0x002A55CCu, clock)) return false;
                g.cycles(2);
                if (!returned_zero()) {
                    time_over = 1u;
                    g.cycles(2);
                }
            }
        }
        g.cycles(3);
        if (time_over != 0u) return !cut_point(c, 0x002A5674u);

        const Float life = g.read_float(u32(victim) + luchador::estado_vida);
        g.cycles(2);
        c.f[1] = life.bits;  // la traduccion lo espera ahi si hay corte
        if (cut_point(c, 0x002A55DCu)) return false;
        was_alive = less_or_equal(c, life, kZero) ? 0u : 1u;
        g.cycles(was_alive != 0u ? 10 : 11);
        if (hits_disabled(c) == 0u) {
            g.cycles(6);
            if (!call_game(change_life_method(u32(victim)), 0x002A59B4u, victim, 0, negated(Float{damage}))) return false;
            g.cycles(3);
            if (!call_game(fn::fighter_status_has_effect_002B3C50, 0x002A59C0u, victim_status(), kEffectRevive)) return false;
            g.cycles(2);
            if (!returned_zero()) {
                const bool alive = has_life();
                c.r[v0].d[0] = alive ? 1u : 0u;
                g.cycles(alive ? 9 : 10);
                if (!alive) {
                    g.cycles(3);
                    if (!call_game(fn::fighter_status_clear_effect_002B3C30, 0x002A59FCu, victim_status(), kEffectRevive)) return false;
                    Float restored = g.read_float(u32(victim) + luchador::estado_vida_max);
                    g.cycles(7);
                    if (!less_or_equal(c, restored, kMaxLifeOnRevive)) {
                        restored = kMaxLifeOnRevive;
                        g.cycles(1);
                    }
                    g.write_float(u32(victim) + luchador::estado_vida, restored);
                    g.cycles(4);
                    if (!call_game(fn::fighter_enter_revive_0901_00294800, 0x002A5A2Cu, victim, 1)) return false;
                    g.cycles(2);
                }
            }
            if (cut_point(c, 0x002A5608u)) return false;
        }
        return knock_out();
    }

    // Si el golpe la dejo sin vida, la victima suelta lo que tenga adjunto y cae.
    bool knock_out() {
        g.cycles(2);
        if (was_alive == 0u) return true;
        const bool alive = has_life();
        g.cycles(alive ? 9 : 10);
        if (alive) return true;
        g.cycles(2);
        if (!call_game(fn::call_member_method56_001F9F60, 0x002A5640u, u32(victim) + luchador::modelo)) return false;
        const std::uint32_t attached_id = g.read16(u32(victim) + luchador::id_objeto_adjunto);
        g.cycles(3);
        if (attached_id != 0u) {
            const std::uint32_t attached = g.read32(u32(victim) + luchador::objeto_adjunto);
            g.cycles(3);
            if (attached != 0u) {
                g.cycles(3);
                if (!call_game(fn::forward_field3392_slot68_001F9EA0, 0x002A5664u, attached + 192u, victim, attached_id)) return false;
                g.write16(u32(victim) + luchador::id_objeto_adjunto, 0u);
                g.write32(u32(victim) + luchador::objeto_adjunto, 0u);
                g.cycles(2);
            }
        }
        g.cycles(2);
        return call_game(fn::fighter_dispatch_heavy_hit_reaction_0029A7B0, 0x002A5674u, victim);
    }

    // La victima gana cosmo por el danio. Si tiene el efecto 5, el atacante pierde una parte de ese danio como vida (sin llegar a morir) y gana cosmo.
    bool give_cosmo() {
        const bool enabled = hits_disabled(c) == 0u;
        g.cycles(4);
        if (enabled) {
            g.cycles(5);
            if (!call_game(fn::fighter_update_cosmo_002B43A0, 0x002A5698u, victim_status(), g.mul(Float{damage}, g.read_float(dato::cosmo_por_danio_directo))))
                return false;
        }
        g.cycles(3);
        if (!call_game(fn::fighter_status_has_effect_002B3C50, 0x002A56A4u, victim_status(), kEffectReflect)) return false;
        g.cycles(2);
        if (returned_zero()) return true;
        std::uint32_t &share = c.f[21];
        share = g.read32(dato::danio_devuelto_efecto_5);
        g.cycles(9);
        if (!call_game(change_life_method(u32(attacker)), 0x002A56D0u, attacker, 1, g.mul(negated(Float{damage}), Float{share}))) return false;
        const Float cosmo = g.mul(Float{damage}, g.read_float(dato::cosmo_por_danio_directo));
        g.cycles(6);
        return call_game(fn::fighter_update_cosmo_002B43A0, 0x002A56E8u, attacker_status(), g.mul(Float{share}, cosmo));
    }

    // El atacante gana medidor segun la fuerza del ataque (no segun el danio) y queda anotado en su registro de la pelea.
    bool give_gauge() {
        std::uint32_t &strength = c.f[20], &gauge = c.f[20];
        const std::uint32_t disabled = hits_disabled(c);
        strength = g.read32(frame + kAttack + estado_luchador::ataque_danio);
        g.cycles(4);
        if (disabled != 0u) {
            leave_in_v1(c, disabled);
            return true;
        }
        g.cycles(2);
        if (!call_game(fn::fighter_scale_by_30_capped_300_002B36D0, 0x002A5A3Cu, Float{strength})) return false;
        g.cycles(5);
        if (!call_game(fn::fighter_status_set_floats_284_288_002B42E0, 0x002A5A50u, attacker_status(), g.mul(returned_float(), kOne))) return false;
        g.cycles(2);
        if (!call_game(fn::scale_value_by_ramp_up_to_50_002B3670, 0x002A5A58u, Float{strength})) return false;
        gauge = returned_float().bits;
        g.cycles(6);
        if (!call_game(fn::fighter_status_add_pending_gauge_002B42D0, 0x002A5A70u, attacker_status(), g.mul(Float{gauge}, kOne))) return false;
        const std::uint32_t points = to_u16_points(c, Float{gauge});
        g.cycles(2);
        if (!call_game(fn::combat_stats_keep_max_at_24_003B5210, 0x002A5ABCu, u32(attacker) + luchador::registro_combate, points)) return false;
        g.cycles(2);
        return !cut_point(c, 0x002A56F8u);
    }
};

// fighter_take_hit_002A5430(a0 = victima, a1 = parte tocada, a2 = golpe suelto o 0): aplica un golpe normal que no se bloqueo. O abre un Big Bang
// Attack, o quita vida y da cosmo a la victima; en los dos casos el atacante gana medidor.
// MOD-HOOK: resolucion del golpe normal: cada paso es una funcion de TakeHit y se puede cambiar por separado.
// MOD-HOOK: tiempo tendido en dato::tiempo_tendido_*; danio de cada Big Bang Attack en dato::danio_bba_por_personaje (base y uno por variante).
bool fighter_take_hit_002A5430(Cpu &c, std::uint32_t depth) {
    const std::uint64_t victim = c.r[a0].d[0], loose_hit = c.r[a2].d[0];
    const std::uint32_t part = argument(c, 1);
    const std::uint32_t frame = TakeHit::kFrame.open(c);
    st32(frame, c.f[20]);
    st32(frame + 4u, c.f[21]);

    TakeHit hit{Guest{&c, depth}};
    hit.frame = frame;
    hit.victim = victim;
    hit.loose_hit = loose_hit;
    if (!hit.find_attacker(part) || !hit.copy_attack() || !hit.compute_damage() || !hit.add_lying_time() || !hit.look_for_big_bang()) return true;
    cost(c, 3);
    if (hit.big_bang == 0u && (!hit.lose_life() || !hit.give_cosmo())) return true;
    if (!hit.give_gauge()) return true;

    c.f[20] = ld32(frame);
    c.f[21] = ld32(frame + 4u);
    cost(c, 11);
    return TakeHit::kFrame.close(c);
}

// ---- Cuantas variantes tiene el Big Bang Attack de cada personaje (ultimas limpias de la auditoria) ----

// bba_variant_count_001D8620(a0 = personaje) -> v0: de 0 a 3. Primero le saca la ropa: cuenta el personaje de base, y desde el 24 no tiene ninguna.
bool bba_variant_count_001D8620(Cpu &c, std::uint32_t depth) {
    constexpr OriginalFrame kFrame{32u, 0u, 1u};
    constexpr std::uint32_t kJumpTable = dato::bba_variantes_por_personaje_salto, kCharacters = 24u;  // una direccion por personaje: a donde va el original segun cuantas tiene
    std::uint64_t &variants = c.r[s0].d[0];                               // donde lo busca la traduccion
    const std::uint64_t character = c.r[a0].d[0];
    kFrame.open(c);
    variants = 0u;
    cost(c, 5);
    if (!call_game(c, depth, fn::map_variant_character_id_to_base_001D8740, 0x001D8634u, character)) return true;
    const std::uint32_t base = reg(c, v0) & 0xFFFFu;
    cost(c, 4);
    if (base < kCharacters) {
        leave_in_v1(c, kJumpTable);
        cost(c, 7);
        switch (ld32(kJumpTable + 4u * base)) {
        case 0x001D8660u:
            variants = 3u;
            cost(c, 2);
            break;
        case 0x001D8668u:
            variants = 2u;
            cost(c, 2);
            break;
        default:  // 0x001D8670, el unico otro que hay en la tabla
            variants = 1u;
            cost(c, 1);
            break;
        }
    }
    c.r[v0].d[0] = variants;
    cost(c, 5);
    return kFrame.close(c);
}

}  // namespace clean
