// fighter: los comandos del guion de un movimiento, en C++ comun (etapa 4). Lo incluye overrides_clean.cpp, despues de
// fighter_clean.cpp.
//
// Los 119 comandos (0 a 118) que elegia la tabla 0x46F450.
// Sus puntos de retorno no estan en config/overrides.txt: lo que sobrevive a una llamada va en los registros y la pila del original (ver "Funciones que
// llaman a otras sin ser corrutinas" en fighter_clean.cpp).
// Comprobacion: python tools/re/etapa4_check.py 295710

namespace clean {

// Un comando: cuando (+0), que hacer (+2), dos numeros de 16 bits y dos decimales. Que es cada uno depende del comando.
struct ScriptCommand {
    enum Number : std::uint32_t {
        kPlayMotion = 2u,         // movimiento, cuadros de mezcla (decimal 1), si se repite (numero 2) y desde que cuadro (decimal 2)
        kDamage = 3u,             // danio
        kKnockback = 4u,          // frenado (en centesimos), duracion del tambaleo, velocidad horizontal y de subida
        kHitStop = 5u,            // si frena, escala del tiempo y duracion
        kCloseupSlowdown = 6u,    // duracion y escala del tiempo durante el primer plano
        kPartHits = 7u,           // parte, clase de golpe, cuadros y modo
        kPartStops = 8u,          // parte
        kPartOn = 9u,             // parte
        kPartOff = 10u,           // parte
        kInput = 11u,             // los botones: los mira el control
        kInputAndCount = 13u,     // los botones, y si es atacando o libre lo anota el rival
        kPartSize = 14u,          // parte y tamanio (1 = de fabrica)
        kCloseup = 15u,           // que primer plano, duracion y dos parametros; desde 3000, volver a la camara de siempre
        kBigBangOnHit = 16u,      // que Big Bang Attack sigue si conecta
        kSound = 17u,             // sonido del banco comun
        kEffectAtFighter = 18u,   // efecto y desplazamiento, donde esta parado el luchador
        kEffectAtBody = 19u,      // efecto y desplazamiento, en el nodo principal del cuerpo
        kCameraShake = 20u,       // amplitud y caida
        kBackToIdle = 21u,        // si deja el movimiento como esta
        kPartPlace = 22u,         // parte y desplazamiento
        kNothing = 23u,
        kFirstEffectAtPoint = 24u, kLastEffectAtPoint = 46u,  // efecto y desplazamiento, en un punto del cuerpo (kPoints)
        kGuardKind = 47u,         // como se bloquea: con 1, ataque_tipo_bloqueo 2; con cualquier otro numero, 1
        kWindowToJump = 48u,      // ventana de botones: cual, en que cuadro se cierra y a que cuadro salta quien los aprieta
        kFighterSound = 49u,      // sonido del banco del luchador
        kWindowToStay = 50u,      // ventana de botones: cual, en que cuadro se cierra y a que cuadro salta quien NO los apreto
        kChainMark = 51u,         // si o no: ScriptCommand::kByte16954
        kPushPriority = 52u,      // kPassThrough, kFactoryPush o kHoldsGround
        kFeet = 53u,              // si cada pie esta apoyado
        kFaceRival = 54u,
        kVariant = 55u,           // que golpe es, para el que sigue (luchador::variante)
        kCosmo = 56u,             // cuanto cosmo suma o, si es negativo, gasta
        kVoice = 57u,             // voz
        kRandomVoice = 58u,       // cuatro voces (las ultimas dos, en los decimales): suena una al azar. 0 = lugar vacio
        kAttachedObject = 59u,    // objeto que el golpe le cuelga a la victima
        kFirstEffectLeftAtPoint = 60u, kLastEffectLeftAtPoint = 82u,  // como los de 24 a 46, pero el efecto queda en ese lugar y no sigue al cuerpo
        kHitSpark = 83u,          // destello del golpe: efecto y desplazamiento
        kHitSound = 84u,          // sonido del golpe, del banco comun
        kHitFighterSound = 85u,   // sonido del golpe, del banco del luchador
        kJumpIfHit = 86u,         // si ya conecto, el movimiento salta a este cuadro
        kJumpIfMissed = 87u,      // lo mismo, si todavia no conecto
        // Los de 88 a 101 y el 117 son para el golpe que va suelto (lo que se lanza): se los lleva cada proyectil al salir.
        kThrownMode = 88u,        // objeto_golpe::clase
        kThrownKind = 89u,        // clase de golpe
        kThrownFrames = 90u,      // cuantos cuadros pega
        kThrownSize = 91u,        // tamanio de la parte que pega
        kThrownDamage = 92u,      // danio (decimal)
        kThrownKnockback = 93u,   // lo mismo que kKnockback
        kThrownSpark = 94u,       // lo mismo que kHitSpark
        kThrownSound = 95u,       // lo mismo que kHitSound
        kThrownFighterSound = 96u,  // lo mismo que kHitFighterSound
        kThrownHitStop = 97u,     // lo mismo que kHitStop
        kThrownAttachedObject = 98u,  // lo mismo que kAttachedObject
        kThrownAilment = 99u,     // lo mismo que kAilment
        kThrownGuardKind = 100u,  // ataque_tipo_bloqueo, tal cual (0 se bloquea, 3 pasa la guardia)
        kThrownChip = 101u,       // si quita vida aunque se bloquee
        kAilment = 102u,          // estado alterado que deja el golpe, y cuanto dura
        kTimeScale = 103u,        // de quien (0: el luchador; otro: toda la pelea), escala del tiempo y duracion
        kPartOnlyTouches = 104u,  // parte, y si al tocar no empuja ni deja el estado alterado
        kCloseupLastCut = 105u,   // si o no: luchador::primer_plano_corte_final
        kCloseupF16Value = 106u, kCloseupTurn = 107u, kCloseupDistanceSpeed = 108u, kCloseupHeightSpeed = 109u,  // un decimal cada uno
        kGrabbable = 110u,        // si el ataque en curso se puede agarrar
        kFirstUnused = 111u, kLastUnused = 114u,  // no hacen nada
        kOpacity = 115u,          // opacidad del luchador
        kKeepsFall = 116u,        // si la victima conserva la velocidad de caida que traia
        kThrownKeepsFall = 117u,  // lo mismo que kKeepsFall
        kWatchRival = 118u,       // si o no: kByte16984 (seguir al rival con la mirada)
        kCommands = 119u,
    };
    // Los campos de un comando.
    static constexpr std::uint32_t kNumber = 2u, kFirst = 4u, kSecond = 6u, kThird = 8u, kFourth = 12u;

    static constexpr OriginalFrame kFrame{720u, 16u, 6u};  // f20 va abajo de todo
    // En la pila: desplazamientos y matrices de los efectos.
    static constexpr std::uint32_t kThrownShift = 496u, kHitShift = 672u;
    static constexpr std::uint32_t kBodyTurn = 128u, kFighterTurn = 192u, kBodyMatrix = 256u, kBodyShift = 320u, kBodyShiftMatrix = 336u, kNodePlace = 400u;
    static constexpr std::uint32_t kShift = 416u, kFighterMatrix = 432u, kBodyFinal = 512u, kSharedMatrix = 576u, kFighterShift = 640u, kPartShift = 656u;

    // Campos sin nombre seguro.
    static constexpr std::uint32_t kKeepsVariant = 17620u;  // 1: el proximo movimiento no borra la variante del ataque
    static constexpr std::uint32_t kByte16954 = 16954u;     // vuelve a 0 con cada movimiento; lo miran las que deciden si se puede encadenar
    static constexpr std::uint32_t kMotionFrames = 16u, kCurrentFrame = 28u;  // de luchador::datos_movimiento_actual y de datos_accion_actual
    static constexpr std::uint32_t kView120 = 120u;         // del combate: se lo pasa, sin mirarlo, a quien crea los efectos del personaje
    // De cada una de las 14 partes golpeables, desde el luchador. Las diez primeras son del cuerpo; las demas se prenden al golpear y se apagan al terminar.
    static constexpr std::uint32_t kPartBytes = 560u, kPartOnlyTouch = 7586u, kPartActive = 7616u, kPartMode = 7632u, kPartKind = 7634u, kPartFrames = 7636u, kPartMark = 7644u, kBodyParts = 10u;
    // Lo que va antes del danio en luchador::parametros_guion (ver `thrown`).
    static constexpr std::uint32_t kMode = 0u, kKind = 2u, kFrames = 4u, kSize = 8u;
    // Valores de kPushPriority: nadie lo empuja, lo que traiga el personaje, y no cede ante el rival.
    enum PushPriority : std::uint32_t { kPassThrough = 0u, kFactoryPush = 1u, kHoldsGround = 2u };
    static constexpr std::uint32_t kHalfCosmoCost = 4u;     // efecto de estado: el cosmo cuesta la mitad
    static constexpr std::uint32_t kCosmoWindow = 3u;       // la ventana que se acierta sola con nivel de cosmo 2
    static constexpr std::uint32_t kUnblockableHit = 18u, kPassesGuard = 3u;  // clase de golpe, y estado_luchador::ataque_tipo_bloqueo

    static constexpr std::uint32_t kInputMethod = 192u, kFactoryPushMethod = 72u;  // del control y del luchador
    static constexpr std::uint32_t kOpacityMethod = 212u;                          // del modelo
    static constexpr std::uint32_t kEffectTable = 144u, kPlaceMethod = 100u;       // de un efecto recien creado: ponerlo en una matriz
    static constexpr std::uint32_t kSharedEffects = 48u;  // los de numero menor son de todos (combate::gestor_efectos); los demas, del personaje
    static constexpr std::uint32_t kFollowingEffect = 26u;  // el unico comun al que se le dice de quien es
    static constexpr std::uint32_t kFirstNoCloseup = 3000u, kNone16 = 0xFFFFu;
    static constexpr std::uint32_t kJumpTable = 0x0046F450u;  // la tabla del original; no se lee, pero algunos comandos dejan su direccion en v1
    static constexpr std::uint32_t kInputJump = 0x0029583Cu;  // adonde salta la tabla con el comando 11
    static constexpr Float kTwoTo31{f32(2147483648.0f)}, kHundred{f32(100.0f)}, kTwoFrames{f32(2.0f)}, kHalfCost{f32(0.5f)}, kCloseupF16{f32(0.01f)};

    Cpu &c;
    std::uint32_t depth, frame, number;
    Guest g{&c, depth};
    // Lo que sobrevive a una llamada, donde lo busca la traduccion original.
    std::uint64_t &fighter = c.r[s0].d[0];
    std::uint64_t &accepted = c.r[s1].d[0];
    std::uint64_t &reader = c.r[s2].d[0];   // a3: lo usa solo el control
    std::uint64_t &command = c.r[s3].d[0];
    std::uint64_t &source = c.r[s4].d[0];   // a1: idem

    std::uint32_t at(std::uint32_t field) const { return u32(fighter) + field; }
    std::uint32_t status(std::uint32_t field = 0u) const { return at(luchador::estado) + field; }
    // El mismo dato del ataque (los campos ataque_ de estado_luchador), en el golpe suelto: van en el mismo orden, corridos.
    std::uint32_t thrown(std::uint32_t attack_field) const { return at(luchador::parametros_guion) + attack_field + (attack_field < estado_luchador::ataque_vector ? 12u : 16u); }
    std::uint32_t half(std::uint32_t field) const { return ld16(u32(command) + field); }
    Float real(std::uint32_t field) const { return Float{ld32(u32(command) + field)}; }
    std::uint32_t part_at(std::uint32_t part) const { return at(part * kPartBytes); }
    std::uint64_t answer() const { return c.r[v0].d[0]; }

    // Todo lo que devuelve bool: false = una llamada no volvio, hay que salir sin tocar nada.
    template <class... A> bool ask(int cycles, std::uint32_t target, std::uint32_t back, A... values) {
        cost(c, cycles);
        return call_game(c, depth, target, back, values...);
    }
    bool jump(std::uint32_t resume) { return !cut_point(c, resume); }  // saltos del original donde el juego puede cortar
    // Como termina un comando. `result`: 1 si se cumplio; 0 si no era el momento, no se apretaron los botones o el movimiento se termino.
    bool finish(int cycles, std::uint64_t result = 1u) {
        cost(c, cycles + 12);
        c.r[v0].d[0] = result;
        return true;
    }
    // Decimal a entero sin signo de 32 bits, como lo hace el compilador del juego.
    std::uint32_t to_unsigned(Float x) {
        const bool large = less_or_equal(c, kTwoTo31, x);
        const Float whole{fp::cvt_w_s(large ? g.sub(x, kTwoTo31).bits : x.bits)};
        leave_in_f0(c, whole);
        cost(c, large ? 7 : 4);
        return large ? whole.bits | 0x80000000u : whole.bits;
    }
    // El desplazamiento que trae el comando: costado, altura (un entero con signo) y frente.
    void write_shift(std::uint32_t scratch) {
        g.write_float(frame + scratch, real(kThird));
        g.write_float(frame + scratch + 4u, Guest::from_int(u32(i32(i16(half(kSecond))))));
        g.write_float(frame + scratch + 8u, real(kFourth));
        g.write_float(frame + scratch + 12u, kOne);
    }

    // ---- Botones ----

    // El control del jugador compara lo que se apreto con lo que pide el comando. El de la maquina es un metodo vacio: contesta lo que ya habia en v0 (`untouched`), que en el
    // original nunca es 0. Para la maquina, los botones del guion siempre estan apretados.
    bool ask_control(int cycles, std::uint32_t back, std::uint32_t untouched) {
        const std::uint32_t control = ld32(at(luchador::control));
        c.r[v0].d[0] = untouched;
        return ask(cycles, ld32(ld32(control + control_peleador::tabla_virtual) + kInputMethod), back, control, source, command, reader);
    }
    // La ultima situacion con que el original compara la del luchador: queda en v0. Quieto se compara al final y sin cargarla.
    static std::uint32_t compared_last(std::uint32_t state) { return state == estado_accion::neutral ? estado_accion::guardia : state; }
    // El rival anota que lo atacaron, si esta en condiciones.
    bool count_for_rival(int cycles, std::uint32_t back_rival, std::uint32_t back_count) {
        const std::uint32_t rival = ld32(at(luchador::rival));
        cost(c, cycles);
        if (rival == 0u) return finish(0, accepted);
        if (!ask(2, fn::return_self_if_field_84_zero_002B0C30, back_rival, rival)) return false;
        cost(c, 2);
        if (answer() == 0u) return finish(0, accepted);
        if (!ask(2, fn::increment_half_at_38_if_active_byte_003B5120, back_count, u32(answer()) + luchador::registro_combate)) return false;
        return finish(2, accepted);
    }
    // Empieza un ataque comun si se apretaron sus botones. Solo quieto, caminando o cubriendose, y con tiempo en el reloj.
    bool attack_on_input() {
        const std::uint32_t hud = ld32(current_combat(c) + combate::hud);
        bool time_over = false;
        c.r[s5].d[0] = 0u;
        cost(c, 4);
        if (hud != 0u) {
            const std::uint32_t clock = ld32(hud + hud::reloj);
            cost(c, 3);
            if (clock != 0u) {
                if (!ask(2, fn::hud_clock_expired_001C6D00, 0x00295794u, clock)) return false;
                time_over = answer() != 0u;
                cost(c, time_over ? 3 : 2);
            }
        }
        cost(c, 3);
        if (time_over) return finish(0, accepted);
        const std::uint32_t state = ld16(at(luchador::estado_accion));
        leave_in_v1(c, state);
        if (!is_one_of(c, state, {estado_accion::desplazamiento, estado_accion::guardia}) && state != estado_accion::neutral) return finish(1, accepted);
        if (!ask_control(7, 0x002957F4u, compared_last(state))) return false;
        accepted = answer() & 0xFFu;
        cost(c, 3);
        if (accepted == 0u) return finish(0, accepted);
        if (!ask(2, fn::fighter_enter_attack_0200_00296E60, 0x00295808u, fighter)) return false;
        st16(at(luchador::variante), u16(half(kSecond)));
        return count_for_rival(5, 0x00295824u, 0x00295834u);
    }
    bool input_and_count() {
        const std::uint32_t state = ld16(at(luchador::estado_accion));
        leave_in_v1(c, state);
        if (!is_one_of(c, state, {estado_accion::ataque, estado_accion::desplazamiento, estado_accion::guardia}) && state != estado_accion::neutral) return finish(2, accepted);
        if (!ask_control(7, 0x002958ACu, compared_last(state))) return false;
        accepted = answer() & 0xFFu;
        cost(c, 3);
        return accepted == 0u ? finish(0, accepted) : count_for_rival(3, 0x002958CCu, 0x002958DCu);
    }
    bool input() { return ask_control(5, 0x00295850u, kInputJump) && finish(2, answer() & 0xFFu); }

    // ---- Movimiento ----

    // Todo lo del ataque anterior (danio, efectos, partes que pegan, marcas de haber conectado) vuelve a cero.
    bool play_motion() {
        if (!ask(2, fn::fighter_status_reset_attack_002B4D00, 0x00295970u, status()) || !ask(2, fn::fighter_status_reset_hit_stop_002B4CD0, 0x00295978u, status()) ||
            !ask(6, fn::fighter_play_motion_002A6AA0, 0x00295990u, fighter, half(kFirst), half(kSecond) != 0u ? 1u : 0u, real(kThird)))
            return false;
        skip_to_frame(real(kFourth));
        st8(at(kMotionByte), 1u);
        if (!ask(4, fn::fighter_reset_14_record_slots_0028DBD0, 0x00296AF8u, at(luchador::modelo)) ||
            !ask(4, ld32(ld32(at(luchador::tabla_virtual)) + kFactoryPushMethod), 0x00296B08u, fighter) ||
            !ask(4, fn::fighter_turn_to_rival_usual_angle_0029F3F0, 0x00296B18u, fighter, kOne))
            return false;
        plant_feet(u32(fighter));
        const bool keeps_variant = ld8(at(kKeepsVariant)) != 0u;
        cost(c, keeps_variant ? 10 : 8);
        if (!jump(keeps_variant ? 0x002959CCu : 0x002959D4u)) return false;
        if (keeps_variant) st8(at(kKeepsVariant), 0u);
        else st16(at(luchador::variante), 0u);
        for (const std::uint32_t mark : {luchador::aviso_para_ia, kByte16954, luchador::marca_golpe_conectado, luchador::marca_golpe_suelto_conectado}) st8(at(mark), 0u);
        return finish(8);
    }
    void skip_to_frame(Float start) {
        cost(c, 6);
        if (equal(c, kZero, start)) return;
        cost(c, 4);
        if (ld16(ld32(at(luchador::datos_movimiento_actual)) + kMotionFrames) == 0u) return;
        const std::uint32_t playing = ld32(at(luchador::datos_accion_actual));
        cost(c, 3);
        if (playing == 0u) return;
        g.write_float(playing + kCurrentFrame, start);
        cost(c, 2);
    }
    // Una ventana de botones. `keeps_frame`: false = si se cierra sin que los aprieten, el movimiento salta (FighterUpdate::step_window). La de kCosmoWindow se acierta sola
    // con nivel de cosmo 2 (dato::umbral_nivel_cosmo): el comando del que se salta al acertar contesta 1 en ese caso, y el otro al reves.
    bool open_window(bool keeps_frame) {
        const Float left = g.sub(Guest::from_int(half(kSecond)), Float{ld32(at(luchador::tiempo_accion))}), target = real(kThird);
        st16(at(luchador::ventana_tipo), u16(half(kFirst)));
        st8(status(estado_luchador::ventana_conserva_cuadro), keeps_frame ? 1u : 0u);
        g.write_float(at(luchador::ventana_tiempo), left);
        g.write_float(status(estado_luchador::ventana_cuadro_al_fallar), target);
        st8(at(luchador::ventana_recien_abierta), 1u);
        if (!ask(19, fn::fighter_has_halfword_82_above_one_002B4340, keeps_frame ? 0x00296618u : 0x00296690u, status())) return false;
        cost(c, 2);
        if (answer() != 0u) {
            if (!ask(3, fn::fighter_hit_window_00295680, keeps_frame ? 0x00296DE0u : 0x00296DF4u, fighter, kCosmoWindow)) return false;
            accepted = 1u;
            cost(c, 2);
            if (!jump(keeps_frame ? 0x00296620u : 0x00296698u)) return false;
        }
        return keeps_frame ? finish(2, accepted) : finish(4, accepted != 0u ? 0u : 1u);
    }
    // Solo con kFactoryPush llama al metodo del personaje, el mismo que corre al empezar cada movimiento. Con cualquier otro numero no hace nada.
    bool push_priority() {
        const std::uint32_t kind = half(kFirst);
        leave_in_v1(c, kind);
        cost(c, 4);
        if (kind == kHoldsGround) {
            st8(at(luchador::medir_si_esta_quieto), 1u);
            st16(at(luchador::prioridad_empuje), 1u);
            return finish(6);
        }
        cost(c, 3);
        if (kind == kFactoryPush) return ask(4, ld32(ld32(at(luchador::tabla_virtual)) + kFactoryPushMethod), 0x002967ACu, fighter) && finish(5);
        cost(c, 2);
        if (kind != kPassThrough) return finish(4);
        st8(at(luchador::medir_si_esta_quieto), 0u);
        st16(at(luchador::prioridad_empuje), 0u);
        return finish(6);
    }
    bool feet() {
        std::uint64_t &foot_b = c.r[a0].d[0];
        const std::uint32_t foot_a = half(kFirst) != 0u ? 1u : 0u;
        foot_b = half(kSecond) != 0u ? 1u : 0u;
        leave_in_v1(c, foot_a);
        cost(c, 6);
        st8(at(luchador::apoyo_a), foot_a);
        if (foot_a == 0u) {
            cost(c, 2);
            st32(status(estado_luchador::apoyo_a_reloj), 0u);
            if (!jump(0x002967E4u)) return false;
        }
        st8(at(luchador::apoyo_b), u8(foot_b));
        cost(c, 3);
        if (foot_b == 0u) {
            st32(status(estado_luchador::apoyo_b_reloj), 0u);
            cost(c, 1);
        }
        st8(at(luchador::apoyo_a_marca), foot_a);
        st8(at(luchador::apoyo_b_marca), u8(foot_b));
        return finish(4);
    }
    bool face_rival() { return ask(4, fn::fighter_turn_to_rival_usual_angle_0029F3F0, 0x00296814u, fighter, kOne) && finish(2); }
    bool set_flag(std::uint32_t address, int cycles = 5) {
        st8(address, half(kFirst) != 0u ? 1u : 0u);
        return finish(cycles);
    }
    // El movimiento sigue desde otro cuadro, segun si el golpe ya conecto. Contesta 0, salte o no.
    bool jump_if(bool wanted, std::uint32_t back) {
        const bool connected = ld8(at(luchador::marca_golpe_conectado)) != 0u;
        cost(c, 3);
        if (connected != wanted) return finish(0, accepted);
        return ask(9, fn::fighter_motion_set_frame_and_indices_0028F340, back, at(luchador::pistas_movimiento), 0, Guest::from_int(half(kFirst))) && finish(2, accepted);
    }
    // El movimiento se termino: se queda quieto y se cierra la ventana para encadenar. Contesta 0.
    bool back_to_idle() {
        const bool keeps_motion = half(kFirst) != 0u;
        cost(c, 3);
        if (!ask(2, fn::fighter_reset_14_record_slots_0028DBD0, keeps_motion ? 0x00295934u : 0x002958F8u, at(luchador::modelo)) ||
            !ask(4, fn::fighter_enter_idle_0100_0029DE50, keeps_motion ? 0x00295944u : 0x00295908u, fighter, keeps_motion ? 1u : 0u, kZero))
            return false;
        st16(at(luchador::ventana_tipo), kNone16);
        st32(at(luchador::ventana_tiempo), 0u);
        st8(at(luchador::ventana_acertada), 0u);
        st8(at(luchador::ventana_recien_abierta), 0u);
        return ask(7, fn::fighter_status_reset_hit_stop_002B4CD0, keeps_motion ? 0x00295960u : 0x00295924u, status()) && finish(2, accepted);
    }

    // ---- Que hace el golpe ----

    // El danio, y el cosmo que da intentarlo (hoy, nada). Si el combate tiene los golpes anulados no se escribe: queda el del ataque de fabrica.
    bool damage() {
        const std::uint32_t points = half(kFirst);
        cost(c, 10);
        if (hits_disabled(c) != 0u) {
            leave_in_f0(c, Float{points});
            return finish(2);
        }
        const Float base = Guest::from_int(points);
        g.write_float(status(estado_luchador::ataque_danio), base);
        if (!ask(6, fn::fighter_update_cosmo_002B43A0, 0x00296B58u, status(), g.mul(base, g.read_float(dato::cosmo_por_intentar_golpe)))) return false;
        cost(c, 2);
        return jump(0x00295A48u) && finish(2);
    }
    bool knockback() {
        const Float slowing = g.div(Guest::from_int(half(kFirst)), kHundred), stagger = Guest::from_int(half(kSecond));
        g.write_float(status(estado_luchador::ataque_velocidad_horizontal), real(kThird));
        const Float rise = real(kFourth);
        g.write_float(status(estado_luchador::ataque_frenado_horizontal), slowing);
        g.write_float(status(estado_luchador::ataque_velocidad_subida), rise);
        g.write_float(status(estado_luchador::ataque_duracion_tambaleo), stagger);
        leave_in_v1(c, word(kHundred.bits));
        leave_in_f0(c, stagger);
        return finish(22);
    }
    bool hit_stop() {
        const std::uint32_t active = half(kFirst);
        const Float scale = real(kThird), duration = real(kFourth);
        st16(status(estado_luchador::ataque_freno_activo), u16(active));
        g.write_float(status(estado_luchador::ataque_freno_escala), scale);
        g.write_float(status(estado_luchador::ataque_freno_duracion), duration);
        leave_in_f0(c, duration);
        return finish(8);
    }
    bool big_bang_on_hit() {
        st16(at(luchador::bba_al_impactar), u16(half(kFirst)));
        return finish(4);
    }

    bool guard_kind() {
        const std::uint32_t kind = half(kFirst);
        const bool second = kind == 1u;
        leave_in_v1(c, kind);
        st16(status(estado_luchador::ataque_tipo_bloqueo), second ? 2u : 1u);
        return finish(second ? 8 : 9);
    }
    // Con los golpes anulados no suma ni gasta. Lo que se gasta vale la mitad con el efecto de estado kHalfCosmoCost.
    bool cosmo() {
        cost(c, 4);
        if (hits_disabled(c) != 0u) return finish(2);
        std::uint32_t &amount = c.f[20];
        amount = real(kThird).bits;
        cost(c, 6);
        if (less(c, Float{amount}, kZero)) {
            if (!ask(3, fn::fighter_status_has_effect_002B3C50, 0x00295B94u, status(), kHalfCosmoCost)) return false;
            cost(c, 2);
            if (answer() != 0u) {
                amount = g.mul(Float{amount}, kHalfCost).bits;
                cost(c, 4);
            }
        }
        return ask(3, fn::fighter_update_cosmo_002B43A0, 0x00295BB8u, status(), Float{amount}) && finish(2);
    }
    bool attached_object() { return ask(3, fn::set_halfword_at_58_002B4CF0, 0x00295C04u, status(), half(kFirst)) && finish(2); }

    bool hit_spark() {
        write_shift(kHitShift);
        st16(status(estado_luchador::ataque_efecto), u16(half(kFirst)));
        g.copy128(frame + kHitShift, status(estado_luchador::ataque_vector), v0);
        leave_in_v1(c, u64(i64(i16(half(kSecond)))));
        leave_in_f0(c, g.read_float(frame + kHitShift + 4u));
        return finish(17);
    }
    bool ailment() { return ask(4, fn::fighter_status_set_attack_ailment_002B4CC0, 0x00295C1Cu, status(), half(kFirst), real(kThird)) && finish(2); }

    // ---- El golpe suelto ----

    // Cada comando avisa que cambio algo llamando a un metodo que hoy esta vacio (3BA400).
    bool thrown_changed(int cycles, std::uint32_t back) { return ask(cycles, fn::empty_stub_do_nothing_003BA400, back, at(luchador::parametros_guion)) && finish(2); }
    bool thrown_half(std::uint32_t address, std::uint32_t back) {
        st16(address, u16(half(kFirst)));
        return thrown_changed(4, back);
    }
    bool thrown_real(std::uint32_t address, std::uint32_t back) {
        g.write_float(address, real(kThird));
        return thrown_changed(4, back);
    }
    bool thrown_flag(std::uint32_t address, std::uint32_t back) {
        st8(address, half(kFirst) != 0u ? 1u : 0u);
        return thrown_changed(5, back);
    }
    bool thrown_knockback() {
        const Float slowing = g.div(Guest::from_int(half(kFirst)), kHundred);
        g.write_float(thrown(estado_luchador::ataque_velocidad_horizontal), real(kThird));
        g.write_float(thrown(estado_luchador::ataque_frenado_horizontal), slowing);
        g.write_float(thrown(estado_luchador::ataque_velocidad_subida), real(kFourth));
        g.write_float(thrown(estado_luchador::ataque_duracion_tambaleo), Guest::from_int(half(kSecond)));
        return thrown_changed(22, 0x00296924u);
    }
    bool thrown_spark() {
        write_shift(kThrownShift);
        st16(thrown(estado_luchador::ataque_efecto), u16(half(kFirst)));
        g.copy128(frame + kThrownShift, thrown(estado_luchador::ataque_vector), v0);
        return thrown_changed(17, 0x00296970u);
    }
    bool thrown_hit_stop() {
        st16(thrown(estado_luchador::ataque_freno_activo), u16(half(kFirst)));
        g.write_float(thrown(estado_luchador::ataque_freno_escala), real(kThird));
        g.write_float(thrown(estado_luchador::ataque_freno_duracion), real(kFourth));
        return thrown_changed(8, 0x002969C8u);
    }
    bool thrown_ailment() {
        st16(thrown(estado_luchador::ataque_estado_alterado), u16(half(kFirst)));
        g.write_float(thrown(estado_luchador::ataque_estado_duracion), real(kThird));
        return thrown_changed(6, 0x00296A00u);
    }

    // ---- Las partes que pegan ----

    bool part_hits() {
        const bool plain = equal(c, kZero, real(kFourth));
        const std::uint32_t mode = plain ? 1u : 2u;
        cost(c, (plain ? 8 : 7) + 7);
        const std::uint32_t frames = to_unsigned(real(kThird)) & 0xFFFFu;
        const std::uint32_t part = part_at(half(kFirst)), kind = half(kSecond);
        st16(part + kPartMode, u16(mode));
        st16(part + kPartMark, 0u);
        st16(part + kPartKind, u16(kind));
        st16(part + kPartFrames, u16(frames));
        if (!ask(14, fn::call_member_method48_001F9FC0, 0x00295CC8u, at(luchador::modelo), kind, frames, mode)) return false;
        const std::uint32_t same_part = half(kFirst);
        cost(c, 4);
        if (same_part >= kBodyParts) {
            st8(part_at(same_part) + kPartActive, 1u);
            cost(c, 9);
            if (!jump(0x00295CD8u)) return false;
        }
        const std::uint32_t same_kind = half(kSecond);
        leave_in_v1(c, same_kind);
        cost(c, 4);
        if (same_kind == kUnblockableHit) {
            st16(status(estado_luchador::ataque_tipo_bloqueo), kPassesGuard);
            cost(c, 2);
        }
        return finish(2);
    }
    // Si el cuadro vale por mas de dos, la parte sigue pegando hasta completarlos (la apaga FighterUpdate::step_parts); si no, deja de pegar ya.
    bool part_stops() {
        std::uint32_t &step = c.f[20];
        step = ld32(at(luchador::dt));
        cost(c, 4);
        if (!slow_step(c, depth, u32(fighter), {0x00295D08u, 0x00296B90u, 0x00295D1Cu, 0x00295D28u})) return false;
        leave_in_f0(c, kTwoFrames);
        cost(c, 6);
        if (less_or_equal(c, Float{step}, kTwoFrames)) {
            const std::uint32_t number_of_part = half(kFirst), part = part_at(number_of_part);
            st16(part + kPartMode, 0u);
            st16(part + kPartMark, 0u);
            leave_in_v1(c, word(part));
            cost(c, 11);
            if (number_of_part >= kBodyParts) {
                st8(part + kPartActive, 0u);
                cost(c, 1);
            }
        } else {
            step = ld32(at(luchador::dt));
            cost(c, 4);
            if (!slow_step(c, depth, u32(fighter), {0x00296BB8u, 0x00296C4Cu, 0x00296BCCu, 0x00296BD8u})) return false;
            cost(c, 6);
            const std::uint32_t frames = to_unsigned(Float{step}) & 0xFFu;
            leave_in_v1(c, frames);
            st8(at(luchador::temporizador_ranuras) + half(kFirst), u8(frames));
            cost(c, 4);
            if (!jump(0x00295D84u)) return false;
        }
        st8(at(luchador::aviso_para_ia), 1u);
        return finish(4);
    }
    bool switch_part(bool on) {
        const std::uint32_t part = half(kFirst);
        st8(part_at(part) + kPartActive, on ? 1u : 0u);
        leave_in_v1(c, part * 7u);  // una cuenta a medio hacer del original
        return finish(on ? 11 : 10);
    }
    bool part_only_touches() {
        const std::uint32_t part = half(kFirst);
        st8(part_at(part) + kPartOnlyTouch, half(kSecond) != 0u ? 1u : 0u);
        leave_in_v1(c, part * 7u);
        return finish(13);
    }
    bool part_size() { return ask(4, fn::effect_entry_setup_with_scaled_offset_0028D730, 0x00295E2Cu, at(luchador::modelo), half(kFirst), real(kThird)) && finish(2); }
    bool part_place() {
        write_shift(kPartShift);
        return ask(15, fn::object_adjust_vec3_for_kind_0028D570, 0x00295E70u, at(luchador::modelo), half(kFirst), frame + kPartShift) && finish(2);
    }

    // ---- Camara y sonido ----

    bool closeup_slowdown() {
        const Float duration = real(kThird), scale = real(kFourth);
        g.write_float(at(luchador::primer_plano_dur_escala), duration);
        g.write_float(at(luchador::primer_plano_escala_tiempo), scale);
        leave_in_f0(c, scale);
        return finish(6);
    }
    bool closeup() {
        const std::uint32_t shot = half(kFirst);
        cost(c, 4);
        if (shot >= kFirstNoCloseup) return drop_closeup();
        const std::uint32_t frames = half(kSecond);
        const Float first = real(kThird);
        st16(at(luchador::primer_plano_id), u16(shot));
        const Float second = real(kFourth);
        st16(at(luchador::primer_plano_duracion), u16(frames));
        st8(at(luchador::primer_plano_pedido), 1u);
        g.write_float(at(luchador::primer_plano_parametro_f12), first);
        g.write_float(at(luchador::primer_plano_parametro_f13), second);
        leave_in_v1(c, frames);
        leave_in_f0(c, second);
        return finish(11);
    }
    // Todo como de fabrica, y la camara vuelve a seguir la pelea.
    bool drop_closeup() {
        st16(at(luchador::primer_plano_id), kNone16);
        st16(at(luchador::primer_plano_duracion), 0u);
        st8(at(luchador::primer_plano_pedido), 1u);
        st32(at(luchador::primer_plano_parametro_f12), 0u);
        st32(at(luchador::primer_plano_parametro_f13), 0u);
        st32(at(luchador::primer_plano_dur_escala), ld32(dato::primer_plano_freno_duracion_de_fabrica));
        st32(at(luchador::primer_plano_escala_tiempo), ld32(dato::primer_plano_freno_escala_de_fabrica));
        st8(at(luchador::primer_plano_corte_final), 1u);
        g.write_float(at(luchador::primer_plano_parametro_f16), kCloseupF16);
        for (const std::uint32_t field : {luchador::primer_plano_giro_b, luchador::primer_plano_vel_distancia, luchador::primer_plano_vel_altura}) st32(at(field), 0u);
        if (!ask(24, fn::fight_camera_return_to_follow_00288BA0, 0x00296CC4u, current_combat(c) + combate::camara_pelea, fighter)) return false;
        cost(c, 2);
        return jump(0x00295EACu) && finish(2);
    }
    bool closeup_value(std::uint32_t field) {
        const Float value = real(kThird);
        g.write_float(at(field), value);
        leave_in_f0(c, value);
        return finish(4);
    }
    // Camara lenta o rapida. Con el primer numero en 0, solo del luchador.
    bool time_scale() {
        const Float scale = real(kThird), duration = real(kFourth);
        cost(c, 4);
        if (half(kFirst) == 0u) return ask(3, fn::time_scale_start_0013EF70, 0x00296A58u, fighter, duration, scale) && finish(4);
        return ask(5, fn::time_scale_start_0013EF70, 0x00296A74u, current_combat(c) + combate::control_escala_tiempo, duration, scale) && finish(3);
    }
    bool opacity() {
        const std::uint32_t method = ld32(ld32(at(luchador::tabla_virtual_base_2)) + kOpacityMethod);
        return ask(5, method, 0x00296A94u, at(luchador::modelo), u32(command) + kThird) && finish(2);
    }
    bool camera_shake() {
        return ask(5, fn::fight_camera_shake_00288D30, 0x00296574u, current_combat(c) + combate::camara_pelea, real(kThird), real(kFourth)) && finish(2);
    }
    bool sound() { return ask(3, fn::fighter_play_common_sound_002A74B0, 0x00295F24u, fighter, half(kFirst), 0u) && finish(2); }

    bool fighter_sound() { return ask(3, fn::fighter_play_own_sound_002A71D0, 0x00295F38u, fighter, half(kFirst), 0u) && finish(2); }
    bool voice() { return ask(2, fn::fighter_play_voice_002A7080, 0x00295F48u, fighter, half(kFirst)) && finish(2); }
    bool random_voice() {
        const auto signed16 = [](std::uint32_t value) { return u64(i64(i16(value))); };
        cost(c, 14);
        const std::uint64_t third = signed16(to_unsigned(real(kThird))), fourth = signed16(to_unsigned(real(kFourth)));
        return ask(6, fn::fighter_play_random_voice_002A6CA0, 0x00295FF8u, fighter, signed16(half(kFirst)), signed16(half(kSecond)), third, fourth) && finish(2);
    }

    // ---- Efectos ----

    // El efecto queda anotado en el modelo del luchador, que lo borra cuando corresponde.
    bool keep_effect(std::uint32_t back, std::uint64_t made, std::uint64_t effect) { return ask(4, fn::call_member_method52_001F9F90, back, at(luchador::modelo), made, effect); }
    bool place_effect(int cycles, std::uint32_t back, std::uint64_t made, std::uint32_t matrix) {
        return ask(cycles, ld32(ld32(u32(made) + kEffectTable) + kPlaceMethod), back, made, frame + matrix);
    }
    // Una matriz sin giro, corrida lo que dice el comando. `at_*`: los puntos de retorno del original.
    bool shift_matrix(int cycles, std::uint32_t turn, std::uint32_t shift, std::uint32_t matrix, std::uint32_t at_identity, std::uint32_t at_shift, std::uint32_t at_copy) {
        return ask(cycles, fn::mat4_set_identity_cached_00137DB0, at_identity, frame + turn) && ask(3, fn::set_vec4_48_return_object_00160E00, at_shift, frame + turn, frame + shift) &&
               ask(3, fn::mat4_copy_00137CA0, at_copy, frame + matrix, answer());
    }

    bool effect_at_fighter() {
        std::uint64_t &effect = c.r[s2].d[0], &made = c.r[s1].d[0];
        write_shift(kFighterShift);
        if (!ask(13, fn::lookup_effect_index_by_id_00290440, 0x0029637Cu, half(kFirst))) return false;
        effect = answer() & 0xFFFFu;
        const std::uint64_t place = fighter == 0u ? fighter : word(at(luchador::matriz_mundo));
        cost(c, fighter == 0u ? 4 : 5);
        if (effect < kSharedEffects) {
            if (!ask(8, fn::effect_create_on_node_0028FCF0, 0x002963B0u, ld32(current_combat(c) + combate::gestor_efectos), place, frame + kFighterShift, effect, 0u)) return false;
            cost(c, 2);
            if (answer() == 0u) return finish(3);
            return keep_effect(0x002963C8u, answer(), effect) && finish(4);
        }
        if (!ask(8, fn::fighter_query_child_3328_method128_001F69C0, 0x002963F4u, at(luchador::modelo), effect, place, ld32(current_combat(c) + kView120), 0u)) return false;
        made = answer();
        cost(c, 3);
        if (made == 0u) return finish(3);
        return shift_matrix(2, kFighterTurn, kFighterShift, kFighterMatrix, 0x00296408u, 0x00296414u, 0x00296420u) && place_effect(5, 0x00296434u, made, kFighterMatrix) &&
               keep_effect(0x00296444u, made, effect) && finish(3);
    }
    bool effect_at_body() {
        std::uint64_t &effect = c.r[s1].d[0], &follows = c.r[s4].d[0];
        if (!ask(2, fn::lookup_effect_index_by_id_00290440, 0x00296458u, half(kFirst))) return false;
        effect = answer() & 0xFFFFu;
        follows = effect == kFollowingEffect ? 1u : 0u;
        cost(c, 8);
        return effect < kSharedEffects ? shared_effect_at_body() : own_effect_at_body();
    }
    bool shared_effect_at_body() {
        std::uint64_t &effect = c.r[s1].d[0], &node = c.r[s2].d[0], &made = c.r[s2].d[0], &follows = c.r[s4].d[0];
        const std::uint32_t matrix = frame + kSharedMatrix, place = matrix + 48u;
        node = word(ld32(at(luchador::puntero_nodo)));
        if (!ask(3, fn::mat4_set_identity_00322CE0, 0x00296CD8u, matrix)) return false;
        // Gira como el cuerpo, pero el desplazamiento se suma derecho, sin girarlo con el.
        for (const std::uint32_t row : {0u, 16u, 32u}) g.copy128(u32(node) + row, matrix + row, v1);
        write_shift(kShift);
        g.copy128(frame + kShift, place, v1);
        g.copy128(ld32(at(luchador::puntero_nodo)) + 48u, frame + kNodePlace, v1);
        for (const std::uint32_t axis : {0u, 4u, 8u}) g.write_float(place + axis, g.add(g.read_float(place + axis), g.read_float(frame + kNodePlace + axis)));
        if (!ask(follows != 0u ? 48 : 47, fn::fighter_spawn_effect_at_matrix_002A1750, 0x00296D9Cu, fighter, matrix, effect, follows != 0u ? fighter : 0u)) return false;
        made = answer();
        cost(c, 3);
        if (made != 0u) {
            if (!place_effect(5, 0x00296DBCu, made, kSharedMatrix) || !keep_effect(0x00296DCCu, made, effect)) return false;
            cost(c, 2);
        }
        return jump(0x00296558u) && finish(2);
    }
    bool own_effect_at_body() {
        std::uint64_t &effect = c.r[s1].d[0], &made = c.r[s2].d[0], &node = c.r[s4].d[0];
        if (!ask(7, fn::fighter_query_child_3328_method128_001F69C0, 0x0029649Cu, at(luchador::modelo), effect, 0u, ld32(current_combat(c) + kView120), 0u)) return false;
        made = answer();
        cost(c, 3);
        if (made == 0u) return finish(2);
        node = word(ld32(at(luchador::puntero_nodo)));
        write_shift(kBodyShift);
        if (!shift_matrix(14, kBodyTurn, kBodyShift, kBodyShiftMatrix, 0x002964E0u, 0x002964ECu, 0x002964F8u) ||
            !ask(4, fn::mat4_multiply_00322740, 0x00296508u, frame + kBodyMatrix, frame + kBodyShiftMatrix, node) || !ask(2, fn::mat4_set_identity_00322CE0, 0x00296510u, frame + kBodyFinal))
            return false;
        for (const std::uint32_t row : {0u, 16u, 32u, 48u}) g.copy128(frame + kBodyMatrix + row, frame + kBodyFinal + row, v1);
        return place_effect(14, 0x00296548u, made, kBodyFinal) && keep_effect(0x00296558u, made, effect) && finish(2);
    }
    // De los comandos 24 a 46 y 60 a 82, en que punto del cuerpo va el efecto (los puntos los trae el modelo). Los de 37, 38, 73 y 74 son de botones.
    static bool is_effect_at_point(std::uint32_t number, std::uint32_t first) { return number >= first && number <= first + 22u && number != first + 13u && number != first + 14u; }
    bool effect_at_point(std::uint32_t first, std::uint32_t create, std::uint32_t first_return) {
        static constexpr std::uint8_t kPoints[] = {0, 1, 2, 3, 4, 5, 6, 7, 7, 8, 9, 10, 10, 11, 12, 13, 14, 15, 16, 17, 18};
        constexpr std::uint32_t kBetweenReturns = 20u;
        const std::uint32_t index = number - first - (number > first + 14u ? 2u : 0u);
        return ask(3, create, first_return + index * kBetweenReturns, fighter, command, kPoints[index]) && finish(2);
    }

    // ---- Que hace cada comando ----

    bool run() {
        switch (number) {
        case kPlayMotion: return play_motion();
        case kBackToIdle: return back_to_idle();
        case kNothing: return finish(2);
        case kJumpIfHit: return jump_if(true, 0x002966F4u);
        case kJumpIfMissed: return jump_if(false, 0x00296748u);
        case kWatchRival: return set_flag(at(kByte16984), 4);
        case kWindowToJump: return open_window(true);
        case kWindowToStay: return open_window(false);
        case kChainMark: return set_flag(at(kByte16954));
        case kPushPriority: return push_priority();
        case kFeet: return feet();
        case kFaceRival: return face_rival();
        case kVariant: st16(at(luchador::variante), u16(half(kFirst))); return finish(4);

        case kInput: return input();
        case kInputAndCount: return input_and_count();

        case kDamage: return damage();
        case kKnockback: return knockback();
        case kHitStop: return hit_stop();
        case kBigBangOnHit: return big_bang_on_hit();
        case kGuardKind: return guard_kind();
        case kCosmo: return cosmo();
        case kAttachedObject: return attached_object();
        case kHitSpark: return hit_spark();
        case kHitSound: st16(status(estado_luchador::ataque_sonido), u16(half(kFirst))); return finish(4);
        case kHitFighterSound: st16(status(estado_luchador::ataque_sonido_banco2), u16(half(kFirst))); return finish(4);
        case kAilment: return ailment();
        case kGrabbable: return set_flag(at(luchador::ataque_agarrable));
        case kKeepsFall: return set_flag(status(estado_luchador::ataque_conserva_caida));

        case kThrownMode: return thrown_half(at(luchador::parametros_guion) + kMode, 0x0029682Cu);
        case kThrownKind: return thrown_half(at(luchador::parametros_guion) + kKind, 0x00296844u);
        case kThrownFrames: return thrown_half(at(luchador::parametros_guion) + kFrames, 0x0029685Cu);
        case kThrownSize: return thrown_real(at(luchador::parametros_guion) + kSize, 0x00296874u);
        case kThrownDamage: return thrown_real(thrown(estado_luchador::ataque_danio), 0x0029688Cu);
        case kThrownKnockback: return thrown_knockback();
        case kThrownSpark: return thrown_spark();
        case kThrownSound: return thrown_half(thrown(estado_luchador::ataque_sonido), 0x00296988u);
        case kThrownFighterSound: return thrown_half(thrown(estado_luchador::ataque_sonido_banco2), 0x002969A0u);
        case kThrownHitStop: return thrown_hit_stop();
        case kThrownAttachedObject: return thrown_half(thrown(estado_luchador::ataque_id_objeto_adjunto), 0x002969E0u);
        case kThrownAilment: return thrown_ailment();
        case kThrownGuardKind: return thrown_half(thrown(estado_luchador::ataque_tipo_bloqueo), 0x00296A18u);
        case kThrownChip: return thrown_flag(thrown(estado_luchador::ataque_quita_vida_en_guardia), 0x00296A34u);
        case kThrownKeepsFall: return thrown_flag(thrown(estado_luchador::ataque_conserva_caida), 0x00296AC4u);

        case kPartHits: return part_hits();
        case kPartStops: return part_stops();
        case kPartOn: return switch_part(true);
        case kPartOff: return switch_part(false);
        case kPartSize: return part_size();
        case kPartPlace: return part_place();
        case kPartOnlyTouches: return part_only_touches();

        case kCloseup: return closeup();
        case kCloseupSlowdown: return closeup_slowdown();
        case kCloseupLastCut: return set_flag(at(luchador::primer_plano_corte_final));
        case kCloseupF16Value: return closeup_value(luchador::primer_plano_parametro_f16);
        case kCloseupTurn: return closeup_value(luchador::primer_plano_giro_b);
        case kCloseupDistanceSpeed: return closeup_value(luchador::primer_plano_vel_distancia);
        case kCloseupHeightSpeed: return closeup_value(luchador::primer_plano_vel_altura);
        case kCameraShake: return camera_shake();
        case kTimeScale: return time_scale();
        case kOpacity: return opacity();
        case kSound: return sound();
        case kFighterSound: return fighter_sound();
        case kVoice: return voice();
        case kRandomVoice: return random_voice();

        case kEffectAtFighter: return effect_at_fighter();
        case kEffectAtBody: return effect_at_body();
        default: break;
        }
        if (number >= kFirstUnused && number <= kLastUnused) return finish(2);
        if (is_effect_at_point(number, kFirstEffectAtPoint)) return effect_at_point(kFirstEffectAtPoint, fn::fighter_spawn_effect_at_point_002A1320, 0x0029600Cu);
        if (is_effect_at_point(number, kFirstEffectLeftAtPoint)) return effect_at_point(kFirstEffectLeftAtPoint, fn::fighter_spawn_effect_left_at_point_002A1130, 0x002961B0u);
        return attack_on_input();  // el 0, el 1, el 12, el 37, el 38, el 73, el 74 y cualquier numero que no sea un comando
    }
    bool close() {
        c.f[20] = ld32(frame);
        return kFrame.close(c);
    }
};

// fighter_run_script_command_00295710(a0 = luchador, a1 y a3 = los usa el control para mirar los botones, a2 = comando): hace lo que dice un comando del guion de un
// movimiento: que animacion sigue, con que botones se ataca, cuanto danio hace, que parte pega y desde cuando, y que efectos, sonidos y camaras lleva. Devuelve 1 si se cumplio.
// MOD-HOOK: que hace cada comando: ScriptCommand::run. Un comando propio va ahi, con un numero desde 119 (hoy hacen lo mismo que el 0).
// MOD-HOOK: el danio que trae cada golpe del guion: damage. dato::cosmo_por_intentar_golpe es el cosmo que da atacar aunque no conecte (hoy 0).
// MOD-HOOK: empuje, tambaleo y freno del golpe: knockback y hit_stop. Que un golpe pase la guardia: part_hits (kUnblockableHit).
// MOD-HOOK: cuanto alcanza cada parte que pega: part_size (escala) y part_place (desplazamiento).
// MOD-HOOK: en que situaciones se puede atacar: attack_on_input e input_and_count (las listas de estado_accion).
// MOD-HOOK: destello, sonidos y estado alterado de un golpe: hit_spark, kHitSound, kHitFighterSound y ailment.
// MOD-HOOK: el golpe de lo que se lanza (danio, empuje, tamanio, guardia): los comandos kThrown*, que llenan luchador::parametros_guion.
// MOD-HOOK: que un ataque siga distinto si conecto o no: jump_if (kJumpIfHit y kJumpIfMissed).
// MOD-HOOK: camara lenta de un ataque: time_scale. Opacidad del luchador: opacity.
// MOD-HOOK: primeros planos y temblores de los ataques: closeup, closeup_slowdown, closeup_value y camera_shake.
// MOD-HOOK: ventanas de botones dentro de un ataque: open_window. Que con cosmo se acierten solas: dato::umbral_nivel_cosmo y kCosmoWindow.
// MOD-HOOK: cuanto cosmo cuesta o da un ataque: cosmo (y el efecto que lo abarata, kHalfCosmoCost).
// MOD-HOOK: que un movimiento atraviese al rival o no ceda: push_priority.
// MOD-HOOK: voces y sonidos de los ataques: voice, random_voice, fighter_sound y sound.
// MOD-HOOK: que efecto sale y donde: effect_at_fighter, effect_at_body y effect_at_point (kPoints: un punto del cuerpo por comando).
bool fighter_run_script_command_00295710(Cpu &c, std::uint32_t depth) {
    const std::uint32_t number = ld16(argument(c, 2) + ScriptCommand::kNumber);
    const std::uint64_t self = c.r[a0].d[0], source = c.r[a1].d[0], command = c.r[a2].d[0], reader = c.r[a3].d[0];
    ScriptCommand script{c, depth, ScriptCommand::kFrame.open(c), number};
    st32(script.frame, c.f[20]);
    script.fighter = self;
    script.accepted = 0u;
    script.reader = reader;
    script.command = command;
    script.source = source;
    cost(c, 17);
    if (number < ScriptCommand::kCommands) {
        leave_in_v1(c, ScriptCommand::kJumpTable);
        cost(c, 7);
    }
    return !script.run() || script.close();
}

}  // namespace clean
