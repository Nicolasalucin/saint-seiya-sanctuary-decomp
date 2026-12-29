// mode_select: funciones limpias que llaman a otras del juego (corrutinas con Guest, como las de
// core_engine_tasks.cpp). Lo incluye overrides.cpp; el despacho (start con el marco del original), is_clean y los
// retornos en kCleanReturns estan alla. Registros: v0, v1 y f0 quedan como en el original. Los argumentos que el
// original pone antes de llamar se ponen igual; los que no toca quedan como los dejo la llamada anterior (o quien
// llamo). Los destinos sin nombre van por su direccion.
// l59-l87 (2026-12-15, pc2).

namespace {

// FUN_00271400: llama a destruct_002685F0 con el objeto global (gp - 28972) y a1 = 1; despues borra el global.
Task release_global_00271400(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t slot = c.r[gp].w[0] - gp_::puntero_objeto_seleccion_modo;
    g.cycles(5);
    co_await g.invoke(fn::destruct_002685F0, 0x00271414u, g.read32(slot), 1u);
    g.write32(slot, 0u);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_002686D0: file_request_construct_00154D40 sobre a0, pone en cero +20, +24, +28 (palabras) y +32 (media
// palabra); devuelve a0.
Task request_construct_clear_2686d0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t object = u32(self);
    g.cycles(5);
    co_await g.invoke(fn::file_request_construct_00154D40, 0x002686E4u);
    g.write32(object + 20u, 0u);
    c.r[v0].d[0] = self;
    g.write32(object + 24u, 0u);
    g.write32(object + 28u, 0u);
    g.write16(object + 32u, 0u);
    g.cycles(9);
    co_return c.r[v0].d[0];
}

// FUN_0019CFA0: task_construct_00136ED0(a0, 1536) y despues las tablas 0x004BDA20 (+56), 0x004BDA28 (+20) y
// 0x004BDA34 (+36); borra +60. Devuelve a0.
Task task_construct_vtables_19cfa0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t object = u32(self);
    li(c, a1, 1536u);
    g.cycles(6);
    co_await g.invoke(fn::task_construct_00136ED0, 0x0019CFB8u);
    g.write32(object + objeto_poseedor_pasos::tabla_virtual_tercera, 0x004BDA20u);
    g.write32(object + objeto_poseedor_pasos::tabla_virtual, 0x004BDA28u);
    g.write32(object + objeto_poseedor_pasos::tabla_virtual_secundaria, dato::tv_objeto_poseedor_pasos);
    g.write32(object + objeto_poseedor_pasos::objeto_poseido, 0u);
    li(c, v1, dato::tv_objeto_poseedor_pasos);
    c.r[v0].d[0] = self;
    g.cycles(15);
    co_return c.r[v0].d[0];
}

// table32_destroy_delete_001986C0 y table32_destroy_delete_00198720 (destructores): si a0 no es nulo ponen table en +32, llaman a target(a0, 0) y, si la
// media palabra a1 es positiva, liberan a0 con operator_delete_00100400. Devuelven a0.
Task table32_destroy_delete(Guest &g, std::uint32_t table, std::uint32_t target, std::uint32_t back,
                            std::uint32_t back_delete) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    g.cycles(7);
    if (self != 0ull) {
        li(c, v0, table);
        g.write32(u32(self) + 32u, table);
        c.r[a1].d[0] = 0ull;
        g.cycles(5);
        co_await g.invoke(target, back);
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
// FUN_001986C0: tabla 0x004BD7B0 y destroy_00329AF0.
Task table32_destroy_delete_1986c0(Guest &g) {
    return table32_destroy_delete(g, dato::tv_bloque_vec4_principal, 0x00329AF0u, 0x001986F0u, 0x00198708u);
}
// FUN_00198720: tabla 0x004BD7D0 y destroy_00329BB0.
Task table32_destroy_delete_198720(Guest &g) {
    return table32_destroy_delete(g, dato::tv_bloque_vec4_secundaria, 0x00329BB0u, 0x00198750u, 0x00198768u);
}

// Constructores de mode_select: task_construct_00136ED0(a0, size) y las tablas t56 (+56), t56 + 8 (+20) y t56 + 20
// (+36). words borra palabras (bit n = desplazamiento 4n), bytes borra bytes (bit n = desplazamiento 64 + n) y, si
// extra_off no es cero, guarda extra en esa palabra. v1 queda con v1_end y v0 con a0, que es lo que devuelven.
Task ms_construct_tables(Guest &g, std::uint32_t back, std::uint32_t size, std::uint32_t t56, std::uint32_t words,
                         std::uint64_t bytes, std::uint32_t extra_off, std::uint32_t extra, std::uint32_t v1_end) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t object = u32(self);
    li(c, a1, size);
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
        stores += 3u;
    }
    li(c, v1, v1_end);
    c.r[v0].d[0] = self;
    g.cycles(14u + stores);
    co_return c.r[v0].d[0];
}

// FUN_00362D40: tablas 0x004CE940; borra +60 a +84, +92 y +100 y los bytes +88 y +96.
Task ms_construct_tables_362d40(Guest &g) {
    constexpr std::uint32_t words = (1u << 15) | (1u << 16) | (1u << 17) | (1u << 18) | (1u << 19) | (1u << 20) |
                                    (1u << 21) | (1u << 23) | (1u << 25);
    return ms_construct_tables(g, 0x00362D58u, 1536u, 0x004CE940u, words, (1ull << 24) | (1ull << 32), 0u, 0u,
                               dato::tv_estado_con_arreglos);
}
// FUN_00363DB0: tamano 2560, tablas 0x004CE9E0; borra +60 a +80, +88 y +92 y pone 0x004B97A0 en +84 (queda en v1).
Task ms_construct_tables_363db0(Guest &g) {
    constexpr std::uint32_t words = (1u << 15) | (1u << 16) | (1u << 17) | (1u << 18) | (1u << 19) | (1u << 20) |
                                    (1u << 22) | (1u << 23);
    return ms_construct_tables(g, 0x00363DC8u, 2560u, 0x004CE9E0u, words, 0ull, 84u, dato::tv_angulo, dato::tv_angulo);
}

// Destructores de mode_select: si a0 no es nulo ponen las tablas t56 (+56), t56 + 8 (+20) y t56 + 20 (+36), llaman
// a target (a0 y a1 como llegan) y a task_destruct_00136DC0(a0, 0) y, si la media palabra a1 es positiva, liberan a0
// con operator_delete_00100400. Devuelven a0.
Task ms_destruct_tables(Guest &g, std::uint32_t t56, std::uint32_t target, std::uint32_t back,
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
// FUN_0018C260: tablas 0x004BD760 y release_slots_0018C0C0.
Task ms_destruct_tables_18c260(Guest &g) {
    return ms_destruct_tables(g, 0x004BD760u, 0x0018C0C0u, 0x0018C2A4u, 0x0018C2B0u, 0x0018C2C8u);
}
// FUN_0018F2F0: tablas 0x004BD7F0 y release_all_0018F080.
Task ms_destruct_tables_18f2f0(Guest &g) {
    return ms_destruct_tables(g, 0x004BD7F0u, 0x0018F080u, 0x0018F334u, 0x0018F340u, 0x0018F358u);
}

// FUN_00192560: tablas 0x004BD840 y release_all_001923C0.
Task ms_destruct_tables_192560(Guest &g) {
    return ms_destruct_tables(g, 0x004BD840u, 0x001923C0u, 0x001925A4u, 0x001925B0u, 0x001925C8u);
}
// FUN_00362AF0: tablas 0x004CE940 y release_members_00362B70.
Task ms_destruct_tables_362af0(Guest &g) {
    return ms_destruct_tables(g, 0x004CE940u, 0x00362B70u, 0x00362B34u, 0x00362B40u, 0x00362B58u);
}
// FUN_00365710: tablas 0x004CEA30 y release_parts_00365590.
Task ms_destruct_tables_365710(Guest &g) {
    return ms_destruct_tables(g, 0x004CEA30u, 0x00365590u, 0x00365754u, 0x00365760u, 0x00365778u);
}
// Destructores de mode_select con peticion: como ms_destruct_tables pero entre target y task_destruct_00136DC0
// cierra la peticion de archivo en a0 + req con file_request_destruct_00154CD0(a0 + req, -1).
Task ms_destruct_tables_request(Guest &g, std::uint32_t t56, std::uint32_t target, std::uint32_t req, std::uint32_t back,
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
// FUN_0019CC60: tablas 0x004BD9D0, release_members_0019CB60 y peticion en a0 + 76.
Task ms_destruct_tables_request_19cc60(Guest &g) {
    return ms_destruct_tables_request(g, 0x004BD9D0u, 0x0019CB60u, 76u, 0x0019CCA4u, 0x0019CCB0u, 0x0019CCBCu, 0x0019CCD4u);
}
// FUN_00268090: tablas 0x004CAB70, mode_screen_release_00267CB0 y peticion en a0 + 364.
Task ms_destruct_tables_request_268090(Guest &g) {
    return ms_destruct_tables_request(g, 0x004CAB70u, 0x00267CB0u, 364u, 0x002680D4u, 0x002680E0u, 0x002680ECu, 0x00268104u);
}

// FUN_00271360: task_construct_00136ED0(a0, 1536), primero las tablas 0x004C36C0 (+56, +20, +36) y despues las
// definitivas 0x004CABC0 (+56), 0x004CABC8 (+20) y 0x004CABD4 (+36); borra la media palabra +60, las palabras
// +64 a +84 y +92 y deja -3 en la media palabra +96. Devuelve a0.
Task title_screen_construct_00271360(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t object = u32(self);
    li(c, a1, 1536u);
    g.cycles(6);
    co_await g.invoke(fn::task_construct_00136ED0, 0x00271378u);
    g.write32(object + tarea_con_estado::tabla_virtual, dato::tv_capa_de_pantalla);
    g.write32(object + tarea_con_estado::tabla_virtual_secundaria, dato::tv_tarea_con_base_comun);
    g.write32(object + tarea_con_estado::tabla_virtual_terciaria, dato::tv_tarea_hija_de_pantallas);
    g.write16(object + tarea_con_estado::subpaso, 0u);
    g.write32(object + tarea_con_estado::tabla_virtual, 0x004CABC0u);
    g.write32(object + tarea_con_estado::tabla_virtual_secundaria, 0x004CABC8u);
    g.write32(object + tarea_con_estado::tabla_virtual_terciaria, dato::tv_tarea_con_estado);
    for (std::uint32_t off : {64u, 68u, 72u, 76u, 80u, 84u, 92u}) g.write32(object + off, 0u);
    g.write16(object + 96u, 0xFFFDu);
    li(c, a0, dato::tv_tarea_con_estado);
    li(c, v1, 0xFFFFFFFDu);
    c.r[v0].d[0] = self;
    g.cycles(33);
    co_return c.r[v0].d[0];
}

// FUN_0026FB50: pone en cero +16, +20, +40, +44, +92, +100, +108, +116 a +136 y +144 a +152, la tabla 0x004B97A0
// en +96, +104 y +112 y 1.0f en +140 y +156; reinicia las animaciones de color de a0 + 160 y a0 + 240 con
// color_animation_reset_00223550 y borra +24 a +36. Devuelve a0.
Task color_pair_construct_26fb50(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t object = u32(self);
    li(c, v1, dato::tv_angulo);
    li(c, v0, f32(1.0f));
    for (std::uint32_t off : {16u, 20u, 40u, 44u}) g.write32(object + off, 0u);
    for (std::uint32_t off : {96u, 104u, 112u}) {
        g.write32(object + off, dato::tv_angulo);
        g.write32(object + off - 4u, 0u);
    }
    for (std::uint32_t off : {116u, 120u, 128u, 132u, 136u, 144u, 148u, 152u}) g.write32(object + off, 0u);
    g.write32(object + 140u, f32(1.0f));
    g.write32(object + 156u, f32(1.0f));
    g.cycles(29);
    co_await g.invoke(fn::color_animation_reset_00223550, 0x0026FBC4u, object + 160u);
    g.cycles(2);
    co_await g.invoke(fn::color_animation_reset_00223550, 0x0026FBCCu, object + 240u);
    for (std::uint32_t off : {24u, 28u, 32u, 36u}) g.write32(object + off, 0u);
    c.r[v0].d[0] = self;
    g.cycles(9);
    co_return c.r[v0].d[0];
}

// FUN_00222A30: task_construct_00136ED0(a0, 1536), tablas 0x004C36C0 y despues 0x004C3660 (+56), 0x004C3668 (+20)
// y 0x004C3674 (+36); borra la media palabra +60, el byte +64, las palabras +68, +72 y +96 a +116 y las medias
// palabras +120 a +128. Devuelve a0.
Task thousand_day_war_construct_00222A30(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t object = u32(self);
    li(c, a1, 1536u);
    g.cycles(6);
    co_await g.invoke(fn::task_construct_00136ED0, 0x00222A48u);
    g.write32(object + menu_carga_archivos::tabla_virtual_capa, dato::tv_capa_de_pantalla);
    g.write32(object + menu_carga_archivos::tabla_virtual_tarea_base, dato::tv_tarea_con_base_comun);
    g.write32(object + menu_carga_archivos::tabla_virtual, dato::tv_tarea_hija_de_pantallas);
    g.write16(object + menu_carga_archivos::paso, paso_menu_carga::prepara);
    g.write32(object + menu_carga_archivos::tabla_virtual_capa, 0x004C3660u);
    g.write32(object + menu_carga_archivos::tabla_virtual_tarea_base, 0x004C3668u);
    g.write32(object + menu_carga_archivos::tabla_virtual, dato::tv_menu_carga_archivos);
    g.write8(object + menu_carga_archivos::bandera_al_reiniciar, 0u);
    for (std::uint32_t off : {68u, 72u, 96u, 100u, 104u, 108u, 112u, 116u}) g.write32(object + off, 0u);
    for (std::uint32_t off : {122u, 120u, 126u, 128u}) g.write16(object + off, 0u);
    li(c, a0, 0x004C3668u);
    li(c, v1, dato::tv_menu_carga_archivos);
    c.r[v0].d[0] = self;
    g.cycles(37);
    co_return c.r[v0].d[0];
}

// owned_destruct_0019CF00 (destructor): si a0 no es nulo repone las tablas 0x004BDA20, libera el objeto +60 con su metodo +44
// (a1 = 1) y lo pone en cero, llama a task_destruct_00136DC0(a0, 0) y, si la media palabra a1 es positiva, libera
// a0 con operator_delete_00100400. Devuelve a0.
Task owned_destruct_19cf00(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    const std::uint32_t object = u32(self);
    g.cycles(7);
    if (self != 0ull) {
        g.write32(object + objeto_poseedor_pasos::tabla_virtual_tercera, 0x004BDA20u);
        g.write32(object + objeto_poseedor_pasos::tabla_virtual, 0x004BDA28u);
        g.write32(object + objeto_poseedor_pasos::tabla_virtual_secundaria, dato::tv_objeto_poseedor_pasos);
        li(c, v1, 0x004BDA28u);
        li(c, v0, dato::tv_objeto_poseedor_pasos);
        li(c, a0, g.read32(object + objeto_poseedor_pasos::objeto_poseido));
        g.cycles(12);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + 56u) + 44u);
            g.cycles(4);
            co_await g.invoke(method, 0x0019CF5Cu, c.r[a0].d[0], 1u);
        }
        g.cycles(4);
        g.write32(object + objeto_poseedor_pasos::objeto_poseido, 0u);
        co_await g.invoke(fn::task_destruct_00136DC0, 0x0019CF6Cu, self, 0u);
        c.r[v0].d[0] = u64(i64(i16(flags)));
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, 0x0019CF84u, self);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_00194720: fija los tres ejes de a0 desde f12, f13 y f14: para cada eje resta el valor actual (get_float_at_16_00194860,
// get_float_at_20_00194830, get_float_at_24_00194820) y lo pasa a set_float_array_element_at_56_00194840(a0, eje); luego los guarda con set_and_return_float_at_32_00194810, set_and_return_float_at_36_00194800 y
// set_and_return_float_at_40_001947F0. Borra +48, guarda f15 en +52 y activa el bit 2 del byte de banderas.
Task set_axes_00194720(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t object = u32(self);
    const std::uint32_t x = c.f[12];
    const std::uint32_t y = c.f[13];
    const std::uint32_t z = c.f[14];
    const std::uint32_t w = c.f[15];
    g.cycles(13);
    co_await g.invoke(fn::get_float_at_16_00194860, 0x00194754u);
    c.f[12] = fp::ee::sub(c.fcr31, x, c.f[0]);
    g.cycles(4);
    co_await g.invoke(fn::set_float_array_element_at_56_00194840, 0x00194764u, self, 0u);
    g.cycles(2);
    co_await g.invoke(fn::get_float_at_20_00194830, 0x0019476Cu, self);
    c.f[12] = fp::ee::sub(c.fcr31, y, c.f[0]);
    g.cycles(4);
    co_await g.invoke(fn::set_float_array_element_at_56_00194840, 0x0019477Cu, self, 1u);
    g.cycles(2);
    co_await g.invoke(fn::get_float_at_24_00194820, 0x00194784u, self);
    c.f[12] = fp::ee::sub(c.fcr31, z, c.f[0]);
    g.cycles(4);
    co_await g.invoke(fn::set_float_array_element_at_56_00194840, 0x00194794u, self, 2u);
    c.f[12] = x;
    g.cycles(3);
    co_await g.invoke(fn::set_and_return_float_at_32_00194810, 0x001947A0u, self);
    c.f[12] = y;
    g.cycles(3);
    co_await g.invoke(fn::set_and_return_float_at_36_00194800, 0x001947ACu, self);
    c.f[12] = z;
    g.cycles(3);
    co_await g.invoke(fn::set_and_return_float_at_40_001947F0, 0x001947B8u, self);
    g.write32(object + 48u, 0u);
    g.write32(object + 52u, w);
    c.r[v1].d[0] = g.read8(object) | 2ull;
    g.write8(object, u8(c.r[v1].w[0]));
    g.cycles(13);
    co_return c.r[v0].d[0];
}

// color_quad_destruct_00198980 (destructor): si a0 no es nulo repone las tablas 0x004BD930, llama a release_all_00198470(a0, a1), detiene
// las animaciones de color +496, +336, +256 y +176 con delete_if_flag_00223500(.., -1), llama a task_destruct_00136DC0(a0, 0)
// y, si la media palabra a1 es positiva, libera a0. Devuelve a0.
Task color_quad_destruct_198980(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    const std::uint32_t object = u32(self);
    g.cycles(7);
    if (self != 0ull) {
        g.write32(object + menu_seleccion_deslizante::tabla_virtual_tercera, 0x004BD930u);
        g.write32(object + menu_seleccion_deslizante::tabla_virtual, 0x004BD938u);
        g.write32(object + menu_seleccion_deslizante::tabla_virtual_secundaria, dato::tv_menu_seleccion_deslizante);
        li(c, v1, 0x004BD938u);
        li(c, v0, dato::tv_menu_seleccion_deslizante);
        g.cycles(10);
        co_await g.invoke(fn::release_all_00198470, 0x001989C4u);
        g.cycles(3);
        co_await g.invoke(fn::delete_if_flag_00223500, 0x001989D0u, object + menu_seleccion_deslizante::animacion_color_4, 0xFFFFFFFFFFFFFFFFull);
        g.cycles(3);
        co_await g.invoke(fn::delete_if_flag_00223500, 0x001989DCu, object + menu_seleccion_deslizante::animacion_color_3, 0xFFFFFFFFFFFFFFFFull);
        g.cycles(3);
        co_await g.invoke(fn::delete_if_flag_00223500, 0x001989E8u, object + menu_seleccion_deslizante::animacion_color_2, 0xFFFFFFFFFFFFFFFFull);
        g.cycles(3);
        co_await g.invoke(fn::delete_if_flag_00223500, 0x001989F4u, object + menu_seleccion_deslizante::animacion_color_1, 0xFFFFFFFFFFFFFFFFull);
        g.cycles(3);
        co_await g.invoke(fn::task_destruct_00136DC0, 0x00198A00u, self, 0u);
        c.r[v0].d[0] = u64(i64(i16(flags)));
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, 0x00198A18u, self);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// destruct_base_0026FC30 (destructor): si a0 no es nulo repone las tablas 0x004CABC0, llama a release_members_00270DD0(a0, a1), repone
// las tablas base 0x004C36C0, llama a task_destruct_00136DC0(a0, 0) y, si la media palabra a1 es positiva, libera
// a0 con operator_delete_00100400. Devuelve a0.
Task destruct_base_26fc30(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    const std::uint32_t object = u32(self);
    g.cycles(7);
    if (self != 0ull) {
        g.write32(object + tarea_con_estado::tabla_virtual, 0x004CABC0u);
        g.write32(object + tarea_con_estado::tabla_virtual_secundaria, 0x004CABC8u);
        g.write32(object + tarea_con_estado::tabla_virtual_terciaria, dato::tv_tarea_con_estado);
        li(c, v1, 0x004CABC8u);
        li(c, v0, dato::tv_tarea_con_estado);
        g.cycles(10);
        co_await g.invoke(fn::release_members_00270DD0, 0x0026FC74u);
        g.cycles(2);
        g.write32(object + tarea_con_estado::tabla_virtual, dato::tv_capa_de_pantalla);
        g.write32(object + tarea_con_estado::tabla_virtual_secundaria, dato::tv_tarea_con_base_comun);
        g.write32(object + tarea_con_estado::tabla_virtual_terciaria, dato::tv_tarea_hija_de_pantallas);
        li(c, v1, dato::tv_tarea_con_base_comun);
        li(c, v0, dato::tv_tarea_hija_de_pantallas);
        g.cycles(12);
        co_await g.invoke(fn::task_destruct_00136DC0, 0x0026FCACu, self, 0u);
        c.r[v0].d[0] = u64(i64(i16(flags)));
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, 0x0026FCC4u, self);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_00270F30: destructor; pone las tablas 0x4CAD90/0x4CAD98/0x4CADA4, libera +80 y +84 con destroy_new_array_00101F90
// (destructores 0x3AFE90 y 0x14D560), borra +76, pone las tablas base 0x4C36C0/0x4C36C8/0x4C36D4 y llama a
// task_destruct_00136DC0(self, 0); si la media palabra con signo a1 es positiva libera self con operator_delete_00100400.
Task destruct_00270F30(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = u32(self);
    const std::uint32_t flag = c.r[a1].w[0];
    g.cycles(7);
    if (self != 0ull) {
        li(c, v0, 0x004CAD90u);
        li(c, v1, 0x004CAD98u);
        g.write32(object + tarea_menu_con_capa::tabla_virtual, c.r[v0].w[0]);
        g.write32(object + tarea_menu_con_capa::tabla_virtual_base_1, c.r[v1].w[0]);
        li(c, v0, dato::tv_tarea_menu_con_capa);
        g.write32(object + tarea_menu_con_capa::tabla_virtual_base_2, c.r[v0].w[0]);
        li(c, a0, g.read32(object + tarea_menu_con_capa::arreglo_entradas));
        g.cycles(13);
        li(c, a1, 0x003AFE90u);
        co_await g.invoke(fn::destroy_new_array_00101F90, 0x00270F80u);
        g.write32(object + tarea_menu_con_capa::arreglo_entradas, 0u);
        li(c, a0, g.read32(object + tarea_menu_con_capa::arreglo_texturas));
        g.cycles(5);
        li(c, a1, 0x0014D560u);
        co_await g.invoke(fn::destroy_new_array_00101F90, 0x00270F94u);
        g.write32(object + tarea_menu_con_capa::arreglo_texturas, 0u);
        g.cycles(3);
        g.write32(object + tarea_menu_con_capa::referencia_liberable, 0u);
        li(c, v0, dato::tv_capa_de_pantalla);
        li(c, v1, dato::tv_tarea_con_base_comun);
        g.write32(object + tarea_menu_con_capa::tabla_virtual, c.r[v0].w[0]);
        c.r[a0].d[0] = self;
        g.write32(object + tarea_menu_con_capa::tabla_virtual_base_1, c.r[v1].w[0]);
        li(c, v0, dato::tv_tarea_hija_de_pantallas);
        c.r[a1].d[0] = 0ull;
        g.cycles(12);
        g.write32(object + tarea_menu_con_capa::tabla_virtual_base_2, c.r[v0].w[0]);
        co_await g.invoke(fn::task_destruct_00136DC0, 0x00270FD0u);
        c.r[v0].d[0] = u64(i64(i16(flag)));
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            c.r[a0].d[0] = self;
            co_await g.invoke(fn::operator_delete_00100400, 0x00270FE8u);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_00363450: destructor; pone las tablas 0x4CE990/0x4CE998/0x4CE9A4, libera los 60 punteros desde +64 (metodo
// +8 de la tabla +8, con a1 = 1) dejandolos en 0 y llama a task_destruct_00136DC0(self, 0); si la media palabra con signo a1
// es positiva libera self con operator_delete_00100400.
Task destruct_00363450(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = u32(self);
    const std::uint32_t flag = c.r[a1].w[0];
    g.cycles(9);
    if (self != 0ull) {
        li(c, v0, 0x004CE990u);
        li(c, v1, 0x004CE998u);
        g.write32(object + seleccion_modo_flotante::tabla_virtual_unidad, c.r[v0].w[0]);
        g.write32(object + seleccion_modo_flotante::tabla_virtual_caja, c.r[v1].w[0]);
        li(c, v0, dato::tv_seleccion_modo_flotante);
        g.write32(object + seleccion_modo_flotante::tabla_virtual, c.r[v0].w[0]);
        g.cycles(11);
        for (std::uint32_t i = 0u;;) {
            const std::uint32_t entry = object + i * 4u + 64u;
            li(c, a0, g.read32(entry));
            g.cycles(3);
            if (c.r[a0].d[0] != 0ull) {
                const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + 8u) + 8u);
                g.cycles(4);
                li(c, a1, 1u);
                co_await g.invoke(method, 0x003634BCu);
                g.cycles(1);
            }
            ++i;
            g.write32(entry, 0u);
            c.r[v0].d[0] = i < 60u ? 1ull : 0ull;
            g.cycles(5);
            if (i >= 60u) {
                break;
            }
            co_await g.loop(0x003634A0u);
        }
        c.r[a0].d[0] = self;
        g.cycles(3);
        c.r[a1].d[0] = 0ull;
        co_await g.invoke(fn::task_destruct_00136DC0, 0x003634E0u);
        c.r[v0].d[0] = u64(i64(i16(flag)));
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            c.r[a0].d[0] = self;
            co_await g.invoke(fn::operator_delete_00100400, 0x003634F8u);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(8);
    co_return c.r[v0].d[0];
}

// FUN_00198A30: constructor; task_construct_00136ED0(self, 1536), pone las tablas 0x4BD930/0x4BD938/0x4BD944, borra los
// campos +60..+132, construye los bloques +176, +256, +336 y +496 con color_animation_reset_00223550, pone la tabla 0x4B97A0 en +432 y
// +440, dos vectores (0, 0, 0, 1.0) en +448 y +464, y borra +576..+588, +120, +124, +76 y +80.
Task construct_198a30(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = u32(self);
    li(c, a1, 1536u);
    g.cycles(6);
    co_await g.invoke(fn::task_construct_00136ED0, 0x00198A48u);
    li(c, v0, 0x004BD930u);
    li(c, v1, 0x004BD938u);
    g.write32(object + menu_seleccion_deslizante::tabla_virtual_tercera, c.r[v0].w[0]);
    li(c, a0, object + menu_seleccion_deslizante::animacion_color_1);
    g.write32(object + menu_seleccion_deslizante::tabla_virtual, c.r[v1].w[0]);
    li(c, v0, dato::tv_menu_seleccion_deslizante);
    g.write32(object + menu_seleccion_deslizante::tabla_virtual_secundaria, c.r[v0].w[0]);
    for (const std::uint32_t off : {60u, 64u, 68u, 72u, 108u, 112u, 116u, 128u}) {
        g.write32(object + off, 0u);
    }
    g.cycles(20);
    g.write32(object + menu_seleccion_deslizante::sprite_compuesto_2, 0u);
    co_await g.invoke(fn::color_animation_reset_00223550, 0x00198A98u);
    g.cycles(2);
    li(c, a0, object + menu_seleccion_deslizante::animacion_color_2);
    co_await g.invoke(fn::color_animation_reset_00223550, 0x00198AA0u);
    g.cycles(2);
    li(c, a0, object + menu_seleccion_deslizante::animacion_color_3);
    co_await g.invoke(fn::color_animation_reset_00223550, 0x00198AA8u);
    li(c, v1, dato::tv_angulo);
    li(c, v0, f32(1.0f));
    li(c, a0, object + menu_seleccion_deslizante::animacion_color_4);
    g.write32(object + 432u, dato::tv_angulo);
    g.write32(object + 428u, 0u);
    g.write32(object + 440u, dato::tv_angulo);
    g.write32(object + 436u, 0u);
    g.write32(object + 448u, 0u);
    g.write32(object + 452u, 0u);
    g.write32(object + 456u, 0u);
    g.write32(object + 460u, f32(1.0f));
    g.write32(object + 464u, 0u);
    g.write32(object + 468u, 0u);
    g.write32(object + 472u, 0u);
    g.cycles(17);
    g.write32(object + 476u, f32(1.0f));
    co_await g.invoke(fn::color_animation_reset_00223550, 0x00198AECu);
    c.r[v0].d[0] = self;
    for (const std::uint32_t off : {576u, 580u, 584u, 588u, 120u, 124u, 76u, 80u}) {
        g.write32(object + off, 0u);
    }
    g.cycles(13);
    co_return c.r[v0].d[0];
}

// FUN_0019CB60: libera los miembros del modo: +68 (release_all_0019D1E0 y operator_delete_00100400), +96, +108, +112 y
// +116 con operator_delete_array_00100380, +120 (tabla 0x004BD310 en +388, metodo +24 de la tabla +72 sobre +64,
// destruct_0014AC40(+64, -1), byte +384 = 0 y operator_delete_00100400), +60 (metodo +44 de la tabla +56, a1 = 1) y
// +100 (metodo +8 de la tabla +16, a1 = 1). Cada campo queda en cero. v0 queda como lo deja la ultima llamada.
Task release_members_0019CB60(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = u32(g.arg(0));
    std::uint64_t member = word(g.read32(object + 68u));
    g.cycles(7);
    if (member != 0ull) {
        g.cycles(2);
        c.r[a0].d[0] = member;
        co_await g.invoke(fn::release_all_0019D1E0, 0x0019CB84u);
        g.cycles(2);
        c.r[a0].d[0] = member;
        co_await g.invoke(fn::operator_delete_00100400, 0x0019CB8Cu);
    }
    g.write32(object + 68u, 0u);
    g.cycles(3);
    li(c, a0, g.read32(object + 96u));
    co_await g.invoke(fn::operator_delete_array_00100380, 0x0019CB98u);
    g.write32(object + 96u, 0u);
    g.cycles(3);
    li(c, a0, g.read32(object + 108u));
    co_await g.invoke(fn::operator_delete_array_00100380, 0x0019CBA4u);
    g.write32(object + 108u, 0u);
    g.cycles(3);
    li(c, a0, g.read32(object + 112u));
    co_await g.invoke(fn::operator_delete_array_00100380, 0x0019CBB0u);
    g.write32(object + 112u, 0u);
    member = word(g.read32(object + 120u));
    g.cycles(4);
    if (member != 0ull) {
        const std::uint32_t box = u32(member);
        li(c, v0, dato::tv_caja_ventana);
        g.write32(box + 388u, c.r[v0].w[0]);
        const std::uint32_t method = g.read32(g.read32(box + 72u) + 24u);
        g.cycles(7);
        li(c, a0, box + 64u);
        co_await g.invoke(method, 0x0019CBDCu);
        li(c, a0, box + 64u);
        c.r[a1].d[0] = 0xFFFFFFFFFFFFFFFFull;
        g.cycles(4);
        g.write8(box + 384u, 0u);
        co_await g.invoke(fn::destruct_0014AC40, 0x0019CBECu);
        g.cycles(2);
        c.r[a0].d[0] = member;
        co_await g.invoke(fn::operator_delete_00100400, 0x0019CBF4u);
    }
    g.write32(object + 120u, 0u);
    li(c, a0, g.read32(object + 60u));
    g.cycles(4);
    if (c.r[a0].d[0] != 0ull) {
        const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + 56u) + 44u);
        g.cycles(4);
        li(c, a1, 1u);
        co_await g.invoke(method, 0x0019CC14u);
    }
    g.write32(object + 60u, 0u);
    g.cycles(3);
    li(c, a0, g.read32(object + 116u));
    co_await g.invoke(fn::operator_delete_array_00100380, 0x0019CC20u);
    g.write32(object + 116u, 0u);
    li(c, a0, g.read32(object + 100u));
    g.cycles(4);
    if (c.r[a0].d[0] != 0ull) {
        const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + 16u) + 8u);
        g.cycles(4);
        li(c, a1, 1u);
        co_await g.invoke(method, 0x0019CC40u);
    }
    g.write32(object + 100u, 0u);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_0026E5D0: borra +4/+8/+12/+176, pone dos filas de escala (+208..+236 con 1.0 en +220 y +236) y la tabla
// 0x004B97A0 en +248 y +256, inicia +272 con color_animation_reset_00223550 y borra +352/+356/+364/+380 y las tres listas de
// 13 palabras desde +16, +68 y +120 (dos vueltas de seis y una suelta; el bucle avanza a0 de 6 en 6 y v1 de 24 en 24, como el original). Devuelve self.
Task init_state_26e5d0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t object = u32(self);
    li(c, v0, dato::tv_angulo);
    li(c, v1, f32(1.0f));
    for (const std::uint32_t off : {4u, 8u, 12u, 176u, 208u, 212u, 216u}) {
        g.write32(object + off, 0u);
    }
    g.write32(object + 220u, c.r[v1].w[0]);
    g.write32(object + 224u, 0u);
    g.write32(object + 228u, 0u);
    g.write32(object + 232u, 0u);
    g.write32(object + 236u, c.r[v1].w[0]);
    g.write32(object + 248u, c.r[v0].w[0]);
    g.write32(object + 244u, 0u);
    g.write32(object + 256u, c.r[v0].w[0]);
    g.write32(object + 252u, 0u);
    g.cycles(25);
    li(c, a0, object + 272u);
    co_await g.invoke(fn::color_animation_reset_00223550, 0x0026E634u);
    g.write32(object + 352u, 0u);
    c.r[a0].d[0] = 0ull;
    g.write32(object + 356u, 0u);
    c.r[v1].d[0] = self;
    g.write32(object + 364u, 0u);
    g.write32(object + 380u, 0u);
    g.cycles(6);
    bool again;
    do {
        const std::uint32_t row = c.r[v1].w[0];
        li(c, a0, c.r[a0].w[0] + 6u);
        c.r[v0].d[0] = c.r[a0].sd[0] < 7 ? 1ull : 0ull;
        for (std::uint32_t off = 0u; off < 24u; off += 4u) {
            g.write32(row + 16u + off, 0u);
            g.write32(row + 68u + off, 0u);
            g.write32(row + 120u + off, 0u);
        }
        g.cycles(22);
        again = c.r[v0].d[0] != 0ull;
        li(c, v1, row + 24u);
        if (again) {
            co_await g.loop(0x0026E64Cu);
        }
    } while (again);
    li(c, v1, c.r[a0].w[0] << 2);
    c.r[v0].d[0] = self;
    li(c, v1, c.r[v1].w[0] + object);
    g.write32(c.r[v1].w[0] + 16u, 0u);
    g.write32(c.r[v1].w[0] + 68u, 0u);
    g.write32(c.r[v1].w[0] + 120u, 0u);
    g.cycles(10);
    co_return c.r[v0].d[0];
}

// Destructores de capas de mode_select: tablas t56, t56 + 8 y t56 + 20; despues las de la capa media 0x004CAD90/
// 0x004CAD98/0x004CADA4 con destroy_new_array_00101F90(+80, 0x003AFE90) y destroy_new_array_00101F90(+84, 0x0014D560), +76 = 0, las de la
// base 0x004C36C0/0x004C36C8/0x004C36D4 y task_destruct_00136DC0(a0, 0). Si la media palabra a1 es positiva liberan a0 con
// operator_delete_00100400. Devuelven a0.
Task ms_layer_destruct(Guest &g, std::uint32_t t56, std::uint32_t back80, std::uint32_t back84,
                       std::uint32_t back_base, std::uint32_t back_delete) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    const std::uint32_t object = u32(self);
    g.cycles(7);
    if (self != 0ull) {
        li(c, v0, t56);
        li(c, v1, t56 + 8u);
        g.write32(object + 56u, c.r[v0].w[0]);
        g.write32(object + 20u, c.r[v1].w[0]);
        li(c, v0, t56 + 20u);
        g.cycles(10);
        g.write32(object + 36u, c.r[v0].w[0]);
        li(c, v0, 0x004CAD90u);
        li(c, v1, 0x004CAD98u);
        g.write32(object + 56u, c.r[v0].w[0]);
        g.write32(object + 20u, c.r[v1].w[0]);
        li(c, v0, dato::tv_tarea_menu_con_capa);
        g.write32(object + 36u, c.r[v0].w[0]);
        li(c, a0, g.read32(object + 80u));
        li(c, a1, 0x003AFE90u);
        g.cycles(13);
        co_await g.invoke(fn::destroy_new_array_00101F90, back80);
        g.write32(object + 80u, 0u);
        li(c, a0, g.read32(object + 84u));
        li(c, a1, 0x0014D560u);
        g.cycles(5);
        co_await g.invoke(fn::destroy_new_array_00101F90, back84);
        g.write32(object + 84u, 0u);
        g.cycles(3);
        g.write32(object + 76u, 0u);
        li(c, v0, dato::tv_capa_de_pantalla);
        li(c, v1, dato::tv_tarea_con_base_comun);
        g.write32(object + 56u, c.r[v0].w[0]);
        c.r[a0].d[0] = self;
        g.write32(object + 20u, c.r[v1].w[0]);
        li(c, v0, dato::tv_tarea_hija_de_pantallas);
        c.r[a1].d[0] = 0ull;
        g.cycles(12);
        g.write32(object + 36u, c.r[v0].w[0]);
        co_await g.invoke(fn::task_destruct_00136DC0, back_base);
        c.r[v0].d[0] = u64(i64(i16(flags)));
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            c.r[a0].d[0] = self;
            co_await g.invoke(fn::operator_delete_00100400, back_delete);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}
// FUN_00273D80: tablas 0x004CAC10.
Task layer_destruct_273d80(Guest &g) {
    return ms_layer_destruct(g, 0x004CAC10u, 0x00273DF8u, 0x00273E0Cu, 0x00273E48u, 0x00273E60u);
}
// FUN_00274080: tablas 0x004CAD10.
Task layer_destruct_274080(Guest &g) {
    return ms_layer_destruct(g, 0x004CAD10u, 0x002740F8u, 0x0027410Cu, 0x00274148u, 0x00274160u);
}
// FUN_00273F10: tablas 0x004CAC90.
Task layer_destruct_273f10(Guest &g) {
    return ms_layer_destruct(g, 0x004CAC90u, 0x00273F88u, 0x00273F9Cu, 0x00273FD8u, 0x00273FF0u);
}

// FUN_00363CA0: destructor con tablas 0x004CE9E0/0x004CE9E8/0x004CE9F4: libera +60 y +68 con destroy_new_array_00101F90,
// destruye +72 (metodo +8 de la tabla +276), +76 (tabla +16) y +64 (tabla +144) con a1 = 1, borra +88/+92,
// llama a task_destruct_00136DC0(self, 0) y libera self si la media palabra a1 es positiva.
Task destruct_00363CA0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    const std::uint32_t object = u32(self);
    g.cycles(7);
    if (self != 0ull) {
        li(c, v0, 0x004CE9E0u);
        li(c, v1, 0x004CE9E8u);
        g.write32(object + escena_menu_giratoria::tabla_virtual_56, c.r[v0].w[0]);
        g.write32(object + escena_menu_giratoria::tabla_virtual_20, c.r[v1].w[0]);
        li(c, v0, dato::tv_escena_menu_giratoria);
        g.write32(object + escena_menu_giratoria::tabla_virtual_36, c.r[v0].w[0]);
        li(c, a0, g.read32(object + escena_menu_giratoria::arreglo_buffers_textura));
        li(c, a1, 0x0014D8A0u);
        g.cycles(13);
        co_await g.invoke(fn::destroy_new_array_00101F90, 0x00363CF0u);
        g.write32(object + escena_menu_giratoria::arreglo_buffers_textura, 0u);
        li(c, a0, g.read32(object + escena_menu_giratoria::arreglo_texturas));
        li(c, a1, 0x0014D560u);
        g.cycles(5);
        co_await g.invoke(fn::destroy_new_array_00101F90, 0x00363D04u);
        g.write32(object + escena_menu_giratoria::arreglo_texturas, 0u);
        li(c, a0, g.read32(object + escena_menu_giratoria::modelo));
        g.cycles(4);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + modelo_con_movimiento::tabla_virtual) + 8u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(method, 0x00363D24u);
        }
        g.write32(object + escena_menu_giratoria::modelo, 0u);
        li(c, a0, g.read32(object + 76u));
        g.cycles(4);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + 16u) + 8u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(method, 0x00363D44u);
        }
        g.write32(object + 76u, 0u);
        li(c, a0, g.read32(object + escena_menu_giratoria::lista_nodos));
        g.cycles(4);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + 144u) + 8u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(method, 0x00363D64u);
        }
        g.write32(object + escena_menu_giratoria::lista_nodos, 0u);
        c.r[a0].d[0] = self;
        g.write32(object + 88u, 0u);
        c.r[a1].d[0] = 0ull;
        g.cycles(6);
        g.write32(object + 92u, 0u);
        co_await g.invoke(fn::task_destruct_00136DC0, 0x00363D7Cu);
        c.r[v0].d[0] = u64(i64(i16(flags)));
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            c.r[a0].d[0] = self;
            co_await g.invoke(fn::operator_delete_00100400, 0x00363D94u);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_0019A8A0: destructor con tablas 0x004BD8E0/0x004BD8E8/0x004BD8F4: borra +80, destruye +216 y +220
// (metodo +44 de la tabla +56), +100 (tabla +60) y +104 (tabla +8) con a1 = 1, llama a delete_if_flag_00223500(self + 128, -1)
// y task_destruct_00136DC0(self, 0) y libera self si la media palabra a1 es positiva.
Task destruct_0019A8A0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    const std::uint32_t object = u32(self);
    g.cycles(7);
    if (self != 0ull) {
        li(c, v0, dato::tv_tarea_pantalla_menu);
        li(c, v1, dato::tv_tarea_pantalla_menu_sprites);
        g.write32(object + menu_con_submenus::tabla_virtual_tercera, c.r[v0].w[0]);
        g.write32(object + menu_con_submenus::tabla_virtual, c.r[v1].w[0]);
        li(c, v0, dato::tv_tarea_menu_con_sprites);
        g.write32(object + menu_con_submenus::tabla_virtual_secundaria, c.r[v0].w[0]);
        g.write32(object + menu_con_submenus::contexto_menu, 0u);
        li(c, a0, g.read32(object + menu_con_submenus::submenu_primero));
        g.cycles(13);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + menu_texturas_mezcladas::tabla_virtual_tercera) + 44u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(method, 0x0019A900u);
        }
        g.write32(object + menu_con_submenus::submenu_primero, 0u);
        li(c, a0, g.read32(object + menu_con_submenus::submenu_segundo));
        g.cycles(4);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + menu_seleccion_modo::tabla_virtual_tercera) + 44u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(method, 0x0019A920u);
        }
        g.write32(object + menu_con_submenus::submenu_segundo, 0u);
        li(c, a0, g.read32(object + menu_con_submenus::textura_sprite));
        g.cycles(4);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + 60u) + 8u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(method, 0x0019A940u);
        }
        g.write32(object + menu_con_submenus::textura_sprite, 0u);
        li(c, a0, g.read32(object + menu_con_submenus::sprite_menu));
        g.cycles(4);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + sprite_compuesto::tabla_virtual) + 8u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(method, 0x0019A960u);
        }
        li(c, a0, object + menu_con_submenus::animacion_color);
        c.r[a1].d[0] = 0xFFFFFFFFFFFFFFFFull;
        g.cycles(4);
        g.write32(object + menu_con_submenus::sprite_menu, 0u);
        co_await g.invoke(fn::delete_if_flag_00223500, 0x0019A970u);
        c.r[a0].d[0] = self;
        g.cycles(3);
        c.r[a1].d[0] = 0ull;
        co_await g.invoke(fn::task_destruct_00136DC0, 0x0019A97Cu);
        c.r[v0].d[0] = u64(i64(i16(flags)));
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            c.r[a0].d[0] = self;
            co_await g.invoke(fn::operator_delete_00100400, 0x0019A994u);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_00362240: avanza el estado (media palabra +0) de la escena: 1000 pone 1000 en los tres contadores de +60/+64/+68
// y pasa a 1001; 1001 espera a que la palabra +48 de los tres sea 4, apaga el byte +228 de +76 y +80 y pasa a 1002;
// 1002 detiene +76 y +80 con camera_view_detach_and_deactivate_0015E800 y llama a call_136980_if_set_then_136cf0_00136940 y release_members_00362B70 con self.
Task advance_state_362240(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t object = u32(self);
    li(c, v1, 1002u);
    c.r[a1].d[0] = g.read16(object);
    g.cycles(7);
    if (c.r[a1].d[0] != c.r[v1].d[0]) {
        li(c, v1, 1001u);
        g.cycles(3);
        if (c.r[a1].d[0] != c.r[v1].d[0]) {
            li(c, a0, 1000u);
            g.cycles(3);
            if (c.r[a1].d[0] != c.r[a0].d[0]) {
                g.cycles(5);
                co_return c.r[v0].d[0];
            }
            for (std::uint32_t field = 60u; field <= 68u; field += 4u) {
                li(c, v1, g.read32(object + field));
                g.write16(c.r[v1].w[0], u16(c.r[a0].w[0]));
            }
            c.r[v1].d[0] = g.read16(object);
            li(c, v1, c.r[v1].w[0] + 1u);
            g.cycles(10);
            g.write16(object, u16(c.r[v1].w[0]));
        } else {
            li(c, v1, g.read32(object + estado_con_arreglos::hijo_primero));
            li(c, a0, 4u);
            li(c, v1, g.read32(c.r[v1].w[0] + 48u));
            g.cycles(5);
            if (c.r[v1].d[0] == c.r[a0].d[0]) {
                li(c, v1, g.read32(object + estado_con_arreglos::hijo_segundo));
                li(c, v1, g.read32(c.r[v1].w[0] + 48u));
                g.cycles(4);
                if (c.r[v1].d[0] == c.r[a0].d[0]) {
                    li(c, v1, g.read32(object + estado_con_arreglos::hijo_tercero));
                    li(c, v1, g.read32(c.r[v1].w[0] + 48u));
                    g.cycles(4);
                    if (c.r[v1].d[0] == c.r[a0].d[0]) {
                        li(c, v1, g.read32(object + estado_con_arreglos::vista_camara_primera));
                        g.cycles(3);
                        if (c.r[v1].d[0] != 0ull) {
                            g.write8(c.r[v1].w[0] + 228u, 0u);
                            g.cycles(1);
                        }
                        li(c, v1, g.read32(object + estado_con_arreglos::vista_camara_segunda));
                        g.cycles(3);
                        if (c.r[v1].d[0] != 0ull) {
                            g.write8(c.r[v1].w[0] + 228u, 0u);
                            g.cycles(1);
                        }
                        c.r[v1].d[0] = g.read16(object);
                        li(c, v1, c.r[v1].w[0] + 1u);
                        g.cycles(4);
                        g.write16(object, u16(c.r[v1].w[0]));
                    }
                }
            }
        }
    } else {
        li(c, a0, g.read32(object + estado_con_arreglos::vista_camara_primera));
        g.cycles(3);
        if (c.r[a0].d[0] != 0ull) {
            g.cycles(2);
            co_await g.invoke(fn::camera_view_detach_and_deactivate_0015E800, 0x0036231Cu);
        }
        li(c, a0, g.read32(object + estado_con_arreglos::vista_camara_segunda));
        g.cycles(3);
        if (c.r[a0].d[0] != 0ull) {
            g.cycles(2);
            co_await g.invoke(fn::camera_view_detach_and_deactivate_0015E800, 0x00362330u);
        }
        g.cycles(2);
        c.r[a0].d[0] = self;
        co_await g.invoke(fn::call_136980_if_set_then_136cf0_00136940, 0x00362338u);
        g.cycles(2);
        c.r[a0].d[0] = self;
        co_await g.invoke(fn::release_members_00362B70, 0x00362340u);
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_00270DD0: suelta los miembros +68 y +72 con el metodo de su tabla y 1, cierra la caja +80 (tabla 0x004BD310 en
// +388, metodo +24 de la tabla +72 sobre +64, byte +384 = 0, destruct_0014AC40(+64, -1) y operator_delete_00100400), suelta +84, +64,
// +76 y +92; si la media palabra +96 no es 2 ni 4 llama a destruct_002685F0(palabra gp-28972, 1) y la borra.
Task release_members_00270DD0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = u32(c.r[a0].d[0]);
    struct Slot { std::uint32_t field; std::uint32_t table; std::uint32_t slot; std::uint32_t back; };
    static constexpr Slot first[2] = {{68u, 56u, 44u, 0x00270E00u}, {72u, 12u, 8u, 0x00270E20u}};
    static constexpr Slot second[4] = {
        {84u, 68u, 8u, 0x00270E84u}, {64u, 56u, 44u, 0x00270EA4u},
        {76u, 8u, 8u, 0x00270EC4u}, {92u, 56u, 44u, 0x00270EE4u}};
    g.cycles(4);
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
    const std::uint64_t box = word(g.read32(object + 80u));
    const std::uint32_t boxp = u32(box);
    g.cycles(4);
    if (box != 0ull) {
        li(c, v0, dato::tv_caja_ventana);
        g.write32(boxp + 388u, c.r[v0].w[0]);
        const std::uint32_t method = g.read32(g.read32(boxp + 72u) + 24u);
        g.cycles(7);
        li(c, a0, boxp + 64u);
        co_await g.invoke(method, 0x00270E4Cu);
        li(c, a0, boxp + 64u);
        c.r[a1].d[0] = 0xFFFFFFFFFFFFFFFFull;
        g.cycles(4);
        g.write8(boxp + 384u, 0u);
        co_await g.invoke(fn::destruct_0014AC40, 0x00270E5Cu);
        g.cycles(2);
        c.r[a0].d[0] = box;
        co_await g.invoke(fn::operator_delete_00100400, 0x00270E64u);
    }
    g.write32(object + 80u, 0u);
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
    li(c, v1, 2u);
    c.r[a0].sd[0] = i16(g.read16(object + 96u));
    g.cycles(5);
    if (c.r[a0].d[0] != c.r[v1].d[0]) {
        li(c, v1, 4u);
        g.cycles(3);
        if (c.r[a0].d[0] != c.r[v1].d[0]) {
            li(c, a0, g.read32(c.r[gp].w[0] - gp_::puntero_objeto_seleccion_modo));
            g.cycles(3);
            li(c, a1, 1u);
            co_await g.invoke(fn::destruct_002685F0, 0x00270F10u);
            g.write32(c.r[gp].w[0] - gp_::puntero_objeto_seleccion_modo, 0u);
            g.cycles(1);
        }
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_0019A9B0: destructor con tablas 0x004BD980/0x004BD988/0x004BD994: suelta los miembros +80, +68, +72, +76, +84,
// +60 y +64 con el metodo de su tabla y 1, llama a task_destruct_00136DC0(self, 0) y libera self si la media palabra a1 es
// positiva.
Task destruct_0019A9B0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    const std::uint32_t object = u32(self);
    struct Slot { std::uint32_t field; std::uint32_t table; std::uint32_t slot; std::uint32_t back; };
    static constexpr Slot slots[6] = {
        {80u, 12u, 8u, 0x0019AA0Cu}, {68u, 56u, 44u, 0x0019AA2Cu}, {72u, 56u, 44u, 0x0019AA4Cu},
        {76u, 56u, 44u, 0x0019AA6Cu}, {84u, 8u, 8u, 0x0019AA8Cu}, {60u, 56u, 44u, 0x0019AAACu}};
    g.cycles(7);
    if (self != 0ull) {
        li(c, v0, 0x004BD980u);
        li(c, v1, 0x004BD988u);
        g.write32(object + 56u, c.r[v0].w[0]);
        g.write32(object + 20u, c.r[v1].w[0]);
        li(c, v0, 0x004BD994u);
        g.write32(object + 36u, c.r[v0].w[0]);
        g.cycles(8);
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
        li(c, a0, g.read32(object + 64u));
        g.cycles(4);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + 56u) + 44u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(method, 0x0019AACCu);
        }
        c.r[a0].d[0] = self;
        c.r[a1].d[0] = 0ull;
        g.cycles(4);
        g.write32(object + 64u, 0u);
        co_await g.invoke(fn::task_destruct_00136DC0, 0x0019AADCu);
        c.r[v0].d[0] = u64(i64(i16(flags)));
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            c.r[a0].d[0] = self;
            co_await g.invoke(fn::operator_delete_00100400, 0x0019AAF4u);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_0026BB20: suelta +32 (metodo +8 de su tabla +32), los pares (+80 en +76, +96 en +92) con call_0032e6f0_00319350_0032E6F0 y el
// metodo +24 de la tabla del hijo, despues +76 y +92 (metodo +8 de la tabla +16), libera los bloques +68 y +84
// (operator_delete_array_00100380 sobre puntero - 16), destroy_new_array_00101F90(+100, 0x0014C0B0), suelta +108 y libera el bloque +104.
Task release_members_0026BB20(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = u32(c.r[a0].d[0]);
    struct Pair { std::uint32_t child; std::uint32_t parent; std::uint32_t back_detach; std::uint32_t back_child;
                  std::uint32_t back_parent; };
    static constexpr Pair pairs[2] = {{80u, 76u, 0x0026BB64u, 0x0026BB80u, 0x0026BBA0u},
                                      {96u, 92u, 0x0026BBB8u, 0x0026BBD4u, 0x0026BBF4u}};
    struct Block { std::uint32_t field; std::uint32_t back; };
    static constexpr Block blocks[2] = {{68u, 0x0026BC0Cu}, {84u, 0x0026BC24u}};
    li(c, a0, g.read32(object + 32u));
    g.cycles(7);
    if (c.r[a0].d[0] != 0ull) {
        const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + 32u) + 8u);
        g.cycles(4);
        li(c, a1, 1u);
        co_await g.invoke(method, 0x0026BB4Cu);
    }
    g.write32(object + 32u, 0u);
    for (const Pair &p : pairs) {
        li(c, a1, g.read32(object + p.child));
        g.cycles(4);
        if (c.r[a1].d[0] != 0ull) {
            g.cycles(2);
            li(c, a0, g.read32(object + p.parent));
            co_await g.invoke(fn::call_0032e6f0_00319350_0032E6F0, p.back_detach);
            li(c, a0, g.read32(object + p.child));
            g.cycles(3);
            if (c.r[a0].d[0] != 0ull) {
                const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0]) + 24u);
                g.cycles(4);
                li(c, a1, 1u);
                co_await g.invoke(method, p.back_child);
            }
            g.write32(object + p.child, 0u);
            g.cycles(1);
        }
        li(c, a0, g.read32(object + p.parent));
        g.cycles(3);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + 16u) + 8u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(method, p.back_parent);
        }
        g.write32(object + p.parent, 0u);
    }
    for (const Block &b : blocks) {
        li(c, v0, g.read32(object + b.field));
        g.cycles(4);
        if (c.r[v0].d[0] != 0ull) {
            g.cycles(2);
            li(c, a0, c.r[v0].w[0] - 16u);
            co_await g.invoke(fn::operator_delete_array_00100380, b.back);
        }
        g.write32(object + b.field, 0u);
    }
    li(c, a1, 0x0014C0B0u);
    li(c, a0, g.read32(object + 100u));
    g.cycles(5);
    co_await g.invoke(fn::destroy_new_array_00101F90, 0x0026BC38u);
    g.write32(object + 100u, 0u);
    li(c, a0, g.read32(object + 108u));
    g.cycles(4);
    if (c.r[a0].d[0] != 0ull) {
        const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + 8u) + 8u);
        g.cycles(4);
        li(c, a1, 1u);
        co_await g.invoke(method, 0x0026BC58u);
    }
    g.write32(object + 108u, 0u);
    li(c, v1, g.read32(object + 104u));
    g.cycles(4);
    if (c.r[v1].d[0] != 0ull) {
        g.cycles(2);
        li(c, a0, c.r[v1].w[0] - 16u);
        co_await g.invoke(fn::operator_delete_array_00100380, 0x0026BC70u);
    }
    g.write32(object + 104u, 0u);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_00362B70: libera los bloques +84 y +92 si no son prestados (bytes +88 y +96 en 0), desarma la pieza +100
// (+20 por +12/+8, +24 por +60/+8, +0 y +4 por +16/+8, despues operator_delete_00100400) y suelta +76, +80 (+176/+8), +60, +64,
// +68 (+56/+44) y +72 (+12/+8) con el metodo de su tabla y 1; deja todo en 0.
Task release_members_00362B70(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = c.r[a0].w[0];
    struct Slot { std::uint32_t field; std::uint32_t table; std::uint32_t slot; std::uint32_t back; };
    static constexpr Slot inner_slots[4] = {
        {20u, 12u, 8u, 0x00362BD0u}, {24u, 60u, 8u, 0x00362BF0u}, {0u, 16u, 8u, 0x00362C10u}, {4u, 16u, 8u, 0x00362C30u}};
    static constexpr Slot own_slots[6] = {
        {76u, 176u, 8u, 0x00362C5Cu}, {80u, 176u, 8u, 0x00362C7Cu}, {60u, 56u, 44u, 0x00362C9Cu},
        {64u, 56u, 44u, 0x00362CBCu}, {68u, 56u, 44u, 0x00362CDCu}, {72u, 12u, 8u, 0x00362CFCu}};
    const std::uint64_t self = c.r[a0].d[0];
    c.r[v1].d[0] = g.read8(object + estado_con_arreglos::primer_arreglo_prestado);
    g.cycles(7);
    if (c.r[v1].d[0] == 0ull) {
        g.cycles(2);
        li(c, a0, g.read32(object + estado_con_arreglos::arreglo_primero));
        co_await g.invoke(fn::operator_delete_array_00100380, 0x00362D0Cu);
        g.cycles(2);
        g.write32(object + estado_con_arreglos::arreglo_primero, 0u);
        co_await g.loop(0x00362B8Cu);
    }
    g.write32(object + estado_con_arreglos::arreglo_primero, 0u);
    g.write8(object + estado_con_arreglos::primer_arreglo_prestado, 0u);
    c.r[v1].d[0] = g.read8(object + estado_con_arreglos::segundo_arreglo_prestado);
    g.cycles(5);
    if (c.r[v1].d[0] == 0ull) {
        g.cycles(2);
        li(c, a0, g.read32(object + estado_con_arreglos::arreglo_segundo));
        co_await g.invoke(fn::operator_delete_array_00100380, 0x00362D1Cu);
        g.cycles(2);
        g.write32(object + estado_con_arreglos::arreglo_segundo, 0u);
        co_await g.loop(0x00362BA0u);
    }
    g.write32(object + estado_con_arreglos::arreglo_segundo, 0u);
    g.write8(object + estado_con_arreglos::segundo_arreglo_prestado, 0u);
    const std::uint64_t part = word(g.read32(object + estado_con_arreglos::objeto_con_piezas));
    const std::uint32_t piece = u32(part);
    g.cycles(5);
    if (part != 0ull) {
        bool first = true;
        for (const Slot &s : inner_slots) {
            li(c, a0, g.read32(piece + s.field));
            g.cycles(first ? 3 : 4);
            first = false;
            if (c.r[a0].d[0] != 0ull) {
                const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + s.table) + s.slot);
                g.cycles(4);
                li(c, a1, 1u);
                co_await g.invoke(method, s.back);
            }
            if (s.field != 4u) {
                g.write32(piece + s.field, 0u);
            }
        }
        c.r[a0].d[0] = part;
        g.cycles(3);
        g.write32(piece + 4u, 0u);
        co_await g.invoke(fn::operator_delete_00100400, 0x00362C3Cu);
    }
    g.write32(object + estado_con_arreglos::objeto_con_piezas, 0u);
    for (const Slot &s : own_slots) {
        li(c, a0, g.read32(object + s.field));
        g.cycles(4);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + s.table) + s.slot);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(method, s.back);
        }
        if (s.field == 72u) {
            g.cycles(2);
        }
        g.write32(object + s.field, 0u);
    }
    (void)self;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_002685F0: destructor; si self no es nulo libera +20 y +28 con operator_delete_array_00100380, destruye el objeto +24 con su
// metodo +44 (a1 = 1), repite la liberacion (la rama del original siempre se toma), llama a file_request_destruct_00154CD0(self, -1)
// y libera self con operator_delete_00100400 si el indicador (media palabra con signo de a1) es positivo.
Task destruct_2685f0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t base = u32(self);
    g.cycles(7);
    const std::uint64_t flags = c.r[a1].d[0];
    if (self == 0ull) {
        g.cycles(2);
        c.r[v0].d[0] = self;
        g.cycles(5);
        co_return c.r[v0].d[0];
    }
    g.cycles(2);
    li(c, a0, g.read32(base + 20u));
    co_await g.invoke(fn::operator_delete_array_00100380, 0x00268614u);
    g.write32(base + 20u, 0u);
    li(c, a0, g.read32(base + 24u));
    g.cycles(4);
    if (c.r[a0].d[0] != 0ull) {
        std::uint32_t method = g.read32(c.r[a0].w[0] + 56u);
        method = g.read32(method + 44u);
        g.cycles(4);
        li(c, a1, 1u);
        co_await g.invoke(method, 0x00268634u);
    }
    g.write32(base + 24u, 0u);
    g.cycles(3);
    li(c, a0, g.read32(base + 28u));
    co_await g.invoke(fn::operator_delete_array_00100380, 0x00268640u);
    li(c, v0, base + 20u);
    g.cycles(3);
    const bool repeat = c.r[v0].d[0] != 0ull;
    g.write32(base + 28u, 0u);
    if (repeat) {
        g.cycles(2);
        li(c, a0, g.read32(base + 20u));
        co_await g.invoke(fn::operator_delete_array_00100380, 0x00268680u);
        g.write32(base + 20u, 0u);
        li(c, a0, g.read32(base + 24u));
        g.cycles(4);
        if (c.r[a0].d[0] != 0ull) {
            std::uint32_t method = g.read32(c.r[a0].w[0] + 56u);
            method = g.read32(method + 44u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(method, 0x002686A0u);
        }
        g.write32(base + 24u, 0u);
        g.cycles(3);
        li(c, a0, g.read32(base + 28u));
        co_await g.invoke(fn::operator_delete_array_00100380, 0x002686ACu);
        g.cycles(2);
        g.write32(base + 28u, 0u);
        co_await g.loop(0x0026864Cu);
    }
    c.r[a0].d[0] = self;
    g.cycles(3);
    li(c, a1, 0u - 1u);
    co_await g.invoke(fn::file_request_destruct_00154CD0, 0x00268658u);
    c.r[v0].d[0] = flags << 48;
    c.r[v0].d[0] = u64(c.r[v0].sd[0] >> 48);
    g.cycles(4);
    if (c.r[v0].sd[0] > 0) {
        g.cycles(2);
        c.r[a0].d[0] = self;
        co_await g.invoke(fn::operator_delete_00100400, 0x00268670u);
    }
    g.cycles(2);
    c.r[v0].d[0] = self;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_00270CF0: segun el estado (media palabra en +0) llama a menu_scene_release_members_and_fade_0026FCE0 (4), mode_slot_states_0026FF60 (3), mode_select_scene_setup_00270200 (2) o
// mode_select_scene_flow_002707A0 (1); con estado 0 pasa a 1 y limpia +60. Luego, si el objeto global gp-28972 existe y su +32 no es
// 1000 llama a title_menu_load_files_00268230, y si +80 no es nulo llama a screen_fade_update_00188AC0 con f12 = constante de 0x00511710.
Task update_state_270cf0(Guest &g) {
    Cpu &c = *g.c;
    li(c, v1, 4u);
    c.r[a1].d[0] = g.read16(c.r[a0].w[0]);
    g.cycles(7);
    const std::uint64_t self = c.r[a0].d[0];
    bool loaded = false;
    if (c.r[a1].d[0] == c.r[v1].d[0]) {
        g.cycles(2);
        co_await g.invoke(fn::menu_scene_release_members_and_fade_0026FCE0, 0x00270D84u);
    } else {
        li(c, v1, 3u);
        g.cycles(3);
        if (c.r[a1].d[0] == c.r[v1].d[0]) {
            g.cycles(2);
            co_await g.invoke(fn::mode_slot_states_0026FF60, 0x00270D74u);
            g.cycles(2);
        } else {
            li(c, v1, 2u);
            g.cycles(3);
            if (c.r[a1].d[0] == c.r[v1].d[0]) {
                g.cycles(2);
                co_await g.invoke(fn::mode_select_scene_setup_00270200, 0x00270D64u);
                g.cycles(2);
            } else {
                li(c, v1, 1u);
                g.cycles(3);
                if (c.r[a1].d[0] == c.r[v1].d[0]) {
                    g.cycles(2);
                    co_await g.invoke(fn::mode_select_scene_flow_002707A0, 0x00270D54u);
                    g.cycles(2);
                } else {
                    g.cycles(2);
                    if (c.r[a1].d[0] != 0ull) {
                        g.cycles(2);
                        li(c, a0, g.read32(c.r[gp].w[0] - gp_::puntero_objeto_seleccion_modo));
                        loaded = true;
                    } else {
                        g.write16(u32(self), u16(c.r[v1].w[0]));
                        g.cycles(3);
                        g.write16(u32(self) + tarea_con_estado::subpaso, 0u);
                    }
                }
            }
        }
    }
    if (!loaded) {
        li(c, a0, g.read32(c.r[gp].w[0] - gp_::puntero_objeto_seleccion_modo));
        g.cycles(1);
    }
    g.cycles(2);
    if (c.r[a0].d[0] != 0ull) {
        c.r[a1].d[0] = g.read16(c.r[a0].w[0] + 32u);
        li(c, v1, 1000u);
        g.cycles(4);
        if (c.r[a1].d[0] != c.r[v1].d[0]) {
            g.cycles(2);
            co_await g.invoke(fn::title_menu_load_files_00268230, 0x00270DA8u);
        }
    }
    li(c, a0, g.read32(u32(self) + tarea_con_estado::fundido_pantalla));
    g.cycles(3);
    if (c.r[a0].d[0] != 0ull) {
        li(c, v0, 0x00510000u);
        g.cycles(3);
        c.f[12] = g.read32(c.r[v0].w[0] + 5904u);  // dato paso_tiempo_combate
        co_await g.invoke(fn::screen_fade_update_00188AC0, 0x00270DC0u);
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_00268120: constructor; llama a task_construct_00136ED0(self, 1536), pone las tablas virtuales 0x004CAB70 (+56),
// 0x004CAB78 (+20) y 0x004CAB84 (+36), limpia campos, llama a file_request_construct_00154D40(self + 364) y limpia los bloques de
// 24 bytes en +128 (3) y +200 (2). Devuelve self.
Task construct_268120(Guest &g) {
    Cpu &c = *g.c;
    li(c, a1, 1536u);
    g.cycles(6);
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t base = u32(self);
    co_await g.invoke(fn::task_construct_00136ED0, 0x00268138u);
    li(c, v0, 0x004D0000u);
    li(c, v1, 0x004D0000u);
    li(c, v0, c.r[v0].w[0] - 21648u);
    li(c, v1, c.r[v1].w[0] - 21640u);
    g.write32(base + pantalla_seleccion_modo::tabla_virtual, c.r[v0].w[0]);
    li(c, a0, base + 364u);
    li(c, v0, 0x004D0000u);
    g.write32(base + pantalla_seleccion_modo::tabla_virtual_secundaria, c.r[v1].w[0]);
    li(c, v0, c.r[v0].w[0] - 21628u);  // dato tv_pantalla_seleccion_modo
    g.write32(base + pantalla_seleccion_modo::tabla_virtual_terciaria, c.r[v0].w[0]);
    for (const std::uint32_t off : {60u, 64u, 68u, 72u, 100u, 104u, 108u, 112u, 116u, 120u, 124u, 272u, 280u, 344u, 356u}) {
        g.write32(base + off, 0u);
    }
    g.cycles(26);
    co_await g.invoke(fn::file_request_construct_00154D40, 0x002681A0u);
    for (const std::uint32_t off : {76u, 80u, 84u, 88u, 92u, 96u}) {
        g.write32(base + off, 0u);
    }
    c.r[a0].d[0] = 0ull;
    c.r[v1].d[0] = self;
    g.cycles(8);
    bool again;
    do {
        for (std::uint32_t off = 128u; off <= 148u; off += 4u) {
            g.write32(c.r[v1].w[0] + off, 0u);
        }
        li(c, a0, c.r[a0].w[0] + 6u);
        c.r[v0].d[0] = c.r[a0].sd[0] < 18ll ? 1ull : 0ull;
        g.cycles(10);
        again = c.r[v0].d[0] != 0ull;
        li(c, v1, c.r[v1].w[0] + 24u);
        if (again) {
            co_await g.loop(0x002681C0u);
        }
    } while (again);
    c.r[a0].d[0] = 0ull;
    c.r[v1].d[0] = self;
    g.cycles(2);
    do {
        for (std::uint32_t off = 200u; off <= 220u; off += 4u) {
            g.write32(c.r[v1].w[0] + off, 0u);
        }
        li(c, a0, c.r[a0].w[0] + 6u);
        c.r[v0].d[0] = c.r[a0].sd[0] < 12ll ? 1ull : 0ull;
        g.cycles(10);
        again = c.r[v0].d[0] != 0ull;
        li(c, v1, c.r[v1].w[0] + 24u);
        if (again) {
            co_await g.loop(0x002681F0u);
        }
    } while (again);
    c.r[v0].d[0] = self;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_0018F370: constructor; llama a task_construct_00136ED0(self, 1536), pone las tablas virtuales 0x004BD7F0 (+56),
// 0x004BD7F8 (+20) y 0x004BD804 (+36), +92 = 1.0, limpia campos y los bloques de 20 bytes en +116/+216 (5) y de
// 12 bytes en +316 (3). Devuelve self.
Task construct_18f370(Guest &g) {
    Cpu &c = *g.c;
    li(c, a1, 1536u);
    g.cycles(6);
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t base = u32(self);
    co_await g.invoke(fn::task_construct_00136ED0, 0x0018F388u);
    li(c, v1, 0x004C0000u);
    li(c, v0, 0x004C0000u);
    li(c, v1, c.r[v1].w[0] - 10256u);
    li(c, v0, c.r[v0].w[0] - 10248u);
    g.write32(base + menu_seleccion_modo::tabla_virtual_tercera, c.r[v1].w[0]);
    c.r[a0].d[0] = 0ull;
    li(c, v1, 0x004C0000u);
    g.write32(base + menu_seleccion_modo::tabla_virtual, c.r[v0].w[0]);
    li(c, v1, c.r[v1].w[0] - 10236u);  // dato tv_menu_seleccion_modo
    li(c, v0, f32(1.0f));
    g.write32(base + menu_seleccion_modo::tabla_virtual_secundaria, c.r[v1].w[0]);
    g.write32(base + menu_seleccion_modo::posicion_x, 0u);
    c.r[v1].d[0] = self;
    g.write32(base + menu_seleccion_modo::posicion_y, 0u);
    g.write32(base + menu_seleccion_modo::profundidad, 0u);
    g.write32(base + 92u, c.r[v0].w[0]);
    for (const std::uint32_t off : {96u, 100u, 108u, 112u, 444u, 452u, 456u, 496u, 500u, 508u, 512u}) {
        g.write32(base + off, 0u);
    }
    g.cycles(27);
    bool again;
    do {
        for (std::uint32_t off = 116u; off <= 132u; off += 4u) {
            g.write32(c.r[v1].w[0] + off, 0u);
            g.write32(c.r[v1].w[0] + off + 100u, 0u);
        }
        li(c, a0, c.r[a0].w[0] + 5u);
        c.r[v0].d[0] = c.r[a0].sd[0] < 25ll ? 1ull : 0ull;
        g.cycles(14);
        again = c.r[v0].d[0] != 0ull;
        li(c, v1, c.r[v1].w[0] + 20u);
        if (again) {
            co_await g.loop(0x0018F3F4u);
        }
    } while (again);
    c.r[a0].d[0] = 0ull;
    c.r[v1].d[0] = self;
    g.cycles(2);
    do {
        g.write32(c.r[v1].w[0] + 316u, 0u);
        g.write32(c.r[v1].w[0] + 320u, 0u);
        g.write32(c.r[v1].w[0] + 324u, 0u);
        li(c, a0, c.r[a0].w[0] + 3u);
        c.r[v0].d[0] = c.r[a0].sd[0] < 9ll ? 1ull : 0ull;
        g.cycles(7);
        again = c.r[v0].d[0] != 0ull;
        li(c, v1, c.r[v1].w[0] + 12u);
        if (again) {
            co_await g.loop(0x0018F434u);
        }
    } while (again);
    for (const std::uint32_t off : {424u, 432u, 428u, 436u, 464u, 472u, 468u, 476u}) {
        g.write32(base + off, 0u);
    }
    c.r[v0].d[0] = self;
    g.cycles(13);
    co_return c.r[v0].d[0];
}

// FUN_00196C10: con modo a2 (16 bits) menor que 2 aplica menu_children_call_method_124_by_index_0025D630(obj +584, n, a1) con n = 0 y 1 (si la media
// palabra gp-28960 es 0) o 4 y 5; con modo 0 o 2 aplica ademas n = 2 y 3 (o 6 y 7).
Task apply_layers_00196C10(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t mode = c.r[a2].d[0] & 65535ull;
    const bool low = mode < 2ull;
    const std::uint32_t base = c.r[a0].w[0];
    g.cycles(10);
    const std::uint64_t arg = c.r[a1].d[0];
    bool jumped = false;
    if (low) {
        c.r[v0].d[0] = g.read16(c.r[gp].w[0] - gp_::idioma_textos);
        g.cycles(3);
        const bool alt = c.r[v0].d[0] != 0ull;
        li(c, a0, g.read32(base + menu_seleccion_deslizante::capas_sprites));
        li(c, a1, alt ? 4u : 0u);
        g.cycles(4);
        c.r[a2].d[0] = arg;
        co_await g.invoke(fn::menu_children_call_method_124_by_index_0025D630, alt ? 0x00196C7Cu : 0x00196C54u);
        li(c, a0, g.read32(base + menu_seleccion_deslizante::capas_sprites));
        li(c, a1, alt ? 5u : 1u);
        g.cycles(4);
        c.r[a2].d[0] = arg;
        co_await g.invoke(fn::menu_children_call_method_124_by_index_0025D630, alt ? 0x00196C8Cu : 0x00196C64u);
        if (!alt) {
            g.cycles(2);
            li(c, v1, 2u);
            jumped = true;
        }
    }
    if (!jumped) {
        li(c, v1, 2u);
        g.cycles(1);
    }
    g.cycles(2);
    if (mode != c.r[v1].d[0]) {
        g.cycles(2);
        if (mode != 0ull) {
            g.cycles(7);
            co_return c.r[v0].d[0];
        }
    }
    c.r[v0].d[0] = g.read16(c.r[gp].w[0] - gp_::idioma_textos);
    g.cycles(3);
    const bool alt = c.r[v0].d[0] != 0ull;
    li(c, a0, g.read32(base + menu_seleccion_deslizante::capas_sprites));
    li(c, a1, alt ? 6u : 2u);
    g.cycles(4);
    c.r[a2].d[0] = arg;
    co_await g.invoke(fn::menu_children_call_method_124_by_index_0025D630, alt ? 0x00196CECu : 0x00196CC4u);
    li(c, a0, g.read32(base + menu_seleccion_deslizante::capas_sprites));
    c.r[a2].d[0] = arg;
    g.cycles(4);
    li(c, a1, alt ? 7u : 3u);
    co_await g.invoke(fn::menu_children_call_method_124_by_index_0025D630, alt ? 0x00196CFCu : 0x00196CD4u);
    g.cycles(2);
    co_await g.loop(0x00196CA0u);
    g.cycles(2);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_00268710: comprueba que todo este listo: las dos entradas de 384 bytes en +8 (metodo +24 de la tabla +16 del
// objeto +12), menu_check_counted_items_ready_003B1360(+4), el objeto +12 de +16, el metodo +132 de +52 (sobre +16), el metodo +132 de +60 y
// termina con el metodo +120 de +56. Devuelve 0 en el primer fallo o lo que devuelva el ultimo metodo.
Task all_ready_268710(Guest &g) {
    Cpu &c = *g.c;
    std::uint64_t count = 0ull;
    std::uint64_t offset = 0ull;
    const std::uint32_t base = c.r[a0].w[0];
    g.cycles(8);
    for (;;) {
        li(c, v0, g.read32(base + 8u));
        li(c, v0, c.r[v0].w[0] + u32(offset));
        li(c, a0, g.read32(c.r[v0].w[0] + 12u));
        std::uint32_t method = g.read32(c.r[a0].w[0] + 16u);
        method = g.read32(method + 24u);
        g.cycles(7);
        co_await g.invoke(method, 0x0026874Cu);
        g.cycles(2);
        if (c.r[v0].d[0] == 0ull) {
            break;
        }
        count = word(u32(count) + 1u);
        c.r[v0].d[0] = i64(count) < 2ll ? 1ull : 0ull;
        g.cycles(4);
        const bool more = c.r[v0].d[0] != 0ull;
        offset = word(u32(offset) + 384u);
        if (more) {
            co_await g.loop(0x00268730u);
            continue;
        }
        g.cycles(2);
        li(c, a0, g.read32(base + 4u));
        co_await g.invoke(fn::menu_check_counted_items_ready_003B1360, 0x00268774u);
        g.cycles(2);
        if (c.r[v0].d[0] == 0ull) {
            break;
        }
        li(c, v0, g.read32(base + 16u));
        li(c, a0, g.read32(c.r[v0].w[0] + 12u));
        method = g.read32(c.r[a0].w[0] + 16u);
        method = g.read32(method + 24u);
        g.cycles(6);
        co_await g.invoke(method, 0x0026879Cu);
        g.cycles(2);
        if (c.r[v0].d[0] == 0ull) {
            break;
        }
        li(c, v0, g.read32(base + 52u));
        method = g.read32(c.r[v0].w[0] + 24u);
        method = g.read32(method + 132u);
        g.cycles(5);
        li(c, a0, c.r[v0].w[0] + 16u);
        co_await g.invoke(method, 0x002687C0u);
        g.cycles(2);
        if (c.r[v0].d[0] == 0ull) {
            break;
        }
        li(c, a0, g.read32(base + 60u));
        method = g.read32(c.r[a0].w[0] + 8u);
        method = g.read32(method + 132u);
        g.cycles(5);
        co_await g.invoke(method, 0x002687E4u);
        g.cycles(2);
        if (c.r[v0].d[0] == 0ull) {
            break;
        }
        li(c, a0, g.read32(base + 56u));
        method = g.read32(c.r[a0].w[0] + 56u);
        method = g.read32(method + 120u);
        g.cycles(5);
        co_await g.invoke(method, 0x00268808u);
        g.cycles(6);
        co_return c.r[v0].d[0];
    }
    g.cycles(2);
    c.r[v0].d[0] = 0ull;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_0019A770: destructor; si self no es nulo repone las tablas 0x004BD890 (+56), 0x004BD898 (+20) y 0x004BD8A4
// (+36), libera +112, destruye +104 (metodo +8 de la tabla +60) y +108, y para los dos pares +88/+96 destruye cada
// objeto con su metodo +8 (a1 = 1); luego task_destruct_00136DC0(self, 0) y libera self si el indicador a1 es positivo.
Task destruct_0019A770(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t base = u32(self);
    g.cycles(9);
    const std::uint64_t flags = c.r[a1].d[0];
    if (self != 0ull) {
        li(c, v0, 0x004C0000u);
        li(c, v1, 0x004C0000u);
        li(c, v0, c.r[v0].w[0] - 10096u);
        li(c, v1, c.r[v1].w[0] - 10088u);
        g.write32(base + menu_crea_sprites::tabla_virtual_tercera, c.r[v0].w[0]);
        li(c, v0, 0x004C0000u);
        g.write32(base + menu_crea_sprites::tabla_virtual, c.r[v1].w[0]);
        li(c, v0, c.r[v0].w[0] - 10076u);  // dato tv_menu_crea_sprites
        g.write32(base + menu_crea_sprites::tabla_virtual_secundaria, c.r[v0].w[0]);
        g.cycles(11);
        li(c, a0, g.read32(base + menu_crea_sprites::caja_ventana));
        co_await g.invoke(fn::operator_delete_00100400, 0x0019A7C0u);
        g.write32(base + menu_crea_sprites::caja_ventana, 0u);
        li(c, a0, g.read32(base + menu_crea_sprites::textura_sprite));
        g.cycles(4);
        if (c.r[a0].d[0] != 0ull) {
            std::uint32_t method = g.read32(c.r[a0].w[0] + 60u);
            method = g.read32(method + 8u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(method, 0x0019A7E0u);
        }
        g.write32(base + menu_crea_sprites::textura_sprite, 0u);
        li(c, a0, g.read32(base + menu_crea_sprites::sprite));
        g.cycles(4);
        if (c.r[a0].d[0] != 0ull) {
            std::uint32_t method = g.read32(c.r[a0].w[0] + sprite_compuesto::tabla_virtual);
            method = g.read32(method + 8u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(method, 0x0019A800u);
        }
        g.write32(base + menu_crea_sprites::sprite, 0u);
        std::uint64_t count = 0ull;
        std::uint64_t slot = self;
        g.cycles(3);
        bool again;
        do {
            li(c, a0, g.read32(u32(slot) + 88u));
            g.cycles(3);
            if (c.r[a0].d[0] != 0ull) {
                std::uint32_t method = g.read32(c.r[a0].w[0] + 60u);
                method = g.read32(method + 8u);
                g.cycles(4);
                li(c, a1, 1u);
                co_await g.invoke(method, 0x0019A828u);
            }
            g.write32(u32(slot) + 88u, 0u);
            li(c, a0, g.read32(u32(slot) + 96u));
            g.cycles(4);
            if (c.r[a0].d[0] != 0ull) {
                std::uint32_t method = g.read32(c.r[a0].w[0] + 8u);
                method = g.read32(method + 8u);
                g.cycles(4);
                li(c, a1, 1u);
                co_await g.invoke(method, 0x0019A848u);
            }
            count = word(u32(count) + 1u);
            g.write32(u32(slot) + 96u, 0u);
            c.r[v0].d[0] = i64(count) < 2ll ? 1ull : 0ull;
            g.cycles(5);
            again = c.r[v0].d[0] != 0ull;
            slot = word(u32(slot) + 4u);
            if (again) {
                co_await g.loop(0x0019A80Cu);
            }
        } while (again);
        c.r[a0].d[0] = self;
        g.cycles(3);
        c.r[a1].d[0] = 0ull;
        co_await g.invoke(fn::task_destruct_00136DC0, 0x0019A868u);
        c.r[v0].d[0] = flags << 48;
        c.r[v0].d[0] = u64(c.r[v0].sd[0] >> 48);
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            c.r[a0].d[0] = self;
            co_await g.invoke(fn::operator_delete_00100400, 0x0019A880u);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(8);
    co_return c.r[v0].d[0];
}

// FUN_001974C0: segun el estado +88: 2 espera a menu_slide_update_cursor_and_colors_001975C0 y vuelve a 0 si termino; 1 avanza el valor +104 con
// velocidad +96 * f12 y lo limita a +100 (hacia arriba si +89 es 0, hacia abajo si es 1), lo aplica con
// reset_rig_and_sample_00158B80 y camera_rig_advance_animation_001588C0 sobre el objeto (+140)->+1276 + 784 y vuelve a 0 al llegar al limite.
Task update_slide_1974c0(Guest &g) {
    Cpu &c = *g.c;
    li(c, v1, estado_deslizamiento::mueve_camara);
    c.r[a1].d[0] = g.read8(c.r[a0].w[0] + menu_seleccion_deslizante::estado_deslizamiento);
    g.cycles(8);
    const std::uint32_t base = c.r[a0].w[0];
    if (c.r[a1].d[0] != c.r[v1].d[0]) {
        li(c, v1, estado_deslizamiento::cambia_opcion);
        g.cycles(3);
        if (c.r[a1].d[0] != c.r[v1].d[0]) {
            g.cycles(5);
            co_return c.r[v0].d[0];
        }
        g.cycles(2);
        co_await g.invoke(fn::menu_slide_update_cursor_and_colors_001975C0, 0x001974F4u);
        g.cycles(2);
        if (c.r[v0].d[0] == 0ull) {
            g.cycles(5);
            co_return c.r[v0].d[0];
        }
        g.write8(base + menu_seleccion_deslizante::estado_deslizamiento, estado_deslizamiento::en_reposo);
        g.cycles(7);
        co_return c.r[v0].d[0];
    }
    std::uint32_t fp1 = g.read32(base + menu_seleccion_deslizante::valor_deslizamiento);
    const std::uint32_t fp2 = g.read32(base + menu_seleccion_deslizante::velocidad_deslizamiento);
    c.f[0] = 0u;
    c.facc = fp::ee::add(c.fcr31, c.f[0], fp1);
    c.f[0] = fp::ee::madd(c.fcr31, c.facc, fp2, c.f[12]);
    g.write32(base + menu_seleccion_deslizante::valor_deslizamiento, c.f[0]);
    c.r[v0].d[0] = g.read8(base + menu_seleccion_deslizante::sentido_deslizamiento);
    g.cycles(10);
    std::uint64_t reached = 0ull;
    if (c.r[v0].d[0] == sentido_deslizamiento::sube_hasta_limite) {
        fp1 = g.read32(base + menu_seleccion_deslizante::limite_deslizamiento);
        c.f[0] = g.read32(base + menu_seleccion_deslizante::valor_deslizamiento);
        fpu_compare(c, fp::key(c.f[0]) < fp::key(fp1));
        g.cycles(5);
        if ((c.fcr31 & kFpuCondition) == 0) {
            g.write32(base + menu_seleccion_deslizante::valor_deslizamiento, fp1);
            g.cycles(3);
            reached = c.r[v1].d[0] & 255ull;
        }
        co_await g.loop(0x00197554u);
    } else {
        g.cycles(2);
        if (c.r[v0].d[0] == c.r[v1].d[0]) {
            fp1 = g.read32(base + menu_seleccion_deslizante::limite_deslizamiento);
            c.f[0] = g.read32(base + menu_seleccion_deslizante::valor_deslizamiento);
            fpu_compare(c, fp::key(c.f[0]) <= fp::key(fp1));
            g.cycles(5);
            if ((c.fcr31 & kFpuCondition) != 0) {
                g.write32(base + menu_seleccion_deslizante::valor_deslizamiento, fp1);
                reached = c.r[v1].d[0] & 255ull;
                g.cycles(2);
            }
        }
    }
    li(c, v0, g.read32(base + menu_seleccion_deslizante::contexto_menu));
    li(c, v0, g.read32(c.r[v0].w[0] + 1276u));
    g.cycles(4);
    li(c, a0, c.r[v0].w[0] + 784u);
    co_await g.invoke(fn::reset_rig_and_sample_00158B80, 0x00197564u);
    li(c, v0, g.read32(base + menu_seleccion_deslizante::contexto_menu));
    li(c, a1, base + menu_seleccion_deslizante::valor_deslizamiento);
    li(c, v0, g.read32(c.r[v0].w[0] + 1276u));
    g.cycles(5);
    li(c, a0, c.r[v0].w[0] + 784u);
    co_await g.invoke(fn::camera_rig_advance_animation_001588C0, 0x00197578u);
    g.cycles(2);
    if (reached != 0ull) {
        g.cycles(2);
        g.write8(base + menu_seleccion_deslizante::estado_deslizamiento, estado_deslizamiento::en_reposo);
        co_await g.loop(0x00197500u);
        g.cycles(2);
    } else {
        g.cycles(1);
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// Direcciones de retorno del ayudante ms_step_entries (una copia por clase).
struct MsStepBacks {
    std::uint32_t first;
    std::uint32_t second;
    std::uint32_t place;
    std::uint32_t reset;
    std::uint32_t start;
    std::uint32_t count;
    std::uint32_t after;
    std::uint32_t inner;
    std::uint32_t check;
};

// Ayudante de step_entries_00271B80 y FUN_00272440: con el paso +60 en 0 llama dos veces al metodo +84 (tabla +56), coloca la
// entrada +80 + 4640 en (0, 0, 30000, 1) con sprite_set_position_0014C5C0, la reinicia (store_f12_then_method_28_003AFA90) y la arranca (build_vectors_then_call_3af530_003AF4E0 con
// 1.0 y 120.0) y avanza el paso; con el paso en 1 pide la cantidad al metodo +84 y, si ninguna entrada de 464 bytes
// desde +80 esta ocupada (menu_panel_has_busy_child_003AFAE0), pone el estado +0 en 4 y el paso en 0.
Task ms_step_entries(Guest &g, MsStepBacks backs) {
    Cpu &c = *g.c;
    li(c, v1, 1u);
    c.r[a1].d[0] = g.read16(c.r[a0].w[0] + 60u);
    g.cycles(11);
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t base = u32(self);
    if (c.r[a1].d[0] != c.r[v1].d[0]) {
        g.cycles(2);
        if (c.r[a1].d[0] != 0ull) {
            g.cycles(2);
        } else {
            li(c, v0, f32(30000.0f));
            g.write32(c.r[sp].w[0] + 96u, 0u);
            g.write32(c.r[sp].w[0] + 100u, 0u);
            g.write32(c.r[sp].w[0] + 104u, c.r[v0].w[0]);
            li(c, v0, f32(1.0f));
            g.write32(c.r[sp].w[0] + 108u, c.r[v0].w[0]);
            std::uint32_t method = g.read32(base + 56u);
            method = g.read32(method + 84u);
            g.cycles(11);
            co_await g.invoke(method, backs.first);
            method = g.read32(base + 56u);
            method = g.read32(method + 84u);
            g.cycles(4);
            c.r[a0].d[0] = self;
            co_await g.invoke(method, backs.second);
            li(c, v0, g.read32(base + 80u));
            li(c, a1, c.r[sp].w[0] + 96u);
            const std::uint64_t entry = word(c.r[v0].w[0] + 4640u);
            g.cycles(5);
            c.r[a0].d[0] = entry;
            co_await g.invoke(fn::sprite_set_position_0014C5C0, backs.place);
            c.f[12] = 0u;
            c.r[a0].d[0] = entry;
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(fn::store_f12_then_method_28_003AFA90, backs.reset);
            li(c, v0, f32(1.0f));
            c.r[a0].d[0] = entry;
            c.f[13] = c.r[v0].w[0];
            li(c, a1, 3u);
            c.f[12] = 0u;
            li(c, v0, f32(120.0f));
            c.f[14] = c.r[v0].w[0];
            g.cycles(9);
            li(c, a2, 1u);
            co_await g.invoke(fn::build_vectors_then_call_3af530_003AF4E0, backs.start);
            c.r[v1].d[0] = g.read16(base + 60u);
            li(c, v1, c.r[v1].w[0] + 1u);
            g.cycles(4);
            g.write16(base + 60u, u16(c.r[v1].w[0]));
        }
    } else {
        std::uint32_t method = g.read32(base + 56u);
        method = g.read32(method + 84u);
        g.cycles(4);
        co_await g.invoke(method, backs.count);
        const std::uint64_t count = c.r[v0].d[0];
        c.r[v1].d[0] = 0ull < count ? 1ull : 0ull;
        g.cycles(4);
        bool busy = false;
        if (c.r[v1].d[0] != 0ull) {
            std::uint64_t index = 0ull;
            std::uint64_t offset = 0ull;
            g.cycles(1);
            bool again = false;
            do {
                li(c, v0, g.read32(base + 80u));
                g.cycles(3);
                li(c, a0, c.r[v0].w[0] + u32(offset));
                co_await g.invoke(fn::menu_panel_has_busy_child_003AFAE0, backs.check);
                c.r[v1].d[0] = 0ull < c.r[v0].d[0] ? 1ull : 0ull;
                c.r[v1].d[0] = c.r[v1].d[0] ^ 1ull;
                g.cycles(4);
                if (c.r[v1].d[0] == 0ull) {
                    g.cycles(2);
                    busy = true;
                    co_await g.loop(backs.after);
                    break;
                }
                index = word(u32(index) + 1u);
                c.r[v1].d[0] = index < count ? 1ull : 0ull;
                g.cycles(4);
                again = c.r[v1].d[0] != 0ull;
                offset = word(u32(offset) + 464u);
                if (again) {
                    co_await g.loop(backs.inner);
                }
            } while (again);
            if (!busy) {
                g.cycles(2);
                co_await g.loop(backs.after);
            }
        }
        g.cycles(2);
        if (busy) {
            g.cycles(8);
            co_return c.r[v0].d[0];
        }
        li(c, v1, 4u);
        g.write16(base, u16(c.r[v1].w[0]));
        g.write16(base + 60u, 0u);
        g.cycles(3);
    }
    g.cycles(9);
    co_return c.r[v0].d[0];
}

// FUN_00271B80: avanza la secuencia de entradas de esta clase (ver ms_step_entries).
Task step_entries_271b80(Guest &g) {
    return ms_step_entries(g, MsStepBacks{0x00271BE8u, 0x00271BF8u, 0x00271C0Cu, 0x00271C1Cu, 0x00271C40u,
                                          0x00271C60u, 0x00271C70u, 0x00271C90u, 0x00271C9Cu});
}

// FUN_00272440: igual que step_entries_00271B80 para otra clase de la misma familia.
Task step_entries_272440(Guest &g) {
    return ms_step_entries(g, MsStepBacks{0x002724A8u, 0x002724B8u, 0x002724CCu, 0x002724DCu, 0x00272500u,
                                          0x00272520u, 0x00272530u, 0x00272550u, 0x0027255Cu});
}

// FUN_00272D00: igual que step_entries_00271B80 para una tercera clase de la misma familia.
Task step_entries_272d00(Guest &g) {
    return ms_step_entries(g, MsStepBacks{0x00272D68u, 0x00272D78u, 0x00272D8Cu, 0x00272D9Cu, 0x00272DC0u,
                                          0x00272DE0u, 0x00272DF0u, 0x00272E10u, 0x00272E1Cu});
}

// FUN_001912D0: para los 10 pares de objetos (+360 y +400 de cada ranura de 4 bytes) avanza el tiempo +452 en
// 0.05 por el paso de 0x00511710; por debajo de 1.25 y por encima de 0 reinicia los dos objetos si task_finish_state_after_2_frames_0013EE30 no
// da 1 (metodo +40), los coloca con menu_sprites_layout_by_depth_position_00191B50 (byte +440 de la ranura, +60 y la escala +1328 de +68) y llama a su
// metodo +36; desde 1.25 llama al metodo +44 de cada uno que task_finish_state_after_2_frames_0013EE30 marque con 1.
Task fade_pairs_1912d0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t base = u32(self);
    std::uint64_t index = 0ull;
    std::uint32_t slot = base;
    g.cycles(10);
    for (;;) {
        li(c, v1, 0x00510000u);
        li(c, a0, 0x3D4C0000u);
        std::uint32_t fp2 = g.read32(slot + 452u);
        c.r[a1].d[0] = c.r[a0].d[0] | 52429ull;  // = 0.05f
        const std::uint32_t fp3 = g.read32(c.r[v1].w[0] + 5904u);  // dato paso_tiempo_combate
        li(c, a0, f32(1.25f));
        const std::uint32_t fp1 = 0u;
        const std::uint32_t fp4 = c.r[a1].w[0];
        c.f[0] = c.r[a0].w[0];
        c.facc = fp::ee::add(c.fcr31, fp1, fp2);
        fp2 = fp::ee::madd(c.fcr31, c.facc, fp4, fp3);
        fpu_compare(c, fp::key(fp2) < fp::key(c.f[0]));
        g.cycles(15);
        g.write32(slot + 452u, fp2);
        if ((c.fcr31 & kFpuCondition) == 0) {
            li(c, v0, g.read32(slot + 360u));
            g.cycles(3);
            li(c, a0, g.read32(c.r[v0].w[0] + 12u));
            co_await g.invoke(fn::task_finish_state_after_2_frames_0013EE30, 0x00191404u);
            li(c, v1, 1u);
            g.cycles(3);
            if (c.r[v0].d[0] == c.r[v1].d[0]) {
                li(c, a0, g.read32(slot + 360u));
                std::uint32_t method = g.read32(c.r[a0].w[0] + 8u);
                method = g.read32(method + 44u);
                g.cycles(5);
                co_await g.invoke(method, 0x00191424u);
                g.cycles(1);
            }
            li(c, v0, g.read32(slot + 400u));
            g.cycles(3);
            li(c, a0, g.read32(c.r[v0].w[0] + 12u));
            co_await g.invoke(fn::task_finish_state_after_2_frames_0013EE30, 0x00191434u);
            li(c, v1, 1u);
            g.cycles(3);
            if (c.r[v0].d[0] != c.r[v1].d[0]) {
                co_await g.loop(0x001913E0u);
            } else {
                li(c, a0, g.read32(slot + 400u));
                std::uint32_t method = g.read32(c.r[a0].w[0] + 8u);
                method = g.read32(method + 44u);
                g.cycles(5);
                co_await g.invoke(method, 0x00191454u);
                g.cycles(2);
                co_await g.loop(0x001913E0u);
            }
        } else {
            fpu_compare(c, fp::key(fp2) <= fp::key(fp1));
            g.cycles(3);
            if ((c.fcr31 & kFpuCondition) == 0) {
                const std::uint32_t first = g.read32(slot + 360u);
                li(c, a0, g.read32(first + 12u));
                g.cycles(4);
                const std::uint32_t second = g.read32(slot + 400u);
                co_await g.invoke(fn::task_finish_state_after_2_frames_0013EE30, 0x00191350u);
                li(c, v1, 1u);
                g.cycles(3);
                if (c.r[v0].d[0] != c.r[v1].d[0]) {
                    std::uint32_t method = g.read32(first + 8u);
                    method = g.read32(method + 40u);
                    g.cycles(4);
                    c.r[a0].d[0] = word(first);
                    co_await g.invoke(method, 0x0019136Cu);
                    g.cycles(1);
                }
                g.cycles(2);
                li(c, a0, g.read32(second + 12u));
                co_await g.invoke(fn::task_finish_state_after_2_frames_0013EE30, 0x00191378u);
                li(c, v1, 1u);
                g.cycles(3);
                if (c.r[v0].d[0] != c.r[v1].d[0]) {
                    std::uint32_t method = g.read32(second + 8u);
                    method = g.read32(method + 40u);
                    g.cycles(4);
                    c.r[a0].d[0] = word(second);
                    co_await g.invoke(method, 0x00191394u);
                    g.cycles(1);
                }
                li(c, v1, g.read32(base + menu_texturas_mezcladas::contexto_menu));
                li(c, v0, base + u32(index));
                li(c, a2, g.read32(base + menu_texturas_mezcladas::fila_elegida));
                c.r[a3].d[0] = g.read8(c.r[v0].w[0] + 440u);
                c.f[12] = g.read32(slot + 452u);
                c.r[a0].d[0] = word(first);
                c.f[13] = g.read32(c.r[v1].w[0] + 1328u);
                g.cycles(9);
                c.r[a1].d[0] = word(second);
                co_await g.invoke(fn::menu_sprites_layout_by_depth_position_00191B50, 0x001913BCu);
                std::uint32_t method = g.read32(first + 8u);
                method = g.read32(method + 36u);
                g.cycles(4);
                c.r[a0].d[0] = word(first);
                co_await g.invoke(method, 0x001913CCu);
                method = g.read32(second + 8u);
                method = g.read32(method + 36u);
                g.cycles(4);
                c.r[a0].d[0] = word(second);
                co_await g.invoke(method, 0x001913DCu);
                g.cycles(1);
            }
        }
        index = word(u32(index) + 1u);
        c.r[v1].d[0] = i64(index) < 10ll ? 1ull : 0ull;
        g.cycles(4);
        slot = slot + 4u;
        if (c.r[v1].d[0] == 0ull) {
            break;
        }
        co_await g.loop(0x001912F8u);
    }
    g.cycles(10);
    co_return c.r[v0].d[0];
}

// FUN_00273C00: constructor: base task_construct_00136ED0 con 1536, tablas 0x004CAD90 (+56, +20, +36), paso +60 en 0, campos
// +64..+88 en 0, y las entradas de 8 bytes desde +100 hasta +124 en (-1, 0xFFFF).
Task construct_273c00(Guest &g) {
    Cpu &c = *g.c;
    li(c, a1, 1536u);
    g.cycles(6);
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t base = u32(self);
    co_await g.invoke(fn::task_construct_00136ED0, 0x00273C18u);
    li(c, v1, 0x004C0000u);
    li(c, v0, 0x004C0000u);
    li(c, v1, c.r[v1].w[0] + 14016u);  // dato tv_capa_de_pantalla
    li(c, a0, 0x004D0000u);
    g.write32(base + tarea_menu_con_capa::tabla_virtual, c.r[v1].w[0]);
    li(c, v0, c.r[v0].w[0] + 14024u);  // dato tv_tarea_con_base_comun
    li(c, v1, 0x004C0000u);
    g.write32(base + tarea_menu_con_capa::tabla_virtual_base_1, c.r[v0].w[0]);
    li(c, v1, c.r[v1].w[0] + 14036u);  // dato tv_tarea_hija_de_pantallas
    li(c, v0, 0x004D0000u);
    g.write32(base + tarea_menu_con_capa::tabla_virtual_base_2, c.r[v1].w[0]);
    li(c, v0, c.r[v0].w[0] - 21104u);
    g.write16(base + 60u, 0u);
    li(c, v1, 0x004D0000u);
    g.write32(base + tarea_menu_con_capa::tabla_virtual, c.r[v0].w[0]);
    li(c, a0, c.r[a0].w[0] - 21096u);
    li(c, v1, c.r[v1].w[0] - 21084u);  // dato tv_tarea_menu_con_capa
    g.write32(base + tarea_menu_con_capa::tabla_virtual_base_1, c.r[a0].w[0]);
    g.write32(base + tarea_menu_con_capa::tabla_virtual_base_2, c.r[v1].w[0]);
    li(c, v0, base + 100u);
    g.write32(base + tarea_menu_con_capa::selector_metodo, 0u);
    li(c, a2, c.r[v0].w[0] + 8u);
    g.write32(base + 68u, 0u);
    li(c, v0, base + 124u);
    g.write32(base + 72u, 0u);
    li(c, v1, 0u - 1u);
    g.write32(base + tarea_menu_con_capa::referencia_liberable, 0u);
    bool lt = c.r[a2].d[0] < c.r[v0].d[0];
    g.write32(base + tarea_menu_con_capa::arreglo_entradas, 0u);
    g.write32(base + tarea_menu_con_capa::arreglo_texturas, 0u);
    g.write16(base + 88u, 0u);
    g.write32(base + 100u, c.r[v1].w[0]);
    g.cycles(34);
    g.write16(base + 104u, u16(c.r[v1].w[0]));
    if (lt) {
        li(c, a1, base + 108u);
        li(c, a0, base + 60u);
        li(c, v0, c.r[v0].w[0] - c.r[a1].w[0]);
        li(c, v1, c.r[v0].w[0] + 7u);
        g.cycles(6);
        li(c, v0, u32(i32(c.r[v1].w[0]) >> 3));
        if (c.r[v1].sd[0] < 0) {
            li(c, v0, c.r[v1].w[0] + 7u);
            li(c, v0, u32(i32(c.r[v0].w[0]) >> 3));
            g.cycles(2);
        }
        li(c, v0, c.r[v0].w[0] + 1u);
        lt = c.r[v0].sd[0] < 9ll;
        g.cycles(4);
        if (!lt) {
            li(c, v0, base + 124u);
            lt = c.r[v0].d[0] < c.r[a1].d[0];
            g.cycles(4);
            if (!lt) {
                li(c, v1, 0u - 1u);
                g.cycles(1);
                bool again = false;
                do {
                    const std::uint32_t p = c.r[a2].w[0];
                    for (std::uint32_t k = 0u; k < 64u; k += 8u) {
                        g.write32(p + k, c.r[v1].w[0]);
                        g.write16(p + k + 4u, u16(c.r[v1].w[0]));
                    }
                    li(c, a2, c.r[a2].w[0] + 64u);
                    c.r[v0].d[0] = c.r[a2].d[0] < c.r[a0].d[0] ? 1ull : 0ull;
                    g.cycles(20);
                    again = c.r[v0].d[0] != 0ull;
                    if (again) {
                        co_await g.loop(0x00273CE4u);
                    }
                } while (again);
                g.cycles(1);
            }
        }
        li(c, a0, base + 124u);
        lt = c.r[a2].d[0] < c.r[a0].d[0];
        g.cycles(4);
        if (lt) {
            li(c, v1, 0u - 1u);
            g.cycles(1);
            bool again = false;
            do {
                g.write32(c.r[a2].w[0], c.r[v1].w[0]);
                g.write16(c.r[a2].w[0] + 4u, u16(c.r[v1].w[0]));
                li(c, a2, c.r[a2].w[0] + 8u);
                c.r[v0].d[0] = c.r[a2].d[0] < c.r[a0].d[0] ? 1ull : 0ull;
                g.cycles(7);
                again = c.r[v0].d[0] != 0ull;
                if (again) {
                    co_await g.loop(0x00273D4Cu);
                }
            } while (again);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_0018C0C0: libera los dos objetos de +200 y +204 (tabla 0x004BD310 en +388, metodo +24 de +72 sobre +64,
// destruct_0014AC40 con -1 y operator_delete_00100400) y para las 4 ranuras desde +64 libera los hijos +4, +8, +52, +56 y +64 de cada
// entrada (metodo +8 con 1), la entrada misma y los bloques +80 y +96.
Task release_slots_18c0c0(Guest &g) {
    Cpu &c = *g.c;
    std::uint64_t self = c.r[a0].d[0];
    std::uint64_t child = word(g.read32(c.r[a0].w[0] + pantalla_modo_fundido::hijo_ventana_1));
    g.cycles(8);
    if (child != 0ull) {
        const std::uint32_t p = u32(child);
        li(c, v0, 0x004C0000u);
        li(c, v0, c.r[v0].w[0] - 11504u);  // dato tv_caja_ventana
        g.write32(p + 388u, c.r[v0].w[0]);
        std::uint32_t method = g.read32(p + 72u);
        method = g.read32(method + 24u);
        g.cycles(7);
        li(c, a0, p + 64u);
        co_await g.invoke(method, 0x0018C0FCu);
        li(c, a0, p + 64u);
        li(c, a1, 0u - 1u);
        g.cycles(4);
        g.write8(p + 384u, 0u);
        co_await g.invoke(fn::destruct_0014AC40, 0x0018C10Cu);
        g.cycles(2);
        c.r[a0].d[0] = child;
        co_await g.invoke(fn::operator_delete_00100400, 0x0018C114u);
    }
    g.write32(u32(self) + 200u, 0u);
    child = word(g.read32(u32(self) + 204u));
    g.cycles(4);
    if (child != 0ull) {
        const std::uint32_t p = u32(child);
        li(c, v0, 0x004C0000u);
        li(c, v0, c.r[v0].w[0] - 11504u);  // dato tv_caja_ventana
        g.write32(p + 388u, c.r[v0].w[0]);
        std::uint32_t method = g.read32(p + 72u);
        method = g.read32(method + 24u);
        g.cycles(7);
        li(c, a0, p + 64u);
        co_await g.invoke(method, 0x0018C140u);
        li(c, a0, p + 64u);
        li(c, a1, 0u - 1u);
        g.cycles(4);
        g.write8(p + 384u, 0u);
        co_await g.invoke(fn::destruct_0014AC40, 0x0018C150u);
        g.cycles(2);
        c.r[a0].d[0] = child;
        co_await g.invoke(fn::operator_delete_00100400, 0x0018C158u);
    }
    g.write32(u32(self) + 204u, 0u);
    std::uint64_t index = 0ull;
    g.cycles(2);
    bool again = false;
    do {
        const std::uint32_t slot = u32(self);
        const std::uint64_t entry = word(g.read32(slot + 64u));
        g.cycles(3);
        if (entry != 0ull) {
            const std::uint32_t e = u32(entry);
            li(c, a0, g.read32(e + 4u));
            g.cycles(3);
            if (c.r[a0].d[0] != 0ull) {
                std::uint32_t method = g.read32(c.r[a0].w[0] + 60u);
                method = g.read32(method + 8u);
                g.cycles(4);
                li(c, a1, 1u);
                co_await g.invoke(method, 0x0018C188u);
            }
            g.write32(e + 4u, 0u);
            li(c, a0, g.read32(e + 8u));
            g.cycles(4);
            if (c.r[a0].d[0] != 0ull) {
                std::uint32_t method = g.read32(c.r[a0].w[0] + 8u);
                method = g.read32(method + 8u);
                g.cycles(4);
                li(c, a1, 1u);
                co_await g.invoke(method, 0x0018C1A8u);
            }
            g.write32(e + 8u, 0u);
            li(c, a0, g.read32(e + 52u));
            g.cycles(4);
            if (c.r[a0].d[0] != 0ull) {
                std::uint32_t method = g.read32(c.r[a0].w[0] + 60u);
                method = g.read32(method + 8u);
                g.cycles(4);
                li(c, a1, 1u);
                co_await g.invoke(method, 0x0018C1C8u);
            }
            g.write32(e + 52u, 0u);
            li(c, a0, g.read32(e + 56u));
            g.cycles(4);
            if (c.r[a0].d[0] != 0ull) {
                std::uint32_t method = g.read32(c.r[a0].w[0] + 8u);
                method = g.read32(method + 8u);
                g.cycles(4);
                li(c, a1, 1u);
                co_await g.invoke(method, 0x0018C1E8u);
            }
            g.write32(e + 56u, 0u);
            li(c, a0, g.read32(e + 64u));
            g.cycles(4);
            if (c.r[a0].d[0] != 0ull) {
                std::uint32_t method = g.read32(c.r[a0].w[0] + 16u);
                method = g.read32(method + 8u);
                g.cycles(4);
                li(c, a1, 1u);
                co_await g.invoke(method, 0x0018C208u);
            }
            c.r[a0].d[0] = entry;
            g.cycles(3);
            g.write32(e + 64u, 0u);
            co_await g.invoke(fn::operator_delete_00100400, 0x0018C214u);
            g.cycles(1);
        }
        g.write32(slot + 64u, 0u);
        g.cycles(3);
        li(c, a0, g.read32(slot + 80u));
        co_await g.invoke(fn::operator_delete_00100400, 0x0018C224u);
        g.write32(slot + 80u, 0u);
        g.cycles(3);
        li(c, a0, g.read32(slot + 96u));
        co_await g.invoke(fn::operator_delete_00100400, 0x0018C230u);
        index = word(u32(index) + 1u);
        g.write32(slot + 96u, 0u);
        c.r[v1].d[0] = i64(index) < 4ll ? 1ull : 0ull;
        g.cycles(5);
        again = c.r[v1].d[0] != 0ull;
        self = word(slot + 4u);
        if (again) {
            co_await g.loop(0x0018C160u);
        }
    } while (again);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_00365590: libera (metodo +8 con 1 de la tabla de cada objeto) los objetos de +144, +96, +100, +112 y +468, las
// 80 ranuras desde +148, las 2 desde +104 y las 2 desde +472, dejando cada puntero en 0.
Task release_parts_00365590(Guest &g) {
    Cpu &c = *g.c;
    std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t base = u32(self);
    li(c, a0, g.read32(c.r[a0].w[0] + 144u));
    g.cycles(9);
    if (c.r[a0].d[0] != 0ull) {
        std::uint32_t method = g.read32(c.r[a0].w[0] + 60u);
        method = g.read32(method + 8u);
        g.cycles(4);
        li(c, a1, 1u);
        co_await g.invoke(method, 0x003655C4u);
    }
    g.write32(base + 144u, 0u);
    li(c, a0, g.read32(base + 96u));
    g.cycles(4);
    if (c.r[a0].d[0] != 0ull) {
        std::uint32_t method = g.read32(c.r[a0].w[0] + 12u);
        method = g.read32(method + 8u);
        g.cycles(4);
        li(c, a1, 1u);
        co_await g.invoke(method, 0x003655E4u);
    }
    g.write32(base + 96u, 0u);
    li(c, a0, g.read32(base + 100u));
    g.cycles(4);
    if (c.r[a0].d[0] != 0ull) {
        std::uint32_t method = g.read32(c.r[a0].w[0] + 144u);
        method = g.read32(method + 8u);
        g.cycles(4);
        li(c, a1, 1u);
        co_await g.invoke(method, 0x00365604u);
    }
    g.write32(base + 100u, 0u);
    li(c, a0, g.read32(base + 112u));
    g.cycles(4);
    if (c.r[a0].d[0] != 0ull) {
        std::uint32_t method = g.read32(c.r[a0].w[0] + 12u);
        method = g.read32(method + 8u);
        g.cycles(4);
        li(c, a1, 1u);
        co_await g.invoke(method, 0x00365624u);
    }
    g.write32(base + 112u, 0u);
    li(c, a0, g.read32(base + 468u));
    g.cycles(4);
    if (c.r[a0].d[0] != 0ull) {
        std::uint32_t method = g.read32(c.r[a0].w[0] + 60u);
        method = g.read32(method + 8u);
        g.cycles(4);
        li(c, a1, 1u);
        co_await g.invoke(method, 0x00365644u);
    }
    g.write32(base + 468u, 0u);
    std::uint64_t index = 0ull;
    std::uint64_t slot = self;
    g.cycles(3);
    bool again = false;
    do {
        li(c, a0, g.read32(u32(slot) + 148u));
        g.cycles(3);
        if (c.r[a0].d[0] != 0ull) {
            std::uint32_t method = g.read32(c.r[a0].w[0] + 12u);
            method = g.read32(method + 8u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(method, 0x0036566Cu);
            g.cycles(1);
        }
        index = word(u32(index) + 1u);
        g.write32(u32(slot) + 148u, 0u);
        c.r[v1].d[0] = i64(index) < 80ll ? 1ull : 0ull;
        g.cycles(5);
        again = c.r[v1].d[0] != 0ull;
        slot = word(u32(slot) + 4u);
        if (again) {
            co_await g.loop(0x00365650u);
        }
    } while (again);
    index = 0ull;
    slot = self;
    g.cycles(2);
    do {
        li(c, a0, g.read32(u32(slot) + 104u));
        g.cycles(3);
        if (c.r[a0].d[0] != 0ull) {
            std::uint32_t method = g.read32(c.r[a0].w[0] + 60u);
            method = g.read32(method + 8u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(method, 0x003656A8u);
        }
        index = word(u32(index) + 1u);
        g.write32(u32(slot) + 104u, 0u);
        c.r[v1].d[0] = i64(index) < 2ll ? 1ull : 0ull;
        g.cycles(5);
        again = c.r[v1].d[0] != 0ull;
        slot = word(u32(slot) + 4u);
        if (again) {
            co_await g.loop(0x0036568Cu);
        }
    } while (again);
    index = 0ull;
    g.cycles(1);
    do {
        li(c, a0, g.read32(u32(self) + 472u));
        g.cycles(3);
        if (c.r[a0].d[0] != 0ull) {
            std::uint32_t method = g.read32(c.r[a0].w[0] + 8u);
            method = g.read32(method + 8u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(method, 0x003656DCu);
            g.cycles(1);
        }
        index = word(u32(index) + 1u);
        g.write32(u32(self) + 472u, 0u);
        c.r[v1].d[0] = i64(index) < 2ll ? 1ull : 0ull;
        g.cycles(5);
        again = c.r[v1].d[0] != 0ull;
        self = word(u32(self) + 4u);
        if (again) {
            co_await g.loop(0x003656C0u);
        }
    } while (again);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_0026E430: libera (metodo +8 con 1) los objetos de +4, +8 y +12, el bloque +364 (operator_delete_array_00100380 sobre la cabecera
// de 16 bytes), +356 tras call_0032e6f0_00319350_0032E6F0 con +352 (metodo +24), +352, las 13 ranuras de +16, +68 y +120, y el objeto
// +380 (release_members_0026BB20 y operator_delete_00100400); deja +176 y cada puntero en 0.
Task release_parts_0026E430(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t base = u32(self);
    li(c, a0, g.read32(c.r[a0].w[0] + 4u));
    g.cycles(9);
    if (c.r[a0].d[0] != 0ull) {
        std::uint32_t method = g.read32(c.r[a0].w[0] + 276u);
        method = g.read32(method + 8u);
        g.cycles(4);
        li(c, a1, 1u);
        co_await g.invoke(method, 0x0026E464u);
    }
    g.write32(base + 4u, 0u);
    li(c, a0, g.read32(base + 8u));
    g.cycles(4);
    if (c.r[a0].d[0] != 0ull) {
        std::uint32_t method = g.read32(c.r[a0].w[0] + 44u);
        method = g.read32(method + 8u);
        g.cycles(4);
        li(c, a1, 1u);
        co_await g.invoke(method, 0x0026E484u);
    }
    g.write32(base + 8u, 0u);
    li(c, v1, g.read32(base + 364u));
    g.cycles(4);
    if (c.r[v1].d[0] != 0ull) {
        g.cycles(2);
        li(c, a0, c.r[v1].w[0] - 16u);
        co_await g.invoke(fn::operator_delete_array_00100380, 0x0026E49Cu);
    }
    g.write32(base + 364u, 0u);
    li(c, a0, g.read32(base + 12u));
    g.cycles(4);
    if (c.r[a0].d[0] != 0ull) {
        std::uint32_t method = g.read32(c.r[a0].w[0] + 276u);
        method = g.read32(method + 8u);
        g.cycles(4);
        li(c, a1, 1u);
        co_await g.invoke(method, 0x0026E4BCu);
    }
    g.write32(base + 12u, 0u);
    li(c, a1, g.read32(base + 356u));
    g.cycles(4);
    if (c.r[a1].d[0] != 0ull) {
        g.cycles(2);
        li(c, a0, g.read32(base + 352u));
        co_await g.invoke(fn::call_0032e6f0_00319350_0032E6F0, 0x0026E4D4u);
        li(c, a0, g.read32(base + 356u));
        g.cycles(3);
        if (c.r[a0].d[0] != 0ull) {
            std::uint32_t method = g.read32(c.r[a0].w[0]);
            method = g.read32(method + 24u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(method, 0x0026E4F0u);
        }
        g.write32(base + 356u, 0u);
        g.cycles(1);
    }
    li(c, a0, g.read32(base + 352u));
    g.cycles(3);
    if (c.r[a0].d[0] != 0ull) {
        std::uint32_t method = g.read32(c.r[a0].w[0] + 16u);
        method = g.read32(method + 8u);
        g.cycles(4);
        li(c, a1, 1u);
        co_await g.invoke(method, 0x0026E510u);
    }
    g.write32(base + 352u, 0u);
    std::uint64_t index = 0ull;
    g.write32(base + 176u, 0u);
    std::uint64_t slot = self;
    g.cycles(4);
    bool again = false;
    do {
        const std::uint32_t s = u32(slot);
        li(c, a0, g.read32(s + 16u));
        g.cycles(3);
        if (c.r[a0].d[0] != 0ull) {
            std::uint32_t method = g.read32(c.r[a0].w[0] + 276u);
            method = g.read32(method + 8u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(method, 0x0026E53Cu);
            g.cycles(1);
        }
        g.write32(s + 16u, 0u);
        li(c, a0, g.read32(s + 68u));
        g.cycles(4);
        if (c.r[a0].d[0] != 0ull) {
            std::uint32_t method = g.read32(c.r[a0].w[0] + 44u);
            method = g.read32(method + 8u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(method, 0x0026E560u);
        }
        g.write32(s + 68u, 0u);
        li(c, a0, g.read32(s + 120u));
        g.cycles(4);
        if (c.r[a0].d[0] != 0ull) {
            std::uint32_t method = g.read32(c.r[a0].w[0] + 44u);
            method = g.read32(method + 8u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(method, 0x0026E580u);
        }
        index = word(u32(index) + 1u);
        g.write32(s + 120u, 0u);
        c.r[v1].d[0] = i64(index) < 13ll ? 1ull : 0ull;
        g.cycles(5);
        again = c.r[v1].d[0] != 0ull;
        slot = word(s + 4u);
        if (again) {
            co_await g.loop(0x0026E520u);
        }
    } while (again);
    const std::uint64_t owned = word(g.read32(base + 380u));
    g.cycles(3);
    if (owned != 0ull) {
        g.cycles(2);
        c.r[a0].d[0] = owned;
        co_await g.invoke(fn::release_members_0026BB20, 0x0026E5A8u);
        g.cycles(2);
        c.r[a0].d[0] = owned;
        co_await g.invoke(fn::operator_delete_00100400, 0x0026E5B0u);
    }
    g.write32(base + 380u, 0u);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// Cuerpo comun de place_entries_00271430 y place_entries_00271CF0 (iguales salvo las direcciones): con el estado +60 en 0 pide la
// cantidad de entradas (metodo +84 de la tabla +56), por cada una llama dos veces mas al metodo +84 y coloca la
// entrada de 464 bytes de +80 con build_vectors_then_call_3af530_003AF4E0 (3, 2, 1.0, 0, 180.0), y avanza el estado; con el estado en 1 revisa
// cada entrada con menu_panel_has_busy_child_003AFAE0 y, si ninguna sigue activa, pone el modo 4 en +0 y el estado +60 en 0.
struct MsPlaceBacks {
    std::uint32_t count;
    std::uint32_t after;
    std::uint32_t check_count;
    std::uint32_t checked;
    std::uint32_t place_loop;
    std::uint32_t first;
    std::uint32_t second;
    std::uint32_t place;
    std::uint32_t check_loop;
    std::uint32_t test;
};

static Task ms_place_entries(Guest &g, MsPlaceBacks backs) {
    Cpu &c = *g.c;
    li(c, v1, 1u);
    c.r[a1].d[0] = g.read16(c.r[a0].w[0] + 60u);
    g.cycles(11);
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t base = u32(self);
    if (c.r[a1].d[0] != c.r[v1].d[0]) {
        g.cycles(2);
        if (c.r[a1].d[0] != 0ull) {
            g.cycles(2);
        } else {
            std::uint32_t method = g.read32(c.r[a0].w[0] + 56u);
            method = g.read32(method + 84u);
            g.cycles(4);
            co_await g.invoke(method, backs.count);
            const std::uint64_t count = c.r[v0].d[0];
            c.r[v1].d[0] = 0ull < count ? 1ull : 0ull;
            g.cycles(4);
            std::uint64_t index = 0ull;
            if (c.r[v1].d[0] != 0ull) {
                bool again = false;
                do {
                    method = g.read32(base + 56u);
                    method = g.read32(method + 84u);
                    g.cycles(4);
                    c.r[a0].d[0] = self;
                    co_await g.invoke(method, backs.first);
                    method = g.read32(base + 56u);
                    method = g.read32(method + 84u);
                    g.cycles(4);
                    c.r[a0].d[0] = self;
                    co_await g.invoke(method, backs.second);
                    li(c, a0, g.read32(base + 80u));
                    li(c, v0, u32(index) << 3);
                    li(c, v0, c.r[v0].w[0] - u32(index));
                    li(c, v1, f32(1.0f));
                    li(c, a1, c.r[v0].w[0] << 2);
                    li(c, a2, c.r[a1].w[0] + u32(index));
                    li(c, v0, f32(180.0f));
                    li(c, a3, c.r[a2].w[0] << 4);
                    li(c, a1, 3u);
                    c.f[12] = c.r[v1].w[0];
                    li(c, a2, 2u);
                    c.f[14] = c.r[v0].w[0];
                    c.f[13] = 0u;
                    g.cycles(15);
                    li(c, a0, c.r[a0].w[0] + c.r[a3].w[0]);
                    co_await g.invoke(fn::build_vectors_then_call_3af530_003AF4E0, backs.place);
                    index = word(u32(index) + 1u);
                    c.r[v1].d[0] = index < count ? 1ull : 0ull;
                    g.cycles(4);
                    again = c.r[v1].d[0] != 0ull;
                    if (again) {
                        co_await g.loop(backs.place_loop);
                    }
                } while (again);
                g.cycles(2);
                c.r[v1].d[0] = g.read16(base + 60u);
                co_await g.loop(backs.after);
            } else {
                c.r[v1].d[0] = g.read16(base + 60u);
                g.cycles(1);
            }
            li(c, v1, c.r[v1].w[0] + 1u);
            g.cycles(3);
            g.write16(base + 60u, u16(c.r[v1].w[0]));
        }
    } else {
        std::uint32_t method = g.read32(c.r[a0].w[0] + 56u);
        method = g.read32(method + 84u);
        g.cycles(4);
        bool busy = false;
        co_await g.invoke(method, backs.check_count);
        const std::uint64_t count = c.r[v0].d[0];
        c.r[v1].d[0] = 0ull < count ? 1ull : 0ull;
        g.cycles(4);
        std::uint64_t index = 0ull;
        if (c.r[v1].d[0] != 0ull) {
            std::uint64_t offset = 0ull;
            g.cycles(1);
            bool again = false;
            do {
                li(c, v0, g.read32(base + 80u));
                g.cycles(3);
                li(c, a0, c.r[v0].w[0] + u32(offset));
                co_await g.invoke(fn::menu_panel_has_busy_child_003AFAE0, backs.test);
                c.r[v1].d[0] = 0ull < c.r[v0].d[0] ? 1ull : 0ull;
                c.r[v1].d[0] = c.r[v1].d[0] ^ 1ull;
                g.cycles(4);
                if (c.r[v1].d[0] == 0ull) {
                    g.cycles(2);
                    busy = true;
                    break;
                }
                index = word(u32(index) + 1u);
                c.r[v1].d[0] = index < count ? 1ull : 0ull;
                g.cycles(4);
                again = c.r[v1].d[0] != 0ull;
                offset = word(u32(offset) + 464u);
                if (again) {
                    co_await g.loop(backs.check_loop);
                }
            } while (again);
            if (!busy) {
                g.cycles(2);
            }
            co_await g.loop(backs.checked);
        }
        g.cycles(2);
        if (busy) {
            g.cycles(1);
            g.cycles(7);
            co_return c.r[v0].d[0];
        }
        li(c, v1, 4u);
        g.write16(base, u16(c.r[v1].w[0]));
        g.write16(base + 60u, 0u);
        g.cycles(3);
    }
    g.cycles(2);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_00271430: cuerpo comun (ms_place_entries) con sus direcciones.
Task place_entries_271430(Guest &g) {
    return ms_place_entries(g, MsPlaceBacks{0x0027147Cu, 0x00271490u, 0x002714ACu, 0x002714BCu, 0x002714D8u,
                                            0x002714E8u, 0x002714F8u, 0x00271534u, 0x00271550u, 0x0027155Cu});
}

// FUN_00271CF0: cuerpo comun (ms_place_entries) con sus direcciones.
Task place_entries_271cf0(Guest &g) {
    return ms_place_entries(g, MsPlaceBacks{0x00271D3Cu, 0x00271D50u, 0x00271D6Cu, 0x00271D7Cu, 0x00271D98u,
                                            0x00271DA8u, 0x00271DB8u, 0x00271DF4u, 0x00271E10u, 0x00271E1Cu});
}

// FUN_002725B0: con el paso +60 en 0 pide la cantidad al metodo +84 (tabla +56) y por cada entrada vuelve a llamar
// dos veces a ese metodo y arranca la entrada de 464 bytes desde +80 (build_vectors_then_call_3af530_003AF4E0 con a1 = 3, a2 = 2, 1.0 y 180.0),
// luego avanza el paso; con el paso en 1 pide la cantidad y, si ninguna entrada esta ocupada (menu_panel_has_busy_child_003AFAE0), pone el
// estado +0 en 4 y el paso en 0.
Task start_entries_2725b0(Guest &g) {
    Cpu &c = *g.c;
    li(c, v1, 1u);
    c.r[a1].d[0] = g.read16(c.r[a0].w[0] + 60u);
    g.cycles(11);
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t base = u32(self);
    if (c.r[a1].d[0] != c.r[v1].d[0]) {
        g.cycles(2);
        if (c.r[a1].d[0] != 0ull) {
            g.cycles(2);
        } else {
            std::uint32_t method = g.read32(base + 56u);
            method = g.read32(method + 84u);
            g.cycles(4);
            co_await g.invoke(method, 0x002725FCu);
            const std::uint64_t count = c.r[v0].d[0];
            c.r[v1].d[0] = 0ull < count ? 1ull : 0ull;
            g.cycles(4);
            if (c.r[v1].d[0] != 0ull) {
                std::uint64_t index = 0ull;
                bool again;
                do {
                    method = g.read32(base + 56u);
                    method = g.read32(method + 84u);
                    g.cycles(4);
                    c.r[a0].d[0] = self;
                    co_await g.invoke(method, 0x00272668u);
                    method = g.read32(base + 56u);
                    method = g.read32(method + 84u);
                    g.cycles(4);
                    c.r[a0].d[0] = self;
                    co_await g.invoke(method, 0x00272678u);
                    li(c, a0, g.read32(base + 80u));
                    const std::uint32_t idx = u32(index);
                    li(c, v0, (idx << 3) - idx);
                    li(c, v1, f32(1.0f));
                    li(c, a2, (c.r[v0].w[0] << 2) + idx);
                    li(c, v0, f32(180.0f));
                    li(c, a3, c.r[a2].w[0] << 4);
                    li(c, a1, 3u);
                    c.f[12] = c.r[v1].w[0];
                    li(c, a2, 2u);
                    c.f[14] = c.r[v0].w[0];
                    c.f[13] = 0u;
                    g.cycles(15);
                    li(c, a0, c.r[a0].w[0] + c.r[a3].w[0]);
                    co_await g.invoke(fn::build_vectors_then_call_3af530_003AF4E0, 0x002726B4u);
                    index = word(u32(index) + 1u);
                    c.r[v1].d[0] = index < count ? 1ull : 0ull;
                    g.cycles(4);
                    again = c.r[v1].d[0] != 0ull;
                    if (again) {
                        co_await g.loop(0x00272658u);
                    }
                } while (again);
                g.cycles(2);
                c.r[v1].d[0] = g.read16(base + 60u);
                co_await g.loop(0x00272610u);
            } else {
                c.r[v1].d[0] = g.read16(base + 60u);
                g.cycles(1);
            }
            li(c, v1, c.r[v1].w[0] + 1u);
            g.cycles(3);
            g.write16(base + 60u, u16(c.r[v1].w[0]));
        }
    } else {
        std::uint32_t method = g.read32(base + 56u);
        method = g.read32(method + 84u);
        g.cycles(4);
        co_await g.invoke(method, 0x0027262Cu);
        const std::uint64_t count = c.r[v0].d[0];
        c.r[v1].d[0] = 0ull < count ? 1ull : 0ull;
        g.cycles(4);
        bool busy = false;
        if (c.r[v1].d[0] != 0ull) {
            std::uint64_t index = 0ull;
            std::uint64_t offset = 0ull;
            g.cycles(1);
            bool again = false;
            do {
                li(c, v0, g.read32(base + 80u));
                g.cycles(3);
                li(c, a0, c.r[v0].w[0] + u32(offset));
                co_await g.invoke(fn::menu_panel_has_busy_child_003AFAE0, 0x002726DCu);
                c.r[v1].d[0] = 0ull < c.r[v0].d[0] ? 1ull : 0ull;
                c.r[v1].d[0] = c.r[v1].d[0] ^ 1ull;
                g.cycles(4);
                if (c.r[v1].d[0] == 0ull) {
                    g.cycles(2);
                    busy = true;
                    co_await g.loop(0x0027263Cu);
                    break;
                }
                index = word(u32(index) + 1u);
                c.r[v1].d[0] = index < count ? 1ull : 0ull;
                g.cycles(4);
                again = c.r[v1].d[0] != 0ull;
                offset = word(u32(offset) + 464u);
                if (again) {
                    co_await g.loop(0x002726D0u);
                }
            } while (again);
            if (!busy) {
                g.cycles(2);
                co_await g.loop(0x0027263Cu);
            }
        }
        g.cycles(2);
        if (busy) {
            g.cycles(8);
            co_return c.r[v0].d[0];
        }
        li(c, v1, 4u);
        g.write16(base, u16(c.r[v1].w[0]));
        g.write16(base + 60u, 0u);
        g.cycles(3);
    }
    g.cycles(9);
    co_return c.r[v0].d[0];
}

// FUN_001923C0: limpia +68, libera +196 con operator_delete_00100400 y llama al metodo de liberacion (a1 = 1) de los objetos +76
// (tabla +8, +8) y +72 (tabla +60, +8); de los 5 pares desde +88 y +108 (tabla +8, +8); de los 10 desde +216 (tabla +8,
// +8); de los 10 trios desde +320 (tabla +60, +8), +360 y +400 (tabla +8, +8); libera +300 con destroy_new_array_00101F90. Deja
// todo en 0.
Task release_all_001923C0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = c.r[a0].w[0];
    g.write32(base + menu_texturas_mezcladas::contexto_menu, 0u);
    g.cycles(9);
    li(c, a0, g.read32(base + menu_texturas_mezcladas::caja_ventana));
    co_await g.invoke(fn::operator_delete_00100400, 0x001923E4u);
    g.write32(base + menu_texturas_mezcladas::caja_ventana, 0u);
    li(c, a0, g.read32(base + menu_texturas_mezcladas::grupo_sprites));
    g.cycles(4);
    if (c.r[a0].d[0] != 0ull) {
        std::uint32_t method = g.read32(c.r[a0].w[0] + sprite_vertices_girados::tabla_virtual);
        method = g.read32(method + 8u);
        g.cycles(4);
        li(c, a1, 1u);
        co_await g.invoke(method, 0x00192404u);
    }
    g.write32(base + menu_texturas_mezcladas::grupo_sprites, 0u);
    li(c, a0, g.read32(base + menu_texturas_mezcladas::textura_sprites));
    g.cycles(4);
    if (c.r[a0].d[0] != 0ull) {
        std::uint32_t method = g.read32(c.r[a0].w[0] + 60u);
        method = g.read32(method + 8u);
        g.cycles(4);
        li(c, a1, 1u);
        co_await g.invoke(method, 0x00192424u);
    }
    g.write32(base + menu_texturas_mezcladas::textura_sprites, 0u);
    std::uint64_t count = 0ull;
    std::uint32_t slot = base;
    g.cycles(3);
    bool again;
    do {
        li(c, a0, g.read32(slot + 88u));
        g.cycles(3);
        if (c.r[a0].d[0] != 0ull) {
            std::uint32_t method = g.read32(c.r[a0].w[0] + 8u);
            method = g.read32(method + 8u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(method, 0x0019244Cu);
            g.cycles(1);
        }
        g.write32(slot + 88u, 0u);
        li(c, a0, g.read32(slot + 108u));
        g.cycles(4);
        if (c.r[a0].d[0] != 0ull) {
            std::uint32_t method = g.read32(c.r[a0].w[0] + 8u);
            method = g.read32(method + 8u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(method, 0x00192470u);
        }
        count = word(u32(count) + 1u);
        g.write32(slot + 108u, 0u);
        c.r[v0].d[0] = i64(count) < 5ll ? 1ull : 0ull;
        g.cycles(5);
        again = c.r[v0].d[0] != 0ull;
        slot += 4u;
        if (again) {
            co_await g.loop(0x00192430u);
        }
    } while (again);
    count = 0ull;
    slot = base;
    g.cycles(2);
    do {
        li(c, a0, g.read32(slot + 216u));
        g.cycles(3);
        if (c.r[a0].d[0] != 0ull) {
            std::uint32_t method = g.read32(c.r[a0].w[0] + 8u);
            method = g.read32(method + 8u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(method, 0x001924A8u);
        }
        count = word(u32(count) + 1u);
        g.write32(slot + 216u, 0u);
        c.r[v0].d[0] = i64(count) < 10ll ? 1ull : 0ull;
        g.cycles(5);
        again = c.r[v0].d[0] != 0ull;
        slot += 4u;
        if (again) {
            co_await g.loop(0x0019248Cu);
        }
    } while (again);
    count = 0ull;
    slot = base;
    g.cycles(2);
    do {
        li(c, a0, g.read32(slot + 320u));
        g.cycles(3);
        if (c.r[a0].d[0] != 0ull) {
            std::uint32_t method = g.read32(c.r[a0].w[0] + 60u);
            method = g.read32(method + 8u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(method, 0x001924E0u);
        }
        g.write32(slot + 320u, 0u);
        li(c, a0, g.read32(slot + 360u));
        g.cycles(4);
        if (c.r[a0].d[0] != 0ull) {
            std::uint32_t method = g.read32(c.r[a0].w[0] + 8u);
            method = g.read32(method + 8u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(method, 0x00192500u);
        }
        g.write32(slot + 360u, 0u);
        li(c, a0, g.read32(slot + 400u));
        g.cycles(4);
        if (c.r[a0].d[0] != 0ull) {
            std::uint32_t method = g.read32(c.r[a0].w[0] + 8u);
            method = g.read32(method + 8u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(method, 0x00192520u);
        }
        count = word(u32(count) + 1u);
        g.write32(slot + 400u, 0u);
        c.r[v0].d[0] = i64(count) < 10ll ? 1ull : 0ull;
        g.cycles(5);
        again = c.r[v0].d[0] != 0ull;
        slot += 4u;
        if (again) {
            co_await g.loop(0x001924C4u);
        }
    } while (again);
    li(c, a0, g.read32(base + menu_texturas_mezcladas::arreglo_texturas));
    li(c, a1, 0x00150000u);
    g.cycles(4);
    li(c, a1, c.r[a1].w[0] - 10912u);
    co_await g.invoke(fn::destroy_new_array_00101F90, 0x00192544u);
    g.write32(base + menu_texturas_mezcladas::arreglo_texturas, 0u);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_0026F9A0: limpia +40 y llama al metodo de liberacion (a1 = 1) de +44 (tabla +12, +8), +116 (tabla +80, +8) y +120
// (tabla +32, +8). Si +20 no es nulo libera su +4 (bloque desde -16), su +16 tras call_0032e6f0_00319350_0032E6F0 con +12 (tabla +0, +24),
// su +12 (tabla +16, +8) y el propio +20 con operator_delete_00100400. Luego +16 (tabla +144, +8), los 4 punteros desde +24 (tabla
// +276, +8) y los 11 desde +48 (tabla +60, +8). Deja todo en 0.
Task release_all_0026F9A0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = c.r[a0].w[0];
    g.write32(base + 40u, 0u);
    li(c, a0, g.read32(base + 44u));
    g.cycles(10);
    if (c.r[a0].d[0] != 0ull) {
        std::uint32_t method = g.read32(c.r[a0].w[0] + 12u);
        method = g.read32(method + 8u);
        g.cycles(4);
        li(c, a1, 1u);
        co_await g.invoke(method, 0x0026F9D8u);
    }
    g.write32(base + 44u, 0u);
    li(c, a0, g.read32(base + 116u));
    g.cycles(4);
    if (c.r[a0].d[0] != 0ull) {
        std::uint32_t method = g.read32(c.r[a0].w[0] + 80u);
        method = g.read32(method + 8u);
        g.cycles(4);
        li(c, a1, 1u);
        co_await g.invoke(method, 0x0026F9F8u);
    }
    g.write32(base + 116u, 0u);
    li(c, a0, g.read32(base + 120u));
    g.cycles(4);
    if (c.r[a0].d[0] != 0ull) {
        std::uint32_t method = g.read32(c.r[a0].w[0] + 32u);
        method = g.read32(method + 8u);
        g.cycles(4);
        li(c, a1, 1u);
        co_await g.invoke(method, 0x0026FA18u);
    }
    g.write32(base + 120u, 0u);
    const std::uint64_t holder = word(g.read32(base + 20u));
    const std::uint32_t box = u32(holder);
    g.cycles(4);
    if (holder != 0ull) {
        li(c, v0, g.read32(box + 4u));
        g.cycles(3);
        if (c.r[v0].d[0] != 0ull) {
            g.cycles(2);
            li(c, a0, c.r[v0].w[0] - 16u);
            co_await g.invoke(fn::operator_delete_array_00100380, 0x0026FA3Cu);
        }
        g.write32(box + 4u, 0u);
        li(c, a1, g.read32(box + 16u));
        g.cycles(4);
        if (c.r[a1].d[0] != 0ull) {
            g.cycles(2);
            li(c, a0, g.read32(box + 12u));
            co_await g.invoke(fn::call_0032e6f0_00319350_0032E6F0, 0x0026FA54u);
            li(c, a0, g.read32(box + 16u));
            g.cycles(3);
            if (c.r[a0].d[0] != 0ull) {
                std::uint32_t method = g.read32(c.r[a0].w[0]);
                method = g.read32(method + 24u);
                g.cycles(4);
                li(c, a1, 1u);
                co_await g.invoke(method, 0x0026FA70u);
            }
            g.write32(box + 16u, 0u);
            g.cycles(1);
        }
        li(c, a0, g.read32(box + 12u));
        g.cycles(3);
        if (c.r[a0].d[0] != 0ull) {
            std::uint32_t method = g.read32(c.r[a0].w[0] + 16u);
            method = g.read32(method + 8u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(method, 0x0026FA90u);
        }
        c.r[a0].d[0] = holder;
        g.cycles(3);
        g.write32(box + 12u, 0u);
        co_await g.invoke(fn::operator_delete_00100400, 0x0026FA9Cu);
    }
    g.write32(base + 20u, 0u);
    li(c, a0, g.read32(base + 16u));
    g.cycles(4);
    if (c.r[a0].d[0] != 0ull) {
        std::uint32_t method = g.read32(c.r[a0].w[0] + 144u);
        method = g.read32(method + 8u);
        g.cycles(4);
        li(c, a1, 1u);
        co_await g.invoke(method, 0x0026FABCu);
    }
    g.write32(base + 16u, 0u);
    std::uint64_t count = 0ull;
    std::uint32_t slot = base;
    g.cycles(3);
    bool again;
    do {
        li(c, a0, g.read32(slot + 24u));
        g.cycles(3);
        if (c.r[a0].d[0] != 0ull) {
            std::uint32_t method = g.read32(c.r[a0].w[0] + 276u);
            method = g.read32(method + 8u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(method, 0x0026FAE4u);
            g.cycles(1);
        }
        count = word(u32(count) + 1u);
        g.write32(slot + 24u, 0u);
        c.r[v1].d[0] = i64(count) < 4ll ? 1ull : 0ull;
        g.cycles(5);
        again = c.r[v1].d[0] != 0ull;
        slot += 4u;
        if (again) {
            co_await g.loop(0x0026FAC8u);
        }
    } while (again);
    count = 0ull;
    slot = base;
    g.cycles(1);
    do {
        li(c, a0, g.read32(slot + 48u));
        g.cycles(3);
        if (c.r[a0].d[0] != 0ull) {
            std::uint32_t method = g.read32(c.r[a0].w[0] + 60u);
            method = g.read32(method + 8u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(method, 0x0026FB1Cu);
            g.cycles(1);
        }
        count = word(u32(count) + 1u);
        g.write32(slot + 48u, 0u);
        c.r[v1].d[0] = i64(count) < 11ll ? 1ull : 0ull;
        g.cycles(5);
        again = c.r[v1].d[0] != 0ull;
        slot += 4u;
        if (again) {
            co_await g.loop(0x0026FB00u);
        }
    } while (again);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_00272EA0: maquina de estados en la halfword +0 del menu. Estado 3: con el subestado +60 en 0 pregunta al
// metodo +84 de la tabla +56 cuantos elementos hay y, si todos (464 bytes en +80) responden distinto de 0 a su
// metodo +196, suma 1 a +60; con +60 en 1 libera +80 (destroy_new_array_00101F90, 0x003AFE90) y +84 (0x0014D560), limpia +76 y
// se libera con call_136980_if_set_then_136cf0_00136940. Estado 2: segun +64 (0, 1, 2) llama a los metodos +104, +108 o +112 de la tabla +56.
// Estado 1: pasa a 2 y limpia +60. Siempre termina llamando a mode_stream_slots_00273070.
Task update_menu_272ea0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t base = u32(self);
    li(c, v0, 3u);
    c.r[v1].d[0] = g.read16(base);
    g.cycles(11);
    if (c.r[v1].d[0] != c.r[v0].d[0]) {
        li(c, a1, 2u);
        g.cycles(3);
        if (c.r[v1].d[0] != c.r[a1].d[0]) {
            li(c, v0, 1u);
            g.cycles(3);
            if (c.r[v1].d[0] != c.r[v0].d[0]) {
                g.cycles(2);
                c.r[a0].d[0] = self;
                g.cycles(2);
                co_await g.invoke(fn::mode_stream_slots_00273070, 0x00273000u);
                g.cycles(9);
                co_return c.r[v0].d[0];
            }
            g.write16(base, u16(c.r[a1].w[0]));
            g.cycles(3);
            g.write16(base + 60u, 0u);
        } else {
            li(c, v1, g.read32(base + tarea_menu_con_capa::selector_metodo));
            g.cycles(3);
            std::uint32_t slot = 0u;
            if (c.r[v1].d[0] != c.r[a1].d[0]) {
                li(c, v0, 1u);
                g.cycles(3);
                if (c.r[v1].d[0] != c.r[v0].d[0]) {
                    g.cycles(2);
                    if (c.r[v1].d[0] != 0ull) {
                        g.cycles(2);
                    } else {
                        slot = 104u;
                    }
                } else {
                    slot = 108u;
                }
            } else {
                slot = 112u;
            }
            if (slot != 0u) {
                std::uint32_t method = g.read32(base + tarea_menu_con_capa::tabla_virtual);
                method = g.read32(method + slot);
                g.cycles(4);
                const std::uint32_t back =
                    slot == 104u ? 0x00272F30u : (slot == 108u ? 0x00272F48u : 0x00272F60u);
                co_await g.invoke(method, back);
                g.cycles(2);
            }
        }
    } else {
        c.r[v1].d[0] = g.read16(base + 60u);
        li(c, v0, 1u);
        g.cycles(4);
        if (c.r[v1].d[0] != c.r[v0].d[0]) {
            g.cycles(2);
            if (c.r[v1].d[0] != 0ull) {
                g.cycles(2);
            } else {
                std::uint32_t method = g.read32(base + tarea_menu_con_capa::tabla_virtual);
                method = g.read32(method + 84u);
                g.cycles(4);
                bool ready = (c.r[v0].d[0] & 255ull) != 0ull;
                co_await g.invoke(method, 0x00272F98u);
                const std::uint64_t count = c.r[v0].d[0];
                c.r[v0].d[0] = count != 0ull ? 1ull : 0ull;
                g.cycles(4);
                if (c.r[v0].d[0] != 0ull) {
                    std::uint64_t n = 0ull;
                    std::uint64_t off = 0ull;
                    g.cycles(1);
                    for (;;) {
                        li(c, v0, g.read32(base + tarea_menu_con_capa::arreglo_entradas));
                        li(c, a0, c.r[v0].w[0] + u32(off));
                        std::uint32_t m2 = g.read32(c.r[a0].w[0] + 8u);
                        m2 = g.read32(m2 + 196u);
                        g.cycles(6);
                        co_await g.invoke(m2, 0x00273024u);
                        g.cycles(2);
                        if (c.r[v0].d[0] == 0ull) {
                            g.cycles(2);
                            ready = false;
                            co_await g.loop(0x00272FA8u);
                            break;
                        }
                        n = word(u32(n) + 1u);
                        c.r[v0].d[0] = n < count ? 1ull : 0ull;
                        g.cycles(4);
                        const bool again = c.r[v0].d[0] != 0ull;
                        off = word(u32(off) + 464u);
                        if (!again) {
                            g.cycles(2);
                            co_await g.loop(0x00272FA8u);
                            break;
                        }
                        co_await g.loop(0x0027300Cu);
                    }
                }
                g.cycles(2);
                if (ready) {
                    c.r[v0].d[0] = g.read16(base + 60u);
                    li(c, v0, c.r[v0].w[0] + 1u);
                    g.cycles(4);
                    g.write16(base + 60u, u16(c.r[v0].w[0]));
                }
            }
        } else {
            li(c, a0, g.read32(base + tarea_menu_con_capa::arreglo_entradas));
            c.r[a1].sd[0] = i32(0x003B0000u);
            g.cycles(4);
            li(c, a1, c.r[a1].w[0] - 368u);
            co_await g.invoke(fn::destroy_new_array_00101F90, 0x00272FD0u);
            g.write32(base + tarea_menu_con_capa::arreglo_entradas, 0u);
            c.r[a1].sd[0] = i32(0x00150000u);
            li(c, a0, g.read32(base + tarea_menu_con_capa::arreglo_texturas));
            g.cycles(5);
            li(c, a1, c.r[a1].w[0] - 10912u);
            co_await g.invoke(fn::destroy_new_array_00101F90, 0x00272FE4u);
            g.write32(base + tarea_menu_con_capa::arreglo_texturas, 0u);
            c.r[a0].d[0] = self;
            g.cycles(4);
            g.write32(base + tarea_menu_con_capa::referencia_liberable, 0u);
            co_await g.invoke(fn::call_136980_if_set_then_136cf0_00136940, 0x00272FF4u);
        }
    }
    c.r[a0].d[0] = self;
    g.cycles(3);
    co_await g.invoke(fn::mode_stream_slots_00273070, 0x00273000u);
    g.cycles(9);
    co_return c.r[v0].d[0];
}

// FUN_0019CCF0: avanza por el paso de +0. Paso 0: limpia juego+28, crea en +60 el objeto de 128 bytes (tablas
// 0x4BD9D0/0x4BD9D8/0x4BD9E4, file_request_construct_00154D40 en +76), le cuelga en +68 el de 1488 bytes de menu_context_reset_fields_0019D460 con las claves
// +88/+90 y el puntero +64, llama a menu_build_available_list_from_unlock_flags_0019C810 y task_add_child_00137320 y sube el paso. Paso 1: espera a que +60 llegue a 4
// en +48. Paso 2 (o 1 listo): pone 2 o 1 en +84 segun +124 de +60, libera +60 (metodo +44), call_136980_if_set_then_136cf0_00136940 y sube el paso.
Task run_steps_19ccf0(Guest &g) {
    Cpu &c = *g.c;
    li(c, v1, 2u);
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t base = u32(self);
    c.r[a0].d[0] = g.read16(base);
    g.cycles(12);
    if (c.r[a0].d[0] != c.r[v1].d[0]) {
        li(c, v1, 1u);
        g.cycles(3);
        if (c.r[a0].d[0] != c.r[v1].d[0]) {
            g.cycles(2);
            if (c.r[a0].d[0] != 0ull) {
                g.cycles(11);
                co_return c.r[v0].d[0];
            }
            g.cycles(2);
            co_await g.invoke(fn::get_game_001363C0, 0x0019CD44u);
            g.write8(c.r[v0].w[0] + juego::carga_en_curso, 0u);
            g.cycles(3);
            li(c, a0, 128u);
            co_await g.invoke(fn::operator_new_00100590, 0x0019CD50u);
            g.cycles(2);
            const std::uint64_t obj = c.r[v0].d[0];
            const std::uint32_t ob = u32(obj);
            if (obj != 0ull) {
                c.r[a0].d[0] = obj;
                g.cycles(3);
                li(c, a1, 1536u);
                co_await g.invoke(fn::task_construct_00136ED0, 0x0019CE74u);
                li(c, v0, 0x004BD9D0u);
                li(c, v1, 0x004BD9D8u);
                g.write32(ob + 56u, c.r[v0].w[0]);
                li(c, a0, ob + 76u);
                g.write32(ob + 20u, c.r[v1].w[0]);
                li(c, v0, dato::tv_pantalla_seleccion_personaje);
                g.write32(ob + 36u, c.r[v0].w[0]);
                g.write32(ob + 60u, 0u);
                g.cycles(13);
                g.write32(ob + 68u, 0u);
                co_await g.invoke(fn::file_request_construct_00154D40, 0x0019CEA8u);
                g.write32(ob + 96u, 0u);
                g.write32(ob + 100u, 0u);
                g.write32(ob + 108u, 0u);
                g.write32(ob + 112u, 0u);
                g.write32(ob + 116u, 0u);
                g.cycles(7);
                g.write32(ob + 120u, 0u);
                co_await g.loop(0x0019CD58u);
            }
            g.write32(base + objeto_poseedor_pasos::objeto_poseido, ob);
            const std::uint64_t key_b = g.read16(base + objeto_poseedor_pasos::clave_segunda);
            const std::uint64_t key_a = g.read16(base + objeto_poseedor_pasos::clave_primera);
            const std::uint32_t holder = g.read32(base + objeto_poseedor_pasos::objeto_poseido);
            g.cycles(6);
            li(c, a0, 1488u);
            co_await g.invoke(fn::operator_new_00100590, 0x0019CD70u);
            g.cycles(2);
            const std::uint64_t part = c.r[v0].d[0];
            if (part != 0ull) {
                g.cycles(2);
                c.r[a0].d[0] = part;
                co_await g.invoke(fn::menu_context_reset_fields_0019D460, 0x0019CD80u);
            }
            g.write32(holder + 68u, u32(part));
            li(c, a1, base + 64u);
            li(c, v0, g.read32(holder + 68u));
            c.r[a0].d[0] = key_a & 65535ull;
            c.r[v1].d[0] = key_b & 65535ull;
            g.write8(c.r[v0].w[0] + 1364u, 0u);
            g.write8(c.r[v0].w[0] + 1188u, 0u);
            g.write8(c.r[v0].w[0] + 1260u, 0u);
            g.write8(c.r[v0].w[0] + 1408u, 0u);
            li(c, v0, g.read32(holder + 68u));
            g.write16(c.r[v0].w[0], 0u);
            li(c, v0, g.read32(holder + 68u));
            g.write32(c.r[v0].w[0] + 1284u, c.r[a1].w[0]);
            g.write8(holder + 64u, 0u);
            g.write32(holder + 124u, 0u);
            li(c, v0, g.read32(holder + 68u));
            g.write32(c.r[v0].w[0] + 1372u, c.r[a0].w[0]);
            li(c, v0, g.read32(holder + 68u));
            g.write32(c.r[v0].w[0] + 1376u, c.r[v1].w[0]);
            li(c, v0, g.read32(base + objeto_poseedor_pasos::objeto_poseido));
            g.cycles(22);
            li(c, a0, g.read32(c.r[v0].w[0] + 68u));
            co_await g.invoke(fn::menu_build_available_list_from_unlock_flags_0019C810, 0x0019CDD8u);
            li(c, a1, g.read32(base + objeto_poseedor_pasos::objeto_poseido));
            g.cycles(3);
            c.r[a0].d[0] = self;
            co_await g.invoke(fn::task_add_child_00137320, 0x0019CDE4u);
            c.r[v1].d[0] = g.read16(base);
            li(c, v1, c.r[v1].w[0] + 1u);
            g.cycles(4);
            g.write16(base, u16(c.r[v1].w[0]));
            g.cycles(9);
            co_return c.r[v0].d[0];
        }
        li(c, a0, g.read32(base + objeto_poseedor_pasos::objeto_poseido));
        li(c, v1, 4u);
        li(c, a0, g.read32(c.r[a0].w[0] + 48u));
        g.cycles(5);
        if (c.r[a0].d[0] != c.r[v1].d[0]) {
            g.cycles(8);
            co_return c.r[v0].d[0];
        }
    }
    li(c, v1, g.read32(base + objeto_poseedor_pasos::objeto_poseido));
    li(c, v0, 2u);
    li(c, v1, g.read32(c.r[v1].w[0] + 124u));
    g.cycles(5);
    if (c.r[v1].d[0] != c.r[v0].d[0]) {
        li(c, v0, 1u);
    }
    g.write32(base + 84u, c.r[v0].w[0]);
    g.cycles(2);
    li(c, a0, g.read32(base + objeto_poseedor_pasos::objeto_poseido));
    g.cycles(3);
    if (c.r[a0].d[0] != 0ull) {
        std::uint32_t fn = g.read32(c.r[a0].w[0] + 56u);
        fn = g.read32(fn + 44u);
        g.cycles(4);
        li(c, a1, 1u);
        co_await g.invoke(fn, 0x0019CE48u);
    }
    c.r[a0].d[0] = self;
    g.cycles(3);
    g.write32(base + objeto_poseedor_pasos::objeto_poseido, 0u);
    co_await g.invoke(fn::call_136980_if_set_then_136cf0_00136940, 0x0019CE54u);
    c.r[v1].d[0] = g.read16(base);
    li(c, v1, c.r[v1].w[0] + 1u);
    g.write16(base, u16(c.r[v1].w[0]));
    g.cycles(12);
    co_return c.r[v0].d[0];
}

// FUN_0019C5E0: copia la paleta con libc_memcpy_00124C08 (origen en +24 mas +28 y 16 bytes de cabecera, largo en +20) y por cada
// uno de los +30 colores pasa los tres canales a float / 255, saca el brillo con color_convert_to_grayscale_bt601_0015EC50 y escribe en los tres
// canales el byte de brillo * 256 (pasa a gris).
Task gray_palette_19c5e0(Guest &g) {
    Cpu &c = *g.c;
    auto to_float = [&](std::uint32_t &out) {
        if (c.r[v0].sd[0] >= 0) {
            c.f[0] = c.r[v0].w[0];
            g.cycles(3);
            out = fp::cvt_s_w(c.f[0]);
        } else {
            li(c, v1, c.r[v0].w[0] >> 1);
            c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
            c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
            c.f[0] = c.r[v1].w[0];
            out = fp::cvt_s_w(c.f[0]);
            out = fp::ee::add(c.fcr31, out, out);
            g.cycles(7);
        }
    };
    std::uint64_t color = c.r[a0].d[0];
    c.r[v0].d[0] = g.read16(c.r[a1].w[0] + 30u);
    g.cycles(12);
    const std::uint32_t pal = c.r[a1].w[0];
    if (c.r[v0].d[0] != 0ull) {
        c.r[v1].d[0] = g.read16(pal + 28u);
        li(c, v0, g.read32(pal + 24u));
        li(c, v1, c.r[v1].w[0] + 8u);
        li(c, v1, pal + c.r[v1].w[0]);
        li(c, v1, c.r[v1].w[0] + 8u);
        g.cycles(7);
        li(c, a1, c.r[v0].w[0] + c.r[v1].w[0]);
    } else {
        c.r[a1].d[0] = 0ull;
        g.cycles(1);
    }
    li(c, a2, g.read32(pal + 20u));
    g.cycles(3);
    c.r[a0].d[0] = color;
    co_await g.invoke(fn::libc_memcpy_00124C08, 0x0019C63Cu);
    c.r[v1].d[0] = g.read16(pal + 30u);
    c.r[v1].d[0] = 0ll < c.r[v1].sd[0] ? 1ull : 0ull;
    g.cycles(4);
    if (c.r[v1].d[0] != 0ull) {
        const std::uint32_t out_b = c.r[sp].w[0] + 132u;
        const std::uint32_t out_g = c.r[sp].w[0] + 136u;
        const std::uint32_t out_a = c.r[sp].w[0] + 140u;
        std::uint64_t index = 0ull;
        g.cycles(3);
        for (;;) {
            const std::uint32_t cb = u32(color);
            std::uint32_t value = 0u;
            c.r[v0].d[0] = g.read8(cb + 2u);
            g.cycles(3);
            to_float(value);
            c.r[v1].sd[0] = i32(f32(255.0f));
            c.r[v0].d[0] = g.read8(cb + 1u);
            c.f[0] = c.r[v1].w[0];
            const std::uint32_t chan2 = fp::ee::div(c.fcr31, value, c.f[0]);
            g.cycles(9);
            to_float(value);
            c.r[v1].sd[0] = i32(f32(255.0f));
            c.r[v0].d[0] = g.read8(cb);
            c.f[0] = c.r[v1].w[0];
            const std::uint32_t chan1 = fp::ee::div(c.fcr31, value, c.f[0]);
            g.cycles(9);
            to_float(value);
            c.r[v0].sd[0] = i32(f32(255.0f));
            g.write32(out_a, 0u);
            c.f[0] = c.r[v0].w[0];
            li(c, a0, c.r[sp].w[0] + 112u);
            g.write32(out_b, chan1);
            li(c, a1, c.r[sp].w[0] + 128u);
            c.f[0] = fp::ee::div(c.fcr31, value, c.f[0]);
            g.write32(out_g, chan2);
            g.cycles(12);
            g.write32(c.r[sp].w[0] + 128u, c.f[0]);
            co_await g.invoke(fn::color_convert_to_grayscale_bt601_0015EC50, 0x0019C75Cu);
            ld128(align16(c.r[sp].w[0] + 112u), c.r[a0]);
            c.r[v1].sd[0] = i32(0x3B800000u);
            std::uint32_t scale = c.r[v1].w[0];
            c.r[v1].sd[0] = i32(0x4F000000u);
            c.f[0] = c.r[v1].w[0];
            st128(align16(c.r[sp].w[0] + 128u), c.r[a0]);
            const std::uint32_t luma = g.read32(c.r[sp].w[0] + 128u);
            scale = fp::ee::div(c.fcr31, luma, scale);
            fpu_compare(c, fp::key(c.f[0]) <= fp::key(scale));
            g.cycles(13);
            if ((c.fcr31 & kFpuCondition) == 0) {
                c.f[0] = fp::cvt_w_s(scale);
                li(c, a0, c.f[0]);
                g.cycles(4);
                c.r[a0].d[0] = c.r[a0].d[0] & 255ull;
            } else {
                c.f[0] = fp::ee::sub(c.fcr31, scale, c.f[0]);
                c.r[v1].sd[0] = i32(0x80000000u);
                c.f[0] = fp::cvt_w_s(c.f[0]);
                li(c, a0, c.f[0]);
                c.r[a0].d[0] = c.r[a0].d[0] | c.r[v1].d[0];
                c.r[a0].d[0] = c.r[a0].d[0] & 255ull;
                g.cycles(7);
            }
            g.write8(cb + 2u, u8(c.r[a0].w[0]));
            index = word(u32(index) + 1u);
            g.write8(cb + 1u, u8(c.r[a0].w[0]));
            g.write8(cb, u8(c.r[a0].w[0]));
            c.r[v1].d[0] = g.read16(pal + 30u);
            c.r[v1].d[0] = i64(index) < c.r[v1].sd[0] ? 1ull : 0ull;
            g.cycles(8);
            const bool again = c.r[v1].d[0] != 0ull;
            color = word(cb + 4u);
            if (!again) break;
            co_await g.loop(0x0019C660u);
        }
        g.cycles(2);
        co_await g.loop(0x0019C64Cu);
    }
    g.cycles(10);
    co_return c.r[v0].d[0];
}

// FUN_0018BCE0: mueve el cursor de la lista en a0 (+156 indice, +148 tipo de lista y su largo en la tabla
// 0x00466128) a1 pasos saltando las entradas cuyo objeto (+64 + 4 * indice) tiene +76 en 0, con vuelta en los
// extremos. Si todas estan vacias guarda el largo en +156. Si el indice cambio y no es el ultimo copia la tabla de
// 0x003DFE10 a la pila y toca el sonido de +1268 con sound_bank_play_001CC8C0. Devuelve 1 si +156 quedo distinto del largo.
Task move_cursor_18bce0(Guest &g) {
    Cpu &c = *g.c;
    c.r[v1].sd[0] = i32(0x00460000u);
    li(c, v1, c.r[v1].w[0] + 24872u);  // dato tabla_largo_listas_del_cursor
    c.r[t1].d[0] = 0ull;
    li(c, v0, g.read32(c.r[a0].w[0] + pantalla_modo_fundido::indice_cursor));
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t base = u32(self);
    li(c, a0, g.read32(c.r[a0].w[0] + pantalla_modo_fundido::lista_activa));
    li(c, a0, c.r[a0].w[0] << 2);
    li(c, a2, c.r[v1].w[0] + c.r[a0].w[0]);
    li(c, a0, g.read32(c.r[a2].w[0]));
    const bool any = 0ll < c.r[a0].sd[0];
    g.cycles(15);
    c.r[t0].d[0] = 0ull;
    if (any) {
        c.r[a3].d[0] = self;
        g.cycles(1);
        for (;;) {
            li(c, v1, g.read32(c.r[a3].w[0] + 64u));
            c.r[v1].d[0] = g.read8(c.r[v1].w[0] + 76u);
            c.r[v1].d[0] = 0ull < c.r[v1].d[0] ? 1ull : 0ull;
            c.r[v1].d[0] = c.r[v1].d[0] ^ 1ull;
            g.cycles(6);
            if (c.r[v1].d[0] == 0ull) {
                g.cycles(2);
                c.r[t1].d[0] = 1ull;
                break;
            }
            li(c, v1, g.read32(c.r[a2].w[0]));
            li(c, t0, c.r[t0].w[0] + 1u);
            c.r[v1].d[0] = c.r[t0].sd[0] < c.r[v1].sd[0] ? 1ull : 0ull;
            g.cycles(5);
            const bool again = c.r[v1].d[0] != 0ull;
            li(c, a3, c.r[a3].w[0] + 4u);
            if (!again) {
                g.cycles(1);
                break;
            }
            co_await g.loop(0x0018BD20u);
        }
    }
    g.cycles(2);
    if (c.r[t1].d[0] == 0ull) {
        g.cycles(2);
        g.write32(base + pantalla_modo_fundido::indice_cursor, c.r[a0].w[0]);
        co_await g.loop(0x0018BDF0u);
    } else {
        g.cycles(2);
        if (c.r[a1].d[0] == 0ull) {
            li(c, v1, c.r[v0].w[0] << 2);
            li(c, v1, c.r[v1].w[0] + base);
            li(c, v1, g.read32(c.r[v1].w[0] + 64u));
            c.r[v1].d[0] = g.read8(c.r[v1].w[0] + 76u);
            g.cycles(6);
            if (c.r[v1].d[0] == 0ull) {
                li(c, a1, 1u);
                g.cycles(1);
            }
        }
        for (;;) {
            li(c, v1, g.read32(base + pantalla_modo_fundido::indice_cursor));
            li(c, v1, c.r[v1].w[0] + c.r[a1].w[0]);
            g.write32(base + pantalla_modo_fundido::indice_cursor, c.r[v1].w[0]);
            li(c, v1, g.read32(base + pantalla_modo_fundido::indice_cursor));
            g.cycles(6);
            if (c.r[v1].sd[0] < 0) {
                li(c, a0, g.read32(base + pantalla_modo_fundido::lista_activa));
                c.r[v1].sd[0] = i32(0x00460000u);
                li(c, v1, c.r[v1].w[0] + 24872u);  // dato tabla_largo_listas_del_cursor
                li(c, a0, c.r[a0].w[0] << 2);
                li(c, v1, c.r[v1].w[0] + c.r[a0].w[0]);
                li(c, v1, g.read32(c.r[v1].w[0]));
                li(c, v1, c.r[v1].w[0] - 1u);
                g.cycles(9);
                g.write32(base + pantalla_modo_fundido::indice_cursor, c.r[v1].w[0]);
                co_await g.loop(0x0018BDA0u);
            } else {
                g.cycles(1);
            }
            li(c, a0, g.read32(base + pantalla_modo_fundido::lista_activa));
            c.r[v1].sd[0] = i32(0x00460000u);
            li(c, a2, g.read32(base + pantalla_modo_fundido::indice_cursor));
            li(c, v1, c.r[v1].w[0] + 24872u);  // dato tabla_largo_listas_del_cursor
            li(c, a0, c.r[a0].w[0] << 2);
            li(c, v1, c.r[v1].w[0] + c.r[a0].w[0]);
            li(c, v1, g.read32(c.r[v1].w[0]));
            const bool inside = c.r[a2].sd[0] < c.r[v1].sd[0];
            g.cycles(10);
            if (!inside) {
                g.cycles(2);
                g.write32(base + pantalla_modo_fundido::indice_cursor, 0u);
                co_await g.loop(0x0018BDC8u);
            }
            li(c, v1, g.read32(base + pantalla_modo_fundido::indice_cursor));
            li(c, v1, c.r[v1].w[0] << 2);
            li(c, v1, base + c.r[v1].w[0]);
            li(c, v1, g.read32(c.r[v1].w[0] + 64u));
            c.r[v1].d[0] = g.read8(c.r[v1].w[0] + 76u);
            c.r[v1].d[0] = 0ull < c.r[v1].d[0] ? 1ull : 0ull;
            c.r[v1].d[0] = c.r[v1].d[0] ^ 1ull;
            g.cycles(9);
            if (c.r[v1].d[0] == 0ull) break;
            co_await g.loop(0x0018BD84u);
        }
        g.cycles(1);
    }
    li(c, a0, g.read32(base + pantalla_modo_fundido::indice_cursor));
    g.cycles(3);
    if (c.r[a0].d[0] != c.r[v0].d[0]) {
        li(c, v1, g.read32(base + pantalla_modo_fundido::lista_activa));
        c.r[v0].sd[0] = i32(0x00460000u);
        li(c, v0, c.r[v0].w[0] + 24872u);  // dato tabla_largo_listas_del_cursor
        li(c, v1, c.r[v1].w[0] << 2);
        li(c, v0, c.r[v0].w[0] + c.r[v1].w[0]);
        li(c, v0, g.read32(c.r[v0].w[0]));
        g.cycles(8);
        if (c.r[a0].d[0] != c.r[v0].d[0]) {
            c.r[a2].sd[0] = i32(0x003E0000u);
            li(c, a1, c.r[sp].w[0] + 32u);
            li(c, a2, c.r[a2].w[0] - 496u);
            li(c, a0, 8u);
            g.cycles(4);
            for (;;) {
                c.r[v1].sd[0] = i16(g.read16(c.r[a2].w[0]));
                li(c, a0, c.r[a0].w[0] - 1u);
                c.r[v0].sd[0] = i16(g.read16(c.r[a2].w[0] + 2u));
                g.write16(c.r[a1].w[0], u16(c.r[v1].w[0]));
                g.write16(c.r[a1].w[0] + 2u, u16(c.r[v0].w[0]));
                li(c, a2, c.r[a2].w[0] + 4u);
                g.cycles(8);
                const bool again = c.r[a0].sd[0] > 0;
                li(c, a1, c.r[a1].w[0] + 4u);
                if (!again) break;
                co_await g.loop(0x0018BE2Cu);
            }
            li(c, v0, g.read32(base + pantalla_modo_fundido::contexto_menu));
            li(c, a0, g.read32(c.r[v0].w[0] + 1268u));
            g.cycles(4);
            if (c.r[a0].d[0] != 0ull) {
                c.r[a1].d[0] = g.read16(c.r[sp].w[0] + 46u);
                li(c, a2, 127u);
                g.cycles(4);
                li(c, a3, 64u);
                co_await g.invoke(fn::sound_bank_play_001CC8C0, 0x0018BE6Cu);
            }
        }
    }
    li(c, a0, g.read32(base + pantalla_modo_fundido::lista_activa));
    c.r[v1].sd[0] = i32(0x00460000u);
    li(c, v1, c.r[v1].w[0] + 24872u);  // dato tabla_largo_listas_del_cursor
    li(c, v0, g.read32(base + pantalla_modo_fundido::indice_cursor));
    li(c, a0, c.r[a0].w[0] << 2);
    li(c, v1, c.r[v1].w[0] + c.r[a0].w[0]);
    li(c, v1, g.read32(c.r[v1].w[0]));
    c.r[v0].d[0] = c.r[v0].d[0] ^ c.r[v1].d[0];
    g.cycles(10);
    c.r[v0].d[0] = 0ull < c.r[v0].d[0] ? 1ull : 0ull;
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_001925E0: constructor. Llama a task_construct_00136ED0 con 1536, pone las tablas de funciones de 0x004BD840,
// 0x004BD848 y 0x004BD854, limpia los contadores y llena el rango +208..+216 con pares {0, 0x004B97A0} de a
// ocho entradas y luego de a una. Despues limpia +88..+124, dos vueltas (paso 20) que limpian 5 palabras desde +216 y tres bloques de 5 en +320/+360/+400.
// Devuelve el objeto.
Task construct_menu_1925e0(Guest &g) {
    Cpu &c = *g.c;
    li(c, a1, 1536u);
    g.cycles(6);
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t base = u32(self);
    co_await g.invoke(fn::task_construct_00136ED0, 0x001925F8u);
    c.r[v1].sd[0] = i32(0x004C0000u);
    c.r[v0].sd[0] = i32(0x004C0000u);
    li(c, v1, c.r[v1].w[0] - 10176u);
    li(c, v0, c.r[v0].w[0] - 10168u);
    g.write32(base + menu_texturas_mezcladas::tabla_virtual_tercera, c.r[v1].w[0]);
    c.r[v1].sd[0] = i32(0x004C0000u);
    g.write32(base + menu_texturas_mezcladas::tabla_virtual, c.r[v0].w[0]);
    li(c, v1, c.r[v1].w[0] - 10156u);  // dato tv_menu_texturas_mezcladas
    li(c, v0, base + 200u);
    g.write32(base + menu_texturas_mezcladas::tabla_virtual_secundaria, c.r[v1].w[0]);
    li(c, a2, c.r[v0].w[0] + 8u);
    g.write32(base + menu_texturas_mezcladas::contexto_menu, 0u);
    c.r[v1].sd[0] = i32(0x004C0000u);
    g.write32(base + menu_texturas_mezcladas::textura_sprites, 0u);
    li(c, v0, base + 216u);
    g.write32(base + menu_texturas_mezcladas::grupo_sprites, 0u);
    li(c, v1, c.r[v1].w[0] - 26720u);  // dato tv_angulo
    g.write32(base + menu_texturas_mezcladas::caja_ventana, 0u);
    const bool below = c.r[a2].d[0] < c.r[v0].d[0];
    g.write32(base + 204u, c.r[v1].w[0]);
    g.cycles(22);
    g.write32(base + 200u, 0u);
    if (below) {
        li(c, a1, base + 208u);
        li(c, a0, base + menu_texturas_mezcladas::orden_tarjeta_2);
        li(c, v0, c.r[v0].w[0] - c.r[a1].w[0]);
        li(c, v1, c.r[v0].w[0] + 7u);
        g.cycles(6);
        const bool nonneg = c.r[v1].sd[0] >= 0;
        li(c, v0, u32(i32(c.r[v1].w[0]) >> 3));
        if (!nonneg) {
            li(c, v0, c.r[v1].w[0] + 7u);
            li(c, v0, u32(i32(c.r[v0].w[0]) >> 3));
            g.cycles(2);
        }
        li(c, v0, c.r[v0].w[0] + 1u);
        const bool few = c.r[v0].sd[0] < 9ll;
        g.cycles(4);
        if (!few) {
            li(c, v0, base + 216u);
            const bool wrap = c.r[v0].d[0] < c.r[a1].d[0];
            g.cycles(4);
            if (!wrap) {
                c.r[v1].sd[0] = i32(0x004C0000u);
                li(c, v1, c.r[v1].w[0] - 26720u);  // dato tv_angulo
                g.cycles(2);
                for (;;) {
                    for (std::uint32_t k = 0u; k < 64u; k += 8u) {
                        g.write32(c.r[a2].w[0] + k + 4u, c.r[v1].w[0]);
                        g.write32(c.r[a2].w[0] + k, 0u);
                    }
                    li(c, a2, c.r[a2].w[0] + 64u);
                    c.r[v0].d[0] = c.r[a2].d[0] < c.r[a0].d[0] ? 1ull : 0ull;
                    g.cycles(20);
                    if (c.r[v0].d[0] == 0ull) break;
                    co_await g.loop(0x00192698u);
                }
            }
        }
        li(c, a0, base + 216u);
        const bool rest = c.r[a2].d[0] < c.r[a0].d[0];
        g.cycles(4);
        if (rest) {
            c.r[v1].sd[0] = i32(0x004C0000u);
            li(c, v1, c.r[v1].w[0] - 26720u);  // dato tv_angulo
            g.cycles(2);
            for (;;) {
                g.write32(c.r[a2].w[0] + 4u, c.r[v1].w[0]);
                g.write32(c.r[a2].w[0], 0u);
                li(c, a2, c.r[a2].w[0] + 8u);
                c.r[v0].d[0] = c.r[a2].d[0] < c.r[a0].d[0] ? 1ull : 0ull;
                g.cycles(7);
                if (c.r[v0].d[0] == 0ull) break;
                co_await g.loop(0x00192700u);
            }
            g.cycles(1);
        }
    }
    g.write32(base + menu_texturas_mezcladas::arreglo_texturas, 0u);
    for (std::uint32_t off = 88u; off <= 104u; off += 4u) {
        g.write32(base + off, 0u);
        g.write32(base + off + 20u, 0u);
    }
    c.r[a0].d[0] = 0ull;
    c.r[v1].d[0] = self;
    g.cycles(13);
    for (;;) {
        for (std::uint32_t k = 216u; k <= 232u; k += 4u) g.write32(c.r[v1].w[0] + k, 0u);
        li(c, a0, c.r[a0].w[0] + 5u);
        c.r[v0].d[0] = c.r[a0].sd[0] < 10ll ? 1ull : 0ull;
        g.cycles(9);
        const bool again = c.r[v0].d[0] != 0ull;
        li(c, v1, c.r[v1].w[0] + 20u);
        if (!again) break;
        co_await g.loop(0x00192754u);
    }
    c.r[a0].d[0] = 0ull;
    c.r[v1].d[0] = self;
    g.cycles(2);
    for (;;) {
        for (std::uint32_t k = 0u; k <= 16u; k += 4u) {
            g.write32(c.r[v1].w[0] + 320u + k, 0u);
            g.write32(c.r[v1].w[0] + 360u + k, 0u);
            g.write32(c.r[v1].w[0] + 400u + k, 0u);
        }
        li(c, a0, c.r[a0].w[0] + 5u);
        c.r[v0].d[0] = c.r[a0].sd[0] < 10ll ? 1ull : 0ull;
        g.cycles(19);
        const bool again = c.r[v0].d[0] != 0ull;
        li(c, v1, c.r[v1].w[0] + 20u);
        if (!again) break;
        co_await g.loop(0x00192780u);
    }
    c.r[v0].d[0] = self;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_0018BAE0: si el byte +208 de a0 esta activo actualiza las banderas +76 de los objetos +64, +68, +72 y +76
// segun get_record_336_byte_at_63_0013B280 (sobre get_pads_00135C90) con 0 y 1, y luego mueve el valor +60 de cada entrada de la lista
// (largo en la tabla 0x00466128) hacia 0 o hacia 1 con paso 0x3DCCCCCD por el factor de 0x00511710.
Task update_flags_18bae0(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t fp1 = c.f[1];
    std::uint32_t fp2 = c.f[2];
    std::uint32_t fp3 = c.f[3];
    std::uint32_t fp4 = c.f[4];
    c.r[v1].d[0] = g.read8(c.r[a0].w[0] + 208u);
    g.cycles(6);
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t base = u32(self);
    if (c.r[v1].d[0] == 0ull) {
        g.cycles(4);
        co_return c.r[v0].d[0];
    }
    g.cycles(2);
    co_await g.invoke(fn::get_pads_00135C90, 0x0018BB00u);
    c.r[a0].d[0] = c.r[v0].d[0];
    g.cycles(3);
    c.r[a1].d[0] = 0ull;
    co_await g.invoke(fn::get_record_336_byte_at_63_0013B280, 0x0018BB0Cu);
    g.cycles(2);
    bool set_on = false;
    if (c.r[v0].d[0] != 0ull) {
        g.cycles(2);
        co_await g.invoke(fn::get_pads_00135C90, 0x0018BC78u);
        c.r[a0].d[0] = c.r[v0].d[0];
        g.cycles(3);
        li(c, a1, 1u);
        co_await g.invoke(fn::get_record_336_byte_at_63_0013B280, 0x0018BC84u);
        g.cycles(2);
        if (c.r[v0].d[0] == 0ull) {
            co_await g.loop(0x0018BB14u);
        } else {
            li(c, v0, g.read32(base + 64u));
            li(c, v1, 1u);
            g.cycles(4);
            g.write8(c.r[v0].w[0] + 76u, u8(c.r[v1].w[0]));
            co_await g.loop(0x0018BB1Cu);
            set_on = true;
        }
    }
    if (!set_on) {
        li(c, v0, g.read32(base + 64u));
        g.write8(c.r[v0].w[0] + 76u, 0u);
        g.cycles(2);
    }
    g.cycles(2);
    co_await g.invoke(fn::get_pads_00135C90, 0x0018BB24u);
    c.r[a0].d[0] = c.r[v0].d[0];
    g.cycles(3);
    c.r[a1].d[0] = 0ull;
    co_await g.invoke(fn::get_record_336_byte_at_63_0013B280, 0x0018BB30u);
    g.cycles(2);
    if (c.r[v0].d[0] != 0ull) {
        li(c, v0, g.read32(base + 68u));
        li(c, v1, 1u);
        g.cycles(4);
        g.write8(c.r[v0].w[0] + 76u, u8(c.r[v1].w[0]));
    } else {
        li(c, v0, g.read32(base + 68u));
        g.write8(c.r[v0].w[0] + 76u, 0u);
        g.cycles(2);
    }
    g.cycles(2);
    co_await g.invoke(fn::get_pads_00135C90, 0x0018BB58u);
    c.r[a0].d[0] = c.r[v0].d[0];
    g.cycles(3);
    li(c, a1, 1u);
    co_await g.invoke(fn::get_record_336_byte_at_63_0013B280, 0x0018BB64u);
    g.cycles(2);
    if (c.r[v0].d[0] != 0ull) {
        li(c, v0, g.read32(base + 72u));
        li(c, v1, 1u);
        g.cycles(4);
        g.write8(c.r[v0].w[0] + 76u, u8(c.r[v1].w[0]));
    } else {
        li(c, v0, g.read32(base + 72u));
        g.write8(c.r[v0].w[0] + 76u, 0u);
        g.cycles(2);
    }
    g.cycles(2);
    co_await g.invoke(fn::get_pads_00135C90, 0x0018BB8Cu);
    c.r[a0].d[0] = c.r[v0].d[0];
    g.cycles(3);
    c.r[a1].d[0] = 0ull;
    co_await g.invoke(fn::get_record_336_byte_at_63_0013B280, 0x0018BB98u);
    g.cycles(2);
    bool set_off = false;
    if (c.r[v0].d[0] == 0ull) {
        g.cycles(2);
        co_await g.invoke(fn::get_pads_00135C90, 0x0018BCA4u);
        c.r[a0].d[0] = c.r[v0].d[0];
        g.cycles(3);
        li(c, a1, 1u);
        co_await g.invoke(fn::get_record_336_byte_at_63_0013B280, 0x0018BCB0u);
        g.cycles(2);
        if (c.r[v0].d[0] != 0ull) {
            co_await g.loop(0x0018BBA0u);
        } else {
            li(c, v1, g.read32(base + 76u));
            g.cycles(3);
            g.write8(c.r[v1].w[0] + 76u, 0u);
            co_await g.loop(0x0018BBACu);
            set_off = true;
        }
    }
    if (!set_off) {
        li(c, v1, g.read32(base + 76u));
        li(c, a0, 1u);
        g.write8(c.r[v1].w[0] + 76u, u8(c.r[a0].w[0]));
        g.cycles(3);
    }
    li(c, v1, g.read32(base + pantalla_modo_fundido::lista_activa));
    c.r[a3].sd[0] = i32(0x00460000u);
    li(c, a3, c.r[a3].w[0] + 24872u);  // dato tabla_largo_listas_del_cursor
    li(c, v1, c.r[v1].w[0] << 2);
    li(c, v1, c.r[a3].w[0] + c.r[v1].w[0]);
    li(c, v1, g.read32(c.r[v1].w[0]));
    const bool any = 0ll < c.r[v1].sd[0];
    g.cycles(9);
    c.r[t1].d[0] = 0ull;
    if (any) {
        c.r[a0].sd[0] = i32(0x3DCC0000u);
        c.r[a1].sd[0] = i32(f32(1.0f));
        c.r[a0].d[0] = c.r[a0].d[0] | 52429ull;  // = 0.1f
        c.r[t0].d[0] = self;
        fp4 = c.r[a0].w[0];
        c.r[v1].sd[0] = i32(0x00510000u);
        c.f[0] = c.r[a1].w[0];
        fp3 = 0u;
        c.r[a0].sd[0] = i32(0x00510000u);
        g.cycles(9);
        for (;;) {
            li(c, a2, g.read32(c.r[t0].w[0] + 64u));
            c.r[a1].d[0] = g.read8(c.r[a2].w[0] + 76u);
            g.cycles(4);
            if (c.r[a1].d[0] != 0ull) {
                fp1 = g.read32(c.r[a2].w[0] + 60u);
                fp2 = g.read32(c.r[a0].w[0] + 5904u);  // dato paso_tiempo_combate
                c.facc = fp::ee::add(c.fcr31, fp3, fp1);
                fp1 = fp::ee::msub(c.fcr31, c.facc, fp4, fp2);
                fpu_compare(c, fp::key(fp1) < fp::key(fp3));
                g.cycles(7);
                g.write32(c.r[a2].w[0] + 60u, fp1);
                if (c.fcr31 & kFpuCondition) {
                    g.cycles(2);
                    g.write32(c.r[a2].w[0] + 60u, fp3);
                }
            } else {
                fp1 = g.read32(c.r[a2].w[0] + 60u);
                fp2 = g.read32(c.r[v1].w[0] + 5904u);  // dato paso_tiempo_combate
                c.facc = fp::ee::add(c.fcr31, fp3, fp1);
                fp1 = fp::ee::madd(c.fcr31, c.facc, fp4, fp2);
                fpu_compare(c, fp::key(fp1) <= fp::key(c.f[0]));
                g.cycles(7);
                g.write32(c.r[a2].w[0] + 60u, fp1);
                if (!(c.fcr31 & kFpuCondition)) {
                    g.write32(c.r[a2].w[0] + 60u, c.f[0]);
                    g.cycles(1);
                }
            }
            li(c, a1, g.read32(base + pantalla_modo_fundido::lista_activa));
            li(c, t1, c.r[t1].w[0] + 1u);
            li(c, a1, c.r[a1].w[0] << 2);
            li(c, a1, c.r[a3].w[0] + c.r[a1].w[0]);
            li(c, a1, g.read32(c.r[a1].w[0]));
            c.r[a1].d[0] = c.r[t1].sd[0] < c.r[a1].sd[0] ? 1ull : 0ull;
            g.cycles(8);
            const bool again = c.r[a1].d[0] != 0ull;
            li(c, t0, c.r[t0].w[0] + 4u);
            if (!again) break;
            co_await g.loop(0x0018BBF4u);
        }
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_00198470: libera los objetos del menu a0. Destruye por su tabla de funciones (con a1=1) los punteros
// +108, +112, +60, +64, +68, +72, +132, +128, +584 y +576 y los pone a cero, libera +116 con destroy_new_array_00101F90
// y +588 con operator_delete_array_00100380, desmonta el objeto +580 (destruct_0014AC40, operator_delete_00100400) y vacia los pares +120 y +76.
Task release_all_00198470(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t target = 0u;
    const std::uint32_t base = c.r[a0].w[0];
    struct Slot { std::uint32_t off; std::uint32_t vt; std::uint32_t back; };
    static constexpr Slot kFirst[8] = {
        {108u, 60u, 0x001984A4u}, {112u, 8u, 0x001984C4u}, {60u, 144u, 0x001984E4u}, {64u, 144u, 0x00198504u},
        {68u, 16u, 0x00198524u}, {72u, 32u, 0x00198544u}, {132u, 8u, 0x00198564u}, {128u, 60u, 0x00198584u}};
    g.cycles(5);
    for (int k = 0; k < 8; ++k) {
        li(c, a0, g.read32(base + kFirst[k].off));
        g.cycles(4);
        if (c.r[a0].d[0] != 0ull) {
            target = g.read32(c.r[a0].w[0] + kFirst[k].vt);
            target = g.read32(target + 8u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(target, kFirst[k].back);
        }
        g.write32(base + kFirst[k].off, 0u);
    }
    c.r[a1].sd[0] = i32(0x00150000u);
    li(c, a0, g.read32(base + 116u));
    g.cycles(5);
    li(c, a1, c.r[a1].w[0] - 10912u);
    co_await g.invoke(fn::destroy_new_array_00101F90, 0x00198598u);
    g.write32(base + 116u, 0u);
    li(c, a0, g.read32(base + menu_seleccion_deslizante::capas_sprites));
    g.cycles(4);
    if (c.r[a0].d[0] != 0ull) {
        target = g.read32(c.r[a0].w[0] + 36u);
        target = g.read32(target + 8u);
        g.cycles(4);
        li(c, a1, 1u);
        co_await g.invoke(target, 0x001985B8u);
    }
    g.write32(base + menu_seleccion_deslizante::capas_sprites, 0u);
    g.cycles(3);
    li(c, a0, g.read32(base + menu_seleccion_deslizante::punteros_bloque_textura));
    co_await g.invoke(fn::operator_delete_array_00100380, 0x001985C4u);
    g.write32(base + menu_seleccion_deslizante::punteros_bloque_textura, 0u);
    li(c, a0, g.read32(base + menu_seleccion_deslizante::sprite_fundido));
    g.cycles(4);
    if (c.r[a0].d[0] != 0ull) {
        target = g.read32(c.r[a0].w[0] + 80u);
        target = g.read32(target + 8u);
        g.cycles(4);
        li(c, a1, 1u);
        co_await g.invoke(target, 0x001985E4u);
    }
    g.write32(base + menu_seleccion_deslizante::sprite_fundido, 0u);
    const std::uint64_t obj = word(g.read32(base + menu_seleccion_deslizante::caja_ventana));
    const std::uint32_t o = u32(obj);
    g.cycles(4);
    if (obj != 0ull) {
        c.r[v0].sd[0] = i32(0x004C0000u);
        li(c, v0, c.r[v0].w[0] - 11504u);  // dato tv_caja_ventana
        g.write32(o + 388u, c.r[v0].w[0]);
        target = g.read32(o + 72u);
        target = g.read32(target + 24u);
        g.cycles(7);
        li(c, a0, o + 64u);
        co_await g.invoke(target, 0x00198610u);
        li(c, a0, o + 64u);
        li(c, a1, 0u - 1u);
        g.cycles(4);
        g.write8(o + 384u, 0u);
        co_await g.invoke(fn::destruct_0014AC40, 0x00198620u);
        g.cycles(2);
        c.r[a0].d[0] = obj;
        co_await g.invoke(fn::operator_delete_00100400, 0x00198628u);
    }
    g.write32(base + menu_seleccion_deslizante::caja_ventana, 0u);
    g.cycles(3);
    for (std::uint32_t i = 0u; i < 2u; ++i) {
        const std::uint32_t p = base + 120u + 4u * i;
        li(c, a0, g.read32(p));
        g.cycles(3);
        if (c.r[a0].d[0] != 0ull) {
            target = g.read32(c.r[a0].w[0] + 8u);
            target = g.read32(target + 8u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(target, 0x00198650u);
        }
        g.write32(p, 0u);
        li(c, v1, i + 1u < 2u ? 1u : 0u);
        g.cycles(5);
        if (i + 1u < 2u) {
            co_await g.loop(0x00198634u);
        }
    }
    g.cycles(1);
    for (std::uint32_t i = 0u; i < 2u; ++i) {
        const std::uint32_t p = base + 76u + 4u * i;
        li(c, a0, g.read32(p));
        g.cycles(3);
        if (c.r[a0].d[0] != 0ull) {
            target = g.read32(c.r[a0].w[0] + 32u);
            target = g.read32(target + 8u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(target, 0x00198684u);
            g.cycles(1);
        }
        g.write32(p, 0u);
        li(c, v1, i + 1u < 2u ? 1u : 0u);
        g.cycles(5);
        if (i + 1u < 2u) {
            co_await g.loop(0x00198668u);
        }
    }
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_0018E560: mueve el cursor de la lista a0 (a1 distinto de cero hacia adelante, cero hacia atras, con vuelta
// al otro extremo). a2 elige la velocidad del efecto del marco +496 (5.0 o 15.0). Recalcula los recursos de la
// entrada vieja y la nueva con call_0014cc40_0014d3d0_0014CC40; la nueva entrada usa la tabla de 0x00465F00 si su indice es menor
// que 24, tiene bit en 0x00465A40 y ese bit esta en la mascara +1380.
Task move_cursor_18e560(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t target = 0u;
    std::uint32_t fp20 = 0u;
    const std::uint32_t base = c.r[a0].w[0];
    const std::uint64_t forward = c.r[a1].d[0];
    g.cycles(8);
    if (c.r[a2].d[0] != 0ull) {
        c.r[v0].sd[0] = i32(f32(5.0f));
        fp20 = c.r[v0].w[0];
        g.cycles(4);
        g.write32(base + 492u, 0u);
    } else {
        c.r[v0].sd[0] = i32(f32(15.0f));
        fp20 = c.r[v0].w[0];
        g.write32(base + 492u, 0u);
        g.cycles(3);
    }
    c.f[12] = 0u;
    g.write8(base + 488u, 0u);
    li(c, a0, g.read32(base + menu_seleccion_modo::efecto_marco));
    target = g.read32(c.r[a0].w[0]);
    target = g.read32(target + 16u);
    g.cycles(7);
    c.f[13] = c.f[12];
    co_await g.invoke(target, 0x0018E5B8u);
    li(c, a0, g.read32(base + menu_seleccion_modo::efecto_marco));
    target = g.read32(c.r[a0].w[0]);
    target = g.read32(target + 28u);
    g.cycles(5);
    li(c, a1, 2u);
    co_await g.invoke(target, 0x0018E5CCu);
    li(c, a0, g.read32(base + menu_seleccion_modo::efecto_marco));
    c.r[v0].sd[0] = i32(f32(100.0f));
    c.f[12] = c.r[v0].w[0];
    c.f[13] = 0u;
    target = g.read32(c.r[a0].w[0]);
    target = g.read32(target + 40u);
    g.cycles(8);
    c.f[14] = fp20;
    co_await g.invoke(target, 0x0018E5ECu);
    li(c, v0, g.read32(base + menu_seleccion_modo::opcion_actual));
    li(c, v0, c.r[v0].w[0] << 2);
    li(c, v0, c.r[v0].w[0] + base);
    li(c, a1, g.read32(c.r[v0].w[0] + 216u));
    g.cycles(6);
    li(c, a0, g.read32(c.r[v0].w[0] + 116u));
    co_await g.invoke(fn::call_0014cc40_0014d3d0_0014CC40, 0x0018E604u);
    g.cycles(2);
    if (forward == 0ull) {
        li(c, v0, g.read32(base + menu_seleccion_modo::opcion_actual));
        li(c, v0, c.r[v0].w[0] - 1u);
        g.write32(base + menu_seleccion_modo::opcion_actual, c.r[v0].w[0]);
        li(c, v0, g.read32(base + menu_seleccion_modo::opcion_actual));
        g.cycles(6);
        if (c.r[v0].sd[0] < 0) {
            li(c, v0, g.read32(base + menu_seleccion_modo::tabla_opciones));
            c.r[v0].d[0] = g.read16(c.r[v0].w[0] + 1424u);
            li(c, v0, c.r[v0].w[0] - 1u);
            g.cycles(5);
            g.write32(base + menu_seleccion_modo::opcion_actual, c.r[v0].w[0]);
            co_await g.loop(0x0018E624u);
        }
        li(c, v0, 10u);
        g.cycles(3);
        g.write32(base + menu_seleccion_modo::movimiento_pendiente, c.r[v0].w[0]);
    } else {
        li(c, v0, g.read32(base + menu_seleccion_modo::opcion_actual));
        li(c, v0, c.r[v0].w[0] + 1u);
        g.write32(base + menu_seleccion_modo::opcion_actual, c.r[v0].w[0]);
        li(c, v0, g.read32(base + menu_seleccion_modo::tabla_opciones));
        li(c, v1, g.read32(base + menu_seleccion_modo::opcion_actual));
        c.r[v0].d[0] = g.read16(c.r[v0].w[0] + 1424u);
        const bool inside = c.r[v1].sd[0] < c.r[v0].sd[0];
        g.cycles(9);
        if (!inside) {
            g.cycles(2);
            g.write32(base + menu_seleccion_modo::opcion_actual, 0u);
            co_await g.loop(0x0018E654u);
        }
        li(c, v0, 20u);
        g.write32(base + menu_seleccion_modo::movimiento_pendiente, c.r[v0].w[0]);
        g.cycles(2);
    }
    c.r[v0].d[0] = g.read16(base + menu_seleccion_modo::opcion_actual);
    li(c, a0, g.read32(base + menu_seleccion_modo::tabla_opciones));
    li(c, v0, c.r[v0].w[0] << 1);
    li(c, v0, c.r[v0].w[0] + c.r[a0].w[0]);
    c.r[a2].sd[0] = i16(g.read16(c.r[v0].w[0] + 1428u));
    const bool small = c.r[a2].sd[0] < 24ll;
    g.cycles(8);
    if (!small) {
        g.cycles(2);
        c.r[v0].d[0] = 1ull;
        co_await g.loop(0x0018E6B4u);
    } else {
        c.r[v0].sd[0] = i32(0x00460000u);
        li(c, v1, c.r[a2].w[0] << 2);
        li(c, v0, c.r[v0].w[0] + 23104u);  // dato tabla_mascara_por_indice
        li(c, v0, c.r[v0].w[0] + c.r[v1].w[0]);
        li(c, v1, g.read32(c.r[v0].w[0]));
        g.cycles(7);
        if (c.r[v1].d[0] == 0ull) {
            g.cycles(2);
            c.r[v0].d[0] = 1ull;
            co_await g.loop(0x0018E6B4u);
        } else {
            li(c, v0, g.read32(c.r[a0].w[0] + 1380u));
            c.r[v0].d[0] = c.r[v0].d[0] & c.r[v1].d[0];
            g.cycles(4);
            if (c.r[v0].d[0] != 0ull) {
                g.cycles(2);
                c.r[v0].d[0] = 1ull;
            } else {
                c.r[v0].d[0] = 0ull;
                g.cycles(1);
            }
        }
    }
    g.cycles(2);
    if (c.r[v0].d[0] != 0ull) {
        li(c, a1, g.read32(c.r[a0].w[0] + 8u));
        c.r[v0].sd[0] = i32(0x00460000u);
        li(c, v1, c.r[a2].w[0] << 2);
        li(c, v0, c.r[v0].w[0] + 24320u);
        li(c, v0, c.r[v0].w[0] + c.r[v1].w[0]);
        li(c, a0, g.read32(c.r[v0].w[0]));
        li(c, v1, g.read32(c.r[a1].w[0] + 20u));
        li(c, a0, c.r[a0].w[0] << 2);
        li(c, v0, g.read32(c.r[a1].w[0] + 24u));
        li(c, v1, c.r[v1].w[0] + c.r[a0].w[0]);
        li(c, v1, g.read32(c.r[v1].w[0]));
        g.cycles(13);
        li(c, a1, c.r[v0].w[0] + c.r[v1].w[0]);
    } else {
        li(c, v0, g.read32(c.r[a0].w[0] + 8u));
        li(c, v1, g.read32(c.r[v0].w[0] + 20u));
        li(c, v0, g.read32(c.r[v0].w[0] + 24u));
        li(c, v1, g.read32(c.r[v1].w[0] + 384u));
        li(c, a1, c.r[v0].w[0] + c.r[v1].w[0]);
        g.cycles(5);
    }
    c.r[v0].d[0] = g.read16(c.r[a1].w[0] + 30u);
    c.r[v1].d[0] = c.r[a2].d[0] << 48;
    c.r[v1].d[0] = u64(c.r[v1].sd[0] >> 48);
    li(c, v1, c.r[v1].w[0] << 2);
    g.cycles(6);
    const bool none = c.r[v0].d[0] == 0ull;
    li(c, a0, c.r[v1].w[0] + base);
    if (!none) {
        c.r[v1].d[0] = g.read16(c.r[a1].w[0] + 28u);
        li(c, v0, g.read32(c.r[a1].w[0] + 24u));
        li(c, v1, c.r[v1].w[0] + 8u);
        li(c, v1, c.r[a1].w[0] + c.r[v1].w[0]);
        li(c, v1, c.r[v1].w[0] + 8u);
        g.cycles(7);
        li(c, a1, c.r[v0].w[0] + c.r[v1].w[0]);
    } else {
        c.r[a1].d[0] = 0ull;
        g.cycles(1);
    }
    g.cycles(2);
    li(c, a0, g.read32(c.r[a0].w[0] + 116u));
    co_await g.invoke(fn::call_0014cc40_0014d3d0_0014CC40, 0x0018E744u);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_0019D1E0: libera los recursos de la pantalla a0. Destruye por su tabla de funciones (con a1=1) los
// punteros +8, +1264, +4, +1272, +1276 y +1280, detiene y destruye +1268 (voice_release_001CCDE0), libera +1332 con
// destroy_new_array_00101F90, y vacia las tablas de 98 entradas (+12, +404 con operator_delete_array_00100380 y +796), de 17 entradas (+1192)
// y de 3 entradas (+1340 con destroy_new_array_00101F90 y +1352), y por ultimo +1336, +1400, +1404, +1412, +1416 y +1420.
Task release_all_0019D1E0(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t target = 0u;
    const std::uint32_t base = c.r[a0].w[0];
    struct Slot { std::uint32_t off; std::uint32_t vt; std::uint32_t back; };
    static constexpr Slot kFirst[6] = {
        {8u, 16u, 0x0019D214u}, {1264u, 12u, 0x0019D234u}, {4u, 16u, 0x0019D254u},
        {1272u, 176u, 0x0019D274u}, {1276u, 176u, 0x0019D294u}, {1280u, 176u, 0x0019D2B4u}};
    g.cycles(5);
    for (int k = 0; k < 6; ++k) {
        li(c, a0, g.read32(base + kFirst[k].off));
        g.cycles(4);
        if (c.r[a0].d[0] != 0ull) {
            target = g.read32(c.r[a0].w[0] + kFirst[k].vt);
            target = g.read32(target + 8u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(target, kFirst[k].back);
        }
        g.write32(base + kFirst[k].off, 0u);
    }
    li(c, a0, g.read32(base + 1268u));
    g.cycles(4);
    if (c.r[a0].d[0] != 0ull) {
        g.cycles(2);
        co_await g.invoke(fn::voice_release_001CCDE0, 0x0019D2CCu);
    }
    li(c, a0, g.read32(base + 1268u));
    g.cycles(3);
    if (c.r[a0].d[0] != 0ull) {
        target = g.read32(c.r[a0].w[0] + 68u);
        target = g.read32(target + 8u);
        g.cycles(4);
        li(c, a1, 1u);
        co_await g.invoke(target, 0x0019D2E8u);
    }
    g.write32(base + 1268u, 0u);
    c.r[a1].sd[0] = i32(0x00150000u);
    li(c, a0, g.read32(base + 1332u));
    g.cycles(5);
    li(c, a1, c.r[a1].w[0] - 5744u);
    co_await g.invoke(fn::destroy_new_array_00101F90, 0x0019D2FCu);
    g.write32(base + 1332u, 0u);
    g.cycles(3);
    for (std::uint32_t i = 0u; i < 98u; ++i) {
        const std::uint32_t p = base + 4u * i;
        g.cycles(2);
        li(c, a0, g.read32(p + 12u));
        co_await g.invoke(fn::operator_delete_array_00100380, 0x0019D310u);
        g.write32(p + 12u, 0u);
        g.cycles(3);
        li(c, a0, g.read32(p + 404u));
        co_await g.invoke(fn::operator_delete_array_00100380, 0x0019D31Cu);
        g.write32(p + 404u, 0u);
        li(c, a0, g.read32(p + 796u));
        g.cycles(4);
        if (c.r[a0].d[0] != 0ull) {
            target = g.read32(c.r[a0].w[0] + 60u);
            target = g.read32(target + 8u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(target, 0x0019D33Cu);
            g.cycles(1);
        }
        g.write32(p + 796u, 0u);
        li(c, v0, i + 1u < 98u ? 1u : 0u);
        g.cycles(5);
        if (i + 1u < 98u) {
            co_await g.loop(0x0019D308u);
        }
    }
    g.write8(base + 1188u, 0u);
    g.cycles(3);
    for (std::uint32_t i = 0u; i < 17u; ++i) {
        const std::uint32_t p = base + 4u * i + 1192u;
        g.cycles(2);
        li(c, a0, g.read32(p));
        co_await g.invoke(fn::operator_delete_array_00100380, 0x0019D368u);
        g.write32(p, 0u);
        li(c, v0, i + 1u < 17u ? 1u : 0u);
        g.cycles(5);
        if (i + 1u < 17u) {
            co_await g.loop(0x0019D360u);
        }
    }
    g.write8(base + 1260u, 0u);
    g.cycles(3);
    for (std::uint32_t i = 0u; i < 3u; ++i) {
        const std::uint32_t p = base + 4u * i;
        li(c, a0, g.read32(p + 1340u));
        c.r[a1].sd[0] = i32(0x00150000u);
        g.cycles(4);
        li(c, a1, c.r[a1].w[0] - 10912u);
        co_await g.invoke(fn::destroy_new_array_00101F90, 0x0019D398u);
        g.write32(p + 1340u, 0u);
        li(c, a0, g.read32(p + 1352u));
        g.cycles(4);
        if (c.r[a0].d[0] != 0ull) {
            target = g.read32(c.r[a0].w[0] + 56u);
            target = g.read32(target + 44u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(target, 0x0019D3B8u);
        }
        g.write32(p + 1352u, 0u);
        li(c, v0, i + 1u < 3u ? 1u : 0u);
        g.cycles(5);
        if (i + 1u < 3u) {
            co_await g.loop(0x0019D388u);
        }
    }
    li(c, a0, g.read32(base + 1336u));
    g.cycles(3);
    if (c.r[a0].d[0] != 0ull) {
        target = g.read32(c.r[a0].w[0] + 12u);
        target = g.read32(target + 8u);
        g.cycles(4);
        li(c, a1, 1u);
        co_await g.invoke(target, 0x0019D3E8u);
    }
    g.write32(base + 1336u, 0u);
    li(c, a0, g.read32(base + 1400u));
    g.cycles(4);
    if (c.r[a0].d[0] != 0ull) {
        target = g.read32(c.r[a0].w[0] + 56u);
        target = g.read32(target + 44u);
        g.cycles(4);
        li(c, a1, 1u);
        co_await g.invoke(target, 0x0019D408u);
    }
    g.write32(base + 1400u, 0u);
    static constexpr std::uint32_t kTail[4][2] = {
        {1404u, 0x0019D414u}, {1412u, 0x0019D420u}, {1416u, 0x0019D42Cu}, {1420u, 0x0019D438u}};
    for (int k = 0; k < 4; ++k) {
        g.cycles(3);
        li(c, a0, g.read32(base + kTail[k][0]));
        co_await g.invoke(fn::operator_delete_array_00100380, kTail[k][1]);
        g.write32(base + kTail[k][0], 0u);
    }
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_0026A9C0: arma el menu a0 con 8 entradas. Crea el modelo de 688 bytes (operator_new_00100590, construct_object_clear_fields_set_table_0013EF40,
// construct_00319160, object_init_constants_00327B90, object_init_constants_00327F40, construct_00329320) con sus tablas de funciones en 0x004BA810,
// 0x004BA7F0 y 0x004CD060.. y lo guarda en +92; crea la lista de 144 bytes (sprite_double_buffered_construct_0032EF70) en +96, pone 3.0 en
// cada entrada (sprite_buffer_write_half_extents_0032F3E0, sprite_buffer_set_entry_flag_bit15_0032F1C0), une ambos (call_0032e710_003193a0_0032E710, object_bind_source_cache_field_16_0032E730) y reserva en +84 un arreglo
// de 48 bytes por entrada (operator_new_array_00100480, construct_new_array_001022A0 con 0x0026AC30) cuyo primer u16 pone a cero.
Task construct_menu_26a9c0(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t target = 0u;
    const std::uint32_t base = c.r[a0].w[0];
    std::uint64_t model = c.r[s4].d[0];
    std::uint64_t list = c.r[s2].d[0];
    std::uint64_t arr = c.r[s0].d[0];
    li(c, v0, 8u);
    g.write16(base + 88u, u16(c.r[v0].w[0]));
    g.cycles(12);
    li(c, a0, 688u);
    co_await g.invoke(fn::operator_new_00100590, 0x0026A9F0u);
    g.cycles(2);
    model = c.r[v0].d[0];
    if (model != 0ull) {
        const std::uint32_t m = u32(model);
        g.cycles(2);
        c.r[a0].d[0] = model;
        co_await g.invoke(fn::construct_object_clear_fields_set_table_0013EF40, 0x0026AAD0u);
        li(c, a0, m + 32u);
        g.cycles(3);
        li(c, a1, 1u);
        co_await g.invoke(fn::construct_00319160, 0x0026AADCu);
        const std::uint64_t part = word(m + 448u);
        g.cycles(3);
        c.r[a0].d[0] = part;
        co_await g.invoke(fn::object_init_constants_00327B90, 0x0026AAE8u);
        c.r[v0].sd[0] = i32(0x004C0000u);
        const std::uint64_t part2 = word(m + 544u);
        li(c, v0, c.r[v0].w[0] - 22512u);  // dato tv_modelo_archivo_dibujo
        c.r[a0].d[0] = part2;
        g.cycles(6);
        g.write32(u32(part) + 8u, c.r[v0].w[0]);
        co_await g.invoke(fn::object_init_constants_00327F40, 0x0026AB00u);
        c.r[v0].sd[0] = i32(0x004C0000u);
        c.r[v1].sd[0] = i32(0x004D0000u);
        li(c, v0, c.r[v0].w[0] - 22544u);  // dato tv_modelo_cargado_dibujo
        li(c, v1, c.r[v1].w[0] - 12192u);  // dato tv_modelo_archivo_base
        g.write32(u32(part2) + 8u, c.r[v0].w[0]);
        li(c, a0, m + 608u);
        c.r[v0].sd[0] = i32(0x004D0000u);
        g.write32(m + 16u, c.r[v1].w[0]);
        li(c, v0, c.r[v0].w[0] - 12156u);  // dato tv_modelo_cargado_escena
        c.r[v1].sd[0] = i32(0x004D0000u);
        g.write32(m + 176u, c.r[v0].w[0]);
        li(c, v1, c.r[v1].w[0] - 12124u);  // dato tv_accesorio_de_modelo
        c.r[v0].sd[0] = i32(0x004D0000u);
        g.write32(m + 456u, c.r[v1].w[0]);
        li(c, v0, c.r[v0].w[0] - 12104u);  // dato tv_anclaje_escena_recurso
        g.write32(m + 552u, c.r[v0].w[0]);
        g.cycles(18);
        g.write32(m + 592u, 0u);
        co_await g.invoke(fn::construct_00329320, 0x0026AB48u);
        g.write32(m + 672u, 0u);
        g.cycles(3);
        g.write32(m + 676u, 0u);
        co_await g.loop(0x0026A9F8u);
    }
    g.write32(base + 92u, u32(model));
    g.cycles(3);
    li(c, a0, g.read32(base + 92u));
    co_await g.invoke(fn::random_parts_effect_init_child_and_scale_0032EA20, 0x0026AA04u);
    li(c, v0, g.read32(base + 92u));
    c.r[a1].d[0] = 0ull;
    li(c, a2, 2u);
    c.r[a3].d[0] = 0ull;
    li(c, t0, 1u);
    c.r[t1].d[0] = 0ull;
    g.cycles(8);
    li(c, a0, c.r[v0].w[0] + 448u);
    co_await g.invoke(fn::set_gs_alpha_blend_fields_00327AB0, 0x0026AA24u);
    li(c, v0, g.read32(base + 92u));
    g.cycles(3);
    li(c, a0, c.r[v0].w[0] + 544u);
    co_await g.invoke(fn::set_gs_test_state_then_call_method12_0021BB40, 0x0026AA30u);
    g.cycles(2);
    li(c, a0, 144u);
    co_await g.invoke(fn::operator_new_00100590, 0x0026AA38u);
    g.cycles(2);
    list = c.r[v0].d[0];
    if (list != 0ull) {
        c.r[a1].d[0] = g.read16(base + 88u);
        g.cycles(3);
        c.r[a0].d[0] = list;
        co_await g.invoke(fn::sprite_double_buffered_construct_0032EF70, 0x0026AA4Cu);
    }
    g.write32(base + 96u, u32(list));
    li(c, a0, g.read32(base + 96u));
    target = g.read32(c.r[a0].w[0]);
    target = g.read32(target + 12u);
    g.cycles(6);
    li(c, a1, 88u);
    co_await g.invoke(target, 0x0026AA64u);
    c.r[v0].d[0] = g.read16(base + 88u);
    g.cycles(4);
    if (0ll < c.r[v0].sd[0]) {
        const std::uint32_t cell = c.r[sp].w[0] + 108u;
        g.cycles(1);
        std::uint32_t i = 0u;
        for (;;) {
            c.r[v0].sd[0] = i32(f32(3.0f));
            c.r[a1].d[0] = i;
            g.write32(c.r[sp].w[0] + 104u, c.r[v0].w[0]);
            li(c, a2, c.r[sp].w[0] + 104u);
            g.write32(cell, c.r[v0].w[0]);
            li(c, v0, g.read32(base + 96u));
            g.cycles(8);
            li(c, a0, c.r[v0].w[0] + 112u);
            co_await g.invoke(fn::sprite_buffer_write_half_extents_0032F3E0, 0x0026AA98u);
            li(c, v0, g.read32(base + 96u));
            c.r[a1].d[0] = i;
            li(c, a2, c.r[gp].w[0] - 30908u);
            g.cycles(5);
            li(c, a0, c.r[v0].w[0] + 112u);
            co_await g.invoke(fn::sprite_buffer_set_entry_flag_bit15_0032F1C0, 0x0026AAACu);
            c.r[v0].d[0] = g.read16(base + 88u);
            ++i;
            c.r[v0].d[0] = i64(i) < c.r[v0].sd[0] ? 1ull : 0ull;
            g.cycles(5);
            if (c.r[v0].d[0] == 0ull) {
                break;
            }
            co_await g.loop(0x0026AA78u);
        }
        g.cycles(2);
        li(c, a0, g.read32(base + 92u));
    } else {
        li(c, a0, g.read32(base + 92u));
        g.cycles(1);
    }
    g.cycles(2);
    li(c, a1, g.read32(base + 96u));
    co_await g.invoke(fn::call_0032e710_003193a0_0032E710, 0x0026AB60u);
    li(c, v0, g.read32(base));
    li(c, v0, g.read32(c.r[v0].w[0] + 16u));
    li(c, a1, g.read32(c.r[v0].w[0] + 32u));
    g.cycles(5);
    li(c, a0, g.read32(base + 92u));
    co_await g.invoke(fn::object_bind_source_cache_field_16_0032E730, 0x0026AB74u);
    li(c, v0, g.read32(base + 92u));
    li(c, v1, 1u);
    g.write32(c.r[v0].w[0] + 4u, c.r[v1].w[0]);
    const std::uint64_t count = g.read16(base + 88u);
    li(c, v0, u32(count) << 1);
    li(c, v0, c.r[v0].w[0] + u32(count));
    li(c, v0, c.r[v0].w[0] << 4);
    g.cycles(10);
    li(c, a0, c.r[v0].w[0] + 16u);
    co_await g.invoke(fn::operator_new_array_00100480, 0x0026AB9Cu);
    g.cycles(2);
    arr = c.r[v0].d[0];
    if (arr != 0ull) {
        c.r[a1].sd[0] = i32(0x00270000u);
        c.r[t0].d[0] = count;
        c.r[a0].d[0] = arr;
        li(c, a1, c.r[a1].w[0] - 21456u);
        c.r[a2].d[0] = 0ull;
        g.cycles(8);
        li(c, a3, 48u);
        co_await g.invoke(fn::construct_new_array_001022A0, 0x0026AC04u);
        g.cycles(2);
        arr = c.r[v0].d[0];
        co_await g.loop(0x0026ABA4u);
    }
    g.write32(base + 84u, u32(arr));
    c.r[v1].d[0] = g.read16(base + 88u);
    g.cycles(5);
    c.r[a1].d[0] = 0ull;
    if (0ll < c.r[v1].sd[0]) {
        c.r[a0].d[0] = 0ull;
        g.cycles(1);
        for (;;) {
            li(c, v1, g.read32(base + 84u));
            li(c, a1, c.r[a1].w[0] + 1u);
            li(c, v1, c.r[v1].w[0] + c.r[a0].w[0]);
            g.write16(c.r[v1].w[0], 0u);
            c.r[v1].d[0] = g.read16(base + 88u);
            c.r[v1].d[0] = c.r[a1].sd[0] < c.r[v1].sd[0] ? 1ull : 0ull;
            g.cycles(8);
            const bool again = c.r[v1].d[0] != 0ull;
            li(c, a0, c.r[a0].w[0] + 48u);
            if (!again) {
                break;
            }
            co_await g.loop(0x0026ABBCu);
        }
        g.cycles(2);
    } else {
        g.cycles(1);
    }
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_0026B8B0: arma el menu a0 con 32 entradas. Crea el modelo de 688 bytes (operator_new_00100590, construct_object_clear_fields_set_table_0013EF40,
// construct_00319160, object_init_constants_00327B90, object_init_constants_00327F40, construct_00329320) con sus tablas de funciones en 0x004BA810,
// 0x004BA7F0 y 0x004CD060.. y lo guarda en +76; crea la lista de 144 bytes (sprite_double_buffered_construct_0032EF70) en +80, pone 2.0 en
// cada entrada (sprite_buffer_write_half_extents_0032F3E0, sprite_buffer_set_entry_flag_bit15_0032F1C0), une ambos (call_0032e710_003193a0_0032E710, object_bind_source_cache_field_16_0032E730) y reserva en +68 un arreglo
// de 48 bytes por entrada (operator_new_array_00100480, construct_new_array_001022A0 con 0x0026AC30) cuyo primer u16 pone a cero.
Task construct_menu_26b8b0(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t target = 0u;
    const std::uint32_t base = c.r[a0].w[0];
    std::uint64_t model = c.r[s4].d[0];
    std::uint64_t list = c.r[s2].d[0];
    std::uint64_t arr = c.r[s0].d[0];
    li(c, v0, 32u);
    g.write16(base + 72u, u16(c.r[v0].w[0]));
    g.cycles(12);
    li(c, a0, 688u);
    co_await g.invoke(fn::operator_new_00100590, 0x0026B8E0u);
    g.cycles(2);
    model = c.r[v0].d[0];
    if (model != 0ull) {
        const std::uint32_t m = u32(model);
        g.cycles(2);
        c.r[a0].d[0] = model;
        co_await g.invoke(fn::construct_object_clear_fields_set_table_0013EF40, 0x0026B9C0u);
        li(c, a0, m + 32u);
        g.cycles(3);
        li(c, a1, 1u);
        co_await g.invoke(fn::construct_00319160, 0x0026B9CCu);
        const std::uint64_t part = word(m + 448u);
        g.cycles(3);
        c.r[a0].d[0] = part;
        co_await g.invoke(fn::object_init_constants_00327B90, 0x0026B9D8u);
        c.r[v0].sd[0] = i32(0x004C0000u);
        const std::uint64_t part2 = word(m + 544u);
        li(c, v0, c.r[v0].w[0] - 22512u);  // dato tv_modelo_archivo_dibujo
        c.r[a0].d[0] = part2;
        g.cycles(6);
        g.write32(u32(part) + 8u, c.r[v0].w[0]);
        co_await g.invoke(fn::object_init_constants_00327F40, 0x0026B9F0u);
        c.r[v0].sd[0] = i32(0x004C0000u);
        c.r[v1].sd[0] = i32(0x004D0000u);
        li(c, v0, c.r[v0].w[0] - 22544u);  // dato tv_modelo_cargado_dibujo
        li(c, v1, c.r[v1].w[0] - 12192u);  // dato tv_modelo_archivo_base
        g.write32(u32(part2) + 8u, c.r[v0].w[0]);
        li(c, a0, m + 608u);
        c.r[v0].sd[0] = i32(0x004D0000u);
        g.write32(m + 16u, c.r[v1].w[0]);
        li(c, v0, c.r[v0].w[0] - 12156u);  // dato tv_modelo_cargado_escena
        c.r[v1].sd[0] = i32(0x004D0000u);
        g.write32(m + 176u, c.r[v0].w[0]);
        li(c, v1, c.r[v1].w[0] - 12124u);  // dato tv_accesorio_de_modelo
        c.r[v0].sd[0] = i32(0x004D0000u);
        g.write32(m + 456u, c.r[v1].w[0]);
        li(c, v0, c.r[v0].w[0] - 12104u);  // dato tv_anclaje_escena_recurso
        g.write32(m + 552u, c.r[v0].w[0]);
        g.cycles(18);
        g.write32(m + 592u, 0u);
        co_await g.invoke(fn::construct_00329320, 0x0026BA38u);
        g.write32(m + 672u, 0u);
        g.cycles(3);
        g.write32(m + 676u, 0u);
        co_await g.loop(0x0026B8E8u);
    }
    g.write32(base + 76u, u32(model));
    g.cycles(3);
    li(c, a0, g.read32(base + 76u));
    co_await g.invoke(fn::random_parts_effect_init_child_and_scale_0032EA20, 0x0026B8F4u);
    li(c, v0, g.read32(base + 76u));
    c.r[a1].d[0] = 0ull;
    li(c, a2, 2u);
    c.r[a3].d[0] = 0ull;
    li(c, t0, 1u);
    c.r[t1].d[0] = 0ull;
    g.cycles(8);
    li(c, a0, c.r[v0].w[0] + 448u);
    co_await g.invoke(fn::set_gs_alpha_blend_fields_00327AB0, 0x0026B914u);
    li(c, v0, g.read32(base + 76u));
    g.cycles(3);
    li(c, a0, c.r[v0].w[0] + 544u);
    co_await g.invoke(fn::set_gs_test_state_then_call_method12_0021BB40, 0x0026B920u);
    g.cycles(2);
    li(c, a0, 144u);
    co_await g.invoke(fn::operator_new_00100590, 0x0026B928u);
    g.cycles(2);
    list = c.r[v0].d[0];
    if (list != 0ull) {
        c.r[a1].d[0] = g.read16(base + 72u);
        g.cycles(3);
        c.r[a0].d[0] = list;
        co_await g.invoke(fn::sprite_double_buffered_construct_0032EF70, 0x0026B93Cu);
    }
    g.write32(base + 80u, u32(list));
    li(c, a0, g.read32(base + 80u));
    target = g.read32(c.r[a0].w[0]);
    target = g.read32(target + 12u);
    g.cycles(6);
    li(c, a1, 88u);
    co_await g.invoke(target, 0x0026B954u);
    c.r[v0].d[0] = g.read16(base + 72u);
    g.cycles(4);
    if (0ll < c.r[v0].sd[0]) {
        const std::uint32_t cell = c.r[sp].w[0] + 108u;
        g.cycles(1);
        std::uint32_t i = 0u;
        for (;;) {
            c.r[v0].sd[0] = i32(f32(2.0f));
            c.r[a1].d[0] = i;
            g.write32(c.r[sp].w[0] + 104u, c.r[v0].w[0]);
            li(c, a2, c.r[sp].w[0] + 104u);
            g.write32(cell, c.r[v0].w[0]);
            li(c, v0, g.read32(base + 80u));
            g.cycles(8);
            li(c, a0, c.r[v0].w[0] + 112u);
            co_await g.invoke(fn::sprite_buffer_write_half_extents_0032F3E0, 0x0026B988u);
            li(c, v0, g.read32(base + 80u));
            c.r[a1].d[0] = i;
            li(c, a2, c.r[gp].w[0] - 30924u);
            g.cycles(5);
            li(c, a0, c.r[v0].w[0] + 112u);
            co_await g.invoke(fn::sprite_buffer_set_entry_flag_bit15_0032F1C0, 0x0026B99Cu);
            c.r[v0].d[0] = g.read16(base + 72u);
            ++i;
            c.r[v0].d[0] = i64(i) < c.r[v0].sd[0] ? 1ull : 0ull;
            g.cycles(5);
            if (c.r[v0].d[0] == 0ull) {
                break;
            }
            co_await g.loop(0x0026B968u);
        }
        g.cycles(2);
        li(c, a0, g.read32(base + 76u));
    } else {
        li(c, a0, g.read32(base + 76u));
        g.cycles(1);
    }
    g.cycles(2);
    li(c, a1, g.read32(base + 80u));
    co_await g.invoke(fn::call_0032e710_003193a0_0032E710, 0x0026BA50u);
    li(c, v0, g.read32(base));
    li(c, v0, g.read32(c.r[v0].w[0] + 16u));
    li(c, a1, g.read32(c.r[v0].w[0] + 36u));
    g.cycles(5);
    li(c, a0, g.read32(base + 76u));
    co_await g.invoke(fn::object_bind_source_cache_field_16_0032E730, 0x0026BA64u);
    li(c, v0, g.read32(base + 76u));
    li(c, v1, 1u);
    g.write32(c.r[v0].w[0] + 4u, c.r[v1].w[0]);
    const std::uint64_t count = g.read16(base + 72u);
    li(c, v0, u32(count) << 1);
    li(c, v0, c.r[v0].w[0] + u32(count));
    li(c, v0, c.r[v0].w[0] << 4);
    g.cycles(10);
    li(c, a0, c.r[v0].w[0] + 16u);
    co_await g.invoke(fn::operator_new_array_00100480, 0x0026BA8Cu);
    g.cycles(2);
    arr = c.r[v0].d[0];
    if (arr != 0ull) {
        c.r[a1].sd[0] = i32(0x00270000u);
        c.r[t0].d[0] = count;
        c.r[a0].d[0] = arr;
        li(c, a1, c.r[a1].w[0] - 21456u);
        c.r[a2].d[0] = 0ull;
        g.cycles(8);
        li(c, a3, 48u);
        co_await g.invoke(fn::construct_new_array_001022A0, 0x0026BAF4u);
        g.cycles(2);
        arr = c.r[v0].d[0];
        co_await g.loop(0x0026BA94u);
    }
    g.write32(base + 68u, u32(arr));
    c.r[v1].d[0] = g.read16(base + 72u);
    g.cycles(5);
    c.r[a1].d[0] = 0ull;
    if (0ll < c.r[v1].sd[0]) {
        c.r[a0].d[0] = 0ull;
        g.cycles(1);
        for (;;) {
            li(c, v1, g.read32(base + 68u));
            li(c, a1, c.r[a1].w[0] + 1u);
            li(c, v1, c.r[v1].w[0] + c.r[a0].w[0]);
            g.write16(c.r[v1].w[0], 0u);
            c.r[v1].d[0] = g.read16(base + 72u);
            c.r[v1].d[0] = c.r[a1].sd[0] < c.r[v1].sd[0] ? 1ull : 0ull;
            g.cycles(8);
            const bool again = c.r[v1].d[0] != 0ull;
            li(c, a0, c.r[a0].w[0] + 48u);
            if (!again) {
                break;
            }
            co_await g.loop(0x0026BAACu);
        }
        g.cycles(2);
    } else {
        g.cycles(1);
    }
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_0018F080: libera todo lo del menu a0. Por cada puntero llama a su metodo de liberar (+8 de su tabla en
// +60, +8 o +36, con a1=1) o lo devuelve con operator_delete_00100400 o operator_delete_array_00100380, y lo deja en cero; despues recorre
// los arreglos de 25 (+216 y +116), 9 (+316), 2 (+424 y +432) y 2 (+464 y +472) punteros.
Task release_all_0018F080(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t target = 0u;
    const std::uint32_t self = c.r[a0].w[0];
    struct Slot {
        std::uint32_t fn;
        std::uint32_t off;
        std::uint32_t vt;
        int pre;
        std::uint32_t back;
    };
    static constexpr Slot kFirst[11] = {
        {0u, 96u, 60u, 9, 0x0018F0B4u},          {0u, 100u, 8u, 4, 0x0018F0D4u},
        {0x00100400u, 496u, 0u, 3, 0x0018F0E0u}, {0x00100400u, 500u, 0u, 3, 0x0018F0ECu},
        {0x00100400u, 444u, 0u, 3, 0x0018F0F8u}, {0u, 452u, 60u, 4, 0x0018F118u},
        {0u, 456u, 8u, 4, 0x0018F138u},          {0u, 108u, 60u, 4, 0x0018F158u},
        {0u, 112u, 8u, 4, 0x0018F178u},          {0x00100380u, 512u, 0u, 3, 0x0018F184u},
        {0u, 508u, 36u, 4, 0x0018F1A4u},
    };
    for (const Slot &s : kFirst) {
        if (s.fn != 0u) {
            g.cycles(s.pre);
            li(c, a0, g.read32(self + s.off));
            co_await g.invoke(s.fn, s.back);
        } else {
            li(c, a0, g.read32(self + s.off));
            g.cycles(s.pre);
            if (c.r[a0].d[0] != 0ull) {
                target = g.read32(c.r[a0].w[0] + s.vt);
                target = g.read32(target + 8u);
                g.cycles(4);
                li(c, a1, 1u);
                co_await g.invoke(target, s.back);
            }
        }
        g.write32(self + s.off, 0u);
    }
    g.cycles(3);
    for (std::uint32_t i = 0u;; ++i) {
        const std::uint32_t p = self + i * 4u;
        g.cycles(2);
        li(c, a0, g.read32(p + 216u));
        co_await g.invoke(fn::operator_delete_array_00100380, 0x0018F1B8u);
        g.write32(p + 216u, 0u);
        li(c, a0, g.read32(p + 116u));
        g.cycles(4);
        if (c.r[a0].d[0] != 0ull) {
            target = g.read32(c.r[a0].w[0] + 60u);
            target = g.read32(target + 8u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(target, 0x0018F1D8u);
        }
        g.write32(p + 116u, 0u);
        c.r[v1].d[0] = i + 1u < 25u ? 1ull : 0ull;
        g.cycles(5);
        if (c.r[v1].d[0] == 0ull) {
            break;
        }
        co_await g.loop(0x0018F1B0u);
    }
    g.cycles(2);
    for (std::uint32_t i = 0u;; ++i) {
        const std::uint32_t p = self + i * 4u;
        li(c, a0, g.read32(p + 316u));
        g.cycles(3);
        if (c.r[a0].d[0] != 0ull) {
            target = g.read32(c.r[a0].w[0] + 8u);
            target = g.read32(target + 8u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(target, 0x0018F210u);
        }
        g.write32(p + 316u, 0u);
        c.r[v1].d[0] = i + 1u < 9u ? 1ull : 0ull;
        g.cycles(5);
        if (c.r[v1].d[0] == 0ull) {
            break;
        }
        co_await g.loop(0x0018F1F4u);
    }
    struct Pair {
        std::uint32_t off;
        std::uint32_t vt;
        int pre;
        int post;
        std::uint32_t back;
    };
    static constexpr Pair kPairA[2] = {{424u, 60u, 3, 0, 0x0018F248u}, {432u, 8u, 4, 0, 0x0018F268u}};
    static constexpr Pair kPairB[2] = {{464u, 60u, 3, 1, 0x0018F29Cu}, {472u, 8u, 4, 0, 0x0018F2C0u}};
    for (int round = 0; round < 2; ++round) {
        const Pair *pair = round == 0 ? kPairA : kPairB;
        g.cycles(round == 0 ? 2 : 1);
        for (std::uint32_t i = 0u;; ++i) {
            const std::uint32_t p = self + i * 4u;
            for (int k = 0; k < 2; ++k) {
                const Pair &s = pair[k];
                li(c, a0, g.read32(p + s.off));
                g.cycles(s.pre);
                if (c.r[a0].d[0] != 0ull) {
                    target = g.read32(c.r[a0].w[0] + s.vt);
                    target = g.read32(target + 8u);
                    g.cycles(4);
                    li(c, a1, 1u);
                    co_await g.invoke(target, s.back);
                    g.cycles(s.post);
                }
                g.write32(p + s.off, 0u);
            }
            c.r[v1].d[0] = i + 1u < 2u ? 1ull : 0ull;
            g.cycles(5);
            if (c.r[v1].d[0] == 0ull) {
                break;
            }
            co_await g.loop(round == 0 ? 0x0018F22Cu : 0x0018F280u);
        }
    }
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_00191480: baraja a2 enteros de a1 hacia a0. Copia la lista a un buffer temporal de operator_new_array_00100480
// (de a ocho y luego de a uno), y por cada salida toma un indice al azar de random_next_mt19937_001AF5B0 modulo lo que queda,
// lo guarda en a0, corre hacia abajo el resto del buffer y al final lo devuelve con operator_delete_array_00100380.
Task shuffle_list_191480(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t out0 = c.r[a0].w[0];
    const std::uint64_t src64 = c.r[a1].d[0];
    const std::uint32_t src = c.r[a1].w[0];
    const std::int64_t n = c.r[a2].sd[0];
    const std::uint32_t nw = c.r[a2].w[0];
    g.cycles(12);
    li(c, a0, nw << 2);
    co_await g.invoke(fn::operator_new_array_00100480, 0x001914B0u);
    const std::uint64_t tmp64 = c.r[v0].d[0];
    const std::uint32_t tmp = c.r[v0].w[0];
    g.cycles(4);
    c.r[a3].d[0] = 0ull;
    if (0ll < n) {
        g.cycles(3);
        li(c, a0, nw - 8u);
        if (!(n < 9ll)) {
            g.cycles(3);
            c.r[v0].d[0] = 0ull;
            if (!(n < 0ll)) {
                g.cycles(5);
                if (n < 0x7FFFFFFFll) {
                    c.r[v0].d[0] = 1ull;
                    g.cycles(1);
                }
            }
            g.cycles(2);
            if (c.r[v0].d[0] != 0ull) {
                c.r[a2].d[0] = src64;
                c.r[a1].d[0] = tmp64;
                g.cycles(2);
                bool again;
                do {
                    li(c, a3, c.r[a3].w[0] + 8u);
                    c.r[v0].d[0] = c.r[a3].sd[0] < c.r[a0].sd[0] ? 1ull : 0ull;
                    for (std::uint32_t k = 0u; k < 32u; k += 4u) {
                        li(c, v1, g.read32(c.r[a2].w[0] + k));
                        g.write32(c.r[a1].w[0] + k, c.r[v1].w[0]);
                    }
                    li(c, a2, c.r[a2].w[0] + 32u);
                    g.cycles(21);
                    again = c.r[v0].d[0] != 0ull;
                    li(c, a1, c.r[a1].w[0] + 32u);
                    if (again) {
                        co_await g.loop(0x00191500u);
                    }
                } while (again);
                g.cycles(1);
            }
        }
        g.cycles(3);
        if (c.r[a3].sd[0] < n) {
            li(c, v0, c.r[a3].w[0] << 2);
            li(c, a1, src + c.r[v0].w[0]);
            li(c, a0, tmp + c.r[v0].w[0]);
            g.cycles(3);
            bool again;
            do {
                li(c, v1, g.read32(c.r[a1].w[0]));
                li(c, a3, c.r[a3].w[0] + 1u);
                c.r[v0].d[0] = c.r[a3].sd[0] < n ? 1ull : 0ull;
                g.write32(c.r[a0].w[0], c.r[v1].w[0]);
                li(c, a1, c.r[a1].w[0] + 4u);
                g.cycles(7);
                again = c.r[v0].d[0] != 0ull;
                li(c, a0, c.r[a0].w[0] + 4u);
                if (again) {
                    co_await g.loop(0x00191570u);
                }
            } while (again);
            g.cycles(1);
        }
    }
    g.cycles(3);
    if (0ll < n) {
        std::uint32_t i = 0u;
        std::uint32_t out = out0;
        for (;;) {
            g.cycles(2);
            const std::uint32_t left = nw - i;
            const std::int64_t lefts = i32(left);
            co_await g.invoke(fn::random_next_mt19937_001AF5B0, 0x001915A4u);
            mmi::divu(c, 0, c.r[v0].w[0], left);
            c.r[v0].d[0] = c.hi.d[0];
            li(c, v1, c.r[v0].w[0] << 2);
            const bool inside = c.r[v0].sd[0] < lefts;
            li(c, a2, tmp + c.r[v1].w[0]);
            li(c, v1, g.read32(c.r[a2].w[0]));
            g.cycles(8);
            g.write32(out, c.r[v1].w[0]);
            if (inside) {
                li(c, v1, left - c.r[v0].w[0]);
                g.cycles(4);
                const bool shortTail = c.r[v1].sd[0] < 9ll;
                li(c, a1, left - 8u);
                if (!shortTail) {
                    const bool neg = lefts < c.r[v0].sd[0];
                    c.r[a0].d[0] = 0ull;
                    g.cycles(4);
                    c.r[v1].d[0] = 0ull;
                    if (!neg) {
                        g.cycles(5);
                        if (lefts < 0x7FFFFFFFll) {
                            g.cycles(2);
                            c.r[v1].d[0] = 1ull;
                        }
                    }
                    // L_001916C8
                    g.cycles(2);
                    if (c.r[v1].d[0] == 0ull) {
                        co_await g.loop(0x00191618u);
                    } else {
                        g.cycles(2);
                        co_await g.loop(0x00191600u);
                        g.cycles(5);
                        if (c.r[v0].sd[0] < 0x7FFFFFFFll) {
                            c.r[a0].d[0] = 1ull;
                            g.cycles(1);
                        }
                    }
                    // L_00191618
                    g.cycles(2);
                    if (c.r[a0].d[0] != 0ull) {
                        bool again;
                        do {
                            li(c, a0, g.read32(c.r[a2].w[0] + 4u));
                            li(c, v0, c.r[v0].w[0] + 8u);
                            c.r[v1].d[0] = c.r[v0].sd[0] < c.r[a1].sd[0] ? 1ull : 0ull;
                            g.write32(c.r[a2].w[0], c.r[a0].w[0]);
                            for (std::uint32_t k = 4u; k < 32u; k += 4u) {
                                li(c, a0, g.read32(c.r[a2].w[0] + k + 4u));
                                g.write32(c.r[a2].w[0] + k, c.r[a0].w[0]);
                            }
                            g.cycles(20);
                            again = c.r[v1].d[0] != 0ull;
                            li(c, a2, c.r[a2].w[0] + 32u);
                            if (again) {
                                co_await g.loop(0x00191620u);
                            }
                        } while (again);
                    }
                }
                // L_00191670
                g.cycles(3);
                if (c.r[v0].sd[0] < lefts) {
                    li(c, v1, c.r[v0].w[0] << 2);
                    li(c, a1, tmp + c.r[v1].w[0]);
                    g.cycles(3);
                    bool again;
                    do {
                        li(c, a0, g.read32(c.r[a1].w[0] + 4u));
                        li(c, v0, c.r[v0].w[0] + 1u);
                        c.r[v1].d[0] = c.r[v0].sd[0] < lefts ? 1ull : 0ull;
                        g.write32(c.r[a1].w[0], c.r[a0].w[0]);
                        li(c, a1, c.r[a1].w[0] + 4u);
                        g.cycles(7);
                        again = c.r[v1].d[0] != 0ull;
                        if (again) {
                            co_await g.loop(0x00191688u);
                        }
                    } while (again);
                    g.cycles(1);
                }
            }
            // L_001916A8
            ++i;
            const bool more = i64(i32(i)) < n;
            c.r[v0].d[0] = more ? 1ull : 0ull;
            g.cycles(4);
            out += 4u;
            if (!more) {
                break;
            }
            co_await g.loop(0x0019159Cu);
        }
    }
    g.cycles(2);
    c.r[a0].d[0] = tmp64;
    co_await g.invoke(fn::operator_delete_array_00100380, 0x001916C0u);
    g.cycles(2 + 8);
    co_return c.r[v0].d[0];
}

// FUN_002710C0: arma la pantalla a0. Crea con operator_new_00100590 y su constructor los objetos de +76 (construct_two_zero_words_with_vtable_003ADFF0),
// +72 (construct_0014D940, 512x512), +84 (sound_bank_construct_001CCFA0), +80 (objeto de 400 bytes con tabla 0x004BD310, 1.0 en
// +28/+44/+60 y sprite_quad_construct_with_vertex_block_0014AD90) y +64 (maybe_ConstructTask_003534C0). Segun save_data_collection_percent_003957A0 sobre 0x00527BFC (100 da modo 2) o el
// byte 0x00527BF4 (modo 1) elige que tablas 0x004CAxxx le pone al objeto de +92 (construct_00273C00).
Task build_screen_2710c0(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t target = 0u;
    const std::uint32_t self = c.r[a0].w[0];
    std::uint64_t obj = 0ull;
    g.cycles(7);
    li(c, a0, 12u);
    co_await g.invoke(fn::operator_new_00100590, 0x002710DCu);
    g.cycles(2);
    obj = c.r[v0].d[0];
    if (obj != 0ull) {
        g.cycles(2);
        c.r[a0].d[0] = obj;
        co_await g.invoke(fn::construct_two_zero_words_with_vtable_003ADFF0, 0x002710ECu);
    }
    g.write32(self + 76u, u32(obj));
    li(c, a0, g.read32(self + 76u));
    g.cycles(4);
    li(c, a1, 8u);
    co_await g.invoke(fn::object_table_alloc_zeroed_003ADE80, 0x002710FCu);
    g.cycles(2);
    li(c, a0, 16u);
    co_await g.invoke(fn::operator_new_00100590, 0x00271104u);
    g.cycles(2);
    obj = c.r[v0].d[0];
    if (obj != 0ull) {
        g.cycles(2);
        c.r[a0].d[0] = obj;
        co_await g.invoke(fn::construct_0014D940, 0x00271114u);
    }
    g.write32(self + 72u, u32(obj));
    li(c, a1, 512u);
    li(c, a0, g.read32(self + 72u));
    c.r[a2].d[0] = c.r[a1].d[0];
    c.r[a3].d[0] = 0ull;
    g.cycles(7);
    li(c, t0, 1u);
    co_await g.invoke(fn::texture_pair_create_buffers_0014D7B0, 0x00271130u);
    g.cycles(2);
    li(c, a0, 72u);
    co_await g.invoke(fn::operator_new_00100590, 0x00271138u);
    g.cycles(2);
    obj = c.r[v0].d[0];
    if (obj != 0ull) {
        g.cycles(2);
        c.r[a0].d[0] = obj;
        co_await g.invoke(fn::sound_bank_construct_001CCFA0, 0x00271148u);
    }
    g.write32(self + 84u, u32(obj));
    li(c, a0, g.read32(self + 84u));
    target = g.read32(c.r[a0].w[0] + banco_sonido::tabla_virtual);
    target = g.read32(target + 12u);
    g.cycles(6);
    li(c, a1, 4u);
    co_await g.invoke(target, 0x00271160u);
    g.cycles(2);
    li(c, a0, 400u);
    co_await g.invoke(fn::operator_new_00100590, 0x00271168u);
    g.cycles(2);
    obj = c.r[v0].d[0];
    if (obj != 0ull) {
        const std::uint32_t o = u32(obj);
        li(c, v1, 0x004C0000u - 11504u);
        li(c, v0, f32(1.0f));
        li(c, a0, o + 64u);
        g.write32(o + 388u, c.r[v1].w[0]);
        li(c, a1, 1u);
        for (std::uint32_t k = 0u; k < 44u; k += 4u) {
            g.write32(o + 16u + k, k % 16u == 12u ? c.r[v0].w[0] : 0u);
        }
        g.cycles(19);
        g.write32(o + 60u, c.r[v0].w[0]);
        co_await g.invoke(fn::sprite_quad_construct_with_vertex_block_0014AD90, 0x0027129Cu);
        g.write32(o + 368u, 0u);
        g.write32(o + 372u, 0u);
        g.write32(o + 376u, 0u);
        g.write32(o + 380u, 0u);
        g.cycles(6);
        g.write8(o + 384u, 0u);
        co_await g.loop(0x00271170u);
    }
    g.write32(self + 80u, u32(obj));
    g.cycles(3);
    li(c, a0, g.read32(self + 80u));
    co_await g.invoke(fn::object_init_rect_from_global_00189070, 0x0027117Cu);
    g.cycles(2);
    li(c, a0, 84u);
    co_await g.invoke(fn::operator_new_00100590, 0x00271184u);
    g.cycles(2);
    obj = c.r[v0].d[0];
    if (obj != 0ull) {
        g.cycles(2);
        c.r[a0].d[0] = obj;
        co_await g.invoke(fn::maybe_ConstructTask_003534C0, 0x00271194u);
    }
    g.write32(self + 64u, u32(obj));
    li(c, a0, g.read32(self + 64u));
    g.cycles(4);
    c.r[a1].d[0] = 0ull;
    co_await g.invoke(fn::maybe_CreateInHeap_00353470, 0x002711A4u);
    c.r[a1].d[0] = 0ull;
    g.cycles(4);
    li(c, a0, 0x00520000u + 31740u);
    co_await g.invoke(fn::save_data_collection_percent_003957A0, 0x002711B4u);
    c.r[v1].d[0] = (c.r[v0].d[0] ^ 100ull) == 0ull ? 1ull : 0ull;
    li(c, a0, 2u);
    if (c.r[v1].d[0] == 0ull) {
        c.r[a0].d[0] = 0ull;
    }
    g.cycles(6);
    if (c.r[a0].d[0] == 0ull) {
        li(c, a0, 1u);
        c.r[v1].d[0] = g.read8(0x00520000u + 31732u);
        if (c.r[v1].d[0] == 0ull) {
            c.r[a0].d[0] = 0ull;
        }
        g.cycles(4);
    }
    // modo 2, 1 o 0: back del alloc, back del constructor, loop, base de las tablas y si cuesta 2 al final
    struct Mode {
        std::uint32_t allocBack;
        std::uint32_t ctorBack;
        std::uint32_t loopAddr;
        std::uint32_t base;
    };
    static constexpr Mode kModes[3] = {
        {0x0027120Cu, 0x002712BCu, 0x00271214u, 21232u},
        {0x00271224u, 0x002712ECu, 0x0027122Cu, 21360u},
        {0x0027123Cu, 0x0027131Cu, 0x00271244u, 21488u},
    };
    li(c, v1, 2u);
    g.cycles(3);
    int mode = 2;
    bool skip = false;
    if (c.r[a0].d[0] != c.r[v1].d[0]) {
        li(c, v1, 1u);
        g.cycles(3);
        if (c.r[a0].d[0] != c.r[v1].d[0]) {
            g.cycles(2);
            mode = 0;
            if (c.r[a0].d[0] != 0ull) {
                g.cycles(2);
                skip = true;
            }
        } else {
            mode = 1;
        }
    }
    if (!skip) {
        const Mode &m = kModes[mode];
        g.cycles(2);
        li(c, a0, 124u);
        co_await g.invoke(fn::operator_new_00100590, m.allocBack);
        g.cycles(2);
        obj = c.r[v0].d[0];
        if (obj != 0ull) {
            const std::uint32_t o = u32(obj);
            g.cycles(2);
            c.r[a0].d[0] = obj;
            co_await g.invoke(fn::construct_00273C00, m.ctorBack);
            li(c, v1, 0x004D0000u - m.base);
            li(c, a0, 0x004D0000u - (m.base - 8u));
            g.write32(o + 56u, c.r[v1].w[0]);
            g.write32(o + 20u, c.r[a0].w[0]);
            li(c, v1, 0x004D0000u - (m.base - 20u));
            g.cycles(10);
            g.write32(o + 36u, c.r[v1].w[0]);
            co_await g.loop(m.loopAddr);
        }
        if (mode != 2) {
            g.cycles(2);
        }
        g.write32(self + 92u, u32(obj));
        if (mode == 2) {
            g.cycles(1);
        }
    }
    g.cycles(2 + 4);
    co_return c.r[v0].d[0];
}

// FUN_0026FF60: maquina de estados de a0 en +60 (u16). Estado 0: si el objeto +68 tiene el byte +336 puesto
// guarda -1 en +96, reinicia el objeto +92 (+64/+68/+72 en 0) y, si +64 queda en 0, recorre sus entradas de 464
// bytes (metodo +84 da la cuenta; set_float_at_12_0015F010 con f12=0 sobre +192 y el metodo +36 de cada una); pone 1 en +0 y 0 en +60 del objeto apuntado por +92
// y pasa a 1. Si no, cuando +48 de +68 vale 4 copia +334 a +96, libera +68 (metodo +44), pone +0=4 y +60=0.
// Estado 1: si +92 vale 4, el metodo +108 de +64 da distinto de 0 y +48 de +68 vale 4, reinicia +92 igual
// (con +64=1), le pone +88=1 y +92=0xFF7FFFFF, libera +68 y deja +0=2 y +60=0.
Task mode_slot_states_26ff60(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = c.r[a0].w[0];
    li(c, a1, 1u);
    const std::uint64_t state = g.read16(self + tarea_con_estado::subpaso);
    c.r[v1].d[0] = state;
    g.cycles(11);
    bool restart = false;
    bool from_zero = false;
    std::uint32_t holder = 0u;
    if (state != 1ull) {
        g.cycles(2);
        if (state != 0ull) {
            g.cycles(11);
            co_return c.r[v0].d[0];
        }
        li(c, a2, g.read32(self + 68u));
        c.r[v1].d[0] = g.read8(c.r[a2].w[0] + 336u);
        g.cycles(4);
        if (c.r[v1].d[0] != 0ull) {
            li(c, a0, 0xFFFFFFFFu);
            li(c, v1, 2u);
            g.write16(self + 96u, 0xFFFFu);
            holder = g.read32(self + 92u);
            g.write32(holder + 64u, 0u);
            g.write32(holder + 68u, 0u);
            g.write32(holder + 72u, 0u);
            li(c, a0, g.read32(holder + 64u));
            g.cycles(10);
            restart = true;
            from_zero = true;
        } else {
            li(c, a0, g.read32(c.r[a2].w[0] + 48u));
            li(c, v1, 4u);
            g.cycles(4);
            if (c.r[a0].d[0] != 4ull) {
                g.cycles(8);
                co_return c.r[v0].d[0];
            }
            c.r[v1].sd[0] = i16(g.read16(c.r[a2].w[0] + 334u));
            g.write16(self + 96u, u16(c.r[v1].w[0]));
            li(c, a0, g.read32(self + 68u));
            g.cycles(5);
            if (c.r[a0].d[0] != 0ull) {
                const std::uint32_t target = g.read32(g.read32(c.r[a0].w[0] + pantalla_seleccion_modo::tabla_virtual) + 44u);
                g.cycles(4);
                co_await g.invoke(target, 0x0026FFE0u);
            }
            g.write32(self + 68u, 0u);
            li(c, v1, 4u);
            g.write16(self, 4u);
            g.cycles(5);
            g.write16(self + tarea_con_estado::subpaso, 0u);
            g.cycles(9);
            co_return c.r[v0].d[0];
        }
    } else {
        li(c, a0, g.read32(self + 92u));
        li(c, v1, 4u);
        c.r[a0].d[0] = g.read16(c.r[a0].w[0]);
        g.cycles(5);
        if (c.r[a0].d[0] != 4ull) {
            g.cycles(8);
            co_return c.r[v0].d[0];
        }
        li(c, a0, g.read32(self + 64u));
        std::uint32_t target = g.read32(g.read32(c.r[a0].w[0] + 56u) + 108u);
        g.cycles(5);
        co_await g.invoke(target, 0x0027001Cu);
        g.cycles(2);
        if (c.r[v0].d[0] == 0ull) {
            g.cycles(8);
            co_return c.r[v0].d[0];
        }
        li(c, a0, g.read32(self + 68u));
        li(c, v1, 4u);
        li(c, a0, g.read32(c.r[a0].w[0] + 48u));
        g.cycles(5);
        if (c.r[a0].d[0] != 4ull) {
            g.cycles(8);
            co_return c.r[v0].d[0];
        }
        holder = g.read32(self + 92u);
        li(c, a0, 1u);
        li(c, v1, 2u);
        g.write32(holder + 64u, 1u);
        g.write32(holder + 68u, 0u);
        g.write32(holder + 72u, 0u);
        g.cycles(6);
        li(c, a0, g.read32(holder + 64u));
        g.cycles(3);
        restart = true;
    }
    if (restart) {
        // Si +64 del objeto +92 vale 0, recorre sus entradas de 464 bytes.
        bool short_tail = true;
        bool walk = false;
        if (c.r[a0].d[0] != 2ull) {
            g.cycles(2);
            walk = c.r[a0].d[0] == 0ull;
        }
        if (walk) {
            const std::uint32_t target = g.read32(g.read32(holder + 56u) + 84u);
            g.cycles(4);
            c.r[a0].d[0] = word(holder);
            co_await g.invoke(target, from_zero ? 0x00270114u : 0x0027017Cu);
            const std::uint64_t count = c.r[v0].d[0];
            g.cycles(4);
            if (count == 0ull) {
                co_await g.loop(from_zero ? 0x002700E8u : 0x00270064u);
            } else {
                std::uint64_t i = 0ull;
                std::uint32_t offset = 0u;
                g.cycles(1);
                for (;;) {
                    li(c, v0, g.read32(holder + 80u));
                    c.f[12] = 0u;
                    li(c, v0, c.r[v0].w[0] + offset);
                    g.cycles(5);
                    li(c, a0, c.r[v0].w[0] + 192u);
                    co_await g.invoke(fn::set_float_at_12_0015F010, from_zero ? 0x0027013Cu : 0x002701A4u);
                    li(c, v0, g.read32(holder + 80u));
                    li(c, a0, c.r[v0].w[0] + offset);
                    const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + 8u) + 36u);
                    g.cycles(6);
                    co_await g.invoke(method, from_zero ? 0x00270154u : 0x002701BCu);
                    i = u32(i + 1ull);
                    c.r[v1].d[0] = i < count ? 1ull : 0ull;
                    g.cycles(4);
                    offset += 464u;
                    if (c.r[v1].d[0] == 0ull) {
                        break;
                    }
                    co_await g.loop(from_zero ? 0x00270128u : 0x00270190u);
                }
                g.cycles(2);
                short_tail = false;
                if (from_zero) {
                    li(c, v1, 1u);
                    co_await g.loop(0x002700ECu);
                } else {
                    li(c, a1, 1u);
                    co_await g.loop(0x00270068u);
                }
            }
        }
        if (from_zero) {
            if (short_tail) {
                li(c, v1, 1u);
                g.cycles(1);
            }
            g.write16(holder, 1u);
            g.write16(holder + 60u, 0u);
            li(c, v1, g.read16(self + tarea_con_estado::subpaso) + 1u);
            g.cycles(6);
            g.write16(self + tarea_con_estado::subpaso, u16(c.r[v1].w[0]));
            co_await g.loop(0x002700B0u);
            g.cycles(9);
        } else {
            if (short_tail) {
                li(c, a1, 1u);
                g.cycles(1);
            }
            li(c, v1, 0xFF7FFFFFu);
            g.write16(holder, 1u);
            g.write16(holder + 60u, 0u);
            li(c, a0, g.read32(self + 92u));
            g.write16(c.r[a0].w[0] + 88u, 1u);
            g.write32(c.r[a0].w[0] + 92u, 0xFF7FFFFFu);
            li(c, a0, g.read32(self + 68u));
            g.cycles(10);
            if (c.r[a0].d[0] != 0ull) {
                const std::uint32_t target = g.read32(g.read32(c.r[a0].w[0] + pantalla_seleccion_modo::tabla_virtual) + 44u);
                g.cycles(4);
                co_await g.invoke(target, 0x002700A0u);
            }
            g.write32(self + 68u, 0u);
            li(c, v1, 2u);
            g.write16(self, 2u);
            g.write16(self + tarea_con_estado::subpaso, 0u);
            g.cycles(13);
        }
    }
    co_return c.r[v0].d[0];
}

// FUN_00268D80: acomoda dos paneles de a0. Primer panel (+8): posicion (39.0, 274.0) con sprite_set_depth_0014C5F0 y escala
// +24 con set_float_at_12_0015F010 (+192), limpia +172/+176 y copia ancho y alto de su imagen (+160, u16 +52/+54) a
// +180/+184 y +164/+168; llamada virtual +36. Segun +24 <= 0 llama a la virtual +124 de +56 con 1, o con 0 y
// luego a la virtual +152 con +24. Por dialogue_get_value_by_type_at_106_0025A140 activa (virtual +28 con 1) las piezas +92 de +56 y +476.
// Segundo panel (+8 mas 384): toma la imagen de la tabla +12 con el indice de 0x46EF48 (si la entrada +84 del
// cursor +40 es 1) o 5, la pone en +160, la centra en x = 256 - ancho/2 e y = 286 con sprite_set_depth_0014C5F0 y escala +24
// (set_float_at_12_0015F010), y copia ancho y alto; llamada virtual +36. Por ultimo +16: sprite_set_depth_0014C5F0 con 550.0, escala +36
// en +256 y llamada virtual +36.
Task mode_panels_layout_268d80(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = c.r[a0].w[0];
    const std::uint64_t first = word(g.read32(self + 8u));
    const std::uint32_t one = u32(first);
    li(c, v0, f32(500.0f));
    li(c, v1, f32(274.0f));
    c.f[12] = f32(500.0f);
    li(c, a0, f32(39.0f));
    g.write32(one + 32u, f32(39.0f));
    c.r[a0].d[0] = first;
    g.cycles(16);
    g.write32(one + 36u, f32(274.0f));
    co_await g.invoke(fn::sprite_set_depth_0014C5F0, 0x00268DC0u);
    c.f[12] = g.read32(self + 24u);
    g.cycles(3);
    li(c, a0, one + 192u);
    co_await g.invoke(fn::set_float_at_12_0015F010, 0x00268DCCu);
    g.write32(one + 172u, 0u);
    g.write32(one + 176u, 0u);
    // lhu: el valor nunca es negativo, la rama de correccion sin signo no se toma.
    struct Copy { std::uint32_t src; std::uint32_t cost; std::uint32_t dst; };
    static constexpr Copy kCopies[4] = {{52u, 6u, 180u}, {54u, 5u, 184u}, {52u, 5u, 164u}, {54u, 5u, 168u}};
    for (const Copy &k : kCopies) {
        li(c, v0, g.read32(one + 160u));
        c.r[v0].d[0] = g.read16(c.r[v0].w[0] + k.src);
        g.cycles(k.cost);
        c.f[0] = c.r[v0].w[0];
        g.cycles(3);
        c.f[0] = fp::cvt_s_w(c.f[0]);
        g.write32(one + k.dst, c.f[0]);
    }
    std::uint32_t target = g.read32(g.read32(one + 8u) + 36u);
    g.cycles(5);
    c.r[a0].d[0] = first;
    co_await g.invoke(target, 0x00268ED4u);
    const std::uint32_t scale = g.read32(self + 24u);
    c.f[0] = 0u;
    fpu_compare(c, fp::key(scale) <= fp::key(c.f[0]));
    g.cycles(6);
    if ((c.fcr31 & kFpuCondition) != 0u) {
        li(c, a0, g.read32(self + 56u));
        target = g.read32(g.read32(c.r[a0].w[0] + 56u) + 124u);
        g.cycles(5);
        li(c, a1, 1u);
        co_await g.invoke(target, 0x00268F00u);
        g.cycles(2);
        li(c, a0, g.read32(self + 56u));
    } else {
        li(c, a0, g.read32(self + 56u));
        target = g.read32(g.read32(c.r[a0].w[0] + 56u) + 124u);
        g.cycles(5);
        c.r[a1].d[0] = 0ull;
        co_await g.invoke(target, 0x00268F1Cu);
        li(c, a0, g.read32(self + 56u));
        target = g.read32(g.read32(c.r[a0].w[0] + 56u) + 152u);
        g.cycles(5);
        c.f[12] = g.read32(self + 24u);
        co_await g.invoke(target, 0x00268F30u);
        li(c, a0, g.read32(self + 56u));
        g.cycles(1);
    }
    g.cycles(2);
    co_await g.invoke(fn::dialogue_get_value_by_type_at_106_0025A140, 0x00268F3Cu);
    li(c, a0, g.read32(c.r[v0].w[0] + 92u));
    target = g.read32(g.read32(c.r[a0].w[0] + 16u) + 28u);
    g.cycles(5);
    li(c, a1, 1u);
    co_await g.invoke(target, 0x00268F50u);
    g.cycles(2);
    li(c, a0, g.read32(self + 56u));
    co_await g.invoke(fn::dialogue_get_value_by_type_at_106_0025A140, 0x00268F58u);
    li(c, a0, g.read32(c.r[v0].w[0] + 476u));
    target = g.read32(g.read32(c.r[a0].w[0] + 16u) + 28u);
    g.cycles(5);
    li(c, a1, 1u);
    co_await g.invoke(target, 0x00268F6Cu);
    // Segundo panel.
    li(c, a0, g.read32(self + 40u) << 1);
    li(c, v0, 1u);
    li(c, a1, g.read32(self + 8u));
    li(c, v1, g.read32(self + 84u) + c.r[a0].w[0]);
    c.r[v1].sd[0] = i16(g.read16(c.r[v1].w[0]));
    g.cycles(9);
    const std::uint64_t second = word(c.r[a1].w[0] + 384u);
    const std::uint32_t two = u32(second);
    if (c.r[v1].d[0] == 1ull) {
        li(c, v0, 0x0046EF48u + c.r[a0].w[0]);
        g.cycles(5);
        c.r[v0].d[0] = g.read16(c.r[v0].w[0]);
    } else {
        li(c, v0, 5u);
        g.cycles(1);
    }
    c.r[v1].d[0] = c.r[v0].d[0] & 65535ull;
    li(c, v1, c.r[v1].w[0] << 2);
    li(c, v0, g.read32(g.read32(self + 12u) + c.r[v1].w[0]));
    g.write32(two + 160u, c.r[v0].w[0]);
    li(c, a0, g.read32(two + 160u));
    c.r[v0].d[0] = g.read16(c.r[a0].w[0] + 52u);
    g.cycles(10);
    c.f[0] = c.r[v0].w[0];
    g.cycles(3);
    const std::uint32_t wide = fp::cvt_s_w(c.f[0]);
    c.r[v0].d[0] = g.read16(c.r[a0].w[0] + 54u);
    g.cycles(3);
    c.f[0] = c.r[v0].w[0];
    g.cycles(3);
    const std::uint32_t tall = fp::cvt_s_w(c.f[0]);
    c.r[a0].d[0] = second;
    const std::uint32_t half = fp::ee::div(c.fcr31, wide, 0x40000000u);
    li(c, v1, f32(286.0f));
    li(c, v0, f32(502.0f));
    c.f[0] = fp::ee::sub(c.fcr31, 0x43800000u, half);
    g.write32(two + 32u, c.f[0]);
    c.f[12] = f32(502.0f);
    g.cycles(14);
    g.write32(two + 36u, f32(286.0f));
    co_await g.invoke(fn::sprite_set_depth_0014C5F0, 0x00269064u);
    c.f[12] = g.read32(self + 24u);
    g.cycles(3);
    li(c, a0, two + 192u);
    co_await g.invoke(fn::set_float_at_12_0015F010, 0x00269070u);
    g.write32(two + 172u, 0u);
    g.write32(two + 176u, 0u);
    g.write32(two + 180u, wide);
    g.write32(two + 184u, tall);
    g.write32(two + 164u, wide);
    g.write32(two + 168u, tall);
    target = g.read32(g.read32(two + 8u) + 36u);
    g.cycles(10);
    c.r[a0].d[0] = second;
    co_await g.invoke(target, 0x00269098u);
    li(c, v0, f32(550.0f));
    c.f[12] = f32(550.0f);
    g.cycles(5);
    li(c, a0, g.read32(self + 16u));
    co_await g.invoke(fn::sprite_set_depth_0014C5F0, 0x002690ACu);
    li(c, v0, g.read32(self + 16u));
    c.f[12] = g.read32(self + 36u);
    g.cycles(4);
    li(c, a0, c.r[v0].w[0] + 256u);
    co_await g.invoke(fn::set_float_at_12_0015F010, 0x002690BCu);
    li(c, a0, g.read32(self + 16u));
    target = g.read32(g.read32(c.r[a0].w[0] + 8u) + 36u);
    g.cycles(5);
    co_await g.invoke(target, 0x002690D0u);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_001917C0: anima la vista previa de a0 (+76 panel, +80 escala, +84 estado). Toma ancho y alto de la imagen
// del panel (+184, u16 +52/+54). Si el valor +1328 de +68 no es 0 baja +80 en 0.1 * paso (0x511710) hasta 0. Si
// es 0 atiende el estado: 0 o con +312 igual al u16 +1426 de +68 limpia +80; 2 pasa a 3; 3 sube +80 en
// 0.02 * paso hasta 1.0 y, si task_finish_state_after_2_frames_0013EE30 no da 1, llama a la virtual +40; 1 elige la imagen (+304 o +64), la
// guarda en +312, busca su textura por la tabla 0x465E30 y la pone en +184 del panel, deja +308 en 0, +84 en 2,
// +80 en 0 y, si task_finish_state_after_2_frames_0013EE30 da 1, llama a la virtual +44. Al final arma los vertices del panel (+160 en
// -ancho/2..ancho/2 y -alto/2, +188 en ancho-0.5 y alto-0.5), aplica la escala +80 a los cuatro bloques de +164
// con set_float_at_12_0015F010 y llama a la virtual +36 del panel.
Task mode_preview_scale_001917C0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = c.r[a0].w[0];
    std::uint32_t k1 = 0u;
    std::uint32_t k2 = 0u;
    std::uint32_t k3 = 0u;
    std::uint32_t k4 = 0u;
    li(c, v0, g.read32(self + menu_texturas_mezcladas::grupo_sprites));
    li(c, a0, g.read32(c.r[v0].w[0] + 184u));
    // lhu: el valor nunca es negativo, la rama de correccion sin signo no se toma.
    c.r[v0].d[0] = g.read16(c.r[a0].w[0] + 52u);
    g.cycles(11);
    c.f[0] = c.r[v0].w[0];
    g.cycles(3);
    const std::uint32_t wide = fp::cvt_s_w(c.f[0]);
    c.r[v0].d[0] = g.read16(c.r[a0].w[0] + 54u);
    g.cycles(3);
    c.f[0] = c.r[v0].w[0];
    g.cycles(3);
    const std::uint32_t tall = fp::cvt_s_w(c.f[0]);
    li(c, v1, g.read32(self + menu_texturas_mezcladas::contexto_menu));
    k4 = 0u;
    c.f[0] = g.read32(c.r[v1].w[0] + 1328u);
    fpu_compare(c, fp::key(k4) == fp::key(c.f[0]));
    g.cycles(6);
    // 0: sigue directo, 1: vuelve a 0x191890, 2: vuelve a 0x191894.
    int tail = 0;
    bool clear = false;
    if ((c.fcr31 & kFpuCondition) == 0u) {
        li(c, v0, 0x00510000u);
        li(c, v1, f32(0.1f));
        c.f[0] = g.read32(self + menu_texturas_mezcladas::alfa_vista_previa);
        k1 = g.read32(dato::paso_tiempo_combate);
        k2 = 0x3DCCCCCDu;
        c.facc = fp::ee::add(c.fcr31, k4, c.f[0]);
        c.f[0] = fp::ee::msub(c.fcr31, c.facc, k2, k1);
        fpu_compare(c, fp::key(c.f[0]) < fp::key(k4));
        g.cycles(11);
        g.write32(self + menu_texturas_mezcladas::alfa_vista_previa, c.f[0]);
        if ((c.fcr31 & kFpuCondition) != 0u) {
            g.write32(self + menu_texturas_mezcladas::alfa_vista_previa, k4);
            g.cycles(1);
        }
    } else {
        li(c, a0, g.read32(self + menu_texturas_mezcladas::estado_vista_previa));
        li(c, v0, 1u);
        g.cycles(4);
        tail = 1;
        if (c.r[a0].d[0] != estado_vista_previa::carga_imagen) {
            li(c, v0, 2u);
            g.cycles(3);
            if (c.r[a0].d[0] == estado_vista_previa::espera_cuadro) {
                li(c, v0, 3u);
                g.cycles(3);
                g.write32(self + menu_texturas_mezcladas::estado_vista_previa, estado_vista_previa::fundido_entrada);
            } else {
                g.cycles(2);
                if (c.r[a0].d[0] == estado_vista_previa::sin_vista_previa) {
                    clear = true;
                } else {
                    c.r[v0].d[0] = g.read16(c.r[v1].w[0] + 1426u);
                    li(c, v1, g.read32(self + menu_texturas_mezcladas::indice_imagen_mostrada));
                    g.cycles(4);
                    if (c.r[v1].d[0] == c.r[v0].d[0]) {
                        clear = true;
                    } else {
                        li(c, v0, 3u);
                        g.cycles(3);
                        if (c.r[a0].d[0] == estado_vista_previa::fundido_entrada) {
                            li(c, v0, 0x00510000u);
                            k1 = g.read32(self + menu_texturas_mezcladas::alfa_vista_previa);
                            li(c, a0, f32(0.02f));
                            k2 = g.read32(dato::paso_tiempo_combate);
                            li(c, v1, f32(1.0f));
                            k3 = 0x3CA3D70Au;
                            c.f[0] = f32(1.0f);
                            c.facc = fp::ee::add(c.fcr31, k4, k1);
                            k1 = fp::ee::madd(c.fcr31, c.facc, k3, k2);
                            fpu_compare(c, fp::key(k1) <= fp::key(c.f[0]));
                            g.cycles(14);
                            g.write32(self + menu_texturas_mezcladas::alfa_vista_previa, k1);
                            if ((c.fcr31 & kFpuCondition) == 0u) {
                                g.cycles(2);
                                g.write32(self + menu_texturas_mezcladas::alfa_vista_previa, c.f[0]);
                                co_await g.loop(0x00191A34u);
                            }
                            li(c, v0, g.read32(self + menu_texturas_mezcladas::grupo_sprites));
                            g.cycles(3);
                            li(c, a0, g.read32(c.r[v0].w[0] + sprite_vertices_girados::puntero_base_virtual));
                            co_await g.invoke(fn::task_finish_state_after_2_frames_0013EE30, 0x00191A40u);
                            li(c, v1, 1u);
                            g.cycles(3);
                            if (c.r[v0].d[0] != 1ull) {
                                li(c, a0, g.read32(self + menu_texturas_mezcladas::grupo_sprites));
                                const std::uint32_t target = g.read32(g.read32(c.r[a0].w[0] + sprite_vertices_girados::tabla_virtual) + 40u);
                                g.cycles(5);
                                co_await g.invoke(target, 0x00191A60u);
                                g.cycles(2);
                                li(c, v0, f32(2.0f));
                                tail = 2;
                            }
                        }
                    }
                }
            }
        } else {
            c.r[v0].d[0] = g.read8(self + menu_texturas_mezcladas::usar_imagen_forzada);
            g.cycles(3);
            if (c.r[v0].d[0] != 0ull) {
                g.cycles(2);
                li(c, v0, g.read32(self + menu_texturas_mezcladas::indice_imagen_forzada));
            } else {
                li(c, v0, g.read32(self + menu_texturas_mezcladas::indice_elegido));
                g.cycles(1);
            }
            g.write32(self + menu_texturas_mezcladas::indice_imagen_mostrada, c.r[v0].w[0]);
            li(c, t0, g.read32(self + menu_texturas_mezcladas::contexto_menu));
            c.r[v0].d[0] = c.r[v0].d[0] & 65535ull;
            const std::uint32_t row = g.read32(self + menu_texturas_mezcladas::fila_elegida);
            li(c, v1, g.read32(self + menu_texturas_mezcladas::grupo_sprites));
            li(c, a1, (c.r[v0].w[0] << 1) + c.r[t0].w[0]);
            c.r[a3].sd[0] = i16(g.read16(c.r[a1].w[0] + 1428u));
            li(c, a2, row * 5u);
            li(c, a1, (row * 25u + c.r[a3].w[0]) << 2);
            li(c, a0, g.read16(0x00465E30u + c.r[a1].w[0]));
            li(c, a0, g.read32((c.r[a0].w[0] << 2) + c.r[t0].w[0] + 796u));
            g.write32(c.r[v1].w[0] + 184u, c.r[a0].w[0]);
            g.write8(self + menu_texturas_mezcladas::usar_imagen_forzada, 0u);
            g.write32(self + menu_texturas_mezcladas::estado_vista_previa, estado_vista_previa::espera_cuadro);
            g.write32(self + menu_texturas_mezcladas::alfa_vista_previa, 0u);
            li(c, v0, g.read32(self + menu_texturas_mezcladas::grupo_sprites));
            g.cycles(29);
            li(c, a0, g.read32(c.r[v0].w[0] + sprite_vertices_girados::puntero_base_virtual));
            co_await g.invoke(fn::task_finish_state_after_2_frames_0013EE30, 0x00191AF4u);
            li(c, v1, 1u);
            g.cycles(3);
            if (c.r[v0].d[0] == 1ull) {
                li(c, a0, g.read32(self + menu_texturas_mezcladas::grupo_sprites));
                const std::uint32_t target = g.read32(g.read32(c.r[a0].w[0] + sprite_vertices_girados::tabla_virtual) + 44u);
                g.cycles(5);
                co_await g.invoke(target, 0x00191B14u);
                g.cycles(2);
            }
        }
    }
    if (clear) {
        g.cycles(2);
        g.write32(self + menu_texturas_mezcladas::alfa_vista_previa, 0u);
    }
    if (tail == 2) {
        co_await g.loop(0x00191894u);
    } else {
        if (tail == 1) {
            co_await g.loop(0x00191890u);
        }
        li(c, v0, f32(2.0f));
        g.cycles(1);
    }
    // Vertices del panel.
    const std::uint32_t two = 0x40000000u;
    li(c, v1, g.read32(self + menu_texturas_mezcladas::grupo_sprites));
    const std::uint32_t w2 = fp::ee::mul(c.fcr31, two, wide);
    li(c, v0, f32(0.5f));
    const std::uint32_t left = fp::ee::div(c.fcr31, w2 ^ fp::kSign, two);
    const std::uint32_t right = fp::ee::div(c.fcr31, w2, two);
    const std::uint32_t top = fp::ee::mul(c.fcr31, two, tall) ^ fp::kSign;
    c.f[0] = fp::ee::sub(c.fcr31, wide, 0x3F000000u);
    const std::uint32_t low = fp::ee::sub(c.fcr31, tall, 0x3F000000u);
    struct Put { std::uint32_t base; std::uint32_t off; std::uint32_t val; };
    const Put puts[12] = {{160u, 0u, left}, {160u, 16u, right}, {160u, 8u, left}, {160u, 24u, right},
                          {160u, 4u, top}, {160u, 20u, top}, {160u, 12u, 0u}, {160u, 28u, 0u},
                          {188u, 12u, low}, {188u, 16u, c.f[0]}, {188u, 24u, c.f[0]}, {188u, 28u, low}};
    for (const Put &p : puts) {
        li(c, v0, g.read32(g.read32(self + menu_texturas_mezcladas::grupo_sprites) + p.base));
        g.write32(c.r[v0].w[0] + p.off, p.val);
    }
    li(c, v0, g.read32(self + menu_texturas_mezcladas::grupo_sprites));
    li(c, a0, g.read32(c.r[v0].w[0] + 164u));
    g.cycles(52);
    c.f[12] = g.read32(self + menu_texturas_mezcladas::alfa_vista_previa);
    co_await g.invoke(fn::set_float_at_12_0015F010, 0x00191964u);
    li(c, v0, g.read32(self + menu_texturas_mezcladas::grupo_sprites));
    c.f[12] = g.read32(self + menu_texturas_mezcladas::alfa_vista_previa);
    li(c, v0, g.read32(c.r[v0].w[0] + 164u));
    g.cycles(5);
    li(c, a0, c.r[v0].w[0] + 16u);
    co_await g.invoke(fn::set_float_at_12_0015F010, 0x00191978u);
    li(c, v0, g.read32(self + menu_texturas_mezcladas::grupo_sprites));
    c.f[12] = g.read32(self + menu_texturas_mezcladas::alfa_vista_previa);
    li(c, v0, g.read32(c.r[v0].w[0] + 164u));
    g.cycles(5);
    li(c, a0, c.r[v0].w[0] + 32u);
    co_await g.invoke(fn::set_float_at_12_0015F010, 0x0019198Cu);
    li(c, v0, g.read32(self + menu_texturas_mezcladas::grupo_sprites));
    c.f[12] = g.read32(self + menu_texturas_mezcladas::alfa_vista_previa);
    li(c, v0, g.read32(c.r[v0].w[0] + 164u));
    g.cycles(5);
    li(c, a0, c.r[v0].w[0] + 48u);
    co_await g.invoke(fn::set_float_at_12_0015F010, 0x001919A0u);
    li(c, a0, g.read32(self + menu_texturas_mezcladas::grupo_sprites));
    const std::uint32_t target = g.read32(g.read32(c.r[a0].w[0] + sprite_vertices_girados::tabla_virtual) + 36u);
    g.cycles(5);
    co_await g.invoke(target, 0x001919B4u);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

Task mode_slots_build_273860(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = c.r[a0].w[0];
    const std::uint64_t source = c.r[a2].d[0];
    const std::uint64_t list = c.r[a1].d[0];
    const std::uint32_t sp0 = c.r[sp].w[0];
    g.write32(self + 76u, c.r[a3].w[0]);
    // Llamada virtual: tabla en self+56, entrada +84 (devuelve la cantidad).
    const std::uint32_t count_fn = g.read32(g.read32(self + 56u) + 84u);
    g.cycles(18);
    co_await g.invoke(count_fn, 0x002738A8u);
    const std::uint64_t count = c.r[v0].d[0];
    li(c, v0, u32(count) << 6);
    g.cycles(5);
    li(c, a0, c.r[v0].w[0] + 16u);
    co_await g.invoke(fn::operator_new_array_00100480, 0x002738BCu);
    g.cycles(2);
    std::uint64_t array = c.r[v0].d[0];
    if (array != 0ull) {
        li(c, a1, 0x0014D5C0u);
        li(c, a2, 0x0014D560u);
        c.r[a0].d[0] = array;
        li(c, a3, 64u);
        g.cycles(9);
        c.r[t0].d[0] = count;
        co_await g.invoke(fn::construct_new_array_001022A0, 0x002738E8u);
        array = c.r[v0].d[0];
        g.cycles(1);
    }
    li(c, a0, sp0 + 160u);
    g.cycles(3);
    g.write32(self + 84u, u32(array));
    co_await g.invoke(fn::file_request_construct_00154D40, 0x002738F8u);
    // Lector en la pila: sp+176 = 0x004BA650, sp+180 / sp+184 punteros, sp+188..195 en cero.
    li(c, v0, dato::tv_peticion_archivo);
    c.r[a1].d[0] = list;
    g.write32(sp0 + 176u, dato::tv_peticion_archivo);
    li(c, a0, sp0 + 160u);
    g.write32(sp0 + 188u, 0u);
    g.write16(sp0 + 192u, 0u);
    g.write16(sp0 + 194u, 0u);
    g.write32(sp0 + 180u, 0u);
    g.cycles(14);
    g.write32(sp0 + 184u, 0u);
    co_await g.invoke(fn::request_bind_header_00153FE0, 0x00273930u);
    c.r[v0].d[0] = 0ull < count ? 1ull : 0ull;
    g.cycles(3);
    if (c.r[v0].d[0] != 0ull) {
        std::uint64_t index = 0ull;
        std::uint32_t offset = 0u;
        g.cycles(1);
        for (;;) {
            li(c, v1, g.read32(sp0 + 180u));
            li(c, a1, u32(index) << 2);
            li(c, a0, g.read32(self + 84u));
            c.r[a2].d[0] = source;
            li(c, v0, g.read32(sp0 + 184u));
            li(c, a3, 0xFFFFFFFFu);
            c.r[t0].d[0] = 0ull;
            li(c, v1, g.read32(c.r[v1].w[0] + c.r[a1].w[0]));
            li(c, a0, c.r[a0].w[0] + offset);
            g.cycles(12);
            li(c, a1, c.r[v0].w[0] + c.r[v1].w[0]);
            co_await g.invoke(fn::call_0014cfd0_0014cd50_0014CFD0, 0x002739B4u);
            index = word(u32(index) + 1u);
            c.r[v0].d[0] = index < count ? 1ull : 0ull;
            g.cycles(4);
            offset += 64u;
            if (c.r[v0].d[0] == 0ull) {
                break;
            }
            co_await g.loop(0x00273984u);
        }
        g.cycles(2);
        co_await g.loop(0x0027393Cu);
    }
    g.cycles(2);
    li(c, a0, sp0 + 160u);
    li(c, v0, dato::tv_peticion_archivo);
    g.cycles(4);
    g.write32(sp0 + 176u, dato::tv_peticion_archivo);
    co_await g.invoke(fn::clear_fields_then_154ca0_00154110, 0x002739DCu);
    li(c, a0, sp0 + 160u);
    g.cycles(3);
    c.r[a1].d[0] = 0ull;
    co_await g.invoke(fn::file_request_destruct_00154CD0, 0x002739E8u);
    g.cycles(2);
    co_await g.loop(0x00273944u);
    // 464 bytes por entrada: ((n*8 - n)*4 + n)*16.
    li(c, v0, u32(count) * 464u);
    g.cycles(7);
    li(c, a0, c.r[v0].w[0] + 16u);
    co_await g.invoke(fn::operator_new_array_00100480, 0x00273960u);
    g.cycles(2);
    std::uint64_t panels = c.r[v0].d[0];
    if (panels != 0ull) {
        li(c, a1, 0x003AFFA0u);
        li(c, a2, 0x003AFE90u);
        c.r[a0].d[0] = panels;
        li(c, a3, 464u);
        g.cycles(9);
        c.r[t0].d[0] = count;
        co_await g.invoke(fn::construct_new_array_001022A0, 0x00273A14u);
        g.cycles(2);
        panels = c.r[v0].d[0];
        co_await g.loop(0x00273968u);
    }
    c.r[v1].d[0] = 0ull < count ? 1ull : 0ull;
    g.write32(self + 80u, u32(panels));
    g.cycles(4);
    if (c.r[v1].d[0] != 0ull) {
        std::uint64_t index = 0ull;
        std::uint32_t small = 0u;
        std::uint32_t big = 0u;
        g.cycles(2);
        for (;;) {
            li(c, v1, g.read32(self + 84u));
            li(c, a1, 8u);
            li(c, v0, g.read32(self + 80u));
            li(c, a2, 1u);
            const std::uint32_t image = c.r[v1].w[0] + small;
            g.cycles(7);
            li(c, a0, c.r[v0].w[0] + big);
            co_await g.invoke(fn::init_slots_003AFE00, 0x00273A40u);
            li(c, v0, g.read32(self + 80u) + big);
            c.f[12] = 0u;
            g.write32(c.r[v0].w[0] + 160u, image);
            li(c, v0, g.read32(self + 80u) + big);
            g.cycles(8);
            li(c, a0, c.r[v0].w[0] + 192u);
            co_await g.invoke(fn::set_float_at_12_0015F010, 0x00273A60u);
            // lhu: el valor nunca es negativo, la rama de correccion sin signo no se toma.
            // Ancho y alto de la imagen (u16 en +52/+54) a flotante en +164/+168 y +180/+184.
            c.r[v0].d[0] = g.read16(image + 52u);
            g.cycles(3);
            c.f[0] = c.r[v0].w[0];
            g.cycles(3);
            c.f[0] = fp::cvt_s_w(c.f[0]);
            li(c, v0, g.read32(self + 80u) + big);
            g.write32(c.r[v0].w[0] + 164u, c.f[0]);
            c.r[v0].d[0] = g.read16(image + 54u);
            g.cycles(6);
            c.f[0] = c.r[v0].w[0];
            g.cycles(3);
            c.f[0] = fp::cvt_s_w(c.f[0]);
            li(c, v0, g.read32(self + 80u) + big);
            g.write32(c.r[v0].w[0] + 168u, c.f[0]);
            li(c, v0, g.read32(self + 80u) + big);
            g.write32(c.r[v0].w[0] + 172u, 0u);
            li(c, v0, g.read32(self + 80u) + big);
            g.write32(c.r[v0].w[0] + 176u, 0u);
            c.r[v0].d[0] = g.read16(image + 52u);
            g.cycles(12);
            c.f[0] = c.r[v0].w[0];
            g.cycles(3);
            c.f[0] = fp::cvt_s_w(c.f[0]);
            li(c, v0, g.read32(self + 80u) + big);
            g.write32(c.r[v0].w[0] + 180u, c.f[0]);
            c.r[v0].d[0] = g.read16(image + 54u);
            g.cycles(6);
            c.f[0] = c.r[v0].w[0];
            g.cycles(3);
            c.f[0] = fp::cvt_s_w(c.f[0]);
            li(c, v0, g.read32(self + 80u) + big);
            g.write32(c.r[v0].w[0] + 184u, c.f[0]);
            li(c, v0, g.read32(self + 80u));
            g.cycles(6);
            li(c, a0, c.r[v0].w[0] + big);
            co_await g.invoke(fn::member_48_mode_0_1_bis_0014C6E0, 0x00273B84u);
            // Llamadas virtuales del panel: tabla en +8, entradas +36 y +40.
            li(c, v0, g.read32(self + 80u));
            li(c, a0, c.r[v0].w[0] + big);
            const std::uint32_t show_fn = g.read32(g.read32(c.r[a0].w[0] + 8u) + 36u);
            g.cycles(6);
            co_await g.invoke(show_fn, 0x00273B9Cu);
            li(c, v0, g.read32(self + 80u));
            li(c, a0, c.r[v0].w[0] + big);
            const std::uint32_t update_fn = g.read32(g.read32(c.r[a0].w[0] + 8u) + 40u);
            g.cycles(6);
            co_await g.invoke(update_fn, 0x00273BB4u);
            index = word(u32(index) + 1u);
            small += 64u;
            c.r[v1].d[0] = index < count ? 1ull : 0ull;
            g.cycles(5);
            big += 464u;
            if (c.r[v1].d[0] == 0ull) {
                break;
            }
            co_await g.loop(0x00273A24u);
        }
        g.cycles(2);
        co_await g.loop(0x00273978u);
    }
    g.cycles(13);
    co_return c.r[v0].d[0];
}

Task mode_stream_slots_273070(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self64 = c.r[a0].d[0];
    const std::uint32_t self = c.r[a0].w[0];
    const std::uint32_t sp0 = c.r[sp].w[0];
    c.r[v1].sd[0] = i16(g.read16(self + 88u));
    g.cycles(11);
    if (c.r[v1].d[0] == 0ull) {
        g.cycles(9);
        co_return c.r[v0].d[0];
    }
    // Tiempo: +96 = valor anterior de +92; +92 no baja de cero y avanza con 0x00511710.
    std::uint32_t k1 = g.read32(self + 92u);
    c.f[0] = 0u;
    g.write32(self + 96u, k1);
    k1 = g.read32(self + 92u);
    fpu_compare(c, fp::key(k1) < fp::key(c.f[0]));
    g.cycles(8);
    if ((c.fcr31 & kFpuCondition) != 0) {
        g.cycles(2);
        g.write32(self + 92u, c.f[0]);
        co_await g.loop(0x002730BCu);
    }
    li(c, v1, 0x00510000u);
    c.f[0] = g.read32(dato::paso_tiempo_combate);
    k1 = g.read32(self + 92u);
    li(c, v1, 1u);
    c.f[0] = fp::ee::add(c.fcr31, k1, c.f[0]);
    g.write32(self + 92u, c.f[0]);
    c.r[a0].sd[0] = i16(g.read16(self + 88u));
    g.cycles(9);
    if (c.r[a0].d[0] == c.r[v1].d[0]) {
        // Tres ranuras de 8 bytes (+100 flujo, +104 estado); tabla de tiempos en 0x0046F110.
        std::int64_t index = 0;
        std::uint32_t entry = 0x0046F110u;
        std::uint32_t slot = self;
        g.cycles(4);
        for (;;) {
            const std::uint32_t time_fn = g.read32(g.read32(self + tarea_menu_con_capa::tabla_virtual) + 116u);
            g.cycles(4);
            c.r[a0].d[0] = self64;
            co_await g.invoke(time_fn, 0x00273178u);
            c.r[v1].sd[0] = i16(g.read16(entry));
            li(c, v0, f32(100.0f));
            std::uint32_t k2 = 0x42C80000u;
            const std::uint32_t k3 = fp::cvt_s_w(c.r[v1].w[0]);
            k1 = g.read32(self + 96u);
            k2 = fp::ee::sub(c.fcr31, k3, k2);
            k2 = fp::ee::add(c.fcr31, k2, c.f[0]);
            fpu_compare(c, fp::key(k2) <= fp::key(k1));
            g.cycles(12);
            if ((c.fcr31 & kFpuCondition) == 0) {
                c.f[0] = g.read32(self + 92u);
                fpu_compare(c, fp::key(k2) <= fp::key(c.f[0]));
                g.cycles(4);
                if ((c.fcr31 & kFpuCondition) != 0) {
                    g.cycles(2);
                    const std::uint64_t voice = g.read16(c.r[gp].w[0] - gp_::idioma_voces);
                    co_await g.invoke(fn::get_game_001363C0, 0x002731C0u);
                    g.cycles(2);
                    co_await g.invoke(fn::get_game_001363C0, 0x002731C8u);
                    c.r[a2].d[0] = voice;
                    const std::uint64_t player = word(g.read32(c.r[v0].w[0] + juego::reproductor_flujos));
                    li(c, a0, g.read32(entry + 4u));
                    g.cycles(6);
                    li(c, a1, 0x0046F0F0u);
                    co_await g.invoke(fn::file_id_variant_00154200, 0x002731E0u);
                    c.r[a0].d[0] = player;
                    g.cycles(3);
                    c.r[a1].d[0] = c.r[v0].d[0];
                    co_await g.invoke(fn::stream_player_play_file_001CEAA0, 0x002731ECu);
                    g.write32(slot + 100u, c.r[v0].w[0]);
                    g.write16(slot + 104u, 0u);
                    g.cycles(3);
                }
            }
            index += 1;
            c.r[v0].d[0] = index < 3 ? 1ull : 0ull;
            entry += 8u;
            g.cycles(5);
            slot += 8u;
            if (c.r[v0].d[0] == 0ull) {
                break;
            }
            co_await g.loop(0x00273168u);
        }
        index = 0;
        entry = 0x0046F110u;
        slot = self;
        g.cycles(4);
        for (;;) {
            const std::uint32_t time_fn = g.read32(g.read32(self + tarea_menu_con_capa::tabla_virtual) + 116u);
            g.cycles(4);
            c.r[a0].d[0] = self64;
            co_await g.invoke(time_fn, 0x0027322Cu);
            c.r[v1].sd[0] = i16(g.read16(entry));
            k1 = g.read32(self + 96u);
            std::uint32_t k2 = fp::cvt_s_w(c.r[v1].w[0]);
            k2 = fp::ee::add(c.fcr31, k2, c.f[0]);
            fpu_compare(c, fp::key(k2) <= fp::key(k1));
            g.cycles(9);
            if ((c.fcr31 & kFpuCondition) == 0) {
                c.f[0] = g.read32(self + 92u);
                fpu_compare(c, fp::key(k2) <= fp::key(c.f[0]));
                g.cycles(4);
                if ((c.fcr31 & kFpuCondition) != 0) {
                    g.cycles(2);
                    const std::uint64_t stream = word(g.read32(slot + 100u));
                    co_await g.invoke(fn::get_game_001363C0, 0x00273268u);
                    g.cycles(2);
                    co_await g.invoke(fn::get_game_001363C0, 0x00273270u);
                    g.cycles(2);
                    const std::uint64_t player = word(g.read32(c.r[v0].w[0] + juego::reproductor_flujos));
                    if (i64(stream) >= 0) {
                        li(c, v0, f32(1.0f));
                        c.r[a0].d[0] = player;
                        c.f[12] = f32(1.0f);
                        g.cycles(5);
                        c.r[a1].d[0] = stream;
                        co_await g.invoke(fn::stream_set_volume_scaled_001CE930, 0x002732B0u);
                        // Entradas de 40 bytes en la tabla de player+4.
                        li(c, v0, g.read32(u32(player) + 4u));
                        li(c, v1, u32(stream) * 40u);
                        c.r[a1].d[0] = 0ull;
                        c.f[12] = 0u;
                        g.cycles(8);
                        li(c, a0, c.r[v0].w[0] + c.r[v1].w[0]);
                        co_await g.invoke(fn::stream_fade_001CF5B0, 0x002732D0u);
                        g.cycles(2);
                        co_await g.loop(0x00273278u);
                    }
                    li(c, v1, 1u);
                    g.write16(slot + 104u, 1u);
                    g.cycles(2);
                }
            }
            index += 1;
            c.r[v1].d[0] = index < 3 ? 1ull : 0ull;
            entry += 8u;
            g.cycles(5);
            slot += 8u;
            if (c.r[v1].d[0] == 0ull) {
                break;
            }
            co_await g.loop(0x0027321Cu);
        }
        g.cycles(2);
        co_await g.loop(0x002730E4u);
    } else {
        g.cycles(1);
    }
    std::uint32_t slot = self;
    std::int64_t index = 0;
    g.cycles(1);
    for (;;) {
        c.r[a0].sd[0] = i16(g.read16(slot + 104u));
        li(c, v1, 1u);
        g.cycles(4);
        if (c.r[a0].d[0] == c.r[v1].d[0]) {
            // Estado 1: si el flujo termino (stream_busy_001CF330 da 0) se detiene y la ranura queda en -1.
            g.cycles(2);
            co_await g.invoke(fn::get_game_001363C0, 0x002732E0u);
            g.cycles(2);
            co_await g.invoke(fn::get_game_001363C0, 0x002732E8u);
            li(c, a0, g.read32(slot + 100u));
            g.cycles(3);
            li(c, v1, g.read32(c.r[v0].w[0] + juego::reproductor_flujos));
            if (c.r[a0].sd[0] >= 0) {
                li(c, v0, g.read32(c.r[v1].w[0] + 4u));
                li(c, v1, c.r[a0].w[0] * 40u);
                g.cycles(6);
                li(c, a0, c.r[v0].w[0] + c.r[v1].w[0]);
                co_await g.invoke(fn::stream_busy_001CF330, 0x0027330Cu);
                g.cycles(2);
                c.r[v1].d[0] = c.r[v0].d[0];
            } else {
                c.r[v1].d[0] = 0ull;
                g.cycles(1);
            }
            c.r[v1].d[0] &= 255ull;
            g.cycles(3);
            if (c.r[v1].d[0] != 0ull) {
                co_await g.loop(0x00273138u);
            } else {
                g.write32(sp0 + 124u, 0u);
                g.cycles(3);
                const std::uint64_t stream = word(g.read32(slot + 100u));
                co_await g.invoke(fn::get_game_001363C0, 0x00273330u);
                g.cycles(2);
                co_await g.invoke(fn::get_game_001363C0, 0x00273338u);
                g.cycles(2);
                li(c, v1, g.read32(c.r[v0].w[0] + juego::reproductor_flujos));
                if (i64(stream) >= 0) {
                    li(c, v0, g.read32(c.r[v1].w[0] + 4u));
                    li(c, a1, sp0 + 124u);
                    li(c, v1, u32(stream) * 40u);
                    g.cycles(7);
                    li(c, a0, c.r[v0].w[0] + c.r[v1].w[0]);
                    co_await g.invoke(fn::update_fade_001CF3B0, 0x0027336Cu);
                    g.cycles(2);
                    li(c, v1, 0xFFFFFFFFu);
                    co_await g.loop(0x00273344u);
                } else {
                    li(c, v1, 0xFFFFFFFFu);
                    g.cycles(1);
                }
                g.write16(slot + 104u, u16(c.r[v1].w[0]));
                g.cycles(3);
                g.write32(slot + 100u, c.r[v1].w[0]);
                co_await g.loop(0x00273138u);
            }
        } else {
            g.cycles(2);
            if (c.r[a0].d[0] == 0ull) {
                c.r[a0].sd[0] = i16(g.read16(self + 88u));
                li(c, v1, 2u);
                g.cycles(4);
                if (c.r[a0].d[0] == c.r[v1].d[0]) {
                    g.write32(sp0 + 120u, 0u);
                    g.cycles(3);
                    const std::uint64_t stream = word(g.read32(slot + 100u));
                    co_await g.invoke(fn::get_game_001363C0, 0x0027311Cu);
                    g.cycles(2);
                    co_await g.invoke(fn::get_game_001363C0, 0x00273124u);
                    g.cycles(2);
                    li(c, v1, g.read32(c.r[v0].w[0] + juego::reproductor_flujos));
                    if (i64(stream) >= 0) {
                        li(c, v0, g.read32(c.r[v1].w[0] + 4u));
                        li(c, a1, sp0 + 120u);
                        li(c, v1, u32(stream) * 40u);
                        g.cycles(7);
                        li(c, a0, c.r[v0].w[0] + c.r[v1].w[0]);
                        co_await g.invoke(fn::update_fade_001CF3B0, 0x00273390u);
                        g.cycles(2);
                        li(c, v1, 0xFFFFFFFFu);
                        co_await g.loop(0x00273130u);
                    } else {
                        li(c, v1, 0xFFFFFFFFu);
                        g.cycles(1);
                    }
                    g.write16(slot + 104u, u16(c.r[v1].w[0]));
                    g.write32(slot + 100u, c.r[v1].w[0]);
                    g.cycles(2);
                }
            }
        }
        index += 1;
        c.r[v1].d[0] = index < 3 ? 1ull : 0ull;
        g.cycles(4);
        slot += 8u;
        if (c.r[v1].d[0] == 0ull) {
            break;
        }
        co_await g.loop(0x002730E8u);
    }
    g.cycles(10);
    co_return c.r[v0].d[0];
}

Task mode_intro_states_2699a0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = c.r[a0].w[0];
    std::uint32_t k20 = c.f[12];
    li(c, v0, 51u);
    c.r[v1].d[0] = g.read16(self + 116u);
    g.cycles(12);
    // Estado en +116: 51 desvanece, 0..4 animan, 50 y otros solo actualizan los paneles.
    bool skip_reset = false;
    if (c.r[v1].d[0] == 51ull) {
        std::uint32_t k1 = g.read32(self + 112u);
        c.r[v0].d[0] = word(0x3BA3D70Au);
        c.f[0] = 0u;
        const std::uint32_t k2 = 0x3BA3D70Au;
        c.facc = fp::ee::add(c.fcr31, c.f[0], k1);
        k1 = fp::ee::msub(c.fcr31, c.facc, k2, k20);
        fpu_compare(c, fp::key(k1) < fp::key(c.f[0]));
        g.cycles(10);
        g.write32(self + 112u, k1);
        if ((c.fcr31 & kFpuCondition) != 0) {
            g.cycles(2);
            g.write32(self + 112u, c.f[0]);
            co_await g.loop(0x00269C48u);
        }
        li(c, v0, g.read32(self + 108u));
        c.f[12] = g.read32(self + 112u);
        g.cycles(4);
        li(c, a0, c.r[v0].w[0] + 256u);
        co_await g.invoke(fn::set_float_at_12_0015F010, 0x00269C58u);
    } else {
        li(c, v0, 4u);
        g.cycles(3);
        bool common = true;
        if (c.r[v1].d[0] != 4ull) {
            li(c, v0, 3u);
            g.cycles(3);
            if (c.r[v1].d[0] != 3ull) {
                common = false;
                li(c, v0, 2u);
                g.cycles(3);
                if (c.r[v1].d[0] != 2ull) {
                    li(c, v0, 1u);
                    g.cycles(3);
                    bool run = true;
                    if (c.r[v1].d[0] != 1ull) {
                        g.cycles(2);
                        if (c.r[v1].d[0] != 0ull) {
                            g.cycles(2);
                            run = false;
                            skip_reset = true;
                        } else {
                            g.write32(self + 120u, 0u);
                            li(c, v0, g.read16(self + 116u) + 1u);
                            g.write16(self + 116u, u16(c.r[v0].w[0]));
                            g.cycles(4);
                        }
                    }
                    if (run) {
                        // Estado 1: +120 avanza con 0x3BC49BA6; escala en +104 segun t*t.
                        std::uint32_t k1 = g.read32(self + 120u);
                        c.r[v1].d[0] = word(0x3BC49BA6u);
                        li(c, v0, f32(0.5f));
                        const std::uint32_t k3 = 0u;
                        std::uint32_t k2 = 0x3BC49BA6u;
                        c.f[0] = f32(0.5f);
                        c.facc = fp::ee::add(c.fcr31, k3, k1);
                        k1 = fp::ee::madd(c.fcr31, c.facc, k2, k20);
                        const std::uint32_t k4 = fp::ee::mul(c.fcr31, k1, k1);
                        fpu_compare(c, fp::key(k4) < fp::key(c.f[0]));
                        g.cycles(14);
                        g.write32(self + 120u, k1);
                        if ((c.fcr31 & kFpuCondition) != 0) {
                            li(c, v1, f32(2.0f));
                            li(c, v0, g.read32(self + 104u));
                            c.f[0] = f32(2.0f);
                            c.f[0] = fp::ee::mul(c.fcr31, c.f[0], k4);
                            g.cycles(7);
                            g.write32(c.r[v0].w[0], c.f[0]);
                        } else {
                            k1 = fp::ee::sub(c.fcr31, k4, c.f[0]);
                            li(c, v1, f32(1.0f));
                            li(c, a0, f32(2.0f));
                            li(c, v0, g.read32(self + 104u));
                            c.f[0] = f32(1.0f);
                            k2 = 0x40000000u;
                            c.facc = fp::ee::add(c.fcr31, k3, c.f[0]);
                            c.f[0] = fp::ee::msub(c.fcr31, c.facc, k2, k1);
                            g.write32(c.r[v0].w[0], c.f[0]);
                            g.cycles(10);
                        }
                        li(c, v1, f32(1.0f));
                        li(c, v0, 0x3F4C0000u);
                        k1 = 0x3F800000u;
                        c.r[a0].d[0] = c.r[v0].d[0] | 52429ull;  // = 0.8f
                        k2 = c.r[a0].w[0];
                        li(c, v0, g.read32(self + 104u));
                        c.f[0] = fp::ee::sub(c.fcr31, k1, k4);
                        c.f[0] = fp::ee::mul(c.fcr31, k2, c.f[0]);
                        g.write32(c.r[v0].w[0] + 4u, c.f[0]);
                        c.f[0] = g.read32(self + 120u);
                        fpu_compare(c, fp::key(c.f[0]) <= fp::key(k1));
                        g.cycles(13);
                        if ((c.fcr31 & kFpuCondition) == 0) {
                            li(c, v0, g.read32(self + 104u));
                            g.write32(c.r[v0].w[0], k1);
                            li(c, v0, g.read32(self + 100u));
                            li(c, a0, g.read32(c.r[v0].w[0] + 12u));
                            const std::uint32_t show_fn = g.read32(g.read32(c.r[a0].w[0] + 16u) + 28u);
                            g.cycles(8);
                            li(c, a1, 1u);
                            co_await g.invoke(show_fn, 0x00269AF0u);
                            g.write32(self + 120u, 0u);
                            li(c, v0, g.read16(self + 116u) + 1u);
                            g.cycles(5);
                            g.write16(self + 116u, u16(c.r[v0].w[0]));
                        }
                    }
                } else {
                    // Estado 2: espera hasta que +120 llegue a 30.0.
                    std::uint32_t k1 = g.read32(self + 120u);
                    li(c, v0, f32(30.0f));
                    c.f[0] = f32(30.0f);
                    k1 = fp::ee::add(c.fcr31, k1, k20);
                    fpu_compare(c, fp::key(k1) < fp::key(c.f[0]));
                    g.cycles(8);
                    g.write32(self + 120u, k1);
                    if ((c.fcr31 & kFpuCondition) == 0) {
                        li(c, v0, g.read16(self + 116u) + 1u);
                        g.cycles(4);
                        g.write16(self + 116u, u16(c.r[v0].w[0]));
                    }
                }
            } else {
                // Estado 3: oculta los objetos de +100 (+396) y +108 (+12), escala +104+48 = 1.0.
                g.write32(self + 120u, 0u);
                li(c, v0, g.read32(self + 100u));
                li(c, a0, g.read32(c.r[v0].w[0] + 396u));
                const std::uint32_t hide_fn = g.read32(g.read32(c.r[a0].w[0] + 16u) + 28u);
                g.cycles(7);
                c.r[a1].d[0] = 0ull;
                co_await g.invoke(hide_fn, 0x00269B50u);
                li(c, v0, g.read32(self + 104u));
                li(c, v1, f32(1.0f));
                g.write32(c.r[v0].w[0] + 48u, f32(1.0f));
                li(c, v0, g.read32(self + 108u));
                li(c, a0, g.read32(c.r[v0].w[0] + 12u));
                const std::uint32_t hide2_fn = g.read32(g.read32(c.r[a0].w[0] + 16u) + 28u);
                g.cycles(9);
                c.r[a1].d[0] = 0ull;
                co_await g.invoke(hide2_fn, 0x00269B74u);
                li(c, v0, g.read16(self + 116u) + 1u);
                g.write16(self + 116u, u16(c.r[v0].w[0]));
                g.cycles(3);
            }
        }
        if (common) {
            // Estados 3 y 4: +112 sube con 0.1*paso hasta 1.0; +120 escala +104+52 por 3.2.
            li(c, v1, 0x3DCC0000u);
            li(c, v0, f32(1.0f));
            c.r[v1].d[0] |= 52429ull;
            std::uint32_t k1 = c.r[v1].w[0];
            c.f[0] = f32(1.0f);
            k20 = fp::ee::mul(c.fcr31, k1, k20);
            k1 = g.read32(self + 112u);
            k1 = fp::ee::add(c.fcr31, k1, k20);
            fpu_compare(c, fp::key(k1) <= fp::key(c.f[0]));
            g.cycles(12);
            g.write32(self + 112u, k1);
            if ((c.fcr31 & kFpuCondition) == 0) {
                g.cycles(2);
                g.write32(self + 112u, c.f[0]);
                co_await g.loop(0x00269BB0u);
            }
            li(c, v0, g.read32(self + 108u));
            c.f[12] = g.read32(self + 112u);
            g.cycles(4);
            li(c, a0, c.r[v0].w[0] + 256u);
            co_await g.invoke(fn::set_float_at_12_0015F010, 0x00269BC0u);
            std::uint32_t k2 = g.read32(self + 120u);
            li(c, v0, 0x404C0000u);
            c.r[v1].d[0] = c.r[v0].d[0] | 52429ull;  // = 3.2f
            li(c, v0, f32(1.0f));
            c.f[0] = f32(1.0f);
            k1 = c.r[v1].w[0];
            k2 = fp::ee::add(c.fcr31, k2, k20);
            g.write32(self + 120u, k2);
            li(c, v0, g.read32(self + 104u));
            k1 = fp::ee::mul(c.fcr31, k1, k2);
            g.write32(c.r[v0].w[0] + 52u, k1);
            k1 = g.read32(self + 120u);
            fpu_compare(c, fp::key(k1) <= fp::key(c.f[0]));
            g.cycles(15);
            if ((c.fcr31 & kFpuCondition) == 0) {
                li(c, v0, g.read32(self + 100u));
                li(c, a0, g.read32(c.r[v0].w[0] + 396u));
                const std::uint32_t show_fn = g.read32(g.read32(c.r[a0].w[0] + 16u) + 28u);
                g.cycles(6);
                li(c, a1, 1u);
                co_await g.invoke(show_fn, 0x00269C14u);
                li(c, v0, 50u);
                g.cycles(3);
                g.write16(self + 116u, 50u);
            }
        }
    }
    if (!skip_reset) {
        g.cycles(1);
    }
    // Dos paneles: +100 (384 bytes) y +104 (48 bytes por entrada).
    std::int64_t index = 0;
    std::uint32_t panel_off = 0u;
    std::uint32_t data_off = 0u;
    g.cycles(2);
    for (;;) {
        li(c, v0, f32(2.0f));
        li(c, v1, g.read32(self + 100u));
        const std::uint32_t k4 = 0x40000000u;
        c.f[0] = 0u;
        li(c, v0, g.read32(self + 104u));
        li(c, v1, c.r[v1].w[0] + panel_off);
        li(c, v0, c.r[v0].w[0] + data_off);
        const std::uint32_t panel = c.r[v1].w[0];
        const std::uint32_t data = c.r[v0].w[0];
        std::uint32_t k3 = g.read32(data + 32u);
        std::uint32_t k2 = g.read32(data + 4u);
        std::uint32_t k1 = g.read32(data + 16u);
        k2 = fp::ee::mul(c.fcr31, k2, k3);
        k2 = fp::ee::div(c.fcr31, k2, k4);
        k1 = fp::ee::sub(c.fcr31, k1, k2);
        g.write32(panel + 32u, k1);
        k3 = g.read32(data + 36u);
        k2 = g.read32(data + 4u);
        k1 = g.read32(data + 20u);
        k2 = fp::ee::mul(c.fcr31, k2, k3);
        k2 = fp::ee::div(c.fcr31, k2, k4);
        k1 = fp::ee::sub(c.fcr31, k1, k2);
        g.write32(panel + 36u, k1);
        k2 = g.read32(data + 32u);
        k1 = g.read32(data + 4u);
        k1 = fp::ee::mul(c.fcr31, k1, k2);
        g.write32(panel + 164u, k1);
        k2 = g.read32(data + 36u);
        k1 = g.read32(data + 4u);
        k1 = fp::ee::mul(c.fcr31, k1, k2);
        g.write32(panel + 168u, k1);
        c.f[12] = g.read32(data);
        fpu_compare(c, fp::key(c.f[12]) < fp::key(c.f[0]));
        g.cycles(33);
        if ((c.fcr31 & kFpuCondition) != 0) {
            li(c, a0, panel + 192u);
            g.cycles(3);
            c.f[12] = c.f[0];
            co_await g.invoke(fn::set_float_at_12_0015F010, 0x00269D54u);
            g.cycles(2);
            co_await g.loop(0x00269CF0u);
        } else {
            g.cycles(2);
            li(c, a0, panel + 192u);
            co_await g.invoke(fn::set_float_at_12_0015F010, 0x00269CF0u);
        }
        li(c, v0, g.read32(self + 100u));
        li(c, a0, c.r[v0].w[0] + panel_off);
        const std::uint32_t update_fn = g.read32(g.read32(c.r[a0].w[0] + 8u) + 36u);
        g.cycles(6);
        co_await g.invoke(update_fn, 0x00269D08u);
        index += 1;
        panel_off += 384u;
        c.r[v0].d[0] = index < 2 ? 1ull : 0ull;
        g.cycles(5);
        data_off += 48u;
        if (c.r[v0].d[0] == 0ull) {
            break;
        }
        co_await g.loop(0x00269C64u);
    }
    li(c, a0, g.read32(self + 108u));
    const std::uint32_t last_fn = g.read32(g.read32(c.r[a0].w[0] + 8u) + 36u);
    g.cycles(5);
    co_await g.invoke(last_fn, 0x00269D30u);
    g.cycles(10);
    co_return c.r[v0].d[0];
}

// FUN_00267CB0: libera todo lo de la pantalla: los dos globales gp-28984 y gp-28980, los objetos de +72, +124,
// +100 (release_all_0026F9A0 y dos delete_if_flag_00223500), +104 (con sus hijos), +108, +112, +116, +272 (arreglo), +280, +120
// (destroy_new_array_00101F90 con 0x0014D8A0), los 6 de +76, los 18 de +128, los 12 de +200 y el de +344; deja todo en cero.
Task mode_screen_release_267cb0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = c.r[a0].w[0];
    g.write32(self + 356u, 0u);
    li(c, a0, g.read32(c.r[gp].w[0] - gp_::puntero_recurso_modelos_seleccion));
    g.cycles(11);
    if (c.r[a0].d[0] != 0ull) {
        const std::uint32_t fn = g.read32(g.read32(c.r[a0].w[0] + 32u) + 8u);
        g.cycles(4);
        co_await g.invoke(fn, 0x00267CECu, c.r[a0].d[0], 1u);
    }
    li(c, a0, g.read32(c.r[gp].w[0] - gp_::puntero_recursos_seleccion_modo));
    g.cycles(3);
    g.write32(c.r[gp].w[0] - gp_::puntero_recurso_modelos_seleccion, 0u);
    if (c.r[a0].d[0] != 0ull) {
        const std::uint32_t fn = g.read32(g.read32(c.r[a0].w[0] + 32u) + 8u);
        g.cycles(4);
        co_await g.invoke(fn, 0x00267D08u, c.r[a0].d[0], 1u);
    }
    g.write32(c.r[gp].w[0] - gp_::puntero_recursos_seleccion_modo, 0u);
    li(c, a0, g.read32(self + pantalla_seleccion_modo::peticion_recursos));
    g.cycles(4);
    if (c.r[a0].d[0] != 0ull) {
        const std::uint32_t fn = g.read32(g.read32(c.r[a0].w[0] + 16u) + 8u);
        g.cycles(4);
        co_await g.invoke(fn, 0x00267D28u, c.r[a0].d[0], 1u);
    }
    g.write32(self + pantalla_seleccion_modo::peticion_recursos, 0u);
    li(c, a0, g.read32(self + pantalla_seleccion_modo::par_texturas));
    g.cycles(4);
    if (c.r[a0].d[0] != 0ull) {
        const std::uint32_t fn = g.read32(g.read32(c.r[a0].w[0] + 12u) + 8u);
        g.cycles(4);
        co_await g.invoke(fn, 0x00267D48u, c.r[a0].d[0], 1u);
    }
    g.write32(self + pantalla_seleccion_modo::par_texturas, 0u);
    std::uint32_t obj = g.read32(self + pantalla_seleccion_modo::objeto_con_animaciones);
    g.cycles(4);
    if (obj != 0u) {
        g.cycles(2);
        co_await g.invoke(fn::release_all_0026F9A0, 0x00267D60u, obj);
        g.cycles(3);
        co_await g.invoke(fn::delete_if_flag_00223500, 0x00267D6Cu, obj + 240u, 0xFFFFFFFFu);
        g.cycles(3);
        co_await g.invoke(fn::delete_if_flag_00223500, 0x00267D78u, obj + 160u, 0xFFFFFFFFu);
        g.cycles(2);
        co_await g.invoke(fn::operator_delete_00100400, 0x00267D80u, obj);
    }
    g.write32(self + pantalla_seleccion_modo::objeto_con_animaciones, 0u);
    obj = g.read32(self + pantalla_seleccion_modo::objeto_con_arreglos);
    g.cycles(4);
    if (obj != 0u) {
        g.cycles(3);
        co_await g.invoke(fn::release_array_then_delete_003B19C0, 0x00267D9Cu, g.read32(obj + 4u), 1u);
        g.write32(obj + 4u, 0u);
        g.cycles(5);
        co_await g.invoke(fn::destroy_new_array_00101F90, 0x00267DB0u, g.read32(obj + 8u), 0x0014C0B0u);
        g.write32(obj + 8u, 0u);
        li(c, a0, g.read32(obj + 16u));
        g.cycles(4);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t fn = g.read32(g.read32(c.r[a0].w[0] + 8u) + 8u);
            g.cycles(4);
            co_await g.invoke(fn, 0x00267DD0u, c.r[a0].d[0], 1u);
        }
        g.write32(obj + 16u, 0u);
        li(c, a0, g.read32(obj + 52u));
        g.cycles(4);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t fn = g.read32(g.read32(c.r[a0].w[0] + 768u) + 156u);
            g.cycles(4);
            co_await g.invoke(fn, 0x00267DF0u, c.r[a0].d[0], 1u);
        }
        g.write32(obj + 52u, 0u);
        li(c, a0, g.read32(obj + 60u));
        g.cycles(4);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t fn = g.read32(g.read32(c.r[a0].w[0] + 8u) + 8u);
            g.cycles(4);
            co_await g.invoke(fn, 0x00267E10u, c.r[a0].d[0], 1u);
        }
        g.write32(obj + 60u, 0u);
        li(c, a0, g.read32(obj + 56u));
        g.cycles(4);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t fn = g.read32(g.read32(c.r[a0].w[0] + 56u) + 44u);
            g.cycles(4);
            co_await g.invoke(fn, 0x00267E30u, c.r[a0].d[0], 1u);
        }
        g.write32(obj + 56u, 0u);
        g.cycles(4);
        g.write32(obj + 12u, 0u);
        co_await g.invoke(fn::operator_delete_00100400, 0x00267E40u, obj);
    }
    g.write32(self + pantalla_seleccion_modo::objeto_con_arreglos, 0u);
    li(c, a0, g.read32(self + pantalla_seleccion_modo::camara));
    g.cycles(4);
    if (c.r[a0].d[0] != 0ull) {
        const std::uint32_t fn = g.read32(g.read32(c.r[a0].w[0] + camara::tabla_virtual) + 8u);
        g.cycles(4);
        co_await g.invoke(fn, 0x00267E60u, c.r[a0].d[0], 1u);
    }
    g.write32(self + pantalla_seleccion_modo::camara, 0u);
    li(c, a0, g.read32(self + pantalla_seleccion_modo::capa_dibujo_primera));
    g.cycles(4);
    if (c.r[a0].d[0] != 0ull) {
        const std::uint32_t fn = g.read32(g.read32(c.r[a0].w[0] + 144u) + 8u);
        g.cycles(4);
        co_await g.invoke(fn, 0x00267E80u, c.r[a0].d[0], 1u);
    }
    g.write32(self + pantalla_seleccion_modo::capa_dibujo_primera, 0u);
    li(c, a0, g.read32(self + pantalla_seleccion_modo::capa_dibujo_segunda));
    g.cycles(4);
    if (c.r[a0].d[0] != 0ull) {
        const std::uint32_t fn = g.read32(g.read32(c.r[a0].w[0] + 144u) + 8u);
        g.cycles(4);
        co_await g.invoke(fn, 0x00267EA0u, c.r[a0].d[0], 1u);
    }
    g.write32(self + pantalla_seleccion_modo::capa_dibujo_segunda, 0u);
    li(c, v0, g.read32(self + pantalla_seleccion_modo::arreglo_matrices));
    g.cycles(4);
    if (c.r[v0].d[0] != 0ull) {
        g.cycles(2);
        co_await g.invoke(fn::operator_delete_array_00100380, 0x00267EB8u, c.r[v0].w[0] - 16u);
    }
    g.write32(self + pantalla_seleccion_modo::arreglo_matrices, 0u);
    obj = g.read32(self + pantalla_seleccion_modo::caja_ventana_280);
    g.cycles(4);
    if (obj != 0u) {
        li(c, v0, dato::tv_caja_ventana);
        g.write32(obj + 388u, dato::tv_caja_ventana);
        const std::uint32_t fn = g.read32(g.read32(obj + 72u) + 24u);
        g.cycles(7);
        co_await g.invoke(fn, 0x00267EE4u, obj + 64u);
        g.cycles(4);
        g.write8(obj + 384u, 0u);
        co_await g.invoke(fn::destruct_0014AC40, 0x00267EF4u, obj + 64u, 0xFFFFFFFFu);
        g.cycles(2);
        co_await g.invoke(fn::operator_delete_00100400, 0x00267EFCu, obj);
    }
    g.write32(self + pantalla_seleccion_modo::caja_ventana_280, 0u);
    g.cycles(5);
    co_await g.invoke(fn::destroy_new_array_00101F90, 0x00267F10u, g.read32(self + pantalla_seleccion_modo::arreglo_pares_textura), 0x0014D8A0u);
    g.write32(self + pantalla_seleccion_modo::arreglo_pares_textura, 0u);
    // Seis objetos en +76 (release_parts_0026E430, delete_if_flag_00223500 sobre +272, liberar).
    g.cycles(3);
    for (std::int64_t i = 0; ; ) {
        const std::uint32_t slot = self + pantalla_seleccion_modo::arreglo_seis_objetos + u32(i) * 4u;
        obj = g.read32(slot);
        g.cycles(3);
        if (obj != 0u) {
            g.cycles(2);
            co_await g.invoke(fn::release_parts_0026E430, 0x00267F30u, obj);
            g.cycles(3);
            co_await g.invoke(fn::delete_if_flag_00223500, 0x00267F3Cu, obj + 272u, 0xFFFFFFFFu);
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, 0x00267F44u, obj);
            g.cycles(1);
        }
        i += 1;
        g.write32(slot, 0u);
        c.r[v1].d[0] = i < 6 ? 1ull : 0ull;
        g.cycles(5);
        if (c.r[v1].d[0] == 0ull) {
            break;
        }
        co_await g.loop(0x00267F1Cu);
    }
    // 18 objetos en +128 y 12 en +200: metodo +60 -> +8 con a1 = 1.
    g.cycles(2);
    for (std::int64_t i = 0; ; ) {
        const std::uint32_t slot = self + pantalla_seleccion_modo::arreglo_texturas_primero + u32(i) * 4u;
        li(c, a0, g.read32(slot));
        g.cycles(3);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t fn = g.read32(g.read32(c.r[a0].w[0] + 60u) + 8u);
            g.cycles(4);
            co_await g.invoke(fn, 0x00267F80u, c.r[a0].d[0], 1u);
        }
        i += 1;
        g.write32(slot, 0u);
        c.r[v1].d[0] = i < 18 ? 1ull : 0ull;
        g.cycles(5);
        if (c.r[v1].d[0] == 0ull) {
            break;
        }
        co_await g.loop(0x00267F64u);
    }
    g.cycles(2);
    for (std::int64_t i = 0; ; ) {
        const std::uint32_t slot = self + pantalla_seleccion_modo::arreglo_texturas_segundo + u32(i) * 4u;
        li(c, a0, g.read32(slot));
        g.cycles(3);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t fn = g.read32(g.read32(c.r[a0].w[0] + 60u) + 8u);
            g.cycles(4);
            co_await g.invoke(fn, 0x00267FB8u, c.r[a0].d[0], 1u);
        }
        i += 1;
        g.write32(slot, 0u);
        c.r[v1].d[0] = i < 12 ? 1ull : 0ull;
        g.cycles(5);
        if (c.r[v1].d[0] == 0ull) {
            break;
        }
        co_await g.loop(0x00267F9Cu);
    }
    obj = g.read32(self + 344u);
    g.cycles(3);
    if (obj != 0u) {
        g.cycles(2);
        co_await g.invoke(fn::operator_delete_array_00100380, 0x00267FE0u, g.read32(obj + 20u));
        g.write32(obj + 20u, 0u);
        li(c, a0, g.read32(obj + 24u));
        g.cycles(4);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t fn = g.read32(g.read32(c.r[a0].w[0] + 56u) + 44u);
            g.cycles(4);
            co_await g.invoke(fn, 0x00268000u, c.r[a0].d[0], 1u);
        }
        g.write32(obj + 24u, 0u);
        g.cycles(3);
        co_await g.invoke(fn::operator_delete_array_00100380, 0x0026800Cu, g.read32(obj + 28u));
        li(c, v0, obj + 20u);
        g.cycles(3);
        g.write32(obj + 28u, 0u);
        if (c.r[v0].d[0] != 0ull) {
            // Repite la liberacion de +20, +24 y +28 (el original no salta esta segunda pasada).
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_array_00100380, 0x00268020u, g.read32(obj + 20u));
            g.write32(obj + 20u, 0u);
            li(c, a0, g.read32(obj + 24u));
            g.cycles(4);
            if (c.r[a0].d[0] != 0ull) {
                const std::uint32_t fn = g.read32(g.read32(c.r[a0].w[0] + 56u) + 44u);
                g.cycles(4);
                co_await g.invoke(fn, 0x00268040u, c.r[a0].d[0], 1u);
            }
            g.write32(obj + 24u, 0u);
            g.cycles(3);
            co_await g.invoke(fn::operator_delete_array_00100380, 0x0026804Cu, g.read32(obj + 28u));
            g.write32(obj + 28u, 0u);
            g.cycles(1);
        }
        g.cycles(3);
        co_await g.invoke(fn::file_request_destruct_00154CD0, 0x0026805Cu, obj, 0xFFFFFFFFu);
        g.cycles(2);
        co_await g.invoke(fn::operator_delete_00100400, 0x00268064u, obj);
    }
    g.write32(self + 344u, 0u);
    g.write32(self + 60u, 0u);
    g.write32(self + 64u, 0u);
    g.write32(self + 68u, 0u);
    g.cycles(11);
    co_return c.r[v0].d[0];
}

// FUN_002733D0: secuencia por estados en +68 (u32) sobre los modelos de +80 (464 bytes cada uno, indice dado por
// los metodos +88/+92/+96 y avanzado dos veces con +84). Estado 0 prepara dos modelos (sprite_set_position_0014C5C0,
// store_f12_then_method_28_003AFA90, build_vectors_then_call_3af530_003AF4E0, new_block_then_call_3af750_003AF3A0); 1 acumula tiempo en +72 hasta 58.0 y llama object_reset_rows_update_float_diffs_and_notify_00188CB0; 2 espera
// a menu_panel_has_busy_child_003AFAE0 y screen_fade_is_done_00188A10 y prepara el tercer modelo; 3 espera screen_fade_is_done_00188A10. Devuelve 0 en el estado 4,
// si no 1.
Task select_model_sequence_2733d0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t frame = c.r[sp].w[0];
    const std::uint64_t self64 = c.r[a0].d[0];
    const std::uint32_t self = c.r[a0].w[0];
    const std::uint32_t state = g.read32(self + 68u);
    li(c, v0, 4u);
    li(c, v1, state);
    g.cycles(8);
    if (state == 4u) {
        c.r[v0].d[0] = 0ull;
        g.cycles(2);
        g.cycles(4);
        co_return c.r[v0].d[0];
    }
    li(c, v0, 3u);
    g.cycles(3);
    if (state == 3u) {
        g.cycles(2);
        co_await g.invoke(fn::screen_fade_is_done_00188A10, 0x00273824u, g.read32(self + 76u));
        g.cycles(2);
        if (c.r[v0].d[0] != 0ull) {
            li(c, v0, g.read32(self + 68u) + 1u);
            g.write32(self + 68u, c.r[v0].w[0]);
            g.cycles(3);
        }
    } else {
        li(c, v0, 2u);
        g.cycles(3);
        if (state == 2u) {
            std::uint32_t fn = g.read32(g.read32(self + 56u) + 88u);
            g.cycles(4);
            co_await g.invoke(fn, 0x00273680u);
            std::uint32_t idx = c.r[v0].w[0];
            fn = g.read32(g.read32(self + 56u) + 84u);
            g.cycles(5);
            co_await g.invoke(fn, 0x00273694u, self64);
            fn = g.read32(g.read32(self + 56u) + 84u);
            g.cycles(4);
            co_await g.invoke(fn, 0x002736A4u, self64);
            li(c, v0, g.read32(self + 80u));
            li(c, v1, idx * 464u);
            g.cycles(8);
            co_await g.invoke(fn::menu_panel_has_busy_child_003AFAE0, 0x002736C4u, c.r[v0].w[0] + c.r[v1].w[0]);
            g.cycles(2);
            if (c.r[v0].d[0] == 0ull) {
                fn = g.read32(g.read32(self + 56u) + 92u);
                g.cycles(4);
                co_await g.invoke(fn, 0x002736DCu, self64);
                idx = c.r[v0].w[0];
                fn = g.read32(g.read32(self + 56u) + 84u);
                g.cycles(5);
                co_await g.invoke(fn, 0x002736F0u, self64);
                fn = g.read32(g.read32(self + 56u) + 84u);
                g.cycles(4);
                co_await g.invoke(fn, 0x00273700u, self64);
                li(c, v0, g.read32(self + 80u));
                li(c, v1, idx * 464u);
                g.cycles(8);
                co_await g.invoke(fn::menu_panel_has_busy_child_003AFAE0, 0x00273720u, c.r[v0].w[0] + c.r[v1].w[0]);
                g.cycles(2);
                if (c.r[v0].d[0] == 0ull) {
                    g.cycles(2);
                    co_await g.invoke(fn::screen_fade_is_done_00188A10, 0x00273730u, g.read32(self + 76u));
                    g.cycles(2);
                    if (c.r[v0].d[0] != 0ull) {
                        // Tercer modelo: posicion (107.0, 21.0) y sprite_set_depth_0014C5F0 con 40020.0.
                        fn = g.read32(g.read32(self + 56u) + 96u);
                        g.cycles(4);
                        co_await g.invoke(fn, 0x00273748u, self64);
                        idx = c.r[v0].w[0];
                        fn = g.read32(g.read32(self + 56u) + 84u);
                        g.cycles(5);
                        co_await g.invoke(fn, 0x0027375Cu, self64);
                        fn = g.read32(g.read32(self + 56u) + 84u);
                        g.cycles(4);
                        co_await g.invoke(fn, 0x0027376Cu, self64);
                        li(c, a1, g.read32(self + 80u));
                        li(c, a2, idx * 464u);
                        li(c, v1, f32(21.0f));
                        li(c, v0, f32(40020.0f));
                        const std::uint32_t obj = c.r[a1].w[0] + c.r[a2].w[0];
                        g.write32(obj + 32u, f32(107.0f));
                        c.f[12] = f32(40020.0f);
                        g.cycles(16);
                        g.write32(obj + 36u, f32(21.0f));
                        co_await g.invoke(fn::sprite_set_depth_0014C5F0, 0x002737ACu, obj);
                        li(c, v0, f32(1.0f));
                        c.f[12] = f32(1.0f);
                        g.cycles(4);
                        co_await g.invoke(fn::set_float_at_12_0015F010, 0x002737BCu, obj + 192u);
                        fn = g.read32(g.read32(obj + 8u) + 36u);
                        g.cycles(4);
                        co_await g.invoke(fn, 0x002737CCu, obj);
                        const std::uint32_t sub = g.read32(obj + 12u);
                        fn = g.read32(g.read32(sub + 16u) + 28u);
                        g.cycles(5);
                        co_await g.invoke(fn, 0x002737E0u, sub, 0u);
                        g.cycles(2);
                        co_await g.invoke(fn::get_game_001363C0, 0x002737E8u);
                        li(c, a1, g.read32(c.r[v0].w[0] + juego::camara_principal));
                        g.cycles(3);
                        if (c.r[a1].d[0] != 0ull) {
                            li(c, a1, c.r[a1].w[0] + camara::gestor_tareas);
                            g.cycles(1);
                        }
                        c.r[v0].d[0] = word(0x3CA3D70Bu);
                        c.f[12] = f32(0.020000001f);
                        g.cycles(5);
                        co_await g.invoke(fn::object_reset_rows_update_float_diffs_b_00188E40, 0x0027380Cu, g.read32(self + 76u), c.r[a1].d[0]);
                        li(c, v0, g.read32(self + 68u) + 1u);
                        g.cycles(4);
                        g.write32(self + 68u, c.r[v0].w[0]);
                    }
                }
            }
        } else {
            li(c, v0, 1u);
            g.cycles(3);
            if (state == 1u) {
                std::uint32_t fp1 = g.read32(dato::paso_tiempo_combate);
                const std::uint32_t fp2 = g.read32(self + 72u);
                li(c, v0, f32(58.0f));
                fp1 = fp::ee::add(c.fcr31, fp2, fp1);
                c.f[0] = f32(58.0f);
                fpu_compare(c, fp::key(fp1) < fp::key(c.f[0]));
                g.cycles(10);
                g.write32(self + 72u, fp1);
                if ((c.fcr31 & kFpuCondition) == 0) {
                    g.cycles(2);
                    co_await g.invoke(fn::get_game_001363C0, 0x0027363Cu);
                    li(c, a1, g.read32(c.r[v0].w[0] + juego::camara_principal));
                    g.cycles(3);
                    if (c.r[a1].d[0] != 0ull) {
                        li(c, a1, c.r[a1].w[0] + camara::gestor_tareas);
                        g.cycles(1);
                    }
                    c.r[v0].d[0] = word(0x3DCCCCCDu);
                    c.f[12] = f32(0.1f);
                    g.cycles(5);
                    co_await g.invoke(fn::object_reset_rows_update_float_diffs_and_notify_00188CB0, 0x00273660u, g.read32(self + 76u), c.r[a1].d[0]);
                    li(c, v0, g.read32(self + 68u) + 1u);
                    g.cycles(4);
                    g.write32(self + 68u, c.r[v0].w[0]);
                }
            } else {
                g.cycles(2);
                if (state != 0u) {
                    // Estado desconocido: devuelve 1 sin hacer nada.
                    g.cycles(2);
                    li(c, v0, 1u);
                    g.cycles(2);
                    g.cycles(4);
                    co_return c.r[v0].d[0];
                }
                // Estado 0: primer modelo (107.0, 21.0, 40000.0, 1.0) desde el metodo +88.
                g.write32(frame + 64u, f32(107.0f));
                g.write32(frame + 68u, f32(21.0f));
                g.write32(frame + 72u, f32(40000.0f));
                g.write32(frame + 76u, f32(1.0f));
                li(c, v1, f32(21.0f));
                li(c, v0, f32(1.0f));
                std::uint32_t fn = g.read32(g.read32(self + 56u) + 88u);
                g.cycles(13);
                co_await g.invoke(fn, 0x00273458u);
                std::uint32_t idx = c.r[v0].w[0];
                fn = g.read32(g.read32(self + 56u) + 84u);
                g.cycles(5);
                co_await g.invoke(fn, 0x0027346Cu, self64);
                fn = g.read32(g.read32(self + 56u) + 84u);
                g.cycles(4);
                co_await g.invoke(fn, 0x0027347Cu, self64);
                li(c, v0, g.read32(self + 80u));
                li(c, v1, idx * 464u);
                std::uint32_t obj = c.r[v0].w[0] + c.r[v1].w[0];
                g.cycles(10);
                co_await g.invoke(fn::sprite_set_position_0014C5C0, 0x002734A4u, obj, frame + 64u);
                c.f[12] = 0u;
                g.cycles(4);
                co_await g.invoke(fn::store_f12_then_method_28_003AFA90, 0x002734B4u, obj, 1u);
                li(c, v0, f32(90.0f));
                c.f[13] = f32(1.0f);
                c.f[12] = 0u;
                c.f[14] = f32(90.0f);
                g.cycles(9);
                co_await g.invoke(fn::build_vectors_then_call_3af530_003AF4E0, 0x002734D8u, obj, 3u, 0u);
                // Segundo modelo (107.0, 21.0, 40010.0, 1.0) desde el metodo +92.
                g.write32(frame + 48u, f32(107.0f));
                g.write32(frame + 52u, f32(21.0f));
                g.write32(frame + 56u, f32(40010.0f));
                g.write32(frame + 60u, f32(1.0f));
                li(c, v1, f32(21.0f));
                li(c, v0, f32(1.0f));
                fn = g.read32(g.read32(self + 56u) + 92u);
                g.cycles(13);
                co_await g.invoke(fn, 0x0027350Cu, self64);
                idx = c.r[v0].w[0];
                fn = g.read32(g.read32(self + 56u) + 84u);
                g.cycles(5);
                co_await g.invoke(fn, 0x00273520u, self64);
                fn = g.read32(g.read32(self + 56u) + 84u);
                g.cycles(4);
                co_await g.invoke(fn, 0x00273530u, self64);
                li(c, v0, g.read32(self + 80u));
                li(c, v1, idx * 464u);
                obj = c.r[v0].w[0] + c.r[v1].w[0];
                g.cycles(10);
                co_await g.invoke(fn::sprite_set_position_0014C5C0, 0x00273558u, obj, frame + 48u);
                li(c, v0, f32(30.0f));
                c.f[12] = f32(30.0f);
                g.cycles(5);
                co_await g.invoke(fn::store_f12_then_method_28_003AFA90, 0x0027356Cu, obj, 1u);
                li(c, v0, f32(30.0f));
                c.f[13] = f32(1.0f);
                c.f[12] = 0u;
                c.f[14] = f32(30.0f);
                g.cycles(9);
                co_await g.invoke(fn::build_vectors_then_call_3af530_003AF4E0, 0x00273590u, obj, 3u, 0u);
                fn = g.read32(g.read32(self + 56u) + 92u);
                g.cycles(4);
                co_await g.invoke(fn, 0x002735A0u, self64);
                idx = c.r[v0].w[0];
                fn = g.read32(g.read32(self + 56u) + 84u);
                g.cycles(5);
                co_await g.invoke(fn, 0x002735B4u, self64);
                fn = g.read32(g.read32(self + 56u) + 84u);
                g.cycles(4);
                co_await g.invoke(fn, 0x002735C4u, self64);
                li(c, v0, f32(30.0f));
                li(c, v1, f32(1.5f));
                li(c, a3, idx * 464u);
                c.f[12] = f32(1.5f);
                c.f[13] = f32(30.0f);
                g.cycles(14);
                co_await g.invoke(fn::new_block_then_call_3af750_003AF3A0, 0x002735FCu, g.read32(self + 80u) + c.r[a3].w[0], 0u, 60u);
                li(c, v0, g.read32(self + 68u) + 1u);
                g.cycles(4);
                g.write32(self + 68u, c.r[v0].w[0]);
            }
        }
    }
    li(c, v0, 1u);
    g.cycles(1);
    g.cycles(2);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_00365790: constructor. Llama a task_construct_00136ED0(a0, 1536), pone las vtables 0x4CEA30 (+56), 0x4CEA38 (+20)
// y 0x4CEA44 (+36), limpia campos y deja 1.0 en +76, +92, +140 y +492. Llena tres tablas: de +496 a +1760
// entradas de 16 bytes (0, 0, 0, 1.0); +1760=0, +1764=0x4B97A0 y de +1768 a +3680 entradas de 8 bytes
// (0, 0x4B97A0); +3680..+3692 = (0, 0, 0, 1.0) y de +3696 a +4960 otra vez (0, 0, 0, 1.0). Cada tabla va de a
// 8 entradas mientras queda lugar y termina de a una. Despues limpia +148..+176 de 10 bloques de 32 bytes y
// +104, +108, +472, +476. Devuelve a0.
Task select_screen_init_365790(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self64 = c.r[a0].d[0];
    const std::uint32_t self = c.r[a0].w[0];
    li(c, a1, 1536u);
    g.cycles(6);
    co_await g.invoke(fn::task_construct_00136ED0, 0x003657A8u, self64, 1536u);
    const std::uint32_t uno = 0x3F800000u;
    li(c, v1, 0x004D0000u - 5576u);
    g.write32(self + 56u, 0x004D0000u - 5584u);
    g.write32(self + 20u, 0x004D0000u - 5576u);
    g.write32(self + 36u, 0x004D0000u - 5564u);
    li(c, v1, uno);
    g.write32(self + 64u, 0u);
    g.write32(self + 68u, 0u);
    g.write32(self + 72u, 0u);
    g.write32(self + 76u, uno);
    g.write32(self + 80u, 0u);
    g.write32(self + 84u, 0u);
    g.write32(self + 88u, 0u);
    g.write32(self + 92u, uno);
    g.write32(self + 96u, 0u);
    g.write32(self + 100u, 0u);
    g.write32(self + 112u, 0u);
    g.write32(self + 128u, 0u);
    g.write32(self + 132u, 0u);
    g.write32(self + 136u, 0u);
    g.write32(self + 140u, uno);
    g.write32(self + 144u, 0u);
    g.write32(self + 468u, 0u);
    g.write32(self + 480u, 0u);
    g.write32(self + 484u, 0u);
    g.write32(self + 488u, 0u);
    li(c, a2, self + 496u);
    li(c, v0, self + 1760u);
    g.cycles(36);
    g.write32(self + 492u, uno);
    // tabla 1: entradas de 16 bytes (0, 0, 0, 1.0) de +496 a +1760
    if (c.r[a2].w[0] < c.r[v0].w[0]) {
        li(c, a1, self + 496u);
        li(c, a0, self + 1632u);
        li(c, v0, c.r[v0].w[0] - c.r[a1].w[0]);
        li(c, v1, c.r[v0].w[0] + 15u);
        g.cycles(6);
        li(c, v0, u32(i32(c.r[v1].w[0]) >> 4));
        if (i32(c.r[v1].w[0]) < 0) {
            li(c, v0, u32(i32(c.r[v1].w[0] + 15u) >> 4));
            g.cycles(2);
        }
        li(c, v0, c.r[v0].w[0] + 1u);
        g.cycles(4);
        if (i32(c.r[v0].w[0]) >= 9) {
            li(c, v0, self + 1760u);
            g.cycles(4);
            if (!(c.r[v0].w[0] < c.r[a1].w[0])) {
                li(c, v1, uno);
                g.cycles(1);
                for (;;) {
                    const std::uint32_t p = c.r[a2].w[0];
                    for (std::uint32_t k = 0u; k < 128u; k += 16u) {
                        g.write32(p + k, 0u);
                        g.write32(p + k + 4u, 0u);
                        g.write32(p + k + 8u, 0u);
                        g.write32(p + k + 12u, uno);
                    }
                    li(c, a2, p + 128u);
                    c.r[v0].d[0] = c.r[a2].w[0] < c.r[a0].w[0] ? 1ull : 0ull;
                    g.cycles(36);
                    if (c.r[v0].d[0] == 0ull) {
                        break;
                    }
                    co_await g.loop(0x0036587Cu);
                }
                g.cycles(1);
            }
        }
        li(c, a0, self + 1760u);
        g.cycles(4);
        if (c.r[a2].w[0] < c.r[a0].w[0]) {
            li(c, v1, uno);
            g.cycles(1);
            for (;;) {
                const std::uint32_t p = c.r[a2].w[0];
                g.write32(p, 0u);
                g.write32(p + 4u, 0u);
                g.write32(p + 8u, 0u);
                g.write32(p + 12u, uno);
                li(c, a2, p + 16u);
                c.r[v0].d[0] = c.r[a2].w[0] < c.r[a0].w[0] ? 1ull : 0ull;
                g.cycles(8);
                if (c.r[v0].d[0] == 0ull) {
                    break;
                }
                co_await g.loop(0x00365924u);
            }
            g.cycles(1);
        }
    }
    // tabla 2: entradas de 8 bytes (0, 0x4B97A0) de +1768 a +3680
    const std::uint32_t marca = 0x004C0000u - 26720u;
    li(c, a2, self + 1768u);
    li(c, v0, self + 3680u);
    g.write32(self + 1764u, marca);
    g.cycles(9);
    g.write32(self + 1760u, 0u);
    if (c.r[a2].w[0] < c.r[v0].w[0]) {
        li(c, a1, self + 1768u);
        li(c, a0, self + 3616u);
        li(c, v0, c.r[v0].w[0] - c.r[a1].w[0]);
        li(c, v1, c.r[v0].w[0] + 7u);
        g.cycles(6);
        li(c, v0, u32(i32(c.r[v1].w[0]) >> 3));
        if (i32(c.r[v1].w[0]) < 0) {
            li(c, v0, u32(i32(c.r[v1].w[0] + 7u) >> 3));
            g.cycles(2);
        }
        li(c, v0, c.r[v0].w[0] + 1u);
        g.cycles(4);
        if (i32(c.r[v0].w[0]) >= 9) {
            li(c, v0, self + 3680u);
            g.cycles(4);
            if (!(c.r[v0].w[0] < c.r[a1].w[0])) {
                li(c, v1, marca);
                g.cycles(2);
                for (;;) {
                    const std::uint32_t p = c.r[a2].w[0];
                    for (std::uint32_t k = 0u; k < 64u; k += 8u) {
                        g.write32(p + k + 4u, marca);
                        g.write32(p + k, 0u);
                    }
                    li(c, a2, p + 64u);
                    c.r[v0].d[0] = c.r[a2].w[0] < c.r[a0].w[0] ? 1ull : 0ull;
                    g.cycles(20);
                    if (c.r[v0].d[0] == 0ull) {
                        break;
                    }
                    co_await g.loop(0x003659B4u);
                }
                g.cycles(1);
            }
        }
        li(c, a0, self + 3680u);
        g.cycles(4);
        if (c.r[a2].w[0] < c.r[a0].w[0]) {
            li(c, v1, marca);
            g.cycles(2);
            for (;;) {
                const std::uint32_t p = c.r[a2].w[0];
                g.write32(p + 4u, marca);
                g.write32(p, 0u);
                li(c, a2, p + 8u);
                c.r[v0].d[0] = c.r[a2].w[0] < c.r[a0].w[0] ? 1ull : 0ull;
                g.cycles(7);
                if (c.r[v0].d[0] == 0ull) {
                    break;
                }
                co_await g.loop(0x00365A20u);
            }
            g.cycles(1);
        }
    }
    // tabla 3: (0, 0, 0, 1.0) en +3680 y entradas de 16 bytes iguales de +3696 a +4960
    g.write32(self + 3680u, 0u);
    li(c, a2, self + 3696u);
    g.write32(self + 3684u, 0u);
    li(c, v0, self + 4960u);
    g.write32(self + 3688u, 0u);
    li(c, v1, uno);
    g.cycles(10);
    g.write32(self + 3692u, uno);
    if (c.r[a2].w[0] < c.r[v0].w[0]) {
        li(c, a1, self + 3696u);
        li(c, a0, self + 4832u);
        li(c, v0, c.r[v0].w[0] - c.r[a1].w[0]);
        li(c, v1, c.r[v0].w[0] + 15u);
        g.cycles(6);
        li(c, v0, u32(i32(c.r[v1].w[0]) >> 4));
        if (i32(c.r[v1].w[0]) < 0) {
            li(c, v0, u32(i32(c.r[v1].w[0] + 15u) >> 4));
            g.cycles(2);
        }
        li(c, v0, c.r[v0].w[0] + 1u);
        g.cycles(4);
        if (i32(c.r[v0].w[0]) >= 9) {
            li(c, v0, self + 4960u);
            g.cycles(4);
            if (!(c.r[v0].w[0] < c.r[a1].w[0])) {
                li(c, v1, uno);
                g.cycles(1);
                for (;;) {
                    const std::uint32_t p = c.r[a2].w[0];
                    for (std::uint32_t k = 0u; k < 128u; k += 16u) {
                        g.write32(p + k, 0u);
                        g.write32(p + k + 4u, 0u);
                        g.write32(p + k + 8u, 0u);
                        g.write32(p + k + 12u, uno);
                    }
                    li(c, a2, p + 128u);
                    c.r[v0].d[0] = c.r[a2].w[0] < c.r[a0].w[0] ? 1ull : 0ull;
                    g.cycles(36);
                    if (c.r[v0].d[0] == 0ull) {
                        break;
                    }
                    co_await g.loop(0x00365AACu);
                }
                g.cycles(1);
            }
        }
        li(c, a0, self + 4960u);
        g.cycles(4);
        if (c.r[a2].w[0] < c.r[a0].w[0]) {
            li(c, v1, uno);
            g.cycles(1);
            for (;;) {
                const std::uint32_t p = c.r[a2].w[0];
                g.write32(p, 0u);
                g.write32(p + 4u, 0u);
                g.write32(p + 8u, 0u);
                g.write32(p + 12u, uno);
                li(c, a2, p + 16u);
                c.r[v0].d[0] = c.r[a2].w[0] < c.r[a0].w[0] ? 1ull : 0ull;
                g.cycles(8);
                if (c.r[v0].d[0] == 0ull) {
                    break;
                }
                co_await g.loop(0x00365B54u);
            }
            g.cycles(1);
        }
    }
    // limpia +148..+176 de 10 bloques de 32 bytes
    c.r[a0].d[0] = 0ull;
    li(c, v1, self);
    g.cycles(2);
    for (;;) {
        const std::uint32_t p = c.r[v1].w[0];
        li(c, a0, c.r[a0].w[0] + 8u);
        for (std::uint32_t k = 148u; k <= 176u; k += 4u) {
            g.write32(p + k, 0u);
        }
        c.r[v0].d[0] = i32(c.r[a0].w[0]) < 80 ? 1ull : 0ull;
        g.cycles(12);
        const bool again = c.r[v0].d[0] != 0ull;
        li(c, v1, p + 32u);
        if (!again) {
            break;
        }
        co_await g.loop(0x00365B80u);
    }
    g.write32(self + 104u, 0u);
    g.write32(self + 108u, 0u);
    g.write32(self + 472u, 0u);
    g.write32(self + 476u, 0u);
    c.r[v0].d[0] = self64;
    g.cycles(9);
    co_return c.r[v0].d[0];
}

// FUN_002690F0: arma un panel de seleccion de modo. Guarda el dueno (a1) en +0, a2 en +44, a3 en +48, t0 en +84 y
// toma la paleta del dueno en +12. Busca el recurso u16 global con file_request_construct_00154D40/request_bind_header_00153FE0 y guarda su entrada en
// +80. Crea dos elementos de 384 bytes (construct_new_array_001022A0 con sprite_construct_0014C240) en +8 con los colores de la paleta segun los
// dos indices u16 globales, fija +40/+28 segun el modo del dueno, crea el objeto de 304 bytes (sprite_quad_construct_with_vertex_block_0014AD90) en +16
// con escala 1.0 y posicion 640.0/448.0, calcula +72/+76, crea el marco de 848 bytes (text_window_construct_00140A90, object_init_fields_and_allocate_slots_00142660) en
// +52, la ventana de 480 bytes (dialogue_window_construct_sprite_and_texture_00143140, object_store_vec4_and_setup_slot_00142E40) en +60, el texto de 116 bytes (construct_0025AB30) en +56, llama
// a mode_panels_layout_00268D80 y crea el objeto de 48 bytes (init_header_zero_xyz_one_w_003B1A20, menu_construct_sprite_array_with_count_003B18B0 con 20) en +4 con +36 = 1.5.
Task mode_select_panel_init_002690F0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = c.r[a0].w[0];
    const std::uint64_t self64 = c.r[a0].d[0];
    const std::uint64_t extra = c.r[t0].d[0];
    std::uint64_t s1 = 0;
    c.r[v1].sd[0] = i16(g.read16(c.r[gp].w[0] - 30896u));
    c.r[v0].sd[0] = i16(g.read16(c.r[gp].w[0] - 30894u));
    g.write16(c.r[sp].w[0] + 236u, u16(c.r[v1].w[0]));
    g.write32(self, c.r[a1].w[0]);
    g.write16(self + 44u, u16(c.r[a2].w[0]));
    g.write16(c.r[sp].w[0] + 238u, u16(c.r[v0].w[0]));
    g.write32(self + 48u, c.r[a3].w[0]);
    li(c, v0, g.read32(self));
    li(c, v0, g.read32(c.r[v0].w[0] + 16u));
    g.write32(self + 12u, c.r[v0].w[0]);
    li(c, v0, g.read32(self));
    const std::uint64_t recurso = g.read16(c.r[gp].w[0] - gp_::idioma_textos);
    li(c, v0, g.read32(c.r[v0].w[0]));
    li(c, a0, c.r[sp].w[0] + 112u);
    li(c, v1, g.read32(c.r[v0].w[0] + 20u));
    li(c, v0, g.read32(c.r[v0].w[0] + 24u));
    li(c, v1, g.read32(c.r[v1].w[0] + 168u));
    g.cycles(29);
    const std::uint64_t base = word(c.r[v0].w[0] + c.r[v1].w[0]);
    co_await g.invoke(fn::file_request_construct_00154D40, 0x00269164u);
    s1 = word(c.r[sp].w[0] + 128u);
    li(c, v0, dato::tv_peticion_archivo);
    g.write32(u32(s1), dato::tv_peticion_archivo);
    g.write32(c.r[sp].w[0] + 132u, 0u);
    g.write32(c.r[sp].w[0] + 136u, 0u);
    g.write32(c.r[sp].w[0] + 140u, 0u);
    g.write16(c.r[sp].w[0] + 144u, 0u);
    g.cycles(12);
    g.write16(c.r[sp].w[0] + 146u, 0u);
    co_await g.invoke(fn::request_bind_header_00153FE0, 0x00269194u, c.r[sp].w[0] + 112u, base);
    li(c, v1, g.read32(c.r[sp].w[0] + 132u));
    c.r[v0].d[0] = recurso & 65535ull;
    li(c, a0, c.r[v0].w[0] << 2);
    li(c, v0, g.read32(c.r[sp].w[0] + 136u));
    li(c, v1, g.read32(c.r[v1].w[0] + c.r[a0].w[0]));
    g.cycles(8);
    const std::uint64_t entrada = word(c.r[v0].w[0] + c.r[v1].w[0]);
    li(c, v0, dato::tv_peticion_archivo);
    li(c, a0, c.r[sp].w[0] + 112u);
    g.cycles(5);
    g.write32(u32(s1), dato::tv_peticion_archivo);
    co_await g.invoke(fn::clear_fields_then_154ca0_00154110, 0x0026955Cu);
    g.cycles(3);
    co_await g.invoke(fn::file_request_destruct_00154CD0, 0x00269568u, c.r[sp].w[0] + 112u, 0u);
    g.cycles(2);
    g.write32(self + 80u, u32(entrada));
    co_await g.loop(0x002691B4u);
    g.write32(self + 84u, u32(extra));
    g.cycles(4);
    g.write8(self + 88u, 0u);
    co_await g.invoke(fn::operator_new_array_00100480, 0x002691C4u, 784u);
    g.cycles(2);
    s1 = c.r[v0].d[0];
    if (s1 != 0ull) {
        g.cycles(8);
        co_await g.invoke(fn::construct_new_array_001022A0, 0x002691ECu, s1, 0x0014C240u, 0x0014C0B0u, 384u, 2u);
        s1 = c.r[v0].d[0];
        g.cycles(1);
    }
    g.write32(self + 8u, u32(s1));
    g.write32(self + 24u, 0u);
    g.cycles(5);
    // FUN_002690F0: los dos elementos toman el color de la paleta segun el indice u16 de la pila
    for (std::uint32_t n = 0, off = 0, p = c.r[sp].w[0] + 236u;;) {
        li(c, v0, g.read32(self + 8u));
        const std::uint32_t elem = c.r[v0].w[0] + off;
        const std::uint32_t fn = g.read32(g.read32(elem + 8u) + 20u);
        g.cycles(6);
        co_await g.invoke(fn, 0x0026921Cu, elem);
        const std::int16_t indice = i16(g.read16(p));
        n = n + 1u;
        li(c, v1, g.read32(self + 12u));
        li(c, v0, n < 2u ? 1u : 0u);
        off = off + 384u;
        li(c, a0, u32(i32(indice)) << 2);
        p = p + 2u;
        li(c, v1, g.read32(c.r[v1].w[0] + c.r[a0].w[0]));
        g.cycles(11);
        g.write32(elem + 160u, c.r[v1].w[0]);
        if (n >= 2u) { break; }
        co_await g.loop(0x00269204u);
    }
    g.write32(self + 20u, 0u);
    li(c, v0, 1u);
    li(c, a0, g.read32(self));
    c.r[v1].d[0] = g.read16(c.r[a0].w[0] + 32u);
    g.cycles(6);
    if (c.r[v1].d[0] == c.r[v0].d[0]) {
        li(c, v0, 0x00470000u);
        li(c, v1, 3u);
        c.f[0] = g.read32(0x0046EF70u);
        g.write32(self + 40u, 3u);
        g.cycles(6);
        g.write32(self + 28u, c.f[0]);
        co_await g.loop(0x00269278u);
    } else {
        c.r[v0].d[0] = g.read16(c.r[a0].w[0] + 34u);
        g.cycles(3);
        if (c.r[v0].d[0] == 0ull) {
            g.cycles(2);
            g.write32(self + 40u, 0u);
            co_await g.loop(0x00269274u);
        } else {
            li(c, v0, c.r[v0].w[0] - 1u);
            g.write32(self + 40u, c.r[v0].w[0]);
            g.cycles(2);
        }
        g.write32(self + 28u, 0u);
        g.cycles(1);
    }
    g.cycles(3);
    g.write32(self + 36u, 0u);
    co_await g.invoke(fn::operator_new_00100590, 0x00269284u, 304u);
    g.cycles(2);
    s1 = c.r[v0].d[0];
    if (s1 != 0ull) {
        g.cycles(3);
        co_await g.invoke(fn::sprite_quad_construct_with_vertex_block_0014AD90, 0x00269298u, s1, 1u);
    }
    g.write32(self + 16u, u32(s1));
    {
        const std::uint32_t obj = g.read32(self + 16u);
        const std::uint32_t fn = g.read32(g.read32(obj + 8u) + 20u);
        g.cycles(6);
        co_await g.invoke(fn, 0x002692B0u, obj);
    }
    li(c, v0, g.read32(self + 16u));
    c.f[12] = 0u;
    g.write32(c.r[v0].w[0] + 32u, 0u);
    li(c, v0, g.read32(self + 16u));
    g.write32(c.r[v0].w[0] + 36u, 0u);
    g.cycles(7);
    co_await g.invoke(fn::sprite_set_depth_0014C5F0, 0x002692CCu, g.read32(self + 16u));
    li(c, a0, g.read32(self + 16u));
    li(c, v0, f32(1.0f));
    li(c, a1, f32(640.0f));
    li(c, v1, f32(448.0f));
    c.f[12] = f32(1.0f);
    g.write32(c.r[a0].w[0] + 240u, f32(640.0f));
    li(c, v0, g.read32(self + 16u));
    g.write32(c.r[v0].w[0] + 244u, f32(448.0f));
    li(c, v0, g.read32(self + 16u));
    g.cycles(11);
    co_await g.invoke(fn::set_float_at_0_0015F040, 0x002692F8u, c.r[v0].w[0] + 256u);
    li(c, v1, g.read32(self + 16u));
    li(c, v0, f32(1.0f));
    c.f[12] = f32(1.0f);
    g.cycles(5);
    co_await g.invoke(fn::set_float_at_4_0015F030, 0x0026930Cu, c.r[v1].w[0] + 256u);
    li(c, v1, g.read32(self + 16u));
    li(c, v0, f32(1.0f));
    c.f[12] = f32(1.0f);
    g.cycles(5);
    co_await g.invoke(fn::set_float_at_8_0015F020, 0x00269320u, c.r[v1].w[0] + 256u);
    {
        const std::uint32_t x = fp::ee::add(c.fcr31, g.read32(self + 64u), 0x43F00000u);
        li(c, v0, f32(96.0f));
        g.write32(self + 72u, x);
        c.f[0] = fp::ee::add(c.fcr31, g.read32(self + 68u), 0x42C00000u);
        g.cycles(13);
        g.write32(self + 76u, c.f[0]);
        co_await g.invoke(fn::operator_new_00100590, 0x00269354u, 848u);
    }
    g.cycles(2);
    s1 = c.r[v0].d[0];
    if (s1 != 0ull) {
        g.cycles(3);
        co_await g.invoke(fn::text_window_construct_00140A90, 0x00269368u, s1, 1u);
    }
    g.write32(self + 52u, u32(s1));
    const std::uint32_t alto = g.read32(0x0046EF68u);
    {
        const std::uint32_t sp_ = c.r[sp].w[0];
        li(c, v1, f32(348.0f));
        g.write32(sp_ + 208u, f32(16.0f));
        g.write32(sp_ + 192u, g.read32(self + 64u));
        g.write32(sp_ + 212u, f32(348.0f));
        g.write32(sp_ + 196u, g.read32(self + 68u));
        g.write32(sp_ + 200u, g.read32(self + 72u));
        g.write32(sp_ + 204u, g.read32(self + 76u));
        c.f[0] = fp::ee::add(c.fcr31, 0x41200000u, alto);
        li(c, v0, f32(1.0f));
        g.write32(sp_ + 220u, f32(1.0f));
        g.write32(sp_ + 216u, c.f[0]);
        g.cycles(29);
        co_await g.invoke(fn::object_init_fields_and_allocate_slots_00142660, 0x002693DCu, g.read32(self + 52u), sp_ + 208u, sp_ + 192u,
                          g.read32(self + 80u), 0u);
    }
    g.cycles(2);
    co_await g.invoke(fn::get_game_001363C0, 0x002693E4u);
    li(c, a1, g.read32(c.r[v0].w[0] + juego::camara_principal));
    g.cycles(3);
    if (c.r[a1].d[0] != 0ull) {
        g.cycles(2);
        li(c, a1, c.r[a1].w[0] + camara::gestor_tareas);
    }
    // mode_select_panel_init_002690F0 bloque 0x269590: metodo +172 del marco y ventana de 480 bytes
    {
        li(c, a0, g.read32(self + 52u));
        const std::uint32_t fn = g.read32(g.read32(c.r[a0].w[0] + 768u) + 172u);
        g.cycles(5);
        co_await g.invoke(fn, 0x002695A4u);
    }
    g.cycles(2);
    co_await g.invoke(fn::operator_new_00100590, 0x002695ACu, 480u);
    g.cycles(2);
    s1 = c.r[v0].d[0];
    if (s1 == 0ull) {
        co_await g.loop(0x00269400u);
    } else {
        g.cycles(2);
        co_await g.loop(0x002693F8u);
        g.cycles(2);
        co_await g.invoke(fn::dialogue_window_construct_sprite_and_texture_00143140, 0x00269400u, s1, 1u);
    }
    // mode_select_panel_init_002690F0 bloque 0x269400
    g.write32(self + 60u, u32(s1));
    g.write32(c.r[sp].w[0] + 176u, f32(460.0f));
    g.write32(c.r[sp].w[0] + 180u, f32(400.0f));
    li(c, v1, 0x4B7FFFFEu);
    li(c, v0, f32(1.0f));
    g.write32(c.r[sp].w[0] + 184u, 0x4B7FFFFEu);
    g.cycles(11);
    g.write32(c.r[sp].w[0] + 188u, f32(1.0f));
    co_await g.invoke(fn::get_game_001363C0, 0x0026942Cu);
    g.cycles(3);
    co_await g.invoke(fn::get_text_entry_by_remapped_index_0025CB30, 0x00269438u, g.read32(c.r[v0].w[0]), 4u);
    g.cycles(5);
    co_await g.invoke(fn::object_store_vec4_and_setup_slot_00142E40, 0x0026944Cu, g.read32(self + 60u), c.r[v0].d[0], c.r[sp].w[0] + 176u, 0u);
    g.cycles(2);
    co_await g.invoke(fn::operator_new_00100590, 0x00269454u, 116u);
    g.cycles(2);
    s1 = c.r[v0].d[0];
    if (s1 != 0ull) {
        g.cycles(2);
        co_await g.invoke(fn::construct_0025AB30, 0x00269464u, s1);
    }
    g.cycles(2);
    g.write32(self + 56u, u32(s1));
    co_await g.invoke(fn::get_game_001363C0, 0x0026946Cu);
    g.cycles(3);
    co_await g.invoke(fn::get_entry_pointer_by_remapped_index_0025CB70, 0x00269478u, g.read32(c.r[v0].w[0]), 0u);
    {
        const std::uint64_t heap = c.r[v0].d[0];
        const std::uint32_t obj = g.read32(self + 56u);
        li(c, v0, g.read32(self));
        const std::uint32_t fn = g.read32(g.read32(obj + 56u) + 108u);
        g.cycles(8);
        co_await g.invoke(fn, 0x00269498u, obj, 1u, heap, g.read32(c.r[v0].w[0] + 4u));
    }
    g.write32(c.r[sp].w[0] + 160u, f32(56.0f));
    g.write32(c.r[sp].w[0] + 168u, alto);
    g.write32(c.r[sp].w[0] + 164u, f32(350.0f));
    li(c, v0, f32(1.0f));
    g.write32(c.r[sp].w[0] + 172u, f32(1.0f));
    {
        const std::uint32_t obj = g.read32(self + 56u);
        const std::uint32_t fn = g.read32(g.read32(obj + 56u) + 128u);
        g.cycles(12);
        co_await g.invoke(fn, 0x002694C8u, obj, c.r[sp].w[0] + 160u);
    }
    li(c, v1, f32(256.0f));
    li(c, v0, f32(90.0f));
    g.write32(c.r[sp].w[0] + 224u, f32(256.0f));
    g.write32(c.r[sp].w[0] + 228u, f32(90.0f));
    {
        const std::uint32_t obj = g.read32(self + 56u);
        const std::uint32_t fn = g.read32(g.read32(obj + 56u) + 136u);
        g.cycles(9);
        co_await g.invoke(fn, 0x002694ECu, obj, c.r[sp].w[0] + 224u);
    }
    li(c, v0, g.read32(self + 56u));
    {
        const std::uint32_t sub = g.read32(c.r[v0].w[0] + 108u);
        const std::uint32_t fn = g.read32(g.read32(sub + 36u) + 104u);
        g.cycles(6);
        co_await g.invoke(fn, 0x00269504u, sub, 1u);
    }
    g.cycles(2);
    co_await g.invoke(fn::mode_panels_layout_00268D80, 0x0026950Cu, self64);
    g.cycles(2);
    co_await g.invoke(fn::operator_new_00100590, 0x00269514u, 48u);
    g.cycles(2);
    s1 = c.r[v0].d[0];
    if (s1 != 0ull) {
        g.cycles(2);
        co_await g.invoke(fn::init_header_zero_xyz_one_w_003B1A20, 0x00269524u, s1);
    }
    g.write32(self + 4u, u32(s1));
    g.cycles(4);
    co_await g.invoke(fn::menu_construct_sprite_array_with_count_003B18B0, 0x00269534u, g.read32(self + 4u), 20u);
    li(c, v1, g.read32(self + 4u));
    li(c, a0, f32(1.5f));
    g.write32(c.r[v1].w[0] + 36u, f32(1.5f));
    g.cycles(5);
    g.write8(self + 89u, 0u);
    g.cycles(9);
    co_return c.r[v0].d[0];
}

// FUN_00272730: estados de entrada de los siete elementos de un panel de modo (u16 +60 del objeto). Estado 0: pone
// la posicion de cada elemento (sprite_set_position_0014C5C0 con el vector de la pila), store_f12_then_method_28_003AFA90 con 1 y
// build_vectors_then_call_3af530_003AF4E0 con 3, despues de dos llamadas al metodo +84 del objeto, y avanza el estado. Estado 1: si algun
// elemento del arreglo +80 (464 bytes cada uno) sigue activo segun menu_panel_has_busy_child_003AFAE0 sale; si no avanza. Estado 2: llama
// a select_model_sequence_002733D0 (sale si da distinto de 0), si return_constant_two_002B5760 da distinto de 0 resta 16.0 a la segunda
// coordenada (412.0), ubica el elemento que elige el metodo +100 y deja +0 = 4 y +60 = 0.
Task mode_panel_items_enter_272730(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = c.r[a0].w[0];
    const std::uint64_t self64 = c.r[a0].d[0];
    // FUN_00272730: una fila por elemento: pila, cuatro palabras del vector, v0 y v1 antes del metodo (0xFFFFFFFF = v1
    // sin tocar), ciclos, desplazamiento en +80, f12 de store_f12_then_method_28_003AFA90, f14 de build_vectors_then_call_3af530_003AF4E0, cinco retornos y ciclos
    static constexpr std::uint32_t tabla[7][20] = {
        {208u, 0x00000000u, 0x00000000u, 0x46EA6000u, 0x3F800000u, 0x3F800000u, 0x00000001u, 11u, 4640u,
         0x00000000u, 0x00000000u, 0x002727A4u, 0x002727B4u, 0x002727C8u, 0x002727D8u, 0x002727F8u, 4u, 5u, 4u, 8u},
        {192u, 0x43940000u, 0x00000000u, 0x46EE4800u, 0x3F800000u, 0x3F800000u, 0x46EE4800u, 12u, 1856u,
         0x40A00000u, 0x42700000u, 0x00272828u, 0x00272838u, 0x0027284Cu, 0x00272860u, 0x00272884u, 4u, 5u, 5u, 9u},
        {176u, 0x00000000u, 0x43000000u, 0x46EE4800u, 0x3F800000u, 0x3F800000u, 0x46EE4800u, 12u, 2320u,
         0x42200000u, 0x42200000u, 0x002728B4u, 0x002728C4u, 0x002728D8u, 0x002728ECu, 0x00272910u, 4u, 5u, 5u, 9u},
        {160u, 0x00000000u, 0x43500000u, 0x46EE4800u, 0x3F800000u, 0x3F800000u, 0x46EE4800u, 12u, 2784u,
         0x42480000u, 0x42200000u, 0x00272940u, 0x00272950u, 0x00272964u, 0x00272978u, 0x0027299Cu, 4u, 5u, 5u, 9u},
        {144u, 0x42E60000u, 0x43880000u, 0x46EE4800u, 0x3F800000u, 0x3F800000u, 0x43880000u, 13u, 3248u,
         0x42700000u, 0x42200000u, 0x002729D0u, 0x002729E0u, 0x002729F4u, 0x00272A08u, 0x00272A2Cu, 4u, 5u, 5u, 9u},
        {128u, 0x43550000u, 0x439C0000u, 0x46EE4800u, 0x3F800000u, 0x3F800000u, 0x439C0000u, 13u, 3712u,
         0x428C0000u, 0x42200000u, 0x00272A60u, 0x00272A70u, 0x00272A84u, 0x00272A98u, 0x00272ABCu, 4u, 5u, 5u, 9u},
        {112u, 0x00000000u, 0x00000000u, 0x46EE4800u, 0x3F800000u, 0x3F800000u, 0xFFFFFFFFu, 11u, 4176u,
         0x428C0000u, 0x42F00000u, 0x00272AE8u, 0x00272AF8u, 0x00272B0Cu, 0x00272B20u, 0x00272B44u, 4u, 5u, 5u, 9u},
    };
    li(c, v1, 2u);
    c.r[a1].d[0] = g.read16(self + 60u);
    g.cycles(11);
    if (c.r[a1].d[0] == 2ull) {
        g.cycles(2);
        co_await g.invoke(fn::select_model_sequence_002733D0, 0x00272B94u);
        c.r[v1].d[0] = c.r[v0].d[0] & 255ull;
        g.cycles(3);
        if (c.r[v1].d[0] != 0ull) {
            g.cycles(8);
            co_return c.r[v0].d[0];
        }
        g.cycles(2);
        co_await g.invoke(fn::return_constant_two_002B5760, 0x00272BA8u);
        c.r[v0].d[0] = c.r[v0].d[0] & 65535ull;
        std::uint32_t corrido = 0u;
        if (c.r[v0].d[0] != 0ull) {
            li(c, v0, f32(-16.0f));
            corrido = 0xC1800000u;
        }
        li(c, v0, f32(412.0f));
        g.cycles(6);
        li(c, v1, f32(39936.0f));
        c.f[0] = fp::ee::add(c.fcr31, 0x43CE0000u, corrido);
        g.write32(c.r[sp].w[0] + 96u, f32(60.0f));
        g.write32(c.r[sp].w[0] + 108u, f32(1.0f));
        li(c, v0, f32(40050.0f));
        g.write32(c.r[sp].w[0] + 104u, f32(40050.0f));
        g.write32(c.r[sp].w[0] + 100u, c.f[0]);
        g.cycles(14);
        co_await g.invoke(g.read32(g.read32(self + 56u) + 100u), 0x00272C04u, self64);
        const std::uint64_t indice = c.r[v0].d[0];
        g.cycles(5);
        co_await g.invoke(g.read32(g.read32(self + 56u) + 84u), 0x00272C18u, self64);
        g.cycles(4);
        co_await g.invoke(g.read32(g.read32(self + 56u) + 84u), 0x00272C28u, self64);
        li(c, v0, g.read32(self + 80u));
        li(c, v1, u32(indice) * 464u);
        const std::uint64_t elem = word(c.r[v0].w[0] + c.r[v1].w[0]);
        g.cycles(10);
        co_await g.invoke(fn::sprite_set_position_0014C5C0, 0x00272C50u, elem, c.r[sp].w[0] + 96u);
        c.f[12] = 0u;
        g.cycles(4);
        co_await g.invoke(fn::store_f12_then_method_28_003AFA90, 0x00272C60u, elem, 1u);
        c.f[13] = f32(1.0f);
        c.f[12] = 0u;
        li(c, v0, f32(30.0f));
        c.f[14] = f32(30.0f);
        g.cycles(9);
        co_await g.invoke(fn::build_vectors_then_call_3af530_003AF4E0, 0x00272C84u, elem, 3u, 0u);
        li(c, v1, 4u);
        g.write16(self, 4u);
        g.write16(self + 60u, 0u);
        g.cycles(3);
    } else {
        li(c, v1, 1u);
        g.cycles(3);
        if (c.r[a1].d[0] == 1ull) {
            g.cycles(4);
            co_await g.invoke(g.read32(g.read32(self + 56u) + 84u), 0x00272B64u);
            const std::uint64_t cuenta = c.r[v0].d[0];
            c.r[v1].d[0] = 0ull < cuenta ? 1ull : 0ull;
            g.cycles(4);
            bool activo = false;
            if (c.r[v1].d[0] != 0ull) {
                g.cycles(1);
                // FUN_00272730: recorre los elementos de 464 bytes hasta que menu_panel_has_busy_child_003AFAE0 de distinto de 0
                for (std::uint64_t n = 0, off = 0;;) {
                    li(c, v0, g.read32(self + 80u));
                    g.cycles(3);
                    co_await g.invoke(fn::menu_panel_has_busy_child_003AFAE0, 0x00272CA8u, c.r[v0].w[0] + u32(off));
                    c.r[v1].d[0] = (0ull < c.r[v0].d[0] ? 1ull : 0ull) ^ 1ull;
                    g.cycles(4);
                    if (c.r[v1].d[0] == 0ull) {
                        g.cycles(2);
                        activo = true;
                        co_await g.loop(0x00272B74u);
                        break;
                    }
                    n = word(u32(n) + 1u);
                    c.r[v1].d[0] = n < cuenta ? 1ull : 0ull;
                    g.cycles(4);
                    off = word(u32(off) + 464u);
                    if (c.r[v1].d[0] == 0ull) {
                        g.cycles(2);
                        co_await g.loop(0x00272B74u);
                        break;
                    }
                    co_await g.loop(0x00272C9Cu);
                }
            }
            g.cycles(2);
            if (activo) {
                g.cycles(8);
                co_return c.r[v0].d[0];
            }
        } else {
            g.cycles(2);
            if (c.r[a1].d[0] != 0ull) {
                g.cycles(11);
                co_return c.r[v0].d[0];
            }
            for (const auto &e : tabla) {
                for (std::uint32_t i = 0; i < 4u; ++i) g.write32(c.r[sp].w[0] + e[0] + 4u * i, e[1 + i]);
                li(c, v0, e[5]);
                if (e[6] != 0xFFFFFFFFu) li(c, v1, e[6]);
                g.cycles(e[7]);
                co_await g.invoke(g.read32(g.read32(self + 56u) + 84u), e[11], self64);
                g.cycles(e[16]);
                co_await g.invoke(g.read32(g.read32(self + 56u) + 84u), e[12], self64);
                li(c, v0, g.read32(self + 80u));
                const std::uint64_t elem = word(c.r[v0].w[0] + e[8]);
                g.cycles(e[17]);
                co_await g.invoke(fn::sprite_set_position_0014C5C0, e[13], elem, c.r[sp].w[0] + e[0]);
                if (e[9] != 0u) li(c, v0, e[9]);
                c.f[12] = e[9];
                g.cycles(e[18]);
                co_await g.invoke(fn::store_f12_then_method_28_003AFA90, e[14], elem, 1u);
                li(c, v0, f32(1.0f));
                c.f[13] = f32(1.0f);
                c.f[12] = 0u;
                if (e[10] != 0u) li(c, v0, e[10]);
                c.f[14] = e[10];
                g.cycles(e[19]);
                co_await g.invoke(fn::build_vectors_then_call_3af530_003AF4E0, e[15], elem, 3u, 0u);
            }
        }
        c.r[v1].d[0] = g.read16(self + 60u);
        li(c, v1, c.r[v1].w[0] + 1u);
        g.cycles(4);
        g.write16(self + 60u, u16(c.r[v1].w[0]));
    }
    g.cycles(9);
    co_return c.r[v0].d[0];
}

// FUN_00271E70: estados de entrada de los siete elementos de un panel de modo (u16 +60 del objeto). Estado 0: pone
// la posicion de cada elemento (sprite_set_position_0014C5C0 con el vector de la pila), store_f12_then_method_28_003AFA90 con 1 y
// build_vectors_then_call_3af530_003AF4E0 con 3, despues de dos llamadas al metodo +84 del objeto, y avanza el estado. Estado 1: si algun
// elemento del arreglo +80 (464 bytes cada uno) sigue activo segun menu_panel_has_busy_child_003AFAE0 sale; si no avanza. Estado 2: llama
// a select_model_sequence_002733D0 (sale si da distinto de 0), si return_constant_two_002B5760 da distinto de 0 resta 16.0 a la segunda
// coordenada (412.0), ubica el elemento que elige el metodo +100 y deja +0 = 4 y +60 = 0.
Task mode_panel_items_enter_271e70(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = c.r[a0].w[0];
    const std::uint64_t self64 = c.r[a0].d[0];
    // FUN_00271E70: una fila por elemento: pila, cuatro palabras del vector, v0 y v1 antes del metodo (0xFFFFFFFF = v1
    // sin tocar), ciclos, desplazamiento en +80, f12 de store_f12_then_method_28_003AFA90, f14 de build_vectors_then_call_3af530_003AF4E0, cinco retornos y ciclos
    static constexpr std::uint32_t tabla[7][20] = {
        {208u, 0x00000000u, 0x00000000u, 0x46EA6000u, 0x3F800000u, 0x3F800000u, 0x00000001u, 11u, 4640u,
         0x00000000u, 0x00000000u, 0x00271EE4u, 0x00271EF4u, 0x00271F08u, 0x00271F18u, 0x00271F38u, 4u, 5u, 4u, 8u},
        {192u, 0x00000000u, 0x00000000u, 0x46EE4800u, 0x3F800000u, 0x3F800000u, 0xFFFFFFFFu, 11u, 4176u,
         0x40A00000u, 0x431B0000u, 0x00271F64u, 0x00271F74u, 0x00271F88u, 0x00271F9Cu, 0x00271FC0u, 4u, 5u, 5u, 9u},
        {176u, 0x43980000u, 0x43080000u, 0x46EE4800u, 0x3F800000u, 0x3F800000u, 0x43080000u, 13u, 1856u,
         0x42340000u, 0x42200000u, 0x00271FF4u, 0x00272004u, 0x00272018u, 0x0027202Cu, 0x00272050u, 4u, 5u, 5u, 9u},
        {160u, 0x41200000u, 0x43580000u, 0x46EE4800u, 0x3F800000u, 0x3F800000u, 0x43580000u, 13u, 2320u,
         0x42960000u, 0x42200000u, 0x00272084u, 0x00272094u, 0x002720A8u, 0x002720BCu, 0x002720E0u, 4u, 5u, 5u, 9u},
        {144u, 0x3F800000u, 0x43350000u, 0x46EE4800u, 0x3F800000u, 0x46EE4800u, 0x3F800000u, 12u, 2784u,
         0x42B40000u, 0x42200000u, 0x00272110u, 0x00272120u, 0x00272134u, 0x00272148u, 0x0027216Cu, 4u, 5u, 5u, 9u},
        {128u, 0x43980000u, 0x00000000u, 0x46EE4800u, 0x3F800000u, 0x3F800000u, 0x46EE4800u, 12u, 3248u,
         0x42F00000u, 0x42200000u, 0x0027219Cu, 0x002721ACu, 0x002721C0u, 0x002721D4u, 0x002721F8u, 4u, 5u, 5u, 9u},
        {112u, 0x41980000u, 0x42CC0000u, 0x46EE4800u, 0x3F800000u, 0x3F800000u, 0x42CC0000u, 13u, 3712u,
         0x42C80000u, 0x42200000u, 0x0027222Cu, 0x0027223Cu, 0x00272250u, 0x00272264u, 0x00272288u, 4u, 5u, 5u, 9u},
    };
    li(c, v1, 2u);
    c.r[a1].d[0] = g.read16(self + 60u);
    g.cycles(11);
    if (c.r[a1].d[0] == 2ull) {
        g.cycles(2);
        co_await g.invoke(fn::select_model_sequence_002733D0, 0x002722D8u);
        c.r[v1].d[0] = c.r[v0].d[0] & 255ull;
        g.cycles(3);
        if (c.r[v1].d[0] != 0ull) {
            g.cycles(8);
            co_return c.r[v0].d[0];
        }
        g.cycles(2);
        co_await g.invoke(fn::return_constant_two_002B5760, 0x002722ECu);
        c.r[v0].d[0] = c.r[v0].d[0] & 65535ull;
        std::uint32_t corrido = 0u;
        if (c.r[v0].d[0] != 0ull) {
            li(c, v0, f32(-16.0f));
            corrido = 0xC1800000u;
        }
        li(c, v0, f32(412.0f));
        g.cycles(6);
        li(c, v1, f32(39936.0f));
        c.f[0] = fp::ee::add(c.fcr31, 0x43CE0000u, corrido);
        g.write32(c.r[sp].w[0] + 96u, f32(60.0f));
        g.write32(c.r[sp].w[0] + 108u, f32(1.0f));
        li(c, v0, f32(40050.0f));
        g.write32(c.r[sp].w[0] + 104u, f32(40050.0f));
        g.write32(c.r[sp].w[0] + 100u, c.f[0]);
        g.cycles(14);
        co_await g.invoke(g.read32(g.read32(self + 56u) + 100u), 0x00272348u, self64);
        const std::uint64_t indice = c.r[v0].d[0];
        g.cycles(5);
        co_await g.invoke(g.read32(g.read32(self + 56u) + 84u), 0x0027235Cu, self64);
        g.cycles(4);
        co_await g.invoke(g.read32(g.read32(self + 56u) + 84u), 0x0027236Cu, self64);
        li(c, v0, g.read32(self + 80u));
        li(c, v1, u32(indice) * 464u);
        const std::uint64_t elem = word(c.r[v0].w[0] + c.r[v1].w[0]);
        g.cycles(10);
        co_await g.invoke(fn::sprite_set_position_0014C5C0, 0x00272394u, elem, c.r[sp].w[0] + 96u);
        c.f[12] = 0u;
        g.cycles(4);
        co_await g.invoke(fn::store_f12_then_method_28_003AFA90, 0x002723A4u, elem, 1u);
        c.f[13] = f32(1.0f);
        c.f[12] = 0u;
        li(c, v0, f32(30.0f));
        c.f[14] = f32(30.0f);
        g.cycles(9);
        co_await g.invoke(fn::build_vectors_then_call_3af530_003AF4E0, 0x002723C8u, elem, 3u, 0u);
        li(c, v1, 4u);
        g.write16(self, 4u);
        g.write16(self + 60u, 0u);
        g.cycles(3);
    } else {
        li(c, v1, 1u);
        g.cycles(3);
        if (c.r[a1].d[0] == 1ull) {
            g.cycles(4);
            co_await g.invoke(g.read32(g.read32(self + 56u) + 84u), 0x002722A8u);
            const std::uint64_t cuenta = c.r[v0].d[0];
            c.r[v1].d[0] = 0ull < cuenta ? 1ull : 0ull;
            g.cycles(4);
            bool activo = false;
            if (c.r[v1].d[0] != 0ull) {
                g.cycles(1);
                // FUN_00271E70: recorre los elementos de 464 bytes hasta que menu_panel_has_busy_child_003AFAE0 de distinto de 0
                for (std::uint64_t n = 0, off = 0;;) {
                    li(c, v0, g.read32(self + 80u));
                    g.cycles(3);
                    co_await g.invoke(fn::menu_panel_has_busy_child_003AFAE0, 0x002723ECu, c.r[v0].w[0] + u32(off));
                    c.r[v1].d[0] = (0ull < c.r[v0].d[0] ? 1ull : 0ull) ^ 1ull;
                    g.cycles(4);
                    if (c.r[v1].d[0] == 0ull) {
                        g.cycles(2);
                        activo = true;
                        co_await g.loop(0x002722B8u);
                        break;
                    }
                    n = word(u32(n) + 1u);
                    c.r[v1].d[0] = n < cuenta ? 1ull : 0ull;
                    g.cycles(4);
                    off = word(u32(off) + 464u);
                    if (c.r[v1].d[0] == 0ull) {
                        g.cycles(2);
                        co_await g.loop(0x002722B8u);
                        break;
                    }
                    co_await g.loop(0x002723E0u);
                }
            }
            g.cycles(2);
            if (activo) {
                g.cycles(8);
                co_return c.r[v0].d[0];
            }
        } else {
            g.cycles(2);
            if (c.r[a1].d[0] != 0ull) {
                g.cycles(11);
                co_return c.r[v0].d[0];
            }
            for (const auto &e : tabla) {
                for (std::uint32_t i = 0; i < 4u; ++i) g.write32(c.r[sp].w[0] + e[0] + 4u * i, e[1 + i]);
                li(c, v0, e[5]);
                if (e[6] != 0xFFFFFFFFu) li(c, v1, e[6]);
                g.cycles(e[7]);
                co_await g.invoke(g.read32(g.read32(self + 56u) + 84u), e[11], self64);
                g.cycles(e[16]);
                co_await g.invoke(g.read32(g.read32(self + 56u) + 84u), e[12], self64);
                li(c, v0, g.read32(self + 80u));
                const std::uint64_t elem = word(c.r[v0].w[0] + e[8]);
                g.cycles(e[17]);
                co_await g.invoke(fn::sprite_set_position_0014C5C0, e[13], elem, c.r[sp].w[0] + e[0]);
                if (e[9] != 0u) li(c, v0, e[9]);
                c.f[12] = e[9];
                g.cycles(e[18]);
                co_await g.invoke(fn::store_f12_then_method_28_003AFA90, e[14], elem, 1u);
                li(c, v0, f32(1.0f));
                c.f[13] = f32(1.0f);
                c.f[12] = 0u;
                if (e[10] != 0u) li(c, v0, e[10]);
                c.f[14] = e[10];
                g.cycles(e[19]);
                co_await g.invoke(fn::build_vectors_then_call_3af530_003AF4E0, e[15], elem, 3u, 0u);
            }
        }
        c.r[v1].d[0] = g.read16(self + 60u);
        li(c, v1, c.r[v1].w[0] + 1u);
        g.cycles(4);
        g.write16(self + 60u, u16(c.r[v1].w[0]));
    }
    g.cycles(9);
    co_return c.r[v0].d[0];
}

// FUN_002715B0: estados de entrada de los siete elementos de un panel de modo (u16 +60 del objeto). Estado 0: pone
// la posicion de cada elemento (sprite_set_position_0014C5C0 con el vector de la pila), store_f12_then_method_28_003AFA90 con 1 y
// build_vectors_then_call_3af530_003AF4E0 con 3, despues de dos llamadas al metodo +84 del objeto, y avanza el estado. Estado 1: si algun
// elemento del arreglo +80 (464 bytes cada uno) sigue activo segun menu_panel_has_busy_child_003AFAE0 sale; si no avanza. Estado 2: llama
// a select_model_sequence_002733D0 (sale si da distinto de 0), si return_constant_two_002B5760 da distinto de 0 resta 16.0 a la segunda
// coordenada (412.0), ubica el elemento que elige el metodo +100 y deja +0 = 4 y +60 = 0.
Task mode_panel_items_enter_2715b0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = c.r[a0].w[0];
    const std::uint64_t self64 = c.r[a0].d[0];
    // FUN_002715B0: una fila por elemento: pila, cuatro palabras del vector, v0 y v1 antes del metodo (0xFFFFFFFF = v1
    // sin tocar), ciclos, desplazamiento en +80, f12 de store_f12_then_method_28_003AFA90, f14 de build_vectors_then_call_3af530_003AF4E0, cinco retornos y ciclos
    static constexpr std::uint32_t tabla[7][20] = {
        {208u, 0x00000000u, 0x00000000u, 0x46EA6000u, 0x3F800000u, 0x3F800000u, 0x00000001u, 11u, 4640u,
         0x00000000u, 0x00000000u, 0x00271624u, 0x00271634u, 0x00271648u, 0x00271658u, 0x00271678u, 4u, 5u, 4u, 8u},
        {192u, 0x42080000u, 0x438C0000u, 0x46EE4800u, 0x3F800000u, 0x3F800000u, 0x438C0000u, 13u, 2320u,
         0x00000000u, 0x41F00000u, 0x002716ACu, 0x002716BCu, 0x002716D0u, 0x002716E0u, 0x00271704u, 4u, 5u, 4u, 9u},
        {176u, 0x42400000u, 0x43400000u, 0x46EE4800u, 0x3F800000u, 0x3F800000u, 0x43400000u, 13u, 2784u,
         0x42480000u, 0x41F00000u, 0x00271738u, 0x00271748u, 0x0027175Cu, 0x00271770u, 0x00271794u, 4u, 5u, 5u, 9u},
        {160u, 0x00000000u, 0x43820000u, 0x46EE4800u, 0x3F800000u, 0x3F800000u, 0x46EE4800u, 12u, 3248u,
         0x41F00000u, 0x41F00000u, 0x002717C4u, 0x002717D4u, 0x002717E8u, 0x002717FCu, 0x00271820u, 4u, 5u, 5u, 9u},
        {144u, 0x41000000u, 0x43110000u, 0x46EE4800u, 0x3F800000u, 0x3F800000u, 0x43110000u, 13u, 3712u,
         0x428C0000u, 0x41F00000u, 0x00271854u, 0x00271864u, 0x00271878u, 0x0027188Cu, 0x002718B0u, 4u, 5u, 5u, 9u},
        {128u, 0x41800000u, 0x00000000u, 0x46EE4800u, 0x3F800000u, 0x3F800000u, 0x46EE4800u, 12u, 4176u,
         0x42B40000u, 0x42A00000u, 0x002718E0u, 0x002718F0u, 0x00271904u, 0x00271918u, 0x0027193Cu, 4u, 5u, 5u, 9u},
        {112u, 0x43280000u, 0x42000000u, 0x46EE4800u, 0x3F800000u, 0x3F800000u, 0x42000000u, 13u, 1856u,
         0x42DC0000u, 0x42F00000u, 0x00271970u, 0x00271980u, 0x00271994u, 0x002719A8u, 0x002719CCu, 4u, 5u, 5u, 9u},
    };
    li(c, v1, 2u);
    c.r[a1].d[0] = g.read16(self + 60u);
    g.cycles(11);
    if (c.r[a1].d[0] == 2ull) {
        g.cycles(2);
        co_await g.invoke(fn::select_model_sequence_002733D0, 0x00271A1Cu);
        c.r[v1].d[0] = c.r[v0].d[0] & 255ull;
        g.cycles(3);
        if (c.r[v1].d[0] != 0ull) {
            g.cycles(8);
            co_return c.r[v0].d[0];
        }
        g.cycles(2);
        co_await g.invoke(fn::return_constant_two_002B5760, 0x00271A30u);
        c.r[v0].d[0] = c.r[v0].d[0] & 65535ull;
        std::uint32_t corrido = 0u;
        if (c.r[v0].d[0] != 0ull) {
            li(c, v0, f32(-16.0f));
            corrido = 0xC1800000u;
        }
        li(c, v0, f32(412.0f));
        g.cycles(6);
        li(c, v1, f32(39936.0f));
        c.f[0] = fp::ee::add(c.fcr31, 0x43CE0000u, corrido);
        g.write32(c.r[sp].w[0] + 96u, f32(60.0f));
        g.write32(c.r[sp].w[0] + 108u, f32(1.0f));
        li(c, v0, f32(40050.0f));
        g.write32(c.r[sp].w[0] + 104u, f32(40050.0f));
        g.write32(c.r[sp].w[0] + 100u, c.f[0]);
        g.cycles(14);
        co_await g.invoke(g.read32(g.read32(self + 56u) + 100u), 0x00271A8Cu, self64);
        const std::uint64_t indice = c.r[v0].d[0];
        g.cycles(5);
        co_await g.invoke(g.read32(g.read32(self + 56u) + 84u), 0x00271AA0u, self64);
        g.cycles(4);
        co_await g.invoke(g.read32(g.read32(self + 56u) + 84u), 0x00271AB0u, self64);
        li(c, v0, g.read32(self + 80u));
        li(c, v1, u32(indice) * 464u);
        const std::uint64_t elem = word(c.r[v0].w[0] + c.r[v1].w[0]);
        g.cycles(10);
        co_await g.invoke(fn::sprite_set_position_0014C5C0, 0x00271AD8u, elem, c.r[sp].w[0] + 96u);
        c.f[12] = 0u;
        g.cycles(4);
        co_await g.invoke(fn::store_f12_then_method_28_003AFA90, 0x00271AE8u, elem, 1u);
        c.f[13] = f32(1.0f);
        c.f[12] = 0u;
        li(c, v0, f32(30.0f));
        c.f[14] = f32(30.0f);
        g.cycles(9);
        co_await g.invoke(fn::build_vectors_then_call_3af530_003AF4E0, 0x00271B0Cu, elem, 3u, 0u);
        li(c, v1, 4u);
        g.write16(self, 4u);
        g.write16(self + 60u, 0u);
        g.cycles(3);
    } else {
        li(c, v1, 1u);
        g.cycles(3);
        if (c.r[a1].d[0] == 1ull) {
            g.cycles(4);
            co_await g.invoke(g.read32(g.read32(self + 56u) + 84u), 0x002719ECu);
            const std::uint64_t cuenta = c.r[v0].d[0];
            c.r[v1].d[0] = 0ull < cuenta ? 1ull : 0ull;
            g.cycles(4);
            bool activo = false;
            if (c.r[v1].d[0] != 0ull) {
                g.cycles(1);
                // FUN_002715B0: recorre los elementos de 464 bytes hasta que menu_panel_has_busy_child_003AFAE0 de distinto de 0
                for (std::uint64_t n = 0, off = 0;;) {
                    li(c, v0, g.read32(self + 80u));
                    g.cycles(3);
                    co_await g.invoke(fn::menu_panel_has_busy_child_003AFAE0, 0x00271B30u, c.r[v0].w[0] + u32(off));
                    c.r[v1].d[0] = (0ull < c.r[v0].d[0] ? 1ull : 0ull) ^ 1ull;
                    g.cycles(4);
                    if (c.r[v1].d[0] == 0ull) {
                        g.cycles(2);
                        activo = true;
                        co_await g.loop(0x002719FCu);
                        break;
                    }
                    n = word(u32(n) + 1u);
                    c.r[v1].d[0] = n < cuenta ? 1ull : 0ull;
                    g.cycles(4);
                    off = word(u32(off) + 464u);
                    if (c.r[v1].d[0] == 0ull) {
                        g.cycles(2);
                        co_await g.loop(0x002719FCu);
                        break;
                    }
                    co_await g.loop(0x00271B24u);
                }
            }
            g.cycles(2);
            if (activo) {
                g.cycles(8);
                co_return c.r[v0].d[0];
            }
        } else {
            g.cycles(2);
            if (c.r[a1].d[0] != 0ull) {
                g.cycles(11);
                co_return c.r[v0].d[0];
            }
            for (const auto &e : tabla) {
                for (std::uint32_t i = 0; i < 4u; ++i) g.write32(c.r[sp].w[0] + e[0] + 4u * i, e[1 + i]);
                li(c, v0, e[5]);
                if (e[6] != 0xFFFFFFFFu) li(c, v1, e[6]);
                g.cycles(e[7]);
                co_await g.invoke(g.read32(g.read32(self + 56u) + 84u), e[11], self64);
                g.cycles(e[16]);
                co_await g.invoke(g.read32(g.read32(self + 56u) + 84u), e[12], self64);
                li(c, v0, g.read32(self + 80u));
                const std::uint64_t elem = word(c.r[v0].w[0] + e[8]);
                g.cycles(e[17]);
                co_await g.invoke(fn::sprite_set_position_0014C5C0, e[13], elem, c.r[sp].w[0] + e[0]);
                if (e[9] != 0u) li(c, v0, e[9]);
                c.f[12] = e[9];
                g.cycles(e[18]);
                co_await g.invoke(fn::store_f12_then_method_28_003AFA90, e[14], elem, 1u);
                li(c, v0, f32(1.0f));
                c.f[13] = f32(1.0f);
                c.f[12] = 0u;
                if (e[10] != 0u) li(c, v0, e[10]);
                c.f[14] = e[10];
                g.cycles(e[19]);
                co_await g.invoke(fn::build_vectors_then_call_3af530_003AF4E0, e[15], elem, 3u, 0u);
            }
        }
        c.r[v1].d[0] = g.read16(self + 60u);
        li(c, v1, c.r[v1].w[0] + 1u);
        g.cycles(4);
        g.write16(self + 60u, u16(c.r[v1].w[0]));
    }
    g.cycles(9);
    co_return c.r[v0].d[0];
}

// FUN_00197EC0: alterna los dos paneles del menu de modos (punteros en +120/+124, tiempos en +168/+172, activo en
// +144, estado en +164, pedido en +156, actual en +148). Paso global de tiempo en 0x511710. Si el pedido es 13
// borra el tiempo del activo. Estado 0: si pedido != actual avanza al estado 1; luego avanza el tiempo del activo.
// Estado 1: prepara el otro panel (textura +116 + actual * 64 en +160, x = 0, y = 180.0, set_float_at_12_0015F010 con 0.0,
// sprite_set_depth_0014C5F0 con 6.0 + escala de 0x4655CC, metodos +36 y +40), avanza el estado y su tiempo; si llego a 60.0 lo
// desplaza en x. Estado 2: escala el otro panel (+204) con 0.1 * paso hasta 1.0 y luego avanza el estado. Estado
// 3: cierra el activo (metodo +44), sprite_set_depth_0014C5F0 con 5.0 + escala, alterna el activo, copia el pedido y vuelve al
// estado 0. Avanzar el tiempo: suma el paso a +168; al llegar a 60.0 lo fija y suma 0.1 * paso a +172 del panel
// (tope 196.0), pone +180 = 180.0 + x y llama al metodo +36.
Task mode_select_panel_swap_anim_00197EC0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = c.r[a0].w[0];
    // suma el paso al tiempo +168 del panel activo; true si sigue por debajo de 60.0
    const auto suma_tiempo = [&](int ciclos) -> bool {
        li(c, v1, 0x00510000u);
        li(c, a0, g.read32(self + menu_seleccion_deslizante::panel_activo));
        const std::uint32_t paso = g.read32(dato::paso_tiempo_combate);
        li(c, v1, f32(60.0f));
        c.f[0] = c.r[v1].w[0];
        li(c, v1, c.r[a0].w[0] << 2);
        li(c, a1, self + c.r[v1].w[0]);
        const std::uint32_t t = g.read32(c.r[a1].w[0] + 168u);
        li(c, a0, g.read32(c.r[a1].w[0] + 120u));
        li(c, v1, c.r[a1].w[0] + 168u);
        const std::uint32_t x = fp::ee::add(c.fcr31, t, paso);
        fpu_compare(c, fp::key(x) < fp::key(c.f[0]));
        g.cycles(ciclos);
        g.write32(c.r[a1].w[0] + 168u, x);
        return (c.fcr31 & kFpuCondition) != 0;
    };
    // fija el tiempo en 60.0 y suma 0.1 * paso a +172 del panel; true si quedo en o bajo 196.0
    const auto avanza_x = [&](std::uint32_t ranura, int ciclos) -> bool {
        g.write32(ranura, c.f[0]);
        li(c, v0, 0x3DCC0000u);
        c.r[v1].d[0] = c.r[v0].d[0] | 52429ull;  // = 0.1f
        li(c, v0, 0x00510000u);
        const std::uint32_t x0 = g.read32(c.r[a0].w[0] + 172u);
        const std::uint32_t paso = g.read32(dato::paso_tiempo_combate);
        const std::uint32_t k = c.r[v1].w[0];
        li(c, v1, f32(196.0f));
        c.f[0] = c.r[v1].w[0];
        c.facc = fp::ee::add(c.fcr31, 0u, x0);
        const std::uint32_t x = fp::ee::madd(c.fcr31, c.facc, k, paso);
        fpu_compare(c, fp::key(x) <= fp::key(c.f[0]));
        g.cycles(ciclos);
        g.write32(c.r[a0].w[0] + 172u, x);
        return (c.fcr31 & kFpuCondition) != 0;
    };
    // +180 = 180.0 + x; devuelve el metodo +36 del panel
    const auto fija_y = [&]() -> std::uint32_t {
        const std::uint32_t x = g.read32(c.r[a0].w[0] + 172u);
        li(c, v0, f32(180.0f));
        c.f[0] = c.r[v0].w[0];
        c.f[0] = fp::ee::add(c.fcr31, c.f[0], x);
        g.write32(c.r[a0].w[0] + 180u, c.f[0]);
        const std::uint32_t fn = g.read32(g.read32(c.r[a0].w[0] + 8u) + 36u);
        g.cycles(10);
        return fn;
    };
    li(c, v1, 13u);
    li(c, a1, g.read32(self + menu_seleccion_deslizante::panel_activo));
    li(c, a0, g.read32(self + 156u));
    const std::uint32_t otro = c.r[a1].d[0] == 0ull ? 1u : 0u;
    g.cycles(12);
    if (c.r[a0].d[0] == c.r[v1].d[0]) {
        li(c, v1, c.r[a1].w[0] << 2);
        li(c, v1, c.r[v1].w[0] + self);
        g.cycles(4);
        g.write32(c.r[v1].w[0] + 168u, 0u);
        co_await g.loop(0x00197EF0u);
    }
    li(c, a0, g.read32(self + menu_seleccion_deslizante::paso_intercambio));
    li(c, v1, 3u);
    g.cycles(4);
    const std::uint32_t estado = c.r[a0].w[0];
    if (estado == 3u) {
        // estado 3: cierra el panel activo y alterna
        li(c, v0, g.read32(self + menu_seleccion_deslizante::panel_activo));
        li(c, v0, c.r[v0].w[0] << 2);
        li(c, v0, c.r[v0].w[0] + self);
        li(c, a0, g.read32(c.r[v0].w[0] + 120u));
        std::uint32_t fn = g.read32(g.read32(c.r[a0].w[0] + 8u) + 44u);
        g.cycles(8);
        co_await g.invoke(fn, 0x00198290u);
        li(c, v0, otro << 2);
        li(c, v1, f32(5.0f));
        li(c, a0, c.r[v0].w[0] + self);
        li(c, v0, 0x00460000u);
        const std::uint32_t ranura = c.r[a0].w[0] + 120u;
        c.f[0] = g.read32(0x004655CCu);
        li(c, a0, g.read32(ranura));
        g.cycles(10);
        c.f[12] = fp::ee::add(c.fcr31, c.r[v1].w[0], c.f[0]);
        co_await g.invoke(fn::sprite_set_depth_0014C5F0, 0x001982B8u);
        li(c, a0, g.read32(ranura));
        fn = g.read32(g.read32(c.r[a0].w[0] + 8u) + 36u);
        g.cycles(5);
        co_await g.invoke(fn, 0x001982CCu);
        li(c, a1, g.read32(self + menu_seleccion_deslizante::panel_activo));
        li(c, a0, c.r[a1].d[0] == 0ull ? 1u : 0u);
        g.write32(self + menu_seleccion_deslizante::panel_activo, c.r[a0].w[0]);
        li(c, a0, g.read32(self + menu_seleccion_deslizante::opcion_elegida));
        g.write32(self + 156u, c.r[a0].w[0]);
        g.write32(self + menu_seleccion_deslizante::paso_intercambio, 0u);
        li(c, a0, (g.read32(self + menu_seleccion_deslizante::panel_activo) << 2) + self);
        g.write32(c.r[a0].w[0] + 168u, 0u);
        if (suma_tiempo(26)) {
            g.cycles(6);
            co_return c.r[v0].d[0];
        }
        if (!avanza_x(c.r[v1].w[0], 15)) {
            g.write32(c.r[a0].w[0] + 172u, c.f[0]);
            g.cycles(1);
        }
        co_await g.invoke(fija_y(), 0x0019839Cu);
        g.cycles(7);
        co_return c.r[v0].d[0];
    }
    li(c, v1, 2u);
    g.cycles(3);
    if (estado == 2u) {
        // estado 2: escala el otro panel hasta 1.0
        li(c, v1, otro << 2);
        li(c, v0, 0x3DCC0000u);
        li(c, v1, c.r[v1].w[0] + self);
        c.r[v0].d[0] = c.r[v0].d[0] | 52429ull;  // = 0.1f
        const std::uint32_t ranura = c.r[v1].w[0] + 120u;
        li(c, v1, g.read32(ranura));
        const std::uint32_t k = c.r[v0].w[0];
        c.f[0] = 0u;
        li(c, v0, 0x00510000u);
        const std::uint32_t paso = g.read32(dato::paso_tiempo_combate);
        const std::uint32_t s = g.read32(c.r[v1].w[0] + 204u);
        li(c, a0, c.r[v1].w[0] + 192u);
        c.facc = fp::ee::add(c.fcr31, c.f[0], s);
        g.cycles(15);
        c.f[12] = fp::ee::madd(c.fcr31, c.facc, k, paso);
        co_await g.invoke(fn::set_float_at_12_0015F010, 0x00198194u);
        li(c, v1, g.read32(ranura));
        li(c, v0, f32(1.0f));
        c.f[12] = c.r[v0].w[0];
        c.f[0] = g.read32(c.r[v1].w[0] + 204u);
        fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[12]));
        g.cycles(7);
        if (!(c.fcr31 & kFpuCondition)) {
            g.cycles(2);
            co_await g.invoke(fn::set_float_at_12_0015F010, 0x00198444u, c.r[v1].w[0] + 192u);
            li(c, v0, g.read32(self + menu_seleccion_deslizante::paso_intercambio) + 1u);
            g.cycles(4);
            g.write32(self + menu_seleccion_deslizante::paso_intercambio, c.r[v0].w[0]);
            co_await g.loop(0x001981B0u);
        }
        li(c, a0, g.read32(ranura));
        const std::uint32_t fn = g.read32(g.read32(c.r[a0].w[0] + 8u) + 36u);
        g.cycles(5);
        co_await g.invoke(fn, 0x001981C4u);
        if (suma_tiempo(14)) {
            g.cycles(6);
            co_return c.r[v0].d[0];
        }
        if (!avanza_x(c.r[v1].w[0], 16)) {
            g.write32(c.r[a0].w[0] + 172u, c.f[0]);
            g.cycles(1);
        }
        co_await g.invoke(fija_y(), 0x00198268u);
        g.cycles(9);
        co_return c.r[v0].d[0];
    }
    li(c, v1, 1u);
    g.cycles(3);
    if (estado != 1u) {
        g.cycles(2);
        if (estado != 0u) {
            g.cycles(9);
            co_return c.r[v0].d[0];
        }
        // estado 0
        li(c, a0, g.read32(self + 156u));
        li(c, v1, g.read32(self + menu_seleccion_deslizante::opcion_elegida));
        g.cycles(4);
        if (c.r[a0].d[0] != c.r[v1].d[0]) {
            li(c, v1, g.read32(self + menu_seleccion_deslizante::paso_intercambio) + 1u);
            g.cycles(4);
            g.write32(self + menu_seleccion_deslizante::paso_intercambio, c.r[v1].w[0]);
            co_await g.loop(0x00197F38u);
        }
        if (suma_tiempo(14)) {
            g.cycles(6);
            co_return c.r[v0].d[0];
        }
        if (!avanza_x(c.r[v1].w[0], 16)) {
            g.write32(c.r[a0].w[0] + 172u, c.f[0]);
            g.cycles(1);
        }
        co_await g.invoke(fija_y(), 0x00197FDCu);
        g.cycles(9);
        co_return c.r[v0].d[0];
    }
    // estado 1: prepara el otro panel
    const std::uint32_t desp = otro << 2;
    li(c, a1, g.read32(self + menu_seleccion_deslizante::opcion_elegida));
    li(c, a2, desp + self);
    li(c, a0, g.read32(self + 116u));
    li(c, v0, g.read32(c.r[a2].w[0] + 120u));
    li(c, v1, f32(180.0f));
    c.f[12] = 0u;
    g.cycles(7);
    const std::uint32_t ranura = c.r[a2].w[0] + 120u;
    li(c, a1, c.r[a1].w[0] << 6);
    li(c, a0, c.r[a0].w[0] + c.r[a1].w[0]);
    g.write32(c.r[v0].w[0] + 160u, c.r[a0].w[0]);
    li(c, v0, g.read32(ranura));
    g.write32(c.r[v0].w[0] + 172u, 0u);
    li(c, v0, g.read32(ranura));
    g.write32(c.r[v0].w[0] + 180u, c.r[v1].w[0]);
    li(c, v0, g.read32(ranura));
    g.cycles(11);
    co_await g.invoke(fn::set_float_at_12_0015F010, 0x0019802Cu, c.r[v0].w[0] + 192u);
    li(c, v0, 0x00460000u);
    li(c, v1, f32(6.0f));
    c.f[0] = g.read32(0x004655CCu);
    li(c, a0, g.read32(ranura));
    g.cycles(7);
    c.f[12] = fp::ee::add(c.fcr31, c.r[v1].w[0], c.f[0]);
    co_await g.invoke(fn::sprite_set_depth_0014C5F0, 0x00198048u);
    li(c, a0, g.read32(ranura));
    std::uint32_t fn = g.read32(g.read32(c.r[a0].w[0] + 8u) + 36u);
    g.cycles(5);
    co_await g.invoke(fn, 0x0019805Cu);
    li(c, a0, g.read32(ranura));
    fn = g.read32(g.read32(c.r[a0].w[0] + 8u) + 40u);
    g.cycles(5);
    co_await g.invoke(fn, 0x00198070u);
    li(c, a3, g.read32(self + menu_seleccion_deslizante::paso_intercambio));
    li(c, a0, f32(60.0f));
    c.f[0] = c.r[a0].w[0];
    li(c, a2, desp + self);
    li(c, v1, 0x00510000u);
    li(c, a1, c.r[a2].w[0] + 168u);
    li(c, a0, c.r[a3].w[0] + 1u);
    g.write32(self + menu_seleccion_deslizante::paso_intercambio, c.r[a0].w[0]);
    const std::uint32_t paso = g.read32(dato::paso_tiempo_combate);
    li(c, a0, g.read32(ranura));
    const std::uint32_t t = fp::ee::add(c.fcr31, g.read32(c.r[a2].w[0] + 168u), paso);
    fpu_compare(c, fp::key(t) < fp::key(c.f[0]));
    g.cycles(15);
    g.write32(c.r[a2].w[0] + 168u, t);
    if (!(c.fcr31 & kFpuCondition)) {
        // el otro panel llego a 60.0: lo desplaza en x
        if (!avanza_x(c.r[a1].w[0], 16)) {
            g.cycles(2);
            g.write32(c.r[a0].w[0] + 172u, c.f[0]);
            co_await g.loop(0x00198404u);
        }
        co_await g.invoke(fija_y(), 0x0019842Cu);
        g.cycles(2);
        co_await g.loop(0x001980ACu);
    }
    if (suma_tiempo(14)) {
        g.cycles(6);
        co_return c.r[v0].d[0];
    }
    if (!avanza_x(c.r[v1].w[0], 16)) {
        g.write32(c.r[a0].w[0] + 172u, c.f[0]);
        g.cycles(1);
    }
    co_await g.invoke(fija_y(), 0x00198150u);
    g.cycles(9);
    co_return c.r[v0].d[0];
}

// FUN_002707A0: flujo de una escena de seleccion con paso en u16 +60. 0: si no hay objeto global (gp-28972) lo
// crea (36 bytes, request_construct_clear_002686D0) y lo inicia con set_byte_34_reset_short_32_002685E0; luego sigue. 1: espera que el u16 +32 del global
// llegue a 20, refresca el objeto +64 (task_add_child_00137320, metodo +104) y, si gp-28976 esta marcado, lanza stream_object_setup_001CCB90
// (8214) y pasa a 20; si no, pide el texto del objeto +92 (metodo +80) para resource_set_load_003ADD10 y pasa a 10. 10: espera
// resource_set_check_any_entry_busy_003ADBA0 y lanza stream_object_setup_001CCB90. 11: arma el objeto +92 (mode_slots_build_00273860), lo reinicia, recorre sus entradas
// (set_float_at_12_0015F010 + metodo +36) y lo deja visible (object_reset_rows_and_notify_00189000). 12: espera sound_bank_load_step_return_pending_001CC980 y deja u16 +0 = 2.
// 20: espera sound_bank_load_step_return_pending_001CC980 y que el global llegue a 1000; crea el objeto de 384 bytes +68 (construct_00268120,
// mode_select_scene_load_models_camera_00267310). 21: espera resource_set_check_any_entry_busy_003ADBA0, arma el objeto +92 y recorre sus entradas dos veces (metodo +28 con
// call_each_present_003AFB80, y set_float_at_12_0015F010 + metodo +36). 22: espera screen_fade_is_done_00188A10, marca el byte +340 del objeto +68 y deja
// u16 +0 = 3.
Task mode_select_scene_flow_002707A0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = c.r[a0].w[0];
    li(c, v1, 22u);
    c.r[a1].d[0] = g.read16(self + tarea_con_estado::subpaso);
    g.cycles(11);
    const std::uint64_t paso = c.r[a1].d[0];
    if (paso == 22ull) {
        g.cycles(2);
        co_await g.invoke(fn::screen_fade_is_done_00188A10, 0x00270C0Cu, g.read32(self + tarea_con_estado::fundido_pantalla));
        g.cycles(2);
        if (c.r[v0].d[0] == 0ull) {
            g.cycles(8);
            co_return c.r[v0].d[0];
        }
        li(c, a0, g.read32(self + 68u));
        li(c, a1, 1u);
        li(c, v1, 3u);
        g.write8(c.r[a0].w[0] + 340u, 1u);
        g.write16(self, 3u);
        g.write16(self + tarea_con_estado::subpaso, 0u);
        g.cycles(15);
        co_return c.r[v0].d[0];
    }
    li(c, v1, 21u);
    g.cycles(3);
    if (paso == 21ull) {
        li(c, a0, g.read32(self + 76u));
        g.cycles(3);
        co_await g.invoke(fn::resource_set_check_any_entry_busy_003ADBA0, 0x00270B50u, c.r[a0].w[0], 0u - 1u);
        g.cycles(2);
        if (c.r[v0].d[0] != 0ull) {
            g.cycles(8);
            co_return c.r[v0].d[0];
        }
        g.cycles(3);
        co_await g.invoke(fn::resource_set_check_any_entry_busy_003ADBA0, 0x00270B64u, g.read32(self + 76u), 0u - 1u);
        g.cycles(3);
        co_await g.invoke(fn::entry_method_24_then_3ada60_003ADB20, 0x00270B70u, g.read32(self + 76u), 0u);
        c.r[a1].d[0] = c.r[v0].d[0];
        li(c, a2, g.read32(self + 72u));
        li(c, a3, g.read32(self + tarea_con_estado::fundido_pantalla));
        g.cycles(5);
        co_await g.invoke(fn::mode_slots_build_00273860, 0x00270B84u, g.read32(self + 92u));
        g.cycles(3);
        co_await g.invoke(fn::task_add_child_00137320, 0x00270B90u, self, g.read32(self + 92u));
        li(c, v0, g.read16(self + tarea_con_estado::subpaso) + 1u);
        g.write16(self + tarea_con_estado::subpaso, c.r[v0].w[0]);
        const std::uint32_t obj = g.read32(self + 92u);
        g.cycles(8);
        co_await g.invoke(g.read32(g.read32(obj + 56u) + 84u), 0x00270BB0u, obj);
        std::uint64_t n = c.r[v0].d[0];
        g.cycles(4);
        if (n != 0ull) {
            // primera pasada: metodo +28 de cada entrada (464 bytes) y call_each_present_003AFB80
            std::uint64_t i = 0ull;
            std::uint32_t off = 0u;
            g.cycles(1);
            for (;;) {
                li(c, v0, g.read32(obj + 80u) + off);
                li(c, a0, g.read32(c.r[v0].w[0] + 12u));
                const std::uint32_t fn = g.read32(g.read32(c.r[a0].w[0] + 16u) + 28u);
                g.cycles(7);
                co_await g.invoke(fn, 0x00270BE0u, c.r[a0].w[0], 1u);
                g.cycles(3);
                co_await g.invoke(fn::call_each_present_003AFB80, 0x00270BECu, g.read32(obj + 80u) + off);
                ++i;
                c.r[v0].d[0] = i < n ? 1ull : 0ull;
                g.cycles(4);
                off += 464u;
                if (i >= n) { break; }
                co_await g.loop(0x00270BC4u);
            }
            g.cycles(2);
        } else {
            g.cycles(1);
        }
        // segunda pasada: set_float_at_12_0015F010 y metodo +36 de cada entrada
        g.cycles(3);
        co_await g.invoke(g.read32(g.read32(obj + 56u) + 84u), 0x00270C74u, obj);
        n = c.r[v0].d[0];
        g.cycles(4);
        if (n == 0ull) {
            g.cycles(8);
            co_return c.r[v0].d[0];
        }
        std::uint64_t i = 0ull;
        std::uint32_t off = 0u;
        g.cycles(1);
        for (;;) {
            li(c, v0, g.read32(obj + 80u) + off);
            c.f[12] = 0u;
            g.cycles(5);
            co_await g.invoke(fn::set_float_at_12_0015F010, 0x00270C9Cu, c.r[v0].w[0] + 192u);
            li(c, v0, g.read32(obj + 80u));
            li(c, a0, c.r[v0].w[0] + off);
            const std::uint32_t fn = g.read32(g.read32(c.r[a0].w[0] + 8u) + 36u);
            g.cycles(6);
            co_await g.invoke(fn, 0x00270CB4u);
            ++i;
            c.r[v1].d[0] = i < n ? 1ull : 0ull;
            g.cycles(4);
            off += 464u;
            if (i >= n) { break; }
            co_await g.loop(0x00270C88u);
        }
        g.cycles(2);
        co_await g.loop(0x00270C2Cu);
        g.cycles(9);
        co_return c.r[v0].d[0];
    }
    li(c, v1, 20u);
    g.cycles(3);
    if (paso == 20ull) {
        g.cycles(2);
        co_await g.invoke(fn::sound_bank_load_step_return_pending_001CC980, 0x00270A64u, g.read32(self + 84u));
        g.cycles(2);
        if (c.r[v0].d[0] != 0ull) {
            g.cycles(8);
            co_return c.r[v0].d[0];
        }
        li(c, a0, g.read32(c.r[gp].w[0] - gp_::puntero_objeto_seleccion_modo));
        li(c, v1, 1000u);
        c.r[a0].d[0] = g.read16(c.r[a0].w[0] + 32u);
        g.cycles(5);
        if (c.r[a0].d[0] != c.r[v1].d[0]) {
            g.cycles(8);
            co_return c.r[v0].d[0];
        }
        g.write8(c.r[sp].w[0] + 104u, 3u);
        li(c, v0, 3u);
        li(c, a0, g.read32(self + 92u));
        g.cycles(12);
        co_await g.invoke(g.read32(g.read32(c.r[a0].w[0] + 56u) + 80u), 0x00270AB0u);
        c.r[a1].d[0] = c.r[v0].d[0];
        g.cycles(5);
        co_await g.invoke(fn::resource_set_load_003ADD10, 0x00270AC4u, g.read32(self + 76u), c.r[a1].d[0], c.r[sp].w[0] + 104u, 0u);
        const std::uint32_t marca = g.read16(c.r[gp].w[0] - gp_::modo_pantalla_seleccion_modo);
        g.cycles(3);
        co_await g.invoke(fn::operator_new_00100590, 0x00270AD0u, 384u);
        g.cycles(2);
        const std::uint64_t nuevo = c.r[v0].d[0];
        if (nuevo != 0ull) {
            g.cycles(2);
            c.r[a0].d[0] = nuevo;
            co_await g.invoke(fn::construct_00268120, 0x00270AE0u);
        }
        g.write32(self + 68u, u32(nuevo));
        li(c, v0, g.read32(c.r[gp].w[0] - gp_::puntero_objeto_seleccion_modo));
        g.cycles(8);
        co_await g.invoke(fn::mode_select_scene_load_models_camera_00267310, 0x00270B00u, g.read32(self + 68u), g.read32(self + 84u), marca,
                          g.read32(self + 72u), c.r[v0].w[0] + 20u);
        g.cycles(3);
        co_await g.invoke(fn::task_add_child_00137320, 0x00270B0Cu, self, g.read32(self + 68u));
        g.cycles(2);
        g.write16(c.r[gp].w[0] - gp_::modo_pantalla_seleccion_modo, 0u);
        co_await g.invoke(fn::get_game_001363C0, 0x00270B14u);
    } else {
        li(c, v1, 12u);
        g.cycles(3);
        if (paso == 12ull) {
            g.cycles(2);
            co_await g.invoke(fn::sound_bank_load_step_return_pending_001CC980, 0x00270A44u, g.read32(self + 84u));
            g.cycles(2);
            if (c.r[v0].d[0] != 0ull) {
                g.cycles(8);
                co_return c.r[v0].d[0];
            }
            li(c, v1, 2u);
            g.write16(self, 2u);
            g.cycles(4);
            g.write16(self + tarea_con_estado::subpaso, 0u);
            g.cycles(9);
            co_return c.r[v0].d[0];
        }
        li(c, v1, 11u);
        g.cycles(3);
        if (paso != 11ull) {
            li(c, v1, 10u);
            g.cycles(3);
            if (paso == 10ull) {
                li(c, a0, g.read32(self + 76u));
                g.cycles(3);
                co_await g.invoke(fn::resource_set_check_any_entry_busy_003ADBA0, 0x002708F4u, c.r[a0].w[0], 0u - 1u);
                g.cycles(2);
                if (c.r[v0].d[0] != 0ull) {
                    g.cycles(8);
                    co_return c.r[v0].d[0];
                }
                g.cycles(4);
                co_await g.invoke(fn::stream_object_setup_001CCB90, 0x0027090Cu, g.read32(self + 84u), 8214u, 0u - 1u);
                li(c, v1, g.read16(self + tarea_con_estado::subpaso) + 1u);
                g.cycles(4);
                g.write16(self + tarea_con_estado::subpaso, c.r[v1].w[0]);
                g.cycles(9);
                co_return c.r[v0].d[0];
            }
            li(c, v1, 1u);
            g.cycles(3);
            if (paso != 1ull) {
                g.cycles(2);
                if (paso != 0ull) {
                    g.cycles(11);
                    co_return c.r[v0].d[0];
                }
                li(c, v1, g.read32(c.r[gp].w[0] - gp_::puntero_objeto_seleccion_modo));
                g.cycles(3);
                if (c.r[v1].d[0] != 0ull) {
                    li(c, v1, g.read16(self + tarea_con_estado::subpaso) + 1u);
                    g.cycles(4);
                    g.write16(self + tarea_con_estado::subpaso, c.r[v1].w[0]);
                    g.cycles(9);
                    co_return c.r[v0].d[0];
                }
                // crea el objeto global de 36 bytes
                g.cycles(2);
                co_await g.invoke(fn::operator_new_00100590, 0x00270C3Cu, 36u);
                g.cycles(2);
                const std::uint64_t glob = c.r[v0].d[0];
                if (glob != 0ull) {
                    g.cycles(2);
                    c.r[a0].d[0] = glob;
                    co_await g.invoke(fn::request_construct_clear_002686D0, 0x00270C4Cu);
                }
                c.r[a0].d[0] = glob;
                c.r[a1].d[0] = 0ull;
                g.cycles(4);
                g.write32(c.r[gp].w[0] - gp_::puntero_objeto_seleccion_modo, u32(glob));
                co_await g.invoke(fn::set_byte_34_reset_short_32_002685E0, 0x00270C5Cu);
                g.cycles(2);
                c.r[v1].d[0] = g.read16(self + tarea_con_estado::subpaso);
                co_await g.loop(0x00270834u);
                li(c, v1, c.r[v1].w[0] + 1u);
                g.cycles(3);
                g.write16(self + tarea_con_estado::subpaso, c.r[v1].w[0]);
                g.cycles(9);
                co_return c.r[v0].d[0];
            }
            // paso 1
            li(c, v1, g.read32(c.r[gp].w[0] - gp_::puntero_objeto_seleccion_modo));
            c.r[v1].d[0] = g.read16(c.r[v1].w[0] + 32u);
            c.r[v1].d[0] = c.r[v1].sd[0] < 20ll ? 1ull : 0ull;
            g.cycles(5);
            if (c.r[v1].d[0] != 0ull) {
                g.cycles(8);
                co_return c.r[v0].d[0];
            }
            g.cycles(2);
            li(c, a1, g.read32(self + 64u));
            co_await g.invoke(fn::task_add_child_00137320, 0x0027085Cu);
            li(c, a0, g.read32(self + 64u));
            g.cycles(5);
            co_await g.invoke(g.read32(g.read32(c.r[a0].w[0] + 56u) + 104u), 0x00270870u);
            c.r[v0].d[0] = g.read16(c.r[gp].w[0] - gp_::modo_pantalla_seleccion_modo);
            g.cycles(3);
            if (c.r[v0].d[0] != 0ull) {
                g.cycles(4);
                co_await g.invoke(fn::stream_object_setup_001CCB90, 0x0027088Cu, g.read32(self + 84u), 8214u, 0u - 1u);
                li(c, v1, 20u);
                g.cycles(3);
                g.write16(self + tarea_con_estado::subpaso, 20u);
                g.cycles(9);
                co_return c.r[v0].d[0];
            }
            g.write8(c.r[sp].w[0] + 108u, 3u);
            li(c, v0, 3u);
            li(c, a0, g.read32(self + 92u));
            g.cycles(12);
            co_await g.invoke(g.read32(g.read32(c.r[a0].w[0] + 56u) + 80u), 0x002708C8u);
            c.r[a1].d[0] = c.r[v0].d[0];
            g.cycles(5);
            co_await g.invoke(fn::resource_set_load_003ADD10, 0x002708DCu, g.read32(self + 76u), c.r[a1].d[0], c.r[sp].w[0] + 108u, 0u);
            li(c, v1, 10u);
            g.cycles(3);
            g.write16(self + tarea_con_estado::subpaso, 10u);
            g.cycles(9);
            co_return c.r[v0].d[0];
        }
        // paso 11: arma el objeto +92 y lo reinicia
        g.cycles(3);
        co_await g.invoke(fn::resource_set_check_any_entry_busy_003ADBA0, 0x00270928u, g.read32(self + 76u), 0u - 1u);
        g.cycles(3);
        co_await g.invoke(fn::entry_method_24_then_3ada60_003ADB20, 0x00270934u, g.read32(self + 76u), 0u);
        c.r[a1].d[0] = c.r[v0].d[0];
        li(c, a2, g.read32(self + 72u));
        li(c, a3, g.read32(self + tarea_con_estado::fundido_pantalla));
        g.cycles(5);
        co_await g.invoke(fn::mode_slots_build_00273860, 0x00270948u, g.read32(self + 92u));
        g.cycles(3);
        co_await g.invoke(fn::task_add_child_00137320, 0x00270954u, self, g.read32(self + 92u));
        const std::uint32_t obj = g.read32(self + 92u);
        li(c, v0, 2u);
        g.write32(obj + 64u, 1u);
        g.write32(obj + 68u, 0u);
        g.write32(obj + 72u, 0u);
        li(c, v1, g.read32(obj + 64u));
        g.cycles(9);
        if (c.r[v1].d[0] != c.r[v0].d[0]) {
            g.cycles(2);
            if (c.r[v1].d[0] != 0ull) {
                g.cycles(2);
            } else {
                g.cycles(4);
                co_await g.invoke(g.read32(g.read32(obj + 56u) + 84u), 0x00270998u, obj);
                const std::uint64_t n = c.r[v0].d[0];
                g.cycles(4);
                if (n != 0ull) {
                    std::uint64_t i = 0ull;
                    std::uint32_t off = 0u;
                    g.cycles(1);
                    for (;;) {
                        li(c, v0, g.read32(obj + 80u) + off);
                        c.f[12] = 0u;
                        g.cycles(5);
                        co_await g.invoke(fn::set_float_at_12_0015F010, 0x002709C0u, c.r[v0].w[0] + 192u);
                        li(c, v0, g.read32(obj + 80u));
                        li(c, a0, c.r[v0].w[0] + off);
                        const std::uint32_t fn = g.read32(g.read32(c.r[a0].w[0] + 8u) + 36u);
                        g.cycles(6);
                        co_await g.invoke(fn, 0x002709D8u);
                        ++i;
                        c.r[v0].d[0] = i < n ? 1ull : 0ull;
                        g.cycles(4);
                        off += 464u;
                        if (i >= n) { break; }
                        co_await g.loop(0x002709ACu);
                    }
                }
            }
        }
        li(c, a0, 1u);
        g.write16(obj, 1u);
        li(c, v0, 0xFF7FFFFFu);
        g.write16(obj + 60u, 0u);
        li(c, v1, g.read32(self + 92u));
        g.write16(c.r[v1].w[0] + 88u, 1u);
        g.cycles(9);
        g.write32(c.r[v1].w[0] + 92u, c.r[v0].w[0]);
        co_await g.invoke(fn::get_game_001363C0, 0x00270A0Cu);
        li(c, a1, g.read32(c.r[v0].w[0] + juego::camara_principal));
        g.cycles(3);
        if (c.r[a1].d[0] != 0ull) {
            li(c, a1, c.r[a1].w[0] + camara::gestor_tareas);
            g.cycles(1);
        }
        li(c, v0, 0x00460000u);
        c.f[12] = g.read32(0x00460000u + 21712u);
        g.cycles(4);
        co_await g.invoke(fn::object_reset_rows_and_notify_00189000, 0x00270A2Cu, g.read32(self + tarea_con_estado::fundido_pantalla));
        li(c, v1, g.read16(self + tarea_con_estado::subpaso) + 1u);
        g.cycles(4);
        g.write16(self + tarea_con_estado::subpaso, c.r[v1].w[0]);
        g.cycles(9);
        co_return c.r[v0].d[0];
    }
    // cola del paso 20: object_reset_rows_and_notify_00189000 con el valor de 0x004654D0
    li(c, a1, g.read32(c.r[v0].w[0] + 8u));
    g.cycles(3);
    if (c.r[a1].d[0] != 0ull) {
        li(c, a1, c.r[a1].w[0] + 672u);
        g.cycles(1);
    }
    li(c, v0, 0x00460000u);
    c.f[12] = g.read32(0x00460000u + 21712u);
    g.cycles(4);
    co_await g.invoke(fn::object_reset_rows_and_notify_00189000, 0x00270B34u, g.read32(self + tarea_con_estado::fundido_pantalla));
    li(c, v1, g.read16(self + tarea_con_estado::subpaso) + 1u);
    g.cycles(4);
    g.write16(self + tarea_con_estado::subpaso, c.r[v1].w[0]);
    g.cycles(9);
    co_return c.r[v0].d[0];
}

// FUN_00362DC0: 60 sprites flotantes del menu (punteros en +64, estado en +1264, posiciones de 16 bytes desde
// +304). Paso 0: crea cada sprite (operator_new_00100590 de 384 bytes + sprite_construct_0014C240), lo inicializa y le da posicion y
// escala al azar (random_next_mt19937_001AF5B0). Paso 1: cuando el menu +60 no esta en reposo los mueve hacia arriba y regula
// el brillo +204 (set_float_at_12_0015F010); cuando si, espera task_finish_state_after_2_frames_0013EE30 y llama al metodo +44. Paso 1000: espera que
// cada sprite termine (task_finish_state_after_2_frames_0013EE30, metodo +44) y avanza. Paso 1001: si todos confirman (metodo +24) los
// destruye (metodo +8) y llama a call_136980_if_set_then_136cf0_00136940.
Task mode_select_floating_sprites_00362DC0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = c.r[a0].w[0];
    const std::uint64_t self64 = c.r[a0].d[0];
    // u32 de v0 a flotante como lo hace el juego; devuelve los ciclos del camino
    auto a_flotante = [&c](std::uint32_t &dst) -> std::int32_t {
        if (c.r[v0].sd[0] >= 0) {
            c.f[0] = c.r[v0].w[0];
            dst = fp::cvt_s_w(c.f[0]);
            return 3;
        }
        li(c, v1, c.r[v0].w[0] >> 1);
        c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
        c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
        c.f[0] = c.r[v1].w[0];
        dst = fp::cvt_s_w(c.f[0]);
        dst = fp::ee::add(c.fcr31, dst, dst);
        return 7;
    };
    // posicion inicial +304/+308/+312 de un sprite a partir de los dos numeros al azar
    auto coloca = [&](std::uint32_t p, std::uint32_t azar, std::uint32_t fr, std::uint32_t extra) {
        c.f[0] = fp::ee::sub(c.fcr31, azar, 0x42800000u);
        g.write32(p + 304u, c.f[0]);
        c.facc = fp::ee::add(c.fcr31, 0u, 0x43C20000u);
        c.f[0] = fp::ee::msub(c.fcr31, c.facc, 0x428C0000u, fr);
        g.write32(p + 308u, c.f[0]);
        c.f[0] = fp::ee::add(c.fcr31, g.read32(g.read32(self + seleccion_modo_flotante::menu_asociado) + 36u), extra);
        c.f[0] = fp::ee::add(c.fcr31, 0x3F000000u, c.f[0]);
        c.facc = fp::ee::add(c.fcr31, 0u, c.f[0]);
        c.f[0] = fp::ee::madd(c.fcr31, c.facc, 0x3F000000u, fr);
        g.write32(p + 312u, c.f[0]);
    };
    // copia la posicion +304/+308 al sprite de q+64 (y menos 5 veces +28 del menu)
    auto ajusta = [&](std::uint32_t p, std::uint32_t q) {
        c.facc = fp::ee::add(c.fcr31, 0u, g.read32(p + 308u));
        const std::uint32_t y = fp::ee::msub(c.fcr31, c.facc, 0x40A00000u, g.read32(g.read32(self + seleccion_modo_flotante::menu_asociado) + 28u));
        c.f[0] = g.read32(p + 304u);
        const std::uint32_t obj = g.read32(q + 64u);
        g.write32(obj + 32u, c.f[0]);
        g.write32(obj + 36u, y);
        return obj;
    };
    li(c, v1, 1001u);
    c.r[a0].d[0] = g.read16(self);
    g.cycles(15);
    const std::uint64_t paso = c.r[a0].d[0];
    if (paso == 1001ull) {
        // todos deben confirmar con el metodo +24
        bool todos = true;
        g.cycles(3);
        for (std::uint32_t i = 0;;) {
            li(c, v0, g.read32(self + i * 4u + 64u));
            li(c, a0, g.read32(c.r[v0].w[0] + 12u));
            g.cycles(6);
            co_await g.invoke(g.read32(g.read32(c.r[a0].w[0] + 16u) + 24u), 0x0036333Cu);
            g.cycles(2);
            if (c.r[v0].d[0] == 0ull) {
                g.cycles(2);
                todos = false;
                break;
            }
            ++i;
            li(c, v1, i < 60u ? 1u : 0u);
            g.cycles(4);
            if (i < 60u) {
                co_await g.loop(0x00363324u);
                continue;
            }
            g.cycles(1);
            break;
        }
        g.cycles(2);
        if (!todos) {
            g.cycles(11);
            co_return c.r[v0].d[0];
        }
        g.cycles(2);
        for (std::uint32_t i = 0; i < 60u;) {
            const std::uint32_t p = self + i * 4u;
            li(c, a0, g.read32(p + 64u));
            g.cycles(3);
            if (c.r[a0].d[0] != 0ull) {
                g.cycles(4);
                co_await g.invoke(g.read32(g.read32(c.r[a0].w[0] + 8u) + 8u), 0x0036338Cu, c.r[a0].d[0], 1u);
                g.cycles(1);
            }
            ++i;
            g.write32(p + 64u, 0u);
            li(c, v0, i < 60u ? 1u : 0u);
            g.cycles(5);
            if (i < 60u) {
                co_await g.loop(0x00363370u);
            }
        }
        g.cycles(2);
        co_await g.invoke(fn::call_136980_if_set_then_136cf0_00136940, 0x003633ACu, self64);
        g.cycles(13);
        co_return c.r[v0].d[0];
    }
    li(c, v1, 1000u);
    g.cycles(3);
    if (paso == 1000ull) {
        g.cycles(2);
        for (std::uint32_t i = 0; i < 60u;) {
            const std::uint32_t p = self + i * 4u;
            li(c, v0, g.read32(p + 64u));
            g.cycles(3);
            co_await g.invoke(fn::task_finish_state_after_2_frames_0013EE30, 0x003632E8u, g.read32(c.r[v0].w[0] + 12u));
            li(c, v1, 1u);
            g.cycles(3);
            if (c.r[v0].d[0] == 1ull) {
                li(c, a0, g.read32(p + 64u));
                g.cycles(5);
                co_await g.invoke(g.read32(g.read32(c.r[a0].w[0] + 8u) + 44u), 0x0036340Cu);
                g.cycles(2);
                co_await g.loop(0x003632F8u);
            } else {
                g.cycles(1);
            }
            ++i;
            li(c, v1, i < 60u ? 1u : 0u);
            g.cycles(4);
            if (i < 60u) {
                co_await g.loop(0x003632DCu);
            }
        }
        li(c, v1, g.read16(self) + 1u);
        g.cycles(4);
        g.write16(self, c.r[v1].w[0]);
        g.cycles(13);
        co_return c.r[v0].d[0];
    }
    li(c, v1, 1u);
    g.cycles(3);
    if (paso == 1ull) {
        li(c, v0, 0x00480000u);
        const std::uint32_t reposo = g.read32(0x00480000u - 23488u);
        const std::uint32_t extra = g.read32(0x00480000u - 23464u);
        g.cycles(7);
        for (std::uint32_t i = 0; i < 60u;) {
            const std::uint32_t p1 = self + i * 16u;
            const std::uint32_t p2 = self + i * 4u;
            li(c, v0, g.read32(self + seleccion_modo_flotante::menu_asociado));
            c.f[0] = g.read32(c.r[v0].w[0] + 28u);
            fpu_compare(c, fp::key(reposo) == fp::key(c.f[0]));
            g.cycles(5);
            const std::uint32_t s3 = g.read32(p2 + 64u);
            if ((c.fcr31 & kFpuCondition) != 0) {
                g.cycles(2);
                co_await g.invoke(fn::task_finish_state_after_2_frames_0013EE30, 0x003633BCu, g.read32(s3 + 12u));
                li(c, v1, 1u);
                g.cycles(3);
                if (c.r[v0].d[0] == 1ull) {
                    g.cycles(4);
                    co_await g.invoke(g.read32(g.read32(s3 + 8u) + 44u), 0x003633D8u, s3);
                    g.cycles(2);
                }
                co_await g.loop(0x003632B8u);
            } else {
                g.cycles(2);
                co_await g.invoke(fn::task_finish_state_after_2_frames_0013EE30, 0x003630B0u, g.read32(s3 + 12u));
                li(c, v1, 1u);
                g.cycles(3);
                if (c.r[v0].d[0] != 1ull) {
                    g.cycles(4);
                    co_await g.invoke(g.read32(g.read32(s3 + 8u) + 40u), 0x003633F0u, s3);
                    g.cycles(2);
                    co_await g.loop(0x003630C0u);
                } else {
                    g.cycles(1);
                }
                // sube el sprite 0.01 por cuadro
                li(c, v1, f32(0.01f));
                li(c, v0, 0x00510000u);
                const std::uint32_t paso_y = c.r[v1].w[0];
                c.f[0] = g.read32(p1 + 308u);
                c.facc = fp::ee::add(c.fcr31, 0u, c.f[0]);
                c.f[0] = fp::ee::msub(c.fcr31, c.facc, paso_y, g.read32(0x00510000u + 5904u));
                g.write32(p1 + 308u, c.f[0]);
                li(c, v0, g.read32(p2 + 1264u));
                g.cycles(14);
                if (c.r[v0].d[0] == 0ull) {
                    // se apaga; al llegar a 0 renace en otra posicion
                    li(c, v0, 0x00510000u);
                    li(c, a0, s3 + 192u);
                    c.f[0] = g.read32(s3 + 204u);
                    c.facc = fp::ee::add(c.fcr31, 0u, c.f[0]);
                    g.cycles(7);
                    c.f[12] = fp::ee::msub(c.fcr31, c.facc, paso_y, g.read32(0x00510000u + 5904u));
                    co_await g.invoke(fn::set_float_at_12_0015F010, 0x00363114u);
                    c.f[0] = g.read32(s3 + 204u);
                    c.f[12] = 0u;
                    fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[12]));
                    g.cycles(6);
                    if ((c.fcr31 & kFpuCondition) != 0) {
                        g.cycles(2);
                        co_await g.invoke(fn::set_float_at_12_0015F010, 0x00363134u, s3 + 192u);
                        g.cycles(2);
                        co_await g.invoke(fn::random_next_mt19937_001AF5B0, 0x0036313Cu);
                        g.cycles(2);
                        std::uint32_t azar = 0;
                        g.cycles(a_flotante(azar));
                        li(c, v0, 0x4F800000u);
                        c.f[0] = c.r[v0].w[0];
                        const std::uint32_t fr = fp::ee::div(c.fcr31, azar, c.f[0]);
                        g.cycles(8);
                        co_await g.invoke(fn::random_next_mt19937_001AF5B0, 0x0036318Cu);
                        c.r[v0].d[0] = c.r[v0].d[0] & 511ull;
                        g.cycles(3);
                        g.cycles(a_flotante(azar));
                        coloca(p1, azar, fr, extra);
                        li(c, v1, g.read32(self + seleccion_modo_flotante::menu_asociado));
                        li(c, v0, 1u);
                        li(c, a0, f32(388.0f));
                        g.cycles(25);
                        g.write32(p2 + 1264u, 1u);
                    }
                } else {
                    // se enciende hasta 0.6
                    li(c, v0, 0x00510000u);
                    c.f[0] = g.read32(s3 + 204u);
                    li(c, a0, s3 + 192u);
                    c.facc = fp::ee::add(c.fcr31, 0u, c.f[0]);
                    g.cycles(7);
                    c.f[12] = fp::ee::madd(c.fcr31, c.facc, paso_y, g.read32(0x00510000u + 5904u));
                    co_await g.invoke(fn::set_float_at_12_0015F010, 0x00363244u);
                    c.f[0] = g.read32(s3 + 204u);
                    li(c, v0, f32(0.6f));
                    c.f[12] = c.r[v0].w[0];
                    fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[12]));
                    g.cycles(8);
                    if ((c.fcr31 & kFpuCondition) == 0) {
                        g.cycles(2);
                        co_await g.invoke(fn::set_float_at_12_0015F010, 0x0036326Cu, s3 + 192u);
                        g.write32(p2 + 1264u, 0u);
                        g.cycles(1);
                    }
                }
                li(c, v1, g.read32(self + seleccion_modo_flotante::menu_asociado));
                li(c, v0, f32(5.0f));
                li(c, a0, ajusta(p1, p2));
                g.cycles(14);
                c.f[12] = g.read32(p1 + 312u);
                co_await g.invoke(fn::sprite_set_depth_0014C5F0, 0x003632A8u);
                g.cycles(4);
                co_await g.invoke(g.read32(g.read32(s3 + 8u) + 36u), 0x003632B8u, s3);
            }
            ++i;
            li(c, v1, i < 60u ? 1u : 0u);
            g.cycles(5);
            if (i < 60u) {
                co_await g.loop(0x00363094u);
            }
        }
        g.cycles(2);
        g.cycles(13);
        co_return c.r[v0].d[0];
    }
    g.cycles(2);
    if (paso != 0ull) {
        g.cycles(2);
        g.cycles(13);
        co_return c.r[v0].d[0];
    }
    // paso 0: crea los 60 sprites
    li(c, v0, 0x00480000u);
    const std::uint32_t extra = g.read32(0x00480000u - 23464u);
    g.cycles(5);
    for (std::uint32_t i = 0; i < 60u;) {
        const std::uint32_t p1 = self + i * 16u;
        const std::uint32_t p2 = self + i * 4u;
        g.cycles(2);
        co_await g.invoke(fn::operator_new_00100590, 0x00362E40u, 384u);
        g.cycles(2);
        const std::uint32_t nuevo = c.r[v0].w[0];
        if (c.r[v0].d[0] != 0ull) {
            g.cycles(3);
            co_await g.invoke(fn::sprite_construct_0014C240, 0x00362E54u, c.r[v0].d[0], 1u);
            g.cycles(1);
        }
        g.write32(p2 + 64u, nuevo);
        const std::uint32_t s3 = g.read32(p2 + 64u);
        g.cycles(6);
        co_await g.invoke(g.read32(g.read32(s3 + 8u) + 20u), 0x00362E70u, s3);
        li(c, a0, g.read32(g.read32(self + seleccion_modo_flotante::menu_asociado) + 24u));
        li(c, v1, f32(64.0f));
        li(c, v0, f32(128.0f));
        g.write32(s3 + 160u, c.r[a0].w[0]);
        g.write32(s3 + 172u, 0u);
        g.write32(s3 + 176u, 0u);
        g.write32(s3 + 180u, c.r[v1].w[0]);
        g.write32(s3 + 184u, c.r[v1].w[0]);
        g.write32(s3 + 164u, c.r[v0].w[0]);
        g.cycles(12);
        g.write32(s3 + 168u, c.r[v0].w[0]);
        co_await g.invoke(fn::random_next_mt19937_001AF5B0, 0x00362EA0u);
        g.cycles(2);
        std::uint32_t azar = 0;
        g.cycles(a_flotante(azar));
        li(c, v0, 0x4F800000u);
        c.f[0] = c.r[v0].w[0];
        const std::uint32_t fr = fp::ee::div(c.fcr31, azar, c.f[0]);
        g.cycles(8);
        co_await g.invoke(fn::random_next_mt19937_001AF5B0, 0x00362EF0u);
        c.r[v0].d[0] = c.r[v0].d[0] & 511ull;
        g.cycles(3);
        g.cycles(a_flotante(azar));
        coloca(p1, azar, fr, extra);
        li(c, v1, f32(0.5f));
        li(c, v0, g.read32(self + seleccion_modo_flotante::menu_asociado));
        li(c, a0, ajusta(p1, p2));
        g.cycles(35);
        c.f[12] = g.read32(p1 + 312u);
        co_await g.invoke(fn::sprite_set_depth_0014C5F0, 0x00362FB0u);
        g.cycles(2);
        co_await g.invoke(fn::random_next_mt19937_001AF5B0, 0x00362FB8u);
        g.cycles(2);
        g.cycles(a_flotante(azar));
        // escala al azar hasta 0.6
        li(c, v1, 0x4F800000u);
        li(c, v0, f32(0.6f));
        c.f[0] = c.r[v0].w[0];
        li(c, a0, s3 + 192u);
        const std::uint32_t escala = fp::ee::div(c.fcr31, azar, c.r[v1].w[0]);
        g.cycles(11);
        c.f[12] = fp::ee::mul(c.fcr31, c.f[0], escala);
        co_await g.invoke(fn::set_float_at_12_0015F010, 0x00363014u);
        g.cycles(2);
        co_await g.invoke(fn::member_48_mode_0_2_0014C710, 0x0036301Cu, s3);
        g.cycles(4);
        co_await g.invoke(g.read32(g.read32(s3 + 8u) + 36u), 0x0036302Cu, s3);
        g.cycles(4);
        co_await g.invoke(g.read32(g.read32(s3 + 8u) + 40u), 0x0036303Cu, s3);
        g.cycles(2);
        li(c, v1, i & 1u);
        g.write32(p2 + 1264u, c.r[v1].w[0]);
        ++i;
        li(c, v1, i < 60u ? 1u : 0u);
        g.cycles(6);
        if (i < 60u) {
            co_await g.loop(0x00362E38u);
        }
    }
    li(c, v1, g.read16(self) + 1u);
    g.cycles(4);
    g.write16(self, c.r[v1].w[0]);
    g.cycles(13);
    co_return c.r[v0].d[0];
}

// FUN_00270200: pasos de la escena con estado en +60 (ver mode_select_scene_flow_002707A0). Paso 0: si +92 esta en 4 arranca el
// objeto +64 (task_add_child_00137320, metodo +100, maybe_GetChild_00353640 y sprite_set_depth_0014C5F0) y avanza. Paso 1: con el boton 8
// (pad_get_pressed_0013B180) y screen_fade_is_done_00188A10 listo pasa a 10; si no suma 0x00511710 a +88 y al llegar al limite llama a
// screen_fade_start_00188F20 y pasa a 20. En ambos casos, si +92+88 vale 1, reinicia los flujos de +100 (update_fade_001CF3B0).
// Paso 10: si los tres +104 son -1 y el modo global es 1000 crea el objeto de 384 bytes (construct_00268120,
// mode_select_scene_load_models_camera_00267310) y avanza. Paso 11: apaga los elementos de +80 (metodo +28, call_each_present_003AFB80, set_float_at_12_0015F010) y
// pasa al estado 3. Paso 20: espera screen_fade_is_done_00188A10 y pasa al estado 4.
Task mode_select_scene_setup_00270200(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self64 = c.r[a0].d[0];
    const std::uint32_t self = c.r[a0].w[0];
    li(c, v1, 20u);
    c.r[a1].d[0] = g.read16(self + tarea_con_estado::subpaso);
    g.cycles(11);
    const std::uint64_t paso = c.r[a1].d[0];
    if (paso == 20ull) {
        g.cycles(2);
        co_await g.invoke(fn::screen_fade_is_done_00188A10, 0x00270544u, g.read32(self + tarea_con_estado::fundido_pantalla));
        g.cycles(2);
        if (c.r[v0].d[0] == 0ull) {
            g.cycles(8);
            co_return c.r[v0].d[0];
        }
        li(c, a0, 0u - 2u);
        li(c, v1, 4u);
        g.write16(self + 96u, c.r[a0].w[0]);
        g.write16(self, 4u);
        g.write16(self + tarea_con_estado::subpaso, 0u);
        g.cycles(14);
        co_return c.r[v0].d[0];
    }
    li(c, v1, 11u);
    g.cycles(3);
    std::uint32_t base = 0;
    if (paso == 11ull) {
        base = g.read32(self + 92u);
        li(c, v1, 4u);
        c.r[a0].d[0] = g.read16(base);
        g.cycles(5);
        if (c.r[a0].d[0] != 4ull) {
            li(c, v1, g.read32(self + 68u));
            c.r[v1].d[0] = g.read8(c.r[v1].w[0] + 360u);
            g.cycles(4);
            if (c.r[v1].d[0] == 0ull) {
                g.cycles(8);
                co_return c.r[v0].d[0];
            }
            g.cycles(2);
        }
        // primera pasada: metodo +28 del hijo +12 y call_each_present_003AFB80 en cada elemento de 464 bytes
        g.cycles(4);
        li(c, a0, base);
        co_await g.invoke(g.read32(g.read32(base + 56u) + 84u), 0x002706A0u);
        std::uint64_t n = c.r[v0].d[0];
        g.cycles(4);
        if (n != 0ull) {
            g.cycles(1);
            std::uint32_t desp = 0;
            for (std::uint64_t i = 0;;) {
                li(c, v0, g.read32(base + 80u));
                li(c, v0, c.r[v0].w[0] + desp);
                li(c, a0, g.read32(c.r[v0].w[0] + 12u));
                g.cycles(7);
                li(c, a1, 1u);
                co_await g.invoke(g.read32(g.read32(c.r[a0].w[0] + 16u) + 28u), 0x002706D0u);
                li(c, v0, g.read32(base + 80u));
                g.cycles(3);
                co_await g.invoke(fn::call_each_present_003AFB80, 0x002706DCu, c.r[v0].w[0] + desp);
                ++i;
                c.r[v0].d[0] = i < n ? 1ull : 0ull;
                g.cycles(4);
                desp += 464u;
                if (i >= n) {
                    break;
                }
                co_await g.loop(0x002706B4u);
            }
            g.cycles(1);
        }
        // segunda pasada: brillo 0 (set_float_at_12_0015F010) y metodo +36
        g.cycles(4);
        li(c, a0, base);
        co_await g.invoke(g.read32(g.read32(base + 56u) + 84u), 0x00270700u);
        n = c.r[v0].d[0];
        c.r[v1].d[0] = n != 0ull ? 1ull : 0ull;
        g.cycles(4);
        if (n != 0ull) {
            g.cycles(1);
            std::uint32_t desp = 0;
            for (std::uint64_t i = 0;;) {
                li(c, v0, g.read32(base + 80u));
                c.f[12] = 0u;
                li(c, v0, c.r[v0].w[0] + desp);
                g.cycles(5);
                co_await g.invoke(fn::set_float_at_12_0015F010, 0x00270744u, c.r[v0].w[0] + 192u);
                li(c, v0, g.read32(base + 80u));
                li(c, a0, c.r[v0].w[0] + desp);
                g.cycles(6);
                co_await g.invoke(g.read32(g.read32(c.r[a0].w[0] + 8u) + 36u), 0x0027075Cu);
                ++i;
                c.r[v1].d[0] = i < n ? 1ull : 0ull;
                g.cycles(4);
                desp += 464u;
                if (i >= n) {
                    break;
                }
                co_await g.loop(0x00270730u);
            }
            g.cycles(2);
            li(c, a0, g.read32(self + 68u));
            co_await g.loop(0x00270714u);
        } else {
            li(c, a0, g.read32(self + 68u));
            g.cycles(1);
        }
        li(c, a1, 1u);
        li(c, v1, 3u);
        g.write8(c.r[a0].w[0] + 340u, 1u);
        g.write16(self, 3u);
        g.cycles(6);
        g.write16(self + tarea_con_estado::subpaso, 0u);
        co_await g.loop(0x00270560u);
        g.cycles(9);
        co_return c.r[v0].d[0];
    }
    li(c, v1, 10u);
    g.cycles(3);
    if (paso == 10ull) {
        base = g.read32(self + 92u);
        c.r[a2].d[0] = 0ull;
        li(c, a0, 0u - 1u);
        li(c, a1, base);
        g.cycles(4);
        // los tres flujos +104 (de 8 en 8) tienen que estar libres (-1)
        for (;;) {
            c.r[v1].sd[0] = i16(g.read16(c.r[a1].w[0] + 104u));
            g.cycles(3);
            if (c.r[v1].d[0] != c.r[a0].d[0]) {
                g.cycles(2);
                c.r[v1].d[0] = 0ull;
                break;
            }
            li(c, a2, c.r[a2].w[0] + 1u);
            c.r[v1].d[0] = c.r[a2].sd[0] < 3ll ? 1ull : 0ull;
            g.cycles(4);
            li(c, a1, c.r[a1].w[0] + 8u);
            if (c.r[v1].d[0] != 0ull) {
                co_await g.loop(0x002703D4u);
                continue;
            }
            li(c, v1, 1u);
            g.cycles(1);
            break;
        }
        g.cycles(2);
        if (c.r[v1].d[0] == 0ull) {
            g.cycles(8);
            co_return c.r[v0].d[0];
        }
        li(c, a0, g.read32(c.r[gp].w[0] - gp_::puntero_objeto_seleccion_modo));
        li(c, v1, 1000u);
        c.r[a0].d[0] = g.read16(c.r[a0].w[0] + 32u);
        g.cycles(5);
        if (c.r[a0].d[0] != 1000ull) {
            g.cycles(8);
            co_return c.r[v0].d[0];
        }
        li(c, v1, 2u);
        g.write32(base + 64u, c.r[v1].w[0]);
        g.write32(base + 68u, 0u);
        g.write32(base + 72u, 0u);
        li(c, v0, g.read32(base + 64u));
        g.cycles(7);
        if (c.r[v0].d[0] != c.r[v1].d[0]) {
            g.cycles(2);
            if (c.r[v0].d[0] != 0ull) {
                g.cycles(2);
            } else {
                g.cycles(4);
                li(c, a0, base);
                co_await g.invoke(g.read32(g.read32(base + 56u) + 84u), 0x00270454u);
                const std::uint64_t n = c.r[v0].d[0];
                g.cycles(4);
                if (n != 0ull) {
                    g.cycles(1);
                    std::uint32_t desp = 0;
                    for (std::uint64_t i = 0;;) {
                        li(c, v0, g.read32(base + 80u));
                        c.f[12] = 0u;
                        li(c, v0, c.r[v0].w[0] + desp);
                        g.cycles(5);
                        co_await g.invoke(fn::set_float_at_12_0015F010, 0x0027047Cu, c.r[v0].w[0] + 192u);
                        li(c, v0, g.read32(base + 80u));
                        li(c, a0, c.r[v0].w[0] + desp);
                        g.cycles(6);
                        co_await g.invoke(g.read32(g.read32(c.r[a0].w[0] + 8u) + 36u), 0x00270494u);
                        ++i;
                        c.r[v0].d[0] = i < n ? 1ull : 0ull;
                        g.cycles(4);
                        desp += 464u;
                        if (i >= n) {
                            break;
                        }
                        co_await g.loop(0x00270468u);
                    }
                    g.cycles(1);
                }
            }
        }
        li(c, v0, 1u);
        g.write16(base, 1u);
        g.write16(base + 60u, 0u);
        const std::uint32_t modo = g.read16(c.r[gp].w[0] - gp_::modo_pantalla_seleccion_modo);
        g.cycles(6);
        co_await g.invoke(fn::operator_new_00100590, 0x002704C0u, 384u);
        g.cycles(2);
        const std::uint64_t nuevo = c.r[v0].d[0];
        if (nuevo != 0ull) {
            g.cycles(2);
            c.r[a0].d[0] = nuevo;
            co_await g.invoke(fn::construct_00268120, 0x002704D0u);
        }
        g.write32(self + 68u, u32(nuevo));
        c.r[a2].d[0] = modo;
        li(c, v0, g.read32(c.r[gp].w[0] - gp_::puntero_objeto_seleccion_modo));
        li(c, a0, g.read32(self + 68u));
        li(c, a1, g.read32(self + 84u));
        li(c, a3, g.read32(self + 72u));
        g.cycles(8);
        li(c, t0, c.r[v0].w[0] + 20u);
        co_await g.invoke(fn::mode_select_scene_load_models_camera_00267310, 0x002704F0u);
        li(c, a1, g.read32(self + 68u));
        g.cycles(3);
        c.r[a0].d[0] = self64;
        co_await g.invoke(fn::task_add_child_00137320, 0x002704FCu);
        g.write16(c.r[gp].w[0] - gp_::modo_pantalla_seleccion_modo, 0u);
        li(c, v1, g.read16(self + tarea_con_estado::subpaso) + 1u);
        g.cycles(5);
        g.write16(self + tarea_con_estado::subpaso, c.r[v1].w[0]);
        g.cycles(9);
        co_return c.r[v0].d[0];
    }
    li(c, v1, 1u);
    g.cycles(3);
    if (paso != 1ull) {
        g.cycles(2);
        if (paso != 0ull) {
            g.cycles(11);
            co_return c.r[v0].d[0];
        }
        li(c, a1, g.read32(self + 92u));
        li(c, v1, 4u);
        c.r[a1].d[0] = g.read16(c.r[a1].w[0]);
        g.cycles(5);
        if (c.r[a1].d[0] != 4ull) {
            g.cycles(8);
            co_return c.r[v0].d[0];
        }
        g.cycles(2);
        li(c, a1, g.read32(self + 64u));
        co_await g.invoke(fn::task_add_child_00137320, 0x0027027Cu);
        li(c, a0, g.read32(self + 64u));
        g.cycles(5);
        co_await g.invoke(g.read32(g.read32(c.r[a0].w[0] + 56u) + 100u), 0x00270290u);
        g.cycles(2);
        co_await g.invoke(fn::maybe_GetChild_00353640, 0x00270298u, g.read32(self + 64u));
        // posicion 160,237 y escala 35000.0 del objeto devuelto
        const std::uint64_t obj = c.r[v0].d[0];
        li(c, v1, f32(160.0f));
        g.write32(c.r[v0].w[0] + 32u, c.r[v1].w[0]);
        li(c, v1, f32(237.0f));
        g.write32(c.r[v0].w[0] + 36u, c.r[v1].w[0]);
        li(c, v0, f32(35000.0f));
        c.f[12] = c.r[v0].w[0];
        g.cycles(10);
        c.r[a0].d[0] = obj;
        co_await g.invoke(fn::sprite_set_depth_0014C5F0, 0x002702C0u);
        g.cycles(4);
        {
            const std::uint32_t t = g.read32(g.read32(u32(obj) + 8u) + 36u);
            c.r[a0].d[0] = obj;
            co_await g.invoke(t, 0x002702D0u);
        }
        g.write32(self + 88u, 0u);
        li(c, v1, g.read16(self + tarea_con_estado::subpaso) + 1u);
        g.cycles(5);
        g.write16(self + tarea_con_estado::subpaso, c.r[v1].w[0]);
        g.cycles(9);
        co_return c.r[v0].d[0];
    }
    g.cycles(2);
    co_await g.invoke(fn::get_pads_00135C90, 0x002702ECu);
    c.r[a0].d[0] = c.r[v0].d[0];
    g.cycles(3);
    li(c, a1, 0u - 1u);
    co_await g.invoke(fn::pad_get_pressed_0013B180, 0x002702F8u);
    c.r[v1].d[0] = c.r[v0].d[0] & 8ull;
    g.cycles(4);
    // rama 0: avance de +88 (L_00270308); rama 1: boton 8 con screen_fade_is_done_00188A10 listo (L_00270568)
    int rama = 0;
    if (c.r[v1].d[0] != 0ull) {
        g.cycles(2);
        co_await g.invoke(fn::screen_fade_is_done_00188A10, 0x00270570u, g.read32(self + tarea_con_estado::fundido_pantalla));
        g.cycles(2);
        if (c.r[v0].d[0] != 0ull) {
            li(c, a0, g.read32(self + 92u));
            li(c, v1, 4u);
            c.r[a0].d[0] = g.read16(c.r[a0].w[0]);
            g.cycles(5);
            if (c.r[a0].d[0] == 4ull) {
                rama = 1;
            }
        }
        if (rama == 0) {
            co_await g.loop(0x00270308u);
        }
    }
    if (rama == 0) {
        li(c, v1, 0x00510000u);
        const std::uint32_t paso_f = g.read32(dato::paso_tiempo_combate);
        const std::uint32_t acum = fp::ee::add(c.fcr31, g.read32(self + 88u), paso_f);
        li(c, v1, f32(2580.0f));
        g.cycles(6);
        c.f[0] = c.r[v1].w[0];
        fpu_compare(c, fp::key(acum) < fp::key(c.f[0]));
        g.cycles(5);
        g.write32(self + 88u, acum);
        if ((c.fcr31 & kFpuCondition) != 0) {
            g.cycles(8);
            co_return c.r[v0].d[0];
        }
        li(c, a0, g.read32(self + 64u));
        g.cycles(5);
        co_await g.invoke(g.read32(g.read32(c.r[a0].w[0] + 56u) + 104u), 0x00270348u);
        g.cycles(2);
        co_await g.invoke(fn::get_game_001363C0, 0x00270350u);
        li(c, a1, g.read32(c.r[v0].w[0] + juego::camara_principal));
        g.cycles(3);
        if (c.r[a1].d[0] != 0ull) {
            li(c, a1, c.r[a1].w[0] + camara::gestor_tareas);
            g.cycles(1);
        }
        li(c, v0, 0x00460000u);
        c.f[12] = g.read32(dato::paso_fundido_pantalla);
        g.cycles(4);
        co_await g.invoke(fn::screen_fade_start_00188F20, 0x00270370u, g.read32(self + tarea_con_estado::fundido_pantalla));
    } else {
        li(c, a0, g.read32(self + 64u));
        g.cycles(5);
        co_await g.invoke(g.read32(g.read32(c.r[a0].w[0] + 56u) + 104u), 0x002705A0u);
        g.cycles(5);
        co_await g.invoke(fn::sound_bank_play_001CC8C0, 0x002705B4u, g.read32(self + 84u), 11u, 127u, 64u);
    }
    // hueco en la pila y retornos de cada rama: pila, 1363C0 (x2), 1CF3B0, siguiente, vuelta
    static constexpr std::uint32_t vuelta[2][6] = {
        {104u, 0x00270658u, 0x00270660u, 0x00270684u, 0x002703A0u, 0x0027038Cu},
        {108u, 0x00270614u, 0x0027061Cu, 0x00270640u, 0x002705E0u, 0x002705D0u}};
    const std::uint32_t *vt = vuelta[rama];
    base = g.read32(self + 92u);
    li(c, v1, 1u);
    c.r[a0].sd[0] = i16(g.read16(base + 88u));
    g.cycles(5);
    if (c.r[a0].d[0] == 1ull) {
        g.cycles(2);
        for (std::uint32_t i = 0; i < 3u; ++i) {
            const std::uint32_t ent = base + i * 8u;
            li(c, a0, g.read32(ent + 100u));
            li(c, v1, 0u - 1u);
            g.cycles(4);
            if (c.r[a0].d[0] != c.r[v1].d[0]) {
                li(c, v0, f32(1.0f));
                g.write32(c.r[sp].w[0] + vt[0], c.r[v0].w[0]);
                g.cycles(4);
                const std::int32_t flujo = i32(g.read32(ent + 100u));
                co_await g.invoke(fn::get_game_001363C0, vt[1]);
                g.cycles(2);
                co_await g.invoke(fn::get_game_001363C0, vt[2]);
                g.cycles(2);
                li(c, v1, g.read32(c.r[v0].w[0] + juego::reproductor_flujos));
                if (flujo >= 0) {
                    li(c, v0, g.read32(c.r[v1].w[0] + 4u));
                    li(c, a1, c.r[sp].w[0] + vt[0]);
                    li(c, v1, u32(flujo) * 40u);
                    g.cycles(7);
                    co_await g.invoke(fn::update_fade_001CF3B0, vt[3], c.r[v0].w[0] + c.r[v1].w[0]);
                    g.cycles(2);
                }
                co_await g.loop(vt[4]);
            } else if (rama == 0) {
                g.cycles(1);
            }
            li(c, v1, i + 1u < 3u ? 1u : 0u);
            g.cycles(4);
            if (i + 1u < 3u) {
                co_await g.loop(vt[5]);
            }
        }
        li(c, v1, 2u);
        g.write16(base + 88u, c.r[v1].w[0]);
        g.cycles(2);
    }
    li(c, v1, rama == 0 ? 20u : 10u);
    g.cycles(3);
    g.write16(self + tarea_con_estado::subpaso, c.r[v1].w[0]);
    g.cycles(8);
    co_return c.r[v0].d[0];
}

// menu_construct_object_with_element_arrays_0026D8C0: pide 688 bytes (operator_new_00100590) y, si la reserva devuelve algo, construye el objeto
// (construct_object_clear_fields_set_table_0013EF40, construct_00319160 en +32, object_init_constants_00327B90 en +448, object_init_constants_00327F40 en +544, construct_00329320 en +608 y sus tablas);
// lo guarda en +352 y lo prepara (random_parts_effect_init_child_and_scale_0032EA20, set_gs_alpha_blend_fields_00327AB0 con 0, 2, 0, 1, 0 y set_gs_test_state_then_call_method12_0021BB40). +362 = 2 * +360. Crea
// el objeto de 144 bytes (sprite_double_buffered_construct_0032EF70 con +362) en +356 y llama a su metodo +12 con 88. Pide +360 entradas de 32
// bytes (operator_new_array_00100480, y construct_new_array_001022A0 si devolvio algo) en +364 y pone +372 = 0.04. A cada elemento de
// +356+112 le pasa sprite_buffer_set_entry_flag_bit15_0032F1C0, y si hay elementos sprite_buffer_write_vec3_swapping_bank_0032F6A0, sprite_buffer_write_word_swapping_bank_0032F580 (cuatro bytes 128), sprite_buffer_write_half_extents_0032F3E0 (dos
// floats 1.4) y object_toggle_bit_and_copy_vec4_0032F300 con el bloque de 16 bytes (0, 0, 0.1875, 0.75) copiado en la pila con lq y sq. Cada
// entrada lleva 0 en +24 y en +16 el valor de random_next_mt19937_001AF5B0 dividido por 2^32. Termina con call_0032e710_003193a0_0032E710,
// object_bind_source_cache_field_16_0032E730 con el valor +56 del objeto en +176 y +369 = 0.
Task menu_construct_object_with_element_arrays_0026D8C0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = c.r[a0].w[0];
    g.cycles(11);
    co_await g.invoke(fn::operator_new_00100590, 0x0026D8ECu, 688u);
    g.cycles(2);
    const std::uint64_t made = c.r[v0].d[0];
    if (made != 0ull) {
        const std::uint32_t obj = u32(made);
        g.cycles(2);
        co_await g.invoke(fn::construct_object_clear_fields_set_table_0013EF40, 0x0026D9ECu, made);
        g.cycles(3);
        co_await g.invoke(fn::construct_00319160, 0x0026D9F8u, obj + 32u, 1u);
        g.cycles(3);
        co_await g.invoke(fn::object_init_constants_00327B90, 0x0026DA04u, obj + 448u);
        li(c, v0, 0x004C0000u - 22512u);
        g.cycles(6);
        g.write32(obj + 456u, c.r[v0].w[0]);
        co_await g.invoke(fn::object_init_constants_00327F40, 0x0026DA1Cu, obj + 544u);
        g.write32(obj + 552u, 0x004C0000u - 22544u);
        g.write32(obj + 16u, 0x004D0000u - 12192u);
        g.write32(obj + 176u, 0x004D0000u - 12156u);
        g.write32(obj + 456u, 0x004D0000u - 12124u);
        g.write32(obj + 552u, 0x004D0000u - 12104u);
        li(c, v0, 0x004D0000u - 12104u);
        li(c, v1, 0x004D0000u - 12124u);
        g.cycles(18);
        g.write32(obj + 592u, 0u);
        co_await g.invoke(fn::construct_00329320, 0x0026DA64u, obj + 608u);
        g.write32(obj + 672u, 0u);
        g.cycles(3);
        g.write32(obj + 676u, 0u);
        co_await g.loop(0x0026D8F4u);
    }
    g.write32(self + 352u, u32(made));
    g.cycles(3);
    co_await g.invoke(fn::random_parts_effect_init_child_and_scale_0032EA20, 0x0026D900u, g.read32(self + 352u));
    li(c, v0, g.read32(self + 352u));
    g.cycles(8);
    co_await g.invoke(fn::set_gs_alpha_blend_fields_00327AB0, 0x0026D920u, c.r[v0].w[0] + 448u, 0u, 2u, 0u, 1u, 0u);
    li(c, v0, g.read32(self + 352u));
    g.cycles(3);
    co_await g.invoke(fn::set_gs_test_state_then_call_method12_0021BB40, 0x0026D92Cu, c.r[v0].w[0] + 544u);
    li(c, v0, u32(i16(g.read16(self + 360u))) << 1);
    g.cycles(5);
    g.write16(self + 362u, c.r[v0].w[0]);
    co_await g.invoke(fn::operator_new_00100590, 0x0026D940u, 144u);
    g.cycles(2);
    const std::uint64_t group = c.r[v0].d[0];
    if (group != 0ull) {
        c.r[a1].d[0] = g.read16(self + 362u);
        g.cycles(3);
        c.r[a0].d[0] = group;
        co_await g.invoke(fn::sprite_double_buffered_construct_0032EF70, 0x0026D954u);
    }
    g.write32(self + 356u, u32(group));
    li(c, a0, g.read32(self + 356u));
    li(c, t9, g.read32(g.read32(c.r[a0].w[0]) + 12u));
    g.cycles(6);
    co_await g.invoke(c.r[t9].w[0], 0x0026D96Cu, c.r[a0].d[0], 88u);
    const std::uint64_t count = u64(i64(i16(g.read16(self + 360u))));
    li(c, v0, u32(count) << 5);
    g.cycles(5);
    co_await g.invoke(fn::operator_new_array_00100480, 0x0026D980u, c.r[v0].w[0] + 16u);
    g.cycles(2);
    std::uint64_t table = c.r[v0].d[0];
    if (table != 0ull) {
        c.r[t0].d[0] = count;
        li(c, a1, 0x00270000u - 9088u);
        g.cycles(8);
        co_await g.invoke(fn::construct_new_array_001022A0, 0x0026DA90u, table, c.r[a1].d[0], 0u, 32u);
        g.cycles(2);
        table = c.r[v0].d[0];
        co_await g.loop(0x0026D988u);
    }
    g.write32(self + 364u, u32(table));
    li(c, v0, f32(0.04f));
    g.write32(self + 372u, f32(0.04f));
    const auto pairs = [&] { return i64(i16(g.read16(self + 362u))); };
    const auto entries = [&] { return i64(i16(g.read16(self + 360u))); };
    c.r[v0].d[0] = 0 < pairs() ? 1ull : 0ull;
    g.cycles(8);
    if (c.r[v0].d[0] != 0ull) {
        for (std::uint64_t i = 0;;) {
            li(c, v0, g.read32(self + 356u));
            g.cycles(5);
            co_await g.invoke(fn::sprite_buffer_set_entry_flag_bit15_0032F1C0, 0x0026DAACu, c.r[v0].w[0] + 112u, i, c.r[gp].w[0] - 30952u);
            i = word(u32(i) + 1u);
            c.r[v0].d[0] = i64(i) < pairs() ? 1ull : 0ull;
            g.cycles(5);
            if (c.r[v0].d[0] == 0ull) break;
            co_await g.loop(0x0026DA98u);
        }
        g.cycles(2);
        c.r[v0].sd[0] = entries();
        co_await g.loop(0x0026D9ACu);
    } else {
        c.r[v0].sd[0] = entries();
        g.cycles(1);
    }
    const bool any = 0 < c.r[v0].sd[0];
    g.cycles(3);
    c.r[a0].d[0] = 0ull;
    if (any) {
        c.r[v1].d[0] = 0ull;
        g.cycles(1);
        for (;;) {
            li(c, a0, c.r[a0].w[0] + 1u);
            li(c, v0, g.read32(self + 364u) + c.r[v1].w[0]);
            g.write16(c.r[v0].w[0] + 24u, 0u);
            c.r[v0].d[0] = c.r[a0].sd[0] < entries() ? 1ull : 0ull;
            g.cycles(8);
            const bool again = c.r[v0].d[0] != 0ull;
            li(c, v1, c.r[v1].w[0] + 32u);
            if (!again) break;
            co_await g.loop(0x0026D9BCu);
        }
        g.cycles(2);
    } else {
        g.cycles(1);
    }
    g.write32(c.r[sp].w[0] + 112u, 0u);
    g.write32(c.r[sp].w[0] + 120u, f32(0.1875f));
    g.write32(c.r[sp].w[0] + 116u, 0u);
    g.write32(c.r[sp].w[0] + 124u, f32(0.75f));
    g.copy128(c.r[sp].w[0] + 112u, c.r[sp].w[0] + 128u, v0);
    c.r[v0].d[0] = 0 < pairs() ? 1ull : 0ull;
    g.cycles(11);
    if (c.r[v0].d[0] != 0ull) {
        const std::uint32_t frame = c.r[sp].w[0];
        g.cycles(4);
        for (std::uint64_t i = 0;;) {
            li(c, v0, g.read32(self + 356u));
            g.cycles(5);
            co_await g.invoke(fn::sprite_buffer_write_vec3_swapping_bank_0032F6A0, 0x0026DBA4u, c.r[v0].w[0] + 112u, i, frame + 160u);
            li(c, v0, 128u);
            g.write8(frame + 172u, 128u);
            g.write8(frame + 173u, 128u);
            g.write8(frame + 174u, 128u);
            g.write8(frame + 175u, 128u);
            li(c, v0, g.read32(self + 356u));
            g.cycles(10);
            co_await g.invoke(fn::sprite_buffer_write_word_swapping_bank_0032F580, 0x0026DBCCu, c.r[v0].w[0] + 112u, i, frame + 172u);
            g.write32(frame + 152u, f32(1.4f));
            g.write32(frame + 156u, f32(1.4f));
            li(c, v0, g.read32(self + 356u));
            g.cycles(9);
            co_await g.invoke(fn::sprite_buffer_write_half_extents_0032F3E0, 0x0026DBF0u, c.r[v0].w[0] + 112u, i, frame + 152u);
            li(c, v0, g.read32(self + 356u));
            g.cycles(5);
            co_await g.invoke(fn::object_toggle_bit_and_copy_vec4_0032F300, 0x0026DC04u, c.r[v0].w[0] + 112u, i, frame + 128u);
            li(c, v0, g.read32(self + 356u));
            g.cycles(5);
            co_await g.invoke(fn::sprite_buffer_set_entry_flag_bit15_0032F1C0, 0x0026DC18u, c.r[v0].w[0] + 112u, i, c.r[gp].w[0] - 30956u);
            i = word(u32(i) + 1u);
            c.r[v0].d[0] = i64(i) < pairs() ? 1ull : 0ull;
            g.cycles(5);
            if (c.r[v0].d[0] == 0ull) break;
            co_await g.loop(0x0026DB90u);
        }
        g.cycles(2);
        c.r[v0].sd[0] = entries();
        co_await g.loop(0x0026DAFCu);
    } else {
        c.r[v0].sd[0] = entries();
        g.cycles(1);
    }
    const bool fill = 0 < c.r[v0].sd[0];
    g.cycles(3);
    if (fill) {
        std::uint32_t offset = 0;
        std::uint32_t conv = 0;
        g.cycles(1);
        for (std::uint64_t i = 0;;) {
            li(c, v0, g.read32(self + 364u) + offset);
            g.cycles(4);
            g.write16(c.r[v0].w[0] + 24u, 0u);
            co_await g.invoke(fn::random_next_mt19937_001AF5B0, 0x0026DB1Cu);
            g.cycles(2);
            if (c.r[v0].sd[0] >= 0) {
                c.f[0] = c.r[v0].w[0];
                g.cycles(3);
                conv = fp::cvt_s_w(c.f[0]);
            } else {
                li(c, v1, c.r[v0].w[0] >> 1);
                c.r[v0].d[0] &= 1ull;
                c.r[v1].d[0] |= c.r[v0].d[0];
                c.f[0] = c.r[v1].w[0];
                conv = fp::cvt_s_w(c.f[0]);
                conv = fp::ee::add(c.fcr31, conv, conv);
                g.cycles(7);
            }
            li(c, v1, 0x4F800000u);
            c.f[0] = fp::ee::div(c.fcr31, conv, 0x4F800000u);
            i = word(u32(i) + 1u);
            li(c, v0, g.read32(self + 364u) + offset);
            g.write32(c.r[v0].w[0] + 16u, c.f[0]);
            c.r[v0].d[0] = i64(i) < entries() ? 1ull : 0ull;
            g.cycles(11);
            const bool again = c.r[v0].d[0] != 0ull;
            offset += 32u;
            if (!again) break;
            co_await g.loop(0x0026DB0Cu);
        }
        g.cycles(2);
    } else {
        g.cycles(1);
    }
    li(c, a0, g.read32(self + 352u));
    g.cycles(2);
    co_await g.invoke(fn::call_0032e710_003193a0_0032E710, 0x0026DC40u, c.r[a0].d[0], g.read32(self + 356u));
    li(c, v0, g.read32(self + 176u));
    g.cycles(4);
    co_await g.invoke(fn::object_bind_source_cache_field_16_0032E730, 0x0026DC50u, g.read32(self + 352u), g.read32(c.r[v0].w[0] + 56u));
    g.write8(self + 369u, 0u);
    g.cycles(10);
    co_return c.r[v0].d[0];
}

// --- menu_run_pad_driven_state_machine_00265540: ayudantes ---
// Los 5 casilleros son medias palabras con signo desde a0 + 250; -1 corta la lista.

// Un paso del conteo de casilleros: idx es el contador, ptr avanza de a 2 bytes, val es temporal y fin vale -1.
// Devuelve true si el original salta hacia atras.
bool FUN_00265540_cuenta(Guest &g, Reg idx, Reg ptr, Reg val, Reg fin) {
    Cpu &c = *g.c;
    const auto media = [](std::uint64_t v) {
        return u64(i64(i16(v)));
    };
    c.r[val].d[0] = media(g.read16(c.r[ptr].w[0] + 250u));
    g.cycles(3);
    if (c.r[val].d[0] == c.r[fin].d[0]) return false;
    c.r[val].d[0] = media(c.r[idx].d[0]);
    g.cycles(5);
    if (c.r[val].sd[0] >= 5) return false;
    li(c, val, c.r[idx].w[0] + 1u);
    li(c, ptr, c.r[ptr].w[0] + 2u);
    c.r[idx].d[0] = media(c.r[val].d[0]);
    g.cycles(5);
    return true;
}

// val = cantidad contada en idx (media palabra con signo); true si i es menor.
bool FUN_00265540_quedan(Guest &g, std::int64_t i, Reg idx, Reg val) {
    Cpu &c = *g.c;
    c.r[val].d[0] = u64(i64(i16(c.r[idx].d[0])));
    g.cycles(5);
    return i < c.r[val].sd[0];
}

enum class Busca { fin, hallado, sigue };

// Un paso de la busqueda: pos entra con la cantidad de casilleros y sale con n (16 bits). Mira el objeto
// [base + 76 + pos * 4]: hallado si +180 es igual a +192; fin si pos llego a la cantidad; si no, n avanza uno.
Busca FUN_00265540_busca(Guest &g, std::uint32_t base, Reg pos, Reg n, Reg val, Reg otro) {
    Cpu &c = *g.c;
    c.r[val].d[0] = u64(i64(i16(c.r[pos].d[0])));
    c.r[pos].d[0] = c.r[n].d[0] & 65535ull;
    g.cycles(6);
    if (c.r[pos].sd[0] >= c.r[val].sd[0]) return Busca::fin;
    li(c, val, g.read32(base + (c.r[pos].w[0] << 2) + 76u));
    li(c, otro, g.read32(c.r[val].w[0] + 180u));
    li(c, val, g.read32(c.r[val].w[0] + 192u));
    li(c, val, c.r[otro].w[0] - c.r[val].w[0]);
    g.cycles(8);
    if (c.r[val].d[0] == 0) return Busca::hallado;
    li(c, val, c.r[n].w[0] + 1u);
    g.cycles(3);
    c.r[n].d[0] = c.r[val].d[0] & 65535ull;
    return Busca::sigue;
}

// Prepara la copia de 7 pares de medias palabras de 0x003E01C0 a destino.
void FUN_00265540_copia_inicio(Guest &g, std::uint32_t destino) {
    Cpu &c = *g.c;
    li(c, a2, 0x003E01C0u);
    li(c, a1, destino);
    li(c, a0, 7u);
    g.cycles(4);
}

// Copia un par de a2 a a1; true si quedan mas (a0).
bool FUN_00265540_copia(Guest &g) {
    Cpu &c = *g.c;
    c.r[v1].sd[0] = i16(g.read16(c.r[a2].w[0]));
    li(c, a0, c.r[a0].w[0] - 1u);
    c.r[v0].sd[0] = i16(g.read16(c.r[a2].w[0] + 2u));
    g.write16(c.r[a1].w[0], c.r[v1].w[0]);
    g.write16(c.r[a1].w[0] + 2u, c.r[v0].w[0]);
    li(c, a2, c.r[a2].w[0] + 4u);
    li(c, a1, c.r[a1].w[0] + 4u);
    g.cycles(8);
    return c.r[a0].sd[0] > 0;
}

// menu_run_pad_driven_state_machine_00265540: maquina de estados; el estado es la media palabra de a0 + 0. Estados: 0, 1, 2, 3, 5, 6, 10, 11, 12,
// 20, 21, 30, 31, 40, 41, 50, 51, 100, 101, 1000, 1001 y 1002. Al final, si el byte +248 no es cero, llama a
// menu_mode_select_update_pad_animation_0026BC90 por cada casillero, a menu_camera_rig_update_from_pad_0026E6D0 (+100) y a menu_mode_panels_handle_input_text_00268820 (+104).
Task menu_run_pad_driven_state_machine_00265540(Guest &g) {
    Cpu &c = *g.c;
    auto &r = c.r;
    constexpr std::uint32_t kGame = 0x001363C0u;     // get_game_001363C0
    constexpr std::uint32_t kPads = 0x00135C90u;     // get_pads_00135C90
    constexpr std::uint32_t kNew = 0x00100590u;      // operator_new_00100590
    constexpr std::uint32_t kEstado = 0x0013EE30u;   // task_finish_state_after_2_frames_0013EE30
    constexpr std::uint32_t kSonido = 0x001CC8C0u;   // sound_bank_play_001CC8C0
    constexpr std::uint32_t kPaso = dato::paso_tiempo_combate;     // decimal que se suma a +276 y va en f12
    constexpr std::uint32_t kFinal = 0x00266250u;

    const std::uint64_t self = r[a0].d[0];
    const std::uint32_t base = u32(self);
    const std::uint32_t pila = r[sp].w[0];
    std::uint64_t apretados = 0, obj = 0, voz = 0;
    std::uint32_t m = 0, f = 0, p = 0, q = 0, off = 0, destino = 0;
    std::int64_t i = 0, k = 0;
    bool todos = false;
    Busca b = Busca::fin;

    // [[a0 + tabla] + funcion]
    const auto metodo = [&](std::uint32_t tabla, std::uint32_t funcion) {
        return g.read32(g.read32(r[a0].w[0] + tabla) + funcion);
    };
    const auto avanza = [&] {  // estado + 1
        r[v1].d[0] = g.read16(base);
        li(c, v1, r[v1].w[0] + 1u);
        g.write16(base, r[v1].w[0]);
    };
    const auto pone = [&](std::uint32_t estado) {
        li(c, v1, estado);
        g.write16(base, estado);
    };
    const auto f12_paso = [&] {
        li(c, v0, 0x00510000u);
        c.f[12] = g.read32(kPaso);
    };
    const auto suma_672 = [&] {  // a1 = [v0 + 8], mas 672 si no es cero
        li(c, a1, g.read32(r[v0].w[0] + 8u));
        g.cycles(3);
        if (r[a1].d[0] != 0) {
            li(c, a1, r[a1].w[0] + 672u);
            g.cycles(1);
        }
    };
    const auto sonido_objeto = [&](std::uint32_t id) {  // argumentos de kSonido con el banco de +324
        r[a1].d[0] = g.read16(id);
        li(c, a2, 127u);
        li(c, a0, g.read32(base + 324u));
        li(c, a3, 64u);
        g.cycles(5);
    };
    const auto sonido_juego = [&](std::uint32_t id) {  // lo mismo con el banco del juego (v0)
        li(c, a0, g.read32(r[v0].w[0] + juego::banco_sonidos));
        li(c, a2, 127u);
        r[a1].d[0] = g.read16(id);
        li(c, a3, 64u);
        g.cycles(5);
    };
    // a0 = [jugador de flujos + 4] + voz * 40
    const auto direccion_voz = [&](Reg flujos, std::uint32_t numero) {
        li(c, v0, g.read32(r[flujos].w[0] + 4u));
        li(c, v1, numero * 40u);
        li(c, a0, r[v0].w[0] + r[v1].w[0]);
    };

    g.cycles(11);
    co_await g.invoke(kPads, 0x0026556Cu);
    g.cycles(3);
    co_await g.invoke(fn::pad_get_pressed_0013B180, 0x00265578u, r[v0].d[0], -1);
    g.cycles(2);
    apretados = r[v0].d[0] & 65535ull;
    co_await g.invoke(kPads, 0x00265580u);
    g.cycles(3);
    co_await g.invoke(fn::pad_get_repeated_0013B120, 0x0026558Cu, r[v0].d[0], -1);
    g.cycles(2);
    co_await g.invoke(kPads, 0x00265594u);
    g.cycles(3);
    co_await g.invoke(fn::pad_get_held_0013B1E0, 0x002655A0u, r[v0].d[0], -1);

    // Cadena de comparaciones del original: cada una deja su constante en el registro indicado.
    r[v1].d[0] = g.read16(base);
    r[a0].d[0] = r[v0].d[0] & 65535ull;
    g.cycles(1);
    {
        static constexpr struct { std::uint32_t estado; Reg reg; } kCadena[] = {
            {1002u, a1}, {1001u, a1}, {1000u, a1}, {101u, a1}, {100u, a1}, {51u, a1}, {50u, a1},
            {31u, a1},   {30u, a1},   {41u, a1},   {21u, a1},  {40u, a3},  {20u, a2}, {12u, a1},
            {11u, a1},   {10u, a1},   {6u, a1},    {5u, a1},   {3u, a0},   {2u, a0},  {1u, a1},
        };
        for (const auto &x : kCadena) {
            li(c, x.reg, x.estado);
            g.cycles(3);
            if (r[v1].d[0] == r[x.reg].d[0]) break;
        }
    }

    switch (r[v1].w[0]) {
    case 0: {  // crea los objetos: +280, +100, los de +76 (uno por casillero) y +104
        g.cycles(2);
        li(c, v0, 62u);
        g.cycles(3);
        g.write32(base + 352u, 62u);
        co_await g.invoke(kGame, 0x002656BCu);
        g.cycles(2);
        co_await g.invoke(kGame, 0x002656C4u);
        li(c, a1, g.read32(base + 352u));
        g.cycles(3);
        li(c, a0, g.read32(r[v0].w[0] + juego::reproductor_flujos));
        co_await g.invoke(fn::stream_player_play_file_001CEAA0, 0x002656D0u);
        g.write32(base + 348u, r[v0].w[0]);
        g.cycles(3);
        voz = word(g.read32(base + 348u));
        co_await g.invoke(kGame, 0x002656DCu);
        g.cycles(2);
        co_await g.invoke(kGame, 0x002656E4u);
        g.cycles(2);
        m = g.read32(r[v0].w[0] + juego::reproductor_flujos);
        if (i64(voz) >= 0) {
            li(c, v0, f32(1.0f));
            c.f[12] = f32(1.0f);
            g.cycles(5);
            co_await g.invoke(fn::stream_set_volume_scaled_001CE930, 0x00265700u, m, voz);
            li(c, v0, g.read32(m + 4u));
            li(c, v1, u32(voz) * 40u);
            c.f[12] = 0u;
            g.cycles(8);
            co_await g.invoke(fn::stream_fade_001CF5B0, 0x00265720u, r[v0].w[0] + r[v1].w[0], 0u);
        }
        g.cycles(2);
        co_await g.invoke(kNew, 0x00265728u, 400u);
        g.cycles(2);
        obj = r[v0].d[0];
        if (obj != 0) {
            destino = u32(obj);
            g.write32(destino + 388u, dato::tv_caja_ventana);
            g.write32(destino + 16u, 0u);
            li(c, v0, f32(1.0f));
            g.write32(destino + 20u, 0u);
            g.write32(destino + 24u, 0u);
            g.write32(destino + 28u, f32(1.0f));
            g.write32(destino + 32u, 0u);
            g.write32(destino + 36u, 0u);
            g.write32(destino + 40u, 0u);
            g.write32(destino + 44u, f32(1.0f));
            g.write32(destino + 48u, 0u);
            g.write32(destino + 52u, 0u);
            g.write32(destino + 56u, 0u);
            g.write32(destino + 60u, f32(1.0f));
            g.cycles(19);
            co_await g.invoke(fn::sprite_quad_construct_with_vertex_block_0014AD90, 0x002662F4u, destino + 64u, 1u);
            g.write32(destino + 368u, 0u);
            g.write32(destino + 372u, 0u);
            g.write32(destino + 376u, 0u);
            g.write32(destino + 380u, 0u);
            g.write8(destino + 384u, 0u);
            g.cycles(6);
            co_await g.loop(0x00265730u);
        }
        g.write32(base + 280u, u32(obj));
        g.cycles(3);
        co_await g.invoke(fn::object_init_rect_from_global_00189070, 0x0026573Cu, g.read32(base + 280u));
        g.cycles(2);
        co_await g.invoke(kNew, 0x00265744u, 336u);
        g.cycles(2);
        obj = r[v0].d[0];
        if (obj != 0) {
            g.cycles(2);
            co_await g.invoke(fn::color_pair_construct_0026FB50, 0x00265754u, obj);
        }
        g.write32(base + 100u, u32(obj));
        li(c, a0, g.read32(base + 100u));
        r[a2].sd[0] = i16(g.read16(base + 270u));
        li(c, a3, g.read32(base + 272u));
        li(c, a1, base + 284u);
        g.cycles(6);
        co_await g.invoke(fn::menu_scene_construct_layers_and_models_0026EFA0, 0x0026576Cu);
        m = g.read32(base + 100u);
        g.cycles(1);
        {
            static constexpr struct { std::uint32_t miembro, otro, back; } kPartes[] = {
                {24u, 8u, 0x00265788u}, {28u, 8u, 0x002657A0u}, {32u, 16u, 0x002657B8u}, {36u, 16u, 0x002657D0u}};
            for (const auto &x : kPartes) {
                li(c, a0, g.read32(m + x.miembro));
                li(c, a1, g.read32(m + x.otro));
                r[a2].d[0] = 0;
                g.cycles(6);
                co_await g.invoke(metodo(276u, 20u), x.back);
            }
        }
        li(c, a0, g.read32(m + 12u));
        li(c, a1, g.read32(m + 8u));
        r[a2].d[0] = r[a1].d[0];
        g.cycles(6);
        co_await g.invoke(metodo(56u, 128u), 0x002657E8u);
        li(c, a0, g.read32(m + 116u));
        r[a1].d[0] = 0;
        g.cycles(5);
        co_await g.invoke(metodo(80u, 16u), 0x002657FCu);
        // Un objeto de 384 bytes por casillero en +76 + i * 4.
        p = base;
        q = base;
        g.cycles(3);
        for (i = 0;; ++i) {
            r[a1].d[0] = 0;
            r[a0].d[0] = self;
            li(c, v1, 0xFFFFFFFFu);
            g.cycles(4);
            while (FUN_00265540_cuenta(g, a1, a0, v0, v1)) co_await g.loop(0x00265818u);
            if (!FUN_00265540_quedan(g, i, a1, v0)) break;
            g.cycles(2);
            co_await g.invoke(kNew, 0x00266328u, 384u);
            g.cycles(2);
            obj = r[v0].d[0];
            if (obj != 0) {
                g.cycles(2);
                co_await g.invoke(fn::init_state_0026E5D0, 0x00266380u, obj);
                g.cycles(2);
                co_await g.loop(0x00266330u);
            }
            g.write32(p + 76u, u32(obj));
            r[a1].d[0] = 0;
            r[a0].d[0] = self;
            li(c, v1, 0xFFFFFFFFu);
            g.cycles(4);
            while (FUN_00265540_cuenta(g, a1, a0, v0, v1)) co_await g.loop(0x00266340u);
            r[t1].sd[0] = i16(g.read16(q + 250u));
            li(c, a0, g.read32(p + 76u));
            r[a3].sd[0] = i16(g.read16(q + 260u));
            r[t0].sd[0] = i16(r[a1].d[0]);
            li(c, a1, base + 284u);
            r[a2].d[0] = u64(i);
            g.cycles(8);
            co_await g.invoke(fn::menu_models_construct_with_motions_0026DCA0, 0x002663A8u);
            f = g.read32(p + 76u);
            li(c, a0, g.read32(f + 4u));
            li(c, a1, g.read32(f + 172u));
            r[a2].d[0] = 0;
            g.cycles(7);
            co_await g.invoke(metodo(276u, 20u), 0x002663C4u);
            li(c, v0, g.read32(f + 4u));
            li(c, a0, g.read32(r[v0].w[0] + 256u));
            li(c, a1, 1u);
            g.cycles(6);
            co_await g.invoke(metodo(16u, 28u), 0x002663DCu);
            li(c, a0, g.read32(f + 12u));
            li(c, a1, g.read32(f + 172u));
            r[a2].d[0] = 0;
            g.cycles(6);
            co_await g.invoke(metodo(276u, 20u), 0x002663F4u);
            li(c, v0, g.read32(f + 12u));
            li(c, a0, g.read32(r[v0].w[0] + 256u));
            li(c, a1, 1u);
            g.cycles(6);
            co_await g.invoke(metodo(16u, 28u), 0x0026640Cu);
            li(c, a0, g.read32(f + 352u));
            li(c, v0, g.read32(f));
            li(c, a1, g.read32(r[v0].w[0] + 28u));
            r[a2].d[0] = 0;
            g.cycles(7);
            co_await g.invoke(metodo(16u, 108u), 0x00266428u);
            p += 4u;
            q += 2u;
            g.cycles(4);
            co_await g.loop(0x00265808u);
        }
        g.cycles(2);
        co_await g.invoke(kNew, 0x00266440u, 92u);
        g.cycles(2);
        if (r[v0].d[0] != 0) {
            for (const std::uint32_t campo : {4u, 8u, 12u, 16u, 52u, 56u, 60u, 64u, 68u, 72u, 76u})
                g.write32(r[v0].w[0] + campo, 0u);
            g.cycles(12);
            co_await g.loop(0x00266448u);
        }
        g.write32(base + 104u, r[v0].w[0]);
        r[a2].d[0] = 0;
        r[a0].d[0] = self;
        li(c, v1, 0xFFFFFFFFu);
        g.cycles(4);
        while (FUN_00265540_cuenta(g, a2, a0, v0, v1)) co_await g.loop(0x00266458u);
        li(c, a0, g.read32(base + 104u));
        li(c, a1, base + 284u);
        li(c, a3, base + 250u);
        li(c, t0, base + 260u);
        g.cycles(5);
        co_await g.invoke(fn::mode_select_panel_init_002690F0, 0x002664D4u);
        m = g.read32(base + 104u);
        g.cycles(3);
        for (k = 0, off = 0;;) {
            li(c, v0, g.read32(m + 8u));
            li(c, a0, r[v0].w[0] + off);
            g.cycles(6);
            co_await g.invoke(metodo(8u, 40u), 0x002664F8u);
            ++k;
            r[v0].d[0] = k < 2 ? 1u : 0u;
            off += 384u;
            g.cycles(4);
            if (k >= 2) break;
            co_await g.loop(0x002664E0u);
        }
        li(c, a0, g.read32(m + 16u));
        g.cycles(5);
        co_await g.invoke(metodo(8u, 40u), 0x0026651Cu);
        g.cycles(2);
        co_await g.invoke(kGame, 0x00266524u);
        suma_672();
        li(c, a0, g.read32(m + 60u));
        g.cycles(5);
        co_await g.invoke(metodo(8u, 112u), 0x00266548u);
        li(c, a0, g.read32(m + 60u));
        r[a1].d[0] = 0;
        g.cycles(3);
        co_await g.invoke(fn::set_child_flag_clear_field_424_00142DF0, 0x00266554u);
        g.cycles(2);
        co_await g.invoke(kGame, 0x0026655Cu);
        li(c, a1, g.read32(r[v0].w[0] + 8u));
        g.cycles(3);
        if (r[a1].d[0] != 0) {
            g.cycles(2);
            li(c, a1, r[a1].w[0] + 672u);
        }
        g.cycles(2);
        li(c, a0, g.read32(m + 56u));
        co_await g.invoke(fn::set_state_2_then_methods_0025A0F0, 0x00266590u);
        li(c, v1, 1u);
        g.write8(base + 248u, 1u);
        r[v1].d[0] = g.read16(base + 332u);
        g.cycles(5);
        if (r[v1].d[0] == 0) {
            co_await g.loop(0x00266578u);
            avanza();
            g.cycles(4);
        } else {
            g.cycles(2);
            li(c, v1, 50u);
            co_await g.loop(0x00266570u);
            g.cycles(2);
            g.write16(base, 50u);
        }
        co_await g.loop(kFinal);
        break;
    }

    case 1:
        li(c, v1, g.read32(base + 100u));
        li(c, v1, g.read32(r[v1].w[0] + 328u));
        g.cycles(4);
        if (r[v1].sd[0] <= 0) {
            r[v1].d[0] = apretados & 24576ull;
            g.cycles(4);
            if (r[v1].d[0] != 0) {
                g.cycles(2);
                g.write16(base, 40u);
            }
            co_await g.loop(kFinal);
            break;
        }
        r[t1].d[0] = 0;
        r[a2].d[0] = self;
        li(c, a0, 0xFFFFFFFFu);
        g.cycles(3);
        for (;;) {  // +264 = 1 en el objeto de cada casillero
            r[t0].d[0] = 0;
            r[a3].d[0] = self;
            g.cycles(3);
            while (FUN_00265540_cuenta(g, t0, a3, v1, a0)) co_await g.loop(0x00265878u);
            if (!FUN_00265540_quedan(g, r[t1].sd[0], t0, v1)) break;
            li(c, v1, g.read32(r[a2].w[0] + 76u));
            li(c, t1, r[t1].w[0] + 1u);
            g.write32(r[v1].w[0] + 264u, r[a1].w[0]);
            li(c, a2, r[a2].w[0] + 4u);
            g.cycles(5);
            co_await g.loop(0x0026586Cu);
        }
        r[a0].d[0] = g.read16(base + 328u);
        li(c, v1, 1u);
        g.cycles(4);
        if (r[a0].d[0] != r[v1].d[0]) {
            avanza();
            g.cycles(4);
        } else {
            pone(100u);
            g.cycles(3);
        }
        co_await g.loop(kFinal);
        break;

    case 2:
        li(c, v1, g.read32(base + 104u));
        li(c, a0, 1u);
        g.write32(r[v1].w[0] + 20u, 1u);
        avanza();
        g.cycles(6);
        [[fallthrough]];
    case 3:
        li(c, a0, g.read32(base + 104u));
        li(c, v1, 4u);
        li(c, a0, g.read32(r[a0].w[0] + 20u));
        g.cycles(5);
        if (r[a0].d[0] != r[v1].d[0]) break;
        r[t1].d[0] = 0;
        r[a2].d[0] = self;
        li(c, a1, 0xFFFFFFFFu);
        li(c, a0, 3u);
        g.cycles(4);
        for (;;) {  // +264 = 3 en el objeto de cada casillero
            r[t0].d[0] = 0;
            r[a3].d[0] = self;
            g.cycles(3);
            while (FUN_00265540_cuenta(g, t0, a3, v1, a1)) co_await g.loop(0x002658F8u);
            if (!FUN_00265540_quedan(g, r[t1].sd[0], t0, v1)) break;
            li(c, v1, g.read32(r[a2].w[0] + 76u));
            li(c, t1, r[t1].w[0] + 1u);
            g.write32(r[v1].w[0] + 264u, r[a0].w[0]);
            li(c, a2, r[a2].w[0] + 4u);
            g.cycles(5);
            co_await g.loop(0x002658ECu);
        }
        pone(5u);
        g.cycles(3);
        co_await g.loop(kFinal);
        break;

    case 5:  // lee los botones
        r[v1].d[0] = g.read8(base + 340u);
        g.cycles(3);
        if (r[v1].d[0] == 0) break;
        r[a1].d[0] = apretados;
        r[v1].d[0] = r[a1].d[0] & 8192ull;
        g.cycles(4);
        if (r[v1].d[0] != 0) {  // sonido y estado 30
            FUN_00265540_copia_inicio(g, pila + 224u);
            while (FUN_00265540_copia(g)) co_await g.loop(0x0026595Cu);
            r[v0].d[0] = g.read16(pila + 232u);
            g.cycles(3);
            if (r[v0].d[0] == 0) {
                sonido_objeto(pila + 234u);
                co_await g.invoke(kSonido, 0x0026599Cu);
                g.cycles(2);
            } else {
                g.cycles(2);
                co_await g.invoke(kGame, 0x002659ACu);
                g.cycles(2);
                co_await g.invoke(kGame, 0x002659B4u);
                sonido_juego(pila + 234u);
                co_await g.invoke(kSonido, 0x002659C8u);
                g.cycles(1);
            }
            g.cycles(2);
            pone(30u);
            break;
        }
        r[a0].d[0] &= 65535ull;
        r[v1].d[0] = r[a0].d[0] & 128ull;
        g.cycles(4);
        if (r[v1].d[0] != 0) {  // +192 baja uno en cada objeto (de menos que 0 pasa a [+184] - 1)
            FUN_00265540_copia_inicio(g, pila + 192u);
            while (FUN_00265540_copia(g)) co_await g.loop(0x00266664u);
            r[v0].d[0] = g.read16(pila + 192u);
            g.cycles(3);
            if (r[v0].d[0] == 0) {
                sonido_objeto(pila + 194u);
                co_await g.invoke(kSonido, 0x002666A4u);
                g.cycles(2);
            } else {
                g.cycles(2);
                co_await g.invoke(kGame, 0x002666B4u);
                g.cycles(2);
                co_await g.invoke(kGame, 0x002666BCu);
                sonido_juego(pila + 194u);
                co_await g.invoke(kSonido, 0x002666D0u);
                g.cycles(1);
            }
            r[t1].d[0] = 0;
            r[a3].d[0] = self;
            li(c, a2, 0xFFFFFFFFu);
            li(c, a0, 1u);
            li(c, v1, 5u);
            g.cycles(4);
            for (;;) {
                r[t0].d[0] = 0;
                r[a1].d[0] = self;
                g.cycles(3);
                while (FUN_00265540_cuenta(g, t0, a1, v0, a2)) co_await g.loop(0x002666F0u);
                if (!FUN_00265540_quedan(g, r[t1].sd[0], t0, v0)) break;
                li(c, a1, g.read32(r[a3].w[0] + 76u));
                li(c, v0, g.read32(r[a1].w[0] + 192u));
                g.write32(r[a1].w[0] + 196u, r[v0].w[0]);
                g.write32(r[a1].w[0] + 200u, r[a0].w[0]);
                li(c, v0, g.read32(r[a1].w[0] + 192u));
                li(c, v0, r[v0].w[0] - 1u);
                g.write32(r[a1].w[0] + 192u, r[v0].w[0]);
                li(c, v0, g.read32(r[a1].w[0] + 192u));
                g.cycles(10);
                if (r[v0].sd[0] < 0) {
                    li(c, v0, g.read32(r[a1].w[0] + 184u));
                    li(c, v0, r[v0].w[0] - 1u);
                    g.write32(r[a1].w[0] + 192u, r[v0].w[0]);
                    g.cycles(4);
                    co_await g.loop(0x00266768u);
                } else {
                    g.cycles(1);
                }
                g.write32(r[a1].w[0] + 264u, r[v1].w[0]);
                li(c, a3, r[a3].w[0] + 4u);
                li(c, t1, r[t1].w[0] + 1u);
                g.cycles(4);
                co_await g.loop(0x002666E4u);
            }
            r[a2].d[0] = 0;
            li(c, a0, 0xFFFFFFFFu);
            g.cycles(2);
            for (;;) {
                r[a1].d[0] = 0;
                r[v1].d[0] = self;
                g.cycles(2);
                while (FUN_00265540_cuenta(g, a1, v1, v0, a0)) co_await g.loop(0x00266798u);
                b = FUN_00265540_busca(g, base, a1, a2, v0, v1);
                if (b != Busca::sigue) break;
                co_await g.loop(0x00266790u);
            }
            g.cycles(2);
            if (b == Busca::fin) {
                r[a1].d[0] = 0;
                co_await g.loop(0x0026681Cu);
                g.cycles(1);
            }
            li(c, v1, g.read32(base + (r[a1].w[0] << 2) + 76u));
            li(c, v0, f32(-0.3f));
            c.f[12] = f32(-0.3f);
            li(c, a0, r[v1].w[0] + 252u);
            g.cycles(10);
            co_await g.invoke(g.read32(g.read32(r[v1].w[0] + 256u) + 12u), 0x00266848u);
            li(c, a2, g.read32(base + 104u));
            li(c, a1, 1u);
            li(c, a0, 5u);
            g.write32(r[a2].w[0] + 32u, 1u);
            g.write32(r[a2].w[0] + 20u, 5u);
            pone(6u);
            g.cycles(8);
            co_await g.loop(kFinal);
            break;
        }
        r[v1].d[0] = r[a0].d[0] & 32ull;
        g.cycles(3);
        if (r[v1].d[0] != 0) {  // +192 sube uno en cada objeto (al llegar a [+184] pasa a 0)
            FUN_00265540_copia_inicio(g, pila + 160u);
            while (FUN_00265540_copia(g)) co_await g.loop(0x00265A00u);
            r[v0].d[0] = g.read16(pila + 160u);
            g.cycles(3);
            if (r[v0].d[0] == 0) {
                sonido_objeto(pila + 162u);
                co_await g.invoke(kSonido, 0x00265A40u);
                g.cycles(2);
            } else {
                g.cycles(2);
                co_await g.invoke(kGame, 0x00265A50u);
                g.cycles(2);
                co_await g.invoke(kGame, 0x00265A58u);
                sonido_juego(pila + 162u);
                co_await g.invoke(kSonido, 0x00265A6Cu);
                g.cycles(1);
            }
            r[t0].d[0] = 0;
            r[a3].d[0] = self;
            li(c, a2, 0xFFFFFFFFu);
            li(c, v0, 5u);
            g.cycles(3);
            for (;;) {
                r[a1].d[0] = 0;
                r[a0].d[0] = self;
                g.cycles(3);
                while (FUN_00265540_cuenta(g, a1, a0, v1, a2)) co_await g.loop(0x00265A88u);
                if (!FUN_00265540_quedan(g, r[t0].sd[0], a1, v1)) break;
                li(c, a1, g.read32(r[a3].w[0] + 76u));
                li(c, v1, g.read32(r[a1].w[0] + 192u));
                g.write32(r[a1].w[0] + 196u, r[v1].w[0]);
                g.write32(r[a1].w[0] + 200u, 0u);
                li(c, v1, g.read32(r[a1].w[0] + 192u));
                li(c, v1, r[v1].w[0] + 1u);
                g.write32(r[a1].w[0] + 192u, r[v1].w[0]);
                li(c, a0, g.read32(r[a1].w[0] + 192u));
                li(c, v1, g.read32(r[a1].w[0] + 184u));
                g.cycles(12);
                if (r[a0].sd[0] >= r[v1].sd[0]) {
                    g.cycles(2);
                    g.write32(r[a1].w[0] + 192u, 0u);
                    co_await g.loop(0x002668B8u);
                } else {
                    g.cycles(1);
                }
                g.write32(r[a1].w[0] + 264u, r[v0].w[0]);
                li(c, a3, r[a3].w[0] + 4u);
                li(c, t0, r[t0].w[0] + 1u);
                g.cycles(4);
                co_await g.loop(0x00265A7Cu);
            }
            r[a2].d[0] = 0;
            li(c, a0, 0xFFFFFFFFu);
            g.cycles(2);
            for (;;) {
                r[a1].d[0] = 0;
                r[v1].d[0] = self;
                g.cycles(2);
                while (FUN_00265540_cuenta(g, a1, v1, v0, a0)) co_await g.loop(0x002668E0u);
                b = FUN_00265540_busca(g, base, a1, a2, v0, v1);
                if (b != Busca::sigue) break;
                co_await g.loop(0x002668D8u);
            }
            g.cycles(2);
            if (b == Busca::fin) {
                r[a1].d[0] = 0;
                co_await g.loop(0x00266964u);
                g.cycles(1);
            }
            li(c, v1, g.read32(base + (r[a1].w[0] << 2) + 76u));
            li(c, v0, f32(-0.3f));
            c.f[12] = f32(-0.3f);
            li(c, a0, r[v1].w[0] + 252u);
            g.cycles(10);
            co_await g.invoke(g.read32(g.read32(r[v1].w[0] + 256u) + 12u), 0x00266990u);
            li(c, a1, g.read32(base + 104u));
            li(c, a0, 5u);
            g.write32(r[a1].w[0] + 32u, 0u);
            g.write32(r[a1].w[0] + 20u, 5u);
            pone(6u);
            g.cycles(7);
            co_await g.loop(kFinal);
            break;
        }
        r[v1].d[0] = r[a1].d[0] & 16384ull;
        g.cycles(3);
        if (r[v1].d[0] == 0) break;
        r[a3].d[0] = 0;
        li(c, a1, 0xFFFFFFFFu);
        g.cycles(2);
        for (;;) {
            r[a2].d[0] = 0;
            r[a0].d[0] = self;
            g.cycles(2);
            while (FUN_00265540_cuenta(g, a2, a0, v1, a1)) co_await g.loop(0x00265ADCu);
            b = FUN_00265540_busca(g, base, a2, a3, v1, a0);
            if (b != Busca::sigue) break;
            co_await g.loop(0x00265AD4u);
        }
        g.cycles(2);
        if (b == Busca::fin) {
            r[a2].d[0] = 0;
            co_await g.loop(0x00266A00u);
            g.cycles(1);
        }
        li(c, a0, 2u);
        li(c, v1, g.read32(base + (r[a2].w[0] << 2) + 76u));
        r[v1].sd[0] = i16(g.read16(r[v1].w[0] + 188u));
        g.cycles(7);
        if (r[v1].d[0] == r[a0].d[0]) {
            r[v1].d[0] = g.read16(base + 328u);
            g.cycles(3);
            if (r[v1].d[0] == r[a0].d[0]) {
                co_await g.loop(kFinal);
                break;
            }
            g.cycles(2);
        }
        FUN_00265540_copia_inicio(g, pila + 128u);
        while (FUN_00265540_copia(g)) co_await g.loop(0x00266A94u);
        r[v0].d[0] = g.read16(pila + 132u);
        g.cycles(3);
        if (r[v0].d[0] != 0) {
            co_await g.loop(0x00266A4Cu);
            g.cycles(2);
            co_await g.invoke(kGame, 0x00266A54u);
            g.cycles(2);
            co_await g.invoke(kGame, 0x00266A5Cu);
            sonido_juego(pila + 134u);
            co_await g.invoke(kSonido, 0x00266A70u);
            g.cycles(1);
        } else {
            g.cycles(2);
            r[a1].d[0] = g.read16(pila + 134u);
            co_await g.loop(0x00266A34u);
            li(c, a2, 127u);
            li(c, a0, g.read32(base + 324u));
            li(c, a3, 64u);
            g.cycles(4);
            co_await g.invoke(kSonido, 0x00266A44u);
            g.cycles(2);
        }
        pone(10u);
        g.cycles(2);
        co_await g.loop(kFinal);
        break;

    case 6:  // vuelve a 5 cuando +264 vale 4 en el objeto de todos los casilleros
        r[t2].d[0] = 1;
        r[t1].d[0] = 0;
        r[a2].d[0] = self;
        li(c, a1, 0xFFFFFFFFu);
        li(c, a0, 4u);
        g.cycles(5);
        for (;;) {
            r[t0].d[0] = 0;
            r[a3].d[0] = self;
            g.cycles(2);
            while (FUN_00265540_cuenta(g, t0, a3, v1, a1)) co_await g.loop(0x00265B2Cu);
            r[v1].d[0] = FUN_00265540_quedan(g, r[t1].sd[0], t0, v1) ? 1u : 0u;
            if (r[v1].d[0] == 0) break;
            co_await g.loop(0x00266AC8u);
            li(c, v1, g.read32(r[a2].w[0] + 76u));
            li(c, v1, g.read32(r[v1].w[0] + 264u));
            g.cycles(4);
            if (r[v1].d[0] != r[a0].d[0]) {
                g.cycles(2);
                r[t2].d[0] = 0;
                co_await g.loop(0x00266AF8u);
                break;
            }
            li(c, a2, r[a2].w[0] + 4u);
            li(c, t1, r[t1].w[0] + 1u);
            g.cycles(3);
            co_await g.loop(0x00265B24u);
        }
        g.cycles(2);
        if (r[t2].d[0] != 0) {
            pone(5u);
            g.cycles(3);
        }
        co_await g.loop(kFinal);
        break;

    case 10:
        li(c, v1, g.read32(base + 104u));
        g.write32(r[v1].w[0] + 20u, 7u);
        li(c, v1, g.read32(base + 100u));
        g.write32(r[v1].w[0] + 328u, 5u);
        g.write32(base + 276u, 0u);
        r[a3].d[0] = 0;
        li(c, a1, 0xFFFFFFFFu);
        g.cycles(9);
        for (;;) {
            r[a2].d[0] = 0;
            r[a0].d[0] = self;
            g.cycles(2);
            while (FUN_00265540_cuenta(g, a2, a0, v1, a1)) co_await g.loop(0x00265B8Cu);
            b = FUN_00265540_busca(g, base, a2, a3, v1, a0);
            if (b != Busca::sigue) break;
            co_await g.loop(0x00265B84u);
        }
        g.cycles(2);
        if (b == Busca::fin) {
            r[a2].d[0] = 0;
            co_await g.loop(0x00266B60u);
            g.cycles(1);
        }
        li(c, v1, 1u);
        li(c, a0, g.read32(base + (r[a2].w[0] << 2) + 76u));
        r[a0].sd[0] = i16(g.read16(r[a0].w[0] + 188u));
        g.write16(base + 338u, r[a0].w[0]);
        r[a0].sd[0] = i16(g.read16(base + 338u));
        g.cycles(9);
        if (r[a0].d[0] == r[v1].d[0]) {
            g.cycles(5);
            co_await g.invoke(g.read32(g.read32(base + 380u) + 12u), 0x00266BB4u, base + 364u, 2419u);
            g.cycles(4);
            co_await g.invoke(g.read32(g.read32(base + 380u) + 32u), 0x00266BC4u, base + 364u);
            g.cycles(2);
            co_await g.invoke(fn::memory_alloc_from_global_heap_00100270, 0x00266BCCu, r[v0].d[0]);
            g.write32(r[gp].w[0] - 29100u, r[v0].w[0]);
            destino = g.read32(g.read32(base + 380u) + 20u);
            g.cycles(8);
            co_await g.invoke(destino, 0x00266BECu, base + 364u, r[v0].d[0], 0u, 0u);
            g.cycles(2);
            r[v1].d[0] = g.read16(base);
            co_await g.loop(0x00266B8Cu);
        } else {
            r[v1].d[0] = g.read16(base);
            g.cycles(1);
        }
        li(c, v1, r[v1].w[0] + 1u);
        g.write16(base, r[v1].w[0]);
        g.cycles(3);
        co_await g.loop(kFinal);
        break;

    case 11:
        r[a0].d[0] = apretados & 24576ull;
        c.f[0] = g.add(g.read_float(base + 276u), g.read_float(kPaso)).bits;
        li(c, v1, 0x00510000u);
        g.write32(base + 276u, c.f[0]);
        g.cycles(8);
        if (r[a0].d[0] != 0) {
            li(c, v1, g.read32(base + 104u));
            li(c, a0, 1u);
            g.write8(r[v1].w[0] + 89u, 1u);
            g.write16(base, 20u);
            g.cycles(5);
            co_await g.loop(kFinal);
            break;
        }
        destino = g.read32(base + 276u);
        li(c, v1, f32(60.0f));
        c.f[0] = f32(60.0f);
        fpu_compare(c, fp::key(destino) <= fp::key(c.f[0]));
        g.cycles(7);
        if ((c.fcr31 & kFpuCondition) != 0) break;
        r[a2].d[0] = 0;
        li(c, a0, 0xFFFFFFFFu);
        g.cycles(2);
        for (;;) {
            r[a1].d[0] = 0;
            r[v1].d[0] = self;
            g.cycles(2);
            while (FUN_00265540_cuenta(g, a1, v1, v0, a0)) co_await g.loop(0x00265C0Cu);
            b = FUN_00265540_busca(g, base, a1, a2, v0, v1);
            if (b != Busca::sigue) break;
            co_await g.loop(0x00265C04u);
        }
        g.cycles(2);
        if (b == Busca::fin) {
            r[a1].d[0] = 0;
            co_await g.loop(0x00266C54u);
            g.cycles(1);
        }
        li(c, v0, base + (r[a1].w[0] << 2));
        f = g.read32(r[v0].w[0] + 76u);
        p = f;
        g.cycles(5);
        for (k = 0;;) {  // los 13 objetos de +16 en adelante
            li(c, v0, g.read32(p + 16u));
            g.cycles(3);
            co_await g.invoke(kEstado, 0x00266C78u, g.read32(r[v0].w[0] + 256u));
            li(c, v1, 1u);
            g.cycles(3);
            if (r[v0].d[0] != r[v1].d[0]) {
                li(c, a0, g.read32(p + 16u));
                li(c, a1, g.read32(f + 172u));
                r[a2].d[0] = 0;
                g.cycles(6);
                co_await g.invoke(metodo(276u, 20u), 0x00266CD4u);
                g.cycles(2);
                co_await g.loop(0x00266C88u);
            } else {
                g.cycles(1);
            }
            ++k;
            r[v1].d[0] = k < 13 ? 1u : 0u;
            p += 4u;
            g.cycles(4);
            if (k >= 13) break;
            co_await g.loop(0x00266C6Cu);
        }
        g.write8(f + 260u, 1u);
        g.write32(base + 276u, 0u);
        avanza();
        g.cycles(7);
        co_await g.loop(kFinal);
        break;

    case 12:
        r[a0].d[0] = apretados & 8192ull;
        c.f[0] = g.add(g.read_float(base + 276u), g.read_float(kPaso)).bits;
        li(c, v1, 0x00510000u);
        g.write32(base + 276u, c.f[0]);
        g.cycles(8);
        if (r[a0].d[0] == 0) {
            destino = g.read32(base + 276u);
            li(c, v1, f32(180.0f));
            c.f[0] = f32(180.0f);
            fpu_compare(c, fp::key(destino) <= fp::key(c.f[0]));
            g.cycles(7);
            if ((c.fcr31 & kFpuCondition) != 0) break;
            g.cycles(2);
        }
        li(c, a0, g.read32(base + 104u));
        li(c, a1, 1u);
        g.write8(r[a0].w[0] + 89u, 1u);
        pone(20u);
        g.cycles(6);
        co_await g.loop(kFinal);
        break;

    case 20:
    case 40:
        li(c, v0, 20u);
        g.cycles(3);
        if (r[v1].d[0] == r[v0].d[0]) {
            li(c, v0, f32(3.0f));
            g.write32(pila + 268u, f32(3.0f));
            g.cycles(4);
            voz = word(g.read32(base + 348u));
            co_await g.invoke(kGame, 0x00266D08u);
            g.cycles(2);
            co_await g.invoke(kGame, 0x00266D10u);
            g.cycles(2);
            li(c, v0, g.read32(r[v0].w[0] + juego::reproductor_flujos));
            if (i64(voz) >= 0) {
                direccion_voz(v0, u32(voz));
                li(c, a1, pila + 268u);
                g.cycles(7);
                co_await g.invoke(fn::update_fade_001CF3B0, 0x00266D34u);
                g.cycles(2);
            }
            co_await g.loop(0x00265C90u);
        }
        g.cycles(2);
        co_await g.invoke(kGame, 0x00265C98u);
        suma_672();
        li(c, v0, 0x00460000u);
        c.f[12] = g.read32(dato::paso_fundido_pantalla);
        li(c, a0, g.read32(base + 280u));
        g.cycles(4);
        co_await g.invoke(fn::screen_fade_start_00188F20, 0x00265CB8u);
        li(c, v1, g.read32(base + 280u));
        li(c, v0, 0x4B7FFFF5u);
        c.f[12] = f32(16777205.0f);
        li(c, a0, r[v1].w[0] + 64u);
        g.cycles(6);
        co_await g.invoke(fn::sprite_set_depth_0014C5F0, 0x00265CD0u);
        r[v0].d[0] = g.read16(base);
        li(c, v0, r[v0].w[0] + 1u);
        g.write16(base, r[v0].w[0]);
        g.cycles(3);
        [[fallthrough]];
    case 21:
    case 41:  // espera el fundido de +280; desde 21 sigue con la voz de +348 y pasa a 1000
        f12_paso();
        li(c, a0, g.read32(base + 280u));
        g.cycles(4);
        co_await g.invoke(fn::screen_fade_update_00188AC0, 0x00265CECu);
        g.cycles(2);
        co_await g.invoke(fn::screen_fade_is_done_00188A10, 0x00265CF4u, g.read32(base + 280u));
        g.cycles(2);
        if (r[v0].d[0] == 0) break;
        r[a0].d[0] = g.read16(base);
        li(c, v1, 21u);
        g.cycles(4);
        if (r[a0].d[0] != r[v1].d[0]) {
            pone(50u);
            g.cycles(3);
            co_await g.loop(kFinal);
            break;
        }
        r[v1].sd[0] = i16(g.read16(base + 338u));
        li(c, v0, 1u);
        g.cycles(4);
        if (r[v1].d[0] == r[v0].d[0]) {
            g.cycles(4);
            co_await g.invoke(g.read32(g.read32(base + 380u) + 24u), 0x00265D2Cu, base + 364u);
            g.cycles(2);
            if (r[v0].d[0] != 0) break;
            r[v0].d[0] = g.read8(base + 364u);
            g.cycles(3);
            if (r[v0].d[0] != 0) {
                g.cycles(4);
                co_await g.invoke(g.read32(g.read32(base + 380u) + 28u), 0x00265D50u, base + 364u);
            }
        }
        g.cycles(2);
        co_await g.invoke(kGame, 0x00265D58u);
        g.cycles(2);
        co_await g.invoke(kGame, 0x00265D60u);
        li(c, a0, g.read32(base + 348u));
        li(c, v1, g.read32(r[v0].w[0] + juego::reproductor_flujos));
        g.cycles(3);
        if (r[a0].sd[0] >= 0) {
            direccion_voz(v1, r[a0].w[0]);
            g.cycles(6);
            co_await g.invoke(fn::stream_voice_release_if_finished_001CF210, 0x00265D84u);
            g.cycles(2);
            r[v1].d[0] = r[v0].d[0];
        } else {
            li(c, v1, 1u);
            g.cycles(1);
        }
        r[v1].d[0] &= 255ull;
        g.cycles(3);
        if (r[v1].d[0] == 0) break;
        pone(1000u);
        g.cycles(3);
        break;

    case 30:
        li(c, v0, 1u);
        r[t0].d[0] = 0;
        g.write8(base + 336u, 1u);
        r[a1].d[0] = self;
        li(c, a0, 0xFFFFFFFFu);
        li(c, v1, 11u);
        g.cycles(6);
        for (;;) {  // +264 = 11 en el objeto de cada casillero
            r[a3].d[0] = 0;
            r[a2].d[0] = self;
            g.cycles(2);
            while (FUN_00265540_cuenta(g, a3, a2, v0, a0)) co_await g.loop(0x00265DC8u);
            if (!FUN_00265540_quedan(g, r[t0].sd[0], a3, v0)) break;
            li(c, v0, g.read32(r[a1].w[0] + 76u));
            li(c, t0, r[t0].w[0] + 1u);
            g.write32(r[v0].w[0] + 264u, r[v1].w[0]);
            li(c, a1, r[a1].w[0] + 4u);
            g.cycles(5);
            co_await g.loop(0x00265DC0u);
        }
        g.write32(base + 276u, 0u);
        li(c, v0, f32(3.0f));
        g.write32(pila + 264u, f32(3.0f));
        g.cycles(5);
        voz = word(g.read32(base + 348u));
        co_await g.invoke(kGame, 0x00266D84u);
        g.cycles(2);
        co_await g.invoke(kGame, 0x00266D8Cu);
        g.cycles(2);
        li(c, v1, g.read32(r[v0].w[0] + juego::reproductor_flujos));
        if (i64(voz) >= 0) {
            direccion_voz(v1, u32(voz));
            li(c, a1, pila + 264u);
            g.cycles(7);
            co_await g.invoke(fn::update_fade_001CF3B0, 0x00266DC0u);
            g.cycles(2);
            r[v1].d[0] = g.read16(base);
            co_await g.loop(0x00266D98u);
        } else {
            r[v1].d[0] = g.read16(base);
            g.cycles(1);
        }
        li(c, v1, r[v1].w[0] + 1u);
        g.write16(base, r[v1].w[0]);
        g.cycles(3);
        co_await g.loop(kFinal);
        break;

    case 31:
        destino = g.add(g.read_float(base + 276u), g.read_float(kPaso)).bits;
        li(c, v1, f32(120.0f));
        c.f[0] = f32(120.0f);
        fpu_compare(c, fp::key(destino) < fp::key(c.f[0]));
        g.write32(base + 276u, destino);
        g.cycles(10);
        if ((c.fcr31 & kFpuCondition) != 0) break;
        g.cycles(2);
        co_await g.invoke(kGame, 0x00265E30u);
        g.cycles(2);
        co_await g.invoke(kGame, 0x00265E38u);
        li(c, a0, g.read32(base + 348u));
        li(c, v1, g.read32(r[v0].w[0] + juego::reproductor_flujos));
        g.cycles(3);
        if (r[a0].sd[0] >= 0) {
            direccion_voz(v1, r[a0].w[0]);
            g.cycles(6);
            co_await g.invoke(fn::stream_voice_release_if_finished_001CF210, 0x00265E5Cu);
            g.cycles(2);
            r[v1].d[0] = r[v0].d[0];
        } else {
            li(c, v1, 1u);
            g.cycles(1);
        }
        r[v1].d[0] &= 255ull;
        g.cycles(3);
        if (r[v1].d[0] == 0) break;
        pone(1000u);
        g.cycles(3);
        break;

    case 50:
        li(c, v0, g.read32(base + 100u));
        g.write32(r[v0].w[0] + 328u, 4u);
        p = base;
        g.cycles(5);
        for (i = 0;; ++i) {  // +264 = 3 y metodo +12 de [+256] sobre +252 en el objeto de cada casillero
            r[a1].d[0] = 0;
            r[a0].d[0] = self;
            li(c, v1, 0xFFFFFFFFu);
            g.cycles(3);
            while (FUN_00265540_cuenta(g, a1, a0, v0, v1)) co_await g.loop(0x00265EA0u);
            if (!FUN_00265540_quedan(g, i, a1, v0)) break;
            li(c, v1, g.read32(p + 76u));
            c.f[12] = f32(-0.3f);
            g.write32(r[v1].w[0] + 264u, 3u);
            li(c, v0, g.read32(p + 76u));
            li(c, a0, r[v0].w[0] + 252u);
            g.cycles(11);
            co_await g.invoke(g.read32(g.read32(r[v0].w[0] + 256u) + 12u), 0x00266E08u);
            p += 4u;
            g.cycles(3);
            co_await g.loop(0x00265E94u);
        }
        r[v1].d[0] = g.read16(base + 328u);
        li(c, v0, 1u);
        g.cycles(4);
        if (r[v1].d[0] != r[v0].d[0]) {
            li(c, v0, g.read32(base + 104u));
            li(c, v1, 2u);
            g.cycles(4);
            g.write32(r[v0].w[0] + 20u, 2u);
            co_await g.loop(0x00266E28u);
        }
        g.cycles(2);
        co_await g.invoke(kGame, 0x00266E30u);
        suma_672();
        li(c, v0, 0x00460000u);
        c.f[12] = g.read32(dato::paso_fundido_pantalla);
        li(c, a0, g.read32(base + 280u));
        g.cycles(4);
        co_await g.invoke(fn::object_reset_rows_and_notify_00189000, 0x00266E50u);
        li(c, v1, g.read32(base + 280u));
        li(c, v0, 0x4B7FFFF5u);
        c.f[12] = f32(16777205.0f);
        li(c, a0, r[v1].w[0] + 64u);
        g.cycles(6);
        co_await g.invoke(fn::sprite_set_depth_0014C5F0, 0x00266E68u);
        g.write8(base + 360u, 1u);
        avanza();
        g.cycles(6);
        co_await g.loop(kFinal);
        break;

    case 51:
        f12_paso();
        li(c, a0, g.read32(base + 280u));
        g.cycles(4);
        co_await g.invoke(fn::screen_fade_update_00188AC0, 0x00265EE8u);
        g.cycles(2);
        co_await g.invoke(fn::screen_fade_is_done_00188A10, 0x00265EF0u, g.read32(base + 280u));
        g.cycles(2);
        if (r[v0].d[0] == 0) break;
        r[a0].d[0] = g.read16(base + 328u);
        g.cycles(4);
        pone(r[a0].d[0] != 1 ? 3u : 100u);
        g.cycles(3);
        break;

    case 100:
        li(c, a0, g.read32(base + 100u));
        li(c, v1, 4u);
        li(c, a0, g.read32(r[a0].w[0] + 328u));
        g.cycles(5);
        if (r[a0].d[0] != r[v1].d[0]) break;
        r[a3].d[0] = 0;
        li(c, a1, 0xFFFFFFFFu);
        g.cycles(2);
        for (;;) {
            r[a2].d[0] = 0;
            r[a0].d[0] = self;
            g.cycles(2);
            while (FUN_00265540_cuenta(g, a2, a0, v1, a1)) co_await g.loop(0x00265F44u);
            b = FUN_00265540_busca(g, base, a2, a3, v1, a0);
            if (b != Busca::sigue) break;
            co_await g.loop(0x00265F3Cu);
        }
        g.cycles(2);
        if (b == Busca::fin) {
            r[a2].d[0] = 0;
            co_await g.loop(0x00266EDCu);
            g.cycles(1);
        }
        g.write16(base + 330u, r[a2].w[0]);
        li(c, a1, 7u);
        li(c, a0, 1u);
        li(c, v1, g.read32(base + (g.read16(base + 330u) << 2) + 76u));
        g.write32(r[v1].w[0] + 264u, 7u);
        li(c, v1, base + (g.read16(base + 330u) << 1));
        g.write16(r[v1].w[0] + 260u, 1u);
        avanza();
        g.cycles(15);
        co_await g.loop(kFinal);
        break;

    case 101:
        li(c, a0, g.read32(base + (g.read16(base + 330u) << 2) + 76u));
        li(c, v1, 4u);
        li(c, a0, g.read32(r[a0].w[0] + 264u));
        g.cycles(8);
        if (r[a0].d[0] != r[v1].d[0]) break;
        pone(2u);
        g.cycles(3);
        break;

    case 1000: {  // pide el cierre de los objetos de +108, +100, +104 y +76
        li(c, v0, g.read32(base + 108u));
        g.cycles(3);
        co_await g.invoke(fn::pointer_array_reallocate_if_capacity_low_00321A30, 0x00265FB0u, g.read32(r[v0].w[0] + 560u));
        li(c, v0, g.read32(base + 108u));
        g.write8(r[v0].w[0] + 228u, 0u);
        li(c, a0, g.read32(base + 108u));
        g.cycles(4);
        co_await g.invoke(fn::camera_view_detach_and_deactivate_0015E800, 0x00265FC0u);
        g.write8(base + 248u, 0u);
        m = g.read32(base + 100u);
        g.cycles(2);
        {
            static constexpr struct { std::uint32_t miembro, otro, back; } kPartes[] = {
                {24u, 8u, 0x00265FDCu}, {32u, 16u, 0x00265FF0u}, {36u, 16u, 0x00266004u}};
            for (const auto &x : kPartes) {
                li(c, a0, g.read32(m + x.miembro));
                li(c, a1, g.read32(m + x.otro));
                g.cycles(5);
                co_await g.invoke(metodo(276u, 24u), x.back);
            }
        }
        li(c, v0, g.read32(m + 28u));
        g.cycles(3);
        co_await g.invoke(kEstado, 0x00266010u, g.read32(r[v0].w[0] + 256u));
        li(c, v1, 1u);
        g.cycles(3);
        if (r[v0].d[0] == r[v1].d[0]) {
            li(c, a0, g.read32(m + 28u));
            li(c, a1, g.read32(m + 8u));
            g.cycles(5);
            co_await g.invoke(metodo(276u, 24u), 0x00266030u);
        }
        li(c, v0, g.read32(m + 116u));
        li(c, v0, g.read32(r[v0].w[0]));
        g.cycles(4);
        co_await g.invoke(kEstado, 0x00266040u, g.read32(r[v0].w[0] + 256u));
        li(c, v1, 1u);
        g.cycles(3);
        if (r[v0].d[0] == r[v1].d[0]) {
            li(c, a0, g.read32(m + 116u));
            r[a1].d[0] = 0;
            g.cycles(5);
            co_await g.invoke(metodo(80u, 20u), 0x00266060u);
        }
        li(c, a0, g.read32(m + 12u));
        li(c, a1, g.read32(m + 8u));
        r[a2].d[0] = r[a1].d[0];
        g.cycles(6);
        co_await g.invoke(metodo(56u, 136u), 0x00266078u);

        m = g.read32(base + 104u);
        g.cycles(3);
        for (k = 0, off = 0;;) {
            li(c, v0, g.read32(m + 8u));
            li(c, v0, r[v0].w[0] + off);
            g.cycles(4);
            co_await g.invoke(kEstado, 0x00266094u, g.read32(r[v0].w[0] + 12u));
            li(c, v1, 1u);
            g.cycles(3);
            if (r[v0].d[0] == r[v1].d[0]) {
                li(c, v0, g.read32(m + 8u));
                li(c, a0, r[v0].w[0] + off);
                g.cycles(6);
                co_await g.invoke(metodo(8u, 44u), 0x00266F3Cu);
                g.cycles(2);
                co_await g.loop(0x002660A0u);
            }
            ++k;
            r[v0].d[0] = k < 2 ? 1u : 0u;
            off += 384u;
            g.cycles(4);
            if (k >= 2) break;
            co_await g.loop(0x00266084u);
        }
        g.cycles(2);
        co_await g.invoke(fn::menu_draw_loaded_items_384_003B1400, 0x002660B8u, g.read32(m + 4u));
        li(c, v0, g.read32(m + 16u));
        g.cycles(3);
        co_await g.invoke(kEstado, 0x002660C4u, g.read32(r[v0].w[0] + 12u));
        li(c, v1, 1u);
        g.cycles(3);
        if (r[v0].d[0] == r[v1].d[0]) {
            li(c, a0, g.read32(m + 16u));
            g.cycles(5);
            co_await g.invoke(metodo(8u, 44u), 0x002660E4u);
        }
        li(c, v0, g.read32(m + 52u));
        g.cycles(3);
        co_await g.invoke(kEstado, 0x002660F0u, g.read32(r[v0].w[0] + 28u));
        li(c, v1, 1u);
        g.cycles(3);
        if (r[v0].d[0] == r[v1].d[0]) {
            li(c, a0, g.read32(m + 52u));
            g.cycles(5);
            co_await g.invoke(metodo(768u, 176u), 0x00266110u);
        }
        li(c, a0, g.read32(m + 60u));
        g.cycles(5);
        co_await g.invoke(metodo(8u, 128u), 0x00266124u);
        g.cycles(2);
        if (r[v0].d[0] != 0) {
            li(c, a0, g.read32(m + 60u));
            g.cycles(5);
            co_await g.invoke(metodo(8u, 44u), 0x00266140u);
        }
        g.cycles(2);
        co_await g.invoke(fn::set_104_to_4_then_method_152_0025A0A0, 0x00266148u, g.read32(m + 56u));

        p = base;
        g.cycles(2);
        for (i = 0;; ++i) {
            r[a2].d[0] = 0;
            r[a1].d[0] = self;
            li(c, a0, 0xFFFFFFFFu);
            g.cycles(4);
            while (FUN_00265540_cuenta(g, a2, a1, v1, a0)) co_await g.loop(0x00266160u);
            if (!FUN_00265540_quedan(g, i, a2, v1)) break;
            f = g.read32(p + 76u);
            li(c, v0, g.read32(f + 4u));
            g.cycles(4);
            co_await g.invoke(kEstado, 0x00266F6Cu, g.read32(r[v0].w[0] + 256u));
            li(c, v1, 1u);
            g.cycles(3);
            if (r[v0].d[0] == r[v1].d[0]) {
                li(c, a0, g.read32(f + 4u));
                li(c, a1, g.read32(f + 172u));
                g.cycles(5);
                co_await g.invoke(metodo(276u, 24u), 0x00266F8Cu);
                g.cycles(1);
            }
            li(c, v0, g.read32(f + 12u));
            g.cycles(3);
            co_await g.invoke(kEstado, 0x00266F9Cu, g.read32(r[v0].w[0] + 256u));
            li(c, v1, 1u);
            g.cycles(3);
            if (r[v0].d[0] == r[v1].d[0]) {
                li(c, a0, g.read32(f + 12u));
                li(c, a1, g.read32(f + 172u));
                g.cycles(5);
                co_await g.invoke(metodo(276u, 24u), 0x00266FBCu);
                g.cycles(1);
            }
            q = f;
            g.cycles(2);
            for (k = 0;;) {
                li(c, v0, g.read32(q + 16u));
                g.cycles(3);
                co_await g.invoke(kEstado, 0x00266FD4u, g.read32(r[v0].w[0] + 256u));
                li(c, v1, 1u);
                g.cycles(3);
                if (r[v0].d[0] == r[v1].d[0]) {
                    li(c, a0, g.read32(q + 16u));
                    li(c, a1, g.read32(f + 172u));
                    g.cycles(5);
                    co_await g.invoke(metodo(276u, 24u), 0x0026702Cu);
                    g.cycles(2);
                    co_await g.loop(0x00266FE0u);
                }
                ++k;
                r[v0].d[0] = k < 13 ? 1u : 0u;
                q += 4u;
                g.cycles(4);
                if (k >= 13) break;
                co_await g.loop(0x00266FC8u);
            }
            g.cycles(2);
            co_await g.invoke(kEstado, 0x00266FF8u, g.read32(f + 352u));
            li(c, v1, 1u);
            g.cycles(3);
            if (r[v0].d[0] == r[v1].d[0]) {
                li(c, a0, g.read32(f + 352u));
                r[a1].d[0] = 0;
                g.cycles(5);
                co_await g.invoke(metodo(16u, 112u), 0x0026704Cu);
                g.cycles(2);
                co_await g.loop(0x00267008u);
            } else {
                g.cycles(1);
            }
            p += 4u;
            g.cycles(3);
            co_await g.loop(0x00266150u);
        }
        avanza();
        g.cycles(4);
        co_await g.loop(kFinal);
        break;
    }

    case 1001: {  // avanza cuando todos los objetos contestan distinto de cero
        m = g.read32(base + 100u);
        li(c, a0, g.read32(m + 24u));
        g.cycles(6);
        co_await g.invoke(metodo(276u, 28u), 0x002661B0u);
        g.cycles(2);
        if (r[v0].d[0] == 0) {
            r[v1].d[0] = 0;
            g.cycles(1);
        } else {
            static constexpr struct { std::uint32_t miembro, tabla, funcion, back; } kPartes[] = {
                {28u, 276u, 28u, 0x0026707Cu}, {32u, 276u, 28u, 0x002670A0u}, {36u, 276u, 28u, 0x002670C4u},
                {116u, 276u, 28u, 0x002670ECu}, {12u, 56u, 124u, 0x00267110u}};
            r[v1].d[0] = 1;
            todos = true;
            for (const auto &x : kPartes) {
                if (x.miembro == 116u) {  // este pasa por [+116][0]
                    li(c, v0, g.read32(m + 116u));
                    li(c, a0, g.read32(r[v0].w[0]));
                    g.cycles(1);
                } else {
                    li(c, a0, g.read32(m + x.miembro));
                }
                g.cycles(5);
                co_await g.invoke(metodo(x.tabla, x.funcion), x.back);
                g.cycles(2);
                if (r[v0].d[0] == 0) {
                    todos = false;
                    break;
                }
            }
            g.cycles(2);
            r[v1].d[0] = todos ? 1u : 0u;
            co_await g.loop(0x002661BCu);
        }
        g.cycles(2);
        if (r[v1].d[0] == 0) break;
        g.cycles(2);
        co_await g.invoke(fn::all_ready_00268710, 0x002661CCu, g.read32(base + 104u));
        g.cycles(2);
        if (r[v0].d[0] == 0) break;
        todos = true;
        p = base;
        g.cycles(3);
        for (i = 0;; ++i) {
            r[a2].d[0] = 0;
            r[a1].d[0] = self;
            li(c, a0, 0xFFFFFFFFu);
            g.cycles(4);
            while (FUN_00265540_cuenta(g, a2, a1, v1, a0)) co_await g.loop(0x002661F0u);
            if (!FUN_00265540_quedan(g, i, a2, v1)) break;
            f = g.read32(p + 76u);
            li(c, a0, g.read32(f + 4u));
            g.cycles(6);
            co_await g.invoke(metodo(276u, 28u), 0x00267154u);
            g.cycles(2);
            if (r[v0].d[0] == 0) {
                r[v1].d[0] = 0;
                g.cycles(1);
            } else {
                li(c, a0, g.read32(f + 12u));
                g.cycles(5);
                co_await g.invoke(metodo(276u, 28u), 0x0026718Cu);
                g.cycles(2);
                if (r[v0].d[0] != 0) {
                    q = f;
                    g.cycles(2);
                    for (k = 0;;) {
                        li(c, a0, g.read32(q + 16u));
                        g.cycles(5);
                        co_await g.invoke(metodo(276u, 28u), 0x002671BCu);
                        g.cycles(2);
                        if (r[v0].d[0] == 0) break;
                        ++k;
                        r[v0].d[0] = k < 13 ? 1u : 0u;
                        q += 4u;
                        g.cycles(4);
                        if (k >= 13) break;
                        co_await g.loop(0x002671A8u);
                    }
                    if (k >= 13) {
                        li(c, a0, g.read32(f + 352u));
                        g.cycles(5);
                        co_await g.invoke(metodo(16u, 24u), 0x002671F4u);
                        g.cycles(2);
                    }
                }
                g.cycles(2);
                r[v1].d[0] = r[v0].d[0] != 0 ? 1u : 0u;
                co_await g.loop(0x00267160u);
            }
            g.cycles(2);
            if (r[v1].d[0] == 0) {
                todos = false;
                g.cycles(1);
                break;
            }
            p += 4u;
            g.cycles(3);
            co_await g.loop(0x002661E0u);
        }
        g.cycles(2);
        if (todos) {
            li(c, a0, g.read32(base + 280u));
            g.cycles(3);
            if (r[a0].d[0] != 0) {
                g.cycles(4);
                co_await g.invoke(metodo(388u, 12u), 0x00267238u);
            }
            avanza();
            g.cycles(4);
        }
        co_await g.loop(kFinal);
        break;
    }

    case 1002:
        li(c, v0, g.read32(base + 280u));
        g.cycles(3);
        if (r[v0].d[0] != 0) {
            li(c, a0, g.read32(r[v0].w[0] + 76u));
            g.cycles(5);
            co_await g.invoke(metodo(16u, 24u), 0x00266248u);
            g.cycles(2);
            if (r[v0].d[0] == 0) break;
        }
        // +334 = -1 si el byte +336 no es cero; si no, la media palabra [0x0046F018 + [+338] * 2]
        r[v0].d[0] = g.read8(base + 336u);
        g.cycles(3);
        if (r[v0].d[0] != 0) {
            li(c, v0, 0xFFFFFFFFu);
            g.write16(base + 334u, 0xFFFFu);
            g.cycles(3);
        } else {
            li(c, v1, u32(i16(g.read16(base + 338u))) << 1);
            r[v0].sd[0] = i16(g.read16(0x0046F018u + r[v1].w[0]));
            g.write16(base + 334u, r[v0].w[0]);
            g.cycles(7);
        }
        g.cycles(2);
        co_await g.invoke(fn::mode_screen_release_00267CB0, 0x00267284u, self);
        g.cycles(2);
        co_await g.invoke(fn::call_136980_if_set_then_136cf0_00136940, 0x0026728Cu, self);
        g.cycles(2);
        co_await g.loop(kFinal);
        break;

    default:  // otro estado: solo la parte final
        g.cycles(3);
        break;
    }

    r[v1].d[0] = g.read8(base + 248u);
    g.cycles(3);
    if (r[v1].d[0] == 0) {
        g.cycles(10);
        co_return r[v0].d[0];
    }
    p = base;
    g.cycles(2);
    for (i = 0;; ++i) {
        r[a1].d[0] = 0;
        r[a0].d[0] = self;
        li(c, v1, 0xFFFFFFFFu);
        g.cycles(3);
        while (FUN_00265540_cuenta(g, a1, a0, v0, v1)) co_await g.loop(0x00266270u);
        if (!FUN_00265540_quedan(g, i, a1, v0)) break;
        f12_paso();
        g.cycles(4);
        co_await g.invoke(fn::menu_mode_select_update_pad_animation_0026BC90, 0x002672B8u, g.read32(p + 76u));
        p += 4u;
        g.cycles(3);
        co_await g.loop(0x00266264u);
    }
    f12_paso();
    g.cycles(4);
    co_await g.invoke(fn::menu_camera_rig_update_from_pad_0026E6D0, 0x002672D8u, g.read32(base + 100u));
    f12_paso();
    g.cycles(4);
    co_await g.invoke(fn::menu_mode_panels_handle_input_text_00268820, 0x002672E8u, g.read32(base + 104u));
    g.cycles(10);
    co_return r[v0].d[0];
}

// --- menu_mode_select_run_state_machine_0018CBD0: ayudantes ---

// f0 = v0 convertido a float; si v0 es negativo (64 bits) convierte la mitad de sus 32 bits bajos, con el bit 0 repuesto, y la duplica.
void FUN_0018CBD0_f0_de_v0(Guest &g) {
    Cpu &c = *g.c;
    auto &r = c.r;
    if (r[v0].sd[0] >= 0) {
        c.f[0] = fp::cvt_s_w(r[v0].w[0]);
        g.cycles(3);
        return;
    }
    li(c, v1, r[v0].w[0] >> 1);
    r[v0].d[0] = r[v0].d[0] & 1ull;
    r[v1].d[0] = r[v1].d[0] | r[v0].d[0];
    c.f[0] = fp::cvt_s_w(r[v1].w[0]);
    c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[0]);
    g.cycles(7);
}

// Objeto de 124 bytes en v0: tablas en +0 y +100 y ceros. Los ciclos los cuenta quien llama.
void FUN_0018CBD0_arma_124(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t obj = c.r[v0].w[0];
    g.write32(obj, dato::tv_caja_ventana_derivada);
    li(c, v1, dato::tv_ventana_dialogo);
    g.write32(obj + 100u, dato::tv_ventana_dialogo);
    for (const std::uint32_t off : {4u, 8u, 12u, 16u, 24u, 28u, 32u, 36u}) g.write32(obj + off, 0u);
    g.write8(obj + 40u, 0u);
    for (const std::uint32_t off : {76u, 80u, 84u, 88u}) g.write32(obj + off, 0u);
}

// Argumentos de call_0014cfd0_0014cd50_0014CFD0 para la textura de base + textura; entrada es el desplazamiento en la tabla del archivo.
void FUN_0018CBD0_argumentos(Guest &g, std::uint32_t base, std::uint32_t textura, std::uint32_t entrada) {
    Cpu &c = *g.c;
    auto &r = c.r;
    li(c, a3, 0xFFFFFFFFu);
    li(c, v1, g.read32(base + 68u));
    r[t0].d[0] = 0;
    li(c, a0, g.read32(base + textura));
    li(c, v0, g.read32(r[v1].w[0] + 1400u));
    li(c, a2, g.read32(r[v1].w[0] + 1264u));
    li(c, v0, g.read32(r[v0].w[0] + 100u));
    li(c, v0, g.read32(r[v0].w[0] + 4u));
    li(c, v1, g.read32(r[v0].w[0] + 20u));
    li(c, v0, g.read32(r[v0].w[0] + 24u));
    li(c, v1, g.read32(r[v1].w[0] + entrada));
    li(c, a1, r[v0].w[0] + r[v1].w[0]);
    g.cycles(14);
}

// Pone la textura en +160 del objeto y sus medias palabras +52 y +54, en float, en +180 y +184.
void FUN_0018CBD0_medidas(Guest &g, std::uint32_t base, std::uint32_t textura, std::uint32_t objeto) {
    Cpu &c = *g.c;
    auto &r = c.r;
    li(c, v1, g.read32(base + textura));
    li(c, v0, g.read32(base + objeto));
    g.write32(r[v0].w[0] + 160u, r[v1].w[0]);
    li(c, v0, g.read32(base + textura));
    r[v0].d[0] = g.read16(r[v0].w[0] + 52u);
    g.cycles(7);
    FUN_0018CBD0_f0_de_v0(g);
    li(c, v0, g.read32(base + objeto));
    g.write32(r[v0].w[0] + 180u, c.f[0]);
    li(c, v0, g.read32(base + textura));
    r[v0].d[0] = g.read16(r[v0].w[0] + 54u);
    g.cycles(6);
    FUN_0018CBD0_f0_de_v0(g);
    li(c, v0, g.read32(base + objeto));
    g.write32(r[v0].w[0] + 184u, c.f[0]);
    g.cycles(4);
}

// +460 += 0x3E4CCCCD * [0x00511710]; f0 queda en 10.0. Devuelve true si el resultado paso de 10.0.
bool FUN_0018CBD0_suma_460(Guest &g, std::uint32_t base) {
    Cpu &c = *g.c;
    li(c, v0, 0x00510000u);
    const std::uint32_t previo = g.read32(base + 460u);
    li(c, a0, f32(0.2f));
    const std::uint32_t paso = g.read32(dato::paso_tiempo_combate);
    li(c, v1, f32(10.0f));
    c.f[0] = f32(10.0f);
    c.facc = fp::ee::add(c.fcr31, 0u, previo);
    const std::uint32_t nuevo = fp::ee::madd(c.fcr31, c.facc, 0x3E4CCCCDu, paso);
    fpu_compare(c, fp::key(nuevo) <= fp::key(c.f[0]));
    g.cycles(15);
    g.write32(base + 460u, nuevo);
    return (c.fcr31 & kFpuCondition) == 0;
}

// f0 = f0 / 100.0 * 19.0
void FUN_0018CBD0_f0_por_19(Guest &g) {
    Cpu &c = *g.c;
    li(c, v1, f32(100.0f));
    li(c, v0, f32(19.0f));
    c.f[0] = fp::ee::div(c.fcr31, c.f[0], 0x42C80000u);
    c.f[0] = fp::ee::mul(c.fcr31, 0x41980000u, c.f[0]);
}

// Estado 100, un +388 que dio la vuelta: +388 = valor y pos = +64 + delta. Devuelve true si pos es negativo; en
// ese caso ya le sumo la cantidad (media palabra [+68] + 1424).
bool FUN_0018CBD0_posicion(Guest &g, std::uint32_t base, Reg objeto, Reg pos, std::uint32_t valor, std::uint32_t delta) {
    Cpu &c = *g.c;
    auto &r = c.r;
    g.write32(r[objeto].w[0] + 388u, valor);
    li(c, v0, g.read32(base + 64u));
    li(c, pos, r[v0].w[0] + delta);
    g.cycles(5);
    if (r[pos].sd[0] >= 0) {
        g.cycles(1);
        return false;
    }
    li(c, v0, g.read32(base + 68u));
    r[v0].d[0] = g.read16(r[v0].w[0] + 1424u);
    g.cycles(4);
    li(c, pos, r[pos].w[0] + r[v0].w[0]);
    return true;
}

// Estado 100: baja pos si llego a la cantidad y pone en +160 del objeto [objeto + 316] la textura que le toca.
void FUN_0018CBD0_textura(Guest &g, std::uint32_t base, Reg objeto, Reg pos) {
    Cpu &c = *g.c;
    auto &r = c.r;
    li(c, a0, g.read32(base + 68u));
    r[v1].d[0] = g.read16(r[a0].w[0] + 1424u);
    r[v0].d[0] = r[pos].sd[0] < r[v1].sd[0] ? 1u : 0u;
    g.cycles(5);
    if (r[v0].d[0] == 0) {
        li(c, pos, r[pos].w[0] - r[v1].w[0]);
        g.cycles(1);
    }
    r[v0].d[0] = r[pos].d[0] & 65535ull;
    li(c, v1, r[v0].w[0] << 1);
    li(c, v1, r[a0].w[0] + r[v1].w[0]);
    li(c, v0, g.read32(r[objeto].w[0] + 316u));
    r[v1].sd[0] = i16(g.read16(r[v1].w[0] + 1428u));
    li(c, v1, r[v1].w[0] << 2);
    li(c, v1, base + r[v1].w[0]);
    li(c, v1, g.read32(r[v1].w[0] + 116u));
    g.cycles(10);
    g.write32(r[v0].w[0] + 160u, r[v1].w[0]);
}

// menu_mode_select_run_state_machine_0018CBD0: maquina de estados; el estado es la media palabra de a0 + 0. Estados: 0, 1, 2, 3, 4, 10, 11, 20, 21,
// 30, 31, 32, 40, 41, 100, 150, 151, 200, 201, 1000, 1001 y 2000 (no hace nada). Los estados 0, 1, 2, 3, 1000 y 1001 no llaman a menu_mode_select_animate_sprites_0018E790.
Task menu_mode_select_run_state_machine_0018CBD0(Guest &g) {
    Cpu &c = *g.c;
    auto &r = c.r;
    constexpr std::uint32_t kNew = 0x00100590u;       // operator_new_00100590
    constexpr std::uint32_t kNewArray = 0x00100480u;  // operator_new_array_00100480
    constexpr std::uint32_t kTextura = 0x0014D5C0u;   // texture_construct_0014D5C0 (64 bytes)
    constexpr std::uint32_t kSprite = 0x0014C240u;    // sprite_construct_0014C240 (384 bytes)
    constexpr std::uint32_t kAplica = 0x0018E790u;    // menu_mode_select_animate_sprites_0018E790
    constexpr std::uint32_t kPaso = dato::paso_tiempo_combate;      // decimal que va en f12 y fija el tamano de los cambios de +104, +460 y +504
    constexpr std::uint32_t kBits = dato::tabla_mascara_por_indice;      // 24 palabras: mascara de cada indice

    // Objetos de 384 bytes: desplazamiento del primero, cuantos hay, retorno de la llamada y etiqueta del lazo.
    struct Grupo { std::uint32_t off; std::int64_t n; std::uint32_t back, lazo; };

    const std::uint64_t self = r[a0].d[0];
    const std::uint32_t base = u32(self);
    std::uint64_t obj = 0;
    std::uint32_t m = 0, p = 0, q = 0, entrada = 0, fp1 = 0;
    std::int64_t i = 0;
    bool todos = false;

    // [[objeto + tabla] + funcion]
    const auto metodo_de = [&](std::uint32_t objeto, std::uint32_t tabla, std::uint32_t funcion) {
        return g.read32(g.read32(objeto + tabla) + funcion);
    };
    const auto metodo = [&](std::uint32_t tabla, std::uint32_t funcion) {  // lo mismo con el objeto de a0
        return metodo_de(r[a0].w[0], tabla, funcion);
    };
    const auto avanza = [&](Reg x) {  // estado + 1
        r[x].d[0] = g.read16(base);
        li(c, x, r[x].w[0] + 1u);
        g.write16(base, r[x].w[0]);
    };
    const auto pone = [&](std::uint32_t estado) {
        li(c, v0, estado);
        g.write16(base, estado);
    };
    const auto f12_paso = [&] {
        li(c, v0, 0x00510000u);
        c.f[12] = g.read32(kPaso);
    };
    const auto es_menor = [&](Reg x, std::int64_t valor, std::int64_t limite) {
        r[x].d[0] = valor < limite ? 1u : 0u;
        return valor < limite;
    };

    // Cadena de comparaciones del original: cada una deja su constante en el registro indicado.
    li(c, a1, 2000u);
    r[v1].d[0] = g.read16(base);
    g.cycles(15);
    if (r[v1].d[0] == r[a1].d[0]) {
        g.cycles(12);
        co_return r[v0].d[0];
    }
    {
        static constexpr struct { std::uint32_t estado; Reg reg; } kCadena[] = {
            {1001u, a1}, {1000u, a1}, {201u, a1}, {200u, a1}, {151u, a1}, {150u, a1}, {100u, a1},
            {41u, a1},   {40u, a1},   {32u, a1},  {31u, a1},  {30u, a1},  {21u, a1},  {20u, a1},
            {11u, a1},   {10u, a1},   {4u, a1},   {3u, a0},   {2u, a0},   {1u, a0},
        };
        for (const auto &x : kCadena) {
            li(c, x.reg, x.estado);
            g.cycles(3);
            if (r[v1].d[0] == r[x.reg].d[0]) break;
        }
    }

    switch (r[v1].w[0]) {
    case 0: {  // crea texturas y objetos de 384 bytes: +96 a +112, +424 a +444, +452, +456 y +464 a +476
        g.cycles(2);
        li(c, v0, g.read32(base + 60u));
        g.cycles(3);
        if (r[v0].d[0] == 0) {
            c.f[0] = g.read32(r[gp].w[0] - 32504u);
            g.cycles(3);
        } else {
            c.f[0] = g.read32(r[gp].w[0] - 32500u);
            g.cycles(2);
        }
        g.write32(base + 80u, c.f[0]);
        c.f[0] = g.read32(r[gp].w[0] - 32496u);
        g.write32(base + 84u, c.f[0]);
        c.f[0] = g.read32(r[gp].w[0] - 32492u);
        g.write32(base + 88u, c.f[0]);
        g.cycles(6);
        {
            static constexpr struct {
                std::uint32_t textura, objeto, entrada, pide, arma, carga, pide2, arma2, inicia;
            } kPares[] = {
                {96u, 100u, 28u, 0x0018CD44u, 0x0018CD54u, 0x0018CD8Cu, 0x0018CD94u, 0x0018CDA8u, 0x0018CDC0u},
                {108u, 112u, 32u, 0x0018CE54u, 0x0018CE64u, 0x0018CE9Cu, 0x0018CEA4u, 0x0018CEB8u, 0x0018CED0u},
            };
            for (const auto &x : kPares) {
                co_await g.invoke(kNew, x.pide, 64u);
                g.cycles(2);
                obj = r[v0].d[0];
                if (obj != 0) {
                    g.cycles(2);
                    co_await g.invoke(kTextura, x.arma, obj);
                }
                g.write32(base + x.textura, u32(obj));
                FUN_0018CBD0_argumentos(g, base, x.textura, x.entrada);
                co_await g.invoke(fn::call_0014cfd0_0014cd50_0014CFD0, x.carga);
                g.cycles(2);
                co_await g.invoke(kNew, x.pide2, 384u);
                g.cycles(2);
                obj = r[v0].d[0];
                if (obj != 0) {
                    g.cycles(3);
                    co_await g.invoke(kSprite, x.arma2, obj, 1u);
                }
                g.write32(base + x.objeto, u32(obj));
                li(c, a0, g.read32(base + x.objeto));
                g.cycles(6);
                co_await g.invoke(metodo(8u, 20u), x.inicia);
                FUN_0018CBD0_medidas(g, base, x.textura, x.objeto);
            }
        }
        // +424 y +432: la entrada sale de 0x004660B0, indice i + [+60] * 2.
        p = base;
        for (i = 0;;) {
            g.cycles(2);
            co_await g.invoke(kNew, 0x0018CF6Cu, 64u);
            g.cycles(2);
            obj = r[v0].d[0];
            if (obj != 0) {
                g.cycles(2);
                co_await g.invoke(kTextura, 0x0018CF7Cu, obj);
                g.cycles(1);
            }
            g.write32(p + 424u, u32(obj));
            li(c, a2, g.read32(base + 68u));
            li(c, v1, g.read32(base + 60u));
            li(c, a0, g.read32(p + 424u));
            li(c, a3, 0xFFFFFFFFu);
            r[t0].d[0] = 0;
            li(c, a1, g.read32(r[a2].w[0] + 1400u));
            li(c, v1, (u32(i) + (r[v1].w[0] << 1)) << 2);
            li(c, v0, g.read32(0x004660B0u + r[v1].w[0]));
            li(c, v1, g.read32(r[a1].w[0] + 100u));
            li(c, a2, g.read32(r[a2].w[0] + 1264u));
            li(c, a1, r[v0].w[0] << 2);
            li(c, v0, g.read32(r[v1].w[0] + 4u));
            li(c, v1, g.read32(r[v0].w[0] + 20u));
            li(c, v1, r[v1].w[0] + r[a1].w[0]);
            li(c, v0, g.read32(r[v0].w[0] + 24u));
            li(c, v1, g.read32(r[v1].w[0]));
            li(c, a1, r[v0].w[0] + r[v1].w[0]);
            g.cycles(24);
            co_await g.invoke(fn::call_0014cfd0_0014cd50_0014CFD0, 0x0018CFE0u);
            g.cycles(2);
            co_await g.invoke(kNew, 0x0018CFE8u, 384u);
            g.cycles(2);
            obj = r[v0].d[0];
            if (obj != 0) {
                g.cycles(3);
                co_await g.invoke(kSprite, 0x0018CFFCu, obj, 1u);
                g.cycles(1);
            }
            g.write32(p + 432u, u32(obj));
            m = g.read32(p + 432u);
            g.cycles(6);
            co_await g.invoke(metodo_de(m, 8u, 20u), 0x0018D018u, m);
            li(c, v0, g.read32(p + 424u));
            g.write32(m + 160u, r[v0].w[0]);
            li(c, v0, g.read32(p + 424u));
            r[v0].d[0] = g.read16(r[v0].w[0] + 52u);
            g.cycles(6);
            FUN_0018CBD0_f0_de_v0(g);
            g.write32(m + 180u, c.f[0]);
            li(c, v0, g.read32(p + 424u));
            r[v0].d[0] = g.read16(r[v0].w[0] + 54u);
            g.cycles(5);
            FUN_0018CBD0_f0_de_v0(g);
            ++i;
            p += 4u;
            g.cycles(5);
            g.write32(m + 184u, c.f[0]);
            if (!es_menor(v0, i, 2)) break;
            co_await g.loop(0x0018CF64u);
        }
        g.cycles(2);
        co_await g.invoke(kNew, 0x0018D0B0u, 124u);
        g.cycles(2);
        if (r[v0].d[0] != 0) {
            li(c, a0, dato::tv_caja_ventana_derivada);
            FUN_0018CBD0_arma_124(g);
            g.cycles(20);
            co_await g.loop(0x0018D0B8u);
        }
        g.write32(base + 444u, r[v0].w[0]);
        li(c, a0, g.read32(base + 444u));
        g.cycles(6);
        co_await g.invoke(metodo(0u, 8u), 0x0018D0D0u);
        // +464 y +472: la entrada sale de una tabla si el indice [[+68] + 1428 + (media +64) * 2] es de 24 o mas, si su
        // palabra de 0x00465A40 es 0 o si comparte bits con [+68] + 1380; si no, es fija.
        g.cycles(4);
        p = base;
        q = 0x004660C0u;
        for (i = 0;;) {
            g.cycles(2);
            co_await g.invoke(kNew, 0x0018D0E8u, 64u);
            g.cycles(2);
            obj = r[v0].d[0];
            if (obj != 0) {
                g.cycles(2);
                co_await g.invoke(kTextura, 0x0018E214u, obj);
                g.cycles(2);
                co_await g.loop(0x0018D0F0u);
            }
            g.cycles(2);
            g.write32(p + 464u, u32(obj));
            r[v1].d[0] = g.read16(base + 64u);
            li(c, v0, g.read32(base + 68u));
            li(c, v1, r[v1].w[0] << 1);
            li(c, v1, r[v0].w[0] + r[v1].w[0]);
            r[a1].sd[0] = i16(g.read16(r[v1].w[0] + 1428u));
            g.cycles(8);
            if (r[a1].sd[0] >= 24) {
                g.cycles(2);
                r[v1].d[0] = 1u;
                co_await g.loop(i == 0 ? 0x0018D158u : 0x0018D220u);
            } else {
                li(c, v1, kBits + (r[a1].w[0] << 2));
                li(c, a0, g.read32(r[v1].w[0]));
                g.cycles(7);
                if (r[a0].d[0] == 0) {
                    g.cycles(2);
                    r[v1].d[0] = 1u;
                    co_await g.loop(i == 0 ? 0x0018D158u : 0x0018D220u);
                } else {
                    li(c, v1, g.read32(r[v0].w[0] + 1380u));
                    r[v1].d[0] = (r[v1].d[0] & r[a0].d[0]) != 0 ? 1u : 0u;
                    g.cycles(6);
                }
            }
            g.cycles(2);
            if (r[v1].d[0] != 0) {
                li(c, a2, g.read32(r[v0].w[0] + 8u));
                li(c, v1, (i == 0 ? 0x00465FE0u : 0x00465F70u) + (r[a1].w[0] << 2));
                li(c, a1, g.read32(r[v1].w[0]));
                li(c, a0, g.read32(r[a2].w[0] + 20u));
                li(c, a1, r[a1].w[0] << 2);
                li(c, v1, g.read32(r[a2].w[0] + 24u));
                li(c, a0, r[a0].w[0] + r[a1].w[0]);
                li(c, a0, g.read32(r[a0].w[0]));
                g.cycles(15);
            } else {
                li(c, v1, g.read32(r[v0].w[0] + 8u));
                li(c, a0, g.read32(r[v1].w[0] + 20u));
                li(c, v1, g.read32(r[v1].w[0] + 24u));
                li(c, a0, g.read32(r[a0].w[0] + (i == 0 ? 216u : 116u)));
                g.cycles(6);
            }
            li(c, a1, r[v1].w[0] + r[a0].w[0]);
            if (i == 0) g.cycles(2);
            li(c, a2, g.read32(r[v0].w[0] + 1264u));
            li(c, a0, g.read32(p + 464u));
            li(c, a3, 0xFFFFFFFFu);
            r[t0].d[0] = 0;
            g.cycles(5);
            co_await g.invoke(fn::texture_setup_from_tim_header_0014CD50, 0x0018D294u);
            g.cycles(2);
            co_await g.invoke(kNew, 0x0018D29Cu, 384u);
            g.cycles(2);
            obj = r[v0].d[0];
            if (obj != 0) {
                g.cycles(3);
                co_await g.invoke(kSprite, 0x0018D2B0u, obj, 1u);
            }
            g.write32(p + 472u, u32(obj));
            m = g.read32(p + 472u);
            g.cycles(6);
            co_await g.invoke(metodo_de(m, 8u, 20u), 0x0018D2C8u, m);
            fp1 = g.read32(q);
            li(c, v1, g.read32(p + 464u));
            c.f[0] = g.read32(q + 4u);
            fp1 = fp::ee::sub(c.fcr31, fp1, 0x3F800000u);
            g.write32(m + 160u, r[v1].w[0]);
            c.f[0] = fp::ee::sub(c.fcr31, c.f[0], 0x3F800000u);
            g.write32(m + 180u, fp1);
            g.write32(m + 184u, c.f[0]);
            ++i;
            p += 4u;
            q += 8u;
            g.cycles(15);
            if (!es_menor(v0, i, 2)) break;
            co_await g.loop(0x0018D0E0u);
        }
        g.cycles(2);
        co_await g.invoke(kNew, 0x0018D30Cu, 64u);
        g.cycles(2);
        obj = r[v0].d[0];
        if (obj != 0) {
            g.cycles(2);
            co_await g.invoke(kTextura, 0x0018D31Cu, obj);
        }
        g.write32(base + 452u, u32(obj));
        li(c, v0, g.read32(0x00466050u));
        li(c, a3, 0xFFFFFFFFu);
        li(c, v1, g.read32(base + 68u));
        r[t0].d[0] = 0;
        li(c, a0, g.read32(base + 452u));
        li(c, a1, r[v0].w[0] << 2);
        li(c, v0, g.read32(r[v1].w[0] + 8u));
        li(c, a2, g.read32(r[v1].w[0] + 1264u));
        li(c, v1, g.read32(r[v0].w[0] + 20u));
        li(c, v1, r[v1].w[0] + r[a1].w[0]);
        li(c, v0, g.read32(r[v0].w[0] + 24u));
        li(c, v1, g.read32(r[v1].w[0]));
        li(c, a1, r[v0].w[0] + r[v1].w[0]);
        g.cycles(16);
        co_await g.invoke(fn::texture_setup_from_tim_header_0014CD50, 0x0018D35Cu);
        g.cycles(2);
        co_await g.invoke(kNew, 0x0018D364u, 384u);
        g.cycles(2);
        obj = r[v0].d[0];
        if (obj != 0) {
            g.cycles(3);
            co_await g.invoke(kSprite, 0x0018D378u, obj, 1u);
        }
        g.write32(base + 456u, u32(obj));
        li(c, a0, g.read32(base + 456u));
        g.cycles(6);
        co_await g.invoke(metodo(8u, 20u), 0x0018D390u);
        li(c, a3, g.read32(base + 456u));
        li(c, a1, f32(223.0f));
        li(c, a2, g.read32(base + 452u));
        li(c, a0, f32(127.0f));
        g.write32(r[a3].w[0] + 160u, r[a2].w[0]);
        g.write32(r[a3].w[0] + 180u, f32(223.0f));
        g.write32(r[a3].w[0] + 184u, f32(127.0f));
        g.write32(base + 460u, f32(10.0f));
        g.write32(base + 480u, 0u);
        g.write32(base + 104u, 0u);
        g.write32(base + 440u, 0u);
        avanza(v1);
        g.cycles(16);
        break;
    }
    case 1: {  // 25 texturas en +116 y su memoria en +216
        p = base;
        g.cycles(6);
        for (i = 0;;) {
            const std::uint32_t lugar = u32(i) << 2;
            li(c, a0, g.read32(base + 68u));
            g.cycles(3);
            if (!es_menor(v0, i, 24)) {
                g.cycles(2);
                r[v0].d[0] = 1u;
            } else {
                li(c, v1, g.read32(kBits + lugar));
                g.cycles(3);
                if (r[v1].d[0] == 0) {
                    g.cycles(2);
                    r[v0].d[0] = 1u;
                    co_await g.loop(0x0018D430u);
                } else {
                    li(c, v0, g.read32(r[a0].w[0] + 1380u));
                    r[v0].d[0] = (r[v0].d[0] & r[v1].d[0]) != 0 ? 1u : 0u;
                    g.cycles(6);
                }
            }
            g.cycles(2);
            if (r[v0].d[0] != 0) {
                li(c, a1, g.read32(r[a0].w[0] + 8u));
                li(c, v0, g.read32(0x00465F00u + lugar));
                li(c, v1, g.read32(r[a1].w[0] + 20u));
                li(c, a0, r[v0].w[0] << 2);
                li(c, v0, g.read32(r[a1].w[0] + 24u));
                li(c, v1, r[v1].w[0] + r[a0].w[0]);
                li(c, v1, g.read32(r[v1].w[0]));
                g.cycles(9);
            } else {
                li(c, v0, g.read32(r[a0].w[0] + 8u));
                li(c, v1, g.read32(r[v0].w[0] + 20u));
                li(c, v0, g.read32(r[v0].w[0] + 24u));
                li(c, v1, g.read32(r[v1].w[0] + 384u));
                g.cycles(6);
            }
            entrada = r[v0].w[0] + r[v1].w[0];
            g.cycles(2);
            co_await g.invoke(kNew, 0x0018D480u, 64u);
            g.cycles(2);
            obj = r[v0].d[0];
            if (obj != 0) {
                g.cycles(2);
                co_await g.invoke(kTextura, 0x0018D490u, obj);
            }
            g.write32(p + 116u, u32(obj));
            li(c, v0, g.read32(base + 68u));
            g.cycles(8);
            co_await g.invoke(fn::texture_setup_from_tim_header_0014CD50, 0x0018D4B0u, g.read32(p + 116u), entrada, g.read32(r[v0].w[0] + 1264u), -1, 0u);
            g.cycles(2);
            co_await g.invoke(kNewArray, 0x0018D4B8u, g.read32(entrada + 20u));
            g.write32(p + 216u, r[v0].w[0]);
            g.cycles(4);
            co_await g.invoke(fn::gray_palette_0019C5E0, 0x0018D4C8u, g.read32(p + 216u), entrada);
            r[a0].d[0] = g.read16(base + 64u);
            li(c, v1, g.read32(base + 68u));
            li(c, a0, r[a0].w[0] << 1);
            li(c, v1, r[v1].w[0] + r[a0].w[0]);
            r[v1].sd[0] = i16(g.read16(r[v1].w[0] + 1428u));
            g.cycles(7);
            if (i != r[v1].sd[0]) {
                li(c, a1, g.read32(p + 216u));
                li(c, a0, g.read32(p + 116u));
                g.cycles(3);
                co_await g.invoke(fn::call_0014cc40_0014d3d0_0014CC40, 0x0018E254u);
                g.cycles(2);
                co_await g.loop(0x0018D4E8u);
            } else {
                g.cycles(1);
            }
            ++i;
            p += 4u;
            g.cycles(6);
            if (!es_menor(v1, i, 25)) break;
            co_await g.loop(0x0018D3E8u);
        }
        avanza(v1);
        g.cycles(4);
        break;
    }
    case 2: {  // 9 objetos de 384 bytes en +316; la textura sale de la lista [+68] + 1428 a partir de +64 - 4
        p = base;
        g.cycles(2);
        for (i = 0;;) {
            g.cycles(2);
            co_await g.invoke(kNew, 0x0018D520u, 384u);
            g.cycles(2);
            obj = r[v0].d[0];
            if (obj != 0) {
                g.cycles(3);
                co_await g.invoke(kSprite, 0x0018D534u, obj, 1u);
                g.cycles(1);
            }
            g.write32(p + 316u, u32(obj));
            m = g.read32(p + 316u);
            g.cycles(6);
            co_await g.invoke(metodo_de(m, 8u, 20u), 0x0018D550u, m);
            li(c, v1, g.read32(base + 64u) - 4u);
            li(c, a2, r[v1].w[0] + u32(i));
            g.cycles(5);
            if (r[a2].sd[0] < 0) {
                li(c, v1, g.read32(base + 68u));
                r[v1].d[0] = g.read16(r[v1].w[0] + 1424u);
                g.cycles(4);
                li(c, a2, r[a2].w[0] + r[v1].w[0]);
                co_await g.loop(0x0018D568u);
            } else {
                g.cycles(1);
            }
            li(c, a1, g.read32(base + 68u));
            r[a0].d[0] = g.read16(r[a1].w[0] + 1424u);
            g.cycles(5);
            if (!es_menor(v1, r[a2].sd[0], r[a0].sd[0])) {
                li(c, a2, r[a2].w[0] - r[a0].w[0]);
                g.cycles(1);
            }
            li(c, a1, r[a1].w[0] + ((r[a2].w[0] & 65535u) << 1));
            r[a1].sd[0] = i16(g.read16(r[a1].w[0] + 1428u));
            li(c, a0, f32(64.0f));
            c.f[0] = fp::cvt_s_w(u32(i));
            li(c, v1, g.read32(base + (r[a1].w[0] << 2) + 116u));
            c.f[0] = fp::ee::mul(c.fcr31, 0x3E800000u, c.f[0]);
            g.write32(m + 160u, r[v1].w[0]);
            g.write32(m + 172u, 0u);
            g.write32(m + 176u, 0u);
            g.write32(m + 180u, f32(64.0f));
            g.write32(m + 184u, f32(64.0f));
            g.write32(p + 388u, u32(i));
            g.write32(p + 352u, c.f[0]);
            ++i;
            p += 4u;
            g.cycles(25);
            if (!es_menor(v1, i, 9)) break;
            co_await g.loop(0x0018D518u);
        }
        avanza(v1);
        g.cycles(4);
        break;
    }
    case 3:
        avanza(v1);
        g.cycles(4);
        break;
    case 4: {  // funcion 40 de cada objeto y dos objetos de 124 bytes en +496 y +500
        g.cycles(2);
        co_await g.invoke(kAplica, 0x0018D60Cu);
        static constexpr Grupo kGrupos[] = {
            {100u, 1, 0x0018D620u, 0u},          {112u, 1, 0x0018D634u, 0u},          {316u, 9, 0x0018D650u, 0x0018D63Cu},
            {432u, 2, 0x0018D67Cu, 0x0018D668u}, {472u, 2, 0x0018D6A8u, 0x0018D694u}, {456u, 1, 0x0018D6CCu, 0u},
        };
        for (const auto &x : kGrupos) {
            p = base + x.off;
            if (x.n > 1) g.cycles(2);
            for (i = 0;;) {
                li(c, a0, g.read32(p));
                g.cycles(5);
                co_await g.invoke(metodo(8u, 40u), x.back);
                if (x.n == 1) break;
                ++i;
                p += 4u;
                g.cycles(4);
                if (!es_menor(v0, i, x.n)) break;
                co_await g.loop(x.lazo);
            }
        }
        li(c, v0, 0xFFFFFFFFu);
        g.write32(base + 484u, 0xFFFFFFFFu);
        g.write8(base + 488u, 0u);
        g.cycles(5);
        co_await g.invoke(kNew, 0x0018D6E0u, 124u);
        g.cycles(2);
        if (r[v0].d[0] != 0) {
            FUN_0018CBD0_arma_124(g);
            g.cycles(20);
            co_await g.loop(0x0018D6E8u);
        }
        g.write32(base + 496u, r[v0].w[0]);
        li(c, a0, g.read32(base + 496u));
        g.cycles(6);
        co_await g.invoke(metodo(0u, 8u), 0x0018D700u);
        g.cycles(2);
        co_await g.invoke(kNew, 0x0018D708u, 124u);
        g.cycles(2);
        if (r[v0].d[0] != 0) {
            li(c, a0, dato::tv_caja_ventana_derivada);
            FUN_0018CBD0_arma_124(g);
            g.cycles(19);
        }
        g.write32(base + 500u, r[v0].w[0]);
        li(c, a0, g.read32(base + 500u));
        g.cycles(6);
        co_await g.invoke(metodo(0u, 8u), 0x0018D774u);
        li(c, v1, 10u);
        g.write16(base, 10u);
        g.cycles(3);
        break;
    }
    case 10:  // arranca el objeto de +500 y sigue con el estado 11
        li(c, a0, g.read32(base + 500u));
        li(c, a1, g.read32(base + 60u));
        c.f[13] = f32(348.0f);
        li(c, v1, 0x004660D0u);
        li(c, v0, r[v1].w[0] + (r[a1].w[0] << 2));
        g.cycles(12);
        c.f[12] = g.read32(r[v0].w[0]);
        co_await g.invoke(metodo(0u, 16u), 0x0018D7B0u);
        li(c, a0, g.read32(base + 500u));
        li(c, a1, 2u);
        g.cycles(5);
        co_await g.invoke(metodo(0u, 28u), 0x0018D7C4u);
        li(c, a0, g.read32(base + 500u));
        li(c, a1, 0x004660A0u);
        li(c, v1, f32(348.0f));
        li(c, a2, g.read32(base + 60u));
        c.f[14] = f32(30.0f);
        c.f[13] = f32(348.0f);
        li(c, v0, r[a1].w[0] + (r[a2].w[0] << 2));
        g.cycles(14);
        c.f[12] = g.read32(r[v0].w[0]);
        co_await g.invoke(metodo(0u, 40u), 0x0018D7FCu);
        avanza(v0);
        g.cycles(3);
        [[fallthrough]];
    case 11:  // +80 sigue al objeto de +500; cuando termina crea +512 y +508 y pasa a 2000
        li(c, a0, g.read32(base + 500u));
        f12_paso();
        g.cycles(6);
        co_await g.invoke(metodo(0u, 20u), 0x0018D820u);
        li(c, a0, g.read32(base + 500u));
        g.cycles(5);
        co_await g.invoke(metodo(0u, 96u), 0x0018D834u);
        g.write32(base + 80u, c.f[0]);
        li(c, a0, g.read32(base + 500u));
        g.cycles(6);
        co_await g.invoke(metodo(0u, 136u), 0x0018D84Cu);
        g.cycles(2);
        if (r[v0].d[0] == 0) {
            g.cycles(2);
            co_await g.invoke(kNewArray, 0x0018D85Cu, 8u);
            g.write32(base + 512u, r[v0].w[0]);
            li(c, v1, g.read32(base + 68u));
            li(c, v0, g.read32(base + 512u));
            li(c, v1, g.read32(r[v1].w[0] + 8u));
            li(c, a1, g.read32(r[v1].w[0] + 20u));
            li(c, v1, g.read32(r[v1].w[0] + 24u));
            li(c, a1, g.read32(r[a1].w[0] + 440u));
            li(c, v1, r[v1].w[0] + r[a1].w[0]);
            g.write32(r[v0].w[0], r[v1].w[0]);
            g.cycles(11);
            co_await g.invoke(kNew, 0x0018D888u, 124u);
            g.cycles(2);
            obj = r[v0].d[0];
            if (obj != 0) {
                g.cycles(3);
                co_await g.invoke(fn::construct_003AE8C0, 0x0018D89Cu, obj, 1u);
            }
            g.write32(base + 508u, u32(obj));
            li(c, v0, g.read32(base + 68u));
            li(c, a2, g.read32(base + 512u));
            li(c, a1, g.read32(r[v0].w[0] + 1412u));
            li(c, a3, g.read32(r[v0].w[0] + 1264u));
            li(c, a0, g.read32(base + 508u));
            g.cycles(7);
            co_await g.invoke(fn::sprite_init_with_texture_block_003AE6D0, 0x0018D8B8u);
            g.cycles(2);
            co_await g.invoke(fn::call_137920_then_1373a0_003AE690, 0x0018D8C0u, g.read32(base + 508u));
            li(c, a3, g.read32(base + 60u));
            c.f[13] = f32(380.0f);
            li(c, a2, 0x004660A0u);
            li(c, v1, f32(96.0f));
            c.f[0] = f32(96.0f);
            li(c, a0, g.read32(base + 508u));
            li(c, a1, 0xFFFFFFFEu);
            li(c, v0, r[a2].w[0] + (r[a3].w[0] << 2));
            c.f[12] = fp::ee::add(c.fcr31, c.f[0], g.read32(r[v0].w[0]));
            g.cycles(14);
            co_await g.invoke(fn::dispatch_by_id_0025D860, 0x0018D8F8u);
            pone(2000u);
            g.cycles(2);
        }
        g.cycles(2);
        co_await g.invoke(kAplica, 0x0018D908u, self);
        g.cycles(2);
        break;
    case 20:  // arranca el objeto de +444 (0 a 100) y sigue con el estado 21
        m = g.read32(base + 444u);
        c.f[12] = 0u;
        c.f[13] = 0u;
        g.cycles(8);
        co_await g.invoke(metodo_de(m, 0u, 16u), 0x0018D930u, m);
        g.cycles(5);
        co_await g.invoke(metodo_de(m, 0u, 28u), 0x0018D944u, m, 2u);
        li(c, v1, f32(100.0f));
        li(c, v0, f32(20.0f));
        c.f[12] = f32(100.0f);
        c.f[14] = f32(20.0f);
        c.f[13] = 0u;
        g.cycles(9);
        co_await g.invoke(metodo_de(m, 0u, 40u), 0x0018D968u, m);
        g.write32(base + 460u, 0u);
        avanza(v0);
        g.cycles(4);
        [[fallthrough]];
    case 21: {  // +104 sube hasta 1.0; +440 sale del objeto de +444; al terminar pasa a 100
        li(c, a0, g.read32(base + 444u));
        f12_paso();
        g.cycles(6);
        co_await g.invoke(metodo(0u, 20u), 0x0018D990u);
        const std::uint32_t previo = g.read32(base + 104u);
        const std::uint32_t paso = g.read32(kPaso);
        c.f[0] = f32(1.0f);
        c.facc = fp::ee::add(c.fcr31, 0u, previo);
        fp1 = fp::ee::madd(c.fcr31, c.facc, 0x3E000000u, paso);
        fpu_compare(c, fp::key(fp1) <= fp::key(c.f[0]));
        li(c, v0, 0x00510000u);
        li(c, v1, f32(1.0f));
        g.cycles(14);
        g.write32(base + 104u, fp1);
        if ((c.fcr31 & kFpuCondition) == 0) {
            g.cycles(2);
            g.write32(base + 104u, c.f[0]);
            co_await g.loop(0x0018D9C8u);
        }
        li(c, a0, g.read32(base + 444u));
        g.cycles(5);
        co_await g.invoke(metodo(0u, 96u), 0x0018D9DCu);
        FUN_0018CBD0_f0_por_19(g);
        li(c, v0, f32(1.0f));
        li(c, v1, f32(19.0f));
        g.write32(base + 440u, c.f[0]);
        fp1 = g.read32(base + 104u);
        c.f[0] = f32(1.0f);
        fpu_compare(c, fp::key(c.f[0]) == fp::key(fp1));
        g.cycles(15);
        if ((c.fcr31 & kFpuCondition) != 0) {
            li(c, a0, g.read32(base + 444u));
            g.cycles(5);
            co_await g.invoke(metodo(0u, 136u), 0x0018E2DCu);
            g.cycles(2);
            if (r[v0].d[0] == 0) {
                li(c, v1, 1u);
                g.write8(base + 448u, 1u);
                g.write32(base + 484u, 0u);
                pone(100u);
                g.cycles(6);
            }
            co_await g.loop(0x0018DA18u);
        }
        if (FUN_0018CBD0_suma_460(g, base)) {
            g.write32(base + 460u, c.f[0]);
            g.cycles(1);
        }
        g.cycles(2);
        co_await g.invoke(kAplica, 0x0018DA60u, self);
        g.cycles(2);
        break;
    }
    case 30:  // arranca el objeto de +444 (100 a 0)
        m = g.read32(base + 444u);
        li(c, v0, f32(100.0f));
        c.f[12] = f32(100.0f);
        c.f[13] = 0u;
        g.cycles(8);
        co_await g.invoke(metodo_de(m, 0u, 16u), 0x0018DA88u, m);
        g.cycles(5);
        co_await g.invoke(metodo_de(m, 0u, 28u), 0x0018DA9Cu, m, 1u);
        li(c, v0, f32(15.0f));
        c.f[12] = 0u;
        c.f[13] = 0u;
        c.f[14] = f32(15.0f);
        g.cycles(8);
        co_await g.invoke(metodo_de(m, 0u, 40u), 0x0018DABCu, m);
        avanza(v1);
        g.cycles(4);
        break;
    case 31: {  // +104 baja hasta 0 si la media palabra +450 es 0; +440 sale del objeto de +444
        li(c, a0, g.read32(base + 444u));
        f12_paso();
        g.cycles(7);
        co_await g.invoke(metodo(0u, 20u), 0x0018DAE8u);
        bool listo = true;
        r[v0].d[0] = g.read16(base + 450u);
        g.cycles(3);
        if (r[v0].d[0] == 0) {
            li(c, v0, 0x00510000u);
            li(c, v1, f32(0.125f));
            const std::uint32_t previo = g.read32(base + 104u);
            const std::uint32_t paso = g.read32(kPaso);
            c.f[0] = 0u;
            c.facc = fp::ee::add(c.fcr31, c.f[0], previo);
            fp1 = fp::ee::msub(c.fcr31, c.facc, 0x3E000000u, paso);
            fpu_compare(c, fp::key(fp1) <= fp::key(c.f[0]));
            g.cycles(11);
            g.write32(base + 104u, fp1);
            listo = (c.fcr31 & kFpuCondition) != 0;
            if (listo) {
                g.write32(base + 104u, c.f[0]);
                g.cycles(3);
            }
            co_await g.loop(0x0018DAF8u);
        } else {
            g.cycles(1);
        }
        li(c, a0, g.read32(base + 444u));
        g.cycles(5);
        co_await g.invoke(metodo(0u, 96u), 0x0018DB0Cu);
        FUN_0018CBD0_f0_por_19(g);
        g.cycles(10);
        g.write32(base + 440u, c.f[0]);
        if (listo) {
            li(c, a0, g.read32(base + 444u));
            g.cycles(5);
            co_await g.invoke(metodo(0u, 136u), 0x0018DB48u);
            g.cycles(2);
            if (r[v0].d[0] == 0) {
                g.write32(base + 460u, 0u);
                g.write32(base + 504u, 0u);
                avanza(v0);
                g.cycles(5);
            }
        }
        g.cycles(2);
        co_await g.invoke(kAplica, 0x0018DB6Cu, self);
        g.cycles(2);
        break;
    }
    case 32:  // primero +460 sube (FUN_0018CBD0_suma_460); despues +504 suma [0x00511710] y, cuando pasa de 20.0, el estado es 2000
        if (FUN_0018CBD0_suma_460(g, base)) {
            g.cycles(2);
            g.write32(base + 460u, c.f[0]);
            co_await g.loop(0x0018DBB0u);
        }
        fp1 = g.read32(kPaso);
        fp1 = fp::ee::add(c.fcr31, g.read32(base + 504u), fp1);
        li(c, v0, f32(20.0f));
        c.f[0] = f32(20.0f);
        fpu_compare(c, fp::key(fp1) <= fp::key(c.f[0]));
        g.cycles(10);
        g.write32(base + 504u, fp1);
        if ((c.fcr31 & kFpuCondition) == 0) {
            pone(2000u);
            g.cycles(2);
        }
        g.cycles(2);
        co_await g.invoke(kAplica, 0x0018DBE8u, self);
        g.cycles(2);
        break;
    case 40:  // igual que 20; sigue con el estado 41
        m = g.read32(base + 444u);
        c.f[12] = 0u;
        c.f[13] = 0u;
        g.cycles(8);
        co_await g.invoke(metodo_de(m, 0u, 16u), 0x0018DC10u, m);
        g.cycles(5);
        co_await g.invoke(metodo_de(m, 0u, 28u), 0x0018DC24u, m, 2u);
        li(c, v1, f32(100.0f));
        li(c, v0, f32(20.0f));
        c.f[12] = f32(100.0f);
        c.f[14] = f32(20.0f);
        c.f[13] = 0u;
        g.cycles(9);
        co_await g.invoke(metodo_de(m, 0u, 40u), 0x0018DC48u, m);
        g.write32(base + 460u, 0u);
        avanza(v0);
        g.cycles(4);
        [[fallthrough]];
    case 41:  // +440 sale del objeto de +444; al terminar pasa a 150
        li(c, a0, g.read32(base + 444u));
        f12_paso();
        g.cycles(6);
        co_await g.invoke(metodo(0u, 20u), 0x0018DC70u);
        li(c, a0, g.read32(base + 444u));
        g.cycles(5);
        co_await g.invoke(metodo(0u, 96u), 0x0018DC84u);
        FUN_0018CBD0_f0_por_19(g);
        g.write32(base + 440u, c.f[0]);
        li(c, a0, g.read32(base + 444u));
        g.cycles(13);
        co_await g.invoke(metodo(0u, 136u), 0x0018DCB8u);
        g.cycles(2);
        if (r[v0].d[0] == 0) {
            g.write32(base + 484u, 0u);
            pone(150u);
            g.cycles(4);
            co_await g.loop(0x0018DCC0u);
        }
        if (FUN_0018CBD0_suma_460(g, base)) {
            g.write32(base + 460u, c.f[0]);
            g.cycles(1);
        }
        g.cycles(2);
        co_await g.invoke(kAplica, 0x0018DD08u, self);
        g.cycles(2);
        break;
    case 100: {  // +484: 10 sube los nueve +388, 20 los baja (de 9 en adelante pasa a 0; por debajo de 0 pasa a 8) y 40 fija los nueve +352
        li(c, v1, g.read32(base + 484u));
        li(c, v0, 10u);
        g.cycles(4);
        bool mueve = r[v1].d[0] == r[v0].d[0];
        if (!mueve) {
            li(c, v0, 20u);
            g.cycles(3);
            mueve = r[v1].d[0] == r[v0].d[0];
        }
        if (mueve) {
            li(c, a0, g.read32(base + 496u));
            f12_paso();
            g.cycles(6);
            co_await g.invoke(metodo(0u, 20u), 0x0018E364u);
            g.cycles(2);
            li(c, v1, g.read32(base + 484u));
            co_await g.loop(0x0018DD30u);
        } else {
            li(c, v1, g.read32(base + 484u));
            g.cycles(1);
        }
        li(c, v0, 10u);
        g.cycles(3);
        if (r[v1].d[0] == r[v0].d[0]) {
            li(c, a0, g.read32(base + 496u));
            g.cycles(5);
            co_await g.invoke(metodo(0u, 136u), 0x0018E380u);
            g.cycles(2);
            if (r[v0].d[0] == 0) {
                r[a3].d[0] = 0;
                r[a1].d[0] = self;
                g.cycles(2);
                for (;;) {
                    li(c, v0, g.read32(r[a1].w[0] + 388u) + 1u);
                    g.write32(r[a1].w[0] + 388u, r[v0].w[0]);
                    li(c, v0, g.read32(r[a1].w[0] + 388u));
                    g.cycles(7);
                    if (r[v0].sd[0] >= 9) {
                        if (FUN_0018CBD0_posicion(g, base, a1, a2, 0u, 0xFFFFFFFCu)) co_await g.loop(0x0018E450u);
                        FUN_0018CBD0_textura(g, base, a1, a2);
                        co_await g.loop(0x0018E3B0u);
                    } else {
                        g.cycles(1);
                    }
                    li(c, a3, r[a3].w[0] + 1u);
                    li(c, a1, r[a1].w[0] + 4u);
                    g.cycles(4);
                    if (!es_menor(v0, r[a3].sd[0], 9)) break;
                    co_await g.loop(0x0018E390u);
                }
                li(c, v0, 40u);
                g.write32(base + 484u, 40u);
                g.cycles(2);
            }
            // +352 = +388 * 0.25 + f0 * 0x3B23D70A, menos 2.25 si pasa de 2.25
            p = base;
            g.cycles(2);
            for (i = 0;;) {
                li(c, a0, g.read32(base + 496u));
                c.f[0] = g.read32(p + 388u);
                li(c, v0, f32(0.25f));
                g.cycles(8);
                const std::uint32_t indice = fp::cvt_s_w(c.f[0]);
                co_await g.invoke(metodo(0u, 96u), 0x0018E3F0u);
                li(c, v1, f32(0.0025f));
                li(c, v0, f32(2.25f));
                c.facc = fp::ee::mul(c.fcr31, 0x3B23D70Au, c.f[0]);
                c.f[0] = fp::ee::madd(c.fcr31, c.facc, 0x3E800000u, indice);
                fpu_compare(c, fp::key(c.f[0]) <= fp::key(0x40100000u));
                g.cycles(11);
                g.write32(p + 352u, c.f[0]);
                if ((c.fcr31 & kFpuCondition) == 0) {
                    c.f[0] = fp::ee::sub(c.fcr31, c.f[0], 0x40100000u);
                    g.cycles(3);
                    g.write32(p + 352u, c.f[0]);
                    co_await g.loop(0x0018E420u);
                } else {
                    g.cycles(1);
                }
                ++i;
                p += 4u;
                g.cycles(4);
                if (!es_menor(v0, i, 9)) break;
                co_await g.loop(0x0018E3D0u);
            }
            g.cycles(2);
            co_await g.loop(0x0018DE00u);
        } else {
            li(c, v0, 20u);
            g.cycles(3);
            if (r[v1].d[0] == r[v0].d[0]) {
                li(c, a0, g.read32(base + 496u));
                g.cycles(5);
                co_await g.invoke(metodo(0u, 136u), 0x0018DD5Cu);
                g.cycles(2);
                if (r[v0].d[0] == 0) {
                    r[t0].d[0] = 0;
                    r[a2].d[0] = self;
                    li(c, a1, 8u);
                    g.cycles(3);
                    for (;;) {
                        li(c, v0, g.read32(r[a2].w[0] + 388u) - 1u);
                        g.write32(r[a2].w[0] + 388u, r[v0].w[0]);
                        li(c, v0, g.read32(r[a2].w[0] + 388u));
                        g.cycles(6);
                        if (r[v0].sd[0] < 0) {
                            if (FUN_0018CBD0_posicion(g, base, a2, a3, 8u, 4u)) co_await g.loop(0x0018E4C8u);
                            FUN_0018CBD0_textura(g, base, a2, a3);
                            co_await g.loop(0x0018DD88u);
                        }
                        li(c, t0, r[t0].w[0] + 1u);
                        li(c, a2, r[a2].w[0] + 4u);
                        g.cycles(4);
                        if (!es_menor(v0, r[t0].sd[0], 9)) break;
                        co_await g.loop(0x0018DD70u);
                    }
                    li(c, v0, 40u);
                    g.write32(base + 484u, 40u);
                    g.cycles(2);
                }
                // +352 = +388 * 0.25 - f0 * 0x3B23D70A, mas 2.25 si es negativo
                p = base;
                g.cycles(2);
                for (i = 0;;) {
                    li(c, a0, g.read32(base + 496u));
                    g.cycles(5);
                    co_await g.invoke(metodo(0u, 96u), 0x0018DDBCu);
                    li(c, v1, f32(0.0025f));
                    li(c, v0, f32(0.25f));
                    c.facc = fp::ee::mul(c.fcr31, 0x3E800000u, fp::cvt_s_w(g.read32(p + 388u)));
                    fp1 = fp::ee::msub(c.fcr31, c.facc, 0x3B23D70Au, c.f[0]);
                    fpu_compare(c, fp::key(fp1) < fp::key(0u));
                    g.cycles(13);
                    g.write32(p + 352u, fp1);
                    if ((c.fcr31 & kFpuCondition) != 0) {
                        li(c, v0, f32(2.25f));
                        c.f[0] = fp::ee::add(c.fcr31, fp1, 0x40100000u);
                        g.cycles(6);
                        g.write32(p + 352u, c.f[0]);
                        co_await g.loop(0x0018DDF0u);
                    }
                    ++i;
                    p += 4u;
                    g.cycles(4);
                    if (!es_menor(v0, i, 9)) break;
                    co_await g.loop(0x0018DDA8u);
                }
            }
        }
        li(c, v1, g.read32(base + 484u));
        li(c, v0, 40u);
        g.cycles(4);
        if (r[v1].d[0] == r[v0].d[0]) {
            r[a0].d[0] = 0;
            r[v1].d[0] = self;
            g.cycles(4);
            for (;;) {
                for (const std::uint32_t off : {0u, 4u, 8u}) {
                    c.f[0] = fp::cvt_s_w(g.read32(r[v1].w[0] + 388u + off));
                    c.f[0] = fp::ee::mul(c.fcr31, 0x3E800000u, c.f[0]);
                    g.write32(r[v1].w[0] + 352u + off, c.f[0]);
                }
                li(c, a0, r[a0].w[0] + 3u);
                li(c, v1, r[v1].w[0] + 12u);
                g.cycles(16);
                if (!es_menor(v0, r[a0].sd[0], 9)) break;
                co_await g.loop(0x0018DE20u);
            }
            g.write32(base + 484u, 0u);
            g.cycles(1);
        }
        g.cycles(2);
        co_await g.invoke(kAplica, 0x0018DE6Cu, self);
        g.cycles(2);
        break;
    }
    case 150:
        g.write8(base + 448u, 1u);
        avanza(v0);
        g.cycles(5);
        [[fallthrough]];
    case 151:
        g.cycles(2);
        co_await g.invoke(kAplica, 0x0018DE90u, self);
        g.cycles(2);
        break;
    case 200:  // arranca el objeto de +500 desde +80 y sigue con el estado 201
        g.cycles(4);
        co_await g.invoke(fn::menu_children_call_method_124_by_index_0025D630, 0x0018DEA8u, g.read32(base + 508u), 0u, 0u);
        g.cycles(4);
        co_await g.invoke(fn::menu_children_call_method_124_by_index_0025D630, 0x0018DEB8u, g.read32(base + 508u), 1u, 0u);
        li(c, a0, g.read32(base + 500u));
        li(c, v0, f32(352.0f));
        c.f[13] = f32(352.0f);
        c.f[12] = g.read32(base + 80u);
        g.cycles(7);
        co_await g.invoke(metodo(0u, 16u), 0x0018DED4u);
        li(c, a0, g.read32(base + 500u));
        li(c, a1, 1u);
        g.cycles(5);
        co_await g.invoke(metodo(0u, 28u), 0x0018DEE8u);
        li(c, a0, g.read32(base + 500u));
        li(c, v1, f32(447.0f));
        li(c, v0, f32(15.0f));
        c.f[13] = f32(447.0f);
        c.f[14] = f32(15.0f);
        c.f[12] = g.read32(base + 80u);
        g.cycles(10);
        co_await g.invoke(metodo(0u, 40u), 0x0018DF10u);
        avanza(v0);
        g.cycles(3);
        [[fallthrough]];
    case 201:  // +84 sigue al objeto de +500; al terminar pasa a 1000
        li(c, a0, g.read32(base + 500u));
        f12_paso();
        g.cycles(6);
        co_await g.invoke(metodo(0u, 20u), 0x0018DF34u);
        li(c, a0, g.read32(base + 500u));
        g.cycles(5);
        co_await g.invoke(metodo(0u, 100u), 0x0018DF48u);
        g.write32(base + 84u, c.f[0]);
        li(c, a0, g.read32(base + 500u));
        g.cycles(6);
        co_await g.invoke(metodo(0u, 136u), 0x0018DF60u);
        g.cycles(2);
        if (r[v0].d[0] == 0) {
            pone(1000u);
            g.cycles(2);
        }
        g.cycles(2);
        co_await g.invoke(kAplica, 0x0018DF78u, self);
        g.cycles(2);
        break;
    case 1000: {  // funcion 44 de cada objeto
        g.cycles(2);
        co_await g.invoke(fn::store_two_through_first_word_003AE680, 0x0018DF88u, g.read32(base + 508u));
        static constexpr Grupo kGrupos[] = {
            {100u, 1, 0x0018DF9Cu, 0u},          {112u, 1, 0x0018DFB0u, 0u},          {316u, 9, 0x0018DFCCu, 0x0018DFB8u},
            {432u, 2, 0x0018DFF8u, 0x0018DFE4u}, {472u, 2, 0x0018E024u, 0x0018E010u}, {456u, 1, 0x0018E048u, 0u},
        };
        for (const auto &x : kGrupos) {
            p = base + x.off;
            if (x.n > 1) g.cycles(2);
            for (i = 0;;) {
                li(c, a0, g.read32(p));
                g.cycles(5);
                co_await g.invoke(metodo(8u, 44u), x.back);
                if (x.n == 1) break;
                ++i;
                p += 4u;
                g.cycles(4);
                if (!es_menor(v0, i, x.n)) break;
                co_await g.loop(x.lazo);
            }
        }
        avanza(v1);
        g.cycles(4);
        break;
    }
    case 1001: {  // avanza cuando first_target_word_48_is_four_003AE660 y la funcion 24 de [objeto + 12] + 16 dan distinto de 0 en todos
        g.cycles(2);
        co_await g.invoke(fn::first_target_word_48_is_four_003AE660, 0x0018E060u, g.read32(base + 508u));
        g.cycles(2);
        if (r[v0].d[0] == 0) {
            g.cycles(12);
            co_return r[v0].d[0];
        }
        {
            static constexpr struct { std::uint32_t off, back; } kSolos[] = {
                {100u, 0x0018E080u}, {112u, 0x0018E0A0u}, {456u, 0x0018E0C0u}};
            for (const auto &x : kSolos) {
                li(c, v0, g.read32(base + x.off));
                li(c, a0, g.read32(r[v0].w[0] + 12u));
                g.cycles(6);
                co_await g.invoke(metodo(16u, 24u), x.back);
                g.cycles(2);
                if (r[v0].d[0] == 0) {
                    g.cycles(12);
                    co_return r[v0].d[0];
                }
            }
        }
        todos = true;
        g.cycles(1);
        static constexpr Grupo kGrupos[] = {
            {316u, 9, 0x0018E0ECu, 0x0018E0D4u}, {432u, 2, 0x0018E130u, 0x0018E118u}, {472u, 2, 0x0018E170u, 0x0018E158u}};
        for (const auto &x : kGrupos) {
            p = base + x.off;
            g.cycles(2);
            for (i = 0;;) {
                li(c, v0, g.read32(p));
                li(c, a0, g.read32(r[v0].w[0] + 12u));
                g.cycles(6);
                co_await g.invoke(metodo(16u, 24u), x.back);
                g.cycles(2);
                if (r[v0].d[0] == 0) {
                    g.cycles(2);
                    todos = false;
                    break;
                }
                ++i;
                p += 4u;
                g.cycles(4);
                if (!es_menor(x.off == 472u ? v1 : v0, i, x.n)) {
                    if (x.off == 316u) g.cycles(1);
                    break;
                }
                co_await g.loop(x.lazo);
            }
        }
        g.cycles(2);
        if (!todos) {
            g.cycles(12);
            co_return r[v0].d[0];
        }
        g.cycles(2);
        co_await g.invoke(fn::release_all_0018F080, 0x0018E1A0u, self);
        g.cycles(2);
        co_await g.invoke(fn::call_136980_if_set_then_136cf0_00136940, 0x0018E1A8u, self);
        avanza(v1);
        g.cycles(3);
        break;
    }
    default:
        g.cycles(4);
        break;
    }
    g.cycles(14);
    co_return r[v0].d[0];
}

// --- menu_create_use_destroy_sprites_states_001927E0: ayudantes ---

// [base+campo] += 0x3CA3D70A * [0x00511710], con tope en 1.0 (f0 queda en 1.0). coste: los ciclos antes del tope.
void FUN_001927E0_suma(Guest &g, std::uint32_t base, std::uint32_t campo, int coste) {
    Cpu &c = *g.c;
    const std::uint32_t previo = g.read32(base + campo);
    const std::uint32_t paso = g.read32(dato::paso_tiempo_combate);
    c.f[0] = f32(1.0f);
    c.facc = fp::ee::add(c.fcr31, 0u, previo);
    const std::uint32_t nuevo = fp::ee::madd(c.fcr31, c.facc, 0x3CA3D70Au, paso);
    fpu_compare(c, fp::key(nuevo) <= fp::key(c.f[0]));
    g.cycles(coste);
    g.write32(base + campo, nuevo);
    if ((c.fcr31 & kFpuCondition) == 0) {
        g.write32(base + campo, c.f[0]);
        g.cycles(1);
    }
}

// [base+64] -= 0x3CA3D70A * [0x00511710], con minimo en 0.0 (f0 queda en 0.0).
void FUN_001927E0_resta_64(Guest &g, std::uint32_t base) {
    Cpu &c = *g.c;
    const std::uint32_t previo = g.read32(base + 64u);
    const std::uint32_t paso = g.read32(dato::paso_tiempo_combate);
    c.f[0] = 0u;
    c.facc = fp::ee::add(c.fcr31, c.f[0], previo);
    const std::uint32_t nuevo = fp::ee::msub(c.fcr31, c.facc, 0x3CA3D70Au, paso);
    fpu_compare(c, fp::key(nuevo) < fp::key(c.f[0]));
    g.cycles(12);
    g.write32(base + 64u, nuevo);
    if ((c.fcr31 & kFpuCondition) != 0) {
        g.cycles(2);
        g.write32(base + 64u, c.f[0]);
    }
}

// Pone los campos iniciales del objeto de 124 bytes que se guarda en +112.
void FUN_001927E0_inicia_124(Guest &g, std::uint32_t obj) {
    g.write32(obj, dato::tv_caja_ventana_derivada);
    g.write32(obj + 100u, dato::tv_ventana_dialogo);
    for (const std::uint32_t campo : {4u, 8u, 12u, 16u, 24u, 28u, 32u, 36u}) {
        g.write32(obj + campo, 0u);
    }
    g.write8(obj + 40u, 0u);
    for (const std::uint32_t campo : {76u, 80u, 84u, 88u}) {
        g.write32(obj + campo, 0u);
    }
    g.cycles(19);
}

// Maquina de estados segun la media palabra +0 de a0: 0 crea los objetos, 1 es el uso, 5 vuelve a 1,
// 1000 llama al metodo +44 de los objetos y 1001 los borra cuando dos metodos devuelven distinto de 0.
Task menu_create_use_destroy_sprites_states_001927E0(Guest &g) {
    Cpu &c = *g.c;
    auto &r = c.r;
    const std::uint64_t s2_menu_crea_sprites = g.arg(0);
    const std::uint32_t self = u32(s2_menu_crea_sprites);
    const auto metodo = [&](std::uint32_t obj, std::uint32_t tabla, std::uint32_t slot) {
        return g.read32(g.read32(obj + tabla) + slot);
    };
    // Suma 1 a la media palabra +0 (v1 queda con el resultado sin recortar).
    const auto suma_paso = [&] {
        li(c, v1, g.read16(self) + 1u);
        g.write16(self, u16(r[v1].w[0]));
    };

    const std::uint32_t estado = g.read16(self);
    li(c, a1, estado);  // la primera llamada que no pone a1 lo lleva
    g.cycles(15);

    if (estado == 1001) {
        std::uint32_t hijo = g.read32(g.read32(self + menu_crea_sprites::sprite) + 12u);
        g.cycles(6);
        co_await g.invoke(metodo(hijo, 16u, 24u), 0x00192D68u, hijo);
        g.cycles(2);
        if (r[v0].d[0] == 0) {
            g.cycles(12);
            co_return r[v0].d[0];
        }
        hijo = g.read32(g.read32(self + 96u) + 12u);
        g.cycles(6);
        co_await g.invoke(metodo(hijo, 16u, 24u), 0x00192D88u, hijo);
        g.cycles(2);
        if (r[v0].d[0] == 0) {
            g.cycles(12);
            co_return r[v0].d[0];
        }
        g.cycles(2);
        co_await g.invoke(fn::operator_delete_00100400, 0x00192D98u, g.read32(self + menu_crea_sprites::caja_ventana));
        g.write32(self + menu_crea_sprites::caja_ventana, 0u);
        const std::uint32_t en_104 = g.read32(self + menu_crea_sprites::textura_sprite);
        g.cycles(4);
        if (en_104 != 0) {
            g.cycles(4);
            co_await g.invoke(metodo(en_104, 60u, 8u), 0x00192DB8u, en_104, 1u);
        }
        g.write32(self + menu_crea_sprites::textura_sprite, 0u);
        const std::uint32_t en_108 = g.read32(self + menu_crea_sprites::sprite);
        g.cycles(4);
        if (en_108 != 0) {
            g.cycles(4);
            co_await g.invoke(metodo(en_108, 8u, 8u), 0x00192DD8u, en_108, 1u);
        }
        g.write32(self + menu_crea_sprites::sprite, 0u);
        g.cycles(3);
        for (std::uint32_t i = 0;;) {
            const std::uint32_t base = self + i * 4u;
            const std::uint32_t en_88 = g.read32(base + 88u);
            g.cycles(3);
            if (en_88 != 0) {
                g.cycles(4);
                co_await g.invoke(metodo(en_88, 60u, 8u), 0x00192E00u, en_88, 1u);
            }
            g.write32(base + 88u, 0u);
            const std::uint32_t en_96 = g.read32(base + 96u);
            g.cycles(4);
            if (en_96 != 0) {
                g.cycles(4);
                co_await g.invoke(metodo(en_96, 8u, 8u), 0x00192E20u, en_96, 1u);
            }
            g.write32(base + 96u, 0u);
            g.cycles(5);
            if (++i >= 2) {
                break;
            }
            co_await g.loop(0x00192DE4u);
        }
        g.cycles(2);
        co_await g.invoke(fn::call_136980_if_set_then_136cf0_00136940, 0x00192E3Cu, s2_menu_crea_sprites);
        suma_paso();
        g.cycles(16);
        co_return r[v0].d[0];
    }

    g.cycles(3);
    if (estado == 1000) {
        // Metodo +44 de los dos de +96 y del de +108, solo a los que 0x0013EE30 devuelve 1.
        g.cycles(2);
        for (std::uint32_t i = 0;;) {
            const std::uint32_t base = self + i * 4u;
            g.cycles(3);
            co_await g.invoke(fn::task_finish_state_after_2_frames_0013EE30, 0x00192D0Cu, g.read32(g.read32(base + 96u) + 12u));
            g.cycles(3);
            if (r[v0].d[0] == 1) {
                const std::uint32_t obj = g.read32(base + 96u);
                g.cycles(5);
                co_await g.invoke(metodo(obj, 8u, 44u), 0x00192F64u, obj);
                g.cycles(2);
                co_await g.loop(0x00192D18u);
            }
            g.cycles(4);
            if (++i >= 2) {
                break;
            }
            co_await g.loop(0x00192D00u);
        }
        g.cycles(3);
        co_await g.invoke(fn::task_finish_state_after_2_frames_0013EE30, 0x00192D34u, g.read32(g.read32(self + menu_crea_sprites::sprite) + 12u));
        g.cycles(3);
        if (r[v0].d[0] == 1) {
            const std::uint32_t obj = g.read32(self + menu_crea_sprites::sprite);
            g.cycles(5);
            co_await g.invoke(metodo(obj, 8u, 44u), 0x00192F84u, obj);
            g.cycles(2);
            li(c, v1, g.read16(self));
            co_await g.loop(0x00192D44u);
        } else {
            li(c, v1, g.read16(self));
            g.cycles(1);
        }
        li(c, v1, r[v1].w[0] + 1u);
        g.write16(self, u16(r[v1].w[0]));
        g.cycles(16);
        co_return r[v0].d[0];
    }

    g.cycles(3);
    if (estado == 5) {
        li(c, v1, 1u);
        g.write16(self, 1u);
        g.cycles(16);
        co_return r[v0].d[0];
    }

    li(c, v1, 5u);
    g.cycles(3);
    if (estado != 1) {
        g.cycles(2);
        if (estado != 0) {
            g.cycles(15);
            co_return r[v0].d[0];
        }

        g.write32(self + 84u, 0u);
        const std::uint32_t en_5D60 = g.read32(0x00465D60u);
        const std::uint32_t en_5D64 = g.read32(0x00465D64u);
        c.f[0] = g.read32(0x004655D0u);
        const std::uint32_t en_5D68 = g.read32(0x00465D68u);
        const std::uint32_t mas_2 = fp::ee::add(c.fcr31, 0x40000000u, c.f[0]);
        const std::uint32_t en_5D6C = g.read32(0x00465D6Cu);
        g.cycles(16);
        for (std::uint32_t i = 0;;) {
            const std::uint32_t base = self + i * 4u;
            g.write32(base + 64u, 0u);  // el original compara i con +84, pero las dos ramas escriben 0
            g.cycles(7);
            co_await g.invoke(fn::operator_new_00100590, 0x001928B8u, 64u);
            std::uint64_t nuevo = r[v0].d[0];
            g.cycles(2);
            if (nuevo != 0) {
                g.cycles(2);
                co_await g.invoke(fn::texture_construct_0014D5C0, 0x001928C8u, nuevo);
            }
            g.write32(base + 88u, u32(nuevo));
            const std::uint32_t en_60 = g.read32(self + menu_crea_sprites::contexto_menu);
            const std::uint32_t en_88 = g.read32(base + 88u);
            const std::uint32_t datos = g.read32(en_60 + 8u);
            const std::uint32_t en_1264 = g.read32(en_60 + 1264u);
            const std::uint32_t inicio = g.read32(datos + 24u);
            const std::uint32_t corrido = g.read32(g.read32(datos + 20u));
            g.cycles(12);
            co_await g.invoke(fn::texture_setup_from_tim_header_0014CD50, 0x001928F8u, en_88, inicio + corrido, en_1264, -1, 0u);
            g.cycles(2);
            co_await g.invoke(fn::operator_new_00100590, 0x00192900u, 384u);
            nuevo = r[v0].d[0];
            g.cycles(2);
            if (nuevo != 0) {
                g.cycles(3);
                co_await g.invoke(fn::sprite_construct_0014C240, 0x00192914u, nuevo, 1u);
                g.cycles(1);
            }
            g.write32(base + 96u, u32(nuevo));
            const std::uint32_t obj = g.read32(base + 96u);
            g.cycles(6);
            co_await g.invoke(metodo(obj, 8u, 20u), 0x00192930u, obj);
            c.f[12] = mas_2;
            g.write32(obj + 160u, g.read32(base + 88u));
            g.write32(obj + 32u, en_5D60);
            g.cycles(7);
            g.write32(obj + 36u, en_5D64);
            co_await g.invoke(fn::sprite_set_depth_0014C5F0, 0x0019294Cu, obj);
            g.write32(obj + 164u, en_5D68);
            g.write32(obj + 168u, en_5D6C);
            g.write32(obj + 172u, 0u);
            g.write32(obj + 176u, 0u);
            g.write32(obj + 180u, en_5D68);
            g.write32(obj + 184u, en_5D6C);
            c.f[12] = g.read32(base + 64u);
            g.cycles(9);
            co_await g.invoke(fn::set_float_at_12_0015F010, 0x00192970u, obj + 192u);
            g.cycles(4);
            co_await g.invoke(metodo(obj, 8u, 36u), 0x00192980u, obj);
            g.cycles(4);
            if (++i >= 2) {
                break;
            }
            co_await g.loop(0x00192890u);
        }

        g.cycles(2);
        co_await g.invoke(fn::operator_new_00100590, 0x00192998u, 64u);
        std::uint64_t nuevo = r[v0].d[0];
        g.cycles(2);
        if (nuevo != 0) {
            g.cycles(2);
            co_await g.invoke(fn::texture_construct_0014D5C0, 0x001929A8u, nuevo);
        }
        g.write32(self + menu_crea_sprites::textura_sprite, u32(nuevo));
        const std::uint32_t en_60 = g.read32(self + menu_crea_sprites::contexto_menu);
        const std::uint32_t en_104 = g.read32(self + menu_crea_sprites::textura_sprite);
        const std::uint32_t en_1400 = g.read32(en_60 + 1400u);
        const std::uint32_t en_1264 = g.read32(en_60 + 1264u);
        const std::uint32_t datos = g.read32(g.read32(en_1400 + 100u) + 4u);
        const std::uint32_t lista = g.read32(datos + 20u);
        const std::uint32_t inicio = g.read32(datos + 24u);
        const std::uint32_t corrido = g.read32(lista + 16u);
        g.cycles(14);
        co_await g.invoke(fn::call_0014cfd0_0014cd50_0014CFD0, 0x001929E0u, en_104, inicio + corrido, en_1264, -1, 0u);
        g.cycles(2);
        co_await g.invoke(fn::operator_new_00100590, 0x001929E8u, 384u);
        nuevo = r[v0].d[0];
        g.cycles(2);
        if (nuevo != 0) {
            g.cycles(3);
            co_await g.invoke(fn::sprite_construct_0014C240, 0x001929FCu, nuevo, 1u);
        }
        g.write32(self + menu_crea_sprites::sprite, u32(nuevo));
        const std::uint32_t obj = g.read32(self + menu_crea_sprites::sprite);
        g.cycles(6);
        co_await g.invoke(metodo(obj, 8u, 20u), 0x00192A14u, obj);
        const std::uint32_t guardado = g.read32(self + menu_crea_sprites::textura_sprite);
        const std::uint32_t en_5D70 = g.read32(0x00465D70u);
        g.write32(obj + sprite_compuesto::puntero_textura, guardado);
        c.f[0] = g.read32(0x00465D74u);
        g.write32(obj + sprite_compuesto::posicion_x, en_5D70);
        c.f[12] = g.read32(0x004655D0u);
        g.cycles(12);
        g.write32(obj + sprite_compuesto::posicion_y, c.f[0]);
        co_await g.invoke(fn::sprite_set_depth_0014C5F0, 0x00192A44u, obj);
        const std::uint32_t en_5D78 = g.read32(0x00465D78u);
        c.f[0] = g.read32(0x00465D7Cu);
        c.f[12] = 0u;
        g.write32(obj + sprite_compuesto::ancho, en_5D78);
        g.write32(obj + sprite_compuesto::alto, c.f[0]);
        g.write32(obj + sprite_compuesto::recorte_x, 0u);
        g.write32(obj + sprite_compuesto::recorte_y, 0u);
        g.write32(obj + sprite_compuesto::recorte_ancho, en_5D78);
        g.cycles(13);
        g.write32(obj + sprite_compuesto::recorte_alto, c.f[0]);
        co_await g.invoke(fn::set_float_at_12_0015F010, 0x00192A78u, obj + sprite_compuesto::color);
        g.cycles(4);
        co_await g.invoke(metodo(obj, 8u, 36u), 0x00192A88u, obj);
        g.cycles(2);
        co_await g.invoke(fn::operator_new_00100590, 0x00192A90u, 124u);
        g.cycles(2);
        if (r[v0].d[0] != 0) {
            FUN_001927E0_inicia_124(g, r[v0].w[0]);
        }
        g.write32(self + menu_crea_sprites::caja_ventana, r[v0].w[0]);
        const std::uint32_t en_112 = g.read32(self + menu_crea_sprites::caja_ventana);
        g.cycles(6);
        co_await g.invoke(metodo(en_112, 0u, 8u), 0x00192AFCu, en_112);
        g.write32(self + menu_crea_sprites::alfa_sprite, 0u);
        suma_paso();
        g.cycles(18);
        co_return r[v0].d[0];
    }

    // Estado 1. Si +80 cambio: se copia a +76, +84 pasa de 0 a 1 o de otro valor a 0 y, si +80 no es 5,
    // se llama a 0x0014CC60 con el objeto de +88 que corresponde al nuevo +84.
    const std::uint32_t pedido = g.read32(self + menu_crea_sprites::opcion_pedida);
    const bool cambio = g.read32(self + menu_crea_sprites::opcion_mostrada) != pedido;
    g.cycles(4);
    std::uint32_t en_60 = 0;
    bool leido = false;
    if (cambio) {
        g.write32(self + menu_crea_sprites::opcion_mostrada, pedido);
        const bool era_0 = g.read32(self + 84u) == 0;
        g.cycles(era_0 ? 6 : 5);
        g.write32(self + 84u, era_0 ? 1u : 0u);
        const std::uint32_t otra_vez = g.read32(self + menu_crea_sprites::opcion_pedida);
        g.cycles(4);
        if (otra_vez == 5) {
            co_await g.loop(0x00192B20u);
        } else {
            const std::uint32_t datos = g.read32(g.read32(self + menu_crea_sprites::contexto_menu) + 8u);
            const std::uint32_t indice = g.read32(0x00465D40u + g.read32(self + menu_crea_sprites::opcion_mostrada) * 4u);
            const std::uint32_t destino = g.read32(self + g.read32(self + 84u) * 4u + 88u);
            const std::uint32_t lista = g.read32(datos + 20u);
            const std::uint32_t inicio = g.read32(datos + 24u);
            const std::uint32_t corrido = g.read32(lista + indice * 4u);
            g.cycles(21);
            co_await g.invoke(fn::texture_set_image_and_palette_data_0014CC60, 0x00192ED0u, destino, inicio + corrido, 1u, 1u, datos);
            g.cycles(2);
            en_60 = g.read32(self + menu_crea_sprites::contexto_menu);
            leido = true;
            co_await g.loop(0x00192B24u);
        }
    }
    if (!leido) {
        en_60 = g.read32(self + menu_crea_sprites::contexto_menu);
        g.cycles(1);
    }

    const bool marca = g.read8(en_60 + 1364u) != 0;
    g.cycles(3);
    if (marca) {
        // Metodo +40 de los dos de +96 y del de +108, salvo a los que 0x0013EE30 devuelve 1.
        g.cycles(2);
        for (std::uint32_t i = 0;;) {
            const std::uint32_t base = self + i * 4u;
            g.cycles(3);
            co_await g.invoke(fn::task_finish_state_after_2_frames_0013EE30, 0x00192B44u, g.read32(g.read32(base + 96u) + 12u));
            g.cycles(3);
            if (r[v0].d[0] != 1) {
                const std::uint32_t obj = g.read32(base + 96u);
                g.cycles(5);
                co_await g.invoke(metodo(obj, 8u, 40u), 0x00192EECu, obj);
                g.cycles(2);
                co_await g.loop(0x00192B50u);
            }
            g.cycles(4);
            if (++i >= 2) {
                break;
            }
            co_await g.loop(0x00192B38u);
        }
        g.cycles(3);
        co_await g.invoke(fn::task_finish_state_after_2_frames_0013EE30, 0x00192B6Cu, g.read32(g.read32(self + menu_crea_sprites::sprite) + 12u));
        g.cycles(3);
        if (r[v0].d[0] != 1) {
            const std::uint32_t obj = g.read32(self + menu_crea_sprites::sprite);
            g.cycles(5);
            co_await g.invoke(metodo(obj, 8u, 40u), 0x00192B8Cu, obj);
            g.cycles(2);
        } else {
            g.cycles(1);
        }
    } else {
        // Metodo +44 de los mismos tres, solo a los que 0x0013EE30 devuelve 1.
        g.cycles(2);
        for (std::uint32_t i = 0;;) {
            const std::uint32_t base = self + i * 4u;
            g.cycles(3);
            co_await g.invoke(fn::task_finish_state_after_2_frames_0013EE30, 0x00192BA8u, g.read32(g.read32(base + 96u) + 12u));
            g.cycles(3);
            if (r[v0].d[0] == 1) {
                const std::uint32_t obj = g.read32(base + 96u);
                g.cycles(5);
                co_await g.invoke(metodo(obj, 8u, 44u), 0x00192F0Cu, obj);
                g.cycles(2);
                co_await g.loop(0x00192BB8u);
            } else {
                g.cycles(1);
            }
            g.cycles(4);
            if (++i >= 2) {
                break;
            }
            co_await g.loop(0x00192B9Cu);
        }
        g.cycles(3);
        co_await g.invoke(fn::task_finish_state_after_2_frames_0013EE30, 0x00192BD4u, g.read32(g.read32(self + menu_crea_sprites::sprite) + 12u));
        g.cycles(3);
        if (r[v0].d[0] == 1) {
            const std::uint32_t obj = g.read32(self + menu_crea_sprites::sprite);
            g.cycles(5);
            co_await g.invoke(metodo(obj, 8u, 44u), 0x00192BF4u, obj);
        }
        g.cycles(1);
    }
    g.cycles(1);

    // +64 sube en el que indica +84 (si +76 no es 5) y baja en el otro; +72 sube siempre.
    for (std::uint32_t i = 0;;) {
        const std::uint32_t base = self + i * 4u;
        bool sube = g.read32(self + 84u) == i;
        g.cycles(3);
        if (sube) {
            sube = g.read32(self + menu_crea_sprites::opcion_mostrada) != 5;
            g.cycles(4);
        }
        if (sube) {
            FUN_001927E0_suma(g, base, 64u, 15);
        } else {
            FUN_001927E0_resta_64(g, base);
            co_await g.loop(0x00192C58u);
        }
        c.f[12] = g.read32(base + 64u);
        g.cycles(4);
        co_await g.invoke(fn::set_float_at_12_0015F010, 0x00192C68u, g.read32(base + 96u) + 192u);
        const std::uint32_t obj = g.read32(base + 96u);
        g.cycles(5);
        co_await g.invoke(metodo(obj, 8u, 36u), 0x00192C7Cu, obj);
        g.cycles(4);
        if (++i >= 2) {
            break;
        }
        co_await g.loop(0x00192BFCu);
    }
    FUN_001927E0_suma(g, self, 72u, 12);
    c.f[12] = g.read32(self + menu_crea_sprites::alfa_sprite);
    g.cycles(4);
    co_await g.invoke(fn::set_float_at_12_0015F010, 0x00192CD0u, g.read32(self + menu_crea_sprites::sprite) + 192u);
    const std::uint32_t obj = g.read32(self + menu_crea_sprites::sprite);
    g.cycles(5);
    co_await g.invoke(metodo(obj, 8u, 36u), 0x00192CE4u, obj);
    g.cycles(15);
    co_return r[v0].d[0];
}

}  // namespace
