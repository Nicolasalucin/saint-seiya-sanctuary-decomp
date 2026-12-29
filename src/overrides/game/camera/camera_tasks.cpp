// camera: funciones limpias que llaman a otras del juego (corrutinas con Guest, como las de
// core_engine_tasks.cpp). Lo incluye overrides.cpp; el despacho (start con el marco del original), is_clean y los
// retornos en kCleanReturns estan alla. Registros: v0, v1 y f0 quedan como en el original. Los argumentos que el
// original pone antes de llamar se ponen igual; los que no toca quedan como los dejo la llamada anterior (o quien
// llamo). Los destinos sin nombre van por su direccion.
// l88 (2026-12-15, pc2).

namespace {

// camera_rig_construct_00159760: +0 = el campo +8 de lo que devuelve get_game_001363C0; ojo, objetivo y origen quedan en
// (0, 0, 0, 1), la animacion y sus claves en 0 y la tabla 0x004BA880 en +124. Devuelve a0.
Task camera_rig_construct_00159760(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t saved = g.arg(0);
    const std::uint32_t self = u32(saved);
    const auto punto = [&](std::uint32_t campo) {
        g.write32(self + campo, 0u);
        g.write32(self + campo + 4u, 0u);
        g.write32(self + campo + 8u, 0u);
        g.write32(self + campo + 12u, f32(1.0f));
    };
    g.cycles(5);
    co_await g.invoke(fn::get_game_001363C0, 0x00159774u);
    const std::uint32_t camara = g.read32(c.r[v0].w[0] + juego::camara_principal);
    punto(controlador_camara::ojo);
    punto(controlador_camara::objetivo);
    g.write32(self + controlador_camara::camara, camara);
    g.write32(self + controlador_camara::tabla_virtual, 0x004BA880u);
    g.write32(self + controlador_camara::animacion, 0u);
    g.write32(self + controlador_camara::claves_ojo, 0u);
    g.write32(self + controlador_camara::claves_objetivo, 0u);
    g.write32(self + controlador_camara::claves_giro, 0u);
    g.write32(self + controlador_camara::claves_fov, 0u);
    punto(controlador_camara::origen);
    g.write8(self + controlador_camara::retenido, 0u);
    li(c, v1, 0x004BA880u);
    g.cycles(29);
    co_return saved;
}

// destruct_0015BBE0: si a0 no es 0, pone la tabla 0x004BAA50 en +4, llama a destruct_00148A00(a0 + 64, -1) y a
// destroy_00317490(a0, 0) y, si a1 (16 bits con signo) es mayor que 0, a operator_delete_00100400. Devuelve a0.
Task destruct_0015BBE0(Guest &g) {
    const std::uint64_t saved = g.arg(0);
    const std::uint32_t self = u32(saved);
    const bool borra = i16(g.arg(1)) > 0;
    g.cycles(7);
    if (saved != 0) {
        g.cycles(5);
        g.write32(self + objeto_con_gestor::tabla_virtual, dato::tv_objeto_con_gestor);
        g.cycles(2);
        co_await g.invoke(fn::destruct_00148A00, 0x0015BC18u, self + objeto_con_gestor::gestor_tareas, -1);
        g.cycles(3);
        co_await g.invoke(fn::destroy_00317490, 0x0015BC24u, saved, 0u);
        g.cycles(4);
        if (borra) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, 0x0015BC3Cu, saved);
        }
    }
    g.cycles(6);
    co_return saved;
}

// camera_view_destroy_0015E1E0: si a0 no es 0, llama a destruct_00148A00(a0, -1) y, si a1 (16 bits con signo) es mayor que 0, a
// operator_delete_00100400. Devuelve a0.
Task camera_view_destroy_0015E1E0(Guest &g) {
    const std::uint64_t self = g.arg(0);
    const bool borra = i16(g.arg(1)) > 0;
    g.cycles(7);
    if (self != 0) {
        g.cycles(2);
        co_await g.invoke(fn::destruct_00148A00, 0x0015E204u, self, -1);
        g.cycles(4);
        if (borra) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, 0x0015E21Cu, self);
        }
    }
    g.cycles(6);
    co_return self;
}

// camera_view_release_frame_sprite_0015E780: llama al metodo +12 de la tabla de +736 con a0 + 672; si +912 no es 0, llama con el a destroy_00327EE0 (en
// +128 y +80), destroy_0031E2A0 y operator_delete_00100400. Deja +912 en 0.
Task camera_view_release_frame_sprite_0015E780(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = u32(g.arg(0));
    const std::uint32_t metodo = g.read32(g.read32(self + 736u) + 12u);
    g.cycles(9);
    co_await g.invoke(metodo, 0x0015E7A4u, self + 672u);
    const std::uint32_t obj = g.read32(self + 912u);
    g.cycles(3);
    if (obj != 0) {
        g.cycles(3);
        co_await g.invoke(fn::destroy_00327EE0, 0x0015E7BCu, obj + 128u, -1);
        g.cycles(3);
        co_await g.invoke(fn::destroy_00327EE0, 0x0015E7C8u, obj + 80u, -1);
        g.cycles(3);
        co_await g.invoke(fn::destroy_0031E2A0, 0x0015E7D4u, obj, -1);
        g.cycles(2);
        co_await g.invoke(fn::operator_delete_00100400, 0x0015E7DCu, obj);
    }
    g.write32(self + 912u, 0u);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// camera_view_toggle_sprite_parts_0015E850: con los tres objetos que empiezan en +912 (+128, +0 y +80) llama a pointer_array_insert_at_index_00321C40(lista, objeto,
// [lista + 16]) si a1 no es 0, o a pointer_array_find_and_remove_00321AA0(lista, objeto) si es 0. La lista es el campo +8 de a0 + 192 (o de 0).
Task camera_view_toggle_sprite_parts_0015E850(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t saved = g.arg(0);
    const std::uint32_t self = u32(saved);
    const bool agrega = g.arg(1) != 0;
    const std::uint32_t base = saved != 0 ? self + camara::area_pantalla : 0u;
    g.cycles(5);
    g.cycles(saved != 0 ? 3 : 2);
    const std::uint32_t obj = g.read32(self + 912u);
    std::uint32_t lista = g.read32(base + 8u);
    if (agrega) {
        std::uint32_t en_16 = g.read32(lista + 16u);
        g.cycles(5);
        co_await g.invoke(fn::pointer_array_insert_at_index_00321C40, 0x0015E884u, lista, obj + 128u, en_16);
        lista = g.read32(base + 8u);
        en_16 = g.read32(lista + 16u);
        g.cycles(4);
        co_await g.invoke(fn::pointer_array_insert_at_index_00321C40, 0x0015E894u, lista, obj, en_16);
        lista = g.read32(base + 8u);
        en_16 = g.read32(lista + 16u);
        g.cycles(4);
        co_await g.invoke(fn::pointer_array_insert_at_index_00321C40, 0x0015E8A4u, lista, obj + 80u, en_16);
        g.cycles(2);
    } else {
        g.cycles(4);
        co_await g.invoke(fn::pointer_array_find_and_remove_00321AA0, 0x0015E8C8u, lista, obj + 128u);
        lista = g.read32(base + 8u);
        g.cycles(3);
        co_await g.invoke(fn::pointer_array_find_and_remove_00321AA0, 0x0015E8D4u, lista, obj);
        lista = g.read32(base + 8u);
        g.cycles(3);
        co_await g.invoke(fn::pointer_array_find_and_remove_00321AA0, 0x0015E8E0u, lista, obj + 80u);
        g.cycles(1);
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// camera_construct_0015E9E0: camera_construct_with_views_and_list_00317D80 con a0, task_manager_construct_with_draw_env_00148B00(a0 + 672, 1), tablas en +176 y +196,
// camera_rig_construct_00159760 en el controlador, +912 = 0 y medio_fov = 0x3EB2B8C3. Devuelve a0.
Task camera_construct_0015E9E0(Guest &g) {
    const std::uint64_t saved = g.arg(0);
    const std::uint32_t self = u32(saved);
    g.cycles(5);
    co_await g.invoke(fn::camera_construct_with_views_and_list_00317D80, 0x0015E9F4u);
    g.cycles(3);
    co_await g.invoke(fn::task_manager_construct_with_draw_env_00148B00, 0x0015EA00u, self + camara::gestor_tareas, 1u);
    g.write32(self + camara::tabla_virtual, dato::tv_camara);
    g.cycles(8);
    g.write32(self + camara::tabla_virtual_secundaria, dato::tv_camara_4bac20);
    co_await g.invoke(fn::camera_rig_construct_00159760, 0x0015EA20u, self + camara::controlador);
    g.write32(self + 912u, 0u);
    g.write32(self + camara::controlador, self);
    g.write32(self + camara::medio_fov, 0x3EB2B8C3u);
    g.cycles(10);
    co_return saved;
}

// camera_view_set_rect_and_attach_pass_0015EA90: metodo +16 de la tabla de +4, menu_set_display_position_and_size_00317330(a0, a1), el byte +324 de [+44] = 0, +36 = 1,
// task_list_reset_nodes_and_pixel_test_00148980(a0 + 64) y pointer_array_insert_at_index_00321C40([+8], [+64], [[+8] + 16]).
Task camera_view_set_rect_and_attach_pass_0015EA90(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t saved = g.arg(0), segundo = g.arg(1);
    const std::uint32_t self = u32(saved);
    const std::uint32_t metodo = g.read32(g.read32(self + 4u) + 16u);
    g.cycles(9);
    co_await g.invoke(metodo, 0x0015EAB4u);
    g.cycles(3);
    co_await g.invoke(fn::menu_set_display_position_and_size_00317330, 0x0015EAC0u, saved, segundo);
    const std::uint32_t en_44 = g.read32(self + 44u);
    g.write8(en_44 + 324u, 0u);
    g.cycles(6);
    g.write8(self + 36u, 1u);
    co_await g.invoke(fn::task_list_reset_nodes_and_pixel_test_00148980, 0x0015EAD8u, self + 64u);
    const std::uint32_t en_64 = g.read32(self + 64u);
    g.cycles(4);
    const std::uint32_t lista = g.read32(self + 8u);
    const std::uint32_t en_16 = g.read32(lista + 16u);
    g.cycles(3);
    co_await g.invoke(fn::pointer_array_insert_at_index_00321C40, 0x0015EAF4u, lista, en_64, en_16);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// construct_002753E0: camera_construct_0015E9E0, tablas en +176 y +196, gs_vram_local_copy_packet_construct_00327D50 en +928, construct_00328560 en +1024,
// +1036 = 0, sprite_quad_build_packet_template_512_0031E310 en +1040 con un vector de ceros y 4 bytes en 128, object_init_constants_00327F40 en +1120 y +1168 y
// mat4_set_identity_00322CE0 en +1216 y +1280. Devuelve a0.
Task construct_002753E0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t saved = g.arg(0);
    const std::uint32_t self = u32(saved);
    const std::uint32_t marco = c.r[sp].w[0];
    g.cycles(6);
    co_await g.invoke(fn::camera_construct_0015E9E0, 0x002753F8u);
    g.write32(self + camara_compuesta::tabla_virtual, dato::tv_camara_compuesta);
    g.cycles(8);
    g.write32(self + camara_compuesta::tabla_virtual_secundaria, dato::tv_vista_camara);
    co_await g.invoke(fn::gs_vram_local_copy_packet_construct_00327D50, 0x00275418u, self + camara_compuesta::paquete_grafico);
    g.cycles(2);
    co_await g.invoke(fn::construct_00328560, 0x00275420u, self + 1024u);
    g.write32(self + 1036u, 0u);
    const std::uint32_t obj = self + camara_compuesta::grupo_sprites;
    for (std::uint32_t i = 0; i < 4; ++i) {
        g.write8(marco + 76u + i, 128u);
    }
    for (std::uint32_t i = 0; i < 4; ++i) {
        g.write32(marco + 48u + i * 4u, 0u);
    }
    g.cycles(16);
    co_await g.invoke(fn::sprite_quad_build_packet_template_512_0031E310, 0x00275460u, obj, marco + 48u, marco + 76u, 0u);
    g.cycles(2);
    co_await g.invoke(fn::object_init_constants_00327F40, 0x00275468u, obj + 80u);
    g.cycles(2);
    co_await g.invoke(fn::object_init_constants_00327F40, 0x00275470u, obj + 128u);
    g.cycles(2);
    co_await g.invoke(fn::mat4_set_identity_00322CE0, 0x00275478u, self + camara_compuesta::matriz_proyeccion);
    g.cycles(2);
    co_await g.invoke(fn::mat4_set_identity_00322CE0, 0x00275480u, self + camara_compuesta::matriz_segunda);
    g.cycles(6);
    co_return saved;
}

// camera_overlay_destroy_002754A0: si a0 no es 0, destroy_00327EE0 en +128 y +80, destroy_0031E2A0(a0, -1) y, si a1 (16 bits con signo) es
// mayor que 0, operator_delete_00100400. Devuelve a0.
Task camera_overlay_destroy_002754A0(Guest &g) {
    const std::uint64_t saved = g.arg(0);
    const std::uint32_t self = u32(saved);
    const bool borra = i16(g.arg(1)) > 0;
    g.cycles(7);
    if (saved != 0) {
        g.cycles(3);
        co_await g.invoke(fn::destroy_00327EE0, 0x002754C8u, self + 128u, -1);
        g.cycles(3);
        co_await g.invoke(fn::destroy_00327EE0, 0x002754D4u, self + 80u, -1);
        g.cycles(3);
        co_await g.invoke(fn::destroy_0031E2A0, 0x002754E0u, saved, -1);
        g.cycles(4);
        if (borra) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, 0x002754F8u, saved);
        }
    }
    g.cycles(6);
    co_return saved;
}

// fight_camera_return_to_follow_00288BA0: fight_camera_follow_pair_00287B50 si el byte sin_entrada de [gp - 28968] y el campo +96 de a1 no son
// 0; si no, fight_camera_follow_single_002883E0. Los argumentos van como llegaron.
Task fight_camera_return_to_follow_00288BA0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t segundo = u32(g.arg(1));
    const bool sin_entrada = g.read8(g.read32(c.r[gp].w[0] - gp_::puntero_combate) + combate::sin_entrada) != 0;
    g.cycles(6);
    if (!sin_entrada) {
        g.cycles(2);
        co_await g.invoke(fn::fight_camera_follow_single_002883E0, 0x00288BECu);
        g.cycles(2);
        co_await g.loop(0x00288BDCu);
    } else {
        const bool hay_96 = g.read32(segundo + 96u) != 0;
        g.cycles(3);
        if (hay_96) {
            g.cycles(2);
            co_await g.invoke(fn::fight_camera_follow_pair_00287B50, 0x00288BCCu);
            g.cycles(2);
        } else {
            g.cycles(2);
            co_await g.invoke(fn::fight_camera_follow_single_002883E0, 0x00288BDCu);
        }
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// camera_construct_with_views_and_list_00317D80: camera_base_construct_identity_views_0031A5D0 con los registros como llegaron, construct_00317520(a0 + 192, a1, a2), tablas en +176 y +196,
// math3d_construct_four_matrices_00316740 en vista_presentada, +560 = a0 + 564, pointer_array_construct_with_capacity_00321E50(a0 + 564, 16, 0) y sprite_construct_with_default_color_00318D40 en +592.
// Devuelve a0.
Task camera_construct_with_views_and_list_00317D80(Guest &g) {
    const std::uint64_t saved = g.arg(0), segundo = g.arg(1), tercero = g.arg(2);
    const std::uint32_t self = u32(saved);
    g.cycles(9);
    co_await g.invoke(fn::camera_base_construct_identity_views_0031A5D0, 0x00317DA4u);
    g.cycles(4);
    co_await g.invoke(fn::construct_00317520, 0x00317DB4u, self + 192u, segundo, tercero);
    g.write32(self + 176u, dato::tv_objeto_menu_compuesto);
    g.cycles(8);
    g.write32(self + 196u, 0x004CBF30u);
    co_await g.invoke(fn::math3d_construct_four_matrices_00316740, 0x00317DD4u, self + camara::vista_presentada);
    g.cycles(6);
    g.write32(self + 560u, self + 564u);
    co_await g.invoke(fn::pointer_array_construct_with_capacity_00321E50, 0x00317DECu, self + 564u, 16u, 0u);
    g.cycles(2);
    co_await g.invoke(fn::sprite_construct_with_default_color_00318D40, 0x00317DF4u, self + 592u);
    g.cycles(7);
    co_return saved;
}

// camera_base_destroy_set_table_0031A580: si a0 no es 0, pone la tabla 0x004CC050 en +176 y, si a1 (16 bits con signo) es mayor que 0, llama a
// operator_delete_00100400. Devuelve a0.
Task camera_base_destroy_set_table_0031A580(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const bool borra = i16(g.arg(1)) > 0;
    g.cycles(6);
    if (self != 0) {
        li(c, v1, 0x004CC050u);
        g.cycles(6);
        g.write32(u32(self) + objeto_menu_compuesto::tabla_virtual, 0x004CC050u);
        if (borra) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, 0x0031A5B8u);
        }
        g.cycles(1);
    }
    g.cycles(4);
    co_return self;
}

// camera_base_construct_identity_views_0031A5D0: tabla 0x004CC050 en +176, mat4_set_identity_00322CE0 en vista y proyeccion, y ojo, angulos y direccion
// en (0, 0, 0, 1). Devuelve a0.
Task camera_base_construct_identity_views_0031A5D0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t saved = g.arg(0);
    const std::uint32_t self = u32(saved);
    g.cycles(8);
    g.write32(self + camara::tabla_virtual, 0x004CC050u);
    co_await g.invoke(fn::mat4_set_identity_00322CE0, 0x0031A5F0u);
    g.cycles(2);
    co_await g.invoke(fn::mat4_set_identity_00322CE0, 0x0031A5F8u, self + camara::proyeccion);
    for (const std::uint32_t campo : {camara::ojo, camara::angulos, camara::direccion}) {
        g.write32(self + campo, 0u);
        g.write32(self + campo + 4u, 0u);
        g.write32(self + campo + 8u, 0u);
        g.write32(self + campo + 12u, f32(1.0f));
    }
    li(c, v1, f32(1.0f));
    g.cycles(18);
    co_return saved;
}

// camera_rig_advance_animation_001588C0(a0 = controlador_camara, a1 = cuadros que pasaron, float *): avanza la animacion de la camara y la pone donde dice. Devuelve en f0 cuantos cuadros puede avanzar lo demas.
// La animacion va a la mitad de los cuadros del juego. Si en menos de un cuadro llega a una clave con kKeyHolds, o a un corte del ojo y del objetivo a la vez, la camara se queda quieta y contesta 0: los cuadros
// se juntan en `tiempo_retenido` y se devuelven todos juntos al pasar la clave. Asi el corte y lo que se mueve en la escena caen en el mismo cuadro. Sin animacion, o terminada, devuelve lo que recibio.
// MOD-HOOK: velocidad de las camaras animadas: kGameFramesPerKey, cuantos cuadros del juego dura uno de la animacion.
Task camera_rig_advance_animation_001588C0(Guest &g) {
    constexpr Float kGameFramesPerKey{f32(2.0f)};
    constexpr std::uint32_t kLength = 4u, kEyeKeys = 8u, kTargetKeys = 10u;  // en la animacion: cuanto dura (float) y cuantas claves tiene de cada cosa (u16)
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const Float passed = g.read_float(g.arg(1));
    const std::uint32_t animation = g.read32(self + controlador_camara::animacion);
    std::uint64_t result = word(animation);
    Float left = passed;
    bool runs = false;
    g.cycles(8);
    if (animation != 0u) {
        runs = clean::less(c, g.read_float(self + controlador_camara::tiempo), g.read_float(animation + kLength));
        g.cycles(5);
    }
    if (runs) {
        const Float time = g.add(g.read_float(self + controlador_camara::tiempo), g.div(passed, kGameFramesPerKey));
        g.write_float(self + controlador_camara::tiempo, time);
        clean::KeySearch target{g.read32(self + controlador_camara::claves_objetivo), clean::kPointKey, time, i32(g.read16(animation + kTargetKeys))};
        g.cycles(13);
        if (!target.is_ahead(c)) {
            while (target.next(c)) co_await g.loop(0x0015895Cu);
        }
        const Float soon = g.add(clean::kOne, time);
        const auto flags_if_near = [&](const clean::KeySearch &search) {  // las banderas de la clave que viene, si falta menos de un cuadro
            const bool is_far = clean::is_before(c, soon, clean::key_time(search.key, search.size));
            g.cycles(is_far ? 1 : 2);
            return is_far ? 0u : g.read16(clean::key_flags(search.key, search.size));
        };
        g.cycles(4);
        const std::uint32_t target_flags = flags_if_near(target);
        clean::KeySearch eye{g.read32(self + controlador_camara::claves_ojo), clean::kPointKey, time, i32(g.read16(animation + kEyeKeys))};
        g.cycles(6);
        if (!eye.is_ahead(c)) {
            while (eye.next(c)) co_await g.loop(0x00158A4Cu);
        }
        g.cycles(2);
        const std::uint32_t eye_flags = flags_if_near(eye);

        const bool asks_to_hold = ((target_flags | eye_flags) & clean::kKeyHolds) != 0u, target_cuts = (target_flags & clean::kKeyCuts) != 0u;
        g.cycles(asks_to_hold ? 7 : target_cuts ? 14 : 11);
        if (asks_to_hold || (target_cuts && (eye_flags & clean::kKeyCuts) != 0u)) {
            g.write_float(self + controlador_camara::tiempo_retenido, g.add(g.read_float(self + controlador_camara::tiempo_retenido), passed));
            g.write8(self + controlador_camara::retenido, 1u);
            g.cycles(6);
            co_await g.loop(0x00158B20u);
            clean::leave_in_v1(c, target_flags);
            result = 1u;
            left = clean::kZero;
        } else {
            result = co_await g.invoke(fn::camera_rig_sample_animation_00158CA0, 0x00158B4Cu, self);
            left = g.add(passed, g.read_float(self + controlador_camara::tiempo_retenido));
            g.write_float(self + controlador_camara::tiempo_retenido, clean::kZero);
            g.write8(self + controlador_camara::retenido, 0u);
            g.cycles(5);
            const std::uint64_t kept = c.r[v1].d[0];
            co_await g.loop(0x00158B20u);
            clean::leave_in_v1(c, kept);
        }
    }
    g.cycles(7);
    clean::leave_in_f0(c, left);
    co_return result;
}

// camera_rig_set_animation_00158BA0: animacion = a1. Si no es 0, llama a string_compare_n_characters_00127840(animacion, 0x0045C188, 3), ubica
// claves_ojo (animacion + 32), claves_objetivo, claves_giro y claves_fov con las cantidades de +8, +10 y +12 (las dos ultimas
// en 0 si +12 o +14 son 0), llama a camera_set_half_fov_0015E490 con [animacion + 16] / 2.0 si hay camara, pone tiempo y
// tiempo_retenido en 0 y llama a camera_rig_sample_animation_00158CA0.
Task camera_rig_set_animation_00158BA0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t saved = g.arg(0);
    const std::uint32_t self = u32(saved);
    const bool hay = g.arg(1) != 0;
    g.write32(self + controlador_camara::animacion, u32(g.arg(1)));
    g.cycles(6);
    if (hay) {
        std::uint32_t anim = g.read32(self + controlador_camara::animacion);
        g.cycles(5);
        co_await g.invoke(fn::string_compare_n_characters_00127840, 0x00158BCCu, anim, 0x0045C188u, 3u);
        anim = g.read32(self + controlador_camara::animacion);
        g.write32(self + controlador_camara::claves_ojo, anim + 32u);
        anim = g.read32(self + controlador_camara::animacion);
        std::uint32_t claves = g.read32(self + controlador_camara::claves_ojo);
        g.write32(self + controlador_camara::claves_objetivo, claves + (g.read16(anim + 8u) << 4));
        anim = g.read32(self + controlador_camara::animacion);
        g.cycles(13);
        if (g.read16(anim + 12u) == 0) {
            g.cycles(2);
            g.write32(self + controlador_camara::claves_giro, 0u);
            co_await g.loop(0x00158C14u);
        } else {
            const std::uint32_t cuantas = g.read16(anim + 10u);
            claves = g.read32(self + controlador_camara::claves_objetivo);
            g.write32(self + controlador_camara::claves_giro, claves + (cuantas << 4));
            g.cycles(5);
        }
        anim = g.read32(self + controlador_camara::animacion);
        g.cycles(4);
        if (g.read16(anim + 14u) == 0) {
            g.cycles(2);
            g.write32(self + controlador_camara::claves_fov, 0u);
            co_await g.loop(0x00158C38u);
        } else {
            const std::uint32_t cuantas = g.read16(anim + 12u);
            claves = g.read32(self + controlador_camara::claves_giro);
            g.write32(self + controlador_camara::claves_fov, claves + (cuantas << 3));
            g.cycles(5);
        }
        const std::uint32_t camara = g.read32(self + controlador_camara::camara);
        g.cycles(3);
        if (camara != 0) {
            anim = g.read32(self + controlador_camara::animacion);
            c.f[0] = g.read32(anim + 16u);
            c.f[12] = fp::ee::div(c.fcr31, c.f[0], 0x40000000u);
            g.cycles(9);
            co_await g.invoke(fn::camera_set_half_fov_0015E490, 0x00158C68u, camara);
        }
        g.write32(self + controlador_camara::tiempo, 0u);
        g.cycles(4);
        g.write32(self + controlador_camara::tiempo_retenido, 0u);
        co_await g.invoke(fn::camera_rig_sample_animation_00158CA0, 0x00158C78u, saved);
        g.cycles(2);
    } else {
        g.cycles(1);
    }
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// camera_sample_vec3_keyframes_00159620(a0 = resultado, Vec4; a1 = claves de un punto; a2 = cuantas, i32 *; a3 = tiempo, float *): donde esta el punto en ese tiempo. Antes de la segunda clave es el de la
// primera; despues, el que da object_interpolate_vec3_between_entries_00159460 entre la que viene y la anterior.
Task camera_sample_vec3_keyframes_00159620(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t result = g.arg(0), first = g.arg(1), time_at = g.arg(3);
    clean::KeySearch search{u32(first), clean::kPointKey, g.read_float(time_at), i32(g.read32(g.arg(2))), 1};
    g.cycles(6);
    if (!search.is_ahead(c)) {
        g.cycles(1);
        while (search.next(c)) co_await g.loop(0x00159670u);
    }
    g.cycles(2);
    if (search.index == 0u) {
        const Float x = g.read_float(search.key), y = g.read_float(search.key + 4u), z = g.read_float(search.key + 8u);
        clean::write_point(g, u32(result), x, y, z);
        clean::leave_in_f0(c, x);
        clean::leave_in_v1(c, word(clean::kOne.bits));
        g.cycles(9);
    } else {
        g.cycles(2);
        const std::uint64_t key = search.key == u32(first) ? first : word(search.key);
        co_await g.invoke(fn::object_interpolate_vec3_between_entries_00159460, 0x001596FCu, result, key, search.key - clean::kPointKey, time_at);
    }
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// camera_destroy_0015DE70: si a0 no es 0, saca la camara de sus listas (pointer_array_reallocate_if_capacity_low_00321A30 y clear_if_owned_00316EE0), libera las partes de
// +1200, +1172 y +928, llama al metodo +12 de la tabla de +736, libera el objeto de +912 y las partes de +784 y +672, llama a
// destruct_00317CE0(a0, 0) y, si a1 (16 bits con signo) es mayor que 0, a operator_delete_00100400. Devuelve a0.
Task camera_destroy_0015DE70(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t saved = g.arg(0);
    const std::uint32_t self = u32(saved);
    const bool borra = i16(g.arg(1)) > 0;
    g.cycles(8);
    if (saved == 0) {
        g.cycles(8);
        co_return saved;
    }
    g.write32(self + camara_2::tabla_virtual, dato::tv_camara_2);
    g.write32(self + camara_2::tabla_virtual_secundaria, dato::tv_camara_2_en_196);
    g.write32(self + camara_2::tabla_virtual_vista, dato::tv_camara_2_en_1072);
    const std::uint32_t en_200 = g.read32(self + 200u);
    g.cycles(11);
    co_await g.invoke(fn::pointer_array_reallocate_if_capacity_low_00321A30, 0x0015DEBCu, en_200);
    g.write8(self + camara_2::bandera_activa, 0u);
    const std::uint32_t en_560 = g.read32(self + camara_2::arreglo_punteros);
    g.cycles(3);
    co_await g.invoke(fn::pointer_array_reallocate_if_capacity_low_00321A30, 0x0015DEC8u, en_560);
    std::uint32_t en_gp = g.read32(c.r[gp].w[0] - gp_::puntero_contexto_grafico);
    g.cycles(5);
    co_await g.invoke(fn::clear_if_owned_00316EE0, 0x0015DEDCu, en_gp, self + 192u);
    en_gp = g.read32(c.r[gp].w[0] - gp_::puntero_contexto_grafico);
    g.cycles(5);
    co_await g.invoke(fn::clear_if_owned_00316EE0, 0x0015DEF0u, en_gp, self + 192u);
    g.cycles(8);
    g.write32(self + camara_2::tabla_virtual_vista, dato::tv_camara_vista);
    g.cycles(3);
    co_await g.invoke(fn::store_table_then_delete_0031C500, 0x0015DFD4u, self + 1200u, -1);
    g.cycles(6);
    co_await g.invoke(fn::destroy_00321DF0, 0x0015DFECu, self + 1172u, 0u);
    g.cycles(3);
    co_await g.invoke(fn::node_list_owner_destroy_0031A1B0, 0x0015DFF8u, self + camara_2::vista, 0u);
    g.cycles(2);
    co_await g.loop(0x0015DEFCu);
    g.cycles(2);
    g.write32(self + camara_2::tabla_virtual, dato::tv_camara);
    g.write32(self + camara_2::tabla_virtual_secundaria, dato::tv_camara_4bac20);
    const std::uint32_t metodo = g.read32(g.read32(self + camara_2::tabla_virtual_gestor) + 12u);
    g.cycles(10);
    co_await g.invoke(metodo, 0x0015DF2Cu, self + camara_2::gestor_tareas_dibujo);
    const std::uint32_t obj = g.read32(self + camara_2::partes_sprite_vista);
    g.cycles(3);
    if (obj != 0) {
        g.cycles(3);
        co_await g.invoke(fn::destroy_00327EE0, 0x0015DF44u, obj + 128u, -1);
        g.cycles(3);
        co_await g.invoke(fn::destroy_00327EE0, 0x0015DF50u, obj + 80u, -1);
        g.cycles(3);
        co_await g.invoke(fn::destroy_0031E2A0, 0x0015DF5Cu, obj, -1);
        g.cycles(2);
        co_await g.invoke(fn::operator_delete_00100400, 0x0015DF64u, obj);
    }
    g.cycles(4);
    g.write32(self + camara_2::partes_sprite_vista, 0u);
    co_await g.invoke(fn::camera_rig_destroy_00159710, 0x0015DF74u, self + camara_2::controlador, -1);
    g.cycles(5);
    co_await g.invoke(fn::destruct_00148A00, 0x0015DF88u, self + camara_2::gestor_tareas_dibujo, -1);
    g.cycles(3);
    co_await g.invoke(fn::destruct_00317CE0, 0x0015DF94u, saved, 0u);
    g.cycles(4);
    if (borra) {
        g.cycles(2);
        co_await g.invoke(fn::operator_delete_00100400, 0x0015DFACu, saved);
    }
    g.cycles(8);
    co_return saved;
}

// camera_view_construct_with_rig_0015E020: arma la camara: camera_construct_with_views_and_list_00317D80(a0, [gp - 28672], a1), task_manager_construct_with_draw_env_00148B00, camera_rig_construct_00159760,
// layer_owner_construct_with_three_lists_0031A290(a0 + 928, a2, a3, t0, los tres de 16 bits), las partes de +1168 y +1200 y las tablas; camera_view_create_frame_sprite_0015E640 con un
// rectangulo en el marco (0, 0, get_screen_width_512_float_003526F0, video_mode_screen_height_003526C0) y pointer_array_insert_at_index_00321C40 con cada parte. Devuelve a0.
Task camera_view_construct_with_rig_0015E020(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t saved = g.arg(0), segundo = g.arg(1);
    const std::uint32_t self = u32(saved), marco = c.r[sp].w[0];
    const std::uint32_t tercero = u16(g.arg(2)), cuarto = u16(g.arg(3)),
                        quinto = u16(g.arg(4));
    const std::uint32_t en_gp = g.read32(c.r[gp].w[0] - gp_::puntero_contexto_grafico);
    g.cycles(13);
    co_await g.invoke(fn::camera_construct_with_views_and_list_00317D80, 0x0015E054u, saved, en_gp, segundo);
    g.cycles(3);
    co_await g.invoke(fn::task_manager_construct_with_draw_env_00148B00, 0x0015E060u, self + 672u, 1u);
    g.write32(self + 176u, dato::tv_camara);
    g.cycles(8);
    g.write32(self + 196u, dato::tv_camara_4bac20);
    co_await g.invoke(fn::camera_rig_construct_00159760, 0x0015E080u, self + camara::controlador);
    g.write32(self + 912u, 0u);
    g.write32(self + camara::controlador, self);
    g.write32(self + camara::medio_fov, 0x3EB2B8C3u);
    g.cycles(11);
    co_await g.invoke(fn::layer_owner_construct_with_three_lists_0031A290, 0x0015E0ACu, self + 928u, tercero, cuarto, quinto);
    g.cycles(6);
    g.write32(self + 1168u, self + 1172u);
    co_await g.invoke(fn::pointer_array_construct_with_capacity_00321E50, 0x0015E0C4u, self + 1172u, 16u, 0u);
    g.cycles(2);
    co_await g.invoke(fn::set_table_then_calls_0031C550, 0x0015E0CCu, self + 1200u);
    g.write32(self + 1408u, self + 1168u);
    g.write32(self + 1072u, dato::tv_camara_vista);
    g.cycles(7);
    co_await g.invoke(fn::set_pointer_236_update_flag_0031A180, 0x0015E0E8u, self + 928u, self + 1200u);
    g.write32(self + 176u, dato::tv_camara_2);
    g.write32(self + 196u, dato::tv_camara_2_en_196);
    g.cycles(10);
    g.write32(self + 1072u, dato::tv_camara_2_en_1072);
    co_await g.invoke(fn::video_mode_screen_height_003526C0, 0x0015E110u);
    const std::uint32_t primero = fp::cvt_w_s(c.f[0]);
    g.cycles(4);
    co_await g.invoke(fn::get_screen_width_512_float_003526F0, 0x0015E120u);
    g.write32(marco + 92u, primero);
    g.write32(marco + 80u, 0u);
    g.write32(marco + 84u, 0u);
    g.cycles(9);
    g.write32(marco + 88u, fp::cvt_w_s(c.f[0]));
    co_await g.invoke(fn::camera_view_create_frame_sprite_0015E640, 0x0015E144u, saved, marco + 80u);
    const std::uint32_t en_236 = g.read32(self + 236u);
    g.cycles(4);
    g.write8(en_236 + 324u, 0u);
    std::uint32_t base = 0;
    if (saved != 0) {
        base = self + 192u;
        g.cycles(1);
    }
    std::uint32_t lista = g.read32(base + 8u);
    const std::uint32_t obj = g.read32(self + 912u);
    std::uint32_t en_16 = g.read32(lista + 16u);
    g.cycles(5);
    co_await g.invoke(fn::pointer_array_insert_at_index_00321C40, 0x0015E16Cu, lista, obj + 128u, en_16);
    lista = g.read32(base + 8u);
    en_16 = g.read32(lista + 16u);
    g.cycles(4);
    co_await g.invoke(fn::pointer_array_insert_at_index_00321C40, 0x0015E17Cu, lista, obj, en_16);
    lista = g.read32(base + 8u);
    en_16 = g.read32(lista + 16u);
    g.cycles(4);
    co_await g.invoke(fn::pointer_array_insert_at_index_00321C40, 0x0015E18Cu, lista, obj + 80u, en_16);
    g.write8(self + 228u, 0u);
    g.write32(self + camara::medio_fov, 0x3EB2B8C3u);
    const std::uint32_t metodo = g.read32(g.read32(self + 176u) + 52u);
    g.cycles(8);
    co_await g.invoke(metodo, 0x0015E1ACu, saved);
    lista = g.read32(self + 560u);
    en_16 = g.read32(lista + 16u);
    g.cycles(4);
    co_await g.invoke(fn::pointer_array_insert_at_index_00321C40, 0x0015E1BCu, lista, self + 928u, en_16);
    g.cycles(8);
    co_return saved;
}

// camera_view_create_frame_sprite_0015E640: metodo +16 de la tabla de +196, camera_view_set_display_rectangle_0015E4C0(a0, a1, 1) y, con la memoria que da operator_new_00100590(176), arma en
// +912 el objeto con sprite_quad_build_packet_template_512_0031E310 (color 80 80 80 80) y object_init_constants_00327F40 (en +80 y +128). Despues camera_overlay_init_color_and_rect_0015E900([+912], a0 + 240),
// task_list_reset_nodes_and_pixel_test_00148980(a0 + 672), pointer_array_insert_at_index_00321C40 con esa parte y con las tres de +912, el byte +324 de [+236] = 0 y +228 = 1.
Task camera_view_create_frame_sprite_0015E640(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t saved = g.arg(0), segundo = g.arg(1);
    const std::uint32_t self = u32(saved), marco = c.r[sp].w[0];
    const std::uint32_t metodo = g.read32(g.read32(self + 196u) + 16u);
    g.cycles(11);
    co_await g.invoke(metodo, 0x0015E66Cu, self + 192u);
    g.cycles(4);
    co_await g.invoke(fn::camera_view_set_display_rectangle_0015E4C0, 0x0015E67Cu, saved, segundo, 1u);
    const std::uint32_t en_236 = g.read32(self + 236u);
    g.cycles(4);
    g.write8(en_236 + 324u, 0u);
    const std::uint64_t memoria = co_await g.invoke(fn::operator_new_00100590, 0x0015E68Cu, 176u);
    const std::uint32_t nuevo = u32(memoria);
    g.cycles(2);
    if (memoria != 0) {
        for (std::uint32_t i = 0; i < 4; ++i) g.write8(marco + 92u + i, 128u);
        for (std::uint32_t i = 0; i < 4; ++i) g.write32(marco + 64u + i * 4u, 0u);
        g.cycles(14);
        co_await g.invoke(fn::sprite_quad_build_packet_template_512_0031E310, 0x0015E74Cu, memoria, marco + 64u, marco + 92u, 0u);
        g.cycles(2);
        co_await g.invoke(fn::object_init_constants_00327F40, 0x0015E754u, nuevo + 80u);
        g.cycles(2);
        co_await g.invoke(fn::object_init_constants_00327F40, 0x0015E75Cu, nuevo + 128u);
        g.cycles(2);
        g.write32(self + 912u, nuevo);
        co_await g.loop(0x0015E698u);
    } else {
        g.write32(self + 912u, 0u);
        g.cycles(1);
    }
    const std::uint32_t creado = g.read32(self + 912u);
    g.cycles(3);
    co_await g.invoke(fn::camera_overlay_init_color_and_rect_0015E900, 0x0015E6A4u, creado, self + 240u);
    g.cycles(2);
    co_await g.invoke(fn::task_list_reset_nodes_and_pixel_test_00148980, 0x0015E6ACu, self + 672u);
    const std::uint32_t parte = g.read32(self + 672u);
    g.cycles(4);
    std::uint32_t lista = g.read32(self + 200u);
    std::uint32_t en_16 = g.read32(lista + 16u);
    g.cycles(3);
    co_await g.invoke(fn::pointer_array_insert_at_index_00321C40, 0x0015E6C8u, lista, parte, en_16);
    std::uint32_t base = 0;
    g.cycles(2);
    if (saved != 0) {
        base = self + 192u;
        g.cycles(1);
    }
    lista = g.read32(base + 8u);
    const std::uint32_t obj = g.read32(self + 912u);
    en_16 = g.read32(lista + 16u);
    g.cycles(5);
    co_await g.invoke(fn::pointer_array_insert_at_index_00321C40, 0x0015E6E8u, lista, obj + 128u, en_16);
    lista = g.read32(base + 8u);
    en_16 = g.read32(lista + 16u);
    g.cycles(4);
    co_await g.invoke(fn::pointer_array_insert_at_index_00321C40, 0x0015E6F8u, lista, obj, en_16);
    lista = g.read32(base + 8u);
    en_16 = g.read32(lista + 16u);
    g.cycles(4);
    co_await g.invoke(fn::pointer_array_insert_at_index_00321C40, 0x0015E708u, lista, obj + 80u, en_16);
    li(c, v1, 1u);
    g.cycles(9);
    g.write8(self + 228u, 1u);
    co_return c.r[v0].d[0];
}

// camera_overlay_init_color_and_rect_0015E900: sprite_set_color_and_q_0031E220(a0, color 00 00 00 80), copia 16 bytes de a1 a +64, object_set_words_44_and_60_0031E1C0(a0, 0) y, con las partes de +80
// y +128, set_gs_alpha_test_fields_00327E60, set_gs_destination_alpha_test_00327E20 y set_gs_depth_test_method_00327DF0.
Task camera_overlay_init_color_and_rect_0015E900(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t saved = g.arg(0);
    const std::uint32_t self = u32(saved), origen = u32(g.arg(1));
    const std::uint32_t color = c.r[sp].w[0] + 60u;
    g.write8(color + 3u, 128u);
    g.write8(color, 0u);
    g.write8(color + 1u, 0u);
    g.cycles(13);
    g.write8(color + 2u, 0u);
    co_await g.invoke(fn::sprite_set_color_and_q_0031E220, 0x0015E934u, saved, color);
    const std::uint64_t bajos = ld64(origen), altos = ld64(origen + 8u);
    st64(self + 64u, bajos);
    g.cycles(7);
    st64(self + 72u, altos);
    co_await g.invoke(fn::object_set_words_44_and_60_0031E1C0, 0x0015E950u, saved, 0u);
    g.cycles(6);
    co_await g.invoke(fn::set_gs_alpha_test_fields_00327E60, 0x0015E968u, self + 80u, 1u, 0u, 128u, 2u);
    g.cycles(4);
    co_await g.invoke(fn::set_gs_destination_alpha_test_00327E20, 0x0015E978u, self + 80u, 0u, 0u);
    g.cycles(4);
    co_await g.invoke(fn::set_gs_depth_test_method_00327DF0, 0x0015E988u, self + 80u, 1u, 1u);
    g.cycles(6);
    co_await g.invoke(fn::set_gs_alpha_test_fields_00327E60, 0x0015E9A0u, self + 128u, 1u, 7u, 0u, 0u);
    g.cycles(4);
    co_await g.invoke(fn::set_gs_destination_alpha_test_00327E20, 0x0015E9B0u, self + 128u, 0u, 0u);
    g.cycles(4);
    co_await g.invoke(fn::set_gs_depth_test_method_00327DF0, 0x0015E9C0u, self + 128u, 1u, 2u);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// destruct_00274DE0: si a0 no es 0, pone sus tablas en +176 y +196, llama al metodo +60 de la de +176, libera las partes de +1168,
// +1120, +1040, +1024 y +928, pone las tablas 0x004BAC10 y 0x004BAC20 en +176 y +196, llama a camera_view_release_frame_sprite_0015E780, libera las partes de
// +784 y +672, llama a destruct_00317CE0(a0, 0) y, si a1 (16 bits con signo) es mayor que 0, a operator_delete_00100400. Devuelve a0.
Task destruct_00274DE0(Guest &g) {
    const std::uint64_t saved = g.arg(0);
    const std::uint32_t self = u32(saved);
    const bool borra = i16(g.arg(1)) > 0;
    g.cycles(7);
    if (saved != 0) {
        g.write32(self + camara_compuesta::tabla_virtual, dato::tv_camara_compuesta);
        g.write32(self + camara_compuesta::tabla_virtual_secundaria, dato::tv_vista_camara);
        const std::uint32_t metodo = g.read32(g.read32(self + camara_compuesta::tabla_virtual) + 60u);
        g.cycles(10);
        co_await g.invoke(metodo, 0x00274E24u);
        g.cycles(6);
        co_await g.invoke(fn::destroy_00327EE0, 0x00274E3Cu, self + 1168u, -1);
        g.cycles(3);
        co_await g.invoke(fn::destroy_00327EE0, 0x00274E48u, self + 1120u, -1);
        g.cycles(3);
        co_await g.invoke(fn::destroy_0031E2A0, 0x00274E54u, self + camara_compuesta::grupo_sprites, -1);
        g.cycles(3);
        co_await g.invoke(fn::destroy_00328500, 0x00274E60u, self + 1024u, -1);
        g.cycles(3);
        co_await g.invoke(fn::destroy_00327CF0, 0x00274E6Cu, self + camara_compuesta::paquete_grafico, -1);
        g.cycles(2);
        g.write32(self + camara_compuesta::tabla_virtual, dato::tv_camara);
        g.cycles(8);
        g.write32(self + camara_compuesta::tabla_virtual_secundaria, dato::tv_camara_4bac20);
        co_await g.invoke(fn::camera_view_release_frame_sprite_0015E780, 0x00274E94u, saved);
        g.cycles(3);
        co_await g.invoke(fn::camera_rig_destroy_00159710, 0x00274EA0u, self + camara_compuesta::controlador_camara, -1);
        g.cycles(5);
        co_await g.invoke(fn::destruct_00148A00, 0x00274EB4u, self + 672u, -1);
        g.cycles(3);
        co_await g.invoke(fn::destruct_00317CE0, 0x00274EC0u, saved, 0u);
        g.cycles(4);
        if (borra) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, 0x00274ED8u, saved);
        }
    }
    g.cycles(6);
    co_return saved;
}

// camera_view_init_with_second_overlay_002752C0: camera_view_create_frame_sprite_0015E640 con los registros como llegaron, sprite_set_color_and_q_0031E220(a0 + 1040, color 00 00 00 00), copia 16 bytes de
// a1 a +1104, object_set_words_44_and_60_0031E1C0(a0 + 1040, 0) y, con las partes de +1120 y +1168, set_gs_alpha_test_fields_00327E60, set_gs_destination_alpha_test_00327E20 y set_gs_depth_test_method_00327DF0; el
// metodo +12 de las tablas de +1048, +1128 y +1176, y +1036 = a2.
Task camera_view_init_with_second_overlay_002752C0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = u32(g.arg(0)), origen = u32(g.arg(1)),
                        tercero = u32(g.arg(2));
    const std::uint32_t color = c.r[sp].w[0] + 76u;
    g.cycles(9);
    co_await g.invoke(fn::camera_view_create_frame_sprite_0015E640, 0x002752E4u);
    for (std::uint32_t i = 0; i < 4; ++i) g.write8(color + i, 0u);
    g.cycles(7);
    co_await g.invoke(fn::sprite_set_color_and_q_0031E220, 0x00275300u, self + 1040u, color);
    const std::uint64_t bajos = ld64(origen), altos = ld64(origen + 8u);
    st64(self + 1104u, bajos);
    g.cycles(7);
    st64(self + 1112u, altos);
    co_await g.invoke(fn::object_set_words_44_and_60_0031E1C0, 0x0027531Cu, self + 1040u, 0u);
    g.cycles(6);
    co_await g.invoke(fn::set_gs_alpha_test_fields_00327E60, 0x00275334u, self + 1120u, 0u, 1u, 0u, 0u);
    g.cycles(4);
    co_await g.invoke(fn::set_gs_destination_alpha_test_00327E20, 0x00275344u, self + 1120u, 0u, 0u);
    g.cycles(4);
    co_await g.invoke(fn::set_gs_depth_test_method_00327DF0, 0x00275354u, self + 1120u, 1u, 1u);
    g.cycles(6);
    co_await g.invoke(fn::set_gs_alpha_test_fields_00327E60, 0x0027536Cu, self + 1168u, 1u, 7u, 0u, 0u);
    g.cycles(4);
    co_await g.invoke(fn::set_gs_destination_alpha_test_00327E20, 0x0027537Cu, self + 1168u, 0u, 0u);
    g.cycles(4);
    co_await g.invoke(fn::set_gs_depth_test_method_00327DF0, 0x0027538Cu, self + 1168u, 1u, 2u);
    std::uint32_t metodo = g.read32(g.read32(self + 1048u) + 12u);
    g.cycles(4);
    co_await g.invoke(metodo, 0x0027539Cu, self + 1040u);
    metodo = g.read32(g.read32(self + 1128u) + 12u);
    g.cycles(4);
    co_await g.invoke(metodo, 0x002753ACu, self + 1120u);
    metodo = g.read32(g.read32(self + 1176u) + 12u);
    g.cycles(4);
    co_await g.invoke(metodo, 0x002753BCu, self + 1168u);
    g.write32(self + 1036u, tercero);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// fight_camera_mode_03_single_00287D60: sin luchador, pone el modo 0 y reinicia la camara. Con luchador, llama al metodo +60 de
// la tabla de +12 del luchador, pide dos puntos con fight_camera_compute_single_eye_target_00288000 (en el marco, +208 y +192) y acerca ojo al primero y
// objetivo al segundo con las razones 0.05 y 0.2 (0.04 y 0.18 si el campo +16818 de lo que da return_self_if_field_84_zero_002B0C30 es 257 o 258) por
// +88 y por dt; termina con push_apart_00146250(ojo, los 16 bytes de +272 del marco, 19.0, 19.0).
// MOD-HOOK: suavizado de la camara de un solo luchador: razon por paso 0.05 (ojo) y 0.2 (objetivo); 0.04 y 0.18 en las acciones 257 y 258.
// MOD-HOOK: mas alto = la camara sigue mas rapido. El 19.0 es el argumento de push_apart entre ojo y otro punto.
Task fight_camera_mode_03_single_00287D60(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t saved = g.arg(0);
    const std::uint32_t self = u32(saved), marco = c.r[sp].w[0];
    std::uint32_t luchador = g.read32(self + camara_pelea::luchador);
    g.cycles(8);
    if (luchador == 0) {
        clean::enter_camera_mode(g, self, modo_camara::quieta);
        const clean::Veil veil = clean::Veil::of_combat(g);
        g.cycles(17);
        co_await g.invoke(veil.hide_method, 0x00287EF4u, veil.object, 1u);
        clean::restart_camera_mode(g, self);
        g.cycles(7);
        g.write32(self + camara_pelea::luchador, 0u);
        g.cycles(6);
        co_return c.r[v0].d[0];
    }
    const std::uint32_t metodo = g.read32(g.read32(luchador + 12u) + 60u);
    g.cycles(4);
    co_await g.invoke(metodo, 0x00287D90u, marco + 224u, luchador);
    g.write32(marco + 220u, f32(1.0f));
    g.write32(marco + 204u, f32(1.0f));
    for (std::uint32_t i = 0; i < 3; ++i) g.write32(marco + 208u + i * 4u, 0u);
    for (std::uint32_t i = 0; i < 3; ++i) g.write32(marco + 192u + i * 4u, 0u);
    g.cycles(13);
    co_await g.invoke(fn::fight_camera_compute_single_eye_target_00288000, 0x00287DC4u, saved, marco + 208u, marco + 192u);
    std::uint32_t razon_ojo = 0x3D4CCCCDu, razon_objetivo = 0x3E4CCCCDu;
    luchador = g.read32(self + camara_pelea::luchador);
    g.cycles(8);
    const std::uint64_t hallado = co_await g.invoke(fn::return_self_if_field_84_zero_002B0C30, 0x00287DE4u, luchador);
    g.cycles(2);
    bool especial = false;
    if (hallado != 0) {
        const std::uint32_t estado = g.read16(u32(hallado) + 16818u);
        g.cycles(4);
        especial = estado == 258;
        if (!especial) {
            g.cycles(3);
            especial = estado == 257;
            if (!especial) g.cycles(2);
        }
        if (especial) {
            razon_ojo = 0x3D23D70Au;
            razon_objetivo = 0x3E3851ECu;
            g.cycles(6);
        }
    }
    std::uint32_t en_88 = g.read32(self + 88u);
    if (hallado == 0 || especial) g.cycles(1);
    std::uint32_t dt = g.read32(self + camara_pelea::dt);
    std::uint32_t razon = fp::ee::mul(c.fcr31, razon_ojo, en_88);
    razon = fp::ee::mul(c.fcr31, dt, razon);
    fpu_compare(c, fp::key(razon) <= fp::key(0u));
    g.cycles(7);
    bool mezcla = false;
    if ((c.fcr31 & kFpuCondition) == 0) {
        fpu_compare(c, fp::key(razon) < fp::key(0x3F800000u));
        g.cycles(6);
        mezcla = (c.fcr31 & kFpuCondition) != 0;
        if (mezcla) {
            g.cycles(4);
            co_await g.invoke(fn::subtract_vec3_set_w_one_00285FA0, 0x00287E70u, marco + 160u, marco + 208u, self + camara_pelea::ojo);
            c.f[12] = razon;
            g.cycles(4);
            co_await g.invoke(fn::vec4_scale_00323B10, 0x00287E80u, marco + 128u, marco + 160u);
            g.cycles(3);
            co_await g.invoke(fn::vec4_copy_001FD0B0, 0x00287E8Cu, marco + 144u, marco + 128u);
            g.cycles(4);
            co_await g.invoke(fn::add_vec3_set_w_one_00285F60, 0x00287E9Cu, marco + 112u, self + camara_pelea::ojo, marco + 144u);
            g.cycles(3);
            co_await g.invoke(fn::vec4_assign_001474E0, 0x00287EA8u, self + camara_pelea::ojo, marco + 112u);
            g.cycles(2);
        } else {
            g.cycles(3);
            co_await g.invoke(fn::vec4_assign_001474E0, 0x00287F1Cu, self + camara_pelea::ojo, marco + 208u);
        }
    }
    en_88 = g.read32(self + 88u);
    if (!mezcla) g.cycles(1);
    dt = g.read32(self + camara_pelea::dt);
    razon = fp::ee::mul(c.fcr31, razon_objetivo, en_88);
    razon = fp::ee::mul(c.fcr31, dt, razon);
    fpu_compare(c, fp::key(razon) <= fp::key(0u));
    g.cycles(7);
    mezcla = false;
    if ((c.fcr31 & kFpuCondition) == 0) {
        fpu_compare(c, fp::key(razon) < fp::key(0x3F800000u));
        g.cycles(6);
        mezcla = (c.fcr31 & kFpuCondition) != 0;
        if (mezcla) {
            g.cycles(4);
            co_await g.invoke(fn::subtract_vec3_set_w_one_00285FA0, 0x00287F64u, marco + 96u, marco + 192u, self + camara_pelea::objetivo);
            c.f[12] = razon;
            g.cycles(4);
            co_await g.invoke(fn::vec4_scale_00323B10, 0x00287F74u, marco + 64u, marco + 96u);
            g.cycles(3);
            co_await g.invoke(fn::vec4_copy_001FD0B0, 0x00287F80u, marco + 80u, marco + 64u);
            g.cycles(4);
            co_await g.invoke(fn::add_vec3_set_w_one_00285F60, 0x00287F90u, marco + 48u, self + camara_pelea::objetivo, marco + 80u);
            g.cycles(3);
            co_await g.invoke(fn::vec4_assign_001474E0, 0x00287F9Cu, self + camara_pelea::objetivo, marco + 48u);
            g.cycles(2);
        } else {
            g.cycles(3);
            co_await g.invoke(fn::vec4_assign_001474E0, 0x00287FB0u, self + camara_pelea::objetivo, marco + 192u);
        }
    }
    if (!mezcla) g.cycles(1);
    c.f[12] = f32(19.0f);
    c.f[13] = f32(19.0f);
    g.cycles(12);
    // El original arma ahi (0, 0, 0, 1) y lo pisa enseguida con +272 de la pila, que esta funcion no escribe: vale lo que haya quedado.
    g.copy128(marco + 272u, marco + 176u, v0);
    co_await g.invoke(fn::push_apart_00146250, 0x00287FE4u, self + camara_pelea::ojo, marco + 176u);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// lote l149.

// camera_rig_destroy_00159710(a0 = controlador_camara, a1 = i16): destructor: vuelve a su tabla y, si a1 es mayor que 0, libera la memoria. Devuelve a0.
Task camera_rig_destroy_00159710(Guest &g) {
    constexpr std::uint32_t kRigTable = 0x004BA880u;
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const bool frees = i16(g.arg(1)) > 0;
    g.cycles(6);
    if (self != 0u) {
        g.write32(self + controlador_camara::tabla_virtual, kRigTable);
        clean::leave_in_v1(c, kRigTable);
        g.cycles(6);
        if (frees) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, 0x00159748u, self);
        }
    }
    g.cycles(5);
    co_return self;
}

// camera_view_detach_and_deactivate_0015E800(a0 = camara): la saca de las listas donde se dibuja y la apaga.
Task camera_view_detach_and_deactivate_0015E800(Guest &g) {
    constexpr std::uint32_t kNode = 200u, kSecondNode = 560u;  // sus lugares en las listas
    constexpr std::uint32_t kIsOn = 228u;                      // u8
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    g.cycles(6);
    co_await g.invoke(fn::pointer_array_reallocate_if_capacity_low_00321A30, 0x0015E818u, g.read32(self + kNode));
    g.write8(self + kIsOn, 0u);
    g.cycles(3);
    co_await g.invoke(fn::pointer_array_reallocate_if_capacity_low_00321A30, 0x0015E824u, g.read32(self + kSecondNode));
    g.cycles(self != 0u ? 6 : 5);
    const std::uint64_t area = self != 0u ? word(u32(self) + camara::area_pantalla) : 0u;
    co_await g.invoke(fn::clear_if_owned_00316EE0, 0x0015E83Cu, g.read32(c.r[gp].w[0] - gp_::puntero_contexto_grafico), area);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

}  // namespace
