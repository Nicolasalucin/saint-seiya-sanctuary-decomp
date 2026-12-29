// combat: el reloj y las dos barras de la pelea (pedir sus archivos, crearlos y ponerles los valores de cada cuadro), el forcejeo de las escenas y la
// lista de tecnicas de la pausa, en C++ comun (etapa 4). Lo incluye overrides.cpp.
//
// La barra 1 es la del primer equipo y la 2 la de su rival. Cada barra tiene la vida, el retrato, las veces que resucito, el cosmo, el medidor, los golpes seguidos y
// el Big Bang Attack. Como se dibuja cada parte esta en hud_tasks.cpp y hud_clean.cpp.
// Como leer estas funciones: el comienzo de fighter_damage_tasks.cpp.
// Comprobacion: python tools/re/etapa4_check.py 1D62F0 1D6720 1D6BD0 280A10 292240 292550 3B27A0 3B2BF0 3B2D00 3B2DE0

namespace {

// Campos de hud_reloj_y_barras sin nombre: en que paso esta, los personajes de las dos barras y si estan los dos.
constexpr std::uint32_t kHudStep = 0u, kHudCharacter1 = 66u, kHudCharacter2 = 68u, kHudBothSides = 70u;
constexpr std::uint32_t kStepLoading = 0u, kStepCreate = 16u, kStepReady = 32u;  // kHudStep
constexpr std::uint32_t kNoCharacter = 255u;                                    // un lado sin luchador

// La tarea que pide los archivos (hud_reloj_y_barras::carga_archivos): sus archivos, las texturas donde se cargan y que juego de archivos pedir.
constexpr std::uint32_t kLoaderFiles = 0u, kLoaderTextures = 4u, kLoaderSet = 12u, kLoaderTable = 16u;
constexpr Float kFirstLife{f32(99.0f)};  // la vida con la que nace dibujada cada barra

// ---- Pedir los archivos ----

// hud_construct_gauge_loader_task_00292550(a0 = hud_reloj_y_barras, a1 = juego de archivos, a2 y a3 = personaje de cada barra o 255, t0 = texturas o 0): anota los datos de
// las dos barras, prepara las texturas (las prestadas en t0, o un par propio), se cuelga de la tarea en curso y pide los archivos. Los objetos se crean despues, en
// hud_create_clock_and_life_bars_when_ready_00292240.
// MOD-HOOK: la vida con la que nace dibujada cada barra: kFirstLife.
// MOD-HOOK: el tamano de las texturas del HUD, solo si no son prestadas: kTextureSide.
Task hud_construct_gauge_loader_task_00292550(Guest &g) {
    constexpr std::uint32_t kTexturePairBytes = 16u, kLoaderBytes = 20u, kTextureSide = 256u;
    constexpr std::uint32_t kTaskParent = 8u;  // de la tarea en curso: de quien se cuelga lo nuevo
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t hud = u32(self), file_set = u32(g.arg(1));
    const std::uint32_t lent_textures = u32(g.arg(4));
    const std::uint32_t character_1 = g.arg(2) & 0xFFFFu, character_2 = g.arg(3) & 0xFFFFu;

    g.write16(hud + kHudCharacter1, character_1);
    g.write16(hud + kHudCharacter2, character_2);
    g.write_float(hud + hud_reloj_y_barras::valor_barra_1, kFirstLife);
    g.write_float(hud + hud_reloj_y_barras::valor_barra_2, kFirstLife);
    g.cycles(character_1 != kNoCharacter ? 21 : 18);
    g.write8(hud + kHudBothSides, character_1 != kNoCharacter && character_2 != kNoCharacter ? 1u : 0u);
    if (lent_textures != 0u) {
        g.write32(hud + hud_reloj_y_barras::par_texturas, lent_textures);
        g.write8(hud + hud_reloj_y_barras::texturas_prestadas, 1u);
        g.cycles(3);
    } else {
        g.cycles(2);
        const std::uint64_t textures = co_await g.invoke(fn::operator_new_00100590, 0x00292600u, kTexturePairBytes);
        g.cycles(2);
        if (textures != 0u) {
            g.cycles(2);
            co_await g.invoke(fn::construct_0014D940, 0x00292610u, textures);
        }
        g.write32(hud + hud_reloj_y_barras::par_texturas, u32(textures));
        g.cycles(7);
        co_await g.invoke(fn::texture_pair_create_buffers_0014D7B0, 0x0029262Cu, g.read32(hud + hud_reloj_y_barras::par_texturas), kTextureSide, kTextureSide, 0, 1);
        g.cycles(2);
        g.write8(hud + hud_reloj_y_barras::texturas_prestadas, 0u);
        co_await g.loop(0x002925B0u);
    }

    g.cycles(2);
    const std::uint32_t current_task = u32(co_await g.invoke(fn::maybe_task_get_current_global_pointer_00137920, 0x002925B8u));
    g.cycles(3);
    co_await g.invoke(fn::task_add_child_00137320, 0x002925C4u, g.read32(current_task + kTaskParent), self);

    g.cycles(2);
    const std::uint32_t loader = u32(co_await g.invoke(fn::operator_new_00100590, 0x002925CCu, kLoaderBytes));
    g.cycles(2);
    if (loader != 0u) {
        g.write32(loader + kLoaderTable, dato::tv_carga_archivos_hud);
        g.write32(loader + kLoaderFiles, 0u);
        g.write32(loader + kLoaderTextures, 0u);
        g.write32(loader + 8u, 0u);
        g.write16(loader + kLoaderSet, 0u);
        g.cycles(8);
        co_await g.loop(0x002925D4u);
    }
    g.write32(hud + hud_reloj_y_barras::carga_archivos, loader);
    g.cycles(3);
    co_await g.invoke(fn::hud_allocate_file_requests_001C66C0, 0x002925E0u, loader);
    g.write16(g.read32(hud + hud_reloj_y_barras::carga_archivos) + kLoaderSet, file_set);
    g.cycles(4);
    co_await g.invoke(fn::hud_request_gauge_files_001C6600, 0x002925F0u, g.read32(hud + hud_reloj_y_barras::carga_archivos));
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// ---- Crear el reloj y las barras ----

// hud_create_clock_and_life_bars_when_ready_00292240(a0 = hud_reloj_y_barras): se llama en cada cuadro. Espera los archivos; al cuadro siguiente crea el reloj, las dos
// barras y los mensajes, y desde ahi no hace nada mas. El primer lado puede no tener luchador (255) y se queda sin barra; el segundo siempre tiene.
// MOD-HOOK: que objetos tiene el HUD de la pelea. Uno nuevo se crea y se cuelga con task_add_child_00137320 antes de pasar a kStepReady.
// MOD-HOOK: los segundos con los que nace el reloj: dato::reloj_segundos_iniciales (99).
Task hud_create_clock_and_life_bars_when_ready_00292240(Guest &g) {
    constexpr std::uint32_t kFiles = 3u, kFileBytes = 40u, kFileTable = 16u, kLoadTexturesMethod = 44u;
    constexpr std::uint32_t kVisible = 2u;  // bit de reloj_combate::banderas: el reloj nace escondido
    constexpr std::uint32_t kBarTable = 56u, kSetFirstValuesMethod = 96u;
    // Lo que cambia de una barra a la otra. `character_at` es la posicion en la pila donde se le pasa el personaje.
    struct Side {
        std::uint32_t character, bar, first_life, character_at, back_create, back_values, back_child;
    };
    static constexpr Side kSides[] = {
        {kHudCharacter1, hud_reloj_y_barras::barra_vida_1, hud_reloj_y_barras::valor_barra_1, 108u, 0x00292338u, 0x00292354u, 0x00292360u},
        {kHudCharacter2, hud_reloj_y_barras::barra_vida_2, hud_reloj_y_barras::valor_barra_2, 104u, 0x00292378u, 0x00292394u, 0x002923A0u}};
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t hud = u32(self);
    const std::uint32_t stack = c.r[sp].w[0];

    const std::uint32_t step = g.read16(hud + kHudStep);
    g.cycles(12);
    if (step == kStepCreate) {
        g.cycles(3);
        const std::uint32_t loader = g.read32(hud + hud_reloj_y_barras::carga_archivos);
        const std::uint64_t textures = word(g.read32(hud + hud_reloj_y_barras::par_texturas));
        g.write32(loader + kLoaderTextures, u32(textures));
        g.cycles(5);
        for (std::uint32_t index = 0;;) {
            const std::uint32_t file = g.read32(loader + kLoaderFiles) + kFileBytes * index;
            g.cycles(6);
            co_await g.invoke(g.read32(g.read32(file + kFileTable) + kLoadTexturesMethod), 0x002922D8u, file, textures);
            g.cycles(4);
            if (++index == kFiles) break;
            co_await g.loop(0x002922C0u);
        }

        g.cycles(3);
        const std::uint32_t clock = u32(co_await g.invoke(fn::hud_create_clock_001C6080, 0x002922F4u, g.read32(hud + hud_reloj_y_barras::carga_archivos),
                                                          c.r[gp].w[0] - gp_::reloj_segundos_iniciales));
        g.write32(hud + hud_reloj_y_barras::reloj, clock);
        g.write16(clock + reloj_combate::banderas, g.read16(clock + reloj_combate::banderas) & ~kVisible);
        g.cycles(8);
        co_await g.invoke(fn::task_add_child_00137320, 0x00292314u, self, g.read32(hud + hud_reloj_y_barras::reloj));

        for (const Side &side : kSides) {
            const bool first = &side == kSides;
            const std::uint32_t character = g.read16(hud + side.character);
            if (first) {
                g.cycles(4);
                if (character == kNoCharacter) continue;
                g.cycles(5);
            } else {
                g.cycles(6);
            }
            g.write32(stack + side.character_at, character);
            const std::uint32_t side_number = first ? c.r[gp].w[0] - gp_::barra_1_lado : c.r[gp].w[0] - gp_::barra_2_lado;
            const std::uint32_t revivals = first ? c.r[gp].w[0] - gp_::barra_1_resucitado_inicial : c.r[gp].w[0] - gp_::barra_2_resucitado_inicial;
            const std::uint32_t bar = u32(co_await g.invoke(fn::hud_create_life_bar_001C6180, side.back_create, g.read32(hud + hud_reloj_y_barras::carga_archivos),
                                                            side_number, stack + side.character_at));
            g.write32(hud + side.bar, bar);
            g.cycles(7);
            co_await g.invoke(g.read32(g.read32(bar + kBarTable) + kSetFirstValuesMethod), side.back_values, bar, hud + side.first_life, revivals);
            g.cycles(3);
            co_await g.invoke(fn::task_add_child_00137320, side.back_child, self, g.read32(hud + side.bar));
        }

        g.cycles(2);
        const std::uint32_t messages = u32(co_await g.invoke(fn::hud_create_task_child_object_001C5F50, 0x002923A8u, g.read32(hud + hud_reloj_y_barras::carga_archivos)));
        g.write32(hud + hud_reloj_y_barras::mensaje, messages);
        g.cycles(4);
        co_await g.invoke(fn::task_add_child_00137320, 0x002923B8u, self, messages);
        clean::leave_in_v1(c, kStepReady);
        g.write16(hud + kHudStep, kStepReady);
        g.cycles(2);
    } else if (step == kStepLoading) {
        g.cycles(7);
        const std::uint32_t loading = u32(co_await g.invoke(fn::hud_files_are_loading_001C6550, 0x00292294u, g.read32(hud + hud_reloj_y_barras::carga_archivos))) & 0xFFu;
        clean::leave_in_v1(c, loading);
        g.cycles(3);
        if (loading == 0u) {
            clean::leave_in_v1(c, kStepCreate);
            g.write16(hud + kHudStep, kStepCreate);
            g.cycles(3);
        }
    } else {
        clean::leave_in_v1(c, step == kStepReady ? kStepReady : kStepCreate);
        if (step != kStepReady) g.cycles(6);  // un paso que no existe
    }
    g.cycles(8);
    co_return c.r[v0].d[0];
}

// ---- Los valores de cada cuadro ----

// hud_update_life_and_cosmo_gauges_00280A10(a0 = combate): le pasa a cada barra los valores de su luchador, y suma al medidor lo que gano (medidor_pendiente) cuando vence su
// espera. La barra 1 es del primer lugar del primer equipo y la 2 de su rival. Un personaje con id 29 o mas solo muestra vida y retrato: ni su cosmo ni su medidor se
// dibujan, y lo que gana no se le suma.
// MOD-HOOK: lo que muestra cada barra; cambiar aca un valor no cambia al luchador.
// MOD-HOOK: lo que SI cambia la pelea es la suma al medidor: `stage_factor` y fighter_status_add_gauge_002B3D70.
// MOD-HOOK: desde cuantos golpes seguidos se muestra el contador: dato::golpes_minimos_contador_hud (3).
Task hud_update_life_and_cosmo_gauges_00280A10(Guest &g) {
    constexpr std::uint32_t kSides = 2u;
    constexpr std::uint32_t kFirstWithoutGauges = 29u;                         // id de personaje
    constexpr std::uint32_t kGrowingValue = 20u, kHitCounter = 96u;             // del medidor de la barra, y el contador de golpes en la barra
    constexpr std::uint32_t kVisible = 2u, kHidden = 4u;                        // bits de barra_vida_hud_2::banderas
    constexpr std::uint32_t kHitsToShow = 17636u;                               // del luchador: golpes seguidos que lleva dados
    // Donde el original pasa cada valor, en la pila.
    constexpr std::uint32_t kHitsAt = 156u, kCosmoAt = 160u, kLifeAt = 164u, kBbaAt = 168u, kRevivalsAt = 174u;
    Cpu &c = *g.c;
    const std::uint32_t combat = u32(g.arg(0)), stack = c.r[sp].w[0];

    g.cycles(14);
    std::uint64_t fighter = co_await g.invoke(fn::team_get_fighter_0028A510, 0x00280A48u, combat + combate::equipos, 0);
    g.cycles(3);
    if (fighter != 0u) {
        std::uint64_t rival = 0u;
        const std::uint32_t rival_found = g.read32(fighter + luchador::rival);
        g.cycles(3);
        if (rival_found != 0u) {
            g.cycles(2);
            rival = co_await g.invoke(fn::return_self_if_field_84_zero_002B0C30, 0x00280A68u, rival_found);
            g.cycles(1);
        }
        const std::uint32_t hits_needed = g.read16(dato::golpes_minimos_contador_hud);
        g.cycles(3);

        for (std::uint32_t side = 0;;) {
            const std::uint32_t bar = g.read32(g.read32(combat + combate::hud) + (side == 0u ? hud::barra_vida_1 : hud::barra_vida_2));
            g.cycles(side == 0u ? 11 : 8);
            if (bar != 0u && fighter == 0u) {
                g.cycles(5);
                co_await g.invoke(fn::hud_set_portrait_texture_by_index_001C8170, 0x00280CA4u, bar, kNoCharacter);
                g.cycles(1);
            } else if (bar != 0u) {
                const std::uint32_t status = u32(fighter) + luchador::estado;
                // Vida. La estela baja mientras no este recibiendo golpes.
                g.cycles(4);
                const std::uint64_t not_being_hit = co_await g.invoke(fn::fighter_is_not_being_hit_00292AA0, 0x00280AC8u, fighter);
                g.write8(bar + barra_vida_hud_2::bajada_activa, u32(not_being_hit));
                g.write_float(stack + kLifeAt, g.read_float(fighter + luchador::estado_vida));
                g.cycles(6);
                co_await g.invoke(fn::hud_life_bar_set_life_001C9000, 0x00280AE0u, bar, stack + kLifeAt);

                const std::uint32_t character = g.read16(fighter + luchador::id_personaje);
                g.cycles(4);
                const bool full_bar = character < kFirstWithoutGauges;
                if (full_bar) {
                    g.cycles(2);
                    co_await g.loop(0x00280B10u);
                } else {
                    g.cycles(5);  // el original separa ademas los ids desde 38, sin ninguna diferencia
                }
                g.cycles(3);
                if (!full_bar) {
                    g.cycles(2);
                    co_await g.invoke(fn::hud_set_portrait_texture_by_index_001C8170, 0x00280B24u, bar, character);
                    g.cycles(2);
                } else {
                    // Veces que resucito y cosmo.
                    g.write16(stack + kRevivalsAt, g.read16(fighter + luchador::veces_resucitado));
                    g.cycles(5);
                    co_await g.invoke(fn::hud_set_visible_pip_count_001C8F20, 0x00280B4Cu, bar, stack + kRevivalsAt);
                    const std::uint32_t cosmo_level = g.read16(fighter + luchador::estado_nivel_cosmo);
                    g.cycles(3);
                    const Float cosmo = (co_await g.invoke(fn::fighter_status_effective_cosmo_002B4520, 0x00280B58u, status)).f0;
                    g.write_float(stack + kCosmoAt, cosmo);
                    g.cycles(5);
                    co_await g.invoke(fn::pass_word_001C8FD0, 0x00280B6Cu, bar, stack + kCosmoAt, cosmo_level);

                    // Medidor: lo ganado se muestra creciendo y, cuando vence la espera, se suma de una vez.
                    g.cycles(2);
                    const Float pending = (co_await g.invoke(fn::fighter_status_get_pending_gauge_002B42F0, 0x00280B74u, status)).f0;
                    const std::uint32_t growing = g.read32(bar + barra_vida_hud_2::medidor_creciente);
                    g.cycles(3);
                    if (growing != 0u) {
                        g.cycles(2);
                        g.write_float(growing + kGrowingValue, pending);
                    }
                    g.cycles(3);
                    const std::uint64_t wait_over = co_await g.invoke(fn::hud_gauge_drain_pending_amount_002B4270, 0x00280C74u, status, g.read_float(fighter + luchador::dt));
                    g.cycles(2);
                    if (wait_over == 0u) {
                        co_await g.loop(0x00280BD8u);
                    } else {
                        g.cycles(2);
                        co_await g.loop(0x00280B88u);
                        Float stage_factor = clean::kOne;
                        const std::uint32_t stage = g.read32(combat + combate::escenario);
                        g.cycles(5);
                        if (stage != 0u) {
                            g.cycles(2);
                            stage_factor = (co_await g.invoke(fn::gauge_factor_by_stage_002B38A0, 0x00280BA4u, g.read16(stage + tarea_escenario::id_escenario))).f0;
                            g.cycles(1);
                        }
                        g.cycles(2);
                        const Float gained = (co_await g.invoke(fn::fighter_status_get_pending_gauge_002B42F0, 0x00280BB0u, status)).f0;
                        g.cycles(4);
                        co_await g.invoke(fn::fighter_status_add_gauge_002B3D70, 0x00280BC0u, status, g.read16(fighter + luchador::id_personaje), g.mul(stage_factor, gained));
                        g.cycles(2);
                        co_await g.invoke(fn::hud_gauge_clear_drain_state_002B4300, 0x00280BC8u, status);
                        g.cycles(3);
                        co_await g.invoke(fn::hud_message_start_zoom_001C78A0, 0x00280BD4u, bar, c.r[gp].w[0] - gp_::mensaje_al_sumar_medidor);
                        g.cycles(1);
                    }

                    // Golpes seguidos.
                    std::uint32_t hits = g.read16(fighter + kHitsToShow);
                    g.cycles(4);
                    if (hits < hits_needed) {
                        hits = 0u;
                        g.cycles(2);
                    }
                    g.write32(stack + kHitsAt, hits);
                    const std::uint32_t flags = g.read16(bar + barra_vida_hud_2::banderas);
                    g.cycles(6);
                    if ((flags & kVisible) != 0u) g.cycles(5);
                    const bool shown = (flags & (kVisible | kHidden)) == kVisible;
                    g.cycles(2);
                    if (!shown) {
                        co_await g.loop(0x00280C40u);
                    } else {
                        g.cycles(4);
                        co_await g.loop(0x00280C28u);
                        const std::uint32_t counter = g.read32(bar + kHitCounter);
                        g.cycles(3);
                        if (counter != 0u) {
                            g.cycles(2);
                            co_await g.invoke(fn::hud_number_show_two_digits_001C96B0, 0x00280C3Cu, counter, stack + kHitsAt);
                            g.cycles(1);
                        }
                    }

                    // Big Bang Attack.
                    g.cycles(2);
                    const Float bba_clock = (co_await g.invoke(fn::bba_charge_progress_00292D20, 0x00280C48u, u32(fighter) + luchador::bba_personaje)).f0;
                    g.write_float(stack + kBbaAt, bba_clock);
                    g.cycles(5);
                    co_await g.invoke(fn::pass_word_001C8FA0, 0x00280C5Cu, bar, stack + kBbaAt, g.read16(fighter + luchador::bba_pedido));
                    g.cycles(2);
                }
            }
            g.cycles(5);
            fighter = rival;
            if (++side == kSides) break;
            co_await g.loop(0x00280A78u);
        }
        clean::leave_in_v1(c, 0u);
        g.cycles(1);
    }
    g.cycles(11);
    co_return c.r[v0].d[0];
}

// ---- El forcejeo de las escenas ----
//
// En algunas escenas (escena_cinematica_combate) los dos luchadores forcejean: grupo_sprites_combate::valor_objetivo es la barra, que empieza en el medio (0,5) y cada lado empuja
// hacia su punta. Termina cuando llega a una punta o se acaba grupo_sprites_combate::tiempo.

// duel_update_001D6720(a0 = grupo_sprites_combate): un cuadro del forcejeo. Devuelve 1 mientras sigue y 0 cuando termina. Al terminar anima el dibujo del lado que
// gano, suelta el efecto del choque y empieza a desvanecer el resto.
// MOD-HOOK: hasta donde hay que empujar: kFull (0,99) para un lado y menos de 0 para el otro. Si se acaba el tiempo gana el segundo, aunque vaya perdiendo.
// MOD-HOOK: cuanto dura: grupo_sprites_combate::tiempo; lo que se dibuja sale de duel_draw_time_left_001D6BD0.
Task duel_update_001D6720(Guest &g) {
    constexpr std::uint32_t kEndAnimation = 774u, kClashEffect = 42u;
    constexpr std::uint32_t kMakerTable = 56u, kCreateMethod = 128u, kEffectTable = 144u, kPlaceMethod = 96u;
    constexpr std::uint32_t kNodeObject = 256u, kNodeTable = 80u, kAttachMethod = 16u, kGameLayer = 12u;
    constexpr Float kFull{0x3F7D70A4u}, kBeatLength{f32(12.0f)};  // 0,99
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t group = u32(self);

    const Float step = g.read_float(dato::paso_tiempo_combate);
    g.write_float(group + grupo_sprites_combate::tiempo, g.sub(g.read_float(group + grupo_sprites_combate::tiempo), step));
    const Float beat = g.sub(g.read_float(group + grupo_sprites_combate::reloj_del_latido), step);
    g.write_float(group + grupo_sprites_combate::reloj_del_latido, beat);
    const bool beat_over = clean::less(c, beat, clean::kZero);
    g.cycles(17);
    if (beat_over) {
        g.cycles(3);
        g.write_float(group + grupo_sprites_combate::reloj_del_latido, kBeatLength);
        co_await g.loop(0x001D6764u);
    }
    g.write_float(group + grupo_sprites_combate::reloj_del_destello, g.sub(g.read_float(group + grupo_sprites_combate::reloj_del_destello), g.read_float(dato::paso_tiempo_combate)));
    g.cycles(7);
    co_await g.invoke(fn::duel_update_flash_001D6050, 0x001D6780u, self);

    const bool time_over = clean::less_or_equal(c, g.read_float(group + grupo_sprites_combate::tiempo), clean::kZero);
    g.cycles(6);
    if (!time_over) {
        const Float bar = g.read_float(group + grupo_sprites_combate::valor_objetivo);
        const bool below_full = clean::less(c, bar, kFull);
        g.cycles(8);
        if (below_full) {
            const bool empty = clean::less(c, bar, clean::kZero);
            g.cycles(3);
            if (!empty) {
                g.cycles(2);
                co_await g.invoke(fn::duel_follow_bar_001D64B0, 0x001D67CCu, self);
                g.cycles(8);
                co_return 1u;
            }
        }
    }

    // Termino.
    const bool first_side = clean::less(c, g.read_float(group + grupo_sprites_combate::valor_objetivo), clean::kZero);
    g.cycles(first_side ? 13 : 14);
    const std::uint32_t winner = g.read32(group + (first_side ? grupo_sprites_combate::modelo_primero : grupo_sprites_combate::modelo_segundo));
    co_await g.invoke(fn::select_entries_00155A50, 0x001D680Cu, winner, kEndAnimation);
    const std::uint32_t maker = g.read32(group + grupo_sprites_combate::creador_de_efectos);
    g.cycles(3);
    if (maker != 0u) {
        g.cycles(7);
        const std::uint64_t effect = co_await g.invoke(g.read32(g.read32(maker + kMakerTable) + kCreateMethod), 0x001D6834u, maker, kClashEffect, 0,
                                                       g.read32(group + grupo_sprites_combate::argumento_colocacion), 0);
        g.cycles(2);
        if (effect != 0u) {
            g.cycles(5);
            co_await g.invoke(g.read32(g.read32(effect + kEffectTable) + kPlaceMethod), 0x001D6850u, effect, group + grupo_sprites_combate::vector_colocacion);
        }
    }
    g.cycles(4);
    const std::uint32_t fading = g.read32(g.read32(g.read32(group + grupo_sprites_combate::nodo_que_se_desvanece)) + kNodeObject);
    const std::uint64_t already_gone = co_await g.invoke(fn::task_finish_state_after_2_frames_0013EE30, 0x001D6860u, fading);
    g.cycles(3);
    if (already_gone == 1u) {
        g.cycles(1);
    } else {
        g.cycles(4);
        co_await g.invoke(fn::sprite_fade_start_with_repeat_0015A210, 0x001D6898u, g.read32(group + grupo_sprites_combate::nodo_que_se_desvanece), c.r[gp].w[0] - gp_::forcejeo_desvanecer_paso,
                          c.r[gp].w[0] - gp_::forcejeo_desvanecer_veces, 1);
        g.cycles(2);
        const std::uint32_t game = u32(co_await g.invoke(fn::get_game_001363C0, 0x001D68A0u));
        const std::uint32_t node = g.read32(group + grupo_sprites_combate::nodo_que_se_desvanece);
        g.cycles(5);
        co_await g.invoke(g.read32(g.read32(node + kNodeTable) + kAttachMethod), 0x001D68B4u, node, g.read32(game + kGameLayer));
        g.cycles(2);
        co_await g.loop(0x001D6870u);
    }
    g.cycles(7);
    co_return 0u;
}

// duel_draw_time_left_001D6BD0(a0 = grupo_sprites_combate): dibuja lo que queda de tiempo como un rectangulo centrado que se achica hacia el medio.
// MOD-HOOK: el tamano de la barra de tiempo: kHalfWidth y kHalfHeight. kFullTime tiene que ser el tiempo con el que empieza el forcejeo.
Task duel_draw_time_left_001D6BD0(Guest &g) {
    constexpr Float kFullTime{f32(300.0f)}, kHalfWidth{f32(64.0f)}, kHalfHeight{f32(4.0f)};
    constexpr std::uint32_t kCorners = 160u;                       // del rectangulo: cuatro esquinas (x, y)
    constexpr std::uint32_t kRectangleTable = 8u, kRefreshMethod = 36u;
    Cpu &c = *g.c;
    const std::uint32_t group = u32(g.arg(0));
    const Float half = g.mul(kHalfWidth, g.div(g.read_float(group + grupo_sprites_combate::tiempo), kFullTime));
    const std::uint32_t corners = g.read32(g.read32(group + grupo_sprites_combate::hijo_rectangulo) + kCorners);
    const bool time_over = clean::less_or_equal(c, half, clean::kZero);
    g.cycles(14);
    if (!time_over) {
        const Float left = clean::negated(half), top = clean::negated(kHalfHeight);
        const Float values[] = {left, top, half, top, left, kHalfHeight, half, kHalfHeight};
        for (std::uint32_t i = 0; i < 8u; ++i) g.write_float(corners + 4u * i, values[i]);
        c.r[a1].d[0] = word(top.bits);  // sobra del original: no se comprobo que el metodo de abajo no lo lea
        g.cycles(27);
    } else {
        for (std::uint32_t i = 0; i < 8u; ++i) g.write_float(corners + 4u * i, clean::kZero);
        g.cycles(25);
        co_await g.loop(0x001D6C74u);
    }
    const std::uint32_t rectangle = g.read32(group + grupo_sprites_combate::hijo_rectangulo);
    g.cycles(5);
    co_await g.invoke(g.read32(g.read32(rectangle + kRectangleTable) + kRefreshMethod), 0x001D6C88u, rectangle);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// duel_play_ending_001D62F0(a0 = grupo_sprites_combate, a1 = donde esta el paso de tiempo): un cuadro del final del forcejeo. El modelo del lado que gano sigue su
// animacion, el del otro la hace al reves hasta el principio, y la camara acompania: hacia adelante si gano el primero y hacia atras si gano el segundo.
// MOD-HOOK: a que velocidad se resuelve: el paso de `step_at`. Lo da quien llama (combat_run_camera_intro_sequence_001D2980).
Task duel_play_ending_001D62F0(Guest &g) {
    constexpr std::uint32_t kModelTable = 276u, kAdvanceMethod = 220u;                  // del modelo: f12 = cuanto avanza su animacion
    constexpr std::uint32_t kMotion = 704u;                                             // del modelo: su control de movimiento
    constexpr std::uint32_t kLoaded = 28u, kLoadedCount = 16u, kCurrent = 64u;          // de ese control: los movimientos cargados (y cuantos son) y el que hace
    constexpr std::uint32_t kTime = 28u;                                                // de un movimiento: por donde va
    constexpr std::uint32_t kFirst = grupo_sprites_combate::modelo_primero, kSecond = grupo_sprites_combate::modelo_segundo;
    Cpu &c = *g.c;
    const std::uint32_t group = u32(g.arg(0));
    const std::uint64_t step_at = g.arg(1);
    const auto step = [&] { return g.read_float(step_at); };
    // El movimiento que esta haciendo, o 0.
    const auto current = [&](std::uint32_t motion) {
        if (g.read16(g.read32(motion + kLoaded) + kLoadedCount) == 0u) return 0u;
        g.cycles(3);
        return g.read32(motion + kCurrent);
    };
    const auto time_of = [&](std::uint32_t motion) {
        const std::uint32_t playing = current(motion);
        if (playing == 0u) return clean::kZero;
        g.cycles(1);
        return g.read_float(playing + kTime);
    };
    // Lo retrocede un paso. Devuelve false si le falta menos de un paso para el principio: ahi queda quieto.
    const auto rewind = [&](std::uint32_t which) {
        const std::uint32_t motion = g.read32(group + which) + kMotion;
        g.cycles(11);
        if (clean::less(c, time_of(motion), step())) return false;
        g.cycles(7);
        const Float earlier = g.sub(time_of(motion), step());
        if (const std::uint32_t playing = current(motion); playing != 0u) {
            g.write_float(playing + kTime, earlier);
            g.cycles(1);
        }
        return true;
    };
    const auto advance = [&](std::uint32_t which, std::uint32_t back, Float by) {
        const std::uint32_t model = g.read32(group + which);
        return g.invoke(g.read32(g.read32(model + kModelTable) + kAdvanceMethod), back, model, by);
    };

    const bool second_won = !clean::less(c, g.read_float(group + grupo_sprites_combate::valor_objetivo), clean::kOne);
    g.cycles(11);
    if (second_won) {
        if (rewind(kFirst)) {
            g.cycles(6);
            co_await advance(kFirst, 0x001D63ACu, clean::kZero);  // para que tome el tiempo nuevo
        }
        g.cycles(5);
        co_await advance(kSecond, 0x001D63C0u, step());
        const std::uint32_t backwards = c.r[sp].w[0] + 60u;
        g.write_float(backwards, clean::negated(step()));
        g.cycles(7);
        co_await g.invoke(fn::camera_rig_advance_animation_001588C0, 0x001D63DCu, g.read32(group + grupo_sprites_combate::camara) + camara::controlador, backwards);
    } else {
        g.cycles(5);
        co_await advance(kFirst, 0x001D63F8u, step());
        if (rewind(kSecond)) {
            g.cycles(6);
            co_await advance(kSecond, 0x001D6488u, clean::kZero);
        }
        g.cycles(4);
        co_await g.invoke(fn::camera_rig_advance_animation_001588C0, 0x001D6498u, g.read32(group + grupo_sprites_combate::camara) + camara::controlador, step_at);
        g.cycles(2);
        co_await g.loop(0x001D63DCu);
    }
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// ---- La lista de tecnicas de la pausa ----
//
// Una tarea (partida::lista_de_tecnicas, la crea match_open_technique_list_0027A770) que pide el archivo del personaje, BATTLE\SKILLLISTnn.BIN, arma con el una
// lista que se recorre con el mando y la suelta al cerrarla (fighter_update_release_members_by_state_003B2BF0).

constexpr std::uint32_t kListReady = 0u, kListStep = 60u, kListWindow = 64u, kListCharacter = 70u, kListPad = 72u;  // de esa tarea
constexpr std::uint32_t kListRequest = 76u, kListBuffer = 80u, kListTexts = 84u, kListMenu = 88u;
constexpr std::uint32_t kEntriesPerRow = 3u;

// Que texto del archivo va en cada entrada: cada tecnica ocupa tres renglones, el nombre, como se hace y uno vacio (el texto 0). El 1 y el 2 son de la primera, el 3 y el 4 de la
// segunda...
std::uint32_t technique_text(Guest &g, std::uint32_t entry) {
    constexpr std::uint32_t kName = 0u, kHowTo = 1u, kEmptyText = 0u;
    Cpu &c = *g.c;
    mmi::div(c, 0, entry, kEntriesPerRow);  // deja el resto y el cociente en hi y lo, como el original
    const std::uint32_t row = entry / kEntriesPerRow, part = entry % kEntriesPerRow;
    g.cycles(8);
    if (part == kHowTo) {
        g.cycles(10);
        return 2u * row + 2u;
    }
    g.cycles(2);
    if (part == kName) {
        g.cycles(11);
        return 2u * row + 1u;
    }
    g.cycles(2);
    return kEmptyText;
}

// combat_step_file_load_state_machine_003B27A0(a0 = la tarea): los dos pasos hasta que la lista esta lista: pedir el archivo; y, cuando llega, armar un texto por entrada en el idioma
// elegido y crear la lista en el medio de la pantalla. Deja un 1 en kListReady.
// MOD-HOOK: que archivo usa cada personaje: dato::archivos_lista_tecnicas, por su id de base (una variante usa la del original).
// MOD-HOOK: cuantos renglones se ven (kVisibleEntries) y cuantos baja cada pulsacion (kEntriesPerRow, una tecnica entera). Como se reparten los textos: technique_text.
Task combat_step_file_load_state_machine_003B27A0(Guest &g) {
    constexpr std::uint32_t kAskFile = 0u, kBuildList = 1u;  // kListStep
    constexpr std::uint32_t kRequestBytes = 20u, kAskMethod = 12u, kReadMethod = 20u, kBusyMethod = 24u, kSizeMethod = 32u;  // de peticion_archivo
    // En la pila: un lector de paquetes (los campos de una peticion_archivo y, a continuacion, lo que lee del encabezado), donde va la lista y un puntero a los textos de un idioma.
    constexpr std::uint32_t kReader = 128u, kReaderOffsets = kReader + 20u, kReaderBase = kReader + 24u, kPlace = 176u, kLanguageTexts = 204u;
    constexpr std::uint32_t kMenuBytes = 188u, kMenuTable = 0x004C9830u, kMenuTables[] = {56u, 20u, 36u, 72u}, kMenuTableAt[] = {0u, 8u, 20u, 80u};
    constexpr std::uint32_t kMenuKind = 10u, kMenuStyle = 2u, kVisibleEntries = 8u, kPlaceMethod = 128u;
    constexpr Float kInFront{f32(10.0f)};
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t task = u32(self);
    const auto field = [&](std::uint32_t offset) { return g.read32(task + offset); };
    const auto method = [&](std::uint32_t object, std::uint32_t table, std::uint32_t offset) { return g.read32(g.read32(object + table) + offset); };
    const auto request_method = [&](std::uint32_t offset) { return method(field(kListRequest), peticion_archivo::tabla_virtual, offset); };

    const std::uint32_t step = g.read16(task + kListStep);
    g.cycles(14);
    if (step == kAskFile) {
        g.cycles(4);
        const std::uint64_t request = co_await g.invoke(fn::operator_new_00100590, 0x003B27F0u, kRequestBytes);
        g.cycles(2);
        if (request != 0u) {
            g.cycles(2);
            co_await g.invoke(fn::file_request_construct_00154D40, 0x003B2800u, request);
        }
        g.write32(task + kListRequest, u32(request));
        g.cycles(11);
        co_await g.invoke(request_method(kAskMethod), 0x003B282Cu, field(kListRequest), g.read32(dato::archivos_lista_tecnicas + 4u * g.read16(task + kListCharacter)));
        g.cycles(5);
        const std::uint64_t size = co_await g.invoke(request_method(kSizeMethod), 0x003B2840u, field(kListRequest));
        g.cycles(2);
        const std::uint64_t buffer = co_await g.invoke(fn::operator_new_array_00100480, 0x003B2848u, size);
        g.write32(task + kListBuffer, u32(buffer));
        g.cycles(8);
        co_await g.invoke(request_method(kReadMethod), 0x003B2868u, field(kListRequest), field(kListBuffer), 0, 0);
        const std::uint32_t next = g.read16(task + kListStep) + 1u;
        clean::leave_in_v1(c, next);
        g.write16(task + kListStep, next);
        g.cycles(15);
        co_return c.r[v0].d[0];
    }
    if (step != kBuildList) {
        clean::leave_in_v1(c, 1u);
        g.cycles(15);
        co_return c.r[v0].d[0];
    }

    g.cycles(5);
    const std::uint64_t answer = co_await g.invoke(request_method(kBusyMethod), 0x003B288Cu, field(kListRequest));
    const std::uint64_t busy = answer & 0xFFu;
    g.cycles(3);
    if (busy != 0u) {
        clean::leave_in_v1(c, busy);
        g.cycles(10);
        co_return answer;
    }

    // El archivo trae los textos en todos los idiomas.
    g.cycles(2);
    const std::uint64_t texts = co_await g.invoke(fn::operator_new_00100590, 0x003B28A0u, 4);
    g.cycles(2);
    if (texts != 0u) {
        g.write32(texts, field(kListBuffer));
        g.cycles(3);
        co_await g.loop(0x003B28A8u);
    }
    g.write32(task + kListTexts, u32(texts));
    std::uint32_t language = g.read16(c.r[gp].w[0] - gp_::idioma_textos);
    const std::uint32_t frame = c.r[sp].w[0], reader = frame + kReader;
    g.cycles(5);
    co_await g.invoke(fn::file_request_construct_00154D40, 0x003B28BCu, reader);
    g.write32(reader + peticion_archivo::tabla_virtual, dato::tv_peticion_archivo);
    for (const std::uint32_t at : {20u, 24u, 28u, 32u}) g.write32(reader + at, 0u);
    g.cycles(12);
    co_await g.invoke(fn::request_bind_header_00153FE0, 0x003B28ECu, reader, g.read32(texts));
    const std::uint32_t own_texts = g.read32(frame + kReaderBase) + g.read32(g.read32(frame + kReaderOffsets) + 4u * language);
    g.cycles(13);
    g.write32(reader + peticion_archivo::tabla_virtual, dato::tv_peticion_archivo);
    co_await g.invoke(fn::clear_fields_then_154ca0_00154110, 0x003B2B74u, reader);
    g.cycles(3);
    co_await g.invoke(fn::file_request_destruct_00154CD0, 0x003B2B80u, reader, 0);
    const std::int32_t text_count = i32(g.read16(own_texts));
    g.cycles(2);
    co_await g.loop(0x003B2910u);

    // El texto 0 no es de ninguna tecnica; los demas van de a dos.
    g.cycles(text_count == 0 ? 5 : 3);
    const std::uint32_t entries = (kEntriesPerRow * u32((text_count - 1) / 2)) & 0xFFFFu;
    g.cycles(7);
    const std::uint64_t list = co_await g.invoke(fn::operator_new_array_00100480, 0x003B2940u, 4u * (entries + 1u));
    g.cycles(4);
    if (entries != 0u) {
        for (std::uint32_t entry = 0;;) {
            const std::uint32_t text = technique_text(g, entry);
            const std::uint32_t file = field(kListTexts), by_language = frame + kLanguageTexts;
            language = g.read16(c.r[gp].w[0] - gp_::idioma_textos);
            g.cycles(5);
            co_await g.invoke(fn::file_request_entry_002219F0, 0x003B29ECu, file, language);
            g.cycles(3);
            co_await g.invoke(fn::file_request_entry_002219F0, 0x003B29F8u, file, language);
            g.cycles(3);
            const std::uint64_t of_language = co_await g.invoke(fn::file_request_entry_00221930, 0x003B2A04u, file, language);
            g.cycles(3);
            co_await g.invoke(fn::set_word_at_0_return_self_00221920, 0x003B2A10u, by_language, of_language);
            g.cycles(3);
            const std::uint64_t address = co_await g.invoke(fn::u16_table_entry_offset_address_00221900, 0x003B2A1Cu, by_language, text);
            g.write32(list + 4u * entry, u32(address));
            g.cycles(8);
            if (++entry == entries) break;
            co_await g.loop(0x003B2950u);
        }
        g.cycles(1);
    }
    g.write32(list + 4u * entries - 4u, 0u);  // el ultimo renglon vacio hace de final de la lista; sin tecnicas escribe justo antes de ella

    // La lista, delante de lo demas y en el medio de la pantalla.
    g.cycles(5);
    const std::uint64_t created = co_await g.invoke(fn::operator_new_00100590, 0x003B2A54u, kMenuBytes);
    g.cycles(2);
    if (created != 0u) {
        g.cycles(2);
        co_await g.invoke(fn::construct_00258030, 0x003B2B90u, created);
        for (std::uint32_t i = 0; i < 4u; ++i) g.write32(created + kMenuTables[i], kMenuTable + kMenuTableAt[i]);
        g.cycles(13);
        co_await g.loop(0x003B2A5Cu);
    }
    g.write32(task + kListMenu, u32(created));
    const auto menu = [&] { return field(kListMenu); };
    g.cycles(6);
    co_await g.invoke(fn::set_u16_120_and_optional_124_128_00258D20, 0x003B2A74u, menu(), kMenuKind, 0, 0);
    g.cycles(8);
    co_await g.invoke(fn::menu_list_construct_00255B20, 0x003B2A94u, menu(), list, kMenuStyle, i32(i16(g.read16(task + kListPad))), 0, kVisibleEntries, field(kListWindow));
    clean::store_origin(frame + kPlace);
    g.write_float(frame + kPlace + 8u, g.add(kInFront, g.read_float(dato::profundidad_base_menos_cien)));
    g.cycles(15);
    co_await g.invoke(method(menu(), lista_menu::tabla_virtual, kPlaceMethod), 0x003B2AD0u, menu(), frame + kPlace);
    g.cycles(2);
    const std::uint64_t across = co_await g.invoke(fn::get_word_108_112_by_mode_0025A180, 0x003B2AD8u, menu());
    g.cycles(2);
    if (across != 0u) {
        g.cycles(2);
        co_await g.invoke(fn::center_window_horizontally_0025C320, 0x003B2AE8u, across);
    }
    g.cycles(2);
    const std::uint64_t down = co_await g.invoke(fn::get_word_108_112_by_mode_0025A180, 0x003B2AF0u, menu());
    g.cycles(2);
    if (down != 0u) {
        g.cycles(2);
        co_await g.invoke(fn::center_window_vertically_0025C270, 0x003B2B00u, down);
    }
    g.cycles(4);
    co_await g.invoke(fn::menu_list_set_cursor_index_00138900, 0x003B2B10u, menu() + lista_menu::total_filas, 0);
    g.write16(menu() + lista_menu::filas_por_pulsacion, kEntriesPerRow);
    g.cycles(4);
    const std::uint32_t game = u32(co_await g.invoke(fn::get_game_001363C0, 0x003B2B20u));
    std::uint32_t camera_tasks = g.read32(game + juego::camara_principal);
    g.cycles(5);
    if (camera_tasks != 0u) {
        camera_tasks += camara::gestor_tareas;
        g.cycles(1);
    }
    co_await g.invoke(fn::set_state_2_then_methods_0025A0F0, 0x003B2B38u, menu(), camera_tasks);
    g.cycles(2);
    co_await g.invoke(fn::operator_delete_array_00100380, 0x003B2B40u, list);
    clean::leave_in_v1(c, 1u);
    g.write16(task + kListReady, 1u);
    g.write16(task + kListStep, kAskFile);
    g.cycles(14);
    co_return c.r[v0].d[0];
}

// ---- Mostrar, esconder y soltar ----

// De cada elemento del HUD (las barras y el reloj): sus banderas. Mostrarlo prende una y apaga la otra; esconderlo, al reves.
constexpr std::uint32_t kElementFlags = 66u, kElementShown = 0x10u, kElementHidden = 0x20u;

// hud_show_002924D0(a0 = hud_reloj_y_barras): muestra el reloj, los mensajes y las dos barras en la camara de la pelea. Es el metodo +60 de dato::tv_hud_reloj_y_barras.
// MOD-HOOK: una pelea sin reloj en pantalla: aca, no mostrar hud_reloj_y_barras::reloj (el tiempo corre igual).
Task hud_show_002924D0(Guest &g) {
    constexpr std::uint32_t kMessageCamera = 76u;
    Cpu &c = *g.c;
    const std::uint32_t hud = u32(g.arg(0));
    const auto camera = [&] { return g.read32(clean::current_combat(c) + combate::camara_vista); };

    g.cycles(8);
    co_await g.invoke(fn::hud_elements_submit_with_flag_mask_001C6C40, 0x002924F0u, g.read32(hud + hud_reloj_y_barras::reloj), camera());
    const std::uint32_t clock = g.read32(hud + hud_reloj_y_barras::reloj);
    g.write16(clock + kElementFlags, g.read16(clock + kElementFlags) | kElementShown);
    g.write16(clock + kElementFlags, g.read16(clock + kElementFlags) & ~kElementHidden);
    g.write32(g.read32(hud + hud_reloj_y_barras::mensaje) + kMessageCamera, camera());
    g.cycles(15);
    co_await g.invoke(fn::hud_elements_show_all_001C8B30, 0x0029252Cu, g.read32(hud + hud_reloj_y_barras::barra_vida_1), camera());
    g.cycles(4);
    co_await g.invoke(fn::hud_elements_show_all_001C8B30, 0x0029253Cu, g.read32(hud + hud_reloj_y_barras::barra_vida_2), camera());
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// hud_hide_00292490(a0 = hud_reloj_y_barras): los saca de la pantalla. Es el metodo +64.
Task hud_hide_00292490(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t hud = u32(g.arg(0));

    g.cycles(6);
    co_await g.invoke(fn::forward_if_member_88_001C7660, 0x002924A8u, g.read32(hud + hud_reloj_y_barras::mensaje));
    g.cycles(2);
    co_await g.invoke(fn::hud_elements_call_method_44_001C6BE0, 0x002924B0u, g.read32(hud + hud_reloj_y_barras::reloj));
    g.cycles(2);
    co_await g.invoke(fn::hud_elements_hide_all_001C8950, 0x002924B8u, g.read32(hud + hud_reloj_y_barras::barra_vida_1));
    g.cycles(2);
    co_await g.invoke(fn::hud_elements_hide_all_001C8950, 0x002924C0u, g.read32(hud + hud_reloj_y_barras::barra_vida_2));
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// hud_is_ready_002923E0(a0 = hud_reloj_y_barras): 1 si ya estan los mensajes, el reloj y las barras. La primera barra no cuenta si ese lado no tiene luchador. Es el
// metodo +68. Pregunta en orden y no sigue despues del primero que falta.
Task hud_is_ready_002923E0(Guest &g) {
    const std::uint32_t hud = u32(g.arg(0));
    const auto yes = [](std::uint64_t answer) { return (answer & 0xFFu) != 0u; };

    g.cycles(6);
    const bool messages = yes(co_await g.invoke(fn::hud_message_wait_voice_and_release_001C7560, 0x002923F8u, g.read32(hud + hud_reloj_y_barras::mensaje)));
    g.cycles(5);
    if (!messages) {
        g.cycles(4);
        co_return 0u;
    }
    const bool clock = yes(co_await g.invoke(fn::hud_elements_check_all_ready_001C6B60, 0x00292414u, g.read32(hud + hud_reloj_y_barras::reloj)));
    g.cycles(3);
    if (!clock) {
        g.cycles(5);
        co_return 0u;
    }
    const bool has_first = g.read16(hud + kHudCharacter1) != kNoCharacter;
    g.cycles(4);
    if (has_first) {
        g.cycles(2);
        const bool first = yes(co_await g.invoke(fn::hud_all_elements_check_ready_001C8770, 0x00292438u, g.read32(hud + hud_reloj_y_barras::barra_vida_1)));
        g.cycles(3);
        if (!first) {
            g.cycles(6);
            co_return 0u;
        }
    }
    g.cycles(2);
    const bool second = yes(co_await g.invoke(fn::hud_all_elements_check_ready_001C8770, 0x00292454u, g.read32(hud + hud_reloj_y_barras::barra_vida_2)));
    g.cycles(9);
    co_return second ? 1u : 0u;
}

// hud_construct_00292760(a0 = hud_reloj_y_barras): recien creado, sin nada adentro. Los archivos se piden despues (hud_construct_gauge_loader_task_00292550). Devuelve a0.
Task hud_construct_00292760(Guest &g) {
    constexpr std::uint32_t kTaskPriority = 1536u;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t hud = u32(self);

    g.cycles(6);
    co_await g.invoke(fn::task_construct_00136ED0, 0x00292778u, self, kTaskPriority);
    g.write32(hud + hud_reloj_y_barras::tabla_virtual, dato::tv_hud_reloj_y_barras_en_56);
    g.write32(hud + hud_reloj_y_barras::tabla_virtual_secundaria, dato::tv_hud_reloj_y_barras_en_20);
    g.write32(hud + hud_reloj_y_barras::tabla_virtual_terciaria, dato::tv_hud_reloj_y_barras);
    for (const std::uint32_t member : {hud_reloj_y_barras::par_texturas, hud_reloj_y_barras::carga_archivos, hud_reloj_y_barras::barra_vida_1, hud_reloj_y_barras::barra_vida_2,
                                       hud_reloj_y_barras::reloj, hud_reloj_y_barras::mensaje})
        g.write32(hud + member, 0u);
    g.write8(hud + hud_reloj_y_barras::texturas_prestadas, 0u);
    g.write_float(hud + hud_reloj_y_barras::valor_barra_1, kFirstLife);
    g.write_float(hud + hud_reloj_y_barras::valor_barra_2, kFirstLife);
    clean::leave_in_v1(*g.c, kFirstLife.bits);
    g.cycles(24);
    co_return self;
}

// hud_release_members_00292670(a0 = hud_reloj_y_barras): destruye todo lo que creo y deja los punteros en 0. Las texturas prestadas no son suyas: no las toca.
// MOD-HOOK: un objeto nuevo del HUD se destruye aca: una fila mas en kMembers.
Task hud_release_members_00292670(Guest &g) {
    constexpr std::uint32_t kFreeMemory = 1u;
    // Donde esta cada uno, donde guarda su tabla virtual, cual de sus metodos es el destructor, el punto de retorno del original y lo que tarda en mirarlo.
    struct Member {
        std::uint32_t field, table, destroy, back;
        int cycles;
    };
    static constexpr Member kMembers[] = {{hud_reloj_y_barras::par_texturas, 12u, 8u, 0x002926A4u, 3},   {hud_reloj_y_barras::carga_archivos, 16u, 8u, 0x002926C8u, 5},
                                          {hud_reloj_y_barras::barra_vida_1, 56u, 44u, 0x002926E8u, 4},  {hud_reloj_y_barras::barra_vida_2, 56u, 44u, 0x00292708u, 4},
                                          {hud_reloj_y_barras::reloj, 56u, 44u, 0x00292728u, 4},         {hud_reloj_y_barras::mensaje, 56u, 44u, 0x00292748u, 4}};
    Cpu &c = *g.c;
    const std::uint32_t hud = u32(g.arg(0));

    const std::uint32_t lent_textures = g.read8(hud + hud_reloj_y_barras::texturas_prestadas);
    clean::leave_in_v1(c, lent_textures);
    g.cycles(6);
    for (const Member &member : kMembers) {
        const bool lent = member.field == hud_reloj_y_barras::par_texturas && lent_textures != 0u;
        if (!lent) {
            const std::uint32_t object = g.read32(hud + member.field);
            g.cycles(member.cycles);
            if (object != 0u) {
                g.cycles(4);
                co_await g.invoke(g.read32(g.read32(object + member.table) + member.destroy), member.back, object, kFreeMemory);
            }
        }
        g.write32(hud + member.field, 0u);
        if (member.field == hud_reloj_y_barras::par_texturas) g.write8(hud + hud_reloj_y_barras::texturas_prestadas, 0u);
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// hud_file_loader_destroy_002920D0(a0 = la tarea que pide los archivos, a1 = positivo, 16 bits, para liberar tambien su memoria): su destructor. Suelta los archivos.
// Devuelve a0.
Task hud_file_loader_destroy_002920D0(Guest &g) {
    constexpr std::uint32_t kDestroyFile = 0x001C5E60u;  // el destructor de cada archivo de la lista
    const std::uint64_t self = g.arg(0);
    const std::uint32_t loader = u32(self);
    const bool free_memory = i16(g.arg(1)) > 0;

    g.cycles(7);
    if (self != 0u) {
        g.write32(loader + kLoaderTable, dato::tv_carga_archivos_hud);
        g.cycles(7);
        co_await g.invoke(fn::destroy_new_array_00101F90, 0x00292108u, g.read32(loader + kLoaderFiles), kDestroyFile);
        g.write32(loader + kLoaderFiles, 0u);
        g.cycles(4);
        if (free_memory) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, 0x00292120u, self);
        }
    }
    g.cycles(6);
    co_return self;
}

// ---- La vida de la tarea de la lista de tecnicas ----

// Lo que creo, en el orden en que se suelta, y como: los objetos, con el metodo destructor de su tabla virtual; la memoria suelta, con la funcion que la devuelve.
struct ListPart {
    std::uint32_t field, table, destroy;
};
constexpr std::uint32_t kPlainMemory = 0u, kListWindowLent = 68u, kListFreeMemory = 1u;  // ListPart::table; de la tarea, std::uint8_t: la ventana es de otro
constexpr ListPart kListParts[] = {{kListRequest, 16u, 8u},
                                   {kListBuffer, kPlainMemory, fn::operator_delete_array_00100380},
                                   {kListTexts, kPlainMemory, fn::operator_delete_00100400},
                                   {kListMenu, 56u, 44u}};
std::uint32_t list_destructor(Guest &g, const ListPart &part, std::uint32_t object) {
    return part.table == kPlainMemory ? part.destroy : g.read32(g.read32(object + part.table) + part.destroy);
}
constexpr ListPart kListWindowPart{kListWindow, 12u, 8u};

// technique_list_construct_003B2DE0(a0 = donde): recien creada, sin nada adentro. Devuelve a0.
Task technique_list_construct_003B2DE0(Guest &g) {
    constexpr std::uint32_t kTaskPriority = 1536u;
    const std::uint64_t self = g.arg(0);

    g.cycles(6);
    co_await g.invoke(fn::task_construct_00136ED0, 0x003B2DF8u, self, kTaskPriority);
    clean::set_task_tables(g, self, dato::tv_capa_de_pantalla);
    g.write16(self + kListStep, 0u);
    clean::set_task_tables(g, self, dato::tv_lista_de_tecnicas);
    for (const std::uint32_t member : {kListWindow, kListRequest, kListBuffer, kListTexts, kListMenu}) g.write32(self + member, 0u);
    clean::leave_in_v1(*g.c, word(dato::tv_lista_de_tecnicas + 20u));
    g.cycles(29);
    co_return self;
}

// technique_list_update_003B2BF0(a0 = tarea): un cuadro. Mientras no esta lista sigue cargando (combat_step_file_load_state_machine_003B27A0); despues le pregunta al menu si ya lo cerraron
// y, si es asi, suelta todo y se borra.
Task technique_list_update_003B2BF0(Guest &g) {
    constexpr std::uint32_t kIsClosedMethod = 120u, kMenuTable = 56u;
    static constexpr std::uint32_t kBacks[] = {0x003B2C88u, 0x003B2C94u, 0x003B2CA0u, 0x003B2CC0u};  // en el orden de kListParts
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t task = u32(self);

    const std::uint32_t ready = g.read16(task + kListReady);
    g.cycles(7);
    if (ready != 1u) {
        g.cycles(ready != 0u ? 6 : 5);
        co_await g.invoke(fn::combat_step_file_load_state_machine_003B27A0, 0x003B2CE0u, self);
        g.cycles(2);
        co_await g.loop(0x003B2CCCu);
        g.cycles(5);
        co_return c.r[v0].d[0];
    }
    const std::uint32_t menu = g.read32(task + kListMenu);
    g.cycles(5);
    const std::uint64_t closed = co_await g.invoke(g.read32(g.read32(menu + kMenuTable) + kIsClosedMethod), 0x003B2C30u, menu);
    g.cycles(2);
    if (closed == 0u) {
        g.cycles(4);
        co_return closed;
    }

    const std::uint32_t window = g.read32(task + kListWindow);
    g.cycles(3);
    if (window != 0u) {
        const bool lent = g.read8(task + kListWindowLent) != 0u;
        g.cycles(3);
        if (!lent) {
            g.cycles(6);
            co_await g.invoke(list_destructor(g, kListWindowPart, window), 0x003B2C68u, window, kListFreeMemory);
        }
    }
    g.write32(task + kListWindow, 0u);
    for (std::size_t index = 0u; index < std::size(kListParts); ++index) {
        const ListPart &part = kListParts[index];
        const std::uint32_t object = g.read32(task + part.field);
        const bool plain = part.table == kPlainMemory;
        g.cycles(plain ? 3 : object != 0u ? 8 : 4);
        if (plain || object != 0u) co_await g.invoke(list_destructor(g, part, object), kBacks[index], object, kListFreeMemory);
        g.write32(task + part.field, 0u);
    }
    g.cycles(3);
    co_await g.invoke(fn::call_136980_if_set_then_136cf0_00136940, 0x003B2CCCu, self);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// technique_list_release_members_003B2D00(a0 = tarea): suelta todo lo que creo y deja los punteros en 0. La ventana prestada no es suya: no la toca. La llama el destructor.
Task technique_list_release_members_003B2D00(Guest &g) {
    static constexpr std::uint32_t kBacks[] = {0x003B2D60u, 0x003B2D6Cu, 0x003B2D78u, 0x003B2D98u};  // en el orden de kListParts
    Cpu &c = *g.c;
    const std::uint32_t task = u32(g.arg(0));

    const std::uint32_t window = g.read32(task + kListWindow);
    g.cycles(7);
    if (window != 0u) {
        const bool lent = g.read8(task + kListWindowLent) != 0u;
        g.cycles(3);
        if (!lent) {
            g.cycles(6);
            co_await g.invoke(list_destructor(g, kListWindowPart, window), 0x003B2D40u, window, kListFreeMemory);
        }
    }
    g.write32(task + kListWindow, 0u);
    for (std::size_t index = 0u; index < std::size(kListParts); ++index) {
        const ListPart &part = kListParts[index];
        const std::uint32_t object = g.read32(task + part.field);
        const bool plain = part.table == kPlainMemory;
        g.cycles(plain ? 3 : object != 0u ? 8 : 4);
        if (plain || object != 0u) co_await g.invoke(list_destructor(g, part, object), kBacks[index], object, kListFreeMemory);
        g.write32(task + part.field, 0u);
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

}  // namespace
