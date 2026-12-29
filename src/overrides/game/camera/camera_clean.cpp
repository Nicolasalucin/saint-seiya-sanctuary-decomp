// Version limpia de funciones del modulo camera (ver la explicacion en overrides_clean.cpp). Se incluye desde
// overrides_clean.cpp dentro de su espacio de nombres; usa sus ayudantes y los de los modulos incluidos antes (fighter_clean.cpp y camera_fight_clean.cpp).
//
// Etapa 4: las animaciones de la camara, el controlador que pone el ojo y el objetivo, y la vista y la proyeccion. Las cuatro que pueden ser corrutinas estan en camera_tasks.cpp y usan KeySearch.
// Comprobacion: SS_ROOT=<ps2-native-recomp> python tools/re/etapa4_check.py 1591C0 159270 159460 158CA0 1597F0 15E260 15E340 15E4C0 31A3D0 31A480 289950 274EF0 2750C0 1588C0 159620 159710 15E800

namespace clean {

// fight_camera_stop_shake_00288D20: apaga el temblor de la camara de pelea (amplitud y caida en 0). Confianza: alta.
bool fight_camera_stop_shake_00288D20(Cpu &c) {
    const std::uint32_t camera = argument(c, 0);
    st32(camera + camara_pelea::temblor, 0u);
    cost(c, 3);
    st32(camera + camara_pelea::temblor_caida, 0u);
    return return_nothing(c);
}

// fight_camera_shake_00288D30: arranca el temblor con amplitud f12 y caida f13. Confianza: alta.
// MOD-HOOK: todo temblor de la camara de pelea entra por aqui: f12 = amplitud (unidades de mundo), f13 = caida. Escalar f12 aqui
// MOD-HOOK: sube o baja el temblor de golpes, choques y tecnicas a la vez.
bool fight_camera_shake_00288D30(Cpu &c) {
    const std::uint32_t camera = argument(c, 0);
    st32(camera + camara_pelea::temblor, c.f[12]);
    cost(c, 3);
    st32(camera + camara_pelea::temblor_caida, c.f[13]);
    return return_nothing(c);
}

// ---- Las claves de una animacion ----
//
// Una lista de claves va ordenada por tiempo, en cuadros de la animacion. Cada clave termina con dos u16: su tiempo y sus banderas. Las de un valor (el giro, el angulo de vision; tambien las usa el sonido)
// miden 8 bytes, con el valor adelante; las de un punto (el ojo, el objetivo), 16, con x, y, z.
constexpr std::uint32_t kValueKey = 8u, kPointKey = 16u;        // lo que mide cada una
constexpr std::uint32_t kKeyCuts = 1u;                          // bandera: corte. No se une con la anterior ni con la que sigue: el valor salta
constexpr std::uint32_t kKeyHolds = 2u;                         // bandera: antes de llegar a esta la animacion espera (ver camera_rig_advance_animation_001588C0)
constexpr std::uint32_t key_time(std::uint32_t key, std::uint32_t size) { return key + size - 4u; }
constexpr std::uint32_t key_flags(std::uint32_t key, std::uint32_t size) { return key + size - 2u; }

// Si `time` todavia no llego al tiempo guardado en `time_at`.
bool is_before(Cpu &c, Float time, std::uint32_t time_at) {
    const Float key = unsigned_to_float(c, ld16(time_at));
    cost(c, 3);
    return less(c, time, key);
}

// Busca la primera clave que `time` todavia no paso; si las paso todas, se queda en la ultima. Primero se mira is_ahead(); si no es, next() mientras de true. La usan las cinco funciones que recorren claves: entre
// una vuelta y otra el juego puede cambiar de hilo, y cada una espera a su manera.
struct KeySearch {
    std::uint32_t key, size;
    Float time;
    std::int32_t count;
    int found_cost = 0;         // ciclos de salir del bucle al encontrarla
    std::uint32_t index = 0u;   // 0 si es la primera; si no, hay una anterior con la que unirla

    bool is_ahead(Cpu &c) const { return is_before(c, time, key_time(key, size)); }
    bool next(Cpu &c) {  // true = todavia no
        ++index;
        cost(c, 4);
        if (i32(index) >= count) return false;
        key += size;
        cost(c, 4);
        if (!is_ahead(c)) return true;
        cost(c, found_cost);
        return false;
    }

    // Lo mismo para una funcion que no es corrutina: deja por donde va en los registros en los que sigue la traduccion, el tiempo en f1 y el de la clave en f0 y v0 (si v0 no lleva la clave): si no quedan mas claves,
    // los devuelve sin volver a leerlos. false = cambio el hilo.
    bool finish(Cpu &c, Reg key_in, Reg count_in, Reg index_in, std::uint32_t back) {
        c.f[1] = time.bits;
        li(c, count_in, u32(count));
        while (next(c)) {
            li(c, key_in, key);
            li(c, index_in, index);
            const std::uint32_t at = ld16(key_time(key, size));
            leave_in_f0(c, Guest::from_int(at));
            if (key_in != v0) c.r[v0].d[0] = at;
            if (cut_point(c, back)) return false;
        }
        return true;
    }
};

// Que parte del camino entre dos claves lleva recorrida `time`: 1 si ya llego a la segunda.
Float share_between(Cpu &c, Float time, std::uint32_t first_at, std::uint32_t second_at) {
    Guest g{&c};
    if (!is_before(c, time, second_at)) return kOne;
    const Float start = unsigned_to_float(c, g.read16(first_at)), passed = g.sub(time, start);
    cost(c, 16);
    return g.div(passed, g.sub(Guest::from_int(g.read16(second_at)), start));
}

// Claves de un valor: si hay un corte en esta o en la anterior, y el valor entre las dos.
bool cuts_at(Cpu &c, std::uint32_t key) {
    const auto cuts = [](std::uint32_t one) { return (ld16(key_flags(one, kValueKey)) & kKeyCuts) != 0u; };
    if (cuts(key)) return true;
    cost(c, 4);
    return cuts(key - kValueKey);
}
Float value_between(Cpu &c, std::uint32_t key, Float time) {
    Guest g{&c};
    const std::uint32_t before = key - kValueKey;
    const Float from = g.read_float(before), share = share_between(c, time, key_time(before, kValueKey), key_time(key, kValueKey));
    cost(c, 12);
    return g.mul_add(from, g.sub(g.read_float(key), from), share);
}

// find_key_above_001591C0(a0 = claves de un valor, a1 = cuantas, i32 *, a2 = tiempo, float *): la primera clave que el tiempo todavia no paso, o la ultima.
bool find_key_above_001591C0(Cpu &c) {
    Guest g{&c};
    KeySearch search{argument(c, 0), kValueKey, g.read_float(argument(c, 2)), i32(g.read32(argument(c, 1))), 1};
    cost(c, 4);
    if (!search.is_ahead(c)) {
        cost(c, 1);
        if (!search.finish(c, a0, a1, a3, 0x00159208u)) return true;
    }
    if (search.key != argument(c, 0)) li(c, a0, search.key);
    leave_in_f0(c, Guest::from_int(g.read16(key_time(search.key, kValueKey))));
    cost(c, 2);
    return return_self(c);
}

// sample_keyed_float_00159270(a0 = claves de un valor, a1 = cuantas, i32 *, a2 = tiempo, float *, a3 = si une las claves): el valor en ese tiempo, en f0. Sin unir, o en la primera clave, o con un corte, es
// el de la clave que viene.
bool sample_keyed_float_00159270(Cpu &c) {
    Guest g{&c};
    const Float time = g.read_float(argument(c, 2));
    const bool joins = c.r[a3].d[0] != 0u;
    KeySearch search{argument(c, 0), kValueKey, time, i32(g.read32(argument(c, 1))), 1};
    cost(c, 4);
    if (!search.is_ahead(c)) {
        cost(c, 1);
        if (!search.finish(c, a0, a1, t0, 0x001592B8u)) return true;
    }
    const std::uint32_t key = search.key;
    if (search.index == 0u || !joins) {
        leave_in_f0(c, g.read_float(key));
        cost(c, search.index == 0u ? 5 : 7);
        return return_unsigned(c, g.read16(key_time(key, kValueKey)));
    }
    cost(c, 8);
    if (cuts_at(c, key)) {
        leave_in_f0(c, g.read_float(key));
        c.r[v0].d[0] = kKeyCuts;
        cost(c, 2);
        if (cut_point(c, 0x00159440u)) return true;
        cost(c, 4);
        return return_nothing(c);
    }
    leave_in_f0(c, value_between(c, key, time));
    cost(c, 3);
    return return_word(c, kOne.bits);
}

// object_interpolate_vec3_between_entries_00159460(a0 = resultado, Vec4; a1 = clave de un punto; a2 = la anterior; a3 = tiempo, float *): el punto en ese tiempo, con 1 al final. Con un corte en cualquiera de las
// dos, el de a1.
bool object_interpolate_vec3_between_entries_00159460(Cpu &c) {
    constexpr std::uint32_t kY = 4u, kZ = 8u, kBefore = 0u, kKey = 16u;  // en la pila: el punto de cada clave
    Guest g{&c};
    const std::uint32_t result = argument(c, 0), key = argument(c, 1), before = argument(c, 2), frame = reg(c, sp) - 32u;
    const auto cuts = [&](std::uint32_t one) { return (g.read16(key_flags(one, kPointKey)) & kKeyCuts) != 0u; };
    const auto axis = [&](std::uint32_t point, std::uint32_t which) { return g.read_float(point + which); };
    const Float key_x = axis(key, 0u);
    write_point(g, frame + kKey, key_x, axis(key, kY), axis(key, kZ));
    leave_in_v1(c, word(kOne.bits));
    cost(c, 13);
    bool jumps = cuts(key);
    if (!jumps) {
        jumps = cuts(before);
        cost(c, 4);
    }
    if (jumps) {
        write_origin(g, result);
        g.copy128(frame + kKey, result, v1);
        leave_in_f0(c, key_x);
        cost(c, 9);
        return return_nothing(c);
    }
    cost(c, 3);
    const Float share = share_between(c, g.read_float(argument(c, 3)), key_time(before, kPointKey), key_time(key, kPointKey));
    const Float before_x = axis(before, 0u), before_y = axis(before, kY), before_z = axis(before, kZ);
    const auto between = [&](Float from, std::uint32_t which) { return g.mul_add(from, share, g.sub(axis(frame + kKey, which), from)); };
    const Float z = between(before_z, kZ), y = between(before_y, kY), x = between(before_x, 0u);
    write_point(g, result, x, y, z);
    write_point(g, frame + kBefore, before_x, before_y, before_z);
    leave_in_f0(c, x);
    cost(c, 29);
    return return_nothing(c);
}

// ---- El controlador: de donde salen el ojo y el objetivo ----

void copy_matrix(Guest &g, std::uint64_t from, std::uint64_t to) { for (std::uint32_t row = 0u; row < 64u; row += 16u) g.copy128(from + row, to + row, v1); }

// Una de las listas de valores de la animacion: el giro o el angulo de vision. Cambian los registros y los puntos donde puede cambiar el hilo.
struct RigTrack {
    Reg count, index;
    std::uint32_t next_back, first_back, later_back;

    // El valor en `time`. false = cambio el hilo.
    bool sample(Cpu &c, std::uint32_t keys, std::uint32_t how_many, Float time, Float &value) const {
        Guest g{&c};
        KeySearch search{keys, kValueKey, time, i32(how_many), 2};
        cost(c, 6);
        if (!search.is_ahead(c) && !search.finish(c, v0, count, index, next_back)) return false;
        li(c, v0, search.key);
        value = g.read_float(search.key);
        cost(c, 2);
        if (search.index == 0u) return !cut_point(c, first_back);
        leave_in_v1(c, g.read16(key_flags(search.key, kValueKey)));
        cost(c, 2);
        if (cut_point(c, later_back)) return false;
        cost(c, 3);
        if (cuts_at(c, search.key)) {
            cost(c, 1);
        } else {
            value = value_between(c, search.key, time);
        }
        return true;
    }
};

// camera_rig_sample_animation_00158CA0(a0 = controlador_camara): pone la camara donde dice su animacion en controlador_camara::tiempo: el ojo y el objetivo (corridos por `origen`), el giro y el angulo de vision,
// los dos ultimos solo si la animacion los trae. Sin animacion no hace nada.
// MOD-HOOK: camaras animadas (entradas, tecnicas, escenas): aca se conoce el ojo y el objetivo de cada cuadro antes de usarlos. controlador_camara::origen corre el plano entero; la division por kTwo es
// MOD-HOOK: porque la animacion guarda el angulo de vision entero y la camara usa la mitad.
bool camera_rig_sample_animation_00158CA0(Cpu &c, std::uint32_t depth) {
    constexpr OriginalFrame kFrame{112u, 0u, 1u};
    constexpr RigTrack kRoll{a1, a2, 0x00158D4Cu, 0x00158ED8u, 0x00158DACu}, kFieldOfView{a2, a3, 0x00158F44u, 0x001590D0u, 0x00158FA4u};
    constexpr std::uint32_t kEyeKeys = 8u, kTargetKeys = 10u, kRollKeys = 12u, kFieldOfViewKeys = 14u;                              // en la animacion: cuantas claves de cada cosa, u16
    constexpr std::uint32_t kTargetPoint = 32u, kEyePoint = 48u, kTargetSample = 64u, kEyeSample = 80u, kTargetCount = 104u, kEyeCount = 108u;  // en la pila
    constexpr std::uint32_t kY = 4u, kZ = 8u;
    constexpr Float kTwo{f32(2.0f)};
    Guest g{&c, depth};
    std::uint64_t &rig = c.r[s0].d[0];
    const std::uint32_t frame = kFrame.open(c);
    rig = c.r[a0].d[0];
    const auto animation = [&] { return g.read32(rig + controlador_camara::animacion); };
    const auto time = [&] { return g.read_float(rig + controlador_camara::tiempo); };
    const auto ask = [&](int cycles, std::uint32_t target, std::uint32_t back, auto... values) {  // false = no volvio
        cost(c, cycles);
        return call_game(c, depth, target, back, values...);
    };
    const auto sample_point = [&](int cycles, std::uint32_t keys, std::uint32_t how_many, std::uint32_t count_at, std::uint32_t into, std::uint32_t back) {
        g.write32(frame + count_at, g.read16(animation() + how_many));
        return ask(cycles, fn::camera_sample_vec3_keyframes_00159620, back, frame + into, g.read32(rig + keys), frame + count_at, u32(rig) + controlador_camara::tiempo);
    };
    // Un punto de la animacion, corrido por `origen`, a su lugar en el controlador.
    const auto place = [&](std::uint32_t sample, std::uint32_t point, std::uint32_t field) {
        const auto moved = [&](std::uint32_t axis) { return g.add(g.read_float(frame + sample + axis), g.read_float(rig + controlador_camara::origen + axis)); };
        const Float z = moved(kZ), y = moved(kY), x = moved(0u);
        write_point(g, frame + point, x, y, z);
        g.copy128(frame + point, rig + field, v0);
    };

    cost(c, 6);
    if (animation() == 0u) {
        leave_in_v1(c, 0u);
        cost(c, 4);
        return kFrame.close(c);
    }
    if (!sample_point(7, controlador_camara::claves_ojo, kEyeKeys, kEyeCount, kEyeSample, 0x00158CD4u)) return true;
    if (!sample_point(8, controlador_camara::claves_objetivo, kTargetKeys, kTargetCount, kTargetSample, 0x00158CF4u)) return true;

    Float value;
    const std::uint32_t roll_keys = g.read32(rig + controlador_camara::claves_giro);
    cost(c, 3);
    if (roll_keys != 0u) {
        if (!kRoll.sample(c, roll_keys, g.read16(animation() + kRollKeys), time(), value)) return true;
        g.write_float(rig + controlador_camara::giro, value);
        cost(c, 2);
    }

    const std::uint32_t view_keys = g.read32(rig + controlador_camara::claves_fov), camera = g.read32(rig + controlador_camara::camara);
    cost(c, view_keys != 0u ? 6 : 3);
    if (view_keys != 0u && camera != 0u) {
        li(c, a0, camera);
        if (!kFieldOfView.sample(c, view_keys, g.read16(animation() + kFieldOfViewKeys), time(), value)) return true;
        const Float half = g.div(value, kTwo);
        cost(c, 10);
        if (!equal(c, half, g.read_float(camera + camara::medio_fov)) && !ask(2, fn::camera_set_half_fov_0015E490, 0x00159100u, camera, half)) return true;
    }

    place(kEyeSample, kEyePoint, controlador_camara::ojo);
    place(kTargetSample, kTargetPoint, controlador_camara::objetivo);
    if (!ask(33, fn::camera_rig_look_at_001597F0, 0x00159184u, rig)) return true;
    cost(c, 5);
    return kFrame.close(c);
}

// camera_rig_look_at_001597F0(a0 = controlador_camara): arma la matriz de la camara desde el ojo y el objetivo y la inclina por `giro`. Sin camara no hace nada. Por aca pasan todas: la de la pelea, las animadas
// y las de los menus.
// MOD-HOOK: ultimo lugar donde cambiar hacia donde mira cualquier camara: el ojo y el objetivo estan en controlador_camara y `giro`, en radianes, la inclina hacia un costado.
bool camera_rig_look_at_001597F0(Cpu &c, std::uint32_t depth) {
    constexpr OriginalFrame kFrame{496u, 0u, 1u};
    constexpr std::uint32_t kTurn = 32u, kTurned = 96u, kTurnedCopy = 160u, kResult = 224u, kResultCopy = 288u, kMatrix = 352u, kLookAt = 416u;  // en la pila: siete matrices y el objeto que mira
    constexpr std::uint32_t kLookTarget = 32u, kLookReady = 52u;                                                                                // en ese objeto: el objetivo (Vec4) y u8, 1 si ya los tiene
    Guest g{&c, depth};
    std::uint64_t &rig = c.r[s0].d[0];
    const std::uint32_t frame = kFrame.open(c), camera = g.read32(argument(c, 0) + controlador_camara::camara);
    rig = c.r[a0].d[0];
    const auto ask = [&](int cycles, std::uint32_t target, std::uint32_t back, auto... values) {  // false = no volvio
        cost(c, cycles);
        return call_game(c, depth, target, back, values...);
    };

    cost(c, 6);
    if (camera != 0u) {
        if (!ask(2, fn::camera_look_at_construct_with_target_00316D30, 0x00159810u, frame + kLookAt, camera)) return true;
        g.copy128(rig + controlador_camara::ojo, frame + kLookAt, v1);
        g.copy128(rig + controlador_camara::objetivo, frame + kLookAt + kLookTarget, v1);
        g.write8(frame + kLookAt + kLookReady, 1u);
        if (!ask(8, fn::object_apply_transform_and_notify_00316A50, 0x00159830u, frame + kLookAt)) return true;  // deja la matriz en la camara
        if (!ask(2, fn::mat4_set_identity_00322CE0, 0x00159838u, frame + kMatrix)) return true;
        if (!ask(2, fn::mat4_set_identity_00322CE0, 0x00159840u, frame + kMatrix)) return true;
        if (!ask(2, fn::identity_return_self_001599B0, 0x00159848u, frame + kTurn)) return true;
        if (!ask(3, fn::rotation_matrix_about_z_00322B90, 0x00159854u, c.r[v0].d[0], g.read_float(rig + controlador_camara::giro))) return true;
        if (!ask(4, fn::mat4_multiply_00322740, 0x00159864u, frame + kTurned, c.r[v0].d[0], frame + kMatrix)) return true;
        if (!ask(3, fn::mat4_copy_b_00159950, 0x00159870u, frame + kTurnedCopy, frame + kTurned)) return true;
        if (!ask(3, fn::mat4_copy_plain_00159920, 0x0015987Cu, frame + kMatrix, c.r[v0].d[0])) return true;
        if (!ask(4, fn::mat4_multiply_00322740, 0x0015988Cu, frame + kResult, g.read32(rig + controlador_camara::camara), frame + kMatrix)) return true;
        if (!ask(2, fn::mat4_set_identity_00322CE0, 0x00159894u, frame + kResultCopy)) return true;
        copy_matrix(g, frame + kResult, frame + kResultCopy);
        copy_matrix(g, frame + kResultCopy, frame + kMatrix);
        copy_matrix(g, frame + kMatrix, g.read32(rig + controlador_camara::camara) + camara::vista);
        if (!ask(30, fn::destroy_00316CE0, 0x0015990Cu, frame + kLookAt, -1)) return true;
    }
    cost(c, 4);
    return kFrame.close(c);
}

// ---- La vista y la proyeccion ----

constexpr Float kNearPlane{f32(1.0f)}, kFarPlane{f32(65536.0f)};  // de donde a donde se ve, en unidades de mundo
constexpr Float kDeepest{f32(16777215.0f)};                       // el mayor valor de profundidad (24 bits)
constexpr std::uint32_t kDrawCenter = 2048u;                      // el medio del plano donde dibuja la placa de video
constexpr std::uint32_t kScreenWidth = 56u, kScreenHeight = 60u;  // en el contexto grafico, en puntos
constexpr std::uint32_t kSetLensMethod = 44u;                     // metodos de la camara: guarda la lente (317A00)
constexpr std::uint32_t kApplyLensMethod = 52u;                   // y la calcula (camera_apply_fov_via_method_0015E340 o camera_build_projection_and_copy_matrix_00274EF0)

// La distancia a la que hay que poner una pantalla de `width` puntos para verla con ese angulo: la mitad del ancho (por 0,7) sobre la tangente. Recibe la mitad del angulo en f20 y deja ahi la distancia.
// false = no volvio.
// MOD-HOOK: lente de todas las camaras: a menor distancia, mas angular. Una pantalla ancha de verdad cambia aca el ancho y no el angulo.
bool focal_distance(Cpu &c, std::uint32_t depth, std::uint32_t width, int cycles, std::uint32_t scale_back, std::uint32_t tangent_back) {
    constexpr Float kTwo{f32(2.0f)};
    Guest g{&c, depth};
    std::uint32_t &distance = c.f[20];  // hasta la segunda llamada lleva la mitad del ancho
    const Float half_angle{distance};
    const auto answer = [&] { return Float{c.f[0]}; };
    cost(c, cycles);
    if (!call_game(c, depth, fn::camera_get_constant_fov_0_7_00352700, scale_back)) return false;
    distance = g.div(g.mul(Guest::from_int(width), answer()), kTwo).bits;
    cost(c, 11);
    if (!call_game(c, depth, fn::math_compute_tangent_float_0011D1F8, tangent_back, half_angle)) return false;
    distance = g.div(Float{distance}, answer()).bits;
    return true;
}

// mat4_from_six_floats_0031A480(a0 = resultado, Mat4; f12 = distancia de la pantalla, f13 = ancho, f14 = alto, f15 y f16 = de donde a donde se ve): matriz de proyeccion en perspectiva.
// MOD-HOOK: matriz de proyeccion de todas las vistas: el primer valor es la escala horizontal y el sexto la vertical.
bool mat4_from_six_floats_0031A480(Cpu &c, std::uint32_t depth) {
    constexpr OriginalFrame kFrame{112u, 16u, 1u};
    constexpr std::uint32_t kKeptFloats = 4u;                                                                                 // f20 a f23, al principio de la pila
    constexpr std::uint32_t kMatrix = 48u;                                                                                    // en la pila
    constexpr std::uint32_t kScaleX = 0u, kScaleY = 20u, kScaleZ = 40u, kDividesByZ = 44u, kMoveZ = 56u, kCorner = 60u;  // en la matriz
    constexpr Float kTwo{f32(2.0f)}, kMinusTwo{f32(-2.0f)};
    Guest g{&c, depth};
    std::uint64_t &result = c.r[s0].d[0];
    const Float distance{c.f[12]}, width{c.f[13]}, height{c.f[14]}, from{c.f[15]}, to{c.f[16]};
    const std::uint32_t frame = kFrame.open(c), matrix = frame + kMatrix;
    for (std::uint32_t kept = 0u; kept < kKeptFloats; ++kept) g.write32(frame + 4u * kept, c.f[20 + kept]);
    result = c.r[a0].d[0];
    c.f[20] = to.bits;
    c.f[21] = from.bits;
    c.f[23] = g.div(g.mul(from, width), distance).bits;  // lo que mide la pantalla llevada al plano mas cercano
    c.f[22] = g.div(g.mul(from, height), distance).bits;
    cost(c, 20);
    if (!call_game(c, depth, fn::mat4_set_identity_00322CE0, 0x0031A4D0u, matrix)) return true;

    const Float far_plane{c.f[20]}, near_plane{c.f[21]}, near_height{c.f[22]}, near_width{c.f[23]};
    const Float both_heights = g.add(near_height, near_height), both_near = g.mul(kTwo, near_plane);
    g.write_float(matrix + kScaleY, g.div(both_near, both_heights));
    g.write_float(matrix + kScaleX, g.div(both_near, g.add(near_width, near_width)));
    const Float product = g.mul(far_plane, near_plane), range = g.sub(far_plane, near_plane), scaled = g.mul(kMinusTwo, product), sum = g.add(far_plane, near_plane);
    g.write_float(matrix + kScaleZ, g.div(sum, range));
    g.write_float(matrix + kDividesByZ, kOne);
    const Float move_z = g.div(scaled, range);
    g.write_float(matrix + kMoveZ, move_z);
    g.write_float(matrix + kCorner, kZero);
    copy_matrix(g, matrix, result);
    leave_in_f0(c, move_z);
    for (std::uint32_t kept = 0u; kept < kKeptFloats; ++kept) c.f[20 + kept] = g.read32(frame + 4u * kept);
    cost(c, 41);
    return kFrame.close(c);
}

// camera_build_projection_matrix_from_fov_0015E260(a0 = resultado, Mat4; a1 = vista_camara): su matriz de proyeccion.
bool camera_build_projection_matrix_from_fov_0015E260(Cpu &c, std::uint32_t depth) {
    constexpr OriginalFrame kFrame{144u, 16u, 3u};
    constexpr std::uint32_t kMatrix = 80u;  // en la pila; al principio, el f20 de quien llamo
    Guest g{&c, depth};
    std::uint64_t &result = c.r[s0].d[0], &height = c.r[s1].d[0], &width = c.r[s2].d[0];
    const std::uint32_t view = argument(c, 1), frame = kFrame.open(c);
    g.write32(frame, c.f[20]);
    result = c.r[a0].d[0];
    height = word(g.read32(view + vista_camara::vista_alto));
    width = word(g.read32(view + vista_camara::vista_ancho));
    c.f[20] = g.read32(view + vista_camara::angulo_vision);
    if (!focal_distance(c, depth, u32(width), 11, 0x0015E28Cu, 0x0015E2B8u)) return true;
    cost(c, 14);
    if (!call_game(c, depth, fn::mat4_from_six_floats_0031A480, 0x0015E2F0u, frame + kMatrix, Float{c.f[20]}, Guest::from_int(u32(width)), Guest::from_int(u32(height)), kNearPlane, kFarPlane)) return true;
    cost(c, 2);
    if (!call_game(c, depth, fn::mat4_set_identity_00322CE0, 0x0015E2F8u, result)) return true;
    copy_matrix(g, frame + kMatrix, result);
    c.f[20] = g.read32(frame);
    cost(c, 16);
    return kFrame.close(c);
}

// camera_apply_fov_via_method_0015E340(a0 = camara): calcula la lente de una camara comun y se la guarda. El rectangulo donde dibuja va en el medio de la pantalla.
// MOD-HOOK: campo visual de la camara (F-0160): sale de camara::medio_fov (ver focal_distance). kPixelShape corrige que los puntos de la pantalla no son cuadrados: cambiarlo estira la imagen solo a lo alto.
bool camera_apply_fov_via_method_0015E340(Cpu &c, std::uint32_t depth) {
    constexpr OriginalFrame kFrame{128u, 32u, 5u};
    constexpr std::uint32_t kLastArgument = 0u, kOldF20 = 16u;  // en la pila
    constexpr Float kPixelShape{0x3FB6DB6Eu};                   // 1,4285715, o sea 1 / 0,7
    Guest g{&c, depth};
    std::uint64_t &center_y = c.r[s0].d[0], &center_x = c.r[s1].d[0], &height = c.r[s2].d[0], &width = c.r[s3].d[0], &self = c.r[s4].d[0];
    const std::uint32_t camera = argument(c, 0), frame = kFrame.open(c), screen = g.read32(from_gp(c, gp_::puntero_contexto_grafico));
    g.write32(frame + kOldF20, c.f[20]);
    self = c.r[a0].d[0];
    width = word(g.read32(camera + vista_camara::vista_ancho));
    height = word(g.read32(camera + vista_camara::vista_alto));
    const auto center = [&](std::uint32_t start, std::uint32_t screen_size, std::uint64_t size) {
        const std::int32_t spare = i32(g.read32(screen + screen_size) - u32(size));
        if (spare < 0) cost(c, 2);
        return word(g.read32(camera + start) + kDrawCenter - u32(spare / 2));
    };
    center_x = center(vista_camara::vista_x, kScreenWidth, width);
    center_y = center(vista_camara::vista_y, kScreenHeight, height);
    c.f[20] = g.read32(camera + camara::medio_fov);
    if (!focal_distance(c, depth, u32(width), 29, 0x0015E3C4u, 0x0015E3F0u)) return true;
    const Float shape = g.div(Guest::from_int(u32(width)), Guest::from_int(u32(height))), scale_y = g.div(kPixelShape, shape);
    g.write_float(frame + kLastArgument, kFarPlane);
    cost(c, 30);
    if (!call_game(c, depth, g.read32(g.read32(self + camara::tabla_virtual) + kSetLensMethod), 0x0015E468u, self, Float{c.f[20]}, kOne, scale_y, Guest::from_int(u32(center_x)),
                   Guest::from_int(u32(center_y)), kOne, kDeepest, kNearPlane)) return true;
    c.f[20] = g.read32(frame + kOldF20);
    cost(c, 9);
    return kFrame.close(c);
}

// camera_view_set_display_rectangle_0015E4C0(a0 = camara, a1 = rectangulo: x, y, ancho y alto, i32; a2 = 1 para calcular la lente con el rectangulo entero): en que parte de la pantalla dibuja. Lo que se sale se
// recorta; si no queda nada, la esquina va a -1.
// MOD-HOOK: donde dibuja una camara: pantalla dividida, un recuadro o el ancho entero. La lente se calcula antes de recortar, asi un recuadro que se asoma por un borde no se deforma.
bool camera_view_set_display_rectangle_0015E4C0(Cpu &c, std::uint32_t depth) {
    constexpr OriginalFrame kFrame{112u, 0u, 5u};
    constexpr std::uint32_t kRectangle = 96u;                                 // en la pila
    constexpr std::uint32_t kX = 0u, kY = 4u, kWidth = 8u, kHeight = 12u;     // en el rectangulo
    constexpr std::uint32_t kNowhere = 0xFFFFFFFFu;
    Guest g{&c, depth};
    std::uint64_t &screen_height = c.r[s0].d[0], &screen_width = c.r[s1].d[0], &width_at = c.r[s2].d[0], &sets_lens = c.r[s3].d[0], &self = c.r[s4].d[0];
    const std::uint32_t frame = kFrame.open(c), rectangle = frame + kRectangle;
    self = c.r[a0].d[0];
    sets_lens = c.r[a2].d[0];
    width_at = word(rectangle + kWidth);
    g.copy128(argument(c, 1), rectangle, v0);
    const auto ask = [&](int cycles, std::uint32_t target, std::uint32_t back, auto... values) {  // false = no volvio
        cost(c, cycles);
        return call_game(c, depth, target, back, values...);
    };
    const auto place = [&](std::uint32_t back) { return ask(3, fn::menu_set_display_position_and_size_00317330, back, u32(self) + camara::area_pantalla, rectangle); };
    // Recorta un lado por los dos extremos. false = cambio el hilo.
    const auto trim = [&](std::uint32_t start, std::uint32_t size, std::uint64_t limit, int first_cost, int second_cost, std::uint32_t first_back, std::uint32_t second_back) {
        cost(c, first_cost);
        if (i32(g.read32(start)) < 0) {
            g.write32(size, g.read32(size) + g.read32(start));
            g.write32(start, 0u);
            cost(c, 5);
            if (cut_point(c, first_back)) return false;
        }
        cost(c, second_cost);
        if (i32(u32(limit)) < i32(g.read32(start) + g.read32(size))) {
            g.write32(size, u32(limit) - g.read32(start));
            cost(c, 3);
            if (cut_point(c, second_back)) return false;
        }
        return true;
    };
    const auto hide_if_empty = [&](std::uint32_t start, std::uint32_t size, std::uint32_t back) {
        cost(c, 3);
        if (i32(g.read32(size)) > 0) return true;
        g.write32(start, kNowhere);
        cost(c, 3);
        return !cut_point(c, back);
    };

    if (!ask(13, fn::get_screen_width_512_float_003526F0, 0x0015E4F4u)) return true;
    const std::uint64_t screen = word(g.read32(from_gp(c, gp_::puntero_contexto_grafico)));
    cost(c, 5);
    if (less_or_equal(c, Guest::from_int(g.read32(width_at)), Float{c.f[0]})) {
        if (!ask(2, fn::video_mode_screen_height_003526C0, 0x0015E59Cu)) return true;  // nadie usa lo que contesta
        c.r[v0].d[0] = screen;
        cost(c, 2);
        if (cut_point(c, 0x0015E50Cu)) return true;
    } else {
        cost(c, 1);
    }
    screen_height = word(g.read32(screen + kScreenHeight));
    screen_width = word(g.read32(screen + kScreenWidth));
    cost(c, 3);
    if (sets_lens != 0u) {
        if (!place(0x0015E5B0u)) return true;
        if (!ask(4, g.read32(g.read32(self + camara::tabla_virtual) + kApplyLensMethod), 0x0015E5C0u, self)) return true;
        leave_in_v1(c, word(g.read32(rectangle + kX)));
        cost(c, 2);
        if (cut_point(c, 0x0015E51Cu)) return true;
    } else {
        cost(c, 1);
    }
    li(c, v1, g.read32(rectangle + kX));
    if (!trim(rectangle + kX, u32(width_at), screen_width, 2, 6, 0x0015E524u, 0x0015E53Cu)) return true;
    li(c, a0, rectangle + kHeight);  // la traduccion los busca ahi
    li(c, a1, rectangle + kY);
    if (!trim(rectangle + kY, rectangle + kHeight, screen_height, 4, 7, 0x0015E54Cu, 0x0015E568u)) return true;
    if (!hide_if_empty(rectangle + kX, u32(width_at), 0x0015E574u)) return true;
    if (!hide_if_empty(rectangle + kY, rectangle + kHeight, 0x0015E580u)) return true;
    if (!place(0x0015E58Cu)) return true;
    cost(c, 9);
    return kFrame.close(c);
}

// camera_build_view_0031A3D0(a0 = camara): la matriz de la vista desde camara::ojo y camara::angulos: mueve el mundo al reves que la camara y despues lo gira al reves.
// MOD-HOOK: la vista de las camaras que se manejan por angulos (los menus): las de la pelea y las animadas usan camera_rig_look_at_001597F0.
bool camera_build_view_0031A3D0(Cpu &c, std::uint32_t depth) {
    constexpr OriginalFrame kFrame{128u, 0u, 1u};
    constexpr std::uint32_t kAngles = 32u, kTurn = 48u, kPlace = 112u;  // en la pila
    constexpr std::uint32_t kY = 4u, kZ = 8u, kW = 12u;
    Guest g{&c, depth};
    std::uint64_t &self = c.r[s0].d[0];
    const std::uint32_t frame = kFrame.open(c);
    self = c.r[a0].d[0];
    const auto ask = [&](int cycles, std::uint32_t target, std::uint32_t back, auto... values) {  // false = no volvio
        cost(c, cycles);
        return call_game(c, depth, target, back, values...);
    };
    const auto reversed = [&](std::uint32_t field, std::uint32_t to) {
        for (const std::uint32_t axis : {0u, kY, kZ}) g.write_float(to + axis, negated(g.read_float(self + field + axis)));
        g.write32(to + kW, g.read32(self + field + kW));
    };

    if (!ask(5, fn::mat4_set_identity_00322CE0, 0x0031A3E4u, self)) return true;
    reversed(camara::ojo, frame + kPlace);
    reversed(camara::angulos, frame + kAngles);
    g.copy128(frame + kPlace, self + camara::vista + matriz_de_nodo::traslacion, v0);
    if (!ask(26, fn::mat4_set_identity_00322CE0, 0x0031A44Cu, frame + kTurn)) return true;
    if (!ask(3, fn::mat4_build_from_angles_b_00322810, 0x0031A458u, frame + kTurn, frame + kAngles)) return true;
    if (!ask(3, fn::mat4_multiply_in_place_003226E0, 0x0031A464u, self, c.r[v0].d[0])) return true;
    cost(c, 4);
    return kFrame.close(c);
}

// ---- La camara de la sombra y la de la pelea ----

// camera_build_projection_and_copy_matrix_00274EF0(a0 = camara_compuesta): lo mismo para la camara que dibuja la sombra de cada luchador, que ademas guarda su matriz de proyeccion.
bool camera_build_projection_and_copy_matrix_00274EF0(Cpu &c, std::uint32_t depth) {
    constexpr OriginalFrame kFrame{288u, 32u, 7u};
    constexpr std::uint32_t kLastArgument = 0u, kOldF20 = 16u, kMatrix = 160u, kMatrixCopy = 224u;  // en la pila
    Guest g{&c, depth};
    std::uint64_t &self = c.r[s0].d[0], &height = c.r[s1].d[0], &width = c.r[s2].d[0], &top = c.r[s3].d[0], &left = c.r[s4].d[0], &screen_height = c.r[s5].d[0], &screen_width = c.r[s6].d[0];
    const std::uint32_t view = argument(c, 0), frame = kFrame.open(c), screen = g.read32(from_gp(c, gp_::puntero_contexto_grafico));
    g.write32(frame + kOldF20, c.f[20]);
    self = c.r[a0].d[0];
    left = word(g.read32(view + vista_camara::vista_x));
    top = word(g.read32(view + vista_camara::vista_y));
    width = word(g.read32(view + vista_camara::vista_ancho));
    height = word(g.read32(view + vista_camara::vista_alto));
    screen_width = word(g.read32(screen + kScreenWidth));
    screen_height = word(g.read32(screen + kScreenHeight));
    c.f[20] = g.read32(view + vista_camara::angulo_vision);
    if (!focal_distance(c, depth, u32(width), 20, 0x00274F40u, 0x00274F6Cu)) return true;

    const auto center = [](std::uint64_t start, std::uint64_t screen_size, std::uint64_t size) { return Guest::from_int(u32(start) + kDrawCenter - u32(i32(u32(screen_size) - u32(size)) >> 1)); };
    const Float wide = Guest::from_int(u32(width)), scale_y = g.div(wide, Guest::from_int(u32(height))), scale_x = g.div(wide, wide);
    g.write_float(frame + kLastArgument, kFarPlane);
    cost(c, 40);
    if (!call_game(c, depth, g.read32(g.read32(self + vista_camara::tabla_virtual) + kSetLensMethod), 0x0027500Cu, self, Float{c.f[20]}, scale_x, scale_y, center(left, screen_width, width),
                   center(top, screen_height, height), kOne, kDeepest, kNearPlane)) return true;
    cost(c, 11);
    if (!call_game(c, depth, fn::mat4_from_six_floats_0031A480, 0x00275038u, frame + kMatrix, Float{c.f[20]}, Guest::from_int(u32(width)), Guest::from_int(u32(height)), kNearPlane, kFarPlane)) return true;
    cost(c, 2);
    if (!call_game(c, depth, fn::mat4_set_identity_00322CE0, 0x00275040u, frame + kMatrixCopy)) return true;
    copy_matrix(g, frame + kMatrix, frame + kMatrixCopy);
    copy_matrix(g, frame + kMatrixCopy, self + vista_camara::matriz_proyeccion);
    c.f[20] = g.read32(frame + kOldF20);
    cost(c, 29);
    return kFrame.close(c);
}

// object_resolve_via_table_and_build_matrices_002750C0(a0 = camara_compuesta, a1 = lista de dibujo): la sombra de un luchador (docs/CAPA2_HUECOS_Y_PARSERS.md): dibuja su silueta en una esquina del bufer
// que todavia no se muestra y la copia a su textura (kTexture), con la que despues se dibuja el escenario. Deja tambien la matriz que lleva un punto del mundo a su lugar en esa textura (de 0 a 1).
// Apagada no hace nada.
// MOD-HOOK: la sombra de los luchadores: kIsOn la prende (sin ella, no hay sombra), kTexture es la silueta y camara_compuesta::matriz_segunda dice donde cae.
bool object_resolve_via_table_and_build_matrices_002750C0(Cpu &c, std::uint32_t depth) {
    constexpr OriginalFrame kFrame{368u, 64u, 2u};
    constexpr std::uint32_t kWorldToScreen = 112u, kWorldToTexture = 176u, kCopy = 240u, kHalfPlace = 304u;  // en la pila: las cuatro matrices; al principio, los argumentos que no entran en los registros
    constexpr std::uint32_t kIsOn = 228u, kOwnList = 236u, kTexture = 1036u, kSecondPacket = 1024u;           // en la camara: u8; lista de dibujo propia, si tiene; textura; otro paquete para la placa
    constexpr std::uint32_t kPacketTable = 8u, kSendMethod = 16u;                                             // en un paquete
    constexpr std::uint32_t kShownBuffer = 40u;                                                               // en el gestor de pantalla: cual de los dos buferes se esta mostrando
    constexpr std::uint32_t kBufferImage = 48u, kFormat = 52u, kBufferWidth = 56u;                            // en un bufer
    constexpr std::uint32_t kAddress = 12u, kTextureWidth = 8u;                                               // en una imagen, en palabras; en la textura
    constexpr Float kHalf{f32(0.5f)};
    Guest g{&c, depth};
    std::uint64_t &list = c.r[s0].d[0], &self = c.r[s1].d[0];
    const std::uint32_t frame = kFrame.open(c);
    self = c.r[a0].d[0];
    list = c.r[a1].d[0];
    const auto ask = [&](int cycles, std::uint32_t target, std::uint32_t back, auto... values) {  // false = no volvio
        cost(c, cycles);
        return call_game(c, depth, target, back, values...);
    };
    const auto send = [&](std::uint32_t packet, std::uint32_t back) { return ask(5, g.read32(g.read32(self + packet + kPacketTable) + kSendMethod), back, u32(self) + packet, list); };
    const auto blocks = [&](std::uint32_t size) {  // de a 64, como los cuenta la placa
        if (i32(size) < 0) cost(c, 2);
        return u32(i32(size) / 64);
    };

    leave_in_v1(c, g.read8(self + kIsOn));
    cost(c, 8);
    if (g.read8(self + kIsOn) != 0u) {
        const std::uint32_t own_list = g.read32(self + kOwnList);
        cost(c, 3);
        if (own_list != 0u) {
            list = word(own_list);
            cost(c, 1);
        }
        if (!ask(3, fn::scene_draw_children_with_combined_matrix_003178A0, 0x002750FCu, self, list)) return true;

        const std::uint32_t shown = g.read32(g.read32(from_gp(c, gp_::puntero_gestor_de_pantalla)) + kShownBuffer), buffers = g.read32(from_gp(c, gp_::puntero_buferes_triples_pantalla));
        const std::uint32_t other = g.read32(buffers + 4u * (shown ^ 1u)), texture = g.read32(g.read32(self + kTexture)), format = g.read32(other + kFormat);
        const std::uint32_t area = u32(self) + vista_camara::vista_x;
        const std::uint32_t from = blocks(g.read32(g.read32(other + kBufferImage) + kAddress) & ~0x7FFu), from_width = blocks(g.read32(other + kBufferWidth));
        const std::uint32_t to = u32(i32(g.read32(g.read32(texture) + kAddress)) >> 6), to_width = blocks(g.read32(texture + kTextureWidth));
        st64(frame, word(area));
        if (!ask(31, fn::gs_packet_set_vram_copy_registers_00327C40, 0x00275190u, u32(self) + camara_compuesta::paquete_grafico, from, from_width, format, area, to, to_width, format)) return true;
        if (!send(camara_compuesta::paquete_grafico, 0x002751A4u)) return true;
        if (!send(kSecondPacket, 0x002751B8u)) return true;

        // De la pantalla, que con esta proyeccion va de -0,5 a 0,5, a la textura, que va de 0 a 1. Las dos ultimas filas van en la pila: solo entran ocho valores en los registros.
        const Float last_values[8] = {kZero, kZero, kOne, kZero, kHalf, kHalf, kZero, kOne};
        for (std::uint32_t i = 0u; i < 8u; ++i) g.write_float(frame + 8u * i, last_values[i]);
        if (!ask(20, fn::set_matrix_from_sixteen_floats_00322D30, 0x00275208u, frame + kHalfPlace, kOne, kZero, kZero, kZero, kZero, kOne, kZero, kZero)) return true;
        if (!ask(4, fn::mat4_multiply_00322740, 0x00275218u, frame + kWorldToScreen, self, u32(self) + camara_compuesta::matriz_proyeccion)) return true;
        if (!ask(4, fn::mat4_multiply_00322740, 0x00275228u, frame + kWorldToTexture, frame + kWorldToScreen, frame + kHalfPlace)) return true;
        if (!ask(2, fn::mat4_set_identity_00322CE0, 0x00275230u, frame + kCopy)) return true;
        copy_matrix(g, frame + kWorldToTexture, frame + kCopy);
        copy_matrix(g, frame + kCopy, self + camara_compuesta::matriz_segunda);
        cost(c, 18);
    }
    cost(c, 5);
    return kFrame.close(c);
}

// construct_4caf38_00289950(a0 = camara_pelea): una camara de la pelea vacia: sin angulos, con todos los puntos en el origen, y que acepta primeros planos. Devuelve a0.
bool construct_4caf38_00289950(Cpu &c) {
    constexpr std::uint32_t kTable = 292u, kCameraTable = dato::tv_camara_pelea, kAngleTable = dato::tv_angulo;
    constexpr std::uint32_t kCollisionPoint = 176u, kPoint208 = 208u;  // uno esta en el registro del choque con el escenario; el otro no se sabe que es
    constexpr std::uint32_t kAcceptsCloseups = 289u;                   // u8
    Guest g{&c};
    const std::uint32_t camera = argument(c, 0);
    g.write32(camera + kTable, kCameraTable);
    g.write32(camera + camara_pelea::interpolador_guinada, 0u);
    g.write32(camera + camara_pelea::tabla_virtual_interpolador_a, kAngleTable);
    g.write32(camera + camara_pelea::interpolador_b, 0u);
    g.write32(camera + camara_pelea::tabla_virtual_interpolador_b, kAngleTable);
    for (const std::uint32_t point : {camara_pelea::posicion_previa_a_x, camara_pelea::posicion_previa_b, kCollisionPoint, kPoint208, camara_pelea::ojo, camara_pelea::objetivo, camara_pelea::ojo_anterior})
        write_origin(g, camera + point);
    g.write8(camera + camara_pelea::la_mueve_otro, 0u);
    g.write8(camera + kAcceptsCloseups, 1u);
    leave_in_v1(c, 1u);
    cost(c, 95);
    return return_self(c);
}
}  // namespace clean
