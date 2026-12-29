// fighter: danio, vida, cosmo y medidor del luchador, en C++ comun (etapa 4). Lo incluye overrides.cpp.
//
// Como leerlo:
//   - `fighter`, `attacker`, `defender` son direcciones de un luchador; `status` es su estado_luchador (luchador + luchador::estado).
//   - Los decimales son Float y se operan con g.add / g.mul / clean::less: la FPU de la PS2 no redondea como la de la PC. No cambiar el
//     orden de una cuenta sin querer cambiar el resultado.
//   - g.cycles(n) es lo que tarda el original y `co_await g.loop(...)` un punto donde el juego puede cambiar de hilo: van donde estan.
//   - Las que no devuelven nada terminan con `co_return c.r[v0].d[0]`: el registro queda como lo dejo la ultima llamada.
// Comprobacion: python tools/re/etapa4_check.py (compara cada una con el original).

namespace {

constexpr Float kZero{f32(0.0f)};
constexpr Float kOne{f32(1.0f)};
constexpr Float kMaxCosmo{f32(200.0f)};
constexpr Float kMaxLifeOnRevive{f32(200.0f)};

// Indices en estado_luchador::efectos que miran estas funciones.
constexpr std::uint32_t kEffectReflect = 5u;
constexpr std::uint32_t kEffectAutoRevive = 8u;

std::uint32_t change_life_method(Guest &, std::uint32_t fighter) { return clean::change_life_method(fighter); }
std::uint32_t hits_disabled(Guest &g) { return clean::hits_disabled(*g.c); }
std::uint32_t character_group(Guest &g, std::uint32_t character) { return clean::character_group(*g.c, character); }
std::uint32_t to_u16_points(Guest &g, Float value) { return clean::to_u16_points(*g.c, value); }

// ---- Danio ----

// fighter_compute_damage_002A5AF0(a0 = atacante, a1 = victima, f12 = danio base): devuelve en f0 el danio final:
//   base x factor_danio_infligido x factor_danio_recibido x tabla de ataque[cosmo del atacante] x tabla de defensa[cosmo de la victima]
//   x factor de contraataque (1,05 si a la victima le pegaron mientras atacaba: recibe_contraataque) x factor por golpe seguido (con un piso)
//   x factor por vida de la victima
//   x factor de personaje especial (atacante con id 24 a 28).
// MOD-HOOK: formula del danio; la usan el golpe normal, el directo y el bloqueado, y el cosmo que ganan los dos sale de este resultado.
// MOD-HOOK: los numeros estan en dato::danio_* (combos: danio_factor_golpe_seguido y danio_piso_golpes_seguidos).
Task fighter_compute_damage_002A5AF0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t attacker = u32(g.arg(0)), victim = u32(g.arg(1));
    const Float base{c.f[12]};

    Float damage = g.mul(base, g.read_float(attacker + luchador::estado + estado_luchador::factor_danio_infligido));
    damage = g.mul(damage, g.read_float(victim + luchador::estado + estado_luchador::factor_danio_recibido));
    g.cycles(15);
    const Float attack = (co_await g.invoke(fn::attack_factor_by_cosmo_level_002B3730, 0x002A5B2Cu, g.read16(attacker + luchador::estado_nivel_cosmo))).f0;
    damage = g.mul(damage, attack);
    g.cycles(3);
    const Float defense = (co_await g.invoke(fn::defense_factor_by_cosmo_level_002B3710, 0x002A5B38u, g.read16(victim + luchador::estado_nivel_cosmo))).f0;
    damage = g.mul(damage, defense);
    g.cycles(3);
    if (g.read8(victim + luchador::estado + estado_luchador::recibe_contraataque) != 0u) {
        damage = g.mul(damage, g.read_float(dato::danio_factor_contraataque));
        g.cycles(3);
    }

    // Combo: un factor por cada golpe seguido despues del primero, hasta un piso.
    const std::uint32_t hits = g.read16(victim + luchador::golpes_seguidos);
    g.cycles(3);
    if (hits > 0u) {
        const Float floor = g.mul(damage, g.read_float(dato::danio_piso_golpes_seguidos));
        g.cycles(8);
        if (hits > 1u) {
            const Float per_hit = g.read_float(dato::danio_factor_golpe_seguido);
            g.cycles(3);
            for (std::uint32_t hit = 1u;;) {
                damage = g.mul(damage, per_hit);
                if (clean::less(c, damage, floor)) {
                    damage = floor;
                    g.cycles(9);
                    break;
                }
                g.cycles(13);
                if (++hit >= hits) {
                    g.cycles(1);
                    break;
                }
                co_await g.loop(0x002A5B88u);
            }
        }
    }

    // Con poca vida la victima recibe menos: de danio_factor_sin_vida (vida 0) a 1.0 (vida llena), en linea recta.
    const Float without_life = g.read_float(dato::danio_factor_sin_vida);
    g.cycles(4);
    const Float life = (co_await g.invoke(fn::fighter_status_hp_fraction_002B4740, 0x002A5BD8u, victim + luchador::estado)).f0;
    damage = g.mul(damage, g.mul_add(without_life, g.sub(kOne, without_life), life));

    const std::uint32_t character = g.read16(attacker + luchador::id_personaje);
    g.cycles(10);
    const std::uint32_t group = character_group(g, character);
    if (group == 0u) co_await g.loop(0x002A5C18u);
    g.cycles(3);
    std::uint64_t left_in_v0 = group;  // resto del original en v0: el resultado es f0
    if (group == 0u) {
        g.cycles(2);
        left_in_v0 = (co_await g.invoke(fn::is_u16_value_below_24_001D8690, 0x002A5C3Cu, character)).v0 & 0xFFu;
        g.cycles(3);
        if (left_in_v0 == 0u) {
            damage = g.mul(damage, g.read_float(dato::danio_factor_por_personaje_especial));
            left_in_v0 = 0x00470000u;
            g.cycles(4);
        }
        co_await g.loop(0x002A5C24u);
    }
    g.cycles(9);
    c.f[0] = damage.bits;
    co_return left_in_v0;
}

// fighter_take_chip_damage_002A4F80(a0 = defensor, a1 = atacante, a2 = datos del ataque): golpe bloqueado. El defensor gana cosmo segun el
// danio; el atacante, medidor segun la fuerza del ataque; y solo si el ataque lo pide (ataque_quita_vida_en_guardia) y el reloj no llego
// a 0, el defensor pierde una parte del danio como vida. Si eso lo deja sin vida, suelta su objeto adjunto y cae.
// MOD-HOOK: danio al bloquear: la parte de vida es dato::vida_perdida_en_guardia; el cosmo del defensor, dato::cosmo_por_danio_en_guardia.
Task fighter_take_chip_damage_002A4F80(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t defender_argument = g.arg(0), attacker_argument = g.arg(1);
    const std::uint32_t defender = u32(defender_argument), attacker = u32(attacker_argument), attack = u32(g.arg(2));

    g.cycles(13);
    if (const std::uint32_t disabled = hits_disabled(g)) {
        clean::leave_in_v1(c, disabled);
        g.cycles(9);
        co_return c.r[v0].d[0];
    }
    g.cycles(4);
    Float damage = (co_await g.invoke(fn::fighter_compute_damage_002A5AF0, 0x002A4FCCu, attacker_argument, defender_argument,
                                      g.read_float(attack + estado_luchador::ataque_danio))).f0;

    const std::uint32_t character = g.read16(defender + luchador::id_personaje);
    g.cycles(4);
    const std::uint32_t group = character_group(g, character);
    if (group == 0u) co_await g.loop(0x002A4FF4u);
    g.cycles(3);
    if (group == 0u) {
        g.cycles(2);
        const bool ordinary = ((co_await g.invoke(fn::is_u16_value_below_24_001D8690, 0x002A5008u, character)).v0 & 0xFFu) != 0u;
        g.cycles(3);
        if (!ordinary) {
            damage = g.mul(damage, g.read_float(dato::factor_46fad0));
            g.cycles(3);
        }
    }

    // El defensor gana cosmo por bloquear.
    const Float cosmo = g.mul(damage, g.read_float(dato::cosmo_por_danio_en_guardia));
    g.cycles(5);
    co_await g.invoke(fn::fighter_update_cosmo_002B43A0, 0x002A5034u, defender + luchador::estado, cosmo);

    // El atacante gana medidor y queda anotado en su registro de la pelea.
    const bool disabled = hits_disabled(g) != 0u;
    const Float strength = g.read_float(attack + estado_luchador::ataque_danio);
    g.cycles(4);
    if (!disabled) {
        g.cycles(2);
        const Float scaled = (co_await g.invoke(fn::fighter_scale_by_30_capped_300_002B36D0, 0x002A5124u, strength)).f0;
        const Float first = g.mul(scaled, g.read_float(dato::medidor_factor_guardia_284));
        g.cycles(5);
        co_await g.invoke(fn::fighter_status_set_floats_284_288_002B42E0, 0x002A5138u, attacker + luchador::estado, first);
        g.cycles(2);
        const Float gauge = (co_await g.invoke(fn::scale_value_by_ramp_up_to_50_002B3670, 0x002A5140u, strength)).f0;
        const Float pending = g.mul(gauge, g.read_float(dato::medidor_factor_guardia_pendiente));
        g.cycles(6);
        co_await g.invoke(fn::fighter_status_add_pending_gauge_002B42D0, 0x002A5158u, attacker + luchador::estado, pending);
        const std::uint32_t points = to_u16_points(g, gauge);
        g.cycles(2);
        co_await g.invoke(fn::combat_stats_keep_max_at_24_003B5210, 0x002A51A4u, attacker + luchador::registro_combate, points);
        g.cycles(2);
    } else {
        g.cycles(1);
    }
    const bool takes_life = g.read8(attack + estado_luchador::ataque_quita_vida_en_guardia) != 0u;
    if (!disabled) co_await g.loop(0x002A5048u);
    g.cycles(2);
    if (!takes_life) {
        clean::leave_in_v1(c, 0u);
        g.cycles(8);
        co_return c.r[v0].d[0];
    }

    // Con el tiempo agotado bloquear ya no quita vida.
    const std::uint32_t screen = g.read32(clean::current_combat(c) + combate::hud);
    g.cycles(4);
    bool time_over = false;
    if (screen != 0u) {
        const std::uint32_t clock = g.read32(screen + hud::reloj);
        g.cycles(3);
        if (clock != 0u) {
            g.cycles(2);
            time_over = (co_await g.invoke(fn::hud_clock_expired_001C6D00, 0x002A5074u, clock)).v0 != 0u;
            g.cycles(time_over ? 3 : 2);
        }
    }
    g.cycles(3);
    if (time_over) {
        clean::leave_in_v1(c, 1u);
        g.cycles(8);
        co_return c.r[v0].d[0];
    }

    const Float lost = g.mul(clean::negated(damage), g.read_float(dato::vida_perdida_en_guardia));
    g.cycles(9);
    co_await g.invoke(change_life_method(g, defender), 0x002A50B0u, defender_argument, 0, lost);
    const bool alive = !clean::less_or_equal(c, g.read_float(defender + luchador::estado_vida), kZero);
    g.cycles(alive ? 9 : 10);
    if (alive) {
        clean::leave_in_f0(c, kZero);
        clean::leave_in_v1(c, 1u);
        g.cycles(8);
        co_return c.r[v0].d[0];
    }

    // Sin vida: suelta lo que tenga adjunto y cae.
    const std::uint32_t attached_id = g.read16(defender + luchador::id_objeto_adjunto);
    g.cycles(3);
    if (attached_id != 0u) {
        const std::uint32_t attached = g.read32(defender + luchador::objeto_adjunto);
        g.cycles(3);
        if (attached != 0u) {
            g.cycles(3);
            co_await g.invoke(fn::forward_field3392_slot68_001F9EA0, 0x002A50FCu, attached + 192u, defender_argument, attached_id);
            g.write16(defender + luchador::id_objeto_adjunto, 0u);
            g.write32(defender + luchador::objeto_adjunto, 0u);
            g.cycles(2);
        }
    }
    g.cycles(2);
    co_await g.invoke(fn::fighter_enter_airborne_0400_00299300, 0x002A510Cu, defender_argument);
    g.cycles(2);
    co_await g.loop(0x002A4FB4u);
    g.cycles(9);
    co_return c.r[v0].d[0];
}

// fighter_take_direct_hit_002A51D0(a0 = victima, a1 = atacante, f12 = danio base): golpe sin animacion de contacto (Big Bang Attack). Quita vida
// y da cosmo a la victima. Si la victima tiene el efecto 5, el atacante pierde una parte del danio que hizo y gana cosmo; con el efecto 8, una
// victima sin vida se levanta.
// MOD-HOOK: golpe directo: cosmo de la victima en dato::cosmo_por_danio_directo; danio que vuelve al atacante en dato::danio_devuelto_efecto_5.
Task fighter_take_direct_hit_002A51D0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t victim_argument = g.arg(0), attacker_argument = g.arg(1);
    const std::uint32_t victim = u32(victim_argument), attacker = u32(attacker_argument);
    const Float base{c.f[12]};

    g.cycles(12);
    if (const std::uint32_t disabled = hits_disabled(g)) {
        clean::leave_in_v1(c, disabled);
        g.cycles(9);
        co_return c.r[v0].d[0];
    }
    g.cycles(3);
    const Float damage = (co_await g.invoke(fn::fighter_compute_damage_002A5AF0, 0x002A5214u, attacker_argument, victim_argument, base)).f0;
    g.cycles(7);
    co_await g.invoke(change_life_method(g, victim), 0x002A5230u, victim_argument, 0, clean::negated(damage));

    const Float cosmo_factor = g.read_float(dato::cosmo_por_danio_directo);
    const Float cosmo = g.mul(damage, cosmo_factor);
    g.cycles(7);
    co_await g.invoke(fn::fighter_update_cosmo_002B43A0, 0x002A524Cu, victim + luchador::estado, cosmo);

    g.cycles(3);
    const bool reflects = (co_await g.invoke(fn::fighter_status_has_effect_002B3C50, 0x002A5258u, victim + luchador::estado, kEffectReflect)).v0 != 0u;
    g.cycles(2);
    if (reflects) {
        const Float share = g.read_float(dato::danio_devuelto_efecto_5);
        const Float life = g.mul(clean::negated(damage), share);
        g.cycles(9);
        co_await g.invoke(change_life_method(g, attacker), 0x002A5284u, attacker_argument, 1, life);
        const Float attacker_cosmo = g.mul(share, g.mul(damage, cosmo_factor));
        g.cycles(4);
        co_await g.invoke(fn::fighter_update_cosmo_002B43A0, 0x002A5294u, attacker + luchador::estado, attacker_cosmo);
    }

    g.cycles(3);
    const bool revives = (co_await g.invoke(fn::fighter_status_has_effect_002B3C50, 0x002A52A0u, victim + luchador::estado, kEffectAutoRevive)).v0 != 0u;
    g.cycles(2);
    if (revives) {
        const bool alive = !clean::less_or_equal(c, g.read_float(victim + luchador::estado_vida), kZero);
        g.cycles(alive ? 9 : 10);
        if (!alive) {
            g.cycles(3);
            co_await g.invoke(fn::fighter_status_clear_effect_002B3C30, 0x002A52DCu, victim + luchador::estado, kEffectAutoRevive);
            Float life = g.read_float(victim + luchador::estado_vida_max);
            g.cycles(7);
            if (!clean::less_or_equal(c, life, kMaxLifeOnRevive)) {
                life = kMaxLifeOnRevive;
                g.cycles(1);
            }
            g.write_float(victim + luchador::estado_vida, life);
            g.cycles(4);
            co_await g.invoke(fn::fighter_enter_revive_0901_00294800, 0x002A530Cu, victim_argument, 1);
            g.cycles(2);
            co_await g.loop(0x002A5200u);
            g.cycles(9);
            co_return c.r[v0].d[0];
        }
        clean::leave_in_f0(c, kZero);
        clean::leave_in_v1(c, 1u);
    }
    g.cycles(8);
    co_return c.r[v0].d[0];
}

// ---- Vida y efectos ----

// fighter_add_hp_002A5340(a0 = luchador, a1 = 1 para no dejarlo sin vida, f12 = cuanto suma; negativo = danio): unico punto que suma o quita vida.
// Con el reloj en 0 o los golpes anulados no hace nada. La vida no pasa de 200 y puede quedar negativa; con a1 distinto de 0 no baja de 0.1.
// MOD-HOOK: suma y quita de vida (f12, en % de vida): tope en kMaxLife y piso opcional en kLeastLife; tambien lleva el danio acumulado.
Task fighter_add_hp_002A5340(Guest &g) {
    constexpr Float kMaxLife{f32(200.0f)}, kLeastLife{f32(0.1f)};
    Cpu &c = *g.c;
    const std::uint32_t fighter = u32(g.arg(0));
    const bool keeps_alive = g.arg(1) != 0u;
    const Float amount{c.f[12]};

    const std::uint32_t screen = g.read32(clean::current_combat(c) + combate::hud);
    g.cycles(13);
    bool time_over = false;
    if (screen != 0u) {
        const std::uint32_t clock = g.read32(screen + hud::reloj);
        g.cycles(3);
        if (clock != 0u) {
            g.cycles(2);
            time_over = (co_await g.invoke(fn::hud_clock_expired_001C6D00, 0x002A5388u, clock)).v0 != 0u;
            g.cycles(time_over ? 3 : 2);
        }
    }
    g.cycles(3);
    if (time_over) {
        clean::leave_in_v1(c, 1u);
        g.cycles(7);
        co_return c.r[v0].d[0];
    }
    const std::uint32_t disabled = hits_disabled(g);
    g.cycles(4);
    if (disabled != 0u) {
        clean::leave_in_v1(c, disabled);
        g.cycles(7);
        co_return c.r[v0].d[0];
    }

    Float life = g.add(amount, g.read_float(fighter + luchador::estado_vida));
    g.cycles(8);
    if (!clean::less_or_equal(c, life, kMaxLife)) {
        life = kMaxLife;
        g.cycles(1);
    }
    g.write_float(fighter + luchador::estado_vida, life);
    const Float taken = g.sub(g.read_float(fighter + luchador::estado_danio_acumulado), amount);
    g.write_float(fighter + luchador::estado_danio_acumulado, taken);
    g.write8(fighter + luchador::marcado_por_bba, 0u);
    g.cycles(6);
    clean::leave_in_f0(c, taken);
    clean::leave_in_v1(c, word(kMaxLife.bits));

    if (keeps_alive) {
        g.cycles(8);
        if (clean::less(c, g.read_float(fighter + luchador::estado_vida), kLeastLife)) {
            g.write_float(fighter + luchador::estado_vida, kLeastLife);
            g.cycles(1);
        }
        clean::leave_in_f0(c, kLeastLife);
        clean::leave_in_v1(c, word(kLeastLife.bits));
    }
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// fighter_status_set_effects_from_bits_002A7940(a0 = luchador, a1 y a2 = dos grupos de banderas): enciende un efecto de estado por cada bit puesto,
// sin limite de tiempo (duracion -1).
// MOD-HOOK: que bandera enciende cada efecto (1 a 14) esta en la tabla kFlags; el 5 y el 8 los miran las funciones de danio.
Task fighter_status_set_effects_from_bits_002A7940(Guest &g) {
    struct Flag {
        std::uint32_t group, byte, bit, effect;  // grupo 0 = a1, 1 = a2
        std::uint32_t back, next;                // retorno de la llamada y punto de corte
    };
    static constexpr Flag kFlags[] = {
        {0u, 1u, 0x02u, 1u, 0x002A7A90u, 0x002A7974u},  {0u, 1u, 0x04u, 2u, 0x002A7AACu, 0x002A7988u},
        {0u, 1u, 0x08u, 3u, 0x002A7AC8u, 0x002A799Cu},  {0u, 1u, 0x10u, 4u, 0x002A7AE4u, 0x002A79B0u},
        {0u, 1u, 0x40u, kEffectReflect, 0x002A7B00u, 0x002A79C4u},
        {0u, 1u, 0x80u, 6u, 0x002A7B1Cu, 0x002A79D8u},  {0u, 2u, 0x01u, 7u, 0x002A7B38u, 0x002A79ECu},
        {0u, 2u, 0x02u, kEffectAutoRevive, 0x002A7B54u, 0x002A7A00u},
        {0u, 2u, 0x04u, 9u, 0x002A7B70u, 0x002A7A14u},  {1u, 0u, 0x04u, 10u, 0x002A7B8Cu, 0x002A7A28u},
        {1u, 0u, 0x20u, 12u, 0x002A7BA8u, 0x002A7A3Cu}, {1u, 0u, 0x40u, 11u, 0x002A7BC4u, 0x002A7A50u},
        {1u, 1u, 0x40u, 13u, 0x002A7BE0u, 0x002A7A64u}, {1u, 2u, 0x04u, 14u, 0x002A7BFCu, 0x002A7A74u},
    };
    constexpr Float kForever{f32(-1.0f)};
    Cpu &c = *g.c;
    const std::uint32_t fighter = u32(g.arg(0));
    const std::uint32_t groups[] = {u32(g.arg(1)), u32(g.arg(2))};
    const auto read_flags = [&](std::size_t i) { return g.read8(groups[kFlags[i].group] + kFlags[i].byte); };

    std::uint32_t flags = read_flags(0);
    g.cycles(8);
    for (std::size_t i = 0; i < std::size(kFlags); ++i) {
        const Flag &flag = kFlags[i];
        const bool last = i + 1 == std::size(kFlags);
        const bool on = (flags & flag.bit) != 0u;
        g.cycles(4);
        if (on) {
            g.cycles(5);
            co_await g.invoke(fn::fighter_status_set_effect_002B3CE0, flag.back, fighter + luchador::estado, flag.effect, kForever);
            g.cycles(2);
        } else if (last) {
            clean::leave_in_v1(c, 0u);
        } else {
            g.cycles(1);
        }
        if (!last) flags = read_flags(i + 1);  // antes del corte, como el original
        if (on) co_await g.loop(flag.next);
    }
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// ---- Cosmo y medidor ----

// fighter_apply_gauge_gain_002940A0(a0 = luchador, f12 = fuerza del golpe, f13 y f14 = factores): lo que gana de medidor quien pega. Va a
// medidor_pendiente, no directo al medidor, y queda anotado en su registro de la pelea.
// MOD-HOOK: medidor que gana el que pega; f14 multiplica lo que se suma a medidor_pendiente.
Task fighter_apply_gauge_gain_002940A0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t fighter = u32(g.arg(0));
    const Float strength{c.f[12]}, first_factor{c.f[13]}, pending_factor{c.f[14]};

    g.cycles(13);
    if (const std::uint32_t disabled = hits_disabled(g)) {
        clean::leave_in_v1(c, disabled);
        g.cycles(8);
        co_return c.r[v0].d[0];
    }
    g.cycles(2);
    const Float scaled = (co_await g.invoke(fn::fighter_scale_by_30_capped_300_002B36D0, 0x002940E4u, strength)).f0;
    g.cycles(3);
    co_await g.invoke(fn::fighter_status_set_floats_284_288_002B42E0, 0x002940F0u, fighter + luchador::estado, g.mul(scaled, first_factor));
    g.cycles(2);
    const Float gauge = (co_await g.invoke(fn::scale_value_by_ramp_up_to_50_002B3670, 0x002940F8u, strength)).f0;
    g.cycles(4);
    co_await g.invoke(fn::fighter_status_add_pending_gauge_002B42D0, 0x00294108u, fighter + luchador::estado, g.mul(gauge, pending_factor));
    const std::uint32_t points = to_u16_points(g, gauge);
    g.cycles(2);
    co_await g.invoke(fn::combat_stats_keep_max_at_24_003B5210, 0x00294154u, fighter + luchador::registro_combate, points);
    g.cycles(2);
    co_await g.loop(0x002940D4u);
    g.cycles(8);
    co_return c.r[v0].d[0];
}

// fighter_update_cosmo_002B43A0(a0 = estado, f12 = cantidad): suma (o resta) cosmo, entre 0 y 200, y recalcula nivel_cosmo. Lo que se gana se
// multiplica por la tabla de cosmo_gain_by_gauge_level_002B3750 segun nivel_medidor; lo que se gasta, no. Con el medidor lleno el cosmo
// se toma como 200.
// MOD-HOOK: toda ganancia y gasto de cosmo pasa por aqui (tope en kMaxCosmo; niveles en dato::umbrales_nivel_cosmo).
Task fighter_update_cosmo_002B43A0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t status = u32(g.arg(0));
    const Float amount{c.f[12]};

    Float change;
    g.cycles(9);
    if (clean::less_or_equal(c, amount, kZero)) {
        change = g.mul(amount, kOne);
        g.cycles(3);
    } else {
        g.cycles(2);
        const Float factor = (co_await g.invoke(fn::cosmo_gain_by_gauge_level_002B3750, 0x002B43CCu, g.read16(status + estado_luchador::nivel_medidor))).f0;
        change = g.mul(amount, factor);
        g.cycles(2);
    }

    const Float full_gauge = g.read_float(dato::medidor_maximo);
    Float before = g.read_float(status + estado_luchador::cosmo);
    g.cycles(8);
    if (!clean::less(c, g.read_float(status + estado_luchador::medidor), full_gauge)) {
        before = kMaxCosmo;
        g.cycles(2);
    }
    Float cosmo = g.add(change, before);
    g.cycles(6);
    if (clean::less(c, cosmo, kZero)) {
        cosmo = kZero;
        g.cycles(1);
    }
    g.cycles(6);
    if (!clean::less_or_equal(c, cosmo, kMaxCosmo)) {
        cosmo = kMaxCosmo;
        g.cycles(1);
    }
    g.write_float(status + estado_luchador::cosmo, cosmo);

    g.cycles(1);
    if (clean::gauge_is_full(c, status, full_gauge)) {
        clean::set_full_gauge_cosmo_level(c, status);
        co_await g.loop(0x002B44D0u);
    } else {
        clean::clear_cosmo_level(c, status);
        for (std::uint32_t step = 0u; clean::raise_cosmo_level(c, status, step); ++step) co_await g.loop(0x002B4464u);
    }

    // Solo lo ganado se anota en el registro de la pelea.
    const bool gained = !clean::less_or_equal(c, change, kZero);
    clean::leave_in_f0(c, kZero);
    g.cycles(5);
    if (gained) {
        g.cycles(2);
        co_await g.invoke(fn::add_to_float_44_if_active_003B5090, 0x002B4500u, status + estado_luchador::registro_combate, change);
        g.cycles(2);
        co_await g.loop(0x002B44E4u);
    }
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// fighter_status_add_gauge_002B3D70(a0 = estado, a1 = fila de la tabla de factores, f12 = cantidad): suma cantidad x factor al medidor, entre 0 y
// dato::medidor_maximo, y recalcula nivel_medidor y nivel_cosmo.
// MOD-HOOK: llenado del medidor (factores en gauge_factor_by_character_002B3770; escalones en dato::umbrales_nivel_medidor).
Task fighter_status_add_gauge_002B3D70(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t status = u32(g.arg(0));
    const Float amount{c.f[12]};
    const Float before = g.read_float(status + estado_luchador::medidor);

    g.cycles(10);
    const Float factor = (co_await g.invoke(fn::gauge_factor_by_character_002B3770, 0x002B3D98u, g.arg(1))).f0;
    const Float gauge = g.mul_add(before, amount, factor);
    g.write_float(status + estado_luchador::medidor, gauge);
    g.cycles(7);
    if (clean::less(c, gauge, kZero)) {
        g.write_float(status + estado_luchador::medidor, kZero);
        g.cycles(2);
        co_await g.loop(0x002B3DB4u);
    }
    const Float full = g.read_float(dato::medidor_maximo);
    g.cycles(7);
    if (!clean::less_or_equal(c, g.read_float(status + estado_luchador::medidor), full)) {
        g.write_float(status + estado_luchador::medidor, full);
        g.cycles(2);
        co_await g.loop(0x002B3DD0u);
    }

    clean::clear_gauge_level(c, status);
    for (std::uint32_t step = 0u; step < clean::kGaugeSteps; ++step) {
        if (step > 0u) co_await g.loop(0x002B3DE0u);
        if (clean::raise_gauge_level(c, status, step)) co_await g.loop(0x002B3E30u);
        g.cycles(5);
    }
    if (clean::gauge_is_full(c, status, full)) {
        clean::set_full_gauge_cosmo_level(c, status);
        co_await g.loop(0x002B3ED0u);
    } else {
        clean::clear_cosmo_level(c, status);
        for (std::uint32_t step = 0u; clean::raise_cosmo_level(c, status, step); ++step) co_await g.loop(0x002B3E64u);
    }
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// fighter_status_set_gauge_level_002B3F20(a0 = estado, a1 = escalon): pone el medidor en el valor de la tabla para ese escalon
// (fighter_starting_gauge_002B37B0), entre 0 y dato::medidor_maximo, y recalcula nivel_medidor y nivel_cosmo.
Task fighter_status_set_gauge_level_002B3F20(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t status = u32(g.arg(0));

    g.cycles(6);
    const Float gauge = (co_await g.invoke(fn::fighter_starting_gauge_002B37B0, 0x002B3F38u, g.arg(1))).f0;
    g.write_float(status + estado_luchador::medidor, gauge);
    g.cycles(5);
    if (clean::less(c, gauge, kZero)) {
        g.write_float(status + estado_luchador::medidor, kZero);
        g.cycles(2);
        co_await g.loop(0x002B3F4Cu);
    }
    const Float full = g.read_float(dato::medidor_maximo);
    g.cycles(7);
    if (!clean::less_or_equal(c, g.read_float(status + estado_luchador::medidor), full)) {
        g.write_float(status + estado_luchador::medidor, full);
        g.cycles(2);
        co_await g.loop(0x002B3F68u);
    }

    clean::clear_gauge_level(c, status);
    for (std::uint32_t step = 0u; step < clean::kGaugeSteps; ++step) {
        if (step > 0u) co_await g.loop(0x002B3F78u);
        if (clean::raise_gauge_level(c, status, step)) co_await g.loop(0x002B3FC8u);
        g.cycles(5);
    }
    if (clean::gauge_is_full(c, status, full)) {
        clean::set_full_gauge_cosmo_level(c, status);
        co_await g.loop(0x002B4068u);
    } else {
        clean::clear_cosmo_level(c, status);
        for (std::uint32_t step = 0u; clean::raise_cosmo_level(c, status, step); ++step) co_await g.loop(0x002B3FFCu);
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// fighter_status_initialize_gauges_002B49A0(a0 = estado): deja el estado como al empezar una ronda: vida llena (al menos 1.0), cosmo y medidor en
// 0, sin efectos, factores de danio en 1.0 y los datos del ataque vacios.
// MOD-HOOK: valores con los que empieza cada ronda (vida, cosmo, medidor y factores de danio).
Task fighter_status_initialize_gauges_002B49A0(Guest &g) {
    constexpr std::uint32_t kEffects = 18u, kEffectsPerTurn = 6u, kEffectBytes = 8u;
    Cpu &c = *g.c;
    const std::uint64_t status_argument = g.arg(0);
    const std::uint32_t status = u32(status_argument);

    const Float max_life = g.read_float(status + estado_luchador::vida_max);
    g.write_float(status + estado_luchador::vida, max_life);
    g.cycles(10);
    if (clean::less(c, max_life, kOne)) {
        g.write_float(status + estado_luchador::vida, kOne);
        g.cycles(2);
        co_await g.loop(0x002B49C8u);
    }
    g.write_float(status + estado_luchador::cosmo, kZero);
    g.write8(status + 116u, 0u);
    g.write16(status + 118u, 0u);
    g.write32(status + 120u, 0u);
    g.cycles(6);

    // El original borra seis efectos por vuelta.
    for (std::uint32_t first = 0u; first < kEffects; first += kEffectsPerTurn) {
        if (first > 0u) co_await g.loop(0x002B49E0u);
        for (std::uint32_t effect = first; effect < first + kEffectsPerTurn; ++effect) {
            const std::uint32_t slot = status + estado_luchador::efectos + effect * kEffectBytes;
            g.write8(slot, 0u);
            g.write_float(slot + 4u, kZero);
        }
        g.cycles(19);
    }

    g.write_float(status + estado_luchador::danio_acumulado, kZero);
    g.write_float(status + estado_luchador::factor_danio_infligido, kOne);
    g.write_float(status + estado_luchador::factor_danio_recibido, kOne);
    g.write_float(status + 276u, kOne);
    g.write_float(status + 280u, kOne);
    g.write_float(status + 284u, kZero);
    g.write_float(status + 288u, kZero);
    g.write_float(status + estado_luchador::medidor_pendiente, kZero);
    g.write8(status + 296u, 0u);
    g.write_float(status + estado_luchador::medidor, kZero);
    g.cycles(13);
    co_await g.invoke(fn::fighter_status_reset_attack_002B4D00, 0x002B4A60u, status_argument);

    g.write_float(status + 8u, Float{f32(0.1f)});
    g.cycles(5);
    if (clean::gauge_is_full(c, status, g.read_float(dato::medidor_maximo))) {
        clean::set_full_gauge_cosmo_level(c, status);
        co_await g.loop(0x002B4B00u);
    } else {
        clean::clear_cosmo_level(c, status);
        for (std::uint32_t step = 0u; clean::raise_cosmo_level(c, status, step); ++step) co_await g.loop(0x002B4A94u);
    }
    g.write16(status + 84u, g.read16(status + estado_luchador::nivel_cosmo));
    g.cycles(2);
    clean::clear_gauge_level(c, status);
    for (std::uint32_t step = 0u; step < clean::kGaugeSteps; ++step) {
        if (step > 0u) co_await g.loop(0x002B4B18u);
        if (clean::raise_gauge_level(c, status, step)) co_await g.loop(0x002B4B68u);
        g.cycles(5);
    }

    g.write_float(status + estado_luchador::tiempo_sin_vida, kZero);
    const std::uint32_t starting_count = g.read16(status + 298u);
    g.write16(status + 300u, starting_count);
    g.write16(status + estado_luchador::contador_veces_victima, 0u);
    clean::leave_in_v1(c, starting_count);
    g.cycles(9);
    co_return c.r[v0].d[0];
}

// advance_timer_002A6580(a0 = luchador): con el medidor lleno, repite el sonido del aura cada kPeriod cuadros. Entre uno y otro lo sigue con el luchador; con un efecto que frena
// el tiempo, la espera es la misma.
// MOD-HOOK: cada cuanto suena el aura del medidor lleno: kPeriod. Que sonido: kAuraSound.
Task advance_timer_002A6580(Guest &g) {
    constexpr Float kPeriod{f32(300.0f)};
    constexpr std::uint32_t kAuraSound = 56u;
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t status = u32(self) + luchador::estado;
    g.cycles(6);
    const std::uint64_t full = co_await g.invoke(fn::fighter_status_gauge_is_full_002B3D40, 0x002A6598u, status);
    g.cycles(2);
    if (full != 0u) {
        const Float clock = g.add(g.read_float(status + estado_luchador::reloj_medidor_lleno), g.read_float(self + luchador::dt));
        const bool waiting = clean::less_or_equal(c, clock, kPeriod);
        g.cycles(9);
        g.write_float(status + estado_luchador::reloj_medidor_lleno, clock);
        if (waiting) {
            g.cycles(3);
            co_await g.invoke(fn::fighter_keep_common_sound_002A72F0, 0x002A65D0u, self, kAuraSound);
            g.cycles(5);
            co_return c.r[v0].d[0];
        }
        g.write_float(status + estado_luchador::reloj_medidor_lleno, g.sub(clock, kPeriod));
        g.cycles(5);
        co_await g.invoke(fn::fighter_start_common_sound_002A73E0, 0x002A65ECu, self, kAuraSound);
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// ---- Copiar un estado y las voces que siguen sonando ----

// fighter_status_copy_gauge_fields_002B4850(a0 = destino, a1 = origen): copia un estado_luchador: los datos del ataque, vida, cosmo, medidor, efectos, factores de danio,
// las veces que resucito y el registro de la pelea. No copia lo que viene despues (la luz, la celda del suelo y el resto).
Task fighter_status_copy_gauge_fields_002B4850(Guest &g) {
    const std::uint64_t to = g.arg(0), from = g.arg(1);
    const clean::StatusCopy status{g, u32(to), u32(from)};
    const std::uint32_t first_half_80 = g.read16(status.from + clean::StatusCopy::kHalf80);
    g.cycles(9);
    co_await g.invoke(fn::copy_status_gauge_fields_between_structs_0027B290, 0x002B4874u, to, from);

    status.life_and_gauges();
    for (std::uint32_t effect = 0u;;) {
        status.effect(effect);
        if (++effect == clean::StatusCopy::kEffects) break;
        co_await g.loop(0x002B48F0u);
    }
    status.factors_and_times();
    co_await g.invoke(fn::copy_mixed_field_struct_members_0027B1C0, 0x002B497Cu, status.to + estado_luchador::registro_combate, status.from + estado_luchador::registro_combate);
    g.write16(status.to + clean::StatusCopy::kHalf80, first_half_80);
    g.cycles(7);
    co_return g.c->r[v0].d[0];
}

// fighter_tick_effect_status_scaled_dt_002A6E50(a0 = luchador, a1 = voz): pide que una voz larga siga sonando en este cuadro: si ya suena la marca, y si no la empieza.
// Con el tiempo del luchador detenido no la pide. Devuelve siempre 1. fighter_keep_common_sound_002A72F0 hace lo mismo con los sonidos comunes.
// MOD-HOOK: cuanto frenan los efectos 10, 11 y 15: dato::escala_tiempo_efecto_*. El 11 le gana al 10 y el 15 se suma a cualquiera de los dos.
Task fighter_tick_effect_status_scaled_dt_002A6E50(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t fighter = g.arg(0), voice = g.arg(1);
    const std::uint32_t status = u32(fighter) + luchador::estado;

    const bool has_voices = g.read32(fighter + luchador::banco_voces) != 0u;
    g.cycles(9);
    if (has_voices) {
        Float step = g.read_float(fighter + luchador::dt);
        g.cycles(4);
        const std::uint64_t slow_11 = co_await g.invoke(fn::fighter_status_has_effect_002B3C50, 0x002A6E8Cu, status, clean::kEffectSlow11);
        g.cycles(2);
        if (slow_11 != 0u) {
            step = g.mul(step, g.read_float(dato::escala_tiempo_efecto_11));
            g.cycles(3);
        } else {
            g.cycles(3);
            const std::uint64_t slow_10 = co_await g.invoke(fn::fighter_status_has_effect_002B3C50, 0x002A6F08u, status, clean::kEffectSlow10);
            g.cycles(2);
            if (slow_10 != 0u) {
                step = g.mul(step, g.read_float(dato::escala_tiempo_efecto_10));
                g.cycles(4);
            }
            co_await g.loop(0x002A6EA0u);
        }
        g.cycles(3);
        const std::uint64_t slow_15 = co_await g.invoke(fn::fighter_status_has_effect_002B3C50, 0x002A6EACu, status, clean::kEffectSlow15);
        g.cycles(2);
        if (slow_15 != 0u) {
            step = g.mul(step, g.read_float(dato::escala_tiempo_efecto_15));
            g.cycles(3);
        }

        clean::leave_in_f0(c, kZero);
        const bool stopped = clean::less_or_equal(c, step, kZero);
        g.cycles(5);
        if (!stopped) {
            g.cycles(3);
            const std::uint64_t playing = co_await g.invoke(fn::effect_claim_idle_entry_by_key_0021F9E0, 0x002A6EE0u, g.read32(fighter + luchador::banco_voces), voice);
            g.cycles(2);
            if (playing == 0u) {
                g.cycles(3);
                co_await g.invoke(fn::fighter_start_voice_002A6F40, 0x002A6EF4u, fighter, voice);
                g.cycles(2);
            }
        }
        co_await g.loop(0x002A6E74u);
    }
    g.cycles(8);
    co_return 1u;
}

// ---- El cosmo despues de un Big Bang Attack ----

// fighter_empty_cosmo_after_bba_00292CA0(a0 = luchador): al terminar la escena de un Big Bang Attack, el que lo recibio se queda sin cosmo. Con el efecto de estado 4, el
// que deja resucitar por la mitad, le quedan 100 (la mitad del maximo).
// MOD-HOOK: cuanto cosmo le queda a la victima de un Big Bang Attack: 0, o kHalfCosmo con el efecto 4.
Task fighter_empty_cosmo_after_bba_00292CA0(Guest &g) {
    constexpr std::uint32_t kEffectHalfCost = 4u;
    constexpr Float kHalfCosmo{f32(100.0f)};
    Cpu &c = *g.c;
    const std::uint32_t status = u32(g.arg(0)) + luchador::estado;

    g.cycles(7);
    const bool keeps_half = (co_await g.invoke(fn::fighter_status_has_effect_002B3C50, 0x00292CBCu, status, kEffectHalfCost)) != 0u;
    g.cycles(keeps_half ? 6 : 5);
    co_await g.invoke(fn::fighter_status_set_cosmo_002B4580, keeps_half ? 0x00292CD4u : 0x00292CE8u, status, keeps_half ? kHalfCosmo : kZero);
    g.cycles(keeps_half ? 5 : 4);
    co_return c.r[v0].d[0];
}

}  // namespace
