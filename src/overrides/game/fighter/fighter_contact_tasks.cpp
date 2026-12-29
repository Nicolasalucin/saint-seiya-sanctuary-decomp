// fighter: contacto entre golpes y cuerpos, en C++ comun (etapa 4). Lo incluye overrides.cpp.
//
// El luchador lleva 14 objeto_golpe en luchador::partes_golpeables. Cuando un golpe ajeno toca una parte, la deteccion la deja con
// contacto_pendiente y anota en luchador_que_toco quien fue; fighter_check_hits lo atiende en el cuadro. La resolucion (guardia, reaccion,
// danio) sigue en fighter_receive_contact_002A4200 y fighter_take_hit_002A5430 (fighter_hit_clean.cpp).
// Como leer estas funciones: el comienzo de fighter_damage_tasks.cpp.

namespace {

constexpr std::uint32_t kBodyParts = 14u;
constexpr std::uint32_t kPartsThatReceive = 10u;  // las demas partes no reciben golpes
constexpr std::uint32_t kBodyPartBytes = 560u;
// Valores de objeto_golpe::clase.
constexpr std::uint32_t kClassNormal = 0u;
constexpr std::uint32_t kClassOne = 1u;
constexpr std::uint32_t kClassTwo = 2u;

constexpr std::initializer_list<std::uint32_t> kTechniques = {accion_luchador::tecnica_5, accion_luchador::tecnica_4, accion_luchador::tecnica_3,
                                                              accion_luchador::tecnica_2, accion_luchador::tecnica_1};

// La victima toma el empuje del ataque: velocidad hacia atras, su frenado, velocidad de subida y lo que se le descuenta al aturdimiento.
void take_push(Guest &g, std::uint32_t victim, std::uint32_t attack, Float speed) {
    g.write_float(victim + luchador::velocidad_horizontal, speed);
    g.write_float(victim + luchador::frenado_horizontal, g.read_float(attack + estado_luchador::ataque_frenado_horizontal));
    g.write_float(victim + luchador::velocidad_subida, g.read_float(attack + estado_luchador::ataque_velocidad_subida));
    g.write_float(victim + luchador::duracion_tambaleo, g.read_float(attack + estado_luchador::ataque_duracion_tambaleo));
}

// fighter_check_hits_002A40E0(a0 = luchador): atiende el primer contacto pendiente de sus partes, uno por llamada, si no es invulnerable.
// MOD-HOOK: filtro de contactos: aca se decide si el luchador puede recibir (tiempo_invulnerable) y que partes cuentan (kPartsThatReceive).
Task fighter_check_hits_002A40E0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t fighter_argument = g.arg(0);
    const std::uint32_t fighter = u32(fighter_argument);

    g.write8(fighter + luchador::chocan_bba, 0u);
    clean::leave_in_f0(c, clean::kZero);
    const bool vulnerable = clean::less_or_equal(c, g.read_float(fighter + luchador::tiempo_invulnerable), clean::kZero);
    g.cycles(11);
    if (!vulnerable) {
        g.cycles(6);
        co_return c.r[v0].d[0];
    }

    g.cycles(3);
    for (std::uint32_t index = 0u; index < kBodyParts; ++index) {
        if (index > 0u) co_await g.loop(0x002A4118u);
        bool touched = false;
        const std::uint32_t part = fighter + luchador::partes_golpeables + index * kBodyPartBytes;
        g.cycles(4);
        if (index < kPartsThatReceive) {
            const bool active = g.read8(part + objeto_golpe::efecto_activo) != 0u;
            g.cycles(10);
            if (active) {
                const std::uint32_t kind = g.read16(part + objeto_golpe::clase);
                const bool receives = kind == kClassNormal || kind == kClassOne;
                g.cycles(kind == kClassNormal ? 5 : receives ? 7 : 8);
                if (receives) {
                    touched = g.read16(part + objeto_golpe::contacto_pendiente) != 0u;
                    g.cycles(3);
                }
            }
        }
        if (touched) {
            const clean::FighterSlot slot = clean::fighter_slot(c, g.read32(part + objeto_golpe::luchador_que_toco));
            g.cycles(11);
            const std::uint64_t attacker = co_await g.invoke(fn::team_get_fighter_raw_0028A550, 0x002A41A8u, slot.team, slot.index);
            g.cycles(6);
            co_await g.invoke(fn::fighter_receive_contact_002A4200, 0x002A41C0u, fighter_argument, index, attacker, part, 0);
            g.write8(fighter + luchador::contacto_atendido, 1u);
            clean::leave_in_v1(c, 1u);
            g.cycles(9);
            co_return c.r[v0].d[0];
        }
        clean::leave_in_v1(c, index + 1u < kBodyParts ? 1u : 0u);
        g.cycles(5);
    }
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// fighter_try_receive_contact_from_source_002A3E70(a0 = victima, a1 = golpe que la toca, a2 = parte tocada): contacto con un golpe suelto (un
// proyectil, por ejemplo). Si la victima puede recibirlo toma de los datos del ataque el empuje y el estado alterado, y resuelve el contacto.
// Devuelve 1 si lo recibio.
// MOD-HOOK: golpes sueltos: filtro de contacto (invulnerable, parte o clase que no recibe) y empuje que se le copia a la victima.
Task fighter_try_receive_contact_from_source_002A3E70(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t victim_argument = g.arg(0), hit_argument = g.arg(1), part_argument = g.arg(2);
    const std::uint32_t victim = u32(victim_argument), hit = u32(hit_argument), part = u32(part_argument);

    clean::leave_in_f0(c, clean::kZero);
    const bool vulnerable = clean::less_or_equal(c, g.read_float(victim + luchador::tiempo_invulnerable), clean::kZero);
    g.cycles(vulnerable ? 20 : 19);
    if (!vulnerable) {
        clean::leave_in_v1(c, 1u);
        g.cycles(8);
        co_return 0u;
    }
    const std::uint32_t part_index = g.read16(part + objeto_golpe::indice_parte);
    g.cycles(4);
    if (part_index >= kPartsThatReceive) {
        clean::leave_in_v1(c, part_index);
        g.cycles(8);
        co_return 0u;
    }
    g.cycles(4);
    if (g.read16(part + objeto_golpe::clase) == kClassTwo) {
        clean::leave_in_v1(c, kClassTwo);
        g.cycles(8);
        co_return 0u;
    }

    const clean::FighterSlot slot = clean::fighter_slot(c, g.read32(hit + objeto_golpe::luchador_propio));
    g.cycles(11);
    const std::uint64_t attacker = co_await g.invoke(fn::team_get_fighter_raw_0028A550, 0x002A3F0Cu, slot.team, slot.index);

    // Sin rival, el que pega pasa a serlo.
    const std::uint32_t attack = hit + objeto_golpe::estado_ataque;
    const bool has_rival = g.read32(victim + luchador::rival) != 0u;
    g.cycles(4);
    Float speed;
    if (has_rival) {
        speed = g.read_float(attack + estado_luchador::ataque_velocidad_horizontal);
        g.cycles(1);
    } else {
        g.cycles(3);
        co_await g.invoke(fn::fighter_set_rival_002B0A80, 0x002A3F98u, victim_argument, attacker);
        g.cycles(2);
        speed = g.read_float(attack + estado_luchador::ataque_velocidad_horizontal);
        co_await g.loop(0x002A3F20u);
    }

    take_push(g, victim, attack, speed);
    g.cycles(12);
    co_await g.invoke(fn::fighter_status_set_pair_118_002B3D20, 0x002A3F50u, victim + luchador::estado,
                      g.read16(attack + estado_luchador::ataque_id_objeto_adjunto), attacker);
    g.cycles(4);
    co_await g.invoke(fn::fighter_status_set_effect_002B3CE0, 0x002A3F60u, victim + luchador::estado,
                      g.read16(attack + estado_luchador::ataque_estado_alterado), g.read_float(attack + estado_luchador::ataque_estado_duracion));
    g.cycles(6);
    co_await g.invoke(fn::fighter_receive_contact_002A4200, 0x002A3F78u, victim_argument, g.read16(part + objeto_golpe::indice_parte), attacker,
                      part_argument, hit_argument);
    g.write8(victim + luchador::contacto_atendido, 1u);
    clean::leave_in_v1(c, 1u);
    g.cycles(12);
    co_return 1u;
}

// fighter_copy_position_and_set_status_002A3FC0(a0 = victima, a1 = golpe suelto o 0, a2 = atacante): prepara a la victima antes de resolver el
// contacto. Cuerpo a cuerpo (a1 = 0) le copia el empuje y el estado alterado del ataque y devuelve 1. Con un golpe suelto eso ya lo hizo
// fighter_try_receive_contact_from_source_002A3E70: solo le pone rival si no tiene, y devuelve 0. Pese al nombre, no copia ninguna posicion.
// MOD-HOOK: empuje y estado alterado del golpe cuerpo a cuerpo: aca pasan del ataque a la victima (take_push).
Task fighter_copy_position_and_set_status_002A3FC0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t victim_argument = g.arg(0), loose_hit = g.arg(1), attacker_argument = g.arg(2);
    const std::uint32_t victim = u32(victim_argument);
    const bool has_rival = g.read32(victim + luchador::rival) != 0u;
    g.cycles(11);

    if (loose_hit != 0u) {
        if (!has_rival) {
            const std::uint32_t action = g.read16(victim + luchador::accion);
            clean::leave_in_v1(c, action);
            const bool in_technique = clean::is_one_of(c, action, kTechniques);
            g.cycles(in_technique ? 4 : 2);
            if (!in_technique) {
                g.cycles(3);
                co_await g.invoke(fn::fighter_set_rival_002B0A80, 0x002A40B0u, victim_argument, attacker_argument);
                g.cycles(2);
            }
            co_await g.loop(0x002A3FECu);
        }
        g.cycles(8);
        co_return 0u;
    }

    // Sin rival, el que pega pasa a serlo.
    const std::uint32_t attack = u32(attacker_argument) + luchador::estado;
    Float speed;
    if (has_rival) {
        speed = g.read_float(attack + estado_luchador::ataque_velocidad_horizontal);
        g.cycles(1);
    } else {
        g.cycles(2);
        co_await g.invoke(fn::fighter_set_rival_002B0A80, 0x002A40C0u, victim_argument, attacker_argument);
        g.cycles(2);
        speed = g.read_float(attack + estado_luchador::ataque_velocidad_horizontal);
        co_await g.loop(0x002A4004u);
    }
    take_push(g, victim, attack, speed);
    g.cycles(12);
    co_await g.invoke(fn::fighter_status_set_pair_118_002B3D20, 0x002A4034u, victim + luchador::estado,
                      g.read16(attack + estado_luchador::ataque_id_objeto_adjunto), attacker_argument);
    g.cycles(4);
    co_await g.invoke(fn::fighter_status_set_effect_002B3CE0, 0x002A4044u, victim + luchador::estado,
                      g.read16(attack + estado_luchador::ataque_estado_alterado), g.read_float(attack + estado_luchador::ataque_estado_duracion));
    g.cycles(8);
    co_return 1u;
}

// fighter_apply_contact_cosmo_time_scale_0029F7F0(a0 = atacante, a1 = victima, a2 = 1 si la victima hizo una guardia justa, a3 = golpe suelto o
// 0): lo que el contacto le deja al que pego: primer plano de la camara, freno del tiempo, cosmo y la marca de que conecto. Con guardia justa el
// medidor que le tocaba lo gana la victima, y el atacante queda frenado un momento.
// MOD-HOOK: cosmo por pegar: dato::cosmo_por_golpe y dato::cosmo_por_tecnica (parte del danio base; se bloquee o no el golpe).
// MOD-HOOK: guardia justa: medidor que gana la victima y freno del atacante (dato::guardia_justa_freno_*).
Task fighter_apply_contact_cosmo_time_scale_0029F7F0(Guest &g) {
    constexpr std::uint32_t kNoCloseup = 0xFFFFu;
    Cpu &c = *g.c;
    const std::uint64_t attacker_argument = g.arg(0);
    const std::uint32_t attacker = u32(attacker_argument), victim = u32(g.arg(1)), loose_hit = u32(g.arg(3));
    const std::uint32_t attacker_status = attacker + luchador::estado, victim_status = victim + luchador::estado;
    const bool just_guard = g.arg(2) != 0u;

    // Primer plano y freno del tiempo, solo para el grupo 0 (los personajes jugables, id menor que 29).
    g.write8(attacker + luchador::golpe_por_cerrar, 1u);
    g.cycles(16);
    const std::uint32_t group = clean::character_group(c, g.read16(attacker + luchador::id_personaje));
    if (group == 0u) co_await g.loop(0x0029F848u);
    g.cycles(3);
    if (group == 0u) {
        const bool special = clean::is_one_of(c, g.read16(attacker + luchador::accion),
                                              {accion_luchador::ataque, accion_luchador::tecnica_5, accion_luchador::tecnica_3, accion_luchador::tecnica_1,
                                               accion_luchador::tecnica_4, accion_luchador::tecnica_2, accion_luchador::revive});
        if (special) {
            const std::uint32_t combat = clean::current_combat(c);
            const bool without_entrance = g.read8(combat + combate::sin_entrada) != 0u;
            g.cycles(4);
            if (without_entrance) {
                const std::uint32_t closeup = g.read16(attacker + luchador::primer_plano_id);
                g.cycles(4);
                if (closeup != kNoCloseup) {
                    constexpr std::uint32_t kParameters[] = {
                        luchador::primer_plano_parametro_f12, luchador::primer_plano_parametro_f13, luchador::primer_plano_dur_escala,
                        luchador::primer_plano_escala_tiempo, luchador::primer_plano_parametro_f16, luchador::primer_plano_giro_b,
                        luchador::primer_plano_vel_distancia, luchador::primer_plano_vel_altura};
                    for (std::uint32_t i = 0u; i < std::size(kParameters); ++i) c.f[12u + i] = g.read32(attacker + kParameters[i]);  // f12 a f19
                    g.cycles(15);
                    co_await g.invoke(fn::fight_camera_request_closeup_003C1AD0, 0x0029F910u, combat + combate::camara_pelea, closeup,
                                      g.read16(attacker + luchador::primer_plano_duracion), g.read8(attacker + luchador::primer_plano_pedido),
                                      attacker_argument, g.read8(attacker + luchador::primer_plano_corte_final));
                    g.write8(attacker + luchador::primer_plano_pedido, 0u);
                    g.cycles(1);
                }
            }
        }

        const std::uint32_t attack = clean::attack_data(loose_hit, attacker);
        const bool slows_attacker = g.read16(attack + estado_luchador::ataque_freno_activo) != clean::kSlowOnlyVictim;
        g.cycles(6);
        if (slows_attacker) {
            g.cycles(4);
            co_await g.invoke(fn::time_scale_start_0013EF70, loose_hit != 0u ? 0x0029F93Cu : 0x0029FA98u, attacker_argument,
                              g.read_float(attack + estado_luchador::ataque_freno_duracion), g.read_float(attack + estado_luchador::ataque_freno_escala));
            if (loose_hit == 0u) {
                g.cycles(2);
                co_await g.loop(0x0029F940u);
            } else {
                g.cycles(1);
            }
        } else {
            if (loose_hit == 0u) co_await g.loop(0x0029F93Cu);
            g.cycles(1);
        }
    } else {
        g.cycles(1);
    }

    // Cosmo del que pega: una parte del danio base. Un golpe suelto solo da si sigue activo.
    const std::uint32_t disabled = clean::hits_disabled(c);
    clean::leave_in_v1(c, disabled);
    g.cycles(3);
    if (disabled == 0u) {
        Float cosmo = clean::kZero;
        g.cycles(3);
        if (loose_hit != 0u) {
            const bool active = g.read8(loose_hit + objeto_golpe::bandera_ataque_activo) != 0u;
            g.cycles(3);
            if (active) {
                cosmo = g.mul(g.read_float(dato::cosmo_por_tecnica), g.read_float(clean::attack_data(loose_hit, attacker) + estado_luchador::ataque_danio));
                g.cycles(4);
            }
        } else {
            const Float strength = g.read_float(attacker_status + estado_luchador::ataque_danio);
            const bool technique = clean::is_one_of(c, g.read16(attacker + luchador::accion), kTechniques);
            g.cycles(technique ? 4 : 3);
            cosmo = g.mul(strength, g.read_float(technique ? dato::cosmo_por_tecnica : dato::cosmo_por_golpe));
            co_await g.loop(0x0029F974u);
        }
        g.cycles(2);
        co_await g.invoke(fn::fighter_update_cosmo_002B43A0, 0x0029F97Cu, attacker_status, cosmo);
    }

    // Guardia justa: la victima gana el medidor que daba el ataque; el atacante pierde el suyo pendiente y se frena.
    g.cycles(2);
    if (just_guard) {
        const bool enabled = clean::hits_disabled(c) == 0u;
        g.cycles(4);
        if (enabled) {
            const Float strength = g.read_float(attacker_status + estado_luchador::ataque_danio);
            g.cycles(2);
            const Float points = (co_await g.invoke(fn::fighter_scale_by_30_capped_300_002B36D0, 0x0029F99Cu, strength)).f0;
            g.cycles(5);
            co_await g.invoke(fn::fighter_status_set_floats_284_288_002B42E0, 0x0029F9B0u, victim_status, g.mul(points, clean::kOne));
            g.cycles(2);
            const Float gauge = (co_await g.invoke(fn::scale_value_by_ramp_up_to_50_002B3670, 0x0029F9B8u, strength)).f0;
            g.cycles(6);
            co_await g.invoke(fn::fighter_status_add_pending_gauge_002B42D0, 0x0029F9D0u, victim_status, g.mul(gauge, clean::kOne));
            const std::uint32_t record_points = clean::to_u16_points(c, gauge);
            g.cycles(2);
            co_await g.invoke(fn::combat_stats_keep_max_at_24_003B5210, 0x0029FA1Cu, victim + luchador::registro_combate, record_points);
        }
        g.cycles(3);
        co_await g.invoke(fn::fighter_status_set_floats_284_288_002B42E0, 0x0029FA28u, attacker_status, clean::kZero);
        g.cycles(6);
        co_await g.invoke(fn::time_scale_start_0013EF70, 0x0029FA40u, attacker_argument, g.read_float(dato::guardia_justa_freno_duracion),
                          g.read_float(dato::guardia_justa_freno_escala));
    }

    // El que pega anota que conecto. Un golpe suelto activo se anota aparte.
    const std::uint32_t loose_active = loose_hit != 0u ? g.read8(loose_hit + objeto_golpe::bandera_ataque_activo) : 0u;
    g.cycles(loose_hit != 0u ? 6 : 3);
    if (loose_active != 0u) {
        clean::leave_in_v1(c, loose_active);
        g.write8(attacker + luchador::marca_golpe_suelto_conectado, 1u);
        g.cycles(4);
    } else {
        clean::leave_in_v1(c, 1u);
        g.cycles(5);
        g.write8(attacker + luchador::marca_golpe_conectado, 1u);
        co_await g.loop(0x0029FA68u);
    }
    g.cycles(9);
    co_return c.r[v0].d[0];
}

// ---- La ventana de botones ----

// fighter_hit_window_00295680(a0 = luchador, a1 = tipo): lo que pasa con la ventana abierta (luchador::ventana_tipo; -1: ninguna) cuando llega un suceso de ese tipo. Si es el que
// espera, la acierta; y si es una de las que saltan al acertar (ventana_conserva_cuadro) la cierra, lleva el movimiento a ventana_cuadro_al_fallar y devuelve 1. Con otro tipo
// devuelve 1 si la ventana es de las que saltan al fallar. Quien la abre: FighterCommand::open_window.
// MOD-HOOK: que una ventana se acierte con cualquier suceso: `expected` siempre en true.
Task fighter_hit_window_00295680(Guest &g) {
    constexpr std::uint64_t kNoWindow = ~std::uint64_t{0};
    Cpu &c = *g.c;
    const std::uint32_t fighter = u32(g.arg(0)), kind = u32(g.arg(1)) & 0xFFFFu;
    const std::uint64_t open = u64(i64(i16(g.read16(fighter + luchador::ventana_tipo))));

    clean::leave_in_v1(c, open);
    g.cycles(6);
    if (open == kNoWindow) {
        g.cycles(3);
        co_return 0u;
    }
    const bool expected = open == kind;
    const std::uint32_t jumps_on_hit = g.read8(fighter + luchador::estado + estado_luchador::ventana_conserva_cuadro);
    clean::leave_in_v1(c, jumps_on_hit);
    g.cycles(4);
    if (!expected) {
        g.cycles(jumps_on_hit == 0u ? 8 : 6);
        co_return jumps_on_hit == 0u ? 1u : 0u;
    }
    g.cycles(4);
    if (jumps_on_hit == 0u) {
        g.write8(fighter + luchador::ventana_acertada, 1u);
        clean::leave_in_v1(c, 1u);
        g.cycles(6);
        co_return 0u;
    }
    const Float target = g.read_float(fighter + luchador::estado + estado_luchador::ventana_cuadro_al_fallar);
    g.write16(fighter + luchador::ventana_tipo, u32(kNoWindow));
    g.write32(fighter + luchador::ventana_tiempo, 0u);
    g.write8(fighter + luchador::ventana_acertada, 0u);
    g.write8(fighter + luchador::ventana_recien_abierta, 0u);
    g.cycles(8);
    co_await g.invoke(fn::fighter_motion_set_frame_and_indices_0028F340, 0x002956F8u, fighter + luchador::pistas_movimiento, 1, target);
    g.cycles(4);
    co_return 1u;
}

// ---- Con que pego ----

// Lo que fighter_note_last_hit_00293FC0 anota en el registro de la pelea (+40): con que fue el ultimo golpe que dio.
namespace tipo_ultimo_golpe {
constexpr std::uint32_t big_bang_attack = 0u, tecnica = 1u, agarre = 2u, normal = 3u, onda_al_revivir = 4u, otro = 5u;
}  // namespace tipo_ultimo_golpe

// fighter_note_last_hit_00293FC0(a0 = el que pega, a1 = se lo bloquearon, a2 = fue un agarre): anota con que pego, segun la accion que esta haciendo. Una tecnica bloqueada cuenta como
// `otro`. Sin registro en uso no hace nada.
Task fighter_note_last_hit_00293FC0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t fighter = u32(g.arg(0)), record = fighter + luchador::registro_combate;
    const bool blocked = (g.arg(1) & 0xFFu) != 0u, grab = g.arg(2) != 0u;
    const std::uint32_t in_use = g.read8(record);

    clean::leave_in_v1(c, in_use);
    g.cycles(5);
    if (in_use != 0u) {
        const std::uint32_t action = g.read16(fighter + luchador::accion);
        const bool listed = clean::is_one_of(c, action, {accion_luchador::revive, accion_luchador::ataque, accion_luchador::tecnica_5, accion_luchador::tecnica_4,
                                                         accion_luchador::tecnica_3, accion_luchador::tecnica_2, accion_luchador::tecnica_1});
        std::uint32_t kind = tipo_ultimo_golpe::otro;
        if (action == accion_luchador::revive) {
            kind = tipo_ultimo_golpe::onda_al_revivir;
            g.cycles(4);
        } else if (action == accion_luchador::ataque) {
            kind = grab ? tipo_ultimo_golpe::agarre : tipo_ultimo_golpe::normal;
            g.cycles(7);
        } else if (listed) {
            if (!blocked) kind = tipo_ultimo_golpe::tecnica;
            g.cycles(8);
        } else if (action == accion_luchador::big_bang_attack) {
            kind = tipo_ultimo_golpe::big_bang_attack;
            g.cycles(6);
        } else {
            g.cycles(5);
        }
        co_await g.invoke(fn::set_half_at_40_if_active_byte_003B50F0, 0x0029408Cu, record, kind);
    }
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// ---- El objeto que lleva en la mano ----

// fighter_swap_attached_object_by_action_0029A970(a0 = luchador): en cada cuadro. Mientras recibe un golpe, esta en el aire o tendido, toma el objeto que le dejo el golpe y lo mueve, hasta que
// el metodo +92 del luchador contesta que ya no va. En cualquier otra accion suelta el que tenga.
Task fighter_swap_attached_object_by_action_0029A970(Guest &g) {
    constexpr std::uint32_t kStillHeldMethod = 92u;
    constexpr std::uint32_t kLeftByHit = luchador::estado + 118u, kObjectLeft = luchador::estado + 120u;  // el objeto que dejo el golpe: su numero y su puntero
    Cpu &c = *g.c;
    const std::uint64_t fighter_argument = g.arg(0);
    const std::uint32_t fighter = u32(fighter_argument);

    g.cycles(4);
    const bool reacting = clean::is_one_of(c, g.read16(fighter + luchador::estado_accion), {estado_accion::tendido, estado_accion::lanzado, estado_accion::golpeado});
    clean::leave_in_v1(c, reacting ? 1u : 0u);
    g.cycles(reacting ? 4 : 2);
    if (!reacting) {
        const clean::HeldObject held = clean::held_object(c, fighter);
        if (held.object != 0u) {
            co_await g.invoke(fn::forward_field3392_slot68_001F9EA0, 0x0029A9E4u, held.object + clean::kHeldObjectBody, fighter_argument, held.id);
            clean::forget_held_object(c, fighter);
        }
        g.cycles(held.object != 0u ? 6 : 4);
        co_return c.r[v0].d[0];
    }

    const std::uint32_t left_by_hit = g.read16(fighter + kLeftByHit);
    g.cycles(3);
    if (left_by_hit != 0u) {
        const clean::HeldObject held = clean::held_object(c, fighter);
        if (held.object != 0u) {
            co_await g.invoke(fn::forward_field3392_slot68_001F9EA0, 0x0029AA20u, held.object + clean::kHeldObjectBody, fighter_argument, held.id);
            clean::forget_held_object(c, fighter);
        }
        const std::uint32_t object = g.read32(fighter + kObjectLeft);
        g.cycles(3);
        if (object != 0u) {
            const std::uint32_t id = g.read16(fighter + kLeftByHit);
            g.write16(fighter + luchador::id_objeto_adjunto, id);
            g.write32(fighter + luchador::objeto_adjunto, object);
            g.cycles(8);
            co_await g.invoke(fn::call_member_method60_001F9F20, 0x0029AA54u, object + clean::kHeldObjectBody, fighter_argument, id);
        }
        g.cycles(2);
        co_await g.invoke(fn::clear_fields_118_and_120_002B3D30, 0x0029AA5Cu, fighter + luchador::estado);
        g.cycles(2);
    } else {
        g.cycles(1);
    }

    const std::uint32_t id = g.read16(fighter + luchador::id_objeto_adjunto);
    g.cycles(2);
    if (id == 0u) {
        co_await g.loop(0x0029AA7Cu);
    } else {
        const std::uint32_t object = g.read32(fighter + luchador::objeto_adjunto);
        g.cycles(2);
        co_await g.loop(0x0029AA68u);
        g.cycles(2);
        if (object != 0u) {
            g.cycles(3);
            co_await g.invoke(fn::call_member_method64_001F9EE0, 0x0029AA7Cu, object + clean::kHeldObjectBody, fighter_argument, id);
        }
    }

    g.cycles(4);
    const std::uint32_t still_held = u8(co_await g.invoke(g.read32(g.read32(fighter + luchador::tabla_virtual) + kStillHeldMethod), 0x0029AA8Cu, fighter_argument));
    clean::leave_in_v1(c, still_held);
    g.cycles(3);
    if (still_held != 0u) {
        g.cycles(4);
        co_return c.r[v0].d[0];
    }
    const clean::HeldObject held = clean::held_object(c, fighter);
    if (held.object != 0u) {
        co_await g.invoke(fn::forward_field3392_slot68_001F9EA0, 0x0029AABCu, held.object + clean::kHeldObjectBody, fighter_argument, held.id);
        clean::forget_held_object(c, fighter);
    }
    g.cycles(2);
    co_await g.invoke(fn::clear_fields_118_and_120_002B3D30, 0x0029AACCu, fighter + luchador::estado);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// ---- Cerrar un ataque ----

// fighter_close_attack_0029FB30(a0 = luchador): lo que dejo pendiente el ataque anterior, salvo que a este luchador lo este moviendo otro. Al cambiar de accion (kAttackLeft): apaga las 14
// partes, los datos del ataque vuelven a los de fabrica y el cuerpo a su tamanio. Despues de conectar un golpe (luchador::golpe_por_cerrar): solo apaga las partes.
Task fighter_close_attack_0029FB30(Guest &g) {
    constexpr std::uint32_t kHeldTable = 16u, kIsHeldMethod = 32u;  // de luchador::puntero_base_virtual: si a este luchador lo mueve otro
    constexpr std::uint32_t kAttackLeft = 16913u;                   // lo prende fighter_set_action_0029E440
    Cpu &c = *g.c;
    const std::uint64_t fighter_argument = g.arg(0);
    const std::uint32_t fighter = u32(fighter_argument), model = fighter + luchador::modelo, status = fighter + luchador::estado;
    const auto pending = [&](std::uint32_t mark) {
        const std::uint32_t left = g.read8(fighter + mark);
        clean::leave_in_v1(c, left);
        g.cycles(3);
        return left != 0u;
    };

    const std::uint32_t mover = g.read32(fighter + luchador::puntero_base_virtual);
    g.cycles(9);
    const std::uint64_t held = co_await g.invoke(g.read32(g.read32(mover + kHeldTable) + kIsHeldMethod), 0x0029FB54u, mover);
    g.cycles(2);
    if (held != 0u) {
        g.cycles(4);
        co_return c.r[v0].d[0];
    }
    if (pending(kAttackLeft)) {
        g.write8(fighter + kAttackLeft, 0u);
        g.cycles(3);
        co_await g.invoke(fn::fighter_reset_14_record_slots_0028DBD0, 0x0029FB88u, model);
        g.cycles(2);
        co_await g.invoke(fn::fighter_status_reset_attack_002B4D00, 0x0029FB90u, status);
        g.cycles(3);
        co_await g.invoke(fn::set_halfword_at_58_002B4CF0, 0x0029FB9Cu, status, 0);
        g.cycles(3);
        co_await g.invoke(fn::fighter_set_body_sphere_002B0A00, 0x0029FBA8u, fighter_argument, g.read16(fighter + luchador::id_personaje));
        g.write8(fighter + luchador::golpe_por_cerrar, 0u);
        g.cycles(2);
        co_await g.loop(0x0029FB68u);
    }
    if (pending(luchador::golpe_por_cerrar)) {
        g.write8(fighter + luchador::golpe_por_cerrar, 0u);
        g.cycles(3);
        co_await g.invoke(fn::effect_entries_reset_14_blocks_0028D260, 0x0029FBBCu, model);
        g.cycles(2);
        co_await g.invoke(fn::fighter_empty_hook_stub_0028D1D0, 0x0029FBC4u, model);
        g.cycles(2);
        co_await g.loop(0x0029FB74u);
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// ---- Quien puede tocar a quien: la tabla del combate y la prueba segun la forma de cada uno ----

// camara_pelea::tabla_efectos: 202 punteros a objeto_golpe (0 = lugar libre) y cuantos hay. Los cuadrados van en los diez primeros lugares y los demas, en los que siguen.
// Los saca remove_object_from_202_table_0028BCE0.
struct HitTable {
    static constexpr std::uint32_t kSquarePlaces = 10u, kOtherPlaces = 192u;
    static constexpr std::uint32_t kCount = 808u;                         // std::uint16_t, en la tabla
    static constexpr std::uint32_t kPlaceOfObject = 494u;                 // std::uint16_t, en el objeto_golpe
    static constexpr std::uint32_t kShapeMethod = 16u, kPartMethod = 20u;  // de objeto_golpe::tabla_virtual: su forma (16 bits), y la parte que ofrece para que la toquen, o 0
    static constexpr std::uint32_t kSphere = 0u, kSwept = 1u, kSquare = 2u;  // las formas; kSwept: barre desde donde estaba en el cuadro anterior

    static std::uint32_t method(Guest &g, std::uint64_t object, std::uint32_t slot) { return g.read32(g.read32(u32(object) + objeto_golpe::tabla_virtual) + slot); }
    // Desde que lugar busca y cuantos mira, segun lo que contesto el objeto.
    static std::uint32_t first_place(Guest &g, std::uint64_t shape) {
        const bool square = u16(shape) == kSquare;
        g.cycles(square ? 5 : 6);
        return square ? 0u : kSquarePlaces;
    }
    static std::uint32_t places(Guest &g, std::uint64_t shape) {
        const bool square = u16(shape) == kSquare;
        g.cycles(square ? 5 : 6);
        return square ? kSquarePlaces : kOtherPlaces;
    }
};
// La busqueda del primer lugar libre. Sin ninguno, el original sigue igual: escribe el objeto en la direccion 0, le deja como numero de lugar lo que habia en un registro (`number`, que por eso
// lo da quien llama) y suma 1 a la cuenta. Se conserva.
struct FreePlace {
    std::uint32_t table, place, end, address = 0u;

    // Una vuelta. true = estaba ocupado y quedan lugares por mirar.
    bool occupied(Guest &g) {
        const std::uint32_t at = table + 4u * place;
        g.cycles(6);
        if (g.read32(at) == 0u) {
            g.cycles(2);
            address = at;
            return false;
        }
        ++place;
        g.cycles(5);
        return place < end;
    }
    bool found() const { return address != 0u; }
    void put(Guest &g, std::uint32_t object, std::uint32_t &number) {
        if (found()) number = place;
        g.write32(address, object);
        g.write16(object + HitTable::kPlaceOfObject, number);
        const std::uint32_t count = g.read16(table + HitTable::kCount) + 1u;
        g.write16(table + HitTable::kCount, count);
        clean::leave_in_v1(*g.c, count);
    }
};

// combat_register_object_in_kind_slot_0028BD40(a0 = tabla, a1 = objeto_golpe): lo anota entre los que pueden tocarse.
// MOD-HOOK: que algo no pegue ni reciba golpes: no anotarlo aca (y no llamar despues a remove_object_from_202_table_0028BCE0).
Task combat_register_object_in_kind_slot_0028BD40(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t table = u32(g.arg(0));
    const std::uint64_t object = g.arg(1);
    std::uint32_t number = c.r[s1].w[0];

    g.cycles(12);
    const std::uint32_t first = HitTable::first_place(g, co_await g.invoke(HitTable::method(g, object, HitTable::kShapeMethod), 0x0028BD70u, object));
    g.cycles(5);
    const std::uint64_t shape = co_await g.invoke(HitTable::method(g, object, HitTable::kShapeMethod), 0x0028BDA0u, object);
    FreePlace search{table, first, first + HitTable::places(g, shape)};
    g.cycles(6);
    while (search.occupied(g)) co_await g.loop(0x0028BDD4u);
    g.cycles(search.found() ? 12 : 13);
    search.put(g, u32(object), number);
    co_return shape;
}

// combat_register_object_and_set_fields_0028CCD0(a0 = luchador::modelo del que lo suelta, a1 = objeto_golpe, a2 = objeto_golpe::clase, a3 y t0 = la reaccion que provoca, parado y en el aire,
// f12 = radio): anota un golpe suelto entre los que pueden tocarse, le pone duenio y lo enciende.
// MOD-HOOK: el tamanio de los golpes sueltos: `radius`.
Task combat_register_object_and_set_fields_0028CCD0(Guest &g) {
    constexpr std::uint32_t kOwner = 6928u;                         // del modelo: equipo << 16 | lugar
    constexpr std::uint32_t kStandingCode = 498u, kAirCode = 500u;  // de objeto_golpe, std::uint16_t
    constexpr std::uint32_t kSizes = 160u;                          // en la pila: Vec4 (radio, radio, radio, 1)
    Cpu &c = *g.c;
    const std::uint32_t model = u32(g.arg(0)), kind = u32(g.arg(2)), standing = u32(g.arg(3)), in_air = c.r[t0].w[0];
    const std::uint64_t object = g.arg(1);
    const std::uint32_t self = u32(object), table = clean::current_combat(c) + combate::camara_pelea + camara_pelea::tabla_efectos, sizes = c.r[sp].w[0] + kSizes;
    const Float radius = clean::float_argument(c);
    std::uint32_t number = c.r[s5].w[0];

    g.cycles(23);
    const std::uint32_t first = HitTable::first_place(g, co_await g.invoke(HitTable::method(g, object, HitTable::kShapeMethod), 0x0028CD2Cu, object));
    g.cycles(5);
    const std::uint32_t count = HitTable::places(g, co_await g.invoke(HitTable::method(g, object, HitTable::kShapeMethod), 0x0028CD5Cu, object));
    FreePlace search{table, first, first + count};
    g.cycles(6);
    while (search.occupied(g)) co_await g.loop(0x0028CD90u);
    if (!search.found()) g.cycles(2);
    search.put(g, self, number);

    g.write32(self + objeto_golpe::luchador_propio, g.read32(model + kOwner));
    g.write16(self + objeto_golpe::clase, kind);
    g.write16(self + objeto_golpe::contacto_pendiente, 0u);
    g.write16(self + kStandingCode, standing);
    g.write16(self + kAirCode, in_air);
    g.write16(self + objeto_golpe::codigo_reaccion, 0u);
    g.write16(self + objeto_golpe::codigo_reaccion_aerea, 1u);
    for (std::uint32_t axis = 0u; axis < 4u; ++axis) g.write_float(sizes + 4u * axis, axis < 3u ? radius : clean::kOne);
    g.cycles(22);
    const std::uint64_t result = co_await g.invoke(fn::object_store_middle_float_and_call_0016AF20, 0x0028CE24u, object, sizes);
    g.write8(self + objeto_golpe::efecto_activo, 1u);
    clean::leave_in_v1(c, 1u);
    g.cycles(14);
    co_return result;
}

// Anota `kNumber` partes del cuerpo desde la `kFirst`. Retornos y ciclos del original, que en las dos son otros.
struct PartsBacks {
    std::uint32_t first_shape, second_shape, search, again;
    int start, end, lost;
};
template <std::uint32_t kFirst, std::uint32_t kNumber, PartsBacks kAt>
Task register_body_parts(Guest &g) {
    constexpr std::uint32_t kParts = luchador::partes_golpeables - luchador::modelo;
    Cpu &c = *g.c;
    const std::uint32_t model = u32(g.arg(0)), table = u32(g.arg(1));
    std::uint32_t number = c.r[s2].w[0];
    std::uint64_t shape = 0u;

    g.cycles(12);
    for (std::uint32_t i = 0u;;) {
        const std::uint32_t part = model + kParts + kBodyPartBytes * (kFirst + i);
        g.cycles(kAt.start);
        const std::uint32_t first = HitTable::first_place(g, co_await g.invoke(HitTable::method(g, part, HitTable::kShapeMethod), kAt.first_shape, part));
        g.cycles(5);
        shape = co_await g.invoke(HitTable::method(g, part, HitTable::kShapeMethod), kAt.second_shape, part);
        FreePlace search{table, first, first + HitTable::places(g, shape)};
        g.cycles(6);
        while (search.occupied(g)) co_await g.loop(kAt.search);
        if (!search.found()) g.cycles(kAt.lost);
        search.put(g, part, number);
        g.cycles(kAt.end);
        if (++i == kNumber) break;
        co_await g.loop(kAt.again);
    }
    clean::leave_in_v1(c, 0u);
    g.cycles(10);
    co_return shape;
}
// fighter_register_ten_objects_in_slots_0028D080 y fighter_register_four_blocks_in_slots_0028CF10(a0 = luchador::modelo, a1 = tabla): anotan las partes del cuerpo al entrar en un equipo: las diez
// que reciben golpes y, solo en los personajes de character_group 0, las cuatro que nada mas pegan.
constexpr auto fighter_register_ten_objects_in_slots_0028D080 = register_body_parts<0u, kPartsThatReceive, PartsBacks{0x0028D0E0u, 0x0028D110u, 0x0028D144u, 0x0028D0B0u, 12, 9, 1}>;
constexpr auto fighter_register_four_blocks_in_slots_0028CF10 =
    register_body_parts<kPartsThatReceive, kBodyParts - kPartsThatReceive, PartsBacks{0x0028CF74u, 0x0028CFA4u, 0x0028CFD8u, 0x0028CF40u, 13, 15, 2}>;

// Contra la parte que ofrece el otro. `kPartFirst`: la prueba la recibe en a0, delante de quien pregunta.
template <std::uint32_t kTest, bool kPartFirst, std::uint32_t kPartBack, std::uint32_t kTestBack>
Task test_against_part(Guest &g) {
    const std::uint64_t self = g.arg(0), other = g.arg(1);
    g.cycles(8);
    const std::uint64_t part = co_await g.invoke(HitTable::method(g, other, HitTable::kPartMethod), kPartBack, other);
    g.cycles(2);
    if (part == 0u) {
        g.cycles(6);
        co_return 0u;
    }
    g.cycles(3);
    const std::uint64_t touches = co_await g.invoke(kTest, kTestBack, kPartFirst ? part : self, kPartFirst ? self : part);
    g.cycles(6);
    co_return touches & 0xFFu;
}
// Las cinco (a0 = quien pregunta, a1 = el otro) -> v0: se tocan?
constexpr auto collision_square_against_sphere_0028C030 = test_against_part<fn::collision_test_sphere_against_oriented_quad_0028BF00, true, 0x0028C050u, 0x0028C064u>;
constexpr auto collision_sphere_against_square_0028C090 = test_against_part<fn::collision_test_sphere_against_oriented_quad_0028BF00, false, 0x0028C0B0u, 0x0028C0C4u>;
constexpr auto collision_square_against_swept_point_0028C250 = test_against_part<fn::collision_test_swept_point_against_oriented_quad_0028C0F0, true, 0x0028C270u, 0x0028C284u>;
constexpr auto collision_swept_point_against_square_0028C2B0 = test_against_part<fn::collision_test_swept_point_against_oriented_quad_0028C0F0, false, 0x0028C2D0u, 0x0028C2E4u>;
constexpr auto collision_swept_spheres_0028C660 = test_against_part<fn::collision_test_swept_sphere_against_sphere_0028C540, false, 0x0028C680u, 0x0028C694u>;

// collision_dispatch_pair_by_kind_0028CA20(a0 = quien prueba, a1 = el otro) -> v0: se tocan? Elige la prueba segun la forma de cada uno. Dos cuadrados no se tocan nunca.
// MOD-HOOK: la prueba de contacto entre dos golpes, o entre un golpe y un cuerpo: contestar 0 para que se atraviesen.
Task collision_dispatch_pair_by_kind_0028CA20(Guest &g) {
    struct Test {
        std::uint32_t target, back;
        int after;
    };
    struct Row {
        std::uint32_t ask_back;
        Test square, swept, sphere;  // segun la forma del otro
    };
    constexpr std::uint32_t kSpheres = fn::vec3_sq_distance_less_than_sq_sum_of_f144_0016AE70;
    constexpr Row kRows[] = {  // la del cuadrado, la del que barre y la de la esfera
        {0x0028CB94u, {0u, 0u, 0}, {fn::collision_square_against_swept_point_0028C250, 0x0028CBE0u, 1}, {fn::collision_square_against_sphere_0028C030, 0x0028CBCCu, 2}},
        {0x0028CB1Cu, {fn::collision_swept_point_against_square_0028C2B0, 0x0028CB7Cu, 2}, {fn::collision_swept_spheres_0028C660, 0x0028CB68u, 2},
         {fn::collision_sphere_check_first_divides_vec4_0028C7E0, 0x0028CB54u, 2}},
        {0x0028CAA4u, {fn::collision_sphere_against_square_0028C090, 0x0028CB04u, 2}, {fn::collision_sphere_check_then_divide_vec4_0028C910, 0x0028CAF0u, 2}, {kSpheres, 0x0028CADCu, 2}},
    };
    // El original compara con 2, con 1 y con 0, en ese orden.
    const auto compare = [&g](std::uint32_t shape) { g.cycles(shape == HitTable::kSquare ? 4 : shape == HitTable::kSwept ? 7 : shape == HitTable::kSphere ? 9 : 11); };
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0), other = g.arg(1);

    g.cycles(10);
    const std::uint64_t quick = co_await g.invoke(HitTable::method(g, self, HitTable::kShapeMethod), 0x0028CA48u, self);
    g.cycles(3);
    if (u16(quick) == HitTable::kSphere) {
        g.cycles(4);
        const std::uint64_t other_quick = co_await g.invoke(HitTable::method(g, other, HitTable::kShapeMethod), 0x0028CC00u, other);
        g.cycles(3);
        if (u16(other_quick) == HitTable::kSphere) {
            g.cycles(3);
            const std::uint64_t touches = co_await g.invoke(kSpheres, 0x0028CC18u, self, other);
            g.cycles(6);
            co_return touches;
        }
        co_await g.loop(0x0028CA54u);
    }

    g.cycles(5);
    const std::uint32_t shape = u16(co_await g.invoke(HitTable::method(g, self, HitTable::kShapeMethod), 0x0028CA68u, self));
    clean::leave_in_v1(c, shape);
    compare(shape);
    if (shape > HitTable::kSquare) {
        g.cycles(7);
        co_return 0u;
    }
    const Row &row = kRows[HitTable::kSquare - shape];
    g.cycles(4);
    const std::uint32_t other_shape = u16(co_await g.invoke(HitTable::method(g, other, HitTable::kShapeMethod), row.ask_back, other));
    clean::leave_in_v1(c, other_shape);
    compare(other_shape);
    const Test &test = other_shape == HitTable::kSquare ? row.square : other_shape == HitTable::kSwept ? row.swept : row.sphere;
    std::uint64_t touches = 0u;
    if (other_shape <= HitTable::kSquare && test.target != 0u) {
        g.cycles(3);
        touches = (co_await g.invoke(test.target, test.back, self, other)) & 0xFFu;
        g.cycles(test.after);
    }
    g.cycles(8);
    co_return touches;
}

}  // namespace
