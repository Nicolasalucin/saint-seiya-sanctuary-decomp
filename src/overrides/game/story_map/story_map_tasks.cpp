// story_map: funciones limpias que llaman a otras del juego (corrutinas con Guest, como las de
// core_engine_tasks.cpp). Lo incluye overrides.cpp; el despacho (start con el marco del original), is_clean y los
// retornos en kCleanReturns estan alla. Registros: v0, v1 y f0 quedan como en el original. Los argumentos que el
// original pone antes de llamar se ponen igual; los que no toca quedan como los dejo la llamada anterior (o quien
// llamo). Los destinos sin nombre van por su direccion.
// l59-l78b (2026-12-15, pc2).

namespace {

// FUN_002234E0: guarda a2 en *a0 y llama a file_loader_load_entry_by_type_00223160 con los registros como llegaron.
Task store_then_forward_002234E0(Guest &g) {
    Cpu &c = *g.c;
    g.cycles(4);
    g.write32(u32(g.arg(0)), u32(g.arg(2)));
    co_await g.invoke(fn::file_loader_load_entry_by_type_00223160, 0x002234F0u);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_00376D90: llama a control_release_fighter_forward_002B1960 con los registros como llegaron; devuelve lo que devuelve esa llamada.
Task scene_forward_call_unchanged_args_00376D90(Guest &g) {
    Cpu &c = *g.c;
    g.cycles(4);
    co_await g.invoke(fn::control_release_fighter_forward_002B1960, 0x00376DA0u);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_003B6A90: llama a entry_method_24_then_3ada60_003ADB20 con a0 = el miembro +84.
Task forward_member84_3b6a90(Guest &g) {
    Cpu &c = *g.c;
    g.cycles(4);
    co_await g.invoke(fn::entry_method_24_then_3ada60_003ADB20, 0x003B6AA0u, g.read32(u32(g.arg(0)) + 84u));
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_003B6AB0: llama a resource_set_check_any_entry_busy_003ADBA0 con a0 = el miembro +84.
Task forward_member84_3b6ab0(Guest &g) {
    Cpu &c = *g.c;
    g.cycles(4);
    co_await g.invoke(fn::resource_set_check_any_entry_busy_003ADBA0, 0x003B6AC0u, g.read32(u32(g.arg(0)) + 84u));
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_0038EA20: llama a menu_panel_has_busy_child_003AFAE0 con a0 = el miembro +48 mas 464 (v0 queda con el miembro).
Task forward_member48_plus464_38ea20(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t member = g.read32(u32(g.arg(0)) + 48u);
    li(c, v0, member);
    g.cycles(5);
    co_await g.invoke(fn::menu_panel_has_busy_child_003AFAE0, 0x0038EA34u, member + 464u);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_003A4830: si la media palabra +248 es cero llama a story_effect_update_staggered_drifting_random_models_003A4DA0, si no a story_effect_repeat_models_at_random_positions_003A4870 (a0 como llego).
Task step_by_flag248_3a4830(Guest &g) {
    Cpu &c = *g.c;
    c.r[v0].d[0] = g.read16(u32(g.arg(0)) + 248u);
    g.cycles(5);
    if (c.r[v0].d[0] == 0ull) {
        g.cycles(2);
        co_await g.invoke(fn::story_effect_update_staggered_drifting_random_models_003A4DA0, 0x003A484Cu);
        g.cycles(2);
    } else {
        g.cycles(2);
        co_await g.invoke(fn::story_effect_repeat_models_at_random_positions_003A4870, 0x003A485Cu);
        g.cycles(1);
    }
    g.cycles(2);
    co_return c.r[v0].d[0];
}

// FUN_0038F470: destroy_new_array_00101F90 sobre los arreglos +48 (destructor 0x003AFE90) y +52 (destructor
// 0x0014D560), poniendo cada miembro en cero despues.
Task destroy_arrays48_52_38f470(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = u32(g.arg(0));
    g.cycles(8);
    co_await g.invoke(fn::destroy_new_array_00101F90, 0x0038F490u, g.read32(object + 48u), 0x003AFE90u);
    g.write32(object + 48u, 0u);
    g.cycles(5);
    co_await g.invoke(fn::destroy_new_array_00101F90, 0x0038F4A4u, g.read32(object + 52u), 0x0014D560u);
    g.write32(object + 52u, 0u);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_0038F4C0: llama a construct_object_clear_fields_set_table_0013EF40 (a0 como llego); despues pone la tabla 0x004CFD70 en +16, ceros en
// +32, +36, +40, +48 y +52 y 1.0f en +44. Devuelve a0.
Task construct_unit_scale_38f4c0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t object = u32(self);
    g.cycles(5);
    co_await g.invoke(fn::construct_object_clear_fields_set_table_0013EF40, 0x0038F4D4u);
    g.write32(object + sprites_escala_unitaria_2::tabla_virtual, dato::tv_sprites_escala_unitaria);
    g.write32(object + sprites_escala_unitaria_2::posicion_x, 0u);
    g.write32(object + sprites_escala_unitaria_2::posicion_y, 0u);
    g.write32(object + sprites_escala_unitaria_2::posicion_z, 0u);
    g.write32(object + sprites_escala_unitaria_2::posicion_w, f32(1.0f));
    g.write32(object + sprites_escala_unitaria_2::arreglo_sprites, 0u);
    g.write32(object + 52u, 0u);
    li(c, v1, f32(1.0f));
    c.r[v0].d[0] = self;
    g.cycles(15);
    co_return c.r[v0].d[0];
}

// FUN_0038B5C0: task_construct_00136ED0(a0, 1536), tablas 0x004CFC00 (+56), 0x004CFC08 (+20) y 0x004CFC14 (+36),
// borra +60 y llama a color_animation_reset_00223550 con a0 + 80. Devuelve a0.
Task task_construct_color_38b5c0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t object = u32(self);
    li(c, a1, 1536u);
    g.cycles(6);
    co_await g.invoke(fn::task_construct_00136ED0, 0x0038B5D8u);
    g.write32(object + menu_anillo_historia::tabla_virtual_56, 0x004CFC00u);
    g.write32(object + menu_anillo_historia::tabla_virtual_20, 0x004CFC08u);
    g.write32(object + menu_anillo_historia::tabla_virtual_36, dato::tv_menu_anillo_historia);
    g.write32(object + menu_anillo_historia::elementos, 0u);
    li(c, v1, 0x004CFC08u);
    li(c, v0, dato::tv_menu_anillo_historia);
    g.cycles(12);
    co_await g.invoke(fn::color_animation_reset_00223550, 0x0038B608u, object + menu_anillo_historia::animacion_color);
    c.r[v0].d[0] = self;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_0038FA90: task_construct_00136ED0(a0, 1536), tablas 0x004CFDA0 (+56), 0x004CFDA8 (+20) y 0x004CFDB4 (+36);
// borra +60, +64 y +68. Devuelve a0.
Task task_construct_vtables_38fa90(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t object = u32(self);
    li(c, a1, 1536u);
    g.cycles(6);
    co_await g.invoke(fn::task_construct_00136ED0, 0x0038FAA8u);
    g.write32(object + ventana_mensaje_historia::tabla_virtual, 0x004CFDA0u);
    g.write32(object + ventana_mensaje_historia::tabla_virtual_2, 0x004CFDA8u);
    g.write32(object + ventana_mensaje_historia::tabla_virtual_3, dato::tv_ventana_mensaje_historia);
    g.write32(object + ventana_mensaje_historia::ventana, 0u);
    g.write32(object + ventana_mensaje_historia::ventana_texto, 0u);
    g.write32(object + 68u, 0u);
    li(c, v1, dato::tv_ventana_mensaje_historia);
    c.r[v0].d[0] = self;
    g.cycles(17);
    co_return c.r[v0].d[0];
}

// Constructores de story_map: task_construct_00136ED0(a0, 1536) y despues las tres tablas t56 (+56), t56 + 8 (+20)
// y t56 + 20 (+36). zero_mask marca las palabras que borra (bit n = desplazamiento 4n); byte80 borra el byte +80.
// v1 queda con la tabla de +36 y v0 con a0, que es lo que devuelven.
Task task_construct_tables(Guest &g, std::uint32_t back, std::uint32_t t56, std::uint64_t zero_mask, bool byte80) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t object = u32(self);
    li(c, a1, 1536u);
    g.cycles(6);
    co_await g.invoke(fn::task_construct_00136ED0, back);
    g.write32(object + 56u, t56);
    g.write32(object + 20u, t56 + 8u);
    g.write32(object + 36u, t56 + 20u);
    std::uint32_t stores = 0u;
    for (std::uint32_t n = 0u; n < 64u; ++n) {
        if (zero_mask & (1ull << n)) {
            g.write32(object + 4u * n, 0u);
            ++stores;
        }
    }
    if (byte80) {
        g.write8(object + 80u, 0u);
        ++stores;
    }
    li(c, v1, t56 + 20u);
    c.r[v0].d[0] = self;
    g.cycles(14u + stores);
    co_return c.r[v0].d[0];
}

// Igual que task_construct_tables pero antes de terminar llama a target con a0 = a0 + arg_off (las palabras de
// pre_mask se borran antes de esa llamada y las de post_mask despues). v1 queda con t56 + 8 y v0 con t56 + 20 al
// llamar.
Task task_construct_tables_call(Guest &g, std::uint32_t back, std::uint32_t t56, std::uint64_t pre_mask,
                                std::uint32_t target, std::uint32_t back_call, std::uint32_t arg_off,
                                std::uint64_t post_mask) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t object = u32(self);
    li(c, a1, 1536u);
    g.cycles(6);
    co_await g.invoke(fn::task_construct_00136ED0, back);
    g.write32(object + 56u, t56);
    g.write32(object + 20u, t56 + 8u);
    g.write32(object + 36u, t56 + 20u);
    std::uint32_t pre = 3u;
    for (std::uint32_t n = 0u; n < 64u; ++n) {
        if (pre_mask & (1ull << n)) {
            g.write32(object + 4u * n, 0u);
            ++pre;
        }
    }
    li(c, v1, t56 + 8u);
    li(c, v0, t56 + 20u);
    g.cycles(8u + pre);
    co_await g.invoke(target, back_call, object + arg_off);
    std::uint32_t post = 0u;
    for (std::uint32_t n = 0u; n < 64u; ++n) {
        if (post_mask & (1ull << n)) {
            g.write32(object + 4u * n, 0u);
            ++post;
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(5u + post);
    co_return c.r[v0].d[0];
}

constexpr std::uint64_t zero_words(std::uint32_t a, std::uint32_t b = 0u, std::uint32_t c2 = 0u, std::uint32_t d = 0u,
                                   std::uint32_t e = 0u, std::uint32_t f = 0u, std::uint32_t h = 0u) {
    std::uint64_t m = 0u;
    for (std::uint32_t off : {a, b, c2, d, e, f, h}) {
        if (off != 0u) m |= 1ull << (off / 4u);
    }
    return m;
}

// FUN_0037A050: tablas 0x004CEFC0; borra +60, +64, +68 y +72.
Task task_construct_tables_37a050(Guest &g) {
    return task_construct_tables(g, 0x0037A068u, 0x004CEFC0u, zero_words(60, 64, 68, 72), false);
}
// FUN_003900A0: tablas 0x004CFDF0; borra +60, +64, +68, +72 y +80.
Task task_construct_tables_3900a0(Guest &g) {
    return task_construct_tables(g, 0x003900B8u, 0x004CFDF0u, zero_words(60, 64, 68, 72, 80), false);
}
// FUN_0039F170: tablas 0x004D01C0; borra +60, +64, +68, +72 y el byte +80.
Task task_construct_tables_39f170(Guest &g) {
    return task_construct_tables(g, 0x0039F188u, 0x004D01C0u, zero_words(60, 64, 68, 72), true);
}
// FUN_003A8720: tablas 0x004D0710; borra +64, +68, +72, +76 y +80.
Task task_construct_tables_3a8720(Guest &g) {
    return task_construct_tables(g, 0x003A8738u, 0x004D0710u, zero_words(64, 68, 72, 76, 80), false);
}
// FUN_003AD120: tablas 0x004D0830; borra +64, +68, +80, +84, +108 y +112.
Task task_construct_tables_3ad120(Guest &g) {
    return task_construct_tables(g, 0x003AD138u, 0x004D0830u, zero_words(64, 68, 80, 84, 108, 112), false);
}
// FUN_003B8CA0: tablas 0x004D0CD0; borra +60 a +80.
Task task_construct_tables_3b8ca0(Guest &g) {
    return task_construct_tables(g, 0x003B8CB8u, 0x004D0CD0u, zero_words(60, 64, 68, 72, 76, 80), false);
}
// FUN_003B9E50: tablas 0x004D0D20; borra +60 a +80 y +88.
Task task_construct_tables_3b9e50(Guest &g) {
    return task_construct_tables(g, 0x003B9E68u, 0x004D0D20u, zero_words(60, 64, 68, 72, 76, 80, 88), false);
}

// FUN_0038A150: tablas 0x004CFA50; borra +60 y +64, file_request_construct_00154D40 sobre a0 + 76 y borra +96.
Task task_construct_request_38a150(Guest &g) {
    return task_construct_tables_call(g, 0x0038A168u, 0x004CFA50u, zero_words(60, 64), 0x00154D40u, 0x0038A19Cu,
                                      76u, zero_words(96));
}
// FUN_0038B960: tablas 0x004CFC50; file_request_construct_00154D40 sobre a0 + 60 y borra +80, +84 y +88.
Task task_construct_request_38b960(Guest &g) {
    return task_construct_tables_call(g, 0x0038B978u, 0x004CFC50u, 0u, 0x00154D40u, 0x0038B9A4u, 60u,
                                      zero_words(80, 84, 88));
}
// FUN_0038A6F0: tablas 0x004CFAA0; borra +60 a +72 y file_request_construct_00154D40 sobre a0 + 76.
Task task_construct_request_38a6f0(Guest &g) {
    return task_construct_tables_call(g, 0x0038A708u, 0x004CFAA0u, zero_words(60, 64, 68, 72), 0x00154D40u,
                                      0x0038A744u, 76u, 0u);
}
// FUN_003AABE0: tablas 0x004D07B0; color_animation_reset_00223550 sobre a0 + 64 y borra +144, +148 y +152.
Task task_construct_color_3aabe0(Guest &g) {
    return task_construct_tables_call(g, 0x003AABF8u, 0x004D07B0u, 0u, 0x00223550u, 0x003AAC24u, 64u,
                                      zero_words(144, 148, 152));
}
// FUN_003B3C00: tablas 0x004D0B20; color_animation_reset_00223550 sobre a0 + 64 y borra +144 a +156.
Task task_construct_color_3b3c00(Guest &g) {
    return task_construct_tables_call(g, 0x003B3C18u, 0x004D0B20u, 0u, 0x00223550u, 0x003B3C44u, 64u,
                                      zero_words(144, 148, 152, 156));
}

// FUN_0038EA40: llama a play_table_sound_00379A50(miembro +68 del global gp-28600, 2) y despues a new_block_then_call_3af750_003AF670 con a0 = el
// miembro +48 de a0 mas 464, a1 = 2, f12 = f13 = f14 = 1.0, f15 = 480.0 y f16 = 0.8.
Task set_color_member48_38ea40(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = u32(g.arg(0));
    const std::uint32_t global = g.read32(c.r[gp].w[0] - gp_::puntero_estado_mapa_historia);
    li(c, v0, global);
    g.cycles(8);
    co_await g.invoke(fn::play_table_sound_00379A50, 0x0038EA60u, g.read32(global + escena_historia::tarea_unidades), 2u);
    const std::uint32_t member = g.read32(object + 48u);
    li(c, v1, member);
    c.f[12] = f32(1.0f);
    c.f[13] = f32(1.0f);
    c.f[14] = f32(1.0f);
    c.f[15] = f32(480.0f);
    c.f[16] = f32(0.8f);
    li(c, v0, f32(0.8f));
    g.cycles(13);
    co_await g.invoke(fn::new_block_then_call_3af750_003AF670, 0x0038EA94u, member + 464u, 2u);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_00397E80: operator_new_array_00100480(8) en +60; guarda en sus dos palabras lo que devuelve child_table_272_byte_entry_address_00379B20
// (miembro +68 del global gp-28600) con a1 = 0 y a1 = 1; borra el byte +104 y las medias palabras +102 y +100.
Task alloc_pair_379b20_397e80(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = u32(g.arg(0));
    g.cycles(6);
    co_await g.invoke(fn::operator_new_array_00100480, 0x00397E98u, 8u);
    g.write32(object + 60u, c.r[v0].w[0]);
    std::uint32_t global = g.read32(c.r[gp].w[0] - gp_::puntero_estado_mapa_historia);
    li(c, v0, global);
    g.cycles(5);
    co_await g.invoke(fn::child_table_272_byte_entry_address_00379B20, 0x00397EACu, g.read32(global + 68u), 0u);
    li(c, v1, g.read32(object + 60u));
    g.write32(c.r[v1].w[0], c.r[v0].w[0]);
    global = g.read32(c.r[gp].w[0] - gp_::puntero_estado_mapa_historia);
    li(c, v0, global);
    g.cycles(6);
    co_await g.invoke(fn::child_table_272_byte_entry_address_00379B20, 0x00397EC4u, g.read32(global + 68u), 1u);
    li(c, v1, g.read32(object + 60u));
    g.write32(c.r[v1].w[0] + 4u, c.r[v0].w[0]);
    g.write8(object + 104u, 0u);
    g.write16(object + 102u, 0u);
    g.write16(object + 100u, 0u);
    g.cycles(9);
    co_return c.r[v0].d[0];
}

// FUN_0038B4B0: llama a construct_object_clear_fields_set_table_0013EF40 (a0 como llego); pone 0x004CFD70 en +16, ceros en +32, +36, +40, +48 y +52,
// 1.0f en +44, despues 0x004CFD40 en +16, 0x004B97A0 en +100 y borra +96. Devuelve a0.
Task construct_unit_scale_38b4b0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t object = u32(self);
    g.cycles(5);
    co_await g.invoke(fn::construct_object_clear_fields_set_table_0013EF40, 0x0038B4C4u);
    g.write32(object + sprites_escala_unitaria::tabla_virtual, dato::tv_sprites_escala_unitaria);
    g.write32(object + sprites_escala_unitaria::punto_proyectado, 0u);
    g.write32(object + sprites_escala_unitaria::punto_proyectado + 4u, 0u);
    g.write32(object + sprites_escala_unitaria::punto_proyectado + 8u, 0u);
    g.write32(object + sprites_escala_unitaria::punto_proyectado + 12u, f32(1.0f));
    g.write32(object + sprites_escala_unitaria::lista_sprites, 0u);
    g.write32(object + 52u, 0u);
    g.write32(object + sprites_escala_unitaria::tabla_virtual, dato::tv_sprites_escala_unitaria_4cfd40);
    g.write32(object + sprites_escala_unitaria::tabla_virtual_proyector, dato::tv_angulo);
    g.write32(object + sprites_escala_unitaria::proyector, 0u);
    li(c, a0, dato::tv_sprites_escala_unitaria_4cfd40);
    li(c, a1, f32(1.0f));
    li(c, v1, dato::tv_angulo);
    c.r[v0].d[0] = self;
    g.cycles(22);
    co_return c.r[v0].d[0];
}

// FUN_00399EE0: llama a construct_object_clear_fields_set_table_0013EF40 (a0 como llego); pone 0x004D0800 en +16, ceros en +20 a +36, +48 a +56 y +80
// a +88, y 1.0f en +60 y +92. Devuelve a0.
Task construct_unit_scale_399ee0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t object = u32(self);
    g.cycles(5);
    co_await g.invoke(fn::construct_object_clear_fields_set_table_0013EF40, 0x00399EF4u);
    g.write32(object + objeto_espera_partes::tabla_virtual, dato::tv_objeto_espera_partes);
    for (std::uint32_t off = 20u; off <= 36u; off += 4u) g.write32(object + off, 0u);
    for (std::uint32_t off = 48u; off <= 56u; off += 4u) g.write32(object + off, 0u);
    g.write32(object + 60u, f32(1.0f));
    for (std::uint32_t off = 80u; off <= 88u; off += 4u) g.write32(object + off, 0u);
    g.write32(object + 92u, f32(1.0f));
    li(c, v1, f32(1.0f));
    c.r[v0].d[0] = self;
    g.cycles(22);
    co_return c.r[v0].d[0];
}

// Constructores de story_map: task_construct_00136ED0(a0, 1536) y las tablas t56 (+56), t56 + 8 (+20) y t56 + 20
// (+36). words borra palabras (bit n = desplazamiento 4n), bytes borra bytes (bit n = desplazamiento 64 + n) y, si
// extra_off no es cero, guarda extra en esa palabra (extra_cycles son las instrucciones que le cuesta). v1 queda con
// v1_end y v0 con a0, que es lo que devuelven.
Task sm_construct_tables(Guest &g, std::uint32_t back, std::uint32_t t56, std::uint32_t words, std::uint64_t bytes,
                         std::uint32_t extra_off, std::uint32_t extra, std::uint32_t extra_cycles,
                         std::uint32_t v1_end) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t object = u32(self);
    li(c, a1, 1536u);
    g.cycles(6);
    co_await g.invoke(fn::task_construct_00136ED0, back);
    g.write32(object + 56u, t56);
    g.write32(object + 20u, t56 + 8u);
    g.write32(object + 36u, t56 + 20u);
    std::uint32_t stores = 0u;
    for (std::uint32_t n = 0u; n < 32u; ++n) {
        if (words & (1u << n)) {
            g.write32(object + 4u * n, 0u);
            ++stores;
        }
    }
    for (std::uint32_t n = 0u; n < 64u; ++n) {
        if (bytes & (1ull << n)) {
            g.write8(object + 64u + n, 0u);
            ++stores;
        }
    }
    if (extra_off != 0u) {
        g.write32(object + extra_off, extra);
        stores += extra_cycles;
    }
    li(c, v1, v1_end);
    c.r[v0].d[0] = self;
    g.cycles(14u + stores);
    co_return c.r[v0].d[0];
}

// FUN_003980A0: tablas 0x004CFF00; borra +60 a +92.
Task sm_construct_tables_3980a0(Guest &g) {
    constexpr std::uint32_t words = (1u << 15) | (1u << 16) | (1u << 17) | (1u << 18) | (1u << 19) | (1u << 20) |
                                    (1u << 21) | (1u << 22) | (1u << 23);
    return sm_construct_tables(g, 0x003980B8u, 0x004CFF00u, words, 0ull, 0u, 0u, 0u, dato::tv_control_mapa_historia);
}
// FUN_003B7D20: tablas 0x004D0C80; borra +60 a +68, +76 a +88, +96, +108 y +116 y el byte +112; pone 0xFFFF en +92
// (queda en v1).
Task sm_construct_tables_3b7d20(Guest &g) {
    constexpr std::uint32_t words = (1u << 15) | (1u << 16) | (1u << 17) | (1u << 19) | (1u << 20) | (1u << 21) |
                                    (1u << 22) | (1u << 24) | (1u << 27) | (1u << 29);
    return sm_construct_tables(g, 0x003B7D38u, 0x004D0C80u, words, 1ull << 48, 92u, 0xFFFFu, 2u, 0xFFFFu);
}
// FUN_0038CD00: tablas 0x004CFCA0; borra +60 a +68 y +100 a +112 y los bytes +76 y +83 a +88.
Task sm_construct_tables_38cd00(Guest &g) {
    constexpr std::uint32_t words = (1u << 15) | (1u << 16) | (1u << 17) | (1u << 25) | (1u << 26) | (1u << 27) |
                                    (1u << 28);
    constexpr std::uint64_t bytes = (1ull << 12) | (1ull << 19) | (1ull << 20) | (1ull << 21) | (1ull << 22) |
                                    (1ull << 23) | (1ull << 24);
    return sm_construct_tables(g, 0x0038CD18u, 0x004CFCA0u, words, bytes, 0u, 0u, 0u, dato::tv_escena_dialogo_con_mando);
}

// FUN_003A9B90: tablas 0x004D0760, file_request_construct_00154D40 sobre a0 + 64; borra las medias palabras +84 y
// +120 y las palabras +88, +100 a +108, +116, +124, +128 y +136. Devuelve a0.
Task construct_request_3a9b90(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t object = u32(self);
    li(c, a1, 1536u);
    g.cycles(6);
    co_await g.invoke(fn::task_construct_00136ED0, 0x003A9BA8u);
    g.write32(object + cinematica_historia_efectos::tabla_virtual, 0x004D0760u);
    g.write32(object + cinematica_historia_efectos::tabla_virtual_2, 0x004D0768u);
    g.write32(object + cinematica_historia_efectos::tabla_virtual_3, dato::tv_cinematica_historia_efectos);
    li(c, v1, 0x004D0768u);
    li(c, v0, dato::tv_cinematica_historia_efectos);
    g.cycles(11);
    co_await g.invoke(fn::file_request_construct_00154D40, 0x003A9BD4u, object + cinematica_historia_efectos::peticion_archivo_64);
    g.write16(object + cinematica_historia_efectos::cantidad_efectos, 0u);
    g.write32(object + cinematica_historia_efectos::arreglo_efectos, 0u);
    g.write32(object + 100u, 0u);
    g.write32(object + cinematica_historia_efectos::capa_camara, 0u);
    g.write32(object + 108u, 0u);
    g.write32(object + 116u, 0u);
    g.write16(object + cinematica_historia_efectos::cantidad_texturas, 0u);
    g.write32(object + 124u, 0u);
    g.write32(object + 128u, 0u);
    g.write32(object + cinematica_historia_efectos::escena_hija, 0u);
    c.r[v0].d[0] = self;
    g.cycles(15);
    co_return c.r[v0].d[0];
}

// FUN_0038E500: tablas 0x004CFCF0, file_request_construct_00154D40 sobre a0 + 60, borra +80 a +88,
// color_animation_reset_00223550 sobre a0 + 112, borra +192 a +204, color_animation_reset_00223550 sobre a0 + 224 y
// borra +304. Devuelve a0.
Task construct_request_colors_38e500(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t object = u32(self);
    li(c, a1, 1536u);
    g.cycles(6);
    co_await g.invoke(fn::task_construct_00136ED0, 0x0038E518u);
    g.write32(object + escena_mapa_historia::tabla_virtual, 0x004CFCF0u);
    g.write32(object + escena_mapa_historia::tabla_virtual_2, 0x004CFCF8u);
    g.write32(object + escena_mapa_historia::tabla_virtual_3, dato::tv_escena_mapa_historia);
    li(c, v1, 0x004CFCF8u);
    li(c, v0, dato::tv_escena_mapa_historia);
    g.cycles(11);
    co_await g.invoke(fn::file_request_construct_00154D40, 0x0038E544u, object + escena_mapa_historia::peticion_archivo);
    g.write32(object + escena_mapa_historia::memoria_archivo, 0u);
    g.write32(object + 84u, 0u);
    g.write32(object + escena_mapa_historia::arreglo_sprites, 0u);
    g.cycles(5);
    co_await g.invoke(fn::color_animation_reset_00223550, 0x0038E558u, object + escena_mapa_historia::animacion_giro);
    g.write32(object + escena_mapa_historia::ventana, 0u);
    g.write32(object + 196u, 0u);
    g.write32(object + 200u, 0u);
    g.write32(object + 204u, 0u);
    g.cycles(6);
    co_await g.invoke(fn::color_animation_reset_00223550, 0x0038E570u, object + escena_mapa_historia::animacion_deslizamiento);
    g.write32(object + escena_mapa_historia::tarea_anillo, 0u);
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// demon_fist_construct_003796D0 (constructor del puno demoniaco): tablas 0x004CEF70, borra +60 a +72, clear_three_bytes_return_self_003797A0(a0 + 108),
// clear_three_bytes_return_self_alt_00379780(a0 + 116), clear_bytes_14_to_19_return_self_00379760(a0 + 120) y clear_bytes_14_to_19_return_self_00379760(a0 + 140); borra +220 y se guarda en gp-28600.
Task demon_fist_construct_003796D0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t object = u32(self);
    li(c, a1, 1536u);
    g.cycles(6);
    co_await g.invoke(fn::task_construct_00136ED0, 0x003796E8u);
    g.write32(object + escena_historia::tabla_virtual_56, 0x004CEF70u);
    g.write32(object + escena_historia::tabla_virtual_20, 0x004CEF78u);
    g.write32(object + escena_historia::tabla_virtual_36, dato::tv_escena_historia);
    g.write32(object + escena_historia::caja_texto, 0u);
    g.write32(object + 64u, 0u);
    g.write32(object + escena_historia::tarea_unidades, 0u);
    g.write32(object + 72u, 0u);
    li(c, v1, 0x004CEF78u);
    li(c, v0, dato::tv_escena_historia);
    g.cycles(15);
    co_await g.invoke(fn::clear_three_bytes_return_self_003797A0, 0x00379724u, object + escena_historia::mapa_de_bits);
    g.cycles(2);
    co_await g.invoke(fn::clear_three_bytes_return_self_alt_00379780, 0x0037972Cu, object + 116u);
    g.cycles(2);
    co_await g.invoke(fn::clear_bytes_14_to_19_return_self_00379760, 0x00379734u, object + 120u);
    g.cycles(2);
    co_await g.invoke(fn::clear_bytes_14_to_19_return_self_00379760, 0x0037973Cu, object + 140u);
    g.write32(object + escena_historia::recursos, 0u);
    c.r[v0].d[0] = self;
    g.write32(c.r[gp].w[0] - gp_::puntero_estado_mapa_historia, object);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_0038A5A0: guarda a2 en +60 y f12 en +100; con la tabla de +92 sobre a0 + 76 llama a los metodos +12 y +32,
// reserva con operator_new_array_00100480 lo que da este ultimo, lo guarda en +72 y llama al metodo +20 con
// (a0 + 76, +72, 0, 0).
Task setup_buffer_38a5a0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = u32(g.arg(0));
    g.write32(object + 60u, c.r[a2].w[0]);
    g.write32(object + 100u, c.f[12]);
    set32(c.r[t9], g.read32(object + 92u));
    set32(c.r[t9], g.read32(c.r[t9].w[0] + 12u));
    g.cycles(10);
    li(c, a0, object + 76u);
    co_await g.invoke(c.r[t9].w[0], 0x0038A5C8u);
    set32(c.r[t9], g.read32(object + 92u));
    set32(c.r[t9], g.read32(c.r[t9].w[0] + 32u));
    g.cycles(4);
    li(c, a0, object + 76u);
    co_await g.invoke(c.r[t9].w[0], 0x0038A5D8u);
    g.cycles(2);
    c.r[a0].d[0] = c.r[v0].d[0];
    co_await g.invoke(fn::operator_new_array_00100480, 0x0038A5E0u);
    g.write32(object + 72u, c.r[v0].w[0]);
    li(c, a0, object + 76u);
    set32(c.r[t9], g.read32(object + 92u));
    c.r[a2].d[0] = 0ull;
    li(c, a1, g.read32(object + 72u));
    set32(c.r[t9], g.read32(c.r[t9].w[0] + 20u));
    g.cycles(8);
    c.r[a3].d[0] = 0ull;
    co_await g.invoke(c.r[t9].w[0], 0x0038A600u);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_003342E0: segun la media palabra *a0 llama a palace_run_update_00333E70 (0), finish_load_00333CF0 (1) o story_choice_menu_00333950
// (2); con otro valor no hace nada.
Task palace_dispatch_3342e0(Guest &g) {
    Cpu &c = *g.c;
    li(c, v1, 2u);
    c.r[a1].d[0] = g.read16(c.r[a0].w[0]);
    g.cycles(6);
    if (c.r[a1].d[0] != 2ull) {
        li(c, v1, 1u);
        g.cycles(3);
        if (c.r[a1].d[0] != 1ull) {
            g.cycles(2);
            if (c.r[a1].d[0] != 0ull) {
                g.cycles(4);
                co_return c.r[v0].d[0];
            }
            g.cycles(2);
            co_await g.invoke(fn::palace_run_update_00333E70, 0x0033431Cu);
            g.cycles(2);
        } else {
            g.cycles(2);
            co_await g.invoke(fn::finish_load_00333CF0, 0x0033432Cu);
            g.cycles(2);
        }
    } else {
        g.cycles(2);
        co_await g.invoke(fn::story_choice_menu_00333950, 0x0033433Cu);
    }
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_003B9CC0: operator_new_00100590(12) y, si no es nulo, construct_two_zero_words_with_vtable_003ADFF0 sobre el; lo pone en +68, llama a
// object_table_alloc_zeroed_003ADE80(+68, 1) y a resource_set_load_003ADD10(+68, 6527, sp+60 con un byte cero, 0); pone 1 en +76 y borra
// la media palabra +0 y la palabra +80.
Task construct_resources_3b9cc0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = u32(g.arg(0));
    const std::uint32_t frame = c.r[sp].w[0];
    g.cycles(7);
    co_await g.invoke(fn::operator_new_00100590, 0x003B9CDCu, 12u);
    const std::uint64_t made = c.r[v0].d[0];
    g.cycles(2);
    if (made != 0ull) {
        g.cycles(2);
        co_await g.invoke(fn::construct_two_zero_words_with_vtable_003ADFF0, 0x003B9CECu, made);
    }
    g.write32(object + 68u, u32(made));
    li(c, a0, g.read32(object + 68u));
    g.cycles(4);
    li(c, a1, 1u);
    co_await g.invoke(fn::object_table_alloc_zeroed_003ADE80, 0x003B9CFCu);
    g.write8(frame + 60u, 0u);
    li(c, a1, 6527u);
    li(c, a0, g.read32(object + 68u));
    li(c, a2, frame + 60u);
    g.cycles(6);
    c.r[a3].d[0] = 0ull;
    co_await g.invoke(fn::resource_set_load_003ADD10, 0x003B9D14u);
    li(c, v1, 1u);
    g.write32(object + 76u, 1u);
    g.write16(object, 0u);
    g.write32(object + 80u, 0u);
    g.cycles(9);
    co_return c.r[v0].d[0];
}

// FUN_003B9ED0: operator_new_00100590(1824) y, si no es nulo, scene_player_construct_001BED40(el, 0); lo guarda en
// *a0, llama a scene_player_reset_001BE3B0, le copia gp-29288 a +1028 y llama a scene_player_load_script_001BE290
// (*a0, a1, 0).
Task create_scene_player_3b9ed0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t holder = u32(g.arg(0));
    const std::uint64_t script = g.arg(1);
    g.cycles(9);
    co_await g.invoke(fn::operator_new_00100590, 0x003B9EF4u, 1824u);
    const std::uint64_t made = c.r[v0].d[0];
    g.cycles(2);
    if (made != 0ull) {
        c.r[a0].d[0] = made;
        g.cycles(3);
        c.r[a1].d[0] = 0ull;
        co_await g.invoke(fn::scene_player_construct_001BED40, 0x003B9F08u);
    }
    g.write32(holder, u32(made));
    g.cycles(3);
    li(c, a0, g.read32(holder));
    co_await g.invoke(fn::scene_player_reset_001BE3B0, 0x003B9F14u);
    li(c, v1, g.read32(c.r[gp].w[0] - 29288u));
    c.r[a1].d[0] = script;
    li(c, v0, g.read32(holder));
    g.write32(c.r[v0].w[0] + 1028u, c.r[v1].w[0]);
    li(c, a0, g.read32(holder));
    g.cycles(7);
    c.r[a2].d[0] = 0ull;
    co_await g.invoke(fn::scene_player_load_script_001BE290, 0x003B9F30u);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_0038B810: operator_new_array_00100480(8) en +84; con la tabla de medias palabras 0x0047B1C0 y 0x0047B1E0
// indexada por la media palabra +86 del global gp-28600 llama dos veces a get_nested_offset_table_entry_00379C70(miembro +68 del global, id)
// y guarda los resultados en las dos palabras del arreglo.
Task load_pair_38b810(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = u32(g.arg(0));
    g.cycles(6);
    co_await g.invoke(fn::operator_new_array_00100480, 0x0038B828u, 8u);
    g.write32(object + 84u, c.r[v0].w[0]);
    li(c, a0, g.read32(c.r[gp].w[0] - gp_::puntero_estado_mapa_historia));
    li(c, v0, 0x0047B1C0u);
    c.r[v1].d[0] = g.read16(c.r[a0].w[0] + escena_historia::indice_capitulo);
    li(c, v1, c.r[v1].w[0] << 1);
    li(c, v0, c.r[v0].w[0] + c.r[v1].w[0]);
    c.r[a1].d[0] = g.read16(c.r[v0].w[0]);
    g.cycles(10);
    li(c, a0, g.read32(c.r[a0].w[0] + escena_historia::tarea_unidades));
    co_await g.invoke(fn::get_nested_offset_table_entry_00379C70, 0x0038B850u);
    li(c, a0, g.read32(object + 84u));
    li(c, v1, 0x0047B1E0u);
    g.write32(c.r[a0].w[0], c.r[v0].w[0]);
    li(c, a0, g.read32(c.r[gp].w[0] - gp_::puntero_estado_mapa_historia));
    c.r[v0].d[0] = g.read16(c.r[a0].w[0] + escena_historia::indice_capitulo);
    li(c, v0, c.r[v0].w[0] << 1);
    li(c, v0, c.r[v1].w[0] + c.r[v0].w[0]);
    c.r[a1].d[0] = g.read16(c.r[v0].w[0]);
    g.cycles(11);
    li(c, a0, g.read32(c.r[a0].w[0] + escena_historia::tarea_unidades));
    co_await g.invoke(fn::get_nested_offset_table_entry_00379C70, 0x0038B87Cu);
    li(c, v1, g.read32(object + 84u));
    g.write32(c.r[v1].w[0] + 4u, c.r[v0].w[0]);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// owner_destruct_003B9F50 (destructor): si a0 no es nulo y *a0 tampoco llama al metodo +44 de la tabla +56 de *a0 con a1 = 1;
// borra *a0 y, si la media palabra a1 es positiva, libera a0 con operator_delete_00100400. Devuelve a0.
Task owner_destruct_3b9f50(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    const std::uint32_t object = u32(self);
    g.cycles(7);
    if (self != 0ull) {
        li(c, a0, g.read32(object));
        g.cycles(3);
        if (c.r[a0].d[0] != 0ull) {
            set32(c.r[t9], g.read32(c.r[a0].w[0] + 56u));
            set32(c.r[t9], g.read32(c.r[t9].w[0] + 44u));
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(c.r[t9].w[0], 0x003B9F88u);
        }
        c.r[v0].d[0] = u64(i64(i16(flags)));
        g.write32(object, 0u);
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, 0x003B9FA0u, self);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_00399E60: libera los objetos de +24 y +28 con su metodo +8 (a1 = 1) y el arreglo de +36 con
// destroy_new_array_00101F90(+36, 0x0014C0B0); borra +20, +24, +28, +32 y +36.
Task release_members_00399E60(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = u32(g.arg(0));
    li(c, a0, g.read32(object + 24u));
    g.cycles(7);
    if (c.r[a0].d[0] != 0ull) {
        set32(c.r[t9], g.read32(c.r[a0].w[0] + 60u));
        set32(c.r[t9], g.read32(c.r[t9].w[0] + 8u));
        g.cycles(4);
        li(c, a1, 1u);
        co_await g.invoke(c.r[t9].w[0], 0x00399E8Cu);
    }
    g.write32(object + 24u, 0u);
    li(c, a0, g.read32(object + 36u));
    g.cycles(5);
    li(c, a1, 0x0014C0B0u);
    co_await g.invoke(fn::destroy_new_array_00101F90, 0x00399EA0u);
    g.write32(object + 36u, 0u);
    g.write32(object + 20u, 0u);
    li(c, a0, g.read32(object + 28u));
    g.cycles(5);
    if (c.r[a0].d[0] != 0ull) {
        set32(c.r[t9], g.read32(c.r[a0].w[0] + 12u));
        set32(c.r[t9], g.read32(c.r[t9].w[0] + 8u));
        g.cycles(4);
        li(c, a1, 1u);
        co_await g.invoke(c.r[t9].w[0], 0x00399EC4u);
    }
    g.write32(object + 28u, 0u);
    g.write32(object + 32u, 0u);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// Destructores de story_map: si a0 no es nulo repone las tablas t56 (+56), t56 + 8 (+20) y t56 + 20 (+36), llama a
// target(a0, a1) y a task_destruct_00136DC0(a0, 0) y, si la media palabra a1 es positiva, libera a0 con
// operator_delete_00100400. Devuelve a0.
Task sm_destruct_tables(Guest &g, std::uint32_t t56, std::uint32_t target, std::uint32_t back,
                        std::uint32_t back_task, std::uint32_t back_delete) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    const std::uint32_t object = u32(self);
    g.cycles(7);
    if (self != 0ull) {
        g.write32(object + 56u, t56);
        g.write32(object + 20u, t56 + 8u);
        g.write32(object + 36u, t56 + 20u);
        li(c, v1, t56 + 8u);
        li(c, v0, t56 + 20u);
        g.cycles(10);
        co_await g.invoke(target, back);
        g.cycles(3);
        co_await g.invoke(fn::task_destruct_00136DC0, back_task, self, 0u);
        c.r[v0].d[0] = u64(i64(i16(flags)));
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, back_delete, self);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}
// FUN_00397EF0: tablas 0x004CFF00 y release_objects_00397F70.
Task sm_destruct_tables_397ef0(Guest &g) {
    return sm_destruct_tables(g, 0x004CFF00u, 0x00397F70u, 0x00397F34u, 0x00397F40u, 0x00397F58u);
}
// FUN_003B7CA0: tablas 0x004D0C80 y release_members_003B7970.
Task sm_destruct_tables_3b7ca0(Guest &g) {
    return sm_destruct_tables(g, 0x004D0C80u, 0x003B7970u, 0x003B7CE4u, 0x003B7CF0u, 0x003B7D08u);
}

// tables_destruct_003A0070 (destructor): si a0 no es nulo repone las tablas 0x004D0320, llama a task_destruct_00136DC0(a0, 0)
// y, si la media palabra a1 es positiva, libera a0 con operator_delete_00100400. Devuelve a0.
Task tables_destruct_003A0070(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    const std::uint32_t object = u32(self);
    g.cycles(7);
    if (self != 0ull) {
        g.write32(object + unidad_con_caja::tabla_virtual_unidad, dato::tv_unidad_mapa_historia);
        g.write32(object + unidad_con_caja::tabla_virtual_caja, dato::tv_caja_de_unidad);
        g.write32(object + unidad_con_caja::tabla_virtual, dato::tv_unidad_con_caja);
        li(c, v1, dato::tv_caja_de_unidad);
        li(c, v0, dato::tv_unidad_con_caja);
        g.cycles(11);
        co_await g.invoke(fn::task_destruct_00136DC0, 0x003A00B8u, self, 0u);
        c.r[v0].d[0] = u64(i64(i16(flags)));
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, 0x003A00D0u, self);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}
// Destructores de story_map con peticion: como sm_destruct_tables pero entre target y task_destruct_00136DC0
// cierra la peticion de archivo en a0 + req con file_request_destruct_00154CD0(a0 + req, -1).
Task sm_destruct_tables_request(Guest &g, std::uint32_t t56, std::uint32_t target, std::uint32_t req, std::uint32_t back,
          std::uint32_t back_req, std::uint32_t back_task, std::uint32_t back_delete) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    const std::uint32_t object = u32(self);
    g.cycles(7);
    if (self != 0ull) {
        g.write32(object + 56u, t56);
        g.write32(object + 20u, t56 + 8u);
        g.write32(object + 36u, t56 + 20u);
        li(c, v1, t56 + 8u);
        li(c, v0, t56 + 20u);
        g.cycles(10);
        co_await g.invoke(target, back);
        g.cycles(3);
        co_await g.invoke(fn::file_request_destruct_00154CD0, back_req, object + req, 0xFFFFFFFFFFFFFFFFull);
        g.cycles(3);
        co_await g.invoke(fn::task_destruct_00136DC0, back_task, self, 0u);
        c.r[v0].d[0] = u64(i64(i16(flags)));
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, back_delete, self);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}
// FUN_0037B500: tablas 0x004CF010, release_members_0037B590 y peticion en a0 + 88.
Task sm_destruct_tables_request_37b500(Guest &g) {
    return sm_destruct_tables_request(g, 0x004CF010u, 0x0037B590u, 88u, 0x0037B544u, 0x0037B550u, 0x0037B55Cu, 0x0037B574u);
}
// FUN_003A9970: tablas 0x004D0760, release_all_003A9A00 y peticion en a0 + 64.
Task sm_destruct_tables_request_3a9970(Guest &g) {
    return sm_destruct_tables_request(g, 0x004D0760u, 0x003A9A00u, 64u, 0x003A99B4u, 0x003A99C0u, 0x003A99CCu, 0x003A99E4u);
}

// FUN_00379260: llama a save_data_unlock_by_event_00393AB0(0x00527B90, gp - 29568, 1); si el byte +114 del global gp - 28600 es cero
// repite con gp - 29564 y, si la media palabra +86 del mismo global es cero, con gp - 29560.
Task post_global_flags_379260(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t gp_base = c.r[gp].w[0];
    li(c, a0, dato::datos_desbloqueos_guardado);
    li(c, a1, gp_base - 29568u);
    g.cycles(7);
    co_await g.invoke(fn::save_data_unlock_by_event_00393AB0, 0x0037927Cu, dato::datos_desbloqueos_guardado, gp_base - 29568u, 1u);
    li(c, v1, g.read32(gp_base - 28600u));
    c.r[v1].d[0] = g.read8(c.r[v1].w[0] + 114u);
    g.cycles(4);
    if (c.r[v1].d[0] == 0ull) {
        g.cycles(5);
        co_await g.invoke(fn::save_data_unlock_by_event_00393AB0, 0x003792B8u, dato::datos_desbloqueos_guardado, gp_base - 29564u, 1u);
        g.cycles(2);
        li(c, v1, g.read32(gp_base - 28600u));
        co_await g.loop(0x00379290u);
    } else {
        li(c, v1, g.read32(gp_base - 28600u));
        g.cycles(1);
    }
    c.r[v1].d[0] = g.read16(c.r[v1].w[0] + 86u);
    g.cycles(3);
    if (c.r[v1].d[0] == 0ull) {
        g.cycles(5);
        co_await g.invoke(fn::save_data_unlock_by_event_00393AB0, 0x003792D4u, dato::datos_desbloqueos_guardado, gp_base - 29560u, 1u);
        g.cycles(2);
        co_await g.loop(0x0037929Cu);
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_00379A50: busca la entrada (a1 & 0xFFFF) de la tabla de sonidos de 6 bytes en 0x0047A990 (+0 tipo, +2 y +4
// argumentos). Con tipo cero llama a sound_bank_play_001CC8C0 con el miembro +80 del puntero +60 de a0; si no, toma el banco
// de sonidos (+16, juego::banco_sonidos) del objeto que devuelve get_game_001363C0 llamada dos veces. Siempre con a3 = 64.
Task play_table_sound_379a50(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = u32(g.arg(0));
    const std::uint32_t index = u32(g.arg(1)) & 0xFFFFu;
    c.r[a1].d[0] = index;
    li(c, v1, index * 6u);
    const std::uint32_t entry = 0x0047A990u + index * 6u;
    const std::uint64_t arg1 = g.read16(entry + 2u);
    const std::uint64_t arg2 = g.read16(entry + 4u);
    c.r[v0].d[0] = g.read16(entry);
    g.cycles(16);
    if (c.r[v0].d[0] == 0ull) {
        li(c, v0, g.read32(object + 60u));
        g.cycles(6);
        co_await g.invoke(fn::sound_bank_play_001CC8C0, 0x00379AA8u, g.read32(c.r[v0].w[0] + 80u), arg1, arg2, 64u);
        g.cycles(2);
    } else {
        g.cycles(2);
        co_await g.invoke(fn::get_game_001363C0, 0x00379AB8u);
        g.cycles(2);
        co_await g.invoke(fn::get_game_001363C0, 0x00379AC0u);
        g.cycles(5);
        co_await g.invoke(fn::sound_bank_play_001CC8C0, 0x00379AD4u, g.read32(c.r[v0].w[0] + juego::banco_sonidos), arg1, arg2, 64u);
        g.cycles(1);
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_0037B730: task_construct_00136ED0(a0, 1536), tablas 0x004CF010 (+56), 0x004CF018 (+20) y 0x004CF024 (+36);
// borra +60 a +72 y +80, construye la peticion de archivo en a0 + 88 con file_request_construct_00154D40 y despues
// borra las palabras +108 a +148 y el byte +160. Devuelve a0.
Task task_construct_request_37b730(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t object = u32(self);
    li(c, a1, 1536u);
    g.cycles(6);
    co_await g.invoke(fn::task_construct_00136ED0, 0x0037B748u);
    g.write32(object + modo_patriarca::tabla_virtual_unidad, 0x004CF010u);
    g.write32(object + modo_patriarca::tabla_virtual_caja, 0x004CF018u);
    g.write32(object + modo_patriarca::tabla_virtual, dato::tv_modo_patriarca);
    for (std::uint32_t off : {60u, 64u, 68u, 72u, 80u}) g.write32(object + off, 0u);
    li(c, v1, 0x004CF018u);
    li(c, v0, dato::tv_modo_patriarca);
    g.cycles(16);
    co_await g.invoke(fn::file_request_construct_00154D40, 0x0037B788u, object + modo_patriarca::peticion_archivo_88);
    for (std::uint32_t off = 108u; off <= 148u; off += 4u) g.write32(object + off, 0u);
    g.write8(object + 160u, 0u);
    c.r[v0].d[0] = self;
    g.cycles(17);
    co_return c.r[v0].d[0];
}

// array_destruct_0038A9A0 (destructor): si a0 no es nulo repone las tablas 0x004CFAF0, destruye el arreglo +60 con
// destroy_new_array_00101F90 (destructor 0x0038B520) y lo pone en cero, llama a task_destruct_00136DC0(a0, 0) y,
// si la media palabra a1 es positiva, libera a0 con operator_delete_00100400. Devuelve a0.
Task array_destruct_0038A9A0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    const std::uint32_t object = u32(self);
    g.cycles(7);
    if (self != 0ull) {
        g.write32(object + tarea_arreglo_elementos::tabla_virtual_unidad, 0x004CFAF0u);
        g.write32(object + tarea_arreglo_elementos::tabla_virtual_caja, 0x004CFAF8u);
        g.write32(object + tarea_arreglo_elementos::tabla_virtual, dato::tv_tarea_arreglo_elementos);
        li(c, v1, 0x004CFAF8u);
        li(c, v0, dato::tv_tarea_arreglo_elementos);
        g.cycles(13);
        co_await g.invoke(fn::destroy_new_array_00101F90, 0x0038A9F0u, g.read32(object + tarea_arreglo_elementos::arreglo_elementos), 0x0038B520u);
        g.cycles(4);
        g.write32(object + tarea_arreglo_elementos::arreglo_elementos, 0u);
        co_await g.invoke(fn::task_destruct_00136DC0, 0x0038AA00u, self, 0u);
        c.r[v0].d[0] = u64(i64(i16(flags)));
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, 0x0038AA18u, self);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_0039D700: task_construct_00136ED0(a0, 1536), primero las tablas 0x004C36C0 y despues 0x004D0100 (+56),
// 0x004D0108 (+20) y 0x004D0114 (+36); borra la media palabra +60, el byte +64 y las palabras +68 a +88 y llama a
// task_member_construct_reset_fields_0039D7A0 con a0 + 92. Devuelve a0.
Task task_construct_member_39d700(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t object = u32(self);
    li(c, a1, 1536u);
    g.cycles(6);
    co_await g.invoke(fn::task_construct_00136ED0, 0x0039D718u);
    g.write32(object + preparacion_combate::tabla_virtual_unidad, dato::tv_capa_de_pantalla);
    g.write32(object + preparacion_combate::tabla_virtual_caja, dato::tv_tarea_con_base_comun);
    g.write32(object + preparacion_combate::tabla_virtual, dato::tv_tarea_hija_de_pantallas);
    g.write16(object + preparacion_combate::paso_escena, paso_preparacion::inicia_paso);
    g.write32(object + preparacion_combate::tabla_virtual_unidad, 0x004D0100u);
    g.write32(object + preparacion_combate::tabla_virtual_caja, 0x004D0108u);
    g.write32(object + preparacion_combate::tabla_virtual, dato::tv_preparacion_combate);
    g.write8(object + 64u, 0u);
    for (std::uint32_t off = 68u; off <= 88u; off += 4u) g.write32(object + off, 0u);
    li(c, v1, 0x004D0108u);
    li(c, v0, dato::tv_preparacion_combate);
    g.cycles(28);
    co_await g.invoke(fn::task_member_construct_reset_fields_0039D7A0, 0x0039D788u, object + preparacion_combate::miembro_incrustado);
    c.r[v0].d[0] = self;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// tutorial_construct_00376CE0 (construye el tutorial): task_construct_00136ED0(a0, 1536), tablas 0x004C36C0 y despues 0x004CEDC0
// (+56), 0x004CEDC8 (+20) y 0x004CEDD4 (+36); borra el paso (+60, tutorial::paso), los punteros +64
// (tutorial::participantes), +68 (tutorial::partida), +72 a +80, +84 (tutorial::ventana_texto) y +88 a +96 y la
// media palabra +112. Devuelve a0.
Task tutorial_construct_00376CE0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t object = u32(self);
    li(c, a1, 1536u);
    g.cycles(6);
    co_await g.invoke(fn::task_construct_00136ED0, 0x00376CF8u);
    g.write32(object + tutorial::tabla_virtual, dato::tv_capa_de_pantalla);
    g.write32(object + tutorial::tabla_virtual_base_comun, dato::tv_tarea_con_base_comun);
    g.write32(object + tutorial::tabla_virtual_hija, dato::tv_tarea_hija_de_pantallas);
    g.write16(object + tutorial::paso, 0u);
    g.write32(object + tutorial::tabla_virtual, 0x004CEDC0u);
    g.write32(object + tutorial::tabla_virtual_base_comun, 0x004CEDC8u);
    g.write32(object + tutorial::tabla_virtual_hija, dato::tv_tutorial);
    for (std::uint32_t off = 64u; off <= 96u; off += 4u) g.write32(object + off, 0u);
    g.write16(object + 112u, 0u);
    li(c, a0, 0x004CEDC8u);
    li(c, v1, dato::tv_tutorial);
    c.r[v0].d[0] = self;
    g.cycles(34);
    co_return c.r[v0].d[0];
}

// FUN_003770B0: toma el objeto +96 de lo que devuelve control_get_fighter_002B15F0(a0) y, si existe, le pide con return_self_if_field_84_zero_002B0C30 un
// puntero. Si ese puntero no es nulo y su media palabra +16816 difiere de la media palabra global gp - 29648, llama
// a fighter_enter_idle_0100_0029DE50(control_get_fighter_002B15F0(a0), 0) con f12 = 4.0 y devuelve 1; si no, devuelve 0.
Task check_and_play_3770b0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    g.cycles(5);
    co_await g.invoke(fn::control_get_fighter_002B15F0, 0x003770C4u);
    li(c, a0, g.read32(c.r[v0].w[0] + 96u));
    g.cycles(3);
    if (c.r[a0].d[0] == 0ull) {
        g.cycles(2);
        c.r[v0].d[0] = 0ull;
        co_await g.loop(0x003770D8u);
    } else {
        g.cycles(2);
        co_await g.invoke(fn::return_self_if_field_84_zero_002B0C30, 0x003770D8u);
    }
    g.cycles(2);
    if (c.r[v0].d[0] != 0ull) {
        c.r[v0].d[0] = g.read16(c.r[v0].w[0] + 16816u);
        c.r[v1].d[0] = g.read16(c.r[gp].w[0] - 29648u);
        g.cycles(4);
        if (c.r[v1].d[0] != c.r[v0].d[0]) {
            g.cycles(2);
            co_await g.invoke(fn::control_get_fighter_002B15F0, 0x003770F8u, self);
            c.r[a0].d[0] = c.r[v0].d[0];
            li(c, v0, f32(4.0f));
            c.f[12] = f32(4.0f);
            g.cycles(5);
            co_await g.invoke(fn::fighter_enter_idle_0100_0029DE50, 0x0037710Cu, c.r[a0].d[0], 0u);
            g.cycles(2);
            c.r[v0].d[0] = 1ull;
            g.cycles(4);
            co_return c.r[v0].d[0];
        }
    }
    c.r[v0].d[0] = 0ull;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// Destructores con tabla en +16: si a0 no es nulo pone la tabla t16 en +16 y llama a su metodo +12 (a0, a1);
// despues pone la tabla base 0x004B99F0 y llama a su metodo +12 con a0 y, si la media palabra a1 es positiva,
// libera a0 con operator_delete_00100400. Devuelve a0.
Task sm_vtable16_destruct(Guest &g, std::uint32_t t16, std::uint32_t back, std::uint32_t back_base,
                          std::uint32_t back_delete) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    const std::uint32_t object = u32(self);
    g.cycles(7);
    if (self != 0ull) {
        li(c, v0, t16);
        g.write32(object + 16u, t16);
        std::uint32_t method1 = g.read32(object + 16u);
        method1 = g.read32(method1 + 12u);
        g.cycles(7);
        co_await g.invoke(method1, back);
        g.cycles(2);
        if (self != 0ull) {
            li(c, v0, dato::tv_objeto_base_desmontable);
            g.write32(object + 16u, dato::tv_objeto_base_desmontable);
            std::uint32_t method2 = g.read32(object + 16u);
            method2 = g.read32(method2 + 12u);
            g.cycles(7);
            co_await g.invoke(method2, back_base, self);
        }
        c.r[v0].d[0] = u64(i64(i16(flags)));
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, back_delete, self);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}
// FUN_0038F3E0: tabla 0x004CFD70.
Task sm_vtable16_destruct_38f3e0(Guest &g) {
    return sm_vtable16_destruct(g, dato::tv_sprites_escala_unitaria, 0x0038F418u, 0x0038F43Cu, 0x0038F454u);
}
// FUN_00399DD0: tabla 0x004D0800.
Task sm_vtable16_destruct_399dd0(Guest &g) {
    return sm_vtable16_destruct(g, dato::tv_objeto_espera_partes, 0x00399E08u, 0x00399E2Cu, 0x00399E44u);
}

// color_pair_destruct_0037C3C0 (destructor): si a0 no es nulo repone las tablas 0x004CF060, llama a release_objects_0037C460(a0, a1), detiene
// las animaciones de color de a0 + 256 y a0 + 176 con delete_if_flag_00223500(.., -1), llama a task_destruct_00136DC0(a0, 0)
// y, si la media palabra a1 es positiva, libera a0 con operator_delete_00100400. Devuelve a0.
Task color_pair_destruct_37c3c0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    const std::uint32_t object = u32(self);
    g.cycles(7);
    if (self != 0ull) {
        g.write32(object + mapa_historia_con_camara::tabla_virtual_56, 0x004CF060u);
        g.write32(object + mapa_historia_con_camara::tabla_virtual_20, 0x004CF068u);
        g.write32(object + mapa_historia_con_camara::tabla_virtual_36, dato::tv_mapa_historia_con_camara);
        li(c, v1, 0x004CF068u);
        li(c, v0, dato::tv_mapa_historia_con_camara);
        g.cycles(10);
        co_await g.invoke(fn::release_objects_0037C460, 0x0037C404u);
        g.cycles(3);
        co_await g.invoke(fn::delete_if_flag_00223500, 0x0037C410u, object + mapa_historia_con_camara::animacion_ojo, 0xFFFFFFFFFFFFFFFFull);
        g.cycles(3);
        co_await g.invoke(fn::delete_if_flag_00223500, 0x0037C41Cu, object + mapa_historia_con_camara::animacion_objetivo, 0xFFFFFFFFFFFFFFFFull);
        g.cycles(3);
        co_await g.invoke(fn::task_destruct_00136DC0, 0x0037C428u, self, 0u);
        c.r[v0].d[0] = u64(i64(i16(flags)));
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, 0x0037C440u, self);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// array_color_destruct_0038B520 (destructor): si a0 no es nulo repone las tablas 0x004CFC00, destruye el arreglo +60 (destructor
// 0x0038B410) y lo pone en cero, detiene la animacion de color de a0 + 80 con delete_if_flag_00223500(.., -1), llama a
// task_destruct_00136DC0(a0, 0) y, si la media palabra a1 es positiva, libera a0. Devuelve a0.
Task array_color_destruct_38b520(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    const std::uint32_t object = u32(self);
    g.cycles(7);
    if (self != 0ull) {
        g.write32(object + menu_anillo_historia::tabla_virtual_56, 0x004CFC00u);
        g.write32(object + menu_anillo_historia::tabla_virtual_20, 0x004CFC08u);
        g.write32(object + menu_anillo_historia::tabla_virtual_36, dato::tv_menu_anillo_historia);
        li(c, v1, 0x004CFC08u);
        li(c, v0, dato::tv_menu_anillo_historia);
        g.cycles(13);
        co_await g.invoke(fn::destroy_new_array_00101F90, 0x0038B570u, g.read32(object + menu_anillo_historia::elementos), 0x0038B410u);
        g.cycles(4);
        g.write32(object + menu_anillo_historia::elementos, 0u);
        co_await g.invoke(fn::delete_if_flag_00223500, 0x0038B580u, object + menu_anillo_historia::animacion_color, 0xFFFFFFFFFFFFFFFFull);
        g.cycles(3);
        co_await g.invoke(fn::task_destruct_00136DC0, 0x0038B58Cu, self, 0u);
        c.r[v0].d[0] = u64(i64(i16(flags)));
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, 0x0038B5A4u, self);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// array_destruct_003A5680 (destructor): si a0 no es nulo repone las tablas 0x004D0620, borra +60 a +68, destruye el arreglo
// +96 (destructor 0x0039FCF0) y lo pone en cero, llama a task_destruct_00136DC0(a0, 0) y, si la media palabra a1
// es positiva, libera a0. Devuelve a0.
Task array_destruct_003A5680(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    const std::uint32_t object = u32(self);
    g.cycles(7);
    if (self != 0ull) {
        g.write32(object + efecto_historia_aleatorio::tabla_virtual, 0x004D0620u);
        g.write32(object + efecto_historia_aleatorio::tabla_virtual_2, 0x004D0628u);
        g.write32(object + efecto_historia_aleatorio::tabla_virtual_3, dato::tv_efecto_historia_aleatorio);
        g.write32(object + 60u, 0u);
        g.write32(object + 64u, 0u);
        g.write32(object + efecto_historia_aleatorio::recurso_movimiento, 0u);
        li(c, v1, 0x004D0628u);
        li(c, v0, dato::tv_efecto_historia_aleatorio);
        g.cycles(16);
        co_await g.invoke(fn::destroy_new_array_00101F90, 0x003A56DCu, g.read32(object + efecto_historia_aleatorio::arreglo_modelos_efecto), 0x0039FCF0u);
        g.cycles(4);
        g.write32(object + efecto_historia_aleatorio::arreglo_modelos_efecto, 0u);
        co_await g.invoke(fn::task_destruct_00136DC0, 0x003A56ECu, self, 0u);
        c.r[v0].d[0] = u64(i64(i16(flags)));
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, 0x003A5704u, self);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_00377010: como check_and_play_003770B0 pero exige el byte +80 de a0 y que la media palabra +16816 sea igual a la global
// gp - 29644; en ese caso llama a fighter_enter_guard_010F_0029B740(control_get_fighter_002B15F0(a0), 1, 1) y devuelve 1. Si no, devuelve 0.
Task check_and_start_377010(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t object = u32(self);
    std::uint64_t result = 0ull;
    g.cycles(7);
    co_await g.invoke(fn::control_get_fighter_002B15F0, 0x0037702Cu);
    li(c, a0, g.read32(c.r[v0].w[0] + 96u));
    g.cycles(3);
    if (c.r[a0].d[0] == 0ull) {
        g.cycles(2);
        c.r[v0].d[0] = 0ull;
        co_await g.loop(0x00377040u);
    } else {
        g.cycles(2);
        co_await g.invoke(fn::return_self_if_field_84_zero_002B0C30, 0x00377040u);
    }
    g.cycles(2);
    if (c.r[v0].d[0] != 0ull) {
        c.r[v1].d[0] = g.read8(object + 80u);
        g.cycles(3);
        if (c.r[v1].d[0] != 0ull) {
            c.r[v0].d[0] = g.read16(c.r[v0].w[0] + 16816u);
            c.r[v1].d[0] = g.read16(c.r[gp].w[0] - 29644u);
            g.cycles(4);
            if (c.r[v1].d[0] == c.r[v0].d[0]) {
                g.cycles(2);
                co_await g.invoke(fn::control_get_fighter_002B15F0, 0x0037706Cu, self);
                g.cycles(4);
                co_await g.invoke(fn::fighter_enter_guard_010F_0029B740, 0x0037707Cu, c.r[v0].d[0], 1u, 1u);
                result = 1ull;
                g.cycles(1);
            }
        }
    }
    g.cycles(2);
    c.r[v0].d[0] = result;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_003A82A0: guarda a1 en la media palabra +60 y a2 en +62, borra +84 y copia los flotantes +124 y +144 del
// global gp - 28600 a +88 y +92. Con a2 cero resta al contador +96 (miembro +12 del bloque +84 del global) el costo
// de la entrada a1 de la tabla de 18 bytes en 0x0047F420 (media palabra +8), o lo pone en cero si no alcanza.
// Termina llamando a apply_story_entry_effect_by_index_003A8340.
Task set_entry_cost_3a82a0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = u32(g.arg(0));
    const std::uint32_t gp_base = c.r[gp].w[0];
    g.write16(object + 62u, u16(g.arg(2)));
    g.write16(object + 60u, u16(g.arg(1)));
    g.write16(object + 84u, 0u);
    li(c, v0, g.read32(gp_base - 28600u));
    c.f[0] = g.read32(c.r[v0].w[0] + 124u);
    g.write32(object + 88u, c.f[0]);
    li(c, v0, g.read32(gp_base - 28600u));
    c.f[0] = g.read32(c.r[v0].w[0] + 144u);
    g.write32(object + 92u, c.f[0]);
    c.r[v0].d[0] = g.read16(object + 62u);
    g.cycles(14);
    if (c.r[v0].d[0] == 0ull) {
        const std::uint32_t index = g.read16(object + 60u);
        const std::uint32_t global = g.read32(gp_base - 28600u);
        li(c, a2, index * 18u);
        li(c, a1, global + 84u);
        li(c, v0, g.read32(global + 96u));
        c.r[v1].d[0] = g.read16(dato::tabla_costos_entradas_historia + index * 18u + 8u);
        c.r[v0].d[0] = c.r[v0].d[0] < c.r[v1].d[0] ? 1ull : 0ull;
        g.cycles(14);
        if (c.r[v0].d[0] == 0ull) {
            li(c, v0, g.read32(c.r[a1].w[0] + 12u) - c.r[v1].w[0]);
            g.cycles(4);
            g.write32(c.r[a1].w[0] + 12u, c.r[v0].w[0]);
        } else {
            g.write32(c.r[a1].w[0] + 12u, 0u);
            g.cycles(1);
        }
    }
    g.cycles(2);
    co_await g.invoke(fn::apply_story_entry_effect_by_index_003A8340, 0x003A832Cu);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_00352560: task_construct_00136ED0(a0, 1536), tablas 0x004CE230, construye el miembro +60 con file_request_construct_00154D40,
// le pone la tabla 0x004BA650 en +16 y borra +20 a +34; luego sprite_construct_0014C240(a0 + 96, 1), texture_construct_0014D5C0(a0 + 480) y
// borra +544 a +560 y el byte +578. Devuelve a0.
Task task_construct_members_352560(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t object = u32(self);
    li(c, a1, 1536u);
    g.cycles(7);
    co_await g.invoke(fn::task_construct_00136ED0, 0x0035257Cu);
    const std::uint32_t member = object + cartel_mapa_historia::peticion_archivo;
    g.write32(object + cartel_mapa_historia::tabla_virtual_56, 0x004CE230u);
    g.write32(object + cartel_mapa_historia::tabla_virtual_20, 0x004CE238u);
    li(c, v1, 0x004CE238u);
    li(c, v0, dato::tv_cartel_mapa_historia);
    g.cycles(12);
    g.write32(object + cartel_mapa_historia::tabla_virtual_36, dato::tv_cartel_mapa_historia);
    co_await g.invoke(fn::file_request_construct_00154D40, 0x003525ACu, member);
    li(c, v0, dato::tv_peticion_archivo);
    g.write32(member + 16u, dato::tv_peticion_archivo);
    g.write32(member + 20u, 0u);
    g.write32(member + 24u, 0u);
    g.write32(member + 28u, 0u);
    g.write16(member + 32u, 0u);
    g.cycles(11);
    g.write16(member + 34u, 0u);
    co_await g.invoke(fn::sprite_construct_0014C240, 0x003525D8u, object + cartel_mapa_historia::sprite, 1u);
    g.cycles(2);
    co_await g.invoke(fn::texture_construct_0014D5C0, 0x003525E0u, object + cartel_mapa_historia::textura);
    for (std::uint32_t off : {544u, 548u, 552u, 556u, 560u}) g.write32(object + off, 0u);
    g.write8(object + 578u, 0u);
    c.r[v0].d[0] = self;
    g.cycles(12);
    co_return c.r[v0].d[0];
}

// color_pair_destruct_0038E370 (destructor): si a0 no es nulo repone las tablas 0x004CFCF0, llama a members_release_0038E420(a0, a1), detiene
// las animaciones de color +224 y +112 con delete_if_flag_00223500(.., -1), destruye el miembro +60 con file_request_destruct_00154CD0(.., -1),
// llama a task_destruct_00136DC0(a0, 0) y, si la media palabra a1 es positiva, libera a0. Devuelve a0.
Task color_pair_destruct_38e370(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    const std::uint32_t object = u32(self);
    g.cycles(7);
    if (self != 0ull) {
        g.write32(object + escena_mapa_historia::tabla_virtual, 0x004CFCF0u);
        g.write32(object + escena_mapa_historia::tabla_virtual_2, 0x004CFCF8u);
        g.write32(object + escena_mapa_historia::tabla_virtual_3, dato::tv_escena_mapa_historia);
        li(c, v1, 0x004CFCF8u);
        li(c, v0, dato::tv_escena_mapa_historia);
        g.cycles(10);
        co_await g.invoke(fn::members_release_0038E420, 0x0038E3B4u);
        g.cycles(3);
        co_await g.invoke(fn::delete_if_flag_00223500, 0x0038E3C0u, object + escena_mapa_historia::animacion_deslizamiento, 0xFFFFFFFFFFFFFFFFull);
        g.cycles(3);
        co_await g.invoke(fn::delete_if_flag_00223500, 0x0038E3CCu, object + escena_mapa_historia::animacion_giro, 0xFFFFFFFFFFFFFFFFull);
        g.cycles(3);
        co_await g.invoke(fn::file_request_destruct_00154CD0, 0x0038E3D8u, object + escena_mapa_historia::peticion_archivo, 0xFFFFFFFFFFFFFFFFull);
        g.cycles(3);
        co_await g.invoke(fn::task_destruct_00136DC0, 0x0038E3E4u, self, 0u);
        c.r[v0].d[0] = u64(i64(i16(flags)));
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, 0x0038E3FCu, self);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_0039C610: task_construct_00136ED0(a0, 1536), tablas 0x004D00B0, borra +60 a +88, +112, +116 y +128 a +136,
// pone 1.0 en +92 y +140, borra +148, construye el color +160 con color_animation_reset_00223550 y deja +240 a +248 en cero y +252
// en 1.0. Devuelve a0.
Task task_construct_color_39c610(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t object = u32(self);
    li(c, a1, 1536u);
    g.cycles(6);
    co_await g.invoke(fn::task_construct_00136ED0, 0x0039C628u);
    g.write32(object + panel_ranuras_historia::tabla_virtual, 0x004D00B0u);
    g.write32(object + panel_ranuras_historia::tabla_virtual_2, 0x004D00B8u);
    g.write32(object + panel_ranuras_historia::tabla_virtual_3, dato::tv_panel_ranuras_historia);
    for (std::uint32_t off : {60u, 64u, 68u, 72u, 76u, 80u, 84u, 88u}) g.write32(object + off, 0u);
    g.write32(object + panel_ranuras_historia::posicion_base + 12u, f32(1.0f));
    for (std::uint32_t off : {112u, 116u, 128u, 132u, 136u}) g.write32(object + off, 0u);
    g.write32(object + panel_ranuras_historia::posicion_origen + 12u, f32(1.0f));
    li(c, v1, dato::tv_panel_ranuras_historia);
    li(c, v0, f32(1.0f));
    g.cycles(28);
    g.write32(object + panel_ranuras_historia::ventana_hija, 0u);
    co_await g.invoke(fn::color_animation_reset_00223550, 0x0039C698u, object + panel_ranuras_historia::animacion_color);
    g.write32(object + panel_ranuras_historia::posicion_destino, 0u);
    g.write32(object + panel_ranuras_historia::posicion_destino + 4u, 0u);
    g.write32(object + panel_ranuras_historia::posicion_destino + 8u, 0u);
    g.write32(object + panel_ranuras_historia::posicion_destino + 12u, f32(1.0f));
    li(c, v1, f32(1.0f));
    c.r[v0].d[0] = self;
    g.cycles(10);
    co_return c.r[v0].d[0];
}

// owned_destruct_003B6F40 (destructor): si a0 no es nulo repone las tablas 0x004D0C30, llama a members_release_003B6CD0(a0, a1), libera
// el objeto +84 con su metodo +8 (a1 = 1) y lo pone en cero, llama a task_destruct_00136DC0(a0, 0) y, si la media
// palabra a1 es positiva, libera a0. Devuelve a0.
Task owned_destruct_3b6f40(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    const std::uint32_t object = u32(self);
    g.cycles(7);
    if (self != 0ull) {
        g.write32(object + menu_historia_por_pasos::tabla_virtual, 0x004D0C30u);
        g.write32(object + menu_historia_por_pasos::tabla_virtual_2, 0x004D0C38u);
        g.write32(object + menu_historia_por_pasos::tabla_virtual_3, dato::tv_menu_historia_por_pasos);
        li(c, v1, 0x004D0C38u);
        li(c, v0, dato::tv_menu_historia_por_pasos);
        g.cycles(10);
        co_await g.invoke(fn::members_release_003B6CD0, 0x003B6F84u);
        li(c, a0, g.read32(object + menu_historia_por_pasos::conjunto_recursos));
        g.cycles(3);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + 8u) + 8u);
            g.cycles(4);
            co_await g.invoke(method, 0x003B6FA0u, c.r[a0].d[0], 1u);
        }
        g.cycles(4);
        g.write32(object + menu_historia_por_pasos::conjunto_recursos, 0u);
        co_await g.invoke(fn::task_destruct_00136DC0, 0x003B6FB0u, self, 0u);
        c.r[v0].d[0] = u64(i64(i16(flags)));
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, 0x003B6FC8u, self);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_00379B50: con un lector local en la pila (file_request_construct_00154D40, tabla 0x004BA650) abre el recurso indicado por la
// palabra +140 del objeto +60 de a0 (request_bind_header_00153FE0), toma la entrada gp - 28960 de su tabla de desplazamientos y
// devuelve la base del bloque mas ese desplazamiento. Cierra el lector con clear_fields_then_154ca0_00154110 y file_request_destruct_00154CD0(.., 0).
Task resource_entry_address_379b50(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = u32(g.arg(0));
    const std::uint32_t frame = c.r[sp].w[0];
    li(c, v0, g.read32(object + 60u));
    const std::uint64_t index = g.read16(c.r[gp].w[0] - gp_::idioma_textos);
    const std::uint64_t resource = word(g.read32(c.r[v0].w[0] + 140u));
    g.cycles(9);
    co_await g.invoke(fn::file_request_construct_00154D40, 0x00379B74u, frame + 48u);
    li(c, v0, dato::tv_peticion_archivo);
    g.write32(frame + 64u, dato::tv_peticion_archivo);
    g.write32(frame + 68u, 0u);
    g.write32(frame + 72u, 0u);
    g.write32(frame + 76u, 0u);
    g.write16(frame + 80u, 0u);
    g.cycles(13);
    g.write16(frame + 82u, 0u);
    co_await g.invoke(fn::request_bind_header_00153FE0, 0x00379BA8u, frame + 48u, resource);
    const std::uint32_t table = g.read32(frame + 68u);
    li(c, a0, u32(index) << 2);
    li(c, v0, g.read32(frame + 72u));
    li(c, v1, g.read32(table + c.r[a0].w[0]));
    g.cycles(8);
    const std::uint64_t result = word(c.r[v0].w[0] + c.r[v1].w[0]);
    li(c, v0, dato::tv_peticion_archivo);
    g.cycles(5);
    g.write32(frame + 64u, dato::tv_peticion_archivo);
    co_await g.invoke(fn::clear_fields_then_154ca0_00154110, 0x00379BE4u, frame + 48u);
    g.cycles(3);
    co_await g.invoke(fn::file_request_destruct_00154CD0, 0x00379BF0u, frame + 48u, 0u);
    g.cycles(2);
    co_await g.loop(0x00379BC8u);
    g.cycles(2);
    c.r[v0].d[0] = result;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// Destructores de dos niveles: si a0 no es nulo repone las tablas t56 (t56, t56 + 8, t56 + 20 en +56, +20 y +36),
// llama a target(a0, a1), repone las tablas base 0x004C36C0, llama a task_destruct_00136DC0(a0, 0) y, si la media
// palabra a1 es positiva, libera a0 con operator_delete_00100400. Devuelve a0.
Task sm_destruct_base(Guest &g, std::uint32_t t56, std::uint32_t target, std::uint32_t back, std::uint32_t back_task,
                      std::uint32_t back_delete) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    const std::uint32_t object = u32(self);
    g.cycles(7);
    if (self != 0ull) {
        g.write32(object + 56u, t56);
        g.write32(object + 20u, t56 + 8u);
        g.write32(object + 36u, t56 + 20u);
        li(c, v1, t56 + 8u);
        li(c, v0, t56 + 20u);
        g.cycles(10);
        co_await g.invoke(target, back);
        g.cycles(2);
        g.write32(object + 56u, dato::tv_capa_de_pantalla);
        g.write32(object + 20u, dato::tv_tarea_con_base_comun);
        g.write32(object + 36u, dato::tv_tarea_hija_de_pantallas);
        li(c, v1, dato::tv_tarea_con_base_comun);
        li(c, v0, dato::tv_tarea_hija_de_pantallas);
        g.cycles(12);
        co_await g.invoke(fn::task_destruct_00136DC0, back_task, self, 0u);
        c.r[v0].d[0] = u64(i64(i16(flags)));
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, back_delete, self);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}
// FUN_0034EF90: tablas 0x004CEDC0 y members_release_00376BE0.
Task sm_destruct_base_34ef90(Guest &g) {
    return sm_destruct_base(g, 0x004CEDC0u, 0x00376BE0u, 0x0034EFD4u, 0x0034F00Cu, 0x0034F024u);
}
// FUN_00379080: tablas 0x004D0100 y members_release_0039D620.
Task sm_destruct_base_379080(Guest &g) {
    return sm_destruct_base(g, 0x004D0100u, 0x0039D620u, 0x003790C4u, 0x003790FCu, 0x00379114u);
}

// vtable16_destruct_0038B410 (destructor): si a0 no es nulo pone la tabla 0x004CFD40 y luego 0x004CFD70 en +16 y llama a su
// metodo +12 (a0, a1); despues pone la tabla base 0x004B99F0 y llama a su metodo +12 con a0 y, si la media palabra
// a1 es positiva, libera a0 con operator_delete_00100400. Devuelve a0.
Task vtable16_destruct_38b410(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    const std::uint32_t object = u32(self);
    g.cycles(7);
    if (self != 0ull) {
        li(c, v0, dato::tv_sprites_escala_unitaria_4cfd40);
        g.cycles(4);
        g.write32(object + sprites_escala_unitaria::tabla_virtual, dato::tv_sprites_escala_unitaria_4cfd40);
        li(c, v0, dato::tv_sprites_escala_unitaria);
        g.write32(object + sprites_escala_unitaria::tabla_virtual, dato::tv_sprites_escala_unitaria);
        const std::uint32_t first = g.read32(g.read32(object + sprites_escala_unitaria::tabla_virtual) + 12u);
        g.cycles(7);
        co_await g.invoke(first, 0x0038B458u);
        g.cycles(2);
        li(c, v0, dato::tv_objeto_base_desmontable);
        g.write32(object + sprites_escala_unitaria::tabla_virtual, dato::tv_objeto_base_desmontable);
        const std::uint32_t second = g.read32(g.read32(object + sprites_escala_unitaria::tabla_virtual) + 12u);
        g.cycles(7);
        co_await g.invoke(second, 0x0038B47Cu, self);
        c.r[v0].d[0] = u64(i64(i16(flags)));
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, 0x0038B494u, self);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_003ACF50: reserva una celda de 4 bytes en +112 y le guarda get_nested_offset_table_entry_00379C70(lista gp - 28600 +68, 64); crea un
// objeto de 124 bytes con operator_new_00100590 inicializado por construct_003AE8C0(objeto, 1) y lo deja en +108; lo prepara con
// sprite_init_with_texture_block_003AE6D0(objeto, get_word_124_via_pointer_60_00379B00(lista), celda, get_child_60_word_144_00379B40(lista)); borra +72 y el byte +76, llama a
// setup_pieces_003ACD00(a0) y borra el byte +104 y la media palabra +106.
Task create_cell_object_3acf50(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t object = u32(self);
    const std::uint32_t gp_base = c.r[gp].w[0];
    g.cycles(7);
    co_await g.invoke(fn::operator_new_array_00100480, 0x003ACF6Cu, 4u);
    g.write32(object + 112u, c.r[v0].w[0]);
    li(c, v0, g.read32(gp_base - 28600u));
    g.cycles(5);
    co_await g.invoke(fn::get_nested_offset_table_entry_00379C70, 0x003ACF80u, g.read32(c.r[v0].w[0] + 68u), 64u);
    li(c, v1, g.read32(object + 112u));
    g.cycles(4);
    g.write32(c.r[v1].w[0], c.r[v0].w[0]);
    co_await g.invoke(fn::operator_new_00100590, 0x003ACF90u, 124u);
    g.cycles(2);
    const std::uint64_t created = c.r[v0].d[0];
    if (created != 0ull) {
        g.cycles(3);
        co_await g.invoke(fn::construct_003AE8C0, 0x003ACFA4u, created, 1u);
    }
    g.write32(object + seleccion_ranuras_historia::tarea_hija, u32(created));
    li(c, v0, g.read32(gp_base - 28600u));
    const std::uint64_t list = word(g.read32(c.r[v0].w[0] + 68u));
    g.cycles(5);
    co_await g.invoke(fn::get_word_124_via_pointer_60_00379B00, 0x003ACFB8u, list);
    const std::uint64_t first = c.r[v0].d[0];
    g.cycles(3);
    co_await g.invoke(fn::get_child_60_word_144_00379B40, 0x003ACFC4u, list);
    g.cycles(5);
    co_await g.invoke(fn::sprite_init_with_texture_block_003AE6D0, 0x003ACFD8u, g.read32(object + seleccion_ranuras_historia::tarea_hija), first, g.read32(object + 112u),
                      c.r[v0].d[0]);
    g.write32(object + 72u, 0u);
    g.cycles(4);
    g.write8(object + seleccion_ranuras_historia::ventanas_visibles, 0u);
    co_await g.invoke(fn::setup_pieces_003ACD00, 0x003ACFE8u, self);
    g.write8(object + seleccion_ranuras_historia::ranuras_construidas, 0u);
    g.write16(object + seleccion_ranuras_historia::cantidad_ranuras, 0u);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_00334410: task_construct_00136ED0(a0, 1536), tablas base 0x004C36C0, borra la media palabra +60, tablas
// 0x004CD5C0, construye el miembro +64 con file_request_construct_00154D40, borra +84, pone las medias palabras +88 a +94 en 0xFFFF,
// 99, 255 y 0xFFFF, borra +96 a +116 y los bytes +164 a +166. Devuelve a0.
Task palace_run_construct_00334410(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t object = u32(self);
    li(c, a1, 1536u);
    g.cycles(6);
    co_await g.invoke(fn::task_construct_00136ED0, 0x00334428u);
    g.write32(object + tarea_con_arreglos::tabla_virtual, dato::tv_capa_de_pantalla);
    g.write32(object + tarea_con_arreglos::tabla_virtual_secundaria, dato::tv_tarea_con_base_comun);
    g.write32(object + tarea_con_arreglos::tabla_virtual_terciaria, dato::tv_tarea_hija_de_pantallas);
    g.write16(object + 60u, 0u);
    g.write32(object + tarea_con_arreglos::tabla_virtual, 0x004CD5C0u);
    g.write32(object + tarea_con_arreglos::tabla_virtual_secundaria, 0x004CD5C8u);
    li(c, v1, 0x004CD5C8u);
    li(c, v0, dato::tv_tarea_con_arreglos);
    g.cycles(21);
    g.write32(object + tarea_con_arreglos::tabla_virtual_terciaria, dato::tv_tarea_con_arreglos);
    co_await g.invoke(fn::file_request_construct_00154D40, 0x0033447Cu, object + tarea_con_arreglos::peticion_archivo_64);
    g.write32(object + tarea_con_arreglos::bufer_datos_combate, 0u);
    g.write16(object + 88u, 0xFFFFu);
    g.write16(object + 90u, 99u);
    g.write16(object + 92u, 255u);
    g.write16(object + 94u, 0xFFFFu);
    for (std::uint32_t off : {96u, 100u, 104u, 108u, 112u, 116u}) g.write32(object + off, 0u);
    g.write8(object + 164u, 0u);
    g.write8(object + 165u, 0u);
    g.write8(object + 166u, 0u);
    c.r[v0].d[0] = self;
    g.cycles(23);
    co_return c.r[v0].d[0];
}

// FUN_0037C590: task_construct_00136ED0(a0, 1536), tablas 0x004CF060, borra +60 a +152 (salvo +92) dejando 1.0f
// en +108, +124, +140 y +156, construye los miembros +176 y +256 con color_animation_reset_00223550 y borra +344. Devuelve a0.
Task task_construct_unit_37c590(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t object = u32(self);
    li(c, a1, 1536u);
    g.cycles(6);
    co_await g.invoke(fn::task_construct_00136ED0, 0x0037C5A8u);
    g.write32(object + mapa_historia_con_camara::tabla_virtual_56, 0x004CF060u);
    g.write32(object + mapa_historia_con_camara::tabla_virtual_20, 0x004CF068u);
    g.write32(object + mapa_historia_con_camara::tabla_virtual_36, dato::tv_mapa_historia_con_camara);
    li(c, v1, dato::tv_mapa_historia_con_camara);
    li(c, v0, f32(1.0f));
    for (std::uint32_t off = 60u; off <= 156u; off += 4u) {
        if (off == 92u) continue;
        const bool one = off == 108u || off == 124u || off == 140u || off == 156u;
        g.write32(object + off, one ? 0x3F800000u : 0u);
    }
    g.cycles(36);
    co_await g.invoke(fn::color_animation_reset_00223550, 0x0037C638u, object + mapa_historia_con_camara::animacion_objetivo);
    g.cycles(2);
    co_await g.invoke(fn::color_animation_reset_00223550, 0x0037C640u, object + mapa_historia_con_camara::animacion_ojo);
    g.write32(object + 344u, 0u);
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// owned_destruct_003989A0 (destructor): si a0 no es nulo pone las tablas 0x004D0010, libera el objeto +144 con el metodo +44
// de su tabla +56 (a1 = 1), libera el bloque +148 con operator_delete_array_00100380, destruye el miembro +64 con
// delete_if_flag_00223500(+64, -1), llama a task_destruct_00136DC0(a0, 0) y, si la media palabra a1 es positiva, libera a0
// con operator_delete_00100400. Devuelve a0.
Task owned_destruct_3989a0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    const std::uint32_t object = u32(self);
    g.cycles(7);
    if (self != 0ull) {
        g.write32(object + menu_seleccion_sprites::tabla_virtual, 0x004D0010u);
        g.write32(object + menu_seleccion_sprites::tabla_virtual_2, 0x004D0018u);
        g.write32(object + menu_seleccion_sprites::tabla_virtual_3, dato::tv_menu_seleccion_sprites);
        li(c, v1, 0x004D0018u);
        li(c, v0, dato::tv_menu_seleccion_sprites);
        li(c, a0, g.read32(object + menu_seleccion_sprites::ventana));
        g.cycles(12);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + 56u) + 44u);
            g.cycles(4);
            co_await g.invoke(method, 0x003989FCu, c.r[a0].d[0], 1u);
        }
        g.write32(object + menu_seleccion_sprites::ventana, 0u);
        g.cycles(3);
        co_await g.invoke(fn::operator_delete_array_00100380, 0x00398A08u, g.read32(object + 148u));
        g.cycles(4);
        g.write32(object + 148u, 0u);
        co_await g.invoke(fn::delete_if_flag_00223500, 0x00398A18u, object + menu_seleccion_sprites::animacion_color, 0xFFFFFFFFFFFFFFFFull);
        g.cycles(3);
        co_await g.invoke(fn::task_destruct_00136DC0, 0x00398A24u, self, 0u);
        c.r[v0].d[0] = u64(i64(i16(flags)));
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, 0x00398A3Cu, self);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_00352390: busca la entrada a1 (16 bits) de la tabla 0x00479C60; si es nula devuelve 0. Si no, guarda a2 en
// +544, borra +564, carga la entrada en el miembro +60 (metodos +12 y +32 de su tabla +76), reserva un bloque del
// tamano obtenido con memory_alloc_from_global_heap_00100270, lo guarda en +548 y lo llena (metodo +20, a2 = a3 = 0), avisa al miembro +96
// (metodo +20 de su tabla +104), guarda a1 en la media palabra +576 y devuelve 1.
Task load_entry_352390(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = u32(g.arg(0));
    const std::uint64_t index = g.arg(1);
    const std::uint64_t extra = g.arg(2);
    li(c, v1, u32(index & 65535ull) << 2);
    li(c, v0, 0x00479C60u + c.r[v1].w[0]);
    li(c, a1, g.read32(c.r[v0].w[0]));
    g.cycles(13);
    if (c.r[a1].d[0] == 0ull) {
        g.cycles(2);
        c.r[v0].d[0] = 0ull;
    } else {
        g.write32(object + 544u, u32(extra));
        g.write32(object + 564u, 0u);
        std::uint32_t method = g.read32(g.read32(object + 76u) + 12u);
        g.cycles(6);
        li(c, a0, object + 60u);
        co_await g.invoke(method, 0x003523E4u);
        method = g.read32(g.read32(object + 76u) + 32u);
        g.cycles(4);
        li(c, a0, object + 60u);
        co_await g.invoke(method, 0x003523F4u);
        g.cycles(2);
        co_await g.invoke(fn::memory_alloc_from_global_heap_00100270, 0x003523FCu, c.r[v0].d[0]);
        g.write32(object + 548u, c.r[v0].w[0]);
        method = g.read32(g.read32(object + 76u) + 20u);
        g.cycles(8);
        co_await g.invoke(method, 0x0035241Cu, object + 60u, g.read32(object + 548u), 0u, 0u);
        method = g.read32(g.read32(object + 104u) + 20u);
        g.cycles(4);
        li(c, a0, object + 96u);
        co_await g.invoke(method, 0x0035242Cu);
        g.write16(object + 576u, u16(index));
        li(c, v0, 1u);
        g.cycles(2);
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_00375910: si el estado de la partida (+68) es 6 pone la leccion 1 en el paso 0 y reinicia a los luchadores
// de los dos equipos del combate (team_get_fighter_0028A510(equipo, 0) y fighter_status_initialize_gauges_002B49A0(luchador +16224)), dos veces.
Task tutorial_step_02_intro_00375910(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = u32(g.arg(0));
    li(c, v1, 6u);
    li(c, a0, g.read32(object + tutorial::partida));
    c.r[a0].d[0] = g.read16(c.r[a0].w[0]);
    g.cycles(9);
    if (c.r[a0].d[0] == c.r[v1].d[0]) {
        for (int pass = 0; pass < 2; ++pass) {
            const std::uint32_t backs[4] = {
                pass == 0 ? 0x0037595Cu : 0x003759A0u, pass == 0 ? 0x00375964u : 0x003759A8u,
                pass == 0 ? 0x00375978u : 0x003759BCu, pass == 0 ? 0x00375980u : 0x003759C4u};
            li(c, v0, 1u);
            g.write16(object + tutorial::leccion, 1u);
            g.write16(object + tutorial::paso_leccion, paso_leccion::muestra_textos_iniciales);
            li(c, v0, g.read32(g.read32(object + tutorial::partida) + 140u));
            g.cycles(8);
            co_await g.invoke(fn::team_get_fighter_0028A510, backs[0], c.r[v0].w[0] + 276u, 0u);
            g.cycles(2);
            li(c, a0, c.r[v0].w[0] + luchador::estado);
            co_await g.invoke(fn::fighter_status_initialize_gauges_002B49A0, backs[1]);
            li(c, v0, g.read32(g.read32(object + tutorial::partida) + 140u));
            g.cycles(5);
            co_await g.invoke(fn::team_get_fighter_0028A510, backs[2], c.r[v0].w[0] + 408u, 0u);
            g.cycles(2);
            li(c, a0, c.r[v0].w[0] + luchador::estado);
            co_await g.invoke(fn::fighter_status_initialize_gauges_002B49A0, backs[3]);
        }
        g.cycles(2);
        co_await g.loop(0x00375934u);
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// Recorridos de la tabla de entradas de 464 bytes (+48, cuenta en la media palabra +72): marca +0 = 1 y borra el
// byte +8, llama a store_then_call_14b9a0_003AFA60(entrada, a1) con cada entrada y, si clear104, borra el byte +104.
Task sm_entries_464_apply(Guest &g, std::uint32_t back_outer, std::uint32_t back_inner, std::uint32_t back_call,
                          bool clear104) {
    Cpu &c = *g.c;
    const std::uint32_t object = u32(g.arg(0));
    const std::uint64_t value = g.arg(1);
    li(c, v1, 1u);
    g.write8(object + 8u, 0u);
    g.write32(object, 1u);
    c.r[v1].d[0] = g.read16(object + 72u);
    c.r[v1].d[0] = 0 < c.r[v1].sd[0] ? 1ull : 0ull;
    g.cycles(15);
    if (c.r[v1].d[0] != 0ull) {
        std::uint64_t index = 0ull;
        std::uint64_t offset = 0ull;
        g.cycles(1);
        for (;;) {
            li(c, v0, g.read32(object + 48u));
            g.cycles(4);
            co_await g.invoke(fn::store_then_call_14b9a0_003AFA60, back_call, c.r[v0].w[0] + u32(offset), value);
            c.r[v1].d[0] = g.read16(object + 72u);
            index = word(u32(index) + 1u);
            c.r[v1].d[0] = i64(index) < c.r[v1].sd[0] ? 1ull : 0ull;
            g.cycles(5);
            offset = word(u32(offset) + 464u);
            if (c.r[v1].d[0] == 0ull) break;
            co_await g.loop(back_inner);
        }
        g.cycles(2);
        co_await g.loop(back_outer);
    }
    g.cycles(2);
    if (clear104) {
        g.write8(object + 104u, 0u);
        g.cycles(7);
    } else {
        g.cycles(6);
    }
    co_return c.r[v0].d[0];
}
// sm_entries_464_apply_0038ECC0.
Task sm_entries_464_apply_38ecc0(Guest &g) {
    return sm_entries_464_apply(g, 0x0038ECFCu, 0x0038ED08u, 0x0038ED18u, false);
}
// FUN_0038E720: igual y ademas borra el byte +104.
Task sm_entries_464_apply_38e720(Guest &g) {
    return sm_entries_464_apply(g, 0x0038E75Cu, 0x0038E768u, 0x0038E778u, true);
}

// Avisos a las entradas (tabla en table, cuenta en la media palabra count, paso stride): guarda a1 en el byte +8
// y llama al metodo +28 (tabla +16) del objeto +12 de cada entrada con a1.
Task sm_entries_notify(Guest &g, std::uint32_t table, std::uint32_t count, std::uint32_t stride,
                       std::uint32_t back_outer, std::uint32_t back_inner, std::uint32_t back_call) {
    Cpu &c = *g.c;
    const std::uint32_t object = u32(g.arg(0));
    const std::uint64_t value = g.arg(1);
    g.write8(object + 8u, u8(value));
    c.r[v1].d[0] = g.read16(object + count);
    c.r[v1].d[0] = 0 < c.r[v1].sd[0] ? 1ull : 0ull;
    g.cycles(13);
    if (c.r[v1].d[0] != 0ull) {
        std::uint64_t index = 0ull;
        std::uint64_t offset = 0ull;
        g.cycles(1);
        for (;;) {
            li(c, v0, g.read32(object + table) + u32(offset));
            li(c, a0, g.read32(c.r[v0].w[0] + 12u));
            const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + 16u) + 28u);
            g.cycles(7);
            co_await g.invoke(method, back_call, c.r[a0].d[0], value);
            c.r[v1].d[0] = g.read16(object + count);
            index = word(u32(index) + 1u);
            c.r[v1].d[0] = i64(index) < c.r[v1].sd[0] ? 1ull : 0ull;
            g.cycles(5);
            offset = word(u32(offset) + stride);
            if (c.r[v1].d[0] == 0ull) break;
            co_await g.loop(back_inner);
        }
        g.cycles(2);
        co_await g.loop(back_outer);
    }
    g.cycles(8);
    co_return c.r[v0].d[0];
}
// FUN_0038EAB0: entradas de 464 bytes en +48, cuenta en +72.
Task sm_entries_notify_38eab0(Guest &g) {
    return sm_entries_notify(g, 48u, 72u, 464u, 0x0038EAE4u, 0x0038EAF0u, 0x0038EB0Cu);
}
// FUN_003AB2D0: entradas de 384 bytes en +36, cuenta en +40.
Task sm_entries_notify_3ab2d0(Guest &g) {
    return sm_entries_notify(g, 36u, 40u, 384u, 0x003AB304u, 0x003AB310u, 0x003AB32Cu);
}

// FUN_003AB4E0: marca +0 = 1 y borra el byte +8; llama al metodo +112 (tabla +8) de cada entrada de 384 bytes de
// la tabla +36 (cuenta en la media palabra +40) con a1.
Task entries_start_3ab4e0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = u32(g.arg(0));
    const std::uint64_t value = g.arg(1);
    li(c, v1, 1u);
    g.write8(object + 8u, 0u);
    g.write32(object, 1u);
    c.r[v1].d[0] = g.read16(object + 40u);
    c.r[v1].d[0] = 0 < c.r[v1].sd[0] ? 1ull : 0ull;
    g.cycles(15);
    if (c.r[v1].d[0] != 0ull) {
        std::uint64_t index = 0ull;
        std::uint64_t offset = 0ull;
        g.cycles(1);
        for (;;) {
            li(c, v0, g.read32(object + 36u));
            li(c, a0, c.r[v0].w[0] + u32(offset));
            const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + 8u) + 112u);
            g.cycles(6);
            co_await g.invoke(method, 0x003AB540u, c.r[a0].d[0], value);
            c.r[v1].d[0] = g.read16(object + 40u);
            index = word(u32(index) + 1u);
            c.r[v1].d[0] = i64(index) < c.r[v1].sd[0] ? 1ull : 0ull;
            g.cycles(5);
            offset = word(u32(offset) + 384u);
            if (c.r[v1].d[0] == 0ull) break;
            co_await g.loop(0x003AB528u);
        }
        g.cycles(2);
        co_await g.loop(0x003AB51Cu);
    }
    g.cycles(8);
    co_return c.r[v0].d[0];
}

// Actualizacion de las entradas: si task_finish_state_after_2_frames_0013EE30(a0) devuelve 1 pone el estado +0 = 2 y guarda en +12 el campo +36
// de get_game_001363C0(); luego llama al metodo +44 (tabla +8) de cada entrada (tabla en table, cuenta en la media
// palabra count, paso stride).
Task sm_entries_update(Guest &g, std::uint32_t table, std::uint32_t count, std::uint32_t stride,
                       const std::uint32_t (&backs)[6]) {
    Cpu &c = *g.c;
    const std::uint32_t object = u32(g.arg(0));
    g.cycles(7);
    co_await g.invoke(fn::task_finish_state_after_2_frames_0013EE30, backs[0]);
    li(c, v1, 1u);
    g.cycles(3);
    if (c.r[v0].d[0] == c.r[v1].d[0]) {
        li(c, v0, 2u);
        g.cycles(3);
        g.write32(object, 2u);
        co_await g.invoke(fn::get_game_001363C0, backs[3]);
        li(c, v1, g.read32(c.r[v0].w[0] + 36u));
        g.cycles(3);
        g.write32(object + 12u, c.r[v1].w[0]);
        co_await g.loop(backs[1]);
    }
    c.r[v1].d[0] = g.read16(object + count);
    c.r[v1].d[0] = 0 < c.r[v1].sd[0] ? 1ull : 0ull;
    g.cycles(4);
    if (c.r[v1].d[0] != 0ull) {
        std::uint64_t index = 0ull;
        std::uint64_t offset = 0ull;
        g.cycles(1);
        for (;;) {
            li(c, v0, g.read32(object + table));
            li(c, a0, c.r[v0].w[0] + u32(offset));
            const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + 8u) + 44u);
            g.cycles(6);
            co_await g.invoke(method, backs[5]);
            c.r[v1].d[0] = g.read16(object + count);
            index = word(u32(index) + 1u);
            c.r[v1].d[0] = i64(index) < c.r[v1].sd[0] ? 1ull : 0ull;
            g.cycles(5);
            offset = word(u32(offset) + stride);
            if (c.r[v1].d[0] == 0ull) break;
            co_await g.loop(backs[4]);
        }
        g.cycles(2);
        co_await g.loop(backs[2]);
    }
    g.cycles(7);
    co_return c.r[v0].d[0];
}
// FUN_0038E670: entradas de 464 bytes en +48, cuenta en +72.
Task sm_entries_update_38e670(Guest &g) {
    static constexpr std::uint32_t kBacks[6] = {0x0038E68Cu, 0x0038E698u, 0x0038E6A8u,
                                                0x0038E6BCu, 0x0038E6CCu, 0x0038E6E4u};
    return sm_entries_update(g, 48u, 72u, 464u, kBacks);
}
// FUN_0038EC10: entradas de 464 bytes en +48, cuenta en +72.
Task sm_entries_update_38ec10(Guest &g) {
    static constexpr std::uint32_t kBacks[6] = {0x0038EC2Cu, 0x0038EC38u, 0x0038EC48u,
                                                0x0038EC5Cu, 0x0038EC6Cu, 0x0038EC84u};
    return sm_entries_update(g, 48u, 72u, 464u, kBacks);
}
// FUN_003AB430: entradas de 384 bytes en +36, cuenta en +40.
Task sm_entries_update_3ab430(Guest &g) {
    static constexpr std::uint32_t kBacks[6] = {0x003AB44Cu, 0x003AB458u, 0x003AB468u,
                                                0x003AB47Cu, 0x003AB48Cu, 0x003AB4A4u};
    return sm_entries_update(g, 36u, 40u, 384u, kBacks);
}

// FUN_0038F900: guarda a1, a2, a3 y t0 en +68, +76, +72 y +80, crea un objeto de 848 bytes (text_window_construct_00140A90 con 1),
// lo guarda en +64, lo arma con object_init_fields_and_allocate_slots_00142660 y un bloque de 32 bytes en la pila, llama al metodo +180 (tabla +768)
// con la media palabra +76, lo cierra con set_short_at_604_to_6000_00140900 y borra el byte +78.
Task cell_object_setup_38f900(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = u32(g.arg(0));
    const std::uint32_t frame = c.r[sp].w[0];
    g.write32(object + 68u, c.r[a1].w[0]);
    g.write16(object + 76u, u16(c.r[a2].w[0]));
    g.write32(object + 72u, c.r[a3].w[0]);
    g.write32(object + 80u, c.r[t0].w[0]);
    g.cycles(11);
    li(c, a0, 848u);
    co_await g.invoke(fn::operator_new_00100590, 0x0038F92Cu);
    g.cycles(2);
    const std::uint32_t created = c.r[v0].w[0];
    const std::uint64_t created64 = c.r[v0].d[0];
    if (created64 != 0ull) {
        c.r[a0].d[0] = created64;
        g.cycles(3);
        li(c, a1, 1u);
        co_await g.invoke(fn::text_window_construct_00140A90, 0x0038F940u);
    }
    g.write32(object + 64u, created);
    li(c, v0, f32(448.0f));
    g.write32(frame + 56u, c.r[v0].w[0]);
    li(c, a1, frame + 64u);
    li(c, v0, f32(144.0f));
    g.write32(frame + 48u, 0u);
    g.write32(frame + 60u, c.r[v0].w[0]);
    li(c, v0, 0x4B7F0000u);
    g.write32(frame + 52u, 0u);
    c.r[v0].d[0] |= 65527ull;
    g.write32(frame + 64u, 0u);
    g.write32(frame + 72u, c.r[v0].w[0]);
    li(c, v0, f32(1.0f));
    g.write32(frame + 68u, 0u);
    g.write32(frame + 76u, c.r[v0].w[0]);
    li(c, a0, g.read32(object + 64u));
    li(c, a3, g.read32(object + 68u));
    li(c, t0, g.read32(object + 80u));
    g.cycles(20);
    li(c, a2, frame + 48u);
    co_await g.invoke(fn::object_init_fields_and_allocate_slots_00142660, 0x0038F990u);
    li(c, a0, g.read32(object + 64u));
    const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + 768u) + 180u);
    g.cycles(5);
    c.r[a1].d[0] = g.read16(object + 76u);
    co_await g.invoke(method, 0x0038F9A4u);
    g.cycles(2);
    li(c, a0, g.read32(object + 64u));
    co_await g.invoke(fn::set_short_at_604_to_6000_00140900, 0x0038F9ACu);
    g.write8(object + 78u, 0u);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// Carga en a0 el puntero en +off; si no es nulo deja a1 = 1 y en method su metodo (tabla +table, entrada +slot).
static bool sm_member_method(Guest &g, std::uint32_t object, std::uint32_t off, std::uint32_t table,
                             std::uint32_t slot, std::uint32_t &method) {
    Cpu &c = *g.c;
    li(c, a0, g.read32(object + off));
    g.cycles(4);
    if (c.r[a0].d[0] == 0ull) {
        return false;
    }
    method = g.read32(g.read32(c.r[a0].w[0] + table) + slot);
    g.cycles(4);
    li(c, a1, 1u);
    return true;
}

// FUN_0039D620: libera los miembros +68, +72, +84 y +88 (por sus metodos), +76 con operator_delete_array_00100380 y +80 con
// operator_delete_00100400; deja todos en 0 y borra el byte +64.
Task members_release_0039D620(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = u32(g.arg(0));
    g.cycles(3);
    {
        std::uint32_t member_method = 0u;
        if (sm_member_method(g, object, 68u, 56u, 44u, member_method)) {
            co_await g.invoke(member_method, 0x0039D64Cu);
        }
        g.write32(object + 68u, 0u);
    }
    {
        std::uint32_t member_method = 0u;
        if (sm_member_method(g, object, 72u, 16u, 8u, member_method)) {
            co_await g.invoke(member_method, 0x0039D66Cu);
        }
        g.write32(object + 72u, 0u);
    }
    g.cycles(3);
    li(c, a0, g.read32(object + 76u));
    co_await g.invoke(fn::operator_delete_array_00100380, 0x0039D678u);
    g.write32(object + 76u, 0u);
    g.cycles(3);
    li(c, a0, g.read32(object + 80u));
    co_await g.invoke(fn::operator_delete_00100400, 0x0039D684u);
    g.write32(object + 80u, 0u);
    {
        std::uint32_t member_method = 0u;
        if (sm_member_method(g, object, 84u, 56u, 44u, member_method)) {
            co_await g.invoke(member_method, 0x0039D6A4u);
        }
        g.write32(object + 84u, 0u);
    }
    {
        std::uint32_t member_method = 0u;
        if (sm_member_method(g, object, 88u, 56u, 44u, member_method)) {
            co_await g.invoke(member_method, 0x0039D6C4u);
        }
        g.write32(object + 88u, 0u);
    }
    g.write8(object + 64u, 0u);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_003B6FE0: construye la unidad (task_construct_00136ED0 con 1536), pone las tablas 0x4D0C30, 0x4D0C38 y 0x4D0C44, borra
// los campos +60 a +109, pone +96 y +100 en 0xFFFF y +112 en -1, crea un objeto de 12 bytes (construct_two_zero_words_with_vtable_003ADFF0) en +84
// y le aplica object_table_alloc_zeroed_003ADE80 con 2. Devuelve self.
Task unit_construct_3b6fe0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = u32(self);
    li(c, a1, 1536u);
    g.cycles(7);
    co_await g.invoke(fn::task_construct_00136ED0, 0x003B6FFCu);
    li(c, v0, 0x004D0C30u);
    li(c, v1, 0x004D0C38u);
    g.write32(object + menu_historia_por_pasos::tabla_virtual, c.r[v0].w[0]);
    li(c, a0, 12u);
    g.write32(object + menu_historia_por_pasos::tabla_virtual_2, c.r[v1].w[0]);
    li(c, v0, dato::tv_menu_historia_por_pasos);
    c.r[v1].d[0] = 65535ull;
    g.write32(object + menu_historia_por_pasos::tabla_virtual_3, c.r[v0].w[0]);
    for (std::uint32_t off = 60u; off <= 92u; off += 4u) g.write32(object + off, 0u);
    g.write32(object + 96u, 65535u);
    g.write32(object + 100u, 65535u);
    g.write32(object + 104u, 0u);
    g.write8(object + 108u, 0u);
    g.write8(object + 109u, 0u);
    c.r[v0].d[0] = 0xFFFFFFFFFFFFFFFFull;
    g.write32(object + menu_historia_por_pasos::flujo_voz, 0xFFFFFFFFu);
    g.cycles(29);
    g.write16(object + 116u, 0u);
    co_await g.invoke(fn::operator_new_00100590, 0x003B7070u);
    g.cycles(2);
    const std::uint64_t created = c.r[v0].d[0];
    if (created != 0ull) {
        g.cycles(2);
        c.r[a0].d[0] = created;
        co_await g.invoke(fn::construct_two_zero_words_with_vtable_003ADFF0, 0x003B7080u);
    }
    g.write32(object + menu_historia_por_pasos::conjunto_recursos, u32(created));
    li(c, a0, g.read32(object + menu_historia_por_pasos::conjunto_recursos));
    g.cycles(4);
    li(c, a1, 2u);
    co_await g.invoke(fn::object_table_alloc_zeroed_003ADE80, 0x003B7090u);
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// Cola de los destructores: v0 = media palabra con signo flag; si es positiva deja a0 = self para operator_delete_00100400.
static bool sm_delete_due(Guest &g, std::uint64_t self, std::uint32_t flag) {
    Cpu &c = *g.c;
    c.r[v0].d[0] = u64(i64(i16(flag)));
    g.cycles(4);
    if (c.r[v0].sd[0] <= 0) {
        return false;
    }
    g.cycles(2);
    c.r[a0].d[0] = self;
    return true;
}

// FUN_0038B8A0: destructor; pone las tablas 0x4CFC50/0x4CFC58/0x4CFC64, libera +80 y +84 (operator_delete_array_00100380) y +88 (metodo
// +8 de la tabla +36), llama a file_request_destruct_00154CD0(self + 60, -1) y al destructor base task_destruct_00136DC0.
Task destruct_0038B8A0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = u32(self);
    const std::uint32_t flag = c.r[a1].w[0];
    g.cycles(7);
    if (self != 0ull) {
        li(c, v0, 0x004CFC50u);
        li(c, v1, 0x004CFC58u);
        g.write32(object + cargador_por_estados::tabla_virtual_56, c.r[v0].w[0]);
        g.write32(object + cargador_por_estados::tabla_virtual_20, c.r[v1].w[0]);
        li(c, v0, dato::tv_cargador_por_estados);
        g.write32(object + cargador_por_estados::tabla_virtual_36, c.r[v0].w[0]);
        g.cycles(11);
        li(c, a0, g.read32(object + cargador_por_estados::memoria_archivo));
        co_await g.invoke(fn::operator_delete_array_00100380, 0x0038B8E8u);
        g.write32(object + cargador_por_estados::memoria_archivo, 0u);
        {
            std::uint32_t member_method = 0u;
            if (sm_member_method(g, object, 88u, 36u, 8u, member_method)) {
                co_await g.invoke(member_method, 0x0038B908u);
            }
            g.write32(object + 88u, 0u);
        }
        g.cycles(3);
        li(c, a0, g.read32(object + cargador_por_estados::par_entradas_capitulo));
        co_await g.invoke(fn::operator_delete_array_00100380, 0x0038B914u);
        li(c, a0, object + cargador_por_estados::cargador_archivo);
        c.r[a1].d[0] = 0xFFFFFFFFFFFFFFFFull;
        g.cycles(4);
        g.write32(object + cargador_por_estados::par_entradas_capitulo, 0u);
        co_await g.invoke(fn::file_request_destruct_00154CD0, 0x0038B924u);
        c.r[a0].d[0] = self;
        g.cycles(3);
        c.r[a1].d[0] = 0ull;
        co_await g.invoke(fn::task_destruct_00136DC0, 0x0038B930u);
        if (sm_delete_due(g, self, flag)) {
            co_await g.invoke(fn::operator_delete_00100400, 0x0038B948u);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_0038F9D0: destructor; pone las tablas 0x4CFDA0/0x4CFDA8/0x4CFDB4, libera +60 (metodo +44 de la tabla +56) y
// +64 (metodo +156 de la tabla +768) y llama al destructor base task_destruct_00136DC0.
Task destruct_0038F9D0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = u32(self);
    const std::uint32_t flag = c.r[a1].w[0];
    g.cycles(7);
    if (self != 0ull) {
        li(c, v0, 0x004CFDA0u);
        li(c, v1, 0x004CFDA8u);
        g.write32(object + ventana_mensaje_historia::tabla_virtual, c.r[v0].w[0]);
        g.write32(object + ventana_mensaje_historia::tabla_virtual_2, c.r[v1].w[0]);
        li(c, v0, dato::tv_ventana_mensaje_historia);
        g.write32(object + ventana_mensaje_historia::tabla_virtual_3, c.r[v0].w[0]);
        g.cycles(8);
        {
            std::uint32_t member_method = 0u;
            if (sm_member_method(g, object, 60u, 56u, 44u, member_method)) {
                co_await g.invoke(member_method, 0x0038FA2Cu);
            }
            g.write32(object + ventana_mensaje_historia::ventana, 0u);
        }
        {
            std::uint32_t member_method = 0u;
            if (sm_member_method(g, object, 64u, 768u, 156u, member_method)) {
                co_await g.invoke(member_method, 0x0038FA4Cu);
            }
            g.write32(object + ventana_mensaje_historia::ventana_texto, 0u);
        }
        c.r[a0].d[0] = self;
        c.r[a1].d[0] = 0ull;
        g.cycles(4);
        co_await g.invoke(fn::task_destruct_00136DC0, 0x0038FA5Cu);
        if (sm_delete_due(g, self, flag)) {
            co_await g.invoke(fn::operator_delete_00100400, 0x0038FA74u);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_003A6E30: destructor; pone las tablas 0x4D0670/0x4D0678/0x4D0684, llama a release_all_003A6F00, a delete_if_flag_00223500(self + 240,
// -1) y a file_request_destruct_00154CD0(self + 148, -1), pone las tablas base 0x4D0320/0x4D0328/0x4D0334 y llama a task_destruct_00136DC0.
Task destruct_003A6E30(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = u32(self);
    const std::uint32_t flag = c.r[a1].w[0];
    g.cycles(7);
    if (self != 0ull) {
        li(c, v0, 0x004D0670u);
        li(c, v1, 0x004D0678u);
        g.write32(object + efecto_historia_secuencia::tabla_virtual, c.r[v0].w[0]);
        g.write32(object + efecto_historia_secuencia::tabla_virtual_2, c.r[v1].w[0]);
        li(c, v0, dato::tv_efecto_historia_secuencia);
        g.cycles(10);
        g.write32(object + efecto_historia_secuencia::tabla_virtual_3, c.r[v0].w[0]);
        co_await g.invoke(fn::release_all_003A6F00, 0x003A6E74u);
        li(c, a0, object + efecto_historia_secuencia::animacion_color_final);
        g.cycles(3);
        c.r[a1].d[0] = 0xFFFFFFFFFFFFFFFFull;
        co_await g.invoke(fn::delete_if_flag_00223500, 0x003A6E80u);
        li(c, a0, object + efecto_historia_secuencia::animacion_color);
        g.cycles(3);
        c.r[a1].d[0] = 0xFFFFFFFFFFFFFFFFull;
        co_await g.invoke(fn::file_request_destruct_00154CD0, 0x003A6E8Cu);
        g.cycles(2);
        li(c, v0, dato::tv_unidad_mapa_historia);
        li(c, v1, dato::tv_caja_de_unidad);
        g.write32(object + efecto_historia_secuencia::tabla_virtual, c.r[v0].w[0]);
        c.r[a0].d[0] = self;
        g.write32(object + efecto_historia_secuencia::tabla_virtual_2, c.r[v1].w[0]);
        li(c, v0, dato::tv_unidad_con_caja);
        c.r[a1].d[0] = 0ull;
        g.cycles(12);
        g.write32(object + efecto_historia_secuencia::tabla_virtual_3, c.r[v0].w[0]);
        co_await g.invoke(fn::task_destruct_00136DC0, 0x003A6EC4u);
        if (sm_delete_due(g, self, flag)) {
            co_await g.invoke(fn::operator_delete_00100400, 0x003A6EDCu);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_0039CD50: si match_is_paused_00277CB0(+68) da distinto de 0 pone el paso +0 = 2; si el estado +48 del objeto +68 es 4
// copia sus bytes +64..+66 a +92..+94 y la palabra +68 a +96, llama a copy_39_byte_record_by_fields_0039CE10(self + 100, objeto + 72), copia
// los floats +112..+124 del objeto a +140..+152 y pone el paso +0 = 3. Cada cambio de paso borra +60.
Task step_update_39cd50(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = u32(g.arg(0));
    g.cycles(7);
    li(c, a0, g.read32(object + 68u));
    co_await g.invoke(fn::match_is_paused_00277CB0, 0x0039CD6Cu);
    g.cycles(2);
    if (c.r[v0].d[0] != 0ull) {
        li(c, v1, 2u);
        g.write16(object, 2u);
        g.cycles(4);
        g.write16(object + 60u, 0u);
        co_await g.loop(0x0039CD74u);
    }
    li(c, a2, g.read32(object + 68u));
    li(c, v1, 4u);
    li(c, a0, g.read32(c.r[a2].w[0] + 48u));
    g.cycles(5);
    if (c.r[a0].d[0] == c.r[v1].d[0]) {
        const std::uint32_t source = c.r[a2].w[0];
        const std::uint32_t block = source + 64u;
        c.r[v0].d[0] = g.read8(source + 64u);
        li(c, a0, object + 100u);
        li(c, a1, block + 8u);
        g.write8(object + 92u, u8(c.r[v0].w[0]));
        c.r[v0].d[0] = g.read8(source + 65u);
        g.write8(object + 93u, u8(c.r[v0].w[0]));
        c.r[v0].d[0] = g.read8(source + 66u);
        g.write8(object + 94u, u8(c.r[v0].w[0]));
        li(c, v0, g.read32(source + 68u));
        g.cycles(12);
        g.write32(object + 96u, c.r[v0].w[0]);
        co_await g.invoke(fn::copy_39_byte_record_by_fields_0039CE10, 0x0039CDD0u);
        const std::uint32_t x = g.read32(block + 48u);
        li(c, v1, 3u);
        const std::uint32_t y = g.read32(block + 52u);
        const std::uint32_t z = g.read32(block + 56u);
        c.f[0] = g.read32(block + 60u);
        g.write32(object + 140u, x);
        g.write32(object + 144u, y);
        g.write32(object + 148u, z);
        g.write32(object + 152u, c.f[0]);
        g.write16(object, 3u);
        g.cycles(12);
        g.write16(object + 60u, 0u);
        co_await g.loop(0x0039CD88u);
    }
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_003A7710: destructor; pone las tablas 0x4D06C0/0x4D06C8/0x4D06D4; si el objeto +76 existe le pone la tabla
// 0x4BD310 en +388, llama al metodo +24 (tabla +72) con objeto + 64, borra su byte +384, llama a
// destruct_0014AC40(objeto + 64, -1) y lo libera; luego llama al destructor base task_destruct_00136DC0.
Task destruct_003A7710(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = u32(self);
    const std::uint32_t flag = c.r[a1].w[0];
    g.cycles(8);
    if (self != 0ull) {
        li(c, v0, 0x004D06C0u);
        li(c, v1, 0x004D06C8u);
        g.write32(object + tarea_escena_por_pasos::tabla_virtual_unidad, c.r[v0].w[0]);
        g.write32(object + tarea_escena_por_pasos::tabla_virtual_caja, c.r[v1].w[0]);
        li(c, v0, dato::tv_tarea_escena_por_pasos);
        g.write32(object + tarea_escena_por_pasos::tabla_virtual, c.r[v0].w[0]);
        const std::uint64_t owned = word(g.read32(object + tarea_escena_por_pasos::fundido_pantalla));
        const std::uint32_t member = u32(owned);
        g.cycles(12);
        if (owned != 0ull) {
            li(c, v0, dato::tv_caja_ventana);
            g.write32(member + 388u, c.r[v0].w[0]);
            const std::uint32_t method = g.read32(g.read32(member + 72u) + 24u);
            g.cycles(7);
            li(c, a0, member + 64u);
            co_await g.invoke(method, 0x003A777Cu);
            li(c, a0, member + 64u);
            c.r[a1].d[0] = 0xFFFFFFFFFFFFFFFFull;
            g.cycles(4);
            g.write8(member + 384u, 0u);
            co_await g.invoke(fn::destruct_0014AC40, 0x003A778Cu);
            g.cycles(2);
            c.r[a0].d[0] = owned;
            co_await g.invoke(fn::operator_delete_00100400, 0x003A7794u);
        }
        c.r[a0].d[0] = self;
        c.r[a1].d[0] = 0ull;
        g.cycles(4);
        g.write32(object + tarea_escena_por_pasos::fundido_pantalla, 0u);
        co_await g.invoke(fn::task_destruct_00136DC0, 0x003A77A4u);
        if (sm_delete_due(g, self, flag)) {
            co_await g.invoke(fn::operator_delete_00100400, 0x003A77BCu);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_003B6CD0: borra +88, libera +72 (metodo +44 de la tabla +56) y +76 (metodo +156 de la tabla +768), libera +68
// y +64 con destroy_new_array_00101F90 (destructores 0x14C0B0 y 0x14D560); si el byte +108 es 0 libera +60 (metodo +8 de la
// tabla +12). Deja en 0 +60, +80 y el byte +108.
Task members_release_003B6CD0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = u32(g.arg(0));
    g.write32(object + 88u, 0u);
    g.cycles(4);
    {
        std::uint32_t member_method = 0u;
        if (sm_member_method(g, object, 72u, 56u, 44u, member_method)) {
            co_await g.invoke(member_method, 0x003B6D00u);
        }
        g.write32(object + 72u, 0u);
    }
    {
        std::uint32_t member_method = 0u;
        if (sm_member_method(g, object, 76u, 768u, 156u, member_method)) {
            co_await g.invoke(member_method, 0x003B6D20u);
        }
        g.write32(object + 76u, 0u);
    }
    li(c, a1, 0x00150000u);
    li(c, a0, g.read32(object + 68u));
    g.cycles(5);
    li(c, a1, 0x0014C0B0u);
    co_await g.invoke(fn::destroy_new_array_00101F90, 0x003B6D34u);
    g.write32(object + 68u, 0u);
    li(c, a1, 0x00150000u);
    li(c, a0, g.read32(object + 64u));
    g.cycles(5);
    li(c, a1, 0x0014D560u);
    co_await g.invoke(fn::destroy_new_array_00101F90, 0x003B6D48u);
    g.write32(object + 64u, 0u);
    c.r[v1].d[0] = g.read8(object + 108u);
    g.cycles(4);
    if (c.r[v1].d[0] == 0ull) {
        li(c, a0, g.read32(object + 60u));
        g.cycles(3);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + 12u) + 8u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(method, 0x003B6D74u);
        }
        g.write32(object + 60u, 0u);
        g.cycles(1);
    }
    g.write32(object + 60u, 0u);
    g.write8(object + 108u, 0u);
    g.write32(object + 80u, 0u);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_003A3890: destructor; pone las tablas 0x4D0580/0x4D0588/0x4D0594, borra +76, +80, +84 y +88, libera +112 con
// destroy_new_array_00101F90 (destructor 0x39FCF0), pone las tablas base 0x4D0320/0x4D0328/0x4D0334 y llama a task_destruct_00136DC0.
Task destruct_003A3890(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = u32(self);
    const std::uint32_t flag = c.r[a1].w[0];
    g.cycles(7);
    if (self != 0ull) {
        li(c, v0, 0x004D0580u);
        li(c, v1, 0x004D0588u);
        li(c, a1, 0x003A0000u);
        g.write32(object + revelado_historia::tabla_virtual, c.r[v0].w[0]);
        g.write32(object + revelado_historia::tabla_virtual_2, c.r[v1].w[0]);
        li(c, v0, dato::tv_revelado_historia);
        g.write32(object + revelado_historia::tabla_virtual_3, c.r[v0].w[0]);
        g.write32(object + 76u, 0u);
        g.write32(object + 80u, 0u);
        g.write32(object + revelado_historia::recurso_movimiento, 0u);
        g.write32(object + 84u, 0u);
        li(c, a0, g.read32(object + revelado_historia::arreglo_modelos_efecto));
        g.cycles(17);
        li(c, a1, 0x0039FCF0u);
        co_await g.invoke(fn::destroy_new_array_00101F90, 0x003A38F0u);
        g.cycles(2);
        g.write32(object + revelado_historia::arreglo_modelos_efecto, 0u);
        li(c, v0, dato::tv_unidad_mapa_historia);
        li(c, v1, dato::tv_caja_de_unidad);
        g.write32(object + revelado_historia::tabla_virtual, c.r[v0].w[0]);
        c.r[a0].d[0] = self;
        g.write32(object + revelado_historia::tabla_virtual_2, c.r[v1].w[0]);
        li(c, v0, dato::tv_unidad_con_caja);
        c.r[a1].d[0] = 0ull;
        g.cycles(12);
        g.write32(object + revelado_historia::tabla_virtual_3, c.r[v0].w[0]);
        co_await g.invoke(fn::task_destruct_00136DC0, 0x003A3928u);
        if (sm_delete_due(g, self, flag)) {
            co_await g.invoke(fn::operator_delete_00100400, 0x003A3940u);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_00376B20: paso de estado segun la media palabra +0: 2 -> story_scene_load_fighter_file_entries_00375E80; 0 -> tutorial_start_match_00376670; 1 -> borra el byte
// +108 y llama a tutorial_update_003759E0; si hay objeto en +68 y el byte +121 es 0, llama a match_check_pause_button_input_00277D20 (si el byte +108 no
// es 0) y a match_is_paused_00277CB0, y si esta devuelve distinto de 0 pone el estado 2 y borra la media palabra +60.
Task state_step_00376B20(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = c.r[a0].w[0];
    li(c, v1, 2u);
    c.r[a1].d[0] = g.read16(object);
    g.cycles(7);
    if (c.r[a1].d[0] != c.r[v1].d[0]) {
        li(c, v1, 1u);
        g.cycles(3);
        if (c.r[a1].d[0] != c.r[v1].d[0]) {
            g.cycles(2);
            if (c.r[a1].d[0] != 0ull) {
                g.cycles(5);
                co_return c.r[v0].d[0];
            }
            g.cycles(2);
            co_await g.invoke(fn::tutorial_start_match_00376670, 0x00376B60u);
            g.cycles(2);
        } else {
            g.cycles(2);
            g.write8(object + tutorial::leccion_en_curso, 0u);
            co_await g.invoke(fn::tutorial_update_003759E0, 0x00376B70u);
            li(c, a0, g.read32(object + tutorial::partida));
            g.cycles(3);
            if (c.r[a0].d[0] != 0ull) {
                c.r[v1].d[0] = g.read8(object + tutorial::cierre_directo);
                g.cycles(3);
                if (c.r[v1].d[0] == 0ull) {
                    c.r[v0].d[0] = g.read8(object + tutorial::leccion_en_curso);
                    g.cycles(3);
                    if (c.r[v0].d[0] != 0ull) {
                        g.cycles(2);
                        co_await g.invoke(fn::match_check_pause_button_input_00277D20, 0x00376B9Cu);
                    }
                    g.cycles(2);
                    li(c, a0, g.read32(object + tutorial::partida));
                    co_await g.invoke(fn::match_is_paused_00277CB0, 0x00376BA4u);
                    g.cycles(2);
                    if (c.r[v0].d[0] != 0ull) {
                        li(c, v1, 2u);
                        g.write16(object, 2u);
                        g.cycles(4);
                        g.write16(object + tutorial::paso, 0u);
                    }
                }
            }
        }
    } else {
        g.cycles(2);
        co_await g.invoke(fn::story_scene_load_fighter_file_entries_00375E80, 0x00376BC4u);
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_0038A080: destructor; pone las tablas 0x4CFA50/0x4CFA58/0x4CFA64, libera +60 (metodo +156 de la tabla +768)
// y +96 (metodo +44 de la tabla +56), borra +64, llama a file_request_destruct_00154CD0(+76, -1) y a task_destruct_00136DC0(self, 0).
Task destruct_0038A080(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = u32(self);
    const std::uint32_t flag = c.r[a1].w[0];
    g.cycles(7);
    if (self != 0ull) {
        li(c, v0, 0x004CFA50u);
        li(c, v1, 0x004CFA58u);
        g.write32(object + dialogo_mapa_historia::tabla_virtual_56, c.r[v0].w[0]);
        g.write32(object + dialogo_mapa_historia::tabla_virtual_20, c.r[v1].w[0]);
        li(c, v0, dato::tv_dialogo_mapa_historia);
        g.write32(object + dialogo_mapa_historia::tabla_virtual_36, c.r[v0].w[0]);
        g.cycles(8);
        {
            std::uint32_t member_method = 0u;
            if (sm_member_method(g, object, 60u, 768u, 156u, member_method)) {
                co_await g.invoke(member_method, 0x0038A0DCu);
            }
            g.write32(object + dialogo_mapa_historia::ventana_dialogo, 0u);
        }
        {
            std::uint32_t member_method = 0u;
            if (sm_member_method(g, object, 96u, 56u, 44u, member_method)) {
                co_await g.invoke(member_method, 0x0038A0FCu);
            }
            g.write32(object + 96u, 0u);
        }
        li(c, a0, object + dialogo_mapa_historia::peticion_archivo);
        c.r[a1].d[0] = 0xFFFFFFFFFFFFFFFFull;
        g.cycles(5);
        g.write32(object + 64u, 0u);
        co_await g.invoke(fn::file_request_destruct_00154CD0, 0x0038A110u);
        c.r[a0].d[0] = self;
        g.cycles(3);
        c.r[a1].d[0] = 0ull;
        co_await g.invoke(fn::task_destruct_00136DC0, 0x0038A11Cu);
        if (sm_delete_due(g, self, flag)) {
            co_await g.invoke(fn::operator_delete_00100400, 0x0038A134u);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_0038E420: libera +80 y +84 con operator_delete_array_00100380, +192 (metodo +8 de la tabla +36) y +304 (metodo +44 de la tabla
// +56), limpia y libera el bloque +196 con operator_delete_00100400, y libera +88, +200 y +204 con destroy_new_array_00101F90 (destructores
// 0x38B410, 0x14D560 y 0x14C0B0). Deja todos los miembros en 0.
Task members_release_0038E420(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = c.r[a0].w[0];
    g.cycles(6);
    li(c, a0, g.read32(object + escena_mapa_historia::memoria_archivo));
    co_await g.invoke(fn::operator_delete_array_00100380, 0x0038E438u);
    g.write32(object + escena_mapa_historia::memoria_archivo, 0u);
    {
        std::uint32_t member_method = 0u;
        if (sm_member_method(g, object, 192u, 36u, 8u, member_method)) {
            co_await g.invoke(member_method, 0x0038E458u);
        }
        g.write32(object + escena_mapa_historia::ventana, 0u);
    }
    li(c, a0, g.read32(object + 196u));
    g.cycles(4);
    if (c.r[a0].d[0] != 0ull) {
        const std::uint32_t block = c.r[a0].w[0];
        g.write32(block, 0u);
        g.write32(block + 4u, 0u);
        g.cycles(4);
        g.write32(block + 8u, 0u);
        co_await g.invoke(fn::operator_delete_00100400, 0x0038E478u);
    }
    g.write32(object + 196u, 0u);
    g.cycles(3);
    li(c, a0, g.read32(object + 84u));
    co_await g.invoke(fn::operator_delete_array_00100380, 0x0038E484u);
    g.write32(object + 84u, 0u);
    li(c, a0, g.read32(object + escena_mapa_historia::arreglo_sprites));
    g.cycles(5);
    li(c, a1, 0x0038B410u);
    co_await g.invoke(fn::destroy_new_array_00101F90, 0x0038E498u);
    g.write32(object + escena_mapa_historia::arreglo_sprites, 0u);
    li(c, a0, g.read32(object + 200u));
    g.cycles(5);
    li(c, a1, 0x0014D560u);
    co_await g.invoke(fn::destroy_new_array_00101F90, 0x0038E4ACu);
    g.write32(object + 200u, 0u);
    li(c, a0, g.read32(object + 204u));
    g.cycles(5);
    li(c, a1, 0x0014C0B0u);
    co_await g.invoke(fn::destroy_new_array_00101F90, 0x0038E4C0u);
    g.write32(object + 204u, 0u);
    {
        std::uint32_t member_method = 0u;
        if (sm_member_method(g, object, 304u, 56u, 44u, member_method)) {
            co_await g.invoke(member_method, 0x0038E4E0u);
        }
        g.write32(object + escena_mapa_historia::tarea_anillo, 0u);
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_0034C230: destructor; pone las tablas 0x4CE1E0/0x4CE1E8/0x4CE1F4, llama a story_map_free_003514A0, destruye el arreglo
// +224 (32 elementos de 448 bytes) con destroy_array_00102030 y el destructor 0x2223E0, pone las tablas base
// 0x4C36C0/0x4C36C8/0x4C36D4 y llama a task_destruct_00136DC0(self, 0).
Task destruct_0034C230(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = u32(self);
    const std::uint32_t flag = c.r[a1].w[0];
    g.cycles(7);
    if (self != 0ull) {
        li(c, v0, 0x004CE1E0u);
        li(c, v1, 0x004CE1E8u);
        g.write32(object + modo_historia::tabla_virtual, c.r[v0].w[0]);
        g.write32(object + modo_historia::tabla_virtual_base_comun, c.r[v1].w[0]);
        li(c, v0, dato::tv_modo_historia);
        g.cycles(10);
        g.write32(object + modo_historia::tabla_virtual_hija, c.r[v0].w[0]);
        co_await g.invoke(fn::story_map_free_003514A0, 0x0034C274u);
        li(c, a0, object + modo_historia::participantes);
        g.cycles(3);
        if (c.r[a0].d[0] != 0ull) {
            li(c, a2, 448u);
            li(c, a1, 0x002223E0u);
            g.cycles(5);
            li(c, a3, 32u);
            co_await g.invoke(fn::destroy_array_00102030, 0x0034C2ECu);
            g.cycles(2);
            co_await g.loop(0x0034C280u);
        }
        g.cycles(2);
        li(c, v0, dato::tv_capa_de_pantalla);
        li(c, v1, dato::tv_tarea_con_base_comun);
        g.write32(object + modo_historia::tabla_virtual, c.r[v0].w[0]);
        c.r[a0].d[0] = self;
        g.write32(object + modo_historia::tabla_virtual_base_comun, c.r[v1].w[0]);
        li(c, v0, dato::tv_tarea_hija_de_pantallas);
        c.r[a1].d[0] = 0ull;
        g.cycles(12);
        g.write32(object + modo_historia::tabla_virtual_hija, c.r[v0].w[0]);
        co_await g.invoke(fn::task_destruct_00136DC0, 0x0034C2B8u);
        if (sm_delete_due(g, self, flag)) {
            co_await g.invoke(fn::operator_delete_00100400, 0x0034C2D0u);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_003AA9C0: destructor; pone las tablas 0x4D07B0/0x4D07B8/0x4D07C4, libera +144 (metodo +44 de la tabla +56),
// +148 con operator_delete_array_00100380 y +152 (metodo +156 de la tabla +768), llama a delete_if_flag_00223500(+64, -1) y a
// task_destruct_00136DC0(self, 0).
Task destruct_003AA9C0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = u32(self);
    const std::uint32_t flag = c.r[a1].w[0];
    g.cycles(7);
    if (self != 0ull) {
        li(c, v0, 0x004D07B0u);
        li(c, v1, 0x004D07B8u);
        g.write32(object + menu_con_descripcion::tabla_virtual, c.r[v0].w[0]);
        g.write32(object + menu_con_descripcion::tabla_virtual_2, c.r[v1].w[0]);
        li(c, v0, dato::tv_menu_con_descripcion);
        g.write32(object + menu_con_descripcion::tabla_virtual_3, c.r[v0].w[0]);
        g.cycles(8);
        {
            std::uint32_t member_method = 0u;
            if (sm_member_method(g, object, 144u, 56u, 44u, member_method)) {
                co_await g.invoke(member_method, 0x003AAA1Cu);
            }
            g.write32(object + menu_con_descripcion::lista_opciones, 0u);
        }
        g.cycles(3);
        li(c, a0, g.read32(object + menu_con_descripcion::textos_opciones));
        co_await g.invoke(fn::operator_delete_array_00100380, 0x003AAA28u);
        g.write32(object + menu_con_descripcion::textos_opciones, 0u);
        {
            std::uint32_t member_method = 0u;
            if (sm_member_method(g, object, 152u, 768u, 156u, member_method)) {
                co_await g.invoke(member_method, 0x003AAA48u);
            }
            g.write32(object + menu_con_descripcion::ventana_descripcion, 0u);
        }
        li(c, a0, object + menu_con_descripcion::animacion_color);
        c.r[a1].d[0] = 0xFFFFFFFFFFFFFFFFull;
        g.cycles(4);
        co_await g.invoke(fn::delete_if_flag_00223500, 0x003AAA58u);
        c.r[a0].d[0] = self;
        g.cycles(3);
        c.r[a1].d[0] = 0ull;
        co_await g.invoke(fn::task_destruct_00136DC0, 0x003AAA64u);
        if (sm_delete_due(g, self, flag)) {
            co_await g.invoke(fn::operator_delete_00100400, 0x003AAA7Cu);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_0038A610: destructor; pone las tablas 0x4CFAA0/0x4CFAA8/0x4CFAB4, borra +60, libera +64 (metodo +8 de la
// tabla +60), +68 (metodo +8 de la tabla +8) y +72 con operator_delete_array_00100380, llama a file_request_destruct_00154CD0(+76, -1) y a
// task_destruct_00136DC0(self, 0).
Task destruct_0038A610(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = u32(self);
    const std::uint32_t flag = c.r[a1].w[0];
    g.cycles(7);
    if (self != 0ull) {
        li(c, v0, 0x004CFAA0u);
        li(c, v1, 0x004CFAA8u);
        g.write32(object + aviso_emergente_historia::tabla_virtual_56, c.r[v0].w[0]);
        g.write32(object + aviso_emergente_historia::tabla_virtual_20, c.r[v1].w[0]);
        li(c, v0, dato::tv_aviso_emergente_historia);
        g.write32(object + aviso_emergente_historia::tabla_virtual_36, c.r[v0].w[0]);
        g.write32(object + 60u, 0u);
        g.cycles(9);
        {
            std::uint32_t member_method = 0u;
            if (sm_member_method(g, object, 64u, 60u, 8u, member_method)) {
                co_await g.invoke(member_method, 0x0038A670u);
            }
            g.write32(object + 64u, 0u);
        }
        {
            std::uint32_t member_method = 0u;
            if (sm_member_method(g, object, 68u, 8u, 8u, member_method)) {
                co_await g.invoke(member_method, 0x0038A690u);
            }
            g.write32(object + aviso_emergente_historia::sprite, 0u);
        }
        g.cycles(3);
        li(c, a0, g.read32(object + aviso_emergente_historia::datos_textura));
        co_await g.invoke(fn::operator_delete_array_00100380, 0x0038A69Cu);
        li(c, a0, object + aviso_emergente_historia::cargador_archivo);
        c.r[a1].d[0] = 0xFFFFFFFFFFFFFFFFull;
        g.cycles(4);
        g.write32(object + aviso_emergente_historia::datos_textura, 0u);
        co_await g.invoke(fn::file_request_destruct_00154CD0, 0x0038A6ACu);
        c.r[a0].d[0] = self;
        g.cycles(3);
        c.r[a1].d[0] = 0ull;
        co_await g.invoke(fn::task_destruct_00136DC0, 0x0038A6B8u);
        if (sm_delete_due(g, self, flag)) {
            co_await g.invoke(fn::operator_delete_00100400, 0x0038A6D0u);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_0039FE90: constructor; si la media palabra con signo a1 no es 0 enlaza la base virtual +992 en +256 con
// construct_object_clear_fields_set_table_0013EF40; llama a model_full_construct_with_motion_slot_001500E0(self, 0) y a construct_00152DE0(+880), borra +976, +984 y +986, pone la tabla
// 0x4BF970 y luego 0x4D03FC en +988, 0x4D0370 en +276, 0x4D03B8 en +432, 0x4D03D8 en +760, 0x4D03F0 en +924 y en
// la base virtual la tabla 0x4D0410 (+16) y su desplazamiento (+20).
Task construct_39fe90(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = u32(self);
    c.r[v0].d[0] = u64(i64(i16(c.r[a1].w[0])));
    g.cycles(9);
    if (c.r[v0].d[0] != 0ull) {
        li(c, a0, object + modelo_efecto_historia::base_virtual);
        g.cycles(3);
        g.write32(object + modelo_efecto_historia::puntero_base_virtual, c.r[a0].w[0]);
        co_await g.invoke(fn::construct_object_clear_fields_set_table_0013EF40, 0x0039FF50u);
        g.cycles(2);
        c.r[a0].d[0] = self;
        co_await g.loop(0x0039FEB8u);
    } else {
        c.r[a0].d[0] = self;
        g.cycles(1);
    }
    g.cycles(2);
    c.r[a1].d[0] = 0ull;
    co_await g.invoke(fn::model_full_construct_with_motion_slot_001500E0, 0x0039FEC0u);
    g.cycles(2);
    li(c, a0, object + 880u);
    co_await g.invoke(fn::construct_00152DE0, 0x0039FEC8u);
    li(c, v1, dato::tv_contenedor_tabla_archivos_escena);
    g.write32(object + modelo_efecto_historia::tabla_virtual_contenedor, c.r[v1].w[0]);
    g.write32(object + 976u, 0u);
    g.write16(object + 984u, 0u);
    li(c, v0, dato::tv_modelo_efecto_historia);
    g.write8(object + 986u, 0u);
    g.write32(object + modelo_efecto_historia::tabla_virtual, c.r[v0].w[0]);
    li(c, t0, g.read32(object + modelo_efecto_historia::puntero_base_virtual));
    li(c, t1, 0x004D0410u);
    li(c, a3, dato::tv_modelo_efecto_historia_en_432);
    li(c, a2, dato::tv_modelo_efecto_historia_en_760);
    li(c, a1, dato::tv_modelo_efecto_historia_en_924);
    li(c, a0, dato::tv_modelo_efecto_historia_en_988);
    li(c, v1, object + modelo_efecto_historia::base_virtual);
    c.r[v0].d[0] = self;
    g.write32(c.r[t0].w[0] + 16u, c.r[t1].w[0]);
    g.write32(object + modelo_efecto_historia::tabla_virtual_parte_1, c.r[a3].w[0]);
    g.write32(object + modelo_efecto_historia::tabla_virtual_parte_2, c.r[a2].w[0]);
    g.write32(object + modelo_efecto_historia::tabla_virtual_parte_3, c.r[a1].w[0]);
    g.write32(object + modelo_efecto_historia::tabla_virtual_contenedor, c.r[a0].w[0]);
    li(c, a0, g.read32(object + modelo_efecto_historia::puntero_base_virtual));
    li(c, v1, c.r[v1].w[0] - c.r[a0].w[0]);
    g.cycles(31);
    g.write32(c.r[a0].w[0] + 20u, c.r[v1].w[0]);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_003B39E0: destructor; pone las tablas 0x4D0B20/0x4D0B28/0x4D0B34, libera +148 (metodo +44 de la tabla +56),
// +152 con operator_delete_array_00100380 y +156 (metodo +156 de la tabla +768), borra +144, llama a delete_if_flag_00223500(+64, -1) y a
// task_destruct_00136DC0(self, 0).
Task destruct_003B39E0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = u32(self);
    const std::uint32_t flag = c.r[a1].w[0];
    g.cycles(7);
    if (self != 0ull) {
        li(c, v0, 0x004D0B20u);
        li(c, v1, 0x004D0B28u);
        g.write32(object + menu_abre_ventana::tabla_virtual, c.r[v0].w[0]);
        g.write32(object + menu_abre_ventana::tabla_virtual_2, c.r[v1].w[0]);
        li(c, v0, dato::tv_menu_abre_ventana);
        g.write32(object + menu_abre_ventana::tabla_virtual_3, c.r[v0].w[0]);
        g.cycles(8);
        {
            std::uint32_t member_method = 0u;
            if (sm_member_method(g, object, 148u, 56u, 44u, member_method)) {
                co_await g.invoke(member_method, 0x003B3A3Cu);
            }
            g.write32(object + menu_abre_ventana::ventana, 0u);
        }
        g.cycles(3);
        li(c, a0, g.read32(object + menu_abre_ventana::arreglo_opciones));
        co_await g.invoke(fn::operator_delete_array_00100380, 0x003B3A48u);
        g.write32(object + menu_abre_ventana::arreglo_opciones, 0u);
        {
            std::uint32_t member_method = 0u;
            if (sm_member_method(g, object, 156u, 768u, 156u, member_method)) {
                co_await g.invoke(member_method, 0x003B3A68u);
            }
            g.write32(object + menu_abre_ventana::ventana_dialogo, 0u);
        }
        li(c, a0, object + menu_abre_ventana::animacion_color);
        c.r[a1].d[0] = 0xFFFFFFFFFFFFFFFFull;
        g.cycles(5);
        g.write32(object + menu_abre_ventana::bloque_estado_mapa, 0u);
        co_await g.invoke(fn::delete_if_flag_00223500, 0x003B3A7Cu);
        c.r[a0].d[0] = self;
        g.cycles(3);
        c.r[a1].d[0] = 0ull;
        co_await g.invoke(fn::task_destruct_00136DC0, 0x003B3A88u);
        if (sm_delete_due(g, self, flag)) {
            co_await g.invoke(fn::operator_delete_00100400, 0x003B3AA0u);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_0038FFD0: destructor; pone las tablas 0x4CFDF0/0x4CFDF8/0x4CFE04, libera +60 (metodo +156 de la tabla +768) y
// +64 (metodo +44 de la tabla +56), borra +68 y +72, libera +80 con operator_delete_array_00100380 y llama a task_destruct_00136DC0.
Task destruct_0038FFD0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = u32(self);
    const std::uint32_t flag = c.r[a1].w[0];
    g.cycles(7);
    if (self != 0ull) {
        li(c, v0, 0x004CFDF0u);
        li(c, v1, 0x004CFDF8u);
        g.write32(object + escena_historia_dialogo::tabla_virtual, c.r[v0].w[0]);
        g.write32(object + escena_historia_dialogo::tabla_virtual_2, c.r[v1].w[0]);
        li(c, v0, dato::tv_escena_historia_dialogo);
        g.write32(object + escena_historia_dialogo::tabla_virtual_3, c.r[v0].w[0]);
        g.cycles(8);
        {
            std::uint32_t member_method = 0u;
            if (sm_member_method(g, object, 60u, 768u, 156u, member_method)) {
                co_await g.invoke(member_method, 0x0039002Cu);
            }
            g.write32(object + escena_historia_dialogo::ventana, 0u);
        }
        {
            std::uint32_t member_method = 0u;
            if (sm_member_method(g, object, 64u, 56u, 44u, member_method)) {
                co_await g.invoke(member_method, 0x0039004Cu);
            }
            g.write32(object + escena_historia_dialogo::menu_opciones, 0u);
        }
        g.write32(object + 68u, 0u);
        g.write32(object + 72u, 0u);
        g.cycles(5);
        li(c, a0, g.read32(object + escena_historia_dialogo::textos_opciones));
        co_await g.invoke(fn::operator_delete_array_00100380, 0x00390060u);
        c.r[a0].d[0] = self;
        c.r[a1].d[0] = 0ull;
        g.cycles(4);
        g.write32(object + escena_historia_dialogo::textos_opciones, 0u);
        co_await g.invoke(fn::task_destruct_00136DC0, 0x00390070u);
        if (sm_delete_due(g, self, flag)) {
            co_await g.invoke(fn::operator_delete_00100400, 0x00390088u);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_0039F090: destructor; pone las tablas 0x4D01C0/0x4D01C8/0x4D01D4, libera +60, +64 y +68 (metodo +44 de la
// tabla +56), borra +72 y llama a task_destruct_00136DC0.
Task destruct_0039F090(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = u32(self);
    const std::uint32_t flag = c.r[a1].w[0];
    g.cycles(7);
    if (self != 0ull) {
        li(c, v0, 0x004D01C0u);
        li(c, v1, 0x004D01C8u);
        g.write32(object + escena_historia_fundidos::tabla_virtual, c.r[v0].w[0]);
        g.write32(object + escena_historia_fundidos::tabla_virtual_2, c.r[v1].w[0]);
        li(c, v0, dato::tv_escena_historia_fundidos);
        g.write32(object + escena_historia_fundidos::tabla_virtual_3, c.r[v0].w[0]);
        g.cycles(8);
        {
            std::uint32_t member_method = 0u;
            if (sm_member_method(g, object, 60u, 56u, 44u, member_method)) {
                co_await g.invoke(member_method, 0x0039F0ECu);
            }
            g.write32(object + 60u, 0u);
        }
        g.write32(object + escena_historia_fundidos::entrada_unidad, 0u);
        g.cycles(1);
        {
            std::uint32_t member_method = 0u;
            if (sm_member_method(g, object, 64u, 56u, 44u, member_method)) {
                co_await g.invoke(member_method, 0x0039F110u);
            }
            g.write32(object + 64u, 0u);
        }
        {
            std::uint32_t member_method = 0u;
            if (sm_member_method(g, object, 68u, 56u, 44u, member_method)) {
                co_await g.invoke(member_method, 0x0039F130u);
            }
            g.write32(object + 68u, 0u);
        }
        c.r[a0].d[0] = self;
        c.r[a1].d[0] = 0ull;
        g.cycles(4);
        co_await g.invoke(fn::task_destruct_00136DC0, 0x0039F140u);
        if (sm_delete_due(g, self, flag)) {
            co_await g.invoke(fn::operator_delete_00100400, 0x0039F158u);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_003A8630: destructor; pone las tablas 0x4D0710/0x4D0718/0x4D0724, borra +76 y +80, libera +64, +68 y +72
// (metodo +44 de la tabla +56) y llama a task_destruct_00136DC0.
Task destruct_003A8630(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = u32(self);
    const std::uint32_t flag = c.r[a1].w[0];
    g.cycles(7);
    if (self != 0ull) {
        li(c, v0, 0x004D0710u);
        li(c, v1, 0x004D0718u);
        g.write32(object + menu_crea_ventanas::tabla_virtual, c.r[v0].w[0]);
        g.write32(object + menu_crea_ventanas::tabla_virtual_2, c.r[v1].w[0]);
        li(c, v0, dato::tv_menu_crea_ventanas);
        g.write32(object + menu_crea_ventanas::tabla_virtual_3, c.r[v0].w[0]);
        g.write32(object + menu_crea_ventanas::panel_animado, 0u);
        g.write32(object + menu_crea_ventanas::panel_fijo, 0u);
        g.cycles(10);
        {
            std::uint32_t member_method = 0u;
            if (sm_member_method(g, object, 64u, 56u, 44u, member_method)) {
                co_await g.invoke(member_method, 0x003A8694u);
            }
            g.write32(object + menu_crea_ventanas::ventana_dialogo, 0u);
        }
        {
            std::uint32_t member_method = 0u;
            if (sm_member_method(g, object, 68u, 56u, 44u, member_method)) {
                co_await g.invoke(member_method, 0x003A86B4u);
            }
            g.write32(object + menu_crea_ventanas::cinematica_efectos, 0u);
        }
        {
            std::uint32_t member_method = 0u;
            if (sm_member_method(g, object, 72u, 56u, 44u, member_method)) {
                co_await g.invoke(member_method, 0x003A86D4u);
            }
            g.write32(object + menu_crea_ventanas::ventana_mensaje, 0u);
        }
        c.r[a0].d[0] = self;
        c.r[a1].d[0] = 0ull;
        g.cycles(4);
        co_await g.invoke(fn::task_destruct_00136DC0, 0x003A86E4u);
        if (sm_delete_due(g, self, flag)) {
            co_await g.invoke(fn::operator_delete_00100400, 0x003A86FCu);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_00379F50: destructor; pone las tablas 0x4CEFC0/0x4CEFC8/0x4CEFD4, libera +60 (metodo +44 de la tabla +56) y
// +64, +68 y +72 (metodo +8 de la tabla +176) y llama a task_destruct_00136DC0.
Task destruct_00379F50(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = u32(self);
    const std::uint32_t flag = c.r[a1].w[0];
    g.cycles(7);
    if (self != 0ull) {
        li(c, v0, 0x004CEFC0u);
        li(c, v1, 0x004CEFC8u);
        g.write32(object + tarea_cuatro_unidades::tabla_virtual_unidad, c.r[v0].w[0]);
        g.write32(object + tarea_cuatro_unidades::tabla_virtual_caja, c.r[v1].w[0]);
        li(c, v0, dato::tv_tarea_cuatro_unidades);
        g.write32(object + tarea_cuatro_unidades::tabla_virtual, c.r[v0].w[0]);
        g.cycles(8);
        {
            std::uint32_t member_method = 0u;
            if (sm_member_method(g, object, 60u, 56u, 44u, member_method)) {
                co_await g.invoke(member_method, 0x00379FACu);
            }
            g.write32(object + tarea_cuatro_unidades::tarea_modo_patriarca, 0u);
        }
        {
            std::uint32_t member_method = 0u;
            if (sm_member_method(g, object, 64u, 176u, 8u, member_method)) {
                co_await g.invoke(member_method, 0x00379FCCu);
            }
            g.write32(object + tarea_cuatro_unidades::camara_escena, 0u);
        }
        {
            std::uint32_t member_method = 0u;
            if (sm_member_method(g, object, 68u, 176u, 8u, member_method)) {
                co_await g.invoke(member_method, 0x00379FECu);
            }
            g.write32(object + tarea_cuatro_unidades::vista_camara_a, 0u);
        }
        {
            std::uint32_t member_method = 0u;
            if (sm_member_method(g, object, 72u, 176u, 8u, member_method)) {
                co_await g.invoke(member_method, 0x0037A00Cu);
            }
            g.write32(object + tarea_cuatro_unidades::vista_camara_b, 0u);
        }
        c.r[a0].d[0] = self;
        c.r[a1].d[0] = 0ull;
        g.cycles(4);
        co_await g.invoke(fn::task_destruct_00136DC0, 0x0037A01Cu);
        if (sm_delete_due(g, self, flag)) {
            co_await g.invoke(fn::operator_delete_00100400, 0x0037A034u);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_003AD010: destructor; pone las tablas 0x4D0830/0x4D0838/0x4D0844, libera +64 (destroy_new_array_00101F90 con 0x14D560), +68
// (con 0x14C0B0), +108 (metodo +8 de la tabla +36), +112 (operator_delete_array_00100380), +80 (metodo +8 de la tabla +16) y +84
// (destroy_new_array_00101F90 con 0x38F3E0), y llama a task_destruct_00136DC0.
Task destruct_003AD010(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = u32(self);
    const std::uint32_t flag = c.r[a1].w[0];
    g.cycles(7);
    if (self != 0ull) {
        li(c, v0, 0x004D0830u);
        li(c, v1, 0x004D0838u);
        g.write32(object + seleccion_ranuras_historia::tabla_virtual, c.r[v0].w[0]);
        g.write32(object + seleccion_ranuras_historia::tabla_virtual_2, c.r[v1].w[0]);
        li(c, v0, dato::tv_seleccion_ranuras_historia);
        g.write32(object + seleccion_ranuras_historia::tabla_virtual_3, c.r[v0].w[0]);
        li(c, a0, g.read32(object + seleccion_ranuras_historia::arreglo_texturas));
        li(c, a1, 0x0014D560u);
        g.cycles(13);
        co_await g.invoke(fn::destroy_new_array_00101F90, 0x003AD060u);
        g.write32(object + seleccion_ranuras_historia::arreglo_texturas, 0u);
        li(c, a0, g.read32(object + seleccion_ranuras_historia::arreglo_sprites));
        li(c, a1, 0x0014C0B0u);
        g.cycles(5);
        co_await g.invoke(fn::destroy_new_array_00101F90, 0x003AD074u);
        g.write32(object + seleccion_ranuras_historia::arreglo_sprites, 0u);
        {
            std::uint32_t member_method = 0u;
            if (sm_member_method(g, object, 108u, 36u, 8u, member_method)) {
                co_await g.invoke(member_method, 0x003AD094u);
            }
            g.write32(object + seleccion_ranuras_historia::tarea_hija, 0u);
        }
        g.cycles(3);
        li(c, a0, g.read32(object + 112u));
        co_await g.invoke(fn::operator_delete_array_00100380, 0x003AD0A0u);
        g.write32(object + 112u, 0u);
        {
            std::uint32_t member_method = 0u;
            if (sm_member_method(g, object, 80u, 16u, 8u, member_method)) {
                co_await g.invoke(member_method, 0x003AD0C0u);
            }
            g.write32(object + 80u, 0u);
        }
        li(c, a0, g.read32(object + seleccion_ranuras_historia::arreglo_ranuras));
        li(c, a1, 0x0038F3E0u);
        g.cycles(5);
        co_await g.invoke(fn::destroy_new_array_00101F90, 0x003AD0D4u);
        c.r[a0].d[0] = self;
        c.r[a1].d[0] = 0ull;
        g.cycles(4);
        g.write32(object + seleccion_ranuras_historia::arreglo_ranuras, 0u);
        co_await g.invoke(fn::task_destruct_00136DC0, 0x003AD0E4u);
        if (sm_delete_due(g, self, flag)) {
            co_await g.invoke(fn::operator_delete_00100400, 0x003AD0FCu);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// Destructores de unidades con caja en +112: pone las tablas table/table+8/table+20, borra +76, +80, +84 y +88,
// libera +112 con destroy_new_array_00101F90 (destructor 0x39FCF0) y el miembro member (metodo +44 de la tabla +56); si
// back_reset no es 0 llama a delete_if_flag_00223500(self + 128, -1). Despues pone las tablas base 0x4D0320/0x4D0328/0x4D0334
// y llama a task_destruct_00136DC0.
static Task sm_unit_box_destruct(Guest &g, std::uint32_t table, std::uint32_t member, std::uint32_t back_free,
                                 std::uint32_t back_member, std::uint32_t back_reset, std::uint32_t back_base,
                                 std::uint32_t back_delete) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = u32(self);
    const std::uint32_t flag = c.r[a1].w[0];
    g.cycles(7);
    if (self != 0ull) {
        li(c, v0, table);
        li(c, v1, table + 8u);
        g.write32(object + 56u, c.r[v0].w[0]);
        g.write32(object + 20u, c.r[v1].w[0]);
        li(c, v0, table + 20u);
        g.write32(object + 36u, c.r[v0].w[0]);
        g.write32(object + 76u, 0u);
        g.write32(object + 80u, 0u);
        g.write32(object + 88u, 0u);
        g.write32(object + 84u, 0u);
        li(c, a0, g.read32(object + 112u));
        li(c, a1, 0x0039FCF0u);
        g.cycles(17);
        co_await g.invoke(fn::destroy_new_array_00101F90, back_free);
        g.write32(object + 112u, 0u);
        {
            std::uint32_t member_method = 0u;
            if (sm_member_method(g, object, member, 56u, 44u, member_method)) {
                co_await g.invoke(member_method, back_member);
            }
            g.write32(object + member, 0u);
        }
        if (back_reset != 0u) {
            li(c, a0, object + 128u);
            c.r[a1].d[0] = 0xFFFFFFFFFFFFFFFFull;
            g.cycles(4);
            co_await g.invoke(fn::delete_if_flag_00223500, back_reset);
        }
        li(c, v0, dato::tv_unidad_mapa_historia);
        li(c, v1, dato::tv_caja_de_unidad);
        g.write32(object + 56u, c.r[v0].w[0]);
        c.r[a0].d[0] = self;
        g.write32(object + 20u, c.r[v1].w[0]);
        li(c, v0, dato::tv_unidad_con_caja);
        c.r[a1].d[0] = 0ull;
        g.cycles(14);
        g.write32(object + 36u, c.r[v0].w[0]);
        co_await g.invoke(fn::task_destruct_00136DC0, back_base);
        if (sm_delete_due(g, self, flag)) {
            co_await g.invoke(fn::operator_delete_00100400, back_delete);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}
// FUN_003A1900: tablas 0x4D0490, miembro +132.
Task destruct_003A1900(Guest &g) {
    return sm_unit_box_destruct(g, 0x004D0490u, 132u, 0x003A1960u, 0x003A1980u, 0u, 0x003A19B8u, 0x003A19D0u);
}
// FUN_003A2500: tablas 0x4D04E0, miembro +140.
Task destruct_003A2500(Guest &g) {
    return sm_unit_box_destruct(g, 0x004D04E0u, 140u, 0x003A2560u, 0x003A2580u, 0u, 0x003A25B8u, 0x003A25D0u);
}
// FUN_003A3060: tablas 0x4D0530, miembro +140.
Task destruct_003A3060(Guest &g) {
    return sm_unit_box_destruct(g, 0x004D0530u, 140u, 0x003A30C0u, 0x003A30E0u, 0u, 0x003A3118u, 0x003A3130u);
}
// FUN_003A0B80: tablas 0x4D0440, miembro +212 y delete_if_flag_00223500(self + 128, -1).
Task destruct_003A0B80(Guest &g) {
    return sm_unit_box_destruct(g, 0x004D0440u, 212u, 0x003A0BE0u, 0x003A0C00u, 0x003A0C10u, 0x003A0C48u,
                                0x003A0C60u);
}

// FUN_00376BE0: libera los miembros del tutorial: +68 (metodo +44 de la tabla +56), +72 (metodo +8 de la tabla +16),
// +76 con operator_delete_array_00100380, +80 con operator_delete_00100400, +84 y +88 (metodo +156 de la tabla +768), +92 y +96 (metodo +44 de la
// tabla +56); deja todos en 0 y borra +64.
Task members_release_00376BE0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = u32(g.arg(0));
    g.cycles(3);
    {
        std::uint32_t member_method = 0u;
        if (sm_member_method(g, object, tutorial::partida, 56u, 44u, member_method)) {
            co_await g.invoke(member_method, 0x00376C0Cu);
        }
        g.write32(object + tutorial::partida, 0u);
    }
    {
        std::uint32_t member_method = 0u;
        if (sm_member_method(g, object, 72u, 16u, 8u, member_method)) {
            co_await g.invoke(member_method, 0x00376C2Cu);
        }
        g.write32(object + 72u, 0u);
    }
    g.cycles(3);
    li(c, a0, g.read32(object + 76u));
    co_await g.invoke(fn::operator_delete_array_00100380, 0x00376C38u);
    g.write32(object + 76u, 0u);
    g.cycles(3);
    li(c, a0, g.read32(object + 80u));
    co_await g.invoke(fn::operator_delete_00100400, 0x00376C44u);
    g.write32(object + 80u, 0u);
    {
        std::uint32_t member_method = 0u;
        if (sm_member_method(g, object, tutorial::ventana_texto, ventana_texto::tabla_virtual, 156u, member_method)) {
            co_await g.invoke(member_method, 0x00376C64u);
        }
        g.write32(object + tutorial::ventana_texto, 0u);
    }
    {
        std::uint32_t member_method = 0u;
        if (sm_member_method(g, object, 88u, 768u, 156u, member_method)) {
            co_await g.invoke(member_method, 0x00376C84u);
        }
        g.write32(object + 88u, 0u);
    }
    {
        std::uint32_t member_method = 0u;
        if (sm_member_method(g, object, 92u, 56u, 44u, member_method)) {
            co_await g.invoke(member_method, 0x00376CA4u);
        }
        g.write32(object + 92u, 0u);
    }
    {
        std::uint32_t member_method = 0u;
        if (sm_member_method(g, object, 96u, 56u, 44u, member_method)) {
            co_await g.invoke(member_method, 0x00376CC4u);
        }
        g.write32(object + 96u, 0u);
    }
    g.write32(object + tutorial::participantes, 0u);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_00377150: destructor en tres niveles; en cada uno pone sus tablas (0x4CEE10, 0x4CB7D0 y 0x4CB6E0, con +8 y
// +20) y llama al metodo +180 de la tabla +56; al final llama a task_destruct_00136DC0.
Task destruct_00377150(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = u32(self);
    const std::uint32_t flag = c.r[a1].w[0];
    g.cycles(7);
    if (self != 0ull) {
        static constexpr std::uint32_t kTables[3] = {0x004CEE10u, dato::tv_tarea_control_por_pedidos, dato::tv_tarea_control_luchador};
        static constexpr std::uint32_t kBacks[3] = {0x003771A0u, 0x003771DCu, 0x00377218u};
        for (int level = 0; level < 3; ++level) {
            if (level != 0) {
                g.cycles(2);
            }
            li(c, v0, kTables[level]);
            li(c, v1, kTables[level] + 8u);
            g.write32(object + 56u, c.r[v0].w[0]);
            g.write32(object + 20u, c.r[v1].w[0]);
            li(c, v0, kTables[level] + 20u);
            g.write32(object + 36u, c.r[v0].w[0]);
            const std::uint32_t method = g.read32(g.read32(object + 56u) + 180u);
            g.cycles(13);
            c.r[a0].d[0] = self;
            co_await g.invoke(method, kBacks[level]);
        }
        c.r[a0].d[0] = self;
        g.cycles(3);
        c.r[a1].d[0] = 0ull;
        co_await g.invoke(fn::task_destruct_00136DC0, 0x00377224u);
        if (sm_delete_due(g, self, flag)) {
            co_await g.invoke(fn::operator_delete_00100400, 0x0037723Cu);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_003A70A0: construye la unidad (task_construct_00136ED0 con 1536), pone las tablas 0x4D0670/0x4D0678/0x4D0684 (antes las
// base 0x4D0320/0x4D0328/0x4D0334), borra campos entre +60 y +112 (no +92) con +108 = 1.0, inicia self + 148 (file_request_construct_00154D40) y
// self + 240 (color_animation_reset_00223550) y borra +124 a +220. Devuelve self.
Task unit_construct_3a70a0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = u32(self);
    li(c, a1, 1536u);
    g.cycles(6);
    co_await g.invoke(fn::task_construct_00136ED0, 0x003A70B8u);
    li(c, v0, dato::tv_unidad_mapa_historia);
    li(c, v1, dato::tv_caja_de_unidad);
    g.write32(object + efecto_historia_secuencia::tabla_virtual, c.r[v0].w[0]);
    g.write32(object + efecto_historia_secuencia::tabla_virtual_2, c.r[v1].w[0]);
    li(c, v0, dato::tv_unidad_con_caja);
    g.write32(object + efecto_historia_secuencia::tabla_virtual_3, c.r[v0].w[0]);
    g.write8(object + 60u, 0u);
    g.write8(object + efecto_historia_secuencia::inicio_hecho, 0u);
    g.write32(object + 64u, 0u);
    g.write32(object + 68u, 0u);
    g.write16(object + 72u, 0u);
    li(c, a2, 0x004D0670u);
    li(c, a1, 0x004D0678u);
    li(c, v1, dato::tv_efecto_historia_secuencia);
    li(c, v0, f32(1.0f));
    li(c, a0, object + efecto_historia_secuencia::animacion_color);
    g.write32(object + efecto_historia_secuencia::tabla_virtual, c.r[a2].w[0]);
    g.write32(object + efecto_historia_secuencia::tabla_virtual_2, c.r[a1].w[0]);
    g.write32(object + efecto_historia_secuencia::tabla_virtual_3, c.r[v1].w[0]);
    for (const std::uint32_t off : {76u, 80u, 84u, 88u, 96u, 100u, 104u}) {
        g.write32(object + off, 0u);
    }
    g.write32(object + 108u, c.r[v0].w[0]);
    g.cycles(35);
    g.write32(object + efecto_historia_secuencia::arreglo_modelos_efecto, 0u);
    co_await g.invoke(fn::file_request_construct_00154D40, 0x003A7144u);
    for (const std::uint32_t off : {172u, 176u, 180u, 192u, 204u, 208u}) {
        g.write32(object + off, 0u);
    }
    li(c, a0, object + efecto_historia_secuencia::animacion_color_final);
    g.cycles(8);
    co_await g.invoke(fn::color_animation_reset_00223550, 0x003A7164u);
    for (const std::uint32_t off : {124u, 128u, 132u, 136u, 140u, 196u, 184u, 200u, 188u, 216u, 220u}) {
        g.write32(object + off, 0u);
    }
    c.r[v0].d[0] = self;
    g.cycles(16);
    co_return c.r[v0].d[0];
}

// FUN_00397060: construye la unidad (task_construct_00136ED0 con 1536), pone las tablas 0x4CFEB0/0x4CFEB8/0x4CFEC4, borra campos entre +60
// y +96 (no +88), inicia el lector apuntado por self + 100 (file_request_construct_00154D40, tabla 0x4BA650), pone las tres matrices de escala +160..+204
// en identidad, inicia self + 208 con sprite_quad_construct_with_vertex_block_0014AD90(1) (tabla 0x4BD310 en +532) y borra el resto; +544 y +548 = -1.
Task unit_construct_397060(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = u32(self);
    li(c, a1, 1536u);
    g.cycles(8);
    co_await g.invoke(fn::task_construct_00136ED0, 0x00397080u);
    const std::uint64_t reader_word = word(object + escena_fundido_voz_camara::peticion_archivo);
    const std::uint32_t reader = u32(reader_word);
    li(c, v0, 0x004CFEB0u);
    li(c, v1, 0x004CFEB8u);
    g.write32(object + escena_fundido_voz_camara::tabla_virtual, c.r[v0].w[0]);
    g.write32(object + escena_fundido_voz_camara::tabla_virtual_2, c.r[v1].w[0]);
    li(c, v0, dato::tv_escena_fundido_voz_camara);
    c.r[a0].d[0] = reader_word;
    g.write32(object + escena_fundido_voz_camara::tabla_virtual_3, c.r[v0].w[0]);
    for (const std::uint32_t off : {60u, 64u, 68u, 72u, 76u, 80u, 84u, 92u, 96u}) {
        g.write32(object + off, 0u);
    }
    g.cycles(21);
    co_await g.invoke(fn::file_request_construct_00154D40, 0x003970D4u);
    const std::uint32_t box = object + escena_fundido_voz_camara::fundido_pantalla;
    li(c, v0, dato::tv_peticion_archivo);
    li(c, v1, dato::tv_caja_ventana);
    g.write32(reader + 16u, c.r[v0].w[0]);
    g.write32(reader + 20u, 0u);
    g.write32(reader + 24u, 0u);
    g.write32(reader + 28u, 0u);
    g.write16(reader + 32u, 0u);
    g.write16(reader + 34u, 0u);
    g.write32(object + escena_fundido_voz_camara::tabla_virtual_caja, c.r[v1].w[0]);
    li(c, v0, f32(1.0f));
    for (std::uint32_t row = 0; row < 3u; ++row) {
        g.write32(object + 160u + row * 16u, 0u);
        g.write32(object + 164u + row * 16u, 0u);
        g.write32(object + 168u + row * 16u, 0u);
        g.write32(object + 172u + row * 16u, c.r[v0].w[0]);
    }
    li(c, a0, box + 64u);
    li(c, a1, 1u);
    g.cycles(28);
    co_await g.invoke(fn::sprite_quad_construct_with_vertex_block_0014AD90, 0x00397144u);
    g.write32(box + 368u, 0u);
    g.write32(box + 372u, 0u);
    g.write32(box + 376u, 0u);
    g.write32(box + 380u, 0u);
    g.write8(box + 384u, 0u);
    c.r[v1].d[0] = 0xFFFFFFFFFFFFFFFFull;
    g.write32(object + escena_fundido_voz_camara::flujo_audio_secundario, c.r[v1].w[0]);
    g.write32(object + escena_fundido_voz_camara::flujo_voz, c.r[v1].w[0]);
    g.write8(object + escena_fundido_voz_camara::recursos_cargados, 0u);
    g.write8(object + 569u, 0u);
    c.r[v0].d[0] = self;
    g.cycles(17);
    co_return c.r[v0].d[0];
}

// FUN_00351770: destructor con tablas 0x004CFEB0/0x004CFEB8/0x004CFEC4: llama a release_members_00396F20(self); si la caja +144
// existe la cierra (tabla 0x004BD310 en +532, metodo +24 de la tabla +216 sobre +208, byte +528 = 0 y
// destruct_0014AC40(+208, -1)); si +100 existe pone la tabla 0x004BA650 en +116 y llama a clear_fields_then_154ca0_00154110(+100) y
// file_request_destruct_00154CD0(+100, 0); despues task_destruct_00136DC0(self, 0) y libera self si la media palabra a1 es positiva.
Task destruct_00351770(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    const std::uint32_t object = u32(self);
    g.cycles(7);
    if (self != 0ull) {
        li(c, v0, 0x004CFEB0u);
        li(c, v1, 0x004CFEB8u);
        g.write32(object + escena_fundido_voz_camara::tabla_virtual, c.r[v0].w[0]);
        g.write32(object + escena_fundido_voz_camara::tabla_virtual_2, c.r[v1].w[0]);
        li(c, v0, dato::tv_escena_fundido_voz_camara);
        g.cycles(10);
        g.write32(object + escena_fundido_voz_camara::tabla_virtual_3, c.r[v0].w[0]);
        co_await g.invoke(fn::release_members_00396F20, 0x003517B4u);
        li(c, v0, object + escena_fundido_voz_camara::fundido_pantalla);
        g.cycles(3);
        if (c.r[v0].d[0] != 0ull) {
            li(c, v0, dato::tv_caja_ventana);
            g.write32(object + escena_fundido_voz_camara::tabla_virtual_caja, c.r[v0].w[0]);
            const std::uint32_t method = g.read32(g.read32(object + escena_fundido_voz_camara::tabla_virtual_miembro) + 24u);
            g.cycles(7);
            li(c, a0, object + escena_fundido_voz_camara::sprites_fundido);
            co_await g.invoke(method, 0x00351814u);
            li(c, a0, object + escena_fundido_voz_camara::sprites_fundido);
            c.r[a1].d[0] = 0xFFFFFFFFFFFFFFFFull;
            g.cycles(4);
            g.write8(object + 528u, 0u);
            co_await g.invoke(fn::destruct_0014AC40, 0x00351824u);
            g.cycles(2);
            li(c, a0, object + escena_fundido_voz_camara::peticion_archivo);
            co_await g.loop(0x003517C4u);
        } else {
            li(c, a0, object + escena_fundido_voz_camara::peticion_archivo);
            g.cycles(1);
        }
        g.cycles(2);
        if (c.r[a0].d[0] != 0ull) {
            li(c, v0, dato::tv_peticion_archivo);
            g.cycles(4);
            g.write32(object + escena_fundido_voz_camara::tabla_virtual_peticion, c.r[v0].w[0]);
            co_await g.invoke(fn::clear_fields_then_154ca0_00154110, 0x0035183Cu);
            li(c, a0, object + escena_fundido_voz_camara::peticion_archivo);
            g.cycles(3);
            c.r[a1].d[0] = 0ull;
            co_await g.invoke(fn::file_request_destruct_00154CD0, 0x00351848u);
            g.cycles(2);
            c.r[a0].d[0] = self;
            co_await g.loop(0x003517D0u);
        } else {
            c.r[a0].d[0] = self;
            g.cycles(1);
        }
        g.cycles(2);
        c.r[a1].d[0] = 0ull;
        co_await g.invoke(fn::task_destruct_00136DC0, 0x003517D8u);
        c.r[v0].d[0] = u64(i64(i16(flags)));
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            c.r[a0].d[0] = self;
            co_await g.invoke(fn::operator_delete_00100400, 0x003517F0u);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_0039FF70: tablas 0x4D0210, miembro +208 y delete_if_flag_00223500(self + 128, -1).
Task destruct_0039FF70(Guest &g) {
    return sm_unit_box_destruct(g, 0x004D0210u, 208u, 0x0039FFD0u, 0x0039FFF0u, 0x003A0000u, 0x003A0038u,
                                0x003A0050u);
}

// FUN_003B9D40: destructor con tablas 0x004D0D20/0x004D0D28/0x004D0D34: destruye +72 y +60 (metodo +44 de la tabla
// +56), +68 (tabla +8) y +64 (metodo +156 de la tabla +768) con a1 = 1, libera +88 con operator_delete_00100400, llama a
// task_destruct_00136DC0(self, 0) y libera self si la media palabra a1 es positiva.
Task destruct_003B9D40(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    const std::uint32_t object = u32(self);
    g.cycles(7);
    if (self != 0ull) {
        li(c, v0, 0x004D0D20u);
        li(c, v1, 0x004D0D28u);
        g.write32(object + escena_panel_dialogo::tabla_virtual, c.r[v0].w[0]);
        g.write32(object + escena_panel_dialogo::tabla_virtual_2, c.r[v1].w[0]);
        li(c, v0, dato::tv_escena_panel_dialogo);
        g.write32(object + escena_panel_dialogo::tabla_virtual_3, c.r[v0].w[0]);
        li(c, a0, g.read32(object + 72u));
        g.cycles(12);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + tarea_base::tabla_virtual_terciaria) + 44u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(method, 0x003B9D9Cu);
        }
        g.write32(object + 72u, 0u);
        li(c, a0, g.read32(object + escena_panel_dialogo::conjunto_recursos));
        g.cycles(4);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + 8u) + 8u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(method, 0x003B9DBCu);
        }
        g.write32(object + escena_panel_dialogo::conjunto_recursos, 0u);
        li(c, a0, g.read32(object + 60u));
        g.cycles(4);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + 56u) + 44u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(method, 0x003B9DDCu);
        }
        g.write32(object + 60u, 0u);
        li(c, a0, g.read32(object + escena_panel_dialogo::ventana_dialogo));
        g.cycles(4);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + ventana_de_dialogo::tabla_virtual) + 156u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(method, 0x003B9DFCu);
        }
        g.write32(object + escena_panel_dialogo::ventana_dialogo, 0u);
        g.cycles(3);
        li(c, a0, g.read32(object + 88u));
        co_await g.invoke(fn::operator_delete_00100400, 0x003B9E08u);
        c.r[a0].d[0] = self;
        c.r[a1].d[0] = 0ull;
        g.cycles(4);
        g.write32(object + 88u, 0u);
        co_await g.invoke(fn::task_destruct_00136DC0, 0x003B9E18u);
        c.r[v0].d[0] = u64(i64(i16(flags)));
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            c.r[a0].d[0] = self;
            co_await g.invoke(fn::operator_delete_00100400, 0x003B9E30u);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_003A4530: destructor con tablas 0x004D05D0/0x004D05D8/0x004D05E4: borra +76/+80/+88/+84, destruye +208 y +128
// (metodo +44 de la tabla +56) con a1 = 1 y libera +112 con destroy_new_array_00101F90; pone las tablas base
// 0x004D0320/0x004D0328/0x004D0334, llama a task_destruct_00136DC0(self, 0) y libera self si la media palabra a1 es positiva.
Task destruct_003A4530(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    const std::uint32_t object = u32(self);
    g.cycles(7);
    if (self != 0ull) {
        li(c, v0, 0x004D05D0u);
        li(c, v1, 0x004D05D8u);
        g.write32(object + efecto_historia_tres_sonidos::tabla_virtual, c.r[v0].w[0]);
        g.write32(object + efecto_historia_tres_sonidos::tabla_virtual_2, c.r[v1].w[0]);
        li(c, v0, dato::tv_efecto_historia_tres_sonidos);
        g.write32(object + efecto_historia_tres_sonidos::tabla_virtual_3, c.r[v0].w[0]);
        g.write32(object + 76u, 0u);
        g.write32(object + 80u, 0u);
        g.write32(object + efecto_historia_tres_sonidos::recurso_movimiento, 0u);
        g.write32(object + efecto_historia_tres_sonidos::recurso_movimiento_alterno, 0u);
        li(c, a0, g.read32(object + efecto_historia_tres_sonidos::primer_hijo));
        g.cycles(16);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + 56u) + 44u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(method, 0x003A459Cu);
        }
        g.write32(object + efecto_historia_tres_sonidos::primer_hijo, 0u);
        li(c, a0, g.read32(object + efecto_historia_tres_sonidos::arreglo_modelos_efecto));
        li(c, a1, 0x0039FCF0u);
        g.cycles(5);
        co_await g.invoke(fn::destroy_new_array_00101F90, 0x003A45B0u);
        g.write32(object + efecto_historia_tres_sonidos::arreglo_modelos_efecto, 0u);
        li(c, a0, g.read32(object + efecto_historia_tres_sonidos::segundo_hijo));
        g.cycles(4);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + 56u) + 44u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(method, 0x003A45D0u);
        }
        g.write32(object + efecto_historia_tres_sonidos::segundo_hijo, 0u);
        li(c, v0, dato::tv_unidad_mapa_historia);
        li(c, v1, dato::tv_caja_de_unidad);
        g.write32(object + efecto_historia_tres_sonidos::tabla_virtual, c.r[v0].w[0]);
        c.r[a0].d[0] = self;
        g.write32(object + efecto_historia_tres_sonidos::tabla_virtual_2, c.r[v1].w[0]);
        li(c, v0, dato::tv_unidad_con_caja);
        c.r[a1].d[0] = 0ull;
        g.cycles(14);
        g.write32(object + efecto_historia_tres_sonidos::tabla_virtual_3, c.r[v0].w[0]);
        co_await g.invoke(fn::task_destruct_00136DC0, 0x003A4608u);
        c.r[v0].d[0] = u64(i64(i16(flags)));
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            c.r[a0].d[0] = self;
            co_await g.invoke(fn::operator_delete_00100400, 0x003A4620u);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_00352450: destructor con tablas 0x004CE230/0x004CE238/0x004CE244: libera +560 (operator_delete_00100400), destruye +556
// (metodo +156 de la tabla +768) con a1 = 1, libera +548 y +552 con operator_delete_array_00100380, llama a texture_destruct_0014D560(+480, -1) y
// sprite_destruct_0014C0B0(+96, -1), cierra +60 (tabla 0x004BA650 en +76, clear_fields_then_154ca0_00154110 y file_request_destruct_00154CD0(+60, 0)), llama a
// task_destruct_00136DC0(self, 0) y libera self si la media palabra a1 es positiva.
Task destruct_00352450(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    const std::uint32_t object = u32(self);
    g.cycles(7);
    if (self != 0ull) {
        li(c, v0, 0x004CE230u);
        li(c, v1, 0x004CE238u);
        g.write32(object + cartel_mapa_historia::tabla_virtual_56, c.r[v0].w[0]);
        g.write32(object + cartel_mapa_historia::tabla_virtual_20, c.r[v1].w[0]);
        li(c, v0, dato::tv_cartel_mapa_historia);
        g.write32(object + cartel_mapa_historia::tabla_virtual_36, c.r[v0].w[0]);
        g.cycles(11);
        li(c, a0, g.read32(object + cartel_mapa_historia::tabla_textos));
        co_await g.invoke(fn::operator_delete_00100400, 0x00352498u);
        g.write32(object + cartel_mapa_historia::tabla_textos, 0u);
        li(c, a0, g.read32(object + cartel_mapa_historia::ventana_texto));
        g.cycles(4);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + 768u) + 156u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(method, 0x003524B8u);
        }
        g.write32(object + cartel_mapa_historia::ventana_texto, 0u);
        g.cycles(3);
        li(c, a0, g.read32(object + cartel_mapa_historia::datos_comprimidos));
        co_await g.invoke(fn::operator_delete_array_00100380, 0x003524C4u);
        g.write32(object + cartel_mapa_historia::datos_comprimidos, 0u);
        g.cycles(3);
        li(c, a0, g.read32(object + cartel_mapa_historia::datos_descomprimidos));
        co_await g.invoke(fn::operator_delete_array_00100380, 0x003524D0u);
        li(c, a0, object + cartel_mapa_historia::textura);
        c.r[a1].d[0] = 0xFFFFFFFFFFFFFFFFull;
        g.cycles(4);
        g.write32(object + cartel_mapa_historia::datos_descomprimidos, 0u);
        co_await g.invoke(fn::texture_destruct_0014D560, 0x003524E0u);
        li(c, a0, object + cartel_mapa_historia::sprite);
        g.cycles(3);
        c.r[a1].d[0] = 0xFFFFFFFFFFFFFFFFull;
        co_await g.invoke(fn::sprite_destruct_0014C0B0, 0x003524ECu);
        li(c, a0, object + cartel_mapa_historia::peticion_archivo);
        g.cycles(3);
        if (c.r[a0].d[0] != 0ull) {
            li(c, v0, dato::tv_peticion_archivo);
            g.cycles(4);
            g.write32(object + cartel_mapa_historia::tabla_virtual_peticion, c.r[v0].w[0]);
            co_await g.invoke(fn::clear_fields_then_154ca0_00154110, 0x00352534u);
            li(c, a0, object + cartel_mapa_historia::peticion_archivo);
            g.cycles(3);
            c.r[a1].d[0] = 0ull;
            co_await g.invoke(fn::file_request_destruct_00154CD0, 0x00352540u);
            g.cycles(2);
            c.r[a0].d[0] = self;
            co_await g.loop(0x003524FCu);
        } else {
            c.r[a0].d[0] = self;
            g.cycles(1);
        }
        g.cycles(2);
        c.r[a1].d[0] = 0ull;
        co_await g.invoke(fn::task_destruct_00136DC0, 0x00352504u);
        c.r[v0].d[0] = u64(i64(i16(flags)));
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            c.r[a0].d[0] = self;
            co_await g.invoke(fn::operator_delete_00100400, 0x0035251Cu);
        }
    }
    g.cycles(2);
    c.r[v0].d[0] = self;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_00398680: si hay objeto en +144 y el byte +153 esta activo, elige la animacion segun la media palabra +112 del
// objeto global gp-28600 y el byte +154 (79 al soltar, 80 al activar); si eligio una, busca su entrada con
// resource_entry_address_00379B50(+68 del global) y la pasa a call_on_entry_00258C90(+144, 0, entrada, 0); despues llama a los metodos +128
// (con self + 80) y +152 (con f12 = +60) de la tabla +56 de +144.
Task anim_select_398680(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t object = u32(self);
    std::uint64_t anim = 0xFFFFFFFFFFFFFFFFull;
    li(c, v1, g.read32(object + menu_seleccion_sprites::ventana));
    g.cycles(8);
    if (c.r[v1].d[0] != 0ull) {
        c.r[v1].d[0] = g.read8(object + menu_seleccion_sprites::animacion_activa);
        g.cycles(3);
        if (c.r[v1].d[0] != 0ull) {
            li(c, v0, g.read32(c.r[gp].w[0] - gp_::puntero_estado_mapa_historia));
            c.r[v0].sd[0] = i16(g.read16(c.r[v0].w[0] + 112u));
            g.cycles(4);
            if (c.r[v0].d[0] == anim) {
                c.r[v1].d[0] = g.read8(object + 154u);
                li(c, v0, 1u);
                g.cycles(4);
                if (c.r[v1].d[0] == c.r[v0].d[0]) {
                    g.write8(object + 154u, 0u);
                    anim = 79ull;
                    g.cycles(2);
                }
            }
            li(c, v1, g.read32(c.r[gp].w[0] - gp_::puntero_estado_mapa_historia));
            c.r[v0].d[0] = 0xFFFFFFFFFFFFFFFFull;
            c.r[v1].sd[0] = i16(g.read16(c.r[v1].w[0] + 112u));
            g.cycles(5);
            if (c.r[v1].d[0] != c.r[v0].d[0]) {
                c.r[v0].d[0] = g.read8(object + 154u);
                g.cycles(3);
                if (c.r[v0].d[0] == 0ull) {
                    li(c, v0, 1u);
                    anim = 80ull;
                    g.write8(object + 154u, 1u);
                    g.cycles(3);
                }
            }
            c.r[v1].d[0] = u64(i64(i16(anim)));
            c.r[v0].d[0] = 0xFFFFFFFFFFFFFFFFull;
            g.cycles(5);
            if (c.r[v1].d[0] != c.r[v0].d[0]) {
                li(c, v0, g.read32(c.r[gp].w[0] - gp_::puntero_estado_mapa_historia));
                g.cycles(3);
                li(c, a0, g.read32(c.r[v0].w[0] + escena_historia::tarea_unidades));
                co_await g.invoke(fn::resource_entry_address_00379B50, 0x00398720u);
                li(c, a0, g.read32(object + menu_seleccion_sprites::ventana));
                c.r[a1].d[0] = 0ull;
                c.r[a3].d[0] = 0ull;
                const std::uint32_t entry = c.r[v0].w[0] + ((u32(anim) & 0xFFFFu) << 1);
                c.r[v1].d[0] = g.read16(entry + 2u);
                li(c, v1, c.r[v1].w[0] << 1);
                g.cycles(10);
                li(c, a2, c.r[v0].w[0] + c.r[v1].w[0]);
                co_await g.invoke(fn::call_on_entry_00258C90, 0x00398748u);
            }
            li(c, a0, g.read32(object + menu_seleccion_sprites::ventana));
            std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + 56u) + 128u);
            g.cycles(5);
            li(c, a1, object + menu_seleccion_sprites::posicion_x);
            co_await g.invoke(method, 0x0039875Cu);
            li(c, a0, g.read32(object + menu_seleccion_sprites::ventana));
            method = g.read32(g.read32(c.r[a0].w[0] + 56u) + 152u);
            g.cycles(5);
            c.f[12] = g.read32(object + menu_seleccion_sprites::opacidad_ventana);
            co_await g.invoke(method, 0x00398770u);
        }
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_00395C70: pide el bloque 1 del indice a1 (media palabra con signo) al lector +60 con find_file_entry_by_id_occurrence_00153E90; si existe
// lo enlaza en +100 (request_bind_header_00153FE0), crea el par de 12 bytes +96 (+100, +76), pide el bloque 2, lo prepara con
// relocate_entry_table_offsets_to_pointers_0025D510, crea el nodo de 104 bytes +92 (construct_0025E240), lo configura con clear_fields_32_34_and_first_target_0025E010, set_word_at_8_0025D9E0(+96),
// menu_create_typed_node_coroutine_0025DD90(bloque 2) y menu_init_node_list_entries_0025DAF0 y llama a task_add_child_00137320(self, primera palabra de +92).
Task load_scene_block_395c70(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t index = u64(i64(i16(g.arg(1))));
    const std::uint32_t object = u32(self);
    li(c, a0, g.read32(object + escena_fundido_voz_camara::archivo_paquete));
    li(c, a1, 1u);
    g.cycles(12);
    c.r[a2].d[0] = index;
    co_await g.invoke(fn::find_file_entry_by_id_occurrence_00153E90, 0x00395CA0u);
    c.r[a1].d[0] = c.r[v0].d[0];
    g.cycles(3);
    if (c.r[a1].d[0] != 0ull) {
        g.cycles(2);
        li(c, a0, object + escena_fundido_voz_camara::peticion_archivo);
        co_await g.invoke(fn::request_bind_header_00153FE0, 0x00395CB4u);
        g.cycles(2);
        li(c, a0, 12u);
        co_await g.invoke(fn::operator_new_00100590, 0x00395CBCu);
        g.cycles(2);
        if (c.r[v0].d[0] != 0ull) {
            g.write32(c.r[v0].w[0], 0u);
            g.write32(c.r[v0].w[0] + 4u, 0u);
            g.cycles(4);
            g.write32(c.r[v0].w[0] + 8u, 0u);
            co_await g.loop(0x00395CC4u);
        }
        g.write32(object + escena_fundido_voz_camara::descriptor_nodo, c.r[v0].w[0]);
        li(c, v1, object + escena_fundido_voz_camara::peticion_archivo);
        li(c, v0, g.read32(object + escena_fundido_voz_camara::descriptor_nodo));
        c.r[a2].d[0] = index;
        g.write32(c.r[v0].w[0], c.r[v1].w[0]);
        li(c, v1, g.read32(object + escena_fundido_voz_camara::buferes_textura));
        li(c, v0, g.read32(object + escena_fundido_voz_camara::descriptor_nodo));
        g.write32(c.r[v0].w[0] + 4u, c.r[v1].w[0]);
        li(c, a0, g.read32(object + escena_fundido_voz_camara::archivo_paquete));
        g.cycles(11);
        li(c, a1, 2u);
        co_await g.invoke(fn::find_file_entry_by_id_occurrence_00153E90, 0x00395CF0u);
        const std::uint64_t block = c.r[v0].d[0];
        g.cycles(3);
        c.r[a0].d[0] = block;
        co_await g.invoke(fn::relocate_entry_table_offsets_to_pointers_0025D510, 0x00395CFCu);
        g.cycles(2);
        li(c, a0, 104u);
        co_await g.invoke(fn::operator_new_00100590, 0x00395D04u);
        g.cycles(2);
        const std::uint64_t node = c.r[v0].d[0];
        if (node != 0ull) {
            c.r[a0].d[0] = node;
            g.cycles(3);
            li(c, a1, 1u);
            co_await g.invoke(fn::construct_0025E240, 0x00395D18u);
        }
        g.write32(object + escena_fundido_voz_camara::nodo_menu, u32(node));
        g.cycles(3);
        li(c, a0, g.read32(object + escena_fundido_voz_camara::nodo_menu));
        co_await g.invoke(fn::clear_fields_32_34_and_first_target_0025E010, 0x00395D24u);
        li(c, a1, g.read32(object + escena_fundido_voz_camara::descriptor_nodo));
        g.cycles(3);
        li(c, a0, g.read32(object + escena_fundido_voz_camara::nodo_menu));
        co_await g.invoke(fn::set_word_at_8_0025D9E0, 0x00395D30u);
        li(c, a0, g.read32(object + escena_fundido_voz_camara::nodo_menu));
        g.cycles(3);
        c.r[a1].d[0] = block;
        co_await g.invoke(fn::menu_create_typed_node_coroutine_0025DD90, 0x00395D3Cu);
        g.cycles(2);
        li(c, a0, g.read32(object + escena_fundido_voz_camara::nodo_menu));
        co_await g.invoke(fn::menu_init_node_list_entries_0025DAF0, 0x00395D44u);
        li(c, a1, g.read32(object + escena_fundido_voz_camara::nodo_menu));
        g.cycles(3);
        if (c.r[a1].d[0] != 0ull) {
            li(c, a1, g.read32(c.r[a1].w[0]));
            g.cycles(1);
        }
        g.cycles(2);
        c.r[a0].d[0] = self;
        co_await g.invoke(fn::task_add_child_00137320, 0x00395D5Cu);
        g.cycles(2);
    } else {
        g.cycles(1);
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_0039C4E0: destructor con tablas 0x004D00B0/0x004D00B8/0x004D00C4: destruye +148 (metodo +8 de la tabla +36) y
// +60 (tabla +16) con a1 = 1, libera +68/+112 (sprite_destruct_0014C0B0), +72/+116 (texture_destruct_0014D560) y +76 (destruct_00149580) con
// destroy_new_array_00101F90, borra +64, llama a delete_if_flag_00223500(self + 160, -1) y task_destruct_00136DC0(self, 0) y libera self si la media
// palabra a1 es positiva.
Task destruct_0039C4E0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    const std::uint32_t object = u32(self);
    g.cycles(7);
    if (self != 0ull) {
        li(c, v0, 0x004D00B0u);
        li(c, v1, 0x004D00B8u);
        g.write32(object + panel_ranuras_historia::tabla_virtual, c.r[v0].w[0]);
        g.write32(object + panel_ranuras_historia::tabla_virtual_2, c.r[v1].w[0]);
        li(c, v0, dato::tv_panel_ranuras_historia);
        g.write32(object + panel_ranuras_historia::tabla_virtual_3, c.r[v0].w[0]);
        li(c, a0, g.read32(object + panel_ranuras_historia::ventana_hija));
        g.cycles(12);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + ventana_nueve_cortes::tabla_virtual) + 8u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(method, 0x0039C53Cu);
        }
        g.write32(object + panel_ranuras_historia::ventana_hija, 0u);
        li(c, a0, g.read32(object + panel_ranuras_historia::sprites_fijos));
        li(c, a1, 0x0014C0B0u);
        g.cycles(5);
        co_await g.invoke(fn::destroy_new_array_00101F90, 0x0039C550u);
        g.write32(object + panel_ranuras_historia::sprites_fijos, 0u);
        li(c, a0, g.read32(object + panel_ranuras_historia::texturas_fijas));
        li(c, a1, 0x0014D560u);
        g.cycles(5);
        co_await g.invoke(fn::destroy_new_array_00101F90, 0x0039C564u);
        g.write32(object + panel_ranuras_historia::texturas_fijas, 0u);
        li(c, a0, g.read32(object + panel_ranuras_historia::sprites_ranuras));
        li(c, a1, 0x0014C0B0u);
        g.cycles(5);
        co_await g.invoke(fn::destroy_new_array_00101F90, 0x0039C578u);
        g.write32(object + panel_ranuras_historia::sprites_ranuras, 0u);
        li(c, a0, g.read32(object + panel_ranuras_historia::texturas_ranuras));
        li(c, a1, 0x0014D560u);
        g.cycles(5);
        co_await g.invoke(fn::destroy_new_array_00101F90, 0x0039C58Cu);
        g.write32(object + panel_ranuras_historia::texturas_ranuras, 0u);
        li(c, a0, g.read32(object + panel_ranuras_historia::arreglo_paneles));
        li(c, a1, 0x00149580u);
        g.cycles(5);
        co_await g.invoke(fn::destroy_new_array_00101F90, 0x0039C5A0u);
        g.write32(object + panel_ranuras_historia::arreglo_paneles, 0u);
        li(c, a0, g.read32(object + panel_ranuras_historia::cuadro_color));
        g.cycles(4);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + sprites_escala_unitaria_2::tabla_virtual) + 8u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(method, 0x0039C5C0u);
        }
        g.write32(object + panel_ranuras_historia::cuadro_color, 0u);
        li(c, a0, object + panel_ranuras_historia::animacion_color);
        c.r[a1].d[0] = 0xFFFFFFFFFFFFFFFFull;
        g.cycles(5);
        g.write32(object + panel_ranuras_historia::datos_panel, 0u);
        co_await g.invoke(fn::delete_if_flag_00223500, 0x0039C5D4u);
        c.r[a0].d[0] = self;
        g.cycles(3);
        c.r[a1].d[0] = 0ull;
        co_await g.invoke(fn::task_destruct_00136DC0, 0x0039C5E0u);
        c.r[v0].d[0] = u64(i64(i16(flags)));
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            c.r[a0].d[0] = self;
            co_await g.invoke(fn::operator_delete_00100400, 0x0039C5F8u);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_00379E10: crea dos objetos de 1424 bytes (camera_view_construct_with_rig_0015E020 con 12288 y 100, 100, 100) en +68 y +72 y uno de 928
// bytes (camera_construct_0015E9E0 con la palabra global gp-28672 y 12288) en +64; los activa con camera_view_toggle_sprite_parts_0015E850(obj, 1) y el byte
// +228 = 1. Al de +64 le pasa la posicion (0, 0, get_screen_width_512_float_003526F0, video_mode_screen_height_003526C0) en enteros con camera_view_create_frame_sprite_0015E640 y borra
// el byte +324 de su bloque +236.
Task create_effects_379e10(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t object = u32(self);
    const std::uint32_t frame = c.r[sp].w[0];
    std::uint64_t block = 0ull;
    li(c, a0, 1424u);
    g.cycles(7);
    co_await g.invoke(fn::operator_new_00100590, 0x00379E2Cu);
    g.cycles(2);
    block = c.r[v0].d[0];
    if (block != 0ull) {
        li(c, a2, 100u);
        c.r[a0].d[0] = block;
        li(c, a1, 12288u);
        c.r[a3].d[0] = c.r[a2].d[0];
        g.cycles(6);
        c.r[t0].d[0] = c.r[a2].d[0];
        co_await g.invoke(fn::camera_view_construct_with_rig_0015E020, 0x00379E4Cu);
    }
    g.write32(object + tarea_cuatro_unidades::vista_camara_a, u32(block));
    li(c, a0, g.read32(object + tarea_cuatro_unidades::vista_camara_a));
    g.cycles(4);
    li(c, a1, 1u);
    co_await g.invoke(fn::camera_view_toggle_sprite_parts_0015E850, 0x00379E5Cu);
    li(c, v0, g.read32(object + tarea_cuatro_unidades::vista_camara_a));
    li(c, v1, 1u);
    li(c, a0, 1424u);
    g.cycles(5);
    g.write8(c.r[v0].w[0] + camara_2::bandera_activa, u8(c.r[v1].w[0]));
    co_await g.invoke(fn::operator_new_00100590, 0x00379E70u);
    g.cycles(2);
    block = c.r[v0].d[0];
    if (block != 0ull) {
        li(c, a2, 100u);
        c.r[a0].d[0] = block;
        li(c, a1, 12288u);
        c.r[a3].d[0] = c.r[a2].d[0];
        g.cycles(6);
        c.r[t0].d[0] = c.r[a2].d[0];
        co_await g.invoke(fn::camera_view_construct_with_rig_0015E020, 0x00379E90u);
    }
    g.write32(object + tarea_cuatro_unidades::vista_camara_b, u32(block));
    li(c, a0, g.read32(object + tarea_cuatro_unidades::vista_camara_b));
    g.cycles(4);
    li(c, a1, 1u);
    co_await g.invoke(fn::camera_view_toggle_sprite_parts_0015E850, 0x00379EA0u);
    li(c, v0, g.read32(object + tarea_cuatro_unidades::vista_camara_b));
    li(c, v1, 1u);
    li(c, a0, 928u);
    g.cycles(5);
    g.write8(c.r[v0].w[0] + camara_2::bandera_activa, u8(c.r[v1].w[0]));
    co_await g.invoke(fn::operator_new_00100590, 0x00379EB4u);
    g.cycles(2);
    block = c.r[v0].d[0];
    if (block != 0ull) {
        li(c, a1, g.read32(c.r[gp].w[0] - gp_::puntero_contexto_grafico));
        c.r[a0].d[0] = block;
        g.cycles(4);
        li(c, a2, 12288u);
        co_await g.invoke(fn::camera_construct_0015E9E0, 0x00379ECCu);
    }
    g.cycles(2);
    g.write32(object + tarea_cuatro_unidades::camara_escena, u32(block));
    co_await g.invoke(fn::video_mode_screen_height_003526C0, 0x00379ED4u);
    c.f[0] = fp::cvt_w_s(c.f[0]);
    const std::uint32_t first = c.f[0];
    g.cycles(4);
    co_await g.invoke(fn::get_screen_width_512_float_003526F0, 0x00379EE4u);
    c.f[0] = fp::cvt_w_s(c.f[0]);
    g.write32(frame + 60u, first);
    g.write32(frame + 48u, 0u);
    g.write32(frame + 52u, 0u);
    li(c, v0, c.f[0]);
    g.write32(frame + 56u, c.r[v0].w[0]);
    li(c, a0, g.read32(object + tarea_cuatro_unidades::camara_escena));
    g.cycles(10);
    li(c, a1, frame + 48u);
    co_await g.invoke(fn::camera_view_create_frame_sprite_0015E640, 0x00379F0Cu);
    li(c, v0, g.read32(object + tarea_cuatro_unidades::camara_escena));
    li(c, v0, g.read32(c.r[v0].w[0] + 236u));
    g.write8(c.r[v0].w[0] + 324u, 0u);
    li(c, a0, g.read32(object + tarea_cuatro_unidades::camara_escena));
    g.cycles(6);
    li(c, a1, 1u);
    co_await g.invoke(fn::camera_view_toggle_sprite_parts_0015E850, 0x00379F24u);
    li(c, v1, g.read32(object + tarea_cuatro_unidades::camara_escena));
    li(c, a0, 1u);
    g.write8(c.r[v1].w[0] + 228u, u8(c.r[a0].w[0]));
    g.cycles(8);
    co_return c.r[v0].d[0];
}

// FUN_0037C460: libera los objetos de +64 y +76 (metodo +44 de la tabla +56), +60 (tabla +12), +68 (tabla +144),
// +72 (tabla +16), +80 (tabla +124), +344 (tabla +8) y +84 (tabla +36), cada uno con a1 = 1, y el bloque +88 con
// operator_delete_array_00100380; borra cada campo.
Task release_objects_37c460(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = u32(g.arg(0));
    struct Slot { std::uint32_t field; std::uint32_t table; std::uint32_t slot; std::uint32_t back; };
    static constexpr Slot first[4] = {
        {64u, 56u, 44u, 0x0037C48Cu}, {60u, 12u, 8u, 0x0037C4ACu},
        {68u, 144u, 8u, 0x0037C4CCu}, {72u, 16u, 8u, 0x0037C4ECu}};
    static constexpr Slot second[4] = {
        {76u, 56u, 44u, 0x0037C518u}, {80u, 124u, 8u, 0x0037C538u},
        {344u, 8u, 8u, 0x0037C558u}, {84u, 36u, 8u, 0x0037C578u}};
    g.cycles(3);
    for (const Slot &s : first) {
        li(c, a0, g.read32(object + s.field));
        g.cycles(4);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + s.table) + s.slot);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(method, s.back);
        }
        g.write32(object + s.field, 0u);
    }
    g.cycles(3);
    li(c, a0, g.read32(object + 88u));
    co_await g.invoke(fn::operator_delete_array_00100380, 0x0037C4F8u);
    g.write32(object + 88u, 0u);
    for (const Slot &s : second) {
        li(c, a0, g.read32(object + s.field));
        g.cycles(4);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + s.table) + s.slot);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(method, s.back);
        }
        g.write32(object + s.field, 0u);
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_00397F70: libera el bloque +60 con operator_delete_array_00100380 y los objetos +64..+92 con el metodo +44 de su tabla +56
// (a1 = 1); borra cada campo.
Task release_objects_397f70(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = u32(g.arg(0));
    static constexpr std::uint32_t backs[8] = {
        0x00397FA8u, 0x00397FC8u, 0x00397FE8u, 0x00398008u, 0x00398028u, 0x00398048u, 0x00398068u, 0x00398088u};
    g.cycles(6);
    li(c, a0, g.read32(object + 60u));
    co_await g.invoke(fn::operator_delete_array_00100380, 0x00397F88u);
    g.write32(object + 60u, 0u);
    for (std::uint32_t i = 0u; i < 8u; ++i) {
        const std::uint32_t field = 64u + i * 4u;
        li(c, a0, g.read32(object + field));
        g.cycles(4);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + 56u) + 44u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(method, backs[i]);
        }
        g.write32(object + field, 0u);
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_00333810: destructor con tablas 0x004CD5C0/0x004CD5C8/0x004CD5D4: libera +84 y +108 (operator_delete_array_00100380), +112
// (operator_delete_00100400), los objetos +100 y +116 (metodo +44 de la tabla +56) y +104 (tabla +16), llama a
// file_request_destruct_00154CD0(self + 64, -1), pone las tablas base 0x004C36C0/0x004C36C8/0x004C36D4, llama a task_destruct_00136DC0(self, 0)
// y libera self si la media palabra a1 es positiva.
Task destruct_00333810(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    const std::uint32_t object = u32(self);
    g.cycles(7);
    if (self != 0ull) {
        li(c, v0, 0x004CD5C0u);
        li(c, v1, 0x004CD5C8u);
        g.write32(object + tarea_con_arreglos::tabla_virtual, c.r[v0].w[0]);
        g.write32(object + tarea_con_arreglos::tabla_virtual_secundaria, c.r[v1].w[0]);
        li(c, v0, dato::tv_tarea_con_arreglos);
        g.write32(object + tarea_con_arreglos::tabla_virtual_terciaria, c.r[v0].w[0]);
        g.cycles(11);
        li(c, a0, g.read32(object + tarea_con_arreglos::bufer_datos_combate));
        co_await g.invoke(fn::operator_delete_array_00100380, 0x00333858u);
        g.write32(object + tarea_con_arreglos::bufer_datos_combate, 0u);
        li(c, a0, g.read32(object + tarea_con_arreglos::partida));
        g.cycles(4);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + partida::tabla_virtual) + 44u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(method, 0x00333878u);
        }
        g.write32(object + tarea_con_arreglos::partida, 0u);
        li(c, a0, g.read32(object + tarea_con_arreglos::peticion_archivo_textos));
        g.cycles(4);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + peticion_archivo::tabla_virtual) + 8u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(method, 0x00333898u);
        }
        g.write32(object + tarea_con_arreglos::peticion_archivo_textos, 0u);
        g.cycles(3);
        li(c, a0, g.read32(object + tarea_con_arreglos::bufer_textos));
        co_await g.invoke(fn::operator_delete_array_00100380, 0x003338A4u);
        g.write32(object + tarea_con_arreglos::bufer_textos, 0u);
        g.cycles(3);
        li(c, a0, g.read32(object + tarea_con_arreglos::envoltorio_textos));
        co_await g.invoke(fn::operator_delete_00100400, 0x003338B0u);
        g.write32(object + tarea_con_arreglos::envoltorio_textos, 0u);
        li(c, a0, g.read32(object + tarea_con_arreglos::menu_opciones));
        g.cycles(4);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + tarea_con_miembro_estado::tabla_virtual_unidad) + 44u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(method, 0x003338D0u);
        }
        li(c, a0, object + tarea_con_arreglos::peticion_archivo_64);
        c.r[a1].d[0] = 0xFFFFFFFFFFFFFFFFull;
        g.cycles(4);
        g.write32(object + tarea_con_arreglos::menu_opciones, 0u);
        co_await g.invoke(fn::file_request_destruct_00154CD0, 0x003338E0u);
        g.cycles(2);
        li(c, v0, dato::tv_capa_de_pantalla);
        li(c, v1, dato::tv_tarea_con_base_comun);
        g.write32(object + tarea_con_arreglos::tabla_virtual, c.r[v0].w[0]);
        c.r[a0].d[0] = self;
        g.write32(object + tarea_con_arreglos::tabla_virtual_secundaria, c.r[v1].w[0]);
        li(c, v0, dato::tv_tarea_hija_de_pantallas);
        c.r[a1].d[0] = 0ull;
        g.cycles(12);
        g.write32(object + tarea_con_arreglos::tabla_virtual_terciaria, c.r[v0].w[0]);
        co_await g.invoke(fn::task_destruct_00136DC0, 0x00333918u);
        c.r[v0].d[0] = u64(i64(i16(flags)));
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            c.r[a0].d[0] = self;
            co_await g.invoke(fn::operator_delete_00100400, 0x00333930u);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_003B8B60: destructor con tablas 0x004D0CD0/0x004D0CD8/0x004D0CE4: destruye +60, +68 y +72 (metodo +44 de la
// tabla +56, a1 = 1), libera +76 (operator_delete_array_00100380) y +80 (operator_delete_00100400); el hijo +64 recibe la tabla 0x004BD310 en
// +388, el metodo +24 de su tabla +72 sobre hijo + 64, borra el byte +384, destruct_0014AC40(hijo + 64, -1) y se libera.
// Termina con task_destruct_00136DC0(self, 0) y libera self si la media palabra a1 es positiva.
Task destruct_003B8B60(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    const std::uint32_t object = u32(self);
    g.cycles(8);
    if (self != 0ull) {
        li(c, v0, 0x004D0CD0u);
        li(c, v1, 0x004D0CD8u);
        g.write32(object + menu_guardar_mapa::tabla_virtual, c.r[v0].w[0]);
        g.write32(object + menu_guardar_mapa::tabla_virtual_2, c.r[v1].w[0]);
        li(c, v0, dato::tv_menu_guardar_mapa);
        g.write32(object + menu_guardar_mapa::tabla_virtual_3, c.r[v0].w[0]);
        li(c, a0, g.read32(object + menu_guardar_mapa::ventana));
        g.cycles(12);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + 56u) + 44u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(method, 0x003B8BC0u);
        }
        g.write32(object + menu_guardar_mapa::ventana, 0u);
        g.cycles(3);
        li(c, a0, g.read32(object + menu_guardar_mapa::textos_opciones));
        co_await g.invoke(fn::operator_delete_array_00100380, 0x003B8BCCu);
        g.write32(object + menu_guardar_mapa::textos_opciones, 0u);
        const std::uint64_t child = word(g.read32(object + menu_guardar_mapa::cuadro_sprite));
        g.cycles(4);
        if (child != 0ull) {
            const std::uint32_t base = u32(child);
            li(c, v0, dato::tv_caja_ventana);
            g.write32(base + 388u, c.r[v0].w[0]);
            const std::uint32_t method = g.read32(g.read32(base + 72u) + 24u);
            g.cycles(7);
            li(c, a0, base + 64u);
            co_await g.invoke(method, 0x003B8BF8u);
            li(c, a0, base + 64u);
            c.r[a1].d[0] = 0xFFFFFFFFFFFFFFFFull;
            g.cycles(4);
            g.write8(base + 384u, 0u);
            co_await g.invoke(fn::destruct_0014AC40, 0x003B8C08u);
            g.cycles(2);
            c.r[a0].d[0] = child;
            co_await g.invoke(fn::operator_delete_00100400, 0x003B8C10u);
        }
        g.write32(object + menu_guardar_mapa::cuadro_sprite, 0u);
        li(c, a0, g.read32(object + 68u));
        g.cycles(4);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + escena_historia_dialogo::tabla_virtual) + 44u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(method, 0x003B8C30u);
        }
        g.write32(object + 68u, 0u);
        li(c, a0, g.read32(object + menu_guardar_mapa::tarea_tarjeta_memoria));
        g.cycles(4);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + 56u) + 44u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(method, 0x003B8C50u);
        }
        g.write32(object + menu_guardar_mapa::tarea_tarjeta_memoria, 0u);
        g.cycles(3);
        li(c, a0, g.read32(object + 80u));
        co_await g.invoke(fn::operator_delete_00100400, 0x003B8C5Cu);
        c.r[a0].d[0] = self;
        c.r[a1].d[0] = 0ull;
        g.cycles(4);
        g.write32(object + 80u, 0u);
        co_await g.invoke(fn::task_destruct_00136DC0, 0x003B8C6Cu);
        c.r[v0].d[0] = u64(i64(i16(flags)));
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            c.r[a0].d[0] = self;
            co_await g.invoke(fn::operator_delete_00100400, 0x003B8C84u);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_00398A60: destructor en cadena: pone las tablas 0x004CFF50/58/64/A0 (+56/+20/+36/+72), luego 0x004C9A00/08/14/50
// y release_parts_00257DF0, luego 0x004C9B30/38/44/80 y release_buffers_00259C30, luego 0x004C9BF0/F8/C04/C40, clear_members_0025AAB0 y
// destruct_0025ACE0(self, 0); libera self si la media palabra a1 es positiva.
Task destruct_00398A60(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    const std::uint32_t object = u32(self);
    struct Tables { std::uint32_t t56; std::uint32_t t20; std::uint32_t t36; std::uint32_t t72; };
    const auto put = [&](const Tables &t) {
        li(c, v1, t.t56);
        li(c, v0, t.t20);
        g.write32(object + tarea_cuatro_tablas::tabla_virtual_unidad, c.r[v1].w[0]);
        g.write32(object + tarea_cuatro_tablas::tabla_virtual_caja, c.r[v0].w[0]);
        li(c, v1, t.t36);
        li(c, v0, t.t72);
        g.write32(object + tarea_cuatro_tablas::tabla_virtual, c.r[v1].w[0]);
        g.write32(object + tarea_cuatro_tablas::tabla_virtual_cuarta, c.r[v0].w[0]);
    };
    g.cycles(7);
    if (self != 0ull) {
        put({0x004CFF50u, 0x004CFF58u, dato::tv_tarea_cuatro_tablas, 0x004CFFA0u});
        g.cycles(13);
        put({0x004C9A00u, 0x004C9A08u, dato::tv_menu_lista_liberable, 0x004C9A50u});
        g.cycles(13);
        co_await g.invoke(fn::release_parts_00257DF0, 0x00398AE4u);
        g.cycles(2);
        c.r[a0].d[0] = self;
        put({0x004C9B30u, 0x004C9B38u, dato::tv_menu_lista_destructible, dato::tv_menu_lista_consulta});
        g.cycles(14);
        co_await g.invoke(fn::release_buffers_00259C30, 0x00398B24u);
        g.cycles(2);
        c.r[a0].d[0] = self;
        put({0x004C9BF0u, 0x004C9BF8u, dato::tv_menu_lista_variante, dato::tv_menu_lista_con_fundido});
        g.cycles(14);
        co_await g.invoke(fn::clear_members_0025AAB0, 0x00398B64u);
        c.r[a0].d[0] = self;
        g.cycles(3);
        c.r[a1].d[0] = 0ull;
        co_await g.invoke(fn::destruct_0025ACE0, 0x00398B70u);
        c.r[v0].d[0] = u64(i64(i16(flags)));
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            c.r[a0].d[0] = self;
            co_await g.invoke(fn::operator_delete_00100400, 0x00398B88u);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// Cadena comun de destructores con tres bases: si self existe pone las tablas propias (t56, t56 + 8, t56 + 20,
// t56 + 80) y despues las de cada base (0x004C9A00, 0x004C9B30, 0x004C9BF0 con los mismos saltos) llamando a
// release_parts_00257DF0, release_buffers_00259C30, clear_members_0025AAB0 y destruct_0025ACE0(self, 0); libera self si la media palabra a1 es positiva.
Task sm_base_chain_destruct(Guest &g, std::uint32_t t56, std::uint32_t back0, std::uint32_t back1,
                            std::uint32_t back2, std::uint32_t back3, std::uint32_t back4) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    const std::uint32_t object = u32(self);
    const auto put = [&](std::uint32_t table) {
        li(c, v1, table);
        li(c, v0, table + 8u);
        g.write32(object + 56u, c.r[v1].w[0]);
        g.write32(object + 20u, c.r[v0].w[0]);
        li(c, v1, table + 20u);
        li(c, v0, table + 80u);
        g.write32(object + 36u, c.r[v1].w[0]);
        g.write32(object + 72u, c.r[v0].w[0]);
    };
    g.cycles(7);
    if (self != 0ull) {
        put(t56);
        g.cycles(13);
        put(0x004C9A00u);
        g.cycles(13);
        co_await g.invoke(fn::release_parts_00257DF0, back0);
        g.cycles(2);
        c.r[a0].d[0] = self;
        put(0x004C9B30u);
        g.cycles(14);
        co_await g.invoke(fn::release_buffers_00259C30, back1);
        g.cycles(2);
        c.r[a0].d[0] = self;
        put(0x004C9BF0u);
        g.cycles(14);
        co_await g.invoke(fn::clear_members_0025AAB0, back2);
        c.r[a0].d[0] = self;
        g.cycles(3);
        c.r[a1].d[0] = 0ull;
        co_await g.invoke(fn::destruct_0025ACE0, back3);
        c.r[v0].d[0] = u64(i64(i16(flags)));
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            c.r[a0].d[0] = self;
            co_await g.invoke(fn::operator_delete_00100400, back4);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_003AAAA0: cadena de destructores con tablas propias 0x004D0260.
Task destruct_003AAAA0(Guest &g) {
    return sm_base_chain_destruct(g, 0x004D0260u, 0x003AAB24u, 0x003AAB64u, 0x003AABA4u, 0x003AABB0u, 0x003AABC8u);
}

// FUN_003B3AC0: cadena de destructores con tablas propias 0x004D0B70.
Task destruct_003B3AC0(Guest &g) {
    return sm_base_chain_destruct(g, 0x004D0B70u, 0x003B3B44u, 0x003B3B84u, 0x003B3BC4u, 0x003B3BD0u, 0x003B3BE8u);
}

// FUN_003AA490: crea la unidad de 976 bytes (operator_new_00100590 y construct_003322B0(unidad, 1)) y la guarda en +152; arma en la
// pila dos bloques de cuatro palabras (constante 0x00479138, 16.0, 0x4B7FFFFF, 1.0 y las dos de 0x00479128) y llama a
// get_entry_pointer_by_remapped_index_0025CB70, resource_entry_address_00379B50, get_child_60_word_144_00379B40 y dialogue_text_window_create_and_layout_00331E70(+152, bloque, bloque, 1, ...); pone 138 en +166/+168,
// llama al metodo +180 de la tabla +768 con +166 y al metodo +372 con la direccion +672 del objeto actual (si
// existe) y deja el byte +170 en 1.
Task create_unit_3aa490(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t frame = c.r[sp].w[0];
    const std::uint32_t object = u32(g.arg(0));
    li(c, v0, 0x00480000u);
    c.f[0] = g.read32(0x00479138u);
    li(c, v1, f32(16.0f));
    g.write32(frame + 84u, c.r[v1].w[0]);
    li(c, v1, 0x4B7F0000u);
    li(c, a0, 976u);
    li(c, v0, f32(1.0f));
    g.write32(frame + 92u, c.r[v0].w[0]);
    g.write32(frame + 80u, c.f[0]);
    c.r[v0].d[0] = c.r[v1].d[0] | 65535ull;  // = 16777215.0f
    g.cycles(18);
    g.write32(frame + 88u, c.r[v0].w[0]);
    co_await g.invoke(fn::operator_new_00100590, 0x003AA4D8u);
    g.cycles(2);
    const std::uint64_t unit = c.r[v0].d[0];
    if (unit != 0ull) {
        c.r[a0].d[0] = unit;
        g.cycles(3);
        li(c, a1, 1u);
        co_await g.invoke(fn::construct_003322B0, 0x003AA4ECu);
    }
    g.write32(object + 152u, u32(unit));
    li(c, v0, g.read32(c.r[gp].w[0] - gp_::puntero_estado_mapa_historia));
    g.cycles(4);
    const std::uint64_t model = word(g.read32(c.r[v0].w[0] + escena_historia::tarea_unidades));
    co_await g.invoke(fn::get_game_001363C0, 0x003AA4FCu);
    li(c, a0, g.read32(c.r[v0].w[0]));
    li(c, v1, f32(1.0f));
    c.r[a1].d[0] = 0ull;
    li(c, v0, 0x00480000u);
    g.write32(frame + 76u, c.r[v1].w[0]);
    const std::uint32_t second = g.read32(dato::posicion_inicial_ventana_x);
    g.write32(frame + 64u, 0u);
    g.write32(frame + 68u, 0u);
    g.write32(frame + 72u, 0u);
    li(c, v0, 0x00480000u);
    c.f[0] = g.read32(dato::posicion_inicial_ventana_y);
    g.write32(frame + 104u, second);
    ld128(align16(frame + 80u), c.r[v0]);
    g.write32(frame + 108u, c.f[0]);
    g.cycles(16);
    st128(align16(frame + 64u), c.r[v0]);
    co_await g.invoke(fn::get_entry_pointer_by_remapped_index_0025CB70, 0x003AA53Cu);
    const std::uint64_t handle = c.r[v0].d[0];
    g.cycles(3);
    c.r[a0].d[0] = model;
    co_await g.invoke(fn::resource_entry_address_00379B50, 0x003AA548u);
    c.r[a0].d[0] = model;
    g.cycles(3);
    const std::uint64_t first = c.r[v0].d[0];
    co_await g.invoke(fn::get_child_60_word_144_00379B40, 0x003AA554u);
    li(c, a0, g.read32(object + 152u));
    c.r[t0].d[0] = handle;
    c.r[t1].d[0] = first;
    c.r[t2].d[0] = c.r[v0].d[0];
    li(c, a1, frame + 64u);
    li(c, a2, frame + 104u);
    g.cycles(8);
    li(c, a3, 1u);
    co_await g.invoke(fn::dialogue_text_window_create_and_layout_00331E70, 0x003AA574u);
    li(c, v0, 138u);
    g.write16(object + 168u, u16(c.r[v0].w[0]));
    g.write16(object + 166u, u16(c.r[v0].w[0]));
    li(c, a0, g.read32(object + 152u));
    const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + 768u) + 180u);
    g.cycles(8);
    c.r[a1].d[0] = g.read16(object + 166u);
    co_await g.invoke(method, 0x003AA594u);
    g.cycles(2);
    co_await g.invoke(fn::get_game_001363C0, 0x003AA59Cu);
    li(c, a1, g.read32(c.r[v0].w[0] + juego::camara_principal));
    g.cycles(3);
    if (c.r[a1].d[0] != 0ull) {
        li(c, a1, c.r[a1].w[0] + camara::gestor_tareas);
        g.cycles(1);
    }
    li(c, a0, g.read32(object + 152u));
    const std::uint32_t attach = g.read32(g.read32(c.r[a0].w[0] + 768u) + 372u);
    g.cycles(5);
    co_await g.invoke(attach, 0x003AA5C0u);
    li(c, v1, 1u);
    g.write8(object + 170u, u8(c.r[v1].w[0]));
    g.cycles(8);
    co_return c.r[v0].d[0];
}

// FUN_00379580: destructor con tablas 0x004CEF70/0x004CEF78/0x004CEF84: suelta los miembros +68, +72, +64 y +220
// (metodo +44 de la tabla +56 con 1), cierra la caja +60 (tabla 0x004BD310 en +388, metodo +24 de la tabla +72 sobre
// +64, byte +384 = 0, destruct_0014AC40(+64, -1) y operator_delete_00100400), borra la palabra gp-28600, llama a
// task_destruct_00136DC0(self, 0) y libera self si la media palabra a1 es positiva.
Task destruct_00379580(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    const std::uint32_t object = u32(self);
    struct Slot { std::uint32_t field; std::uint32_t back; };
    static constexpr Slot rest[3] = {{72u, 0x00379644u}, {64u, 0x00379664u}, {220u, 0x00379684u}};
    g.cycles(8);
    if (self != 0ull) {
        li(c, v0, 0x004CEF70u);
        li(c, v1, 0x004CEF78u);
        g.write32(object + escena_historia::tabla_virtual_56, c.r[v0].w[0]);
        g.write32(object + escena_historia::tabla_virtual_20, c.r[v1].w[0]);
        li(c, v0, dato::tv_escena_historia);
        g.write32(object + escena_historia::tabla_virtual_36, c.r[v0].w[0]);
        li(c, a0, g.read32(object + escena_historia::tarea_unidades));
        g.cycles(12);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + tarea_cuatro_unidades::tabla_virtual_unidad) + 44u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(method, 0x003795E0u);
        }
        g.write32(object + escena_historia::tarea_unidades, 0u);
        const std::uint64_t box = word(g.read32(object + escena_historia::caja_texto));
        const std::uint32_t boxp = u32(box);
        g.cycles(4);
        if (box != 0ull) {
            li(c, v0, dato::tv_caja_ventana);
            g.write32(boxp + 388u, c.r[v0].w[0]);
            const std::uint32_t method = g.read32(g.read32(boxp + 72u) + 24u);
            g.cycles(7);
            li(c, a0, boxp + 64u);
            co_await g.invoke(method, 0x0037960Cu);
            li(c, a0, boxp + 64u);
            c.r[a1].d[0] = 0xFFFFFFFFFFFFFFFFull;
            g.cycles(4);
            g.write8(boxp + 384u, 0u);
            co_await g.invoke(fn::destruct_0014AC40, 0x0037961Cu);
            g.cycles(2);
            c.r[a0].d[0] = box;
            co_await g.invoke(fn::operator_delete_00100400, 0x00379624u);
        }
        g.write32(object + escena_historia::caja_texto, 0u);
        for (const Slot &s : rest) {
            li(c, a0, g.read32(object + s.field));
            g.cycles(4);
            if (c.r[a0].d[0] != 0ull) {
                const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + 56u) + 44u);
                g.cycles(4);
                li(c, a1, 1u);
                co_await g.invoke(method, s.back);
            }
            g.write32(object + s.field, 0u);
        }
        c.r[a0].d[0] = self;
        c.r[a1].d[0] = 0ull;
        g.cycles(5);
        g.write32(c.r[gp].w[0] - gp_::puntero_estado_mapa_historia, 0u);
        co_await g.invoke(fn::task_destruct_00136DC0, 0x00379698u);
        c.r[v0].d[0] = u64(i64(i16(flags)));
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            c.r[a0].d[0] = self;
            co_await g.invoke(fn::operator_delete_00100400, 0x003796B0u);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_00396DD0: borra las medias palabras +562..+566, crea el bloque de 1424 bytes (camera_view_construct_with_rig_0015E020(p, 8192, 16, 128,
// 16)) en +88 con el byte +228 en 1, y el de 36 bytes (file_request_construct_00154D40, tabla 0x004BA650, resto en cero) en +60; segun
// la media palabra gp-28960 pone 39/1.5 o 18/0.75 en +560/+556 y pide el recurso 3205 o 3206 (metodo +12 de la
// tabla +16 de +60); despues copia el nombre (metodo +32 y memory_alloc_from_global_heap_00100270) en +64 y lo pasa al metodo +20.
Task setup_stream_396dd0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = u32(self);
    g.write16(object + escena_fundido_voz_camara::indice_entrada, 0u);
    g.write16(object + escena_fundido_voz_camara::indice_ventana_activa, 0u);
    g.write16(object + 566u, 0u);
    g.cycles(10);
    li(c, a0, 1424u);
    co_await g.invoke(fn::operator_new_00100590, 0x00396DF8u);
    g.cycles(2);
    const std::uint64_t buffer = c.r[v0].d[0];
    if (buffer != 0ull) {
        li(c, a2, 16u);
        c.r[a0].d[0] = buffer;
        li(c, a1, 8192u);
        li(c, a3, 128u);
        g.cycles(6);
        c.r[t0].d[0] = c.r[a2].d[0];
        co_await g.invoke(fn::camera_view_construct_with_rig_0015E020, 0x00396E18u);
    }
    g.write32(object + 88u, u32(buffer));
    li(c, v1, 1u);
    li(c, v0, g.read32(object + 88u));
    li(c, a0, 36u);
    g.cycles(6);
    g.write8(c.r[v0].w[0] + camara_2::bandera_activa, u8(c.r[v1].w[0]));
    co_await g.invoke(fn::operator_new_00100590, 0x00396E30u);
    g.cycles(2);
    const std::uint64_t reader = c.r[v0].d[0];
    const std::uint32_t readerp = u32(reader);
    if (reader != 0ull) {
        g.cycles(2);
        c.r[a0].d[0] = reader;
        co_await g.invoke(fn::file_request_construct_00154D40, 0x00396EE4u);
        li(c, v0, dato::tv_peticion_archivo);
        g.write32(readerp + 16u, c.r[v0].w[0]);
        g.write32(readerp + 20u, 0u);
        g.write32(readerp + 24u, 0u);
        g.write32(readerp + 28u, 0u);
        g.write16(readerp + 32u, 0u);
        g.cycles(9);
        g.write16(readerp + 34u, 0u);
        co_await g.loop(0x00396E38u);
    }
    g.write32(object + escena_fundido_voz_camara::archivo_paquete, readerp);
    c.r[v0].d[0] = g.read16(c.r[gp].w[0] - gp_::idioma_textos);
    g.cycles(4);
    if (c.r[v0].d[0] == 0ull) {
        li(c, v1, 39u);
        li(c, v0, f32(1.5f));
        g.write16(object + escena_fundido_voz_camara::cantidad_entradas, u16(c.r[v1].w[0]));
        g.write32(object + 556u, c.r[v0].w[0]);
        li(c, a0, g.read32(object + escena_fundido_voz_camara::archivo_paquete));
        const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + 16u) + 12u);
        g.cycles(9);
        li(c, a1, 3205u);
        co_await g.invoke(method, 0x00396E6Cu);
        g.cycles(2);
        li(c, a0, g.read32(object + escena_fundido_voz_camara::archivo_paquete));
    } else {
        li(c, v1, 18u);
        li(c, v0, f32(0.75f));
        g.write16(object + escena_fundido_voz_camara::cantidad_entradas, u16(c.r[v1].w[0]));
        g.write32(object + 556u, c.r[v0].w[0]);
        li(c, a0, g.read32(object + escena_fundido_voz_camara::archivo_paquete));
        const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + 16u) + 12u);
        g.cycles(9);
        li(c, a1, 3206u);
        co_await g.invoke(method, 0x00396E98u);
        li(c, a0, g.read32(object + escena_fundido_voz_camara::archivo_paquete));
        g.cycles(1);
    }
    const std::uint32_t name = g.read32(g.read32(c.r[a0].w[0] + 16u) + 32u);
    g.cycles(4);
    co_await g.invoke(name, 0x00396EACu);
    g.cycles(2);
    c.r[a0].d[0] = c.r[v0].d[0];
    co_await g.invoke(fn::memory_alloc_from_global_heap_00100270, 0x00396EB4u);
    g.write32(object + escena_fundido_voz_camara::memoria_archivo, c.r[v0].w[0]);
    c.r[a2].d[0] = 0ull;
    li(c, a0, g.read32(object + escena_fundido_voz_camara::archivo_paquete));
    li(c, a1, g.read32(object + escena_fundido_voz_camara::memoria_archivo));
    const std::uint32_t open = g.read32(g.read32(c.r[a0].w[0] + 16u) + 20u);
    g.cycles(8);
    c.r[a3].d[0] = 0ull;
    co_await g.invoke(open, 0x00396ED4u);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_003B7970: cierra la caja +76 (tabla 0x004BD310 en +388, metodo +24 de la tabla +72 sobre +64, byte +384 = 0,
// destruct_0014AC40(+64, -1) y operator_delete_00100400) y suelta los miembros +80, +68, +84, +116, +64 (owner_destruct_003B9F50 con 1), +72 y
// +60 con el metodo de su tabla y 1; el bloque +108 se limpia (media palabra, palabra +4 y byte +8) y se libera.
Task release_members_003B7970(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = u32(self);
    struct Slot { std::uint32_t field; std::uint32_t table; std::uint32_t slot; std::uint32_t back; };
    static constexpr Slot first[4] = {
        {80u, 176u, 8u, 0x003B79E0u}, {68u, 56u, 44u, 0x003B7A00u},
        {84u, 12u, 8u, 0x003B7A20u}, {116u, 56u, 44u, 0x003B7A40u}};
    static constexpr Slot second[2] = {{72u, 8u, 8u, 0x003B7A70u}, {60u, 56u, 44u, 0x003B7A90u}};
    const std::uint64_t box = word(g.read32(object + 76u));
    const std::uint32_t boxp = u32(box);
    g.cycles(7);
    if (box != 0ull) {
        li(c, v0, dato::tv_caja_ventana);
        g.write32(boxp + 388u, c.r[v0].w[0]);
        const std::uint32_t method = g.read32(g.read32(boxp + 72u) + 24u);
        g.cycles(7);
        li(c, a0, boxp + 64u);
        co_await g.invoke(method, 0x003B79A8u);
        li(c, a0, boxp + 64u);
        c.r[a1].d[0] = 0xFFFFFFFFFFFFFFFFull;
        g.cycles(4);
        g.write8(boxp + 384u, 0u);
        co_await g.invoke(fn::destruct_0014AC40, 0x003B79B8u);
        g.cycles(2);
        c.r[a0].d[0] = box;
        co_await g.invoke(fn::operator_delete_00100400, 0x003B79C0u);
    }
    g.write32(object + 76u, 0u);
    for (const Slot &s : first) {
        li(c, a0, g.read32(object + s.field));
        g.cycles(4);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + s.table) + s.slot);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(method, s.back);
        }
        g.write32(object + s.field, 0u);
    }
    li(c, a0, g.read32(object + 64u));
    g.cycles(4);
    li(c, a1, 1u);
    co_await g.invoke(fn::owner_destruct_003B9F50, 0x003B7A50u);
    g.write32(object + 64u, 0u);
    for (const Slot &s : second) {
        li(c, a0, g.read32(object + s.field));
        g.cycles(4);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + s.table) + s.slot);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(method, s.back);
        }
        g.write32(object + s.field, 0u);
    }
    li(c, a0, g.read32(object + 108u));
    g.cycles(4);
    if (c.r[a0].d[0] != 0ull) {
        const std::uint32_t block = c.r[a0].w[0];
        g.write16(block, 0u);
        g.write32(block + 4u, 0u);
        g.cycles(4);
        g.write8(block + 8u, 0u);
        co_await g.invoke(fn::operator_delete_00100400, 0x003B7AB0u);
    }
    g.write32(object + 108u, 0u);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_00399F50: destructor con tablas 0x004D0060/0x004D0068/0x004D0074: suelta los miembros +60, +164, +168, +172 y
// +176 con el metodo de su tabla y 1, llama a destroy_new_array_00101F90(+184, 0x00399DD0), suelta +180, delete_if_flag_00223500(+80, -1),
// task_destruct_00136DC0(self, 0) y libera self si la media palabra a1 es positiva.
Task destruct_00399F50(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    const std::uint32_t object = u32(self);
    struct Slot { std::uint32_t field; std::uint32_t table; std::uint32_t back; };
    static constexpr Slot slots[5] = {
        {60u, 36u, 0x00399FACu}, {164u, 8u, 0x00399FCCu}, {168u, 60u, 0x00399FECu},
        {172u, 8u, 0x0039A00Cu}, {176u, 60u, 0x0039A02Cu}};
    g.cycles(7);
    if (self != 0ull) {
        li(c, v0, 0x004D0060u);
        li(c, v1, 0x004D0068u);
        g.write32(object + panel_mapa_historia::tabla_virtual, c.r[v0].w[0]);
        g.write32(object + panel_mapa_historia::tabla_virtual_2, c.r[v1].w[0]);
        li(c, v0, dato::tv_panel_mapa_historia);
        g.write32(object + panel_mapa_historia::tabla_virtual_3, c.r[v0].w[0]);
        g.cycles(8);
        for (const Slot &s : slots) {
            li(c, a0, g.read32(object + s.field));
            g.cycles(4);
            if (c.r[a0].d[0] != 0ull) {
                const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + s.table) + 8u);
                g.cycles(4);
                li(c, a1, 1u);
                co_await g.invoke(method, s.back);
            }
            g.write32(object + s.field, 0u);
        }
        li(c, a1, 0x00399DD0u);
        li(c, a0, g.read32(object + panel_mapa_historia::arreglo_entradas));
        g.cycles(5);
        co_await g.invoke(fn::destroy_new_array_00101F90, 0x0039A040u);
        g.write32(object + panel_mapa_historia::arreglo_entradas, 0u);
        li(c, a0, g.read32(object + 180u));
        g.cycles(4);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + 8u) + 8u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(method, 0x0039A060u);
        }
        li(c, a0, object + panel_mapa_historia::animacion_color);
        c.r[a1].d[0] = 0xFFFFFFFFFFFFFFFFull;
        g.cycles(4);
        g.write32(object + 180u, 0u);
        co_await g.invoke(fn::delete_if_flag_00223500, 0x0039A070u);
        c.r[a0].d[0] = self;
        g.cycles(3);
        c.r[a1].d[0] = 0ull;
        co_await g.invoke(fn::task_destruct_00136DC0, 0x0039A07Cu);
        c.r[v0].d[0] = u64(i64(i16(flags)));
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            c.r[a0].d[0] = self;
            co_await g.invoke(fn::operator_delete_00100400, 0x0039A094u);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_0039D4D0: segun el estado (media palabra +0): 1 llama a step_update_0039CD50, 2 a story_map_scene_menu_0039C7F0, otro distinto de 3 a
// combat_setup_match_fighters_and_load_files_0039CEA0; con 3 suelta +68 y +72 (metodo de su tabla con 1), libera +76 (operator_delete_array_00100380) y +80 (operator_delete_00100400),
// suelta +84 y +88 y borra el byte +64; si el byte +65 es cero llama a call_136980_if_set_then_136cf0_00136940(self), si no reinicia el estado
// (+0, +60, +65, +66 en cero y el byte +64 en 1).
Task update_state_39d4d0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = u32(self);
    struct Slot { std::uint32_t field; std::uint32_t table; std::uint32_t slot; std::uint32_t back; };
    static constexpr Slot last[2] = {{84u, 56u, 44u, 0x0039D5A8u}, {88u, 56u, 44u, 0x0039D5C8u}};
    li(c, v0, 3u);
    c.r[v1].d[0] = g.read16(object);
    g.cycles(7);
    if (c.r[v1].d[0] != c.r[v0].d[0]) {
        li(c, v0, 2u);
        g.cycles(3);
        if (c.r[v1].d[0] != c.r[v0].d[0]) {
            li(c, v0, 1u);
            g.cycles(3);
            if (c.r[v1].d[0] != c.r[v0].d[0]) {
                g.cycles(2);
                c.r[a0].d[0] = self;
                co_await g.invoke(fn::combat_setup_match_fighters_and_load_files_0039CEA0, 0x0039D50Cu);
            } else {
                g.cycles(2);
                co_await g.invoke(fn::step_update_0039CD50, 0x0039D51Cu);
            }
        } else {
            g.cycles(2);
            co_await g.invoke(fn::story_map_scene_menu_0039C7F0, 0x0039D52Cu);
        }
        g.cycles(7);
        co_return c.r[v0].d[0];
    }
    li(c, a0, g.read32(object + 68u));
    g.cycles(3);
    if (c.r[a0].d[0] != 0ull) {
        const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + partida::tabla_virtual) + 44u);
        g.cycles(4);
        li(c, a1, 1u);
        co_await g.invoke(method, 0x0039D550u);
    }
    g.write32(object + 68u, 0u);
    li(c, a0, g.read32(object + 72u));
    g.cycles(4);
    if (c.r[a0].d[0] != 0ull) {
        const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + peticion_archivo::tabla_virtual) + 8u);
        g.cycles(4);
        li(c, a1, 1u);
        co_await g.invoke(method, 0x0039D570u);
    }
    g.write32(object + 72u, 0u);
    g.cycles(3);
    li(c, a0, g.read32(object + preparacion_combate::bufer_datos));
    co_await g.invoke(fn::operator_delete_array_00100380, 0x0039D57Cu);
    g.write32(object + preparacion_combate::bufer_datos, 0u);
    g.cycles(3);
    li(c, a0, g.read32(object + 80u));
    co_await g.invoke(fn::operator_delete_00100400, 0x0039D588u);
    g.write32(object + 80u, 0u);
    for (const Slot &s : last) {
        li(c, a0, g.read32(object + s.field));
        g.cycles(4);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + s.table) + s.slot);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(method, s.back);
        }
        g.write32(object + s.field, 0u);
    }
    g.write8(object + 64u, 0u);
    c.r[v1].d[0] = g.read8(object + 65u);
    g.cycles(5);
    if (c.r[v1].d[0] == 0ull) {
        g.cycles(2);
        c.r[a0].d[0] = self;
        co_await g.invoke(fn::call_136980_if_set_then_136cf0_00136940, 0x0039D604u);
        g.cycles(2);
        co_await g.loop(0x0039D5F4u);
        g.cycles(5);
        co_return c.r[v0].d[0];
    }
    g.write16(object, 0u);
    li(c, v1, 1u);
    g.write16(object + preparacion_combate::paso_escena, paso_preparacion::inicia_paso);
    g.write8(object + 65u, 0u);
    g.write16(object + 66u, 0u);
    g.write8(object + 64u, u8(c.r[v1].w[0]));
    g.cycles(11);
    co_return c.r[v0].d[0];
}

// FUN_003B64D0: crea el objeto de 188 bytes (construct_00258030 y tablas 0x004C9830/0x004C9838/0x004C9844/0x004C9880) en
// +72, lo inicia con menu_list_construct_00255B20(obj, a1, 2, 0, 1, a2 & 0xFFFF, 0), llama a su metodo +140, mide el tiempo con el
// metodo +360 de la tabla +768 de +76 y pasa (0, delta / 2, 1004.0, 1.0) al metodo +128; despues get_word_108_112_by_mode_0025A180 (y
// center_window_horizontally_0025C320 si devuelve algo), menu_list_set_cursor_index_00138900(obj + 164, a3 & 0xFFFF) y set_state_2_then_methods_0025A0F0(obj, objeto actual + 672).
Task create_timer_3b64d0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t frame = c.r[sp].w[0];
    const std::uint32_t object = u32(c.r[a0].d[0]);
    const std::uint64_t source = c.r[a1].d[0];
    const std::uint64_t kind = c.r[a2].d[0];
    const std::uint64_t mode = c.r[a3].d[0];
    li(c, a0, 188u);
    g.cycles(14);
    co_await g.invoke(fn::operator_new_00100590, 0x003B6508u);
    g.cycles(2);
    const std::uint64_t unit = c.r[v0].d[0];
    const std::uint32_t unitp = u32(unit);
    if (unit != 0ull) {
        g.cycles(2);
        c.r[a0].d[0] = unit;
        co_await g.invoke(fn::construct_00258030, 0x003B65FCu);
        li(c, v1, 0x004C9830u);
        li(c, v0, dato::tv_tarea_hija_menu_historia);
        g.write32(unitp + 56u, c.r[v1].w[0]);
        g.write32(unitp + 20u, c.r[v0].w[0]);
        li(c, v1, dato::tv_tarea_panel_historia);
        li(c, v0, dato::tv_menu_lista_de_sprites);
        g.write32(unitp + 36u, c.r[v1].w[0]);
        g.cycles(13);
        g.write32(unitp + 72u, c.r[v0].w[0]);
        co_await g.loop(0x003B6510u);
    }
    g.write32(object + 72u, unitp);
    c.r[t1].d[0] = kind & 65535ull;
    li(c, a0, g.read32(object + 72u));
    c.r[a1].d[0] = source;
    li(c, a2, 2u);
    c.r[a3].d[0] = 0ull;
    li(c, t0, 1u);
    g.cycles(9);
    c.r[t2].d[0] = 0ull;
    co_await g.invoke(fn::menu_list_construct_00255B20, 0x003B6534u);
    li(c, a0, g.read32(object + 72u));
    const std::uint32_t start_method = g.read32(g.read32(c.r[a0].w[0] + 56u) + 140u);
    g.cycles(5);
    co_await g.invoke(start_method, 0x003B6548u);
    li(c, a0, g.read32(object + 76u));
    const std::uint32_t clock = g.read32(g.read32(c.r[a0].w[0] + 768u) + 360u);
    g.cycles(5);
    const std::uint32_t before = g.read32(c.r[v0].w[0] + 4u);
    co_await g.invoke(clock, 0x003B655Cu);
    std::uint32_t delta = g.read32(c.r[v0].w[0] + 4u);
    delta = fp::ee::sub(c.fcr31, delta, before);
    li(c, v0, f32(2.0f));
    g.write32(frame + 112u, 0u);
    c.f[0] = c.r[v0].w[0];
    c.f[0] = fp::ee::div(c.fcr31, delta, c.f[0]);
    li(c, v0, 0x447B0000u);
    c.r[v1].d[0] = c.r[v0].d[0] | 16384ull;  // = 1005.0f
    li(c, v0, f32(1.0f));
    g.write32(frame + 120u, c.r[v1].w[0]);
    g.write32(frame + 124u, c.r[v0].w[0]);
    g.write32(frame + 116u, c.f[0]);
    li(c, a0, g.read32(object + 72u));
    const std::uint32_t setup = g.read32(g.read32(c.r[a0].w[0] + 56u) + 128u);
    g.cycles(18);
    li(c, a1, frame + 112u);
    co_await g.invoke(setup, 0x003B65A4u);
    g.cycles(2);
    li(c, a0, g.read32(object + 72u));
    co_await g.invoke(fn::get_word_108_112_by_mode_0025A180, 0x003B65ACu);
    g.cycles(2);
    if (c.r[v0].d[0] != 0ull) {
        g.cycles(2);
        c.r[a0].d[0] = c.r[v0].d[0];
        co_await g.invoke(fn::center_window_horizontally_0025C320, 0x003B65BCu);
    }
    li(c, v0, g.read32(object + 72u));
    c.r[a1].d[0] = mode & 65535ull;
    g.cycles(4);
    li(c, a0, c.r[v0].w[0] + 164u);
    co_await g.invoke(fn::menu_list_set_cursor_index_00138900, 0x003B65CCu);
    g.cycles(2);
    co_await g.invoke(fn::get_game_001363C0, 0x003B65D4u);
    li(c, a1, g.read32(c.r[v0].w[0] + juego::camara_principal));
    g.cycles(3);
    if (c.r[a1].d[0] != 0ull) {
        li(c, a1, c.r[a1].w[0] + camara::gestor_tareas);
        g.cycles(1);
    }
    g.cycles(2);
    li(c, a0, g.read32(object + 72u));
    co_await g.invoke(fn::set_state_2_then_methods_0025A0F0, 0x003B65ECu);
    g.cycles(10);
    co_return c.r[v0].d[0];
}

// FUN_0038C9E0: destructor en cascada con tablas propias 0x004CFB40 y bases 0x004C9830 y 0x004C9A00 (release_parts_00257DF0),
// 0x004C9B30 (release_buffers_00259C30) y 0x004C9BF0 (clear_members_0025AAB0, destruct_0025ACE0(self, 0)); libera self si la media palabra a1
// es positiva.
Task destruct_0038C9E0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    const std::uint32_t object = u32(self);
    const auto put = [&](std::uint32_t table) {
        li(c, v1, table);
        li(c, v0, table + 8u);
        g.write32(object + 56u, c.r[v1].w[0]);
        g.write32(object + 20u, c.r[v0].w[0]);
        li(c, v1, table + 20u);
        li(c, v0, table + 80u);
        g.write32(object + 36u, c.r[v1].w[0]);
        g.write32(object + 72u, c.r[v0].w[0]);
    };
    g.cycles(7);
    if (self != 0ull) {
        put(0x004CFB40u);
        g.cycles(13);
        put(0x004C9830u);
        g.cycles(13);
        put(0x004C9A00u);
        g.cycles(13);
        co_await g.invoke(fn::release_parts_00257DF0, 0x0038CA98u);
        g.cycles(2);
        c.r[a0].d[0] = self;
        put(0x004C9B30u);
        g.cycles(14);
        co_await g.invoke(fn::release_buffers_00259C30, 0x0038CAD8u);
        g.cycles(2);
        c.r[a0].d[0] = self;
        put(0x004C9BF0u);
        g.cycles(14);
        co_await g.invoke(fn::clear_members_0025AAB0, 0x0038CB18u);
        c.r[a0].d[0] = self;
        g.cycles(3);
        c.r[a1].d[0] = 0ull;
        co_await g.invoke(fn::destruct_0025ACE0, 0x0038CB24u);
        c.r[v0].d[0] = u64(i64(i16(flags)));
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            c.r[a0].d[0] = self;
            co_await g.invoke(fn::operator_delete_00100400, 0x0038CB3Cu);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_00379CA0: maquina de estados (media palabra +0): con 0 crea la unidad de 164 bytes (task_construct_request_0037B730) en +60, la
// registra con task_add_child_00137320, le pone una caja de 16 bytes (construct_0014D940, texture_pair_create_buffers_0014D7B0(caja, 512, 512, 0, 1)) en +144,
// llama a object_reset_rows_and_notify_00189000 y reinicia sus campos; con 0 o 1 espera a que el estado +48 de la unidad sea 4 y copia su
// +154 a +76 apagando los byte +228 de +68, +72 y +64; con 2 llama a camera_view_detach_and_deactivate_0015E800 con esos tres y a call_136980_if_set_then_136cf0_00136940.
Task state_step_00379CA0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = u32(self);
    li(c, v1, 2u);
    c.r[a0].d[0] = g.read16(object);
    g.cycles(10);
    if (c.r[a0].d[0] != c.r[v1].d[0]) {
        li(c, v1, 1u);
        g.cycles(3);
        if (c.r[a0].d[0] != c.r[v1].d[0]) {
            g.cycles(2);
            if (c.r[a0].d[0] != 0ull) {
                g.cycles(7);
                co_return c.r[v0].d[0];
            }
            g.cycles(2);
            li(c, a0, 164u);
            co_await g.invoke(fn::operator_new_00100590, 0x00379CECu);
            g.cycles(2);
            const std::uint64_t unit = c.r[v0].d[0];
            if (unit != 0ull) {
                g.cycles(2);
                c.r[a0].d[0] = unit;
                co_await g.invoke(fn::task_construct_request_0037B730, 0x00379CFCu);
            }
            g.write32(object + tarea_cuatro_unidades::tarea_modo_patriarca, u32(unit));
            li(c, a1, g.read32(object + tarea_cuatro_unidades::tarea_modo_patriarca));
            g.cycles(4);
            c.r[a0].d[0] = self;
            co_await g.invoke(fn::task_add_child_00137320, 0x00379D0Cu);
            const std::uint32_t inner = g.read32(object + tarea_cuatro_unidades::tarea_modo_patriarca);
            g.cycles(3);
            li(c, a0, 16u);
            co_await g.invoke(fn::operator_new_00100590, 0x00379D18u);
            g.cycles(2);
            const std::uint64_t box = c.r[v0].d[0];
            if (box != 0ull) {
                g.cycles(2);
                c.r[a0].d[0] = box;
                co_await g.invoke(fn::construct_0014D940, 0x00379D28u);
            }
            g.write32(inner + modo_patriarca::par_texturas, u32(box));
            li(c, a1, 512u);
            li(c, a0, g.read32(inner + modo_patriarca::par_texturas));
            c.r[a2].d[0] = c.r[a1].d[0];
            c.r[a3].d[0] = 0ull;
            g.cycles(7);
            li(c, t0, 1u);
            co_await g.invoke(fn::texture_pair_create_buffers_0014D7B0, 0x00379D44u);
            g.cycles(2);
            co_await g.invoke(fn::get_game_001363C0, 0x00379D4Cu);
            li(c, a1, g.read32(c.r[v0].w[0] + juego::camara_principal));
            g.cycles(3);
            if (c.r[a1].d[0] != 0ull) {
                li(c, a1, c.r[a1].w[0] + camara::gestor_tareas);
                g.cycles(1);
            }
            li(c, v1, g.read32(c.r[gp].w[0] - gp_::puntero_estado_mapa_historia));
            li(c, v0, 0x00460000u);
            li(c, a0, g.read32(c.r[v1].w[0] + escena_historia::caja_texto));
            g.cycles(5);
            c.f[12] = g.read32(0x00460000u + 21712u);
            co_await g.invoke(fn::object_reset_rows_and_notify_00189000, 0x00379D70u);
            g.write16(inner + modo_patriarca::paso_carga, carga_patriarca::pide_paquete_primero);
            c.r[v1].d[0] = 0xFFFFFFFFFFFFFFFFull;
            g.write16(inner + 154u, 0u);
            g.write32(inner + modo_patriarca::indice_flujo, c.r[v1].w[0]);
            g.write8(inner + 160u, 0u);
            li(c, v1, g.read16(object) + 1u);
            g.write16(object, u16(c.r[v1].w[0]));
            g.cycles(8);
        }
        li(c, a1, g.read32(object + tarea_cuatro_unidades::tarea_modo_patriarca));
        li(c, v1, 4u);
        li(c, a0, g.read32(c.r[a1].w[0] + modo_patriarca::estado_tarea));
        g.cycles(5);
        if (c.r[a0].d[0] == c.r[v1].d[0]) {
            c.r[v1].d[0] = g.read16(c.r[a1].w[0] + 154u);
            g.write16(object + tarea_cuatro_unidades::resultado_modo_patriarca, u16(c.r[v1].w[0]));
            li(c, v1, g.read32(object + tarea_cuatro_unidades::vista_camara_a));
            g.write8(c.r[v1].w[0] + camara_2::bandera_activa, 0u);
            li(c, v1, g.read32(object + tarea_cuatro_unidades::vista_camara_b));
            g.write8(c.r[v1].w[0] + camara_2::bandera_activa, 0u);
            li(c, v1, g.read32(object + tarea_cuatro_unidades::camara_escena));
            g.write8(c.r[v1].w[0] + 228u, 0u);
            li(c, v1, g.read16(object) + 1u);
            g.cycles(12);
            g.write16(object, u16(c.r[v1].w[0]));
        }
    } else {
        g.cycles(2);
        li(c, a0, g.read32(object + tarea_cuatro_unidades::vista_camara_a));
        co_await g.invoke(fn::camera_view_detach_and_deactivate_0015E800, 0x00379DDCu);
        g.cycles(2);
        li(c, a0, g.read32(object + tarea_cuatro_unidades::vista_camara_b));
        co_await g.invoke(fn::camera_view_detach_and_deactivate_0015E800, 0x00379DE4u);
        g.cycles(2);
        li(c, a0, g.read32(object + tarea_cuatro_unidades::camara_escena));
        co_await g.invoke(fn::camera_view_detach_and_deactivate_0015E800, 0x00379DECu);
        g.cycles(2);
        c.r[a0].d[0] = self;
        co_await g.invoke(fn::call_136980_if_set_then_136cf0_00136940, 0x00379DF4u);
    }
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_00333CF0: si match_is_paused_00277CB0(+100) da algo pone el estado (+0) en 2 y +60 en 0; si el estado +48 de +100 es 4
// copia sus datos (+72..+110) a +128..+166 y marca +125 si su +68 es 1, libera +84, +108 y +112, suelta +100, +104 y
// +116 con el metodo de su tabla y 1 y llama a call_136980_if_set_then_136cf0_00136940(self).
Task finish_load_333cf0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = u32(self);
    struct Slot { std::uint32_t field; std::uint32_t table; std::uint32_t slot; std::uint32_t back; };
    static constexpr Slot slots[2] = {{100u, 56u, 44u, 0x00333DF8u}, {104u, 16u, 8u, 0x00333E18u}};
    g.cycles(6);
    li(c, a0, g.read32(object + tarea_con_arreglos::partida));
    co_await g.invoke(fn::match_is_paused_00277CB0, 0x00333D08u);
    g.cycles(2);
    if (c.r[v0].d[0] != 0ull) {
        li(c, v1, 2u);
        g.write16(object, u16(c.r[v1].w[0]));
        g.cycles(4);
        g.write16(object + 60u, 0u);
        co_await g.loop(0x00333D10u);
    }
    li(c, a1, g.read32(object + tarea_con_arreglos::partida));
    li(c, v1, 4u);
    li(c, a0, g.read32(c.r[a1].w[0] + 48u));
    g.cycles(5);
    if (c.r[a0].d[0] != c.r[v1].d[0]) {
        g.cycles(5);
        co_return c.r[v0].d[0];
    }
    const std::uint32_t source = c.r[a1].w[0];
    for (std::uint32_t i = 0u; i < 16u; i += 2u) {
        c.r[v0].d[0] = g.read16(source + 72u + i);
        g.write16(object + 128u + i, u16(c.r[v0].w[0]));
    }
    c.r[v0].sd[0] = i16(g.read16(source + 88u));
    g.write16(object + 144u, u16(c.r[v0].w[0]));
    li(c, v0, g.read32(source + 92u));
    g.write32(object + 148u, c.r[v0].w[0]);
    li(c, v0, g.read32(source + 96u));
    g.write32(object + 152u, c.r[v0].w[0]);
    c.f[0] = g.read32(source + 100u);
    g.write32(object + 156u, c.f[0]);
    c.f[0] = g.read32(source + 104u);
    g.write32(object + 160u, c.f[0]);
    for (std::uint32_t i = 0u; i < 3u; ++i) {
        c.r[v0].d[0] = g.read8(source + 108u + i);
        g.write8(object + 164u + i, u8(c.r[v0].w[0]));
    }
    li(c, v0, g.read32(g.read32(object + tarea_con_arreglos::partida) + 68u));
    c.r[v0].d[0] = (c.r[v0].d[0] ^ 1ull) < 1ull ? 1ull : 0ull;
    g.write8(object + 125u, u8(c.r[v0].w[0]));
    g.cycles(39);
    li(c, a0, g.read32(object + tarea_con_arreglos::bufer_datos_combate));
    co_await g.invoke(fn::operator_delete_array_00100380, 0x00333DD8u);
    g.write32(object + tarea_con_arreglos::bufer_datos_combate, 0u);
    for (const Slot &s : slots) {
        li(c, a0, g.read32(object + s.field));
        g.cycles(4);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + s.table) + s.slot);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(method, s.back);
        }
        g.write32(object + s.field, 0u);
    }
    g.cycles(3);
    li(c, a0, g.read32(object + tarea_con_arreglos::bufer_textos));
    co_await g.invoke(fn::operator_delete_array_00100380, 0x00333E24u);
    g.write32(object + tarea_con_arreglos::bufer_textos, 0u);
    g.cycles(3);
    li(c, a0, g.read32(object + tarea_con_arreglos::envoltorio_textos));
    co_await g.invoke(fn::operator_delete_00100400, 0x00333E30u);
    g.write32(object + tarea_con_arreglos::envoltorio_textos, 0u);
    li(c, a0, g.read32(object + tarea_con_arreglos::menu_opciones));
    g.cycles(4);
    if (c.r[a0].d[0] != 0ull) {
        const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + tarea_con_miembro_estado::tabla_virtual_unidad) + 44u);
        g.cycles(4);
        li(c, a1, 1u);
        co_await g.invoke(method, 0x00333E50u);
    }
    c.r[a0].d[0] = self;
    g.cycles(3);
    g.write32(object + tarea_con_arreglos::menu_opciones, 0u);
    co_await g.invoke(fn::call_136980_if_set_then_136cf0_00136940, 0x00333E5Cu);
    g.cycles(2);
    co_await g.loop(0x00333D24u);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_00350750: pasos de salida del mapa (modo_historia::paso_mapa): 0 llama al metodo +372 de la ventana de texto,
// 1 espera screen_fade_update_00188AC0/screen_fade_is_done_00188A10 sobre +144, 2 llama a set_state_2_then_methods_0025A0F0 con el menu del mapa, 3 espera el metodo
// +120 del menu; cada paso cumplido avanza paso_mapa; con 4 lo vuelve a 0 y devuelve 1 (si no, 0).
Task map_exit_step_350750(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = u32(self);
    const std::uint32_t step = object + modo_historia::paso_mapa;
    const auto advance = [&]() {
        li(c, v0, g.read16(step) + 1u);
        g.write16(step, u16(c.r[v0].w[0]));
    };
    std::uint64_t result = 0ull;
    li(c, v0, 4u);
    c.r[v1].d[0] = g.read16(step);
    g.cycles(9);
    if (c.r[v1].d[0] == c.r[v0].d[0]) {
        g.write16(step, 0u);
        result = 1ull;
        g.cycles(2);
    } else {
        li(c, v0, 3u);
        g.cycles(3);
        if (c.r[v1].d[0] != c.r[v0].d[0]) {
            li(c, v0, 2u);
            g.cycles(3);
            if (c.r[v1].d[0] != c.r[v0].d[0]) {
                li(c, v0, 1u);
                g.cycles(3);
                if (c.r[v1].d[0] != c.r[v0].d[0]) {
                    g.cycles(2);
                    if (c.r[v1].d[0] != 0ull) {
                        g.cycles(2);
                        c.r[v0].d[0] = 0ull;
                        g.cycles(5);
                        co_return c.r[v0].d[0];
                    }
                    g.cycles(2);
                    co_await g.invoke(fn::get_game_001363C0, 0x003507B0u);
                    li(c, a1, g.read32(c.r[v0].w[0] + juego::camara_principal));
                    g.cycles(3);
                    if (c.r[a1].d[0] != 0ull) {
                        li(c, a1, c.r[a1].w[0] + camara::gestor_tareas);
                        g.cycles(1);
                    }
                    li(c, a0, g.read32(object + modo_historia::ventana_texto));
                    const std::uint32_t method =
                        g.read32(g.read32(c.r[a0].w[0] + ventana_texto::tabla_virtual) + 372u);
                    g.cycles(5);
                    co_await g.invoke(method, 0x003507D4u);
                    advance();
                    g.cycles(3);
                }
                li(c, v0, 0x00510000u);
                c.f[12] = g.read32(0x00510000u + 5904u);
                g.cycles(4);
                li(c, a0, g.read32(object + modo_historia::fundido));
                co_await g.invoke(fn::screen_fade_update_00188AC0, 0x003507F0u);
                g.cycles(2);
                li(c, a0, g.read32(object + modo_historia::fundido));
                co_await g.invoke(fn::screen_fade_is_done_00188A10, 0x003507F8u);
                g.cycles(2);
                if (c.r[v0].d[0] != 0ull) {
                    li(c, v0, g.read16(step) + 1u);
                    g.cycles(4);
                    g.write16(step, u16(c.r[v0].w[0]));
                }
                c.r[v0].d[0] = 0ull;
                g.cycles(6);
                co_return c.r[v0].d[0];
            }
            g.cycles(2);
            co_await g.invoke(fn::get_game_001363C0, 0x00350818u);
            li(c, a1, g.read32(c.r[v0].w[0] + juego::camara_principal));
            g.cycles(3);
            if (c.r[a1].d[0] != 0ull) {
                li(c, a1, c.r[a1].w[0] + camara::gestor_tareas);
                g.cycles(1);
            }
            g.cycles(2);
            li(c, a0, g.read32(object + modo_historia::menu_mapa));
            co_await g.invoke(fn::set_state_2_then_methods_0025A0F0, 0x00350830u);
            advance();
            g.cycles(3);
        }
        li(c, a0, g.read32(object + modo_historia::menu_mapa));
        const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + lista_menu::tabla_virtual) + 120u);
        g.cycles(5);
        co_await g.invoke(method, 0x00350850u);
        g.cycles(2);
        if (c.r[v0].d[0] != 0ull) {
            li(c, v0, g.read16(step) + 1u);
            g.cycles(4);
            g.write16(step, u16(c.r[v0].w[0]));
        }
    }
    c.r[v0].d[0] = result;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_00389ED0: guarda en +64 la entrada a1 de la tabla 0x0047AF60, crea la unidad de 976 bytes (construct_003322B0(u, 1))
// en +60 y la arma con get_entry_pointer_by_remapped_index_0025CB70, resource_entry_address_00379B50/get_child_60_word_144_00379B40 del recurso +68 del objeto actual y dialogue_text_window_create_and_layout_00331E70;
// despues get_nested_offset_table_entry_00379C70(recurso, 45), dialogue_text_create_texture_and_sprites_00143960(u + 16, ..., 0x004802D0, 1), los metodos +188 y +180 de su tabla
// +768, pone -1 en +776 y +780, llama a set_short_at_604_to_6000_00140900(u), pone -1 en +72, 1 en el byte +104 y a2 en el byte +105.
Task create_unit_389ed0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t frame = c.r[sp].w[0];
    c.r[v0].d[0] = c.r[a1].d[0] & 65535ull;
    li(c, v1, c.r[v0].w[0] << 1);
    li(c, v0, 0x0047AF60u);
    li(c, v1, c.r[v0].w[0] + c.r[v1].w[0]);
    li(c, v0, 0x00480000u);
    std::uint32_t value = g.read32(0x00479138u);
    g.write32(c.r[a0].w[0] + 64u, c.r[v1].w[0]);
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = u32(self);
    li(c, v1, f32(1000.0f));
    const std::uint64_t mode = c.r[a2].d[0];
    g.write32(frame + 104u, c.r[v1].w[0]);
    li(c, a0, 976u);
    li(c, v0, 0x00480000u);
    c.f[0] = g.read32(0x00479140u);
    g.write32(frame + 96u, value);
    li(c, v0, f32(1.0f));
    g.write32(frame + 108u, c.r[v0].w[0]);
    g.cycles(26);
    g.write32(frame + 100u, c.f[0]);
    co_await g.invoke(fn::operator_new_00100590, 0x00389F38u);
    g.cycles(2);
    const std::uint64_t unit = c.r[v0].d[0];
    if (unit != 0ull) {
        c.r[a0].d[0] = unit;
        g.cycles(3);
        li(c, a1, 1u);
        co_await g.invoke(fn::construct_003322B0, 0x00389F4Cu);
    }
    g.write32(object + dialogo_mapa_historia::ventana_dialogo, u32(unit));
    li(c, v0, g.read32(c.r[gp].w[0] - gp_::puntero_estado_mapa_historia));
    g.cycles(4);
    std::uint64_t resource = word(g.read32(c.r[v0].w[0] + escena_historia::tarea_unidades));
    co_await g.invoke(fn::get_game_001363C0, 0x00389F5Cu);
    li(c, a0, g.read32(c.r[v0].w[0]));
    li(c, v1, f32(1.0f));
    c.r[a1].d[0] = 0ull;
    li(c, v0, 0x00480000u);
    g.write32(frame + 92u, c.r[v1].w[0]);
    value = g.read32(dato::posicion_inicial_ventana_x);
    g.write32(frame + 80u, 0u);
    g.write32(frame + 84u, 0u);
    g.write32(frame + 88u, 0u);
    li(c, v0, 0x00480000u);
    c.f[0] = g.read32(dato::posicion_inicial_ventana_y);
    g.write32(frame + 120u, value);
    ld128(align16(frame + 96u), c.r[v0]);
    g.write32(frame + 124u, c.f[0]);
    g.cycles(16);
    st128(align16(frame + 80u), c.r[v0]);
    co_await g.invoke(fn::get_entry_pointer_by_remapped_index_0025CB70, 0x00389F9Cu);
    const std::uint64_t built = c.r[v0].d[0];
    g.cycles(3);
    c.r[a0].d[0] = resource;
    co_await g.invoke(fn::resource_entry_address_00379B50, 0x00389FA8u);
    c.r[a0].d[0] = resource;
    g.cycles(3);
    resource = c.r[v0].d[0];
    co_await g.invoke(fn::get_child_60_word_144_00379B40, 0x00389FB4u);
    li(c, a0, g.read32(object + dialogo_mapa_historia::ventana_dialogo));
    c.r[t0].d[0] = built;
    c.r[t1].d[0] = resource;
    c.r[t2].d[0] = c.r[v0].d[0];
    li(c, a1, frame + 80u);
    li(c, a2, frame + 120u);
    g.cycles(8);
    li(c, a3, 1u);
    co_await g.invoke(fn::dialogue_text_window_create_and_layout_00331E70, 0x00389FD4u);
    li(c, v0, g.read32(c.r[gp].w[0] - gp_::puntero_estado_mapa_historia));
    li(c, a0, g.read32(c.r[v0].w[0] + escena_historia::tarea_unidades));
    g.cycles(4);
    li(c, a1, 45u);
    co_await g.invoke(fn::get_nested_offset_table_entry_00379C70, 0x00389FE4u);
    c.r[a1].d[0] = c.r[v0].d[0];
    li(c, v0, g.read32(object + dialogo_mapa_historia::ventana_dialogo));
    li(c, a2, 0x004802D0u);
    li(c, a3, 1u);
    g.cycles(7);
    li(c, a0, c.r[v0].w[0] + ventana_de_dialogo::texto_dialogo);
    co_await g.invoke(fn::dialogue_text_create_texture_and_sprites_00143960, 0x0038A000u);
    li(c, a0, g.read32(object + dialogo_mapa_historia::ventana_dialogo));
    std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + ventana_de_dialogo::tabla_virtual) + 188u);
    g.cycles(5);
    li(c, a1, c.r[gp].w[0] - 29532u);
    co_await g.invoke(method, 0x0038A014u);
    li(c, a0, g.read32(object + dialogo_mapa_historia::ventana_dialogo));
    li(c, v0, g.read32(object + 64u));
    method = g.read32(g.read32(c.r[a0].w[0] + ventana_de_dialogo::tabla_virtual) + 180u);
    g.cycles(6);
    c.r[a1].d[0] = g.read16(c.r[v0].w[0]);
    co_await g.invoke(method, 0x0038A02Cu);
    li(c, v0, g.read32(object + dialogo_mapa_historia::ventana_dialogo));
    c.r[v1].d[0] = 0xFFFFFFFFFFFFFFFFull;
    g.write32(c.r[v0].w[0] + 776u, c.r[v1].w[0]);
    li(c, v0, g.read32(object + dialogo_mapa_historia::ventana_dialogo));
    g.write32(c.r[v0].w[0] + 780u, c.r[v1].w[0]);
    g.cycles(7);
    li(c, a0, g.read32(object + dialogo_mapa_historia::ventana_dialogo));
    co_await g.invoke(fn::set_short_at_604_to_6000_00140900, 0x0038A048u);
    c.r[a0].d[0] = 0xFFFFFFFFFFFFFFFFull;
    li(c, v1, 1u);
    g.write32(object + 72u, c.r[a0].w[0]);
    g.write8(object + 104u, u8(c.r[v1].w[0]));
    g.write8(object + dialogo_mapa_historia::modo, u8(mode));
    g.cycles(12);
    co_return c.r[v0].d[0];
}

// FUN_0038CB70: destructor con tabla 0x004CFCA0: suelta +60, +64, +68, +104 y +112 con el metodo +44 de su tabla +56
// y +108 con el metodo +156 de su tabla +768; el +100 se desarma (tabla 0x004BD310, metodo +24 de su +72 sobre +64,
// destruct_0014AC40(+64, -1)) y se libera; llama a task_destruct_00136DC0(self, 0) y libera self si la media palabra a1 es positiva.
Task destruct_0038CB70(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    const std::uint32_t object = u32(self);
    struct Slot { std::uint32_t field; std::uint32_t table; std::uint32_t slot; std::uint32_t back; };
    const auto release = [&](const Slot &s) -> std::uint32_t {
        li(c, a0, g.read32(object + s.field));
        return c.r[a0].d[0] != 0ull ? g.read32(g.read32(c.r[a0].w[0] + s.table) + s.slot) : 0u;
    };
    static constexpr Slot first[3] = {
        {60u, 56u, 44u, 0x0038CBD0u}, {64u, 56u, 44u, 0x0038CBF0u}, {68u, 56u, 44u, 0x0038CC10u}};
    static constexpr Slot second[3] = {
        {104u, 56u, 44u, 0x0038CC74u}, {108u, 768u, 156u, 0x0038CC94u}, {112u, 56u, 44u, 0x0038CCB4u}};
    g.cycles(8);
    if (self != 0ull) {
        li(c, v0, 0x004CFCA0u);
        li(c, v1, 0x004CFCA8u);
        g.write32(object + escena_dialogo_con_mando::tabla_virtual_56, c.r[v0].w[0]);
        g.write32(object + escena_dialogo_con_mando::tabla_virtual_20, c.r[v1].w[0]);
        li(c, v0, dato::tv_escena_dialogo_con_mando);
        g.write32(object + escena_dialogo_con_mando::tabla_virtual_36, c.r[v0].w[0]);
        g.cycles(8);
        for (const Slot &s : first) {
            const std::uint32_t method = release(s);
            g.cycles(4);
            if (c.r[a0].d[0] != 0ull) {
                g.cycles(4);
                li(c, a1, 1u);
                co_await g.invoke(method, s.back);
            }
            g.write32(object + s.field, 0u);
        }
        const std::uint64_t part = word(g.read32(object + 100u));
        const std::uint32_t inner = u32(part);
        g.cycles(4);
        if (part != 0ull) {
            li(c, v0, dato::tv_caja_ventana);
            g.write32(inner + 388u, c.r[v0].w[0]);
            const std::uint32_t method = g.read32(g.read32(inner + 72u) + 24u);
            g.cycles(7);
            li(c, a0, inner + 64u);
            co_await g.invoke(method, 0x0038CC3Cu);
            li(c, a0, inner + 64u);
            c.r[a1].d[0] = 0xFFFFFFFFFFFFFFFFull;
            g.cycles(4);
            g.write8(inner + 384u, 0u);
            co_await g.invoke(fn::destruct_0014AC40, 0x0038CC4Cu);
            g.cycles(2);
            c.r[a0].d[0] = part;
            co_await g.invoke(fn::operator_delete_00100400, 0x0038CC54u);
        }
        g.write32(object + 100u, 0u);
        for (const Slot &s : second) {
            const std::uint32_t method = release(s);
            g.cycles(4);
            if (c.r[a0].d[0] != 0ull) {
                g.cycles(4);
                li(c, a1, 1u);
                co_await g.invoke(method, s.back);
            }
            if (s.field != 112u) {
                g.write32(object + s.field, 0u);
            }
        }
        c.r[a0].d[0] = self;
        c.r[a1].d[0] = 0ull;
        g.cycles(4);
        g.write32(object + escena_dialogo_con_mando::menu_eleccion, 0u);
        co_await g.invoke(fn::task_destruct_00136DC0, 0x0038CCC4u);
        c.r[v0].d[0] = u64(i64(i16(flags)));
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            c.r[a0].d[0] = self;
            co_await g.invoke(fn::operator_delete_00100400, 0x0038CCDCu);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_003B8870: arma en +76 un bloque de 20 bytes con cuatro punteros del recurso (resource_entry_address_00379B50 del +68 del objeto
// actual, media palabras +298..+304), crea en +60 la unidad de 188 bytes (construct_00258030, tablas 0x004C9830..), la
// prepara con menu_list_construct_00255B20(u, bloque, 2, 0, 1, 4, 0), le pasa la escala (256 - ancho / 2, 100, 2000, 1) por el
// metodo +128, menu_list_set_cursor_index_00138900(u + 164, +88) y set_state_2_then_methods_0025A0F0(u).
Task setup_marker_3b8870(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t frame = c.r[sp].w[0];
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = u32(self);
    li(c, v0, g.read32(c.r[gp].w[0] - gp_::puntero_estado_mapa_historia));
    g.cycles(8);
    li(c, a0, g.read32(c.r[v0].w[0] + escena_historia::tarea_unidades));
    co_await g.invoke(fn::resource_entry_address_00379B50, 0x003B8890u);
    const std::uint32_t resource = c.r[v0].w[0];
    g.cycles(3);
    li(c, a0, 20u);
    co_await g.invoke(fn::operator_new_array_00100480, 0x003B889Cu);
    g.write32(object + menu_guardar_mapa::textos_opciones, c.r[v0].w[0]);
    li(c, a0, 188u);
    for (std::uint32_t i = 0u; i < 4u; ++i) {
        c.r[v1].d[0] = g.read16(resource + 298u + 2u * i);
        li(c, v0, g.read32(object + menu_guardar_mapa::textos_opciones));
        li(c, v1, c.r[v1].w[0] << 1);
        li(c, v1, resource + c.r[v1].w[0]);
        g.write32(c.r[v0].w[0] + 4u * i, c.r[v1].w[0]);
    }
    li(c, v0, g.read32(object + menu_guardar_mapa::textos_opciones));
    g.cycles(25);
    g.write32(c.r[v0].w[0] + 16u, 0u);
    co_await g.invoke(fn::operator_new_00100590, 0x003B8900u);
    g.cycles(2);
    const std::uint64_t unit = c.r[v0].d[0];
    if (unit != 0ull) {
        const std::uint32_t base = u32(unit);
        g.cycles(2);
        c.r[a0].d[0] = unit;
        co_await g.invoke(fn::construct_00258030, 0x003B89D0u);
        li(c, v1, 0x004C9830u);
        li(c, v0, dato::tv_tarea_hija_menu_historia);
        g.write32(base + 56u, c.r[v1].w[0]);
        g.write32(base + 20u, c.r[v0].w[0]);
        li(c, v1, dato::tv_tarea_panel_historia);
        li(c, v0, dato::tv_menu_lista_de_sprites);
        g.write32(base + 36u, c.r[v1].w[0]);
        g.cycles(13);
        g.write32(base + 72u, c.r[v0].w[0]);
        co_await g.loop(0x003B8908u);
    }
    g.write32(object + menu_guardar_mapa::ventana, u32(unit));
    li(c, a2, 2u);
    li(c, a0, g.read32(object + menu_guardar_mapa::ventana));
    c.r[a3].d[0] = 0ull;
    li(c, a1, g.read32(object + menu_guardar_mapa::textos_opciones));
    li(c, t0, 1u);
    li(c, t1, 4u);
    g.cycles(9);
    c.r[t2].d[0] = 0ull;
    co_await g.invoke(fn::menu_list_construct_00255B20, 0x003B892Cu);
    li(c, a0, g.read32(object + menu_guardar_mapa::ventana));
    std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + 56u) + 140u);
    g.cycles(5);
    co_await g.invoke(method, 0x003B8940u);
    const std::uint32_t width = g.read32(c.r[v0].w[0]);
    li(c, a0, f32(100.0f));
    li(c, v1, f32(2000.0f));
    li(c, v0, f32(2.0f));
    g.write32(frame + 52u, c.r[a0].w[0]);
    std::uint32_t half = c.r[v0].w[0];
    g.write32(frame + 56u, c.r[v1].w[0]);
    half = fp::ee::div(c.fcr31, width, half);
    li(c, v0, f32(256.0f));
    c.f[0] = c.r[v0].w[0];
    c.f[0] = fp::ee::sub(c.fcr31, c.f[0], half);
    li(c, v0, f32(1.0f));
    g.write32(frame + 60u, c.r[v0].w[0]);
    g.write32(frame + 48u, c.f[0]);
    li(c, a0, g.read32(object + menu_guardar_mapa::ventana));
    method = g.read32(g.read32(c.r[a0].w[0] + 56u) + 128u);
    g.cycles(20);
    li(c, a1, frame + 48u);
    co_await g.invoke(method, 0x003B8990u);
    li(c, v0, g.read32(object + menu_guardar_mapa::ventana));
    c.r[a1].d[0] = g.read16(object + menu_guardar_mapa::cursor_recordado);
    g.cycles(4);
    li(c, a0, c.r[v0].w[0] + 164u);
    co_await g.invoke(fn::menu_list_set_cursor_index_00138900, 0x003B89A0u);
    g.cycles(2);
    co_await g.invoke(fn::get_game_001363C0, 0x003B89A8u);
    li(c, a1, g.read32(c.r[v0].w[0] + juego::camara_principal));
    g.cycles(3);
    if (c.r[a1].d[0] != 0ull) {
        li(c, a1, c.r[a1].w[0] + camara::gestor_tareas);
        g.cycles(1);
    }
    g.cycles(2);
    li(c, a0, g.read32(object + menu_guardar_mapa::ventana));
    co_await g.invoke(fn::set_state_2_then_methods_0025A0F0, 0x003B89C0u);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_0037B590: suelta los miembros con el metodo de su tabla y 1 (+60, +64, +68, +72 por +56/+44; +108, +112, +128
// por +16/+8; +144 por +12/+8; +80 por +68/+8), libera +116, +136, +140, +120, +124 y +132 con operator_delete_array_00100380 y +148
// con destroy_new_array_00101F90(+148, 0x0039C4E0); deja todo en 0.
Task release_members_0037B590(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = c.r[a0].w[0];
    enum Kind : std::uint32_t { slot_call, free_block, free_list };
    struct Step { Kind kind; std::uint32_t field; std::uint32_t table; std::uint32_t slot; std::uint32_t back; };
    static constexpr Step steps[16] = {
        {slot_call, 60u, 56u, 44u, 0x0037B5BCu},   {slot_call, 108u, 16u, 8u, 0x0037B5DCu},
        {free_block, 116u, 0u, 0u, 0x0037B5E8u},   {free_block, 136u, 0u, 0u, 0x0037B5F4u},
        {free_block, 140u, 0u, 0u, 0x0037B600u},   {slot_call, 144u, 12u, 8u, 0x0037B620u},
        {slot_call, 64u, 56u, 44u, 0x0037B640u},   {slot_call, 68u, 56u, 44u, 0x0037B660u},
        {slot_call, 72u, 56u, 44u, 0x0037B680u},   {slot_call, 112u, 16u, 8u, 0x0037B6A0u},
        {free_block, 120u, 0u, 0u, 0x0037B6ACu},   {free_block, 124u, 0u, 0u, 0x0037B6B8u},
        {free_list, 148u, 0u, 0u, 0x0037B6CCu},    {slot_call, 80u, 68u, 8u, 0x0037B6ECu},
        {slot_call, 128u, 16u, 8u, 0x0037B70Cu},   {free_block, 132u, 0u, 0u, 0x0037B718u}};
    bool first = true;
    for (const Step &s : steps) {
        if (s.kind == slot_call) {
            li(c, a0, g.read32(object + s.field));
            g.cycles(first ? 7 : 4);
            if (c.r[a0].d[0] != 0ull) {
                const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + s.table) + s.slot);
                g.cycles(4);
                li(c, a1, 1u);
                co_await g.invoke(method, s.back);
            }
        } else if (s.kind == free_block) {
            g.cycles(3);
            li(c, a0, g.read32(object + s.field));
            co_await g.invoke(fn::operator_delete_array_00100380, s.back);
        } else {
            li(c, a1, 0x003A0000u);
            li(c, a0, g.read32(object + s.field));
            g.cycles(5);
            li(c, a1, 0x0039C4E0u);
            co_await g.invoke(fn::destroy_new_array_00101F90, s.back);
        }
        first = false;
        g.write32(object + s.field, 0u);
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_003B70F0: maquina de estados (media palabra +0): con 0 llama a screen_fade_start_00188F20(+76); con 1 espera screen_fade_is_done_00188A10(+76)
// y crea en +64 el objeto de 4 bytes (clear_word_at_0_return_self_003B9FC0, create_scene_player_003B9ED0(o, 3117)), llama a member_method_44_then_1dafa0_003BDEC0(+116) y al metodo
// +12 de la tabla +388 de +76; con 2 espera que get_byte_108_of_pointer_at_0_003B9EC0(+64) de 0, lo suelta (owner_destruct_003B9F50(o, 1)), llama a
// method_112_then_1db000_003BDF00(+116, +80), al metodo +8 de la tabla +388 de +76 y a object_reset_rows_and_notify_00189000(+76), y deja +88 = 4, +0 y +96 en 0.
Task state_step_003B70F0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = u32(self);
    const auto bump = [&]() {
        c.r[v1].d[0] = g.read16(object);
        li(c, v1, c.r[v1].w[0] + 1u);
        g.cycles(4);
        g.write16(object, u16(c.r[v1].w[0]));
    };
    const auto context = [&]() {
        li(c, a1, g.read32(c.r[v0].w[0] + 8u));
        g.cycles(3);
        if (c.r[a1].d[0] != 0ull) {
            li(c, a1, c.r[a1].w[0] + 672u);
            g.cycles(1);
        }
    };
    li(c, v1, 2u);
    c.r[a0].d[0] = g.read16(object);
    g.cycles(9);
    if (c.r[a0].d[0] != c.r[v1].d[0]) {
        li(c, v1, 1u);
        g.cycles(3);
        if (c.r[a0].d[0] != c.r[v1].d[0]) {
            g.cycles(2);
            if (c.r[a0].d[0] != 0ull) {
                g.cycles(6);
                co_return c.r[v0].d[0];
            }
            g.cycles(2);
            co_await g.invoke(fn::get_game_001363C0, 0x003B7138u);
            context();
            li(c, v0, 0x00460000u);
            c.f[12] = g.read32(0x00460000u + 21712u);
            g.cycles(4);
            li(c, a0, g.read32(object + 76u));
            co_await g.invoke(fn::screen_fade_start_00188F20, 0x003B7158u);
            bump();
        } else {
            g.cycles(2);
            li(c, a0, g.read32(object + 76u));
            co_await g.invoke(fn::screen_fade_is_done_00188A10, 0x003B7170u);
            g.cycles(2);
            if (c.r[v0].d[0] != 0ull) {
                g.cycles(2);
                li(c, a0, 4u);
                co_await g.invoke(fn::operator_new_00100590, 0x003B7180u);
                g.cycles(2);
                const std::uint64_t made = c.r[v0].d[0];
                if (made != 0ull) {
                    g.cycles(2);
                    c.r[a0].d[0] = made;
                    co_await g.invoke(fn::clear_word_at_0_return_self_003B9FC0, 0x003B7190u);
                }
                g.write32(object + 64u, u32(made));
                li(c, a0, g.read32(object + 64u));
                g.cycles(4);
                li(c, a1, 3117u);
                co_await g.invoke(fn::create_scene_player_003B9ED0, 0x003B71A0u);
                g.cycles(2);
                li(c, a0, g.read32(object + 116u));
                co_await g.invoke(fn::member_method_44_then_1dafa0_003BDEC0, 0x003B71A8u);
                li(c, a0, g.read32(object + 76u));
                const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + 388u) + 12u);
                g.cycles(5);
                co_await g.invoke(method, 0x003B71BCu);
                bump();
            }
        }
    } else {
        g.cycles(2);
        li(c, a0, g.read32(object + 64u));
        co_await g.invoke(fn::get_byte_108_of_pointer_at_0_003B9EC0, 0x003B71D4u);
        g.cycles(2);
        if (c.r[v0].d[0] == 0ull) {
            li(c, a0, g.read32(object + 64u));
            g.cycles(3);
            li(c, a1, 1u);
            co_await g.invoke(fn::owner_destruct_003B9F50, 0x003B71E8u);
            g.write32(object + 64u, 0u);
            li(c, a1, g.read32(object + 80u));
            g.cycles(4);
            li(c, a0, g.read32(object + 116u));
            co_await g.invoke(fn::method_112_then_1db000_003BDF00, 0x003B71F8u);
            g.cycles(2);
            co_await g.invoke(fn::get_game_001363C0, 0x003B7200u);
            context();
            li(c, a0, g.read32(object + 76u));
            const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + 388u) + 8u);
            g.cycles(5);
            co_await g.invoke(method, 0x003B7224u);
            g.cycles(2);
            co_await g.invoke(fn::get_game_001363C0, 0x003B722Cu);
            context();
            li(c, v0, 0x00460000u);
            c.f[12] = g.read32(0x00460000u + 21712u);
            g.cycles(4);
            li(c, a0, g.read32(object + 76u));
            co_await g.invoke(fn::object_reset_rows_and_notify_00189000, 0x003B724Cu);
            li(c, v1, 4u);
            g.write32(object + 88u, c.r[v1].w[0]);
            g.write16(object, 0u);
            g.write32(object + 96u, 0u);
            g.cycles(4);
        }
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_00351090: arma el decorado de la casilla a1 del mapa: crea en +148 la lista de 20 bytes (tablas 0x004BAA20 y
// 0x004BAA00), la carga con la entrada a1 (64 bytes) de la tabla +12 de modo_historia::decorado_mapa (call_0015b0c0_0015b0e0_0015B0C0,
// sprite_set_screen_rect_from_ints_0015AFB0 y sprite_set_uv_rect_from_ints_0015AF40 con el bloque global +48), le pasa el contexto por el metodo +112 si task_finish_state_after_2_frames_0013EE30 no da
// 1, crea en +144 el modelo de 400 bytes (tabla 0x004BD310, sprite_quad_construct_with_vertex_block_0014AD90(m + 64, 1)) y llama a object_init_rect_from_global_00189070 y
// object_reset_rows_and_notify_00189000 con el.
Task build_tile_decor_351090(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t index = c.r[a1].d[0];
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = u32(self);
    g.cycles(9);
    li(c, a0, 20u);
    co_await g.invoke(fn::operator_new_00100590, 0x003510B4u);
    g.cycles(2);
    if (c.r[v0].d[0] != 0ull) {
        const std::uint32_t list = c.r[v0].w[0];
        li(c, a0, dato::tv_grupo_sprites_decorado);
        li(c, v1, dato::tv_contenedor_de_sprites);
        g.write32(list + 16u, c.r[a0].w[0]);
        g.write32(list, 0u);
        g.write32(list + 4u, 0u);
        g.write32(list + 8u, 0u);
        g.write8(list + 12u, 0u);
        g.cycles(11);
        g.write32(list + 16u, c.r[v1].w[0]);
        co_await g.loop(0x003510BCu);
    }
    g.write32(object + 148u, c.r[v0].w[0]);
    c.r[v0].d[0] = index & 65535ull;
    li(c, a0, g.read32(object + 148u));
    li(c, v1, c.r[v0].w[0] << 6);
    li(c, v0, g.read32(object + modo_historia::decorado_mapa));
    li(c, v0, g.read32(c.r[v0].w[0] + 12u));
    g.cycles(8);
    li(c, a1, c.r[v0].w[0] + c.r[v1].w[0]);
    co_await g.invoke(fn::call_0015b0c0_0015b0e0_0015B0C0, 0x003510DCu);
    li(c, v0, g.read32(c.r[gp].w[0] - gp_::puntero_contexto_grafico));
    li(c, a0, g.read32(object + 148u));
    g.cycles(4);
    li(c, a1, c.r[v0].w[0] + 48u);
    co_await g.invoke(fn::sprite_set_screen_rect_from_ints_0015AFB0, 0x003510ECu);
    li(c, v0, g.read32(c.r[gp].w[0] - gp_::puntero_contexto_grafico));
    li(c, a0, g.read32(object + 148u));
    g.cycles(4);
    li(c, a1, c.r[v0].w[0] + 48u);
    co_await g.invoke(fn::sprite_set_uv_rect_from_ints_0015AF40, 0x003510FCu);
    g.cycles(2);
    co_await g.invoke(fn::get_game_001363C0, 0x00351104u);
    std::uint64_t context = word(g.read32(c.r[v0].w[0] + juego::camara_principal));
    g.cycles(3);
    if (context != 0ull) {
        context = word(u32(context) + 672u);
        g.cycles(1);
    }
    const std::uint32_t list = g.read32(object + 148u);
    li(c, v0, g.read32(list));
    g.cycles(4);
    if (c.r[v0].d[0] == 0ull) {
        g.cycles(2);
        c.r[v0].d[0] = 0ull;
        co_await g.loop(0x00351134u);
    } else {
        g.cycles(2);
        li(c, a0, g.read32(c.r[v0].w[0] + 12u));
        co_await g.invoke(fn::task_finish_state_after_2_frames_0013EE30, 0x0035112Cu);
        c.r[v0].d[0] = c.r[v0].d[0] ^ 1ull;
        c.r[v0].d[0] = c.r[v0].d[0] < 1ull ? 1ull : 0ull;
        g.cycles(2);
    }
    g.cycles(2);
    if (c.r[v0].d[0] == 0ull) {
        li(c, a0, g.read32(list));
        const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + 8u) + 112u);
        g.cycles(5);
        c.r[a1].d[0] = context;
        co_await g.invoke(method, 0x00351150u);
    }
    g.cycles(2);
    li(c, a0, 400u);
    co_await g.invoke(fn::operator_new_00100590, 0x00351158u);
    g.cycles(2);
    const std::uint64_t model = c.r[v0].d[0];
    if (model != 0ull) {
        const std::uint32_t base = u32(model);
        li(c, v1, dato::tv_caja_ventana);
        li(c, v0, f32(1.0f));
        li(c, a0, base + 64u);
        g.write32(base + 388u, c.r[v1].w[0]);
        li(c, a1, 1u);
        for (std::uint32_t offset = 16u; offset < 64u; offset += 4u) {
            g.write32(base + offset, (offset % 16u) == 12u ? c.r[v0].w[0] : 0u);
        }
        g.cycles(19);
        co_await g.invoke(fn::sprite_quad_construct_with_vertex_block_0014AD90, 0x0035121Cu);
        g.write32(base + 368u, 0u);
        g.write32(base + 372u, 0u);
        g.write32(base + 376u, 0u);
        g.write32(base + 380u, 0u);
        g.cycles(6);
        g.write8(base + 384u, 0u);
        co_await g.loop(0x00351160u);
    }
    g.write32(object + modo_historia::fundido, u32(model));
    g.cycles(3);
    li(c, a0, g.read32(object + modo_historia::fundido));
    co_await g.invoke(fn::object_init_rect_from_global_00189070, 0x0035116Cu);
    g.cycles(2);
    co_await g.invoke(fn::get_game_001363C0, 0x00351174u);
    li(c, a1, g.read32(c.r[v0].w[0] + juego::camara_principal));
    g.cycles(3);
    if (c.r[a1].d[0] != 0ull) {
        li(c, a1, c.r[a1].w[0] + camara::gestor_tareas);
        g.cycles(1);
    }
    li(c, v0, 0x00460000u);
    c.f[12] = g.read32(0x00460000u + 21712u);
    g.cycles(4);
    li(c, a0, g.read32(object + modo_historia::fundido));
    co_await g.invoke(fn::object_reset_rows_and_notify_00189000, 0x00351194u);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_003B5540: maquina de estados (media palabra +0): con 0 sube el volumen del flujo +112 a 0.3 (update_fade_001CF3B0) y
// llama al metodo +376 de la tabla +768 de +76; con 1 solo avanza; con 2 espera el metodo +120 de +72, el +364 de
// +76 y que stream_voice_release_if_finished_001CF210 del flujo +112 de 0, limpia +92, +104 y el estado y llama a members_release_003B6CD0 y call_136980_if_set_then_136cf0_00136940.
Task fade_step_3b5540(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t frame = c.r[sp].w[0];
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = u32(self);
    c.r[a0].d[0] = g.read16(object);
    g.cycles(8);
    if (c.r[a0].d[0] == 0ull) {
        c.r[v0].d[0] = word(0x3E99999Au);
        g.write32(frame + 60u, c.r[v0].w[0]);
        g.cycles(5);
        const std::uint64_t stream = word(g.read32(object + menu_historia_por_pasos::flujo_voz));
        co_await g.invoke(fn::get_game_001363C0, 0x003B5640u);
        g.cycles(2);
        co_await g.invoke(fn::get_game_001363C0, 0x003B5648u);
        g.cycles(2);
        li(c, v0, g.read32(c.r[v0].w[0] + juego::reproductor_flujos));
        if (i64(stream) >= 0) {
            li(c, v0, g.read32(c.r[v0].w[0] + 4u));
            li(c, v1, u32(stream) << 2);
            li(c, v1, c.r[v1].w[0] + u32(stream));
            li(c, a1, frame + 60u);
            li(c, v1, c.r[v1].w[0] << 3);
            g.cycles(7);
            li(c, a0, c.r[v0].w[0] + c.r[v1].w[0]);
            co_await g.invoke(fn::update_fade_001CF3B0, 0x003B566Cu);
        }
        li(c, a0, g.read32(object + menu_historia_por_pasos::ventana_dialogo));
        const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + ventana_de_dialogo::tabla_virtual) + 376u);
        g.cycles(5);
        co_await g.invoke(method, 0x003B5680u);
        c.r[v1].d[0] = g.read16(object);
        li(c, v1, c.r[v1].w[0] + 1u);
        g.cycles(4);
        g.write16(object, u16(c.r[v1].w[0]));
        co_await g.loop(0x003B5624u);
        g.cycles(6);
        co_return c.r[v0].d[0];
    }
    li(c, v1, 1u);
    g.cycles(3);
    if (c.r[a0].d[0] == c.r[v1].d[0]) {
        c.r[v1].d[0] = g.read16(object);
        li(c, v1, c.r[v1].w[0] + 1u);
        g.cycles(4);
        g.write16(object, u16(c.r[v1].w[0]));
        co_await g.loop(0x003B5624u);
        g.cycles(6);
        co_return c.r[v0].d[0];
    }
    li(c, v1, 2u);
    g.cycles(3);
    if (c.r[a0].d[0] != c.r[v1].d[0]) {
        g.cycles(5);
        co_return c.r[v0].d[0];
    }
    li(c, a0, g.read32(object + 72u));
    std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + 56u) + 120u);
    g.cycles(5);
    co_await g.invoke(method, 0x003B558Cu);
    g.cycles(2);
    if (c.r[v0].d[0] == 0ull) {
        g.cycles(5);
        co_return c.r[v0].d[0];
    }
    li(c, a0, g.read32(object + menu_historia_por_pasos::ventana_dialogo));
    method = g.read32(g.read32(c.r[a0].w[0] + ventana_de_dialogo::tabla_virtual) + 364u);
    g.cycles(5);
    co_await g.invoke(method, 0x003B55A8u);
    g.cycles(2);
    if (c.r[v0].d[0] == 0ull) {
        g.cycles(5);
        co_return c.r[v0].d[0];
    }
    g.cycles(2);
    co_await g.invoke(fn::get_game_001363C0, 0x003B55B8u);
    g.cycles(2);
    co_await g.invoke(fn::get_game_001363C0, 0x003B55C0u);
    li(c, a0, g.read32(object + menu_historia_por_pasos::flujo_voz));
    g.cycles(3);
    const bool none = c.r[a0].sd[0] < 0;
    li(c, v1, g.read32(c.r[v0].w[0] + juego::reproductor_flujos));
    if (!none) {
        li(c, v0, g.read32(c.r[v1].w[0] + 4u));
        li(c, v1, c.r[a0].w[0] << 2);
        li(c, v1, c.r[v1].w[0] + c.r[a0].w[0]);
        li(c, v1, c.r[v1].w[0] << 3);
        g.cycles(6);
        li(c, a0, c.r[v0].w[0] + c.r[v1].w[0]);
        co_await g.invoke(fn::stream_voice_release_if_finished_001CF210, 0x003B55E4u);
        g.cycles(2);
        c.r[v1].d[0] = c.r[v0].d[0];
    } else {
        li(c, v1, 1u);
        g.cycles(1);
    }
    c.r[v1].d[0] = c.r[v1].d[0] & 255ull;
    g.cycles(3);
    if (c.r[v1].d[0] == 0ull) {
        g.cycles(5);
        co_return c.r[v0].d[0];
    }
    g.write32(object + 92u, 0u);
    c.r[a0].d[0] = self;
    g.write16(object, 0u);
    g.cycles(5);
    g.write32(object + 104u, 0u);
    co_await g.invoke(fn::members_release_003B6CD0, 0x003B5610u);
    g.cycles(2);
    c.r[a0].d[0] = self;
    co_await g.invoke(fn::call_136980_if_set_then_136cf0_00136940, 0x003B5618u);
    c.r[v1].d[0] = g.read16(object);
    li(c, v1, c.r[v1].w[0] + 1u);
    g.write16(object, u16(c.r[v1].w[0]));
    g.cycles(3);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_003B7AD0: crea las piezas de la escena: +80 el objeto de 1424 bytes (camera_view_construct_with_rig_0015E020(o, 16384, 100, 100, 100)) con
// el byte +228 en 1, +76 el modelo de 400 bytes (tabla 0x004BD310, sprite_quad_construct_with_vertex_block_0014AD90, object_init_rect_from_global_00189070), +84 la caja de 16
// bytes (texture_pair_create_buffers_0014D7B0(caja, 512, 512, 0, 1)), +68 el de 120 bytes (unit_construct_003B6FE0, resource_sets_load_two_if_idle_003B6AD0(o, 0)) y +72 el de 12
// (construct_two_zero_words_with_vtable_003ADFF0, object_table_alloc_zeroed_003ADE80(o, 8), resource_set_load_003ADD10(o, 6072, &bandera, 0)); guarda a1 en el byte +104, marca +112
// segun return_constant_two_002B5760 y deja +88 = 1, +0 y +96 en 0.
Task build_scene_3b7ad0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t frame = c.r[sp].w[0];
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = u32(self);
    const std::uint64_t mode = c.r[a1].d[0];
    g.cycles(9);
    li(c, a0, 1424u);
    co_await g.invoke(fn::operator_new_00100590, 0x003B7AF4u);
    g.cycles(2);
    std::uint64_t made = c.r[v0].d[0];
    if (made != 0ull) {
        li(c, a2, 100u);
        c.r[a0].d[0] = made;
        li(c, a1, 16384u);
        c.r[a3].d[0] = c.r[a2].d[0];
        g.cycles(6);
        c.r[t0].d[0] = c.r[a2].d[0];
        co_await g.invoke(fn::camera_view_construct_with_rig_0015E020, 0x003B7B14u);
    }
    g.write32(object + 80u, u32(made));
    li(c, v1, 1u);
    li(c, v0, g.read32(object + 80u));
    li(c, a0, 400u);
    g.cycles(6);
    g.write8(c.r[v0].w[0] + 228u, u8(c.r[v1].w[0]));
    co_await g.invoke(fn::operator_new_00100590, 0x003B7B2Cu);
    g.cycles(2);
    made = c.r[v0].d[0];
    if (made != 0ull) {
        const std::uint32_t base = u32(made);
        li(c, v1, dato::tv_caja_ventana);
        li(c, v0, f32(1.0f));
        li(c, a0, base + 64u);
        g.write32(base + 388u, c.r[v1].w[0]);
        li(c, a1, 1u);
        for (std::uint32_t offset = 16u; offset < 64u; offset += 4u) {
            g.write32(base + offset, (offset % 16u) == 12u ? c.r[v0].w[0] : 0u);
        }
        g.cycles(19);
        co_await g.invoke(fn::sprite_quad_construct_with_vertex_block_0014AD90, 0x003B7C6Cu);
        g.write32(base + 368u, 0u);
        g.write32(base + 372u, 0u);
        g.write32(base + 376u, 0u);
        g.write32(base + 380u, 0u);
        g.cycles(6);
        g.write8(base + 384u, 0u);
        co_await g.loop(0x003B7B34u);
    }
    g.write32(object + 76u, u32(made));
    g.cycles(3);
    li(c, a0, g.read32(object + 76u));
    co_await g.invoke(fn::object_init_rect_from_global_00189070, 0x003B7B40u);
    g.cycles(2);
    li(c, a0, 16u);
    co_await g.invoke(fn::operator_new_00100590, 0x003B7B48u);
    g.cycles(2);
    made = c.r[v0].d[0];
    if (made != 0ull) {
        g.cycles(2);
        c.r[a0].d[0] = made;
        co_await g.invoke(fn::construct_0014D940, 0x003B7B58u);
    }
    g.write32(object + 84u, u32(made));
    li(c, a1, 512u);
    li(c, a0, g.read32(object + 84u));
    c.r[a2].d[0] = c.r[a1].d[0];
    c.r[a3].d[0] = 0ull;
    g.cycles(7);
    li(c, t0, 1u);
    co_await g.invoke(fn::texture_pair_create_buffers_0014D7B0, 0x003B7B74u);
    g.cycles(2);
    li(c, a0, 120u);
    co_await g.invoke(fn::operator_new_00100590, 0x003B7B7Cu);
    g.cycles(2);
    made = c.r[v0].d[0];
    if (made != 0ull) {
        g.cycles(2);
        c.r[a0].d[0] = made;
        co_await g.invoke(fn::unit_construct_003B6FE0, 0x003B7B8Cu);
    }
    g.write32(object + 68u, u32(made));
    li(c, a0, g.read32(object + 68u));
    g.cycles(4);
    c.r[a1].d[0] = 0ull;
    co_await g.invoke(fn::resource_sets_load_two_if_idle_003B6AD0, 0x003B7B9Cu);
    g.cycles(2);
    li(c, a0, 12u);
    co_await g.invoke(fn::operator_new_00100590, 0x003B7BA4u);
    g.cycles(2);
    made = c.r[v0].d[0];
    if (made != 0ull) {
        g.cycles(2);
        c.r[a0].d[0] = made;
        co_await g.invoke(fn::construct_two_zero_words_with_vtable_003ADFF0, 0x003B7BB4u);
    }
    g.write32(object + 72u, u32(made));
    li(c, a0, g.read32(object + 72u));
    g.cycles(4);
    li(c, a1, 8u);
    co_await g.invoke(fn::object_table_alloc_zeroed_003ADE80, 0x003B7BC4u);
    g.write8(frame + 76u, 0u);
    li(c, a1, 6072u);
    c.r[v0].d[0] = g.read8(frame + 76u);
    li(c, a2, frame + 76u);
    c.r[v0].d[0] = c.r[v0].d[0] | 1ull;
    g.write8(frame + 76u, u8(c.r[v0].w[0]));
    li(c, a0, g.read32(object + 72u));
    g.cycles(9);
    c.r[a3].d[0] = 0ull;
    co_await g.invoke(fn::resource_set_load_003ADD10, 0x003B7BE8u);
    g.cycles(2);
    g.write8(object + 104u, u8(mode));
    co_await g.invoke(fn::return_constant_two_002B5760, 0x003B7BF0u);
    c.r[v1].d[0] = c.r[v0].d[0] & 65535ull;
    g.cycles(3);
    if (c.r[v1].d[0] != 0ull) {
        li(c, v1, 1u);
        g.cycles(3);
        g.write8(object + 112u, u8(c.r[v1].w[0]));
    } else {
        g.write8(object + 112u, 0u);
        g.cycles(1);
    }
    li(c, v1, 1u);
    g.write32(object + 88u, c.r[v1].w[0]);
    g.write16(object, 0u);
    g.cycles(5);
    g.write32(object + 96u, 0u);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_00350EA0: crea la camara del mapa (384 bytes, sprite_construct_0014C240(cam, 1)) en modo_historia::camara_mapa, llama a su
// metodo +20 y a sprite_set_position_0014C5C0(cam, a2), copia el tamano (media palabras +52 y +54) de la entrada a1 del decorado a
// +164/+168 y +180/+184 (alto - 1) con +172 y +176 en 0, guarda la entrada en +160 y llama a sus metodos +36 y +112.
Task create_camera_350ea0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t index = c.r[a1].d[0];
    const std::uint64_t target = c.r[a2].d[0];
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = u32(self);
    const std::uint32_t camera = object + modo_historia::camara_mapa;
    const auto convert = [&]() -> std::uint32_t {
        if (c.r[v0].sd[0] >= 0) {
            c.f[0] = c.r[v0].w[0];
            g.cycles(3);
            return fp::cvt_s_w(c.f[0]);
        }
        li(c, v1, c.r[v0].w[0] >> 1);
        c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
        c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
        c.f[0] = c.r[v1].w[0];
        std::uint32_t value = fp::cvt_s_w(c.f[0]);
        value = fp::ee::add(c.fcr31, value, value);
        g.cycles(7);
        return value;
    };
    g.cycles(11);
    li(c, a0, 384u);
    co_await g.invoke(fn::operator_new_00100590, 0x00350ECCu);
    g.cycles(2);
    const std::uint64_t made = c.r[v0].d[0];
    if (made != 0ull) {
        c.r[a0].d[0] = made;
        g.cycles(3);
        li(c, a1, 1u);
        co_await g.invoke(fn::sprite_construct_0014C240, 0x00350EE0u);
    }
    g.write32(camera, u32(made));
    li(c, a0, g.read32(camera));
    std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + 8u) + 20u);
    g.cycles(6);
    co_await g.invoke(method, 0x00350EF8u);
    li(c, a0, g.read32(camera));
    g.cycles(3);
    c.r[a1].d[0] = target;
    co_await g.invoke(fn::sprite_set_position_0014C5C0, 0x00350F04u);
    li(c, a0, g.read32(object + modo_historia::decorado_mapa));
    c.r[v0].d[0] = index & 65535ull;
    li(c, v1, c.r[v0].w[0] << 6);
    li(c, v0, g.read32(c.r[a0].w[0] + 12u));
    li(c, a0, c.r[v0].w[0] + c.r[v1].w[0]);
    const std::uint32_t entry = c.r[a0].w[0];
    c.r[v0].d[0] = g.read16(entry + 52u);
    g.cycles(8);
    c.f[0] = convert();
    li(c, v0, g.read32(camera));
    g.write32(c.r[v0].w[0] + 164u, c.f[0]);
    c.r[v0].d[0] = g.read16(entry + 54u);
    g.cycles(5);
    c.f[0] = convert();
    li(c, v0, g.read32(camera));
    g.write32(c.r[v0].w[0] + 168u, c.f[0]);
    li(c, v0, g.read32(camera));
    g.write32(c.r[v0].w[0] + 172u, 0u);
    li(c, v0, g.read32(camera));
    g.write32(c.r[v0].w[0] + 176u, 0u);
    c.r[v0].d[0] = g.read16(entry + 52u);
    g.cycles(9);
    c.f[0] = convert();
    li(c, v0, g.read32(camera));
    g.write32(c.r[v0].w[0] + 180u, c.f[0]);
    c.r[v0].d[0] = g.read16(entry + 54u);
    g.cycles(5);
    const std::uint32_t height = convert();
    li(c, v1, f32(1.0f));
    li(c, v0, g.read32(camera));
    c.f[0] = c.r[v1].w[0];
    c.f[0] = fp::ee::sub(c.fcr31, height, c.f[0]);
    g.write32(c.r[v0].w[0] + 184u, c.f[0]);
    li(c, v0, g.read32(camera));
    g.write32(c.r[v0].w[0] + 160u, entry);
    li(c, a0, g.read32(camera));
    method = g.read32(g.read32(c.r[a0].w[0] + 8u) + 36u);
    g.cycles(13);
    co_await g.invoke(method, 0x00351044u);
    g.cycles(2);
    co_await g.invoke(fn::get_game_001363C0, 0x0035104Cu);
    li(c, a1, g.read32(c.r[v0].w[0] + juego::camara_principal));
    g.cycles(3);
    if (c.r[a1].d[0] != 0ull) {
        li(c, a1, c.r[a1].w[0] + camara::gestor_tareas);
        g.cycles(1);
    }
    li(c, a0, g.read32(camera));
    method = g.read32(g.read32(c.r[a0].w[0] + 8u) + 112u);
    g.cycles(5);
    co_await g.invoke(method, 0x00351070u);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// Ayudante de entries_ready_0038E5A0 y FUN_0038EB40: devuelve 1 si task_finish_state_after_2_frames_0013EE30 da 0 o 3 y el metodo +196 (tabla +8) de cada
// una de las +72 entradas de 464 bytes desde +48 da distinto de 0; si no devuelve 0.
Task sm_entries_ready(Guest &g, std::uint32_t back_call, std::uint32_t back_outer, std::uint32_t back_inner,
                      std::uint32_t back_method) {
    Cpu &c = *g.c;
    const std::uint32_t object = c.r[a0].w[0];
    std::uint64_t result = 1ull;
    g.cycles(10);
    co_await g.invoke(fn::task_finish_state_after_2_frames_0013EE30, back_call);
    li(c, v1, 3u);
    g.cycles(3);
    bool ready = true;
    if (c.r[v0].d[0] != c.r[v1].d[0]) {
        g.cycles(2);
        if (c.r[v0].d[0] != 0ull) {
            g.cycles(2);
            ready = false;
        }
    }
    if (ready) {
        g.cycles(2);
    }
    c.r[v0].d[0] = ready ? 1ull : 0ull;
    g.cycles(2);
    if (c.r[v0].d[0] == 0ull) {
        result = 0ull;
        g.cycles(1);
    }
    c.r[v0].d[0] = g.read16(object + 72u);
    c.r[v0].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
    g.cycles(4);
    if (c.r[v0].d[0] != 0ull) {
        std::uint64_t index = 0ull;
        std::uint64_t offset = 0ull;
        g.cycles(1);
        bool again;
        do {
            li(c, v0, g.read32(object + 48u));
            li(c, a0, c.r[v0].w[0] + u32(offset));
            const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + 8u) + 196u);
            g.cycles(6);
            co_await g.invoke(method, back_method);
            g.cycles(2);
            if (c.r[v0].d[0] == 0ull) {
                result = 0ull;
                g.cycles(1);
            }
            c.r[v0].d[0] = g.read16(object + 72u);
            index = word(u32(index) + 1u);
            c.r[v0].d[0] = i64(index) < c.r[v0].sd[0] ? 1ull : 0ull;
            g.cycles(5);
            again = c.r[v0].d[0] != 0ull;
            offset = word(u32(offset) + 464u);
            if (again) {
                co_await g.loop(back_inner);
            }
        } while (again);
        g.cycles(2);
        co_await g.loop(back_outer);
    }
    g.cycles(2);
    c.r[v0].d[0] = result;
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_0038E5A0: comprueba que el mapa y sus entradas esten listos (ver sm_entries_ready).
Task entries_ready_38e5a0(Guest &g) {
    return sm_entries_ready(g, 0x0038E5C8u, 0x0038E608u, 0x0038E614u, 0x0038E62Cu);
}

// FUN_0038EB40: igual que entries_ready_0038E5A0 para otra clase de la misma familia.
Task entries_ready_38eb40(Guest &g) {
    return sm_entries_ready(g, 0x0038EB68u, 0x0038EBA8u, 0x0038EBB4u, 0x0038EBCCu);
}

// FUN_003AB360: devuelve 1 si task_finish_state_after_2_frames_0013EE30 da 0 o 3 y el metodo +24 (tabla +16) del objeto +12 de cada una de las
// +40 entradas de 384 bytes desde +36 da distinto de 0; si no devuelve 0.
Task parts_ready_3ab360(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = c.r[a0].w[0];
    std::uint64_t result = 1ull;
    g.cycles(10);
    co_await g.invoke(fn::task_finish_state_after_2_frames_0013EE30, 0x003AB388u);
    li(c, v1, 3u);
    g.cycles(3);
    bool ready = true;
    if (c.r[v0].d[0] != c.r[v1].d[0]) {
        g.cycles(2);
        if (c.r[v0].d[0] != 0ull) {
            g.cycles(2);
            ready = false;
        }
    }
    if (ready) {
        g.cycles(1);
    }
    g.cycles(2);
    if (!ready) {
        result = 0ull;
        g.cycles(1);
    }
    c.r[v0].d[0] = g.read16(object + objeto_espera_partes::cantidad_partes);
    c.r[v0].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
    g.cycles(4);
    if (c.r[v0].d[0] != 0ull) {
        std::uint64_t index = 0ull;
        std::uint64_t offset = 0ull;
        g.cycles(1);
        bool again;
        do {
            li(c, v0, g.read32(object + objeto_espera_partes::lista_partes));
            li(c, v0, c.r[v0].w[0] + u32(offset));
            li(c, a0, g.read32(c.r[v0].w[0] + 12u));
            const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + 16u) + 24u);
            g.cycles(7);
            co_await g.invoke(method, 0x003AB3ECu);
            g.cycles(2);
            if (c.r[v0].d[0] == 0ull) {
                result = 0ull;
                g.cycles(1);
            }
            c.r[v0].d[0] = g.read16(object + objeto_espera_partes::cantidad_partes);
            index = word(u32(index) + 1u);
            c.r[v0].d[0] = i64(index) < c.r[v0].sd[0] ? 1ull : 0ull;
            g.cycles(5);
            again = c.r[v0].d[0] != 0ull;
            offset = word(u32(offset) + 384u);
            if (again) {
                co_await g.loop(0x003AB3D0u);
            }
        } while (again);
        g.cycles(2);
        co_await g.loop(0x003AB3C4u);
    }
    g.cycles(2);
    c.r[v0].d[0] = result;
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_00351870: reinicia el modo historia; llama a story_record_reset_with_99_255_00334350(self + 200), reinicia las 32 fichas de 448 bytes en
// +224 (255, escalas 100.0 y 1.0, marcas en cero) llamando a fighter_status_initialize_gauges_002B49A0(ficha + 240) por cada una y limpia el
// estado general (escenario 0xFFFF, +14608 = -1, capitulo y paso en cero).
Task story_mode_reset_00351870(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = c.r[a0].w[0];
    g.cycles(7);
    li(c, a0, base + modo_historia::registro_historia);
    co_await g.invoke(fn::story_record_reset_with_99_255_00334350, 0x0035188Cu);
    std::uint64_t index = 0ull;
    g.cycles(1);
    bool again;
    do {
        c.r[a1].d[0] = index & 65535ull;
        li(c, a0, 255u);
        li(c, v0, c.r[a1].w[0] << 3);
        li(c, v1, f32(100.0f));
        li(c, a1, c.r[v0].w[0] - c.r[a1].w[0]);
        li(c, a1, c.r[a1].w[0] << 6);
        li(c, v0, f32(1.0f));
        li(c, a1, c.r[a1].w[0] + base);
        const std::uint32_t entry = c.r[a1].w[0];
        g.write16(entry + 224u, u16(c.r[a0].w[0]));
        g.write16(entry + 226u, 0u);
        li(c, a0, entry + 224u);
        g.write32(entry + 228u, 0u);
        li(c, a0, c.r[a0].w[0] + 16u);
        g.write16(entry + 232u, 0u);
        g.write16(entry + 234u, 0u);
        g.write16(entry + 624u, 0u);
        g.write16(entry + 626u, 0u);
        g.write16(entry + 628u, 0u);
        g.write32(entry + 636u, c.r[v1].w[0]);
        c.f[0] = g.read32(entry + 636u);
        g.write32(entry + 632u, c.f[0]);
        g.write32(entry + 640u, 0u);
        g.write32(entry + 644u, c.r[v0].w[0]);
        g.write32(entry + 648u, c.r[v0].w[0]);
        for (std::uint32_t off = 652u; off <= 656u; ++off) {
            g.write8(entry + off, 0u);
        }
        g.cycles(31);
        g.write8(entry + 657u, 0u);
        co_await g.invoke(fn::fighter_status_initialize_gauges_002B49A0, 0x0035190Cu);
        li(c, v1, u32(index) + 1u);
        index = c.r[v1].d[0] & 65535ull;
        c.r[v1].d[0] = i64(index) < 32ll ? 1ull : 0ull;
        g.cycles(5);
        again = c.r[v1].d[0] != 0ull;
        if (again) {
            co_await g.loop(0x00351890u);
        }
    } while (again);
    c.r[a0].d[0] = 65535ull;
    li(c, v1, 0u - 1u);
    g.write16(base + modo_historia::participantes + configuracion_partida::escenario, u16(c.r[a0].w[0]));
    g.write16(base + modo_historia::participantes + configuracion_partida::tiempo, 0u);
    g.write32(base + 14616u, 0u);
    g.write32(base + 14612u, 0u);
    for (std::uint32_t off = 14606u; off >= 14592u; off -= 2u) {
        g.write16(base + off, 0u);
    }
    g.write16(base + 14608u, u16(c.r[v1].w[0]));
    g.write32(base + 14624u, 0u);
    g.write32(base + 14620u, 0u);
    g.write8(base + 14628u, 0u);
    g.write8(base + 14629u, 0u);
    g.write8(base + 14630u, 0u);
    g.write8(base + modo_historia::termino, 0u);
    g.write8(base + 75u, 0u);
    g.write32(base + modo_historia::capitulo, capitulo_historia::capitulo_inicial);
    g.write16(base + 136u, 0u);
    g.write8(base + 14640u, 0u);
    g.write16(base, 0u);
    g.write16(base + modo_historia::paso, paso_historia::paso_inicial);
    g.cycles(32);
    co_return c.r[v0].d[0];
}

// FUN_00396F20: libera los miembros; si la marca +568 esta puesta la limpia y destruye +76 (metodo +8 de la tabla
// +12); luego destruye +88, +84, +92 y +60 con sus metodos (a1 = 1), libera +80 y +72 con destroy_new_array_00101F90 (con sus
// destructores 0x0014D560 y 0x00140930), limpia y libera +96 y libera +64 y +68 con operator_delete_array_00100380.
Task release_members_00396F20(Guest &g) {
    Cpu &c = *g.c;
    c.r[v0].d[0] = g.read8(c.r[a0].w[0] + escena_fundido_voz_camara::recursos_cargados);
    g.cycles(6);
    const std::uint32_t base = c.r[a0].w[0];
    if (c.r[v0].d[0] != 0ull) {
        g.write8(base + escena_fundido_voz_camara::recursos_cargados, 0u);
        li(c, a0, g.read32(base + escena_fundido_voz_camara::buferes_textura));
        g.cycles(4);
        if (c.r[a0].d[0] != 0ull) {
            std::uint32_t method = g.read32(c.r[a0].w[0] + 12u);
            method = g.read32(method + 8u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(method, 0x0039703Cu);
        }
        g.cycles(2);
        g.write32(base + escena_fundido_voz_camara::buferes_textura, 0u);
        co_await g.loop(0x00396F38u);
    }
    li(c, a0, g.read32(base + 88u));
    g.cycles(3);
    if (c.r[a0].d[0] != 0ull) {
        std::uint32_t method = g.read32(c.r[a0].w[0] + camara_2::tabla_virtual);
        method = g.read32(method + 8u);
        g.cycles(4);
        li(c, a1, 1u);
        co_await g.invoke(method, 0x00396F54u);
    }
    g.write32(base + 88u, 0u);
    li(c, a0, g.read32(base + escena_fundido_voz_camara::vista_3d));
    g.cycles(4);
    if (c.r[a0].d[0] != 0ull) {
        std::uint32_t method = g.read32(c.r[a0].w[0] + 56u);
        method = g.read32(method + 44u);
        g.cycles(4);
        li(c, a1, 1u);
        co_await g.invoke(method, 0x00396F74u);
    }
    g.write32(base + escena_fundido_voz_camara::vista_3d, 0u);
    li(c, a1, 0x00150000u);
    li(c, a0, g.read32(base + escena_fundido_voz_camara::arreglo_texturas));
    g.cycles(5);
    li(c, a1, c.r[a1].w[0] - 10912u);
    co_await g.invoke(fn::destroy_new_array_00101F90, 0x00396F88u);
    g.write32(base + escena_fundido_voz_camara::arreglo_texturas, 0u);
    li(c, a0, g.read32(base + escena_fundido_voz_camara::nodo_menu));
    g.cycles(4);
    if (c.r[a0].d[0] != 0ull) {
        std::uint32_t method = g.read32(c.r[a0].w[0] + 36u);
        method = g.read32(method + 8u);
        g.cycles(4);
        li(c, a1, 1u);
        co_await g.invoke(method, 0x00396FA8u);
    }
    g.write32(base + escena_fundido_voz_camara::nodo_menu, 0u);
    li(c, a0, g.read32(base + escena_fundido_voz_camara::descriptor_nodo));
    g.cycles(4);
    if (c.r[a0].d[0] != 0ull) {
        g.write32(c.r[a0].w[0], 0u);
        g.write32(c.r[a0].w[0] + 4u, 0u);
        g.cycles(4);
        g.write32(c.r[a0].w[0] + 8u, 0u);
        co_await g.invoke(fn::operator_delete_00100400, 0x00396FC8u);
    }
    g.write32(base + escena_fundido_voz_camara::descriptor_nodo, 0u);
    li(c, a0, g.read32(base + escena_fundido_voz_camara::archivo_paquete));
    g.cycles(4);
    if (c.r[a0].d[0] != 0ull) {
        std::uint32_t method = g.read32(c.r[a0].w[0] + 16u);
        method = g.read32(method + 8u);
        g.cycles(4);
        li(c, a1, 1u);
        co_await g.invoke(method, 0x00396FE8u);
    }
    g.write32(base + escena_fundido_voz_camara::archivo_paquete, 0u);
    g.cycles(3);
    li(c, a0, g.read32(base + escena_fundido_voz_camara::memoria_archivo));
    co_await g.invoke(fn::operator_delete_array_00100380, 0x00396FF4u);
    g.write32(base + escena_fundido_voz_camara::memoria_archivo, 0u);
    g.cycles(3);
    li(c, a0, g.read32(base + 68u));
    co_await g.invoke(fn::operator_delete_array_00100380, 0x00397000u);
    g.write32(base + 68u, 0u);
    li(c, a1, 0x00140000u);
    li(c, a0, g.read32(base + escena_fundido_voz_camara::ventanas_dialogo));
    g.cycles(5);
    li(c, a1, c.r[a1].w[0] + 2352u);
    co_await g.invoke(fn::destroy_new_array_00101F90, 0x00397014u);
    g.cycles(2);
    g.write32(base + escena_fundido_voz_camara::ventanas_dialogo, 0u);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_0039AB90: llama al metodo +92 de la tabla +36 del objeto +148 (si existe) y luego al metodo +44 de la tabla
// +8 de cada elemento de las listas +68 (2 de 384 bytes), +112 (cantidad en +120, 384 bytes) y +76 (4 de 208 bytes).
Task update_lists_39ab90(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = c.r[a0].w[0];
    li(c, a0, g.read32(base + panel_ranuras_historia::ventana_hija));
    g.cycles(9);
    if (c.r[a0].d[0] != 0ull) {
        std::uint32_t method = g.read32(c.r[a0].w[0] + ventana_nueve_cortes::tabla_virtual);
        method = g.read32(method + 92u);
        g.cycles(4);
        co_await g.invoke(method, 0x0039ABC4u);
    }
    li(c, v1, g.read32(base + panel_ranuras_historia::sprites_fijos));
    g.cycles(3);
    bool again;
    if (c.r[v1].d[0] != 0ull) {
        std::uint64_t count = 0ull;
        std::uint64_t offset = 0ull;
        g.cycles(2);
        do {
            li(c, v0, g.read32(base + panel_ranuras_historia::sprites_fijos));
            li(c, a0, c.r[v0].w[0] + u32(offset));
            std::uint32_t method = g.read32(c.r[a0].w[0] + 8u);
            method = g.read32(method + 44u);
            g.cycles(6);
            co_await g.invoke(method, 0x0039AC54u);
            count = word(u32(count) + 1u);
            c.r[v1].d[0] = i64(count) < 2ll ? 1ull : 0ull;
            g.cycles(4);
            again = c.r[v1].d[0] != 0ull;
            offset = word(u32(offset) + 384u);
            if (again) {
                co_await g.loop(0x0039AC3Cu);
            }
        } while (again);
        g.cycles(2);
        li(c, v1, g.read32(base + panel_ranuras_historia::sprites_ranuras));
        co_await g.loop(0x0039ABD4u);
    } else {
        li(c, v1, g.read32(base + panel_ranuras_historia::sprites_ranuras));
        g.cycles(1);
    }
    g.cycles(2);
    if (c.r[v1].d[0] != 0ull) {
        c.r[v1].d[0] = g.read16(base + panel_ranuras_historia::cantidad_ranuras);
        const bool positive = 0ll < c.r[v1].sd[0];
        g.cycles(4);
        std::uint64_t count = 0ull;
        if (positive) {
            std::uint64_t offset = 0ull;
            g.cycles(1);
            do {
                li(c, v0, g.read32(base + panel_ranuras_historia::sprites_ranuras));
                li(c, a0, c.r[v0].w[0] + u32(offset));
                std::uint32_t method = g.read32(c.r[a0].w[0] + 8u);
                method = g.read32(method + 44u);
                g.cycles(6);
                co_await g.invoke(method, 0x0039AC08u);
                c.r[v1].d[0] = g.read16(base + panel_ranuras_historia::cantidad_ranuras);
                count = word(u32(count) + 1u);
                c.r[v1].d[0] = i64(count) < c.r[v1].sd[0] ? 1ull : 0ull;
                g.cycles(5);
                again = c.r[v1].d[0] != 0ull;
                offset = word(u32(offset) + 384u);
                if (again) {
                    co_await g.loop(0x0039ABF0u);
                }
            } while (again);
            g.cycles(1);
        }
    }
    li(c, v1, g.read32(base + panel_ranuras_historia::arreglo_paneles));
    g.cycles(3);
    if (c.r[v1].d[0] != 0ull) {
        std::uint64_t count = 0ull;
        std::uint64_t offset = 0ull;
        g.cycles(2);
        do {
            li(c, v0, g.read32(base + panel_ranuras_historia::arreglo_paneles));
            li(c, a0, c.r[v0].w[0] + u32(offset));
            std::uint32_t method = g.read32(c.r[a0].w[0] + 8u);
            method = g.read32(method + 44u);
            g.cycles(6);
            co_await g.invoke(method, 0x0039AC8Cu);
            count = word(u32(count) + 1u);
            c.r[v1].d[0] = i64(count) < 4ll ? 1ull : 0ull;
            g.cycles(4);
            again = c.r[v1].d[0] != 0ull;
            offset = word(u32(offset) + 208u);
            if (again) {
                co_await g.loop(0x0039AC74u);
            }
        } while (again);
        g.cycles(2);
        co_await g.loop(0x0039AC2Cu);
    }
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_003AC2B0: si el byte +104 no es cero aplica el valor +100 al objeto +80 y a cada elemento de la lista +84
// (cantidad en +106, 96 bytes cada uno): si el valor es mayor que cero lo guarda en +64 del objeto, llama a su metodo
// +36 y luego al metodo +28 con a1 = 0; si no, solo llama al metodo +28 con a1 = 1 (tabla +16 del objeto).
Task apply_value_3ac2b0(Guest &g) {
    Cpu &c = *g.c;
    c.r[v1].d[0] = g.read8(c.r[a0].w[0] + seleccion_ranuras_historia::ranuras_construidas);
    g.cycles(9);
    const std::uint32_t base = c.r[a0].w[0];
    if (c.r[v1].d[0] != 0ull) {
        li(c, a0, g.read32(base + 80u));
        g.cycles(3);
        bool skip_load = false;
        if (c.r[a0].d[0] != 0ull) {
            std::uint32_t fp1 = g.read32(base + seleccion_ranuras_historia::progreso_animacion);
            c.f[0] = 0u;
            fpu_compare(c, fp::key(fp1) <= fp::key(c.f[0]));
            g.cycles(6);
            if ((c.fcr31 & kFpuCondition) != 0) {
                std::uint32_t method = g.read32(c.r[a0].w[0] + sprites_escala_unitaria_2::tabla_virtual);
                method = g.read32(method + 28u);
                g.cycles(4);
                li(c, a1, 1u);
                co_await g.invoke(method, 0x003AC308u);
                g.cycles(2);
                li(c, v1, g.read32(base + seleccion_ranuras_historia::arreglo_ranuras));
                skip_load = true;
            } else {
                g.write32(c.r[a0].w[0] + 64u, fp1);
                li(c, a0, g.read32(base + 80u));
                std::uint32_t method = g.read32(c.r[a0].w[0] + sprites_escala_unitaria_2::tabla_virtual);
                method = g.read32(method + 36u);
                g.cycles(6);
                co_await g.invoke(method, 0x003AC328u);
                li(c, a0, g.read32(base + 80u));
                method = g.read32(c.r[a0].w[0] + sprites_escala_unitaria_2::tabla_virtual);
                method = g.read32(method + 28u);
                g.cycles(5);
                c.r[a1].d[0] = 0ull;
                co_await g.invoke(method, 0x003AC33Cu);
            }
        }
        if (!skip_load) {
            li(c, v1, g.read32(base + seleccion_ranuras_historia::arreglo_ranuras));
            g.cycles(1);
        }
        g.cycles(2);
        if (c.r[v1].d[0] != 0ull) {
            c.r[v1].d[0] = g.read16(base + seleccion_ranuras_historia::cantidad_ranuras);
            const bool positive = 0ll < c.r[v1].sd[0];
            g.cycles(4);
            std::uint64_t count = 0ull;
            if (positive) {
                std::uint64_t offset = 0ull;
                g.cycles(1);
                bool again;
                do {
                    const std::uint32_t fp1 = g.read32(base + seleccion_ranuras_historia::progreso_animacion);
                    li(c, v0, g.read32(base + seleccion_ranuras_historia::arreglo_ranuras));
                    c.f[0] = 0u;
                    fpu_compare(c, fp::key(fp1) <= fp::key(c.f[0]));
                    g.cycles(7);
                    const std::uint64_t item = word(c.r[v0].w[0] + u32(offset));
                    const std::uint32_t item_base = u32(item);
                    if ((c.fcr31 & kFpuCondition) == 0) {
                        g.write32(item_base + 64u, fp1);
                        std::uint32_t method = g.read32(item_base + 16u);
                        method = g.read32(method + 36u);
                        g.cycles(5);
                        c.r[a0].d[0] = item;
                        co_await g.invoke(method, 0x003AC3C4u);
                        method = g.read32(item_base + 16u);
                        c.r[a0].d[0] = item;
                        method = g.read32(method + 28u);
                        g.cycles(5);
                        c.r[a1].d[0] = 0ull;
                        co_await g.invoke(method, 0x003AC3D8u);
                        g.cycles(2);
                        co_await g.loop(0x003AC390u);
                    } else {
                        std::uint32_t method = g.read32(item_base + 16u);
                        c.r[a0].d[0] = item;
                        method = g.read32(method + 28u);
                        g.cycles(5);
                        li(c, a1, 1u);
                        co_await g.invoke(method, 0x003AC38Cu);
                        g.cycles(1);
                    }
                    c.r[v1].d[0] = g.read16(base + seleccion_ranuras_historia::cantidad_ranuras);
                    count = word(u32(count) + 1u);
                    c.r[v1].d[0] = i64(count) < c.r[v1].sd[0] ? 1ull : 0ull;
                    g.cycles(5);
                    again = c.r[v1].d[0] != 0ull;
                    offset = word(u32(offset) + 96u);
                    if (again) {
                        co_await g.loop(0x003AC35Cu);
                    }
                } while (again);
                g.cycles(1);
            }
        }
        g.cycles(2);
    }
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_003A71B0: maquina de estados de la escena del mapa: en 1001 llama al metodo +24 del hijo +76/+76 y, si
// devuelve algo, a call_136980_if_set_then_136cf0_00136940; en 1000 llama al metodo +12 de la tabla +388 de +76 y pasa a 1001; en 0 pasa a 10;
// en 10 atiende el subpaso +64 (100: object_reset_rows_update_float_diffs_b_00188E40 con la constante 0x004654D0 y avanza +64; 101: screen_fade_update_00188AC0 con
// 0.3 por el valor de 0x00511710 y, si screen_fade_is_done_00188A10 termina, vuelve +64 a 0) y siempre llama a camera_look_at_with_random_offset_003A7310.
Task step_scene_3a71b0(Guest &g) {
    Cpu &c = *g.c;
    li(c, v1, 1001u);
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t base = u32(self);
    c.r[a0].d[0] = g.read16(base);
    g.cycles(9);
    if (c.r[a0].d[0] != c.r[v1].d[0]) {
        li(c, v1, 1000u);
        g.cycles(3);
        if (c.r[a0].d[0] != c.r[v1].d[0]) {
            li(c, v1, 10u);
            g.cycles(3);
            if (c.r[a0].d[0] != c.r[v1].d[0]) {
                g.cycles(2);
                if (c.r[a0].d[0] != 0ull) {
                    g.cycles(6);
                    co_return c.r[v0].d[0];
                }
                g.write16(base, u16(c.r[v1].w[0]));
                g.cycles(1);
            }
            c.r[v1].d[0] = g.read16(base + tarea_escena_por_pasos::subpaso);
            li(c, v0, paso_fundido_escena::avanza_fundido);
            g.cycles(4);
            const std::uint32_t sub = base + 60u;
            bool direct = false;
            if (c.r[v1].d[0] != c.r[v0].d[0]) {
                li(c, v0, paso_fundido_escena::inicia_fundido);
                g.cycles(3);
                if (c.r[v1].d[0] != c.r[v0].d[0]) {
                    g.cycles(2);
                    if (c.r[v1].d[0] != paso_fundido_escena::sin_fundido) {
                        g.cycles(2);
                        c.r[a0].d[0] = self;
                        direct = true;
                    }
                } else {
                    g.cycles(2);
                    co_await g.invoke(fn::get_game_001363C0, 0x003A7234u);
                    li(c, a1, g.read32(c.r[v0].w[0] + juego::camara_principal));
                    g.cycles(3);
                    if (c.r[a1].d[0] != 0ull) {
                        li(c, a1, c.r[a1].w[0] + camara::gestor_tareas);
                        g.cycles(1);
                    }
                    li(c, v0, 0x00460000u);
                    c.f[12] = g.read32(c.r[v0].w[0] + 21712u);  // dato paso_fundido_pantalla
                    g.cycles(4);
                    li(c, a0, g.read32(base + tarea_escena_por_pasos::fundido_pantalla));
                    co_await g.invoke(fn::object_reset_rows_update_float_diffs_b_00188E40, 0x003A7254u);
                    c.r[v0].d[0] = g.read16(sub + 4u);
                    li(c, v0, c.r[v0].w[0] + 1u);
                    g.cycles(4);
                    g.write16(sub + 4u, u16(c.r[v0].w[0]));
                }
            } else {
                li(c, v0, 0x00510000u);
                li(c, v1, f32(0.3f));
                c.f[0] = g.read32(c.r[v0].w[0] + 5904u);  // dato paso_tiempo_combate
                const std::uint32_t fp1 = c.r[v1].w[0];
                li(c, a0, g.read32(base + tarea_escena_por_pasos::fundido_pantalla));
                g.cycles(8);
                c.f[12] = fp::ee::mul(c.fcr31, fp1, c.f[0]);
                co_await g.invoke(fn::screen_fade_update_00188AC0, 0x003A7284u);
                g.cycles(2);
                li(c, a0, g.read32(base + tarea_escena_por_pasos::fundido_pantalla));
                co_await g.invoke(fn::screen_fade_is_done_00188A10, 0x003A728Cu);
                g.cycles(2);
                if (c.r[v0].d[0] != 0ull) {
                    g.write16(sub + 4u, 0u);
                    g.cycles(1);
                }
            }
            if (!direct) {
                c.r[a0].d[0] = self;
                g.cycles(1);
            }
            g.cycles(2);
            co_await g.invoke(fn::camera_look_at_with_random_offset_003A7310, 0x003A72A4u);
            g.cycles(7);
            co_return c.r[v0].d[0];
        }
        li(c, a0, g.read32(base + tarea_escena_por_pasos::fundido_pantalla));
        std::uint32_t method = g.read32(c.r[a0].w[0] + 388u);
        method = g.read32(method + 12u);
        g.cycles(5);
        co_await g.invoke(method, 0x003A72C0u);
        c.r[v0].d[0] = g.read16(base);
        li(c, v0, c.r[v0].w[0] + 1u);
        g.write16(base, u16(c.r[v0].w[0]));
        g.cycles(3);
    }
    li(c, v0, g.read32(base + tarea_escena_por_pasos::fundido_pantalla));
    li(c, a0, g.read32(c.r[v0].w[0] + 76u));
    std::uint32_t method = g.read32(c.r[a0].w[0] + 16u);
    method = g.read32(method + 24u);
    g.cycles(6);
    co_await g.invoke(method, 0x003A72E4u);
    g.cycles(2);
    if (c.r[v0].d[0] != 0ull) {
        g.cycles(2);
        c.r[a0].d[0] = self;
        co_await g.invoke(fn::call_136980_if_set_then_136cf0_00136940, 0x003A72F4u);
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_00376DB0: tras fighter_control_dispatch_by_fighter_action_002B0F20 sincroniza tres opciones del objeto con FUN_002B15F0: la bandera +81 compara el
// texto de copy_short_from_source_at_16818_00377000 con gp-29640 (fighter_turn_to_rival_usual_angle_0029F3F0 con 1.0 y set_short_at_76_00376FD0 con 7, o -1 si no), la bandera +82 con
// gp-29636 (set_short_at_78_00376FA0 con 1 o 0), la bandera +83 elige set_byte_12_if_float_8_is_zero_00292F80 o clear_fields_from_4_to_15_00292FD0, y si el valor de
// get_float_at_92_00376F70 es menor que 1.0 lo fija en 1.0 con story_set_float_92_capped_200_00376F40; termina con empty_control_refresh_stub_002B1950.
Task sync_options_376db0(Guest &g) {
    Cpu &c = *g.c;
    g.cycles(6);
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t base = u32(self);
    co_await g.invoke(fn::fighter_control_dispatch_by_fighter_action_002B0F20, 0x00376DC8u);
    c.r[v0].d[0] = g.read8(base + 81u);
    g.cycles(3);
    bool direct = false;
    if (c.r[v0].d[0] != 0ull) {
        g.cycles(2);
        c.r[a0].d[0] = self;
        co_await g.invoke(fn::control_get_fighter_002B15F0, 0x00376DDCu);
        c.r[a1].d[0] = c.r[v0].d[0];
        g.cycles(3);
        li(c, a0, c.r[sp].w[0] + 60u);
        co_await g.invoke(fn::copy_short_from_source_at_16818_00377000, 0x00376DE8u);
        li(c, a0, c.r[sp].w[0] + 60u);
        g.cycles(3);
        li(c, a1, c.r[gp].w[0] - 29640u);
        co_await g.invoke(fn::are_first_halfwords_different_00376FE0, 0x00376DF4u);
        g.cycles(2);
        if (c.r[v0].d[0] != 0ull) {
            g.cycles(2);
            c.r[a0].d[0] = self;
            co_await g.invoke(fn::control_get_fighter_002B15F0, 0x00376E04u);
            c.r[a0].d[0] = c.r[v0].d[0];
            li(c, v0, f32(1.0f));
            c.f[12] = c.r[v0].w[0];
            g.cycles(5);
            co_await g.invoke(fn::fighter_turn_to_rival_usual_angle_0029F3F0, 0x00376E18u);
            c.r[a0].d[0] = self;
            g.cycles(3);
            li(c, a1, 7u);
            co_await g.invoke(fn::set_short_at_76_00376FD0, 0x00376E24u);
            g.cycles(2);
            c.r[v0].d[0] = g.read8(base + 82u);
            direct = true;
        }
    } else {
        c.r[a0].d[0] = self;
        g.cycles(3);
        li(c, a1, 0u - 1u);
        co_await g.invoke(fn::set_short_at_76_00376FD0, 0x00376E38u);
    }
    if (!direct) {
        c.r[v0].d[0] = g.read8(base + 82u);
        g.cycles(1);
    }
    g.cycles(2);
    direct = false;
    if (c.r[v0].d[0] != 0ull) {
        g.cycles(2);
        c.r[a0].d[0] = self;
        co_await g.invoke(fn::control_get_fighter_002B15F0, 0x00376E4Cu);
        c.r[a1].d[0] = c.r[v0].d[0];
        g.cycles(3);
        li(c, a0, c.r[sp].w[0] + 56u);
        co_await g.invoke(fn::copy_short_from_source_at_16818_00377000, 0x00376E58u);
        li(c, a0, c.r[sp].w[0] + 56u);
        g.cycles(3);
        li(c, a1, c.r[gp].w[0] - 29636u);
        co_await g.invoke(fn::are_halfwords_at_0_equal_00376FB0, 0x00376E64u);
        g.cycles(2);
        if (c.r[v0].d[0] != 0ull) {
            c.r[a0].d[0] = self;
            g.cycles(3);
            li(c, a1, 1u);
            co_await g.invoke(fn::set_short_at_78_00376FA0, 0x00376E78u);
            g.cycles(2);
            c.r[a0].d[0] = self;
            direct = true;
        }
    } else {
        c.r[a0].d[0] = self;
        g.cycles(3);
        c.r[a1].d[0] = 0ull;
        co_await g.invoke(fn::set_short_at_78_00376FA0, 0x00376E8Cu);
    }
    if (!direct) {
        c.r[a0].d[0] = self;
        g.cycles(1);
    }
    g.cycles(2);
    co_await g.invoke(fn::control_get_fighter_002B15F0, 0x00376E98u);
    g.cycles(2);
    c.r[a0].d[0] = c.r[v0].d[0];
    co_await g.invoke(fn::get_address_at_offset_17744_00376F90, 0x00376EA0u);
    const std::uint64_t opts = c.r[v0].d[0];
    c.r[v0].d[0] = g.read8(base + 83u);
    g.cycles(4);
    if (c.r[v0].d[0] != 0ull) {
        g.cycles(2);
        c.r[a0].d[0] = opts;
        co_await g.invoke(fn::get_halfword_at_14_00376F80, 0x00376EB8u);
        c.r[v0].d[0] = c.r[v0].d[0] & 65535ull;
        c.r[a0].d[0] = opts;
        c.r[a1].d[0] = c.r[v0].d[0];
        g.cycles(5);
        c.r[a1].d[0] = c.r[a1].d[0] < 1ull ? 1ull : 0ull;
        co_await g.invoke(fn::bba_charge_set_held_00292F80, 0x00376ECCu);
        g.cycles(2);
        c.r[a0].d[0] = self;
    } else {
        g.cycles(2);
        c.r[a0].d[0] = opts;
        co_await g.invoke(fn::clear_fields_from_4_to_15_00292FD0, 0x00376EDCu);
        c.r[a0].d[0] = self;
        g.cycles(1);
    }
    g.cycles(2);
    co_await g.invoke(fn::control_get_fighter_002B15F0, 0x00376EE8u);
    g.cycles(2);
    li(c, a0, c.r[v0].w[0] + 16224u);
    co_await g.invoke(fn::get_float_at_92_00376F70, 0x00376EF0u);
    li(c, v0, f32(1.0f));
    const std::uint32_t one = c.r[v0].w[0];
    fpu_compare(c, fp::key(c.f[0]) < fp::key(one));
    g.cycles(6);
    if ((c.fcr31 & kFpuCondition) != 0) {
        g.cycles(2);
        c.r[a0].d[0] = self;
        co_await g.invoke(fn::control_get_fighter_002B15F0, 0x00376F10u);
        li(c, a0, c.r[v0].w[0] + 16224u);
        li(c, v0, f32(1.0f));
        c.f[12] = c.r[v0].w[0];
        g.cycles(5);
        co_await g.invoke(fn::story_set_float_92_capped_200_00376F40, 0x00376F24u);
    }
    g.cycles(2);
    c.r[a0].d[0] = self;
    co_await g.invoke(fn::empty_control_refresh_stub_002B1950, 0x00376F2Cu);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_0039F220: avanza el tiempo +64 (guarda el anterior en +68) en f12 / 2, sin pasar de 0x7EFFFFFF, y recorre la
// lista de marcas de 8 bytes elegida por +72 en la tabla 0x00407FB0 (termina con una marca negativa): las que caen
// en (+68, +64] disparan un efecto con 2 * marca[+4] (call_329470_by_flag_0013B880 con el byte +6 si marca[+2] es 0 y call_359360_then_329460_0013B820
// da 0; call_3294d0_by_value_0013B930 si no).
Task fire_marks_39f220(Guest &g) {
    Cpu &c = *g.c;
    li(c, a1, 0x00400000u);
    li(c, a1, c.r[a1].w[0] + 32688u);
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t base = u32(self);
    c.r[a2].d[0] = g.read16(base + revelado_historia::indice_marcas);
    c.r[v1].d[0] = g.read8(base + revelado_historia::marcas_activas);
    li(c, a0, c.r[a2].w[0] << 2);
    li(c, a0, c.r[a1].w[0] + c.r[a0].w[0]);
    g.cycles(14);
    std::uint32_t mark = g.read32(c.r[a0].w[0]);
    if (c.r[v1].d[0] != 0ull) {
        std::uint32_t fp2 = g.read32(base + revelado_historia::tiempo_marcas);
        li(c, v1, f32(0.5f));
        const std::uint32_t fp3 = c.r[v1].w[0];
        std::uint32_t fp1 = 0u;
        c.r[v1].d[0] = word(0x7EFFFFFFu);
        c.f[0] = c.r[v1].w[0];
        g.write32(base + revelado_historia::tiempo_marcas_previo, fp2);
        fp2 = g.read32(base + revelado_historia::tiempo_marcas);
        c.facc = fp::ee::add(c.fcr31, fp1, fp2);
        fp1 = fp::ee::madd(c.fcr31, c.facc, fp3, c.f[12]);
        fpu_compare(c, fp::key(fp1) < fp::key(c.f[0]));
        g.cycles(14);
        g.write32(base + revelado_historia::tiempo_marcas, fp1);
        if ((c.fcr31 & kFpuCondition) == 0) {
            g.cycles(2);
            g.write32(base + revelado_historia::tiempo_marcas, c.f[0]);
            co_await g.loop(0x0039F290u);
        }
        c.r[v1].sd[0] = i16(g.read16(mark));
        g.cycles(3);
        if (c.r[v1].sd[0] >= 0) {
            bool again = false;
            do {
                fp1 = c.r[v1].w[0];
                c.f[0] = g.read32(base + revelado_historia::tiempo_marcas_previo);
                fp1 = fp::cvt_s_w(fp1);
                fpu_compare(c, fp::key(c.f[0]) <= fp::key(fp1));
                g.cycles(6);
                if ((c.fcr31 & kFpuCondition) != 0) {
                    c.f[0] = g.read32(base + revelado_historia::tiempo_marcas);
                    fpu_compare(c, fp::key(c.f[0]) < fp::key(fp1));
                    g.cycles(4);
                    if ((c.fcr31 & kFpuCondition) == 0) {
                        c.r[v1].sd[0] = i16(g.read16(mark + 4u));
                        li(c, v0, f32(2.0f));
                        c.f[0] = c.r[v0].w[0];
                        c.r[v0].d[0] = g.read8(mark + 2u);
                        fp1 = c.r[v1].w[0];
                        fp1 = fp::cvt_s_w(fp1);
                        g.cycles(9);
                        const std::uint32_t fp20 = fp::ee::mul(c.fcr31, c.f[0], fp1);
                        bool done = false;
                        if (c.r[v0].d[0] == 0ull) {
                            g.cycles(2);
                            co_await g.invoke(fn::get_pads_00135C90, 0x0039F2F0u);
                            c.r[a0].d[0] = c.r[v0].d[0];
                            g.cycles(3);
                            c.r[a1].d[0] = 0ull;
                            co_await g.invoke(fn::pad_get_port_state_0013B240, 0x0039F2FCu);
                            g.cycles(2);
                            c.r[a0].d[0] = c.r[v0].d[0];
                            co_await g.invoke(fn::call_359360_then_329460_0013B820, 0x0039F304u);
                            g.cycles(2);
                            if (c.r[v0].d[0] == 0ull) {
                                g.cycles(2);
                                co_await g.invoke(fn::get_pads_00135C90, 0x0039F314u);
                                c.r[a0].d[0] = c.r[v0].d[0];
                                g.cycles(3);
                                c.r[a1].d[0] = 0ull;
                                co_await g.invoke(fn::pad_get_port_state_0013B240, 0x0039F320u);
                                c.r[a1].d[0] = g.read8(mark + 6u);
                                c.f[12] = fp20;
                                g.cycles(4);
                                c.r[a0].d[0] = c.r[v0].d[0];
                                co_await g.invoke(fn::call_329470_by_flag_0013B880, 0x0039F330u);
                                g.cycles(2);
                                done = true;
                            }
                        }
                        if (!done) {
                            g.cycles(2);
                            co_await g.invoke(fn::get_pads_00135C90, 0x0039F340u);
                            c.r[a0].d[0] = c.r[v0].d[0];
                            g.cycles(3);
                            c.r[a1].d[0] = 0ull;
                            co_await g.invoke(fn::pad_get_port_state_0013B240, 0x0039F34Cu);
                            c.f[12] = fp20;
                            g.cycles(3);
                            c.r[a0].d[0] = c.r[v0].d[0];
                            co_await g.invoke(fn::call_3294d0_by_value_0013B930, 0x0039F358u);
                        }
                    }
                }
                mark = mark + 8u;
                c.r[v1].sd[0] = i16(g.read16(mark));
                g.cycles(4);
                again = c.r[v1].sd[0] >= 0;
                if (again) {
                    co_await g.loop(0x0039F29Cu);
                }
            } while (again);
        }
        g.cycles(2);
    } else {
        g.cycles(1);
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_003AAD50: recorre la lista de pares de bytes (valor, umbral) de la tabla 0x00407F00 indexada por a0 hasta el
// -1, sacando un numero con random_next_mt19937_001AF5B0 modulo 100 por cada par; cuando queda por debajo del umbral acepta el valor
// salvo que sea 10, 13, 16 o 19 y la razon f13/f12 no pase 0.85, 0.65 o 0.5 (el 19 con a1 = 4 se acepta igual).
// Devuelve el valor aceptado, o -1.
Task pick_value_3aad50(Guest &g) {
    Cpu &c = *g.c;
    c.r[v0].d[0] = c.r[a0].d[0] & 65535ull;
    li(c, v1, c.r[v0].w[0] << 2);
    li(c, v0, 0x00400000u);
    li(c, v0, c.r[v0].w[0] + 32512u);
    li(c, v0, c.r[v0].w[0] + c.r[v1].w[0]);
    std::uint32_t list = g.read32(c.r[v0].w[0]);
    std::uint64_t result = word(0u - 1u);
    c.r[v0].sd[0] = i8(g.read8(list));
    g.cycles(16);
    const std::uint32_t ratio = fp::ee::div(c.fcr31, c.f[13], c.f[12]);
    if (c.r[v0].d[0] != result) {
        const std::uint64_t mode = c.r[a1].d[0] & 65535ull;
        g.cycles(1);
        bool again = false;
        do {
            g.cycles(2);
            co_await g.invoke(fn::random_next_mt19937_001AF5B0, 0x003AADA4u);
            li(c, v1, 100u);
            mmi::divu(c, 0, c.r[v0].w[0], c.r[v1].w[0]);
            c.r[v1].d[0] = c.hi.d[0];
            c.r[v0].sd[0] = i8(g.read8(list + 1u));
            c.r[v1].d[0] = c.r[v1].d[0] << 56;
            c.r[v1].d[0] = u64(c.r[v1].sd[0] >> 56);
            const bool below = c.r[v1].sd[0] < c.r[v0].sd[0];
            g.cycles(9);
            if (below) {
                c.r[v1].sd[0] = i8(g.read8(list));
                li(c, v0, 10u);
                g.cycles(4);
                const bool is10 = c.r[v1].d[0] == c.r[v0].d[0];
                c.r[a0].d[0] = 1ull;
                if (is10) {
                    c.r[v0].d[0] = word(0x3F59999Au);
                    c.f[0] = c.r[v0].w[0];
                    fpu_compare(c, fp::key(ratio) <= fp::key(c.f[0]));
                    g.cycles(7);
                    if ((c.fcr31 & kFpuCondition) == 0) {
                        c.r[a0].d[0] = 0ull;
                        g.cycles(1);
                    }
                }
                li(c, v0, 13u);
                g.cycles(3);
                if (c.r[v1].d[0] == c.r[v0].d[0]) {
                    c.r[v0].d[0] = word(0x3F266666u);
                    c.f[0] = c.r[v0].w[0];
                    fpu_compare(c, fp::key(ratio) <= fp::key(c.f[0]));
                    g.cycles(7);
                    if ((c.fcr31 & kFpuCondition) == 0) {
                        c.r[a0].d[0] = 0ull;
                        g.cycles(2);
                    }
                }
                li(c, v0, 16u);
                g.cycles(3);
                if (c.r[v1].d[0] == c.r[v0].d[0]) {
                    li(c, v0, f32(0.5f));
                    c.f[0] = c.r[v0].w[0];
                    fpu_compare(c, fp::key(ratio) <= fp::key(c.f[0]));
                    g.cycles(6);
                    if ((c.fcr31 & kFpuCondition) == 0) {
                        c.r[a0].d[0] = 0ull;
                        g.cycles(1);
                    }
                }
                li(c, v0, 19u);
                g.cycles(3);
                if (c.r[v1].d[0] == c.r[v0].d[0]) {
                    li(c, v0, f32(0.5f));
                    c.f[0] = c.r[v0].w[0];
                    fpu_compare(c, fp::key(ratio) <= fp::key(c.f[0]));
                    g.cycles(6);
                    bool keep = false;
                    if ((c.fcr31 & kFpuCondition) != 0) {
                        li(c, v0, 4u);
                        g.cycles(3);
                        keep = mode == c.r[v0].d[0];
                    }
                    if (!keep) {
                        c.r[a0].d[0] = 0ull;
                        g.cycles(2);
                    }
                }
                g.cycles(2);
                if (c.r[a0].d[0] != 0ull) {
                    result = c.r[v1].d[0] << 56;
                    g.cycles(3);
                    result = u64(i64(result) >> 56);
                    co_await g.loop(0x003AAD90u);
                    g.cycles(2);
                    c.r[v0].d[0] = result;
                    g.cycles(7);
                    co_return c.r[v0].d[0];
                }
            }
            list = list + 2u;
            li(c, v0, 0u - 1u);
            c.r[v1].sd[0] = i8(g.read8(list));
            g.cycles(5);
            again = c.r[v1].d[0] != c.r[v0].d[0];
            if (again) {
                co_await g.loop(0x003AAD9Cu);
            }
        } while (again);
        g.cycles(2);
        co_await g.loop(0x003AAD90u);
    }
    g.cycles(2);
    c.r[v0].d[0] = result;
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_003A9A00: libera los recursos del objeto: +88 con destroy_new_array_00101F90, cada puntero de la lista +100 (cantidad en +84)
// y la lista misma con operator_delete_array_00100380, igual con +116 (cantidad en +120), +124 y +108 con destroy_new_array_00101F90, y llama al
// metodo de liberacion (a1 = 1) de +128 (tabla +12, +8), +104 (tabla +144, +8) y +136 (tabla +56, +44); deja todo en 0.
Task release_all_003A9A00(Guest &g) {
    Cpu &c = *g.c;
    li(c, a1, 0x00220000u);
    const std::uint32_t base = c.r[a0].w[0];
    li(c, a0, g.read32(base + cinematica_historia_efectos::arreglo_efectos));
    g.cycles(10);
    li(c, a1, c.r[a1].w[0] + 12208u);
    co_await g.invoke(fn::destroy_new_array_00101F90, 0x003A9A28u);
    g.write32(base + cinematica_historia_efectos::arreglo_efectos, 0u);
    li(c, v0, g.read32(base + 100u));
    g.cycles(4);
    if (c.r[v0].d[0] != 0ull) {
        c.r[v0].d[0] = g.read16(base + cinematica_historia_efectos::cantidad_efectos);
        const bool positive = 0ll < c.r[v0].sd[0];
        g.cycles(4);
        if (positive) {
            std::uint64_t count = 0ull;
            std::uint64_t offset = 0ull;
            g.cycles(1);
            bool again;
            do {
                li(c, v0, g.read32(base + 100u));
                li(c, v0, c.r[v0].w[0] + u32(offset));
                g.cycles(4);
                li(c, a0, g.read32(c.r[v0].w[0]));
                co_await g.invoke(fn::operator_delete_array_00100380, 0x003A9A5Cu);
                li(c, v0, g.read32(base + 100u));
                count = word(u32(count) + 1u);
                li(c, v0, c.r[v0].w[0] + u32(offset));
                g.write32(c.r[v0].w[0], 0u);
                c.r[v0].d[0] = g.read16(base + cinematica_historia_efectos::cantidad_efectos);
                c.r[v0].d[0] = i64(count) < c.r[v0].sd[0] ? 1ull : 0ull;
                g.cycles(8);
                again = c.r[v0].d[0] != 0ull;
                offset = word(u32(offset) + 4u);
                if (again) {
                    co_await g.loop(0x003A9A4Cu);
                }
            } while (again);
            g.cycles(1);
        }
    }
    g.cycles(2);
    li(c, a0, g.read32(base + 100u));
    co_await g.invoke(fn::operator_delete_array_00100380, 0x003A9A88u);
    g.write32(base + 100u, 0u);
    li(c, v0, g.read32(base + 116u));
    g.cycles(4);
    if (c.r[v0].d[0] != 0ull) {
        c.r[v0].d[0] = g.read16(base + cinematica_historia_efectos::cantidad_texturas);
        const bool positive = 0ll < c.r[v0].sd[0];
        g.cycles(4);
        if (positive) {
            std::uint64_t count = 0ull;
            std::uint64_t offset = 0ull;
            g.cycles(1);
            bool again;
            do {
                li(c, v0, g.read32(base + 116u));
                li(c, v0, c.r[v0].w[0] + u32(offset));
                g.cycles(4);
                li(c, a0, g.read32(c.r[v0].w[0]));
                co_await g.invoke(fn::operator_delete_array_00100380, 0x003A9ABCu);
                li(c, v0, g.read32(base + 116u));
                count = word(u32(count) + 1u);
                li(c, v0, c.r[v0].w[0] + u32(offset));
                g.write32(c.r[v0].w[0], 0u);
                c.r[v0].d[0] = g.read16(base + cinematica_historia_efectos::cantidad_texturas);
                c.r[v0].d[0] = i64(count) < c.r[v0].sd[0] ? 1ull : 0ull;
                g.cycles(8);
                again = c.r[v0].d[0] != 0ull;
                offset = word(u32(offset) + 4u);
                if (again) {
                    co_await g.loop(0x003A9AACu);
                }
            } while (again);
            g.cycles(1);
        }
        g.cycles(2);
        li(c, a0, g.read32(base + 116u));
        co_await g.invoke(fn::operator_delete_array_00100380, 0x003A9AE8u);
        g.write32(base + 116u, 0u);
        g.cycles(1);
    }
    li(c, a0, g.read32(base + 124u));
    li(c, a1, 0x00150000u);
    g.cycles(4);
    li(c, a1, c.r[a1].w[0] - 10912u);
    co_await g.invoke(fn::destroy_new_array_00101F90, 0x003A9AFCu);
    g.write32(base + 124u, 0u);
    li(c, a0, g.read32(base + 128u));
    g.cycles(4);
    if (c.r[a0].d[0] != 0ull) {
        std::uint32_t method = g.read32(c.r[a0].w[0] + 12u);
        method = g.read32(method + 8u);
        g.cycles(4);
        li(c, a1, 1u);
        co_await g.invoke(method, 0x003A9B1Cu);
    }
    g.write32(base + 128u, 0u);
    li(c, a1, 0x00170000u);
    li(c, a0, g.read32(base + 108u));
    g.cycles(5);
    li(c, a1, c.r[a1].w[0] + 19840u);
    co_await g.invoke(fn::destroy_new_array_00101F90, 0x003A9B30u);
    g.write32(base + 108u, 0u);
    li(c, a0, g.read32(base + cinematica_historia_efectos::capa_camara));
    g.cycles(4);
    if (c.r[a0].d[0] != 0ull) {
        std::uint32_t method = g.read32(c.r[a0].w[0] + 144u);
        method = g.read32(method + 8u);
        g.cycles(4);
        li(c, a1, 1u);
        co_await g.invoke(method, 0x003A9B50u);
    }
    g.write32(base + cinematica_historia_efectos::capa_camara, 0u);
    li(c, a0, g.read32(base + cinematica_historia_efectos::escena_hija));
    g.cycles(4);
    if (c.r[a0].d[0] != 0ull) {
        std::uint32_t method = g.read32(c.r[a0].w[0] + 56u);
        method = g.read32(method + 44u);
        g.cycles(4);
        li(c, a1, 1u);
        co_await g.invoke(method, 0x003A9B70u);
    }
    g.write32(base + cinematica_historia_efectos::escena_hija, 0u);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_0039FCF0: destructor. Si el objeto no es nulo restaura las tablas de la clase (0x004D0370 y vecinas), destruye
// el miembro +944 (metodo +16 de su tabla +44), luego +880 con destroy_00152C50, pone las tablas base (0x004BA3D0 y
// vecinas), llama al metodo +12 de la tabla +276 y destruye +704 (destroy_001501D0), +288 (destroy_003190F0) y la base
// (model_destroy_with_list_and_members_0014DC70); despues destruye +992 (metodo +12 de su tabla +16) si a1 no es cero y libera el objeto con
// operator_delete_00100400 si a1 (16 bits con signo) es positivo. Devuelve el objeto.
Task destruct_0039FCF0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint64_t flag = c.r[a1].d[0];
    const std::uint32_t base = u32(self);
    g.cycles(7);
    if (self == 0ull) {
        g.cycles(2);
        c.r[v0].d[0] = self;
        g.cycles(5);
        co_return c.r[v0].d[0];
    }
    li(c, v0, 0x004D0000u + 880u);
    g.write32(base + modelo_efecto_historia::tabla_virtual, c.r[v0].w[0]);
    li(c, t0, g.read32(base + modelo_efecto_historia::puntero_base_virtual));
    li(c, t1, 0x004D0000u + 1040u);
    li(c, a3, 0x004D0000u + 952u);
    li(c, a2, 0x004D0000u + 984u);
    li(c, a1, 0x004D0000u + 1008u);
    li(c, v1, 0x004D0000u + 1020u);
    li(c, v0, base + modelo_efecto_historia::base_virtual);
    li(c, a0, base + 944u);
    g.write32(c.r[t0].w[0] + 16u, c.r[t1].w[0]);
    g.write32(base + modelo_efecto_historia::tabla_virtual_parte_1, c.r[a3].w[0]);
    g.write32(base + modelo_efecto_historia::tabla_virtual_parte_2, c.r[a2].w[0]);
    g.write32(base + modelo_efecto_historia::tabla_virtual_parte_3, c.r[a1].w[0]);
    g.write32(base + modelo_efecto_historia::tabla_virtual_contenedor, c.r[v1].w[0]);
    li(c, v1, g.read32(base + modelo_efecto_historia::puntero_base_virtual));
    li(c, v0, c.r[v0].w[0] - c.r[v1].w[0]);
    g.cycles(25);
    const bool member = c.r[a0].d[0] != 0ull;
    g.write32(c.r[v1].w[0] + 20u, c.r[v0].w[0]);
    if (member) {
        li(c, v0, 0x004C0000u - 1680u);
        g.write32(base + modelo_efecto_historia::tabla_virtual_contenedor, c.r[v0].w[0]);
        std::uint32_t method = g.read32(c.r[a0].w[0] + 44u);
        method = g.read32(method + 16u);
        g.cycles(7);
        co_await g.invoke(method, 0x0039FE64u);
        g.cycles(2);
        li(c, a0, base + 880u);
        co_await g.loop(0x0039FD74u);
    } else {
        li(c, a0, base + 880u);
        g.cycles(1);
    }
    g.cycles(2);
    c.r[a1].d[0] = 0ull;
    co_await g.invoke(fn::destroy_00152C50, 0x0039FD7Cu);
    g.cycles(2);
    if (self != 0ull) {
        li(c, v0, 0x004C0000u - 23600u);
        g.write32(base + modelo_efecto_historia::tabla_virtual, c.r[v0].w[0]);
        li(c, a2, g.read32(base + modelo_efecto_historia::puntero_base_virtual));
        li(c, a3, 0x004C0000u - 23472u);
        li(c, a1, 0x004C0000u - 23528u);
        li(c, v1, 0x004C0000u - 23496u);
        li(c, v0, base + 880u);
        g.write32(c.r[a2].w[0] + 16u, c.r[a3].w[0]);
        g.write32(base + modelo_efecto_historia::tabla_virtual_parte_1, c.r[a1].w[0]);
        g.write32(base + modelo_efecto_historia::tabla_virtual_parte_2, c.r[v1].w[0]);
        li(c, v1, g.read32(base + modelo_efecto_historia::puntero_base_virtual));
        li(c, v0, c.r[v0].w[0] - c.r[v1].w[0]);
        g.write32(c.r[v1].w[0] + 20u, c.r[v0].w[0]);
        std::uint32_t method = g.read32(base + modelo_efecto_historia::tabla_virtual);
        method = g.read32(method + 12u);
        g.cycles(21);
        c.r[a0].d[0] = self;
        co_await g.invoke(method, 0x0039FDD8u);
        li(c, a0, base + 704u);
        g.cycles(3);
        c.r[a1].d[0] = 0ull;
        co_await g.invoke(fn::destroy_001501D0, 0x0039FDE4u);
        li(c, a0, base + 288u);
        g.cycles(3);
        c.r[a1].d[0] = 0ull;
        co_await g.invoke(fn::destroy_003190F0, 0x0039FDF0u);
        c.r[a0].d[0] = self;
        g.cycles(3);
        c.r[a1].d[0] = 0ull;
        co_await g.invoke(fn::model_destroy_with_list_and_members_0014DC70, 0x0039FDFCu);
        g.cycles(2);
    }
    g.cycles(2);
    if (flag == 0ull) {
        co_await g.loop(0x0039FE28u);
    } else {
        g.cycles(2);
        li(c, a0, base + modelo_efecto_historia::base_virtual);
        co_await g.loop(0x0039FE04u);
        g.cycles(2);
        if (c.r[a0].d[0] != 0ull) {
            li(c, v0, 0x004C0000u - 26128u);
            g.write32(base + 1008u, c.r[v0].w[0]);
            std::uint32_t method = g.read32(c.r[a0].w[0] + 16u);
            method = g.read32(method + 12u);
            g.cycles(7);
            co_await g.invoke(method, 0x0039FE28u);
        }
    }
    c.r[v0].d[0] = u64(i64(flag << 48) >> 48);
    g.cycles(4);
    if (c.r[v0].sd[0] > 0) {
        g.cycles(2);
        c.r[a0].d[0] = self;
        co_await g.invoke(fn::operator_delete_00100400, 0x0039FE40u);
    }
    g.cycles(2);
    c.r[v0].d[0] = self;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_003519A0: constructor del modo historia. Llama a task_construct_00136ED0 (a1 = 1536), pone las tablas 0x004C36C0/C8/D4 y
// luego 0x004CE1E0/E8/F4, el paso +60 en 0 y limpia los campos +64 a +156; inicia +200 con story_record_reset_with_99_255_00334350 y +224 con
// construct_array_001020B0 (32 participantes de 448 bytes, fighter_status_initialize_gauges_002B49A0 sobre +16 de cada uno tras ponerle 255 y sus valores
// iniciales 100.0 y 1.0); deja el escenario en 65535, el tiempo en 0 y limpia +14576 a +14641. Devuelve el objeto.
Task story_mode_construct_003519A0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t base = u32(self);
    li(c, a1, 1536u);
    g.cycles(8);
    co_await g.invoke(fn::task_construct_00136ED0, 0x003519C0u);
    g.write32(base + modo_historia::tabla_virtual, 0x004C0000u + 14016u);
    g.write32(base + modo_historia::tabla_virtual_base_comun, 0x004C0000u + 14024u);
    g.write32(base + modo_historia::tabla_virtual_hija, 0x004C0000u + 14036u);
    li(c, a0, 0x004D0000u - 7712u);
    g.write16(base + modo_historia::paso, paso_historia::paso_inicial);
    g.write32(base + modo_historia::tabla_virtual, c.r[a0].w[0]);
    li(c, v1, 0x004D0000u - 7704u);
    li(c, v0, 0x004D0000u - 7692u);
    g.write32(base + modo_historia::tabla_virtual_base_comun, c.r[v1].w[0]);
    g.write32(base + modo_historia::tabla_virtual_hija, c.r[v0].w[0]);
    li(c, a0, base + modo_historia::registro_historia);
    g.write32(base + 64u, 0u);
    g.write32(base + modo_historia::capitulo, capitulo_historia::capitulo_inicial);
    g.write8(base + modo_historia::bandera, 0u);
    g.write8(base + modo_historia::con_carrera, 0u);
    g.write8(base + modo_historia::termino, 0u);
    g.write8(base + 75u, 0u);
    for (std::uint32_t off = 76u; off <= 132u; off += 4u) {
        g.write32(base + off, 0u);
    }
    g.write32(base + modo_historia::textura_mapa, 0u);
    g.write32(base + modo_historia::fundido, 0u);
    g.write32(base + 148u, 0u);
    g.write32(base + modo_historia::camara_mapa, 0u);
    g.cycles(47);
    g.write32(base + modo_historia::decorado_mapa, 0u);
    co_await g.invoke(fn::story_record_reset_with_99_255_00334350, 0x00351A7Cu);
    const std::uint64_t setup = word(base + modo_historia::participantes);
    const std::uint32_t players = u32(setup);
    c.r[a0].d[0] = setup;
    li(c, a1, 0x00220000u + 9296u);
    li(c, a2, 0x00220000u + 9184u);
    li(c, a3, 448u);
    li(c, t0, 32u);
    g.cycles(10);
    g.write32(base + 212u, 0u);
    co_await g.invoke(fn::construct_array_001020B0, 0x00351AA4u);
    std::uint64_t index = 0ull;
    g.cycles(1);
    bool again;
    do {
        const std::uint32_t idx = u32(index & 65535ull);
        li(c, a0, 255u);
        li(c, v1, f32(100.0f));
        li(c, v0, f32(1.0f));
        li(c, a1, players + (((idx << 3) - idx) << 6));
        const std::uint32_t entry = c.r[a1].w[0];
        g.write16(entry, u16(c.r[a0].w[0]));
        g.write16(entry + 2u, 0u);
        li(c, a0, entry + 16u);
        g.write32(entry + 4u, 0u);
        g.write16(entry + 8u, 0u);
        g.write16(entry + 10u, 0u);
        g.write16(entry + 400u, 0u);
        g.write16(entry + 402u, 0u);
        g.write16(entry + 404u, 0u);
        g.write32(entry + 412u, c.r[v1].w[0]);
        g.write32(entry + 408u, c.r[v1].w[0]);
        g.write32(entry + 416u, 0u);
        g.write32(entry + 420u, c.r[v0].w[0]);
        g.write32(entry + 424u, c.r[v0].w[0]);
        for (std::uint32_t off = 428u; off <= 432u; ++off) {
            g.write8(entry + off, 0u);
        }
        g.cycles(29);
        g.write8(entry + 433u, 0u);
        co_await g.invoke(fn::fighter_status_initialize_gauges_002B49A0, 0x00351B1Cu);
        li(c, v0, u32(index) + 1u);
        index = c.r[v0].d[0] & 65535ull;
        c.r[v0].d[0] = i64(index) < 32ll ? 1ull : 0ull;
        g.cycles(5);
        again = c.r[v0].d[0] != 0ull;
        if (again) {
            co_await g.loop(0x00351AA8u);
        }
    } while (again);
    c.r[v1].d[0] = 65535ull;
    c.r[v0].d[0] = self;
    g.write16(players + configuracion_partida::escenario, u16(c.r[v1].w[0]));
    g.write16(players + configuracion_partida::tiempo, 0u);
    g.write32(base + 14576u, 0u);
    g.write32(base + modo_historia::tutorial, 0u);
    g.write32(base + 14584u, 0u);
    g.write32(base + modo_historia::reproductor, 0u);
    g.write8(base + 14628u, 0u);
    g.write8(base + 14629u, 0u);
    g.write8(base + 14630u, 0u);
    g.write32(base + modo_historia::resultado, 0u);
    g.write8(base + 14641u, 0u);
    g.cycles(19);
    co_return c.r[v0].d[0];
}

// FUN_003A6F00: limpia +76 a +88 y libera los recursos del objeto: +112, +172 y +180 con destroy_new_array_00101F90; el metodo de
// liberacion (a1 = 1) de +176 (tabla +44, +8), +192 (tabla +16, +8), +204 y +208 (tabla +32, +8); los 5 punteros desde
// +124 con operator_delete_array_00100380; los 2 objetos desde +196 (tabla +12, +8) y desde +184 (tabla +60, +8) y los 2 punteros desde
// +216 con operator_delete_array_00100380. Deja todo en 0.
Task release_all_003A6F00(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = c.r[a0].w[0];
    li(c, a1, 0x003A0000u);
    g.write32(base + 76u, 0u);
    g.write32(base + 80u, 0u);
    g.write32(base + efecto_historia_secuencia::recurso_movimiento, 0u);
    g.write32(base + 84u, 0u);
    li(c, a0, g.read32(base + efecto_historia_secuencia::arreglo_modelos_efecto));
    g.cycles(14);
    li(c, a1, c.r[a1].w[0] - 784u);
    co_await g.invoke(fn::destroy_new_array_00101F90, 0x003A6F38u);
    g.write32(base + efecto_historia_secuencia::arreglo_modelos_efecto, 0u);
    li(c, a0, g.read32(base + 176u));
    g.cycles(4);
    if (c.r[a0].d[0] != 0ull) {
        std::uint32_t method = g.read32(c.r[a0].w[0] + 44u);
        method = g.read32(method + 8u);
        g.cycles(4);
        li(c, a1, 1u);
        co_await g.invoke(method, 0x003A6F58u);
    }
    g.write32(base + 176u, 0u);
    li(c, a0, g.read32(base + 192u));
    g.cycles(4);
    if (c.r[a0].d[0] != 0ull) {
        std::uint32_t method = g.read32(c.r[a0].w[0] + 16u);
        method = g.read32(method + 8u);
        g.cycles(4);
        li(c, a1, 1u);
        co_await g.invoke(method, 0x003A6F78u);
    }
    g.write32(base + 192u, 0u);
    li(c, a0, g.read32(base + 204u));
    g.cycles(4);
    if (c.r[a0].d[0] != 0ull) {
        std::uint32_t method = g.read32(c.r[a0].w[0] + 32u);
        method = g.read32(method + 8u);
        g.cycles(4);
        li(c, a1, 1u);
        co_await g.invoke(method, 0x003A6F98u);
    }
    g.write32(base + 204u, 0u);
    li(c, a0, g.read32(base + 208u));
    g.cycles(4);
    if (c.r[a0].d[0] != 0ull) {
        std::uint32_t method = g.read32(c.r[a0].w[0] + 32u);
        method = g.read32(method + 8u);
        g.cycles(4);
        li(c, a1, 1u);
        co_await g.invoke(method, 0x003A6FB8u);
    }
    g.write32(base + 208u, 0u);
    li(c, a1, 0x00150000u);
    li(c, a0, g.read32(base + efecto_historia_secuencia::arreglo_modelos));
    g.cycles(5);
    li(c, a1, c.r[a1].w[0] - 4848u);
    co_await g.invoke(fn::destroy_new_array_00101F90, 0x003A6FCCu);
    g.write32(base + efecto_historia_secuencia::arreglo_modelos, 0u);
    li(c, a1, 0x00150000u);
    li(c, a0, g.read32(base + 180u));
    g.cycles(5);
    li(c, a1, c.r[a1].w[0] + 11344u);
    co_await g.invoke(fn::destroy_new_array_00101F90, 0x003A6FE0u);
    g.write32(base + 180u, 0u);
    std::uint64_t count = 0ull;
    std::uint32_t slot = base;
    g.cycles(3);
    bool again;
    do {
        g.cycles(2);
        li(c, a0, g.read32(slot + 124u));
        co_await g.invoke(fn::operator_delete_array_00100380, 0x003A6FF4u);
        count = word(u32(count) + 1u);
        g.write32(slot + 124u, 0u);
        c.r[v0].d[0] = i64(count) < 5ll ? 1ull : 0ull;
        g.cycles(5);
        again = c.r[v0].d[0] != 0ull;
        slot += 4u;
        if (again) {
            co_await g.loop(0x003A6FECu);
        }
    } while (again);
    count = 0ull;
    slot = base;
    g.cycles(2);
    do {
        li(c, a0, g.read32(slot + 196u));
        g.cycles(3);
        if (c.r[a0].d[0] != 0ull) {
            std::uint32_t method = g.read32(c.r[a0].w[0] + 12u);
            method = g.read32(method + 8u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(method, 0x003A702Cu);
            g.cycles(1);
        }
        g.write32(slot + 196u, 0u);
        li(c, a0, g.read32(slot + 184u));
        g.cycles(4);
        if (c.r[a0].d[0] != 0ull) {
            std::uint32_t method = g.read32(c.r[a0].w[0] + 60u);
            method = g.read32(method + 8u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(method, 0x003A7050u);
        }
        count = word(u32(count) + 1u);
        g.write32(slot + 184u, 0u);
        c.r[v0].d[0] = i64(count) < 2ll ? 1ull : 0ull;
        g.cycles(5);
        again = c.r[v0].d[0] != 0ull;
        slot += 4u;
        if (again) {
            co_await g.loop(0x003A7010u);
        }
    } while (again);
    count = 0ull;
    slot = base;
    g.cycles(1);
    do {
        g.cycles(2);
        li(c, a0, g.read32(slot + 216u));
        co_await g.invoke(fn::operator_delete_array_00100380, 0x003A7070u);
        count = word(u32(count) + 1u);
        g.write32(slot + 216u, 0u);
        c.r[v1].d[0] = i64(count) < 2ll ? 1ull : 0ull;
        g.cycles(5);
        again = c.r[v1].d[0] != 0ull;
        slot += 4u;
        if (again) {
            co_await g.loop(0x003A7068u);
        }
    } while (again);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_0039AA10: devuelve 1 si todo esta listo. Consulta el metodo +96 de la tabla +36 del objeto +148, el metodo +24 de
// la tabla +16 del objeto +12 de las 2 entradas de 384 bytes de la lista +68, de las entradas (cantidad en la media
// palabra +120) de la lista +112 y de las 4 entradas de 208 bytes de la lista +76; si alguno devuelve 0 el resultado
// es 0.
Task check_ready_39aa10(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = c.r[a0].w[0];
    std::uint64_t ready = 1ull;
    li(c, a0, g.read32(base + panel_ranuras_historia::ventana_hija));
    g.cycles(10);
    if (c.r[a0].d[0] != 0ull) {
        std::uint32_t method = g.read32(c.r[a0].w[0] + ventana_nueve_cortes::tabla_virtual);
        method = g.read32(method + 96u);
        g.cycles(4);
        co_await g.invoke(method, 0x0039AA48u);
        g.cycles(2);
        if (c.r[v0].d[0] == 0ull) {
            ready = 0ull;
            g.cycles(1);
        }
    }
    li(c, v0, g.read32(base + panel_ranuras_historia::sprites_fijos));
    g.cycles(3);
    if (c.r[v0].d[0] != 0ull) {
        std::uint64_t count = 0ull;
        std::uint32_t offset = 0u;
        g.cycles(2);
        bool again;
        do {
            li(c, v0, g.read32(base + panel_ranuras_historia::sprites_fijos) + offset);
            li(c, a0, g.read32(c.r[v0].w[0] + 12u));
            std::uint32_t method = g.read32(c.r[a0].w[0] + 16u);
            method = g.read32(method + 24u);
            g.cycles(7);
            co_await g.invoke(method, 0x0039AAF8u);
            g.cycles(2);
            if (c.r[v0].d[0] == 0ull) {
                ready = 0ull;
                g.cycles(2);
            }
            count = word(u32(count) + 1u);
            c.r[v0].d[0] = i64(count) < 2ll ? 1ull : 0ull;
            g.cycles(4);
            again = c.r[v0].d[0] != 0ull;
            offset += 384u;
            if (again) {
                co_await g.loop(0x0039AADCu);
            }
        } while (again);
        g.cycles(2);
        li(c, v0, g.read32(base + panel_ranuras_historia::sprites_ranuras));
        co_await g.loop(0x0039AA64u);
    } else {
        li(c, v0, g.read32(base + panel_ranuras_historia::sprites_ranuras));
        g.cycles(1);
    }
    g.cycles(2);
    if (c.r[v0].d[0] != 0ull) {
        c.r[v0].d[0] = g.read16(base + panel_ranuras_historia::cantidad_ranuras);
        const bool positive = 0ll < c.r[v0].sd[0];
        g.cycles(4);
        if (positive) {
            std::uint64_t count = 0ull;
            std::uint32_t offset = 0u;
            g.cycles(1);
            bool again;
            do {
                li(c, v0, g.read32(base + panel_ranuras_historia::sprites_ranuras) + offset);
                li(c, a0, g.read32(c.r[v0].w[0] + 12u));
                std::uint32_t method = g.read32(c.r[a0].w[0] + 16u);
                method = g.read32(method + 24u);
                g.cycles(7);
                co_await g.invoke(method, 0x0039AA9Cu);
                g.cycles(2);
                if (c.r[v0].d[0] == 0ull) {
                    ready = 0ull;
                    g.cycles(1);
                }
                c.r[v0].d[0] = g.read16(base + panel_ranuras_historia::cantidad_ranuras);
                count = word(u32(count) + 1u);
                c.r[v0].d[0] = i64(count) < c.r[v0].sd[0] ? 1ull : 0ull;
                g.cycles(5);
                again = c.r[v0].d[0] != 0ull;
                offset += 384u;
                if (again) {
                    co_await g.loop(0x0039AA80u);
                }
            } while (again);
            g.cycles(1);
        }
    }
    li(c, v0, g.read32(base + panel_ranuras_historia::arreglo_paneles));
    g.cycles(3);
    if (c.r[v0].d[0] != 0ull) {
        std::uint64_t count = 0ull;
        std::uint32_t offset = 0u;
        g.cycles(2);
        bool again;
        do {
            li(c, v0, g.read32(base + panel_ranuras_historia::arreglo_paneles) + offset);
            li(c, a0, g.read32(c.r[v0].w[0] + 12u));
            std::uint32_t method = g.read32(c.r[a0].w[0] + 16u);
            method = g.read32(method + 24u);
            g.cycles(7);
            co_await g.invoke(method, 0x0039AB44u);
            g.cycles(2);
            if (c.r[v0].d[0] == 0ull) {
                ready = 0ull;
                g.cycles(1);
            }
            count = word(u32(count) + 1u);
            c.r[v0].d[0] = i64(count) < 4ll ? 1ull : 0ull;
            g.cycles(4);
            again = c.r[v0].d[0] != 0ull;
            offset += 208u;
            if (again) {
                co_await g.loop(0x0039AB28u);
            }
        } while (again);
        g.cycles(2);
        co_await g.loop(0x0039AACCu);
    }
    g.cycles(2);
    c.r[v0].d[0] = ready;
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_003B68B0: crea los recursos del objeto. Reserva 1040 bytes con operator_new_array_00100480 y arma 16 elementos de 64 bytes con
// construct_new_array_001022A0 (guardado en +64). Abre un lector en la pila (file_request_construct_00154D40, tabla 0x004BA650) sobre el archivo 1 de +84
// (entry_method_24_then_3ada60_003ADB20 y request_bind_header_00153FE0) y carga los 16 elementos con call_0014cfd0_0014cd50_0014CFD0 (a1 = datos + desplazamiento i, a2 = +60,
// a3 = i). Cierra el lector (clear_fields_then_154ca0_00154110 y file_request_destruct_00154CD0). Luego reserva 1552 bytes y arma 4 elementos de 384 bytes
// (guardado en +68); a cada uno le llama el metodo +20 de su tabla +8, set_float_at_12_0015F010 sobre +192 con f12 = 1.0,
// member_48_mode_0_1_bis_0014C6E0 y el metodo +44.
Task build_parts_3b68b0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = c.r[a0].w[0];
    li(c, a0, 1040u);
    g.cycles(12);
    co_await g.invoke(fn::operator_new_array_00100480, 0x003B68E0u);
    g.cycles(2);
    std::uint64_t block = c.r[v0].d[0];
    if (c.r[v0].d[0] != 0ull) {
        c.r[a1].sd[0] = i32(0x00150000u);
        c.r[a2].sd[0] = i32(0x00150000u);
        c.r[a0].d[0] = block;
        li(c, a1, c.r[a1].w[0] - 10816u);
        li(c, a2, c.r[a2].w[0] - 10912u);
        li(c, a3, 64u);
        g.cycles(8);
        li(c, t0, 16u);
        co_await g.invoke(fn::construct_new_array_001022A0, 0x003B6908u);
        block = c.r[v0].d[0];
        g.cycles(1);
    }
    li(c, a0, c.r[sp].w[0] + 128u);
    g.cycles(3);
    g.write32(base + menu_historia_por_pasos::arreglo_texturas, u32(block));
    co_await g.invoke(fn::file_request_construct_00154D40, 0x003B6918u);
    c.r[v0].sd[0] = i32(0x004C0000u);
    const std::uint32_t frame = c.r[sp].w[0];
    const std::uint32_t data = frame + 148u;
    const std::uint32_t offsets = frame + 152u;
    const std::uint32_t reader = frame + 144u;
    li(c, v0, c.r[v0].w[0] - 22960u);  // dato tv_peticion_archivo
    g.write32(frame + 156u, 0u);
    g.write16(frame + 160u, 0u);
    g.write32(reader, c.r[v0].w[0]);
    g.write32(data, 0u);
    g.write32(offsets, 0u);
    g.write16(frame + 162u, 0u);
    li(c, a0, g.read32(base + menu_historia_por_pasos::conjunto_recursos));
    g.cycles(14);
    li(c, a1, 1u);
    co_await g.invoke(fn::entry_method_24_then_3ada60_003ADB20, 0x003B6950u);
    c.r[a1].d[0] = c.r[v0].d[0];
    g.cycles(3);
    li(c, a0, c.r[sp].w[0] + 128u);
    co_await g.invoke(fn::request_bind_header_00153FE0, 0x003B695Cu);
    std::uint64_t index = 0ull;
    std::uint32_t slot = 0u;
    std::uint32_t element = 0u;
    g.cycles(3);
    bool again;
    do {
        li(c, v1, g.read32(data));
        c.r[a3].d[0] = index;
        li(c, a0, g.read32(base + menu_historia_por_pasos::arreglo_texturas));
        c.r[t0].d[0] = 0ull;
        li(c, v0, g.read32(offsets));
        li(c, a2, g.read32(base + 60u));
        li(c, v1, c.r[v1].w[0] + slot);
        li(c, v1, g.read32(c.r[v1].w[0]));
        li(c, a0, c.r[a0].w[0] + element);
        g.cycles(11);
        li(c, a1, c.r[v0].w[0] + c.r[v1].w[0]);
        co_await g.invoke(fn::call_0014cfd0_0014cd50_0014CFD0, 0x003B6994u);
        index = word(u32(index) + 1u);
        slot += 4u;
        c.r[v0].d[0] = i64(index) < 16ll ? 1ull : 0ull;
        g.cycles(5);
        again = c.r[v0].d[0] != 0ull;
        element += 64u;
        if (again) {
            co_await g.loop(0x003B6968u);
        }
    } while (again);
    g.cycles(2);
    c.r[v0].sd[0] = i32(0x004C0000u);
    li(c, a0, c.r[sp].w[0] + 128u);
    li(c, v0, c.r[v0].w[0] - 22960u);  // dato tv_peticion_archivo
    g.cycles(4);
    g.write32(reader, c.r[v0].w[0]);
    co_await g.invoke(fn::clear_fields_then_154ca0_00154110, 0x003B6A58u);
    li(c, a0, c.r[sp].w[0] + 128u);
    g.cycles(3);
    c.r[a1].d[0] = 0ull;
    co_await g.invoke(fn::file_request_destruct_00154CD0, 0x003B6A64u);
    g.cycles(2);
    co_await g.loop(0x003B69B0u);
    g.cycles(2);
    li(c, a0, 1552u);
    co_await g.invoke(fn::operator_new_array_00100480, 0x003B69B8u);
    g.cycles(2);
    block = c.r[v0].d[0];
    if (c.r[v0].d[0] != 0ull) {
        c.r[a1].sd[0] = i32(0x00150000u);
        c.r[a2].sd[0] = i32(0x00150000u);
        c.r[a0].d[0] = block;
        li(c, a1, c.r[a1].w[0] - 15808u);
        li(c, a2, c.r[a2].w[0] - 16208u);
        li(c, a3, 384u);
        g.cycles(8);
        li(c, t0, 4u);
        co_await g.invoke(fn::construct_new_array_001022A0, 0x003B69E0u);
        block = c.r[v0].d[0];
        g.cycles(1);
    }
    g.write32(base + menu_historia_por_pasos::arreglo_sprites, u32(block));
    std::uint64_t count = 0ull;
    std::uint32_t offset = 0u;
    g.cycles(3);
    do {
        li(c, v0, g.read32(base + menu_historia_por_pasos::arreglo_sprites));
        const std::uint64_t part = word(c.r[v0].w[0] + offset);
        const std::uint32_t object = u32(part);
        std::uint32_t method = g.read32(object + 8u);
        method = g.read32(method + 20u);
        g.cycles(6);
        c.r[a0].d[0] = part;
        co_await g.invoke(method, 0x003B6A08u);
        c.r[v0].sd[0] = i32(f32(1.0f));
        c.f[12] = c.r[v0].w[0];
        g.cycles(4);
        li(c, a0, object + 192u);
        co_await g.invoke(fn::set_float_at_12_0015F010, 0x003B6A18u);
        g.cycles(2);
        c.r[a0].d[0] = part;
        co_await g.invoke(fn::member_48_mode_0_1_bis_0014C6E0, 0x003B6A20u);
        method = g.read32(object + 8u);
        method = g.read32(method + 44u);
        g.cycles(4);
        c.r[a0].d[0] = part;
        co_await g.invoke(method, 0x003B6A30u);
        count = word(u32(count) + 1u);
        c.r[v1].d[0] = i64(count) < 4ll ? 1ull : 0ull;
        g.cycles(4);
        again = c.r[v1].d[0] != 0ull;
        offset += 384u;
        if (again) {
            co_await g.loop(0x003B69F0u);
        }
    } while (again);
    g.cycles(11);
    co_return c.r[v0].d[0];
}

// FUN_00398790: arma el objeto de escena. Guarda a1 en la media palabra +156, limpia +60, reserva 20 bytes (+148) con
// operator_new_array_00100480 y los llena con 4 punteros a los datos de resource_entry_address_00379B50 segun la tabla de medias palabras 0x0047F380
// (el quinto queda en 0). Crea con operator_new_00100590 (188 bytes) y construct_00258030 un objeto (+144) con tablas 0x004CFF50,
// 0x004CFF58, 0x004CFF64 y 0x004CFFA0; lo prepara con el metodo +184 (get_nested_offset_table_entry_00379C70 y get_child_60_word_144_00379B40), el metodo +144,
// menu_list_position_scroll_indicator_00256A00 (4), menu_list_set_cursor_index_00138900 sobre +164 con +156, set_child_flag_byte_and_copy_vec4_002569D0 (1) y set_state_2_then_methods_0025A0F0. Deja +152 = 0, +153 = 1,
// +154 = 0.
Task build_scene_398790(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = c.r[a0].w[0];
    g.write16(base + 156u, u16(c.r[a1].w[0]));
    g.write32(base + 60u, 0u);
    g.cycles(9);
    li(c, a0, 20u);
    co_await g.invoke(fn::operator_new_array_00100480, 0x003987B4u);
    g.write32(base + 148u, c.r[v0].w[0]);
    li(c, v0, g.read32(c.r[gp].w[0] - gp_::puntero_estado_mapa_historia));
    g.cycles(4);
    li(c, a0, g.read32(c.r[v0].w[0] + escena_historia::tarea_unidades));
    co_await g.invoke(fn::resource_entry_address_00379B50, 0x003987C4u);
    const std::uint32_t data = c.r[v0].w[0];
    const std::uint32_t table = 0x00480000u - 3200u;
    // mismo orden que el original: la lista se relee de +148 antes de cada escritura
    std::uint32_t list = g.read32(base + 148u);
    std::uint32_t at0 = (g.read16(table) << 1) + data;
    std::uint32_t at1 = g.read16(table + 2u);
    std::uint32_t at0v = g.read16(at0 + 2u) << 1;
    std::uint32_t at2 = g.read16(table + 4u);
    const std::uint32_t p0 = data + at0v;
    at1 = (at1 << 1) + data;
    g.write32(list, p0);
    std::uint32_t at1v = g.read16(at1 + 2u);
    at2 = (at2 << 1) + data;
    std::uint32_t at3 = g.read16(table + 6u);
    list = g.read32(base + 148u);
    const std::uint32_t p1 = data + (at1v << 1);
    at3 = (at3 << 1) + data;
    g.write32(list + 4u, p1);
    const std::uint32_t at2v = g.read16(at2 + 2u);
    list = g.read32(base + 148u);
    const std::uint32_t p2 = data + (at2v << 1);
    g.write32(list + 8u, p2);
    const std::uint32_t last = g.read16(at3 + 2u) << 1;
    const std::uint32_t list3 = g.read32(base + 148u);
    g.write32(list3 + 12u, data + last);
    list = g.read32(base + 148u);
    li(c, a0, 188u);
    li(c, t0, p0);
    li(c, a3, p1);
    li(c, a2, p2);
    li(c, a1, last);
    li(c, v1, list3);
    li(c, v0, list);
    g.cycles(40);
    g.write32(list + 16u, 0u);
    co_await g.invoke(fn::operator_new_00100590, 0x00398864u);
    g.cycles(2);
    const std::uint64_t made = c.r[v0].d[0];
    if (made != 0ull) {
        const std::uint32_t object = u32(made);
        g.cycles(2);
        c.r[a0].d[0] = made;
        co_await g.invoke(fn::construct_00258030, 0x0039894Cu);
        g.write32(object + 56u, 0x004D0000u - 176u);
        g.write32(object + 20u, 0x004D0000u - 168u);
        g.write32(object + 36u, 0x004D0000u - 156u);
        li(c, v1, 0x004D0000u - 156u);
        li(c, v0, 0x004D0000u - 96u);
        g.cycles(13);
        g.write32(object + 72u, c.r[v0].w[0]);
        co_await g.loop(0x0039886Cu);
    }
    g.write32(base + 144u, u32(made));
    li(c, a1, 46u);
    li(c, v0, g.read32(c.r[gp].w[0] - gp_::puntero_estado_mapa_historia));
    const std::uint64_t owner = word(g.read32(c.r[v0].w[0] + escena_historia::tarea_unidades));
    g.cycles(6);
    c.r[a0].d[0] = owner;
    co_await g.invoke(fn::get_nested_offset_table_entry_00379C70, 0x00398884u);
    c.r[a0].d[0] = owner;
    g.cycles(3);
    const std::uint64_t first = c.r[v0].d[0];
    co_await g.invoke(fn::get_child_60_word_144_00379B40, 0x00398890u);
    li(c, a0, g.read32(base + 144u));
    li(c, a2, 1u);
    li(c, a3, g.read32(base + 148u));
    c.r[t1].d[0] = first;
    c.r[t2].d[0] = c.r[v0].d[0];
    c.r[a1].d[0] = 0ull;
    std::uint32_t method = g.read32(c.r[a0].w[0] + 56u);
    method = g.read32(method + 184u);
    g.cycles(10);
    c.r[t0].d[0] = c.r[a2].d[0];
    co_await g.invoke(method, 0x003988B8u);
    g.write32(c.r[sp].w[0] + 48u, 0u);
    g.write32(c.r[sp].w[0] + 52u, 0u);
    li(c, a0, g.read32(base + 144u));
    method = g.read32(c.r[a0].w[0] + 56u);
    method = g.read32(method + 144u);
    g.cycles(7);
    li(c, a1, c.r[sp].w[0] + 48u);
    co_await g.invoke(method, 0x003988D4u);
    li(c, a0, g.read32(base + 144u));
    g.cycles(3);
    li(c, a1, 4u);
    co_await g.invoke(fn::menu_list_position_scroll_indicator_00256A00, 0x003988E0u);
    li(c, v0, g.read32(base + 144u));
    li(c, v1, 1u);
    g.write8(c.r[v0].w[0] + 163u, 0u);
    li(c, v0, g.read32(base + 144u));
    g.write8(c.r[v0].w[0] + 178u, u8(c.r[v1].w[0]));
    li(c, v0, g.read32(base + 144u));
    c.r[a1].d[0] = g.read16(base + 156u);
    g.cycles(9);
    li(c, a0, c.r[v0].w[0] + 164u);
    co_await g.invoke(fn::menu_list_set_cursor_index_00138900, 0x00398904u);
    li(c, a0, g.read32(base + 144u));
    g.cycles(3);
    li(c, a1, 1u);
    co_await g.invoke(fn::set_child_flag_byte_and_copy_vec4_002569D0, 0x00398910u);
    li(c, v0, g.read32(c.r[gp].w[0] - gp_::puntero_estado_mapa_historia));
    li(c, v0, g.read32(c.r[v0].w[0] + escena_historia::tarea_unidades));
    li(c, a1, g.read32(c.r[v0].w[0] + tarea_cuatro_unidades::vista_camara_a));
    g.cycles(5);
    if (c.r[a1].d[0] != 0ull) {
        li(c, a1, c.r[a1].w[0] + camara_2::gestor_tareas_dibujo);
        g.cycles(1);
    }
    g.cycles(2);
    li(c, a0, g.read32(base + 144u));
    co_await g.invoke(fn::set_state_2_then_methods_0025A0F0, 0x00398930u);
    g.write8(base + 152u, 0u);
    li(c, v1, 1u);
    g.write8(base + 153u, u8(c.r[v1].w[0]));
    g.cycles(5);
    g.write8(base + 154u, 0u);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_003750F0: leccion 4 del tutorial (paso en +160). Paso 0: pone +104 = 10 y +106 = 12, muestra el texto con
// tutorial_show_text_00375BB0 y avanza. Paso 1: si el bit 0 del byte +504 de la ventana (+84) esta activo detiene la voz +100 con
// update_fade_001CF3B0 (si no es -1) y suma 1 a +104; si pasa de +106 llama al metodo +376 de la ventana y avanza, si no
// muestra el texto +104 (a2 = 2). Paso 2: si el metodo +364 de la ventana da distinto de 0 pasa a la leccion 13
// (paso 0) y reinicia con team_get_fighter_0028A510 y fighter_status_initialize_gauges_002B49A0 a los luchadores de los equipos +276 y +408 del combate.
Task tutorial_step_04_skipped_003750F0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t base = u32(self);
    li(c, v1, paso_leccion::espera_cierre_ventana);
    c.r[a1].d[0] = g.read16(base + tutorial::paso_leccion);
    g.cycles(9);
    if (c.r[a1].d[0] != c.r[v1].d[0]) {
        li(c, a2, paso_leccion::avanza_dialogo);
        g.cycles(3);
        if (c.r[a1].d[0] != c.r[a2].d[0]) {
            g.cycles(2);
            if (c.r[a1].d[0] != paso_leccion::muestra_textos_iniciales) {
                g.cycles(2);
            } else {
                li(c, v1, 10u);
                li(c, v0, 12u);
                g.write16(base + tutorial::texto_actual, u16(c.r[v1].w[0]));
                g.write16(base + tutorial::texto_final, u16(c.r[v0].w[0]));
                g.cycles(6);
                c.r[a1].d[0] = g.read16(base + tutorial::texto_actual);
                co_await g.invoke(fn::tutorial_show_text_00375BB0, 0x00375148u);
                c.r[v1].d[0] = g.read16(base + tutorial::paso_leccion);
                li(c, v1, c.r[v1].w[0] + 1u);
                g.cycles(4);
                g.write16(base + tutorial::paso_leccion, u16(c.r[v1].w[0]));
            }
        } else {
            li(c, v1, g.read32(base + tutorial::ventana_texto));
            c.r[v1].d[0] = g.read8(c.r[v1].w[0] + ventana_texto::banderas);
            c.r[v1].d[0] = c.r[v1].d[0] & 1ull;
            const bool pressed = c.r[v1].d[0] != 0ull;
            g.cycles(6);
            if (pressed) {
                li(c, a0, g.read32(base + tutorial::indice_voz));
                li(c, v1, 0u - 1u);
                g.cycles(4);
                if (c.r[a0].d[0] != c.r[v1].d[0]) {
                    g.write32(c.r[sp].w[0] + 76u, 0u);
                    g.cycles(3);
                    const std::uint64_t voice = word(g.read32(base + tutorial::indice_voz));
                    co_await g.invoke(fn::get_game_001363C0, 0x0037518Cu);
                    g.cycles(2);
                    co_await g.invoke(fn::get_game_001363C0, 0x00375194u);
                    g.cycles(2);
                    const bool valid = i64(voice) >= 0;
                    li(c, v1, g.read32(c.r[v0].w[0] + juego::reproductor_flujos));
                    if (valid) {
                        li(c, v0, g.read32(c.r[v1].w[0] + 4u));
                        li(c, a1, c.r[sp].w[0] + 76u);
                        li(c, v1, u32(voice) << 2);
                        li(c, v1, c.r[v1].w[0] + u32(voice));
                        li(c, v1, c.r[v1].w[0] << 3);
                        g.cycles(7);
                        li(c, a0, c.r[v0].w[0] + c.r[v1].w[0]);
                        co_await g.invoke(fn::update_fade_001CF3B0, 0x00375268u);
                        g.cycles(2);
                        li(c, v1, 0u - 1u);
                        co_await g.loop(0x003751A0u);
                    } else {
                        li(c, v1, 0u - 1u);
                        g.cycles(1);
                    }
                    g.write32(base + tutorial::indice_voz, c.r[v1].w[0]);
                    g.cycles(1);
                }
            }
            g.cycles(2);
            if (!pressed) {
                g.cycles(6);
                co_return c.r[v0].d[0];
            }
            c.r[v0].d[0] = g.read16(base + tutorial::texto_actual);
            li(c, v0, c.r[v0].w[0] + 1u);
            g.write16(base + tutorial::texto_actual, u16(c.r[v0].w[0]));
            c.r[v1].d[0] = c.r[v0].d[0] & 65535ull;
            c.r[v0].d[0] = g.read16(base + tutorial::texto_final);
            const bool past = c.r[v0].sd[0] < c.r[v1].sd[0];
            g.cycles(8);
            if (past) {
                li(c, a0, g.read32(base + tutorial::ventana_texto));
                std::uint32_t method = g.read32(c.r[a0].w[0] + ventana_texto::tabla_virtual);
                method = g.read32(method + 376u);
                g.cycles(5);
                co_await g.invoke(method, 0x00375284u);
                c.r[v1].d[0] = g.read16(base + tutorial::paso_leccion);
                li(c, v1, c.r[v1].w[0] + 1u);
                g.cycles(4);
                g.write16(base + tutorial::paso_leccion, u16(c.r[v1].w[0]));
                co_await g.loop(0x00375244u);
            } else {
                c.r[a1].d[0] = g.read16(base + tutorial::texto_actual);
                c.r[a0].d[0] = self;
                g.cycles(4);
                li(c, a2, 2u);
                co_await g.invoke(fn::tutorial_show_text_00375BB0, 0x003751DCu);
                g.cycles(2);
            }
        }
    } else {
        li(c, a0, g.read32(base + tutorial::ventana_texto));
        std::uint32_t method = g.read32(c.r[a0].w[0] + ventana_texto::tabla_virtual);
        method = g.read32(method + 364u);
        g.cycles(5);
        co_await g.invoke(method, 0x003751F8u);
        g.cycles(2);
        if (c.r[v0].d[0] == 0ull) {
            g.cycles(6);
            co_return c.r[v0].d[0];
        }
        li(c, v0, 13u);
        c.r[a1].d[0] = 0ull;
        g.write16(base + tutorial::leccion, u16(c.r[v0].w[0]));
        g.write16(base + tutorial::paso_leccion, paso_leccion::muestra_textos_iniciales);
        li(c, v0, g.read32(base + tutorial::partida));
        li(c, v0, g.read32(c.r[v0].w[0] + partida::combate));
        g.cycles(8);
        li(c, a0, c.r[v0].w[0] + combate::equipos);
        co_await g.invoke(fn::team_get_fighter_0028A510, 0x00375220u);
        g.cycles(2);
        li(c, a0, c.r[v0].w[0] + luchador::estado);
        co_await g.invoke(fn::fighter_status_initialize_gauges_002B49A0, 0x00375228u);
        li(c, v0, g.read32(base + tutorial::partida));
        c.r[a1].d[0] = 0ull;
        li(c, v0, g.read32(c.r[v0].w[0] + partida::combate));
        g.cycles(5);
        li(c, a0, c.r[v0].w[0] + combate::equipo_segundo);
        co_await g.invoke(fn::team_get_fighter_0028A510, 0x0037523Cu);
        g.cycles(2);
        li(c, a0, c.r[v0].w[0] + luchador::estado);
        co_await g.invoke(fn::fighter_status_initialize_gauges_002B49A0, 0x00375244u);
    }
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_003752B0: leccion 3 del tutorial (paso en +160). Paso 0: pone +104 = 8 y +106 = 9, muestra el texto con
// tutorial_show_text_00375BB0 y avanza. Paso 1: si el bit 0 del byte +504 de la ventana (+84) esta activo detiene la voz +100 con
// update_fade_001CF3B0 (si no es -1) y suma 1 a +104; si pasa de +106 llama al metodo +376 de la ventana y avanza, si no
// muestra el texto +104 (a2 = 2). Paso 2: si el metodo +364 de la ventana da distinto de 0 pasa a la leccion 5
// (paso 0) y reinicia con team_get_fighter_0028A510 y fighter_status_initialize_gauges_002B49A0 a los luchadores de los equipos +276 y +408 del combate.
Task tutorial_step_03_explain_003752B0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t base = u32(self);
    li(c, v1, paso_leccion::espera_cierre_ventana);
    c.r[a1].d[0] = g.read16(base + tutorial::paso_leccion);
    g.cycles(9);
    if (c.r[a1].d[0] != c.r[v1].d[0]) {
        li(c, a2, paso_leccion::avanza_dialogo);
        g.cycles(3);
        if (c.r[a1].d[0] != c.r[a2].d[0]) {
            g.cycles(2);
            if (c.r[a1].d[0] != paso_leccion::muestra_textos_iniciales) {
                g.cycles(2);
            } else {
                li(c, v1, 8u);
                li(c, v0, 9u);
                g.write16(base + tutorial::texto_actual, u16(c.r[v1].w[0]));
                g.write16(base + tutorial::texto_final, u16(c.r[v0].w[0]));
                g.cycles(6);
                c.r[a1].d[0] = g.read16(base + tutorial::texto_actual);
                co_await g.invoke(fn::tutorial_show_text_00375BB0, 0x00375308u);
                c.r[v1].d[0] = g.read16(base + tutorial::paso_leccion);
                li(c, v1, c.r[v1].w[0] + 1u);
                g.cycles(4);
                g.write16(base + tutorial::paso_leccion, u16(c.r[v1].w[0]));
            }
        } else {
            li(c, v1, g.read32(base + tutorial::ventana_texto));
            c.r[v1].d[0] = g.read8(c.r[v1].w[0] + ventana_texto::banderas);
            c.r[v1].d[0] = c.r[v1].d[0] & 1ull;
            const bool pressed = c.r[v1].d[0] != 0ull;
            g.cycles(6);
            if (pressed) {
                li(c, a0, g.read32(base + tutorial::indice_voz));
                li(c, v1, 0u - 1u);
                g.cycles(4);
                if (c.r[a0].d[0] != c.r[v1].d[0]) {
                    g.write32(c.r[sp].w[0] + 76u, 0u);
                    g.cycles(3);
                    const std::uint64_t voice = word(g.read32(base + tutorial::indice_voz));
                    co_await g.invoke(fn::get_game_001363C0, 0x0037534Cu);
                    g.cycles(2);
                    co_await g.invoke(fn::get_game_001363C0, 0x00375354u);
                    g.cycles(2);
                    const bool valid = i64(voice) >= 0;
                    li(c, v1, g.read32(c.r[v0].w[0] + juego::reproductor_flujos));
                    if (valid) {
                        li(c, v0, g.read32(c.r[v1].w[0] + 4u));
                        li(c, a1, c.r[sp].w[0] + 76u);
                        li(c, v1, u32(voice) << 2);
                        li(c, v1, c.r[v1].w[0] + u32(voice));
                        li(c, v1, c.r[v1].w[0] << 3);
                        g.cycles(7);
                        li(c, a0, c.r[v0].w[0] + c.r[v1].w[0]);
                        co_await g.invoke(fn::update_fade_001CF3B0, 0x00375428u);
                        g.cycles(2);
                        li(c, v1, 0u - 1u);
                        co_await g.loop(0x00375360u);
                    } else {
                        li(c, v1, 0u - 1u);
                        g.cycles(1);
                    }
                    g.write32(base + tutorial::indice_voz, c.r[v1].w[0]);
                    g.cycles(1);
                }
            }
            g.cycles(2);
            if (!pressed) {
                g.cycles(6);
                co_return c.r[v0].d[0];
            }
            c.r[v0].d[0] = g.read16(base + tutorial::texto_actual);
            li(c, v0, c.r[v0].w[0] + 1u);
            g.write16(base + tutorial::texto_actual, u16(c.r[v0].w[0]));
            c.r[v1].d[0] = c.r[v0].d[0] & 65535ull;
            c.r[v0].d[0] = g.read16(base + tutorial::texto_final);
            const bool past = c.r[v0].sd[0] < c.r[v1].sd[0];
            g.cycles(8);
            if (past) {
                li(c, a0, g.read32(base + tutorial::ventana_texto));
                std::uint32_t method = g.read32(c.r[a0].w[0] + ventana_texto::tabla_virtual);
                method = g.read32(method + 376u);
                g.cycles(5);
                co_await g.invoke(method, 0x00375444u);
                c.r[v1].d[0] = g.read16(base + tutorial::paso_leccion);
                li(c, v1, c.r[v1].w[0] + 1u);
                g.cycles(4);
                g.write16(base + tutorial::paso_leccion, u16(c.r[v1].w[0]));
                co_await g.loop(0x00375404u);
            } else {
                c.r[a1].d[0] = g.read16(base + tutorial::texto_actual);
                c.r[a0].d[0] = self;
                g.cycles(4);
                li(c, a2, 2u);
                co_await g.invoke(fn::tutorial_show_text_00375BB0, 0x0037539Cu);
                g.cycles(2);
            }
        }
    } else {
        li(c, a0, g.read32(base + tutorial::ventana_texto));
        std::uint32_t method = g.read32(c.r[a0].w[0] + ventana_texto::tabla_virtual);
        method = g.read32(method + 364u);
        g.cycles(5);
        co_await g.invoke(method, 0x003753B8u);
        g.cycles(2);
        if (c.r[v0].d[0] == 0ull) {
            g.cycles(6);
            co_return c.r[v0].d[0];
        }
        li(c, v0, 5u);
        c.r[a1].d[0] = 0ull;
        g.write16(base + tutorial::leccion, u16(c.r[v0].w[0]));
        g.write16(base + tutorial::paso_leccion, paso_leccion::muestra_textos_iniciales);
        li(c, v0, g.read32(base + tutorial::partida));
        li(c, v0, g.read32(c.r[v0].w[0] + partida::combate));
        g.cycles(8);
        li(c, a0, c.r[v0].w[0] + combate::equipos);
        co_await g.invoke(fn::team_get_fighter_0028A510, 0x003753E0u);
        g.cycles(2);
        li(c, a0, c.r[v0].w[0] + luchador::estado);
        co_await g.invoke(fn::fighter_status_initialize_gauges_002B49A0, 0x003753E8u);
        li(c, v0, g.read32(base + tutorial::partida));
        c.r[a1].d[0] = 0ull;
        li(c, v0, g.read32(c.r[v0].w[0] + partida::combate));
        g.cycles(5);
        li(c, a0, c.r[v0].w[0] + combate::equipo_segundo);
        co_await g.invoke(fn::team_get_fighter_0028A510, 0x003753FCu);
        g.cycles(2);
        li(c, a0, c.r[v0].w[0] + luchador::estado);
        co_await g.invoke(fn::fighter_status_initialize_gauges_002B49A0, 0x00375404u);
    }
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_003792F0: arma la pantalla de mapa en a0. Pide 400 bytes con operator_new_00100590; si los obtiene pone la tabla
// virtual 0x004BD310 en +388, una matriz identidad en +16..+60, llama a sprite_quad_construct_with_vertex_block_0014AD90 (+64, 1) y limpia +368..+384.
// Guarda el objeto en +60 de la pantalla, lo inicia con object_init_rect_from_global_00189070 y su metodo +12, y luego carga los datos de
// la tabla fija 0x00527E34 en +84..+115 (lookup_halfword_table_by_index_003798B0, clear_first_three_bytes_00379250, story_bitmap_set_bit_u16_index_00379210, story_record_reset_to_empty_slots_00379130, story_map_copy_three_bytes_primary_00379560,
// story_map_copy_three_bytes_secondary_00379540, story_record_copy_20_return_self_003794E0) y copia 12 pares de halfwords a +160 y 5 halfwords a +208.
Task build_panel_3792f0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = u32(c.r[a0].d[0]);
    g.cycles(7);
    li(c, a0, 400u);
    co_await g.invoke(fn::operator_new_00100590, 0x0037930Cu);
    g.cycles(2);
    std::uint64_t obj = c.r[v0].d[0];
    if (obj != 0ull) {
        const std::uint32_t o = u32(obj);
        c.r[v1].sd[0] = i32(0x004C0000u);
        c.r[v0].sd[0] = i32(f32(1.0f));
        li(c, v1, c.r[v1].w[0] - 11504u);  // dato tv_caja_ventana
        li(c, a0, o + 64u);
        g.write32(o + 388u, c.r[v1].w[0]);
        li(c, a1, 1u);
        g.write32(o + 16u, 0u);
        g.write32(o + 20u, 0u);
        g.write32(o + 24u, 0u);
        g.write32(o + 28u, c.r[v0].w[0]);
        g.write32(o + 32u, 0u);
        g.write32(o + 36u, 0u);
        g.write32(o + 40u, 0u);
        g.write32(o + 44u, c.r[v0].w[0]);
        g.write32(o + 48u, 0u);
        g.write32(o + 52u, 0u);
        g.write32(o + 56u, 0u);
        g.cycles(19);
        g.write32(o + 60u, c.r[v0].w[0]);
        co_await g.invoke(fn::sprite_quad_construct_with_vertex_block_0014AD90, 0x003794B4u);
        g.write32(o + 368u, 0u);
        g.write32(o + 372u, 0u);
        g.write32(o + 376u, 0u);
        g.write32(o + 380u, 0u);
        g.cycles(6);
        g.write8(o + 384u, 0u);
        co_await g.loop(0x00379314u);
    }
    g.write32(base + pantalla::paso, u32(obj));
    g.cycles(3);
    li(c, a0, g.read32(base + pantalla::paso));
    co_await g.invoke(fn::object_init_rect_from_global_00189070, 0x00379320u);
    li(c, a0, g.read32(base + pantalla::paso));
    std::uint32_t method = g.read32(c.r[a0].w[0] + 388u);
    method = g.read32(method + 12u);
    g.cycles(5);
    co_await g.invoke(method, 0x00379334u);
    g.write16(base + 84u, 0u);
    li(c, v0, 1u);
    g.write16(base + 104u, u16(c.r[v0].w[0]));
    g.cycles(5);
    c.r[a0].d[0] = g.read16(base + 104u);
    co_await g.invoke(fn::lookup_halfword_table_by_index_003798B0, 0x00379348u);
    c.r[v0].d[0] = c.r[v0].d[0] & 65535ull;
    li(c, a0, base + 108u);
    g.cycles(4);
    g.write32(base + 100u, c.r[v0].w[0]);
    co_await g.invoke(fn::clear_first_three_bytes_00379250, 0x00379358u);
    li(c, a0, base + 108u);
    g.cycles(3);
    c.r[a1].d[0] = 0ull;
    co_await g.invoke(fn::story_bitmap_set_bit_u16_index_00379210, 0x00379364u);
    g.write32(base + 92u, 0u);
    li(c, a0, base + 84u);
    g.cycles(4);
    g.write8(base + 115u, 0u);
    co_await g.invoke(fn::story_record_reset_to_empty_slots_00379130, 0x00379374u);
    const std::uint32_t tab = 0x00527E34u;
    obj = word(tab);
    li(c, a0, base + 108u);
    c.r[v0].d[0] = g.read16(tab);
    li(c, a1, tab + 24u);
    g.write16(base + 84u, u16(c.r[v0].w[0]));
    c.r[v0].d[0] = g.read16(tab + 2u);
    g.write16(base + 86u, u16(c.r[v0].w[0]));
    c.r[v0].d[0] = g.read16(tab + 4u);
    g.write16(base + 88u, u16(c.r[v0].w[0]));
    c.r[v0].d[0] = g.read16(tab + 6u);
    g.write16(base + 90u, u16(c.r[v0].w[0]));
    li(c, v0, g.read32(tab + 8u));
    g.write32(base + 92u, c.r[v0].w[0]);
    li(c, v0, g.read32(tab + 12u));
    g.write32(base + 96u, c.r[v0].w[0]);
    li(c, v0, g.read32(tab + 16u));
    g.write32(base + 100u, c.r[v0].w[0]);
    c.r[v0].d[0] = g.read16(tab + 20u);
    g.write16(base + 104u, u16(c.r[v0].w[0]));
    c.r[v0].d[0] = g.read16(tab + 22u);
    g.cycles(23);
    g.write16(base + 106u, u16(c.r[v0].w[0]));
    co_await g.invoke(fn::story_map_copy_three_bytes_primary_00379560, 0x003793D0u);
    c.r[v0].sd[0] = i16(g.read16(tab + 28u));
    li(c, a0, base + 116u);
    li(c, a1, tab + 32u);
    g.write16(base + 112u, u16(c.r[v0].w[0]));
    c.r[v0].d[0] = g.read8(tab + 30u);
    g.write8(base + 114u, u8(c.r[v0].w[0]));
    c.r[v0].d[0] = g.read8(tab + 31u);
    g.cycles(9);
    g.write8(base + 115u, u8(c.r[v0].w[0]));
    co_await g.invoke(fn::story_map_copy_three_bytes_secondary_00379540, 0x003793F4u);
    li(c, a0, base + 120u);
    g.cycles(3);
    li(c, a1, tab + 36u);
    co_await g.invoke(fn::story_record_copy_20_return_self_003794E0, 0x00379400u);
    li(c, a0, base + 140u);
    g.cycles(3);
    li(c, a1, tab + 56u);
    co_await g.invoke(fn::story_record_copy_20_return_self_003794E0, 0x0037940Cu);
    li(c, a3, tab + 76u);
    li(c, a2, base + 160u);
    li(c, a1, 12u);
    g.cycles(3);
    for (;;) {
        c.r[a0].sd[0] = i16(g.read16(c.r[a3].w[0]));
        li(c, a1, c.r[a1].w[0] - 1u);
        c.r[v1].sd[0] = i16(g.read16(c.r[a3].w[0] + 2u));
        g.write16(c.r[a2].w[0], u16(c.r[a0].w[0]));
        li(c, a3, c.r[a3].w[0] + 4u);
        g.write16(c.r[a2].w[0] + 2u, u16(c.r[v1].w[0]));
        g.cycles(8);
        const bool again = c.r[a1].sd[0] > 0;
        li(c, a2, c.r[a2].w[0] + 4u);
        if (!again) break;
        co_await g.loop(0x00379418u);
    }
    li(c, a2, tab + 124u);
    li(c, a1, base + 208u);
    li(c, a0, 5u);
    g.cycles(3);
    for (;;) {
        c.r[v1].sd[0] = i16(g.read16(c.r[a2].w[0]));
        li(c, a0, c.r[a0].w[0] - 1u);
        g.write16(c.r[a1].w[0], u16(c.r[v1].w[0]));
        li(c, a2, c.r[a2].w[0] + 2u);
        li(c, a1, c.r[a1].w[0] + 2u);
        g.cycles(7);
        if (c.r[a0].sd[0] <= 0) break;
        co_await g.loop(0x00379444u);
    }
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_003B3410: crea la ventana de a0. Pide 976 bytes con operator_new_00100590 y los construye con construct_003322B0 (a1 = 1);
// guarda el puntero en +156. Arma en la pila dos vectores (color y posicion leidos de 0x00479138/0x00479128..) y
// la configura con dialogue_text_window_create_and_layout_00331E70 usando get_entry_pointer_by_remapped_index_0025CB70, resource_entry_address_00379B50 y get_child_60_word_144_00379B40 sobre el objeto +68 del global
// gp-28600. Busca el primer bit activo en el arreglo de bytes +14 de +144, lee la halfword +2 de la entrada
// (6 bytes) de 0x00480410 y la guarda en +164 y +166; llama a los metodos +180 y +372 de la ventana y pone +168 = 1.
Task create_window_3b3410(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = u32(c.r[a0].d[0]);
    const std::uint32_t sp_ = c.r[sp].w[0];
    c.r[v0].sd[0] = i32(0x00480000u);
    c.f[0] = g.read32(c.r[v0].w[0] - 28360u);
    c.r[v1].sd[0] = i32(f32(16.0f));
    g.write32(sp_ + 84u, c.r[v1].w[0]);
    c.r[v1].sd[0] = i32(0x4B7F0000u);
    li(c, a0, 976u);
    c.r[v0].sd[0] = i32(f32(1.0f));
    g.write32(sp_ + 92u, c.r[v0].w[0]);
    g.write32(sp_ + 80u, c.f[0]);
    c.r[v0].d[0] = c.r[v1].d[0] | 65535ull;  // = 16777215.0f
    g.cycles(18);
    g.write32(sp_ + 88u, c.r[v0].w[0]);
    co_await g.invoke(fn::operator_new_00100590, 0x003B3458u);
    g.cycles(2);
    const std::uint64_t win = c.r[v0].d[0];
    if (win != 0ull) {
        c.r[a0].d[0] = win;
        g.cycles(3);
        li(c, a1, 1u);
        co_await g.invoke(fn::construct_003322B0, 0x003B346Cu);
    }
    g.write32(base + 156u, u32(win));
    li(c, v0, g.read32(c.r[gp].w[0] - gp_::puntero_estado_mapa_historia));
    g.cycles(4);
    const std::uint64_t owner = word(g.read32(c.r[v0].w[0] + escena_historia::tarea_unidades));
    co_await g.invoke(fn::get_game_001363C0, 0x003B347Cu);
    li(c, a0, g.read32(c.r[v0].w[0]));
    c.r[v1].sd[0] = i32(f32(1.0f));
    c.r[a1].d[0] = 0ull;
    c.r[v0].sd[0] = i32(0x00480000u);
    g.write32(sp_ + 76u, c.r[v1].w[0]);
    const std::uint32_t fy = g.read32(c.r[v0].w[0] - 28376u);  // dato posicion_inicial_ventana_x
    g.write32(sp_ + 64u, 0u);
    g.write32(sp_ + 68u, 0u);
    g.write32(sp_ + 72u, 0u);
    c.r[v0].sd[0] = i32(0x00480000u);
    c.f[0] = g.read32(c.r[v0].w[0] - 28372u);  // dato posicion_inicial_ventana_y
    g.write32(sp_ + 104u, fy);
    ld128(align16(sp_ + 80u), c.r[v0]);
    g.write32(sp_ + 108u, c.f[0]);
    g.cycles(16);
    st128(align16(sp_ + 64u), c.r[v0]);
    co_await g.invoke(fn::get_entry_pointer_by_remapped_index_0025CB70, 0x003B34BCu);
    const std::uint64_t r1 = c.r[v0].d[0];
    g.cycles(3);
    c.r[a0].d[0] = owner;
    co_await g.invoke(fn::resource_entry_address_00379B50, 0x003B34C8u);
    c.r[a0].d[0] = owner;
    g.cycles(3);
    const std::uint64_t r2 = c.r[v0].d[0];
    co_await g.invoke(fn::get_child_60_word_144_00379B40, 0x003B34D4u);
    li(c, a0, g.read32(base + 156u));
    c.r[t0].d[0] = r1;
    c.r[t1].d[0] = r2;
    c.r[t2].d[0] = c.r[v0].d[0];
    li(c, a1, sp_ + 64u);
    li(c, a2, sp_ + 104u);
    g.cycles(8);
    li(c, a3, 1u);
    co_await g.invoke(fn::dialogue_text_window_create_and_layout_00331E70, 0x003B34F4u);
    li(c, a2, g.read32(base + 144u));
    c.r[t0].d[0] = 0ull;
    c.r[a3].d[0] = 0ull;
    li(c, a0, 1u);
    g.cycles(4);
    for (;;) {
        c.r[a1].d[0] = c.r[a3].d[0] & 65535ull;
        li(c, v1, c.r[a1].w[0] >> 3);
        li(c, v1, c.r[a2].w[0] + c.r[v1].w[0]);
        c.r[v1].d[0] = g.read8(c.r[v1].w[0] + 14u);
        g.cycles(6);
        c.r[v0].d[0] = c.r[a1].d[0] & 7ull;
        if (c.r[a1].sd[0] < 0) {
            g.cycles(2);
            if (c.r[v0].d[0] != 0ull) {
                li(c, v0, c.r[v0].w[0] - 8u);
                g.cycles(1);
            }
        }
        li(c, v0, c.r[a0].w[0] << (c.r[v0].w[0] & 31u));
        c.r[v0].d[0] = c.r[v1].d[0] & c.r[v0].d[0];
        c.r[v0].d[0] = c.r[v0].d[0] != 0ull ? 1ull : 0ull;
        g.cycles(5);
        if (c.r[v0].d[0] == 0ull) {
            li(c, v0, c.r[a3].w[0] + 1u);
            g.cycles(3);
            c.r[a3].d[0] = c.r[v0].d[0] & 65535ull;
            co_await g.loop(0x003B3504u);
            continue;
        }
        c.r[v0].d[0] = c.r[t0].d[0] & 65535ull;
        g.cycles(3);
        if (c.r[v0].d[0] == 0ull) break;
        li(c, v1, c.r[t0].w[0] + 1u);
        li(c, v0, c.r[a3].w[0] + 1u);
        c.r[t0].d[0] = c.r[v1].d[0] & 65535ull;
        g.cycles(5);
        c.r[a3].d[0] = c.r[v0].d[0] & 65535ull;
        co_await g.loop(0x003B3504u);
    }
    li(c, v1, c.r[a1].w[0] << 1);
    c.r[v0].sd[0] = i32(0x00480000u);
    li(c, v1, c.r[v1].w[0] + c.r[a1].w[0]);
    li(c, v0, c.r[v0].w[0] + 1040u);
    li(c, v1, c.r[v1].w[0] << 1);
    li(c, v0, c.r[v0].w[0] + c.r[v1].w[0]);
    c.r[v0].d[0] = g.read16(c.r[v0].w[0] + 2u);
    g.write16(base + 166u, u16(c.r[v0].w[0]));
    g.write16(base + 164u, u16(c.r[v0].w[0]));
    li(c, a0, g.read32(base + 156u));
    std::uint32_t method = g.read32(c.r[a0].w[0] + 768u);
    method = g.read32(method + 180u);
    g.cycles(14);
    c.r[a1].d[0] = g.read16(base + 164u);
    co_await g.invoke(method, 0x003B35A0u);
    g.cycles(2);
    co_await g.invoke(fn::get_game_001363C0, 0x003B35A8u);
    li(c, a1, g.read32(c.r[v0].w[0] + juego::camara_principal));
    g.cycles(3);
    if (c.r[a1].d[0] != 0ull) {
        li(c, a1, c.r[a1].w[0] + camara::gestor_tareas);
        g.cycles(1);
    }
    li(c, a0, g.read32(base + 156u));
    method = g.read32(c.r[a0].w[0] + 768u);
    method = g.read32(method + 372u);
    g.cycles(5);
    co_await g.invoke(method, 0x003B35CCu);
    li(c, v1, 1u);
    g.write8(base + 168u, u8(c.r[v1].w[0]));
    g.cycles(8);
    co_return c.r[v0].d[0];
}

// FUN_0038A7E0: maquina de estados en la halfword +0. Estado 0: limpia +68 y +72, crea con operator_new_array_00100480 y
// construct_new_array_001022A0 un arreglo de 3 elementos de 176 bytes (constructor 0x0038B5C0, destructor 0x0038B520) que guarda
// en +60, inicia cada uno con story_ring_layout_0038B000 (f12 = 1 - 0.1*i, f13 = 3.5*i, a1 = +64) y lo registra con task_add_child_00137320;
// pasa a 1. Estado 1: suma a +68 el paso de 0x00511710; la primera vez que +68 supera 20 avisa con play_table_sound_00379A50 al
// objeto +68 del global gp-28600 y pone +72 = 1; si los 3 elementos tienen +48 == 4 pasa al estado 1000.
// Estado 1000: se libera con call_136980_if_set_then_136cf0_00136940.
Task run_states_38a7e0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t base = u32(self);
    li(c, v1, 1000u);
    c.r[a2].d[0] = g.read16(base);
    g.cycles(9);
    if (c.r[a2].d[0] == c.r[v1].d[0]) {
        g.cycles(2);
        co_await g.invoke(fn::call_136980_if_set_then_136cf0_00136940, 0x0038A980u);
        g.cycles(6);
        co_return c.r[v0].d[0];
    }
    li(c, a1, 1u);
    g.cycles(3);
    if (c.r[a2].d[0] != c.r[a1].d[0]) {
        g.cycles(2);
        if (c.r[a2].d[0] != 0ull) {
            g.cycles(7);
            co_return c.r[v0].d[0];
        }
        g.write32(base + tarea_arreglo_elementos::tiempo_transcurrido, 0u);
        li(c, a0, 544u);
        g.cycles(4);
        g.write8(base + 72u, 0u);
        co_await g.invoke(fn::operator_new_array_00100480, 0x0038A830u);
        g.cycles(2);
        std::uint64_t arr = c.r[v0].d[0];
        if (arr != 0ull) {
            c.r[a1].sd[0] = i32(0x00390000u);
            c.r[a2].sd[0] = i32(0x00390000u);
            c.r[a0].d[0] = arr;
            li(c, a1, c.r[a1].w[0] - 19008u);
            li(c, a2, c.r[a2].w[0] - 19168u);
            li(c, a3, 176u);
            g.cycles(8);
            li(c, t0, 3u);
            co_await g.invoke(fn::construct_new_array_001022A0, 0x0038A858u);
            arr = c.r[v0].d[0];
            g.cycles(1);
        }
        g.write32(base + tarea_arreglo_elementos::arreglo_elementos, u32(arr));
        std::uint64_t i = 0ull;
        std::uint64_t off = 0ull;
        g.cycles(3);
        for (;;) {
            std::uint32_t fi = u32(i);
            c.r[v0].d[0] = word(0x3DCCCCCDu);
            c.r[v1].sd[0] = i32(f32(3.5f));
            fi = fp::cvt_s_w(fi);
            c.r[a0].sd[0] = i32(f32(1.0f));
            c.r[a1].d[0] = g.read16(base + 64u);
            c.r[a2].d[0] = 0ull;
            const std::uint32_t step = c.r[v0].w[0];
            c.f[0] = c.r[v1].w[0];
            li(c, v0, g.read32(base + tarea_arreglo_elementos::arreglo_elementos));
            const std::uint32_t one = c.r[a0].w[0];
            const std::uint32_t zero = 0u;
            c.f[13] = fp::ee::mul(c.fcr31, c.f[0], fi);
            li(c, a0, c.r[v0].w[0] + u32(off));
            c.facc = fp::ee::add(c.fcr31, zero, one);
            g.cycles(19);
            c.f[12] = fp::ee::msub(c.fcr31, c.facc, step, fi);
            co_await g.invoke(fn::story_ring_layout_0038B000, 0x0038A8B4u);
            li(c, v0, g.read32(base + tarea_arreglo_elementos::arreglo_elementos));
            c.r[a0].d[0] = self;
            g.cycles(4);
            li(c, a1, c.r[v0].w[0] + u32(off));
            co_await g.invoke(fn::task_add_child_00137320, 0x0038A8C4u);
            i = word(u32(i) + 1u);
            c.r[v1].d[0] = i64(i) < 3ll ? 1ull : 0ull;
            g.cycles(4);
            const bool again = c.r[v1].d[0] != 0ull;
            off = word(u32(off) + 176u);
            if (!again) break;
            co_await g.loop(0x0038A868u);
        }
        c.r[v1].d[0] = g.read16(base);
        li(c, v1, c.r[v1].w[0] + 1u);
        g.cycles(4);
        g.write16(base, u16(c.r[v1].w[0]));
    } else {
        c.r[v1].sd[0] = i32(0x00510000u);
        std::uint32_t acc = g.read32(base + tarea_arreglo_elementos::tiempo_transcurrido);
        c.f[0] = g.read32(c.r[v1].w[0] + 5904u);  // dato paso_tiempo_combate
        c.f[0] = fp::ee::add(c.fcr31, acc, c.f[0]);
        g.write32(base + tarea_arreglo_elementos::tiempo_transcurrido, c.f[0]);
        c.r[v1].d[0] = g.read8(base + 72u);
        g.cycles(8);
        if (c.r[v1].d[0] == 0ull) {
            acc = g.read32(base + tarea_arreglo_elementos::tiempo_transcurrido);
            c.r[v1].sd[0] = i32(f32(20.0f));
            c.f[0] = c.r[v1].w[0];
            fpu_compare(c, fp::key(acc) <= fp::key(c.f[0]));
            g.cycles(7);
            if ((c.fcr31 & kFpuCondition) == 0) {
                li(c, v0, g.read32(c.r[gp].w[0] - gp_::puntero_estado_mapa_historia));
                g.cycles(3);
                li(c, a0, g.read32(c.r[v0].w[0] + escena_historia::tarea_unidades));
                co_await g.invoke(fn::play_table_sound_00379A50, 0x0038A92Cu);
                li(c, v1, 1u);
                g.write8(base + 72u, u8(c.r[v1].w[0]));
                g.cycles(2);
            }
        }
        li(c, a1, g.read32(base + tarea_arreglo_elementos::arreglo_elementos));
        c.r[a3].d[0] = 1ull;
        c.r[a2].d[0] = 0ull;
        li(c, a0, 4u);
        g.cycles(4);
        for (;;) {
            li(c, v1, g.read32(c.r[a1].w[0] + 48u));
            g.cycles(3);
            if (c.r[v1].d[0] != c.r[a0].d[0]) {
                c.r[a3].d[0] = 0ull;
                g.cycles(1);
            }
            li(c, a2, c.r[a2].w[0] + 1u);
            c.r[v1].d[0] = c.r[a2].sd[0] < 3ll ? 1ull : 0ull;
            g.cycles(4);
            const bool again = c.r[v1].d[0] != 0ull;
            li(c, a1, c.r[a1].w[0] + 176u);
            if (!again) break;
            co_await g.loop(0x0038A944u);
        }
        g.cycles(2);
        if (c.r[a3].d[0] != 0ull) {
            li(c, v1, 1000u);
            g.cycles(3);
            g.write16(base, u16(c.r[v1].w[0]));
        }
    }
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_0034F040: crea los objetos del modo historia: un bloque de 4 bytes con la palabra +124 (en +128) y el objeto de
// 200 bytes de construct_003C30C0 (en +132); limpia 16 bytes de pila y arma tres entradas con file_request_entry_002219F0 (dos veces),
// file_request_entry_00221930, set_word_at_0_return_self_00221920 y u16_table_entry_offset_address_00221900 (indices 0, 1 y 2); despues llama a build_entry_003C2C80, center_window_horizontally_0025C320 y
// center_window_vertically_0025C270 sobre lo que da get_word_108_112_by_mode_0025A180, menu_list_set_cursor_index_00138900 con +136 y set_state_2_then_methods_0025A0F0 con lo de get_game_001363C0.
Task build_objects_34f040(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = c.r[a0].w[0];
    g.cycles(8);
    li(c, a0, 4u);
    co_await g.invoke(fn::operator_new_00100590, 0x0034F060u);
    g.cycles(2);
    if (c.r[v0].d[0] != 0ull) {
        li(c, v1, g.read32(self + 124u));
        g.cycles(3);
        g.write32(c.r[v0].w[0], c.r[v1].w[0]);
        co_await g.loop(0x0034F068u);
    }
    g.write32(self + 128u, c.r[v0].w[0]);
    g.cycles(3);
    li(c, a0, 200u);
    co_await g.invoke(fn::operator_new_00100590, 0x0034F074u);
    g.cycles(2);
    std::uint64_t obj = c.r[v0].d[0];
    if (obj != 0ull) {
        g.cycles(2);
        c.r[a0].d[0] = obj;
        co_await g.invoke(fn::construct_003C30C0, 0x0034F084u);
    }
    li(c, v1, c.r[sp].w[0] + 64u);
    g.write32(self + modo_historia::menu_pausa, u32(obj));
    g.cycles(4);
    li(c, v0, 16u);
    if (c.r[v1].d[0] != 0ull) {
        for (;;) {
            g.write8(c.r[v1].w[0], 0u);
            li(c, v0, c.r[v0].w[0] - 1u);
            li(c, v1, c.r[v1].w[0] + 1u);
            g.cycles(7);
            if (c.r[v0].d[0] == 0ull) break;
            co_await g.loop(0x0034F094u);
        }
    }
    static const std::uint32_t kBacks[3][5] = {
        {0x0034F0C4u, 0x0034F0D0u, 0x0034F0DCu, 0x0034F0E8u, 0x0034F0F4u},
        {0x0034F10Cu, 0x0034F118u, 0x0034F124u, 0x0034F130u, 0x0034F13Cu},
        {0x0034F154u, 0x0034F160u, 0x0034F16Cu, 0x0034F178u, 0x0034F184u},
    };
    for (std::uint32_t i = 0; i < 3u; ++i) {
        const std::uint64_t key = g.read16(c.r[gp].w[0] - gp_::idioma_textos);
        const std::uint64_t block = word(g.read32(self + 128u));
        const std::uint32_t local = c.r[sp].w[0] + 92u - 4u * i;
        c.r[a1].d[0] = key;
        g.cycles(i == 0u ? 5 : 6);
        c.r[a0].d[0] = block;
        co_await g.invoke(fn::file_request_entry_002219F0, kBacks[i][0]);
        c.r[a0].d[0] = block;
        g.cycles(3);
        c.r[a1].d[0] = key;
        co_await g.invoke(fn::file_request_entry_002219F0, kBacks[i][1]);
        c.r[a0].d[0] = block;
        g.cycles(3);
        c.r[a1].d[0] = key;
        co_await g.invoke(fn::file_request_entry_00221930, kBacks[i][2]);
        c.r[a1].d[0] = c.r[v0].d[0];
        g.cycles(3);
        li(c, a0, local);
        co_await g.invoke(fn::set_word_at_0_return_self_00221920, kBacks[i][3]);
        li(c, a0, local);
        g.cycles(3);
        li(c, a1, i);
        co_await g.invoke(fn::u16_table_entry_offset_address_00221900, kBacks[i][4]);
        g.write32(c.r[sp].w[0] + 64u + 4u * i, c.r[v0].w[0]);
    }
    li(c, a2, c.r[sp].w[0] + 64u);
    li(c, v0, g.read32(self + 14576u));
    li(c, a3, 2u);
    li(c, a0, g.read32(self + modo_historia::menu_pausa));
    li(c, t1, 1u);
    li(c, t2, 3u);
    c.r[t0].sd[0] = i16(g.read16(c.r[v0].w[0] + partida::mando_pausa));
    li(c, v0, g.read32(c.r[v0].w[0] + partida::combate));
    li(c, t3, g.read32(c.r[v0].w[0] + 1152u));
    g.cycles(12);
    c.r[a1].d[0] = c.r[t0].d[0] & 65535ull;
    co_await g.invoke(fn::build_entry_003C2C80, 0x0034F1B4u);
    li(c, v0, g.read32(self + modo_historia::menu_pausa));
    li(c, v1, 1u);
    g.write8(c.r[v0].w[0] + 178u, u8(c.r[v1].w[0]));
    g.cycles(5);
    li(c, a0, g.read32(self + modo_historia::menu_pausa));
    co_await g.invoke(fn::get_word_108_112_by_mode_0025A180, 0x0034F1C8u);
    g.cycles(2);
    if (c.r[v0].d[0] != 0ull) {
        g.cycles(2);
        c.r[a0].d[0] = c.r[v0].d[0];
        co_await g.invoke(fn::center_window_horizontally_0025C320, 0x0034F1D8u);
    }
    g.cycles(2);
    li(c, a0, g.read32(self + modo_historia::menu_pausa));
    co_await g.invoke(fn::get_word_108_112_by_mode_0025A180, 0x0034F1E0u);
    g.cycles(2);
    if (c.r[v0].d[0] != 0ull) {
        g.cycles(2);
        c.r[a0].d[0] = c.r[v0].d[0];
        co_await g.invoke(fn::center_window_vertically_0025C270, 0x0034F1F0u);
    }
    li(c, v0, g.read32(self + modo_historia::menu_pausa));
    c.r[a1].d[0] = g.read16(self + 136u);
    g.cycles(4);
    li(c, a0, c.r[v0].w[0] + tarea_con_miembro_estado::cursor_lista);
    co_await g.invoke(fn::menu_list_set_cursor_index_00138900, 0x0034F200u);
    g.cycles(2);
    co_await g.invoke(fn::get_game_001363C0, 0x0034F208u);
    li(c, a1, g.read32(c.r[v0].w[0] + juego::camara_principal));
    g.cycles(3);
    if (c.r[a1].d[0] != 0ull) {
        li(c, a1, c.r[a1].w[0] + camara::gestor_tareas);
        g.cycles(1);
    }
    g.cycles(2);
    li(c, a0, g.read32(self + modo_historia::menu_pausa));
    co_await g.invoke(fn::set_state_2_then_methods_0025A0F0, 0x0034F220u);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_003A4640: constructor: llama a task_construct_00136ED0 (a1 = 1536), pone las tablas 0x4D0320/0x4D0328/0x4D0334 y luego
// 0x4D05D0/0x4D05D8/0x4D05E4 en +56/+20/+36, limpia los campos +60..+152 (1.0 en +108 y +156) y llena el bloque
// +160..+208 con matrices de 16 bytes (0, 0, 0, 1.0); deja +208 en 0 y devuelve el objeto.
Task construct_3a4640(Guest &g) {
    Cpu &c = *g.c;
    li(c, a1, 1536u);
    g.cycles(6);
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t base = u32(self);
    co_await g.invoke(fn::task_construct_00136ED0, 0x003A4658u);
    li(c, v0, dato::tv_unidad_mapa_historia);
    li(c, v1, dato::tv_caja_de_unidad);
    g.write32(base + efecto_historia_tres_sonidos::tabla_virtual, c.r[v0].w[0]);
    g.write32(base + efecto_historia_tres_sonidos::tabla_virtual_2, c.r[v1].w[0]);
    li(c, v0, dato::tv_unidad_con_caja);
    g.write32(base + efecto_historia_tres_sonidos::tabla_virtual_3, c.r[v0].w[0]);
    g.write8(base + 60u, 0u);
    g.write8(base + efecto_historia_tres_sonidos::inicio_hecho, 0u);
    li(c, a3, base + 160u);
    g.write32(base + 64u, 0u);
    li(c, v0, base + efecto_historia_tres_sonidos::primer_hijo);
    g.write32(base + 68u, 0u);
    li(c, a2, 0x004D05D0u);
    g.write16(base + 72u, 0u);
    li(c, a1, 0x004D05D8u);
    g.write32(base + efecto_historia_tres_sonidos::tabla_virtual, c.r[a2].w[0]);
    li(c, a0, dato::tv_efecto_historia_tres_sonidos);
    g.write32(base + efecto_historia_tres_sonidos::tabla_virtual_2, c.r[a1].w[0]);
    c.r[v1].sd[0] = i32(f32(1.0f));
    g.write32(base + efecto_historia_tres_sonidos::tabla_virtual_3, c.r[a0].w[0]);
    const bool fill = c.r[a3].d[0] < c.r[v0].d[0];
    static const std::uint32_t kZero[] = {76u, 80u, 84u, 88u, 96u, 100u, 104u};
    for (const std::uint32_t off : kZero) g.write32(base + off, 0u);
    g.write32(base + 108u, c.r[v1].w[0]);
    g.write32(base + efecto_historia_tres_sonidos::arreglo_modelos_efecto, 0u);
    g.write32(base + efecto_historia_tres_sonidos::segundo_hijo, 0u);
    g.write32(base + 144u, 0u);
    g.write32(base + 148u, 0u);
    g.write32(base + 152u, 0u);
    g.cycles(43);
    g.write32(base + 156u, c.r[v1].w[0]);
    if (fill) {
        li(c, a1, base + 160u);
        li(c, a0, base + 80u);
        li(c, v0, c.r[v0].w[0] - c.r[a1].w[0]);
        li(c, v1, c.r[v0].w[0] + 15u);
        g.cycles(6);
        const bool nonneg = c.r[v1].sd[0] >= 0;
        li(c, v0, u32(i32(c.r[v1].w[0]) >> 4));
        if (!nonneg) {
            li(c, v0, c.r[v1].w[0] + 15u);
            li(c, v0, u32(i32(c.r[v0].w[0]) >> 4));
            g.cycles(2);
        }
        li(c, v0, c.r[v0].w[0] + 1u);
        const bool small = c.r[v0].sd[0] < 9ll;
        g.cycles(4);
        if (!small) {
            li(c, v0, base + efecto_historia_tres_sonidos::primer_hijo);
            const bool below = c.r[v0].d[0] < c.r[a1].d[0];
            g.cycles(4);
            if (!below) {
                c.r[v1].sd[0] = i32(f32(1.0f));
                g.cycles(1);
                for (;;) {
                    for (std::uint32_t i = 0; i < 32u; ++i) {
                        g.write32(c.r[a3].w[0] + 4u * i, (i & 3u) == 3u ? c.r[v1].w[0] : 0u);
                    }
                    li(c, a3, c.r[a3].w[0] + 128u);
                    c.r[v0].d[0] = c.r[a3].d[0] < c.r[a0].d[0] ? 1ull : 0ull;
                    g.cycles(36);
                    if (c.r[v0].d[0] == 0ull) break;
                    co_await g.loop(0x003A4748u);
                }
            }
        }
        li(c, a0, base + efecto_historia_tres_sonidos::primer_hijo);
        g.cycles(4);
        if (c.r[a3].d[0] < c.r[a0].d[0]) {
            c.r[v1].sd[0] = i32(f32(1.0f));
            g.cycles(1);
            for (;;) {
                g.write32(c.r[a3].w[0], 0u);
                g.write32(c.r[a3].w[0] + 4u, 0u);
                g.write32(c.r[a3].w[0] + 8u, 0u);
                g.write32(c.r[a3].w[0] + 12u, c.r[v1].w[0]);
                li(c, a3, c.r[a3].w[0] + 16u);
                c.r[v0].d[0] = c.r[a3].d[0] < c.r[a0].d[0] ? 1ull : 0ull;
                g.cycles(8);
                if (c.r[v0].d[0] == 0ull) break;
                co_await g.loop(0x003A47ECu);
            }
            g.cycles(1);
        }
    }
    g.write32(base + efecto_historia_tres_sonidos::primer_hijo, 0u);
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_00395EB0: si +76 esta vacio crea el objeto de 16 bytes de construct_0014D940, lo arma con texture_pair_create_buffers_0014D7B0 (512, 512) y
// pone 1 en +568; copia el bloque de +64 a uno nuevo (+68) con decompress_then_10f6e0_001892C0, lo entrega a +60 (clear_fields_then_154ca0_00154110,
// request_bind_header_00153FE0) y libera +64; crea +80 (80 bytes, construct_new_array_001022A0 con 0x14D5C0/0x14D560), lo une con texture_setup_from_tim_header_0014CD50,
// construye en +84 el objeto de 528 bytes (tablas 0x4BB220/0x4BB228/0x4BB234/0x4BB270), llama a sus metodos +104,
// +112 y +124 con la clave de 0x47BFE8 y deja -1 en +544.
Task build_view_395eb0(Guest &g) {
    Cpu &c = *g.c;
    li(c, v0, g.read32(c.r[a0].w[0] + escena_fundido_voz_camara::buferes_textura));
    g.cycles(7);
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t base = u32(self);
    if (c.r[v0].d[0] == 0ull) {
        g.cycles(2);
        li(c, a0, 16u);
        co_await g.invoke(fn::operator_new_00100590, 0x00395ED4u);
        g.cycles(2);
        const std::uint64_t obj = c.r[v0].d[0];
        if (obj != 0ull) {
            g.cycles(2);
            c.r[a0].d[0] = obj;
            co_await g.invoke(fn::construct_0014D940, 0x00395EE4u);
        }
        g.write32(base + escena_fundido_voz_camara::buferes_textura, u32(obj));
        li(c, a1, 512u);
        li(c, a0, g.read32(base + escena_fundido_voz_camara::buferes_textura));
        c.r[a2].d[0] = c.r[a1].d[0];
        c.r[a3].d[0] = 0ull;
        g.cycles(7);
        li(c, t0, 1u);
        co_await g.invoke(fn::texture_pair_create_buffers_0014D7B0, 0x00395F00u);
        li(c, v0, 1u);
        g.write8(base + escena_fundido_voz_camara::recursos_cargados, u8(c.r[v0].w[0]));
        g.cycles(2);
    }
    const std::uint64_t src = word(g.read32(base + escena_fundido_voz_camara::memoria_archivo));
    g.cycles(3);
    li(c, a0, g.read32(u32(src) + 8u));
    co_await g.invoke(fn::operator_new_array_00100480, 0x00395F14u);
    g.write32(base + 68u, c.r[v0].w[0]);
    li(c, a1, g.read32(base + 68u));
    g.cycles(4);
    c.r[a0].d[0] = src;
    co_await g.invoke(fn::decompress_then_10f6e0_001892C0, 0x00395F24u);
    g.cycles(2);
    li(c, a0, g.read32(base + escena_fundido_voz_camara::archivo_paquete));
    co_await g.invoke(fn::clear_fields_then_154ca0_00154110, 0x00395F2Cu);
    li(c, a1, g.read32(base + 68u));
    g.cycles(3);
    li(c, a0, g.read32(base + escena_fundido_voz_camara::archivo_paquete));
    co_await g.invoke(fn::request_bind_header_00153FE0, 0x00395F38u);
    g.cycles(2);
    li(c, a0, g.read32(base + escena_fundido_voz_camara::memoria_archivo));
    co_await g.invoke(fn::operator_delete_00100400, 0x00395F40u);
    li(c, a0, 80u);
    g.cycles(3);
    g.write32(base + escena_fundido_voz_camara::memoria_archivo, 0u);
    co_await g.invoke(fn::operator_new_array_00100480, 0x00395F4Cu);
    g.cycles(2);
    std::uint64_t made = c.r[v0].d[0];
    if (made != 0ull) {
        c.r[a0].d[0] = made;
        li(c, a1, 0x0014D5C0u);
        li(c, a2, 0x0014D560u);
        li(c, a3, 64u);
        g.cycles(8);
        li(c, t0, 1u);
        co_await g.invoke(fn::construct_new_array_001022A0, 0x00395F74u);
        made = c.r[v0].d[0];
        g.cycles(1);
    }
    g.write32(base + escena_fundido_voz_camara::arreglo_texturas, u32(made));
    li(c, a1, 3u);
    li(c, a0, g.read32(base + escena_fundido_voz_camara::archivo_paquete));
    g.cycles(5);
    c.r[a2].d[0] = 0ull;
    co_await g.invoke(fn::find_file_entry_by_id_occurrence_00153E90, 0x00395F8Cu);
    li(c, a0, g.read32(base + escena_fundido_voz_camara::arreglo_texturas));
    c.r[a1].d[0] = c.r[v0].d[0];
    li(c, a2, g.read32(base + escena_fundido_voz_camara::buferes_textura));
    c.r[a3].d[0] = c.r[v0].d[0];
    g.cycles(6);
    c.r[t0].d[0] = 0ull;
    co_await g.invoke(fn::texture_setup_from_tim_header_0014CD50, 0x00395FA4u);
    g.cycles(2);
    li(c, a0, 528u);
    co_await g.invoke(fn::operator_new_00100590, 0x00395FACu);
    g.cycles(2);
    const std::uint64_t view = c.r[v0].d[0];
    const std::uint32_t vb = u32(view);
    if (view != 0ull) {
        c.r[a0].d[0] = view;
        g.cycles(3);
        li(c, a1, 1536u);
        co_await g.invoke(fn::task_construct_00136ED0, 0x00396028u);
        g.cycles(2);
        li(c, a0, vb + 60u);
        co_await g.invoke(fn::task_construct_with_unit_scale_0013F640, 0x00396030u);
        g.cycles(2);
        li(c, a0, vb + 104u);
        co_await g.invoke(fn::construct_zeroed_six_field_record_00161610, 0x00396038u);
        li(c, v1, dato::tv_tarea_adjunta_de_modelo);
        li(c, v0, dato::tv_tarea_escenario);
        g.write32(vb + 56u, c.r[v1].w[0]);
        li(c, a0, vb + 160u);
        g.write32(vb + 20u, c.r[v0].w[0]);
        li(c, v1, dato::tv_tarea_con_tablas_modelo);
        li(c, v0, dato::tv_tarea_modelos_combate);
        g.write32(vb + 36u, c.r[v1].w[0]);
        g.write32(vb + 72u, c.r[v0].w[0]);
        g.write32(vb + 128u, 0u);
        g.write8(vb + 132u, 0u);
        g.write32(vb + 136u, 0u);
        g.write8(vb + 140u, 0u);
        g.write8(vb + 141u, 0u);
        g.write16(vb + 142u, 0u);
        g.write16(vb + 144u, 0u);
        g.write32(vb + 148u, 0u);
        g.cycles(23);
        g.write32(vb + 152u, 0u);
        co_await g.invoke(fn::stage_construct_clear_fields_and_slots_00161460, 0x00396094u);
        g.write16(vb + 512u, 0u);
        g.cycles(3);
        g.write32(vb + 516u, 0u);
        co_await g.loop(0x00395FB4u);
    }
    g.write32(base + escena_fundido_voz_camara::vista_3d, vb);
    li(c, a0, g.read32(base + escena_fundido_voz_camara::vista_3d));
    li(c, a1, 26u);
    const std::uint64_t key = g.read16(0x0047BFE8u);
    c.r[v0].sd[0] = i32(0x00480000u);
    c.r[a3].d[0] = 0ull;
    li(c, t0, 1u);
    std::uint32_t fn = g.read32(c.r[a0].w[0] + 56u);
    fn = g.read32(fn + 104u);
    g.cycles(11);
    c.r[a2].d[0] = key;
    co_await g.invoke(fn, 0x00395FE0u);
    li(c, a0, g.read32(base + escena_fundido_voz_camara::vista_3d));
    li(c, a1, g.read32(base + escena_fundido_voz_camara::buferes_textura));
    fn = g.read32(c.r[a0].w[0] + 56u);
    fn = g.read32(fn + 112u);
    g.cycles(6);
    c.r[a2].d[0] = 0ull;
    co_await g.invoke(fn, 0x00395FF8u);
    li(c, a0, g.read32(base + escena_fundido_voz_camara::vista_3d));
    c.r[a2].d[0] = key;
    fn = g.read32(c.r[a0].w[0] + 56u);
    fn = g.read32(fn + 124u);
    g.cycles(6);
    li(c, a1, 45u);
    co_await g.invoke(fn, 0x00396010u);
    li(c, v1, 0xFFFFFFFFu);
    g.cycles(3);
    g.write32(base + escena_fundido_voz_camara::flujo_audio_secundario, c.r[v1].w[0]);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_003B6040: avanza por el paso de +0. Paso 0: arma dos entradas (indices 3 y 4) con file_request_entry_002219F0, file_request_entry_00221930,
// set_word_at_0_return_self_00221920 y u16_table_entry_offset_address_00221900 sobre lo que da entry_method_24_then_3ada60_003ADB20 con +84, las pasa a create_timer_003B64D0 y sube el paso. Paso 1:
// espera a la ventana de +72 (+176 lista) y sube el paso si +180 es 0, o pone 6 en +92 y vuelve a 0. Paso 2: si el
// metodo +120 de la ventana da distinto de 0, la libera (metodo +44, a1 = 1), pone 3 en +92 y vuelve a 0.
Task run_steps_3b6040(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t base = u32(self);
    c.r[a0].d[0] = g.read16(base);
    g.cycles(8);
    if (c.r[a0].d[0] == 0ull) {
        li(c, a0, g.read32(base + menu_historia_por_pasos::conjunto_recursos));
        g.cycles(3);
        c.r[a1].d[0] = 0ull;
        co_await g.invoke(fn::entry_method_24_then_3ada60_003ADB20, 0x003B60D8u);
        g.write32(c.r[sp].w[0] + 76u, c.r[v0].w[0]);
        li(c, v1, c.r[sp].w[0] + 56u);
        g.cycles(4);
        li(c, v0, 12u);
        if (c.r[v1].d[0] != 0ull) {
            for (;;) {
                g.write8(c.r[v1].w[0], 0u);
                li(c, v0, c.r[v0].w[0] - 1u);
                li(c, v1, c.r[v1].w[0] + 1u);
                g.cycles(7);
                if (c.r[v0].d[0] == 0ull) break;
                co_await g.loop(0x003B60E8u);
            }
        }
        static const std::uint32_t kBacks[2][5] = {
            {0x003B6114u, 0x003B6120u, 0x003B612Cu, 0x003B6138u, 0x003B6144u},
            {0x003B6158u, 0x003B6164u, 0x003B6170u, 0x003B617Cu, 0x003B6188u},
        };
        for (std::uint32_t i = 0; i < 2u; ++i) {
            const std::uint64_t key = g.read16(c.r[gp].w[0] - gp_::idioma_textos);
            const std::uint32_t local = c.r[sp].w[0] + 72u - 4u * i;
            li(c, a0, c.r[sp].w[0] + 76u);
            if (i == 1u) g.write32(c.r[sp].w[0] + 56u, c.r[v0].w[0]);
            g.cycles(i == 0u ? 4 : 5);
            c.r[a1].d[0] = key;
            co_await g.invoke(fn::file_request_entry_002219F0, kBacks[i][0]);
            li(c, a0, c.r[sp].w[0] + 76u);
            g.cycles(3);
            c.r[a1].d[0] = key;
            co_await g.invoke(fn::file_request_entry_002219F0, kBacks[i][1]);
            c.r[a1].d[0] = key;
            g.cycles(3);
            li(c, a0, c.r[sp].w[0] + 76u);
            co_await g.invoke(fn::file_request_entry_00221930, kBacks[i][2]);
            c.r[a1].d[0] = c.r[v0].d[0];
            g.cycles(3);
            li(c, a0, local);
            co_await g.invoke(fn::set_word_at_0_return_self_00221920, kBacks[i][3]);
            li(c, a0, local);
            g.cycles(3);
            li(c, a1, 3u + i);
            co_await g.invoke(fn::u16_table_entry_offset_address_00221900, kBacks[i][4]);
        }
        g.write32(c.r[sp].w[0] + 60u, c.r[v0].w[0]);
        c.r[a0].d[0] = self;
        li(c, a1, c.r[sp].w[0] + 56u);
        li(c, a2, 2u);
        g.cycles(6);
        c.r[a3].d[0] = 0ull;
        co_await g.invoke(fn::create_timer_003B64D0, 0x003B61A0u);
        c.r[v1].d[0] = g.read16(base);
        li(c, v1, c.r[v1].w[0] + 1u);
        g.cycles(4);
        g.write16(base, u16(c.r[v1].w[0]));
        co_await g.loop(0x003B60C4u);
        g.cycles(6);
        co_return c.r[v0].d[0];
    }
    li(c, v1, 1u);
    g.cycles(3);
    if (c.r[a0].d[0] == c.r[v1].d[0]) {
        li(c, a0, g.read32(base + 72u));
        c.r[v1].d[0] = g.read8(c.r[a0].w[0] + 176u);
        g.cycles(4);
        if (c.r[v1].d[0] != 0ull) {
            c.r[v1].sd[0] = i16(g.read16(c.r[a0].w[0] + 180u));
            g.cycles(3);
            if (c.r[v1].d[0] == 0ull) {
                c.r[v1].d[0] = g.read16(base);
                li(c, v1, c.r[v1].w[0] + 1u);
                g.cycles(4);
                g.write16(base, u16(c.r[v1].w[0]));
            } else {
                li(c, v1, 6u);
                g.write32(base + 92u, c.r[v1].w[0]);
                g.write16(base, 0u);
                g.cycles(5);
                g.write32(base + 104u, 0u);
            }
            co_await g.loop(0x003B60C4u);
            g.cycles(2);
        } else {
            g.cycles(1);
        }
        g.cycles(4);
        co_return c.r[v0].d[0];
    }
    li(c, v1, 2u);
    g.cycles(3);
    if (c.r[a0].d[0] != c.r[v1].d[0]) {
        g.cycles(5);
        co_return c.r[v0].d[0];
    }
    li(c, a0, g.read32(base + 72u));
    std::uint32_t fn = g.read32(c.r[a0].w[0] + 56u);
    fn = g.read32(fn + 120u);
    g.cycles(5);
    co_await g.invoke(fn, 0x003B608Cu);
    g.cycles(2);
    if (c.r[v0].d[0] == 0ull) {
        g.cycles(5);
        co_return c.r[v0].d[0];
    }
    li(c, a0, g.read32(base + 72u));
    g.cycles(3);
    if (c.r[a0].d[0] != 0ull) {
        fn = g.read32(c.r[a0].w[0] + 56u);
        fn = g.read32(fn + 44u);
        g.cycles(4);
        li(c, a1, 1u);
        co_await g.invoke(fn, 0x003B60B0u);
    }
    g.write32(base + 72u, 0u);
    li(c, v1, 3u);
    g.write32(base + 92u, c.r[v1].w[0]);
    g.write16(base, 0u);
    g.write32(base + 104u, 0u);
    g.cycles(11);
    co_return c.r[v0].d[0];
}

// FUN_00377F20: revisa que el registro en a0 tenga valores en rango (+0 < 2, +2 < 13, +4 y +6 < 5, +8 entre 0 y
// 99999, +12 y +16 no mayores que el u16 de 0x0047A892, +20 < 51, +30 < 2, 24 slots en +76 y 5 slots en +124 libres
// (0xFFFF) o < 13) y luego que record_validate_field_ranges_003780D0 acepte +36 y +56. Devuelve 1 si todo pasa, si no 0.
Task check_record_377f20(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t base = u32(self);
    auto fail = [&]() {
        g.cycles(2);
        c.r[v0].d[0] = 0ull;
        g.cycles(4);
    };
    c.r[v0].d[0] = g.read16(base);
    g.cycles(7);
    if (!(c.r[v0].sd[0] < 2ll)) { fail(); co_return c.r[v0].d[0]; }
    c.r[v0].d[0] = g.read16(base + 2u);
    g.cycles(4);
    if (!(c.r[v0].sd[0] < 13ll)) { fail(); co_return c.r[v0].d[0]; }
    c.r[v0].d[0] = g.read16(base + 4u);
    g.cycles(4);
    if (!(c.r[v0].sd[0] < 5ll)) { fail(); co_return c.r[v0].d[0]; }
    c.r[v0].d[0] = g.read16(base + 6u);
    g.cycles(4);
    if (!(c.r[v0].sd[0] < 5ll)) { fail(); co_return c.r[v0].d[0]; }
    li(c, v0, g.read32(base + 8u));
    g.cycles(3);
    if (c.r[v0].sd[0] < 0) { fail(); co_return c.r[v0].d[0]; }
    g.cycles(5);
    if (!(c.r[v0].sd[0] < 100000ll)) { fail(); co_return c.r[v0].d[0]; }
    c.r[v0].sd[0] = i32(0x00480000u);
    li(c, v1, g.read32(base + 12u));
    c.r[a0].d[0] = g.read16(c.r[v0].w[0] - 22382u);
    g.cycles(6);
    if (c.r[a0].d[0] < c.r[v1].d[0]) { fail(); co_return c.r[v0].d[0]; }
    li(c, v0, g.read32(base + 16u));
    g.cycles(4);
    if (c.r[a0].d[0] < c.r[v0].d[0]) { fail(); co_return c.r[v0].d[0]; }
    c.r[v0].d[0] = g.read16(base + 20u);
    g.cycles(4);
    if (!(c.r[v0].sd[0] < 51ll)) { fail(); co_return c.r[v0].d[0]; }
    c.r[v0].d[0] = g.read8(base + 30u);
    g.cycles(4);
    if (!(c.r[v0].sd[0] < 2ll)) { fail(); co_return c.r[v0].d[0]; }
    c.r[a1].d[0] = 0ull;
    c.r[a0].d[0] = self;
    c.r[v1].d[0] = 65535ull;
    g.cycles(3);
    for (;;) {
        c.r[v0].d[0] = g.read16(c.r[a0].w[0] + 76u);
        g.cycles(3);
        if (c.r[v0].d[0] != c.r[v1].d[0]) {
            c.r[v0].d[0] = c.r[v0].sd[0] < 13ll ? 1ull : 0ull;
            g.cycles(3);
            if (c.r[v0].d[0] == 0ull) { fail(); co_return c.r[v0].d[0]; }
        }
        li(c, a1, c.r[a1].w[0] + 1u);
        c.r[v0].d[0] = c.r[a1].sd[0] < 24ll ? 1ull : 0ull;
        g.cycles(4);
        const bool again = c.r[v0].d[0] != 0ull;
        li(c, a0, c.r[a0].w[0] + 2u);
        if (!again) break;
        co_await g.loop(0x00377FE0u);
    }
    c.r[a1].d[0] = 0ull;
    c.r[a0].d[0] = self;
    c.r[v1].d[0] = 65535ull;
    g.cycles(3);
    for (;;) {
        c.r[v0].d[0] = g.read16(c.r[a0].w[0] + 124u);
        g.cycles(3);
        if (c.r[v0].d[0] != c.r[v1].d[0]) {
            c.r[v0].d[0] = c.r[v0].sd[0] < 13ll ? 1ull : 0ull;
            g.cycles(3);
            if (c.r[v0].d[0] == 0ull) { fail(); co_return c.r[v0].d[0]; }
        }
        li(c, a1, c.r[a1].w[0] + 1u);
        c.r[v0].d[0] = c.r[a1].sd[0] < 5ll ? 1ull : 0ull;
        g.cycles(4);
        const bool again = c.r[v0].d[0] != 0ull;
        li(c, a0, c.r[a0].w[0] + 2u);
        if (!again) break;
        co_await g.loop(0x00378064u);
    }
    g.cycles(2);
    li(c, a0, base + 36u);
    co_await g.invoke(fn::record_validate_field_ranges_003780D0, 0x0037809Cu);
    c.r[v0].d[0] = c.r[v0].d[0] & 255ull;
    g.cycles(3);
    if (c.r[v0].d[0] == 0ull) {
        g.cycles(2);
        c.r[v0].d[0] = 0ull;
    } else {
        g.cycles(2);
        li(c, a0, base + 56u);
        co_await g.invoke(fn::record_validate_field_ranges_003780D0, 0x003780B8u);
        c.r[v0].d[0] = c.r[v0].d[0] & 255ull;
        c.r[v0].d[0] = 0ull < c.r[v0].d[0] ? 1ull : 0ull;
        g.cycles(2);
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_003A9730: guarda a1 en +60 y a2 en +132, toma de las tablas 0x0047F420 (18 bytes por entrada), 0x00407F40,
// 0x00407F70 y 0x0047F780 los datos del tipo, arma dos arreglos con construct_new_array_001022A0 (28 y 48 bytes por elemento, +88 y
// +108), una lista de punteros en +100 puesta en cero y un objeto de 496 bytes en +104 que se registra con pointer_array_insert_at_index_00321C40.
Task setup_tables_3a9730(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t base = u32(self);
    c.r[v1].sd[0] = i32(0x00400000u);
    c.r[v0].sd[0] = i32(0x00480000u);
    li(c, v1, c.r[v1].w[0] + 32624u);
    li(c, v0, c.r[v0].w[0] - 2176u);
    g.write16(base + 60u, u16(c.r[a1].w[0]));
    g.write16(base + cinematica_historia_efectos::indice_posicion, u16(c.r[a2].w[0]));
    c.r[a1].sd[0] = i32(0x00400000u);
    c.r[t0].d[0] = g.read16(base + 60u);
    c.r[a2].sd[0] = i32(0x00480000u);
    li(c, a2, c.r[a2].w[0] - 3040u);  // dato tabla_costos_entradas_historia
    li(c, a1, c.r[a1].w[0] + 32576u);
    li(c, a3, c.r[t0].w[0] << 3);
    li(c, a3, c.r[a3].w[0] + c.r[t0].w[0]);
    li(c, a3, c.r[a3].w[0] << 1);
    li(c, a2, c.r[a2].w[0] + c.r[a3].w[0]);
    c.r[a2].d[0] = g.read16(c.r[a2].w[0] + 14u);
    g.write16(base + cinematica_historia_efectos::indice_tabla_datos, u16(c.r[a2].w[0]));
    c.r[a2].d[0] = g.read16(base + cinematica_historia_efectos::indice_tabla_datos);
    li(c, a2, c.r[a2].w[0] << 2);
    li(c, a1, c.r[a1].w[0] + c.r[a2].w[0]);
    li(c, a1, g.read32(c.r[a1].w[0]));
    g.write32(base + cinematica_historia_efectos::tabla_efectos, c.r[a1].w[0]);
    c.r[a1].d[0] = g.read16(base + cinematica_historia_efectos::indice_tabla_datos);
    li(c, a1, c.r[a1].w[0] << 2);
    li(c, v1, c.r[v1].w[0] + c.r[a1].w[0]);
    li(c, v1, g.read32(c.r[v1].w[0]));
    g.write32(base + cinematica_historia_efectos::tabla_indices_textura, c.r[v1].w[0]);
    c.r[v1].d[0] = g.read16(base + cinematica_historia_efectos::indice_tabla_datos);
    li(c, v1, c.r[v1].w[0] << 1);
    li(c, v0, c.r[v0].w[0] + c.r[v1].w[0]);
    c.r[v0].d[0] = g.read16(c.r[v0].w[0]);
    g.write16(base + cinematica_historia_efectos::cantidad_efectos, u16(c.r[v0].w[0]));
    std::uint64_t count = g.read16(base + cinematica_historia_efectos::cantidad_efectos);
    li(c, v0, u32(count) << 3);
    li(c, v0, c.r[v0].w[0] - u32(count));
    li(c, v0, c.r[v0].w[0] << 2);
    g.cycles(47);
    li(c, a0, c.r[v0].w[0] + 16u);
    co_await g.invoke(fn::operator_new_array_00100480, 0x003A97ECu);
    g.cycles(2);
    std::uint64_t first = c.r[v0].d[0];
    if (c.r[v0].d[0] != 0ull) {
        c.r[a1].sd[0] = i32(0x00220000u);
        c.r[a2].sd[0] = i32(0x00220000u);
        c.r[t0].d[0] = count;
        c.r[a0].d[0] = first;
        li(c, a1, c.r[a1].w[0] + 12592u);
        li(c, a2, c.r[a2].w[0] + 12208u);
        g.cycles(9);
        li(c, a3, 28u);
        co_await g.invoke(fn::construct_new_array_001022A0, 0x003A9818u);
        first = c.r[v0].d[0];
        g.cycles(1);
    }
    g.write32(base + cinematica_historia_efectos::arreglo_efectos, u32(first));
    count = g.read16(base + cinematica_historia_efectos::cantidad_efectos);
    li(c, v0, u32(count) << 1);
    li(c, v0, c.r[v0].w[0] + u32(count));
    li(c, v0, c.r[v0].w[0] << 4);
    g.cycles(8);
    li(c, a0, c.r[v0].w[0] + 16u);
    co_await g.invoke(fn::operator_new_array_00100480, 0x003A983Cu);
    g.cycles(2);
    std::uint64_t second = c.r[v0].d[0];
    if (c.r[v0].d[0] != 0ull) {
        c.r[a1].sd[0] = i32(0x00180000u);
        c.r[a2].sd[0] = i32(0x00170000u);
        c.r[t0].d[0] = count;
        c.r[a0].d[0] = second;
        li(c, a1, c.r[a1].w[0] - 13888u);
        li(c, a2, c.r[a2].w[0] + 19840u);
        g.cycles(9);
        li(c, a3, 48u);
        co_await g.invoke(fn::construct_new_array_001022A0, 0x003A9868u);
        second = c.r[v0].d[0];
        g.cycles(1);
    }
    g.write32(base + 108u, u32(second));
    c.r[v0].d[0] = g.read16(base + cinematica_historia_efectos::cantidad_efectos);
    g.cycles(4);
    li(c, a0, c.r[v0].w[0] << 2);
    co_await g.invoke(fn::operator_new_array_00100480, 0x003A987Cu);
    g.write32(base + 100u, c.r[v0].w[0]);
    c.r[v0].d[0] = g.read16(base + cinematica_historia_efectos::cantidad_efectos);
    const bool any = 0ll < c.r[v0].sd[0];
    g.cycles(5);
    c.r[a0].d[0] = 0ull;
    if (any) {
        c.r[v1].d[0] = 0ull;
        g.cycles(1);
        for (;;) {
            li(c, v0, g.read32(base + 100u));
            li(c, a0, c.r[a0].w[0] + 1u);
            li(c, v0, c.r[v0].w[0] + c.r[v1].w[0]);
            g.write32(c.r[v0].w[0], 0u);
            c.r[v0].d[0] = g.read16(base + cinematica_historia_efectos::cantidad_efectos);
            c.r[v0].d[0] = c.r[a0].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
            g.cycles(8);
            const bool again = c.r[v0].d[0] != 0ull;
            li(c, v1, c.r[v1].w[0] + 4u);
            if (!again) break;
            co_await g.loop(0x003A9894u);
        }
        g.cycles(1);
    }
    g.cycles(2);
    li(c, a0, 496u);
    co_await g.invoke(fn::operator_new_00100590, 0x003A98C0u);
    g.cycles(2);
    const std::uint64_t node = c.r[v0].d[0];
    const std::uint32_t nb = u32(node);
    if (c.r[v0].d[0] != 0ull) {
        li(c, a1, 500u);
        c.r[a0].d[0] = node;
        c.r[a2].d[0] = c.r[a1].d[0];
        g.cycles(5);
        c.r[a3].d[0] = c.r[a1].d[0];
        co_await g.invoke(fn::layer_owner_construct_with_three_lists_0031A290, 0x003A9904u);
        const std::uint32_t inner = nb + 240u;
        li(c, a1, 16u);
        li(c, a0, inner + 4u);
        c.r[a2].d[0] = 0ull;
        g.cycles(6);
        g.write32(nb + 240u, c.r[a0].w[0]);
        co_await g.invoke(fn::pointer_array_construct_with_capacity_00321E50, 0x003A991Cu);
        g.cycles(2);
        li(c, a0, inner + 32u);
        co_await g.invoke(fn::set_table_then_calls_0031C550, 0x003A9924u);
        c.r[v0].sd[0] = i32(0x004C0000u);
        g.write32(inner + 240u, inner);
        li(c, v0, c.r[v0].w[0] - 27056u);  // dato tv_camara_vista
        c.r[a0].d[0] = node;
        g.write32(nb + 144u, c.r[v0].w[0]);
        g.cycles(7);
        li(c, a1, nb + 272u);
        co_await g.invoke(fn::set_pointer_236_update_flag_0031A180, 0x003A9940u);
        g.cycles(2);
        g.write32(base + cinematica_historia_efectos::capa_camara, nb);
        co_await g.loop(0x003A98CCu);
    } else {
        g.write32(base + cinematica_historia_efectos::capa_camara, nb);
        g.cycles(1);
    }
    li(c, v0, g.read32(c.r[gp].w[0] - gp_::puntero_estado_mapa_historia));
    li(c, v0, g.read32(c.r[v0].w[0] + escena_historia::tarea_unidades));
    li(c, v0, g.read32(c.r[v0].w[0] + tarea_cuatro_unidades::vista_camara_b));
    li(c, a0, g.read32(c.r[v0].w[0] + camara_2::arreglo_punteros));
    li(c, a2, g.read32(c.r[a0].w[0] + 16u));
    g.cycles(7);
    li(c, a1, g.read32(base + cinematica_historia_efectos::capa_camara));
    co_await g.invoke(fn::pointer_array_insert_at_index_00321C40, 0x003A98E8u);
    g.cycles(2);
    g.write8(base + 140u, 0u);
    g.cycles(8);
    co_return c.r[v0].d[0];
}

// FUN_00352150: si +60 esta activo consulta los metodos +24 y +28 de la tabla en +76 sobre +60; si el primero da 0
// carga el bloque de +548 (operator_new_array_00100480 y decompress_then_10f6e0_001892C0 a +552), crea los objetos de +560 (4 bytes) y +556 (976 bytes,
// construct_003322B0), arma el texto con file_request_construct_00154D40/clear_fields_then_154ca0_00154110, lo pasa a dialogue_text_window_create_and_layout_00331E70 con las posiciones de
// 0x00479150 y 0x00479128 y libera +548. Devuelve 1 si el primer metodo dio distinto de 0, si no 0.
Task load_block_352150(Guest &g) {
    Cpu &c = *g.c;
    c.r[v0].d[0] = g.read8(c.r[a0].w[0] + 60u);
    g.cycles(10);
    const std::uint32_t self = c.r[a0].w[0];
    if (c.r[v0].d[0] == 0ull) {
        g.cycles(2);
        c.r[v0].d[0] = 0ull;
        g.cycles(8);
        co_return c.r[v0].d[0];
    }
    std::uint32_t target = g.read32(g.read32(self + 76u) + 24u);
    g.cycles(4);
    li(c, a0, self + 60u);
    co_await g.invoke(target, 0x00352190u);
    g.cycles(2);
    if (c.r[v0].d[0] != 0ull) {
        g.cycles(2);
        li(c, v0, 1u);
        g.cycles(8);
        co_return c.r[v0].d[0];
    }
    target = g.read32(g.read32(self + 76u) + 28u);
    g.cycles(4);
    li(c, a0, self + 60u);
    co_await g.invoke(target, 0x003521B0u);
    std::uint64_t block = word(g.read32(self + 548u));
    g.cycles(3);
    li(c, a0, g.read32(u32(block) + 8u));
    co_await g.invoke(fn::operator_new_array_00100480, 0x003521BCu);
    g.write32(self + 552u, c.r[v0].w[0]);
    li(c, a1, g.read32(self + 552u));
    g.cycles(4);
    c.r[a0].d[0] = block;
    co_await g.invoke(fn::decompress_then_10f6e0_001892C0, 0x003521CCu);
    li(c, a1, g.read32(self + 552u));
    g.cycles(3);
    li(c, a0, self + 60u);
    co_await g.invoke(fn::request_bind_header_00153FE0, 0x003521D8u);
    li(c, v0, g.read32(self + 80u));
    li(c, a0, self + 480u);
    li(c, v1, g.read32(self + 84u));
    li(c, a3, 0u - 1u);
    li(c, a2, g.read32(self + 544u));
    c.r[t0].d[0] = 0ull;
    li(c, v0, g.read32(c.r[v0].w[0]));
    g.cycles(9);
    li(c, a1, c.r[v1].w[0] + c.r[v0].w[0]);
    co_await g.invoke(fn::call_0014cfd0_0014cd50_0014CFD0, 0x003521FCu);
    g.cycles(2);
    li(c, a0, 4u);
    co_await g.invoke(fn::operator_new_00100590, 0x00352204u);
    g.cycles(2);
    if (c.r[v0].d[0] != 0ull) {
        li(c, a0, g.read32(self + 80u));
        li(c, v1, g.read32(self + 84u));
        li(c, a0, g.read32(c.r[a0].w[0] + 4u));
        li(c, v1, c.r[v1].w[0] + c.r[a0].w[0]);
        g.cycles(6);
        g.write32(c.r[v0].w[0], c.r[v1].w[0]);
        co_await g.loop(0x0035220Cu);
    }
    g.write32(self + 560u, c.r[v0].w[0]);
    g.cycles(3);
    li(c, a0, 976u);
    co_await g.invoke(fn::operator_new_00100590, 0x00352218u);
    g.cycles(2);
    std::uint64_t obj = c.r[v0].d[0];
    if (c.r[v0].d[0] != 0ull) {
        c.r[a0].d[0] = obj;
        g.cycles(3);
        li(c, a1, 1u);
        co_await g.invoke(fn::construct_003322B0, 0x0035222Cu);
    }
    g.write32(self + 556u, u32(obj));
    const std::uint32_t sp0 = c.r[sp].w[0];
    c.r[v0].sd[0] = i32(0x00480000u);
    std::uint32_t fp3 = g.read32(c.r[v0].w[0] - 28336u);  // dato ventana_texto_lugar
    c.r[v1].sd[0] = i32(0x00480000u);
    const std::uint32_t fp4 = 0u;
    const std::uint32_t fp2 = g.read32(c.r[v0].w[0] - 28332u);
    fp3 = fp::ee::add(c.fcr31, fp3, fp4);
    g.write32(sp0 + 144u, fp3);
    c.r[v0].sd[0] = i32(f32(24.0f));
    std::uint32_t fp1 = c.r[v0].w[0];
    c.r[v0].sd[0] = i32(0x00480000u);
    c.f[0] = g.read32(c.r[v0].w[0] - 28328u);
    fp1 = fp::ee::add(c.fcr31, fp2, fp1);
    g.write32(sp0 + 148u, fp1);
    c.f[0] = fp::ee::add(c.fcr31, c.f[0], fp4);
    c.r[v0].sd[0] = i32(f32(1.0f));
    g.write32(sp0 + 156u, c.r[v0].w[0]);
    c.r[v0].sd[0] = i32(0x00480000u);
    g.write32(sp0 + 152u, c.f[0]);
    fp1 = g.read32(c.r[v1].w[0] - 28376u);  // dato posicion_inicial_ventana_x
    c.f[0] = g.read32(c.r[v0].w[0] - 28372u);  // dato posicion_inicial_ventana_y
    g.write32(sp0 + 168u, fp1);
    g.cycles(25);
    g.write32(sp0 + 172u, c.f[0]);
    co_await g.invoke(fn::get_game_001363C0, 0x00352290u);
    const std::uint64_t holder = word(g.read32(c.r[v0].w[0]));
    const std::uint64_t index = g.read16(c.r[gp].w[0] - gp_::idioma_textos);
    const std::uint32_t list = g.read32(self + 560u);
    g.cycles(5);
    li(c, a0, sp0 + 96u);
    co_await g.invoke(fn::file_request_construct_00154D40, 0x003522A4u);
    c.r[v0].sd[0] = i32(0x004C0000u);
    const std::uint32_t vt = sp0 + 112u;
    li(c, v0, c.r[v0].w[0] - 22960u);  // dato tv_peticion_archivo
    g.write32(sp0 + 116u, 0u);
    g.write32(sp0 + 120u, 0u);
    g.write32(vt, c.r[v0].w[0]);
    g.write32(sp0 + 124u, 0u);
    g.write16(sp0 + 128u, 0u);
    g.write16(sp0 + 130u, 0u);
    li(c, a1, g.read32(list));
    g.cycles(12);
    li(c, a0, sp0 + 96u);
    co_await g.invoke(fn::request_bind_header_00153FE0, 0x003522D4u);
    li(c, a1, g.read32(sp0 + 116u));
    c.r[v0].d[0] = index & 65535ull;
    li(c, a2, c.r[v0].w[0] << 2);
    li(c, v1, g.read32(sp0 + 120u));
    c.r[v0].sd[0] = i32(0x004C0000u);
    li(c, a0, sp0 + 96u);
    li(c, v0, c.r[v0].w[0] - 22960u);  // dato tv_peticion_archivo
    li(c, a1, c.r[a1].w[0] + c.r[a2].w[0]);
    li(c, a1, g.read32(c.r[a1].w[0]));
    g.write32(vt, c.r[v0].w[0]);
    g.cycles(12);
    const std::uint64_t text = word(c.r[v1].w[0] + c.r[a1].w[0]);
    co_await g.invoke(fn::clear_fields_then_154ca0_00154110, 0x00352304u);
    li(c, a0, sp0 + 96u);
    g.cycles(3);
    c.r[a1].d[0] = 0ull;
    co_await g.invoke(fn::file_request_destruct_00154CD0, 0x00352310u);
    c.r[a0].d[0] = holder;
    g.cycles(3);
    li(c, a1, 1u);
    co_await g.invoke(fn::get_entry_pointer_by_remapped_index_0025CB70, 0x0035231Cu);
    li(c, a0, g.read32(self + 556u));
    c.r[t0].d[0] = c.r[v0].d[0];
    li(c, t2, g.read32(self + 544u));
    c.r[t1].d[0] = text;
    li(c, a1, sp0 + 144u);
    li(c, a2, sp0 + 168u);
    g.cycles(8);
    li(c, a3, 1u);
    co_await g.invoke(fn::dialogue_text_window_create_and_layout_00331E70, 0x0035233Cu);
    g.cycles(2);
    li(c, a0, g.read32(self + 548u));
    co_await g.invoke(fn::operator_delete_array_00100380, 0x00352344u);
    g.cycles(2);
    g.write32(self + 548u, 0u);
    co_await g.loop(0x00352178u);
    g.cycles(2);
    c.r[v0].d[0] = 0ull;
    g.cycles(8);
    co_return c.r[v0].d[0];
}

// FUN_0038B620: maquina de estados de carga en a0 (+0 estado u16, +60 lector con tabla de funciones en +76,
// +80 buffer, +84 parametro, +88 objeto). Estado 0 abre el archivo 6535, reserva el buffer con operator_new_array_00100480 y
// empieza a leer. Estado 1 espera la lectura, crea el objeto de 124 bytes (operator_new_00100590 y construct_003AE8C0), lo
// prepara con relocate_entry_table_offsets_to_pointers_0025D510, get_child_60_word_144_00379B40 y sprite_init_with_texture_block_003AE6D0 y pasa a 10. Estado 10 llama a call_137920_then_1373a0_003AE690 y avanza a
// 11. Estado 11 espera menu_children_query_method_140_by_index_0025D6E0 para 0 y 1, arranca menu_children_call_method_136_with_zero_0025D940 (y el 1 si el modo de +86 no es 12) y pasa
// a 1000. Estado 1000 espera first_target_word_48_is_four_003AE660 y llama a call_136980_if_set_then_136cf0_00136940.
Task load_states_38b620(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t base = u32(self);
    std::uint64_t obj = c.r[s1].d[0];
    std::uint32_t target = 0u;
    li(c, v1, 1000u);
    c.r[a0].d[0] = g.read16(c.r[a0].w[0]);
    g.cycles(9);
    if (c.r[a0].d[0] == c.r[v1].d[0]) {
        g.cycles(2);
        li(c, a0, g.read32(base + 88u));
        co_await g.invoke(fn::first_target_word_48_is_four_003AE660, 0x0038B7C4u);
        g.cycles(2);
        if (c.r[v0].d[0] == 0ull) {
            g.cycles(5);
            co_return c.r[v0].d[0];
        }
        g.cycles(2);
        c.r[a0].d[0] = self;
        co_await g.invoke(fn::call_136980_if_set_then_136cf0_00136940, 0x0038B7D4u);
        g.cycles(6);
        co_return c.r[v0].d[0];
    }
    li(c, v1, 11u);
    g.cycles(3);
    if (c.r[a0].d[0] != c.r[v1].d[0]) {
        li(c, v1, 10u);
        g.cycles(3);
        if (c.r[a0].d[0] == c.r[v1].d[0]) {
            g.cycles(2);
            li(c, a0, g.read32(base + 88u));
            co_await g.invoke(fn::call_137920_then_1373a0_003AE690, 0x0038B75Cu);
            c.r[v0].d[0] = g.read16(base);
            li(c, v0, c.r[v0].w[0] + 1u);
            g.write16(base, u16(c.r[v0].w[0]));
            g.cycles(3);
        } else {
            li(c, v1, 1u);
            g.cycles(3);
            if (c.r[a0].d[0] != c.r[v1].d[0]) {
                g.cycles(2);
                if (c.r[a0].d[0] != 0ull) {
                    g.cycles(8);
                    co_return c.r[v0].d[0];
                }
                target = g.read32(base + cargador_por_estados::tabla_virtual_cargador);
                li(c, a0, base + cargador_por_estados::cargador_archivo);
                target = g.read32(target + 12u);
                g.cycles(5);
                li(c, a1, 6535u);
                co_await g.invoke(target, 0x0038B68Cu);
                target = g.read32(base + cargador_por_estados::tabla_virtual_cargador);
                target = g.read32(target + 32u);
                g.cycles(4);
                li(c, a0, base + cargador_por_estados::cargador_archivo);
                co_await g.invoke(target, 0x0038B69Cu);
                g.cycles(2);
                c.r[a0].d[0] = c.r[v0].d[0];
                co_await g.invoke(fn::operator_new_array_00100480, 0x0038B6A4u);
                g.write32(base + cargador_por_estados::memoria_archivo, c.r[v0].w[0]);
                li(c, a0, base + cargador_por_estados::cargador_archivo);
                target = g.read32(base + cargador_por_estados::tabla_virtual_cargador);
                c.r[a2].d[0] = 0ull;
                li(c, a1, g.read32(base + cargador_por_estados::memoria_archivo));
                target = g.read32(target + 20u);
                g.cycles(8);
                c.r[a3].d[0] = 0ull;
                co_await g.invoke(target, 0x0038B6C4u);
                c.r[v1].d[0] = g.read16(base);
                li(c, v1, c.r[v1].w[0] + 1u);
                g.cycles(4);
                g.write16(base, u16(c.r[v1].w[0]));
                g.cycles(6);
                co_return c.r[v0].d[0];
            }
            target = g.read32(base + cargador_por_estados::tabla_virtual_cargador);
            target = g.read32(target + 24u);
            g.cycles(4);
            li(c, a0, base + cargador_por_estados::cargador_archivo);
            co_await g.invoke(target, 0x0038B6E4u);
            g.cycles(2);
            if (c.r[v0].d[0] != 0ull) {
                g.cycles(5);
                co_return c.r[v0].d[0];
            }
            target = g.read32(base + cargador_por_estados::tabla_virtual_cargador);
            target = g.read32(target + 28u);
            g.cycles(4);
            li(c, a0, base + cargador_por_estados::cargador_archivo);
            co_await g.invoke(target, 0x0038B6FCu);
            g.cycles(2);
            li(c, a0, 124u);
            co_await g.invoke(fn::operator_new_00100590, 0x0038B704u);
            g.cycles(2);
            obj = c.r[v0].d[0];
            if (obj != 0ull) {
                c.r[a0].d[0] = obj;
                g.cycles(3);
                li(c, a1, 1u);
                co_await g.invoke(fn::construct_003AE8C0, 0x0038B718u);
            }
            g.write32(base + 88u, u32(obj));
            obj = word(g.read32(base + cargador_por_estados::memoria_archivo));
            g.cycles(4);
            c.r[a0].d[0] = obj;
            co_await g.invoke(fn::relocate_entry_table_offsets_to_pointers_0025D510, 0x0038B728u);
            li(c, v0, g.read32(c.r[gp].w[0] - gp_::puntero_estado_mapa_historia));
            g.cycles(3);
            li(c, a0, g.read32(c.r[v0].w[0] + escena_historia::tarea_unidades));
            co_await g.invoke(fn::get_child_60_word_144_00379B40, 0x0038B734u);
            li(c, a0, g.read32(base + 88u));
            c.r[a1].d[0] = obj;
            li(c, a2, g.read32(base + cargador_por_estados::par_entradas_capitulo));
            g.cycles(5);
            c.r[a3].d[0] = c.r[v0].d[0];
            co_await g.invoke(fn::sprite_init_with_texture_block_003AE6D0, 0x0038B748u);
            li(c, v1, 10u);
            g.cycles(3);
            g.write16(base, u16(c.r[v1].w[0]));
            g.cycles(6);
            co_return c.r[v0].d[0];
        }
    }
    li(c, a0, g.read32(base + 88u));
    g.cycles(3);
    c.r[a1].d[0] = 0ull;
    co_await g.invoke(fn::menu_children_query_method_140_by_index_0025D6E0, 0x0038B774u);
    g.cycles(2);
    if (c.r[v0].d[0] == 0ull) {
        g.cycles(5);
        co_return c.r[v0].d[0];
    }
    li(c, a0, g.read32(base + 88u));
    g.cycles(3);
    li(c, a1, 1u);
    co_await g.invoke(fn::menu_children_query_method_140_by_index_0025D6E0, 0x0038B788u);
    g.cycles(2);
    if (c.r[v0].d[0] == 0ull) {
        g.cycles(5);
        co_return c.r[v0].d[0];
    }
    li(c, a0, g.read32(base + 88u));
    g.cycles(3);
    c.r[a1].d[0] = 0ull;
    co_await g.invoke(fn::menu_children_call_method_136_with_zero_0025D940, 0x0038B79Cu);
    li(c, a0, g.read32(c.r[gp].w[0] - gp_::puntero_estado_mapa_historia));
    li(c, v1, 12u);
    c.r[a0].d[0] = g.read16(c.r[a0].w[0] + escena_historia::indice_capitulo);
    g.cycles(5);
    if (c.r[a0].d[0] != c.r[v1].d[0]) {
        li(c, a0, g.read32(base + 88u));
        g.cycles(3);
        li(c, a1, 1u);
        co_await g.invoke(fn::menu_children_call_method_136_with_zero_0025D940, 0x0038B7E8u);
        g.cycles(2);
        li(c, v1, 1000u);
        co_await g.loop(0x0038B7B4u);
    } else {
        li(c, v1, 1000u);
        g.cycles(1);
    }
    g.cycles(2);
    g.write16(base, u16(c.r[v1].w[0]));
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_003ACD00: crea en a0 +64 un arreglo de 26 objetos de 64 bytes (construct_new_array_001022A0 sobre 1680 bytes) y los prepara
// con texture_setup_from_tim_header_0014CD50 usando los modelos de la tabla u16 de 0x004800B0 (get_nested_offset_table_entry_00379C70 y get_child_60_word_144_00379B40). Luego crea en +68
// tres objetos de 384 bytes y, tras llenar una vez la tabla de flotantes de 0x004800F0 (bandera en gp-28464), los
// inicia con su funcion virtual +20, sprite_set_position_0014C5C0, la virtual +112 y la +28 del sub objeto +12.
Task setup_pieces_3acd00(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t target = 0u;
    const std::uint32_t base = c.r[a0].w[0];
    std::uint64_t ptr = c.r[s1].d[0];
    std::uint64_t cursor = c.r[s2].d[0];
    std::uint64_t item = c.r[s3].d[0];
    std::uint64_t count = c.r[s4].d[0];
    g.cycles(10);
    li(c, a0, 1680u);
    co_await g.invoke(fn::operator_new_array_00100480, 0x003ACD28u);
    g.cycles(2);
    ptr = c.r[v0].d[0];
    if (c.r[v0].d[0] != 0ull) {
        c.r[a1].sd[0] = i32(0x00150000u);
        c.r[a2].sd[0] = i32(0x00150000u);
        c.r[a0].d[0] = ptr;
        li(c, a1, c.r[a1].w[0] - 10816u);
        li(c, a2, c.r[a2].w[0] - 10912u);
        li(c, a3, 64u);
        g.cycles(8);
        li(c, t0, 26u);
        co_await g.invoke(fn::construct_new_array_001022A0, 0x003ACD50u);
        ptr = c.r[v0].d[0];
        g.cycles(1);
    }
    g.write32(base + seleccion_ranuras_historia::arreglo_texturas, u32(ptr));
    cursor = u64(i32(0x00480000u));
    count = 0ull;
    cursor = word(u32(cursor) + 176u);
    ptr = 0ull;
    g.cycles(5);
    for (;;) {
        li(c, v0, g.read32(c.r[gp].w[0] - gp_::puntero_estado_mapa_historia));
        li(c, a0, g.read32(c.r[v0].w[0] + escena_historia::tarea_unidades));
        g.cycles(4);
        c.r[a1].d[0] = g.read16(u32(cursor));
        co_await g.invoke(fn::get_nested_offset_table_entry_00379C70, 0x003ACD78u);
        item = c.r[v0].d[0];
        li(c, v0, g.read32(c.r[gp].w[0] - gp_::puntero_estado_mapa_historia));
        g.cycles(4);
        li(c, a0, g.read32(c.r[v0].w[0] + escena_historia::tarea_unidades));
        co_await g.invoke(fn::get_child_60_word_144_00379B40, 0x003ACD88u);
        c.r[a2].d[0] = c.r[v0].d[0];
        c.r[a1].d[0] = item;
        li(c, v0, g.read32(base + seleccion_ranuras_historia::arreglo_texturas));
        c.r[a3].d[0] = item;
        c.r[t0].d[0] = 0ull;
        g.cycles(7);
        li(c, a0, c.r[v0].w[0] + u32(ptr));
        co_await g.invoke(fn::texture_setup_from_tim_header_0014CD50, 0x003ACDA4u);
        count = word(u32(count) + 1u);
        cursor = word(u32(cursor) + 2u);
        c.r[v0].d[0] = i64(count) < 26ll ? 1ull : 0ull;
        g.cycles(5);
        const bool again = c.r[v0].d[0] != 0ull;
        ptr = word(u32(ptr) + 64u);
        if (!again) break;
        co_await g.loop(0x003ACD68u);
    }
    g.cycles(2);
    li(c, a0, 1168u);
    co_await g.invoke(fn::operator_new_array_00100480, 0x003ACDC0u);
    g.cycles(2);
    ptr = c.r[v0].d[0];
    if (c.r[v0].d[0] != 0ull) {
        c.r[a1].sd[0] = i32(0x00150000u);
        c.r[a2].sd[0] = i32(0x00150000u);
        c.r[a0].d[0] = ptr;
        li(c, a1, c.r[a1].w[0] - 15808u);
        li(c, a2, c.r[a2].w[0] - 16208u);
        li(c, a3, 384u);
        g.cycles(8);
        li(c, t0, 3u);
        co_await g.invoke(fn::construct_new_array_001022A0, 0x003ACE90u);
        g.cycles(2);
        ptr = c.r[v0].d[0];
        co_await g.loop(0x003ACDC8u);
    }
    g.write32(base + seleccion_ranuras_historia::arreglo_sprites, u32(ptr));
    count = 0ull;
    ptr = u64(i32(0x00480000u));
    cursor = 0ull;
    ptr = word(u32(ptr) + 240u);
    g.cycles(5);
    for (;;) {
        c.r[v0].sd[0] = i8(g.read8(c.r[gp].w[0] - 28464u));
        g.cycles(3);
        if (c.r[v0].d[0] == 0ull) {
            const std::uint32_t tab = 0x00480000u;
            c.r[a2].sd[0] = i32(f32(400.0f));
            c.r[a1].sd[0] = i32(f32(1.0f));
            c.r[a0].sd[0] = i32(f32(56.0f));
            g.write32(tab + 240u, f32(32.0f));
            g.write32(tab + 244u, f32(320.0f));
            g.write32(tab + 248u, c.r[a2].w[0] | 32768u);
            g.write32(tab + 252u, c.r[a1].w[0]);
            g.write32(tab + 256u, c.r[a0].w[0]);
            g.write32(tab + 260u, f32(280.0f));
            g.write32(tab + 264u, c.r[a2].w[0]);
            g.write32(tab + 268u, c.r[a1].w[0]);
            g.write32(tab + 272u, c.r[a0].w[0]);
            c.r[a0].sd[0] = i32(f32(296.0f));
            g.write32(tab + 276u, c.r[a0].w[0]);
            c.r[v1].sd[0] = i32(f32(1000.0f));
            g.write32(tab + 280u, c.r[v1].w[0]);
            c.r[v0].sd[0] = i32(0x00480000u);
            g.write32(tab + 284u, c.r[a1].w[0]);
            li(c, v0, 1u);
            g.cycles(36);
            g.write8(c.r[gp].w[0] - 28464u, u8(c.r[v0].w[0]));
            co_await g.loop(0x003ACDE8u);
        }
        li(c, v0, g.read32(base + seleccion_ranuras_historia::arreglo_sprites));
        item = word(c.r[v0].w[0] + u32(cursor));
        target = g.read32(u32(item) + 8u);
        target = g.read32(target + 20u);
        g.cycles(6);
        c.r[a0].d[0] = item;
        co_await g.invoke(target, 0x003ACE00u);
        li(c, v0, g.read32(base + seleccion_ranuras_historia::arreglo_texturas));
        c.r[a0].d[0] = item;
        c.r[a1].d[0] = ptr;
        g.cycles(5);
        g.write32(u32(item) + 160u, c.r[v0].w[0]);
        co_await g.invoke(fn::sprite_set_position_0014C5C0, 0x003ACE14u);
        li(c, v0, g.read32(c.r[gp].w[0] - gp_::puntero_estado_mapa_historia));
        li(c, v0, g.read32(c.r[v0].w[0] + escena_historia::tarea_unidades));
        li(c, a1, g.read32(c.r[v0].w[0] + tarea_cuatro_unidades::vista_camara_a));
        g.cycles(5);
        if (c.r[a1].d[0] != 0ull) {
            li(c, a1, c.r[a1].w[0] + camara_2::gestor_tareas_dibujo);
            g.cycles(2);
        }
        target = g.read32(u32(item) + 8u);
        target = g.read32(target + 112u);
        g.cycles(4);
        c.r[a0].d[0] = item;
        co_await g.invoke(target, 0x003ACE40u);
        li(c, a0, g.read32(u32(item) + 12u));
        target = g.read32(c.r[a0].w[0] + 16u);
        target = g.read32(target + 28u);
        g.cycles(5);
        li(c, a1, 1u);
        co_await g.invoke(target, 0x003ACE54u);
        count = word(u32(count) + 1u);
        cursor = word(u32(cursor) + 384u);
        c.r[v1].d[0] = i64(count) < 3ll ? 1ull : 0ull;
        g.cycles(5);
        const bool again = c.r[v1].d[0] != 0ull;
        ptr = word(u32(ptr) + 16u);
        if (!again) break;
        co_await g.loop(0x003ACDDCu);
    }
    g.cycles(10);
    co_return c.r[v0].d[0];
}

// FUN_0034E5D0: escena tras la batalla del modo historia a0. Con paso 0 muestra los textos del capitulo
// (save_data_unlock_by_event_00393AB0 con la tabla de 0x0047A150) y, si el capitulo tiene escena, crea el reproductor de 1824 bytes
// (operator_new_00100590, scene_player_construct_001BED40), lo arranca (scene_player_reset_001BE3B0, scene_player_load_script_001BE290), avanza el paso y marca el bit 2 del
// byte +241 de la entrada del capitulo. Sin escena pasa al estado 9. Con paso 1 espera que el reproductor termine,
// lo destruye por su tabla de funciones y pasa al estado 9 (o 10 en el capitulo 20).
// MOD-HOOK: escena despues de la pelea: guion en la palabra +12 de *(0x479FF0+cap*16); si es 0 no hay escena y pasa al estado 9.
// MOD-HOOK: despues de la escena va al estado 9, o al 10 en el capitulo 20. Tambien marca desbloqueos (tabla 0x47A150).
Task story_after_battle_scene_0034E5D0(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t target = 0u;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t base = u32(self);
    std::uint64_t player = c.r[s1].d[0];
    std::uint64_t scene = c.r[s2].d[0];
    li(c, a1, 1u);
    c.r[v1].d[0] = g.read16(c.r[a0].w[0] + modo_historia::paso);
    g.cycles(9);
    if (c.r[v1].d[0] == c.r[a1].d[0]) {
        li(c, a0, g.read32(base + modo_historia::reproductor));
        c.r[v1].d[0] = g.read8(c.r[a0].w[0] + reproductor_escena::activo);
        g.cycles(4);
        if (c.r[v1].d[0] != 0ull) {
            g.cycles(6);
            co_return c.r[v0].d[0];
        }
        g.cycles(2);
        if (c.r[a0].d[0] == 0ull) {
            g.write32(base + modo_historia::reproductor, 0u);
            g.cycles(1);
        } else {
            target = g.read32(c.r[a0].w[0] + 56u);
            target = g.read32(target + 44u);
            g.cycles(4);
            co_await g.invoke(target, 0x0034E680u);
            g.cycles(2);
            g.write32(base + modo_historia::reproductor, 0u);
        }
        li(c, v1, capitulo_historia::capitulo_final);
        li(c, a0, g.read32(base + modo_historia::capitulo));
        g.cycles(4);
        if (c.r[a0].d[0] != c.r[v1].d[0]) {
            co_await g.loop(0x0034E698u);
            li(c, v1, 9u);
            g.write16(base, u16(c.r[v1].w[0]));
            g.write16(base + modo_historia::paso, paso_historia::paso_inicial);
            g.cycles(10);
            co_return c.r[v0].d[0];
        }
        g.cycles(2);
        li(c, v1, 10u);
        co_await g.loop(0x0034E68Cu);
        g.write16(base, u16(c.r[v1].w[0]));
        g.cycles(3);
        g.write16(base + modo_historia::paso, paso_historia::paso_inicial);
        g.cycles(7);
        co_return c.r[v0].d[0];
    }
    g.cycles(2);
    if (c.r[v1].d[0] != 0ull) {
        g.cycles(9);
        co_return c.r[v0].d[0];
    }
    li(c, a1, g.read32(base + modo_historia::capitulo));
    c.r[v1].sd[0] = i32(0x00480000u);
    li(c, v1, c.r[v1].w[0] - 24588u);
    li(c, a0, c.r[a1].w[0] << 4);
    li(c, v1, c.r[v1].w[0] + c.r[a0].w[0]);
    li(c, v1, g.read32(c.r[v1].w[0]));
    g.cycles(8);
    if (c.r[v1].d[0] != 0ull) {
        c.r[v0].sd[0] = i32(0x00480000u);
        li(c, v1, c.r[a1].w[0] << 1);
        li(c, v0, c.r[v0].w[0] - 24240u);
        c.r[a0].sd[0] = i32(0x00520000u);
        li(c, v0, c.r[v0].w[0] + c.r[v1].w[0]);
        li(c, a0, c.r[a0].w[0] + 31632u);  // dato datos_desbloqueos_guardado
        c.r[v0].d[0] = g.read16(c.r[v0].w[0]);
        g.write32(c.r[sp].w[0] + 76u, c.r[v0].w[0]);
        c.r[a2].sd[0] = i16(g.read16(base + 14608u));
        g.cycles(11);
        li(c, a1, c.r[sp].w[0] + 76u);
        co_await g.invoke(fn::save_data_unlock_by_event_00393AB0, 0x0034E6D8u);
        c.r[a2].sd[0] = i16(g.read16(base + 14608u));
        c.r[a0].sd[0] = i32(0x00520000u);
        li(c, a0, c.r[a0].w[0] + 31632u);  // dato datos_desbloqueos_guardado
        g.cycles(5);
        li(c, a1, c.r[gp].w[0] - 29832u);
        co_await g.invoke(fn::save_data_unlock_by_event_00393AB0, 0x0034E6ECu);
        g.cycles(2);
        li(c, a0, g.read32(base + modo_historia::capitulo));
        co_await g.loop(0x0034E628u);
    } else {
        li(c, a0, g.read32(base + modo_historia::capitulo));
        g.cycles(1);
    }
    c.r[v1].sd[0] = i32(0x00480000u);
    li(c, v1, c.r[v1].w[0] - 24592u);  // dato tabla_capitulos_historia
    li(c, a0, c.r[a0].w[0] << 4);
    li(c, v1, c.r[v1].w[0] + c.r[a0].w[0]);
    li(c, v1, g.read32(c.r[v1].w[0]));
    scene = word(g.read32(c.r[v1].w[0] + 12u));
    g.cycles(8);
    if (scene == 0ull) {
        li(c, v1, 9u);
        g.write16(base, u16(c.r[v1].w[0]));
        g.cycles(4);
        g.write16(base + modo_historia::paso, paso_historia::paso_inicial);
        g.cycles(7);
        co_return c.r[v0].d[0];
    }
    g.cycles(2);
    li(c, a0, 1824u);
    co_await g.invoke(fn::operator_new_00100590, 0x0034E6FCu);
    g.cycles(2);
    player = c.r[v0].d[0];
    if (c.r[v0].d[0] != 0ull) {
        c.r[a0].d[0] = player;
        g.cycles(3);
        c.r[a1].d[0] = self;
        co_await g.invoke(fn::scene_player_construct_001BED40, 0x0034E710u);
    }
    g.write32(base + modo_historia::reproductor, u32(player));
    g.cycles(3);
    li(c, a0, g.read32(base + modo_historia::reproductor));
    co_await g.invoke(fn::scene_player_reset_001BE3B0, 0x0034E71Cu);
    li(c, a0, g.read32(c.r[gp].w[0] - 29932u));
    li(c, v1, g.read32(base + modo_historia::reproductor));
    g.cycles(4);
    g.write32(c.r[v1].w[0] + 1028u, c.r[a0].w[0]);
    if (scene != 0ull) {
        li(c, a0, g.read32(base + modo_historia::reproductor));
        c.r[a1].d[0] = scene;
        g.cycles(4);
        c.r[a2].d[0] = 0ull;
        co_await g.invoke(fn::scene_player_load_script_001BE290, 0x0034E778u);
        c.r[v1].d[0] = g.read16(base + modo_historia::paso);
        li(c, v1, c.r[v1].w[0] + 1u);
        g.cycles(4);
        g.write16(base + modo_historia::paso, u16(c.r[v1].w[0]));
        co_await g.loop(0x0034E72Cu);
    }
    li(c, a1, g.read32(base + modo_historia::capitulo));
    c.r[a0].sd[0] = i32(0x00480000u);
    c.r[a2].sd[0] = i32(0x00520000u);
    li(c, a0, c.r[a0].w[0] - 24110u);
    li(c, v1, 0u - 1u);
    li(c, a1, c.r[a1].w[0] << 2);
    li(c, a0, c.r[a0].w[0] + c.r[a1].w[0]);
    c.r[a0].sd[0] = i16(g.read16(c.r[a0].w[0]));
    g.cycles(10);
    const bool none = c.r[a0].d[0] == c.r[v1].d[0];
    li(c, a2, c.r[a2].w[0] + 31740u);  // dato registro_coleccion_desbloqueada
    if (none) {
        g.cycles(6);
        co_return c.r[v0].d[0];
    }
    li(c, a0, c.r[a2].w[0] + c.r[a0].w[0]);
    c.r[v1].d[0] = g.read8(c.r[a0].w[0] + 241u);
    c.r[v1].d[0] = c.r[v1].d[0] | 2ull;
    g.cycles(5);
    g.write8(c.r[a0].w[0] + 241u, u8(c.r[v1].w[0]));
    co_await g.loop(0x0034E6A4u);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_0034C5B0: creditos del modo historia a0 por pasos. Paso 0 crea el objeto de creditos de 576 bytes
// (operator_new_00100590, unit_construct_00397060, setup_stream_00396DD0) y lo registra con task_add_child_00137320. Paso 1 espera el estado 4 de los
// creditos y salta al paso 10. Paso 10 guarda (byte_increment_clamped_at_255_00395240), marca el bit 0 del byte 0x00527EC3, crea el resultado
// de 156 bytes (construct_00367940), le copia los datos de la partida desde +14592 y lo registra. Paso 11 espera el
// estado 4 del resultado, lo destruye por su tabla de funciones y pasa al estado 11 con la marca de termino.
Task story_credits_0034C5B0(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t target = 0u;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t base = u32(self);
    std::uint64_t obj = c.r[s1].d[0];
    li(c, v1, 11u);
    c.r[a0].d[0] = g.read16(base + modo_historia::paso);
    g.cycles(9);
    if (c.r[a0].d[0] == c.r[v1].d[0]) {
        li(c, a0, g.read32(base + modo_historia::resultado));
        li(c, v1, 4u);
        li(c, a1, g.read32(c.r[a0].w[0] + 48u));
        g.cycles(5);
        if (c.r[a1].d[0] != c.r[v1].d[0]) {
            g.cycles(5);
            co_return c.r[v0].d[0];
        }
        g.cycles(2);
        if (c.r[a0].d[0] != 0ull) {
            target = g.read32(c.r[a0].w[0] + 56u);
            target = g.read32(target + 44u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(target, 0x0034C7A8u);
        }
        g.write32(base + modo_historia::resultado, 0u);
        li(c, v1, 11u);
        g.write16(base, u16(c.r[v1].w[0]));
        li(c, v1, 1u);
        g.write16(base + modo_historia::paso, paso_historia::paso_inicial);
        g.write8(base + modo_historia::termino, u8(c.r[v1].w[0]));
        g.cycles(12);
        co_return c.r[v0].d[0];
    }
    li(c, a1, 10u);
    g.cycles(3);
    if (c.r[a0].d[0] == c.r[a1].d[0]) {
        c.r[a0].sd[0] = i32(0x00520000u);
        g.cycles(3);
        li(c, a0, c.r[a0].w[0] + 31732u);  // dato contador_byte_progreso_guardado
        co_await g.invoke(fn::byte_increment_clamped_at_255_00395240, 0x0034C664u);
        c.r[v1].sd[0] = i32(0x00520000u);
        c.r[v0].sd[0] = i32(0x00520000u);
        c.r[v1].d[0] = g.read8(c.r[v1].w[0] + 32451u);  // dato banderas_progreso_guardadas
        c.r[v1].d[0] = c.r[v1].d[0] | 1ull;
        g.write8(c.r[v0].w[0] + 32451u, u8(c.r[v1].w[0]));  // dato banderas_progreso_guardadas
        c.r[v0].d[0] = g.read8(base + modo_historia::bandera);
        g.cycles(8);
        if (c.r[v0].d[0] == 0ull) {
            c.r[a0].sd[0] = i32(0x00520000u);
            li(c, a1, c.r[gp].w[0] - 29828u);
            li(c, a0, c.r[a0].w[0] + 31632u);  // dato datos_desbloqueos_guardado
            g.cycles(5);
            li(c, a2, 1u);
            co_await g.invoke(fn::save_data_unlock_by_event_00393AB0, 0x0034C698u);
        }
        c.r[a0].sd[0] = i32(0x00520000u);
        g.cycles(3);
        li(c, a0, c.r[a0].w[0] + 31616u);  // dato partida_guardada
        co_await g.invoke(fn::save_data_is_valid_003938B0, 0x0034C6A4u);
        g.cycles(2);
        li(c, a0, 156u);
        co_await g.invoke(fn::operator_new_00100590, 0x0034C6ACu);
        g.cycles(2);
        obj = c.r[v0].d[0];
        if (obj != 0ull) {
            g.cycles(2);
            c.r[a0].d[0] = obj;
            co_await g.invoke(fn::construct_00367940, 0x0034C7D0u);
            g.cycles(2);
            g.write32(base + modo_historia::resultado, u32(obj));
            co_await g.loop(0x0034C6B8u);
        } else {
            g.write32(base + modo_historia::resultado, u32(obj));
            g.cycles(1);
        }
        li(c, a0, 1u);
        li(c, v1, g.read32(base + modo_historia::resultado));
        c.r[v0].sd[0] = i32(0x00520000u);
        g.write8(c.r[v1].w[0] + 62u, u8(c.r[a0].w[0]));
        c.r[v0].d[0] = g.read8(c.r[v0].w[0] + 31732u);  // dato contador_byte_progreso_guardado
        g.cycles(7);
        if (c.r[v0].d[0] == c.r[a0].d[0]) {
            li(c, v0, g.read32(base + modo_historia::resultado));
            g.write8(c.r[v0].w[0] + 61u, u8(c.r[a0].w[0]));
            g.cycles(2);
        }
        li(c, v1, g.read32(base + modo_historia::resultado));
        const std::uint32_t r = c.r[v1].w[0];
        for (std::uint32_t k = 0u; k < 8u; ++k) {
            c.r[v0].d[0] = g.read16(base + 14592u + 2u * k);
            g.write16(r + 112u + 2u * k, u16(c.r[v0].w[0]));
        }
        c.r[v0].sd[0] = i16(g.read16(base + 14608u));
        g.write16(r + 128u, u16(c.r[v0].w[0]));
        li(c, v0, g.read32(base + 14612u));
        g.write32(r + 132u, c.r[v0].w[0]);
        li(c, v0, g.read32(base + 14616u));
        g.write32(r + 136u, c.r[v0].w[0]);
        c.f[0] = g.read32(base + 14620u);
        g.write32(r + 140u, c.f[0]);
        c.f[0] = g.read32(base + 14624u);
        g.write32(r + 144u, c.f[0]);
        for (std::uint32_t k = 0u; k < 3u; ++k) {
            c.r[v0].d[0] = g.read8(base + 14628u + k);
            g.write8(r + 148u + k, u8(c.r[v0].w[0]));
        }
        li(c, a1, g.read32(base + modo_historia::resultado));
        g.cycles(36);
        c.r[a0].d[0] = self;
        co_await g.invoke(fn::task_add_child_00137320, 0x0034C76Cu);
        c.r[v1].d[0] = g.read16(base + modo_historia::paso);
        li(c, v1, c.r[v1].w[0] + 1u);
        g.cycles(4);
        g.write16(base + modo_historia::paso, u16(c.r[v1].w[0]));
        g.cycles(6);
        co_return c.r[v0].d[0];
    }
    li(c, v1, 1u);
    g.cycles(3);
    if (c.r[a0].d[0] == c.r[v1].d[0]) {
        li(c, a0, g.read32(base + modo_historia::creditos));
        li(c, v1, 4u);
        li(c, a0, g.read32(c.r[a0].w[0] + escena_fundido_voz_camara::estado_tarea));
        g.cycles(5);
        if (c.r[a0].d[0] != c.r[v1].d[0]) {
            g.cycles(5);
            co_return c.r[v0].d[0];
        }
        g.cycles(2);
        g.write16(base + modo_historia::paso, u16(c.r[a1].w[0]));
        g.cycles(6);
        co_return c.r[v0].d[0];
    }
    g.cycles(2);
    if (c.r[a0].d[0] != 0ull) {
        g.cycles(8);
        co_return c.r[v0].d[0];
    }
    g.cycles(2);
    li(c, a0, 576u);
    co_await g.invoke(fn::operator_new_00100590, 0x0034C604u);
    g.cycles(2);
    obj = c.r[v0].d[0];
    if (obj != 0ull) {
        g.cycles(2);
        c.r[a0].d[0] = obj;
        co_await g.invoke(fn::unit_construct_00397060, 0x0034C614u);
    }
    g.write32(base + modo_historia::creditos, u32(obj));
    g.cycles(3);
    li(c, a0, g.read32(base + modo_historia::creditos));
    co_await g.invoke(fn::setup_stream_00396DD0, 0x0034C620u);
    li(c, a1, g.read32(base + modo_historia::creditos));
    g.cycles(3);
    c.r[a0].d[0] = self;
    co_await g.invoke(fn::task_add_child_00137320, 0x0034C62Cu);
    c.r[v1].d[0] = g.read16(base + modo_historia::paso);
    li(c, v1, c.r[v1].w[0] + 1u);
    g.cycles(4);
    g.write16(base + modo_historia::paso, u16(c.r[v1].w[0]));
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_00351250: arma la lista de textos del mapa del modo historia a0. Elige una lista de ids terminada en -1
// segun el estado (0, 11 con paso menor o mayor que 10, o 2 segun el id del capitulo: 2937, 2907, 2871, 2799).
// Por cada id busca el texto en +textos_mapa (file_request_entry_002219F0 dos veces, file_request_entry_00221930, set_word_at_0_return_self_00221920,
// u16_table_entry_offset_address_00221900) y lo guarda en +176+4*i; el byte +192+i queda en 1, salvo el texto fijo 17 que se usa para
// las entradas no primeras en estado 2 sin bandera en 0x00527BF4. Devuelve el numero de entradas.
Task build_texts_351250(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = c.r[a0].w[0];
    std::uint32_t list = 0u;
    std::uint64_t id = c.r[s6].d[0];
    std::uint64_t text = c.r[s3].d[0];
    std::uint64_t key = c.r[s4].d[0];
    bool direct = false;
    c.r[v1].d[0] = g.read16(base);
    g.cycles(13);
    if (c.r[v1].d[0] == 0ull) {
        list = 0x00480000u - 24130u;
        g.cycles(2);
    } else {
        li(c, v0, 11u);
        g.cycles(3);
        if (c.r[v1].d[0] == c.r[v0].d[0]) {
            c.r[v0].d[0] = g.read16(base + modo_historia::paso);
            g.cycles(4);
            list = c.r[v0].sd[0] < 10ll ? 0x00480000u - 24124u : 0x00480000u - 24160u;
            g.cycles(3);
        } else {
            li(c, v0, 2u);
            g.cycles(3);
            if (c.r[v1].d[0] != c.r[v0].d[0]) {
                g.cycles(2);
                direct = true;
            } else {
                li(c, a0, g.read32(base + modo_historia::capitulo));
                c.r[v1].sd[0] = i32(0x00480000u);
                li(c, v1, c.r[v1].w[0] - 24592u);  // dato tabla_capitulos_historia
                li(c, a0, c.r[a0].w[0] << 4);
                li(c, v1, c.r[v1].w[0] + c.r[a0].w[0]);
                li(c, v1, g.read32(c.r[v1].w[0]));
                li(c, v1, g.read32(c.r[v1].w[0] + 8u));
                g.cycles(10);
                static constexpr std::uint32_t kIds[4] = {2937u, 2907u, 2871u, 2799u};
                static constexpr std::uint32_t kLists[4] = {24136u, 24142u, 24148u, 24154u};
                for (int k = 0; k < 4; ++k) {
                    li(c, v0, kIds[k]);
                    if (c.r[v1].d[0] == c.r[v0].d[0]) {
                        list = 0x00480000u - kLists[k];
                        g.cycles(3);
                        break;
                    }
                    g.cycles(k < 3 ? 3 : 2);
                }
            }
        }
    }
    id = u64(i16(g.read16(list)));
    if (!direct) {
        g.cycles(1);
    }
    li(c, v0, 0u - 1u);
    g.cycles(3);
    std::uint32_t i = 0u;
    if (id != c.r[v0].d[0]) {
        g.cycles(1);
        for (;;) {
            g.cycles(2);
            bool fixed = false;
            if (i != 0u) {
                c.r[v0].sd[0] = i32(0x00520000u);
                c.r[v0].d[0] = g.read8(c.r[v0].w[0] + 31732u);  // dato contador_byte_progreso_guardado
                g.cycles(4);
                if (c.r[v0].d[0] == 0ull) {
                    c.r[v1].d[0] = g.read16(base);
                    li(c, v0, 2u);
                    g.cycles(4);
                    fixed = c.r[v1].d[0] == c.r[v0].d[0];
                }
            }
            key = g.read16(c.r[gp].w[0] - gp_::idioma_textos);
            text = word(g.read32(base + modo_historia::textos_mapa));
            c.r[a1].d[0] = key;
            g.cycles(5);
            c.r[a0].d[0] = text;
            co_await g.invoke(fn::file_request_entry_002219F0, fixed ? 0x003513A8u : 0x00351428u);
            c.r[a0].d[0] = text;
            g.cycles(3);
            c.r[a1].d[0] = key;
            co_await g.invoke(fn::file_request_entry_002219F0, fixed ? 0x003513B4u : 0x00351434u);
            c.r[a0].d[0] = text;
            g.cycles(3);
            c.r[a1].d[0] = key;
            co_await g.invoke(fn::file_request_entry_00221930, fixed ? 0x003513C0u : 0x00351440u);
            c.r[a1].d[0] = c.r[v0].d[0];
            g.cycles(3);
            const std::uint32_t buf = c.r[sp].w[0] + (fixed ? 140u : 136u);
            li(c, a0, buf);
            co_await g.invoke(fn::set_word_at_0_return_self_00221920, fixed ? 0x003513CCu : 0x0035144Cu);
            li(c, a0, buf);
            g.cycles(3);
            if (fixed) {
                li(c, a1, 17u);
            } else {
                c.r[a1].d[0] = id & 65535ull;
            }
            co_await g.invoke(fn::u16_table_entry_offset_address_00221900, fixed ? 0x003513D8u : 0x00351458u);
            g.write32(base + 4u * i + 176u, c.r[v0].w[0]);
            if (fixed) {
                li(c, v0, base + i);
                g.write8(c.r[v0].w[0] + 192u, 0u);
                g.cycles(4);
            } else {
                li(c, v1, 1u);
                li(c, v0, base + i);
                g.cycles(5);
                g.write8(c.r[v0].w[0] + 192u, u8(c.r[v1].w[0]));
                co_await g.loop(0x003513E8u);
            }
            list += 2u;
            id = u64(i16(g.read16(list)));
            li(c, v0, 0u - 1u);
            g.cycles(6);
            ++i;
            if (id == c.r[v0].d[0]) {
                break;
            }
            co_await g.loop(0x0035136Cu);
        }
    }
    li(c, v0, i << 2);
    li(c, v1, c.r[v0].w[0] + base);
    c.r[v0].d[0] = i;
    g.cycles(5);
    g.write32(c.r[v1].w[0] + 176u, 0u);
    g.cycles(10);
    co_return c.r[v0].d[0];
}

// FUN_00350530: salida del mapa en pasos (paso_mapa 0, 1 y 2). En 0 toma el objeto de get_game_001363C0, arranca el
// fundido (screen_fade_start_00188F20) y avisa a la ventana de texto; en 1 espera el fundido (screen_fade_update_00188AC0, screen_fade_is_done_00188A10),
// detiene el objeto de +148 (task_finish_state_after_2_frames_0013EE30) y la camara; en 2 espera que todos terminen y devuelve 1 al acabar.
Task story_map_fade_out_00350530(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t target = 0u;
    const std::uint32_t self = c.r[a0].w[0];
    std::uint64_t result = 0ull;
    li(c, v0, 2u);
    c.r[v1].d[0] = g.read16(self + modo_historia::paso_mapa);
    g.cycles(10);
    if (c.r[v1].d[0] != c.r[v0].d[0]) {
        li(c, v0, paso_salida_mapa::espera_fundido);
        g.cycles(3);
        if (c.r[v1].d[0] != c.r[v0].d[0]) {
            g.cycles(2);
            if (c.r[v1].d[0] != paso_salida_mapa::inicia_salida) {
                g.cycles(2 + 2 + 5);
                c.r[v0].d[0] = result;
                co_return c.r[v0].d[0];
            }
            g.cycles(2);
            co_await g.invoke(fn::get_game_001363C0, 0x0035057Cu);
            li(c, a1, g.read32(c.r[v0].w[0] + juego::camara_principal));
            g.cycles(3);
            if (c.r[a1].d[0] != 0ull) {
                li(c, a1, c.r[a1].w[0] + camara::gestor_tareas);
                g.cycles(1);
            }
            c.r[v0].sd[0] = i32(0x00460000u);
            c.f[12] = g.read32(c.r[v0].w[0] + 21712u);  // dato paso_fundido_pantalla
            g.cycles(4);
            li(c, a0, g.read32(self + modo_historia::fundido));
            co_await g.invoke(fn::screen_fade_start_00188F20, 0x0035059Cu);
            li(c, a0, g.read32(self + modo_historia::ventana_texto));
            target = g.read32(c.r[a0].w[0] + ventana_texto::tabla_virtual);
            target = g.read32(target + 376u);
            g.cycles(5);
            co_await g.invoke(target, 0x003505B0u);
            li(c, v0, g.read16(self + modo_historia::paso_mapa) + 1u);
            g.write16(self + modo_historia::paso_mapa, u16(c.r[v0].w[0]));
            g.cycles(3);
        }
        c.r[v0].sd[0] = i32(0x00510000u);
        c.f[12] = g.read32(c.r[v0].w[0] + 5904u);  // dato paso_tiempo_combate
        g.cycles(4);
        li(c, a0, g.read32(self + modo_historia::fundido));
        co_await g.invoke(fn::screen_fade_update_00188AC0, 0x003505CCu);
        g.cycles(2);
        li(c, a0, g.read32(self + modo_historia::fundido));
        co_await g.invoke(fn::screen_fade_is_done_00188A10, 0x003505D4u);
        g.cycles(2);
        if (c.r[v0].d[0] == 0ull) {
            g.cycles(1 + 2 + 5);
            c.r[v0].d[0] = result;
            co_return c.r[v0].d[0];
        }
        li(c, a0, g.read32(self + modo_historia::fundido));
        target = g.read32(c.r[a0].w[0] + 388u);
        target = g.read32(target + 12u);
        g.cycles(5);
        co_await g.invoke(target, 0x003505F0u);
        const std::uint32_t holder = g.read32(self + 148u);
        li(c, v0, g.read32(holder));
        g.cycles(4);
        if (c.r[v0].d[0] == 0ull) {
            g.cycles(2);
            c.r[v0].d[0] = 0ull;
            co_await g.loop(0x00350610u);
        } else {
            g.cycles(2);
            li(c, a0, g.read32(c.r[v0].w[0] + 12u));
            co_await g.invoke(fn::task_finish_state_after_2_frames_0013EE30, 0x00350608u);
            c.r[v0].d[0] = (c.r[v0].d[0] ^ 1ull) == 0ull ? 1ull : 0ull;
            g.cycles(2);
        }
        g.cycles(2);
        if (c.r[v0].d[0] != 0ull) {
            li(c, a0, g.read32(holder));
            target = g.read32(c.r[a0].w[0] + 8u);
            target = g.read32(target + 44u);
            g.cycles(5);
            co_await g.invoke(target, 0x00350734u);
            g.cycles(2);
            li(c, a0, g.read32(self + modo_historia::camara_mapa));
            co_await g.loop(0x0035061Cu);
        } else {
            li(c, a0, g.read32(self + modo_historia::camara_mapa));
            g.cycles(1);
        }
        g.cycles(2);
        if (c.r[a0].d[0] != 0ull) {
            target = g.read32(c.r[a0].w[0] + 8u);
            target = g.read32(target + 44u);
            g.cycles(4);
            co_await g.invoke(target, 0x00350634u);
        }
        li(c, v0, g.read16(self + modo_historia::paso_mapa) + 1u);
        g.write16(self + modo_historia::paso_mapa, u16(c.r[v0].w[0]));
        g.cycles(3);
    }
    li(c, a0, g.read32(self + modo_historia::ventana_texto));
    target = g.read32(c.r[a0].w[0] + ventana_texto::tabla_virtual);
    target = g.read32(target + 364u);
    g.cycles(5);
    co_await g.invoke(target, 0x00350654u);
    g.cycles(2);
    if (c.r[v0].d[0] != 0ull) {
        li(c, v0, g.read32(self + modo_historia::fundido));
        li(c, a0, g.read32(c.r[v0].w[0] + 76u));
        target = g.read32(c.r[a0].w[0] + 16u);
        target = g.read32(target + 24u);
        g.cycles(6);
        co_await g.invoke(target, 0x00350674u);
        g.cycles(2);
        if (c.r[v0].d[0] != 0ull) {
            li(c, v0, g.read32(self + 148u));
            g.cycles(3);
            if (c.r[v0].d[0] != 0ull) {
                li(c, v0, g.read32(c.r[v0].w[0]));
                g.cycles(3);
                if (c.r[v0].d[0] != 0ull) {
                    li(c, a0, g.read32(c.r[v0].w[0] + 12u));
                    target = g.read32(c.r[a0].w[0] + 16u);
                    target = g.read32(target + 24u);
                    g.cycles(5);
                    co_await g.invoke(target, 0x003506A8u);
                    g.cycles(2);
                    c.r[v0].d[0] &= 255ull;
                } else {
                    c.r[v0].d[0] = 1ull;
                    g.cycles(2);
                }
                g.cycles(2);
                if (c.r[v0].d[0] == 0ull) {
                    g.cycles(1 + 2 + 5);
                    c.r[v0].d[0] = result;
                    co_return c.r[v0].d[0];
                }
            }
            li(c, v0, g.read32(self + modo_historia::camara_mapa));
            g.cycles(3);
            if (c.r[v0].d[0] != 0ull) {
                li(c, a0, g.read32(c.r[v0].w[0] + sprite_compuesto::puntero_base_virtual));
                target = g.read32(c.r[a0].w[0] + 16u);
                target = g.read32(target + 24u);
                g.cycles(5);
                co_await g.invoke(target, 0x003506E0u);
                g.cycles(2);
                if (c.r[v0].d[0] == 0ull) {
                    g.cycles(1 + 2 + 5);
                    c.r[v0].d[0] = result;
                    co_return c.r[v0].d[0];
                }
            }
            li(c, a0, g.read32(self + modo_historia::ventana_texto));
            target = g.read32(c.r[a0].w[0] + ventana_texto::tabla_virtual);
            target = g.read32(target + 364u);
            g.cycles(5);
            co_await g.invoke(target, 0x003506FCu);
            g.cycles(2);
            if (c.r[v0].d[0] != 0ull) {
                g.write16(self + modo_historia::paso_mapa, paso_salida_mapa::inicia_salida);
                result = 1ull;
                g.cycles(2);
            }
        }
    }
    g.cycles(1 + 2 + 5);
    c.r[v0].d[0] = result;
    co_return c.r[v0].d[0];
}

// FUN_003514A0: libera todo el mapa del modo historia a0. Por cada puntero llama a su metodo de liberar (con
// a1=1) o lo devuelve con operator_delete_array_00100380 o operator_delete_00100400 y lo deja en cero; el objeto de +144 vuelve a su tabla
// 0x004BD310, se apaga (metodo +24 de +72, destruct_0014AC40 con -1) y se libera. Al final llama a story_mode_reset_00351870.
Task story_map_free_003514A0(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t target = 0u;
    const std::uint64_t self64 = c.r[a0].d[0];
    const std::uint32_t self = c.r[a0].w[0];
    struct Slot {
        std::uint32_t fn;
        std::uint32_t off;
        std::uint32_t vt;
        std::uint32_t method;
        int pre;
        std::uint32_t back;
    };
    static constexpr Slot kFirst[8] = {
        {0u, modo_historia::archivos_mapa, 16u, 8u, 8, 0x003514D0u},
        {0x00100380u, 92u, 0u, 0u, 3, 0x003514DCu},
        {0x00100380u, 96u, 0u, 0u, 3, 0x003514E8u},
        {0u, modo_historia::menu_mapa, 56u, 44u, 4, 0x00351508u},
        {0u, modo_historia::camara_mapa, 8u, 8u, 4, 0x00351528u},
        {0u, modo_historia::ventana_texto, ventana_texto::tabla_virtual, 156u, 4, 0x00351548u},
        {0x00100400u, modo_historia::textos_mapa, 0u, 0u, 3, 0x00351554u},
        {0u, modo_historia::decorado_mapa, 20u, 8u, 4, 0x00351574u},
    };
    static constexpr Slot kSecond[13] = {
        {0u, 148u, 16u, 8u, 4, 0x003515D8u},
        {0u, modo_historia::textura_mapa, 12u, 8u, 4, 0x003515F8u},
        {0u, modo_historia::menu_mapa, 56u, 44u, 4, 0x00351618u},
        {0u, 120u, 16u, 8u, 4, 0x00351638u},
        {0x00100380u, 124u, 0u, 0u, 3, 0x00351644u},
        {0x00100400u, 128u, 0u, 0u, 3, 0x00351650u},
        {0u, 132u, 56u, 44u, 4, 0x00351670u},
        {0u, 14576u, 56u, 44u, 4, 0x00351690u},
        {0u, 212u, 56u, 44u, 4, 0x003516B0u},
        {0u, modo_historia::tutorial, 56u, 44u, 4, 0x003516D0u},
        {0u, 14584u, 56u, 44u, 4, 0x003516F0u},
        {0u, modo_historia::reproductor, 56u, 44u, 4, 0x00351710u},
        {0u, modo_historia::resultado, 56u, 44u, 4, 0x00351730u},
    };
    for (int part = 0; part < 2; ++part) {
        const Slot *slots = part == 0 ? kFirst : kSecond;
        const int n = part == 0 ? 8 : 13;
        for (int k = 0; k < n; ++k) {
            const Slot &s = slots[k];
            if (s.fn != 0u) {
                g.cycles(s.pre);
                li(c, a0, g.read32(self + s.off));
                co_await g.invoke(s.fn, s.back);
            } else {
                li(c, a0, g.read32(self + s.off));
                g.cycles(s.pre);
                if (c.r[a0].d[0] != 0ull) {
                    target = g.read32(c.r[a0].w[0] + s.vt);
                    target = g.read32(target + s.method);
                    g.cycles(4);
                    li(c, a1, 1u);
                    co_await g.invoke(target, s.back);
                }
            }
            g.write32(self + s.off, 0u);
        }
        if (part == 0) {
            const std::uint64_t holder = word(g.read32(self + modo_historia::fundido));
            const std::uint32_t h = u32(holder);
            g.cycles(4);
            if (holder != 0ull) {
                c.r[v0].sd[0] = i32(0x004C0000u);
                li(c, v0, c.r[v0].w[0] - 11504u);  // dato tv_caja_ventana
                g.write32(h + 388u, c.r[v0].w[0]);
                target = g.read32(h + 72u);
                target = g.read32(target + 24u);
                g.cycles(7);
                li(c, a0, h + 64u);
                co_await g.invoke(target, 0x003515A0u);
                li(c, a0, h + 64u);
                li(c, a1, 0u - 1u);
                g.cycles(4);
                g.write8(h + 384u, 0u);
                co_await g.invoke(fn::destruct_0014AC40, 0x003515B0u);
                g.cycles(2);
                c.r[a0].d[0] = holder;
                co_await g.invoke(fn::operator_delete_00100400, 0x003515B8u);
            }
            g.write32(self + modo_historia::fundido, 0u);
        }
    }
    li(c, a0, g.read32(self + modo_historia::creditos));
    g.cycles(4);
    if (c.r[a0].d[0] != 0ull) {
        target = g.read32(c.r[a0].w[0] + escena_fundido_voz_camara::tabla_virtual);
        target = g.read32(target + 44u);
        g.cycles(4);
        li(c, a1, 1u);
        co_await g.invoke(target, 0x00351750u);
    }
    c.r[a0].d[0] = self64;
    g.cycles(3);
    g.write32(self + modo_historia::creditos, 0u);
    co_await g.invoke(fn::story_mode_reset_00351870, 0x0035175Cu);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_003B56C0: maquina de pasos del halfword de a0. Paso 0: pide el valor de entry_method_24_then_3ada60_003ADB20 sobre +84, arma en
// la pila dos entradas con file_request_entry_002219F0/file_request_entry_00221930/set_word_at_0_return_self_00221920/u16_table_entry_offset_address_00221900 (16 y 17) y las pasa a
// create_timer_003B64D0, prende +72 y +76 y avanza. Paso 1: espera que el objeto de +72 termine y pasa a 6. Paso 2:
// cuando el metodo +120 de +72 da distinto de cero lo libera y deja +92 en 3.
Task story_map_steps_3b56c0(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t target = 0u;
    const std::uint64_t self64 = c.r[a0].d[0];
    const std::uint32_t self = c.r[a0].w[0];
    c.r[a0].d[0] = g.read16(self);
    g.cycles(8);
    if (c.r[a0].d[0] == 1ull) {
        g.cycles(3);
        li(c, a0, g.read32(self + 72u));
        c.r[v1].d[0] = g.read8(c.r[a0].w[0] + 176u);
        g.cycles(4);
        if (c.r[v1].d[0] != 0ull) {
            c.r[v1].sd[0] = i16(g.read16(c.r[a0].w[0] + 180u));
            g.cycles(3);
            if (c.r[v1].d[0] == 0ull) {
                li(c, v1, 6u);
                g.write32(self + 92u, c.r[v1].w[0]);
                g.write16(self, 0u);
                g.cycles(5);
                g.write32(self + 104u, 0u);
            } else {
                c.r[v1].d[0] = g.read16(self);
                li(c, v1, c.r[v1].w[0] + 1u);
                g.cycles(4);
                g.write16(self, u16(c.r[v1].w[0]));
            }
            co_await g.loop(0x003B5744u);
            g.cycles(2);
        } else {
            g.cycles(1);
        }
        g.cycles(4);
        co_return c.r[v0].d[0];
    }
    if (c.r[a0].d[0] != 0ull) {
        g.cycles(3);
        li(c, v1, 2u);
        g.cycles(3);
        if (c.r[a0].d[0] != c.r[v1].d[0]) {
            g.cycles(1 + 4);
            co_return c.r[v0].d[0];
        }
        li(c, a0, g.read32(self + 72u));
        target = g.read32(c.r[a0].w[0] + 56u);
        target = g.read32(target + 120u);
        g.cycles(5);
        co_await g.invoke(target, 0x003B570Cu);
        g.cycles(2);
        if (c.r[v0].d[0] == 0ull) {
            g.cycles(1 + 4);
            co_return c.r[v0].d[0];
        }
        li(c, a0, g.read32(self + 72u));
        g.cycles(3);
        if (c.r[a0].d[0] != 0ull) {
            target = g.read32(c.r[a0].w[0] + 56u);
            target = g.read32(target + 44u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(target, 0x003B5730u);
        }
        g.write32(self + 72u, 0u);
        li(c, v1, 3u);
        g.write32(self + 92u, c.r[v1].w[0]);
        g.write16(self, 0u);
        g.write32(self + 104u, 0u);
        g.cycles(5 + 2 + 4);
        co_return c.r[v0].d[0];
    }
    const std::uint32_t sp0 = c.r[sp].w[0];
    li(c, a0, g.read32(self + menu_historia_por_pasos::conjunto_recursos));
    g.cycles(3);
    c.r[a1].d[0] = 0ull;
    co_await g.invoke(fn::entry_method_24_then_3ada60_003ADB20, 0x003B5758u);
    g.write32(sp0 + 76u, c.r[v0].w[0]);
    li(c, v1, sp0 + 56u);
    g.cycles(4);
    li(c, v0, 12u);
    if (c.r[v1].d[0] != 0ull) {
        bool again;
        do {
            g.write8(c.r[v1].w[0], 0u);
            li(c, v0, c.r[v0].w[0] - 1u);
            li(c, v1, c.r[v1].w[0] + 1u);
            g.cycles(7);
            again = c.r[v0].d[0] != 0ull;
            if (again) {
                co_await g.loop(0x003B5768u);
            }
        } while (again);
    }
    // dos entradas: back de las dos file_request_entry_002219F0, de file_request_entry_00221930, de set_word_at_0_return_self_00221920, de u16_table_entry_offset_address_00221900
    struct Entry {
        std::uint32_t back1;
        std::uint32_t back2;
        std::uint32_t back3;
        std::uint32_t back4;
        std::uint32_t back5;
        std::uint32_t slot;
        std::uint32_t kind;
        std::uint32_t dest;
        int pre;
    };
    static constexpr Entry kEntries[2] = {
        {0x003B5794u, 0x003B57A0u, 0x003B57ACu, 0x003B57B8u, 0x003B57C4u, 72u, 16u, 56u, 4},
        {0x003B57D8u, 0x003B57E4u, 0x003B57F0u, 0x003B57FCu, 0x003B5808u, 68u, 17u, 60u, 5},
    };
    for (int k = 0; k < 2; ++k) {
        const Entry &e = kEntries[k];
        const std::uint64_t idx = g.read16(c.r[gp].w[0] - gp_::idioma_textos);
        li(c, a0, sp0 + 76u);
        if (k == 1) {
            g.write32(sp0 + kEntries[0].dest, c.r[v0].w[0]);
        }
        g.cycles(e.pre);
        c.r[a1].d[0] = idx;
        co_await g.invoke(fn::file_request_entry_002219F0, e.back1);
        li(c, a0, sp0 + 76u);
        g.cycles(3);
        c.r[a1].d[0] = idx;
        co_await g.invoke(fn::file_request_entry_002219F0, e.back2);
        c.r[a1].d[0] = idx;
        g.cycles(3);
        li(c, a0, sp0 + 76u);
        co_await g.invoke(fn::file_request_entry_00221930, e.back3);
        c.r[a1].d[0] = c.r[v0].d[0];
        g.cycles(3);
        li(c, a0, sp0 + e.slot);
        co_await g.invoke(fn::set_word_at_0_return_self_00221920, e.back4);
        li(c, a0, sp0 + e.slot);
        g.cycles(3);
        li(c, a1, e.kind);
        co_await g.invoke(fn::u16_table_entry_offset_address_00221900, e.back5);
    }
    g.write32(sp0 + 60u, c.r[v0].w[0]);
    c.r[a0].d[0] = self64;
    li(c, a1, sp0 + 56u);
    li(c, a2, 2u);
    g.cycles(6);
    c.r[a3].d[0] = 0ull;
    co_await g.invoke(fn::create_timer_003B64D0, 0x003B5820u);
    li(c, v0, g.read32(self + 72u));
    li(c, a1, 1u);
    g.cycles(4);
    li(c, a0, c.r[v0].w[0] + 164u);
    co_await g.invoke(fn::menu_list_set_cursor_index_00138900, 0x003B5830u);
    li(c, a0, g.read32(self + menu_historia_por_pasos::ventana_dialogo));
    li(c, a1, 18u);
    g.cycles(4);
    li(c, a2, 1u);
    co_await g.invoke(fn::text_window_show_line_00142380, 0x003B5840u);
    c.r[v0].d[0] = g.read8(self + 109u);
    g.cycles(3);
    if (c.r[v0].d[0] == 0ull) {
        li(c, a0, g.read32(self + menu_historia_por_pasos::ventana_dialogo));
        c.r[v0].d[0] = (g.read8(c.r[a0].w[0] + ventana_de_dialogo::banderas_principales) & 1u) != 0u ? 1ull : 0ull;
        g.cycles(6);
        if (c.r[v0].d[0] != 0ull) {
            g.cycles(2);
            co_await g.invoke(fn::set_short_at_604_to_6000_00140900, 0x003B586Cu);
            g.cycles(2);
        } else {
            g.cycles(2);
            co_await g.invoke(fn::set_halfword_604_to_5500_001408F0, 0x003B587Cu);
            g.cycles(1);
        }
    } else {
        g.cycles(2);
        co_await g.invoke(fn::get_game_001363C0, 0x003B5894u);
        li(c, a1, g.read32(c.r[v0].w[0] + juego::camara_principal));
        g.cycles(3);
        if (c.r[a1].d[0] != 0ull) {
            li(c, a1, c.r[a1].w[0] + camara::gestor_tareas);
            g.cycles(1);
        }
        li(c, a0, g.read32(self + menu_historia_por_pasos::ventana_dialogo));
        target = g.read32(c.r[a0].w[0] + ventana_de_dialogo::tabla_virtual);
        target = g.read32(target + 372u);
        g.cycles(5);
        co_await g.invoke(target, 0x003B58B8u);
        g.cycles(2);
        co_await g.loop(0x003B587Cu);
        g.cycles(1);
    }
    c.r[v1].d[0] = g.read16(self);
    li(c, v1, c.r[v1].w[0] + 1u);
    g.cycles(3);
    g.write16(self, u16(c.r[v1].w[0]));
    co_await g.loop(0x003B5744u);
    g.cycles(2 + 4);
    co_return c.r[v0].d[0];
}

// FUN_0036FDD0: paso de la leccion 12 del tutorial a0. Paso 0: bloquea el control, prepara a los dos luchadores
// (fighter_enter_guard_010F_0029B740, fighter_enter_idle_0100_0029DE50 con 4.0), la camara (fight_camera_start_mode_10_00284E50), combat_reset_fighters_for_round_00280420 y el hud (update_flags_of_three_children_00292140), elige
// el rango de textos 13..15 o 46..48 segun +116 y muestra el primero (tutorial_show_text_00375BB0). Paso 1: cuando la ventana
// termina, corta la voz de +100 (update_fade_001CF3B0) y avanza de texto hasta el ultimo, que la cierra. Paso 2:
// espera la ventana, pasa a la leccion 13 y pone el estado de los luchadores con fighter_status_initialize_gauges_002B49A0.
Task tutorial_step_12_close_0036FDD0(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t target = 0u;
    const std::uint64_t self64 = c.r[a0].d[0];
    const std::uint32_t self = c.r[a0].w[0];
    li(c, v1, paso_leccion::espera_cierre_ventana);
    c.r[a0].d[0] = g.read16(self + tutorial::paso_leccion);
    g.cycles(10);
    if (c.r[a0].d[0] == c.r[v1].d[0]) {
        li(c, a0, g.read32(self + tutorial::ventana_texto));
        target = g.read32(c.r[a0].w[0] + ventana_texto::tabla_virtual);
        target = g.read32(target + 364u);
        g.cycles(5);
        co_await g.invoke(target, 0x0036FFB0u);
        g.cycles(2);
        if (c.r[v0].d[0] == 0ull) {
            g.cycles(1 + 5);
            co_return c.r[v0].d[0];
        }
        li(c, v0, 13u);
        c.r[a1].d[0] = 0ull;
        g.write16(self + tutorial::leccion, u16(c.r[v0].w[0]));
        g.write16(self + tutorial::paso_leccion, paso_leccion::muestra_textos_iniciales);
        static constexpr std::uint32_t kTeams[2] = {combate::equipos, 408u};
        static constexpr std::uint32_t kBacks[2][2] = {{0x0036FFD8u, 0x0036FFE0u}, {0x0036FFF4u, 0x0036FFFCu}};
        for (int k = 0; k < 2; ++k) {
            if (k == 1) {
                c.r[a1].d[0] = 0ull;
            }
            li(c, v0, g.read32(self + tutorial::partida));
            li(c, v0, g.read32(c.r[v0].w[0] + partida::combate));
            g.cycles(k == 0 ? 8 : 5);
            li(c, a0, c.r[v0].w[0] + kTeams[k]);
            co_await g.invoke(fn::team_get_fighter_0028A510, kBacks[k][0]);
            g.cycles(2);
            li(c, a0, c.r[v0].w[0] + luchador::estado);
            co_await g.invoke(fn::fighter_status_initialize_gauges_002B49A0, kBacks[k][1]);
        }
        g.cycles(2 + 5);
        co_return c.r[v0].d[0];
    }
    li(c, v1, 1u);
    g.cycles(3);
    if (c.r[a0].d[0] == c.r[v1].d[0]) {
        li(c, v1, g.read32(self + tutorial::ventana_texto));
        c.r[v1].d[0] = g.read8(c.r[v1].w[0] + ventana_texto::banderas) & 1u;
        const bool done = c.r[v1].d[0] != 0ull;
        g.cycles(6);
        if (done) {
            li(c, a0, g.read32(self + tutorial::indice_voz));
            li(c, v1, 0u - 1u);
            g.cycles(4);
            if (c.r[a0].d[0] != c.r[v1].d[0]) {
                const std::uint32_t sp0 = c.r[sp].w[0];
                g.write32(sp0 + 76u, 0u);
                g.cycles(3);
                const std::uint32_t voice = g.read32(self + tutorial::indice_voz);
                co_await g.invoke(fn::get_game_001363C0, 0x0036FF44u);
                g.cycles(2);
                co_await g.invoke(fn::get_game_001363C0, 0x0036FF4Cu);
                g.cycles(2);
                li(c, v1, g.read32(c.r[v0].w[0] + juego::reproductor_flujos));
                if (i32(voice) >= 0) {
                    li(c, v0, g.read32(c.r[v1].w[0] + 4u));
                    g.cycles(1);
                    li(c, a1, sp0 + 76u);
                    li(c, v1, voice * 40u);
                    g.cycles(6);
                    li(c, a0, c.r[v0].w[0] + c.r[v1].w[0]);
                    co_await g.invoke(fn::update_fade_001CF3B0, 0x00370020u);
                    g.cycles(2);
                    li(c, v1, 0u - 1u);
                    co_await g.loop(0x0036FF58u);
                } else {
                    li(c, v1, 0u - 1u);
                    g.cycles(1);
                }
                g.write32(self + tutorial::indice_voz, c.r[v1].w[0]);
                g.cycles(1);
            }
        }
        g.cycles(2);
        if (!done) {
            g.cycles(1 + 5);
            co_return c.r[v0].d[0];
        }
        li(c, v0, g.read16(self + tutorial::texto_actual) + 1u);
        g.write16(self + tutorial::texto_actual, u16(c.r[v0].w[0]));
        c.r[v1].d[0] = c.r[v0].d[0] & 65535ull;
        c.r[v0].d[0] = g.read16(self + tutorial::texto_final);
        g.cycles(8);
        if (c.r[v0].sd[0] < c.r[v1].sd[0]) {
            li(c, a0, g.read32(self + tutorial::ventana_texto));
            target = g.read32(c.r[a0].w[0] + ventana_texto::tabla_virtual);
            target = g.read32(target + 376u);
            g.cycles(1 + 2 + 2);
            co_await g.invoke(target, 0x0037003Cu);
            c.r[v1].d[0] = g.read16(self + tutorial::paso_leccion);
            li(c, v1, c.r[v1].w[0] + 1u);
            g.cycles(1 + 1 + 2);
            g.write16(self + tutorial::paso_leccion, u16(c.r[v1].w[0]));
            co_await g.loop(0x0036FFFCu);
            g.cycles(2);
        } else {
            c.r[a1].d[0] = g.read16(self + tutorial::texto_actual);
            c.r[a0].d[0] = self64;
            g.cycles(4);
            li(c, a2, 2u);
            co_await g.invoke(fn::tutorial_show_text_00375BB0, 0x0036FF94u);
            g.cycles(2 + 2);
        }
        g.cycles(5);
        co_return c.r[v0].d[0];
    }
    g.cycles(2);
    if (c.r[a0].d[0] != 0ull) {
        g.cycles(2 + 2 + 5);
        co_return c.r[v0].d[0];
    }
    li(c, v0, g.read32(self + tutorial::partida));
    c.r[a1].d[0] = 0ull;
    li(c, v0, g.read32(c.r[v0].w[0] + partida::combate));
    g.write8(c.r[v0].w[0] + combate::control_bloqueado, u8(c.r[v1].w[0]));
    li(c, v0, g.read32(self + tutorial::partida));
    li(c, v0, g.read32(c.r[v0].w[0] + partida::combate));
    g.cycles(8);
    li(c, a0, c.r[v0].w[0] + combate::equipos);
    co_await g.invoke(fn::team_get_fighter_0028A510, 0x0036FE34u);
    c.r[a0].d[0] = c.r[v0].d[0];
    c.r[a1].d[0] = 0ull;
    g.cycles(4);
    li(c, a2, 1u);
    co_await g.invoke(fn::fighter_enter_guard_010F_0029B740, 0x0036FE44u);
    li(c, v0, g.read32(self + tutorial::partida));
    c.r[a1].d[0] = 0ull;
    li(c, v0, g.read32(c.r[v0].w[0] + partida::combate));
    g.cycles(5);
    li(c, a0, c.r[v0].w[0] + combate::equipo_segundo);
    co_await g.invoke(fn::team_get_fighter_0028A510, 0x0036FE58u);
    c.r[a0].d[0] = c.r[v0].d[0];
    li(c, v0, f32(4.0f));
    c.f[12] = c.r[v0].w[0];
    g.cycles(5);
    c.r[a1].d[0] = 0ull;
    co_await g.invoke(fn::fighter_enter_idle_0100_0029DE50, 0x0036FE6Cu);
    li(c, v0, g.read32(self + tutorial::partida));
    c.r[a1].d[0] = 0ull;
    li(c, v0, g.read32(c.r[v0].w[0] + partida::combate));
    g.cycles(5);
    li(c, a0, c.r[v0].w[0] + combate::equipos);
    co_await g.invoke(fn::team_get_fighter_0028A510, 0x0036FE80u);
    c.r[a1].d[0] = c.r[v0].d[0];
    li(c, v0, g.read32(self + tutorial::partida));
    li(c, v0, g.read32(c.r[v0].w[0] + partida::combate));
    g.cycles(5);
    li(c, a0, c.r[v0].w[0] + combate::camara_pelea);
    co_await g.invoke(fn::fight_camera_start_mode_10_00284E50, 0x0036FE94u);
    li(c, v0, g.read32(self + tutorial::partida));
    g.cycles(3);
    li(c, a0, g.read32(c.r[v0].w[0] + partida::combate));
    co_await g.invoke(fn::combat_reset_fighters_for_round_00280420, 0x0036FEA0u);
    li(c, v0, g.read32(self + tutorial::partida));
    li(c, v0, g.read32(c.r[v0].w[0] + partida::combate));
    g.cycles(4);
    li(c, a0, g.read32(c.r[v0].w[0] + combate::hud));
    co_await g.invoke(fn::update_flags_of_three_children_00292140, 0x0036FEB0u);
    c.r[v0].d[0] = g.read16(self + tutorial::contador_leccion) == 7u ? 1ull : 0ull;
    g.write8(self + tutorial::contador_llego_a_siete, u8(c.r[v0].w[0]));
    c.r[v0].d[0] = g.read8(self + tutorial::contador_llego_a_siete);
    g.cycles(7);
    if (c.r[v0].d[0] != 0ull) {
        li(c, v1, 13u);
        li(c, v0, 15u);
        g.cycles(5);
    } else {
        li(c, v1, 46u);
        li(c, v0, 48u);
        g.cycles(4);
    }
    g.write16(self + tutorial::texto_actual, u16(c.r[v1].w[0]));
    g.write16(self + tutorial::texto_final, u16(c.r[v0].w[0]));
    c.r[a1].d[0] = g.read16(self + tutorial::texto_actual);
    c.r[a0].d[0] = self64;
    g.cycles(4);
    li(c, a2, 1u);
    co_await g.invoke(fn::tutorial_show_text_00375BB0, 0x0036FF00u);
    c.r[v1].d[0] = g.read16(self + tutorial::paso_leccion);
    li(c, v1, c.r[v1].w[0] + 1u);
    g.cycles(4);
    g.write16(self + tutorial::paso_leccion, u16(c.r[v1].w[0]));
    g.cycles(2 + 5);
    co_return c.r[v0].d[0];
}

// FUN_00375BB0: muestra el texto a1 en la ventana del tutorial a0. Si el texto tiene voz (tabla de abajo) la
// carga con file_id_variant_00154200 y stream_player_play_file_001CEAA0, guarda el id en +100 y la arranca (stream_player_set_volume_001CE8B0 con 1.0, stream_fade_001CF5B0).
// Con a2 en cero abre la ventana con el metodo +180; si no, la prepara con text_window_show_line_00142380 y con a2 distinto de 1
// llama a set_short_at_604_to_6000_00140900. Luego, salvo en ese ultimo caso, le pasa el estilo con el metodo +372.
Task tutorial_show_text_375bb0(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t target = 0u;
    const std::uint32_t self = c.r[a0].w[0];
    const std::uint64_t text = c.r[a1].d[0];
    const std::uint64_t mode = c.r[a2].d[0];
    // texto -> voz, en el orden en que se comparan
    struct Voice {
        std::uint32_t text;
        std::uint32_t voice;
    };
    static constexpr Voice kVoices[16] = {
        {46u, 2256u}, {15u, 2255u}, {48u, 2255u}, {14u, 2254u}, {47u, 2254u}, {13u, 2253u},
        {12u, 2249u}, {11u, 2248u}, {10u, 2247u}, {9u, 2246u}, {8u, 2245u}, {5u, 2244u},
        {4u, 2243u}, {3u, 2242u}, {2u, 2241u}, {1u, 2240u},
    };
    li(c, v0, 46u);
    g.cycles(13);
    std::uint64_t voice = 0ull;
    bool found = false;
    for (int k = 0; k < 16; ++k) {
        if (k > 0) {
            li(c, v0, kVoices[k].text);
            g.cycles(3);
        }
        if (text == c.r[v0].d[0]) {
            g.cycles(k == 0 ? 1 : 2);
            voice = kVoices[k].voice;
            found = true;
            break;
        }
    }
    if (!found) {
        g.cycles(2 + 2);
        if (text == 0ull) {
            voice = 2239u;
        }
    }
    // L_00375D1C
    g.cycles(2);
    std::uint64_t flag = 0ull;
    bool started = false;
    if (voice != 0ull) {
        g.cycles(2);
        const std::uint64_t bank = g.read16(c.r[gp].w[0] - gp_::idioma_voces);
        co_await g.invoke(fn::get_game_001363C0, 0x00375D88u);
        g.cycles(2);
        co_await g.invoke(fn::get_game_001363C0, 0x00375D90u);
        c.r[a0].d[0] = voice;
        const std::uint64_t streams = word(g.read32(c.r[v0].w[0] + juego::reproductor_flujos));
        c.r[a2].d[0] = bank;
        g.cycles(6);
        li(c, a1, 0x00480000u - 23296u);
        co_await g.invoke(fn::file_id_variant_00154200, 0x00375DA8u);
        c.r[a0].d[0] = streams;
        g.cycles(3);
        c.r[a1].d[0] = c.r[v0].d[0];
        co_await g.invoke(fn::stream_player_play_file_001CEAA0, 0x00375DB4u);
        g.write32(self + tutorial::indice_voz, c.r[v0].w[0]);
        g.cycles(3);
        const std::uint64_t id = word(g.read32(self + tutorial::indice_voz));
        co_await g.invoke(fn::get_game_001363C0, 0x00375DC0u);
        g.cycles(2);
        co_await g.invoke(fn::get_game_001363C0, 0x00375DC8u);
        g.cycles(2);
        const std::uint64_t player = word(g.read32(c.r[v0].w[0] + juego::reproductor_flujos));
        if (i64(id) < 0) {
            co_await g.loop(0x00375D24u);
        } else {
            li(c, v0, f32(1.0f));
            c.r[a0].d[0] = player;
            c.f[12] = c.r[v0].w[0];
            g.cycles(5);
            c.r[a1].d[0] = id;
            co_await g.invoke(fn::stream_player_set_volume_001CE8B0, 0x00375DE4u);
            li(c, v0, g.read32(u32(player) + 4u));
            li(c, v1, u32(id) * 40u);
            c.r[a1].d[0] = 0ull;
            c.f[12] = 0u;
            g.cycles(8);
            li(c, a0, c.r[v0].w[0] + c.r[v1].w[0]);
            co_await g.invoke(fn::stream_fade_001CF5B0, 0x00375E04u);
            g.cycles(2);
            flag = mode & 255ull;
            co_await g.loop(0x00375D28u);
            started = true;
        }
    }
    if (!started) {
        // L_00375D24
        flag = mode & 255ull;
        g.cycles(1);
    }
    // L_00375D28
    g.cycles(2);
    bool style = true;
    if (flag != 0ull) {
        li(c, a0, g.read32(self + tutorial::ventana_texto));
        c.r[a1].d[0] = text & 65535ull;
        g.cycles(4);
        li(c, a2, 1u);
        co_await g.invoke(fn::text_window_show_line_00142380, 0x00375D40u);
        li(c, v0, 1u);
        g.cycles(3);
        if (flag != c.r[v0].d[0]) {
            g.cycles(2);
            li(c, a0, g.read32(self + tutorial::ventana_texto));
            co_await g.invoke(fn::set_short_at_604_to_6000_00140900, 0x00375E5Cu);
            g.cycles(2);
            co_await g.loop(0x00375D78u);
            style = false;
        }
    } else {
        li(c, a0, g.read32(self + tutorial::ventana_texto));
        target = g.read32(c.r[a0].w[0] + ventana_texto::tabla_virtual);
        target = g.read32(target + 180u);
        g.cycles(5);
        c.r[a1].d[0] = text & 65535ull;
        co_await g.invoke(target, 0x00375E20u);
    }
    if (style) {
        g.cycles(2);
        co_await g.invoke(fn::get_game_001363C0, flag != 0ull ? 0x00375D54u : 0x00375E28u);
        li(c, a1, g.read32(c.r[v0].w[0] + juego::camara_principal));
        g.cycles(3);
        if (c.r[a1].d[0] != 0ull) {
            li(c, a1, c.r[a1].w[0] + camara::gestor_tareas);
            g.cycles(1);
        }
        li(c, a0, g.read32(self + tutorial::ventana_texto));
        target = g.read32(c.r[a0].w[0] + ventana_texto::tabla_virtual);
        target = g.read32(target + 372u);
        g.cycles(5);
        co_await g.invoke(target, flag != 0ull ? 0x00375D78u : 0x00375E4Cu);
        if (flag == 0ull) {
            g.cycles(2);
            co_await g.loop(0x00375D78u);
        }
    }
    g.cycles(2 + 7);
    co_return c.r[v0].d[0];
}

// FUN_003A3150: maquina de estados de a0 en +0 (u16). Estado 0: si el byte +60 esta puesto llama a
// effect_get_nested_word_60_80_00379AF0 y sound_bank_play_001CC8C0 (16, 127, 64), marca +61 y pasa a 1. Estado 1: suma el paso global a +124 y para
// cada una de las 5 entradas cuyo umbral (tabla 0x47FA40) ya se alcanzo y cuyo byte +116+i esta en 0 llama a
// model_set_motion_by_type_0014F760 y lo marca; si todas las marcadas terminan (model_place_for_story_reveal_scale_20_003A33C0) pasa a 1000. Estado 1000: llama a
// model_detach_from_scene_and_request_unload_0014F6B0 para las 5 entradas y pasa a 1001. Estados 1000/1001 revisan con task_finish_state_after_2_frames_0013EE30 las 5 entradas y
// si todas dan 0 o 3 llaman a call_136980_if_set_then_136cf0_00136940. Siempre termina con fire_marks_0039F220 y el paso global en f12.
Task story_reveal_states_3a3150(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self64 = c.r[a0].d[0];
    const std::uint32_t self = c.r[a0].w[0];
    li(c, v0, 1001u);
    const std::uint64_t state = g.read16(self);
    c.r[v1].d[0] = state;
    g.cycles(12);
    bool review = true;
    if (state != 1001ull) {
        li(c, v0, 1000u);
        g.cycles(3);
        if (state != 1000ull) {
            review = false;
            bool fade = true;
            li(c, v0, 1u);
            g.cycles(3);
            if (state != 1ull) {
                g.cycles(2);
                if (state != 0ull) {
                    g.cycles(2);
                    fade = false;
                } else {
                    c.r[v0].d[0] = g.read8(self + 60u);
                    g.cycles(3);
                    if (c.r[v0].d[0] == 0ull) {
                        fade = false;
                    } else {
                        li(c, v0, g.read32(c.r[gp].w[0] - gp_::puntero_estado_mapa_historia));
                        g.cycles(3);
                        li(c, a0, g.read32(c.r[v0].w[0] + escena_historia::tarea_unidades));
                        co_await g.invoke(fn::effect_get_nested_word_60_80_00379AF0, 0x003A31C0u);
                        c.r[a0].d[0] = c.r[v0].d[0];
                        li(c, a1, 16u);
                        li(c, a2, 127u);
                        g.cycles(5);
                        li(c, a3, 64u);
                        co_await g.invoke(fn::sound_bank_play_001CC8C0, 0x003A31D4u);
                        li(c, v0, 1u);
                        g.write8(self + revelado_historia::marcas_activas, 1u);
                        li(c, v0, g.read16(self) + 1u);
                        g.write16(self, u16(c.r[v0].w[0]));
                        g.cycles(5);
                    }
                }
            }
            if (fade) {
                // Suma el paso global (0x511710) al nivel +124.
                li(c, v0, 0x00510000u);
                std::uint32_t threshold = 0x0047FA40u;
                std::uint32_t level = g.read32(self + revelado_historia::tiempo_transcurrido);
                c.f[0] = g.read32(dato::paso_tiempo_combate);
                c.f[0] = fp::ee::add(c.fcr31, level, c.f[0]);
                g.write32(self + revelado_historia::tiempo_transcurrido, c.f[0]);
                g.cycles(9);
                std::uint32_t offset = 0u;
                for (std::uint32_t i = 0u;;) {
                    level = g.read32(self + revelado_historia::tiempo_transcurrido);
                    c.f[0] = g.read32(threshold);
                    fpu_compare(c, fp::key(level) < fp::key(c.f[0]));
                    g.cycles(5);
                    if ((c.fcr31 & kFpuCondition) == 0) {
                        li(c, v0, self + i);
                        const std::uint32_t mark = c.r[v0].w[0] + 116u;
                        c.r[v0].d[0] = g.read8(mark);
                        g.cycles(5);
                        if (c.r[v0].d[0] == 0ull) {
                            li(c, v0, g.read32(self + revelado_historia::arreglo_modelos_efecto));
                            c.r[a2].d[0] = 0ull;
                            li(c, a1, g.read32(self + revelado_historia::recurso_movimiento));
                            g.cycles(5);
                            li(c, a0, c.r[v0].w[0] + offset);
                            co_await g.invoke(fn::model_set_motion_by_type_0014F760, 0x003A3248u);
                            li(c, v0, 1u);
                            g.write8(mark, 1u);
                            g.cycles(2);
                        }
                    }
                    ++i;
                    c.r[v0].d[0] = i < 5u ? 1ull : 0ull;
                    threshold += 4u;
                    g.cycles(5);
                    offset += 1024u;
                    if (i >= 5u) {
                        break;
                    }
                    co_await g.loop(0x003A320Cu);
                }
                // Revisa con model_place_for_story_reveal_scale_20_003A33C0 las entradas marcadas.
                li(c, v0, 0x00510000u);
                bool done = true;
                const std::uint32_t step = g.read32(dato::paso_tiempo_combate);
                g.cycles(4);
                for (std::uint32_t i = 0u;;) {
                    li(c, v0, self + i);
                    c.r[v0].d[0] = g.read8(c.r[v0].w[0] + 116u);
                    g.cycles(4);
                    if (c.r[v0].d[0] != 0ull) {
                        c.r[a1].d[0] = i & 65535u;
                        c.r[a0].d[0] = self64;
                        g.cycles(4);
                        c.f[12] = step;
                        co_await g.invoke(fn::model_place_for_story_reveal_scale_20_003A33C0, 0x003A3380u);
                        g.cycles(2);
                        if (c.r[v0].d[0] == 0ull) {
                            g.cycles(2);
                            done = false;
                        }
                        co_await g.loop(0x003A3288u);
                    } else {
                        done = false;
                        g.cycles(1);
                    }
                    ++i;
                    c.r[v0].d[0] = i < 5u ? 1ull : 0ull;
                    g.cycles(4);
                    if (i >= 5u) {
                        break;
                    }
                    co_await g.loop(0x003A3274u);
                }
                g.cycles(2);
                if (done) {
                    li(c, v0, 1000u);
                    g.cycles(3);
                    g.write16(self, 1000u);
                }
            }
        } else {
            g.cycles(2);
            std::uint32_t offset = 0u;
            for (std::uint32_t i = 0u;;) {
                li(c, v0, g.read32(self + revelado_historia::arreglo_modelos_efecto));
                li(c, a1, g.read32(self + revelado_historia::recurso_movimiento));
                g.cycles(4);
                li(c, a0, c.r[v0].w[0] + offset);
                co_await g.invoke(fn::model_detach_from_scene_and_request_unload_0014F6B0, 0x003A32C4u);
                ++i;
                c.r[v0].d[0] = i < 5u ? 1ull : 0ull;
                g.cycles(4);
                offset += 1024u;
                if (i >= 5u) {
                    break;
                }
                co_await g.loop(0x003A32B4u);
            }
            li(c, v0, g.read16(self) + 1u);
            g.write16(self, u16(c.r[v0].w[0]));
            g.cycles(3);
        }
    }
    if (review) {
        // Las 5 entradas deben dar 0 o 3 en task_finish_state_after_2_frames_0013EE30.
        bool all = true;
        g.cycles(3);
        std::uint32_t offset = 0u;
        for (std::uint32_t i = 0u;;) {
            li(c, v0, g.read32(self + revelado_historia::arreglo_modelos_efecto) + offset);
            li(c, a0, g.read32(c.r[v0].w[0] + 256u));
            g.cycles(5);
            co_await g.invoke(fn::task_finish_state_after_2_frames_0013EE30, 0x003A3300u);
            li(c, v1, 3u);
            g.cycles(3);
            bool ok = true;
            if (c.r[v0].d[0] != 3ull) {
                g.cycles(2);
                if (c.r[v0].d[0] != 0ull) {
                    g.cycles(2);
                    ok = false;
                }
            }
            if (ok) {
                g.cycles(2);
            }
            g.cycles(2);
            if (!ok) {
                all = false;
                g.cycles(2);
            }
            ++i;
            c.r[v0].d[0] = i < 5u ? 1ull : 0ull;
            g.cycles(4);
            offset += 1024u;
            if (i >= 5u) {
                break;
            }
            co_await g.loop(0x003A32ECu);
        }
        g.cycles(2);
        if (all) {
            g.cycles(2);
            c.r[a0].d[0] = self64;
            co_await g.invoke(fn::call_136980_if_set_then_136cf0_00136940, 0x003A3358u);
        }
    }
    li(c, v0, 0x00510000u);
    c.f[12] = g.read32(dato::paso_tiempo_combate);
    g.cycles(4);
    c.r[a0].d[0] = self64;
    co_await g.invoke(fn::fire_marks_0039F220, 0x003A3368u);
    g.cycles(11);
    co_return c.r[v0].d[0];
}

// FUN_003B9600: maquina de estados de a0 en +0 (u16). Estado 0: arma dos valores con entry_method_24_then_3ada60_003ADB20, file_request_entry_002219F0,
// file_request_entry_00221930, set_word_at_0_return_self_00221920 y u16_table_entry_offset_address_00221900 (19 y 20), crea un objeto de 188 bytes (operator_new_00100590,
// construct_00258030 y tablas 0x4C9830/0x4C9838/0x4C9844/0x4C9880) que guarda en +60, lo inicia (menu_list_construct_00255B20 y los
// metodos +140 y +128), llama a get_word_108_112_by_mode_0025A180/center_window_horizontally_0025C320, get_game_001363C0, set_state_2_then_methods_0025A0F0 y si +64 tiene el bit 0
// de +504 a text_window_show_line_00142380 y set_short_at_604_to_6000_00140900; luego pasa a 1. Estado 1: espera el byte +176 de +60 y pasa a 2.
// Estado 2: espera el metodo +120 de +60, guarda 3 o 4 en +76, vuelve a 0 y libera +60 con su metodo +44.
Task story_panel_states_3b9600(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = c.r[a0].w[0];
    li(c, v1, 2u);
    const std::uint64_t state = g.read16(self);
    c.r[a0].d[0] = state;
    g.cycles(10);
    if (state == 2ull) {
        li(c, a0, g.read32(self + 60u));
        std::uint32_t target = g.read32(g.read32(c.r[a0].w[0] + 56u) + 120u);
        g.cycles(5);
        co_await g.invoke(target, 0x003B983Cu);
        g.cycles(2);
        if (c.r[v0].d[0] == 0ull) {
            g.cycles(6);
            co_return c.r[v0].d[0];
        }
        li(c, a1, g.read32(self + 60u));
        li(c, a0, 3u);
        li(c, v1, 4u);
        c.r[a1].sd[0] = i16(g.read16(c.r[a1].w[0] + 180u));
        if (c.r[a1].d[0] == 0ull) {
            c.r[a0].d[0] = 4ull;
        }
        g.write32(self + 76u, c.r[a0].w[0]);
        g.write16(self, 0u);
        g.write32(self + 80u, 0u);
        li(c, a0, g.read32(self + 60u));
        g.cycles(11);
        if (c.r[a0].d[0] != 0ull) {
            target = g.read32(g.read32(c.r[a0].w[0] + 56u) + 44u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(target, 0x003B9880u);
        }
        g.write32(self + 60u, 0u);
        g.cycles(1);
    } else if (state == 1ull) {
        g.cycles(3);
        li(c, v1, g.read32(self + 60u));
        c.r[v1].d[0] = g.read8(c.r[v1].w[0] + 176u);
        g.cycles(4);
        if (c.r[v1].d[0] == 0ull) {
            g.cycles(6);
            co_return c.r[v0].d[0];
        }
        li(c, v1, g.read16(self) + 1u);
        g.cycles(4);
        g.write16(self, u16(c.r[v1].w[0]));
    } else if (state != 0ull) {
        li(c, v1, 1u);
        g.cycles(7);
    } else {
        li(c, v1, 1u);
        g.cycles(5);
        const std::uint32_t sp0 = c.r[sp].w[0];
        li(c, a0, g.read32(self + escena_panel_dialogo::conjunto_recursos));
        g.cycles(3);
        c.r[a1].d[0] = 0ull;
        co_await g.invoke(fn::entry_method_24_then_3ada60_003ADB20, 0x003B9650u);
        g.write32(sp0 + 108u, c.r[v0].w[0]);
        li(c, v1, sp0 + 88u);
        g.cycles(4);
        li(c, v0, 12u);
        if (c.r[v1].d[0] != 0ull) {
            for (;;) {
                g.write8(c.r[v1].w[0], 0u);
                li(c, v0, c.r[v0].w[0] - 1u);
                li(c, v1, c.r[v1].w[0] + 1u);
                g.cycles(7);
                if (c.r[v0].d[0] == 0ull) {
                    break;
                }
                co_await g.loop(0x003B9660u);
            }
        }
        // Primer valor (19) en sp+88.
        std::uint64_t key = g.read16(c.r[gp].w[0] - gp_::idioma_textos);
        li(c, a0, sp0 + 108u);
        g.cycles(4);
        c.r[a1].d[0] = key;
        co_await g.invoke(fn::file_request_entry_002219F0, 0x003B968Cu);
        li(c, a0, sp0 + 108u);
        g.cycles(3);
        c.r[a1].d[0] = key;
        co_await g.invoke(fn::file_request_entry_002219F0, 0x003B9698u);
        c.r[a1].d[0] = key;
        g.cycles(3);
        li(c, a0, sp0 + 108u);
        co_await g.invoke(fn::file_request_entry_00221930, 0x003B96A4u);
        c.r[a1].d[0] = c.r[v0].d[0];
        g.cycles(3);
        li(c, a0, sp0 + 104u);
        co_await g.invoke(fn::set_word_at_0_return_self_00221920, 0x003B96B0u);
        li(c, a0, sp0 + 104u);
        g.cycles(3);
        li(c, a1, 19u);
        co_await g.invoke(fn::u16_table_entry_offset_address_00221900, 0x003B96BCu);
        // Segundo valor (20) en sp+92.
        key = g.read16(c.r[gp].w[0] - gp_::idioma_textos);
        li(c, a0, sp0 + 108u);
        g.write32(sp0 + 88u, c.r[v0].w[0]);
        g.cycles(5);
        c.r[a1].d[0] = key;
        co_await g.invoke(fn::file_request_entry_002219F0, 0x003B96D0u);
        li(c, a0, sp0 + 108u);
        g.cycles(3);
        c.r[a1].d[0] = key;
        co_await g.invoke(fn::file_request_entry_002219F0, 0x003B96DCu);
        c.r[a1].d[0] = key;
        g.cycles(3);
        li(c, a0, sp0 + 108u);
        co_await g.invoke(fn::file_request_entry_00221930, 0x003B96E8u);
        c.r[a1].d[0] = c.r[v0].d[0];
        g.cycles(3);
        li(c, a0, sp0 + 100u);
        co_await g.invoke(fn::set_word_at_0_return_self_00221920, 0x003B96F4u);
        li(c, a0, sp0 + 100u);
        g.cycles(3);
        li(c, a1, 20u);
        co_await g.invoke(fn::u16_table_entry_offset_address_00221900, 0x003B9700u);
        g.write32(sp0 + 92u, c.r[v0].w[0]);
        g.cycles(3);
        li(c, a0, 188u);
        co_await g.invoke(fn::operator_new_00100590, 0x003B970Cu);
        g.cycles(2);
        const std::uint64_t object = c.r[v0].d[0];
        const std::uint32_t obj = c.r[v0].w[0];
        if (object != 0ull) {
            g.cycles(2);
            c.r[a0].d[0] = object;
            co_await g.invoke(fn::construct_00258030, 0x003B9894u);
            li(c, v1, 0x004C9830u);
            li(c, v0, dato::tv_tarea_hija_menu_historia);
            g.write32(obj + 56u, 0x004C9830u);
            g.write32(obj + 20u, dato::tv_tarea_hija_menu_historia);
            li(c, v1, dato::tv_tarea_panel_historia);
            li(c, v0, dato::tv_menu_lista_de_sprites);
            g.write32(obj + 36u, dato::tv_tarea_panel_historia);
            g.cycles(13);
            g.write32(obj + 72u, dato::tv_menu_lista_de_sprites);
            co_await g.loop(0x003B9714u);
        }
        g.write32(self + 60u, obj);
        li(c, a2, 2u);
        li(c, a0, g.read32(self + 60u));
        li(c, a1, sp0 + 88u);
        c.r[a3].d[0] = 0ull;
        li(c, t0, 1u);
        c.r[t1].d[0] = 2ull;
        g.cycles(9);
        c.r[t2].d[0] = 0ull;
        co_await g.invoke(fn::menu_list_construct_00255B20, 0x003B9738u);
        li(c, a0, g.read32(self + 60u));
        std::uint32_t target = g.read32(g.read32(c.r[a0].w[0] + 56u) + 140u);
        g.cycles(5);
        co_await g.invoke(target, 0x003B974Cu);
        li(c, a0, g.read32(self + escena_panel_dialogo::ventana_dialogo));
        target = g.read32(g.read32(c.r[a0].w[0] + ventana_de_dialogo::tabla_virtual) + 360u);
        g.cycles(5);
        const std::uint32_t before = g.read32(c.r[v0].w[0] + 4u);
        co_await g.invoke(target, 0x003B9760u);
        // Mitad de la diferencia del valor +4 devuelto.
        const std::uint32_t diff = fp::ee::sub(c.fcr31, g.read32(c.r[v0].w[0] + 4u), before);
        g.write32(sp0 + 64u, 0u);
        c.f[0] = f32(2.0f);
        c.f[0] = fp::ee::div(c.fcr31, diff, c.f[0]);
        li(c, v1, f32(1005.0f));
        li(c, v0, f32(1.0f));
        g.write32(sp0 + 72u, f32(1005.0f));
        g.write32(sp0 + 76u, f32(1.0f));
        g.write32(sp0 + 68u, c.f[0]);
        li(c, a0, g.read32(self + 60u));
        target = g.read32(g.read32(c.r[a0].w[0] + 56u) + 128u);
        g.cycles(18);
        li(c, a1, sp0 + 64u);
        co_await g.invoke(target, 0x003B97A8u);
        g.cycles(2);
        li(c, a0, g.read32(self + 60u));
        co_await g.invoke(fn::get_word_108_112_by_mode_0025A180, 0x003B97B0u);
        g.cycles(2);
        if (c.r[v0].d[0] != 0ull) {
            g.cycles(2);
            c.r[a0].d[0] = c.r[v0].d[0];
            co_await g.invoke(fn::center_window_horizontally_0025C320, 0x003B97C0u);
        }
        g.cycles(2);
        co_await g.invoke(fn::get_game_001363C0, 0x003B97C8u);
        li(c, a1, g.read32(c.r[v0].w[0] + juego::camara_principal));
        g.cycles(3);
        if (c.r[a1].d[0] != 0ull) {
            li(c, a1, c.r[a1].w[0] + camara::gestor_tareas);
            g.cycles(1);
        }
        g.cycles(2);
        li(c, a0, g.read32(self + 60u));
        co_await g.invoke(fn::set_state_2_then_methods_0025A0F0, 0x003B97E0u);
        li(c, a0, g.read32(self + escena_panel_dialogo::ventana_dialogo));
        c.r[v1].d[0] = (g.read8(c.r[a0].w[0] + ventana_de_dialogo::banderas_principales) & 1ull) != 0ull ? 1ull : 0ull;
        g.cycles(6);
        if (c.r[v1].d[0] != 0ull) {
            li(c, a1, 21u);
            g.cycles(3);
            li(c, a2, 1u);
            co_await g.invoke(fn::text_window_show_line_00142380, 0x003B98D4u);
            g.cycles(2);
            li(c, a0, g.read32(self + escena_panel_dialogo::ventana_dialogo));
            co_await g.invoke(fn::set_short_at_604_to_6000_00140900, 0x003B98DCu);
            g.cycles(2);
            c.r[v1].d[0] = g.read16(self);
            co_await g.loop(0x003B97FCu);
        } else {
            c.r[v1].d[0] = g.read16(self);
            g.cycles(1);
        }
        li(c, v1, c.r[v1].w[0] + 1u);
        g.cycles(3);
        g.write16(self, u16(c.r[v1].w[0]));
    }
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_0037BFB0: avanza por etapas el estado de a0 en +92 (u16); cada etapa completada suma 1 y sigue con la
// siguiente en la misma llamada. Etapa 0: crea un objeto de 400 bytes (task_construct_00136ED0 con 1536, construct_002B7680 en
// +64, tablas 0x4BAC50/0x4BAC58/0x4BAC64/0x4BACA0 y campos +224..+392 en 0), lo guarda en +64 con +388 = +60 y
// llama a su metodo +104 (27). Etapas 1 y 2 esperan que el metodo +120 de +64 de 0; la 1 llama a stage_load_cells_and_request_file_00163F60,
// la 2 crea un objeto de 36 bytes (file_request_construct_00154D40, tabla 0x4BA650) en +72, le pasa 6536 y un bufer
// (operator_new_array_00100480) guardado en +88. Etapa 3: cuando el metodo +24 de +72 da 0 llama a request_bind_header_00153FE0 y deja 1000.
// Con +92 = 1000 devuelve 1; si no, 0.
Task story_load_stages_37bfb0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = c.r[a0].w[0];
    li(c, v0, 1000u);
    const std::uint64_t state = g.read16(self + mapa_historia_con_camara::paso_carga);
    c.r[v1].d[0] = state;
    g.cycles(10);
    std::uint64_t result = 0ull;
    if (state == 1000ull) {
        result = 1ull;
        g.cycles(1);
    } else {
        int from = 3;
        li(c, v0, 3u);
        g.cycles(3);
        if (state != 3ull) {
            from = 2;
            li(c, v0, 2u);
            g.cycles(3);
            if (state != 2ull) {
                from = 1;
                li(c, v0, 1u);
                g.cycles(3);
                if (state != 1ull) {
                    from = 0;
                    g.cycles(2);
                    if (state != 0ull) {
                        g.cycles(2);
                        c.r[v0].d[0] = 0ull;
                        g.cycles(7);
                        co_return c.r[v0].d[0];
                    }
                }
            }
        }
        if (from == 0) {
            g.cycles(2);
            li(c, a0, 400u);
            co_await g.invoke(fn::operator_new_00100590, 0x0037C014u);
            g.cycles(2);
            const std::uint32_t obj = c.r[v0].w[0];
            if (c.r[v0].d[0] != 0ull) {
                c.r[a0].d[0] = c.r[v0].d[0];
                g.cycles(3);
                li(c, a1, 1536u);
                co_await g.invoke(fn::task_construct_00136ED0, 0x0037C168u);
                g.cycles(2);
                li(c, a0, obj + 64u);
                co_await g.invoke(fn::construct_002B7680, 0x0037C170u);
                g.write32(obj + 56u, dato::tv_tarea_con_archivo);
                g.write32(obj + 20u, dato::tv_tarea_carga_archivos);
                li(c, v0, dato::tv_tarea_con_archivo_secundaria);
                g.write32(obj + 36u, dato::tv_tarea_con_archivo_secundaria);
                li(c, v1, dato::tv_cargador_de_archivos);
                g.write32(obj + 208u, dato::tv_cargador_de_archivos);
                c.r[v0].d[0] = 65535ull;
                // Campos en 0 (tamano 4, 2 o 1); +274 recibe 0xFFFF.
                struct Field {
                    std::uint16_t offset;
                    std::uint8_t size;
                };
                static constexpr Field kFields[] = {
                    {224, 4}, {228, 4}, {232, 4}, {236, 4}, {240, 4}, {244, 2}, {246, 2}, {248, 2}, {250, 1},
                    {251, 1}, {252, 1}, {256, 4}, {260, 4}, {264, 4}, {268, 2}, {270, 2}, {272, 2}, {274, 2},
                    {276, 4}, {280, 4}, {284, 4}, {288, 4}, {292, 4}, {296, 4}, {300, 4}, {304, 4}, {308, 2},
                    {312, 4}, {316, 4}, {320, 2}, {324, 4}, {328, 4}, {332, 2}, {336, 4}, {340, 4}, {344, 2},
                    {348, 4}, {352, 2}, {356, 4}, {360, 4}, {364, 4}, {368, 4}, {372, 4}, {376, 1}, {377, 1},
                    {378, 1}, {380, 4}, {384, 1}, {388, 4}, {392, 4},
                };
                for (const Field &f : kFields) {
                    const std::uint32_t at_field = obj + f.offset;
                    if (f.size == 4u) {
                        g.write32(at_field, 0u);
                    } else if (f.size == 2u) {
                        g.write16(at_field, f.offset == 274u ? 0xFFFFu : 0u);
                    } else {
                        g.write8(at_field, 0u);
                    }
                }
                g.cycles(64);
                co_await g.loop(0x0037C01Cu);
            }
            g.write32(self + mapa_historia_con_camara::escenario, obj);
            li(c, a1, 27u);
            li(c, v1, g.read32(self + 60u));
            c.r[a2].d[0] = 0ull;
            li(c, v0, g.read32(self + mapa_historia_con_camara::escenario));
            g.write32(c.r[v0].w[0] + 388u, c.r[v1].w[0]);
            li(c, a0, g.read32(self + mapa_historia_con_camara::escenario));
            const std::uint32_t target = g.read32(g.read32(c.r[a0].w[0] + 56u) + 104u);
            g.cycles(11);
            c.r[a3].d[0] = 0ull;
            co_await g.invoke(target, 0x0037C048u);
            li(c, v0, g.read16(self + mapa_historia_con_camara::paso_carga) + 1u);
            g.write16(self + mapa_historia_con_camara::paso_carga, u16(c.r[v0].w[0]));
            g.cycles(3);
        }
        if (from <= 1) {
            li(c, a0, g.read32(self + mapa_historia_con_camara::escenario));
            const std::uint32_t target = g.read32(g.read32(c.r[a0].w[0] + 56u) + 120u);
            g.cycles(5);
            co_await g.invoke(target, 0x0037C068u);
            g.cycles(2);
            if (c.r[v0].d[0] != 0ull) {
                c.r[v0].d[0] = 0ull;
                g.cycles(8);
                co_return c.r[v0].d[0];
            }
            li(c, a0, g.read32(self + mapa_historia_con_camara::escenario));
            c.r[a1].d[0] = 0ull;
            g.cycles(4);
            li(c, a2, 1u);
            co_await g.invoke(fn::stage_load_cells_and_request_file_00163F60, 0x0037C080u);
            li(c, v0, g.read16(self + mapa_historia_con_camara::paso_carga) + 1u);
            g.write16(self + mapa_historia_con_camara::paso_carga, u16(c.r[v0].w[0]));
            g.cycles(3);
        }
        if (from <= 2) {
            li(c, a0, g.read32(self + mapa_historia_con_camara::escenario));
            std::uint32_t target = g.read32(g.read32(c.r[a0].w[0] + 56u) + 120u);
            g.cycles(5);
            co_await g.invoke(target, 0x0037C0A0u);
            g.cycles(2);
            if (c.r[v0].d[0] != 0ull) {
                c.r[v0].d[0] = 0ull;
                g.cycles(8);
                co_return c.r[v0].d[0];
            }
            g.cycles(2);
            li(c, a0, 36u);
            co_await g.invoke(fn::operator_new_00100590, 0x0037C0B0u);
            g.cycles(2);
            const std::uint32_t obj = c.r[v0].w[0];
            if (c.r[v0].d[0] != 0ull) {
                g.cycles(2);
                c.r[a0].d[0] = c.r[v0].d[0];
                co_await g.invoke(fn::file_request_construct_00154D40, 0x0037C278u);
                li(c, v0, dato::tv_peticion_archivo);
                g.write32(obj + 16u, dato::tv_peticion_archivo);
                g.write32(obj + 20u, 0u);
                g.write32(obj + 24u, 0u);
                g.write32(obj + 28u, 0u);
                g.write16(obj + 32u, 0u);
                g.cycles(9);
                g.write16(obj + 34u, 0u);
                co_await g.loop(0x0037C0B8u);
            }
            g.write32(self + mapa_historia_con_camara::peticion_archivo_72, obj);
            li(c, a0, g.read32(self + mapa_historia_con_camara::peticion_archivo_72));
            target = g.read32(g.read32(c.r[a0].w[0] + 16u) + 12u);
            g.cycles(6);
            li(c, a1, 6536u);
            co_await g.invoke(target, 0x0037C0D0u);
            li(c, a0, g.read32(self + mapa_historia_con_camara::peticion_archivo_72));
            target = g.read32(g.read32(c.r[a0].w[0] + 16u) + 32u);
            g.cycles(5);
            co_await g.invoke(target, 0x0037C0E4u);
            g.cycles(2);
            c.r[a0].d[0] = c.r[v0].d[0];
            co_await g.invoke(fn::operator_new_array_00100480, 0x0037C0ECu);
            g.write32(self + mapa_historia_con_camara::memoria_archivo, c.r[v0].w[0]);
            c.r[a2].d[0] = 0ull;
            li(c, a0, g.read32(self + mapa_historia_con_camara::peticion_archivo_72));
            li(c, a1, g.read32(self + mapa_historia_con_camara::memoria_archivo));
            target = g.read32(g.read32(c.r[a0].w[0] + 16u) + 20u);
            g.cycles(8);
            c.r[a3].d[0] = 0ull;
            co_await g.invoke(target, 0x0037C10Cu);
            li(c, v0, g.read16(self + mapa_historia_con_camara::paso_carga) + 1u);
            g.write16(self + mapa_historia_con_camara::paso_carga, u16(c.r[v0].w[0]));
            g.cycles(3);
        }
        li(c, a0, g.read32(self + mapa_historia_con_camara::peticion_archivo_72));
        const std::uint32_t target = g.read32(g.read32(c.r[a0].w[0] + 16u) + 24u);
        g.cycles(5);
        co_await g.invoke(target, 0x0037C12Cu);
        g.cycles(2);
        if (c.r[v0].d[0] == 0ull) {
            li(c, a0, g.read32(self + mapa_historia_con_camara::peticion_archivo_72));
            g.cycles(3);
            c.r[a1].d[0] = 0ull;
            co_await g.invoke(fn::request_bind_header_00153FE0, 0x0037C140u);
            li(c, v0, 1000u);
            g.cycles(3);
            g.write16(self + mapa_historia_con_camara::paso_carga, 1000u);
        }
    }
    c.r[v0].d[0] = result;
    g.cycles(8);
    co_return c.r[v0].d[0];
}

// FUN_003B92E0: maquina de estados de a0 en +0 (u16), gemela de story_panel_states_003B9600. Estado 0: arma dos valores con
// entry_method_24_then_3ada60_003ADB20, file_request_entry_002219F0, file_request_entry_00221930, set_word_at_0_return_self_00221920 y u16_table_entry_offset_address_00221900 (22 y 23), crea un objeto de 188 bytes
// (operator_new_00100590, construct_00258030 y tablas 0x4C9830/0x4C9838/0x4C9844/0x4C9880) que guarda en +60, lo inicia
// (menu_list_construct_00255B20 y llamadas virtuales +140 y +128 con la mitad de la diferencia del valor +4), llama a
// get_word_108_112_by_mode_0025A180, center_window_horizontally_0025C320, get_game_001363C0, set_state_2_then_methods_0025A0F0 y menu_list_set_cursor_index_00138900 (+164, 1), y si el bit 0 del byte +504
// de +64 esta puesto llama a text_window_show_line_00142380 (24, 1) y set_short_at_604_to_6000_00140900; luego avanza el estado. Estado 1: espera el
// byte +176 del objeto; si su +180 es 0 limpia +84; avanza. Estado 2: espera la llamada virtual +120, guarda 2
// (o 5 si +180 es 0) en +76, reinicia +0 y +80, libera el objeto (virtual +44 con 1) y limpia +60.
Task story_panel_states_3b92e0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = c.r[a0].w[0];
    li(c, v1, 2u);
    const std::uint64_t state = g.read16(self);
    c.r[a0].d[0] = state;
    g.cycles(10);
    if (state == 2ull) {
        li(c, a0, g.read32(self + 60u));
        std::uint32_t target = g.read32(g.read32(c.r[a0].w[0] + 56u) + 120u);
        g.cycles(5);
        co_await g.invoke(target, 0x003B953Cu);
        g.cycles(2);
        if (c.r[v0].d[0] == 0ull) {
            g.cycles(6);
            co_return c.r[v0].d[0];
        }
        li(c, a1, g.read32(self + 60u));
        li(c, a0, 2u);
        li(c, v1, 5u);
        c.r[a1].sd[0] = i16(g.read16(c.r[a1].w[0] + 180u));
        if (c.r[a1].d[0] == 0ull) {
            c.r[a0].d[0] = 5ull;
        }
        g.write32(self + 76u, c.r[a0].w[0]);
        g.write16(self, 0u);
        g.write32(self + 80u, 0u);
        li(c, a0, g.read32(self + 60u));
        g.cycles(11);
        if (c.r[a0].d[0] != 0ull) {
            target = g.read32(g.read32(c.r[a0].w[0] + 56u) + 44u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(target, 0x003B9580u);
        }
        g.write32(self + 60u, 0u);
        g.cycles(1);
    } else if (state == 1ull) {
        g.cycles(3);
        li(c, a0, g.read32(self + 60u));
        c.r[v1].d[0] = g.read8(c.r[a0].w[0] + 176u);
        g.cycles(4);
        if (c.r[v1].d[0] == 0ull) {
            g.cycles(6);
            co_return c.r[v0].d[0];
        }
        c.r[v1].sd[0] = i16(g.read16(c.r[a0].w[0] + 180u));
        g.cycles(3);
        if (c.r[v1].d[0] == 0ull) {
            g.write32(self + 84u, 0u);
            g.cycles(1);
        }
        li(c, v1, g.read16(self) + 1u);
        g.cycles(4);
        g.write16(self, u16(c.r[v1].w[0]));
    } else if (state != 0ull) {
        li(c, v1, 1u);
        g.cycles(7);
    } else {
        li(c, v1, 1u);
        g.cycles(5);
        const std::uint32_t sp0 = c.r[sp].w[0];
        li(c, a0, g.read32(self + escena_panel_dialogo::conjunto_recursos));
        g.cycles(3);
        c.r[a1].d[0] = 0ull;
        co_await g.invoke(fn::entry_method_24_then_3ada60_003ADB20, 0x003B9330u);
        g.write32(sp0 + 108u, c.r[v0].w[0]);
        li(c, v1, sp0 + 88u);
        g.cycles(4);
        li(c, v0, 12u);
        if (c.r[v1].d[0] != 0ull) {
            for (;;) {
                g.write8(c.r[v1].w[0], 0u);
                li(c, v0, c.r[v0].w[0] - 1u);
                li(c, v1, c.r[v1].w[0] + 1u);
                g.cycles(7);
                if (c.r[v0].d[0] == 0ull) {
                    break;
                }
                co_await g.loop(0x003B9340u);
            }
        }
        // Primer valor (22) en sp+88.
        std::uint64_t key = g.read16(c.r[gp].w[0] - gp_::idioma_textos);
        li(c, a0, sp0 + 108u);
        g.cycles(4);
        c.r[a1].d[0] = key;
        co_await g.invoke(fn::file_request_entry_002219F0, 0x003B936Cu);
        li(c, a0, sp0 + 108u);
        g.cycles(3);
        c.r[a1].d[0] = key;
        co_await g.invoke(fn::file_request_entry_002219F0, 0x003B9378u);
        c.r[a1].d[0] = key;
        g.cycles(3);
        li(c, a0, sp0 + 108u);
        co_await g.invoke(fn::file_request_entry_00221930, 0x003B9384u);
        c.r[a1].d[0] = c.r[v0].d[0];
        g.cycles(3);
        li(c, a0, sp0 + 104u);
        co_await g.invoke(fn::set_word_at_0_return_self_00221920, 0x003B9390u);
        li(c, a0, sp0 + 104u);
        g.cycles(3);
        li(c, a1, 22u);
        co_await g.invoke(fn::u16_table_entry_offset_address_00221900, 0x003B939Cu);
        // Segundo valor (23) en sp+92.
        key = g.read16(c.r[gp].w[0] - gp_::idioma_textos);
        li(c, a0, sp0 + 108u);
        g.write32(sp0 + 88u, c.r[v0].w[0]);
        g.cycles(5);
        c.r[a1].d[0] = key;
        co_await g.invoke(fn::file_request_entry_002219F0, 0x003B93B0u);
        li(c, a0, sp0 + 108u);
        g.cycles(3);
        c.r[a1].d[0] = key;
        co_await g.invoke(fn::file_request_entry_002219F0, 0x003B93BCu);
        c.r[a1].d[0] = key;
        g.cycles(3);
        li(c, a0, sp0 + 108u);
        co_await g.invoke(fn::file_request_entry_00221930, 0x003B93C8u);
        c.r[a1].d[0] = c.r[v0].d[0];
        g.cycles(3);
        li(c, a0, sp0 + 100u);
        co_await g.invoke(fn::set_word_at_0_return_self_00221920, 0x003B93D4u);
        li(c, a0, sp0 + 100u);
        g.cycles(3);
        li(c, a1, 23u);
        co_await g.invoke(fn::u16_table_entry_offset_address_00221900, 0x003B93E0u);
        g.write32(sp0 + 92u, c.r[v0].w[0]);
        g.cycles(3);
        li(c, a0, 188u);
        co_await g.invoke(fn::operator_new_00100590, 0x003B93ECu);
        g.cycles(2);
        const std::uint64_t object = c.r[v0].d[0];
        const std::uint32_t obj = c.r[v0].w[0];
        if (object != 0ull) {
            g.cycles(2);
            c.r[a0].d[0] = object;
            co_await g.invoke(fn::construct_00258030, 0x003B9594u);
            li(c, v1, 0x004C9830u);
            li(c, v0, dato::tv_tarea_hija_menu_historia);
            g.write32(obj + 56u, 0x004C9830u);
            g.write32(obj + 20u, dato::tv_tarea_hija_menu_historia);
            li(c, v1, dato::tv_tarea_panel_historia);
            li(c, v0, dato::tv_menu_lista_de_sprites);
            g.write32(obj + 36u, dato::tv_tarea_panel_historia);
            g.cycles(13);
            g.write32(obj + 72u, dato::tv_menu_lista_de_sprites);
            co_await g.loop(0x003B93F4u);
        }
        g.write32(self + 60u, obj);
        li(c, a2, 2u);
        li(c, a0, g.read32(self + 60u));
        li(c, a1, sp0 + 88u);
        c.r[a3].d[0] = 0ull;
        li(c, t0, 1u);
        c.r[t1].d[0] = 2ull;
        g.cycles(9);
        c.r[t2].d[0] = 0ull;
        co_await g.invoke(fn::menu_list_construct_00255B20, 0x003B9418u);
        li(c, a0, g.read32(self + 60u));
        std::uint32_t target = g.read32(g.read32(c.r[a0].w[0] + 56u) + 140u);
        g.cycles(5);
        co_await g.invoke(target, 0x003B942Cu);
        li(c, a0, g.read32(self + escena_panel_dialogo::ventana_dialogo));
        target = g.read32(g.read32(c.r[a0].w[0] + ventana_de_dialogo::tabla_virtual) + 360u);
        g.cycles(5);
        const std::uint32_t before = g.read32(c.r[v0].w[0] + 4u);
        co_await g.invoke(target, 0x003B9440u);
        // Mitad de la diferencia del valor +4 devuelto.
        const std::uint32_t diff = fp::ee::sub(c.fcr31, g.read32(c.r[v0].w[0] + 4u), before);
        g.write32(sp0 + 64u, 0u);
        c.f[0] = f32(2.0f);
        c.f[0] = fp::ee::div(c.fcr31, diff, c.f[0]);
        li(c, v1, f32(1005.0f));
        li(c, v0, f32(1.0f));
        g.write32(sp0 + 72u, f32(1005.0f));
        g.write32(sp0 + 76u, f32(1.0f));
        g.write32(sp0 + 68u, c.f[0]);
        li(c, a0, g.read32(self + 60u));
        target = g.read32(g.read32(c.r[a0].w[0] + 56u) + 128u);
        g.cycles(18);
        li(c, a1, sp0 + 64u);
        co_await g.invoke(target, 0x003B9488u);
        g.cycles(2);
        li(c, a0, g.read32(self + 60u));
        co_await g.invoke(fn::get_word_108_112_by_mode_0025A180, 0x003B9490u);
        g.cycles(2);
        if (c.r[v0].d[0] != 0ull) {
            g.cycles(2);
            c.r[a0].d[0] = c.r[v0].d[0];
            co_await g.invoke(fn::center_window_horizontally_0025C320, 0x003B94A0u);
        }
        g.cycles(2);
        co_await g.invoke(fn::get_game_001363C0, 0x003B94A8u);
        li(c, a1, g.read32(c.r[v0].w[0] + juego::camara_principal));
        g.cycles(3);
        if (c.r[a1].d[0] != 0ull) {
            li(c, a1, c.r[a1].w[0] + camara::gestor_tareas);
            g.cycles(1);
        }
        g.cycles(2);
        li(c, a0, g.read32(self + 60u));
        co_await g.invoke(fn::set_state_2_then_methods_0025A0F0, 0x003B94C0u);
        li(c, v0, g.read32(self + 60u));
        li(c, a1, 1u);
        g.cycles(4);
        li(c, a0, c.r[v0].w[0] + 164u);
        co_await g.invoke(fn::menu_list_set_cursor_index_00138900, 0x003B94D0u);
        li(c, a0, g.read32(self + escena_panel_dialogo::ventana_dialogo));
        c.r[v1].d[0] = (g.read8(c.r[a0].w[0] + ventana_de_dialogo::banderas_principales) & 1ull) != 0ull ? 1ull : 0ull;
        g.cycles(6);
        if (c.r[v1].d[0] != 0ull) {
            li(c, a1, 24u);
            g.cycles(3);
            li(c, a2, 1u);
            co_await g.invoke(fn::text_window_show_line_00142380, 0x003B95D4u);
            g.cycles(2);
            li(c, a0, g.read32(self + escena_panel_dialogo::ventana_dialogo));
            co_await g.invoke(fn::set_short_at_604_to_6000_00140900, 0x003B95DCu);
            g.cycles(2);
            c.r[v1].d[0] = g.read16(self);
            co_await g.loop(0x003B94ECu);
        } else {
            c.r[v1].d[0] = g.read16(self);
            g.cycles(1);
        }
        li(c, v1, c.r[v1].w[0] + 1u);
        g.cycles(3);
        g.write16(self, u16(c.r[v1].w[0]));
    }
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_0038F0B0: arma las entradas de a0. Guarda en +72 la cantidad (1 si a1 es 24, si no 2) y a2 en el byte +80.
// Pide un arreglo de entradas de 64 bytes (operator_new_array_00100480 y construct_new_array_001022A0 con 0x14D5C0/0x14D560) que guarda en +52 y
// prepara cada una con get_nested_offset_table_entry_00379C70, get_child_60_word_144_00379B40 y texture_setup_from_tim_header_0014CD50 (valores globales de gp y la tabla 0x47B020
// indexada por a1). Luego pide un arreglo de entradas de 464 bytes (0x3AFFA0/0x3AFE90) que guarda en +48; a cada
// una le pasa init_slots_003AFE00 (8, 1), le enlaza la entrada de 64 bytes en +160, pone en +180 el ancho (+52) menos 0.5
// y en +184 el alto (+54) y llama a member_48_mode_0_2_0014C710 (la primera) o member_48_mode_0_1_bis_0014C6E0 (las demas). Al final guarda f12 en
// +56, f13 en +60, 1.0 en +64 y +76 y 0 en +68.
Task story_slots_build_38f0b0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = c.r[a0].w[0];
    const std::uint64_t kind = c.r[a1].d[0];
    const std::uint32_t sp0 = c.r[sp].w[0];
    const std::uint32_t width = c.f[12];
    const std::uint32_t height = c.f[13];
    li(c, v0, 24u);
    c.r[v1].d[0] = kind & 65535ull;
    g.cycles(20);
    if (c.r[v1].d[0] == 24ull) {
        li(c, v0, 1u);
        g.cycles(3);
        g.write16(self + sprites_escala_unitaria_2::cantidad_elementos, 1u);
    } else {
        li(c, v0, 2u);
        g.write16(self + sprites_escala_unitaria_2::cantidad_elementos, 2u);
        g.cycles(2);
    }
    g.write8(self + 80u, u8(c.r[a2].w[0]));
    std::uint64_t count = g.read16(self + sprites_escala_unitaria_2::cantidad_elementos);
    li(c, v0, u32(count) << 6);
    g.cycles(6);
    li(c, a0, c.r[v0].w[0] + 16u);
    co_await g.invoke(fn::operator_new_array_00100480, 0x0038F12Cu);
    g.cycles(2);
    std::uint64_t array = c.r[v0].d[0];
    if (array != 0ull) {
        li(c, a1, 0x0014D5C0u);
        li(c, a2, 0x0014D560u);
        c.r[t0].d[0] = count;
        c.r[a0].d[0] = array;
        g.cycles(9);
        li(c, a3, 64u);
        co_await g.invoke(fn::construct_new_array_001022A0, 0x0038F228u);
        g.cycles(2);
        array = c.r[v0].d[0];
        co_await g.loop(0x0038F134u);
    }
    g.write32(self + 52u, u32(array));
    c.r[v1].d[0] = g.read16(self + sprites_escala_unitaria_2::cantidad_elementos);
    g.cycles(5);
    if (c.r[v1].sd[0] > 0) {
        // Entradas de 64 bytes: punteros de pila +176 (paso 4) y +188 (paso 2).
        c.r[v0].d[0] = kind & 65535ull;
        std::uint32_t offset = 0u;
        li(c, v1, c.r[v0].w[0] << 1);
        std::uint32_t words = sp0 + 176u;
        li(c, v0, 0x0047B020u + c.r[v1].w[0]);
        std::uint32_t halves = sp0 + 188u;
        const std::uint64_t code = g.read16(c.r[v0].w[0]);
        g.cycles(10);
        std::int64_t index = 0;
        for (;;) {
            c.r[a0].sd[0] = i16(g.read16(c.r[gp].w[0] - 29526u));
            c.f[0] = g.read32(c.r[gp].w[0] - 29516u);
            c.r[a1].sd[0] = i16(g.read16(c.r[gp].w[0] - 29528u));
            const std::uint32_t low = g.read32(c.r[gp].w[0] - 29520u);
            li(c, v1, g.read32(c.r[gp].w[0] - gp_::puntero_estado_mapa_historia));
            li(c, v0, g.read32(self + 52u));
            g.write16(sp0 + 190u, u16(c.r[a0].w[0]));
            g.write32(sp0 + 180u, c.f[0]);
            g.write16(sp0 + 188u, u16(c.r[a1].w[0]));
            g.write32(sp0 + 176u, low);
            g.write16(sp0 + 190u, u16(code));
            const std::uint64_t owner = word(g.read32(c.r[v1].w[0] + escena_historia::tarea_unidades));
            li(c, a0, c.r[v0].w[0] + offset);
            c.r[a1].d[0] = g.read16(halves);
            li(c, v0, sp0 + 180u);
            g.write32(sp0 + 180u, c.r[a0].w[0]);
            g.cycles(18);
            c.r[a0].d[0] = owner;
            co_await g.invoke(fn::get_nested_offset_table_entry_00379C70, 0x0038F1B8u);
            c.r[a0].d[0] = owner;
            g.cycles(3);
            const std::uint64_t first = c.r[v0].d[0];
            co_await g.invoke(fn::get_child_60_word_144_00379B40, 0x0038F1C4u);
            c.r[a2].d[0] = c.r[v0].d[0];
            li(c, a3, g.read32(words));
            li(c, v0, g.read32(self + 52u));
            c.r[a1].d[0] = first;
            c.r[t0].d[0] = 0ull;
            g.cycles(7);
            li(c, a0, c.r[v0].w[0] + offset);
            co_await g.invoke(fn::texture_setup_from_tim_header_0014CD50, 0x0038F1E0u);
            c.r[v1].d[0] = g.read16(self + sprites_escala_unitaria_2::cantidad_elementos);
            index += 1;
            offset += 64u;
            words += 4u;
            c.r[v0].d[0] = index < c.r[v1].sd[0] ? 1ull : 0ull;
            g.cycles(7);
            halves += 2u;
            if (c.r[v0].d[0] == 0ull) {
                break;
            }
            co_await g.loop(0x0038F170u);
        }
        g.cycles(2);
    } else {
        g.cycles(1);
    }
    count = c.r[v1].d[0] & 65535ull;
    // 464 bytes por entrada: ((n*8 - n)*4 + n)*16.
    li(c, v0, u32(count) * 464u);
    g.cycles(8);
    li(c, a0, c.r[v0].w[0] + 16u);
    co_await g.invoke(fn::operator_new_array_00100480, 0x0038F254u);
    g.cycles(2);
    std::uint64_t panels = c.r[v0].d[0];
    if (panels != 0ull) {
        li(c, a1, 0x003AFFA0u);
        li(c, a2, 0x003AFE90u);
        c.r[t0].d[0] = count;
        c.r[a0].d[0] = panels;
        g.cycles(9);
        li(c, a3, 464u);
        co_await g.invoke(fn::construct_new_array_001022A0, 0x0038F2B0u);
        g.cycles(2);
        panels = c.r[v0].d[0];
        co_await g.loop(0x0038F25Cu);
    }
    g.write32(self + sprites_escala_unitaria_2::arreglo_sprites, u32(panels));
    c.r[v1].d[0] = g.read16(self + sprites_escala_unitaria_2::cantidad_elementos);
    c.r[v1].d[0] = c.r[v1].sd[0] > 0 ? 1ull : 0ull;
    g.cycles(5);
    if (c.r[v1].d[0] != 0ull) {
        std::int64_t index = 0;
        std::uint32_t big = 0u;
        std::uint32_t small = 0u;
        g.cycles(2);
        for (;;) {
            li(c, v1, g.read32(self + sprites_escala_unitaria_2::arreglo_sprites));
            li(c, a1, 8u);
            li(c, v0, g.read32(self + 52u));
            li(c, a2, 1u);
            const std::uint64_t panel = word(c.r[v1].w[0] + big);
            const std::uint32_t entry = c.r[v0].w[0] + small;
            g.cycles(8);
            c.r[a0].d[0] = panel;
            co_await g.invoke(fn::init_slots_003AFE00, 0x0038F2E0u);
            const std::uint32_t pan = u32(panel);
            g.write32(pan + 160u, entry);
            // lhu: el valor nunca es negativo, la rama de correccion sin signo no se toma.
            c.r[v0].d[0] = g.read16(entry + 52u);
            g.cycles(4);
            c.f[0] = c.r[v0].w[0];
            g.cycles(3);
            const std::uint32_t wide = fp::cvt_s_w(c.f[0]);
            li(c, v0, f32(0.5f));
            c.f[0] = f32(0.5f);
            c.f[0] = fp::ee::sub(c.fcr31, wide, c.f[0]);
            g.write32(pan + 180u, c.f[0]);
            c.r[v0].d[0] = g.read16(entry + 54u);
            g.cycles(8);
            c.f[0] = c.r[v0].w[0];
            g.cycles(3);
            c.f[0] = fp::cvt_s_w(c.f[0]);
            g.cycles(2);
            g.write32(pan + 184u, c.f[0]);
            if (index == 0) {
                g.cycles(2);
                c.r[a0].d[0] = panel;
                co_await g.invoke(fn::member_48_mode_0_2_0014C710, 0x0038F370u);
                g.cycles(2);
            } else {
                g.cycles(2);
                c.r[a0].d[0] = panel;
                co_await g.invoke(fn::member_48_mode_0_1_bis_0014C6E0, 0x0038F380u);
            }
            c.r[v1].d[0] = g.read16(self + sprites_escala_unitaria_2::cantidad_elementos);
            index += 1;
            big += 464u;
            c.r[v1].d[0] = index < c.r[v1].sd[0] ? 1ull : 0ull;
            g.cycles(6);
            small += 64u;
            if (c.r[v1].d[0] == 0ull) {
                break;
            }
            co_await g.loop(0x0038F2C0u);
        }
        g.cycles(2);
        g.write32(self + sprites_escala_unitaria_2::profundidad_tope, width);
        co_await g.loop(0x0038F274u);
    } else {
        g.write32(self + sprites_escala_unitaria_2::profundidad_tope, width);
        g.cycles(1);
    }
    li(c, v1, f32(1.0f));
    g.write32(self + sprites_escala_unitaria_2::distancia_camara, height);
    g.write32(self + 64u, f32(1.0f));
    g.write32(self + 68u, 0u);
    g.write32(self + 76u, f32(1.0f));
    g.cycles(20);
    co_return c.r[v0].d[0];
}

// FUN_0038FAF0: maquina de estados de a0 en +0 (u16). Estado 0: nada. Estado 10: llama a text_window_show_line_00142380 (+84, 1),
// get_game_001363C0 y a la llamada virtual +372 de +60 y pasa a 20. Estado 20: si el bit 0 del byte +504 de +60 esta
// puesto pasa a 30. Estado 30: crea un objeto de 188 bytes (operator_new_00100590, construct_00258030 y tablas
// 0x4C9830/0x4C9838/0x4C9844/0x4C9880) que guarda en +64, lo inicia (menu_list_construct_00255B20 con +80, +92, +76 y +72 y
// llamadas virtuales +140 y +128 con 256 menos la mitad del valor devuelto, 10 mas el float de 0x46F2A8, 100 y
// 1), llama a menu_list_set_cursor_index_00138900 (+164, +86), get_game_001363C0 y set_state_2_then_methods_0025A0F0 y avanza. Estado 31: espera la llamada
// virtual +120 del objeto, copia su +180 a +88, lo libera (virtual +44 con 1), limpia +64 y pasa a 1000 si el
// byte +90 esta puesto o a 0 si no. Estado 1000: llamada virtual +376 de +60 y avanza. Estados 1000 y 1001:
// si la llamada virtual +364 de +60 da distinto de 0 llama a call_136980_if_set_then_136cf0_00136940.
Task story_scene_states_38faf0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = c.r[a0].w[0];
    const std::uint64_t whole = c.r[a0].d[0];
    li(c, v1, 1001u);
    c.r[a1].d[0] = g.read16(self);
    const std::uint64_t state = c.r[a1].d[0];
    g.cycles(8);
    if (state != 1001ull) {
        li(c, v1, 1000u);
        g.cycles(3);
        if (state != 1000ull) {
            li(c, v1, 31u);
            g.cycles(3);
            if (state == 31ull) {
                li(c, a0, g.read32(self + escena_historia_dialogo::menu_opciones));
                std::uint32_t target = g.read32(g.read32(c.r[a0].w[0] + 56u) + 120u);
                g.cycles(5);
                co_await g.invoke(target, 0x0038FCBCu);
                g.cycles(2);
                if (c.r[v0].d[0] == 0ull) {
                    g.cycles(5);
                    co_return c.r[v0].d[0];
                }
                li(c, v1, g.read32(self + escena_historia_dialogo::menu_opciones));
                c.r[v1].sd[0] = i16(g.read16(c.r[v1].w[0] + 180u));
                g.write16(self + 88u, u16(c.r[v1].w[0]));
                li(c, a0, g.read32(self + escena_historia_dialogo::menu_opciones));
                g.cycles(6);
                if (c.r[a0].d[0] != 0ull) {
                    target = g.read32(g.read32(c.r[a0].w[0] + 56u) + 44u);
                    g.cycles(4);
                    li(c, a1, 1u);
                    co_await g.invoke(target, 0x0038FCECu);
                    g.cycles(2);
                    g.write32(self + escena_historia_dialogo::menu_opciones, 0u);
                } else {
                    g.write32(self + escena_historia_dialogo::menu_opciones, 0u);
                    g.cycles(1);
                }
                c.r[v1].d[0] = g.read8(self + 90u);
                g.cycles(3);
                if (c.r[v1].d[0] == 0ull) {
                    co_await g.loop(0x0038FD00u);
                    g.cycles(2);
                    g.write16(self, 0u);
                    g.cycles(6);
                    co_return c.r[v0].d[0];
                }
                g.cycles(2);
                li(c, v1, 1000u);
                co_await g.loop(0x0038FCF8u);
                g.cycles(2);
                g.write16(self, 1000u);
                g.cycles(6);
                co_return c.r[v0].d[0];
            }
            li(c, a0, 30u);
            g.cycles(3);
            if (state != 30ull) {
                li(c, v1, 20u);
                g.cycles(3);
                if (state != 20ull) {
                    li(c, v1, 10u);
                    g.cycles(3);
                    if (state != 10ull) {
                        g.cycles(2);
                        if (state == 0ull) {
                            g.cycles(5);
                            co_return c.r[v0].d[0];
                        }
                        g.cycles(8);
                        co_return c.r[v0].d[0];
                    }
                    c.r[a1].d[0] = g.read16(self + escena_historia_dialogo::indice_texto_ventana);
                    li(c, a0, g.read32(self + escena_historia_dialogo::ventana));
                    g.cycles(4);
                    li(c, a2, 1u);
                    co_await g.invoke(fn::text_window_show_line_00142380, 0x0038FB6Cu);
                    g.cycles(2);
                    co_await g.invoke(fn::get_game_001363C0, 0x0038FB74u);
                    li(c, a1, g.read32(c.r[v0].w[0] + juego::camara_principal));
                    g.cycles(3);
                    if (c.r[a1].d[0] != 0ull) {
                        li(c, a1, c.r[a1].w[0] + camara::gestor_tareas);
                        g.cycles(1);
                    }
                    li(c, a0, g.read32(self + escena_historia_dialogo::ventana));
                    const std::uint32_t target = g.read32(g.read32(c.r[a0].w[0] + ventana_de_dialogo::tabla_virtual) + 372u);
                    g.cycles(5);
                    co_await g.invoke(target, 0x0038FB98u);
                    li(c, v1, 20u);
                    g.cycles(3);
                    g.write16(self, 20u);
                    g.cycles(6);
                    co_return c.r[v0].d[0];
                }
                li(c, v1, g.read32(self + escena_historia_dialogo::ventana));
                c.r[v1].d[0] = (g.read8(c.r[v1].w[0] + ventana_de_dialogo::banderas_principales) & 1ull) != 0ull ? 1ull : 0ull;
                g.cycles(6);
                if (c.r[v1].d[0] == 0ull) {
                    g.cycles(5);
                    co_return c.r[v0].d[0];
                }
                g.cycles(2);
                g.write16(self, 30u);
                g.cycles(6);
                co_return c.r[v0].d[0];
            }
            // Estado 30.
            g.cycles(2);
            li(c, a0, 188u);
            co_await g.invoke(fn::operator_new_00100590, 0x0038FBCCu);
            g.cycles(2);
            const std::uint64_t object = c.r[v0].d[0];
            const std::uint32_t obj = c.r[v0].w[0];
            if (object != 0ull) {
                g.cycles(2);
                c.r[a0].d[0] = object;
                co_await g.invoke(fn::construct_00258030, 0x0038FD5Cu);
                li(c, v1, 0x004C9830u);
                li(c, v0, dato::tv_tarea_hija_menu_historia);
                g.write32(obj + 56u, 0x004C9830u);
                g.write32(obj + 20u, dato::tv_tarea_hija_menu_historia);
                li(c, v1, dato::tv_tarea_panel_historia);
                li(c, v0, dato::tv_menu_lista_de_sprites);
                g.write32(obj + 36u, dato::tv_tarea_panel_historia);
                g.cycles(13);
                g.write32(obj + 72u, dato::tv_menu_lista_de_sprites);
                co_await g.loop(0x0038FBD4u);
            }
            g.write32(self + escena_historia_dialogo::menu_opciones, obj);
            li(c, a2, 2u);
            c.r[a3].sd[0] = i16(g.read16(self + 92u));
            li(c, a0, g.read32(self + escena_historia_dialogo::menu_opciones));
            li(c, a1, g.read32(self + escena_historia_dialogo::textos_opciones));
            c.r[t1].d[0] = g.read16(self + 76u);
            li(c, t2, g.read32(self + 72u));
            g.cycles(9);
            li(c, t0, 1u);
            co_await g.invoke(fn::menu_list_construct_00255B20, 0x0038FBF8u);
            li(c, a0, g.read32(self + escena_historia_dialogo::menu_opciones));
            std::uint32_t target = g.read32(g.read32(c.r[a0].w[0] + 56u) + 140u);
            g.cycles(5);
            co_await g.invoke(target, 0x0038FC0Cu);
            const std::uint32_t value = g.read32(c.r[v0].w[0]);
            const std::uint32_t sp0 = c.r[sp].w[0];
            li(c, a0, f32(100.0f));
            li(c, v1, f32(1.0f));
            g.write32(sp0 + 52u, f32(100.0f));
            g.write32(sp0 + 60u, f32(1.0f));
            const std::uint32_t half = fp::ee::div(c.fcr31, value, 0x40000000u);
            const std::uint32_t left = fp::ee::sub(c.fcr31, 0x43800000u, half);
            li(c, v0, 0x00470000u);
            c.f[0] = g.read32(dato::profundidad_base_menos_cien);
            g.write32(sp0 + 48u, left);
            c.f[0] = fp::ee::add(c.fcr31, 0x41200000u, c.f[0]);
            g.write32(sp0 + 56u, c.f[0]);
            li(c, a0, g.read32(self + escena_historia_dialogo::menu_opciones));
            target = g.read32(g.read32(c.r[a0].w[0] + 56u) + 128u);
            g.cycles(23);
            li(c, a1, sp0 + 48u);
            co_await g.invoke(target, 0x0038FC68u);
            li(c, v0, g.read32(self + escena_historia_dialogo::menu_opciones));
            c.r[a1].d[0] = g.read16(self + escena_historia_dialogo::opcion_inicial);
            g.cycles(4);
            li(c, a0, c.r[v0].w[0] + 164u);
            co_await g.invoke(fn::menu_list_set_cursor_index_00138900, 0x0038FC78u);
            g.cycles(2);
            co_await g.invoke(fn::get_game_001363C0, 0x0038FC80u);
            li(c, a1, g.read32(c.r[v0].w[0] + juego::camara_principal));
            g.cycles(3);
            if (c.r[a1].d[0] != 0ull) {
                li(c, a1, c.r[a1].w[0] + camara::gestor_tareas);
                g.cycles(1);
            }
            g.cycles(2);
            li(c, a0, g.read32(self + escena_historia_dialogo::menu_opciones));
            co_await g.invoke(fn::set_state_2_then_methods_0025A0F0, 0x0038FC98u);
            li(c, v1, g.read16(self) + 1u);
            g.cycles(4);
            g.write16(self, u16(c.r[v1].w[0]));
            g.cycles(6);
            co_return c.r[v0].d[0];
        }
        // Estado 1000.
        li(c, a0, g.read32(self + escena_historia_dialogo::ventana));
        const std::uint32_t target = g.read32(g.read32(c.r[a0].w[0] + ventana_de_dialogo::tabla_virtual) + 376u);
        g.cycles(5);
        co_await g.invoke(target, 0x0038FD1Cu);
        li(c, v0, g.read16(self) + 1u);
        g.write16(self, u16(c.r[v0].w[0]));
        g.cycles(3);
    }
    // Estados 1000 y 1001.
    li(c, a0, g.read32(self + escena_historia_dialogo::ventana));
    const std::uint32_t target = g.read32(g.read32(c.r[a0].w[0] + ventana_de_dialogo::tabla_virtual) + 364u);
    g.cycles(5);
    co_await g.invoke(target, 0x0038FD3Cu);
    g.cycles(2);
    if (c.r[v0].d[0] == 0ull) {
        g.cycles(5);
        co_return c.r[v0].d[0];
    }
    g.cycles(2);
    c.r[a0].d[0] = whole;
    co_await g.invoke(fn::call_136980_if_set_then_136cf0_00136940, 0x0038FD4Cu);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// story_map_create_menu_00350B50 (story_map_create_menu): arma el menu del mapa del modo historia en a0 con el modo a1. Con modo
// menor a 3 y sin decorado (+156) lo crea (24 bytes, construct_zeroed_loader_with_vtable_002242F0), lo carga con entries_dispatch_002240F0 desde el paquete
// +88 y la textura +140, y en el modo 1 llama a create_camera_00350EA0 con (16, 16, 4096, 1.0) y deja la camara +152 en
// escala 0 (set_float_at_12_0015F010) y llamada virtual +36. Luego crea el objeto de 188 bytes (construct_00258030 y las tablas de
// 0x4C9830), lo guarda en +104, cuenta los renglones con build_texts_00351250 y los arma con menu_list_construct_00255B20. En el modo 0
// activa +164 (menu_list_set_cursor_index_00138900); en otro distinto de 3 marca no_cancela. Copia un byte por renglon desde +192 a
// habilitadas (de a 8 y el resto de a 1), aplica el rectangulo (0, 80, 100, 1.0) con la virtual +128, activa la
// pieza de get_word_108_112_by_mode_0025A180 con center_window_horizontally_0025C320, limpia paso_mapa y avanza paso.
Task story_map_create_menu_00350B50(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t sp0 = c.r[sp].w[0];
    const std::uint64_t mode = c.r[a1].d[0];
    const std::uint64_t self64 = c.r[a0].d[0];
    const std::uint32_t self = c.r[a0].w[0];
    std::uint64_t made = 0ull;
    g.cycles(9);
    if (i64(mode) < 3ll) {
        li(c, v0, g.read32(self + modo_historia::decorado_mapa));
        g.cycles(3);
        if (c.r[v0].d[0] == 0ull) {
            g.cycles(2);
            li(c, a0, 24u);
            co_await g.invoke(fn::operator_new_00100590, 0x00350B88u);
            g.cycles(2);
            made = c.r[v0].d[0];
            if (made != 0ull) {
                g.cycles(2);
                c.r[a0].d[0] = made;
                co_await g.invoke(fn::construct_zeroed_loader_with_vtable_002242F0, 0x00350B98u);
            }
            g.write32(self + modo_historia::decorado_mapa, u32(made));
            li(c, a3, c.r[gp].w[0] - 29944u);
            li(c, v0, g.read32(self + modo_historia::archivos_mapa));
            li(c, t0, c.r[gp].w[0] - 29940u);
            li(c, a0, g.read32(self + modo_historia::decorado_mapa));
            c.r[t1].d[0] = 0ull;
            li(c, a2, g.read32(self + modo_historia::textura_mapa));
            li(c, v1, g.read32(c.r[v0].w[0] + 20u));
            li(c, v0, g.read32(c.r[v0].w[0] + 24u));
            li(c, v1, g.read32(c.r[v1].w[0] + 4u));
            g.cycles(12);
            li(c, a1, c.r[v0].w[0] + c.r[v1].w[0]);
            co_await g.invoke(fn::entries_dispatch_002240F0, 0x00350BC8u);
            li(c, a1, 1u);
            g.cycles(3);
            if (mode == 1ull) {
                li(c, v0, f32(4096.0f));
                li(c, v1, f32(16.0f));
                g.write32(sp0 + 88u, f32(4096.0f));
                c.r[a0].d[0] = self64;
                li(c, v0, f32(1.0f));
                g.write32(sp0 + 80u, f32(16.0f));
                g.write32(sp0 + 92u, f32(1.0f));
                li(c, a2, sp0 + 80u);
                g.cycles(10);
                g.write32(sp0 + 84u, f32(16.0f));
                co_await g.invoke(fn::create_camera_00350EA0, 0x00350BFCu);
                li(c, v0, g.read32(self + modo_historia::camara_mapa));
                c.f[12] = 0u;
                g.cycles(4);
                li(c, a0, c.r[v0].w[0] + 192u);
                co_await g.invoke(fn::set_float_at_12_0015F010, 0x00350C0Cu);
                li(c, a0, g.read32(self + modo_historia::camara_mapa));
                const std::uint32_t target = g.read32(g.read32(c.r[a0].w[0] + sprite_compuesto::tabla_virtual) + 36u);
                g.cycles(5);
                co_await g.invoke(target, 0x00350C20u);
            }
        }
    }
    g.cycles(2);
    li(c, a0, 188u);
    co_await g.invoke(fn::operator_new_00100590, 0x00350C28u);
    g.cycles(2);
    std::uint64_t menu = c.r[v0].d[0];
    if (menu != 0ull) {
        const std::uint32_t obj = u32(menu);
        g.cycles(2);
        c.r[a0].d[0] = menu;
        co_await g.invoke(fn::construct_00258030, 0x00350E30u);
        li(c, v1, dato::tv_tarea_panel_historia);
        li(c, v0, dato::tv_menu_lista_de_sprites);
        g.write32(obj + 56u, 0x004C9830u);
        g.write32(obj + 20u, dato::tv_tarea_hija_menu_historia);
        g.write32(obj + 36u, dato::tv_tarea_panel_historia);
        g.cycles(13);
        g.write32(obj + 72u, dato::tv_menu_lista_de_sprites);
        co_await g.loop(0x00350C30u);
    }
    c.r[a0].d[0] = self64;
    g.cycles(3);
    g.write32(self + modo_historia::menu_mapa, u32(menu));
    co_await g.invoke(fn::build_texts_00351250, 0x00350C3Cu);
    li(c, a0, g.read32(self + modo_historia::menu_mapa));
    const std::uint64_t rows = c.r[v0].d[0];
    const std::int64_t count = i64(rows);
    c.r[t1].d[0] = rows & 65535ull;
    li(c, a1, self + modo_historia::filas_menu);
    li(c, a2, 2u);
    c.r[a3].d[0] = 0ull;
    li(c, t0, 1u);
    g.cycles(9);
    c.r[t2].d[0] = 0ull;
    co_await g.invoke(fn::menu_list_construct_00255B20, 0x00350C60u);
    g.cycles(2);
    if (mode == 0ull) {
        li(c, v0, g.read32(self + modo_historia::menu_mapa));
        li(c, a1, 1u);
        g.cycles(4);
        li(c, a0, c.r[v0].w[0] + lista_menu::total_filas);
        co_await g.invoke(fn::menu_list_set_cursor_index_00138900, 0x00350E74u);
        g.cycles(2);
        co_await g.loop(0x00350C84u);
    } else {
        li(c, v0, 3u);
        g.cycles(3);
        if (mode != 3ull) {
            li(c, v0, g.read32(self + modo_historia::menu_mapa));
            li(c, v1, 1u);
            g.write8(c.r[v0].w[0] + lista_menu::no_cancela, 1u);
            g.cycles(3);
        }
        g.cycles(1);
    }
    g.cycles(2);
    c.r[a0].d[0] = 0ull;
    if (0ll < count) {
        g.cycles(3);
        li(c, v1, u32(rows) - 8u);
        if (!(count < 9ll)) {
            g.cycles(3);
            c.r[v0].d[0] = 0ull;
            if (!(count < 0ll)) {
                g.cycles(5);
                if (count < 0x7FFFFFFFll) {
                    c.r[v0].d[0] = 1ull;
                    g.cycles(1);
                }
            }
            g.cycles(2);
            if (c.r[v0].d[0] != 0ull) {
                // Copia de a 8 renglones.
                for (;;) {
                    const std::uint32_t i = c.r[a0].w[0];
                    const std::uint32_t src = self + i + 192u;
                    std::uint32_t b[8] = {};
                    for (std::uint32_t k = 0u; k < 8u; ++k) {
                        b[k] = g.read8(src + k);
                        const std::uint32_t list = g.read32(g.read32(self + modo_historia::menu_mapa) + lista_menu::habilitadas);
                        g.write8(list + i + k, u8(b[k]));
                        if (k == 7u) {
                            li(c, v0, list + i + 7u);
                        }
                    }
                    li(c, t3, b[4]);
                    li(c, t2, b[5]);
                    li(c, t1, b[6]);
                    li(c, t0, i + 6u);
                    li(c, a2, i + 7u);
                    li(c, a3, b[7]);
                    li(c, a0, i + 8u);
                    c.r[a1].d[0] = c.r[a0].sd[0] < c.r[v1].sd[0] ? 1ull : 0ull;
                    g.cycles(51);
                    if (c.r[a1].d[0] == 0ull) {
                        break;
                    }
                    co_await g.loop(0x00350CC4u);
                }
            }
        }
        g.cycles(3);
        if (c.r[a0].sd[0] < count) {
            // Resto de a 1 renglon.
            for (;;) {
                li(c, a1, g.read32(self + modo_historia::menu_mapa));
                c.r[v1].d[0] = g.read8(self + c.r[a0].w[0] + 192u);
                li(c, v0, g.read32(c.r[a1].w[0] + lista_menu::habilitadas) + c.r[a0].w[0]);
                g.write8(c.r[v0].w[0], u8(c.r[v1].w[0]));
                li(c, a0, c.r[a0].w[0] + 1u);
                c.r[v0].d[0] = c.r[a0].sd[0] < count ? 1ull : 0ull;
                g.cycles(10);
                if (c.r[v0].d[0] == 0ull) {
                    break;
                }
                co_await g.loop(0x00350D9Cu);
            }
            g.cycles(1);
        }
    }
    li(c, v1, f32(100.0f));
    li(c, v0, f32(1.0f));
    g.write32(sp0 + 68u, f32(80.0f));
    g.write32(sp0 + 64u, 0u);
    g.write32(sp0 + 72u, f32(100.0f));
    g.write32(sp0 + 76u, f32(1.0f));
    li(c, a0, g.read32(self + modo_historia::menu_mapa));
    const std::uint32_t rect = g.read32(g.read32(c.r[a0].w[0] + lista_menu::tabla_virtual) + 128u);
    g.cycles(12);
    li(c, a1, sp0 + 64u);
    co_await g.invoke(rect, 0x00350DF8u);
    g.cycles(2);
    li(c, a0, g.read32(self + modo_historia::menu_mapa));
    co_await g.invoke(fn::get_word_108_112_by_mode_0025A180, 0x00350E00u);
    c.r[a0].d[0] = c.r[v0].d[0];
    g.cycles(3);
    if (c.r[a0].d[0] != 0ull) {
        g.cycles(2);
        co_await g.invoke(fn::center_window_horizontally_0025C320, 0x00350E14u);
    }
    g.write16(self + modo_historia::paso_mapa, paso_salida_mapa::inicia_salida);
    li(c, v1, g.read16(self + modo_historia::paso) + 1u);
    g.cycles(5);
    g.write16(self + modo_historia::paso, u16(c.r[v1].w[0]));
    g.cycles(6);
    co_return c.r[v0].d[0];
}

Task story_ring_layout_38b000(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = c.r[a0].w[0];
    const std::uint32_t sp0 = c.r[sp].w[0];
    g.write16(self + 164u, u16(c.r[a2].w[0]));
    g.write32(self + 160u, c.f[12]);
    g.write32(self + 64u, c.f[13]);
    g.write32(self + 68u, 0u);
    g.write16(self + 76u, u16(c.r[a1].w[0]));
    c.r[v0].d[0] = g.read16(self + 76u);
    g.write16(self + 78u, u16(c.r[v0].w[0]));
    const std::uint64_t count = g.read16(self + 78u);
    // 112 bytes por elemento: (n*8 - n)*16.
    li(c, v0, u32(count) * 112u);
    g.cycles(25);
    li(c, a0, c.r[v0].w[0] + 16u);
    co_await g.invoke(fn::operator_new_array_00100480, 0x0038B064u);
    g.cycles(2);
    std::uint64_t items = c.r[v0].d[0];
    if (items != 0ull) {
        li(c, a1, 0x0038B4B0u);
        li(c, a2, 0x0038B410u);
        c.r[t0].d[0] = count;
        c.r[a0].d[0] = items;
        g.cycles(9);
        li(c, a3, 112u);
        co_await g.invoke(fn::construct_new_array_001022A0, 0x0038B250u);
        g.cycles(2);
        items = c.r[v0].d[0];
        co_await g.loop(0x0038B06Cu);
    }
    g.write32(self + 60u, u32(items));
    li(c, v0, f32(1.0f));
    g.write32(self + 72u, f32(1.0f));
    const std::uint64_t mirrored = g.read16(self + 164u);
    g.cycles(6);
    // Paso angular: 2*pi / +76 * +78, negativo si +164 no es cero.
    // lhu: el valor nunca es negativo, la rama de correccion sin signo no se toma.
    c.r[v0].d[0] = g.read16(self + 78u);
    li(c, v1, 0x40C90FDBu);
    const std::uint32_t two_pi = 0x40C90FDBu;
    g.cycles(6);
    c.f[0] = c.r[v0].w[0];
    g.cycles(3);
    const std::uint32_t k2 = fp::cvt_s_w(c.f[0]);
    c.r[v0].d[0] = g.read16(self + 76u);
    g.cycles(3);
    c.f[0] = c.r[v0].w[0];
    g.cycles(3);
    std::uint32_t k1 = fp::cvt_s_w(c.f[0]);
    li(c, v0, 0x40C90FDBu);
    c.f[0] = f32(6.2831855f);
    c.f[0] = fp::ee::div(c.fcr31, c.f[0], k1);
    c.f[0] = fp::ee::mul(c.fcr31, k2, c.f[0]);
    if (mirrored != 0ull) {
        c.f[0] ^= fp::kSign;
    }
    g.write32(self + 96u, c.f[0]);
    g.write32(self + 100u, 0u);
    g.write32(self + 104u, 0u);
    g.cycles(10);
    li(c, v0, f32(1.0f));
    li(c, a0, sp0 + 112u);
    g.write32(sp0 + 124u, f32(1.0f));
    g.write32(sp0 + 112u, 0u);
    g.write32(sp0 + 116u, 0u);
    g.cycles(7);
    g.write32(sp0 + 120u, 0u);
    co_await g.invoke(fn::get_float_at_0_00194890, 0x0038B1D8u);
    const std::uint32_t k22 = c.f[0];
    g.cycles(3);
    li(c, a0, sp0 + 112u);
    co_await g.invoke(fn::get_float_at_4_00194880, 0x0038B1E4u);
    const std::uint32_t k21 = c.f[0];
    g.cycles(3);
    li(c, a0, sp0 + 112u);
    co_await g.invoke(fn::get_float_at_8_00194870, 0x0038B1F0u);
    li(c, v0, f32(180.0f));
    li(c, a0, self + 80u);
    c.f[15] = f32(180.0f);
    c.f[12] = k22;
    c.f[13] = k21;
    g.cycles(7);
    c.f[14] = c.f[0];
    co_await g.invoke(fn::set_axes_00194720, 0x0038B20Cu);
    li(c, v1, 2u);
    g.write16(self + 82u, 2u);
    c.r[v1].d[0] = g.read16(self + 78u);
    c.r[v1].d[0] = 0 < c.r[v1].sd[0] ? 1ull : 0ull;
    g.cycles(6);
    if (c.r[v1].d[0] == 0ull) {
        g.cycles(13);
        co_return c.r[v0].d[0];
    }
    std::int64_t index = 0;
    std::uint32_t offset = 0u;
    g.cycles(1);
    for (;;) {
        li(c, v1, g.read32(self + 60u));
        li(c, v0, f32(800.0f));
        c.f[12] = f32(800.0f);
        li(c, a1, 24u);
        c.r[a2].d[0] = 0ull;
        li(c, v0, f32(500.0f));
        c.f[13] = f32(500.0f);
        const std::uint32_t item = c.r[v1].w[0] + offset;
        g.cycles(10);
        c.r[a0].d[0] = word(item);
        co_await g.invoke(fn::story_slots_build_0038F0B0, 0x0038B284u);
        // Angulo en gp-29512 llevado a [-pi, pi] con forward_to_fmodf_0011D2A0 (modulo 2*pi).
        c.f[12] = g.read32(c.r[gp].w[0] - 29512u);
        li(c, v0, 0x40490FDBu);
        k1 = 0x40490FDBu;
        fpu_compare(c, fp::key(c.f[12]) <= fp::key(k1));
        g.cycles(8);
        if ((c.fcr31 & kFpuCondition) == 0) {
            c.f[12] = fp::ee::add(c.fcr31, k1, c.f[12]);
            g.cycles(3);
            c.f[13] = two_pi;
            co_await g.invoke(fn::forward_to_fmodf_0011D2A0, 0x0038B360u);
            li(c, v0, 0x40490FDBu);
            k1 = 0x40490FDBu;
            g.cycles(5);
            c.f[12] = fp::ee::sub(c.fcr31, c.f[0], k1);
            co_await g.loop(0x0038B2C0u);
        } else {
            li(c, v0, 0xC0490FDBu);
            c.f[0] = f32(-3.1415927f);
            fpu_compare(c, fp::key(c.f[12]) < fp::key(c.f[0]));
            g.cycles(7);
            if ((c.fcr31 & kFpuCondition) != 0) {
                c.f[12] = fp::ee::sub(c.fcr31, c.f[12], k1);
                g.cycles(3);
                c.f[13] = two_pi;
                co_await g.invoke(fn::forward_to_fmodf_0011D2A0, 0x0038B384u);
                li(c, v0, 0x40490FDBu);
                k1 = 0x40490FDBu;
                g.cycles(5);
                c.f[12] = fp::ee::add(c.fcr31, k1, c.f[0]);
                co_await g.loop(0x0038B2C0u);
            }
        }
        const std::uint32_t first_fn = g.read32(g.read32(item + 100u) + 12u);
        g.cycles(4);
        li(c, a0, item + 96u);
        co_await g.invoke(first_fn, 0x0038B2D0u);
        li(c, v0, 1u);
        g.write8(item + 104u, 1u);
        c.f[0] = g.read32(self + 72u);
        li(c, v0, 0x40490FDBu);
        k1 = 0x40490FDBu;
        g.write32(item + 68u, c.f[0]);
        c.f[0] = g.read32(self + 72u);
        g.write32(item + 64u, c.f[0]);
        // Segundo angulo (gp-29508) con el mismo ajuste a [-pi, pi].
        c.f[12] = g.read32(c.r[gp].w[0] - 29508u);
        fpu_compare(c, fp::key(c.f[12]) <= fp::key(k1));
        g.cycles(14);
        const std::uint32_t sub = item + 96u;
        if ((c.fcr31 & kFpuCondition) == 0) {
            c.f[12] = fp::ee::add(c.fcr31, k1, c.f[12]);
            g.cycles(3);
            c.f[13] = two_pi;
            co_await g.invoke(fn::forward_to_fmodf_0011D2A0, 0x0038B3A4u);
            li(c, v0, 0x40490FDBu);
            k1 = 0x40490FDBu;
            g.cycles(5);
            c.f[12] = fp::ee::sub(c.fcr31, c.f[0], k1);
            co_await g.loop(0x0038B328u);
        } else {
            li(c, v0, 0xC0490FDBu);
            c.f[0] = f32(-3.1415927f);
            fpu_compare(c, fp::key(c.f[12]) < fp::key(c.f[0]));
            g.cycles(7);
            if ((c.fcr31 & kFpuCondition) != 0) {
                c.f[12] = fp::ee::sub(c.fcr31, c.f[12], k1);
                g.cycles(3);
                c.f[13] = two_pi;
                co_await g.invoke(fn::forward_to_fmodf_0011D2A0, 0x0038B3C4u);
                li(c, v0, 0x40490FDBu);
                k1 = 0x40490FDBu;
                g.cycles(5);
                c.f[12] = fp::ee::add(c.fcr31, k1, c.f[0]);
                co_await g.loop(0x0038B328u);
            } else {
                g.cycles(1);
            }
        }
        const std::uint32_t second_fn = g.read32(g.read32(sub + 4u) + 12u);
        g.cycles(4);
        c.r[a0].d[0] = word(sub);
        co_await g.invoke(second_fn, 0x0038B338u);
        c.r[v1].d[0] = g.read16(self + 78u);
        index += 1;
        c.r[v1].d[0] = index < c.r[v1].sd[0] ? 1ull : 0ull;
        g.cycles(5);
        offset += 112u;
        if (c.r[v1].d[0] == 0ull) {
            break;
        }
        co_await g.loop(0x0038B25Cu);
    }
    g.cycles(2);
    co_await g.loop(0x0038B224u);
    g.cycles(13);
    co_return c.r[v0].d[0];
}

// FUN_003AA5E0: +60 = 0; reserva 48 bytes (operator_new_array_00100480) en +148. Con la tabla que da resource_entry_address_00379B50
// llena 10 palabras de +148: segun el bit del slot en el global (+84+24), el indice actual (+112) y el umbral (+96)
// elige la media palabra +6, +4, +2 o +0 de la entrada de 18 bytes en 0x0047F420. Deja 10 en +164, cierra la lista
// con la entrada +186 y un cero, crea el menu de 188 bytes (construct_00258030) en +144 y lo configura por sus metodos.
Task story_slot_menu_build_3aa5e0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = c.r[a0].w[0];
    const std::uint64_t arg1 = c.r[a1].d[0];
    const std::uint32_t frame = c.r[sp].w[0];
    g.write32(self + menu_con_descripcion::progreso_apertura, 0u);
    g.cycles(10);
    co_await g.invoke(fn::operator_new_array_00100480, 0x003AA608u, 48u);
    g.write32(self + menu_con_descripcion::textos_opciones, c.r[v0].w[0]);
    li(c, v0, g.read32(c.r[gp].w[0] - gp_::puntero_estado_mapa_historia));
    g.cycles(4);
    co_await g.invoke(fn::resource_entry_address_00379B50, 0x003AA618u, g.read32(c.r[v0].w[0] + escena_historia::tarea_unidades));
    const std::uint32_t table = c.r[v0].w[0];
    li(c, a0, dato::tabla_costos_entradas_historia);
    li(c, v1, table);
    c.r[t0].d[0] = 0ull;
    c.r[a3].d[0] = 0ull;
    li(c, a1, 1u);
    g.cycles(7);
    for (;;) {
        li(c, t3, g.read32(c.r[gp].w[0] - gp_::puntero_estado_mapa_historia) + 84u);
        c.r[a2].d[0] = c.r[t0].d[0] & 65535ull;
        li(c, t2, c.r[t3].w[0] + (c.r[a2].w[0] >> 3));
        c.r[t2].d[0] = g.read8(c.r[t2].w[0] + 24u);
        g.cycles(8);
        // andi 0xFFFF: el indice nunca es negativo, la correccion del resto no se ejecuta.
        c.r[t1].d[0] = c.r[a2].d[0] & 7ull;
        li(c, t1, c.r[a1].w[0] << (c.r[t1].w[0] & 31u));
        c.r[t1].d[0] = (c.r[t2].d[0] & c.r[t1].d[0]) != 0ull ? 1ull : 0ull;
        g.cycles(5);
        std::uint32_t field = 0u;
        bool take_loop = false;
        if (c.r[t1].d[0] == 0ull) {
            field = 6u;
            take_loop = true;
        } else {
            c.r[t1].sd[0] = i16(g.read16(c.r[t3].w[0] + 28u));
            g.cycles(3);
            if (c.r[t0].d[0] == c.r[t1].d[0]) {
                field = 4u;
                take_loop = true;
            }
        }
        const std::uint32_t entry = c.r[a0].w[0] + c.r[a2].w[0] * 18u;
        if (take_loop) {
            li(c, t1, g.read32(self + menu_con_descripcion::textos_opciones));
            c.r[t2].d[0] = g.read16(entry + field);
            li(c, a2, c.r[t1].w[0] + c.r[a3].w[0]);
            li(c, t1, c.r[v1].w[0] + (c.r[t2].w[0] << 1));
            c.r[t1].d[0] = g.read16(c.r[t1].w[0] + 2u);
            li(c, t1, c.r[v1].w[0] + (c.r[t1].w[0] << 1));
            g.cycles(14);
            g.write32(c.r[a2].w[0], c.r[t1].w[0]);
            co_await g.loop(0x003AA6F0u);
        } else {
            li(c, t1, g.read32(c.r[t3].w[0] + 12u));
            li(c, t2, entry);
            c.r[a2].d[0] = g.read16(entry + 8u);
            const bool below = c.r[t1].d[0] < c.r[a2].d[0];
            g.cycles(9);
            c.r[t1].d[0] = g.read16(entry + (below ? 2u : 0u));
            li(c, a2, g.read32(self + menu_con_descripcion::textos_opciones) + c.r[a3].w[0]);
            li(c, t1, c.r[v1].w[0] + (c.r[t1].w[0] << 1));
            c.r[t1].d[0] = g.read16(c.r[t1].w[0] + 2u);
            li(c, t1, c.r[v1].w[0] + (c.r[t1].w[0] << 1));
            g.write32(c.r[a2].w[0], c.r[t1].w[0]);
            g.cycles(below ? 10 : 9);
        }
        li(c, t0, c.r[t0].w[0] + 1u);
        c.r[a2].d[0] = c.r[t0].sd[0] < 10ll ? 1ull : 0ull;
        g.cycles(4);
        li(c, a3, c.r[a3].w[0] + 4u);
        if (c.r[a2].d[0] == 0ull) {
            break;
        }
        co_await g.loop(0x003AA634u);
    }
    li(c, t1, table);
    g.write16(self + menu_con_descripcion::indice_opcion_salir, u16(c.r[t0].w[0]));
    li(c, v0, c.r[t0].w[0] + 1u);
    c.r[a3].d[0] = g.read16(c.r[t1].w[0] + 186u);
    li(c, v1, c.r[v0].w[0] << 2);
    li(c, a1, g.read32(self + menu_con_descripcion::textos_opciones));
    li(c, a2, c.r[t0].w[0] << 2);
    li(c, a0, 188u);
    li(c, v0, c.r[a3].w[0] << 1);
    li(c, a3, c.r[t1].w[0] + c.r[v0].w[0]);
    li(c, v0, c.r[a1].w[0] + c.r[a2].w[0]);
    g.write32(c.r[v0].w[0], c.r[a3].w[0]);
    li(c, v0, g.read32(self + menu_con_descripcion::textos_opciones) + c.r[v1].w[0]);
    g.cycles(17);
    g.write32(c.r[v0].w[0], 0u);
    co_await g.invoke(fn::operator_new_00100590, 0x003AA744u);
    g.cycles(2);
    std::uint64_t menu = c.r[v0].d[0];
    if (menu != 0ull) {
        g.cycles(2);
        co_await g.invoke(fn::construct_00258030, 0x003AA910u, menu);
        const std::uint32_t m = u32(menu);
        g.write32(m + 56u, 0x004D0260u);
        g.write32(m + 20u, 0x004D0268u);
        g.write32(m + 36u, 0x004D0274u);
        li(c, v1, 0x004D0274u);
        li(c, v0, 0x004D02B0u);
        g.cycles(13);
        g.write32(m + 72u, 0x004D02B0u);
        co_await g.loop(0x003AA74Cu);
    }
    g.write32(self + menu_con_descripcion::lista_opciones, u32(menu));
    li(c, v0, g.read32(c.r[gp].w[0] - gp_::puntero_estado_mapa_historia));
    const std::uint64_t owner = word(g.read32(c.r[v0].w[0] + escena_historia::tarea_unidades));
    g.cycles(6);
    co_await g.invoke(fn::get_nested_offset_table_entry_00379C70, 0x003AA764u, owner, 46u);
    const std::uint64_t first = c.r[v0].d[0];
    g.cycles(3);
    co_await g.invoke(fn::get_child_60_word_144_00379B40, 0x003AA770u, owner);
    li(c, a0, g.read32(self + menu_con_descripcion::lista_opciones));
    li(c, a2, 1u);
    li(c, a3, g.read32(self + menu_con_descripcion::textos_opciones));
    c.r[a1].d[0] = arg1;
    c.r[t1].d[0] = first;
    c.r[t2].d[0] = c.r[v0].d[0];
    const std::uint32_t setup_fn = g.read32(g.read32(c.r[a0].w[0] + 56u) + 184u);
    g.cycles(10);
    c.r[t0].d[0] = 1ull;
    co_await g.invoke(setup_fn, 0x003AA798u);
    g.write32(frame + 80u, 0u);
    g.write32(frame + 84u, 0u);
    li(c, a0, g.read32(self + menu_con_descripcion::lista_opciones));
    const std::uint32_t pos_fn = g.read32(g.read32(c.r[a0].w[0] + 56u) + 144u);
    g.cycles(7);
    li(c, a1, frame + 80u);
    co_await g.invoke(pos_fn, 0x003AA7B4u);
    g.cycles(3);
    co_await g.invoke(fn::menu_list_position_scroll_indicator_00256A00, 0x003AA7C0u, g.read32(self + menu_con_descripcion::lista_opciones), 4u);
    li(c, a0, g.read32(self + menu_con_descripcion::lista_opciones));
    const std::uint32_t size_fn = g.read32(g.read32(c.r[a0].w[0] + 56u) + 140u);
    g.cycles(5);
    co_await g.invoke(size_fn, 0x003AA7D4u);
    c.f[0] = g.read32(c.r[v0].w[0] + 4u);
    li(c, v0, f32(288.0f));
    g.write32(frame + 72u, f32(288.0f));
    g.write32(frame + 76u, c.f[0]);
    li(c, a0, g.read32(self + menu_con_descripcion::lista_opciones));
    const std::uint32_t resize_fn = g.read32(g.read32(c.r[a0].w[0] + 56u) + 136u);
    g.cycles(9);
    li(c, a1, frame + 72u);
    co_await g.invoke(resize_fn, 0x003AA7F8u);
    li(c, v0, 0x00410000u);
    li(c, v1, f32(256.0f));
    c.f[0] = g.read32(dato::alto_fila_listas_menu);
    g.write32(frame + 64u, f32(256.0f));
    g.write32(frame + 68u, c.f[0]);
    g.cycles(8);
    co_await g.invoke(fn::copy_float_pair_to_child_152_00255CA0, 0x003AA818u, g.read32(self + menu_con_descripcion::lista_opciones), frame + 64u);
    li(c, v1, g.read32(self + menu_con_descripcion::lista_opciones));
    c.r[v0].d[0] = g.read16(c.r[v1].w[0] + 144u);
    g.cycles(5);
    c.r[a1].d[0] = 0ull;
    if (c.r[v0].sd[0] > 0ll) {
        // Cada item (528 bytes desde +140): borra el bit 0 y pone el bit 1 de +488, y +492 = 0.
        for (;;) {
            li(c, v0, g.read32(c.r[v1].w[0] + 140u));
            c.r[a0].d[0] = c.r[a1].d[0] & 65535ull;
            li(c, a1, c.r[a1].w[0] + 1u);
            li(c, a0, c.r[a0].w[0] * 528u);
            li(c, v1, c.r[v0].w[0] + c.r[a0].w[0]);
            c.r[v0].d[0] = g.read16(c.r[v1].w[0] + 488u) & 65534ull;
            g.write16(c.r[v1].w[0] + 488u, u16(c.r[v0].w[0]));
            li(c, v0, g.read32(g.read32(self + menu_con_descripcion::lista_opciones) + 140u));
            li(c, v1, c.r[v0].w[0] + c.r[a0].w[0]);
            c.r[v0].d[0] = g.read16(c.r[v1].w[0] + 488u) | 2ull;
            g.write16(c.r[v1].w[0] + 488u, u16(c.r[v0].w[0]));
            li(c, v0, g.read32(g.read32(self + menu_con_descripcion::lista_opciones) + 140u) + c.r[a0].w[0]);
            g.write32(c.r[v0].w[0] + 492u, 0u);
            li(c, v1, g.read32(self + menu_con_descripcion::lista_opciones));
            c.r[v0].d[0] = g.read16(c.r[v1].w[0] + 144u);
            c.r[v0].d[0] = c.r[a1].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
            g.cycles(25);
            if (c.r[v0].d[0] == 0ull) {
                break;
            }
            co_await g.loop(0x003AA82Cu);
        }
        g.cycles(2);
    } else {
        g.cycles(1);
    }
    g.write8(c.r[v1].w[0] + 163u, 0u);
    li(c, a1, 1u);
    g.write8(g.read32(self + menu_con_descripcion::lista_opciones) + 178u, 1u);
    li(c, v0, g.read32(self + menu_con_descripcion::lista_opciones));
    g.write8(c.r[v0].w[0] + 177u, 1u);
    g.cycles(7);
    co_await g.invoke(fn::set_child_flag_byte_and_copy_vec4_002569D0, 0x003AA964u, g.read32(self + menu_con_descripcion::lista_opciones));
    li(c, v0, g.read32(g.read32(c.r[gp].w[0] - gp_::puntero_estado_mapa_historia) + 68u));
    li(c, a1, g.read32(c.r[v0].w[0] + 68u));
    g.cycles(5);
    if (c.r[a1].d[0] != 0ull) {
        li(c, a1, c.r[a1].w[0] + 672u);
        g.cycles(1);
    }
    g.cycles(2);
    li(c, a0, g.read32(self + menu_con_descripcion::lista_opciones));
    co_await g.invoke(fn::set_state_2_then_methods_0025A0F0, 0x003AA984u);
    g.write8(self + 156u, 0u);
    g.write8(self + menu_con_descripcion::ventana_visible, 1u);
    li(c, v1, 0xFFFFFFFFu);
    g.write16(self + menu_con_descripcion::opcion_confirmada, 0xFFFFu);
    g.write16(self + menu_con_descripcion::resultado_menu, 0u);
    g.write8(self + 170u, 0u);
    g.cycles(13);
    co_return c.r[v0].d[0];
}

// FUN_0038A1C0: estado en la media palabra +0. 0: si el metodo +24 de +76 da 0 crea la imagen (+64, texture_construct_0014D5C0
// y call_0014cfd0_0014cd50_0014CFD0) y su panel (+68, sprite_construct_0014C240) centrado con return_float_512_003526A0/get_screen_height_448_float_00352690, pasa a 10. 20: +96 sube
// con paso/30 hasta 1.0 y pasa a 10. 30: baja hasta 0.0 y pasa a 1000. 1000: oculta (+44) y pasa a 1001. En 1000
// y 1001, cuando el metodo +24 del hijo +12 del panel da distinto de cero, libera +64, +68 y +72 y llama a call_136980_if_set_then_136cf0_00136940.
Task story_popup_states_38a1c0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = c.r[a0].w[0];
    const std::uint64_t self_arg = c.r[a0].d[0];
    li(c, v1, 1001u);
    c.r[a1].d[0] = g.read16(self);
    g.cycles(10);
    if (c.r[a1].d[0] != 1001ull) {
        li(c, a0, 1000u);
        g.cycles(3);
        if (c.r[a1].d[0] != 1000ull) {
            li(c, v1, 30u);
            g.cycles(3);
            if (c.r[a1].d[0] == 30ull) {
                // Estado 30: +96 -= paso / 30 (0x3D088889); al quedar bajo 0 lo fija en 0 y pasa a 1000.
                li(c, v0, 0x00510000u);
                li(c, v1, 0x3D088889u);
                std::uint32_t k1 = g.read32(self + aviso_emergente_historia::opacidad);
                const std::uint32_t k2 = g.read32(dato::paso_tiempo_combate);
                c.f[0] = 0u;
                const std::uint32_t k3 = 0x3D088889u;
                c.facc = fp::ee::add(c.fcr31, c.f[0], k1);
                k1 = fp::ee::msub(c.fcr31, c.facc, k3, k2);
                fpu_compare(c, fp::key(k1) < fp::key(c.f[0]));
                g.cycles(12);
                g.write32(self + aviso_emergente_historia::opacidad, k1);
                if ((c.fcr31 & kFpuCondition) != 0) {
                    g.write32(self + aviso_emergente_historia::opacidad, c.f[0]);
                    g.write16(self, 1000u);
                    g.cycles(2);
                }
                li(c, v0, g.read32(self + aviso_emergente_historia::sprite));
                c.f[12] = g.read32(self + aviso_emergente_historia::opacidad);
                g.cycles(4);
                co_await g.invoke(fn::set_float_at_12_0015F010, 0x0038A4C4u, c.r[v0].w[0] + 192u);
                li(c, a0, g.read32(self + aviso_emergente_historia::sprite));
                const std::uint32_t fn = g.read32(g.read32(c.r[a0].w[0] + sprite_compuesto::tabla_virtual) + 36u);
                g.cycles(5);
                co_await g.invoke(fn, 0x0038A4D8u);
                g.cycles(9);
                co_return c.r[v0].d[0];
            }
            li(c, v1, 20u);
            g.cycles(3);
            if (c.r[a1].d[0] == 20ull) {
                // Estado 20: +96 += paso / 30; al pasar 1.0 lo fija en 1.0 y pasa a 10.
                li(c, v0, 0x00510000u);
                li(c, v1, f32(1.0f));
                std::uint32_t k2 = g.read32(self + aviso_emergente_historia::opacidad);
                c.r[a0].d[0] = word(0x3D088889u);
                const std::uint32_t k3 = g.read32(dato::paso_tiempo_combate);
                std::uint32_t k1 = 0u;
                const std::uint32_t k4 = 0x3D088889u;
                c.f[0] = f32(1.0f);
                c.facc = fp::ee::add(c.fcr31, k1, k2);
                k1 = fp::ee::madd(c.fcr31, c.facc, k4, k3);
                fpu_compare(c, fp::key(k1) <= fp::key(c.f[0]));
                g.cycles(15);
                g.write32(self + aviso_emergente_historia::opacidad, k1);
                if ((c.fcr31 & kFpuCondition) == 0) {
                    g.write32(self + aviso_emergente_historia::opacidad, c.f[0]);
                    li(c, v0, 10u);
                    g.write16(self, 10u);
                    g.cycles(3);
                }
                li(c, v0, g.read32(self + aviso_emergente_historia::sprite));
                c.f[12] = g.read32(self + aviso_emergente_historia::opacidad);
                g.cycles(4);
                co_await g.invoke(fn::set_float_at_12_0015F010, 0x0038A460u, c.r[v0].w[0] + 192u);
                li(c, a0, g.read32(self + aviso_emergente_historia::sprite));
                const std::uint32_t fn = g.read32(g.read32(c.r[a0].w[0] + sprite_compuesto::tabla_virtual) + 36u);
                g.cycles(5);
                co_await g.invoke(fn, 0x0038A474u);
                g.cycles(9);
                co_return c.r[v0].d[0];
            }
            li(c, v1, 10u);
            g.cycles(3);
            if (c.r[a1].d[0] == 10ull) {
                g.cycles(7);
                co_return c.r[v0].d[0];
            }
            g.cycles(2);
            if (c.r[a1].d[0] != 0ull) {
                g.cycles(8);
                co_return c.r[v0].d[0];
            }
            // Estado 0: espera a que el cargador de +76 termine.
            std::uint32_t fn = g.read32(g.read32(self + aviso_emergente_historia::tabla_virtual_cargador) + 24u);
            g.cycles(4);
            co_await g.invoke(fn, 0x0038A238u, self + aviso_emergente_historia::cargador_archivo);
            g.cycles(2);
            if (c.r[v0].d[0] != 0ull) {
                g.cycles(7);
                co_return c.r[v0].d[0];
            }
            fn = g.read32(g.read32(self + aviso_emergente_historia::tabla_virtual_cargador) + 28u);
            g.cycles(4);
            co_await g.invoke(fn, 0x0038A250u, self + aviso_emergente_historia::cargador_archivo);
            g.cycles(2);
            co_await g.invoke(fn::operator_new_00100590, 0x0038A258u, 64u);
            g.cycles(2);
            std::uint64_t obj = c.r[v0].d[0];
            if (obj != 0ull) {
                g.cycles(2);
                co_await g.invoke(fn::texture_construct_0014D5C0, 0x0038A268u, obj);
            }
            g.write32(self + 64u, u32(obj));
            g.cycles(7);
            co_await g.invoke(fn::call_0014cfd0_0014cd50_0014CFD0, 0x0038A284u, g.read32(self + 64u), g.read32(self + aviso_emergente_historia::datos_textura),
                              g.read32(self + 60u), 0xFFFFFFFFu, 0u);
            li(c, a0, g.read32(self + 64u));
            // lhu: el valor nunca es negativo, la correccion sin signo no se ejecuta.
            c.r[v0].d[0] = g.read16(c.r[a0].w[0] + 52u);
            g.cycles(4);
            c.f[0] = c.r[v0].w[0];
            g.cycles(3);
            const std::uint32_t width = fp::cvt_s_w(c.f[0]);
            c.r[v0].d[0] = g.read16(c.r[a0].w[0] + 54u);
            g.cycles(3);
            c.f[0] = c.r[v0].w[0];
            g.cycles(3);
            const std::uint32_t height = fp::cvt_s_w(c.f[0]);
            g.cycles(2);
            co_await g.invoke(fn::operator_new_00100590, 0x0038A2F8u, 384u);
            g.cycles(2);
            obj = c.r[v0].d[0];
            if (obj != 0ull) {
                g.cycles(3);
                co_await g.invoke(fn::sprite_construct_0014C240, 0x0038A30Cu, obj, 1u);
            }
            g.write32(self + aviso_emergente_historia::sprite, u32(obj));
            li(c, a0, g.read32(self + aviso_emergente_historia::sprite));
            fn = g.read32(g.read32(c.r[a0].w[0] + sprite_compuesto::tabla_virtual) + 20u);
            g.cycles(6);
            co_await g.invoke(fn, 0x0038A324u);
            li(c, v1, g.read32(self + 64u));
            li(c, v0, g.read32(self + aviso_emergente_historia::sprite));
            g.cycles(4);
            g.write32(c.r[v0].w[0] + 160u, c.r[v1].w[0]);
            co_await g.invoke(fn::return_float_512_003526A0, 0x0038A334u);
            li(c, v1, f32(2.0f));
            li(c, v0, g.read32(self + aviso_emergente_historia::sprite));
            const std::uint32_t two = 0x40000000u;
            const std::uint32_t half = fp::ee::div(c.fcr31, c.f[0], two);
            c.f[0] = fp::ee::div(c.fcr31, width, two);
            c.f[0] = fp::ee::sub(c.fcr31, half, c.f[0]);
            g.cycles(10);
            g.write32(c.r[v0].w[0] + sprite_compuesto::posicion_x, c.f[0]);
            co_await g.invoke(fn::get_screen_height_448_float_00352690, 0x0038A35Cu);
            li(c, v0, g.read32(self + aviso_emergente_historia::sprite));
            c.f[0] = fp::ee::sub(c.fcr31, c.f[0], height);
            g.write32(c.r[v0].w[0] + sprite_compuesto::posicion_y, c.f[0]);
            c.f[12] = g.read32(self + aviso_emergente_historia::profundidad_sprite);
            g.cycles(6);
            co_await g.invoke(fn::sprite_set_depth_0014C5F0, 0x0038A374u, g.read32(self + aviso_emergente_historia::sprite));
            li(c, v1, g.read32(self + aviso_emergente_historia::sprite));
            li(c, v0, f32(1.0f));
            c.f[0] = f32(1.0f);
            const std::uint32_t width_m1 = fp::ee::sub(c.fcr31, width, c.f[0]);
            g.write32(c.r[v1].w[0] + 164u, width);
            c.f[0] = fp::ee::sub(c.fcr31, height, c.f[0]);
            g.write32(g.read32(self + aviso_emergente_historia::sprite) + 168u, height);
            g.write32(g.read32(self + aviso_emergente_historia::sprite) + 180u, width_m1);
            g.write32(g.read32(self + aviso_emergente_historia::sprite) + 184u, c.f[0]);
            g.write32(self + aviso_emergente_historia::opacidad, 0u);
            li(c, v0, g.read32(self + aviso_emergente_historia::sprite));
            c.f[12] = g.read32(self + aviso_emergente_historia::opacidad);
            g.cycles(18);
            co_await g.invoke(fn::set_float_at_12_0015F010, 0x0038A3BCu, c.r[v0].w[0] + 192u);
            li(c, a0, g.read32(self + aviso_emergente_historia::sprite));
            fn = g.read32(g.read32(c.r[a0].w[0] + sprite_compuesto::tabla_virtual) + 36u);
            g.cycles(5);
            co_await g.invoke(fn, 0x0038A3D0u);
            li(c, v0, g.read32(g.read32(c.r[gp].w[0] - gp_::puntero_estado_mapa_historia) + 68u));
            li(c, a1, g.read32(c.r[v0].w[0] + 68u));
            g.cycles(5);
            if (c.r[a1].d[0] != 0ull) {
                li(c, a1, c.r[a1].w[0] + 672u);
                g.cycles(1);
            }
            li(c, a0, g.read32(self + aviso_emergente_historia::sprite));
            fn = g.read32(g.read32(c.r[a0].w[0] + sprite_compuesto::tabla_virtual) + 112u);
            g.cycles(5);
            co_await g.invoke(fn, 0x0038A3FCu);
            li(c, v1, 10u);
            g.cycles(3);
            g.write16(self, 10u);
            g.cycles(7);
            co_return c.r[v0].d[0];
        }
        // Estado 1000: oculta el panel (+44) y pasa a 1001.
        li(c, a0, g.read32(self + aviso_emergente_historia::sprite));
        const std::uint32_t fn = g.read32(g.read32(c.r[a0].w[0] + sprite_compuesto::tabla_virtual) + 44u);
        g.cycles(5);
        co_await g.invoke(fn, 0x0038A4F4u);
        li(c, v0, g.read16(self) + 1u);
        g.write16(self, u16(c.r[v0].w[0]));
        g.cycles(3);
    }
    li(c, v0, g.read32(self + aviso_emergente_historia::sprite));
    li(c, a0, g.read32(c.r[v0].w[0] + sprite_compuesto::puntero_base_virtual));
    const std::uint32_t done_fn = g.read32(g.read32(c.r[a0].w[0] + 16u) + 24u);
    g.cycles(6);
    co_await g.invoke(done_fn, 0x0038A518u);
    g.cycles(2);
    if (c.r[v0].d[0] != 0ull) {
        g.write32(self + 60u, 0u);
        li(c, a0, g.read32(self + 64u));
        g.cycles(4);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t fn = g.read32(g.read32(c.r[a0].w[0] + 60u) + 8u);
            g.cycles(4);
            co_await g.invoke(fn, 0x0038A540u, c.r[a0].d[0], 1u);
        }
        g.write32(self + 64u, 0u);
        li(c, a0, g.read32(self + aviso_emergente_historia::sprite));
        g.cycles(4);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t fn = g.read32(g.read32(c.r[a0].w[0] + sprite_compuesto::tabla_virtual) + 8u);
            g.cycles(4);
            co_await g.invoke(fn, 0x0038A560u, c.r[a0].d[0], 1u);
        }
        g.write32(self + aviso_emergente_historia::sprite, 0u);
        g.cycles(3);
        co_await g.invoke(fn::operator_delete_array_00100380, 0x0038A56Cu, g.read32(self + aviso_emergente_historia::datos_textura));
        g.cycles(3);
        g.write32(self + aviso_emergente_historia::datos_textura, 0u);
        co_await g.invoke(fn::call_136980_if_set_then_136cf0_00136940, 0x0038A578u, self_arg);
    }
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_00333950: estado en la media palabra +60. 0: crea el menu de +116 (construct_003C30C0) con tres textos armados
// con file_request_entry_002219F0/file_request_entry_00221930/set_word_at_0_return_self_00221920/u16_table_entry_offset_address_00221900, lo arma con build_entry_003C2C80 y lo muestra. 1: lee el pad;
// cuando el menu termina guarda la opcion (2: match_set_flag_and_byte_422_423_0027A850 y vuelve al estado 0 general; 1: +120 = 1 y pasa a
// 10; otra: +120 = 0 y avanza). 2: espera match_is_paused_00277CB0. 10: match_open_technique_list_0027A770 y avanza. 11: espera match_close_technique_list_0027A640.
Task story_choice_menu_333950(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t frame = c.r[sp].w[0];
    const std::uint32_t self = c.r[a0].w[0];
    li(c, v1, 11u);
    // lhu: el valor nunca es negativo.
    c.r[a0].d[0] = g.read16(self + 60u);
    g.cycles(10);
    if (c.r[a0].d[0] == 11ull) {
        g.cycles(2);
        co_await g.invoke(fn::match_close_technique_list_0027A640, 0x00333C78u, g.read32(self + tarea_con_arreglos::partida));
        g.cycles(2);
        if (c.r[v0].d[0] == 0ull) {
            g.cycles(6);
            co_return c.r[v0].d[0];
        }
        g.write16(self + 60u, 0u);
        g.cycles(8);
        co_return c.r[v0].d[0];
    }
    li(c, v1, 10u);
    g.cycles(3);
    if (c.r[a0].d[0] == 10ull) {
        li(c, a0, g.read32(self + tarea_con_arreglos::partida));
        g.cycles(3);
        co_await g.invoke(fn::match_open_technique_list_0027A770, 0x00333C60u, c.r[a0].d[0], g.read16(c.r[a0].w[0] + partida::mando_pausa));
        c.r[v1].d[0] = g.read16(self + 60u);
        li(c, v1, c.r[v1].w[0] + 1u);
        g.cycles(4);
        g.write16(self + 60u, u16(c.r[v1].w[0]));
        g.cycles(7);
        co_return c.r[v0].d[0];
    }
    li(c, v1, 2u);
    g.cycles(3);
    if (c.r[a0].d[0] == 2ull) {
        g.cycles(2);
        co_await g.invoke(fn::match_is_paused_00277CB0, 0x00333C3Cu, g.read32(self + tarea_con_arreglos::partida));
        g.cycles(2);
        if (c.r[v0].d[0] != 0ull) {
            g.cycles(2);
            co_await g.invoke(fn::match_leave_pause_00277CC0, 0x00333CD0u, g.read32(self + tarea_con_arreglos::partida));
            g.cycles(2);
            co_await g.loop(0x00333C84u);
            g.cycles(7);
            co_return c.r[v0].d[0];
        }
        li(c, v1, 1u);
        g.write16(self, 1u);
        g.cycles(4);
        g.write16(self + 60u, 0u);
        g.cycles(7);
        co_return c.r[v0].d[0];
    }
    li(c, v1, 1u);
    g.cycles(3);
    if (c.r[a0].d[0] != 1ull) {
        g.cycles(2);
        if (c.r[a0].d[0] != 0ull) {
            g.cycles(9);
            co_return c.r[v0].d[0];
        }
        // Estado 0: menu de 200 bytes en +116.
        g.cycles(2);
        co_await g.invoke(fn::operator_new_00100590, 0x003339B4u, 200u);
        g.cycles(2);
        const std::uint64_t menu = c.r[v0].d[0];
        if (menu != 0ull) {
            g.cycles(2);
            co_await g.invoke(fn::construct_003C30C0, 0x003339C4u, menu);
        }
        li(c, v1, frame + 64u);
        g.write32(self + tarea_con_arreglos::menu_opciones, u32(menu));
        g.cycles(4);
        li(c, v0, 16u);
        if (c.r[v1].d[0] != 0ull) {
            // Limpia los 16 bytes de la lista de textos en frame+64.
            for (;;) {
                g.write8(c.r[v1].w[0], 0u);
                li(c, v0, c.r[v0].w[0] - 1u);
                li(c, v1, c.r[v1].w[0] + 1u);
                g.cycles(7);
                if (c.r[v0].d[0] == 0ull) {
                    break;
                }
                co_await g.loop(0x003339D4u);
            }
        }
        const std::uint32_t backs[3][5] = {
            {0x00333A04u, 0x00333A10u, 0x00333A1Cu, 0x00333A28u, 0x00333A34u},
            {0x00333A4Cu, 0x00333A58u, 0x00333A64u, 0x00333A70u, 0x00333A7Cu},
            {0x00333A94u, 0x00333AA0u, 0x00333AACu, 0x00333AB8u, 0x00333AC4u},
        };
        for (std::uint32_t i = 0; i < 3u; ++i) {
            const std::uint64_t lang = g.read16(c.r[gp].w[0] - gp_::idioma_textos);
            const std::uint64_t texts = word(g.read32(self + tarea_con_arreglos::envoltorio_textos));
            g.cycles(i == 0u ? 5 : 6);
            co_await g.invoke(fn::file_request_entry_002219F0, backs[i][0], texts, lang);
            g.cycles(3);
            co_await g.invoke(fn::file_request_entry_002219F0, backs[i][1], texts, lang);
            g.cycles(3);
            co_await g.invoke(fn::file_request_entry_00221930, backs[i][2], texts, lang);
            g.cycles(3);
            co_await g.invoke(fn::set_word_at_0_return_self_00221920, backs[i][3], frame + 92u - 4u * i, c.r[v0].d[0]);
            g.cycles(3);
            co_await g.invoke(fn::u16_table_entry_offset_address_00221900, backs[i][4], frame + 92u - 4u * i, i);
            g.write32(frame + 64u + 4u * i, c.r[v0].w[0]);
        }
        {
            const std::uint32_t owner = g.read32(self + tarea_con_arreglos::partida);
            const std::uint16_t player = g.read16(owner + partida::mando_pausa);
            const std::uint64_t player_s = u64(
                i64(i16(player)));
            const std::uint32_t extra = g.read32(g.read32(owner + partida::combate) + 1152u);
            g.cycles(12);
            co_await g.invoke(fn::build_entry_003C2C80, 0x00333AF4u, g.read32(self + tarea_con_arreglos::menu_opciones), player_s & 65535ull, frame + 64u,
                              2u, player_s, 1u, 3u, extra);
        }
        li(c, v1, 1u);
        g.write8(g.read32(self + tarea_con_arreglos::menu_opciones) + 178u, 1u);
        g.cycles(5);
        co_await g.invoke(fn::get_word_108_112_by_mode_0025A180, 0x00333B08u, g.read32(self + tarea_con_arreglos::menu_opciones));
        g.cycles(2);
        if (c.r[v0].d[0] != 0ull) {
            g.cycles(2);
            co_await g.invoke(fn::center_window_horizontally_0025C320, 0x00333B18u, c.r[v0].d[0]);
        }
        g.cycles(2);
        co_await g.invoke(fn::get_word_108_112_by_mode_0025A180, 0x00333B20u, g.read32(self + tarea_con_arreglos::menu_opciones));
        g.cycles(2);
        if (c.r[v0].d[0] != 0ull) {
            g.cycles(2);
            co_await g.invoke(fn::center_window_vertically_0025C270, 0x00333B30u, c.r[v0].d[0]);
        }
        g.cycles(4);
        co_await g.invoke(fn::menu_list_set_cursor_index_00138900, 0x00333B40u, g.read32(self + tarea_con_arreglos::menu_opciones) + 164u, g.read16(self + 120u));
        g.cycles(2);
        co_await g.invoke(fn::get_game_001363C0, 0x00333B48u);
        li(c, a1, g.read32(c.r[v0].w[0] + juego::camara_principal));
        g.cycles(3);
        if (c.r[a1].d[0] != 0ull) {
            li(c, a1, c.r[a1].w[0] + camara::gestor_tareas);
            g.cycles(1);
        }
        g.cycles(2);
        co_await g.invoke(fn::set_state_2_then_methods_0025A0F0, 0x00333B60u, g.read32(self + tarea_con_arreglos::menu_opciones), c.r[a1].d[0]);
        c.r[v1].d[0] = g.read16(self + 60u);
        li(c, v1, c.r[v1].w[0] + 1u);
        g.cycles(4);
        g.write16(self + 60u, u16(c.r[v1].w[0]));
        g.cycles(7);
        co_return c.r[v0].d[0];
    }
    // Estado 1: pad del jugador (get_pads_00135C90 / pad_get_pressed_0013B180).
    g.cycles(2);
    co_await g.invoke(fn::get_pads_00135C90, 0x00333B78u);
    {
        const std::uint32_t owner = g.read32(self + tarea_con_arreglos::partida);
        const std::uint64_t player = u64(
            i64(i16(g.read16(owner + partida::mando_pausa))));
        g.cycles(4);
        co_await g.invoke(fn::pad_get_pressed_0013B180, 0x00333B88u, c.r[v0].d[0], player);
    }
    c.r[v0].d[0] = c.r[v0].d[0] & 8ull;
    g.cycles(4);
    if (c.r[v0].d[0] != 0ull) {
        li(c, a0, g.read32(self + tarea_con_arreglos::menu_opciones));
        const std::uint32_t fn = g.read32(g.read32(c.r[a0].w[0] + tarea_con_miembro_estado::tabla_virtual_unidad) + 160u);
        g.cycles(5);
        co_await g.invoke(fn, 0x00333BACu, c.r[a0].d[0]);
    }
    {
        li(c, a0, g.read32(self + tarea_con_arreglos::menu_opciones));
        const std::uint32_t fn = g.read32(g.read32(c.r[a0].w[0] + tarea_con_miembro_estado::tabla_virtual_unidad) + 120u);
        g.cycles(5);
        co_await g.invoke(fn, 0x00333BC0u, c.r[a0].d[0]);
    }
    g.cycles(2);
    if (c.r[v0].d[0] == 0ull) {
        g.cycles(6);
        co_return c.r[v0].d[0];
    }
    li(c, a0, g.read32(self + tarea_con_arreglos::menu_opciones));
    g.cycles(3);
    // La opcion elegida (+180) se lee aunque el menu sea nulo, como en el original.
    const std::int16_t choice = i16(g.read16(c.r[a0].w[0] + tarea_con_miembro_estado::opcion_elegida));
    if (c.r[a0].d[0] == 0ull) {
        g.cycles(1);
    } else {
        const std::uint32_t fn = g.read32(g.read32(c.r[a0].w[0] + 56u) + 44u);
        g.cycles(4);
        co_await g.invoke(fn, 0x00333BE4u, c.r[a0].d[0], 1u);
        g.cycles(2);
    }
    li(c, v1, 2u);
    c.r[a0].d[0] = u64(i64(choice));
    g.cycles(4);
    g.write32(self + tarea_con_arreglos::menu_opciones, 0u);
    if (choice == 2) {
        co_await g.loop(0x00333C14u);
        li(c, a0, g.read32(self + tarea_con_arreglos::partida));
        g.cycles(3);
        co_await g.invoke(fn::match_set_flag_and_byte_422_423_0027A850, 0x00333C20u, c.r[a0].d[0], 1u);
        li(c, v1, 1u);
        g.write8(self + 124u, 1u);
        g.write16(self, 1u);
        g.cycles(5);
        g.write16(self + 60u, 0u);
        g.cycles(7);
        co_return c.r[v0].d[0];
    }
    li(c, v1, 1u);
    g.cycles(3);
    if (choice == 1) {
        co_await g.loop(0x00333C00u);
        li(c, a0, 1u);
        li(c, v1, 10u);
        g.write16(self + 120u, 1u);
        g.cycles(5);
        g.write16(self + 60u, 10u);
        g.cycles(7);
        co_return c.r[v0].d[0];
    }
    g.cycles(2);
    bool to_bec = choice == 0;
    if (!to_bec) {
        li(c, v1, 0xFFFFFFFFu);
        g.cycles(3);
        to_bec = choice == -1;
    }
    if (to_bec) {
        co_await g.loop(0x00333BECu);
        g.write16(self + 120u, 0u);
        g.cycles(1);
    } else {
        g.cycles(2);
        g.write16(self + 120u, 0u);
        co_await g.loop(0x00333BF0u);
    }
    c.r[v1].d[0] = g.read16(self + 60u);
    li(c, v1, c.r[v1].w[0] + 1u);
    g.cycles(4);
    g.write16(self + 60u, u16(c.r[v1].w[0]));
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_0038F510: estado en la media palabra +0 con el pad del jugador +72. 0: espera el objeto +64 (+768 metodo
// +184, bit 0 de +504), lo centra con return_float_512_003526A0/get_screen_height_448_float_00352690 y crea la ventana de 116 bytes en +60
// (construct_0025AB30) con el texto de get_entry_pointer_by_remapped_index_0025CB70; pasa a 10. 10: play_table_sound_00379A50 y set_state_2_then_methods_0025A0F0, avanza. 11: si se
// pulso un boton 0xF000 marca +78; al marcarse set_104_to_4_then_method_152_0025A0A0 y avanza. 12: espera el cierre de la ventana y pasa
// a 1000. 1000: cuando ventana y objeto terminan llama a call_136980_if_set_then_136cf0_00136940.
Task story_message_window_38f510(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t frame = c.r[sp].w[0];
    const std::uint32_t self = c.r[a0].w[0];
    const std::uint64_t self_arg = c.r[a0].d[0];
    g.cycles(8);
    co_await g.invoke(fn::get_pads_00135C90, 0x0038F530u);
    {
        const std::uint64_t player = u64(
            i64(i16(g.read16(self + ventana_mensaje_historia::indice_mando))));
        g.cycles(3);
        co_await g.invoke(fn::pad_get_pressed_0013B180, 0x0038F53Cu, c.r[v0].d[0], player);
    }
    // lhu: el estado nunca es negativo.
    c.r[a0].d[0] = g.read16(self);
    li(c, v1, 1000u);
    g.cycles(4);
    const std::uint64_t pressed = c.r[v0].d[0] & 65535ull;
    if (c.r[a0].d[0] == 1000ull) {
        // Estado 1000: espera ventana (+60, metodo +120) y objeto (+64, metodo +132 de +16).
        li(c, a0, g.read32(self + ventana_mensaje_historia::ventana));
        g.cycles(3);
        bool ready = true;
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t fn = g.read32(g.read32(c.r[a0].w[0] + menu_lista_variante::tabla_virtual) + 120u);
            g.cycles(4);
            co_await g.invoke(fn, 0x0038F884u, c.r[a0].d[0]);
            g.cycles(2);
            if (c.r[v0].d[0] == 0ull) {
                ready = false;
                g.cycles(1);
            }
        }
        li(c, v1, g.read32(self + ventana_mensaje_historia::ventana_texto));
        g.cycles(3);
        if (c.r[v1].d[0] != 0ull) {
            const std::uint32_t fn = g.read32(g.read32(c.r[v1].w[0] + ventana_texto::tabla_virtual_glifos) + 132u);
            g.cycles(4);
            co_await g.invoke(fn, 0x0038F8ACu, c.r[v1].w[0] + ventana_texto::glifos);
            g.cycles(2);
            if (c.r[v0].d[0] == 0ull) {
                ready = false;
                g.cycles(1);
            }
        }
        g.cycles(2);
        if (!ready) {
            g.cycles(7);
            co_return c.r[v0].d[0];
        }
        g.cycles(2);
        co_await g.invoke(fn::call_136980_if_set_then_136cf0_00136940, 0x0038F8C8u, self_arg);
        g.cycles(8);
        co_return c.r[v0].d[0];
    }
    li(c, v1, 12u);
    g.cycles(3);
    if (c.r[a0].d[0] == 12ull) {
        // Estado 12: actualiza ventana y objeto; al cerrarse la ventana pasa a 1000.
        li(c, a0, g.read32(self + ventana_mensaje_historia::ventana));
        std::uint32_t fn = g.read32(g.read32(c.r[a0].w[0] + menu_lista_variante::tabla_virtual) + 156u);
        g.cycles(5);
        co_await g.invoke(fn, 0x0038F808u, c.r[a0].d[0]);
        li(c, v0, g.read32(self + ventana_mensaje_historia::ventana_texto));
        c.f[12] = c.f[0];
        g.cycles(4);
        co_await g.invoke(fn::set_float_at_12_0015F010, 0x0038F818u, c.r[v0].w[0] + 208u);
        li(c, v0, g.read32(self + ventana_mensaje_historia::ventana_texto));
        fn = g.read32(g.read32(c.r[v0].w[0] + ventana_texto::tabla_virtual_glifos) + 36u);
        g.cycles(5);
        co_await g.invoke(fn, 0x0038F82Cu, c.r[v0].w[0] + ventana_texto::glifos);
        li(c, a0, g.read32(self + ventana_mensaje_historia::ventana));
        fn = g.read32(g.read32(c.r[a0].w[0] + menu_lista_variante::tabla_virtual) + 120u);
        g.cycles(5);
        co_await g.invoke(fn, 0x0038F840u, c.r[a0].d[0]);
        g.cycles(2);
        if (c.r[v0].d[0] == 0ull) {
            g.cycles(7);
            co_return c.r[v0].d[0];
        }
        li(c, a0, g.read32(self + ventana_mensaje_historia::ventana_texto));
        fn = g.read32(g.read32(c.r[a0].w[0] + ventana_texto::tabla_virtual) + 176u);
        g.cycles(5);
        co_await g.invoke(fn, 0x0038F85Cu, c.r[a0].d[0]);
        li(c, v1, 1000u);
        g.cycles(3);
        g.write16(self, 1000u);
        g.cycles(8);
        co_return c.r[v0].d[0];
    }
    li(c, v1, 11u);
    g.cycles(3);
    if (c.r[a0].d[0] != 11ull) {
        li(c, v1, 10u);
        g.cycles(3);
        if (c.r[a0].d[0] != 10ull) {
            g.cycles(2);
            if (c.r[a0].d[0] != 0ull) {
                g.cycles(10);
                co_return c.r[v0].d[0];
            }
            // Estado 0: espera a que el objeto +64 este listo.
            li(c, a0, g.read32(self + ventana_mensaje_historia::ventana_texto));
            std::uint32_t fn = g.read32(g.read32(c.r[a0].w[0] + ventana_texto::tabla_virtual) + 184u);
            g.cycles(5);
            co_await g.invoke(fn, 0x0038F594u, c.r[a0].d[0]);
            li(c, a0, g.read32(self + ventana_mensaje_historia::ventana_texto));
            c.r[v1].d[0] = (g.read8(c.r[a0].w[0] + ventana_texto::banderas) & 1u) != 0u ? 1ull : 0ull;
            g.cycles(6);
            if (c.r[v1].d[0] == 0ull) {
                g.cycles(7);
                co_return c.r[v0].d[0];
            }
            g.cycles(2);
            co_await g.invoke(fn::text_get_float_at_632_00142370, 0x0038F5B4u);
            const std::uint32_t two = 0x40000000u;
            li(c, v1, two);
            li(c, v0, g.read32(self + ventana_mensaje_historia::ventana_texto));
            const std::uint32_t w2 = fp::ee::mul(c.fcr31, two, c.f[0]);
            c.f[0] = g.read32(c.r[v0].w[0] + ventana_texto::desplazamiento_x);
            g.cycles(8);
            const std::uint32_t h2 = fp::ee::mul(c.fcr31, two, c.f[0]);
            co_await g.invoke(fn::return_float_512_003526A0, 0x0038F5D4u);
            li(c, v1, two);
            li(c, v0, g.read32(self + ventana_mensaje_historia::ventana_texto));
            std::uint32_t k1 = fp::ee::div(c.fcr31, w2, two);
            c.f[0] = fp::ee::div(c.fcr31, c.f[0], two);
            c.f[0] = fp::ee::sub(c.fcr31, c.f[0], k1);
            c.f[0] = fp::ee::sub(c.fcr31, c.f[0], h2);
            g.cycles(10);
            g.write32(c.r[v0].w[0] + 48u, c.f[0]);
            co_await g.invoke(fn::get_screen_height_448_float_00352690, 0x0038F5FCu);
            // Rectangulos de la ventana en frame+64 y frame+88 (30.0, 16.0, 32.0 y 0x4B7FFFF5).
            const std::uint32_t obj = g.read32(self + ventana_mensaje_historia::ventana_texto);
            c.f[0] = fp::ee::div(c.fcr31, c.f[0], two);
            li(c, t0, f32(16.0f));
            li(c, a2, f32(1.0f));
            li(c, a3, 0x4B7FFFF5u);
            li(c, a1, f32(32.0f));
            li(c, v1, 0x00480000u);
            li(c, a0, 116u);
            c.f[0] = fp::ee::sub(c.fcr31, c.f[0], 0x41E00000u);
            g.write32(obj + 52u, c.f[0]);
            std::uint32_t k3 = g.read32(0x00479138u);
            const std::uint32_t k4 = 0x41800000u;
            c.f[0] = g.read32(dato::posicion_inicial_ventana_x);
            k1 = 0x42000000u;
            li(c, v1, g.read32(self + ventana_mensaje_historia::ventana_texto));
            const std::uint32_t k5 = g.read32(c.r[v1].w[0] + ventana_texto::desplazamiento_y);
            std::uint32_t k2 = g.read32(c.r[v1].w[0] + 52u);
            k2 = fp::ee::add(c.fcr31, k2, k5);
            g.write32(frame + 72u, 0x4B7FFFF5u);
            g.write32(frame + 76u, f32(1.0f));
            k2 = fp::ee::sub(c.fcr31, k2, k4);
            g.write32(frame + 64u, k3);
            g.write32(frame + 68u, k2);
            li(c, v0, g.read32(self + ventana_mensaje_historia::ventana_texto));
            k3 = g.read32(c.r[v0].w[0] + ventana_texto::desplazamiento_y_base);
            k2 = g.read32(c.r[v0].w[0] + ventana_texto::posicion_y);
            k2 = fp::ee::add(c.fcr31, k3, k2);
            g.write32(frame + 88u, c.f[0]);
            c.f[0] = fp::ee::add(c.fcr31, k4, k2);
            c.f[0] = fp::ee::add(c.fcr31, k1, c.f[0]);
            g.cycles(38);
            g.write32(frame + 92u, c.f[0]);
            li(c, t1, obj);
            co_await g.invoke(fn::operator_new_00100590, 0x0038F694u, 116u);
            g.cycles(2);
            const std::uint64_t window = c.r[v0].d[0];
            if (window != 0ull) {
                g.cycles(2);
                co_await g.invoke(fn::construct_0025AB30, 0x0038F6A4u, window);
            }
            g.cycles(2);
            g.write32(self + ventana_mensaje_historia::ventana, u32(window));
            co_await g.invoke(fn::get_game_001363C0, 0x0038F6ACu);
            g.cycles(3);
            co_await g.invoke(fn::get_entry_pointer_by_remapped_index_0025CB70, 0x0038F6B8u, g.read32(c.r[v0].w[0]), 0u);
            li(c, a0, g.read32(self + ventana_mensaje_historia::ventana));
            fn = g.read32(g.read32(c.r[a0].w[0] + menu_lista_variante::tabla_virtual) + 108u);
            g.cycles(7);
            co_await g.invoke(fn, 0x0038F6D4u, c.r[a0].d[0], 1u, c.r[v0].d[0], g.read32(self + 80u));
            li(c, a0, g.read32(self + ventana_mensaje_historia::ventana));
            fn = g.read32(g.read32(c.r[a0].w[0] + menu_lista_variante::tabla_virtual) + 128u);
            g.cycles(5);
            co_await g.invoke(fn, 0x0038F6E8u, c.r[a0].d[0], frame + 64u);
            li(c, a0, g.read32(self + ventana_mensaje_historia::ventana));
            fn = g.read32(g.read32(c.r[a0].w[0] + menu_lista_variante::tabla_virtual) + 136u);
            g.cycles(5);
            co_await g.invoke(fn, 0x0038F6FCu, c.r[a0].d[0], frame + 88u);
            li(c, v0, g.read32(self + ventana_mensaje_historia::ventana));
            li(c, a0, g.read32(c.r[v0].w[0] + menu_lista_variante::elemento_1));
            fn = g.read32(g.read32(c.r[a0].w[0] + 36u) + 104u);
            g.cycles(6);
            co_await g.invoke(fn, 0x0038F714u, c.r[a0].d[0], 1u);
            li(c, v1, 10u);
            g.cycles(3);
            g.write16(self, 10u);
            g.cycles(8);
            co_return c.r[v0].d[0];
        }
        // Estado 10.
        li(c, v0, g.read32(c.r[gp].w[0] - gp_::puntero_estado_mapa_historia));
        g.cycles(4);
        co_await g.invoke(fn::play_table_sound_00379A50, 0x0038F730u, g.read32(c.r[v0].w[0] + escena_historia::tarea_unidades), 0u);
        g.cycles(2);
        co_await g.invoke(fn::get_game_001363C0, 0x0038F738u);
        li(c, a1, g.read32(c.r[v0].w[0] + juego::camara_principal));
        g.cycles(3);
        if (c.r[a1].d[0] != 0ull) {
            li(c, a1, c.r[a1].w[0] + camara::gestor_tareas);
            g.cycles(1);
        }
        g.cycles(2);
        co_await g.invoke(fn::set_state_2_then_methods_0025A0F0, 0x0038F750u, g.read32(self + ventana_mensaje_historia::ventana), c.r[a1].d[0]);
        g.cycles(2);
        co_await g.invoke(fn::get_game_001363C0, 0x0038F758u);
        li(c, a1, g.read32(c.r[v0].w[0] + juego::camara_principal));
        g.cycles(3);
        if (c.r[a1].d[0] != 0ull) {
            li(c, a1, c.r[a1].w[0] + camara::gestor_tareas);
            g.cycles(1);
        }
        li(c, a0, g.read32(self + ventana_mensaje_historia::ventana_texto));
        const std::uint32_t fn = g.read32(g.read32(c.r[a0].w[0] + ventana_texto::tabla_virtual) + 172u);
        g.cycles(5);
        co_await g.invoke(fn, 0x0038F77Cu, c.r[a0].d[0], c.r[a1].d[0]);
        c.r[v0].d[0] = g.read16(self);
        li(c, v0, c.r[v0].w[0] + 1u);
        g.write16(self, u16(c.r[v0].w[0]));
        g.cycles(3);
    }
    // Estados 10 y 11: cualquier boton 0xF000 marca +78.
    c.r[v0].d[0] = pressed & 61440ull;
    g.cycles(4);
    if (c.r[v0].d[0] != 0ull) {
        li(c, v0, 1u);
        g.cycles(3);
        g.write8(self + 78u, 1u);
        co_await g.loop(0x0038F798u);
    }
    li(c, a0, g.read32(self + ventana_mensaje_historia::ventana));
    std::uint32_t fn = g.read32(g.read32(c.r[a0].w[0] + menu_lista_variante::tabla_virtual) + 156u);
    g.cycles(5);
    co_await g.invoke(fn, 0x0038F7ACu, c.r[a0].d[0]);
    li(c, v0, g.read32(self + ventana_mensaje_historia::ventana_texto));
    c.f[12] = c.f[0];
    g.cycles(4);
    co_await g.invoke(fn::set_float_at_12_0015F010, 0x0038F7BCu, c.r[v0].w[0] + 208u);
    li(c, v0, g.read32(self + ventana_mensaje_historia::ventana_texto));
    fn = g.read32(g.read32(c.r[v0].w[0] + ventana_texto::tabla_virtual_glifos) + 36u);
    g.cycles(5);
    co_await g.invoke(fn, 0x0038F7D0u, c.r[v0].w[0] + ventana_texto::glifos);
    c.r[v1].d[0] = g.read8(self + 78u);
    g.cycles(3);
    if (c.r[v1].d[0] == 0ull) {
        g.cycles(7);
        co_return c.r[v0].d[0];
    }
    g.cycles(2);
    co_await g.invoke(fn::set_104_to_4_then_method_152_0025A0A0, 0x0038F7E4u, g.read32(self + ventana_mensaje_historia::ventana));
    c.r[v1].d[0] = g.read16(self);
    li(c, v1, c.r[v1].w[0] + 1u);
    g.cycles(4);
    g.write16(self, u16(c.r[v1].w[0]));
    g.cycles(8);
    co_return c.r[v0].d[0];
}

// FUN_003A00F0: estado en la media palabra +0 sobre +210 elementos de 1024 bytes en +112. 0: si +60 esta marcado
// lanza el sonido (effect_get_nested_word_60_80_00379AF0, sound_bank_play_001CC8C0) y task_add_child_00137320 con +212, marca +61 y avanza. 1: suma el paso a +120
// y arranca (model_set_motion_by_type_0014F760) cada elemento cuyo tiempo de la tabla 0x0047FD30 ya paso; al cruzar 80.0 pone 100 en
// +212+64; cuando todos terminan (effect_place_model_before_camera_lowered_003A0470) pasa a 1000. 1000: model_detach_from_scene_and_request_unload_0014F6B0 en todos y avanza. 1001: espera
// que +212+48 sea 4 y que task_finish_state_after_2_frames_0013EE30 de 0 o 3 en todos, y llama a call_136980_if_set_then_136cf0_00136940. Siempre termina con fire_marks_0039F220.
Task story_timed_effects_3a00f0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = c.r[a0].w[0];
    const std::uint64_t self_arg = c.r[a0].d[0];
    li(c, v0, 1001u);
    // lhu: el estado nunca es negativo.
    c.r[a0].d[0] = g.read16(self);
    g.cycles(13);
    bool run_main = false;
    bool run_release = false;
    if (c.r[a0].d[0] != 1001ull) {
        li(c, v1, 1000u);
        g.cycles(3);
        if (c.r[a0].d[0] == 1000ull) {
            run_release = true;
        } else {
            li(c, v0, 1u);
            g.cycles(3);
            if (c.r[a0].d[0] == 1ull) {
                run_main = true;
            } else {
                g.cycles(2);
                if (c.r[a0].d[0] == 0ull) {
                    c.r[v0].d[0] = g.read8(self + 60u);
                    g.cycles(3);
                    if (c.r[v0].d[0] != 0ull) {
                        li(c, v0, g.read32(c.r[gp].w[0] - gp_::puntero_estado_mapa_historia));
                        g.cycles(3);
                        co_await g.invoke(fn::effect_get_nested_word_60_80_00379AF0, 0x003A0164u, g.read32(c.r[v0].w[0] + escena_historia::tarea_unidades));
                        g.cycles(5);
                        co_await g.invoke(fn::sound_bank_play_001CC8C0, 0x003A0178u, c.r[v0].d[0], 20u, 127u, 64u);
                        g.cycles(3);
                        co_await g.invoke(fn::task_add_child_00137320, 0x003A0184u, self_arg, g.read32(self + 212u));
                        li(c, v0, 1u);
                        g.write8(self + 61u, 1u);
                        c.r[v0].d[0] = g.read16(self);
                        li(c, v0, c.r[v0].w[0] + 1u);
                        g.write16(self, u16(c.r[v0].w[0]));
                        g.cycles(5);
                        run_main = true;
                    }
                } else {
                    g.cycles(2);
                }
            }
        }
    }
    if (run_main) {
        // Estado 1: tiempo +120 (anterior en +124).
        c.f[0] = g.read32(self + 120u);
        g.write32(self + 124u, c.f[0]);
        c.f[0] = g.read32(dato::paso_tiempo_combate);
        std::uint32_t k1 = g.read32(self + 120u);
        c.f[0] = fp::ee::add(c.fcr31, k1, c.f[0]);
        g.write32(self + 120u, c.f[0]);
        c.r[v0].d[0] = g.read16(self + 210u);
        g.cycles(11);
        if (c.r[v0].d[0] != 0ull) {
            std::uint32_t table = 0x0047FD30u;
            std::uint32_t off = 0u;
            g.cycles(3);
            for (std::uint32_t i = 0;; ++i) {
                k1 = g.read32(self + 120u);
                c.f[0] = g.read32(table);
                fpu_compare(c, fp::key(k1) < fp::key(c.f[0]));
                g.cycles(5);
                if ((c.fcr31 & kFpuCondition) == 0) {
                    const std::uint32_t flag = self + i + 116u;
                    c.r[v0].d[0] = g.read8(flag);
                    g.cycles(5);
                    if (c.r[v0].d[0] == 0ull) {
                        g.cycles(5);
                        co_await g.invoke(fn::model_set_motion_by_type_0014F760, 0x003A020Cu, g.read32(self + 112u) + off, g.read32(self + 88u), 0u);
                        li(c, v0, 1u);
                        g.write8(flag, 1u);
                        g.cycles(3);
                    }
                }
                const std::uint32_t count = g.read16(self + 210u);
                table += 4u;
                c.r[v0].d[0] = i + 1u < count ? 1ull : 0ull;
                g.cycles(6);
                off += 1024u;
                if (c.r[v0].d[0] == 0ull) {
                    break;
                }
                co_await g.loop(0x003A01D0u);
            }
        }
        li(c, v0, f32(80.0f));
        c.f[0] = g.read32(self + 124u);
        k1 = 0x42A00000u;
        fpu_compare(c, fp::key(c.f[0]) < fp::key(k1));
        g.cycles(7);
        if ((c.fcr31 & kFpuCondition) != 0) {
            c.f[0] = g.read32(self + 120u);
            fpu_compare(c, fp::key(c.f[0]) < fp::key(k1));
            g.cycles(4);
            if ((c.fcr31 & kFpuCondition) == 0) {
                li(c, v0, g.read32(self + 212u));
                li(c, v1, 100u);
                g.write16(c.r[v0].w[0] + 64u, 100u);
                g.cycles(3);
            }
        }
        li(c, v0, 0x00510000u);
        const std::uint32_t step = g.read32(dato::paso_tiempo_combate);
        g.cycles(5);
        c.f[12] = step;
        co_await g.invoke(fn::vector3_tween_update_00223580, 0x003A027Cu, self + 128u);
        c.r[v0].d[0] = g.read16(self + 210u);
        bool all_done = true;
        g.cycles(5);
        if (c.r[v0].d[0] != 0ull) {
            for (std::uint32_t j = 0;;) {
                c.r[v0].d[0] = g.read8(self + j + 116u);
                g.cycles(4);
                if (c.r[v0].d[0] == 0ull) {
                    g.cycles(2);
                    all_done = false;
                    co_await g.loop(0x003A02D8u);
                } else {
                    g.cycles(2);
                    bool special = j == 0u;
                    if (!special) {
                        li(c, v0, 3u);
                        g.cycles(3);
                        special = j == 3u;
                    }
                    if (special) {
                        // Elementos 0 y 3: usan el valor de +144.
                        c.f[13] = g.read32(self + 144u);
                        g.cycles(5);
                        c.f[12] = step;
                        co_await g.invoke(fn::effect_place_model_before_camera_lowered_003A0470, 0x003A038Cu, self_arg, j & 65535u);
                        g.cycles(2);
                        if (c.r[v0].d[0] == 0ull) {
                            g.cycles(2);
                            all_done = false;
                        }
                        co_await g.loop(0x003A02D8u);
                    } else {
                        c.f[13] = 0u;
                        g.cycles(5);
                        c.f[12] = step;
                        co_await g.invoke(fn::effect_place_model_before_camera_lowered_003A0470, 0x003A02C8u, self_arg, j & 65535u);
                        g.cycles(2);
                        if (c.r[v0].d[0] == 0ull) {
                            all_done = false;
                            g.cycles(2);
                        }
                    }
                }
                const std::uint32_t count = g.read16(self + 210u);
                ++j;
                c.r[v0].d[0] = j < count ? 1ull : 0ull;
                g.cycles(5);
                if (c.r[v0].d[0] == 0ull) {
                    g.cycles(1);
                    break;
                }
                co_await g.loop(0x003A0290u);
            }
        }
        g.cycles(2);
        if (all_done) {
            li(c, v0, 1000u);
            g.cycles(3);
            g.write16(self, 1000u);
        }
    }
    if (run_release) {
        // Estado 1000: pone 1000 en +212+0 y llama a model_detach_from_scene_and_request_unload_0014F6B0 en cada elemento.
        li(c, v0, g.read32(self + 212u));
        g.write16(c.r[v0].w[0], 1000u);
        c.r[v0].d[0] = g.read16(self + 210u) != 0u ? 1ull : 0ull;
        g.cycles(6);
        if (c.r[v0].d[0] != 0ull) {
            std::uint32_t off = 0u;
            g.cycles(1);
            for (std::uint32_t i = 0;;) {
                g.cycles(4);
                co_await g.invoke(fn::model_detach_from_scene_and_request_unload_0014F6B0, 0x003A03BCu, g.read32(self + 112u) + off, g.read32(self + 88u));
                const std::uint32_t count = g.read16(self + 210u);
                ++i;
                c.r[v0].d[0] = i < count ? 1ull : 0ull;
                g.cycles(5);
                off += 1024u;
                if (c.r[v0].d[0] == 0ull) {
                    break;
                }
                co_await g.loop(0x003A03ACu);
            }
            g.cycles(2);
            c.r[v0].d[0] = g.read16(self);
            co_await g.loop(0x003A0320u);
        } else {
            c.r[v0].d[0] = g.read16(self);
            g.cycles(1);
        }
        li(c, v0, c.r[v0].w[0] + 1u);
        g.write16(self, u16(c.r[v0].w[0]));
        g.cycles(2);
    }
    if (!run_main && (run_release || c.r[a0].d[0] == 1001ull)) {
        // Estado 1001: espera +212+48 == 4 y que task_finish_state_after_2_frames_0013EE30 de 0 o 3 en todos los elementos.
        li(c, v1, g.read32(g.read32(self + 212u) + 48u));
        li(c, v0, 4u);
        g.cycles(5);
        bool done = true;
        if (c.r[v1].d[0] != 4ull) {
            done = false;
            g.cycles(1);
        }
        c.r[v0].d[0] = g.read16(self + 210u) != 0u ? 1ull : 0ull;
        g.cycles(4);
        if (c.r[v0].d[0] != 0ull) {
            std::uint32_t off = 0u;
            g.cycles(1);
            for (std::uint32_t k = 0;;) {
                li(c, v0, g.read32(self + 112u) + off);
                g.cycles(5);
                co_await g.invoke(fn::task_finish_state_after_2_frames_0013EE30, 0x003A03F0u, g.read32(c.r[v0].w[0] + 256u));
                li(c, v1, 3u);
                g.cycles(3);
                bool ok = true;
                if (c.r[v0].d[0] != 3ull) {
                    g.cycles(2);
                    if (c.r[v0].d[0] != 0ull) {
                        g.cycles(2);
                        ok = false;
                    }
                }
                if (ok) {
                    g.cycles(2);
                }
                g.cycles(2);
                if (!ok) {
                    done = false;
                    g.cycles(2);
                }
                const std::uint32_t count = g.read16(self + 210u);
                ++k;
                c.r[v0].d[0] = k < count ? 1ull : 0ull;
                g.cycles(5);
                off += 1024u;
                if (c.r[v0].d[0] == 0ull) {
                    break;
                }
                co_await g.loop(0x003A03DCu);
            }
            g.cycles(2);
            co_await g.loop(0x003A0350u);
        }
        g.cycles(2);
        if (done) {
            g.cycles(2);
            co_await g.invoke(fn::call_136980_if_set_then_136cf0_00136940, 0x003A0360u, self_arg);
        }
    }
    li(c, v0, 0x00510000u);
    c.f[12] = g.read32(dato::paso_tiempo_combate);
    g.cycles(4);
    co_await g.invoke(fn::fire_marks_0039F220, 0x003A0370u, self_arg);
    g.cycles(10);
    co_return c.r[v0].d[0];
}

// FUN_003B35F0: cuenta los bits encendidos (20) de la tabla gp-28600+120+14 y guarda la cuenta en +162. Sin
// ninguno pone el estado 100. Si no, arma en +152 (operator_new_array_00100480) la lista de textos de cada bit encendido (tabla
// de 6 bytes en 0x00480410 y bloque de resource_entry_address_00379B50), crea el menu de 188 bytes en +148 (construct_00258030,
// set_u16_120_and_optional_124_128_00258D20) con get_nested_offset_table_entry_00379C70 45 y 46, lo configura (metodos +184, +144, +140, +136, menu_list_position_scroll_indicator_00256A00,
// copy_float_pair_to_child_152_00255CA0), habilita sus opciones y lo muestra con set_child_flag_byte_and_copy_vec4_002569D0/set_state_2_then_methods_0025A0F0.
Task story_unlocked_menu_3b35f0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t frame = c.r[sp].w[0];
    const std::uint32_t self = c.r[a0].w[0];
    const std::uint64_t arg1 = c.r[a1].d[0];
    li(c, v1, g.read32(c.r[gp].w[0] - gp_::puntero_estado_mapa_historia) + 120u);
    g.write32(self + menu_abre_ventana::bloque_estado_mapa, c.r[v1].w[0]);
    li(c, a3, g.read32(self + menu_abre_ventana::bloque_estado_mapa) + 14u);
    li(c, a0, 1u);
    g.cycles(15);
    std::uint32_t count = 0u;
    for (std::uint32_t bit = 0;;) {
        li(c, a2, bit & 65535u);
        c.r[a1].d[0] = g.read8(c.r[a3].w[0] + (c.r[a2].w[0] >> 3));
        g.cycles(6);
        // andi: el indice nunca es negativo, la correccion del resto no se ejecuta.
        li(c, v1, 1u << (c.r[a2].w[0] & 7u));
        c.r[v1].d[0] = (c.r[a1].d[0] & c.r[v1].d[0]) != 0ull ? 1ull : 0ull;
        g.cycles(5);
        if (c.r[v1].d[0] == 1ull) {
            ++count;
            g.cycles(1);
        }
        ++bit;
        c.r[v1].d[0] = bit < 20u ? 1ull : 0ull;
        g.cycles(4);
        if (c.r[v1].d[0] == 0ull) {
            li(c, t0, bit);
            li(c, t1, count);
            break;
        }
        co_await g.loop(0x003B362Cu);
    }
    g.write16(self + menu_abre_ventana::cantidad_opciones, u16(count));
    c.r[v1].d[0] = g.read16(self + menu_abre_ventana::cantidad_opciones);
    g.cycles(4);
    if (c.r[v1].d[0] == 0ull) {
        li(c, v1, 100u);
        g.write16(self, 100u);
        g.write8(self + 160u, 0u);
        g.cycles(3);
        li(c, v1, 1u);
        g.write8(self + menu_abre_ventana::ventana_visible, 1u);
        g.cycles(4);
        g.write8(self + 168u, 0u);
        g.cycles(6);
        co_return c.r[v0].d[0];
    }
    g.write32(self + menu_abre_ventana::progreso_fundido, 0u);
    g.cycles(5);
    co_await g.invoke(fn::operator_new_array_00100480, 0x003B36B8u, (g.read16(self + menu_abre_ventana::cantidad_opciones) + 1u) << 2);
    g.write32(self + menu_abre_ventana::arreglo_opciones, c.r[v0].w[0]);
    li(c, v0, g.read32(c.r[gp].w[0] - gp_::puntero_estado_mapa_historia));
    g.cycles(4);
    co_await g.invoke(fn::resource_entry_address_00379B50, 0x003B36C8u, g.read32(c.r[v0].w[0] + escena_historia::tarea_unidades));
    c.r[v1].d[0] = g.read16(self + menu_abre_ventana::cantidad_opciones);
    g.cycles(4);
    li(c, a0, 0u);
    if (c.r[v1].d[0] == 0ull) {
        li(c, v0, g.read32(self + menu_abre_ventana::arreglo_opciones));
        g.cycles(1);
    } else {
        // Para cada entrada busca el n-esimo bit encendido y guarda su texto.
        const std::uint32_t texts = c.r[v0].w[0];
        li(c, a3, texts);
        li(c, t0, 0x00480410u);
        li(c, v1, 0u);
        li(c, v0, 1u);
        g.cycles(6);
        for (;;) {
            li(c, t3, g.read32(self + menu_abre_ventana::bloque_estado_mapa));
            std::uint32_t seen = 0u;
            std::uint32_t bit = 0u;
            li(c, t2, c.r[a0].w[0] & 65535u);
            g.cycles(4);
            for (;;) {
                li(c, t1, bit & 65535u);
                c.r[a2].d[0] = g.read8(c.r[t3].w[0] + (c.r[t1].w[0] >> 3) + 14u);
                g.cycles(6);
                // andi: el indice nunca es negativo, la correccion del resto no se ejecuta.
                li(c, a1, 1u << (c.r[t1].w[0] & 7u));
                c.r[a1].d[0] = (c.r[a2].d[0] & c.r[a1].d[0]) != 0ull ? 1ull : 0ull;
                g.cycles(5);
                if (c.r[a1].d[0] == 0ull) {
                    li(c, a1, bit + 1u);
                    g.cycles(3);
                    bit = c.r[a1].w[0] & 65535u;
                    co_await g.loop(0x003B3700u);
                    continue;
                }
                c.r[a1].d[0] = seen & 65535u;
                g.cycles(3);
                if (c.r[a1].d[0] != c.r[t2].d[0]) {
                    li(c, a2, seen + 1u);
                    li(c, a1, bit + 1u);
                    seen = c.r[a2].w[0] & 65535u;
                    g.cycles(5);
                    bit = c.r[a1].w[0] & 65535u;
                    co_await g.loop(0x003B3700u);
                    continue;
                }
                break;
            }
            const std::uint32_t entry = c.r[t1].w[0];
            li(c, a0, c.r[a0].w[0] + 1u);
            const std::uint32_t idx = g.read16(c.r[t0].w[0] + entry * 6u);
            const std::uint32_t text_off = g.read16(texts + idx * 2u + 2u);
            li(c, a2, texts + text_off * 2u);
            li(c, a1, g.read32(self + menu_abre_ventana::arreglo_opciones) + c.r[v1].w[0]);
            g.write32(c.r[a1].w[0], c.r[a2].w[0]);
            c.r[a1].d[0] = c.r[a0].w[0] < g.read16(self + menu_abre_ventana::cantidad_opciones) ? 1ull : 0ull;
            g.cycles(18);
            li(c, v1, c.r[v1].w[0] + 4u);
            if (c.r[a1].d[0] == 0ull) {
                break;
            }
            co_await g.loop(0x003B36F0u);
        }
        g.cycles(2);
        li(c, v0, g.read32(self + menu_abre_ventana::arreglo_opciones));
        co_await g.loop(0x003B3748u);
    }
    // La lista termina con un puntero nulo.
    li(c, v1, c.r[a0].w[0] << 2);
    li(c, v0, c.r[v0].w[0] + c.r[v1].w[0]);
    g.cycles(5);
    g.write32(c.r[v0].w[0], 0u);
    co_await g.invoke(fn::operator_new_00100590, 0x003B375Cu, 188u);
    g.cycles(2);
    const std::uint64_t menu = c.r[v0].d[0];
    if (menu != 0ull) {
        g.cycles(2);
        co_await g.invoke(fn::construct_00258030, 0x003B3940u, menu);
        const std::uint32_t m = u32(menu);
        g.write32(m + 56u, 0x004D0B70u);
        g.write32(m + 20u, 0x004D0B78u);
        g.write32(m + 36u, 0x004D0B84u);
        li(c, v1, 0x004D0B84u);
        li(c, v0, 0x004D0BC0u);
        g.cycles(13);
        g.write32(m + 72u, 0x004D0BC0u);
        co_await g.loop(0x003B3764u);
    }
    g.write32(self + menu_abre_ventana::ventana, u32(menu));
    li(c, v0, g.read32(c.r[gp].w[0] - gp_::puntero_estado_mapa_historia));
    g.cycles(5);
    co_await g.invoke(fn::get_nested_offset_table_entry_00379C70, 0x003B3778u, g.read32(c.r[v0].w[0] + escena_historia::tarea_unidades), 45u);
    g.cycles(6);
    co_await g.invoke(fn::set_u16_120_and_optional_124_128_00258D20, 0x003B3790u, g.read32(self + menu_abre_ventana::ventana), 1u, c.r[v0].d[0], 0x004802D0u);
    li(c, v0, g.read32(c.r[gp].w[0] - gp_::puntero_estado_mapa_historia));
    const std::uint64_t owner = word(g.read32(c.r[v0].w[0] + escena_historia::tarea_unidades));
    g.cycles(5);
    co_await g.invoke(fn::get_nested_offset_table_entry_00379C70, 0x003B37A4u, owner, 46u);
    g.cycles(3);
    const std::uint64_t text46 = c.r[v0].d[0];
    co_await g.invoke(fn::get_child_60_word_144_00379B40, 0x003B37B0u, owner);
    {
        li(c, a0, g.read32(self + menu_abre_ventana::ventana));
        const std::uint32_t fn = g.read32(g.read32(c.r[a0].w[0] + 56u) + 184u);
        g.cycles(10);
        co_await g.invoke(fn, 0x003B37D8u, c.r[a0].d[0], arg1, 1u, g.read32(self + menu_abre_ventana::arreglo_opciones), 1u, text46,
                          c.r[v0].d[0]);
    }
    g.write32(frame + 80u, 0u);
    g.write32(frame + 84u, 0u);
    {
        li(c, a0, g.read32(self + menu_abre_ventana::ventana));
        const std::uint32_t fn = g.read32(g.read32(c.r[a0].w[0] + 56u) + 144u);
        g.cycles(7);
        co_await g.invoke(fn, 0x003B37F4u, c.r[a0].d[0], frame + 80u);
    }
    g.cycles(3);
    co_await g.invoke(fn::menu_list_position_scroll_indicator_00256A00, 0x003B3800u, g.read32(self + menu_abre_ventana::ventana), 4u);
    {
        li(c, a0, g.read32(self + menu_abre_ventana::ventana));
        const std::uint32_t fn = g.read32(g.read32(c.r[a0].w[0] + 56u) + 140u);
        g.cycles(5);
        co_await g.invoke(fn, 0x003B3814u, c.r[a0].d[0]);
    }
    c.f[0] = g.read32(c.r[v0].w[0] + 4u);
    li(c, v0, f32(288.0f));
    g.write32(frame + 72u, f32(288.0f));
    g.write32(frame + 76u, c.f[0]);
    {
        li(c, a0, g.read32(self + menu_abre_ventana::ventana));
        const std::uint32_t fn = g.read32(g.read32(c.r[a0].w[0] + 56u) + 136u);
        g.cycles(9);
        co_await g.invoke(fn, 0x003B3838u, c.r[a0].d[0], frame + 72u);
    }
    li(c, v0, 0x00410000u);
    li(c, v1, f32(256.0f));
    c.f[0] = g.read32(dato::alto_fila_listas_menu);
    g.write32(frame + 64u, f32(256.0f));
    g.write32(frame + 68u, c.f[0]);
    g.cycles(8);
    co_await g.invoke(fn::copy_float_pair_to_child_152_00255CA0, 0x003B3858u, g.read32(self + menu_abre_ventana::ventana), frame + 64u);
    li(c, v1, g.read32(self + menu_abre_ventana::ventana));
    c.r[v0].d[0] = g.read16(c.r[v1].w[0] + 144u);
    g.cycles(5);
    li(c, a1, 0u);
    if (c.r[v0].d[0] == 0ull) {
        g.write8(c.r[v1].w[0] + 163u, 0u);
        g.cycles(1);
    } else {
        // Opciones de 528 bytes: limpia el bit 0 y enciende el bit 1 de +488.
        for (;;) {
            const std::uint32_t off = (c.r[a1].w[0] & 65535u) * 528u;
            li(c, a0, off);
            li(c, a1, c.r[a1].w[0] + 1u);
            std::uint32_t item = g.read32(c.r[v1].w[0] + 140u) + off;
            g.write16(item + 488u, u16(g.read16(item + 488u) & 65534u));
            item = g.read32(g.read32(self + menu_abre_ventana::ventana) + 140u) + off;
            c.r[v0].d[0] = g.read16(item + 488u) | 2u;
            g.write16(item + 488u, u16(c.r[v0].w[0]));
            li(c, v1, g.read32(self + menu_abre_ventana::ventana));
            c.r[v0].d[0] = c.r[a1].w[0] < g.read16(c.r[v1].w[0] + 144u) ? 1ull : 0ull;
            g.cycles(21);
            if (c.r[v0].d[0] == 0ull) {
                break;
            }
            co_await g.loop(0x003B386Cu);
        }
        g.cycles(2);
        g.write8(c.r[v1].w[0] + 163u, 0u);
    }
    li(c, a1, 1u);
    g.write8(g.read32(self + menu_abre_ventana::ventana) + 178u, 1u);
    g.write8(g.read32(self + menu_abre_ventana::ventana) + 177u, 1u);
    g.cycles(7);
    co_await g.invoke(fn::set_child_flag_byte_and_copy_vec4_002569D0, 0x003B3994u, g.read32(self + menu_abre_ventana::ventana));
    li(c, v0, g.read32(g.read32(c.r[gp].w[0] - gp_::puntero_estado_mapa_historia) + 68u));
    li(c, a1, g.read32(c.r[v0].w[0] + 68u));
    g.cycles(5);
    if (c.r[a1].d[0] != 0ull) {
        li(c, a1, c.r[a1].w[0] + 672u);
        g.cycles(1);
    }
    g.cycles(2);
    co_await g.invoke(fn::set_state_2_then_methods_0025A0F0, 0x003B39B4u, g.read32(self + menu_abre_ventana::ventana), c.r[a1].d[0]);
    g.cycles(2);
    g.write8(self + 160u, 0u);
    co_await g.loop(0x003B3694u);
    li(c, v1, 1u);
    g.write8(self + menu_abre_ventana::ventana_visible, 1u);
    g.cycles(4);
    g.write8(self + 168u, 0u);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_003B7270: dialogo de confirmacion por estados en +0 (u16). 0: espera screen_fade_is_done_00188A10, arma dos textos con
// file_request_entry_002219F0/file_request_entry_00221930/set_word_at_0_return_self_00221920/u16_table_entry_offset_address_00221900 (el segundo con 1 o 2 segun +104), crea el menu de 188 bytes
// en +60 (construct_00258030, menu_list_construct_00255B20, metodo +128) y el bloque de 12 bytes en +108. 1: lee la opcion int16 +180
// del menu y fija +100/+92 (-1: 4/6; 1: 3 o 2 y 5; 0: 1 o 0 y 3); si el menu no termino llama input_match_u16_pair_sequence_003C28F0 con
// las teclas y al terminar pone +112 y toca el sonido 9. 2: espera el metodo +120, libera menu y bloque, copia +92 a
// +88 y vuelve al estado 0.
Task story_confirm_dialog_3b7270(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t frame = c.r[sp].w[0];
    const std::uint32_t self = c.r[a0].w[0];
    g.cycles(8);
    co_await g.invoke(fn::get_pads_00135C90, 0x003B7290u);  // get_pads_00135C90
    g.cycles(3);
    co_await g.invoke(fn::pad_get_pressed_0013B180, 0x003B729Cu, c.r[v0].d[0], 0xFFFFFFFFu);  // pad_get_pressed_0013B180
    g.cycles(2);
    const std::uint64_t pressed = c.r[v0].d[0] & 65535ull;
    co_await g.invoke(fn::get_pads_00135C90, 0x003B72A4u);  // get_pads_00135C90
    g.cycles(3);
    co_await g.invoke(fn::pad_get_held_0013B1E0, 0x003B72B0u, c.r[v0].d[0], 0xFFFFFFFFu);
    const std::uint32_t state = g.read16(self);
    c.r[v1].d[0] = state;
    li(c, a3, 2u);
    g.cycles(4);
    c.r[a2].d[0] = c.r[v0].d[0] & 65535ull;
    if (state == 2u) {
        // Estado 2: cierra el menu cuando el metodo +120 lo permite.
        li(c, a0, g.read32(self + 60u));
        std::uint32_t fn = g.read32(g.read32(c.r[a0].w[0] + 56u) + 120u);
        g.cycles(5);
        co_await g.invoke(fn, 0x003B7584u, c.r[a0].d[0]);
        g.cycles(2);
        if (c.r[v0].d[0] == 0ull) {
            g.cycles(1);
            g.cycles(6);
            co_return c.r[v0].d[0];
        }
        li(c, a0, g.read32(self + 60u));
        g.cycles(3);
        if (c.r[a0].d[0] != 0ull) {
            fn = g.read32(g.read32(c.r[a0].w[0] + 56u) + 44u);
            g.cycles(4);
            co_await g.invoke(fn, 0x003B75A8u, c.r[a0].d[0], 1u);
        }
        g.write32(self + 60u, 0u);
        li(c, a0, g.read32(self + 108u));
        g.cycles(4);
        if (c.r[a0].d[0] != 0ull) {
            g.write16(c.r[a0].w[0], 0u);
            g.write32(c.r[a0].w[0] + 4u, 0u);
            g.cycles(4);
            g.write8(c.r[a0].w[0] + 8u, 0u);
            co_await g.invoke(fn::operator_delete_00100400, 0x003B75C8u, c.r[a0].d[0]);
        }
        g.write32(self + 108u, 0u);
        c.r[v1].d[0] = 65535ull;
        li(c, a0, g.read32(self + 92u));
        g.write32(self + 88u, c.r[a0].w[0]);
        g.write16(self, 0u);
        g.write32(self + 96u, 0u);
        g.write32(self + 92u, 65535u);
        g.cycles(7);
    } else {
        li(c, a1, 1u);
        g.cycles(3);
        if (state == 1u) {
            // Estado 1: menu activo.
            li(c, a0, g.read32(self + 60u));
            c.r[v1].d[0] = g.read8(c.r[a0].w[0] + 176u);
            g.cycles(4);
            if (c.r[v1].d[0] == 0ull) {
                li(c, a0, g.read32(self + 108u));
                c.r[v1].d[0] = g.read8(c.r[a0].w[0] + 8u);
                g.cycles(4);
                if (c.r[v1].d[0] == 0ull) {
                    c.r[v1].d[0] = g.read8(self + 112u);
                    g.cycles(3);
                    if (c.r[v1].d[0] == 0ull) {
                        g.cycles(2);
                        co_await g.invoke(fn::input_match_u16_pair_sequence_003C28F0, 0x003B7664u, c.r[a0].d[0], pressed);
                        li(c, v1, g.read32(self + 108u));
                        c.r[v1].d[0] = g.read8(c.r[v1].w[0] + 8u);
                        g.cycles(4);
                        if (c.r[v1].d[0] != 0ull) {
                            li(c, v0, 1u);
                            g.cycles(3);
                            g.write8(self + 112u, 1u);
                            co_await g.invoke(fn::get_game_001363C0, 0x003B7680u);  // get_game_001363C0
                            g.cycles(2);
                            co_await g.invoke(fn::get_game_001363C0, 0x003B7688u);  // get_game_001363C0
                            g.cycles(5);
                            co_await g.invoke(fn::sound_bank_play_001CC8C0, 0x003B769Cu,
                                              g.read32(c.r[v0].w[0] + juego::banco_sonidos), 9u, 127u, 64u);
                            g.cycles(2);
                            co_await g.loop(0x003B75E4u);
                            g.cycles(2);
                            g.cycles(6);
                            co_return c.r[v0].d[0];
                        }
                    }
                }
                g.cycles(1);
                g.cycles(6);
                co_return c.r[v0].d[0];
            }
            const std::int16_t choice = i16(g.read16(c.r[a0].w[0] + 180u));
            c.r[a0].sd[0] = choice;
            li(c, v1, 0xFFFFFFFFu);
            g.cycles(4);
            bool counted = true;
            if (choice == -1) {
                li(c, a0, 4u);
                li(c, v1, 6u);
                g.write32(self + 100u, 4u);
                g.write32(self + 92u, 6u);
                g.cycles(4);
            } else {
                g.cycles(2);
                if (choice == 1) {
                    c.r[v1].d[0] = g.read8(self + 112u);
                    g.cycles(3);
                    if (c.r[v1].d[0] != 0ull) {
                        li(c, v1, 3u);
                        g.cycles(3);
                        g.write32(self + 100u, 3u);
                    } else {
                        g.write32(self + 100u, c.r[a3].w[0]);
                        g.cycles(1);
                    }
                    li(c, v1, 5u);
                    g.cycles(3);
                    g.write32(self + 92u, 5u);
                } else {
                    g.cycles(2);
                    if (choice != 0) {
                        g.cycles(2);
                        counted = false;
                    } else {
                        c.r[v1].d[0] = g.read8(self + 112u);
                        g.cycles(3);
                        if (c.r[v1].d[0] != 0ull) {
                            g.cycles(2);
                            g.write32(self + 100u, c.r[a1].w[0]);
                        } else {
                            g.write32(self + 100u, 0u);
                            g.cycles(1);
                        }
                        li(c, v1, 3u);
                        g.cycles(3);
                        g.write32(self + 92u, 3u);
                    }
                }
            }
            c.r[v1].d[0] = g.read16(self);
            if (counted) {
                g.cycles(1);
            }
            li(c, v1, c.r[v1].w[0] + 1u);
            g.cycles(3);
            g.write16(self, u16(c.r[v1].w[0]));
        } else {
            g.cycles(2);
            if (state != 0u) {
                g.cycles(2);
            } else {
                // Estado 0: espera screen_fade_is_done_00188A10 y arma el dialogo.
                g.cycles(2);
                co_await g.invoke(fn::screen_fade_is_done_00188A10, 0x003B72E4u, g.read32(self + 76u));
                c.r[v1].d[0] = c.r[v0].d[0] & 255ull;
                g.cycles(3);
                if (c.r[v1].d[0] == 0ull) {
                    g.cycles(1);
                    g.cycles(6);
                    co_return c.r[v0].d[0];
                }
                const std::uint64_t flag = g.read8(self + 104u);
                g.cycles(4);
                co_await g.invoke(fn::forward_member84_003B6A90, 0x003B7300u, g.read32(self + 68u), 0u);
                g.write32(frame + 124u, c.r[v0].w[0]);
                li(c, v1, frame + 104u);
                g.cycles(4);
                li(c, v0, 12u);
                for (;;) {
                    g.write8(c.r[v1].w[0], 0u);
                    li(c, v0, c.r[v0].w[0] - 1u);
                    li(c, v1, c.r[v1].w[0] + 1u);
                    g.cycles(7);
                    if (c.r[v0].d[0] == 0ull) {
                        break;
                    }
                    co_await g.loop(0x003B7310u);
                }
                std::uint64_t num = g.read16(c.r[gp].w[0] - gp_::idioma_textos);
                g.cycles(4);
                co_await g.invoke(fn::file_request_entry_002219F0, 0x003B733Cu, frame + 124u, num);
                g.cycles(3);
                co_await g.invoke(fn::file_request_entry_002219F0, 0x003B7348u, frame + 124u, num);
                g.cycles(3);
                co_await g.invoke(fn::file_request_entry_00221930, 0x003B7354u, frame + 124u, num);
                g.cycles(3);
                co_await g.invoke(fn::set_word_at_0_return_self_00221920, 0x003B7360u, frame + 120u, c.r[v0].d[0]);
                g.cycles(3);
                co_await g.invoke(fn::u16_table_entry_offset_address_00221900, 0x003B736Cu, frame + 120u, 0u);
                num = g.read16(c.r[gp].w[0] - gp_::idioma_textos);
                g.write32(frame + 104u, c.r[v0].w[0]);
                li(c, v0, 2u);
                const std::uint64_t which = flag == 0ull ? 2ull : 1ull;
                g.cycles(8);
                co_await g.invoke(fn::file_request_entry_002219F0, 0x003B738Cu, frame + 124u, num);
                g.cycles(3);
                co_await g.invoke(fn::file_request_entry_002219F0, 0x003B7398u, frame + 124u, num);
                g.cycles(3);
                co_await g.invoke(fn::file_request_entry_00221930, 0x003B73A4u, frame + 124u, num);
                g.cycles(3);
                co_await g.invoke(fn::set_word_at_0_return_self_00221920, 0x003B73B0u, frame + 116u, c.r[v0].d[0]);
                g.cycles(3);
                co_await g.invoke(fn::u16_table_entry_offset_address_00221900, 0x003B73BCu, frame + 116u, which & 65535ull);
                g.write32(frame + 108u, c.r[v0].w[0]);
                g.cycles(3);
                co_await g.invoke(fn::operator_new_00100590, 0x003B73C8u, 188u);
                g.cycles(2);
                const std::uint64_t menu = c.r[v0].d[0];
                if (menu != 0ull) {
                    g.cycles(2);
                    co_await g.invoke(fn::construct_00258030, 0x003B75F4u, menu);
                    const std::uint32_t m = u32(menu);
                    g.write32(m + 56u, 0x004C9830u);
                    g.write32(m + 20u, dato::tv_tarea_hija_menu_historia);
                    li(c, v1, dato::tv_tarea_panel_historia);
                    li(c, v0, dato::tv_menu_lista_de_sprites);
                    g.write32(m + 36u, dato::tv_tarea_panel_historia);
                    g.cycles(13);
                    g.write32(m + 72u, dato::tv_menu_lista_de_sprites);
                    co_await g.loop(0x003B73D0u);
                }
                g.write32(self + 60u, u32(menu));
                g.cycles(9);
                co_await g.invoke(fn::menu_list_construct_00255B20, 0x003B73F4u, g.read32(self + 60u), frame + 104u, 2u, 0u, 1u, 2u,
                                  0u);
                g.write32(frame + 80u, 0u);
                g.write32(frame + 88u, f32(500.0f));
                li(c, v0, f32(1.0f));
                g.write32(frame + 84u, 0u);
                g.write32(frame + 92u, f32(1.0f));
                li(c, a0, g.read32(self + 60u));
                std::uint32_t fn = g.read32(g.read32(c.r[a0].w[0] + 56u) + 128u);
                g.cycles(11);
                co_await g.invoke(fn, 0x003B7420u, c.r[a0].d[0], frame + 80u);
                g.cycles(2);
                co_await g.invoke(fn::get_word_108_112_by_mode_0025A180, 0x003B7428u, g.read32(self + 60u));
                g.cycles(2);
                if (c.r[v0].d[0] != 0ull) {
                    g.cycles(2);
                    co_await g.invoke(fn::center_window_horizontally_0025C320, 0x003B7438u, c.r[v0].d[0]);
                }
                g.cycles(2);
                co_await g.invoke(fn::get_word_108_112_by_mode_0025A180, 0x003B7440u, g.read32(self + 60u));
                g.cycles(2);
                if (c.r[v0].d[0] != 0ull) {
                    g.cycles(2);
                    co_await g.invoke(fn::center_window_vertically_0025C270, 0x003B7450u, c.r[v0].d[0]);
                }
                g.cycles(2);
                co_await g.invoke(fn::get_game_001363C0, 0x003B7458u);  // get_game_001363C0
                li(c, a1, g.read32(c.r[v0].w[0] + juego::camara_principal));
                g.cycles(3);
                if (c.r[a1].d[0] != 0ull) {
                    li(c, a1, c.r[a1].w[0] + camara::gestor_tareas);
                    g.cycles(1);
                }
                g.cycles(2);
                co_await g.invoke(fn::set_state_2_then_methods_0025A0F0, 0x003B7470u, g.read32(self + 60u), c.r[a1].d[0]);
                g.cycles(2);
                if (flag != 0ull) {
                    li(c, v0, g.read32(self + 60u));
                    g.cycles(4);
                    co_await g.invoke(fn::menu_list_set_cursor_index_00138900, 0x003B7638u, c.r[v0].w[0] + 164u, 1u);
                    g.cycles(2);
                    co_await g.loop(0x003B7484u);
                } else {
                    li(c, v0, g.read32(g.read32(self + 60u) + 184u));
                    g.write8(c.r[v0].w[0] + 1u, 0u);
                    g.cycles(3);
                }
                g.cycles(2);
                co_await g.invoke(fn::operator_new_00100590, 0x003B748Cu, 12u);
                g.cycles(2);
                if (c.r[v0].d[0] != 0ull) {
                    g.write16(c.r[v0].w[0], 0u);
                    g.write32(c.r[v0].w[0] + 4u, 0u);
                    g.write8(c.r[v0].w[0] + 8u, 0u);
                    g.cycles(3);
                }
                g.write32(self + 108u, c.r[v0].w[0]);
                li(c, v1, 0x00480900u);
                li(c, a0, g.read32(self + 108u));
                g.write32(c.r[a0].w[0] + 4u, 0x00480900u);
                g.write16(c.r[a0].w[0], 0u);
                g.write8(c.r[a0].w[0] + 8u, 0u);
                li(c, v1, g.read16(self) + 1u);
                g.cycles(11);
                g.write16(self, u16(c.r[v1].w[0]));
            }
        }
    }
    g.cycles(2);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_00375470: paso de la leccion del tutorial (tutorial::paso_leccion, u16). Paso 0: reinicia los dos equipos
// del combate (team_get_fighter_0028A510, fighter_enter_guard_010F_0029B740(.., 0, 1), fighter_enter_idle_0100_0029DE50 con f12 = 4.0), fight_camera_start_mode_10_00284E50 sobre la camara,
// combat_reset_fighters_for_round_00280420 y update_flags_of_three_children_00292140 sobre el hud; pone +104 = 0, +106 = 5, llama a tutorial_show_text_00375BB0(a0, +104, 0) y avanza
// el paso. Paso 1: si la ventana de texto tiene el bit 0 de banderas, cierra el flujo +100 (update_fade_001CF3B0 sobre la
// entrada de 40 bytes del reproductor de flujos) y deja +100 = -1; suma 1 a +104 y, si pasa de +106, llama al
// metodo +376 de la ventana y avanza el paso; si no, tutorial_show_text_00375BB0(a0, +104, 2). Paso 2: si el metodo +364 de la
// ventana da distinto de 0 crea un menu de 188 bytes (construct_00258030, vtables 0x4C9830/38/44/80) en +92, arma dos
// textos (file_request_entry_002219F0/221930/221920/221900 con 6 y 7) y lo abre (menu_list_construct_00255B20, get_word_108_112_by_mode_0025A180, center_window_horizontally_0025C320,
// center_window_vertically_0025C270, set_state_2_then_methods_0025A0F0) y avanza el paso. Paso 3: si el metodo +120 del menu da distinto de 0 elige la
// leccion 4 (opcion +180 == 1) o 3, pone el paso 0, reinicia los luchadores de los dos equipos (team_get_fighter_0028A510 y
// fighter_status_initialize_gauges_002B49A0), libera el menu (metodo +44 con 1) y borra +92.
Task tutorial_step_01_ask_to_watch_00375470(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = c.r[a0].w[0];
    const std::uint64_t self64 = c.r[a0].d[0];
    li(c, v1, paso_leccion::espera_opcion_menu);
    c.r[a0].d[0] = g.read16(self + tutorial::paso_leccion);
    g.cycles(10);
    if (c.r[a0].d[0] != c.r[v1].d[0]) {
        li(c, v1, paso_leccion::espera_cierre_ventana);
        g.cycles(3);
        if (c.r[a0].d[0] != c.r[v1].d[0]) {
            li(c, v1, paso_leccion::avanza_dialogo);
            g.cycles(3);
            if (c.r[a0].d[0] != c.r[v1].d[0]) {
                g.cycles(2);
                if (c.r[a0].d[0] != paso_leccion::muestra_textos_iniciales) {
                    g.cycles(2);
                } else {
                    // paso 0
                    li(c, v0, g.read32(self + tutorial::partida));
                    li(c, v0, g.read32(c.r[v0].w[0] + partida::combate));
                    g.cycles(5);
                    co_await g.invoke(fn::team_get_fighter_0028A510, 0x003754D4u, c.r[v0].w[0] + combate::equipos, 0u);
                    g.cycles(4);
                    co_await g.invoke(fn::fighter_enter_guard_010F_0029B740, 0x003754E4u, c.r[v0].d[0], 0u, 1u);
                    li(c, v0, g.read32(self + tutorial::partida));
                    li(c, v0, g.read32(c.r[v0].w[0] + partida::combate));
                    g.cycles(5);
                    co_await g.invoke(fn::team_get_fighter_0028A510, 0x003754F8u, c.r[v0].w[0] + combate::equipo_segundo, 0u);
                    {
                        const std::uint64_t team = c.r[v0].d[0];
                        li(c, v0, f32(4.0f));
                        c.f[12] = f32(4.0f);
                        g.cycles(5);
                        co_await g.invoke(fn::fighter_enter_idle_0100_0029DE50, 0x0037550Cu, team, 0u);
                    }
                    li(c, v0, g.read32(self + tutorial::partida));
                    li(c, v0, g.read32(c.r[v0].w[0] + partida::combate));
                    g.cycles(5);
                    co_await g.invoke(fn::team_get_fighter_0028A510, 0x00375520u, c.r[v0].w[0] + combate::equipos, 0u);
                    {
                        const std::uint64_t team = c.r[v0].d[0];
                        li(c, v0, g.read32(self + tutorial::partida));
                        li(c, v0, g.read32(c.r[v0].w[0] + partida::combate));
                        g.cycles(5);
                        co_await g.invoke(fn::fight_camera_start_mode_10_00284E50, 0x00375534u, c.r[v0].w[0] + combate::camara_pelea, team);
                    }
                    li(c, v0, g.read32(self + tutorial::partida));
                    g.cycles(3);
                    co_await g.invoke(fn::combat_reset_fighters_for_round_00280420, 0x00375540u, g.read32(c.r[v0].w[0] + partida::combate));
                    li(c, v0, g.read32(self + tutorial::partida));
                    li(c, v0, g.read32(c.r[v0].w[0] + partida::combate));
                    g.cycles(4);
                    co_await g.invoke(fn::update_flags_of_three_children_00292140, 0x00375550u, g.read32(c.r[v0].w[0] + combate::hud));
                    g.write16(self + tutorial::texto_actual, 0u);
                    li(c, v0, 5u);
                    g.write16(self + tutorial::texto_final, 5u);
                    g.cycles(7);
                    co_await g.invoke(fn::tutorial_show_text_00375BB0, 0x0037556Cu, self64, g.read16(self + tutorial::texto_actual), 0u);
                    li(c, v1, u32(g.read16(self + tutorial::paso_leccion)) + 1u);
                    g.cycles(4);
                    g.write16(self + tutorial::paso_leccion, u16(c.r[v1].w[0]));
                }
            } else {
                // paso 1
                li(c, v1, g.read32(self + tutorial::ventana_texto));
                c.r[v1].d[0] = g.read8(c.r[v1].w[0] + ventana_texto::banderas) & 1ull;
                const bool listo = c.r[v1].d[0] != 0ull;
                g.cycles(6);
                if (listo) {
                    li(c, a0, g.read32(self + tutorial::indice_voz));
                    li(c, v1, 0xFFFFFFFFu);
                    g.cycles(4);
                    if (c.r[a0].d[0] != c.r[v1].d[0]) {
                        g.write32(c.r[sp].w[0] + 92u, 0u);
                        g.cycles(3);
                        const std::uint64_t flujo = word(g.read32(self + tutorial::indice_voz));
                        co_await g.invoke(fn::get_game_001363C0, 0x003755B0u);
                        g.cycles(2);
                        co_await g.invoke(fn::get_game_001363C0, 0x003755B8u);
                        g.cycles(2);
                        li(c, v1, g.read32(c.r[v0].w[0] + juego::reproductor_flujos));
                        if (i64(flujo) >= 0) {
                            li(c, v0, g.read32(c.r[v1].w[0] + 4u));
                            li(c, v1, u32(flujo) * 40u);
                            g.cycles(7);
                            co_await g.invoke(fn::update_fade_001CF3B0, 0x00375888u, c.r[v0].w[0] + c.r[v1].w[0],
                                              c.r[sp].w[0] + 92u);
                            g.cycles(2);
                            li(c, v1, 0xFFFFFFFFu);
                            co_await g.loop(0x003755C4u);
                        } else {
                            li(c, v1, 0xFFFFFFFFu);
                            g.cycles(1);
                        }
                        g.write32(self + tutorial::indice_voz, c.r[v1].w[0]);
                        g.cycles(1);
                    }
                }
                g.cycles(2);
                if (!listo) {
                    g.cycles(6);
                    co_return c.r[v0].d[0];
                }
                li(c, v0, u32(g.read16(self + tutorial::texto_actual)) + 1u);
                g.write16(self + tutorial::texto_actual, u16(c.r[v0].w[0]));
                c.r[v1].d[0] = c.r[v0].d[0] & 65535ull;
                c.r[v0].d[0] = g.read16(self + tutorial::texto_final);
                g.cycles(8);
                if (c.r[v0].sd[0] < c.r[v1].sd[0]) {
                    li(c, a0, g.read32(self + tutorial::ventana_texto));
                    const std::uint32_t method =
                        g.read32(g.read32(c.r[a0].w[0] + ventana_texto::tabla_virtual) + 376u);
                    g.cycles(5);
                    co_await g.invoke(method, 0x003758A4u);
                    li(c, v1, u32(g.read16(self + tutorial::paso_leccion)) + 1u);
                    g.cycles(4);
                    g.write16(self + tutorial::paso_leccion, u16(c.r[v1].w[0]));
                    co_await g.loop(0x00375864u);
                } else {
                    g.cycles(4);
                    co_await g.invoke(fn::tutorial_show_text_00375BB0, 0x00375600u, self64, g.read16(self + tutorial::texto_actual), 2u);
                    g.cycles(2);
                }
            }
        } else {
            // paso 2
            li(c, a0, g.read32(self + tutorial::ventana_texto));
            const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + ventana_texto::tabla_virtual) + 364u);
            g.cycles(5);
            co_await g.invoke(method, 0x0037561Cu);
            g.cycles(2);
            if (c.r[v0].d[0] == 0ull) {
                g.cycles(6);
                co_return c.r[v0].d[0];
            }
            g.cycles(2);
            co_await g.invoke(fn::operator_new_00100590, 0x0037562Cu, 188u);
            g.cycles(2);
            const std::uint64_t menu = c.r[v0].d[0];
            if (menu != 0ull) {
                const std::uint32_t m = u32(menu);
                g.cycles(2);
                co_await g.invoke(fn::construct_00258030, 0x003758BCu, menu);
                g.write32(m + 56u, 0x004D0000u - 26576u);
                g.write32(m + 20u, 0x004D0000u - 26568u);
                li(c, v1, 0x004D0000u - 26556u);
                li(c, v0, 0x004D0000u - 26496u);
                g.write32(m + 36u, c.r[v1].w[0]);
                g.cycles(13);
                g.write32(m + 72u, c.r[v0].w[0]);
                co_await g.loop(0x00375634u);
            }
            li(c, v1, c.r[sp].w[0] + 72u);
            g.write32(self + tutorial::menu_opciones, u32(menu));
            g.cycles(4);
            li(c, v0, 12u);
            if (c.r[v1].d[0] != 0ull) {
                for (;;) {
                    g.write8(c.r[v1].w[0], 0u);
                    li(c, v0, c.r[v0].w[0] - 1u);
                    li(c, v1, c.r[v1].w[0] + 1u);
                    g.cycles(7);
                    if (c.r[v0].d[0] == 0ull) {
                        break;
                    }
                    co_await g.loop(0x00375644u);
                }
            }
            for (int pass = 0; pass < 2; ++pass) {
                const std::uint32_t backs[5] = {
                    pass == 0 ? 0x00375674u : 0x003756BCu, pass == 0 ? 0x00375680u : 0x003756C8u,
                    pass == 0 ? 0x0037568Cu : 0x003756D4u, pass == 0 ? 0x00375698u : 0x003756E0u,
                    pass == 0 ? 0x003756A4u : 0x003756ECu};
                const std::uint32_t buffer = c.r[sp].w[0] + (pass == 0 ? 88u : 84u);
                const std::uint64_t id = g.read16(c.r[gp].w[0] - gp_::idioma_textos);
                const std::uint64_t list = word(g.read32(self + tutorial::lista_archivos_textos));
                g.cycles(pass == 0 ? 5 : 6);
                co_await g.invoke(fn::file_request_entry_002219F0, backs[0], list, id);
                g.cycles(3);
                co_await g.invoke(fn::file_request_entry_002219F0, backs[1], list, id);
                g.cycles(3);
                co_await g.invoke(fn::file_request_entry_00221930, backs[2], list, id);
                g.cycles(3);
                co_await g.invoke(fn::set_word_at_0_return_self_00221920, backs[3], buffer, c.r[v0].d[0]);
                g.cycles(3);
                co_await g.invoke(fn::u16_table_entry_offset_address_00221900, backs[4], buffer, pass == 0 ? 6u : 7u);
                g.write32(c.r[sp].w[0] + (pass == 0 ? 72u : 76u), c.r[v0].w[0]);
            }
            li(c, v0, g.read32(self + tutorial::partida));
            li(c, v0, g.read32(c.r[v0].w[0] + partida::combate));
            g.cycles(11);
            co_await g.invoke(fn::menu_list_construct_00255B20, 0x00375718u, g.read32(self + tutorial::menu_opciones), c.r[sp].w[0] + 72u, 2u, 0xFFFFFFFFu,
                              1u, 2u, g.read32(c.r[v0].w[0] + 1152u));
            li(c, v0, g.read32(self + tutorial::menu_opciones));
            li(c, v1, 1u);
            g.write8(c.r[v0].w[0] + 178u, 1u);
            g.cycles(5);
            co_await g.invoke(fn::get_word_108_112_by_mode_0025A180, 0x0037572Cu, g.read32(self + tutorial::menu_opciones));
            g.cycles(2);
            if (c.r[v0].d[0] != 0ull) {
                g.cycles(2);
                co_await g.invoke(fn::center_window_horizontally_0025C320, 0x0037573Cu, c.r[v0].d[0]);
            }
            g.cycles(2);
            co_await g.invoke(fn::get_word_108_112_by_mode_0025A180, 0x00375744u, g.read32(self + tutorial::menu_opciones));
            g.cycles(2);
            if (c.r[v0].d[0] != 0ull) {
                g.cycles(2);
                co_await g.invoke(fn::center_window_vertically_0025C270, 0x00375754u, c.r[v0].d[0]);
            }
            g.cycles(2);
            co_await g.invoke(fn::get_game_001363C0, 0x0037575Cu);
            li(c, a1, g.read32(c.r[v0].w[0] + juego::camara_principal));
            g.cycles(3);
            if (c.r[a1].d[0] != 0ull) {
                li(c, a1, c.r[a1].w[0] + camara::gestor_tareas);
                g.cycles(1);
            }
            g.cycles(2);
            li(c, a0, g.read32(self + tutorial::menu_opciones));
            co_await g.invoke(fn::set_state_2_then_methods_0025A0F0, 0x00375774u);
            li(c, v1, u32(g.read16(self + tutorial::paso_leccion)) + 1u);
            g.cycles(4);
            g.write16(self + tutorial::paso_leccion, u16(c.r[v1].w[0]));
        }
    } else {
        // paso 3
        li(c, a0, g.read32(self + tutorial::menu_opciones));
        const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + 56u) + 120u);
        g.cycles(5);
        co_await g.invoke(method, 0x00375798u);
        g.cycles(2);
        if (c.r[v0].d[0] == 0ull) {
            g.cycles(6);
            co_return c.r[v0].d[0];
        }
        li(c, v1, g.read32(self + tutorial::menu_opciones));
        li(c, v0, 1u);
        c.r[v1].sd[0] = i16(g.read16(c.r[v1].w[0] + 180u));
        g.cycles(5);
        const bool otra = c.r[v1].d[0] != c.r[v0].d[0];
        const std::uint32_t backs[4] = {otra ? 0x003757D4u : 0x00375820u, otra ? 0x003757DCu : 0x00375828u,
                                        otra ? 0x003757F0u : 0x0037583Cu, otra ? 0x003757F8u : 0x00375844u};
        li(c, v0, otra ? 3u : 4u);
        c.r[a1].d[0] = 0ull;
        g.write16(self + tutorial::leccion, u16(c.r[v0].w[0]));
        g.write16(self + tutorial::paso_leccion, paso_leccion::muestra_textos_iniciales);
        li(c, v0, g.read32(self + tutorial::partida));
        li(c, v0, g.read32(c.r[v0].w[0] + partida::combate));
        g.cycles(8);
        co_await g.invoke(fn::team_get_fighter_0028A510, backs[0], c.r[v0].w[0] + combate::equipos, 0u);
        g.cycles(2);
        li(c, a0, c.r[v0].w[0] + luchador::estado);
        co_await g.invoke(fn::fighter_status_initialize_gauges_002B49A0, backs[1]);
        li(c, v0, g.read32(self + tutorial::partida));
        li(c, v0, g.read32(c.r[v0].w[0] + partida::combate));
        g.cycles(5);
        co_await g.invoke(fn::team_get_fighter_0028A510, backs[2], c.r[v0].w[0] + combate::equipo_segundo, 0u);
        g.cycles(2);
        li(c, a0, c.r[v0].w[0] + luchador::estado);
        co_await g.invoke(fn::fighter_status_initialize_gauges_002B49A0, backs[3]);
        if (otra) {
            g.cycles(2);
            li(c, a0, g.read32(self + tutorial::menu_opciones));
        } else {
            li(c, a0, g.read32(self + tutorial::menu_opciones));
            g.cycles(1);
        }
        g.cycles(2);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t release = g.read32(g.read32(c.r[a0].w[0] + 56u) + 44u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(release, 0x00375860u);
        }
        g.write32(self + tutorial::menu_opciones, 0u);
        g.cycles(1);
    }
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_003998F0: arma el panel del mapa de historia. Pone +64 = 0, crea un objeto de 880 bytes (construct_0025BEF0) en +60
// y lo configura con el texto 46 del gestor global (get_nested_offset_table_entry_00379C70/get_child_60_word_144_00379B40, metodos +84, +20 con el par
// 176.0/178.0 en pila y +36 con f12 = +64), luego sus metodos +88 y +100. Crea dos pares de imagen (64 bytes,
// texture_construct_0014D5C0, guardada en +168/+176) y ventana (384 bytes, sprite_construct_0014C240) en +164/+172 con los textos 15 y 62
// (texture_setup_from_tim_header_0014CD50); la primera ventana queda en 160.0/120.0. Crea un objeto de 208 bytes (scene_task_construct_with_method_tables_001496E0) en +180
// (sprite_slot_table_construct_vertex_buffers_00149420 con 4), un arreglo de 3 elementos de 96 bytes (construct_new_array_001022A0) en +184 que inicializa con el texto 15
// (story_map_panel_create_textures_003AB950), pone +192 = 0 y en +188 el ancho de la entrada actual de la tabla 0x47F420 (o 0.0 si no hay).
// Limpia el byte +160.
Task story_map_panel_init_003998F0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = c.r[a0].w[0];
    std::uint64_t s0 = 0;
    g.write32(self + 64u, 0u);
    g.cycles(10);
    co_await g.invoke(fn::operator_new_00100590, 0x00399918u, 880u);
    g.cycles(2);
    s0 = c.r[v0].d[0];
    if (s0 != 0ull) {
        g.cycles(2);
        co_await g.invoke(fn::construct_0025BEF0, 0x00399928u, s0);
    }
    g.write32(self + 60u, u32(s0));
    li(c, v0, g.read32(c.r[gp].w[0] - gp_::puntero_estado_mapa_historia));
    s0 = word(g.read32(c.r[v0].w[0] + escena_historia::tarea_unidades));
    g.cycles(6);
    co_await g.invoke(fn::get_nested_offset_table_entry_00379C70, 0x00399940u, s0, 46u);
    {
        const std::uint64_t mgr = s0;
        g.cycles(3);
        s0 = c.r[v0].d[0];
        co_await g.invoke(fn::get_child_60_word_144_00379B40, 0x0039994Cu, mgr);
    }
    {
        const std::uint32_t obj = g.read32(self + 60u);
        const std::uint32_t fn = g.read32(g.read32(obj + 36u) + 84u);
        g.cycles(6);
        co_await g.invoke(fn, 0x00399964u, obj, s0, c.r[v0].d[0]);
    }
    li(c, v1, f32(192.0f));
    li(c, v0, f32(176.0f));
    g.write32(c.r[sp].w[0] + 88u, f32(192.0f));
    g.write32(c.r[sp].w[0] + 92u, f32(176.0f));
    {
        const std::uint32_t obj = g.read32(self + 60u);
        const std::uint32_t fn = g.read32(g.read32(obj + 36u) + 20u);
        g.cycles(9);
        co_await g.invoke(fn, 0x00399988u, obj, c.r[sp].w[0] + 88u);
    }
    {
        const std::uint32_t obj = g.read32(self + 60u);
        const std::uint32_t fn = g.read32(g.read32(obj + 36u) + 36u);
        g.cycles(5);
        c.f[12] = g.read32(self + 64u);
        co_await g.invoke(fn, 0x0039999Cu, obj);
    }
    li(c, v0, g.read32(c.r[gp].w[0] - gp_::puntero_estado_mapa_historia));
    li(c, v0, g.read32(c.r[v0].w[0] + escena_historia::tarea_unidades));
    li(c, a1, g.read32(c.r[v0].w[0] + tarea_cuatro_unidades::vista_camara_a));
    g.cycles(5);
    if (c.r[a1].d[0] != 0ull) {
        g.cycles(2);
        li(c, a1, c.r[a1].w[0] + camara_2::gestor_tareas_dibujo);
    }
    // story_map_panel_init_003998F0 bloque 0x399C98: metodos +88 y +100 del objeto +60, imagen de 64 bytes
    {
        li(c, a0, g.read32(self + 60u));
        const std::uint32_t fn = g.read32(g.read32(c.r[a0].w[0] + 36u) + 88u);
        g.cycles(5);
        co_await g.invoke(fn, 0x00399CACu);
    }
    {
        const std::uint32_t obj = g.read32(self + 60u);
        const std::uint32_t fn = g.read32(g.read32(obj + 36u) + 100u);
        g.cycles(5);
        co_await g.invoke(fn, 0x00399CC0u, obj, 1u);
    }
    g.cycles(2);
    co_await g.invoke(fn::operator_new_00100590, 0x00399CC8u, 64u);
    g.cycles(2);
    s0 = c.r[v0].d[0];
    if (s0 == 0ull) {
        co_await g.loop(0x003999C0u);
    } else {
        g.cycles(2);
        co_await g.loop(0x003999B8u);
        g.cycles(2);
        co_await g.invoke(fn::texture_construct_0014D5C0, 0x003999C0u, s0);
    }
    // story_map_panel_init_003998F0 bloque 0x3999C0: primer par imagen/ventana
    g.write32(self + 168u, u32(s0));
    li(c, v0, g.read32(c.r[gp].w[0] - gp_::puntero_estado_mapa_historia));
    g.cycles(5);
    co_await g.invoke(fn::get_nested_offset_table_entry_00379C70, 0x003999D4u, g.read32(c.r[v0].w[0] + escena_historia::tarea_unidades), 15u);
    s0 = c.r[v0].d[0];
    li(c, v0, g.read32(c.r[gp].w[0] - gp_::puntero_estado_mapa_historia));
    g.cycles(4);
    co_await g.invoke(fn::get_child_60_word_144_00379B40, 0x003999E4u, g.read32(c.r[v0].w[0] + escena_historia::tarea_unidades));
    g.cycles(6);
    co_await g.invoke(fn::texture_setup_from_tim_header_0014CD50, 0x003999FCu, g.read32(self + 168u), s0, c.r[v0].d[0], s0, 0u);
    g.cycles(2);
    co_await g.invoke(fn::operator_new_00100590, 0x00399A04u, 384u);
    g.cycles(2);
    s0 = c.r[v0].d[0];
    if (s0 != 0ull) {
        g.cycles(3);
        co_await g.invoke(fn::sprite_construct_0014C240, 0x00399A18u, s0, 1u);
    }
    g.write32(self + 164u, u32(s0));
    {
        const std::uint32_t obj = g.read32(self + 164u);
        const std::uint32_t fn = g.read32(g.read32(obj + 8u) + 20u);
        g.cycles(6);
        co_await g.invoke(fn, 0x00399A30u, obj);
    }
    li(c, a1, g.read32(self + 168u));
    li(c, a0, f32(160.0f));
    li(c, v1, f32(120.0f));
    g.write32(g.read32(self + 164u) + 160u, c.r[a1].w[0]);
    g.write32(g.read32(self + 164u) + 164u, f32(160.0f));
    g.write32(g.read32(self + 164u) + 168u, f32(120.0f));
    li(c, v0, g.read32(self + 164u));
    c.f[0] = g.read32(c.r[v0].w[0] + 164u);
    g.write32(c.r[v0].w[0] + 180u, c.f[0]);
    li(c, v0, g.read32(self + 164u));
    c.f[0] = g.read32(c.r[v0].w[0] + 168u);
    g.write32(c.r[v0].w[0] + 184u, c.f[0]);
    li(c, v0, g.read32(c.r[gp].w[0] - gp_::puntero_estado_mapa_historia));
    li(c, v0, g.read32(c.r[v0].w[0] + escena_historia::tarea_unidades));
    li(c, a1, g.read32(c.r[v0].w[0] + tarea_cuatro_unidades::vista_camara_a));
    g.cycles(20);
    if (c.r[a1].d[0] != 0ull) {
        g.cycles(2);
        li(c, a1, c.r[a1].w[0] + camara_2::gestor_tareas_dibujo);
    }
    // story_map_panel_init_003998F0 bloque 0x399CD8: metodo +112 de la primera ventana, segunda imagen
    {
        li(c, a0, g.read32(self + 164u));
        const std::uint32_t fn = g.read32(g.read32(c.r[a0].w[0] + 8u) + 112u);
        g.cycles(5);
        co_await g.invoke(fn, 0x00399CECu);
    }
    li(c, v0, g.read32(self + 164u));
    {
        const std::uint32_t sub = g.read32(c.r[v0].w[0] + 12u);
        const std::uint32_t fn = g.read32(g.read32(sub + 16u) + 28u);
        g.cycles(6);
        co_await g.invoke(fn, 0x00399D04u, sub, 1u);
    }
    g.cycles(2);
    co_await g.invoke(fn::operator_new_00100590, 0x00399D0Cu, 64u);
    g.cycles(2);
    s0 = c.r[v0].d[0];
    if (s0 == 0ull) {
        co_await g.loop(0x00399A90u);
    } else {
        g.cycles(2);
        co_await g.loop(0x00399A88u);
        g.cycles(2);
        co_await g.invoke(fn::texture_construct_0014D5C0, 0x00399A90u, s0);
    }
    // story_map_panel_init_003998F0 bloque 0x399A90: segundo par imagen/ventana
    g.write32(self + 176u, u32(s0));
    li(c, v0, g.read32(c.r[gp].w[0] - gp_::puntero_estado_mapa_historia));
    g.cycles(5);
    co_await g.invoke(fn::get_nested_offset_table_entry_00379C70, 0x00399AA4u, g.read32(c.r[v0].w[0] + escena_historia::tarea_unidades), 62u);
    s0 = c.r[v0].d[0];
    li(c, v0, g.read32(c.r[gp].w[0] - gp_::puntero_estado_mapa_historia));
    g.cycles(4);
    co_await g.invoke(fn::get_child_60_word_144_00379B40, 0x00399AB4u, g.read32(c.r[v0].w[0] + escena_historia::tarea_unidades));
    g.cycles(6);
    co_await g.invoke(fn::texture_setup_from_tim_header_0014CD50, 0x00399ACCu, g.read32(self + 176u), s0, c.r[v0].d[0], s0, 0u);
    g.cycles(2);
    co_await g.invoke(fn::operator_new_00100590, 0x00399AD4u, 384u);
    g.cycles(2);
    s0 = c.r[v0].d[0];
    if (s0 != 0ull) {
        g.cycles(3);
        co_await g.invoke(fn::sprite_construct_0014C240, 0x00399AE8u, s0, 1u);
    }
    g.write32(self + 172u, u32(s0));
    {
        const std::uint32_t obj = g.read32(self + 172u);
        const std::uint32_t fn = g.read32(g.read32(obj + 8u) + 20u);
        g.cycles(6);
        co_await g.invoke(fn, 0x00399B00u, obj);
    }
    li(c, v1, g.read32(self + 176u));
    li(c, v0, g.read32(self + 172u));
    g.write32(c.r[v0].w[0] + 160u, c.r[v1].w[0]);
    li(c, v0, g.read32(c.r[gp].w[0] - gp_::puntero_estado_mapa_historia));
    li(c, v0, g.read32(c.r[v0].w[0] + escena_historia::tarea_unidades));
    li(c, a1, g.read32(c.r[v0].w[0] + tarea_cuatro_unidades::vista_camara_a));
    g.cycles(8);
    if (c.r[a1].d[0] != 0ull) {
        g.cycles(2);
        li(c, a1, c.r[a1].w[0] + camara_2::gestor_tareas_dibujo);
    }
    // story_map_panel_init_003998F0 bloque 0x399D1C: metodo +112 de la segunda ventana, objeto de 208 bytes
    {
        li(c, a0, g.read32(self + 172u));
        const std::uint32_t fn = g.read32(g.read32(c.r[a0].w[0] + 8u) + 112u);
        g.cycles(5);
        co_await g.invoke(fn, 0x00399D30u);
    }
    li(c, v0, g.read32(self + 172u));
    {
        const std::uint32_t sub = g.read32(c.r[v0].w[0] + 12u);
        const std::uint32_t fn = g.read32(g.read32(sub + 16u) + 28u);
        g.cycles(6);
        co_await g.invoke(fn, 0x00399D48u, sub, 1u);
    }
    g.cycles(2);
    co_await g.invoke(fn::operator_new_00100590, 0x00399D50u, 208u);
    g.cycles(2);
    s0 = c.r[v0].d[0];
    if (s0 == 0ull) {
        co_await g.loop(0x00399B30u);
    } else {
        g.cycles(2);
        co_await g.loop(0x00399B28u);
        g.cycles(2);
        co_await g.invoke(fn::scene_task_construct_with_method_tables_001496E0, 0x00399B30u, s0, 1u);
    }
    // story_map_panel_init_003998F0 bloque 0x399B30
    g.write32(self + 180u, u32(s0));
    g.cycles(4);
    co_await g.invoke(fn::sprite_slot_table_construct_vertex_buffers_00149420, 0x00399B40u, g.read32(self + 180u), 4u);
    li(c, v0, g.read32(c.r[gp].w[0] - gp_::puntero_estado_mapa_historia));
    li(c, v0, g.read32(c.r[v0].w[0] + escena_historia::tarea_unidades));
    li(c, a1, g.read32(c.r[v0].w[0] + tarea_cuatro_unidades::vista_camara_a));
    g.cycles(5);
    if (c.r[a1].d[0] != 0ull) {
        g.cycles(2);
        li(c, a1, c.r[a1].w[0] + camara_2::gestor_tareas_dibujo);
    }
    // story_map_panel_init_003998F0 bloque 0x399D60: metodo +48 del objeto +180, arreglo de 304 bytes
    {
        li(c, a0, g.read32(self + 180u));
        const std::uint32_t fn = g.read32(g.read32(c.r[a0].w[0] + 8u) + 48u);
        g.cycles(5);
        co_await g.invoke(fn, 0x00399D74u);
    }
    li(c, v0, g.read32(self + 180u));
    {
        const std::uint32_t sub = g.read32(c.r[v0].w[0] + 12u);
        const std::uint32_t fn = g.read32(g.read32(sub + 16u) + 28u);
        g.cycles(6);
        co_await g.invoke(fn, 0x00399D8Cu, sub, 1u);
    }
    g.cycles(2);
    co_await g.invoke(fn::operator_new_array_00100480, 0x00399D94u, 304u);
    g.cycles(2);
    s0 = c.r[v0].d[0];
    if (s0 == 0ull) {
        co_await g.loop(0x00399B7Cu);
    } else {
        g.cycles(2);
        co_await g.loop(0x00399B5Cu);
        g.cycles(7);
        co_await g.invoke(fn::construct_new_array_001022A0, 0x00399B78u, s0, 0x00399EE0u, 0x00399DD0u, 96u, 3u);
        s0 = c.r[v0].d[0];
        g.cycles(1);
    }
    // story_map_panel_init_003998F0 bloque 0x399B7C: los 3 elementos del arreglo
    g.write32(self + 184u, u32(s0));
    g.cycles(3);
    for (std::uint32_t i = 0, off = 0;;) {
        li(c, v0, g.read32(c.r[gp].w[0] - gp_::puntero_estado_mapa_historia));
        const std::uint64_t mgr = word(g.read32(c.r[v0].w[0] + escena_historia::tarea_unidades));
        g.cycles(5);
        co_await g.invoke(fn::get_nested_offset_table_entry_00379C70, 0x00399B9Cu, mgr, 15u);
        const std::uint64_t texto = c.r[v0].d[0];
        g.cycles(3);
        co_await g.invoke(fn::get_child_60_word_144_00379B40, 0x00399BA8u, mgr);
        const std::uint64_t ancho = c.r[v0].d[0];
        li(c, v0, g.read32(self + 184u));
        g.cycles(8);
        co_await g.invoke(fn::story_map_panel_create_textures_003AB950, 0x00399BC8u, c.r[v0].w[0] + off, 5u, texto, 0x0047F2E0u, ancho);
        li(c, v0, g.read32(c.r[gp].w[0] - gp_::puntero_estado_mapa_historia));
        li(c, v0, g.read32(c.r[v0].w[0] + escena_historia::tarea_unidades));
        li(c, a1, g.read32(c.r[v0].w[0] + tarea_cuatro_unidades::vista_camara_a));
        g.cycles(5);
        if (c.r[a1].d[0] != 0ull) {
            li(c, a1, c.r[a1].w[0] + camara_2::gestor_tareas_dibujo);
            g.cycles(1);
        }
        li(c, v0, g.read32(self + 184u));
        {
            li(c, a0, c.r[v0].w[0] + off);
            const std::uint32_t fn = g.read32(g.read32(c.r[a0].w[0] + 16u) + 36u);
            g.cycles(6);
            co_await g.invoke(fn, 0x00399BF8u);
        }
        li(c, v0, g.read32(self + 184u));
        {
            const std::uint32_t elem = c.r[v0].w[0] + off;
            const std::uint32_t fn = g.read32(g.read32(elem + 16u) + 28u);
            g.cycles(6);
            co_await g.invoke(fn, 0x00399C10u, elem, 1u);
        }
        i = i + 1u;
        li(c, v1, i < 3u ? 1u : 0u);
        g.cycles(4);
        off = off + 96u;
        if (i >= 3u) { break; }
        co_await g.loop(0x00399B88u);
    }
    g.write32(self + 192u, 0u);
    c.f[0] = 0u;
    li(c, a0, g.read32(c.r[gp].w[0] - gp_::puntero_estado_mapa_historia));
    li(c, v1, 0u - 1u);
    c.r[a0].sd[0] = i16(g.read16(c.r[a0].w[0] + 112u));
    g.cycles(7);
    if (c.r[a0].d[0] == c.r[v1].d[0]) {
        g.cycles(2);
        g.write32(self + 188u, c.f[0]);
        co_await g.loop(0x00399C90u);
    } else {
        // FUN_003998F0: ancho (u16 en +8) de la entrada de 18 bytes de la tabla 0x47F420
        c.r[a1].d[0] = c.r[a0].d[0] & 65535ull;
        li(c, a0, c.r[a1].w[0] * 18u);
        li(c, v1, dato::tabla_costos_entradas_historia + c.r[a0].w[0]);
        c.r[v1].d[0] = g.read16(c.r[v1].w[0] + 8u);
        g.cycles(10);
        c.f[0] = c.r[v1].w[0];
        g.cycles(3);
        c.f[0] = fp::cvt_s_w(c.f[0]);
        g.write32(self + 188u, c.f[0]);
        g.cycles(1);
    }
    g.cycles(2);
    g.write8(self + 160u, 0u);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_0034F710: desbloqueos al terminar un capitulo del modo historia. Paso 0: si el byte +14640 esta activo y el
// capitulo es uno de 18, 17, 16, 15, 12, 9, 7, 6, 4 o 2, marca su entrada en la tabla 0x527B90 (save_data_unlock_by_event_00393AB0 con el
// valor u16 de +14608); para esos mismos capitulos suma al u16 de 0x527BF8 la mascara u16 global correspondiente y,
// si queda en 1023 (todos), marca la entrada final con 1. Copia +14638 a +14594, pone +14596 = 1, crea el resultado
// de 156 bytes (construct_00367940), le copia los campos +14592..+14630 en +112..+150, llama a task_add_child_00137320 y avanza el
// paso. Paso 1: cuando el estado +48 del resultado llega a 4 lo libera (metodo +44), borra el resultado y pone el
// estado general en 5 y el paso en 0.
// MOD-HOOK: que capitulos desbloquean algo al terminar: lista kCapitulos (10 numeros); el desbloqueo pide el byte +14640 distinto de 0.
// MOD-HOOK: cada uno suma un bit (kMascara) al u16 0x527BF8; al llegar a 1023 (los 10) se da el desbloqueo extra de gp-29848.
Task story_chapter_unlocks_0034F710(Guest &g) {
    Cpu &c = *g.c;
    static const std::uint32_t kCapitulos[10] = {18u, 17u, 16u, 15u, 12u, 9u, 7u, 6u, 4u, 2u};
    static const std::uint32_t kEntrada[10] = {29892u, 29896u, 29900u, 29904u, 29908u,
                                               29912u, 29916u, 29920u, 29924u, 29928u};
    static const std::uint32_t kVueltaEntrada[10] = {0x0034F8E0u, 0x0034F8C4u, 0x0034F8A8u, 0x0034F88Cu, 0x0034F870u,
                                                     0x0034F854u, 0x0034F838u, 0x0034F81Cu, 0x0034F800u, 0x0034F7E4u};
    static const std::uint32_t kMascara[10] = {29852u, 29856u, 29860u, 29864u, 29868u,
                                               29872u, 29876u, 29880u, 29884u, 29888u};
    static const std::uint32_t kEtiquetaMascara[10] = {0x0034F9E4u, 0x0034F9C8u, 0x0034F9ACu, 0x0034F990u, 0x0034F974u,
                                                       0x0034F958u, 0x0034F93Cu, 0x0034F920u, 0x0034F904u, 0x0034F8E8u};
    const std::uint32_t self = c.r[a0].w[0];
    const std::uint64_t self64 = c.r[a0].d[0];
    li(c, a1, 1u);
    c.r[v1].d[0] = g.read16(self + modo_historia::paso);
    g.cycles(8);
    if (c.r[v1].d[0] == c.r[a1].d[0]) {
        // paso 1: espera el estado 4 del resultado
        li(c, a0, g.read32(self + modo_historia::resultado));
        li(c, v1, 4u);
        li(c, a2, g.read32(c.r[a0].w[0] + 48u));
        g.cycles(5);
        if (c.r[a2].d[0] != c.r[v1].d[0]) {
            g.cycles(5);
            co_return c.r[v0].d[0];
        }
        g.cycles(2);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t fn = g.read32(g.read32(c.r[a0].w[0] + 56u) + 44u);
            g.cycles(4);
            co_await g.invoke(fn, 0x0034FB1Cu);
        }
        g.write32(self + modo_historia::resultado, 0u);
        li(c, v1, 5u);
        g.write16(self, 5u);
        g.write16(self + modo_historia::paso, paso_historia::paso_inicial);
        g.cycles(10);
        co_return c.r[v0].d[0];
    }
    g.cycles(2);
    if (c.r[v1].d[0] != 0ull) {
        g.cycles(8);
        co_return c.r[v0].d[0];
    }
    // paso 0
    c.r[v0].d[0] = g.read8(self + 14640u);
    g.cycles(3);
    if (c.r[v0].d[0] != 0ull) {
        li(c, v1, g.read32(self + modo_historia::capitulo));
        g.cycles(1);
        int k = 0;
        for (; k < 10; ++k) {
            li(c, v0, kCapitulos[k]);
            g.cycles(3);
            if (c.r[v1].d[0] == c.r[v0].d[0]) { break; }
        }
        if (k < 10) {
            c.r[a2].sd[0] = i16(g.read16(self + 14608u));
            g.cycles(5);
            co_await g.invoke(fn::save_data_unlock_by_event_00393AB0, kVueltaEntrada[k], dato::datos_desbloqueos_guardado, c.r[gp].w[0] - kEntrada[k], c.r[a2].d[0]);
            g.cycles(2);
            li(c, v1, g.read32(self + modo_historia::capitulo));
            g.cycles(1);
        } else {
            g.cycles(2);
            li(c, v1, g.read32(self + modo_historia::capitulo));
        }
    } else {
        li(c, v1, g.read32(self + modo_historia::capitulo));
        g.cycles(1);
    }
    // story_chapter_unlocks_0034F710 bloque 0x34FB38: mascara del capitulo en 0x527BF8
    {
        int k = 0;
        for (; k < 10; ++k) {
            li(c, v0, kCapitulos[k]);
            g.cycles(3);
            if (c.r[v1].d[0] == c.r[v0].d[0]) { break; }
        }
        if (k < 10) {
            co_await g.loop(kEtiquetaMascara[k]);
            c.r[a0].d[0] = g.read16(c.r[gp].w[0] - kMascara[k]);
            c.r[v1].d[0] = g.read16(0x00527BF8u) | c.r[a0].d[0];
            li(c, v0, 0x00520000u);
            g.write16(0x00527BF8u, u16(c.r[v1].w[0]));
            g.cycles(k == 0 ? 6 : 7);
        } else {
            g.cycles(2);
            co_await g.loop(0x0034F9FCu);
        }
    }
    li(c, v1, 1023u);
    c.r[v0].d[0] = g.read16(0x00527BF8u);
    g.cycles(5);
    if (c.r[v0].d[0] == c.r[v1].d[0]) {
        g.cycles(5);
        co_await g.invoke(fn::save_data_unlock_by_event_00393AB0, 0x0034FA24u, dato::datos_desbloqueos_guardado, c.r[gp].w[0] - 29848u, 1u);
    }
    c.r[v1].d[0] = g.read16(self + 14638u);
    li(c, v0, 1u);
    g.write16(self + 14594u, u16(c.r[v1].w[0]));
    g.cycles(6);
    g.write16(self + 14596u, 1u);
    co_await g.invoke(fn::operator_new_00100590, 0x0034FA3Cu, 156u);
    g.cycles(2);
    const std::uint64_t res = c.r[v0].d[0];
    if (res != 0ull) {
        g.cycles(2);
        co_await g.invoke(fn::construct_00367940, 0x0034FA4Cu, res);
    }
    g.write32(self + modo_historia::resultado, u32(res));
    li(c, v1, g.read32(self + modo_historia::resultado));
    {
        const std::uint32_t dst = c.r[v1].w[0];
        for (std::uint32_t i = 0; i < 16u; i += 2u) {
            g.write16(dst + 112u + i, g.read16(self + 14592u + i));
        }
        g.write16(dst + 128u, g.read16(self + 14608u));
        g.write32(dst + 132u, g.read32(self + 14612u));
        g.write32(dst + 136u, g.read32(self + 14616u));
        c.f[0] = g.read32(self + 14620u);
        g.write32(dst + 140u, c.f[0]);
        c.f[0] = g.read32(self + 14624u);
        g.write32(dst + 144u, c.f[0]);
        g.write8(dst + 148u, g.read8(self + 14628u));
        g.write8(dst + 149u, g.read8(self + 14629u));
        c.r[v0].d[0] = g.read8(self + 14630u);
        g.write8(dst + 150u, u8(c.r[v0].w[0]));
    }
    g.cycles(37);
    co_await g.invoke(fn::task_add_child_00137320, 0x0034FAE0u, self64, g.read32(self + modo_historia::resultado));
    li(c, v1, u32(g.read16(self + modo_historia::paso)) + 1u);
    g.cycles(4);
    g.write16(self + modo_historia::paso, u16(c.r[v1].w[0]));
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_0034F250: pasos de carga de la escena de combate del modo historia segun modo_historia::paso (11 cierra el
// reproductor, 10 marca el capitulo en 0x527BFC, 4 espera el estado 4 del objeto +14584, 3/2 esperan, 1 llama
// load_block_00352150 y task_add_child_00137320, 0 recorre los flujos y crea el reproductor de 1824 bytes y la ventana de 592 bytes)
// MOD-HOOK: guion de la escena previa al combate de cada capitulo: palabra +8 de *(0x479FF0+cap*16), se carga con
// MOD-HOOK: scene_player_load_script_001BE290. Cambiar esa palabra cambia la escena de ese capitulo.
Task story_battle_scene_load_0034F250(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self64 = c.r[a0].d[0];
    const std::uint32_t self = c.r[a0].w[0];
    li(c, v1, 11u);
    c.r[a0].d[0] = g.read16(self + modo_historia::paso);
    g.cycles(13);
    bool cola = false;
    if (c.r[a0].d[0] != c.r[v1].d[0]) {
        li(c, v1, 10u);
        g.cycles(3);
        if (c.r[a0].d[0] != c.r[v1].d[0]) {
            li(c, a1, 4u);
            g.cycles(3);
            if (c.r[a0].d[0] != c.r[a1].d[0]) {
                li(c, v1, 3u);
                g.cycles(3);
                if (c.r[a0].d[0] == c.r[v1].d[0]) {
                    // paso 3
                    li(c, v1, g.read32(self + 14584u));
                    c.r[v1].d[0] = g.read16(c.r[v1].w[0]);
                    c.r[v1].d[0] = c.r[v1].d[0] < 20ull ? 1ull : 0ull;
                    g.cycles(5);
                    if (c.r[v1].d[0] != 0ull) {
                        g.cycles(9);
                        co_return c.r[v0].d[0];
                    }
                    li(c, v1, g.read32(self + modo_historia::reproductor));
                    g.write8(c.r[v1].w[0] + reproductor_escena::sin_saltar, 0u);
                    li(c, v1, u32(g.read16(self + modo_historia::paso)) + 1u);
                    g.cycles(6);
                    g.write16(self + modo_historia::paso, u16(c.r[v1].w[0]));
                } else {
                    li(c, v1, 2u);
                    g.cycles(3);
                    if (c.r[a0].d[0] != c.r[v1].d[0]) {
                        li(c, v1, 1u);
                        g.cycles(3);
                        if (c.r[a0].d[0] == c.r[v1].d[0]) {
                            // paso 1
                            g.cycles(2);
                            li(c, a0, g.read32(self + 14584u));
                            co_await g.invoke(fn::load_block_00352150, 0x0034F33Cu);
                            g.cycles(2);
                            if (c.r[v0].d[0] != 0ull) {
                                g.cycles(9);
                                co_return c.r[v0].d[0];
                            }
                            li(c, a1, g.read32(self + 14584u));
                            g.cycles(3);
                            c.r[a0].d[0] = self64;
                            co_await g.invoke(fn::task_add_child_00137320, 0x0034F350u);
                            li(c, v1, g.read32(self + modo_historia::capitulo));
                            li(c, a0, g.read32(self + modo_historia::reproductor));
                            li(c, v1, c.r[v1].w[0] << 4);
                            li(c, v0, 0x00480000u - 24592u + c.r[v1].w[0]);
                            li(c, v0, g.read32(c.r[v0].w[0]));
                            li(c, a1, g.read32(c.r[v0].w[0] + 8u));
                            g.cycles(10);
                            li(c, a2, 1u);
                            co_await g.invoke(fn::scene_player_load_script_001BE290, 0x0034F378u);
                            li(c, v1, u32(g.read16(self + modo_historia::paso)) + 1u);
                            g.cycles(4);
                            g.write16(self + modo_historia::paso, u16(c.r[v1].w[0]));
                        } else {
                            g.cycles(2);
                            if (c.r[a0].d[0] != 0ull) {
                                g.cycles(2);
                            } else {
                                // paso 0: recorre los flujos del juego con update_fade_001CF3B0
                                li(c, v1, g.read32(self + modo_historia::capitulo));
                                li(c, v1, c.r[v1].w[0] << 4);
                                li(c, v0, 0x00480000u - 24592u + c.r[v1].w[0]);
                                li(c, v0, g.read32(c.r[v0].w[0]));
                                const std::uint32_t entrada = g.read32(c.r[v0].w[0] + 8u);
                                g.cycles(9);
                                g.write32(c.r[sp].w[0] + 124u, 0u);
                                co_await g.invoke(fn::get_game_001363C0, 0x0034F2F4u);
                                g.cycles(2);
                                co_await g.invoke(fn::get_game_001363C0, 0x0034F2FCu);
                                li(c, v1, g.read32(0x00470000u - 31088u));
                                li(c, a0, 0x00470000u);
                                const std::uint32_t flujos = g.read32(c.r[v0].w[0] + juego::reproductor_flujos);
                                const std::int32_t total = i32(g.read32(0x00470000u - 31088u));
                                c.r[v1].d[0] = 0ll < c.r[v1].sd[0] ? 1ull : 0ull;
                                g.cycles(8);
                                if (c.r[v1].d[0] != 0ull) {
                                    std::int32_t i = 0;
                                    std::uint32_t off = 0u;
                                    g.cycles(1);
                                    for (;;) {
                                        li(c, v0, g.read32(flujos + 4u));
                                        li(c, a1, c.r[sp].w[0] + 124u);
                                        g.cycles(4);
                                        li(c, a0, c.r[v0].w[0] + off);
                                        co_await g.invoke(fn::update_fade_001CF3B0, 0x0034F4D0u);
                                        ++i;
                                        c.r[v1].d[0] = i < total ? 1ull : 0ull;
                                        g.cycles(4);
                                        const bool again = c.r[v1].d[0] != 0ull;
                                        off += 40u;
                                        if (!again) { break; }
                                        co_await g.loop(0x0034F4C0u);
                                    }
                                    g.cycles(2);
                                    co_await g.loop(0x0034F31Cu);
                                }
                                g.cycles(2);
                                if (entrada != 0u) {
                                    cola = true;
                                } else {
                                    li(c, v1, 7u);
                                    g.write16(self, 7u);
                                    g.cycles(4);
                                    g.write16(self + modo_historia::paso, paso_historia::paso_inicial);
                                }
                            }
                        }
                    } else {
                        // paso 2
                        li(c, a0, g.read32(self + modo_historia::reproductor));
                        li(c, v1, g.read32(c.r[a0].w[0] + 1816u));
                        c.r[v1].d[0] = c.r[v1].d[0] == 0ull ? 1ull : 0ull;
                        g.cycles(6);
                        if (c.r[v1].d[0] != 0ull) {
                            c.r[v1].d[0] = g.read16(c.r[a0].w[0]);
                            c.r[v1].d[0] = (c.r[v1].d[0] < 7ull ? 1ull : 0ull) ^ 1ull;
                            g.cycles(3);
                        }
                        g.cycles(2);
                        if (c.r[v1].d[0] == 0ull) {
                            g.cycles(9);
                            co_return c.r[v0].d[0];
                        }
                        li(c, v1, g.read32(self + 14584u));
                        li(c, a0, 1u);
                        g.write8(c.r[v1].w[0] + 578u, 1u);
                        li(c, v1, u32(g.read16(self + modo_historia::paso)) + 1u);
                        g.cycles(7);
                        g.write16(self + modo_historia::paso, u16(c.r[v1].w[0]));
                    }
                }
            } else {
                // paso 4: espera el estado 4 del objeto +14584 y lo destruye
                li(c, a0, g.read32(self + 14584u));
                li(c, v1, g.read32(c.r[a0].w[0] + 48u));
                g.cycles(4);
                if (c.r[v1].d[0] != c.r[a1].d[0]) {
                    g.cycles(9);
                    co_return c.r[v0].d[0];
                }
                g.cycles(2);
                if (c.r[a0].d[0] != 0ull) {
                    const std::uint32_t fn = g.read32(g.read32(c.r[a0].w[0] + 56u) + 44u);
                    g.cycles(4);
                    co_await g.invoke(fn, 0x0034F424u, c.r[a0].d[0], 1u);
                }
                g.write32(self + 14584u, 0u);
                li(c, v1, 10u);
                g.cycles(4);
                g.write16(self + modo_historia::paso, 10u);
            }
        } else {
            // paso 10: marca el capitulo en la tabla 0x527BFC
            li(c, a1, g.read32(self + modo_historia::capitulo) << 2);
            li(c, v1, 0xFFFFFFFFu);
            c.r[a0].sd[0] = i16(g.read16(0x00480000u - 24112u + c.r[a1].w[0]));
            g.cycles(10);
            li(c, a2, dato::registro_coleccion_desbloqueada);
            if (c.r[a0].d[0] != c.r[v1].d[0]) {
                li(c, a0, c.r[a2].w[0] + c.r[a0].w[0]);
                c.r[v1].d[0] = g.read8(c.r[a0].w[0] + 241u) | 2ull;
                g.write8(c.r[a0].w[0] + 241u, u8(c.r[v1].w[0]));
                g.cycles(4);
            }
            li(c, v1, u32(g.read16(self + modo_historia::paso)) + 1u);
            g.cycles(4);
            g.write16(self + modo_historia::paso, u16(c.r[v1].w[0]));
        }
    } else {
        // paso 11: espera el fin del reproductor y lo destruye
        li(c, a0, g.read32(self + modo_historia::reproductor));
        c.r[v1].d[0] = g.read8(c.r[a0].w[0] + reproductor_escena::activo);
        g.cycles(4);
        if (c.r[v1].d[0] != 0ull) {
            g.cycles(9);
            co_return c.r[v0].d[0];
        }
        g.cycles(2);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t fn = g.read32(g.read32(c.r[a0].w[0] + 56u) + 44u);
            g.cycles(4);
            co_await g.invoke(fn, 0x0034F4A4u, c.r[a0].d[0], 1u);
        }
        g.write32(self + modo_historia::reproductor, 0u);
        li(c, v1, 7u);
        g.write16(self, 7u);
        g.write16(self + modo_historia::paso, paso_historia::paso_inicial);
        g.cycles(4);
    }
    if (!cola) {
        g.cycles(10);
        co_return c.r[v0].d[0];
    }
    // story_battle_scene_load_0034F250 bloque 0x34F4E8: crea el reproductor de 1824 bytes
    g.cycles(2);
    co_await g.invoke(fn::operator_new_00100590, 0x0034F4F0u, 1824u);
    g.cycles(2);
    const std::uint64_t rep = c.r[v0].d[0];
    if (rep != 0ull) {
        g.cycles(3);
        co_await g.invoke(fn::scene_player_construct_001BED40, 0x0034F504u, rep, self64);
    }
    g.write32(self + modo_historia::reproductor, u32(rep));
    g.cycles(3);
    co_await g.invoke(fn::scene_player_reset_001BE3B0, 0x0034F510u, g.read32(self + modo_historia::reproductor));
    li(c, v1, g.read32(c.r[gp].w[0] - 29932u));
    li(c, v0, g.read32(self + modo_historia::reproductor));
    g.write32(c.r[v0].w[0] + 1028u, c.r[v1].w[0]);
    li(c, a1, g.read32(c.r[gp].w[0] - 29844u));
    g.cycles(6);
    if (c.r[a1].d[0] != 0ull) {
        g.cycles(3);
        co_await g.invoke(fn::scene_player_load_script_001BE290, 0x0034F5D0u, g.read32(self + modo_historia::reproductor), c.r[a1].d[0], 0u);
        li(c, v0, u32(g.read16(self + modo_historia::paso)) + 1u);
        g.cycles(4);
        g.write16(self + modo_historia::paso, u16(c.r[v0].w[0]));
        co_await g.loop(0x0034F528u);
    }
    // ventana de 592 bytes en +14584
    g.cycles(2);
    co_await g.invoke(fn::operator_new_00100590, 0x0034F530u, 592u);
    g.cycles(2);
    const std::uint64_t ventana64 = c.r[v0].d[0];
    if (ventana64 != 0ull) {
        const std::uint32_t ventana = u32(ventana64);
        g.cycles(3);
        co_await g.invoke(fn::task_construct_00136ED0, 0x0034F5ECu, ventana64, 1536u);
        const std::uint32_t sub = ventana + 60u;
        g.write32(ventana + 56u, 0x004D0000u - 7632u);
        li(c, v1, 0x004D0000u - 7624u);
        g.write32(ventana + 20u, c.r[v1].w[0]);
        li(c, v0, 0x004D0000u - 7612u);
        g.cycles(12);
        g.write32(ventana + 36u, c.r[v0].w[0]);
        co_await g.invoke(fn::file_request_construct_00154D40, 0x0034F61Cu, sub);
        li(c, v0, 0x004C0000u - 22960u);
        g.write32(sub + 16u, c.r[v0].w[0]);
        g.write32(sub + 20u, 0u);
        g.write32(sub + 24u, 0u);
        g.write32(sub + 28u, 0u);
        g.write16(sub + 32u, 0u);
        g.cycles(11);
        g.write16(sub + 34u, 0u);
        co_await g.invoke(fn::sprite_construct_0014C240, 0x0034F648u, ventana + 96u, 1u);
        g.cycles(2);
        co_await g.invoke(fn::texture_construct_0014D5C0, 0x0034F650u, ventana + 480u);
        g.write32(ventana + 544u, 0u);
        g.write32(ventana + 548u, 0u);
        g.write32(ventana + 552u, 0u);
        g.write32(ventana + 556u, 0u);
        g.write32(ventana + 560u, 0u);
        g.cycles(7);
        g.write8(ventana + 578u, 0u);
        co_await g.loop(0x0034F538u);
    }
    g.write32(self + 14584u, u32(ventana64));
    li(c, a0, g.read32(self + modo_historia::reproductor));
    const std::uint32_t cap = g.read16(self + modo_historia::capitulo);
    li(c, a2, g.read32(c.r[a0].w[0] + 140u));
    li(c, a0, cap << 2);
    li(c, v1, 0x00480000u - 25504u + c.r[a0].w[0]);
    li(c, a1, g.read32(c.r[v1].w[0]));
    g.cycles(11);
    const std::uint32_t w = g.read32(self + 14584u);
    if (c.r[a1].d[0] != 0ull) {
        g.write32(w + 544u, c.r[a2].w[0]);
        g.write32(w + 564u, 0u);
        std::uint32_t fn = g.read32(g.read32(w + 76u) + 12u);
        g.cycles(6);
        co_await g.invoke(fn, 0x0034F684u, w + 60u);
        fn = g.read32(g.read32(w + 76u) + 32u);
        g.cycles(4);
        co_await g.invoke(fn, 0x0034F694u, w + 60u);
        g.cycles(2);
        co_await g.invoke(fn::memory_alloc_from_global_heap_00100270, 0x0034F69Cu, c.r[v0].d[0]);
        g.write32(w + 548u, c.r[v0].w[0]);
        fn = g.read32(g.read32(w + 76u) + 20u);
        g.cycles(8);
        co_await g.invoke(fn, 0x0034F6BCu, w + 60u, g.read32(w + 548u), 0u, 0u);
        fn = g.read32(g.read32(w + 104u) + 20u);
        g.cycles(4);
        co_await g.invoke(fn, 0x0034F6CCu, w + 96u);
        g.write16(w + 576u, u16(cap));
        g.cycles(3);
        c.r[v1].d[0] = 1ull;
        co_await g.loop(0x0034F568u);
    } else {
        c.r[v1].d[0] = 0ull;
        g.cycles(1);
    }
    g.cycles(2);
    if (c.r[v1].d[0] == 0ull) {
        li(c, a0, g.read32(self + 14584u));
        g.cycles(3);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t fn = g.read32(g.read32(c.r[a0].w[0] + 56u) + 44u);
            g.cycles(4);
            co_await g.invoke(fn, 0x0034F58Cu, c.r[a0].d[0], 1u);
        }
        g.write32(self + 14584u, 0u);
        li(c, v1, g.read32(self + modo_historia::capitulo) << 4);
        li(c, a0, g.read32(self + modo_historia::reproductor));
        li(c, v0, 0x00480000u - 24592u + c.r[v1].w[0]);
        li(c, v0, g.read32(c.r[v0].w[0]));
        li(c, a1, g.read32(c.r[v0].w[0] + 8u));
        g.cycles(11);
        co_await g.invoke(fn::scene_player_load_script_001BE290, 0x0034F5B8u, c.r[a0].d[0], c.r[a1].d[0], 0u);
        li(c, v1, 10u);
        g.cycles(3);
        g.write16(self + modo_historia::paso, 10u);
        co_await g.loop(0x0034F4B4u);
        g.cycles(2);
    } else {
        li(c, v1, u32(g.read16(self + modo_historia::paso)) + 1u);
        g.cycles(4);
        g.write16(self + modo_historia::paso, u16(c.r[v1].w[0]));
        co_await g.loop(0x0034F4B4u);
        g.cycles(2);
    }
    g.cycles(8);
    co_return c.r[v0].d[0];
}

// FUN_003AC7C0: refresca las tres ventanas de iconos (+68, 384 bytes cada una). Con el factor +72 <= 0 llama al
// metodo +28 de cada imagen con 1 y sale. Si no, la ventana 0 toma la entrada (tabla 0x480120 por +60) de la lista
// de imagenes +64 (64 bytes, ancho +52 y alto +54); la ventana 1 toma la de la tabla 0x480140 o se oculta si +60 es
// 12; la ventana 2 toma la imagen +1600 con el factor +100 y se coloca segun 0x480170..0x480178 si +106 es positivo.
Task story_map_icon_windows_refresh_003AC7C0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = c.r[a0].w[0];
    const auto convert = [&]() -> std::uint32_t {
        c.f[0] = c.r[v0].w[0];
        g.cycles(3);
        return fp::cvt_s_w(c.f[0]);
    };
    // copia ancho y alto (+52/+54 de la imagen) a +164/+168 y +180/+184 (menos 1 si menos_uno)
    const auto tamano = [&](std::uint32_t win, std::uint32_t rec, bool menos_uno) {
        c.f[0] = convert();
        g.write32(win + 164u, c.f[0]);
        c.r[v0].d[0] = g.read16(rec + 54u);
        g.cycles(4);
        c.f[0] = convert();
        g.write32(win + 168u, c.f[0]);
        c.r[v0].d[0] = g.read16(rec + 52u);
        g.cycles(4);
        std::uint32_t x = convert();
        if (menos_uno) {
            li(c, v0, f32(1.0f));
            c.f[0] = c.r[v0].w[0];
            x = fp::ee::sub(c.fcr31, x, c.f[0]);
        }
        c.f[0] = x;
        g.write32(win + 180u, c.f[0]);
        c.r[v0].d[0] = g.read16(rec + 54u);
        g.cycles(menos_uno ? 8 : 4);
        x = convert();
        if (menos_uno) {
            li(c, v0, f32(1.0f));
            c.f[0] = c.r[v0].w[0];
            x = fp::ee::sub(c.fcr31, x, c.f[0]);
        }
        c.f[0] = x;
        g.write32(win + 184u, c.f[0]);
    };
    c.r[v1].d[0] = g.read8(self + seleccion_ranuras_historia::ventanas_visibles);
    g.cycles(8);
    if (c.r[v1].d[0] != 0ull) {
        const std::uint32_t ventana = g.read32(self + seleccion_ranuras_historia::arreglo_sprites);
        g.cycles(3);
        if (ventana != 0u) {
            const std::uint32_t factor = g.read32(self + 72u);
            c.f[0] = 0u;
            fpu_compare(c, fp::key(factor) <= fp::key(c.f[0]));
            g.cycles(6);
            if ((c.fcr31 & kFpuCondition) != 0) {
                // oculta las tres ventanas
                std::uint32_t off = 0u;
                std::int32_t i = 0;
                g.cycles(2);
                for (;;) {
                    li(c, v0, g.read32(self + seleccion_ranuras_historia::arreglo_sprites) + off);
                    li(c, a0, g.read32(c.r[v0].w[0] + 12u));
                    const std::uint32_t fn = g.read32(g.read32(c.r[a0].w[0] + 16u) + 28u);
                    g.cycles(7);
                    li(c, a1, 1u);
                    co_await g.invoke(fn, 0x003AC828u);
                    ++i;
                    c.r[v1].d[0] = i < 3 ? 1ull : 0ull;
                    g.cycles(4);
                    off += 384u;
                    if (i >= 3) { break; }
                    co_await g.loop(0x003AC80Cu);
                }
                g.cycles(7);
                co_return c.r[v0].d[0];
            }
            // ventana 0
            c.r[a0].sd[0] = i16(g.read16(self + seleccion_ranuras_historia::opcion_elegida));
            li(c, v0, g.read32(self + seleccion_ranuras_historia::arreglo_texturas));
            li(c, a0, c.r[a0].w[0] << 1);
            li(c, v1, 0x00480120u + c.r[a0].w[0]);
            c.r[v1].d[0] = g.read16(c.r[v1].w[0]);
            li(c, v1, c.r[v1].w[0] << 6);
            li(c, a0, c.r[v0].w[0] + c.r[v1].w[0]);
            g.write32(ventana + 160u, c.r[a0].w[0]);
            c.r[v0].d[0] = g.read16(c.r[a0].w[0] + 52u);
            g.cycles(13);
            tamano(ventana, c.r[a0].w[0], true);
            c.f[12] = g.read32(self + 72u);
            g.cycles(8);
            co_await g.invoke(fn::set_float_at_12_0015F010, 0x003AC974u, ventana + 192u);
            std::uint32_t fn = g.read32(g.read32(ventana + 8u) + 36u);
            g.cycles(4);
            co_await g.invoke(fn, 0x003AC984u, ventana);
            li(c, a0, g.read32(ventana + 12u));
            fn = g.read32(g.read32(c.r[a0].w[0] + 16u) + 28u);
            g.cycles(5);
            co_await g.invoke(fn, 0x003AC998u, c.r[a0].d[0], 0u);
            // ventana 1
            li(c, a1, g.read32(self + seleccion_ranuras_historia::arreglo_sprites));
            c.r[a2].sd[0] = i16(g.read16(self + seleccion_ranuras_historia::opcion_elegida));
            li(c, v1, g.read32(self + seleccion_ranuras_historia::arreglo_texturas));
            li(c, v0, 12u);
            const std::uint32_t ventana1 = c.r[a1].w[0] + 384u;
            li(c, a1, c.r[a2].w[0] << 1);
            c.r[a0].d[0] = g.read16(0x00480140u + c.r[a1].w[0]);
            li(c, a0, c.r[a0].w[0] << 6);
            g.cycles(13);
            const bool con_imagen = c.r[a2].d[0] != c.r[v0].d[0];
            li(c, a0, c.r[v1].w[0] + c.r[a0].w[0]);
            std::uint32_t factor2 = 0u;
            if (!con_imagen) {
                li(c, a0, g.read32(ventana1 + 12u));
                fn = g.read32(g.read32(c.r[a0].w[0] + 16u) + 28u);
                g.cycles(5);
                co_await g.invoke(fn, 0x003AC9E0u, c.r[a0].d[0], 1u);
                factor2 = g.read32(self + seleccion_ranuras_historia::progreso_animacion);
                g.cycles(1);
            } else {
                // story_map_icon_windows_refresh_003AC7C0 bloque 0x3ACBB4
                const std::uint32_t rec = c.r[a0].w[0];
                g.write32(ventana1 + 160u, rec);
                c.r[v0].d[0] = g.read16(rec + 52u);
                g.cycles(4);
                tamano(ventana1, rec, false);
                c.f[12] = g.read32(self + 72u);
                g.cycles(4);
                co_await g.invoke(fn::set_float_at_12_0015F010, 0x003ACCA4u, ventana1 + 192u);
                fn = g.read32(g.read32(ventana1 + 8u) + 36u);
                g.cycles(4);
                co_await g.invoke(fn, 0x003ACCB4u, ventana1);
                li(c, a0, g.read32(ventana1 + 12u));
                fn = g.read32(g.read32(c.r[a0].w[0] + 16u) + 28u);
                g.cycles(5);
                co_await g.invoke(fn, 0x003ACCC8u, c.r[a0].d[0], 0u);
                g.cycles(2);
                factor2 = g.read32(self + seleccion_ranuras_historia::progreso_animacion);
                co_await g.loop(0x003AC9E4u);
            }
            // ventana 2 (bloque 0x3AC9E4)
            li(c, v1, g.read32(self + seleccion_ranuras_historia::arreglo_sprites));
            li(c, v0, g.read32(self + seleccion_ranuras_historia::arreglo_texturas));
            c.f[0] = 0u;
            fpu_compare(c, fp::key(factor2) <= fp::key(c.f[0]));
            const std::uint32_t ventana2 = c.r[v1].w[0] + 768u;
            g.cycles(8);
            const std::uint32_t rec2 = c.r[v0].w[0] + 1600u;
            bool ocultar = (c.fcr31 & kFpuCondition) != 0;
            if (!ocultar) {
                c.r[v0].d[0] = g.read16(self + seleccion_ranuras_historia::cantidad_ranuras);
                g.cycles(3);
                ocultar = c.r[v0].d[0] == 0ull;
            }
            if (!ocultar) {
                g.write32(ventana2 + 160u, rec2);
                c.r[v0].d[0] = g.read16(rec2 + 52u);
                g.cycles(4);
                const std::uint32_t ancho = convert();
                li(c, v1, f32(2.0f));
                li(c, a2, f32(16.0f));
                c.f[0] = g.read32(0x00480000u + 368u);
                li(c, a1, f32(32.0f));
                const std::uint32_t medio = fp::ee::div(c.fcr31, ancho, c.r[v1].w[0]);
                li(c, v1, 0x00480000u);
                li(c, a0, ventana2);
                li(c, v0, 0x00480000u);
                c.f[0] = fp::ee::sub(c.fcr31, c.f[0], medio);
                g.write32(ventana2 + 32u, c.f[0]);
                c.f[0] = g.read32(0x00480000u + 372u);
                c.f[0] = fp::ee::add(c.fcr31, c.r[a2].w[0], c.f[0]);
                g.write32(ventana2 + 36u, c.f[0]);
                c.f[0] = g.read32(0x00480000u + 376u);
                g.cycles(21);
                c.f[12] = fp::ee::add(c.fcr31, c.r[a1].w[0], c.f[0]);
                co_await g.invoke(fn::sprite_set_depth_0014C5F0, 0x003ACA9Cu);
                c.r[v0].d[0] = g.read16(rec2 + 52u);
                g.cycles(3);
                tamano(ventana2, rec2, false);
                c.f[12] = g.read32(self + seleccion_ranuras_historia::progreso_animacion);
                g.cycles(4);
                co_await g.invoke(fn::set_float_at_12_0015F010, 0x003ACB88u, ventana2 + 192u);
                fn = g.read32(g.read32(ventana2 + 8u) + 36u);
                g.cycles(4);
                co_await g.invoke(fn, 0x003ACB98u, ventana2);
                li(c, a0, g.read32(ventana2 + 12u));
                fn = g.read32(g.read32(c.r[a0].w[0] + 16u) + 28u);
                g.cycles(5);
                co_await g.invoke(fn, 0x003ACBACu, c.r[a0].d[0], 0u);
                g.cycles(8);
                co_return c.r[v0].d[0];
            }
            // story_map_icon_windows_refresh_003AC7C0 bloque 0x3ACCD0: oculta la ventana 2
            li(c, a0, g.read32(ventana2 + 12u));
            fn = g.read32(g.read32(c.r[a0].w[0] + 16u) + 28u);
            g.cycles(5);
            co_await g.invoke(fn, 0x003ACCE4u, c.r[a0].d[0], 1u);
        }
    }
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_003B8D50: cambia temporalmente la configuracion global del mapa (0x527E34) mientras corre un objeto de 1296
// bytes. Paso 0 (u16 +0): crea un bloque de 136 bytes (operator_new_00100590, constructores clear_three_bytes_return_self_003797A0, clear_three_bytes_return_self_alt_00379780,
// clear_bytes_14_to_19_return_self_00379760 x2) en +88 y guarda ahi la configuracion global; reinicia la configuracion del objeto en gp-28600
// (+84: valores por defecto, 0xFFFF, clear_first_three_bytes_0037AE50, save_data_reset_record_to_defaults_0037AE10 x2) y la copia a la global; crea el objeto de 1296
// bytes (task_construct_00136ED0, file_request_construct_00154D40) en +72, llama a su metodo +100, copia +64 a +1252, ajusta +1272..+1290,
// llama a task_add_child_00137320 y avanza el paso. Paso 1: si el objeto llego al estado 4 restaura la configuracion desde
// +88 salvo que el byte +1291 este puesto; pone +84 = 1, destruye el objeto (metodo +44) y el bloque
// (operator_delete_00100400), deja +76 = 5, +80 = 0 y el paso en 0.
Task story_map_temp_config_swap_003B8D50(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = c.r[a0].w[0];
    const std::uint64_t self64 = c.r[a0].d[0];
    constexpr std::uint32_t global = 0x00527E34u;  // 0x520000 + 32308
    c.r[a0].d[0] = g.read16(self);
    g.cycles(9);
    if (c.r[a0].d[0] != 0ull) {
        li(c, v1, 1u);
        g.cycles(3);
        if (c.r[a0].d[0] != 1ull) {
            g.cycles(6);
            co_return c.r[v0].d[0];
        }
        li(c, a1, g.read32(self + 72u));
        li(c, v1, 4u);
        li(c, a0, g.read32(c.r[a1].w[0] + tarea_base::estado_ejecucion));
        g.cycles(5);
        if (c.r[a0].d[0] != estado_tarea::terminada) {
            g.cycles(6);
            co_return c.r[v0].d[0];
        }
        c.r[v0].d[0] = g.read8(c.r[a1].w[0] + 1291u);
        g.cycles(3);
        if (c.r[v0].d[0] == 0ull) {
            {  // copia de la configuracion del mapa (136 bytes)
                const std::uint32_t src = g.read32(self + 88u);
                const std::uint32_t dst = global;
                c.r[v0].d[0] = g.read16(src);
                li(c, a1, src + 24u);
                li(c, a0, dst + 24u);
                g.write16(dst, c.r[v0].w[0]);
                for (std::uint32_t off = 2u; off <= 6u; off += 2u) {
                    c.r[v0].d[0] = g.read16(src + off);
                    g.write16(dst + off, c.r[v0].w[0]);
                }
                for (std::uint32_t off = 8u; off <= 16u; off += 4u) {
                    li(c, v0, g.read32(src + off));
                    g.write32(dst + off, c.r[v0].w[0]);
                }
                c.r[v0].d[0] = g.read16(src + 20u);
                g.write16(dst + 20u, c.r[v0].w[0]);
                c.r[v0].d[0] = g.read16(src + 22u);
                g.cycles(24);
                g.write16(dst + 22u, c.r[v0].w[0]);
                co_await g.invoke(fn::story_map_copy_three_bytes_primary_00379560, 0x003B9228u);
                c.r[v0].sd[0] = i16(g.read16(src + 28u));
                li(c, a0, dst + 32u);
                li(c, a1, src + 32u);
                g.write16(dst + 28u, c.r[v0].w[0]);
                c.r[v0].d[0] = g.read8(src + 30u);
                g.write8(dst + 30u, c.r[v0].w[0]);
                c.r[v0].d[0] = g.read8(src + 31u);
                g.cycles(9);
                g.write8(dst + 31u, c.r[v0].w[0]);
                co_await g.invoke(fn::story_map_copy_three_bytes_secondary_00379540, 0x003B924Cu);
                li(c, a0, dst + 36u);
                g.cycles(3);
                li(c, a1, src + 36u);
                co_await g.invoke(fn::story_record_copy_20_return_self_003794E0, 0x003B9258u);
                li(c, a0, dst + 56u);
                g.cycles(3);
                li(c, a1, src + 56u);
                co_await g.invoke(fn::story_record_copy_20_return_self_003794E0, 0x003B9264u);
                // 12 pares de u16 desde +76
                li(c, a2, src + 76u);
                li(c, a1, dst + 76u);
                li(c, a0, 12u);
                g.cycles(3);
                for (;;) {
                    c.r[v1].sd[0] = i16(g.read16(c.r[a2].w[0]));
                    li(c, a0, c.r[a0].w[0] - 1u);
                    c.r[v0].sd[0] = i16(g.read16(c.r[a2].w[0] + 2u));
                    g.write16(c.r[a1].w[0], c.r[v1].w[0]);
                    li(c, a2, c.r[a2].w[0] + 4u);
                    g.write16(c.r[a1].w[0] + 2u, c.r[v0].w[0]);
                    g.cycles(8);
                    const bool otra = c.r[a0].sd[0] > 0;
                    li(c, a1, c.r[a1].w[0] + 4u);
                    if (!otra) { break; }
                    co_await g.loop(0x003B9270u);
                }
                // 5 u16 desde +124
                li(c, a1, src + 124u);
                li(c, a0, dst + 124u);
                li(c, v1, 5u);
                g.cycles(3);
                for (;;) {
                    c.r[v0].sd[0] = i16(g.read16(c.r[a1].w[0]));
                    li(c, v1, c.r[v1].w[0] - 1u);
                    g.write16(c.r[a0].w[0], c.r[v0].w[0]);
                    li(c, a1, c.r[a1].w[0] + 2u);
                    li(c, a0, c.r[a0].w[0] + 2u);
                    g.cycles(7);
                    if (c.r[v1].sd[0] <= 0) { break; }
                    co_await g.loop(0x003B929Cu);
                }
            }
            g.cycles(2);
            li(c, a1, 1u);
            co_await g.loop(0x003B8DA4u);
        } else {
            li(c, a1, 1u);
            g.cycles(1);
        }
        g.write32(self + 84u, c.r[a1].w[0]);
        li(c, a0, g.read32(self + 72u));
        g.cycles(4);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t fn = g.read32(g.read32(c.r[a0].w[0] + tarea_base::tabla_virtual_terciaria) + 44u);
            g.cycles(4);
            co_await g.invoke(fn, 0x003B8DC4u);
        }
        g.write32(self + 72u, 0u);
        g.cycles(3);
        co_await g.invoke(fn::operator_delete_00100400, 0x003B8DD0u, g.read32(self + 88u));
        g.write32(self + 88u, 0u);
        li(c, v1, 5u);
        g.write32(self + 76u, c.r[v1].w[0]);
        g.write16(self, 0u);
        g.write32(self + 80u, 0u);
        g.cycles(12);
        co_return c.r[v0].d[0];
    }
    // paso 0: bloque de respaldo de 136 bytes
    g.cycles(2);
    co_await g.invoke(fn::operator_new_00100590, 0x003B8DF4u, 136u);
    g.cycles(2);
    const std::uint32_t bloque = c.r[v0].w[0];
    if (c.r[v0].d[0] != 0ull) {
        g.cycles(2);
        co_await g.invoke(fn::clear_three_bytes_return_self_003797A0, 0x003B8E04u, bloque + 24u);
        g.cycles(2);
        co_await g.invoke(fn::clear_three_bytes_return_self_alt_00379780, 0x003B8E0Cu, bloque + 32u);
        g.cycles(2);
        co_await g.invoke(fn::clear_bytes_14_to_19_return_self_00379760, 0x003B8E14u, bloque + 36u);
        g.cycles(2);
        co_await g.invoke(fn::clear_bytes_14_to_19_return_self_00379760, 0x003B8E1Cu, bloque + 56u);
    }
    g.write32(self + 88u, bloque);
    {  // copia de la configuracion del mapa (136 bytes)
        const std::uint32_t src = global;
        const std::uint32_t dst = g.read32(self + 88u);
        c.r[v0].d[0] = g.read16(src);
        li(c, a1, src + 24u);
        li(c, a0, dst + 24u);
        g.write16(dst, c.r[v0].w[0]);
        for (std::uint32_t off = 2u; off <= 6u; off += 2u) {
            c.r[v0].d[0] = g.read16(src + off);
            g.write16(dst + off, c.r[v0].w[0]);
        }
        for (std::uint32_t off = 8u; off <= 16u; off += 4u) {
            li(c, v0, g.read32(src + off));
            g.write32(dst + off, c.r[v0].w[0]);
        }
        c.r[v0].d[0] = g.read16(src + 20u);
        g.write16(dst + 20u, c.r[v0].w[0]);
        c.r[v0].d[0] = g.read16(src + 22u);
        g.cycles(25);
        g.write16(dst + 22u, c.r[v0].w[0]);
        co_await g.invoke(fn::story_map_copy_three_bytes_primary_00379560, 0x003B8E80u);
        c.r[v0].sd[0] = i16(g.read16(src + 28u));
        li(c, a0, dst + 32u);
        li(c, a1, src + 32u);
        g.write16(dst + 28u, c.r[v0].w[0]);
        c.r[v0].d[0] = g.read8(src + 30u);
        g.write8(dst + 30u, c.r[v0].w[0]);
        c.r[v0].d[0] = g.read8(src + 31u);
        g.cycles(9);
        g.write8(dst + 31u, c.r[v0].w[0]);
        co_await g.invoke(fn::story_map_copy_three_bytes_secondary_00379540, 0x003B8EA4u);
        li(c, a0, dst + 36u);
        g.cycles(3);
        li(c, a1, src + 36u);
        co_await g.invoke(fn::story_record_copy_20_return_self_003794E0, 0x003B8EB0u);
        li(c, a0, dst + 56u);
        g.cycles(3);
        li(c, a1, src + 56u);
        co_await g.invoke(fn::story_record_copy_20_return_self_003794E0, 0x003B8EBCu);
        // 12 pares de u16 desde +76
        li(c, a2, src + 76u);
        li(c, a1, dst + 76u);
        li(c, a0, 12u);
        g.cycles(3);
        for (;;) {
            c.r[v1].sd[0] = i16(g.read16(c.r[a2].w[0]));
            li(c, a0, c.r[a0].w[0] - 1u);
            c.r[v0].sd[0] = i16(g.read16(c.r[a2].w[0] + 2u));
            g.write16(c.r[a1].w[0], c.r[v1].w[0]);
            li(c, a2, c.r[a2].w[0] + 4u);
            g.write16(c.r[a1].w[0] + 2u, c.r[v0].w[0]);
            g.cycles(8);
            const bool otra = c.r[a0].sd[0] > 0;
            li(c, a1, c.r[a1].w[0] + 4u);
            if (!otra) { break; }
            co_await g.loop(0x003B8EC8u);
        }
        // 5 u16 desde +124
        li(c, a1, src + 124u);
        li(c, a0, dst + 124u);
        li(c, v1, 5u);
        g.cycles(3);
        for (;;) {
            c.r[v0].sd[0] = i16(g.read16(c.r[a1].w[0]));
            li(c, v1, c.r[v1].w[0] - 1u);
            g.write16(c.r[a0].w[0], c.r[v0].w[0]);
            li(c, a1, c.r[a1].w[0] + 2u);
            li(c, a0, c.r[a0].w[0] + 2u);
            g.cycles(7);
            if (c.r[v1].sd[0] <= 0) { break; }
            co_await g.loop(0x003B8EF4u);
        }
    }
    // valores por defecto de la configuracion del objeto de gp-28600 (+84)
    li(c, v1, g.read32(c.r[gp].w[0] - gp_::puntero_estado_mapa_historia));
    li(c, a0, 1u);
    li(c, v0, 0u - 1u);
    c.r[a1].d[0] = 0ull;
    g.write16(c.r[v1].w[0] + escena_historia::registro_historia, c.r[a0].w[0]);
    li(c, v1, g.read32(c.r[gp].w[0] - gp_::puntero_estado_mapa_historia));
    g.write16(c.r[v1].w[0] + 106u, 0u);
    std::uint32_t cfg = c.r[v1].w[0] + escena_historia::registro_historia;
    g.write16(c.r[v1].w[0] + escena_historia::indice_capitulo, 0u);
    li(c, a0, cfg);
    g.write16(c.r[v1].w[0] + escena_historia::indice_en_capitulo, 0u);
    g.write16(c.r[v1].w[0] + 112u, c.r[v0].w[0]);
    g.write16(c.r[v1].w[0] + 88u, 0u);
    c.r[v1].d[0] = 65535ull;
    g.cycles(14);
    for (;;) {
        for (std::uint32_t off = 76u; off <= 90u; off += 2u) {
            g.write16(c.r[a0].w[0] + off, c.r[v1].w[0]);
        }
        li(c, a1, c.r[a1].w[0] + 8u);
        c.r[v0].d[0] = c.r[a1].sd[0] < 24ll ? 1ull : 0ull;
        g.cycles(12);
        li(c, a0, c.r[a0].w[0] + 16u);
        if (c.r[v0].d[0] == 0ull) { break; }
        co_await g.loop(0x003B8F48u);
    }
    for (std::uint32_t off = 124u; off <= 130u; off += 2u) {
        g.write16(cfg + off, c.r[v1].w[0]);
    }
    li(c, a0, cfg + 32u);
    g.cycles(7);
    g.write16(cfg + 132u, c.r[v1].w[0]);
    co_await g.invoke(fn::clear_first_three_bytes_0037AE50, 0x003B8F94u);
    g.cycles(2);
    co_await g.invoke(fn::save_data_reset_record_to_defaults_0037AE10, 0x003B8F9Cu, cfg + 36u);
    g.cycles(2);
    co_await g.invoke(fn::save_data_reset_record_to_defaults_0037AE10, 0x003B8FA4u, cfg + 56u);
    li(c, v0, g.read32(cfg + 16u));
    li(c, a0, global + 24u);
    g.write32(cfg + 12u, c.r[v0].w[0]);
    g.write8(cfg + 30u, 0u);
    li(c, v1, g.read32(c.r[gp].w[0] - gp_::puntero_estado_mapa_historia));
    cfg = c.r[v1].w[0] + escena_historia::registro_historia;
    {  // copia de la configuracion del mapa (136 bytes)
        const std::uint32_t src = cfg;
        const std::uint32_t dst = global;
        c.r[v0].d[0] = g.read16(src);
        li(c, a1, src + 24u);
        li(c, a0, dst + 24u);
        g.write16(dst, c.r[v0].w[0]);
        for (std::uint32_t off = 2u; off <= 6u; off += 2u) {
            c.r[v0].d[0] = g.read16(src + off);
            g.write16(dst + off, c.r[v0].w[0]);
        }
        for (std::uint32_t off = 8u; off <= 16u; off += 4u) {
            li(c, v0, g.read32(src + off));
            g.write32(dst + off, c.r[v0].w[0]);
        }
        c.r[v0].d[0] = g.read16(src + 20u);
        g.write16(dst + 20u, c.r[v0].w[0]);
        c.r[v0].d[0] = g.read16(src + 22u);
        g.cycles(28);
        g.write16(dst + 22u, c.r[v0].w[0]);
        co_await g.invoke(fn::story_map_copy_three_bytes_primary_00379560, 0x003B9014u);
        c.r[v0].sd[0] = i16(g.read16(src + 28u));
        li(c, a0, dst + 32u);
        li(c, a1, src + 32u);
        g.write16(dst + 28u, c.r[v0].w[0]);
        c.r[v0].d[0] = g.read8(src + 30u);
        g.write8(dst + 30u, c.r[v0].w[0]);
        c.r[v0].d[0] = g.read8(src + 31u);
        g.cycles(9);
        g.write8(dst + 31u, c.r[v0].w[0]);
        co_await g.invoke(fn::story_map_copy_three_bytes_secondary_00379540, 0x003B9038u);
        li(c, a0, dst + 36u);
        g.cycles(3);
        li(c, a1, src + 36u);
        co_await g.invoke(fn::story_record_copy_20_return_self_003794E0, 0x003B9044u);
        li(c, a0, dst + 56u);
        g.cycles(3);
        li(c, a1, src + 56u);
        co_await g.invoke(fn::story_record_copy_20_return_self_003794E0, 0x003B9050u);
        // 12 pares de u16 desde +76
        li(c, a2, src + 76u);
        li(c, a1, dst + 76u);
        li(c, a0, 12u);
        g.cycles(3);
        for (;;) {
            c.r[v1].sd[0] = i16(g.read16(c.r[a2].w[0]));
            li(c, a0, c.r[a0].w[0] - 1u);
            c.r[v0].sd[0] = i16(g.read16(c.r[a2].w[0] + 2u));
            g.write16(c.r[a1].w[0], c.r[v1].w[0]);
            li(c, a2, c.r[a2].w[0] + 4u);
            g.write16(c.r[a1].w[0] + 2u, c.r[v0].w[0]);
            g.cycles(8);
            const bool otra = c.r[a0].sd[0] > 0;
            li(c, a1, c.r[a1].w[0] + 4u);
            if (!otra) { break; }
            co_await g.loop(0x003B905Cu);
        }
        // 5 u16 desde +124
        li(c, a1, src + 124u);
        li(c, a0, dst + 124u);
        li(c, v1, 5u);
        g.cycles(3);
        for (;;) {
            c.r[v0].sd[0] = i16(g.read16(c.r[a1].w[0]));
            li(c, v1, c.r[v1].w[0] - 1u);
            g.write16(c.r[a0].w[0], c.r[v0].w[0]);
            li(c, a1, c.r[a1].w[0] + 2u);
            li(c, a0, c.r[a0].w[0] + 2u);
            g.cycles(7);
            if (c.r[v1].sd[0] <= 0) { break; }
            co_await g.loop(0x003B9088u);
        }
    }
    // objeto de 1296 bytes
    g.cycles(2);
    co_await g.invoke(fn::operator_new_00100590, 0x003B90ACu, 1296u);
    g.cycles(2);
    const std::uint32_t obj = c.r[v0].w[0];
    if (c.r[v0].d[0] != 0ull) {
        g.cycles(3);
        co_await g.invoke(fn::task_construct_00136ED0, 0x003B90C0u, c.r[v0].d[0], 1536u);
        g.write32(obj + 1204u, 0x004D0000u + 2192u);
        li(c, v0, 0u - 1u);
        g.write32(obj + 1180u, c.r[v0].w[0]);
        g.write32(obj + 1196u, 0u);
        g.write32(obj + 1200u, c.r[v0].w[0]);
        li(c, a1, 0x004D0000u - 448u);
        g.write32(obj + 56u, c.r[a1].w[0]);
        g.write32(obj + 20u, 0x004D0000u - 440u);
        li(c, v1, 0x004D0000u - 428u);
        g.write32(obj + 36u, c.r[v1].w[0]);
        const std::uint32_t sub = obj + 1208u;
        li(c, v0, 0x004D0000u - 368u);
        g.cycles(22);
        g.write32(obj + 1204u, c.r[v0].w[0]);
        co_await g.invoke(fn::file_request_construct_00154D40, 0x003B9118u, sub);
        li(c, v0, 0x004C0000u - 22960u);
        g.write32(sub + 16u, c.r[v0].w[0]);
        g.write32(sub + 20u, 0u);
        g.write32(sub + 24u, 0u);
        g.write32(sub + 28u, 0u);
        g.write16(sub + 32u, 0u);
        g.write16(sub + 34u, 0u);
        for (std::uint32_t off = 1244u; off <= 1264u; off += 4u) {
            g.write32(obj + off, 0u);
        }
        g.write8(obj + 1290u, 0u);
        g.write8(obj + 1291u, 0u);
        g.write8(obj + 1292u, 0u);
        g.cycles(17);
    }
    g.write32(self + 72u, obj);
    li(c, a0, g.read32(self + 72u));
    std::uint32_t fn = g.read32(g.read32(c.r[a0].w[0] + tarea_base::tabla_virtual_terciaria) + 100u);
    g.cycles(6);
    co_await g.invoke(fn, 0x003B9174u);
    li(c, a1, g.read32(self + 72u));
    li(c, v0, 1u);
    li(c, v1, g.read32(self + escena_panel_dialogo::ventana_dialogo));
    g.write32(c.r[a1].w[0] + 1252u, c.r[v1].w[0]);
    g.write8(c.r[a1].w[0] + 1290u, c.r[v0].w[0]);
    li(c, v1, g.read32(self + 72u));
    g.write16(c.r[v1].w[0] + 1276u, c.r[v0].w[0]);
    c.r[v0].d[0] = g.read16(c.r[v1].w[0] + 1272u);
    g.write16(c.r[v1].w[0] + 1274u, c.r[v0].w[0]);
    c.r[v0].d[0] = g.read16(c.r[gp].w[0] - 29292u);
    g.write16(c.r[v1].w[0] + 1272u, c.r[v0].w[0]);
    g.write16(c.r[v1].w[0] + 1278u, 0u);
    g.write16(c.r[v1].w[0] + 1280u, 0u);
    g.write16(c.r[v1].w[0] + 1286u, 0u);
    li(c, a1, g.read32(self + 72u));
    g.cycles(17);
    co_await g.invoke(fn::task_add_child_00137320, 0x003B91B8u, self64);
    c.r[v1].d[0] = g.read16(self);
    li(c, v1, c.r[v1].w[0] + 1u);
    g.cycles(4);
    g.write16(self, c.r[v1].w[0]);
    co_await g.loop(0x003B8DE4u);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_003A0C80: animacion de las 7 ranuras del mapa (bloques de 1024 bytes desde el puntero +112). Paso en u16 +0:
// 0: si el byte +60 esta puesto llama a task_add_child_00137320 (+132), effect_get_nested_word_60_80_00379AF0 y sound_bank_play_001CC8C0 (15, 127, 64), pone +61 y
// sigue en 1. 1: avanza el tiempo +124 y el alfa +128 (0.05 por paso, tope 1.0), activa con model_set_motion_by_type_0014F760 cada ranura
// cuyo umbral (tabla 0x480000 - 784) ya se alcanzo y pasa a 2 cuando todas estan activas. 2: avanza +124 hasta 90.0
// y entonces limpia el byte +42 de cada ranura y pasa a 3. 3: baja el alfa 0.01 por paso y, si todas las ranuras se
// dibujaron y el alfa llego a 0, pasa a 1000. 1000: model_detach_from_scene_and_request_unload_0014F6B0 sobre las 7 ranuras y pasa a 1001. 1001: si el
// objeto +132 esta en el estado 4 y task_finish_state_after_2_frames_0013EE30 da 0 o 3 en todas las ranuras llama a call_136980_if_set_then_136cf0_00136940. Los pasos 1..3
// dibujan las ranuras activas con effect_place_model_before_camera_scale_6_003A1200 y siempre termina con fire_marks_0039F220.
Task story_map_slots_anim_003A0C80(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = c.r[a0].w[0];
    const std::uint64_t self64 = c.r[a0].d[0];
    constexpr std::uint32_t delta = dato::paso_tiempo_combate;  // 0x510000 + 5904: paso de tiempo
    std::uint32_t fp1 = 0u;
    std::uint32_t fp2 = 0u;
    // dibujo de las ranuras activas: 0 = paso 1, 1 = paso 2, 2 = paso 3 (ninguno: -1)
    int dibujo = -1;
    li(c, v0, 1001u);
    c.r[v1].d[0] = g.read16(self);
    g.cycles(13);
    const std::uint64_t paso = c.r[v1].d[0];
    bool chequeo_final = paso == 1001ull;
    if (paso == 1000ull) {
        li(c, v0, 1000u);
        g.cycles(3);
        std::uint32_t tabla = 0x00480000u - 792u;
        g.cycles(4);
        for (std::uint32_t i = 0u, off = 0u;; ++i, off += 1024u) {
            li(c, v1, g.read32(self + 112u));
            c.r[v0].d[0] = g.read8(tabla);
            g.cycles(4);
            li(c, a0, c.r[v1].w[0] + off);
            if (c.r[v0].d[0] == 0ull) {
                g.cycles(2);
                li(c, a1, g.read32(self + 88u));
            } else {
                li(c, a1, g.read32(self + 84u));
                g.cycles(1);
            }
            g.cycles(2);
            co_await g.invoke(fn::model_detach_from_scene_and_request_unload_0014F6B0, 0x003A107Cu);
            ++tabla;
            c.r[v0].d[0] = i + 1u < 7u ? 1ull : 0ull;
            g.cycles(5);
            if (i + 1u >= 7u) { break; }
            co_await g.loop(0x003A1058u);
        }
        li(c, v0, g.read16(self) + 1u);
        g.write16(self, c.r[v0].w[0]);
        g.cycles(3);
        chequeo_final = true;
    } else if (!chequeo_final) {
        li(c, v0, 1000u);
        li(c, v0, 3u);
        g.cycles(6);
        if (paso == 3ull) {
            dibujo = 2;
        } else {
            li(c, v0, 2u);
            g.cycles(3);
            if (paso == 2ull) {
                dibujo = 1;
            } else {
                li(c, v0, 1u);
                g.cycles(3);
                if (paso != 1ull) {
                    g.cycles(2);
                    if (paso != 0ull) {
                        g.cycles(2);
                    } else {
                        // paso 0
                        c.r[v0].d[0] = g.read8(self + 60u);
                        g.cycles(3);
                        if (c.r[v0].d[0] != 0ull) {
                            g.cycles(2);
                            co_await g.invoke(fn::task_add_child_00137320, 0x003A0D08u, self64, g.read32(self + 132u));
                            li(c, v0, g.read32(c.r[gp].w[0] - gp_::puntero_estado_mapa_historia));
                            g.cycles(3);
                            co_await g.invoke(fn::effect_get_nested_word_60_80_00379AF0, 0x003A0D14u, g.read32(c.r[v0].w[0] + escena_historia::tarea_unidades));
                            c.r[a0].d[0] = c.r[v0].d[0];
                            g.cycles(5);
                            co_await g.invoke(fn::sound_bank_play_001CC8C0, 0x003A0D28u, c.r[a0].d[0], 15u, 127u, 64u);
                            li(c, v0, 1u);
                            g.write8(self + 61u, c.r[v0].w[0]);
                            li(c, v0, g.read16(self) + 1u);
                            g.write16(self, c.r[v0].w[0]);
                            g.cycles(5);
                            dibujo = 0;
                        }
                    }
                } else {
                    dibujo = 0;
                }
            }
        }
    }
    if (dibujo == 0) {
        // paso 1: tiempo +124 += delta, alfa +128 += 0.05 * delta con tope 1.0
        fp2 = g.read32(delta);
        std::uint32_t fp3 = g.read32(self + 124u);
        fp1 = 0u;
        li(c, v0, 0x3D4C0000u);
        fp2 = fp::ee::add(c.fcr31, fp3, fp2);
        li(c, v1, f32(0.05f));
        li(c, v0, 0x00510000u);
        g.write32(self + 124u, fp2);
        fp2 = g.read32(self + 128u);
        fp3 = g.read32(delta);
        const std::uint32_t fp4 = c.r[v1].w[0];
        li(c, v1, f32(1.0f));
        c.f[0] = c.r[v1].w[0];
        c.facc = fp::ee::add(c.fcr31, fp1, fp2);
        fp1 = fp::ee::madd(c.fcr31, c.facc, fp4, fp3);
        fpu_compare(c, fp::key(fp1) <= fp::key(c.f[0]));
        g.cycles(20);
        const bool tope = !(c.fcr31 & kFpuCondition);
        g.write32(self + 128u, fp1);
        if (tope) {
            g.cycles(2);
            g.write32(self + 128u, c.f[0]);
            co_await g.loop(0x003A0D8Cu);
        }
        // activa cada ranura cuyo umbral ya se alcanzo
        std::uint32_t umbral = 0x00480000u - 784u;
        std::uint32_t tabla = 0x00480000u - 792u;
        g.cycles(6);
        for (std::uint32_t i = 0u, off = 0u;; ++i, off += 1024u) {
            fp1 = g.read32(self + 124u);
            c.f[0] = g.read32(umbral);
            fpu_compare(c, fp::key(fp1) < fp::key(c.f[0]));
            g.cycles(5);
            if ((c.fcr31 & kFpuCondition) == 0) {
                li(c, v0, self + i);
                const std::uint32_t activa = c.r[v0].w[0] + 116u;
                c.r[v0].d[0] = g.read8(activa);
                g.cycles(5);
                if (c.r[v0].d[0] == 0ull) {
                    li(c, v1, g.read32(self + 112u));
                    c.r[v0].d[0] = g.read8(tabla);
                    g.cycles(4);
                    li(c, a0, c.r[v1].w[0] + off);
                    if (c.r[v0].d[0] == 0ull) {
                        g.cycles(2);
                        li(c, a1, g.read32(self + 88u));
                    } else {
                        li(c, a1, g.read32(self + 84u));
                        g.cycles(1);
                    }
                    g.cycles(2);
                    c.r[a2].d[0] = 0ull;
                    co_await g.invoke(fn::model_set_motion_by_type_0014F760, 0x003A0DF0u);
                    li(c, v0, 1u);
                    g.write8(activa, c.r[v0].w[0]);
                    g.cycles(2);
                }
            }
            umbral += 4u;
            c.r[v0].d[0] = i + 1u < 7u ? 1ull : 0ull;
            ++tabla;
            g.cycles(6);
            if (i + 1u >= 7u) { break; }
            co_await g.loop(0x003A0DA4u);
        }
        // pasa a 2 cuando las 7 ranuras estan activas
        c.r[a0].d[0] = 1ull;
        c.r[v1].d[0] = 0ull;
        g.cycles(2);
        for (;;) {
            li(c, v0, self + c.r[v1].w[0]);
            c.r[v0].d[0] = g.read8(c.r[v0].w[0] + 116u);
            g.cycles(4);
            if (c.r[v0].d[0] == 0ull) {
                c.r[a0].d[0] = 0ull;
                g.cycles(2);
            }
            li(c, v1, c.r[v1].w[0] + 1u);
            c.r[v0].d[0] = c.r[v1].sd[0] < 7ll ? 1ull : 0ull;
            g.cycles(4);
            if (c.r[v0].d[0] == 0ull) { break; }
            co_await g.loop(0x003A0E18u);
        }
        g.cycles(2);
        if (c.r[a0].d[0] != 0ull) {
            g.write32(self + 124u, 0u);
            li(c, v0, g.read16(self) + 1u);
            g.cycles(5);
            g.write16(self, c.r[v0].w[0]);
            co_await g.loop(0x003A0E48u);
        }
    } else if (dibujo == 1) {
        // paso 2: tiempo +124 += delta hasta 90.0; al llegar limpia el byte +42 de cada ranura y pasa a 3
        fp1 = g.read32(delta);
        fp2 = g.read32(self + 124u);
        li(c, v0, f32(90.0f));
        fp1 = fp::ee::add(c.fcr31, fp2, fp1);
        c.f[0] = c.r[v0].w[0];
        fpu_compare(c, fp::key(fp1) < fp::key(c.f[0]));
        g.cycles(10);
        const bool llego = !(c.fcr31 & kFpuCondition);
        g.write32(self + 124u, fp1);
        if (llego) {
            for (std::uint32_t off = 768u; off <= 6912u; off += 1024u) {
                li(c, v0, g.read32(self + 112u));
                li(c, v0, g.read32(c.r[v0].w[0] + off));
                g.write8(c.r[v0].w[0] + 42u, 0u);
            }
            li(c, v0, g.read16(self) + 1u);
            g.cycles(25);
            g.write16(self, c.r[v0].w[0]);
            co_await g.loop(0x003A0EECu);
        }
    } else if (dibujo == 2) {
        // paso 3: alfa +128 -= 0.01 * delta con piso 0
        li(c, v0, 0x00510000u);
        li(c, v1, f32(0.01f));
        fp1 = g.read32(self + 128u);
        fp2 = g.read32(delta);
        c.f[0] = 0u;
        const std::uint32_t fp3 = c.r[v1].w[0];
        c.facc = fp::ee::add(c.fcr31, c.f[0], fp1);
        fp1 = fp::ee::msub(c.fcr31, c.facc, fp3, fp2);
        fpu_compare(c, fp::key(fp1) < fp::key(c.f[0]));
        g.cycles(12);
        const bool piso = (c.fcr31 & kFpuCondition) != 0;
        g.write32(self + 128u, fp1);
        if (piso) {
            g.cycles(2);
            g.write32(self + 128u, c.f[0]);
            co_await g.loop(0x003A0F98u);
        }
    }
    if (dibujo >= 0) {
        // dibuja las ranuras activas con effect_place_model_before_camera_scale_6_003A1200 (f12 delta, f13 tabla 0x480000 - 832, f14 alfa o 1.0)
        static constexpr std::uint32_t llamadas[3] = {0x003A0EA8u, 0x003A0F4Cu, 0x003A0FFCu};
        static constexpr std::uint32_t vueltas[3] = {0x003A0E64u, 0x003A0F08u, 0x003A0FB8u};
        li(c, v0, 0x00510000u);
        const std::uint32_t fp20 = g.read32(delta);
        std::uint32_t modo = 0x00480000u - 800u;
        std::uint32_t escala = 0x00480000u - 832u;
        bool todas = true;
        g.cycles(dibujo == 2 ? 8 : 7);
        for (std::uint32_t i = 0u;; ++i) {
            li(c, v0, self + i);
            c.r[v0].d[0] = g.read8(c.r[v0].w[0] + 116u);
            g.cycles(4);
            if (c.r[v0].d[0] == 0ull) {
                if (dibujo == 2) {
                    g.cycles(2);
                    todas = false;
                    co_await g.loop(0x003A1008u);
                }
            } else {
                c.r[v1].d[0] = g.read8(modo);
                li(c, v0, 1u);
                g.cycles(4);
                if (c.r[v1].d[0] == c.r[v0].d[0]) {
                    g.cycles(2);
                    c.f[14] = g.read32(self + 128u);
                } else {
                    li(c, v0, f32(1.0f));
                    c.f[14] = c.r[v0].w[0];
                    g.cycles(2);
                }
                c.f[13] = g.read32(escala);
                c.r[a1].d[0] = i & 65535u;
                c.r[a0].d[0] = self64;
                g.cycles(5);
                c.f[12] = fp20;
                co_await g.invoke(fn::effect_place_model_before_camera_scale_6_003A1200, llamadas[dibujo]);
                if (dibujo == 2) {
                    g.cycles(2);
                    if (c.r[v0].d[0] == 0ull) {
                        todas = false;
                        g.cycles(1);
                    }
                }
            }
            ++modo;
            c.r[v0].d[0] = i + 1u < 7u ? 1ull : 0ull;
            g.cycles(5);
            escala += 4u;
            if (i + 1u >= 7u) { break; }
            co_await g.loop(vueltas[dibujo]);
        }
        g.cycles(2);
        if (dibujo == 2 && todas) {
            // con todas las ranuras dibujadas y el alfa en 0 pasa a 1000
            fp1 = g.read32(self + 128u);
            c.f[0] = 0u;
            fpu_compare(c, fp::key(c.f[0]) == fp::key(fp1));
            g.cycles(6);
            if (c.fcr31 & kFpuCondition) {
                li(c, v0, 1000u);
                g.cycles(3);
                g.write16(self, c.r[v0].w[0]);
            }
        }
    }
    if (chequeo_final) {
        // si el objeto +132 esta en el estado 4 y todas las ranuras dan 0 o 3 en task_finish_state_after_2_frames_0013EE30, call_136980_if_set_then_136cf0_00136940
        li(c, v1, g.read32(self + 132u));
        li(c, v0, 4u);
        li(c, v1, g.read32(c.r[v1].w[0] + 48u));
        g.cycles(5);
        bool listo = c.r[v1].d[0] == c.r[v0].d[0];
        if (!listo) { g.cycles(1); }
        g.cycles(2);
        for (std::uint32_t i = 0u, off = 0u;; ++i, off += 1024u) {
            li(c, v0, g.read32(self + 112u));
            li(c, v0, c.r[v0].w[0] + off);
            li(c, a0, g.read32(c.r[v0].w[0] + 256u));
            g.cycles(5);
            co_await g.invoke(fn::task_finish_state_after_2_frames_0013EE30, 0x003A10D0u);
            li(c, v1, 3u);
            g.cycles(3);
            bool ok = true;
            if (c.r[v0].d[0] != c.r[v1].d[0]) {
                g.cycles(2);
                if (c.r[v0].d[0] != 0ull) {
                    g.cycles(2);
                    ok = false;
                }
            }
            if (ok) { g.cycles(2); }
            g.cycles(2);
            if (!ok) {
                listo = false;
                g.cycles(2);
            }
            c.r[v0].d[0] = i + 1u < 7u ? 1ull : 0ull;
            g.cycles(4);
            if (i + 1u >= 7u) { break; }
            co_await g.loop(0x003A10BCu);
        }
        g.cycles(2);
        if (listo) {
            g.cycles(2);
            co_await g.invoke(fn::call_136980_if_set_then_136cf0_00136940, 0x003A1128u, self64);
        }
    }
    li(c, v0, 0x00510000u);
    c.f[12] = g.read32(delta);
    g.cycles(4);
    co_await g.invoke(fn::fire_marks_0039F220, 0x003A1138u, self64);
    g.cycles(11);
    co_return c.r[v0].d[0];
}

// FUN_0039C7F0: escena del mapa con paso en u16 +60. 0: crea un objeto de 200 bytes (operator_new_00100590, construct_003C30C0) en
// +84, arma en la pila tres textos de la lista +80 (file_request_entry_002219F0 x2, file_request_entry_00221930, set_word_at_0_return_self_00221920, u16_table_entry_offset_address_00221900 con
// 0, 1 y 2), los pasa a build_entry_003C2C80, configura el objeto (get_word_108_112_by_mode_0025A180 + center_window_horizontally_0025C320/center_window_vertically_0025C270, menu_list_set_cursor_index_00138900
// con +66, set_state_2_then_methods_0025A0F0) y sigue. 1: get_pads_00135C90 + pad_get_pressed_0013B180; con el bit 8 llama al metodo +160 del objeto;
// cuando el metodo +120 termina destruye el objeto (metodo +44) y segun su eleccion (+180) pasa a 10 (1), 20 (2) o
// sigue (0, -1 u otra). 2: espera match_is_paused_00277CB0 (mientras tanto match_leave_pause_00277CC0) y deja el paso general u16 +0 = 1.
// 10: match_open_technique_list_0027A770 y sigue. 11: espera match_close_technique_list_0027A640 y vuelve a 0. 20: crea un objeto de 96 bytes (task_construct_tables_003900A0) en
// +88 con un texto armado por file_request_construct_00154D40/request_bind_header_00153FE0/clear_fields_then_154ca0_00154110/file_request_destruct_00154CD0 y lo configura (dialogue_text_window_create_from_table_0038FE20,
// text_buffer_reset_17_words_set_fields_0038FF30, set_halfword_at_84_0038FE10, set_pointer_table_entry_from_half_table_0038FDD0 x2, set_halfword_at_0_to_10_0038FDC0). 21: cuando el objeto +88 llega al estado 4 lo destruye;
// si su u16 +88 es 0 antes marca el byte 16533 (team_get_fighter_0028A510), llama a match_set_flag_and_byte_422_423_0027A850 y deja u16 +0 = 1.
Task story_map_scene_menu_0039C7F0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = c.r[a0].w[0];
    li(c, v1, 21u);
    c.r[a0].d[0] = g.read16(self + preparacion_combate::paso_escena);
    g.cycles(12);
    const std::uint64_t paso = c.r[a0].d[0];
    if (paso == 21ull) {
        li(c, a1, g.read32(self + 88u));
        li(c, v1, 4u);
        li(c, a0, g.read32(c.r[a1].w[0] + escena_historia_dialogo::estado_tarea));
        g.cycles(5);
        if (c.r[a0].d[0] != c.r[v1].d[0]) {
            g.cycles(8);
            co_return c.r[v0].d[0];
        }
        c.r[v1].sd[0] = i16(g.read16(c.r[a1].w[0] + 88u));
        g.cycles(3);
        if (c.r[v1].d[0] != 0ull) {
            g.write16(self + preparacion_combate::paso_escena, paso_preparacion::inicia_paso);
            g.cycles(1);
        } else {
            li(c, v0, g.read32(self + 68u));
            c.r[a1].d[0] = 0ull;
            li(c, v0, g.read32(c.r[v0].w[0] + partida::combate));
            g.cycles(5);
            co_await g.invoke(fn::team_get_fighter_0028A510, 0x0039CD04u, c.r[v0].w[0] + combate::equipos);
            g.cycles(2);
            if (c.r[v0].d[0] != 0ull) {
                li(c, v1, 1u);
                g.write8(c.r[v0].w[0] + 16533u, c.r[v1].w[0]);
                g.cycles(2);
            }
            li(c, a0, g.read32(self + 68u));
            g.cycles(3);
            co_await g.invoke(fn::match_set_flag_and_byte_422_423_0027A850, 0x0039CD20u, c.r[a0].w[0], 1u);
            li(c, v1, 1u);
            g.write16(self, c.r[v1].w[0]);
            g.cycles(4);
            g.write16(self + preparacion_combate::paso_escena, paso_preparacion::inicia_paso);
            co_await g.loop(0x0039CC7Cu);
        }
        // destruye el objeto +88
        li(c, a0, g.read32(self + 88u));
        g.cycles(3);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t fn = g.read32(g.read32(c.r[a0].w[0] + escena_historia_dialogo::tabla_virtual) + 44u);
            g.cycles(4);
            co_await g.invoke(fn, 0x0039CC98u, c.r[a0].w[0], 1u);
        }
        g.write32(self + 88u, 0u);
        g.cycles(10);
        co_return c.r[v0].d[0];
    }
    li(c, v1, 20u);
    g.cycles(3);
    if (paso == 20ull) {
        g.cycles(2);
        co_await g.invoke(fn::operator_new_00100590, 0x0039CB44u, 96u);
        g.cycles(2);
        std::uint64_t obj = c.r[v0].d[0];
        if (obj != 0ull) {
            g.cycles(2);
            c.r[a0].d[0] = obj;
            co_await g.invoke(fn::task_construct_tables_003900A0, 0x0039CB54u);
        }
        g.write32(self + 88u, u32(obj));
        li(c, a1, g.read32(self + 88u));
        g.cycles(4);
        co_await g.invoke(fn::task_add_child_00137320, 0x0039CB64u, self);
        li(c, v0, g.read32(self + 68u));
        const std::uint32_t indice = g.read16(c.r[gp].w[0] - gp_::idioma_textos);
        const std::uint32_t lista = g.read32(self + 80u);
        li(c, v0, g.read32(c.r[v0].w[0] + partida::combate));
        const std::uint32_t tipo = g.read32(c.r[v0].w[0] + 1152u);
        g.cycles(7);
        co_await g.invoke(fn::file_request_construct_00154D40, 0x0039CB80u, c.r[sp].w[0] + 96u);
        // texto armado en la pila (sp + 96)
        const std::uint32_t pila = c.r[sp].w[0];
        li(c, v0, 0x004C0000u - 22960u);
        g.write32(pila + 116u, 0u);
        g.write32(pila + 120u, 0u);
        g.write32(pila + 112u, c.r[v0].w[0]);
        g.write32(pila + 124u, 0u);
        g.write16(pila + 128u, 0u);
        g.write16(pila + 130u, 0u);
        li(c, a1, g.read32(lista));
        g.cycles(12);
        co_await g.invoke(fn::request_bind_header_00153FE0, 0x0039CBB0u, pila + 96u, c.r[a1].w[0]);
        li(c, a1, g.read32(pila + 116u));
        c.r[v0].d[0] = indice & 65535u;
        li(c, a2, c.r[v0].w[0] << 2);
        li(c, v1, g.read32(pila + 120u));
        li(c, v0, 0x004C0000u - 22960u);
        li(c, a0, pila + 96u);
        li(c, a1, g.read32(c.r[a1].w[0] + c.r[a2].w[0]));
        g.write32(pila + 112u, c.r[v0].w[0]);
        g.cycles(12);
        const std::uint32_t texto = c.r[v1].w[0] + c.r[a1].w[0];
        co_await g.invoke(fn::clear_fields_then_154ca0_00154110, 0x0039CBE0u);
        g.cycles(3);
        co_await g.invoke(fn::file_request_destruct_00154CD0, 0x0039CBECu, pila + 96u, 0u);
        g.cycles(6);
        co_await g.invoke(fn::dialogue_text_window_create_from_table_0038FE20, 0x0039CC04u, g.read32(self + 88u), texto, tipo, 0u, 1u);
        g.cycles(4);
        co_await g.invoke(fn::text_buffer_reset_17_words_set_fields_0038FF30, 0x0039CC14u, g.read32(self + 88u), 2u, 1u);
        g.cycles(3);
        co_await g.invoke(fn::set_halfword_at_84_0038FE10, 0x0039CC20u, g.read32(self + 88u), 3u);
        g.cycles(4);
        co_await g.invoke(fn::set_pointer_table_entry_from_half_table_0038FDD0, 0x0039CC30u, g.read32(self + 88u), 0u, 4u);
        g.cycles(4);
        co_await g.invoke(fn::set_pointer_table_entry_from_half_table_0038FDD0, 0x0039CC40u, g.read32(self + 88u), 1u, 5u);
        g.cycles(2);
        co_await g.invoke(fn::set_halfword_at_0_to_10_0038FDC0, 0x0039CC48u, g.read32(self + 88u));
        li(c, v1, g.read16(self + preparacion_combate::paso_escena) + 1u);
        g.cycles(4);
        g.write16(self + preparacion_combate::paso_escena, c.r[v1].w[0]);
        g.cycles(9);
        co_return c.r[v0].d[0];
    }
    li(c, v1, 11u);
    g.cycles(3);
    if (paso == 11ull) {
        g.cycles(2);
        co_await g.invoke(fn::match_close_technique_list_0027A640, 0x0039CB2Cu, g.read32(self + 68u));
        g.cycles(2);
        if (c.r[v0].d[0] == 0ull) {
            g.cycles(8);
            co_return c.r[v0].d[0];
        }
        g.cycles(2);
        g.write16(self + preparacion_combate::paso_escena, paso_preparacion::inicia_paso);
        g.cycles(9);
        co_return c.r[v0].d[0];
    }
    li(c, v1, 10u);
    g.cycles(3);
    if (paso == 10ull) {
        li(c, a0, g.read32(self + 68u));
        g.cycles(3);
        co_await g.invoke(fn::match_open_technique_list_0027A770, 0x0039CB14u, c.r[a0].w[0], 0u);
        c.r[v1].d[0] = g.read16(self + preparacion_combate::paso_escena);
        li(c, v1, c.r[v1].w[0] + 1u);
        g.cycles(4);
        g.write16(self + preparacion_combate::paso_escena, c.r[v1].w[0]);
        g.cycles(9);
        co_return c.r[v0].d[0];
    }
    li(c, v1, 2u);
    g.cycles(3);
    if (paso == 2ull) {
        g.cycles(2);
        co_await g.invoke(fn::match_is_paused_00277CB0, 0x0039CAF0u, g.read32(self + 68u));
        g.cycles(2);
        if (c.r[v0].d[0] != 0ull) {
            g.cycles(2);
            co_await g.invoke(fn::match_leave_pause_00277CC0, 0x0039CCE8u, g.read32(self + 68u));
            g.cycles(2);
            co_await g.loop(0x0039CC9Cu);
            g.cycles(9);
            co_return c.r[v0].d[0];
        }
        li(c, v1, 1u);
        g.write16(self, c.r[v1].w[0]);
        g.cycles(4);
        g.write16(self + preparacion_combate::paso_escena, paso_preparacion::inicia_paso);
        g.cycles(9);
        co_return c.r[v0].d[0];
    }
    li(c, v1, 1u);
    g.cycles(3);
    if (paso == 1ull) {
        g.cycles(2);
        co_await g.invoke(fn::get_pads_00135C90, 0x0039CA38u);
        li(c, v1, g.read32(self + 68u));
        c.r[a1].sd[0] = i16(g.read16(c.r[v1].w[0] + partida::mando_pausa));
        c.r[a0].d[0] = c.r[v0].d[0];
        g.cycles(4);
        co_await g.invoke(fn::pad_get_pressed_0013B180, 0x0039CA48u);
        c.r[v0].d[0] = c.r[v0].d[0] & 65535ull & 8ull;
        g.cycles(4);
        if (c.r[v0].d[0] != 0ull) {
            li(c, a0, g.read32(self + 84u));
            const std::uint32_t fn = g.read32(g.read32(c.r[a0].w[0] + tarea_con_miembro_estado::tabla_virtual_unidad) + 160u);
            g.cycles(5);
            co_await g.invoke(fn, 0x0039CA6Cu);
        }
        li(c, a0, g.read32(self + 84u));
        const std::uint32_t fin = g.read32(g.read32(c.r[a0].w[0] + tarea_con_miembro_estado::tabla_virtual_unidad) + 120u);
        g.cycles(5);
        co_await g.invoke(fin, 0x0039CA80u);
        g.cycles(2);
        if (c.r[v0].d[0] == 0ull) {
            g.cycles(8);
            co_return c.r[v0].d[0];
        }
        li(c, a0, g.read32(self + 84u));
        g.cycles(3);
        // eleccion del objeto (s16 +180), leida aunque el puntero sea nulo
        const std::uint64_t eleccion =
            u64(i16(g.read16(c.r[a0].w[0] + tarea_con_miembro_estado::opcion_elegida)));
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t fn = g.read32(g.read32(c.r[a0].w[0] + tarea_con_miembro_estado::tabla_virtual_unidad) + 44u);
            g.cycles(4);
            co_await g.invoke(fn, 0x0039CAA4u, c.r[a0].w[0], 1u);
            g.cycles(2);
        } else {
            g.cycles(1);
        }
        c.r[a0].d[0] = eleccion;
        li(c, v1, 2u);
        g.cycles(4);
        g.write32(self + 84u, 0u);
        if (c.r[a0].d[0] == c.r[v1].d[0]) {
            co_await g.loop(0x0039CAD4u);
            li(c, a0, 2u);
            li(c, v1, 20u);
            g.write16(self + 66u, c.r[a0].w[0]);
            g.cycles(5);
            g.write16(self + preparacion_combate::paso_escena, c.r[v1].w[0]);
            g.cycles(9);
            co_return c.r[v0].d[0];
        }
        li(c, v1, 1u);
        g.cycles(3);
        if (c.r[a0].d[0] == c.r[v1].d[0]) {
            co_await g.loop(0x0039CAC0u);
            li(c, a0, 1u);
            li(c, v1, 10u);
            g.write16(self + 66u, c.r[a0].w[0]);
            g.cycles(5);
            g.write16(self + preparacion_combate::paso_escena, c.r[v1].w[0]);
            g.cycles(9);
            co_return c.r[v0].d[0];
        }
        g.cycles(2);
        bool nula = c.r[a0].d[0] == 0ull;
        if (!nula) {
            li(c, v1, 0u - 1u);
            g.cycles(3);
            nula = c.r[a0].d[0] == c.r[v1].d[0];
        }
        if (nula) {
            co_await g.loop(0x0039CAACu);
            g.write16(self + 66u, 0u);
            g.cycles(1);
        } else {
            g.cycles(2);
            g.write16(self + 66u, 0u);
            co_await g.loop(0x0039CAB0u);
        }
        c.r[v1].d[0] = g.read16(self + preparacion_combate::paso_escena);
        li(c, v1, c.r[v1].w[0] + 1u);
        g.cycles(4);
        g.write16(self + preparacion_combate::paso_escena, c.r[v1].w[0]);
        g.cycles(9);
        co_return c.r[v0].d[0];
    }
    g.cycles(2);
    if (paso != 0ull) {
        g.cycles(11);
        co_return c.r[v0].d[0];
    }
    // paso 0: objeto de 200 bytes en +84
    g.cycles(2);
    co_await g.invoke(fn::operator_new_00100590, 0x0039C874u, 200u);
    g.cycles(2);
    const std::uint64_t obj = c.r[v0].d[0];
    if (obj != 0ull) {
        g.cycles(2);
        c.r[a0].d[0] = obj;
        co_await g.invoke(fn::construct_003C30C0, 0x0039C884u);
    }
    li(c, v1, c.r[sp].w[0] + 144u);
    g.write32(self + 84u, u32(obj));
    g.cycles(4);
    li(c, v0, 16u);
    for (;;) {
        g.write8(c.r[v1].w[0], 0u);
        li(c, v0, c.r[v0].w[0] - 1u);
        li(c, v1, c.r[v1].w[0] + 1u);
        g.cycles(7);
        if (c.r[v0].d[0] == 0ull) { break; }
        co_await g.loop(0x0039C894u);
    }
    // tres textos de la lista +80 en sp + 144, 148 y 152
    static constexpr std::uint32_t textos[3][5] = {
        {0x0039C8C4u, 0x0039C8D0u, 0x0039C8DCu, 0x0039C8E8u, 0x0039C8F4u},
        {0x0039C90Cu, 0x0039C918u, 0x0039C924u, 0x0039C930u, 0x0039C93Cu},
        {0x0039C954u, 0x0039C960u, 0x0039C96Cu, 0x0039C978u, 0x0039C984u}};
    for (std::uint32_t k = 0u; k < 3u; ++k) {
        const std::uint32_t id = g.read16(c.r[gp].w[0] - gp_::idioma_textos);
        const std::uint32_t lista = g.read32(self + 80u);
        g.cycles(k == 0u ? 5 : 6);
        co_await g.invoke(fn::file_request_entry_002219F0, textos[k][0], lista, id);
        g.cycles(3);
        co_await g.invoke(fn::file_request_entry_002219F0, textos[k][1], lista, id);
        g.cycles(3);
        co_await g.invoke(fn::file_request_entry_00221930, textos[k][2], lista, id);
        c.r[a1].d[0] = c.r[v0].d[0];
        g.cycles(3);
        co_await g.invoke(fn::set_word_at_0_return_self_00221920, textos[k][3], c.r[sp].w[0] + 172u - 4u * k);
        g.cycles(3);
        co_await g.invoke(fn::u16_table_entry_offset_address_00221900, textos[k][4], c.r[sp].w[0] + 172u - 4u * k, k);
        g.write32(c.r[sp].w[0] + 144u + 4u * k, c.r[v0].w[0]);
    }
    c.r[a1].d[0] = 0ull;
    li(c, v1, g.read32(self + 68u));
    li(c, a2, c.r[sp].w[0] + 144u);
    li(c, a0, g.read32(self + 84u));
    li(c, a3, 2u);
    li(c, t1, 1u);
    li(c, v0, g.read32(c.r[v1].w[0] + partida::combate));
    c.r[t0].sd[0] = i16(g.read16(c.r[v1].w[0] + partida::mando_pausa));
    li(c, t3, g.read32(c.r[v0].w[0] + 1152u));
    li(c, t2, 3u);
    g.cycles(12);
    co_await g.invoke(fn::build_entry_003C2C80, 0x0039C9B4u);
    li(c, v0, g.read32(self + 84u));
    li(c, v1, 1u);
    g.write8(c.r[v0].w[0] + 178u, c.r[v1].w[0]);
    g.cycles(5);
    co_await g.invoke(fn::get_word_108_112_by_mode_0025A180, 0x0039C9C8u, g.read32(self + 84u));
    g.cycles(2);
    if (c.r[v0].d[0] != 0ull) {
        g.cycles(2);
        c.r[a0].d[0] = c.r[v0].d[0];
        co_await g.invoke(fn::center_window_horizontally_0025C320, 0x0039C9D8u);
    }
    g.cycles(2);
    co_await g.invoke(fn::get_word_108_112_by_mode_0025A180, 0x0039C9E0u, g.read32(self + 84u));
    g.cycles(2);
    if (c.r[v0].d[0] != 0ull) {
        g.cycles(2);
        c.r[a0].d[0] = c.r[v0].d[0];
        co_await g.invoke(fn::center_window_vertically_0025C270, 0x0039C9F0u);
    }
    li(c, v0, g.read32(self + 84u));
    c.r[a1].d[0] = g.read16(self + 66u);
    g.cycles(4);
    co_await g.invoke(fn::menu_list_set_cursor_index_00138900, 0x0039CA00u, c.r[v0].w[0] + tarea_con_miembro_estado::cursor_lista);
    g.cycles(2);
    co_await g.invoke(fn::get_game_001363C0, 0x0039CA08u);
    li(c, a1, g.read32(c.r[v0].w[0] + juego::camara_principal));
    g.cycles(3);
    if (c.r[a1].d[0] != 0ull) {
        li(c, a1, c.r[a1].w[0] + camara::gestor_tareas);
        g.cycles(1);
    }
    g.cycles(2);
    co_await g.invoke(fn::set_state_2_then_methods_0025A0F0, 0x0039CA20u, g.read32(self + 84u));
    c.r[v1].d[0] = g.read16(self + preparacion_combate::paso_escena);
    li(c, v1, c.r[v1].w[0] + 1u);
    g.cycles(4);
    g.write16(self + preparacion_combate::paso_escena, c.r[v1].w[0]);
    g.cycles(9);
    co_return c.r[v0].d[0];
}

// FUN_00351B80: secuencia de un cartel del mapa con paso en u16 +0. 0: arma el sprite +96 (sprite_set_position_0014C5C0), copia
// el tamano (u16 +532/+534) como flotantes, lo dibuja (set_float_at_12_0015F010, metodos +36/+40), pide dos flujos de sonido
// (file_id_variant_00154200 + stream_player_play_file_001CEAA0, y el flujo 54) y arranca el primero (stream_set_volume_scaled_001CE930, stream_fade_001CF5B0); avisa al
// objeto +556 (metodos +180 y +372) y pasa a 10. 10: sube la opacidad +564 en 0.02 hasta 1.0. 11 y 12: esperan
// que terminen los flujos +568 y +572 (stream_voice_release_if_finished_001CF210). 13: espera stream_state_ready_001CF190 y arranca el flujo +568
// (stream_player_set_volume_001CE8B0, stream_fade_001CF5B0). 14: espera el byte +578, entries_idle_001CE750 y el metodo +364 del objeto +556 y pasa a
// 20. 20: baja la opacidad en 0.02; al llegar a 0 llama al metodo +44 del sprite y sigue. 21: cuando el metodo
// +24 del objeto +108 lo confirma, call_136980_if_set_then_136cf0_00136940.
Task story_map_banner_sequence_00351B80(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = c.r[a0].w[0];
    li(c, v1, 21u);
    c.r[a0].d[0] = g.read16(self);
    g.cycles(10);
    const std::uint64_t paso = c.r[a0].d[0];
    if (paso == 21ull) {
        li(c, a0, g.read32(self + 108u));
        g.cycles(5);
        co_await g.invoke(g.read32(g.read32(c.r[a0].w[0] + 16u) + 24u), 0x003520BCu);
        g.cycles(2);
        if (c.r[v0].d[0] == 0ull) {
            g.cycles(6);
            co_return c.r[v0].d[0];
        }
        g.cycles(2);
        co_await g.invoke(fn::call_136980_if_set_then_136cf0_00136940, 0x003520CCu, self);
        g.cycles(7);
        co_return c.r[v0].d[0];
    }
    li(c, v1, 20u);
    g.cycles(3);
    if (paso == 20ull) {
        li(c, v0, 0x00510000u);
        li(c, v1, f32(0.02f));
        const std::uint32_t fp1 = g.read32(self + cartel_mapa_historia::opacidad);
        const std::uint32_t fp2 = g.read32(0x00510000u + 5904u);
        c.f[0] = 0u;
        const std::uint32_t fp3 = c.r[v1].w[0];
        c.facc = fp::ee::add(c.fcr31, c.f[0], fp1);
        c.f[12] = fp::ee::msub(c.fcr31, c.facc, fp3, fp2);
        fpu_compare(c, fp::key(c.f[12]) <= fp::key(c.f[0]));
        g.cycles(12);
        g.write32(self + cartel_mapa_historia::opacidad, c.f[12]);
        if ((c.fcr31 & kFpuCondition) != 0) {
            const std::uint32_t fn = g.read32(g.read32(self + cartel_mapa_historia::tabla_virtual_sprite) + 44u);
            g.cycles(4);
            co_await g.invoke(fn, 0x00352120u, self + cartel_mapa_historia::sprite);
            g.write32(self + cartel_mapa_historia::opacidad, 0u);
            li(c, v1, g.read16(self) + 1u);
            g.cycles(5);
            g.write16(self, c.r[v1].w[0]);
            co_await g.loop(0x003520CCu);
        } else {
            g.cycles(2);
            co_await g.invoke(fn::set_float_at_12_0015F010, 0x00352090u, self + 288u);
            const std::uint32_t fn = g.read32(g.read32(self + cartel_mapa_historia::tabla_virtual_sprite) + 36u);
            g.cycles(4);
            co_await g.invoke(fn, 0x003520A0u, self + cartel_mapa_historia::sprite);
            g.cycles(2);
        }
        g.cycles(7);
        co_return c.r[v0].d[0];
    }
    li(c, v1, 14u);
    g.cycles(3);
    if (paso == 14ull) {
        c.r[v1].d[0] = g.read8(self + 578u);
        g.cycles(3);
        if (c.r[v1].d[0] == 0ull) {
            g.cycles(6);
            co_return c.r[v0].d[0];
        }
        g.cycles(2);
        co_await g.invoke(fn::get_game_001363C0, 0x00352018u);
        g.cycles(2);
        co_await g.invoke(fn::get_game_001363C0, 0x00352020u);
        g.cycles(2);
        co_await g.invoke(fn::entries_idle_001CE750, 0x00352028u, g.read32(c.r[v0].w[0] + juego::reproductor_flujos));
        g.cycles(2);
        if (c.r[v0].d[0] == 0ull) {
            g.cycles(6);
            co_return c.r[v0].d[0];
        }
        li(c, a0, g.read32(self + cartel_mapa_historia::ventana_texto));
        g.cycles(5);
        co_await g.invoke(g.read32(g.read32(c.r[a0].w[0] + 768u) + 364u), 0x00352044u);
        g.cycles(2);
        if (c.r[v0].d[0] == 0ull) {
            g.cycles(6);
            co_return c.r[v0].d[0];
        }
        li(c, v1, 20u);
        g.cycles(3);
        g.write16(self, 20u);
        g.cycles(7);
        co_return c.r[v0].d[0];
    }
    // pasos 13, 12 y 11: consulta del flujo +568/+572
    static constexpr std::uint32_t flujos[3][6] = {
        // paso, campo, vuelta 1, vuelta 2, funcion, vuelta 3
        {13u, 572u, 0x00351FA8u, 0x00351FB0u, 0x001CF210u, 0x00351FD4u},
        {12u, 568u, 0x00351F30u, 0x00351F38u, 0x001CF210u, 0x00351F5Cu},
        {11u, 568u, 0x00351EBCu, 0x00351EC4u, 0x001CF190u, 0x00351EE8u}};
    for (const auto &f : flujos) {
        li(c, v1, f[0]);
        g.cycles(3);
        if (paso != f[0]) { continue; }
        g.cycles(2);
        co_await g.invoke(fn::get_game_001363C0, f[2]);
        g.cycles(2);
        co_await g.invoke(fn::get_game_001363C0, f[3]);
        li(c, a0, g.read32(self + f[1]));
        g.cycles(3);
        li(c, v1, g.read32(c.r[v0].w[0] + juego::reproductor_flujos));
        if (c.r[a0].sd[0] >= 0) {
            li(c, v0, g.read32(c.r[v1].w[0] + 4u));
            li(c, v1, (c.r[a0].w[0] * 5u) << 3);
            g.cycles(6);
            co_await g.invoke(f[4], f[5], c.r[v0].w[0] + c.r[v1].w[0]);
            g.cycles(2);
            c.r[v1].d[0] = c.r[v0].d[0];
        } else {
            li(c, v1, f[2] == 0x00351EBCu ? 0u : 1u);
            g.cycles(1);
        }
        c.r[v1].d[0] = c.r[v1].d[0] & 255ull;
        g.cycles(3);
        if ((c.r[v1].d[0] != 0ull) == (f[2] == 0x00351EBCu)) {
            g.cycles(6);
            co_return c.r[v0].d[0];
        }
        if (f[2] == 0x00351EBCu) {
            // arranca el flujo +568
            g.cycles(2);
            const std::uint64_t ind = u64(i32(g.read32(self + 568u)));
            co_await g.invoke(fn::get_game_001363C0, 0x00351F08u);
            g.cycles(2);
            co_await g.invoke(fn::get_game_001363C0, 0x00351F10u);
            g.cycles(2);
            const std::uint32_t rep = g.read32(c.r[v0].w[0] + juego::reproductor_flujos);
            if (i64(ind) >= 0) {
                li(c, v0, f32(1.0f));
                c.f[12] = f32(1.0f);
                g.cycles(5);
                co_await g.invoke(fn::stream_player_set_volume_001CE8B0, 0x003520E8u, rep, u32(ind));
                li(c, v0, g.read32(rep + 4u));
                li(c, v1, (u32(ind) * 5u) << 3);
                c.f[12] = 0u;
                g.cycles(8);
                co_await g.invoke(fn::stream_fade_001CF5B0, 0x00352108u, c.r[v0].w[0] + c.r[v1].w[0], 0u);
                g.cycles(2);
                c.r[v1].d[0] = g.read16(self);
                co_await g.loop(0x00351F1Cu);
            } else {
                c.r[v1].d[0] = g.read16(self);
                g.cycles(1);
            }
            li(c, v1, c.r[v1].w[0] + 1u);
            g.cycles(3);
            g.write16(self, c.r[v1].w[0]);
            g.cycles(7);
            co_return c.r[v0].d[0];
        }
        if (f[2] == 0x00351F30u) {
            li(c, a0, g.read32(self + cartel_mapa_historia::ventana_texto));
            g.cycles(5);
            co_await g.invoke(g.read32(g.read32(c.r[a0].w[0] + 768u) + 376u), 0x00351F88u);
        }
        li(c, v1, 0u - 1u);
        g.write32(self + f[1], c.r[v1].w[0]);
        li(c, v1, g.read16(self) + 1u);
        g.cycles(6);
        g.write16(self, c.r[v1].w[0]);
        g.cycles(7);
        co_return c.r[v0].d[0];
    }
    li(c, v1, 10u);
    g.cycles(3);
    if (paso == 10ull) {
        // sube la opacidad +564 en 0.02 hasta 1.0
        li(c, v0, 0x00510000u);
        li(c, v1, f32(1.0f));
        li(c, a0, f32(0.02f));
        const std::uint32_t fp2 = g.read32(self + cartel_mapa_historia::opacidad);
        const std::uint32_t fp3 = g.read32(0x00510000u + 5904u);
        c.f[0] = c.r[v1].w[0];
        c.facc = fp::ee::add(c.fcr31, 0u, fp2);
        const std::uint32_t fp1 = fp::ee::madd(c.fcr31, c.facc, c.r[a0].w[0], fp3);
        fpu_compare(c, fp::key(fp1) < fp::key(c.f[0]));
        g.cycles(15);
        g.write32(self + cartel_mapa_historia::opacidad, fp1);
        if ((c.fcr31 & kFpuCondition) == 0) {
            g.write32(self + cartel_mapa_historia::opacidad, c.f[0]);
            li(c, v0, g.read16(self) + 1u);
            g.write16(self, c.r[v0].w[0]);
            g.cycles(4);
        }
        c.f[12] = g.read32(self + cartel_mapa_historia::opacidad);
        g.cycles(3);
        co_await g.invoke(fn::set_float_at_12_0015F010, 0x00351E9Cu, self + 288u);
        const std::uint32_t fn = g.read32(g.read32(self + cartel_mapa_historia::tabla_virtual_sprite) + 36u);
        g.cycles(4);
        co_await g.invoke(fn, 0x00351EACu, self + cartel_mapa_historia::sprite);
        g.cycles(9);
        co_return c.r[v0].d[0];
    }
    g.cycles(2);
    if (paso != 0ull) {
        g.cycles(9);
        co_return c.r[v0].d[0];
    }
    // paso 0: arma el sprite +96
    li(c, v0, 0x4B7FFFFDu);
    li(c, a1, c.r[sp].w[0] + 64u);
    g.write32(c.r[sp].w[0] + 72u, c.r[v0].w[0]);
    li(c, v0, f32(1.0f));
    g.write32(c.r[sp].w[0] + 64u, 0u);
    g.write32(c.r[sp].w[0] + 76u, c.r[v0].w[0]);
    g.cycles(10);
    g.write32(c.r[sp].w[0] + 68u, 0u);
    co_await g.invoke(fn::sprite_set_position_0014C5C0, 0x00351C28u, self + cartel_mapa_historia::sprite);
    // tamano como flotantes en +260/+264 y +276/+280
    static constexpr std::uint32_t tamanos[4][3] = {
        {532u, 260u, 3u}, {534u, 264u, 4u}, {532u, 276u, 6u}, {534u, 280u, 4u}};
    for (const auto &t : tamanos) {
        c.r[v0].d[0] = g.read16(self + t[0]);
        g.cycles(i32(t[2]) + 3);
        c.f[0] = fp::cvt_s_w(c.r[v0].w[0]);
        g.write32(self + t[1], c.f[0]);
        if (t[1] == 264u) {
            g.write32(self + 268u, 0u);
            g.write32(self + 272u, 0u);
        }
    }
    li(c, v0, self + cartel_mapa_historia::textura);
    g.write32(self + cartel_mapa_historia::puntero_a_textura, c.r[v0].w[0]);
    c.f[12] = g.read32(self + cartel_mapa_historia::opacidad);
    g.cycles(6);
    co_await g.invoke(fn::set_float_at_12_0015F010, 0x00351D24u, self + 288u);
    g.cycles(4);
    co_await g.invoke(g.read32(g.read32(self + cartel_mapa_historia::tabla_virtual_sprite) + 36u), 0x00351D34u, self + cartel_mapa_historia::sprite);
    g.cycles(4);
    co_await g.invoke(g.read32(g.read32(self + cartel_mapa_historia::tabla_virtual_sprite) + 40u), 0x00351D44u, self + cartel_mapa_historia::sprite);
    g.cycles(2);
    const std::uint32_t id = g.read16(c.r[gp].w[0] - gp_::idioma_voces);
    co_await g.invoke(fn::get_game_001363C0, 0x00351D4Cu);
    g.cycles(2);
    co_await g.invoke(fn::get_game_001363C0, 0x00351D54u);
    // primer flujo: nombre de la tabla 0x00479CC0 segun u16 +576
    c.r[a2].d[0] = id;
    std::uint32_t rep = g.read32(c.r[v0].w[0] + juego::reproductor_flujos);
    li(c, v1, g.read16(self + cartel_mapa_historia::indice_cartel) << 2);
    li(c, v0, 0x00480000u - 25408u + c.r[v1].w[0]);
    li(c, a1, 0x00480000u - 25312u);
    g.cycles(11);
    co_await g.invoke(fn::file_id_variant_00154200, 0x00351D80u, g.read32(c.r[v0].w[0]));
    g.cycles(3);
    co_await g.invoke(fn::stream_player_play_file_001CEAA0, 0x00351D8Cu, rep, c.r[v0].d[0]);
    g.cycles(2);
    g.write32(self + 568u, c.r[v0].w[0]);
    co_await g.invoke(fn::get_game_001363C0, 0x00351D94u);
    g.cycles(2);
    co_await g.invoke(fn::get_game_001363C0, 0x00351D9Cu);
    g.cycles(3);
    co_await g.invoke(fn::stream_player_play_file_001CEAA0, 0x00351DA8u, g.read32(c.r[v0].w[0] + juego::reproductor_flujos), 54u);
    g.write32(self + cartel_mapa_historia::flujo_fijo, c.r[v0].w[0]);
    g.cycles(3);
    const std::uint64_t ind = u64(i32(g.read32(self + cartel_mapa_historia::flujo_fijo)));
    co_await g.invoke(fn::get_game_001363C0, 0x00351DB4u);
    g.cycles(2);
    co_await g.invoke(fn::get_game_001363C0, 0x00351DBCu);
    g.cycles(2);
    rep = g.read32(c.r[v0].w[0] + juego::reproductor_flujos);
    if (i64(ind) >= 0) {
        li(c, v0, f32(1.0f));
        c.f[12] = f32(1.0f);
        g.cycles(5);
        co_await g.invoke(fn::stream_set_volume_scaled_001CE930, 0x00351DD8u, rep, u32(ind));
        li(c, v0, g.read32(rep + 4u));
        li(c, v1, (u32(ind) * 5u) << 3);
        c.f[12] = 0u;
        g.cycles(8);
        co_await g.invoke(fn::stream_fade_001CF5B0, 0x00351DF8u, c.r[v0].w[0] + c.r[v1].w[0], 0u);
    }
    li(c, a0, g.read32(self + cartel_mapa_historia::ventana_texto));
    g.cycles(5);
    co_await g.invoke(g.read32(g.read32(c.r[a0].w[0] + 768u) + 180u), 0x00351E0Cu, c.r[a0].w[0], 0u);
    g.cycles(2);
    co_await g.invoke(fn::get_game_001363C0, 0x00351E14u);
    li(c, a1, g.read32(c.r[v0].w[0] + juego::camara_principal));
    g.cycles(3);
    if (c.r[a1].d[0] != 0ull) {
        li(c, a1, c.r[a1].w[0] + camara::gestor_tareas);
        g.cycles(1);
    }
    li(c, a0, g.read32(self + cartel_mapa_historia::ventana_texto));
    g.cycles(5);
    co_await g.invoke(g.read32(g.read32(c.r[a0].w[0] + 768u) + 372u), 0x00351E38u);
    li(c, v1, 10u);
    g.cycles(3);
    g.write16(self, 10u);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_00389940: escena con ventana de dialogo (+96) sobre el objeto +60, paso en u16 +0. 0: espera el bit 4 de
// +60+505, guarda las opciones +776/+780 en +100/+102 y, con +104, restart_window_001408C0. 10: sin opcion vuelve a 30; si
// no hay ventana la crea (operator_new_00100590 de 104 bytes, task_construct_00136ED0, file_request_construct_00154D40) con el texto de la tabla
// 0x0047AAB0. 11: cierra la ventana (20) y va a 30. 20: cuando la ventana esta en 4 la destruye. 30: arranca o
// detiene el flujo +72 (stream_player_play_file_001CEAA0, stream_player_set_volume_001CE8B0, update_fade_001CF3B0). 50/51: avisa al objeto (+372), espera los
// bits de +504/+505 y elige 100 o 1000 segun +105. 1000/1001: cierra todo y llama a call_136980_if_set_then_136cf0_00136940.
Task story_map_dialog_flow_00389940(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = c.r[a0].w[0];
    const std::uint64_t self64 = c.r[a0].d[0];
    li(c, v1, 1001u);
    c.r[a0].d[0] = g.read16(self);
    g.cycles(10);
    const std::uint64_t paso = c.r[a0].d[0];
    static constexpr std::uint32_t pasos[8][2] = {
        {1001u, v1}, {1000u, v1}, {51u, v1}, {50u, a1}, {30u, a3}, {20u, a2}, {11u, v1}, {10u, v1}};
    std::uint32_t caso = 0xFFFFFFFFu;
    for (std::uint32_t k = 0; k < 8u; ++k) {
        if (k != 0u) {
            li(c, static_cast<Reg>(pasos[k][1]), pasos[k][0]);
            g.cycles(3);
        }
        if (paso == pasos[k][0]) {
            caso = pasos[k][0];
            break;
        }
    }
    if (caso == 0xFFFFFFFFu) {
        g.cycles(2);
        if (paso != 0ull) {
            g.cycles(9);
            co_return c.r[v0].d[0];
        }
        caso = 0u;
    }
    if (caso == 0u) {
        li(c, a0, g.read32(self + dialogo_mapa_historia::ventana_dialogo));
        c.r[v1].d[0] = (g.read8(c.r[a0].w[0] + ventana_de_dialogo::banderas) & 4u) != 0u ? 1ull : 0ull;
        g.cycles(6);
        if (c.r[v1].d[0] == 0ull) {
            g.cycles(6);
            co_return c.r[v0].d[0];
        }
        li(c, v1, g.read32(c.r[a0].w[0] + 776u));
        g.write16(self + dialogo_mapa_historia::indice_archivo_emergente, c.r[v1].w[0]);
        li(c, a0, 0u - 1u);
        li(c, v1, g.read32(g.read32(self + dialogo_mapa_historia::ventana_dialogo) + 780u));
        g.write16(self + dialogo_mapa_historia::indice_voz, c.r[v1].w[0]);
        li(c, v1, g.read32(self + dialogo_mapa_historia::ventana_dialogo));
        g.write32(c.r[v1].w[0] + 776u, c.r[a0].w[0]);
        g.write32(c.r[v1].w[0] + 780u, c.r[a0].w[0]);
        c.r[v1].d[0] = g.read8(self + 104u);
        g.cycles(13);
        if (c.r[v1].d[0] != 0ull) {
            g.cycles(2);
            co_await g.invoke(fn::restart_window_001408C0, 0x00389C84u, g.read32(self + dialogo_mapa_historia::ventana_dialogo));
            li(c, a0, g.read32(self + dialogo_mapa_historia::ventana_dialogo));
            c.r[v1].d[0] = g.read8(c.r[a0].w[0] + ventana_de_dialogo::banderas) & 251u;
            g.cycles(5);
            g.write8(c.r[a0].w[0] + ventana_de_dialogo::banderas, c.r[v1].w[0]);
            co_await g.loop(0x00389A18u);
        }
        li(c, v1, 10u);
        g.write16(self, 10u);
        g.cycles(2);
        caso = 10u;
    }
    if (caso == 10u) {
        c.r[a0].sd[0] = i16(g.read16(self + dialogo_mapa_historia::indice_archivo_emergente));
        li(c, v1, 0u - 1u);
        g.cycles(4);
        if (c.r[a0].d[0] == c.r[v1].d[0]) {
            li(c, v1, 30u);
            g.cycles(3);
            g.write16(self, 30u);
            co_await g.loop(0x00389C74u);
            g.cycles(7);
            co_return c.r[v0].d[0];
        }
        li(c, a1, g.read32(self + 96u));
        g.cycles(3);
        if (c.r[a1].d[0] != 0ull) {
            li(c, a0, 30u);
            li(c, v1, 20u);
            g.write16(c.r[a1].w[0], 30u);
            g.cycles(5);
            g.write16(self, 20u);
            g.cycles(7);
            co_return c.r[v0].d[0];
        }
        // crea la ventana
        g.cycles(2);
        co_await g.invoke(fn::operator_new_00100590, 0x00389CA0u, 104u);
        g.cycles(2);
        std::uint32_t ventana = c.r[v0].w[0];
        if (c.r[v0].d[0] != 0ull) {
            g.cycles(3);
            co_await g.invoke(fn::task_construct_00136ED0, 0x00389CB4u, c.r[v0].d[0], 1536u);
            li(c, v1, 0x004D0000u - 1368u);
            g.write32(ventana + 56u, 0x004D0000u - 1376u);
            li(c, a0, ventana + 76u);
            li(c, v0, 0x004D0000u - 1356u);
            g.write32(ventana + 20u, c.r[v1].w[0]);
            g.write32(ventana + 36u, c.r[v0].w[0]);
            g.write32(ventana + 60u, 0u);
            g.write32(ventana + 64u, 0u);
            g.write32(ventana + 68u, 0u);
            g.cycles(15);
            g.write32(ventana + 72u, 0u);
            co_await g.invoke(fn::file_request_construct_00154D40, 0x00389CF0u);
        }
        g.write32(self + 96u, ventana);
        li(c, v0, g.read32(c.r[gp].w[0] - gp_::puntero_estado_mapa_historia));
        g.cycles(4);
        co_await g.invoke(fn::get_child_60_word_144_00379B40, 0x00389D00u, g.read32(c.r[v0].w[0] + escena_historia::tarea_unidades));
        // texto de la opcion +100
        const std::uint32_t opcion = u32(i16(g.read16(self + dialogo_mapa_historia::indice_archivo_emergente)));
        li(c, v1, f32(990.0f));
        ventana = g.read32(self + 96u);
        li(c, a0, 0x00480000u - 21840u);
        g.write32(ventana + 60u, c.r[v0].w[0]);
        g.write32(ventana + 100u, c.r[v1].w[0]);
        li(c, a1, g.read32(c.r[a0].w[0] + (opcion << 2)));
        g.cycles(15);
        co_await g.invoke(g.read32(g.read32(ventana + 92u) + 12u), 0x00389D3Cu, ventana + 76u);
        g.cycles(4);
        co_await g.invoke(g.read32(g.read32(ventana + 92u) + 32u), 0x00389D4Cu, ventana + 76u);
        g.cycles(2);
        co_await g.invoke(fn::operator_new_array_00100480, 0x00389D54u, c.r[v0].d[0]);
        g.write32(ventana + 72u, c.r[v0].w[0]);
        g.cycles(8);
        co_await g.invoke(g.read32(g.read32(ventana + 92u) + 20u), 0x00389D74u, ventana + 76u,
                          g.read32(ventana + 72u), 0u, 0u);
        g.cycles(3);
        co_await g.invoke(fn::task_add_child_00137320, 0x00389D80u, self64, g.read32(self + 96u));
        li(c, v1, g.read16(self) + 1u);
        g.cycles(4);
        g.write16(self, c.r[v1].w[0]);
        co_await g.loop(0x00389C74u);
        g.cycles(7);
        co_return c.r[v0].d[0];
    }
    if (caso == 11u) {
        li(c, a1, g.read32(self + 96u));
        li(c, v1, 10u);
        c.r[a0].d[0] = g.read16(c.r[a1].w[0]);
        g.cycles(5);
        if (c.r[a0].d[0] != 10ull) {
            g.cycles(6);
            co_return c.r[v0].d[0];
        }
        g.write16(c.r[a1].w[0], c.r[a2].w[0]);
        g.cycles(3);
        g.write16(self, c.r[a3].w[0]);
        g.cycles(7);
        co_return c.r[v0].d[0];
    }
    if (caso == 20u) {
        li(c, a0, g.read32(self + 96u));
        li(c, v1, 4u);
        li(c, a1, g.read32(c.r[a0].w[0] + tarea_base::estado_ejecucion));
        g.cycles(5);
        if (c.r[a1].d[0] != estado_tarea::terminada) {
            g.cycles(6);
            co_return c.r[v0].d[0];
        }
        g.cycles(2);
        if (c.r[a0].d[0] != 0ull) {
            g.cycles(4);
            co_await g.invoke(g.read32(g.read32(c.r[a0].w[0] + 56u) + 44u), 0x00389A9Cu, c.r[a0].d[0], 1u);
        }
        g.write32(self + 96u, 0u);
        li(c, v1, 10u);
        g.cycles(4);
        g.write16(self, 10u);
        g.cycles(7);
        co_return c.r[v0].d[0];
    }
    if (caso == 30u) {
        c.r[a0].sd[0] = i16(g.read16(self + dialogo_mapa_historia::indice_voz));
        li(c, v1, 0u - 1u);
        g.cycles(4);
        if (c.r[a0].d[0] == c.r[v1].d[0]) {
            g.cycles(2);
            g.write16(self, c.r[a1].w[0]);
            co_await g.loop(0x00389C74u);
            g.cycles(7);
            co_return c.r[v0].d[0];
        }
        li(c, v0, g.read32(self + 72u));
        g.cycles(3);
        if (c.r[v0].d[0] == c.r[v1].d[0]) {
            // arranca el flujo de la opcion +102
            g.cycles(2);
            const std::uint32_t id = g.read16(c.r[gp].w[0] - gp_::idioma_voces);
            co_await g.invoke(fn::get_game_001363C0, 0x00389AD0u);
            g.cycles(2);
            co_await g.invoke(fn::get_game_001363C0, 0x00389AD8u);
            c.r[a2].d[0] = id;
            const std::uint32_t rep = g.read32(c.r[v0].w[0] + juego::reproductor_flujos);
            li(c, v1, u32(i16(g.read16(self + dialogo_mapa_historia::indice_voz))) << 2);
            li(c, v0, 0x00480000u - 21008u + c.r[v1].w[0]);
            li(c, a1, 0x00480000u - 21728u);
            g.cycles(11);
            co_await g.invoke(fn::file_id_variant_00154200, 0x00389B04u, g.read32(c.r[v0].w[0]));
            g.cycles(3);
            co_await g.invoke(fn::stream_player_play_file_001CEAA0, 0x00389B10u, rep, c.r[v0].w[0]);
            g.write32(self + 72u, c.r[v0].w[0]);
            g.cycles(3);
            const std::int32_t ind = i32(g.read32(self + 72u));
            co_await g.invoke(fn::get_game_001363C0, 0x00389B1Cu);
            g.cycles(2);
            co_await g.invoke(fn::get_game_001363C0, 0x00389B24u);
            g.cycles(2);
            const std::uint32_t rep2 = g.read32(c.r[v0].w[0] + juego::reproductor_flujos);
            if (ind >= 0) {
                li(c, v0, f32(1.0f));
                c.f[12] = f32(1.0f);
                g.cycles(5);
                co_await g.invoke(fn::stream_player_set_volume_001CE8B0, 0x00389DB0u, rep2, u32(ind));
                li(c, v0, g.read32(rep2 + 4u));
                li(c, v1, (u32(ind) * 5u) << 3);
                c.f[12] = 0u;
                g.cycles(8);
                co_await g.invoke(fn::stream_fade_001CF5B0, 0x00389DD0u, c.r[v0].w[0] + c.r[v1].w[0], 0u);
                g.cycles(2);
                li(c, v1, 50u);
                co_await g.loop(0x00389B30u);
            } else {
                li(c, v1, 50u);
                g.cycles(1);
            }
            g.cycles(2);
            g.write16(self, 50u);
            g.cycles(7);
            co_return c.r[v0].d[0];
        }
        // detiene el flujo +72
        g.write32(c.r[sp].w[0] + 76u, 0u);
        g.cycles(3);
        const std::int32_t ind = i32(g.read32(self + 72u));
        co_await g.invoke(fn::get_game_001363C0, 0x00389B44u);
        g.cycles(2);
        co_await g.invoke(fn::get_game_001363C0, 0x00389B4Cu);
        g.cycles(2);
        li(c, v1, g.read32(c.r[v0].w[0] + juego::reproductor_flujos));
        if (ind >= 0) {
            li(c, v0, g.read32(c.r[v1].w[0] + 4u));
            li(c, a1, c.r[sp].w[0] + 76u);
            li(c, v1, (u32(ind) * 5u) << 3);
            g.cycles(7);
            co_await g.invoke(fn::update_fade_001CF3B0, 0x00389DF4u, c.r[v0].w[0] + c.r[v1].w[0]);
            g.cycles(2);
            li(c, v1, 0u - 1u);
            co_await g.loop(0x00389B58u);
        } else {
            li(c, v1, 0u - 1u);
            g.cycles(1);
        }
        g.cycles(2);
        g.write32(self + 72u, c.r[v1].w[0]);
        g.cycles(7);
        co_return c.r[v0].d[0];
    }
    if (caso == 50u) {
        c.r[v1].d[0] = g.read8(self + 104u);
        g.cycles(3);
        if (c.r[v1].d[0] != 0ull) {
            g.cycles(2);
            co_await g.invoke(fn::get_game_001363C0, 0x00389E0Cu);
            li(c, a1, g.read32(c.r[v0].w[0] + juego::camara_principal));
            g.cycles(3);
            if (c.r[a1].d[0] != 0ull) {
                li(c, a1, c.r[a1].w[0] + camara::gestor_tareas);
                g.cycles(1);
            }
            li(c, a0, g.read32(self + dialogo_mapa_historia::ventana_dialogo));
            g.cycles(5);
            co_await g.invoke(g.read32(g.read32(c.r[a0].w[0] + ventana_de_dialogo::tabla_virtual) + 372u), 0x00389E30u);
            g.cycles(2);
            g.write8(self + 104u, 0u);
            co_await g.loop(0x00389B7Cu);
        } else {
            li(c, a0, g.read32(self + dialogo_mapa_historia::ventana_dialogo));
            c.r[v1].d[0] = g.read8(c.r[a0].w[0] + ventana_de_dialogo::banderas) & 251u;
            g.write8(c.r[a0].w[0] + ventana_de_dialogo::banderas, c.r[v1].w[0]);
            g.cycles(4);
        }
        li(c, v1, g.read16(self) + 1u);
        g.write16(self, c.r[v1].w[0]);
        g.cycles(3);
        caso = 51u;
    }
    if (caso == 51u) {
        li(c, a0, g.read32(self + dialogo_mapa_historia::ventana_dialogo));
        c.r[v1].d[0] = (g.read8(c.r[a0].w[0] + ventana_de_dialogo::banderas_principales) & 1u) != 0u ? 1ull : 0ull;
        g.cycles(6);
        if (c.r[v1].d[0] == 0ull) {
            c.r[v1].d[0] = (g.read8(c.r[a0].w[0] + ventana_de_dialogo::banderas) & 4u) != 0u ? 1ull : 0ull;
            g.cycles(5);
            if (c.r[v1].d[0] == 0ull) {
                g.cycles(6);
                co_return c.r[v0].d[0];
            }
            g.cycles(2);
            g.write16(self, 0u);
            g.cycles(7);
            co_return c.r[v0].d[0];
        }
        // detiene el flujo +72 si hay
        li(c, a0, g.read32(self + 72u));
        li(c, v1, 0u - 1u);
        g.cycles(4);
        bool leido = false;
        if (c.r[a0].d[0] != c.r[v1].d[0]) {
            g.write32(c.r[sp].w[0] + 72u, 0u);
            g.cycles(3);
            const std::int32_t ind = i32(g.read32(self + 72u));
            co_await g.invoke(fn::get_game_001363C0, 0x00389E78u);
            g.cycles(2);
            co_await g.invoke(fn::get_game_001363C0, 0x00389E80u);
            g.cycles(2);
            li(c, v1, g.read32(c.r[v0].w[0] + juego::reproductor_flujos));
            if (ind < 0) {
                co_await g.loop(0x00389E48u);
            } else {
                li(c, v0, g.read32(c.r[v1].w[0] + 4u));
                li(c, a1, c.r[sp].w[0] + 72u);
                li(c, v1, (u32(ind) * 5u) << 3);
                g.cycles(7);
                co_await g.invoke(fn::update_fade_001CF3B0, 0x00389EA4u, c.r[v0].w[0] + c.r[v1].w[0]);
                g.cycles(2);
                c.r[v1].d[0] = g.read8(self + dialogo_mapa_historia::modo);
                co_await g.loop(0x00389E4Cu);
                leido = true;
            }
        }
        if (!leido) {
            c.r[v1].d[0] = g.read8(self + dialogo_mapa_historia::modo);
            g.cycles(1);
        }
        g.cycles(2);
        li(c, v1, c.r[v1].d[0] != 0ull ? 1000u : 100u);
        g.cycles(3);
        g.write16(self, c.r[v1].w[0]);
        co_await g.loop(0x00389C74u);
        g.cycles(7);
        co_return c.r[v0].d[0];
    }
    if (caso == 1000u) {
        li(c, v1, g.read32(self + 96u));
        g.cycles(3);
        if (c.r[v1].d[0] != 0ull) {
            li(c, v0, 30u);
            g.write16(c.r[v1].w[0], 30u);
            g.cycles(2);
        }
        li(c, a0, g.read32(self + dialogo_mapa_historia::ventana_dialogo));
        g.cycles(5);
        co_await g.invoke(g.read32(g.read32(c.r[a0].w[0] + ventana_de_dialogo::tabla_virtual) + 376u), 0x00389BE4u);
        li(c, v1, g.read16(self) + 1u);
        g.write16(self, c.r[v1].w[0]);
        g.cycles(3);
    }
    // 1000 y 1001: espera la ventana y el objeto y cierra todo
    li(c, v1, g.read32(self + 96u));
    g.cycles(3);
    if (c.r[v1].d[0] != 0ull) {
        li(c, a0, g.read32(c.r[v1].w[0] + tarea_base::estado_ejecucion));
        li(c, v1, 4u);
        g.cycles(4);
        if (c.r[a0].d[0] != estado_tarea::terminada) {
            g.cycles(6);
            co_return c.r[v0].d[0];
        }
    }
    li(c, a0, g.read32(self + dialogo_mapa_historia::ventana_dialogo));
    g.cycles(5);
    co_await g.invoke(g.read32(g.read32(c.r[a0].w[0] + ventana_de_dialogo::tabla_virtual) + 364u), 0x00389C20u);
    g.cycles(2);
    if (c.r[v0].d[0] == 0ull) {
        g.cycles(6);
        co_return c.r[v0].d[0];
    }
    li(c, a0, g.read32(self + dialogo_mapa_historia::ventana_dialogo));
    g.cycles(3);
    if (c.r[a0].d[0] != 0ull) {
        g.cycles(4);
        co_await g.invoke(g.read32(g.read32(c.r[a0].w[0] + ventana_de_dialogo::tabla_virtual) + 156u), 0x00389C44u, c.r[a0].d[0], 1u);
    }
    g.write32(self + dialogo_mapa_historia::ventana_dialogo, 0u);
    li(c, a0, g.read32(self + 96u));
    g.cycles(4);
    if (c.r[a0].d[0] != 0ull) {
        g.cycles(4);
        co_await g.invoke(g.read32(g.read32(c.r[a0].w[0] + tarea_base::tabla_virtual_terciaria) + 44u), 0x00389C64u, c.r[a0].d[0], 1u);
    }
    g.write32(self + 96u, 0u);
    g.cycles(4);
    g.write32(self + 64u, 0u);
    co_await g.invoke(fn::call_136980_if_set_then_136cf0_00136940, 0x00389C74u, self64);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_0038AA30: anillo de elementos de 112 bytes (puntero en +60, cantidad en +78, divisiones en +76) con estado
// en el primer halfword. Paso 0: suma 0x00511710 a +68 hasta llegar a +64. Pasos 1 y 2: vector3_tween_update_00223580 sobre +80 y
// para cada elemento escala +72*+160 y angulo +96 + (i - n/2)*2pi/+76 llevado a [-pi, pi] con forward_to_fmodf_0011D2A0;
// se lo pasa al metodo +12 del hijo +96. El paso 2 ademas esconde (metodo +28) los de angulo bajo 0x3FD1CDC3 y
// espera el bit 2 de +80. Paso 3: baja +72 en 0.025*0x00511710 hasta 0 y pasa a 1000. Paso 1000: metodo +20 en
// cada elemento. Paso 1001: si todos confirman (metodo +24) llama a call_136980_if_set_then_136cf0_00136940.
Task story_map_ring_menu_0038AA30(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self64 = c.r[a0].d[0];
    const std::uint32_t self = c.r[a0].w[0];
    constexpr std::uint32_t kPi = 0x40490FDBu;
    // angulo del elemento i sin ajustar; deja f13 = 2pi y la comparacion angulo <= pi en la condicion
    auto angulo = [&](std::uint32_t i) -> std::uint32_t {
        c.r[v1].d[0] = g.read16(self + menu_anillo_historia::cantidad_elementos);
        c.r[v0].d[0] = g.read16(self + menu_anillo_historia::posiciones_por_vuelta);
        li(c, v1, c.r[v1].w[0] >> 1);
        li(c, v1, i - c.r[v1].w[0]);
        c.f[0] = c.r[v1].w[0];
        const std::uint32_t desfase = fp::cvt_s_w(c.f[0]);
        c.f[0] = c.r[v0].w[0];
        c.f[0] = fp::cvt_s_w(c.f[0]);
        li(c, v0, 0x40C90000u);
        c.r[v1].d[0] = c.r[v0].d[0] | 4059ull;  // = 6.2831855f
        c.f[13] = c.r[v1].w[0];
        li(c, v0, kPi);
        const std::uint32_t tramo = fp::ee::div(c.fcr31, c.f[13], c.f[0]);
        const std::uint32_t inicio = g.read32(self + menu_anillo_historia::angulo_inicial);
        c.f[0] = 0u;
        c.facc = fp::ee::add(c.fcr31, c.f[0], inicio);
        const std::uint32_t res = fp::ee::madd(c.fcr31, c.facc, desfase, tramo);
        fpu_compare(c, fp::key(res) <= fp::key(kPi));
        return res;
    };
    // escala +72 * +160 del menu
    auto escala = [&]() {
        return fp::ee::mul(c.fcr31, g.read32(self + 72u), g.read32(self + 160u));
    };
    g.cycles(11);
    co_await g.invoke(fn::get_pads_00135C90, 0x0038AA5Cu);
    c.r[a0].d[0] = c.r[v0].d[0];
    g.cycles(3);
    c.r[a1].d[0] = 0ull;
    co_await g.invoke(fn::pad_get_pressed_0013B180, 0x0038AA68u);
    c.r[a0].d[0] = g.read16(self);
    li(c, v1, 1001u);
    g.cycles(4);
    const std::uint64_t paso = c.r[a0].d[0];
    if (paso == 1001ull) {
        c.r[v1].d[0] = g.read16(self + menu_anillo_historia::cantidad_elementos);
        bool todos = true;
        c.r[v1].d[0] = c.r[v1].d[0] != 0ull ? 1ull : 0ull;
        g.cycles(5);
        if (c.r[v1].d[0] != 0ull) {
            g.cycles(1);
            std::uint32_t desp = 0;
            for (std::uint32_t i = 0;;) {
                li(c, v0, g.read32(self + menu_anillo_historia::elementos));
                li(c, a0, c.r[v0].w[0] + desp);
                g.cycles(6);
                co_await g.invoke(g.read32(g.read32(c.r[a0].w[0] + 16u) + 24u), 0x0038AFACu);
                g.cycles(2);
                if (c.r[v0].d[0] == 0ull) {
                    todos = false;
                    g.cycles(1);
                }
                const std::uint32_t n = g.read16(self + menu_anillo_historia::cantidad_elementos);
                ++i;
                li(c, v1, i < n ? 1u : 0u);
                g.cycles(5);
                desp += 112u;
                if (i >= n) {
                    break;
                }
                co_await g.loop(0x0038AF94u);
            }
            g.cycles(2);
            co_await g.loop(0x0038AE64u);
        }
        g.cycles(2);
        if (!todos) {
            g.cycles(10);
            co_return c.r[v0].d[0];
        }
        g.cycles(2);
        c.r[a0].d[0] = self64;
        co_await g.invoke(fn::call_136980_if_set_then_136cf0_00136940, 0x0038AE74u);
        g.cycles(11);
        co_return c.r[v0].d[0];
    }
    li(c, v1, 1000u);
    g.cycles(3);
    if (paso == 1000ull) {
        c.r[v1].d[0] = g.read16(self + menu_anillo_historia::cantidad_elementos);
        c.r[v1].d[0] = c.r[v1].d[0] != 0ull ? 1ull : 0ull;
        g.cycles(4);
        if (c.r[v1].d[0] != 0ull) {
            g.cycles(1);
            std::uint32_t desp = 0;
            for (std::uint32_t i = 0;;) {
                li(c, v0, g.read32(self + menu_anillo_historia::elementos));
                li(c, a0, c.r[v0].w[0] + desp);
                g.cycles(6);
                co_await g.invoke(g.read32(g.read32(c.r[a0].w[0] + 16u) + 20u), 0x0038AF74u);
                const std::uint32_t n = g.read16(self + menu_anillo_historia::cantidad_elementos);
                ++i;
                li(c, v1, i < n ? 1u : 0u);
                g.cycles(5);
                desp += 112u;
                if (i >= n) {
                    break;
                }
                co_await g.loop(0x0038AF5Cu);
            }
            g.cycles(2);
            c.r[v1].d[0] = g.read16(self);
            co_await g.loop(0x0038AE44u);
        } else {
            c.r[v1].d[0] = g.read16(self);
            g.cycles(1);
        }
        li(c, v1, c.r[v1].w[0] + 1u);
        g.cycles(3);
        g.write16(self, c.r[v1].w[0]);
        g.cycles(11);
        co_return c.r[v0].d[0];
    }
    li(c, v1, 3u);
    g.cycles(3);
    if (paso == 3ull) {
        li(c, v1, 0x00510000u);
        li(c, a0, f32(0.025f));
        c.f[0] = 0u;
        c.facc = fp::ee::add(c.fcr31, c.f[0], g.read32(self + 72u));
        const std::uint32_t resto = fp::ee::msub(c.fcr31, c.facc, c.r[a0].w[0], g.read32(dato::paso_tiempo_combate));
        fpu_compare(c, fp::key(resto) < fp::key(c.f[0]));
        g.cycles(12);
        g.write32(self + 72u, resto);
        if ((c.fcr31 & kFpuCondition) != 0) {
            g.cycles(2);
            g.write32(self + 72u, c.f[0]);
            co_await g.loop(0x0038ADFCu);
        }
        c.r[v1].d[0] = g.read16(self + menu_anillo_historia::cantidad_elementos);
        c.r[v1].d[0] = c.r[v1].d[0] != 0ull ? 1ull : 0ull;
        g.cycles(4);
        if (c.r[v1].d[0] != 0ull) {
            g.cycles(1);
            std::uint32_t desp = 0;
            for (std::uint32_t i = 0;;) {
                li(c, v0, g.read32(self + menu_anillo_historia::elementos));
                li(c, a0, c.r[v0].w[0] + desp);
                c.f[0] = escala();
                g.write32(c.r[a0].w[0] + 68u, c.f[0]);
                c.f[0] = escala();
                g.write32(c.r[a0].w[0] + 64u, c.f[0]);
                g.cycles(14);
                co_await g.invoke(g.read32(g.read32(c.r[a0].w[0] + 16u) + 36u), 0x0038AF3Cu);
                const std::uint32_t n = g.read16(self + menu_anillo_historia::cantidad_elementos);
                ++i;
                li(c, v1, i < n ? 1u : 0u);
                g.cycles(5);
                desp += 112u;
                if (i >= n) {
                    break;
                }
                co_await g.loop(0x0038AF04u);
            }
            g.cycles(2);
            co_await g.loop(0x0038AE10u);
        } else {
            g.cycles(1);
        }
        c.f[0] = 0u;
        fpu_compare(c, fp::key(c.f[0]) == fp::key(g.read32(self + 72u)));
        g.cycles(5);
        if (!(c.fcr31 & kFpuCondition)) {
            g.cycles(10);
            co_return c.r[v0].d[0];
        }
        li(c, v1, 1000u);
        g.cycles(3);
        g.write16(self, c.r[v1].w[0]);
        g.cycles(11);
        co_return c.r[v0].d[0];
    }
    li(c, v1, 2u);
    g.cycles(3);
    if (paso == 2ull) {
        li(c, v0, 0x00510000u);
        c.f[12] = g.read32(dato::paso_tiempo_combate);
        g.cycles(4);
        co_await g.invoke(fn::vector3_tween_update_00223580, 0x0038AC58u, self + menu_anillo_historia::animacion_color);
        c.r[v1].d[0] = g.read16(self + menu_anillo_historia::cantidad_elementos);
        g.cycles(4);
        if (c.r[v1].d[0] != 0ull) {
            g.cycles(4);
            std::uint32_t desp = 0;
            for (std::uint32_t i = 0;;) {
                li(c, v0, g.read32(self + menu_anillo_historia::elementos));
                const std::uint32_t elem = c.r[v0].w[0] + desp;
                c.f[0] = escala();
                g.write32(elem + 68u, c.f[0]);
                c.f[0] = escala();
                g.write32(elem + 64u, c.f[0]);
                const std::uint32_t ang = angulo(i);
                g.cycles(35);
                const std::uint32_t hijo = elem + 96u;
                if (!(c.fcr31 & kFpuCondition)) {
                    g.cycles(2);
                    c.f[12] = fp::ee::add(c.fcr31, kPi, ang);
                    co_await g.invoke(fn::forward_to_fmodf_0011D2A0, 0x0038AEC0u);
                    li(c, v0, kPi);
                    g.cycles(5);
                    c.f[12] = fp::ee::sub(c.fcr31, c.f[0], kPi);
                    co_await g.loop(0x0038AD40u);
                } else {
                    li(c, v0, 0xC0490FDBu);
                    c.f[0] = c.r[v0].w[0];
                    fpu_compare(c, fp::key(ang) < fp::key(c.f[0]));
                    g.cycles(7);
                    if ((c.fcr31 & kFpuCondition) != 0) {
                        g.cycles(2);
                        c.f[12] = fp::ee::sub(c.fcr31, ang, kPi);
                        co_await g.invoke(fn::forward_to_fmodf_0011D2A0, 0x0038AEE0u);
                        li(c, v0, kPi);
                        g.cycles(5);
                        c.f[12] = fp::ee::add(c.fcr31, kPi, c.f[0]);
                        co_await g.loop(0x0038AD40u);
                    } else {
                        c.f[12] = ang;
                        g.cycles(1);
                    }
                }
                g.cycles(4);
                li(c, a0, hijo);
                co_await g.invoke(g.read32(g.read32(hijo + 4u) + 12u), 0x0038AD50u);
                li(c, v0, 0x3FD1CDC3u);
                c.f[0] = c.r[v0].w[0];
                fpu_compare(c, fp::key(ang) < fp::key(c.f[0]));
                g.cycles(7);
                if ((c.fcr31 & kFpuCondition) != 0) {
                    li(c, a0, elem);
                    g.cycles(5);
                    c.r[a1].d[0] = 0ull;
                    co_await g.invoke(g.read32(g.read32(elem + 16u) + 28u), 0x0038AD80u);
                }
                g.cycles(4);
                li(c, a0, elem);
                co_await g.invoke(g.read32(g.read32(elem + 16u) + 36u), 0x0038AD90u);
                const std::uint32_t n = g.read16(self + menu_anillo_historia::cantidad_elementos);
                ++i;
                li(c, v1, i < n ? 1u : 0u);
                g.cycles(5);
                desp += 112u;
                if (i >= n) {
                    break;
                }
                co_await g.loop(0x0038AC78u);
            }
            g.cycles(1);
        }
        c.r[v1].d[0] = (g.read8(self + menu_anillo_historia::animacion_color) & 2u) != 0u ? 1ull : 0ull;
        g.cycles(5);
        if (c.r[v1].d[0] != 0ull) {
            g.cycles(10);
            co_return c.r[v0].d[0];
        }
        li(c, v1, g.read16(self) + 1u);
        g.cycles(4);
        g.write16(self, c.r[v1].w[0]);
        g.cycles(11);
        co_return c.r[v0].d[0];
    }
    li(c, v1, 1u);
    g.cycles(3);
    if (paso == 1ull) {
        li(c, v0, 0x00510000u);
        c.f[12] = g.read32(dato::paso_tiempo_combate);
        g.cycles(4);
        co_await g.invoke(fn::vector3_tween_update_00223580, 0x0038AAFCu, self + menu_anillo_historia::animacion_color);
        c.r[v1].d[0] = g.read16(self + menu_anillo_historia::cantidad_elementos);
        g.cycles(4);
        if (c.r[v1].d[0] != 0ull) {
            g.cycles(4);
            std::uint32_t desp = 0;
            for (std::uint32_t i = 0;;) {
                li(c, v0, g.read32(self + menu_anillo_historia::elementos));
                const std::uint32_t elem = c.r[v0].w[0] + desp;
                c.f[0] = escala();
                g.write32(elem + 68u, c.f[0]);
                c.f[12] = angulo(i);
                g.cycles(31);
                const std::uint32_t hijo = elem + 96u;
                if (!(c.fcr31 & kFpuCondition)) {
                    g.cycles(2);
                    c.f[12] = fp::ee::add(c.fcr31, kPi, c.f[12]);
                    co_await g.invoke(fn::forward_to_fmodf_0011D2A0, 0x0038AE84u);
                    li(c, v0, kPi);
                    g.cycles(5);
                    c.f[12] = fp::ee::sub(c.fcr31, c.f[0], kPi);
                    co_await g.loop(0x0038ABD0u);
                } else {
                    li(c, v0, 0xC0490FDBu);
                    c.f[0] = c.r[v0].w[0];
                    fpu_compare(c, fp::key(c.f[12]) < fp::key(c.f[0]));
                    g.cycles(7);
                    if ((c.fcr31 & kFpuCondition) != 0) {
                        g.cycles(2);
                        c.f[12] = fp::ee::sub(c.fcr31, c.f[12], kPi);
                        co_await g.invoke(fn::forward_to_fmodf_0011D2A0, 0x0038AEA0u);
                        li(c, v0, kPi);
                        g.cycles(5);
                        c.f[12] = fp::ee::add(c.fcr31, kPi, c.f[0]);
                        co_await g.loop(0x0038ABD0u);
                    }
                }
                g.cycles(4);
                li(c, a0, hijo);
                co_await g.invoke(g.read32(g.read32(hijo + 4u) + 12u), 0x0038ABE0u);
                g.cycles(4);
                li(c, a0, elem);
                co_await g.invoke(g.read32(g.read32(elem + 16u) + 36u), 0x0038ABF0u);
                li(c, v0, g.read32(c.r[gp].w[0] - gp_::puntero_estado_mapa_historia));
                li(c, v0, g.read32(c.r[v0].w[0] + escena_historia::tarea_unidades));
                li(c, a1, g.read32(c.r[v0].w[0] + tarea_cuatro_unidades::vista_camara_a));
                g.cycles(7);
                li(c, a0, elem);
                co_await g.invoke(g.read32(g.read32(elem + 16u) + 40u), 0x0038AC0Cu);
                li(c, a0, elem);
                g.cycles(5);
                li(c, a1, 1u);
                co_await g.invoke(g.read32(g.read32(elem + 16u) + 28u), 0x0038AC20u);
                const std::uint32_t n = g.read16(self + menu_anillo_historia::cantidad_elementos);
                ++i;
                li(c, v1, i < n ? 1u : 0u);
                g.cycles(5);
                desp += 112u;
                if (i >= n) {
                    break;
                }
                co_await g.loop(0x0038AB1Cu);
            }
            g.cycles(1);
        }
        li(c, v1, g.read16(self) + 1u);
        g.cycles(4);
        g.write16(self, c.r[v1].w[0]);
        g.cycles(11);
        co_return c.r[v0].d[0];
    }
    g.cycles(2);
    if (paso != 0ull) {
        g.cycles(13);
        co_return c.r[v0].d[0];
    }
    li(c, v1, 0x00510000u);
    c.f[0] = g.read32(dato::paso_tiempo_combate);
    const std::uint32_t tiempo = fp::ee::add(c.fcr31, g.read32(self + menu_anillo_historia::tiempo), c.f[0]);
    g.write32(self + menu_anillo_historia::tiempo, tiempo);
    c.f[0] = g.read32(self + menu_anillo_historia::duracion);
    fpu_compare(c, fp::key(tiempo) < fp::key(c.f[0]));
    g.cycles(9);
    if ((c.fcr31 & kFpuCondition) != 0) {
        g.cycles(10);
        co_return c.r[v0].d[0];
    }
    li(c, v1, g.read16(self) + 1u);
    g.cycles(4);
    g.write16(self, c.r[v1].w[0]);
    g.cycles(11);
    co_return c.r[v0].d[0];
}

// scene_swap_double_buffered_sprite_entry_00395D90: la entrada de 848 bytes numero +564 (u16) de la tabla en +72 recibe dialogue_store_value_512_target_508_00140920 con [[[+60]+20]]
// sumado a [[+60]+24], su metodo +180 (por el puntero en +768) con +562 (u16) y set_short_at_604_to_6000_00140900. Arma en la pila (sp+32)
// el vector (0, [otra+52] + 432.0, 0x4B7FFFEF, 1.0), donde otra es la entrada numero +564 xor 1, y se lo pasa a
// sprite_set_position_0014C5C0 con la entrada +16; despues sprite_update_alpha_rect_and_color_0014BBD0 con la entrada +16 y +564 = (+564 + 1) & 1.
Task scene_swap_double_buffered_sprite_entry_00395D90(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = c.r[a0].w[0];
    li(c, v0, 848u);
    c.r[a1].d[0] = g.read16(self + escena_fundido_voz_camara::indice_ventana_activa);
    li(c, a2, g.read32(self + escena_fundido_voz_camara::archivo_paquete));
    mmi::mult(c, 0, c.r[a1].w[0], c.r[v0].w[0]);
    c.r[a1].d[0] = c.lo.d[0];
    li(c, a0, g.read32(self + escena_fundido_voz_camara::ventanas_dialogo));
    li(c, v1, g.read32(c.r[a2].w[0] + 24u));
    li(c, v0, g.read32(c.r[a2].w[0] + 20u));
    li(c, a0, c.r[a0].w[0] + c.r[a1].w[0]);
    li(c, v0, g.read32(c.r[v0].w[0]));
    g.cycles(15);
    co_await g.invoke(fn::dialogue_store_value_512_target_508_00140920, 0x00395DCCu, c.r[a0].d[0], c.r[v1].w[0] + c.r[v0].w[0]);
    c.r[a0].d[0] = g.read16(self + escena_fundido_voz_camara::indice_ventana_activa);
    li(c, v1, 848u);
    li(c, v0, g.read32(self + escena_fundido_voz_camara::ventanas_dialogo));
    mmi::mult(c, 0, c.r[a0].w[0], c.r[v1].w[0]);
    c.r[v1].d[0] = c.lo.d[0];
    li(c, a0, c.r[v0].w[0] + c.r[v1].w[0]);
    li(c, t9, g.read32(g.read32(c.r[a0].w[0] + 768u) + 180u));
    g.cycles(9);
    c.r[a1].d[0] = g.read16(self + escena_fundido_voz_camara::indice_entrada);
    co_await g.invoke(c.r[t9].w[0], 0x00395DF0u);
    c.r[a0].d[0] = g.read16(self + escena_fundido_voz_camara::indice_ventana_activa);
    li(c, v1, 848u);
    li(c, v0, g.read32(self + escena_fundido_voz_camara::ventanas_dialogo));
    mmi::mult(c, 0, c.r[a0].w[0], c.r[v1].w[0]);
    c.r[v1].d[0] = c.lo.d[0];
    g.cycles(6);
    co_await g.invoke(fn::set_short_at_604_to_6000_00140900, 0x00395E08u, c.r[v0].w[0] + c.r[v1].w[0]);
    const std::uint32_t frame = c.r[sp].w[0];
    c.r[a2].d[0] = g.read16(self + escena_fundido_voz_camara::indice_ventana_activa) ^ 1u;
    li(c, a0, g.read32(self + escena_fundido_voz_camara::ventanas_dialogo));
    li(c, a3, 848u);
    li(c, a1, frame + 32u);
    li(c, v1, 0x4B7FFFEFu);
    li(c, v0, f32(1.0f));
    mmi::mult(c, 0, c.r[a2].w[0], c.r[a3].w[0]);
    c.r[a2].d[0] = c.lo.d[0];
    li(c, a0, c.r[a0].w[0] + c.r[a2].w[0]);
    c.f[0] = fp::ee::add(c.fcr31, 0x43D80000u, g.read32(c.r[a0].w[0] + 52u));
    g.write32(frame + 40u, 0x4B7FFFEFu);
    g.write32(frame + 44u, f32(1.0f));
    g.write32(frame + 32u, 0u);
    g.write32(frame + 36u, c.f[0]);
    c.r[v1].d[0] = g.read16(self + escena_fundido_voz_camara::indice_ventana_activa);
    li(c, v0, g.read32(self + escena_fundido_voz_camara::ventanas_dialogo));
    mmi::mult(c, 1, c.r[v1].w[0], c.r[a3].w[0]);
    c.r[v1].d[0] = c.lo.d[1];
    li(c, v0, c.r[v0].w[0] + c.r[v1].w[0]);
    g.cycles(24);
    co_await g.invoke(fn::sprite_set_position_0014C5C0, 0x00395E68u, c.r[v0].w[0] + 16u);
    c.r[a0].d[0] = g.read16(self + escena_fundido_voz_camara::indice_ventana_activa);
    li(c, v1, 848u);
    li(c, v0, g.read32(self + escena_fundido_voz_camara::ventanas_dialogo));
    mmi::mult(c, 0, c.r[a0].w[0], c.r[v1].w[0]);
    c.r[v1].d[0] = c.lo.d[0];
    li(c, v0, c.r[v0].w[0] + c.r[v1].w[0]);
    g.cycles(7);
    co_await g.invoke(fn::sprite_update_alpha_rect_and_color_0014BBD0, 0x00395E84u, c.r[v0].w[0] + 16u);
    li(c, v1, g.read16(self + escena_fundido_voz_camara::indice_ventana_activa) + 1u);
    c.r[v1].d[0] &= 1ull;
    g.write16(self + escena_fundido_voz_camara::indice_ventana_activa, c.r[v1].w[0]);
    g.cycles(8);
    co_return c.r[v0].d[0];
}

// FUN_0034E280: pantalla de resultado del modo historia. Paso 0: si la tabla 0x00479FF4 (16 bytes por capitulo)
// tiene entrada, o save_data_check_any_unlock_pending_00394C00 la pide, o hay carrera, crea el resultado (operator_new_00100590 de 156 bytes y
// construct_00367940) y le copia los datos de +14592..+14630; luego, si hay resultado, task_add_child_00137320 y avanza el paso,
// si no pasa al estado 10. Paso 1: espera que el resultado llegue a 4, lo cierra (metodo +44) y pasa al estado
// 11 si el modo termino o al 10 si no.
// MOD-HOOK: si tras un capitulo sale la pantalla de resultado: fila 0x479FF0+cap*16 con combate, desbloqueo pendiente o carrera.
// MOD-HOOK: salvo en el capitulo 1, el byte +60 del resultado pasa a con_carrera (si se juega la proxima carrera entre casas).
Task story_battle_result_0034E280(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = c.r[a0].w[0];
    const std::uint64_t self64 = c.r[a0].d[0];
    // copia los datos de la pelea al resultado (dst = registro con el resultado, tmp = registro de paso)
    auto copiar = [&](Reg dst, Reg tmp) {
        const std::uint32_t r = c.r[dst].w[0];
        for (std::uint32_t k = 0; k < 8u; ++k) {
            c.r[tmp].d[0] = g.read16(self + 14592u + 2u * k);
            g.write16(r + 112u + 2u * k, c.r[tmp].w[0]);
        }
        c.r[tmp].sd[0] = i16(g.read16(self + 14608u));
        g.write16(r + 128u, c.r[tmp].w[0]);
        li(c, tmp, g.read32(self + 14612u));
        g.write32(r + 132u, c.r[tmp].w[0]);
        li(c, tmp, g.read32(self + 14616u));
        g.write32(r + 136u, c.r[tmp].w[0]);
        c.f[0] = g.read32(self + 14620u);
        g.write32(r + 140u, c.f[0]);
        c.f[0] = g.read32(self + 14624u);
        g.write32(r + 144u, c.f[0]);
        for (std::uint32_t k = 0; k < 3u; ++k) {
            c.r[tmp].d[0] = g.read8(self + 14628u + k);
            g.write8(r + 148u + k, c.r[tmp].w[0]);
        }
    };
    li(c, a2, capitulo_historia::capitulo_tutorial);
    c.r[v1].d[0] = g.read16(self + modo_historia::paso);
    g.cycles(8);
    if (c.r[v1].d[0] == 1ull) {
        li(c, a1, g.read32(self + modo_historia::resultado));
        li(c, v1, 4u);
        li(c, a0, g.read32(c.r[a1].w[0] + 48u));
        g.cycles(5);
        if (c.r[a0].d[0] != c.r[v1].d[0]) {
            g.cycles(5);
            co_return c.r[v0].d[0];
        }
        li(c, v1, g.read32(self + modo_historia::capitulo));
        g.cycles(3);
        if (c.r[v1].d[0] != c.r[a2].d[0]) {
            c.r[v1].d[0] = g.read8(c.r[a1].w[0] + 60u);
            g.cycles(3);
            g.write8(self + modo_historia::con_carrera, c.r[v1].w[0]);
            co_await g.loop(0x0034E348u);
        }
        li(c, a0, g.read32(self + modo_historia::resultado));
        g.cycles(3);
        if (c.r[a0].d[0] == 0ull) {
            g.write32(self + modo_historia::resultado, 0u);
            g.cycles(1);
        } else {
            g.cycles(4);
            const std::uint32_t metodo = g.read32(g.read32(c.r[a0].w[0] + 56u) + 44u);
            co_await g.invoke(metodo, 0x0034E364u, c.r[a0].w[0], 1u);
            g.cycles(2);
            g.write32(self + modo_historia::resultado, 0u);
        }
        c.r[v1].d[0] = g.read8(self + modo_historia::termino);
        g.cycles(3);
        if (c.r[v1].d[0] == 0ull) {
            co_await g.loop(0x0034E37Cu);
            li(c, v1, 10u);
            g.write16(self, c.r[v1].w[0]);
            g.write16(self + modo_historia::paso, paso_historia::paso_inicial);
            g.cycles(9);
            co_return c.r[v0].d[0];
        }
        g.cycles(2);
        li(c, v1, 11u);
        co_await g.loop(0x0034E370u);
        g.write16(self, c.r[v1].w[0]);
        g.cycles(3);
        g.write16(self + modo_historia::paso, paso_historia::paso_inicial);
        g.cycles(6);
        co_return c.r[v0].d[0];
    }
    g.cycles(2);
    if (c.r[v1].d[0] != 0ull) {
        g.cycles(8);
        co_return c.r[v0].d[0];
    }
    c.r[a0].d[0] = g.read16(self + 14638u);
    li(c, v1, 0x00480000u - 24588u);
    g.write16(self + 14594u, c.r[a0].w[0]);
    g.write16(self + 14596u, 0u);
    li(c, a1, g.read32(self + modo_historia::capitulo));
    li(c, a0, c.r[a1].w[0] << 4);
    li(c, v1, c.r[v1].w[0] + c.r[a0].w[0]);
    li(c, v1, g.read32(c.r[v1].w[0]));
    g.cycles(11);
    // 0 = ir directo al cierre, 1 = resultado por tabla, 2 = resultado reiniciado
    int via = 0;
    if (c.r[v1].d[0] != 0ull) {
        via = 1;
    } else {
        g.cycles(2);
        if (c.r[a1].d[0] != capitulo_historia::capitulo_inicial) {
            g.cycles(3);
            co_await g.invoke(fn::save_data_check_any_unlock_pending_00394C00, 0x0034E2F0u, 0x00520000u + 31632u);
            g.cycles(2);
            if (c.r[v0].d[0] != 0ull) {
                via = 2;
            } else {
                c.r[v1].d[0] = g.read8(self + modo_historia::con_carrera);
                g.cycles(3);
                if (c.r[v1].d[0] != 0ull) {
                    via = 2;
                }
            }
        }
    }
    if (via == 1) {
        g.cycles(2);
        co_await g.invoke(fn::operator_new_00100590, 0x0034E398u, 156u);
        g.cycles(2);
        const std::uint64_t nuevo = c.r[v0].d[0];
        if (nuevo != 0ull) {
            g.cycles(2);
            c.r[a0].d[0] = nuevo;
            co_await g.invoke(fn::construct_00367940, 0x0034E46Cu);
            g.cycles(2);
            g.write32(self + modo_historia::resultado, u32(nuevo));
            co_await g.loop(0x0034E3A4u);
        } else {
            g.write32(self + modo_historia::resultado, u32(nuevo));
            g.cycles(1);
        }
        li(c, a1, g.read32(self + modo_historia::resultado));
        li(c, v1, 0x00480000u - 24579u);
        copiar(a1, a0);
        li(c, a0, g.read32(self + modo_historia::capitulo) << 4);
        li(c, v1, c.r[v1].w[0] + c.r[a0].w[0]);
        c.r[v1].d[0] = g.read8(c.r[v1].w[0]);
        g.cycles(41);
        if (c.r[v1].d[0] != 0ull) {
            li(c, v1, g.read32(self + modo_historia::resultado));
            g.cycles(3);
            g.write8(c.r[v1].w[0] + 62u, 0u);
        } else {
            li(c, v1, g.read32(self + modo_historia::resultado));
            li(c, a0, 1u);
            g.cycles(4);
            g.write8(c.r[v1].w[0] + 62u, c.r[a0].w[0]);
        }
        co_await g.loop(0x0034E304u);
    } else if (via == 2) {
        g.write32(self + 14616u, 0u);
        li(c, v1, 0u - 1u);
        g.write32(self + 14612u, 0u);
        li(c, v0, 3u);
        for (std::uint32_t k = 8; k-- > 0;) {
            g.write16(self + 14592u + 2u * k, 0u);
        }
        li(c, a0, 156u);
        g.write16(self + 14608u, c.r[v1].w[0]);
        g.write32(self + 14624u, 0u);
        g.write32(self + 14620u, 0u);
        g.write8(self + 14628u, 0u);
        g.write8(self + 14629u, 0u);
        g.write8(self + 14630u, 0u);
        g.cycles(21);
        g.write16(self + 14596u, c.r[v0].w[0]);
        co_await g.invoke(fn::operator_new_00100590, 0x0034E4C8u);
        g.cycles(2);
        const std::uint64_t nuevo = c.r[v0].d[0];
        if (nuevo != 0ull) {
            g.cycles(2);
            c.r[a0].d[0] = nuevo;
            co_await g.invoke(fn::construct_00367940, 0x0034E57Cu);
            g.cycles(2);
            g.write32(self + modo_historia::resultado, u32(nuevo));
            co_await g.loop(0x0034E4D4u);
        } else {
            g.write32(self + modo_historia::resultado, u32(nuevo));
            g.cycles(1);
        }
        li(c, a0, g.read32(self + modo_historia::resultado));
        copiar(a0, v1);
        c.r[v1].d[0] = g.read8(self + modo_historia::con_carrera);
        g.cycles(36);
        if (c.r[v1].d[0] != 0ull) {
            li(c, v1, g.read32(self + modo_historia::resultado));
            li(c, a0, 1u);
            g.cycles(4);
            g.write8(c.r[v1].w[0] + 60u, c.r[a0].w[0]);
        }
        co_await g.loop(0x0034E304u);
    }
    li(c, a1, g.read32(self + modo_historia::resultado));
    g.cycles(3);
    if (c.r[a1].d[0] == 0ull) {
        li(c, v1, 10u);
        g.write16(self, c.r[v1].w[0]);
        g.cycles(4);
        g.write16(self + modo_historia::paso, paso_historia::paso_inicial);
        co_await g.loop(0x0034E388u);
        g.cycles(6);
        co_return c.r[v0].d[0];
    }
    g.cycles(2);
    c.r[a0].d[0] = self64;
    co_await g.invoke(fn::task_add_child_00137320, 0x0034E318u);
    li(c, v1, g.read16(self + modo_historia::paso) + 1u);
    g.cycles(4);
    g.write16(self + modo_historia::paso, c.r[v1].w[0]);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_0034E7C0: pelea del modo historia segun el paso (+60). Paso 0: arma los participantes del capitulo con la
// tabla 0x00479FF4 (o crea el tutorial en el capitulo 1) y crea la pelea (operator_new_00100590 de 14832 bytes y
// match_construct_0027B330); paso 1: espera el fin de la pelea; paso 10: copia el resultado de la pelea a +14592..+14630 y la
// cierra; paso 11: menu tras la pelea (objeto +132); pasos 12, 20, 21: esperas de la pelea +14576; paso 30: espera
// el tutorial.
// MOD-HOOK: pelea de cada capitulo: datos = *(0x479FF4+cap*16): u16 +0 escenario, +2 luchador del jugador, +4 rival; u8 +6, +7 y
// MOD-HOOK: u16 +8 van a campos +400/+402/+404 del rival. Tiempo = 0. Capitulo 1 = tutorial; capitulo 20: 200.0 de cosmo a los dos.
Task story_battle_run_0034E7C0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self64 = c.r[a0].d[0];
    const std::uint32_t self = c.r[a0].w[0];
    const std::uint32_t pelea = self + 14576u;  // puntero a la pelea
    std::uint64_t saved1 = c.r[s1].d[0];
    std::uint64_t saved2 = c.r[s2].d[0];
    std::uint64_t saved3 = c.r[s3].d[0];
    std::uint64_t saved4 = c.r[s4].d[0];
    li(c, v1, 30u);
    c.r[a0].d[0] = g.read16(self + modo_historia::paso);
    g.cycles(12);
    if (c.r[a0].d[0] == c.r[v1].d[0]) {
        // paso 30: espera que el tutorial llegue a 4 y lo cierra
        li(c, a0, g.read32(self + modo_historia::tutorial));
        li(c, v1, 4u);
        li(c, a1, g.read32(c.r[a0].w[0] + 48u));
        g.cycles(5);
        if (c.r[a1].d[0] != c.r[v1].d[0]) {
            g.cycles(8);
            co_return c.r[v0].d[0];
        }
        c.r[a1].d[0] = g.read8(c.r[a0].w[0] + 121u);
        c.r[v1].d[0] = g.read8(c.r[a0].w[0] + 122u);
        g.write8(c.r[sp].w[0] + 172u, c.r[a1].w[0]);
        g.cycles(5);
        g.write8(c.r[sp].w[0] + 173u, c.r[v1].w[0]);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t metodo = g.read32(g.read32(c.r[a0].w[0] + 56u) + 44u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(metodo, 0x0034EDFCu);
        }
        c.r[v1].d[0] = g.read8(c.r[sp].w[0] + 172u);
        g.cycles(3);
        g.write32(self + modo_historia::tutorial, 0u);
        if (c.r[v1].d[0] != 0ull) {
            g.cycles(2);
            c.r[a0].d[0] = self64;
            co_await g.invoke(fn::story_map_free_003514A0, 0x0034EF34u);
            g.cycles(2);
            c.r[a0].d[0] = self64;
            co_await g.invoke(fn::call_136980_if_set_then_136cf0_00136940, 0x0034EF3Cu);
            g.cycles(2);
            co_await g.loop(0x0034EE20u);
        } else {
            c.r[v1].d[0] = g.read8(c.r[sp].w[0] + 173u);
            g.cycles(3);
            if (c.r[v1].d[0] != 0ull) {
                li(c, a1, c.r[gp].w[0] - 29836u);
                g.cycles(5);
                co_await g.invoke(fn::save_data_unlock_by_event_00393AB0, 0x0034EF58u, 0x00520000u + 31632u, c.r[a1].w[0], 1u);
                li(c, v1, 1u);
                g.cycles(3);
                g.write8(self + modo_historia::con_carrera, c.r[v1].w[0]);
                co_await g.loop(0x0034EE14u);
            }
            li(c, v1, 8u);
            g.write16(self, c.r[v1].w[0]);
            g.write16(self + modo_historia::paso, paso_historia::paso_inicial);
            g.cycles(3);
        }
        g.cycles(9);
        co_return c.r[v0].d[0];
    }
    li(c, v1, 21u);
    g.cycles(3);
    if (c.r[a0].d[0] == c.r[v1].d[0]) {
        g.cycles(2);
        co_await g.invoke(fn::match_close_technique_list_0027A640, 0x0034EDB0u, g.read32(pelea));
        g.cycles(2);
        if (c.r[v0].d[0] == 0ull) {
            g.cycles(8);
            co_return c.r[v0].d[0];
        }
        li(c, v1, 10u);
        g.cycles(3);
        g.write16(self + modo_historia::paso, c.r[v1].w[0]);
        g.cycles(9);
        co_return c.r[v0].d[0];
    }
    li(c, v1, 20u);
    g.cycles(3);
    if (c.r[a0].d[0] == c.r[v1].d[0]) {
        g.cycles(3);
        co_await g.invoke(fn::match_open_technique_list_0027A770, 0x0034ED98u, g.read32(pelea), 0ull);
        li(c, v1, g.read16(self + modo_historia::paso) + 1u);
        g.cycles(4);
        g.write16(self + modo_historia::paso, c.r[v1].w[0]);
        g.cycles(9);
        co_return c.r[v0].d[0];
    }
    li(c, v1, 12u);
    g.cycles(3);
    if (c.r[a0].d[0] == c.r[v1].d[0]) {
        g.cycles(2);
        co_await g.invoke(fn::match_is_paused_00277CB0, 0x0034ED78u, g.read32(pelea));
        g.cycles(2);
        if (c.r[v0].d[0] != 0ull) {
            g.cycles(2);
            co_await g.invoke(fn::match_leave_pause_00277CC0, 0x0034EF24u, g.read32(pelea));
            g.cycles(2);
            co_await g.loop(0x0034EE20u);
            g.cycles(9);
            co_return c.r[v0].d[0];
        }
        li(c, v1, 10u);
        g.cycles(3);
        g.write16(self + modo_historia::paso, c.r[v1].w[0]);
        g.cycles(9);
        co_return c.r[v0].d[0];
    }
    li(c, v1, 11u);
    g.cycles(3);
    if (c.r[a0].d[0] == c.r[v1].d[0]) {
        // paso 11: menu tras la pelea (objeto +132)
        g.cycles(2);
        co_await g.invoke(fn::get_pads_00135C90, 0x0034ECB8u);
        li(c, v1, g.read32(pelea));
        c.r[a1].sd[0] = i16(g.read16(c.r[v1].w[0] + 426u));
        g.cycles(4);
        c.r[a0].d[0] = c.r[v0].d[0];
        co_await g.invoke(fn::pad_get_pressed_0013B180, 0x0034ECC8u);
        c.r[v0].d[0] = c.r[v0].d[0] & 65535ull;
        c.r[v0].d[0] = c.r[v0].d[0] & 8ull;
        g.cycles(4);
        if (c.r[v0].d[0] != 0ull) {
            li(c, a0, g.read32(self + modo_historia::menu_pausa));
            const std::uint32_t metodo = g.read32(g.read32(c.r[a0].w[0] + tarea_con_miembro_estado::tabla_virtual_unidad) + 160u);
            g.cycles(5);
            co_await g.invoke(metodo, 0x0034ECECu);
        }
        li(c, a0, g.read32(self + modo_historia::menu_pausa));
        const std::uint32_t metodo = g.read32(g.read32(c.r[a0].w[0] + tarea_con_miembro_estado::tabla_virtual_unidad) + 120u);
        g.cycles(5);
        co_await g.invoke(metodo, 0x0034ED00u);
        g.cycles(2);
        if (c.r[v0].d[0] == 0ull) {
            g.cycles(8);
            co_return c.r[v0].d[0];
        }
        li(c, a0, g.read32(self + modo_historia::menu_pausa));
        g.cycles(3);
        // opcion elegida (se lee antes de saber si el objeto existe, como el original)
        saved1 = u64(i16(g.read16(c.r[a0].w[0] + tarea_con_miembro_estado::opcion_elegida)));
        if (c.r[a0].d[0] == 0ull) {
            g.write32(self + modo_historia::menu_pausa, 0u);
            g.cycles(1);
        } else {
            const std::uint32_t cierre = g.read32(g.read32(c.r[a0].w[0] + 56u) + 44u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(cierre, 0x0034ED24u);
            g.cycles(2);
            g.write32(self + modo_historia::menu_pausa, 0u);
        }
        g.cycles(2);
        co_await g.invoke(fn::operator_delete_00100400, 0x0034EEE0u, g.read32(self + 128u));
        c.r[a0].d[0] = saved1;
        li(c, v1, 2u);
        g.cycles(5);
        g.write32(self + 128u, 0u);
        if (c.r[a0].d[0] == c.r[v1].d[0]) {
            co_await g.loop(0x0034ED54u);
            li(c, a1, 1u);
            g.write8(self + 75u, c.r[a1].w[0]);
            g.cycles(4);
            co_await g.invoke(fn::match_set_flag_and_byte_422_423_0027A850, 0x0034ED64u, g.read32(pelea));
            li(c, v1, 10u);
            g.cycles(3);
            g.write16(self + modo_historia::paso, c.r[v1].w[0]);
            g.cycles(9);
            co_return c.r[v0].d[0];
        }
        li(c, v1, 1u);
        g.cycles(3);
        if (c.r[a0].d[0] == c.r[v1].d[0]) {
            co_await g.loop(0x0034ED40u);
            li(c, a0, 1u);
            li(c, v1, 20u);
            g.write16(self + 136u, c.r[a0].w[0]);
            g.cycles(5);
            g.write16(self + modo_historia::paso, c.r[v1].w[0]);
            g.cycles(9);
            co_return c.r[v0].d[0];
        }
        g.cycles(2);
        bool cero = c.r[a0].d[0] == 0ull;
        if (!cero) {
            li(c, v1, 0u - 1u);
            g.cycles(3);
            cero = c.r[a0].d[0] == c.r[v1].d[0];
        }
        if (cero) {
            co_await g.loop(0x0034ED2Cu);
            g.write16(self + 136u, 0u);
            g.cycles(1);
        } else {
            g.cycles(2);
            g.write16(self + 136u, 0u);
            co_await g.loop(0x0034ED30u);
        }
        li(c, v1, g.read16(self + modo_historia::paso) + 1u);
        g.cycles(4);
        g.write16(self + modo_historia::paso, c.r[v1].w[0]);
        g.cycles(9);
        co_return c.r[v0].d[0];
    }
    li(c, v1, 10u);
    g.cycles(3);
    if (c.r[a0].d[0] == c.r[v1].d[0]) {
        // paso 10: copia el resultado de la pelea y la cierra
        g.cycles(2);
        co_await g.invoke(fn::match_is_paused_00277CB0, 0x0034EAE8u, g.read32(pelea));
        g.cycles(2);
        if (c.r[v0].d[0] != 0ull) {
            g.cycles(2);
            c.r[a0].d[0] = self64;
            co_await g.invoke(fn::build_objects_0034F040, 0x0034EE90u);
            li(c, v1, g.read16(self + modo_historia::paso) + 1u);
            g.cycles(4);
            g.write16(self + modo_historia::paso, c.r[v1].w[0]);
            co_await g.loop(0x0034EE20u);
            g.cycles(9);
            co_return c.r[v0].d[0];
        }
        li(c, a0, g.read32(pelea));
        li(c, v1, 4u);
        li(c, a1, g.read32(c.r[a0].w[0] + 48u));
        g.cycles(5);
        if (c.r[a1].d[0] != c.r[v1].d[0]) {
            g.cycles(8);
            co_return c.r[v0].d[0];
        }
        const std::uint32_t p = c.r[a0].w[0];
        const std::uint32_t sp0 = c.r[sp].w[0];
        std::uint32_t fp1, fp2, fp3, fp4, fp5;
        c.r[t1].d[0] = g.read8(p + 64u);
        fp5 = g.read32(p + 100u);
        c.r[t0].d[0] = g.read8(p + 65u);
        fp4 = g.read32(p + 104u);
        li(c, a2, g.read32(p + 68u));
        fp3 = g.read32(p + 112u);
        c.r[v1].d[0] = g.read16(p + 74u);
        fp2 = g.read32(p + 116u);
        c.r[a3].d[0] = g.read8(p + 66u);
        saved3 = word(sp0 + 98u);
        c.r[a1].d[0] = g.read16(p + 72u);
        saved2 = word(sp0 + 104u);
        g.write8(sp0 + 96u, c.r[t1].w[0]);
        fp1 = g.read32(p + 120u);
        g.write8(sp0 + 97u, c.r[t0].w[0]);
        c.f[0] = g.read32(p + 124u);
        g.write32(sp0 + 100u, c.r[a2].w[0]);
        saved1 = word(sp0 + 140u);
        g.write16(sp0 + 106u, c.r[v1].w[0]);
        g.write32(sp0 + 132u, fp5);
        g.write8(u32(saved3), c.r[a3].w[0]);
        g.write32(sp0 + 136u, fp4);
        g.write16(u32(saved2), c.r[a1].w[0]);
        g.write32(sp0 + 144u, fp3);
        c.r[t1].d[0] = g.read16(p + 76u);
        g.write32(sp0 + 148u, fp2);
        c.r[t0].d[0] = g.read16(p + 78u);
        g.write32(sp0 + 152u, fp1);
        c.r[a3].d[0] = g.read16(p + 80u);
        g.write32(sp0 + 156u, c.f[0]);
        c.r[a2].d[0] = g.read16(p + 82u);
        c.r[a1].d[0] = g.read16(p + 84u);
        c.r[v1].d[0] = g.read16(p + 86u);
        g.write16(sp0 + 108u, c.r[t1].w[0]);
        g.write16(sp0 + 110u, c.r[t0].w[0]);
        g.write16(sp0 + 112u, c.r[a3].w[0]);
        g.write16(sp0 + 114u, c.r[a2].w[0]);
        g.write16(sp0 + 116u, c.r[a1].w[0]);
        g.write16(sp0 + 118u, c.r[v1].w[0]);
        c.r[t1].sd[0] = i16(g.read16(p + 88u));
        li(c, t0, g.read32(p + 92u));
        li(c, a3, g.read32(p + 96u));
        c.r[a2].d[0] = g.read8(p + 108u);
        c.r[a1].d[0] = g.read8(p + 109u);
        c.r[v1].d[0] = g.read8(p + 110u);
        g.write16(sp0 + 120u, c.r[t1].w[0]);
        g.write32(sp0 + 124u, c.r[t0].w[0]);
        g.write32(sp0 + 128u, c.r[a3].w[0]);
        g.write8(u32(saved1), c.r[a2].w[0]);
        g.write8(u32(saved1) + 1u, c.r[a1].w[0]);
        g.cycles(52);
        g.write8(u32(saved1) + 2u, c.r[v1].w[0]);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t cierre = g.read32(g.read32(c.r[a0].w[0] + 56u) + 44u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(cierre, 0x0034EBE4u);
        }
        c.r[v1].d[0] = g.read16(u32(saved2));
        fp1 = g.read32(sp0 + 132u);
        g.write32(pelea, 0u);
        c.f[0] = g.read32(sp0 + 136u);
        c.r[a3].d[0] = g.read16(sp0 + 106u);
        c.r[a2].d[0] = g.read16(sp0 + 108u);
        c.r[a1].d[0] = g.read16(sp0 + 110u);
        c.r[a0].d[0] = g.read16(sp0 + 112u);
        g.write16(self + 14592u, c.r[v1].w[0]);
        c.r[v1].d[0] = g.read16(sp0 + 114u);
        g.write16(self + 14594u, c.r[a3].w[0]);
        g.write16(self + 14596u, c.r[a2].w[0]);
        c.r[a3].d[0] = g.read16(sp0 + 116u);
        g.write16(self + 14598u, c.r[a1].w[0]);
        g.write16(self + 14600u, c.r[a0].w[0]);
        g.write16(self + 14602u, c.r[v1].w[0]);
        c.r[a2].d[0] = g.read16(sp0 + 118u);
        c.r[a1].sd[0] = i16(g.read16(sp0 + 120u));
        g.write16(self + 14604u, c.r[a3].w[0]);
        li(c, a0, g.read32(sp0 + 124u));
        li(c, v1, g.read32(sp0 + 128u));
        g.write16(self + 14606u, c.r[a2].w[0]);
        g.write16(self + 14608u, c.r[a1].w[0]);
        c.r[a2].d[0] = g.read8(u32(saved1));
        g.write32(self + 14612u, c.r[a0].w[0]);
        g.write32(self + 14616u, c.r[v1].w[0]);
        g.write32(self + 14620u, fp1);
        c.r[a1].d[0] = g.read8(u32(saved1) + 1u);
        g.write32(self + 14624u, c.f[0]);
        c.r[a0].d[0] = g.read8(u32(saved1) + 2u);
        c.r[v1].d[0] = g.read8(sp0 + 96u);
        g.write8(self + 14628u, c.r[a2].w[0]);
        g.write8(self + 14629u, c.r[a1].w[0]);
        g.cycles(35);
        g.write8(self + 14630u, c.r[a0].w[0]);
        bool fin = c.r[v1].d[0] != 0ull;
        if (!fin) {
            c.r[v1].d[0] = g.read8(self + 75u);
            g.cycles(3);
            fin = c.r[v1].d[0] != 0ull;
        }
        if (fin) {
            // fin del modo: estado 11
            li(c, a0, 1u);
            li(c, v1, 11u);
            g.write8(self + modo_historia::termino, c.r[a0].w[0]);
            g.write16(self, c.r[v1].w[0]);
            g.cycles(6);
            g.write16(self + modo_historia::paso, paso_historia::paso_inicial);
            co_await g.loop(0x0034EE20u);
            g.cycles(9);
            co_return c.r[v0].d[0];
        }
        c.r[v1].d[0] = g.read16(sp0 + 148u);
        const std::uint64_t menor = c.r[v1].sd[0] < 3ll ? 1ull : 0ull;
        g.cycles(4);
        if (menor == 0ull) {
            li(c, a1, c.r[gp].w[0] - 29840u);
            g.cycles(5);
            co_await g.invoke(fn::save_data_unlock_by_event_00393AB0, 0x0034EECCu, 0x00520000u + 31632u, c.r[a1].w[0], 1u);
            g.cycles(2);
            c.r[v1].d[0] = g.read8(u32(saved3));
            co_await g.loop(0x0034EC90u);
        } else {
            c.r[v1].d[0] = g.read8(u32(saved3));
            g.cycles(1);
        }
        g.cycles(2);
        if (c.r[v1].d[0] != 0ull) {
            li(c, v1, 1u);
            g.write8(self + modo_historia::bandera, c.r[v1].w[0]);
            g.cycles(2);
        }
        li(c, v1, 8u);
        g.write16(self, c.r[v1].w[0]);
        g.cycles(4);
        g.write16(self + modo_historia::paso, paso_historia::paso_inicial);
        g.cycles(9);
        co_return c.r[v0].d[0];
    }
    li(c, a1, 1u);
    g.cycles(3);
    if (c.r[a0].d[0] == c.r[a1].d[0]) {
        // paso 1: espera el fin de la pelea
        li(c, a0, g.read32(pelea));
        li(c, v1, 2u);
        li(c, a0, g.read32(c.r[a0].w[0] + 60u));
        g.cycles(5);
        c.r[a2].d[0] = 0ull;
        if (c.r[a0].d[0] != c.r[v1].d[0]) {
            c.r[a2].d[0] = c.r[a1].d[0] & 65535ull;
            g.cycles(1);
        }
        c.r[v1].d[0] = c.r[a2].d[0] & 65535ull;
        g.cycles(3);
        if (c.r[v1].d[0] != 0ull) {
            g.cycles(8);
            co_return c.r[v0].d[0];
        }
        li(c, v1, 10u);
        g.cycles(3);
        g.write16(self + modo_historia::paso, c.r[v1].w[0]);
        g.cycles(9);
        co_return c.r[v0].d[0];
    }
    g.cycles(2);
    if (c.r[a0].d[0] != 0ull) {
        g.cycles(11);
        co_return c.r[v0].d[0];
    }
    // paso 0: arma la pelea del capitulo
    li(c, v1, g.read32(self + modo_historia::capitulo));
    g.cycles(3);
    if (c.r[v1].d[0] == c.r[a1].d[0]) {
        // capitulo 1: crea el tutorial (operator_new_00100590 de 164 bytes y tutorial_construct_00376CE0)
        g.cycles(2);
        co_await g.invoke(fn::operator_new_00100590, 0x0034EE30u, 164u);
        g.cycles(2);
        saved1 = c.r[v0].d[0];
        if (saved1 != 0ull) {
            g.cycles(2);
            c.r[a0].d[0] = saved1;
            co_await g.invoke(fn::tutorial_construct_00376CE0, 0x0034EE40u);
        }
        g.write32(self + modo_historia::tutorial, u32(saved1));
        li(c, a1, g.read32(self + modo_historia::tutorial));
        g.cycles(4);
        c.r[a0].d[0] = self64;
        co_await g.invoke(fn::task_add_child_00137320, 0x0034EE50u);
        li(c, v1, 30u);
        g.cycles(3);
        g.write16(self + modo_historia::paso, c.r[v1].w[0]);
        co_await g.loop(0x0034EE20u);
        g.cycles(9);
        co_return c.r[v0].d[0];
    }
    li(c, a0, c.r[v1].w[0] << 4);
    li(c, v1, 0x00480000u - 24588u + c.r[a0].w[0]);
    saved3 = word(g.read32(c.r[v1].w[0]));
    g.cycles(7);
    if (saved3 == 0ull) {
        li(c, v1, 8u);
        g.write16(self, c.r[v1].w[0]);
        g.cycles(4);
        g.write16(self + modo_historia::paso, paso_historia::paso_inicial);
        co_await g.loop(0x0034EE20u);
        g.cycles(9);
        co_return c.r[v0].d[0];
    }
    const std::uint32_t datos = u32(saved3);
    saved1 = g.read16(datos + 4u);
    saved2 = 0ull;
    c.r[v0].d[0] = g.read16(datos + 2u);
    g.write16(self + 14638u, c.r[v0].w[0]);
    g.cycles(4);
    // limpia los 32 participantes (448 bytes cada uno)
    bool again;
    do {
        c.r[a1].d[0] = saved2 & 65535ull;
        li(c, a0, 255u);
        li(c, v0, c.r[a1].w[0] << 3);
        li(c, v1, f32(100.0f));
        li(c, a1, c.r[v0].w[0] - c.r[a1].w[0]);
        li(c, a1, c.r[a1].w[0] << 6);
        li(c, v0, f32(1.0f));
        li(c, a1, c.r[a1].w[0] + self);
        const std::uint32_t q = c.r[a1].w[0];
        g.write16(q + 224u, c.r[a0].w[0]);
        g.write16(q + 226u, 0u);
        li(c, a0, q + 224u);
        g.write32(q + 228u, 0u);
        li(c, a0, c.r[a0].w[0] + 16u);
        g.write16(q + 232u, 0u);
        g.write16(q + 234u, 0u);
        g.write16(q + 624u, 0u);
        g.write16(q + 626u, 0u);
        g.write16(q + 628u, 0u);
        g.write32(q + 636u, c.r[v1].w[0]);
        c.f[0] = g.read32(q + 636u);
        g.write32(q + 632u, c.f[0]);
        g.write32(q + 640u, 0u);
        g.write32(q + 644u, c.r[v0].w[0]);
        g.write32(q + 648u, c.r[v0].w[0]);
        for (std::uint32_t k = 0; k < 5u; ++k) {
            g.write8(q + 652u + k, 0u);
        }
        g.cycles(31);
        g.write8(q + 657u, 0u);
        co_await g.invoke(fn::fighter_status_initialize_gauges_002B49A0, 0x0034E8FCu);
        li(c, v0, u32(saved2) + 1u);
        saved2 = c.r[v0].d[0] & 65535ull;
        c.r[v0].d[0] = i64(saved2) < 32ll ? 1ull : 0ull;
        g.cycles(5);
        again = c.r[v0].d[0] != 0ull;
        if (again) {
            co_await g.loop(0x0034E880u);
        }
    } while (again);
    c.r[v0].d[0] = 65535ull;
    saved2 = saved1 & 65535ull;
    const std::uint32_t partida = self + modo_historia::participantes;
    g.write16(partida + configuracion_partida::escenario, c.r[v0].w[0]);
    saved4 = 0ull;
    g.write16(partida + configuracion_partida::tiempo, 0u);
    g.cycles(5);
    // participantes 0 y 1
    do {
        li(c, v1, g.read32(self + modo_historia::capitulo));
        c.r[a1].d[0] = saved4 & 65535ull;
        li(c, a0, c.r[a1].w[0] << 3);
        li(c, v0, capitulo_historia::capitulo_final);
        li(c, a0, c.r[a0].w[0] - c.r[a1].w[0]);
        li(c, a0, c.r[a0].w[0] << 6);
        li(c, a0, self + c.r[a0].w[0]);
        g.cycles(9);
        saved1 = word(c.r[a0].w[0] + 224u);
        const std::uint32_t q = u32(saved1);
        if (c.r[v1].d[0] == c.r[v0].d[0]) {
            li(c, v0, f32(200.0f));
            c.f[12] = c.r[v0].w[0];
            g.cycles(4);
            co_await g.invoke(fn::fighter_update_cosmo_002B43A0, 0x0034EE6Cu, q + 16u);
            g.cycles(2);
            co_await g.loop(0x0034E948u);
        }
        g.cycles(2);
        if (saved4 != 0ull) {
            g.write16(q, u32(saved2));
            li(c, a0, g.read32(self + modo_historia::capitulo));
            li(c, v1, 0x00480000u - 24592u);
            li(c, v0, 1u);
            li(c, a0, c.r[a0].w[0] << 4);
            li(c, v1, c.r[v1].w[0] + c.r[a0].w[0]);
            li(c, v1, g.read32(c.r[v1].w[0] + 4u));
            c.r[v1].d[0] = g.read8(c.r[v1].w[0] + 6u);
            g.write16(q + 400u, c.r[v1].w[0]);
            g.write16(q + 2u, c.r[v0].w[0]);
            c.r[v0].d[0] = g.read16(datos + 8u);
            g.write16(q + 404u, c.r[v0].w[0]);
            c.r[v0].d[0] = g.read8(datos + 7u);
            g.cycles(16);
            g.write16(q + 402u, c.r[v0].w[0]);
        } else {
            c.r[v0].d[0] = g.read16(self + 14638u);
            g.write16(q, c.r[v0].w[0]);
            g.write16(q + 400u, 0u);
            g.write16(q + 2u, 0u);
            g.write16(q + 10u, 0u);
            c.r[v0].d[0] = g.read8(self + 14640u);
            g.cycles(8);
            if (c.r[v0].d[0] != 0ull) {
                c.f[12] = g.read32(self + 14620u);
                g.cycles(3);
                co_await g.invoke(fn::fighter_update_cosmo_002B43A0, 0x0034E9BCu, q + 16u);
                c.f[12] = g.read32(self + 14624u);
                g.cycles(3);
                co_await g.invoke(fn::fighter_status_set_gauge_count_levels_002B40B0, 0x0034E9C8u, q + 16u);
            }
        }
        g.write16(q + 8u, u32(saved4));
        li(c, v0, u32(saved4) + 1u);
        saved4 = c.r[v0].d[0] & 65535ull;
        c.r[v0].d[0] = i64(saved4) < 2ll ? 1ull : 0ull;
        g.cycles(6);
        again = c.r[v0].d[0] != 0ull;
        if (again) {
            co_await g.loop(0x0034E924u);
        }
    } while (again);
    c.r[v0].d[0] = g.read16(datos);
    g.write16(partida + configuracion_partida::escenario, c.r[v0].w[0]);
    g.cycles(5);
    g.write16(partida + configuracion_partida::tiempo, 0u);
    co_await g.invoke(fn::operator_new_00100590, 0x0034E9F4u, 14832u);
    g.cycles(2);
    saved1 = c.r[v0].d[0];
    if (saved1 != 0ull) {
        g.cycles(2);
        c.r[a0].d[0] = saved1;
        co_await g.invoke(fn::match_construct_0027B330, 0x0034EA04u);
    }
    g.write32(pelea, u32(saved1));
    g.cycles(5);
    co_await g.invoke(fn::match_copy_settings_0027AEB0, 0x0034EA18u, g.read32(pelea), partida, 0ull);
    li(c, v0, g.read32(pelea));
    li(c, v1, 1u);
    g.write32(c.r[v0].w[0] + 128u, c.r[v1].w[0]);
    li(c, v0, g.read32(pelea));
    g.write8(c.r[v0].w[0] + 432u, c.r[v1].w[0]);
    li(c, v0, g.read32(pelea));
    g.write8(c.r[v0].w[0] + 431u, c.r[v1].w[0]);
    li(c, v0, g.read32(pelea));
    g.write8(c.r[v0].w[0] + 425u, 0u);
    li(c, v1, g.read32(self + modo_historia::capitulo));
    li(c, v0, g.read32(pelea));
    c.r[v1].d[0] = (c.r[v1].d[0] ^ 20ull) < 1ull ? 1ull : 0ull;
    g.write8(c.r[v0].w[0] + 436u, c.r[v1].w[0]);
    li(c, a1, g.read32(pelea));
    g.cycles(17);
    c.r[a0].d[0] = self64;
    co_await g.invoke(fn::task_add_child_00137320, 0x0034EA5Cu);
    g.write32(self + 14616u, 0u);
    li(c, v1, 0u - 1u);
    g.write32(self + 14612u, 0u);
    for (std::uint32_t k = 8; k-- > 0;) {
        g.write16(self + 14592u + 2u * k, 0u);
    }
    g.write16(self + 14608u, c.r[v1].w[0]);
    g.write32(self + 14624u, 0u);
    g.write32(self + 14620u, 0u);
    g.write8(self + 14628u, 0u);
    g.write8(self + 14629u, 0u);
    g.write8(self + 14630u, 0u);
    li(c, v1, g.read16(self + modo_historia::paso) + 1u);
    g.cycles(21);
    g.write16(self + modo_historia::paso, c.r[v1].w[0]);
    g.cycles(9);
    co_return c.r[v0].d[0];
}

// story_map_enter_00350030: maquina de pasos de la entrada al mapa del modo historia. Paso 0: crea el objeto de
// 20 bytes (file_request_construct_00154D40) en +120, lo abre y carga su archivo en +124. Paso 1: espera que termine; si el byte
// +14641 esta puesto pasa al estado 3, si no y el capitulo de 0x00527BFA es 0 pasa al estado 5, si no crea la
// textura (16 bytes, construct_0014D940) en textura_mapa. Paso 2: crea los archivos del mapa (36 bytes) segun la tabla
// 0x0047A180 y pasa al paso 10. Paso 10: espera los archivos y llama a story_map_create_text_window_00350890, story_map_create_menu_00350B50 y build_tile_decor_00351090.
// Paso 11: map_exit_step_00350750. Paso 12: story_map_fade_out_00350530, libera todo lo del mapa y elige el estado siguiente segun el
// resultado del menu.
Task story_map_enter_00350030(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = c.r[a0].w[0];
    const std::uint64_t self64 = c.r[a0].d[0];
    std::uint64_t saved1 = c.r[s1].d[0];
    std::uint64_t saved2 = c.r[s2].d[0];
    // lee el metodo de la tabla virtual: [[obj+tabla]+slot]
    auto metodo = [&](std::uint32_t obj, std::uint32_t tabla, std::uint32_t slot) {
        return g.read32(g.read32(obj + tabla) + slot);
    };
    li(c, v1, 12u);
    c.r[a1].d[0] = g.read16(self + modo_historia::paso);
    g.cycles(9);
    if (c.r[a1].d[0] == 12ull) {
        g.cycles(2);
        co_await g.invoke(fn::story_map_fade_out_00350530, 0x0035029Cu);
        g.cycles(2);
        if (c.r[v0].d[0] == 0ull) {
            g.cycles(6);
            co_return c.r[v0].d[0];
        }
        li(c, v0, g.read32(self + modo_historia::menu_mapa));
        li(c, a0, g.read32(self + modo_historia::archivos_mapa));
        g.cycles(4);
        saved2 = u64(i16(g.read16(c.r[v0].w[0] + lista_menu::resultado)));
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t t = metodo(c.r[a0].w[0], 16u, 8u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(t, 0x003502C4u);
        }
        g.write32(self + modo_historia::archivos_mapa, 0u);
        g.cycles(3);
        co_await g.invoke(fn::operator_delete_array_00100380, 0x003502D0u, g.read32(self + modo_historia::datos_mapa_comprimidos));
        g.write32(self + modo_historia::datos_mapa_comprimidos, 0u);
        g.cycles(3);
        co_await g.invoke(fn::operator_delete_array_00100380, 0x003502DCu, g.read32(self + modo_historia::datos_mapa_descomprimidos));
        g.write32(self + modo_historia::datos_mapa_descomprimidos, 0u);
        li(c, a0, g.read32(self + modo_historia::menu_mapa));
        g.cycles(4);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t t = metodo(c.r[a0].w[0], 56u, 44u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(t, 0x003502FCu);
        }
        g.write32(self + modo_historia::menu_mapa, 0u);
        li(c, a0, g.read32(self + modo_historia::camara_mapa));
        g.cycles(4);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t t = metodo(c.r[a0].w[0], 8u, 8u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(t, 0x0035031Cu);
        }
        g.write32(self + modo_historia::camara_mapa, 0u);
        li(c, a0, g.read32(self + modo_historia::ventana_texto));
        g.cycles(4);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t t = metodo(c.r[a0].w[0], ventana_texto::tabla_virtual, 156u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(t, 0x0035033Cu);
        }
        g.write32(self + modo_historia::ventana_texto, 0u);
        g.cycles(3);
        co_await g.invoke(fn::operator_delete_00100400, 0x00350348u, g.read32(self + modo_historia::textos_mapa));
        g.write32(self + modo_historia::textos_mapa, 0u);
        li(c, a0, g.read32(self + modo_historia::decorado_mapa));
        g.cycles(4);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t t = metodo(c.r[a0].w[0], 20u, 8u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(t, 0x00350368u);
        }
        g.write32(self + modo_historia::decorado_mapa, 0u);
        saved1 = word(g.read32(self + modo_historia::fundido));
        g.cycles(4);
        if (saved1 != 0ull) {
            const std::uint32_t obj = u32(saved1);
            c.r[v0].sd[0] = i32(0x004C0000u);
            li(c, v0, c.r[v0].w[0] - 11504u);  // dato tv_caja_ventana
            g.write32(obj + 388u, c.r[v0].w[0]);
            const std::uint32_t t = metodo(obj, 72u, 24u);
            g.cycles(7);
            co_await g.invoke(t, 0x00350394u, obj + 64u);
            li(c, a0, obj + 64u);
            li(c, a1, 0u - 1u);
            g.cycles(4);
            g.write8(obj + 384u, 0u);
            co_await g.invoke(fn::destruct_0014AC40, 0x003503A4u);
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, 0x003503ACu, saved1);
        }
        g.write32(self + modo_historia::fundido, 0u);
        li(c, a0, g.read32(self + 148u));
        g.cycles(4);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t t = metodo(c.r[a0].w[0], 16u, 8u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(t, 0x003503CCu);
        }
        g.write32(self + 148u, 0u);
        li(c, a0, g.read32(self + modo_historia::textura_mapa));
        g.cycles(4);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t t = metodo(c.r[a0].w[0], 12u, 8u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(t, 0x003503ECu);
            g.cycles(2);
            c.r[a0].d[0] = saved2 << 48;
        } else {
            c.r[a0].d[0] = saved2 << 48;
            g.cycles(1);
        }
        // resultado del menu: 1 sigue en el capitulo guardado, 0 vuelve al estado 5, otro sale
        li(c, v1, 1u);
        c.r[a0].d[0] = u64(c.r[a0].sd[0] >> 48);
        g.cycles(4);
        g.write32(self + modo_historia::textura_mapa, 0u);
        if (c.r[a0].d[0] == 1ull) {
            co_await g.loop(0x00350410u);
            c.r[v1].sd[0] = i32(0x00520000u);
            c.r[a0].sd[0] = i32(0x00520000u);
            c.r[a2].d[0] = g.read16(c.r[v1].w[0] + 31738u);
            li(c, a1, 1u);
            g.write32(self + modo_historia::capitulo, c.r[a2].w[0]);
            c.r[v1].sd[0] = i32(0x00520000u);
            c.r[a0].d[0] = g.read8(c.r[a0].w[0] + 31733u);
            g.write8(self + modo_historia::bandera, c.r[a0].w[0]);
            c.r[v1].d[0] = g.read8(c.r[v1].w[0] + 31734u);
            g.write8(self + modo_historia::con_carrera, c.r[v1].w[0]);
            g.write16(self, c.r[a1].w[0]);
            g.cycles(13);
            g.write16(self + modo_historia::paso, paso_historia::paso_inicial);
            g.cycles(7);
            co_return c.r[v0].d[0];
        }
        g.cycles(2);
        if (c.r[a0].d[0] == 0ull) {
            co_await g.loop(0x003503F4u);
            g.write32(self + modo_historia::capitulo, capitulo_historia::capitulo_inicial);
            li(c, v1, 5u);
            g.write8(self + modo_historia::bandera, 0u);
            g.write8(self + modo_historia::con_carrera, 0u);
            g.write16(self, c.r[v1].w[0]);
            g.cycles(7);
            g.write16(self + modo_historia::paso, paso_historia::paso_inicial);
            g.cycles(7);
            co_return c.r[v0].d[0];
        }
        g.cycles(2);
        co_await g.loop(0x00350444u);
        g.cycles(2);
        co_await g.invoke(fn::story_map_free_003514A0, 0x0035044Cu, self64);
        g.cycles(2);
        co_await g.invoke(fn::call_136980_if_set_then_136cf0_00136940, 0x00350454u, self64);
        g.cycles(7);
        co_return c.r[v0].d[0];
    }
    li(c, v1, 11u);
    g.cycles(3);
    if (c.r[a1].d[0] == 11ull) {
        g.cycles(2);
        co_await g.invoke(fn::map_exit_step_00350750, 0x0035027Cu);
        g.cycles(2);
        if (c.r[v0].d[0] == 0ull) {
            g.cycles(6);
            co_return c.r[v0].d[0];
        }
        c.r[v1].d[0] = g.read16(self + modo_historia::paso);
        li(c, v1, c.r[v1].w[0] + 1u);
        g.cycles(4);
        g.write16(self + modo_historia::paso, c.r[v1].w[0]);
        g.cycles(7);
        co_return c.r[v0].d[0];
    }
    li(c, v1, 10u);
    g.cycles(3);
    if (c.r[a1].d[0] == 10ull) {
        li(c, a0, g.read32(self + modo_historia::archivos_mapa));
        g.cycles(3);
        bool listo = true;
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t t = metodo(c.r[a0].w[0], 16u, 24u);
            g.cycles(4);
            co_await g.invoke(t, 0x00350224u);
            g.cycles(2);
            if (c.r[v0].d[0] != 0ull) {
                c.r[v1].d[0] = 0ull;
                g.cycles(1);
                listo = false;
            } else {
                li(c, a0, g.read32(self + modo_historia::archivos_mapa));
                const std::uint32_t t2 = metodo(c.r[a0].w[0], 16u, 28u);
                g.cycles(5);
                co_await g.invoke(t2, 0x003504C4u);
                saved1 = word(g.read32(self + modo_historia::datos_mapa_comprimidos));
                g.cycles(3);
                co_await g.invoke(fn::operator_new_array_00100480, 0x003504D0u, g.read32(u32(saved1) + 8u));
                g.write32(self + modo_historia::datos_mapa_descomprimidos, c.r[v0].w[0]);
                li(c, a1, g.read32(self + modo_historia::datos_mapa_descomprimidos));
                g.cycles(4);
                co_await g.invoke(fn::decompress_then_10f6e0_001892C0, 0x003504E0u, saved1);
                li(c, a1, g.read32(self + modo_historia::datos_mapa_descomprimidos));
                g.cycles(3);
                co_await g.invoke(fn::request_bind_header_00153FE0, 0x003504ECu, g.read32(self + modo_historia::archivos_mapa));
            }
        }
        if (listo) {
            g.cycles(2);
            c.r[v1].d[0] = 1ull;
            co_await g.loop(0x00350230u);
        }
        g.cycles(2);
        if (c.r[v1].d[0] == 0ull) {
            g.cycles(6);
            co_return c.r[v0].d[0];
        }
        g.cycles(3);
        li(c, a1, 0u);
        co_await g.invoke(fn::story_map_create_text_window_00350890, 0x00350244u, self64);
        g.cycles(3);
        li(c, a1, 0u);
        co_await g.invoke(fn::story_map_create_menu_00350B50, 0x00350250u, self64);
        g.cycles(3);
        li(c, a1, 0u);
        co_await g.invoke(fn::build_tile_decor_00351090, 0x0035025Cu, self64);
        li(c, a0, g.read32(self + modo_historia::ventana_texto));
        li(c, a1, 13u);
        g.cycles(4);
        li(c, a2, 1u);
        co_await g.invoke(fn::text_window_show_line_00142380, 0x0035026Cu);
        g.cycles(9);
        co_return c.r[v0].d[0];
    }
    li(c, v1, 2u);
    g.cycles(3);
    if (c.r[a1].d[0] == 2ull) {
        c.r[v1].d[0] = g.read16(c.r[gp].w[0] - gp_::idioma_textos);
        c.r[v0].sd[0] = i32(0x00480000u);
        li(c, v0, c.r[v0].w[0] - 24192u);
        li(c, v1, c.r[v1].w[0] << 2);
        li(c, v0, c.r[v0].w[0] + c.r[v1].w[0]);
        saved1 = word(g.read32(c.r[v0].w[0]));
        g.cycles(8);
        co_await g.invoke(fn::operator_new_00100590, 0x00350178u, 36u);
        g.cycles(2);
        saved2 = c.r[v0].d[0];
        if (saved2 != 0ull) {
            const std::uint32_t obj = u32(saved2);
            g.cycles(2);
            co_await g.invoke(fn::file_request_construct_00154D40, 0x00350188u, saved2);
            c.r[v0].sd[0] = i32(0x004C0000u);
            li(c, v0, c.r[v0].w[0] - 22960u);  // dato tv_peticion_archivo
            g.write32(obj + 16u, c.r[v0].w[0]);
            g.write32(obj + 20u, 0u);
            g.write32(obj + 24u, 0u);
            g.write32(obj + 28u, 0u);
            g.write16(obj + 32u, 0u);
            g.write16(obj + 34u, 0u);
            g.cycles(8);
        }
        g.write32(self + modo_historia::archivos_mapa, u32(saved2));
        li(c, a0, g.read32(self + modo_historia::archivos_mapa));
        std::uint32_t t = metodo(c.r[a0].w[0], 16u, 12u);
        g.cycles(6);
        c.r[a1].d[0] = saved1;
        co_await g.invoke(t, 0x003501C0u);
        li(c, a0, g.read32(self + modo_historia::archivos_mapa));
        t = metodo(c.r[a0].w[0], 16u, 32u);
        g.cycles(5);
        co_await g.invoke(t, 0x003501D4u);
        g.cycles(2);
        co_await g.invoke(fn::operator_new_array_00100480, 0x003501DCu, c.r[v0].d[0]);
        g.write32(self + modo_historia::datos_mapa_comprimidos, c.r[v0].w[0]);
        c.r[a2].d[0] = 0ull;
        li(c, a0, g.read32(self + modo_historia::archivos_mapa));
        li(c, a1, g.read32(self + modo_historia::datos_mapa_comprimidos));
        t = metodo(c.r[a0].w[0], 16u, 20u);
        g.cycles(8);
        c.r[a3].d[0] = 0ull;
        co_await g.invoke(t, 0x003501FCu);
        li(c, v1, 10u);
        g.cycles(3);
        g.write16(self + modo_historia::paso, c.r[v1].w[0]);
        g.cycles(7);
        co_return c.r[v0].d[0];
    }
    li(c, v1, 1u);
    g.cycles(3);
    if (c.r[a1].d[0] == 1ull) {
        li(c, a0, g.read32(self + 120u));
        const std::uint32_t t = metodo(c.r[a0].w[0], 16u, 24u);
        g.cycles(5);
        co_await g.invoke(t, 0x00350124u);
        g.cycles(2);
        if (c.r[v0].d[0] != 0ull) {
            g.cycles(6);
            co_return c.r[v0].d[0];
        }
        c.r[v1].d[0] = g.read8(self + 14641u);
        g.cycles(3);
        if (c.r[v1].d[0] != 0ull) {
            li(c, v1, 3u);
            g.write16(self, c.r[v1].w[0]);
            g.cycles(4);
            g.write16(self + modo_historia::paso, paso_historia::paso_inicial);
            co_await g.loop(0x00350454u);
            g.cycles(7);
            co_return c.r[v0].d[0];
        }
        c.r[v1].sd[0] = i32(0x00520000u);
        c.r[v1].d[0] = g.read16(c.r[v1].w[0] + 31738u);
        g.cycles(4);
        if (c.r[v1].d[0] == 0ull) {
            li(c, v1, 5u);
            g.write16(self, c.r[v1].w[0]);
            g.cycles(4);
            g.write16(self + modo_historia::paso, paso_historia::paso_inicial);
            g.cycles(7);
            co_return c.r[v0].d[0];
        }
        g.cycles(2);
        co_await g.invoke(fn::operator_new_00100590, 0x00350474u, 16u);
        g.cycles(2);
        saved1 = c.r[v0].d[0];
        if (saved1 != 0ull) {
            g.cycles(2);
            co_await g.invoke(fn::construct_0014D940, 0x00350484u, saved1);
        }
        g.write32(self + modo_historia::textura_mapa, u32(saved1));
        li(c, a1, 512u);
        li(c, a0, g.read32(self + modo_historia::textura_mapa));
        c.r[a2].d[0] = c.r[a1].d[0];
        c.r[a3].d[0] = 0ull;
        g.cycles(7);
        li(c, t0, 1u);
        co_await g.invoke(fn::texture_pair_create_buffers_0014D7B0, 0x003504A0u);
        c.r[v1].d[0] = g.read16(self + modo_historia::paso);
        li(c, v1, c.r[v1].w[0] + 1u);
        g.cycles(4);
        g.write16(self + modo_historia::paso, c.r[v1].w[0]);
        co_await g.loop(0x00350454u);
        g.cycles(7);
        co_return c.r[v0].d[0];
    }
    g.cycles(2);
    if (c.r[a1].d[0] != 0ull) {
        g.cycles(9);
        co_return c.r[v0].d[0];
    }
    g.cycles(2);
    co_await g.invoke(fn::operator_new_00100590, 0x0035009Cu, 20u);
    g.cycles(2);
    saved1 = c.r[v0].d[0];
    if (saved1 != 0ull) {
        g.cycles(2);
        co_await g.invoke(fn::file_request_construct_00154D40, 0x003500ACu, saved1);
    }
    g.write32(self + 120u, u32(saved1));
    li(c, a0, g.read32(self + 120u));
    std::uint32_t t = metodo(c.r[a0].w[0], 16u, 12u);
    g.cycles(6);
    li(c, a1, 1u);
    co_await g.invoke(t, 0x003500C4u);
    li(c, a0, g.read32(self + 120u));
    t = metodo(c.r[a0].w[0], 16u, 32u);
    g.cycles(5);
    co_await g.invoke(t, 0x003500D8u);
    g.cycles(2);
    co_await g.invoke(fn::operator_new_array_00100480, 0x003500E0u, c.r[v0].d[0]);
    g.write32(self + 124u, c.r[v0].w[0]);
    c.r[a2].d[0] = 0ull;
    li(c, a0, g.read32(self + 120u));
    li(c, a1, g.read32(self + 124u));
    t = metodo(c.r[a0].w[0], 16u, 20u);
    g.cycles(8);
    c.r[a3].d[0] = 0ull;
    co_await g.invoke(t, 0x00350100u);
    c.r[v1].d[0] = g.read16(self + modo_historia::paso);
    li(c, v1, c.r[v1].w[0] + 1u);
    g.cycles(4);
    g.write16(self + modo_historia::paso, c.r[v1].w[0]);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// story_map_close_0034C7F0: maquina de pasos del mapa del modo historia (la que sigue a story_map_enter_00350030).
// Paso 0: si el byte +14641 esta puesto llama a story_map_free_003514A0 y call_136980_if_set_then_136cf0_00136940; si no, con termino o capitulo distinto
// de 1 crea los archivos del mapa (36 bytes) segun la tabla 0x0047A180 y avanza; si no pasa al estado 1. Paso 1:
// espera los archivos, crea la textura (16 bytes) y llama a story_map_create_text_window_00350890, story_map_create_menu_00350B50, build_tile_decor_00351090 y
// save_data_is_valid_003938B0; sigue con el paso 2. Paso 2: map_exit_step_00350750, libera menu y camara; con resultado 0 crea el objeto
// de 1296 bytes en +84 y pasa al paso 5, si no al 10. Paso 5: espera que [[+84]+48] sea 4 y lo libera. Paso 10:
// sin termino llama a story_map_create_menu_00350B50 con 3 y abre la ventana de texto; con termino pasa al paso 12. Paso 11:
// map_exit_step_00350750 y elige segun el resultado del menu. Paso 12: story_map_fade_out_00350530, libera todo lo del mapa y elige el
// estado siguiente.
Task story_map_close_0034C7F0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = c.r[a0].w[0];
    const std::uint64_t self64 = c.r[a0].d[0];
    std::uint64_t saved0 = c.r[s0].d[0];
    std::uint64_t saved2 = c.r[s2].d[0];
    // lee el metodo de la tabla virtual: [[obj+tabla]+slot]
    auto metodo = [&](std::uint32_t obj, std::uint32_t tabla, std::uint32_t slot) {
        return g.read32(g.read32(obj + tabla) + slot);
    };
    li(c, a1, 12u);
    c.r[a2].d[0] = g.read16(self + modo_historia::paso);
    g.cycles(9);
    if (c.r[a2].d[0] == 12ull) {
        // paso 12
        g.cycles(2);
        co_await g.invoke(fn::story_map_fade_out_00350530, 0x0034CABCu);
        g.cycles(2);
        if (c.r[v0].d[0] == 0ull) {
            g.cycles(6);
            co_return c.r[v0].d[0];
        }
        li(c, a0, g.read32(self + modo_historia::archivos_mapa));
        g.cycles(3);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t t = metodo(c.r[a0].w[0], 16u, 8u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(t, 0x0034CAE0u);
        }
        g.write32(self + modo_historia::archivos_mapa, 0u);
        g.cycles(3);
        co_await g.invoke(fn::operator_delete_array_00100380, 0x0034CAECu, g.read32(self + modo_historia::datos_mapa_comprimidos));
        g.write32(self + modo_historia::datos_mapa_comprimidos, 0u);
        g.cycles(3);
        co_await g.invoke(fn::operator_delete_array_00100380, 0x0034CAF8u, g.read32(self + modo_historia::datos_mapa_descomprimidos));
        g.write32(self + modo_historia::datos_mapa_descomprimidos, 0u);
        li(c, a0, g.read32(self + modo_historia::menu_mapa));
        g.cycles(4);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t t = metodo(c.r[a0].w[0], 56u, 44u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(t, 0x0034CB18u);
        }
        g.write32(self + modo_historia::menu_mapa, 0u);
        li(c, a0, g.read32(self + modo_historia::camara_mapa));
        g.cycles(4);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t t = metodo(c.r[a0].w[0], 8u, 8u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(t, 0x0034CB38u);
        }
        g.write32(self + modo_historia::camara_mapa, 0u);
        li(c, a0, g.read32(self + modo_historia::ventana_texto));
        g.cycles(4);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t t = metodo(c.r[a0].w[0], ventana_texto::tabla_virtual, 156u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(t, 0x0034CB58u);
        }
        g.write32(self + modo_historia::ventana_texto, 0u);
        g.cycles(3);
        co_await g.invoke(fn::operator_delete_00100400, 0x0034CB64u, g.read32(self + modo_historia::textos_mapa));
        g.write32(self + modo_historia::textos_mapa, 0u);
        li(c, a0, g.read32(self + modo_historia::decorado_mapa));
        g.cycles(4);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t t = metodo(c.r[a0].w[0], 20u, 8u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(t, 0x0034CB84u);
        }
        g.write32(self + modo_historia::decorado_mapa, 0u);
        saved0 = word(g.read32(self + modo_historia::fundido));
        g.cycles(4);
        if (saved0 != 0ull) {
            const std::uint32_t obj = u32(saved0);
            li(c, v0, dato::tv_caja_ventana);
            g.write32(obj + 388u, c.r[v0].w[0]);
            const std::uint32_t t = metodo(obj, 72u, 24u);
            g.cycles(7);
            co_await g.invoke(t, 0x0034CBB0u, obj + 64u);
            li(c, a0, obj + 64u);
            li(c, a1, 0u - 1u);
            g.cycles(4);
            g.write8(obj + 384u, 0u);
            co_await g.invoke(fn::destruct_0014AC40, 0x0034CBC0u);
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, 0x0034CBC8u, saved0);
        }
        g.write32(self + modo_historia::fundido, 0u);
        li(c, a0, g.read32(self + 148u));
        g.cycles(4);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t t = metodo(c.r[a0].w[0], 16u, 8u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(t, 0x0034CBE8u);
        }
        g.write32(self + 148u, 0u);
        li(c, a0, g.read32(self + modo_historia::textura_mapa));
        g.cycles(4);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t t = metodo(c.r[a0].w[0], 12u, 8u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(t, 0x0034CC08u);
        }
        g.write32(self + modo_historia::textura_mapa, 0u);
        c.r[v1].d[0] = g.read8(self + modo_historia::termino);
        g.cycles(4);
        if (c.r[v1].d[0] == 0ull) {
            // sin termino: estado 3, paso 0
            li(c, v1, 3u);
            g.write16(self, 3u);
            g.write16(self + modo_historia::paso, paso_historia::paso_inicial);
            g.cycles(10);
            co_return c.r[v0].d[0];
        }
        // con termino: save_data_collection_percent_003957A0 con 0x00527BFC
        li(c, a1, 1u);
        g.cycles(4);
        co_await g.invoke(fn::save_data_collection_percent_003957A0, 0x0034CED8u, dato::registro_coleccion_desbloqueada);
        li(c, v1, g.read32(self + modo_historia::capitulo));
        g.cycles(3);
        if (c.r[v1].d[0] == capitulo_historia::capitulo_inicial) {
            c.r[v0].d[0] = c.r[v0].d[0] < 80ull ? 1ull : 0ull;
            g.cycles(3);
            if (c.r[v0].d[0] == 0ull) {
                g.cycles(2);
                co_await g.invoke(fn::random_next_mt19937_001AF5B0, 0x0034CEF8u);
                c.r[v0].d[0] &= 1ull;
                g.cycles(3);
                if (c.r[v0].d[0] != 0ull) {
                    // capitulo 0 con resultado >= 80 y bit 0: capitulo 21, estado 6
                    g.cycles(3);
                    co_await g.invoke(fn::byte_decrement_clamped_at_zero_00395200, 0x0034CF10u, dato::contador_byte_progreso_guardado);
                    li(c, a0, 21u);
                    li(c, v1, 6u);
                    g.write32(self + modo_historia::capitulo, capitulo_historia::capitulo_extra);
                    g.write16(self, 6u);
                    g.cycles(6);
                    g.write16(self + modo_historia::paso, paso_historia::paso_inicial);
                    co_await g.loop(0x0034CC24u);
                    g.cycles(7);
                    co_return c.r[v0].d[0];
                }
            }
        }
        g.cycles(2);
        co_await g.invoke(fn::story_map_free_003514A0, 0x0034CF30u, self64);
        g.cycles(2);
        co_await g.invoke(fn::call_136980_if_set_then_136cf0_00136940, 0x0034CF38u, self64);
        g.cycles(2);
        co_await g.loop(0x0034CC24u);
        g.cycles(7);
        co_return c.r[v0].d[0];
    }
    li(c, v1, 11u);
    g.cycles(3);
    if (c.r[a2].d[0] == 11ull) {
        // paso 11
        g.cycles(2);
        co_await g.invoke(fn::map_exit_step_00350750, 0x0034CA1Cu);
        g.cycles(2);
        if (c.r[v0].d[0] == 0ull) {
            g.cycles(6);
            co_return c.r[v0].d[0];
        }
        li(c, a0, g.read32(self + modo_historia::menu_mapa));
        g.cycles(3);
        saved0 = u64(i16(g.read16(c.r[a0].w[0] + lista_menu::resultado)));
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t t = metodo(c.r[a0].w[0], 56u, 44u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(t, 0x0034CA40u);
        }
        g.write32(self + modo_historia::menu_mapa, 0u);
        li(c, a0, g.read32(self + modo_historia::camara_mapa));
        g.cycles(4);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t t = metodo(c.r[a0].w[0], 8u, 8u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(t, 0x0034CA60u);
            g.cycles(2);
        } else {
            g.cycles(1);
        }
        // a0 = resultado del menu (16 bits con signo)
        c.r[a0].d[0] = u64(i64(saved0 << 48) >> 48);
        g.cycles(3);
        g.write32(self + modo_historia::camara_mapa, 0u);
        if (c.r[a0].d[0] != 0ull) {
            li(c, v1, 1u);
            g.cycles(3);
            if (c.r[a0].d[0] != 1ull) {
                // otro resultado: paso 1 y ventana de texto
                g.cycles(2);
                g.write16(self + modo_historia::paso, 1u);
                co_await g.loop(0x0034CA84u);
                g.cycles(3);
                li(c, a1, 2u);
                co_await g.invoke(fn::story_map_create_menu_00350B50, 0x0034CA90u, self64);
                li(c, a0, g.read32(self + modo_historia::ventana_texto));
                li(c, a1, 20u);
                g.cycles(4);
                li(c, a2, 1u);
                co_await g.invoke(fn::text_window_show_line_00142380, 0x0034CAA0u);
                g.cycles(2);
                co_await g.invoke(fn::set_short_at_604_to_6000_00140900, 0x0034CAA8u, g.read32(self + modo_historia::ventana_texto));
                li(c, v1, 2u);
                g.cycles(3);
                g.write16(self + modo_historia::paso_mapa, 2u);
                g.cycles(7);
                co_return c.r[v0].d[0];
            }
            // resultado 1: pone termino
            co_await g.loop(0x0034CA68u);
            li(c, v1, 1u);
            g.write8(self + modo_historia::termino, 1u);
            g.cycles(2);
        } else {
            co_await g.loop(0x0034CA70u);
        }
        // avanza el paso
        c.r[v1].d[0] = g.read16(self + modo_historia::paso);
        li(c, v1, c.r[v1].w[0] + 1u);
        g.cycles(4);
        g.write16(self + modo_historia::paso, u16(c.r[v1].w[0]));
        g.cycles(7);
        co_return c.r[v0].d[0];
    }
    li(c, v1, 10u);
    g.cycles(3);
    if (c.r[a2].d[0] == 10ull) {
        // paso 10
        c.r[v1].d[0] = g.read8(self + modo_historia::termino);
        g.cycles(3);
        if (c.r[v1].d[0] == 0ull) {
            g.cycles(2);
            li(c, a1, 3u);
            co_await g.invoke(fn::story_map_create_menu_00350B50, 0x0034CE80u);
            li(c, a0, g.read32(self + modo_historia::ventana_texto));
            li(c, a1, 16u);
            g.cycles(4);
            li(c, a2, 1u);
            co_await g.invoke(fn::text_window_show_line_00142380, 0x0034CE90u);
            g.cycles(2);
            co_await g.invoke(fn::set_short_at_604_to_6000_00140900, 0x0034CE98u, g.read32(self + modo_historia::ventana_texto));
            li(c, v1, 2u);
            g.cycles(3);
            g.write16(self + modo_historia::paso_mapa, 2u);
            co_await g.loop(0x0034CC24u);
            g.cycles(7);
            co_return c.r[v0].d[0];
        }
        g.cycles(2);
        g.write16(self + modo_historia::paso, 12u);
        g.cycles(7);
        co_return c.r[v0].d[0];
    }
    li(c, v1, 5u);
    g.cycles(3);
    if (c.r[a2].d[0] == 5ull) {
        // paso 5: espera que el objeto de +84 llegue a 4 y lo libera
        li(c, a0, g.read32(self + modo_historia::tarea_tarjeta_memoria));
        li(c, v1, 4u);
        li(c, a1, g.read32(c.r[a0].w[0] + tarea_base::estado_ejecucion));
        g.cycles(5);
        if (c.r[a1].d[0] != estado_tarea::terminada) {
            g.cycles(6);
            co_return c.r[v0].d[0];
        }
        g.cycles(2);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t t = metodo(c.r[a0].w[0], 56u, 44u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(t, 0x0034C9F0u);
        }
        g.write32(self + modo_historia::tarea_tarjeta_memoria, 0u);
        li(c, v1, 10u);
        g.cycles(4);
        g.write16(self + modo_historia::paso, 10u);
        g.cycles(7);
        co_return c.r[v0].d[0];
    }
    li(c, v1, 2u);
    g.cycles(3);
    if (c.r[a2].d[0] == 2ull) goto paso2;
    li(c, a1, 1u);
    g.cycles(3);
    if (c.r[a2].d[0] != 1ull) {
        g.cycles(2);
        if (c.r[a2].d[0] != 0ull) {
            g.cycles(9);
            co_return c.r[v0].d[0];
        }
        // paso 0
        c.r[v1].d[0] = g.read8(self + 14641u);
        g.cycles(3);
        if (c.r[v1].d[0] != 0ull) {
            g.cycles(2);
            co_await g.invoke(fn::story_map_free_003514A0, 0x0034CC34u);
            g.cycles(2);
            co_await g.invoke(fn::call_136980_if_set_then_136cf0_00136940, 0x0034CC3Cu, self64);
            g.cycles(2);
            co_await g.loop(0x0034CC24u);
            g.cycles(7);
            co_return c.r[v0].d[0];
        }
        c.r[v1].d[0] = g.read8(self + modo_historia::termino);
        g.cycles(3);
        if (c.r[v1].d[0] == 0ull) {
            li(c, v1, g.read32(self + modo_historia::capitulo));
            g.cycles(3);
            if (c.r[v1].d[0] == capitulo_historia::capitulo_tutorial) {
                // capitulo 1 sin termino: estado 1
                g.write16(self, 1u);
                g.cycles(3);
                g.write16(self + modo_historia::paso, paso_historia::paso_inicial);
                g.cycles(7);
                co_return c.r[v0].d[0];
            }
        }
        // crea los archivos del mapa con el nombre de la tabla 0x0047A180
        c.r[v1].d[0] = g.read16(c.r[gp].w[0] - gp_::idioma_textos);
        li(c, v1, c.r[v1].w[0] << 2);
        li(c, v0, 0x0047A180u + c.r[v1].w[0]);
        saved0 = word(g.read32(c.r[v0].w[0]));
        g.cycles(8);
        co_await g.invoke(fn::operator_new_00100590, 0x0034CC64u, 36u);
        g.cycles(2);
        saved2 = c.r[v0].d[0];
        if (saved2 != 0ull) {
            const std::uint32_t obj = u32(saved2);
            g.cycles(2);
            co_await g.invoke(fn::file_request_construct_00154D40, 0x0034CC74u, saved2);
            li(c, v0, dato::tv_peticion_archivo);
            g.write32(obj + 16u, c.r[v0].w[0]);
            g.write32(obj + 20u, 0u);
            g.write32(obj + 24u, 0u);
            g.write32(obj + 28u, 0u);
            g.write16(obj + 32u, 0u);
            g.write16(obj + 34u, 0u);
            g.cycles(8);
        }
        g.write32(self + modo_historia::archivos_mapa, u32(saved2));
        li(c, a0, g.read32(self + modo_historia::archivos_mapa));
        {
            const std::uint32_t t = metodo(c.r[a0].w[0], 16u, 12u);
            g.cycles(6);
            c.r[a1].d[0] = saved0;
            co_await g.invoke(t, 0x0034CCACu);
        }
        li(c, a0, g.read32(self + modo_historia::archivos_mapa));
        {
            const std::uint32_t t = metodo(c.r[a0].w[0], 16u, 32u);
            g.cycles(5);
            co_await g.invoke(t, 0x0034CCC0u);
        }
        g.cycles(2);
        co_await g.invoke(fn::operator_new_array_00100480, 0x0034CCC8u, c.r[v0].d[0]);
        g.write32(self + modo_historia::datos_mapa_comprimidos, c.r[v0].w[0]);
        c.r[a2].d[0] = 0ull;
        li(c, a0, g.read32(self + modo_historia::archivos_mapa));
        li(c, a1, g.read32(self + modo_historia::datos_mapa_comprimidos));
        {
            const std::uint32_t t = metodo(c.r[a0].w[0], 16u, 20u);
            g.cycles(8);
            c.r[a3].d[0] = 0ull;
            co_await g.invoke(t, 0x0034CCE8u);
        }
        c.r[v1].d[0] = g.read16(self + modo_historia::paso);
        li(c, v1, c.r[v1].w[0] + 1u);
        g.cycles(4);
        g.write16(self + modo_historia::paso, u16(c.r[v1].w[0]));
        co_await g.loop(0x0034CC24u);
        g.cycles(7);
        co_return c.r[v0].d[0];
    }
    // paso 1: espera los archivos del mapa
    li(c, a0, g.read32(self + modo_historia::archivos_mapa));
    g.cycles(3);
    if (c.r[a0].d[0] == 0ull) {
        g.cycles(2);
        c.r[v1].d[0] = 1ull;
        co_await g.loop(0x0034C8B8u);
    } else {
        {
            const std::uint32_t t = metodo(c.r[a0].w[0], 16u, 24u);
            g.cycles(4);
            co_await g.invoke(t, 0x0034C8ACu);
        }
        g.cycles(2);
        if (c.r[v0].d[0] == 0ull) {
            // carga el archivo de +92 en un buffer nuevo de +96
            li(c, a0, g.read32(self + modo_historia::archivos_mapa));
            {
                const std::uint32_t t = metodo(c.r[a0].w[0], 16u, 28u);
                g.cycles(5);
                co_await g.invoke(t, 0x0034CD0Cu);
            }
            saved0 = word(g.read32(self + modo_historia::datos_mapa_comprimidos));
            g.cycles(3);
            co_await g.invoke(fn::operator_new_array_00100480, 0x0034CD18u, g.read32(u32(saved0) + 8u));
            g.write32(self + modo_historia::datos_mapa_descomprimidos, c.r[v0].w[0]);
            li(c, a1, g.read32(self + modo_historia::datos_mapa_descomprimidos));
            g.cycles(4);
            co_await g.invoke(fn::decompress_then_10f6e0_001892C0, 0x0034CD28u, saved0);
            li(c, a1, g.read32(self + modo_historia::datos_mapa_descomprimidos));
            g.cycles(3);
            co_await g.invoke(fn::request_bind_header_00153FE0, 0x0034CD34u, g.read32(self + modo_historia::archivos_mapa));
            g.cycles(2);
            c.r[v1].d[0] = 1ull;
            co_await g.loop(0x0034C8B8u);
        } else {
            c.r[v1].d[0] = 0ull;
            g.cycles(1);
        }
    }
    g.cycles(2);
    if (c.r[v1].d[0] == 0ull) {
        g.cycles(6);
        co_return c.r[v0].d[0];
    }
    // crea la textura del mapa (16 bytes)
    g.cycles(2);
    co_await g.invoke(fn::operator_new_00100590, 0x0034C8C8u, 16u);
    g.cycles(2);
    saved0 = c.r[v0].d[0];
    if (saved0 != 0ull) {
        g.cycles(2);
        co_await g.invoke(fn::construct_0014D940, 0x0034C8D8u, saved0);
    }
    g.write32(self + modo_historia::textura_mapa, u32(saved0));
    li(c, a1, 512u);
    li(c, a0, g.read32(self + modo_historia::textura_mapa));
    c.r[a2].d[0] = c.r[a1].d[0];
    c.r[a3].d[0] = 0ull;
    g.cycles(7);
    li(c, t0, 1u);
    co_await g.invoke(fn::texture_pair_create_buffers_0014D7B0, 0x0034C8F4u);
    g.cycles(3);
    co_await g.invoke(fn::story_map_create_text_window_00350890, 0x0034C900u, self64, 0ull);
    g.cycles(3);
    co_await g.invoke(fn::story_map_create_menu_00350B50, 0x0034C90Cu, self64, 2u);
    g.cycles(3);
    co_await g.invoke(fn::build_tile_decor_00351090, 0x0034C918u, self64, 2u);
    li(c, a0, g.read32(self + modo_historia::ventana_texto));
    li(c, a1, 20u);
    g.cycles(4);
    li(c, a2, 1u);
    co_await g.invoke(fn::text_window_show_line_00142380, 0x0034C928u);
    li(c, v1, g.read32(self + modo_historia::capitulo));
    li(c, v0, 21u);
    g.cycles(4);
    if (c.r[v1].d[0] == capitulo_historia::capitulo_extra) {
        // capitulo 21: 0x00527BFA en 0 y byte_increment_clamped_at_255_00395240 con 0x00527BF4
        li(c, v0, 0x00520000u);
        g.cycles(5);
        g.write16(0x00527BFAu, 0u);
        co_await g.invoke(fn::byte_increment_clamped_at_255_00395240, 0x0034CD50u, dato::contador_byte_progreso_guardado);
        g.cycles(2);
        c.r[a1].d[0] = g.read8(self + modo_historia::bandera);
        co_await g.loop(0x0034C944u);
    } else {
        li(c, v0, 0x00520000u);
        g.write16(0x00527BFAu, u16(c.r[v1].w[0]));
        c.r[a1].d[0] = g.read8(self + modo_historia::bandera);
        g.cycles(3);
    }
    li(c, v1, 0x00520000u);
    li(c, v0, 0x00520000u);
    li(c, a0, dato::partida_guardada);
    g.write8(0x00527BF5u, u8(c.r[a1].w[0]));
    c.r[v1].d[0] = g.read8(self + modo_historia::con_carrera);
    g.cycles(8);
    g.write8(0x00527BF6u, u8(c.r[v1].w[0]));
    co_await g.invoke(fn::save_data_is_valid_003938B0, 0x0034C964u);
paso2:
    // paso 2: map_exit_step_00350750 y libera menu y camara
    g.cycles(2);
    co_await g.invoke(fn::map_exit_step_00350750, 0x0034C96Cu, self64);
    g.cycles(2);
    if (c.r[v0].d[0] == 0ull) {
        g.cycles(6);
        co_return c.r[v0].d[0];
    }
    li(c, a0, g.read32(self + modo_historia::menu_mapa));
    g.cycles(3);
    saved0 = u64(i16(g.read16(c.r[a0].w[0] + lista_menu::resultado)));
    if (c.r[a0].d[0] != 0ull) {
        const std::uint32_t t = metodo(c.r[a0].w[0], 56u, 44u);
        g.cycles(4);
        li(c, a1, 1u);
        co_await g.invoke(t, 0x0034C990u);
    }
    g.write32(self + modo_historia::menu_mapa, 0u);
    li(c, a0, g.read32(self + modo_historia::camara_mapa));
    g.cycles(4);
    if (c.r[a0].d[0] != 0ull) {
        const std::uint32_t t = metodo(c.r[a0].w[0], 8u, 8u);
        g.cycles(4);
        li(c, a1, 1u);
        co_await g.invoke(t, 0x0034C9B0u);
    }
    g.cycles(2);
    g.write32(self + modo_historia::camara_mapa, 0u);
    if (saved0 != 0ull) {
        li(c, v1, 10u);
        g.cycles(3);
        g.write16(self + modo_historia::paso, 10u);
        g.cycles(7);
        co_return c.r[v0].d[0];
    }
    // resultado 0: crea el objeto de 1296 bytes en +84
    g.cycles(2);
    co_await g.invoke(fn::operator_new_00100590, 0x0034CD60u, 1296u);
    g.cycles(2);
    saved0 = c.r[v0].d[0];
    if (saved0 != 0ull) {
        const std::uint32_t obj = u32(saved0);
        g.cycles(3);
        co_await g.invoke(fn::task_construct_00136ED0, 0x0034CD74u, saved0, 1536u);
        g.write32(obj + 1204u, dato::tv_estado_tarjeta_memoria);
        g.write32(obj + 1180u, 0xFFFFFFFFu);
        g.write32(obj + 1196u, 0u);
        g.write32(obj + 1200u, 0xFFFFFFFFu);
        g.write32(obj + 56u, 0x004CFE40u);
        g.write32(obj + 20u, 0x004CFE48u);
        saved2 = word(obj + 1208u);
        g.write32(obj + 36u, dato::tv_tarea_tarjeta_memoria);
        li(c, v1, dato::tv_tarea_tarjeta_memoria);
        li(c, a1, 0x004CFE40u);
        li(c, v0, 0x004CFE90u);
        g.cycles(22);
        g.write32(obj + 1204u, 0x004CFE90u);
        co_await g.invoke(fn::file_request_construct_00154D40, 0x0034CDCCu, saved2);
        const std::uint32_t sub = u32(saved2);
        li(c, v0, dato::tv_peticion_archivo);
        g.write32(sub + 16u, c.r[v0].w[0]);
        g.write32(sub + 20u, 0u);
        g.write32(sub + 24u, 0u);
        g.write32(sub + 28u, 0u);
        g.write16(sub + 32u, 0u);
        g.write16(sub + 34u, 0u);
        g.write32(obj + 1244u, 0u);
        g.write32(obj + 1248u, 0u);
        g.write32(obj + 1252u, 0u);
        g.write32(obj + 1256u, 0u);
        g.write32(obj + 1260u, 0u);
        g.write32(obj + 1264u, 0u);
        g.write8(obj + 1290u, 0u);
        g.write8(obj + 1291u, 0u);
        g.write8(obj + 1292u, 0u);
        g.cycles(17);
    }
    g.write32(self + modo_historia::tarea_tarjeta_memoria, u32(saved0));
    li(c, a0, g.read32(self + modo_historia::tarea_tarjeta_memoria));
    {
        const std::uint32_t t = metodo(c.r[a0].w[0], 56u, 100u);
        g.cycles(6);
        co_await g.invoke(t, 0x0034CE28u);
    }
    {
        const std::uint32_t obj = g.read32(self + modo_historia::tarea_tarjeta_memoria);
        li(c, a1, 1u);
        g.write16(obj + 1276u, 1u);
        g.write16(obj + 1274u, g.read16(obj + 1272u));
        c.r[v0].d[0] = g.read16(c.r[gp].w[0] - 29936u);
        g.write16(obj + 1272u, u16(c.r[v0].w[0]));
        g.write16(obj + 1278u, 0u);
        g.write16(obj + 1280u, 0u);
        g.write16(obj + 1286u, 0u);
    }
    li(c, v1, g.read32(self + modo_historia::tarea_tarjeta_memoria));
    li(c, v0, g.read32(self + modo_historia::ventana_texto));
    g.write32(c.r[v1].w[0] + 1252u, c.r[v0].w[0]);
    g.write8(c.r[v1].w[0] + 1290u, 1u);
    li(c, a1, g.read32(self + modo_historia::tarea_tarjeta_memoria));
    g.cycles(17);
    co_await g.invoke(fn::task_add_child_00137320, 0x0034CE6Cu, self64);
    li(c, v1, 5u);
    g.cycles(3);
    g.write16(self + modo_historia::paso, 5u);
    co_await g.loop(0x0034CC24u);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// --- scene_run_pad_input_state_machine_003971D0: ayudantes ---

// Suma 1 a la media palabra +0 de base (v1 queda con el resultado sin recortar).
void FUN_003971D0_suma_paso(Guest &g, std::uint32_t base) {
    Cpu &c = *g.c;
    li(c, v1, g.read16(base) + 1u);
    g.write16(base, u16(c.r[v1].w[0]));
}

// +96 += [0x00511710]; f0 y v1 quedan con 5.0. Devuelve true si el resultado paso de 5.0.
bool FUN_003971D0_suma_96(Guest &g, std::uint32_t base) {
    Cpu &c = *g.c;
    const std::uint32_t paso = g.read32(dato::paso_tiempo_combate);
    const std::uint32_t previo = g.read32(base + 96u);
    li(c, v1, f32(5.0f));
    const std::uint32_t nuevo = fp::ee::add(c.fcr31, previo, paso);
    c.f[0] = f32(5.0f);
    fpu_compare(c, fp::key(nuevo) <= fp::key(c.f[0]));
    g.cycles(10);
    g.write32(base + 96u, nuevo);
    return (c.fcr31 & kFpuCondition) == 0;
}

// Pone en 0 la media palabra +258 y en 20 la +0 del objeto a0 (a1 llega en 20).
void FUN_003971D0_reinicia(Guest &g) {
    Cpu &c = *g.c;
    g.write16(c.r[a0].w[0] + 258u, 0u);
    g.write16(c.r[a0].w[0], u16(c.r[a1].w[0]));
}

// Estados 30 y 50: 10 en +0 del objeto de base + miembro, 30 en +0 del de +68 y un paso mas.
void FUN_003971D0_abre(Guest &g, std::uint32_t base, std::uint32_t miembro) {
    Cpu &c = *g.c;
    li(c, v1, g.read32(base + miembro));
    li(c, a1, 10u);
    li(c, a0, 30u);
    g.write16(c.r[v1].w[0], 10u);
    li(c, v1, g.read32(base + 68u));
    g.write16(c.r[v1].w[0], 30u);
    FUN_003971D0_suma_paso(g, base);
    g.cycles(10);
}

// Estados 31 y 51: si +0 del objeto de base + miembro es 0 lo pone en 20, borra su byte marca y suma un paso.
// Cuenta los ciclos hasta el retorno.
void FUN_003971D0_espera_cero(Guest &g, std::uint32_t base, std::uint32_t miembro, std::uint32_t marca) {
    Cpu &c = *g.c;
    li(c, a0, g.read32(base + miembro));
    c.r[v1].d[0] = g.read16(c.r[a0].w[0]);
    g.cycles(4);
    if (c.r[v1].d[0] != 0) {
        g.cycles(5);
        return;
    }
    g.write16(c.r[a0].w[0], 20u);
    g.write8(c.r[a0].w[0] + marca, 0u);
    FUN_003971D0_suma_paso(g, base);
    g.cycles(13);
}

// Estado 21 con el byte +152 del objeto de +68 distinto de 0 (a1 = ese objeto): copia a +100 la media palabra +180
// del objeto que hay en su +144 y pone el paso segun ese numero. No cuenta los ciclos del retorno.
void FUN_003971D0_elige(Guest &g, std::uint32_t base) {
    Cpu &c = *g.c;
    auto &r = c.r;
    li(c, a0, g.read32(r[a1].w[0] + 144u));
    g.write16(base + 100u, g.read16(r[a0].w[0] + 180u));
    li(c, a1, g.read32(base + 68u));
    li(c, a0, g.read32(r[a1].w[0] + 144u));
    r[a0].d[0] = g.read16(r[a0].w[0] + 180u);
    g.cycles(9);
    if (r[a0].d[0] == 1) {
        li(c, v1, 50u);
        g.cycles(3);
        g.write16(base, 50u);
        return;
    }
    g.cycles(3);
    if (r[a0].d[0] == 2) {
        li(c, v1, 40u);
        g.cycles(3);
        g.write16(base, 40u);
        return;
    }
    g.cycles(2);
    if (r[a0].d[0] == 0) {
        li(c, v1, 30u);
        g.cycles(3);
        g.write16(base, 30u);
        return;
    }
    g.cycles(3);
    if (r[a0].d[0] == 3) {
        li(c, v1, 100u);
        g.cycles(3);
        g.write16(base, 100u);
        return;
    }
    g.write16(r[a1].w[0], 30u);
    FUN_003971D0_suma_paso(g, base);
    g.cycles(7);
}

// Estado 32 con el byte +156 del objeto de +76 distinto de 0 (a1 = ese objeto): segun su media palabra +158 pone en
// +112 del objeto de gp - 28600 la media palabra +160 (1) o -1 (2). Pone 40 en el de +68 y, si ese +112 no es -1, lleva a
// +188 del de +64, en float, la media palabra +8 de la entrada de 18 bytes de la tabla 0x0047F420.
void FUN_003971D0_elegido(Guest &g, std::uint32_t base) {
    Cpu &c = *g.c;
    auto &r = c.r;
    const std::uint32_t global = r[gp].w[0] - 28600u;
    r[a0].d[0] = g.read16(r[a1].w[0] + 158u);
    g.cycles(4);
    if (r[a0].d[0] == 3) {
        g.cycles(1);
    } else {
        g.cycles(3);
        if (r[a0].d[0] == 2) {
            g.write16(g.read32(global) + 112u, 0xFFFFu);
            g.cycles(4);
        } else {
            g.cycles(3);
            if (r[a0].d[0] == 1) {
                const std::uint16_t numero = g.read16(r[a1].w[0] + 160u);
                g.write16(g.read32(global) + 112u, numero);
                g.cycles(5);
            } else {
                g.cycles(2);
            }
        }
    }
    li(c, a0, g.read32(base + 68u));
    li(c, a1, 40u);
    li(c, v1, 0xFFFFFFFFu);
    g.write16(r[a0].w[0], 40u);
    li(c, a0, g.read32(global));
    r[a0].sd[0] = i16(g.read16(r[a0].w[0] + 112u));
    g.cycles(7);
    if (r[a0].sd[0] != -1) {
        r[a1].d[0] = r[a0].d[0] & 65535ull;
        li(c, a0, r[a1].w[0] * 18u);
        r[v1].d[0] = g.read16(dato::tabla_costos_entradas_historia + r[a0].w[0] + 8u);
        g.cycles(13);
        c.f[0] = fp::cvt_s_w(r[v1].w[0]);
        li(c, v1, g.read32(base + 64u));
        g.write32(r[v1].w[0] + 188u, c.f[0]);
        g.cycles(2);
    }
    FUN_003971D0_suma_paso(g, base);
    g.cycles(4);
}

// scene_run_pad_input_state_machine_003971D0: una vuelta segun la media palabra +0 de a0. Guarda la media palabra baja que devuelve pad_get_pressed_0013B180 (la usan
// los estados 21 y 22), llama a pad_get_held_0013B1E0 y despacha con una cadena de comparaciones; los estados crean, esperan o
// borran los objetos de +64 a +92 y ponen el estado siguiente.
Task scene_run_pad_input_state_machine_003971D0(Guest &g) {
    Cpu &c = *g.c;
    auto &r = c.r;
    const std::uint64_t s1_control_mapa_historia = g.arg(0);
    const std::uint32_t self = u32(s1_control_mapa_historia);
    const std::uint32_t global = r[gp].w[0] - 28600u;
    const auto metodo = [&](std::uint32_t obj, std::uint32_t tabla, std::uint32_t slot) {
        return g.read32(g.read32(obj + tabla) + slot);
    };
    g.cycles(6);
    co_await g.invoke(fn::get_pads_00135C90, 0x003971E8u);
    r[a0].d[0] = r[v0].d[0];
    li(c, a1, 0u);
    g.cycles(3);
    co_await g.invoke(fn::pad_get_pressed_0013B180, 0x003971F4u);
    std::uint64_t saved0 = r[v0].d[0] & 65535ull;
    g.cycles(2);
    co_await g.invoke(fn::get_pads_00135C90, 0x003971FCu);
    r[a0].d[0] = r[v0].d[0];
    li(c, a1, 0u);
    g.cycles(3);
    co_await g.invoke(fn::pad_get_held_0013B1E0, 0x00397208u);

    // Los estados en el orden en que se comparan; los de a1 dejan su numero en a1 y los otros en v1.
    struct Prueba { std::uint16_t estado; bool en_a1; };
    static constexpr Prueba kCadena[] = {
        {1001, false}, {1000, false}, {61, true}, {60, true}, {56, true}, {55, true}, {53, true}, {52, true}, {51, true}, {50, true},
        {102, true}, {101, true}, {100, false}, {43, false}, {42, false}, {41, false}, {40, true}, {33, false}, {32, false}, {31, false},
        {30, false}, {22, false}, {21, false}, {20, true}, {3, false}, {2, false}, {1, false}};
    const std::uint32_t estado = g.read16(self);
    r[a0].d[0] = estado;
    g.cycles(1);
    bool hallado = false;
    for (const Prueba &prueba : kCadena) {
        li(c, prueba.en_a1 ? a1 : v1, prueba.estado);
        g.cycles(3);
        if (estado == prueba.estado) {
            hallado = true;
            break;
        }
    }
    if (!hallado) {
        g.cycles(2);
        if (estado != 0) {
            g.cycles(8);
            co_return r[v0].d[0];
        }
    }

    switch (estado) {
    case 0: {
        g.cycles(2);
        co_await g.invoke(fn::operator_new_00100590, 0x00397368u, 160u);
        saved0 = r[v0].d[0];
        g.cycles(2);
        if (saved0 != 0) {
            const std::uint32_t obj = u32(saved0);
            g.cycles(3);
            co_await g.invoke(fn::task_construct_00136ED0, 0x00397CACu, saved0, 1536u);
            g.write32(obj + 56u, 0x004D0010u);
            li(c, v1, 0x004D0018u);
            g.write32(obj + 20u, 0x004D0018u);
            li(c, v0, dato::tv_menu_seleccion_sprites);
            g.cycles(11);
            g.write32(obj + 36u, dato::tv_menu_seleccion_sprites);
            co_await g.invoke(fn::color_animation_reset_00223550, 0x00397CD8u, obj + 64u);
            g.write32(obj + 144u, 0u);
            g.write32(obj + 148u, 0u);
            g.cycles(3);
            co_await g.loop(0x00397370u);
        }
        g.write32(self + control_mapa_historia::menu_sprites, u32(saved0));
        li(c, a1, g.read32(self + control_mapa_historia::menu_sprites));
        g.cycles(4);
        co_await g.invoke(fn::task_add_child_00137320, 0x00397380u, s1_control_mapa_historia);
        r[a1].d[0] = g.read16(self + control_mapa_historia::indice_escena);
        li(c, a0, g.read32(self + control_mapa_historia::menu_sprites));
        g.cycles(3);
        co_await g.invoke(fn::build_scene_00398790, 0x0039738Cu);
        li(c, a0, g.read32(self + control_mapa_historia::grupo_cargas));
        li(c, a1, 20u);
        li(c, a0, g.read32(r[a0].w[0]));
        FUN_003971D0_reinicia(g);
        li(c, a0, g.read32(self + control_mapa_historia::grupo_cargas));
        li(c, a0, g.read32(r[a0].w[0] + 4u));
        FUN_003971D0_reinicia(g);
        g.write32(self + control_mapa_historia::temporizador_espera, f32(5.0f));
        FUN_003971D0_suma_paso(g, self);
        g.cycles(14);
    }
        [[fallthrough]];
    case 1: {
        if (!FUN_003971D0_suma_96(g, self)) {
            g.cycles(5);
            co_return r[v0].d[0];
        }
        g.cycles(2);
        co_await g.invoke(fn::operator_new_00100590, 0x003973F4u, 208u);
        saved0 = r[v0].d[0];
        g.cycles(2);
        if (saved0 != 0) {
            const std::uint32_t obj = u32(saved0);
            g.cycles(3);
            co_await g.invoke(fn::task_construct_00136ED0, 0x00397CF0u, saved0, 1536u);
            g.write32(obj + 56u, 0x004D0060u);
            li(c, v1, 0x004D0068u);
            g.write32(obj + 20u, 0x004D0068u);
            li(c, v0, dato::tv_panel_mapa_historia);
            g.write32(obj + 36u, dato::tv_panel_mapa_historia);
            g.cycles(12);
            g.write32(obj + 60u, 0u);
            co_await g.invoke(fn::color_animation_reset_00223550, 0x00397D20u, obj + 80u);
            for (const std::uint32_t off : {164u, 168u, 172u, 176u, 180u, 184u}) g.write32(obj + off, 0u);
            g.cycles(7);
            co_await g.loop(0x003973FCu);
        }
        g.write32(self + control_mapa_historia::panel_mapa, u32(saved0));
        li(c, a1, g.read32(self + control_mapa_historia::panel_mapa));
        g.cycles(4);
        co_await g.invoke(fn::task_add_child_00137320, 0x0039740Cu, s1_control_mapa_historia);
        li(c, a0, g.read32(self + control_mapa_historia::panel_mapa));
        g.cycles(2);
        co_await g.invoke(fn::story_map_panel_init_003998F0, 0x00397414u);
        g.write32(self + control_mapa_historia::temporizador_espera, f32(5.0f));
        FUN_003971D0_suma_paso(g, self);
        g.cycles(5);
    }
        [[fallthrough]];
    case 2:
        if (!FUN_003971D0_suma_96(g, self)) {
            g.cycles(5);
            co_return r[v0].d[0];
        }
        li(c, v1, g.read32(self + control_mapa_historia::menu_sprites));
        g.write16(r[v1].w[0], 10u);
        g.write32(self + control_mapa_historia::temporizador_espera, 0u);
        FUN_003971D0_suma_paso(g, self);
        g.cycles(7);
        [[fallthrough]];
    case 3:
        li(c, a0, g.read32(self + control_mapa_historia::grupo_cargas));
        li(c, v1, g.read32(r[a0].w[0]));
        r[v1].d[0] = g.read16(r[v1].w[0]);
        g.cycles(5);
        if (r[v1].d[0] != 0) {
            g.cycles(5);
            co_return r[v0].d[0];
        }
        li(c, v1, g.read32(r[a0].w[0] + 4u));
        r[v1].d[0] = g.read16(r[v1].w[0]);
        g.cycles(4);
        if (r[v1].d[0] != 0) {
            g.cycles(5);
            co_return r[v0].d[0];
        }
        li(c, a0, g.read32(self + control_mapa_historia::panel_mapa));
        li(c, v1, 10u);
        r[a0].d[0] = g.read16(r[a0].w[0]);
        g.cycles(5);
        if (r[a0].d[0] != 10) {
            g.cycles(5);
            co_return r[v0].d[0];
        }
        li(c, v1, 20u);
        g.write16(self, 20u);
        g.cycles(9);
        co_return r[v0].d[0];

    case 20:
        li(c, a0, g.read32(self + control_mapa_historia::menu_sprites));
        r[v1].d[0] = g.read16(r[a0].w[0]);
        g.cycles(4);
        if (r[v1].d[0] != 0) {
            g.cycles(5);
            co_return r[v0].d[0];
        }
        g.write16(r[a0].w[0], 20u);
        g.write8(r[a0].w[0] + 152u, 0u);
        FUN_003971D0_suma_paso(g, self);
        g.cycles(5);
        [[fallthrough]];
    case 21:
        li(c, a1, g.read32(self + control_mapa_historia::menu_sprites));
        r[v1].d[0] = g.read8(r[a1].w[0] + 152u);
        g.cycles(4);
        if (r[v1].d[0] != 0) {
            FUN_003971D0_elige(g, self);
            co_await g.loop(0x00397C98u);
            g.cycles(6);
            co_return r[v0].d[0];
        }
        r[v1].d[0] = saved0 & 8ull;
        g.cycles(4);
        if (r[v1].d[0] == 0) {
            g.cycles(5);
            co_return r[v0].d[0];
        }
        li(c, a0, g.read32(r[a1].w[0] + 144u));
        li(c, v1, 60u);
        g.write8(r[a0].w[0] + 163u, 0u);
        g.write16(r[a1].w[0], 0u);
        g.write16(self, 60u);
        g.cycles(12);
        co_return r[v0].d[0];

    case 22:
        r[v1].d[0] = saved0 & 24576ull;
        g.cycles(4);
        if (r[v1].d[0] == 0) {
            g.cycles(5);
            co_return r[v0].d[0];
        }
        li(c, a0, g.read32(self + control_mapa_historia::menu_sprites));
        li(c, v1, 20u);
        g.write16(r[a0].w[0], 40u);
        g.write16(self, 20u);
        g.cycles(11);
        co_return r[v0].d[0];

    case 30:
        g.cycles(2);
        co_await g.invoke(fn::operator_new_00100590, 0x00397538u, 192u);
        saved0 = r[v0].d[0];
        g.cycles(2);
        if (saved0 != 0) {
            g.cycles(2);
            co_await g.invoke(fn::task_construct_color_003AABE0, 0x00397548u, saved0);
        }
        g.write32(self + 76u, u32(saved0));
        li(c, a0, g.read32(self + 76u));
        li(c, a1, 0u);
        g.cycles(4);
        co_await g.invoke(fn::story_slot_menu_build_003AA5E0, 0x00397558u);
        li(c, a1, g.read32(self + 76u));
        g.cycles(3);
        co_await g.invoke(fn::task_add_child_00137320, 0x00397564u, s1_control_mapa_historia);
        FUN_003971D0_abre(g, self, 76u);
        g.cycles(6);
        co_return r[v0].d[0];

    case 31:
        FUN_003971D0_espera_cero(g, self, 76u, 156u);
        co_return r[v0].d[0];

    case 32:
        li(c, a1, g.read32(self + 76u));
        r[v1].d[0] = g.read8(r[a1].w[0] + 156u);
        g.cycles(4);
        if (r[v1].d[0] == 0) {
            c.f[0] = g.read32(r[a1].w[0] + 176u);
            li(c, v1, g.read32(self + control_mapa_historia::panel_mapa));
            g.write32(r[v1].w[0] + 188u, c.f[0]);
            g.cycles(4);
            co_await g.loop(0x00397C98u);
            g.cycles(6);
            co_return r[v0].d[0];
        }
        FUN_003971D0_elegido(g, self);
        g.cycles(6);
        co_return r[v0].d[0];

    // Esperan el 4 en +48 del objeto de su miembro, lo borran por su tabla y ponen el estado 20 (0 el 43).
    case 33:
    case 43:
    case 53:
    case 56: {
        const std::uint32_t miembro = estado == 33 ? 76u : estado == 43 ? 80u : estado == 53 ? 84u : 92u;
        const std::uint32_t vuelta = estado == 33 ? 0x003976C8u : estado == 43 ? 0x00397840u : estado == 53 ? 0x00397AE0u : 0x00397B64u;
        li(c, a0, g.read32(self + miembro));
        li(c, v1, 4u);
        li(c, a1, g.read32(r[a0].w[0] + 48u));
        g.cycles(5);
        if (r[a1].d[0] != 4) {
            g.cycles(5);
            co_return r[v0].d[0];
        }
        g.cycles(2);
        if (r[a0].d[0] != 0) {
            const std::uint32_t t = metodo(r[a0].w[0], 56u, 44u);
            li(c, a1, 1u);
            g.cycles(4);
            co_await g.invoke(t, vuelta);
        }
        g.write32(self + miembro, 0u);
        if (estado == 43) {
            g.write16(self, 0u);
            g.cycles(9);
            co_return r[v0].d[0];
        }
        li(c, v1, 20u);
        g.write16(self, 20u);
        g.cycles(10);
        co_return r[v0].d[0];
    }

    case 40:
        li(c, a0, g.read32(g.read32(global) + 68u));
        li(c, a1, 1u);
        g.cycles(4);
        co_await g.invoke(fn::child_table_272_byte_entry_address_00379B20, 0x003976E8u);
        g.write16(r[v0].w[0], 50u);
        li(c, a0, g.read32(g.read32(global) + 68u));
        li(c, a1, 0u);
        g.cycles(6);
        co_await g.invoke(fn::child_table_272_byte_entry_address_00379B20, 0x00397700u);
        g.write16(r[v0].w[0], 50u);
        g.write16(g.read32(self + control_mapa_historia::panel_mapa), 20u);
        g.write16(g.read32(self + control_mapa_historia::menu_sprites), 1000u);
        g.write16(self, u16(g.read16(self) + 1u));
        g.cycles(11);
        [[fallthrough]];
    case 41:
        li(c, a0, g.read32(g.read32(global) + 68u));
        li(c, a1, 1u);
        g.cycles(4);
        co_await g.invoke(fn::child_table_272_byte_entry_address_00379B20, 0x0039773Cu);
        r[v1].d[0] = g.read16(r[v0].w[0]);
        g.cycles(3);
        if (r[v1].d[0] != 0) {
            g.cycles(5);
            co_return r[v0].d[0];
        }
        li(c, a0, g.read32(g.read32(global) + 68u));
        li(c, a1, 0u);
        g.cycles(4);
        co_await g.invoke(fn::child_table_272_byte_entry_address_00379B20, 0x00397758u);
        r[v1].d[0] = g.read16(r[v0].w[0]);
        g.cycles(3);
        if (r[v1].d[0] != 0) {
            g.cycles(5);
            co_return r[v0].d[0];
        }
        [[fallthrough]];
    // Espera el 4 en +48 de los objetos de +64 y +68 y los borra; 41 suma un paso y 102 pasa a 1000.
    case 102: {
        li(c, a0, g.read32(self + control_mapa_historia::panel_mapa));
        li(c, a1, 4u);
        li(c, v1, g.read32(r[a0].w[0] + 48u));
        g.cycles(5);
        if (r[v1].d[0] != 4) {
            g.cycles(5);
            co_return r[v0].d[0];
        }
        li(c, v1, g.read32(self + control_mapa_historia::menu_sprites));
        li(c, v1, g.read32(r[v1].w[0] + 48u));
        g.cycles(4);
        if (r[v1].d[0] != 4) {
            g.cycles(5);
            co_return r[v0].d[0];
        }
        g.cycles(2);
        if (r[a0].d[0] != 0) {
            const std::uint32_t t = metodo(r[a0].w[0], 56u, 44u);
            li(c, a1, 1u);
            g.cycles(4);
            co_await g.invoke(t, estado == 102 ? 0x003979B4u : 0x003977A0u);
        }
        g.write32(self + control_mapa_historia::panel_mapa, 0u);
        li(c, a0, g.read32(self + control_mapa_historia::menu_sprites));
        g.cycles(4);
        if (r[a0].d[0] != 0) {
            const std::uint32_t t = metodo(r[a0].w[0], 56u, 44u);
            li(c, a1, 1u);
            g.cycles(4);
            co_await g.invoke(t, estado == 102 ? 0x003979D4u : 0x003977C0u);
        }
        g.write32(self + control_mapa_historia::menu_sprites, 0u);
        if (estado == 102) {
            li(c, v1, 1000u);
            g.write16(self, 1000u);
            g.cycles(10);
            co_return r[v0].d[0];
        }
        FUN_003971D0_suma_paso(g, self);
        g.cycles(11);
        co_return r[v0].d[0];
    }

    case 42:
    case 60: {
        const bool es42 = estado == 42;
        const std::uint32_t miembro = es42 ? 80u : 88u;
        g.cycles(2);
        co_await g.invoke(fn::operator_new_00100590, es42 ? 0x003977DCu : 0x00397B7Cu, es42 ? 116u : 92u);
        saved0 = r[v0].d[0];
        g.cycles(2);
        if (saved0 != 0) {
            g.cycles(2);
            co_await g.invoke(es42 ? 0x003AD120u : 0x003B8CA0u, es42 ? 0x003977ECu : 0x00397B8Cu, saved0);
        }
        g.write32(self + miembro, u32(saved0));
        li(c, a0, g.read32(self + miembro));
        g.cycles(3);
        co_await g.invoke(es42 ? 0x003ACF50u : 0x003B8A20u, es42 ? 0x003977F8u : 0x00397B98u);
        li(c, a1, g.read32(self + miembro));
        g.cycles(3);
        co_await g.invoke(fn::task_add_child_00137320, es42 ? 0x00397804u : 0x00397BA4u, s1_control_mapa_historia);
        FUN_003971D0_suma_paso(g, self);
        g.cycles(10);
        co_return r[v0].d[0];
    }

    case 50: {
        li(c, v1, g.read32(global));
        li(c, t1, 0u);
        li(c, t0, 0u);
        li(c, a0, 1u);
        li(c, a3, r[v1].w[0] + 84u);
        g.cycles(5);
        // Cuenta en t1 los bits en 1 de los 20 que empiezan en +134 del objeto de gp - 28600.
        for (;;) {
            r[a2].d[0] = r[t0].d[0] & 65535ull;
            r[a1].d[0] = g.read8(r[a3].w[0] + (r[a2].w[0] >> 3) + 50u);
            r[v1].d[0] = r[a1].d[0] >> (r[a2].w[0] & 7u) & 1ull;
            g.cycles(11);
            if (r[v1].d[0] != 0) {
                li(c, t1, r[t1].w[0] + 1u);
                g.cycles(1);
            }
            li(c, t0, r[t0].w[0] + 1u);
            r[v1].d[0] = r[t0].d[0] < 20 ? 1 : 0;
            g.cycles(4);
            if (r[v1].d[0] == 0) break;
            co_await g.loop(0x003979F8u);
        }
        g.cycles(2);
        if (r[t1].d[0] == 0) {
            li(c, v1, g.read16(self) + 5u);
            g.write16(self, u16(r[v1].w[0]));
            g.cycles(10);
            co_return r[v0].d[0];
        }
        g.cycles(2);
        co_await g.invoke(fn::operator_new_00100590, 0x00397DE8u, 176u);
        saved0 = r[v0].d[0];
        g.cycles(2);
        if (saved0 != 0) {
            g.cycles(2);
            co_await g.invoke(fn::task_construct_color_003B3C00, 0x00397DF8u, saved0);
        }
        g.write32(self + 84u, u32(saved0));
        li(c, a0, g.read32(self + 84u));
        li(c, a1, 0u);
        g.cycles(4);
        co_await g.invoke(fn::story_unlocked_menu_003B35F0, 0x00397E08u);
        li(c, a1, g.read32(self + 84u));
        g.cycles(3);
        co_await g.invoke(fn::task_add_child_00137320, 0x00397E14u, s1_control_mapa_historia);
        FUN_003971D0_abre(g, self, 84u);
        co_await g.loop(0x00397C98u);
        g.cycles(6);
        co_return r[v0].d[0];
    }

    case 51:
        FUN_003971D0_espera_cero(g, self, 84u, 160u);
        co_return r[v0].d[0];

    case 52:
        li(c, v1, g.read32(self + 84u));
        r[v1].d[0] = g.read8(r[v1].w[0] + 160u);
        g.cycles(4);
        if (r[v1].d[0] == 0) {
            g.cycles(5);
            co_return r[v0].d[0];
        }
        g.write16(g.read32(self + control_mapa_historia::menu_sprites), 40u);
        FUN_003971D0_suma_paso(g, self);
        g.cycles(13);
        co_return r[v0].d[0];

    case 55:
        g.cycles(2);
        co_await g.invoke(fn::operator_new_00100590, 0x00397AF8u, 108u);
        saved0 = r[v0].d[0];
        g.cycles(2);
        if (saved0 != 0) {
            g.cycles(2);
            co_await g.invoke(fn::task_construct_request_0038A150, 0x00397B08u, saved0);
        }
        g.write32(self + 92u, u32(saved0));
        li(c, a0, g.read32(self + 92u));
        li(c, a1, 81u);
        li(c, a2, 1u);
        g.cycles(5);
        co_await g.invoke(fn::create_unit_00389ED0, 0x00397B1Cu);
        li(c, a1, g.read32(self + 92u));
        g.cycles(3);
        co_await g.invoke(fn::task_add_child_00137320, 0x00397B28u, s1_control_mapa_historia);
        FUN_003971D0_suma_paso(g, self);
        g.cycles(10);
        co_return r[v0].d[0];

    case 61: {
        li(c, a0, g.read32(self + control_mapa_historia::menu_guardar));
        li(c, v1, 4u);
        li(c, a1, g.read32(r[a0].w[0] + 48u));
        g.cycles(5);
        if (r[a1].d[0] != 4) {
            g.cycles(5);
            co_return r[v0].d[0];
        }
        saved0 = g.read16(r[a0].w[0] + 86u);
        g.cycles(2);
        if (r[a0].d[0] != 0) {
            const std::uint32_t t = metodo(r[a0].w[0], 56u, 44u);
            li(c, a1, 1u);
            g.cycles(4);
            co_await g.invoke(t, 0x00397BE0u);
            g.cycles(2);
        } else {
            g.cycles(1);
        }
        r[a0].d[0] = saved0;
        li(c, v1, 2u);
        g.cycles(3);
        g.write32(self + control_mapa_historia::menu_guardar, 0u);
        if (saved0 == 2) {
            co_await g.loop(0x00397C18u);
            li(c, v1, 20u);
            g.write16(self, 20u);
            g.cycles(9);
            co_return r[v0].d[0];
        }
        li(c, v1, 1u);
        g.cycles(3);
        if (saved0 == 1) {
            co_await g.loop(0x00397C04u);
            g.write16(self, 1000u);
            g.write8(self + control_mapa_historia::bandera_salida, 1u);
            g.cycles(11);
            co_return r[v0].d[0];
        }
        g.cycles(2);
        if (saved0 == 0) {
            co_await g.loop(0x00397BE8u);
            g.write16(self, 1000u);
            g.write16(self + control_mapa_historia::codigo_salida, 2u);
            g.write8(self + control_mapa_historia::bandera_salida, 1u);
            g.cycles(13);
            co_return r[v0].d[0];
        }
        g.cycles(2);
        co_await g.loop(0x00397C98u);
        g.cycles(6);
        co_return r[v0].d[0];
    }

    case 100: {
        g.cycles(2);
        co_await g.invoke(fn::operator_new_00100590, 0x00397854u, 96u);
        saved0 = r[v0].d[0];
        g.cycles(2);
        if (saved0 != 0) {
            g.cycles(2);
            co_await g.invoke(fn::task_construct_tables_003900A0, 0x00397864u, saved0);
        }
        g.write32(self + control_mapa_historia::ventana_confirmar_salida, u32(saved0));
        li(c, a1, g.read32(self + control_mapa_historia::ventana_confirmar_salida));
        g.cycles(4);
        co_await g.invoke(fn::task_add_child_00137320, 0x00397874u, s1_control_mapa_historia);
        const std::uint32_t objeto = g.read32(g.read32(global) + 68u);
        g.cycles(4);
        co_await g.invoke(fn::resource_entry_address_00379B50, 0x00397884u, objeto);
        saved0 = r[v0].d[0];
        g.cycles(3);
        co_await g.invoke(fn::get_child_60_word_144_00379B40, 0x00397890u, objeto);
        li(c, a0, g.read32(self + control_mapa_historia::ventana_confirmar_salida));
        r[a1].d[0] = saved0;
        r[a2].d[0] = r[v0].d[0];
        li(c, a3, 0u);
        li(c, t0, 1u);
        g.cycles(6);
        co_await g.invoke(fn::dialogue_text_window_create_from_table_0038FE20, 0x003978A8u);
        li(c, a0, g.read32(self + control_mapa_historia::ventana_confirmar_salida));
        li(c, a1, 2u);
        li(c, a2, 0u);
        g.cycles(4);
        co_await g.invoke(fn::text_buffer_reset_17_words_set_fields_0038FF30, 0x003978B8u);
        li(c, a0, g.read32(self + control_mapa_historia::ventana_confirmar_salida));
        li(c, a1, 86u);
        g.cycles(3);
        co_await g.invoke(fn::set_halfword_at_84_0038FE10, 0x003978C4u);
        li(c, a0, g.read32(self + control_mapa_historia::ventana_confirmar_salida));
        li(c, a1, 0u);
        li(c, a2, 88u);
        g.cycles(4);
        co_await g.invoke(fn::set_pointer_table_entry_from_half_table_0038FDD0, 0x003978D4u);
        li(c, a0, g.read32(self + control_mapa_historia::ventana_confirmar_salida));
        li(c, a1, 1u);
        li(c, a2, 89u);
        g.cycles(4);
        co_await g.invoke(fn::set_pointer_table_entry_from_half_table_0038FDD0, 0x003978E4u);
        li(c, a0, g.read32(self + control_mapa_historia::ventana_confirmar_salida));
        g.cycles(2);
        co_await g.invoke(fn::set_halfword_at_0_to_10_0038FDC0, 0x003978ECu);
        FUN_003971D0_suma_paso(g, self);
        g.cycles(10);
        co_return r[v0].d[0];
    }

    case 101:
        li(c, a2, g.read32(self + control_mapa_historia::ventana_confirmar_salida));
        li(c, a1, g.read32(r[a2].w[0] + 48u));
        g.cycles(5);
        if (r[a1].d[0] != 4) {
            g.cycles(5);
            co_return r[v0].d[0];
        }
        r[a0].d[0] = g.read16(r[a2].w[0] + 88u);
        g.cycles(3);
        if (r[a0].d[0] == 0) {
            li(c, a2, 1u);
            g.write8(self + control_mapa_historia::bandera_salida, 1u);
            g.write16(g.read32(self + control_mapa_historia::panel_mapa), 20u);
            g.write16(g.read32(self + control_mapa_historia::menu_sprites), 1000u);
            g.write16(self + control_mapa_historia::codigo_salida, 1u);
            FUN_003971D0_suma_paso(g, self);
            g.cycles(12);
        } else {
            li(c, v1, 20u);
            g.write16(self, 20u);
            g.cycles(2);
        }
        li(c, a0, g.read32(self + control_mapa_historia::ventana_confirmar_salida));
        g.cycles(3);
        if (r[a0].d[0] != 0) {
            const std::uint32_t t = metodo(r[a0].w[0], 56u, 44u);
            li(c, a1, 1u);
            g.cycles(4);
            co_await g.invoke(t, 0x00397970u);
        }
        g.write32(self + control_mapa_historia::ventana_confirmar_salida, 0u);
        g.cycles(8);
        co_return r[v0].d[0];

    case 1000: {
        const std::uint32_t primero = g.read32(self + control_mapa_historia::panel_mapa);
        g.cycles(3);
        if (primero != 0) {
            g.write16(primero, 1000u);
            g.cycles(1);
        }
        const std::uint32_t segundo = g.read32(self + control_mapa_historia::menu_sprites);
        g.cycles(3);
        if (segundo != 0) {
            g.write16(segundo, 1000u);
            g.cycles(2);
        }
        FUN_003971D0_suma_paso(g, self);
        g.cycles(10);
        co_return r[v0].d[0];
    }

    default:  // 1001
        for (const std::uint32_t miembro : {64u, 68u}) {
            li(c, v1, g.read32(self + miembro));
            g.cycles(3);
            if (r[v1].d[0] == 0) continue;
            const std::uint32_t valor = g.read32(r[v1].w[0] + 48u);
            li(c, v1, 4u);
            g.cycles(4);
            if (valor != 4) {
                g.cycles(5);
                co_return r[v0].d[0];
            }
        }
        g.cycles(2);
        co_await g.invoke(fn::call_136980_if_set_then_136cf0_00136940, 0x00397C98u, s1_control_mapa_historia);
        g.cycles(6);
        co_return r[v0].d[0];
    }
}

// --- scene_story_map_update_state_machine_0038CD90: ayudantes ---

// Suma 1 a la media palabra +0 de base (v0 queda con el resultado sin recortar).
void FUN_0038CD90_suma_paso(Guest &g, std::uint32_t base) {
    Cpu &c = *g.c;
    li(c, v0, g.read16(base) + 1u);
    g.write16(base, u16(c.r[v0].w[0]));
}

// Resta [0x00511710] al decimal de direccion y compara: true si el resultado quedo mayor que 0 (f0 queda en 0).
bool FUN_0038CD90_resta(Guest &g, std::uint32_t direccion) {
    Cpu &c = *g.c;
    const std::uint32_t previo = g.read32(direccion);
    const std::uint32_t nuevo = fp::ee::sub(c.fcr31, previo, g.read32(dato::paso_tiempo_combate));
    c.f[0] = 0u;
    fpu_compare(c, fp::key(nuevo) <= fp::key(c.f[0]));
    g.write32(direccion, nuevo);
    return (c.fcr31 & kFpuCondition) == 0;
}

// Copia el decimal +92 de base a +64 del elemento i (112 bytes) de la lista de +88 (f0 queda con el). Devuelve el elemento.
std::uint32_t FUN_0038CD90_pone_64(Guest &g, std::uint32_t base, std::int32_t i) {
    Cpu &c = *g.c;
    const std::uint32_t lista = g.read32(base + 88u);
    c.f[0] = g.read32(base + 92u);
    const std::uint32_t elemento = lista + u32(i) * 112u;
    g.write32(elemento + 64u, c.f[0]);
    return elemento;
}

// Estado 20 con memoria nueva: tres tablas en +56, +20 y +36 del objeto y 0 en +60.
void FUN_0038CD90_tablas(Guest &g, std::uint32_t obj) {
    g.write32(obj + 56u, 0x004CFAF0u);
    g.write32(obj + 20u, 0x004CFAF8u);
    g.write32(obj + 36u, dato::tv_tarea_arreglo_elementos);
    g.write32(obj + 60u, 0u);
    g.cycles(10);
}

// Estado 24: +92 += 0.01 * [0x00511710], con el acumulador. Devuelve true si el resultado paso de 1.0 (f0 queda en 1.0).
bool FUN_0038CD90_sube_92(Guest &g, std::uint32_t base) {
    Cpu &c = *g.c;
    const std::uint32_t previo = g.read32(base + 92u);
    const std::uint32_t paso = g.read32(dato::paso_tiempo_combate);
    c.f[0] = f32(1.0f);
    c.facc = fp::ee::add(c.fcr31, 0u, previo);
    const std::uint32_t nuevo = fp::ee::madd(c.fcr31, c.facc, 0x3C23D70Au, paso);
    fpu_compare(c, fp::key(nuevo) <= fp::key(c.f[0]));
    g.cycles(15);
    g.write32(base + 92u, nuevo);
    return (c.fcr31 & kFpuCondition) == 0;
}

// Estado 101: +92 -= 0.02 * [0x00511710], con el acumulador. Devuelve true si el resultado es menor que 0 (f0 queda en 0).
bool FUN_0038CD90_baja_92(Guest &g, std::uint32_t base) {
    Cpu &c = *g.c;
    const std::uint32_t previo = g.read32(base + 92u);
    const std::uint32_t paso = g.read32(dato::paso_tiempo_combate);
    c.f[0] = 0u;
    c.facc = fp::ee::add(c.fcr31, 0u, previo);
    const std::uint32_t nuevo = fp::ee::msub(c.fcr31, c.facc, 0x3CA3D70Au, paso);
    fpu_compare(c, fp::key(nuevo) < fp::key(c.f[0]));
    g.cycles(12);
    g.write32(base + 92u, nuevo);
    return (c.fcr31 & kFpuCondition) != 0;
}

// Estado 200 despues de FUN_0025D790: la media palabra con signo +98 sube 1 (y vuelve a 0 al llegar a la +354) si adelante
// es true; si no, baja 1 (y pasa a la +354 menos 1 al quedar negativa).
void FUN_0038CD90_gira_98(Guest &g, std::uint32_t base, bool adelante) {
    const auto con_signo = [&] { return i32(i16(g.read16(base + 98u))); };
    if (adelante) {
        g.write16(base + 98u, u16(con_signo() + 1));
        const std::int32_t actual = con_signo();
        const std::int32_t cantidad = i32(g.read16(base + 354u));
        g.cycles(8);
        if (actual >= cantidad) {
            g.cycles(2);
            g.write16(base + 98u, 0u);
        }
        return;
    }
    g.write16(base + 98u, u16(con_signo() - 1));
    g.cycles(6);
    if (con_signo() < 0) {
        g.write16(base + 98u, u16(g.read16(base + 354u) - 1u));
        g.cycles(3);
    }
}

// Estado 200: 2 pi dividido por la media palabra +354 va, pasando por el marco, a +128 de base con ceros en +132 y +136;
// en el marco quedan (0, 0, 0, 1) en +96 y la copia en +112. Cuenta los ciclos hasta la llamada siguiente.
void FUN_0038CD90_paso_angulo(Guest &g, std::uint32_t base) {
    Cpu &c = *g.c;
    const std::uint32_t marco = c.r[sp].w[0];
    const std::uint32_t cantidad = fp::cvt_s_w(g.read16(base + 354u));
    g.cycles(6);
    g.write32(marco + 132u, 0u);
    g.write32(marco + 136u, 0u);
    g.write32(marco + 140u, f32(1.0f));
    c.f[0] = fp::ee::div(c.fcr31, 0x40C90FDBu, cantidad);
    g.write32(marco + 112u, 0u);
    g.write32(marco + 116u, 0u);
    g.write32(marco + 120u, 0u);
    g.write32(marco + 124u, f32(1.0f));
    g.write32(marco + 128u, c.f[0]);
    g.copy128(marco + 128u, marco + 112u, v0);
    c.f[0] = g.read32(marco + 112u);
    const std::uint32_t segundo = g.read32(marco + 116u);
    const std::uint32_t tercero = g.read32(marco + 120u);
    g.write32(base + 128u, c.f[0]);
    g.write32(base + 132u, segundo);
    g.write32(base + 136u, tercero);
    g.write32(marco + 108u, f32(1.0f));
    g.write32(marco + 96u, 0u);
    g.write32(marco + 100u, 0u);
    g.cycles(27);
    g.write32(marco + 104u, 0u);
}

// Estado 201: f12 = (i - media palabra con signo +98) * 2 pi / a0, menos el decimal +128 si resta es true o mas el (con el
// acumulador) si es false. Devuelve 1 si f12 es mayor que pi, -1 si es menor que -pi y 0 si no.
int FUN_0038CD90_angulo(Guest &g, std::uint32_t base, std::int32_t i, bool resta) {
    Cpu &c = *g.c;
    const std::int32_t elegido = i16(g.read16(base + 98u));
    const std::uint32_t lugar = fp::cvt_s_w(u32(i - elegido));
    c.f[0] = fp::cvt_s_w(c.r[a0].w[0]);
    g.cycles(11);
    const std::uint32_t paso = fp::ee::div(c.fcr31, 0x40C90FDBu, c.f[0]);
    if (resta) {
        const std::uint32_t producto = fp::ee::mul(c.fcr31, lugar, paso);
        c.f[0] = g.read32(base + 128u);
        c.f[12] = fp::ee::sub(c.fcr31, producto, c.f[0]);
        g.cycles(13);
    } else {
        c.f[0] = 0u;
        c.facc = fp::ee::add(c.fcr31, c.f[0], g.read32(base + 128u));
        c.f[12] = fp::ee::madd(c.fcr31, c.facc, lugar, paso);
        g.cycles(14);
    }
    fpu_compare(c, fp::key(c.f[12]) <= fp::key(0x40490FDBu));
    if ((c.fcr31 & kFpuCondition) == 0) return 1;
    c.f[0] = f32(-3.1415927f);
    fpu_compare(c, fp::key(c.f[12]) < fp::key(c.f[0]));
    g.cycles(7);
    return (c.fcr31 & kFpuCondition) != 0 ? -1 : 0;
}

// scene_story_map_update_state_machine_0038CD90: una vuelta segun la media palabra +0 de a0, con una cadena de comparaciones; los estados crean, mueven o
// terminan los objetos de +88 (la media palabra +354 dice cuantos), los dos de +204, el de +192 y el de +304. Todos
// los estados terminan llamando a story_map_selection_sprites_animate_0038D850 con a0; devuelve lo que deja esa llamada en v0.
Task scene_story_map_update_state_machine_0038CD90(Guest &g) {
    Cpu &c = *g.c;
    auto &r = c.r;
    const std::uint64_t s0_escena_mapa_historia = g.arg(0);
    const std::uint32_t self = u32(s0_escena_mapa_historia);
    const auto metodo = [&](std::uint32_t obj, std::uint32_t tabla, std::uint32_t slot) {
        return g.read32(g.read32(obj + tabla) + slot);
    };
    const auto cantidad = [&] { return i32(g.read16(self + escena_mapa_historia::cantidad_sprites)); };

    // Los estados en el orden en que se comparan.
    static constexpr std::uint16_t kCadena[] = {1001, 1000, 102, 101, 100, 201, 200, 25, 24, 23, 22, 21, 20, 1};
    const std::uint32_t estado = g.read16(self);
    g.cycles(9);
    bool hallado = false;
    for (const std::uint16_t prueba : kCadena) {
        li(c, v0, prueba);
        g.cycles(3);
        if (estado == prueba) {
            hallado = true;
            break;
        }
    }
    if (!hallado) g.cycles(estado != 0 ? 3 : 2);

    switch (estado) {
    case 0: {
        const std::uint32_t crear = metodo(self, 76u, 12u);
        g.cycles(5);
        co_await g.invoke(crear, 0x0038CE80u, self + escena_mapa_historia::peticion_archivo, 6476u);
        const std::uint32_t tamano = metodo(self, 76u, 32u);
        g.cycles(4);
        co_await g.invoke(tamano, 0x0038CE90u, self + escena_mapa_historia::peticion_archivo);
        g.cycles(2);
        co_await g.invoke(fn::operator_new_array_00100480, 0x0038CE98u, r[v0].d[0]);
        g.write32(self + escena_mapa_historia::memoria_archivo, r[v0].w[0]);
        const std::uint32_t tabla = g.read32(self + escena_mapa_historia::tabla_virtual_peticion);
        const std::uint32_t memoria = g.read32(self + escena_mapa_historia::memoria_archivo);
        const std::uint32_t leer = g.read32(tabla + 20u);
        g.cycles(8);
        co_await g.invoke(leer, 0x0038CEB8u, self + escena_mapa_historia::peticion_archivo, memoria, 0u, 0u);
        FUN_0038CD90_suma_paso(g, self);
        g.cycles(4);
        break;
    }

    case 1: {
        const std::uint32_t espera = metodo(self, 76u, 24u);
        g.cycles(4);
        co_await g.invoke(espera, 0x0038CED8u, self + escena_mapa_historia::peticion_archivo);
        g.cycles(2);
        if (r[v0].d[0] != 0) break;
        const std::uint32_t cierra = metodo(self, 76u, 28u);
        g.cycles(4);
        co_await g.invoke(cierra, 0x0038CEF0u, self + escena_mapa_historia::peticion_archivo);
        g.cycles(2);
        co_await g.invoke(fn::relocate_entry_table_offsets_to_pointers_0025D510, 0x0038CEF8u, g.read32(self + escena_mapa_historia::memoria_archivo));
        g.cycles(2);
        co_await g.invoke(fn::operator_new_00100590, 0x0038CF00u, 104u);
        const std::uint64_t nuevo = r[v0].d[0];
        g.cycles(2);
        if (nuevo != 0) {
            g.cycles(3);
            co_await g.invoke(fn::construct_0025E240, 0x0038CF14u, nuevo, 1u);
        }
        g.write32(self + escena_mapa_historia::ventana, u32(nuevo));
        g.cycles(3);
        co_await g.invoke(fn::clear_fields_32_34_and_first_target_0025E010, 0x0038CF20u, g.read32(self + escena_mapa_historia::ventana));
        const std::uint32_t en_196 = g.read32(self + 196u);
        g.cycles(3);
        co_await g.invoke(fn::set_word_at_8_0025D9E0, 0x0038CF2Cu, g.read32(self + escena_mapa_historia::ventana), en_196);
        const std::uint32_t en_80 = g.read32(self + escena_mapa_historia::memoria_archivo);
        g.cycles(3);
        co_await g.invoke(fn::menu_create_typed_node_coroutine_0025DD90, 0x0038CF38u, g.read32(self + escena_mapa_historia::ventana), en_80);
        g.cycles(2);
        co_await g.invoke(fn::menu_init_node_list_entries_0025DAF0, 0x0038CF40u, g.read32(self + escena_mapa_historia::ventana));
        li(c, v0, 10u);
        g.cycles(3);
        g.write16(self, 10u);
        break;
    }

    case 20: {
        g.cycles(2);
        co_await g.invoke(fn::operator_new_00100590, 0x0038CF54u, 76u);
        const std::uint64_t nuevo = r[v0].d[0];
        g.cycles(2);
        if (nuevo != 0) {
            g.cycles(3);
            co_await g.invoke(fn::task_construct_00136ED0, 0x0038CF68u, nuevo, 1536u);
            FUN_0038CD90_tablas(g, u32(nuevo));
        }
        g.write32(self + escena_mapa_historia::tarea_anillo, u32(nuevo));
        const std::uint32_t cuantos = g.read16(self + escena_mapa_historia::cantidad_sprites);
        g.write16(g.read32(self + escena_mapa_historia::tarea_anillo) + 64u, cuantos);
        const std::uint32_t hijo = g.read32(self + escena_mapa_historia::tarea_anillo);
        g.cycles(7);
        co_await g.invoke(fn::task_add_child_00137320, 0x0038CFACu, s0_escena_mapa_historia, hijo);
        g.write32(self + 356u, f32(170.0f));  // 170.0
        g.write32(self + 360u, f32(60.0f));  // 60.0
        FUN_0038CD90_suma_paso(g, self);
        g.cycles(8);
        break;
    }

    case 21: {
        FUN_0038CD90_resta(g, self + 356u);
        const bool falta = FUN_0038CD90_resta(g, self + 360u);
        g.cycles(13);
        if (falta) break;
        std::uint32_t hijo = g.read32(self + escena_mapa_historia::ventana);
        g.cycles(3);
        if (hijo != 0) {
            hijo = g.read32(hijo);
            g.cycles(1);
        }
        g.cycles(2);
        co_await g.invoke(fn::task_add_child_00137320, 0x0038D018u, s0_escena_mapa_historia, hijo);
        FUN_0038CD90_suma_paso(g, self);
        g.cycles(4);
        break;
    }

    case 22: {
        const bool falta = FUN_0038CD90_resta(g, self + 356u);
        g.cycles(9);
        if (falta) break;
        FUN_0038CD90_suma_paso(g, self);
        g.cycles(4);
        break;
    }

    case 23: {
        g.cycles(4);
        std::uint32_t previo;
        if (cantidad() > 0) {
            g.cycles(1);
            for (std::int32_t i = 0;;) {
                const std::uint32_t obj = FUN_0038CD90_pone_64(g, self, i);
                const std::uint32_t aplica = metodo(obj, 16u, 36u);
                g.cycles(8);
                co_await g.invoke(aplica, 0x0038D6B0u, obj);
                const std::uint32_t global = g.read32(r[gp].w[0] - 28600u);
                const std::uint32_t tabla = g.read32(obj + 16u);
                const std::uint32_t en_68 = g.read32(global + 68u);
                const std::uint32_t siguiente = g.read32(tabla + 40u);
                const std::uint32_t valor = g.read32(en_68 + 68u);
                g.cycles(7);
                co_await g.invoke(siguiente, 0x0038D6CCu, obj, valor);
                ++i;
                g.cycles(5);
                if (i >= cantidad()) break;
                co_await g.loop(0x0038D690u);
            }
            g.cycles(2);
            previo = g.read16(self);
            co_await g.loop(0x0038D070u);
        } else {
            previo = g.read16(self);
            g.cycles(1);
        }
        li(c, v0, previo + 1u);
        g.cycles(3);
        g.write16(self, u16(r[v0].w[0]));
        break;
    }

    case 24:
    case 101: {
        const bool sube = estado == 24;
        if (sube) {
            if (FUN_0038CD90_sube_92(g, self)) {
                g.write32(self + escena_mapa_historia::progreso_espera, 0u);
                g.write16(self + escena_mapa_historia::fase_animacion, fase_selector::selector_oculto);
                g.cycles(7);
                co_await g.invoke(fn::menu_children_call_method_160_by_index_0025D790, 0x0038D704u, g.read32(self + escena_mapa_historia::ventana), 14u, 2u);
                g.write8(self + escena_mapa_historia::ventana_lanzada, 1u);
                g.write32(self + escena_mapa_historia::progreso_fundido, f32(1.0f));
                FUN_0038CD90_suma_paso(g, self);
                g.cycles(8);
                co_await g.loop(0x0038D0B8u);
            }
        } else if (FUN_0038CD90_baja_92(g, self)) {
            g.write32(self + escena_mapa_historia::progreso_fundido, 0u);
            FUN_0038CD90_suma_paso(g, self);
            g.cycles(5);
            co_await g.loop(0x0038D500u);
        }
        g.cycles(4);
        if (cantidad() == 0) break;
        g.cycles(1);
        for (std::int32_t i = 0;;) {
            const std::uint32_t obj = FUN_0038CD90_pone_64(g, self, i);
            const std::uint32_t aplica = metodo(obj, 16u, 36u);
            g.cycles(8);
            co_await g.invoke(aplica, sube ? 0x0038D0ECu : 0x0038D534u, obj);
            ++i;
            g.cycles(5);
            if (i >= cantidad()) break;
            co_await g.loop(sube ? 0x0038D0CCu : 0x0038D514u);
        }
        g.cycles(2);
        break;
    }

    case 25: {
        li(c, a0, g.read32(self + escena_mapa_historia::tarea_anillo));
        const std::uint32_t valor = g.read32(r[a0].w[0] + 48u);
        g.cycles(5);
        if (valor != 4) break;
        g.cycles(2);
        if (r[a0].d[0] != 0) {
            const std::uint32_t obj = r[a0].w[0];
            const std::uint32_t borra = metodo(obj, 56u, 44u);
            g.cycles(4);
            co_await g.invoke(borra, 0x0038D134u, obj, 1u);
        }
        g.write32(self + escena_mapa_historia::tarea_anillo, 0u);
        li(c, v0, 10u);
        g.cycles(4);
        g.write16(self, 10u);
        break;
    }

    case 200: {
        const bool adelante = g.read16(self + escena_mapa_historia::sentido_avance) == 1;
        g.cycles(4);
        g.write32(self + escena_mapa_historia::progreso_espera, 0u);
        g.write16(self + escena_mapa_historia::fase_animacion, fase_selector::selector_oculto);
        g.cycles(6);
        co_await g.invoke(fn::menu_children_call_method_160_by_index_0025D790, adelante ? 0x0038D16Cu : 0x0038D1ACu, g.read32(self + escena_mapa_historia::ventana), 14u, 2u);
        FUN_0038CD90_gira_98(g, self, adelante);
        FUN_0038CD90_paso_angulo(g, self);
        const std::uint32_t marco = r[sp].w[0];
        co_await g.invoke(fn::get_float_at_0_00194890, 0x0038D270u, marco + 96u);
        const std::uint32_t primero = c.f[0];
        g.cycles(3);
        co_await g.invoke(fn::get_float_at_4_00194880, 0x0038D27Cu, marco + 96u);
        const std::uint32_t segundo = c.f[0];
        g.cycles(3);
        co_await g.invoke(fn::get_float_at_8_00194870, 0x0038D288u, marco + 96u);
        c.f[15] = f32(10.0f);  // 10.0
        c.f[12] = primero;
        c.f[13] = segundo;
        c.f[14] = c.f[0];
        g.cycles(7);
        co_await g.invoke(fn::set_axes_00194720, 0x0038D2A4u, self + escena_mapa_historia::animacion_giro);
        g.write16(self + 114u, 0u);
        FUN_0038CD90_suma_paso(g, self);
        g.cycles(4);
        [[fallthrough]];
    }

    case 201: {
        c.f[12] = g.read32(dato::paso_tiempo_combate);
        g.cycles(4);
        co_await g.invoke(fn::vector3_tween_update_00223580, 0x0038D2C4u, self + escena_mapa_historia::animacion_giro);
        r[a0].d[0] = g.read16(self + escena_mapa_historia::cantidad_sprites);
        g.cycles(4);
        if (r[a0].sd[0] > 0) {
            g.cycles(1);
            for (std::int32_t i = 0;;) {
                const std::uint32_t obj = g.read32(self + escena_mapa_historia::arreglo_sprites) + u32(i) * 112u;
                const bool resta = g.read16(self + escena_mapa_historia::sentido_avance) == 0;
                g.cycles(4);
                const int vuelta = FUN_0038CD90_angulo(g, self, i, resta);
                if (vuelta != 0) {
                    c.f[13] = f32(6.2831855f);
                    g.cycles(5);
                    if (vuelta > 0) {
                        c.f[12] = fp::ee::add(c.fcr31, 0x40490FDBu, c.f[12]);
                        co_await g.invoke(fn::forward_to_fmodf_0011D2A0, resta ? 0x0038D738u : 0x0038D78Cu);
                        c.f[12] = fp::ee::sub(c.fcr31, c.f[0], 0x40490FDBu);
                    } else {
                        c.f[12] = fp::ee::sub(c.fcr31, c.f[12], 0x40490FDBu);
                        co_await g.invoke(fn::forward_to_fmodf_0011D2A0, resta ? 0x0038D764u : 0x0038D7B4u);
                        c.f[12] = fp::ee::add(c.fcr31, 0x40490FDBu, c.f[0]);
                    }
                    g.cycles(5);
                    co_await g.loop(resta ? 0x0038D380u : 0x0038D438u);
                } else if (!resta) {
                    g.cycles(1);
                }
                const std::uint32_t gira = metodo(obj, 100u, 12u);
                g.cycles(4);
                co_await g.invoke(gira, resta ? 0x0038D390u : 0x0038D448u, obj + 96u);
                if (resta) g.cycles(2);
                const std::uint32_t aplica = metodo(obj, 16u, 36u);
                g.cycles(4);
                co_await g.invoke(aplica, 0x0038D458u, obj);
                r[a0].d[0] = g.read16(self + escena_mapa_historia::cantidad_sprites);
                ++i;
                g.cycles(5);
                if (i >= r[a0].sd[0]) break;
                co_await g.loop(0x0038D2D8u);
            }
            g.cycles(1);
        }
        const std::uint32_t marca = g.read8(self + escena_mapa_historia::animacion_giro) & 2u;
        g.cycles(5);
        if (marca != 0) break;
        li(c, v0, 10u);
        g.cycles(3);
        g.write16(self, 10u);
        break;
    }

    case 100:
        g.cycles(1);
        for (std::uint32_t i = 0;;) {
            g.cycles(5);
            co_await g.invoke(fn::menu_children_call_method_160_by_index_0025D790, 0x0038D4A8u, g.read32(self + escena_mapa_historia::ventana), i, 1u);
            ++i;
            g.cycles(4);
            if (i >= 17) break;
            co_await g.loop(0x0038D494u);
        }
        g.write16(self + escena_mapa_historia::fase_animacion, fase_selector::selector_desvanece);
        FUN_0038CD90_suma_paso(g, self);
        g.cycles(6);
        break;

    case 102:
        g.cycles(3);
        co_await g.invoke(fn::menu_children_query_method_140_by_index_0025D6E0, 0x0038D55Cu, g.read32(self + escena_mapa_historia::ventana), 0u);
        g.cycles(2);
        if (r[v0].d[0] == 0) break;
        li(c, v0, 1000u);
        g.cycles(3);
        g.write16(self, 1000u);
        break;

    case 1000: {
        g.cycles(4);
        std::uint32_t en_192;
        if (cantidad() > 0) {
            g.cycles(1);
            for (std::int32_t i = 0;;) {
                const std::uint32_t obj = g.read32(self + escena_mapa_historia::arreglo_sprites) + u32(i) * 112u;
                const std::uint32_t pide = metodo(obj, 16u, 20u);
                g.cycles(6);
                co_await g.invoke(pide, 0x0038D59Cu, obj);
                ++i;
                g.cycles(5);
                if (i >= cantidad()) break;
                co_await g.loop(0x0038D584u);
            }
            g.cycles(2);
            en_192 = g.read32(self + escena_mapa_historia::ventana);
        } else {
            en_192 = g.read32(self + escena_mapa_historia::ventana);
            g.cycles(1);
        }
        g.write16(g.read32(en_192), 2u);
        g.cycles(5);
        for (std::uint32_t i = 0; i < 2; ++i) {
            const std::uint32_t obj = g.read32(self + escena_mapa_historia::sprites_seleccion_actual) + i * 384u;
            const std::uint32_t pide = metodo(obj, 8u, 44u);
            g.cycles(6);
            co_await g.invoke(pide, 0x0038D80Cu, obj);
            g.cycles(4);
            if (i == 0) co_await g.loop(0x0038D7F4u);
        }
        g.write8(self + escena_mapa_historia::ventana_lanzada, 0u);
        FUN_0038CD90_suma_paso(g, self);
        g.cycles(5);
        co_await g.loop(0x0038D5B8u);
        [[fallthrough]];
    }

    case 1001: {
        const std::uint32_t valor = g.read32(g.read32(g.read32(self + escena_mapa_historia::ventana)) + 48u);
        g.cycles(6);
        if (valor != 4) break;
        bool listos = true;
        g.cycles(5);
        if (cantidad() > 0) {
            g.cycles(1);
            for (std::int32_t i = 0;;) {
                const std::uint32_t obj = g.read32(self + escena_mapa_historia::arreglo_sprites) + u32(i) * 112u;
                const std::uint32_t pregunta = metodo(obj, 16u, 24u);
                g.cycles(6);
                co_await g.invoke(pregunta, 0x0038D600u, obj);
                g.cycles(2);
                if (r[v0].d[0] == 0) {
                    listos = false;
                    g.cycles(2);
                }
                ++i;
                g.cycles(5);
                if (i >= cantidad()) break;
                co_await g.loop(0x0038D5E8u);
            }
            g.cycles(1);
        }
        g.cycles(2);
        for (std::uint32_t i = 0; i < 2; ++i) {
            const std::uint32_t obj = g.read32(g.read32(self + escena_mapa_historia::sprites_seleccion_actual) + i * 384u + 12u);
            const std::uint32_t pregunta = metodo(obj, 16u, 24u);
            g.cycles(7);
            co_await g.invoke(pregunta, 0x0038D64Cu, obj);
            g.cycles(2);
            if (r[v0].d[0] == 0) {
                listos = false;
                g.cycles(1);
            }
            g.cycles(4);
            if (i == 0) co_await g.loop(0x0038D630u);
        }
        g.cycles(2);
        if (listos) {
            g.cycles(2);
            co_await g.invoke(fn::call_136980_if_set_then_136cf0_00136940, 0x0038D678u, s0_escena_mapa_historia);
        }
        break;
    }

    default:
        break;
    }

    g.cycles(3);
    co_await g.invoke(fn::story_map_selection_sprites_animate_0038D850, 0x0038D684u, s0_escena_mapa_historia);
    g.cycles(10);
    co_return r[v0].d[0];
}

// --- story_scene_run_effects_and_unlocks_003784C0: ayudantes ---

// Suma 1 a la media palabra +0 de base (v1 queda con el resultado sin recortar).
void FUN_003784C0_suma_paso(Guest &g, std::uint32_t base) {
    Cpu &c = *g.c;
    li(c, v1, g.read16(base) + 1u);
    g.write16(base, u16(c.r[v1].w[0]));
}

// Pone estado en la media palabra +0 de base (v1 queda con el).
void FUN_003784C0_pone_paso(Guest &g, std::uint32_t base, std::uint16_t estado) {
    li(*g.c, v1, estado);
    g.write16(base, estado);
}

// Estado 40: copia campos del objeto a la pila (de marco+196 a marco+271) y cuatro de ellos a lo que apunta global.
// Deja a0..a3 y t0..t3 como los espera la llamada a 0x00378190, salvo a2 y a3 si el bit 3 de +136 esta puesto.
// Devuelve la palabra +92 de lo que apunta global.
std::uint32_t FUN_003784C0_junta(Guest &g, std::uint32_t obj, std::uint32_t global, std::uint32_t marco) {
    Cpu &c = *g.c;
    const std::uint32_t primero = g.read32(global);
    g.write8(marco + 197u, 0u);
    g.write8(marco + 198u, 0u);
    const std::uint8_t en_94 = g.read8(obj + 94u);
    const std::uint32_t en_140 = g.read32(obj + 140u);
    const std::uint32_t en_96 = g.read32(obj + 96u);
    const std::uint32_t en_144 = g.read32(obj + 144u);
    const std::uint16_t en_100 = g.read16(obj + 100u);
    const std::uint32_t en_148 = g.read32(obj + 148u);
    const std::uint16_t en_102 = g.read16(obj + 102u);
    const std::uint32_t en_152 = g.read32(obj + 152u);
    const std::uint8_t en_93 = g.read8(obj + 93u);
    const std::uint32_t en_128 = g.read32(obj + 128u);
    const std::uint8_t en_92 = g.read8(obj + 92u);
    const std::uint32_t en_132 = g.read32(obj + 132u);
    g.write8(marco + 210u, en_94);
    g.write32(marco + 256u, en_140);
    g.write32(marco + 212u, en_96);
    g.write32(marco + 260u, en_144);
    g.write16(marco + 216u, en_100);
    g.write32(marco + 264u, en_148);
    g.write32(marco + 268u, en_152);
    g.write16(marco + 218u, en_102);
    const std::uint16_t en_106 = g.read16(obj + 106u);
    c.f[0] = g.read32(marco + 264u);
    const std::uint16_t en_108 = g.read16(obj + 108u);
    g.write32(marco + 244u, en_128);
    const std::uint16_t en_110 = g.read16(obj + 110u);
    g.write32(marco + 248u, en_132);
    const std::uint16_t en_112 = g.read16(obj + 112u);
    const std::uint16_t en_114 = g.read16(obj + 114u);
    g.write8(marco + 209u, en_93);
    g.write16(marco + 222u, en_106);
    g.write16(marco + 224u, en_108);
    g.write16(marco + 226u, en_110);
    g.write16(marco + 228u, en_112);
    g.write16(marco + 230u, en_114);
    const std::uint16_t en_104 = g.read16(obj + 104u);
    const std::uint16_t en_116 = g.read16(obj + 116u);
    const std::uint32_t en_120 = g.read32(obj + 120u);
    const std::uint32_t en_124 = g.read32(obj + 124u);
    const std::uint8_t en_136 = g.read8(obj + 136u);
    const std::uint8_t en_137 = g.read8(obj + 137u);
    const std::uint32_t resultado = g.read32(primero + 92u);
    g.write8(marco + 284u, 0u);
    g.write8(marco + 196u, 0u);
    g.write8(marco + 285u, 0u);
    g.write8(marco + 286u, 0u);
    const std::uint8_t en_138 = g.read8(obj + 138u);
    g.write8(marco + 253u, en_137);
    const std::uint16_t bajo_152 = g.read16(marco + 268u);
    g.write8(marco + 208u, en_92);
    g.write16(marco + 220u, en_104);
    g.write16(marco + 232u, en_116);
    g.write8(marco + 254u, en_138);
    const std::uint16_t bajo_144 = g.read16(marco + 260u);
    g.write32(marco + 236u, en_120);
    g.write32(marco + 240u, en_124);
    g.write16(primero + 132u, bajo_144);
    g.write32(g.read32(global) + 124u, en_140);
    g.write16(g.read32(global) + 152u, bajo_152);
    g.write32(g.read32(global) + 144u, c.f[0]);
    g.write16(g.read32(global) + 106u, u16(en_96));
    const std::uint32_t ultimo = g.read32(global);
    li(c, a1, ultimo + 84u);
    li(c, a2, en_120);
    li(c, a3, (g.read8(ultimo + 136u) & 8u) != 0 ? 1u : 0u);
    g.write8(marco + 252u, en_136);
    li(c, t0, marco + 236u);
    li(c, t1, bajo_152);
    li(c, t2, primero);
    li(c, t3, en_136);
    return resultado;
}

// Estado 40: pasa a marco+160..marco+198 los campos de marco+222..marco+254.
// Deja a0..a3 y t0 como los espera la llamada a 0x003783D0.
void FUN_003784C0_pasa(Guest &g, std::uint32_t global, std::uint32_t marco, std::uint16_t en_232) {
    Cpu &c = *g.c;
    const std::uint32_t en_244 = g.read32(marco + 244u);
    const std::uint16_t en_228 = g.read16(marco + 228u);
    c.f[0] = g.read32(marco + 248u);
    const std::uint16_t en_226 = g.read16(marco + 226u);
    const std::uint16_t en_230 = g.read16(marco + 230u);
    const std::uint16_t en_222 = g.read16(marco + 222u);
    const std::uint16_t en_224 = g.read16(marco + 224u);
    g.write16(marco + 176u, en_232);
    g.write32(marco + 188u, en_244);
    const std::uint8_t en_254 = g.read8(marco + 254u);
    g.write32(marco + 192u, c.f[0]);
    g.write16(marco + 172u, en_228);
    g.write16(marco + 170u, en_226);
    g.write16(marco + 174u, en_230);
    const std::uint8_t en_252 = g.read8(marco + 252u);
    const std::uint32_t en_236 = g.read32(marco + 236u);
    g.write8(marco + 198u, en_254);
    const std::uint8_t en_253 = g.read8(marco + 253u);
    const std::uint32_t apuntado = g.read32(global);
    g.write16(marco + 166u, en_222);
    g.write8(marco + 196u, en_252);
    g.write16(marco + 168u, en_224);
    g.write32(marco + 180u, en_236);
    g.write8(marco + 197u, en_253);
    li(c, a0, apuntado + 120u);
    li(c, a1, 0u);
    li(c, a2, en_236);
    li(c, a3, en_224);
    li(c, t0, en_222);
    g.cycles(29);
}

// Copia los 39 bytes utiles de desde (la pila) a +112 del objeto que apunta +80 de base.
// Quedan a1 con el byte +36, a2 con +14, a3 con +12, t0 con +0, t1 con el objeto, v1 y v0 con los bytes +37 y +38 y f0 con +32.
void FUN_003784C0_copia(Guest &g, std::uint32_t base, std::uint32_t desde) {
    Cpu &c = *g.c;
    auto &r = c.r;
    c.f[0] = g.read32(desde + 28u);
    const std::uint32_t obj = g.read32(base + 80u);
    li(c, t1, obj);
    li(c, t0, g.read16(desde));
    const std::uint16_t en_2 = g.read16(desde + 2u);
    const std::uint16_t en_4 = g.read16(desde + 4u);
    const std::uint16_t en_6 = g.read16(desde + 6u);
    const std::uint16_t en_8 = g.read16(desde + 8u);
    const std::uint16_t en_10 = g.read16(desde + 10u);
    g.write16(obj + 112u, u16(r[t0].w[0]));
    g.write16(obj + 114u, en_2);
    g.write16(obj + 116u, en_4);
    g.write16(obj + 118u, en_6);
    g.write16(obj + 120u, en_8);
    g.write16(obj + 122u, en_10);
    li(c, a3, g.read16(desde + 12u));
    li(c, a2, g.read16(desde + 14u));
    const std::uint16_t en_16 = g.read16(desde + 16u);
    const std::uint32_t en_20 = g.read32(desde + 20u);
    const std::uint32_t en_24 = g.read32(desde + 24u);
    g.write16(obj + 124u, u16(r[a3].w[0]));
    g.write16(obj + 126u, u16(r[a2].w[0]));
    g.write16(obj + 128u, en_16);
    g.write32(obj + 132u, en_20);
    g.write32(obj + 136u, en_24);
    g.write32(obj + 140u, c.f[0]);
    li(c, a1, g.read8(desde + 36u));
    c.f[0] = g.read32(desde + 32u);
    li(c, v1, g.read8(desde + 37u));
    li(c, v0, g.read8(desde + 38u));
    g.write32(obj + 144u, c.f[0]);
    g.write8(obj + 148u, u8(r[a1].w[0]));
    g.write8(obj + 149u, u8(r[v1].w[0]));
    g.write8(obj + 150u, u8(r[v0].w[0]));
}

// Estado 52: valores iniciales de los 39 bytes de marco+112 (todo 0 menos 3 en +4 y -1 en +16; v0 queda con 3).
void FUN_003784C0_inicia(Guest &g, std::uint32_t marco) {
    g.write8(marco + 149u, 0u);
    g.write32(marco + 136u, 0u);
    g.write8(marco + 150u, 0u);
    g.write32(marco + 132u, 0u);
    g.write16(marco + 128u, 0xFFFFu);
    li(*g.c, v0, 3u);
    g.write16(marco + 126u, 0u);
    g.write16(marco + 116u, 3u);
    g.write16(marco + 124u, 0u);
    g.write16(marco + 122u, 0u);
    g.write16(marco + 120u, 0u);
    g.write16(marco + 118u, 0u);
    g.write16(marco + 114u, 0u);
    g.write32(marco + 144u, 0u);
    g.write32(marco + 140u, 0u);
    g.write8(marco + 148u, 0u);
    g.cycles(23);
    g.write16(marco + 112u, 0u);
}

// Corrutina de la escena de historia (a0) con estado en +0: crea por turnos el menu de guardado, las unidades, la preparacion de combate, las
// pantallas de resultados y los reproductores de escena, lanza desbloqueos y, en 1000/1001, libera todo y se da de baja.
Task story_scene_run_effects_and_unlocks_003784C0(Guest &g) {
    Cpu &c = *g.c;
    auto &r = c.r;
    const std::uint64_t s4_escena_historia = g.arg(0);
    const std::uint32_t self = u32(s4_escena_historia);
    const std::uint32_t global = r[gp].w[0] - 28600u;
    const std::uint32_t marco = r[sp].w[0];
    const auto metodo = [&](std::uint32_t obj, std::uint32_t tabla, std::uint32_t slot) {
        return g.read32(g.read32(obj + tabla) + slot);
    };
    // Carga en a0 el objeto de +campo, en a1 su palabra +48 y en v1 un 4. Devuelve true si +48 es 4.
    const auto termino = [&](std::uint32_t campo) {
        const std::uint32_t obj = g.read32(self + campo);
        li(c, a0, obj);
        li(c, v1, 4u);
        li(c, a1, g.read32(obj + 48u));
        g.cycles(5);
        return r[a1].w[0] == 4u;
    };

    // Los estados en el orden en que se comparan; el 40 deja su numero en a1 y los otros en v1.
    static constexpr std::uint16_t kCadena[] = {1001, 1000, 71, 70, 61, 60, 53, 52, 51, 50, 41, 40, 31, 30, 21, 20, 11, 10};
    // Despacho por el estado +0 (0, 10 a 71, 1000, 1001). El 0 pasa a 10; el 10 crea el menu de guardado (+64) y pasa a 11.
    const std::uint32_t estado = g.read16(self);
    g.cycles(10);
    bool hallado = false;
    for (const std::uint16_t prueba : kCadena) {
        li(c, prueba == 40 ? a1 : v1, prueba);
        g.cycles(3);
        if (estado == prueba) {
            hallado = true;
            break;
        }
    }
    if (!hallado) {
        g.cycles(2);
        if (estado != 0) {
            g.cycles(12);
            co_return r[v0].d[0];
        }
    }

    switch (estado) {
    case 0:
        g.write16(self, 10u);
        g.cycles(12);
        break;

    case 10: {
        g.cycles(2);
        co_await g.invoke(fn::operator_new_00100590, 0x003785E0u, 120u);
        const std::uint64_t nuevo = r[v0].d[0];
        g.cycles(2);
        if (nuevo != 0) {
            g.cycles(2);
            co_await g.invoke(fn::sm_construct_tables_003B7D20, 0x003785F0u, nuevo);
        }
        g.write32(self + escena_historia::tarea_menu_guardado, u32(nuevo));
        const std::uint32_t hijo = g.read32(self + escena_historia::tarea_menu_guardado);
        g.cycles(4);
        co_await g.invoke(fn::task_add_child_00137320, 0x00378600u, s4_escena_historia, hijo);
        const std::uint32_t apuntado = g.read32(global);
        const std::uint32_t en_64 = g.read32(self + escena_historia::tarea_menu_guardado);
        const std::uint32_t es_1 = g.read16(apuntado + 84u) == 1u ? 1u : 0u;
        g.cycles(6);
        co_await g.invoke(fn::build_scene_003B7AD0, 0x00378618u, en_64, es_1);
        FUN_003784C0_suma_paso(g, self);
        g.cycles(14);
        break;
    }

    // Estado 11: resultado +100 del menu: 0 o 1 reinicia el registro de historia y va a 20; 2 o 3 va a 20; 4 va a 1000.
    case 11: {
        if (!termino(64u)) {
            g.cycles(9);
            break;
        }
        const std::uint32_t obj = r[a0].w[0];
        g.cycles(2);
        const std::uint32_t resultado = g.read16(obj + 100u);
        if (obj != 0) {
            const std::uint32_t libera = metodo(obj, 56u, 44u);
            g.cycles(4);
            co_await g.invoke(libera, 0x00378654u, obj, 1u);
            g.cycles(2);
        } else {
            g.cycles(1);
        }
        g.write32(self + escena_historia::tarea_menu_guardado, 0u);
        li(c, v1, 2u);
        g.cycles(3);
        if (resultado != 2) {
            li(c, v1, 3u);
            g.cycles(3);
        }
        if (resultado == 2 || resultado == 3) {
            co_await g.loop(0x003786C4u);
            li(c, v1, 3u);
            g.cycles(3);
            if (resultado == 3) {
                g.write8(self + escena_historia::banderas, u8(g.read8(self + escena_historia::banderas) | 1u));
                g.cycles(3);
            }
            FUN_003784C0_pone_paso(g, self, 20u);
            g.cycles(13);
            break;
        }
        g.cycles(2);
        if (resultado != 0) {
            li(c, v1, 1u);
            g.cycles(3);
        }
        if (resultado <= 1) {
            co_await g.loop(0x00378668u);
            g.write16(self + escena_historia::registro_historia, 0u);
            g.write16(self + escena_historia::numero_escena, 1u);
            const std::uint32_t en_104 = g.read16(self + escena_historia::numero_escena);
            g.cycles(5);
            co_await g.invoke(fn::lookup_halfword_table_by_index_003798B0, 0x0037867Cu, en_104);
            g.cycles(4);
            g.write32(self + escena_historia::valor_tabla_escena, r[v0].w[0] & 65535u);
            co_await g.invoke(fn::clear_first_three_bytes_00379250, 0x0037868Cu, self + escena_historia::mapa_de_bits);
            g.cycles(3);
            co_await g.invoke(fn::story_bitmap_set_bit_u16_index_00379210, 0x00378698u, self + escena_historia::mapa_de_bits, 0u);
            g.write32(self + 92u, 0u);
            g.cycles(4);
            g.write8(self + escena_historia::banderas, 0u);
            co_await g.invoke(fn::story_record_reset_to_empty_slots_00379130, 0x003786A8u, self + escena_historia::registro_historia);
            g.cycles(3);
            if (resultado == 1) {
                g.write8(self + escena_historia::banderas, 1u);
                g.cycles(1);
            }
            FUN_003784C0_pone_paso(g, self, 20u);
            g.cycles(13);
            break;
        }
        li(c, v1, 4u);
        g.cycles(3);
        if (resultado == 4) {
            co_await g.loop(0x0037865Cu);
            FUN_003784C0_pone_paso(g, self, 1000u);
            g.cycles(13);
            break;
        }
        g.cycles(2);
        co_await g.loop(0x00378EECu);
        g.cycles(10);
        break;
    }

    // Estados 20-31: unidades (+68); su resultado +76 lleva 0->1000, 1->30, 2->50, 3->60. 30 y 31 preparan el combate.
    case 20: {
        g.cycles(2);
        co_await g.invoke(fn::operator_new_00100590, 0x003786F0u, 80u);
        const std::uint64_t nuevo = r[v0].d[0];
        g.cycles(2);
        if (nuevo != 0) {
            g.cycles(2);
            co_await g.invoke(fn::task_construct_tables_0037A050, 0x00378700u, nuevo);
        }
        g.write32(self + escena_historia::tarea_unidades, u32(nuevo));
        const std::uint32_t hijo = g.read32(self + escena_historia::tarea_unidades);
        g.cycles(4);
        co_await g.invoke(fn::task_add_child_00137320, 0x00378710u, s4_escena_historia, hijo);
        g.cycles(2);
        co_await g.invoke(fn::create_effects_00379E10, 0x00378718u, g.read32(self + escena_historia::tarea_unidades));
        FUN_003784C0_suma_paso(g, self);
        g.cycles(14);
        break;
    }

    case 21: {
        if (!termino(68u)) {
            g.cycles(9);
            break;
        }
        const std::uint32_t obj = r[a0].w[0];
        g.cycles(2);
        const std::uint32_t resultado = g.read16(obj + 76u);
        if (obj != 0) {
            const std::uint32_t libera = metodo(obj, 56u, 44u);
            g.cycles(4);
            co_await g.invoke(libera, 0x00378754u, obj, 1u);
        }
        g.cycles(2);
        g.write32(self + escena_historia::tarea_unidades, 0u);
        co_await g.invoke(fn::get_game_001363C0, 0x0037875Cu);
        std::uint32_t pantalla = g.read32(r[v0].w[0] + 8u);
        g.cycles(3);
        if (pantalla != 0) {
            pantalla += 672u;
            g.cycles(2);
        }
        const std::uint32_t en_60 = g.read32(g.read32(global) + 60u);
        g.cycles(5);
        c.f[12] = g.read32(dato::paso_fundido_pantalla);
        co_await g.invoke(fn::screen_fade_start_00188F20, 0x00378F4Cu, en_60, pantalla);

        // Cada resultado con la etiqueta de su salto, el estado que pone y los ciclos de su comparacion.
        struct Salida { std::uint16_t resultado; std::uint32_t etiqueta; std::uint16_t estado; int ciclos; };
        static constexpr Salida kSalidas[] = {
            {3, 0x00378794u, 60, 4}, {2, 0x00378788u, 50, 3}, {1, 0x0037877Cu, 30, 3}, {0, 0x00378770u, 1000, 2}};
        bool salio = false;
        for (const Salida &salida : kSalidas) {
            if (salida.resultado != 0) li(c, v1, salida.resultado);
            g.cycles(salida.ciclos);
            if (resultado != salida.resultado) continue;
            co_await g.loop(salida.etiqueta);
            FUN_003784C0_pone_paso(g, self, salida.estado);
            g.cycles(13);
            salio = true;
            break;
        }
        if (!salio) {
            g.cycles(2);
            co_await g.loop(0x00378EECu);
            g.cycles(10);
        }
        break;
    }

    case 30: {
        g.cycles(2);
        co_await g.invoke(fn::operator_new_00100590, 0x003787A8u, 156u);
        const std::uint64_t nuevo = r[v0].d[0];
        g.cycles(2);
        if (nuevo != 0) {
            g.cycles(2);
            co_await g.invoke(fn::task_construct_member_0039D700, 0x003787B8u, nuevo);
        }
        g.write32(self + escena_historia::tarea_preparar_combate, u32(nuevo));
        g.cycles(3);
        co_await g.invoke(fn::reset_state_fields_and_set_byte_64_0039D6E0, 0x003787C4u, g.read32(self + escena_historia::tarea_preparar_combate));
        const std::uint32_t hijo = g.read32(self + escena_historia::tarea_preparar_combate);
        g.cycles(3);
        co_await g.invoke(fn::task_add_child_00137320, 0x003787D0u, s4_escena_historia, hijo);
        FUN_003784C0_suma_paso(g, self);
        g.cycles(14);
        break;
    }

    case 31: {
        li(c, v1, 4u);
        const std::uint32_t en_48 = g.read32(g.read32(self + escena_historia::tarea_preparar_combate) + 48u);
        g.cycles(5);
        if (en_48 != 4) {
            g.cycles(9);
            break;
        }
        g.write16(self, 40u);
        g.cycles(12);
        break;
    }

    // Estado 40: copia datos de la preparacion, llama a add_points_and_apply_level_ups_00378190 y, si config+106 es 1 y +140 es 4, lanza desbloqueos.
    case 40: {
        const std::uint32_t saved2 = FUN_003784C0_junta(g, g.read32(self + escena_historia::tarea_preparar_combate), global, marco);
        g.cycles(83);
        if (r[a3].w[0] != 0) {
            const std::uint32_t previo = r[a2].w[0];
            li(c, a3, previo << 2);
            g.cycles(5);
            g.write32(marco + 236u, previo * 10u);
            co_await g.loop(0x00378948u);
        }
        li(c, a2, g.read32(marco + 236u));
        g.write8(marco + 284u, 0u);
        li(c, a0, marco + 280u);
        g.write8(marco + 285u, 0u);
        g.cycles(6);
        g.write8(marco + 286u, 0u);
        co_await g.invoke(fn::add_points_and_apply_level_ups_00378190, 0x00378960u);

        const std::uint8_t en_282 = g.read8(marco + 282u);
        std::uint32_t apuntado = g.read32(global);
        const std::uint8_t en_280 = g.read8(marco + 280u);
        const std::uint8_t en_281 = g.read8(marco + 281u);
        g.write8(marco + 286u, en_282);
        const std::uint32_t en_106 = g.read16(apuntado + 106u);
        g.write8(marco + 284u, en_280);
        g.cycles(11);
        g.write8(marco + 285u, en_281);
        bool avisado = false;
        if (en_106 == 1) {
            const std::uint32_t en_140 = g.read16(apuntado + 140u);
            g.cycles(4);
            if (en_140 == 4) {
                g.cycles(4);
                co_await g.invoke(fn::save_data_unlock_by_event_00393AB0, 0x003789ACu, dato::datos_desbloqueos_guardado, r[gp].w[0] - 29568u, 1u);
                const std::uint32_t en_114 = g.read8(g.read32(global) + 114u);
                g.cycles(4);
                if (en_114 == 0) {
                    g.cycles(5);
                    co_await g.invoke(fn::save_data_unlock_by_event_00393AB0, 0x00378FACu, dato::datos_desbloqueos_guardado, r[gp].w[0] - 29564u, 1u);
                    g.cycles(2);
                    apuntado = g.read32(global);
                    co_await g.loop(0x003789C0u);
                } else {
                    apuntado = g.read32(global);
                    g.cycles(1);
                }
                const std::uint32_t en_86 = g.read16(apuntado + 86u);
                g.cycles(3);
                if (en_86 == 0) {
                    g.cycles(5);
                    co_await g.invoke(fn::save_data_unlock_by_event_00393AB0, 0x003789E0u, dato::datos_desbloqueos_guardado, r[gp].w[0] - 29560u, 1u);
                    g.cycles(2);
                    avisado = true;
                }
            }
        }
        if (!avisado) g.cycles(1);
        // Fin del estado 40: arma los datos, crea la pantalla de resultados (+80), la cuelga como hijo y pasa a 41.
        FUN_003784C0_pasa(g, global, marco, g.read16(marco + 232u));
        co_await g.invoke(fn::story_table_value_with_unlock_bits_003783D0, 0x0037902Cu);
        apuntado = g.read32(global);
        g.write16(marco + 162u, u16(r[v0].w[0]));
        g.write16(marco + 164u, 2u);
        const std::uint32_t tipo = g.read16(apuntado + 106u);
        g.cycles(8);
        if (tipo != 1) {
            co_await g.loop(0x003789F0u);
            g.write16(marco + 160u, 1u);
        } else {
            g.cycles(2);
            co_await g.loop(0x003789E8u);
            g.write16(marco + 160u, 0u);
        }
        g.cycles(2);
        const std::uint32_t en_284 = g.read8(marco + 284u);
        const std::uint8_t en_285 = g.read8(marco + 285u);
        const std::uint8_t en_286 = g.read8(marco + 286u);
        g.write32(marco + 184u, saved2);
        g.write8(marco + 196u, u8(en_284));
        g.write8(marco + 197u, en_285);
        g.cycles(9);
        g.write8(marco + 198u, en_286);
        co_await g.invoke(fn::operator_new_00100590, 0x00378A1Cu, 156u, en_284);
        const std::uint64_t nuevo = r[v0].d[0];
        g.cycles(2);
        if (nuevo != 0) {
            g.cycles(2);
            co_await g.invoke(fn::construct_00367940, 0x00378A2Cu, nuevo);
        }
        g.write32(self + escena_historia::pantalla_resultados_80, u32(nuevo));
        FUN_003784C0_copia(g, self, marco + 160u);
        const std::uint32_t hijo = g.read32(self + escena_historia::pantalla_resultados_80);
        g.cycles(37);
        co_await g.invoke(fn::task_add_child_00137320, 0x00378AC0u, s4_escena_historia, hijo);
        FUN_003784C0_suma_paso(g, self);
        g.cycles(14);
        break;
    }

    case 41: {
        if (!termino(80u)) {
            g.cycles(9);
            break;
        }
        std::uint32_t obj = r[a0].w[0];
        g.cycles(2);
        if (obj != 0) {
            const std::uint32_t libera = metodo(obj, 56u, 44u);
            g.cycles(4);
            co_await g.invoke(libera, 0x00378AFCu, obj, 1u);
        }
        g.write32(self + escena_historia::pantalla_resultados_80, 0u);
        obj = g.read32(self + escena_historia::tarea_preparar_combate);
        g.cycles(4);
        if (obj != 0) {
            const std::uint32_t libera = metodo(obj, 56u, 44u);
            g.cycles(4);
            co_await g.invoke(libera, 0x00378B1Cu, obj, 1u);
        }
        g.write32(self + escena_historia::tarea_preparar_combate, 0u);
        FUN_003784C0_pone_paso(g, self, 20u);
        g.cycles(14);
        break;
    }

    // Estados 50-61: reproductor de escena 3129 (50) o 3123 (60); al terminar, 51 pasa a 52 o 70 segun save_data_check_any_unlock_pending_00394C00 y 61 a 70.
    // Los dos piden 4 bytes, los pasan a 0x003B9FC0 y llaman a 0x003B9ED0 con 3129 (estado 50) o 3123 (estado 60).
    case 50:
    case 60: {
        const bool es_50 = estado == 50;
        g.cycles(2);
        co_await g.invoke(fn::operator_new_00100590, es_50 ? 0x00378B34u : 0x00378D08u, 4u);
        const std::uint64_t nuevo = r[v0].d[0];
        g.cycles(2);
        if (nuevo != 0) {
            g.cycles(2);
            co_await g.invoke(fn::clear_word_at_0_return_self_003B9FC0, es_50 ? 0x00378B44u : 0x00378D18u, nuevo);
        }
        g.write32(self + escena_historia::reproductor_escena_224, u32(nuevo));
        const std::uint32_t hijo = g.read32(self + escena_historia::reproductor_escena_224);
        g.cycles(4);
        co_await g.invoke(fn::create_scene_player_003B9ED0, es_50 ? 0x00378B54u : 0x00378D28u, hijo, es_50 ? 3129u : 3123u);
        FUN_003784C0_suma_paso(g, self);
        g.cycles(14);
        break;
    }

    case 51:
    case 61: {
        const bool es_51 = estado == 51;
        g.cycles(2);
        co_await g.invoke(fn::get_byte_108_of_pointer_at_0_003B9EC0, es_51 ? 0x00378B6Cu : 0x00378D40u, g.read32(self + escena_historia::reproductor_escena_224));
        g.cycles(2);
        if (r[v0].d[0] != 0) {
            g.cycles(9);
            break;
        }
        const std::uint32_t hijo = g.read32(self + escena_historia::reproductor_escena_224);
        g.cycles(3);
        co_await g.invoke(fn::owner_destruct_003B9F50, es_51 ? 0x00378B80u : 0x00378D54u, hijo, 1u);
        g.write32(self + escena_historia::reproductor_escena_224, 0u);
        if (es_51) {
            g.cycles(4);
            co_await g.invoke(fn::save_data_check_any_unlock_pending_00394C00, 0x00378B90u, dato::datos_desbloqueos_guardado);
            g.cycles(2);
            if (r[v0].d[0] != 0) {
                FUN_003784C0_suma_paso(g, self);
                g.cycles(14);
                break;
            }
            FUN_003784C0_pone_paso(g, self, 70u);
            g.cycles(13);
            break;
        }
        FUN_003784C0_pone_paso(g, self, 70u);
        g.cycles(14);
        break;
    }

    // Estados 52-71: resultados con valores iniciales (52), luego recursos +220 (70); 53 va a 70 y 71 a 1000.
    case 52: {
        FUN_003784C0_inicia(g, marco);
        co_await g.invoke(fn::operator_new_00100590, 0x00378C10u, 156u);
        const std::uint64_t nuevo = r[v0].d[0];
        g.cycles(2);
        if (nuevo != 0) {
            g.cycles(2);
            co_await g.invoke(fn::construct_00367940, 0x00378C20u, nuevo);
        }
        g.write32(self + escena_historia::pantalla_resultados_80, u32(nuevo));
        FUN_003784C0_copia(g, self, marco + 112u);
        const std::uint32_t hijo = g.read32(self + escena_historia::pantalla_resultados_80);
        g.cycles(37);
        co_await g.invoke(fn::task_add_child_00137320, 0x00378CB4u, s4_escena_historia, hijo);
        FUN_003784C0_suma_paso(g, self);
        g.cycles(14);
        break;
    }

    case 53:
    case 71: {
        const bool es_53 = estado == 53;
        const std::uint32_t campo = es_53 ? 80u : 220u;
        if (!termino(campo)) {
            g.cycles(9);
            break;
        }
        const std::uint32_t obj = r[a0].w[0];
        g.cycles(2);
        if (obj != 0) {
            const std::uint32_t libera = metodo(obj, 56u, 44u);
            g.cycles(4);
            co_await g.invoke(libera, es_53 ? 0x00378CF0u : 0x00378DD0u, obj, 1u);
        }
        g.write32(self + campo, 0u);
        FUN_003784C0_pone_paso(g, self, es_53 ? 70u : 1000u);
        g.cycles(14);
        break;
    }

    case 70: {
        g.cycles(2);
        co_await g.invoke(fn::operator_new_00100590, 0x00378D6Cu, 92u);
        const std::uint64_t nuevo = r[v0].d[0];
        g.cycles(2);
        if (nuevo != 0) {
            g.cycles(2);
            co_await g.invoke(fn::task_construct_tables_003B9E50, 0x00378D7Cu, nuevo);
        }
        g.write32(self + escena_historia::recursos, u32(nuevo));
        g.cycles(3);
        co_await g.invoke(fn::construct_resources_003B9CC0, 0x00378D88u, g.read32(self + escena_historia::recursos));
        const std::uint32_t hijo = g.read32(self + escena_historia::recursos);
        g.cycles(3);
        co_await g.invoke(fn::task_add_child_00137320, 0x00378D94u, s4_escena_historia, hijo);
        FUN_003784C0_suma_paso(g, self);
        g.cycles(14);
        break;
    }

    // Estados 1000 y 1001: cierra la caja de texto, espera, libera unidades, caja, +72, +64 y +220 y se da de baja.
    case 1000: {
        const std::uint32_t obj = g.read32(self + escena_historia::caja_texto);
        const std::uint32_t cierra = metodo(obj, 388u, 12u);
        g.cycles(5);
        co_await g.invoke(cierra, 0x00378DF4u, obj);
        g.write16(self, u16(g.read16(self) + 1u));
        g.cycles(3);
        [[fallthrough]];
    }

    case 1001: {
        const std::uint32_t en_76 = g.read32(g.read32(self + escena_historia::caja_texto) + 76u);
        const std::uint32_t pregunta = metodo(en_76, 16u, 24u);
        g.cycles(6);
        co_await g.invoke(pregunta, 0x00378E18u, en_76);
        g.cycles(2);
        if (r[v0].d[0] == 0) {
            g.cycles(9);
            break;
        }
        std::uint32_t obj = g.read32(self + escena_historia::tarea_unidades);
        g.cycles(3);
        if (obj != 0) {
            const std::uint32_t libera = metodo(obj, 56u, 44u);
            g.cycles(4);
            co_await g.invoke(libera, 0x00378E3Cu, obj, 1u);
        }
        g.write32(self + escena_historia::tarea_unidades, 0u);
        obj = g.read32(self + escena_historia::caja_texto);
        g.cycles(4);
        if (obj != 0) {
            g.write32(obj + 388u, dato::tv_caja_ventana);
            const std::uint32_t cierra = metodo(obj, 72u, 24u);
            g.cycles(7);
            co_await g.invoke(cierra, 0x00378E68u, obj + 64u);
            g.cycles(4);
            g.write8(obj + 384u, 0u);
            co_await g.invoke(fn::destruct_0014AC40, 0x00378E78u, obj + 64u, -1);
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, 0x00378E80u, obj);
        }
        g.write32(self + escena_historia::caja_texto, 0u);

        // Los otros tres campos que se liberan, con el retorno de cada llamada.
        struct Campo { std::uint32_t lugar, retorno; };
        static constexpr Campo kCampos[] = {{72u, 0x00378EA0u}, {64u, 0x00378EC0u}, {220u, 0x00378EE0u}};
        for (const Campo &campo : kCampos) {
            obj = g.read32(self + campo.lugar);
            g.cycles(4);
            if (obj != 0) {
                const std::uint32_t libera = metodo(obj, 56u, 44u);
                g.cycles(4);
                co_await g.invoke(libera, campo.retorno, obj, 1u);
            }
            if (campo.lugar == 220u) g.cycles(3);
            g.write32(self + campo.lugar, 0u);
        }
        co_await g.invoke(fn::call_136980_if_set_then_136cf0_00136940, 0x00378EECu, s4_escena_historia);
        g.cycles(10);
        break;
    }

    default:
        break;
    }
    co_return r[v0].d[0];
}

// --- scene_update_pad_states_with_sounds_003ABB10: ayudantes ---

// [base+campo] += 0x3D4CCCCD * [0x00511710]; f0 queda en 1.0. Devuelve true si el resultado paso de 1.0.
bool FUN_003ABB10_suma(Guest &g, std::uint32_t base, std::uint32_t campo) {
    Cpu &c = *g.c;
    const std::uint32_t previo = g.read32(base + campo);
    const std::uint32_t paso = g.read32(dato::paso_tiempo_combate);
    c.f[0] = f32(1.0f);
    c.facc = fp::ee::add(c.fcr31, 0u, previo);
    const std::uint32_t nuevo = fp::ee::madd(c.fcr31, c.facc, 0x3D4CCCCDu, paso);
    fpu_compare(c, fp::key(nuevo) <= fp::key(c.f[0]));
    g.cycles(15);
    g.write32(base + campo, nuevo);
    return (c.fcr31 & kFpuCondition) == 0;
}

// [base+campo] -= 0x3D4CCCCD * [0x00511710]; f0 queda en 0.0. Devuelve true si el resultado es menor que 0.0.
bool FUN_003ABB10_resta(Guest &g, std::uint32_t base, std::uint32_t campo) {
    Cpu &c = *g.c;
    const std::uint32_t previo = g.read32(base + campo);
    const std::uint32_t paso = g.read32(dato::paso_tiempo_combate);
    c.f[0] = 0u;
    c.facc = fp::ee::add(c.fcr31, c.f[0], previo);
    const std::uint32_t nuevo = fp::ee::msub(c.fcr31, c.facc, 0x3D4CCCCDu, paso);
    fpu_compare(c, fp::key(nuevo) < fp::key(c.f[0]));
    g.cycles(12);
    g.write32(base + campo, nuevo);
    return (c.fcr31 & kFpuCondition) != 0;
}

// Deja [base+campo] en f0 y compara con valor. Devuelve true si son iguales.
bool FUN_003ABB10_es(Guest &g, std::uint32_t base, std::uint32_t campo, std::uint32_t valor) {
    Cpu &c = *g.c;
    c.f[0] = g.read32(base + campo);
    fpu_compare(c, fp::key(valor) == fp::key(c.f[0]));
    return (c.fcr31 & kFpuCondition) != 0;
}

// Maquina de estados segun la media palabra +0 de a0. Todos los caminos terminan llamando a story_map_icon_windows_refresh_003AC7C0 y apply_value_003AC2B0.
Task scene_update_pad_states_with_sounds_003ABB10(Guest &g) {
    Cpu &c = *g.c;
    auto &r = c.r;
    const std::uint64_t s0_seleccion_ranuras_historia = g.arg(0);
    const std::uint32_t self = u32(s0_seleccion_ranuras_historia);
    const std::uint32_t global = r[gp].w[0] - 28600u;
    const auto metodo = [&](std::uint32_t obj, std::uint32_t tabla, std::uint32_t slot) {
        return g.read32(g.read32(obj + tabla) + slot);
    };
    const auto en_60 = [&] { return i32(i16(g.read16(self + seleccion_ranuras_historia::opcion_elegida))); };
    const auto global_68 = [&] { return g.read32(g.read32(global) + 68u); };

    g.cycles(8);
    co_await g.invoke(fn::get_pads_00135C90, 0x003ABB30u);
    g.cycles(3);
    co_await g.invoke(fn::pad_get_pressed_0013B180, 0x003ABB3Cu, r[v0].d[0], 0u);
    const std::uint32_t apretado = r[v0].w[0] & 0xFFFFu;
    g.cycles(2);
    co_await g.invoke(fn::get_pads_00135C90, 0x003ABB44u);
    g.cycles(3);
    co_await g.invoke(fn::pad_get_repeated_0013B120, 0x003ABB50u, r[v0].d[0], 0u);  // su resultado no se usa
    g.cycles(2);
    co_await g.invoke(fn::get_pads_00135C90, 0x003ABB58u);
    g.cycles(3);
    co_await g.invoke(fn::pad_get_held_0013B1E0, 0x003ABB64u, r[v0].d[0], 0u);
    const std::uint32_t mantenido = r[v0].w[0] & 0xFFFFu;

    // Los estados en el orden en que se comparan.
    static constexpr std::uint16_t kCadena[] = {1001, 1000, 40, 31, 30, 20, 10};
    const std::uint32_t estado = g.read16(self);
    g.cycles(2);
    bool hallado = false;
    for (const std::uint16_t prueba : kCadena) {
        g.cycles(3);
        if (estado == prueba) {
            hallado = true;
            break;
        }
    }
    if (!hallado) {
        g.cycles(2);
    }

    switch (estado) {
    case 0: {
        const std::uint16_t en_86 = g.read16(g.read32(global) + 86u);
        g.write16(self + seleccion_ranuras_historia::opcion_elegida, en_86);
        g.write32(self + seleccion_ranuras_historia::progreso_ranuras, 0u);
        g.write8(self + seleccion_ranuras_historia::ventanas_visibles, 1u);
        g.cycles(8);
        co_await g.invoke(fn::call_137920_then_1373a0_003AE690, 0x003ABBF0u, g.read32(self + seleccion_ranuras_historia::tarea_hija));
        g.write16(self, 10u);
        g.cycles(2);
        [[fallthrough]];
    }

    case 10:
        g.cycles(2);
        co_await g.invoke(fn::story_slots_construct_and_build_arrays_003AC400, 0x003ABC00u, s0_seleccion_ranuras_historia);
        g.write8(self + seleccion_ranuras_historia::ranuras_construidas, 1u);
        g.write16(self, 20u);
        g.cycles(4);
        [[fallthrough]];

    case 20: {
        // El bit 4 de lo mantenido suma 1 a +60 (de 12 pasa a 0) y el 6 le resta 1 (de 0 pasa a 12): accion 1.
        // Si no, el bit 13 o el 14 de lo apretado: accion 2.
        std::uint32_t accion = 0;
        g.cycles(4);
        if ((mantenido & 16u) != 0) {
            g.write16(self + seleccion_ranuras_historia::opcion_elegida, u16(g.read16(self + seleccion_ranuras_historia::opcion_elegida) + 1u));
            const std::int32_t nuevo = en_60();
            g.cycles(7);
            if (nuevo >= 13) {
                g.cycles(2);
                g.write16(self + seleccion_ranuras_historia::opcion_elegida, 0u);
                co_await g.loop(0x003AC0D0u);
            }
            accion = 1;
            g.cycles(2);
            co_await g.loop(0x003ABC50u);
        } else {
            g.cycles(3);
            if ((mantenido & 64u) != 0) {
                g.write16(self + seleccion_ranuras_historia::opcion_elegida, u16(g.read16(self + seleccion_ranuras_historia::opcion_elegida) - 1u));
                const std::int32_t nuevo = en_60();
                g.cycles(6);
                if (nuevo < 0) {
                    g.cycles(3);
                    g.write16(self + seleccion_ranuras_historia::opcion_elegida, 12u);
                    co_await g.loop(0x003AC0F8u);
                }
                accion = 1;
                g.cycles(2);
                co_await g.loop(0x003ABC50u);
            } else {
                g.cycles(4);
                if ((apretado & 0x6000u) != 0) {
                    g.cycles(4);
                    co_await g.invoke(fn::play_table_sound_00379A50, 0x003ABC4Cu, global_68(), 4u);
                    accion = 2;
                    g.cycles(1);
                }
            }
        }

        g.cycles(4);
        if (accion == 1) {
            g.cycles(4);
            co_await g.invoke(fn::play_table_sound_00379A50, 0x003AC11Cu, global_68(), 5u);
            g.cycles(3);
            co_await g.invoke(fn::get_child_60_word_60_00379B10, 0x003AC128u, global_68());
            c.f[12] = f32(20.0f);  // 20.0
            g.cycles(5);
            co_await g.invoke(fn::set_float_340_u16_336_and_state_200_0037BE10, 0x003AC13Cu, r[v0].d[0], en_60());
            g.write32(self + seleccion_ranuras_historia::progreso_ranuras, 0u);
            g.write8(self + seleccion_ranuras_historia::ranuras_construidas, 0u);
            const std::uint32_t en_80 = g.read32(self + seleccion_ranuras_historia::ranura_unica);
            g.cycles(5);
            if (en_80 != 0) {
                g.cycles(4);
                co_await g.invoke(metodo(en_80, 16u, 20u), 0x003AC160u, en_80);
            }
            const std::uint32_t lista = g.read32(self + seleccion_ranuras_historia::arreglo_ranuras);
            g.cycles(3);
            if (lista != 0) {
                const bool hay = g.read16(self + seleccion_ranuras_historia::cantidad_ranuras) != 0;
                g.cycles(4);
                if (hay) {
                    g.cycles(1);
                    for (std::uint32_t i = 0;;) {
                        const std::uint32_t obj = g.read32(self + seleccion_ranuras_historia::arreglo_ranuras) + i * 96u;
                        g.cycles(6);
                        co_await g.invoke(metodo(obj, 16u, 20u), 0x003AC198u, obj);
                        const std::uint32_t cuantos = g.read16(self + seleccion_ranuras_historia::cantidad_ranuras);
                        g.cycles(5);
                        if (++i >= cuantos) {
                            break;
                        }
                        co_await g.loop(0x003AC180u);
                    }
                    g.cycles(1);
                }
            }
            g.cycles(3);
            g.write16(self, 30u);
            co_await g.loop(0x003AC098u);
            break;
        }

        g.cycles(3);
        if (accion == 2) {
            const std::int32_t actual = en_60();
            const std::uint16_t en_86 = g.read16(g.read32(global) + 86u);
            g.cycles(5);
            if (actual != i32(en_86)) {
                g.write16(self + seleccion_ranuras_historia::opcion_elegida, en_86);
                g.write32(self + seleccion_ranuras_historia::progreso_ranuras, 0u);
                g.cycles(5);
                co_await g.invoke(fn::get_child_60_word_60_00379B10, 0x003AC1D0u, global_68());
                c.f[12] = f32(20.0f);  // 20.0
                g.cycles(5);
                co_await g.invoke(fn::set_float_340_u16_336_and_state_200_0037BE10, 0x003AC1E4u, r[v0].d[0], en_60());
                g.cycles(3);
                g.write16(self, 40u);
                co_await g.loop(0x003ABC88u);
            } else {
                g.write16(self, 1000u);
                g.cycles(2);
            }
            g.cycles(2);
            co_await g.invoke(fn::store_two_through_first_word_003AE680, 0x003ABC90u, g.read32(self + seleccion_ranuras_historia::tarea_hija));
            g.cycles(2);
            break;
        }

        if (FUN_003ABB10_suma(g, self, 72u)) {
            g.cycles(2);
            g.write32(self + seleccion_ranuras_historia::progreso_ranuras, c.f[0]);
            co_await g.loop(0x003AC22Cu);
        }
        if (FUN_003ABB10_suma(g, self, 100u)) {
            g.cycles(2);
            g.write32(self + seleccion_ranuras_historia::progreso_animacion, c.f[0]);
        }
        co_await g.loop(0x003AC098u);
        break;
    }

    case 30: {
        // Sigue solo si el metodo +24 del objeto de +80 y el de cada uno de la lista de +84 devuelven distinto de 0.
        bool listos = true;
        std::uint32_t en_80 = g.read32(self + seleccion_ranuras_historia::ranura_unica);
        g.cycles(3);
        if (en_80 != 0) {
            g.cycles(4);
            co_await g.invoke(metodo(en_80, 16u, 24u), 0x003ABCB4u, en_80);
            g.cycles(2);
            if (r[v0].d[0] == 0) {
                listos = false;
                g.cycles(1);
            }
        }
        const std::uint32_t lista = g.read32(self + seleccion_ranuras_historia::arreglo_ranuras);
        g.cycles(3);
        if (lista != 0) {
            const bool hay = g.read16(self + seleccion_ranuras_historia::cantidad_ranuras) != 0;
            g.cycles(4);
            if (hay) {
                g.cycles(1);
                for (std::uint32_t i = 0;;) {
                    const std::uint32_t obj = g.read32(self + seleccion_ranuras_historia::arreglo_ranuras) + i * 96u;
                    g.cycles(6);
                    co_await g.invoke(metodo(obj, 16u, 24u), 0x003ABCF8u, obj);
                    g.cycles(2);
                    if (r[v0].d[0] == 0) {
                        listos = false;
                        g.cycles(2);
                    }
                    const std::uint32_t cuantos = g.read16(self + seleccion_ranuras_historia::cantidad_ranuras);
                    g.cycles(5);
                    if (++i >= cuantos) {
                        break;
                    }
                    co_await g.loop(0x003ABCE0u);
                }
                g.cycles(1);
            }
        }
        g.cycles(2);
        if (!listos) {
            break;
        }
        en_80 = g.read32(self + seleccion_ranuras_historia::ranura_unica);
        g.cycles(3);
        if (en_80 != 0) {
            g.cycles(4);
            co_await g.invoke(metodo(en_80, 16u, 8u), 0x003ABD44u, en_80, 1u);
        }
        g.write32(self + seleccion_ranuras_historia::ranura_unica, 0u);
        g.cycles(5);
        co_await g.invoke(fn::destroy_new_array_00101F90, 0x003ABD58u, g.read32(self + seleccion_ranuras_historia::arreglo_ranuras), 0x0038F3E0u);
        g.write32(self + seleccion_ranuras_historia::arreglo_ranuras, 0u);
        g.cycles(3);
        co_await g.invoke(fn::story_slots_construct_and_build_arrays_003AC400, 0x003ABD64u, s0_seleccion_ranuras_historia);
        g.write8(self + seleccion_ranuras_historia::ranuras_construidas, 1u);
        g.write16(self, u16(g.read16(self) + 1u));
        g.cycles(5);
        [[fallthrough]];
    }

    case 31:
    case 40: {
        // El 40 resta a +72 y +100 hasta 0.0 y pasa a 1000; el 31 (y el 30 al seguir) les suma hasta 1.0 y pasa a 20.
        const bool baja = estado == 40;
        if (baja ? FUN_003ABB10_resta(g, self, 72u) : FUN_003ABB10_suma(g, self, 72u)) {
            g.cycles(2);
            g.write32(self + seleccion_ranuras_historia::progreso_ranuras, c.f[0]);
            co_await g.loop(baja ? 0x003ABE74u : 0x003ABDB4u);
        }
        if (baja ? FUN_003ABB10_resta(g, self, 100u) : FUN_003ABB10_suma(g, self, 100u)) {
            g.cycles(2);
            g.write32(self + seleccion_ranuras_historia::progreso_animacion, c.f[0]);
            co_await g.loop(baja ? 0x003ABEA4u : 0x003ABDF0u);
        }
        g.cycles(3);
        co_await g.invoke(fn::get_child_60_word_60_00379B10, baja ? 0x003ABEB0u : 0x003ABDFCu, global_68());
        g.cycles(2);
        co_await g.invoke(fn::u16_state_is_not_100_0037BE00, baja ? 0x003ABEB8u : 0x003ABE04u, r[v0].d[0]);
        g.cycles(2);
        if (r[v0].d[0] != 0) {
            break;
        }
        const std::uint32_t tope = baja ? 0u : 0x3F800000u;
        g.cycles(baja ? 6 : 7);
        if (!FUN_003ABB10_es(g, self, 72u, tope)) {
            break;
        }
        g.cycles(4);
        if (!FUN_003ABB10_es(g, self, 100u, tope)) {
            break;
        }
        g.cycles(3);
        g.write16(self, baja ? 1000u : 20u);
        break;
    }

    case 1000: {
        g.write8(self + seleccion_ranuras_historia::ventanas_visibles, 0u);
        g.cycles(3);
        for (std::uint32_t i = 0;;) {
            const std::uint32_t obj = g.read32(self + seleccion_ranuras_historia::arreglo_sprites) + i * 384u;
            g.cycles(6);
            co_await g.invoke(metodo(obj, 8u, 44u), 0x003ABF18u, obj);
            g.cycles(4);
            if (++i >= 3) {
                break;
            }
            co_await g.loop(0x003ABF00u);
        }
        g.write8(self + seleccion_ranuras_historia::ranuras_construidas, 0u);
        const std::uint32_t en_80 = g.read32(self + seleccion_ranuras_historia::ranura_unica);
        g.cycles(4);
        if (en_80 != 0) {
            g.cycles(4);
            co_await g.invoke(metodo(en_80, 16u, 20u), 0x003ABF48u, en_80);
        }
        const std::uint32_t lista = g.read32(self + seleccion_ranuras_historia::arreglo_ranuras);
        g.cycles(3);
        if (lista != 0) {
            const bool hay = g.read16(self + seleccion_ranuras_historia::cantidad_ranuras) != 0;
            g.cycles(4);
            if (hay) {
                g.cycles(1);
                for (std::uint32_t i = 0;;) {
                    const std::uint32_t obj = g.read32(self + seleccion_ranuras_historia::arreglo_ranuras) + i * 96u;
                    g.cycles(6);
                    co_await g.invoke(metodo(obj, 16u, 20u), 0x003ABF80u, obj);
                    const std::uint32_t cuantos = g.read16(self + seleccion_ranuras_historia::cantidad_ranuras);
                    g.cycles(5);
                    if (++i >= cuantos) {
                        break;
                    }
                    co_await g.loop(0x003ABF68u);
                }
                g.cycles(1);
            }
        }
        g.write16(self, u16(g.read16(self) + 1u));
        g.cycles(3);
        [[fallthrough]];
    }

    case 1001: {
        // Los tres de +68 primero; si alguno devuelve 0 no se pregunta al de +80 ni a los de +84.
        bool listos = true;
        g.cycles(3);
        for (std::uint32_t i = 0;;) {
            const std::uint32_t obj = g.read32(g.read32(self + seleccion_ranuras_historia::arreglo_sprites) + i * 384u + 12u);
            g.cycles(7);
            co_await g.invoke(metodo(obj, 16u, 24u), 0x003ABFCCu, obj);
            g.cycles(2);
            if (r[v0].d[0] == 0) {
                listos = false;
                g.cycles(1);
            }
            g.cycles(4);
            if (++i >= 3) {
                break;
            }
            co_await g.loop(0x003ABFB0u);
        }
        g.cycles(2);
        if (!listos) {
            break;
        }
        const std::uint32_t en_80 = g.read32(self + seleccion_ranuras_historia::ranura_unica);
        g.cycles(3);
        if (en_80 != 0) {
            g.cycles(4);
            co_await g.invoke(metodo(en_80, 16u, 24u), 0x003AC00Cu, en_80);
            g.cycles(2);
            if (r[v0].d[0] == 0) {
                listos = false;
                g.cycles(1);
            }
        }
        const std::uint32_t lista = g.read32(self + seleccion_ranuras_historia::arreglo_ranuras);
        g.cycles(3);
        if (lista != 0) {
            const bool hay = g.read16(self + seleccion_ranuras_historia::cantidad_ranuras) != 0;
            g.cycles(4);
            if (hay) {
                g.cycles(1);
                for (std::uint32_t i = 0;;) {
                    const std::uint32_t obj = g.read32(self + seleccion_ranuras_historia::arreglo_ranuras) + i * 96u;
                    g.cycles(6);
                    co_await g.invoke(metodo(obj, 16u, 24u), 0x003AC050u, obj);
                    g.cycles(2);
                    if (r[v0].d[0] == 0) {
                        listos = false;
                        g.cycles(2);
                    }
                    const std::uint32_t cuantos = g.read16(self + seleccion_ranuras_historia::cantidad_ranuras);
                    g.cycles(5);
                    if (++i >= cuantos) {
                        break;
                    }
                    co_await g.loop(0x003AC038u);
                }
                g.cycles(1);
            }
        }
        g.cycles(2);
        if (!listos) {
            break;
        }
        g.cycles(2);
        co_await g.invoke(fn::first_target_word_48_is_four_003AE660, 0x003AC088u, g.read32(self + seleccion_ranuras_historia::tarea_hija));
        g.cycles(2);
        if (r[v0].d[0] != 0) {
            g.cycles(2);
            co_await g.invoke(fn::call_136980_if_set_then_136cf0_00136940, 0x003AC098u, s0_seleccion_ranuras_historia);
        }
        break;
    }

    default:
        g.cycles(1);
        break;
    }

    g.cycles(3);
    co_await g.invoke(fn::story_map_icon_windows_refresh_003AC7C0, 0x003AC0A4u, s0_seleccion_ranuras_historia);
    g.cycles(2);
    co_await g.invoke(fn::apply_value_003AC2B0, 0x003AC0ACu, s0_seleccion_ranuras_historia);
    g.cycles(8);
    co_return r[v0].d[0];
}

}  // namespace
