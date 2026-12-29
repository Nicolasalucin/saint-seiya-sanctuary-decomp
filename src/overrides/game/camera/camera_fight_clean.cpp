// camera: la camara de la pelea, las funciones que no pueden ser corrutinas, en C++ comun (etapa 4). Lo incluye overrides_clean.cpp, despues
// de fighter_clean.cpp. Las dos que si pueden (cambiar de modo a mano) estan en camera_fight_tasks.cpp.
//
// El camino en cada cuadro: fight_camera_update llama a la funcion del modo (camara_pelea::modo), que deja el ojo y el objetivo; despues se los separa si estan
// encimados, se los saca del escenario, se les suma el temblor y se los entrega al controlador de la camara. fight_camera_follow_pair y
// fight_camera_follow_single eligen a quien seguir; compute_eye_target_pair y compute_single_eye_target dicen donde querrian estar el ojo y el objetivo, y la
// funcion del modo se acerca a ese lugar de a poco.
//
// En este juego Y crece hacia abajo: un punto con menos Y esta mas alto.
//
// Sus puntos de retorno no estan en config/overrides.txt: lo que sobrevive a una llamada va en los registros y la pila del original (ver "Funciones que
// llaman a otras sin ser corrutinas" en fighter_clean.cpp).
// Comprobacion: python tools/re/etapa4_check.py 2896C0 289550 287B50 2883E0 2873A0 288000 288C00 2897B0 287CF0 288B20 2897F0 2884B0 2886C0 2888E0 284EF0 285340 2860B0 284BA0 3C1280 3C0A30 289400 285470 288F70 3C1150

namespace clean {

// ---- Ayudantes ----

// Campos de camara_pelea que cada modo usa para otra cosa: estos son los del modo de la pelea.
constexpr std::uint32_t kEyeSpeed = 24u, kTargetSpeed = 28u;        // que parte de lo que falta recorren por cuadro
constexpr std::uint32_t kFirstBefore = 32u, kSecondBefore = 44u;    // donde estaba cada luchador en el cuadro anterior: dos vectores de 12 bytes
constexpr std::uint32_t kSide = 56u;                                // cual se ve a la izquierda: 0 el primero, 1 el segundo; 0xFFFF todavia no se miro
// Y este, el de los planos de la entrada, el medidor lleno y el Big Bang Attack.
constexpr std::uint32_t kShotClock = 68u;                           // cuadros que lleva el plano

void write_point(Guest &g, std::uint32_t at, Float x, Float y, Float z) {  // con 1 en el cuarto valor
    g.write_float(at, x);
    g.write_float(at + 4u, y);
    g.write_float(at + 8u, z);
    g.write_float(at + 12u, kOne);
}
std::uint32_t from_gp(const Cpu &c, std::uint32_t distance) { return reg(c, gp) - distance; }  // un dato fijo de los que el juego direcciona desde gp
void write_origin(Guest &g, std::uint32_t at) { write_point(g, at, kZero, kZero, kZero); }

// base - x * y, encadenado en el acumulador como en Guest::mul_add.
Float subtract_product(Cpu &c, Float base, Float x, Float y) {
    c.facc = fp::ee::add(c.fcr31, 0u, base.bits);
    return Float{fp::ee::msub(c.fcr31, c.facc, x.bits, y.bits)};
}

// La suma y la resta de puntos que usa la camara para acercarse (y el escenario, para el centro de lo que toco): x, y, z y un 1. Lee los dos puntos antes de escribir: el resultado
// puede ir encima de uno.
bool leave_point(Cpu &c, Float x, Float y, Float z) {
    Guest g{&c};
    write_point(g, argument(c, 0), x, y, z);
    leave_in_v1(c, word(kOne.bits));
    leave_in_f0(c, x);
    cost(c, 15);
    return return_nothing(c);
}
// add_vec3_set_w_one_00285F60(a0 = resultado, a1, a2): a1 + a2.
bool add_vec3_set_w_one_00285F60(Cpu &c) {
    Guest g{&c};
    const std::uint32_t base = argument(c, 1), added = argument(c, 2);
    const Float x = g.add(g.read_float(base), g.read_float(added)), y = g.add(g.read_float(base + 4u), g.read_float(added + 4u));
    return leave_point(c, x, y, g.add(g.read_float(base + 8u), g.read_float(added + 8u)));
}
// subtract_vec3_set_w_one_00285FA0(a0 = resultado, a1, a2): a1 - a2.
bool subtract_vec3_set_w_one_00285FA0(Cpu &c) {
    Guest g{&c};
    const std::uint32_t base = argument(c, 1), taken = argument(c, 2);
    const Float x = g.sub(g.read_float(base), g.read_float(taken)), y = g.sub(g.read_float(base + 4u), g.read_float(taken + 4u));
    return leave_point(c, x, y, g.sub(g.read_float(base + 8u), g.read_float(taken + 8u)));
}

// ---- Cada cuadro ----

// fight_camera_dispatch_mode_00289550(a0 = camara_pelea): llama a la funcion del modo. Los modos 0 y 7 y los que no existen dejan la camara quieta. Despues, si el ojo
// y el objetivo coinciden en x o en z, los separa apenas: sin eso no habria hacia donde mirar.
// Tabla de saltos fijada aca: dato::tabla_modos_camara_pelea (0x46F3C0, 11 entradas). Cambiar la tabla ya no cambia nada.
// MOD-HOOK: un modo de camara nuevo va en este switch: su funcion recibe la camara y deja camara_pelea::ojo y camara_pelea::objetivo.
bool fight_camera_dispatch_mode_00289550(Cpu &c, std::uint32_t depth) {
    constexpr OriginalFrame kFrame{32u, 0u, 1u};
    constexpr std::uint32_t kModes = 11u;
    constexpr Float kTooClose{f32(0.001f)};
    Guest g{&c, depth};
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t camera = u32(self), mode = g.read16(camera + camara_pelea::modo);
    kFrame.open(c);
    c.r[s0].d[0] = self;
    cost(c, 7);
    if (mode < kModes) {
        cost(c, 7);
        std::uint32_t target = 0u, back = 0u;
        switch (mode) {
        case modo_camara::vuelve_al_seguimiento: target = fn::fight_camera_mode_01_wait_003C09A0, back = 0x00289590u; break;
        case modo_camara::entrada_un_equipo: target = fn::fight_camera_mode_02_002884B0, back = 0x002895A0u; break;
        case modo_camara::un_luchador: target = fn::fight_camera_mode_03_single_00287D60, back = 0x002895B0u; break;
        case modo_camara::pelea: target = fn::fight_camera_mode_04_pair_002868F0, back = 0x002895C0u; break;
        case modo_camara::orbita: target = fn::fight_camera_mode_05_002860B0, back = 0x002895D0u; break;
        case modo_camara::big_bang_attack: target = fn::fight_camera_mode_06_bba_00285470, back = 0x002895E0u; break;
        case modo_camara::medidor_lleno: target = fn::fight_camera_mode_08_gauge_full_00284EF0, back = 0x002895F0u; break;
        case modo_camara::primer_plano: target = fn::fight_camera_mode_09_closeup_003C0A30, back = 0x00289600u; break;
        case modo_camara::plano_fijo_espalda: target = fn::fight_camera_mode_10_00284BA0, back = 0x00289610u; break;
        default: break;
        }
        if (target != 0u) {
            cost(c, 2);
            if (!call_game(c, depth, target, back, self)) return true;
            // El primero de la tabla se ahorra un ciclo y el ultimo no salta.
            cost(c, mode == modo_camara::plano_fijo_espalda ? 0 : mode == modo_camara::vuelve_al_seguimiento ? 1 : 2);
        }
    }
    cost(c, 1);
    // Mide un eje. false = no volvio.
    const auto gap = [&](std::uint32_t axis, std::uint32_t back) {
        const Float eye = g.read_float(camera + camara_pelea::ojo + axis), target = g.read_float(camera + camara_pelea::objetivo + axis);
        return call_game(c, depth, fn::libm_fabsf_0011CF48, back, g.sub(eye, target));
    };
    const auto spread = [&](std::uint32_t axis) {
        const std::uint32_t eye = camera + camara_pelea::ojo + axis, target = camera + camara_pelea::objetivo + axis;
        g.write_float(eye, g.sub(g.read_float(eye), kTooClose));
        const Float moved = g.add(g.read_float(target), kTooClose);
        leave_in_f0(c, moved);
        g.write_float(target, moved);
        cost(c, 7);
    };
    cost(c, 3);
    if (!gap(0u, 0x00289620u)) return true;
    cost(c, 7);
    if (less(c, Float{c.f[0]}, kTooClose)) {
        spread(0u);
        if (cut_point(c, 0x0028963Cu)) return true;
    }
    cost(c, 4);
    if (!gap(8u, 0x0028964Cu)) return true;
    leave_in_v1(c, word(kTooClose.bits));
    cost(c, 7);
    if (less(c, Float{c.f[0]}, kTooClose)) {
        spread(8u);
        if (cut_point(c, 0x00289668u)) return true;
    }
    cost(c, 5);
    return kFrame.close(c);
}

// fight_camera_commit_00288C00(a0 = camara_pelea): suma el temblor a la altura del ojo y del objetivo y los entrega al controlador de la camara. El temblor cambia de
// signo en cada cuadro del juego (nunca de costado) y pierde temblor_caida de su tamanio por cuadro; con 0,1 o menos se apaga. Con el tiempo detenido no hay temblor.
// MOD-HOOK: aplica el temblor: suma +-amplitud (alterna por fotograma) a la Y de ojo y objetivo; amplitud -= amplitud*caida*dt; <= 0,1 se apaga.
// MOD-HOOK: despues entrega ojo y objetivo al controlador de camara del combate.
bool fight_camera_commit_00288C00(Cpu &c, std::uint32_t depth) {
    constexpr OriginalFrame kFrame{96u, 0u, 3u};
    constexpr std::uint32_t kTarget = 64u, kEye = 80u, kY = 4u;
    constexpr std::uint32_t kFrameNumber = 36u;  // de juego: cuenta los cuadros
    constexpr Float kStopsAt{f32(0.1f)};
    Guest g{&c, depth};
    std::uint64_t &target_y = c.r[s0].d[0], &eye_y = c.r[s1].d[0], &self = c.r[s2].d[0];
    const std::uint32_t camera = argument(c, 0), frame = kFrame.open(c);
    self = c.r[a0].d[0];
    eye_y = word(frame + kEye + kY);
    target_y = word(frame + kTarget + kY);
    g.copy128(camera + camara_pelea::ojo, frame + kEye, v1);
    g.copy128(camera + camara_pelea::objetivo, frame + kTarget, v0);
    cost(c, 16);
    if (!equal(c, kZero, g.read_float(camera + camara_pelea::dt))) {
        cost(c, 8);
        if (less_or_equal(c, g.read_float(camera + camara_pelea::temblor), kStopsAt)) {
            g.write_float(camera + camara_pelea::temblor, kZero);
            cost(c, 1);
        } else {
            cost(c, 2);
            if (!call_game(c, depth, fn::get_game_001363C0, 0x00288C98u)) return true;
            const bool odd = (g.read32(c.r[v0].d[0] + kFrameNumber) & 1u) != 0u;
            const Float size = g.read_float(camera + camara_pelea::temblor), y = g.read_float(target_y), decay = g.read_float(camera + camara_pelea::temblor_caida);
            const Float offset = g.mul(size, Guest::from_int(odd ? 1u : 0xFFFFFFFFu));
            g.write_float(target_y, g.add(y, offset));
            const Float lost = g.mul(size, decay);
            g.write_float(eye_y, g.add(g.read_float(eye_y), offset));
            const Float left = subtract_product(c, size, g.read_float(camera + camara_pelea::dt), lost);
            g.write_float(camera + camara_pelea::temblor, left);
            cost(c, 25);
            if (less(c, left, kZero)) {
                g.write_float(camera + camara_pelea::temblor, kZero);
                cost(c, 2);
            }
            if (cut_point(c, 0x00288C64u)) return true;
        }
    }
    const std::uint32_t rig = g.read32(current_combat(c) + combate::camara) + camara::controlador;
    g.copy128(frame + kEye, rig + controlador_camara::ojo, v1);
    g.copy128(frame + kTarget, rig + controlador_camara::objetivo, v0);
    g.write_float(rig + controlador_camara::giro, kZero);
    cost(c, 9);
    if (!call_game(c, depth, fn::camera_rig_look_at_001597F0, 0x00288C88u, rig)) return true;
    cost(c, 7);
    return kFrame.close(c);
}

// fight_camera_commit_still_002897B0(a0 = camara_pelea): entrega el ojo y el objetivo al controlador tal como estan, sin temblor. La usan la entrada y la pose del ganador.
bool fight_camera_commit_still_002897B0(Cpu &c, std::uint32_t depth) {
    constexpr OriginalFrame kFrame{16u, 0u, 0u};
    Guest g{&c, depth};
    const std::uint32_t camera = argument(c, 0);
    kFrame.open(c);
    const std::uint32_t rig = g.read32(current_combat(c) + combate::camara) + camara::controlador;
    g.copy128(camera + camara_pelea::ojo, rig + controlador_camara::ojo, v0);
    g.copy128(camera + camara_pelea::objetivo, rig + controlador_camara::objetivo, v0);
    g.write_float(rig + controlador_camara::giro, kZero);
    cost(c, 11);
    if (!call_game(c, depth, fn::camera_rig_look_at_001597F0, 0x002897DCu, rig)) return true;
    cost(c, 3);
    return kFrame.close(c);
}

// fight_camera_update_002896C0(a0 = camara_pelea, f12 = cuadros que pasaron): un cuadro de la camara. Con camara_pelea::la_mueve_otro prendido (combate+832; lo prende el
// final de la pelea para la pose del ganador) solo corre el reloj: ni modo, ni choque con el escenario, ni entrega.
// MOD-HOOK: el orden de un cuadro de la camara de pelea: modo, distancia minima, escenario, temblor y entrega, y esconder lo que tapa la vista. Un ajuste propio del ojo o
// MOD-HOOK: del objetivo va entre fight_camera_avoid_stage_00288D40 y fight_camera_commit_00288C00.
bool fight_camera_update_002896C0(Cpu &c, std::uint32_t depth) {
    constexpr OriginalFrame kFrame{32u, 0u, 1u};
    constexpr std::uint32_t kStageTrembles = 488u;  // de la tarea del escenario: el piso tiembla sin parar
    constexpr Float kLeastDistance{f32(35.0f)}, kTremor{f32(0.3f)}, kTremorDecay{f32(0.1f)};
    Guest g{&c, depth};
    std::uint64_t &self = c.r[s0].d[0];
    const std::uint32_t camera = argument(c, 0);
    kFrame.open(c);
    self = c.r[a0].d[0];
    g.write_float(camera + camara_pelea::dt, Float{c.f[12]});
    const Float game_speed = g.read_float(dato::escala_tiempo_del_juego);
    leave_in_f0(c, game_speed);
    leave_in_v1(c, dato::escala_tiempo_del_juego & 0xFFFF0000u);
    cost(c, 10);
    if (!equal(c, kZero, game_speed)) {
        const bool driven_by_other = g.read8(camera + camara_pelea::la_mueve_otro) != 0u;
        cost(c, 3);
        if (driven_by_other) {
            cost(c, 1);
        } else {
            cost(c, 2);
            if (!call_game(c, depth, fn::fight_camera_dispatch_mode_00289550, 0x00289744u, self)) return true;
            const bool keeps_distance = g.read8(camera + camara_pelea::bandera_recien_iniciada) != 0u;
            cost(c, 3);
            if (keeps_distance) {
                cost(c, 6);
                if (!call_game(c, depth, fn::push_apart_00146250, 0x00289768u, camera + camara_pelea::ojo, camera + camara_pelea::objetivo, kLeastDistance, kZero)) return true;
            }
            cost(c, 2);
            if (!call_game(c, depth, fn::fight_camera_avoid_stage_00288D40, 0x00289770u, self)) return true;
            cost(c, 2);
            if (!call_game(c, depth, fn::fight_camera_set_team_fighter_codes_00286680, 0x00289778u, self)) return true;
            g.copy128(camera + camara_pelea::ojo, camera + camara_pelea::ojo_anterior, v0);
            cost(c, 4);
            if (!call_game(c, depth, fn::fight_camera_commit_00288C00, 0x00289788u, self)) return true;
            cost(c, 2);
            if (!call_game(c, depth, fn::fight_camera_fade_blockers_00288F70, 0x00289790u, self)) return true;
            leave_in_v1(c, word(current_combat(c)));
            cost(c, 2);
            if (cut_point(c, 0x002896F8u)) return true;
        }
        const std::uint32_t stage = g.read32(current_combat(c) + combate::escenario);
        leave_in_v1(c, word(stage));
        cost(c, 3);
        if (stage != 0u) {
            const std::uint32_t trembles = g.read8(stage + kStageTrembles);
            leave_in_v1(c, trembles);
            cost(c, 3);
            if (trembles != 0u) {
                g.write_float(camera + camara_pelea::temblor, kTremor);
                g.write_float(camera + camara_pelea::temblor_caida, kTremorDecay);
                leave_in_v1(c, word(kTremorDecay.bits));
                cost(c, 6);
            }
        }
        const Float clock = g.add(g.read_float(camera + camara_pelea::reloj_modo), g.read_float(camera + camara_pelea::dt));
        leave_in_f0(c, clock);
        g.write_float(camera + camara_pelea::reloj_modo, clock);
        cost(c, 5);
    }
    cost(c, 4);
    return kFrame.close(c);
}

// ---- El escenario ----

// fight_camera_avoid_stage_00288D40(a0 = camara_pelea): que la camara no atraviese el escenario. Recorre el camino del ojo desde el cuadro anterior: si choca, el ojo queda
// donde lo dejo el choque; y si ahi hay piso, lo pone kAboveFloor mas arriba. Siempre borra antes el registro del choque.
// Solo con camara_pelea::bandera_recien_iniciada en 1. El modo de la pelea la apaga en cada cuadro: ahi la camara no choca con nada.
// MOD-HOOK: choque de la camara con el escenario: kEyeRadius, a que distancia de una pared para; kFloorReach, desde cuan arriba del ojo se busca el piso; kAboveFloor, a que
// MOD-HOOK: altura del piso queda. Para que choque tambien en la pelea, no apagar la bandera en fight_camera_mode_04_pair_002868F0.
bool fight_camera_avoid_stage_00288D40(Cpu &c, std::uint32_t depth) {
    constexpr OriginalFrame kFrame{144u, 0u, 3u};
    constexpr Float kEyeRadius{f32(5.0f)}, kSecondReach{f32(2.0f)}, kFloorReach{f32(10.0f)}, kAboveFloor{f32(5.0f)};
    constexpr std::uint32_t kFloor = 80u, kStopped = 96u, kBefore = 112u, kNow = 128u, kY = 4u;  // en la pila; kBefore y kNow son el camino que se recorre
    // El registro del choque, dentro de camara_pelea: cuantos triangulos toco, cuantos de cada clase, dos datos del ultimo de las clases 2 y 5, su normal y otra cuenta.
    constexpr std::uint32_t kRecord = 144u, kTouched = 0u, kFirstCounts = 7u, kKindCounts = 7u, kKinds = 14u, kKind2Data = 21u, kKind5Data = 22u, kNormal = 32u, kKind4Count = 48u;
    constexpr std::uint32_t kNoData = 0xFFu;
    Guest g{&c, depth};
    std::uint64_t &now = c.r[s0].d[0], &stage = c.r[s1].d[0], &self = c.r[s2].d[0];
    const std::uint32_t camera = argument(c, 0), record = camera + kRecord, frame = kFrame.open(c);
    self = c.r[a0].d[0];
    for (std::uint32_t i = 0u; i < kFirstCounts; ++i) g.write8(record + kTouched + i, 0u);
    cost(c, 14);
    for (std::uint32_t kind = 0u; kind < kKinds;) {
        for (const std::uint32_t end = kind + 7u; kind < end; ++kind) g.write8(record + kKindCounts + kind, 0u);
        cost(c, 32);
        leave_in_v1(c, kind);  // por donde va: lo mira la traduccion despues del corte
        if (kind < kKinds && cut_point(c, 0x00288D78u)) return true;
    }
    g.write8(record + kKind2Data, kNoData);
    g.write8(record + kKind5Data, kNoData);
    write_origin(g, frame + 64u);
    g.copy128(frame + 64u, record + kNormal, v1);
    g.write16(record + kKind4Count, 0u);
    const std::uint32_t collides = g.read8(camera + camara_pelea::bandera_recien_iniciada);
    leave_in_v1(c, collides);
    leave_in_f0(c, kOne);
    cost(c, 16);
    if (collides == 0u) {
        cost(c, 6);
        return kFrame.close(c);
    }
    g.copy128(camera + camara_pelea::ojo_anterior, frame + kBefore, a0);
    g.copy128(camera + camara_pelea::ojo, frame + kNow, a0);
    now = word(frame + kNow);
    stage = word(g.read32(current_combat(c) + combate::escenario));
    cost(c, 29);
    if (stage != 0u) {
        write_origin(g, frame + kStopped);
        cost(c, 15);
        if (!call_game(c, depth, fn::stage_grid_sweep_movement_resolve_collisions_002AD070, 0x00288EE8u, stage, record, 1, frame + kBefore, frame + kStopped, kEyeRadius, kSecondReach))
            return true;
        cost(c, 2);
        if (c.r[v0].d[0] != 0u) {
            g.copy128(frame + kStopped, frame + kNow, v0);
            cost(c, 3);
            if (cut_point(c, 0x00288EF0u)) return true;
        }
        write_origin(g, frame + kFloor);
        cost(c, 11);
        if (!call_game(c, depth, fn::stage_grid_find_nearest_vertical_surface_hit_002AD810, 0x00288F1Cu, stage, frame + kNow, frame + kFloor, kFloorReach)) return true;
        cost(c, 2);
        if (c.r[v0].d[0] != 0u) {
            const Float height = g.sub(g.read_float(frame + kFloor + kY), kAboveFloor);
            leave_in_f0(c, height);
            g.write_float(frame + kNow + kY, height);
            cost(c, 6);
        }
    }
    g.copy128(frame + kNow, camera + camara_pelea::ojo, v1);
    cost(c, 9);
    return kFrame.close(c);
}

// ---- Lo que tapa la vista ----

// Vuelve transparentes las piezas del escenario que quedan entre la camara y los luchadores, y opacas las que ya no. Los registros s0-s8 y f20-f23 y los lugares de la pila son los del
// original: si una llamada no vuelve, la traduccion sigue desde ahi.
// MOD-HOOK: lo que se vuelve transparente si tapa: dato::escenario_opacidad_si_tapa, cuanto se ve (0,3); dato::escenario_opacidad_rapidez, que parte de lo que falta cambia por cuadro (0,4);
// MOD-HOOK: kVeryNear, a que parte de la distancia del luchador mas cercano la pieza desaparece del todo; kOpaqueFrom, desde que opacidad vuelve a dibujarse como opaca. keeps_solid: que clases
// MOD-HOOK: de pieza no se vuelven transparentes por tapar.
struct BlockerFade {
    static constexpr OriginalFrame kFrame{384u, 16u, 8u, true};
    static constexpr Float kFarthest{0x7F7FFFFFu}, kVeryNear{f32(2.0f)}, kOpaqueFrom{f32(0.9f)};  // kVeryNear divide: la mitad
    static constexpr std::uint32_t kTeams = 2u, kTeamBytes = 132u, kSlots = 16u, kCountedIds = 29u;  // solo cuentan los luchadores con un id menor (el grupo 0 de character_group)
    static constexpr std::uint32_t kY = 4u, kZ = 8u, kW = 12u, kNodePosition = 48u;
    static constexpr std::uint32_t kOpaqueLayer = 116u, kClearLayer = 120u;  // del combate: en que lista se dibuja la pieza
    // De la pieza: su posicion y su tabla de metodos.
    static constexpr std::uint32_t kPiecePosition = 400u, kPieceMethods = 276u, kSolidMethod = 60u, kClearMethod = 56u, kSetColorMethod = 64u, kGetColorMethod = 68u;
    // En la pila del original: kView es Mat4; los demas, Vec4 (kStage, un puntero).
    static constexpr std::uint32_t kStage = 176u, kNewColor = 192u, kPieceTurned = 208u, kColor = 224u, kFighterTurned = 240u, kPieceSeen = 256u, kPiecePlace = 272u, kFighterSeen = 288u,
                                   kFighterPlace = 304u, kView = 320u;

    Cpu &c;
    std::uint32_t depth, stage, frame;
    Guest g{&c, depth};

    template <class... A> bool ask(int cycles, std::uint32_t target, std::uint32_t back, A... values) {  // false = no volvio
        cost(c, cycles);
        return call_game(c, depth, target, back, values...);
    }
    std::uint64_t answer() const { return c.r[v0].d[0]; }
    Float at(std::uint32_t place) const { return g.read_float(frame + place); }

    // Deja en f20 a que distancia (la z, vista desde la camara) esta el luchador mas cercano de los dos equipos.
    bool find_nearest_fighter() {
        std::uint64_t &slot = c.r[s4].d[0], &team = c.r[s7].d[0], &team_offset = c.r[s8].d[0];
        const std::uint32_t view = g.read32(current_combat(c) + combate::camara) + camara::vista;
        slot = word(view);
        if (!ask(3, fn::mat4_set_identity_00322CE0, 0x00288FC8u, frame + kView)) return false;
        for (std::uint32_t row = 0u; row < 64u; row += 16u) g.copy128(view + row, frame + kView + row, v1);
        c.f[20] = kFarthest.bits;
        for (const auto &[which, place] : {std::pair{s3, kFighterPlace + kY}, std::pair{s2, kFighterPlace + kZ}, std::pair{s1, kFighterPlace + kW},
                                           std::pair{s5, kFighterSeen + kY}, std::pair{s0, kFighterSeen + kZ}, std::pair{s6, kFighterSeen + kW}})
            c.r[which].d[0] = word(frame + place);  // la traduccion los busca ahi
        cost(c, 19);
        for (team = 0u; team < kTeams;) {
            team_offset = team * kTeamBytes;
            cost(c, 5);
            for (slot = 0u; slot < kSlots;) {
                if (!ask(5, fn::team_get_fighter_0028A510, 0x0028903Cu, current_combat(c) + u32(team_offset) + combate::equipos, slot)) return false;
                cost(c, 2);
                if (answer() != 0u && !look_at_fighter()) return false;
                ++slot;
                cost(c, 5);
                if (slot < kSlots && cut_point(c, 0x00289028u)) return false;
            }
            ++team;
            cost(c, 5);
            if (team < kTeams && cut_point(c, 0x00289014u)) return false;
        }
        return true;
    }
    bool look_at_fighter() {
        const std::uint64_t fighter = answer();
        const bool counts = g.read16(fighter + luchador::id_personaje) < kCountedIds;
        cost(c, counts ? 6 : 9);
        leave_in_v1(c, 0u);
        if (counts && cut_point(c, 0x00289070u)) return false;
        cost(c, 3);
        if (!counts) return true;
        write_origin(g, frame + kFighterPlace);
        g.copy128(g.read32(fighter + luchador::puntero_nodo) + kNodePosition, frame + kFighterPlace, v0);
        if (!ask(12, fn::vec4_transform_mat4_003239D0, 0x002890ACu, frame + kFighterTurned, frame + kFighterPlace, frame + kView)) return false;
        write_origin(g, frame + kFighterSeen);
        g.copy128(frame + kFighterTurned, frame + kFighterSeen, v1);
        const Float distance = at(kFighterSeen + kZ);
        leave_in_f0(c, distance);
        cost(c, 11);
        if (less(c, distance, Float{c.f[20]})) {
            c.f[20] = distance.bits;
            cost(c, 2);
        }
        return true;
    }

    // Las clases 2 y 3 de pieza no se vuelven transparentes por estar delante; igual desaparecen si quedan muy cerca.
    static bool keeps_solid(std::uint32_t kind) { return kind == 2u || kind == 3u; }

    // Una pieza. Con la bandera 4 prendida no se la toca: queda en la lista de las opacas.
    bool update_piece() {
        constexpr std::uint32_t kPieces = 316u, kNodeBytes = 112u, kNodeFlags = 98u, kKeepsLayer = 16u;  // del escenario y de la ficha de cada pieza
        const std::uint64_t index = c.r[s4].d[0];
        std::uint64_t &piece = c.r[s2].d[0], &in_front = c.r[s3].d[0];
        c.r[s0].d[0] = index;
        piece = word(g.read32(g.read32(stage + kPieces) + 4u * u32(index)));
        const auto method = [&](std::uint32_t which) { return g.read32(g.read32(piece + kPieceMethods) + which); };
        const auto put_in = [&](std::uint32_t layer, std::uint32_t back) { return ask(4, fn::select_001B8EE0, back, piece, g.read32(current_combat(c) + layer)); };

        if (!ask(9, fn::camera_get_element_208_at_480_002AEE60, 0x00289164u, stage, index)) return false;
        if (!ask(2, fn::test_flag_bit_2_at_offset_2_00283660, 0x0028916Cu, answer())) return false;
        cost(c, 2);
        if (answer() != 0u) {
            if (!put_in(kOpaqueLayer, 0x00289184u)) return false;
            cost(c, 1);
            return true;
        }

        if (!ask(5, method(kGetColorMethod), 0x002891C4u, frame + kColor, piece)) return false;
        c.f[23] = at(kColor + kW).bits;  // la opacidad de ahora
        write_origin(g, frame + kPiecePlace);
        g.copy128(piece + kPiecePosition, frame + kPiecePlace, v0);
        if (!ask(13, fn::vec4_transform_mat4_003239D0, 0x002891F8u, frame + kPieceTurned, frame + kPiecePlace, frame + kView)) return false;
        write_origin(g, frame + kPieceSeen);
        g.copy128(frame + kPieceTurned, frame + kPieceSeen, v1);
        const Float nearest{c.f[20]};
        in_front = less(c, at(kPieceSeen + kZ), nearest) ? 1u : 0u;
        cost(c, in_front != 0u ? 12 : 13);
        if (!ask(4, fn::camera_get_element_208_at_480_002AEE60, 0x0028923Cu, stage, index)) return false;
        const std::uint32_t kind = g.read16(answer());
        cost(c, kind == 2u ? 5 : kind == 3u ? 8 : 9);
        if (keeps_solid(kind)) in_front = 0u;

        Float goal = in_front != 0u ? Float{c.f[22]} : kOne;
        cost(c, 13);
        if (less(c, at(kPieceSeen + kZ), g.div(nearest, kVeryNear))) {
            goal = kZero;
            cost(c, 1);
        }
        const Float now{c.f[23]};
        Float opacity = g.mul_add(now, Float{c.f[21]}, g.sub(goal, now));
        const bool clear = less_or_equal(c, opacity, kOpaqueFrom);
        if (!clear) opacity = kOne;
        c.f[23] = opacity.bits;
        const bool keeps_layer = (g.read16(g.read32(stage + escenario_elementos::tabla_nodos) + kNodeBytes * u32(index) + kNodeFlags) & kKeepsLayer) != 0u;
        cost(c, clear ? 21 : 23);
        if (!keeps_layer && !put_in(clear ? kClearLayer : kOpaqueLayer, clear ? 0x00289364u : 0x00289310u)) return false;
        if (!ask(5, method(clear ? kClearMethod : kSolidMethod), clear ? 0x00289378u : 0x00289324u, piece, 1)) return false;
        cost(c, clear ? 1 : 2);
        for (const std::uint32_t channel : {0u, kY, kZ}) g.write_float(frame + kNewColor + channel, kOne);
        g.write_float(frame + kNewColor + kW, opacity);
        if (!ask(12, method(kSetColorMethod), 0x002893ACu, piece, frame + kNewColor)) return false;
        leave_in_v1(c, word(stage));
        cost(c, 2);
        return !cut_point(c, 0x00289188u);
    }

    bool run() {
        if (!find_nearest_fighter()) return false;
        std::uint64_t &index = c.r[s4].d[0];
        const auto pieces = [&] { return g.read16(stage + escenario_elementos::cuenta_elementos); };
        index = 0u;
        leave_in_v1(c, 0u);
        cost(c, 5);
        if (pieces() == 0u) {
            cost(c, 1);
            return true;
        }
        c.f[22] = g.read32(dato::escenario_opacidad_si_tapa);
        c.f[21] = g.read32(dato::escenario_opacidad_rapidez);
        for (const auto &[which, place] : {std::pair{s5, kPiecePlace + kY}, std::pair{s6, kPiecePlace + kZ}, std::pair{s7, kPiecePlace + kW}, std::pair{s8, kPieceSeen + kY}, std::pair{s1, kPieceSeen + kZ}})
            c.r[which].d[0] = word(frame + place);
        cost(c, 9);
        for (bool more = true; more;) {
            if (!update_piece()) return false;
            index = (index + 1u) & 0xFFFFu;
            more = index < pieces();
            leave_in_v1(c, more ? 1u : 0u);
            cost(c, 6);
            if (more && cut_point(c, 0x00289140u)) return false;
        }
        cost(c, 2);
        return true;
    }
};

// fight_camera_fade_blockers_00288F70(a0 = camara_pelea, que no lee): las piezas del escenario que tapan a los luchadores (BlockerFade).
bool fight_camera_fade_blockers_00288F70(Cpu &c, std::uint32_t depth) {
    const std::uint32_t frame = BlockerFade::kFrame.open(c), stage = ld32(current_combat(c) + combate::escenario);
    for (std::uint32_t kept = 0u; kept < 4u; ++kept) st32(frame + 4u * kept, c.f[20 + kept]);
    st32(frame + BlockerFade::kStage, stage);
    leave_in_v1(c, word(stage));
    cost(c, 19);
    if (stage == 0u) {
        cost(c, 1);
    } else if (!BlockerFade{c, depth, stage, frame}.run()) {
        return true;
    }
    for (std::uint32_t kept = 0u; kept < 4u; ++kept) c.f[20 + kept] = ld32(frame + 4u * kept);
    cost(c, 15);
    return BlockerFade::kFrame.close(c);
}

// ---- De que lado se ve a cada uno ----

// object_check_pair_and_update_state_00286490(a0 = camara_pelea): mira cual de los dos se ve mas a la izquierda y lo anota en codigo_pendiente (1 el de la izquierda, 2 el otro) y en
// kSide. Si cambiaron de lado, no vuelve a mirar hasta que pase kWaitAfterSwap: sin eso, cruzandose, cambiarian de lado en cada cuadro. Devuelve 1 si miro.
// MOD-HOOK: kWaitAfterSwap: cuantos cuadros vale un cambio de lado antes de poder cambiar otra vez.
bool object_check_pair_and_update_state_00286490(Cpu &c, std::uint32_t depth) {
    constexpr OriginalFrame kFrame{304u, 0u, 4u};
    constexpr Float kWaitAfterSwap{kOne};
    constexpr std::uint32_t kLeftCode = 1u, kRightCode = 2u, kFirstOnLeft = 0u, kSecondOnLeft = 1u;
    constexpr std::uint32_t kNodePosition = 48u, kY = 4u, kRow = 16u;
    // En la pila del original.
    constexpr std::uint32_t kSecondView = 80u, kFirstView = 96u, kSecondSeen = 112u, kFirstSeen = 128u, kSecondFlat = 144u, kFirstFlat = 160u, kView = 176u, kSecondPlace = 240u, kFirstPlace = 256u;
    Guest g{&c, depth};
    std::uint64_t &first_here = c.r[s0].d[0], &second = c.r[s1].d[0], &first = c.r[s2].d[0], &self = c.r[s3].d[0];
    const std::uint32_t camera = argument(c, 0), wait = camera + camara_pelea::espera_cambio_de_lado, frame = kFrame.open(c);
    first = word(g.read32(camera + camara_pelea::luchador));
    second = word(g.read32(first + luchador::rival));
    self = c.r[a0].d[0];
    const auto answer = [&](std::uint32_t looked) {
        cost(c, 9);
        c.r[v0].d[0] = looked;
        return kFrame.close(c);
    };
    cost(c, 10);
    if (second == 0u) return answer(0u);
    // Uno que se esta yendo del combate no cuenta.
    cost(c, 2);
    if (!call_game(c, depth, fn::return_self_if_field_84_zero_002B0C30, 0x002864C0u, first)) return true;
    first_here = c.r[v0].d[0];
    cost(c, 3);
    if (!call_game(c, depth, fn::return_self_if_field_84_zero_002B0C30, 0x002864CCu, second)) return true;
    cost(c, 2);
    if (first_here == 0u) return answer(0u);
    cost(c, 2);
    if (c.r[v0].d[0] == 0u) return answer(0u);
    cost(c, 6);
    if (!less_or_equal(c, g.read_float(wait), kZero)) {
        const Float left = g.sub(g.read_float(wait), g.read_float(camera + camara_pelea::dt));
        leave_in_f0(c, left);
        g.write_float(wait, left);
        cost(c, 6);
        if (less(c, left, kZero)) {
            g.write_float(wait, kZero);
            cost(c, 2);
            if (cut_point(c, 0x0028650Cu)) return true;
        }
        return answer(0u);
    }

    // Los dos, puestos a la misma altura, vistos desde la camara: se comparan sus x.
    const std::uint32_t first_node = g.read32(first_here + luchador::puntero_nodo), second_node = g.read32(c.r[v0].d[0] + luchador::puntero_nodo);
    std::uint64_t &rig = c.r[s0].d[0];
    g.copy128(first_node + kNodePosition, frame + kFirstPlace, a1);
    g.copy128(second_node + kNodePosition, frame + kSecondPlace, v1);
    rig = word(g.read32(current_combat(c) + combate::camara));
    cost(c, 10);
    if (!call_game(c, depth, fn::mat4_set_identity_00322CE0, 0x00286554u, frame + kView)) return true;
    for (std::uint32_t row = 0u; row < 4u; ++row) g.copy128(rig + row * kRow, frame + kView + row * kRow, t2);
    g.copy128(frame + kFirstPlace, frame + kFirstFlat, a3);
    g.write_float(frame + kFirstFlat + kY, g.read_float(from_gp(c, gp_::camara_lado_altura_primero)));
    g.copy128(frame + kSecondPlace, frame + kSecondFlat, v0);
    g.write_float(frame + kSecondFlat + kY, g.read_float(from_gp(c, gp_::camara_lado_altura_segundo)));
    cost(c, 29);
    if (!call_game(c, depth, fn::vec4_transform_mat4_003239D0, 0x002865C8u, frame + kFirstView, frame + kFirstFlat, frame + kView)) return true;
    g.copy128(frame + kFirstView, frame + kFirstSeen, v0);
    cost(c, 6);
    if (!call_game(c, depth, fn::vec4_transform_mat4_003239D0, 0x002865E0u, frame + kSecondView, frame + kSecondFlat, frame + kView)) return true;
    g.copy128(frame + kSecondView, frame + kSecondSeen, v0);
    const Float second_x = g.read_float(frame + kSecondSeen);
    leave_in_f0(c, second_x);
    const bool first_on_left = less(c, g.read_float(frame + kFirstSeen), second_x);
    const std::uint32_t side_before = g.read16(camera + kSide), left = u32(first_on_left ? first : second), right = u32(first_on_left ? second : first);
    g.write16(left + luchador::codigo_pendiente, kLeftCode);
    g.write16(right + luchador::codigo_pendiente, kRightCode);
    g.write16(camera + kSide, first_on_left ? kFirstOnLeft : kSecondOnLeft);
    leave_in_v1(c, side_before);
    cost(c, first_on_left ? 22 : 21);
    if (side_before != g.read16(camera + kSide)) {
        g.write_float(wait, kWaitAfterSwap);
        cost(c, 3);
        if (cut_point(c, 0x0028664Cu)) return true;
    }
    return answer(1u);
}

// fight_camera_set_team_fighter_codes_00286680(a0 = camara_pelea): todos los companieros de cada equipo (lugares 1 a 15) quedan del mismo lado que el que pelea. El lugar 0 no se toca.
// Sin luchador o sin rival no hace nada.
bool fight_camera_set_team_fighter_codes_00286680(Cpu &c, std::uint32_t depth) {
    constexpr OriginalFrame kFrame{96u, 0u, 4u};
    constexpr std::uint32_t kTeams = 2u, kTeamBytes = 132u, kPlaces = 16u, kFighting = 80u;  // kFighting, en la pila: los dos que pelean
    Guest g{&c, depth};
    std::uint64_t &fighting_at = c.r[s0].d[0], &team_offset = c.r[s1].d[0], &place = c.r[s2].d[0], &team = c.r[s3].d[0];
    const std::uint32_t camera = argument(c, 0), frame = kFrame.open(c), first = g.read32(camera + camara_pelea::luchador);
    leave_in_v1(c, word(first));
    cost(c, 9);
    if (first != 0u) {
        const std::uint32_t second = g.read32(first + luchador::rival);
        g.write32(frame + kFighting, first);
        g.write32(frame + kFighting + 4u, second);
        leave_in_v1(c, word(second));
        cost(c, second != 0u ? 6 : 5);
        for (team = 0u; second != 0u && team < kTeams;) {
            team_offset = team * kTeamBytes;
            fighting_at = word(frame + kFighting + u32(team) * 4u);
            cost(c, 9);
            for (place = 1u; place < kPlaces;) {
                cost(c, 5);
                if (!call_game(c, depth, fn::team_get_fighter_raw_0028A550, 0x002866F4u, current_combat(c) + u32(team_offset) + combate::equipos, place)) return true;
                const std::uint64_t companion = c.r[v0].d[0];
                cost(c, 2);
                if (companion != 0u) {
                    const std::uint32_t code = g.read16(g.read32(fighting_at) + luchador::codigo_vigente);
                    g.write16(companion + luchador::codigo_vigente, code);
                    g.write16(companion + luchador::codigo_pendiente, code);
                    cost(c, 5);
                }
                ++place;
                cost(c, 5);
                if (place < kPlaces && cut_point(c, 0x002866E0u)) return true;
            }
            ++team;
            leave_in_v1(c, 0u);
            cost(c, 5);
            if (team < kTeams && cut_point(c, 0x002866BCu)) return true;
        }
    }
    cost(c, 7);
    return kFrame.close(c);
}

// ---- Donde querrian estar el ojo y el objetivo con los dos luchadores ----

// fight_camera_compute_eye_target_pair_002873A0(a0 = camara_pelea, a1 = ojo, a2 = objetivo, a3 y t0 = puntos del primero y del segundo, o 0).
// El objetivo es el medio entre los dos, a la altura del que esta mas abajo: un salto no sube la vista, aleja la camara. El ojo sale de ahi hacia el costado: un brazo de 1,3 veces la separacion, girado 90 grados.
// Si falta alguno de los dos no escribe nada.
// MOD-HOOK: encuadre con dos luchadores. Lo usan la pelea y el Big Bang Attack. Todo sale de estas constantes:
// MOD-HOOK: kHeadRoom, cuanto aire queda sobre las cabezas; kLeash, cuanto se puede mover un luchador sin que la camara lo siga; kArmPerGap, que tan lejos se para segun la
// MOD-HOOK: separacion; kHeightGain, cuanto se aleja si uno salta; kLongestArm, el tope de esa distancia (por dato::distancia_maxima_al_rival); kEyeRaise, cuanto sube el ojo;
// MOD-HOOK: kFar, kEyeRisePerUnit y kTargetRisePerUnit, cuanto sube todo cuando la camara queda lejos.
struct PairView {
    static constexpr Float kHeadRoom{f32(-7.0f)}, kLeash{f32(2.4f)}, kArmPerGap{f32(1.3f)}, kHeightGain{f32(3.5f)}, kLongestArm{f32(1.3f)};
    static constexpr Float kEyeRaise{f32(-3.0f)}, kFar{f32(40.0f)}, kEyeRisePerUnit{f32(0.3f)}, kTargetRisePerUnit{f32(0.2f)};
    static constexpr OriginalFrame kFrame{896u, 16u, 8u, true};
    static constexpr std::uint32_t kY = 4u, kZ = 8u, kW = 12u;
    // En la pila del original (los puntos son Vec4; las matrices, Mat4). El objetivo y el brazo cambian de valor sin cambiar de lugar.
    static constexpr std::uint32_t kLongArm = 304u, kArmDirection = 320u, kEyeToTarget = 336u, kLongDirection = 576u, kLongScaled = 592u, kGapDirection = 624u, kHeightArm = 640u,
                                   kHeightArmNear = 656u, kScaledGap = 672u, kHalved = 688u, kHalfGap = 704u, kExtraArm = 720u, kFlatGap = 736u, kArm = 752u, kTarget = 768u, kGap = 784u,
                                   kSecondContact = 800u, kFirstContact = 816u, kSecondHead = 832u, kFirstHead = 848u, kSecondPoint = 864u, kFirstPoint = 880u;

    Cpu &c;
    std::uint32_t depth, camera, frame;
    Guest g{&c, depth};

    template <class... A> bool ask(int cycles, std::uint32_t target, std::uint32_t back, A... values) {  // false = no volvio
        cost(c, cycles);
        return call_game(c, depth, target, back, values...);
    }
    Float at(std::uint32_t place) const { return g.read_float(frame + place); }
    void put(std::uint32_t place, Float value) { g.write_float(frame + place, value); }

    bool finish(int cycles) {
        cost(c, cycles + 15);
        for (std::uint32_t i = 0u; i < 3u; ++i) c.f[20 + i] = ld32(frame + 4u * i);
        return kFrame.close(c);
    }

    // El primero es siempre el del equipo 0, siga a quien siga la camara. `found`: estan los dos.
    bool find_fighters(bool &found) {
        constexpr std::uint32_t kTeamNumber = 60u;  // del equipo
        std::uint64_t &second = c.r[s2].d[0], &first = c.r[s3].d[0], &followed = c.r[s0].d[0], &team = c.r[s1].d[0];
        followed = word(g.read32(camera + camara_pelea::luchador));
        first = followed;
        cost(c, 22);
        if (followed == 0u) return true;
        second = word(g.read32(followed + luchador::rival));
        cost(c, 3);
        if (second == 0u) return true;
        if (!ask(2, fn::get_word_at_88_002B0C20, 0x0028740Cu, followed)) return false;
        team = g.read16(c.r[v0].d[0] + kTeamNumber);
        if (!ask(3, fn::get_word_at_88_002B0C20, 0x00287418u, second)) return false;
        cost(c, 3);
        if (g.read16(c.r[v0].d[0] + kTeamNumber) == 0u) {
            cost(c, 4);
            if (team == 1u) {
                first = second;
                second = followed;
                cost(c, 2);
            }
        }
        // Uno que se esta yendo del combate no cuenta. Desde aca s1 y s0 son los que contestaron; s3 y s2 siguen siendo los de antes.
        if (!ask(2, fn::return_self_if_field_84_zero_002B0C30, 0x00287444u, first)) return false;
        c.r[s1].d[0] = c.r[v0].d[0];
        if (!ask(3, fn::return_self_if_field_84_zero_002B0C30, 0x00287450u, second)) return false;
        c.r[s0].d[0] = c.r[v0].d[0];
        cost(c, 2);
        if (c.r[s1].d[0] == 0u) return true;
        cost(c, 2);
        found = c.r[s0].d[0] != 0u;
        return true;
    }

    // El punto de cada uno: su posicion subida kHeadRoom o el hueso con el que toca a los demas, lo que este mas alto.
    bool find_points() {
        constexpr std::uint32_t kNodePosition = 48u, kBonePosition = 112u;
        const std::uint64_t first = c.r[s1].d[0], second = c.r[s0].d[0];
        write_origin(g, frame + kFirstPoint);
        write_origin(g, frame + kSecondPoint);
        const auto read_head = [&](std::uint64_t fighter, std::uint32_t head) {
            g.copy128(g.read32(fighter + luchador::puntero_nodo) + kNodePosition, frame + head, v0);
            put(head + kY, g.add(at(head + kY), kHeadRoom));
        };
        read_head(first, kFirstHead);
        read_head(second, kSecondHead);
        const auto ask_bone = [&](std::uint64_t fighter, int cycles, std::uint32_t back, std::uint32_t contact) {
            if (!ask(cycles, fn::get_272_byte_element_at_868_0014F060, back, u32(fighter) + luchador::modelo, g.read16(fighter + luchador::indice_nodo_contacto))) return false;
            g.copy128(c.r[v0].d[0] + kBonePosition, frame + contact, v0);
            return true;
        };
        if (!ask_bone(first, 36, 0x002874F0u, kFirstContact)) return false;
        if (!ask_bone(second, 10, 0x00287518u, kSecondContact)) return false;
        const auto keep_highest = [&](int cycles, std::uint32_t head, std::uint32_t contact, std::uint32_t point) {
            cost(c, cycles);
            const bool head_is_higher = less(c, at(head + kY), at(contact + kY));
            g.copy128(frame + (head_is_higher ? head : contact), frame + point, v0);
            cost(c, head_is_higher ? 2 : 1);
        };
        keep_highest(11, kFirstHead, kFirstContact, kFirstPoint);
        keep_highest(6, kSecondHead, kSecondContact, kSecondPoint);
        return true;
    }

    // La camara recuerda donde estaba cada uno. La primera vez (recuerda el origen) empieza por donde esta. false = salio.
    struct MemoryCuts {
        std::uint32_t kept, forgotten, started;
    };
    bool start_memory(std::uint32_t remembered, std::uint32_t point, const MemoryCuts &cuts) {
        const std::uint32_t memory = camera + remembered;
        std::uint64_t &forgotten = c.r[v0].d[0];
        bool is_origin = equal(c, g.read_float(memory), kZero);
        cost(c, 6);
        if (is_origin) {
            for (const std::uint32_t axis : {kY, kZ}) {
                is_origin = equal(c, g.read_float(memory + axis), kZero);
                cost(c, 4);
                if (is_origin) continue;
                if (cut_point(c, cuts.kept)) return false;
                break;
            }
        }
        forgotten = is_origin ? 1u : 0u;
        cost(c, is_origin ? 2 : 1);
        if (is_origin && cut_point(c, cuts.forgotten)) return false;
        cost(c, 2);
        if (!is_origin) return true;
        g.copy128(frame + point, memory, v0);
        cost(c, 3);
        return !cut_point(c, cuts.started);
    }
    // Lo recordado solo se mueve cuando el luchador se aleja mas que kLeash, y queda a esa distancia: por eso los movimientos chicos no sacuden la camara.
    bool follow_points() {
        cost(c, 1);
        if (!start_memory(camara_pelea::posicion_previa_a_x, kFirstPoint, {0x00287590u, 0x00287594u, 0x0028759Cu})) return false;
        if (!start_memory(camara_pelea::posicion_previa_b, kSecondPoint, {0x002875B4u, 0x002875B8u, 0x002875C0u})) return false;
        if (!ask(6, fn::object_offset_vec3_by_distance_00145C40, 0x002875D8u, camera + camara_pelea::posicion_previa_a_x, frame + kFirstPoint, kLeash)) return false;
        if (!ask(6, fn::object_offset_vec3_by_distance_00145C40, 0x002875F0u, camera + camara_pelea::posicion_previa_b, frame + kSecondPoint, kLeash)) return false;
        g.copy128(camera + camara_pelea::posicion_previa_a_x, frame + kFirstPoint, v0);
        g.copy128(camera + camara_pelea::posicion_previa_b, frame + kSecondPoint, v1);
        return true;
    }

    // El objetivo (el medio, a la altura del mas bajo) y el brazo, todavia en la linea que une a los dos y a la altura 0.
    bool place_target() {
        const Float first_y = at(kFirstPoint + kY), second_y = at(kSecondPoint + kY);
        cost(c, 11);
        const bool second_is_lower = less_or_equal(c, first_y, second_y);
        const Float lowest = second_is_lower ? second_y : first_y;
        cost(c, second_is_lower ? 1 : 2);
        c.f[20] = lowest.bits;
        c.r[s1].d[0] = word(frame + kSecondPoint + kZ);
        c.r[s0].d[0] = word(frame + kFirstPoint + kZ);
        const Float gap_y = g.sub(second_y, first_y), gap_x = g.sub(at(kSecondPoint), at(kFirstPoint));
        write_point(g, frame + kGap, gap_x, gap_y, g.sub(at(kSecondPoint + kZ), at(kFirstPoint + kZ)));
        if (!ask(19, fn::vec4_divide_copy_00323A50, 0x00287674u, frame + kHalved, frame + kGap, Float{f32(2.0f)})) return false;
        g.copy128(frame + kHalved, frame + kHalfGap, v1);
        c.r[s4].d[0] = word(frame + kTarget + kY);
        const Float middle_x = g.add(at(kFirstPoint), at(kHalfGap));
        write_point(g, frame + kTarget, middle_x, lowest, g.add(at(kFirstPoint + kZ), at(kHalfGap + kZ)));
        if (!ask(24, fn::vec4_scale_00323B10, 0x002876D4u, frame + kScaledGap, frame + kGap, kArmPerGap)) return false;
        g.copy128(frame + kScaledGap, frame + kArm, v1);
        put(kArm + kY, g.read_float(from_gp(c, gp_::camara_pareja_altura_brazo)));
        const Float flat_z = g.sub(at(kSecondPoint + kZ), at(kFirstPoint + kZ));
        write_point(g, frame + kFlatGap, g.sub(at(kSecondPoint), at(kFirstPoint)), g.read_float(from_gp(c, gp_::camara_pareja_altura_separacion)), flat_z);
        c.r[s1].d[0] = word(frame + kArm + kZ);
        c.r[s0].d[0] = word(frame + kArm + kY);
        return true;
    }

    // Si uno esta mucho mas alto que el otro y estan cerca, el brazo se alarga para que entren los dos.
    bool lengthen_arm() {
        if (!ask(24, fn::vec3_length_00323E30, 0x00287734u, frame + kFlatGap)) return false;
        Float reach = g.read_float(dato::distancia_maxima_al_rival);
        c.f[20] = reach.bits;
        c.f[22] = g.sub(kOne, g.div(Float{c.f[0]}, reach)).bits;  // cercania: 1 juntos, 0 a la distancia maxima
        if (!ask(13, fn::libm_fabsf_0011CF48, 0x00287768u, g.sub(at(kSecondPoint + kY), at(kFirstPoint + kY)))) return false;
        const Float height = g.div(Float{c.f[0]}, Float{c.f[20]});
        c.f[21] = height.bits;
        cost(c, 7);
        const bool too_low = less(c, height, g.read_float(from_gp(c, gp_::camara_pareja_desnivel_minimo)));
        bool in_range = false;
        if (!too_low) {
            cost(c, 4);
            in_range = less_or_equal(c, height, g.read_float(from_gp(c, gp_::camara_pareja_desnivel_maximo)));
        }
        if (!in_range) {
            c.f[21] = ld32(from_gp(c, too_low ? gp_::camara_pareja_desnivel_minimo : gp_::camara_pareja_desnivel_maximo));
            cost(c, 2);
            if (cut_point(c, 0x00287794u)) return false;
        }
        g.copy128(frame + kArm, frame + kArmDirection, v0);
        if (!ask(9, fn::vec3_normalize_00323F00, 0x002877B8u, frame + kArmDirection)) return false;
        reach = g.read_float(dato::distancia_maxima_al_rival);
        c.f[20] = reach.bits;
        g.copy128(frame + kArmDirection, frame + kGapDirection, v0);
        const Float most = g.mul(kHeightGain, reach);
        if (!ask(17, fn::vec4_scale_00323B10, 0x002877FCu, frame + kHeightArm, frame + kGapDirection, g.mul(Float{c.f[21]}, most))) return false;
        if (!ask(4, fn::vec4_scale_00323B10, 0x0028780Cu, frame + kHeightArmNear, frame + kHeightArm, Float{c.f[22]})) return false;
        g.copy128(frame + kHeightArmNear, frame + kExtraArm, v1);
        put(kExtraArm + kY, g.read_float(from_gp(c, gp_::camara_pareja_altura_extra)));
        const Float longest = g.mul(kLongestArm, Float{c.f[20]});
        c.f[20] = longest.bits;
        for (const std::uint32_t axis : {kZ, 0u, kY}) put(kArm + axis, g.add(at(kArm + axis), at(kExtraArm + axis)));
        if (!ask(27, fn::vec3_length_00323E30, 0x00287878u, frame + kArm)) return false;
        cost(c, 3);
        if (less_or_equal(c, Float{c.f[0]}, Float{c.f[20]})) return true;
        g.copy128(frame + kArm, frame + kLongArm, v0);
        if (!ask(9, fn::vec3_normalize_00323F00, 0x00287A3Cu, frame + kLongArm)) return false;
        g.copy128(frame + kLongArm, frame + kLongDirection, v0);
        if (!ask(11, fn::vec4_scale_00323B10, 0x00287A68u, frame + kLongScaled, frame + kLongDirection, Float{c.f[20]})) return false;
        g.copy128(frame + kLongScaled, frame + kArm, v0);
        cost(c, 3);
        return !cut_point(c, 0x00287884u);
    }

    // Gira el brazo hacia el costado y lo apoya en el objetivo: ahi va el ojo. De que costado se mira sale de luchador::codigo_vigente de cada uno.
    struct Side {
        std::uint32_t angle, turn, turn_copy, turned, eye;                                    // dato, y lugares en la pila
        std::uint32_t back_identity, back_turn, back_copy, back_transform, back_add;  // retornos
        int cycles;
    };
    bool look_from_the_side() {
        static constexpr Side kUsual{gp_::camara_pareja_giro_comun, 240u, 464u, 528u, 544u, 0x002878ACu, 0x002878B8u, 0x002878C4u, 0x002878D4u, 0x002878E4u, 2};
        static constexpr Side kOpposite{gp_::camara_pareja_giro_opuesto, 176u, 352u, 416u, 432u, 0x00287A7Cu, 0x00287A88u, 0x00287A94u, 0x00287AA4u, 0x00287AB4u, 3};
        const auto has_code = [&](Reg fighter, std::uint32_t code) {
            cost(c, 4);
            return g.read16(c.r[fighter].d[0] + luchador::codigo_vigente) == g.read16(from_gp(c, code));
        };
        const bool usual = has_code(s3, gp_::camara_pareja_codigo_primero) && has_code(s2, gp_::camara_pareja_codigo_segundo);
        const Side &side = usual ? kUsual : kOpposite;
        if (!ask(2, fn::mat4_set_identity_cached_00137DB0, side.back_identity, frame + side.turn)) return false;
        if (!ask(3, fn::mat4_pre_rotate_a_00137D00, side.back_turn, frame + side.turn, from_gp(c, side.angle))) return false;
        if (!ask(3, fn::mat4_copy_00137CA0, side.back_copy, frame + side.turn_copy, c.r[v0].d[0])) return false;
        if (!ask(4, fn::vec4_transform_mat4_003239D0, side.back_transform, frame + side.turned, frame + kArm, frame + side.turn_copy)) return false;
        if (!ask(4, fn::vec4_add_00323C30, side.back_add, frame + side.eye, frame + side.turned, frame + kTarget)) return false;
        g.copy128(frame + side.eye, frame + kArm, v0);
        cost(c, side.cycles);
        return usual || !cut_point(c, 0x002878ECu);
    }

    // Sube el ojo un poco siempre, y mas (con el objetivo) si quedo lejos.
    bool raise() {
        const Float eye_y = g.add(at(kArm + kY), kEyeRaise);
        put(kArm + kY, eye_y);
        const Float x = g.sub(at(kArm), at(kTarget)), z = g.sub(at(kArm + kZ), at(kTarget + kZ));
        write_point(g, frame + kEyeToTarget, x, g.sub(eye_y, at(kTarget + kY)), z);
        if (!ask(21, fn::vec3_length_00323E30, 0x00287940u, frame + kEyeToTarget)) return false;
        const Float beyond = g.sub(Float{c.f[0]}, kFar);
        cost(c, 7);
        if (less_or_equal(c, beyond, kZero)) return true;
        const Float eye = subtract_product(c, at(kArm + kY), kEyeRisePerUnit, beyond);
        const Float target = subtract_product(c, at(kTarget + kY), kTargetRisePerUnit, beyond);
        put(kArm + kY, eye);
        put(kTarget + kY, target);
        cost(c, 15);
        return !cut_point(c, 0x0028795Cu);
    }

    bool run() {
        bool found = false;
        if (!find_fighters(found)) return true;
        if (!found) return finish(0);
        if (!find_points() || !follow_points() || !place_target() || !lengthen_arm() || !look_from_the_side() || !raise()) return true;
        const std::uint64_t eye_out = c.r[s5].d[0], target_out = c.r[s6].d[0], first_out = c.r[s7].d[0], second_out = c.r[s8].d[0];
        g.copy128(frame + kArm, eye_out, v1);
        g.copy128(frame + kTarget, target_out, v1);
        g.write_float(eye_out + kW, g.read_float(from_gp(c, gp_::camara_pareja_ojo_w)));
        const Float last = g.read_float(from_gp(c, gp_::camara_pareja_objetivo_w));
        leave_in_f0(c, last);
        g.write_float(target_out + kW, last);
        cost(c, 9);
        if (first_out != 0u) {
            g.copy128(frame + kFirstPoint, first_out, v1);
            cost(c, 2);
        }
        cost(c, 2);
        if (second_out == 0u) return finish(0);
        g.copy128(frame + kSecondPoint, second_out, v1);
        return finish(3);
    }
};

bool fight_camera_compute_eye_target_pair_002873A0(Cpu &c, std::uint32_t depth) {
    const std::uint32_t camera = argument(c, 0), frame = PairView::kFrame.open(c);
    for (std::uint32_t i = 0u; i < 3u; ++i) st32(frame + 4u * i, c.f[20 + i]);
    const Reg kept[] = {s4, s5, s6, s7, s8};
    for (int i = 0; i < 5; ++i) c.r[kept[i]].d[0] = c.r[a0 + i].d[0];
    return PairView{c, depth, camera, frame}.run();
}

// ---- Lo mismo con un solo luchador ----

// fight_camera_compute_single_eye_target_00288000(a0 = camara_pelea, a1 = ojo, a2 = objetivo): el ojo, 60 unidades detras del luchador y 22 mas arriba; el objetivo, el
// luchador, 2 mas arriba. Tambien ajusta camara_pelea::rapidez_seguimiento: sube de a poco hacia 1 mientras el luchador se mueve y baja cuando la camara ya lo alcanzo.
// MOD-HOOK: encuadre con un solo luchador (la carrera y la entrada): kBehind, distancia; kEyeRaise y kTargetRaise, alturas (negativo es arriba); kLeastDistance, lo minimo
// MOD-HOOK: entre el ojo y el luchador; kSpeedUp y kSlowDown, cuanto tarda la camara en apurarse y en calmarse.
bool fight_camera_compute_single_eye_target_00288000(Cpu &c, std::uint32_t depth) {
    constexpr OriginalFrame kFrame{464u, 16u, 4u};
    constexpr Float kBehind{f32(-60.0f)}, kEyeRaise{f32(-22.0f)}, kTargetRaise{f32(-2.0f)}, kLeastDistance{f32(19.0f)};
    constexpr Float kMemoryPerFrame{f32(0.1f)}, kFighterStill{f32(0.7f)}, kTargetReached{f32(1.0f)}, kSlowDown{f32(0.1f)}, kSpeedUp{f32(0.02f)};
    constexpr std::uint32_t kY = 4u, kZ = 8u, kW = 12u, kRow = 16u, kPosition = 48u, kPlaceMethod = 60u;  // el metodo deja en a0 el lugar del luchador, una Mat4
    // En la pila del original.
    constexpr std::uint32_t kToTarget = 96u, kMemoryLag = 112u, kBody = 128u, kNodePlace = 208u, kTurned = 224u, kBehindFighter = 240u, kNoShift = 272u, kTarget = 288u, kEye = 304u,
                            kTurn = 320u, kArm = 384u, kPlace = 400u, kMoved = 176u;
    Guest g{&c, depth};
    std::uint64_t &node = c.r[s0].d[0], &target_out = c.r[s1].d[0], &eye_out = c.r[s2].d[0], &self = c.r[s3].d[0];
    const std::uint32_t camera = argument(c, 0), frame = kFrame.open(c);
    st32(frame, c.f[20]);
    self = c.r[a0].d[0];
    eye_out = c.r[a1].d[0];
    target_out = c.r[a2].d[0];
    const auto at = [&](std::uint32_t place) { return g.read_float(frame + place); };

    const std::uint32_t fighter = g.read32(camera + camara_pelea::luchador);
    node = word(g.read32(fighter + luchador::puntero_nodo));
    cost(c, 16);
    if (!call_game(c, depth, g.read32(g.read32(fighter + luchador::tabla_virtual) + kPlaceMethod), 0x00288040u, frame + kPlace, fighter)) return true;

    // El brazo hacia atras, girado como el luchador (la matriz de su nodo sin la posicion) y puesto en su lugar.
    write_point(g, frame + kArm, kZero, kZero, kBehind);
    cost(c, 8);
    if (!call_game(c, depth, fn::mat4_set_identity_00322CE0, 0x00288060u, frame + kTurn)) return true;
    write_origin(g, frame + kNoShift);
    for (std::uint32_t row = 0u; row < 3u; ++row) g.copy128(node + row * kRow, frame + kTurn + row * kRow, a3);
    g.copy128(frame + kNoShift, frame + kTurn + kPosition, v0);
    g.copy128(node + kPosition, frame + kNodePlace, v0);
    cost(c, 25);
    if (!call_game(c, depth, fn::vec4_transform_mat4_003239D0, 0x002880C4u, frame + kTurned, frame + kArm, frame + kTurn)) return true;
    cost(c, 4);
    if (!call_game(c, depth, fn::vec4_add_00323C30, 0x002880D4u, frame + kBehindFighter, frame + kTurned, frame + kNodePlace)) return true;
    g.copy128(frame + kBehindFighter, frame + kArm, a1);
    for (const std::uint32_t copy : {192u, 160u, 144u}) g.copy128(frame + kPlace + kPosition, frame + copy, v0);  // el original lee la posicion de tres copias

    const std::uint32_t place = frame + kPlace + kPosition, memory = camera + camara_pelea::posicion_previa_a_x;
    const Float eye_x = g.add(at(kArm), kZero), eye_y = g.add(at(kArm + kY), kEyeRaise), target_y = g.add(g.read_float(place + kY), kTargetRaise);
    write_point(g, frame + kEye, eye_x, eye_y, g.add(at(kArm + kZ), kZero));
    const Float target_z = g.add(g.read_float(place + kZ), kZero);
    write_point(g, frame + kTarget, g.add(g.read_float(place), kZero), target_y, target_z);

    // La posicion recordada va detras del luchador: cuanto se atraso dice si se esta moviendo.
    const Float rate = g.mul(kMemoryPerFrame, g.read_float(camera + camara_pelea::dt));
    for (const std::uint32_t axis : {0u, kY, kZ}) {
        const Float old = g.read_float(memory + axis);
        g.write_float(frame + kMoved + axis, g.mul_add(old, rate, g.sub(g.read_float(place + axis), old)));
    }
    g.write_float(frame + kMoved + kW, kOne);
    g.copy128(frame + kMoved, memory, v0);
    const Float lag_z = g.sub(g.read_float(memory + kZ), g.read_float(place + kZ)), lag_y = g.sub(g.read_float(memory + kY), g.read_float(place + kY));
    write_point(g, frame + kMemoryLag, g.sub(g.read_float(memory), g.read_float(place)), lag_y, lag_z);
    cost(c, 87);
    if (!call_game(c, depth, fn::vec3_length_00323E30, 0x00288230u, frame + kMemoryLag)) return true;
    c.f[20] = c.f[0];
    const std::uint32_t current = camera + camara_pelea::objetivo;
    const Float away_z = g.sub(at(kTarget + kZ), g.read_float(current + kZ)), away_y = g.sub(at(kTarget + kY), g.read_float(current + kY));
    write_point(g, frame + kToTarget, g.sub(at(kTarget), g.read_float(current)), away_y, away_z);
    cost(c, 17);
    if (!call_game(c, depth, fn::vec3_length_00323E30, 0x00288274u, frame + kToTarget)) return true;

    const std::uint32_t speed_at = camera + camara_pelea::rapidez_seguimiento;
    cost(c, 7);
    bool settled = less_or_equal(c, Float{c.f[20]}, kFighterStill);
    if (settled) {
        cost(c, 6);
        settled = less_or_equal(c, Float{c.f[0]}, kTargetReached);
    }
    const Float speed = g.read_float(speed_at);
    if (settled) {
        g.write_float(speed_at, g.mul_add(speed, kSlowDown, negated(speed)));
        cost(c, 10);
    } else {
        g.write_float(speed_at, g.mul_add(speed, kSpeedUp, g.sub(kOne, speed)));
        cost(c, 13);
        if (cut_point(c, 0x002882D0u)) return true;
    }
    cost(c, 6);
    if (less(c, g.read_float(speed_at), kZero)) {
        g.write_float(speed_at, kZero);
        cost(c, 2);
        if (cut_point(c, 0x002882E8u)) return true;
    }
    cost(c, 7);
    if (!less_or_equal(c, g.read_float(speed_at), kOne)) {
        g.write_float(speed_at, kOne);
        cost(c, 2);
        if (cut_point(c, 0x00288304u)) return true;
    }

    // Ni encima del objetivo ni encima del cuerpo.
    cost(c, 6);
    if (!call_game(c, depth, fn::push_apart_00146250, 0x0028831Cu, frame + kEye, frame + kTarget, kLeastDistance, kLeastDistance)) return true;
    g.copy128(node + kPosition, frame + kBody, v0);
    cost(c, 13);
    if (!call_game(c, depth, fn::push_apart_00146250, 0x00288350u, frame + kEye, frame + kBody, kLeastDistance, kLeastDistance)) return true;
    g.copy128(frame + kEye, eye_out, v1);
    g.copy128(frame + kTarget, target_out, v1);
    g.write_float(eye_out + kW, g.read_float(from_gp(c, gp_::camara_un_luchador_ojo_w)));
    const Float last = g.read_float(from_gp(c, gp_::camara_un_luchador_objetivo_w));
    leave_in_f0(c, last);
    g.write_float(target_out + kW, last);
    cost(c, 17);
    c.f[20] = ld32(frame);
    return kFrame.close(c);
}

// fight_camera_snap_to_single_fighter_00287CF0(a0 = camara_pelea): lleva el ojo y el objetivo de golpe a donde tienen que estar con un solo luchador, sin acercarse de a
// poco. Sin luchador no hace nada.
bool fight_camera_snap_to_single_fighter_00287CF0(Cpu &c, std::uint32_t depth) {
    constexpr OriginalFrame kFrame{64u, 0u, 1u};
    constexpr std::uint32_t kTarget = 32u, kEye = 48u;
    Guest g{&c, depth};
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t camera = u32(self), frame = kFrame.open(c), fighter = g.read32(camera + camara_pelea::luchador);
    c.r[s0].d[0] = self;
    leave_in_v1(c, word(fighter));
    cost(c, 6);
    if (fighter != 0u) {
        write_origin(g, frame + kEye);
        write_origin(g, frame + kTarget);
        cost(c, 12);
        if (!call_game(c, depth, fn::fight_camera_compute_single_eye_target_00288000, 0x00287D38u, self, frame + kEye, frame + kTarget)) return true;
        g.copy128(frame + kEye, camera + camara_pelea::ojo, v1);
        g.copy128(frame + kTarget, camera + camara_pelea::objetivo, v1);
        cost(c, 4);
    }
    cost(c, 4);
    return kFrame.close(c);
}

// ---- Acercarse de a poco ----
//
// Asi se mueven el ojo y el objetivo en casi todos los modos: recorren cada cuadro una parte (`share`) de lo que falta. Con 1 o mas llegan de golpe; con 0 o menos no se mueven.
// Lo que cambia de una funcion a otra son los lugares de la pila, los puntos de retorno y los ciclos del final.
struct Approach {
    std::uint32_t point;                                            // de camara_pelea: ojo u objetivo
    std::uint32_t goal, gap, scaled, step, moved;                   // en la pila del original
    std::uint32_t back_gap, back_scaled, back_step, back_moved, back_done, back_jump;  // retornos
    int after_step, after_jump;                                     // ciclos del final: acercandose, o de golpe (o quieta)
    int before_one = 6;                                             // y los de comparar la parte con 1
    std::uint32_t share_in = 20u;                                   // el registro f con la parte, que es donde la busca la traduccion

    // false = no volvio.
    bool run(Cpu &c, std::uint32_t depth, std::uint32_t camera, std::uint32_t frame) const {
        const auto ask = [&](int cycles, std::uint32_t target, std::uint32_t back, auto... values) {
            cost(c, cycles);
            return call_game(c, depth, target, back, values...);
        };
        const std::uint32_t place = camera + point;
        const Float share{c.f[share_in]};
        if (!less_or_equal(c, share, kZero)) {
            cost(c, before_one);
            if (less(c, share, kOne)) {
                if (!ask(4, fn::subtract_vec3_set_w_one_00285FA0, back_gap, frame + gap, frame + goal, place)) return false;
                if (!ask(4, fn::vec4_scale_00323B10, back_scaled, frame + scaled, frame + gap, share)) return false;
                if (!ask(3, fn::vec4_copy_001FD0B0, back_step, frame + step, frame + scaled)) return false;
                if (!ask(4, fn::add_vec3_set_w_one_00285F60, back_moved, frame + moved, place, frame + step)) return false;
                if (!ask(3, fn::vec4_assign_001474E0, back_done, place, frame + moved)) return false;
                cost(c, after_step);
                return true;
            }
            if (!ask(3, fn::vec4_assign_001474E0, back_jump, place, frame + goal)) return false;
        }
        cost(c, after_jump);
        return true;
    }
};

// ---- Los angulos de la camara ----
//
// La guinada (camara_pelea::interpolador_guinada) y el cabeceo (camara_pelea::interpolador_b) son dos objetos con su tabla de metodos en +4.
constexpr Float kHalfTurn{f32(3.14159274f)}, kMinusHalfTurn{f32(-3.14159274f)}, kWholeTurn{f32(6.28318548f)};
constexpr std::uint32_t kGetAngle = 8u, kSetAngle = 12u;  // metodos: lo da en f0; lo guarda
std::uint32_t angle_method(Guest &g, std::uint32_t object, std::uint32_t method) {
    constexpr std::uint32_t kMethods = 4u;
    return g.read32(g.read32(object + kMethods) + method);
}

// Guarda un angulo despues de dejarlo entre -pi y pi. Cambian los puntos de retorno: si se paso por arriba o por abajo, donde siguen los dos, y el de guardarlo.
struct AngleStore {
    std::uint32_t back_over, back_under, resume, back_stored;

    bool run(Cpu &c, std::uint32_t depth, std::uint32_t object, Float angle) const {  // false = no volvio
        Guest g{&c, depth};
        cost(c, 7);
        const bool over = !less_or_equal(c, angle, kHalfTurn);
        bool under = false;
        if (!over) {
            cost(c, 7);
            under = less(c, angle, kMinusHalfTurn);
        }
        if (over || under) {
            const Float shifted = over ? g.add(kHalfTurn, angle) : g.sub(angle, kHalfTurn);
            cost(c, 5);
            if (!call_game(c, depth, fn::forward_to_fmodf_0011D2A0, over ? back_over : back_under, shifted, kWholeTurn)) return false;
            angle = over ? g.sub(Float{c.f[0]}, kHalfTurn) : g.add(kHalfTurn, Float{c.f[0]});
            c.f[12] = angle.bits;  // si corta, la traduccion lo busca ahi
            cost(c, 5);
            if (cut_point(c, resume)) return false;
        }
        cost(c, 4);
        return call_game(c, depth, angle_method(g, object, kSetAngle), back_stored, object, angle);
    }
};

// ---- El modo de la pelea ----

// fight_camera_mode_04_pair_002868F0(a0 = camara_pelea): un cuadro de la camara con los dos luchadores. Donde querria estar lo dice fight_camera_compute_eye_target_pair_002873A0; aca se
// decide que tan rapido va, segun lo que haga cada uno:
//   - alguno da un paso o una embestida de costado: aprieta el paso de a poco;
//   - si no, y recien empezo a seguirlos (camara_pelea::paso_modo es aca un reloj que baja desde kStepAtStart): va a una rapidez fija. Un paso de costado corta ese reloj;
//   - se estan saliendo del cuadro: por los costados, si ademas alguno se aleja del medio; por arriba, siempre. Aprieta el paso, pero mas despacio;
//   - si no, la rapidez comun.
// Al final separa el ojo del objetivo y de los dos luchadores. Con los dos encimados el ojo no se mueve: solo el objetivo.
// MOD-HOOK: que tan rapido sigue la camara a la pelea. La rapidez comun y las dos metas son dato::camara_rapidez_*; aca estan kSidestepGain y kOffScreenGain, cuanto se acerca por
// MOD-HOOK: cuadro a esas metas; kSpeedAtStart, la rapidez fija del comienzo; kSideMargin y kTopMargin, a cuantos puntos del borde se esta saliendo;
// MOD-HOOK: kEyeStays, desde que separacion se mueve el ojo; kLeastDistance, lo mas cerca que queda el ojo de cada uno.
struct FightView {
    static constexpr Float kEyeStays{f32(5.0f)}, kSideMargin{f32(200.0f)}, kTopMargin{f32(100.0f)}, kLeavesMiddle{f32(0.25f)}, kGoesToMiddle{f32(-0.25f)};
    static constexpr Float kSidestepGain{f32(0.02f)}, kOffScreenGain{f32(0.005f)}, kSpeedAtStart{f32(0.03f)}, kLeastDistance{f32(40.0f)};
    static constexpr Float kTwo{f32(2.0f)}, kHalf{f32(0.5f)}, kScreenOrigin{f32(2048.0f)};  // el GS cuenta los puntos desde 2048
    static constexpr OriginalFrame kFrame{928u, 16u, 8u, true};
    static constexpr std::uint32_t kY = 4u, kZ = 8u, kW = 12u, kRow = 16u, kNodePosition = 48u;
    // En la pila del original (los puntos son Vec4; las matrices, Mat4).
    static constexpr std::uint32_t kFlatGap = 368u, kBetween = 448u, kHalved = 464u, kHalfway = 480u, kSecondView = 496u, kFirstView = 512u, kProduct = 528u, kSecondNow = 656u, kFirstNow = 672u,
                                   kSecondScreen = 688u, kFirstScreen = 704u, kProjection = 720u, kWantedTarget = 784u, kWantedEye = 800u, kSecondFlat = 816u, kFirstFlat = 832u,
                                   kSecondPoint = 848u, kFirstPoint = 864u, kTargetGoal = 880u, kEyeGoal = 896u;
    static constexpr std::uint32_t kOffScreenTargetGain = 912u, kOffScreenEyeGain = 916u, kSidestepTargetGain = 920u, kSidestepEyeGain = 924u;
    static constexpr Approach kEye{camara_pelea::ojo, kEyeGoal, 288u, 256u, 272u, 240u, 0x00287184u, 0x00287194u, 0x002871A0u, 0x002871B0u, 0x002871BCu, 0x00287284u, 2, 1};
    static constexpr Approach kTarget{camara_pelea::objetivo, kTargetGoal, 224u, 192u, 208u, 176u, 0x002872CCu, 0x002872DCu, 0x002872E8u, 0x002872F8u, 0x00287304u, 0x00287318u, 2, 1};

    Cpu &c;
    std::uint32_t depth, camera, frame;
    Guest g{&c, depth};
    std::uint64_t &first = c.r[s2].d[0], &second = c.r[s1].d[0];  // los que pelean; desde find_moves, hacia donde va cada uno (1: se aleja del medio, -1: vuelve, 0: ninguna)
    std::uint64_t &above = c.r[s3].d[0], &beside = c.r[s4].d[0], &sidestep = c.r[s5].d[0];  // cuantos se salen por arriba y por los costados; si alguno va de costado

    template <class... A> bool ask(int cycles, std::uint32_t target, std::uint32_t back, A... values) {  // false = no volvio
        cost(c, cycles);
        return call_game(c, depth, target, back, values...);
    }
    Float at(std::uint32_t place) const { return g.read_float(frame + place); }
    Float answer() const { return Float{c.f[0]}; }

    // El primero es el que sigue la camara. Uno que se esta yendo del combate no cuenta (y con uno de menos se lee igual su nodo: ver las notas).
    bool find_fighters() {
        if (!ask(2, fn::get_word_at_88_002B0C20, 0x00286948u, g.read32(camera + camara_pelea::luchador))) return false;
        if (!ask(3, fn::get_word_at_88_002B0C20, 0x00286954u, g.read32(g.read32(camera + camara_pelea::luchador) + luchador::rival))) return false;
        g.write8(camera + camara_pelea::bandera_recien_iniciada, 0u);  // sin choque con el escenario ni distancia minima
        if (!ask(3, fn::object_check_pair_and_update_state_00286490, 0x00286960u, c.r[s0].d[0])) return false;
        const std::uint32_t followed = g.read32(camera + camara_pelea::luchador);
        first = second = 0u;
        cost(c, 4);
        if (followed == 0u) return true;
        if (!ask(2, fn::return_self_if_field_84_zero_002B0C30, 0x00286978u, followed)) return false;
        first = c.r[v0].d[0];
        cost(c, 3);
        if (first == 0u) return true;
        const std::uint32_t rival = g.read32(first + luchador::rival);
        cost(c, 3);
        if (rival == 0u) return true;
        if (!ask(2, fn::return_self_if_field_84_zero_002B0C30, 0x00286998u, rival)) return false;
        second = c.r[v0].d[0];
        cost(c, 1);
        return true;
    }

    // A donde irian el ojo y el objetivo.
    bool find_goals() {
        g.copy128(camera + camara_pelea::ojo, frame + kEyeGoal, v1);
        g.copy128(camera + camara_pelea::objetivo, frame + kTargetGoal, v1);
        const auto read_place = [&](std::uint64_t fighter, std::uint32_t point, std::uint32_t flat, std::uint32_t height) {
            g.copy128(g.read32(fighter + luchador::puntero_nodo) + kNodePosition, frame + point, v1);
            g.copy128(frame + point, frame + flat, v1);
            g.write_float(frame + flat + kY, g.read_float(height));
        };
        read_place(first, kFirstPoint, kFirstFlat, from_gp(c, gp_::camara_separacion_altura_primero));
        read_place(second, kSecondPoint, kSecondFlat, from_gp(c, gp_::camara_separacion_altura_segundo));
        const Float x = g.sub(at(kFirstFlat), at(kSecondFlat)), y = g.sub(at(kFirstFlat + kY), at(kSecondFlat + kY));
        write_point(g, frame + kFlatGap, x, y, g.sub(at(kFirstFlat + kZ), at(kSecondFlat + kZ)));
        if (!ask(57, fn::vec3_length_00323E30, 0x00286A80u, frame + kFlatGap)) return false;
        c.f[20] = c.f[0];
        write_origin(g, frame + kWantedEye);
        write_origin(g, frame + kWantedTarget);
        if (!ask(16, fn::fight_camera_compute_eye_target_pair_002873A0, 0x00286AC0u, c.r[s0].d[0], frame + kWantedEye, frame + kWantedTarget, frame + kFirstPoint, frame + kSecondPoint))
            return false;
        g.copy128(frame + kWantedTarget, frame + kTargetGoal, v1);
        cost(c, 7);
        if (less_or_equal(c, Float{c.f[20]}, kEyeStays)) return true;
        g.copy128(frame + kWantedEye, frame + kEyeGoal, v0);
        cost(c, 3);
        return !cut_point(c, 0x00286ADCu);
    }

    // Donde cae cada uno en la pantalla, y cuantos se estan saliendo. El borde de abajo no se mira.
    bool look_at_screen() {
        const std::uint32_t rig = g.read32(current_combat(c) + combate::camara);
        if (!ask(5, fn::mat4_multiply_00322740, 0x00286AF0u, frame + kProduct, rig, rig + camara::proyeccion_presentada)) return false;
        if (!ask(2, fn::mat4_set_identity_00322CE0, 0x00286AF8u, frame + kProjection)) return false;
        for (std::uint32_t row = 0u; row < 4u; ++row) g.copy128(frame + kProduct + row * kRow, frame + kProjection + row * kRow, v0);
        if (!ask(13, fn::vec4_transform_mat4_003239D0, 0x00286B2Cu, frame + kFirstView, frame + kFirstPoint, frame + kProjection)) return false;
        g.copy128(frame + kFirstView, frame + kFirstScreen, v0);
        if (!ask(6, fn::vec4_transform_mat4_003239D0, 0x00286B44u, frame + kSecondView, frame + kSecondPoint, frame + kProjection)) return false;
        g.copy128(frame + kSecondView, frame + kSecondScreen, v0);
        std::uint32_t &first_x = c.f[22], &first_y = c.f[21], &second_x = c.f[23], &second_y = c.f[20];
        if (!ask(3, fn::get_constant_512_float_00352680, 0x00286B50u)) return false;
        second_x = g.div(answer(), kTwo).bits;  // por ahora, el centro de la pantalla
        if (!ask(8, fn::return_float_512_00352670, 0x00286B70u)) return false;
        beside = 0u;
        const Float center_x{second_x}, center_y = g.div(answer(), kTwo), first_w = at(kFirstScreen + kW), second_w = at(kSecondScreen + kW);
        const Float down_1 = g.div(at(kFirstScreen + kY), first_w), down_2 = g.div(at(kSecondScreen + kY), second_w), across_2 = g.div(at(kSecondScreen), second_w);
        const Float from_1 = g.sub(down_1, kScreenOrigin), from_2 = g.sub(down_2, kScreenOrigin), across_1 = g.div(at(kFirstScreen), first_w);
        first_y = g.add(center_y, from_1).bits;
        first_x = g.add(center_x, g.sub(across_1, kScreenOrigin)).bits;
        const Float side_2 = g.sub(across_2, kScreenOrigin);
        second_y = g.add(center_y, from_2).bits;
        second_x = g.add(center_x, side_2).bits;
        if (!ask(25, fn::get_screen_width_512_float_003526F0, 0x00286BD4u)) return false;
        const auto check_sides = [&](Float x, std::uint32_t cut) {  // f0 sigue siendo el ancho
            cost(c, 7);
            if (less_or_equal(c, g.sub(x, kSideMargin), kZero)) {
                ++beside;
                cost(c, 3);
                return !cut_point(c, cut);
            }
            cost(c, 4);
            if (!less(c, g.add(kSideMargin, x), answer())) {
                ++beside;
                cost(c, 2);
            }
            return true;
        };
        if (!check_sides(Float{first_x}, 0x00286C08u) || !check_sides(Float{second_x}, 0x00286C3Cu)) return false;
        above = 0u;
        if (!ask(2, fn::video_mode_screen_height_003526C0, 0x00286C44u)) return false;
        for (const std::uint32_t y : {first_y, second_y}) {
            cost(c, 8);
            if (!less_or_equal(c, g.sub(Float{y}, kTopMargin), kZero)) continue;
            ++above;
            cost(c, 2);
        }
        return true;
    }

    // La accion de este luchador es un paso o una embestida de costado?
    bool goes_sideways(std::uint64_t fighter) {
        using namespace accion_luchador;
        return is_one_of(c, g.read16(fighter + luchador::accion), {paso_lateral_arriba, paso_lateral_abajo, embestida_lateral_arriba, embestida_lateral_abajo});
    }

    // Hacia donde va un luchador: compara lo que se movio desde el cuadro anterior con la direccion que lo aleja del medio. Deja 1, -1 o 0 en `goes`.
    struct Mover {
        std::uint32_t now, before;                                                   // donde esta (en la pila) y donde estaba (en camara_pelea)
        std::uint32_t step, step_unit, step_copy, outward, outward_unit, outward_copy;  // en la pila
        std::uint32_t back_step, back_outward, back_dot, cut;
        int step_cycles, outward_cycles;
    };
    static constexpr Mover kFirst{kFirstNow, kFirstBefore, 432u, 352u, 640u, 416u, 336u, 624u, 0x00286E38u, 0x00286E9Cu, 0x00286EC4u, 0x00286EF8u, 34, 25};
    static constexpr Mover kSecond{kSecondNow, kSecondBefore, 400u, 320u, 608u, 384u, 304u, 592u, 0x00286F54u, 0x00286FBCu, 0x00286FE4u, 0x00287018u, 23, 26};
    // El camino hecho, listo para medir su direccion.
    void measure_step(const Mover &who) {
        const Float z = g.sub(at(who.now + kZ), g.read_float(camera + who.before + kZ)), x = g.sub(at(who.now), g.read_float(camera + who.before));
        write_point(g, frame + who.step, x, g.sub(at(who.now + kY), g.read_float(camera + who.before + kY)), z);
        g.copy128(frame + who.step, frame + who.step_unit, v0);
    }
    bool find_direction(const Mover &who, std::uint64_t &goes) {
        if (!ask(who.step_cycles, fn::vec3_normalize_00323F00, who.back_step, frame + who.step_unit)) return false;
        g.copy128(frame + who.step_unit, frame + who.step_copy, v0);
        const Float middle_x{c.f[22]}, middle_y{c.f[21]}, middle_z{c.f[20]};
        const Float z = g.sub(at(who.now + kZ), middle_z), y = g.sub(at(who.now + kY), middle_y);
        write_point(g, frame + who.outward, g.sub(at(who.now), middle_x), y, z);
        g.copy128(frame + who.outward, frame + who.outward_unit, v0);
        if (!ask(who.outward_cycles, fn::vec3_normalize_00323F00, who.back_outward, frame + who.outward_unit)) return false;
        g.copy128(frame + who.outward_unit, frame + who.outward_copy, v0);
        if (!ask(10, fn::vec3_dot_00323DD0, who.back_dot, frame + who.step_copy, frame + who.outward_copy)) return false;
        cost(c, 6);
        if (!less(c, answer(), kLeavesMiddle)) {
            goes = 1u;
            cost(c, 2);
            return !cut_point(c, who.cut);
        }
        cost(c, 6);
        if (less_or_equal(c, answer(), kGoesToMiddle)) {
            goes = word(0xFFFFFFFFu);
            cost(c, 1);
        }
        return true;
    }
    bool find_moves() {
        const bool first_goes_sideways = goes_sideways(first), second_goes_sideways = goes_sideways(second);
        sidestep = first_goes_sideways || second_goes_sideways ? 1u : 0u;
        cost(c, (first_goes_sideways ? 2 : 0) + (second_goes_sideways ? 1 : -1));
        const std::uint32_t first_node = g.read32(first + luchador::puntero_nodo), second_node = g.read32(second + luchador::puntero_nodo);
        g.copy128(first_node + kNodePosition, frame + kFirstNow, a2);
        g.copy128(second_node + kNodePosition, frame + kSecondNow, v1);
        c.r[s6].d[0] = word(frame + kFirstNow + kY);
        c.r[s7].d[0] = word(frame + kSecondNow + kY);
        c.r[s8].d[0] = word(frame + kFirstNow + kZ);
        std::uint64_t &first_goes = first, &second_goes = second;
        first_goes = second_goes = 0u;
        const Float y = g.sub(at(kSecondNow + kY), at(kFirstNow + kY)), x = g.sub(at(kSecondNow), at(kFirstNow));
        write_point(g, frame + kBetween, x, y, g.sub(at(kSecondNow + kZ), at(kFirstNow + kZ)));
        if (!ask(38, fn::vec4_scale_00323B10, 0x00286DB0u, frame + kHalved, frame + kBetween, kHalf)) return false;
        g.copy128(frame + kHalved, frame + kHalfway, v0);
        measure_step(kFirst);
        c.f[20] = g.add(at(kFirstNow + kZ), at(kHalfway + kZ)).bits;  // el punto medio entre los dos
        c.f[21] = g.add(at(kFirstNow + kY), at(kHalfway + kY)).bits;
        c.f[22] = g.add(at(kFirstNow), at(kHalfway)).bits;
        if (!find_direction(kFirst, first_goes)) return false;
        measure_step(kSecond);
        if (!find_direction(kSecond, second_goes)) return false;
        for (std::uint32_t axis = 0u; axis < 12u; axis += 4u) {
            g.write_float(camera + kFirstBefore + axis, at(kFirstNow + axis));
            g.write_float(camera + kSecondBefore + axis, at(kSecondNow + axis));
        }
        cost(c, 14);
        return true;
    }

    // Lleva una de las dos rapideces hacia su meta. `gain`: donde esta la parte que recorre.
    bool speed_up(int cycles, std::uint32_t speed, std::uint32_t goal, std::uint32_t gain, std::uint32_t back) {
        if (!ask(cycles, fn::lerp_with_clamped_t_00289BF0, back, goal, camera + speed, gain)) return false;
        g.write_float(camera + speed, answer());
        return true;
    }
    std::uint32_t put_gain(std::uint32_t place, Float per_frame) {  // devuelve donde quedo
        g.write_float(frame + place, g.mul(per_frame, g.read_float(camera + camara_pelea::dt)));
        return frame + place;
    }
    bool choose_speed() {
        const std::uint32_t clock_at = camera + camara_pelea::paso_modo, step_at = camera + camara_pelea::dt;
        if (sidestep != 0u) {
            g.write_float(clock_at, kZero);
            if (!speed_up(11, kEyeSpeed, from_gp(c, gp_::camara_rapidez_ojo_paso_lateral), put_gain(kSidestepEyeGain, kSidestepGain), 0x00287224u)) return false;
            if (!speed_up(11, kTargetSpeed, from_gp(c, gp_::camara_rapidez_objetivo_paso_lateral), put_gain(kSidestepTargetGain, kSidestepGain), 0x00287250u)) return false;
            cost(c, 2);
            return !cut_point(c, 0x0028713Cu);
        }
        const Float clock = g.read_float(clock_at);
        cost(c, 6);
        if (!less_or_equal(c, clock, kZero)) {
            g.write_float(clock_at, g.sub(clock, g.read_float(step_at)));
            g.write_float(camera + kEyeSpeed, kSpeedAtStart);
            g.write_float(camera + kTargetSpeed, kSpeedAtStart);
            cost(c, 8);
            return !cut_point(c, 0x0028713Cu);
        }
        const bool first_leaves = first == 1u, second_leaves = second == 1u;
        const bool leaving_sideways = beside != 0u && (first_leaves || second_leaves), leaving = leaving_sideways || above != 0u;
        cost(c, 9 + (beside == 0u ? 0 : first_leaves ? 6 : 10) + (leaving_sideways ? 0 : 1));
        if (leaving) {
            if (!speed_up(10, kEyeSpeed, from_gp(c, gp_::camara_rapidez_ojo_fuera_de_cuadro), put_gain(kOffScreenEyeGain, kOffScreenGain), 0x002870E0u)) return false;
            if (!speed_up(11, kTargetSpeed, from_gp(c, gp_::camara_rapidez_objetivo_fuera_de_cuadro), put_gain(kOffScreenTargetGain, kOffScreenGain), 0x0028710Cu)) return false;
            cost(c, 2);
            return true;
        }
        // La parte que recorre es el tiempo del cuadro: a velocidad normal, llega en uno.
        if (!speed_up(4, kEyeSpeed, from_gp(c, gp_::camara_rapidez_ojo_comun), step_at, 0x00287124u)) return false;
        if (!speed_up(5, kTargetSpeed, from_gp(c, gp_::camara_rapidez_objetivo_comun), step_at, 0x00287138u)) return false;
        cost(c, 1);
        return true;
    }

    bool move() {
        cost(c, 8);
        c.f[20] = g.mul(g.read_float(camera + kEyeSpeed), g.read_float(camera + camara_pelea::dt)).bits;
        if (!kEye.run(c, depth, camera, frame)) return false;
        cost(c, 7);
        c.f[20] = g.mul(g.read_float(camera + kTargetSpeed), g.read_float(camera + camara_pelea::dt)).bits;
        return kTarget.run(c, depth, camera, frame);
    }

    bool keep_apart() {
        const std::uint32_t eye = camera + camara_pelea::ojo;
        return ask(5, fn::push_apart_00146250, 0x00287330u, eye, camera + camara_pelea::objetivo, kLeastDistance, kZero) &&
               ask(6, fn::push_apart_00146250, 0x00287348u, eye, frame + kFirstPoint, kLeastDistance, kZero) &&
               ask(6, fn::push_apart_00146250, 0x00287360u, eye, frame + kSecondPoint, kLeastDistance, kZero);
    }

    bool run() {
        const std::uint32_t rival = g.read32(g.read32(camera + camara_pelea::luchador) + luchador::rival);
        leave_in_v1(c, word(rival));
        cost(c, 20);
        if (rival != 0u && !(find_fighters() && find_goals() && look_at_screen() && find_moves() && choose_speed() && move() && keep_apart())) return true;
        for (std::uint32_t i = 0u; i < 4u; ++i) c.f[20 + i] = ld32(frame + 4u * i);
        cost(c, 16);
        return kFrame.close(c);
    }
};

bool fight_camera_mode_04_pair_002868F0(Cpu &c, std::uint32_t depth) {
    const std::uint32_t camera = argument(c, 0), frame = FightView::kFrame.open(c);
    for (std::uint32_t i = 0u; i < 4u; ++i) st32(frame + 4u * i, c.f[20 + i]);
    c.r[s0].d[0] = c.r[a0].d[0];
    return FightView{c, depth, camera, frame}.run();
}

// ---- Cambio de modo (los ayudantes los usan tambien las corrutinas de camera_fight_tasks.cpp) ----

constexpr std::uint32_t kNoCloseup = 0xFFFFu;    // camara_pelea::animacion
constexpr Float kStepAtStart{f32(60.0f)};        // camara_pelea::paso_modo, que en estos modos es un reloj que baja

// La velocidad del tiempo de quien tenga ese control (el combate o un equipo), sin ningun otro cambio pedido.
void set_time_scale(Guest &g, std::uint32_t control, Float scale) {
    constexpr std::uint32_t kScale = 20u, kApplied = 32u, kWanted = 36u, kDuration = 40u;
    g.write32(control + kDuration, 0u);
    g.write32(control + kWanted, 0u);
    g.write8(control + kApplied, 0u);
    g.write_float(control + kScale, scale);
}

// Pone el modo, suelta el primer plano y devuelve el tiempo de la pelea a lo normal.
void enter_camera_mode(Guest &g, std::uint32_t camera, std::uint32_t mode) {
    set_time_scale(g, current_combat(*g.c) + combate::control_escala_tiempo, kOne);
    g.write16(camera + camara_pelea::modo, mode);
    g.write16(camera + camara_pelea::animacion, kNoCloseup);
}

// El velo que tapa la pantalla: su metodo +28 recibe 1 para esconderlo. Al cambiar de modo siempre se lo esconde.
struct Veil {
    std::uint32_t object, hide_method;

    static Veil of_combat(Guest &g) {
        constexpr std::uint32_t kVeil = 132u;
        return of(g, g.read32(current_combat(*g.c) + kVeil));
    }
    static Veil of(Guest &g, std::uint32_t veil) {
        constexpr std::uint32_t kNodeObject = 256u, kNodeObjectTable = 16u, kHideMethod = 28u;
        const std::uint32_t object = g.read32(g.read32(veil) + kNodeObject);
        return {object, g.read32(g.read32(object + kNodeObjectTable) + kHideMethod)};
    }
};

// Oscurece la pantalla detras de los luchadores: le pone la opacidad al velo, lo rehace, lo muestra y hace que tape la pantalla entera. `cycles`: lo gastado hasta la primera llamada. El velo
// queda en s0, donde lo busca la traduccion. false = una llamada no volvio.
struct VeilReturns {
    std::uint32_t opacity, refreshed, shown, covered;
};
bool darken_screen(Cpu &c, std::uint32_t depth, Float opacity, int cycles, const VeilReturns &back) {
    constexpr std::uint32_t kVeil = 132u, kVeilSprite = 8u, kSpriteColor = 192u, kSpriteTable = 8u, kRefreshMethod = 36u;
    Guest g{&c, depth};
    std::uint64_t &veil = c.r[s0].d[0];
    veil = word(g.read32(current_combat(c) + kVeil));
    cost(c, cycles);
    if (!call_game(c, depth, fn::set_float_at_12_0015F010, back.opacity, g.read32(veil + kVeilSprite) + kSpriteColor, opacity)) return false;
    const std::uint32_t sprite = g.read32(veil + kVeilSprite);
    cost(c, 5);
    if (!call_game(c, depth, g.read32(g.read32(sprite + kSpriteTable) + kRefreshMethod), back.refreshed, sprite)) return false;
    const Veil shown = Veil::of(g, u32(veil));
    cost(c, 6);
    if (!call_game(c, depth, shown.hide_method, back.shown, shown.object, 0)) return false;
    cost(c, 3);
    return call_game(c, depth, fn::sprite_fade_set_inset_screen_rect_0015A280, back.covered, veil, from_gp(c, gp_::camara_velo_margen));
}

// Despues de esconder el velo: el modo empieza de cero y la camara vuelve a correr sola.
void restart_camera_mode(Guest &g, std::uint32_t camera) {
    g.write8(camera + camara_pelea::la_mueve_otro, 0u);
    leave_in_v1(*g.c, 1u);
    g.write8(camera + camara_pelea::bandera_recien_iniciada, 1u);
    g.write32(camera + camara_pelea::reloj_modo, 0u);
    g.write32(camera + camara_pelea::espera_cambio_de_lado, 0u);
}

// Lo mismo de punta a punta, para las que no son corrutinas. false = la llamada no volvio.
bool change_camera_mode(Cpu &c, std::uint32_t depth, std::uint32_t camera, std::uint32_t mode, std::uint32_t back) {
    Guest g{&c, depth};
    enter_camera_mode(g, camera, mode);
    const Veil veil = Veil::of_combat(g);
    cost(c, 17);
    if (!call_game(c, depth, veil.hide_method, back, veil.object, 1u)) return false;
    restart_camera_mode(g, camera);
    return true;
}

// Un modo que sigue a un luchador y se quedo sin el: la camara queda quieta. false = la llamada no volvio.
bool stop_following(Cpu &c, std::uint32_t depth, std::uint32_t camera, std::uint32_t back) {
    if (!change_camera_mode(c, depth, camera, modo_camara::quieta, back)) return false;
    st32(camera + camara_pelea::luchador, 0u);
    cost(c, 7);
    return true;
}

// object_reset_state_and_notify_00289870(a0 = camara_pelea): la camara de un combate nuevo: el ojo y el objetivo en el origen, sin temblor, quieta y sin nadie a quien seguir.
bool object_reset_state_and_notify_00289870(Cpu &c, std::uint32_t depth) {
    constexpr OriginalFrame kFrame{64u, 0u, 1u};
    constexpr std::uint32_t kTargetOrigin = 32u, kEyeOrigin = 48u;                      // en la pila
    constexpr std::uint32_t kWord224 = 224u;                                            // no se sabe quien la lee
    Guest g{&c, depth};
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t camera = u32(self), frame = kFrame.open(c);
    c.r[s0].d[0] = self;
    write_origin(g, frame + kEyeOrigin);
    write_origin(g, frame + kTargetOrigin);
    g.write32(camera + camara_pelea::reloj_modo, 0u);
    g.copy128(frame + kEyeOrigin, camera + camara_pelea::ojo, a2);
    g.copy128(frame + kTargetOrigin, camera + camara_pelea::objetivo, v0);
    g.copy128(camera + camara_pelea::ojo, camera + camara_pelea::ojo_anterior, v0);
    g.write32(camera + camara_pelea::temblor, 0u);
    g.write32(camera + camara_pelea::temblor_caida, 0u);
    enter_camera_mode(g, camera, modo_camara::quieta);
    const Veil veil = Veil::of_combat(g);
    cost(c, 39);
    if (!call_game(c, depth, veil.hide_method, 0x0028990Cu, veil.object, 1u)) return true;
    restart_camera_mode(g, camera);
    g.write32(camera + camara_pelea::luchador, 0u);
    g.write32(camera + kWord224, 0u);
    cost(c, 12);
    return kFrame.close(c);
}

// ---- A quien sigue la camara ----

// fight_camera_follow_pair_00287B50(a0 = camara_pelea, a1 = luchador): modo de la pelea, siguiendo a a1 y a su rival. Si la camara estaba quieta (modo 0, al empezar) ademas
// decide de que costado mirar y se para de golpe en su lugar; desde cualquier otro modo llega de a poco.
// La pregunta para no empezar de nuevo mira si la camara ya sigue al *rival* de a1, no a a1: pedirlo dos veces con el mismo luchador borra lo que la camara recordaba.
bool fight_camera_follow_pair_00287B50(Cpu &c, std::uint32_t depth) {
    constexpr OriginalFrame kFrame{128u, 0u, 3u};
    constexpr std::uint32_t kTarget = 64u, kEye = 80u, kOrigin = 96u;
    constexpr std::uint32_t kNoSide = 0xFFFFu;
    constexpr std::uint32_t kClock20 = 20u;                     // reloj de otros modos
    constexpr std::uint32_t kFirstCode = 1u, kSecondCode = 2u;  // luchador::codigo_vigente
    Guest g{&c, depth};
    std::uint64_t &was_still = c.r[s0].d[0], &fighter = c.r[s1].d[0], &self = c.r[s2].d[0];
    const std::uint32_t camera = argument(c, 0), frame = kFrame.open(c), mode = g.read16(camera + camara_pelea::modo);
    self = c.r[a0].d[0];
    fighter = c.r[a1].d[0];
    was_still = mode == modo_camara::quieta ? 1u : 0u;
    cost(c, 12);
    if (mode != modo_camara::pelea) {
        if (!change_camera_mode(c, depth, camera, modo_camara::pelea, 0x00287CB8u)) return true;
        g.write_float(camera + camara_pelea::paso_modo, kStepAtStart);
        cost(c, 8);
        if (cut_point(c, 0x00287B80u)) return true;
    }
    const std::uint32_t followed = g.read32(camera + camara_pelea::luchador);
    leave_in_v1(c, word(followed));
    cost(c, 4);
    bool snapped = false;
    if (g.read32(fighter + luchador::rival) != followed) {
        write_origin(g, frame + kOrigin);
        g.write32(camera + camara_pelea::luchador, u32(fighter));
        g.copy128(frame + kOrigin, camera + camara_pelea::posicion_previa_b, a2);
        g.copy128(frame + kOrigin, camera + camara_pelea::posicion_previa_a_x, a2);
        g.write16(camera + camara_pelea::tiempo_modo, 0xFFFFu);
        g.write32(camera + kClock20, 0u);
        g.write_float(camera + kEyeSpeed, kOne);
        g.write_float(camera + kTargetSpeed, kOne);
        for (std::uint32_t offset = kFirstBefore; offset < kSecondBefore + 12u; offset += 4u) g.write32(camera + offset, 0u);
        g.write_float(camera + camara_pelea::paso_modo, kStepAtStart);
        g.write16(camera + kSide, kNoSide);
        leave_in_v1(c, kNoSide);
        leave_in_f0(c, kOne);
        cost(c, 27);
        if (was_still != 0u) {
            const auto set_code = [&](std::uint32_t who, std::uint32_t code) {
                g.write16(who + luchador::codigo_vigente, code);
                g.write16(who + luchador::codigo_pendiente, code);
            };
            set_code(u32(fighter), kFirstCode);
            set_code(g.read32(fighter + luchador::rival), kSecondCode);
            const std::uint32_t now = g.read32(camera + camara_pelea::luchador);
            leave_in_v1(c, word(now));
            cost(c, 10);
            if (now != 0u) {
                write_origin(g, frame + kEye);
                write_origin(g, frame + kTarget);
                cost(c, 14);
                if (!call_game(c, depth, fn::fight_camera_compute_eye_target_pair_002873A0, 0x00287C5Cu, self, frame + kEye, frame + kTarget, 0, 0)) return true;
                g.copy128(frame + kEye, camera + camara_pelea::ojo, v1);
                g.copy128(frame + kTarget, camera + camara_pelea::objetivo, v1);
                cost(c, 6);
                snapped = true;
            }
        }
    }
    cost(c, snapped ? 5 : 6);
    return kFrame.close(c);
}

// fight_camera_follow_single_002883E0(a0 = camara_pelea, a1 = luchador): modo de un solo luchador. Solo hace caso a los del primer equipo.
bool fight_camera_follow_single_002883E0(Cpu &c, std::uint32_t depth) {
    constexpr OriginalFrame kFrame{64u, 0u, 2u};
    constexpr std::uint32_t kTeamNumber = 60u, kPosition = 48u;
    Guest g{&c, depth};
    std::uint64_t &fighter = c.r[s0].d[0], &self = c.r[s1].d[0];
    const std::uint32_t camera = argument(c, 0);
    kFrame.open(c);
    self = c.r[a0].d[0];
    fighter = c.r[a1].d[0];
    cost(c, 8);
    if (!call_game(c, depth, fn::get_word_at_88_002B0C20, 0x00288400u, fighter)) return true;
    const std::uint32_t team = g.read16(c.r[v0].d[0] + kTeamNumber);
    leave_in_v1(c, team);
    cost(c, 3);
    if (team == 0u) {
        const std::uint32_t mode = g.read16(camera + camara_pelea::modo);
        leave_in_v1(c, mode);
        cost(c, 4);
        if (mode != modo_camara::un_luchador) {
            if (!change_camera_mode(c, depth, camera, modo_camara::un_luchador, 0x00288468u)) return true;
            g.copy128(g.read32(fighter + luchador::puntero_nodo) + kPosition, camera + camara_pelea::posicion_previa_a_x, v1);
            g.write_float(camera + camara_pelea::rapidez_seguimiento, kZero);
            cost(c, 10);
            if (cut_point(c, 0x0028841Cu)) return true;
        }
        g.write32(camera + camara_pelea::luchador, u32(fighter));
        cost(c, 2);
    }
    cost(c, 5);
    return kFrame.close(c);
}

// ---- La entrada ----
//
// El plano sale de la curva por la que entra el luchador (luchador::curva_seguida): la camara se para a kArm de el, hacia el lado por el que viene (de la punta final de la curva a la del
// comienzo) y kEyeRaise mas arriba, y mira la punta final, kTargetRaise mas arriba que los pies del luchador.
// Lo que cambia entre las dos funciones que lo usan son los lugares de la pila, los puntos de retorno y los ciclos.
// MOD-HOOK: encuadre de la entrada: kArm, a que distancia del luchador se para la camara; kEyeRaise y kTargetRaise, cuanto mas arriba quedan el ojo y el objetivo.
struct EntranceShot {
    static constexpr Float kArm{f32(40.0f)}, kEyeRaise{f32(30.0f)}, kTargetRaise{f32(10.0f)};
    static constexpr std::uint32_t kY = 4u, kZ = 8u, kNodePosition = 48u;
    static constexpr int kLastSpan = -1;  // de que tramo de la curva: el ultimo

    std::uint32_t start, end, gap, unit, direction, arm, arm_copy, body, eye;  // en la pila del original
    std::uint32_t back_start, back_end, back_unit, back_arm;                   // retornos
    int start_cycles, unit_cycles;

    // Con la curva en s0; al terminar s0 es el nodo del luchador, que es donde los busca la traduccion. `fighter`: como se lee a quien sigue. false = no volvio.
    template <class Fighter> bool run(Cpu &c, std::uint32_t depth, std::uint32_t frame, std::uint32_t eye_out, std::uint32_t target_out, Fighter fighter) const {
        Guest g{&c, depth};
        const std::uint64_t curve = c.r[s0].d[0];
        const auto at = [&](std::uint32_t place) { return g.read_float(frame + place); };
        cost(c, start_cycles);
        if (!call_game(c, depth, fn::math_curve_evaluate_point_at_param_001479B0, back_start, frame + start, curve, kLastSpan, kZero)) return false;
        cost(c, 6);
        if (!call_game(c, depth, fn::math_curve_evaluate_point_at_param_001479B0, back_end, frame + end, curve, kLastSpan, kOne)) return false;
        const std::uint32_t node = g.read32(fighter() + luchador::puntero_nodo);
        c.r[s0].d[0] = word(node);
        const Float x = g.sub(at(start), at(end)), y = g.sub(at(start + kY), at(end + kY));
        write_point(g, frame + gap, x, y, g.sub(at(start + kZ), at(end + kZ)));
        g.copy128(frame + gap, frame + unit, v0);
        cost(c, unit_cycles);
        if (!call_game(c, depth, fn::vec3_normalize_00323F00, back_unit, frame + unit)) return false;
        g.copy128(frame + unit, frame + direction, v0);
        cost(c, 12);
        if (!call_game(c, depth, fn::vec4_scale_00323B10, back_arm, frame + arm, frame + direction, kArm)) return false;
        g.copy128(frame + arm, frame + arm_copy, a0);
        g.copy128(node + kNodePosition, frame + body, v1);
        const Float eye_x = g.add(at(body), at(arm_copy)), eye_y = g.add(at(body + kY), at(arm_copy + kY));
        write_point(g, frame + eye, eye_x, eye_y, g.add(at(body + kZ), at(arm_copy + kZ)));
        g.copy128(frame + eye, eye_out, v1);
        g.copy128(frame + end, target_out, v1);
        g.write_float(target_out + kY, g.read_float(node + kNodePosition + kY));
        raise(g, eye_out, kEyeRaise);
        leave_in_f0(c, raise(g, target_out, kTargetRaise));
        return true;
    }
    static Float raise(Guest &g, std::uint32_t point, Float by) {  // devuelve la altura nueva
        const Float height = g.sub(g.read_float(point + kY), by);
        g.write_float(point + kY, height);
        return height;
    }
};

// fight_camera_place_on_entrance_curve_002888E0(a0 = camara_pelea, a1 = luchador, a2 = curva): pone el ojo y el objetivo de golpe en el plano de la entrada.
bool fight_camera_place_on_entrance_curve_002888E0(Cpu &c, std::uint32_t depth) {
    constexpr OriginalFrame kFrame{208u, 0u, 3u};
    static constexpr EntranceShot kShot{192u, 176u, 80u, 64u, 96u, 112u, 128u, 144u, 160u, 0x00288914u, 0x0028892Cu, 0x00288988u, 0x002889B8u, 13, 23};
    std::uint64_t &curve = c.r[s0].d[0], &self = c.r[s1].d[0], &fighter = c.r[s2].d[0];
    const std::uint32_t camera = argument(c, 0), frame = kFrame.open(c);
    self = c.r[a0].d[0];
    fighter = c.r[a1].d[0];
    curve = c.r[a2].d[0];
    if (!kShot.run(c, depth, frame, camera + camara_pelea::ojo, camera + camara_pelea::objetivo, [&] { return u32(fighter); })) return true;
    cost(c, 48);
    return kFrame.close(c);
}

// fight_camera_update_rising_entrance_shot_002886C0(a0 = camara_pelea, a1 = ojo, a2 = objetivo): a donde querria ir la camara en un cuadro de la entrada: el plano de la curva, pero
// empezando kDescent mas arriba y bajando hasta su lugar en kDescentTime cuadros (el nombre dice "subir", pero menos Y es mas alto). Mientras tanto la camara no choca con el escenario.
// Sin curva no escribe nada. Si el luchador se esta yendo del combate, la busca igual, en la direccion 17004.
// MOD-HOOK: la bajada de la camara en la entrada: kDescent, desde cuanto mas arriba; kDescentTime, en cuantos cuadros.
bool fight_camera_update_rising_entrance_shot_002886C0(Cpu &c, std::uint32_t depth) {
    constexpr OriginalFrame kFrame{224u, 0u, 4u};
    static constexpr EntranceShot kShot{208u, 192u, 96u, 80u, 112u, 128u, 144u, 160u, 176u, 0x00288710u, 0x00288728u, 0x00288788u, 0x002887B8u, 6, 24};
    constexpr Float kDescent{f32(20.0f)}, kDescentTime{f32(60.0f)};
    Guest g{&c, depth};
    std::uint64_t &curve = c.r[s0].d[0], &target_out = c.r[s1].d[0], &eye_out = c.r[s2].d[0], &self = c.r[s3].d[0];
    const std::uint32_t camera = argument(c, 0), frame = kFrame.open(c), clock_at = camera + kShotClock;
    self = c.r[a0].d[0];
    eye_out = c.r[a1].d[0];
    target_out = c.r[a2].d[0];
    cost(c, 11);
    if (!call_game(c, depth, fn::return_self_if_field_84_zero_002B0C30, 0x002886ECu, g.read32(camera + camara_pelea::luchador))) return true;
    curve = word(g.read32(c.r[v0].d[0] + luchador::curva_seguida));
    cost(c, 3);
    if (curve != 0u) {
        const std::uint32_t eye = u32(eye_out), target = u32(target_out);
        g.write8(camera + camara_pelea::bandera_recien_iniciada, 0u);
        if (!kShot.run(c, depth, frame, eye, target, [&] { return g.read32(camera + camara_pelea::luchador); })) return true;
        const Float above = g.mul(kDescent, g.sub(kOne, g.div(g.read_float(clock_at), kDescentTime)));
        EntranceShot::raise(g, eye, above);
        EntranceShot::raise(g, target, above);
        const std::uint32_t combat = current_combat(c);
        const Float clock = g.add(g.read_float(clock_at), g.read_float(combat + combate::dt));
        g.write_float(clock_at, clock);
        leave_in_v1(c, word(combat));
        leave_in_f0(c, clock);
        cost(c, 64);
        if (!less_or_equal(c, clock, kDescentTime)) {
            g.write_float(clock_at, kDescentTime);
            cost(c, 1);
        }
    }
    cost(c, 7);
    return kFrame.close(c);
}

// fight_camera_mode_02_002884B0(a0 = camara_pelea): el modo de la entrada: se acerca de a poco al plano de la curva. Sin luchador la camara queda quieta.
// MOD-HOOK: kShare: que parte de lo que falta recorren el ojo y el objetivo por cuadro en la entrada.
bool fight_camera_mode_02_002884B0(Cpu &c, std::uint32_t depth) {
    constexpr OriginalFrame kFrame{208u, 16u, 1u};
    constexpr std::uint32_t kTargetGoal = 176u, kEyeGoal = 192u;  // en la pila
    static constexpr Approach kWays[] = {
        {camara_pelea::ojo, kEyeGoal, 160u, 128u, 144u, 112u, 0x0028855Cu, 0x0028856Cu, 0x00288578u, 0x00288588u, 0x00288594u, 0x00288608u, 2, 1},
        {camara_pelea::objetivo, kTargetGoal, 96u, 64u, 80u, 48u, 0x00288658u, 0x00288668u, 0x00288674u, 0x00288684u, 0x00288690u, 0x002886A4u, 2, 1}};
    constexpr Float kShare{f32(0.07f)};
    Guest g{&c, depth};
    std::uint64_t &self = c.r[s0].d[0];
    const std::uint32_t camera = argument(c, 0), frame = kFrame.open(c);
    st32(frame, c.f[20]);
    self = c.r[a0].d[0];
    cost(c, 7);
    if (g.read32(camera + camara_pelea::luchador) == 0u) {
        if (!stop_following(c, depth, camera, 0x002885E0u)) return true;
        cost(c, 1);
    } else {
        g.copy128(camera + camara_pelea::ojo, frame + kEyeGoal, v0);
        g.copy128(camera + camara_pelea::objetivo, frame + kTargetGoal, v0);
        cost(c, 16);
        if (!call_game(c, depth, fn::fight_camera_update_rising_entrance_shot_002886C0, 0x0028850Cu, self, frame + kEyeGoal, frame + kTargetGoal)) return true;
        for (const Approach &way : kWays) {
            c.f[20] = g.mul(kShare, g.read_float(camera + camara_pelea::dt)).bits;
            leave_in_v1(c, word(kShare.bits));
            leave_in_f0(c, kZero);
            cost(c, &way == kWays ? 10 : 9);
            if (!way.run(c, depth, camera, frame)) return true;
        }
    }
    c.f[20] = ld32(frame);
    cost(c, 4);
    return kFrame.close(c);
}

// ---- El medidor lleno ----

// fight_camera_start_gauge_full_00285340(a0 = camara_pelea, a1 = luchador): el plano del que acaba de llenar el medidor. Apaga el fundido que hubiera, saca el control a los dos y deja el
// tiempo de la pelea a velocidad normal (el que se frena es solo el rival: ver el modo).
// MOD-HOOK: donde empieza el plano de medidor lleno y se saca el control: combate::control_bloqueado.
bool fight_camera_start_gauge_full_00285340(Cpu &c, std::uint32_t depth) {
    constexpr OriginalFrame kFrame{80u, 0u, 2u};
    constexpr std::uint32_t kNoColorNow = 64u, kNoColorLater = 48u;                                                   // en la pila
    constexpr std::uint32_t kScreenFade = 128u;                                                                       // de combate; lo arma object_reset_child_and_notify_0027B9C0
    constexpr std::uint32_t kFadeClock = 0u, kFadeSpeed = 4u, kFadeTo = 16u, kFadeFrom = 32u, kFadeColor = 48u;
    Guest g{&c, depth};
    std::uint64_t &fighter = c.r[s0].d[0], &self = c.r[s1].d[0];
    const std::uint32_t camera = argument(c, 0), frame = kFrame.open(c), mode = g.read16(camera + camara_pelea::modo);
    self = c.r[a0].d[0];
    fighter = c.r[a1].d[0];
    cost(c, 9);
    if (mode != modo_camara::medidor_lleno) {
        if (!change_camera_mode(c, depth, camera, modo_camara::medidor_lleno, 0x00285438u)) return true;
        cost(c, 6);
        if (cut_point(c, 0x00285364u)) return true;
    }
    g.write32(camera + camara_pelea::luchador, u32(fighter));
    g.write_float(camera + kShotClock, kZero);
    for (std::uint32_t i = 0u; i < 16u; i += 4u) {
        g.write_float(frame + kNoColorNow + i, kZero);
        g.write_float(frame + kNoColorLater + i, kZero);
    }
    const auto fade = [&] { return g.read32(g.read32(current_combat(c) + kScreenFade)); };
    g.copy128(frame + kNoColorNow, fade() + kFadeColor, a3);
    const std::uint32_t now = fade();
    g.copy128(now + kFadeColor, now + kFadeFrom, a2);
    g.write_float(now + kFadeClock, kZero);
    g.copy128(frame + kNoColorLater, now + kFadeTo, a0);
    g.write_float(fade() + kFadeSpeed, kZero);
    g.write8(current_combat(c) + combate::control_bloqueado, 1u);
    set_time_scale(g, current_combat(c) + combate::control_escala_tiempo, kOne);
    leave_in_v1(c, word(kOne.bits));
    cost(c, 41);
    return kFrame.close(c);
}

// fight_camera_mode_08_gauge_full_00284EF0(a0 = camara_pelea): la camara gira media vuelta alrededor del que lleno el medidor mientras se le acerca y sube; el rival queda casi quieto y un
// velo a medio tapar oscurece la pantalla. Al terminar vuelve a seguir la pelea, ya puesta en su lugar, y devuelve el control. Sin luchador la camara queda quieta.
// El plano dura lo mismo aunque la pelea vaya mas lenta: su reloj avanza con dato::paso_tiempo_combate.
// MOD-HOOK: plano de medidor lleno. Cuanto dura: dato::camara_medidor_duracion (200 cuadros). El recorrido, de ..._desde a ..._hasta: dato::camara_medidor_ojo_altura_*,
// MOD-HOOK: camara_medidor_objetivo_altura_* y camara_medidor_distancia_*; camara_medidor_giro, cuanto gira, y camara_medidor_giro_inicial, desde donde.
// MOD-HOOK: kRivalSpeed, a que velocidad queda el rival mientras tanto (0,05); dato::camara_medidor_velo_opacidad, cuanto tapa el velo.
struct GaugeFullShot {
    static constexpr OriginalFrame kFrame{464u, 16u, 4u};
    static constexpr Float kRivalSpeed{f32(0.05f)}, kQuarterTurn{f32(1.5707964f)};
    static constexpr std::uint32_t kY = 4u, kZ = 8u, kNodePosition = 48u;
    static constexpr std::uint32_t kAngleTable = dato::tv_angulo, kAngleTableAt = 4u, kSetAngle = 12u;  // el angulo se guarda entre -pi y pi
    // En la pila del original (los puntos son Vec4; las matrices, Mat4).
    static constexpr std::uint32_t kTurn = 96u, kBodyPlace = 160u, kEye = 224u, kTurnCopy = 240u, kBodyTurn = 304u, kLocalEye = 368u, kBodyEye = 384u, kTurnedEye = 400u, kArm = 416u,
                                   kTarget = 432u, kAngle = 448u, kSwing = 456u;

    Cpu &c;
    std::uint32_t depth, camera, frame;
    Guest g{&c, depth};
    std::uint64_t &alive = c.r[s2].d[0], &self = c.r[s3].d[0];

    template <class... A> bool ask(int cycles, std::uint32_t target, std::uint32_t back, A... values) {  // false = no volvio
        cost(c, cycles);
        return call_game(c, depth, target, back, values...);
    }
    std::uint64_t answer() const { return c.r[v0].d[0]; }
    Float at(std::uint32_t place) const { return g.read_float(frame + place); }

    // El tiempo del equipo contrario al del que lleno el medidor. Cada equipo empieza con su propio control de tiempo.
    bool set_rival_speed(int cycles, Float speed, std::uint32_t back_team, std::uint32_t back_other) {
        if (!ask(cycles, fn::get_word_at_88_002B0C20, back_team, alive) || !ask(2, fn::combat_get_opposite_team_0028A690, back_other, answer())) return false;
        set_time_scale(g, u32(answer()), speed);
        return true;
    }
    bool darken() {
        if (!ask(4, fn::return_self_if_field_84_zero_002B0C30, 0x00284F2Cu, g.read32(camera + camara_pelea::luchador))) return false;
        alive = answer();
        return darken_screen(c, depth, g.read_float(from_gp(c, gp_::camara_medidor_velo_opacidad)), 7, {0x00284F48u, 0x00284F5Cu, 0x00284F74u, 0x00284F80u});
    }

    // Donde va el ojo antes de girar: a que distancia y a que altura del luchador segun cuanto paso del plano. Deja el objetivo y el angulo.
    bool aim() {
        const Float progress = g.div(g.read_float(camera + kShotClock), Guest::from_int(u32(c.r[s0].d[0])));
        const auto along = [&](std::uint32_t from, std::uint32_t to) {
            const Float start = g.read_float(from);
            return g.mul_add(start, progress, g.sub(g.read_float(to), start));
        };
        const std::uint32_t node = g.read32(g.read32(camera + camara_pelea::luchador) + luchador::puntero_nodo);
        c.r[s1].d[0] = word(node);
        g.copy128(node + kNodePosition, frame + kTarget, a3);
        c.f[21] = along(dato::camara_medidor_ojo_altura_desde, dato::camara_medidor_ojo_altura_hasta).bits;
        c.f[20] = along(dato::camara_medidor_distancia_desde, dato::camara_medidor_distancia_hasta).bits;
        const Float raise = along(dato::camara_medidor_objetivo_altura_desde, dato::camara_medidor_objetivo_altura_hasta);
        g.write_float(frame + kTarget + kY, g.add(at(kTarget + kY), raise));
        g.copy128(frame + kTarget, camera + camara_pelea::objetivo, v0);
        const Float turned = g.mul(g.read_float(dato::camara_medidor_giro), progress);
        if (!set_angle(49, kSwing, turned, 0x002850A8u)) return false;

        // Segun de que lado se ve al luchador (codigo_vigente), gira para un lado o para el otro.
        const bool same_side = g.read16(from_gp(c, gp_::camara_medidor_codigo_de_frente)) == g.read16(g.read32(camera + camara_pelea::luchador) + luchador::codigo_vigente);
        const Float first = g.read_float(dato::camara_medidor_giro_inicial), swing = at(kSwing);
        const Float angle = same_side ? g.add(first, swing) : g.add(kQuarterTurn, g.sub(negated(first), swing));
        cost(c, same_side ? 10 : 15);
        return set_angle(8, kAngle, angle, 0x00285118u);
    }
    bool set_angle(int cycles, std::uint32_t place, Float value, std::uint32_t back) {
        g.write32(frame + place + kAngleTableAt, kAngleTable);
        return ask(cycles, g.read32(kAngleTable + kSetAngle), back, frame + place, value);
    }

    // El ojo: girado primero como el luchador (la matriz de su nodo sin la posicion) y despues lo que manda el plano, y puesto a partir del objetivo.
    bool place_eye() {
        if (!ask(2, fn::mat4_set_identity_cached_00137DB0, 0x00285120u, frame + kTurn)) return false;
        if (!ask(3, fn::mat4_pre_rotate_a_00137D00, 0x0028512Cu, frame + kTurn, frame + kAngle)) return false;
        if (!ask(3, fn::mat4_copy_00137CA0, 0x00285138u, frame + kTurnCopy, answer())) return false;
        if (!ask(3, fn::mat4_copy_00137CA0, 0x00285144u, frame + kBodyPlace, c.r[s1].d[0])) return false;
        if (!ask(2, fn::get_address_at_offset_48_00145530, 0x0028514Cu, frame + kBodyPlace)) return false;
        if (!ask(2, fn::vec4_set_origin_00145500, 0x00285154u, answer())) return false;
        if (!ask(3, fn::mat4_copy_00137CA0, 0x00285160u, frame + kBodyTurn, frame + kBodyPlace)) return false;
        write_point(g, frame + kLocalEye, kZero, Float{c.f[21]}, Float{c.f[20]});
        if (!ask(9, fn::vec4_transform_mat4_003239D0, 0x00285184u, frame + kBodyEye, frame + kLocalEye, frame + kBodyTurn)) return false;
        if (!ask(4, fn::vec4_transform_mat4_003239D0, 0x00285194u, frame + kTurnedEye, frame + kBodyEye, frame + kTurnCopy)) return false;
        g.copy128(frame + kTurnedEye, frame + kArm, a0);
        const Float x = g.add(at(kTarget), at(kArm)), y = g.add(at(kTarget + kY), at(kArm + kY));
        write_point(g, frame + kEye, x, y, g.add(at(kTarget + kZ), at(kArm + kZ)));
        g.copy128(frame + kEye, camera + camara_pelea::ojo, a0);
        return true;
    }

    bool finish() {
        if (!ask(3, fn::fight_camera_return_to_follow_00288BA0, 0x002852ACu, self, g.read32(camera + camara_pelea::luchador))) return false;
        if (!ask(2, fn::object_dispatch_by_state_value_00289400, 0x002852B4u, self)) return false;  // la pone de golpe en su lugar
        const Veil veil = Veil::of_combat(g);
        if (!ask(8, veil.hide_method, 0x002852D4u, veil.object, 1)) return false;
        set_time_scale(g, current_combat(c) + combate::control_escala_tiempo, kOne);
        if (!set_rival_speed(8, kOne, 0x002852F4u, 0x002852FCu)) return false;
        const std::uint32_t combat = current_combat(c);
        g.write8(combat + combate::control_bloqueado, 0u);
        leave_in_v1(c, word(combat));
        cost(c, 8);
        return !cut_point(c, 0x00285238u);
    }

    bool run() {
        g.write_float(camera + camara_pelea::temblor, kZero);
        g.write_float(camera + camara_pelea::temblor_caida, kZero);
        if (!darken() || !set_rival_speed(2, kRivalSpeed, 0x00284F88u, 0x00284F90u)) return false;
        c.r[s0].d[0] = g.read16(dato::camara_medidor_duracion);
        cost(c, 14);
        if (!aim() || !place_eye()) return false;
        const Float clock = g.add(g.read_float(camera + kShotClock), g.read_float(dato::paso_tiempo_combate)), time = Guest::from_int(u32(c.r[s0].d[0]));
        g.write_float(camera + kShotClock, clock);
        leave_in_v1(c, dato::paso_tiempo_combate & 0xFFFF0000u);
        leave_in_f0(c, time);
        cost(c, 34);
        return less_or_equal(c, clock, time) || finish();
    }
};

bool fight_camera_mode_08_gauge_full_00284EF0(Cpu &c, std::uint32_t depth) {
    const std::uint32_t camera = argument(c, 0), frame = GaugeFullShot::kFrame.open(c), fighter = ld32(camera + camara_pelea::luchador);
    st32(frame, c.f[20]);
    st32(frame + 4u, c.f[21]);
    c.r[s3].d[0] = c.r[a0].d[0];
    cost(c, 11);
    if (fighter == 0u) {
        if (!stop_following(c, depth, camera, 0x00285284u)) return true;
        cost(c, 1);
    } else {
        if (!GaugeFullShot{c, depth, camera, frame}.run()) return true;
        cost(c, 2);
    }
    c.f[20] = ld32(frame);
    c.f[21] = ld32(frame + 4u);
    cost(c, 8);
    return GaugeFullShot::kFrame.close(c);
}

// ---- El Big Bang Attack ----

// La camara mientras un luchador lanza un Big Bang Attack, por pasos (paso_camara_bba, en camara_pelea::paso_modo):
//   - prepara_plano: elige un costado del luchador, el que este mas cerca del ojo, y oscurece la pantalla;
//   - acercamiento: con el mundo casi detenido, el ojo va a ese costado y el objetivo, al luchador;
//   - espera_cuadro_golpe: mira al luchador hasta el cuadro de la accion en el que sale el golpe;
//   - camara_lenta_final: el objetivo va hacia el medio entre los dos;
//   - vuelta_a_seguimiento: ya a velocidad normal, vuelve al encuadre de la pelea y le devuelve la camara.
// Mientras el mundo va lento el luchador va kFighterSpeed veces mas rapido que el resto: se mueve a media velocidad en el acercamiento y a la normal despues.
// Los registros s0-s3, f20 y f21 y los lugares de la pila son los del original: si una llamada no vuelve, la traduccion sigue desde ahi.
// MOD-HOOK: la camara del Big Bang Attack. Donde se para: kBeside, a que distancia al costado, y kEyeRaise, a que altura (negativo es arriba); kTargetRaise, a que altura del luchador mira.
// MOD-HOOK: Cuanto dura cada paso: kApproachTime (en cuadros a media velocidad), kHitTime (cuadro de la accion), dato::camara_bba_espera_final y kReturnTime. Cuanto se frena el mundo:
// MOD-HOOK: kWorldAlmostStill y kWorldSlow. Que parte de lo que falta recorre por cuadro: kApproachShare, kWaitShare, kMiddleShare y kReturnShare. dato::camara_bba_velo_opacidad, cuanto oscurece.
struct BigBangShot {
    static constexpr OriginalFrame kFrame{1056u, 16u, 4u};
    static constexpr Float kBeside{f32(30.0f)}, kEyeRaise{f32(-9.0f)}, kTargetRaise{f32(-10.0f)}, kAhead{f32(30.0f)}, kHalf{f32(0.5f)};
    static constexpr Float kWorldAlmostStill{f32(0.0005f)}, kWorldSlow{f32(0.001f)}, kFighterSpeed{f32(1000.0f)}, kApproachPace{f32(0.5f)};
    static constexpr Float kApproachShare{f32(0.4f)}, kWaitShare{f32(0.4f)}, kMiddleShare{f32(0.2f)}, kReturnShare{f32(0.1f)};
    static constexpr Float kApproachTime{f32(15.0f)}, kHitTime{f32(34.0f)}, kReturnTime{f32(30.0f)};
    static constexpr std::uint32_t kShotEye = 40u;  // de camara_pelea en este modo: a donde va el ojo (12 bytes)
    static constexpr std::uint32_t kY = 4u, kZ = 8u, kNodePosition = 48u;
    // En la pila del original: los puntos son Vec4 y kAxes*, Mat4. Cada desplazamiento pasa por tres lugares: como se arma, girado o achicado, y copiado.
    static constexpr std::uint32_t kOwn = 1024u, kRival = 1008u, kMiddle = 1040u;
    static constexpr std::uint32_t kGap = 736u, kHalved = 752u, kHalfway = 768u, kHalfwaySum = 784u;
    static constexpr std::uint32_t kAxesAhead = 416u, kAxesAheadCopy = 608u, kForward = 672u, kForwardTurned = 688u, kForwardCopy = 704u, kForwardSum = 720u;
    static constexpr std::uint32_t kAxesBeside = 352u, kAxesBesideCopy = 944u, kBody = 928u, kSideA = 560u, kSideATurned = 576u, kSideACopy = 592u, kPlaceA = 912u;
    static constexpr std::uint32_t kSideB = 512u, kSideBTurned = 528u, kSideBCopy = 544u, kPlaceB = 896u, kNearest = 880u, kFromA = 496u, kFromB = 480u;
    static constexpr std::uint32_t kEyeGoal = 848u, kApproachTarget = 864u, kWaitTarget = 832u;
    static constexpr std::uint32_t kNothingFrom = 816u, kNothingColor = 800u;

    Cpu &c;
    std::uint32_t depth, camera, frame;
    Guest g{&c, depth};
    std::uint64_t &held = c.r[s0].d[0], &held_too = c.r[s1].d[0], &fighter = c.r[s2].d[0], &self = c.r[s3].d[0];  // `fighter`: 0 si se esta yendo del combate

    template <class... A> bool ask(int cycles, std::uint32_t target, std::uint32_t back, A... values) {  // false = no volvio
        cost(c, cycles);
        return call_game(c, depth, target, back, values...);
    }
    std::uint64_t answer() const { return c.r[v0].d[0]; }
    Float at(std::uint32_t place) const { return g.read_float(frame + place); }
    std::uint32_t followed() const { return g.read32(camera + camara_pelea::luchador); }
    std::uint32_t body() const { return g.read32(followed() + luchador::puntero_nodo); }

    bool hide_veil(std::uint32_t back) {
        const Veil veil = Veil::of_combat(g);
        return ask(8, veil.hide_method, back, veil.object, 1);
    }
    // El luchador ya esta en otra accion: la camara vuelve a la pelea.
    bool give_up() {
        if (!ask(3, fn::fight_camera_return_to_follow_00288BA0, 0x002854D8u, self, followed()) || !hide_veil(0x002854F8u)) return false;
        cost(c, 1);
        return true;
    }

    // Corta el fundido de pantalla (queda transparente y quieto) y devuelve a lo normal el tiempo del luchador, del combate y de los dos equipos.
    void clear_fade_and_slow_motion() {
        constexpr std::uint32_t kFadeObject = 128u, kProgress = 0u, kSpeed = 4u, kColor = 16u, kFrom = 32u, kTo = 48u;
        const auto fade = [&] { return g.read32(g.read32(current_combat(c) + kFadeObject)); };
        for (const std::uint32_t nothing : {kNothingFrom, kNothingColor})
            for (std::uint32_t channel = 0u; channel < 16u; channel += 4u) g.write_float(frame + nothing + channel, kZero);
        g.copy128(frame + kNothingFrom, fade() + kTo, v1);
        const std::uint32_t current = fade();
        g.copy128(current + kTo, current + kFrom, v1);
        g.write_float(current + kProgress, kZero);
        g.copy128(frame + kNothingColor, current + kColor, v1);
        g.write_float(fade() + kSpeed, kZero);
        set_time_scale(g, followed(), kOne);
        for (const std::uint32_t control : {combate::control_escala_tiempo, combate::equipos, combate::equipo_segundo}) set_time_scale(g, current_combat(c) + control, kOne);
    }

    // `from` + el desplazamiento que dejo una llamada en `moved`, pasando por `copied`. Deja la z en f0.
    void put_from(std::uint32_t from, std::uint32_t moved, std::uint32_t copied, std::uint32_t place) {
        write_origin(g, frame + copied);
        g.copy128(frame + moved, frame + copied, v1);
        const Float x = g.add(at(from), at(copied)), y = g.add(at(from + kY), at(copied + kY)), z = g.add(at(from + kZ), at(copied + kZ));
        write_point(g, frame + place, x, y, z);
        leave_in_f0(c, z);
    }
    // Hacia donde mira el luchador: la matriz de su nodo sin la posicion.
    struct AxesReturns {
        std::uint32_t copied, position, cleared, again;
    };
    bool take_axes(int cycles, std::uint64_t node, std::uint32_t axes, std::uint32_t copy, const AxesReturns &back) {
        return ask(cycles, fn::mat4_copy_00137CA0, back.copied, frame + axes, node) && ask(2, fn::get_address_at_offset_48_00145530, back.position, frame + axes) &&
               ask(2, fn::vec4_set_origin_00145500, back.cleared, answer()) && ask(3, fn::mat4_copy_00137CA0, back.again, frame + copy, frame + axes);
    }

    // El medio entre los dos; sin rival, un punto delante del luchador. Se saca en todos los pasos, aunque solo lo usa camara_lenta_final.
    bool find_middle() {
        write_origin(g, frame + kMiddle);
        const std::uint32_t node = body(), rival = g.read32(followed() + luchador::rival);
        g.copy128(node + kNodePosition, frame + kOwn, v1);
        cost(c, 57);
        if (rival == 0u) {
            if (!take_axes(2, word(node), kAxesAhead, kAxesAheadCopy, {0x00285CE0u, 0x00285CE8u, 0x00285CF0u, 0x00285CFCu})) return false;
            write_point(g, frame + kForward, kZero, kZero, kAhead);
            if (!ask(10, fn::vec4_transform_mat4_003239D0, 0x00285D24u, frame + kForwardTurned, frame + kForward, frame + kAxesAheadCopy)) return false;
            put_from(kOwn, kForwardTurned, kForwardCopy, kForwardSum);
            g.copy128(frame + kForwardSum, frame + kMiddle, v1);
            cost(c, 23);
            return !cut_point(c, 0x00285720u);
        }
        held_too = word(frame + kOwn + kY);
        held = word(frame + kOwn + kZ);
        write_origin(g, frame + kRival);
        g.copy128(g.read32(rival + luchador::puntero_nodo) + kNodePosition, frame + kRival, v0);
        const Float x = g.sub(at(kRival), at(kOwn)), y = g.sub(at(kRival + kY), at(kOwn + kY));
        write_point(g, frame + kGap, x, y, g.sub(at(kRival + kZ), at(kOwn + kZ)));
        if (!ask(27, fn::vec4_scale_00323B10, 0x002856C8u, frame + kHalved, frame + kGap, kHalf)) return false;
        put_from(kOwn, kHalved, kHalfway, kHalfwaySum);
        g.copy128(frame + kHalfwaySum, frame + kMiddle, v1);
        cost(c, 22);
        return true;
    }

    // El cuadrado de la distancia del ojo a un lugar. Deja la diferencia en `gap`; suma primero la altura, como el original.
    Float squared_distance(std::uint32_t place, std::uint32_t gap) {
        const auto axis = [&](std::uint32_t offset) { return g.sub(g.read_float(camera + camara_pelea::ojo + offset), at(place + offset)); };
        const Float x = axis(0u), y = axis(kY), z = axis(kZ);
        write_point(g, frame + gap, x, y, z);
        c.facc = fp::ee::mul(c.fcr31, y.bits, y.bits);
        c.facc = fp::ee::madd(c.fcr31, c.facc, x.bits, x.bits);
        return Float{fp::ee::madd(c.fcr31, c.facc, z.bits, z.bits)};
    }
    bool prepare() {
        held = word(body());
        if (!take_axes(5, held, kAxesBeside, kAxesBesideCopy, {0x00285778u, 0x00285780u, 0x00285788u, 0x00285794u})) return false;
        g.copy128(held + kNodePosition, frame + kBody, v1);
        write_point(g, frame + kSideA, negated(kBeside), kEyeRaise, kZero);
        if (!ask(13, fn::vec4_transform_mat4_003239D0, 0x002857C8u, frame + kSideATurned, frame + kSideA, frame + kAxesBesideCopy)) return false;
        held_too = word(frame + kBody + kY);
        held = word(frame + kBody + kZ);
        put_from(kBody, kSideATurned, kSideACopy, kPlaceA);
        write_point(g, frame + kSideB, kBeside, kEyeRaise, kZero);
        if (!ask(32, fn::vec4_transform_mat4_003239D0, 0x00285848u, frame + kSideBTurned, frame + kSideB, frame + kAxesBesideCopy)) return false;
        put_from(kBody, kSideBTurned, kSideBCopy, kPlaceB);
        const Float to_a = squared_distance(kPlaceA, kFromA), to_b = squared_distance(kPlaceB, kFromB);
        const bool a_is_nearer = less(c, to_a, to_b);
        g.copy128(frame + (a_is_nearer ? kPlaceA : kPlaceB), frame + kNearest, v1);
        cost(c, a_is_nearer ? 51 : 50);
        for (const std::uint32_t axis : {0u, kY, kZ}) g.write_float(camera + kShotEye + axis, at(kNearest + axis));
        if (!darken_screen(c, depth, g.read_float(from_gp(c, gp_::camara_bba_velo_opacidad)), 12, {0x0028594Cu, 0x00285960u, 0x00285978u, 0x00285984u})) return false;
        g.write_float(camera + kShotClock, kZero);
        next_step();
        cost(c, 4);
        return true;
    }

    void next_step() {
        const std::uint32_t step = g.read16(camera + camara_pelea::paso_modo) + 1u;
        leave_in_v1(c, step);
        g.write16(camera + camara_pelea::paso_modo, step);
    }
    // El final de los pasos que cambian: ahi el original salta a la salida.
    bool end_step(int cycles) {
        cost(c, cycles);
        if (cut_point(c, 0x00285CD0u)) return false;
        cost(c, 2);
        return true;
    }
    // El mundo, a `world`; el luchador, kFighterSpeed veces mas rapido.
    void slow_world(Float world) {
        set_time_scale(g, current_combat(c) + combate::control_escala_tiempo, world);
        set_time_scale(g, u32(fighter), kFighterSpeed);
    }
    void look_at_fighter(std::uint32_t goal) {
        write_origin(g, frame + goal);
        g.copy128(body() + kNodePosition, frame + goal, v1);
        g.write_float(frame + goal + kY, g.add(at(goal + kY), kTargetRaise));
    }

    bool approach() {
        static constexpr Approach kEye{camara_pelea::ojo, kEyeGoal, 336u, 304u, 320u, 288u, 0x00285A6Cu, 0x00285A7Cu, 0x00285A88u, 0x00285A98u, 0x00285AA4u, 0x00285D8Cu, 2, 0, 3, 21u};
        static constexpr Approach kTarget{camara_pelea::objetivo, kApproachTarget, 272u, 240u, 256u, 224u, 0x00285DC8u, 0x00285DD8u, 0x00285DE4u, 0x00285DF4u, 0x00285E00u, 0x00285E14u, 2, 1, 6, 21u};
        slow_world(kWorldAlmostStill);
        c.f[20] = g.mul(kApproachPace, g.read_float(dato::paso_tiempo_combate)).bits;
        c.f[21] = g.mul(kApproachShare, Float{c.f[20]}).bits;
        look_at_fighter(kApproachTarget);
        const auto shot_eye = [&](std::uint32_t axis) { return g.read_float(camera + kShotEye + axis); };
        write_point(g, frame + kEyeGoal, shot_eye(0u), shot_eye(kY), shot_eye(kZ));
        cost(c, 47);
        if (!kEye.run(c, depth, camera, frame)) return false;
        cost(c, 5);
        if (!kTarget.run(c, depth, camera, frame)) return false;
        const Float clock = g.add(g.read_float(camera + kShotClock), Float{c.f[20]});
        g.write_float(camera + kShotClock, clock);
        leave_in_v1(c, word(kApproachTime.bits));
        leave_in_f0(c, kApproachTime);
        cost(c, 7);
        if (less_or_equal(c, clock, kApproachTime)) return true;
        if (!hide_veil(0x00285E54u)) return false;
        next_step();
        return end_step(4);
    }

    bool wait_for_hit() {
        static constexpr Approach kTarget{camara_pelea::objetivo, kWaitTarget, 208u, 176u, 192u, 160u, 0x00285B5Cu, 0x00285B6Cu, 0x00285B78u, 0x00285B88u, 0x00285B94u, 0x00285E70u, 2, 1, 3};
        slow_world(kWorldSlow);
        c.f[20] = g.mul(kWaitShare, g.read_float(dato::paso_tiempo_combate)).bits;
        look_at_fighter(kWaitTarget);
        cost(c, 37);
        if (!kTarget.run(c, depth, camera, frame)) return false;
        if (!ask(2, fn::return_self_if_field_84_zero_002B0C30, 0x00285E7Cu, followed())) return false;
        const Float action_time = g.read_float(answer() + luchador::tiempo_accion);
        leave_in_v1(c, word(kHitTime.bits));
        leave_in_f0(c, kHitTime);
        cost(c, 7);
        if (less_or_equal(c, action_time, kHitTime)) return true;
        next_step();
        g.write_float(camera + kShotClock, kZero);
        return end_step(5);
    }

    bool look_at_middle() {
        static constexpr Approach kTarget{camara_pelea::objetivo, kMiddle, 144u, 112u, 128u, 96u, 0x00285C4Cu, 0x00285C5Cu, 0x00285C68u, 0x00285C78u, 0x00285C84u, 0x00285EB8u, 2, 1, 3, 21u};
        c.f[22] = Guest::from_int(g.read16(dato::camara_bba_espera_final)).bits;
        c.f[20] = g.read_float(dato::paso_tiempo_combate).bits;
        slow_world(kWorldSlow);
        c.f[21] = g.mul(kMiddleShare, Float{c.f[20]}).bits;
        leave_in_v1(c, word(kMiddleShare.bits));
        cost(c, 30);
        if (!kTarget.run(c, depth, camera, frame)) return false;
        const Float clock = g.add(g.read_float(camera + kShotClock), Float{c.f[20]});
        g.write_float(camera + kShotClock, clock);
        leave_in_f0(c, clock);
        cost(c, 4);
        if (less(c, clock, Float{c.f[22]})) return true;
        next_step();
        g.write_float(camera + kShotClock, kZero);
        set_time_scale(g, current_combat(c) + combate::control_escala_tiempo, kOne);
        set_time_scale(g, u32(fighter), kOne);
        leave_in_v1(c, word(kOne.bits));
        return end_step(15);
    }

    // En los escenarios de la carrera (combate::sin_entrada en 0) no se acerca al encuadre de la pelea: espera quieta los mismos cuadros.
    bool return_to_fight() {
        c.f[20] = g.read_float(dato::paso_tiempo_combate).bits;
        const bool moves = g.read8(current_combat(c) + combate::sin_entrada) != 0u;
        cost(c, 6);
        if (moves) {
            const Float share = g.mul(kReturnShare, Float{c.f[20]});
            if (!ask(8, fn::camera_lerp_eye_target_to_fighter_00286760, 0x00285F28u, self, share, share)) return false;
            c.f[1] = g.read32(camera + kShotClock);  // la traduccion lo busca ahi despues del corte
            cost(c, 2);
            if (cut_point(c, 0x00285CA8u)) return false;
        } else {
            cost(c, 1);
        }
        const Float clock = g.add(g.read_float(camera + kShotClock), Float{c.f[20]});
        g.write_float(camera + kShotClock, clock);
        leave_in_v1(c, word(kReturnTime.bits));
        leave_in_f0(c, kReturnTime);
        cost(c, 7);
        if (less(c, clock, kReturnTime)) return true;
        if (!ask(3, fn::fight_camera_return_to_follow_00288BA0, 0x00285CD0u, self, followed())) return false;
        cost(c, 2);
        return true;
    }

    bool run() {
        g.write_float(camera + camara_pelea::temblor, kZero);
        g.write_float(camera + camara_pelea::temblor_caida, kZero);
        if (!ask(4, fn::return_self_if_field_84_zero_002B0C30, 0x002854B0u, followed())) return false;
        fighter = answer();
        cost(c, 3);
        if (fighter != 0u) {
            cost(c, 4);
            if (g.read16(from_gp(c, gp_::camara_bba_accion)) != g.read16(fighter + luchador::accion)) return give_up();
        }
        clear_fade_and_slow_motion();
        if (!find_middle()) return false;
        // El original compara el paso con cada uno, del ultimo al primero.
        switch (g.read16(camera + camara_pelea::paso_modo)) {
        case paso_camara_bba::vuelta_a_seguimiento: cost(c, 4); return return_to_fight();
        case paso_camara_bba::camara_lenta_final: cost(c, 7); return look_at_middle();
        case paso_camara_bba::espera_cuadro_golpe: cost(c, 10); return wait_for_hit();
        case paso_camara_bba::acercamiento: cost(c, 13); return approach();
        case paso_camara_bba::prepara_plano: cost(c, 15); return prepare() && approach();
        default: leave_in_v1(c, paso_camara_bba::acercamiento); cost(c, 19); return true;
        }
    }
};

// fight_camera_mode_06_bba_00285470(a0 = camara_pelea): un cuadro de la camara del Big Bang Attack (BigBangShot). Sin nadie a quien seguir la deja quieta.
bool fight_camera_mode_06_bba_00285470(Cpu &c, std::uint32_t depth) {
    const std::uint32_t camera = argument(c, 0), frame = BigBangShot::kFrame.open(c), followed = ld32(camera + camara_pelea::luchador);
    for (std::uint32_t kept = 0u; kept < 3u; ++kept) st32(frame + 4u * kept, c.f[20 + kept]);
    c.r[s3].d[0] = c.r[a0].d[0];
    cost(c, 12);
    if (followed == 0u) {
        Guest g{&c, depth};
        if (!stop_following(c, depth, camera, 0x00285544u)) return true;
        set_time_scale(g, current_combat(c) + combate::control_escala_tiempo, kOne);
        leave_in_v1(c, word(kOne.bits));
        cost(c, 6);
    } else if (!BigBangShot{c, depth, camera, frame}.run()) {
        return true;
    }
    for (std::uint32_t kept = 0u; kept < 3u; ++kept) c.f[20 + kept] = ld32(frame + 4u * kept);
    cost(c, 10);
    return BigBangShot::kFrame.close(c);
}

// ---- La orbita y el plano fijo ----

// fight_camera_mode_05_002860B0(a0 = camara_pelea): la camara da vueltas alrededor del luchador mientras haya pedida una camara lenta (combate::escala_tiempo_pedida). Cuando no hay, se
// queda donde esta, cuenta cuadros en tiempo_modo hasta los que diga paso_modo y vuelve a seguir la pelea.
// El objetivo se acerca de a poco. El ojo no: el modo lo pone directamente en su lugar y despues se lo acerca a donde ya esta, que no cambia nada.
// MOD-HOOK: la orbita: kTurnPerFrame, cuanto gira por cuadro (en radianes); kBehind, a que distancia; kEyeRaise y kExtraRaise, a que altura va el ojo, y kTargetRaise, el objetivo (negativo
// MOD-HOOK: es arriba); kShare, que parte de lo que falta recorre el objetivo por cuadro.
bool fight_camera_mode_05_002860B0(Cpu &c, std::uint32_t depth) {
    constexpr OriginalFrame kFrame{448u, 16u, 2u};
    constexpr Float kTurnPerFrame{f32(0.2f)}, kBehind{f32(-60.0f)}, kEyeRaise{f32(-15.0f)}, kExtraRaise{f32(20.0f)}, kTargetRaise{f32(-10.0f)}, kShare{f32(0.1f)};
    constexpr std::uint32_t kY = 4u, kZ = 8u, kNodePosition = 48u;
    static constexpr AngleStore kYaw{0x00286384u, 0x002863ACu, 0x00286218u, 0x00286228u};
    // En la pila del original (los puntos son Vec4; las matrices, Mat4). kEyeGoal es primero de donde cuelga el brazo y al final el ojo.
    constexpr std::uint32_t kTurn = 192u, kEye = 256u, kTurnCopy = 272u, kTurnedArm = 336u, kBodyForTarget = 368u, kBodyForEye = 384u, kArm = 400u, kTargetGoal = 416u, kEyeGoal = 432u;
    static constexpr Approach kTarget{camara_pelea::objetivo, kTargetGoal, 176u, 144u, 160u, 128u, 0x00286330u, 0x00286340u, 0x0028634Cu, 0x0028635Cu, 0x00286368u, 0x002863CCu, 2, 1, 3};
    static constexpr Approach kEyeAgain{camara_pelea::ojo, kEyeGoal, 112u, 80u, 96u, 64u, 0x0028641Cu, 0x0028642Cu, 0x00286438u, 0x00286448u, 0x00286454u, 0x00286468u, 2, 2};
    Guest g{&c, depth};
    std::uint64_t &eye_height = c.r[s0].d[0], &self = c.r[s1].d[0];
    const std::uint32_t camera = argument(c, 0), frame = kFrame.open(c), angle_object = camera + camara_pelea::interpolador_guinada;
    const auto at = [&](std::uint32_t place) { return g.read_float(frame + place); };
    const auto ask = [&](int cycles, std::uint32_t target, std::uint32_t back, auto... values) {  // false = no volvio
        cost(c, cycles);
        return call_game(c, depth, target, back, values...);
    };
    const auto close = [&](int cycles) {
        c.f[20] = ld32(frame);
        cost(c, cycles);
        return kFrame.close(c);
    };
    const auto slowed = [&] {  // hay pedida una camara lenta
        const std::uint32_t combat = current_combat(c);
        const Float scale = g.read_float(combat + combate::escala_tiempo_pedida);
        leave_in_v1(c, word(combat));
        leave_in_f0(c, scale);
        return !less_or_equal(c, scale, kZero);
    };
    st32(frame, c.f[20]);
    self = c.r[a0].d[0];
    g.write_float(camera + camara_pelea::temblor, kZero);
    g.write_float(camera + camara_pelea::temblor_caida, kZero);
    cost(c, 13);
    if (!slowed()) {
        const Float waited = g.add(g.read_float(camera + camara_pelea::tiempo_modo), g.read_float(camera + camara_pelea::dt));
        g.write_float(camera + camara_pelea::tiempo_modo, waited);
        const Float wait = g.read_float(camera + camara_pelea::paso_modo);
        leave_in_f0(c, wait);
        cost(c, 8);
        if (less(c, waited, wait)) return close(6);
        if (!ask(2, fn::fight_camera_return_to_follow_00288BA0, 0x0028610Cu, self, g.read32(camera + camara_pelea::luchador))) return true;
        g.write_float(camera + camara_pelea::tiempo_modo, kZero);
        return close(8);
    }

    const std::uint32_t node = g.read32(g.read32(camera + camara_pelea::luchador) + luchador::puntero_nodo);
    const auto above_body = [&](std::uint32_t body, std::uint32_t goal, Float raise) {
        g.copy128(node + kNodePosition, frame + body, v0);
        const Float x = g.add(at(body), kZero), y = g.add(at(body + kY), raise);
        write_point(g, frame + goal, x, y, g.add(at(body + kZ), kZero));
    };
    above_body(kBodyForEye, kEyeGoal, kEyeRaise);
    above_body(kBodyForTarget, kTargetGoal, kTargetRaise);
    eye_height = word(frame + kEyeGoal + kY);

    // El angulo avanza y queda entre -pi y pi.
    c.f[20] = g.mul(kTurnPerFrame, g.read_float(camera + camara_pelea::dt)).bits;
    if (!ask(49, angle_method(g, angle_object, kGetAngle), 0x002861DCu, angle_object)) return true;
    const Float angle = g.add(Float{c.f[20]}, Float{c.f[0]});
    cost(c, 1);
    if (!kYaw.run(c, depth, angle_object, angle)) return true;

    // El brazo, girado y puesto sobre el luchador.
    write_point(g, frame + kArm, kZero, kZero, kBehind);
    if (!ask(8, fn::mat4_set_identity_cached_00137DB0, 0x00286248u, frame + kTurn)) return true;
    if (!ask(3, fn::mat4_pre_rotate_a_00137D00, 0x00286254u, frame + kTurn, angle_object)) return true;
    if (!ask(3, fn::mat4_copy_00137CA0, 0x00286260u, frame + kTurnCopy, c.r[v0].d[0])) return true;
    if (!ask(4, fn::vec4_transform_mat4_003239D0, 0x00286270u, frame + kTurnedArm, frame + kArm, frame + kTurnCopy)) return true;
    g.copy128(frame + kTurnedArm, frame + kArm, a0);
    const Float x = g.add(at(kTargetGoal), at(kArm)), y = g.add(at(kTargetGoal + kY), at(kArm + kY));
    write_point(g, frame + kEye, x, y, g.add(at(kTargetGoal + kZ), at(kArm + kZ)));
    g.copy128(frame + kEye, frame + kEyeGoal, v1);
    g.write_float(eye_height, g.sub(g.read_float(eye_height), kExtraRaise));
    g.copy128(frame + kEyeGoal, camera + camara_pelea::ojo, v1);
    cost(c, 32);
    if (!slowed()) return close(6);

    const auto find_share = [&] {
        const Float share = g.mul(kShare, g.read_float(camera + camara_pelea::dt));
        c.f[20] = share.bits;
        leave_in_v1(c, word(kShare.bits));
        leave_in_f0(c, kZero);
        cost(c, 9);
        return share;
    };
    find_share();
    if (!kTarget.run(c, depth, camera, frame)) return true;
    if (less_or_equal(c, find_share(), kZero)) return close(6);
    if (!kEyeAgain.run(c, depth, camera, frame) || cut_point(c, 0x00286110u)) return true;
    return close(7);
}

// fight_camera_mode_10_00284BA0(a0 = camara_pelea): un plano fijo de los dos: el objetivo, en el medio; el ojo, del otro lado del rival, a una vez y media la separacion del luchador y un poco girado, asi
// que se ve al luchador por encima del hombro del rival. Si falta alguno de los dos (o se esta yendo del combate) la camara queda quieta. No choca con el escenario.
// MOD-HOOK: el plano fijo: kEyeRaise y kTargetRaise, alturas (negativo es arriba); kReach, a cuantas separaciones del medio se para el ojo; dato::camara_plano_fijo_giro, cuanto se corre al
// MOD-HOOK: costado (0,278 radianes).
bool fight_camera_mode_10_00284BA0(Cpu &c, std::uint32_t depth) {
    constexpr OriginalFrame kFrame{304u, 0u, 2u};
    constexpr Float kHalf{f32(0.5f)}, kReach{f32(1.0f)}, kTargetRaise{f32(-12.7f)}, kEyeRaise{f32(-10.3f)};
    constexpr std::uint32_t kY = 4u, kZ = 8u, kNodePosition = 48u;
    // En la pila del original (los puntos son Vec4; las matrices, Mat4).
    constexpr std::uint32_t kTurn = 48u, kTurnCopy = 112u, kReached = 176u, kTurned = 192u, kArm = 208u, kEye = 224u, kHalved = 240u, kHalfway = 256u, kMiddle = 272u, kGap = 288u;
    Guest g{&c, depth};
    std::uint64_t &self = c.r[s0].d[0], &own = c.r[s1].d[0];  // `own`: el luchador, y despues la direccion de su posicion
    const std::uint32_t camera = argument(c, 0), frame = kFrame.open(c);
    const std::uint64_t followed = word(g.read32(camera + camara_pelea::luchador));
    const auto at = [&](std::uint32_t place) { return g.read_float(frame + place); };
    const auto ask = [&](int cycles, std::uint32_t target, std::uint32_t back, auto... values) {  // false = no volvio
        cost(c, cycles);
        return call_game(c, depth, target, back, values...);
    };
    self = c.r[a0].d[0];
    cost(c, 8);
    if (followed == 0u) {
        if (!stop_following(c, depth, camera, 0x00284DBCu)) return true;
        cost(c, 5);
        return kFrame.close(c);
    }

    if (!ask(2, fn::return_self_if_field_84_zero_002B0C30, 0x00284BC8u, followed)) return true;
    own = c.r[v0].d[0];
    const std::uint32_t rival = g.read32(own + luchador::rival);
    c.r[v0].d[0] = 0u;
    cost(c, 4);
    if (rival != 0u && !ask(2, fn::return_self_if_field_84_zero_002B0C30, 0x00284BE0u, rival)) return true;
    const std::uint64_t other = c.r[v0].d[0];
    cost(c, own == 0u ? 2 : 4);
    if (own == 0u || other == 0u) {
        if (!stop_following(c, depth, camera, 0x00284E1Cu) || cut_point(c, 0x00284D70u)) return true;
        cost(c, 6);
        return kFrame.close(c);
    }

    g.write8(camera + camara_pelea::bandera_recien_iniciada, 0u);
    const std::uint32_t own_place = g.read32(own + luchador::puntero_nodo) + kNodePosition, other_place = g.read32(other + luchador::puntero_nodo) + kNodePosition;
    own = word(own_place);
    const Float gap_z = g.sub(g.read_float(other_place + kZ), g.read_float(own_place + kZ)), gap_y = g.sub(g.read_float(other_place + kY), g.read_float(own_place + kY));
    write_point(g, frame + kGap, g.sub(g.read_float(other_place), g.read_float(own_place)), gap_y, gap_z);
    if (!ask(23, fn::vec4_scale_00323B10, 0x00284C4Cu, frame + kHalved, frame + kGap, kHalf)) return true;
    g.copy128(frame + kHalved, frame + kHalfway, v0);
    const Float middle_z = g.add(g.read_float(own_place + kZ), at(kHalfway + kZ)), middle_y = g.add(g.read_float(own_place + kY), at(kHalfway + kY));
    write_point(g, frame + kMiddle, g.add(g.read_float(own_place), at(kHalfway)), middle_y, middle_z);
    g.copy128(frame + kMiddle, camera + camara_pelea::objetivo, v0);

    if (!ask(24, fn::mat4_set_identity_cached_00137DB0, 0x00284CACu, frame + kTurn)) return true;
    if (!ask(3, fn::mat4_pre_rotate_a_00137D00, 0x00284CB8u, frame + kTurn, from_gp(c, gp_::camara_plano_fijo_giro))) return true;
    if (!ask(3, fn::mat4_copy_00137CA0, 0x00284CC4u, frame + kTurnCopy, c.r[v0].d[0])) return true;
    if (!ask(5, fn::vec4_scale_00323B10, 0x00284CD8u, frame + kReached, frame + kGap, kReach)) return true;
    if (!ask(4, fn::vec4_transform_mat4_003239D0, 0x00284CE8u, frame + kTurned, frame + kReached, frame + kTurnCopy)) return true;
    g.copy128(frame + kTurned, frame + kArm, a0);
    const Float eye_x = g.add(at(kMiddle), at(kArm)), eye_y = g.add(at(kMiddle + kY), at(kArm + kY));
    write_point(g, frame + kEye, eye_x, eye_y, g.add(at(kMiddle + kZ), at(kArm + kZ)));
    g.copy128(frame + kEye, camera + camara_pelea::ojo, v1);
    const auto raise = [&](std::uint32_t point, Float by) {
        const Float height = g.add(g.read_float(camera + point + kY), by);
        g.write_float(camera + point + kY, height);
        return height;
    };
    raise(camara_pelea::objetivo, kTargetRaise);
    leave_in_f0(c, raise(camara_pelea::ojo, kEyeRaise));
    cost(c, 40);
    return kFrame.close(c);
}

// ---- Poner la camara de golpe ----

// object_dispatch_by_state_value_00289400(a0 = camara_pelea): pone el ojo y el objetivo donde los querria el modo (la pelea, un solo luchador o la entrada), sin acercarse de a poco. Con otro modo, o
// sin luchador, no hace nada. No tiene tabla de saltos: el original compara el modo con 4, 3 y 2.
// MOD-HOOK: corte de camara: un modo nuevo que tambien pueda cortar en vez de acercarse va en este switch, con la funcion que dice donde querria estar.
bool object_dispatch_by_state_value_00289400(Cpu &c, std::uint32_t depth) {
    constexpr OriginalFrame kFrame{128u, 0u, 1u};
    Guest g{&c, depth};
    std::uint64_t &self = c.r[s0].d[0];
    const std::uint32_t camera = argument(c, 0), frame = kFrame.open(c), mode = g.read16(camera + camara_pelea::modo);
    self = c.r[a0].d[0];
    cost(c, 7);
    std::uint32_t eye = 0u, target = 0u;  // en la pila
    int compared = 0, after = 0;
    switch (mode) {
    case modo_camara::pelea: eye = 48u, target = 32u, compared = 3, after = 4; break;
    case modo_camara::un_luchador: eye = 80u, target = 64u, compared = 6, after = 5; break;
    case modo_camara::entrada_un_equipo: eye = 112u, target = 96u, compared = 9, after = 5; break;
    default:
        leave_in_v1(c, modo_camara::entrada_un_equipo);  // el ultimo con el que compara
        cost(c, 11);
        return kFrame.close(c);
    }
    const std::uint32_t followed = g.read32(camera + camara_pelea::luchador);
    leave_in_v1(c, word(followed));
    cost(c, compared);
    if (followed != 0u) {
        const std::uint32_t eye_at = frame + eye, target_at = frame + target;
        bool returned = false;
        if (mode == modo_camara::entrada_un_equipo) {  // esta parte de donde ya estan
            g.copy128(camera + camara_pelea::ojo, eye_at, v0);
            g.copy128(camera + camara_pelea::objetivo, target_at, v0);
            cost(c, 16);
            returned = call_game(c, depth, fn::fight_camera_update_rising_entrance_shot_002886C0, 0x00289488u, self, eye_at, target_at);
        } else {
            write_origin(g, eye_at);
            write_origin(g, target_at);
            cost(c, mode == modo_camara::pelea ? 14 : 12);
            returned = mode == modo_camara::pelea ? call_game(c, depth, fn::fight_camera_compute_eye_target_pair_002873A0, 0x00289530u, self, eye_at, target_at, 0, 0)
                                                  : call_game(c, depth, fn::fight_camera_compute_single_eye_target_00288000, 0x002894D8u, self, eye_at, target_at);
        }
        if (!returned) return true;
        g.copy128(eye_at, camera + camara_pelea::ojo, v1);
        g.copy128(target_at, camera + camara_pelea::objetivo, v1);
        cost(c, after);
    }
    cost(c, 4);
    return kFrame.close(c);
}

// ---- El primer plano ----
//
// Lo pide un ataque (luchador::primer_plano_id y los que siguen). La camara da vueltas alrededor de un punto: `distance` es a cuantos kArmLength se para y `height`, cuanto se corre en altura; las dos y los dos
// angulos cambian solos, cada uno a su velocidad.
// Los campos de camara_pelea que este modo usa para otra cosa:
namespace closeup {
constexpr std::uint32_t attacker = camara_pelea::tiempo_modo;  // luchador *: el que ataca; de el sale para donde mira el plano
constexpr std::uint32_t distance = 20u, height = 24u;          // float
constexpr std::uint32_t lift = 28u;                            // float: cuanto se corre en altura el punto que mira (negativo es arriba)
constexpr std::uint32_t frames_both = 32u;                     // u8: mira el medio entre los dos luchadores
constexpr std::uint32_t time_left = 36u;                       // float, en cuadros
constexpr std::uint32_t snaps_at_end = 40u;                    // u8: al terminar pone de golpe la camara de la pelea en su lugar
constexpr std::uint32_t yaw_speed = 44u, pitch_speed = 48u, distance_speed = 52u, height_speed = 56u;  // float, por cuadro
}  // namespace closeup

// Un entero sin signo a decimal, con los ciclos del original: si no entra en el que tiene signo, convierte la mitad (con el bit que se cae pegado) y la dobla.
Float unsigned_to_float(Cpu &c, std::uint64_t value) {
    if (i64(value) >= 0) {
        cost(c, 3);
        return Guest::from_int(u32(value));
    }
    Guest g{&c};
    const Float half = Guest::from_int((u32(value) >> 1) | u32(value & 1u));
    cost(c, 7);
    return g.add(half, half);
}

// fight_camera_start_closeup_003C1280(a0 = camara_pelea, a1 = numero del plano, a2 = cuantos cuadros dura, a3 = u8: 0 no lo empieza, solo cambia lo que falta; t0 = luchador que ataca,
// t1 = u8: closeup::snaps_at_end; f12 = distancia, f13 = altura, f16 a f19 = velocidades de la guinada, el cabeceo, la distancia y la altura). El numero se lee cifra por cifra:
//   - miles: que punto del cuerpo mira (camara_pelea::paso_modo; lo busca object_fill_and_copy_64_bytes_by_kind_003C1150): 0 el nodo, 1 el metodo +60 del luchador, 2 o mas el +64;
//   - centenas: cuanto mas arriba de ese punto, de a kLiftPerStep;
//   - decenas: a quien: 0 al que ataca, 1 a su rival (o al que ataca, si no tiene), otra al medio entre los dos;
//   - unidades: desde donde: dato::camara_primer_plano_direcciones, ocho angulos; con 8 y 9 la guinada queda como estaba.
// Tabla de saltos fijada aca: 0x480A60, 8 entradas, una por direccion (todas hacian lo mismo con su angulo). Cambiar la tabla ya no cambia nada; los angulos si.
// MOD-HOOK: pedido de primer plano: kCommonTime, cuantos cuadros duran los que no dicen (30); kLiftPerStep, cuanto sube el encuadre cada centena del numero; dato::camara_primer_plano_direcciones y
// MOD-HOOK: camara_primer_plano_cabeceo, desde donde se mira, en radianes.
bool fight_camera_start_closeup_003C1280(Cpu &c, std::uint32_t depth) {
    constexpr OriginalFrame kFrame{128u, 32u, 5u};
    constexpr Float kCommonTime{f32(30.0f)}, kLiftPerStep{f32(-5.0f)};
    constexpr std::uint32_t kDirections = 8u, kFirstKept = 20u;
    struct Setting {
        std::uint32_t argument, kept, field;  // en que decimal llega, en cual espera (guardado en la pila) y donde queda
    };
    static constexpr Setting kSettings[] = {{12u, 25u, closeup::distance},    {13u, 24u, closeup::height},         {16u, 23u, closeup::yaw_speed},
                                            {17u, 22u, closeup::pitch_speed}, {18u, 21u, closeup::distance_speed}, {19u, 20u, closeup::height_speed}};
    static constexpr AngleStore kPitch{0x003C1A48u, 0x003C1A70u, 0x003C1710u, 0x003C1720u};
    Guest g{&c, depth};
    std::uint64_t &attacker = c.r[s0].d[0], &self = c.r[s1].d[0], &third = c.r[s2].d[0], &second = c.r[s3].d[0];  // `third` y `second`: t1 y el numero, y despues sus centenas y sus decenas
    const std::uint32_t camera = argument(c, 0), frame = kFrame.open(c), number = argument(c, 1);
    const auto close = [&] {
        for (const Setting &one : kSettings) c.f[one.kept] = ld32(frame + 4u * (one.kept - kFirstKept));
        cost(c, 13);
        return kFrame.close(c);
    };
    self = c.r[a0].d[0];
    second = c.r[a1].d[0];
    attacker = c.r[t0].d[0];
    third = c.r[t1].d[0];
    for (const Setting &one : kSettings) {
        st32(frame + 4u * (one.kept - kFirstKept), c.f[one.kept]);
        c.f[one.kept] = c.f[one.argument];
    }
    cost(c, 24);

    // Cuanto dura.
    const Float time = unsigned_to_float(c, c.r[a2].d[0]);
    g.write_float(camera + closeup::time_left, time);
    leave_in_f0(c, kZero);
    cost(c, 5);
    if (less_or_equal(c, time, kZero)) {
        g.write_float(camera + closeup::time_left, kCommonTime);
        cost(c, 3);
        if (cut_point(c, 0x003C131Cu)) return true;
    }
    const std::uint32_t starts = u32(c.r[a3].d[0] & 0xFFu);
    leave_in_v1(c, starts);
    cost(c, 3);
    if (starts == 0u) {
        cost(c, 2);
        return close();
    }

    // El modo y el punto del cuerpo.
    cost(c, 3);
    if (!call_game(c, depth, fn::fight_camera_set_mode_002897F0, 0x003C1348u, self, modo_camara::primer_plano)) return true;
    const std::uint32_t code = number & 0xFFFFu, point = code < 1000u ? 0u : code < 2000u ? 1u : 2u;
    g.write16(camera + camara_pelea::animacion, code);
    g.write32(camera + camara_pelea::paso_modo, point);
    cost(c, point == 0u ? 6 : point == 1u ? 10 : 9);
    if (point == 0u && cut_point(c, 0x003C1378u)) return true;

    // Como empieza y como se mueve.
    const std::uint32_t digits = number % 1000u, hundreds = digits / 100u, tens = digits / 10u % 10u, direction = digits % 10u;
    for (const Setting &one : kSettings) st32(camera + one.field, c.f[one.kept]);
    g.write8(camera + closeup::snaps_at_end, u32(third));
    c.r[s4].d[0] = digits;
    second = tens;
    third = hundreds;
    cost(c, 34);
    if (!call_game(c, depth, fn::return_self_if_field_84_zero_002B0C30, 0x003C1400u, attacker)) return true;
    g.write32(camera + closeup::attacker, u32(c.r[v0].d[0]));
    mmi::div(c, 0, digits, 10u);  // la ultima cuenta deja sus restos en hi y lo
    cost(c, 8);

    // Desde donde mira.
    int before_pitch = 1;
    if (direction < kDirections) {
        const AngleStore yaw{0x003C17C8u + 0x50u * direction, 0x003C17F0u + 0x50u * direction, 0x003C1478u + 0x54u * direction, 0x003C1488u + 0x54u * direction};
        cost(c, 8);
        if (!yaw.run(c, depth, camera + camara_pelea::interpolador_guinada, g.read_float(from_gp(c, gp_::camara_primer_plano_direcciones) + 4u * direction))) return true;
        before_pitch = direction == 0u ? 2 : direction == kDirections - 1u ? 1 : 3;  // el original salta desde cada una; la ultima ya esta ahi
    }
    cost(c, before_pitch);
    if (!kPitch.run(c, depth, camera + camara_pelea::interpolador_b, g.read_float(from_gp(c, gp_::camara_primer_plano_cabeceo)))) return true;

    // A quien.
    const auto look_at = [&](std::uint32_t fighter) { g.write32(camera + camara_pelea::luchador, fighter); };
    cost(c, 4);
    if (tens == 1u) {
        const std::uint32_t rival = g.read32(attacker + luchador::rival);
        cost(c, 3);
        look_at(rival != 0u ? rival : u32(attacker));
        cost(c, rival != 0u ? 1 : 2);
        if (rival == 0u && cut_point(c, 0x003C175Cu)) return true;
        g.write8(camera + closeup::frames_both, 0u);
        cost(c, 2);
    } else {
        look_at(u32(attacker));
        g.write8(camera + closeup::frames_both, tens != 0u ? 1u : 0u);
        cost(c, 5);
    }
    const Float lift = g.mul(kLiftPerStep, Guest::from_int(hundreds));
    g.write_float(camera + closeup::lift, lift);
    leave_in_v1(c, word(kLiftPerStep.bits));
    leave_in_f0(c, lift);
    cost(c, 11);
    return close();
}

// Un brazo que cuelga del punto que mira la camara: lo gira por su angulo y despues lo pone en los ejes del plano. Cambian los lugares de la pila, el giro y los puntos de retorno.
struct SwungArm {
    std::uint32_t arm, angle, turn, turn_copy, axes, axes_copy, turned, placed;  // en la pila del original: el brazo (Vec4), su angulo, las matrices y los dos pasos
    std::uint32_t rotate;                                                        // la funcion que gira la matriz por el angulo
    std::uint32_t backs[9];

    // Deja el brazo ya puesto en `arm` y se lo suma a `eye`. false = no volvio.
    bool run(Cpu &c, std::uint32_t depth, std::uint32_t frame, std::uint32_t scene_axes, std::uint32_t eye) const {
        constexpr std::uint32_t kY = 4u, kZ = 8u;
        Guest g{&c, depth};
        const auto ask = [&](int cycles, std::uint32_t target, std::uint32_t back, auto... values) {
            cost(c, cycles);
            return call_game(c, depth, target, back, values...);
        };
        if (!ask(0, fn::mat4_set_identity_cached_00137DB0, backs[0], frame + turn)) return false;
        if (!ask(3, rotate, backs[1], frame + turn, frame + angle)) return false;
        if (!ask(3, fn::mat4_copy_00137CA0, backs[2], frame + turn_copy, c.r[v0].d[0])) return false;
        if (!ask(3, fn::mat4_copy_00137CA0, backs[3], frame + axes, scene_axes)) return false;
        if (!ask(2, fn::get_address_at_offset_48_00145530, backs[4], frame + axes)) return false;
        if (!ask(2, fn::vec4_set_origin_00145500, backs[5], c.r[v0].d[0])) return false;  // solo los ejes, sin el lugar
        if (!ask(3, fn::mat4_copy_00137CA0, backs[6], frame + axes_copy, frame + axes)) return false;
        if (!ask(4, fn::vec4_transform_mat4_003239D0, backs[7], frame + turned, frame + arm, frame + axes_copy)) return false;
        if (!ask(4, fn::vec4_transform_mat4_003239D0, backs[8], frame + placed, frame + turned, frame + turn_copy)) return false;
        g.copy128(frame + placed, frame + arm, v0);
        for (const std::uint32_t axis : {0u, kY, kZ}) g.write_float(eye + axis, g.add(g.read_float(eye + axis), g.read_float(frame + arm + axis)));
        return true;
    }
};

// object_fill_and_copy_64_bytes_by_kind_003C1150(a0 = resultado, Mat4; a1 = camara_pelea; a2 = luchador): donde esta el punto del cuerpo que mira el primer plano, segun camara_pelea::paso_modo
// (los miles del numero del plano). Con otro valor daria la identidad; no pasa, porque el pedido solo guarda 0, 1 o 2.
// MOD-HOOK: que punto del cuerpo mira un primer plano: uno nuevo va en este switch y se pide con los miles del numero (hoy 3 o mas usa el 2; ver fight_camera_start_closeup_003C1280).
bool object_fill_and_copy_64_bytes_by_kind_003C1150(Cpu &c, std::uint32_t depth) {
    constexpr OriginalFrame kFrame{256u, 0u, 3u};
    constexpr std::uint32_t kNode = 0u, kFirstPoint = 1u, kSecondPoint = 2u;            // de donde sale
    constexpr std::uint32_t kFirstPointMethod = 60u, kSecondPointMethod = 64u;          // metodos del luchador: escriben la Mat4 en a0
    constexpr std::uint32_t kSecondPlace = 64u, kFirstPlace = 128u, kPlace = 192u;      // en la pila
    Guest g{&c, depth};
    std::uint64_t &result = c.r[s0].d[0], &fighter = c.r[s1].d[0], &camera = c.r[s2].d[0];
    const std::uint32_t frame = kFrame.open(c);
    camera = c.r[a1].d[0];
    fighter = c.r[a2].d[0];
    result = c.r[a0].d[0];
    const auto ask = [&](int cycles, std::uint32_t target, std::uint32_t back, auto... values) {  // false = no volvio
        cost(c, cycles);
        return call_game(c, depth, target, back, values...);
    };
    const auto copy = [&](std::uint64_t from, std::uint64_t to) { for (std::uint32_t row = 0u; row < 64u; row += 16u) g.copy128(from + row, to + row, v1); };
    const auto method = [&](std::uint32_t which) { return g.read32(g.read32(fighter + luchador::tabla_virtual) + which); };

    if (!ask(10, fn::mat4_set_identity_00322CE0, 0x003C1178u, frame + kPlace)) return true;
    switch (g.read32(camera + camara_pelea::paso_modo)) {
    case kSecondPoint:
        if (!ask(9, method(kSecondPointMethod), 0x003C1218u, frame + kSecondPlace, fighter)) return true;
        copy(frame + kSecondPlace, frame + kPlace);
        cost(c, 9);
        break;
    case kFirstPoint:
        if (!ask(12, method(kFirstPointMethod), 0x003C11E0u, frame + kFirstPlace, fighter)) return true;
        copy(frame + kFirstPlace, frame + kPlace);
        cost(c, 10);
        break;
    case kNode:
        copy(g.read32(fighter + luchador::puntero_nodo), frame + kPlace);
        cost(c, 20);
        break;
    default: cost(c, 11); break;
    }
    if (!ask(2, fn::mat4_set_identity_00322CE0, 0x003C1244u, result)) return true;
    copy(frame + kPlace, result);
    cost(c, 15);
    return kFrame.close(c);
}

// Un cuadro del primer plano, por pasos. Los registros s0-s2 y f20 y los lugares de la pila son los del original: si una llamada no vuelve, la traduccion sigue desde ahi.
// MOD-HOOK: encuadre del primer plano: kArmLength, cuantas unidades mide el brazo por cada unidad de closeup::distance; kEyeLevel, cuanto mas arriba del punto del cuerpo se mira (negativo es arriba);
// MOD-HOOK: dato::camara_primer_plano_codigo_media_vuelta, con que codigo_vigente se ve desde el otro lado.
struct CloseupFrame {
    static constexpr Float kArmLength{f32(17.0f)}, kEyeLevel{f32(-1.0f)};
    static constexpr std::uint32_t kY = 4u, kZ = 8u, kPosition = 48u;  // la posicion, dentro de una Mat4
    // En la pila del original: los puntos son Vec4; kSceneAxes y kPlace*, Mat4.
    static constexpr std::uint32_t kUp = 784u, kRival = 352u, kRivalFlat = 816u, kOwn = 336u, kOwnFlat = 848u, kLook = 368u, kSceneAxes = 1152u;
    static constexpr std::uint32_t kPlaceRival = 928u, kPlaceAgain = 992u, kPlace = 1056u, kGap = 864u, kHalved = 880u, kHalf = 896u, kMiddle = 912u;
    static constexpr std::uint32_t kTilt = 1120u, kArm = 1136u, kTarget = 1216u, kEye = 1232u, kSecond = 1248u, kFirst = 1264u, kCenter = 1280u, kPitchAngle = 1304u, kYawAngle = 1308u;

    Cpu &c;
    std::uint32_t depth, camera, frame;
    Guest g{&c, depth};
    std::uint64_t &held = c.r[s0].d[0], &eye_y = c.r[s1].d[0], &self = c.r[s2].d[0];  // `held`: segun el paso, el rival, la direccion de la z del ojo, el luchador o closeup::snaps_at_end

    template <class... A> bool ask(int cycles, std::uint32_t target, std::uint32_t back, A... values) {  // false = no volvio
        cost(c, cycles);
        return call_game(c, depth, target, back, values...);
    }
    Float at(std::uint32_t place) const { return g.read_float(frame + place); }
    Float field(std::uint32_t offset) const { return g.read_float(camera + offset); }
    std::uint32_t followed() const { return g.read32(camera + camara_pelea::luchador); }

    // El punto del cuerpo que se mira o, con closeup::frames_both, el medio entre el del luchador y el de su rival. Si no tiene rival, el suyo.
    bool find_center() {
        if (!ask(12, fn::object_fill_and_copy_64_bytes_by_kind_003C1150, 0x003C0A60u, frame + kPlace, self, followed())) return false;
        const bool both = g.read8(camera + closeup::frames_both) != 0u;
        g.copy128(frame + kPlace + kPosition, frame + kCenter, v1);
        cost(c, 5);
        if (!both) return true;
        const std::uint32_t fighter = followed();
        held = word(g.read32(fighter + luchador::rival));
        cost(c, 4);
        if (held == 0u) return true;
        if (!ask(3, fn::object_fill_and_copy_64_bytes_by_kind_003C1150, 0x003C0A90u, frame + kPlaceAgain, self, fighter)) return false;
        g.copy128(frame + kPlaceAgain + kPosition, frame + kFirst, v0);
        if (!ask(7, fn::object_fill_and_copy_64_bytes_by_kind_003C1150, 0x003C0AACu, frame + kPlaceRival, self, held)) return false;
        g.copy128(frame + kPlaceRival + kPosition, frame + kSecond, v1);
        eye_y = word(frame + kFirst + kY);
        held = word(frame + kFirst + kZ);
        const Float x = g.sub(at(kSecond), at(kFirst)), y = g.sub(at(kSecond + kY), at(kFirst + kY));
        write_point(g, frame + kGap, x, y, g.sub(at(kSecond + kZ), at(kFirst + kZ)));
        if (!ask(28, fn::vec4_divide_copy_00323A50, 0x003C0B1Cu, frame + kHalved, frame + kGap, Float{f32(2.0f)})) return false;
        g.copy128(frame + kHalved, frame + kHalf, v0);
        const Float middle_x = g.add(at(kFirst), at(kHalf)), middle_y = g.add(at(kFirst + kY), at(kHalf + kY));
        write_point(g, frame + kMiddle, middle_x, middle_y, g.add(at(kFirst + kZ), at(kHalf + kZ)));
        g.copy128(frame + kMiddle, frame + kCenter, v0);
        cost(c, 22);
        return true;
    }

    // El objetivo, y los angulos, la distancia y la altura de este cuadro.
    bool advance() {
        static constexpr AngleStore kYaw{0x003C105Cu, 0x003C1084u, 0x003C0C28u, 0x003C0C38u}, kPitch{0x003C10ACu, 0x003C10D4u, 0x003C0C90u, 0x003C0CA0u};
        write_origin(g, frame + kEye);
        eye_y = word(frame + kEye + kY);
        held = word(frame + kEye + kZ);
        const Float raised = g.add(kEyeLevel, field(closeup::lift)), y = g.add(at(kCenter + kY), raised), x = g.add(at(kCenter), kZero);
        write_point(g, frame + kTarget, x, y, g.add(at(kCenter + kZ), kZero));
        cost(c, 30);
        if (!turn(camara_pelea::interpolador_guinada, closeup::yaw_speed, 0x003C0BECu, kYaw)) return false;
        cost(c, 7);
        if (!turn(camara_pelea::interpolador_b, closeup::pitch_speed, 0x003C0C54u, kPitch)) return false;
        for (const auto &[what, speed] : {std::pair{closeup::distance, closeup::distance_speed}, std::pair{closeup::height, closeup::height_speed}})
            g.write_float(camera + what, g.mul_add(field(what), field(speed), field(camara_pelea::dt)));
        const Float yaw = field(camara_pelea::interpolador_guinada);
        g.write_float(frame + kYawAngle, yaw);
        const std::uint32_t mirrored = g.read16(from_gp(c, gp_::camara_primer_plano_codigo_media_vuelta)), code = g.read16(g.read32(camera + closeup::attacker) + luchador::codigo_vigente);
        c.f[20] = field(camara_pelea::interpolador_b).bits;  // el cabeceo
        cost(c, 21);
        if (mirrored != code) return true;
        g.write_float(frame + kYawAngle, g.add(yaw, kHalfTurn));
        cost(c, 8);
        return !cut_point(c, 0x003C0CF4u);
    }
    bool turn(std::uint32_t angle, std::uint32_t speed, std::uint32_t back, const AngleStore &store) {
        const std::uint32_t object = camera + angle;
        c.f[20] = g.mul(field(speed), field(camara_pelea::dt)).bits;
        if (!ask(0, angle_method(g, object, kGetAngle), back, object)) return false;
        const Float next = g.add(Float{c.f[20]}, Float{c.f[0]});
        cost(c, 1);
        return store.run(c, depth, object, next);
    }

    // Los ejes del plano: mirando del que ataca a su rival, los dos a la misma altura. El rival se lee aunque no haya.
    bool find_axes() {
        const auto flatten = [&](std::uint32_t fighter, std::uint32_t place, std::uint32_t flat) {
            g.copy128(g.read32(fighter + luchador::puntero_nodo) + kPosition, frame + place, v0);
            g.write_float(frame + place + kY, g.read_float(from_gp(c, gp_::camara_primer_plano_altura_ejes)));
            g.copy128(frame + place, frame + flat, v0);
        };
        const std::uint32_t attacker = g.read32(camera + closeup::attacker);
        write_point(g, frame + kUp, kZero, negated(kOne), kZero);
        flatten(g.read32(attacker + luchador::rival), kRival, kRivalFlat);
        flatten(attacker, kOwn, kOwnFlat);
        if (!ask(41, fn::mat4_set_identity_00322CE0, 0x003C0D98u, frame + kLook)) return false;
        if (!ask(5, fn::math_matrix_build_look_direction_basis_00145610, 0x003C0DACu, frame + kLook, frame + kOwnFlat, frame + kRivalFlat, frame + kUp)) return false;
        if (!ask(2, fn::mat4_set_identity_00322CE0, 0x003C0DB4u, frame + kSceneAxes)) return false;
        for (std::uint32_t row = 0u; row < 64u; row += 16u) g.copy128(frame + kLook + row, frame + kSceneAxes + row, a1);
        return true;
    }

    // El ojo: desde el objetivo, un brazo hacia atras girado por la guinada y, si hay cabeceo, otro hacia abajo girado por el cabeceo.
    bool place_eye() {
        static constexpr SwungArm kBack{kArm, kYawAngle, 208u, 608u, 272u, 672u, 736u, 752u, fn::mat4_pre_rotate_a_00137D00,
                                        {0x003C0E10u, 0x003C0E1Cu, 0x003C0E28u, 0x003C0E34u, 0x003C0E3Cu, 0x003C0E44u, 0x003C0E50u, 0x003C0E60u, 0x003C0E70u}};
        static constexpr SwungArm kDown{kTilt, kPitchAngle, 80u, 432u, 144u, 496u, 560u, 576u, fn::mat4_pre_rotate_b_0019EE40,
                                        {0x003C0EFCu, 0x003C0F08u, 0x003C0F14u, 0x003C0F20u, 0x003C0F28u, 0x003C0F30u, 0x003C0F3Cu, 0x003C0F4Cu, 0x003C0F5Cu}};
        g.copy128(frame + kTarget, frame + kEye, v1);
        write_point(g, frame + kArm, kZero, kZero, g.mul(negated(kArmLength), field(closeup::distance)));
        cost(c, 23);
        if (!kBack.run(c, depth, frame, frame + kSceneAxes, frame + kEye)) return false;
        const Float pitch{c.f[20]};
        cost(c, 19);
        if (!equal(c, kZero, pitch)) {
            g.write_float(frame + kPitchAngle, g.add(kHalfTurn, pitch));
            write_point(g, frame + kTilt, kZero, g.mul(kArmLength, field(closeup::distance)), kZero);
            cost(c, 16);
            if (!kDown.run(c, depth, frame, frame + kSceneAxes, frame + kEye)) return false;
            cost(c, 14);
        }
        g.write_float(frame + kEye + kY, g.add(at(kEye + kY), field(closeup::height)));
        if (!ask(5, fn::get_constant_40_float_00287B40, 0x003C0FA8u)) return false;
        if (!ask(5, fn::push_apart_00146250, 0x003C0FBCu, frame + kEye, frame + kTarget, Float{c.f[0]}, kZero)) return false;
        g.copy128(frame + kEye, camera + camara_pelea::ojo, v1);
        g.copy128(frame + kTarget, camera + camara_pelea::objetivo, v1);
        return true;
    }

    // Descuenta el cuadro. Al terminar, si el golpe le va a llenar el medidor al rival del que se mira, espera quieta (el plano de medidor lleno viene enseguida); si no, vuelve a la pelea.
    bool count_down() {
        const Float left = g.sub(field(closeup::time_left), field(camara_pelea::dt));
        g.write_float(camera + closeup::time_left, left);
        leave_in_f0(c, kZero);
        cost(c, 11);
        if (!less_or_equal(c, left, kZero)) return true;
        const std::uint32_t rival = g.read32(followed() + luchador::rival);
        cost(c, 4);
        if (rival != 0u) {
            if (!ask(2, fn::return_self_if_field_84_zero_002B0C30, 0x003C1000u, rival)) return false;
            held = c.r[v0].d[0];
            cost(c, 3);
            if (held != 0u) {
                const std::uint32_t status = u32(held) + luchador::estado;
                if (!ask(2, fn::fighter_status_gauge_is_full_002B3D40, 0x003C1014u, status)) return false;
                cost(c, 3);
                if ((c.r[v0].d[0] & 0xFFu) == 0u) {
                    if (!ask(2, fn::fighter_status_gauge_will_fill_002B4220, 0x003C1028u, status)) return false;
                    cost(c, 2);
                    if (c.r[v0].d[0] != 0u) {
                        held = word(followed());
                        if (!ask(4, fn::fight_camera_set_mode_002897F0, 0x003C1040u, self, modo_camara::vuelve_al_seguimiento)) return false;
                        g.write32(camera + camara_pelea::luchador, u32(held));
                        cost(c, 2);
                        return true;
                    }
                }
            }
        }
        held = g.read8(camera + closeup::snaps_at_end);
        if (!ask(4, fn::fight_camera_return_to_follow_00288BA0, 0x003C1118u, self, g.read32(camera + closeup::attacker))) return false;
        cost(c, 2);
        if (held == 0u) return true;
        if (!ask(2, fn::object_dispatch_by_state_value_00289400, 0x003C1128u, self)) return false;
        return ask(2, fn::fight_camera_dispatch_mode_00289550, 0x003C1130u, self);
    }
};

// fight_camera_mode_09_closeup_003C0A30(a0 = camara_pelea): un cuadro del primer plano. No choca con el escenario.
bool fight_camera_mode_09_closeup_003C0A30(Cpu &c, std::uint32_t depth) {
    constexpr OriginalFrame kFrame{1312u, 16u, 3u};
    const std::uint32_t camera = argument(c, 0), frame = kFrame.open(c);
    st32(frame, c.f[20]);
    c.r[s2].d[0] = c.r[a0].d[0];
    st8(camera + camara_pelea::bandera_recien_iniciada, 0u);
    CloseupFrame shot{c, depth, camera, frame};
    if (!shot.find_center() || !shot.advance() || !shot.find_axes() || !shot.place_eye() || !shot.count_down()) return true;
    c.f[20] = ld32(frame);
    cost(c, 7);
    return kFrame.close(c);
}

}  // namespace clean
