// camera: poner a mano un modo de la camara de la pelea, en C++ comun (etapa 4). Lo incluye overrides.cpp. Los ayudantes del cambio de modo
// y el resto del seguimiento estan en camera_fight_clean.cpp.
// Como leer estas funciones: el comienzo de fighter_damage_tasks.cpp.
// Comprobacion: python tools/re/etapa4_check.py 288B20 2897F0 3C1AD0

// fight_camera_reset_00288B20(a0 = camara_pelea): deja la camara quieta (modo 0) y sin nadie a quien seguir.
Task fight_camera_reset_00288B20(Guest &g) {
    const std::uint32_t camera = u32(g.arg(0));
    clean::enter_camera_mode(g, camera, modo_camara::quieta);
    const clean::Veil veil = clean::Veil::of_combat(g);
    g.cycles(21);
    const std::uint64_t answer = co_await g.invoke(veil.hide_method, 0x00288B74u, veil.object, 1u);
    clean::restart_camera_mode(g, camera);
    g.write32(camera + camara_pelea::luchador, 0u);
    g.cycles(10);
    co_return answer;
}

// fight_camera_set_mode_002897F0(a0 = camara_pelea, a1 = modo): pone ese modo, siguiendo al mismo luchador.
// MOD-HOOK: transicion de la camara a un modo cualquiera (modo_camara): empieza de cero, esconde el velo y devuelve el tiempo a lo normal.
Task fight_camera_set_mode_002897F0(Guest &g) {
    const std::uint32_t camera = u32(g.arg(0)), mode = u32(g.arg(1));
    clean::enter_camera_mode(g, camera, mode);
    const clean::Veil veil = clean::Veil::of_combat(g);
    g.cycles(21);
    const std::uint64_t answer = co_await g.invoke(veil.hide_method, 0x00289844u, veil.object, 1u);
    clean::restart_camera_mode(g, camera);
    g.cycles(9);
    co_return answer;
}

// camera_lerp_eye_target_to_fighter_00286760(a0 = camara_pelea, f12 y f13 = que parte de lo que falta recorren el ojo y el objetivo): lleva la camara hacia donde querria estar con los dos
// luchadores, a la rapidez que le digan. Sin luchador no hace nada. La usan los modos que vuelven a la pelea.
Task camera_lerp_eye_target_to_fighter_00286760(Guest &g) {
    constexpr std::uint32_t kTargetGoal = 176u, kEyeGoal = 192u;  // en la pila del original
    static constexpr clean::Approach kWays[] = {
        {camara_pelea::ojo, kEyeGoal, 160u, 128u, 144u, 112u, 0x002867FCu, 0x0028680Cu, 0x00286818u, 0x00286828u, 0x00286834u, 0x00286848u, 2, 0},
        {camara_pelea::objetivo, kTargetGoal, 96u, 64u, 80u, 48u, 0x00286884u, 0x00286894u, 0x002868A0u, 0x002868B0u, 0x002868BCu, 0x002868D0u, 1, 0}};
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t camera = u32(self), frame = reg(c, sp), fighter = g.read32(camera + camara_pelea::luchador);
    const Float shares[] = {Float{c.f[12]}, Float{c.f[13]}};
    clean::leave_in_v1(c, word(fighter));
    g.cycles(10);
    if (fighter != 0u) {
        clean::write_origin(g, frame + kEyeGoal);
        clean::write_origin(g, frame + kTargetGoal);
        g.cycles(14);
        co_await g.invoke(fn::fight_camera_compute_eye_target_pair_002873A0, 0x002867C0u, self, frame + kEyeGoal, frame + kTargetGoal, 0, 0);
        for (int i = 0; i < 2; ++i) {
            const clean::Approach &way = kWays[i];
            const std::uint32_t point = camera + way.point;
            clean::leave_in_f0(c, clean::kZero);
            g.cycles(5);
            if (clean::less_or_equal(c, shares[i], clean::kZero)) continue;
            g.cycles(6);
            if (clean::less(c, shares[i], clean::kOne)) {
                g.cycles(4);
                co_await g.invoke(fn::subtract_vec3_set_w_one_00285FA0, way.back_gap, frame + way.gap, frame + way.goal, point);
                g.cycles(4);
                co_await g.invoke(fn::vec4_scale_00323B10, way.back_scaled, frame + way.scaled, frame + way.gap, shares[i]);
                g.cycles(3);
                co_await g.invoke(fn::vec4_copy_001FD0B0, way.back_step, frame + way.step, frame + way.scaled);
                g.cycles(4);
                co_await g.invoke(fn::add_vec3_set_w_one_00285F60, way.back_moved, frame + way.moved, point, frame + way.step);
                g.cycles(3);
                co_await g.invoke(fn::vec4_assign_001474E0, way.back_done, point, frame + way.moved);
                g.cycles(way.after_step);
            } else {
                g.cycles(3);
                co_await g.invoke(fn::vec4_assign_001474E0, way.back_jump, point, frame + way.goal);
                g.cycles(way.after_jump);
            }
        }
    }
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// ---- Como empieza cada modo ----
//
// Las tres piden un modo y a quien mirar. Si la camara ya esta en ese modo no empieza de nuevo: solo cambia de luchador.

// fight_camera_start_bba_00285FE0(a0 = camara_pelea, a1 = luchador): el modo del Big Bang Attack, desde su primer paso. Guarda donde estaban el ojo y el objetivo, aunque el modo no lo lee.
Task fight_camera_start_bba_00285FE0(Guest &g) {
    constexpr std::uint32_t kEyeAtStart = 16u, kTargetAtStart = 28u;  // de camara_pelea en este modo: dos vectores de 12 bytes
    Cpu &c = *g.c;
    const std::uint32_t camera = u32(g.arg(0)), fighter = u32(g.arg(1)), mode = g.read16(camera + camara_pelea::modo);
    std::uint64_t answer = c.r[v0].d[0];
    clean::leave_in_v1(c, mode);
    g.cycles(9);
    if (mode != modo_camara::big_bang_attack) {
        clean::enter_camera_mode(g, camera, modo_camara::big_bang_attack);
        const clean::Veil veil = clean::Veil::of_combat(g);
        g.cycles(17);
        answer = co_await g.invoke(veil.hide_method, 0x00286084u, veil.object, 1u);
        clean::restart_camera_mode(g, camera);
        g.cycles(6);
        co_await g.loop(0x00286004u);
    }
    g.write32(camera + camara_pelea::luchador, fighter);
    g.write16(camera + camara_pelea::paso_modo, paso_camara_bba::prepara_plano);
    for (std::uint32_t axis = 0u; axis < 12u; axis += 4u) g.write_float(camera + kEyeAtStart + axis, g.read_float(camera + camara_pelea::ojo + axis));
    for (std::uint32_t axis = 0u; axis < 12u; axis += 4u) g.write_float(camera + kTargetAtStart + axis, g.read_float(camera + camara_pelea::objetivo + axis));
    clean::leave_in_f0(c, g.read_float(camera + camara_pelea::objetivo + 8u));
    g.cycles(20);
    co_return answer;
}

// fight_camera_start_mode_02_00288A80(a0 = camara_pelea, a1 = luchador): el modo que muestra la entrada de un equipo.
Task fight_camera_start_mode_02_00288A80(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t camera = u32(g.arg(0)), fighter = u32(g.arg(1)), mode = g.read16(camera + camara_pelea::modo);
    std::uint64_t answer = c.r[v0].d[0];
    clean::leave_in_v1(c, mode);
    g.cycles(9);
    if (mode != modo_camara::entrada_un_equipo) {
        clean::enter_camera_mode(g, camera, modo_camara::entrada_un_equipo);
        const clean::Veil veil = clean::Veil::of_combat(g);
        g.cycles(17);
        answer = co_await g.invoke(veil.hide_method, 0x00288AF4u, veil.object, 1u);
        clean::restart_camera_mode(g, camera);
        g.cycles(6);
        co_await g.loop(0x00288AA4u);
    }
    g.write_float(camera + clean::kShotClock, clean::kZero);
    g.write32(camera + camara_pelea::luchador, fighter);
    g.cycles(8);
    co_return answer;
}

// fight_camera_start_mode_10_00284E50(a0 = camara_pelea, a1 = luchador): el plano fijo de los dos, por encima del hombro del rival.
Task fight_camera_start_mode_10_00284E50(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t camera = u32(g.arg(0)), fighter = u32(g.arg(1)), mode = g.read16(camera + camara_pelea::modo);
    std::uint64_t answer = c.r[v0].d[0];
    clean::leave_in_v1(c, mode);
    g.cycles(9);
    if (mode != modo_camara::plano_fijo_espalda) {
        clean::enter_camera_mode(g, camera, modo_camara::plano_fijo_espalda);
        const clean::Veil veil = clean::Veil::of_combat(g);
        g.cycles(17);
        answer = co_await g.invoke(veil.hide_method, 0x00284EC0u, veil.object, 1u);
        clean::restart_camera_mode(g, camera);
        g.cycles(6);
        co_await g.loop(0x00284E74u);
    }
    g.write32(camera + camara_pelea::luchador, fighter);
    g.cycles(7);
    co_return answer;
}

// fight_camera_mode_01_wait_003C09A0(a0 = camara_pelea): el modo que espera para volver a la pelea. No mueve nada: vuelve cuando el luchador deja de atacar y pasaron kLeastWait cuadros.
// Mientras el luchador se esta yendo del combate, sigue esperando.
// MOD-HOOK: kLeastWait: cuantos cuadros se queda quieta la camara, como minimo, antes de volver a seguir la pelea.
Task fight_camera_mode_01_wait_003C09A0(Guest &g) {
    constexpr Float kLeastWait{f32(5.0f)};
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t camera = u32(self);
    g.cycles(8);
    std::uint64_t answer = co_await g.invoke(fn::return_self_if_field_84_zero_002B0C30, 0x003C09C0u, g.read32(camera + camara_pelea::luchador));
    bool returns = false;
    g.cycles(2);
    if (answer != 0u) {
        const std::uint32_t action = g.read16(answer + luchador::accion);
        clean::leave_in_v1(c, action);
        g.cycles(4);
        if (action != g.read16(clean::from_gp(c, gp_::camara_accion_que_hace_esperar))) {
            clean::leave_in_v1(c, word(kLeastWait.bits));
            clean::leave_in_f0(c, kLeastWait);
            returns = !clean::less(c, g.read_float(camera + camara_pelea::reloj_modo), kLeastWait);
            g.cycles(returns ? 8 : 7);
        }
    }
    g.cycles(2);
    if (returns) {
        g.cycles(3);
        answer = co_await g.invoke(fn::fight_camera_return_to_follow_00288BA0, 0x003C0A14u, self, g.read32(camera + camara_pelea::luchador));
        g.cycles(2);
        co_await g.loop(0x003C0A00u);
    }
    g.cycles(6);
    co_return answer;
}

// ---- El primer plano ----

// fight_camera_request_closeup_003C1AD0(a0 = camara_pelea; lo demas, como en fight_camera_start_closeup_003C1280, y ademas f14 = cuanto dura la camara lenta y f15 = a que velocidad): el pedido de
// primer plano de un ataque. Si la camara los acepta, lo empieza y cambia la velocidad de la pelea (tambien cuando a3 vale 0 y el plano no empieza).
// MOD-HOOK: pedido de primer plano: sacar la segunda llamada quita la camara lenta y deja el plano; con kAllowsCloseups en 0 no hay ninguna de las dos.
Task fight_camera_request_closeup_003C1AD0(Guest &g) {
    constexpr std::uint32_t kAllowsCloseups = 289u;  // de camara_pelea; nace en 1 y no se encontro quien la apague
    Cpu &c = *g.c;
    const Float slow_time{c.f[14]}, slow_speed{c.f[15]};
    const std::uint32_t allowed = g.read8(u32(g.arg(0)) + kAllowsCloseups);
    clean::leave_in_v1(c, allowed);
    g.cycles(8);
    if (allowed != 0u) {
        g.cycles(2);
        co_await g.invoke(fn::fight_camera_start_closeup_003C1280, 0x003C1B00u);  // con los argumentos como llegaron
        const std::uint32_t speed = clean::current_combat(c) + combate::control_escala_tiempo;
        g.cycles(5);
        co_await g.invoke(fn::time_scale_start_0013EF70, 0x003C1B14u, speed, slow_speed, slow_time);
        g.cycles(2);
        co_await g.loop(0x003C1AF0u);
    }
    g.cycles(6);
    co_return c.r[v0].d[0];
}
