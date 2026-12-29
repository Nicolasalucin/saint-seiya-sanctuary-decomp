// combat: los pedazos del escenario que se rompen, en C++ comun (etapa 4). Lo incluye overrides_clean.cpp, despues de fighter_clean.cpp.
//
// Sus puntos de retorno no estan en config/overrides.txt: lo que sobrevive a una llamada va en los registros y la pila del original (ver "Funciones que
// llaman a otras sin ser corrutinas" en fighter_clean.cpp).
// Comprobacion: python tools/re/etapa4_check.py 283900 2AFA30 283680 283F30 284780 284940

namespace clean {

// broken_stage_piece_update_fall_and_land_00283900(a0 = efecto_piezas_rotas, f12 = paso de tiempo): un cuadro de una pieza rompible del escenario. Entera no hace nada; al romperse
// (stage_break_matching_pieces_random_motion_00283FA0) queda floja y se hunde de a poco, soltando el efecto 14 (seria polvo: no se miro en pantalla); despues cae girando, y al pasar la altura del piso desaparece con un ruido.
// No rebota ni choca con nada: el piso es una altura fija.
// MOD-HOOK: cuanto se hunde floja: kSink, por cuadro; cuanto dura asi: efecto_piezas_rotas::tiempo_restante (en 0, cae en el acto).
// MOD-HOOK: como cae: velocidad, aceleracion y giro de la pieza, que se sortean al romperla; kDrag es cuanto conserva por cuadro del empuje de costado.
// MOD-HOOK: donde termina: kFloor (la altura crece hacia abajo). Para que rebote, dar vuelta ahi la velocidad en vez de pasar a kGone. El ruido: kLandSound.
bool broken_stage_piece_update_fall_and_land_00283900(Cpu &c, std::uint32_t depth) {
    static constexpr OriginalFrame kFrame{912u, 16u, 6u};
    enum State : std::uint32_t { kWhole = 1u, kLoose = 2u, kFalling = 3u, kGone = 4u };  // efecto_piezas_rotas::estado
    constexpr Float kSink{0x3DCCCCCDu}, kDrag{0x3F666666u}, kFloor{f32(20.0f)};           // 0,1 y 0,9
    constexpr std::uint32_t kLandSound = 60u, kNoGroup = 0xFFFFu;
    constexpr std::uint32_t kPieceTable = 276u, kPieceMatrix = 288u, kHidePieceMethod = 108u;  // de la pieza: su tabla virtual, donde esta y (pieza, 1 esconder o 0 mostrar)
    constexpr std::uint32_t kObjectTable = 144u, kHideMethod = 76u, kReleaseMethod = 88u;      // de los objetos del grupo secundario y del efecto que la acompania
    constexpr std::uint32_t kY = matriz_de_nodo::traslacion_y;
    // En la pila; f20 va al principio.
    constexpr std::uint32_t kView = 384u, kSeen = 448u, kSoundPlace = 464u, kLandPlace = 480u;                                      // el ruido
    constexpr std::uint32_t kPush = 752u, kPushCopy = 768u, kStep = 784u, kStepCopy = 800u, kKeptPlace = 816u, kMatrix = 832u;       // la caida
    constexpr std::uint32_t kPlace = kMatrix + matriz_de_nodo::traslacion;
    struct Turn { std::uint32_t rotate, angle, matrix, copy, turned, result, back_identity, back_rotate, back_copy, back_multiply, back_result; };
    constexpr Turn kTurnX{fn::mat4_pre_rotate_b_0019EE40, 908u, 192u, 624u, 320u, 688u, 0x00283C14u, 0x00283C20u, 0x00283C2Cu, 0x00283C3Cu, 0x00283C44u};
    constexpr Turn kTurnZ{fn::mat4_pre_rotate_c_00137BF0, 904u, 128u, 496u, 256u, 560u, 0x00283CA8u, 0x00283CB4u, 0x00283CC0u, 0x00283CD0u, 0x00283CD8u};

    Guest g{&c, depth};
    const std::uint64_t self = c.r[a0].d[0];
    const Float dt = float_argument(c);
    const std::uint32_t frame = kFrame.open(c), record = u32(self), matrix = frame + kMatrix, place = frame + kPlace;
    st32(frame, c.f[20]);
    const std::uint32_t stage = ld32(record + efecto_piezas_rotas::escenario);
    const std::uint32_t piece = ld32(ld32(stage + cargador_escenario::objetos_grupo_1) + 4u * ld16(record + efecto_piezas_rotas::id_grupo));
    c.r[s4].d[0] = self;
    c.r[s3].d[0] = word(piece);
    c.f[20] = dt.bits;

    const auto call_here = [&](std::uint32_t target, std::uint32_t back, auto... values) { return call_game(c, depth, target, back, values...); };
    const auto component = [&](std::uint32_t vector, std::uint32_t axis) { return g.read_float(vector + 4u * axis); };
    const auto finish = [&](int cycles) {
        c.f[20] = ld32(frame);
        cost(c, cycles);
        return kFrame.close(c);
    };
    // La pieza y, si tiene, el objeto del grupo secundario: la version entera, que se esconde al romperla.
    bool has_whole = false;
    const auto show = [&](bool hide_piece, std::uint32_t back_piece, bool hide_whole, std::uint32_t back_whole) {
        cost(c, 5);
        if (!call_here(ld32(ld32(piece + kPieceTable) + kHidePieceMethod), back_piece, piece, hide_piece ? 1 : 0)) return false;
        const std::uint32_t group = ld16(record + efecto_piezas_rotas::id_grupo_secundario);
        leave_in_v1(c, kNoGroup);
        cost(c, 4);
        has_whole = group != kNoGroup;
        if (!has_whole) return true;
        const std::uint32_t whole = ld32(ld32(ld32(record + efecto_piezas_rotas::escenario) + cargador_escenario::objetos_grupo_matrices) + 4u * group);
        cost(c, 9);
        return call_here(ld32(ld32(whole + kObjectTable) + kHideMethod), back_whole, whole, hide_whole ? 1 : 0);
    };
    // Gira la matriz sobre un eje.
    const auto turn = [&](const Turn &t) {
        if (!call_here(fn::mat4_set_identity_cached_00137DB0, t.back_identity, frame + t.matrix)) return false;
        cost(c, 3);
        if (!call_here(t.rotate, t.back_rotate, frame + t.matrix, frame + t.angle)) return false;
        cost(c, 3);
        if (!call_here(fn::mat4_copy_00137CA0, t.back_copy, frame + t.copy, c.r[v0].d[0])) return false;
        cost(c, 4);
        if (!call_here(fn::mat4_multiply_00322740, t.back_multiply, frame + t.turned, matrix, frame + t.copy)) return false;
        cost(c, 2);
        if (!call_here(fn::mat4_set_identity_00322CE0, t.back_result, frame + t.result)) return false;
        copy_matrix(g, frame + t.turned, frame + t.result, {a2, a1, v1, v0});
        copy_matrix(g, frame + t.result, matrix, {a2, a1, v1, v0});
        return true;
    };

    cost(c, 19);
    if (!call_here(fn::mat4_set_identity_00322CE0, 0x0028394Cu, matrix)) return true;
    copy_matrix(g, piece + kPieceMatrix, matrix, {a0, a0, a0, a0});
    const std::uint32_t state = ld16(record + efecto_piezas_rotas::estado);
    leave_in_v1(c, kWhole);
    cost(c, 13);
    if (state == kGone) {
        if (!show(true, 0x00283E58u, true, 0x00283E8Cu)) return true;
        return finish(10);
    }
    cost(c, 3);
    if (state == kFalling) {
        if (!show(false, 0x00283AD4u, true, 0x00283B08u)) return true;
        // Donde queda, y la velocidad del cuadro que viene.
        cost(c, 4);
        if (!call_here(fn::vec4_scale_00323B10, 0x00283B18u, frame + kStep, record + efecto_piezas_rotas::velocidad, dt)) return true;
        g.copy128(frame + kStep, frame + kStepCopy, v0);
        for (const std::uint32_t axis : {0u, 1u, 2u}) g.write_float(place + 4u * axis, g.add(component(place, axis), component(frame + kStepCopy, axis)));
        c.r[s2].d[0] = word(place);
        cost(c, 24);
        if (!call_here(fn::vec4_scale_00323B10, 0x00283B78u, frame + kPush, record + efecto_piezas_rotas::aceleracion, dt)) return true;
        g.copy128(frame + kPush, frame + kPushCopy, v0);
        for (const std::uint32_t axis : {0u, 1u, 2u}) {
            const std::uint32_t speed = record + efecto_piezas_rotas::velocidad;
            g.write_float(speed + 4u * axis, g.add(component(speed, axis), component(frame + kPushCopy, axis)));
        }
        for (const std::uint32_t push : {efecto_piezas_rotas::aceleracion, efecto_piezas_rotas::aceleracion_z}) g.write_float(record + push, g.mul(g.read_float(record + push), kDrag));
        cost(c, 31);
        if (!call_here(fn::broken_piece_emit_periodic_random_effect_00283680, 0x00283BF4u, self, dt)) return true;

        // Girarla no la tiene que mover: el lugar se guarda y se repone.
        c.r[s1].d[0] = word(place);
        g.copy128(place, frame + kKeptPlace, v0);
        g.write_float(frame + kTurnX.angle, g.mul(dt, g.read_float(record + efecto_piezas_rotas::giro_x)));
        cost(c, 8);
        if (!turn(kTurnX)) return true;
        c.r[s0].d[0] = word(matrix + matriz_de_nodo::eje_y);
        c.r[s5].d[0] = word(matrix + matriz_de_nodo::eje_z);
        g.write_float(frame + kTurnZ.angle, g.mul(dt, g.read_float(record + efecto_piezas_rotas::giro_z)));
        cost(c, 25);
        if (!turn(kTurnZ)) return true;
        g.copy128(frame + kKeptPlace, place, v0);
        copy_matrix(g, matrix, piece + kPieceMatrix, {v0, v0, v0, v0});
        cost(c, 27);
        if (!call_here(fn::node_tree_mark_dirty_bit_recursive_003189D0, 0x00283D44u, piece + kPieceMatrix)) return true;

        const bool above_floor = less_or_equal(c, g.read_float(matrix + kY), kFloor);
        leave_in_v1(c, kFloor.bits);
        leave_in_f0(c, kFloor);
        cost(c, 7);
        if (above_floor) return finish(10);

        // Llego: se termina, si nadie la termino antes.
        const std::uint32_t now = ld16(record + efecto_piezas_rotas::estado);
        cost(c, now == kFalling ? 4 : now == kLoose ? 7 : 9);
        if (now == kFalling || now == kLoose) {
            st16(record + efecto_piezas_rotas::estado, kGone);
            const std::uint32_t effect = ld32(record + efecto_piezas_rotas::efecto_de_caida);
            cost(c, 5);
            if (effect != 0u) {
                cost(c, 5);
                if (!call_here(ld32(ld32(effect + kObjectTable) + kReleaseMethod), 0x00283DACu, effect, 1, 0)) return true;
                st32(record + efecto_piezas_rotas::efecto_de_caida, 0u);
                cost(c, 1);
            }
            cost(c, 1);
        }
        // El ruido, desde donde la ve la camara.
        const std::uint32_t camera = ld32(current_combat(c) + combate::camara), sounds = ld32(current_combat(c) + combate::banco_sonidos);
        g.copy128(place, frame + kLandPlace, v0);
        c.r[s0].d[0] = word(camera);
        c.r[s1].d[0] = word(sounds);
        cost(c, 11);
        if (!call_here(fn::mat4_set_identity_00322CE0, 0x00283DE0u, frame + kView)) return true;
        copy_matrix(g, camera + camara::vista, frame + kView, {v0, v0, v0, v0});
        cost(c, 12);
        if (!call_here(fn::vec4_transform_mat4_003239D0, 0x00283E10u, frame + kSeen, frame + kLandPlace, frame + kView)) return true;
        g.copy128(frame + kSeen, frame + kSoundPlace, v0);
        cost(c, 11);
        if (!call_here(fn::sound_bank_play_at_0021F580, 0x00283E3Cu, sounds, kLandSound, frame + kSoundPlace)) return true;
        cost(c, 2);
        return finish(10);
    }
    cost(c, 3);
    if (state == kLoose) {
        if (!show(false, 0x00283A10u, true, 0x00283A44u)) return true;
        g.write_float(matrix + kY, g.mul_add(g.read_float(matrix + kY), kSink, dt));
        copy_matrix(g, matrix, piece + kPieceMatrix, {v0, v0, v0, v0});
        cost(c, 18);
        if (!call_here(fn::node_tree_mark_dirty_bit_recursive_003189D0, 0x00283A8Cu, piece + kPieceMatrix)) return true;
        cost(c, 3);
        if (!call_here(fn::broken_piece_emit_periodic_random_effect_00283680, 0x00283A98u, self, dt)) return true;
        const Float left = g.sub(g.read_float(record + efecto_piezas_rotas::tiempo_restante), dt);
        const bool falls = less(c, left, kZero);
        leave_in_f0(c, kZero);
        g.write_float(record + efecto_piezas_rotas::tiempo_restante, left);
        cost(c, 7);
        if (falls) {
            leave_in_v1(c, kFalling);
            st16(record + efecto_piezas_rotas::estado, kFalling);
            cost(c, 3);
        }
        return finish(10);
    }
    cost(c, 3);
    if (state != kWhole) return finish(11);
    if (!show(false, 0x002839C0u, false, 0x002839F4u)) return true;
    return finish(has_whole ? 12 : 10);
}

// ---- Romper una pieza del escenario ----

struct StagePieceBreak {
    static constexpr OriginalFrame kFrame{1056u, 0u, 8u};
    static constexpr std::uint32_t kWhole = 1u, kLoose = 2u, kGone = 4u;     // efecto_piezas_rotas::estado
    static constexpr std::uint32_t kBreaks = 2u, kDisappears = 4u;           // de kFlags: al romperse se cae, o desaparece en el acto. Con cualquiera de las dos la pieza se puede romper
    static constexpr std::uint32_t kFlags = 2u, kNext = 12u, kNoGroup = 0xFFFFu;
    static constexpr std::uint32_t kSpinXExtra = 164u, kSpinZExtra = 172u;   // al lado de cada giro; la caida (283900) no los lee
    static constexpr std::uint32_t kHitPlace = 176u;                         // donde pego quien la rompio
    static constexpr std::uint32_t kPieceMatrix = 288u;                      // de la pieza: donde esta
    static constexpr std::uint32_t kObjectTable = 144u, kHideMethod = 76u, kReleaseMethod = 88u;  // del objeto del grupo secundario y del efecto que la acompania
    static constexpr std::uint32_t kEffectsTable = 56u, kSpawnMethod = 128u, kEffectOwner = 120u, kFallEffect = 25u;  // crear un efecto: (gestor, cual, donde, combate + 120, 0)
    static constexpr std::uint32_t kY = 4u, kZ = 8u, kW = 12u;

    static constexpr Float kPush{0x3BC49BA6u};                               // 0,006: el empujon, alejandose del golpe
    static constexpr Float kGravityLeast{0x3BC49BA6u}, kGravitySpread{0x3B449BA4u};    // la caida: de 0,006 a 0,009
    static constexpr Float kSideLeast{0xBA83126Fu}, kSideSpread{0x3B03126Fu};          // de costado: 0,001 para cada lado
    static constexpr Float kTiltLeast{0xBDCCCCCDu}, kTiltSpread{0x3E4CCCCDu};          // la inclinacion al soltarse: 0,1 radianes para cada lado
    static constexpr Float kSpinLeast{0xBC23D70Au}, kSpinSpread{0x3CA3D70Au};          // el giro al caer: 0,01 radianes por cuadro para cada lado
    static constexpr Float kReach{f32(100.0f)}, kPerUnit{0x3F666666u};                 // cuanto tarda en caer: 0,9 por cada unidad que le falta para 100 a la altura entre el golpe y la pieza
    static constexpr Float kShake{0x3D23D70Au};                                        // 0,04: lo recibe el combate

    // En la pila.
    static constexpr std::uint32_t kNowhere = 400u, kLookPlace = 416u, kStill = 432u, kScaled = 720u, kForward = 752u, kTurnedForward = 768u, kUp = 784u, kOrigin = 800u, kNoPush = 816u;
    static constexpr std::uint32_t kNewMatrix = 832u, kNewPlace = kNewMatrix + matriz_de_nodo::traslacion, kAway = 896u, kLook = 912u, kHit = 960u, kOldMatrix = 976u;
    static constexpr std::uint32_t kPlace = kOldMatrix + matriz_de_nodo::traslacion;
    // Una de las dos inclinaciones: con que se hace, lo que usa de la pila y sus retornos.
    struct Tilt {
        std::uint32_t rotate, angle, matrix, copy, turned, result, back_random, back_identity, back_rotate, back_copy, back_multiply, back_result;
    };
    static constexpr Tilt kTiltX{fn::mat4_pre_rotate_b_0019EE40, 1052u, 208u, 592u, 336u, 656u, 0x00284364u, 0x002843D4u, 0x002843E0u, 0x002843ECu, 0x002843FCu, 0x00284404u};
    static constexpr Tilt kTiltZ{fn::mat4_pre_rotate_c_00137BF0, 1048u, 144u, 464u, 272u, 528u, 0x0028445Cu, 0x002844CCu, 0x002844D8u, 0x002844E4u, 0x002844F4u, 0x002844FCu};

    Guest g;
    std::uint32_t frame;
    Cpu &c = *g.c;
    // Lo que sobrevive a las llamadas (y donde lo busca la traduccion).
    std::uint64_t &self = c.r[s4].d[0], &hit = c.r[s3].d[0], &piece = c.r[s2].d[0], &disappears = c.r[s1].d[0];
    std::uint64_t &near = c.r[s0].d[0], &row_z = c.r[s5].d[0], &row_place = c.r[s6].d[0], &old_place = c.r[s7].d[0];  // direcciones de la pila

    std::uint32_t at(std::uint32_t field) const { return u32(self) + field; }
    Float real(std::uint32_t address) const { return g.read_float(address); }
    // false = la llamada no volvio: hay que salir sin tocar nada (tambien en las que siguen).
    template <class... A> bool ask(int cycles, std::uint32_t target, std::uint32_t back, A... values) {
        cost(c, cycles);
        return call_game(c, g.depth, target, back, values...);
    }
    static void store_vector(std::uint32_t vector, Float x, Float y, Float z) {
        st32(vector, x.bits);
        st32(vector + kY, y.bits);
        st32(vector + kZ, z.bits);
        st32(vector + kW, kOne.bits);
    }
    // Un numero al azar de `least` a `least + spread`.
    bool draw(int cycles, std::uint32_t back, Float least, Float spread, Float &value) {
        if (!ask(cycles, fn::random_next_mt19937_001AF5B0, back)) return false;
        cost(c, 2);
        value = g.mul_add(least, spread, random_unit(g, c.r[v0].d[0]));
        return true;
    }

    // Lo que habia que mover de la pieza vieja, quieto; y cuanto va a tardar en caer. Lee la pieza antes de escribir en el registro, como el original.
    bool make_loose() {
        st16(at(efecto_piezas_rotas::estado), kLoose);
        store_vector(frame + kStill, kZero, kZero, kZero);
        g.copy128(frame + kStill, at(efecto_piezas_rotas::velocidad), v0);
        const std::uint32_t pieces = ld32(ld32(at(efecto_piezas_rotas::escenario)) + cargador_escenario::objetos_grupo_1);
        piece = word(ld32(pieces + 4u * ld16(at(efecto_piezas_rotas::id_grupo))));
        if (!ask(17, fn::mat4_set_identity_00322CE0, 0x0028409Cu, frame + kOldMatrix)) return false;
        store_vector(frame + kNoPush, kZero, kZero, kZero);
        copy_matrix(g, u32(piece) + kPieceMatrix, frame + kOldMatrix, {v1, v1, v1, v1});
        g.copy128(frame + kNoPush, at(efecto_piezas_rotas::aceleracion), v0);
        Float gravity;
        if (!draw(17, 0x002840E0u, kGravityLeast, kGravitySpread, gravity)) return false;
        g.write_float(at(efecto_piezas_rotas::aceleracion) + kY, gravity);
        return true;
    }
    // Hacia donde sale: se aleja del golpe, con la altura fija que dice el disco y un poco al azar de costado. Queda en kAway.
    bool choose_push() {
        if (!ask(16, fn::mat4_set_identity_00322CE0, 0x00284150u, frame + kLook)) return false;
        old_place = word(frame + kPlace);
        near = word(frame + kHit);
        g.copy128(u32(hit), frame + kHit, v1);
        store_vector(frame + kUp, kZero, negated(kOne), kZero);
        g.copy128(frame + kPlace, frame + kOrigin, v0);
        g.copy128(frame + kHit, frame + kLookPlace, v0);
        if (!ask(27, fn::math_matrix_build_look_direction_basis_00145610, 0x002841BCu, frame + kLook, frame + kLookPlace, frame + kOrigin, frame + kUp)) return false;
        store_vector(frame + kNowhere, kZero, kZero, kZero);
        store_vector(frame + kForward, kZero, kZero, kOne);
        g.copy128(frame + kNowhere, frame + kHit, v0);
        if (!ask(15, fn::vec4_transform_mat4_003239D0, 0x002841F8u, frame + kTurnedForward, frame + kForward, frame + kLook)) return false;
        near = word(frame + kAway + kZ);
        g.copy128(frame + kTurnedForward, frame + kAway, v0);
        g.write_float(frame + kAway + kY, real(reg(c, gp) - gp_::pieza_rota_empujon_altura));
        if (!ask(12, fn::vec3_normalize_00323F00, 0x00284228u, frame + kAway)) return false;
        if (!ask(6, fn::vec4_scale_00323B10, 0x00284240u, frame + kScaled, frame + kAway, kPush)) return false;
        g.copy128(frame + kScaled, frame + kAway, v0);
        Float aside;
        if (!draw(3, 0x0028424Cu, kSideLeast, kSideSpread, aside)) return false;
        g.write_float(frame + kAway, g.add(real(frame + kAway), aside));
        if (!draw(17, 0x002842C0u, kSideLeast, kSideSpread, aside)) return false;
        g.write_float(frame + kAway + kZ, g.add(real(frame + kAway + kZ), aside));
        return true;
    }
    // Inclina kNewMatrix sobre un eje, al azar.
    bool tilt(int cycles, const Tilt &t) {
        Float angle;
        if (!draw(cycles, t.back_random, kTiltLeast, kTiltSpread, angle)) return false;
        g.write_float(frame + t.angle, angle);
        if (!ask(16, fn::mat4_set_identity_cached_00137DB0, t.back_identity, frame + t.matrix)) return false;
        if (!ask(3, t.rotate, t.back_rotate, frame + t.matrix, frame + t.angle)) return false;
        if (!ask(3, fn::mat4_copy_00137CA0, t.back_copy, frame + t.copy, c.r[v0].d[0])) return false;
        if (!ask(4, fn::mat4_multiply_00322740, t.back_multiply, frame + t.turned, frame + kNewMatrix, frame + t.copy)) return false;
        if (!ask(2, fn::mat4_set_identity_00322CE0, t.back_result, frame + t.result)) return false;
        copy_matrix(g, frame + t.turned, frame + t.result, {a1, a0, v1, v0});
        copy_matrix(g, frame + t.result, frame + kNewMatrix, {a1, a0, v1, v0});
        return true;
    }
    // La pieza queda un poco torcida, en el mismo lugar.
    bool tilt_piece() {
        if (!ask(18, fn::mat4_set_identity_00322CE0, 0x00284338u, frame + kNewMatrix)) return false;
        copy_matrix(g, frame + kOldMatrix, frame + kNewMatrix, {a1, a0, v1, v0});
        if (!tilt(11, kTiltX)) return false;
        near = word(frame + kNewMatrix + matriz_de_nodo::eje_y);
        row_z = word(frame + kNewMatrix + matriz_de_nodo::eje_z);
        row_place = word(frame + kNewPlace);
        if (!tilt(22, kTiltZ)) return false;
        g.copy128(frame + kPlace, frame + kNewPlace, v0);
        copy_matrix(g, frame + kNewMatrix, u32(piece) + kPieceMatrix, {a3, v0, v0, v0});
        return ask(29, fn::node_tree_mark_dirty_bit_recursive_003189D0, 0x00284570u, u32(piece) + kPieceMatrix);
    }
    // Como va a girar y cuando se va a caer; y el efecto que la acompania.
    bool set_fall() {
        Float spin;
        if (!draw(2, 0x00284578u, kSpinLeast, kSpinSpread, spin)) return false;
        g.write_float(at(efecto_piezas_rotas::giro_x), spin);
        g.write_float(at(kSpinXExtra), real(reg(c, gp) - gp_::pieza_rota_junto_a_giro_x));
        if (!draw(17, 0x002845ECu, kSpinLeast, kSpinSpread, spin)) return false;
        g.write_float(at(efecto_piezas_rotas::giro_z), spin);
        g.write_float(at(kSpinZExtra), real(reg(c, gp) - gp_::pieza_rota_junto_a_giro_z));
        if (!ask(20, fn::object_reset_child_and_notify_0027B9C0, 0x0028466Cu, current_combat(c), kShake)) return false;

        ld128(align16(u32(hit)), c.r[v0]);  // se leen antes de escribir en el registro
        const Float hit_height = real(u32(hit) + kY);
        for (const std::uint32_t axis : {0u, kY, kZ}) {
            const std::uint32_t push = at(efecto_piezas_rotas::aceleracion) + axis;
            g.write_float(push, g.add(real(push), real(frame + kAway + axis)));
        }
        st128(align16(at(kHitPlace)), c.r[v0]);
        if (!ask(18, fn::libm_fabsf_0011CF48, 0x002846B4u, g.sub(hit_height, real(frame + kPlace + kY)))) return false;
        if (!ask(4, fn::libm_fabsf_0011CF48, 0x002846C4u, g.sub(kReach, Float{c.f[0]}))) return false;
        g.write_float(at(efecto_piezas_rotas::tiempo_restante), g.mul(kPerUnit, Float{c.f[0]}));

        const std::uint32_t old_effect = ld32(at(efecto_piezas_rotas::efecto_de_caida));
        cost(c, 9);
        if (old_effect != 0u && !ask(5, ld32(ld32(old_effect + kObjectTable) + kReleaseMethod), 0x002846FCu, old_effect, 1, 0)) return false;
        const std::uint32_t combat = current_combat(c), owner = ld32(combat + kEffectOwner), effects = ld32(combat + combate::gestor_efectos);
        cost(c, 3);
        if (piece != 0u) {
            piece = word(u32(piece) + kPieceMatrix);
            cost(c, 1);
        }
        if (!ask(7, ld32(ld32(effects + kEffectsTable) + kSpawnMethod), 0x00284728u, effects, kFallEffect, piece, owner, 0)) return false;
        st32(at(efecto_piezas_rotas::efecto_de_caida), reg(c, v0));
        cost(c, 2);
        return !cut_point(c, 0x00283FF8u);
    }
    bool break_piece() { return make_loose() && choose_push() && tilt_piece() && set_fall(); }

    // Avisa a la casilla del escenario que la pieza ya no esta, y esconde la version entera.
    bool hide_whole() {
        cost(c, 2);
        if (!ask(2, fn::stage_grid_set_flags_on_matching_id_002AEB50, 0x00284008u, ld32(at(efecto_piezas_rotas::escenario)), ld16(at(efecto_piezas_rotas::id_grupo)), 1)) return false;
        const std::uint32_t group = ld16(at(efecto_piezas_rotas::id_grupo_secundario));
        leave_in_v1(c, kNoGroup);
        cost(c, 4);
        if (group == kNoGroup) return true;
        const std::uint32_t whole = ld32(ld32(ld32(at(efecto_piezas_rotas::escenario)) + cargador_escenario::objetos_grupo_matrices) + 4u * group);
        return ask(9, ld32(ld32(whole + kObjectTable) + kHideMethod), 0x0028403Cu, whole, 1);
    }
};

// stage_break_matching_pieces_random_motion_00283FA0(a0 = efecto_piezas_rotas, a1 = donde pego): rompe una pieza del escenario y las que estan enganchadas a ella (kNext). La pieza queda
// floja y torcida, con el empujon, el giro y el tiempo hasta caer sorteados aca; quien la mueve despues es broken_stage_piece_update_fall_and_land_00283900.
// Sortea siete numeros, siempre en el mismo orden: la caida, el empujon en x y en z, las dos inclinaciones y los dos giros.
// MOD-HOOK: con que fuerza sale: kPush. Cuanto tarda en caer: kReach y kPerUnit (mas cerca en altura del golpe, mas tarda). Cuanto se tuerce y gira: kTiltSpread y kSpinSpread.
// MOD-HOOK: que efecto la acompania: kFallEffect. Para que no se rompa nada, volver al entrar.
bool stage_break_matching_pieces_random_motion_00283FA0(Cpu &c, std::uint32_t depth) {
    using Break = StagePieceBreak;
    const std::uint64_t self = c.r[a0].d[0], hit = c.r[a1].d[0];
    Break it{{&c, depth}, Break::kFrame.open(c)};
    it.self = self;
    it.hit = hit;
    const std::uint32_t flags = ld16(it.at(Break::kFlags));
    it.disappears = (flags & Break::kDisappears) != 0u ? 1u : 0u;
    leave_in_v1(c, flags & Break::kDisappears);
    cost(c, 18);
    if ((flags & (Break::kBreaks | Break::kDisappears)) != 0u) {
        cost(c, 4);
        if (ld16(it.at(efecto_piezas_rotas::estado)) == Break::kWhole && !it.break_piece()) return true;
        if (!it.hide_whole()) return true;
    }
    cost(c, 2);
    if (it.disappears != 0u) {
        leave_in_v1(c, Break::kGone);
        st16(it.at(efecto_piezas_rotas::estado), Break::kGone);
        cost(c, 3);
        if (cut_point(c, 0x00284044u)) return true;
    }
    const std::uint32_t next = ld32(it.at(Break::kNext));
    cost(c, 3);
    if (next != 0u) {
        if (!it.ask(2, fn::stage_break_matching_pieces_random_motion_00283FA0, 0x00284744u, next, it.hit)) return true;
        cost(c, 2);
        if (cut_point(c, 0x00284050u)) return true;
    }
    cost(c, 12);
    return Break::kFrame.close(c);
}

// stage_get_fighter_start_position_002AFA30(a0 = donde escribir el punto, a1 = escenario, a2 = equipo): donde empieza la pelea cada equipo. En los escenarios de pelea comun, los dos a la misma distancia del
// centro, uno enfrente del otro, sobre una linea girada segun el escenario; en los de la carrera, un punto para cada uno.
// MOD-HOOK: a que distancia empiezan: dato::distancia_inicial_equipos (40, de uno al otro). El centro y el giro de cada escenario: dato::vectores_por_escenario (28 bytes por fila).
bool stage_get_fighter_start_position_002AFA30(Cpu &c, std::uint32_t depth) {
    constexpr OriginalFrame kFrame{320u, 0u, 4u};
    constexpr std::uint32_t kTurn = 80u, kTurnCopy = 144u, kTurned = 208u, kOffset = 288u, kPoint = 304u;  // en la pila: dos matrices y tres vectores
    constexpr std::uint32_t kRaceSecond = 256u, kRaceFirst = 272u, kCenter = 240u;                          // y el punto como sale de la tabla, en un lugar distinto cada vez
    constexpr std::uint32_t kRowBytes = 28u, kFirstPoint = 0u, kSecondPoint = 6u, kAngle = 24u;             // de la fila: puntos de tres std::int16_t y un angulo decimal
    constexpr Float kHalf{f32(0.5f)}, kMinusOne{f32(-1.0f)};
    Guest g{&c, depth};
    const std::uint32_t stage = u16(c.r[a1].d[0]), team = u16(c.r[a2].d[0]), row = dato::vectores_por_escenario + kRowBytes * stage, frame = kFrame.open(c);
    std::uint64_t &out = c.r[s3].d[0];  // donde lo busca la traduccion
    out = c.r[a0].d[0];
    li(c, s2, frame + kPoint + 4u);  // tambien para la traduccion
    li(c, s1, frame + kPoint + 8u);
    const auto read_point = [&](std::uint32_t from, std::uint32_t scratch) {
        for (std::uint32_t i = 0u; i < 3u; ++i) st32(scratch + 4u * i, Guest::from_int(u32(i32(i16(ld16(from + 2u * i))))).bits);
        st32(scratch + 12u, kOne.bits);
        g.copy128(scratch, frame + kPoint, v1);
        leave_in_f0(c, Float{ld32(scratch + 8u)});
    };
    cost(c, 18);
    if (ld8(dato::es_pelea_comun_por_escenario + stage) == 0u) {
        read_point(row + (team == 0u ? kFirstPoint : kSecondPoint), frame + (team == 0u ? kRaceFirst : kRaceSecond));
        cost(c, team == 0u ? 33 : 32);
    } else {
        read_point(row, frame + kCenter);
        li(c, s0, row);
        cost(c, team == 0u ? 32 : 30);
        const Float half = g.mul(g.mul(kHalf, Float{ld32(dato::distancia_inicial_equipos)}), team == 0u ? kMinusOne : kOne);
        store_origin(frame + kOffset);
        st32(frame + kOffset + 8u, half.bits);
        cost(c, 13);
        if (!call_game(c, depth, fn::mat4_set_identity_cached_00137DB0, 0x002AFC44u, frame + kTurn)) return true;
        cost(c, 3);
        if (!call_game(c, depth, fn::mat4_pre_rotate_a_00137D00, 0x002AFC50u, frame + kTurn, row + kAngle)) return true;
        cost(c, 3);
        if (!call_game(c, depth, fn::mat4_copy_00137CA0, 0x002AFC5Cu, frame + kTurnCopy, c.r[v0].d[0])) return true;
        cost(c, 4);
        if (!call_game(c, depth, fn::vec4_transform_mat4_003239D0, 0x002AFC6Cu, frame + kTurned, frame + kOffset, frame + kTurnCopy)) return true;
        g.copy128(frame + kTurned, frame + kOffset, v1);
        Float sum[3];
        for (std::uint32_t i = 0u; i < 3u; ++i) sum[i] = g.add(Float{ld32(frame + kPoint + 4u * i)}, Float{ld32(frame + kOffset + 4u * i)});
        for (std::uint32_t i = 0u; i < 3u; ++i) st32(frame + kPoint + 4u * i, sum[i].bits);
        leave_in_f0(c, sum[2]);
        cost(c, 15);
        if (cut_point(c, 0x002AFB70u)) return true;
    }
    store_origin(u32(out));  // solo se ve si el lugar no esta alineado a 16 bytes
    g.copy128(frame + kPoint, out, v1);
    cost(c, 15);
    return kFrame.close(c);
}

// ---- El registro de una pieza rompible: su polvo, donde esta y volver a armarla (lote 9 de la auditoria) ----

// Es el registro de efecto_piezas_rotas: la pieza sale del grupo 1 del escenario, por numero. pieza_escenario_inicial y escenario_rotura_piezas son otros nombres del mismo registro.
struct StagePieceRecord {
    static constexpr std::uint32_t kPieceMatrix = 288u;                                      // de la pieza: donde esta
    static constexpr std::uint32_t kObjectTable = 144u, kPlaceMethod = 100u, kHideMethod = 76u;  // de un efecto o de un objeto del grupo secundario: (efecto, matriz) y (objeto, 1 esconder o 0 mostrar)
    static constexpr std::uint32_t kDustPlace = 96u, kDustClock = 116u;                      // Vec4 y float (cuadros desde la ultima nube)
    static constexpr std::uint32_t kWhole = 1u, kNoGroup = 0xFFFFu;                          // efecto_piezas_rotas::estado y ::id_grupo_secundario

    static std::uint32_t matrix(std::uint32_t record) {
        const std::uint32_t pieces = ld32(ld32(record + efecto_piezas_rotas::escenario) + cargador_escenario::objetos_grupo_1);
        return ld32(pieces + 4u * ld16(record + efecto_piezas_rotas::id_grupo)) + kPieceMatrix;
    }
};

// broken_piece_emit_periodic_random_effect_00283680(a0 = efecto_piezas_rotas, f12 = paso de tiempo): cada 60 cuadros suelta el efecto 14 en el lugar de la pieza, con la matriz de la pieza y
// corrido al azar: hasta 20 para cada costado y hasta 5 hacia arriba.
// MOD-HOOK: cada cuanto sale la nube: kEvery (kPeriod es lo que se le descuenta al reloj). Cuanto se corre: kSide, kSideSpread y kRise. Que efecto es: kDust.
bool broken_piece_emit_periodic_random_effect_00283680(Cpu &c, std::uint32_t depth) {
    constexpr OriginalFrame kFrame{144u, 0u, 4u};
    constexpr Float kEvery{f32(60.0f)}, kPeriod{f32(61.0f)}, kSide{f32(-20.0f)}, kSideSpread{f32(40.0f)}, kRise{f32(-5.0f)};  // la altura crece hacia abajo
    constexpr std::uint32_t kDust = 14u, kSpawnMethod = 128u, kOwner = 120u;  // crear un efecto: (gestor, cual, 0, dueno, 0); kOwner, del combate
    constexpr std::uint32_t kMatrix = 80u, kPlace = kMatrix + matriz_de_nodo::traslacion;  // en la pila
    constexpr std::uint32_t kY = 4u, kZ = 8u;

    Guest g{&c, depth};
    std::uint64_t &place = c.r[s0].d[0], &from = c.r[s1].d[0], &dust = c.r[s2].d[0], &self = c.r[s3].d[0];  // donde los busca la traduccion
    const std::uint64_t record = c.r[a0].d[0];
    const Float dt = float_argument(c);
    const std::uint32_t frame = kFrame.open(c);
    self = record;
    const auto ask = [&](int cycles, std::uint32_t target, std::uint32_t back, auto... values) {
        cost(c, cycles);
        return call_game(c, depth, target, back, values...);
    };
    const auto finish = [&](int cycles) {
        cost(c, cycles);
        return kFrame.close(c);
    };

    // El reloj. Al pasarse se le descuenta el periodo las veces que haga falta, pero la nube es una sola.
    const std::uint32_t clock = u32(self) + StagePieceRecord::kDustClock;
    leave_in_v1(c, word(kEvery.bits));
    Float now = g.add(g.read_float(clock), dt);
    const bool early = less_or_equal(c, now, kEvery);
    g.write_float(clock, now);
    leave_in_f0(c, now);
    cost(c, 16);
    if (early) return finish(10);
    cost(c, 5);
    // Lo que la traduccion busca si se corta en el medio.
    leave_in_v1(c, word(kPeriod.bits));
    c.r[a1].d[0] = word(clock);
    c.r[a2].d[0] = 1u;
    c.f[1] = kPeriod.bits;
    c.f[2] = kEvery.bits;
    for (;;) {
        now = g.sub(g.read_float(clock), kPeriod);
        const bool done = less_or_equal(c, now, kEvery);
        g.write_float(clock, now);
        cost(c, 7);
        if (done) break;
        if (cut_point(c, 0x002836D4u)) return true;
    }
    cost(c, 2);

    const std::uint32_t combat = current_combat(c), effects = ld32(combat + combate::gestor_efectos);
    if (!ask(9, ld32(ld32(effects + tarea_con_modelos::tabla_virtual) + kSpawnMethod), 0x00283724u, effects, kDust, 0, ld32(combat + kOwner), 0)) return true;
    dust = c.r[v0].d[0];
    cost(c, 3);
    if (dust == 0u) return finish(7);

    from = word(StagePieceRecord::matrix(u32(self)));
    if (!ask(9, fn::mat4_set_identity_00322CE0, 0x00283754u, frame + kMatrix)) return true;
    place = word(frame + kPlace);
    copy_matrix(g, u32(from), frame + kMatrix, {v0, v0, v0, v0});
    g.copy128(u32(self) + StagePieceRecord::kDustPlace, frame + kPlace, v0);
    struct Shift {
        std::uint32_t axis, back;
        Float least, spread;
        int cycles;
    };
    int waited = 13;  // lo que cuesta llegar a cada sorteo
    for (const Shift &shift : {Shift{0u, 0x00283788u, kSide, kSideSpread, 15}, Shift{kZ, 0x002837F4u, kSide, kSideSpread, 15}, Shift{kY, 0x00283860u, kZero, kRise, 16}}) {
        if (!ask(waited, fn::random_next_mt19937_001AF5B0, shift.back)) return true;
        cost(c, 2);
        const Float moved = g.mul_add(shift.least, shift.spread, random_unit(g, c.r[v0].d[0]));
        const std::uint32_t axis = frame + kPlace + shift.axis;
        g.write_float(axis, g.add(g.read_float(axis), moved));
        waited = shift.cycles;
    }
    if (!ask(waited, ld32(ld32(u32(dust) + StagePieceRecord::kObjectTable) + StagePieceRecord::kPlaceMethod), 0x002838D0u, dust, frame + kMatrix)) return true;
    cost(c, 2);
    if (cut_point(c, 0x002836F8u)) return true;
    return finish(8);
}

// mat4_copy_from_indexed_table_00283F30(a0 = donde, a1 = efecto_piezas_rotas): la matriz de la pieza.
bool mat4_copy_from_indexed_table_00283F30(Cpu &c, std::uint32_t depth) {
    constexpr OriginalFrame kFrame{48u, 0u, 2u};
    Guest g{&c, depth};
    std::uint64_t &out = c.r[s0].d[0], &from = c.r[s1].d[0];  // donde los busca la traduccion
    const std::uint64_t result = c.r[a0].d[0];
    const std::uint32_t record = argument(c, 1);
    kFrame.open(c);
    out = result;
    from = word(StagePieceRecord::matrix(record));
    cost(c, 13);
    if (!call_game(c, depth, fn::mat4_set_identity_00322CE0, 0x00283F64u, out)) return true;
    copy_matrix(g, u32(from), u32(out), {v1, v1, v1, v1});
    cost(c, 13);
    return kFrame.close(c);
}

// object_store_vec4_table_entry_and_set_flag_00284780(a0 = pieza_escenario_inicial): vuelve a armar la pieza: la pone donde estaba al cargar el escenario, muestra la version entera
// (si tiene) y la deja sin romper.
bool object_store_vec4_table_entry_and_set_flag_00284780(Cpu &c, std::uint32_t depth) {
    constexpr OriginalFrame kFrame{32u, 0u, 1u};
    Guest g{&c, depth};
    std::uint64_t &self = c.r[s0].d[0];  // donde lo busca la traduccion
    const std::uint64_t record = c.r[a0].d[0];
    kFrame.open(c);
    self = record;
    const std::uint32_t matrix = StagePieceRecord::matrix(u32(self));
    copy_matrix(g, u32(self) + pieza_escenario_inicial::matriz_fila_0, matrix, {v0, v0, v0, v0});
    cost(c, 20);
    if (!call_game(c, depth, fn::node_tree_mark_dirty_bit_recursive_003189D0, 0x002847D0u, matrix)) return true;
    const std::uint32_t group = ld16(u32(self) + efecto_piezas_rotas::id_grupo_secundario);
    cost(c, 4);
    if (group != StagePieceRecord::kNoGroup) {
        const std::uint32_t whole = ld32(ld32(ld32(u32(self) + efecto_piezas_rotas::escenario) + cargador_escenario::objetos_grupo_matrices) + 4u * group);
        cost(c, 9);
        if (!call_game(c, depth, ld32(ld32(whole + StagePieceRecord::kObjectTable) + StagePieceRecord::kHideMethod), 0x00284810u, whole, 0)) return true;
        leave_in_v1(c, StagePieceRecord::kWhole);
        cost(c, 2);
        if (cut_point(c, 0x002847E4u)) return true;
    } else {
        leave_in_v1(c, StagePieceRecord::kWhole);
        cost(c, 1);
    }
    st16(u32(self) + efecto_piezas_rotas::estado, StagePieceRecord::kWhole);
    cost(c, 6);
    return kFrame.close(c);
}

// ---- Una pieza rompible, al cargar el escenario (ultimas limpias de la auditoria) ----

// stage_broken_piece_init_from_node_00284940(a0 = efecto_piezas_rotas, a1 = escenario, a2 = numero de pieza): anota donde esta la pieza y de donde va a salir su polvo cuando se rompa: de la superficie
// mas alta que haya en ese lugar o, si no hay ninguna, de la pieza misma.
bool stage_broken_piece_init_from_node_00284940(Cpu &c, std::uint32_t depth) {
    constexpr OriginalFrame kFrame{160u, 0u, 3u};
    constexpr std::uint32_t kPoint = 80u, kMatrix = 96u;                               // en la pila
    constexpr std::uint32_t kPieceMatrix = 288u, kPieceTable = 276u, kMarkMethod = 52u;  // de la pieza; el metodo: (pieza, kMark)
    constexpr std::uint32_t kMark = 32770u, kNoGroup = 0xFFFFu, kMarked = 4u;          // kMarked: bit de pieza_escenario_inicial::banderas
    constexpr std::uint32_t kDustPlace = 96u, kDustClock = 116u;                        // de efecto_piezas_rotas
    constexpr std::uint32_t kRecordBytes = 112u, kRecordFlags = 98u;                    // de cargador_escenario::registros_grupo_1
    constexpr std::uint32_t kOwnMatrix = pieza_escenario_inicial::matriz_fila_0, kOwnPlace = kOwnMatrix + matriz_de_nodo::traslacion;
    std::uint64_t &place = c.r[s0].d[0], &from = c.r[s1].d[0], &self = c.r[s2].d[0];  // donde los busca la traduccion
    Guest g{&c, depth};
    const std::uint64_t record_argument = c.r[a0].d[0];
    const std::uint32_t frame = kFrame.open(c), record = u32(record_argument), matrix = frame + kMatrix;
    const auto stage = [&] { return ld32(record + efecto_piezas_rotas::escenario); };
    const auto number = [&] { return ld16(record + efecto_piezas_rotas::id_grupo); };
    const auto piece = [&] { return ld32(ld32(stage() + cargador_escenario::objetos_grupo_1) + 4u * number()); };

    self = record_argument;
    st32(record + efecto_piezas_rotas::escenario, argument(c, 1));
    st16(record + efecto_piezas_rotas::id_grupo, u16(argument(c, 2)));
    from = word(piece() + kPieceMatrix);
    cost(c, 16);
    if (!call_game(c, depth, fn::mat4_set_identity_00322CE0, 0x00284980u, matrix)) return true;
    copy_matrix(g, u32(from), matrix, {a0, a3, a3, a3});
    copy_matrix(g, matrix, record + kOwnMatrix, {a0, a0, a0, a0});
    st32(record + efecto_piezas_rotas::efecto_de_caida, 0u);
    st16(record + efecto_piezas_rotas::id_grupo_secundario, kNoGroup);
    place = word(record + kOwnPlace);
    g.copy128(place, frame + kPoint, v0);
    cost(c, 32);
    if (!call_game(c, depth, fn::stage_grid_find_highest_surface_at_point_002ADAA0, 0x00284A00u, stage(), frame + kPoint, record + kDustPlace)) return true;
    const bool found = (reg(c, v0) & 0xFFu) != 0u;
    cost(c, 3);
    if (!found) {
        g.copy128(place, record + kDustPlace, v1);
        cost(c, 3);
        if (cut_point(c, 0x00284A0Cu)) return true;
    }
    st32(record + kDustClock, 0u);
    st16(record + pieza_escenario_inicial::banderas, ld16(ld32(stage() + cargador_escenario::registros_grupo_1) + kRecordBytes * number() + kRecordFlags));
    const bool marked = (ld16(record + pieza_escenario_inicial::banderas) & kMarked) != 0u;
    leave_in_v1(c, marked ? 1u : 0u);
    cost(c, 15);
    if (marked) {
        const std::uint32_t object = piece();
        cost(c, 10);
        if (!call_game(c, depth, ld32(ld32(object + kPieceTable) + kMarkMethod), 0x00284A84u, object, kMark)) return true;
        cost(c, 2);
        if (cut_point(c, 0x00284A48u)) return true;
    }
    cost(c, 7);
    return kFrame.close(c);
}

}  // namespace clean
