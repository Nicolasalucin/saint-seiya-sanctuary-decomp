// combat: el guion de la carrera entre casas, instruccion por instruccion, en C++ comun (etapa 4). Lo incluye overrides_clean.cpp, despues de
// fighter_clean.cpp. Lo que hace cada instruccion al llegar a ella esta aparte, en hud_clock_update_for_fighter_00333520 (combat_round_clean.cpp).
//
// Sus puntos de retorno no estan en config/overrides.txt: lo que sobrevive a una llamada va en los registros y la pila del original (ver "Funciones que
// llaman a otras sin ser corrutinas" en fighter_clean.cpp).
// Comprobacion: python tools/re/etapa4_check.py 332530

namespace clean {

// Una instruccion es un bloque de largo variable: que es (+0, 16 bits), cuanto ocupa (+2, 16 bits) y sus datos. Las que esperan se vuelven a mirar en cada cuadro hasta que se
// cumplen; las demas pasan a la siguiente en el mismo cuadro.
struct EventScript {
    enum Instruction : std::uint32_t {
        kNothing = 0u,          // gasta un cuadro
        kPlaceRival = 1u,       // pone a un rival en la carrera
        kWaitDown = 2u,         // espera a que caiga un rival
        kWaitFewLeft = 3u,      // espera a que queden tantos rivales o menos
        kWaitNoneLeft = 4u,     // espera a que no quede ninguno
        kWaitTime = 5u,
        kPlayMotion = 6u,       // un rival hace un movimiento
        kHoldRival = 7u,        // le anula el control a un rival
        kFreeRival = 8u,        // se lo devuelve
        kWaitForGroup = 9u,     // no avanza sola: la saltea event_script_skip_group_00333410
        kEndCombat = 10u,
        kScriptEnd = 11u,       // se queda aca
        kSetClock = 12u,
        kTuneRivals = 13u,
        kCameraShot = 14u,
        kInstructions = 15u,
    };
    enum Order : std::uint32_t { kRun = 1u, kLand = 2u, kFall = 3u, kJump = 4u };      // que hace el rival apenas aparece; con otro numero, nada
    enum Shot : std::uint32_t { kFixed = 0u, kFollowRival = 1u, kGlide = 2u };              // como se mueve la camara

    static constexpr OriginalFrame kFrame{288u, 16u, 8u, true};  // f20 va abajo de todo
    // En la pila.
    static constexpr std::uint32_t kTargetMix = 176u, kEyeMix = 192u, kTarget = 208u, kEye = 224u;                          // de la camara
    static constexpr std::uint32_t kDestination = 240u, kPlace = 256u, kTraits = 272u, kAngle = 280u, kAngleTable = 284u;  // del rival que aparece

    // De una instruccion.
    static constexpr std::uint32_t kLength = 2u, kRival = 4u, kHowMany = 4u, kFrames = 8u, kMotion = 12u, kSetting = 12u, kShot = 12u, kShotEye = 16u, kShotTarget = 32u;
    static constexpr std::uint32_t kInstructionCount = 16u;  // del encabezado del archivo
    // De kPlaceRival, desde +16. kDestinationX a kDestinationZ son un lugar (kRun) o las tres velocidades de un salto (kJump).
    static constexpr std::uint32_t kEntry = 16u;
    static constexpr std::uint32_t kEntryMark = 0u, kEntrySlot = 1u, kEntryLife = 2u, kEntryDamageDealt = 4u, kEntryDamageTaken = 8u, kEntryTraits = 12u, kEntryOrder = 15u;
    static constexpr std::uint32_t kEntryPlace = 16u, kEntryDegrees = 28u, kEntryDestination = 32u;
    static constexpr std::uint32_t kAnySlot = 100u;  // desde este numero, el lugar es "el primero libre a partir de (numero - 100)"
    static constexpr std::uint32_t kSlots = 16u;

    // Metodos del luchador, del control y del angulo.
    static constexpr std::uint32_t kCanFightMethod = 92u, kStartWithLifeMethod = 100u, kTraitsMethod = 108u, kPlaceMethod = 392u;
    static constexpr std::uint32_t kControlTable = 56u, kControlOff = 64u, kDecideMethod = 188u;
    static constexpr std::uint32_t kSetAngleMethod = 12u;  // lo guarda entre -pi y pi

    static constexpr std::uint32_t kRivals = 1988u;   // del combate: el objeto que reparte a los rivales de la maquina; lleva adentro la toma de la camara
    static constexpr std::uint32_t kCameraTake = 784u;  // de ese objeto: toma_camara_pelea

    static constexpr std::uint32_t kDrainingStage = 25u;  // el escenario que quita vida
    static constexpr Float kMaxLife{f32(200.0f)}, kHalfTurn{f32(180.0f)}, kPi{0x40490FDBu};

    Cpu &c;
    std::uint32_t depth, frame;
    Guest g{&c, depth};
    // Lo que sobrevive a una llamada, donde lo busca la traduccion original.
    std::uint64_t &script = c.r[s4].d[0], &again = c.r[s0].d[0], &instruction = c.r[s1].d[0];
    std::uint32_t &dt = c.f[20];

    std::uint32_t at(std::uint32_t field) const { return u32(script) + field; }
    std::uint32_t data(std::uint32_t field) const { return u32(instruction) + field; }
    std::uint64_t answer() const { return c.r[v0].d[0]; }
    std::uint32_t team() const { return current_combat(c) + combate::equipos + ld16(at(guion_eventos_combate::indice_equipo)) * kTeamBytes; }
    static std::uint32_t method(std::uint32_t fighter, std::uint32_t slot) { return ld32(ld32(fighter + luchador::tabla_virtual) + slot); }

    // Todo lo que devuelve bool: false = una llamada no volvio, hay que salir sin tocar nada.
    template <class... A> bool ask(int cycles, std::uint32_t target, std::uint32_t back, A... values) {
        cost(c, cycles);
        return call_game(c, depth, target, back, values...);
    }
    bool jump(std::uint32_t resume) { return !cut_point(c, resume); }  // saltos del original donde el juego puede cortar
    bool find_rival(std::uint32_t slot, std::uint32_t back) { return ask(9, fn::team_get_fighter_0028A510, back, team(), slot); }
    bool can_fight(std::uint64_t fighter, std::uint32_t back) { return ask(4, method(u32(fighter), kCanFightMethod), back, fighter); }

    // ---- Pasar de una instruccion a otra ----

    // Pasa a la instruccion que sigue a la actual, que es de tipo `kind`. Al final del archivo se queda sin ninguna y el guion no hace nada mas.
    bool advance(int cycles, std::uint32_t kind, std::uint32_t back) {
        const std::uint32_t current = at(guion_eventos_combate::instruccion_actual);
        cost(c, cycles);
        if (kind != kScriptEnd) {
            const std::uint32_t read = (ld16(at(guion_eventos_combate::instrucciones_leidas)) + 1u) & 0xFFFFu;
            st16(at(guion_eventos_combate::instrucciones_leidas), u16(read));
            cost(c, 9);
            if (read < ld32(ld32(at(guion_eventos_combate::archivo)) + kInstructionCount)) {
                st32(current, ld32(current) + ld16(ld32(current) + kLength));
                if (!ask(6, fn::hud_clock_update_for_fighter_00333520, back, script)) return false;
                cost(c, 2);
                return true;
            }
        }
        st32(current, 0u);
        cost(c, 2);
        return true;
    }
    // Lo mismo despues de haber llamado a otras, que pueden haber cambiado la actual.
    bool advance_from_current(std::uint32_t back) {
        const std::uint32_t current = ld32(at(guion_eventos_combate::instruccion_actual));
        cost(c, 3);
        return current == 0u || advance(4, ld16(current), back);
    }
    bool in_same_frame(bool advanced) {  // la siguiente se hace en este mismo cuadro
        if (!advanced) return false;
        cost(c, 2);
        again = 1u;
        return true;
    }

    // ---- kPlaceRival ----

    bool place_rival() {
        std::uint64_t &entry = c.r[s0].d[0], &tries = c.r[s1].d[0], &slot = c.r[s2].d[0], &rival = c.r[s3].d[0], &found = c.r[s5].d[0];
        const std::uint32_t wanted = ld8(data(kEntry + kEntrySlot));
        entry = word(data(kEntry));
        found = 0u;
        cost(c, 5);
        if (wanted < kAnySlot) {
            if (!find_rival(wanted, 0x003330BCu)) return false;
            rival = answer();
            found = 1u;
            cost(c, 3);
            if (!jump(0x00332688u)) return false;
        } else {
            slot = word(wanted - kAnySlot);
            tries = 0u;
            cost(c, 3);
            for (;;) {  // libre: hay un luchador y ya no puede pelear
                if (!find_rival(u32(slot) & 0xFFFFu, 0x0033265Cu)) return false;
                rival = answer();
                cost(c, 3);
                if (rival != 0u) {
                    if (!can_fight(rival, 0x00332678u)) return false;
                    cost(c, 3);
                    if ((answer() & 0xFFu) == 0u) {
                        found = 1u;
                        cost(c, 1);
                        break;
                    }
                }
                ++tries;
                slot = word(u32(slot) + 1u);
                cost(c, 4);
                if (tries == kSlots) {
                    cost(c, 2);
                    if (!jump(0x00332688u)) return false;
                    break;
                }
                if (!jump(0x00332638u)) return false;
            }
        }
        cost(c, 2);
        if (rival != 0u) {
            cost(c, 2);
            if (found != 0u && !(set_up(entry, rival) && give_order(entry, rival))) return false;
        }
        return in_same_frame(advance_from_current(0x00332948u));
    }

    // Lugar, vida y fuerza del rival. El lugar y el destino quedan en la pila para give_order.
    bool set_up(const std::uint64_t &entry, const std::uint64_t &rival) {
        const auto of = [&](std::uint32_t field) { return u32(entry) + field; };
        for (const std::uint32_t axis : {0u, 4u, 8u}) {
            st32(frame + kPlace + axis, ld32(of(kEntryPlace + axis)));
            st32(frame + kDestination + axis, ld32(of(kEntryDestination + axis)));
        }
        g.write_float(frame + kPlace + 12u, kOne);
        g.write_float(frame + kDestination + 12u, kOne);
        st32(frame + kAngleTable, dato::tv_angulo);  // la tabla virtual de un angulo; el nombre del dato viene de otro uso
        const Float degrees = g.sub(g.read_float(of(kEntryDegrees)), kHalfTurn);
        const Float radians = g.div(g.mul(kPi, degrees), kHalfTurn);
        if (!ask(39, ld32(ld32(frame + kAngleTable) + kSetAngleMethod), 0x00332734u, frame + kAngle, radians)) return false;

        if (!can_fight(rival, 0x00332744u)) return false;
        cost(c, 3);
        if ((answer() & 0xFFu) == 0u) {  // estaba afuera: uno mas para vencer
            const std::uint32_t pending = at(guion_eventos_combate::luchadores_pendientes);
            st16(pending, u16(ld16(pending) + 1u));
            cost(c, 4);
            if (!jump(0x00332750u)) return false;
        }
        const std::uint32_t status = u32(rival) + luchador::estado;
        if (!ask(10, method(u32(rival), kStartWithLifeMethod), 0x00332794u, rival, Guest::from_int(ld16(of(kEntryLife))))) return false;
        if (!ask(3, fn::fighter_status_set_float_268_002B4330, 0x003327A0u, status, g.read_float(of(kEntryDamageDealt)))) return false;
        if (!ask(3, fn::set_float_at_272_002B4320, 0x003327ACu, status, g.read_float(of(kEntryDamageTaken)))) return false;
        for (const std::uint32_t trait : {0u, 1u, 2u}) st16(frame + kTraits + 2u * trait, ld8(of(kEntryTraits + trait)));
        if (!ask(13, method(u32(rival), kTraitsMethod), 0x003327E0u, rival, frame + kTraits)) return false;
        cost(c, 3);
        if (ld8(of(kEntryMark)) == 0u) {
            cost(c, 1);
            return true;
        }
        const std::uint32_t flags = u32(rival) + luchador::banderas_guion;
        st16(flags, u16(ld16(flags) | 1u));
        cost(c, 4);
        return jump(0x003327F0u);
    }

    // Lo pone en su lugar y le da la primera orden. Sin orden no lo mueve de donde estaba.
    bool give_order(const std::uint64_t &entry, const std::uint64_t &rival) {
        const auto put = [&](int cycles, std::uint32_t back, int on_ground) {
            return ask(cycles, method(u32(rival), kPlaceMethod), back, rival, frame + kPlace, frame + kAngle, on_ground);
        };
        switch (ld8(u32(entry) + kEntryOrder)) {
        case kLand:
            if (!put(11, 0x003328E4u, 0) || !ask(2, fn::fighter_enter_scripted_0D00_00293A10, 0x003328ECu, rival)) return false;
            cost(c, 1);
            return true;
        case kFall:
            if (!put(14, 0x003328B4u, 0) || !ask(2, fn::fighter_enter_scripted_fall_0D01_00293980, 0x003328BCu, rival)) return false;
            break;
        case kJump:
            if (!put(17, 0x0033287Cu, 0)) return false;
            if (!ask(5, fn::fighter_enter_scripted_0D02_00293830, 0x00332890u, rival, g.read_float(frame + kDestination), g.read_float(frame + kDestination + 4u),
                     g.read_float(frame + kDestination + 8u)))
                return false;
            break;
        case kRun:
            if (!put(19, 0x00332848u, 1) || !ask(3, fn::fighter_enter_scripted_0D03_002931D0, 0x00332854u, rival, frame + kDestination)) return false;
            break;
        default:
            cost(c, 13);
            break;
        }
        cost(c, 2);
        return true;
    }

    // ---- Las que esperan ----

    bool wait_down() {
        if (!find_rival(ld16(data(kRival)), 0x00332984u)) return false;
        const std::uint64_t rival = answer();
        cost(c, 3);
        if (rival != 0u) {
            if (!can_fight(rival, 0x003329A0u)) return false;
            cost(c, 2);
            if (answer() != 0u) return true;
            cost(c, 2);
        }
        return advance_from_current(0x00333140u);
    }
    bool wait_few_left() {
        if (!ask(8, fn::team_count_able_to_fight_00289D00, 0x003329D0u, team())) return false;
        cost(c, 5);
        if (ld32(data(kHowMany)) < (u32(answer()) & 0xFFFFu)) return true;
        return advance(6, ld16(data(0u)), 0x00332A38u);
    }
    bool wait_none_left() {
        if (!ask(8, fn::team_count_able_to_fight_00289D00, 0x00332A68u, team())) return false;
        cost(c, 3);
        return (answer() & 0xFFFFu) != 0u || advance_from_current(0x00332ACCu);
    }
    bool wait_time() {
        const bool early = less(c, g.read_float(at(guion_eventos_combate::tiempo_guion)), g.read_float(data(kFrames)));
        cost(c, 5);
        return early || advance(5, kWaitTime, 0x00332B44u);
    }

    // ---- Las que le hablan a un rival que ya esta ----

    // Busca al rival de la instruccion. `there`: esta y puede pelear.
    bool look_for_rival(std::uint64_t &rival, std::uint32_t back_find, std::uint32_t back_ask, bool &there) {
        there = false;
        if (!find_rival(ld16(data(kRival)), back_find)) return false;
        rival = answer();
        cost(c, 3);
        if (rival == 0u) return true;
        if (!can_fight(rival, back_ask)) return false;
        cost(c, 2);
        there = answer() != 0u;
        return true;
    }
    bool play_motion() {
        std::uint64_t &rival = c.r[s0].d[0];
        bool there;
        if (!look_for_rival(rival, 0x00332B7Cu, 0x00332B98u, there)) return false;
        if (there) {
            const std::uint32_t current = ld32(at(guion_eventos_combate::instruccion_actual));
            if (!ask(6, fn::fighter_play_motion_002A6AA0, 0x00332BB8u, rival, ld16(current + kMotion), 0, g.read_float(current + kFrames))) return false;
        }
        return in_same_frame(advance_from_current(0x00332C10u));
    }
    bool hold_rival() {
        std::uint64_t &rival = c.r[s0].d[0];
        bool there;
        if (!look_for_rival(rival, 0x00332C4Cu, 0x00332C68u, there)) return false;
        if (there) {
            const std::uint32_t control = ld32(u32(rival) + luchador::control);
            cost(c, 3);
            if (control != 0u) {
                st8(control + kControlOff, 1u);
                cost(c, 3);
            }
        }
        return in_same_frame(advance_from_current(0x00332CE0u));
    }
    bool free_rival() {
        std::uint64_t &rival = c.r[s0].d[0];
        bool there;
        if (!look_for_rival(rival, 0x00332D1Cu, 0x00332D38u, there)) return false;
        if (there) {
            const std::uint32_t control = ld32(u32(rival) + luchador::control);
            cost(c, 3);
            if (control != 0u) {
                st8(control + kControlOff, 0u);
                if (!ask(5, ld32(ld32(control + kControlTable) + kDecideMethod), 0x00332D60u, control)) return false;
            }
        }
        return in_same_frame(advance_from_current(0x00332DB8u));
    }

    // ---- La camara ----

    bool camera_shot() {
        const std::uint32_t take = ld32(current_combat(c) + kRivals) + kCameraTake;
        const Float frames = g.read_float(data(kFrames));
        switch (ld32(data(kShot))) {
        case kFixed:
            return ask(15, fn::camera_fight_set_eye_target_and_commit_00388C20, 0x00332F00u, take, data(kShotEye), data(kShotTarget), frames) && advance_from_current(0x00332F58u);
        case kFollowRival:
            return ask(13, fn::camera_request_store_vec4_and_enable_flag_00388BF0, 0x00332F78u, take, data(kShotEye), ld16(data(kRival)), frames) &&
                   advance_from_current(0x00332FD0u);
        case kGlide:
            cost(c, 6);
            return glide(take, frames);
        default:
            cost(c, 13);
            return true;
        }
    }
    // Va de la vista que habia al empezar (la guarda 333520) a la de la instruccion, a velocidad pareja; al llegar le devuelve la camara a la pelea.
    bool glide(std::uint32_t take, Float frames) {
        const Float elapsed = g.read_float(at(guion_eventos_combate::tiempo_guion));
        const Float progress = g.div(elapsed, frames);
        const bool moving = less(c, elapsed, frames);
        cost(c, 8);
        if (!moving)
            return ask(3, fn::fight_camera_snap_to_single_fighter_00287CF0, 0x0033300Cu, current_combat(c) + combate::camara_pelea) && advance_from_current(0x00333064u);
        mix(at(guion_eventos_combate::ojo_inicial), data(kShotEye), kEyeMix, kEye, progress);
        mix(at(guion_eventos_combate::objetivo_inicial), data(kShotTarget), kTargetMix, kTarget, progress);
        if (!ask(75, fn::camera_fight_set_eye_target_and_commit_00388C20, 0x0033327Cu, take, frame + kEye, frame + kTarget, kOne)) return false;  // la toma dura este cuadro
        cost(c, 1);
        return true;
    }
    // El punto entre `from` y `to`, en `result` (pila). `scratch`: donde el original lo arma antes de copiarlo.
    void mix(std::uint32_t from, std::uint32_t to, std::uint32_t scratch, std::uint32_t result, Float progress) {
        g.copy128(to, frame + result, v0);
        for (const std::uint32_t axis : {8u, 4u, 0u}) {
            const Float start = g.read_float(from + axis);
            g.write_float(frame + scratch + axis, g.mul_add(start, progress, g.sub(g.read_float(frame + result + axis), start)));
        }
        g.write_float(frame + scratch + 12u, kOne);
        g.copy128(frame + scratch, frame + result, v0);
    }

    // ---- El cuadro ----

    bool run_one(std::uint32_t kind) {
        switch (kind) {
        case kNothing: return advance(5, kind, 0x00332608u);
        case kPlaceRival: return place_rival();
        case kWaitDown: return wait_down();
        case kWaitFewLeft: return wait_few_left();
        case kWaitNoneLeft: return wait_none_left();
        case kWaitTime: return wait_time();
        case kPlayMotion: return play_motion();
        case kHoldRival: return hold_rival();
        case kFreeRival: return free_rival();
        case kEndCombat:
        case kSetClock: return in_same_frame(advance(5, kind, 0x00332E20u));  // ya hicieron lo suyo al llegar a ellas
        case kTuneRivals:
            return in_same_frame(ask(4, fn::set_short_at_0_00389760, 0x00332E48u, ld32(current_combat(c) + kRivals), ld16(data(kSetting))) && advance_from_current(0x00332EA0u));
        case kCameraShot: return camera_shot();
        default: return true;  // kWaitForGroup y kScriptEnd
        }
    }
    bool run_frame() {
        for (;;) {
            instruction = word(ld32(at(guion_eventos_combate::instruccion_actual)));
            again = 0u;
            cost(c, 3);
            if (instruction != 0u) {
                const std::uint32_t kind = ld16(data(0u));
                cost(c, 4);
                if (kind < kInstructions) {
                    cost(c, 7);
                    if (!run_one(kind)) return false;
                }
            }
            cost(c, 2);
            if (again == 0u) return true;
            if (!jump(0x0033257Cu)) return false;
        }
    }

    // En un escenario de la carrera el primer jugador pierde vida todo el tiempo, sin llegar nunca a 0 por esto.
    bool drain_life() {
        constexpr std::uint32_t kLastOfOriginal = 0x00470000u;  // lo que queda en v1
        const std::uint32_t combat = current_combat(c), stage = ld16(ld32(combat + combate::escenario) + tarea_escenario::id_escenario);
        leave_in_v1(c, kDrainingStage);
        cost(c, 6);
        if (stage != kDrainingStage) return true;
        if (!ask(3, fn::team_get_fighter_0028A510, 0x003332BCu, combat + combate::equipos, 0)) return false;
        const std::uint32_t player = u32(answer());
        cost(c, 2);
        if (player == 0u) return jump(0x003332A0u);
        const std::uint32_t life_at = player + luchador::estado_vida;
        const Float life = g.read_float(life_at), loss = g.mul(g.read_float(dato::carrera_vida_perdida_por_cuadro), Float{dt});
        leave_in_v1(c, kLastOfOriginal);
        const bool too_little = less_or_equal(c, life, loss);
        cost(c, 7);
        if (too_little) return jump(0x003332A0u);
        const Float left = g.sub(life, loss);
        leave_in_v1(c, kMaxLife.bits);
        const bool fits = less_or_equal(c, left, kMaxLife);
        cost(c, fits ? 9 : 10);
        g.write_float(life_at, fits ? left : kMaxLife);
        return jump(0x003332A0u);
    }

    bool close(int cycles) {
        dt = ld32(frame);
        cost(c, cycles);
        return kFrame.close(c);
    }
};

// event_script_run_00332530(a0 = guion_eventos_combate, f12 = cuadros que pasaron): un cuadro del guion de la carrera entre casas. Pone a los rivales, espera a que caigan, mueve la
// camara y, en el escenario 25, le quita vida al jugador. El original elige la instruccion con la tabla de saltos 0x479170; aca la eleccion es run_one.
// MOD-HOOK: que hace cada instruccion: EventScript::run_one. Una nueva: un numero desde kInstructions y su caso; lo que hace al llegar a ella va en hud_clock_update_for_fighter_00333520.
// MOD-HOOK: que rival aparece y como: EventScript::set_up (lugar, angulo, vida, factores de danio y los tres datos de la maquina) y give_order (cae, salta, corre o aterriza).
// MOD-HOOK: cuando sigue la carrera: wait_down, wait_few_left, wait_none_left y wait_time; con `return advance...` directo no espera. kWaitForGroup no se destraba aca.
// MOD-HOOK: la camara de la carrera: camera_shot (fija, siguiendo a un rival o deslizandose) y glide; los cuadros que dura estan en la propia instruccion (+8).
// MOD-HOOK: el veneno del escenario 25: drain_life. kDrainingStage dice cual es, y dato::carrera_vida_perdida_por_cuadro, cuanto.
bool event_script_run_00332530(Cpu &c, std::uint32_t depth) {
    const std::uint64_t self = c.r[a0].d[0];
    EventScript run{c, depth, EventScript::kFrame.open(c)};
    run.g.write32(run.frame, run.dt);
    run.script = self;
    run.dt = c.f[12];
    const std::uint32_t stopped = ld8(run.at(guion_eventos_combate::detenido));
    leave_in_v1(c, stopped);
    cost(c, 16);
    if (stopped != 0u) return run.close(14);
    // La traduccion original busca aca tres direcciones de la pila si tiene que seguir ella.
    li(c, s6, run.frame + EventScript::kDestination + 4u);
    li(c, s7, run.frame + EventScript::kDestination + 8u);
    li(c, s8, run.frame + EventScript::kEye + 4u);
    cost(c, 3);
    if (!run.run_frame() || !run.drain_life()) return true;
    const Float time = run.g.add(run.g.read_float(run.at(guion_eventos_combate::tiempo_guion)), Float{run.dt});
    run.g.write_float(run.at(guion_eventos_combate::tiempo_guion), time);
    leave_in_f0(c, time);
    return run.close(17);
}

// ---- La charla antes de cada pelea de la carrera ----

// Los pasos (combate::paso). Entre el 1 y el 10 no hay nada; con cualquier otro valor la fase no hace mas que el cuadro comun.
struct TalkPhase {
    enum Step : std::uint32_t {
        kAskFile = 0u,      // pide el archivo de textos de la charla
        kBuildWindow = 1u,  // cuando llego, arma la ventana con el texto en el idioma elegido
        kStartVoice = 10u,  // arranca la voz y muestra la ventana
        kTalk = 11u,        // espera a que termine la voz, o a que aprieten el boton
        kCloseWindow = 12u,
        kLeave = 13u        // cuando la ventana y la voz terminaron, pasa a la fase kNextPhase
    };
    static constexpr OriginalFrame kFrame{192u, 0u, 5u};
    static constexpr std::uint32_t kNextPhase = 1u, kSkipButton = 0x4000u, kNoVoice = 0xFFFFFFFFu;
    static constexpr std::uint32_t kRequest = 2248u, kTexturePair = 1152u;  // del combate, sin nombre en datos.inc: el pedido del archivo de textos, y las texturas que recibe la ventana
    static constexpr std::uint32_t kRequestBytes = 20u, kHolderBytes = 4u, kWindowBytes = 976u;
    static constexpr std::uint32_t kStreams = 4u, kStreamBytes = 40u;  // del reproductor de flujos
    // Metodos de la peticion de archivo y de la ventana (los de la ventana, por el paso que los usa; no se miraron por adentro).
    static constexpr std::uint32_t kReleaseMethod = 8u, kAskMethod = 12u, kReadMethod = 20u, kBusyMethod = 24u, kSizeMethod = 32u;
    static constexpr std::uint32_t kPrepareMethod = 180u, kFinishedMethod = 364u, kShowMethod = 372u, kCloseMethod = 376u;

    // Datos del disco. Las dos primeras se eligen con camara_pelea::indice_archivo_guion, que es el escenario de la partida: solo valen las de la carrera (16 a 25).
    static constexpr std::uint32_t kTextFiles = dato::archivo_textos_charla_por_escenario, kVoiceFiles = dato::archivo_voz_charla_por_escenario;  // el archivo de textos y el de voz
    static constexpr std::uint32_t kVoiceVariants = dato::variantes_voz_charla;  // file_id_variant_00154200 busca aca otra version segun la voz elegida
    static constexpr std::uint32_t kWindowPlace = dato::ventana_texto_lugar;  // Vec4
    static constexpr std::uint32_t kWindowDepth = gp_::charla_ventana_z;  // gp-N: decimal, reemplaza la z de kWindowPlace

    // En la pila.
    static constexpr std::uint32_t kTextRequest = 96u, kPlace = 144u, kPlaceCopy = 160u, kStart = 176u, kFade = 188u;
    static constexpr std::uint32_t kRequestTable = 16u, kOffsets = 20u, kBase = 24u, kThird = 28u, kHalves = 32u;  // de kTextRequest: su tabla, donde empiezan los desplazamientos y los datos

    Guest g;
    std::uint32_t frame;
    Cpu &c = *g.c;
    // Lo que sobrevive a las llamadas, donde lo busca la traduccion.
    std::uint64_t &combat = c.r[s2].d[0], &kept = c.r[s0].d[0], &other = c.r[s1].d[0], &holder = c.r[s3].d[0], &language = c.r[s4].d[0];

    std::uint32_t at(std::uint32_t field) const { return u32(combat) + field; }
    std::uint32_t field(std::uint32_t which) const { return ld32(at(which)); }
    std::uint64_t answer() const { return c.r[v0].d[0]; }
    // false = la llamada no volvio: hay que salir sin tocar nada (tambien en las que siguen).
    template <class... A> bool ask(int cycles, std::uint32_t target, std::uint32_t back, A... values) {
        cost(c, cycles);
        return call_game(c, g.depth, target, back, values...);
    }
    template <class... A> bool ask_request(int cycles, std::uint32_t method, std::uint32_t back, A... values) {
        const std::uint32_t request = field(kRequest);
        return ask(cycles, ld32(ld32(request + peticion_archivo::tabla_virtual) + method), back, request, values...);
    }
    template <class... A> bool ask_window(std::uint32_t method, std::uint32_t back, A... values) {
        const std::uint32_t window = field(combate::ventana_charla);
        return ask(5, ld32(ld32(window + ventana_de_dialogo::tabla_virtual) + method), back, window, values...);
    }
    // El reproductor de flujos; el original pide el juego dos veces.
    bool find_player(int cycles, std::uint32_t back_first, std::uint32_t back_second, std::uint32_t &player) {
        if (!ask(cycles, fn::get_game_001363C0, back_first) || !ask(2, fn::get_game_001363C0, back_second)) return false;
        player = ld32(u32(answer()) + juego::reproductor_flujos);
        return true;
    }
    static std::uint32_t stream(std::uint32_t player, std::uint32_t voice) { return ld32(player + kStreams) + kStreamBytes * voice; }
    static std::uint32_t talk_entry(std::uint32_t table, std::uint32_t talk) { return ld32(table + 4u * talk); }
    std::uint32_t talk() const { return ld16(at(combate::camara_pelea + camara_pelea::indice_archivo_guion)); }

    // Las tres maneras de terminar el cuadro.
    bool next_step(int cycles) {
        const std::uint32_t next = ld16(at(combate::paso)) + 1u;
        leave_in_v1(c, next);
        cost(c, cycles);
        st16(at(combate::paso), u16(next));
        return true;
    }
    bool leave_now(int cycles) {
        cost(c, cycles);
        return kFrame.close(c);
    }

    // Los pasos devuelven false si una llamada no volvio o si ya salieron de la funcion.
    bool ask_file() {
        if (!ask(20, fn::operator_new_00100590, 0x0027C0ECu, kRequestBytes)) return false;
        kept = answer();
        cost(c, 2);
        if (kept != 0u && !ask(2, fn::file_request_construct_00154D40, 0x0027C0FCu, kept)) return false;
        st32(at(kRequest), u32(kept));
        if (!ask_request(11, kAskMethod, 0x0027C128u, talk_entry(kTextFiles, talk()))) return false;
        if (!ask_request(5, kSizeMethod, 0x0027C13Cu)) return false;
        if (!ask(2, fn::operator_new_array_00100480, 0x0027C144u, answer())) return false;
        st32(at(combate::bufer_propio_1), u32(answer()));
        if (!ask_request(8, kReadMethod, 0x0027C164u, field(combate::bufer_propio_1), 0, 0)) return false;
        if (!ask(2, fn::update_flags_of_three_children_00292140, 0x0027C16Cu, field(combate::hud))) return false;
        return next_step(4);
    }

    // El texto de la charla: el archivo tiene uno por idioma; se arma un pedido en la pila para encontrarlo.
    bool find_text() {
        if (!ask(24, fn::get_game_001363C0, 0x0027C248u)) return false;
        other = word(ld32(u32(answer())));
        language = ld16(reg(c, gp) - gp_::idioma_textos);
        holder = word(field(combate::bufer_propio_2));
        const std::uint32_t request = frame + kTextRequest;
        if (!ask(5, fn::file_request_construct_00154D40, 0x0027C25Cu, request)) return false;
        kept = word(request + kRequestTable);
        st32(request + kRequestTable, dato::tv_peticion_archivo);
        for (const std::uint32_t empty : {kOffsets, kBase, kThird}) st32(request + empty, 0u);
        for (const std::uint32_t empty : {kHalves, kHalves + 2u}) st16(request + empty, 0u);
        if (!ask(12, fn::request_bind_header_00153FE0, 0x0027C28Cu, request, ld32(u32(holder)))) return false;
        const std::uint32_t text = ld32(request + kBase) + ld32(ld32(request + kOffsets) + 4u * u32(language));
        st32(request + kRequestTable, dato::tv_peticion_archivo);
        kept = word(text);
        if (!ask(12, fn::clear_fields_then_154ca0_00154110, 0x0027C2BCu, request)) return false;
        return ask(3, fn::file_request_destruct_00154CD0, 0x0027C2C8u, request, 0);
    }
    bool build_window() {
        if (!ask_request(21, kBusyMethod, 0x0027C190u)) return false;
        cost(c, 2);
        if (answer() != 0u) {
            leave_now(8);
            return false;
        }
        const bool has_request = field(kRequest) != 0u;
        cost(c, 3);
        if (has_request && !ask_request(4, kReleaseMethod, 0x0027C1B4u, 1)) return false;
        st32(at(kRequest), 0u);
        if (!ask(3, fn::operator_new_00100590, 0x0027C1C0u, kHolderBytes)) return false;
        cost(c, 2);
        if (answer() != 0u) {
            st32(u32(answer()), field(combate::bufer_propio_1));
            cost(c, 3);
            if (cut_point(c, 0x0027C1C8u)) return false;
        }
        st32(at(combate::bufer_propio_2), u32(answer()));
        if (!ask(3, fn::operator_new_00100590, 0x0027C1D4u, kWindowBytes)) return false;
        kept = answer();
        cost(c, 2);
        if (kept != 0u && !ask(3, fn::construct_003322B0, 0x0027C1E8u, kept, 1)) return false;
        st32(at(combate::ventana_charla), u32(kept));

        g.copy128(kWindowPlace, frame + kPlaceCopy, v1);
        g.write_float(frame + kPlaceCopy + 8u, g.read_float(reg(c, gp) - kWindowDepth));
        g.copy128(frame + kPlaceCopy, frame + kPlace, v0);
        g.write_float(frame + kStart, g.read_float(dato::posicion_inicial_ventana_x));
        g.write_float(frame + kStart + 4u, g.read_float(dato::posicion_inicial_ventana_y));
        if (!find_text()) return false;
        if (!ask(3, fn::get_entry_pointer_by_remapped_index_0025CB70, 0x0027C2D4u, other, 1)) return false;
        if (!ask(8, fn::dialogue_text_window_create_and_layout_00331E70, 0x0027C2F4u, field(combate::ventana_charla), frame + kPlace, frame + kStart, 1, answer(), kept,
                 field(kTexturePair))) return false;
        if (!ask_window(kPrepareMethod, 0x0027C308u, 0)) return false;
        leave_in_v1(c, kStartVoice);
        cost(c, 3);
        st16(at(combate::paso), kStartVoice);
        return true;
    }

    bool start_voice() {
        kept = ld16(reg(c, gp) - gp_::idioma_voces);
        std::uint32_t player = 0u;
        if (!find_player(15, 0x0027C31Cu, 0x0027C324u, player)) return false;
        const std::uint64_t voices = kept;
        kept = word(player);
        if (!ask(11, fn::file_id_variant_00154200, 0x0027C350u, talk_entry(kVoiceFiles, talk()), kVoiceVariants, voices)) return false;
        if (!ask(3, fn::stream_player_play_file_001CEAA0, 0x0027C35Cu, kept, answer())) return false;
        st32(at(combate::voz_charla), u32(answer()));
        other = word(u32(answer()));
        if (!find_player(3, 0x0027C368u, 0x0027C370u, player)) return false;
        kept = word(player);
        cost(c, 2);
        if (i64(other) >= 0) {
            if (!ask(5, fn::stream_player_set_volume_001CE8B0, 0x0027C38Cu, kept, other, kOne)) return false;
            if (!ask(8, fn::stream_fade_001CF5B0, 0x0027C3ACu, stream(u32(kept), u32(other)), 0, kZero)) return false;
        }
        if (!ask(2, fn::get_game_001363C0, 0x0027C3B4u)) return false;
        const std::uint32_t camera = ld32(u32(answer()) + juego::camara_principal);
        cost(c, camera != 0u ? 4 : 3);
        if (!ask_window(kShowMethod, 0x0027C3D8u, camera != 0u ? camera + camara::gestor_tareas : 0u)) return false;
        return next_step(4);
    }

    // Le pregunta algo a la voz de la charla. Sin voz, la respuesta es `without`. Cuentan ocho bits.
    bool ask_voice(std::uint32_t player, std::uint32_t question, std::uint32_t back, std::uint32_t without) {
        const std::uint32_t voice = field(combate::voz_charla);
        cost(c, 3);
        if (i32(voice) >= 0) {
            if (!ask(6, question, back, stream(player, voice))) return false;
            leave_in_v1(c, answer() & 0xFFu);
            cost(c, 5);
        } else {
            leave_in_v1(c, without);
            cost(c, 4);
        }
        return true;
    }
    bool skip() {
        g.write_float(frame + kFade, kOne);
        kept = word(field(combate::voz_charla));
        std::uint32_t player = 0u;
        if (!find_player(4, 0x0027C534u, 0x0027C53Cu, player)) return false;
        cost(c, 2);
        if (i64(kept) >= 0) {
            if (!ask(7, fn::update_fade_001CF3B0, 0x0027C570u, stream(player, u32(kept)), frame + kFade)) return false;
            cost(c, 2);
            leave_in_v1(c, ld16(at(combate::paso)));  // ya leido cuando el juego puede cortar
            if (cut_point(c, 0x0027C548u)) return false;
        } else {
            cost(c, 1);
        }
        next_step(3);
        return !cut_point(c, 0x0027C510u);
    }
    bool talk_step() {
        if (!ask(12, fn::get_pads_00135C90, 0x0027C3F0u)) return false;
        if (!ask(3, fn::pad_get_pressed_0013B180, 0x0027C3FCu, answer(), 0)) return false;
        const bool pressed = (answer() & kSkipButton) != 0u;
        cost(c, 4);
        if (pressed) return skip();
        std::uint32_t player = 0u;
        if (!find_player(2, 0x0027C414u, 0x0027C41Cu, player)) return false;
        if (!ask_voice(player, fn::stream_busy_001CF330, 0x0027C440u, 0u)) return false;
        if (c.r[v1].d[0] == 0u) return next_step(4);
        leave_now(8);
        return false;
    }

    bool close_window() {
        if (!ask(9, fn::battle_update_three_object_flags_002921C0, 0x0027C470u, field(combate::hud))) return false;
        if (!ask_window(kCloseMethod, 0x0027C484u)) return false;
        return next_step(4);
    }
    bool leave_phase() {
        cost(c, 4);
        if (!ask_window(kFinishedMethod, 0x0027C4A8u)) return false;
        cost(c, 2);
        const bool closed = answer() != 0u;
        if (closed) {
            std::uint32_t player = 0u;
            if (!find_player(2, 0x0027C4B8u, 0x0027C4C0u, player)) return false;
            if (!ask_voice(player, fn::stream_voice_release_if_finished_001CF210, 0x0027C4E4u, 1u)) return false;
        }
        if (!closed || c.r[v1].d[0] == 0u) {
            leave_now(8);
            return false;
        }
        leave_in_v1(c, kNextPhase);
        st32(at(combate::voz_charla), kNoVoice);
        st16(at(combate::fase), kNextPhase);
        st16(at(combate::paso), paso_fase_combate::inicio_fase);
        cost(c, 5);
        return true;
    }

    bool run() {
        switch (ld16(at(combate::paso))) {
        case kAskFile: return ask_file();
        case kBuildWindow: return build_window();
        case kStartVoice: return start_voice();
        case kTalk: return talk_step();
        case kCloseWindow: return close_window();
        case kLeave: return leave_phase();
        default:
            leave_in_v1(c, kBuildWindow);  // el ultimo numero con el que compara el original
            cost(c, 20);
            return true;
        }
    }
};

// battle_phase_event_script_0027C070(a0 = combate): un cuadro de la charla que hay antes de pelear en la carrera entre casas: una ventana con el texto y la voz. Cual es la charla lo dice
// el escenario (camara_pelea::indice_archivo_guion): solo la tienen los de la carrera, 16 a 25. Antes corre el cuadro comun a todas las fases (battle_update_00281200).
// MOD-HOOK: con que boton se saltea: kSkipButton (los de pad_get_pressed_0013B180). Para que no se pueda, dejar `pressed` en false.
// MOD-HOOK: que textos y que voz van con cada charla: kTextFiles y kVoiceFiles. Donde va la ventana: kWindowPlace y kWindowDepth.
bool battle_phase_event_script_0027C070(Cpu &c, std::uint32_t depth) {
    const std::uint64_t self = c.r[a0].d[0];
    TalkPhase phase{{&c, depth}, TalkPhase::kFrame.open(c)};
    phase.combat = self;
    if (!phase.ask(9, fn::battle_update_00281200, 0x0027C094u, self)) return true;
    if (!phase.run()) return true;
    return phase.leave_now(9);
}

}  // namespace clean
