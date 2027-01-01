// combat: la escena de un Big Bang Attack, en C++ comun (etapa 4). Lo incluye overrides.cpp.
//
// Es una corrutina larga: por eso esta partida en pedazos (Part), que tambien pueden esperar una llamada del juego. Como leer lo demas: el comienzo de fighter_damage_tasks.cpp.
// Comprobacion: python tools/re/etapa4_check.py 1D1BB0 1D50F0 2B39B0 2B3A70 281850 281900 282630 282560 281A50 281BD0 281CB0 281DF0 282760 282AE0 282B40 282ED0 283020 2830A0 2831B0 283350 283420 1D5610 1D57C0 1D5880 1D6D00 1D3940

namespace {

// ---- Un pedazo de corrutina ----
//
// Task no se puede esperar desde otra corrutina propia. Un Part si: `co_await pedazo()` lo corre y devuelve su resultado, y si adentro una llamada queda esperando, espera todo.
// Lo escriben los metodos de una estructura que tenga `std::coroutine_handle<> waiting`: ahi queda anotado el pedazo de mas adentro, que es por donde hay que seguir.
// `run_parts` lo maneja desde la Task: cada vez que el juego la reanuda, sigue ese pedazo.
struct Part {
    struct promise_type {
        // Una espera del juego (g.invoke o g.loop) que ademas anota quien espera.
        template <class Wait> struct Noted {
            Wait wait;
            std::coroutine_handle<> &waiting;
            bool await_ready() { return wait.await_ready(); }
            void await_suspend(std::coroutine_handle<> self) {
                waiting = self;
                wait.await_suspend(self);
            }
            auto await_resume() { return wait.await_resume(); }
        };
        struct BackToCaller {
            bool await_ready() noexcept { return false; }
            std::coroutine_handle<> await_suspend(std::coroutine_handle<promise_type> self) noexcept { return self.promise().caller; }
            void await_resume() noexcept {}
        };

        std::coroutine_handle<> &waiting;
        std::coroutine_handle<> caller = std::noop_coroutine();
        std::uint64_t result = 0;

        template <class Owner, class... A> explicit promise_type(Owner &owner, A &&...) : waiting(owner.waiting) {}
        Part get_return_object() { return Part{std::coroutine_handle<promise_type>::from_promise(*this)}; }
        std::suspend_never initial_suspend() noexcept { return {}; }
        BackToCaller final_suspend() noexcept { return {}; }
        void return_value(std::uint64_t value) { result = value; }
        void unhandled_exception() { std::abort(); }
        Noted<Guest::Call> await_transform(Guest::Call wait) { return {wait, waiting}; }
        Noted<Guest::Loop> await_transform(Guest::Loop wait) { return {wait, waiting}; }
#if defined(__arm__) && !defined(call)
        template <std::uint32_t target> Noted<Guest::CallAt<target>> await_transform(Guest::CallAt<target> wait) { return {wait, waiting}; }
#endif
        Part &&await_transform(Part &&part) { return std::move(part); }
    };
    std::coroutine_handle<promise_type> handle;

    explicit Part(std::coroutine_handle<promise_type> h) : handle(h) {}
    Part(const Part &) = delete;
    Part &operator=(const Part &) = delete;
    ~Part() { handle.destroy(); }

    bool await_ready() const { return handle.done(); }
    void await_suspend(std::coroutine_handle<> caller) { handle.promise().caller = caller; }
    std::uint64_t await_resume() const { return handle.promise().result; }
};

// ---- El aviso del boton ----

// Donde va y cuanto mide el dibujo del aviso del boton: cuadrado y centrado en su lugar. `left` va de 1 a 0,5 y el lado, de 254 a 127.
// MOD-HOOK: el lugar del aviso, kCentreX y kCentreY, y lo que mide al final, kSmallest.
struct PromptPlace {
    static constexpr Float kHalf{f32(0.5f)}, kTwo{f32(2.0f)}, kSmallest{f32(127.0f)}, kCentreX{f32(448.0f)}, kCentreY{f32(64.0f)};
    static constexpr std::uint32_t kX = 32u, kY = 36u, kWidth = 164u, kHeight = 168u;  // del dibujo

    static void shrink(Guest &g, std::uint32_t prompt, Float left) {
        const auto sprite = [&] { return g.read32(prompt); };
        const Float size = g.mul_add(kSmallest, kSmallest, g.mul(kTwo, g.sub(left, kHalf)));
        g.c->r[a1].d[0] = word(kSmallest.bits);  // sobras del original: no se comprobo que el metodo que refresca el dibujo no las lea
        g.c->r[a2].d[0] = word(kTwo.bits);
        g.write_float(sprite() + kWidth, size);
        g.write_float(sprite() + kHeight, size);
        g.write_float(sprite() + kX, g.sub(kCentreX, g.div(g.read_float(sprite() + kWidth), kTwo)));
        g.write_float(sprite() + kY, g.sub(kCentreY, g.div(g.read_float(sprite() + kHeight), kTwo)));
    }
};

// bba_prompt_missed_001D6D00(a0 = grupo_sprites_combate, a1 = 0 para empezar y otra cosa en cada cuadro que sigue): el rival apreto antes de tiempo. Muestra los dos dibujos del aviso; el segundo se
// achica del doble a su medida en los primeros 30 cuadros, a los 60 cuadros se desvanecen los dos en 20 mas, y despues los esconde.
// MOD-HOOK: cuanto dura: kShown y kFading.
Task bba_prompt_missed_001D6D00(Guest &g) {
    constexpr Float kShown{f32(60.0f)}, kFading{f32(20.0f)}, kGone{f32(-20.0f)}, kSide{f32(127.0f)};
    constexpr std::uint32_t kMissed = 114u, kPrompts = 12u, kPromptBytes = 1136u, kCount = 2u, kLayer = grupo_sprites_combate::argumento_colocacion;  // del grupo; kMissed (std::uint8_t): ya se mostro
    constexpr std::uint32_t kPromptTable = 16u, kShow = 20u, kHide = 24u, kTask = 12u, kSpriteTable = 8u, kRefresh = 36u;                             // del aviso y de su dibujo
    constexpr std::uint32_t kFromX = 172u, kFromY = 176u, kToX = 180u, kToY = 184u, kColour = 192u;                                                 // del dibujo: que parte de la textura
    Cpu &c = *g.c;
    const std::uint32_t group = u32(g.arg(0)), clock = group + grupo_sprites_combate::tiempo;
    const std::uint32_t first = g.read32(group + kPrompts), second = first + kPromptBytes;
    const auto method = [&](std::uint32_t object, std::uint32_t table, std::uint32_t slot) { return g.read32(g.read32(object + table) + slot); };
    const bool starts = g.arg(1) == 0u;

    g.cycles(10);
    if (starts) {
        g.write8(group + kMissed, 1u);
        g.cycles(5);
        for (std::uint32_t which = 0u;;) {
            const std::uint32_t prompt = which == 0u ? first : second;
            const auto sprite = [&] { return g.read32(prompt); };
            const Float side = Guest::from_int(127u * which + 127u);
            g.write_float(sprite() + PromptPlace::kWidth, side);
            g.write_float(sprite() + PromptPlace::kHeight, side);
            g.write_float(sprite() + kFromX, Guest::from_int(128u * which));
            g.write32(sprite() + kFromY, 0u);
            g.write_float(sprite() + kToX, g.add(kSide, g.read_float(sprite() + kFromX)));
            g.write_float(sprite() + kToY, kSide);
            g.cycles(29);
            co_await g.invoke(method(prompt, kPromptTable, kShow), 0x001D6F50u, prompt, g.read32(group + kLayer), 0);
            g.cycles(5);
            co_await g.invoke(method(sprite(), kSpriteTable, kRefresh), 0x001D6F64u, sprite());
            g.cycles(which == 0u ? 8 : 7);
            if (++which == kCount) break;
            co_await g.loop(0x001D6EDCu);
        }
        g.cycles(3);
        g.write_float(clock, kShown);
        co_await g.loop(0x001D6D2Cu);
    } else {
        g.cycles(1);
    }

    g.cycles(4);
    const std::uint64_t shown = co_await g.invoke(fn::task_finish_state_after_2_frames_0013EE30, 0x001D6D3Cu, g.read32(g.read32(g.read32(group + kPrompts)) + kTask));
    clean::leave_in_v1(c, 1u);
    g.cycles(3);
    if (shown != 1u) {
        g.cycles(8);
        co_return c.r[v0].d[0];
    }
    const Float left = g.sub(g.read_float(clock), g.read_float(dato::paso_tiempo_combate));
    const bool over = clean::less_or_equal(c, left, clean::kZero);
    g.cycles(8);
    g.write_float(clock, left);
    if (!over) {
        const Float share = g.div(left, kShown);
        const bool small = clean::less_or_equal(c, share, PromptPlace::kHalf);
        g.cycles(11);
        if (!small) {
            PromptPlace::shrink(g, second, share);
            g.cycles(27);
        }
        const std::uint32_t sprite = g.read32(second);
        g.cycles(5);
        co_await g.invoke(method(sprite, kSpriteTable, kRefresh), 0x001D6EC0u, sprite);
        g.cycles(9);
        co_return c.r[v0].d[0];
    }

    const bool gone = clean::less_or_equal(c, left, kGone);
    const std::uint32_t prompts = g.read32(group + kPrompts);
    g.cycles(7);
    for (std::uint32_t which = 0u;;) {
        const std::uint32_t prompt = prompts + kPromptBytes * which;
        if (gone) {
            g.cycles(5);
            co_await g.invoke(method(prompt, kPromptTable, kHide), 0x001D6D98u, prompt, g.read32(group + kLayer));
        } else {
            const Float opacity = g.add(clean::kOne, g.div(g.read_float(clock), kFading));
            g.cycles(13);
            co_await g.invoke(fn::set_float_at_12_0015F010, 0x001D6DE8u, g.read32(prompt) + kColour, opacity);
            const std::uint32_t sprite = g.read32(prompt);
            g.cycles(5);
            co_await g.invoke(method(sprite, kSpriteTable, kRefresh), 0x001D6DFCu, sprite);
        }
        g.cycles(4);
        if (++which == kCount) break;
        co_await g.loop(gone ? 0x001D6D84u : 0x001D6DB4u);
    }
    clean::leave_in_v1(c, 0u);
    g.cycles(11);
    co_return c.r[v0].d[0];
}

// ---- La escena de un Big Bang Attack ----
//
// La abre battle_start_bba_scene_0027F7B0 y la carga combat_load_scene_coroutine_001D4490, que decide en que paso empieza. El principal es el que ataca y el rival, el que lo recibe.
//
//   0          la camara se acerca. Cuando falta poco aparece el aviso del boton; apretar antes de tiempo lo pierde (300)
//   299        la ventana: el aviso se achica durante 12 cuadros. Si el rival aprieta circulo ahi, le contesta (9); si no, sigue de largo (300)
//   9          contesto: el aviso termina de achicarse
//   10 y 11    el duelo de botones (BigBangStruggle, en combat_scene_clean.cpp). Gana el que ataca: 100. Gana el rival: 200
//   100 y 300  el ataque sigue su curso; en 300, ademas, se ve el aviso perdido (bba_prompt_missed_001D6D00)
//   110 y 111  una escena con voz: los dos pueden saltearla con un boton
//   200 a 203  el rival se da vuelta: una escena corta con el como principal
//   205 a 210  y le devuelve un Big Bang Attack
//   999, 1000  suelta los dibujos; termino
//
// En 0, 9, 100, 110, 111, 210, 299 y 300 ademas se mueve la escena (play): cuando la camara llega al final y no queda voz, pasa a 999.
struct BigBangScene {
    enum Step : std::uint32_t {
        kApproach = 0u, kAnswered = 9u, kOpenDuel = 10u, kDuel = 11u, kAttack = 100u, kStartVoice = 110u, kVoice = 111u, kLoadTurn = 200u, kPlayTurn = 202u, kCloseText = 203u,
        kLoadReturn = 205u, kWaitReturn = 206u, kPlayReturn = 210u, kWindow = 299u, kMissed = 300u, kRelease = 999u, kOver = 1000u
    };
    // Que hacer despues del paso de este cuadro: nada mas, mover la escena, o avisar que termino.
    enum After : std::uint64_t { kNothing, kPlay, kEnd };

    // El aviso del boton. El tiempo es el de la camara, en cuadros, contado desde el momento que marca el archivo de la escena.
    static constexpr Float kEarliest{f32(-180.0f)}, kWindowTime{f32(12.0f)};
    static constexpr std::uint32_t kSkipButtons = 0x6000u;                             // circulo o cruz
    static constexpr std::uint32_t kReturnScene = 0u, kTurnScene = 7u;                 // tipos de escena
    static constexpr std::uint32_t kSkippedClip = 5u, kOddCharacter = 104u;            // al saltear la voz: el movimiento que pone, y un personaje que lo busca en otra tabla
    static constexpr std::uint32_t kVectorsCharacter = 4u;                             // si este es el rival, cada cuadro se le mandan unos vectores a uno de sus objetos
    static constexpr std::uint32_t kNoVoice = 0xFFFFFFFFu, kNoSound = 0xFFFFu, kVolume = 127u, kCentre = 64u, kStopFade = 250u;

    // De la escena y de lo que cuelga de ella (lo que no tiene nombre en las estructuras).
    static constexpr std::uint32_t kPlace = 56u, kStopped = 337u;  // un dato que la escena pasa a sus partes, y si esta detenida
    static constexpr std::uint32_t kResetMethod = 36u;
    static constexpr std::uint32_t kPromptPart = 12u, kSide = 104u;  // del grupo de dibujos: el aviso, y de que lado esta el que ataca (0 o 1)
    static constexpr std::uint32_t kPromptTable = 16u, kPromptShow = 20u, kPromptHide = 24u, kSpriteTask = 12u, kSpriteTable = 8u, kRefresh = 36u;
    static constexpr std::uint32_t kTextureWidth = 180u, kTextureHeight = 184u;  // de su dibujo
    static constexpr std::uint32_t kVeilTable = 80u, kVeilDelete = 8u, kVeilShow = 16u, kVeilHide = 20u;                            // del velo del fondo
    static constexpr std::uint32_t kVeilSprite = 8u, kOpacity = 192u, kVeilTask = 256u, kVeilModelTable = 276u, kVeilClosed = 28u;
    static constexpr std::uint32_t kTextDelete = 156u, kTextShow = 164u, kTextClosed = 364u, kTextClose = 376u;  // de la ventana de texto
    static constexpr std::uint32_t kTextState = 860u, kTextReady = 864u, kTextGo = ventana_de_dialogo::interfaz_animacion + 48u;
    static constexpr std::uint32_t kControlTable = 56u, kAnswerMethod = 204u, kPadMethod = 224u;                 // del control: si contesta (circulo; la maquina lo sortea) y que mando usa
    static constexpr std::uint32_t kFighterTable = 12u, kAnimateMethod = 388u;
    static constexpr std::uint32_t kEntryBytes = 24u, kEntryTime = 8u, kEntryNow = 12u, kEntryNext = 14u, kEntryClip = 16u;  // de una entrada de la escena
    static constexpr std::uint32_t kPromptTime = 16u;                                                                       // de la entrada del archivo: cuando se abre la ventana
    static constexpr std::uint32_t kStreams = 4u, kStreamBytes = 40u;                                                       // del reproductor de flujos

    Guest &g;
    std::uint64_t scene, step_at;            // la escena, y donde esta el paso de tiempo de este cuadro
    std::coroutine_handle<> waiting{};       // ver Part
    Cpu &c = *g.c;

    std::uint32_t at(std::uint32_t field) const { return u32(scene) + field; }
    std::uint32_t field(std::uint32_t which) const { return g.read32(at(which)); }
    std::uint32_t group() const { return field(escena_cinematica_combate::conjunto_sprites_escena); }
    std::uint32_t veil() const { return field(escena_cinematica_combate::sprite_fundido); }
    std::uint32_t text() const { return field(escena_cinematica_combate::ventana_texto_216); }
    std::uint32_t sound_bank() const { return field(escena_cinematica_combate::banco_sonido_208); }
    std::uint32_t step() const { return field(escena_cinematica_combate::paso); }
    void go_to(std::uint32_t next) { g.write32(at(escena_cinematica_combate::paso), next); }
    std::uint32_t method(std::uint32_t object, std::uint32_t table, std::uint32_t slot) const { return g.read32(g.read32(object + table) + slot); }
    std::uint32_t scratch(std::uint32_t offset) const { return c.r[sp].w[0] + offset; }  // en la pila del juego

    // ---- Las voces ----

    static constexpr std::uint32_t kFirstVoice = escena_cinematica_combate::flujo_sonido_primero, kSecondVoice = escena_cinematica_combate::flujo_sonido_segundo;

    bool has_voice(std::uint32_t which) {
        const std::uint32_t voice = field(which);
        clean::leave_in_v1(c, word(voice));
        g.cycles(4);
        return voice != kNoVoice;
    }
    std::uint32_t stream(std::uint32_t player, std::uint32_t voice) const { return g.read32(player + kStreams) + kStreamBytes * voice; }
    // El reproductor de flujos (el original pide el juego dos veces).
    Part stream_player(std::uint32_t back_first, std::uint32_t back_second) {
        g.cycles(2);
        co_await g.invoke(fn::get_game_001363C0, back_first);
        g.cycles(2);
        const std::uint32_t game = u32(co_await g.invoke(fn::get_game_001363C0, back_second));
        co_return g.read32(game + juego::reproductor_flujos);
    }
    // Le hace una pregunta de si o no a una voz. `without`: lo que vale para una voz negativa.
    struct Question {
        std::uint32_t which, target, back_first, back_second, back;
        bool without = false;
    };
    Part ask_voice(Question q) {
        const std::uint32_t player = u32(co_await stream_player(q.back_first, q.back_second));
        const std::uint32_t voice = field(q.which);
        bool yes = q.without;
        g.cycles(3);
        if (i32(voice) >= 0) {
            g.cycles(6);
            yes = ((co_await g.invoke(q.target, q.back, stream(player, voice))).v0 & 0xFFu) != 0u;
        }
        g.cycles(4);
        co_return yes;
    }
    // Suelta la primera voz si ya termino. 0: termino pero todavia no se la puede soltar.
    Part drop_first_voice(Question busy, Question release) {
        if (!has_voice(kFirstVoice)) co_return 1u;
        if (co_await ask_voice(busy)) co_return 1u;
        co_return co_await ask_voice(release);
    }

    // ---- Los sonidos, los luchadores y la carga ----

    Part play_sound(std::uint32_t which, std::uint32_t back) {
        g.cycles(3);
        if (const std::uint32_t bank = sound_bank(); bank != 0u) {
            g.cycles(4);
            co_await g.invoke(fn::sound_bank_play_001CC8C0, back, bank, g.read16(which), kVolume, kCentre);
        }
        co_return 0u;
    }
    Part stop_active_sound(std::uint32_t back) {
        g.cycles(3);
        if (const std::uint32_t bank = sound_bank(); bank != 0u) {
            g.cycles(3);
            co_await g.invoke(fn::stop_entry_001CC730, back, bank, g.read16(at(escena_cinematica_combate::sonido_activo)), kStopFade);
        }
        g.write16(at(escena_cinematica_combate::sonido_activo), kNoSound);
        co_return 0u;
    }
    Guest::Call animate(std::uint32_t fighter, std::uint32_t back, Float time) { return g.invoke(method(fighter, kFighterTable, kAnimateMethod), back, fighter, time); }

    // Vacia la escena y carga otra, del lado contrario al del que atacaba.
    struct Loading {
        std::uint32_t kind, attacker, victim, mode;  // `mode`: donde esta el modo de carga
        std::uint32_t side_at, back_reset, back_load;
        bool keep_camera;  // conserva el lugar y la camara de la escena que habia
    };
    Part load(Loading how) {
        const std::uint32_t place = field(kPlace), camera = field(escena_cinematica_combate::camara_escena);
        g.cycles(6);
        co_await g.invoke(method(u32(scene), escena_cinematica_combate::tabla_virtual, kResetMethod), how.back_reset, scene);
        if (how.keep_camera) {
            g.write32(at(kPlace), place);
            g.write32(at(escena_cinematica_combate::camara_escena), camera);
            g.cycles(2);
        }
        g.write32(scratch(how.side_at), g.read32(group() + kSide) ^ 1u);
        g.cycles(11);
        co_await g.invoke(fn::combat_load_scene_coroutine_001D4490, how.back_load, scene, scratch(how.side_at), how.kind, field(how.attacker), field(how.victim), how.mode);
        co_return 0u;
    }

    // ---- 0, 9 y 299: el aviso y la ventana para contestar ----

    Float camera_time() {
        const std::uint32_t camera = field(escena_cinematica_combate::controlador_camara_80);
        g.cycles(camera != 0u ? 5 : 4);
        return camera != 0u ? g.read_float(camera + controlador_camara::tiempo) : clean::kZero;
    }
    Float prompt_time() const { return g.read_float(field(escena_cinematica_combate::entrada_archivo_escena) + kPromptTime); }

    // Si el rival contesta en este cuadro, pasa a `next`. `time` negativo: todavia no se abrio la ventana.
    Part ask_rival(Float time, std::uint32_t next, std::uint32_t back) {
        g.cycles(3);
        if (const std::uint32_t control = field(escena_cinematica_combate::objeto_externo_segundo); control != 0u) {
            g.cycles(4);
            const std::uint64_t answers = co_await g.invoke(method(control, kControlTable, kAnswerMethod), back, control, time);
            g.cycles(2);
            if (answers != 0u) {
                go_to(next);
                g.cycles(2);
            }
        }
        g.cycles(4);
        co_return step() == next;
    }
    Part approach() {
        const Float now = camera_time();
        const Float time = g.sub(now, prompt_time());
        const bool closed = clean::less(c, time, clean::kZero);
        c.f[12] = time.bits;  // sobra del original en los caminos que no le preguntan al rival
        g.cycles(7);
        if (!closed) {
            g.cycles(3);
            go_to(kWindow);
            co_await g.loop(0x001D1D74u);
        } else {
            const bool too_soon = clean::less(c, time, kEarliest);
            g.cycles(6);
            if (!too_soon && co_await ask_rival(time, kMissed, 0x001D1D2Cu)) {
                co_await play_sound(reg(c, gp) - gp_::bba_aviso_sonido_antes, 0x001D1D68u);
                g.cycles(3);
                co_await g.invoke(fn::bba_prompt_missed_001D6D00, 0x001D1D74u, group(), 0);
            }
        }
        g.cycles(2);
        co_return kPlay;
    }
    // `left` va de 1 a 0,5 (PromptPlace).
    void shrink_prompt(std::uint32_t prompt, Float left) {
        for (const std::uint32_t side : {kTextureWidth, kTextureHeight}) g.write_float(g.read32(prompt) + side, PromptPlace::kSmallest);
        PromptPlace::shrink(g, prompt, left);
        g.cycles(33);
    }
    Part window() {
        const std::uint32_t entered = step();
        const Float now = camera_time();
        const Float progress = g.div(g.sub(now, prompt_time()), kWindowTime);
        const bool open = clean::less(c, progress, clean::kOne);
        g.cycles(13);
        if (!open) co_return co_await close_window(entered);

        const std::uint32_t prompt = g.read32(group() + kPromptPart), place = group() + grupo_sprites_combate::argumento_colocacion;
        const Float left = g.sub(clean::kOne, progress);
        const bool small = clean::less_or_equal(c, left, PromptPlace::kHalf);
        g.cycles(8);
        if (!small) {
            shrink_prompt(prompt, left);
            co_await g.loop(0x001D1DE8u);
        }
        const std::uint32_t sprite = g.read32(prompt);
        g.cycles(5);
        co_await g.invoke(method(sprite, kSpriteTable, kRefresh), 0x001D1DFCu, sprite);
        g.cycles(3);
        const std::uint64_t shown = co_await g.invoke(fn::task_finish_state_after_2_frames_0013EE30, 0x001D1E08u, g.read32(g.read32(prompt) + kSpriteTask));
        g.cycles(3);
        std::uint32_t current = 0u;
        if (shown != 1u) {
            g.cycles(6);
            co_await g.invoke(method(prompt, kPromptTable, kPromptShow), 0x001D2830u, prompt, g.read32(place), 0);
            current = step();
            g.cycles(2);
            co_await g.loop(0x001D1E18u);
        } else {
            current = step();
            g.cycles(1);
        }
        g.cycles(3);
        if (current != kAnswered && co_await ask_rival(progress, kAnswered, 0x001D1E40u)) co_await play_sound(reg(c, gp) - gp_::bba_aviso_sonido_a_tiempo, 0x001D1E7Cu);
        g.cycles(2);
        co_return kPlay;
    }
    // Se acabo la ventana: de 9 pasa a 10 (el duelo) y de 299, a 300 (nadie contesto).
    Part close_window(std::uint32_t entered) {
        const std::uint32_t sprites = group();
        std::uint32_t current = 0u;
        bool hidden = false;
        g.write_float(sprites + grupo_sprites_combate::tiempo, clean::kZero);
        g.cycles(4);
        if (entered == kAnswered) {
            const std::uint32_t prompt = g.read32(sprites + kPromptPart);
            g.cycles(4);
            const std::uint64_t shown = co_await g.invoke(fn::task_finish_state_after_2_frames_0013EE30, 0x001D2868u, g.read32(g.read32(prompt) + kSpriteTask));
            g.cycles(3);
            hidden = shown == 1u;
            if (hidden) {
                g.cycles(5);
                co_await g.invoke(method(prompt, kPromptTable, kPromptHide), 0x001D2888u, prompt, g.read32(sprites + grupo_sprites_combate::argumento_colocacion));
                g.cycles(2);
                current = step();
                co_await g.loop(0x001D284Cu);
            } else {
                co_await g.loop(0x001D2848u);
            }
        }
        if (!hidden) {
            current = step();
            g.cycles(1);
        }
        g.cycles(3);
        go_to(current + 1u);
        co_await g.loop(0x001D1E7Cu);
        g.cycles(2);
        co_return kPlay;
    }

    // ---- 10 y 11: el duelo y que pasa segun quien lo gane ----

    Part open_duel() {
        const bool text_ready = g.read8(text() + kTextReady) != 0u;
        g.cycles(5);
        if (!text_ready) {
            g.cycles(2);
            g.write32(text() + kTextGo, 1u);
            co_await g.loop(0x001D20C8u);
        }
        go_to(step() + 1u);
        g.cycles(3);
        co_return co_await duel();
    }
    Part duel() {
        g.cycles(3);
        const std::uint64_t goes_on = co_await g.invoke(fn::combat_run_camera_intro_sequence_001D2980, 0x001D20E0u, scene, step_at);
        g.cycles(2);
        if (goes_on != 0u) co_return kNothing;

        g.write32(text() + kTextState, 2u);
        const std::uint32_t duel_sound = g.read16(at(escena_cinematica_combate::manija_sonido));
        c.r[a1].d[0] = duel_sound;  // sobra del original cuando no hay sonido que cortar
        g.cycles(7);
        if (duel_sound != kNoSound) {
            g.cycles(3);
            co_await g.invoke(fn::stop_entry_001CC730, 0x001D2904u, sound_bank(), duel_sound, kStopFade);
            g.cycles(3);
            g.write16(at(escena_cinematica_combate::manija_sonido), kNoSound);
            co_await g.loop(0x001D2104u);
        }
        // La barra termino pasada de 0: gano el rival.
        const bool rival_won = clean::less(c, g.read_float(group() + grupo_sprites_combate::valor_objetivo), clean::kZero);
        g.cycles(6);
        if (rival_won) {
            g.cycles(5);
            co_await g.invoke(method(text(), ventana_de_dialogo::tabla_virtual, kTextClose), 0x001D2924u, text());
            g.cycles(3);
            co_await g.invoke(fn::scene_start_components_if_ready_001AFD70, 0x001D2930u, scene, field(kPlace));
            g.cycles(3);
            go_to(kLoadTurn);
            co_await g.loop(0x001D25C0u);
            co_return kNothing;
        }

        co_await stop_active_sound(0x001D2134u);
        const std::uint32_t voice = field(kFirstVoice);
        g.cycles(6);
        if (voice != kNoVoice) {
            const std::uint32_t player = u32(co_await stream_player(0x001D2154u, 0x001D215Cu));
            g.cycles(2);
            if (i32(voice) >= 0) {
                g.cycles(7);
                co_await g.invoke(fn::voice_handle_toggle_001CF0F0, 0x001D2180u, stream(player, voice), 0);
            }
        }
        g.cycles(5);
        co_await g.invoke(fn::sprite_fade_start_with_repeat_0015A210, 0x001D2194u, veil(), reg(c, gp) - gp_::bba_sigue_velo_paso, reg(c, gp) - gp_::bba_sigue_velo_veces, 0);
        g.cycles(5);
        co_await g.invoke(method(text(), ventana_de_dialogo::tabla_virtual, kTextShow), 0x001D21A8u, text(), 0);
        g.cycles(3);
        go_to(kAttack);
        co_return kNothing;
    }

    // ---- 100, 110, 111 y 300: el ataque, con o sin voz ----

    Part missed() {
        g.cycles(2);
        co_await g.invoke(fn::bba_prompt_missed_001D6D00, 0x001D1E8Cu, group(), 1);
        co_return co_await attack();
    }
    Part attack() {
        const Float time{g.read32(dato::paso_tiempo_combate)};
        g.cycles(4);
        if (const std::uint32_t fighter = field(escena_cinematica_combate::luchador_principal); fighter != 0u) {
            g.cycles(4);
            co_await animate(fighter, 0x001D1EACu, time);
        }
        g.cycles(3);
        if (const std::uint32_t fighter = field(escena_cinematica_combate::luchador_rival); fighter != 0u) {
            g.cycles(4);
            co_await animate(fighter, 0x001D1EC8u, time);
        }
        g.cycles(2);
        co_return kPlay;
    }
    std::uint32_t current_entry() const {
        return field(escena_cinematica_combate::arreglo_entradas) + kEntryBytes * g.read16(at(escena_cinematica_combate::indice_entrada));
    }
    // Espera a que le llegue la hora a la entrada y ahi arranca la segunda voz.
    Part start_voice() {
        const bool now = clean::less_or_equal(c, g.read_float(current_entry() + kEntryTime), g.read_float(dato::entrada_escena_hora));
        g.cycles(12);
        if (now) {
            const std::uint32_t voice = field(kSecondVoice);
            const std::uint32_t player = u32(co_await stream_player(0x001D1F08u, 0x001D1F10u));
            std::uint32_t current = 0u;
            g.cycles(2);
            if (i32(voice) >= 0) {
                g.cycles(5);
                co_await g.invoke(fn::stream_player_set_volume_001CE8B0, 0x001D28A4u, player, voice, clean::kOne);
                g.cycles(8);
                co_await g.invoke(fn::stream_fade_001CF5B0, 0x001D28C4u, stream(player, voice), 0, clean::kZero);
                g.cycles(2);
                current = step();
                co_await g.loop(0x001D1F1Cu);
            } else {
                current = step();
                g.cycles(1);
            }
            go_to(current + 1u);
            g.cycles(2);
        }
        co_return co_await voice_scene();
    }
    // Mientras suena la segunda voz, cualquiera de los dos la saltea.
    Part voice_scene() {
        if (has_voice(kSecondVoice) && co_await ask_voice({kSecondVoice, fn::stream_busy_001CF330, 0x001D1F3Cu, 0x001D1F44u, 0x001D1F68u})) {
            const bool skip = co_await skip_pressed();
            g.cycles(2);
            if (skip) co_await skip_voice();
        }
        g.cycles(2);
        co_return kPlay;
    }
    Part skip_pressed() {
        constexpr std::uint32_t kNoPad = 0xFFFFu;
        bool pressed = false;
        g.cycles(3);
        for (std::uint32_t i = 0;;) {
            const auto fighter = [&] { return field(escena_cinematica_combate::luchador_principal + 4u * i); };  // el principal y, detras, el rival
            const auto ask_pad = [&](std::uint32_t back) {
                const std::uint32_t control = g.read32(fighter() + luchador::control);
                return g.invoke(method(control, kControlTable, kPadMethod), back, control);
            };
            g.cycles(3);
            if (fighter() != 0u) {
                g.cycles(3);
                if (g.read32(fighter() + luchador::control) != 0u) {
                    g.cycles(4);
                    const std::uint64_t pad = co_await ask_pad(0x001D1FB4u);
                    g.cycles(4);
                    if ((pad & 0xFFFFu) != kNoPad) {
                        g.cycles(2);
                        const std::uint64_t pads = co_await g.invoke(fn::get_pads_00135C90, 0x001D1FCCu);
                        g.cycles(7);
                        const std::uint64_t which = co_await ask_pad(0x001D1FE8u);
                        g.cycles(4);
                        const std::uint64_t buttons = co_await g.invoke(fn::pad_get_pressed_0013B180, 0x001D1FF8u, pads, u64(i64(std::int16_t(u16(which)))));
                        g.cycles(4);
                        if ((buttons & kSkipButtons) != 0u) {
                            pressed = true;
                            g.cycles(2);
                        }
                    }
                }
            }
            g.cycles(4);
            if (++i == 2u) break;
            co_await g.loop(0x001D1F8Cu);
        }
        co_return pressed;
    }
    // Vuelve la entrada al principio, le pone al que ataca el movimiento que sigue y apaga la voz.
    Part skip_voice() {
        g.cycles(3);
        if (field(escena_cinematica_combate::arreglo_entradas) != 0u) {
            const std::uint32_t entry = current_entry(), clip_at = scratch(158u);
            g.write_float(entry + kEntryTime, clean::kZero);
            g.write16(entry + kEntryClip, kSkippedClip);
            g.write16(entry + kEntryNow, g.read16(entry + kEntryNext));
            g.write16(clip_at, kSkippedClip);
            const std::uint32_t fighter = field(escena_cinematica_combate::luchador_principal), body = fighter + 192u;
            const bool odd = g.read16(fighter + luchador::id_personaje) == kOddCharacter;
            g.cycles(19);
            const std::uint64_t record = co_await g.invoke(fn::find_keyed_record_with_fallback_0034B7B0, 0x001D2080u, body + 916u, clip_at, odd ? 1u : 0u);
            g.write32(body + 952u, u32(record));
            g.cycles(1);
        }
        const std::uint32_t fade_at = scratch(144u), voice = field(kSecondVoice);
        g.write_float(fade_at, clean::kOne);
        g.cycles(2);
        const std::uint32_t player = u32(co_await stream_player(0x001D2094u, 0x001D209Cu));
        g.cycles(2);
        if (i32(voice) >= 0) {
            g.cycles(7);
            co_await g.invoke(fn::update_fade_001CF3B0, 0x001D28E8u, stream(player, voice), fade_at);
            g.cycles(2);
            co_await g.loop(0x001D20A8u);
        } else {
            g.cycles(1);
        }
        g.write32(at(kSecondVoice), kNoVoice);
        g.cycles(1);
        co_return 0u;
    }

    // ---- 200 a 210: el rival se da vuelta y devuelve el ataque ----

    Part parts_ready(std::uint32_t back) {
        g.cycles(2);
        const std::uint64_t ready = co_await g.invoke(fn::scene_check_all_components_ready_001AFBF0, back, scene);
        g.cycles(2);
        co_return ready;
    }
    Part text_closed(std::uint32_t back) {
        g.cycles(5);
        const std::uint64_t closed = co_await g.invoke(method(text(), ventana_de_dialogo::tabla_virtual, kTextClosed), back, text());
        g.cycles(2);
        co_return closed;
    }
    Part load_turn() {
        if (!co_await parts_ready(0x001D21BCu)) co_return kNothing;
        if (!co_await text_closed(0x001D21D8u)) co_return kNothing;
        const std::uint32_t place = field(kPlace), camera = field(escena_cinematica_combate::camara_escena);
        co_await load({kTurnScene, escena_cinematica_combate::luchador_rival, escena_cinematica_combate::luchador_principal, reg(c, gp) - gp_::bba_se_da_vuelta_modo, 152u, 0x001D21F8u,
                       0x001D2224u, false});
        g.cycles(4);
        co_await g.invoke(fn::start_scene_camera_cast_and_effects_001AFFD0, 0x001D2234u, scene, place, camera);
        g.cycles(5);
        co_await g.invoke(method(veil(), kVeilTable, kVeilHide), 0x001D2248u, veil(), 0);
        g.cycles(3);
        go_to(kPlayTurn);
        co_return kNothing;
    }
    Part play_turn() {
        if (!co_await drop_first_voice({kFirstVoice, fn::stream_busy_001CF330, 0x001D226Cu, 0x001D2274u, 0x001D2298u},
                                       {kFirstVoice, fn::stream_voice_release_if_finished_001CF210, 0x001D22B8u, 0x001D22C0u, 0x001D22E4u, true}))
            co_return kNothing;
        g.cycles(3);
        const std::uint64_t goes_on = co_await g.invoke(fn::update_scene_camera_actors_and_effects_001B0DF0, 0x001D2308u, scene, g.read_float(step_at));
        g.cycles(2);
        if (goes_on == 0u) {
            co_await stop_active_sound(0x001D2328u);
            g.cycles(7);
            co_await g.invoke(method(text(), ventana_de_dialogo::tabla_virtual, kTextClose), 0x001D2344u, text());
            go_to(step() + 1u);
            g.cycles(3);
        }
        g.cycles(6);
        co_await animate(field(escena_cinematica_combate::luchador_principal), 0x001D2368u, Float{g.read32(dato::paso_tiempo_combate)});
        g.cycles(2);
        co_return kNothing;
    }
    Part close_text() {
        if (!co_await text_closed(0x001D2384u)) co_return kNothing;
        g.cycles(3);
        if (text() != 0u) {
            g.cycles(4);
            co_await g.invoke(method(text(), ventana_de_dialogo::tabla_virtual, kTextDelete), 0x001D23A8u, text(), 1);
        }
        g.write32(at(escena_cinematica_combate::ventana_texto_216), 0u);
        g.cycles(3);
        co_await g.invoke(fn::operator_delete_00100400, 0x001D23B4u, field(escena_cinematica_combate::bufer_liberado_al_salir));
        g.write32(at(escena_cinematica_combate::bufer_liberado_al_salir), 0u);
        g.cycles(4);
        co_await g.invoke(fn::scene_start_components_if_ready_001AFD70, 0x001D23C4u, scene, 0);

        // Baja el velo para tapar la carga.
        const std::uint32_t cover = veil();
        const auto cover_sprite = [&] { return g.read32(cover + kVeilSprite); };
        g.cycles(5);
        co_await g.invoke(fn::set_float_at_12_0015F010, 0x001D23D8u, cover_sprite() + kOpacity, g.read_float(reg(c, gp) - gp_::bba_devuelve_velo_opacidad));
        g.cycles(5);
        co_await g.invoke(method(cover_sprite(), kSpriteTable, kRefresh), 0x001D23ECu, cover_sprite());
        g.cycles(2);
        const std::uint32_t game = u32(co_await g.invoke(fn::get_game_001363C0, 0x001D23F4u));
        g.cycles(5);
        co_await g.invoke(method(veil(), kVeilTable, kVeilShow), 0x001D2408u, veil(), g.read32(game + 12u));
        g.cycles(3);
        go_to(kLoadReturn);
        co_return kNothing;
    }
    Part load_return() {
        if (!co_await parts_ready(0x001D241Cu)) co_return kNothing;
        co_await load({kReturnScene, escena_cinematica_combate::luchador_principal, escena_cinematica_combate::luchador_rival, reg(c, gp) - gp_::bba_devuelve_modo, 148u, 0x001D243Cu,
                       0x001D2470u, true});
        g.cycles(3);
        go_to(kWaitReturn);
        co_return kNothing;
    }
    Part wait_return() {
        const bool waits = has_voice(kFirstVoice) && co_await ask_voice({kFirstVoice, fn::stream_state_ready_001CF190, 0x001D2494u, 0x001D249Cu, 0x001D24C0u});
        g.cycles(waits ? 4 : 3);
        if (waits) co_return kNothing;
        g.cycles(5);
        co_await g.invoke(fn::sprite_fade_start_with_repeat_0015A210, 0x001D2500u, veil(), reg(c, gp) - gp_::bba_devuelve_velo_paso, reg(c, gp) - gp_::bba_devuelve_velo_veces, 0);
        g.cycles(4);
        co_await g.invoke(fn::start_scene_camera_cast_and_effects_001AFFD0, 0x001D2510u, scene, field(kPlace), field(escena_cinematica_combate::camara_escena));
        g.cycles(3);
        go_to(kPlayReturn);
        co_return kNothing;
    }

    // ---- 999: soltar los dibujos ----

    Part release() {
        g.cycles(3);
        if (veil() != 0u) {
            g.cycles(3);
            const std::uint64_t state = co_await g.invoke(fn::task_finish_state_after_2_frames_0013EE30, 0x001D253Cu, g.read32(g.read32(veil()) + kVeilTask));
            g.cycles(3);
            if (state == 1u) {
                g.cycles(5);
                co_await g.invoke(method(veil(), kVeilTable, kVeilHide), 0x001D255Cu, veil(), 0);
            }
            const std::uint32_t model = g.read32(veil());
            g.cycles(6);
            const std::uint64_t closed = co_await g.invoke(method(model, kVeilModelTable, kVeilClosed), 0x001D2574u, model);
            g.cycles(2);
            if (closed == 0u) co_return kNothing;
            g.cycles(3);
            if (veil() != 0u) {
                g.cycles(4);
                co_await g.invoke(method(veil(), kVeilTable, kVeilDelete), 0x001D2598u, veil(), 1);
            }
            g.write32(at(escena_cinematica_combate::sprite_fundido), 0u);
            g.cycles(1);
        }
        g.cycles(3);
        if (group() != 0u) {
            g.cycles(2);
            co_await g.invoke(fn::duel_sprites_release_001D6FB0, 0x001D25B0u, group());
        }
        go_to(step() + 1u);
        g.cycles(4);
        co_return kEnd;
    }

    // ---- El cuadro ----

    // Mueve la escena. Cuando la camara llego al final y la segunda voz se callo, la da por terminada.
    Part play() {
        const std::uint64_t dropped = co_await drop_first_voice({kFirstVoice, fn::stream_busy_001CF330, 0x001D25E0u, 0x001D25E8u, 0x001D260Cu},
                                                                {kFirstVoice, fn::stream_voice_release_if_finished_001CF210, 0x001D262Cu, 0x001D2634u, 0x001D2658u, true});
        if (dropped == 0u) co_return 0u;
        g.cycles(3);
        if (const std::uint32_t rival = field(escena_cinematica_combate::luchador_rival); rival != 0u) {
            g.cycles(4);
            if (g.read16(rival + luchador::id_personaje) == kVectorsCharacter) {
                g.cycles(2);
                co_await g.invoke(fn::cutscene_send_body_direction_001D1A90, 0x001D269Cu, scene);
            }
        }
        if (has_voice(kSecondVoice) && co_await ask_voice({kSecondVoice, fn::stream_state_ready_001CF190, 0x001D26B4u, 0x001D26BCu, 0x001D26E0u})) co_return 0u;
        g.cycles(3);
        const std::uint64_t goes_on = co_await g.invoke(fn::update_scene_camera_actors_and_effects_001B0DF0, 0x001D270Cu, scene, g.read_float(step_at));
        g.cycles(2);
        if (goes_on != 0u) co_return 0u;
        if (has_voice(kSecondVoice) && co_await ask_voice({kSecondVoice, fn::stream_busy_001CF330, 0x001D272Cu, 0x001D2734u, 0x001D2758u})) co_return 0u;
        go_to(kRelease);
        g.cycles(2);
        co_return 0u;
    }

    // El original pregunta por los pasos de a uno, en este orden, y cada pregunta cuesta 3 ciclos.
    static constexpr std::uint32_t kAskedInOrder[] = {kOver, kRelease, kPlayReturn, kWaitReturn, kLoadReturn, kCloseText, kPlayTurn, kLoadTurn,
                                                      kDuel, kOpenDuel, kVoice, kStartVoice, kAttack, kMissed, kAnswered, kWindow};
    Part run_step(std::uint32_t now) {
        for (const std::uint32_t asked : kAskedInOrder) {
            clean::leave_in_v1(c, asked);
            g.cycles(3);
            if (asked == now) break;
        }
        switch (now) {
        case kApproach: g.cycles(2); co_return co_await approach();
        case kAnswered:
        case kWindow: co_return co_await window();
        case kOpenDuel: co_return co_await open_duel();
        case kDuel: co_return co_await duel();
        case kAttack: co_return co_await attack();
        case kMissed: co_return co_await missed();
        case kStartVoice: co_return co_await start_voice();
        case kVoice: co_return co_await voice_scene();
        case kLoadTurn: co_return co_await load_turn();
        case kPlayTurn: co_return co_await play_turn();
        case kCloseText: co_return co_await close_text();
        case kLoadReturn: co_return co_await load_return();
        case kWaitReturn: co_return co_await wait_return();
        case kPlayReturn: g.cycles(2); co_return kPlay;
        case kRelease: co_return co_await release();
        case kOver: g.cycles(1); co_return kEnd;
        default: g.cycles(4); co_return kEnd;  // un paso que no existe
        }
    }
    // Un cuadro entero. Devuelve 1 mientras la escena sigue.
    Part frame() {
        g.cycles(14);
        if (g.read8(at(kStopped)) != 0u) {
            g.cycles(13);
            co_return 0u;
        }
        c.r[a1].d[0] = 1u;  // sobra del original: llega hasta la primera llamada
        g.cycles(3);
        const std::uint64_t after = co_await run_step(step());
        g.cycles(2);
        if (after == kPlay) co_await play();
        g.cycles(13);
        co_return after != kEnd;
    }
};

// combat_update_cutscene_step_machine_001D1BB0(a0 = escena_cinematica_combate, a1 = donde esta el paso de tiempo): un cuadro de la escena de un Big Bang Attack, segun
// escena_cinematica_combate::paso. Devuelve 1 mientras sigue y 0 cuando termino. La llama combat_update_cutscene_and_play_events_0027F5B0.
// MOD-HOOK: cuando se puede contestar un Big Bang Attack: BigBangScene::kWindowTime (12 cuadros desde que lo marca el archivo de la escena) y kEarliest (desde cuando apretar lo pierde).
// MOD-HOOK: quien contesta y con que: ask_rival, el metodo 204 del control (circulo; la maquina lo sortea). Para que nadie conteste, no llamarla; para que siempre haya duelo, go_to(next).
// MOD-HOOK: que pasa segun quien gane el duelo: `rival_won`, en duel. kAttack sigue el ataque; kLoadTurn hace que el rival lo devuelva, con las escenas kTurnScene (se da vuelta) y kReturnScene (el ataque).
// MOD-HOOK: que boton saltea una escena con voz: kSkipButtons. Los sonidos del aviso: dato::bba_aviso_sonido_antes y bba_aviso_sonido_a_tiempo.
// MOD-HOOK: el final de la escena: en play, cuando pasa a kRelease. Los velos: dato::bba_sigue_velo_paso, bba_devuelve_velo_paso y bba_devuelve_velo_opacidad.
Task combat_update_cutscene_step_machine_001D1BB0(Guest &g) {
    BigBangScene scene{g, g.arg(0), g.arg(1)};
    const Part frame = scene.frame();
    while (!frame.await_ready()) {
        co_await std::suspend_always{};  // una llamada quedo esperando adentro: cuando el juego reanude esta Task, sigue ese pedazo
        scene.waiting.resume();
    }
    co_return frame.await_resume();
}

// ---- Cargar una escena ----

// Los tipos que combat_load_scene_coroutine_001D4490 trata distinto. Los demas solo cargan los archivos.
namespace tipo_escena {
constexpr std::uint32_t ataque_0 = 0u, ataque_1 = 1u, ataque_2 = 2u;  // con la voz del que ataca y el texto 101
constexpr std::uint32_t contesta = 7u;                                // el rival se da vuelta: voz 28 o 30 y texto 100
constexpr std::uint32_t sin_forcejeo = 9u;                            // los agarres
constexpr std::uint32_t entrada = 10u;                                // una frase al azar entre tres, con voz y texto 100
}  // namespace tipo_escena

// La carga, en pedazos (ver Part). `main` es el luchador principal, el que ataca, y `rival`, el otro.
// Cada lado tiene una fila de 28 bytes en escena_cinematica_combate::tabla_escenas: el paquete de archivos (+0), si hay datos (+4), donde quedo lo descomprimido (+20) y el personaje (+24).
struct SceneLoader {
    static constexpr std::uint32_t kRowBytes = 28u, kRowHasData = 4u, kRowUnpacked = 20u, kRowCharacter = 24u;
    static constexpr std::uint32_t kPackageDefault = 28u, kPackageMain = 36u, kPackageVictim = 72u;  // del paquete: donde dice el tipo por defecto, y las listas de cada papel
    static constexpr std::uint32_t kFileSize = 8u;                                                    // de un archivo comprimido: cuanto ocupa suelto
    static constexpr std::uint32_t kRequest = 176u, kRequestTable = 192u, kModeAt = 172u;             // en la pila del juego: el pedido de archivo, su tabla virtual y el puntero al modo
    static constexpr std::uint32_t kUseSideZero = 335u, kDuration = 180u, kCounts = 260u;             // de la escena: usar el lado 0, float, y cuantas veces salio cada tipo (tres por lado)
    static constexpr std::uint32_t kLoadMethod = 44u, kCastBytes = 72u;
    static constexpr std::uint32_t kEntryBytes = 24u, kEntryCharacter = 12u, kSpritesSide = 104u, kEntryFlags = 14u, kEntryDuration = 20u;
    static constexpr std::uint32_t kPhrases = 3u, kNotForced = 0xFFFFFFFFu, kVariant = 1084u;  // kVariant: del luchador, un traje o una version del personaje
    static constexpr std::uint32_t kVoicesByCharacter = dato::archivos_escena_por_personaje;   // un puntero por personaje a sus voces: +12 las de los tipos 0 a 2, +24 las de la entrada
    static constexpr std::uint32_t kVoiceAttack = 12u, kVoiceEntrance = 24u;
    static constexpr std::uint32_t kVoiceFolder = 0x00469A00u;                                 // lo recibe file_id_variant_00154200
    static constexpr std::uint32_t kMainNameA = 31876u, kMainNameB = 31872u, kRivalNameA = 31868u, kRivalNameB = 31864u;  // gp-N: lo reciben los movimientos
    static constexpr std::uint32_t kFixedDuration = 31860u;                                                               // gp-N: float
    static constexpr std::uint32_t kTextEntrance = 100u, kTextAttack = 101u;
    static constexpr Float kTwo{f32(2.0f)};

    Guest &g;
    std::uint64_t scene, side_at, kind, main, rival;
    std::coroutine_handle<> waiting{};  // ver Part
    Cpu &c = *g.c;
    std::uint32_t row_offset = 0u, other_side = 0u;  // la fila del que ataca, y el lado del otro

    std::uint32_t at(std::uint32_t field) const { return u32(scene) + field; }
    std::uint32_t field(std::uint32_t which) const { return g.read32(at(which)); }
    std::uint32_t scratch(std::uint32_t offset) const { return c.r[sp].w[0] + offset; }  // en la pila del juego
    std::uint32_t global(std::uint32_t below) const { return reg(c, gp) - below; }
    std::uint32_t rows() const { return field(escena_cinematica_combate::tabla_escenas); }
    std::uint32_t cast() const { return field(escena_cinematica_combate::reparto_escena); }
    std::uint32_t side() const { return g.read32(side_at); }
    std::uint32_t row_of(std::uint32_t which) const { return rows() + kRowBytes * which; }
    std::uint64_t file_kind() const { return kind & 0xFFFFu; }
    std::uint32_t mode() const { return g.read32(g.read32(scratch(kModeAt))); }
    std::uint32_t character(std::uint64_t fighter) const { return g.read16(fighter + luchador::id_personaje); }
    static bool is_special(std::uint32_t character) { return character >= 29u && character < 38u; }
    void go_to(std::uint32_t step) { g.write32(at(escena_cinematica_combate::paso), step); }

    // ---- Archivos ----

    Guest::Call find(std::uint32_t package, std::uint64_t id, std::uint32_t occurrence, std::uint32_t back) {
        return g.invoke(fn::find_file_entry_by_id_occurrence_00153E90, back, package, id, occurrence);
    }
    // Empieza con "CMPS"? Compara de a una letra y al fallar puede cortar en `label`.
    Part is_packed(std::uint64_t file, std::uint32_t label) {
        for (std::uint32_t i = 0u; i < 4u; ++i) {
            const bool same = g.read8(file + i) == static_cast<std::uint32_t>("CMPS"[i]);
            g.cycles(4);
            if (!same) {
                g.cycles(2);
                co_await g.loop(label);
                g.cycles(2);
                co_return 0u;
            }
        }
        g.cycles(3);
        co_return 1u;
    }
    // Descomprime un archivo de la fila `row` y devuelve donde quedo.
    struct Unpacking {
        std::uint32_t back_alloc, back_unpack, label;
    };
    Part unpack(std::uint64_t file, std::uint32_t row, Unpacking how) {
        g.cycles(2);
        g.write32(row + kRowUnpacked, u32(co_await g.invoke(fn::memory_alloc_from_global_heap_00100270, how.back_alloc, g.read32(file + kFileSize))));
        g.cycles(4);
        co_await g.invoke(fn::decompress_then_10f6e0_001892C0, how.back_unpack, file, g.read32(row + kRowUnpacked));
        g.cycles(2);
        const std::uint64_t unpacked = word(g.read32(row + kRowUnpacked));
        co_await g.loop(how.label);
        co_return unpacked;
    }

    // El archivo de la escena: lo descomprime, le arma un pedido en la pila y crea el reparto.
    Part open_scene() {
        g.cycles(8);
        const bool exists = co_await find(g.read32(rows() + row_offset), file_kind(), 0u, 0x001D4548u) != 0u;
        g.cycles(2);
        if (!exists) {
            kind = g.read16(g.read32(g.read32(rows() + row_offset) + kPackageDefault));
            g.cycles(6);
            co_await g.loop(0x001D4550u);
        }
        g.cycles(6);
        const std::uint64_t file = co_await find(g.read32(rows() + row_offset), file_kind(), 0u, 0x001D4568u);
        g.cycles(3);
        g.write32(at(escena_cinematica_combate::archivo_descomprimido), u32(co_await g.invoke(fn::memory_alloc_from_global_heap_00100270, 0x001D4574u, g.read32(file + kFileSize))));
        g.cycles(4);
        co_await g.invoke(fn::decompress_then_10f6e0_001892C0, 0x001D4584u, file, field(escena_cinematica_combate::archivo_descomprimido));
        const std::uint32_t unpacked = field(escena_cinematica_combate::archivo_descomprimido);
        g.cycles(4);
        co_await g.invoke(fn::file_request_construct_00154D40, 0x001D4594u, scratch(kRequest));
        g.write32(scratch(kRequestTable), dato::tv_peticion_archivo);
        g.cycles(7);
        co_await g.invoke(fn::request_bind_header_00153FE0, 0x001D45B0u, scratch(kRequest), unpacked);

        g.cycles(2);
        const std::uint64_t new_cast = co_await g.invoke(fn::operator_new_00100590, 0x001D45B8u, kCastBytes);
        g.cycles(2);
        if (new_cast != 0u) {
            g.cycles(2);
            co_await g.invoke(fn::construct_vtable_at_68_clear_word_0_001B8B50, 0x001D45C8u, new_cast);
        }
        g.write32(at(escena_cinematica_combate::reparto_escena), u32(new_cast));
        g.cycles(3);
        co_await g.invoke(fn::clear_two_groups_of_six_flags_and_words_001B8AF0, 0x001D45D4u, cast());
        g.cycles(4);
        g.write32(at(escena_cinematica_combate::entrada_archivo_escena), u32(co_await find(scratch(kRequest), 1u, 0u, 0x001D45E4u)));
        co_return 0u;
    }

    // Que version de la escena le toca a la victima: 2 para el personaje 37, 1 para el 35 y el 36, 0 para los demas.
    Part victim_version() {
        const std::uint32_t who = character(rival);
        const bool special = is_special(who);
        g.cycles(special ? 14 : who < 29u ? 7 : 10);
        co_await g.loop(special ? 0x001D460Cu : 0x001D4628u);
        if (!special) {
            g.cycles(1);
            co_return 0u;
        }
        g.cycles(2);
        if (who == 37u) {
            g.cycles(2);
            co_await g.loop(0x001D462Cu);
            co_return 2u;
        }
        const bool pair = who >= 35u;
        g.cycles(pair ? 5 : 4);
        co_return pair ? 1u : 0u;
    }
    // Los movimientos de la victima, o 0 si en esta escena no aparece.
    Part open_victim() {
        const std::uint32_t version = u32(co_await victim_version());
        const std::uint32_t row = row_of(other_side);
        g.cycles(11);
        const std::uint64_t file = co_await find(g.read32(row) + kPackageVictim, file_kind(), version, 0x001D4658u);
        g.cycles(3);
        if (file == 0u) {
            g.cycles(2);
            co_await g.loop(0x001D46C8u);
            co_return 0u;
        }
        if (co_await is_packed(file, 0x001D46A8u)) co_return co_await unpack(file, row, {0x001D4C7Cu, 0x001D4C8Cu, 0x001D46C8u});
        g.cycles(5);
        const std::uint64_t plain = co_await find(g.read32(row) + kPackageVictim, file_kind(), 0u, 0x001D46C4u);  // aca el original no pide la version
        g.cycles(1);
        co_return plain;
    }
    Part open_main() {
        const std::uint32_t row = row_of(side());
        g.cycles(11);
        co_await find(g.read32(row) + kPackageMain, file_kind(), 0u, 0x001D475Cu);  // la primera respuesta no se usa
        g.cycles(5);
        const std::uint64_t file = co_await find(g.read32(row) + kPackageMain, file_kind(), 0u, 0x001D4770u);
        g.cycles(1);
        if (co_await is_packed(file, 0x001D47B8u)) co_return co_await unpack(file, row, {0x001D4CB0u, 0x001D4CC0u, 0x001D47D4u});
        g.cycles(5);
        co_return co_await find(g.read32(row) + kPackageMain, file_kind(), 0u, 0x001D47D4u);
    }

    // ---- El reparto ----

    std::uint64_t model(std::uint64_t fighter) {
        g.cycles(fighter == 0u ? 2 : 3);
        return fighter == 0u ? 0u : word(u32(fighter) + luchador::modelo);
    }
    Part add_to_cast(std::uint64_t fighter, std::uint32_t back_reset, std::uint32_t back_insert) {
        const std::uint64_t reset = model(fighter);
        g.cycles(2);
        co_await g.invoke(fn::object_reset_mats_and_walk_001B3C60, back_reset, scene, reset);
        const std::uint64_t inserted = model(fighter);
        g.cycles(3);
        co_await g.invoke(fn::object_insert_in_first_free_slot_001B7670, back_insert, cast(), inserted, 0);
        co_return 0u;
    }
    void forget_motion(std::uint64_t fighter) { g.write16(fighter + luchador::id_movimiento_actual, 0xFFFFu); }

    Part build_cast() {
        const std::uint64_t victim_motions = co_await open_victim();
        g.cycles(5);
        co_await g.invoke(fn::create_array_001B7210, 0x001D46DCu, cast(), victim_motions == 0u ? 1 : 2);
        g.write32(at(escena_cinematica_combate::copia_reparto_escena), cast());
        const std::uint32_t load = g.read32(field(escena_cinematica_combate::tabla_virtual) + kLoadMethod);
        g.cycles(7);
        co_await g.invoke(load, 0x001D46F8u, scene, field(escena_cinematica_combate::archivo_descomprimido));
        co_await add_to_cast(main, 0x001D470Cu, 0x001D4724u);
        g.cycles(3);
        if (kind != tipo_escena::entrada) {
            forget_motion(main);
            g.cycles(3);
            co_await g.loop(0x001D4730u);
        }
        const std::uint64_t main_motions = co_await open_main();
        g.cycles(7);
        co_await g.invoke(fn::scene_create_character_motion_data_001B6F00, 0x001D47F0u, cast(), global(kMainNameA), global(kMainNameB), main_motions, scratch(kRequest), 0);
        g.cycles(2);
        if (victim_motions != 0u) {
            forget_motion(rival);
            g.cycles(2);
            co_await add_to_cast(rival, 0x001D4814u, 0x001D482Cu);
            g.cycles(7);
            co_await g.invoke(fn::scene_create_character_motion_data_001B6F00, 0x001D4848u, cast(), global(kRivalNameA), global(kRivalNameB), victim_motions, scratch(kRequest), 60);
        }
        co_return 0u;
    }

    // Cuanto dura: el doble de lo que dice el archivo en el modo 2, o un valor fijo en los demas.
    Part set_duration() {
        const bool from_file = mode() == 2u;
        go_to(BigBangScene::kAttack);
        g.cycles(6);
        if (!from_file) {
            g.write_float(at(kDuration), g.read_float(global(kFixedDuration)));
            g.cycles(3);
            co_await g.loop(0x001D4884u);
            co_return 0u;
        }
        const std::uint32_t entry = field(escena_cinematica_combate::entrada_archivo_escena);
        g.cycles(3);
        if (entry != 0u) {
            g.write_float(at(kDuration), g.mul(kTwo, g.read_float(entry + kEntryDuration)));  // el 2 va primero: el producto del procesador no es conmutativo
            g.cycles(6);
        }
        co_return 0u;
    }

    // ---- Voz y texto ----

    // Las voces del personaje de la fila que ataca; los especiales (29 a 37) usan todos las de un mismo personaje.
    std::uint32_t voices() {
        const std::uint32_t row = rows() + row_offset, who = g.read16(row + kRowCharacter);
        const std::uint32_t known = is_special(who) ? global(gp_::entrada_personaje_nula_defecto) : row + kRowCharacter;
        g.cycles(is_special(who) ? 22 : who < 29u ? 17 : 20);
        return g.read32(kVoicesByCharacter + 4u * g.read16(known));
    }
    Guest::Call voice_file(std::uint32_t voice_at, std::uint32_t back) {
        const std::uint32_t voice = g.read32(voice_at);
        return g.invoke(fn::file_id_variant_00154200, back, voice, kVoiceFolder, g.read16(global(gp_::idioma_voces)));
    }
    // El reproductor de flujos (el original pide el juego dos veces).
    Part stream_player(std::uint32_t back_first, std::uint32_t back_second) {
        g.cycles(2);
        co_await g.invoke(fn::get_game_001363C0, back_first);
        g.cycles(2);
        const std::uint32_t game = u32(co_await g.invoke(fn::get_game_001363C0, back_second));
        co_return g.read32(game + juego::reproductor_flujos);
    }
    Part show_text(std::uint32_t text, std::uint32_t back_find, std::uint32_t back_show, std::uint64_t version) {
        g.cycles(11);
        const std::uint64_t file = co_await find(g.read32(row_of(side())) + kPackageMain, text, 0u, back_find);
        g.cycles(4);
        co_await g.invoke(fn::cutscene_open_text_001D04D0, back_show, scene, file, version);
        co_return 0u;
    }

    // 0, 1 y 2. En el modo 1, si el archivo lo permite, abre la ventana para contestar: la escena empieza en el paso 0 y no en el 100.
    Part begin_attack(std::uint32_t voice_table) {
        const std::uint32_t count = at(kCounts) + 6u * side() + 2u * u32(kind);
        g.write16(count, g.read16(count) + 1u);
        g.write16(at(escena_cinematica_combate::ultimo_tipo_escena), u32(kind));
        g.cycles(18);
        const std::uint64_t voice = co_await voice_file(voice_table + kVoiceAttack + 4u * u32(kind), 0x001D4A0Cu);
        const bool may_answer = mode() == 1u;
        g.cycles(6);
        if (may_answer) {
            g.cycles(4);
            const std::uint32_t group = clean::character_group(c, character(rival));
            if (group == 0u) co_await g.loop(0x001D4A4Cu);
            g.cycles(3);
            if (group == 0u) {
                const bool allowed = (g.read16(field(escena_cinematica_combate::entrada_archivo_escena) + kEntryFlags) & 1u) != 0u;
                g.cycles(5);
                if (allowed) {
                    g.write8(at(escena_cinematica_combate::forcejeo_en_curso), 0u);
                    g.write32(field(escena_cinematica_combate::conjunto_sprites_escena) + kSpritesSide, side());
                    g.cycles(6);
                    co_await g.invoke(fn::scene_build_sprites_and_fades_001D7190, 0x001D4A84u, field(escena_cinematica_combate::conjunto_sprites_escena));
                    go_to(paso_cinematica::inicio);
                    g.write32(at(escena_cinematica_combate::paso_intro_camara), 0u);
                    g.cycles(2);
                }
            }
        }
        std::uint32_t player = u32(co_await stream_player(0x001D4A94u, 0x001D4A9Cu));
        g.cycles(3);
        g.write32(at(escena_cinematica_combate::flujo_sonido_primero), u32(co_await g.invoke(fn::stream_player_play_file_001CEAA0, 0x001D4AA8u, player, voice)));
        player = u32(co_await stream_player(0x001D4AB0u, 0x001D4AB8u));
        g.cycles(3);
        co_await g.invoke(fn::voice_apply_level_001CE9B0, 0x001D4AC4u, player, field(escena_cinematica_combate::flujo_sonido_primero));

        const auto entries = [&] { return g.read16(at(escena_cinematica_combate::cantidad_entradas)); };
        const bool any = entries() != 0u;
        g.cycles(any ? 5 : 4);
        for (std::uint32_t i = 0u; any;) {
            set_entry_character(i, 5);
            ++i;
            const bool again = i < entries();
            g.cycles(5);
            if (!again) {
                g.cycles(1);
                break;
            }
            co_await g.loop(0x001D4AD8u);
        }
        co_await show_text(kTextAttack, 0x001D4B34u, 0x001D4B44u, kind);
        g.cycles(2);
        co_return 0u;
    }
    // La entrada `index` de la escena es para el personaje que ataca, si existe.
    void set_entry_character(std::uint32_t index, int cycles) {
        const std::uint32_t entry = g.read32(field(escena_cinematica_combate::arreglo_entradas) + kEntryBytes * index);
        g.cycles(cycles);
        if (entry != 0u) {
            g.write16(entry + kEntryCharacter, character(main));
            g.cycles(1);
        }
    }

    // 7: el que contesta habla distinto si el otro lado ya uso dos veces el ataque que le devuelve.
    Part begin_answer() {
        const std::uint32_t last = g.read16(at(escena_cinematica_combate::ultimo_tipo_escena));
        const bool first_times = g.read16(at(kCounts) + 6u * (side() ^ 1u) + 2u * last) < 2u;
        g.cycles(16);
        co_await g.invoke(fn::fighter_play_voice_002A7080, first_times ? 0x001D4960u : 0x001D4974u, main, first_times ? 28 : 30);
        g.cycles(first_times ? 2 : 1);
        co_await show_text(kTextEntrance, 0x001D49A4u, 0x001D49B4u, first_times ? 0u : 1u);
        g.cycles(2);
        co_return 0u;
    }

    // 10: que frase dice. Queda en escena_cinematica_combate::indice_entrada.
    Part choose_phrase() {
        const std::uint32_t chosen = at(escena_cinematica_combate::indice_entrada);
        // Se sortea siempre, tambien con una frase forzada: saltearlo cambiaria todos los numeros al azar que siguen.
        g.cycles(2);
        const std::uint32_t random = u32(co_await g.invoke(fn::random_next_mt19937_001AF5B0, 0x001D4B54u));
        mmi::divu(c, 0, random, kPhrases);  // sin signo; el resto queda en hi
        g.write16(chosen, c.hi.w[0]);
        const std::uint32_t forced = field(escena_cinematica_combate::indice_entrada_forzado);
        g.cycles(8);
        if (forced != kNotForced) {
            g.write16(chosen, forced);
            g.cycles(2);
            co_await g.loop(0x001D4B74u);
        }
        // Estos dos solo tienen dos frases. La tercera pasa a ser la primera, que sale el doble.
        const std::uint32_t who = character(main);
        g.cycles(who == 25u ? 4 : 7);
        if (who == 25u || who == 28u) {
            g.write16(chosen, g.read16(chosen) & 1u);
            g.cycles(4);
            co_await g.loop(0x001D4B90u);
        }
        const bool has_versions = character(main) == 19u;
        g.cycles(4);
        if (has_versions) {
            const bool own_phrase = g.read32(main + kVariant) == 3u;
            g.cycles(4);
            if (own_phrase) {
                g.write16(chosen, 3u);
                g.cycles(1);
            }
        }
        co_return 0u;
    }
    std::uint32_t phrase() const { return g.read16(at(escena_cinematica_combate::indice_entrada)); }
    Part begin_entrance(std::uint32_t voice_table) {
        co_await choose_phrase();
        g.cycles(8);
        const std::uint64_t voice = co_await voice_file(voice_table + kVoiceEntrance + 4u * phrase(), 0x001D4BD4u);
        g.cycles(3);
        if (voice != 0u) {
            std::uint32_t player = u32(co_await stream_player(0x001D4CFCu, 0x001D4D04u));
            g.cycles(3);
            g.write32(at(escena_cinematica_combate::flujo_sonido_segundo), u32(co_await g.invoke(fn::stream_player_play_file_001CEAA0, 0x001D4D10u, player, voice)));
            const bool has_entries = field(escena_cinematica_combate::arreglo_entradas) != 0u;
            g.cycles(4);
            if (has_entries) {
                set_entry_character(phrase(), 8);
                go_to(BigBangScene::kStartVoice);
                g.cycles(3);
            } else {
                // Sin animacion que la acompanie, la voz arranca apagada y sube.
                const std::uint32_t stream = field(escena_cinematica_combate::flujo_sonido_segundo);
                player = u32(co_await stream_player(0x001D4D58u, 0x001D4D60u));
                g.cycles(2);
                if (i32(stream) >= 0) {
                    g.cycles(5);
                    co_await g.invoke(fn::stream_player_set_volume_001CE8B0, 0x001D4D88u, player, stream, clean::kOne);
                    g.cycles(8);
                    co_await g.invoke(fn::stream_fade_001CF5B0, 0x001D4DA8u, g.read32(player + BigBangScene::kStreams) + BigBangScene::kStreamBytes * stream, 0, clean::kZero);
                    g.cycles(2);
                    co_await g.loop(0x001D4D6Cu);
                } else {
                    g.cycles(1);
                }
                go_to(BigBangScene::kVoice);
                g.cycles(2);
            }
            co_await g.loop(0x001D4BE0u);
        }
        g.cycles(11);
        const std::uint64_t file = co_await find(g.read32(row_of(side())) + kPackageMain, kTextEntrance, 0u, 0x001D4C0Cu);
        g.cycles(5);
        co_await g.invoke(fn::cutscene_open_text_001D04D0, 0x001D4C20u, scene, file, phrase() + 2u);
        co_return 0u;
    }

    // Lo propio de cada tipo. El original pregunta en este orden: 10, 2, 1, 0, 9 y 7.
    Part begin() {
        const std::uint32_t voice_table = voices();
        if (kind == tipo_escena::entrada) {
            co_await begin_entrance(voice_table);
        } else if (kind == tipo_escena::ataque_2 || kind == tipo_escena::ataque_1 || kind == tipo_escena::ataque_0) {
            g.cycles(kind == tipo_escena::ataque_2 ? 3 : kind == tipo_escena::ataque_1 ? 6 : 8);
            co_await begin_attack(voice_table);
        } else if (kind == tipo_escena::sin_forcejeo) {
            g.write8(at(escena_cinematica_combate::forcejeo_en_curso), 0u);
            g.cycles(13);
        } else if (kind == tipo_escena::contesta) {
            g.cycles(14);
            co_await begin_answer();
        } else {
            g.cycles(15);  // con el que sigue, los 16 del original
        }
        g.write8(at(escena_cinematica_combate::cancelada), 0u);
        g.cycles(1);
        co_return 0u;
    }

    Part load() {
        const std::uint32_t mode_at = u32(g.arg(5));
        for (const std::uint32_t stream : {escena_cinematica_combate::flujo_sonido_segundo, escena_cinematica_combate::flujo_sonido_primero}) g.write32(at(stream), BigBangScene::kNoVoice);
        std::uint32_t first = side();
        const bool side_zero = g.read8(at(kUseSideZero)) != 0u;
        g.write32(scratch(kModeAt), mode_at);
        other_side = first ^ 1u;  // el otro lado sale del pedido, no del que se termina usando
        g.cycles(side_zero ? 25 : 24);
        if (side_zero) first = 0u;
        for (const std::uint32_t object : {escena_cinematica_combate::objeto_externo_primero, escena_cinematica_combate::objeto_externo_segundo}) g.write32(at(object), 0u);
        row_offset = kRowBytes * first;
        const bool has_data = g.read32(rows() + row_offset + kRowHasData) != 0u;
        g.cycles(10);
        if (!has_data) {
            clean::leave_in_v1(c, BigBangScene::kOver);
            go_to(BigBangScene::kOver);
            g.cycles(15);
            co_return 0u;
        }
        g.write32(at(escena_cinematica_combate::luchador_principal), u32(main));
        g.write32(at(escena_cinematica_combate::luchador_rival), u32(rival));
        co_await open_scene();
        co_await build_cast();
        co_await set_duration();
        co_await begin();

        // Suelta el pedido de archivo.
        g.write32(scratch(kRequestTable), dato::tv_peticion_archivo);
        g.cycles(7);
        co_await g.invoke(fn::clear_fields_then_154ca0_00154110, 0x001D4DC4u, scratch(kRequest));
        g.cycles(3);
        co_await g.invoke(fn::file_request_destruct_00154CD0, 0x001D4DD0u, scratch(kRequest), 0);
        g.cycles(2);
        co_await g.loop(0x001D4C2Cu);
        g.cycles(13);
        co_return 0u;
    }
};

// combat_load_scene_coroutine_001D4490(a0 = escena_cinematica_combate, a1 = donde esta el lado, a2 = tipo de escena, a3 = el que ataca, t0 = el rival, t1 = donde esta el modo): carga los
// archivos de una escena de combate, arma el reparto con los dos luchadores y deja elegido el paso donde empieza: 0, 100, 110 o 111; 1000 si no hay escena.
// MOD-HOOK: que frase dice un personaje al entrar: choose_phrase, o escena_cinematica_combate::indice_entrada_forzado. No saltear el sorteo.
// MOD-HOOK: cuando se puede contestar un Big Bang Attack: `may_answer` y `allowed`, en begin_attack. Cuanto dura la escena: set_duration.
// MOD-HOOK: las voces de un personaje: voices, la tabla kVoicesByCharacter.
Task combat_load_scene_coroutine_001D4490(Guest &g) {
    SceneLoader scene{g, g.arg(0), g.arg(1), g.arg(2), g.arg(3), g.arg(4)};
    const Part load = scene.load();
    while (!load.await_ready()) {
        co_await std::suspend_always{};  // una llamada quedo esperando adentro: cuando el juego reanude esta Task, sigue ese pedazo
        scene.waiting.resume();
    }
    co_return scene.c.r[v0].d[0];
}

// ---- Armar el combate ----

// Todo lo que cuelga del combate, en pedazos (ver Part). `object` es el combate ya construido por combat_construct_00283420; `a`, `b` y `c3` van tal cual al HUD.
struct BattleBuilder {
    // Del combate, sin nombre en datos.inc.
    static constexpr std::uint32_t kViewA = 116u, kViewB = 120u, kVeil = 128u, kBackVeil = 132u, kSoundReach = 140u, kTexturePair = 1152u, kRaceEffects = 1988u;
    static constexpr std::uint32_t kTeamBytes = 132u, kTeams = 2u, kNoStream = 0xFFFFFFFFu;
    // Cuanto ocupa cada cosa que pide.
    static constexpr std::uint32_t kVeilBytes = 1168u, kBackVeilBytes = 832u, kSoundBankBytes = 144u, kTexturePairBytes = 16u;
    static constexpr std::uint32_t kHudBytes = 100u, kEffectsBytes = 544u, kScriptBytes = 64u, kRivalDirectorBytes = 864u;
    static constexpr std::uint32_t kTextureSide = 256u, kStageTargetSide = 128u, kStageTargets = 2u;
    static constexpr std::uint32_t kAnyCharacter = 255u;                       // para el HUD de la carrera, en lugar del tercer dato
    static constexpr std::uint32_t kSoundBankKind = 5u, kSoundBankId = 8211u;  // los reciben el metodo +12 del banco y stream_object_setup_001CCB90
    // Metodos de tablas virtuales. No se miro cual es cada uno: el del dibujo no recibe nada mas; el del banco, kSoundBankKind; el del reloj general, el reloj del combate.
    static constexpr std::uint32_t kSpriteMethod = 36u, kBankMethod = 12u, kClockTable = 12u, kClockAttachMethod = 12u;
    // Datos del disco: hasta que distancia se oyen los sonidos del banco comun, en una pelea comun y en la carrera; y que archivo de flujo (parece la musica) le toca a
    // cada escenario, una palabra por escenario.
    static constexpr std::uint32_t kReachFight = dato::sonidos_alcance_pelea, kReachRace = dato::sonidos_alcance_carrera, kMusicByStage = dato::archivo_flujo_por_escenario;
    static constexpr std::uint32_t kBankTable2 = dato::tv_tarea_banco_sonido_tablas_miembro_4, kBankTable3 = dato::tv_tarea_banco_sonido_tablas_miembro_2;  // las otras tablas virtuales del banco
    static constexpr std::uint32_t kBankTable4 = dato::tv_tarea_banco_sonido_tablas_miembro_3;

    // Un modelo armado a mano dentro de un objeto mas grande: su nodo raiz (en `part`), el modelo y el cuerpo, uno detras del otro. `pointers`: donde guarda el objeto las direcciones del
    // modelo y del cuerpo.
    struct ModelInside {
        std::uint32_t part, pointers, model_table, node_table, body_table;
        int cycles;
        std::uint32_t back_node, back_model, back_body;
        static constexpr std::uint32_t kModel = 28u, kBody = kModel + 288u, kRoot = 256u;
        static constexpr std::uint32_t kModelTable = 276u, kNodeTable = 16u, kBodyTable = 144u, kBodyShift = 416u;  // despues de cada tabla, cuanto hay de la parte al objeto que la contiene
    };
    static constexpr ModelInside kVeilModel{420u, 4u, dato::tv_velo_modelo, dato::tv_velo_nodo, dato::tv_velo_cuerpo, 2, 0x002822E0u, 0x002822ECu, 0x002822F8u};
    static constexpr ModelInside kBackVeilModel{objeto_escena_con_modelo::subobjeto_desmontable, 0u, dato::tv_objeto_escena_modelo, dato::tv_objeto_escena_nodo, dato::tv_objeto_escena_cuerpo,
                                                8, 0x002823B0u, 0x002823BCu, 0x002823C8u};

    Guest &g;
    std::uint64_t object, first, second, third, stage, script;
    std::coroutine_handle<> waiting{};  // ver Part
    Cpu &c = *g.c;
    Float depth{};  // la profundidad del velo de adelante

    std::uint32_t at(std::uint32_t field) const { return u32(object) + field; }
    std::uint32_t field(std::uint32_t which) const { return g.read32(at(which)); }
    std::uint32_t stage_index() const { return u32(stage) & 0xFFFFu; }
    bool is_fight() const { return g.read8(at(combate::sin_entrada)) != 0u; }  // pelea comun (1) o carrera entre casas (0)
    std::uint32_t method_of(std::uint32_t thing, std::uint32_t table, std::uint32_t method) const { return g.read32(g.read32(thing + table) + method); }

    // Pide memoria y, si hay, llama al constructor. Devuelve la direccion, o 0.
    Part create(std::uint32_t bytes, std::uint32_t back_new, std::uint32_t constructor, std::uint32_t back_construct) {
        g.cycles(2);
        const std::uint64_t made = co_await g.invoke(fn::operator_new_00100590, back_new, bytes);
        g.cycles(2);
        if (made != 0u) {
            g.cycles(2);
            co_await g.invoke(constructor, back_construct, made);
        }
        co_return made;
    }

    // ---- Camaras y escenario ----

    Part set_cameras() {
        g.cycles(19);
        const std::uint64_t pads = co_await g.invoke(fn::get_pads_00135C90, 0x00281F1Cu);
        g.cycles(4);
        co_await g.invoke(fn::combat_set_entry_byte_64_0013AC40, 0x00281F2Cu, pads, 1, -1);
        g.write8(at(combate::sin_entrada), g.read8(dato::es_pelea_comun_por_escenario + stage_index()) != 0u ? 1u : 0u);
        const bool has_cameras = field(combate::camara) != 0u;
        g.cycles(10);
        if (!has_cameras) {
            g.cycles(3);
            co_await g.invoke(fn::combat_create_cameras_00282760, 0x002822A8u, object, stage);
            g.cycles(2);
            co_await g.loop(0x00281F58u);
        } else {
            g.cycles(1);
        }
        const std::uint32_t view = field(combate::camara_vista);
        g.cycles(2);
        if (view != 0u) {
            g.cycles(3);
            co_await g.invoke(fn::camera_set_half_fov_0015E490, 0x00281F6Cu, view, g.read_float(dato::semiangulo_camara_combate));
        }
        const std::uint32_t camera = field(combate::camara);
        g.cycles(3);
        if (camera != 0u) {
            g.cycles(3);
            co_await g.invoke(fn::camera_set_half_fov_0015E490, 0x00281F84u, camera, g.read_float(dato::semiangulo_camara_combate));
        }
        co_return 0u;
    }
    Part load_stage() {
        const bool fight = is_fight();
        g.cycles(3);
        if (fight) {
            g.cycles(5);
            co_await g.invoke(fn::stage_render_targets_construct_set_fov_00330C20, 0x00281FA4u, field(combate::escenario), kStageTargets, kStageTargetSide, kStageTargetSide);
        }
        g.cycles(4);
        co_await g.invoke(fn::load_and_attach_all_grid_cells_002AE850, 0x00281FB4u, field(combate::escenario), field(kViewA), field(kViewB));
        co_return 0u;
    }

    // ---- Los dos velos ----

    void link(std::uint32_t veil, const ModelInside &m) {
        const std::uint32_t node = veil + m.part, model = node + ModelInside::kModel;
        g.write32(model + ModelInside::kRoot, node);
        g.write32(veil + m.pointers, model);
        g.write32(veil + m.pointers + 4u, node + ModelInside::kBody);
    }
    Part construct(std::uint32_t veil, const ModelInside &m) {
        const std::uint32_t node = veil + m.part;
        g.cycles(m.cycles);
        co_await g.invoke(fn::construct_object_clear_fields_set_table_0013EF40, m.back_node, node);
        g.cycles(3);
        co_await g.invoke(fn::model_base_construct_with_fields_00151450, m.back_model, node + ModelInside::kModel, 0);
        g.cycles(3);
        co_await g.invoke(fn::construct_00319160, m.back_body, node + ModelInside::kBody, 1);

        const std::uint32_t model = g.read32(veil + m.pointers), root = g.read32(model + ModelInside::kRoot), body = g.read32(veil + m.pointers + 4u);
        g.write32(model + ModelInside::kModelTable, m.model_table);
        g.write32(model + ModelInside::kModelTable + 4u, node + ModelInside::kModel - model);
        g.write32(root + ModelInside::kNodeTable, m.node_table);
        g.write32(root + ModelInside::kNodeTable + 4u, node - root);
        g.write32(body + ModelInside::kBodyTable, m.body_table);
        g.write32(body + ModelInside::kBodyShift, node + ModelInside::kBody - body);
        co_return 0u;
    }
    // El que va delante de todo (los fundidos de la pantalla).
    Part create_veil() {
        constexpr std::uint32_t kFade = 16u, kTable = 12u, kFadeTable = 388u, kFadeShift = 400u, kSprite = 64u, kSpriteTable = 8u;
        g.cycles(2);
        const std::uint32_t veil = u32(co_await g.invoke(fn::operator_new_00100590, 0x00281FBCu, kVeilBytes));
        g.cycles(2);
        if (veil != 0u) {
            g.write32(veil, veil + kFade);
            link(veil, kVeilModel);
            g.cycles(10);
            co_await g.invoke(fn::construct_001B6380, 0x002822D8u, veil + kFade);
            co_await construct(veil, kVeilModel);
            g.write32(veil + kTable, dato::tv_velo);
            const std::uint32_t fade = g.read32(veil);
            g.write32(fade + kFadeTable, dato::tv_velo_fundido);
            g.write32(fade + kFadeShift, veil + kFade - fade);
            g.cycles(38);
            co_await g.loop(0x00281FC4u);
        }
        g.write32(at(kVeil), veil);
        g.cycles(3);
        co_await g.invoke(fn::call_189070_then_mark_owner_001889D0, 0x00281FD0u, veil);
        depth = g.read_float(dato::profundidad_base_menos_cien);
        const std::uint32_t kept = field(kVeil);
        g.cycles(8);
        co_await g.invoke(fn::sprite_set_depth_0014C5F0, 0x00281FF0u, g.read32(kept) + kSprite, depth);
        const std::uint32_t sprite = g.read32(kept) + kSprite;
        g.cycles(5);
        co_await g.invoke(method_of(sprite, kSpriteTable, kSpriteMethod), 0x00282004u, sprite);
        co_return 0u;
    }
    // El que tapa el fondo detras de los luchadores, un paso mas cerca que el otro.
    Part create_back_veil() {
        constexpr std::uint32_t kTable = 80u, kFrame = 72u, kFrames = 74u, kShown = 76u, kLooping = 77u, kSpriteTable = 8u;
        g.cycles(2);
        const std::uint32_t veil = u32(co_await g.invoke(fn::operator_new_00100590, 0x0028200Cu, kBackVeilBytes));
        g.cycles(2);
        if (veil != 0u) {
            link(veil, kBackVeilModel);
            co_await construct(veil, kBackVeilModel);
            g.write32(veil + kTable, dato::tv_objeto_escena_con_modelo);
            g.write32(veil + objeto_escena_con_modelo::sprite_fundido, 0u);
            g.cycles(32);
            co_await g.invoke(fn::object_init_constants_00327F40, 0x00282448u, veil + objeto_escena_con_modelo::paquete_gs_test);
            g.write16(veil + kFrame, 0u);
            g.write16(veil + kFrames, 0u);
            g.write8(veil + kShown, 0u);
            g.write8(veil + kLooping, 0u);
            g.cycles(5);
            co_await g.loop(0x00282014u);
        }
        g.write32(at(kBackVeil), veil);
        g.cycles(3);
        co_await g.invoke(fn::sprite_fade_create_overlay_sprite_0015A900, 0x00282020u, veil);
        const std::uint32_t kept = field(kBackVeil);
        g.cycles(6);
        co_await g.invoke(fn::sprite_set_depth_0014C5F0, 0x00282038u, g.read32(kept + objeto_escena_con_modelo::sprite_fundido), g.sub(depth, clean::kOne));
        const std::uint32_t sprite = g.read32(kept + objeto_escena_con_modelo::sprite_fundido);
        g.cycles(5);
        co_await g.invoke(method_of(sprite, kSpriteTable, kSpriteMethod), 0x0028204Cu, sprite);
        co_return 0u;
    }

    // ---- Sonido, equipos y reloj ----

    // El banco de sonidos comun, si no quedo de antes.
    Part load_sound_bank() {
        const bool loaded = field(combate::banco_sonidos) != 0u;
        g.cycles(3);
        if (loaded) co_return 0u;
        const std::uint32_t made = u32(co_await create(kSoundBankBytes, 0x00282060u, fn::construct_bank_task_0021FB40, 0x00282464u));
        if (made != 0u) {
            g.write32(made + tarea_banco_sonido_tablas::tabla_virtual_miembro_1, dato::tv_tarea_banco_sonido_tablas);
            g.write32(made + tarea_banco_sonido_tablas::tabla_virtual_miembro_4, kBankTable2);
            g.write32(made + tarea_banco_sonido_tablas::tabla_virtual_miembro_2, kBankTable3);
            g.write32(made + tarea_banco_sonido_tablas::tabla_virtual_miembro_3, kBankTable4);
            g.write_float(made + kSoundReach, clean::kOne);
            g.cycles(27);
            co_await g.loop(0x00282068u);
        }
        g.write32(at(combate::banco_sonidos), made);
        g.cycles(6);
        co_await g.invoke(method_of(made, tarea_banco_sonido_tablas::tabla_virtual_miembro_1, kBankMethod), 0x00282080u, made, kSoundBankKind);
        g.cycles(4);
        co_await g.invoke(fn::stream_object_setup_001CCB90, 0x00282090u, field(combate::banco_sonidos), kSoundBankId, -1);
        const bool fight = g.read8(dato::es_pelea_comun_por_escenario + stage_index()) != 0u;
        g.write_float(field(combate::banco_sonidos) + kSoundReach, g.read_float(fight ? kReachFight : kReachRace));
        g.cycles(fight ? 12 : 11);
        co_return 0u;
    }
    Part start_teams() {
        g.write32(at(combate::camara_pelea + camara_pelea::id_flujo), kNoStream);
        g.write32(at(combate::voz_charla), kNoStream);
        g.cycles(4);
        for (std::uint32_t team = 0u;;) {
            g.cycles(8);
            co_await g.invoke(fn::team_hang_from_combat_clock_0028A880, 0x00282100u, at(combate::equipos) + kTeamBytes * team, team);
            g.cycles(5);
            if (++team == kTeams) break;
            co_await g.loop(0x002820E0u);
        }
        g.cycles(2);
        co_await g.invoke(fn::object_reset_state_and_notify_00289870, 0x0028211Cu, at(combate::camara_pelea));
        co_return 0u;
    }
    // El reloj del combate empieza parado (dt 0) y a velocidad normal. Se lo pasa al reloj general (dato::nodo_tiempo_combate).
    Part start_clock() {
        constexpr std::uint32_t kWord80 = 80u, kWord92 = 92u;  // no se sabe que son
        for (const std::uint32_t word_at : {kWord80, combate::dt, kWord92, combate::duracion_escala_tiempo, combate::escala_tiempo_pedida}) g.write32(at(word_at), 0u);
        g.write_float(at(combate::escala_tiempo), clean::kOne);
        g.write8(at(combate::escala_tiempo_aplicada), 0u);
        g.cycles(14);
        co_await g.invoke(method_of(dato::nodo_tiempo_combate, kClockTable, kClockAttachMethod), 0x00282154u, dato::nodo_tiempo_combate, at(combate::control_escala_tiempo));
        co_return 0u;
    }

    // ---- HUD, efectos y guion ----

    Part create_hud() {
        const bool has_textures = field(kTexturePair) != 0u;
        g.cycles(3);
        if (!has_textures) {
            g.write32(at(kTexturePair), u32(co_await create(kTexturePairBytes, 0x002824D8u, fn::construct_0014D940, 0x002824E8u)));
            g.cycles(7);
            co_await g.invoke(fn::texture_pair_create_buffers_0014D7B0, 0x00282504u, field(kTexturePair), kTextureSide, kTextureSide, 0, 1);
            g.cycles(2);
            co_await g.loop(0x00282160u);
        }
        const std::uint32_t made = u32(co_await create(kHudBytes, 0x00282168u, fn::hud_construct_00292760, 0x00282514u));
        g.write32(at(combate::hud), made);
        g.cycles(made != 0u ? 2 : 1);
        if (made != 0u) co_await g.loop(0x00282174u);
        const bool fight = is_fight();
        g.cycles(9);
        co_await g.invoke(fn::hud_construct_gauge_loader_task_00292550, fight ? 0x00282198u : 0x002821B8u, field(combate::hud), first,
                          second, fight ? third : word(kAnyCharacter), field(kTexturePair));
        g.cycles(fight ? 2 : 1);
        co_return 0u;
    }
    Part create_effects() {
        g.write32(at(combate::gestor_efectos), u32(co_await create(kEffectsBytes, 0x002821C4u, fn::construct_task_with_model_tables_00290360, 0x002821D4u)));
        g.cycles(5);
        co_await g.invoke(fn::effects_load_set_00290320, 0x002821E8u, field(combate::gestor_efectos), 0, at(combate::control_escala_tiempo));
        g.write32(reg(c, gp) - gp_::puntero_camara, field(combate::camara));
        g.cycles(3);
        co_return 0u;
    }
    // El guion de la pelea y los efectos que usa: solo si lo pidieron.
    Part create_script() {
        g.write32(at(combate::guion), u32(co_await create(kScriptBytes, 0x002821FCu, fn::record_init_two_unit_w_vectors_003337B0, 0x0028220Cu)));
        g.cycles(4);
        co_await g.invoke(fn::record_init_from_source_word_28_00333790, 0x0028221Cu, field(combate::guion), script);
        const std::uint32_t made = u32(co_await create(kRivalDirectorBytes, 0x00282224u, fn::rival_director_construct_00389790, 0x00282524u));
        g.write32(at(kRaceEffects), made);
        g.cycles(made != 0u ? 2 : 1);
        if (made != 0u) co_await g.loop(0x00282230u);
        co_return 0u;
    }

    // Lo que falta: ningun control decide hasta que termine la entrada, y el archivo de flujo es el del escenario.
    Part finish() {
        constexpr std::uint32_t kHalf2244 = 2244u, kHalf2232 = 2232u, kNone = 0xFFFFu;
        g.write8(at(combate::entrada_pendiente), 1u);
        for (const std::uint32_t byte : {combate::saltar_entrada, 2239u}) g.write8(at(byte), 0u);
        g.write16(at(kHalf2244), 0u);
        g.cycles(7);
        co_await g.invoke(fn::effect_table_clear_all_and_count_0028BE40, 0x0028224Cu, at(combate::camara_pelea + camara_pelea::tabla_efectos));
        g.write16(at(kHalf2232), kNone);
        g.write8(at(combate::control_bloqueado), 1u);
        for (const std::uint32_t word_at : {2216u, 2220u, 2224u}) g.write32(at(word_at), 0u);
        for (const std::uint32_t byte : {2229u, 2230u, 2236u, 2240u, combate::golpes_anulados, combate::camara_pelea + camara_pelea::bandera_escena_llamada}) g.write8(at(byte), 0u);
        const std::uint32_t music = g.read32(kMusicByStage + 4u * stage_index());
        g.write32(at(combate::camara_pelea + camara_pelea::archivo_flujo), music);
        clean::leave_in_v1(c, word(music));
        g.cycles(33);
        co_return 0u;
    }

    Part build() {
        co_await set_cameras();
        co_await load_stage();
        co_await create_veil();
        co_await create_back_veil();
        co_await load_sound_bank();
        co_await start_teams();
        co_await start_clock();
        co_await create_hud();
        co_await create_effects();
        if (script != 0u) co_await create_script();
        co_await finish();
        co_return 0u;
    }
};

// combat_construct_battle_from_params_00281ED0(a0 = combate, a1, a2 y a3 = lo que recibe el HUD, t0 = escenario, t1 = guion, o 0): arma lo que cuelga del combate: camaras, escenario, velos,
// banco de sonidos, equipos, reloj, HUD, efectos y, si hay, guion. Que escenarios son pelea comun y cuales carrera lo dice dato::es_pelea_comun_por_escenario.
// MOD-HOOK: el angulo de la camara: dato::semiangulo_camara_combate, en set_cameras. El archivo de flujo de cada escenario (parece la musica): kMusicByStage, en finish.
// MOD-HOOK: hasta que distancia se oyen los sonidos comunes, y cuanto se van a un costado (el divisor de audio_tasks.cpp, 21F410 y 21F580): kReachFight y kReachRace, en load_sound_bank.
Task combat_construct_battle_from_params_00281ED0(Guest &g) {
    BattleBuilder battle{g, g.arg(0), g.arg(1), g.arg(2), g.arg(3), g.arg(4), g.arg(5)};
    const Part build = battle.build();
    while (!build.await_ready()) {
        co_await std::suspend_always{};  // una llamada quedo esperando adentro: cuando el juego reanude esta Task, sigue ese pedazo
        battle.waiting.resume();
    }
    co_return battle.c.r[v0].d[0];
}

// ---- Cargar los archivos que comparten las escenas ----

// La carga, en pedazos (ver Part). Cada lado tiene una fila de 28 bytes en escena_cinematica_combate::tabla_escenas: el paquete de archivos (+0), donde quedo cada archivo leido (desde +4)
// y el codigo de personaje (+24). Los codigos 29 a 37 son los reservados: no tienen archivo propio.
struct SceneFiles {
    static constexpr std::uint32_t kSides = 2u, kRowBytes = 28u, kRowBuffers = 4u, kRowCharacter = 24u;
    static constexpr std::uint32_t kSameFile = 335u, kSameCharacter = 336u;  // de la escena: los dos lados usan el mismo archivo (se carga una vez), y el mismo personaje
    static constexpr std::uint32_t kPackageSlot = gp_::escenas_lugar_archivo_personaje;                    // gp-N: en que lugar del paquete va el archivo del personaje (en el disco, 0)
    static constexpr std::uint32_t kFilesByCharacter = dato::archivos_escena_por_personaje;          // un puntero por personaje a su lista: +0, el archivo de sus escenas (0: no tiene)
    static constexpr std::uint32_t kSideAt = 76u;                            // en la pila del juego: el lado que se esta cargando
    static constexpr std::uint32_t kOpenMethod = 12u, kReadMethod = 20u, kSizeMethod = 32u;  // de la peticion de archivo
    static constexpr std::uint32_t kSlotRequestBytes = 36u, kRequestBytes = 20u;             // una peticion con lugar para la tabla del archivo, y una comun
    // Los dos archivos comunes a todas las escenas, cada uno con su duenio.
    static constexpr std::uint32_t kSpritesFile = 6059u, kSpritesBytes = 128u, kSpritesBuffer = 0u, kSpritesRequest = 4u, kSpritesEffects = 40u;
    static constexpr std::uint32_t kDataFile = 6783u, kDataBytes = 24u, kDataRequest = 0u, kDataBuffer = 4u, kDataTable = 20u;
    static constexpr std::uint32_t kDataMethods = dato::tv_datos_escena_cinematica;  // la tabla virtual del segundo

    // Los retornos de abrir, preguntar el tamanio, reservar y leer; y los ciclos de cada paso.
    struct Reading {
        std::uint32_t back_open, back_size, back_alloc, back_read;
        int open, size, read;
    };

    Guest &g;
    std::uint64_t scene;
    std::coroutine_handle<> waiting{};  // ver Part
    Cpu &c = *g.c;

    std::uint32_t at(std::uint32_t field) const { return u32(scene) + field; }
    std::uint32_t field(std::uint32_t which) const { return g.read32(at(which)); }
    std::uint32_t row_of(std::uint32_t side) const { return field(escena_cinematica_combate::tabla_escenas) + kRowBytes * side; }
    std::uint32_t side_at() const { return c.r[sp].w[0] + kSideAt; }
    std::uint32_t slot() const { return g.read32(c.r[gp].w[0] - kPackageSlot); }
    static bool is_reserved(std::uint32_t character) { return character >= 29u && character < 38u; }
    std::uint32_t file_of(std::uint32_t character) const { return g.read32(g.read32(kFilesByCharacter + 4u * character)); }

    bool ask_reserved(std::uint32_t character) {
        g.cycles(character < 29u ? 6 : 7);
        return is_reserved(character);
    }
    // El codigo de la fila o, si es reservado, el de por defecto. Contesta si el que queda tambien es reservado.
    std::uint32_t code_at(std::uint32_t row, std::uint32_t character) const { return is_reserved(character) ? c.r[gp].w[0] - gp_::entrada_personaje_nula_defecto : row + kRowCharacter; }
    static int look_up_cycles(std::uint32_t character) { return character < 29u ? 0 : is_reserved(character) ? 4 : 3; }
    bool still_reserved(std::uint32_t row, int first_cycles) {
        const std::uint32_t character = g.read16(row + kRowCharacter), chosen = g.read16(code_at(row, character));
        g.cycles(first_cycles + look_up_cycles(character) + (is_reserved(character) ? 4 : 3) + 4 + look_up_cycles(chosen) + 2);
        return is_reserved(chosen);
    }

    // Lee un archivo entero en un bufer nuevo. `request` dice cual es la peticion y `buffer`, donde anotar el bufer: se preguntan de nuevo en cada paso, como el original.
    template <class Request, class Buffer> Part read_file(std::uint32_t file, Request request, Buffer buffer, Reading how) {
        const auto method = [&](std::uint32_t which) { return g.read32(g.read32(request() + peticion_archivo::tabla_virtual) + which); };
        g.cycles(how.open);
        co_await g.invoke(method(kOpenMethod), how.back_open, request(), file);
        g.cycles(how.size);
        const std::uint64_t size = co_await g.invoke(method(kSizeMethod), how.back_size, request());
        g.cycles(2);
        const std::uint32_t whole = u32(co_await g.invoke(fn::operator_new_array_00100480, how.back_alloc, size));
        g.write32(buffer(), whole);
        g.cycles(how.read);
        co_await g.invoke(method(kReadMethod), how.back_read, request(), g.read32(buffer()), 0, 0);
        co_return 0u;
    }
    // Pide memoria y, si hay, construye ahi. Devuelve el objeto, o 0.
    Part create(std::uint32_t bytes, std::uint32_t back_new, std::uint32_t construct, std::uint32_t back_construct) {
        const std::uint64_t object = co_await g.invoke(fn::operator_new_00100590, back_new, bytes);
        g.cycles(2);
        if (object != 0u) {
            g.cycles(2);
            co_await g.invoke(construct, back_construct, object);
        }
        co_return object;
    }

    // Anota los dos codigos. Contesta si los dos son reservados: ahi no hay nada para cargar.
    Part note_characters(std::uint32_t first, std::uint32_t second) {
        g.write16(row_of(0u) + kRowCharacter, first);
        g.write16(row_of(1u) + kRowCharacter, second);
        g.write8(at(kSameCharacter), first == second ? 1u : 0u);
        g.cycles(14);
        if (!ask_reserved(first) && !ask_reserved(second)) {
            g.write8(at(kSameFile), file_of(first) == file_of(second) ? 1u : 0u);
            g.cycles(15);
        } else {
            g.cycles(2);
            g.write8(at(kSameFile), 0u);
            co_await g.loop(0x001D519Cu);
        }
        const bool nothing = ask_reserved(first) && ask_reserved(second);
        co_return nothing ? 1u : 0u;
    }

    // El archivo del personaje de un lado. En el segundo no se lee si es el mismo del primero.
    Part load_character(std::uint32_t side) {
        const std::uint32_t row = row_of(side);
        if (still_reserved(row, 11)) co_return 0u;
        g.cycles(2);
        if (side != 0u) {
            const bool shared = g.read8(at(kSameFile)) != 0u;
            g.cycles(3);
            if (shared) co_return 0u;
        }
        const std::uint32_t character = g.read16(row + kRowCharacter);
        const std::uint32_t file = file_of(g.read16(code_at(row, character)));
        g.cycles(character < 29u ? 13 : 17);
        if (file != 0u) {
            co_await read_file(
                file, [&] { return g.read32(row) + kSlotRequestBytes * slot(); }, [&] { return row + kRowBuffers + 4u * slot(); },
                Reading{0x001D52F0u, 0x001D5318u, 0x001D5320u, 0x001D5368u, 10, 10, 18});
        }
        co_return 0u;
    }
    Part load_sides() {
        g.write32(side_at(), 0u);
        g.cycles(2);
        for (;;) {
            co_await load_character(g.read32(side_at()));
            const std::uint32_t side = g.read32(side_at());
            const bool first = side == 0u;
            const bool alone = first || g.read8(at(kSameCharacter)) == 0u;
            g.cycles(first ? 3 : 6);
            if (alone) {
                // Los bloques del personaje: una sola vez si los dos lados tienen el mismo.
                g.cycles(9);
                co_await g.invoke(fn::cutscene_request_character_files_001D3940, 0x001D55C4u, scene, side_at(), g.read16(row_of(side) + kRowCharacter));
                g.cycles(2);
                co_await g.loop(0x001D5384u);
            } else {
                g.cycles(1);
            }
            const std::uint32_t next = g.read32(side_at()) + 1u;
            g.write32(side_at(), next);
            g.cycles(4);
            if (i32(next) >= i32(kSides)) co_return 0u;
            co_await g.loop(0x001D51ECu);
        }
    }

    // El grupo de dibujos de la escena, con su archivo.
    Part load_sprites() {
        g.cycles(2);
        g.write32(at(escena_cinematica_combate::conjunto_sprites_escena), u32(co_await create(kSpritesBytes, 0x001D545Cu, fn::construct_zeroed_fields_with_unit_at_76_001D7950, 0x001D546Cu)));
        const std::uint32_t sprites = field(escena_cinematica_combate::conjunto_sprites_escena);
        g.cycles(4);
        g.write32(sprites + kSpritesRequest, u32(co_await create(kRequestBytes, 0x001D547Cu, fn::file_request_construct_00154D40, 0x001D548Cu)));
        co_await read_file(
            kSpritesFile, [&] { return g.read32(sprites + kSpritesRequest); }, [&] { return sprites + kSpritesBuffer; }, Reading{0x001D54A4u, 0x001D54B8u, 0x001D54C0u, 0x001D54E0u, 6, 5, 8});
        for (const std::uint32_t empty : {28u, 24u}) g.write32(sprites + empty, 0u);
        const std::uint32_t effects = field(escena_cinematica_combate::gestor_efectos);
        g.write32(field(escena_cinematica_combate::conjunto_sprites_escena) + kSpritesEffects, effects);
        co_return 0u;
    }
    // escena_cinematica_combate::datos_escena, con el suyo.
    Part load_data() {
        g.cycles(7);
        const std::uint32_t made = u32(co_await g.invoke(fn::operator_new_00100590, 0x001D54FCu, kDataBytes));
        g.cycles(2);
        if (made != 0u) {
            g.write32(made + kDataTable, kDataMethods);
            for (std::uint32_t empty = 0u; empty < kDataTable; empty += 4u) g.write32(made + empty, 0u);
            g.cycles(9);
            co_await g.loop(0x001D5504u);
        }
        g.write32(at(escena_cinematica_combate::datos_escena), made);
        const std::uint32_t data = field(escena_cinematica_combate::datos_escena);
        g.cycles(4);
        const std::uint32_t request = u32(co_await create(kSlotRequestBytes, 0x001D5514u, fn::file_request_construct_00154D40, 0x001D5524u));
        if (request != 0u) {
            g.write32(request + peticion_archivo::tabla_virtual, dato::tv_peticion_archivo);
            for (const std::uint32_t empty : {20u, 24u, 28u}) g.write32(request + empty, 0u);
            for (const std::uint32_t empty : {32u, 34u}) g.write16(request + empty, 0u);
            g.cycles(8);
        }
        g.write32(data + kDataRequest, request);
        co_await read_file(
            kDataFile, [&] { return g.read32(data + kDataRequest); }, [&] { return data + kDataBuffer; }, Reading{0x001D555Cu, 0x001D5570u, 0x001D5578u, 0x001D5598u, 6, 5, 8});
        co_return 0u;
    }

    // Los otros archivos de escenas de un personaje: dos propios y uno que depende del rival.
    struct Extra {
        std::uint32_t slot;  // gp-N: en que lugar del paquete va
        Reading how;
    };
    Part request_extras(std::uint32_t side_at) {
        constexpr std::uint32_t kOwnFiles = 4u, kAgainstFiles = 40u;  // en la lista de un personaje; los segundos, uno por cada rival, estan en la lista del rival
        static constexpr Extra kOwn[] = {{gp_::escenas_lugar_archivo_propio_a, {0x001D3C44u, 0x001D3C6Cu, 0x001D3C74u, 0x001D3CBCu, 10, 10, 18}},
                                         {gp_::escenas_lugar_archivo_propio_b, {0x001D3A3Cu, 0x001D3A64u, 0x001D3A6Cu, 0x001D3AB4u, 10, 10, 18}}};
        static constexpr Extra kAgainst{gp_::escenas_lugar_archivo_contra_rival, {0x001D3B8Cu, 0x001D3BB4u, 0x001D3BBCu, 0x001D3C04u, 10, 10, 18}};
        const auto slot_of = [&](const Extra &extra) { return g.read32(c.r[gp].w[0] - extra.slot); };
        // El codigo que vale para una fila: el suyo, o el de por defecto si es reservado.
        const auto code_of = [&](std::uint32_t row, int before, int after) {
            const std::uint32_t character = g.read16(row + kRowCharacter);
            g.cycles(before + look_up_cycles(character) + (is_reserved(character) ? 4 : 3) + after);
            return g.read16(code_at(row, character));
        };
        const auto list_of = [&](std::uint32_t character) { return g.read32(kFilesByCharacter + 4u * character); };

        const std::uint32_t own_code = code_of(row_of(g.read32(side_at)), 19, 9);
        g.cycles(look_up_cycles(own_code) + (is_reserved(own_code) ? 3 : 2));
        if (!is_reserved(own_code)) {
            const std::uint32_t list = list_of(own_code);
            for (const Extra &extra : kOwn) {
                const bool first = extra.slot == kOwn[0].slot;
                const std::uint32_t row = row_of(g.read32(side_at)), file = g.read32(list + (first ? kOwnFiles : kOwnFiles + 4u));
                if (first) {
                    g.cycles(2);
                    co_await g.loop(0x001D39ECu);
                }
                g.cycles(first ? 2 : 7);
                if (file != 0u) co_await read_file(file, [&] { return g.read32(row) + kSlotRequestBytes * slot_of(extra); }, [&] { return row + kRowBuffers + 4u * slot_of(extra); }, extra.how);
                if (!first) break;
                g.cycles(file != 0u ? 2 : 1);
                if (file != 0u) co_await g.loop(0x001D39F8u);
            }
        } else {
            co_await g.loop(0x001D3AB4u);
        }

        const std::uint32_t side = g.read32(side_at), row = row_of(side), rival = code_of(row_of(side ^ 1u), 11, 4);
        g.cycles(look_up_cycles(rival) + 2);
        if (is_reserved(rival)) {
            clean::leave_in_v1(c, 0u);
            g.cycles(8);
            co_return 0u;
        }
        const std::uint32_t entry = list_of(rival) + 4u * own_code, file = g.read32(entry + kAgainstFiles);
        g.cycles(14);
        if (file == 0u) {
            clean::leave_in_v1(c, word(entry));
            g.cycles(8);
            co_return 0u;
        }
        co_await read_file(file, [&] { return g.read32(row) + kSlotRequestBytes * slot_of(kAgainst); }, [&] { return row + kRowBuffers + 4u * slot_of(kAgainst); }, kAgainst.how);
        g.cycles(9);
        co_return 0u;
    }

    Part load() {
        if (co_await note_characters(u32(g.arg(1)) & 0xFFFFu, u32(g.arg(2)) & 0xFFFFu) != 0u) {
            clean::leave_in_v1(c, 1u);
            g.cycles(7);
            co_return 0u;
        }
        co_await load_sides();
        const std::uint32_t rows = field(escena_cinematica_combate::tabla_escenas);
        if (still_reserved(rows, 5) || still_reserved(rows + kRowBytes, 5)) {  // solo si el codigo por defecto tambien es reservado
            clean::leave_in_v1(c, 0u);
            g.cycles(6);
            co_return 0u;
        }
        co_await load_sprites();
        co_await load_data();
        g.cycles(8);
        co_return 0u;
    }
};

// combat_load_scene_files_coroutine_001D50F0(a0 = escena_cinematica_combate, a1 y a2 = codigos de personaje de los dos lados): lee del disco lo que van a usar las escenas del combate (Big Bang
// Attack, resurreccion, entrada, festejo): el archivo de cada personaje, los dibujos del aviso del boton (6059) y otro archivo comun (6783). No espera a que terminen de llegar.
// MOD-HOOK: que archivo de escenas usa un personaje: `file_of`, la primera palabra de su lista en kFilesByCharacter. MOD-HOOK: los archivos comunes: kSpritesFile y kDataFile.
Task combat_load_scene_files_coroutine_001D50F0(Guest &g) {
    SceneFiles files{g, g.arg(0)};
    const Part load = files.load();
    while (!load.await_ready()) {
        co_await std::suspend_always{};  // una llamada quedo esperando adentro: cuando el juego reanude esta Task, sigue ese pedazo
        files.waiting.resume();
    }
    co_return files.c.r[v0].d[0];
}

// cutscene_request_character_files_001D3940(a0 = escena_cinematica_combate, a1 = donde esta el lado): pide los otros archivos de escenas del personaje de ese lado (SceneFiles::request_extras). No espera
// a que lleguen. Un personaje reservado no tiene ninguno.
// MOD-HOOK: que archivos usa: en la lista de cada personaje (dato::archivos_escena_por_personaje), +4 y +8, y desde +40, uno por cada personaje que tenga enfrente (la lista es la del rival).
Task cutscene_request_character_files_001D3940(Guest &g) {
    SceneFiles files{g, g.arg(0)};
    const Part request = files.request_extras(u32(g.arg(1)));
    while (!request.await_ready()) {
        co_await std::suspend_always{};
        files.waiting.resume();
    }
    co_return files.c.r[v0].d[0];
}

// cutscene_base_construct_001D5880(a0 = objeto): la clase de la que hereda lo que reproduce las escenas (cutscene_player_construct_002B3A70), vacia. Devuelve el objeto.
Task cutscene_base_construct_001D5880(Guest &g) {
    constexpr std::uint32_t kFirst = escena_cinematica_combate::reparto_escena, kLast = escena_cinematica_combate::conjunto_sprites_escena;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t scene = u32(self);
    g.cycles(5);
    co_await g.invoke(fn::construct_001B6880, 0x001D5894u, self);
    g.write32(scene + escena_cinematica_combate::tabla_virtual, dato::tv_combate_miembros_archivo);
    for (std::uint32_t field = kFirst; field <= kLast; field += 4u) g.write32(scene + field, 0u);
    for (const std::uint32_t field : {escena_cinematica_combate::vista_camara_combate, escena_cinematica_combate::camara_combate}) g.write32(scene + field, 0u);
    for (std::uint32_t flag = escena_cinematica_combate::forcejeo_en_curso; flag <= escena_cinematica_combate::cancelada; ++flag) g.write8(scene + flag, 0u);
    g.write32(scene + escena_cinematica_combate::progreso_intro, 0u);
    clean::leave_in_v1(*g.c, word(dato::tv_combate_miembros_archivo));
    g.cycles(26);
    co_return self;
}

// cutscene_base_destroy_001D57C0(a0 = escena_cinematica_combate, a1: positivo en 16 bits = liberar tambien la memoria): deshace esa clase y las dos de las que hereda, cada una con su
// tabla. Con a0 en 0 no hace nada. Devuelve a0.
Task cutscene_base_destroy_001D57C0(Guest &g) {
    struct Class { std::uint32_t table, back; };
    static constexpr Class kClasses[] = {{dato::tv_combate_miembros_archivo, 0x001D57F8u}, {dato::tv_contenedor_entradas_y_ranuras, 0x001D581Cu}};
    constexpr std::uint32_t kRelease = 24u;  // su metodo que suelta lo que cargo
    const std::uint64_t self = g.arg(0);
    const std::uint32_t scene = u32(self);
    const bool release = i16(u32(g.arg(1))) > 0;
    g.cycles(7);
    if (self != 0u) {
        for (const Class &one : kClasses) {
            g.write32(scene + escena_cinematica_combate::tabla_virtual, one.table);
            g.cycles(7);
            co_await g.invoke(g.read32(one.table + kRelease), one.back, self);
            g.cycles(2);
        }
        g.write32(scene + peticion_archivo::tabla_virtual, dato::tv_peticion_archivo);
        g.cycles(5);
        co_await g.invoke(fn::clear_fields_then_154ca0_00154110, 0x001D5838u, self);
        g.cycles(3);
        co_await g.invoke(fn::file_request_destruct_00154CD0, 0x001D5844u, self, 0);
        g.cycles(4);
        if (release) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, 0x001D585Cu, self);
        }
    }
    g.cycles(6);
    co_return self;
}

// cutscene_player_clear_001D5610(a0 = escena_cinematica_combate): sin luchadores, sin voces y con todo listo para pedir los archivos: una fila por lado (SceneFiles), cada una con lugar para
// cuatro peticiones.
Task cutscene_player_clear_001D5610(Guest &g) {
    constexpr std::uint32_t kArrayHeader = 16u, kRequests = 4u;                                   // operator_new_array guarda adelante cuantos hay
    constexpr std::uint32_t kNone = 0xFFFFFFFFu, kNoSound = 0xFFFFu, kSideHalves = 6u;            // de +260 a +271, tres std::uint16_t por lado: no se sabe que son
    constexpr std::uint32_t kFirstHalf = 260u;
    constexpr std::uint32_t kConstructRow = 0x001D57B0u, kDestroyRow = 0x001D3880u, kConstructRequest = 0x001D5760u, kDestroyRequest = 0x0013A080u;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t scene = u32(self);

    g.cycles(11);
    co_await g.invoke(fn::scene_clear_fields_112_to_180_001B5680, 0x001D563Cu, self);
    g.cycles(2);
    std::uint64_t rows = co_await g.invoke(fn::operator_new_array_00100480, 0x001D5644u, kArrayHeader + SceneFiles::kRowBytes * SceneFiles::kSides);
    g.cycles(2);
    if (rows != 0u) {
        g.cycles(8);
        rows = co_await g.invoke(fn::construct_new_array_001022A0, 0x001D566Cu, rows, kConstructRow, kDestroyRow, SceneFiles::kRowBytes, SceneFiles::kSides);
        g.cycles(1);
    }
    g.write32(scene + escena_cinematica_combate::tabla_escenas, u32(rows));
    g.cycles(5);
    std::uint64_t requests = 0u;
    for (std::uint32_t side = 0u;;) {
        const std::uint32_t row = g.read32(scene + escena_cinematica_combate::tabla_escenas) + SceneFiles::kRowBytes * side;
        g.cycles(4);
        requests = co_await g.invoke(fn::operator_new_array_00100480, 0x001D5694u, kArrayHeader + SceneFiles::kSlotRequestBytes * kRequests);
        g.cycles(2);
        if (requests != 0u) {
            g.cycles(8);
            requests = co_await g.invoke(fn::construct_new_array_001022A0, 0x001D5728u, requests, kConstructRequest, kDestroyRequest, SceneFiles::kSlotRequestBytes, kRequests);
            g.cycles(2);
            co_await g.loop(0x001D56A0u);
        } else {
            g.cycles(1);
        }
        g.write32(row, u32(requests));
        for (std::uint32_t buffer = SceneFiles::kRowBuffers; buffer < SceneFiles::kRowCharacter; buffer += 4u) g.write32(row + buffer, 0u);
        g.write32(scene + escena_cinematica_combate::luchador_principal + 4u * side, 0u);
        g.write_float(scene + escena_cinematica_combate::fuerza_primero + 4u * side, clean::kOne);
        for (std::uint32_t half = 0u; half < kSideHalves; half += 2u) g.write16(scene + kFirstHalf + kSideHalves * side + half, 0u);
        g.cycles(18);
        if (++side == SceneFiles::kSides) break;
        co_await g.loop(0x001D5684u);
    }
    for (const std::uint32_t field : {escena_cinematica_combate::flujo_sonido_segundo, escena_cinematica_combate::flujo_sonido_primero, escena_cinematica_combate::indice_entrada_forzado})
        g.write32(scene + field, kNone);
    for (const std::uint32_t sound : {escena_cinematica_combate::sonido_activo, escena_cinematica_combate::manija_sonido}) g.write16(scene + sound, kNoSound);
    clean::leave_in_v1(*g.c, kNoSound);
    g.cycles(18);
    co_return requests;
}

// cutscene_player_construct_002B3A70(a0 = objeto): lo que muestra las escenas de una pelea, todavia sin luchadores (los pone cutscene_player_set_fighters_002B39B0). Devuelve el objeto.
Task cutscene_player_construct_002B3A70(Guest &g) {
    constexpr std::uint32_t kHasFiles = 356u;
    const std::uint64_t object = g.arg(0);
    g.cycles(5);
    co_await g.invoke(fn::cutscene_base_construct_001D5880, 0x002B3A84u, object);
    g.write32(object + escena_cinematica_combate::tabla_virtual, dato::tv_escena_cinematica_combate);
    g.write8(object + kHasFiles, 0u);
    clean::leave_in_v1(*g.c, dato::tv_escena_cinematica_combate);
    g.cycles(9);
    co_return object;
}

// cutscene_player_set_fighters_002B39B0(a0 = escena_cinematica_combate, a1 = combate): prepara las escenas de la pelea para el primer luchador de cada equipo, y pide sus archivos. Si a
// alguno de los dos equipos le falta, no hace nada.
Task cutscene_player_set_fighters_002B39B0(Guest &g) {
    constexpr std::uint32_t kTexturePair = 1152u, kFighterWord = 3520u;                                  // del combate, las texturas de los dibujos; del luchador, no se sabe que es
    constexpr std::uint32_t kTextures = 84u, kFirstWord = 116u, kSecondWord = 120u, kHasFiles = 356u;  // de la escena
    Cpu &c = *g.c;
    const std::uint64_t scene = g.arg(0);
    const std::uint32_t combat = u32(g.arg(1));

    g.cycles(11);
    const std::uint64_t first = co_await g.invoke(fn::team_get_fighter_0028A510, 0x002B39DCu, combat + combate::equipos, 0);
    g.cycles(4);
    const std::uint64_t second = co_await g.invoke(fn::team_get_fighter_0028A510, 0x002B39ECu, combat + combate::equipo_segundo, 0);
    g.cycles(first != 0u ? 4 : 2);
    if (first != 0u && second != 0u) {
        g.cycles(2);
        co_await g.invoke(fn::cutscene_player_clear_001D5610, 0x002B3A04u, scene);
        g.write32(scene + kTextures, g.read32(combat + kTexturePair));
        g.write32(scene + escena_cinematica_combate::controlador_camara_80, g.read32(clean::current_combat(c) + combate::camara) + camara::controlador);
        g.write32(scene + escena_cinematica_combate::gestor_efectos, g.read32(combat + combate::gestor_efectos));
        g.write32(scene + kFirstWord, g.read32(first + kFighterWord));
        g.write32(scene + kSecondWord, g.read32(second + kFighterWord));
        g.cycles(16);
        co_await g.invoke(fn::combat_load_scene_files_coroutine_001D50F0, 0x002B3A44u, scene, g.read16(first + luchador::id_personaje), g.read16(second + luchador::id_personaje));
        g.write8(scene + kHasFiles, 1u);
        clean::leave_in_v1(c, 1u);
        g.cycles(2);
    }
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// ---- La musica y el banco de sonidos del combate ----

// La musica de la pelea es una entrada del reproductor de flujos (camara_pelea::id_flujo, -1 si no suena ninguna). El banco es el de los sonidos comunes (combate::banco_sonidos).
struct CombatSound {
    static constexpr std::uint32_t kNoStream = 0xFFFFFFFFu, kEntries = 4u, kEntryBytes = 40u;  // las entradas del reproductor
    static constexpr std::uint32_t kFadeTime = 60u;                                           // en la pila: float
    static constexpr std::uint32_t kStopAll = 116u;                                           // metodo del banco

    // Los retornos y los cortes de cada pedazo: las dos funciones que lo usan lo tienen escrito aparte.
    struct StopBacks { std::uint32_t game_first, game_second, fade, faded, stopped; };

    Guest &g;
    std::uint32_t combat;
    std::coroutine_handle<> waiting{};  // ver Part
    Cpu &c = *g.c;

    std::uint32_t stream_at() const { return combat + combate::camara_pelea + camara_pelea::id_flujo; }
    std::uint32_t file() const { return g.read32(combat + combate::camara_pelea + camara_pelea::archivo_flujo); }
    std::uint32_t entry(std::uint32_t player, std::uint32_t stream) const { return g.read32(player + kEntries) + kEntryBytes * stream; }

    // El reproductor de flujos. El original pide el juego dos veces seguidas.
    Part player(std::uint32_t back_first, std::uint32_t back_second) {
        g.cycles(2);
        co_await g.invoke(fn::get_game_001363C0, back_first);
        g.cycles(2);
        const std::uint32_t game = u32(co_await g.invoke(fn::get_game_001363C0, back_second));
        g.cycles(2);
        co_return g.read32(game + juego::reproductor_flujos);
    }

    // Apaga la musica en `time` (0: la corta en el acto) y la olvida.
    Part stop_stream(Float time, StopBacks back) {
        const bool sounding = g.read32(stream_at()) != kNoStream;
        clean::leave_in_v1(c, word(kNoStream));
        g.cycles(4);
        if (sounding) {
            g.write_float(c.r[sp].w[0] + kFadeTime, time);
            const std::uint32_t stream = g.read32(stream_at());
            g.cycles(1);
            const std::uint32_t streams = u32(co_await player(back.game_first, back.game_second));
            if (i32(stream) >= 0) {
                g.cycles(7);
                co_await g.invoke(fn::update_fade_001CF3B0, back.fade, entry(streams, stream), c.r[sp].w[0] + kFadeTime);
                g.cycles(2);
                co_await g.loop(back.faded);
            } else {
                g.cycles(1);
            }
            g.write32(stream_at(), kNoStream);
            clean::leave_in_v1(c, word(kNoStream));
            g.cycles(2);
            co_await g.loop(back.stopped);
        }
        co_return 0u;
    }

    // Calla los sonidos del banco, si hay banco. Devuelve si habia.
    Part stop_bank(std::uint32_t back) {
        const std::uint32_t bank = g.read32(combat + combate::banco_sonidos);
        g.cycles(3);
        if (bank != 0u) {
            g.cycles(4);
            co_await g.invoke(g.read32(g.read32(bank + tarea_banco_sonido_tablas::tabla_virtual_miembro_1) + kStopAll), back, bank, 1);
            g.cycles(2);
        }
        co_return bank != 0u ? 1u : 0u;
    }

    Part silence(Float time) {
        g.cycles(5);
        co_await stop_stream(time, {0x00281894u, 0x0028189Cu, 0x002818CCu, 0x002818A8u, 0x00281874u});
        const bool had_bank = co_await stop_bank(0x002818E4u) != 0u;
        if (had_bank) co_await g.loop(0x00281880u);
        g.cycles(6);
        co_return 0u;
    }

    Part restart() {
        g.cycles(5);
        co_await stop_stream(clean::kZero, {0x00281950u, 0x00281958u, 0x00281988u, 0x00281964u, 0x00281924u});
        const bool had_bank = co_await stop_bank(0x002819A0u) != 0u;
        const std::uint32_t music = file();
        clean::leave_in_v1(c, word(music));
        if (had_bank) {
            co_await g.loop(0x00281934u);
        } else {
            g.cycles(1);
        }
        g.cycles(2);
        if (music != 0u) {
            std::uint32_t streams = u32(co_await player(0x002819B0u, 0x002819B8u));
            g.cycles(1);
            const std::uint32_t stream = u32(co_await g.invoke(fn::stream_player_play_file_001CEAA0, 0x002819C4u, streams, file()));
            g.write32(stream_at(), stream);
            clean::leave_in_v1(c, word(kNoStream));
            g.cycles(5);
            if (stream != kNoStream) streams = u32(co_await player(0x002819E0u, 0x002819E8u));
            g.cycles(5);
            if (i32(stream) < 0) co_return 0u;

            co_await g.invoke(fn::stream_set_volume_scaled_001CE930, 0x00281A04u, streams, stream, clean::kOne);
            g.cycles(9);
            co_await g.invoke(fn::stream_fade_001CF5B0, 0x00281A28u, entry(streams, stream), 1, Float{f32(2.0f)});
            g.cycles(2);
            co_await g.loop(0x0028193Cu);
        }
        g.cycles(6);
        co_return 0u;
    }
};

// combat_stop_stream_and_sound_bank_00281850(a0 = combate, f12 = en cuanto tiempo): apaga la musica de la pelea y calla los sonidos del banco comun.
Task combat_stop_stream_and_sound_bank_00281850(Guest &g) {
    CombatSound sound{g, u32(g.arg(0))};
    const Part work = sound.silence(Float{g.c->f[12]});
    while (!work.await_ready()) {
        co_await std::suspend_always{};  // una llamada quedo esperando adentro: cuando el juego reanude esta Task, sigue ese pedazo
        sound.waiting.resume();
    }
    co_return g.c->r[v0].d[0];
}

// combat_restart_stream_from_file_00281900(a0 = combate): corta la musica y los sonidos y vuelve a empezar la musica del escenario (camara_pelea::archivo_flujo; con 0 queda en silencio).
// MOD-HOOK: que musica suena en cada pelea: camara_pelea::archivo_flujo; lo pone combat_construct_battle_from_params_00281ED0. El volumen y la entrada: las dos ultimas llamadas de restart.
Task combat_restart_stream_from_file_00281900(Guest &g) {
    CombatSound sound{g, u32(g.arg(0))};
    const Part work = sound.restart();
    while (!work.await_ready()) {
        co_await std::suspend_always{};
        sound.waiting.resume();
    }
    co_return g.c->r[v0].d[0];
}

// combat_create_sound_bank_00282630(a0 = combate, a1 = escenario): crea el banco de los sonidos comunes y le dice hasta que distancia se oyen, segun el escenario sea de pelea comun o de
// la carrera entre casas. Es la misma cuenta que BattleBuilder::load_sound_bank, que el original repite al armar el combate.
// MOD-HOOK: hasta donde se oyen los sonidos comunes: dato::sonidos_alcance_pelea y dato::sonidos_alcance_carrera.
Task combat_create_sound_bank_00282630(Guest &g) {
    constexpr std::uint32_t kBankBytes = 144u, kReach = 140u, kBankKind = 5u, kBankId = 8211u;  // kReach: del banco, float
    constexpr std::uint32_t kStart = 12u;                                                       // metodo del banco
    Cpu &c = *g.c;
    const std::uint32_t combat = u32(g.arg(0)), stage = u32(g.arg(1)) & 0xFFFFu;
    const auto bank = [&] { return g.read32(combat + combate::banco_sonidos); };

    g.cycles(9);
    const std::uint64_t made = co_await g.invoke(fn::operator_new_00100590, 0x00282654u, kBankBytes);
    g.cycles(2);
    if (made != 0u) {
        g.cycles(2);
        co_await g.invoke(fn::construct_bank_task_0021FB40, 0x002826D4u, made);
        // El original escribe antes las cuatro tablas de la clase base (dato::tv_tarea_banco_sonido y las que siguen) y las pisa en el acto.
        g.write32(made + tarea_banco_sonido_tablas::tabla_virtual_miembro_1, dato::tv_tarea_banco_sonido_tablas);
        g.write32(made + tarea_banco_sonido_tablas::tabla_virtual_miembro_4, dato::tv_tarea_banco_sonido_tablas_miembro_4);
        g.write32(made + tarea_banco_sonido_tablas::tabla_virtual_miembro_2, dato::tv_tarea_banco_sonido_tablas_miembro_2);
        g.write32(made + tarea_banco_sonido_tablas::tabla_virtual_miembro_3, dato::tv_tarea_banco_sonido_tablas_miembro_3);
        g.write_float(made + kReach, clean::kOne);
        g.cycles(27);
        co_await g.loop(0x0028265Cu);
    }
    g.write32(combat + combate::banco_sonidos, u32(made));
    g.cycles(6);
    co_await g.invoke(g.read32(g.read32(bank() + tarea_banco_sonido_tablas::tabla_virtual_miembro_1) + kStart), 0x00282674u, bank(), kBankKind);
    g.cycles(4);
    co_await g.invoke(fn::stream_object_setup_001CCB90, 0x00282684u, bank(), kBankId, -1);

    const bool plain_fight = g.read8(dato::es_pelea_comun_por_escenario + stage) != 0u;
    const Float reach = g.read_float(plain_fight ? dato::sonidos_alcance_pelea : dato::sonidos_alcance_carrera);
    g.write_float(bank() + kReach, reach);
    clean::leave_in_v1(c, 0x00470000u);  // la mitad alta de la direccion del alcance
    c.f[0] = reach.bits;
    g.cycles(plain_fight ? 19 : 18);
    co_return c.r[v0].d[0];
}

// El destructor del banco de los sonidos comunes, o el de la clase de la que sale: vuelve a ser de su clase de abajo, suelta el sonido y destruye sus partes. El original pasa antes por las
// tablas de las clases del medio (dato::tv_tarea_banco_sonido y las que siguen) y las pisa en el acto. Devuelve a0.
template <int TableCycles, std::uint32_t BackBuffer, std::uint32_t BackTask, std::uint32_t BackBank, std::uint32_t BackFree>
Task destroy_sound_bank(Guest &g) {
    const std::uint64_t bank = g.arg(0);
    const bool release = i16(u32(g.arg(1))) > 0;  // solo los 16 bits de abajo
    g.cycles(7);
    if (bank != 0u) {
        g.write32(bank + tarea_banco_sonido::tabla_virtual_miembro_1, dato::tv_flujo_con_tarea);
        g.write32(bank + tarea_banco_sonido::tabla_virtual_miembro_4, dato::tv_flujo_con_tarea_en_128);
        g.write32(bank + tarea_banco_sonido::tabla_virtual_miembro_2, dato::tv_flujo_con_tarea_en_92);
        g.write32(bank + tarea_banco_sonido::tabla_virtual_miembro_3, dato::tv_flujo_con_tarea_en_108);
        g.cycles(TableCycles);
        co_await g.invoke(fn::free_buffer136_then_136940_0021FA50, BackBuffer, bank);
        g.cycles(3);
        co_await g.invoke(fn::task_destruct_00136DC0, BackTask, u32(bank) + tarea_banco_sonido::base_tarea, 0);
        g.cycles(3);
        co_await g.invoke(fn::sound_bank_destruct_001CCEB0, BackBank, bank, 0);
        g.cycles(4);
        if (release) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, BackFree, bank);
        }
    }
    g.cycles(6);
    co_return bank;
}
// La clase del medio, y la del banco que crea el combate (dato::tv_tarea_banco_sonido_tablas), que pasa por una clase mas.
constexpr auto sound_bank_destroy_middle_class_00282560 = destroy_sound_bank<26, 0x002825E4u, 0x002825F0u, 0x002825FCu, 0x00282614u>;
constexpr auto sound_bank_destroy_00282ED0 = destroy_sound_bank<39, 0x00282F88u, 0x00282F94u, 0x00282FA0u, 0x00282FB8u>;

// ---- Todo lo que cuelga del combate, a la vez ----

// Las tres recorren lo mismo: el velo de la pantalla, el de atras, el HUD, el escenario (si hay) y los dos equipos. Cada cosa tiene metodos hermanos en su tabla virtual: encender, apagar y
// preguntar si ya esta lista.
struct CombatParts {
    static constexpr std::uint32_t kViewA = 116u, kViewB = 120u;  // del combate: los reciben el escenario y los equipos
    static constexpr std::uint32_t kVeil = 128u, kBackVeil = 132u;
    static constexpr std::uint32_t kVeilTable = 12u, kModelTable = 276u, kBackVeilTable = 80u, kPartTable = 56u, kTeamTable = 12u;  // kPartTable: el HUD, el escenario y el gestor de efectos
    static constexpr std::uint32_t kModelNode = 256u, kNodeTable = 16u, kNodeShow = 28u;
    static constexpr std::uint32_t kVeilOn = 16u, kVeilOff = 24u, kVeilReady = 32u, kBackVeilOn = 16u, kBackVeilOff = 20u, kModelReady = 28u;
    static constexpr std::uint32_t kHudOn = 80u, kHudOff = 84u, kHudReady = 88u, kStageOn = 128u, kStageOff = 136u, kStageReady = 124u, kEffectsReady = 120u;
    static constexpr std::uint32_t kTeamOn = 36u, kTeamOff = 40u, kTeamReady = 44u, kSceneReady = 68u;
    static constexpr std::uint32_t kTeams = 2u;

    Guest &g;
    std::uint32_t combat;

    std::uint32_t field(std::uint32_t which) const { return g.read32(combat + which); }
    std::uint32_t method(std::uint32_t object, std::uint32_t table, std::uint32_t which) const { return g.read32(g.read32(object + table) + which); }
    std::uint32_t team(std::uint32_t index) const { return combat + combate::equipos + index * clean::kTeamBytes; }
};

// combat_are_all_parts_ready_00281A50(a0 = combate): 1 si ya esta todo listo: los velos, el HUD, el escenario, los efectos, la escena y los dos equipos. Les pregunta a todos aunque uno diga que no.
Task combat_are_all_parts_ready_00281A50(Guest &g) {
    using P = CombatParts;
    const P parts{g, u32(g.arg(0))};
    bool ready = true;
    const auto note = [&](std::uint64_t answer, int cycles_if_not) {  // la respuesta es de 8 bits
        const bool yes = (answer & 0xFFu) != 0u;
        ready = ready && yes;
        g.cycles(yes ? 3 : 3 + cycles_if_not);
    };

    const std::uint32_t veil = parts.field(P::kVeil);
    g.cycles(11);
    note(co_await g.invoke(parts.method(veil, P::kVeilTable, P::kVeilReady), 0x00281A7Cu, veil), 1);
    const std::uint32_t model = g.read32(parts.field(P::kBackVeil));
    g.cycles(6);
    note(co_await g.invoke(parts.method(model, P::kModelTable, P::kModelReady), 0x00281AA4u, model), 1);
    const std::uint32_t hud = parts.field(combate::hud);
    g.cycles(5);
    note(co_await g.invoke(parts.method(hud, P::kPartTable, P::kHudReady), 0x00281AC8u, hud), 1);
    const std::uint32_t stage = parts.field(combate::escenario);
    g.cycles(3);
    if (stage != 0u) {
        g.cycles(4);
        note(co_await g.invoke(parts.method(stage, P::kPartTable, P::kStageReady), 0x00281AF4u, stage), 2);
    }
    const std::uint32_t effects = parts.field(combate::gestor_efectos);
    g.cycles(5);
    note(co_await g.invoke(parts.method(effects, P::kPartTable, P::kEffectsReady), 0x00281B98u, effects), 2);
    co_await g.loop(0x00281B08u);
    const std::uint32_t scene = parts.field(combate::escena);
    g.cycles(5);
    note(co_await g.invoke(parts.method(scene, escena_cinematica_combate::tabla_virtual, P::kSceneReady), 0x00281B1Cu, scene), 1);

    g.cycles(1);
    for (std::uint32_t team = 0;;) {
        const std::uint32_t team_address = parts.team(team);
        g.cycles(9);
        note(co_await g.invoke(parts.method(team_address, P::kTeamTable, P::kTeamReady), 0x00281B54u, team_address), 2);
        g.cycles(5);
        if (++team == P::kTeams) break;
        co_await g.loop(0x00281B30u);
    }
    g.cycles(8);
    co_return ready ? 1u : 0u;
}

// combat_turn_parts_off_00281BD0(a0 = combate): apaga todo lo que se ve de la pelea (las dos camaras, los velos, el HUD, el escenario y los equipos). Lo enciende de nuevo
// combat_turn_parts_on_00281CB0.
Task combat_turn_parts_off_00281BD0(Guest &g) {
    using P = CombatParts;
    Cpu &c = *g.c;
    const P parts{g, u32(g.arg(0))};

    g.cycles(6);
    co_await g.invoke(fn::combat_release_fighters_and_effects_0027F980, 0x00281BE8u, g.arg(0));
    g.write8(parts.field(combate::camara_vista) + camara_2::bandera_activa, 0u);
    g.write8(parts.field(combate::camara) + camara_2::bandera_activa, 0u);
    const std::uint32_t veil = parts.field(P::kVeil);
    g.cycles(9);
    co_await g.invoke(parts.method(veil, P::kVeilTable, P::kVeilOff), 0x00281C0Cu, veil);
    const std::uint32_t back_veil = parts.field(P::kBackVeil);
    g.cycles(5);
    co_await g.invoke(parts.method(back_veil, P::kBackVeilTable, P::kBackVeilOff), 0x00281C20u, back_veil, 0);
    const std::uint32_t hud = parts.field(combate::hud);
    g.cycles(5);
    co_await g.invoke(parts.method(hud, P::kPartTable, P::kHudOff), 0x00281C34u, hud);
    const std::uint32_t stage = parts.field(combate::escenario);
    g.cycles(3);
    if (stage != 0u) {
        g.cycles(5);
        co_await g.invoke(parts.method(stage, P::kPartTable, P::kStageOff), 0x00281C54u, stage, parts.field(P::kViewA), parts.field(P::kViewB));
    }

    g.cycles(1);
    for (std::uint32_t team = 0;;) {
        const std::uint32_t team_address = parts.team(team);
        g.cycles(10);
        co_await g.invoke(parts.method(team_address, P::kTeamTable, P::kTeamOff), 0x00281C80u, team_address, parts.field(P::kViewB));
        g.cycles(5);
        if (++team == P::kTeams) break;
        co_await g.loop(0x00281C58u);
    }
    clean::leave_in_v1(c, 0u);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// combat_turn_parts_on_00281CB0(a0 = combate): enciende todo lo que apaga combat_turn_parts_off_00281BD0. El velo de la pantalla recibe ademas donde dibujarse.
Task combat_turn_parts_on_00281CB0(Guest &g) {
    using P = CombatParts;
    Cpu &c = *g.c;
    const P parts{g, u32(g.arg(0))};

    g.write8(parts.field(combate::camara_vista) + camara_2::bandera_activa, 1u);
    g.write8(parts.field(combate::camara) + camara_2::bandera_activa, 1u);
    g.cycles(11);
    const std::uint64_t game = co_await g.invoke(fn::get_game_001363C0, 0x00281CDCu);
    std::uint32_t tasks = g.read32(game + juego::camara_principal);
    g.cycles(3);
    if (tasks != 0u) {
        tasks += camara::gestor_tareas;
        g.cycles(1);
    }
    const std::uint32_t veil = parts.field(P::kVeil);
    g.cycles(5);
    co_await g.invoke(parts.method(veil, P::kVeilTable, P::kVeilOn), 0x00281D00u, veil, tasks);
    const std::uint32_t back_veil = parts.field(P::kBackVeil);
    g.cycles(5);
    co_await g.invoke(parts.method(back_veil, P::kBackVeilTable, P::kBackVeilOn), 0x00281D14u, back_veil, 0);
    const std::uint32_t node = g.read32(g.read32(parts.field(P::kBackVeil)) + P::kModelNode);
    g.cycles(7);
    co_await g.invoke(parts.method(node, P::kNodeTable, P::kNodeShow), 0x00281D30u, node, 1);
    const std::uint32_t hud = parts.field(combate::hud);
    g.cycles(5);
    co_await g.invoke(parts.method(hud, P::kPartTable, P::kHudOn), 0x00281D44u, hud);
    const std::uint32_t stage = parts.field(combate::escenario);
    g.cycles(3);
    if (stage != 0u) {
        g.cycles(5);
        co_await g.invoke(parts.method(stage, P::kPartTable, P::kStageOn), 0x00281D64u, stage, parts.field(P::kViewA), parts.field(P::kViewB));
    }

    g.cycles(1);
    for (std::uint32_t team = 0;;) {
        const std::uint32_t team_address = parts.team(team);
        g.cycles(10);
        co_await g.invoke(parts.method(team_address, P::kTeamTable, P::kTeamOn), 0x00281D90u, team_address, parts.field(P::kViewB));
        g.cycles(5);
        if (++team == P::kTeams) break;
        co_await g.loop(0x00281D68u);
    }
    clean::leave_in_v1(c, 0u);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// combat_create_cutscene_player_00281DF0(a0 = combate): crea lo que reproduce las escenas de Big Bang Attack y de resurreccion (combate::escena) y le da el banco de sonidos y la camara del combate.
Task combat_create_cutscene_player_00281DF0(Guest &g) {
    constexpr std::uint32_t kSceneBytes = 360u;
    constexpr std::uint32_t kSpritesView = 48u, kSpritesCamera = 52u;  // del conjunto de dibujos: con que se dibujan
    Cpu &c = *g.c;
    const std::uint64_t combat = g.arg(0);
    const auto scene = [&] { return g.read32(combat + combate::escena); };

    g.cycles(7);
    const std::uint64_t made = co_await g.invoke(fn::operator_new_00100590, 0x00281E0Cu, kSceneBytes);
    g.cycles(2);
    if (made != 0u) {
        g.cycles(2);
        co_await g.invoke(fn::cutscene_player_construct_002B3A70, 0x00281E1Cu, made);
    }
    g.write32(combat + combate::escena, u32(made));
    g.cycles(4);
    co_await g.invoke(fn::cutscene_player_set_fighters_002B39B0, 0x00281E2Cu, scene(), combat);

    const std::uint32_t bank = g.read32(combat + combate::banco_sonidos);
    g.write32(scene() + escena_cinematica_combate::banco_sonido_208, bank);
    const std::uint32_t camera = g.read32(combat + combate::camara_vista);
    g.cycles(6);
    if (camera != 0u) g.cycles(1);
    const std::uint32_t made_scene = scene();
    g.write32(made_scene + escena_cinematica_combate::vista_camara_combate, camera != 0u ? camera + camara_2::vista : 0u);
    g.write32(made_scene + escena_cinematica_combate::camara_combate, camera);
    const std::uint32_t sprites = g.read32(made_scene + escena_cinematica_combate::conjunto_sprites_escena);
    clean::leave_in_v1(c, word(made_scene));
    g.cycles(6);
    if (sprites != 0u) {
        const std::uint32_t kept_camera = g.read32(made_scene + escena_cinematica_combate::camara_combate), view = g.read32(made_scene + escena_cinematica_combate::vista_camara_combate);
        g.write32(sprites + kSpritesView, view);
        g.write32(sprites + kSpritesCamera, kept_camera);
        clean::leave_in_v1(c, word(view));
        g.cycles(4);
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// ---- Construir y destruir el combate ----

// combat_construct_00283420(a0 = donde): un combate vacio: sus dos equipos, su camara de pelea y todo lo demas en 0. Queda anotado como el combate que se juega (gp_::puntero_combate). Lo
// llena combat_construct_battle_from_params_00281ED0. Devuelve a0.
Task combat_construct_00283420(Guest &g) {
    constexpr std::uint32_t kPriority = 2048u, kWord72 = 72u, kWord80 = 80u, kWord92 = 92u;                                     // de los tres ultimos no se sabe que son
    constexpr std::uint32_t kViews = 116u, kVeils = 128u, kTexturePair = 1152u, kRivals = 1988u, kFileRequest = 2248u;          // kViews y kVeils: dos punteros cada uno
    constexpr std::uint32_t kNoVariant = 0xFFFFu;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t combat = u32(self);
    const auto clear = [&](std::initializer_list<std::uint32_t> fields) {
        for (const std::uint32_t field : fields) g.write32(combat + field, 0u);
    };

    g.cycles(7);
    co_await g.invoke(fn::task_construct_00136ED0, 0x0028343Cu, self, kPriority);
    // El original pasa antes por las tablas de las clases de abajo y las pisa en el acto.
    clean::set_task_tables(g, combat, dato::tv_combate_en_56);
    g.write32(combat + combate::tabla_virtual_base_4, dato::tv_partes_del_combate);
    g.write16(combat + combate::paso, paso_fase_combate::inicio_fase);
    clear({combate::control_escala_tiempo, combate::enlace_lista_siguiente, kWord72, kWord80, combate::dt, kWord92, combate::duracion_escala_tiempo, combate::escala_tiempo_pedida});
    g.write_float(combat + combate::escala_tiempo, clean::kOne);
    g.write8(combat + combate::escala_tiempo_aplicada, 0u);
    clear({combate::camara_vista, kViews, kViews + 4u, combate::camara, kVeils, kVeils + 4u, combate::banco_sonidos});
    g.cycles(54);
    co_await g.invoke(fn::construct_array_001020B0, 0x00283514u, combat + combate::equipos, fn::team_construct_0028A930, fn::team_destroy_00276660, clean::kTeamBytes, 2);

    const std::uint32_t camera = combat + combate::camara_pelea;
    g.cycles(2);
    co_await g.invoke(fn::combat_object_construct_with_pair_array_00289950, 0x0028351Cu, camera);
    g.cycles(2);
    co_await g.invoke(fn::combat_object_construct_with_pair_array_00289950, 0x00283524u, camera + camara_pelea::copia_respaldo_camara);
    clear({kTexturePair, combate::hud, combate::escenario});
    g.cycles(5);
    co_await g.invoke(fn::effect_table_construct_clear_return_self_0028BEA0, 0x00283538u, camera + camara_pelea::tabla_efectos);
    clear({combate::gestor_efectos, combate::escena, combate::guion, kRivals, combate::escena_atacante, combate::escena_victima, combate::ganador, combate::perdedor});
    g.write16(combat + combate::escena_variante, kNoVariant);
    g.cycles(13);
    co_await g.invoke(fn::mat4_set_identity_00322CE0, 0x0028356Cu, camera + camara_pelea::colocacion_atacante);
    g.cycles(5);
    co_await g.loop(0x00283564u);
    g.cycles(2);
    co_await g.invoke(fn::mat4_set_identity_00322CE0, 0x0028356Cu, camera + camara_pelea::colocacion_victima);
    clear({combate::camara_pelea + camara_pelea::archivo_flujo, kFileRequest, combate::bufer_propio_1, combate::ventana_charla, combate::bufer_propio_2});
    g.write32(g.c->r[gp].w[0] - gp_::puntero_combate, combat);
    g.cycles(17);
    co_return self;
}

// Soltar lo que cuelga del combate, en pedazos (ver Part). Cada parte sabe destruirse (un metodo de su tabla virtual, con 1 para que ademas libere la memoria), y su lugar queda en 0.
struct CombatTeardown : CombatSound {
    static constexpr std::uint32_t kFreeMemory = 1u, kTexturePair = 1152u, kRivals = 1988u, kFileRequest = 2248u;  // kRivals: el reparto de los rivales de la carrera
    static constexpr std::uint32_t kPartTable = CombatParts::kPartTable, kViewTable = 144u;

    // Una parte: donde esta en el combate, donde tiene su tabla virtual, que metodo la destruye y el retorno.
    struct Owned { std::uint32_t field, table, destroy, back; };
    // Los retornos de drop_scene: las dos funciones que la usan la tienen escrita aparte.
    struct SceneBacks { std::uint32_t hud, stage, effects, scene, script, rivals; };

    void forget(std::uint32_t field) {
        g.write32(combat + field, 0u);
        g.cycles(1);
    }
    Part drop(Owned one) {
        const std::uint32_t part = g.read32(combat + one.field);
        g.cycles(3);
        if (part != 0u) {
            g.cycles(4);
            co_await g.invoke(g.read32(g.read32(part + one.table) + one.destroy), one.back, part, kFreeMemory);
        }
        forget(one.field);
        co_return 0u;
    }
    Part release_block(std::uint32_t field, std::uint32_t back) {
        g.cycles(2);
        co_await g.invoke(fn::operator_delete_00100400, back, g.read32(combat + field));
        forget(field);
        co_return 0u;
    }

    // Lo que es de una pelea y no de la siguiente: el HUD, el escenario, los efectos, la escena, el guion y los rivales.
    Part drop_scene(SceneBacks back) {
        co_await drop({combate::hud, kPartTable, 44u, back.hud});
        co_await drop({combate::escenario, tarea_escenario::tabla_virtual, 44u, back.stage});
        g.write32(c.r[gp].w[0] - gp_::puntero_camara, 0u);
        g.cycles(1);
        co_await drop({combate::gestor_efectos, tarea_con_modelos::tabla_virtual, 44u, back.effects});
        co_await drop({combate::escena, escena_cinematica_combate::tabla_virtual, 20u, back.scene});
        co_await release_block(combate::guion, back.script);
        co_await drop({kRivals, 848u, 8u, back.rivals});
        co_return 0u;
    }
    // Descuelga al combate del reloj general, que es una lista enlazada: busca quien apunta a el y le deja el que sigue.
    Part leave_clock() {
        const std::uint32_t own_link = combat + combate::control_escala_tiempo, clock = g.read32(own_link);
        g.cycles(3);
        if (clock != 0u) {
            std::uint32_t place = clock + 8u, linked = g.read32(place);
            const auto advance = [&] {
                place = linked + 4u;
                linked = g.read32(place);
            };
            g.cycles(5);
            if (linked == own_link) {
                g.cycles(5);
            } else {
                advance();
                g.cycles(4);
                if (linked == own_link) {
                    g.cycles(2);
                } else {
                    for (;;) {
                        advance();
                        g.cycles(7);
                        if (linked == own_link) break;
                        co_await g.loop(0x00282CC0u);
                    }
                    g.cycles(3);
                }
            }
            g.write32(place, g.read32(combat + combate::enlace_lista_siguiente));
        }
        forget(combate::enlace_lista_siguiente);
        forget(combate::control_escala_tiempo);
        co_return 0u;
    }
    Part drop_cameras() {
        co_await drop({combate::camara_vista, camara_2::tabla_virtual, 8u, 0x00282D4Cu});
        co_await drop({CombatParts::kViewA, kViewTable, 8u, 0x00282D6Cu});
        co_await drop({CombatParts::kViewB, kViewTable, 8u, 0x00282D8Cu});
        const std::uint32_t camera = g.read32(combat + combate::camara);
        g.cycles(3);
        if (camera != 0u) {
            g.cycles(2);
            co_await g.invoke(fn::camera_view_detach_and_deactivate_0015E800, 0x00282DA4u, camera);
        }
        co_await drop({combate::camara, camara::tabla_virtual, 8u, 0x00282DC0u});
        co_return 0u;
    }

    Part between_fights() {
        g.cycles(4);
        co_await drop_scene({0x0028337Cu, 0x0028339Cu, 0x002833C0u, 0x002833E0u, 0x002833ECu, 0x0028340Cu});
        g.cycles(4);
        co_return 0u;
    }
    Part everything() {
        g.cycles(5);
        co_await drop_scene({0x00282B70u, 0x00282B90u, 0x00282BB4u, 0x00282BD4u, 0x00282BE0u, 0x00282C00u});
        co_await release_block(combate::bufer_propio_1, 0x00282C0Cu);
        co_await release_block(combate::bufer_propio_2, 0x00282C18u);
        co_await drop({kFileRequest, peticion_archivo::tabla_virtual, 8u, 0x00282C38u});
        co_await drop({combate::ventana_charla, ventana_de_dialogo::tabla_virtual, 156u, 0x00282C58u});

        g.cycles(1);
        for (std::uint32_t team = 0;;) {
            g.cycles(7);
            co_await g.invoke(fn::team_remove_all_slots_and_unlink_0028A6D0, 0x00282C7Cu, combat + combate::equipos + team * clean::kTeamBytes);
            g.cycles(5);
            if (++team == CombatParts::kTeams) break;
            co_await g.loop(0x00282C60u);
        }
        co_await leave_clock();

        co_await drop({kTexturePair, 12u, 8u, 0x00282D2Cu});
        co_await drop_cameras();
        co_await drop({CombatParts::kVeil, CombatParts::kVeilTable, 8u, 0x00282DE0u});
        co_await drop({CombatParts::kBackVeil, CombatParts::kBackVeilTable, 8u, 0x00282E00u});
        co_await drop({combate::banco_sonidos, tarea_banco_sonido_tablas::tabla_virtual_miembro_1, 8u, 0x00282E20u});
        co_await stop_stream(clean::kZero, {0x00282E74u, 0x00282E7Cu, 0x00282EACu, 0x00282E88u, 0x00282E34u});
        const bool had_bank = co_await stop_bank(0x00282E50u) != 0u;  // el banco ya no esta: casi seguro que no hace nada
        if (!had_bank) g.cycles(2);
        const std::uint64_t pads = co_await g.invoke(fn::get_pads_00135C90, 0x00282E58u);
        g.cycles(2);
        co_await g.invoke(fn::pad_stop_vibration_on_both_ports_0013AB00, 0x00282E60u, pads);
        g.cycles(6);
        co_return 0u;
    }
};

// combat_drop_scene_parts_00283350(a0 = combate): suelta lo que es de una sola pelea (CombatTeardown::drop_scene). Las camaras, los sonidos y los equipos se quedan.
Task combat_drop_scene_parts_00283350(Guest &g) {
    CombatTeardown teardown{{g, u32(g.arg(0))}};
    const Part work = teardown.between_fights();
    while (!work.await_ready()) {
        co_await std::suspend_always{};  // ver combat_stop_stream_and_sound_bank_00281850
        teardown.waiting.resume();
    }
    co_return g.c->r[v0].d[0];
}

// combat_tear_down_00282B40(a0 = combate): lo desarma entero: suelta todas sus partes, vacia los dos equipos, lo descuelga del reloj general, corta la musica y para la vibracion de los mandos.
// La memoria del combate la libera quien llama.
Task combat_tear_down_00282B40(Guest &g) {
    CombatTeardown teardown{{g, u32(g.arg(0))}};
    const Part work = teardown.everything();
    while (!work.await_ready()) {
        co_await std::suspend_always{};
        teardown.waiting.resume();
    }
    co_return g.c->r[v0].d[0];
}

// ---- Las camaras del combate ----

struct CombatCameras {
    static constexpr std::uint32_t kRigBytes = 1424u, kViewBytes = 496u, kCameraBytes = 928u;
    static constexpr std::uint32_t kRigKind = 17024u, kRigCapacity = 100u, kViewCapacity = 60u, kCameraKind = 49152u;
    static constexpr std::uint32_t kRowBytes = 16u;                                          // de dato::tabla_parametros_camara: ver set_fog
    static constexpr std::uint32_t kArea = 80u, kLastColor = 104u, kFirstColor = 108u;       // en la pila
    static constexpr std::uint32_t kViewList = 240u, kViewTable = 144u, kViewData = 272u;    // de una vista
    static constexpr std::uint32_t kFrameSprite = 236u, kFrameShown = 324u;                  // de la camara, y de su dibujo
    static constexpr std::uint32_t kListCount = 16u;

    // Los retornos de crear una vista, y el corte.
    struct ViewBacks { std::uint32_t made, constructed, list, tables, data, label; };

    Guest &g;
    std::uint32_t combat, stage;
    std::coroutine_handle<> waiting{};  // ver Part
    Cpu &c = *g.c;

    std::uint32_t field(std::uint32_t which) const { return g.read32(combat + which); }

    // La niebla del escenario, para una camara: desde donde y hasta donde (float), el color (cuatro bytes) y cuanto tapa en cada punta (dos bytes).
    Part set_fog(std::uint32_t camera, std::uint32_t color_at, std::uint32_t back) {
        const std::uint32_t row = dato::tabla_parametros_camara + kRowBytes * stage, color = c.r[sp].w[0] + color_at;
        for (std::uint32_t i = 0; i < 4u; ++i) g.write8(color + i, g.read8(row + 8u + i));
        g.cycles(29);
        co_await g.invoke(fn::forward_member_592_0015E240, back, field(camera), color, g.read_float(row), g.read_float(row + 4u), g.from_int(g.read8(row + 12u)), g.from_int(g.read8(row + 13u)));
        co_return 0u;
    }
    Part create_rig() {
        g.cycles(10);
        const std::uint64_t made = co_await g.invoke(fn::operator_new_00100590, 0x00282788u, kRigBytes);
        g.cycles(2);
        if (made != 0u) {
            g.cycles(6);
            co_await g.invoke(fn::camera_view_construct_with_rig_0015E020, 0x002827A8u, made, kRigKind, kRigCapacity, kRigCapacity, kRigCapacity);
        }
        g.write32(combat + combate::camara_vista, u32(made));
        g.cycles(1);
        co_return 0u;
    }
    Part create_view(std::uint32_t which, ViewBacks back) {
        g.cycles(2);
        const std::uint64_t made = co_await g.invoke(fn::operator_new_00100590, back.made, kViewBytes);
        const std::uint32_t view = u32(made);
        g.cycles(2);
        if (made != 0u) {
            g.cycles(5);
            co_await g.invoke(fn::layer_owner_construct_with_three_lists_0031A290, back.constructed, made, kViewCapacity, kViewCapacity, kViewCapacity);
            const std::uint32_t list = view + kViewList;  // su lista de lo que dibuja va adentro, y empieza apuntando a si misma
            g.write32(list, list + 4u);
            g.cycles(6);
            co_await g.invoke(fn::pointer_array_construct_with_capacity_00321E50, back.list, list + 4u, 16, 0);
            g.cycles(2);
            co_await g.invoke(fn::set_table_then_calls_0031C550, back.tables, list + 32u);
            g.write32(list + 240u, list);
            g.write32(view + kViewTable, dato::tv_camara_vista);
            g.cycles(7);
            co_await g.invoke(fn::set_pointer_236_update_flag_0031A180, back.data, made, view + kViewData);
            g.cycles(2);
            co_await g.loop(back.label);
        } else {
            g.cycles(1);
        }
        g.write32(combat + which, view);
        co_return 0u;
    }
    // La camara de pantalla entera, con su marco, que no se muestra.
    Part create_camera() {
        g.cycles(2);
        const std::uint64_t made = co_await g.invoke(fn::operator_new_00100590, 0x00282888u, kCameraBytes);
        g.cycles(2);
        if (made != 0u) {
            g.cycles(4);
            co_await g.invoke(fn::camera_construct_0015E9E0, 0x002828A0u, made, g.read32(c.r[gp].w[0] - gp_::puntero_contexto_grafico), kCameraKind);
        }
        g.write32(combat + combate::camara, u32(made));
        g.cycles(2);
        const std::uint32_t height = fp::cvt_w_s((co_await g.invoke(fn::video_mode_screen_height_003526C0, 0x002828A8u)).f0.bits);
        g.cycles(4);
        const std::uint32_t width = fp::cvt_w_s((co_await g.invoke(fn::get_screen_width_512_float_003526F0, 0x002828B8u)).f0.bits);
        const std::uint32_t area = c.r[sp].w[0] + kArea;  // x, y, ancho y alto
        g.write32(area, 0u);
        g.write32(area + 4u, 0u);
        g.write32(area + 8u, width);
        g.write32(area + 12u, height);
        g.cycles(10);
        co_await g.invoke(fn::camera_view_create_frame_sprite_0015E640, 0x002828E0u, field(combate::camara), area);
        g.write8(g.read32(field(combate::camara) + kFrameSprite) + kFrameShown, 0u);
        g.cycles(6);
        co_await g.invoke(fn::camera_view_toggle_sprite_parts_0015E850, 0x002828F8u, field(combate::camara), 0);
        g.write8(field(combate::camara) + camara_2::bandera_activa, 0u);
        g.cycles(2);
        co_return 0u;
    }
    // Cuelga una vista al final de la lista de la camara.
    Part hang_view(std::uint32_t which, std::uint32_t back) {
        const std::uint32_t list = g.read32(field(combate::camara) + camara_2::arreglo_punteros), count = g.read32(list + kListCount);
        g.cycles(5);
        co_await g.invoke(fn::pointer_array_insert_at_index_00321C40, back, list, field(which), count);
        co_return 0u;
    }
    Part set_angle(std::uint32_t which, std::uint32_t back) {
        const std::uint32_t camera = field(which);
        g.cycles(3);
        if (camera != 0u) {
            g.cycles(3);
            co_await g.invoke(fn::camera_set_half_fov_0015E490, back, camera, g.read_float(dato::semiangulo_camara_combate));
        }
        co_return 0u;
    }

    Part create() {
        co_await create_rig();
        co_await set_fog(combate::camara_vista, kFirstColor, 0x00282858u);
        co_await create_view(CombatParts::kViewA, {0x00282860u, 0x00282A20u, 0x00282A38u, 0x00282A40u, 0x00282A5Cu, 0x0028286Cu});
        co_await create_view(CombatParts::kViewB, {0x00282874u, 0x00282A78u, 0x00282A90u, 0x00282A98u, 0x00282AB4u, 0x00282880u});
        co_await create_camera();
        co_await hang_view(CombatParts::kViewA, 0x00282914u);
        co_await hang_view(CombatParts::kViewB, 0x00282928u);
        co_await set_angle(combate::camara_vista, 0x00282940u);
        co_await set_angle(combate::camara, 0x00282958u);
        co_await set_fog(combate::camara, kLastColor, 0x00282A04u);
        g.cycles(8);
        co_return 0u;
    }
};

// combat_create_cameras_00282760(a0 = combate, a1 = escenario): crea la camara que sigue la pelea (combate::camara_vista), la de pantalla entera (combate::camara) y las dos vistas que cuelgan
// de ella, y les pone el angulo y la niebla del escenario.
// MOD-HOOK: la niebla de cada escenario: dato::tabla_parametros_camara (set_fog). El angulo de la camara: dato::semiangulo_camara_combate.
Task combat_create_cameras_00282760(Guest &g) {
    CombatCameras cameras{g, u32(g.arg(0)), u32(g.arg(1)) & 0xFFFFu};
    const Part work = cameras.create();
    while (!work.await_ready()) {
        co_await std::suspend_always{};
        cameras.waiting.resume();
    }
    co_return g.c->r[v0].d[0];
}

// combat_create_texture_pair_00282AE0(a0 = combate): crea las dos texturas de 256 x 256 que lleva el combate. No se miro que se dibuja en ellas.
Task combat_create_texture_pair_00282AE0(Guest &g) {
    constexpr std::uint32_t kPairBytes = 16u, kSide = 256u;
    const std::uint32_t combat = u32(g.arg(0));
    g.cycles(7);
    const std::uint64_t made = co_await g.invoke(fn::operator_new_00100590, 0x00282AFCu, kPairBytes);
    g.cycles(2);
    if (made != 0u) {
        g.cycles(2);
        co_await g.invoke(fn::construct_0014D940, 0x00282B0Cu, made);
    }
    g.write32(combat + CombatTeardown::kTexturePair, u32(made));
    g.cycles(7);
    co_await g.invoke(fn::texture_pair_create_buffers_0014D7B0, 0x00282B28u, u32(made), kSide, kSide, 0, 1);
    g.cycles(5);
    co_return g.c->r[v0].d[0];
}

// ---- Los destructores de las partes del combate ----

// Todos devuelven a0; con a1 positivo (16 bits) ademas liberan la memoria. Con a0 en 0 no hacen nada.

// cutscene_player_destroy_00283020(a0 = escena_cinematica_combate): lo que reproduce las escenas. Lo crea cutscene_player_construct_002B3A70.
Task cutscene_player_destroy_00283020(Guest &g) {
    constexpr std::uint32_t kRelease = 24u;  // su metodo que suelta lo que cargo
    const std::uint64_t scene = g.arg(0);
    const bool release = i16(u32(g.arg(1))) > 0;
    g.cycles(7);
    if (scene != 0u) {
        g.write32(scene + escena_cinematica_combate::tabla_virtual, dato::tv_escena_cinematica_combate);
        g.cycles(7);
        co_await g.invoke(g.read32(dato::tv_escena_cinematica_combate + kRelease), 0x00283058u, scene);
        g.cycles(3);
        co_await g.invoke(fn::cutscene_base_destroy_001D57C0, 0x00283064u, scene, 0);
        g.cycles(4);
        if (release) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, 0x0028307Cu, scene);
        }
    }
    g.cycles(6);
    co_return scene;
}

// effects_manager_destroy_002830A0(a0 = tarea_con_modelos): el gestor de efectos del combate. Suelta sus modelos dos veces, una como gestor y otra como tarea con modelos.
Task effects_manager_destroy_002830A0(Guest &g) {
    constexpr std::uint32_t kReleaseModels = 116u, kFourthTable = 80u, kModelList = 160u;  // un metodo, de la primera tabla virtual a la cuarta, y del gestor
    const std::uint64_t manager = g.arg(0);
    const bool release = i16(u32(g.arg(1))) > 0;
    const auto become = [&](std::uint32_t tables) {
        clean::set_task_tables(g, manager, tables);
        g.write32(manager + tarea_con_modelos::tabla_virtual_cuarta, tables + kFourthTable);
        g.cycles(16);
        return g.read32(tables + kReleaseModels);
    };
    g.cycles(7);
    if (manager != 0u) {
        co_await g.invoke(become(dato::tv_gestor_efectos), 0x002830FCu, manager);
        g.cycles(2);
        co_await g.invoke(become(dato::tv_tarea_adjunta_de_modelo), 0x00283144u, manager);
        g.cycles(3);
        co_await g.invoke(fn::destruct_00161140, 0x00283150u, u32(manager) + kModelList, -1);
        g.cycles(3);
        co_await g.invoke(fn::destroy_if_positive_00161240, 0x0028315Cu, u32(manager) + tarea_con_modelos::registro_seis_campos, 0);
        g.cycles(3);
        co_await g.invoke(fn::destroy_0013F430, 0x00283168u, u32(manager) + tarea_con_modelos::tarea_incrustada, 0);
        g.cycles(3);
        co_await g.invoke(fn::task_destruct_00136DC0, 0x00283174u, manager, 0);
        g.cycles(4);
        if (release) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, 0x0028318Cu, manager);
        }
    }
    g.cycles(6);
    co_return manager;
}

// stage_destroy_002831B0(a0 = tarea_escenario): el escenario. Deshace una clase por vez: las piezas rompibles, los grupos de piezas, y los archivos cargados.
Task stage_destroy_002831B0(Guest &g) {
    constexpr std::uint32_t kFourthTable = 80u;  // de la primera tabla virtual a la cuarta
    const std::uint64_t stage = g.arg(0);
    const bool release = i16(u32(g.arg(1))) > 0;
    const auto become = [&](std::uint32_t tables) {
        clean::set_task_tables(g, stage, tables);
        g.write32(stage + tarea_escenario::tabla_virtual_cuarta, tables + kFourthTable);
        g.cycles(13);
    };
    g.cycles(7);
    if (stage != 0u) {
        become(dato::tv_escenario_de_pelea);
        co_await g.invoke(fn::destroy_array_002AF320, 0x00283200u, stage);
        g.cycles(3);
        become(dato::tv_escenario_con_grupos);
        co_await g.invoke(fn::stage_group_destroy_two_children_00330D70, 0x00283240u, stage);
        g.cycles(3);
        become(dato::tv_tarea_con_archivo);
        co_await g.invoke(fn::stage_release_all_loaded_resources_00165560, 0x00283280u, stage);
        g.cycles(3);
        co_await g.invoke(fn::menu_destroy_object_and_child_list_002B7570, 0x0028328Cu, u32(stage) + tarea_escenario::matriz_escenario, 0);
        g.cycles(3);
        co_await g.invoke(fn::task_destruct_00136DC0, 0x00283298u, stage, 0);
        g.cycles(4);
        if (release) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, 0x002832B0u, stage);
        }
    }
    g.cycles(6);
    co_return stage;
}

}  // namespace
