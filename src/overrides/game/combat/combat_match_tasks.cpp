// combat: la partida, que es la duenia del combate: armarla y crear el combate, la presentacion, encenderlo y apagarlo, la pausa, la pantalla de continuar, a donde sigue cuando hay un resultado, y destruirlos a los dos, en C++ comun
// (etapa 4). Lo incluye overrides.cpp.
//
// Los estados de la partida (paso_partida, 0 a 14) los reparte match_update_00279C50, en combat_round_clean.cpp; las rondas y el K.O. estan en combat_round_tasks.cpp.
// Como leer estas funciones: el comienzo de fighter_damage_tasks.cpp.
// Comprobacion: python tools/re/etapa4_check.py 2761E0 276230 277D20 276D50 2768F0 222960 276500 278E90 279A20 27A540 27A770 27A8A0 27AEB0 27AFE0 27B330

namespace {

// Pasa la partida a otro estado, desde su primer paso.
void enter_match_state(Guest &g, std::uint32_t match, std::uint32_t state) {
    g.write16(match + partida::estado, state);
    g.write16(match + partida::paso, subpaso_partida::inicia_estado);
    g.write8(match + partida::marca_salida_a_estado_7, 0u);
}

// El reloj de la pelea: 1 es la velocidad normal y 0, detenido. Borra cualquier camara lenta pedida.
void set_match_clock(Guest &g, Float scale) {
    constexpr std::uint32_t kScale = 20u, kScaleApplied = 32u, kScaleAsked = 36u, kScaleLength = 40u;  // de dato::nodo_tiempo_combate, como los de un luchador
    g.write_float(dato::nodo_tiempo_combate + kScale, scale);
    g.write32(dato::nodo_tiempo_combate + kScaleLength, 0u);
    g.write32(dato::nodo_tiempo_combate + kScaleAsked, 0u);
    g.write8(dato::nodo_tiempo_combate + kScaleApplied, 0u);
}
// Lo mismo, solo para el combate.
void set_combat_clock(Guest &g, std::uint32_t combat, Float scale) {
    g.write32(combat + combate::duracion_escala_tiempo, 0u);
    g.write32(combat + combate::escala_tiempo_pedida, 0u);
    g.write8(combat + combate::escala_tiempo_aplicada, 0u);
    g.write_float(combat + combate::escala_tiempo, scale);
}

// ---- Encender y apagar ----

// Le pasa el pedido a su combate. Antes pregunta si hay una escena en curso, y no usa la respuesta. Sin combate falla: el original solo mira que haya uno antes de preguntar.
template <std::uint32_t Method, std::uint32_t BackAsked, std::uint32_t BackDone>
Task tell_match_combat(Guest &g) {
    const std::uint32_t match = u32(g.arg(0)), combat = g.read32(match + partida::combate);
    g.cycles(7);
    if (combat != 0u) {
        g.cycles(2);
        co_await g.invoke(fn::combat_attacker_and_victim_scenes_are_null_00281DC0, BackAsked, combat);
    }
    const std::uint32_t asked = g.read32(match + partida::combate);
    g.cycles(5);
    const std::uint64_t result = co_await g.invoke(g.read32(g.read32(asked + combate::tabla_virtual_base_3) + Method), BackDone, asked);
    g.cycles(4);
    co_return result;
}
// match_turn_combat_on_002761E0(a0 = partida): enciende todo lo del combate (combat_turn_parts_on_00281CB0). Es un metodo de su tabla virtual (dato::tv_partida_en_56).
constexpr auto match_turn_combat_on_002761E0 = tell_match_combat<104u, 0x00276204u, 0x00276218u>;
// match_turn_combat_off_00276230(a0 = partida): lo apaga (combat_turn_parts_off_00281BD0).
constexpr auto match_turn_combat_off_00276230 = tell_match_combat<108u, 0x00276254u, 0x00276268u>;

// ---- Los participantes ----

// Uno de los 32 participantes que la partida lleva seguidos en partida::participantes, ademas de lo que ya nombra configuracion_partida.
struct Participant {
    static constexpr std::uint32_t kPlaces = 32u, kBytes = 448u, kNobody = 255u;
    static constexpr std::uint32_t kGivenControl = 4u, kPad = 10u;                              // puntero y std::uint16_t
    static constexpr std::uint32_t kStatus = 16u;                                               // un estado_luchador, hasta el registro de la pelea
    static constexpr std::uint32_t kLevel = 404u, kDamageDealt = 420u, kDamageTaken = 424u;     // std::uint16_t y dos decimales
    static constexpr std::uint32_t kStartEffects = 428u, kStartEffectCount = 6u;                // seis std::uint8_t: los efectos de estado con los que empieza
    static constexpr std::uint32_t kUnknown400 = 400u, kUnknown402 = 402u, kUnknown416 = 416u;  // no se sabe que son
    static std::uint32_t at(std::uint32_t settings, std::uint32_t place) { return settings + kBytes * place; }
};
// Lo que la partida guarda sin nombre en `partida`.
struct MatchParts {
    static constexpr std::uint32_t kFighters = 160u, kControls = 288u;                      // de cada lugar: el luchador y la tarea que lo maneja
    static constexpr std::uint32_t kStartScript = 132u;                                     // el guion que recibe el combate
    static constexpr std::uint32_t kCombatBuilt = 433u, kLongScript = 436u;                 // std::uint8_t: si el combate ya se armo, y si va el guion largo (CombatBuild)
    static constexpr std::uint32_t kTable = 56u, kDestroy = 44u;                            // de cualquier tarea, y el metodo que la destruye
};

// Un metodo de un objeto, por la tabla virtual que lleva en `table`.
std::uint32_t method_of(Guest &g, std::uint32_t object, std::uint32_t table, std::uint32_t slot) { return g.read32(g.read32(object + table) + slot); }

// Nada anotado de una ronda: como termino, con cuanta vida quedo y cuantas veces resucito cada uno. De lo que hay entre +72 y +110 no se sabe que es.
void forget_last_round(Guest &g, std::uint32_t match) {
    constexpr std::uint32_t kFirstHalf = 72u, kHalves = 8u, kMinusOne = 88u;
    g.write32(match + partida::tipo_fin, fin_ronda::sin_decidir);
    for (const std::uint32_t life : {partida::vida_final_1, partida::vida_final_2}) g.write32(match + life, 0u);
    for (const std::uint32_t times : {partida::veces_resucitado_1, partida::veces_resucitado_2}) g.write16(match + times, 0u);
    for (std::uint32_t i = 0u; i < kHalves; ++i) g.write16(match + kFirstHalf + 2u * i, 0u);
    g.write16(match + kMinusOne, 0xFFFFu);
    for (const std::uint32_t word : {92u, 96u, 100u, 104u}) g.write32(match + word, 0u);
    for (const std::uint32_t byte : {108u, 109u, 110u}) g.write8(match + byte, 0u);
}

// participant_copy_0027AFE0(a0 = destino, a1 = origen): copia un participante entero: quien es, quien lo maneja, su equipo, su estado (clean::StatusCopy) y con cuanta vida, efectos y factores
// de danio empieza. Devuelve a0.
// MOD-HOOK: un dato nuevo de un participante que tenga que llegar a la partida se copia aca.
Task participant_copy_0027AFE0(Guest &g) {
    const std::uint64_t to_argument = g.arg(0);
    const std::uint32_t to = u32(to_argument), from = u32(g.arg(1));
    const clean::StatusCopy status{g, to + Participant::kStatus, from + Participant::kStatus};
    const auto copy16 = [&](std::initializer_list<std::uint32_t> fields) { for (const std::uint32_t at : fields) g.write16(to + at, g.read16(from + at)); };
    const auto copy32 = [&](std::initializer_list<std::uint32_t> fields) { for (const std::uint32_t at : fields) g.write32(to + at, g.read32(from + at)); };

    copy16({configuracion_partida::personaje, configuracion_partida::clase_control, configuracion_partida::equipo, Participant::kPad});
    copy32({Participant::kGivenControl});
    g.cycles(19);
    co_await g.invoke(fn::copy_status_gauge_fields_between_structs_0027B290, 0x0027B02Cu, status.to, status.from);

    status.life_and_gauges();
    for (std::uint32_t effect = 0u;;) {
        status.effect(effect);
        if (++effect == clean::StatusCopy::kEffects) break;
        co_await g.loop(0x0027B0A8u);
    }
    status.factors_and_times();
    co_await g.invoke(fn::copy_mixed_field_struct_members_0027B1C0, 0x0027B134u, status.to + estado_luchador::registro_combate, status.from + estado_luchador::registro_combate);

    copy16({Participant::kUnknown400, Participant::kUnknown402, Participant::kLevel});
    copy32({configuracion_partida::vida_inicial, configuracion_partida::vida_maxima, Participant::kUnknown416, Participant::kDamageDealt, Participant::kDamageTaken});
    clean::leave_in_f0(*g.c, g.read_float(from + Participant::kDamageTaken));
    for (std::uint32_t effect = 0u; effect < Participant::kStartEffectCount; ++effect) {
        const std::uint32_t starts = g.read8(from + Participant::kStartEffects + effect);
        g.write8(to + Participant::kStartEffects + effect, starts);
        clean::leave_in_v1(*g.c, starts);
    }
    g.cycles(34);
    co_return to_argument;
}

// ---- Armar la partida ----

// match_construct_0027B330(a0 = partida): vacia: sin combate, sin escenario y con los 32 lugares libres. Lo que se va a jugar lo trae match_copy_settings_0027AEB0. Devuelve a0.
// MOD-HOOK: con cuanta vida y que factores de danio queda un lugar que nadie toca: kFullLife y clean::kOne.
Task match_construct_0027B330(Guest &g) {
    constexpr std::uint32_t kPriority = 1536u, kNoKind = 0xFFFFFFFFu, kNoStage = 0xFFFFu;
    constexpr std::uint32_t kConstructPlace = fn::participant_construct_00222450;
    constexpr Float kFullLife{f32(100.0f)};
    const std::uint64_t self = g.arg(0);
    const std::uint32_t match = u32(self), settings = match + partida::participantes;
    g.cycles(8);
    co_await g.invoke(fn::task_construct_00136ED0, 0x0027B350u, self, kPriority);
    clean::set_task_tables(g, self, dato::tv_partida_en_56);
    for (const std::uint32_t flag : {partida::hubo_continuar, partida::tiempo_agotado, partida::va_a_continuar}) g.write8(match + flag, 0u);
    forget_last_round(g, match);
    g.write32(match + partida::tipo_partida, kNoKind);
    for (std::uint32_t part = MatchParts::kStartScript; part <= partida::continuar; part += 4u) g.write32(match + part, 0u);
    g.cycles(54);
    co_await g.invoke(fn::construct_array_001020B0, 0x0027B428u, settings, kConstructPlace, fn::participant_destroy_002223E0, Participant::kBytes, Participant::kPlaces);

    g.cycles(1);
    for (std::uint32_t place = 0u;;) {
        const std::uint32_t one = Participant::at(settings, place);
        g.write16(one + configuracion_partida::personaje, Participant::kNobody);
        g.write32(one + Participant::kGivenControl, 0u);
        for (const std::uint32_t half : {configuracion_partida::clase_control, configuracion_partida::equipo, Participant::kPad, Participant::kUnknown400, Participant::kUnknown402, Participant::kLevel})
            g.write16(one + half, 0u);
        for (const std::uint32_t life : {configuracion_partida::vida_inicial, configuracion_partida::vida_maxima}) g.write_float(one + life, kFullLife);
        g.write32(one + Participant::kUnknown416, 0u);
        for (const std::uint32_t factor : {Participant::kDamageDealt, Participant::kDamageTaken}) g.write_float(one + factor, clean::kOne);
        for (std::uint32_t effect = 0u; effect < Participant::kStartEffectCount; ++effect) g.write8(one + Participant::kStartEffects + effect, 0u);
        g.cycles(29);
        co_await g.invoke(fn::fighter_status_initialize_gauges_002B49A0, 0x0027B4A0u, one + Participant::kStatus);
        g.cycles(5);
        if (++place == Participant::kPlaces) break;
        co_await g.loop(0x0027B42Cu);
    }
    clean::leave_in_v1(*g.c, kNoStage);
    g.write16(match + partida::escenario, kNoStage);
    g.write16(match + partida::tiempo, 0u);
    for (const std::uint32_t part : {partida::recorrido, partida::dibujo_demostracion_1, partida::dibujo_demostracion_2}) g.write32(match + part, 0u);
    g.cycles(13);
    co_return self;
}

// match_copy_settings_0027AEB0(a0 = partida, a1 = configuracion_partida, a2 = el guion que recibe el combate, o 0): lo que se va a jugar: los 32 participantes, el escenario y el tiempo. El
// resto vuelve al principio: un duelo que admite pausa, sin nada anotado y sin pantalla de continuar; quien la llama cambia despues lo que su modo hace distinto.
// MOD-HOOK: con que empieza cualquier partida, sea del modo que sea.
Task match_copy_settings_0027AEB0(Guest &g) {
    constexpr std::uint32_t kNobodyPaused = 0xFFFFu, kUnknown434 = 434u;
    const std::uint32_t match = u32(g.arg(0)), settings = u32(g.arg(1)), script = u32(g.arg(2));
    g.cycles(12);
    for (std::uint32_t place = 0u;;) {
        g.cycles(3);
        co_await g.invoke(fn::participant_copy_0027AFE0, 0x0027AEECu, Participant::at(match + partida::participantes, place), Participant::at(settings, place));
        g.cycles(5);
        if (++place == Participant::kPlaces) break;
        co_await g.loop(0x0027AEE0u);
    }
    g.write16(match + partida::escenario, g.read16(settings + configuracion_partida::escenario));
    g.write16(match + partida::tiempo, g.read16(settings + configuracion_partida::tiempo));
    g.write32(match + MatchParts::kStartScript, script);
    g.write32(match + partida::etapa_inicio, 0u);
    g.write32(match + partida::tipo_partida, tipo_partida::duelo);
    for (const std::uint32_t on : {partida::revisa_boton_pausa, partida::admite_pausa}) g.write8(match + on, 1u);
    g.write16(match + partida::mando_pausa, kNobodyPaused);
    for (const std::uint32_t off : {partida::pedido_estado_13, partida::congela_al_salir, 428u, 429u, 430u, partida::permite_continuar, partida::pasa_a_estado_14, kUnknown434, MatchParts::kLongScript,
                                    partida::hubo_continuar, partida::tiempo_agotado})
        g.write8(match + off, 0u);
    forget_last_round(g, match);
    g.cycles(45);
    co_await g.invoke(fn::combat_init_pad_button_bit_maps_002AC4B0, 0x0027AFB4u);
    g.cycles(8);
    co_return g.c->r[v0].d[0];
}

// match_state_00_create_battle_00279A20(a0 = partida): el estado 0 de la partida (paso_partida::crea_combate), en un solo cuadro: anota el primer personaje de cada equipo que puede tener charla
// (partida::id_charla_1 y _2), crea el combate con sus texturas, sus camaras y sus sonidos, y sigue con la carga.
// MOD-HOOK: que personajes pueden tener charla previa: los de menos de kTalkers.
Task match_state_00_create_battle_00279A20(Guest &g) {
    constexpr std::uint32_t kTalkers = 29u, kNoTalker = 255u;                  // los de mas arriba son versiones y rivales sin charla
    constexpr std::uint32_t kPlacesPerTurn = 8u;                              // el original vacia los lugares de a ocho
    constexpr std::uint32_t kCombatBytes = 2272u, kTexturePair = 1152u, kStage = 2242u;  // del combate; kStage: std::uint16_t, el escenario
    const std::uint32_t match = u32(g.arg(0));
    const auto combat = [&] { return g.read32(match + partida::combate); };
    const auto stage = [&] { return g.read16(match + partida::escenario); };

    for (const std::uint32_t talker : {partida::id_charla_1, partida::id_charla_2}) g.write16(match + talker, kNoTalker);
    g.cycles(11);
    for (std::uint32_t place = 0u;;) {
        const std::uint32_t one = Participant::at(match + partida::participantes, place), character = g.read16(one + configuracion_partida::personaje);
        g.cycles(8);
        if (character != Participant::kNobody) {
            const bool talks = character < kTalkers;
            g.cycles(talks ? 6 : 9);
            if (talks) co_await g.loop(0x00279A98u);
            g.cycles(3);
            if (talks) {
                const std::uint32_t talker = match + partida::id_charla_1 + 2u * g.read16(one + configuracion_partida::equipo);
                g.cycles(7);
                if (g.read16(talker) == kNoTalker) {
                    g.write16(talker, character);
                    g.cycles(2);
                }
            }
        }
        g.cycles(5);
        if (++place == Participant::kPlaces) break;
        co_await g.loop(0x00279A4Cu);
    }
    g.cycles(1);
    for (std::uint32_t first = 0u;;) {
        for (std::uint32_t place = first; place < first + kPlacesPerTurn; ++place)
            for (const std::uint32_t kept : {MatchParts::kFighters, MatchParts::kControls}) g.write32(match + kept + 4u * place, 0u);
        first += kPlacesPerTurn;
        g.cycles(23);
        if (first == Participant::kPlaces) break;
        co_await g.loop(0x00279AE0u);
    }
    g.write16(match + partida::participantes + configuracion_partida::participante_a_cargar, 0u);
    g.write32(match + partida::etapa_inicio, 1u);
    for (const std::uint32_t flag : {partida::hubo_continuar, partida::tiempo_agotado}) g.write8(match + flag, 0u);
    forget_last_round(g, match);
    g.cycles(28);
    g.write8(u32(co_await g.invoke(fn::get_game_001363C0, 0x00279BACu)) + juego::carga_en_curso, 1u);

    g.cycles(3);
    const std::uint64_t made = co_await g.invoke(fn::operator_new_00100590, 0x00279BB8u, kCombatBytes);
    g.cycles(2);
    if (made != 0u) {
        g.cycles(2);
        co_await g.invoke(fn::combat_construct_00283420, 0x00279BC8u, made);
    }
    g.write32(match + partida::combate, u32(made));
    g.cycles(3);
    co_await g.invoke(fn::combat_create_texture_pair_00282AE0, 0x00279BD4u, combat());
    const std::uint32_t pair = g.read32(combat() + kTexturePair);
    g.cycles(3);
    const std::uint32_t game = u32(co_await g.invoke(fn::get_game_001363C0, 0x00279BE0u));
    g.cycles(3);
    co_await g.invoke(fn::create_from_table_0025CAA0, 0x00279BECu, g.read32(game), pair);
    g.cycles(3);
    co_await g.invoke(fn::combat_create_cameras_00282760, 0x00279BF8u, combat(), stage());
    g.cycles(3);
    co_await g.invoke(fn::combat_create_sound_bank_00282630, 0x00279C04u, combat(), stage());
    g.write16(combat() + kStage, stage());
    g.write8(match + MatchParts::kCombatBuilt, 0u);
    enter_match_state(g, match, paso_partida::carga);
    clean::leave_in_v1(*g.c, paso_partida::carga);
    g.cycles(14);
    co_return g.c->r[v0].d[0];
}

// match_state_02_introduce_fighters_00278E90(a0 = partida): el estado 2 de la partida: la presentacion de los dos luchadores (escena_combate, run_match_intro_sequence_001DCBE0), un paso
// (partida::paso) por cuadro. Se puede saltear con kSkipButtons. Una demostracion y una carrera no pasan por aca.
// MOD-HOOK: saltear siempre la presentacion: MatchLoad::leave_state. MOD-HOOK: los botones que la cortan: kSkipButtons.
Task match_state_02_introduce_fighters_00278E90(Guest &g) {
    constexpr std::uint32_t kWaitStage = subpaso_partida::inicia_estado, kCreate = 20u, kLoad = 21u, kOpen = 22u;
    constexpr std::uint32_t kPlay = subpaso_partida::anima_presentacion, kClose = subpaso_partida::destruye_presentacion;
    constexpr std::uint32_t kStageIsLoading = 120u;                                                                              // metodo del escenario
    constexpr std::uint32_t kDestroyScene = 20u, kUpdateScene = 52u, kOpenScene = 56u, kCloseScene = 60u, kSceneIsIdle = 68u;     // metodos de la escena
    constexpr std::uint32_t kSceneBytes = 512u, kSceneCamera = 60u, kSceneTexturePair = 84u, kSkip = 287u;                       // de la escena; kSkip: std::uint8_t, cortarla
    constexpr std::uint32_t kTexturePair = 1152u, kFirstView = 116u, kFightView = 120u;                                          // del combate: las vistas de sus dos camaras
    constexpr std::uint32_t kShadows = 228u;                                                                                     // std::uint8_t de la camara: dibujar las sombras
    constexpr std::uint32_t kStory = 1u, kDemonFist = 2u;                                                                        // partida::tipo_partida
    constexpr std::uint32_t kPlainMode = 0u, kStoryMode = 1u, kVariants = 3u, kLongEnd = 3u, kShortEnd = 2u;                     // lo que recibe set_mode_001DCB40
    constexpr std::uint32_t kEveryPad = 0xFFFFFFFFu, kSkipButtons = 0x6008u;                                                     // Start, X y circulo
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t match = u32(self);
    const auto combat = [&] { return g.read32(match + partida::combate); };
    const auto scene = [&] { return g.read32(match + partida::escena_combate_136); };
    const auto scene_method = [&](std::uint32_t slot) { return method_of(g, scene(), escena_combate::tabla_virtual, slot); };
    const auto draw_shadows = [&](std::uint32_t on) { g.write8(g.read32(combat() + combate::camara) + kShadows, on); };
    const auto go_to = [&](std::uint32_t next) {
        g.write16(match + partida::paso, next);
        clean::leave_in_v1(c, next);
    };
    const auto next_step = [&] { go_to(g.read16(match + partida::paso) + 1u); };

    const std::uint32_t step = g.read16(match + partida::paso);
    bool waiting = false;
    if (step == kClose) {
        g.cycles(13);
        const bool idle = co_await g.invoke(scene_method(kSceneIsIdle), 0x002790FCu, scene()) != 0u;
        g.cycles(2);
        if (idle) {
            g.cycles(3);
            if (scene() != 0u) {
                g.cycles(4);
                co_await g.invoke(scene_method(kDestroyScene), 0x00279120u, scene(), 1);
            }
            g.write32(match + partida::escena_combate_136, 0u);
            enter_match_state(g, match, paso_partida::presentacion);
            clean::leave_in_v1(c, paso_partida::presentacion);
            g.cycles(5);
        }
        waiting = !idle;
    } else if (step == kPlay) {
        g.cycles(13);
        const std::uint64_t pads = co_await g.invoke(fn::get_pads_00135C90, 0x00279078u);
        g.cycles(3);
        const bool skips = (co_await g.invoke(fn::pad_get_pressed_0013B180, 0x00279084u, pads, word(kEveryPad)) & kSkipButtons) != 0u;
        g.cycles(4);
        if (skips) {
            g.write8(scene() + kSkip, 1u);
            g.cycles(4);
            co_await g.loop(0x00279094u);
        }
        g.cycles(6);
        waiting = co_await g.invoke(scene_method(kUpdateScene), 0x002790ACu, scene(), g.read_float(dato::paso_tiempo_combate)) != 0u;
        g.cycles(2);
        if (!waiting) {
            g.cycles(6);
            co_await g.invoke(scene_method(kCloseScene), 0x002790CCu, scene(), g.read32(combat() + kFightView));
            draw_shadows(0u);
            next_step();
            g.cycles(7);
        }
    } else if (step == kOpen) {
        g.cycles(16);
        co_await g.invoke(fn::match_build_combat_and_add_fighters_00278B00, 0x00279034u, self);
        draw_shadows(1u);
        g.cycles(11);
        co_await g.invoke(scene_method(kOpenScene), 0x00279060u, scene(), g.read32(combat() + kFightView), g.read32(combat() + combate::camara));
        next_step();
        g.cycles(4);
    } else if (step == kLoad) {
        g.cycles(19);
        co_await g.invoke(fn::match_coroutine_load_scene_assets_001DE790, 0x0027900Cu, scene());
        g.cycles(2);
        waiting = co_await g.invoke(fn::check_field_232_and_not_1000_001DE760, 0x00279014u, scene()) != 0u;
        g.cycles(2);
        if (!waiting) {
            next_step();
            g.cycles(4);
        }
    } else if (step == kCreate) {
        g.cycles(22);
        const std::uint64_t made = co_await g.invoke(fn::operator_new_00100590, 0x00278F28u, kSceneBytes);
        g.cycles(2);
        if (made != 0u) {
            g.cycles(2);
            co_await g.invoke(fn::match_intro_construct_001DF300, 0x00278F38u, made);
        }
        g.write32(match + partida::escena_combate_136, u32(made));
        g.cycles(3);
        co_await g.invoke(fn::create_members_001DEFD0, 0x00278F44u, scene());
        g.write32(scene() + kSceneTexturePair, g.read32(combat() + kTexturePair));
        g.write32(scene() + escena_combate::controlador_camara_80, g.read32(combat() + combate::camara) + camara::controlador);
        g.write32(scene() + kSceneCamera, g.read32(combat() + kFirstView));
        g.write32(scene() + escena_combate::banco_sonidos, g.read32(combat() + combate::banco_sonidos));
        g.write32(scene() + escena_combate::tarea_escenario_224, g.read32(match + partida::objeto_escenario));
        g.cycles(25);
        co_await g.invoke(fn::combat_scene_init_from_stage_and_fighters_001DED50, 0x00278FA8u, scene(), g.read16(match + partida::escenario), g.read32(match + MatchParts::kFighters),
                          g.read32(match + MatchParts::kFighters + 4u));

        const std::uint32_t kind = g.read32(match + partida::tipo_partida);
        g.cycles(kind == kStory ? 4 : 7);
        if (kind == kStory || kind == tipo_partida::tutorial) {
            g.cycles(2);
            const std::uint32_t drawn = u32(co_await g.invoke(fn::random_next_mt19937_001AF5B0, 0x00279144u));
            mmi::divu(c, 0, drawn, kVariants);  // deja el resto y el cociente en hi y lo, como el original
            const bool is_long = g.read8(match + MatchParts::kLongScript) != 0u;
            g.cycles(is_long ? 10 : 11);
            co_await g.invoke(fn::set_mode_001DCB40, is_long ? 0x0027916Cu : 0x00279188u, scene(), kStoryMode, drawn % kVariants, is_long ? kLongEnd : kShortEnd);
            g.cycles(2);
            co_await g.loop(is_long ? 0x00278FF8u : 0x00278FF4u);
            g.cycles(is_long ? 3 : 4);
        } else {
            g.cycles(5);
            co_await g.invoke(fn::set_mode_001DCB40, 0x00278FD8u, scene(), kPlainMode, 0, -1);
            const bool demon_fist = g.read32(match + partida::tipo_partida) == kDemonFist;
            if (demon_fist) g.write32(scene() + escena_combate::escenario_demon_fist, g.read16(match + partida::escenario));
            g.cycles(demon_fist ? 11 : 8);
        }
        next_step();
    } else if (step == kWaitStage) {
        g.cycles(27);
        const std::uint32_t stage = g.read32(match + partida::objeto_escenario);
        waiting = co_await g.invoke(method_of(g, stage, tarea_escenario::tabla_virtual, kStageIsLoading), 0x00278F04u, stage) != 0u;
        g.cycles(2);
        if (!waiting) {
            g.cycles(2);
            co_await g.invoke(fn::forward_stage_allocate_init_elements_002AF2E0, 0x00278F14u, g.read32(match + partida::objeto_escenario));
            go_to(kCreate);
            g.cycles(3);
        }
    } else {
        clean::leave_in_v1(c, kCreate);
        g.cycles(24);
    }
    g.cycles(waiting ? 5 : 6);
    co_return c.r[v0].d[0];
}

// match_are_loaded_objects_ready_0027A540(a0 = partida): 1 si no queda nada cargando: ni las partes del combate, ni ningun luchador, ni los dos dibujos de la demostracion; si no, 0. Con lo
// primero que falte ya no pregunta por lo demas. Es un metodo de su tabla virtual (dato::tv_partida_en_56): antes de borrar la partida hay que esperar a que de 1.
Task match_are_loaded_objects_ready_0027A540(Guest &g) {
    constexpr std::uint32_t kCombatReady = 112u, kFighterReady = 48u, kDrawingReady = 108u;  // cada uno, en su tabla virtual
    const std::uint32_t match = u32(g.arg(0));
    const auto yes = [](std::uint64_t answer) { return (answer & 0xFFu) != 0u; };

    const std::uint32_t combat = g.read32(match + partida::combate);
    g.cycles(10);
    bool ready = yes(co_await g.invoke(method_of(g, combat, MatchParts::kTable, kCombatReady), 0x0027A568u, combat));
    g.cycles(3);
    if (ready) {
        g.cycles(1);
        for (std::uint32_t place = 0u;;) {
            const std::uint32_t fighter = g.read32(match + MatchParts::kFighters + 4u * place);
            g.cycles(6);
            if (fighter != 0u) {
                g.cycles(4);
                ready = yes(co_await g.invoke(method_of(g, fighter, luchador::tabla_virtual, kFighterReady), 0x0027A5A0u, fighter));
                g.cycles(3);
                if (!ready) break;
            }
            g.cycles(5);
            if (++place == Participant::kPlaces) break;
            co_await g.loop(0x0027A578u);
        }
    }
    if (ready) {
        const std::uint32_t first = g.read32(match + partida::dibujo_demostracion_1);
        g.cycles(3);
        if (first != 0u) {  // los dos se crean juntos
            g.cycles(4);
            ready = yes(co_await g.invoke(method_of(g, first, MatchParts::kTable, kDrawingReady), 0x0027A5ECu, first));
            g.cycles(3);
            if (ready) {
                const std::uint32_t second = g.read32(match + partida::dibujo_demostracion_2);
                g.cycles(5);
                ready = yes(co_await g.invoke(method_of(g, second, MatchParts::kTable, kDrawingReady), 0x0027A614u, second));
                g.cycles(3);
            }
        }
    }
    g.cycles(ready ? 6 : 7);
    co_return ready ? 1u : 0u;
}

// match_open_technique_list_0027A770(a0 = partida, a1 = equipo): la lista de tecnicas del luchador en juego de ese equipo (partida::lista_de_tecnicas), que se recorre con el mando del
// mismo numero. La lleva combat_step_file_load_state_machine_003B27A0 y la cierra match_close_technique_list_0027A640.
Task match_open_technique_list_0027A770(Guest &g) {
    constexpr std::uint32_t kListBytes = 92u, kTexturePair = 1152u;
    const std::uint64_t self = g.arg(0), team = g.arg(1);
    const std::uint32_t match = u32(self);
    const auto list = [&] { return g.read32(match + partida::lista_de_tecnicas); };
    const std::uint32_t in_play = clean::active_fighter(*g.c, g.read32(match + partida::combate) + combate::equipos + clean::kTeamBytes * (u32(team) & 0xFFFFu));
    g.cycles(21);
    const std::uint32_t fighter = u32(co_await g.invoke(fn::return_self_if_field_84_zero_002B0C30, 0x0027A7D8u, in_play));
    g.cycles(3);
    const std::uint64_t made = co_await g.invoke(fn::operator_new_00100590, 0x0027A7E4u, kListBytes);
    g.cycles(2);
    if (made != 0u) {
        g.cycles(2);
        co_await g.invoke(fn::technique_list_construct_003B2DE0, 0x0027A7F4u, made);
    }
    g.write32(match + partida::lista_de_tecnicas, u32(made));
    g.cycles(3);
    const std::uint64_t character = co_await g.invoke(fn::map_variant_character_id_to_base_001D8740, 0x0027A800u, g.read16(fighter + luchador::id_personaje));
    g.cycles(7);
    co_await g.invoke(fn::story_object_set_ids_and_optional_pointer_003B2DB0, 0x0027A81Cu, list(), character, u64(i64(i16(u32(team)))), g.read32(g.read32(match + partida::combate) + kTexturePair));
    g.cycles(3);
    co_await g.invoke(fn::task_add_child_00137320, 0x0027A828u, self, list());
    g.cycles(7);
    co_return g.c->r[v0].d[0];
}

// ---- La pausa ----

// match_check_pause_button_input_00277D20(a0 = partida): si alguno de los que juegan apreto Start, pone la pausa y anota que mando fue (partida::mando_pausa). Mira a los dos luchadores en
// juego, salvo a los que maneja la maquina. Si no juega nadie (los dos son de la maquina), vale cualquiera de los dos mandos. Solo se puede en medio de la pelea.
// MOD-HOOK: el boton de la pausa: kPauseButton. Quien la puede poner: `is_machine`.
Task match_check_pause_button_input_00277D20(Guest &g) {
    constexpr std::uint32_t kPauseButton = 0x0008u;                                     // Start
    constexpr std::uint32_t kFighting = 11u, kPaused = 20u;                             // partida::paso dentro de paso_partida::pelea
    constexpr std::uint32_t kControlTable = 56u, kIsMachine = 172u, kWhichPad = 224u;  // del control
    constexpr std::uint32_t kTeams = 2u, kPads = 2u;
    Cpu &c = *g.c;
    const std::uint32_t match = u32(g.arg(0));
    const auto method = [&](std::uint32_t control, std::uint32_t slot) { return g.read32(g.read32(control + kControlTable) + slot); };
    // Se esta peleando? Si es asi, pone la pausa; si no, no pasa nada.
    const auto pause = [&](std::uint32_t pad) {
        clean::leave_in_v1(c, paso_partida::pelea);
        const std::uint32_t state = g.read16(match + partida::estado);
        g.cycles(4);
        if (state != paso_partida::pelea) return false;
        clean::leave_in_v1(c, fase_combate::pelea);
        const std::uint32_t phase = g.read16(g.read32(match + partida::combate) + combate::fase);
        g.cycles(5);
        if (phase != fase_combate::pelea) return false;
        clean::leave_in_v1(c, kFighting);
        const std::uint32_t step = g.read16(match + partida::paso);
        g.cycles(4);
        if (step != kFighting) return false;
        g.write16(match + partida::mando_pausa, pad);
        set_match_clock(g, clean::kZero);
        g.write16(match + partida::paso, kPaused);
        g.cycles(9);
        return true;
    };

    bool someone_plays = false;
    g.cycles(10);
    for (std::uint32_t team = 0u;;) {
        const std::uint32_t fighter = clean::active_fighter(c, g.read32(match + partida::combate) + combate::equipos + clean::kTeamBytes * team);
        g.cycles(13);
        if (fighter != 0u) {
            g.cycles(2);
            const std::uint64_t same = co_await g.invoke(fn::return_first_argument_unchanged_002B0C40, 0x00277D98u, fighter);
            const std::uint32_t control = g.read32(same + luchador::control);
            g.cycles(3);
            if (control != 0u) {
                g.cycles(4);
                const bool is_machine = (co_await g.invoke(method(control, kIsMachine), 0x00277DB4u, control) & 0xFFFFu) != 0u;
                g.cycles(3);
                if (!is_machine) {
                    someone_plays = true;
                    g.cycles(2);
                    const std::uint64_t pads = co_await g.invoke(fn::get_pads_00135C90, 0x00277DC8u);
                    g.cycles(5);
                    const std::uint64_t pad = co_await g.invoke(method(control, kWhichPad), 0x00277DDCu, control);
                    g.cycles(4);
                    const std::uint64_t pressed = co_await g.invoke(fn::pad_get_pressed_0013B180, 0x00277DECu, pads, u64(i64(i16(u32(pad)))));
                    g.cycles(4);
                    if ((pressed & kPauseButton) != 0u) {
                        g.cycles(4);
                        const std::uint64_t who = co_await g.invoke(method(control, kWhichPad), 0x00277E0Cu, control);
                        g.cycles(1);
                        pause(u32(who));
                    }
                }
            }
        }
        g.cycles(5);
        if (++team == kTeams) break;
        co_await g.loop(0x00277D48u);
    }
    g.cycles(2);
    if (!someone_plays) {
        bool pressed = false;
        g.cycles(1);
        for (std::uint32_t pad = 0u;;) {
            g.cycles(2);
            const std::uint64_t pads = co_await g.invoke(fn::get_pads_00135C90, 0x00277E98u);
            g.cycles(3);
            pressed = (co_await g.invoke(fn::pad_get_pressed_0013B180, 0x00277EA4u, pads, pad) & kPauseButton) != 0u;
            g.cycles(6);
            if (pressed) {
                if (!pause(pad)) {
                    g.cycles(8);
                    co_return c.r[v0].d[0];
                }
                g.cycles(1);
                break;
            }
            g.cycles(6);
            if (++pad == kPads) {
                g.cycles(2);
                break;
            }
            co_await g.loop(0x00277E90u);
        }
        co_await g.loop(0x00277E84u);
        clean::leave_in_v1(c, pressed ? kPaused : 0u);
    } else {
        clean::leave_in_v1(c, 0u);
    }
    g.cycles(9);
    co_return c.r[v0].d[0];
}

// ---- Despues del resultado ----

// match_after_result_00276D50(a0 = partida): a donde sigue. Si gano el primer equipo, a la ronda que sigue o al final (partida::pasa_a_estado_14). Si no, a la pantalla de continuar cuando esta
// partida la ofrece; y si no la ofrece, lo mismo que si hubiera ganado. Antes termina con las piezas que se estaban rompiendo del escenario.
// MOD-HOOK: ofrecer continuar en cualquier modo: `offers_continue`.
Task match_after_result_00276D50(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t match = u32(g.arg(0));
    g.cycles(7);
    co_await g.invoke(fn::stage_call_on_each_208byte_element_002AE7D0, 0x00276D6Cu, g.read32(g.read32(match + partida::combate) + combate::escenario));
    const auto next_round_or_end = [&] {
        const bool ends = g.read8(match + partida::pasa_a_estado_14) != 0u;
        const std::uint32_t state = ends ? paso_partida::terminada : paso_partida::prepara_asalto;
        enter_match_state(g, match, state);
        clean::leave_in_v1(c, state);
        g.cycles(3);
        return ends;
    };

    const bool won = g.read32(match + partida::tipo_fin) == fin_ronda::gana_equipo_1;
    g.cycles(4);
    if (won) {
        g.cycles(next_round_or_end() ? 5 : 4);
    } else {
        const bool offers_continue = g.read8(match + partida::permite_continuar) != 0u;
        g.cycles(3);
        if (offers_continue) {
            g.write8(match + partida::va_a_continuar, 1u);
            enter_match_state(g, match, paso_partida::continuar);
            clean::leave_in_v1(c, paso_partida::continuar);
            g.cycles(6);
            co_await g.loop(0x00276DECu);
        } else {
            next_round_or_end();
            g.cycles(5);
        }
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// match_state_12_continue_002768F0(a0 = partida): la pantalla de continuar. El primer paso detiene el combate, la crea y la abre con el luchador que perdio; el segundo espera a que se cierre.
// Si eligio seguir, el tiempo vuelve a correr y se prepara otra ronda; si no, partida::hubo_continuar, y la partida sigue o termina segun partida::pasa_a_estado_14.
// MOD-HOOK: continuar sin preguntar: `goes_on` siempre en true.
Task match_state_12_continue_002768F0(Guest &g) {
    constexpr std::uint32_t kOpen = 0u, kWait = 1u;                                                                                // partida::paso
    constexpr std::uint32_t kScreenBytes = 88u, kState = 48u, kClosed = 4u, kScreenTable = 56u, kDelete = 44u;                     // de la pantalla
    constexpr std::uint32_t kEnabled = 69u, kTimeUp = 70u, kChoice = 72u, kGoOn = 0u;                                              // y lo que eligio (std::int16_t)
    constexpr std::uint32_t kTexturePair = 1712u, kModelMethod = 184u;                                                             // del luchador, y un metodo de su modelo
    constexpr std::uint32_t kNode = 1892u, kNodeObject = 256u, kNodeObjectTable = 16u, kHideMethod = 28u;                          // de su rival; el mismo metodo que esconde el velo del combate
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t match = u32(self), step = g.read16(match + partida::paso);
    const auto combat = [&] { return g.read32(match + partida::combate); };
    const auto screen = [&] { return g.read32(match + partida::continuar); };
    const auto node_object = [&](std::uint32_t fighter) { return g.read32(g.read32(fighter + kNode) + kNodeObject); };

    clean::leave_in_v1(c, step);
    g.cycles(9);
    if (step == kWait) {
        const std::uint32_t closing = screen();
        clean::leave_in_v1(c, kClosed);
        g.cycles(5);
        if (g.read32(closing + kState) != kClosed) {
            g.cycles(6);
            co_return c.r[v0].d[0];
        }
        const std::uint32_t choice = g.read16(closing + kChoice);
        const bool goes_on = choice == kGoOn;
        g.cycles(4);
        if (closing != 0u) {
            g.cycles(4);
            co_await g.invoke(g.read32(g.read32(closing + kScreenTable) + kDelete), 0x00276A60u, closing, 1);
        }
        g.write32(match + partida::continuar, 0u);
        g.cycles(2);
        if (goes_on) {
            set_combat_clock(g, combat(), clean::kOne);
            enter_match_state(g, match, paso_partida::prepara_asalto);
            g.cycles(14);
            const std::uint32_t rival = u32(co_await g.invoke(fn::team_get_fighter_0028A510, 0x00276AF0u, combat() + combate::equipo_segundo, 0));
            g.cycles(6);
            co_await g.invoke(g.read32(g.read32(rival + luchador::tabla_virtual_base_2) + kModelMethod), 0x00276B08u, rival + luchador::modelo, 0);
            const std::uint32_t object = node_object(rival);
            g.cycles(6);
            co_await g.invoke(g.read32(g.read32(object + kNodeObjectTable) + kHideMethod), 0x00276B20u, object, 0);
            g.cycles(2);
            co_await g.loop(0x00276AA0u);
        } else {
            g.write8(match + partida::hubo_continuar, 1u);
            const bool ends = g.read8(match + partida::pasa_a_estado_14) != 0u;
            const std::uint32_t state = ends ? paso_partida::terminada : paso_partida::prepara_asalto;
            enter_match_state(g, match, state);
            clean::leave_in_v1(c, state);
            g.cycles(ends ? 10 : 9);
        }
    } else {
        g.cycles(4);
        if (step == kOpen) {
            set_match_clock(g, clean::kOne);
            set_combat_clock(g, combat(), clean::kZero);
            g.cycles(13);
            co_await g.invoke(fn::fight_camera_reset_00288B20, 0x00276960u, combat() + combate::camara_pelea);
            g.cycles(3);
            co_await g.invoke(fn::update_flags_of_three_children_00292140, 0x0027696Cu, g.read32(combat() + combate::hud));
            g.cycles(4);
            const std::uint64_t loser = co_await g.invoke(fn::team_get_fighter_0028A510, 0x0027697Cu, combat() + combate::equipos, 0);
            g.cycles(3);
            const std::uint64_t made = co_await g.invoke(fn::operator_new_00100590, 0x00276988u, kScreenBytes);
            g.cycles(2);
            if (made != 0u) {
                g.cycles(2);
                co_await g.invoke(fn::continue_screen_construct_00335480, 0x00276AB0u, made);
                g.write32(match + partida::continuar, u32(made));
                g.cycles(2);
                co_await g.loop(0x00276994u);
            } else {
                g.write32(match + partida::continuar, 0u);
                g.cycles(1);
            }
            const bool time_up = g.read8(match + partida::tiempo_agotado) != 0u;
            g.cycles(3);
            if (time_up) {
                g.write8(screen() + kTimeUp, 1u);
                g.cycles(3);
            }
            g.cycles(6);
            co_await g.invoke(fn::continue_screen_open_003352E0, 0x002769C4u, screen(), loser, g.read32(combat() + combate::camara), g.read32(loser + kTexturePair));
            g.write8(screen() + kEnabled, 1u);
            g.cycles(6);
            co_await g.invoke(fn::task_add_child_00137320, 0x002769DCu, self, screen());
            g.cycles(4);
            const std::uint32_t rival = u32(co_await g.invoke(fn::team_get_fighter_0028A510, 0x002769ECu, combat() + combate::equipo_segundo, 0));
            g.cycles(6);
            co_await g.invoke(g.read32(g.read32(rival + luchador::tabla_virtual_base_2) + kModelMethod), 0x00276A04u, rival + luchador::modelo, 1);
            const std::uint32_t object = node_object(rival);
            g.cycles(6);
            co_await g.invoke(g.read32(g.read32(object + kNodeObjectTable) + kHideMethod), 0x00276A1Cu, object, 1);
            const std::uint32_t next = g.read16(match + partida::paso) + 1u;
            clean::leave_in_v1(c, next);
            g.write16(match + partida::paso, next);
            g.cycles(4);
        }
    }
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// ---- Destruir ----

// Las dos devuelven a0; con a1 positivo (16 bits) ademas liberan la memoria. Con a0 en 0 no hacen nada.

// match_delete_loaded_members_0027A8A0(a0 = partida): borra todo lo que la partida creo: el combate, cada luchador con quien lo maneja (del ultimo lugar al primero), la charla previa, la lista
// de tecnicas y los dos dibujos de la demostracion. Cada lugar queda en 0.
Task match_delete_loaded_members_0027A8A0(Guest &g) {
    struct Part {
        std::uint32_t field, back;
    };
    static constexpr Part kParts[] = {{partida::tarea_charla, 0x0027A99Cu}, {partida::lista_de_tecnicas, 0x0027A9BCu}, {partida::dibujo_demostracion_1, 0x0027A9DCu}, {partida::dibujo_demostracion_2, 0x0027A9FCu}};
    constexpr std::uint32_t kFighterDestroy = 8u;
    const std::uint32_t match = u32(g.arg(0));

    const std::uint32_t combat = g.read32(match + partida::combate);
    g.cycles(10);
    if (combat != 0u) {
        g.cycles(6);
        co_await g.invoke(method_of(g, combat, MatchParts::kTable, MatchParts::kDestroy), 0x0027A8E0u, combat, 1);
        g.write32(match + partida::combate, 0u);
        g.cycles(1);
    }
    g.write32(match + MatchParts::kStartScript, 0u);
    g.cycles(2);
    for (std::uint32_t left = Participant::kPlaces;;) {
        --left;
        const std::uint32_t control_at = match + MatchParts::kControls + 4u * left, fighter_at = match + MatchParts::kFighters + 4u * left;
        const std::uint32_t control = g.read32(control_at);
        g.cycles(9);
        if (control != 0u) {
            g.cycles(6);
            co_await g.invoke(method_of(g, control, MatchParts::kTable, MatchParts::kDestroy), 0x0027A928u, control, 1);
            g.write32(control_at, 0u);
            g.cycles(2);
        }
        const std::uint32_t fighter = g.read32(fighter_at);
        g.cycles(3);
        if (fighter != 0u) {
            g.cycles(6);
            co_await g.invoke(method_of(g, fighter, luchador::tabla_virtual, kFighterDestroy), 0x0027A954u, fighter, 1);
            g.write32(fighter_at, 0u);
            g.cycles(3);
        }
        g.cycles(5);
        if (left == 0u) break;
        co_await g.loop(0x0027A8ECu);
    }
    g.write32(match + partida::etapa_inicio, 0u);
    g.cycles(2);
    g.write8(u32(co_await g.invoke(fn::get_game_001363C0, 0x0027A97Cu)) + juego::carga_en_curso, 0u);
    for (const Part &one : kParts) {
        const std::uint32_t part = g.read32(match + one.field);
        g.cycles(4);
        if (part != 0u) {
            g.cycles(4);
            co_await g.invoke(method_of(g, part, MatchParts::kTable, MatchParts::kDestroy), one.back, part, 1);
        }
        g.write32(match + one.field, 0u);
    }
    g.cycles(8);
    co_return g.c->r[v0].d[0];
}

// match_destroy_00222960(a0 = partida): la partida entera, con su combate, sus luchadores y sus pantallas (match_delete_loaded_members_0027A8A0).
Task match_destroy_00222960(Guest &g) {
    constexpr std::uint32_t kParticipantBytes = 448u, kParticipants = 32u;
    const std::uint64_t match = g.arg(0);
    const bool release = i16(u32(g.arg(1))) > 0;
    g.cycles(7);
    if (match != 0u) {
        clean::set_task_tables(g, match, dato::tv_partida_en_56);
        g.cycles(10);
        co_await g.invoke(fn::match_delete_loaded_members_0027A8A0, 0x002229A4u, match);
        g.cycles(2);
        co_await g.invoke(fn::set_bit_in_global_flag_word_00139280, 0x002229ACu, 0);
        g.cycles(8);
        co_await g.invoke(fn::destroy_array_00102030, 0x002229CCu, u32(match) + partida::participantes, fn::participant_destroy_002223E0, kParticipantBytes, kParticipants);
        g.cycles(3);
        co_await g.invoke(fn::task_destruct_00136DC0, 0x002229D8u, match, 0);
        g.cycles(4);
        if (release) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, 0x002229F0u, match);
        }
    }
    g.cycles(6);
    co_return match;
}

// combat_destroy_00276500(a0 = combate): lo desarma (combat_tear_down_00282B40) y deshace lo que lleva adentro, al reves de como lo armo combat_construct_00283420: las dos camaras de pelea,
// los dos equipos, su nodo en el reloj y la tarea. Desde aca ya no hay combate en juego (gp_::puntero_combate en 0).
Task combat_destroy_00276500(Guest &g) {
    constexpr std::uint32_t kCameraTable = 292u, kTeams = 2u, kLeaveClock = 20u;  // de una camara_pelea; y el metodo del nodo que lo descuelga del reloj
    constexpr std::uint32_t kBackCamera = combate::camara_pelea + camara_pelea::copia_respaldo_camara;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t combat = u32(self);
    const bool release = i16(u32(g.arg(1))) > 0;
    g.cycles(7);
    if (self != 0u) {
        clean::set_task_tables(g, self, dato::tv_combate_en_56);
        g.write32(combat + combate::tabla_virtual_base_4, dato::tv_partes_del_combate);
        g.cycles(13);
        co_await g.invoke(fn::combat_tear_down_00282B40, 0x00276550u, self);
        g.write32(g.c->r[gp].w[0] - gp_::puntero_combate, 0u);

        // Destruir una camara de pelea es volver a ponerle su tabla y llamar a una funcion vacia.
        g.write32(combat + kBackCamera + kCameraTable, dato::tv_camara_pelea);
        g.cycles(7);
        co_await g.invoke(fn::noop_combat_five_part_task_destroy_00289940, 0x002765F4u, combat + kBackCamera);
        g.cycles(2);
        co_await g.loop(0x00276560u);
        g.write32(combat + combate::camara_pelea + kCameraTable, dato::tv_camara_pelea);
        g.cycles(6);
        co_await g.invoke(fn::noop_combat_five_part_task_destroy_00289940, 0x0027660Cu, combat + combate::camara_pelea);
        g.cycles(2);
        co_await g.loop(0x00276568u);
        g.cycles(6);
        co_await g.invoke(fn::destroy_array_00102030, 0x00276580u, combat + combate::equipos, fn::team_destroy_00276660, clean::kTeamBytes, kTeams);

        g.write32(combat + combate::tabla_virtual_base_4, dato::tv_objeto_con_partes);
        g.cycles(10);
        co_await g.invoke(g.read32(dato::tv_objeto_con_partes + kLeaveClock), 0x00276630u, combat + combate::control_escala_tiempo);
        g.write32(combat + combate::tabla_virtual_base_4, dato::tv_base_subobjeto_con_matriz);
        g.cycles(7);
        co_await g.loop(0x0027658Cu);

        clean::set_task_tables(g, self, dato::tv_capa_de_pantalla);
        g.cycles(14);
        co_await g.invoke(fn::task_destruct_00136DC0, 0x002765C4u, self, 0);
        g.cycles(4);
        if (release) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, 0x002765DCu, self);
        }
    }
    g.cycles(7);
    co_return self;
}

}  // namespace
