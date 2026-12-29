// fighter: un cuadro entero de un luchador, fase por fase, en C++ comun (etapa 4). Lo incluye overrides_clean.cpp, despues de
// fighter_clean.cpp.
//
// Sus puntos de retorno no estan en config/overrides.txt: lo que sobrevive a una llamada va en los registros y la pila del original (ver "Funciones que
// llaman a otras sin ser corrutinas" en fighter_clean.cpp).
// Comprobacion: python tools/re/etapa4_check.py 29FC50

namespace clean {

// Las fases estan en el orden en que corren (run_frame). Cada una puede leer lo que dejo escrito la anterior: cambiar el orden cambia la pelea.
struct FighterUpdate {
    static constexpr OriginalFrame kFrame{432u, 16u, 8u, true};  // f20 a f23 van abajo de todo
    // En la pila. En kMove y kHeldMove: donde esta el nodo y, 16 bytes despues, cuanto se movio.
    static constexpr std::uint32_t kMove = 176u, kHeldMove = 224u, kRivalMatrix = 256u, kEffectPlace = 336u, kGlow = 352u, kTint = 368u;
    static constexpr std::uint32_t kStageAmbient = 384u, kShifted = 400u, kLight = 416u;

    // Efectos de estado (indices en estado_luchador::efectos). Los que frenan el tiempo estan en fighter_clean.cpp.
    enum Effect : std::uint32_t { kFastBigBang = 7u, kPoison = 12u, kRegeneration = 13u, kStrongRegeneration = 14u, kTinted = 16u };
    enum BigBangClock : std::uint64_t { kBigBangSound = 1u, kBigBangHum = 2u };  // lo que contesta el reloj del Big Bang Attack; con otra cosa no suena nada

    // Campos sin nombre seguro. Los del modelo se cuentan desde el luchador.
    static constexpr std::uint32_t kModelShift = 144u;        // tres decimales que se le restan a la posicion del nodo 1 del modelo
    static constexpr std::uint32_t kModelStepping = 1080u;    // 0 mientras avanza la animacion
    static constexpr std::uint32_t kLookTarget = 1840u;       // adonde mira cuando sigue al rival
    static constexpr std::uint32_t kAnimationSpeed = 3544u, kModelByte3556 = 3556u, kModelWord3560 = 3560u, kModelWord3564 = 3564u;
    static constexpr std::uint32_t kByte17081 = 17081u;       // se pone en 1 en cada cuadro; tambien lo hace la carga
    static constexpr std::uint32_t kLooksAtRival = kByte16984;
    // De cada una de las 14 partes golpeables. Las diez primeras son del cuerpo; las otras cuatro ademas se apagan al vencer.
    static constexpr std::uint32_t kPartBytes = 560u, kPartHits = 7632u, kPartMark = 7644u, kPartOn = 7616u, kParts = 14u, kBodyParts = 10u;
    // Los tres juegos de luces: el objeto (con su tabla en +32) y, en el metodo +16, cambiarle el color.
    static constexpr std::uint32_t kAmbientObject = luchador::estado + estado_luchador::objeto_vector_luz, kLightObjects = luchador::estado + estado_luchador::filtros_vector_celda;
    static constexpr std::uint32_t kLightTable = 32u, kSetColorMethod = 16u, kLightDirection = 48u, kLightBytes = 64u, kLights = 2u;
    static constexpr std::uint32_t kStageLightBytes = 176u, kFirstStageLight = 48u;  // de dato::luces_por_escenario: el color del ambiente y las dos luces

    static constexpr std::uint32_t kHeldTable = 16u, kIsHeldMethod = 32u;  // de luchador::puntero_base_virtual: si a este luchador lo mueve otro
    static constexpr std::uint32_t kMatrixMethod = 64u, kCanFightMethod = 92u, kFollowTrackMethod = 388u;
    static constexpr std::uint32_t kFrameCount = 16u, kLoops = 42u;  // de luchador::datos_movimiento_actual y de datos_accion_actual
    static constexpr std::uint32_t kHeldInputs[] = {65u, 66u, 67u, 68u};  // del control: cualquiera prendido, no esta peleando
    static constexpr std::uint32_t kTeamSlots = 16u;

    static constexpr std::uint32_t kNoWindow = 0xFFFFu;
    static constexpr std::uint32_t kBigBangHumSound = 49u, kBigBangEffect = 31u, kUnstoppableBigBang = 4u, kFlameLevels = 7u, kStrongFlame = 5u;
    static constexpr Float kBigBangEffectEvery{f32(10.0f)}, kBigBangEffectRewind{f32(11.0f)};
    static constexpr Float kFadeSpeed{f32(0.2f)}, kGaugeGlow{f32(1.33f)};
    static constexpr Float kMaxLife{f32(200.0f)}, kLeastLife{f32(1.0f)}, kFramesPerSecond{f32(60.0f)}, kBigBangInvulnerable{f32(60.0f)};

    Cpu &c;
    std::uint32_t depth, frame;
    Guest g{&c, depth};
    // Lo que sobrevive a una llamada, donde lo busca la traduccion original.
    std::uint64_t &fighter = c.r[s2].d[0];
    std::uint32_t &elapsed = c.f[21];  // los cuadros que pasaron para este luchador, con sus efectos

    std::uint32_t at(std::uint32_t field) const { return u32(fighter) + field; }
    std::uint32_t status() const { return at(luchador::estado); }
    Float value(std::uint32_t field) const { return Float{ld32(at(field))}; }
    static Float global(std::uint32_t address) { return Float{ld32(address)}; }
    std::uint64_t answer() const { return c.r[v0].d[0]; }
    static std::uint32_t method(std::uint32_t object, std::uint32_t slot) { return ld32(ld32(object + luchador::tabla_virtual) + slot); }

    // Todo lo que devuelve bool: false = una llamada no volvio, hay que salir sin tocar nada.
    template <class... A> bool ask(int cycles, std::uint32_t target, std::uint32_t back, A... values) {
        cost(c, cycles);
        return call_game(c, depth, target, back, values...);
    }
    bool jump(std::uint32_t resume) { return !cut_point(c, resume); }  // saltos del original donde el juego puede cortar
    bool ask_effect(int cycles, std::uint32_t effect, std::uint32_t back, bool &active) {
        if (!ask(cycles, fn::fighter_status_has_effect_002B3C50, back, status(), effect)) return false;
        active = answer() != 0u;
        cost(c, 2);
        return true;
    }

    // Los cuadros que pasaron para este luchador: lo mismo que slow_step (fighter_clean.cpp), en el registro `step`, que es f20, f21 o f22 segun la fase.
    bool own_step(int cycles, std::uint32_t &step, Float from, const SlowStepReturns &back) {
        const auto slow_down = [&](std::uint32_t scale) { step = g.mul(Float{step}, global(scale)).bits; };
        bool slowed = false;
        step = from.bits;
        if (!ask_effect(cycles, kEffectSlow11, back.slow_11, slowed)) return false;
        if (slowed) {
            slow_down(dato::escala_tiempo_efecto_11);
            cost(c, 3);
        } else {
            if (!ask_effect(3, kEffectSlow10, back.slow_10, slowed)) return false;
            if (slowed) {
                slow_down(dato::escala_tiempo_efecto_10);
                cost(c, 4);
            }
            if (!jump(back.scaled)) return false;
        }
        if (!ask_effect(3, kEffectSlow15, back.slow_15, slowed)) return false;
        if (slowed) {
            slow_down(dato::escala_tiempo_efecto_15);
            cost(c, 3);
        }
        return true;
    }
    bool own_step(std::uint32_t &step, const SlowStepReturns &back) { return own_step(4, step, value(luchador::dt), back); }

    // Si es del plantel comun (id menor que 29): los demas no tienen cosmo ni medidor.
    bool ask_common(int cycles, std::uint32_t resume, bool &common) {
        const std::uint32_t group = character_group(c, ld16(at(luchador::id_personaje)));
        cost(c, cycles);
        c.r[v0].d[0] = group;
        common = group == 0u;
        return !common || jump(resume);
    }

    // ---- Relojes ----

    bool ask_held(int cycles, std::uint32_t back, bool &held) {
        const std::uint32_t mover = ld32(at(luchador::puntero_base_virtual));
        if (!ask(cycles, ld32(ld32(mover + kHeldTable) + kIsHeldMethod), back, mover)) return false;
        held = answer() != 0u;
        cost(c, 2);
        return true;
    }
    // Cuanto se movio: donde esta el nodo menos la posicion del luchador.
    void measure_move(std::uint32_t scratch, Reg through) {
        const std::uint32_t node = frame + scratch, move = node + 16u;
        g.copy128(ld32(at(luchador::puntero_nodo)) + 48u, node, through);
        for (const std::uint32_t axis : {8u, 4u, 0u}) {
            const Float moved = g.sub(g.read_float(node + axis), value(luchador::pos_x + axis));
            g.write_float(move + axis, moved);
            leave_in_f0(c, moved);
        }
        g.write_float(move + 12u, kOne);
        g.copy128(move, at(luchador::delta_x), through);
    }
    // Cuantos cuadros le quedan a cada parte que esta golpeando.
    bool step_parts() {
        std::uint64_t &part = c.r[a1].d[0];
        cost(c, 1);
        for (part = 0u;;) {
            const std::uint32_t timer_at = at(luchador::temporizador_ranuras) + u32(part), left = ld8(timer_at);
            cost(c, 5);
            if (left == 0u) {
                cost(c, 1);
            } else {
                st8(timer_at, u8(left - 1u));
                cost(c, 5);
                if (left == 1u) {
                    const std::uint32_t expired = at(u32(part) * kPartBytes);
                    st16(expired + kPartHits, 0u);
                    st16(expired + kPartMark, 0u);
                    cost(c, 11);
                    if (part >= kBodyParts) {
                        st8(expired + kPartOn, 0u);
                        cost(c, 2);
                    }
                }
                if (!jump(0x0029FD18u)) return false;
            }
            ++part;
            cost(c, 5);
            if (part >= kParts) return true;
            if (!jump(0x0029FD00u)) return false;
        }
    }
    bool remember_place() {
        st8(at(kByte17081), 1u);
        bool held = false;
        if (!ask_held(7, 0x0029FD48u, held)) return false;
        if (held) return true;
        g.copy128(ld32(at(luchador::puntero_nodo)) + 48u, at(luchador::posicion_previa), v0);
        cost(c, 4);
        return jump(0x0029FD50u);
    }
    // La ventana del movimiento para encadenar (la abre el guion del movimiento). Si se cierra sin que la acierten, el movimiento salta a otro cuadro.
    void close_window() {
        st16(at(luchador::ventana_tipo), u16(kNoWindow));
        st32(at(luchador::ventana_tiempo), 0u);
        st8(at(luchador::ventana_acertada), 0u);
        st8(at(luchador::ventana_recien_abierta), 0u);
    }
    bool step_window() {
        std::uint32_t &step = c.f[20];
        if (!own_step(step, {0x0029FD60u, 0x002A0AE4u, 0x0029FD74u, 0x0029FD80u})) return false;
        const auto open = [&] { return ld16(at(luchador::ventana_tipo)) != kNoWindow; };
        const bool just_opened = ld8(at(luchador::ventana_recien_abierta)) != 0u;
        cost(c, 3);
        if (just_opened) {
            st8(at(luchador::ventana_recien_abierta), 0u);
            cost(c, 2);
            if (!jump(0x0029FDDCu)) return false;
        } else {
            cost(c, 4);
            if (open()) {
                const Float left = g.sub(value(luchador::ventana_tiempo), Float{step});
                g.write_float(at(luchador::ventana_tiempo), left);
                const bool over = less_or_equal(c, left, kZero);
                cost(c, over ? 11 : 7);
                if (over) close_window();
            }
        }
        cost(c, 4);
        if (!open()) return true;
        cost(c, 3);
        if (ld8(status() + estado_luchador::ventana_conserva_cuadro) != 0u) return true;
        cost(c, 3);
        if (ld8(at(luchador::ventana_acertada)) != 0u) return true;
        const Float missed_frame{ld32(status() + estado_luchador::ventana_cuadro_al_fallar)};
        close_window();
        return ask(8, fn::fighter_motion_set_frame_and_indices_0028F340, 0x0029FE24u, at(luchador::pistas_movimiento), 1, missed_frame);
    }

    // ---- La accion, los golpes y el movimiento ----

    bool act() {
        return ask(3, fn::fighter_motion_events_coroutine_0028E7F0, 0x0029FE30u, at(luchador::pistas_movimiento), Float{elapsed}) &&
               ask(2, fn::fighter_check_hits_002A40E0, 0x0029FE38u, fighter) && ask(2, fn::fighter_dispatch_action_0029E7C0, 0x0029FE40u, fighter) &&
               ask(2, fn::fighter_integrate_velocity_002A62C0, 0x0029FE48u, fighter) && ask(2, fn::fighter_review_rival_0029F010, 0x0029FE50u, fighter);
    }

    // ---- La animacion ----

    bool step_animation() {
        std::uint32_t &step = c.f[20];
        if (!own_step(4, step, value(luchador::escala_tiempo), {0x0029FE60u, 0x002A0B10u, 0x0029FE74u, 0x0029FE80u})) return false;
        const Float speed = g.mul(value(luchador::escala_animacion), Float{step});
        st32(at(kModelWord3564), 0u);
        st32(at(kModelWord3560), 0u);
        st8(at(kModelByte3556), 0u);
        g.write_float(at(kAnimationSpeed), speed);
        step = g.mul(Float{elapsed}, value(luchador::escala_animacion)).bits;
        st8(at(kModelStepping), 0u);
        if (!ask(12, fn::forward_a1_zero_001FAB60, 0x0029FEC4u, at(luchador::modelo), Float{step})) return false;
        st8(at(kModelStepping), 1u);
        cost(c, 5);
        const std::uint32_t events_at = status() + estado_luchador::eventos_linea_tiempo;
        if (ld32(events_at) == 0u) return true;
        cost(c, 4);
        if (ld16(ld32(at(luchador::datos_movimiento_actual)) + kFrameCount) == 0u) return true;
        // Los sonidos de la accion van con la animacion.
        if (!ask(2, fn::motion_get_total_frame_count_001520F0, 0x0029FEF0u, at(luchador::reproductor_movimiento))) return false;
        const std::uint32_t last = to_u16_points(c, Float{c.f[0]});
        const std::uint32_t loops = ld8(ld32(at(luchador::datos_accion_actual)) + kLoops);
        return ask(8, fn::fighter_advance_timeline_events_003BC620, 0x0029FF54u, ld32(events_at), last, loops, g.mul(Float{step}, global(dato::eventos_accion_cuadros_por_paso)));
    }
    // El desplazamiento que la animacion le da al modelo se le resta al nodo 1: el que se mueve es el luchador.
    bool hold_model_in_place() {
        constexpr std::uint32_t kNode = 1u, kNodePlace = 48u;
        std::uint32_t &x = c.f[23], &y = c.f[22], &z = c.f[20];
        std::uint64_t &node = c.r[s0].d[0];
        x = negated(value(kModelShift)).bits;
        y = negated(value(kModelShift + 4u)).bits;
        z = negated(value(kModelShift + 8u)).bits;
        if (!ask(9, fn::forward_entry1602_001557C0, 0x0029FF78u, at(luchador::modelo), kNode)) return false;
        node = answer();
        if (!ask(3, fn::node_tree_mark_dirty_bit_recursive_003189D0, 0x0029FF84u, node)) return false;
        const auto move = [&](std::uint32_t axis, std::uint32_t by) {
            const std::uint32_t place = u32(node) + kNodePlace + axis;
            g.write_float(place, g.add(g.read_float(place), Float{by}));
        };
        move(0u, x);
        move(4u, y);
        move(8u, z);
        cost(c, 10);
        return true;
    }

    // ---- Tiempos y escenario ----

    bool count_down(std::uint32_t timer, Float by, std::uint32_t resume) {  // sin bajar de 0
        const Float left = g.sub(value(timer), by);
        g.write_float(at(timer), left);
        const bool over = less(c, left, kZero);
        cost(c, 8);
        if (!over) return true;
        g.write_float(at(timer), kZero);
        cost(c, 2);
        return jump(resume);
    }
    bool step_timers() {
        if (!count_down(luchador::tiempo_invulnerable, global(dato::paso_tiempo_combate), 0x0029FFCCu) ||
            !count_down(luchador::tiempo_sin_control, value(luchador::dt), 0x0029FFECu) ||
            !ask(2, fn::fighter_tick_just_guard_timers_002A4B90, 0x0029FFF4u, fighter) ||
            !ask(3, fn::fighter_update_stage_cell_collision_002A3200, 0x002A0000u, fighter, Float{elapsed}))
            return false;
        g.write_float(at(luchador::tiempo_accion), g.add(value(luchador::tiempo_accion), Float{elapsed}));
        cost(c, 7);
        return true;
    }

    // ---- Luces ----

    // Las dos luces del escenario. Si el triangulo que pisa tiene luz propia, se corren lo mismo que el color del ambiente.
    bool light_from_stage() {
        std::uint64_t &stage = c.r[s0].d[0], &light = c.r[s1].d[0], &offset = c.r[s3].d[0], &stage_light = c.r[s4].d[0], &ambient = c.r[s5].d[0];
        const auto lights = [&] { return dato::luces_por_escenario + ld16(u32(stage) + tarea_escenario::id_escenario) * kStageLightBytes; };
        stage = word(ld32(current_combat(c) + combate::escenario));
        if (stage == 0u) return true;
        const std::uint32_t color = frame + kLight;
        ambient = word(lights());
        light = 0u;
        // La traduccion original busca aca tres direcciones de la pila si tiene que seguir ella.
        li(c, s6, color + 4u);
        li(c, s7, color + 8u);
        li(c, s8, color + 12u);
        cost(c, 13);
        for (;;) {
            offset = light * kLightBytes;
            stage_light = word(lights() + u32(offset) + kFirstStageLight);
            g.copy128(stage_light, color, v0);
            // Los limites de vec4_clamp_00323E90: el original los deja puestos aunque no la llame.
            c.f[12] = kZero.bits;
            c.f[13] = kOne.bits;
            cost(c, 25);
            if (ld8(status() + estado_luchador::bandera_luz_por_celda) != 0u) {
                g.copy128(ambient, frame + kStageAmbient, v1);
                for (const std::uint32_t axis : {0u, 4u, 8u}) {
                    const Float darker = g.sub(g.read_float(frame + kStageAmbient + axis), value(luchador::color_luz_ambiente + axis));
                    g.write_float(frame + kShifted + axis, g.sub(g.read_float(color + axis), darker));
                }
                g.write_float(frame + kShifted + 12u, kOne);
                g.copy128(frame + kShifted, color, v0);
                if (!ask(37, fn::vec4_clamp_00323E90, 0x002A0BCCu, color, kZero, kOne)) return false;
                cost(c, 2);
                if (!jump(0x002A00B8u)) return false;
            } else {
                cost(c, 1);
            }
            offset = word(at(kLightObjects) + u32(offset));
            st32(color + 12u, ld32(reg(c, gp) - gp_::luz_escenario_w));
            if (!ask(9, ld32(ld32(u32(offset) + kLightTable) + kSetColorMethod), 0x002A00DCu, offset, color)) return false;
            g.copy128(stage_light + kLightDirection, offset + kLightDirection, v1);
            ++light;
            cost(c, 6);
            if (light >= kLights) break;
            if (!jump(0x002A0050u)) return false;
        }
        cost(c, 1);
        return true;
    }
    // color += (hacia - color) * parte. El orden de los tres importa: el ultimo queda en el acumulador del procesador.
    template <class Target> void fade_ambient(std::uint32_t scratch, std::initializer_list<std::uint32_t> axes, Float part, Target target) {
        for (const std::uint32_t axis : axes) {
            const Float now = value(luchador::color_luz_ambiente + axis);
            g.write_float(frame + scratch + axis, g.mul_add(now, part, g.sub(target(axis), now)));
        }
        g.write_float(frame + scratch + 12u, kOne);
        g.copy128(frame + scratch, at(luchador::color_luz_ambiente), v0);
    }
    // El luchador va tomando el color de su tinte (efecto 16) o, si no, brilla con el medidor lleno.
    bool tint() {
        std::uint32_t &step = c.f[20];
        if (!own_step(step, {0x002A0108u, 0x002A0BE4u, 0x002A011Cu, 0x002A0128u})) return false;
        step = g.mul(kFadeSpeed, Float{step}).bits;
        const bool whole = !less_or_equal(c, Float{step}, kOne);
        if (whole) step = kOne.bits;
        cost(c, whole ? 11 : 10);
        bool tinted = false;
        if (!ask_effect(3, kTinted, 0x002A0174u, tinted)) return false;
        if (tinted) {
            fade_ambient(kTint, {8u, 4u, 0u}, Float{step}, [&](std::uint32_t axis) { return value(luchador::color_tinte_efecto + axis); });
            cost(c, 23);
        } else {
            if (!ask(2, fn::fighter_status_gauge_is_full_002B3D40, 0x002A0C04u, status())) return false;
            cost(c, 2);
            if (answer() != 0u) {
                fade_ambient(kGlow, {0u, 4u, 8u}, Float{step}, [](std::uint32_t) { return kGaugeGlow; });
                cost(c, 24);
            }
            if (!jump(0x002A01D8u)) return false;
        }
        return ask(5, ld32(ld32(at(kAmbientObject + kLightTable)) + kSetColorMethod), 0x002A01ECu, at(kAmbientObject), at(luchador::color_luz_ambiente));
    }

    // ---- Cosmo y medidor ----

    // Un personaje que no es del plantel comun se queda siempre sin cosmo.
    bool drop_uncommon_cosmo() {
        bool common = false;
        cost(c, 4);
        if (!ask_common(0, 0x002A0214u, common)) return false;
        cost(c, 5);
        const auto reload_id = [&] { leave_in_v1(c, ld16(at(luchador::id_personaje))); };
        if (common) {
            reload_id();
            cost(c, 1);
            return true;
        }
        if (!ask(3, fn::fighter_status_set_cosmo_002B4580, 0x002A0C80u, status(), kZero)) return false;
        reload_id();
        cost(c, 2);
        return jump(0x002A022Cu);
    }
    // El fuego del aura crece con el medidor: de 0 a 7, y desde 5 es el fuerte.
    bool set_aura() {
        std::uint64_t &level = c.r[s0].d[0];
        bool common = false;
        if (!ask_common(3, 0x002A0250u, common)) return false;
        cost(c, 3);
        if (!common) return true;
        const Float full = global(dato::medidor_maximo), gauge{ld32(status() + estado_luchador::medidor)};
        cost(c, 8);
        if (equal(c, full, gauge)) {
            level = kFlameLevels;
            cost(c, 2);
        } else {
            cost(c, 7);
            level = to_u16_points(c, g.div(gauge, g.div(full, Float{f32(static_cast<float>(kFlameLevels))})));
        }
        cost(c, 4);
        if (level > kFlameLevels) {
            level = kFlameLevels;
            cost(c, 1);
        }
        if (!ask(4, method(u32(fighter), kCanFightMethod), 0x002A0308u, fighter)) return false;
        cost(c, 2);
        return answer() == 0u || ask(5, fn::fighter_aura_set_index_and_table_value_001F6260, 0x002A0324u, at(luchador::modelo), level >= kStrongFlame ? 1 : 0, level);
    }
    // Festeja el medidor lleno la primera vez que lo ve asi, si esta en una accion que se puede cortar y con una camara de pelea.
    bool celebrate_full_gauge() {
        namespace action = accion_luchador;
        bool common = false;
        cost(c, 4);
        if (!ask_common(0, 0x002A034Cu, common)) return false;
        cost(c, 3);
        if (common) {
            if (!is_one_of(c, ld16(at(luchador::accion)), {action::aura_cosmo, action::caminar_maquina, action::guardia_rota, action::guardia_justa, action::golpe_en_guardia, action::guardia,
                                                          action::paso_lateral_arriba, action::paso_lateral_abajo, action::paso_atras, action::paso_adelante, action::correr_libre, action::caminar,
                                                          action::quieto}))
                return true;
            const std::uint32_t camera = ld16(current_combat(c) + combate::camara_pelea + camara_pelea::modo);
            cost(c, 1);
            if (is_one_of(c, camera, {modo_camara::pelea, modo_camara::un_luchador, modo_camara::entrada_un_equipo}) || camera == modo_camara::quieta) {
                if (!enter_full_gauge()) return false;
            } else {
                cost(c, 2);
            }
        }
        cost(c, 1);
        return true;
    }
    bool enter_full_gauge() {
        const auto gauge = [&] { return Float{ld32(status() + estado_luchador::medidor)}; };
        const std::uint32_t previous_at = status() + estado_luchador::medidor_anterior;
        if (!ask(2, fn::fighter_status_gauge_will_fill_002B4220, 0x002A0444u, status())) return false;
        cost(c, 2);
        if (answer() != 0u) {
            if (!ask(3, fn::fighter_status_set_floats_284_288_002B42E0, 0x002A0CA4u, status(), kZero)) return false;
            cost(c, 2);
            if (!jump(0x002A044Cu)) return false;
        }
        const Float full = global(dato::medidor_maximo);
        cost(c, 8);
        if (less(c, Float{ld32(previous_at)}, full)) {
            cost(c, 3);
            if (!less(c, gauge(), full) && !ask(2, fn::fighter_enter_gauge_full_0005_0029E030, 0x002A0480u, fighter)) return false;
        }
        g.write_float(previous_at, gauge());
        cost(c, 2);
        return true;
    }
    // Con el medidor alto y sin llenar, el cosmo sube solo: mas rapido cuanto mas cerca del maximo.
    bool gauge_gives_cosmo() {
        std::uint32_t &rate = c.f[22], &step = c.f[20];
        bool common = false;
        if (!ask_common(3, 0x002A04B0u, common)) return false;
        cost(c, 3);
        if (!common) return true;
        cost(c, 4);
        if (hits_disabled(c) == 0u) {
            if (!ask(2, fn::fighter_status_gauge_is_full_002B3D40, 0x002A04D4u, status())) return false;
            cost(c, 3);
            if ((answer() & 0xFFu) == 0u) {
                const Float gauge{ld32(status() + estado_luchador::medidor)}, from = global(dato::medidor_da_cosmo_desde);
                cost(c, 6);
                if (!less(c, gauge, from)) {
                    const Float least = global(dato::medidor_da_cosmo_minimo), most = global(dato::medidor_da_cosmo_maximo);
                    const Float part = g.div(g.sub(gauge, from), g.sub(global(dato::medidor_maximo), from));
                    rate = g.mul_add(least, part, g.sub(most, least)).bits;
                    if (!own_step(18, step, value(luchador::dt), {0x002A0540u, 0x002A0CC0u, 0x002A0554u, 0x002A0560u}) ||
                        !ask(3, fn::fighter_update_cosmo_002B43A0, 0x002A0580u, status(), g.mul(Float{rate}, Float{step})))
                        return false;
                }
            }
        }
        return ask(2, fn::advance_timer_002A6580, 0x002A0588u, fighter);
    }

    // ---- Golpes seguidos y Big Bang Attack pedido ----

    // Los golpes seguidos que lleva dados son los que llevan recibidos todos los del otro equipo.
    bool count_combo() {
        std::uint64_t &hits = c.r[s3].d[0], &team = c.r[s1].d[0], &slot = c.r[s0].d[0];
        hits = 0u;
        if (!ask(3, fn::fighter_is_active_in_team_002B0A40, 0x002A0594u, fighter)) return false;
        cost(c, 2);
        if (answer() != 0u) {
            if (!ask(2, fn::fighter_get_opposite_team_002B0C00, 0x002A05A4u, fighter)) return false;
            team = answer();
            cost(c, 2);
            for (slot = 0u;;) {
                if (!ask(3, fn::team_get_fighter_0028A510, 0x002A05B8u, team, slot)) return false;
                cost(c, 2);
                if (answer() != 0u) {
                    hits = (hits + ld16(u32(answer()) + luchador::golpes_seguidos)) & 0xFFFFu;
                    cost(c, 4);
                }
                ++slot;
                cost(c, 5);
                if (slot >= kTeamSlots) break;
                if (!jump(0x002A05ACu)) return false;
            }
            cost(c, 1);
        }
        st16(at(luchador::golpes_seguidos_dados), u16(hits));
        return ask(4, fn::raise_half_20_if_active_003B52A0, 0x002A05F8u, at(luchador::registro_combate), hits);
    }
    // El reloj del Big Bang Attack pedido corre solo con el cosmo alto; con menos, el pedido se borra.
    bool step_big_bang() {
        const std::uint32_t enough = ld16(dato::umbral_nivel_cosmo_pulso_y_bba), level = ld16(at(luchador::estado_nivel_cosmo));
        cost(c, 6);
        if (level <= enough) {
            clear_requests(u32(fighter));
            cost(c, 6);
            return true;
        }
        std::uint32_t &speed = c.f[20];
        bool fast = false;
        speed = kOne.bits;
        if (!ask_effect(5, kFastBigBang, 0x002A0CECu, fast)) return false;
        if (fast) {
            speed = g.mul(Float{speed}, global(dato::bba_reloj_factor_efecto_7)).bits;
            cost(c, 3);
        }
        if (!ask(4, fn::bba_charge_tick_00292D80, 0x002A0D10u, at(luchador::bba_personaje), Float{elapsed}, Float{speed})) return false;
        const std::uint64_t clock = answer();
        cost(c, 3);
        if (clock != kBigBangHum) {
            cost(c, 3);
            if (clock != kBigBangSound) {
                leave_in_v1(c, word(current_combat(c)));  // la traduccion lo busca ahi
                cost(c, 2);
                return jump(0x002A0628u);
            }
        }
        const bool started = clock == kBigBangHum ? ask(3, fn::fighter_keep_common_sound_002A72F0, 0x002A0D50u, fighter, kBigBangHumSound)
                                                  : ask(3, fn::fighter_start_common_sound_002A73E0, 0x002A0D3Cu, fighter, kBigBangHumSound);
        if (!started) return false;
        cost(c, 2);
        if (!jump(0x002A0624u)) return false;
        cost(c, 1);
        return true;
    }
    // Mientras lo tiene pedido, larga un efecto cada tantos cuadros. Durante la escena del ataque, no.
    bool big_bang_effect() {
        cost(c, 4);
        if (ld16(current_combat(c) + combate::camara_pelea + camara_pelea::modo) == modo_camara::big_bang_attack) return true;
        cost(c, 3);
        if (ld16(at(luchador::bba_pedido)) == 0u) return true;
        std::uint32_t &step = c.f[20];
        std::uint64_t &clock = c.r[s0].d[0];
        clock = word(at(luchador::reloj_efecto_bba));
        if (!own_step(5, step, value(luchador::dt), {0x002A0658u, 0x002A0D64u, 0x002A066Cu, 0x002A0678u})) return false;
        Float time = g.add(g.read_float(clock), Float{step});
        g.write_float(clock, time);
        cost(c, 8);
        if (less_or_equal(c, time, kBigBangEffectEvery)) {
            cost(c, 2);
            return true;
        }
        // Lo que lee la traduccion si sigue ella.
        leave_in_v1(c, 1u);
        c.f[2] = kBigBangEffectEvery.bits;
        c.f[1] = kBigBangEffectRewind.bits;
        cost(c, 5);
        for (;;) {
            time = g.sub(g.read_float(clock), kBigBangEffectRewind);
            g.write_float(clock, time);
            cost(c, 7);
            if (less_or_equal(c, time, kBigBangEffectEvery)) break;
            if (!jump(0x002A06C0u)) return false;
        }
        cost(c, 3);
        constexpr std::uint32_t kNode = 1u;
        if (!ask(3, fn::forward_entry1602_001557C0, 0x002A06F4u, at(luchador::modelo), kNode)) return false;
        store_origin(frame + kEffectPlace);
        return ask(12, fn::effect_create_on_node_0028FCF0, 0x002A0724u, ld32(current_combat(c) + combate::gestor_efectos), answer(), frame + kEffectPlace, kBigBangEffect, fighter);
    }

    // ---- Modelo ----

    bool look_at_rival() {
        std::uint64_t &rival = c.r[s0].d[0];
        rival = word(ld32(at(luchador::rival)));
        const bool wants = ld8(at(kLooksAtRival)) != 0u, looks = wants && rival != 0u;
        cost(c, !wants ? 6 : looks ? 9 : 8);
        if (!looks) return ask(3, fn::object_select_entry_by_code_00155110, 0x002A0754u, at(luchador::modelo), 0);
        const std::uint32_t matrix = frame + kRivalMatrix;
        if (!ask(3, fn::object_select_entry_by_code_00155110, 0x002A0D88u, at(luchador::modelo), 1) ||
            !ask(5, method(u32(rival), kMatrixMethod), 0x002A0D9Cu, matrix, rival))
            return false;
        g.copy128(matrix + 48u, at(kLookTarget), v0);
        cost(c, 4);
        return jump(0x002A0754u);
    }
    bool finish_model() {
        measure_move(kMove, v0);
        if (!ask(25, fn::effect_entries_any_half_is_1_or_2_0028CC50, 0x002A07B8u, at(luchador::modelo))) return false;
        st8(at(luchador::tiene_golpe_activo), u8(answer()));
        return ask(3, fn::fighter_swap_attached_object_by_action_0029A970, 0x002A07C4u, fighter) &&
               ask(4, fn::fighter_tick_18_flag_timers_002B3C70, 0x002A07D4u, status(), global(dato::paso_tiempo_combate));
    }

    // ---- Vida que se gana o se pierde sola ----

    bool ask_fighting(bool &fighting) {
        fighting = false;
        cost(c, 4);
        if (ld8(current_combat(c) + combate::control_bloqueado) != 0u) return true;
        const std::uint32_t control = ld32(at(luchador::control));
        cost(c, 3);
        if (control == 0u) return true;
        for (const std::uint32_t input : kHeldInputs) {
            const bool last = input == kHeldInputs[3];
            cost(c, 3);
            if (ld8(control + input) == 0u) continue;
            cost(c, 2);
            c.r[v0].d[0] = 0u;
            if (!last && !jump(0x002A082Cu)) return false;
            cost(c, 2);
            return true;
        }
        cost(c, 3);
        fighting = true;
        return true;
    }
    Float per_frame(std::uint32_t per_second) { return g.div(global(per_second), kFramesPerSecond); }
    // El veneno, las dos curaciones y el tope parten todos de `life`, la vida con que empezo esta fase: si hay mas de uno, vale el ultimo.
    bool poison(Float life) {
        std::uint32_t &step = c.f[22];
        bool active = false;
        if (!ask_effect(3, kPoison, 0x002A0DD0u, active)) return false;
        if (active) {
            if (!own_step(step, {0x002A0DE8u, 0x002A0E88u, 0x002A0DFCu, 0x002A0E08u})) return false;
            c.facc = g.add(kZero, life).bits;
            Float left{fp::ee::msub(c.fcr31, c.facc, per_frame(dato::vida_perdida_por_segundo_efecto_12).bits, step)};
            cost(c, 14);
            if (less(c, left, kLeastLife)) {
                left = kLeastLife;
                cost(c, 1);
            }
            cost(c, 8);
            write_life(left);
        }
        return jump(0x002A0850u);
    }
    void write_life(Float life) {  // con el tope de 200
        const bool fits = less_or_equal(c, life, kMaxLife);
        if (!fits) cost(c, 1);
        g.write_float(at(luchador::estado_vida), fits ? life : kMaxLife);
    }
    bool regenerate(Float life, std::uint32_t per_second, const SlowStepReturns &back) {
        std::uint32_t &step = c.f[22];
        if (!own_step(step, back)) return false;
        write_life(g.mul_add(life, per_frame(per_second), Float{step}));
        cost(c, 14);
        return true;
    }
    bool step_life() {
        bool fighting = false;
        if (!ask_fighting(fighting)) return false;
        if (!fighting) return true;
        std::uint32_t &life = c.f[20];
        life = value(luchador::estado_vida).bits;
        cost(c, 7);
        if (!less(c, Float{life}, kLeastLife) && !poison(Float{life})) return false;
        cost(c, 6);
        if (less_or_equal(c, value(luchador::estado_vida), kZero)) return true;
        bool active = false;
        if (!ask_effect(3, kRegeneration, 0x002A0874u, active)) return false;
        if (active) {
            if (!regenerate(Float{life}, dato::vida_ganada_por_segundo_efecto_13, {0x002A088Cu, 0x002A0EACu, 0x002A08A0u, 0x002A08ACu})) return false;
            cost(c, 1);
        }
        if (!ask_effect(3, kStrongRegeneration, 0x002A090Cu, active)) return false;
        if (active) {
            if (!regenerate(Float{life}, dato::vida_ganada_por_segundo_efecto_14, {0x002A0ED4u, 0x002A0F58u, 0x002A0EE8u, 0x002A0EF4u})) return false;
            cost(c, 2);
            if (!jump(0x002A0914u)) return false;
        }
        const Float most = value(luchador::estado_vida_max);
        cost(c, 5);
        if (less_or_equal(c, value(luchador::estado_vida), most)) return true;
        write_life(most);
        cost(c, 7);
        return true;
    }

    // ---- Cierre ----

    bool notice_cornered_rival() {
        if (!ask(5, method(u32(fighter), kFollowTrackMethod), 0x002A095Cu, fighter, Float{elapsed})) return false;
        const std::uint64_t rival = word(ld32(at(luchador::rival)));
        cost(c, 3);
        if (rival == 0u) return true;
        if (!ask(2, fn::return_self_if_field_84_zero_002B0C30, 0x002A0970u, rival)) return false;
        cost(c, 2);
        if (answer() == 0u) return true;
        cost(c, 3);
        if (ld8(u32(answer()) + luchador::choque_escenario) == 0u) return true;
        st8(at(luchador::rival_contra_la_pared), 1u);
        cost(c, 3);
        return true;
    }
    // Hace cuanto que le vienen pegando.
    bool step_combo_time() {
        const std::uint32_t time_at = at(luchador::tiempo_golpes_seguidos);
        cost(c, 3);
        if (ld16(at(luchador::golpes_seguidos)) == 0u) {
            if (!jump(0x002A09A0u)) return false;
            st32(time_at, 0u);
            cost(c, 1);
            return true;
        }
        const Float time = g.read_float(time_at);
        leave_in_f0(c, time);
        cost(c, 2);
        if (!jump(0x002A0994u)) return false;
        const Float longer = g.add(time, Float{elapsed});
        g.write_float(time_at, longer);
        leave_in_f0(c, longer);
        cost(c, 3);
        return true;
    }
    // Al que le conectaron un Big Bang Attack no le entra otro golpe; con los numeros altos, ademas, nadie lo empuja.
    void shield_big_bang_victim() {
        const std::uint32_t attacker = ld32(at(luchador::bba_atacante));
        leave_in_v1(c, word(attacker));
        cost(c, 6);
        if (attacker == 0u) return cost(c, 1);
        leave_in_f0(c, kBigBangInvulnerable);
        cost(c, 7);
        if (less(c, value(luchador::tiempo_invulnerable), kBigBangInvulnerable)) {
            g.write_float(at(luchador::tiempo_invulnerable), kBigBangInvulnerable);
            cost(c, 1);
        }
        const std::uint32_t received = ld16(at(luchador::bba_recibido));
        leave_in_v1(c, received);
        cost(c, 4);
        if (received < kUnstoppableBigBang) return cost(c, 1);
        st16(at(luchador::prioridad_empuje), 0u);
        cost(c, 3);
    }

    bool run_frame() {
        bool held = false;
        if (!own_step(20, elapsed, value(luchador::dt), {0x0029FCA0u, 0x002A0A04u, 0x0029FCB4u, 0x0029FCC0u}) ||
            !ask(3, fn::fighter_status_tick_dead_time_002B4810, 0x0029FCE0u, status(), Float{elapsed}) || !ask_held(5, 0x0029FCF4u, held))
            return false;
        if (held) {
            measure_move(kHeldMove, v1);
            cost(c, 25);
            return true;
        }
        if (!step_parts() || !remember_place() || !step_window()) return false;
        if (!act()) return false;
        if (!step_animation() || !hold_model_in_place() || !step_timers()) return false;
        if (!light_from_stage() || !tint()) return false;
        if (!drop_uncommon_cosmo() || !set_aura() || !celebrate_full_gauge() || !gauge_gives_cosmo()) return false;
        if (!count_combo() || !step_big_bang() || !big_bang_effect()) return false;
        if (!look_at_rival() || !finish_model() || !step_life()) return false;
        if (!notice_cornered_rival() || !step_combo_time()) return false;
        shield_big_bang_victim();
        return true;
    }
    bool close() {
        for (std::uint32_t i = 0u; i < 4u; ++i) c.f[20u + i] = ld32(frame + 4u * i);
        cost(c, 15);
        return kFrame.close(c);
    }
};

// fighter_update_0029FC50(a0 = luchador): un cuadro entero de un luchador. Descuenta sus relojes, corre la accion y los golpes, avanza la animacion, le pone luz y color, y
// mueve el cosmo, el medidor, el Big Bang Attack pedido y la vida que se gana o se pierde sola. A quien lo mueve una escena solo le mide cuanto se movio.
// MOD-HOOK: el orden de las fases: FighterUpdate::run_frame. Una fase nueva va ahi, entre dos de estas; tiene que devolver false si una llamada no vuelve.
// MOD-HOOK: cuanto dura un cuadro para este luchador (camara lenta propia): own_step, con los efectos 10, 11 y 15.
// MOD-HOOK: la accion, los golpes recibidos y el movimiento: act. Lo que cada accion hace esta en fighter_dispatch_action_0029E7C0.
// MOD-HOOK: la velocidad de la animacion: step_animation (luchador::escala_animacion). Los sonidos de la accion van con ella.
// MOD-HOOK: el color del luchador: tint. kGaugeGlow es el brillo con el medidor lleno; kFadeSpeed, que parte del camino recorre por cuadro.
// MOD-HOOK: el tamano del aura: set_aura. Cuando se festeja el medidor lleno: celebrate_full_gauge (acciones y camaras que lo permiten).
// MOD-HOOK: el cosmo que sube solo con el medidor alto: gauge_gives_cosmo; desde donde y cuanto, dato::medidor_da_cosmo_desde, _minimo y _maximo.
// MOD-HOOK: el Big Bang Attack pedido: step_big_bang (reloj y sonido) y big_bang_effect (que efecto larga y cada cuanto).
// MOD-HOOK: veneno y curacion (efectos 12, 13 y 14): step_life; cuanto por segundo, en dato::vida_perdida_por_segundo_efecto_12 y las dos vida_ganada_por_segundo.
// MOD-HOOK: cuanto protege haber recibido un Big Bang Attack: shield_big_bang_victim (kBigBangInvulnerable).
bool fighter_update_0029FC50(Cpu &c, std::uint32_t depth) {
    const std::uint64_t self = c.r[a0].d[0];
    FighterUpdate update{c, depth, FighterUpdate::kFrame.open(c)};
    for (std::uint32_t i = 0u; i < 4u; ++i) st32(update.frame + 4u * i, c.f[20u + i]);
    update.fighter = self;
    return !update.run_frame() || update.close();
}

// fighter_take_stage_lights_002928E0(a0 = luchador): le pone de una vez el color del ambiente y las dos luces del escenario en que se pelea, sin la mezcla por el lugar donde
// esta parado que hace FighterUpdate::light_from_stage. Sin escenario no hace nada.
// MOD-HOOK: con que luz se ve a los luchadores en una escena: dato::luces_por_escenario, o cambiar el color antes de cada llamada.
bool fighter_take_stage_lights_002928E0(Cpu &c, std::uint32_t depth) {
    using Update = FighterUpdate;
    static constexpr OriginalFrame kFrame{128u, 0u, 6u};
    std::uint64_t &object = c.r[s0].d[0], &ambient = c.r[s1].d[0], &stage = c.r[s2].d[0], &light = c.r[s3].d[0], &fighter = c.r[s4].d[0], &stage_light = c.r[s5].d[0];
    const auto field = [&](std::uint32_t offset) { return u32(fighter) + offset; };
    const auto lights = [&] { return dato::luces_por_escenario + ld16(u32(stage) + tarea_escenario::id_escenario) * Update::kStageLightBytes; };
    const auto set_color = [&](std::uint32_t of) { return ld32(ld32(of + Update::kLightTable) + Update::kSetColorMethod); };
    Guest g{&c, depth};

    const std::uint64_t argument = c.r[a0].d[0];
    kFrame.open(c);
    fighter = argument;
    const std::uint32_t combat = current_combat(c);
    leave_in_v1(c, word(combat));
    stage = word(ld32(combat + combate::escenario));
    cost(c, 12);
    if (stage != 0u) {
        ambient = word(lights());
        light = 0u;
        cost(c, 10);
        for (;;) {
            const std::uint32_t offset = u32(light) * Update::kLightBytes;
            object = word(field(Update::kLightObjects + offset));
            stage_light = word(lights() + offset + Update::kFirstStageLight);
            cost(c, 20);
            if (!call_game(c, depth, set_color(u32(object)), 0x00292988u, object, stage_light)) return true;
            g.copy128(stage_light + Update::kLightDirection, object + Update::kLightDirection, v1);
            ++light;
            cost(c, 6);
            if (light == Update::kLights) break;
            if (cut_point(c, 0x00292938u)) return true;
        }
        g.copy128(ambient, field(luchador::color_luz_ambiente), v0);
        cost(c, 7);
        const std::uint32_t ambient_object = field(Update::kAmbientObject);
        if (!call_game(c, depth, set_color(ambient_object), 0x002929BCu, ambient_object, field(luchador::color_luz_ambiente))) return true;
    }
    cost(c, 9);
    return kFrame.close(c);
}

}  // namespace clean
