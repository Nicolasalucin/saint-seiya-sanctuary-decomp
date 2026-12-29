// combat: lo que reproduce las escenas de una pelea (escena_cinematica_combate: Big Bang Attack, resurreccion, entrada, festejo) por fuera del cuadro a cuadro: los dibujos del aviso del boton, la
// ventana de texto, esperar los archivos, esconder todo y soltarlo, en C++ comun (etapa 4). Lo incluye overrides.cpp.
//
// Lo que pasa en cada cuadro esta en combat_scene_tasks.cpp (BigBangScene) y en combat_scene_clean.cpp (BigBangStruggle y RebornScene).
// Como leer estas funciones: el comienzo de fighter_damage_tasks.cpp.
// Comprobacion: python tools/re/etapa4_check.py 1CFF90 1D01C0 1D04D0 1D1780 1D1A90 1D3490 1D3880 1D3CF0 1D3F50 1D4150 1D4E10 1D4EA0

namespace {

// Lo que cuelga de la escena y no tiene nombre en escena_cinematica_combate.
struct Cutscene {
    static constexpr std::uint32_t kRowBytes = 28u, kRowBuffers = 4u, kRowUnpacked = 20u, kSides = 2u;       // de tabla_escenas, una fila por lado (ver SceneFiles en combat_scene_tasks.cpp)
    static constexpr std::uint32_t kRequestBytes = 36u, kRequests = 4u;                                      // cada fila tiene lugar para cuatro peticiones de archivo
    static constexpr std::uint32_t kDataImage = 8u, kDataMenu = 12u, kDataSource = 16u;                      // de datos_escena (ver RebornData en combat_screens_tasks.cpp)
    static constexpr std::uint32_t kGroupRequest = 4u, kGroupSprites = 8u;                                   // de conjunto_sprites_escena: el pedido de su archivo, y los dibujos que salen de el
    static constexpr std::uint32_t kSpriteBytes = 384u, kSpriteTable = 8u, kSpriteHide = 44u;                // de cada dibujo de arreglo_sprites
    static constexpr std::uint32_t kImageTable = 16u, kMenuTable = 36u, kVeilTable = 80u, kFadeTable = 12u, kGroupTable = 116u, kCastTable = 68u, kModelTable = 276u;  // donde guarda cada uno su tabla virtual
    static constexpr std::uint32_t kStreams = 4u, kStreamBytes = 40u, kNoVoice = 0xFFFFFFFFu;                // del reproductor de flujos
    static constexpr std::uint32_t kDestroy = 8u;                                                            // el metodo que destruye, en casi todos
    static constexpr std::uint32_t kTextures = 84u;                                                          // de la escena: el par de texturas
};
// Algo que cuelga de la escena: en que campo esta, donde tiene su tabla virtual, que metodo se le pide y el retorno.
struct CutscenePart {
    std::uint32_t field, table, slot, back;
};
template <class... A> Guest::Call call_part(Guest &g, std::uint32_t part, const CutscenePart &one, A... values) { return g.invoke(g.read32(g.read32(part + one.table) + one.slot), one.back, part, values...); }

// ---- Los dibujos del aviso del boton ----

// En el duelo de botones y en la resurreccion se ven dos dibujos por luchador, uno detras del otro en arreglo_sprites: el par es el boton y el impar, su acompaniante. Los dos salen de la misma
// textura, donde estan los cuadros de la animacion.
struct PromptSprites {
    static constexpr std::uint32_t kPerFighter = 2u;
    static constexpr std::uint32_t kReset = 20u, kRefresh = 36u;                                             // metodos
    static constexpr std::uint32_t kTexture = 160u, kWidth = 164u, kHeight = 168u, kFromX = 172u, kFromY = 176u, kToX = 180u, kToY = 184u;

    // Que pedazo de la textura muestra, sin agrandar. MOD-HOOK: donde estan los cuadros en la textura: button_piece y other_piece.
    struct Piece { Float x, y, width, height; };
    static Piece button_piece(std::uint32_t column) { return {Guest::from_int(84u * column), clean::kZero, Float{f32(83.0f)}, Float{f32(104.0f)}}; }
    static Piece other_piece(std::uint32_t column) { return {column != 0u ? Float{f32(104.0f)} : clean::kZero, Float{f32(104.0f)}, Float{f32(103.0f)}, Float{f32(95.0f)}}; }
    static void cut(Guest &g, std::uint32_t sprite, const Piece &piece) {
        g.write_float(sprite + kFromX, piece.x);
        g.write_float(sprite + kFromY, piece.y);
        g.write_float(sprite + kWidth, piece.width);
        g.write_float(sprite + kHeight, piece.height);
        g.write_float(sprite + kToX, g.add(piece.x, piece.width));
        g.write_float(sprite + kToY, g.add(piece.y, piece.height));
    }
    static Guest::Call refresh(Guest &g, std::uint32_t sprite, std::uint32_t back) { return g.invoke(g.read32(g.read32(sprite + Cutscene::kSpriteTable) + kRefresh), back, sprite); }
};

// cutscene_next_prompt_frame_001CFF90(a0 = escena_cinematica_combate, a1: distinto de 0 = los dos luchadores, 0 = solo el primero): pasa al cuadro que sigue de los dibujos del aviso. Cambian cada
// dos llamadas; el boton tiene tres cuadros, en el orden 0, 1, 0, 2, y el otro dibujo, dos.
Task cutscene_next_prompt_frame_001CFF90(Guest &g) {
    struct Backs { std::uint32_t button, other; int other_cycles; };
    static constexpr Backs kBacks[] = {{0x001D0048u, 0x001D00ACu, 25}, {0x001D013Cu, 0x001D018Cu, 20}};
    const std::uint32_t scene = u32(g.arg(0)), clock = scene + escena_cinematica_combate::contador_cuadro_sprite;
    const std::uint32_t fighters = g.arg(1) != 0u ? 2u : 1u;
    const std::uint32_t frame = (g.read16(clock) >> 1) & 3u;
    const bool pressed = (frame & 1u) != 0u;
    const auto sprite = [&](std::uint32_t which) { return g.read32(scene + escena_cinematica_combate::arreglo_sprites) + Cutscene::kSpriteBytes * which; };

    g.cycles(15);
    for (std::uint32_t fighter = 0u; fighter < fighters; ++fighter) {
        const std::uint32_t button = sprite(PromptSprites::kPerFighter * fighter);
        g.cycles((fighter != 0u ? 3 : 0) + (pressed ? 13 : 1) + 17);
        PromptSprites::cut(g, button, PromptSprites::button_piece(pressed ? 1u + (frame >> 1) : 0u));
        co_await PromptSprites::refresh(g, button, kBacks[fighter].button);
        const std::uint32_t other = sprite(PromptSprites::kPerFighter * fighter + 1u);
        g.cycles(kBacks[fighter].other_cycles);
        PromptSprites::cut(g, other, PromptSprites::other_piece(pressed ? 1u : 0u));
        co_await PromptSprites::refresh(g, other, kBacks[fighter].other);
        if (fighter == 0u) g.cycles(2);
    }
    const std::uint32_t next = g.read16(clock) + 1u;
    g.write16(clock, next);
    clean::leave_in_v1(*g.c, next);
    g.cycles(11);
    co_return g.c->r[v0].d[0];
}

// cutscene_create_prompt_sprites_001D01C0(a0 = escena_cinematica_combate, a1 = donde dice para cuantos luchadores, menos uno): crea los dibujos del aviso, dos por luchador, cada uno en su lugar.
// MOD-HOOK: donde va cada dibujo: kPlaces (los dos primeros son del primer luchador).
Task cutscene_create_prompt_sprites_001D01C0(Guest &g) {
    struct Place { Float x, y, z; std::uint32_t stack, back; int cycles, after; };                           // `stack`: donde lo arma en la pila
    static constexpr Place kPlaces[] = {{Float{f32(363.0f)}, Float{f32(336.0f)}, Float{}, 208u, 0x001D0318u, 25, 2}, {Float{f32(432.0f)}, Float{f32(340.0f)}, Float{f32(1.0f)}, 176u, 0x001D0390u, 22, 2},
                                        {Float{}, Float{f32(336.0f)}, Float{}, 192u, 0x001D0350u, 23, 2}, {Float{f32(69.0f)}, Float{f32(340.0f)}, Float{f32(1.0f)}, 160u, 0x001D03D0u, 19, 0}};
    constexpr std::uint32_t kArrayHeader = 16u, kTextureBytes = 64u, kPackage = 8u, kPackageTextures = 12u;  // operator_new_array guarda adelante cuantos hay; y del grupo de dibujos, su paquete de texturas
    Cpu &c = *g.c;
    const std::uint32_t scene = u32(g.arg(0)), frame = c.r[sp].w[0], sprites_at = scene + escena_cinematica_combate::arreglo_sprites;
    const std::uint32_t count = PromptSprites::kPerFighter * (g.read32(g.arg(1)) + 1u);
    const std::uint32_t textures = g.read32(g.read32(g.read32(scene + escena_cinematica_combate::conjunto_sprites_escena) + kPackage) + kPackageTextures);
    const std::uint32_t texture = textures + kTextureBytes * g.read32(c.r[gp].w[0] - gp_::aviso_textura);

    g.cycles(27);
    std::uint64_t sprites = co_await g.invoke(fn::operator_new_array_00100480, 0x001D022Cu, kArrayHeader + Cutscene::kSpriteBytes * count);
    g.cycles(2);
    if (sprites != 0u) {
        g.cycles(9);
        sprites = co_await g.invoke(fn::construct_new_array_001022A0, 0x001D0274u, sprites, fn::sprite_construct_0014C240, fn::sprite_destruct_0014C0B0, Cutscene::kSpriteBytes, count);
        g.cycles(2);
        co_await g.loop(0x001D0234u);
    }
    g.write32(sprites_at, u32(sprites));
    g.write32(scene + escena_cinematica_combate::cantidad_sprites, count);
    g.cycles(5);
    if (i32(count) > 0) {
        g.cycles(5);
        for (std::uint32_t which = 0u;;) {
            const auto sprite = [&] { return g.read32(sprites_at) + Cutscene::kSpriteBytes * which; };
            const std::uint32_t fresh = sprite();
            g.cycles(6);
            co_await g.invoke(g.read32(g.read32(fresh + Cutscene::kSpriteTable) + PromptSprites::kReset), 0x001D02A8u, fresh);
            g.write32(sprite() + PromptSprites::kTexture, texture);
            if (which < std::size(kPlaces)) {
                const Place &place = kPlaces[which];
                const std::uint32_t position = frame + place.stack;
                const Float vector[] = {place.x, place.y, place.z, clean::kOne};
                for (std::uint32_t i = 0u; i < 4u; ++i) g.write_float(position + 4u * i, vector[i]);
                g.cycles(place.cycles);
                co_await g.invoke(fn::sprite_set_position_0014C5C0, place.back, sprite(), position);
                g.cycles(place.after);
            } else {
                g.cycles(15);
            }
            const bool button = which % PromptSprites::kPerFighter == 0u;
            const std::uint32_t placed = sprite();
            PromptSprites::cut(g, placed, button ? PromptSprites::button_piece(0u) : PromptSprites::other_piece(0u));
            g.cycles(button ? 23 : 24);
            co_await PromptSprites::refresh(g, placed, button ? 0x001D0488u : 0x001D0430u);
            g.cycles(button ? 4 : 6);
            if (i32(++which) >= i32(count)) break;
            co_await g.loop(0x001D0290u);
        }
        g.cycles(2);
        co_await g.loop(0x001D0248u);
    }
    clean::leave_in_v1(c, 0u);
    g.cycles(13);
    co_return c.r[v0].d[0];
}

// ---- La ventana de texto ----

// cutscene_open_text_001D04D0(a0 = escena_cinematica_combate, a1 = el archivo con los textos, a2 = que renglon, 16 bits): abre la ventana con lo que se dice en la escena, en el idioma de los textos.
// MOD-HOOK: donde va el texto: kBelow, cuanto mas abajo que las demas ventanas (dato::ventana_texto_lugar).
Task cutscene_open_text_001D04D0(Guest &g) {
    constexpr Float kBelow{f32(24.0f)};
    constexpr std::uint32_t kHolderBytes = 4u, kWindowBytes = 976u;
    constexpr std::uint32_t kRequest = 112u, kPlace = 160u, kPlaceCopy = 176u, kStart = 200u;                // en la pila
    constexpr std::uint32_t kOffsets = 20u, kBase = 24u, kThird = 28u, kHalves = 32u;                        // de la peticion: donde esta el indice del archivo, y donde empiezan sus datos
    constexpr std::uint32_t kChooseLine = 180u, kOpen = 372u;                                                // metodos de la ventana
    Cpu &c = *g.c;
    const std::uint32_t scene = u32(g.arg(0)), file = u32(g.arg(1)), line = u32(g.arg(2)) & 0xFFFFu, frame = c.r[sp].w[0], request = frame + kRequest;
    const auto window = [&] { return g.read32(scene + escena_cinematica_combate::ventana_texto_216); };
    const auto method = [&](std::uint32_t slot) { return g.read32(g.read32(window() + ventana_de_dialogo::tabla_virtual) + slot); };

    g.cycles(13);
    const std::uint64_t holder = co_await g.invoke(fn::operator_new_00100590, 0x001D0504u, kHolderBytes);
    g.cycles(2);
    if (holder != 0u) {
        g.write32(holder, file);
        g.cycles(2);
        co_await g.loop(0x001D050Cu);
    }
    g.write32(scene + escena_cinematica_combate::bufer_liberado_al_salir, u32(holder));
    g.cycles(3);
    const std::uint64_t made = co_await g.invoke(fn::operator_new_00100590, 0x001D0518u, kWindowBytes);
    g.cycles(2);
    if (made != 0u) {
        g.cycles(3);
        co_await g.invoke(fn::construct_003322B0, 0x001D052Cu, made, 1);
    }
    g.write32(scene + escena_cinematica_combate::ventana_texto_216, u32(made));

    const Float place[] = {g.add(g.read_float(dato::ventana_texto_lugar), clean::kZero), g.add(g.read_float(dato::ventana_texto_lugar + 4u), kBelow), g.read_float(c.r[gp].w[0] - gp_::escena_texto_z), clean::kOne};
    for (std::uint32_t i = 0u; i < 4u; ++i) g.write_float(frame + kPlaceCopy + 4u * i, place[i]);
    g.copy128(frame + kPlaceCopy, frame + kPlace, v0);
    g.write_float(frame + kStart, g.read_float(dato::posicion_inicial_ventana_x));
    g.write_float(frame + kStart + 4u, g.read_float(dato::posicion_inicial_ventana_y));
    g.cycles(30);
    const std::uint64_t game = co_await g.invoke(fn::get_game_001363C0, 0x001D05A4u);

    // El texto en el idioma elegido: el archivo trae uno por idioma, y se lo busca con una peticion prestada.
    const std::uint32_t entries = g.read32(game), language = g.read16(c.r[gp].w[0] - gp_::idioma_textos), text_at = g.read32(scene + escena_cinematica_combate::bufer_liberado_al_salir);
    g.cycles(5);
    co_await g.invoke(fn::file_request_construct_00154D40, 0x001D05B8u, request);
    g.write32(request + peticion_archivo::tabla_virtual, dato::tv_peticion_archivo);
    for (const std::uint32_t empty : {kOffsets, kBase, kThird}) g.write32(request + empty, 0u);
    for (const std::uint32_t empty : {kHalves, kHalves + 2u}) g.write16(request + empty, 0u);
    g.cycles(12);
    co_await g.invoke(fn::request_bind_header_00153FE0, 0x001D05E8u, request, g.read32(text_at));
    const std::uint32_t text = g.read32(request + kBase) + g.read32(g.read32(request + kOffsets) + 4u * language);
    g.write32(request + peticion_archivo::tabla_virtual, dato::tv_peticion_archivo);
    g.cycles(13);
    co_await g.invoke(fn::clear_fields_then_154ca0_00154110, 0x001D0694u, request);
    g.cycles(3);
    co_await g.invoke(fn::file_request_destruct_00154CD0, 0x001D06A0u, request, 0);
    g.cycles(2);
    co_await g.loop(0x001D0608u);

    g.cycles(2);
    const std::uint64_t entry = co_await g.invoke(fn::get_entry_pointer_by_remapped_index_0025CB70, 0x001D0610u, entries, 1);
    g.cycles(8);
    co_await g.invoke(fn::dialogue_text_window_create_and_layout_00331E70, 0x001D0630u, window(), frame + kPlace, frame + kStart, 1, entry, text, g.read32(scene + Cutscene::kTextures));
    g.cycles(5);
    co_await g.invoke(method(kChooseLine), 0x001D0644u, window(), line);
    g.cycles(2);
    const std::uint64_t again = co_await g.invoke(fn::get_game_001363C0, 0x001D064Cu);
    const std::uint32_t camera = g.read32(again + juego::camara_principal);
    g.cycles(camera != 0u ? 9 : 8);
    co_await g.invoke(method(kOpen), 0x001D0670u, window(), camera != 0u ? camera + camara::gestor_tareas : 0u);
    g.cycles(10);
    co_return c.r[v0].d[0];
}

// ---- Esperar los archivos y la voz ----

// cutscene_are_files_loading_001D4EA0(a0 = escena_cinematica_combate): 1 si todavia falta leer algo de lo que pidio combat_load_scene_files_coroutine_001D50F0. Cuando termina, cierra las peticiones y
// crea los dibujos con el archivo que llego.
Task cutscene_are_files_loading_001D4EA0(Guest &g) {
    constexpr std::uint32_t kIsLoading = 24u, kClose = 28u, kLoaderBytes = 24u;                              // los dos primeros, metodos de una peticion
    constexpr std::uint32_t kSameCharacter = 336u;                                                           // los dos lados tienen el mismo personaje: sus archivos se leyeron una vez
    Cpu &c = *g.c;
    const std::uint32_t scene = u32(g.arg(0));
    const auto field = [&](std::uint32_t which) { return g.read32(scene + which); };
    const auto method = [&](std::uint32_t request, std::uint32_t slot) { return g.read32(g.read32(request + peticion_archivo::tabla_virtual) + slot); };
    bool loading = false;

    const std::uint32_t data = field(escena_cinematica_combate::datos_escena);
    g.cycles(11);
    if (data != 0u) {
        const std::uint32_t request = g.read32(data);
        g.cycles(3);
        if (request != 0u) {
            g.cycles(4);
            loading = (co_await g.invoke(method(request, kIsLoading), 0x001D4EE8u, request)) != 0u;
            g.cycles(2);
        }
        if (loading) {
            g.cycles(14);
            co_return 1u;
        }
        g.cycles(2);
        co_await g.loop(0x001D4EF4u);
        g.cycles(2);
    }

    const bool has_rows = field(escena_cinematica_combate::tabla_escenas) != 0u;
    g.cycles(3);
    if (has_rows) {
        g.cycles(2);
        for (std::uint32_t side = 0u;;) {
            const std::uint32_t row = field(escena_cinematica_combate::tabla_escenas) + Cutscene::kRowBytes * side;
            const bool has_requests = g.read32(row) != 0u;
            g.cycles(has_requests ? 8 : 5);
            for (std::uint32_t slot = 0u; has_requests;) {
                const auto request = [&] { return g.read32(row) + Cutscene::kRequestBytes * slot; };
                const std::uint32_t asked = request();
                const bool in_use = g.read8(asked) != 0u;
                g.cycles(5);
                if (in_use) {
                    g.cycles(4);
                    loading = (co_await g.invoke(method(asked, kIsLoading), 0x001D5088u, asked)) != 0u;
                    g.cycles(2);
                    if (loading) {
                        g.cycles(2);
                        co_await g.loop(0x001D4F70u);
                        g.cycles(13);
                        co_return 1u;
                    }
                    const std::uint32_t done = request();
                    g.cycles(6);
                    co_await g.invoke(method(done, kClose), 0x001D50A8u, done);
                    g.cycles(2);
                    co_await g.loop(0x001D4F58u);
                } else {
                    g.cycles(1);
                }
                g.cycles(4);
                if (++slot == Cutscene::kRequests) break;
                co_await g.loop(0x001D4F40u);
            }
            g.cycles(8);
            if (++side == Cutscene::kSides) break;
            co_await g.loop(0x001D4F20u);
        }
        const bool share = g.read8(scene + kSameCharacter) != 0u;
        g.cycles(3);
        if (share) {
            // El segundo lado usa lo que leyo el primero.
            const std::uint32_t first = field(escena_cinematica_combate::tabla_escenas), second = first + Cutscene::kRowBytes;
            g.cycles(4);
            for (std::uint32_t slot = 0u;;) {
                g.cycles(4);
                co_await g.invoke(fn::request_bind_header_00153FE0, 0x001D4FB4u, g.read32(second) + Cutscene::kRequestBytes * slot, g.read32(first + Cutscene::kRowBuffers + 4u * slot));
                g.cycles(5);
                if (++slot == Cutscene::kRequests) break;
                co_await g.loop(0x001D4FA4u);
            }
            g.write8(scene + kSameCharacter, 0u);
            g.cycles(1);
        }
    }

    const std::uint32_t waiting = field(escena_cinematica_combate::conjunto_sprites_escena);
    g.cycles(3);
    if (waiting == 0u) {
        g.cycles(11);
        co_return 0u;
    }
    const std::uint32_t request = g.read32(waiting + Cutscene::kGroupRequest);
    g.cycles(3);
    if (request != 0u) {
        g.cycles(4);
        loading = (co_await g.invoke(method(request, kIsLoading), 0x001D4FF4u, request)) != 0u;
        g.cycles(2);
    }
    if (loading) {
        g.cycles(13);
        co_return 1u;
    }
    g.cycles(2);
    co_await g.loop(0x001D5000u);

    const std::uint32_t group = field(escena_cinematica_combate::conjunto_sprites_escena), textures = field(Cutscene::kTextures);
    const bool arrived = g.read32(group + Cutscene::kGroupRequest) != 0u;
    g.cycles(6);
    if (arrived) {
        g.cycles(2);
        const std::uint64_t loader = co_await g.invoke(fn::operator_new_00100590, 0x001D5020u, kLoaderBytes);
        g.cycles(2);
        if (loader != 0u) {
            g.cycles(2);
            co_await g.invoke(fn::construct_zeroed_loader_with_vtable_002242F0, 0x001D5030u, loader);
        }
        g.write32(group + Cutscene::kGroupSprites, u32(loader));
        g.cycles(8);
        co_await g.invoke(fn::entries_dispatch_002240F0, 0x001D5050u, g.read32(group + Cutscene::kGroupSprites), g.read32(group), textures, c.r[gp].w[0] - gp_::escena_dibujos_opcion_a,
                          c.r[gp].w[0] - gp_::escena_dibujos_opcion_b, 0);
        const std::uint32_t used = g.read32(group + Cutscene::kGroupRequest);
        g.cycles(3);
        if (used != 0u) {
            g.cycles(4);
            co_await g.invoke(method(used, Cutscene::kDestroy), 0x001D506Cu, used, 1);
        }
        g.write32(group + Cutscene::kGroupRequest, 0u);
        g.cycles(1);
    }
    g.cycles(11);
    co_return 0u;
}

// cutscene_is_voice_ready_001D4E10(a0 = escena_cinematica_combate): 1 si la primera voz de la escena ya se puede oir; 0 si falta o si no hay.
Task cutscene_is_voice_ready_001D4E10(Guest &g) {
    const std::uint32_t voice_at = u32(g.arg(0)) + escena_cinematica_combate::flujo_sonido_primero, asked = g.read32(voice_at);
    g.cycles(7);
    if (asked == Cutscene::kNoVoice) {
        clean::leave_in_v1(*g.c, word(asked));
        g.cycles(5);
        co_return 0u;
    }
    g.cycles(2);
    co_await g.invoke(fn::get_game_001363C0, 0x001D4E34u);
    g.cycles(2);
    const std::uint64_t game = co_await g.invoke(fn::get_game_001363C0, 0x001D4E3Cu);
    const std::uint32_t voice = g.read32(voice_at), player = g.read32(game + juego::reproductor_flujos);
    bool ready = false;
    g.cycles(3);
    if (i32(voice) >= 0) {
        g.cycles(6);
        ready = ((co_await g.invoke(fn::stream_state_ready_001CF190, 0x001D4E60u, g.read32(player + Cutscene::kStreams) + Cutscene::kStreamBytes * voice)).v0 & 0xFFu) != 0u;
    }
    g.cycles(ready ? 10 : 9);
    co_return ready ? 1u : 0u;
}

// ---- Un empujon al cuerpo ----

// cutscene_send_body_direction_001D1A90(a0 = escena_cinematica_combate): mientras corre la escena de un Big Bang Attack contra el personaje 4 (BigBangScene::play), le pasa a algo que cuelga del rival
// (luchador +3584; no se sabe que es) una direccion fija respecto de su torso, ya girada como el torso, con fuerza 0,5.
Task cutscene_send_body_direction_001D1A90(Guest &g) {
    constexpr Float kForward{f32(1.0f)}, kUp{f32(0.25f)}, kStrength{f32(0.5f)};
    constexpr std::uint32_t kUpperBody = 12u, kBoneMatrix = 64u;                                             // en nombres_nodo_esqueleto, h_jnt_ubody; y del nodo, su matriz
    constexpr std::uint32_t kHanging = 3584u, kHangingTable = 168u, kPush = 44u;
    constexpr std::uint32_t kTurn = 32u, kUnit = 96u, kLocal = 112u, kUnitCopy = 128u, kWorld = 144u, kWorldCopy = 160u, kTurnCopy = 176u;  // en la pila
    Cpu &c = *g.c;
    const std::uint32_t frame = c.r[sp].w[0], rival = g.read32(u32(g.arg(0)) + escena_cinematica_combate::luchador_rival), model = rival + luchador::modelo;

    g.cycles(8);
    const std::uint64_t bone = co_await g.invoke(fn::model_find_part_by_32_bytes_0014F080, 0x001D1AB0u, model, g.read32(dato::nombres_nodo_esqueleto + kUpperBody));
    g.cycles(3);
    const std::uint32_t node = u32(co_await g.invoke(fn::get_272_byte_element_at_868_0014F060, 0x001D1ABCu, model, bone & 0xFFFFu));
    g.cycles(3);
    co_await g.invoke(fn::mat4_copy_00137CA0, 0x001D1AC8u, frame + kTurn, node + kBoneMatrix);
    // Solo el giro: sin el lugar.
    g.cycles(2);
    const std::uint64_t place = co_await g.invoke(fn::get_address_at_offset_48_00145530, 0x001D1AD0u, frame + kTurn);
    g.cycles(2);
    co_await g.invoke(fn::vec4_set_origin_00145500, 0x001D1AD8u, place);
    g.cycles(3);
    co_await g.invoke(fn::mat4_copy_00137CA0, 0x001D1AE4u, frame + kTurnCopy, frame + kTurn);

    const Float direction[] = {kForward, kUp, clean::kZero, clean::kOne};
    for (std::uint32_t i = 0u; i < 4u; ++i) g.write_float(frame + kLocal + 4u * i, direction[i]);
    g.copy128(frame + kLocal, frame + kUnit, v0);
    g.cycles(14);
    co_await g.invoke(fn::vec3_normalize_00323F00, 0x001D1B1Cu, frame + kUnit);
    g.copy128(frame + kUnit, frame + kUnitCopy, v0);
    g.cycles(11);
    co_await g.invoke(fn::vec4_transform_mat4_003239D0, 0x001D1B48u, frame + kWorld, frame + kUnitCopy, frame + kTurnCopy);
    g.copy128(frame + kWorld, frame + kWorldCopy, v1);
    const std::uint32_t hanging = g.read32(rival + kHanging);
    g.cycles(10);
    if (hanging != 0u) {
        g.cycles(6);
        co_await g.invoke(g.read32(g.read32(hanging + kHangingTable) + kPush), 0x001D1B88u, hanging, frame + kWorldCopy, kStrength);
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// ---- Esconder ----

// cutscene_base_hide_001D4150(a0 = escena_cinematica_combate, a1 = lo que recibe cada actor al esconderse): apaga todo lo que se ve de la escena y devuelve la camara a la del combate. Cuando
// terminan de irse contesta cutscene_base_is_gone_001D3F50. Es el metodo +60 de su tabla.
Task cutscene_base_hide_001D4150(Guest &g) {
    static constexpr CutscenePart kImage{Cutscene::kDataImage, Cutscene::kImageTable, 24u, 0x001D41B0u};
    static constexpr CutscenePart kText{escena_cinematica_combate::ventana_texto_216, ventana_de_dialogo::tabla_virtual, 376u, 0x001D41CCu}, kVeil{escena_cinematica_combate::sprite_fundido, Cutscene::kVeilTable, 20u, 0x001D41E8u};
    static constexpr CutscenePart kFade{escena_cinematica_combate::fundido_pantalla_232, Cutscene::kFadeTable, 24u, 0x001D4204u}, kGroup{escena_cinematica_combate::conjunto_sprites_escena, Cutscene::kGroupTable, 16u, 0x001D4220u};
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0), argument = g.arg(1);
    const std::uint32_t scene = u32(self);

    g.write32(c.r[gp].w[0] - gp_::puntero_camara, g.read32(scene + escena_cinematica_combate::camara_escena));
    const std::uint32_t data = g.read32(scene + escena_cinematica_combate::datos_escena);
    g.cycles(12);
    if (data != 0u) {
        const std::uint32_t menu = g.read32(data + Cutscene::kDataMenu);
        g.cycles(3);
        if (menu != 0u) {
            g.cycles(2);
            co_await g.invoke(fn::menu_typed_nodes_call_method_232_0025DA80, 0x001D4194u, menu);
        }
        const std::uint32_t image = g.read32(data + kImage.field);
        g.cycles(3);
        if (image != 0u) {
            g.cycles(4);
            co_await call_part(g, image, kImage, argument);
        }
    }
    for (const CutscenePart &one : {kText, kVeil, kFade, kGroup}) {
        const std::uint32_t part = g.read32(scene + one.field);
        g.cycles(3);
        if (part == 0u) continue;
        g.cycles(4);
        if (one.field == kVeil.field) {
            co_await call_part(g, part, one, 0);
        } else {
            co_await call_part(g, part, one);
        }
    }
    const auto sprites = [&] { return g.read32(scene + escena_cinematica_combate::arreglo_sprites); };
    const auto count = [&] { return i32(g.read32(scene + escena_cinematica_combate::cantidad_sprites)); };
    const bool has_sprites = sprites() != 0u;
    g.cycles(3);
    if (has_sprites) {
        const bool any = count() > 0;
        g.cycles(any ? 5 : 4);
        for (std::uint32_t which = 0u; any;) {
            const std::uint32_t sprite = sprites() + Cutscene::kSpriteBytes * which;
            g.cycles(6);
            co_await call_part(g, sprite, {0u, Cutscene::kSpriteTable, Cutscene::kSpriteHide, 0x001D4258u});
            g.cycles(5);
            if (i32(++which) >= count()) {
                g.cycles(1);
                break;
            }
            co_await g.loop(0x001D4240u);
        }
    }
    g.cycles(3);
    co_await g.invoke(fn::scene_start_components_if_ready_001AFD70, 0x001D427Cu, self, argument);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// reborn_hide_scene_001D1780(a0 = escena_cinematica_combate, a1 = lo que recibe cada actor al esconderse): termina la escena de la resurreccion: los actores vuelven a la vista del combate, la camara
// de la escena vuelve a ser la del combate, y se esconde lo demas.
Task reborn_hide_scene_001D1780(Guest &g) {
    constexpr std::uint32_t kEntries = 104u, kEntryCount = 130u, kEntryBytes = 28u, kEntryValue = 16u;       // de la escena: una lista de lo que anima
    constexpr std::uint32_t kHideMethod = 60u;                                                               // cutscene_base_hide_001D4150
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0), argument = g.arg(1);
    const std::uint32_t scene = u32(self);
    const auto field = [&](std::uint32_t which) { return g.read32(scene + which); };

    g.cycles(11);
    co_await g.invoke(fn::scene_cast_reset_fighters_per_entry_001B77F0, 0x001D17ACu, field(escena_cinematica_combate::reparto_escena), field(escena_cinematica_combate::vista_camara_combate));
    const auto entries = [&] { return g.read16(scene + kEntryCount); };
    const bool any = entries() != 0u;
    g.cycles(any ? 5 : 4);
    for (std::uint32_t which = 0u; any;) {
        const std::uint32_t value = g.read32(field(kEntries) + kEntryBytes * which + kEntryValue);
        g.cycles(5);
        co_await g.invoke(fn::scene_cast_call_method168_per_entry_001B6D70, 0x001D17D4u, field(escena_cinematica_combate::reparto_escena), value);
        g.cycles(5);
        if (++which >= entries()) break;
        co_await g.loop(0x001D17C0u);
    }
    g.write32(scene + escena_cinematica_combate::controlador_camara_80, field(escena_cinematica_combate::camara_escena) + camara::controlador);
    g.cycles(8);
    co_await g.invoke(g.read32(field(escena_cinematica_combate::tabla_virtual) + kHideMethod), 0x001D1808u, self, argument);

    std::uint32_t left = field(escena_cinematica_combate::arreglo_sprites);
    g.cycles(3);
    if (left != 0u) {
        left = field(escena_cinematica_combate::cantidad_sprites);
        const bool some = i32(left) > 0;
        g.cycles(some ? 5 : 4);
        for (std::uint32_t which = 0u; some;) {
            const std::uint32_t sprite = field(escena_cinematica_combate::arreglo_sprites) + Cutscene::kSpriteBytes * which;
            g.cycles(6);
            co_await call_part(g, sprite, {0u, Cutscene::kSpriteTable, Cutscene::kSpriteHide, 0x001D1840u});
            g.cycles(5);
            if (i32(++which) >= i32(field(escena_cinematica_combate::cantidad_sprites))) {
                left = 0u;
                g.cycles(1);
                break;
            }
            co_await g.loop(0x001D1828u);
        }
    }
    clean::leave_in_v1(c, word(left));
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// cutscene_base_is_gone_001D3F50(a0 = escena_cinematica_combate): 1 si ya no queda nada de la escena a la vista y se la puede soltar. A los nodos de dibujo de la resurreccion, cuando terminan, los
// destruye aca mismo. Es el metodo +68 de su tabla.
Task cutscene_base_is_gone_001D3F50(Guest &g) {
    static constexpr CutscenePart kImage{Cutscene::kDataImage, Cutscene::kImageTable, 28u, 0x001D3FACu}, kMenu{Cutscene::kDataMenu, Cutscene::kMenuTable, Cutscene::kDestroy, 0x001D4030u};
    static constexpr CutscenePart kParts[] = {{escena_cinematica_combate::ventana_texto_216, ventana_de_dialogo::tabla_virtual, 364u, 0x001D3FE4u}, {escena_cinematica_combate::sprite_fundido, Cutscene::kModelTable, 28u, 0x001D4068u},
                                              {escena_cinematica_combate::fundido_pantalla_232, Cutscene::kFadeTable, 32u, 0x001D4094u}, {escena_cinematica_combate::conjunto_sprites_escena, Cutscene::kGroupTable, 20u, 0x001D40C0u}};
    constexpr std::uint32_t kNodeCommand = 0u, kNodeState = 48u, kClosed = 4u;                               // del primer nodo: lo que se le pide (std::uint16_t) y en que esta
    const std::uint64_t self = g.arg(0);
    const std::uint32_t scene = u32(self), data = g.read32(scene + escena_cinematica_combate::datos_escena);

    g.cycles(7);
    if (data != 0u) {
        const auto menu = [&] { return g.read32(data + kMenu.field); };
        const std::uint32_t asked = menu();
        bool gone = true;
        g.cycles(3);
        if (asked != 0u) {
            g.cycles(2);
            gone = (co_await g.invoke(fn::all_kind2_0025D9F0, 0x001D3F80u, asked)) != 0u;
            g.cycles(gone ? 5 : 4);
            if (gone) {
                g.write16(g.read32(menu()) + kNodeCommand, kClosed);
                clean::leave_in_v1(*g.c, kClosed);
                const std::uint32_t closing = menu();
                gone = g.read32(g.read32(closing) + kNodeState) == kClosed;
                g.cycles(8);
                if (gone) {
                    if (closing != 0u) {
                        g.cycles(4);
                        co_await call_part(g, closing, kMenu, 1);
                    }
                    g.write32(data + kMenu.field, 0u);
                    g.cycles(2);
                    co_await g.loop(0x001D3F90u);
                } else {
                    co_await g.loop(0x001D3FB8u);
                }
            }
        }
        if (gone) {
            const std::uint32_t image = g.read32(data + kImage.field);
            g.cycles(3);
            if (image != 0u) {
                g.cycles(4);
                gone = (co_await call_part(g, image, kImage)) != 0u;
                g.cycles(gone ? 2 : 3);
            }
            if (gone) {
                g.cycles(2);
                co_await g.loop(0x001D3FB8u);
            }
        }
        g.cycles(2);
        if (!gone) {
            g.cycles(7);
            co_return 0u;
        }
    }
    bool gone = true;
    for (const CutscenePart &one : kParts) {
        std::uint32_t part = g.read32(scene + one.field);
        g.cycles(3);
        if (part == 0u) continue;
        const bool veil = one.field == escena_cinematica_combate::sprite_fundido;                            // al velo se le pregunta por su modelo
        if (veil) part = g.read32(part);
        g.cycles(veil ? 5 : 4);
        gone = (co_await call_part(g, part, one)) != 0u;
        g.cycles(2);
        if (!gone) break;
    }
    if (gone) {
        g.cycles(2);
        gone = (co_await g.invoke(fn::scene_check_all_components_ready_001AFBF0, 0x001D40D8u, self)) != 0u;
        g.cycles(gone ? 3 : 2);
    }
    g.cycles(gone ? 5 : 7);
    co_return gone ? 1u : 0u;
}

// ---- Soltar ----

// cutscene_base_empty_001D3CF0(a0 = escena_cinematica_combate): suelta lo que tiene la escena que se esta mostrando y calla sus voces; quedan los archivos leidos, para la que sigue. Es el metodo +36
// de su tabla.
Task cutscene_base_empty_001D3CF0(Guest &g) {
    static constexpr CutscenePart kDataParts[] = {{Cutscene::kDataMenu, Cutscene::kMenuTable, Cutscene::kDestroy, 0x001D3DE0u}, {Cutscene::kDataImage, Cutscene::kImageTable, Cutscene::kDestroy, 0x001D3E00u}};
    static constexpr CutscenePart kFade{escena_cinematica_combate::fundido_pantalla_232, Cutscene::kFadeTable, Cutscene::kDestroy, 0x001D3E2Cu};
    static constexpr CutscenePart kCast{escena_cinematica_combate::reparto_escena, Cutscene::kCastTable, Cutscene::kDestroy, 0x001D3E60u};
    static constexpr CutscenePart kText{escena_cinematica_combate::ventana_texto_216, ventana_de_dialogo::tabla_virtual, 156u, 0x001D3E94u};
    struct Voice { std::uint32_t field, seconds_at, back_first, back_second, back_fade, label; };
    static constexpr Voice kVoices[] = {{escena_cinematica_combate::flujo_sonido_primero, 76u, 0x001D3D14u, 0x001D3D1Cu, 0x001D3EC4u, 0x001D3D28u},
                                        {escena_cinematica_combate::flujo_sonido_segundo, 72u, 0x001D3D7Cu, 0x001D3D84u, 0x001D3EE8u, 0x001D3D90u}};
    constexpr std::uint32_t kSoundTimer = 36u;                                                               // de luchador::peticion_sonido
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t scene = u32(self);
    const auto field = [&](std::uint32_t which) { return g.read32(scene + which); };

    for (const Voice &one : kVoices) {
        const bool first = one.field == kVoices[0].field;
        g.write32(c.r[sp].w[0] + one.seconds_at, 0u);                                                        // en cuantos segundos se calla: ya
        const std::uint32_t voice = field(one.field);
        g.cycles(first ? 9 : 3);
        co_await g.invoke(fn::get_game_001363C0, one.back_first);
        g.cycles(2);
        const std::uint64_t game = co_await g.invoke(fn::get_game_001363C0, one.back_second);
        const std::uint32_t player = g.read32(game + juego::reproductor_flujos);
        g.cycles(2);
        if (i32(voice) >= 0) {
            g.cycles(7);
            co_await g.invoke(fn::update_fade_001CF3B0, one.back_fade, g.read32(player + Cutscene::kStreams) + Cutscene::kStreamBytes * voice, c.r[sp].w[0] + one.seconds_at);
            g.cycles(2);
        } else {
            g.cycles(1);
        }
        const std::uint32_t fighter = field(escena_cinematica_combate::luchador_principal);
        if (i32(voice) >= 0) co_await g.loop(one.label);
        if (!first) break;
        g.cycles(2);
        if (fighter == 0u) continue;
        const std::uint32_t sound = g.read32(fighter + luchador::peticion_sonido);
        g.cycles(3);
        if (sound != 0u) {
            g.write32(sound + kSoundTimer, 0u);
            g.cycles(6);
            co_await g.invoke(fn::reset_timer_fields_from_descriptor_0034B180, 0x001D3D70u, sound + kSoundTimer);
        }
    }
    for (const Voice &one : kVoices) g.write32(scene + one.field, Cutscene::kNoVoice);

    const std::uint32_t data = field(escena_cinematica_combate::datos_escena);
    g.cycles(5);
    if (data != 0u) {
        const std::uint32_t source = g.read32(data + Cutscene::kDataSource);
        g.cycles(3);
        if (source != 0u) {
            for (std::uint32_t own = 0u; own < 12u; own += 4u) g.write32(source + own, 0u);
            g.cycles(4);
            co_await g.invoke(fn::operator_delete_00100400, 0x001D3DC0u, source);
        }
        g.write32(data + Cutscene::kDataSource, 0u);
        for (const CutscenePart &one : kDataParts) {
            const std::uint32_t part = g.read32(data + one.field);
            g.cycles(4);
            if (part != 0u) {
                g.cycles(4);
                co_await call_part(g, part, one, 1);
            }
            g.write32(data + one.field, 0u);
        }
        g.cycles(1);
    }

    const bool has_rows = field(escena_cinematica_combate::tabla_escenas) != 0u;
    g.cycles(has_rows ? 5 : 4);
    for (std::uint32_t side = 0u; has_rows;) {
        const auto unpacked = [&] { return field(escena_cinematica_combate::tabla_escenas) + Cutscene::kRowBytes * side + Cutscene::kRowUnpacked; };
        g.cycles(4);
        co_await g.invoke(fn::operator_delete_array_00100380, 0x001D3F08u, g.read32(unpacked()));
        g.write32(unpacked(), 0u);
        g.cycles(7);
        if (++side == Cutscene::kSides) break;
        co_await g.loop(0x001D3EF8u);
    }
    if (has_rows) g.cycles(2);
    const std::uint32_t fade = field(kFade.field);
    if (has_rows) co_await g.loop(0x001D3E14u);
    g.cycles(2);
    if (fade != 0u) {
        g.cycles(4);
        co_await call_part(g, fade, kFade, 1);
    }
    g.write32(scene + kFade.field, 0u);
    g.cycles(3);
    co_await g.invoke(fn::call_methods_001B56C0, 0x001D3E38u, self);
    g.cycles(2);
    co_await g.invoke(fn::operator_delete_array_00100380, 0x001D3E40u, field(escena_cinematica_combate::archivo_descomprimido));
    g.write32(scene + escena_cinematica_combate::archivo_descomprimido, 0u);
    const std::uint32_t cast = field(kCast.field);
    g.cycles(4);
    if (cast != 0u) {
        g.cycles(4);
        co_await call_part(g, cast, kCast, 1);
    }
    g.write32(scene + kCast.field, 0u);
    g.cycles(5);
    co_await g.invoke(fn::destroy_new_array_00101F90, 0x001D3E74u, field(escena_cinematica_combate::arreglo_sprites), fn::sprite_destruct_0014C0B0);
    g.write32(scene + escena_cinematica_combate::arreglo_sprites, 0u);
    const std::uint32_t text = field(kText.field);
    g.cycles(4);
    if (text != 0u) {
        g.cycles(4);
        co_await call_part(g, text, kText, 1);
    }
    g.write32(scene + kText.field, 0u);
    g.cycles(3);
    co_await g.invoke(fn::operator_delete_00100400, 0x001D3EA0u, field(escena_cinematica_combate::bufer_liberado_al_salir));
    g.write32(scene + escena_cinematica_combate::bufer_liberado_al_salir, 0u);
    g.cycles(8);
    co_return c.r[v0].d[0];
}

// cutscene_base_free_001D3490(a0 = escena_cinematica_combate): vacia la escena y suelta tambien los archivos y los dibujos que comparten todas. Es el metodo +24 de su tabla.
Task cutscene_base_free_001D3490(Guest &g) {
    static constexpr CutscenePart kParts[] = {{escena_cinematica_combate::conjunto_sprites_escena, Cutscene::kGroupTable, Cutscene::kDestroy, 0x001D34E4u}, {escena_cinematica_combate::sprite_fundido, Cutscene::kVeilTable, Cutscene::kDestroy, 0x001D3504u},
                                              {escena_cinematica_combate::datos_escena, 20u, Cutscene::kDestroy, 0x001D3524u}};
    constexpr std::uint32_t kEmptyMethod = 36u;                                                              // cutscene_base_empty_001D3CF0
    const std::uint64_t self = g.arg(0);
    const std::uint32_t scene = u32(self);

    g.cycles(7);
    co_await g.invoke(g.read32(g.read32(scene + escena_cinematica_combate::tabla_virtual) + kEmptyMethod), 0x001D34ACu, self);
    g.cycles(2);
    co_await g.invoke(fn::release_001B5550, 0x001D34B4u, self);
    g.cycles(4);
    co_await g.invoke(fn::destroy_new_array_00101F90, 0x001D34C4u, g.read32(scene + escena_cinematica_combate::tabla_escenas), fn::cutscene_files_destroy_001D3880);
    g.write32(scene + escena_cinematica_combate::tabla_escenas, 0u);
    for (const CutscenePart &one : kParts) {
        const std::uint32_t part = g.read32(scene + one.field);
        g.cycles(4);
        if (part != 0u) {
            g.cycles(4);
            co_await call_part(g, part, one, 1);
        }
        g.write32(scene + one.field, 0u);
    }
    g.write8(scene + escena_cinematica_combate::cancelada, 0u);
    g.cycles(6);
    co_return g.c->r[v0].d[0];
}

// cutscene_files_destroy_001D3880(a0 = una fila de escena_cinematica_combate::tabla_escenas, a1: positivo en 16 bits = liberar tambien la memoria): suelta los archivos de un lado y sus cuatro
// peticiones. Con a0 en 0 no hace nada. Devuelve a0.
Task cutscene_files_destroy_001D3880(Guest &g) {
    constexpr std::uint32_t kDestroyRequest = 0x0013A080u;
    static constexpr std::uint32_t kClears[] = {0x001D38B0u, 0x001D38BCu, 0x001D38C8u};                      // de la segunda a la cuarta; la primera la limpia su destructor
    struct Buffer { std::uint32_t field, back; };
    static constexpr Buffer kBuffers[] = {{8u, 0x001D38D0u}, {12u, 0x001D38DCu}, {16u, 0x001D38E8u}, {4u, 0x001D38F4u}};
    const std::uint64_t self = g.arg(0);
    const std::uint32_t row = u32(self);
    const bool release = i16(u32(g.arg(1))) > 0;
    g.cycles(7);
    if (self != 0u) {
        const bool has_requests = g.read32(row) != 0u;
        g.cycles(3);
        for (std::uint32_t slot = 1u; has_requests && slot < Cutscene::kRequests; ++slot) {
            g.cycles(slot == 1u ? 2 : 3);
            co_await g.invoke(fn::clear_fields_then_154ca0_00154110, kClears[slot - 1u], g.read32(row) + Cutscene::kRequestBytes * slot);
        }
        for (const Buffer &one : kBuffers) {
            g.cycles(one.field == kBuffers[0].field ? 2 : 3);
            co_await g.invoke(fn::operator_delete_array_00100380, one.back, g.read32(row + one.field));
            g.write32(row + one.field, 0u);
        }
        g.cycles(5);
        co_await g.invoke(fn::destroy_new_array_00101F90, 0x001D3908u, g.read32(row), kDestroyRequest);
        g.write32(row, 0u);
        g.cycles(4);
        if (release) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, 0x001D3920u, self);
        }
    }
    g.cycles(6);
    co_return self;
}

}  // namespace
