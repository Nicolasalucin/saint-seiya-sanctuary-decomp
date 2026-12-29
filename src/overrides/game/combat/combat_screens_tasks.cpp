// combat: las pantallas que rodean al combate: la de carga con los dos luchadores, el duelo de botones, la resurreccion y la presentacion; armarlas, abrirlas y destruirlas, en C++ comun (etapa 4,
// juego original). Lo incluye overrides.cpp.
//
// Lo que hace cada una en cada cuadro esta en combat_scene_clean.cpp (LoadingScreen, PackedFileTask y el duelo).
// Como leer estas funciones: el comienzo de fighter_damage_tasks.cpp.
// Comprobacion: python tools/re/etapa4_check.py 1DAB10 1DA960 1DA730 1DADF0 1D6FB0 1D7800 1DF300 1D5900 1D5A00 1D5D50 1D6050 1D64B0 1D68D0 1D6A00 1D6AA0 1CFD00 1D3540 1D3620 1D37F0 1D42A0

namespace {

// Una parte que hay que destruir: donde esta, donde tiene su tabla virtual y el retorno. El metodo es siempre el mismo, con 1 para que ademas libere la memoria.
struct ScreenPart {
    std::uint32_t field, table, back;
};
Guest::Call destroy_screen_part(Guest &g, std::uint32_t part, ScreenPart one) {
    constexpr std::uint32_t kDestroy = 8u;
    g.cycles(4);
    return g.invoke(g.read32(g.read32(part + one.table) + kDestroy), one.back, part, 1);
}

// ---- La pantalla de carga ----

// loading_screen_construct_001DAB10(a0 = tarea_carga_de_combate): vacia. La abre loading_screen_open_001DA960. Devuelve a0.
Task loading_screen_construct_001DAB10(Guest &g) {
    constexpr std::uint32_t kPriority = 1536u, kFirst = 60u, kFirstPart = 92u, kLastPart = 116u, kParticles = 124u, kTexturePair = 76u, kSoundBank = 148u;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t screen = u32(self);
    g.cycles(6);
    co_await g.invoke(fn::task_construct_00136ED0, 0x001DAB28u, self, kPriority);
    clean::set_task_tables(g, self, dato::tv_carga_de_combate_en_56);
    clean::leave_in_v1(*g.c, dato::tv_carga_de_combate_en_56 + 20u);
    for (const std::uint32_t field : {kFirst, kFirst + 4u, tarea_carga_de_combate::tabla_escenas, kTexturePair, kParticles, tarea_carga_de_combate::fundido_pantalla, kSoundBank}) g.write32(screen + field, 0u);
    for (std::uint32_t field = kFirstPart; field <= kLastPart; field += 4u) g.write32(screen + field, 0u);
    g.cycles(28);
    co_return self;
}

// loading_screen_open_001DA960(a0 = tarea_carga_de_combate, a1 = personaje, a2 = que archivo suyo, a3 = el otro personaje, t0 = que archivo, t1 = banco de sonidos, t2 = el par de texturas
// del combate): la pantalla de carga de esos dos. Los personajes de mas arriba usan los dibujos de otro (dato::personaje_de_los_dibujos_de_carga). Si alguno no tiene, no se muestra: el avance
// queda en -1. Con t2 en 0 se hace su propio par de texturas.
// MOD-HOOK: que dibujos usa cada personaje: dato::personaje_de_los_dibujos_de_carga. Un personaje nuevo necesita que kCharacters sea mayor.
Task loading_screen_open_001DA960(Guest &g) {
    constexpr std::uint32_t kCharacters = 29u, kNoPictures = 0xFFFFu, kTextureSide = 256u, kPairBytes = 16u;
    constexpr std::uint32_t kBorrowed = 72u, kTexturePair = 76u, kIds = 80u, kFiles = 84u, kProgress = 144u, kSoundBank = 148u;  // de la pantalla
    constexpr std::uint32_t kNever = 0xFFFFFFFFu;                                                                                // kProgress: no hay nada que mostrar
    Cpu &c = *g.c;
    const std::uint32_t screen = u32(g.arg(0)), first_file = u32(g.arg(2)), second_file = u32(g.arg(4)), bank = u32(g.arg(5));
    const std::uint64_t shared = g.arg(6);
    const auto pictures_of = [&](std::uint64_t character) {
        const std::uint32_t id = u32(character) & 0xFFFFu;
        g.cycles(id < kCharacters ? 10 : 7);
        return id < kCharacters ? g.read16(dato::personaje_de_los_dibujos_de_carga + 2u * id) : kNoPictures;
    };
    const std::uint32_t first = pictures_of(g.arg(1)), second = pictures_of(g.arg(3));
    g.cycles(first == kNoPictures ? 9 : 12);
    if (first == kNoPictures || second == kNoPictures) {
        clean::leave_in_v1(c, word(kNever));
        g.write32(screen + kProgress, kNever);
        g.cycles(8);
        co_return c.r[v0].d[0];
    }

    g.write32(screen + kSoundBank, bank);
    g.write16(screen + kIds, first);
    g.write16(screen + kIds + 2u, second);
    g.write32(screen + kFiles, first_file);
    g.write32(screen + kFiles + 4u, second_file);
    g.write8(screen + kBorrowed, shared != 0u ? 1u : 0u);
    if (shared != 0u) {
        g.write32(screen + kTexturePair, u32(shared));
        g.write32(screen + tarea_carga_de_combate::tiempo_acumulado, 0u);
        clean::leave_in_v1(c, 1u);
        g.cycles(10);
    } else {
        g.cycles(9);
        const std::uint64_t made = co_await g.invoke(fn::operator_new_00100590, 0x001DAA3Cu, kPairBytes);
        g.cycles(2);
        if (made != 0u) {
            g.cycles(2);
            co_await g.invoke(fn::construct_0014D940, 0x001DAA4Cu, made);
        }
        g.write32(screen + kTexturePair, u32(made));
        g.cycles(7);
        co_await g.invoke(fn::texture_pair_create_buffers_0014D7B0, 0x001DAA68u, u32(made), kTextureSide, kTextureSide, 0, 1);
        g.write32(screen + tarea_carga_de_combate::tiempo_acumulado, 0u);
        g.cycles(2);
        co_await g.loop(0x001DAA18u);
    }
    g.write32(screen + kProgress, 0u);
    g.write8(screen + tarea_carga_de_combate::particulas_activas, 0u);
    g.cycles(8);
    co_return c.r[v0].d[0];
}

// loading_screen_release_001DA730(a0 = tarea_carga_de_combate): suelta todo lo que cargo, y cada lugar queda en 0. El par de texturas solo si es suyo.
Task loading_screen_release_001DA730(Guest &g) {
    enum How : std::uint32_t { kBlock, kObject, kFade, kNodes, kParticles };  // que es cada parte: un bloque de memoria, un objeto que sabe destruirse, y tres casos aparte
    struct Owned {
        How how;
        ScreenPart part;
    };
    constexpr std::uint32_t kBorrowed = 72u, kTexturePair = 76u, kChildren = 60u, kChildCount = 2u, kSoundBank = 148u;
    constexpr std::uint32_t kParticlesAt = 124u, kParticleCount = 80u, kParticleOwner = 320u, kSprite = 4u, kPicture = 16u;     // el bloque de particulas: 80 punteros y su duenio; y de cada una
    constexpr std::uint32_t kFadeSprite = 64u, kSpriteTable = 8u, kFadeTable = 388u, kFadeOpen = 384u, kLeaveMethod = 24u;      // del fundido
    constexpr std::uint32_t kTaskTable = 56u, kTaskDestroy = 44u;                                                            // de una tarea hija
    static constexpr Owned kOwned[] = {
        {kBlock, {tarea_carga_de_combate::archivo_descomprimido, 0u, 0x001DA784u}},
        {kObject, {116u, peticion_archivo::tabla_virtual, 0x001DA7A4u}},  // el paquete
        {kFade, {tarea_carga_de_combate::fundido_pantalla, 0u, 0x001DA7E8u}},
        {kObject, {112u, peticion_archivo::tabla_virtual, 0x001DA808u}},  // el pedido en curso
        {kBlock, {tarea_carga_de_combate::bufer_comprimido, 0u, 0x001DA814u}},
        {kBlock, {tarea_carga_de_combate::tabla_nodos_menu, 0u, 0x001DA820u}},
        {kNodes, {92u, 0u, 0x001DA840u}},
        {kObject, {tarea_carga_de_combate::gestor_nodos_menu, 36u, 0x001DA860u}},
        {kBlock, {tarea_carga_de_combate::tabla_escenas, 0u, 0x001DA86Cu}},
        {kParticles, {kParticlesAt, 0u, 0x001DA8FCu}},
    };
    const std::uint32_t screen = u32(g.arg(0));

    const bool borrowed = g.read8(screen + kBorrowed) != 0u;
    g.cycles(10);
    if (!borrowed) {
        const std::uint32_t pair = g.read32(screen + kTexturePair);
        g.cycles(3);
        if (pair != 0u) co_await destroy_screen_part(g, pair, {kTexturePair, 12u, 0x001DA774u});
        g.cycles(1);
    }
    g.write32(screen + kTexturePair, 0u);
    g.cycles(1);

    for (const Owned &one : kOwned) {
        const std::uint32_t part = g.read32(screen + one.part.field);
        g.cycles(one.how == kBlock ? 2 : 3);
        if (one.how == kBlock) {
            co_await g.invoke(fn::operator_delete_array_00100380, one.part.back, part);
        } else if (part == 0u) {
            // no la habia creado
        } else if (one.how == kObject) {
            co_await destroy_screen_part(g, part, one.part);
        } else if (one.how == kFade) {
            g.write32(part + kFadeTable, dato::tv_caja_ventana);
            g.cycles(7);
            co_await g.invoke(g.read32(g.read32(part + kFadeSprite + kSpriteTable) + kLeaveMethod), 0x001DA7D0u, part + kFadeSprite);
            g.write8(part + kFadeOpen, 0u);
            g.cycles(4);
            co_await g.invoke(fn::destruct_0014AC40, 0x001DA7E0u, part + kFadeSprite, -1);
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, one.part.back, part);
        } else if (one.how == kNodes) {
            for (std::uint32_t own = 0u; own < 12u; own += 4u) g.write32(part + own, 0u);
            g.cycles(4);
            co_await g.invoke(fn::operator_delete_00100400, one.part.back, part);
        } else {
            const std::uint32_t owner = g.read32(part + kParticleOwner);
            g.cycles(3);
            if (owner != 0u) co_await destroy_screen_part(g, owner, {kParticleOwner, 60u, 0x001DA898u});
            g.write32(part + kParticleOwner, 0u);
            g.cycles(3);
            for (std::uint32_t which = 0u;;) {
                const std::uint32_t particle = g.read32(part + 4u * which);
                g.cycles(3);
                if (particle != 0u) {
                    const std::uint32_t sprite = g.read32(particle + kSprite);
                    g.cycles(3);
                    if (sprite != 0u) {
                        co_await destroy_screen_part(g, sprite, {kSprite, 8u, 0x001DA8CCu});
                        g.cycles(1);
                    }
                    g.write32(particle + kSprite, 0u);
                    g.write32(particle + kPicture, 0u);
                    g.cycles(4);
                    co_await g.invoke(fn::operator_delete_00100400, 0x001DA8E0u, particle);
                }
                g.write32(part + 4u * which, 0u);
                g.cycles(5);
                if (++which == kParticleCount) break;
                co_await g.loop(0x001DA8A4u);
            }
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, one.part.back, part);
        }
        g.write32(screen + one.part.field, 0u);
        g.cycles(1);
    }

    g.cycles(2);
    for (std::uint32_t which = 0u;;) {
        const std::uint32_t child = g.read32(screen + kChildren + 4u * which);
        g.cycles(3);
        if (child != 0u) {
            g.cycles(4);
            co_await g.invoke(g.read32(g.read32(child + kTaskTable) + kTaskDestroy), 0x001DA924u, child, 1);
            g.cycles(1);
        }
        g.write32(screen + kChildren + 4u * which, 0u);
        g.cycles(5);
        if (++which == kChildCount) break;
        co_await g.loop(0x001DA908u);
    }
    clean::leave_in_v1(*g.c, 0u);
    g.write32(screen + kSoundBank, 0u);
    g.cycles(9);
    co_return g.c->r[v0].d[0];
}

// packed_file_task_destroy_001DADF0(a0 = tarea_carga_archivos, a1: positivo en 16 bits = liberar tambien la memoria): una de las dos tareas hijas de la pantalla de carga, la que trae los
// dibujos de un luchador (PackedFileTask). Con a0 en 0 no hace nada. Devuelve a0.
Task packed_file_task_destroy_001DADF0(Guest &g) {
    static constexpr ScreenPart kRequests[] = {{tarea_carga_archivos::pedido_archivo_a, peticion_archivo::tabla_virtual, 0x001DAE4Cu}, {tarea_carga_archivos::pedido_archivo_b, peticion_archivo::tabla_virtual, 0x001DAE6Cu}};
    const std::uint64_t self = g.arg(0);
    const std::uint32_t task = u32(self);
    const bool release = i16(u32(g.arg(1))) > 0;
    g.cycles(7);
    if (self != 0u) {
        clean::set_task_tables(g, self, dato::tv_carga_archivos_en_56);
        g.cycles(9);
        for (const ScreenPart &one : kRequests) {
            const std::uint32_t request = g.read32(task + one.field);
            g.cycles(3);
            if (request != 0u) co_await destroy_screen_part(g, request, one);
            g.write32(task + one.field, 0u);
            g.cycles(1);
        }
        g.cycles(2);
        co_await g.invoke(fn::operator_delete_array_00100380, 0x001DAE78u, g.read32(task + tarea_carga_archivos::bufer_comprimido));
        g.write32(task + tarea_carga_archivos::bufer_comprimido, 0u);
        g.cycles(3);
        co_await g.invoke(fn::operator_delete_array_00100380, 0x001DAE84u, g.read32(task + tarea_carga_archivos::bufer_descompresion));
        g.write32(task + tarea_carga_archivos::bufer_descompresion, 0u);
        g.cycles(4);
        co_await g.invoke(fn::task_destruct_00136DC0, 0x001DAE94u, self, 0);
        g.cycles(4);
        if (release) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, 0x001DAEACu, self);
        }
    }
    g.cycles(6);
    co_return self;
}

// ---- El duelo de botones ----

// Lo que se dibuja en el duelo, con los campos de grupo_sprites_combate. Lo que pasa en cada paso esta en BigBangStruggle (combat_scene_clean.cpp).
struct DuelGroup {
    static constexpr std::uint32_t kSprites = grupo_sprites_combate::dibujos, kSpriteBytes = 1136u, kSpriteCount = 8u;      // ocho dibujos seguidos; de cada uno, su tabla esta en +16
    static constexpr std::uint32_t kLights = grupo_sprites_combate::luces, kModels = 2u;                                   // kLights: dos, que se cuelgan de cada modelo
    static constexpr std::uint32_t kEffects = grupo_sprites_combate::creador_de_efectos;             // quien crea los efectos
    static constexpr std::uint32_t kClashEffect = grupo_sprites_combate::efecto_del_choque;
    static constexpr std::uint32_t kLayer = grupo_sprites_combate::argumento_colocacion;  // lo que reciben todos al mostrarse
    static constexpr std::uint32_t kSway = grupo_sprites_combate::reloj_del_destello, kBeat = grupo_sprites_combate::reloj_del_latido;
    static constexpr std::uint32_t kModelTable = 276u, kSpriteTable = 16u, kEffectTable = 144u, kEffectMove = 96u;  // donde guarda cada uno su tabla virtual, y un metodo
    static std::uint32_t model_at(std::uint32_t group, std::uint32_t which) { return group + grupo_sprites_combate::modelo_primero + 4u * which; }
};
// Un metodo de un objeto que lleva su tabla virtual en `table`.
std::uint32_t screen_method(Guest &g, std::uint32_t object, std::uint32_t table, std::uint32_t slot) { return g.read32(g.read32(object + table) + slot); }

// duel_create_models_001D5D50(a0 = grupo_sprites_combate, a1 y a2 = los modelos de los dos luchadores, o 0): hace una copia de cada uno para el duelo, con las dos luces colgadas. La del segundo
// queda dada vuelta, de frente a la otra.
Task duel_create_models_001D5D50(Guest &g) {
    constexpr std::uint32_t kModelBytes = 7040u, kMatrix = 880u, kUnknown = 1568u;                // del modelo; de +1568 (std::uint8_t) no se sabe que es
    constexpr std::uint32_t kHangLight = 164u, kStart = 172u;                                     // metodos del modelo
    constexpr std::uint32_t kIdentity = 112u, kTurned = 176u, kCopy = 240u;                       // matrices en la pila
    const std::uint32_t group = u32(g.arg(0)), frame = g.c->r[sp].w[0];
    const std::uint64_t originals[] = {g.arg(1), g.arg(2)};
    g.cycles(13);
    for (std::uint32_t which = 0u;;) {
        const std::uint32_t place = DuelGroup::model_at(group, which);
        const auto model = [&] { return g.read32(place); };
        g.cycles(2);
        const std::uint64_t made = co_await g.invoke(fn::operator_new_00100590, 0x001D5D8Cu, kModelBytes);
        g.cycles(2);
        if (made != 0u) {
            g.cycles(3);
            co_await g.invoke(fn::construct_fighter_with_ten_matrix_subobjects_001FAC30, 0x001D5E74u, made, 1);
            g.cycles(2);
            co_await g.loop(0x001D5D98u);
        } else {
            g.cycles(1);
        }
        g.write32(place, u32(made));
        g.cycles(5);
        if (which == 0u) {
            co_await g.invoke(fn::fighter_init_attachment_for_id_4_001F96A0, 0x001D5E04u, model(), originals[which]);
            g.cycles(1);
        } else {
            co_await g.invoke(fn::fighter_init_attachment_for_id_4_001F96A0, 0x001D5DACu, model(), originals[which]);
            const std::uint32_t matrix = g.read32(model() + kMatrix);
            g.cycles(4);
            const std::uint64_t identity = co_await g.invoke(fn::identity_return_self_001599B0, 0x001D5DBCu, frame + kIdentity);
            g.cycles(3);
            const std::uint64_t half_turn = co_await g.invoke(fn::rotation_matrix_about_y_00322BF0, 0x001D5DC8u, identity, g.read_float(g.c->r[gp].w[0] - gp_::forcejeo_giro_segundo));
            g.cycles(4);
            co_await g.invoke(fn::mat4_multiply_00322740, 0x001D5DD8u, frame + kTurned, half_turn, matrix);
            g.cycles(3);
            const std::uint64_t copy = co_await g.invoke(fn::mat4_copy_b_00159950, 0x001D5DE4u, frame + kCopy, frame + kTurned);
            g.cycles(3);
            co_await g.invoke(fn::mat4_copy_plain_00159920, 0x001D5DF0u, matrix, copy);
            g.cycles(2);
        }
        for (std::uint32_t light = 0u; light < 2u; ++light) {
            g.cycles(5);
            co_await g.invoke(screen_method(g, model(), DuelGroup::kModelTable, kHangLight), light == 0u ? 0x001D5E1Cu : 0x001D5E30u, model(), g.read32(group + DuelGroup::kLights + 4u * light));
        }
        g.cycles(5);
        co_await g.invoke(screen_method(g, model(), DuelGroup::kModelTable, kStart), 0x001D5E44u, model(), 1);
        g.write8(model() + kUnknown, 1u);
        g.cycles(7);
        if (++which == DuelGroup::kModels) break;
        co_await g.loop(0x001D5D84u);
    }
    clean::leave_in_v1(*g.c, 0u);
    g.cycles(11);
    co_return g.c->r[v0].d[0];
}

// duel_place_models_001D6A00(a0 = grupo_sprites_combate): pone a los dos en la pose del duelo, todavia escondidos, y los deja donde manda la barra. Los muestra
// duel_show_001D5EB0.
// MOD-HOOK: la pose con la que empieza el duelo: kDuelMotion.
Task duel_place_models_001D6A00(Guest &g) {
    constexpr std::uint32_t kDuelMotion = 150u, kBase = personaje_combate_base::puntero_base_virtual, kFirstTask = 4u;  // kFirstTask: de la base virtual, lo que tenia pendiente
    constexpr std::uint32_t kPlace = 140u, kSetHidden = 184u;                                                            // metodos del modelo
    const std::uint64_t self = g.arg(0);
    const std::uint32_t group = u32(self);
    g.cycles(8);
    for (std::uint32_t which = 0u;;) {
        const auto model = [&] { return g.read32(DuelGroup::model_at(group, which)); };
        g.cycles(3);
        if (model() != 0u) {
            g.cycles(4);
            co_await g.invoke(fn::model_set_motion_code_with_blend_tracks_001561C0, 0x001D6A3Cu, model(), kDuelMotion, 0, clean::kZero);
            g.write32(g.read32(model() + kBase) + kFirstTask, 0u);
            g.cycles(8);
            co_await g.invoke(screen_method(g, model(), DuelGroup::kModelTable, kPlace), 0x001D6A5Cu, model(), g.read32(group + DuelGroup::kLayer));
            g.cycles(5);
            co_await g.invoke(screen_method(g, model(), DuelGroup::kModelTable, kSetHidden), 0x001D6A70u, model(), 1);
        }
        g.cycles(4);
        if (++which == DuelGroup::kModels) break;
        co_await g.loop(0x001D6A20u);
    }
    g.cycles(2);
    co_await g.invoke(fn::duel_follow_bar_001D64B0, 0x001D6A88u, self);
    g.cycles(6);
    co_return g.c->r[v0].d[0];
}

// duel_follow_bar_001D64B0(a0 = grupo_sprites_combate): deja todo como manda la barra (grupo_sprites_combate::valor_objetivo): la camara, el efecto del choque y los dos luchadores, que en vez de
// moverse con el tiempo muestran el cuadro de la animacion que le toca a la barra. El que esta por perder cambia de movimiento.
// MOD-HOOK: que movimiento hace cada uno y desde donde esta por perder: kPushing, kLosing, kFirstLosing y kSecondLosing.
// MOD-HOOK: cuanto se corren la camara y los luchadores: kMiddleFrame (el cuadro con la barra en el medio) y kFrames; el efecto del choque: kClashReach.
Task duel_follow_bar_001D64B0(Guest &g) {
    constexpr Float kMiddle{f32(0.5f)}, kSmoothing{f32(12.0f)}, kMiddleFrame{f32(20.0f)}, kFrames{f32(18.0f)}, kClashReach{f32(8.0f)}, kFirstLosing{f32(0.25f)}, kSecondLosing{f32(0.75f)};
    constexpr std::uint32_t kPushing = 1034u, kLosing = 1024u, kMotions = 108u;                   // kMotions: en la pila, el movimiento de cada uno (std::uint16_t)
    constexpr std::uint32_t kMotion = luchador::datos_movimiento_actual - luchador::modelo, kAction = luchador::datos_accion_actual - luchador::modelo;
    constexpr std::uint32_t kTracks = 16u, kFrame = 28u, kAdvance = 220u;                         // del movimiento, cuantas pistas trae; de la accion, en que cuadro va; y un metodo del modelo
    constexpr std::uint32_t kGoal = grupo_sprites_combate::valor_objetivo, kSmooth = grupo_sprites_combate::valor_suavizado;
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t group = u32(self), motions = c.r[sp].w[0] + kMotions;
    const auto bar = [&] { return g.read_float(group + kGoal); };

    g.cycles(9);
    const std::uint64_t drawn = co_await g.invoke(fn::random_next_mt19937_001AF5B0, 0x001D64D4u);
    g.cycles(2);
    const Float shake = g.mul_add(clean::kZero, clean::kOne, clean::random_unit(g, drawn));       // de 0 a 1: cuanto avanza este cuadro lo que no depende de la barra

    // La camara sigue a la barra de a poco.
    const Float before = g.read_float(group + kSmooth), smooth = g.add(before, g.div(g.sub(bar(), before), kSmoothing));
    g.write_float(group + kSmooth, smooth);
    g.write_float(g.read32(group + grupo_sprites_combate::camara) + camara::controlador + controlador_camara::tiempo, g.mul_add(kMiddleFrame, kFrames, g.sub(kMiddle, smooth)));
    g.cycles(31);
    co_await g.invoke(fn::camera_rig_advance_animation_001588C0, 0x001D6580u, g.read32(group + grupo_sprites_combate::camara) + camara::controlador, c.r[gp].w[0] - gp_::forcejeo_camara_paso);

    g.write_float(group + grupo_sprites_combate::vector_colocacion + 8u, g.mul(kClashReach, g.sub(bar(), kMiddle)));
    const std::uint32_t clash = g.read32(group + DuelGroup::kClashEffect);
    g.cycles(12);
    if (clash != 0u) {
        g.cycles(4);
        co_await g.invoke(screen_method(g, clash, DuelGroup::kEffectTable, DuelGroup::kEffectMove), 0x001D65C0u, clash, group + grupo_sprites_combate::vector_colocacion);
    }

    for (std::uint32_t which = 0u; which < DuelGroup::kModels; ++which) g.write16(motions + 2u * which, kPushing);
    const bool first_losing = clean::less_or_equal(c, bar(), kFirstLosing);
    g.cycles(11);
    if (first_losing) {
        g.cycles(3);
        g.write16(motions, kLosing);
        co_await g.loop(0x001D660Cu);
    } else {
        const bool balanced = clean::less(c, bar(), kSecondLosing);
        g.cycles(6);
        if (!balanced) {
            g.write16(motions + 2u, kLosing);
            g.cycles(2);
        }
    }
    const Float lead = g.sub(kMiddle, bar()), trail = g.sub(bar(), kMiddle);
    const Float shifts[] = {g.mul(lead, kFrames), g.mul(trail, kFrames)};                         // uno para cada lado: se empujan
    for (std::uint32_t which = 0u; which < DuelGroup::kModels; ++which) {
        const std::uint32_t model = g.read32(DuelGroup::model_at(group, which));
        const bool moves = g.read16(g.read32(model + kMotion) + kTracks) != 0u;
        g.cycles(which == 0u ? 14 : 6);
        if (!moves) continue;
        const std::uint32_t action = g.read32(model + kAction);
        g.cycles(3);
        if (action == 0u) continue;
        g.write_float(action + kFrame, g.add(kMiddleFrame, shifts[which]));
        g.cycles(5);
    }

    g.cycles(3);
    for (std::uint32_t which = 0u;;) {
        const auto model = [&] { return g.read32(DuelGroup::model_at(group, which)); };
        g.cycles(3);
        co_await g.invoke(fn::select_entries_00155A50, 0x001D66B4u, model(), g.read16(motions + 2u * which));
        g.cycles(7);
        co_await g.invoke(screen_method(g, model(), DuelGroup::kModelTable, kAdvance), 0x001D66D0u, model(), g.mul(shake, g.read_float(dato::paso_tiempo_combate)));
        g.cycles(5);
        if (++which == DuelGroup::kModels) break;
        co_await g.loop(0x001D66A8u);
    }
    g.cycles(2);
    co_await g.invoke(fn::duel_draw_time_left_001D6BD0, 0x001D66ECu, self);
    g.cycles(9);
    co_return c.r[v0].d[0];
}

// duel_update_flash_001D6050(a0 = grupo_sprites_combate): un cuadro de lo que late alrededor del choque: una de las luces, dos efectos y un dibujo partido en cuatro cuartos que rodean el centro
// de la pantalla. En cada latido (DuelGroup::kBeat) los cuartos se achican del doble a su medida y parpadean. No se miro en pantalla.
// MOD-HOOK: el tamanio y el ritmo: kQuarter y kBeatLength (que tiene que ser el de duel_update_001D6720). Los efectos: kEffectNumbers.
Task duel_update_flash_001D6050(Guest &g) {
    constexpr Float kTwo{f32(2.0f)}, kBeatLength{f32(12.0f)}, kSwayStart{f32(12.0f)}, kBlinks{f32(128.0f)}, kQuarter{f32(256.0f)}, kLightBase{f32(32.0f)};
    constexpr std::uint32_t kQuarters = 4u, kFirstQuarter = 2u, kBlinkBits = 48u;                 // los cuartos son los dibujos 2 a 5
    constexpr std::uint32_t kEffectNumbers[] = {40u, 41u}, kCreatedAt[] = {0x001D60C8u, 0x001D6104u}, kMovedAt[] = {0x001D60E4u, 0x001D6120u};
    constexpr std::uint32_t kEffectsTable = 56u, kCreate = 128u;                                  // de quien crea los efectos
    constexpr std::uint32_t kLightValue = 64u;                                                    // de la luz; seria su alcance o su fuerza
    constexpr std::uint32_t kX = 32u, kY = 36u, kWidth = 164u, kHeight = 168u, kColour = 192u, kNodeTable = 8u, kRefresh = 36u;  // de un dibujo
    Cpu &c = *g.c;
    const std::uint32_t group = u32(g.arg(0));
    const auto field = [&](std::uint32_t at) { return g.read32(group + at); };

    g.write_float(field(DuelGroup::kLights + 4u) + kLightValue, g.add(kLightBase, g.read_float(group + DuelGroup::kSway)));
    const bool makes_effects = field(DuelGroup::kEffects) != 0u;
    g.cycles(20);
    if (makes_effects) {
        const bool has_clash = field(DuelGroup::kClashEffect) != 0u;
        g.cycles(3);
        for (std::uint32_t one = 0u; has_clash && one < 2u; ++one) {
            const std::uint32_t maker = field(DuelGroup::kEffects);
            g.cycles(one == 0u ? 7 : 8);
            const std::uint64_t effect = co_await g.invoke(screen_method(g, maker, kEffectsTable, kCreate), kCreatedAt[one], maker, kEffectNumbers[one], 0, field(DuelGroup::kLayer), 0);
            g.cycles(2);
            if (effect == 0u) continue;
            g.cycles(5);
            co_await g.invoke(screen_method(g, u32(effect), DuelGroup::kEffectTable, DuelGroup::kEffectMove), kMovedAt[one], effect, group + grupo_sprites_combate::vector_colocacion);
        }
    }
    const bool restarts = clean::less_or_equal(c, g.read_float(group + DuelGroup::kSway), clean::kZero);
    g.cycles(6);
    if (restarts) {
        g.cycles(3);
        g.write_float(group + DuelGroup::kSway, kSwayStart);
        co_await g.loop(0x001D6138u);
    }

    g.cycles(2);
    const Float centre_x = g.div((co_await g.invoke(fn::get_constant_512_float_00352680, 0x001D6140u)).f0, kTwo);
    g.cycles(8);
    const Float centre_y = g.div((co_await g.invoke(fn::return_float_512_00352670, 0x001D6160u)).f0, kTwo);
    const Float beat = g.div(g.read_float(group + DuelGroup::kBeat), kBeatLength);                // de 1 a 0
    const std::uint32_t quarters = field(DuelGroup::kSprites) + DuelGroup::kSpriteBytes * kFirstQuarter;
    g.cycles(12);
    const bool blinked = (clean::to_whole(c, g.mul(kBlinks, beat)) & kBlinkBits) != 0u;           // apagado, salvo 16 de cada 64
    const Float side = g.mul_add(kQuarter, kQuarter, beat);
    const Float left = g.sub(centre_x, side), top = g.sub(centre_y, side);
    g.cycles(10);
    for (std::uint32_t which = 0u;;) {
        const auto sprite = [&] { return g.read32(quarters + DuelGroup::kSpriteBytes * which); };
        const bool at_right = (which & 1u) != 0u, at_bottom = (which & 2u) != 0u;
        for (const std::uint32_t measure : {kWidth, kHeight}) g.write_float(sprite() + measure, side);
        g.cycles(blinked ? 9 : 10);
        co_await g.invoke(fn::set_float_at_12_0015F010, blinked ? 0x001D6220u : 0x001D623Cu, sprite() + kColour, blinked ? clean::kZero : clean::kOne);
        g.cycles(blinked ? 2 : 1);
        g.write_float(sprite() + kX, at_right ? centre_x : left);
        g.cycles(at_right ? 6 : 5);
        g.write_float(sprite() + kY, at_bottom ? centre_y : top);
        g.cycles(at_bottom ? 7 : 6);
        g.cycles(5);
        co_await g.invoke(screen_method(g, sprite(), kNodeTable, kRefresh), 0x001D629Cu, sprite());
        g.cycles(4);
        if (++which == kQuarters) break;
        co_await g.loop(0x001D61FCu);
    }
    clean::leave_in_v1(c, 0u);
    g.cycles(12);
    co_return c.r[v0].d[0];
}

// duel_hide_001D68D0(a0 = grupo_sprites_combate): termino el duelo: les pide a todos que se vayan de la pantalla. Se van solos en los cuadros que siguen (duel_is_gone_001D6AA0), y despues los suelta
// duel_sprites_release_001D6FB0.
Task duel_hide_001D68D0(Guest &g) {
    static constexpr ScreenPart kLoose[] = {{16u, 8u, 0x001D6978u}, {grupo_sprites_combate::hijo_rectangulo, 8u, 0x001D6994u}};
    constexpr std::uint32_t kCover = 56u, kCoverTable = 80u, kHideCover = 20u, kHideLoose = 44u;  // lo que se desvanece detras, y los metodos de el y de los dos dibujos sueltos
    constexpr std::uint32_t kEndEffect = 72u, kHide = 24u;                                        // metodos: del efecto, y de los modelos y los dibujos
    const std::uint32_t group = u32(g.arg(0));

    const std::uint32_t clash = g.read32(group + DuelGroup::kClashEffect);
    g.cycles(9);
    if (clash != 0u) {
        g.cycles(4);
        co_await g.invoke(screen_method(g, clash, DuelGroup::kEffectTable, kEndEffect), 0x001D6904u, clash);
        g.write32(group + DuelGroup::kClashEffect, 0u);
        g.cycles(1);
    }
    g.cycles(2);
    for (std::uint32_t which = 0u;;) {
        const std::uint32_t model = g.read32(DuelGroup::model_at(group, which));
        g.cycles(3);
        if (model != 0u) {
            g.cycles(4);
            co_await g.invoke(screen_method(g, model, DuelGroup::kModelTable, kHide), 0x001D692Cu, model, g.read32(group + DuelGroup::kLayer));
            g.cycles(1);
        }
        g.cycles(4);
        if (++which == DuelGroup::kModels) break;
        co_await g.loop(0x001D6910u);
    }
    const std::uint32_t cover = g.read32(group + kCover);
    g.cycles(3);
    if (cover != 0u) {
        g.cycles(4);
        co_await g.invoke(screen_method(g, cover, kCoverTable, kHideCover), 0x001D695Cu, cover, 0);
    }
    for (const ScreenPart &one : kLoose) {
        const std::uint32_t part = g.read32(group + one.field);
        g.cycles(3);
        if (part == 0u) continue;
        g.cycles(4);
        co_await g.invoke(screen_method(g, part, one.table, kHideLoose), one.back, part);
    }
    const bool has_sprites = g.read32(group + DuelGroup::kSprites) != 0u;
    g.cycles(3);
    if (has_sprites) {
        g.cycles(2);
        for (std::uint32_t which = 0u;;) {
            const std::uint32_t sprite = g.read32(group + DuelGroup::kSprites) + DuelGroup::kSpriteBytes * which;
            g.cycles(6);
            co_await g.invoke(screen_method(g, sprite, DuelGroup::kSpriteTable, kHide), 0x001D69C8u, sprite, g.read32(group + DuelGroup::kLayer));
            g.cycles(4);
            if (++which == DuelGroup::kSpriteCount) break;
            co_await g.loop(0x001D69B0u);
        }
        g.cycles(2);
        co_await g.loop(0x001D69A0u);
    }
    clean::leave_in_v1(*g.c, 0u);
    g.cycles(7);
    co_return g.c->r[v0].d[0];
}

// duel_is_gone_001D6AA0(a0 = grupo_sprites_combate): 1 si ya no queda nada del duelo en la pantalla y se puede soltar. Pregunta en orden y corta en el primero que dice que no.
Task duel_is_gone_001D6AA0(Guest &g) {
    constexpr std::uint32_t kIsGone = 28u, kLooseTask = 12u, kTaskIsGone = 24u;                   // metodos; los dos dibujos sueltos contestan por la tarea que llevan en +12
    const std::uint32_t group = u32(g.arg(0));
    bool gone = true;
    g.cycles(8);
    for (std::uint32_t which = 0u;;) {
        const std::uint32_t model = g.read32(DuelGroup::model_at(group, which));
        g.cycles(3);
        if (model != 0u) {
            g.cycles(4);
            gone = (co_await g.invoke(screen_method(g, model, DuelGroup::kModelTable, kIsGone), 0x001D6ADCu, model)) != 0u;
            g.cycles(2);
            if (!gone) break;
        }
        g.cycles(4);
        if (++which == DuelGroup::kModels) break;
        co_await g.loop(0x001D6AC0u);
    }
    if (gone) {
        const bool has_sprites = g.read32(group + DuelGroup::kSprites) != 0u;
        g.cycles(has_sprites ? 5 : 4);
        for (std::uint32_t which = 0u; has_sprites;) {
            const std::uint32_t sprite = g.read32(group + DuelGroup::kSprites) + DuelGroup::kSpriteBytes * which;
            g.cycles(6);
            gone = (co_await g.invoke(screen_method(g, sprite, DuelGroup::kSpriteTable, kIsGone), 0x001D6B58u, sprite)) != 0u;
            g.cycles(2);
            if (!gone) break;
            g.cycles(4);
            if (++which == DuelGroup::kSpriteCount) break;
            co_await g.loop(0x001D6B40u);
        }
        if (gone) {
            const std::uint32_t loose = g.read32(group + 16u);
            if (has_sprites) {
                g.cycles(2);
                co_await g.loop(0x001D6B0Cu);
            }
            g.cycles(2);
            if (loose != 0u) {
                const std::uint32_t task = g.read32(loose + kLooseTask);
                g.cycles(5);
                gone = (co_await g.invoke(screen_method(g, task, DuelGroup::kSpriteTable, kTaskIsGone), 0x001D6B28u, task)) != 0u;
                g.cycles(2);
            }
        }
    }
    if (gone) {
        const std::uint32_t rectangle = g.read32(group + grupo_sprites_combate::hijo_rectangulo);
        g.cycles(3);
        if (rectangle != 0u) {
            const std::uint32_t task = g.read32(rectangle + kLooseTask);
            g.cycles(5);
            gone = (co_await g.invoke(screen_method(g, task, DuelGroup::kSpriteTable, kTaskIsGone), 0x001D6BA0u, task)) != 0u;
            g.cycles(2);
        }
    }
    g.cycles(gone ? 7 : 8);
    co_return gone ? 1u : 0u;
}

// duel_sprites_release_001D6FB0(a0 = grupo_sprites_combate): suelta lo que se dibuja en el duelo de botones de dos Big Bang Attack que chocan: los modelos de los dos luchadores, las luces que
// les cuelgan y los dibujos. Cada lugar queda en 0.
Task duel_sprites_release_001D6FB0(Guest &g) {
    constexpr std::uint32_t kSprites = 12u, kLights = 32u, kModelTable = 276u, kUnhang = 168u, kModels = 2u;  // kLights: dos, que se descuelgan de cada modelo
    static constexpr ScreenPart kCover{56u, 80u, 0x001D6FECu};
    static constexpr ScreenPart kLightParts[] = {{32u, 32u, 0x001D700Cu}, {36u, 32u, 0x001D702Cu}};
    static constexpr ScreenPart kRest[] = {{20u, 8u, 0x001D7060u}, {16u, 8u, 0x001D7080u}, {4u, 16u, 0x001D70A0u}};
    const std::uint32_t group = u32(g.arg(0));

    const bool has_models = g.read32(group + grupo_sprites_combate::modelo_primero) != 0u;
    g.cycles(8);
    if (has_models) {
        g.cycles(2);
        for (std::uint32_t which = 0u;;) {
            const std::uint32_t place = group + grupo_sprites_combate::modelo_primero + 4u * which;
            for (std::uint32_t light = 0u; light < 2u; ++light) {
                const std::uint32_t model = g.read32(place);
                g.cycles(5);
                co_await g.invoke(g.read32(g.read32(model + kModelTable) + kUnhang), light == 0u ? 0x001D70C4u : 0x001D70D8u, model, g.read32(group + kLights + 4u * light));
            }
            const std::uint32_t model = g.read32(place);
            g.cycles(3);
            if (model != 0u) {
                co_await destroy_screen_part(g, model, {grupo_sprites_combate::modelo_primero, kModelTable, 0x001D70F4u});
                g.cycles(1);
            }
            g.write32(place, 0u);
            g.cycles(5);
            if (++which == kModels) break;
            co_await g.loop(0x001D70B0u);
        }
        g.cycles(2);
        co_await g.loop(0x001D6FD4u);
    } else {
        g.cycles(1);
    }

    const std::uint32_t cover = g.read32(group + kCover.field);
    g.cycles(2);
    if (cover != 0u) co_await destroy_screen_part(g, cover, kCover);
    g.write32(group + kCover.field, 0u);
    g.cycles(1);
    for (const ScreenPart &one : kLightParts) {
        const std::uint32_t light = g.read32(group + one.field);
        g.cycles(3);
        if (light != 0u) co_await destroy_screen_part(g, light, one);
        g.write32(group + one.field, 0u);
        g.cycles(1);
    }
    g.cycles(4);
    co_await g.invoke(fn::destroy_new_array_00101F90, 0x001D7040u, g.read32(group + kSprites), fn::object_with_sprites_destroy_001D3620);
    g.write32(group + kSprites, 0u);
    g.cycles(1);
    for (const ScreenPart &one : kRest) {
        const std::uint32_t part = g.read32(group + one.field);
        g.cycles(3);
        if (part != 0u) co_await destroy_screen_part(g, part, one);
        g.write32(group + one.field, 0u);
        g.cycles(1);
    }
    g.cycles(7);
    co_return g.c->r[v0].d[0];
}

// duel_group_destroy_001D37F0(a0 = grupo_sprites_combate, a1: positivo en 16 bits = liberar tambien la memoria): destruye el grupo de dibujos de las escenas: lo del duelo, el archivo de donde salen y sus
// texturas. Con a0 en 0 no hace nada. Devuelve a0.
Task duel_group_destroy_001D37F0(Guest &g) {
    constexpr std::uint32_t kFile = 0u, kTable = 116u;                                            // el archivo leido, y su tabla virtual
    static constexpr ScreenPart kTextures{8u, 20u, 0x001D3844u};
    const std::uint64_t self = g.arg(0);
    const std::uint32_t group = u32(self);
    const bool release = i16(u32(g.arg(1))) > 0;
    g.cycles(7);
    if (self != 0u) {
        g.write32(group + kTable, dato::tv_grupo_sprites_combate);
        g.cycles(4);
        co_await g.invoke(fn::duel_sprites_release_001D6FB0, 0x001D381Cu, self);
        g.cycles(2);
        co_await g.invoke(fn::operator_delete_array_00100380, 0x001D3824u, g.read32(group + kFile));
        g.write32(group + kFile, 0u);
        const std::uint32_t textures = g.read32(group + kTextures.field);
        g.cycles(4);
        if (textures != 0u) co_await destroy_screen_part(g, textures, kTextures);
        g.write32(group + kTextures.field, 0u);
        g.cycles(4);
        if (release) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, 0x001D385Cu, self);
        }
    }
    g.cycles(6);
    co_return self;
}

// Un objeto_con_sprites hereda de cuatro clases a la vez: la base comun, un dibujo, un modelo y un nodo. Las lleva adentro y las encuentra por puntero (herencia virtual de C++), asi que cada una
// necesita su tabla y saber a cuanto esta del comienzo.
struct ObjectWithSprites {
    static constexpr std::uint32_t kSprite = 0u, kSpriteBase = 12u;                                                              // puntero al dibujo, y desde el dibujo, a la base comun
    static constexpr std::uint32_t kTableBase = 44u, kTableSprite = 80u, kTableSpriteB = 128u, kTableSpriteC = 148u, kTableModel = 196u, kTableNode = 268u;  // desde dato::tv_objeto_con_sprites
    static constexpr std::uint32_t kBaseTable = 16u, kSpriteTable = 8u, kSpriteTableB = 216u, kSpriteTableC = 220u, kModelTable = 276u, kNodeTable = 144u;  // donde la guarda cada una
    static constexpr std::uint32_t kBaseOffset = 20u, kSpriteOffset = 356u, kModelOffset = 280u, kNodeOffset = 416u;             // y a cuanto esta del comienzo
    static constexpr std::uint32_t kTables = dato::tv_objeto_con_sprites;

    Guest &g;
    std::uint32_t object;
    std::uint32_t own_base = object + objeto_con_sprites::objeto_base_incrustado, own_sprite = object + objeto_con_sprites::sprite_incrustado_b;
    std::uint32_t own_model = object + objeto_con_sprites::modelo_incrustado, own_node = object + objeto_con_sprites::nodo_incrustado;

    // Antes de construir las partes.
    void link() const {
        g.write32(own_sprite + kSpriteBase, own_base);
        g.write32(object + objeto_con_sprites::puntero_base_virtual, own_base);
        g.write32(object + kSprite, own_sprite);
        g.write32(object + objeto_con_sprites::puntero_modelo, own_model);
        g.write32(object + objeto_con_sprites::puntero_nodo, own_node);
    }
    // Despues, y antes de destruirlas. Devuelve el nodo.
    std::uint32_t set_tables() const {
        const auto sprite = [&] { return g.read32(object + kSprite); };
        const auto base = [&] { return g.read32(sprite() + kSpriteBase); };
        const auto model = [&] { return g.read32(object + objeto_con_sprites::puntero_modelo); };
        const auto node = [&] { return g.read32(object + objeto_con_sprites::puntero_nodo); };
        g.write32(object + objeto_con_sprites::tabla_virtual, kTables);
        g.write32(sprite() + kSpriteTable, kTables + kTableSprite);
        g.write32(base() + kBaseTable, kTables + kTableBase);
        g.write32(sprite() + kSpriteTableB, kTables + kTableSpriteB);
        g.write32(sprite() + kSpriteTableC, kTables + kTableSpriteC);
        g.write32(model() + kModelTable, kTables + kTableModel);
        g.write32(node() + kNodeTable, kTables + kTableNode);
        const std::uint32_t base_now = base();
        g.write32(base_now + kBaseOffset, own_base - base_now);
        const std::uint32_t sprite_now = sprite();
        g.write32(sprite_now + kSpriteOffset, own_sprite - sprite_now);
        const std::uint32_t model_now = model();
        g.write32(model_now + kModelOffset, own_model - model_now);
        const std::uint32_t node_now = node();
        g.write32(node_now + kNodeOffset, own_node - node_now);
        return node_now;
    }
};

// object_with_sprites_construct_001D7800(a0 = objeto_con_sprites, a1: distinto de 0 en 16 bits = construir tambien sus partes): vacio. Con a1 en 0 las partes las pone una clase que hereda de
// esta. Devuelve a0.
Task object_with_sprites_construct_001D7800(Guest &g) {
    const std::uint64_t self = g.arg(0);
    const ObjectWithSprites object{g, u32(self)};
    const bool build = (u32(g.arg(1)) & 0xFFFFu) != 0u;
    g.cycles(9);
    if (build) {
        object.link();
        g.cycles(10);
        co_await g.invoke(fn::construct_object_clear_fields_set_table_0013EF40, 0x001D790Cu, object.own_base);
        g.cycles(3);
        co_await g.invoke(fn::sprite_construct_0014C240, 0x001D7918u, object.own_sprite, 0);
        g.cycles(3);
        co_await g.invoke(fn::model_base_construct_with_fields_00151450, 0x001D7924u, object.own_model, 0);
        g.cycles(3);
        co_await g.invoke(fn::construct_00319160, 0x001D7930u, object.own_node, 1);
        g.cycles(2);
        co_await g.loop(0x001D7824u);
    }
    const std::uint32_t node = object.set_tables();
    g.write32(object.object + objeto_con_sprites::escena_3d, 0u);
    clean::leave_in_v1(*g.c, word(object.own_node - node));
    g.cycles(53);
    co_return self;
}

// object_with_sprites_destroy_001D3620(a0 = objeto_con_sprites, a1: distinto de 0 = destruir tambien sus partes; positivo en 16 bits = liberar tambien la memoria): las partes no se destruyen aca si las
// va a destruir una clase que hereda de esta. Con a0 en 0 no hace nada. Devuelve a0.
Task object_with_sprites_destroy_001D3620(Guest &g) {
    constexpr std::uint32_t kDestroyBase = 12u;                                                   // metodo que deshace lo propio de una clase
    constexpr std::uint32_t kModelTable = objeto_con_sprites::tabla_virtual_692, kModelBase = 696u, kModelStates = 448u, kModelRest = 420u;  // del modelo que lleva adentro
    const std::uint64_t self = g.arg(0), flags = g.arg(1);
    const bool release = i16(u32(flags)) > 0;
    g.cycles(7);
    if (self != 0u) {
        const ObjectWithSprites object{g, u32(self)};
        clean::leave_in_v1(*g.c, word(object.set_tables()));
        g.cycles(46);
        if (flags != 0u) {
            g.cycles(2);
            co_await g.invoke(fn::destroy_003190F0, 0x001D371Cu, object.own_node, 0);

            // El modelo.
            g.write32(object.object + kModelTable, dato::tv_modelo_base);
            const auto base = [&] { return g.read32(object.object + objeto_con_sprites::puntero_base_virtual); };
            g.write32(base() + ObjectWithSprites::kBaseTable, dato::tv_modelo_base_con_campos);
            const std::uint32_t base_now = base();
            g.write32(base_now + ObjectWithSprites::kBaseOffset, object.object + kModelBase - base_now);
            g.cycles(18);
            co_await g.invoke(g.read32(g.read32(object.object + kModelTable) + kDestroyBase), 0x001D37A0u, object.own_model);
            g.cycles(6);
            co_await g.invoke(fn::store_table_then_delete_0031C500, 0x001D37B8u, object.object + kModelStates, -1);
            g.cycles(6);
            co_await g.invoke(fn::destroy_00321DF0, 0x001D37D0u, object.object + kModelRest, 0);
            g.cycles(2);
            co_await g.loop(0x001D372Cu);

            g.cycles(2);
            co_await g.invoke(fn::sprite_destruct_0014C0B0, 0x001D3734u, object.own_sprite, 0);
            g.write32(object.own_base + ObjectWithSprites::kBaseTable, dato::tv_objeto_base_desmontable);
            g.cycles(10);
            co_await g.invoke(g.read32(g.read32(object.own_base + ObjectWithSprites::kBaseTable) + kDestroyBase), 0x001D375Cu, object.own_base);
            g.cycles(2);
            co_await g.loop(0x001D36F8u);
        } else {
            g.cycles(1);
        }
        g.cycles(3);
        if (release) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, 0x001D370Cu, self);
        }
    }
    g.cycles(7);
    co_return self;
}

// ---- La resurreccion ----

// Lo que la escena de la resurreccion (RebornScene, en combat_scene_clean.cpp) lleva en escena_cinematica_combate::datos_escena.
struct RebornData {
    static constexpr std::uint32_t kFile = 0u, kImage = 8u, kMenu = 12u, kSource = 16u;  // el archivo leido, la imagen de quien le habla, los nodos del archivo y de donde salen sus dibujos
};

// reborn_create_speaker_image_001D5A00(a0 = datos de la escena, a1 = paquete de texturas, a3 = cual, 16 bits: luchador +1088): la imagen de quien le habla al caido, contra el borde derecho y a 1,8 de
// su tamanio, transparente. La hace aparecer RebornScene::image_appears.
// MOD-HOOK: donde va y de que tamanio: kRightEdge y kScale.
Task reborn_create_speaker_image_001D5A00(Guest &g) {
    constexpr Float kScale{0x3FE66666u}, kRightEdge{f32(512.0f)}, kFarthest{f32(65535.0f)};       // 1,8
    constexpr std::uint32_t kBytes = 1136u, kPosition = 80u, kBaseReset = 12u;                    // kPosition: en la pila; kBaseReset: metodo de la base
    constexpr std::uint32_t kTextures = 12u, kTextureBytes = 64u, kTextureWidth = 52u, kTextureHeight = 54u;  // del paquete, y de cada textura (std::uint16_t)
    constexpr std::uint32_t kX = 32u, kY = 36u, kTexture = 160u, kWidth = 164u, kHeight = 168u, kFromX = 172u, kFromY = 176u, kToX = 180u, kToY = 184u, kColour = 192u;  // del dibujo
    constexpr std::uint32_t kTable = 8u, kRefresh = 36u;                                          // su tabla virtual, y un metodo
    Cpu &c = *g.c;
    const std::uint32_t data = u32(g.arg(0)), position = c.r[sp].w[0] + kPosition;
    const std::uint32_t texture = g.read32(u32(g.arg(1)) + kTextures) + kTextureBytes * (u32(g.arg(3)) & 0xFFFFu);
    const auto image = [&] { return g.read32(data + RebornData::kImage); };
    const auto sprite = [&] { return g.read32(image()); };
    const auto texture_side = [&](std::uint32_t side) { return Guest::from_int(g.read16(texture + side)); };

    g.cycles(13);
    const std::uint64_t made = co_await g.invoke(fn::operator_new_00100590, 0x001D5A34u, kBytes);
    g.cycles(2);
    if (made != 0u) {
        const ObjectWithSprites object{g, u32(made)};
        object.link();
        g.cycles(11);
        co_await g.invoke(fn::construct_object_clear_fields_set_table_0013EF40, 0x001D5C50u, object.own_base);
        g.cycles(3);
        co_await g.invoke(fn::sprite_construct_0014C240, 0x001D5C5Cu, object.own_sprite, 0);
        g.cycles(3);
        co_await g.invoke(fn::model_base_construct_with_fields_00151450, 0x001D5C68u, object.own_model, 0);
        g.cycles(3);
        co_await g.invoke(fn::construct_00319160, 0x001D5C74u, object.own_node, 1);
        object.set_tables();
        g.write32(object.object + objeto_con_sprites::escena_3d, 0u);
        g.cycles(47);
        co_await g.loop(0x001D5A3Cu);
    }
    g.write32(data + RebornData::kImage, u32(made));
    g.cycles(6);
    co_await g.invoke(screen_method(g, image(), objeto_con_sprites::tabla_virtual, kBaseReset), 0x001D5A54u, image());

    const Float place[] = {clean::kZero, clean::kZero, kFarthest, clean::kOne};
    for (std::uint32_t i = 0u; i < 4u; ++i) g.write_float(position + 4u * i, place[i]);
    g.cycles(11);
    co_await g.invoke(fn::sprite_set_position_0014C5C0, 0x001D5A80u, sprite(), position);
    g.write_float(sprite() + kWidth, g.mul(kScale, texture_side(kTextureWidth)));
    g.write_float(sprite() + kHeight, g.mul(kScale, texture_side(kTextureHeight)));
    g.write_float(sprite() + kX, g.sub(kRightEdge, g.read_float(sprite() + kWidth)));
    for (const std::uint32_t none : {kY, kFromX, kFromY}) g.write32(sprite() + none, 0u);
    g.cycles(48);
    co_await g.invoke(fn::set_float_at_12_0015F010, 0x001D5B78u, sprite() + kColour, clean::kZero);
    g.write_float(sprite() + kToX, texture_side(kTextureWidth));
    g.write_float(sprite() + kToY, texture_side(kTextureHeight));
    g.write32(sprite() + kTexture, texture);
    g.cycles(27);
    co_await g.invoke(screen_method(g, sprite(), kTable, kRefresh), 0x001D5C1Cu, sprite());
    g.cycles(8);
    co_return c.r[v0].d[0];
}

// reborn_create_menu_001D5900(a0 = datos de la escena, a1 = par de texturas, a2 = paquete de texturas): arma los nodos de dibujo que trae la segunda entrada del archivo de la
// escena y los pone en la tarea que esta corriendo. Que muestran no se miro en pantalla.
Task reborn_create_menu_001D5900(Guest &g) {
    constexpr std::uint32_t kSourceBytes = 12u, kMenuBytes = 104u;
    constexpr std::uint32_t kIndex = 20u, kEntries = 24u, kSecondEntry = 4u;                      // del archivo: el indice, donde empiezan los datos, y del indice, la segunda entrada
    const std::uint32_t data = u32(g.arg(0)), pair = u32(g.arg(1)), package = u32(g.arg(2));
    const auto menu = [&] { return g.read32(data + RebornData::kMenu); };
    const auto source = [&] { return g.read32(data + RebornData::kSource); };

    g.cycles(10);
    const std::uint64_t made = co_await g.invoke(fn::operator_new_00100590, 0x001D5928u, kSourceBytes);
    g.cycles(2);
    if (made != 0u) {
        for (std::uint32_t own = 0u; own < kSourceBytes; own += 4u) g.write32(u32(made) + own, 0u);
        g.cycles(4);
        co_await g.loop(0x001D5930u);
    }
    g.write32(data + RebornData::kSource, u32(made));
    g.write32(source(), package);
    g.write32(source() + 4u, pair);
    const std::uint32_t file = g.read32(data + RebornData::kFile), entry = g.read32(file + kEntries) + g.read32(g.read32(file + kIndex) + kSecondEntry);
    g.cycles(12);
    co_await g.invoke(fn::relocate_entry_table_offsets_to_pointers_0025D510, 0x001D5960u, entry);
    g.cycles(2);
    const std::uint64_t nodes = co_await g.invoke(fn::operator_new_00100590, 0x001D5968u, kMenuBytes);
    g.cycles(2);
    if (nodes != 0u) {
        g.cycles(3);
        co_await g.invoke(fn::construct_0025E240, 0x001D597Cu, nodes, 1);
    }
    g.write32(data + RebornData::kMenu, u32(nodes));
    g.cycles(3);
    co_await g.invoke(fn::clear_fields_32_34_and_first_target_0025E010, 0x001D5988u, menu());
    g.cycles(3);
    co_await g.invoke(fn::set_word_at_8_0025D9E0, 0x001D5994u, menu(), source());
    g.cycles(3);
    co_await g.invoke(fn::menu_create_typed_node_coroutine_0025DD90, 0x001D59A0u, menu(), entry);
    g.cycles(2);
    co_await g.invoke(fn::menu_init_node_list_entries_0025DAF0, 0x001D59A8u, menu());
    const std::uint32_t held = menu(), root = held != 0u ? g.read32(held) : 0u;
    g.cycles(held != 0u ? 6 : 5);
    const std::uint64_t task = co_await g.invoke(fn::maybe_task_get_current_global_pointer_00137920, 0x001D59C0u);
    g.cycles(3);
    co_await g.invoke(fn::call_137400_then_method_72_001373A0, 0x001D59CCu, task, root);
    g.cycles(7);
    co_return g.c->r[v0].d[0];
}

// reborn_load_scene_001D42A0(a0 = escena_cinematica_combate, a1 = donde esta el lado del caido, a2 = el caido, a3 = cuantas veces se levanto ya): prepara la escena de la resurreccion con los archivos que
// ya estan leidos: el caido, su animacion, la imagen de quien le habla y el menu. Lo que pasa despues esta en RebornScene (combat_scene_clean.cpp).
Task reborn_load_scene_001D42A0(Guest &g) {
    constexpr std::uint32_t kCastBytes = 72u, kLoadMethod = 44u, kRowBytes = 28u;
    constexpr std::uint32_t kRequest = 112u;                                                      // en la pila: una peticion prestada, para leer el archivo ya descomprimido
    constexpr std::uint32_t kIndex = 20u, kEntries = 24u, kFileSize = 8u;                         // del archivo: el indice y donde empiezan los datos; de una entrada comprimida, cuanto ocupa suelta
    constexpr std::uint32_t kMotionIndex = 128u, kMotionBase = 132u;                              // de las peticiones del caido: la cuarta es la de su animacion
    constexpr std::uint32_t kTextures = 84u, kPackage = 96u, kSpeaker = 1088u;                    // de la escena, y del luchador: quien le habla
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0), fallen = g.arg(2), times = g.arg(3);
    const std::uint32_t scene = u32(self), request = c.r[sp].w[0] + kRequest;
    const auto field = [&](std::uint32_t which) { return g.read32(scene + which); };
    const auto cast = [&] { return field(escena_cinematica_combate::reparto_escena); };

    for (const std::uint32_t none : {escena_cinematica_combate::objeto_externo_primero, escena_cinematica_combate::objeto_externo_segundo}) g.write32(scene + none, 0u);
    g.write32(scene + escena_cinematica_combate::luchador_principal, u32(fallen));
    const std::uint32_t side = g.read32(g.arg(1));
    g.cycles(20);
    co_await g.invoke(fn::fighter_play_motion_002A6AA0, 0x001D42F0u, field(escena_cinematica_combate::luchador_principal), 0, 0, clean::kZero);

    // El archivo de la escena viene comprimido.
    const std::uint32_t file = g.read32(field(escena_cinematica_combate::datos_escena) + RebornData::kFile);
    const std::uint32_t packed = g.read32(file + kEntries) + g.read32(g.read32(file + kIndex));
    g.cycles(8);
    g.write32(scene + escena_cinematica_combate::archivo_descomprimido, u32(co_await g.invoke(fn::memory_alloc_from_global_heap_00100270, 0x001D4310u, g.read32(packed + kFileSize))));
    g.cycles(4);
    co_await g.invoke(fn::decompress_then_10f6e0_001892C0, 0x001D4320u, packed, field(escena_cinematica_combate::archivo_descomprimido));
    g.cycles(5);
    co_await g.invoke(g.read32(field(escena_cinematica_combate::tabla_virtual) + kLoadMethod), 0x001D4334u, self, field(escena_cinematica_combate::archivo_descomprimido));

    // El reparto: solo el caido.
    g.cycles(2);
    const std::uint64_t made = co_await g.invoke(fn::operator_new_00100590, 0x001D433Cu, kCastBytes);
    g.cycles(2);
    if (made != 0u) {
        g.cycles(2);
        co_await g.invoke(fn::construct_vtable_at_68_clear_word_0_001B8B50, 0x001D434Cu, made);
    }
    g.write32(scene + escena_cinematica_combate::reparto_escena, u32(made));
    g.cycles(3);
    co_await g.invoke(fn::clear_two_groups_of_six_flags_and_words_001B8AF0, 0x001D4358u, cast());
    g.cycles(3);
    co_await g.invoke(fn::create_array_001B7210, 0x001D4364u, cast(), 1);
    const std::uint32_t unpacked = field(escena_cinematica_combate::archivo_descomprimido);
    g.cycles(4);
    co_await g.invoke(fn::file_request_construct_00154D40, 0x001D4374u, request);
    g.write32(request + peticion_archivo::tabla_virtual, dato::tv_peticion_archivo);
    g.cycles(7);
    co_await g.invoke(fn::request_bind_header_00153FE0, 0x001D4390u, request, unpacked);
    const std::uint64_t model = fallen != 0u ? word(u32(fallen) + luchador::modelo) : 0u;
    const int extra = fallen != 0u ? 1 : 0;
    g.cycles(4 + extra);
    co_await g.invoke(fn::object_reset_mats_and_walk_001B3C60, 0x001D43A4u, self, model);
    g.cycles(5 + extra);
    co_await g.invoke(fn::object_insert_in_first_free_slot_001B7670, 0x001D43BCu, cast(), model, 0);
    const std::uint32_t requests = g.read32(field(escena_cinematica_combate::tabla_escenas) + kRowBytes * side);
    const std::uint32_t motion = g.read32(requests + kMotionBase) + g.read32(g.read32(requests + kMotionIndex));
    g.cycles(16);
    co_await g.invoke(fn::scene_create_character_motion_data_001B6F00, 0x001D43FCu, cast(), c.r[gp].w[0] - gp_::resurreccion_movimiento_nombre_a, c.r[gp].w[0] - gp_::resurreccion_movimiento_nombre_b, motion, request, times);
    g.write32(request + peticion_archivo::tabla_virtual, dato::tv_peticion_archivo);
    g.cycles(6);
    co_await g.invoke(fn::clear_fields_then_154ca0_00154110, 0x001D4448u, request);
    g.cycles(3);
    co_await g.invoke(fn::file_request_destruct_00154CD0, 0x001D4454u, request, 0);
    g.cycles(2);
    const std::uint32_t data = field(escena_cinematica_combate::datos_escena);
    co_await g.loop(0x001D4404u);

    g.cycles(4);
    co_await g.invoke(fn::reborn_create_speaker_image_001D5A00, 0x001D4414u, data, field(kPackage), field(kTextures), g.read16(fallen + kSpeaker));
    g.cycles(5);
    co_await g.invoke(fn::reborn_create_menu_001D5900, 0x001D4428u, field(escena_cinematica_combate::datos_escena), field(kTextures), g.read32(field(kPackage)));
    for (const std::uint32_t none : {escena_cinematica_combate::reloj_levantarse, escena_cinematica_combate::progreso_paso, escena_cinematica_combate::paso}) g.write32(scene + none, 0u);
    g.cycles(13);
    co_return c.r[v0].d[0];
}

// reborn_advance_stand_up_001CFD00(a0 = escena_cinematica_combate): un cuadro de la animacion de levantarse. Avanza segun progreso_paso, que en ese paso es la velocidad: la suben los botones
// (RebornScene) y aca se va frenando sola hasta que el caido se resbala hacia atras. Con ella van la camara, los actores, el aura y el volumen de la voz o del latido.
// MOD-HOOK: cuanto cuesta levantarse: kHard (desde donde frena mas), kDragHard, kDragEasy y kFastestFall. Pasado kUp ya no frena.
// MOD-HOOK: el aura crece en los cuadros de kAuraSteps.
Task reborn_advance_stand_up_001CFD00(Guest &g) {
    constexpr Float kUp{f32(50.0f)}, kHard{f32(40.0f)}, kDragHard{f32(0.1f)}, kDragEasy{f32(0.075f)}, kFastestFall{f32(-0.5f)};
    static constexpr Float kAuraSteps[] = {Float{f32(40.0f)}, Float{f32(30.0f)}, Float{f32(20.0f)}};
    constexpr Float kLength{f32(60.0f)}, kHalf{f32(0.5f)};                                        // cuadros de la animacion; el volumen va de la mitad a entero
    constexpr std::uint32_t kEntries = 104u, kEntryCount = 130u, kEntryBytes = 28u, kEntryTime = 20u;  // de la escena: una lista de lo que anima
    constexpr std::uint32_t kTracks = 16u, kActionFrame = 28u, kNoSound = 0xFFFFu, kCentre = 64u;
    constexpr std::uint32_t kClock = escena_cinematica_combate::reloj_levantarse, kSpeed = escena_cinematica_combate::progreso_paso, kPush = escena_cinematica_combate::empuje_giro;
    Cpu &c = *g.c;
    const std::uint32_t scene = u32(g.arg(0)), globals = c.r[gp].w[0];
    const auto field = [&](std::uint32_t which) { return g.read32(scene + which); };
    const auto now = [&] { return g.read_float(scene + kClock); };

    const Float frame_time = g.read_float(dato::paso_tiempo_combate), advance = g.mul(g.read_float(scene + kSpeed), frame_time);
    const bool rises = !clean::less_or_equal(c, advance, clean::kZero);
    g.cycles(13);
    if (rises) {
        g.write_float(scene + kPush, g.add(g.read_float(scene + kPush), advance));
        g.cycles(4);
        co_await g.loop(0x001CFD34u);
    }
    const Float clock = g.add(now(), advance);
    const bool down = clean::less_or_equal(c, clock, clean::kZero);
    g.cycles(6);
    g.write_float(scene + kClock, down ? clean::kZero : clock);
    if (down) {
        g.write_float(scene + kSpeed, clean::kZero);
        g.cycles(3);
        co_await g.loop(0x001CFDE0u);
    } else {
        const bool struggling = clean::less(c, clock, kUp);
        g.cycles(6);
        if (struggling) {
            const bool hard = !clean::less_or_equal(c, clock, kHard);
            c.facc = fp::ee::add(c.fcr31, 0u, field(kSpeed));
            const Float slower{fp::ee::msub(c.fcr31, c.facc, (hard ? kDragHard : kDragEasy).bits, frame_time.bits)};
            const bool too_fast = clean::less(c, slower, kFastestFall);
            g.write_float(scene + kSpeed, too_fast ? kFastestFall : slower);
            g.cycles(6 + (hard ? 9 : 8) + 7 + (too_fast ? 1 : 0));
        }
    }

    const auto entries = [&] { return g.read16(scene + kEntryCount); };
    const bool any = entries() != 0u;
    g.cycles(any ? 5 : 4);
    for (std::uint32_t which = 0u; any;) {
        const auto entry = [&] { return field(kEntries) + kEntryBytes * which; };
        g.write_float(entry() + kEntryTime, now());
        g.cycles(8);
        co_await g.invoke(fn::object_dispatch_on_kind_and_copy_001D88C0, 0x001CFE14u, entry(), globals - gp_::resurreccion_objetos_paso);
        g.cycles(5);
        if (++which >= entries()) break;
        co_await g.loop(0x001CFDF4u);
    }
    g.write_float(field(escena_cinematica_combate::controlador_camara_80) + controlador_camara::tiempo, now());
    g.cycles(any ? 7 : 6);
    co_await g.invoke(fn::camera_rig_advance_animation_001588C0, 0x001CFE64u, field(escena_cinematica_combate::controlador_camara_80), globals - gp_::resurreccion_camara_paso);

    const auto fallen = [&] { return field(escena_cinematica_combate::luchador_principal); };
    g.cycles(5);
    co_await g.invoke(fn::character_apply_value_to_child_method28_001FAB80, 0x001CFE78u, fallen() + luchador::modelo, g.read_float(dato::paso_tiempo_combate));
    const std::uint32_t fighter = fallen();
    const bool moves = g.read16(g.read32(fighter + luchador::datos_movimiento_actual) + kTracks) != 0u;
    g.cycles(6);
    if (moves) {
        const std::uint32_t action = g.read32(fighter + luchador::datos_accion_actual);
        g.cycles(action != 0u ? 4 : 3);
        if (action != 0u) g.write_float(action + kActionFrame, now());
    }
    g.cycles(4);
    co_await g.invoke(fn::scene_cast_update_animation_entries_001B7E60, 0x001CFEB0u, field(escena_cinematica_combate::reparto_escena), globals - gp_::resurreccion_actores_paso, 0);

    const Float reached = now();
    std::uint32_t aura = 0u;
    g.cycles(1);
    for (std::uint32_t step = 0u; step < std::size(kAuraSteps); ++step) {
        const bool passed = !clean::less_or_equal(c, reached, kAuraSteps[step]);
        g.cycles(6);
        if (!passed) continue;
        aura = 3u - step;
        g.cycles(aura == 1u ? 1 : 2);
        if (aura != 1u) co_await g.loop(0x001CFF00u);
        break;
    }
    g.cycles(4);
    co_await g.invoke(fn::fighter_aura_set_index_and_table_value_001F6260, 0x001CFF10u, fallen() + luchador::modelo, 0, aura);

    const Float share = g.div(now(), kLength), volume = g.mul_add(kHalf, kHalf, share);
    const std::uint32_t bank = field(escena_cinematica_combate::banco_sonido_208);
    clean::leave_in_f0(c, share);
    clean::leave_in_v1(c, kHalf.bits);
    g.cycles(13);
    if (bank != 0u) {
        const std::uint32_t sound = g.read16(scene + escena_cinematica_combate::manija_sonido);
        clean::leave_in_v1(c, kNoSound);
        g.cycles(4);
        if (sound != kNoSound) {
            g.cycles(2);
            co_await g.invoke(fn::set_voice_volume_001CC650, 0x001CFF5Cu, bank, sound, kCentre, volume);
            g.cycles(1);
        }
    }
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// cutscene_data_destroy_001D3540(a0 = escena_cinematica_combate::datos_escena, a1: positivo en 16 bits = liberar tambien la memoria): destruye los datos que comparten las escenas, con lo que armo la
// resurreccion. Con a0 en 0 no hace nada. Devuelve a0.
Task cutscene_data_destroy_001D3540(Guest &g) {
    constexpr std::uint32_t kBuffer = 4u, kTable = 20u, kSourceBytes = 12u;                       // el archivo leido, y su tabla virtual
    static constexpr ScreenPart kParts[] = {{RebornData::kMenu, 36u, 0x001D35A4u}, {RebornData::kImage, 16u, 0x001D35C4u}, {RebornData::kFile, 16u, 0x001D35E4u}};
    const std::uint64_t self = g.arg(0);
    const std::uint32_t data = u32(self);
    const bool release = i16(u32(g.arg(1))) > 0;
    g.cycles(7);
    if (self != 0u) {
        g.write32(data + kTable, dato::tv_datos_escena_cinematica);
        const std::uint32_t source = g.read32(data + RebornData::kSource);
        g.cycles(6);
        if (source != 0u) {
            for (std::uint32_t own = 0u; own < kSourceBytes; own += 4u) g.write32(source + own, 0u);
            g.cycles(4);
            co_await g.invoke(fn::operator_delete_00100400, 0x001D3584u, source);
        }
        g.write32(data + RebornData::kSource, 0u);
        for (const ScreenPart &one : kParts) {
            const std::uint32_t part = g.read32(data + one.field);
            g.cycles(4);
            if (part != 0u) co_await destroy_screen_part(g, part, one);
            g.write32(data + one.field, 0u);
        }
        g.cycles(3);
        co_await g.invoke(fn::operator_delete_array_00100380, 0x001D35F0u, g.read32(data + kBuffer));
        g.write32(data + kBuffer, 0u);
        g.cycles(4);
        if (release) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, 0x001D3608u, self);
        }
    }
    g.cycles(6);
    co_return self;
}

// ---- La presentacion ----

// match_intro_construct_001DF300(a0 = escena_combate): la presentacion de los dos luchadores antes de pelear, vacia. La crea match_state_02_introduce_fighters_00278E90 y la lleva run_match_intro_sequence_001DCBE0.
// Devuelve a0.
Task match_intro_construct_001DF300(Guest &g) {
    constexpr std::uint32_t kPosition = 80u, kTableOfVectors = 32u;                             // en la pila; y de cada bloque de vectores
    constexpr std::uint32_t kEnds[] = {112u, 96u}, kStarts[] = {64u, 48u};                      // en la pila: (0, 0, 0, 1) y (0, 0, 0, 0)
    constexpr std::uint32_t kPairs[] = {escena_combate::bloque_vec4_principal_a, escena_combate::bloque_vec4_principal_b}, kBacks[] = {0x001DF3BCu, 0x001DF400u};
    const std::uint64_t self = g.arg(0);
    const std::uint32_t scene = u32(self);
    g.cycles(6);
    co_await g.invoke(fn::construct_001B6880, 0x001DF318u, self);

    const std::uint32_t frame = g.c->r[sp].w[0];
    g.write32(scene + escena_combate::tabla_virtual, dato::tv_escena_combate);
    for (std::uint32_t field = escena_combate::tarea_escenario_224; field <= escena_combate::bufer_propio; field += 4u) g.write32(scene + field, 0u);
    for (std::uint32_t own = 0u; own < 4u; ++own) g.write8(scene + escena_combate::bandera_cambio_bando + own, 0u);
    clean::store_origin(frame + kPosition);
    g.cycles(24);
    co_await g.invoke(fn::construct_00329C10, 0x001DF378u, scene + escena_combate::bloque_vec4_secundario, frame + kPosition);
    g.write32(scene + escena_combate::bloque_vec4_secundario + kTableOfVectors, dato::tv_bloque_vec4_secundaria);
    for (std::uint32_t which = 0u; which < 2u; ++which) {
        clean::store_origin(frame + kEnds[which]);
        for (std::uint32_t part = 0u; part < 16u; part += 4u) g.write32(frame + kStarts[which] + part, 0u);
        g.cycles(17);
        co_await g.invoke(fn::object_init_with_vec4_00329B50, kBacks[which], scene + kPairs[which], frame + kStarts[which], frame + kEnds[which]);
        g.write32(scene + kPairs[which] + kTableOfVectors, dato::tv_bloque_vec4_principal);
    }
    clean::leave_in_v1(*g.c, dato::tv_bloque_vec4_principal);
    for (std::uint32_t field = 196u; field <= escena_combate::datos_entrada_b; field += 4u) g.write32(scene + field, 0u);
    for (const std::uint32_t field : {escena_combate::luchador_a, escena_combate::luchador_b, escena_combate::id_voz_a, escena_combate::id_voz_b}) g.write32(scene + field, 0u);
    g.cycles(20);
    co_return self;
}

}  // namespace
