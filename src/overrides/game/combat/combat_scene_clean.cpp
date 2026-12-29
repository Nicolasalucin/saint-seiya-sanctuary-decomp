// combat: los pasos de las escenas del combate, en C++ comun (etapa 4). Lo incluye overrides_clean.cpp, despues de fighter_clean.cpp.
//
// Sus puntos de retorno no estan en config/overrides.txt: lo que sobrevive a una llamada va en los registros y la pila del original (ver "Funciones que
// llaman a otras sin ser corrutinas" en fighter_clean.cpp).
// Comprobacion: python tools/re/etapa4_check.py 1D2980 1D0700 27FF80 27BA70 27B780 27F930 27B8A0 27B7C0 27DBF0 27F5B0 27B9C0 330FB0 330FE0 1D1880 1D5EB0 1DABA0

namespace clean {

// ---- Lo que comparten los pasos de una escena ----

// Cada escena dice en que registros guarda lo que tiene que sobrevivir a una llamada: no son los mismos en todas.
struct SceneSteps {
    static constexpr std::uint32_t kNoVoice = 0xFFFFFFFFu, kNoSound = 0xFFFFu, kVolume = 127u, kCentre = 64u;
    static constexpr std::uint32_t kSpriteBytes = 384u, kSpriteTable = 8u, kSpriteReady = 40u;  // de los dibujos de la escena
    static constexpr std::uint32_t kVoices = 4u, kVoiceBytes = 40u;                             // del reproductor de flujos

    Cpu &c;
    std::uint32_t depth, frame;
    std::uint64_t &scene, &index, &offset;  // la escena y, en los bucles, por donde van
    std::uint32_t step_field;               // que campo de la escena cuenta los pasos
    Guest g{&c, depth};

    std::uint32_t at(std::uint32_t field) const { return u32(scene) + field; }
    std::uint32_t front_veil() const { return ld32(at(escena_cinematica_combate::fundido_pantalla_232)); }
    static Float frame_time() { return Float{ld32(dato::paso_tiempo_combate)}; }
    static std::uint32_t method(std::uint32_t object, std::uint32_t table, std::uint32_t slot) { return ld32(ld32(object + table) + slot); }

    // Todo lo que devuelve bool: false = una llamada no volvio, hay que salir sin tocar nada.
    template <class... A> bool ask(int cycles, std::uint32_t target, std::uint32_t back, A... values) {
        cost(c, cycles);
        return call_game(c, depth, target, back, values...);
    }
    bool jump(std::uint32_t resume) { return !cut_point(c, resume); }  // saltos del original donde el juego puede cortar
    std::uint64_t answer() const { return c.r[v0].d[0]; }

    void next_step(int cycles) {
        st32(at(step_field), ld32(at(step_field)) + 1u);
        cost(c, cycles);
    }
    // base - x * y, encadenado como en mul_add.
    Float subtract_product(Float base, Float x, Float y) {
        c.facc = fp::ee::add(c.fcr31, 0u, base.bits);
        return Float{fp::ee::msub(c.fcr31, c.facc, x.bits, y.bits)};
    }
    // La cola de dibujo de la camara, que es donde va el velo. Se llama despues de get_game_001363C0.
    std::uint32_t camera_tasks() {
        const std::uint32_t camera = ld32(u32(answer()) + juego::camara_principal);
        cost(c, camera != 0u ? 4 : 3);
        return camera != 0u ? camera + camara::gestor_tareas : 0u;
    }
    bool start_veil(std::uint32_t target, std::uint32_t back_game, std::uint32_t back, Float speed) {
        if (!ask(2, fn::get_game_001363C0, back_game)) return false;
        const std::uint32_t tasks = camera_tasks();
        return ask(6, target, back, ld32(front_veil()), tasks, speed);
    }
    // Un cuadro del velo; `done`, si ya llego.
    bool move_veil(std::uint32_t back) { return ask(5, fn::screen_fade_update_00188AC0, back, ld32(front_veil()), frame_time()); }
    bool veil_done(std::uint32_t back, bool &done) {
        if (!ask(3, fn::screen_fade_is_done_00188A10, back, ld32(front_veil()))) return false;
        cost(c, 2);
        done = answer() != 0u;
        return true;
    }
    bool play_sound(std::uint32_t which, std::uint32_t back) {
        return ask(4, fn::sound_bank_play_001CC8C0, back, ld32(at(escena_cinematica_combate::banco_sonido_208)), ld16(which), kVolume, kCentre);
    }
    // Lo mismo, y guarda el numero del sonido en `keep_at` para poder cortarlo; sin banco, kNoSound.
    bool play_and_keep(std::uint32_t which, std::uint32_t back, std::uint32_t keep_at) {
        std::uint32_t handle = kNoSound;
        cost(c, 3);
        if (ld32(at(escena_cinematica_combate::banco_sonido_208)) != 0u) {
            if (!play_sound(which, back)) return false;
            handle = u32(answer()) & 0xFFFFu;
            cost(c, 2);
        } else {
            cost(c, 1);
        }
        st16(at(keep_at), u16(handle));
        return true;
    }
    // Llama al metodo `slot` de cada dibujo de la escena.
    // `after`: los ciclos del original al salir del bucle.
    bool for_each_sprite(std::uint32_t slot, std::uint32_t back, std::uint32_t again, int after = 0) {
        cost(c, 3);
        if (ld32(at(escena_cinematica_combate::arreglo_sprites)) == 0u) return true;
        const auto count = [&] { return i32(ld32(at(escena_cinematica_combate::cantidad_sprites))); };
        cost(c, 4);
        index = 0u;
        if (count() <= 0) return true;
        offset = 0u;
        cost(c, 1);
        for (;;) {
            const std::uint32_t sprite = ld32(at(escena_cinematica_combate::arreglo_sprites)) + u32(offset);
            if (!ask(6, method(sprite, kSpriteTable, slot), back, sprite)) return false;
            index = word(u32(index) + 1u);
            offset = word(u32(offset) + kSpriteBytes);
            cost(c, 5);
            if (i32(u32(index)) >= count()) break;
            if (!jump(again)) return false;
        }
        cost(c, after);
        return true;
    }
    // Cada uno o dos cuadros cambia de cuadro los dibujos de la escena (seria el cartel que pide apretar). `both`: los de los dos luchadores.
    bool blink_prompt(int cycles, int both, std::uint32_t back, std::uint32_t resume) {
        const std::uint32_t clock = at(escena_cinematica_combate::tiempo_transcurrido);
        const Float left = g.sub(g.read_float(clock), frame_time());
        const bool over = less(c, left, kZero);
        cost(c, 9);
        g.write_float(clock, left);
        if (!over) return true;
        if (!ask(cycles, fn::cutscene_next_prompt_frame_001CFF90, back, scene, both)) return false;
        cost(c, 3);
        g.write_float(clock, kOne);
        return jump(resume);
    }
};

// ---- El forcejeo del Big Bang Attack, visto desde la escena ----
//
// El nombre de la funcion viene de la camara que mueve, pero no es una presentacion: es el duelo de apretar botones. Los pasos (escena_cinematica_combate::paso_intro_camara):
//
//   0 a 3    calla la voz, esconde a los actores, tapa la pantalla con el velo, arma los dibujos y la destapa
//   20       el duelo: cada cuadro en que un luchador aprieta algo empuja la barra hacia su punta
//   21       la barra termina de irse, sola, hasta pasar la punta
//   22       la resolucion: el que gano sigue su golpe y la camara tiembla
//   23 a 25  tapa la pantalla, suelta los dibujos y avisa que termino
//
// La barra, el reloj y los modelos son de grupo_sprites_combate (combat_hud_tasks.cpp, "El forcejeo de las escenas").
struct BigBangStruggle : SceneSteps {
    enum Step : std::uint32_t { kPrepare = 0u, kCover = 1u, kShowSprites = 2u, kUncover = 3u, kDuel = 20u, kDecide = 21u, kResolve = 22u, kCoverAgain = 23u, kRelease = 24u, kFinished = 25u };

    static constexpr OriginalFrame kFrame{128u, 16u, 4u};
    static constexpr std::uint32_t kEye = 96u, kSlowStep = 120u, kFullStep = 124u;  // en la pila: donde mira la camara y los dos pasos de tiempo de la resolucion

    // Tiempos y fuerzas; un cuadro dura 1,0 (dato::paso_tiempo_combate).
    static constexpr Float kDuelTime{f32(300.0f)}, kMiddle{f32(0.5f)};                 // cuanto dura el duelo y donde empieza la barra
    static constexpr Float kPush{0x3D4CCCCDu}, kWarmUp{0x3C888889u};                   // 0,05 y 1/60: lo que empuja un cuadro con botones y cuanto crece por cuadro la fuerza de los dos
    static constexpr Float kDrift{0x3DCCCCCDu}, kResolveTime{f32(9.0f)};               // 0,1 por cuadro
    static constexpr Float kShakeUp{0x3F4CCCCDu}, kShakeDown{0x3E99999Au};             // 0,8 y 0,3
    static constexpr Float kSlowMotion{0x3ECCCCCDu};                                   // 0,4
    static constexpr Float kCoverSpeed{0x3D4CCCCDu}, kUncoverSpeed{0x3DCCCCCDu}, kLastCoverSpeed{0x3CA3D70Au};  // el velo, por cuadro: 0,05, 0,1 y 0,02

    // De la escena y de lo que cuelga de ella.
    static constexpr std::uint32_t kActorBytes = 40u, kActorObject = 32u, kSpriteRelease = 44u;
    static constexpr std::uint32_t kRootNode = 256u, kNodeTable = 16u, kHideMethod = 28u;  // de un modelo: su nodo raiz; (nodo, 1 o 0): seria esconder y mostrar, no se miro en pantalla
    static constexpr std::uint32_t kControlTable = 56u, kPressedMethod = 208u;         // de un control: si este cuadro apreto algun boton o direccion
    static constexpr std::uint32_t kSway = 92u, kBeat = 96u, kBeatLength = 100u, kSide = 104u;  // del grupo; kSide es 0 o 1
    static constexpr std::uint32_t kGroupTable = 116u, kGroupPlace = 12u, kGroupClose = 16u, kGroupClosed = 20u;
    static constexpr std::uint32_t kFadeTable = 12u, kFadeDelete = 8u, kFadeClose = 24u, kFadeClosed = 32u;  // del velo que va delante de todo

    std::uint64_t &running = c.r[s0].d[0];  // sobrevive a las llamadas

    std::uint32_t group() const { return ld32(at(escena_cinematica_combate::conjunto_sprites_escena)); }
    std::uint32_t veil() const { return ld32(at(escena_cinematica_combate::sprite_fundido)); }

    // ---- Los dos velos: un modelo armado a mano dentro de un objeto mas grande ----

    // `part` (en el objeto): su nodo raiz, el modelo y el cuerpo, uno detras del otro. `pointers`: donde guarda el objeto las direcciones del modelo y del cuerpo.
    struct VeilModel {
        std::uint32_t part, pointers, model_table, node_table, body_table, back_node, back_model, back_body;
        static constexpr std::uint32_t kModel = 28u, kBody = kModel + 288u;
        static constexpr std::uint32_t kModelTable = 276u, kNodeTable = 16u, kBodyTable = 144u, kBodyShift = 416u;  // despues de cada tabla, cuanto hay de la parte al objeto entero
    };
    void link(std::uint32_t object, const VeilModel &m) {
        const std::uint32_t node = object + m.part, model = node + VeilModel::kModel;
        st32(model + kRootNode, node);
        st32(object + m.pointers, model);
        st32(object + m.pointers + 4u, node + VeilModel::kBody);
        offset = 1u;
    }
    bool construct(std::uint32_t object, const VeilModel &m, int cycles) {
        const std::uint32_t node = object + m.part;
        return ask(cycles, fn::construct_object_clear_fields_set_table_0013EF40, m.back_node, node) &&
               ask(3, fn::model_base_construct_with_fields_00151450, m.back_model, node + VeilModel::kModel, 0) &&
               ask(3, fn::construct_00319160, m.back_body, node + VeilModel::kBody, 1);
    }
    void set_tables(std::uint32_t object, const VeilModel &m) {
        const std::uint32_t node = object + m.part;
        const std::uint32_t model = ld32(object + m.pointers);
        st32(model + VeilModel::kModelTable, m.model_table);
        st32(model + VeilModel::kModelTable + 4u, node + VeilModel::kModel - model);
        const std::uint32_t root = ld32(model + kRootNode);
        st32(root + VeilModel::kNodeTable, m.node_table);
        st32(root + VeilModel::kNodeTable + 4u, node - root);
        const std::uint32_t body = ld32(object + m.pointers + 4u);
        st32(body + VeilModel::kBodyTable, m.body_table);
        st32(body + VeilModel::kBodyShift, node + VeilModel::kBody - body);
    }
    // El velo del fondo: tapa la escena que habia detras de los luchadores.
    bool create_back_veil() {
        constexpr std::uint32_t kBytes = 832u, kFrame = 72u, kFrames = 74u, kShown = 76u, kLooping = 77u;
        constexpr VeilModel kModel{objeto_escena_con_modelo::subobjeto_desmontable, 0u, dato::tv_objeto_escena_modelo, dato::tv_objeto_escena_nodo, dato::tv_objeto_escena_cuerpo, 0x001D3234u, 0x001D3240u, 0x001D324Cu};
        if (!ask(2, fn::operator_new_00100590, 0x001D2A98u, kBytes)) return false;
        index = answer();
        const std::uint32_t object = u32(index);
        cost(c, 2);
        if (object != 0u) {
            link(object, kModel);
            if (!construct(object, kModel, 8)) return false;
            st32(object + 80u, dato::tv_objeto_escena_con_modelo);
            set_tables(object, kModel);
            st32(object + objeto_escena_con_modelo::sprite_fundido, 0u);
            if (!ask(32, fn::object_init_constants_00327F40, 0x001D32CCu, object + objeto_escena_con_modelo::paquete_gs_test)) return false;
            st16(object + kFrame, 0u);
            st16(object + kFrames, 0u);
            st8(object + kShown, 0u);
            st8(object + kLooping, 0u);
            cost(c, 5);
            if (!jump(0x001D2AA0u)) return false;
        }
        st32(at(escena_cinematica_combate::sprite_fundido), object);
        return true;
    }
    // El que va delante de todo.
    bool create_front_veil() {
        constexpr std::uint32_t kBytes = 1168u, kFade = 16u, kFadeBaseTable = 388u, kFadeBaseShift = 400u;
        constexpr VeilModel kModel{420u, 4u, dato::tv_velo_modelo, dato::tv_velo_nodo, dato::tv_velo_cuerpo, 0x001D3310u, 0x001D331Cu, 0x001D3328u};
        if (!ask(2, fn::operator_new_00100590, 0x001D2AF0u, kBytes)) return false;
        index = answer();
        const std::uint32_t object = u32(index);
        cost(c, 2);
        if (object != 0u) {
            st32(object, object + kFade);
            link(object, kModel);
            if (!ask(10, fn::construct_001B6380, 0x001D3308u, object + kFade) || !construct(object, kModel, 2)) return false;
            st32(object + kFadeTable, dato::tv_velo);
            const std::uint32_t fade = ld32(object);
            st32(fade + kFadeBaseTable, dato::tv_velo_fundido);
            st32(fade + kFadeBaseShift, object + kFade - fade);
            set_tables(object, kModel);
            cost(c, 38);
            if (!jump(0x001D2AF8u)) return false;
        }
        st32(at(escena_cinematica_combate::fundido_pantalla_232), object);
        return ask(3, fn::call_189070_then_mark_owner_001889D0, 0x001D2B04u, object);
    }

    // ---- Paso 0 ----

    bool silence_voice() {
        const std::uint64_t voice = word(ld32(at(escena_cinematica_combate::flujo_sonido_primero)));
        offset = voice;
        cost(c, 5);
        if (u32(voice) != kNoVoice) {
            if (!ask(2, fn::get_game_001363C0, 0x001D31E0u) || !ask(2, fn::get_game_001363C0, 0x001D31E8u)) return false;  // dos veces, como en el original
            const std::uint32_t player = ld32(u32(answer()) + juego::reproductor_flujos);
            cost(c, 2);
            if (i32(u32(voice)) >= 0) {
                if (!ask(7, fn::voice_handle_toggle_001CF0F0, 0x001D320Cu, ld32(player + kVoices) + kVoiceBytes * u32(voice), 1)) return false;
                cost(c, 2);
                c.r[v0].d[0] = ld16(at(escena_cinematica_combate::cantidad_actores));
                return jump(0x001D2A38u);
            }
            if (!jump(0x001D2A34u)) return false;
        }
        cost(c, 1);
        return true;
    }
    bool hide_actors() {
        const auto count = [&] { return ld16(at(escena_cinematica_combate::cantidad_actores)); };
        cost(c, 3);
        index = 0u;
        if (count() == 0u) return true;
        offset = 0u;
        cost(c, 1);
        for (;;) {
            const std::uint32_t actor = ld32(ld32(at(escena_cinematica_combate::arreglo_actores)) + u32(offset) + kActorObject);
            cost(c, 5);
            if (actor != 0u) {
                const std::uint32_t root = ld32(ld32(actor) + kRootNode);
                if (!ask(6, method(root, kNodeTable, kHideMethod), 0x001D2A74u, root, 1)) return false;
                cost(c, 1);
            }
            index = word(u32(index) + 1u);
            offset = word(u32(offset) + kActorBytes);
            cost(c, 5);
            if (u32(index) >= count()) break;
            if (!jump(0x001D2A48u)) return false;
        }
        cost(c, 1);
        return true;
    }
    bool start_back_veil() {
        constexpr std::uint32_t kVeilTable = 80u, kAttachMethod = 16u, kGameLayer = 12u;
        if (!ask(3, fn::sprite_fade_create_overlay_sprite_0015A900, 0x001D2AACu, veil())) return false;
        if (!ask(3, fn::sprite_fade_set_inset_screen_rect_0015A280, 0x001D2AB8u, veil(), reg(c, gp) - gp_::velo_escena_margen)) return false;
        if (!ask(2, fn::get_game_001363C0, 0x001D2AC0u)) return false;
        const std::uint32_t layer = ld32(u32(answer()) + kGameLayer);
        if (!ask(5, method(veil(), kVeilTable, kAttachMethod), 0x001D2AD4u, veil(), layer)) return false;
        return ask(5, fn::sprite_fade_start_with_repeat_0015A210, 0x001D2AE8u, veil(), reg(c, gp) - gp_::forcejeo_velo_paso, reg(c, gp) - gp_::forcejeo_velo_veces, 1);
    }
    bool prepare_duel() {
        constexpr std::uint32_t kScenePack = 20u, kSceneBytes = 24u, kCameraEntry = 12u;  // del archivo de la escena: su indice, sus datos y, en el indice, la animacion de la camara
        constexpr std::uint32_t kFlag = 108u, kCounter = 110u, kOtherFlag = 112u;         // del grupo
        const std::uint32_t pack = ld32(ld32(at(escena_cinematica_combate::datos_escena)));
        const std::uint32_t animation = ld32(pack + kSceneBytes) + ld32(ld32(pack + kScenePack) + kCameraEntry);
        const std::uint32_t camera = ld32(group() + grupo_sprites_combate::camara);
        cost(c, 9);
        if (camera != 0u && !ask(2, fn::camera_rig_set_animation_00158BA0, 0x001D2B30u, camera + camara::controlador, animation)) return false;
        const auto model_of = [&](std::uint32_t which) {
            const std::uint32_t fighter = ld32(at(which));
            cost(c, fighter != 0u ? 4 : 3);
            return fighter != 0u ? fighter + luchador::modelo : 0u;
        };
        const std::uint32_t rival = model_of(escena_cinematica_combate::luchador_rival), main = model_of(escena_cinematica_combate::luchador_principal);
        if (!ask(2, fn::duel_create_models_001D5D50, 0x001D2B58u, group(), main, rival)) return false;
        const std::uint32_t duel = group();
        g.write_float(duel + grupo_sprites_combate::tiempo, kDuelTime);
        g.write_float(duel + kSway, kOne);
        g.write_float(duel + kBeat, kZero);
        g.write_float(duel + kBeatLength, Float{f32(256.0f)});
        g.write_float(duel + grupo_sprites_combate::valor_objetivo, kMiddle);
        g.write_float(duel + grupo_sprites_combate::valor_suavizado, kMiddle);
        st16(duel + kFlag, 1u);
        st16(duel + kCounter, 0u);
        st16(duel + kOtherFlag, 1u);
        return ask(19, method(duel, kGroupTable, kGroupPlace), 0x001D2BA4u, duel);
    }
    bool prepare() {
        st8(at(escena_cinematica_combate::forcejeo_en_curso), 1u);
        if (!silence_voice() || !hide_actors() || !create_back_veil() || !start_back_veil() || !create_front_veil() || !prepare_duel()) return false;
        if (!play_and_keep(reg(c, gp) - gp_::forcejeo_sonido_comienzo, 0x001D2BC0u, escena_cinematica_combate::sonido_activo)) return false;
        next_step(5);
        return true;
    }

    // ---- Pasos 1 a 3 ----

    bool cover() {
        if (!start_veil(fn::object_reset_rows_update_float_diffs_and_notify_00188CB0, 0x001D2BE8u, 0x001D2C10u, kCoverSpeed)) return false;
        next_step(4);
        return true;
    }
    bool show_sprites() {
        bool covered = false;
        if (!move_veil(0x001D2C34u) || !veil_done(0x001D2C40u, covered)) return false;
        if (!covered) return true;
        if (!ask(3, fn::cutscene_create_prompt_sprites_001D01C0, 0x001D2C54u, scene, reg(c, gp) - gp_::forcejeo_sprites_modo)) return false;
        if (!for_each_sprite(kSpriteReady, 0x001D2C8Cu, 0x001D2C74u)) return false;
        if (!ask(2, fn::duel_show_001D5EB0, 0x001D2CA8u, group())) return false;
        if (!start_veil(fn::object_reset_rows_update_float_diffs_b_00188E40, 0x001D2CB0u, 0x001D2CD8u, kUncoverSpeed)) return false;
        next_step(4);
        return true;
    }
    bool uncover() {
        bool uncovered = false;
        if (!move_veil(0x001D2CFCu) || !veil_done(0x001D2D08u, uncovered)) return false;
        if (!uncovered) return true;
        if (!play_and_keep(reg(c, gp) - gp_::forcejeo_sonido_duelo, 0x001D2D2Cu, escena_cinematica_combate::manija_sonido)) return false;
        st32(at(escena_cinematica_combate::paso_intro_camara), kDuel);
        g.write_float(at(escena_cinematica_combate::tiempo_transcurrido), kZero);
        g.write_float(at(escena_cinematica_combate::progreso_intro), kZero);
        cost(c, 6);
        return true;
    }

    // ---- Paso 20: el duelo ----

    // Los dos arrancan sin fuerza y llegan a la suya en un segundo.
    bool warm_up() {
        const std::uint32_t warmth = at(escena_cinematica_combate::progreso_intro);
        const Float now = g.mul_add(g.read_float(warmth), kWarmUp, frame_time());
        const bool within = less_or_equal(c, now, kOne);
        cost(c, 15);
        g.write_float(warmth, now);
        if (within) return true;
        cost(c, 2);
        g.write_float(warmth, kOne);
        return jump(0x001D2DB0u);
    }
    bool ask_pressed(std::uint32_t control, std::uint32_t back, bool &pressed) {
        pressed = false;
        if (control != 0u) {
            if (!ask(4, method(control, kControlTable, kPressedMethod), back, control)) return false;
            pressed = (answer() & 0xFFu) != 0u;
            cost(c, 2);
        }
        cost(c, 2);
        return true;
    }
    void push_bar(bool up) {
        const std::uint32_t bar = u32(offset) + grupo_sprites_combate::valor_objetivo;
        const Float strength{c.f[20]};
        g.write_float(bar, up ? g.mul_add(g.read_float(bar), kPush, strength) : subtract_product(g.read_float(bar), kPush, strength));
        cost(c, up ? 9 : 8);
    }
    void take_strength(std::uint32_t field) { c.f[20] = g.mul(g.read_float(at(field)), g.read_float(at(escena_cinematica_combate::progreso_intro))).bits; }
    // El primero empuja hacia 1. (El original compara kSide consigo mismo para elegir hacia donde: siempre da lo mismo.)
    bool first_pushes() {
        bool pressed = false;
        offset = word(group());
        index = word(group() + kSide);
        take_strength(escena_cinematica_combate::fuerza_primero);
        cost(c, 8);
        if (!ask_pressed(ld32(at(escena_cinematica_combate::objeto_externo_primero)), 0x001D2DE0u, pressed)) return false;
        if (!pressed) return jump(0x001D2E38u);
        leave_in_v1(c, word(ld32(u32(index))));
        cost(c, 2);
        if (!jump(0x001D2DE8u)) return false;
        cost(c, 3);
        push_bar(true);
        return true;
    }
    // El segundo, hacia 0: iria hacia 1 solo si kSide cambiara mientras se le pregunta al control.
    bool second_pushes() {
        bool pressed = false;
        offset = word(group());
        index = word(ld32(u32(offset) + kSide)) ^ 1u;
        take_strength(escena_cinematica_combate::fuerza_segundo);
        cost(c, 9);
        if (!ask_pressed(ld32(at(escena_cinematica_combate::objeto_externo_segundo)), 0x001D2E6Cu, pressed)) return false;
        if (!pressed) return jump(0x001D2EC0u);
        const std::uint64_t side = word(ld32(u32(offset) + kSide));
        c.r[v0].d[0] = side;
        cost(c, 2);
        if (!jump(0x001D2E74u)) return false;
        cost(c, 2);
        push_bar(side == index);
        return true;
    }
    bool duel() {
        if (!blink_prompt(2, 1, 0x001D33C8u, 0x001D2D74u) || !warm_up() || !first_pushes() || !second_pushes()) return false;
        if (!ask(2, fn::duel_update_001D6720, 0x001D2EC8u, group())) return false;
        cost(c, 2);
        if (answer() == 0u) next_step(4);
        return true;
    }

    // ---- Pasos 21 y 22 ----

    // Mientras la barra esta entre las dos puntas sube sola; si el duelo la dejo pasada de alguna, sigue de largo.
    bool decide() {
        const std::uint32_t bar = group() + grupo_sprites_combate::valor_objetivo;
        const Float value = g.read_float(bar);
        leave_in_f0(c, kZero);
        const bool below = less(c, value, kZero);
        cost(c, 6);
        if (!below) {
            leave_in_f0(c, kOne);
            const bool within = less_or_equal(c, value, kOne);
            cost(c, 6);
            if (within) {
                g.write_float(bar, g.add(value, kDrift));
                if (!ask(8, fn::duel_follow_bar_001D64B0, 0x001D2F30u, group())) return false;
                cost(c, 2);
                return true;
            }
        }
        cost(c, 3);
        if (ld32(at(escena_cinematica_combate::banco_sonido_208)) != 0u && !play_sound(reg(c, gp) - gp_::forcejeo_sonido_definido, 0x001D3418u)) return false;
        g.write_float(at(escena_cinematica_combate::tiempo_transcurrido), kZero);
        g.write_float(at(escena_cinematica_combate::velocidad_temblor), kZero);
        next_step(6);
        return jump(0x001D31CCu);
    }
    // Sube y baja lo que mira la camara: la velocidad salta para un lado cuando se acaba y se gasta para el otro.
    bool shake_camera() {
        constexpr std::uint32_t kTarget = camara::controlador + controlador_camara::objetivo;
        const std::uint32_t speed_at = at(escena_cinematica_combate::velocidad_temblor), y = frame + kEye + 4u;
        const auto camera = [&] { return ld32(at(escena_cinematica_combate::camara_combate)); };
        g.copy128(camera() + kTarget, frame + kEye, v0);
        const Float speed = g.read_float(speed_at);
        const bool spent = less_or_equal(c, speed, kZero);
        cost(c, 8);
        const Float now = spent ? g.add(speed, kShakeUp) : g.sub(speed, kShakeDown);
        g.write_float(y, spent ? g.mul_add(g.read_float(y), now, frame_time()) : subtract_product(g.read_float(y), now, frame_time()));
        cost(c, spent ? 13 : 11);
        g.write_float(speed_at, now);
        g.copy128(frame + kEye, camera() + kTarget, v1);
        if (!ask(6, fn::camera_rig_look_at_001597F0, 0x001D3018u, camera() + camara::controlador)) return false;
        cost(c, 2);
        return true;
    }
    bool resolve() {
        const std::uint32_t clock = at(escena_cinematica_combate::tiempo_transcurrido);
        const Float step = frame_time();
        g.write_float(clock, g.add(g.read_float(clock), step));
        g.write_float(frame + kFullStep, step);
        if (!ask(11, fn::duel_play_ending_001D62F0, 0x001D2F64u, group(), frame + kFullStep)) return false;
        const bool more = less(c, g.read_float(clock), kResolveTime);
        cost(c, 7);
        if (more) return shake_camera();
        if (!start_veil(fn::object_reset_rows_update_float_diffs_and_notify_00188CB0, 0x001D3438u, 0x001D3460u, kLastCoverSpeed)) return false;
        next_step(4);
        return jump(0x001D31CCu);
    }

    // ---- Pasos 23 a 25 ----

    // El golpe sigue en camara lenta, cada vez mas lenta cuanto mas tapa el velo.
    bool cover_again(bool &covered) {
        constexpr std::uint32_t kVeilNode = 8u, kVeilColour = 192u, kNodeOwner = 8u, kRefresh = 36u;  // del velo del fondo
        if (!move_veil(0x001D3034u)) return false;
        const Float open = g.sub(kOne, g.read_float(ld32(front_veil())));
        g.write_float(frame + kSlowStep, g.mul(g.mul(kSlowMotion, open), frame_time()));
        if (!ask(17, fn::duel_play_ending_001D62F0, 0x001D3078u, group(), frame + kSlowStep)) return false;
        if (!veil_done(0x001D3084u, covered)) return false;
        if (!covered) return true;
        if (!ask(3, fn::sprite_fade_set_inset_screen_rect_0015A280, 0x001D3098u, veil(), reg(c, gp) - gp_::forcejeo_velo_margen_final)) return false;
        offset = word(veil());
        if (!ask(5, fn::set_float_at_12_0015F010, 0x001D30ACu, ld32(u32(offset) + kVeilNode) + kVeilColour, Float{ld32(reg(c, gp) - gp_::forcejeo_velo_opacidad)})) return false;
        const std::uint32_t node = ld32(u32(offset) + kVeilNode);
        if (!ask(5, method(node, kNodeOwner, kRefresh), 0x001D30C0u, node)) return false;
        const std::uint32_t root = ld32(ld32(veil()) + kRootNode);
        if (!ask(7, method(root, kNodeTable, kHideMethod), 0x001D30DCu, root, 0)) return false;
        if (!ask(5, method(front_veil(), kFadeTable, kFadeClose), 0x001D30F0u, front_veil())) return false;
        if (!ask(5, method(group(), kGroupTable, kGroupClose), 0x001D3104u, group())) return false;
        if (!for_each_sprite(kSpriteRelease, 0x001D313Cu, 0x001D3124u)) return false;
        next_step(3);
        return true;
    }
    bool release() {
        if (!ask(5, method(group(), kGroupTable, kGroupClosed), 0x001D3170u, group())) return false;
        cost(c, 2);
        if (answer() == 0u) return true;
        if (!ask(5, method(front_veil(), kFadeTable, kFadeClosed), 0x001D318Cu, front_veil())) return false;
        cost(c, 2);
        if (answer() == 0u) return true;
        if (!ask(2, fn::duel_sprites_release_001D6FB0, 0x001D319Cu, group())) return false;
        cost(c, 3);
        if (front_veil() != 0u && !ask(4, method(front_veil(), kFadeTable, kFadeDelete), 0x001D31B8u, front_veil(), 1)) return false;
        st32(at(escena_cinematica_combate::fundido_pantalla_232), 0u);
        next_step(4);
        running = 0u;
        cost(c, 1);
        return true;
    }

    // Un cuadro. Devuelve false si una llamada no volvio.
    bool run_step(std::uint32_t step) {
        bool covered = false;
        switch (step) {
        case kPrepare: cost(c, 25); return prepare();
        case kCover: cost(c, 23); return cover();
        case kShowSprites: cost(c, 21); return show_sprites();
        case kUncover: cost(c, 18); return uncover();
        case kDuel: cost(c, 15); return duel();
        case kDecide: cost(c, 12); return decide();
        case kResolve: cost(c, 9); return resolve();
        case kCoverAgain: cost(c, 6); return cover_again(covered) && (!covered || release());
        case kRelease: cost(c, 3); return release();
        case kFinished: running = 0u; cost(c, 1); return true;
        default: cost(c, 26); return true;
        }
    }
};

// combat_run_camera_intro_sequence_001D2980(a0 = escena_cinematica_combate): un cuadro del forcejeo del Big Bang Attack. Devuelve 1 mientras sigue y 0 cuando termino.
// MOD-HOOK: cuanto dura el duelo y donde empieza la barra: BigBangStruggle::kDuelTime (300 cuadros; cambiar tambien kFullTime en duel_draw_time_left_001D6BD0) y kMiddle.
// MOD-HOOK: cuanto vale apretar: BigBangStruggle::kPush por la fuerza de cada luchador (escena_cinematica_combate::fuerza_primero y fuerza_segundo). kWarmUp: lo que tardan en llegar a toda su fuerza.
// MOD-HOOK: que cuenta como apretar: el metodo 208 del control; en first_pushes y second_pushes se puede cambiar por otra cosa (un ritmo, un boton solo, la maquina).
// MOD-HOOK: el final: kResolveTime (cuanto se ve el golpe antes de tapar), kShakeUp y kShakeDown (el temblor de la camara) y kSlowMotion.
// MOD-HOOK: el velo: kCoverSpeed, kUncoverSpeed y kLastCoverSpeed. Los sonidos: dato::forcejeo_sonido_comienzo, forcejeo_sonido_duelo y forcejeo_sonido_definido.
bool combat_run_camera_intro_sequence_001D2980(Cpu &c, std::uint32_t depth) {
    const std::uint64_t scene = c.r[a0].d[0];
    BigBangStruggle struggle{{c, depth, BigBangStruggle::kFrame.open(c), c.r[s1].d[0], c.r[s3].d[0], c.r[s2].d[0], escena_cinematica_combate::paso_intro_camara}};
    st32(struggle.frame, c.f[20]);
    struggle.scene = scene;
    struggle.running = 1u;
    c.r[a1].d[0] = 1u;  // sobra del original: llega hasta la primera llamada
    const std::uint32_t step = ld32(struggle.at(escena_cinematica_combate::paso_intro_camara));
    leave_in_v1(c, word(step));
    cost(c, 13);
    if (!struggle.run_step(step)) return true;
    c.r[v0].d[0] = struggle.running;
    c.f[20] = ld32(struggle.frame);
    cost(c, 10);
    return BigBangStruggle::kFrame.close(c);
}

// ---- La escena de la resurreccion ----
//
// El caido aprieta botones para levantarse antes de que se le acabe el tiempo. Los pasos (escena_cinematica_combate::paso):
//
//   0 a 3    musica, texto y primera voz; tapa la pantalla con el velo, arma los dibujos y la destapa
//   10       la cuenta: cada cuadro con un boton apura la animacion de levantarse, que sola vuelve para atras. Mientras tanto le hablan y la imagen del fondo se apaga
//   11       se levanto: la animacion termina sola
//   12       espera: si se levanto, a que el velo tape (y de ahi a 20); si no, a que la animacion vuelva a 0
//   13 y 14  no se levanto: corta la musica y mueve la vista
//   20       termino
//
// La animacion (reloj_levantarse) la mueve reborn_advance_stand_up_001CFD00 con progreso_paso, que en el paso 10 es su velocidad.
struct RebornScene : SceneSteps {
    enum Step : std::uint32_t { kPrepare = 0u, kLoadVoice = 1u, kShowSprites = 2u, kUncover = 3u, kCountdown = 10u, kStandUp = 11u, kWait = 12u, kStopMusic = 13u, kMoveView = 14u, kFinished = 20u };

    static constexpr OriginalFrame kFrame{336u, 16u, 8u};
    static constexpr std::uint32_t kTurn = 160u, kTurnCopy = 224u, kTarget = 288u, kEye = 304u, kFadeAtStop = 320u, kFadeAtWait = 324u, kFadeAtStand = 328u, kAngle = 332u;  // en la pila

    // Tiempos y fuerzas; un cuadro dura 1,0 (dato::paso_tiempo_combate).
    static constexpr std::uint32_t kHopeless = 3u;                                      // con tantas resurrecciones encima ya no se puede: menos tiempo, y la animacion no pasa de kStuckAt
    static constexpr Float kLongTime{f32(900.0f)}, kShortTime{f32(450.0f)};             // cuanto dura la cuenta
    static constexpr Float kPress{0x3D4CCCCDu}, kPressHelp{0x3DCCCCCDu}, kFastest{f32(0.5f)};  // 0,05 fijo, y 0,1 por la fuerza y por la ayuda de esa vez; tope de velocidad
    static constexpr Float kUp{f32(50.0f)}, kUpEnd{f32(57.0f)}, kStuckAt{f32(40.0f)}, kSlipBack{f32(-0.0625f)};  // cuadros de la animacion: ya se levanto, empieza el velo y hasta donde llega sin esperanza
    static constexpr Float kUpSpeed{0x3DCCCCCDu};                                       // 0,1: como sigue sola
    static constexpr Float kLeastWait{f32(60.0f)}, kStopSpeed{0x3DCCCCCDu}, kViewSpeed{0x3C23D70Au};  // lo minimo que se ve el paso 1; 0,1 y 0,01 por cuadro
    static constexpr Float kCoverSpeed{0x3D4CCCCDu}, kUncoverSpeed{0x3DCCCCCDu}, kUpCoverSpeed{0x3CA3D70Au}, kDownCoverSpeed{0x3C23D70Au};  // el velo, por cuadro: 0,05, 0,1, 0,02 y 0,01
    static constexpr Float kImageOpacity{0x3F4CCCCDu}, kImageSpeed{0x3D4CCCCDu};        // 0,8 y 0,05 por cuadro: la imagen del fondo
    static constexpr Float kVoiceDrop{0x3E19999Au};                                     // 0,15: cuanto baja la voz de principio a fin de la cuenta
    static constexpr Float kRumble{f32(160.0f)}, kRumbleTime{f32(60.0f)};
    static constexpr Float kLongFade{f32(4.0f)}, kShortFade{0x3FD55555u};               // segundos en apagar la musica o la voz: 4 y 1,67
    static constexpr Float kPi{0x40490FDBu}, kHalfTurn{f32(180.0f)}, kTurnDecay{f32(10.0f)};

    // Archivos, voces y sonidos.
    static constexpr std::uint32_t kMusic = 323u, kFallenVoice = 31u, kUpVoice = 32u, kSoundFade = 250u;
    static constexpr std::uint32_t kButtons = 0xF0F0u;                                  // las cuatro direcciones y los cuatro botones, sin L ni R
    static constexpr std::uint32_t kPhrases = 4u;                                       // frases sueltas de cada uno, para la cuenta

    // De la escena y de lo que cuelga de ella.
    static constexpr std::uint32_t kEmpty = 56u, kTurningPart = 160u, kPartObject = 32u, kPartNode = 4u;  // kEmpty y de que es la parte que gira: no se sabe
    static constexpr std::uint32_t kSpeaker = 1088u;                                    // del luchador: quien le habla (0, 1 u otro)
    static constexpr std::uint32_t kImage = 8u, kImageTable = 16u, kImagePlace = 20u;   // de los datos de la escena
    static constexpr std::uint32_t kColour = 192u, kNodeTable = 8u, kRefresh = 36u;     // del dibujo de esa imagen
    static constexpr std::uint32_t kStreamFile = 32u;                                   // de una voz del reproductor: que archivo suena
    static constexpr std::uint32_t kControlTable = 56u, kPressedMethod = 212u, kRumbleMethod = 220u;
    static constexpr std::uint32_t kAnimateMethod = 388u, kCloseTextMethod = 376u;

    // Sobreviven a las llamadas en todos los pasos.
    std::uint64_t &running = c.r[s5].d[0], &control = c.r[s3].d[0], &help = c.r[s7].d[0];

    std::uint32_t fallen() const { return ld32(at(escena_cinematica_combate::luchador_principal)); }
    std::uint32_t window() const { return ld32(at(escena_cinematica_combate::ventana_texto_216)); }
    std::uint32_t player() const { return ld32(u32(answer()) + juego::reproductor_flujos); }  // despues de get_game_001363C0
    static std::uint32_t stream(std::uint64_t player, std::uint64_t voice) { return ld32(u32(player) + kVoices) + kVoiceBytes * u32(voice); }
    Float value(std::uint32_t field) const { return g.read_float(at(field)); }
    void set(std::uint32_t field, Float v) { g.write_float(at(field), v); }
    void go_to(Step step) { st32(at(escena_cinematica_combate::paso), step); }

    // El original pide el juego dos veces seguidas cada vez que busca el reproductor.
    bool ask_game_twice(int cycles, std::uint32_t back_first, std::uint32_t back_second) {
        return ask(cycles, fn::get_game_001363C0, back_first) && ask(2, fn::get_game_001363C0, back_second);
    }
    struct StreamBacks { std::uint32_t game_first, game_second, volume, fade; };
    // Pone a volumen entero la musica o la voz de `field`, que ya estaba cargada. `voice` y `who`: los dos registros donde el original guarda la voz y el reproductor.
    bool let_it_sound(int cycles, std::uint32_t field, std::uint32_t set_volume, std::uint64_t &voice, std::uint64_t &who, const StreamBacks &backs) {
        voice = word(ld32(at(field)));
        if (!ask_game_twice(cycles, backs.game_first, backs.game_second)) return false;
        who = word(player());
        cost(c, 2);
        if (i32(u32(voice)) < 0) return true;
        return ask(5, set_volume, backs.volume, who, voice, kOne) && ask(8, fn::stream_fade_001CF5B0, backs.fade, stream(who, voice), 0, kZero);
    }
    // Apaga de a poco la de `field` y la olvida. `resume`: donde sigue el original despues de apagarla, si ahi puede cortar.
    bool fade_out(int cycles, std::uint32_t field, Float seconds, std::uint32_t seconds_at, const StreamBacks &backs, std::uint32_t resume) {
        std::uint64_t &voice = c.r[s0].d[0];
        g.write_float(frame + seconds_at, seconds);
        voice = word(ld32(at(field)));
        if (!ask_game_twice(cycles, backs.game_first, backs.game_second)) return false;
        const std::uint32_t who = player();
        cost(c, 2);
        const bool sounding = i32(u32(voice)) >= 0;
        if (sounding && !ask(7, fn::update_fade_001CF3B0, backs.fade, stream(who, voice), frame + seconds_at)) return false;
        c.r[v0].d[0] = word(kNoVoice);
        if (resume != 0u) {
            cost(c, sounding ? 2 : 1);
            if (sounding && !jump(resume)) return false;
        }
        st32(at(field), kNoVoice);
        return true;
    }
    bool set_image_opacity(int cycles, Float opacity, std::uint32_t back_set, std::uint32_t back_refresh) {
        std::uint64_t &data = c.r[s0].d[0];
        data = word(ld32(at(escena_cinematica_combate::datos_escena)));
        const auto node = [&] { return ld32(ld32(u32(data) + kImage)); };
        if (!ask(cycles, fn::set_float_at_12_0015F010, back_set, node() + kColour, opacity)) return false;
        return ask(6, method(node(), kNodeTable, kRefresh), back_refresh, node());
    }
    bool image_appears(std::uint32_t resume, std::uint32_t back_set, std::uint32_t back_refresh) {
        const Float now = value(escena_cinematica_combate::progreso_paso);
        cost(c, 8);
        if (less(c, now, kImageOpacity)) {
            const Float next = g.mul_add(now, kImageSpeed, frame_time());
            const bool within = less_or_equal(c, next, kImageOpacity);
            cost(c, within ? 11 : 13);
            set(escena_cinematica_combate::progreso_paso, within ? next : kImageOpacity);
            if (!jump(resume)) return false;
        }
        return set_image_opacity(6, value(escena_cinematica_combate::progreso_paso), back_set, back_refresh);
    }

    // ---- Pasos 0 a 3 ----

    // La primera voz y su renglon de texto: una por personaje, o una de dos si no le habla ni 0 ni 1.
    struct Speech { std::uint32_t file, line; };
    bool choose_first_speech(std::uint32_t character, Speech &speech) {
        const std::uint32_t speaker = ld16(fallen() + kSpeaker);
        cost(c, 6);
        if (speaker == 1u) {
            speech = {ld32(dato::resurreccion_voces_1 + 4u * character), character + 29u};
            cost(c, 9);
        } else if (speaker == 0u) {
            speech = {ld32(dato::resurreccion_voces_0 + 4u * character), character + 1u};
            cost(c, 11);
        } else {
            if (!ask(6, fn::random_next_mt19937_001AF5B0, 0x001D0864u)) return false;
            const std::uint32_t which = u32(answer()) & 1u;
            speech = {ld32(dato::resurreccion_voces_2 + 4u * which), which + 59u};
            cost(c, 8);
        }
        return true;
    }
    bool prepare() {
        constexpr std::uint32_t kScenePack = 20u, kSceneBytes = 24u, kTextEntry = 8u;  // del archivo de la escena: su indice, sus datos y, en el indice, el texto
        std::uint64_t &file = c.r[s0].d[0], &language = c.r[s1].d[0], &who = c.r[s0].d[0];
        Speech speech{};
        if (!ask_game_twice(2, 0x001D07C8u, 0x001D07D0u) || !ask(3, fn::stream_player_play_file_001CEAA0, 0x001D07DCu, player(), kMusic)) return false;
        st32(at(escena_cinematica_combate::flujo_sonido_primero), u32(answer()));
        if (!ask(4, fn::character_base_id_with_sagittarius_as_seiya_001D8700, 0x001D07ECu, ld16(fallen() + luchador::id_personaje))) return false;
        if (!choose_first_speech(u32(answer()) & 0xFFFFu, speech)) return false;
        file = word(speech.file);
        const std::uint32_t pack = ld32(ld32(at(escena_cinematica_combate::datos_escena)));
        const std::uint32_t text = ld32(pack + kSceneBytes) + ld32(ld32(pack + kScenePack) + kTextEntry);
        if (!ask(9, fn::cutscene_open_text_001D04D0, 0x001D08A8u, scene, text, speech.line & 0xFFFFu)) return false;
        language = ld16(reg(c, gp) - gp_::idioma_voces);
        if (!ask_game_twice(2, 0x001D08B0u, 0x001D08B8u)) return false;
        const std::uint64_t wanted = file;
        who = word(player());
        if (!ask(6, fn::file_id_variant_00154200, 0x001D08D0u, wanted, dato::resurreccion_voces_por_idioma, language)) return false;
        if (!ask(3, fn::stream_player_play_file_001CEAA0, 0x001D08DCu, who, answer())) return false;
        st32(at(escena_cinematica_combate::flujo_sonido_segundo), u32(answer()));
        if (!let_it_sound(3, escena_cinematica_combate::flujo_sonido_segundo, fn::stream_player_set_volume_001CE8B0, c.r[s0].d[0], c.r[s1].d[0], {0x001D08E8u, 0x001D08F0u, 0x001D090Cu, 0x001D092Cu})) return false;

        set(escena_cinematica_combate::tiempo_transcurrido, kZero);
        st8(at(escena_cinematica_combate::forcejeo_en_curso), 0u);  // en esta escena: 1 si se levanto
        set(escena_cinematica_combate::progreso_paso, kZero);
        if (!ask(7, fn::character_apply_value_to_child_method28_001FAB80, 0x001D0948u, fallen() + luchador::modelo, kZero)) return false;
        const std::uint32_t image = ld32(ld32(at(escena_cinematica_combate::datos_escena)) + kImage);
        cost(c, 4);
        if (image != 0u && !ask(4, method(image, kImageTable, kImagePlace), 0x001D0968u, image, ld32(at(kEmpty)), 0)) return false;
        if (!set_image_opacity(6, kZero, 0x001D0980u, 0x001D0998u)) return false;
        next_step(4);
        return true;
    }
    // Espera a que la voz este cargada y a que pase un segundo.
    bool load_voice() {
        set(escena_cinematica_combate::tiempo_transcurrido, g.add(value(escena_cinematica_combate::tiempo_transcurrido), frame_time()));
        if (!ask(9, fn::character_apply_value_to_child_method28_001FAB80, 0x001D09CCu, fallen() + luchador::modelo, kZero) || !ask_game_twice(2, 0x001D09D4u, 0x001D09DCu)) return false;
        const std::uint32_t voice = ld32(at(escena_cinematica_combate::flujo_sonido_segundo));
        bool loading = false;
        cost(c, 3);
        if (i32(voice) >= 0) {
            if (!ask(6, fn::stream_state_ready_001CF190, 0x001D0A00u, stream(player(), voice))) return false;
            loading = (answer() & 0xFFu) != 0u;
        }
        cost(c, 4);
        if (loading) return true;
        const bool early = less_or_equal(c, value(escena_cinematica_combate::tiempo_transcurrido), kLeastWait);
        cost(c, 7);
        if (early) return true;
        if (!start_veil(fn::object_reset_rows_update_float_diffs_and_notify_00188CB0, 0x001D0A3Cu, 0x001D0A64u, kCoverSpeed)) return false;
        set(escena_cinematica_combate::tiempo_transcurrido, kZero);
        next_step(5);
        return true;
    }
    bool show_sprites() {
        bool covered = false;
        if (!ask(4, fn::character_apply_value_to_child_method28_001FAB80, 0x001D0A88u, fallen() + luchador::modelo, kZero)) return false;
        if (!move_veil(0x001D0A9Cu) || !veil_done(0x001D0AA8u, covered)) return false;
        if (covered) {
            if (!let_it_sound(2, escena_cinematica_combate::flujo_sonido_primero, fn::stream_set_volume_scaled_001CE930, c.r[s0].d[0], c.r[s1].d[0], {0x001D13C8u, 0x001D13D0u, 0x001D13ECu, 0x001D140Cu})) return false;
            if (!start_veil(fn::object_reset_rows_update_float_diffs_b_00188E40, 0x001D1414u, 0x001D143Cu, kUncoverSpeed)) return false;
            if (!ask(3, fn::cutscene_create_prompt_sprites_001D01C0, 0x001D1448u, scene, reg(c, gp) - gp_::resurreccion_sprites_modo)) return false;
            if (!for_each_sprite(kSpriteReady, 0x001D1480u, 0x001D1468u, 1)) return false;
            next_step(4);
            if (!jump(0x001D0AB0u)) return false;
        }
        if (!image_appears(0x001D0AD0u, 0x001D0AE8u, 0x001D0B00u)) return false;
        cost(c, 2);
        return true;
    }
    bool uncover() {
        bool uncovered = false;
        if (!image_appears(0x001D0B28u, 0x001D0B40u, 0x001D0B58u) || !move_veil(0x001D0B6Cu) || !veil_done(0x001D0B78u, uncovered)) return false;
        if (!uncovered) return true;
        set(escena_cinematica_combate::tiempo_resurreccion, kZero);
        const bool hopeless = ld16(fallen() + luchador::veces_resucitado) >= kHopeless;
        cost(c, hopeless ? 8 : 9);
        set(escena_cinematica_combate::duracion_resurreccion, hopeless ? kShortTime : kLongTime);
        set(escena_cinematica_combate::progreso_paso, kZero);
        cost(c, 1);
        if (!play_and_keep(reg(c, gp) - gp_::resurreccion_sonido_cuenta, 0x001D0BCCu, escena_cinematica_combate::manija_sonido)) return false;
        if (!ask(4, fn::fighter_play_voice_002A7080, 0x001D0BE8u, fallen(), kFallenVoice)) return false;
        go_to(kCountdown);
        cost(c, 2);
        return countdown();
    }

    // ---- Paso 10: la cuenta ----

    bool voice_finished(bool &finished) {
        const std::uint32_t voice = ld32(at(escena_cinematica_combate::flujo_sonido_segundo));
        finished = true;
        cost(c, 3);
        if (i32(voice) >= 0) {
            if (!ask(6, fn::stream_voice_release_if_finished_001CF210, 0x001D0C78u, stream(player(), voice))) return false;
            finished = (answer() & 0xFFu) != 0u;
        }
        cost(c, 4);
        return true;
    }
    // Cuando termina la frase que sonaba, otra al azar de las cuatro; si sale la misma, la que sigue.
    bool keep_talking() {
        std::uint64_t &phrases = c.r[s0].d[0], &line = c.r[s1].d[0], &which = c.r[s2].d[0], &playing = c.r[s6].d[0], &language = c.r[s6].d[0], &who = c.r[s2].d[0];
        phrases = word(ld32(at(escena_cinematica_combate::flujo_sonido_segundo)));
        if (!ask_game_twice(2, 0x001D0C1Cu, 0x001D0C24u)) return false;
        playing = word(ld32(stream(player(), phrases) + kStreamFile));
        if (!ask(8, fn::random_next_mt19937_001AF5B0, 0x001D0C44u)) return false;
        which = answer() & (kPhrases - 1u);
        bool finished = false;
        if (!ask_game_twice(2, 0x001D0C4Cu, 0x001D0C54u) || !voice_finished(finished)) return false;
        if (!finished) return true;

        constexpr std::uint32_t kOtherLines = 57u;  // 57 y 58, y de ahi salta a 61 y 62
        const std::uint32_t speaker = ld16(fallen() + kSpeaker);
        phrases = speaker == 1u ? dato::resurreccion_frases_1 : speaker == 0u ? dato::resurreccion_frases_0 : dato::resurreccion_frases_2;
        line = speaker == 1u ? 53u : speaker == 0u ? 25u : kOtherLines;
        cost(c, speaker == 1u ? 9 : 11);
        const auto phrase = [&] { return ld32(u32(phrases) + 4u * u32(which)); };
        if (!ask(8, fn::file_id_variant_00154200, 0x001D0CFCu, phrase(), dato::resurreccion_voces_por_idioma, ld16(reg(c, gp) - gp_::idioma_voces))) return false;
        cost(c, 2);
        if (playing == answer()) {
            which = (which + 1u) & (kPhrases - 1u);
            cost(c, 4);
        }
        cost(c, 4);
        bool skips = false;
        if (which < 2u) {
            if (!jump(0x001D0D30u)) return false;
        } else {
            c.r[a0].d[0] = line;
            leave_in_v1(c, which);
            cost(c, 2);
            if (!jump(0x001D0D14u)) return false;
            skips = line == kOtherLines;
            cost(c, 3);
        }
        line = skips ? 61u + (which & 1u) : line + which;
        cost(c, skips ? 4 : 2);

        language = ld16(reg(c, gp) - gp_::idioma_voces);
        if (!ask_game_twice(2, 0x001D0D40u, 0x001D0D48u)) return false;
        const std::uint32_t file = phrase();
        who = word(player());
        if (!ask(9, fn::file_id_variant_00154200, 0x001D0D6Cu, file, dato::resurreccion_voces_por_idioma, language)) return false;
        if (!ask(3, fn::stream_player_play_file_001CEAA0, 0x001D0D78u, who, answer())) return false;
        st32(at(escena_cinematica_combate::flujo_sonido_segundo), u32(answer()));
        if (!ask(5, fn::text_window_show_line_00142380, 0x001D0D8Cu, window(), line, 1) || !ask(2, fn::set_short_at_604_to_6000_00140900, 0x001D0D94u, window())) return false;
        return let_it_sound(2, escena_cinematica_combate::flujo_sonido_segundo, fn::stream_player_set_volume_001CE8B0, c.r[s1].d[0], c.r[s0].d[0], {0x001D0D9Cu, 0x001D0DA4u, 0x001D0DC0u, 0x001D0DE0u});
    }
    // El decimal como entero sin signo de 8 bits.
    std::uint32_t to_byte(Float v) {
        constexpr Float kTwoTo31{0x4F000000u};
        const bool big = less_or_equal(c, kTwoTo31, v);
        cost(c, big ? 7 : 4);
        return fp::cvt_w_s(big ? fp::ee::sub(c.fcr31, v.bits, kTwoTo31.bits) : v.bits) & 0xFFu;
    }
    // Vibra mas cuanto mas rapido se levanta.
    std::uint32_t rumble() { return to_byte(g.mul(kRumble, g.div(value(escena_cinematica_combate::progreso_paso), kFastest))); }
    // Si este cuadro apreto algun boton o direccion, y la vibracion de su mando. Sin control propio, el primer mando.
    bool read_buttons(std::uint64_t &pressed) {
        Float fastest = kFastest;
        cost(c, 2);
        if (control != 0u) {
            if (!ask(4, method(u32(control), kControlTable, kPressedMethod), 0x001D0E7Cu, control)) return false;
            pressed = answer() & 0xFFu;
            c.f[20] = fastest.bits;
            cost(c, 14);
            const std::uint32_t strength = rumble();
            return ask(6, method(u32(control), kControlTable, kRumbleMethod), 0x001D0EF8u, control, strength, kRumbleTime);
        }
        if (!ask(2, fn::get_pads_00135C90, 0x001D1530u) || !ask(3, fn::pad_get_pressed_0013B180, 0x001D153Cu, answer(), 0)) return false;
        pressed = (answer() & kButtons) != 0u ? 1u : 0u;
        c.f[20] = fastest.bits;
        if (!ask(6, fn::get_pads_00135C90, 0x001D1554u) || !ask(3, fn::pad_get_port_state_0013B240, 0x001D1560u, answer(), 0)) return false;
        const std::uint64_t port = answer();
        cost(c, 13);
        const std::uint32_t strength = rumble();
        if (!ask(5, fn::call_329470_by_flag_0013B880, 0x001D15D4u, port, strength, kRumbleTime)) return false;
        cost(c, 2);
        return jump(0x001D0EF8u);
    }
    // Apretar le da velocidad a la animacion. Con kHopeless resurrecciones encima, al pasar de kStuckAt siempre se resbala.
    bool press(std::uint64_t &pressed, std::uint32_t times) {
        const std::uint32_t speed = escena_cinematica_combate::progreso_paso;
        cost(c, 5);
        if (times >= kHopeless) {
            const bool stuck = !less_or_equal(c, value(escena_cinematica_combate::reloj_levantarse), kStuckAt);
            cost(c, 7);
            if (stuck) {
                pressed = 0u;
                set(speed, kSlipBack);
                set(escena_cinematica_combate::reloj_levantarse, kStuckAt);
                cost(c, 4);
            }
        }
        cost(c, 2);
        if (pressed != 0u) {
            const Float push = g.mul(kPressHelp, g.read_float(help));
            set(speed, g.add(value(speed), kPress));
            set(speed, g.mul_add(value(speed), value(escena_cinematica_combate::fuerza_primero), push));
            cost(c, 19);
            if (!jump(0x001D0F64u)) return false;
        }
        const bool within = less_or_equal(c, value(speed), kFastest);
        cost(c, 4);
        if (within) return true;
        set(speed, kFastest);
        cost(c, 2);
        return jump(0x001D0F74u);
    }
    bool stands_up() {
        set(escena_cinematica_combate::progreso_paso, kUpSpeed);
        if (!ask(6, fn::fighter_play_voice_002A7080, 0x001D166Cu, fallen(), kUpVoice)) return false;
        cost(c, 3);
        if (ld32(at(escena_cinematica_combate::banco_sonido_208)) != 0u && !play_sound(reg(c, gp) - gp_::resurreccion_sonido_se_levanta, 0x001D1688u)) return false;
        go_to(kStandUp);
        cost(c, 3);
        return jump(0x001D1314u);
    }
    bool countdown() {
        std::uint64_t &pressed = c.r[s0].d[0], &times = c.r[s1].d[0];
        const Float spent = g.div(value(escena_cinematica_combate::tiempo_resurreccion), value(escena_cinematica_combate::duracion_resurreccion));
        c.f[20] = spent.bits;
        cost(c, 9);
        if (ld32(at(escena_cinematica_combate::flujo_sonido_segundo)) != kNoVoice) {
            if (!keep_talking() || !ask_game_twice(2, 0x001D0DE8u, 0x001D0DF0u)) return false;
            if (!ask(11, fn::stream_player_set_volume_001CE8B0, 0x001D0E1Cu, player(), ld32(at(escena_cinematica_combate::flujo_sonido_segundo)), subtract_product(kOne, kVoiceDrop, spent))) return false;
        }
        if (!set_image_opacity(12, subtract_product(kImageOpacity, kImageOpacity, spent), 0x001D0E4Cu, 0x001D0E64u) || !read_buttons(pressed)) return false;
        if (!blink_prompt(3, 0, 0x001D15E8u, 0x001D0F1Cu)) return false;
        times = ld16(fallen() + luchador::veces_resucitado);
        if (!press(pressed, u32(times))) return false;
        set(escena_cinematica_combate::tiempo_resurreccion, g.add(value(escena_cinematica_combate::tiempo_resurreccion), frame_time()));
        if (!ask(7, fn::reborn_advance_stand_up_001CFD00, 0x001D0F90u, scene)) return false;
        const bool up = !less_or_equal(c, value(escena_cinematica_combate::reloj_levantarse), kUp);
        cost(c, 7);
        if (up) {
            cost(c, 3);
            if (times < kHopeless) return stands_up();
            if (!jump(0x001D0FACu)) return false;
        }
        const bool time_left = less(c, value(escena_cinematica_combate::tiempo_resurreccion), value(escena_cinematica_combate::duracion_resurreccion));
        cost(c, 5);
        if (time_left) return true;
        st16(at(escena_cinematica_combate::contador_cuadro_sprite), 0u);
        if (!ask(4, fn::cutscene_next_prompt_frame_001CFF90, 0x001D0FD0u, scene, 0)) return false;
        set(escena_cinematica_combate::progreso_paso, kZero);
        go_to(kWait);
        cost(c, 4);
        return true;
    }

    // ---- Pasos 11 a 20 ----

    bool stand_up() {
        if (!ask(2, fn::reborn_advance_stand_up_001CFD00, 0x001D0FE8u, scene)) return false;
        if (!ask(6, method(fallen(), luchador::tabla_virtual, kAnimateMethod), 0x001D1000u, fallen(), frame_time())) return false;
        const bool early = less_or_equal(c, value(escena_cinematica_combate::reloj_levantarse), kUpEnd);
        cost(c, 7);
        if (early) return true;
        if (!start_veil(fn::object_reset_rows_update_float_diffs_and_notify_00188CB0, 0x001D1024u, 0x001D104Cu, kUpCoverSpeed)) return false;
        if (!fade_out(4, escena_cinematica_combate::flujo_sonido_primero, kLongFade, kFadeAtStand, {0x001D105Cu, 0x001D1064u, 0u, 0x001D16B0u}, 0x001D1070u)) return false;
        next_step(5);
        return true;
    }
    bool wait() {
        if (!move_veil(0x001D1098u) || !ask(2, fn::reborn_advance_stand_up_001CFD00, 0x001D10A0u, scene)) return false;
        bool revived = false;
        cost(c, 4);
        if (ld8(fallen() + luchador::animacion_terminada) != 0u) {
            if (!veil_done(0x001D16C4u, revived)) return false;
            if (revived) {
                st8(at(escena_cinematica_combate::forcejeo_en_curso), 1u);
                go_to(kFinished);
                cost(c, 5);
            }
            if (!jump(revived ? 0x001D1104u : 0x001D10B0u)) return false;
        }
        if (!revived) {
            const bool down = less_or_equal(c, value(escena_cinematica_combate::reloj_levantarse), kZero);
            cost(c, 6);
            if (down) {
                if (!start_veil(fn::screen_fade_start_00188F20, 0x001D10D0u, 0x001D10F8u, kDownCoverSpeed)) return false;
                next_step(3);
            }
        }
        cost(c, 4);
        if (ld32(at(escena_cinematica_combate::paso)) == kWait) return true;
        if (!fade_out(5, escena_cinematica_combate::flujo_sonido_segundo, kShortFade, kFadeAtWait, {0x001D1128u, 0x001D1130u, 0u, 0x001D1154u}, 0u)) return false;
        if (!ask(7, method(window(), ventana_de_dialogo::tabla_virtual, kCloseTextMethod), 0x001D1170u, window())) return false;
        cost(c, 2);
        return true;
    }
    // Suma `speed` por cuadro al avance del paso; `done`, si llego a 1.
    bool advance(Float speed) {
        const Float now = g.mul_add(value(escena_cinematica_combate::progreso_paso), speed, frame_time());
        const bool more = less(c, now, kOne);
        cost(c, 15);
        set(escena_cinematica_combate::progreso_paso, now);
        return !more;
    }
    bool stop_music() {
        if (!move_veil(0x001D118Cu)) return false;
        if (!advance(kStopSpeed)) return true;
        set(escena_cinematica_combate::progreso_paso, kZero);
        if (!fade_out(6, escena_cinematica_combate::flujo_sonido_primero, kShortFade, kFadeAtStop, {0x001D11E0u, 0x001D11E8u, 0u, 0x001D16FCu}, 0x001D11F4u)) return false;
        next_step(5);
        return true;
    }
    // La camara queda en el origen y lo que mira va de (1, 0, 0) a (0, -seno, 0). No se miro en pantalla hacia donde se ve.
    bool move_view() {
        const auto progress = [&] { return value(escena_cinematica_combate::progreso_paso); };
        if (!move_veil(0x001D121Cu) || !ask(6, fn::libm_sinf_0011D110, 0x001D1234u, g.mul(kPi, progress()))) return false;
        const Float dip = negated(Float{c.f[0]});
        const std::uint32_t rig = ld32(at(escena_cinematica_combate::camara_escena)) + camara::controlador;
        const auto vector = [&](std::uint32_t to, Float x, Float y, Float z) {
            const Float all[] = {x, y, z, kOne};
            for (std::uint32_t i = 0u; i < 4u; ++i) g.write_float(frame + to + 4u * i, all[i]);
        };
        const auto between = [&](Float from, Float to) { return g.mul_add(from, progress(), g.sub(to, from)); };
        vector(kEye, kZero, kZero, kZero);
        const Float x = between(kOne, kZero), y = between(kZero, dip), z = between(kZero, kZero);
        vector(kTarget, x, y, z);
        g.copy128(frame + kEye, rig + controlador_camara::ojo, v0);
        g.copy128(frame + kTarget, rig + controlador_camara::objetivo, v0);
        g.write_float(rig + controlador_camara::giro, kZero);
        if (!ask(30, fn::camera_rig_look_at_001597F0, 0x001D12ACu, rig)) return false;
        if (!advance(kViewSpeed)) return true;
        if (!ask(3, fn::scene_cast_reset_fighters_per_entry_001B77F0, 0x001D12F4u, ld32(at(escena_cinematica_combate::reparto_escena)), ld32(at(escena_cinematica_combate::vista_camara_combate)))) return false;
        go_to(kFinished);
        cost(c, 3);
        return true;
    }
    bool finish() {
        const std::uint32_t handle = ld16(at(escena_cinematica_combate::manija_sonido));
        cost(c, 4);
        if (handle != kNoSound) {
            if (!ask(3, fn::stop_entry_001CC730, 0x001D1710u, ld32(at(escena_cinematica_combate::banco_sonido_208)), handle, kSoundFade)) return false;
            st16(at(escena_cinematica_combate::manija_sonido), u16(kNoSound));
            cost(c, 3);
            if (!jump(0x001D1310u)) return false;
        }
        running = 0u;
        cost(c, 1);
        return true;
    }

    // Un cuadro. Devuelve false si una llamada no volvio.
    bool run_step(std::uint32_t step) {
        switch (step) {
        case kFinished: cost(c, 6); return finish();
        case kMoveView: cost(c, 9); return move_view();
        case kStopMusic: cost(c, 12); return stop_music();
        case kWait: cost(c, 15); return wait();
        case kStandUp: cost(c, 18); return stand_up();
        case kCountdown: cost(c, 21); return countdown();
        case kUncover: cost(c, 24); return uncover();
        case kShowSprites: cost(c, 27); return show_sprites();
        case kLoadVoice: cost(c, 29); return load_voice();
        case kPrepare: cost(c, 31); return prepare();
        default: cost(c, 32); return true;
        }
    }
    // En todos los pasos gira una parte de la escena: un poco siempre y mas cuando lo empujan; el empuje se gasta un decimo por cuadro.
    bool turn_scene() {
        const std::uint32_t push_at = at(escena_cinematica_combate::empuje_giro);
        std::uint64_t &object = c.r[s0].d[0];
        const auto radians = [&](std::uint32_t degrees) { return g.mul(kPi, g.read_float(degrees)); };
        const Float always = radians(reg(c, gp) - gp_::resurreccion_giro_fijo), pushed = radians(reg(c, gp) - gp_::resurreccion_giro_empujado);
        const Float base = g.div(always, kHalfTurn), extra = g.div(pushed, kHalfTurn);
        g.write_float(frame + kAngle, g.mul_add(base, g.read_float(push_at), extra));
        if (!ask(19, fn::mat4_set_identity_cached_00137DB0, 0x001D1360u, frame + kTurn)) return false;
        if (!ask(3, fn::mat4_pre_rotate_a_00137D00, 0x001D136Cu, frame + kTurn, frame + kAngle) || !ask(3, fn::mat4_copy_00137CA0, 0x001D1378u, frame + kTurnCopy, answer())) return false;
        object = word(ld32(ld32(at(kTurningPart)) + kPartObject));
        const auto node = [&] { return ld32(u32(object) + kPartNode); };
        if (!ask(4, fn::node_tree_mark_dirty_bit_recursive_003189D0, 0x001D1388u, node())) return false;
        if (!ask(4, fn::multiply_matrices_with_interrupts_off_001063A0, 0x001D1398u, node(), node(), frame + kTurnCopy)) return false;
        const Float push = g.read_float(push_at);
        leave_in_f0(c, kZero);
        cost(c, 6);
        if (less_or_equal(c, push, kZero)) return true;
        const Float left = g.sub(push, g.div(push, kTurnDecay));
        g.write_float(push_at, left);
        leave_in_f0(c, left);
        cost(c, 8);
        return jump(0x001D13B0u);
    }
};

// scene_reborn_run_sequence_001D0700(a0 = escena_cinematica_combate, a1 = la ayuda de esta vez, dato::resurreccion_ayuda_por_vez): un cuadro de la escena de la resurreccion.
// Devuelve 1 mientras sigue y 0 cuando termino; escena_cinematica_combate::forcejeo_en_curso queda en 1 si se levanto.
// MOD-HOOK: cuanto tiempo hay para levantarse: RebornScene::kLongTime y kShortTime (cuadros). kHopeless: con cuantas resurrecciones encima ya no se puede (para que siempre se pueda, un numero enorme).
// MOD-HOOK: cuanto vale cada boton: kPress y kPressHelp, por escena_cinematica_combate::fuerza_primero (sale del cosmo) y por dato::resurreccion_ayuda_por_vez. kFastest: el tope.
// MOD-HOOK: que cuenta como apretar: el metodo 212 del control, o kButtons sin control propio; en read_buttons se puede cambiar por otra cosa.
// MOD-HOOK: saltear la escena: escena_cinematica_combate::cancelada en 1 la termina en el acto (cuenta como que no se levanto, si forcejeo_en_curso esta en 0).
// MOD-HOOK: musica y voces: kMusic, kFallenVoice, kUpVoice y las tablas dato::resurreccion_voces_* y resurreccion_frases_*. El velo: kCoverSpeed, kUncoverSpeed, kUpCoverSpeed y kDownCoverSpeed.
bool scene_reborn_run_sequence_001D0700(Cpu &c, std::uint32_t depth) {
    const std::uint64_t scene = c.r[a0].d[0], help = c.r[a1].d[0];
    RebornScene reborn{{c, depth, RebornScene::kFrame.open(c), c.r[s4].d[0], c.r[s1].d[0], c.r[s0].d[0], escena_cinematica_combate::paso}};
    st32(reborn.frame, c.f[20]);
    reborn.scene = scene;
    reborn.help = help;
    cost(c, 15);
    if (ld8(reborn.at(escena_cinematica_combate::cancelada)) != 0u) {
        c.r[v0].d[0] = 0u;
        cost(c, 14);
        return RebornScene::kFrame.close(c);
    }
    reborn.control = word(ld32(reborn.at(escena_cinematica_combate::objeto_externo_segundo)));
    reborn.running = 1u;
    c.r[a1].d[0] = 1u;  // sobra del original: llega hasta la primera llamada
    if (!reborn.run_step(ld32(reborn.at(escena_cinematica_combate::paso))) || !reborn.turn_scene()) return true;
    c.r[v0].d[0] = reborn.running;
    c.f[20] = ld32(reborn.frame);
    cost(c, 14);
    return RebornScene::kFrame.close(c);
}

// ---- El festejo del ganador, visto desde el combate (fase_combate::victoria) ----

struct VictoryScene {
    static constexpr OriginalFrame kFrame{448u, 64u, 5u};
    // combate::paso en esta fase.
    static constexpr std::uint32_t kPrepare = 0u, kLoad = 1u, kUncover = 2u, kPlay = 3u, kFadeMusic = 4u, kUnload = 5u, kBackToFight = 6u;
    // Del combate: `kOwner` va al encender y apagar los equipos y la escena; `kVeil` es el velo (no es el fundido de pantalla de +128).
    static constexpr std::uint32_t kOwner = 120u, kVeil = 132u;
    static constexpr std::uint32_t kTeams = 2u, kTeamObject = 12u;  // la tabla virtual de un equipo
    // Los archivos de musica (stream_player_play_file_001CEAA0) y el fundido de cada entrada del reproductor.
    static constexpr std::uint32_t kWinMusic = 2257u, kFailMusic = 1482u, kVoiceBytes = 40u, kNoVoice = 0xFFFFFFFFu;
    // Los cuatro carteles: a que distancia de gp esta el numero de mensaje (4, 5, 6 y 7).
    static constexpr std::uint32_t kFailSign = 30844u, kPerfectSign = 30848u, kWinSign = 30852u, kPlainSign = 30856u;
    static constexpr std::uint32_t kVictoryKind = 10u;                          // tipo de escena
    static constexpr std::uint32_t kLights = 0x0048CAA0u, kLightBytes = 176u;  // las luces de cada escenario: al modelo del ganador van tres partes (+0, +48 y +112)
    static constexpr Float kBlend{f32(4.0f)}, kSafeTime{f32(10.0f)}, kShake{f32(3.0f)}, kShakeStep{f32(0.1f)};
    // La direccion de la tabla de saltos del original queda de sobra en a1. No se comprobo que los metodos no la lean, asi que se pasa igual.
    static constexpr std::uint32_t kLeftoverInA1 = 0x0046F370u;

    Cpu &c;
    std::uint32_t depth, frame;
    Guest g{&c, depth};

    // Lo que sobrevive a las llamadas (y donde lo busca la traduccion).
    std::uint64_t &self = c.r[s0].d[0];   // el combate
    std::uint64_t &one = c.r[s1].d[0];    // segun el paso: el equipo, el escenario, la barra de vida, la voz
    std::uint64_t &other = c.r[s2].d[0];  // cuantos faltan cargar, o el reproductor de flujos
    std::uint64_t &voice = c.r[s3].d[0], &voice_at = c.r[s4].d[0];

    std::uint32_t at(std::uint32_t field) const { return u32(self) + field; }
    std::uint32_t get(std::uint32_t field) const { return ld32(at(field)); }
    std::uint32_t near_gp(std::uint32_t distance) const { return reg(c, gp) - distance; }
    std::uint64_t answer() const { return c.r[v0].d[0]; }
    static std::uint32_t method(std::uint32_t object, std::uint32_t table, std::uint32_t slot) { return ld32(ld32(object + table) + slot); }

    // Todo lo que devuelve bool: false = una llamada no volvio o hubo un corte, hay que salir sin tocar nada.
    template <class... A> bool ask(int cycles, std::uint32_t target, std::uint32_t back, A... values) {
        cost(c, cycles);
        return call_game(c, depth, target, back, values...);
    }
    bool jump(std::uint32_t resume) { return !cut_point(c, resume); }  // saltos del original donde el juego puede cortar

    bool stay() {
        cost(c, 8);
        return true;
    }
    bool next_step(int cycles = 13) {
        const std::uint32_t next = ld16(at(combate::paso)) + 1u;
        leave_in_v1(c, next);
        st16(at(combate::paso), u16(next));
        cost(c, cycles);
        return true;
    }
    // El reproductor de flujos del juego: queda en `answer() + 20`.
    bool find_player(int cycles, std::uint32_t first_back, std::uint32_t second_back) {
        return ask(cycles, fn::get_game_001363C0, first_back) && ask(2, fn::get_game_001363C0, second_back);
    }
    // Llama al metodo `slot` de los dos equipos.
    template <class... A> bool call_team(int cycles, std::uint32_t slot, std::uint32_t back, A... values) {
        const std::uint32_t team = at(combate::equipos) + (u32(one) & 0xFFFFu) * kTeamBytes;
        return ask(cycles, method(team, kTeamObject, slot), back, team, values...);
    }
    bool switch_teams(std::uint32_t slot, std::uint32_t back, std::uint32_t again) {
        for (one = 0u;;) {
            if (!call_team(10, slot, back, get(kOwner))) return false;
            one = (one + 1u) & 0xFFFFu;
            cost(c, 5);
            if (one >= kTeams) return true;
            if (!jump(again)) return false;
        }
    }
    // Le pasa al modelo del ganador las luces de este escenario: con el metodo 164 al entrar y con el 168 al salir (parecen poner y sacar).
    bool light_winner(std::uint32_t slot, int first_cycles, const std::uint32_t (&backs)[3]) {
        constexpr std::uint32_t kParts[] = {0u, 48u, 112u};
        for (std::uint32_t part = 0u; part < 3u; ++part) {
            const std::uint32_t winner = get(combate::ganador), stage = ld16(u32(one) + tarea_escenario::id_escenario);
            if (!ask(part == 0u ? first_cycles : 15, method(winner, luchador::tabla_virtual_base_2, slot), backs[part], winner + luchador::modelo, kLights + stage * kLightBytes + kParts[part])) return false;
        }
        return true;
    }
    // Copia una matriz de la pila al escenario y avisa que cambio.
    bool move_stage(int cycles, std::uint32_t matrix, std::uint32_t back) {
        const std::uint32_t to = u32(one) + tarea_escenario::matriz_escenario;
        for (std::uint32_t row = 0u; row < 64u; row += 16u) g.copy128(matrix + row, to + row, v0);
        return ask(cycles, fn::node_tree_mark_dirty_bit_recursive_003189D0, back, to);
    }

    // Paso 0: esconde la barra de vida (`which`) y, si su numero estaba a la vista, lo pone en cero.
    bool hide_gauge(std::uint32_t which, std::uint32_t zero_at, std::uint32_t hide_back, std::uint32_t number_back) {
        constexpr std::uint32_t kElement = 88u, kNumber = 96u, kFlags = 66u, kShown = 2u, kNumberOff = 4u;  // de la barra
        one = word(ld32(get(combate::hud) + which));
        cost(c, 4);
        if (one == 0u) return true;
        const std::uint32_t element = ld32(u32(one) + kElement);
        cost(c, 3);
        if (element != 0u && !ask(2, fn::hud_toggle_element_flag_visibility_001C9A50, hide_back, element, 1)) return false;
        st32(frame + zero_at, 0u);
        const std::uint32_t flags = ld16(u32(one) + kFlags);
        const bool shown = (flags & kShown) != 0u, visible = shown && (flags & kNumberOff) == 0u;
        cost(c, visible ? 13 : shown ? 12 : 7);
        if (!visible) return true;
        const std::uint32_t number = ld32(u32(one) + kNumber);
        cost(c, 3);
        return number == 0u || ask(2, fn::hud_number_show_two_digits_001C96B0, number_back, number, frame + zero_at);
    }
    // Paso 0: saca los medidores y el reloj, vuelve el tiempo a la normal, apaga los equipos y tapa la pantalla.
    bool prepare() {
        constexpr std::uint32_t kZeroOne = 436u, kZeroTwo = 432u;                                  // en la pila
        constexpr std::uint32_t kSwitchOff = 40u, kClockHidden = 2u;
        constexpr std::uint32_t kPart = 8u, kPartTable = 8u, kPartMethod = 36u, kPartFloat = 192u;  // del velo
        constexpr std::uint32_t kQueue = 256u, kQueueTable = 16u, kQueueMethod = 28u;
        constexpr std::uint32_t kVeilDepth = 30776u;  // de gp
        if (!hide_gauge(hud::barra_vida_1, kZeroOne, 0x0027C6ACu, 0x0027C6F4u) || !hide_gauge(hud::barra_vida_2, kZeroTwo, 0x0027C718u, 0x0027C760u)) return false;
        if (!ask(2, fn::update_flags_of_three_children_00292140, 0x0027C768u, get(combate::hud))) return false;
        const std::uint32_t clock = ld32(get(combate::hud) + hud::reloj) + reloj_combate::banderas;
        st16(clock, u16(ld16(clock) & ~kClockHidden));
        st32(at(combate::duracion_escala_tiempo), 0u);
        st32(at(combate::escala_tiempo_pedida), 0u);
        st8(at(combate::escala_tiempo_aplicada), 0u);
        st32(at(combate::escala_tiempo), kOne.bits);
        cost(c, 11);
        if (!switch_teams(kSwitchOff, 0x0027C7BCu, 0x0027C794u)) return false;

        st8(at(combate::fin_escena_victoria), 0u);
        if (!ask(4, fn::sprite_fade_set_inset_screen_rect_0015A280, 0x0027C7E0u, get(kVeil), near_gp(gp_::margen_velo_medidor_lleno))) return false;
        one = word(get(kVeil));
        const Float veil_depth{ld32(near_gp(kVeilDepth))};
        if (!ask(5, fn::set_float_at_12_0015F010, 0x0027C7F4u, ld32(u32(one) + kPart) + kPartFloat, veil_depth)) return false;
        const std::uint32_t part = ld32(u32(one) + kPart);
        if (!ask(5, method(part, kPartTable, kPartMethod), 0x0027C808u, part)) return false;
        const std::uint32_t queue = ld32(ld32(get(kVeil)) + kQueue);
        if (!ask(7, method(queue, kQueueTable, kQueueMethod), 0x0027C824u, queue, 0)) return false;
        return next_step();
    }

    // Paso 1: donde va el ganador. Con combate::sin_entrada, el escenario se acomoda a la escena y el modelo recibe sus luces;
    // si no, se corre el escenario para que el ganador quede en el origen.
    bool place_by_table() {
        constexpr std::uint32_t kMatrix = 352u, kMethod = 164u;
        one = word(get(combate::escenario));
        cost(c, 3);
        if (one != 0u) {
            if (!ask(4, fn::scene_build_placement_matrix_002AF7A0, 0x0027C8D0u, frame + kMatrix, ld16(u32(one) + tarea_escenario::id_escenario), 0)) return false;
            if (!move_stage(10, frame + kMatrix, 0x0027C8F8u)) return false;
        }
        if (!ask(2, fn::fighter_detach_hung_objects_002A7C70, 0x0027C900u, get(combate::ganador))) return false;
        if (!light_winner(kMethod, 14, {0x0027C938u, 0x0027C974u, 0x0027C9B0u})) return false;  // sin escenario lee igual, desde la direccion 0
        cost(c, 2);
        return true;
    }
    bool centre_on_winner() {
        constexpr std::uint32_t kMinus = 256u, kMatrix = 272u, kPosition = 336u;
        one = word(get(combate::escenario));
        cost(c, 3);
        if (one != 0u) {
            g.copy128(ld32(get(combate::ganador) + luchador::puntero_nodo) + matriz_de_nodo::traslacion, frame + kPosition, v0);
            if (!ask(6, fn::mat4_set_identity_00322CE0, 0x0027C9DCu, frame + kMatrix) || !ask(2, fn::mat4_set_identity_00322CE0, 0x0027C9E4u, frame + kMatrix)) return false;
            for (std::uint32_t axis = 0u; axis < 12u; axis += 4u) g.write_float(frame + kMinus + axis, g.sub(kZero, g.read_float(frame + kPosition + axis)));
            g.write_float(frame + kMinus + 12u, kOne);
            g.copy128(frame + kMinus, frame + kMatrix + matriz_de_nodo::traslacion, v1);
            if (!move_stage(24, frame + kMatrix, 0x0027CA44u)) return false;
        }
        cost(c, 1);
        return true;
    }
    // Paso 1: la musica y el cartel, segun combate::voz_final (lo decide la partida) y si el ganador no recibio ningun golpe.
    bool celebrate() {
        const std::uint32_t kept_voice = at(combate::camara_pelea + camara_pelea::id_flujo);
        const auto sign = [&](int cycles, std::uint32_t which, std::uint32_t back) {
            return ask(cycles, fn::hud_tutorial_message_create_if_needed_001C7420, back, ld32(get(combate::hud) + hud::mensaje_tutorial), near_gp(which));
        };
        const auto play = [&](std::uint32_t music, std::uint32_t first_back, std::uint32_t second_back, std::uint32_t back) {
            if (!find_player(2, first_back, second_back) || !ask(3, fn::stream_player_play_file_001CEAA0, back, ld32(u32(answer()) + 20u), music)) return false;
            st32(kept_voice, u32(answer()));
            return true;
        };
        const bool won = ld8(at(combate::voz_final)) != 0u;
        cost(c, 3);
        if (!won) {
            if (!play(kFailMusic, 0x0027CB24u, 0x0027CB2Cu, 0x0027CB38u) || !sign(5, kFailSign, 0x0027CB4Cu)) return false;
            cost(c, 1);
        } else {
            if (!play(kWinMusic, 0x0027CAC8u, 0x0027CAD0u, 0x0027CADCu)) return false;
            const bool by_table = ld8(at(combate::sin_entrada)) != 0u;
            cost(c, 4);
            if (by_table) {
                const bool untouched = equal(c, kZero, g.read_float(get(combate::ganador) + luchador::estado_danio_acumulado));
                cost(c, 6);
                if (!sign(4, untouched ? kPerfectSign : kWinSign, untouched ? 0x0027CFF4u : 0x0027CB14u)) return false;
                cost(c, 2);
                if (untouched) {
                    if (!jump(0x0027CB4Cu)) return false;
                    cost(c, 1);
                }
            } else {
                if (!sign(4, kPlainSign, 0x0027D00Cu)) return false;
                cost(c, 2);
                if (!jump(0x0027CB4Cu)) return false;
                cost(c, 1);
            }
        }

        one = word(ld32(kept_voice));
        cost(c, 3);
        if (u32(one) != kNoVoice) {
            if (!find_player(2, 0x0027D01Cu, 0x0027D024u)) return false;
            other = word(ld32(u32(answer()) + 20u));
            cost(c, 2);
            if (i32(u32(one)) >= 0) {
                if (!ask(5, fn::stream_set_volume_scaled_001CE930, 0x0027D040u, other, one, kOne)) return false;
                if (!ask(8, fn::stream_fade_001CF5B0, 0x0027D060u, ld32(u32(other) + 4u) + u32(one) * kVoiceBytes, 0, kZero)) return false;
                leave_in_v1(c, ld16(at(combate::paso)));
                cost(c, 2);
                if (!jump(0x0027CB60u)) return false;
                return next_step(12);
            }
            if (!jump(0x0027CB5Cu)) return false;
        }
        return next_step();
    }
    // Paso 1: cuando los dos equipos terminaron de cargar, ubica al ganador, pide la escena y empieza la musica.
    bool load() {
        constexpr std::uint32_t kSide = 444u, kLoaded = 44u, kStart = 56u, kDefaultEntry = 30796u, kModeAt = 30868u;
        other = one = 0u;
        li(c, a1, kLeftoverInA1);  // llega hasta la primera llamada
        cost(c, 2);
        for (;;) {
            if (!call_team(9, kLoaded, 0x0027C860u)) return false;
            cost(c, 3);
            if ((answer() & 0xFFu) == 0u) {
                ++other;
                cost(c, 3);
            }
            ++one;
            cost(c, 5);
            if (one >= kTeams) break;
            if (!jump(0x0027C83Cu)) return false;
        }
        leave_in_v1(c, other);
        cost(c, 3);
        if (other != 0u) return stay();

        if (!ask(2, fn::fighter_prepare_for_scene_002929E0, 0x0027C8A0u, get(combate::ganador)) || !ask(2, fn::fighter_prepare_for_scene_002929E0, 0x0027C8A8u, get(combate::perdedor))) return false;
        const bool by_table = ld8(at(combate::sin_entrada)) != 0u;
        cost(c, 3);
        if (!(by_table ? place_by_table() : centre_on_winner())) return false;
        if (!ask(3, fn::object_select_entry_by_code_00155110, 0x0027CA54u, get(combate::ganador) + luchador::modelo, 0)) return false;
        if (!ask(4, fn::object_select_entry_by_code_00155110, 0x0027CA64u, get(combate::perdedor) + luchador::modelo, 0)) return false;
        const bool free_entry = ld8(at(combate::sin_entrada)) != 0u;
        cost(c, 3);
        if (!free_entry) {
            const std::uint32_t entry = ld32(near_gp(kDefaultEntry));
            st32(get(combate::escena) + escena_cinematica_combate::indice_entrada_forzado, entry);
            cost(c, 4);
            if (!jump(0x0027CA70u)) return false;
        }
        if (!ask(2, fn::get_word_at_88_002B0C20, 0x0027CA78u, get(combate::ganador))) return false;
        st32(frame + kSide, ld16(u32(answer()) + 60u));
        if (!ask(9, fn::combat_load_scene_coroutine_001D4490, 0x0027CA9Cu, get(combate::escena), frame + kSide, kVictoryKind, get(combate::ganador), get(combate::perdedor), near_gp(kModeAt))) return false;
        const std::uint32_t scene = get(combate::escena);
        if (!ask(6, method(scene, escena_cinematica_combate::tabla_virtual, kStart), 0x0027CAB4u, scene, get(kOwner), get(combate::camara))) return false;
        return celebrate();
    }

    // Paso 2: destapa la pantalla.
    bool uncover() {
        constexpr std::uint32_t kSpeed = 30792u, kSecond = 30880u;  // de gp; el segundo vale 1 y no se sabe que cuenta
        if (!ask(5, fn::sprite_fade_start_with_repeat_0015A210, 0x0027CB80u, get(kVeil), near_gp(kSpeed), near_gp(kSecond), 0)) return false;
        if (!ask(2, fn::combat_update_cutscene_and_play_events_0027F5B0, 0x0027CB88u, self)) return false;
        return next_step();
    }
    // Paso 3: hasta que terminen la escena y el cartel. Entonces avisa a la partida (combate::fin_escena_victoria).
    bool play_scene() {
        if (!ask(2, fn::combat_update_cutscene_and_play_events_0027F5B0, 0x0027CBA0u, self)) return false;
        const std::uint32_t running = u32(answer()) & 0xFFu;
        leave_in_v1(c, running);
        cost(c, 3);
        if (running != 0u) return stay();
        if (!ask(3, fn::hud_message_has_word_88_001C7690, 0x0027CBB8u, ld32(get(combate::hud) + hud::mensaje_tutorial))) return false;
        cost(c, 2);
        if (answer() != 0u) return stay();
        st8(at(combate::fin_escena_victoria), 1u);
        return next_step(15);
    }
    // Paso 4: cuando la partida apaga ese aviso, funde la musica y todas las voces, y suelta la escena.
    bool fade_music() {
        constexpr std::uint32_t kVoiceFade = 428u, kFade = 440u;                          // en la pila
        constexpr std::uint32_t kBankTable = 68u, kStopAll = 116u, kRelease = 60u;  // tablas y metodos
        const std::uint32_t waiting = ld8(at(combate::fin_escena_victoria)), kept_voice = at(combate::camara_pelea + camara_pelea::id_flujo);
        leave_in_v1(c, waiting);
        cost(c, 3);
        if (waiting != 0u) return stay();
        cost(c, 4);
        if (ld32(kept_voice) != kNoVoice) {
            st32(frame + kVoiceFade, ld32(dato::duracion_fundido_audio_un_tercio));
            one = word(ld32(kept_voice));
            if (!find_player(5, 0x0027D07Cu, 0x0027D084u)) return false;
            cost(c, 2);
            if (i32(u32(one)) >= 0) {
                const std::uint32_t player = ld32(u32(answer()) + 20u);
                if (!ask(7, fn::update_fade_001CF3B0, 0x0027D0B4u, ld32(player + 4u) + u32(one) * kVoiceBytes, frame + kVoiceFade)) return false;
                li(c, v0, kNoVoice);
                cost(c, 2);
                if (!jump(0x0027D090u)) return false;
            } else {
                cost(c, 1);
            }
            st32(kept_voice, kNoVoice);
            cost(c, 2);
            if (!jump(0x0027CBF4u)) return false;
        }
        const std::uint32_t bank = get(combate::banco_sonidos);
        cost(c, 3);
        if (bank != 0u && !ask(4, method(bank, kBankTable, kStopAll), 0x0027CC10u, bank, 1)) return false;
        st32(frame + kFade, ld32(dato::duracion_fundido_audio_un_tercio));
        if (!find_player(4, 0x0027CC20u, 0x0027CC28u)) return false;
        other = word(ld32(u32(answer()) + 20u));
        one = word(ld32(dato::cantidad_entradas_fundido));
        voice = 0u;
        cost(c, 8);
        if (i32(u32(one)) > 0) {
            voice_at = 0u;
            cost(c, 1);
            for (;;) {
                if (!ask(4, fn::update_fade_001CF3B0, 0x0027CC5Cu, ld32(u32(other) + 4u) + u32(voice_at), frame + kFade)) return false;
                voice = word(u32(voice) + 1u);
                voice_at = word(u32(voice_at) + kVoiceBytes);
                cost(c, 4);
                if (i32(u32(voice)) >= i32(u32(one))) break;
                if (!jump(0x0027CC4Cu)) return false;
            }
            cost(c, 2);
        } else {
            cost(c, 1);
        }
        const std::uint32_t scene = get(combate::escena);
        if (!ask(4, method(scene, escena_cinematica_combate::tabla_virtual, kRelease), 0x0027D0D0u, scene, get(kOwner))) return false;
        next_step(4);
        if (!jump(0x0027CFCCu)) return false;
        cost(c, 9);
        return true;
    }
    // Paso 5: espera que la escena y las voces terminen de soltarse, y la borra.
    bool unload() {
        constexpr std::uint32_t kReleased = 68u, kClear = 36u;
        std::uint32_t scene = get(combate::escena);
        if (!ask(5, method(scene, escena_cinematica_combate::tabla_virtual, kReleased), 0x0027CC88u, scene, kLeftoverInA1)) return false;
        cost(c, 2);
        if (answer() == 0u) return stay();
        if (!find_player(2, 0x0027CC98u, 0x0027CCA0u) || !ask(2, fn::entries_idle_001CE750, 0x0027CCA8u, ld32(u32(answer()) + 20u))) return false;
        cost(c, 2);
        if (answer() == 0u) return stay();
        scene = get(combate::escena);
        if (!ask(5, method(scene, escena_cinematica_combate::tabla_virtual, kClear), 0x0027CCC4u, scene)) return false;
        return next_step();
    }

    // Paso 6: cada luchador vuelve a su lugar de salida.
    bool return_to_start(std::uint32_t who, int cycles, std::uint32_t start_at, std::uint32_t side_back, std::uint32_t back) {
        if (!ask(cycles, fn::get_word_at_88_002B0C20, side_back, get(who))) return false;
        const std::uint32_t side = ld16(u32(answer()) + 60u), stage = ld16(get(combate::escenario) + tarea_escenario::id_escenario);
        if (!ask(5, fn::stage_get_fighter_start_position_002AFA30, back, frame + start_at, stage, side)) return false;
        g.copy128(frame + start_at, ld32(get(who) + luchador::puntero_nodo) + matriz_de_nodo::traslacion, v1);
        return true;
    }
    // Paso 6: el escenario vuelve al origen, con una identidad que se arma la primera vez.
    bool reset_stage() {
        constexpr std::uint32_t kMatrix = 160u;
        one = word(get(combate::escenario));
        cost(c, 3);
        if (one == 0u) return true;
        const std::uint32_t ready = near_gp(gp_::bandera_matriz_estatica_iniciada);
        cost(c, 3);
        if (ld8(ready) == 0u) {
            for (std::uint32_t i = 0u; i < 8u; ++i) st32(frame + 8u * i, i == 2u || i == 7u ? kOne.bits : 0u);  // los ocho ultimos van por la pila
            if (!ask(20, fn::set_matrix_from_sixteen_floats_00322D30, 0x0027D130u, dato::matriz_identidad_cacheada, kOne, kZero, kZero, kZero, kZero, kOne, kZero, kZero)) return false;
            st8(ready, 1u);
            cost(c, 3);
            if (!jump(0x0027CEE4u)) return false;
        }
        if (!ask(2, fn::mat4_set_identity_00322CE0, 0x0027CEECu, frame + kMatrix)) return false;
        for (std::uint32_t row = 0u; row < 64u; row += 16u) g.copy128(dato::matriz_identidad_cacheada + row, frame + kMatrix + row, v0);
        return move_stage(21, frame + kMatrix, 0x0027CF40u);
    }
    bool show_gauge(std::uint32_t which, std::uint32_t back) {
        constexpr std::uint32_t kElement = 88u;
        const std::uint32_t gauge = ld32(get(combate::hud) + which);
        cost(c, 4);
        if (gauge == 0u) return true;
        const std::uint32_t element = ld32(gauge + kElement);
        cost(c, 3);
        return element == 0u || ask(2, fn::hud_toggle_element_flag_visibility_001C9A50, back, element, 0);
    }
    // Paso 6: deja todo como para seguir peleando (sirve para la revancha) y vuelve a fase_combate::pelea.
    bool back_to_fight() {
        constexpr std::uint32_t kStart = 240u, kOtherStart = 224u, kNoMotion = 0xFFFFu, kSwitchOn = 36u, kMethod = 168u;
        const auto reset_view = [&](std::uint32_t which, std::uint32_t back) {
            const std::uint32_t camera = get(which);
            cost(c, 3);
            return camera == 0u || ask(3, fn::camera_set_half_fov_0015E490, back, camera, Float{ld32(dato::semiangulo_camara_combate)});
        };
        if (!reset_view(combate::camara_vista, 0x0027CCECu) || !reset_view(combate::camara, 0x0027CD04u)) return false;
        if (!ask(2, fn::combat_release_fighters_and_effects_0027F980, 0x0027CD0Cu, self) || !ask(2, fn::combat_create_entrance_effects_0027FA90, 0x0027CD14u, self)) return false;
        st16(get(combate::ganador) + luchador::id_movimiento_actual, u16(kNoMotion));
        if (!ask(6, fn::clear_001524E0, 0x0027CD2Cu, get(combate::ganador) + luchador::reproductor_movimiento)) return false;
        if (!ask(5, fn::fighter_enter_idle_0100_0029DE50, 0x0027CD40u, get(combate::ganador), 0, kBlend)) return false;
        if (!ask(4, fn::fighter_set_invulnerable_time_002A4B40, 0x0027CD50u, get(combate::ganador), kSafeTime)) return false;

        const bool by_table = ld8(at(combate::sin_entrada)) != 0u;
        cost(c, 3);
        if (by_table) cost(c, 3);
        if (by_table && get(combate::escenario) != 0u) {
            if (!return_to_start(combate::ganador, 2, kStart, 0x0027CD70u, 0x0027CD84u) || !return_to_start(combate::perdedor, 6, kOtherStart, 0x0027CD9Cu, 0x0027CDB0u)) return false;
            if (!ask(6, fn::fighter_snap_ground_update_matrices_002A3B70, 0x0027CDC8u, get(combate::ganador))) return false;
            if (!ask(2, fn::fighter_snap_ground_update_matrices_002A3B70, 0x0027CDD0u, get(combate::perdedor))) return false;
            one = word(get(combate::escenario));
            if (!light_winner(kMethod, 15, {0x0027CE0Cu, 0x0027CE48u, 0x0027CE84u})) return false;
            if (!ask(2, fn::fighter_hang_objects_002A7CD0, 0x0027CE8Cu, get(combate::ganador))) return false;
        }
        cost(c, 1);
        if (!switch_teams(kSwitchOn, 0x0027CEB8u, 0x0027CE90u) || !reset_stage()) return false;

        const std::uint32_t camera = at(combate::camara_pelea);
        if (!ask(3, fn::fight_camera_return_to_follow_00288BA0, 0x0027CF4Cu, camera, get(combate::ganador))) return false;
        if (!ask(2, fn::object_dispatch_by_state_value_00289400, 0x0027CF54u, camera)) return false;
        if (!ask(7, fn::fight_camera_shake_00288D30, 0x0027CF70u, camera, kShake, kShakeStep)) return false;
        if (!show_gauge(hud::barra_vida_1, 0x0027CF94u) || !show_gauge(hud::barra_vida_2, 0x0027CFB8u)) return false;
        st32(at(combate::perdedor), 0u);
        leave_in_v1(c, fase_combate::pelea);
        st32(at(combate::ganador), 0u);
        st16(at(combate::fase), u16(fase_combate::pelea));
        st16(at(combate::paso), u16(paso_fase_combate::inicio_fase));
        cost(c, 14);
        return true;
    }
};

// battle_phase_win_lose_scene_0027C640(a0 = combate): un cuadro de la escena del ganador, un paso (combate::paso) por vez: esconde los medidores, carga la escena, la muestra, avisa a la
// partida con combate::fin_escena_victoria, espera que ella lo apague, funde el sonido y deja a los dos listos para otra pelea. Ver tambien match_state_09_win_or_lose_00276E20.
// MOD-HOOK: la musica del final: VictoryScene::kWinMusic y kFailMusic (numeros de archivo). Cual suena lo decide VictoryPose, con combate::voz_final.
// MOD-HOOK: el cartel que sale: kFailSign, kWinSign, kPerfectSign (el ganador no recibio ningun golpe) y kPlainSign, en `celebrate`.
bool battle_phase_win_lose_scene_0027C640(Cpu &c, std::uint32_t depth) {
    const std::uint64_t self = c.r[a0].d[0];
    VictoryScene scene{c, depth, VictoryScene::kFrame.open(c)};
    scene.self = self;
    const std::uint32_t step = ld16(scene.at(combate::paso));
    bool finished = true;
    if (step > VictoryScene::kBackToFight) {
        leave_in_v1(c, step);
        cost(c, 19);
    } else {
        cost(c, 18);
        switch (step) {  // el original salta con la tabla de 0x46F370, en este mismo orden
        case VictoryScene::kPrepare: finished = scene.prepare(); break;
        case VictoryScene::kLoad: finished = scene.load(); break;
        case VictoryScene::kUncover: finished = scene.uncover(); break;
        case VictoryScene::kPlay: finished = scene.play_scene(); break;
        case VictoryScene::kFadeMusic: finished = scene.fade_music(); break;
        case VictoryScene::kUnload: finished = scene.unload(); break;
        default: finished = scene.back_to_fight(); break;  // kBackToFight
        }
    }
    if (!finished) return true;
    return VictoryScene::kFrame.close(c);
}

// ---- El Big Bang Attack y los agarres, vistos desde el combate (fase_combate::escena_bba) ----

struct BigBangPhase {
    // La pila guarda ademas, en `kSavedFloats`, los tres decimales conservados.
    static constexpr OriginalFrame kFrame{496u, 80u, 4u};
    static constexpr std::uint32_t kSavedFloats = 64u;
    // combate::paso en esta fase. Del 2 al 9 y del 16 en adelante no hace nada.
    static constexpr std::uint32_t kStart = 0u, kSlowDown = 1u, kCover = 10u, kLoad = 11u, kUncover = 12u, kPlay = 13u, kUnload = 14u, kResolve = 15u;
    static constexpr std::uint32_t kGrab = variante_bba::reubica_escenario;  // combate::escena_variante de un agarre: la escena pasa en el escenario
    // Del combate: los dos que reciben los metodos que apagan y encienden, el fundido de pantalla, el velo y el pedido de saltear la escena.
    static constexpr std::uint32_t kOwnerOne = 116u, kOwnerTwo = 120u, kFade = 128u, kVeil = 132u, kSkipScene = 2230u;
    static constexpr std::uint32_t kTeams = 2u, kTeamObject = 12u, kSlots = 16u;
    static constexpr std::uint32_t kVoiceBytes = 40u, kNoVoice = 0xFFFFFFFFu;
    static constexpr std::uint32_t kVeilSecond = 30880u;  // de gp: el segundo dato del velo; vale 1 y no se sabe que cuenta
    static constexpr std::uint32_t kOpacity = 212u;  // metodo del modelo: que tan opaco se dibuja; recibe donde esta el valor, cerca de gp
    static constexpr std::uint32_t kStrongEffect = 9u;   // con este efecto de estado se empuja el doble
    static constexpr Float kTwo{f32(2.0f)}, kBlend{f32(4.0f)}, kSafeTime{f32(10.0f)}, kFullCosmo{f32(200.0f)};
    // Datos del disco sin nombre en datos.inc. Los valores, en docs/v2/pelea_constantes_disco.md.
    static constexpr std::uint32_t kSlowFrom = 0x0046FE68u, kSlowTo = 0x0046FE70u, kSlowFrames = 0x0046FE78u;    // la camara lenta del principio
    static constexpr std::uint32_t kPushFrom = 0x0046F7E0u, kPushTo = 0x0046F7E8u;                              // cuanto empuja sin cosmo y con 200
    static constexpr std::uint32_t kWonDamage = 0x0046FE50u;                                                    // factor si gano el forcejeo quien ataca
    static constexpr std::uint32_t kReversalScore = 0x00480708u;                                                // lo que suma quien lo da vuelta
    static constexpr std::uint32_t kBlastFirst = 0x0046F710u, kBlastFirstGrab = 0x0046F718u, kBlastSecond = 0x0046F720u, kBlastSecondGrab = 0x0046F728u;
    static constexpr std::uint32_t kBlastRest[] = {0x0046F730u, 0x0046F738u, 0x0046F740u, 0x0046F748u};

    Cpu &c;
    std::uint32_t depth, frame;
    Guest g{&c, depth};

    // Lo que sobrevive a las llamadas (y donde lo busca la traduccion).
    std::uint64_t &self = c.r[s0].d[0];   // el combate
    std::uint64_t &one = c.r[s1].d[0];    // segun el paso: el equipo, el escenario, la barra de vida, la voz, un nodo
    std::uint64_t &other = c.r[s2].d[0];  // cuantos faltan cargar, si es un agarre, o un luchador
    std::uint64_t &slot = c.r[s3].d[0];

    std::uint32_t at(std::uint32_t field) const { return u32(self) + field; }
    std::uint32_t get(std::uint32_t field) const { return ld32(at(field)); }
    std::uint32_t attacker() const { return get(combate::escena_atacante); }
    std::uint32_t victim() const { return get(combate::escena_victima); }
    std::uint32_t variant() const { return ld16(at(combate::escena_variante)); }
    std::uint32_t fight_camera(std::uint32_t field = 0u) const { return at(combate::camara_pelea + field); }
    std::uint32_t near_gp(std::uint32_t distance) const { return reg(c, gp) - distance; }
    std::uint64_t answer() const { return c.r[v0].d[0]; }
    static std::uint32_t method(std::uint32_t object, std::uint32_t table, std::uint32_t which) { return ld32(ld32(object + table) + which); }

    // Todo lo que devuelve bool: false = una llamada no volvio o hubo un corte, hay que salir sin tocar nada.
    template <class... A> bool ask(int cycles, std::uint32_t target, std::uint32_t back, A... values) {
        cost(c, cycles);
        return call_game(c, depth, target, back, values...);
    }
    bool jump(std::uint32_t resume) { return !cut_point(c, resume); }  // saltos del original donde el juego puede cortar

    bool stay() {
        cost(c, 10);
        return true;
    }
    bool next_step(int cycles = 15) {
        const std::uint32_t next = ld16(at(combate::paso)) + 1u;
        leave_in_v1(c, next);
        st16(at(combate::paso), u16(next));
        cost(c, cycles);
        return true;
    }
    // Llama al metodo `which` de los dos equipos; `again` es donde el original vuelve a empezar.
    template <class... A> bool call_team(int cycles, std::uint32_t which, std::uint32_t back, A... values) {
        const std::uint32_t team = at(combate::equipos) + u32(one) * kTeamBytes;
        return ask(cycles, method(team, kTeamObject, which), back, team, values...);
    }
    bool switch_teams(std::uint32_t which, std::uint32_t back, std::uint32_t again) {
        one = 0u;
        cost(c, 1);
        for (;;) {
            if (!call_team(10, which, back, get(kOwnerTwo))) return false;
            ++one;
            cost(c, 5);
            if (one == kTeams) return true;
            if (!jump(again)) return false;
        }
    }
    bool set_opacity(std::uint32_t fighter, std::uint32_t data, std::uint32_t back) {
        return ask(6, method(fighter, luchador::tabla_virtual_base_2, kOpacity), back, fighter + luchador::modelo, near_gp(data));
    }
    // Tapa la pantalla de una vez con el velo.
    bool cover_screen(const std::uint32_t (&backs)[4]) {
        constexpr std::uint32_t kPart = 8u, kPartTable = 8u, kPartMethod = 36u, kPartFloat = 192u;
        constexpr std::uint32_t kQueue = 256u, kQueueTable = 16u, kQueueMethod = 28u;
        constexpr std::uint32_t kVeilDepth = 30776u;  // de gp
        if (!ask(3, fn::sprite_fade_set_inset_screen_rect_0015A280, backs[0], get(kVeil), near_gp(gp_::margen_velo_medidor_lleno))) return false;
        one = word(get(kVeil));
        const Float veil_depth{ld32(near_gp(kVeilDepth))};
        if (!ask(5, fn::set_float_at_12_0015F010, backs[1], ld32(u32(one) + kPart) + kPartFloat, veil_depth)) return false;
        const std::uint32_t part = ld32(u32(one) + kPart);
        if (!ask(5, method(part, kPartTable, kPartMethod), backs[2], part)) return false;
        const std::uint32_t queue = ld32(ld32(get(kVeil)) + kQueue);
        return ask(7, method(queue, kQueueTable, kQueueMethod), backs[3], queue, 0);
    }
    bool move_veil(std::uint32_t speed, std::uint32_t back) { return ask(5, fn::sprite_fade_start_with_repeat_0015A210, back, get(kVeil), near_gp(speed), near_gp(kVeilSecond), 0); }
    // Pausa o reanuda la voz del combate (`one`). `lost`: el numero no era de ninguna voz.
    bool toggle_voice(std::uint32_t on, std::uint32_t first_back, std::uint32_t second_back, std::uint32_t back, bool &lost) {
        if (!ask(2, fn::get_game_001363C0, first_back) || !ask(2, fn::get_game_001363C0, second_back)) return false;
        const std::uint32_t player = ld32(u32(answer()) + juego::reproductor_flujos);
        lost = i32(u32(one)) < 0;
        cost(c, 2);
        if (lost) return true;
        if (!ask(7, fn::voice_handle_toggle_001CF0F0, back, ld32(player + 4u) + u32(one) * kVoiceBytes, on)) return false;
        cost(c, 2);
        return true;
    }
    // El tiempo a su velocidad normal, sin ningun freno pendiente. `object` + `scale` es el campo escala_tiempo: los otros tres van siempre a la misma distancia.
    static void reset_time(std::uint32_t scale_at, Float scale = kOne) {
        static_assert(combate::escala_tiempo_aplicada - combate::escala_tiempo == luchador::escala_tiempo_aplicada - luchador::escala_tiempo);
        constexpr std::uint32_t kApplied = 12u, kWanted = 16u, kFrames = 20u;
        st32(scale_at + kFrames, 0u);
        st32(scale_at + kWanted, 0u);
        st8(scale_at + kApplied, 0u);
        st32(scale_at, scale.bits);
    }
    void show_clock(bool shown) {
        constexpr std::uint32_t kShown = 2u;
        const std::uint32_t flags = ld32(get(combate::hud) + hud::reloj) + reloj_combate::banderas;
        st16(flags, u16(shown ? ld16(flags) | kShown : ld16(flags) & ~kShown));
    }
    // Copia una matriz de la pila al escenario (`one`) y avisa que cambio.
    bool move_stage(int cycles, std::uint32_t matrix, std::uint32_t back) {
        const std::uint32_t to = u32(one) + tarea_escenario::matriz_escenario;
        for (std::uint32_t row = 0u; row < 64u; row += 16u) g.copy128(matrix + row, to + row, v0);
        return ask(cycles, fn::node_tree_mark_dirty_bit_recursive_003189D0, back, to);
    }

    // Paso 0: esconde una barra de vida y, si su numero estaba a la vista, lo pone en cero (`zeroed`).
    bool hide_gauge(std::uint32_t zero_at, std::uint32_t hide_back, std::uint32_t number_back, bool &zeroed) {
        constexpr std::uint32_t kElement = 88u, kNumber = 96u, kFlags = 66u, kShown = 2u, kNumberOff = 4u;  // de la barra
        zeroed = false;
        if (one == 0u) return true;
        const std::uint32_t element = ld32(u32(one) + kElement);
        cost(c, 3);
        if (element != 0u && !ask(2, fn::hud_toggle_element_flag_visibility_001C9A50, hide_back, element, 1)) return false;
        st32(frame + zero_at, 0u);
        const std::uint32_t flags = ld16(u32(one) + kFlags);
        const bool shown = (flags & kShown) != 0u, visible = shown && (flags & kNumberOff) == 0u;
        cost(c, visible ? 13 : shown ? 12 : 7);
        if (!visible) return true;
        const std::uint32_t number = ld32(u32(one) + kNumber);
        cost(c, 3);
        if (number == 0u) return true;
        zeroed = true;
        return ask(2, fn::hud_number_show_two_digits_001C96B0, number_back, number, frame + zero_at);
    }
    // Paso 0: saca los medidores y guarda donde estaban los dos y la camara. Un agarre no tiene camara lenta: pasa derecho a tapar la pantalla.
    bool start() {
        constexpr std::uint32_t kZeroOne = 488u, kZeroTwo = 484u;  // en la pila
        bool zeroed = false;
        one = word(ld32(get(combate::hud) + hud::barra_vida_1));
        other = variant() == kGrab;
        cost(c, 6);
        if (!hide_gauge(kZeroOne, 0x0027E418u, 0x0027E460u, zeroed)) return false;
        one = word(ld32(get(combate::hud) + hud::barra_vida_2));
        cost(c, 4);
        if (!hide_gauge(kZeroTwo, 0x0027E484u, 0x0027E4CCu, zeroed)) return false;
        one = other;
        cost(c, zeroed ? 4 : 3);
        if (one != 0u) {
            if (!jump(0x0027E4DCu)) return false;
        } else {
            cost(c, 2);
            if (!jump(0x0027E4D4u) || !ask(2, fn::update_flags_of_three_children_00292140, 0x0027E4DCu, get(combate::hud))) return false;
        }
        if (!ask(3, fn::object_snapshot_mat4_and_flags_0027B8A0, 0x0027E4E8u, fight_camera(camara_pelea::colocacion_atacante), attacker())) return false;
        if (!ask(3, fn::object_snapshot_mat4_and_flags_0027B8A0, 0x0027E4F4u, fight_camera(camara_pelea::colocacion_victima), victim())) return false;
        if (!ask(3, fn::object_copy_fields_and_call_children_0027DBF0, 0x0027E500u, fight_camera(camara_pelea::copia_respaldo_camara), fight_camera())) return false;
        cost(c, 2);
        if (one == 0u) {
            st16(at(combate::paso), u16(ld16(at(combate::paso)) + 1u));
            st32(at(combate::tiempo_acumulado), 0u);
            cost(c, 5);
        } else {
            st16(at(combate::paso), u16(kCover));
            cost(c, 2);
        }
        return slow_down();  // en el mismo cuadro, tambien un agarre
    }
    // Paso 1: la pelea sigue unos cuadros, cada vez mas lenta: la escala va de kSlowFrom a kSlowTo. Despues pone a los dos en la escena y corta el sonido.
    bool slow_down() {
        constexpr std::uint32_t kBankTable = 68u, kStopAll = 116u;
        constexpr std::uint32_t kLeftoverInV1 = 0x00510000u;  // media direccion de dato::paso_tiempo_combate
        if (!ask(2, fn::battle_update_00281200, 0x0027E52Cu, self)) return false;
        const Float from = g.read_float(kSlowFrom), to = g.read_float(kSlowTo), frames = g.from_int(ld16(kSlowFrames));
        const Float elapsed = g.read_float(at(combate::tiempo_acumulado));
        c.facc = fp::ee::add(c.fcr31, 0u, from.bits);
        const Float progress = g.div(elapsed, frames), drop = g.sub(from, to);
        const Float scale{fp::ee::msub(c.fcr31, c.facc, drop.bits, progress.bits)};  // from - drop * progress
        reset_time(at(combate::escala_tiempo), scale);
        for (std::uint32_t team = 0u; team < kTeams; ++team) reset_time(at(combate::equipos + team * kTeamBytes) + 20u);
        reset_time(attacker() + luchador::escala_tiempo);
        reset_time(victim() + luchador::escala_tiempo);
        const Float now = g.add(g.read_float(at(combate::tiempo_acumulado)), g.read_float(dato::paso_tiempo_combate));
        g.write_float(at(combate::tiempo_acumulado), now);
        const bool slowing = fp::key(now.bits) <= fp::key(frames.bits);
        fpu_compare(c, slowing);
        cost(c, 74);
        if (slowing) {
            leave_in_v1(c, kLeftoverInV1);
            leave_in_f0(c, frames);
            return stay();
        }

        reset_time(at(combate::escala_tiempo));
        if (!ask(7, fn::fighter_enter_bba_scene_attacker_0A00_002941B0, 0x0027E6A8u, attacker()) || !ask(2, fn::fighter_enter_bba_scene_victim_0A01_00294180, 0x0027E6B0u, victim())) return false;
        show_clock(false);
        one = word(ld32(fight_camera(camara_pelea::id_flujo)));
        cost(c, 9);
        bool lost = true;
        if (u32(one) != kNoVoice) {
            if (!toggle_voice(1u, 0x0027ED40u, 0x0027ED48u, 0x0027ED6Cu, lost)) return false;
            if (lost && !jump(0x0027E6D4u)) return false;
        }
        const std::uint32_t bank = get(combate::banco_sonidos);
        li(c, a0, bank);
        if (lost) {
            cost(c, 1);
        } else if (!jump(0x0027E6D8u)) {
            return false;
        }
        cost(c, 2);
        if (bank != 0u) {
            if (!ask(4, method(bank, kBankTable, kStopAll), 0x0027ED84u, bank, 1)) return false;
            leave_in_v1(c, kCover);
            cost(c, 2);
            if (!jump(0x0027E6E4u)) return false;
        } else {
            leave_in_v1(c, kCover);
            cost(c, 1);
        }
        st16(at(combate::paso), u16(kCover));
        cost(c, 13);
        return true;
    }

    // Paso 10: apaga el escenario y los equipos, corta el fundido de pantalla en blanco y tapa con el velo.
    bool cover() {
        constexpr std::uint32_t kStageOff = 136u, kSwitchOff = 40u, kWhite = 464u;                              // metodos; en la pila
        constexpr std::uint32_t kProgress = 0u, kSpeed = 4u, kColour = 16u, kFrom = 32u, kTo = 48u;            // del fundido
        constexpr std::uint32_t kAttackerOpacity = 30820u, kVictimOpacity = 30816u;                            // de gp
        if (!ask(2, fn::combat_release_fighters_and_effects_0027F980, 0x0027E6F4u, self)) return false;
        const std::uint32_t stage = get(combate::escenario);
        cost(c, 3);
        if (stage != 0u) {
            cost(c, 4);
            if (variant() != kGrab && !ask(5, method(stage, tarea_escenario::tabla_virtual, kStageOff), 0x0027E724u, stage, get(kOwnerOne), get(kOwnerTwo))) return false;
        }
        if (!switch_teams(kSwitchOff, 0x0027E750u, 0x0027E728u)) return false;
        for (std::uint32_t part = 0u; part < 4u; ++part) st32(frame + kWhite + 4u * part, part == 3u ? 0u : kOne.bits);
        const std::uint32_t fade = ld32(get(kFade));
        for (const std::uint32_t to : {kTo, kFrom, kColour}) g.copy128(frame + kWhite, fade + to, a0);
        st32(fade + kProgress, 0u);
        st32(fade + kSpeed, 0u);
        if (!ask(22, fn::screen_fade_update_00188AC0, 0x0027E7BCu, fade, kOne)) return false;
        if (!set_opacity(attacker(), kAttackerOpacity, 0x0027E7D4u) || !set_opacity(victim(), kVictimOpacity, 0x0027E7ECu)) return false;
        if (!cover_screen({0x0027E7F8u, 0x0027E80Cu, 0x0027E820u, 0x0027E83Cu})) return false;
        return next_step();
    }

    // Paso 11: cuanto empuja cada uno en el forcejeo: de kPushFrom a kPushTo segun el cosmo que tenia, y el doble con kStrongEffect.
    // f20 = kPushFrom (al final, la fuerza de la victima), f21 = kPushTo - kPushFrom, f22 = la fuerza del que ataca.
    bool set_pushes() {
        constexpr std::uint32_t kControlMethod = 172u;
        const auto of = [&](std::uint32_t fighter) { return g.read_float(fighter + luchador::estado + estado_luchador::cosmo_al_iniciar_bba); };
        const auto wake_control = [&](std::uint32_t fighter, std::uint32_t back) {
            const std::uint32_t control = ld32(fighter + luchador::control);
            return ask(6, method(control, control_peleador::tabla_virtual, kControlMethod), back, control);
        };
        const Float least = g.read_float(kPushFrom), most = g.read_float(kPushTo);
        c.f[20] = least.bits;
        c.facc = fp::ee::add(c.fcr31, 0u, least.bits);
        c.f[21] = g.sub(most, least).bits;
        c.f[22] = fp::ee::madd(c.fcr31, c.facc, c.f[21], g.div(of(attacker()), kFullCosmo).bits);
        if (!ask(18, fn::fighter_status_has_effect_002B3C50, 0x0027EE1Cu, attacker() + luchador::estado, kStrongEffect)) return false;
        cost(c, 2);
        if (answer() == 0u) {
            if (!jump(0x0027E9ACu)) return false;
        } else {
            li(c, v0, kTwo.bits);
            cost(c, 2);
            if (!jump(0x0027E9A0u)) return false;
            c.f[22] = g.mul(Float{c.f[22]}, kTwo).bits;
            cost(c, 3);
        }
        if (!wake_control(attacker(), 0x0027E9C4u)) return false;
        st32(get(combate::escena) + escena_cinematica_combate::fuerza_primero, c.f[22]);
        c.facc = fp::ee::add(c.fcr31, 0u, c.f[20]);
        c.f[20] = fp::ee::madd(c.fcr31, c.facc, c.f[21], g.div(of(victim()), kFullCosmo).bits);
        if (!ask(16, fn::fighter_status_has_effect_002B3C50, 0x0027EA04u, victim() + luchador::estado, kStrongEffect)) return false;
        cost(c, 2);
        if (answer() != 0u) {
            c.f[20] = g.mul(Float{c.f[20]}, kTwo).bits;
            cost(c, 4);
        }
        if (!wake_control(victim(), 0x0027EA34u)) return false;
        st32(get(combate::escena) + escena_cinematica_combate::fuerza_segundo, c.f[20]);
        return next_step(17);
    }
    // Paso 11: cuando los equipos (y el escenario, si no es un agarre) terminaron de apagarse, ubica a los dos y pide la escena.
    bool load() {
        constexpr std::uint32_t kLoaded = 44u, kStageLoaded = 124u, kMatrix = 400u, kSide = 492u;
        constexpr std::uint32_t kModeAt = 30868u;  // de gp: la palabra que 1D4490 lee como modo
        other = one = 0u;
        cost(c, 2);
        for (;;) {
            if (!call_team(9, kLoaded, 0x0027E878u)) return false;
            cost(c, 3);
            if ((answer() & 0xFFu) == 0u) {
                ++other;
                cost(c, 3);
            }
            ++one;
            cost(c, 5);
            if (one == kTeams) break;
            if (!jump(0x0027E854u)) return false;
        }
        cost(c, 4);
        if (variant() != kGrab) {
            const std::uint32_t stage = get(combate::escenario);
            cost(c, 3);
            if (stage != 0u) {
                if (!ask(4, method(stage, tarea_escenario::tabla_virtual, kStageLoaded), 0x0027E8D0u, stage)) return false;
                cost(c, 3);
                if ((answer() & 0xFFu) == 0u) {
                    ++other;
                    cost(c, 2);
                }
            }
        }
        leave_in_v1(c, other);
        cost(c, 3);
        if (other != 0u) return stay();

        if (!ask(2, fn::fighter_prepare_for_scene_002929E0, 0x0027E8F8u, attacker()) || !ask(2, fn::fighter_prepare_for_scene_002929E0, 0x0027E900u, victim())) return false;
        cost(c, 4);
        if (variant() == kGrab) {
            one = word(get(combate::escenario));
            cost(c, 3);
            if (one != 0u) {
                const std::uint32_t stage_id = ld16(u32(one) + tarea_escenario::id_escenario), place = ld16(fight_camera(camara_pelea::indice_colocacion_escena));
                if (!ask(4, fn::scene_build_bba_placement_matrix_002AF500, 0x0027E92Cu, frame + kMatrix, stage_id, place) || !move_stage(10, frame + kMatrix, 0x0027E954u)) return false;
            }
        }
        if (!ask(4, fn::object_select_entry_by_code_00155110, 0x0027E964u, attacker() + luchador::modelo, 0)) return false;
        if (!ask(4, fn::object_select_entry_by_code_00155110, 0x0027E974u, victim() + luchador::modelo, 0)) return false;
        cost(c, 4);
        if (variant() != kGrab) {
            if (!ask(2, fn::fighter_detach_hung_objects_002A7C70, 0x0027E98Cu, attacker()) || !ask(2, fn::fighter_detach_hung_objects_002A7C70, 0x0027E994u, victim())) return false;
            cost(c, 2);
        } else {
            cost(c, 1);
        }
        if (!ask(2, fn::get_word_at_88_002B0C20, 0x0027ED98u, attacker())) return false;
        st32(frame + kSide, ld16(u32(answer()) + 60u));
        if (!ask(9, fn::combat_load_scene_coroutine_001D4490, 0x0027EDBCu, get(combate::escena), frame + kSide, variant(), attacker(), victim(), near_gp(kModeAt))) return false;
        if (!ask(6, fn::combat_set_words_344_and_348_001D4480, 0x0027EDD4u, get(combate::escena), ld32(attacker() + luchador::control), ld32(victim() + luchador::control))) return false;
        return set_pushes();
    }

    // Paso 12: cuando esta la voz, destapa y arranca la escena.
    bool uncover() {
        constexpr std::uint32_t kSceneStart = 56u, kSlow = 30812u, kAtOnce = 30808u;  // el metodo; de gp
        if (!ask(2, fn::cutscene_is_voice_ready_001D4E10, 0x0027EA54u, get(combate::escena))) return false;
        cost(c, 2);
        if (answer() != 0u) return stay();  // contesta 0 cuando ya esta
        const bool grab = variant() == kGrab;
        cost(c, 4);
        if (!move_veil(grab ? kAtOnce : kSlow, grab ? 0x0027EA9Cu : 0x0027EA80u)) return false;
        cost(c, grab ? 1 : 2);
        const std::uint32_t scene = get(combate::escena);
        if (!ask(5, method(scene, escena_cinematica_combate::tabla_virtual, kSceneStart), 0x0027EAB4u, scene, get(kOwnerTwo), get(combate::camara))) return false;
        return next_step();
    }
    // Paso 13: hasta que termina la escena. Entonces tapa la pantalla y la suelta.
    bool play_scene() {
        constexpr std::uint32_t kRelease = 60u;
        const bool skip = ld8(at(kSkipScene)) != 0u;
        cost(c, 3);
        if (skip && !ask(2, fn::cutscene_cancel_001D06D0, 0x0027EAD8u, get(combate::escena))) return false;
        if (!ask(2, fn::combat_update_cutscene_and_play_events_0027F5B0, 0x0027EAE0u, self)) return false;
        const std::uint32_t running = u32(answer()) & 0xFFu;
        leave_in_v1(c, running);
        cost(c, 3);
        if (running != 0u) return stay();
        if (!cover_screen({0x0027EAF8u, 0x0027EB0Cu, 0x0027EB20u, 0x0027EB3Cu})) return false;
        const std::uint32_t scene = get(combate::escena);
        if (!ask(5, method(scene, escena_cinematica_combate::tabla_virtual, kRelease), 0x0027EB50u, scene, get(kOwnerTwo))) return false;
        return next_step();
    }
    bool show_gauge(std::uint32_t which, std::uint32_t back) {
        constexpr std::uint32_t kElement = 88u;
        const std::uint32_t gauge = ld32(get(combate::hud) + which);
        cost(c, 4);
        if (gauge == 0u) return true;
        const std::uint32_t element = ld32(gauge + kElement);
        cost(c, 3);
        return element == 0u || ask(2, fn::hud_toggle_element_flag_visibility_001C9A50, back, element, 0);
    }
    // Paso 14: cuando la escena termino de soltarse, la borra, destapa y vuelve a mostrar las barras.
    bool unload() {
        constexpr std::uint32_t kReleased = 68u, kClear = 36u, kSpeed = 30804u;
        std::uint32_t scene = get(combate::escena);
        if (!ask(5, method(scene, escena_cinematica_combate::tabla_virtual, kReleased), 0x0027EB74u, scene)) return false;
        cost(c, 2);
        if (answer() == 0u) return stay();
        if (!move_veil(kSpeed, 0x0027EB90u)) return false;
        scene = get(combate::escena);
        if (!ask(5, method(scene, escena_cinematica_combate::tabla_virtual, kClear), 0x0027EBA4u, scene)) return false;
        if (!show_gauge(hud::barra_vida_1, 0x0027EBC8u) || !show_gauge(hud::barra_vida_2, 0x0027EBECu)) return false;
        return next_step();
    }

    // Paso 15, primera parte: la voz, las camaras, los equipos y el escenario vuelven a la pelea.
    bool wake_everything() {
        constexpr std::uint32_t kSwitchOn = 36u, kStageOn = 128u;
        one = word(ld32(fight_camera(camara_pelea::id_flujo)));
        cost(c, 4);
        bool lost = true;
        if (u32(one) != kNoVoice) {
            if (!toggle_voice(0u, 0x0027EE34u, 0x0027EE3Cu, 0x0027EE60u, lost)) return false;
            if (lost && !jump(0x0027EC0Cu)) return false;
        }
        const std::uint32_t view = get(combate::camara_vista);
        li(c, a0, view);
        if (lost) {
            cost(c, 1);
        } else if (!jump(0x0027EC10u)) {
            return false;
        }
        cost(c, 2);
        if (view != 0u && !ask(3, fn::camera_set_half_fov_0015E490, 0x0027EC24u, view, Float{ld32(dato::semiangulo_camara_combate)})) return false;
        const std::uint32_t camera = get(combate::camara);
        cost(c, 3);
        if (camera != 0u && !ask(3, fn::camera_set_half_fov_0015E490, 0x0027EC3Cu, camera, Float{ld32(dato::semiangulo_camara_combate)})) return false;
        if (!ask(2, fn::combat_create_entrance_effects_0027FA90, 0x0027EC44u, self) || !switch_teams(kSwitchOn, 0x0027EC70u, 0x0027EC48u)) return false;
        const bool free_entry = ld8(at(combate::sin_entrada)) != 0u;
        cost(c, 3);
        if (!free_entry) {
            if (!hide_second_team()) return false;
            cost(c, 2);
            one = word(get(combate::escenario));
            if (!jump(0x0027EC94u)) return false;
        } else {
            one = word(get(combate::escenario));
            cost(c, 1);
        }
        cost(c, 2);
        if (one != 0u) {
            cost(c, 4);
            if (variant() == kGrab) {
                if (!reset_stage()) return false;
                cost(c, 2);
                return true;
            }
            if (!ask(6, method(u32(one), tarea_escenario::tabla_virtual, kStageOn), 0x0027EF14u, one, get(kOwnerOne), get(kOwnerTwo))) return false;
        }
        cost(c, 1);
        return true;
    }
    // Los del segundo equipo que no estan ocupados ni los maneja el guion se vuelven invisibles.
    bool hide_second_team() {
        constexpr std::uint32_t kIsBusy = 92u, kInvisible = 30784u, kModelMethod = 184u, kScripted = 1u;
        slot = 0u;
        one = word(at(combate::equipo_segundo));
        cost(c, 2);
        for (;;) {
            if (!ask(3, fn::team_get_fighter_0028A510, 0x0027EE7Cu, one, slot)) return false;
            other = answer();
            cost(c, 3);
            if (other != 0u) {
                if (!ask(4, method(u32(other), luchador::tabla_virtual, kIsBusy), 0x0027EE98u, other)) return false;
                cost(c, 3);
                if ((answer() & 0xFFu) == 0u) {
                    const bool scripted = (ld16(u32(other) + luchador::banderas_guion) & kScripted) != 0u;
                    cost(c, 5);
                    if (!scripted) {
                        const std::uint32_t model = u32(other) + luchador::modelo;
                        if (!ask(5, method(u32(other), luchador::tabla_virtual_base_2, kOpacity), 0x0027EECCu, model, near_gp(kInvisible))) return false;
                        if (!ask(5, method(u32(other), luchador::tabla_virtual_base_2, kModelMethod), 0x0027EEE0u, model, 1)) return false;
                    }
                }
            }
            ++slot;
            cost(c, 5);
            if (slot == kSlots) return true;
            if (!jump(0x0027EE70u)) return false;
        }
    }
    // El escenario vuelve al origen, con una identidad que se arma la primera vez.
    bool reset_stage() {
        constexpr std::uint32_t kMatrix = 320u;
        const std::uint32_t ready = near_gp(gp_::bandera_matriz_estatica_iniciada);
        cost(c, 3);
        if (ld8(ready) == 0u) {
            for (std::uint32_t i = 0u; i < 8u; ++i) st32(frame + 8u * i, i == 2u || i == 7u ? kOne.bits : 0u);  // los ocho ultimos van por la pila
            if (!ask(20, fn::set_matrix_from_sixteen_floats_00322D30, 0x0027F4A8u, dato::matriz_identidad_cacheada, kOne, kZero, kZero, kZero, kZero, kOne, kZero, kZero)) return false;
            st8(ready, 1u);
            cost(c, 3);
            if (!jump(0x0027ECB8u)) return false;
        }
        if (!ask(2, fn::mat4_set_identity_00322CE0, 0x0027ECC0u, frame + kMatrix)) return false;
        for (std::uint32_t row = 0u; row < 64u; row += 16u) g.copy128(dato::matriz_identidad_cacheada + row, frame + kMatrix + row, v0);
        return move_stage(21, frame + kMatrix, 0x0027ED14u);
    }

    // Paso 15: cada uno a su lugar de salida.
    bool return_to_start(std::uint32_t who, int cycles, std::uint32_t start_at, std::uint32_t side_back, std::uint32_t back) {
        if (!ask(cycles, fn::get_word_at_88_002B0C20, side_back, get(who))) return false;
        const std::uint32_t side = ld16(u32(answer()) + 60u), stage = ld16(get(combate::escenario) + tarea_escenario::id_escenario);
        if (!ask(5, fn::stage_get_fighter_start_position_002AFA30, back, frame + start_at, stage, side)) return false;
        g.copy128(frame + start_at, ld32(get(who) + luchador::puntero_nodo) + matriz_de_nodo::traslacion, v1);
        return true;
    }
    // Paso 15: gira a uno hacia el otro mirando solo x y z, sin cambiarle la altura. Los cuatro vectores van seguidos en la pila: objetivo, ojo, posicion y arriba.
    struct Look {
        std::uint32_t target, eye, position, up;
    };
    bool look_at(int cycles, std::uint32_t fighter, std::uint32_t rival, const Look &at_stack, std::uint32_t back) {
        const auto vector = [&](std::uint32_t where, std::uint32_t x, std::uint32_t y, std::uint32_t z) {
            const std::uint32_t values[] = {x, y, z, kOne.bits};
            for (std::uint32_t i = 0u; i < 4u; ++i) st32(frame + where + 4u * i, values[i]);
        };
        const std::uint32_t goal = ld32(rival + luchador::puntero_nodo) + matriz_de_nodo::traslacion;
        one = word(ld32(fighter + luchador::puntero_nodo));
        g.copy128(u32(one) + matriz_de_nodo::traslacion, frame + at_stack.position, v0);
        vector(at_stack.up, 0u, negated(kOne).bits, 0u);  // hacia arriba es negativo
        vector(at_stack.target, ld32(goal), 0u, ld32(goal + 8u));
        vector(at_stack.eye, ld32(frame + at_stack.position), 0u, ld32(frame + at_stack.position + 8u));
        if (!ask(cycles, fn::math_matrix_build_look_direction_basis_00145610, back, one, frame + at_stack.eye, frame + at_stack.target, frame + at_stack.up)) return false;
        st32(u32(one) + matriz_de_nodo::traslacion_y, ld32(frame + at_stack.position + 4u));
        return true;
    }

    // Que reaccion le toca a quien recibe el golpe, segun la escena; cobra lo que tarda el original en elegirla.
    std::uint32_t reaction() {
        const std::uint32_t scene = variant();
        cost(c, scene == 2u ? 6 : scene == 1u ? 10 : scene == 0u ? 12 : scene == kGrab ? 13 : 14);
        return scene <= 2u ? scene + 1u : 0u;
    }
    bool rest(std::uint32_t fighter, int cycles, std::uint32_t back) { return ask(cycles, fn::fighter_enter_idle_0100_0029DE50, back, fighter, 0, kBlend); }

    // Paso 15, con forcejeo: el golpe es para el que lo perdio. Lo dice el signo de la barra: por debajo de cero gano la victima.
    bool hit_after_struggle() {
        constexpr std::uint32_t kBar = 84u, kMostTimes = 256u;
        constexpr std::uint32_t kNothing = 0xFFFFu;
        const std::uint32_t times = victim() + luchador::estado + estado_luchador::contador_veces_victima;
        const std::uint32_t count = (ld16(times) + 1u) & 0xFFFFu;
        st16(times, u16(count));
        cost(c, 8);
        if (count >= kMostTimes) {
            st16(times, u16(kMostTimes));
            cost(c, 3);
            if (!jump(0x0027F108u)) return false;
        }
        const bool reversed = less(c, g.read_float(ld32(get(combate::escena) + escena_cinematica_combate::conjunto_sprites_escena) + kBar), kZero);
        cost(c, reversed ? 10 : 11);
        const Float damage{c.f[12]};
        if (!reversed) {
            const Float share = g.read_float(kWonDamage);
            if (!ask(6, fn::fighter_take_direct_hit_002A51D0, 0x0027F14Cu, victim(), attacker(), g.mul(damage, share))) return false;
            st8(victim() + luchador::marcado_por_bba, 1u);
            if (!rest(attacker(), 8, 0x0027F16Cu)) return false;
            const std::uint32_t code = reaction();
            if (!ask(2, fn::fighter_apply_bba_hit_reaction_00297940, 0x0027F1C4u, victim(), attacker(), code)) return false;
            cost(c, 2);
        } else {
            if (!ask(3, fn::fighter_take_direct_hit_002A51D0, 0x0027F1D8u, attacker(), victim(), damage)) return false;
            st8(attacker() + luchador::marcado_por_bba, 1u);
            if (!rest(victim(), 8, 0x0027F1F8u) || !ask(4, fn::fighter_apply_bba_hit_reaction_00297940, 0x0027F208u, attacker(), victim(), 1)) return false;
            // El primer plano del que ataco, como sale de fabrica: ninguno pedido por numero, con su freno y con corte al final.
            one = word(attacker());
            const auto field = [&](std::uint32_t offset) { return u32(one) + offset; };
            st16(field(luchador::primer_plano_id), u16(kNothing));
            st16(field(luchador::primer_plano_duracion), 0u);
            st8(field(luchador::primer_plano_pedido), 1u);
            st32(field(luchador::primer_plano_dur_escala), ld32(dato::primer_plano_freno_duracion_de_fabrica));
            st32(field(luchador::primer_plano_escala_tiempo), ld32(dato::primer_plano_freno_escala_de_fabrica));
            st8(field(luchador::primer_plano_corte_final), 1u);
            st32(field(luchador::primer_plano_parametro_f16), f32(0.01f));
            for (const std::uint32_t offset : {luchador::primer_plano_parametro_f12, luchador::primer_plano_parametro_f13, luchador::primer_plano_giro_b, luchador::primer_plano_vel_distancia,
                                               luchador::primer_plano_vel_altura})
                st32(field(offset), 0u);
            st16(field(luchador::bba_al_impactar), u16(kNothing));
            if (!ask(24, fn::reset_record_id_minus_one_and_flags_00295660, 0x0027F268u, field(luchador::ventana_tipo))) return false;
            if (!ask(2, fn::clear_twelve_slot_table_0028F6B0, 0x0027F270u, field(luchador::pistas_movimiento))) return false;
            if (!ask(5, fn::combat_stats_add_to_valid_total_003B5340, 0x0027F284u, victim() + luchador::registro_combate, ld16(kReversalScore))) return false;
            if (!ask(4, fn::set_half_at_40_if_active_byte_003B50F0, 0x0027F294u, victim() + luchador::registro_combate, 0)) return false;
            cost(c, 1);
        }
        if (!ask(2, fn::fighter_empty_cosmo_after_bba_00292CA0, 0x0027F2A0u, victim())) return false;
        cost(c, 1);
        return true;
    }
    // Paso 15, sin forcejeo: el golpe es para la victima.
    bool hit_plain() {
        constexpr std::uint32_t kLastMarked = 3u;  // las escenas 0 a 3 la dejan marcada
        if (!ask(3, fn::fighter_take_direct_hit_002A51D0, 0x0027F4CCu, victim(), attacker(), Float{c.f[12]})) return false;
        cost(c, 4);
        if (variant() <= kLastMarked) {
            st8(victim() + luchador::marcado_por_bba, 1u);
            cost(c, 4);
            if (!jump(0x0027F4DCu)) return false;
        }
        if (!rest(attacker(), 5, 0x0027F4F0u)) return false;
        const bool skipped = ld8(at(kSkipScene)) != 0u;
        cost(c, 3);
        if (skipped) {
            if (!rest(victim(), 5, 0x0027F580u)) return false;
            cost(c, 2);
            if (!jump(0x0027F2A0u)) return false;
            cost(c, 1);
            return true;
        }
        const std::uint32_t code = reaction();
        if (!ask(2, fn::fighter_apply_bba_hit_reaction_00297940, 0x0027F554u, victim(), attacker(), code)) return false;
        c.r[v0].d[0] = variant();
        cost(c, 2);
        return jump(0x0027F2A4u);
    }
    // Paso 15: el golpe tambien alcanza a los demas del equipo contrario.
    bool hit_the_rest() {
        constexpr std::uint32_t kCentre = 384u;
        if (!ask(2, fn::get_word_at_88_002B0C20, 0x0027F328u, attacker()) || !ask(2, fn::combat_get_opposite_team_0028A690, 0x0027F330u, answer())) return false;
        const std::uint32_t team = ld16(u32(answer()) + 60u);
        g.copy128(ld32(attacker() + luchador::puntero_nodo) + matriz_de_nodo::traslacion, frame + kCentre, v1);
        const bool grab = variant() == kGrab;
        cost(c, grab ? 23 : 21);
        const Float first = g.read_float(grab ? kBlastFirstGrab : kBlastFirst), second = negated(g.read_float(grab ? kBlastSecondGrab : kBlastSecond));
        return ask(14, fn::combat_apply_area_hit_to_team_fighters_0027BA70, 0x0027F3D4u, self, team, frame + kCentre, victim(), 0, first, second, g.read_float(kBlastRest[0]), g.read_float(kBlastRest[1]),
                   g.read_float(kBlastRest[2]), g.read_float(kBlastRest[3]));
    }
    // Paso 15: todo vuelve a la pelea, los dos se ubican frente a frente, se cobra el golpe y sigue fase_combate::pelea.
    bool resolve() {
        constexpr std::uint32_t kStartOne = 304u, kStartTwo = 288u;
        if (!wake_everything()) return false;
        if (!ask(2, fn::battle_update_three_object_flags_002921C0, 0x0027EF20u, get(combate::hud))) return false;
        if (!ask(4, fn::fighter_reset_vectors_and_play_motion_0027B7C0, 0x0027EF30u, fight_camera(camara_pelea::colocacion_atacante), attacker(), 1)) return false;
        if (!ask(4, fn::fighter_reset_vectors_and_play_motion_0027B7C0, 0x0027EF40u, fight_camera(camara_pelea::colocacion_victima), victim(), 1)) return false;
        const bool to_start = ld8(at(combate::sin_entrada)) != 0u;
        cost(c, to_start ? 6 : 3);
        if (to_start && get(combate::escenario) != 0u) {
            if (!return_to_start(combate::escena_atacante, 2, kStartOne, 0x0027EF60u, 0x0027EF74u) || !return_to_start(combate::escena_victima, 6, kStartTwo, 0x0027EF8Cu, 0x0027EFA0u)) return false;
            if (!ask(6, fn::fighter_snap_ground_update_matrices_002A3B70, 0x0027EFB8u, attacker()) || !ask(2, fn::fighter_snap_ground_update_matrices_002A3B70, 0x0027EFC0u, victim())) return false;
        }
        if (!look_at(33, attacker(), victim(), {208u, 224u, 240u, 272u}, 0x0027F044u) || !look_at(35, victim(), attacker(), {160u, 176u, 192u, 256u}, 0x0027F0D0u)) return false;
        const bool struggled = ld8(get(combate::escena) + escena_cinematica_combate::forcejeo_en_curso) != 0u;
        c.f[12] = get(combate::escena_danio);
        cost(c, 6);
        if (!(struggled ? hit_after_struggle() : hit_plain())) return false;

        cost(c, 4);
        if (variant() != kGrab) {
            if (!ask(2, fn::fighter_hang_objects_002A7CD0, 0x0027F2BCu, attacker()) || !ask(2, fn::fighter_hang_objects_002A7CD0, 0x0027F2C4u, victim())) return false;
        }
        if (!ask(3, fn::object_copy_mat4_from_880_then_call_00156540, 0x0027F2D0u, attacker() + luchador::modelo)) return false;
        if (!ask(3, fn::object_copy_mat4_from_880_then_call_00156540, 0x0027F2DCu, victim() + luchador::modelo)) return false;
        if (!ask(3, fn::fighter_parts_fit_factory_boxes_0028D970, 0x0027F2E8u, attacker() + luchador::modelo)) return false;
        if (!ask(3, fn::fighter_parts_fit_factory_boxes_0028D970, 0x0027F2F4u, victim() + luchador::modelo)) return false;
        if (!ask(4, fn::fighter_set_invulnerable_time_002A4B40, 0x0027F304u, attacker(), kSafeTime) || !ask(4, fn::fighter_set_invulnerable_time_002A4B40, 0x0027F314u, victim(), kSafeTime)) return false;
        const bool alone = ld8(at(combate::sin_entrada)) != 0u;
        cost(c, 3);
        if (!alone && !hit_the_rest()) return false;
        return back_to_fight();
    }
    // Paso 15, lo ultimo: la camara, el tiempo, el reloj y la fase.
    bool back_to_fight() {
        const bool follow = ld8(at(combate::sin_entrada)) != 0u;
        cost(c, 3);
        if (follow) {
            if (!ask(3, fn::fight_camera_return_to_follow_00288BA0, 0x0027F3ECu, fight_camera(), attacker()) || !ask(2, fn::object_dispatch_by_state_value_00289400, 0x0027F3F4u, fight_camera())) return false;
            cost(c, 2);
        } else {
            if (!ask(3, fn::object_copy_fields_and_call_children_0027DBF0, 0x0027F408u, fight_camera(), fight_camera(camara_pelea::copia_respaldo_camara))) return false;
            cost(c, 1);
        }
        st8(at(combate::control_bloqueado), 0u);
        reset_time(at(combate::escala_tiempo));
        show_clock(true);
        st16(at(combate::escena_variante), u16(variante_bba::sin_bba));
        st32(at(combate::escena_victima), 0u);
        st32(at(combate::escena_atacante), 0u);
        leave_in_v1(c, fase_combate::pelea);
        st16(at(combate::fase), u16(fase_combate::pelea));
        st16(at(combate::paso), u16(paso_fase_combate::inicio_fase));
        st8(at(kSkipScene), 0u);
        cost(c, 19);
        if (!jump(0x0027ED1Cu)) return false;
        cost(c, 11);
        return true;
    }
};

// battle_phase_bba_scene_0027E360(a0 = combate): un cuadro del Big Bang Attack o de un agarre (combate::escena_variante = 9), un paso (combate::paso) por vez: camara lenta, pantalla tapada,
// carga de la escena con la fuerza de cada uno para el forcejeo, la escena, y al volver, el golpe y los dos frente a frente.
// MOD-HOOK: quien recibe el golpe y cuanto: `hit_after_struggle` y `hit_plain` (combate::escena_danio es el danio; kWonDamage, el factor si gano el que ataca).
// MOD-HOOK: cuanto empuja cada uno en el forcejeo: `set_pushes`. MOD-HOOK: saltear la escena: el byte kSkipScene del combate (lo prende el tutorial).
// MOD-HOOK: cuantos cuadros quedan a salvo al volver: kSafeTime. La camara lenta: kSlowFrom, kSlowTo y kSlowFrames.
bool battle_phase_bba_scene_0027E360(Cpu &c, std::uint32_t depth) {
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t frame = BigBangPhase::kFrame.open(c);
    for (std::uint32_t i = 0u; i < 3u; ++i) st32(frame + BigBangPhase::kSavedFloats + 4u * i, c.f[20 + i]);
    BigBangPhase scene{c, depth, frame};
    scene.self = self;
    const std::uint32_t step = ld16(scene.at(combate::paso));
    li(c, a2, step);  // sobra del original: llega hasta la primera llamada
    bool finished = true;
    const auto run = [&](int cycles, bool (BigBangPhase::*part)()) {
        cost(c, cycles);
        finished = (scene.*part)();
    };
    switch (step) {  // el original compara de 15 para abajo: por eso cada paso cuesta distinto
    case BigBangPhase::kResolve: run(13, &BigBangPhase::resolve); break;
    case BigBangPhase::kUnload: run(16, &BigBangPhase::unload); break;
    case BigBangPhase::kPlay: run(19, &BigBangPhase::play_scene); break;
    case BigBangPhase::kUncover: run(22, &BigBangPhase::uncover); break;
    case BigBangPhase::kLoad: run(25, &BigBangPhase::load); break;
    case BigBangPhase::kCover: run(28, &BigBangPhase::cover); break;
    case BigBangPhase::kSlowDown: run(31, &BigBangPhase::slow_down); break;
    case BigBangPhase::kStart: run(33, &BigBangPhase::start); break;
    default:
        leave_in_v1(c, BigBangPhase::kCover);
        cost(c, 46);
        break;
    }
    if (!finished) return true;
    for (std::uint32_t i = 0u; i < 3u; ++i) c.f[20 + i] = ld32(frame + BigBangPhase::kSavedFloats + 4u * i);
    return BigBangPhase::kFrame.close(c);
}

// ---- La pantalla de carga del combate ----

struct LoadingScreen {
    static constexpr OriginalFrame kFrame{128u, 0u, 6u};
    // El paso de la tarea (+0). Los que no estan aca solo mueven las particulas.
    static constexpr std::uint32_t kStart = 0u, kWaitChildren = 1u, kAskPack = 5u, kUnpack = 6u, kBuild = 7u, kReady = 11u, kFadeIn = 12u, kSounds = 15u;
    static constexpr std::uint32_t kCloseMenu = 1000u, kCover = 1001u, kFadeOut = 1010u, kWaitParticles = 1011u, kWaitChildrenEnd = 1012u, kDropFade = 1013u, kFinish = 1014u;
    // De la tarea, lo que no esta en tarea_carga_de_combate.
    static constexpr std::uint32_t kChildren = 60u, kMenuData = 76u, kChildIds = 80u, kChildData = 84u, kMenuBlock = 92u, kRequest = 112u, kPack = 116u, kParticles = 124u;
    static constexpr std::uint32_t kLastTime = 140u, kProgress = 144u, kSoundBank = 148u;
    static constexpr std::uint32_t kLoadingDone = 1u, kSoundsDone = 2u, kAbort = 0xFFFFFFFFu;  // kProgress
    static constexpr std::uint32_t kChildCount = 2u, kParticleCount = 80u;
    static constexpr std::uint32_t kChildPack = 84u, kChildLoaded = 88u;  // de cada tarea hija
    static constexpr std::uint32_t kObjectState = 48u, kObjectDead = 4u;
    // Los archivos y sus tamanios: un paquete por idioma y los nodos del menu.
    static constexpr std::uint32_t kPackFile = 2765u, kNodesFile = 2760u, kLanguages = 7u, kLanguageOffsets = 112u;  // la ultima, en la pila
    // Metodos de peticion_archivo.
    static constexpr std::uint32_t kDelete = 8u, kOpen = 12u, kRead = 20u, kBusy = 24u, kClose = 28u, kSize = 32u;
    static constexpr std::uint32_t kLanguageTable = dato::archivo_corrimiento_por_idioma;  // siete i16: lo que se suma a kPackFile
    // Datos del disco sin nombre en datos.inc. Los valores, en docs/v2/pelea_constantes_disco.md.
    static constexpr std::uint32_t kPictureIds = 0x0046A2E0u;     // veintinueve u16: que entrada del paquete va en cada lugar de tabla_escenas
    static constexpr std::uint32_t kSoundTable = 0x0046A320u;     // filas de cinco i16 hasta una que empieza con -1
    static constexpr std::uint32_t kPictures = 29u, kPicturesPerRound = 7u;
    // Los ecos de la lista de sonidos.
    static constexpr std::uint32_t kEchoes = 4u, kEchoDelay = 20u, kEchoFade = 32u, kSoundRow = 10u;
    static constexpr Float kFadeInTime{f32(3.0f)}, kSoundsTime{f32(240.0f)}, kCoverSpeed{f32(0.8f)}, kParticleSize{f32(5.0f)};

    Cpu &c;
    std::uint32_t depth, frame;
    Guest g{&c, depth};

    // Lo que sobrevive a las llamadas (y donde lo busca la traduccion).
    std::uint64_t &self = c.r[s0].d[0];  // la tarea
    std::uint64_t &one = c.r[s1].d[0];   // lo recien creado, o por donde va un bucle
    std::uint64_t &two = c.r[s2].d[0];
    std::uint64_t &three = c.r[s3].d[0], &four = c.r[s4].d[0], &echo = c.r[s5].d[0];

    std::uint32_t at(std::uint32_t field) const { return u32(self) + field; }
    std::uint32_t get(std::uint32_t field) const { return ld32(at(field)); }
    std::uint32_t child(std::uint32_t which) const { return get(kChildren + 4u * which); }
    std::uint64_t answer() const { return c.r[v0].d[0]; }
    static std::uint32_t signed16(std::uint32_t address) { return u32(i32(i16(ld16(address)))); }
    Float frame_time() const { return Float{ld32(dato::paso_tiempo_combate)}; }

    // Todo lo que devuelve bool: false = una llamada no volvio o hubo un corte, hay que salir sin tocar nada.
    template <class... A> bool ask(int cycles, std::uint32_t target, std::uint32_t back, A... values) {
        cost(c, cycles);
        return call_game(c, depth, target, back, values...);
    }
    bool jump(std::uint32_t resume) { return !cut_point(c, resume); }  // saltos del original donde el juego puede cortar
    void go_to(std::uint32_t step, int cycles) {
        st16(at(0u), u16(step));
        cost(c, cycles);
    }
    void next_step(int cycles) { go_to(ld16(at(0u)) + 1u, cycles); }

    // ---- los archivos ----

    template <class... A> bool ask_request(int cycles, std::uint32_t method, std::uint32_t back, A... values) {
        const std::uint32_t request = get(kRequest);
        return ask(cycles, ld32(ld32(request + peticion_archivo::tabla_virtual) + method), back, request, values...);
    }
    // Reserva `bytes` y deja el objeto en `one`; `made`, si habia memoria.
    bool allocate(std::uint32_t bytes, std::uint32_t back, bool &made) {
        if (!ask(2, fn::operator_new_00100590, back, bytes)) return false;
        one = answer();
        made = one != 0u;
        cost(c, 2);
        return true;
    }
    bool new_request(std::uint32_t back, std::uint32_t construct_back) {
        constexpr std::uint32_t kBytes = 20u;
        bool made = false;
        if (!allocate(kBytes, back, made)) return false;
        if (made && !ask(2, fn::file_request_construct_00154D40, construct_back, one)) return false;
        st32(at(kRequest), u32(one));
        return true;
    }
    // Averigua cuanto ocupa el archivo ya pedido, reserva el lugar (queda en `buffer`) y empieza a leerlo.
    bool read_request(std::uint32_t buffer, std::uint32_t size_back, std::uint32_t memory_back, std::uint32_t read_back) {
        if (!ask_request(5, kSize, size_back) || !ask(2, fn::memory_alloc_from_global_heap_00100270, memory_back, answer())) return false;
        st32(at(buffer), u32(answer()));
        if (!ask_request(8, kRead, read_back, get(buffer), 0, 0)) return false;
        next_step(4);
        return true;
    }
    // Termino la lectura? Entonces cierra la peticion y la borra.
    bool finish_request(std::uint32_t busy_back, std::uint32_t close_back, std::uint32_t delete_back, bool &finished) {
        if (!ask_request(5, kBusy, busy_back)) return false;
        cost(c, 2);
        finished = answer() == 0u;
        if (!finished) return true;
        if (!ask_request(5, kClose, close_back)) return false;
        cost(c, 3);
        if (get(kRequest) != 0u && !ask_request(4, kDelete, delete_back, 1)) return false;
        st32(at(kRequest), 0u);
        return true;
    }

    // Paso 0: dos tareas hijas, cada una con su numero (el lado) y lo que tiene que cargar.
    bool start() {
        constexpr std::uint32_t kPictureTable = 140u, kBytes = 92u, kStack = 1536u;                      // de una hija
        constexpr std::uint32_t kSide = 60u, kId = 64u, kData = 68u, kFirstOwn = 72u, kLastOwn = 84u;  // idem
        constexpr std::uint32_t kTableThree = dato::tv_carga_archivos_en_56, kTableTwo = 0x004BFD68u;
        if (!ask(47, fn::operator_new_array_00100480, 0x001D9B44u, kPictureTable)) return false;
        st32(at(tarea_carga_de_combate::tabla_escenas), u32(answer()));
        four = 0u;
        two = one = self;
        cost(c, 4);
        for (;;) {
            if (!ask(2, fn::operator_new_00100590, 0x001D9B5Cu, kBytes)) return false;
            three = answer();
            cost(c, 2);
            if (three != 0u) {
                if (!ask(3, fn::task_construct_00136ED0, 0x001DA4D8u, three, kStack)) return false;
                st32(u32(three) + tarea_base::tabla_virtual_terciaria, kTableThree);
                st32(u32(three) + tarea_base::tabla_virtual_secundaria, kTableTwo);
                st32(u32(three) + tarea_base::tabla_virtual, dato::tv_tarea_carga_archivos_4bfd74);
                for (std::uint32_t own = kFirstOwn; own <= kLastOwn; own += 4u) st32(u32(three) + own, 0u);
                cost(c, 14);
                if (!jump(0x001D9B68u)) return false;
            } else {
                cost(c, 1);
            }
            st32(u32(two) + kChildren, u32(three));
            const std::uint32_t data = ld32(u32(two) + kChildData), id = ld16(u32(one) + kChildIds), made = ld32(u32(two) + kChildren);
            st32(made + kSide, u32(four));
            st32(made + kId, id);
            st32(made + kData, data);
            st8(made + kChildLoaded, 0u);
            if (!ask(11, fn::task_add_child_00137320, 0x001D9B94u, self, ld32(u32(two) + kChildren))) return false;
            ++four;
            two = word(u32(two) + 4u);
            one = word(u32(one) + 2u);
            cost(c, 5);
            if (four == kChildCount) break;
            if (!jump(0x001D9B54u)) return false;
        }
        next_step(4);
        return true;
    }
    // Paso 1: espera a las dos hijas.
    bool wait_children() {
        cost(c, 43);
        for (std::uint32_t which = 0u; which < kChildCount; ++which) {
            cost(c, 4);
            if (ld8(child(which) + kChildLoaded) == 0u) return true;
        }
        go_to(kAskPack, 2);
        return true;
    }
    // Paso 5: pide el paquete del idioma elegido. El original copia primero la tabla a la pila.
    bool ask_pack() {
        cost(c, 40);
        if (!new_request(0x001D9BE8u, 0x001D9BF8u)) return false;
        cost(c, 5);
        li(c, a1, kLanguageTable);
        li(c, a0, frame + kLanguageOffsets);
        for (std::uint32_t left = kLanguages; left != 0u;) {
            st16(reg(c, a0), ld16(reg(c, a1)));
            li(c, v1, --left);
            li(c, a1, reg(c, a1) + 2u);
            li(c, a0, reg(c, a0) + 2u);
            cost(c, 7);
            if (left != 0u && !jump(0x001D9C0Cu)) return false;
        }
        const std::uint32_t language = ld16(reg(c, gp) - gp_::idioma_textos);
        if (!ask_request(9, kOpen, 0x001D9C4Cu, signed16(frame + kLanguageOffsets + 2u * language) + kPackFile)) return false;
        return read_request(tarea_carga_de_combate::bufer_comprimido, 0x001D9C60u, 0x001D9C68u, 0x001D9C88u);
    }
    // Paso 6: descomprime el paquete, le arma su cabecera y pide los nodos del menu.
    bool unpack() {
        constexpr std::uint32_t kPackBytes = 36u, kUnpackedSize = 8u;
        bool finished = false, made = false;
        cost(c, 37);
        if (!finish_request(0x001D9CACu, 0x001D9CC8u, 0x001D9CE4u, finished)) return false;
        if (!finished) return true;
        one = word(get(tarea_carga_de_combate::bufer_comprimido));
        if (!ask(4, fn::memory_alloc_from_global_heap_00100270, 0x001D9CF4u, ld32(u32(one) + kUnpackedSize))) return false;
        st32(at(tarea_carga_de_combate::archivo_descomprimido), u32(answer()));
        if (!ask(4, fn::decompress_then_10f6e0_001892C0, 0x001D9D04u, one, get(tarea_carga_de_combate::archivo_descomprimido))) return false;
        if (!ask(2, fn::operator_delete_array_00100380, 0x001D9D0Cu, get(tarea_carga_de_combate::bufer_comprimido))) return false;
        st32(at(tarea_carga_de_combate::bufer_comprimido), 0u);
        cost(c, 1);
        if (!allocate(kPackBytes, 0x001D9D18u, made)) return false;
        if (made) {
            if (!ask(2, fn::file_request_construct_00154D40, 0x001DA518u, one)) return false;
            st32(u32(one) + peticion_archivo::tabla_virtual, dato::tv_peticion_archivo);
            for (std::uint32_t own = 20u; own < kPackBytes; own += 4u) st32(u32(one) + own, 0u);
            cost(c, 9);
            if (!jump(0x001D9D20u)) return false;
        }
        st32(at(kPack), u32(one));
        if (!ask(4, fn::request_bind_header_00153FE0, 0x001D9D30u, get(kPack), get(tarea_carga_de_combate::archivo_descomprimido))) return false;
        if (!new_request(0x001D9D38u, 0x001D9D48u) || !ask_request(6, kOpen, 0x001D9D60u, kNodesFile)) return false;
        return read_request(tarea_carga_de_combate::tabla_nodos_menu, 0x001D9D74u, 0x001D9D7Cu, 0x001D9D9Cu);
    }

    // Entrada `index` de un paquete ya cargado.
    static std::uint32_t entry_of(std::uint32_t pack, std::uint32_t index) {
        constexpr std::uint32_t kOffsets = 20u, kData = 24u;
        return ld32(pack + kData) + ld32(ld32(pack + kOffsets) + 4u * index);
    }
    void set_picture(std::uint32_t place, std::uint32_t picture) { st32(get(tarea_carga_de_combate::tabla_escenas) + 4u * place, picture); }
    // Paso 7: los treinta y cinco dibujos, los nodos del menu y las particulas.
    bool build() {
        constexpr std::uint32_t kBlockBytes = 12u, kMenuBytes = 104u, kParticleBytes = 328u, kParticleOwn = 320u, kParticlePicture = 8u;
        constexpr std::uint32_t kChildEntries[] = {2u, 0u, 1u};
        bool finished = false, made = false;
        cost(c, 34);
        if (!finish_request(0x001D9DC0u, 0x001D9DDCu, 0x001D9DF8u, finished)) return false;
        if (!finished) return true;
        if (!ask(3, fn::relocate_entry_table_offsets_to_pointers_0025D510, 0x001D9E04u, get(tarea_carga_de_combate::tabla_nodos_menu))) return false;
        if (!ask(2, fn::operator_new_00100590, 0x001D9E0Cu, kBlockBytes)) return false;
        cost(c, 2);
        if (answer() != 0u) {
            for (std::uint32_t word_at = 0u; word_at < kBlockBytes; word_at += 4u) st32(u32(answer()) + word_at, 0u);
            cost(c, 4);
            if (!jump(0x001D9E14u)) return false;
        }
        st32(at(kMenuBlock), u32(answer()));
        cost(c, 5);

        // De a siete por vuelta; si se corta, la traduccion sigue con a0 = cuantos van, v0 = donde escribe y v1 = por donde lee.
        for (std::uint32_t place = 0u; place < kPictures - 1u;) {
            for (const std::uint32_t end = place + kPicturesPerRound; place < end; ++place) set_picture(place, entry_of(get(kPack), ld16(kPictureIds + 2u * place)));
            li(c, a0, place);
            li(c, v0, 4u * place);
            li(c, v1, kPictureIds + 2u * place);
            cost(c, 82);
            if (place < kPictures - 1u && !jump(0x001D9E28u)) return false;
        }
        set_picture(kPictures - 1u, entry_of(get(kPack), ld16(kPictureIds + 2u * (kPictures - 1u))));
        for (std::uint32_t i = 0u; i < kChildCount * 3u; ++i) set_picture(kPictures + i, entry_of(ld32(child(i / 3u) + kChildPack), kChildEntries[i % 3u]));

        st32(get(kMenuBlock) + 8u, get(tarea_carga_de_combate::tabla_escenas));
        st32(get(kMenuBlock) + 4u, get(kMenuData));
        cost(c, 70);
        if (!allocate(kMenuBytes, 0x001DA090u, made)) return false;
        if (made && !ask(3, fn::construct_0025E240, 0x001DA0A4u, one, 1)) return false;
        st32(at(tarea_carga_de_combate::gestor_nodos_menu), u32(one));
        const auto menu = [&] { return get(tarea_carga_de_combate::gestor_nodos_menu); };
        if (!ask(3, fn::clear_fields_32_34_and_first_target_0025E010, 0x001DA0B0u, menu()) || !ask(3, fn::set_word_at_8_0025D9E0, 0x001DA0BCu, menu(), get(kMenuBlock))) return false;
        if (!ask(3, fn::menu_create_typed_node_coroutine_0025DD90, 0x001DA0C8u, menu(), get(tarea_carga_de_combate::tabla_nodos_menu))) return false;
        if (!ask(2, fn::menu_init_node_list_entries_0025DAF0, 0x001DA0D0u, menu())) return false;

        if (!ask(2, fn::operator_new_00100590, 0x001DA0D8u, kParticleBytes)) return false;
        cost(c, 2);
        const std::uint64_t particles = answer();
        if (particles != 0u) {
            constexpr std::uint32_t kPerRound = 8u;
            st32(u32(particles) + kParticleOwn, 0u);
            c.r[a0].d[0] = particles;
            cost(c, 3);
            for (std::uint32_t done = 0u; done < kParticleCount;) {
                for (std::uint32_t i = 0u; i < kPerRound; ++i) st32(reg(c, a0) + 4u * i, 0u);
                done += kPerRound;
                li(c, a1, done);
                li(c, a0, reg(c, a0) + 4u * kPerRound);
                cost(c, 12);
                if (done < kParticleCount && !jump(0x001DA558u)) return false;
            }
            st32(at(kParticles), u32(particles));
            cost(c, 2);
            if (!jump(0x001DA0E4u)) return false;
        } else {
            st32(at(kParticles), 0u);
            cost(c, 1);
        }
        if (!ask(10, fn::particles2d_construct_001DB070, 0x001DA10Cu, get(kParticles), entry_of(get(kPack), kParticlePicture), get(kMenuData), kParticleSize)) return false;
        std::uint32_t nodes = menu();
        cost(c, 3);
        if (nodes != 0u) {
            nodes = ld32(nodes);
            cost(c, 1);
        }
        if (!ask(2, fn::task_add_child_00137320, 0x001DA124u, self, nodes)) return false;
        go_to(kReady, 3);
        return true;
    }
    // Paso 11: avisa que ya cargo todo.
    bool ready() {
        cost(c, 31);
        st32(at(kProgress), kLoadingDone);
        st32(at(tarea_carga_de_combate::tiempo_acumulado), 0u);
        st32(at(kLastTime), 0u);
        next_step(8);
        return true;
    }

    // ---- la animacion ----

    // Llama al metodo `method` de cada particula.
    bool tell_particles(std::uint32_t method, std::uint32_t back, std::uint32_t again) {
        constexpr std::uint32_t kSprite = 4u, kSpriteTable = 8u;
        one = word(get(kParticles));
        two = 0u;
        cost(c, 2);
        for (;;) {
            const std::uint32_t sprite = ld32(ld32(u32(one)) + kSprite);
            if (!ask(6, ld32(ld32(sprite + kSpriteTable) + method), back, sprite)) return false;
            ++two;
            one = word(u32(one) + 4u);
            cost(c, 4);
            if (two == kParticleCount) return true;
            if (!jump(again)) return false;
        }
    }
    Float add_time() {
        const Float now = g.add(g.read_float(at(tarea_carga_de_combate::tiempo_acumulado)), frame_time());
        g.write_float(at(tarea_carga_de_combate::tiempo_acumulado), now);
        return now;
    }
    bool at_most(Float x, Float y) {
        const bool result = fp::key(x.bits) <= fp::key(y.bits);
        fpu_compare(c, result);
        return result;
    }
    // Paso 12: a los kFadeInTime cuadros aparecen las particulas.
    bool fade_in() {
        constexpr std::uint32_t kShow = 40u;
        cost(c, 28);
        const bool waiting = at_most(add_time(), kFadeInTime);
        leave_in_f0(c, kFadeInTime);
        cost(c, 10);
        if (waiting) return true;
        if (!tell_particles(kShow, 0x001DA198u, 0x001DA180u)) return false;
        st8(at(tarea_carga_de_combate::particulas_activas), 1u);
        go_to(kSounds, 5);
        return true;
    }
    // Una fila de la lista de sonidos (`one`), si le toca en este cuadro: cuadro, sonido, clase, volumen y lado. Cada eco va 20 cuadros despues y 32 mas bajo; los de clase 1 se repiten y
    // se cortan solos, los demas suenan solo en la primera vuelta.
    bool play_sound() {
        constexpr std::uint32_t kSound = 2u, kKind = 4u, kVolume = 6u, kPan = 8u, kRepeats = 1u, kStopTime = 500u;
        const Float when = g.from_int(u32(three) + signed16(u32(one)));
        cost(c, 9);
        if (at_most(when, g.read_float(at(kLastTime)))) return true;
        cost(c, 4);
        if (!at_most(when, g.read_float(at(tarea_carga_de_combate::tiempo_acumulado)))) return true;
        li(c, a2, signed16(u32(one) + kVolume) - u32(two));
        cost(c, 4);
        if (i32(reg(c, a2)) < 0) {
            li(c, a2, 0u);
            cost(c, 2);
            if (!jump(0x001DA248u)) return false;
        } else {
            cost(c, 1);
        }
        const bool repeats = signed16(u32(one) + kKind) == kRepeats;
        cost(c, 4);
        if (!repeats) {
            cost(c, 2);
            if (echo != 0u) return true;
            cost(c, 2);
        }
        if (!ask(4, fn::sound_bank_play_001CC8C0, 0x001DA5A8u, get(kSoundBank), signed16(u32(one) + kSound), reg(c, a2), signed16(u32(one) + kPan))) return false;
        cost(c, 4);
        if (repeats) {
            if (!ask(3, fn::stop_entry_001CC730, 0x001DA5C4u, get(kSoundBank), answer(), kStopTime)) return false;
            cost(c, 1);
        }
        return true;
    }
    // Paso 15: los sonidos que caen en este cuadro. A los kSoundsTime cuadros avisa que ya se puede seguir.
    bool sounds() {
        constexpr std::uint32_t kEnd = 0xFFFFFFFFu;
        cost(c, 25);
        echo = three = two = 0u;
        st32(at(kLastTime), get(tarea_carga_de_combate::tiempo_acumulado));
        add_time();
        cost(c, 10);
        for (;;) {
            four = 0u;
            cost(c, 5);
            if (signed16(kSoundTable) != kEnd) {
                one = word(kSoundTable);
                cost(c, 2);
                for (;;) {
                    if (!play_sound()) return false;
                    one = word(u32(one) + kSoundRow);
                    ++four;
                    cost(c, 5);
                    if (signed16(u32(one)) == kEnd) break;
                    if (!jump(0x001DA200u)) return false;
                }
                cost(c, 1);
            }
            ++echo;
            three += kEchoDelay;
            two += kEchoFade;
            cost(c, 5);
            if (echo == kEchoes) break;
            if (!jump(0x001DA1E4u)) return false;
        }
        const bool going = at_most(g.read_float(at(tarea_carga_de_combate::tiempo_acumulado)), kSoundsTime);
        leave_in_f0(c, kSoundsTime);
        cost(c, 7);
        if (!going) {
            st32(at(kProgress), kSoundsDone);
            next_step(6);
        }
        return jump(0x001DA4A8u);
    }

    // ---- la salida (el paso 1000 lo pone quien la usa) ----

    // Paso 1000: cierra el menu y empieza a fundir la pantalla.
    bool close_menu() {
        constexpr std::uint32_t kClosing = 0xFFFFFFFEu, kFadeBytes = 400u, kSprite = 64u, kFadeTable = 388u;
        constexpr std::uint32_t kFadeDepth = 31728u;  // de gp
        bool made = false;
        if (!ask(25, fn::menu_children_call_method_136_with_zero_0025D940, 0x001DA274u, get(tarea_carga_de_combate::gestor_nodos_menu), kClosing)) return false;
        if (!allocate(kFadeBytes, 0x001DA27Cu, made)) return false;
        if (made) {
            st32(u32(one) + kFadeTable, dato::tv_caja_ventana);
            for (std::uint32_t part = 16u; part < kSprite; part += 4u) st32(u32(one) + part, part % 16u == 12u ? kOne.bits : 0u);  // tres colores negros opacos
            if (!ask(19, fn::sprite_quad_construct_with_vertex_block_0014AD90, 0x001DA674u, u32(one) + kSprite, 1)) return false;
            for (std::uint32_t own = 368u; own < 384u; own += 4u) st32(u32(one) + own, 0u);
            st8(u32(one) + 384u, 0u);
            cost(c, 6);
            if (!jump(0x001DA284u)) return false;
        }
        st32(at(tarea_carga_de_combate::fundido_pantalla), u32(one));
        const auto fade = [&] { return get(tarea_carga_de_combate::fundido_pantalla); };
        if (!ask(3, fn::object_init_rect_from_global_00189070, 0x001DA290u, fade())) return false;
        if (!ask(4, fn::sprite_set_depth_0014C5F0, 0x001DA2A0u, fade() + kSprite, Float{ld32(reg(c, gp) - kFadeDepth)}) || !ask(2, fn::get_game_001363C0, 0x001DA2A8u)) return false;
        std::uint32_t tasks = ld32(u32(answer()) + juego::camara_principal);
        cost(c, 3);
        if (tasks != 0u) {
            tasks += camara::gestor_tareas;
            cost(c, 1);
        }
        if (!ask(4, fn::screen_fade_start_00188F20, 0x001DA2C8u, fade(), tasks, Float{ld32(dato::paso_fundido_pantalla)})) return false;
        next_step(4);
        return true;
    }
    // Paso 1001
    bool cover() {
        const Float speed = g.mul(kCoverSpeed, frame_time());
        if (!ask(27, fn::screen_fade_update_00188AC0, 0x001DA2F8u, get(tarea_carga_de_combate::fundido_pantalla), speed)) return false;
        if (!ask(2, fn::screen_fade_is_done_00188A10, 0x001DA300u, get(tarea_carga_de_combate::fundido_pantalla))) return false;
        cost(c, 2);
        if (answer() != 0u) go_to(kFadeOut, 3);
        return true;
    }
    // Paso 1010: apaga los nodos y las particulas, y en el mismo cuadro sigue con el 1011.
    bool fade_out() {
        constexpr std::uint32_t kHide = 44u;
        if (!ask(18, fn::menu_typed_nodes_call_method_232_0025DA80, 0x001DA31Cu, get(tarea_carga_de_combate::gestor_nodos_menu))) return false;
        if (!tell_particles(kHide, 0x001DA33Cu, 0x001DA324u)) return false;
        st8(at(tarea_carga_de_combate::particulas_activas), 0u);
        next_step(4);
        return wait_particles();
    }
    // Paso 1011: cuando todas las particulas y todos los nodos terminaron, les pide a las hijas y al menu que se vayan. Sigue con el 1012.
    bool wait_particles() {
        constexpr std::uint32_t kSprite = 4u, kLoader = 12u, kLoaderTable = 16u, kIsDone = 24u;
        one = word(get(kParticles));
        two = 0u;
        cost(c, 2);
        for (;;) {
            const std::uint32_t loader = ld32(ld32(ld32(u32(one)) + kSprite) + kLoader);
            if (!ask(7, ld32(ld32(loader + kLoaderTable) + kIsDone), 0x001DA380u, loader)) return false;
            cost(c, 2);
            if (answer() == 0u) {
                cost(c, 4);
                return true;
            }
            ++two;
            one = word(u32(one) + 4u);
            cost(c, 4);
            if (two == kParticleCount) break;
            if (!jump(0x001DA364u)) return false;
        }
        cost(c, 3);
        if (!ask(2, fn::all_kind2_0025D9F0, 0x001DA3B4u, get(tarea_carga_de_combate::gestor_nodos_menu))) return false;
        cost(c, 2);
        if (answer() == 0u) return true;
        st16(ld32(get(tarea_carga_de_combate::gestor_nodos_menu)), u16(kObjectDead));
        for (std::uint32_t which = 0u; which < kChildCount; ++which) st16(child(which), u16(kCloseMenu));  // el 1000 de una hija tambien es irse
        next_step(12);
        return wait_children_end();
    }
    // Paso 1012: espera que se hayan ido. Sigue con el 1013. No llama a nadie: si se corta, la traduccion sigue con a0 a a3.
    bool wait_children_end() {
        c.r[a3].d[0] = 1u;
        c.r[a2].d[0] = 0u;
        c.r[a1].d[0] = self;
        li(c, a0, kObjectDead);
        cost(c, 4);
        for (std::uint32_t which = 0u; which < kChildCount;) {
            cost(c, 4);
            if (ld32(child(which) + kObjectState) != kObjectDead) {
                c.r[a3].d[0] = 0u;
                cost(c, 2);
                if (!jump(0x001DA41Cu)) return false;
                cost(c, 2);
                return true;
            }
            li(c, a2, ++which);
            li(c, a1, reg(c, a1) + 4u);
            cost(c, 4);
            if (which < kChildCount && !jump(0x001DA3FCu)) return false;
        }
        cost(c, 8);
        if (ld32(ld32(get(tarea_carga_de_combate::gestor_nodos_menu)) + kObjectState) != kObjectDead) return true;
        next_step(3);
        return drop_fade();
    }
    // Paso 1013
    bool drop_fade() {
        constexpr std::uint32_t kFadeTable = 388u, kLeave = 12u;
        const std::uint32_t fade = get(tarea_carga_de_combate::fundido_pantalla);
        if (!ask(5, ld32(ld32(fade + kFadeTable) + kLeave), 0x001DA45Cu, fade)) return false;
        next_step(4);
        return true;
    }
    // Paso 1014: cuando el fundido solto lo suyo, libera todo y se da de baja.
    bool finish() {
        constexpr std::uint32_t kLoader = 76u, kLoaderTable = 16u, kIsDone = 24u;
        const std::uint32_t loader = ld32(get(tarea_carga_de_combate::fundido_pantalla) + kLoader);
        if (!ask(6, ld32(ld32(loader + kLoaderTable) + kIsDone), 0x001DA484u, loader)) return false;
        cost(c, 2);
        if (answer() == 0u) return true;
        if (!ask(2, fn::loading_screen_release_001DA730, 0x001DA494u, self) || !ask(2, fn::call_136980_if_set_then_136cf0_00136940, 0x001DA49Cu, self)) return false;
        next_step(3);
        return true;
    }

    // Un cuadro. Los ciclos de cada paso empiezan con lo que tarda el original en encontrarlo: compara de 1014 para abajo.
    bool run_step(std::uint32_t step, bool &known) {
        const auto after = [&](int cycles, bool (LoadingScreen::*part)()) {
            cost(c, cycles);
            return (this->*part)();
        };
        switch (step) {
        case kFinish: return after(4, &LoadingScreen::finish);
        case kDropFade: return after(7, &LoadingScreen::drop_fade);
        case kWaitChildrenEnd: return after(10, &LoadingScreen::wait_children_end);
        case kWaitParticles: return after(13, &LoadingScreen::wait_particles);
        case kFadeOut: return fade_out();
        case kCover: return cover();
        case kCloseMenu: return close_menu();
        case kSounds: return sounds();
        case kFadeIn: return fade_in();
        case kReady: return ready();
        case kBuild: return build();
        case kUnpack: return unpack();
        case kAskPack: return ask_pack();
        case kWaitChildren: return wait_children();
        case kStart: return start();
        default:
            known = false;
            cost(c, 47);
            return true;
        }
    }
    // Al final de cualquier paso, si estan prendidas, mueve las particulas.
    bool move_particles() {
        const std::uint32_t active = ld8(at(tarea_carga_de_combate::particulas_activas));
        leave_in_v1(c, active);
        cost(c, 2);
        if (active != 0u) {
            if (!ask(4, fn::particles2d_update_001DAED0, 0x001DA6A4u, get(kParticles), frame_time())) return false;
            cost(c, 2);
            if (!jump(0x001DA4B4u)) return false;
        }
        cost(c, 10);
        return true;
    }
};

// combat_loading_screen_task_update_001D9A50(a0 = tarea_carga_de_combate): un cuadro de la pantalla de carga: crea dos tareas que cargan lo de cada lado, trae los dibujos del idioma
// elegido, muestra el menu y las particulas, y toca una lista de sonidos. +144 dice como va: 1 = ya cargo, 2 = ya sonaron, -1 = dejarla. El paso 1000, que lo pone otro, empieza la salida.
// MOD-HOOK: cuanto tarda en aparecer: LoadingScreen::kFadeInTime (3 cuadros). MOD-HOOK: cuanto dura como minimo: kSoundsTime (240).
// MOD-HOOK: los sonidos y sus ecos: la lista kSoundTable, kEchoes, kEchoDelay y kEchoFade. MOD-HOOK: los archivos: kPackFile (mas el idioma) y kNodesFile.
bool combat_loading_screen_task_update_001D9A50(Cpu &c, std::uint32_t depth) {
    const std::uint64_t self = c.r[a0].d[0];
    LoadingScreen screen{c, depth, LoadingScreen::kFrame.open(c)};
    screen.self = self;
    const std::uint32_t progress = screen.get(LoadingScreen::kProgress);
    li(c, a1, progress);  // sobra del original, como el paso mas abajo: llega hasta la primera llamada
    cost(c, 12);
    if (progress == LoadingScreen::kAbort) {
        if (!screen.ask(2, fn::call_136980_if_set_then_136cf0_00136940, 0x001DA4C4u, self)) return true;
        cost(c, 11);
        return LoadingScreen::kFrame.close(c);
    }
    const std::uint32_t step = ld16(screen.at(0u));
    li(c, a1, step);
    bool known = true;
    if (!screen.run_step(step, known)) return true;
    if (known) cost(c, 1);
    if (!screen.move_particles()) return true;
    return LoadingScreen::kFrame.close(c);
}

// ---- La resurreccion, vista desde el combate (fase_combate::escena_resurreccion) ----

struct RebornPhase {
    // La pila guarda ademas, abajo de todo, el decimal conservado.
    static constexpr OriginalFrame kFrame{224u, 16u, 3u};
    // combate::paso en esta fase. Los demas no hacen nada.
    static constexpr std::uint32_t kStopMusic = 0u, kCountDown = 1u, kStartFade = 2u, kFadeOut = 3u, kDarkness = 4u, kLoad = 10u, kPlay = 11u, kRelease = 20u, kBack = 21u;
    // Del combate: los dos que reciben los metodos que apagan y encienden, el fundido de pantalla, el velo, y si el caido se levanto (lo anota el paso 20 y lo gasta el 21).
    static constexpr std::uint32_t kOwnerOne = 116u, kOwnerTwo = 120u, kFade = 128u, kVeil = 132u, kGotUp = 2192u;
    static constexpr std::uint32_t kTeams = 2u, kTeamObject = 12u, kTeamOff = 40u, kTeamIsOff = 44u, kTeamOn = 36u;
    static constexpr std::uint32_t kNoVoice = 0xFFFFFFFFu, kVoiceBytes = 40u;
    static constexpr std::uint32_t kStrongEffect = 9u;  // con este efecto de estado se aprieta el doble
    static constexpr Float kTwo{f32(2.0f)}, kFullCosmo{f32(200.0f)}, kDarkFrames{f32(60.0f)};
    // Datos del disco sin nombre en datos.inc. Los valores, en docs/v2/pelea_constantes_disco.md.
    static constexpr std::uint32_t kFadeFrames = 0x00470180u;                       // cuadros del fundido a negro
    static constexpr std::uint32_t kPushFrom = 0x0046F7F0u, kPushTo = 0x0046F7F8u;  // cuanto cuenta cada boton sin cosmo y con 200
    static constexpr std::uint32_t kGetUpScore = 0x00480718u;                       // lo que suma quien se levanta

    Cpu &c;
    std::uint32_t depth, frame;
    Guest g{&c, depth};

    // Lo que sobrevive a las llamadas (y donde lo busca la traduccion).
    std::uint64_t &self = c.r[s0].d[0];   // el combate
    std::uint64_t &one = c.r[s1].d[0];    // segun el paso: el lugar del reloj, un equipo, la voz, un nodo, cuantas veces se levanto
    std::uint64_t &other = c.r[s2].d[0];  // cuantos faltan apagarse, o el reproductor de voces

    std::uint32_t at(std::uint32_t field) const { return u32(self) + field; }
    std::uint32_t get(std::uint32_t field) const { return ld32(at(field)); }
    std::uint32_t survivor() const { return get(combate::escena_atacante); }
    std::uint32_t fallen() const { return get(combate::escena_victima); }
    std::uint32_t fight_camera(std::uint32_t field = 0u) const { return at(combate::camara_pelea + field); }
    std::uint32_t fade() const { return ld32(get(kFade)); }
    std::uint32_t voice_id() const { return fight_camera(camara_pelea::id_flujo); }
    std::uint64_t answer() const { return c.r[v0].d[0]; }
    static std::uint32_t method(std::uint32_t object, std::uint32_t table, std::uint32_t which) { return ld32(ld32(object + table) + which); }

    // Todo lo que devuelve bool: false = una llamada no volvio o hubo un corte, hay que salir sin tocar nada.
    template <class... A> bool ask(int cycles, std::uint32_t target, std::uint32_t back, A... values) {
        cost(c, cycles);
        return call_game(c, depth, target, back, values...);
    }
    bool jump(std::uint32_t resume) { return !cut_point(c, resume); }  // saltos del original donde el juego puede cortar
    bool stay() {
        cost(c, 7);
        return true;
    }
    void advance() {
        const std::uint32_t next = ld16(at(combate::paso)) + 1u;
        leave_in_v1(c, next);
        st16(at(combate::paso), u16(next));
    }
    bool next_step() {
        advance();
        cost(c, 12);
        return true;
    }
    bool go_to(std::uint32_t step) {
        leave_in_v1(c, step);
        st16(at(combate::paso), u16(step));
        cost(c, 11);
        return true;
    }
    // Llama a `target` con el fundido de pantalla, donde se dibuja y la velocidad.
    bool move_fade(int cycles, std::uint32_t target, std::uint32_t game_back, std::uint32_t back, Float speed) {
        if (!ask(2, fn::get_game_001363C0, game_back)) return false;
        std::uint32_t tasks = ld32(u32(answer()) + juego::camara_principal);
        cost(c, 3);
        if (tasks != 0u) {
            tasks += camara::gestor_tareas;
            cost(c, 1);
        }
        return ask(cycles, target, back, fade(), tasks, speed);
    }
    bool update_fade(int cycles, std::uint32_t back, Float time) { return ask(cycles, fn::screen_fade_update_00188AC0, back, fade(), time); }
    // Llama al metodo `which` de un equipo (`one`).
    template <class... A> bool call_team(int cycles, std::uint32_t which, std::uint32_t back, A... values) {
        const std::uint32_t team = at(combate::equipos) + u32(one) * kTeamBytes;
        return ask(cycles, method(team, kTeamObject, which), back, team, values...);
    }
    // Apaga o enciende los dos equipos; `again` es donde el original vuelve a empezar.
    bool switch_teams(std::uint32_t which, std::uint32_t back, std::uint32_t again) {
        one = 0u;
        cost(c, 1);
        for (;;) {
            if (!call_team(10, which, back, get(kOwnerTwo))) return false;
            ++one;
            cost(c, 5);
            if (one == kTeams) return true;
            if (!jump(again)) return false;
        }
    }
    bool switch_stage(std::uint32_t which, std::uint32_t back) {
        const std::uint32_t stage = get(combate::escenario);
        cost(c, 3);
        return stage == 0u || ask(5, method(stage, tarea_escenario::tabla_virtual, which), back, stage, get(kOwnerOne), get(kOwnerTwo));
    }

    // Paso 0.
    bool stop_music() {
        if (!ask(2, fn::combat_reset_veil_time_and_sound_0027E220, 0x0027D398u, self)) return false;
        return next_step();
    }
    // Paso 1: la pelea sigue mientras corre la cuenta.
    bool count_down() {
        if (!ask(2, fn::battle_update_00281200, 0x0027D3B0u, self) || !ask(2, fn::combat_update_timer_with_periodic_sound_0027DFB0, 0x0027D3B8u, self)) return false;
        cost(c, 2);
        return answer() == 0u ? stay() : next_step();
    }
    // Paso 2: empieza el fundido. Sigue en el mismo cuadro.
    bool start_fade() {
        if (!move_fade(11, fn::object_reset_rows_update_float_diffs_and_notify_00188CB0, 0x0027D3D8u, 0x0027D414u, g.div(kOne, g.read_float(kFadeFrames)))) return false;
        advance();
        cost(c, 3);
        return fade_out();
    }
    // Paso 3: cuando la pantalla quedo tapada, apaga todo.
    bool fade_out() {
        constexpr std::uint32_t kQueue = 256u, kQueueTable = 16u, kQueueMethod = 28u, kStageOff = 136u;
        if (!update_fade(5, 0x0027D434u, g.read_float(dato::paso_tiempo_combate)) || !ask(3, fn::screen_fade_is_done_00188A10, 0x0027D440u, fade())) return false;
        cost(c, 2);
        if (answer() == 0u) return stay();
        st32(u32(one), 0u);
        const std::uint32_t queue = ld32(ld32(get(kVeil)) + kQueue);
        if (!ask(8, method(queue, kQueueTable, kQueueMethod), 0x0027D468u, queue, 1) || !ask(2, fn::combat_release_fighters_and_effects_0027F980, 0x0027D470u, self)) return false;
        if (!switch_stage(kStageOff, 0x0027D490u) || !switch_teams(kTeamOff, 0x0027D4BCu, 0x0027D494u)) return false;
        return next_step();
    }
    // Paso 4: un rato a oscuras; despues guarda donde estaban los dos y la camara.
    bool darkness() {
        const Float now = g.add(g.read_float(u32(one)), g.read_float(at(combate::dt)));
        const bool waiting = less_or_equal(c, now, kDarkFrames);
        g.write_float(u32(one), now);
        leave_in_v1(c, kDarkFrames.bits);
        leave_in_f0(c, kDarkFrames);
        cost(c, 9);
        if (waiting) return stay();
        if (!ask(2, fn::fighter_prepare_for_scene_002929E0, 0x0027D50Cu, survivor()) || !ask(2, fn::fighter_prepare_for_scene_002929E0, 0x0027D514u, fallen())) return false;
        if (!ask(3, fn::object_snapshot_mat4_and_flags_0027B8A0, 0x0027D520u, fight_camera(camara_pelea::colocacion_atacante), survivor())) return false;
        if (!ask(3, fn::object_snapshot_mat4_and_flags_0027B8A0, 0x0027D52Cu, fight_camera(camara_pelea::colocacion_victima), fallen())) return false;
        if (!ask(3, fn::object_copy_fields_and_call_children_0027DBF0, 0x0027D538u, fight_camera(camara_pelea::copia_respaldo_camara), fight_camera())) return false;
        return go_to(kLoad);
    }

    // Paso 10: cuando los equipos y el escenario terminaron de apagarse, prepara la escena.
    bool load() {
        constexpr std::uint32_t kStageIsOff = 124u, kTimesAt = 220u;
        other = one = 0u;
        cost(c, 2);
        const auto count_pending = [&](int cycles) {
            cost(c, 3);
            if ((answer() & 0xFFu) != 0u) return;
            ++other;
            cost(c, cycles);
        };
        for (;;) {
            if (!call_team(9, kTeamIsOff, 0x0027D570u)) return false;
            count_pending(3);
            ++one;
            cost(c, 5);
            if (one == kTeams) break;
            if (!jump(0x0027D54Cu)) return false;
        }
        const std::uint32_t stage = get(combate::escenario);
        cost(c, 3);
        if (stage != 0u) {
            if (!ask(4, method(stage, tarea_escenario::tabla_virtual, kStageIsOff), 0x0027D5B8u, stage)) return false;
            count_pending(2);
        }
        leave_in_v1(c, other);
        cost(c, 3);
        if (other != 0u) return stay();

        if (!ask(4, fn::object_select_entry_by_code_00155110, 0x0027D5E8u, fallen() + luchador::modelo, 0) || !ask(2, fn::fighter_detach_hung_objects_002A7C70, 0x0027D5F0u, fallen())) return false;
        one = ld16(fallen() + luchador::veces_resucitado);
        if (!ask(3, fn::get_word_at_88_002B0C20, 0x0027D5FCu, fallen())) return false;
        st32(frame + kTimesAt, ld16(u32(answer()) + 60u));
        if (!ask(7, fn::reborn_load_scene_001D42A0, 0x0027D618u, get(combate::escena), frame + kTimesAt, fallen(), one)) return false;
        if (!ask(6, fn::combat_set_words_344_and_348_001D4480, 0x0027D630u, get(combate::escena), ld32(survivor() + luchador::control), ld32(fallen() + luchador::control))) return false;
        if (!ask(4, fn::object_init_children_and_allocate_block_001D1880, 0x0027D640u, get(combate::escena), get(kOwnerOne), get(combate::camara))) return false;
        if (!set_push()) return false;
        if (!move_fade(5, fn::object_reset_rows_update_float_diffs_b_00188E40, 0x0027D6ACu, 0x0027D6D0u, g.read_float(dato::paso_fundido_pantalla))) return false;
        return next_step();
    }
    // Cuanto cuenta cada boton que apriete el caido: de kPushFrom a kPushTo segun el cosmo que tenia, y el doble con kStrongEffect.
    bool set_push() {
        const std::uint32_t status = fallen() + luchador::estado;
        const Float least = g.read_float(kPushFrom), most = g.read_float(kPushTo), cosmo = g.read_float(status + estado_luchador::cosmo_al_iniciar_bba);
        c.f[20] = g.mul_add(least, g.sub(most, least), g.div(cosmo, kFullCosmo)).bits;
        if (!ask(18, fn::fighter_status_has_effect_002B3C50, 0x0027D688u, status, kStrongEffect)) return false;
        cost(c, 2);
        if (answer() != 0u) {
            c.f[20] = g.mul(Float{c.f[20]}, kTwo).bits;
            cost(c, 4);
        }
        st32(get(combate::escena) + escena_cinematica_combate::fuerza_primero, c.f[20]);
        cost(c, 1);  // los otros dos, en move_fade
        return true;
    }

    // Paso 11: la escena, hasta que termina. Cada vez que alguien ya se levanto, los botones ayudan menos.
    bool play() {
        if (!update_fade(5, 0x0027D6F4u, g.read_float(dato::paso_tiempo_combate))) return false;
        const std::uint32_t help = dato::resurreccion_ayuda_por_vez + 4u * ld16(fallen() + luchador::veces_resucitado);
        if (!ask(8, fn::scene_reborn_run_sequence_001D0700, 0x0027D714u, get(combate::escena), help)) return false;
        cost(c, 2);
        return answer() != 0u ? stay() : go_to(kRelease);
    }
    // Paso 20: anota si se levanto y suelta la escena.
    bool release() {
        const bool got_up = ld8(get(combate::escena) + escena_cinematica_combate::forcejeo_en_curso) != 0u;
        cost(c, 4);
        if (got_up) {
            if (!pay_for_life()) return false;
        } else {
            if (!move_fade(5, fn::object_reset_rows_and_notify_00189000, 0x0027D740u, 0x0027D764u, g.read_float(dato::paso_fundido_pantalla))) return false;
            st8(at(kGotUp), 0u);
            cost(c, 1);
        }
        if (!ask(3, fn::reborn_hide_scene_001D1780, 0x0027D774u, get(combate::escena), get(kOwnerOne))) return false;
        if (!update_fade(4, 0x0027D784u, kZero)) return false;
        return next_step();
    }
    bool pay_for_life() {
        constexpr std::uint32_t kMostTimes = 4u;
        if (!ask(2, fn::fighter_restore_life_after_revive_002A4E20, 0x0027DA30u, fallen())) return false;
        const std::uint32_t times_at = fallen() + luchador::veces_resucitado, times = u16(ld16(times_at) + 1u);
        st16(times_at, u16(times));
        cost(c, 8);
        if (times >= kMostTimes) {
            st16(times_at, u16(kMostTimes));
            cost(c, 3);
            if (!jump(0x0027DA50u)) return false;
        }
        if (!ask(5, fn::combat_stats_add_to_valid_total_003B5340, 0x0027DA64u, fallen() + luchador::registro_combate, ld16(kGetUpScore))) return false;
        if (!move_fade(5, fn::object_reset_rows_update_float_diffs_b_00188E40, 0x0027DA6Cu, 0x0027DA90u, g.read_float(dato::paso_fundido_pantalla))) return false;
        st8(at(kGotUp), 1u);
        cost(c, 3);
        return jump(0x0027D768u);
    }

    // Paso 21, el sonido: baja la voz que habia, corta los sonidos y vuelve a poner la musica de la pelea.
    bool drop_voice() {
        constexpr std::uint32_t kLevelAt = 216u;
        const std::uint32_t voice = ld32(voice_id());
        cost(c, 4);
        if (voice == kNoVoice) return true;
        st32(frame + kLevelAt, 0u);
        one = word(voice);
        if (!ask(3, fn::get_game_001363C0, 0x0027DAB4u) || !ask(2, fn::get_game_001363C0, 0x0027DABCu)) return false;
        const std::uint32_t player = ld32(u32(answer()) + juego::reproductor_flujos);
        cost(c, 2);
        if (i32(voice) >= 0) {
            if (!ask(7, fn::update_fade_001CF3B0, 0x0027DAECu, ld32(player + 4u) + voice * kVoiceBytes, frame + kLevelAt)) return false;
            li(c, v0, kNoVoice);
            cost(c, 2);
            if (!jump(0x0027DAC8u)) return false;
        } else {
            cost(c, 1);
        }
        st32(voice_id(), kNoVoice);
        cost(c, 2);
        return jump(0x0027D7D4u);
    }
    bool stop_sounds() {
        constexpr std::uint32_t kBankTable = 68u, kStopAll = 116u;
        const std::uint32_t bank = get(combate::banco_sonidos);
        cost(c, 3);
        if (bank == 0u) {
            cost(c, 1);
            return true;
        }
        if (!ask(4, method(bank, kBankTable, kStopAll), 0x0027DB04u, bank, 1)) return false;
        li(c, v0, ld32(fight_camera(camara_pelea::archivo_flujo)));
        cost(c, 2);
        return jump(0x0027D7E4u);
    }
    // `playing`: arranco. En ese camino el original salta de largo un renglon.
    bool restart_music(bool &playing) {
        constexpr Float kVolume = kOne, kFadeSeconds = kTwo;
        const std::uint32_t file = ld32(fight_camera(camara_pelea::archivo_flujo));
        playing = false;
        cost(c, 2);
        if (file == 0u) return true;
        if (!ask(2, fn::get_game_001363C0, 0x0027DB14u) || !ask(2, fn::get_game_001363C0, 0x0027DB1Cu)) return false;
        if (!ask(3, fn::stream_player_play_file_001CEAA0, 0x0027DB28u, ld32(u32(answer()) + juego::reproductor_flujos), file)) return false;
        st32(voice_id(), u32(answer()));
        one = word(u32(answer()));
        cost(c, 5);
        if (u32(one) == kNoVoice) return jump(0x0027D7ECu);
        if (!ask(2, fn::get_game_001363C0, 0x0027DB44u) || !ask(2, fn::get_game_001363C0, 0x0027DB4Cu)) return false;
        other = word(ld32(u32(answer()) + juego::reproductor_flujos));
        cost(c, 2);
        if (i32(u32(one)) < 0) return jump(0x0027D7ECu);
        if (!ask(5, fn::stream_set_volume_scaled_001CE930, 0x0027DB68u, other, one, kVolume)) return false;
        if (!ask(9, fn::stream_fade_001CF5B0, 0x0027DB8Cu, ld32(u32(other) + 4u) + u32(one) * kVoiceBytes, 1, kFadeSeconds)) return false;
        li(c, a0, get(combate::camara_vista));
        cost(c, 2);
        playing = true;
        return jump(0x0027D7F0u);
    }
    bool reset_cameras(bool playing) {
        const std::uint32_t view = get(combate::camara_vista);
        cost(c, playing ? 2 : 3);
        if (view != 0u && !ask(3, fn::camera_set_half_fov_0015E490, 0x0027D804u, view, g.read_float(dato::semiangulo_camara_combate))) return false;
        const std::uint32_t camera = get(combate::camara);
        cost(c, 3);
        if (camera == 0u) {
            cost(c, 1);
            return true;
        }
        if (!ask(3, fn::camera_set_half_fov_0015E490, 0x0027D81Cu, camera, g.read_float(dato::semiangulo_camara_combate))) return false;
        cost(c, 2);
        return true;
    }

    // Paso 21: gira a uno hacia el otro sin cambiarle la altura. Los cuatro lugares son de la pila.
    struct Look {
        std::uint32_t target, eye, position, up;
    };
    bool look_at(int cycles, std::uint32_t fighter, std::uint32_t rival, const Look &at_stack, std::uint32_t back) {
        const auto vector = [&](std::uint32_t where, std::uint32_t x, std::uint32_t y, std::uint32_t z) {
            const std::uint32_t values[] = {x, y, z, kOne.bits};
            for (std::uint32_t i = 0u; i < 4u; ++i) st32(frame + where + 4u * i, values[i]);
        };
        const std::uint32_t goal = ld32(rival + luchador::puntero_nodo) + matriz_de_nodo::traslacion;
        one = word(ld32(fighter + luchador::puntero_nodo));
        g.copy128(u32(one) + matriz_de_nodo::traslacion, frame + at_stack.position, v0);
        vector(at_stack.up, 0u, negated(kOne).bits, 0u);  // hacia arriba es negativo
        vector(at_stack.target, ld32(goal), 0u, ld32(goal + 8u));
        vector(at_stack.eye, ld32(frame + at_stack.position), 0u, ld32(frame + at_stack.position + 8u));
        if (!ask(cycles, fn::math_matrix_build_look_direction_basis_00145610, back, one, frame + at_stack.eye, frame + at_stack.target, frame + at_stack.up)) return false;
        st32(u32(one) + matriz_de_nodo::traslacion_y, ld32(frame + at_stack.position + 4u));
        return true;
    }
    // Vuelven a donde estaban. Si se levanto, empieza la animacion de levantarse; si no, el que gano pierde lo que tenia juntado para el Big Bang Attack.
    bool place_fighters() {
        if (!ask(2, fn::combat_create_entrance_effects_0027FA90, 0x0027DBA0u, self)) return false;
        if (!ask(4, fn::fighter_reset_vectors_and_play_motion_0027B7C0, 0x0027DBB0u, fight_camera(camara_pelea::colocacion_atacante), survivor(), 0)) return false;
        if (!ask(4, fn::fighter_reset_vectors_and_play_motion_0027B7C0, 0x0027DBC0u, fight_camera(camara_pelea::colocacion_victima), fallen(), 0)) return false;
        const bool got_up = ld8(at(kGotUp)) != 0u;
        cost(c, 3);
        if (got_up) {
            li(c, a0, fallen());
            cost(c, 2);
            if (!jump(0x0027D828u) || !ask(2, fn::fighter_enter_revive_0901_00294800, 0x0027D830u, fallen(), 1)) return false;
            cost(c, 2);
        } else {
            if (!jump(0x0027D838u) || !ask(3, fn::clear_fields_from_4_to_15_00292FD0, 0x0027D844u, survivor() + luchador::bba_personaje)) return false;
            cost(c, 1);
        }
        return look_at(32, survivor(), fallen(), {128u, 144u, 160u, 192u}, 0x0027D8C8u) && look_at(35, fallen(), survivor(), {80u, 96u, 112u, 176u}, 0x0027D954u);
    }
    // Paso 21: cuando la escena termino de soltarse, la borra y vuelve todo a la pelea.
    bool back_to_fight() {
        constexpr std::uint32_t kIsReleased = 68u, kClear = 36u, kStageOn = 128u, kClockShown = 2u;
        constexpr std::uint32_t kSoundFighter = 2216u, kFighterSound = 2220u, kCommonSound = 2224u;  // del combate: los sonidos de la camara lenta que quedaron pendientes
        const auto ask_scene = [&](std::uint32_t which, std::uint32_t back) {
            const std::uint32_t scene = get(combate::escena);
            return ask(5, method(scene, escena_cinematica_combate::tabla_virtual, which), back, scene);
        };
        if (!ask_scene(kIsReleased, 0x0027D7A8u)) return false;
        cost(c, 2);
        if (answer() == 0u) return stay();
        bool playing = false;
        if (!ask_scene(kClear, 0x0027D7C4u) || !drop_voice() || !stop_sounds() || !restart_music(playing) || !reset_cameras(playing) || !place_fighters()) return false;

        if (!ask(4, fn::fighter_hang_objects_002A7CD0, 0x0027D964u, fallen())) return false;
        if (!switch_teams(kTeamOn, 0x0027D990u, 0x0027D968u) || !switch_stage(kStageOn, 0x0027D9C4u)) return false;
        if (!ask(2, fn::battle_update_three_object_flags_002921C0, 0x0027D9CCu, get(combate::hud))) return false;
        if (!ask(3, fn::object_copy_fields_and_call_children_0027DBF0, 0x0027D9D8u, fight_camera(), fight_camera(camara_pelea::copia_respaldo_camara))) return false;
        for (const std::uint32_t field : {combate::escena_victima, combate::escena_atacante, combate::duracion_escala_tiempo, combate::escala_tiempo_pedida, kSoundFighter, kFighterSound, kCommonSound})
            st32(at(field), 0u);
        st8(at(combate::escala_tiempo_aplicada), 0u);
        st32(at(combate::escala_tiempo), kOne.bits);
        const std::uint32_t flags = ld32(get(combate::hud) + hud::reloj) + reloj_combate::banderas;
        st16(flags, u16(ld16(flags) | kClockShown));
        leave_in_v1(c, fase_combate::pelea);
        st16(at(combate::fase), u16(fase_combate::pelea));
        st16(at(combate::paso), u16(paso_fase_combate::inicio_fase));
        cost(c, 26);
        return true;
    }
};

// battle_phase_reborn_scene_0027D300(a0 = combate): un cuadro de la resurreccion, un paso (combate::paso) por vez: la cuenta, la pantalla a negro, la escena en la que el caido aprieta botones
// para levantarse, y la vuelta a la pelea con los dos frente a frente, se haya levantado o no.
// MOD-HOOK: cuanto cuenta cada boton: `set_push` (kPushFrom, kPushTo) y dato::resurreccion_ayuda_por_vez. MOD-HOOK: cuantas veces se cuenta como mucho: kMostTimes.
// MOD-HOOK: los puntos por levantarse: kGetUpScore. MOD-HOOK: que pasa al volver segun se haya levantado o no: `place_fighters`.
bool battle_phase_reborn_scene_0027D300(Cpu &c, std::uint32_t depth) {
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t frame = RebornPhase::kFrame.open(c);
    st32(frame, c.f[20]);
    RebornPhase scene{c, depth, frame};
    scene.self = self;
    scene.one = word(scene.at(combate::tiempo_acumulado));
    const std::uint32_t step = ld16(scene.at(combate::paso));
    li(c, a1, step);  // sobra del original: llega hasta la primera llamada
    const auto run = [&](int cycles, bool (RebornPhase::*part)()) {
        cost(c, cycles);
        return (scene.*part)();
    };
    bool finished = true;
    switch (step) {  // el original compara de 21 para abajo: por eso cada paso cuesta distinto
    case RebornPhase::kBack: finished = run(11, &RebornPhase::back_to_fight); break;
    case RebornPhase::kRelease: finished = run(14, &RebornPhase::release); break;
    case RebornPhase::kPlay: finished = run(17, &RebornPhase::play); break;
    case RebornPhase::kLoad: finished = run(20, &RebornPhase::load); break;
    case RebornPhase::kDarkness: finished = run(23, &RebornPhase::darkness); break;
    case RebornPhase::kFadeOut: finished = run(26, &RebornPhase::fade_out); break;
    case RebornPhase::kStartFade: finished = run(29, &RebornPhase::start_fade); break;
    case RebornPhase::kCountDown: finished = run(32, &RebornPhase::count_down); break;
    case RebornPhase::kStopMusic: finished = run(34, &RebornPhase::stop_music); break;
    default:
        leave_in_v1(c, 1u);
        cost(c, 44);
        break;
    }
    if (!finished) return true;
    c.f[20] = ld32(frame);
    return RebornPhase::kFrame.close(c);
}

// ---- Los dibujos con los que empieza una escena ----

struct SceneSprites {
    static constexpr OriginalFrame kFrame{288u, 0u, 8u};
    // De la escena (escena_sprites_y_fundidos): las dos luces que no tienen nombre ahi.
    static constexpr std::uint32_t kAmbient = 32u, kLamp = 36u;
    static constexpr std::uint32_t kAmbientBytes = 48u, kLampBytes = 80u, kPlaneBytes = 304u, kShadeBytes = 208u, kVeilBytes = 832u, kLightTable = 32u;
    static constexpr std::uint32_t kAmbientTable = dato::tv_bloque_vec4_secundaria, kLampTable = dato::tv_luz_con_lugar;
    static constexpr std::uint32_t kResetMethod = 20u, kReadyMethod = 36u;           // de un dibujo: al crearlo, y al terminar de armarlo
    static constexpr std::uint32_t kShadeCorners = 164u;                              // del degradado: los colores de las cuatro puntas
    // De cada uno de los ocho elementos: en +0, su dibujo. Del dibujo: kDepthFade es la parte que recibe 0 en los que se centran.
    static constexpr std::uint32_t kElements = 8u, kElementBytes = 1136u, kElementsBytes = 16u + kElements * kElementBytes, kElementTable = 16u, kStartMethod = 12u;
    static constexpr std::uint32_t kConstructElement = fn::object_with_sprites_construct_001D7800, kDestroyElement = fn::object_with_sprites_destroy_001D3620;
    static constexpr std::uint32_t kPart = 12u, kPartMode = 4u, kDepthFade = 192u;
    // Una textura del paquete de la escena.
    static constexpr std::uint32_t kTextures = 12u, kTextureShift = 6u, kWidth = 52u, kHeight = 54u;

    static constexpr Float kFarthest{0x4B7FFF00u}, kAlmostFarthest{0x4B7FFEFBu};     // 16776960 y 16776955: el fondo; el plano que lo oscurece va justo adelante
    static constexpr Float kTenth{0x3DCCCCCDu}, kPlaneAlpha{0x3F19999Au};            // 0,1 y 0,6
    static constexpr Float kHalf{f32(0.5f)}, kTwo{f32(2.0f)};
    static constexpr Float kAmbientLight{0x3EB33333u}, kLampLight{0x3F266666u};      // 0,35 y 0,65
    static constexpr Float kLampHeight{f32(-10.0f)}, kLampReach{f32(32.0f)};
    static constexpr Float kShadeWidth{f32(256.0f)}, kShadeHeight{f32(56.0f)};

    // Datos del disco (gp - ...): que textura usa cada elemento y donde va. Los que se centran calculan x e y con el tamanio de la textura. En el disco 0 y 1 son iguales.
    struct Spot { std::uint32_t texture, x, y, z; };
    static constexpr Spot kFirst{gp_::escena_elemento_0_textura, gp_::escena_elemento_0_x, gp_::escena_elemento_0_y, gp_::escena_elemento_0_z};
    static constexpr Spot kSecond{gp_::escena_elemento_1_textura, gp_::escena_elemento_1_x, gp_::escena_elemento_1_y, gp_::escena_elemento_1_z};
    static constexpr Spot kSide{gp_::escena_lados_textura, gp_::escena_elemento_6_x, gp_::escena_lados_y, gp_::escena_lados_z};
    static constexpr std::uint32_t kCentredTexture = gp_::escena_centrados_textura, kCentredDepth = gp_::escena_centrados_z, kFlippedSideX = gp_::escena_elemento_7_x;
    static constexpr std::uint32_t kVeilOpacityAt = 68u;  // del velo: su opacidad cuando tapa del todo

    // En la pila: el color y el lugar de las luces, los colores de las cuatro puntas, el del plano y donde va cada elemento.
    static constexpr std::uint32_t kLampColour = 144u, kAmbientColour = 160u, kCorners = 176u, kPlaneColour = 240u, kLampPlace = 256u, kPlace = 272u;
    static constexpr std::uint32_t kY = 4u, kZ = 8u, kW = 12u;

    Guest g;
    std::uint32_t frame;
    Cpu &c = *g.c;
    // Lo que sobrevive a las llamadas (y donde lo busca la traduccion).
    std::uint64_t &self = c.r[s4].d[0];
    std::uint64_t &made = c.r[s0].d[0], &veil_made = c.r[s1].d[0];                                        // lo que se acaba de crear
    std::uint64_t &element = c.r[s1].d[0], &index = c.r[s3].d[0], &texture = c.r[s2].d[0];                // los ocho elementos
    std::uint64_t &mirrored = c.r[s0].d[0], &upside_down = c.r[s5].d[0], &place_y = c.r[s6].d[0], &place_z = c.r[s7].d[0];

    std::uint32_t at(std::uint32_t field) const { return u32(self) + field; }
    std::uint32_t get(std::uint32_t field) const { return ld32(at(field)); }
    std::uint32_t plane() const { return get(escena_sprites_y_fundidos::sprite_plano); }
    std::uint32_t shade() const { return get(escena_sprites_y_fundidos::sprite_degradado); }
    std::uint32_t veil() const { return get(escena_sprites_y_fundidos::sprite_fundido); }
    std::uint32_t sprite() const { return ld32(u32(element)); }
    std::uint32_t near_gp(std::uint32_t offset) const { return ld32(reg(c, gp) - offset); }
    // false = la llamada no volvio o hubo un corte: hay que salir sin tocar nada (tambien en las que siguen).
    template <class... A> bool ask(int cycles, std::uint32_t target, std::uint32_t back, A... values) {
        cost(c, cycles);
        return call_game(c, g.depth, target, back, values...);
    }
    bool ask_method(int cycles, std::uint32_t object, std::uint32_t table, std::uint32_t method, std::uint32_t back) { return ask(cycles, ld32(ld32(object + table) + method), back, object); }
    bool jump(std::uint32_t resume) { return !cut_point(c, resume); }
    // Pide memoria; `kept` queda en 0 si no hay, y entonces no se arma nada.
    bool create(int cycles, std::uint32_t bytes, std::uint32_t back, std::uint64_t &kept) {
        if (!ask(cycles, fn::operator_new_00100590, back, bytes)) return false;
        kept = c.r[v0].d[0];
        cost(c, 2);
        return true;
    }
    static void store_vector(std::uint32_t vector, Float x, Float y, Float z, Float w) {
        st32(vector, x.bits);
        st32(vector + kY, y.bits);
        st32(vector + kZ, z.bits);
        st32(vector + kW, w.bits);
    }

    bool create_lights() {
        if (!create(13, kAmbientBytes, 0x001D71C4u, made)) return false;
        if (made != 0u) {
            store_vector(frame + kAmbientColour, kAmbientLight, kAmbientLight, kAmbientLight, kOne);
            if (!ask(10, fn::construct_00329C10, 0x001D7698u, made, frame + kAmbientColour)) return false;
            st32(u32(made) + kLightTable, kAmbientTable);
            cost(c, 4);
            if (!jump(0x001D71CCu)) return false;
        }
        st32(at(kAmbient), u32(made));
        if (!create(3, kLampBytes, 0x001D71D8u, made)) return false;
        if (made != 0u) {
            store_vector(frame + kLampPlace, kZero, kLampHeight, kZero, kOne);
            store_vector(frame + kLampColour, kLampLight, kLampLight, kLampLight, kZero);
            if (!ask(18, fn::object_construct_with_vec4_and_float_00329D40, 0x001D76F0u, made, frame + kLampColour, frame + kLampPlace, kLampReach)) return false;
            st32(u32(made) + kLightTable, kLampTable);
            cost(c, 4);
            if (!jump(0x001D71E0u)) return false;
        }
        st32(at(kLamp), u32(made));
        return true;
    }
    // Un rectangulo del tamanio de la pantalla que oscurece el fondo.
    bool create_plane() {
        using namespace grupo_de_sprites_dibujo;
        if (!create(3, kPlaneBytes, 0x001D71ECu, made)) return false;
        if (made != 0u && !ask(3, fn::sprite_quad_construct_with_vertex_block_0014AD90, 0x001D7200u, made, 1)) return false;
        st32(at(escena_sprites_y_fundidos::sprite_plano), u32(made));
        if (!ask_method(6, plane(), tabla_virtual, kResetMethod, 0x001D7218u)) return false;
        st32(plane() + posicion_x, 0u);
        st32(plane() + posicion_y, 0u);
        if (!ask(5, fn::get_constant_512_float_00352680, 0x001D722Cu)) return false;
        st32(plane() + ancho, c.f[0]);
        if (!ask(3, fn::return_float_512_00352670, 0x001D7238u)) return false;
        store_vector(frame + kPlaneColour, kTenth, kTenth, kTenth, kPlaneAlpha);
        st32(plane() + alto, c.f[0]);
        g.copy128(frame + kPlaneColour, plane() + color, v1);
        if (!ask(18, fn::sprite_set_depth_0014C5F0, 0x001D7280u, plane(), kAlmostFarthest)) return false;
        return ask_method(5, plane(), tabla_virtual, kReadyMethod, 0x001D7294u);
    }
    // El fondo: arriba amarillo y abajo naranja, si las dos primeras puntas son las de abajo (no se miro en pantalla).
    bool create_shade() {
        using namespace grupo_de_sprites_dibujo;
        if (!create(2, kShadeBytes, 0x001D729Cu, made)) return false;
        if (made != 0u && !ask(3, fn::scene_task_construct_with_method_tables_001496E0, 0x001D72B0u, made, 1)) return false;
        st32(at(escena_sprites_y_fundidos::sprite_degradado), u32(made));
        if (!ask(4, fn::sprite_slot_table_construct_vertex_buffers_00149420, 0x001D72C0u, shade(), 4)) return false;
        st32(shade() + posicion_x, kShadeWidth.bits);
        st32(shade() + posicion_y, kShadeHeight.bits);
        if (!ask(11, fn::sprite_set_depth_0014C5F0, 0x001D72ECu, shade(), kFarthest)) return false;
        for (std::uint32_t corner = 0u; corner < 4u; ++corner) {
            const std::uint32_t colour = frame + kCorners + 16u * (3u - corner);
            store_vector(colour, kOne, corner < 2u ? kHalf : kOne, kZero, kOne);
            g.copy128(colour, ld32(shade() + kShadeCorners) + 16u * corner, v1);
        }
        return ask_method(39, shade(), tabla_virtual, kReadyMethod, 0x001D7388u);
    }

    void use_texture(std::uint32_t which) { texture = word(ld32(get(escena_sprites_y_fundidos::recurso_texturas) + kTextures) + (near_gp(which) << kTextureShift)); }
    void put_at(const Spot &spot) {
        use_texture(spot.texture);
        st32(frame + kPlace, near_gp(spot.x));
        st32(u32(place_y), near_gp(spot.y));
        st32(u32(place_z), near_gp(spot.z));
    }
    // 2 a 5: en el medio de la pantalla, las cuatro copias de la misma textura.
    bool centre() {
        const auto centred = [&](std::uint32_t size) { return g.sub(g.div(Float{c.f[0]}, kTwo), Guest::from_int(ld16(u32(texture) + size))); };
        cost(c, index == 4u ? 4 : 6);
        upside_down = index == 4u || index == 5u ? 1u : 0u;
        use_texture(kCentredTexture);
        if (!ask(8, fn::member_48_mode_0_2_0014C710, 0x001D74C8u, sprite())) return false;
        if (!ask(4, fn::set_float_at_12_0015F010, 0x001D74D8u, sprite() + kDepthFade, kZero)) return false;
        if (!ask(2, fn::get_constant_512_float_00352680, 0x001D74E0u)) return false;
        g.write_float(frame + kPlace, centred(kWidth));
        if (!ask(15, fn::return_float_512_00352670, 0x001D7538u)) return false;
        g.write_float(u32(place_y), centred(kHeight));
        st32(u32(place_z), near_gp(kCentredDepth));
        cost(c, 17);
        return true;
    }
    bool choose_spot() {
        const std::uint32_t which = u32(index);
        cost(c, 10);
        if (which < 2u) {
            put_at(which == 0u ? kFirst : kSecond);
            cost(c, 12);
            return true;
        }
        if (which == 3u || which == 5u || which == 7u) {
            mirrored = 1u;
            cost(c, 2);
        }
        if (which < 6u) return centre();
        put_at(kSide);
        if (mirrored != 0u) st32(frame + kPlace, near_gp(kFlippedSideX));
        cost(c, mirrored != 0u ? 13 : 12);
        return true;
    }
    bool create_elements() {
        constexpr std::uint32_t kMode = 2u;
        place_y = word(frame + kPlace + kY);
        place_z = word(frame + kPlace + kZ);
        store_vector(frame + kPlace, kZero, kZero, kZero, kOne);
        if (!ask(9, fn::operator_new_array_00100480, 0x001D73ACu, kElementsBytes)) return false;
        made = c.r[v0].d[0];
        cost(c, 2);
        if (made != 0u) {
            if (!ask(8, fn::construct_new_array_001022A0, 0x001D73D4u, made, kConstructElement, kDestroyElement, kElementBytes, kElements)) return false;
            made = c.r[v0].d[0];
            cost(c, 1);
        }
        st32(at(escena_sprites_y_fundidos::arreglo_elementos), u32(made));
        element = made;
        index = 0u;
        cost(c, 3);
        for (;;) {
            mirrored = 0u;
            upside_down = 0u;
            if (!ask_method(6, u32(element), kElementTable, kStartMethod, 0x001D73FCu)) return false;
            if (!choose_spot()) return false;
            if (!ask(3, fn::sprite_set_position_0014C5C0, 0x001D75ECu, sprite(), frame + kPlace)) return false;
            st32(ld32(sprite() + kPart) + kPartMode, kMode);
            if (!ask(9, fn::sprite_set_texture_with_flip_flags_001CB270, 0x001D7610u, sprite(), texture, mirrored, upside_down)) return false;
            if (!ask_method(5, sprite(), grupo_de_sprites_dibujo::tabla_virtual, kReadyMethod, 0x001D7624u)) return false;
            index = word(u32(index) + 1u);
            element = word(u32(element) + kElementBytes);
            cost(c, 4);
            if (index >= kElements) return true;
            if (!jump(0x001D73E4u)) return false;
        }
    }

    // El velo, armado como el del forcejeo (BigBangStruggle::create_back_veil): un nodo, un modelo y un cuerpo dentro del mismo objeto, y tres tablas con la distancia de cada parte al objeto.
    bool create_veil() {
        constexpr std::uint32_t kModel = 112u, kBody = 400u, kTable = 80u;
        constexpr std::uint32_t kRootNode = 256u, kNodeTable = 16u, kModelTable = 276u, kBodyTable = 144u, kBodyShift = 416u;
        constexpr std::uint32_t kFrameNow = 72u, kFrames = 74u, kShown = 76u, kLooping = 77u;
        if (!create(2, kVeilBytes, 0x001D763Cu, veil_made)) return false;
        const std::uint32_t object = u32(veil_made), node = object + objeto_escena_con_modelo::subobjeto_desmontable;
        if (object != 0u) {
            st32(object + kModel + kRootNode, node);
            st32(object, object + kModel);
            st32(object + 4u, object + kBody);
            made = 1u;
            if (!ask(8, fn::construct_object_clear_fields_set_table_0013EF40, 0x001D7720u, node)) return false;
            if (!ask(3, fn::model_base_construct_with_fields_00151450, 0x001D772Cu, object + kModel, 0)) return false;
            if (!ask(3, fn::construct_00319160, 0x001D7738u, object + kBody, made)) return false;
            st32(object + kTable, dato::tv_objeto_escena_con_modelo);
            st32(ld32(object) + kModelTable, dato::tv_objeto_escena_modelo);
            st32(ld32(ld32(object) + kRootNode) + kNodeTable, dato::tv_objeto_escena_nodo);
            st32(ld32(object + 4u) + kBodyTable, dato::tv_objeto_escena_cuerpo);
            const std::uint32_t root = ld32(ld32(object) + kRootNode);
            st32(root + kNodeTable + 4u, node - root);
            const std::uint32_t model = ld32(object);
            st32(model + kModelTable + 4u, object + kModel - model);
            const std::uint32_t body = ld32(object + 4u);
            st32(body + kBodyShift, object + kBody - body);
            st32(object + objeto_escena_con_modelo::sprite_fundido, 0u);
            if (!ask(32, fn::object_init_constants_00327F40, 0x001D77B8u, object + objeto_escena_con_modelo::paquete_gs_test)) return false;
            st16(object + kFrameNow, 0u);
            st16(object + kFrames, 0u);
            st8(object + kShown, 0u);
            st8(object + kLooping, 0u);
            cost(c, 5);
            if (!jump(0x001D7644u)) return false;
        }
        st32(at(escena_sprites_y_fundidos::sprite_fundido), object);
        if (!ask(3, fn::sprite_fade_create_overlay_sprite_0015A900, 0x001D7650u, veil())) return false;
        st32(veil() + kVeilOpacityAt, near_gp(gp_::escena_velo_opacidad_maxima));
        return ask(6, fn::sprite_fade_set_inset_screen_rect_0015A280, 0x001D7668u, veil(), reg(c, gp) - gp_::velo_escena_margen);
    }
};

// scene_build_sprites_and_fades_001D7190(a0 = escena_sprites_y_fundidos): crea todo lo que se ve atras de una escena del combate: dos luces, un plano que oscurece, un degradado de fondo,
// ocho elementos con textura y el velo que tapa la pantalla. Llama 1D4490 al cargar la escena. No dibuja nada: solo deja todo armado.
// Los ocho elementos salen de cuatro texturas: 0 y 1 sueltos; 2 a 5, la misma en espejo por los dos lados, centrada; 6 y 7, uno de cada lado.
// MOD-HOOK: el color del fondo: create_shade (naranja a amarillo). Cuanto lo oscurece el plano: kPlaneAlpha. Las luces: kAmbientLight y kLampLight.
// MOD-HOOK: que textura usa cada elemento y donde va: choose_spot. Un elemento mas necesita agrandar kElements (el original pide memoria para ocho).
bool scene_build_sprites_and_fades_001D7190(Cpu &c, std::uint32_t depth) {
    const std::uint64_t scene_argument = c.r[a0].d[0];
    SceneSprites scene{{&c, depth}, SceneSprites::kFrame.open(c)};
    scene.self = scene_argument;
    if (!scene.create_lights() || !scene.create_plane() || !scene.create_shade() || !scene.create_elements() || !scene.create_veil()) return true;
    cost(c, 12);
    return SceneSprites::kFrame.close(c);
}

// ---- Los del otro equipo que estan cerca (lote 7 de la auditoria) ----

// combate::equipos: dos de 132 bytes, con dieciseis lugares cada uno.
struct TeamSearch {
    static constexpr std::uint32_t kTeamBytes = 132u, kPlaces = 16u;
    static constexpr std::uint32_t kCanFightMethod = 92u, kStillCountsMethod = 96u, kPoseMethod = 60u;  // de la tabla virtual del luchador; el ultimo copia su matriz en a0

    Guest g;
    std::uint32_t frame;
    Cpu &c = *g.c;

    static std::uint64_t team_at(std::uint32_t combat, std::uint64_t team) { return word(combat + kTeamBytes * (u32(team) & 0xFFFFu) + combate::equipos); }
    static std::uint32_t method(std::uint64_t fighter, std::uint32_t slot) { return ld32(ld32(u32(fighter) + luchador::tabla_virtual) + slot); }
    std::uint64_t answer() const { return c.r[v0].d[0]; }
    // Todo lo que devuelve bool: false = el hilo cambio, hay que salir sin tocar nada.
    template <class... A> bool ask(int cycles, std::uint32_t target, std::uint32_t back, A... values) {
        cost(c, cycles);
        return call_game(c, g.depth, target, back, values...);
    }
    bool jump(std::uint32_t resume) { return !cut_point(c, resume); }
    // El que sigue, en 16 bits; `more`, si todavia es menor que `limit`.
    bool advance(std::uint64_t &index, std::uint32_t limit) {
        index = (index + 1u) & 0xFFFFu;
        cost(c, 5);
        return index < limit;
    }
};

struct NearestFighters : TeamSearch {
    static constexpr OriginalFrame kFrame{448u, 0u, 8u, true};
    // En la pila. kNextAt: la direccion del segundo de los dos que se comparan. De cada uno: su matriz, su lugar y cuanto hay de ahi a `place`.
    static constexpr std::uint32_t kNextAt = 160u, kMost = 186u, kList = 188u, kFound = 384u;
    static constexpr std::uint32_t kFirstPose = 288u, kFirstPlace = 368u, kFirstWay = 208u, kSecondPose = 224u, kSecondPlace = 352u, kSecondWay = 192u;

    // Donde los busca la traduccion. En s8, s3 y s2, mientras ordena, van direcciones de la pila.
    std::uint64_t &team = c.r[s0].d[0], &first = c.r[s1].d[0], &place = c.r[s5].d[0], &given = c.r[s4].d[0], &pair = c.r[s7].d[0], &pair_at = c.r[s6].d[0];
    std::uint64_t &slot = c.r[s2].d[0], &found = c.r[s3].d[0], &second = c.r[s0].d[0];

    std::uint32_t found_at(std::uint64_t index) const { return frame + kFound + 4u * (u32(index) & 0xFFFFu); }

    // Pone en cero los `most` lugares de quien llama, y los dieciseis de aca.
    bool clear_lists(std::uint32_t list) {
        const std::uint32_t most = ld16(frame + kMost);
        cost(c, 20);
        if (most != 0u) {
            for (std::uint32_t left = most - 1u;; --left) {
                st32(list, 0u);
                list += 4u;
                cost(c, 7);
                if (left == 0u) break;
                li(c, a3, list);
                c.r[a1].d[0] = left - 1u;
                if (!jump(0x0027FFD0u)) return false;
            }
            cost(c, 1);
        }
        cost(c, 1);
        for (std::uint32_t i = 0u;; i += 8u) {
            for (std::uint32_t one = i; one < i + 8u; ++one) st32(found_at(one), 0u);
            cost(c, 16);
            if (i + 8u == kPlaces) break;
            c.r[a1].d[0] = i + 8u;
            if (!jump(0x0027FFF4u)) return false;
        }
        return true;
    }
    // Los del equipo que siguen contando, en el orden de sus lugares.
    bool collect() {
        cost(c, 8);
        do {
            if (!ask(3, fn::team_get_fighter_raw_0028A550, 0x00280060u, team, slot)) return false;
            first = answer();
            cost(c, 3);
            if (first != 0u) {
                if (!ask(4, method(first, kStillCountsMethod), 0x0028007Cu, first)) return false;
                cost(c, 2);
                if (answer() != 0u) {
                    st32(found_at(found), u32(first));
                    found = (found + 1u) & 0xFFFFu;
                    cost(c, 7);
                }
            }
            if (!advance(slot, kPlaces)) return true;
        } while (jump(0x00280054u));
        return false;
    }
    // De un lugar a `place`, sin la raiz. Las cuentas de los dos van mezcladas en el original, pero ninguna depende del orden.
    Float distance_squared(std::uint32_t from, std::uint32_t way) {
        const Float x = g.sub(g.read_float(place), g.read_float(from)), y = g.sub(g.read_float(place + 4u), g.read_float(from + 4u)), z = g.sub(g.read_float(place + 8u), g.read_float(from + 8u));
        g.write_float(way, x);
        g.write_float(way + 4u, y);
        g.write_float(way + 8u, z);
        g.write_float(way + 12u, kOne);
        c.facc = g.mul(y, y).bits;
        c.facc = fp::ee::madd(c.fcr31, c.facc, x.bits, x.bits);
        return Float{fp::ee::madd(c.fcr31, c.facc, z.bits, z.bits)};
    }
    // Compara el par de turno. `swapped`: el segundo estaba mas cerca y los cambio.
    bool compare_pair(bool &swapped) {
        swapped = false;
        pair_at = word(found_at(pair));
        first = word(ld32(u32(pair_at)));
        second = word(ld32(u32(pair_at) + 4u));
        li(c, v0, u32(pair_at) + 4u);
        st128(frame + kNextAt, c.r[v0]);
        cost(c, 9);
        if (first == 0u) return true;
        cost(c, 2);
        if (second == 0u) return true;
        if (!ask(5, method(first, kPoseMethod), 0x00280108u, frame + kFirstPose, first)) return false;
        g.copy128(frame + kFirstPose + matriz_de_nodo::traslacion, frame + kFirstPlace, v0);
        if (!ask(8, method(second, kPoseMethod), 0x00280128u, frame + kSecondPose, second)) return false;
        g.copy128(frame + kSecondPose + matriz_de_nodo::traslacion, frame + kSecondPlace, v1);
        const Float near = distance_squared(frame + kFirstPlace, frame + kFirstWay), far = distance_squared(frame + kSecondPlace, frame + kSecondWay);
        leave_in_f0(c, far);
        cost(c, 47);
        if (less_or_equal(c, near, far)) return true;
        ld128(frame + kNextAt, c.r[v0]);
        st32(u32(pair_at), u32(second));
        st32(reg(c, v0), u32(first));
        cost(c, 4);
        swapped = true;
        return true;
    }
    // Del mas cercano al mas lejano. Cada vez que cambia dos, empieza de nuevo; a igual distancia queda antes el de lugar menor.
    bool sort() {
        li(c, s8, frame + kFirstPlace + 4u);
        li(c, s3, frame + kSecondPlace + 4u);
        li(c, s2, frame + kSecondPlace + 8u);
        cost(c, 3);
        for (;;) {
            pair = 0u;
            cost(c, 2);
            bool swapped = false;
            for (;;) {
                if (!compare_pair(swapped)) return false;
                if (swapped) break;
                if (!advance(pair, kPlaces - 1u)) return true;
                if (!jump(0x002800C8u)) return false;
            }
            if (!jump(0x002800C0u)) return false;
        }
    }
    // Los primeros, a la lista de quien llama. Con `most` en 0 igual da uno.
    bool give() {
        std::uint64_t &most = c.r[a1].d[0], &index = c.r[a2].d[0];  // donde los busca la traduccion
        most = ld16(frame + kMost);
        index = 0u;
        cost(c, 3);
        for (;;) {
            const std::uint32_t fighter = ld32(found_at(index));
            cost(c, 6);
            if (fighter != 0u) {
                const std::uint32_t offset = 4u * u32(given);
                leave_in_v1(c, offset);
                given = (given + 1u) & 0xFFFFu;
                st32(ld32(frame + kList) + offset, fighter);
                cost(c, 9);
                if (given >= most) return true;
                cost(c, 1);
            }
            if (!advance(index, kPlaces)) break;
            if (!jump(0x00280218u)) return false;
        }
        cost(c, 1);
        return true;
    }
};

// team_collect_fighters_nearest_to_point_0027FF80(a0 = combate, a1 = un lugar, a2 = equipo, a3 = lista, t0 = cuantos entran) -> v0: los luchadores de ese equipo que siguen contando, del
// mas cercano al mas lejano. Devuelve cuantos puso; lo que sobra de la lista queda en 0. La usan la maquina (los tres mas cercanos de cada equipo) y la eleccion del rival (dos).
// MOD-HOOK: a quien se considera mas cerca: `distance_squared` (cuenta tambien la altura) y, para dejar afuera a alguno, `collect`.
bool team_collect_fighters_nearest_to_point_0027FF80(Cpu &c, std::uint32_t depth) {
    const std::uint64_t from = c.r[a1].d[0];
    const std::uint32_t list = argument(c, 3), most = reg(c, t0);
    NearestFighters nearest{{{&c, depth}, NearestFighters::kFrame.open(c)}};
    st16(nearest.frame + NearestFighters::kMost, u16(most));
    st32(nearest.frame + NearestFighters::kList, list);
    nearest.place = from;
    nearest.given = 0u;
    if (!nearest.clear_lists(list)) return true;
    nearest.found = 0u;
    nearest.slot = 0u;
    nearest.team = TeamSearch::team_at(argument(c, 0), c.r[a2].d[0]);
    if (!nearest.collect() || !nearest.sort() || !nearest.give()) return true;
    c.r[v0].d[0] = nearest.given;
    cost(c, 13);
    return NearestFighters::kFrame.close(c);
}

struct AreaHit : TeamSearch {
    static constexpr OriginalFrame kFrame{224u, 32u, 8u, true};  // f20 a f25 van abajo de todo
    static constexpr std::uint32_t kWay = 192u, kPlace = 208u;    // en la pila
    static constexpr std::uint32_t kKeptFloats = 6u;

    // Donde los busca la traduccion. En s6, s7 y s8 van direcciones de la pila.
    std::uint64_t &team = c.r[s0].d[0], &fighter = c.r[s1].d[0], &slot = c.r[s2].d[0], &spared = c.r[s3].d[0], &place = c.r[s4].d[0], &keep_down = c.r[s5].d[0];
    std::uint32_t &up_speed = c.f[20], &side_speed = c.f[21], &slow_time = c.f[22], &slow_scale = c.f[23], &life = c.f[24], &radius = c.f[25];

    std::uint32_t at(std::uint32_t field) const { return u32(fighter) + field; }

    // Lo tira: siempre si `keep_down` es 0; si no, solo al que se puede golpear.
    bool knock() {
        if (keep_down == 0u) {
            if (!ask(2, fn::fighter_enter_airborne_0402_00299280, 0x0027BC5Cu, fighter)) return false;
            cost(c, 2);
            return jump(0x0027BC18u);
        }
        const bool open = less_or_equal(c, g.read_float(at(luchador::tiempo_invulnerable)), kZero);
        cost(c, open ? 8 : 7);
        if (!open) return true;
        if (!ask(2, fn::fighter_enter_airborne_0407_002991C0, 0x0027BC14u, fighter)) return false;
        cost(c, 1);
        return true;
    }
    bool strike() {
        if (!ask(6, change_life_method(u32(fighter)), 0x0027BBD4u, fighter, 0, Float{life})) return false;
        st8(at(luchador::frenar_empuje), 0u);
        st32(at(luchador::velocidad_caida), 0u);
        st32(at(luchador::velocidad_horizontal), side_speed);
        st32(at(luchador::velocidad_subida), up_speed);
        cost(c, 6);
        if (!knock()) return false;
        if (!ask(4, fn::time_scale_start_0013EF70, 0x0027BC28u, fighter, Float{slow_scale}, Float{slow_time})) return false;
        if (!ask(2, fn::clear_twelve_slot_table_0028F6B0, 0x0027BC30u, at(luchador::pistas_movimiento))) return false;
        st8(at(luchador::bandera_pistas_movimiento), 1u);
        cost(c, 2);
        return true;
    }
    bool visit() {
        if (!ask(3, fn::team_get_fighter_0028A510, 0x0027BB0Cu, team, slot)) return false;
        fighter = answer();
        cost(c, 3);
        if (fighter == 0u) return true;
        cost(c, 2);
        if (fighter == spared) return true;
        if (!ask(4, method(fighter, kCanFightMethod), 0x0027BB30u, fighter)) return false;
        cost(c, 2);
        if (answer() == 0u) return true;
        g.copy128(ld32(at(luchador::puntero_nodo)) + matriz_de_nodo::traslacion, frame + kPlace, v0);
        for (const std::uint32_t axis : {0u, 4u, 8u}) g.write_float(frame + kWay + axis, g.sub(g.read_float(place + axis), g.read_float(frame + kPlace + axis)));
        g.write_float(frame + kWay + 12u, kOne);
        if (!ask(26, fn::vec3_length_00323E30, 0x0027BBA0u, frame + kWay)) return false;
        cost(c, 3);
        if (!less_or_equal(c, Float{c.f[0]}, Float{radius})) return true;
        cost(c, 4);
        return ld16(reg(c, gp) - gp_::estado_sin_dano_onda) == ld16(at(luchador::estado_accion)) || strike();
    }
};

// combat_apply_area_hit_to_team_fighters_0027BA70(a0 = combate, a1 = equipo, a2 = centro, a3 = luchador que se salva, t0 = respetar al invulnerable; f12 = radio, f13 = lo que se suma a la
// vida (negativo quita), f14 y f15 = camara lenta y cuanto dura, f16 = velocidad hacia el costado, f17 = hacia arriba): la onda que alcanza a los demas del equipo en un Big Bang Attack
// (t0 = 0) y al revivir (t0 = 1). La vida la quita igual al invulnerable: t0 solo decide si ademas lo tira.
// MOD-HOOK: a quien alcanza una onda: `visit`; que le hace: `strike` y `knock`.
bool combat_apply_area_hit_to_team_fighters_0027BA70(Cpu &c, std::uint32_t depth) {
    const std::uint64_t team = AreaHit::team_at(argument(c, 0), c.r[a1].d[0]);
    AreaHit hit{{{&c, depth}, AreaHit::kFrame.open(c)}};
    for (std::uint32_t i = 0u; i < AreaHit::kKeptFloats; ++i) st32(hit.frame + 4u * i, c.f[20 + i]);
    hit.team = team;
    hit.slot = 0u;
    hit.spared = c.r[a3].d[0];
    hit.place = c.r[a2].d[0];
    hit.keep_down = c.r[t0].d[0] & 0xFFu;
    li(c, s6, hit.frame + AreaHit::kPlace + 4u);
    li(c, s7, hit.frame + AreaHit::kPlace + 8u);
    li(c, s8, hit.frame + AreaHit::kPlace + 12u);
    for (std::uint32_t i = 0u; i < AreaHit::kKeptFloats; ++i) c.f[25 - i] = c.f[12 + i];
    cost(c, 36);
    for (;;) {
        if (!hit.visit()) return true;
        if (!hit.advance(hit.slot, TeamSearch::kPlaces)) break;
        if (!hit.jump(0x0027BB00u)) return true;
    }
    leave_in_v1(c, 0u);
    for (std::uint32_t i = 0u; i < AreaHit::kKeptFloats; ++i) c.f[20 + i] = ld32(hit.frame + 4u * i);
    cost(c, 20);
    return AreaHit::kFrame.close(c);
}

// ---- Dos preguntas de las lecciones y de la partida (lote 7 de la auditoria) ----

// check_type_and_state_match_0027B780(a0 = combate) -> v0: 1 si se esta peleando (fase_combate::pelea) con la camara puesta en los dos luchadores o en uno solo; 0 en la entrada, en un
// primer plano o en cualquier otra fase. Las lecciones esperan a esto para contar el tiempo.
bool check_type_and_state_match_0027B780(Cpu &c) {
    const std::uint32_t combat = argument(c, 0);
    leave_in_v1(c, fase_combate::pelea);
    if (ld16(combat + combate::fase) != fase_combate::pelea) {
        cost(c, 6);
        return return_unsigned(c, 0u);
    }
    const std::uint32_t mode = ld16(combat + combate::camara_pelea + camara_pelea::modo);
    const bool both = mode == modo_camara::pelea, one = mode == modo_camara::un_luchador;
    leave_in_v1(c, both ? modo_camara::pelea : modo_camara::un_luchador);
    cost(c, both ? 11 : one ? 14 : 15);
    return return_unsigned(c, both || one ? 1u : 0u);
}

// combat_scene_value_is_negative_0027F930(a0 = combate) -> v0: 1 si en un Big Bang Attack empezo el forcejeo y la barra paso del lado del rival (menor que 0; la misma cuenta que
// combat_update_cutscene_step_machine_001D1BB0). La leccion del forcejeo cuenta asi un acierto.
bool combat_scene_value_is_negative_0027F930(Cpu &c) {
    const std::uint32_t combat = argument(c, 0);
    leave_in_v1(c, fase_combate::escena_bba);
    int cycles = 6;
    bool rival_ahead = false;
    if (ld16(combat + combate::fase) == fase_combate::escena_bba) {
        const std::uint32_t scene = ld32(combat + combate::escena);
        cycles = 9;
        if (scene != 0u) {
            const std::uint32_t struggling = ld8(scene + escena_cinematica_combate::forcejeo_en_curso);
            leave_in_v1(c, struggling);
            cycles = 12;
            if (struggling != 0u) {
                const std::uint32_t bar = ld32(scene + escena_cinematica_combate::conjunto_sprites_escena);
                leave_in_v1(c, word(bar));
                leave_in_f0(c, kZero);
                rival_ahead = less(c, Float{ld32(bar + grupo_sprites_combate::valor_objetivo)}, kZero);
                cycles = rival_ahead ? 19 : 18;
            }
        }
    }
    cost(c, cycles);
    return return_unsigned(c, rival_ahead ? 1u : 0u);
}

// ---- Lo que se guarda antes de una escena y se repone despues (lote 7 de la auditoria) ----

// Los dos objetos incrustados camara_pelea::colocacion_atacante y colocacion_victima: donde estaba parado cada uno y que movimiento hacia.
struct FighterPlacing {
    static constexpr std::uint32_t kRows = 4u;                     // la matriz del nodo, en +0
    static constexpr std::uint32_t kSpeed = 68u, kFlag = 72u;      // decimal y byte: los de aca abajo
    static constexpr std::uint32_t kHasSpeed = 16u;                // de luchador::datos_movimiento_actual, std::uint16_t: en 0, no hay nada que guardar en kSpeed
    static constexpr std::uint32_t kActionSpeed = 28u, kActionFlag = 42u;  // de luchador::datos_accion_actual; que son no se miro
};

// object_snapshot_mat4_and_flags_0027B8A0(a0 = donde guardar, a1 = luchador): anota donde esta y que movimiento hace. No llama a nadie.
bool object_snapshot_mat4_and_flags_0027B8A0(Cpu &c) {
    const std::uint32_t saved = argument(c, 0), fighter = argument(c, 1);
    const std::uint32_t node = ld32(fighter + luchador::puntero_nodo), motion = ld16(fighter + luchador::id_movimiento_actual), playing = ld32(fighter + luchador::datos_movimiento_actual);
    Guest g{&c, 0u};
    for (std::uint32_t row = 0u; row < FighterPlacing::kRows; ++row) g.copy128(node + 16u * row, saved + 16u * row, a3);
    st16(saved + colocacion_luchador::id_movimiento, u16(motion));
    Float speed = kZero;
    cost(c, 21);
    if (ld16(playing + FighterPlacing::kHasSpeed) != 0u) {
        const std::uint32_t action = ld32(fighter + luchador::datos_accion_actual);
        cost(c, action != 0u ? 4 : 3);
        if (action != 0u) speed = g.read_float(action + FighterPlacing::kActionSpeed);
    }
    const std::uint32_t action = ld32(fighter + luchador::datos_accion_actual);
    g.write_float(saved + FighterPlacing::kSpeed, speed);
    leave_in_f0(c, speed);
    leave_in_v1(c, ld8(action + FighterPlacing::kActionFlag));
    st8(saved + FighterPlacing::kFlag, u8(reg(c, v1)));
    return return_nothing(c);
}

// fighter_reset_vectors_and_play_motion_0027B7C0(a0 = lo que guardo la anterior, a1 = luchador, a2 = si ademas hay que soltarlo): lo vuelve a poner donde estaba, con el movimiento que hacia
// desde el principio. Con a2 distinto de 0 (al volver de un Big Bang Attack) le saca la caida aparte y lo apoya en el piso; en la resurreccion va en 0.
// MOD-HOOK: donde queda cada uno al volver de una escena: `saved`, antes de copiar la matriz.
bool fighter_reset_vectors_and_play_motion_0027B7C0(Cpu &c, std::uint32_t depth) {
    constexpr OriginalFrame kFrame{64u, 0u, 3u};
    constexpr std::uint32_t kByte1764 = 1764u;  // del luchador; no se sabe quien lo lee
    constexpr std::uint32_t kNoMotion = 0xFFFFu;
    kFrame.open(c);
    // Donde los busca la traduccion.
    std::uint64_t &release = c.r[s0].d[0], &fighter = c.r[s1].d[0], &saved = c.r[s2].d[0];
    saved = c.r[a0].d[0];
    fighter = c.r[a1].d[0];
    release = c.r[a2].d[0];
    const auto at = [&](std::uint32_t field) { return u32(fighter) + field; };
    const auto ask = [&](int cycles, std::uint32_t target, std::uint32_t back, auto... values) {
        cost(c, cycles);
        return call_game(c, depth, target, back, values...);
    };

    const std::uint32_t node = ld32(at(luchador::puntero_nodo));
    constexpr Reg kThrough[FighterPlacing::kRows] = {a1, a0, v1, v0};  // las cuatro filas se leen antes de escribir la primera
    for (std::uint32_t row = 0u; row < FighterPlacing::kRows; ++row) ld128(align16(u32(saved) + 16u * row), c.r[kThrough[row]]);
    for (std::uint32_t row = 0u; row < FighterPlacing::kRows; ++row) st128(align16(node + 16u * row), c.r[kThrough[row]]);
    cost(c, 18);
    if (release != 0u) {
        st32(at(kExtraFall), 0u);
        if (!ask(3, fn::fighter_stop_moving_002A6550, 0x0027B874u, fighter)) return true;
        st8(at(kByte1764), 0u);
        cost(c, 2);
        if (cut_point(c, 0x0027B80Cu)) return true;
    } else {
        st8(at(kByte1764), 0u);
        cost(c, 1);
    }
    st16(at(luchador::id_movimiento_actual), u16(kNoMotion));  // para que ponerle el mismo no se tome por seguir con el que tenia
    if (!ask(4, fn::clear_001524E0, 0x0027B81Cu, at(luchador::reproductor_movimiento))) return true;
    if (!ask(5, fn::fighter_play_motion_002A6AA0, 0x0027B830u, fighter, ld16(u32(saved) + colocacion_luchador::id_movimiento), 0, kZero)) return true;

    const Float speed{ld32(u32(saved) + FighterPlacing::kSpeed)};
    leave_in_f0(c, speed);
    cost(c, 4);
    if (ld16(ld32(at(luchador::datos_movimiento_actual)) + FighterPlacing::kHasSpeed) != 0u) {
        const std::uint32_t action = ld32(at(luchador::datos_accion_actual));
        cost(c, action != 0u ? 4 : 3);
        if (action != 0u) st32(action + FighterPlacing::kActionSpeed, speed.bits);
    }
    const std::uint32_t flag = ld8(u32(saved) + FighterPlacing::kFlag), action = ld32(at(luchador::datos_accion_actual));
    leave_in_v1(c, word(action));
    st8(action + FighterPlacing::kActionFlag, u8(flag));
    cost(c, 4);
    if (release != 0u) {
        if (!ask(2, fn::fighter_snap_ground_update_matrices_002A3B70, 0x0027B884u, fighter)) return true;
        cost(c, 2);
        if (cut_point(c, 0x0027B860u)) return true;
    }
    cost(c, 7);
    return kFrame.close(c);
}

// object_copy_fields_and_call_children_0027DBF0(a0 = destino, a1 = origen, las dos camara_pelea) -> v0: a0. Copia la camara de la pelea para reponerla despues de una escena
// (camara_pelea::copia_respaldo_camara). Sus dos interpoladores no se copian: se le pide el valor a uno y se le pone al otro.
bool object_copy_fields_and_call_children_0027DBF0(Cpu &c, std::uint32_t depth) {
    constexpr OriginalFrame kFrame{48u, 0u, 2u};
    constexpr std::uint32_t kFirstWords = 3u, kWords = 13u;            // de +0 a +63: el reloj, el luchador, el paso y lo que sigue
    constexpr std::uint32_t kGetMethod = 8u, kSetMethod = 12u;         // de la tabla virtual de un interpolador
    struct Field { std::uint32_t at, bytes; };
    constexpr Field kMiddle[] = {{88u, 4u}, {96u, 16u}, {112u, 16u}, {128u, 4u}, {132u, 4u}, {136u, 1u}, {144u, 1u}};
    constexpr Field kLast[] = {{165u, 1u}, {166u, 1u}, {176u, 16u}, {192u, 2u}, {208u, 16u}, {224u, 4u}, {228u, 2u}, {232u, 4u}, {240u, 16u}, {256u, 16u}, {272u, 16u}, {288u, 1u}, {289u, 1u}};
    struct Pairs { std::uint32_t at, count, resume; int gap; };        // tiras de bytes, de a dos
    constexpr Pairs kPairs[] = {{145u, 3u, 0x0027DCE4u, 0}, {151u, 7u, 0x0027DD10u, 3}};
    struct Interpolator { std::uint32_t at, table, back_get, back_set; };
    constexpr Interpolator kInterpolators[] = {{camara_pelea::interpolador_guinada, camara_pelea::tabla_virtual_interpolador_a, 0x0027DC68u, 0x0027DC7Cu},
                                               {camara_pelea::interpolador_b, camara_pelea::tabla_virtual_interpolador_b, 0x0027DC8Cu, 0x0027DCA0u}};
    Guest g{&c, depth};
    kFrame.open(c);
    std::uint64_t &from = c.r[s0].d[0], &to = c.r[s1].d[0];  // donde los busca la traduccion
    to = c.r[a0].d[0];
    from = c.r[a1].d[0];
    const auto copy = [&](const Field &field) {
        const std::uint32_t source = u32(from) + field.at, target = u32(to) + field.at;
        if (field.bytes == 16u) g.copy128(source, target, v1);
        else if (field.bytes == 4u) st32(target, ld32(source));
        else if (field.bytes == 2u) st16(target, ld16(source));
        else st8(target, ld8(source));
    };
    const auto method = [](std::uint32_t object, std::uint32_t slot) { return ld32(ld32(object) + slot); };

    for (std::uint32_t i = 0u; i < kFirstWords; ++i) copy({4u * i, 4u});
    cost(c, 15);
    for (std::uint32_t left = kWords, at = 4u * kFirstWords; left != 0u;) {
        copy({at, 4u});
        --left;
        at += 4u;
        cost(c, 7);
        // Por donde va, donde lo busca la traduccion si se corta aca.
        c.r[v1].d[0] = left;
        li(c, a2, u32(to) + at);
        li(c, a3, u32(from) + at);
        if (left != 0u && cut_point(c, 0x0027DC2Cu)) return true;
    }
    copy({64u, 2u});
    copy({68u, 4u});
    int cycles = 8;
    for (const Interpolator &one : kInterpolators) {
        cost(c, cycles);
        if (!call_game(c, depth, method(u32(from) + one.table, kGetMethod), one.back_get, u32(from) + one.at)) return true;
        const Float value{c.f[0]};
        cost(c, 5);
        if (!call_game(c, depth, method(u32(to) + one.table, kSetMethod), one.back_set, u32(to) + one.at, value)) return true;
        cycles = 4;
    }
    for (const Field &field : kMiddle) copy(field);
    cost(c, 17);
    for (const Pairs &strip : kPairs) {
        li(c, a2, u32(from) + strip.at);
        li(c, a1, u32(to) + strip.at);
        cost(c, strip.gap);
        for (std::uint32_t left = strip.count; left != 0u;) {
            const std::uint8_t one = ld8(reg(c, a2)), other = ld8(reg(c, a2) + 1u);
            st8(reg(c, a1), one);
            st8(reg(c, a1) + 1u, other);
            li(c, a2, reg(c, a2) + 2u);
            li(c, a1, reg(c, a1) + 2u);
            c.r[a0].d[0] = --left;
            cost(c, 8);
            if (left != 0u && cut_point(c, strip.resume)) return true;
        }
    }
    for (const Field &field : kLast) copy(field);
    // Lo ultimo que copio, y su propio destino.
    leave_in_f0(c, g.read_float(from + camara_pelea::dt));
    leave_in_v1(c, ld8(u32(from) + 289u));
    c.r[v0].d[0] = to;
    cost(c, 32);
    return kFrame.close(c);
}

// ---- Un cuadro de la escena, y el velo blanco (lote 7 de la auditoria) ----

struct ScenePlayback {
    static constexpr OriginalFrame kFrame{176u, 16u, 4u};  // f20 va abajo de todo
    static constexpr std::uint32_t kStageTarget = 128u, kStageEye = 144u, kStep = 172u;  // en la pila
    // De escena_cinematica_combate::reparto_escena: la lista de los que actuan, 32 bytes cada uno, y cuantos son.
    static constexpr std::uint32_t kActors = 0u, kActorCount = 64u, kActorBytes = 32u, kActorSound = 4u;  // std::uint16_t: que tiene que sonar en este cuadro, o 0
    static constexpr std::uint32_t kVoices = 100u, kOwnSounds = 200u;      // hasta 99, los sonidos comunes; desde ahi, las voces; desde 200, los propios
    static constexpr std::uint32_t kCameraEye = 16u, kCameraTarget = 32u;  // de escena_cinematica_combate::controlador_camara_80
    static constexpr std::uint32_t kStageStepMethod = 152u;                // de la tabla virtual del escenario: (escenario, paso de tiempo)

    Guest g;
    std::uint32_t frame;
    Cpu &c = *g.c;
    // Donde los busca la traduccion. Al terminar los sonidos, `actor` y `offset` pasan a ser la camara de la escena y el escenario.
    std::uint64_t &offset = c.r[s0].d[0], &actor = c.r[s1].d[0], &running = c.r[s2].d[0], &self = c.r[s3].d[0];
    std::uint64_t &stage = c.r[s0].d[0], &view = c.r[s1].d[0];

    std::uint32_t at(std::uint32_t field) const { return u32(self) + field; }
    std::uint32_t get(std::uint32_t field) const { return ld32(at(field)); }
    std::uint32_t cast() const { return ld32(get(combate::escena) + escena_cinematica_combate::reparto_escena); }
    std::uint32_t sound_at(std::uint32_t list) const { return ld32(list + kActors) + u32(offset) + kActorSound; }
    bool listed(std::uint32_t list) const { return i32(u32(actor)) < i32(ld32(list + kActorCount)); }
    // Todo lo que devuelve bool: false = el hilo cambio, hay que salir sin tocar nada.
    template <class... A> bool ask(int cycles, std::uint32_t target, std::uint32_t back, A... values) {
        cost(c, cycles);
        return call_game(c, g.depth, target, back, values...);
    }
    bool jump(std::uint32_t resume) { return !cut_point(c, resume); }

    // El primero es el que ataca, y el segundo el que recibe; en la pose del ganador esos dos estan vacios y valen el ganador y el perdedor.
    std::uint32_t speaker() {
        const bool first = actor == 0u;
        const std::uint32_t chosen = get(first ? combate::escena_atacante : combate::escena_victima);
        cost(c, chosen != 0u ? (first ? 7 : 6) : 8);
        return chosen != 0u ? chosen : get(first ? combate::ganador : combate::perdedor);
    }
    // Lo que el guion de la escena pide que suene; despues lo borra.
    bool play_sound() {
        const std::uint32_t fighter = speaker(), list = cast();
        std::uint32_t sound = 0u;
        cost(c, 3);
        if (list == 0u) {
            cost(c, 2);
            c.r[v0].d[0] = 0u;
            if (!jump(0x0027F65Cu)) return false;
        } else {
            const bool in_list = listed(list);
            if (in_list) sound = ld16(sound_at(list));
            cost(c, in_list ? 8 : 5);
        }
        cost(c, 2);
        if (sound == 0u) return true;
        if (sound < kVoices) {
            if (!ask(6, fn::fighter_play_common_sound_002A74B0, 0x0027F780u, fighter, sound, 0)) return false;
            cost(c, 2);
            if (!jump(0x0027F69Cu)) return false;
            cost(c, 1);
        } else if (sound < kOwnSounds) {
            if (!ask(9, fn::fighter_play_voice_002A7080, 0x0027F688u, fighter, sound - kVoices)) return false;
            cost(c, 2);
        } else {
            if (!ask(10, fn::fighter_play_own_sound_002A71D0, 0x0027F69Cu, fighter, sound - kOwnSounds, 0)) return false;
            cost(c, 1);
        }
        const std::uint32_t now = cast();
        cost(c, 3);
        if (now == 0u) return true;
        cost(c, 4);
        if (listed(now)) {
            st16(sound_at(now), 0u);
            cost(c, 3);
        }
        return true;
    }
    bool play_sounds() {
        actor = 0u;
        offset = 0u;
        cost(c, 2);
        for (;;) {
            if (!play_sound()) return false;
            ++actor;
            offset += kActorBytes;
            cost(c, 4);
            if (actor >= 2u) return true;
            if (!jump(0x0027F5F8u)) return false;
        }
    }
    // El escenario se dibuja segun desde donde mira la escena, y la camara de la pelea la sigue.
    bool follow_view() {
        const std::uint32_t scene = get(combate::escena);
        stage = word(get(combate::escenario));
        view = word(ld32(scene + escena_cinematica_combate::controlador_camara_80));
        cost(c, 4);
        if (stage != 0u) {
            g.copy128(view + kCameraTarget, frame + kStageTarget, v0);
            g.copy128(view + kCameraEye, frame + kStageEye, v0);
            if (!ask(17, fn::update_grid_cell_visibility_from_camera_0015FF50, 0x0027F72Cu, stage, frame + kStageEye, frame + kStageTarget)) return false;
            cost(c, 4);
            if (ld16(at(combate::escena_variante)) == variante_bba::reubica_escenario &&
                !ask(5, ld32(ld32(u32(stage) + tarea_escenario::tabla_virtual) + kStageStepMethod), 0x0027F750u, stage, Float{c.f[20]})) return false;
        }
        const std::uint32_t camera = at(combate::camara_pelea);
        g.copy128(view + kCameraEye, camera + camara_pelea::ojo, v0);
        g.copy128(view + kCameraTarget, camera + camara_pelea::objetivo, v0);
        return ask(6, fn::fight_camera_fade_blockers_00288F70, 0x0027F768u, camera);
    }
};

// combat_update_cutscene_and_play_events_0027F5B0(a0 = combate) -> v0: un cuadro de la escena en curso (Big Bang Attack, agarre o pose del ganador): la mueve, hace sonar lo que pide cada
// uno de los dos y pone la camara de la pelea donde mira la escena. Devuelve 1 mientras sigue y 0 cuando termino; en ese caso no hace nada mas.
// MOD-HOOK: los sonidos y las voces de una escena: `play_sound`. La camara de una escena: `follow_view`.
bool combat_update_cutscene_and_play_events_0027F5B0(Cpu &c, std::uint32_t depth) {
    const std::uint64_t combat = c.r[a0].d[0];
    ScenePlayback scene{{&c, depth}, ScenePlayback::kFrame.open(c)};
    st32(scene.frame, c.f[20]);
    scene.self = combat;
    c.f[20] = scene.get(combate::dt);
    st32(scene.frame + ScenePlayback::kStep, c.f[20]);
    if (!scene.ask(13, fn::combat_update_cutscene_step_machine_001D1BB0, 0x0027F5E4u, scene.get(combate::escena), scene.frame + ScenePlayback::kStep)) return true;
    scene.running = c.r[v0].d[0] & 0xFFu;
    cost(c, 3);
    if (scene.running != 0u && (!scene.play_sounds() || !scene.follow_view())) return true;
    c.r[v0].d[0] = scene.running;
    c.f[20] = ld32(scene.frame);
    cost(c, 10);
    return ScenePlayback::kFrame.close(c);
}

// object_reset_child_and_notify_0027B9C0(a0 = combate, f12 = cuanto avanza por cuadro; al llegar a 1 termina): un destello: la pantalla pasa de blanco opaco a blanco transparente. Lo usan revivir y las piezas del escenario
// que se rompen.
// MOD-HOOK: el color del destello: kFlash y kGone.
bool object_reset_child_and_notify_0027B9C0(Cpu &c, std::uint32_t depth) {
    constexpr OriginalFrame kFrame{64u, 0u, 1u};
    constexpr std::uint32_t kGone = 32u, kFlash = 48u;  // en la pila: los dos colores
    constexpr std::uint32_t kScreenFade = 128u;         // de combate, sin nombre (ver fight_camera_start_gauge_full_00285340)
    constexpr std::uint32_t kFadeClock = 0u, kFadeSpeed = 4u, kFadeTo = 16u, kFadeFrom = 32u, kFadeColor = 48u, kFadeTable = 12u, kShowMethod = 16u;  // (velo, tareas de la camara)
    Guest g{&c, depth};
    std::uint64_t &self = c.r[s0].d[0];  // donde lo busca la traduccion
    const std::uint32_t frame = kFrame.open(c);
    self = c.r[a0].d[0];
    const auto veil = [&] { return ld32(u32(self) + kScreenFade); };
    const auto state = [&] { return ld32(veil()); };
    for (std::uint32_t i = 0u; i < 4u; ++i) {
        g.write_float(frame + kFlash + 4u * i, kOne);
        g.write_float(frame + kGone + 4u * i, i < 3u ? kOne : kZero);
    }
    g.copy128(frame + kFlash, state() + kFadeColor, a1);
    const std::uint32_t fade = state();
    g.copy128(fade + kFadeColor, fade + kFadeFrom, v1);
    g.write_float(fade + kFadeClock, kZero);
    g.copy128(frame + kGone, fade + kFadeTo, v0);
    st32(state() + kFadeSpeed, c.f[12]);
    cost(c, 28);
    if (!call_game(c, depth, fn::get_game_001363C0, 0x0027BA30u)) return true;
    const std::uint32_t camera = ld32(reg(c, v0) + juego::camara_principal), shown = veil();
    cost(c, camera != 0u ? 9 : 8);
    if (!call_game(c, depth, ld32(ld32(shown + kFadeTable) + kShowMethod), 0x0027BA54u, shown, camera != 0u ? camera + camara::gestor_tareas : 0u)) return true;
    cost(c, 4);
    return kFrame.close(c);
}

// ---- El color de un dibujo (ultimas limpias de la auditoria) ----

// Dos metodos de un objeto_con_sprites (dato::tv_objeto_con_sprites, +40 y +36): leer y cambiar el color del dibujo al que apunta la primera palabra del objeto. Lo que mueve el color no mira que dibujo es.
constexpr std::uint32_t kDrawingColor = 192u;  // Vec4; el cuarto, la opacidad

// object_get_drawing_color_00330FB0(a0 = donde, a1 = objeto): el color del dibujo.
bool object_get_drawing_color_00330FB0(Cpu &c) {
    const std::uint32_t out = argument(c, 0);
    ld128(align16(ld32(argument(c, 1)) + kDrawingColor), c.r[v1]);
    for (const std::uint32_t i : {0u, 4u, 8u}) st32(out + i, 0u);  // un color de fabrica, que se pisa enseguida
    st32(out + 12u, kOne.bits);
    st128(align16(out), c.r[v1]);
    cost(c, 9);
    return return_nothing(c);
}

// sprite_set_vec4_192_and_update_alpha_rect_00330FE0(a0 = objeto, a1 = color): le pone ese color al dibujo y le avisa.
bool sprite_set_vec4_192_and_update_alpha_rect_00330FE0(Cpu &c, std::uint32_t depth) {
    constexpr OriginalFrame kFrame{32u, 0u, 0u};
    const std::uint32_t self = argument(c, 0), color = argument(c, 1);
    kFrame.open(c);
    Guest{&c, depth}.copy128(color, ld32(self) + kDrawingColor, v1);
    cost(c, 7);
    if (!call_game(c, depth, fn::sprite_update_alpha_rect_and_color_0014BBD0, 0x00330FFCu, ld32(self))) return true;
    cost(c, 3);
    return kFrame.close(c);
}

// ---- Preparar una escena: la de la resurreccion, los dibujos que salen con ella y sus archivos (ultimas limpias de la auditoria) ----

// object_init_children_and_allocate_block_001D1880(a0 = escena_cinematica_combate, a1 = quien la pide, a2 = combate::camara): pone en marcha la escena de la resurreccion: carga a los actores, pone la camara
// mirando al costado desde el origen, la empieza y crea el velo que va delante de todo.
bool object_init_children_and_allocate_block_001D1880(Cpu &c, std::uint32_t depth) {
    constexpr OriginalFrame kFrame{128u, 0u, 5u};
    constexpr std::uint32_t kTargetPoint = 96u, kEyePoint = 112u;                      // en la pila
    constexpr std::uint32_t kEntries = 104u, kEntryBytes = 28u, kEntryActor = 16u, kEntryCount = 130u;  // de la escena: lo que trae su archivo
    constexpr std::uint32_t kFightRig = 784u;                                           // el controlador_camara que hay dentro de combate::camara y de escena_cinematica_combate::camara_combate
    // El velo: tres partes, cada una con un puntero al principio.
    constexpr std::uint32_t kVeilBytes = 1168u, kFade = 16u, kNode = 420u, kModel = 448u, kBody = 736u, kVeilTable = 12u, kNodeOwner = 704u;
    constexpr std::uint32_t kFadeTable = 388u, kFadeShift = 400u, kModelNode = 256u, kModelTable = 276u, kModelShift = 280u, kNodeTable = 16u, kNodeShift = 20u, kBodyTable = 144u, kBodyShift = 416u;
    std::uint64_t &self = c.r[s0].d[0], &offset = c.r[s1].d[0], &index = c.r[s2].d[0], &camera = c.r[s3].d[0], &owner = c.r[s4].d[0];  // donde los busca la traduccion
    std::uint64_t &veil = c.r[s2].d[0];
    Guest g{&c, depth};
    const auto ask = [&](int cycles, std::uint32_t target, std::uint32_t back, auto... values) {
        cost(c, cycles);
        return call_game(c, depth, target, back, values...);
    };
    const auto at = [&](std::uint32_t field) { return u32(self) + field; };
    const auto get = [&](std::uint32_t field) { return ld32(at(field)); };

    const std::uint64_t scene = c.r[a0].d[0], asked_by = c.r[a1].d[0], fight_camera = c.r[a2].d[0];
    const std::uint32_t frame = kFrame.open(c);
    self = scene;
    owner = asked_by;
    camera = fight_camera;
    index = 0u;
    cost(c, 14);
    if (ld16(at(kEntryCount)) != 0u) {
        offset = 0u;
        cost(c, 1);
        for (;;) {
            if (!ask(5, fn::scene_cast_call_two_methods_per_entry_001B6E20, 0x001D18D0u, get(escena_cinematica_combate::reparto_escena), ld32(get(kEntries) + u32(offset) + kEntryActor))) return true;
            index = word(u32(index) + 1u);
            offset = word(u32(offset) + kEntryBytes);
            cost(c, 5);
            if (index >= ld16(at(kEntryCount))) break;
            if (cut_point(c, 0x001D18BCu)) return true;
        }
        cost(c, 1);
    }
    if (!ask(3, fn::init_scene_cast_actors_001B7A40, 0x001D18F4u, get(escena_cinematica_combate::reparto_escena), get(escena_cinematica_combate::vista_camara_combate))) return true;
    if (!ask(4, fn::scene_cast_update_animation_entries_001B7E60, 0x001D1904u, get(escena_cinematica_combate::reparto_escena), reg(c, gp) - gp_::escena_animacion_comienzo, 0)) return true;

    const std::uint32_t rig = u32(camera) + kFightRig;
    const auto place = [&](std::uint32_t point, Float x, std::uint32_t field) {
        g.write_float(frame + point, x);
        g.write_float(frame + point + 4u, kZero);
        g.write_float(frame + point + 8u, kZero);
        g.write_float(frame + point + 12u, kOne);
        g.copy128(frame + point, rig + field, v0);
    };
    place(kEyePoint, kZero, controlador_camara::ojo);
    place(kTargetPoint, kOne, controlador_camara::objetivo);
    g.write_float(rig + controlador_camara::giro, kZero);
    if (!ask(16, fn::camera_rig_look_at_001597F0, 0x001D1944u, rig)) return true;
    st32(at(escena_cinematica_combate::controlador_camara_80), get(escena_cinematica_combate::camara_combate) + kFightRig);
    if (!ask(7, fn::start_scene_camera_cast_and_effects_001AFFD0, 0x001D1960u, self, owner, camera)) return true;
    g.write_float(at(escena_cinematica_combate::empuje_giro), kZero);

    if (!ask(3, fn::operator_new_00100590, 0x001D196Cu, kVeilBytes)) return true;
    veil = c.r[v0].d[0];
    cost(c, 2);
    if (veil != 0u) {
        const std::uint32_t object = u32(veil);
        const auto fade = [&] { return ld32(object); };
        const auto model = [&] { return ld32(object + 4u); };
        const auto body = [&] { return ld32(object + 8u); };
        const auto node = [&] { return ld32(model() + kModelNode); };
        st32(object, object + kFade);
        st32(object + kNodeOwner, object + kNode);
        offset = 1u;
        st32(object + 4u, object + kModel);
        st32(object + 8u, object + kBody);
        if (!ask(10, fn::construct_001B6380, 0x001D19B0u, object + kFade)) return true;
        if (!ask(2, fn::construct_object_clear_fields_set_table_0013EF40, 0x001D19B8u, object + kNode)) return true;
        if (!ask(3, fn::model_base_construct_with_fields_00151450, 0x001D19C4u, object + kModel, 0)) return true;
        if (!ask(3, fn::construct_00319160, 0x001D19D0u, object + kBody, 1)) return true;
        st32(object + kVeilTable, dato::tv_velo);
        st32(fade() + kFadeTable, dato::tv_velo_fundido);
        st32(model() + kModelTable, dato::tv_velo_modelo);
        st32(node() + kNodeTable, dato::tv_velo_nodo);
        st32(body() + kBodyTable, dato::tv_velo_cuerpo);
        // Cuanto hay desde cada base hasta su parte.
        st32(fade() + kFadeShift, object + kFade - fade());
        st32(node() + kNodeShift, object + kNode - node());
        st32(model() + kModelShift, object + kModel - model());
        st32(body() + kBodyShift, object + kBody - body());
        cost(c, 38);
        if (cut_point(c, 0x001D1974u)) return true;
    }
    st32(at(escena_cinematica_combate::fundido_pantalla_232), u32(veil));
    if (!ask(3, fn::call_189070_then_mark_owner_001889D0, 0x001D1980u, get(escena_cinematica_combate::fundido_pantalla_232))) return true;
    cost(c, 9);
    return kFrame.close(c);
}

// duel_show_001D5EB0(a0 = grupo_sprites_combate): muestra lo que se ve en el duelo de botones (el forcejeo del Big Bang Attack la llama al destapar la imagen): los seis de una
// tabla, los dos sueltos y los dos modelos; y, si hay quien los cree, el efecto 39.
bool duel_show_001D5EB0(Cpu &c, std::uint32_t depth) {
    constexpr OriginalFrame kFrame{64u, 0u, 3u};
    constexpr std::uint32_t kEntries = 6u, kEntryFirst = 2272u, kEntryBytes = 1136u, kModelCount = 2u, kEffect = 39u, kDrawList = 672u;  // kDrawList: de la camara
    struct Method { std::uint32_t table, slot; };  // donde tiene cada clase su tabla virtual, y cual es
    constexpr Method kEntryShow{16u, 20u}, kFirstShow{8u, 112u}, kSecondShow{8u, 48u}, kModelShow{276u, 184u}, kCreate{56u, 128u}, kPlace{144u, 96u};
    std::uint64_t &self = c.r[s2].d[0];  // donde los busca la traduccion
    Guest g{&c, depth};
    const auto call_method = [&](int cycles, std::uint32_t object, Method method, std::uint32_t back, auto... values) {
        cost(c, cycles);
        return call_game(c, depth, ld32(ld32(object + method.table) + method.slot), back, object, values...);
    };
    const std::uint64_t group = c.r[a0].d[0];
    kFrame.open(c);
    self = group;
    const auto get = [&](std::uint32_t field) { return ld32(u32(self) + field); };
    // La lista de dibujo de la camara, o 0 si no hay camara.
    const auto draw_list = [&] {
        const std::uint32_t camera = get(grupo_sprites_combate::camara);
        cost(c, camera != 0u ? 4 : 3);
        return camera != 0u ? camera + kDrawList : 0u;
    };

    {
        std::uint64_t &index = c.r[s1].d[0], &offset = c.r[s0].d[0];
        index = 0u;
        offset = 0u;
        cost(c, 8);
        for (;;) {
            if (!call_method(8, get(grupo_sprites_combate::dibujos) + kEntryFirst + u32(offset), kEntryShow, 0x001D5EF0u, get(grupo_sprites_combate::argumento_colocacion), 0)) return true;
            ++index;
            offset += kEntryBytes;
            cost(c, 4);
            if (index >= kEntries) break;
            if (cut_point(c, 0x001D5ED0u)) return true;
        }
    }
    std::uint32_t list = draw_list();
    if (!call_method(5, get(grupo_sprites_combate::sprite_primero), kFirstShow, 0x001D5F24u, list)) return true;
    list = draw_list();
    if (!call_method(5, get(grupo_sprites_combate::hijo_rectangulo), kSecondShow, 0x001D5F48u, list)) return true;
    {
        std::uint64_t &index = c.r[s0].d[0], &from = c.r[s1].d[0];
        index = 0u;
        from = self;
        cost(c, 2);
        for (;;) {
            if (!call_method(5, ld32(u32(from) + grupo_sprites_combate::modelo_primero), kModelShow, 0x001D5F64u, 0)) return true;
            ++index;
            from = word(u32(from) + 4u);
            cost(c, 4);
            if (index >= kModelCount) break;
            if (cut_point(c, 0x001D5F50u)) return true;
        }
    }
    cost(c, 3);
    if (get(grupo_sprites_combate::creador_de_efectos) != 0u) {
        st32(reg(c, gp) - gp_::puntero_camara, get(grupo_sprites_combate::camara));
        if (!call_method(10, get(grupo_sprites_combate::creador_de_efectos), kCreate, 0x001D5FB8u, kEffect, 0, get(grupo_sprites_combate::argumento_colocacion), 0)) return true;
        st32(u32(self) + grupo_sprites_combate::efecto_del_choque, reg(c, v0));
        const std::uint32_t place = u32(self) + grupo_sprites_combate::vector_colocacion;
        g.copy128(dato::vector_inicial_efecto_combate, place, v0);
        if (!call_method(9, get(grupo_sprites_combate::efecto_del_choque), kPlace, 0x001D5FDCu, place)) return true;
        cost(c, 2);
        if (cut_point(c, 0x001D5F80u)) return true;
    }
    cost(c, 2);
    if (!call_game(c, depth, fn::duel_draw_time_left_001D6BD0, 0x001D5F88u, self)) return true;
    cost(c, 7);
    return kFrame.close(c);
}

// Trae del disco un archivo comprimido, que depende del idioma, y lo deja listo para pedirle partes. Un paso por cuadro (+0); los demas numeros no hacen nada.
struct PackedFileTask {
    static constexpr OriginalFrame kFrame{64u, 0u, 2u};
    enum Step : std::uint32_t { kRequest = 0u, kUnpack = 1u, kDestroy = 1000u };
    static constexpr std::uint32_t kColumn = 60u, kRow = 64u, kReady = 88u;  // de la tarea: que archivo, y si ya se puede usar
    // Los datos del disco: el primer archivo de cada fila y columna, y cuanto se le suma en cada uno de los siete idiomas.
    static constexpr std::uint32_t kFiles = dato::archivos_comprimidos_por_personaje, kLanguageShift = dato::archivo_corrimiento_por_idioma, kLanguages = 7u, kShiftCopy = 48u;  // la copia, en la pila
    static constexpr std::uint32_t kRequestBytes = 20u, kPackedRequestBytes = 36u, kUnpackedBytes = 8u;                     // kUnpackedBytes: del archivo comprimido, cuanto ocupa abierto
    // Metodos de una peticion_archivo.
    static constexpr std::uint32_t kDestroyMethod = 8u, kOpen = 12u, kRead = 20u, kBusy = 24u, kClose = 28u, kSize = 32u;

    Cpu &c;
    std::uint32_t depth;
    std::uint64_t &self = c.r[s0].d[0], &object = c.r[s1].d[0];  // donde los busca la traduccion

    std::uint32_t at(std::uint32_t field) const { return u32(self) + field; }
    std::uint32_t get(std::uint32_t field) const { return ld32(at(field)); }
    // Todo lo que devuelve bool: false = una llamada no volvio, hay que salir sin tocar nada.
    template <class... A> bool ask(int cycles, std::uint32_t target, std::uint32_t back, A... values) {
        cost(c, cycles);
        return call_game(c, depth, target, back, values...);
    }
    template <class... A> bool ask_request(int cycles, std::uint32_t field, std::uint32_t slot, std::uint32_t back, A... values) {
        const std::uint32_t request = get(field);
        return ask(cycles, ld32(ld32(request + peticion_archivo::tabla_virtual) + slot), back, request, values...);
    }
    void next_step(int cycles) {
        li(c, v1, ld16(at(0u)) + 1u);
        st16(at(0u), u16(reg(c, v1)));
        cost(c, cycles);
    }
    bool request() {
        if (!ask(2, fn::operator_new_00100590, 0x001DABE8u, kRequestBytes)) return false;
        object = c.r[v0].d[0];
        cost(c, 2);
        if (object != 0u && !ask(2, fn::file_request_construct_00154D40, 0x001DABF8u, object)) return false;
        st32(at(tarea_carga_archivos::pedido_archivo_a), u32(object));

        // El original copia la lista de los idiomas a la pila, y el juego puede cortar en el medio.
        const std::uint32_t copy = reg(c, sp) + kShiftCopy;
        li(c, a2, ld32(kFiles + 4u * (get(kColumn) + 2u * get(kRow))));
        li(c, a1, kLanguageShift);
        li(c, a0, copy);
        li(c, v1, kLanguages);
        cost(c, 14);
        for (;;) {
            st16(reg(c, a0), ld16(reg(c, a1)));
            li(c, a0, reg(c, a0) + 2u);
            li(c, a1, reg(c, a1) + 2u);
            li(c, v1, reg(c, v1) - 1u);
            cost(c, 7);
            if (reg(c, v1) == 0u) break;
            if (cut_point(c, 0x001DAC30u)) return false;
        }
        const std::uint32_t language = ld16(reg(c, gp) - gp_::idioma_textos);
        const std::uint32_t file = u32(i16(u16(reg(c, a2)))) + u32(i16(ld16(copy + 2u * language)));
        if (!ask_request(11, tarea_carga_archivos::pedido_archivo_a, kOpen, 0x001DAC78u, file)) return false;
        if (!ask_request(5, tarea_carga_archivos::pedido_archivo_a, kSize, 0x001DAC8Cu)) return false;
        if (!ask(2, fn::memory_alloc_from_global_heap_00100270, 0x001DAC94u, c.r[v0].d[0])) return false;
        st32(at(tarea_carga_archivos::bufer_comprimido), reg(c, v0));
        if (!ask_request(8, tarea_carga_archivos::pedido_archivo_a, kRead, 0x001DACB4u, get(tarea_carga_archivos::bufer_comprimido), 0, 0)) return false;
        next_step(4);
        return true;
    }
    bool unpack() {
        if (!ask_request(5, tarea_carga_archivos::pedido_archivo_a, kBusy, 0x001DACD8u)) return false;
        cost(c, 2);
        if (c.r[v0].d[0] != 0u) return true;
        if (!ask_request(5, tarea_carga_archivos::pedido_archivo_a, kClose, 0x001DACF4u)) return false;
        object = word(get(tarea_carga_archivos::bufer_comprimido));
        if (!ask(3, fn::memory_alloc_from_global_heap_00100270, 0x001DAD00u, ld32(u32(object) + kUnpackedBytes))) return false;
        st32(at(tarea_carga_archivos::bufer_descompresion), reg(c, v0));
        if (!ask(4, fn::decompress_then_10f6e0_001892C0, 0x001DAD10u, object, get(tarea_carga_archivos::bufer_descompresion))) return false;
        if (!ask(2, fn::operator_delete_array_00100380, 0x001DAD18u, get(tarea_carga_archivos::bufer_comprimido))) return false;
        st32(at(tarea_carga_archivos::bufer_comprimido), 0u);
        if (!ask(3, fn::operator_new_00100590, 0x001DAD24u, kPackedRequestBytes)) return false;
        object = c.r[v0].d[0];
        cost(c, 2);
        if (object != 0u) {
            if (!ask(2, fn::file_request_construct_00154D40, 0x001DAD34u, object)) return false;
            st32(u32(object) + peticion_archivo::tabla_virtual, dato::tv_peticion_archivo);
            for (const std::uint32_t field : {20u, 24u, 28u, 32u}) st32(u32(object) + field, 0u);  // lo que agrega esta clase; el ultimo son dos de 16 bits
            cost(c, 8);
        }
        st32(at(tarea_carga_archivos::pedido_archivo_b), u32(object));
        if (!ask(4, fn::request_bind_header_00153FE0, 0x001DAD64u, get(tarea_carga_archivos::pedido_archivo_b), get(tarea_carga_archivos::bufer_descompresion))) return false;
        st8(at(kReady), 1u);
        next_step(6);
        return true;
    }
    bool destroy_request(std::uint32_t field, int cycles, std::uint32_t back) {
        cost(c, cycles);
        if (get(field) != 0u && !ask_request(4, field, kDestroyMethod, back, 1)) return false;
        st32(at(field), 0u);
        return true;
    }
    bool free_buffer(std::uint32_t field, std::uint32_t back) {
        if (!ask(3, fn::operator_delete_array_00100380, back, get(field))) return false;
        st32(at(field), 0u);
        return true;
    }
    bool destroy() {
        return destroy_request(tarea_carga_archivos::pedido_archivo_a, 3, 0x001DAD98u) && destroy_request(tarea_carga_archivos::pedido_archivo_b, 4, 0x001DADB8u) &&
               free_buffer(tarea_carga_archivos::bufer_comprimido, 0x001DADC4u) && free_buffer(tarea_carga_archivos::bufer_descompresion, 0x001DADD0u) &&
               ask(3, fn::call_136980_if_set_then_136cf0_00136940, 0x001DADDCu, self);
    }
};

// file_load_and_decompress_two_requests_001DABA0(a0 = tarea_carga_archivos): un cuadro de la carga.
bool file_load_and_decompress_two_requests_001DABA0(Cpu &c, std::uint32_t depth) {
    const std::uint64_t task = c.r[a0].d[0];
    PackedFileTask::kFrame.open(c);
    PackedFileTask load{c, depth};
    load.self = task;
    const std::uint32_t step = ld16(load.at(0u));
    cost(c, 9);
    if (step == PackedFileTask::kDestroy) {
        if (!load.destroy()) return true;
    } else {
        leave_in_v1(c, 1u);
        cost(c, 3);
        if (step == PackedFileTask::kUnpack) {
            if (!load.unpack()) return true;
        } else {
            cost(c, 2);
            if (step == PackedFileTask::kRequest && !load.request()) return true;
            if (step != PackedFileTask::kRequest) cost(c, 1);
        }
    }
    cost(c, 5);
    return PackedFileTask::kFrame.close(c);
}

}  // namespace clean
