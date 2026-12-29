// fighter: los efectos que un luchador deja en el escenario (chispas de los golpes, polvo y los que pide el guion de un movimiento), en C++ comun (etapa 4).
// Lo incluye overrides_clean.cpp, despues de fighter_clean.cpp.
//
// Un efecto es un objeto con su propia tabla virtual. Los de indice menor que kSharedEffects son de todos y los crea combate::gestor_efectos; los demas, los propios, el modelo del
// personaje. Quien lo crea elige donde queda: aca se arma la matriz (tres ejes y un lugar) y se la pasa al metodo kPlaceMethod.
// Sus puntos de retorno no estan en config/overrides.txt: lo que sobrevive a una llamada va en los registros y la pila del original (ver "Funciones que
// llaman a otras sin ser corrutinas" en fighter_clean.cpp).
// Comprobacion: python tools/re/etapa4_check.py 2A0FD0 2A1130 2A1320 2A1750 2A18F0

namespace clean {

struct EffectMaker {
    static constexpr std::uint32_t kEffectTable = 144u, kPlaceMethod = 100u;  // del efecto: su tabla virtual, y ponerlo en una matriz
    static constexpr std::uint32_t kSharedEffects = 48u;
    static constexpr std::uint32_t kView = 120u;  // del combate: lo recibe, sin mirarlo, quien crea los efectos del personaje
    static constexpr std::uint32_t kMatrixBytes = 64u, kPlaceOf = matriz_de_nodo::traslacion;

    Cpu &c;
    std::uint32_t depth, frame;
    // Lo que sobrevive a una llamada, donde lo busca la traduccion original: cada funcion usa otros registros.
    std::uint64_t &fighter, &made;
    Guest g{&c, depth};

    std::uint32_t field(std::uint32_t offset) const { return u32(fighter) + offset; }
    std::uint32_t node() const { return ld32(field(luchador::puntero_nodo)); }
    std::uint32_t shared_maker() const { return ld32(current_combat(c) + combate::gestor_efectos); }
    std::uint64_t answer() const { return c.r[v0].d[0]; }

    // Todo lo que devuelve bool: false = una llamada no volvio, hay que salir sin tocar nada.
    template <class... A> bool ask(int cycles, std::uint32_t target, std::uint32_t back, A... values) {
        cost(c, cycles);
        return call_game(c, depth, target, back, values...);
    }
    // Se queda con el efecto que acaba de crear. Puede no haberlo: `made` en 0.
    void take_answer() {
        made = answer();
        cost(c, 3);
    }
    // El modelo del luchador lo anota, y lo borra cuando corresponde.
    bool keep(std::uint32_t back, std::uint64_t effect) { return ask(4, fn::call_member_method52_001F9F90, back, field(luchador::modelo), made, effect); }
    bool place(int cycles, std::uint32_t back, std::uint32_t matrix) { return ask(cycles, ld32(ld32(u32(made) + kEffectTable) + kPlaceMethod), back, made, matrix); }
    // Lo que se corre un efecto, segun el comando del guion (los dos decimales, a los costados y hacia adelante, y el segundo numero, en altura).
    void write_shift(std::uint32_t command, std::uint32_t shift) {
        constexpr std::uint32_t kHeight = 6u, kAcross = 8u, kForward = 12u;
        g.write_float(shift, g.read_float(command + kAcross));
        g.write_float(shift + 4u, Guest::from_int(u32(i32(i16(ld16(command + kHeight))))));
        g.write_float(shift + 8u, g.read_float(command + kForward));
        g.write_float(shift + 12u, kOne);
    }
    // El corrimiento de `shift`, puesto en los ejes de un punto del cuerpo. Los cuatro lugares son de la pila; `at`: los puntos de retorno del original.
    struct ShiftPlaces {
        std::uint32_t turn, shift, matrix, result;
    };
    struct ShiftReturns {
        std::uint32_t identity, shifted, copied, multiplied;
    };
    bool shift_from_bone(const ShiftPlaces &in, const std::uint64_t &bone, const ShiftReturns &at) {
        return ask(3, fn::mat4_set_identity_cached_00137DB0, at.identity, frame + in.turn) &&
               ask(3, fn::set_vec4_48_return_object_00160E00, at.shifted, frame + in.turn, frame + in.shift) && ask(3, fn::mat4_copy_00137CA0, at.copied, frame + in.matrix, answer()) &&
               ask(4, fn::mat4_multiply_00322740, at.multiplied, frame + in.result, frame + in.matrix, bone);
    }
};
constexpr std::uint32_t kCommandEffect = 4u;  // del comando del guion: el numero del efecto (kEffectIndices)

// ---- En un lugar cualquiera ----

// fighter_spawn_effect_at_matrix_002A1750(a0 = luchador, a1 = matriz, a2 = indice del efecto, a3 = a quien sigue, o 0): suelta uno de los efectos de todos en ese lugar, apenas mas arriba
// (kRaise) para que no lo tape el piso. Gira como el luchador, salvo los dos del piso (kGroundAura y kGroundBurst), que giran como la matriz. Devuelve el efecto, o 0.
// MOD-HOOK: un efecto en el lugar que uno quiera: llamar a esta con una matriz (ver fighter_spawn_ground_impact_002A0FD0). a2 es el indice, no el numero de los ataques (kEffectIndices).
bool fighter_spawn_effect_at_matrix_002A1750(Cpu &c, std::uint32_t depth) {
    static constexpr OriginalFrame kFrame{160u, 0u, 4u};
    constexpr std::uint32_t kMatrix = 80u, kPoint = 144u;  // en la pila
    constexpr std::uint32_t kGroundAura = 17u, kGroundBurst = 20u;
    constexpr Float kRaise{0x3DCCCCCDu};  // 0,1 (la altura crece hacia abajo)
    std::uint64_t &effect = c.r[s1].d[0], &matrix = c.r[s2].d[0];

    const std::uint64_t fighter_argument = c.r[a0].d[0], matrix_argument = c.r[a1].d[0], effect_argument = c.r[a2].d[0], owner = c.r[a3].d[0];
    EffectMaker maker{c, depth, kFrame.open(c), c.r[s3].d[0], c.r[s0].d[0]};
    Guest &g = maker.g;
    const std::uint32_t point = maker.frame + kPoint, placed = maker.frame + kMatrix;
    maker.fighter = fighter_argument;
    matrix = matrix_argument;
    effect = effect_argument;

    g.copy128(u32(matrix) + EffectMaker::kPlaceOf, point, v1);
    g.write_float(point + 4u, g.sub(g.read_float(point + 4u), kRaise));
    if (!maker.ask(27, fn::effect_create_at_point_0028FDD0, 0x002A17BCu, maker.shared_maker(), point, effect, owner)) return true;
    maker.take_answer();
    if (maker.made != 0u) {
        const std::uint32_t index = u32(effect) & 0xFFFFu;
        if (!maker.keep(0x002A17D8u, index)) return true;
        if (!maker.ask(2, fn::mat4_set_identity_00322CE0, 0x002A17E0u, placed)) return true;
        copy_matrix(g, u32(maker.made), placed, {a0, a0, a0, a0});
        const bool like_matrix = index == kGroundBurst || index == kGroundAura;
        cost(c, index == kGroundBurst ? 12 : 15);
        copy_axes(c, like_matrix ? u32(matrix) : maker.node(), placed);
        cost(c, like_matrix ? 18 : 20);
        if (!maker.place(5, 0x002A18C8u, placed)) return true;
    }
    c.r[v0].d[0] = maker.made;
    cost(c, 8);
    return kFrame.close(c);
}

// fighter_spawn_ground_impact_002A0FD0(a0 = luchador): el que cae de un lanzamiento pega contra el suelo: la onda del piso (kImpact) y la polvareda.
// MOD-HOOK: que tan grande es la onda segun el personaje: kLarge para los de siempre (ids 0 a 28), kSmall para los que siguen. Es solo dibujo.
bool fighter_spawn_ground_impact_002A0FD0(Cpu &c, std::uint32_t depth) {
    static constexpr OriginalFrame kFrame{240u, 0u, 2u};
    constexpr std::uint32_t kMatrix = 176u, kImpact = 16u;
    // `scale`: donde el original arma la matriz que agranda, en la pila.
    struct Size {
        std::uint32_t scale;
        Float amount;
        std::uint32_t back_identity, back_again, back_multiplied;
    };
    static constexpr Size kLarge{112u, {0x3FCCCCCDu}, 0x002A1050u, 0x002A1058u, 0x002A1080u}, kSmall{48u, {0x3F333333u}, 0x002A1090u, 0x002A1098u, 0x002A10C0u};  // 1,6 y 0,7
    std::uint64_t &node = c.r[s1].d[0];

    const std::uint64_t fighter_argument = c.r[a0].d[0];
    EffectMaker maker{c, depth, kFrame.open(c), c.r[s0].d[0], c.r[v0].d[0]};
    Guest &g = maker.g;
    const std::uint32_t matrix = maker.frame + kMatrix, height = matrix + EffectMaker::kPlaceOf + 4u;
    maker.fighter = fighter_argument;
    node = word(maker.node());

    if (!maker.ask(8, fn::mat4_set_identity_00322CE0, 0x002A0FF0u, matrix)) return true;
    copy_matrix(g, u32(node), matrix, {v0, v0, v0, v0});
    cost(c, 13);
    const std::uint32_t group = character_group(c, ld16(maker.field(luchador::id_personaje)));
    c.r[v0].d[0] = group;
    if (group == 0u && cut_point(c, 0x002A103Cu)) return true;
    cost(c, 3);

    const Size &size = group == 0u ? kLarge : kSmall;
    const std::uint32_t scale = maker.frame + size.scale;
    if (!maker.ask(2, fn::mat4_set_identity_00322CE0, size.back_identity, scale) || !maker.ask(2, fn::mat4_set_identity_00322CE0, size.back_again, scale)) return true;
    g.write_float(scale, size.amount);
    g.write_float(scale + 20u, kOne);
    g.write_float(scale + 40u, size.amount);
    if (!maker.ask(10, fn::multiply_matrices_with_interrupts_off_001063A0, size.back_multiplied, matrix, matrix, scale)) return true;
    cost(c, group == 0u ? 2 : 1);

    g.write_float(height, g.add(g.read_float(height), negated(kOne)));  // un poco por encima del suelo
    if (!maker.ask(9, fn::fighter_spawn_effect_at_matrix_002A1750, 0x002A10E8u, maker.fighter, matrix, kImpact, 0)) return true;
    cost(c, 2);
    if (maker.made != 0u && !maker.place(5, 0x002A1104u, matrix)) return true;  // en su lugar exacto y ya agrandada
    if (!maker.ask(2, fn::fighter_spawn_dust_cloud_00299570, 0x002A110Cu, maker.fighter)) return true;
    cost(c, 6);
    return kFrame.close(c);
}

// ---- En un punto del cuerpo, desde el guion de un movimiento ----

// fighter_spawn_effect_at_point_002A1320(a0 = luchador, a1 = comando, a2 = punto del cuerpo): los comandos 24 a 46. El efecto sale de ese punto y, si es de los de todos, lo sigue. Devuelve
// el efecto, o 0.
// MOD-HOOK: que efecto sale lo dice el comando (kCommandEffect); de que punto, quien llama (ScriptRun::effect_at_point, en fighter_command_clean.cpp).
bool fighter_spawn_effect_at_point_002A1320(Cpu &c, std::uint32_t depth) {
    static constexpr OriginalFrame kFrame{352u, 0u, 4u};
    constexpr std::uint32_t kTurn = 80u, kResult = 144u, kShifted = 208u, kFinal = 272u, kShift = 336u;  // en la pila
    std::uint64_t &command = c.r[s1].d[0], &effect = c.r[s1].d[0], &node = c.r[s2].d[0], &point = c.r[s3].d[0], &bone = c.r[s3].d[0];

    const std::uint64_t fighter_argument = c.r[a0].d[0], command_argument = c.r[a1].d[0], point_argument = c.r[a2].d[0];
    EffectMaker maker{c, depth, kFrame.open(c), c.r[s0].d[0], c.r[s2].d[0]};
    const std::uint32_t frame = maker.frame;
    const auto finish = [&](int cycles) {
        c.r[v0].d[0] = maker.made;
        cost(c, cycles);
        return kFrame.close(c);
    };
    maker.fighter = fighter_argument;
    command = command_argument;
    point = point_argument;

    if (!maker.ask(12, fn::forward_entry1602_001557C0, 0x002A1350u, maker.field(luchador::modelo), point)) return true;
    node = maker.answer();
    maker.write_shift(u32(command), frame + kShift);
    if (!maker.ask(14, fn::lookup_effect_index_by_id_00290440, 0x002A1388u, ld16(u32(command) + kCommandEffect))) return true;
    effect = maker.answer() & 0xFFFFu;
    cost(c, 4);
    if (effect < EffectMaker::kSharedEffects) {
        if (!maker.ask(7, fn::effect_create_on_node_0028FCF0, 0x002A13B4u, maker.shared_maker(), node, frame + kShift, effect, 0)) return true;
        maker.take_answer();
        if (maker.made == 0u) return finish(8);
        return maker.keep(0x002A13D0u, effect) ? finish(9) : true;
    }
    if (!maker.ask(7, fn::fighter_query_child_3328_method128_001F69C0, 0x002A13F4u, maker.field(luchador::modelo), effect, node, ld32(current_combat(c) + EffectMaker::kView), 0)) return true;
    maker.take_answer();
    if (maker.made != 0u) {
        if (!maker.ask(3, fn::entry_get_stride_64_offset_1856_001F6460, 0x002A140Cu, maker.field(luchador::modelo), point)) return true;
        bone = maker.answer();
        if (!maker.shift_from_bone({kTurn, kShift, kShifted, kResult}, bone, {0x002A1418u, 0x002A1424u, 0x002A1430u, 0x002A1440u})) return true;
        if (!maker.ask(2, fn::mat4_set_identity_00322CE0, 0x002A1448u, frame + kFinal)) return true;
        copy_matrix(maker.g, frame + kResult, frame + kFinal, {a3, a2, v1, v0});
        if (!maker.place(14, 0x002A1480u, frame + kFinal) || !maker.keep(0x002A1490u, effect)) return true;
    }
    return finish(8);
}

// fighter_spawn_effect_left_at_point_002A1130(a0 = luchador, a1 = comando, a2 = punto del cuerpo): los comandos 60 a 82. Como la anterior, pero el efecto queda donde estaba el punto en este
// cuadro: no lo sigue. Devuelve el efecto, o 0.
bool fighter_spawn_effect_left_at_point_002A1130(Cpu &c, std::uint32_t depth) {
    static constexpr OriginalFrame kFrame{496u, 0u, 4u};
    // En la pila. Las dos matrices que resultan de una cuenta se copian a otro lado antes de usarlas.
    constexpr std::uint32_t kTurn = 80u, kOnBone = 144u, kOnNode = 208u, kPoint = 272u, kShifted = 288u, kOnBoneCopy = 352u, kFinal = 416u, kShift = 480u;
    std::uint64_t &command = c.r[s0].d[0], &effect = c.r[s0].d[0], &point = c.r[s2].d[0], &node = c.r[s2].d[0], &bone = c.r[s3].d[0];

    const std::uint64_t fighter_argument = c.r[a0].d[0], command_argument = c.r[a1].d[0], point_argument = c.r[a2].d[0];
    EffectMaker maker{c, depth, kFrame.open(c), c.r[s1].d[0], c.r[s2].d[0]};
    Guest &g = maker.g;
    const std::uint32_t frame = maker.frame;
    maker.fighter = fighter_argument;
    command = command_argument;
    point = point_argument;

    // Donde esta el punto en el escenario: el corrimiento, por el punto del cuerpo, por la matriz del nodo que lo lleva.
    maker.write_shift(u32(command), frame + kShift);
    if (!maker.ask(22, fn::forward_entry1602_001557C0, 0x002A1188u, maker.field(luchador::modelo), point)) return true;
    node = maker.answer();
    if (!maker.ask(4, fn::entry_get_stride_64_offset_1856_001F6460, 0x002A1198u, maker.field(luchador::modelo), point_argument)) return true;
    bone = maker.answer();
    if (!maker.shift_from_bone({kTurn, kShift, kShifted, kOnBone}, bone, {0x002A11A4u, 0x002A11B0u, 0x002A11BCu, 0x002A11CCu})) return true;
    if (!maker.ask(2, fn::mat4_set_identity_00322CE0, 0x002A11D4u, frame + kOnBoneCopy)) return true;
    copy_matrix(g, frame + kOnBone, frame + kOnBoneCopy, {t0, a3, v1, v0});
    if (!maker.ask(13, fn::mat4_multiply_00322740, 0x002A1208u, frame + kOnNode, frame + kOnBoneCopy, u32(node) + EffectMaker::kMatrixBytes)) return true;
    if (!maker.ask(2, fn::mat4_set_identity_00322CE0, 0x002A1210u, frame + kFinal)) return true;
    copy_matrix(g, frame + kOnNode, frame + kFinal, {a2, a1, v1, v0});

    if (!maker.ask(12, fn::lookup_effect_index_by_id_00290440, 0x002A1240u, ld16(u32(command) + kCommandEffect))) return true;
    effect = maker.answer() & 0xFFFFu;
    cost(c, 4);
    if (effect < EffectMaker::kSharedEffects) {
        g.copy128(frame + kFinal + EffectMaker::kPlaceOf, frame + kPoint, v1);
        if (!maker.ask(14, fn::effect_create_on_node_0028FCF0, 0x002A12DCu, maker.shared_maker(), 0, frame + kPoint, effect, 0)) return true;
        maker.take_answer();
        if (maker.made != 0u) {
            if (!maker.keep(0x002A12F8u, effect)) return true;
            cost(c, 2);
        }
        if (cut_point(c, 0x002A129Cu)) return true;
    } else {
        if (!maker.ask(7, fn::fighter_query_child_3328_method128_001F69C0, 0x002A126Cu, maker.field(luchador::modelo), effect, 0, ld32(current_combat(c) + EffectMaker::kView), 0)) return true;
        maker.take_answer();
        if (maker.made != 0u && (!maker.place(5, 0x002A128Cu, frame + kFinal) || !maker.keep(0x002A129Cu, effect))) return true;
    }
    c.r[v0].d[0] = maker.made;
    cost(c, 9);
    return kFrame.close(c);
}

// ---- En la parte que recibio un golpe ----

// Los dos que salen por delante o por detras del cuerpo y no de la parte golpeada: `ahead`, cuanto hacia adelante. Los demas lugares son de la pila y de los puntos de retorno del original.
struct SparkBesideBody {
    Float ahead;
    std::uint32_t matrix, turn, turn_copy, shift, turned, turned_copy;
    std::uint32_t back_identity;
    NodeRotationReturns back_turn;
    std::uint32_t back_turned, back_bone, back_placed;
};
// Gira un vector con `turn` y se lo suma al lugar de `matrix`. Los tres primeros vectores son de la pila.
bool move_turned(EffectMaker &maker, int cycles, std::uint32_t back, std::uint32_t turned, std::uint64_t vector, std::uint32_t turn, std::uint32_t turned_copy, std::uint32_t matrix) {
    if (!maker.ask(cycles, fn::vec4_transform_mat4_003239D0, back, turned, vector, turn)) return false;
    maker.g.copy128(turned, turned_copy, v1);
    move_by(maker.c, matrix + EffectMaker::kPlaceOf, turned_copy);
    return true;
}
bool place_beside_body(EffectMaker &maker, const SparkBesideBody &spark) {
    constexpr std::uint32_t kBoneHeight = 116u;  // de un hueso del modelo
    Cpu &c = maker.c;
    std::uint64_t &node = c.r[s1].d[0];
    const std::uint32_t frame = maker.frame, matrix = frame + spark.matrix, shift = frame + spark.shift;
    node = word(maker.node());
    if (!maker.ask(3, fn::mat4_set_identity_00322CE0, spark.back_identity, matrix)) return false;
    copy_matrix(maker.g, u32(node), matrix, {v0, v0, v0, v0});
    cost(c, 11);
    if (!copy_node_rotation(c, maker.depth, matrix, frame, spark.turn, spark.turn_copy, spark.back_turn)) return false;
    store_origin(shift);
    maker.g.write_float(shift + 8u, spark.ahead);
    if (!move_turned(maker, 10, spark.back_turned, frame + spark.turned, shift, frame + spark.turn_copy, frame + spark.turned_copy, matrix)) return false;
    // A la altura del hueso de siempre, este donde este el cuerpo.
    if (!maker.ask(23, fn::get_272_byte_element_at_868_0014F060, spark.back_bone, maker.field(luchador::modelo), ld16(maker.field(luchador::indice_nodo_contacto)))) return false;
    st32(matrix + EffectMaker::kPlaceOf + 4u, ld32(reg(c, v0) + kBoneHeight));
    return maker.place(7, spark.back_placed, matrix);
}

// fighter_spawn_node_contact_effect_002A18F0(a0 = luchador, a1 = parte golpeada, a2 = indice del efecto, a3 = vector del ataque, o 0, t0 = a quien sigue, o 0): la chispa de un golpe, de una
// guardia o de levantarse. Sale de la parte, girada como el cuerpo y corrida segun el vector del ataque; kBehind y kInFront salen del cuerpo. Devuelve el efecto, o 0.
// MOD-HOOK: que chispa deja cada golpe no se elige aca sino en el ataque (estado_luchador::ataque_efecto); aca, donde queda.
bool fighter_spawn_node_contact_effect_002A18F0(Cpu &c, std::uint32_t depth) {
    static constexpr OriginalFrame kFrame{800u, 0u, 4u};
    constexpr std::uint32_t kPartBytes = 560u, kPartPlace = luchador::partes_golpeables + objeto_golpe::matriz_primera + EffectMaker::kPlaceOf;
    constexpr std::uint32_t kInFront = 10u, kBehind = 11u;
    constexpr std::uint32_t kTurn = 208u, kTurnCopy = 496u, kTurned = 560u, kTurnedCopy = 576u, kMatrix = 720u, kPoint = 784u;  // en la pila
    static constexpr SparkBesideBody kSparkInFront{{f32(5.0f)}, 592u, 80u, 272u, 336u, 352u, 368u, 0x002A1BC0u, {0x002A1BECu, 0x002A1BF4u, 0x002A1BFCu, 0x002A1C08u},
                                                   0x002A1C30u, 0x002A1C8Cu, 0x002A1CA8u};
    static constexpr SparkBesideBody kSparkBehind{{f32(-4.0f)}, 656u, 144u, 384u, 448u, 464u, 480u, 0x002A1AC4u, {0x002A1AF0u, 0x002A1AF8u, 0x002A1B00u, 0x002A1B0Cu},
                                                  0x002A1B34u, 0x002A1B90u, 0x002A1BACu};
    std::uint64_t &direction = c.r[s1].d[0], &effect = c.r[s2].d[0];

    const std::uint64_t fighter_argument = c.r[a0].d[0], effect_argument = c.r[a2].d[0], direction_argument = c.r[a3].d[0], owner = c.r[t0].d[0];
    const std::uint32_t part = u32(c.r[a1].d[0]) & 0xFFFFu;
    EffectMaker maker{c, depth, kFrame.open(c), c.r[s3].d[0], c.r[s0].d[0]};
    Guest &g = maker.g;
    const std::uint32_t frame = maker.frame, matrix = frame + kMatrix;
    const auto finish = [&](int cycles) {
        c.r[v0].d[0] = maker.made;
        cost(c, cycles);
        return kFrame.close(c);
    };
    maker.fighter = fighter_argument;
    effect = effect_argument;
    direction = direction_argument;

    g.copy128(maker.field(kPartPlace) + part * kPartBytes, frame + kPoint, v1);
    if (!maker.ask(28, fn::effect_create_at_point_0028FDD0, 0x002A1960u, maker.shared_maker(), frame + kPoint, effect, owner)) return true;
    maker.take_answer();
    if (maker.made == 0u) return finish(8);

    const std::uint32_t index = u32(effect) & 0xFFFFu;
    if (!maker.keep(0x002A197Cu, index)) return true;
    cost(c, 4);
    if (index == kInFront) return place_beside_body(maker, kSparkInFront) ? finish(8) : true;
    cost(c, 3);
    if (index == kBehind) return place_beside_body(maker, kSparkBehind) ? finish(10) : true;

    if (!maker.ask(3, fn::mat4_set_identity_00322CE0, 0x002A19A4u, matrix)) return true;
    copy_matrix(g, u32(maker.made), matrix, {v0, v0, v0, v0});
    copy_axes(c, maker.node(), matrix);
    cost(c, 29);
    if (direction != 0u) {
        cost(c, 2);
        if (!copy_node_rotation(c, depth, matrix, frame, kTurn, kTurnCopy, {0x002A1A20u, 0x002A1A28u, 0x002A1A30u, 0x002A1A3Cu})) return true;
        if (!move_turned(maker, 4, 0x002A1A4Cu, frame + kTurned, direction, frame + kTurnCopy, frame + kTurnedCopy, matrix)) return true;
        cost(c, 20);
    }
    return maker.place(5, 0x002A1AB0u, matrix) ? finish(9) : true;
}

}  // namespace clean