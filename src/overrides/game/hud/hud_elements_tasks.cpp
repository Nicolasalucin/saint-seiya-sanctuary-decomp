// hud: lo que se ve arriba de la pantalla durante la pelea: el reloj, la barra de vida de cada luchador con lo que la acompana (el medidor del Big Bang Attack, los golpes seguidos y el dibujo que se
// agranda) y el mensaje con voz, en C++ comun (etapa 4). Lo incluye overrides.cpp.
//
// Una barra (barra_vida_hud_2) tiene nueve dibujos y cuatro tramos. Los dibujos (arreglo_partes_a): 0 el marco, 1 el retrato, 2 a 5 las cuatro luces, 6 a 8 el contador (el signo y sus dos cifras). Los
// tramos (arreglo_tramos_vida), uno encima del otro: 1 y 3 la vida, azul hasta 100 y verde de 100 a 200; 0 y 2 lo que se acaba de perder, en rojo, que baja mas despacio. Del lado 1 (lado_jugador) la barra
// esta a la izquierda de la pantalla y se vacia hacia el retrato.
// Como leer estas funciones: el comienzo de fighter_damage_tasks.cpp.
// Comprobacion: python tools/re/etapa4_check.py 1C5EF0 1C6600 1C6790 1C6C40 1C6D50 1C7100 1C7420 1C7560 1C78A0 1C7E70 1C8330 1C90C0 1C98A0 1C9A50 1C9CF0 1CAEE0 1CB5A0

namespace {

constexpr std::uint32_t kLeftSide = 1u;

// Un sprite: donde va en la pantalla, cuanto mide y que pedazo de la textura muestra.
struct Sprite {
    static constexpr std::uint32_t kBytes = 384u, kConstructor = 0x0014C240u, kDestructor = 0x0014C0B0u;
    static constexpr std::uint32_t kTable = 8u, kNode = 12u, kX = 32u, kY = 36u, kTexture = 160u, kWidth = 164u, kHeight = 168u, kLeft = 172u, kTop = 176u, kRight = 180u, kBottom = 184u;
    static constexpr std::uint32_t kColor = 192u, kAngle = 416u;          // el color, cuatro float (el ultimo es la opacidad); y el giro, solo en los de 448 bytes
    static constexpr std::uint32_t kInitialize = 20u, kRefresh = 36u, kHide = 44u;  // metodos del sprite
    static constexpr std::uint32_t kNodeTable = 16u, kSetHidden = 28u;    // del nodo que lo dibuja, y su metodo para esconderlo
    static constexpr std::uint32_t kTextureBytes = 64u;                   // cada textura de un paquete
    static constexpr std::uint32_t kPackTextures = 12u;                   // del paquete: donde estan sus texturas
    Guest &g;
    std::uint64_t sprite;

    void write(std::uint32_t field, Float value) const { g.write_float(sprite + field, value); }
    void place(Float x, Float y) const {
        write(kX, x);
        write(kY, y);
    }
    // El pedazo de la textura que empieza en (left, top) y mide width por height.
    void cut_out(Float left, Float top, Float width, Float height) const {
        write(kLeft, left);
        write(kTop, top);
        write(kWidth, width);
        write(kHeight, height);
        write(kRight, g.add(left, width));
        write(kBottom, g.add(top, height));
    }
    Guest::Call method(std::uint32_t which, std::uint32_t back) const { return g.invoke(g.read32(g.read32(sprite + kTable) + which), back, sprite); }
    // La regla de los elementos que se esconden: se ven con kShown y sin kPaused.
    static constexpr std::uint32_t kShown = 2u, kPaused = 4u;
    static bool shown(Guest &g, std::uint32_t flags) {
        const bool on = (flags & kShown) != 0u, paused = (flags & kPaused) != 0u;
        g.cycles(!on ? 2 : paused ? 7 : 8);
        return on && !paused;
    }
    // El nodo del sprite en `at`.
    static Guest::Call set_hidden(Guest &g, std::uint32_t at, bool hidden, std::uint32_t back) {
        const std::uint32_t node = g.read32(at + kNode);
        return g.invoke(g.read32(g.read32(node + kNodeTable) + kSetHidden), back, node, hidden ? 1 : 0);
    }
    static std::uint32_t texture(Guest &g, std::uint64_t pack, std::uint32_t index) { return g.read32(pack + kPackTextures) + index * kTextureBytes; }
};

// El mensaje que se escribe en la pantalla (tarea_secuencia_voces::nodo_mensaje) y su voz.
struct Message {
    static constexpr std::uint32_t kTable = 36u, kDestroy = 8u;               // del mensaje
    static constexpr std::uint32_t kState = 48u, kGone = 4u;                  // de lo que apunta su primera palabra: en que anda; kGone, escrito al principio (u16), le pide que se vaya
    static constexpr std::uint32_t kNoVoice = 0xFFFFFFFFu, kStreams = 4u, kStreamBytes = 40u;  // del reproductor de flujos
    static Guest::Call destroy(Guest &g, std::uint32_t text, std::uint32_t back) { return g.invoke(g.read32(g.read32(text + kTable) + kDestroy), back, text, 1); }
    static std::uint32_t stream(Guest &g, std::uint32_t player, std::uint32_t voice) { return g.read32(player + kStreams) + voice * kStreamBytes; }
};

struct LifeBar {
    static constexpr std::uint32_t kSprites = 9u, kSegmentBytes = 224u, kSegments = 4u;
    static constexpr std::uint32_t kFrameSprite = 0u, kPortrait = 1u, kFirstLight = 2u, kCounter = 6u, kFirstDigit = 7u;
    static constexpr std::uint32_t kPortraits = 60u;            // el paquete con los retratos; al terminar de crearla, tambien la vista de sus lados para reparto_ancho
    static constexpr std::uint32_t kVertices = 164u, kVertexCount = 168u, kColorBytes = 16u;  // de un tramo: los colores de sus cuatro esquinas
    Guest &g;
    std::uint32_t bar;

    bool on_left() const { return g.read32(bar + barra_vida_hud_2::lado_jugador) == kLeftSide; }
    std::uint32_t segment(std::uint32_t index) const { return g.read32(bar + barra_vida_hud_2::arreglo_tramos_vida) + index * kSegmentBytes; }
    std::uint32_t sprite(std::uint32_t index) const { return g.read32(bar + barra_vida_hud_2::arreglo_partes_a) + index * Sprite::kBytes; }
    Guest::Call set_hidden(std::uint32_t sprite_or_segment, bool hidden, std::uint32_t back) const { return Sprite::set_hidden(g, sprite_or_segment, hidden, back); }
};

// ---- Los archivos ----

// hud_release_child_object_and_array_001C5EF0(a0 = archivo_textura_hud): destruye objeto_hijo, si hay, y suelta la memoria del archivo.
Task hud_release_child_object_and_array_001C5EF0(Guest &g) {
    constexpr std::uint32_t kTable = 20u, kDestroy = 8u;  // de objeto_hijo
    const std::uint32_t file = u32(g.arg(0)), child = g.read32(file + archivo_textura_hud::objeto_hijo);
    g.cycles(7);
    if (child != 0u) {
        g.cycles(4);
        co_await g.invoke(g.read32(g.read32(child + kTable) + kDestroy), 0x001C5F1Cu, child, 1);
    }
    g.write32(file + archivo_textura_hud::objeto_hijo, 0u);
    g.cycles(3);
    const std::uint64_t result = co_await g.invoke(fn::operator_delete_array_00100380, 0x001C5F28u, g.read32(file + archivo_textura_hud::datos_archivo));
    g.write32(file + archivo_textura_hud::datos_archivo, 0u);
    g.cycles(5);
    co_return result;
}

// hud_request_gauge_files_001C6600(a0 = lo que carga los archivos de hud_reloj_y_barras): pide los tres: los dibujos comunes, los textos del idioma y los retratos del juego de archivos.
// MOD-HOOK: que archivos usan el reloj y las barras: kCommon y kFirstTexts (mas dato::hud_textos_por_idioma), y dato::hud_retratos_por_juego.
Task hud_request_gauge_files_001C6600(Guest &g) {
    constexpr std::uint32_t kCommon = 6060u, kFirstTexts = 6064u;
    constexpr std::uint32_t kFileBytes = 40u, kFileTable = 16u, kRequest = 40u;  // cada pedido, su tabla virtual y el metodo que pide
    constexpr std::uint32_t kSet = 12u;                                          // u16: que juego de archivos
    constexpr std::uint32_t kLanguages = 7u, kCopy = 32u;                        // la copia de la tabla de idiomas, en la pila
    Cpu &c = *g.c;
    const std::uint32_t loader = u32(g.arg(0)), frame = reg(c, sp);
    const auto request = [&](std::uint32_t slot, std::uint32_t file, std::uint32_t back) {
        const std::uint32_t part = g.read32(loader) + slot * kFileBytes;
        return g.invoke(g.read32(g.read32(part + kFileTable) + kRequest), back, part, file);
    };
    g.cycles(8);
    for (std::uint32_t i = 0; i < kLanguages; ++i) {
        if (i != 0u) co_await g.loop(0x001C6620u);
        g.write16(frame + kCopy + 2u * i, g.read16(dato::hud_textos_por_idioma + 2u * i));
        g.cycles(7);
    }
    const std::uint32_t texts = u32(i16(g.read16(frame + kCopy + 2u * g.read16(reg(c, gp) - gp_::idioma_textos))));
    g.cycles(10);
    co_await request(1u, kFirstTexts + texts, 0x001C6664u);
    g.cycles(5);
    co_await request(0u, kCommon, 0x001C6678u);
    const std::uint32_t portraits = g.read32(dato::hud_retratos_por_juego + 4u * g.read16(loader + kSet));
    g.cycles(11);
    const std::uint64_t result = co_await request(2u, portraits, 0x001C66A4u);
    g.cycles(4);
    co_return result;
}

// ---- El mensaje con voz ----

// hud_tutorial_message_create_if_needed_001C7420(a0 = mensaje, a1 = que mensaje, i32 *): elige las voces que lo acompanan y crea su texto. Los mensajes 7 a 10 tienen el texto de los 0 a 3; el 7 y el 8 siguen
// con las voces que habia, y los demas que no tienen propias quedan sin ninguna.
// MOD-HOOK: que voces suenan con cada mensaje: kMessages (cada lista: cuando empieza, en cuadros, y que voz; termina en -1).
Task hud_tutorial_message_create_if_needed_001C7420(Guest &g) {
    constexpr std::uint32_t kKeepVoices = 1u, kNoVoices = 0u;
    struct Message { std::uint32_t voices, text_from; int cycles; };
    static constexpr Message kMessages[] = {{0x004684C0u, 0u, 13}, {0x00468500u, 0u, 13}, {0x00468520u, 0u, 13}, {0x00468510u, 0u, 13}, {kNoVoices, 0u, 10}, {kNoVoices, 0u, 10}, {kNoVoices, 0u, 10},
                                            {kKeepVoices, 7u, 11}, {kKeepVoices, 7u, 11}, {0x004684E0u, 7u, 14}, {0x00468500u, 7u, 14}};
    static constexpr Message kUnknown = {kNoVoices, 0u, 3};
    const std::uint32_t index = g.read32(g.arg(1));
    const Message &message = index < std::size(kMessages) ? kMessages[index] : kUnknown;
    if (message.voices != kKeepVoices) g.write32(u32(g.arg(0)) + tarea_secuencia_voces::lista_voces, message.voices);
    g.cycles(5 + message.cycles);
    const std::uint64_t result = co_await g.invoke(fn::hud_create_tutorial_message_object_001C7350, 0x001C74D4u, g.arg(0), index - message.text_from);
    g.cycles(3);
    co_return result;
}

// hud_message_wait_voice_and_release_001C7560(a0 = tarea_secuencia_voces): cierra el mensaje: espera que el texto termine de irse, lo destruye y suelta la voz. Contesta 1 cuando no queda nada.
Task hud_message_wait_voice_and_release_001C7560(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = u32(g.arg(0)), message = g.read32(self + tarea_secuencia_voces::nodo_mensaje);
    g.cycles(7);
    if (message != 0u) {
        g.cycles(2);
        const std::uint64_t ready = co_await g.invoke(fn::all_kind2_0025D9F0, 0x001C7584u, message);
        g.cycles(2);
        if (ready == 0u) {
            g.cycles(6);
            co_return 0u;
        }
        const std::uint32_t text = g.read32(self + tarea_secuencia_voces::nodo_mensaje), base = g.read32(text), state = g.read32(base + Message::kState);
        clean::leave_in_v1(c, word(state));
        g.cycles(6);
        if (state != Message::kGone) {
            g.write16(base, Message::kGone);
            g.cycles(7);
            co_return 0u;
        }
        g.cycles(6);
        co_await Message::destroy(g, text, 0x001C75BCu);
        g.write32(self + tarea_secuencia_voces::nodo_mensaje, 0u);
        g.cycles(1);
    }
    const std::uint32_t voice = g.read32(self + tarea_secuencia_voces::flujo_voz);
    clean::leave_in_v1(c, word(voice));
    g.cycles(4);
    if (voice == Message::kNoVoice) {
        g.cycles(6);
        co_return 1u;
    }
    g.cycles(2);
    co_await g.invoke(fn::get_game_001363C0, 0x001C75D8u);
    g.cycles(2);
    const std::uint32_t game = u32(co_await g.invoke(fn::get_game_001363C0, 0x001C75E0u));
    const std::uint32_t playing = g.read32(self + tarea_secuencia_voces::flujo_voz), player = g.read32(game + juego::reproductor_flujos);
    g.cycles(3);
    bool released = true;
    if (i32(playing) >= 0) {
        g.cycles(6);
        released = ((co_await g.invoke(fn::stream_voice_release_if_finished_001CF210, 0x001C7604u, Message::stream(g, player, playing))).v0 & 0xFFu) != 0u;
    }
    g.cycles(4);
    if (!released) {
        g.cycles(6);
        co_return 0u;
    }
    g.cycles(3);
    g.write32(self + tarea_secuencia_voces::flujo_voz, Message::kNoVoice);
    co_await g.loop(0x001C7624u);
    g.cycles(6);
    co_return 1u;
}

// hud_voice_sequence_update_001C7100(a0 = tarea_secuencia_voces): un cuadro de las voces del mensaje: abre la que sigue en lista_voces, espera a que le toque, la hace sonar, y cuando termina pasa a la otra.
// Al acabarse la lista espera que el texto se vaya y lo destruye.
// MOD-HOOK: que voces suenan y cuando: las listas de hud_tutorial_message_create_if_needed_001C7420.
Task hud_voice_sequence_update_001C7100(Guest &g) {
    constexpr std::uint32_t kIdle = 0u, kOpen = 1u, kWait = 2u, kPlaying = 3u, kFinish = 10u;  // los pasos (u16 en +0)
    constexpr std::uint32_t kVoice = 4u, kEntryBytes = 8u;                                      // de cada voz de la lista: cuando (float en +0) y cual
    Cpu &c = *g.c;
    const std::uint32_t self = u32(g.arg(0)), step = g.read16(self);
    const std::uint32_t list = self + tarea_secuencia_voces::lista_voces, voice = self + tarea_secuencia_voces::flujo_voz, clock = self + tarea_secuencia_voces::reloj_voz;
    std::uint64_t result = c.r[v0].d[0];
    g.cycles(10);
    if (step == kFinish) {
        const std::uint32_t text = g.read32(self + tarea_secuencia_voces::nodo_mensaje);
        g.cycles(3);
        if (text == 0u) {
            g.cycles(2);
            g.write16(self, kIdle);
            clean::leave_in_v1(c, kFinish);
            co_await g.loop(0x001C72D4u);
        } else {
            const std::uint32_t state = g.read32(g.read32(text) + Message::kState);
            g.cycles(5);
            if (state != Message::kGone) {
                clean::leave_in_v1(c, Message::kGone);
                g.cycles(6);
                co_return result;
            }
            g.cycles(6);
            result = co_await Message::destroy(g, text, 0x001C72C8u);
            g.write32(self + tarea_secuencia_voces::nodo_mensaje, 0u);
            g.write32(list, 0u);
            g.write16(self, kIdle);
            g.cycles(3);
        }
        g.cycles(7);
        co_return result;
    }
    g.cycles(3);
    if (step == kPlaying) {
        g.cycles(2);
        co_await g.invoke(fn::get_game_001363C0, 0x001C7210u);
        g.cycles(2);
        result = co_await g.invoke(fn::get_game_001363C0, 0x001C7218u);
        const std::uint32_t playing = g.read32(voice), player = g.read32(u32(result) + juego::reproductor_flujos);
        g.cycles(3);
        std::uint32_t finished = 1u;
        if (i32(playing) >= 0) {
            g.cycles(6);
            result = co_await g.invoke(fn::stream_voice_release_if_finished_001CF210, 0x001C723Cu, Message::stream(g, player, playing));
            finished = u32(result) & 0xFFu;
            g.cycles(2);
        } else {
            g.cycles(1);
        }
        clean::leave_in_v1(c, finished);
        g.cycles(3);
        if (finished == 0u) {
            g.cycles(6);
            co_return result;
        }
        g.write32(voice, Message::kNoVoice);
        g.write32(list, g.read32(list) + kEntryBytes);
        const std::uint32_t next = g.read32(g.read32(list) + kVoice) != Message::kNoVoice ? kOpen : kFinish;
        clean::leave_in_v1(c, next);
        g.write16(self, next);
        g.cycles(19);
        co_return result;
    }
    g.cycles(3);
    if (step == kWait) {
        g.write_float(clock, g.add(g.read_float(clock), g.read_float(dato::paso_tiempo_combate)));
        const std::uint32_t entry = g.read32(list);
        const Float now = g.read_float(clock);
        const bool its_time = clean::less_or_equal(c, g.read_float(entry), now);
        clean::leave_in_v1(c, word(entry));
        clean::leave_in_f0(c, now);
        g.cycles(11);
        if (!its_time) {
            g.cycles(6);
            co_return result;
        }
        g.cycles(2);
        const std::uint32_t opened = g.read32(voice);
        co_await g.invoke(fn::get_game_001363C0, 0x001C71E8u);
        g.cycles(2);
        result = co_await g.invoke(fn::get_game_001363C0, 0x001C71F0u);
        g.cycles(2);
        const std::uint32_t player = g.read32(u32(result) + juego::reproductor_flujos);
        std::uint32_t next = 0u;
        if (i32(opened) >= 0) {
            g.cycles(5);
            co_await g.invoke(fn::stream_player_set_volume_001CE8B0, 0x001C72FCu, player, opened, clean::kOne);
            g.cycles(8);
            result = co_await g.invoke(fn::stream_fade_001CF5B0, 0x001C731Cu, Message::stream(g, player, opened), 0, clean::kZero);
            g.cycles(2);
            next = g.read16(self) + 1u;
            co_await g.loop(0x001C71FCu);
        } else {
            next = g.read16(self) + 1u;
            g.cycles(1);
        }
        clean::leave_in_v1(c, next);
        g.write16(self, next);
        g.cycles(10);
        co_return result;
    }
    g.cycles(3);
    if (step != kOpen) {
        clean::leave_in_v1(c, kOpen);
        g.cycles(9);
        co_return result;
    }
    const std::uint32_t files = self + tarea_secuencia_voces::archivos_voces;
    const bool has_list = g.read32(list) != 0u;
    g.cycles(has_list ? 6 : 3);
    if (!has_list || g.read32(files) == 0u) {
        clean::leave_in_v1(c, kFinish);
        g.cycles(3);
        g.write16(self, kFinish);
        co_await g.loop(0x001C72D4u);
        g.cycles(7);
        co_return result;
    }
    g.cycles(2);
    co_await g.invoke(fn::get_game_001363C0, 0x001C7174u);
    g.cycles(2);
    const std::uint32_t game = u32(co_await g.invoke(fn::get_game_001363C0, 0x001C717Cu));
    const std::uint32_t which = g.read32(g.read32(list) + kVoice);
    g.cycles(8);
    result = co_await g.invoke(fn::stream_player_play_file_001CEAA0, 0x001C719Cu, g.read32(game + juego::reproductor_flujos), g.read32(g.read32(files) + 4u * which));
    g.write32(voice, u32(result));
    g.write32(clock, 0u);
    const std::uint32_t next = g.read16(self) + 1u;
    clean::leave_in_v1(c, next);
    g.write16(self, next);
    g.cycles(13);
    co_return result;
}

// ---- El reloj ----

// Los tres dibujos del reloj: 0 el marco, 1 las unidades y 2 las decenas.
struct Clock {
    static constexpr std::uint32_t kStopped = 1u, kSecondChanged = 64u;  // de banderas; los demas bits los eligen los datos gp_::reloj_bit*
    static constexpr std::uint32_t kSprites = 3u, kUnits = 1u, kTens = 2u;
    Guest &g;
    std::uint32_t clock;

    std::uint32_t flags() const { return g.read16(clock + reloj_combate::banderas); }
    std::uint32_t bits(std::uint32_t name) const { return g.read16(reg(*g.c, gp) - name); }
    void set_flags(std::uint32_t value) const { g.write16(clock + reloj_combate::banderas, value); }
    std::uint32_t sprite(std::uint32_t index) const { return g.read32(clock + reloj_combate::dibujos) + index * Sprite::kBytes; }
};

// hud_elements_submit_with_flag_mask_001C6C40(a0 = reloj_combate, a1 = pantalla, puede ser 0): manda a dibujar los tres dibujos en la pantalla (o en ninguna) y lo pone en marcha apareciendo de a poco
// (gp_::reloj_bits_arranque). Con el reloj parado las decenas no se dibujan.
Task hud_elements_submit_with_flag_mask_001C6C40(Guest &g) {
    constexpr std::uint32_t kLayer = 672u, kSubmit = 112u;  // de la pantalla, donde se dibuja; y el metodo del dibujo
    const Clock clock{g, u32(g.arg(0))};
    const bool has_screen = g.arg(1) != 0u;
    const std::uint32_t layer = has_screen ? u32(g.arg(1)) + kLayer : 0u;
    const auto submit = [&](std::uint32_t index, std::uint32_t back) {
        const std::uint32_t sprite = clock.sprite(index);
        g.cycles(has_screen ? 6 : 5);
        return g.invoke(g.read32(g.read32(sprite + Sprite::kTable) + kSubmit), back, sprite, layer);
    };
    g.cycles(7);
    co_await submit(0u, 0x001C6C74u);
    g.cycles(2);
    std::uint64_t result = co_await submit(Clock::kUnits, 0x001C6C94u);
    const bool stopped = (clock.flags() & Clock::kStopped) != 0u;
    g.cycles(4);
    if (!stopped) {
        g.cycles(3);
        result = co_await submit(Clock::kTens, 0x001C6CC8u);
        clock.set_flags(clock.flags() | clock.bits(gp_::reloj_bit_cifras_al_mostrar));
        g.cycles(4);
    }
    const std::uint32_t flags = clock.flags() | clock.bits(gp_::reloj_bits_arranque);
    clock.set_flags(flags);
    clean::leave_in_v1(*g.c, flags);
    g.cycles(9);
    co_return result;
}

// hud_clock_place_hidden_001C6D50(a0 = reloj_combate): lo deja sin tiempo: parado, con el dibujo de "infinito" en el lugar de las unidades y sin las decenas.
// MOD-HOOK: donde va ese dibujo (los numeros de `place`) y que pedazo de la textura es (kLeft y kWidth).
Task hud_clock_place_hidden_001C6D50(Guest &g) {
    constexpr std::uint32_t kPlace = 32u;  // en la pila
    constexpr Float kLeft{f32(320.0f)}, kWidth{f32(64.0f)};
    Cpu &c = *g.c;
    const Clock clock{g, u32(g.arg(0))};
    clock.set_flags(clock.flags() | clock.bits(gp_::reloj_bit_parado));
    const std::uint32_t sprites = g.read32(clock.clock + reloj_combate::dibujos);
    std::uint64_t result = c.r[v0].d[0];
    clean::leave_in_v1(c, word(sprites));
    g.cycles(10);
    if (sprites != 0u) {
        const Sprite units{g, word(sprites + Clock::kUnits * Sprite::kBytes)}, tens{g, word(sprites + Clock::kTens * Sprite::kBytes)};
        const std::uint32_t place = reg(c, sp) + kPlace;
        g.write_float(place, Float{f32(225.0f)});
        g.write_float(place + 4u, Float{f32(18.0f)});
        g.write_float(place + 8u, Float{f32(4089.0f)});
        g.write_float(place + 12u, clean::kOne);
        g.cycles(26);
        co_await g.invoke(fn::sprite_set_position_0014C5C0, 0x001C6DE0u, units.sprite, place);
        units.write(Sprite::kLeft, kLeft);
        units.write(Sprite::kWidth, kWidth);
        units.write(Sprite::kRight, g.add(kLeft, kWidth));
        g.cycles(12);
        co_await units.method(Sprite::kRefresh, 0x001C6E10u);
        g.cycles(4);
        result = co_await tens.method(Sprite::kHide, 0x001C6E20u);
    }
    g.cycles(4);
    co_return result;
}

// Los cuadros por segundo con los que cuenta el reloj de la ronda. El paso de tiempo ya viene en sesentavos de segundo (2,4 a 50 Hz y 2,0 a 60), y el original lo divide otra vez por los cuadros del modo de
// video: por segundo descuenta 0,6 a 50 Hz y 0,5 a 60, y una ronda de 90 duraba 180 s en lugar de 150 (F-0277). A 60 Hz se cuenta con los 50 del disco; a 50 Hz es la cuenta del original.
Float clock_rate(Float of_video) { return ps2::g_options.sixty ? Float{f32(50.0f)} : of_video; }

// hud_clock_update_digits_001C6790(a0 = reloj_combate): un cuadro del reloj: descuenta el tiempo si anda, lo hace desaparecer o aparecer de a poco y, si cambio el segundo, elige las dos cifras.
// Parado no descuenta, pero sigue sumando en transcurridos.
// MOD-HOOK: que tan rapido corre: dato::reloj_velocidad (0 lo detiene). No baja de 1 segundo: ahi hud_clock_expired_001C6D00 dice que se acabo. Lo mas que muestra: kMost. El tiempo del comienzo lo pone
// hud_create_clock_001C6080. En cuanto aparece o desaparece: kFadeStep, por cuadro.
Task hud_clock_update_digits_001C6790(Guest &g) {
    constexpr std::int32_t kMost = 99;
    constexpr Float kFadeStep{f32(1.0f / 30.0f)}, kDigitWidth{f32(32.0f)};
    Cpu &c = *g.c;
    const Clock clock{g, u32(g.arg(0))};
    const std::uint32_t seconds = clock.clock + reloj_combate::segundos, elapsed = clock.clock + reloj_combate::transcurridos, opacity = clock.clock + reloj_combate::opacidad;
    std::uint64_t result = c.r[v0].d[0];

    const bool running = (clock.flags() & clock.bits(gp_::reloj_bit_anda)) != 0u;
    g.cycles(12);
    if (running) {
        const Float step = g.read_float(dato::paso_tiempo_combate);
        g.cycles(3);
        const Result rate = co_await g.invoke(fn::video_mode_frames_per_second_00352790, 0x001C6920u);
        result = rate.v0;
        const Float speed = g.read_float(dato::reloj_velocidad);
        const Float spent = g.mul(speed, g.mul(g.div(clean::kOne, clock_rate(rate.f0)), step));
        g.cycles(10);
        if ((clock.flags() & Clock::kStopped) != 0u) {
            const Float total = g.add(g.read_float(elapsed), spent);
            g.cycles(4);
            g.write_float(elapsed, total);
            clean::leave_in_f0(c, total);
        } else {
            const std::uint32_t second = fp::cvt_w_s(g.read32(seconds));
            g.cycles(12);
            if (!clean::less(c, g.read_float(seconds), clean::kOne)) {
                g.write_float(seconds, g.sub(g.read_float(seconds), spent));
                g.write_float(elapsed, g.add(g.read_float(elapsed), spent));
                g.cycles(10);
                co_await g.loop(0x001C6984u);
            } else {
                g.cycles(2);
            }
            const std::uint32_t now = fp::cvt_w_s(g.read32(seconds));
            clean::leave_in_f0(c, Float{now});
            g.cycles(6);
            if (second != now) {
                g.cycles(4);
                clock.set_flags(clock.flags() | Clock::kSecondChanged);
            }
        }
        co_await g.loop(0x001C67C0u);
    }

    // Desaparecer (hasta 0) y aparecer (hasta 1). Lo que cambia entre los dos y las direcciones del original.
    struct Fade { std::uint32_t bit, done_bit; Float step, end; int cycles; std::uint32_t done, opacity_back, refresh_back, loop, next; };
    static constexpr Fade kFades[] = {{gp_::reloj_bit_desaparece, gp_::reloj_bit_ya_desaparecio, Float{f32(-1.0f / 30.0f)}, clean::kZero, 12, 0x001C6A08u, 0x001C6A28u, 0x001C6A40u, 0x001C6A14u, 0x001C67D8u},
                                      {gp_::reloj_bit_aparece, gp_::reloj_bit_ya_aparecio, kFadeStep, clean::kOne, 15, 0x001C6AB4u, 0x001C6AD4u, 0x001C6AECu, 0x001C6AC0u, 0x001C67ECu}};
    std::uint32_t flags = clock.flags();
    g.cycles(1);
    for (const Fade &fade : kFades) {
        g.cycles(4);
        if ((flags & clock.bits(fade.bit)) == 0u) {
            flags = clock.flags();
            g.cycles(1);
            continue;
        }
        const Float value = g.mul_add(g.read_float(opacity), fade.step, g.read_float(dato::paso_tiempo_combate));
        g.write_float(opacity, value);
        g.cycles(fade.cycles);
        const bool done = fade.bit == gp_::reloj_bit_desaparece ? clean::less_or_equal(c, value, fade.end) : !clean::less(c, value, fade.end);
        if (done) {
            g.write_float(opacity, fade.end);
            g.cycles(8);
            clock.set_flags(clock.flags() & ~clock.bits(fade.done_bit));
            co_await g.loop(fade.done);
        }
        const Float shown = g.read_float(opacity);
        g.cycles(3);
        for (std::uint32_t i = 0; i < Clock::kSprites; ++i) {
            if (i != 0u) co_await g.loop(fade.loop);
            g.cycles(5);
            co_await g.invoke(fn::set_float_at_12_0015F010, fade.opacity_back, clock.sprite(i) + Sprite::kColor, shown);
            g.cycles(6);
            result = co_await Sprite{g, word(clock.sprite(i))}.method(Sprite::kRefresh, fade.refresh_back);
            g.cycles(4);
        }
        g.cycles(2);
        flags = clock.flags();
        co_await g.loop(fade.next);
    }

    const std::uint32_t changed = flags & clock.bits(gp_::reloj_bit_cifras);
    clean::leave_in_v1(c, changed);
    g.cycles(4);
    if (changed == 0u) {
        g.cycles(7);
        co_return result;
    }
    const std::uint32_t frozen = flags & clock.bits(gp_::reloj_bit_cifras_quietas);
    clean::leave_in_v1(c, frozen);
    g.cycles(4);
    if (frozen != 0u) {
        g.cycles(7);
        co_return result;
    }
    clock.set_flags(flags & ~clock.bits(gp_::reloj_bit_cifras_puestas));
    const std::int32_t left = i32(fp::cvt_w_s(g.read32(seconds)));
    g.cycles(11);
    struct Digit { std::uint32_t sprite; std::int32_t divisor; std::uint32_t clamped, back; int in_range, cycles, after; };
    static constexpr Digit kDigits[] = {{Clock::kUnits, 1, 0x001C6848u, 0x001C6894u, 1, 19, 2}, {Clock::kTens, 10, 0x001C68A8u, 0x001C690Cu, 0, 25, 8}};
    for (const Digit &digit : kDigits) {
        std::int32_t shown = left;
        if (left < 0 || left > kMost) {
            shown = left < 0 ? 0 : kMost;
            g.cycles(left < 0 ? 2 : 5);
            co_await g.loop(digit.clamped);
        } else {
            g.cycles(3 + digit.in_range);
        }
        if (digit.sprite == Clock::kTens) mmi::mult(c, 0, 0x66666667u, u32(shown));  // la division por 10 del original, que queda en hi y lo
        const Sprite sprite{g, word(clock.sprite(digit.sprite))};
        const Float at = g.mul(kDigitWidth, Guest::from_int(u32(shown / digit.divisor % 10)));
        sprite.write(Sprite::kLeft, at);
        sprite.write(Sprite::kRight, g.add(kDigitWidth, at));
        g.cycles(digit.cycles);
        result = co_await sprite.method(Sprite::kRefresh, digit.back);
        g.cycles(digit.after);
    }
    co_return result;
}

// ---- Crear la barra ----

// hud_create_textured_sprite_001C9CF0(a0 = hud_sprite_texturizado, a1 = paquete de texturas): crea el dibujo del medidor del Big Bang Attack, con el tamano de su textura, en el lugar de su lado, y en 0.
// MOD-HOOK: donde va: dato::posiciones_elemento_hud_por_lado; que textura usa: gp_::medidor_textura.
Task hud_create_textured_sprite_001C9CF0(Guest &g) {
    constexpr std::uint32_t kBytes = 448u, kCorners = 4u, kPositionBytes = 16u;
    constexpr std::uint32_t kPack = 0u, kShown = 20u, kTarget = 24u;                       // de hud_sprite_texturizado; las dos ultimas, lo que muestra y lo que falta
    constexpr std::uint32_t kTextureWidth = 52u, kTextureHeight = 54u;                     // u16
    constexpr std::uint32_t kOnes = 64u;                                                   // donde arma el color blanco, en la pila
    Cpu &c = *g.c;
    const std::uint32_t self = u32(g.arg(0)), frame = reg(c, sp);
    const auto sprite = [&] { return Sprite{g, word(g.read32(self + hud_sprite_texturizado::sprite))}; };
    g.write32(self + kPack, u32(g.arg(1)));
    const std::uint32_t texture = Sprite::texture(g, g.arg(1), g.read32(reg(c, gp) - gp_::medidor_textura));
    g.cycles(14);
    const std::uint64_t created = co_await g.invoke(fn::operator_new_00100590, 0x001C9D28u, kBytes);
    g.cycles(2);
    if (created != 0u) {
        g.cycles(3);
        co_await g.invoke(fn::sprite_textured_construct_default_uv_0014B7E0, 0x001C9D3Cu, created, 1);
    }
    g.write32(self + hud_sprite_texturizado::sprite, u32(created));
    g.cycles(6);
    co_await sprite().method(Sprite::kInitialize, 0x001C9D54u);
    const std::uint32_t side = g.read32(self + hud_sprite_texturizado::variante_posicion) == kLeftSide ? 0u : 1u;
    g.cycles(9);
    co_await g.invoke(fn::sprite_set_position_0014C5C0, 0x001C9D78u, sprite().sprite, dato::posiciones_elemento_hud_por_lado + side * kPositionBytes);

    const auto texture_size = [&](std::uint32_t field) { return Guest::from_int(g.read16(texture + field)); };
    const Sprite drawn = sprite();
    drawn.write(Sprite::kWidth, texture_size(kTextureWidth));
    drawn.write(Sprite::kHeight, texture_size(kTextureHeight));
    for (std::uint32_t i = 0; i < kCorners; ++i) g.write_float(frame + kOnes + 4u * i, clean::kOne);
    g.copy128(frame + kOnes, drawn.sprite + Sprite::kColor, v1);
    drawn.write(Sprite::kRight, texture_size(kTextureWidth));
    drawn.write(Sprite::kBottom, texture_size(kTextureHeight));
    drawn.write(Sprite::kAngle, clean::kZero);
    g.write32(drawn.sprite + Sprite::kTexture, texture);
    g.cycles(46);
    co_await g.invoke(fn::member_48_mode_0_2_0014C710, 0x001C9EA0u, drawn.sprite);
    g.cycles(5);
    const std::uint64_t result = co_await sprite().method(Sprite::kRefresh, 0x001C9EB4u);
    g.write_float(self + kTarget, clean::kZero);
    g.write_float(self + kShown, clean::kZero);
    g.cycles(8);
    co_return result;
}

// hud_bars_construct_sprites_001C90C0(a0 = barra_vida_hud_2, a1 = paquete de texturas de la pantalla, a2 = paquete de los retratos): crea todo lo de una barra. Si el lado tiene personaje (kNobody: no), tambien el
// medidor de cosmo, el del Big Bang Attack, los golpes seguidos y el mensaje. Los cuatro tramos y los nueve dibujos estan siempre; al final los pone en su lugar con la vida llena.
// MOD-HOOK: la vida que muestra al empezar: kFullLife. Las texturas: gp_::barra_textura_* (cual del paquete).
Task hud_bars_construct_sprites_001C90C0(Guest &g) {
    // Lo que solo tiene un lado con personaje: cuanto mide, su tabla virtual, donde queda en la barra y las direcciones del original.
    struct Part { std::uint32_t field, bytes, table, new_back, loop, construct_back; };
    static constexpr Part kParts[] = {{barra_vida_hud_2::mensaje_con_zoom, 36u, 0x004BF8A0u, 0x001C9108u, 0x001C9110u, 0x001C9140u}, {barra_vida_hud_2::medidor_pulso, 48u, 0x004BF880u, 0x001C9148u, 0x001C9150u, 0x001C9180u},
                                      {barra_vida_hud_2::medidor_creciente, 28u, 0x004BF860u, 0x001C9188u, 0x001C9190u, 0x001C91C0u}, {barra_vida_hud_2::numero_golpes, 24u, 0x004BF840u, 0x001C91C8u, 0x001C91D0u, 0x001C9200u}};
    constexpr std::uint32_t kPartCharacter = 4u, kPartFlags = 6u, kPartSide = 8u, kPartTable = 12u, kPartSprite = 16u, kConstruct = 16u;  // de cada una, y su metodo
    constexpr std::uint32_t kNobody = 255u, kSelectable = 29u;  // id_personaje: los que se eligen en el menu son los primeros, y solo ellos tienen retrato
    constexpr std::uint32_t kArrayHeader = 16u, kCorners = 4u;
    constexpr std::uint32_t kSegmentConstructor = 0x0014A380u, kSegmentDestructor = 0x0014A220u;
    constexpr Float kFullLife{f32(200.0f)}, kSegmentY{f32(28.0f)}, kSegmentDepth{f32(4095.5f)}, kDepthStep{f32(0.01f)};
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const LifeBar life{g, u32(self)};
    const std::uint32_t bar = life.bar;
    const std::uint64_t screen = g.arg(1), portraits = g.arg(2);

    g.write32(bar + LifeBar::kPortraits, u32(portraits));
    g.cycles(16);
    if (g.read16(bar + barra_vida_hud_2::id_personaje) != kNobody) {
        for (const Part &one : kParts) {
            g.cycles(2);
            const std::uint64_t memory = co_await g.invoke(fn::operator_new_00100590, one.new_back, one.bytes);
            const std::uint32_t part = u32(memory);
            g.cycles(2);
            if (memory != 0u) {
                g.write32(part, 0u);
                g.write16(part + kPartFlags, 0u);
                g.write32(part + kPartSide, 0u);
                g.write32(part + kPartTable, one.table);
                g.write32(part + kPartSprite, 0u);
                g.cycles(11);
                co_await g.loop(one.loop);
            }
            g.write32(bar + one.field, part);
            g.write16(part + kPartCharacter, g.read16(bar + barra_vida_hud_2::id_personaje));
            g.write32(part + kPartSide, g.read32(bar + barra_vida_hud_2::lado_jugador));
            g.cycles(12);
            co_await g.invoke(g.read32(g.read32(part + kPartTable) + kConstruct), one.construct_back, part, screen);
        }
    }

    g.cycles(2);
    std::uint64_t segments = co_await g.invoke(fn::operator_new_array_00100480, 0x001C9208u, LifeBar::kSegments * LifeBar::kSegmentBytes + kArrayHeader);
    g.cycles(2);
    if (segments != 0u) {
        g.cycles(8);
        segments = co_await g.invoke(fn::construct_new_array_001022A0, 0x001C9230u, segments, kSegmentConstructor, kSegmentDestructor, LifeBar::kSegmentBytes, LifeBar::kSegments);
        g.cycles(1);
    }
    g.write32(bar + barra_vida_hud_2::arreglo_tramos_vida, u32(segments));
    const std::uint32_t segment_texture = Sprite::texture(g, screen, g.read32(reg(c, gp) - gp_::barra_textura_tramos));
    g.cycles(7);
    for (std::uint32_t i = 0; i < LifeBar::kSegments; ++i) {
        // El color con el que nace cada tramo, donde lo deja en la pila y las direcciones del original.
        struct Look { std::uint32_t color, copy, fill_loop; int cycles; };
        constexpr Look kLost{dato::barra_color_perdida, 208u, 0x001C9630u, 3}, kFirstHundred{dato::barra_color_vida_1_vacia, 192u, 0x001C9328u, 6}, kSecondHundred{dato::barra_color_vida_2_vacia, 176u, 0x001C9380u, 6};
        constexpr std::uint32_t kPlaced = 0x001C93A8u;
        if (i != 0u) co_await g.loop(0x001C9250u);
        g.cycles(4);
        co_await g.invoke(fn::object_init_arrays_from_count_0014A0B0, 0x001C9260u, word(life.segment(i)), kCorners);
        const bool on_left = life.on_left();
        g.cycles(10);
        Sprite{g, life.segment(i)}.place(Float{on_left ? f32(22.0f) : f32(299.0f)}, kSegmentY);
        const Float depth = g.mul_add(kSegmentDepth, kDepthStep, Guest::from_int(i));
        g.cycles(18);
        co_await g.invoke(fn::sprite_set_depth_0014C5F0, 0x001C92E8u, word(life.segment(i)), depth);

        const bool lost = i % 2u == 0u;
        const Look &look = lost ? kLost : i == 1u ? kFirstHundred : kSecondHundred;
        const std::uint32_t segment = life.segment(i);
        g.copy128(look.color, reg(c, sp) + look.copy, a1);
        g.cycles(look.cycles + 9);
        if (g.read16(segment + LifeBar::kVertexCount) != 0u) {
            g.cycles(1);
            for (std::uint32_t corner = 0;;) {
                st128(g.read32(segment + LifeBar::kVertices) + corner * LifeBar::kColorBytes & ~15u, c.r[a1]);
                g.cycles(10);
                if (++corner >= g.read16(segment + LifeBar::kVertexCount)) break;
                co_await g.loop(look.fill_loop);
            }
            if (i != 3u) g.cycles(2);
        }
        if (lost) co_await g.loop(kPlaced);
        g.cycles(6);
        co_await g.invoke(fn::sprite_set_quad_texture_with_flip_001CB420, 0x001C93C0u, word(life.segment(i)), segment_texture, on_left ? 0 : 1, 0);
        g.cycles(4);
    }

    g.cycles(2);
    std::uint64_t sprites = co_await g.invoke(fn::operator_new_array_00100480, 0x001C93D8u, LifeBar::kSprites * Sprite::kBytes + kArrayHeader);
    g.cycles(2);
    if (sprites != 0u) {
        g.cycles(8);
        sprites = co_await g.invoke(fn::construct_new_array_001022A0, 0x001C9400u, sprites, Sprite::kConstructor, Sprite::kDestructor, Sprite::kBytes, LifeBar::kSprites);
        g.cycles(1);
    }
    g.write32(bar + barra_vida_hud_2::arreglo_partes_a, u32(sprites));
    g.cycles(3);
    for (std::uint32_t i = 0; i < LifeBar::kSprites; ++i) {
        constexpr std::uint32_t kTextured = 0x001C9510u;
        if (i != 0u) {
            co_await g.loop(0x001C9410u);
            sprites = word(u32(sprites) + Sprite::kBytes);
        }
        const Sprite sprite{g, sprites};
        g.cycles(4);
        co_await sprite.method(Sprite::kInitialize, 0x001C9420u);
        g.cycles(10);
        std::uint32_t texture = 0u;
        if (i == LifeBar::kFrameSprite) {
            texture = Sprite::texture(g, screen, g.read32(reg(c, gp) - (life.on_left() ? gp_::barra_textura_marco_1 : gp_::barra_textura_marco_2)));
            g.cycles(9);
        } else if (i == LifeBar::kPortrait) {
            const std::uint32_t character = g.read16(bar + barra_vida_hud_2::id_personaje);
            bool has_portrait = character != kNobody;
            g.cycles(4);
            if (has_portrait) {
                has_portrait = character < kSelectable;
                g.cycles(has_portrait ? 5 : 8);
                if (has_portrait) co_await g.loop(0x001C94C0u);
                g.cycles(3);
            }
            if (has_portrait) {
                g.cycles(2);
                const std::uint64_t base = co_await g.invoke(fn::map_variant_character_id_to_base_001D8740, 0x001C94D4u, character);
                texture = Sprite::texture(g, portraits, u16(base));
                g.cycles(5);
            } else {
                texture = Sprite::texture(g, portraits, g.read32(reg(c, gp) - gp_::barra_textura_sin_retrato));
                g.cycles(5);
                co_await g.loop(kTextured);
            }
        } else {
            const bool light = i < LifeBar::kCounter;
            texture = Sprite::texture(g, screen, g.read32(reg(c, gp) - (light ? gp_::barra_textura_luces : gp_::barra_textura_contador)));
            g.cycles(light ? 5 : 4);
        }
        g.cycles(5);
        co_await g.invoke(fn::sprite_set_texture_with_flip_flags_001CB270, 0x001C9524u, sprites, texture, 0, 0);
        g.cycles(4);
    }
    g.write_float(bar + barra_vida_hud_2::progreso_aparicion, clean::kZero);
    g.write_float(bar + barra_vida_hud_2::vida_mostrada, kFullLife);
    g.write_float(bar + barra_vida_hud_2::vida_objetivo, kFullLife);
    g.write_float(bar + barra_vida_hud_2::velocidad_bajada, clean::kZero);
    g.cycles(7);
    const std::uint64_t result = co_await g.invoke(fn::hud_bars_setup_portrait_hp_sprites_001C7E70, 0x001C9550u, self);
    g.cycles(12);
    co_return result;
}

// hud_bars_setup_portrait_hp_sprites_001C7E70(a0 = barra_vida_hud_2): pone el retrato y los otros ocho dibujos en su lugar, dibuja la vida y acomoda los diez dibujos del medidor de cosmo, si tiene.
// MOD-HOOK: donde va cada dibujo de la barra y que pedazo de su textura muestra: los numeros de cada caso (el primero es el lado 1, a la izquierda). La profundidad: kFrontDepth.
Task hud_bars_setup_portrait_hp_sprites_001C7E70(Guest &g) {
    constexpr Float kFrontDepth{f32(4096.0f)};
    const std::uint64_t self = g.arg(0);
    const LifeBar life{g, u32(self)};
    std::uint64_t at = word(life.sprite(0u));
    g.cycles(10);
    co_await g.invoke(fn::hud_set_portrait_texture_by_index_001C8170, 0x001C7E98u, self, g.read16(life.bar + barra_vida_hud_2::id_personaje));
    g.cycles(2);
    for (std::uint32_t i = 0; i < LifeBar::kSprites; ++i) {
        if (i != 0u) {
            co_await g.loop(0x001C7EA0u);
            at = word(u32(at) + Sprite::kBytes);
        }
        const Sprite sprite{g, at};
        const bool on_left = life.on_left();
        g.cycles(10);
        if (i == LifeBar::kFrameSprite) {
            sprite.place(Float{on_left ? f32(8.0f) : f32(280.0f)}, Float{f32(15.0f)});
            g.cycles(on_left ? 10 : 9);
        } else if (i >= LifeBar::kFirstDigit) {
            const Float shift = Guest::from_int(8u * (i - LifeBar::kFirstDigit));
            sprite.place(g.add(Float{on_left ? f32(184.0f) : f32(328.0f)}, shift), Float{f32(48.0f)});
            sprite.cut_out(Float{f32(16.0f)}, clean::kZero, Float{f32(10.0f)}, Float{f32(12.0f)});
            g.cycles(32);
        } else if (i == LifeBar::kCounter) {
            sprite.place(Float{on_left ? f32(168.0f) : f32(312.0f)}, Float{f32(48.0f)});
            sprite.cut_out(clean::kZero, clean::kZero, Float{f32(16.0f)}, Float{f32(12.0f)});
            g.cycles(on_left ? 24 : 23);
        } else if (i >= LifeBar::kFirstLight) {
            const Float shift = Guest::from_int(24u * (i - LifeBar::kFirstLight));
            sprite.place(on_left ? g.add(Float{f32(24.0f)}, shift) : g.sub(Float{f32(464.0f)}, shift), Float{f32(64.0f)});
            sprite.cut_out(Float{f32(320.0f)}, Float{f32(29.0f)}, Float{f32(28.0f)}, Float{f32(27.0f)});
            g.cycles(31);
        }
        g.cycles(8);
        co_await g.invoke(fn::sprite_set_depth_0014C5F0, 0x001C8108u, at, g.add(kFrontDepth, Guest::from_int(i)));
        g.cycles(4);
        co_await sprite.method(Sprite::kRefresh, 0x001C8118u);
        g.cycles(5);
    }
    g.cycles(2);
    std::uint64_t result = co_await g.invoke(fn::hud_update_hp_bar_001C8330, 0x001C8134u, self);
    const std::uint32_t gauge = g.read32(life.bar + barra_vida_hud_2::medidor_pulso);
    g.cycles(3);
    if (gauge != 0u) {
        g.cycles(2);
        result = co_await g.invoke(fn::hud_bars_place_ten_sprites_001CA4A0, 0x001C8148u, gauge);
    }
    g.cycles(7);
    co_return result;
}

// ---- El medidor del Big Bang Attack, los golpes seguidos y el mensaje que crece ----

// hud_number_construct_three_sprites_001C98A0(a0 = los golpes seguidos, a1 = paquete de texturas): crea sus tres dibujos: las dos cifras y la palabra que las acompana, en el lado que le toca, y muestra
// gp_::numero_inicial.
// MOD-HOOK: donde van: los numeros de `place` y `write` (kX: el primero es el lado 1).
Task hud_number_construct_three_sprites_001C98A0(Guest &g) {
    constexpr std::uint32_t kPack = 0u, kSide = 8u, kSprites = 16u, kCount = 3u, kWord = 2u, kArrayHeader = 16u;  // de los golpes seguidos; cuantos dibujos y cual es la palabra
    constexpr Float kDepth{f32(4106.0f)}, kWordDepth{f32(4106.01f)};
    Cpu &c = *g.c;
    const std::uint64_t saved = g.arg(0);
    const std::uint32_t self = u32(saved);
    g.write32(self + kPack, u32(g.arg(1)));
    const std::uint32_t pack = g.read32(self + kPack), index = g.read32(reg(c, gp) - gp_::numero_textura);
    const std::uint32_t texture = Sprite::texture(g, pack, index);
    g.cycles(15);
    std::uint64_t sprites = co_await g.invoke(fn::operator_new_array_00100480, 0x001C98DCu, kCount * Sprite::kBytes + kArrayHeader);
    g.cycles(2);
    if (sprites != 0u) {
        g.cycles(8);
        sprites = co_await g.invoke(fn::construct_new_array_001022A0, 0x001C9904u, sprites, Sprite::kConstructor, Sprite::kDestructor, Sprite::kBytes, kCount);
        g.cycles(1);
    }
    g.write32(self + kSprites, u32(sprites));
    g.cycles(3);
    for (std::uint32_t i = 0; i < kCount; ++i) {
        if (i != 0u) {
            sprites = word(u32(sprites) + Sprite::kBytes);
            co_await g.loop(0x001C9914u);
        }
        const Sprite sprite{g, sprites};
        g.cycles(4);
        co_await sprite.method(Sprite::kInitialize, 0x001C9924u);
        g.cycles(5);
        co_await g.invoke(fn::sprite_set_texture_with_flip_flags_001CB270, 0x001C9938u, sprites, texture, 0, 0);
        g.cycles(3);
        if (i != kWord) {
            sprite.write(Sprite::kWidth, Float{f32(32.0f)});
            sprite.write(Sprite::kHeight, Float{f32(56.0f)});
            sprite.write(Sprite::kY, Float{f32(96.0f)});
            g.cycles(11);
            co_await g.invoke(fn::sprite_set_depth_0014C5F0, 0x001C9A28u, sprites, kDepth);
            g.cycles(2);
            co_await g.loop(0x001C99C8u);
        } else {
            sprite.cut_out(Float{f32(320.0f)}, clean::kZero, Float{f32(88.0f)}, Float{f32(28.0f)});
            sprite.write(Sprite::kY, Float{f32(116.0f)});
            const bool on_left = g.read32(self + kSide) == kLeftSide;
            sprite.write(Sprite::kX, Float{on_left ? f32(48.0f) : f32(424.0f)});
            g.cycles(on_left ? 29 : 28);
            co_await g.invoke(fn::sprite_set_depth_0014C5F0, 0x001C99C4u, sprites, kWordDepth);
            g.cycles(1);
        }
        g.cycles(4);
        co_await sprite.method(Sprite::kRefresh, 0x001C99D8u);
        g.cycles(4);
    }
    g.cycles(3);
    const std::uint64_t result = co_await g.invoke(fn::hud_number_show_two_digits_001C96B0, 0x001C99F4u, saved, reg(c, gp) - gp_::numero_inicial);
    g.cycles(9);
    co_return result;
}

// hud_toggle_element_flag_visibility_001C9A50(a0 = hud_sprite_texturizado, a1): con a1 esconde el medidor y lo deja en pausa (gp_::medidor_bit_pausa); con a1 = 0 le saca la pausa, y es su actualizacion
// la que lo vuelve a mostrar.
Task hud_toggle_element_flag_visibility_001C9A50(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = u32(g.arg(0));
    std::uint64_t result = c.r[v0].d[0];
    const auto bits = [&](std::uint32_t name) { return g.read16(reg(c, gp) - name); };
    g.cycles(5);
    if (g.arg(1) != 0u) {
        g.cycles(6);
        result = co_await Sprite::set_hidden(g, g.read32(self + hud_sprite_texturizado::sprite), true, 0x001C9A9Cu);
        const std::uint32_t flags = g.read16(self + hud_sprite_texturizado::banderas) | bits(gp_::medidor_bit_pausa);
        g.cycles(5);
        g.write16(self + hud_sprite_texturizado::banderas, flags);
        co_await g.loop(0x001C9A7Cu);
        clean::leave_in_v1(c, flags);
    } else {
        const std::uint32_t flags = g.read16(self + hud_sprite_texturizado::banderas) & ~bits(gp_::medidor_bit_fin_pausa);
        g.write16(self + hud_sprite_texturizado::banderas, flags);
        clean::leave_in_v1(c, flags);
        g.cycles(6);
    }
    g.cycles(5);
    co_return result;
}

// Lo que se agranda y se achica cuando el medidor se llena (barra_vida_hud_2::mensaje_con_zoom).
struct Zoom {
    static constexpr std::uint32_t kFlags = 6u, kSprite = 16u, kScale = 20u, kClock = 24u, kOpacity = 28u, kPhase = 32u;  // kPhase: u16
    static constexpr std::uint32_t kNone = 0u, kGrowing = 50u, kLeaving = 51u;                                            // de kPhase
    static constexpr Float kSize{f32(128.0f)}, kFrames{f32(60.0f)}, kTurn{f32(0.1f)};
    Guest &g;
    std::uint32_t zoom;

    std::uint32_t sprite() const { return g.read32(zoom + kSprite); }
    void resize(Float size) const {
        g.write_float(sprite() + Sprite::kWidth, size);
        g.write_float(sprite() + Sprite::kHeight, size);
    }
    void turn(Float speed) const {
        const Float step = g.read_float(dato::paso_tiempo_combate);
        const std::uint32_t at = sprite() + Sprite::kAngle;
        g.write_float(at, g.mul_add(g.read_float(at), speed, step));
    }
    Guest::Call set_opacity(Float value, std::uint32_t back) const { return g.invoke(fn::set_float_at_12_0015F010, back, sprite() + Sprite::kColor, value); }
    Guest::Call refresh(std::uint32_t back) const { return Sprite{g, word(sprite())}.method(Sprite::kRefresh, back); }
};

// hud_message_start_zoom_001C78A0(a0 = barra_vida_hud_2): vacia el medidor del Big Bang Attack y, en su lugar, empieza a agrandarse el dibujo de mensaje_con_zoom, del mismo tamano y con el mismo giro.
// No hace nada si la barra esta escondida.
Task hud_message_start_zoom_001C78A0(Guest &g) {
    constexpr std::uint32_t kTextureWidth = 52u, kGaugeShown = 20u, kGaugeTarget = 24u;
    Cpu &c = *g.c;
    const std::uint32_t bar = u32(g.arg(0));
    g.cycles(10);
    if (!Sprite::shown(g, g.read16(bar + barra_vida_hud_2::banderas))) {
        clean::leave_in_v1(c, 0u);
        g.cycles(6);
        co_return c.r[v0].d[0];
    }
    const std::uint32_t full = g.read32(g.read32(bar + barra_vida_hud_2::medidor_creciente) + hud_sprite_texturizado::sprite);
    const Float whole = Guest::from_int(g.read16(g.read32(full + Sprite::kTexture) + kTextureWidth)), angle = g.read_float(full + Sprite::kAngle);
    const Float scale = g.div(g.read_float(full + Sprite::kWidth), whole);
    const Zoom message{g, g.read32(bar + barra_vida_hud_2::mensaje_con_zoom)};
    g.cycles(18);
    if (Sprite::shown(g, g.read16(message.zoom + Zoom::kFlags))) {
        g.write_float(message.zoom + Zoom::kScale, scale);
        g.write_float(message.sprite() + Sprite::kAngle, angle);
        const Float size = g.mul(Zoom::kSize, scale);
        g.cycles(14);
        co_await Sprite::set_hidden(g, message.sprite(), false, 0x001C79A4u);
        message.resize(size);
        g.cycles(8);
        co_await message.set_opacity(g.read_float(message.zoom + Zoom::kOpacity), 0x001C79C4u);
        g.cycles(5);
        co_await message.refresh(0x001C79D8u);
        g.write_float(message.zoom + Zoom::kClock, clean::kZero);
        g.write16(message.zoom + Zoom::kPhase, Zoom::kGrowing);
        g.cycles(5);
        co_await g.invoke(fn::hud_message_animate_zoom_phases_001CAEE0, 0x001C79ECu, message.zoom);
    }
    const std::uint32_t gauge = g.read32(bar + barra_vida_hud_2::medidor_creciente);
    g.write_float(gauge + kGaugeTarget, clean::kZero);
    g.write_float(gauge + kGaugeShown, clean::kZero);
    g.cycles(9);
    const std::uint64_t result = co_await Sprite::set_hidden(g, g.read32(gauge + hud_sprite_texturizado::sprite), true, 0x001C7A10u);
    g.cycles(6);
    co_return result;
}

// hud_message_animate_zoom_phases_001CAEE0(a0 = Zoom): un cuadro del dibujo que se agranda: aparece girando durante 30 cuadros (kGrowing, el reloj sube de a dos) y despues se agranda y se va en 60
// (kLeaving).
// MOD-HOOK: cuanto dura: Zoom::kFrames y kGrowSpeed; cuanto gira: Zoom::kTurn.
Task hud_message_animate_zoom_phases_001CAEE0(Guest &g) {
    constexpr Float kGrowSpeed{f32(2.0f)};
    Cpu &c = *g.c;
    const Zoom message{g, u32(g.arg(0))};
    const std::uint32_t clock = message.zoom + Zoom::kClock, phase = g.read16(message.zoom + Zoom::kPhase);
    const Float scale = g.read_float(message.zoom + Zoom::kScale), part = g.div(g.read_float(clock), Zoom::kFrames), size = g.mul(Zoom::kSize, scale);
    std::uint64_t result = c.r[v0].d[0];
    clean::leave_in_f0(c, scale);
    g.cycles(16);
    if (phase == Zoom::kNone) {
        clean::leave_in_v1(c, Zoom::kSize.bits);
        g.cycles(4);
        co_return result;
    }
    g.cycles(3);
    if (phase == Zoom::kLeaving) {
        g.write_float(clock, g.sub(g.read_float(clock), g.read_float(dato::paso_tiempo_combate)));
        const Float now = g.read_float(message.zoom + Zoom::kScale);
        g.write_float(message.zoom + Zoom::kScale, g.mul_add(now, g.div(now, Zoom::kFrames), g.read_float(dato::paso_tiempo_combate)));
        g.cycles(17);
        if (clean::less_or_equal(c, g.read_float(clock), clean::kZero)) {
            g.cycles(6);
            result = co_await Sprite::set_hidden(g, message.sprite(), true, 0x001CB050u);
            g.cycles(2);
            g.write16(message.zoom + Zoom::kPhase, Zoom::kNone);
        } else {
            message.resize(size);
            g.cycles(9);
            co_await message.set_opacity(g.mul(part, g.read_float(message.zoom + Zoom::kOpacity)), 0x001CB07Cu);
            message.turn(Zoom::kTurn);
            g.cycles(16);
            result = co_await message.refresh(0x001CB0BCu);
        }
        g.cycles(4);
        co_return result;
    }
    g.cycles(3);
    if (phase != Zoom::kGrowing) {
        clean::leave_in_v1(c, Zoom::kGrowing);
        g.cycles(6);
        g.write16(message.zoom + Zoom::kPhase, Zoom::kNone);
        co_return result;
    }
    const Float step = g.read_float(dato::paso_tiempo_combate);
    g.write_float(clock, g.mul_add(g.read_float(clock), kGrowSpeed, step));
    message.resize(size);
    message.turn(g.mul(Zoom::kTurn, part));
    g.cycles(29);
    co_await message.set_opacity(g.read_float(message.zoom + Zoom::kOpacity), 0x001CAFB4u);
    g.cycles(5);
    result = co_await message.refresh(0x001CAFC8u);
    const bool growing = clean::less(c, g.read_float(clock), Zoom::kFrames);
    clean::leave_in_v1(c, Zoom::kFrames.bits);
    clean::leave_in_f0(c, Zoom::kFrames);
    g.cycles(7);
    if (!growing) {
        const std::uint32_t next = g.read16(message.zoom + Zoom::kPhase) + 1u;
        clean::leave_in_v1(c, next);
        g.cycles(4);
        g.write16(message.zoom + Zoom::kPhase, next);
    }
    g.cycles(4);
    co_return result;
}

// ---- Dibujar la vida ----

// hud_bar_split_width_by_ratio_001CB5A0(a0 = barra_vida_hud_2 + reparto_ancho, a1 = tramo, a2 = que parte se llena, float *, a3 = ancho entero, float *, t0 = donde empieza, float *): dibuja solo esa parte
// del tramo. Del lado 1 queda la parte de la derecha: por eso se corre lo que falta. Contesta 0, y lo esconde, si no queda nada.
Task hud_bar_split_width_by_ratio_001CB5A0(Guest &g) {
    constexpr std::uint32_t kSide = 8u;                                                                 // de reparto_ancho: el lado (barra_vida_hud_2::lado_jugador)
    constexpr std::uint32_t kPlaces = 160u, kUvs = 188u;                                                // del tramo: donde va cada esquina y que punto de la textura muestra
    constexpr std::uint32_t kTopLeft = 0u, kTopRight = 8u, kBottomLeft = 16u, kBottomRight = 24u;       // la x de cada esquina
    Cpu &c = *g.c;
    const std::uint32_t segment = u32(g.arg(1));
    const Float part = g.read_float(g.arg(2));
    g.cycles(7);
    if (clean::less_or_equal(c, part, clean::kZero)) {
        g.cycles(5);
        co_await Sprite::set_hidden(g, segment, true, 0x001CB648u);
        g.cycles(4);
        co_return 0u;
    }
    const auto write_x = [&](std::uint32_t corners, std::uint32_t top, std::uint32_t bottom, Float value) {
        g.write_float(g.read32(segment + corners) + top, value);
        g.write_float(g.read32(segment + corners) + bottom, value);
    };
    const Float whole = g.read_float(g.arg(3)), shown = g.mul(whole, part), rest = g.sub(whole, shown);
    write_x(kPlaces, kTopRight, kBottomRight, shown);
    const bool on_left = g.read32(u32(g.arg(0)) + kSide) == kLeftSide;
    const Float x = g.read_float(g.arg(4));
    g.write_float(segment + Sprite::kX, on_left ? g.add(x, rest) : x);
    if (on_left) write_x(kUvs, kTopLeft, kBottomLeft, rest);
    else write_x(kUvs, kTopRight, kBottomRight, rest);
    g.cycles(on_left ? 22 : 20);
    co_await Sprite{g, g.arg(1)}.method(Sprite::kRefresh, 0x001CB62Cu);
    g.cycles(5);
    co_return 1u;
}

// hud_update_hp_bar_001C8330(a0 = barra_vida_hud_2): dibuja la vida (vida_objetivo) y lo que se acaba de perder (vida_mostrada), cada una en dos tramos de 100, y muestra las luces y el contador que tenga.
// No hace nada si la barra esta escondida.
// MOD-HOOK: solo lo que se dibuja, no la vida del luchador. Los colores: dato::barra_color_vida_1_llena, _vacia, dato::barra_color_vida_2_llena y _vacia; el ancho: dato::barra_ancho.
Task hud_update_hp_bar_001C8330(Guest &g) {
    constexpr std::uint32_t kLostLow = 0u, kLifeLow = 1u, kLostHigh = 2u, kLifeHigh = 3u;
    constexpr std::uint32_t kOpacity = 12u;             // de un color
    constexpr std::uint32_t kCounterSprites = 3u;
    constexpr Float kHalf{f32(100.0f)};
    // En la pila: el color que se arma, que parte de su ancho ocupa cada tramo y donde empieza la barra.
    constexpr std::uint32_t kLowMix = 112u, kHighMix = 160u, kColor = 176u, kLostHighPart = 192u, kLifeHighPart = 196u, kLowPart = 200u, kX = 204u;
    Cpu &c = *g.c;
    const LifeBar life{g, u32(g.arg(0))};
    const std::uint32_t bar = life.bar, frame = reg(c, sp);
    g.cycles(11);
    const bool shown = Sprite::shown(g, g.read16(bar + barra_vida_hud_2::banderas));
    clean::leave_in_v1(c, 0u);
    if (!shown) {
        g.cycles(8);
        co_return c.r[v0].d[0];
    }
    // El color de una vida entre vacia (0) y llena (1), en los cuatro vertices del tramo: conserva la opacidad.
    const auto tint = [&](std::uint32_t segment, std::uint32_t empty, std::uint32_t full, Float part, std::uint32_t mix, Float opacity) {
        for (std::uint32_t i = 0; i < 3u; ++i) {
            const Float from = g.read_float(empty + 4u * i);
            g.write_float(frame + mix + 4u * i, g.mul_add(from, part, g.sub(g.read_float(full + 4u * i), from)));
        }
        g.write_float(frame + mix + kOpacity, clean::kOne);
        g.copy128(frame + mix, frame + kColor, v1);
        g.write_float(frame + kColor + kOpacity, opacity);
        g.copy128(frame + kColor, g.read32(segment + LifeBar::kVertices) + LifeBar::kColorBytes, t1);
        g.copy128(frame + kColor, g.read32(segment + LifeBar::kVertices) + 3u * LifeBar::kColorBytes, t1);
    };
    // Reparte el ancho del tramo; contesta 0 si no queda nada para dibujar.
    const auto split = [&](std::uint32_t segment, std::uint32_t part, std::uint32_t back) {
        return g.invoke(fn::hud_bar_split_width_by_ratio_001CB5A0, back, bar + barra_vida_hud_2::reparto_ancho, segment, frame + part, dato::barra_ancho, frame + kX);
    };

    const Float opacity = g.read_float(g.read32(life.segment(kLostLow) + LifeBar::kVertices) + kOpacity);
    g.write_float(frame + kX, Float{life.on_left() ? f32(21.0f) : f32(299.0f)});
    for (const std::uint32_t axis : {0u, 4u, 8u}) g.write_float(frame + kColor + axis, clean::kZero);
    const Float over = g.sub(g.read_float(bar + barra_vida_hud_2::vida_objetivo), kHalf);
    g.write_float(frame + kLowPart, over);
    const std::uint32_t life_high = life.segment(kLifeHigh);
    g.cycles(28);
    if (!clean::less_or_equal(c, over, clean::kZero)) {
        const Float part = g.div(over, kHalf);
        tint(life_high, dato::barra_color_vida_2_vacia, dato::barra_color_vida_2_llena, part, kHighMix, opacity);
        g.write_float(frame + kLifeHighPart, part);
        g.cycles(43);
        co_await split(life_high, kLifeHighPart, 0x001C84A8u);
        g.cycles(5);
        co_await life.set_hidden(life_high, false, 0x001C84BCu);
        g.write_float(frame + kLowPart, clean::kOne);
        g.cycles(3);
    } else {
        g.cycles(5);
        co_await life.set_hidden(life_high, true, 0x001C84DCu);
        g.write_float(frame + kLowPart, g.div(g.read_float(bar + barra_vida_hud_2::vida_objetivo), kHalf));
        g.cycles(6);
    }
    const std::uint32_t life_low = life.segment(kLifeLow);
    tint(life_low, dato::barra_color_vida_1_vacia, dato::barra_color_vida_1_llena, g.read_float(frame + kLowPart), kLowMix, opacity);
    g.cycles(45);
    const std::uint64_t has_life = co_await split(life_low, kLowPart, 0x001C85A8u);
    g.cycles(2);
    if (has_life != 0u) {
        g.cycles(5);
        co_await life.set_hidden(life_low, false, 0x001C86BCu);
        g.cycles(2);
        co_await g.loop(0x001C85B4u);
    } else {
        g.cycles(1);
    }

    const Float lost_over = g.sub(g.read_float(bar + barra_vida_hud_2::vida_mostrada), kHalf);
    g.write_float(frame + kLowPart, lost_over);
    const std::uint32_t lost_high = life.segment(kLostHigh);
    g.cycles(11);
    if (clean::less_or_equal(c, lost_over, clean::kZero)) {
        g.cycles(5);
        co_await life.set_hidden(lost_high, true, 0x001C86D8u);
        g.write_float(frame + kLowPart, g.div(g.read_float(bar + barra_vida_hud_2::vida_mostrada), kHalf));
        g.cycles(9);
        co_await g.loop(0x001C8628u);
    } else {
        g.write_float(frame + kLostHighPart, g.div(lost_over, kHalf));
        g.cycles(11);
        co_await split(lost_high, kLostHighPart, 0x001C860Cu);
        g.cycles(5);
        co_await life.set_hidden(lost_high, false, 0x001C8620u);
        g.write_float(frame + kLowPart, clean::kOne);
        g.cycles(2);
    }
    const std::uint32_t lost_low = life.segment(kLostLow);
    g.cycles(8);
    const std::uint64_t has_lost = co_await split(lost_low, kLowPart, 0x001C8648u);
    g.cycles(2);
    if (has_lost != 0u) {
        g.cycles(5);
        co_await life.set_hidden(lost_low, false, 0x001C8710u);
        g.cycles(2);
        co_await g.loop(0x001C8654u);
    } else {
        g.cycles(1);
    }

    std::uint32_t lights = g.read16(bar + barra_vida_hud_2::cantidad_partes_grupo_1);
    g.cycles(3);
    const bool has_lights = lights != 0u;
    for (std::uint32_t i = 0; i < lights; ++i) {
        if (i != 0u) co_await g.loop(0x001C871Cu);
        g.cycles(i != 0u ? 7 : 8);
        co_await life.set_hidden(life.sprite(LifeBar::kFirstLight + i), false, 0x001C8738u);
        lights = g.read16(bar + barra_vida_hud_2::cantidad_partes_grupo_1);
        g.cycles(5);
    }
    g.cycles(has_lights ? 2 : 1);
    const std::uint32_t counter = g.read16(bar + barra_vida_hud_2::cantidad_partes_grupo_2);
    if (has_lights) co_await g.loop(0x001C8664u);
    g.cycles(2);
    if (counter != 0u) {
        g.cycles(2);
        for (std::uint32_t i = 0; i < kCounterSprites; ++i) {
            if (i != 0u) co_await g.loop(0x001C8674u);
            g.cycles(7);
            co_await life.set_hidden(life.sprite(LifeBar::kCounter + i), false, 0x001C8690u);
            g.cycles(4);
        }
    }
    clean::leave_in_v1(c, 0u);
    g.cycles(8);
    co_return c.r[v0].d[0];
}

}  // namespace
