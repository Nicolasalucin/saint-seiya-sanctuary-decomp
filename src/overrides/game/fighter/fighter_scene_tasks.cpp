// fighter: objetos que entran y salen de una escena 3D, esconder el modelo de un luchador, y el objeto de historia del luchador activo, en C++ comun (etapa 4). Lo
// incluye overrides.cpp.
//
// Como leer estas funciones: el comienzo de fighter_damage_tasks.cpp.
// Comprobacion: python tools/re/etapa4_check.py 284AA0 331010 331040 283EC0 284830 1D6000

namespace {

// Lo que guarda el objeto en +0; en +12 lleva el estado de su dibujo: una palabra con el estado y otra con la capa en la que se dibuja.
constexpr std::uint32_t kDrawState = 12u, kDrawLayer = 4u;

// ---- La escena 3D ----

// object_enter_private_3d_scene_003310F0(a0 = objeto_con_sprites, a1 = mundo, a2 = escena 3D): cuelga el objeto de una escena 3D y lo anota al final de la lista de
// su capa, en ese mundo. Sin mundo usa el del juego (el de los menus); sin escena, dato::escena_3d, la de siempre. Es el metodo +20 de dato::tv_objeto_con_sprites:
// siempre hay un objeto. Lo deshace object_return_from_private_3d_scene_00331040.
// MOD-HOOK: en que lista del mundo va un objeto segun su capa (0, 1 o 2): kLayers. Se agrega siempre al final (kListCount). Que cambia en pantalla no se probo.
Task object_enter_private_3d_scene_003310F0(Guest &g) {
    // Una fila por capa: la lista del mundo y los dos puntos de retorno del original. Con otra capa el objeto no va a ninguna lista.
    struct Layer {
        std::uint32_t list, back_list, back_insert;
    };
    static constexpr Layer kLayers[] = {{1u, 0x0033118Cu, 0x0033119Cu}, {2u, 0x003311BCu, 0x003311CCu}, {0u, 0x003311ECu, 0x003311FCu}};
    constexpr std::uint32_t kGameWorld = 12u, kWorldLists = 208u, kListCount = 16u;
    Cpu &c = *g.c;
    const std::uint32_t object = u32(g.arg(0));
    std::uint64_t world = g.arg(1);
    const std::uint32_t asked_scene = u32(g.arg(2));

    const bool default_scene = asked_scene == 0u;
    g.write32(object + objeto_con_sprites::escena_3d, default_scene ? dato::escena_3d : asked_scene);
    g.cycles(default_scene ? 11 : 10);
    g.cycles(5);
    co_await g.invoke(fn::link_then_call_3189d0_002B7520, 0x00331138u, g.read32(object + objeto_con_sprites::escena_3d),
                      g.read32(object + objeto_con_sprites::puntero_nodo));
    g.cycles(2);
    if (world == 0u) {
        g.cycles(2);
        const std::uint32_t game = u32(co_await g.invoke(fn::get_game_001363C0, 0x0033121Cu));
        world = word(g.read32(game + kGameWorld));
        g.cycles(2);
        co_await g.loop(0x00331140u);
    }

    const std::uint32_t layer = g.read32(g.read32(g.read32(object) + kDrawState) + kDrawLayer);
    g.cycles(layer == 2u ? 6 : layer == 1u ? 9 : layer == 0u ? 11 : 13);
    if (layer < std::size(kLayers)) {
        const Layer &row = kLayers[layer];
        const std::uint32_t node = g.read32(object + objeto_con_sprites::puntero_nodo);
        g.cycles(6);
        const std::uint32_t entry = u32(co_await g.invoke(fn::get_array_entry_wrapping_negative_index_003219E0, row.back_list, g.read32(world + kWorldLists), row.list));
        const std::uint32_t list = g.read32(entry);
        g.cycles(4);
        co_await g.invoke(fn::pointer_array_insert_at_index_00321C40, row.back_insert, list, node, g.read32(list + kListCount));
        g.cycles(layer == 2u ? 1 : 3);
    }
    g.cycles(3);
    co_await g.invoke(fn::set_nested_state_one_at_256_00150640, 0x0033120Cu, g.read32(object + objeto_con_sprites::puntero_modelo), world,
                      g.read32(object + objeto_con_sprites::escena_3d));
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// object_return_from_private_3d_scene_00331040(a0 = objeto_con_sprites, a1 = mundo): saca el objeto de la escena 3D en la que estaba y del mundo. Sin mundo usa el del juego. Si no se
// estaba dibujando no hace nada. Es el metodo +24 de dato::tv_objeto_con_sprites, y deshace object_enter_private_3d_scene_003310F0.
Task object_return_from_private_3d_scene_00331040(Guest &g) {
    constexpr std::uint32_t kDrawing = 1u, kGameWorld = 12u;
    Cpu &c = *g.c;
    const std::uint32_t object = u32(g.arg(0));
    std::uint64_t world = g.arg(1);

    g.cycles(9);
    const std::uint64_t state = co_await g.invoke(fn::task_finish_state_after_2_frames_0013EE30, 0x00331064u, g.read32(g.read32(object) + kDrawState));
    clean::leave_in_v1(c, kDrawing);
    g.cycles(3);
    if (state != kDrawing) {
        g.cycles(5);
        co_return state;
    }
    const std::uint32_t scene = g.read32(object + objeto_con_sprites::escena_3d);
    g.cycles(3);
    if (scene != 0u) {
        g.cycles(5);
        co_await g.invoke(fn::check_321aa0_then_clear_128_002B74D0, 0x00331090u, scene, g.read32(object + objeto_con_sprites::puntero_nodo));
        g.write32(object + objeto_con_sprites::escena_3d, 0u);
        g.cycles(1);
    }
    g.cycles(2);
    if (world == 0u) {
        g.cycles(2);
        const std::uint32_t game = u32(co_await g.invoke(fn::get_game_001363C0, 0x003310CCu));
        g.cycles(2);
        world = word(g.read32(game + kGameWorld));
        co_await g.loop(0x0033109Cu);
    }
    g.cycles(5);
    co_await g.invoke(fn::list_find_first_accepted_and_apply_00319DC0, 0x003310B0u, world, g.read32(object + objeto_con_sprites::puntero_nodo));
    g.cycles(3);
    co_await g.invoke(fn::model_set_state_2_record_frame_001505F0, 0x003310BCu, g.read32(object + objeto_con_sprites::puntero_modelo), world);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// object_draw_unless_flagged_00331010(a0 = objeto_con_sprites): manda a dibujar lo que muestra el objeto, salvo que su estado tenga prendido kNotDrawn. Es el metodo +32 de
// dato::tv_objeto_con_sprites.
Task object_draw_unless_flagged_00331010(Guest &g) {
    constexpr std::uint32_t kNotDrawn = 8u;  // std::uint8_t, de lo que hay en kDrawState; no se sabe quien lo prende
    Cpu &c = *g.c;
    const std::uint32_t drawing = g.read32(g.arg(0)), skip = g.read8(g.read32(drawing + kDrawState) + kNotDrawn);

    clean::leave_in_v1(c, skip);
    g.cycles(7);
    if (skip == 0u) {
        g.cycles(2);
        co_await g.invoke(fn::sprite_append_draw_packet_when_ready_0014BAE0, 0x00331034u, drawing);
    }
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// combat_check_state_is_idle_or_3_001D4100(a0 = objeto_con_sprites): 1 si el objeto no se esta dibujando, asi que ya se puede soltar: nunca entro a una escena
// (kNeverEntered) o salio hace al menos dos cuadros (kLeft). Es el metodo +28 de dato::tv_objeto_con_sprites.
Task combat_check_state_is_idle_or_3_001D4100(Guest &g) {
    constexpr std::uint32_t kNeverEntered = 0u, kLeft = 3u;
    Cpu &c = *g.c;
    const std::uint32_t draw_state = g.read32(g.read32(g.arg(0)) + kDrawState);
    g.cycles(7);
    const std::uint64_t state = co_await g.invoke(fn::task_finish_state_after_2_frames_0013EE30, 0x001D411Cu, draw_state);
    clean::leave_in_v1(c, kLeft);
    const bool free = state == kLeft || state == kNeverEntered;
    g.cycles(state == kLeft ? 9 : 11);
    co_return free ? 1u : 0u;
}

// ---- Cerrar la lista de tecnicas (partida::lista_de_tecnicas) ----

constexpr std::uint32_t kTaskState = 48u, kTaskTable = 56u;  // campos de cualquier tarea
constexpr std::uint32_t kFreeMemory = 1u;                    // segundo argumento de un destructor: ademas, liberar la memoria

// match_close_technique_list_0027A640(a0 = partida): destruye la lista de tecnicas si ya termino (kFinished). Devuelve 1 si no queda ninguna y 0 si hay que volver a probar.
// La crea match_open_technique_list_0027A770.
Task match_close_technique_list_0027A640(Guest &g) {
    constexpr std::uint32_t kFinished = 4u, kDestroy = 44u;  // el metodo es destroy_task_after_file_step_cleanup_0027A6C0
    const std::uint32_t match = u32(g.arg(0));
    const std::uint32_t object = g.read32(match + partida::lista_de_tecnicas);
    g.cycles(9);
    if (object != 0u) {
        const bool finished = g.read32(object + kTaskState) == kFinished;
        g.cycles(7);
        if (!finished) {
            co_await g.loop(0x0027A694u);
            g.cycles(7);
            co_return 0u;
        }
        g.cycles(4);
        co_await g.invoke(g.read32(g.read32(object + kTaskTable) + kDestroy), 0x0027A690u, object, kFreeMemory);
        g.write32(match + partida::lista_de_tecnicas, 0u);
        g.cycles(1);
    }
    g.cycles(7);
    co_return 1u;
}

// destroy_task_after_file_step_cleanup_0027A6C0(a0 = objeto, a1 = kFreeMemory o 0): su destructor. Suelta lo que cargo, destruye la tarea y, si a1 es positivo (16
// bits), libera la memoria. Devuelve a0.
Task destroy_task_after_file_step_cleanup_0027A6C0(Guest &g) {
    const std::uint64_t object = g.arg(0);
    const bool free_memory = i16(g.arg(1)) > 0;
    g.cycles(7);
    if (object != 0u) {
        clean::set_task_tables(g, object, dato::tv_lista_de_tecnicas);
        g.cycles(10);
        co_await g.invoke(fn::technique_list_release_members_003B2D00, 0x0027A704u, object);
        clean::set_task_tables(g, object, dato::tv_capa_de_pantalla);
        g.cycles(14);
        co_await g.invoke(fn::task_destruct_00136DC0, 0x0027A73Cu, object, 0);
        g.cycles(4);
        if (free_memory) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, 0x0027A754u, object);
        }
    }
    g.cycles(6);
    co_return object;
}

// ---- Una pieza del escenario, dos destructores y una pregunta ----

// stage_piece_construct_00284AA0(a0 = donde): una pieza del escenario recien creada, todavia de ningun grupo y con todos sus puntos en el origen. Devuelve a0. Los datos los
// pone stage_broken_piece_init_from_node_00284940.
Task stage_piece_construct_00284AA0(Guest &g) {
    constexpr std::uint32_t kNoGroup = 0xFFFFu, kPieceTable = 196u, kDustPlace = 96u, kPoints = 128u, kPointsEnd = 192u;  // kPoints: cuatro Vec4
    const std::uint64_t self = g.arg(0);
    const std::uint32_t piece = u32(self);

    g.write32(piece + kPieceTable, dato::tv_pieza_escenario);
    for (const std::uint32_t half : {0u, pieza_escenario_inicial::banderas}) g.write16(piece + half, 0u);
    for (const std::uint32_t field : {pieza_escenario_inicial::escenario, 8u, 12u}) g.write32(piece + field, 0u);
    g.write16(piece + pieza_escenario_inicial::id_grupo_secundario, kNoGroup);
    g.cycles(16);
    co_await g.invoke(fn::mat4_set_identity_00322CE0, 0x00284AE0u, piece + pieza_escenario_inicial::matriz_fila_0);
    clean::store_origin(piece + kDustPlace);
    g.write32(piece + efecto_piezas_rotas::efecto_de_caida, 0u);
    for (std::uint32_t point = kPoints; point < kPointsEnd; point += 16u) clean::store_origin(piece + point);
    clean::leave_in_v1(*g.c, clean::kOne.bits);
    g.cycles(27);
    co_return self;
}

// broken_piece_finish_00283EC0(a0 = efecto_piezas_rotas): da por terminada una pieza que estaba floja o cayendo, sin esperar a que llegue al piso, y suelta el efecto que la acompaniaba. A una
// entera o ya terminada no le hace nada.
Task broken_piece_finish_00283EC0(Guest &g) {
    constexpr std::uint32_t kLoose = 2u, kFalling = 3u, kGone = 4u;          // efecto_piezas_rotas::estado
    constexpr std::uint32_t kEffectTable = 144u, kStopEffect = 88u;          // del efecto: su tabla virtual y el metodo que lo corta
    Cpu &c = *g.c;
    const std::uint32_t piece = u32(g.arg(0)), state = g.read16(piece + efecto_piezas_rotas::estado);
    g.cycles(state == kFalling ? 8 : 11);
    if (state != kFalling && state != kLoose) {
        clean::leave_in_v1(c, kLoose);
        g.cycles(5);
        co_return c.r[v0].d[0];
    }
    g.write16(piece + efecto_piezas_rotas::estado, kGone);
    clean::leave_in_v1(c, kGone);
    const std::uint32_t effect = g.read32(piece + efecto_piezas_rotas::efecto_de_caida);
    g.cycles(5);
    if (effect != 0u) {
        g.cycles(5);
        co_await g.invoke(g.read32(g.read32(effect + kEffectTable) + kStopEffect), 0x00283F1Cu, effect, 1, 0);
        g.write32(piece + efecto_piezas_rotas::efecto_de_caida, 0u);
        g.cycles(1);
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// stage_piece_chain_end_00284830(a0 = pieza): la ultima de la cadena de piezas (+8 es la que sigue). El original mira siete eslabones seguidos y despues se llama a si mismo.
Task stage_piece_chain_end_00284830(Guest &g) {
    constexpr std::uint32_t kLink = 8u, kStraight = 6u;  // la que sigue, y cuantas mas mira sin llamar a nadie
    Cpu &c = *g.c;
    std::uint64_t last = g.arg(0);
    std::uint32_t next = g.read32(last + kLink);
    g.cycles(7);
    if (next == 0u) {
        g.cycles(4);
        co_return last;
    }
    last = word(next);
    std::uint32_t passed = 0u;
    for (; passed < kStraight; ++passed) {
        next = g.read32(last + kLink);
        g.cycles(3);
        if (next == 0u) break;
        last = word(next);
    }
    if (passed == kStraight) {
        next = g.read32(last + kLink);
        g.cycles(3);
        if (next != 0u) {
            last = word(next);
            g.cycles(2);
            const std::uint64_t more = co_await g.invoke(fn::list_get_link_word_at_8_00284910, 0x002848CCu, last);
            g.cycles(2);
            if (more != 0u) {
                g.cycles(2);
                const std::uint64_t link = co_await g.invoke(fn::list_get_link_word_at_8_00284910, 0x002848E4u, last);
                g.cycles(2);
                last = co_await g.invoke(fn::stage_piece_chain_end_00284830, 0x002848ECu, link);
                g.cycles(2);
                co_await g.loop(0x002848D4u);
            }
            g.cycles(2);
            co_await g.loop(0x002848A0u);
        }
    }
    clean::leave_in_v1(c, passed != 0u ? last : 0u);  // el original devuelve el ultimo pasandolo de un registro a otro
    g.cycles(static_cast<int>(passed) + 6);
    co_return last;
}

// Destructor de un objeto que no tiene nada propio que soltar: repone su tabla virtual y, si a1 es positivo (16 bits), libera la memoria. Devuelve a0.
template <std::uint32_t TableField, std::uint32_t Table, std::uint32_t Back>
Task destroy_plain_object(Guest &g) {
    const std::uint64_t object = g.arg(0);
    const bool free_memory = i16(g.arg(1)) > 0;
    g.cycles(6);
    if (object != 0u) {
        g.write32(object + TableField, Table);
        clean::leave_in_v1(*g.c, word(Table));
        g.cycles(6);
        if (free_memory) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, Back, object);
        }
    }
    g.cycles(5);
    co_return object;
}
// El reparto de los rivales de la carrera, que arma rival_director_construct_00389790, y una pieza del escenario (stage_piece_construct_00284AA0).
constexpr auto rival_director_destroy_00282FD0 = destroy_plain_object<848u, dato::tv_reparto_rivales, 0x00283008u>;
constexpr auto stage_piece_destroy_00284B50 = destroy_plain_object<196u, dato::tv_pieza_escenario, 0x00284B88u>;

// fighter_member_448_method_32_is_zero_00292860(a0 = luchador): metodo +68 del luchador: 1 si el metodo +32 del objeto que lleva en +448 contesta 0 (8 bits). No se sabe que
// pregunta.
Task fighter_member_448_method_32_is_zero_00292860(Guest &g) {
    constexpr std::uint32_t kMember = 448u, kMemberTable = 16u, kAskMethod = 32u;
    const std::uint32_t member = g.read32(g.arg(0) + kMember), ask = g.read32(g.read32(member + kMemberTable) + kAskMethod);
    g.cycles(7);
    const std::uint64_t answer = co_await g.invoke(ask, 0x0029287Cu, member);
    g.cycles(6);
    co_return (answer & 0xFFu) == 0u ? 1u : 0u;
}

// ---- El modelo de un luchador en una escena ----

// fighter_model_set_hidden_001D6000(a0 = personaje_combate_base, a1 = 1 para esconderlo, 0 para mostrarlo): el modelo de un luchador, junto con lo que creo para que lo acompanie
// (personaje_combate_base::personaje_creado). Es el metodo +184 de la tabla que lleva en +276.
Task fighter_model_set_hidden_001D6000(Guest &g) {
    constexpr std::uint32_t kCompanionTable = 168u, kSetHidden = 32u, kHidden = 8u;  // de lo que lo acompania; y std::uint8_t de la base virtual
    const std::uint32_t model = u32(g.arg(0)), companion = g.read32(model + personaje_combate_base::personaje_creado);
    const std::uint64_t hidden = g.arg(1);
    g.cycles(8);
    if (companion != 0u) {
        g.cycles(4);
        co_await g.invoke(g.read32(g.read32(companion + kCompanionTable) + kSetHidden), 0x001D6030u, companion, hidden);
    }
    const std::uint32_t base = g.read32(model + personaje_combate_base::puntero_base_virtual);
    g.write8(base + kHidden, u32(hidden));
    clean::leave_in_v1(*g.c, word(base));
    g.cycles(7);
    co_return g.c->r[v0].d[0];
}

}  // namespace
