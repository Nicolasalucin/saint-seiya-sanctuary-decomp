// core_engine: funciones limpias que llaman a otras del juego (corrutinas con Guest, como las de combat_tasks.cpp). Lo incluye
// overrides.cpp; el despacho (start con el marco del original), is_clean y los retornos en kCleanReturns estan alla.
// Registros: v0, v1 y f0 quedan como en el original. Los argumentos que el original pone antes de llamar se ponen igual; los que
// no toca quedan como los dejo la llamada anterior (o quien llamo). Los destinos sin nombre van por su direccion.
// l23-l43 (2026-12-14, pc2).

namespace {

// FUN_0013B340: llama a task_construct_00136ED0 con (a0, 0); despues guarda 0x4B9990 en +56, 0x4B9998 en +20 y 0x4B99A4 en +36,
// llama a construct_array_001020B0 con (a0 + 60, 0x0013CFD0, 0x00135EC0, 336, 2), pone el byte +52 en 1 y devuelve a0.
// v1 queda en 1.
Task construct_with_array_13b340(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t object = g.arg(0);
    const std::uint32_t base = u32(object);
    g.cycles(6);
    co_await g.invoke(fn::task_construct_00136ED0, 0x0013B358u, object, 0);
    li(c, v1, 0x004B9998u);
    li(c, v0, dato::tv_tarea_lectura_de_mandos);
    g.write32(base + tarea_lectura_de_mandos::tabla_virtual_terciaria, 0x004B9990u);
    g.write32(base + tarea_lectura_de_mandos::tabla_virtual_secundaria, 0x004B9998u);
    g.write32(base + tarea_lectura_de_mandos::tabla_virtual, dato::tv_tarea_lectura_de_mandos);
    g.cycles(17);
    co_await g.invoke(fn::construct_array_001020B0, 0x0013B39Cu, base + tarea_lectura_de_mandos::arreglo_mandos, 0x0013CFD0u, 0x00135EC0u, 336u, 2u);
    li(c, v1, 1u);
    g.write8(base + 52u, 1u);
    g.cycles(7);
    co_return object;
}

// FUN_0031BBB0: llama a set_class_table_pointer_at_0_00322DF0 con a0-a3 como llegaron; despues guarda 0x4CC170 en +0, 0 en +4, a2 en +8, los 16 bits
// bajos de a3 en +12 y a1 en +16 (todo de a0) y devuelve a0. v1 queda en 0x4CC170.
Task construct_31bbb0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t object = g.arg(0);
    const std::uint32_t base = u32(object);
    const std::uint32_t second = u32(g.arg(1));
    const std::uint32_t third = u32(g.arg(2));
    const std::uint64_t low16 = g.arg(3) & 0xFFFFu;
    g.cycles(11);
    co_await g.invoke(fn::set_class_table_pointer_at_0_00322DF0, 0x0031BBDCu);
    li(c, v1, 0x004CC170u);
    g.write32(base + 12u, u32(low16));
    g.write32(base + 8u, third);
    g.write32(base + 16u, second);
    g.write32(base, 0x004CC170u);
    g.write32(base + 4u, 0u);
    g.cycles(16);
    co_return object;
}

// FUN_00352720: arma en su marco (sp+16) los valores 0, 0, 512, 512 y llama a init_video_config_with_vertical_offset_0031F0D0 con a0 como llego, a1 = sp+16, a2 = 0,
// a3 = 1, t0 = 3 si la palabra en gp-28620 es 2 (si no, 2), t1 = 0, t2 = 0, t3 = 49. f0 queda en 512 (entero) antes de llamar.
// Devuelve lo que devuelve esa llamada.
Task call_31f0d0_with_512_352720(Guest &g) {
    Cpu &c = *g.c;
    const bool is_two = ld32(reg(c, gp) - gp_::modo_video) == 2u;
    g.cycles(6 + 2);
    li(c, t0, is_two ? 3u : 2u);
    const std::uint32_t values = reg(c, sp) + 16u;
    c.f[0] = fp::cvt_w_s(0x44000000u);
    li(c, v0, c.f[0]);
    g.write32(values + 12u, 512u);
    g.write32(values, 0u);
    g.write32(values + 4u, 0u);
    g.write32(values + 8u, c.f[0]);
    li(c, t1, 0u);
    li(c, t2, 0u);
    li(c, t3, 49u);
    g.cycles(15);
    li(c, a1, values);
    li(c, a2, 0u);
    li(c, a3, 1u);
    const std::uint64_t result = co_await g.invoke(fn::init_video_config_with_vertical_offset_0031F0D0, 0x00352784u);
    g.cycles(3);
    co_return result;
}

// FUN_00137320: task_add_child_00137320 (F-0148). a0 = padre, a1 = hijo. Llama a task_insert_sorted_child_00137400 con a0 = palabra +40 del padre;
// despues guarda esa palabra en +40 del hijo, 2 en pantalla::estado (+48) y 0 en los 16 bits de +0 del hijo, llama al metodo +72
// de la tabla del hijo (+56) con a0 = hijo y al metodo +56 de la tabla del padre con (padre, hijo). Devuelve 1.
Task task_add_child_00137320(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t parent = g.arg(0);
    const std::uint64_t child = g.arg(1);
    const std::uint32_t child_base = u32(child);
    const std::uint64_t first = word(g.read32(parent + 40u));
    g.cycles(10);
    co_await g.invoke(fn::task_insert_sorted_child_00137400, 0x00137348u, first);
    g.write32(child_base + pantalla::lista_tareas, u32(first));
    li(c, v0, 2u);
    g.write32(child_base + pantalla::estado, 2u);
    g.write16(child_base, 0u);
    const std::uint32_t child_method = g.read32(g.read32(child_base + pantalla::tabla_virtual) + 72u);
    g.cycles(8);
    co_await g.invoke(child_method, 0x00137368u, child);
    const std::uint32_t parent_method = g.read32(g.read32(parent + 56u) + 56u);
    g.cycles(5);
    co_await g.invoke(parent_method, 0x0013737Cu, parent, child);
    g.cycles(7);
    co_return 1u;
}

// FUN_00324110: owned_string_construct_00324110 (F-0153). Guarda 0 en +0, -1 en +4 y 0x4CC6F0 en +8 de a0. Si a1 no es 0, pide
// libc_strlen_00127558(a1) + 1 bytes a operator_new_array_00100480, guarda el puntero en +0 y copia a1 ahi con
// libc_strcpy_00127440. Devuelve a0. v1 queda en 0x4CC6F0 si no llama a nada.
Task owned_string_construct_00324110(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t object = g.arg(0);
    const std::uint64_t text = g.arg(1);
    const std::uint32_t base = u32(object);
    li(c, v1, 0x004CC6F0u);
    li(c, v0, 0xFFFFFFFFu);
    g.write32(base, 0u);
    g.write32(base + 8u, 0x004CC6F0u);
    g.cycles(13);
    g.write32(base + 4u, 0xFFFFFFFFu);
    if (text != 0u) {
        g.cycles(2);
        const std::uint64_t length = co_await g.invoke(fn::libc_strlen_00127558, 0x0032414Cu, text);
        g.cycles(2);
        const std::uint64_t buffer = co_await g.invoke(fn::operator_new_array_00100480, 0x00324154u, u32(length) + 1u);
        g.write32(base, u32(buffer));
        g.cycles(4);
        co_await g.invoke(fn::libc_strcpy_00127440, 0x00324164u, buffer, text);
    }
    g.cycles(6);
    co_return object;
}

// FUN_001370C0: con a0 distinto de 0 guarda 0x4B96E0 en +16; si la palabra +0 no es 0 llama a operator_delete_array_00100380 con
// esa palabra - 16; guarda 0 en +0. Si los 16 bits bajos de a1 (con signo) son mayores que 0 llama a operator_delete_00100400(a0).
// Devuelve a0.
Task destruct_001370C0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t object = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    const std::uint32_t base = u32(object);
    g.cycles(7);
    if (object != 0u) {
        g.write32(base + 16u, 0x004B96E0u);
        const std::uint32_t array = g.read32(base);
        li(c, v0, array);
        g.cycles(6);
        if (array != 0u) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_array_00100380, 0x001370FCu, array - 16u);
        }
        const std::int64_t low = i16(flags & 0xFFFFu);
        c.r[v0].sd[0] = low;
        g.cycles(4);
        g.write32(base, 0u);
        if (low > 0) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, 0x00137114u, object);
        }
    }
    g.cycles(6);
    co_return object;
}

// FUN_00137990: con a0 distinto de 0 guarda 0x4B9730 en +56, 0x4B9738 en +20 y 0x4B9744 en +36 y llama a
// task_destruct_00136DC0(a0, 0). Si los 16 bits bajos de a1 (con signo) son mayores que 0 llama a operator_delete_00100400(a0).
// Devuelve a0.
Task destruct_00137990(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t object = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    const std::uint32_t base = u32(object);
    g.cycles(7);
    if (object != 0u) {
        li(c, v1, 0x004B9738u);
        li(c, v0, dato::tv_tarea_rig_camara);
        g.write32(base + tarea_rig_camara::tabla_virtual_terciaria, 0x004B9730u);
        g.write32(base + tarea_rig_camara::tabla_virtual_secundaria, 0x004B9738u);
        g.write32(base + tarea_rig_camara::tabla_virtual, dato::tv_tarea_rig_camara);
        g.cycles(11);
        co_await g.invoke(fn::task_destruct_00136DC0, 0x001379D8u, object, 0);
        const std::int64_t low = i16(flags & 0xFFFFu);
        c.r[v0].sd[0] = low;
        g.cycles(4);
        if (low > 0) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, 0x001379F0u, object);
        }
    }
    g.cycles(6);
    co_return object;
}

// FUN_00138AE0: con a0 distinto de 0 guarda 0x4B9880 en +56, 0x4B9888 en +20 y 0x4B9894 en +36 y llama a
// task_destruct_00136DC0(a0, 0). Si los 16 bits bajos de a1 (con signo) son mayores que 0 llama a operator_delete_00100400(a0).
// Devuelve a0.
Task destruct_00138AE0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t object = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    const std::uint32_t base = u32(object);
    g.cycles(7);
    if (object != 0u) {
        li(c, v1, 0x004B9888u);
        li(c, v0, dato::tv_tarea_derivada_4b9894);
        g.write32(base + tarea_derivada_4b9894::tabla_virtual_terciaria, 0x004B9880u);
        g.write32(base + tarea_derivada_4b9894::tabla_virtual_secundaria, 0x004B9888u);
        g.write32(base + tarea_derivada_4b9894::tabla_virtual, dato::tv_tarea_derivada_4b9894);
        g.cycles(11);
        co_await g.invoke(fn::task_destruct_00136DC0, 0x00138B28u, object, 0);
        const std::int64_t low = i16(flags & 0xFFFFu);
        c.r[v0].sd[0] = low;
        g.cycles(4);
        if (low > 0) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, 0x00138B40u, object);
        }
    }
    g.cycles(6);
    co_return object;
}

// FUN_00222AE0: con a0 distinto de 0 guarda 0x4C36C0 en +56, 0x4C36C8 en +20 y 0x4C36D4 en +36 y llama a
// task_destruct_00136DC0(a0, 0). Si los 16 bits bajos de a1 (con signo) son mayores que 0 llama a operator_delete_00100400(a0).
// Devuelve a0.
Task destruct_00222AE0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t object = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    const std::uint32_t base = u32(object);
    g.cycles(7);
    if (object != 0u) {
        li(c, v1, dato::tv_tarea_con_base_comun);
        li(c, v0, dato::tv_tarea_hija_de_pantallas);
        g.write32(base + tarea_hija_de_pantallas::tabla_virtual_capa, dato::tv_capa_de_pantalla);
        g.write32(base + tarea_hija_de_pantallas::tabla_virtual_tarea_base, dato::tv_tarea_con_base_comun);
        g.write32(base + tarea_hija_de_pantallas::tabla_virtual, dato::tv_tarea_hija_de_pantallas);
        g.cycles(11);
        co_await g.invoke(fn::task_destruct_00136DC0, 0x00222B28u, object, 0);
        const std::int64_t low = i16(flags & 0xFFFFu);
        c.r[v0].sd[0] = low;
        g.cycles(4);
        if (low > 0) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, 0x00222B40u, object);
        }
    }
    g.cycles(6);
    co_return object;
}

// FUN_00138B60: con a0 distinto de 0, mientras el byte +1 no sea 0 llama a call_136980_if_set_then_136cf0_00136940 con a0 = palabra +4 y pone el byte +1 en
// 0; despues pone el byte +0 en 0. Si los 16 bits bajos de a1 (con signo) son mayores que 0 llama a operator_delete_00100400(a0).
// Devuelve a0.
Task destruct_138b60(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t object = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    const std::uint32_t base = u32(object);
    g.cycles(7);
    if (object != 0u) {
        const std::uint32_t pending = g.read8(base + 1u);
        li(c, v0, pending);
        g.cycles(3);
        if (pending != 0u) {
            g.cycles(2);
            co_await g.invoke(fn::call_136980_if_set_then_136cf0_00136940, 0x00138BB0u, g.read32(base + 4u));
            g.cycles(2);
            g.write8(base + 1u, 0u);
            co_await g.loop(0x00138B88u);
        }
        const std::int64_t low = i16(flags & 0xFFFFu);
        c.r[v0].sd[0] = low;
        g.cycles(4);
        g.write8(base, 0u);
        if (low > 0) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, 0x00138BA0u, object);
        }
    }
    g.cycles(2 + 5);
    co_return object;
}

// FUN_0049AAB0: llama a layer_owner_construct_with_three_lists_0031A290 con (0x527570, 256, 256, 256); guarda 0x4CC060 en 0x527600; llama a push_object_record_onto_global_list_001027D0 con
// (0x527570, 0x0031A680, 0x527560); llama a set_table_then_calls_0031C550 con 0x527670; llama a push_object_record_onto_global_list_001027D0 con (0x527670, 0x0031C500, 0x527660).
// Devuelve lo que devuelve la ultima llamada.
Task calls_49aab0(Guest &g) {
    Cpu &c = *g.c;
    g.cycles(8);
    co_await g.invoke(fn::layer_owner_construct_with_three_lists_0031A290, 0x0049AAD0u, dato::escena_3d, 256u, 256u, 256u);
    li(c, v1, 0x004CC060u);
    li(c, v0, 0x00520000u);
    g.write32(0x00527600u, 0x004CC060u);
    g.cycles(11);
    co_await g.invoke(fn::push_object_record_onto_global_list_001027D0, 0x0049AAFCu, dato::escena_3d, 0x0031A680u, 0x00527560u);
    g.cycles(3);
    co_await g.invoke(fn::set_table_then_calls_0031C550, 0x0049AB08u, 0x00527670u);
    g.cycles(7);
    const std::uint64_t result = co_await g.invoke(fn::push_object_record_onto_global_list_001027D0, 0x0049AB24u, 0x00527670u, 0x0031C500u, 0x00527660u);
    g.cycles(3);
    co_return result;
}

// FUN_0013CF40: guarda los 16 bits bajos de a1 en +0 de a0 y 0 en el byte +2; llama a pad_get_global_state_word_0031B060 con a0-a1 como llegaron y
// a check_limit_then_call_3219e0_0031ACF0 con (lo devuelto, los 16 bits de +0 con signo, 0); llama a operator_new_00100590(16) y, si devuelve distinto de 0, a
// construct_003296C0 con (ese puntero, lo que devolvio check_limit_then_call_3219e0_0031ACF0). Guarda ese puntero en +328, llama a pad_actuator_set_byte_one_send_00329470 con (palabra +328, 0)
// y a pad_reset_port_state_0013CDF0(a0). Devuelve lo que devuelve la ultima llamada.
Task calls_13cf40(Guest &g) {
    const std::uint64_t object = g.arg(0);
    const std::uint32_t base = u32(object);
    g.write16(base, u32(g.arg(1)) & 0xFFFFu);
    g.write8(base + 2u, 0u);
    g.cycles(9);
    const std::uint64_t first = co_await g.invoke(fn::pad_get_global_state_word_0031B060, 0x0013CF64u);
    const int low = i16(g.read16(base));
    g.cycles(4);
    const std::uint64_t second = co_await g.invoke(fn::check_limit_then_call_3219e0_0031ACF0, 0x0013CF74u, first, low, 0);
    g.cycles(3);
    const std::uint64_t block = co_await g.invoke(fn::operator_new_00100590, 0x0013CF80u, 16u);
    g.cycles(2);
    if (block != 0u) {
        g.cycles(3);
        co_await g.invoke(fn::construct_003296C0, 0x0013CF94u, block, second);
    }
    g.write32(base + 328u, u32(block));
    g.cycles(4);
    co_await g.invoke(fn::pad_actuator_set_byte_one_send_00329470, 0x0013CFA4u, g.read32(base + 328u), 0);
    g.cycles(2);
    const std::uint64_t result = co_await g.invoke(fn::pad_reset_port_state_0013CDF0, 0x0013CFACu, object);
    g.cycles(6);
    co_return result;
}

// FUN_00102030: destroy_array_00102030. a0 = inicio, a1 = funcion, a2 = tamano, a3 = cantidad. Recorre de atras hacia adelante los
// a3 elementos de a2 bytes desde a0 + a2 * a3 y llama a a1 con (elemento, -1) para cada uno. hi/lo quedan con a2 * a3. Devuelve lo
// que devuelve la ultima llamada (v0 como llego si a3 es 0).
Task destroy_array_00102030(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t start_address = u32(g.arg(0));
    const std::uint32_t function = u32(g.arg(1));
    const std::uint32_t size = u32(g.arg(2));
    std::uint64_t count = g.arg(3);
    g.cycles(4);
    mmi::mult(c, 0, size, u32(count));
    c.r[v1].d[0] = c.lo.d[0];
    g.cycles(8);
    std::uint32_t element = start_address + c.r[v1].w[0];
    if (count != 0u) {
        for (;;) {
            element -= size;
            g.cycles(4);
            co_await g.invoke(function, 0x00102078u, element, -1);
            count = word(u32(count) - 1u);
            g.cycles(3);
            if (count == 0u) break;
            co_await g.loop(0x00102068u);
        }
        g.cycles(2);
        co_await g.loop(0x00102060u);
    }
    g.cycles(2 + 6);
    co_return c.r[v0].d[0];
}

// FUN_00135DA0: con a0 distinto de 0 guarda 0x4B98D0 en +56, 0x4B98D8 en +20 y 0x4B98E4 en +36, llama a empty_destruct_callee_stub_0013A890 con a0-a1
// como llegaron y a task_destruct_00136DC0(a0, 0). Si los 16 bits bajos de a1 (con signo) son mayores que 0 llama a
// operator_delete_00100400(a0). Devuelve a0.
Task destruct_00135DA0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t object = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    const std::uint32_t base = u32(object);
    g.cycles(7);
    if (object != 0u) {
        li(c, v1, 0x004B98D8u);
        li(c, v0, dato::tv_tarea_derivada_4b98e4);
        g.write32(base + tarea_derivada_4b98e4::tabla_virtual_terciaria, 0x004B98D0u);
        g.write32(base + tarea_derivada_4b98e4::tabla_virtual_secundaria, 0x004B98D8u);
        g.write32(base + tarea_derivada_4b98e4::tabla_virtual, dato::tv_tarea_derivada_4b98e4);
        g.cycles(10);
        co_await g.invoke(fn::empty_destruct_callee_stub_0013A890, 0x00135DE4u);
        g.cycles(3);
        co_await g.invoke(fn::task_destruct_00136DC0, 0x00135DF0u, object, 0);
        const std::int64_t low = i16(flags & 0xFFFFu);
        c.r[v0].sd[0] = low;
        g.cycles(4);
        if (low > 0) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, 0x00135E08u, object);
        }
    }
    g.cycles(6);
    co_return object;
}

// FUN_00135EC0: con a0 distinto de 0 guarda 0x4B9668 en +332; si la palabra +328 no es 0 llama al metodo +8 de la tabla en su +0
// con (esa palabra, 1); pone +328 en 0. Si los 16 bits bajos de a1 (con signo) son mayores que 0 llama a
// operator_delete_00100400(a0). Devuelve a0.
Task destruct_00135EC0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t object = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    const std::uint32_t base = u32(object);
    g.cycles(7);
    if (object != 0u) {
        li(c, v0, 0x004B9668u);
        g.write32(base + 332u, 0x004B9668u);
        const std::uint32_t member = g.read32(base + 328u);
        li(c, a0, member);
        g.cycles(6);
        if (member != 0u) {
            const std::uint32_t method = g.read32(g.read32(member) + 8u);
            g.cycles(4);
            co_await g.invoke(method, 0x00135F04u, member, 1u);
        }
        const std::int64_t low = i16(flags & 0xFFFFu);
        c.r[v0].sd[0] = low;
        g.cycles(4);
        g.write32(base + 328u, 0u);
        if (low > 0) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, 0x00135F1Cu, object);
        }
    }
    g.cycles(6);
    co_return object;
}

// init_0049AE30 (entrada de F-0012): llama a construct_00327000 con (0x527AC0, 0, -1, 0); guarda 0x4CC828 en 0x527AC0; llama a
// operator_new_00100590(20) y, si devolvio distinto de 0, a construct_00327000 con (lo devuelto, 0x100000, 0, 0). Guarda v0 como quedo
// en 0x527AC4 y llama a push_object_record_onto_global_list_001027D0 con (0x527AC0, 0x3272A0, 0x527AB0). Devuelve lo que devuelve esa llamada.
Task init_49ae30(Guest &g) {
    Cpu &c = *g.c;
    g.cycles(10);
    co_await g.invoke(fn::construct_00327000, 0x0049AE58u, dato::reserva_bloques_de_vram, 0, -1, 0);
    li(c, v1, 0x004CC828u);
    li(c, v0, 0x00520000u);
    g.write32(dato::reserva_bloques_de_vram, 0x004CC828u);
    g.cycles(6);
    const std::uint64_t block = co_await g.invoke(fn::operator_new_00100590, 0x0049AE70u, 20u);
    g.cycles(2);
    if (block != 0u) {
        g.cycles(5);
        co_await g.invoke(fn::construct_00327000, 0x0049AE8Cu, block, 0x00100000u, 0, 0);
    }
    g.write32(0x00527AC4u, u32(c.r[v0].d[0]));
    g.cycles(8);
    const std::uint64_t result = co_await g.invoke(fn::push_object_record_onto_global_list_001027D0, 0x0049AEACu, dato::reserva_bloques_de_vram, 0x003272A0u, 0x00527AB0u);
    g.cycles(4);
    co_return result;
}

// FUN_00138590: si el byte +60 no es 0 lo pone en 0 y, para i = 0 y 1, llama a get_pads_00135C90 con los registros como estan
// y a combat_set_entry_byte_64_0013AC40 con (lo devuelto, byte +112 + i, i). Devuelve v0 como quedo.
Task poll_two_138590(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = u32(g.arg(0));
    const std::uint32_t flag = g.read8(base + 60u);
    li(c, v1, flag);
    g.cycles(7);
    if (flag != 0u) {
        g.write8(base + 60u, 0u);
        g.cycles(2);
        for (std::uint32_t i = 0; i < 2u; ++i) {
            if (i != 0u) co_await g.loop(0x001385BCu);
            g.cycles(2);
            const std::uint64_t pads = co_await g.invoke(fn::get_pads_00135C90, 0x001385C4u);
            const std::uint32_t value = g.read8(base + i + 112u);
            g.cycles(7);
            co_await g.invoke(fn::combat_set_entry_byte_64_0013AC40, 0x001385E0u, pads, value, i);
            li(c, v1, i + 1u < 2u ? 1u : 0u);
            g.cycles(5);
        }
        g.cycles(2);
        co_await g.loop(0x001385ACu);
    }
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_00314D90: con a0 distinto de 0 guarda 0x4CBCF0 en +0 y 0x4CBCFC en +4, llama a ee_syscall_delete_semaphore_0010F470 con (palabra +32) y a
// destroy_003210E0 con (a0 + 4, 0). Si los 16 bits bajos de a1 (con signo) son mayores que 0 llama a operator_delete_00100400(a0).
// Devuelve a0.
Task destruct_00314D90(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t object = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    const std::uint32_t base = u32(object);
    g.cycles(7);
    if (object != 0u) {
        const std::uint32_t inner = g.read32(base + 32u);
        li(c, v1, 0x004CBCF0u);
        li(c, v0, 0x004CBCFCu);
        g.write32(base, 0x004CBCF0u);
        g.write32(base + 4u, 0x004CBCFCu);
        g.cycles(8);
        co_await g.invoke(fn::ee_syscall_delete_semaphore_0010F470, 0x00314DCCu, inner);
        g.cycles(3);
        co_await g.invoke(fn::destroy_003210E0, 0x00314DD8u, base + 4u, 0);
        const std::int16_t low = i16(flags & 0xFFFFu);
        g.cycles(4);
        if (low <= 0) {
            g.cycles(5);
            co_return object;
        }
        g.cycles(2);
        co_await g.invoke(fn::operator_delete_00100400, 0x00314DF0u, object);
    }
    g.cycles(6);
    co_return object;
}

// FUN_0031AC70: llama a locked_320b20_003205E0(20); si devolvio distinto de 0 llama a construct_0031BBB0 con (lo devuelto, 0, a0 + 144 o 0 si a0
// es 0, 32) y se queda con lo que devuelve. Llama al metodo +8 de la tabla en +0 de la palabra +8 de ese valor con (esa palabra) y
// a scheduler_enqueue_node_and_wake_thread_00321590 con (lo devuelto, el valor). Devuelve 0.
Task create_31ac70(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t parent = g.arg(0);
    g.cycles(7);
    std::uint64_t holder = co_await g.invoke(fn::locked_320b20_003205E0, 0x0031AC8Cu, 20u);
    g.cycles(3);
    if (holder != 0u) {
        g.cycles(2);
        std::uint64_t owner = parent;
        if (parent != 0u) {
            owner = word(u32(parent) + 144u);
            g.cycles(1);
        }
        g.cycles(4);
        holder = co_await g.invoke(fn::construct_0031BBB0, 0x0031ACB4u, holder, 0, owner, 32u);
        g.cycles(1);
    }
    const std::uint32_t inner = g.read32(u32(holder) + 8u);
    const std::uint32_t method = g.read32(g.read32(inner) + 8u);
    g.cycles(5);
    const std::uint64_t made = co_await g.invoke(method, 0x0031ACCCu, inner);
    g.cycles(3);
    co_await g.invoke(fn::scheduler_enqueue_node_and_wake_thread_00321590, 0x0031ACD8u, made, holder);
    g.cycles(6);
    co_return 0;
}

// FUN_0031C270: llama a object_reset_vector_list_0031C430 con los registros como llegaron. Si la palabra +208 no es 0, para i desde (palabra +16 de su
// palabra +0) - 1 hasta 0 llama a get_array_entry_wrapping_negative_index_003219E0 con (palabra +0 de la palabra +208, i) y al metodo +12 de la tabla en +32 de lo
// devuelto, con (lo devuelto, a0). Devuelve v0 como quedo.
Task call_each_reverse_31c270(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t object = g.arg(0);
    const std::uint32_t base = u32(object);
    g.cycles(6);
    co_await g.invoke(fn::object_reset_vector_list_0031C430, 0x0031C288u);
    const std::uint32_t holder = g.read32(base + 208u);
    li(c, v1, holder);
    g.cycles(3);
    if (holder != 0u) {
        const std::uint32_t count = g.read32(g.read32(holder) + 16u);
        li(c, v1, count);
        g.cycles(4);
        std::int32_t i = i32(count) - 1;
        if (i32(count) > 0) {
            for (;;) {
                const std::uint32_t list = g.read32(g.read32(base + 208u));
                g.cycles(4);
                const std::uint64_t item = co_await g.invoke(fn::get_array_entry_wrapping_negative_index_003219E0, 0x0031C2B4u, list, i);
                const std::uint32_t method = g.read32(g.read32(u32(item) + 32u) + 12u);
                g.cycles(5);
                co_await g.invoke(method, 0x0031C2C8u, item, object);
                li(c, v1, u32(i));
                g.cycles(3);
                if (i <= 0) {
                    g.cycles(1);
                    break;
                }
                --i;
                co_await g.loop(0x0031C2A4u);
            }
        }
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_00134EB0: lee la palabra +16 de 0x511390 + 112 * a0 + 28 * a1. Si es 0 devuelve 99. Si no, llama a pad_lookup_port_slot_buffer_00134C98(a0) y lee
// el byte +112 de lo devuelto: si es 6 y el byte +113 es 2 devuelve 5; en otro caso devuelve el byte +112.
Task lookup_134eb0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t first = g.arg(0);
    const std::uint64_t second = g.arg(1);
    c.r[a2].d[0] = first;
    mmi::mult(c, 1, u32(first), 112u);
    const std::uint32_t row = u32(c.lo.d[1]);
    mmi::mult(c, 0, u32(second), 28u);
    const std::uint32_t column = u32(c.lo.d[0]);
    li(c, a0, column + row);
    const std::uint32_t entry = g.read32(dato::tabla_mandos_puerto_ranura + column + row + 16u);
    li(c, v1, entry);
    g.cycles(14);
    if (entry == 0u) {
        g.cycles(1 + 2);
        co_return 99u;
    }
    g.cycles(2);
    const std::uint64_t record = co_await g.invoke(fn::pad_lookup_port_slot_buffer_00134C98, 0x00134EF0u, first);
    const std::uint32_t at = u32(record);
    c.r[a0].d[0] = record;
    li(c, v1, 6u);
    const std::uint32_t kind = g.read8(at + 112u);
    g.cycles(5);
    if (kind != 6u) {
        g.cycles(2);
        co_return kind;
    }
    const std::uint32_t sub = g.read8(at + 113u);
    li(c, v1, sub);
    g.cycles(4);
    if (sub != 2u) {
        const std::uint32_t again = g.read8(at + 112u);
        g.cycles(2);
        co_return again;
    }
    g.cycles(2 + 2);
    co_return 5u;
}

// FUN_00135E20: con a0 distinto de 0 guarda 0x4B9990 en +56, 0x4B9998 en +20 y 0x4B99A4 en +36, llama a destroy_array_00102030
// con (a0 + 60, destruct_00135EC0, 336, 2) y a task_destruct_00136DC0(a0, 0). Si los 16 bits bajos de a1 (con signo) son mayores que 0
// llama a operator_delete_00100400(a0). Devuelve a0.
Task destruct_00135E20(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t object = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    const std::uint32_t base = u32(object);
    g.cycles(7);
    if (object != 0u) {
        li(c, v1, 0x004B9998u);
        li(c, v0, dato::tv_tarea_lectura_de_mandos);
        g.write32(base + tarea_lectura_de_mandos::tabla_virtual_terciaria, 0x004B9990u);
        g.write32(base + tarea_lectura_de_mandos::tabla_virtual_secundaria, 0x004B9998u);
        g.write32(base + tarea_lectura_de_mandos::tabla_virtual, dato::tv_tarea_lectura_de_mandos);
        g.cycles(15);
        co_await g.invoke(fn::destroy_array_00102030, 0x00135E78u, base + tarea_lectura_de_mandos::arreglo_mandos, 0x00135EC0u, 336u, 2u);
        g.cycles(3);
        co_await g.invoke(fn::task_destruct_00136DC0, 0x00135E84u, object, 0);
        const std::int64_t low = i16(flags & 0xFFFFu);
        c.r[v0].sd[0] = low;
        g.cycles(4);
        if (low > 0) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, 0x00135E9Cu, object);
        }
    }
    g.cycles(6);
    co_return object;
}

// FUN_00137040: con a0 distinto de 0 guarda 0x4B96F0 y despues 0x4B96E0 en +16; si la palabra +0 no es 0 llama a
// operator_delete_array_00100380 con esa palabra - 16; pone en 0 la palabra +0. Si los 16 bits bajos de a1 (con signo) son mayores
// que 0 llama a operator_delete_00100400(a0). Devuelve a0.
Task destruct_00137040(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t object = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    const std::uint32_t base = u32(object);
    g.cycles(7);
    if (object != 0u) {
        g.write32(base + 16u, 0x004B96F0u);
        g.cycles(4);
        g.write32(base + 16u, 0x004B96E0u);
        const std::uint32_t array = g.read32(base);
        li(c, v0, array);
        g.cycles(6);
        if (array != 0u) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_array_00100380, 0x0013708Cu, array - 16u);
        }
        g.write32(base, 0u);
        g.cycles(1);
        const std::int64_t low = i16(flags & 0xFFFFu);
        c.r[v0].sd[0] = low;
        g.cycles(4);
        if (low > 0) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, 0x001370A8u, object);
        }
    }
    g.cycles(6);
    co_return object;
}

// FUN_00135F40: con a0 distinto de 0 guarda 0x4BAC10 en +176 y 0x4BAC20 en +196; llama a camera_view_release_frame_sprite_0015E780 con a0-a1 como llegaron, a
// camera_rig_destroy_00159710(a0 + 784, -1), a destruct_00148A00(a0 + 672, -1) si a0 + 672 no es 0, y a destruct_00317CE0(a0, 0). Si los 16 bits bajos de
// a1 (con signo) son mayores que 0 llama a operator_delete_00100400(a0). Devuelve a0.
Task destruct_00135F40(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t object = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    const std::uint32_t base = u32(object);
    g.cycles(7);
    if (object != 0u) {
        li(c, v1, dato::tv_camara);
        li(c, v0, dato::tv_camara_4bac20);
        g.write32(base + camara_de_television::tabla_virtual, dato::tv_camara);
        g.cycles(7);
        g.write32(base + camara_de_television::tabla_virtual_marco, dato::tv_camara_4bac20);
        co_await g.invoke(fn::camera_view_release_frame_sprite_0015E780, 0x00135F78u);
        g.cycles(3);
        co_await g.invoke(fn::camera_rig_destroy_00159710, 0x00135F84u, base + camara_de_television::soporte_camara, -1);
        li(c, a0, base + 672u);
        g.cycles(3);
        if (base + 672u != 0u) {
            g.cycles(2);
            co_await g.invoke(fn::destruct_00148A00, 0x00135F98u, base + 672u, -1);
        }
        g.cycles(3);
        co_await g.invoke(fn::destruct_00317CE0, 0x00135FA4u, object, 0);
        const std::int64_t low = i16(flags & 0xFFFFu);
        c.r[v0].sd[0] = low;
        g.cycles(4);
        if (low > 0) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, 0x00135FBCu, object);
        }
    }
    g.cycles(6);
    co_return object;
}

// FUN_001365D0: con a0 distinto de 0 guarda 0x4B9650 en +144; si a0 + 240 no es 0 llama a store_table_then_delete_0031C500(a0 + 272, -1) y, si a0 + 240
// sigue sin ser 0, a destroy_00321DF0(a0 + 244, 0); llama a node_list_owner_destroy_0031A1B0(a0, 0). Si los 16 bits bajos de a1 (con signo) son mayores
// que 0 llama a operator_delete_00100400(a0). Devuelve a0.
Task destruct_001365D0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t object = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    const std::uint32_t base = u32(object);
    g.cycles(7);
    if (object != 0u) {
        li(c, v1, dato::tv_camara_vista);
        li(c, v0, base + camara_de_vista::tabla_virtual_miembro);
        g.write32(base + camara_de_vista::tabla_virtual, dato::tv_camara_vista);
        g.cycles(5);
        if (base + camara_de_vista::tabla_virtual_miembro != 0u) {
            g.cycles(3);
            co_await g.invoke(fn::store_table_then_delete_0031C500, 0x0013660Cu, base + camara_de_vista::miembro_con_tabla, -1);
            li(c, v0, base + camara_de_vista::tabla_virtual_miembro);
            g.cycles(3);
            if (base + camara_de_vista::tabla_virtual_miembro != 0u) {
                g.cycles(3);
                co_await g.invoke(fn::destroy_00321DF0, 0x00136624u, base + camara_de_vista::miembro_destruible, 0);
            }
        }
        g.cycles(3);
        co_await g.invoke(fn::node_list_owner_destroy_0031A1B0, 0x00136630u, object, 0);
        const std::int64_t low = i16(flags & 0xFFFFu);
        c.r[v0].sd[0] = low;
        g.cycles(4);
        if (low > 0) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, 0x00136648u, object);
        }
    }
    g.cycles(6);
    co_return object;
}

// FUN_001391D0: suma el float en 0x5116B8 al float +76. Segun los 16 bits +0 (en a1): 2 llama a step_menu_00138D40 y los pone en 0; 1
// llama a step_menu_00138D40; 0 les suma 1; otro valor no hace nada mas. Devuelve v0 como quedo.
Task step_state_1391d0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = u32(g.arg(0));
    c.f[0] = g.read32(0x005116B8u);
    c.f[1] = g.read32(base + 76u);
    li(c, v1, 2u);
    c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
    g.write32(base + 76u, c.f[0]);
    const std::uint32_t state = g.read16(base);
    c.r[a1].d[0] = state;
    g.cycles(12);
    if (state == 2u) {
        g.cycles(2);
        co_await g.invoke(fn::step_menu_00138D40, 0x00139244u);
        g.write16(base, 0u);
        g.cycles(1 + 1 + 3);
        co_return c.r[v0].d[0];
    }
    li(c, v1, 1u);
    g.cycles(3);
    if (state == 1u) {
        g.cycles(2);
        co_await g.invoke(fn::step_menu_00138D40, 0x00139234u);
        g.cycles(2 + 1 + 3);
        co_return c.r[v0].d[0];
    }
    g.cycles(2);
    if (state == 0u) {
        const std::uint32_t next = g.read16(base) + 1u;
        li(c, v1, next);
        g.cycles(4);
        g.write16(base, next & 0xFFFFu);
        g.cycles(1 + 3);
        co_return c.r[v0].d[0];
    }
    g.cycles(2 + 3);
    co_return c.r[v0].d[0];
}

// Comun a los envoltorios de una llamada: gasta `before` ciclos, llama a `target` (vuelve a `back`) con los registros como estan,
// gasta `after` y devuelve v0 como quedo.
Task single_call(Guest &g, std::uint32_t before, std::uint32_t target, std::uint32_t back, std::uint32_t after) {
    Cpu &c = *g.c;
    g.cycles(before);
    co_await g.invoke(target, back);
    g.cycles(after);
    co_return c.r[v0].d[0];
}

// Comun a los envoltorios de dos llamadas con a0 conservado: llama a `first` (vuelve a `back1`) con los registros como llegaron y a
// `second` (vuelve a `back2`) con el a0 de entrada. Devuelve lo que devuelve la segunda.
Task call_pair_same_a0(Guest &g, std::uint32_t first, std::uint32_t back1, std::uint32_t second, std::uint32_t back2) {
    Cpu &c = *g.c;
    const std::uint64_t object = g.arg(0);
    g.cycles(5);
    co_await g.invoke(first, back1);
    g.cycles(2);
    co_await g.invoke(second, back2, object);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_00101F30: llama a engine_run_global_destructor_chain_00102770 con los registros como llegaron.
Task call_102770_101f30(Guest &g) { return single_call(g, 4u, 0x00102770u, 0x00101F40u, 3u); }

// FUN_00102750: llama a FUN_00121888 con los registros como llegaron.
Task call_121888_102750(Guest &g) { return single_call(g, 4u, 0x00121888u, 0x00102760u, 3u); }

// FUN_0013B780: llama a vec3_dot_00323DD0 con los registros como llegaron.
Task call_vec3_dot_0013B780(Guest &g) { return single_call(g, 4u, 0x00323DD0u, 0x0013B790u, 3u); }

// FUN_003D5020: llama a FUN_00076160 con a0 reducido a sus 16 bits bajos.
Task call_76160_3d5020(Guest &g) {
    Cpu &c = *g.c;
    c.r[a0].d[0] &= 0xFFFFull;
    return single_call(g, 4u, 0x00076160u, 0x003D5030u, 4u);
}

// call_save_data_init_0049B440 (entrada de F-0012): llama a save_data_init_00393A50 con a0 = 0x527B80.
Task call_save_data_init_49b440(Guest &g) {
    Cpu &c = *g.c;
    li(c, a0, dato::partida_guardada);
    return single_call(g, 5u, 0x00393A50u, 0x0049B454u, 3u);
}

// FUN_001026C0: llama a la funcion cuya direccion esta en 0x3D3A08, con los registros como llegaron.
Task call_pointer_3d3a08_1026c0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t target = g.read32(0x003D3A08u);
    li(c, v0, target);
    return single_call(g, 6u, target, 0x001026D8u, 3u);
}

// FUN_001026F0: llama a la funcion cuya direccion esta en 0x3D3A00, con los registros como llegaron.
Task call_pointer_3d3a00_1026f0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t target = g.read32(0x003D3A00u);
    li(c, v0, target);
    return single_call(g, 6u, target, 0x00102708u, 3u);
}

// FUN_00102720: igual que call_pointer_3d3a00_001026F0 (llama a la funcion en 0x3D3A00), con retorno propio.
Task call_pointer_3d3a00_102720(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t target = g.read32(0x003D3A00u);
    li(c, v0, target);
    return single_call(g, 6u, target, 0x00102738u, 3u);
}

// FUN_001388D0: llama a menu_list_set_cursor_index_00138900 con a0 = (palabra +12 de a0) + 66 y a1 reducido a sus 16 bits bajos.
Task call_138900_1388d0(Guest &g) {
    Cpu &c = *g.c;
    c.r[a1].d[0] &= 0xFFFFull;
    const std::uint32_t member = g.read32(u32(g.arg(0)) + 12u);
    li(c, v0, member);
    li(c, a0, member + 66u);
    return single_call(g, 6u, 0x00138900u, 0x001388E8u, 3u);
}

// FUN_00274390: llama a maybe_system_init_once_create_object_00314C60 con los registros como llegaron y despues a pool_init_once_with_aligned_buffer_00314AB0 con (40, 128).
Task call_two_00274390(Guest &g) {
    Cpu &c = *g.c;
    g.cycles(4);
    co_await g.invoke(fn::maybe_system_init_once_create_object_00314C60, 0x002743A0u);
    g.cycles(3);
    co_await g.invoke(fn::pool_init_once_with_aligned_buffer_00314AB0, 0x002743ACu, 40u, 128u);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_0031B1C0: llama a lookup_00134EB0 con (palabra +44 de a0, palabra +48 de a0); devuelve 1 si el resultado es 6 y 0 si no.
Task result_is_6_0031B1C0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = u32(g.arg(0));
    const std::uint32_t second = g.read32(base + 48u);
    const std::uint32_t first = g.read32(base + 44u);
    g.cycles(5);
    const std::uint64_t result = co_await g.invoke(fn::lookup_00134EB0, 0x0031B1D4u, first, second);
    g.cycles(5);
    co_return (result ^ 6u) == 0u ? 1u : 0u;
}

// Comun a los envoltorios que liberan un campo: llama a destroy_new_array_00101F90 con (palabra +`offset` de a0, `dtor`),
// despues pone esa palabra en 0. Devuelve v0 como quedo.
Task destroy_field_then_clear(Guest &g, std::uint32_t offset, std::uint32_t dtor, std::uint32_t back) {
    Cpu &c = *g.c;
    const std::uint32_t base = u32(g.arg(0));
    li(c, a0, g.read32(base + offset));
    li(c, a1, dtor);
    g.cycles(8);
    co_await g.invoke(fn::destroy_new_array_00101F90, back);
    g.write32(base + offset, 0u);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_00100230: llama a enter_global_critical_0031F200 con los registros como llegaron, guarda el byte bajo del a0 de entrada en 0x4EE314
// y llama a interrupts_unlock_global_0031F1B0.
Task store_byte_between_calls_00100230(Guest &g) {
    Cpu &c = *g.c;
    const std::uint8_t value = u8(g.arg(0));
    g.cycles(5);
    co_await g.invoke(fn::enter_global_critical_0031F200, 0x00100244u);
    li(c, v0, 0x004F0000u);
    g.cycles(3);
    g.write8(0x004EE314u, value);
    co_await g.invoke(fn::interrupts_unlock_global_0031F1B0, 0x00100250u);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_0031BB10: llama al metodo +16 del objeto en +8 de a0 y devuelve 1.
Task call_member8_method16_return_one_0031BB10(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = g.read32(u32(g.arg(0)) + 8u);
    const std::uint32_t target = g.read32(g.read32(object) + 16u);
    li(c, a0, object);
    g.cycles(7);
    co_await g.invoke(target, 0x0031BB2Cu);
    g.cycles(4);
    co_return 1u;
}

// call_1027d0_00492480 (entrada de F-0012): llama a push_object_record_onto_global_list_001027D0 con (0x4EE310, 0x1006A0, 0x4EE300).
Task call_1027d0_492480(Guest &g) {
    Cpu &c = *g.c;
    li(c, a0, dato::monticulo_principal);
    li(c, a1, 0x001006A0u);
    li(c, a2, 0x004EE300u);
    return single_call(g, 9u, 0x001027D0u, 0x004924A4u, 3u);
}

// FUN_0031B250: llama al metodo +16 de a0 con a1 = 0x479098 y devuelve 1 si el resultado es 0, si no 0.
Task method_16_is_zero_31b250(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t target = g.read32(g.read32(u32(g.arg(0))) + 16u);
    li(c, a1, 0x00479098u);
    g.cycles(7);
    const std::uint64_t result = co_await g.invoke(target, 0x0031B26Cu);
    g.cycles(5);
    co_return result == 0u ? 1u : 0u;
}

// CallFnPtrTable (CallFnPtrTable_00101F50): llama a RunFnPtrTable_00102800 con (fnptr_table_4B9530, fnptr_table_4B9530_end, 0x4DD030, 0x4ED1DC).
Task CallFnPtrTable_00101F50(Guest &g) {
    Cpu &c = *g.c;
    li(c, a0, dato::tabla_constructores_estaticos);
    li(c, a1, 0x004B9610u);
    li(c, a2, 0x004DD030u);
    li(c, a3, 0x004ED1DCu);
    return single_call(g, 11u, 0x00102800u, 0x00101F7Cu, 3u);
}

// FUN_0031B020: guarda a0 en gp - 30264 y a1 en gp - 30260, llama a iop_load_module_without_result_001175B8 con (0x479070, 0, 0) y a maybe_pad_rpc_bind_wait_ready_00134798 con a0 = 0.
Task store_pair_then_call_31b020(Guest &g) {
    Cpu &c = *g.c;
    g.write32(c.r[gp].w[0] - 30264u, u32(g.arg(0)));
    g.write32(c.r[gp].w[0] - 30260u, u32(g.arg(1)));
    li(c, a0, 0x00479070u);
    c.r[a1].d[0] = 0u;
    c.r[a2].d[0] = 0u;
    g.cycles(9);
    co_await g.invoke(fn::iop_load_module_without_result_001175B8, 0x0031B044u);
    g.cycles(2);
    c.r[a0].d[0] = 0u;
    co_await g.invoke(fn::maybe_pad_rpc_bind_wait_ready_00134798, 0x0031B04Cu);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_00136940: si la palabra +32 de a0 no es 0, llama a task_tree_destroy_coroutine_00136980 con ella; despues llama a task_unlink_from_list_and_finalize_00136CF0 con a0.
Task call_136980_if_set_then_136cf0_136940(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t member = g.read32(u32(self) + 32u);
    li(c, a0, member);
    g.cycles(7);
    if (member != 0u) {
        g.cycles(2);
        co_await g.invoke(fn::task_tree_destroy_coroutine_00136980, 0x00136964u);
    }
    g.cycles(2);
    c.r[a0].d[0] = self;
    co_await g.invoke(fn::task_unlink_from_list_and_finalize_00136CF0, 0x0013696Cu);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_00137A40: llama a los metodos +80 y +84 de la tabla en +56 de a0, con a0.
Task call_methods_80_84_137a40(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = u32(self);
    g.cycles(7);
    co_await g.invoke(g.read32(g.read32(base + 56u) + 80u), 0x00137A5Cu);
    const std::uint32_t second = g.read32(g.read32(base + 56u) + 84u);
    c.r[a0].d[0] = self;
    g.cycles(4);
    co_await g.invoke(second, 0x00137A6Cu);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_0031C550: guarda 0x4CC228 en +216 de a0, llama a math3d_construct_matrices_and_vectors_003165B0, pone +208 en 0, llama a object_reset_vector_list_0031C430 con a0
// y devuelve el a0 de entrada.
Task set_table_then_calls_0031C550(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = u32(self);
    li(c, v0, 0x004CC228u);
    g.write32(base + 216u, 0x004CC228u);
    g.cycles(8);
    co_await g.invoke(fn::math3d_construct_matrices_and_vectors_003165B0, 0x0031C570u);
    c.r[a0].d[0] = self;
    g.write32(base + 208u, 0u);
    g.cycles(3);
    co_await g.invoke(fn::object_reset_vector_list_0031C430, 0x0031C57Cu);
    g.cycles(5);
    co_return self;
}

// video_mode_select_003527D0: llama a return_constant_two_002B5760 y guarda en gp - 28620 un 2 si los 16 bits bajos del resultado son 2,
// si no un 1. Devuelve el resultado.
Task video_mode_select_003527D0(Guest &g) {
    Cpu &c = *g.c;
    g.cycles(4);
    const std::uint64_t result = co_await g.invoke(fn::return_constant_two_002B5760, 0x003527E0u);
    c.r[a0].d[0] = result & 0xFFFFull;
    const std::uint32_t mode = (result & 0xFFFFull) == 2u ? 2u : 1u;
    g.cycles(mode == 2u ? 4u : 5u);
    li(c, v1, mode);
    g.write32(c.r[gp].w[0] - gp_::modo_video, mode);
    g.cycles(4);
    co_return result;
}

// Comun a init_object_0049ABA0, init_object_0049ABE0 y init_object_0049AC20 (entradas de F-0012): llama a construct_object_with_sequential_id_0031BAE0 con `object` y despues a
// push_object_record_onto_global_list_001027D0 con (`object`, 0x31BA90, `third`).
Task init_object_pair(Guest &g, std::uint32_t object, std::uint32_t third, std::uint32_t back1, std::uint32_t back2) {
    Cpu &c = *g.c;
    li(c, a0, object);
    g.cycles(5);
    co_await g.invoke(fn::construct_object_with_sequential_id_0031BAE0, back1);
    li(c, a0, object);
    li(c, a1, 0x0031BA90u);
    li(c, a2, third);
    g.cycles(7);
    co_await g.invoke(fn::push_object_record_onto_global_list_001027D0, back2);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// init_object_0049ABA0 (entrada de F-0012): init_object_pair con (0x479090, 0x527788).
Task init_object_49aba0(Guest &g) { return init_object_pair(g, 0x00479090u, 0x00527788u, 0x0049ABB4u, 0x0049ABD0u); }

// init_object_0049ABE0 (entrada de F-0012): init_object_pair con (0x479098, 0x527798).
Task init_object_49abe0(Guest &g) { return init_object_pair(g, 0x00479098u, 0x00527798u, 0x0049ABF4u, 0x0049AC10u); }

// init_object_0049AC20 (entrada de F-0012): init_object_pair con (0x4790A0, 0x5277A8).
Task init_object_49ac20(Guest &g) { return init_object_pair(g, 0x004790A0u, 0x005277A8u, 0x0049AC34u, 0x0049AC50u); }

// FUN_001029A0: si la palabra en a0 y la palabra +8 de a0 no son 0, llama a la funcion en +8 con (palabra en a0, -1).
Task call_pointer_if_set_1029a0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = u32(g.arg(0));
    const std::uint32_t object = g.read32(base);
    li(c, a1, object);
    g.cycles(5);
    if (object != 0u) {
        const std::uint32_t target = g.read32(base + 8u);
        li(c, v1, target);
        g.cycles(3);
        if (target != 0u) {
            c.r[a0].d[0] = c.r[a1].d[0];
            li(c, a1, 0xFFFFFFFFu);
            g.cycles(3);
            co_await g.invoke(target, 0x001029CCu);
        }
    }
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_0031BDE0: llama a get_word_44_via_pointer_68_0031AA60 y get_word_48_via_pointer_68_0031AA50 con a0, despues a entry_is_3ffff_00135780 con (primer resultado, segundo resultado)
// y devuelve 1 si el ultimo resultado es 1, si no 0.
Task result_is_one_31bde0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    g.cycles(5);
    const std::uint64_t first = co_await g.invoke(fn::get_word_44_via_pointer_68_0031AA60, 0x0031BDF4u);
    c.r[a0].d[0] = self;
    g.cycles(3);
    const std::uint64_t second = co_await g.invoke(fn::get_word_48_via_pointer_68_0031AA50, 0x0031BE00u);
    c.r[a0].d[0] = first;
    c.r[a1].d[0] = second;
    g.cycles(3);
    const std::uint64_t result = co_await g.invoke(fn::entry_is_3ffff_00135780, 0x0031BE0Cu);
    g.cycles(6);
    co_return result == 1u ? 1u : 0u;
}

// Comun a init_with_table_0031C090, init_with_table_0031C150 y 0031C210: llama a init_fields_then_method_24_0031AB20 con los registros como llegaron, guarda `kind` en +4 de a1
// y `table` en a0, y devuelve a0.
Task init_with_table(Guest &g, std::uint32_t table, std::uint32_t kind, std::uint32_t back) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t other = u32(g.arg(1));
    g.cycles(7);
    co_await g.invoke(fn::init_fields_then_method_24_0031AB20, back);
    li(c, v1, table);
    g.write32(other + 4u, kind);
    g.write32(u32(self), table);
    g.cycles(11);
    co_return self;
}

// FUN_0031C090: init_with_table con (0x4CC180, 7).
Task init_with_table_31c090(Guest &g) { return init_with_table(g, 0x004CC180u, 7u, 0x0031C0ACu); }

// FUN_0031C150: init_with_table con (0x4CC1D0, 15).
Task init_with_table_31c150(Guest &g) { return init_with_table(g, 0x004CC1D0u, 15u, 0x0031C16Cu); }

// FUN_0031C210: init_with_table con (0x4CC200, 4).
Task init_with_table_31c210(Guest &g) { return init_with_table(g, 0x004CC200u, 4u, 0x0031C22Cu); }

// FUN_0031A9C0: llama a libc_memcpy_00124C08 con (a0 + 4, a0 + 36, 32) y a pad_read_data_interrupts_off_00134D48 con las palabras +44 y +48 del objeto
// en +68 de a0 y a0 + 36; devuelve 1.
Task copy_then_call_134d48_31a9c0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = u32(g.arg(0));
    li(c, a2, 32u);
    li(c, a0, base + 4u);
    li(c, a1, base + 36u);
    g.cycles(8);
    co_await g.invoke(fn::libc_memcpy_00124C08, 0x0031A9E0u);
    const std::uint32_t object = g.read32(base + 68u);
    li(c, v0, object);
    li(c, a0, g.read32(object + 44u));
    li(c, a1, g.read32(object + 48u));
    li(c, a2, base + 36u);
    g.cycles(5);
    co_await g.invoke(fn::pad_read_data_interrupts_off_00134D48, 0x0031A9F4u);
    g.cycles(5);
    co_return 1u;
}

// FUN_0031BE30: llama a get_word_44_via_pointer_68_0031AA60 y get_word_48_via_pointer_68_0031AA50 con a0, despues a character_data_query_field_by_selector_00135290 con (primer resultado, segundo
// resultado, 4, -1) y devuelve 1 si el ultimo resultado no es 0, si no 0.
Task result_nonzero_31be30(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    g.cycles(5);
    const std::uint64_t first = co_await g.invoke(fn::get_word_44_via_pointer_68_0031AA60, 0x0031BE44u);
    c.r[a0].d[0] = self;
    g.cycles(3);
    const std::uint64_t second = co_await g.invoke(fn::get_word_48_via_pointer_68_0031AA50, 0x0031BE50u);
    c.r[a0].d[0] = first;
    c.r[a1].d[0] = second;
    li(c, a2, 4u);
    li(c, a3, 0xFFFFFFFFu);
    g.cycles(5);
    const std::uint64_t result = co_await g.invoke(fn::character_data_query_field_by_selector_00135290, 0x0031BE64u);
    g.cycles(5);
    co_return result != 0u ? 1u : 0u;
}

// FUN_004924B0: guarda 0x004EE364 en 0x004EE360, llama a pointer_array_construct_with_capacity_00321E50(0x004EE364, 4, 0) y despues a
// push_object_record_onto_global_list_001027D0(0x004EE360, 0x00101EC0, 0x004EE348).
Task call_321e50_then_1027d0_4924b0(Guest &g) {
    Cpu &c = *g.c;
    g.write32(0x004EE360u, 0x004EE364u);
    g.cycles(9);
    co_await g.invoke(fn::pointer_array_construct_with_capacity_00321E50, 0x004924D4u, 0x004EE364u, 4u, 0u);
    g.cycles(7);
    co_await g.invoke(fn::push_object_record_onto_global_list_001027D0, 0x004924F0u, 0x004EE360u, 0x00101EC0u, 0x004EE348u);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_004925D0: llama a construct_array_001020B0(0x005116A0, 0x0013F640, 0x0013F430, 44, 3) y despues a
// push_object_record_onto_global_list_001027D0(0, 0x0013F400, 0x00511690).
Task call_1020b0_then_1027d0_4925d0(Guest &g) {
    Cpu &c = *g.c;
    g.cycles(11);
    co_await g.invoke(fn::construct_array_001020B0, 0x004925FCu, dato::nodos_escala_tiempo, 0x0013F640u, 0x0013F430u, 44u, 3u);
    g.cycles(6);
    co_await g.invoke(fn::push_object_record_onto_global_list_001027D0, 0x00492614u, 0u, 0x0013F400u, 0x00511690u);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_001373A0: llama a task_insert_sorted_child_00137400 con los registros como llegaron; despues, en el objeto a1, guarda a0 en +40, 2 en
// +48 y 0 en la media palabra +0, y llama al metodo +72 de la tabla en +56 de ese objeto. Devuelve 1.
Task call_137400_then_method_72_1373a0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t owner = u32(g.arg(0));
    const std::uint64_t object = g.arg(1);
    const std::uint32_t base = u32(object);
    g.cycles(7);
    co_await g.invoke(fn::task_insert_sorted_child_00137400, 0x001373BCu);
    g.write32(base + 40u, owner);
    g.write32(base + 48u, 2u);
    g.write16(base, 0u);
    const std::uint32_t target = g.read32(g.read32(base + 56u) + 72u);
    c.r[a0].d[0] = object;
    g.cycles(8);
    co_await g.invoke(target, 0x001373DCu);
    li(c, v0, 1u);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_00139380: llama a task_finish_state_after_2_frames_0013EE30 con los registros como llegaron. Si devuelve 1, guarda 2 en +0 de a0 y la palabra
// +36 del juego (get_game_001363C0) en +12 de a0.
Task copy_game_field_36_if_13ee30_one_139380(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = u32(g.arg(0));
    g.cycles(5);
    co_await g.invoke(fn::task_finish_state_after_2_frames_0013EE30, 0x00139394u);
    li(c, v1, 1u);
    g.cycles(3);
    if (c.r[v0].d[0] == 1ull) {
        g.write32(self, 2u);
        g.cycles(3);
        co_await g.invoke(fn::get_game_001363C0, 0x001393B4u);
        li(c, v1, g.read32(c.r[v0].w[0] + 36u));
        g.cycles(3);
        g.write32(self + 12u, c.r[v1].w[0]);
        co_await g.loop(0x001393A0u);
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_0031C590: llama a maybe_sif_rpc_init_once_00111EC0(0) y a maybe_iop_heap_bind_rpc_service_00116668; despues pide 4 bytes con operator_new_00100590 y, si no es 0, guarda
// 0x004CC238 en la primera palabra. El resultado queda en gp - 28680.
Task create_object_4cc238_31c590(Guest &g) {
    Cpu &c = *g.c;
    g.cycles(4);
    co_await g.invoke(fn::maybe_sif_rpc_init_once_00111EC0, 0x0031C5A0u, 0u);
    g.cycles(2);
    co_await g.invoke(fn::maybe_iop_heap_bind_rpc_service_00116668, 0x0031C5A8u);
    g.cycles(2);
    co_await g.invoke(fn::operator_new_00100590, 0x0031C5B0u, 4u);
    const std::uint32_t object = c.r[v0].w[0];
    li(c, v1, 0x004D0000u);
    g.cycles(2);
    if (c.r[v0].d[0] != 0ull) {
        li(c, v1, 0x004CC238u);
        g.write32(object, 0x004CC238u);
        g.cycles(2);
    }
    g.write32(c.r[gp].w[0] - 28680u, object);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_0031C620: llama a iop_load_module_without_result_001175B8(0x004790B0, 0, 0); despues pide 4 bytes con operator_new_00100590 y, si no es 0, guarda
// 0x004CC248 en la primera palabra. El resultado queda en gp - 28676.
Task create_object_4cc248_31c620(Guest &g) {
    Cpu &c = *g.c;
    g.cycles(7);
    co_await g.invoke(fn::iop_load_module_without_result_001175B8, 0x0031C63Cu, 0x004790B0u, 0u, 0u);
    g.cycles(2);
    co_await g.invoke(fn::operator_new_00100590, 0x0031C644u, 4u);
    const std::uint32_t object = c.r[v0].w[0];
    li(c, v1, 0x004D0000u);
    g.cycles(2);
    if (c.r[v0].d[0] != 0ull) {
        li(c, v1, 0x004CC248u);
        g.write32(object, 0x004CC248u);
        g.cycles(2);
    }
    g.write32(c.r[gp].w[0] - 28676u, object);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// Comun a game_sequence_construct_0013A8C0, construct_003BD7A0 y 0037CC70: llama a task_construct_00136ED0(a0, 1536) y despues guarda en a0 las tablas `table` en +56,
// `table` + 8 en +20 y `table` + 20 en +36, y 0 en +60 (y en +64 si `clear_64`). Devuelve a0.
Task construct_with_tables(Guest &g, std::uint32_t back, std::uint32_t table, bool clear_64) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = u32(self);
    li(c, a1, 1536u);
    g.cycles(6);
    co_await g.invoke(fn::task_construct_00136ED0, back);
    g.write32(base + pantalla::tabla_virtual, table);
    g.write32(base + 20u, table + 8u);
    g.write32(base + 36u, table + 20u);
    li(c, v1, table + 20u);
    g.write32(base + pantalla::paso, 0u);
    if (clear_64) {
        g.write32(base + 64u, 0u);
    }
    c.r[v0].d[0] = self;
    g.cycles(clear_64 ? 16 : 15);
    co_return c.r[v0].d[0];
}

// game_sequence_construct_0013A8C0: construct_with_tables con la tabla 0x004B98D0; los ceros van a secuenciador::modo y
// secuenciador::pantalla.
Task game_sequence_construct_0013A8C0(Guest &g) { return construct_with_tables(g, 0x0013A8D8u, 0x004B98D0u, true); }

// Comun a store_table_then_delete_00101BD0, store_table_then_delete_00136FF0, store_table_then_delete_001023F0, store_table_then_delete_001377A0, store_table_then_delete_00222B60, store_table_then_delete_0025AA60, store_table_then_delete_0031AAD0, store_table_then_delete_0031AFD0, store_table_then_delete_0031B140, store_table_then_delete_0031BA90, store_table_then_delete_0031C500,
// store_table_then_delete_0031C5D0 y 00324180: con a0 distinto de 0 guarda `table` en a0 + `offset`
// (con `clear_gp` tambien 0 en gp - 29144) y, si los 16 bits bajos de a1 (con signo) son mayores que 0, llama a
// operator_delete_00100400(a0) volviendo a `back`. Devuelve a0; v1 queda en `table`. `null_tail` son los ciclos del final
// cuando a0 es 0 (4 en las de store_table_then_delete_0031AAD0 a store_table_then_delete_00324180, 5 en las demas).
Task store_table_then_delete(Guest &g, std::uint32_t offset, std::uint32_t table, std::uint32_t back, bool clear_gp,
                             int null_tail = 5) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    g.cycles(6);
    if (self != 0u) {
        const std::int64_t low = i16(flags & 0xFFFFu);
        c.r[v0].sd[0] = low;
        li(c, v1, table);
        g.write32(u32(self) + offset, table);
        if (clear_gp) g.write32(c.r[gp].w[0] - 29144u, 0u);
        g.cycles(clear_gp ? 7 : 6);
        if (low > 0) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, back, self);
        }
        c.r[v0].d[0] = self;
        g.cycles(5);
        co_return c.r[v0].d[0];
    }
    c.r[v0].d[0] = self;
    g.cycles(null_tail);
    co_return c.r[v0].d[0];
}

// FUN_00101BD0: store_table_then_delete con 0x004B9610 en +0.
Task store_table_then_delete_00101BD0(Guest &g) { return store_table_then_delete(g, 0u, 0x004B9610u, 0x00101C08u, false); }

// FUN_00136FF0: store_table_then_delete con 0x004B9700 en +12.
Task store_table_then_delete_00136FF0(Guest &g) { return store_table_then_delete(g, 12u, 0x004B9700u, 0x00137028u, false); }

// FUN_001023F0: store_table_then_delete con 0x004B9620 en +0.
Task store_table_then_delete_001023F0(Guest &g) { return store_table_then_delete(g, 0u, 0x004B9620u, 0x00102428u, false); }

// FUN_001377A0: store_table_then_delete con 0x004B9718 en +12 y 0 en gp - 29144.
Task store_table_then_delete_001377A0(Guest &g) { return store_table_then_delete(g, 12u, 0x004B9718u, 0x001377DCu, true); }

// Comun a result_13ee30_is_3_or_0_001393D0 y 0025E300: llama a task_finish_state_after_2_frames_0013EE30 (con el a0 que haya) volviendo a `back`; devuelve 1 si el resultado es 3
// o 0, y 0 si no. v1 queda en 3.
Task result_13ee30_is_3_or_0(Guest &g, std::uint32_t back, int before) {
    Cpu &c = *g.c;
    g.cycles(before);
    const std::uint64_t result = co_await g.invoke(fn::task_finish_state_after_2_frames_0013EE30, back);
    li(c, v1, 3u);
    g.cycles(3);
    if (result != 3u) {
        g.cycles(2);
        if (result != 0u) {
            c.r[v0].d[0] = 0u;
            g.cycles(6);
            co_return c.r[v0].d[0];
        }
    }
    c.r[v0].d[0] = 1u;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_001393D0: result_13ee30_is_3_or_0 con el a0 de entrada.
Task result_13ee30_is_3_or_0_1393d0(Guest &g) { return result_13ee30_is_3_or_0(g, 0x001393E4u, 5); }

// FUN_0031AB20: guarda 0x4CC080 en +0, a1 en +68, 0 en los bytes +72, +5 y +37 y 255 en los bytes +4 y +36 (todo de a0);
// llama al metodo +24 de la tabla en +0 de a0 con a0. Devuelve a0.
Task init_fields_then_method_24_0031AB20(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = u32(self);
    g.write32(base, 0x004CC080u);
    li(c, v0, 255u);
    g.write32(base + 68u, c.r[a1].w[0]);
    g.write8(base + 72u, 0u);
    g.write8(base + 5u, 0u);
    g.write8(base + 4u, 255u);
    g.write8(base + 36u, 255u);
    g.write8(base + 37u, 0u);
    const std::uint32_t method = g.read32(g.read32(base) + 24u);
    g.cycles(17);
    co_await g.invoke(method, 0x0031AB64u);
    c.r[v0].d[0] = self;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// Comun a method_44_then_byte_7_0031BC80, method_44_then_byte_6_0031BCD0, method_44_then_byte_5_0031BD20 y method_44_then_byte_4_0031BD70 (empiezan en `start`): llama al metodo +44 de la tabla en +0 de a0 con a0;
// si devuelve 0 devuelve 128, si no llama a get_address_at_offset_36_0031A740(a0) y devuelve el byte + `offset` de lo que devuelve.
Task method_44_then_byte_of_31a740(Guest &g, std::uint32_t start, std::uint32_t offset) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t method = g.read32(g.read32(u32(self)) + 44u);
    g.cycles(7);
    const std::uint64_t result = co_await g.invoke(method, start + 0x1Cu);
    g.cycles(2);
    c.r[a0].d[0] = self;
    if (result == 0u) {
        g.cycles(2);
        li(c, v0, 128u);
    } else {
        g.cycles(2);
        const std::uint64_t entry = co_await g.invoke(fn::get_address_at_offset_36_0031A740, start + 0x34u);
        c.r[v0].d[0] = g.read8(u32(entry) + offset);
        g.cycles(1);
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_0031BC80: method_44_then_byte_of_31a740 con el byte +7.
Task method_44_then_byte_7_31bc80(Guest &g) { return method_44_then_byte_of_31a740(g, 0x0031BC80u, 7u); }

// FUN_0031BCD0: method_44_then_byte_of_31a740 con el byte +6.
Task method_44_then_byte_6_31bcd0(Guest &g) { return method_44_then_byte_of_31a740(g, 0x0031BCD0u, 6u); }

// FUN_0031BD20: method_44_then_byte_of_31a740 con el byte +5.
Task method_44_then_byte_5_31bd20(Guest &g) { return method_44_then_byte_of_31a740(g, 0x0031BD20u, 5u); }

// FUN_0031BD70: method_44_then_byte_of_31a740 con el byte +4.
Task method_44_then_byte_4_31bd70(Guest &g) { return method_44_then_byte_of_31a740(g, 0x0031BD70u, 4u); }

// FUN_0031AAD0: store_table_then_delete con 0x004CC080 en +0 (4 ciclos al final con a0 = 0).
Task store_table_then_delete_0031AAD0(Guest &g) { return store_table_then_delete(g, 0u, 0x004CC080u, 0x0031AB08u, false, 4); }

// FUN_0031AFD0: store_table_then_delete con 0x004CC110 en +0 (4 ciclos al final con a0 = 0).
Task store_table_then_delete_0031AFD0(Guest &g) { return store_table_then_delete(g, 0u, 0x004CC110u, 0x0031B008u, false, 4); }

// FUN_0031B140: store_table_then_delete con 0x004CC128 en +0 (4 ciclos al final con a0 = 0).
Task store_table_then_delete_0031B140(Guest &g) { return store_table_then_delete(g, 0u, 0x004CC128u, 0x0031B178u, false, 4); }

// FUN_0031BA90: store_table_then_delete con 0x004CC160 en +0 (4 ciclos al final con a0 = 0).
Task store_table_then_delete_0031BA90(Guest &g) { return store_table_then_delete(g, 0u, 0x004CC160u, 0x0031BAC8u, false, 4); }

// FUN_0031C500: store_table_then_delete con 0x004CC228 en +216 (4 ciclos al final con a0 = 0).
Task store_table_then_delete_0031C500(Guest &g) { return store_table_then_delete(g, 216u, 0x004CC228u, 0x0031C538u, false, 4); }

// FUN_0031C5D0: store_table_then_delete con 0x004CC238 en +0 (4 ciclos al final con a0 = 0).
Task store_table_then_delete_0031C5D0(Guest &g) { return store_table_then_delete(g, 0u, 0x004CC238u, 0x0031C608u, false, 4); }

// FUN_00324180: store_table_then_delete con 0x004CC6D0 en +0 (4 ciclos al final con a0 = 0).
Task store_table_then_delete_00324180(Guest &g) { return store_table_then_delete(g, 0u, 0x004CC6D0u, 0x003241B8u, false, 4); }

// FUN_00498CA0: llama a construct_00321140(0x00512E60); guarda 0x004CAE10 en 0x00512E60, 0 en 0x00512E68 y 3 en 0x00512E6C;
// despues llama a push_object_record_onto_global_list_001027D0(0x00512E60, 0x00274430, 0x00512E50).
Task init_global_512e60_498ca0(Guest &g) {
    Cpu &c = *g.c;
    g.cycles(5);
    co_await g.invoke(fn::construct_00321140, 0x00498CB4u, 0x00512E60u);
    li(c, v1, 3u);
    li(c, v0, 0x00510000u);
    g.write32(0x00512E60u, 0x004CAE10u);
    g.write32(0x00512E68u, 0u);
    g.write32(0x00512E6Cu, 3u);
    g.cycles(16);
    co_await g.invoke(fn::push_object_record_onto_global_list_001027D0, 0x00498CF4u, 0x00512E60u, 0x00274430u, 0x00512E50u);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_00498D80: llama a construct_00314E10(0x00527370) y a push_object_record_onto_global_list_001027D0(0x00527370, 0x00314D90, 0x00527358); guarda 0 en
// 0x005273D0 y llama a push_object_record_onto_global_list_001027D0(0x005273C0, 0x00314B60, 0x005273B0).
Task init_globals_527370_498d80(Guest &g) {
    Cpu &c = *g.c;
    g.cycles(5);
    co_await g.invoke(fn::construct_00314E10, 0x00498D94u, 0x00527370u);
    g.cycles(7);
    co_await g.invoke(fn::push_object_record_onto_global_list_001027D0, 0x00498DB0u, 0x00527370u, 0x00314D90u, 0x00527358u);
    li(c, v0, 0x00520000u);
    g.write32(0x005273D0u, 0u);
    g.cycles(9);
    co_await g.invoke(fn::push_object_record_onto_global_list_001027D0, 0x00498DD4u, 0x005273C0u, 0x00314B60u, 0x005273B0u);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_0049AB30: guarda 0x0052776C en 0x00527760 y en 0x00527768; llama a pointer_array_construct_with_capacity_00321E50(0x0052776C, 2, 0); guarda 0 en
// 0x00527764 y llama a push_object_record_onto_global_list_001027D0(0x00527760, 0x0031B070, 0x00527750).
Task init_global_527760_49ab30(Guest &g) {
    Cpu &c = *g.c;
    g.write32(0x00527760u, 0x0052776Cu);
    li(c, v0, 0x00520000u);
    g.write32(0x00527768u, 0x0052776Cu);
    g.cycles(14);
    co_await g.invoke(fn::pointer_array_construct_with_capacity_00321E50, 0x0049AB68u, 0x0052776Cu, 2u, 0u);
    g.write32(0x00527764u, 0u);
    g.cycles(7);
    co_await g.invoke(fn::push_object_record_onto_global_list_001027D0, 0x0049AB84u, 0x00527760u, 0x0031B070u, 0x00527750u);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_0013B820: llama a maybe_get_global_config_block_pointer_00359190(a0) y despues a pad_record_word_60_is_nonzero_00359360(resultado, media palabra con signo en +0 de a0); si da
// distinto de 0 y la palabra en +328 de a0 no es 0, llama a get_byte_at_14_00329460 con esa palabra y devuelve su resultado; si no,
// devuelve 0.
Task call_359360_then_329460_13b820(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = u32(g.arg(0));
    g.cycles(5);
    const std::uint64_t first = co_await g.invoke(fn::maybe_get_global_config_block_pointer_00359190, 0x0013B834u);
    c.r[a1].sd[0] = i16(g.read16(base));
    c.r[a0].d[0] = first;
    g.cycles(3);
    const std::uint64_t found = co_await g.invoke(fn::pad_record_word_60_is_nonzero_00359360, 0x0013B840u);
    g.cycles(2);
    if (found != 0u) {
        const std::uint32_t member = g.read32(base + 328u);
        li(c, a0, member);
        g.cycles(3);
        if (member != 0u) {
            g.cycles(2);
            co_await g.invoke(fn::get_byte_at_14_00329460, 0x0013B85Cu);
            g.cycles(5);
            co_return c.r[v0].d[0];
        }
    }
    c.r[v0].d[0] = 0u;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_0031B1F0: si la palabra en +52 de a0 es 0 devuelve 0; si no, llama al metodo +20 de su tabla (en +0) y despues al
// metodo +12 de la tabla del resultado con (resultado, a1).
Task method_20_then_method_12_31b1f0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = u32(g.arg(0));
    const std::uint64_t arg1 = g.arg(1);
    const std::uint32_t member = g.read32(base + 52u);
    li(c, a0, member);
    g.cycles(6);
    if (member == 0u) {
        g.cycles(2);
        c.r[v0].d[0] = 0u;
    } else {
        const std::uint32_t method = g.read32(g.read32(member) + 20u);
        g.cycles(4);
        const std::uint64_t got = co_await g.invoke(method, 0x0031B220u);
        const std::uint32_t next = g.read32(g.read32(u32(got)) + 12u);
        c.r[a1].d[0] = arg1;
        c.r[a0].d[0] = got;
        g.cycles(5);
        co_await g.invoke(next, 0x0031B234u);
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_004926E0: escribe 1.0f en sp+16, sp+20, sp+24 y sp+28; llama a construct_00329C10(0x004661F0, sp+16); guarda 0x004BD7D0
// en 0x00466210 y llama a push_object_record_onto_global_list_001027D0(0x004661F0, 0x00198720, 0x00512C30).
Task init_global_4661f0_4926e0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t frame = c.r[sp].w[0];
    li(c, v0, f32(1.0f));
    g.write32(frame + 16u, f32(1.0f));
    g.write32(frame + 20u, f32(1.0f));
    g.write32(frame + 24u, f32(1.0f));
    g.write32(frame + 28u, f32(1.0f));
    g.cycles(11);
    co_await g.invoke(fn::construct_00329C10, 0x0049270Cu, 0x004661F0u, frame + 16u);
    li(c, v1, dato::tv_bloque_vec4_secundaria);
    li(c, v0, 0x00460000u);
    g.write32(0x00466210u, dato::tv_bloque_vec4_secundaria);
    g.cycles(11);
    co_await g.invoke(fn::push_object_record_onto_global_list_001027D0, 0x00492738u, 0x004661F0u, 0x00198720u, 0x00512C30u);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_00274430: con a0 distinto de 0 guarda 0x004CAE10 en +0 de a0, llama a destroy_003210E0(a0, 0) y, si los 16 bits bajos de
// a1 (con signo) son mayores que 0, llama a operator_delete_00100400(a0). Devuelve a0.
Task store_table_then_3210e0_then_delete_274430(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    g.cycles(7);
    if (self != 0u) {
        li(c, v0, 0x004CAE10u);
        g.write32(u32(self), 0x004CAE10u);
        g.cycles(5);
        co_await g.invoke(fn::destroy_003210E0, 0x00274460u, self, 0u);
        const std::int64_t low = i16(flags & 0xFFFFu);
        c.r[v0].sd[0] = low;
        g.cycles(4);
        if (low > 0) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, 0x00274478u, self);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_0031BC20: llama al metodo +48 de la tabla en +0 de a0; si devuelve 0 devuelve 0; si no, llama a get_address_at_offset_36_0031A740(a0) y
// devuelve el byte en resultado + a1.
Task method_48_then_byte_of_31a740_31bc20(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t index = u32(g.arg(1));
    const std::uint32_t method = g.read32(g.read32(u32(self)) + 48u);
    g.cycles(9);
    const std::uint64_t ok = co_await g.invoke(method, 0x0031BC44u);
    g.cycles(2);
    c.r[a0].d[0] = self;
    if (ok == 0u) {
        g.cycles(2);
        c.r[v0].d[0] = 0u;
    } else {
        g.cycles(2);
        const std::uint64_t table = co_await g.invoke(fn::get_address_at_offset_36_0031A740, 0x0031BC5Cu);
        c.r[v0].d[0] = g.read8(u32(table) + index);
        g.cycles(2);
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_0013A080: con a0 distinto de 0 guarda 0x004BA650 en +16 de a0, llama a clear_fields_then_154ca0_00154110(a0) y a
// file_request_destruct_00154CD0(a0, 0) y, si los 16 bits bajos de a1 (con signo) son mayores que 0, llama a
// operator_delete_00100400(a0). Devuelve a0.
Task store_table_then_154110_then_delete_13a080(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    g.cycles(7);
    if (self != 0u) {
        li(c, v0, dato::tv_peticion_archivo);
        g.write32(u32(self) + 16u, dato::tv_peticion_archivo);
        g.cycles(4);
        co_await g.invoke(fn::clear_fields_then_154ca0_00154110, 0x0013A0ACu, self);
        g.cycles(3);
        co_await g.invoke(fn::file_request_destruct_00154CD0, 0x0013A0B8u, self, 0u);
        const std::int64_t low = i16(flags & 0xFFFFu);
        c.r[v0].sd[0] = low;
        g.cycles(4);
        if (low > 0) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, 0x0013A0D0u, self);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// Comun a store_table_call_method_then_delete_00138730, store_table_call_method_then_delete_0013A0F0, store_table_call_method_then_delete_00367600, store_table_call_method_then_delete_00369090 y 003AF460: con a0 distinto de 0 guarda `table` en a0 + `offset` y llama
// al metodo `method` de esa tabla con a0; con `clear_head` pone en 0 la palabra +0 de a0. Si los 16 bits bajos de a1 (con
// signo) son mayores que 0, llama a operator_delete_00100400(a0). Devuelve a0.
Task store_table_call_method_then_delete(Guest &g, std::uint32_t offset, std::uint32_t table, std::uint32_t method,
                                         std::uint32_t back_method, std::uint32_t back_delete, bool clear_head = false) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    g.cycles(7);
    if (self != 0u) {
        const std::uint32_t base = u32(self);
        li(c, v0, table);
        g.write32(base + offset, table);
        const std::uint32_t target = g.read32(g.read32(base + offset) + method);
        g.cycles(7);
        co_await g.invoke(target, back_method, self);
        const std::int64_t low = i16(flags & 0xFFFFu);
        c.r[v0].sd[0] = low;
        if (clear_head) g.write32(base, 0u);
        g.cycles(4);
        if (low > 0) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, back_delete, self);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_00138730: store_table_call_method_then_delete con 0x004B99F0 en +16 y metodo +12.
Task store_table_call_method_then_delete_00138730(Guest &g) {
    return store_table_call_method_then_delete(g, 16u, dato::tv_objeto_base_desmontable, 12u, 0x00138768u, 0x00138780u);
}

// FUN_0013A0F0: store_table_call_method_then_delete con 0x004D0890 en +1144 y metodo +16.
Task store_table_call_method_then_delete_0013A0F0(Guest &g) {
    return store_table_call_method_then_delete(g, 1144u, dato::tv_estado_tarjeta_memoria, 16u, 0x0013A128u, 0x0013A140u);
}

// Comun a store_two_tables_then_delete_00103090 y 0025AA00: con a0 distinto de 0 guarda `first` y despues `second` en a0 + `offset`; si los 16 bits
// bajos de a1 (con signo) son mayores que 0, llama a operator_delete_00100400(a0). Devuelve a0.
Task store_two_tables_then_delete(Guest &g, std::uint32_t offset, std::uint32_t first, std::uint32_t second,
                                  std::uint32_t back) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    g.cycles(6);
    if (self != 0u) {
        const std::uint32_t base = u32(self);
        g.write32(base + offset, first);
        g.write32(base + offset, second);
        li(c, v0, second);
        g.cycles(7);
        const std::int64_t low = i16(flags & 0xFFFFu);
        c.r[v0].sd[0] = low;
        g.cycles(4);
        if (low > 0) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, back, self);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_00103090: store_two_tables_then_delete con 0x004B9630 y 0x004B9620 en +0.
Task store_two_tables_then_delete_00103090(Guest &g) {
    return store_two_tables_then_delete(g, 0u, 0x004B9630u, 0x004B9620u, 0x001030DCu);
}

// FUN_001362E0: con a0 distinto de 0 llama a store_table_then_delete_0031C500(a0 + 32, -1) y a destroy_00321DF0(a0 + 4, 0); si los 16 bits bajos
// de a1 (con signo) son mayores que 0, llama a operator_delete_00100400(a0). Devuelve a0.
Task release_parts_then_delete_1362e0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    g.cycles(7);
    if (self != 0u) {
        const std::uint32_t base = u32(self);
        g.cycles(3);
        co_await g.invoke(fn::store_table_then_delete_0031C500, 0x00136308u, base + 32u, 0xFFFFFFFFu);
        g.cycles(2);
        if (self != 0u) {
            g.cycles(3);
            co_await g.invoke(fn::destroy_00321DF0, 0x0013631Cu, base + 4u, 0u);
        }
        const std::int64_t low = i16(flags & 0xFFFFu);
        c.r[v0].sd[0] = low;
        g.cycles(4);
        if (low > 0) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, 0x00136334u, self);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_00135FE0: si la palabra en a0 es 0, crea con operator_new_00100590(52) un objeto, lo inicializa con file_request_init_0025CC90
// (si no es 0), lo guarda en a0 y llama a file_load_6058_and_build_arrays_0025CBB0 con el.
Task create_object_if_empty_00135FE0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t holder = u32(g.arg(0));
    const std::uint32_t current = g.read32(holder);
    li(c, v1, current);
    g.cycles(7);
    if (current != 0u) {
        g.cycles(2);
        g.cycles(4);
        co_return c.r[v0].d[0];
    }
    g.cycles(2);
    const std::uint64_t made = co_await g.invoke(fn::operator_new_00100590, 0x0013600Cu, 52u);
    g.cycles(2);
    if (made != 0u) {
        g.cycles(2);
        co_await g.invoke(fn::file_request_init_0025CC90, 0x0013601Cu, made);
    }
    g.write32(holder, u32(made));
    g.cycles(3);
    co_await g.invoke(fn::file_load_6058_and_build_arrays_0025CBB0, 0x00136028u, g.read32(holder));
    g.cycles(2);
    co_await g.loop(0x00135FFCu);
    g.cycles(2);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// Comun a store_table_then_31aad0_then_delete_0031C030, store_table_then_31aad0_then_delete_0031C0F0 y 0031C1B0: con a0 distinto de 0 guarda `table` en +0 de a0 y llama a
// store_table_then_delete_0031AAD0(a0, 0); si los 16 bits bajos de a1 (con signo) son mayores que 0, llama a
// operator_delete_00100400(a0). Devuelve a0.
Task store_table_then_31aad0_then_delete(Guest &g, std::uint32_t table, std::uint32_t back_call, std::uint32_t back_delete) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    g.cycles(7);
    if (self != 0u) {
        li(c, v0, table);
        g.write32(u32(self), table);
        g.cycles(5);
        co_await g.invoke(fn::store_table_then_delete_0031AAD0, back_call, self, 0u);
        const std::int64_t low = i16(flags & 0xFFFFu);
        c.r[v0].sd[0] = low;
        g.cycles(4);
        if (low <= 0) {
            c.r[v0].d[0] = self;
            g.cycles(5);
            co_return c.r[v0].d[0];
        }
        g.cycles(2);
        co_await g.invoke(fn::operator_delete_00100400, back_delete, self);
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_0031C030: store_table_then_31aad0_then_delete con 0x004CC180.
Task store_table_then_31aad0_then_delete_31c030(Guest &g) {
    return store_table_then_31aad0_then_delete(g, 0x004CC180u, 0x0031C060u, 0x0031C078u);
}

// FUN_0031C0F0: store_table_then_31aad0_then_delete con 0x004CC1D0.
Task store_table_then_31aad0_then_delete_31c0f0(Guest &g) {
    return store_table_then_31aad0_then_delete(g, 0x004CC1D0u, 0x0031C120u, 0x0031C138u);
}

// FUN_0031C1B0: store_table_then_31aad0_then_delete con 0x004CC200.
Task store_table_then_31aad0_then_delete_31c1b0(Guest &g) {
    return store_table_then_31aad0_then_delete(g, 0x004CC200u, 0x0031C1E0u, 0x0031C1F8u);
}

// FUN_003240B0: con a0 distinto de 0 guarda 0x004CC6F0 en +8 de a0 y llama a operator_delete_array_00100380 con la palabra
// en +0 de a0; si los 16 bits bajos de a1 (con signo) son mayores que 0, llama a operator_delete_00100400(a0). Devuelve a0.
Task store_table_then_delete_array_then_delete_003240B0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    g.cycles(7);
    if (self != 0u) {
        const std::uint32_t base = u32(self);
        const std::uint32_t array = g.read32(base);
        li(c, v0, 0x004CC6F0u);
        g.write32(base + 8u, 0x004CC6F0u);
        g.cycles(5);
        co_await g.invoke(fn::operator_delete_array_00100380, 0x003240E0u, array);
        const std::int64_t low = i16(flags & 0xFFFFu);
        c.r[v0].sd[0] = low;
        g.cycles(4);
        if (low <= 0) {
            c.r[v0].d[0] = self;
            g.cycles(5);
            co_return c.r[v0].d[0];
        }
        g.cycles(2);
        co_await g.invoke(fn::operator_delete_00100400, 0x003240F8u, self);
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// Comun a call_321df0_then_delete_00101EC0 y FUN_00136350: si a0 no es 0 y a1 no es 0, llama a destroy_00321DF0 con a0+4 y a1 = 0; despues, si
// la media palabra baja de a1 (con signo) es > 0, llama a operator_delete_00100400 con a0. Devuelve a0.
Task call_321df0_then_delete(Guest &g, std::uint32_t back_call, std::uint32_t join, std::uint32_t back_delete) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t flags = c.r[a1].d[0];
    g.cycles(7);
    if (self != 0u) {
        g.cycles(2);
        if (flags != 0u) {
            g.cycles(3);
            co_await g.invoke(fn::destroy_00321DF0, back_call, u32(self) + 4u, 0u);
            g.cycles(2);
            co_await g.loop(join);
        } else {
            g.cycles(1);
        }
        const std::int64_t low = i16(flags & 0xFFFFu);
        c.r[v0].sd[0] = low;
        g.cycles(3);
        if (low > 0) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, back_delete, self);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_00101EC0: call_321df0_then_delete.
Task call_321df0_then_delete_101ec0(Guest &g) { return call_321df0_then_delete(g, 0x00101F10u, 0x00101EE8u, 0x00101EFCu); }

// FUN_00136350: call_321df0_then_delete.
Task call_321df0_then_delete_136350(Guest &g) { return call_321df0_then_delete(g, 0x001363A0u, 0x00136378u, 0x0013638Cu); }

// FUN_0031BB40: si a0 no es 0, escribe 0x4D0000-16016 en +0 y llama a destroy_003207E0 con a1 = 0; despues, si la media
// palabra baja de a1 de entrada (con signo) es > 0, llama a locked_320850_003205A0 con a1 = 20. Devuelve a0.
Task store_table_then_3207e0_3205a0_31bb40(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::int16_t low = i16(c.r[a1].d[0] & 0xFFFFu);
    g.cycles(7);
    if (self != 0u) {
        li(c, v0, 0x004D0000u - 16016u);
        c.r[a1].d[0] = 0u;
        g.cycles(5);
        g.write32(u32(self), 0x004D0000u - 16016u);
        co_await g.invoke(fn::destroy_003207E0, 0x0031BB70u);
        g.cycles(4);
        c.r[v0].d[0] = self;
        if (low <= 0) {
            g.cycles(5);
            co_return c.r[v0].d[0];
        }
        c.r[a0].d[0] = self;
        g.cycles(3);
        li(c, a1, 20u);
        co_await g.invoke(fn::locked_320850_003205A0, 0x0031BB8Cu);
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_0031B070: si a0 no es 0: si a1 no es 0 llama a destroy_00321DF0 con (a0+12, 0); despues, si la media palabra baja
// de a1 (con signo) es > 0, llama a operator_delete_00100400 con a0. Devuelve a0.
Task call_321df0_then_delete_31b070(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t flag = c.r[a1].d[0];
    g.cycles(7);
    if (self != 0u) {
        g.cycles(2);
        li(c, a0, u32(self) + 12u);
        if (flag != 0u) {
            g.cycles(2);
            co_await g.invoke(fn::destroy_00321DF0, 0x0031B0C0u, u32(self) + 12u, 0u);
            g.cycles(2);
            co_await g.loop(0x0031B098u);
        } else {
            g.cycles(1);
        }
        c.r[v0].sd[0] = i16(flag & 0xFFFFu);
        g.cycles(3);
        const bool keep = c.r[v0].sd[0] <= 0;
        c.r[v0].d[0] = self;
        if (keep) {
            g.cycles(6);
            co_return c.r[v0].d[0];
        }
        g.cycles(2);
        co_await g.invoke(fn::operator_delete_00100400, 0x0031B0ACu, self);
    }
    c.r[v0].d[0] = self;
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_001387E0: si la media palabra baja de a1 (con signo) no es 0, escribe a0+12 en +0 y a0+48 en +4, llama a
// construct_object_clear_fields_set_table_0013EF40 con a0+12 y a construct_00319160 con (a0+48, 1). Escribe 0x4C0000-26592 en +8; en el objeto +0 escribe
// 0x4C0000-26564 en +16 y su distancia a a0+12 en +20; en el objeto +4 escribe 0x4C0000-26528 en +144 y su distancia a
// a0+48 en +416. Devuelve a0.
Task construct_1387e0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = u32(self);
    c.r[v0].sd[0] = i16(c.r[a1].d[0] & 0xFFFFu);
    g.cycles(9);
    if (c.r[v0].d[0] != 0u) {
        li(c, v0, base + 48u);
        g.write32(base, base + 12u);
        g.cycles(5);
        g.write32(base + 4u, base + 48u);
        co_await g.invoke(fn::construct_object_clear_fields_set_table_0013EF40, 0x0013886Cu, base + 12u);
        g.cycles(3);
        co_await g.invoke(fn::construct_00319160, 0x00138878u, base + 48u, 1u);
        g.cycles(2);
        co_await g.loop(0x00138804u);
    }
    li(c, a3, 0x004C0000u - 26564u);
    li(c, a2, 0x004C0000u - 26528u);
    g.write32(base + 8u, 0x004C0000u - 26592u);
    li(c, v1, base + 48u);
    c.r[v0].d[0] = self;
    g.write32(g.read32(base) + 16u, 0x004C0000u - 26564u);
    g.write32(g.read32(base + 4u) + 144u, 0x004C0000u - 26528u);
    const std::uint32_t first = g.read32(base);
    li(c, a1, first);
    g.write32(first + 20u, base + 12u - first);
    const std::uint32_t second = g.read32(base + 4u);
    li(c, a0, second);
    li(c, v1, base + 48u - second);
    g.cycles(21);
    g.write32(second + 416u, base + 48u - second);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_0049AFC0: llama a video_mode_screen_height_003526C0 y guarda en 0x00479278 el float (0 + f0) - 2.0 * (float en
// 0x0040D3A8).
Task call_3526c0_then_store_49afc0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t two = 0x40000000u;
    c.r[v0].sd[0] = i32(0x00410000u);
    g.cycles(10);
    const std::uint32_t factor = g.read32(0x00410000u - 11352u);
    co_await g.invoke(fn::video_mode_screen_height_003526C0, 0x0049AFE8u);
    c.r[v1].sd[0] = i32(0x00480000u);
    c.facc = fp::ee::add(c.fcr31, 0u, c.f[0]);
    c.f[0] = fp::ee::msub(c.fcr31, c.facc, two, factor);
    g.write32(0x00480000u - 28040u, c.f[0]);
    g.cycles(10);
    co_return c.r[v0].d[0];
}

// FUN_002743C0: llama en orden a create_object_4cc238_0031C590, engine_boot_init_system_and_modules_00101DA0, create_object_4cc248_0031C620, store_pair_then_call_0031B020(2, 1, 0), call_1175b8_ok_001CCD90,
// sound_load_libsd_adxi_modules_00314D50(1), sound_load_ssd_modules_001CCC70, iop_load_card_and_pad_modules_003AE5A0 y node_pool_create_global_root_00320620.
Task call_chain_002743C0(Guest &g) {
    Cpu &c = *g.c;
    g.cycles(4);
    co_await g.invoke(fn::create_object_4cc238_0031C590, 0x002743D0u);
    g.cycles(2);
    co_await g.invoke(fn::engine_boot_init_system_and_modules_00101DA0, 0x002743D8u);
    g.cycles(2);
    co_await g.invoke(fn::create_object_4cc248_0031C620, 0x002743E0u);
    g.cycles(4);
    co_await g.invoke(fn::store_pair_then_call_0031B020, 0x002743F0u, 2u, 1u, 0u);
    g.cycles(2);
    co_await g.invoke(fn::call_1175b8_ok_001CCD90, 0x002743F8u);
    g.cycles(2);
    co_await g.invoke(fn::sound_load_libsd_adxi_modules_00314D50, 0x00274400u, 1u);
    g.cycles(2);
    co_await g.invoke(fn::sound_load_ssd_modules_001CCC70, 0x00274408u);
    g.cycles(2);
    co_await g.invoke(fn::iop_load_card_and_pad_modules_003AE5A0, 0x00274410u);
    g.cycles(2);
    co_await g.invoke(fn::node_pool_create_global_root_00320620, 0x00274418u);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_0031ACF0: si a2 + a1 * (palabra +156) es mayor (con signo) que la palabra +16 del objeto en 0x00527760, devuelve 0;
// si no, llama a get_array_entry_wrapping_negative_index_003219E0 con la palabra en 0x00527768.
Task check_limit_then_call_3219e0_31acf0(Guest &g) {
    Cpu &c = *g.c;
    li(c, v0, g.read32(c.r[a0].w[0] + 156u));
    mmi::mult(c, 0, c.r[a1].w[0], c.r[v0].w[0]);
    c.r[v1].d[0] = c.lo.d[0];
    li(c, a1, c.r[a2].w[0] + c.r[v1].w[0]);
    li(c, v0, g.read32(g.read32(0x00520000u + 30560u) + 16u));
    const bool below = c.r[v0].sd[0] < c.r[a1].sd[0];
    g.cycles(11);
    c.r[v0].sd[0] = i32(0x00520000u);
    if (!below) {
        g.cycles(2);
        co_await g.invoke(fn::get_array_entry_wrapping_negative_index_003219E0, 0x0031AD30u, g.read32(0x00520000u + 30568u));
        g.cycles(2);
        co_await g.loop(0x0031AD20u);
    } else {
        c.r[v0].d[0] = 0u;
        g.cycles(1);
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_00135780: si la palabra +16 de 0x511390 + 112 * a0 + 28 * a1 es 0 devuelve 0; si no, llama a character_data_pack_four_bytes_00135618(a0, a1)
// y devuelve 1 si lo devuelto es 0x3FFFF.
Task entry_is_3ffff_135780(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t first = g.arg(0);
    const std::uint64_t second = g.arg(1);
    c.r[a2].d[0] = first;
    li(c, v1, 112u);
    li(c, a0, 28u);
    mmi::mult(c, 1, u32(first), 112u);
    const std::uint32_t row = u32(c.lo.d[1]);
    mmi::mult(c, 0, u32(second), 28u);
    const std::uint32_t column = u32(c.lo.d[0]);
    li(c, a0, column + row);
    li(c, v1, g.read32(dato::tabla_mandos_puerto_ranura + column + row + 16u));
    g.cycles(14);
    c.r[v0].d[0] = 0u;
    if (c.r[v1].d[0] != 0u) {
        g.cycles(2);
        const std::uint64_t got = co_await g.invoke(fn::character_data_pack_four_bytes_00135618, 0x001357C0u, first);
        c.r[v1].d[0] = word(0x0003FFFFu);
        c.r[v0].d[0] = (got ^ c.r[v1].d[0]) == 0u ? 1u : 0u;
        g.cycles(4);
    }
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_00100DD0: suma lo que devuelven math_round_up_to_multiple_00101BB0(32, 64) y math_round_up_to_multiple_00101BB0(a1, 64), llama a memory_alloc_search_free_coroutine_00100E80 con (a0, suma, a3)
// y a memory_alloc_block_split_coroutine_00100B20 con (a0, lo devuelto, suma, a2, a3); guarda t0 y t1 en +24 y +28 de lo devuelto y devuelve su
// palabra +20.
Task call_100e80_100b20_100dd0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t first = c.r[a0].d[0];
    const std::uint64_t second = c.r[a1].d[0];
    const std::uint64_t third = c.r[a2].d[0];
    const std::uint64_t fourth = c.r[a3].d[0];
    const std::uint64_t fifth = c.r[t0].d[0];
    const std::uint64_t sixth = c.r[t1].d[0];
    g.cycles(17);
    const std::uint64_t head = co_await g.invoke(fn::math_round_up_to_multiple_00101BB0, 0x00100E14u, 32u, 64u);
    g.cycles(4);
    const std::uint64_t body = co_await g.invoke(fn::math_round_up_to_multiple_00101BB0, 0x00100E24u, second, 64u);
    const std::uint64_t total = word(u32(head) + u32(body));
    g.cycles(5);
    const std::uint64_t made = co_await g.invoke(fn::memory_alloc_search_free_coroutine_00100E80, 0x00100E38u, first, total, fourth);
    g.cycles(6);
    const std::uint64_t result = co_await g.invoke(fn::memory_alloc_block_split_coroutine_00100B20, 0x00100E50u, first, made, total, third, fourth);
    const std::uint32_t at = u32(result);
    g.write32(at + 24u, u32(fifth));
    g.write32(at + 28u, u32(sixth));
    li(c, v0, g.read32(at + 20u));
    g.cycles(12);
    co_return c.r[v0].d[0];
}

// FUN_0013B880: llama a maybe_get_global_config_block_pointer_00359190 y a pad_record_word_60_is_nonzero_00359360 con (lo devuelto, media palabra +0 de a0 con signo). Si devuelve
// distinto de 0 y la palabra +328 no es 0: guarda f12 en +324 y llama a pad_actuator_set_byte_one_send_00329470 con (palabra +328, a1 & 0xFF).
// Si a1 no es 0, llama a pad_record_word_60_is_nonzero_00359360 con (0x527B90, media palabra +0) y, si devuelve distinto de 0, a pad_actuator_send_if_not_pending_00329590
// con la palabra +328; si a1 es 0, llama a pad_actuator_stop_and_clear_flag_00329530 con la palabra +328.
Task call_329470_by_flag_13b880(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = u32(g.arg(0));
    const std::uint64_t flag = c.r[a1].d[0];
    const std::uint32_t value = c.f[12];
    g.cycles(9);
    const std::uint64_t list = co_await g.invoke(fn::maybe_get_global_config_block_pointer_00359190, 0x0013B8A4u);
    c.r[a1].sd[0] = i16(g.read16(base));
    g.cycles(3);
    c.r[a0].d[0] = list;
    co_await g.invoke(fn::pad_record_word_60_is_nonzero_00359360, 0x0013B8B0u);
    g.cycles(2);
    if (c.r[v0].d[0] != 0u) {
        li(c, v1, g.read32(base + 328u));
        g.cycles(3);
        if (c.r[v1].d[0] != 0u) {
            g.write32(base + 324u, value);
            g.cycles(4);
            co_await g.invoke(fn::pad_actuator_set_byte_one_send_00329470, 0x0013B8D4u, g.read32(base + 328u), flag & 0xFFu);
            g.cycles(2);
            if (flag != 0u) {
                c.r[a1].sd[0] = i16(g.read16(base));
                li(c, a0, 0x00520000u + 31632u);
                g.cycles(4);
                co_await g.invoke(fn::pad_record_word_60_is_nonzero_00359360, 0x0013B8ECu);
                g.cycles(2);
                if (c.r[v0].d[0] == 0u) {
                    g.cycles(6);
                    co_return c.r[v0].d[0];
                }
                g.cycles(2);
                co_await g.invoke(fn::pad_actuator_send_if_not_pending_00329590, 0x0013B8FCu, g.read32(base + 328u));
                g.cycles(7);
                co_return c.r[v0].d[0];
            }
            g.cycles(2);
            co_await g.invoke(fn::pad_actuator_stop_and_clear_flag_00329530, 0x0013B90Cu, g.read32(base + 328u));
        }
    }
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_0049AC70: escribe las tablas 0x4D0000-14896/-14884/-14872/-14860 en 0x520000+30672..+30684 y 0 en los 8 bytes de
// +30688. Llama a set_class_table_pointer_at_0_00322DF0 con 0x520000+30696 y escribe en ese objeto la tabla 0x4D0000-14816 en +0 y 0 en +4; hace
// lo mismo con 0x520000+30704. Despues llama a push_object_record_onto_global_list_001027D0 con (0x520000+30672, 0x320000+4800, 0x520000+30648).
Task init_globals_49ac70(Guest &g) {
    Cpu &c = *g.c;
    constexpr std::uint32_t area = 0x00520000u;
    li(c, a0, 0x004D0000u - 14896u);
    g.write32(area + 30672u, c.r[a0].w[0]);
    li(c, v1, 0x004D0000u - 14884u);
    g.write32(area + 30676u, c.r[v1].w[0]);
    li(c, a0, 0x004D0000u - 14872u);
    g.write32(area + 30680u, c.r[a0].w[0]);
    li(c, v1, 0x004D0000u - 14860u);
    g.write32(area + 30684u, c.r[v1].w[0]);
    li(c, v0, area);
    g.cycles(25);
    st64(area + 30688u, 0ull);
    co_await g.invoke(fn::set_class_table_pointer_at_0_00322DF0, 0x0049ACD4u, area + 30696u);
    li(c, v0, 0x004D0000u - 14816u);
    g.write32(area + 30696u + 4u, 0u);
    g.write32(area + 30696u, c.r[v0].w[0]);
    g.cycles(8);
    co_await g.invoke(fn::set_class_table_pointer_at_0_00322DF0, 0x0049ACF4u, area + 30704u);
    li(c, v0, 0x004D0000u - 14816u);
    g.write32(area + 30704u, c.r[v0].w[0]);
    g.cycles(11);
    g.write32(area + 30704u + 4u, 0u);
    co_await g.invoke(fn::push_object_record_onto_global_list_001027D0, 0x0049AD20u, area + 30672u, 0x00320000u + 4800u, area + 30648u);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_00138670: si la media palabra baja de a1 no es 0 guarda a0 + 20 en +0 y a0 + 48 en +4, llama a construct_object_clear_fields_set_table_0013EF40 con
// a0 + 20 y a construct_00319160 con (a0 + 48, 1). Escribe la tabla 0x4C0000-26704 en +16, -26668 en +16 del puntero +0 y
// -26632 en +144 del puntero +4; guarda en +20 del puntero +0 la distancia hasta a0 + 20 y en +416 del puntero +4 la
// distancia hasta a0 + 48; pone en 0 +8 y +12. Devuelve a0.
Task construct_138670(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t base = u32(self);
    c.r[v0].sd[0] = i16(c.r[a1].d[0] & 0xFFFFu);
    g.cycles(9);
    if (c.r[v0].d[0] != 0u) {
        li(c, a0, base + objeto_con_miembro_4b97b0::base_virtual_primera);
        li(c, v0, base + objeto_con_miembro_4b97b0::base_virtual_compartida);
        g.write32(base, base + objeto_con_miembro_4b97b0::base_virtual_primera);
        g.cycles(5);
        g.write32(base + objeto_con_miembro_4b97b0::puntero_base_virtual, base + objeto_con_miembro_4b97b0::base_virtual_compartida);
        co_await g.invoke(fn::construct_object_clear_fields_set_table_0013EF40, 0x00138704u);
        g.cycles(3);
        co_await g.invoke(fn::construct_00319160, 0x00138710u, base + objeto_con_miembro_4b97b0::base_virtual_compartida, 1u);
        g.cycles(2);
        co_await g.loop(0x00138694u);
    }
    li(c, v0, 0x004C0000u - 26704u);
    li(c, a3, 0x004C0000u - 26668u);
    li(c, a2, 0x004C0000u - 26632u);
    g.write32(base + objeto_con_miembro_4b97b0::tabla_virtual, c.r[v0].w[0]);
    li(c, a1, g.read32(base));
    li(c, a0, base + objeto_con_miembro_4b97b0::base_virtual_primera);
    li(c, v1, base + objeto_con_miembro_4b97b0::base_virtual_compartida);
    c.r[v0].d[0] = self;
    g.write32(c.r[a1].w[0] + 16u, c.r[a3].w[0]);
    li(c, a1, g.read32(base + objeto_con_miembro_4b97b0::puntero_base_virtual));
    g.write32(c.r[a1].w[0] + 144u, c.r[a2].w[0]);
    li(c, a1, g.read32(base));
    li(c, a0, c.r[a0].w[0] - c.r[a1].w[0]);
    g.write32(c.r[a1].w[0] + 20u, c.r[a0].w[0]);
    li(c, a0, g.read32(base + objeto_con_miembro_4b97b0::puntero_base_virtual));
    li(c, v1, c.r[v1].w[0] - c.r[a0].w[0]);
    g.write32(c.r[a0].w[0] + 416u, c.r[v1].w[0]);
    g.write32(base + 8u, 0u);
    g.cycles(23);
    g.write32(base + 12u, 0u);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_00314E10: escribe la tabla 0x4D0000-17288 en +0 y llama a construct_00321140 con a0 + 4. Escribe las tablas
// 0x4D0000-17168 en +0 y -17156 en +4, 1 en +12 y +16, 0 en +8, +24 y +28, 4 en +60 y 16 en +20; guarda en +32 lo
// devuelto por ee_syscall_create_semaphore_0010F460 y llama a libc_memset_00124DC0 con (a0 + 36, 0, 24). Escribe 61, 62, 77, 78, 79 y 94 en
// +36..+56. Devuelve a0.
Task construct_314e10(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t base = u32(self);
    li(c, v0, 0x004D0000u - 17288u);
    g.write32(base, c.r[v0].w[0]);
    g.cycles(9);
    co_await g.invoke(fn::construct_00321140, 0x00314E34u, base + 4u);
    li(c, v1, 1u);
    g.write32(base + 12u, 1u);
    g.write32(base, 0x004D0000u - 17168u);
    li(c, a0, base + 8u);
    g.write32(base + 16u, 1u);
    li(c, v0, 0x004D0000u - 17156u);
    g.write32(base + 8u, 0u);
    g.write32(base + 4u, c.r[v0].w[0]);
    g.write32(base + 24u, 0u);
    g.write32(base + 60u, 4u);
    li(c, v0, 16u);
    g.write32(base + 28u, 0u);
    g.cycles(18);
    g.write32(base + 20u, 16u);
    co_await g.invoke(fn::ee_syscall_create_semaphore_0010F460, 0x00314E7Cu);
    g.write32(base + 32u, c.r[v0].w[0]);
    g.cycles(5);
    co_await g.invoke(fn::libc_memset_00124DC0, 0x00314E90u, base + 36u, 0u, 24u);
    static constexpr std::uint32_t kValues[] = {61u, 62u, 77u, 78u, 79u, 94u};
    for (std::uint32_t i = 0; i < 6u; ++i) g.write32(base + 36u + 4u * i, kValues[i]);
    li(c, v1, 94u);
    c.r[v0].d[0] = self;
    g.cycles(17);
    co_return c.r[v0].d[0];
}

// FUN_003AE5A0: para cada una de las cadenas 0x480000+400, +432 y +464 llama a iop_load_module_without_result_001175B8 con (cadena, 0, 0) y, si
// devuelve < 0, a format_print_to_standard_output_00125FC8 con 0x480000+496, +528 o +560. Despues llama a maybe_iop_rpc_bind_pad_driver_0012BDC0 y a maybe_iop_init_two_semaphores_0012CC88 con 0.
Task iop_load_card_and_pad_modules_003AE5A0(Guest &g) {
    Cpu &c = *g.c;
    static constexpr std::uint32_t kName[3] = {400u, 432u, 464u};
    static constexpr std::uint32_t kMessage[3] = {496u, 528u, 560u};
    static constexpr std::uint32_t kBack[3] = {0x003AE5BCu, 0x003AE5D8u, 0x003AE5F4u};
    static constexpr std::uint32_t kBackMessage[3] = {0x003AE620u, 0x003AE634u, 0x003AE648u};
    static constexpr std::uint32_t kJoin[3] = {0x003AE5C4u, 0x003AE5E0u, 0x003AE5FCu};
    for (int i = 0; i < 3; ++i) {
        g.cycles(i == 0 ? 7 : 5);
        co_await g.invoke(fn::iop_load_module_without_result_001175B8, kBack[i], 0x00480000u + kName[i], 0u, 0u);
        g.cycles(2);
        if (c.r[v0].sd[0] < 0) {
            g.cycles(3);
            co_await g.invoke(fn::format_print_to_standard_output_00125FC8, kBackMessage[i], 0x00480000u + kMessage[i]);
            g.cycles(2);
            co_await g.loop(kJoin[i]);
        }
    }
    g.cycles(2);
    co_await g.invoke(fn::maybe_iop_rpc_bind_pad_driver_0012BDC0, 0x003AE604u);
    g.cycles(2);
    co_await g.invoke(fn::maybe_iop_init_two_semaphores_0012CC88, 0x003AE60Cu, 0u);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_00274490: segun la palabra +4 de a0. Si es 2 llama a get_game_001363C0 y a maybe_FrameEndWait_00135B00 con lo devuelto. Si es 1 y la
// palabra en gp-28696 no es 0, llama a get_game_001363C0 y a game_construct_00136040 con lo devuelto e incrementa +4. Si es 0 llama a
// call_chain_001364B0 e incrementa +4. Devuelve 0.
Task main_loop_run_00274490(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = u32(g.arg(0));
    li(c, v0, 2u);
    li(c, v1, g.read32(base + 4u));
    g.cycles(7);
    if (c.r[v1].d[0] != 2u) {
        li(c, v0, 1u);
        g.cycles(3);
        if (c.r[v1].d[0] != 1u) {
            g.cycles(2);
            if (c.r[v1].d[0] != 0u) {
                c.r[v0].d[0] = 0u;
                g.cycles(6);
                co_return c.r[v0].d[0];
            }
            g.cycles(2);
            co_await g.invoke(fn::call_chain_001364B0, 0x002744D0u);
            li(c, v0, g.read32(base + 4u) + 1u);
            g.cycles(4);
            g.write32(base + 4u, c.r[v0].w[0]);
        } else {
            li(c, v0, g.read32(c.r[gp].w[0] - gp_::puntero_ventana_global));
            g.cycles(3);
            if (c.r[v0].d[0] != 0u) {
                g.cycles(2);
                const std::uint64_t game = co_await g.invoke(fn::get_game_001363C0, 0x002744F4u);
                g.cycles(2);
                co_await g.invoke(fn::game_construct_00136040, 0x002744FCu, game);
                li(c, v0, g.read32(base + 4u) + 1u);
                g.cycles(4);
                g.write32(base + 4u, c.r[v0].w[0]);
            }
        }
    } else {
        g.cycles(2);
        const std::uint64_t game = co_await g.invoke(fn::get_game_001363C0, 0x00274514u);
        g.cycles(2);
        co_await g.invoke(fn::maybe_FrameEndWait_00135B00, 0x0027451Cu, game);
    }
    g.cycles(1);
    c.r[v0].d[0] = 0u;
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_0031A920: con el objeto en +68 llama a character_data_query_field_by_selector_00135290 con (su +44, su +48, 1, 0); si devuelve 0, devuelve 0. Si no, la
// vuelve a llamar con 2 y, si eso es > 0, usa ese valor. Devuelve 1 si el valor no es 0 y es distinto de la palabra +4 del
// objeto en +68; si no, 0.
Task call_135290_twice_31a920(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = u32(g.arg(0));
    const std::uint32_t info = g.read32(base + 68u);
    g.cycles(11);
    std::uint64_t found = co_await g.invoke(fn::character_data_query_field_by_selector_00135290, 0x0031A94Cu, g.read32(info + 44u), g.read32(info + 48u), 1u, 0u);
    g.cycles(3);
    if (found == 0u) {
        g.cycles(2);
        c.r[v0].d[0] = 0u;
    } else {
        const std::uint32_t again = g.read32(base + 68u);
        g.cycles(6);
        co_await g.invoke(fn::character_data_query_field_by_selector_00135290, 0x0031A978u, g.read32(again + 44u), g.read32(again + 48u), 2u, 0u);
        g.cycles(2);
        if (c.r[v0].sd[0] > 0) {
            found = c.r[v0].d[0];
            g.cycles(1);
        }
        g.cycles(2);
        c.r[v0].d[0] = 0u;
        if (found != 0u) {
            li(c, v0, g.read32(g.read32(base + 68u) + 4u));
            g.cycles(4);
            const bool same = found == c.r[v0].d[0];
            li(c, v0, 1u);
            if (!same) {
                g.cycles(6);
                co_return c.r[v0].d[0];
            }
            c.r[v0].d[0] = 0u;
            g.cycles(1);
        }
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_00139FB0: llama a task_construct_00136ED0 con (a0, 1536); escribe -1 en +1180 y +1200, 0 en +1196, las tablas
// 0x4D0000-448, -440 y -428 en +56, +20 y +36 y en +1204 0x4D0000+2192 y despues 0x4D0000-368; llama a
// file_request_construct_00154D40 con a0 + 1208 y en ese bloque escribe 0x4C0000-22960 en +16 y 0 en +20..+28 y en las medias
// palabras +32 y +34. Pone en 0 +1244..+1264 y los bytes +1290..+1292 y devuelve a0.
Task construct_139fb0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = u32(self);
    li(c, a1, 1536u);
    c.r[a0].d[0] = self;
    g.cycles(7);
    co_await g.invoke(fn::task_construct_00136ED0, 0x00139FCCu);
    g.write32(base + tarea_tarjeta_memoria::tabla_virtual_miembro, 0x004D0000u + 2192u);
    g.write32(base + 1180u, 0xFFFFFFFFu);
    g.write32(base + 1196u, 0u);
    g.write32(base + 1200u, 0xFFFFFFFFu);
    g.write32(base + tarea_tarjeta_memoria::tabla_virtual_unidad, 0x004D0000u - 448u);
    g.write32(base + tarea_tarjeta_memoria::tabla_virtual_caja, 0x004D0000u - 440u);
    g.write32(base + tarea_tarjeta_memoria::tabla_virtual, 0x004D0000u - 428u);
    const std::uint32_t inner = base + tarea_tarjeta_memoria::peticion_archivo;
    g.cycles(22);
    g.write32(base + tarea_tarjeta_memoria::tabla_virtual_miembro, 0x004D0000u - 368u);
    li(c, a1, 0x004D0000u - 448u);
    li(c, v1, 0x004D0000u - 428u);
    li(c, v0, 0x004D0000u - 368u);
    co_await g.invoke(fn::file_request_construct_00154D40, 0x0013A024u, inner);
    li(c, v1, 0x004C0000u - 22960u);
    c.r[v0].d[0] = self;
    g.write32(inner + 16u, 0x004C0000u - 22960u);
    g.write32(inner + 20u, 0u);
    g.write32(inner + 24u, 0u);
    g.write32(inner + 28u, 0u);
    g.cycles(7);
    g.write16(inner + 32u, 0u);
    g.write16(inner + 34u, 0u);
    for (std::uint32_t at = 1244u; at <= 1264u; at += 4u) g.write32(base + at, 0u);
    g.write8(base + 1290u, 0u);
    g.write8(base + 1291u, 0u);
    g.write8(base + 1292u, 0u);
    g.cycles(16);
    co_return c.r[v0].d[0];
}

// FUN_0013B930: llama a maybe_get_global_config_block_pointer_00359190 y a pad_record_word_60_is_nonzero_00359360 con (lo devuelto, media palabra +0 de a0 con signo). Si devuelve
// distinto de 0 y la palabra +328 no es 0: guarda f12 en +320. Si f12 > 0, llama a pad_record_word_60_is_nonzero_00359360 con (0x527B90, media palabra
// +0) y, si devuelve distinto de 0, a pad_actuator_set_byte_zero_send_003294D0 con (palabra +328, 1) y a pad_actuator_send_if_not_pending_00329590 con la palabra +328; si no, a
// pad_actuator_set_byte_zero_send_003294D0 con (palabra +328, 0) y a pad_actuator_stop_and_clear_flag_00329530 con la palabra +328.
Task call_3294d0_by_value_13b930(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = u32(g.arg(0));
    const std::uint32_t value = c.f[12];
    g.cycles(7);
    const std::uint64_t list = co_await g.invoke(fn::maybe_get_global_config_block_pointer_00359190, 0x0013B94Cu);
    c.r[a1].sd[0] = i16(g.read16(base));
    g.cycles(3);
    c.r[a0].d[0] = list;
    co_await g.invoke(fn::pad_record_word_60_is_nonzero_00359360, 0x0013B958u);
    g.cycles(2);
    if (c.r[v0].d[0] != 0u) {
        li(c, v1, g.read32(base + 328u));
        g.cycles(3);
        if (c.r[v1].d[0] != 0u) {
            c.f[0] = 0u;
            fpu_compare(c, fp::key(value) <= fp::key(c.f[0]));
            g.cycles(5);
            g.write32(base + 320u, value);
            if ((c.fcr31 & kFpuCondition) == 0) {
                c.r[a1].sd[0] = i16(g.read16(base));
                li(c, a0, 0x00520000u + 31632u);
                g.cycles(4);
                co_await g.invoke(fn::pad_record_word_60_is_nonzero_00359360, 0x0013B990u);
                g.cycles(2);
                if (c.r[v0].d[0] == 0u) {
                    g.cycles(5);
                    co_return c.r[v0].d[0];
                }
                g.cycles(3);
                co_await g.invoke(fn::pad_actuator_set_byte_zero_send_003294D0, 0x0013B9A4u, g.read32(base + 328u), 1u);
                g.cycles(2);
                co_await g.invoke(fn::pad_actuator_send_if_not_pending_00329590, 0x0013B9ACu, g.read32(base + 328u));
                g.cycles(6);
                co_return c.r[v0].d[0];
            }
            g.cycles(3);
            co_await g.invoke(fn::pad_actuator_set_byte_zero_send_003294D0, 0x0013B9C0u, g.read32(base + 328u), 0u);
            g.cycles(2);
            co_await g.invoke(fn::pad_actuator_stop_and_clear_flag_00329530, 0x0013B9C8u, g.read32(base + 328u));
        }
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_00492500: llama a task_construct_00136ED0 con (0x511610, 512); escribe las tablas 0x4C0000-26832, -26824 y -26812 en
// 0x511648, 0x511624 y 0x511634, 0 en el byte 0x51164C y en 0x511650, 0x511660..0x511668, 0x511670 y 0x511678, 1.0f en
// 0x51166C y 0x4C0000-26720 en 0x511674 y 0x51167C. Despues llama a push_object_record_onto_global_list_001027D0 con (0x511610, 0x137990, 0x511600).
Task init_globals_492500(Guest &g) {
    Cpu &c = *g.c;
    constexpr std::uint32_t kBase = 0x00510000u;
    g.cycles(6);
    co_await g.invoke(fn::task_construct_00136ED0, 0x00492518u, kBase + 5648u, 512u);
    g.write32(kBase + 5704u, 0x004C0000u - 26832u);
    g.write32(kBase + 5668u, 0x004C0000u - 26824u);
    g.write32(kBase + 5684u, 0x004C0000u - 26812u);
    g.write8(kBase + 5708u, 0u);
    g.write32(kBase + 5712u, 0u);
    g.write32(kBase + 5728u, 0u);
    g.write32(kBase + 5732u, 0u);
    g.write32(kBase + 5736u, 0u);
    g.write32(kBase + 5740u, f32(1.0f));
    g.write32(kBase + 5748u, 0x004C0000u - 26720u);
    g.write32(kBase + 5744u, 0u);
    g.write32(kBase + 5756u, 0x004C0000u - 26720u);
    li(c, v1, 0x004C0000u - 26720u);
    li(c, v0, kBase);
    g.cycles(42);
    g.write32(kBase + 5752u, 0u);
    co_await g.invoke(fn::push_object_record_onto_global_list_001027D0, 0x004925C0u, kBase + 5648u, 0x00130000u + 31120u, kBase + 5632u);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_0031BF60: llama a pad_device_update_connection_state_0031A750; si devuelve 0 (byte bajo) llama a set_bytes_at_36_37_0031A6E0 con (a0, 255, 112) y devuelve 0. Si no,
// toma la media palabra +2 de lo que devuelven get_address_at_offset_36_0031A740 (anterior) y get_address_at_offset_4_0031A6F0 (actual) y llama con a0 a queue_28_push_value_0031AAB0
// con ~anterior, a queue_32_push_and_mark_channels_0031AAA0 con ~anterior & cambio, a queue_36_push_and_clear_channels_0031AA90 con anterior & cambio y a queue_40_push_value_0031AA80 con
// ~(anterior | actual), todos & 0xFFFF (cambio = anterior ^ actual). Devuelve 1.
Task update_bits_31bf60(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    g.cycles(9);
    co_await g.invoke(fn::pad_device_update_connection_state_0031A750, 0x0031BF84u);
    c.r[v0].d[0] &= 255u;
    g.cycles(3);
    c.r[a0].d[0] = self;
    if (c.r[v0].d[0] == 0u) {
        g.cycles(4);
        co_await g.invoke(fn::set_bytes_at_36_37_0031A6E0, 0x0031BFA0u, self, 255u, 112u);
        g.cycles(2);
        c.r[v0].d[0] = 0u;
    } else {
        g.cycles(2);
        const std::uint64_t first = co_await g.invoke(fn::get_address_at_offset_36_0031A740, 0x0031BFB0u);
        g.cycles(3);
        const std::uint64_t second = co_await g.invoke(fn::get_address_at_offset_4_0031A6F0, 0x0031BFBCu, self);
        const std::uint64_t before = g.read16(u32(first) + 2u);
        const std::uint64_t now = g.read16(u32(second) + 2u);
        const std::uint64_t not_before = ~before;
        g.cycles(6);
        co_await g.invoke(fn::queue_28_push_value_0031AAB0, 0x0031BFD4u, self, not_before & 0xFFFFu);
        const std::uint64_t changed = before ^ now;
        c.r[v0].d[0] = not_before & changed;
        g.cycles(5);
        co_await g.invoke(fn::queue_32_push_and_mark_channels_0031AAA0, 0x0031BFE8u, self, c.r[v0].d[0] & 0xFFFFu);
        c.r[v0].d[0] = before & changed;
        g.cycles(4);
        co_await g.invoke(fn::queue_36_push_and_clear_channels_0031AA90, 0x0031BFF8u, self, c.r[v0].d[0] & 0xFFFFu);
        c.r[v0].d[0] = ~(before | now);
        g.cycles(4);
        co_await g.invoke(fn::queue_40_push_value_0031AA80, 0x0031C008u, self, c.r[v0].d[0] & 0xFFFFu);
        li(c, v0, 1u);
        g.cycles(1);
    }
    g.cycles(8);
    co_return c.r[v0].d[0];
}

// FUN_001392A0: si a0 no es 0, escribe 0x4C0000-26744 en +24; si +8 no es 0 llama a destroy_new_array_00101F90 con (+8, 0x140000-29856) y
// pone +8 en 0; si +12 no es 0 llama a call_136980_if_set_then_136cf0_00136940 con +12, despues al metodo +44 de la tabla +56 de +12 con (+12, 1) si sigue
// sin ser 0, pone +12 en 0, llama a get_game_001363C0 dos veces y a sound_bank_play_001CC8C0 con (juego::banco_sonidos de lo
// devuelto, 3, 127, 64). Si la media palabra baja de a1 (con signo) es > 0, llama a operator_delete_00100400 con a0. Devuelve
// a0.
Task release_children_then_delete_1392a0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = u32(self);
    const std::uint64_t flag = c.r[a1].d[0];
    g.cycles(7);
    if (self != 0u) {
        g.write32(base + 24u, 0x004C0000u - 26744u);
        g.cycles(6);
        const std::uint32_t first = g.read32(base + 8u);
        if (first != 0u) {
            g.cycles(3);
            co_await g.invoke(fn::destroy_new_array_00101F90, 0x001392E0u, first, 0x00140000u - 29856u);
            g.write32(base + 8u, 0u);
            g.cycles(1);
        }
        g.cycles(3);
        const std::uint32_t second = g.read32(base + 12u);
        if (second != 0u) {
            g.cycles(2);
            co_await g.invoke(fn::call_136980_if_set_then_136cf0_00136940, 0x001392F8u, second);
            const std::uint32_t again = g.read32(base + 12u);
            g.cycles(3);
            if (again != 0u) {
                g.cycles(4);
                co_await g.invoke(g.read32(g.read32(again + 56u) + 44u), 0x00139314u, again, 1u);
            }
            g.cycles(2);
            g.write32(base + 12u, 0u);
            co_await g.invoke(fn::get_game_001363C0, 0x0013931Cu);
            g.cycles(2);
            const std::uint64_t game = co_await g.invoke(fn::get_game_001363C0, 0x00139324u);
            g.cycles(5);
            co_await g.invoke(fn::sound_bank_play_001CC8C0, 0x00139338u, g.read32(u32(game) + juego::banco_sonidos), 3u,
                              127u, 64u);
        }
        c.r[v0].sd[0] = i16(flag & 0xFFFFu);
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, 0x00139350u, self);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_0031B850: si a0 no es 0, escribe 0x4D0000-16064 en +0 y 15 en +4; si +52 no es 0 llama al metodo +8 de su tabla con
// (+52, 1) y pone +52 en 0; llama a operator_delete_array_00100380 con +56 si no es 0 y con +24, a destroy_00329650 con (a0 + 140, -1) y a
// store_table_then_delete_0031B140 con (a0, 0). Si la media palabra baja de a1 (con signo) es > 0, llama a operator_delete_00100400 con a0.
// Devuelve a0.
Task release_children_then_delete_31b850(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = u32(self);
    const std::uint64_t flag = c.r[a1].d[0];
    g.cycles(7);
    if (self != 0u) {
        const std::uint32_t child = g.read32(base + 52u);
        li(c, v1, 0x004D0000u - 16064u);
        li(c, v0, 15u);
        g.write32(base, c.r[v1].w[0]);
        g.write32(base + 4u, 15u);
        g.cycles(7);
        if (child != 0u) {
            g.cycles(6);
            co_await g.invoke(g.read32(g.read32(child) + 8u), 0x0031B8A0u, child, 1u);
            g.write32(base + 52u, 0u);
            g.cycles(1);
        }
        g.cycles(3);
        const std::uint32_t block = g.read32(base + 56u);
        if (block != 0u) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_array_00100380, 0x0031B8B8u, block);
        }
        g.cycles(2);
        co_await g.invoke(fn::operator_delete_array_00100380, 0x0031B8C0u, g.read32(base + 24u));
        g.cycles(3);
        co_await g.invoke(fn::destroy_00329650, 0x0031B8CCu, base + 140u, 0xFFFFFFFFu);
        c.r[a0].d[0] = self;
        c.r[a1].d[0] = 0u;
        g.cycles(3);
        co_await g.invoke(fn::store_table_then_delete_0031B140, 0x0031B8D8u);
        c.r[v0].sd[0] = i16(flag & 0xFFFFu);
        g.cycles(4);
        if (c.r[v0].sd[0] <= 0) {
            c.r[v0].d[0] = self;
            g.cycles(5);
            co_return c.r[v0].d[0];
        }
        c.r[v0].d[0] = self;
        c.r[a0].d[0] = self;
        g.cycles(2);
        co_await g.invoke(fn::operator_delete_00100400, 0x0031B8F0u);
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// game_mode_demo_fight_001397D0: con secuenciador::paso 0 reserva 80 bytes (operator_new_00100590), los construye con demo_fight_construct_00352E70 si no
// es 0, los guarda en secuenciador::pantalla, llama a screen_reset_state_with_timer_1800_00352E50 con (pantalla, 0) y a task_add_child_00137320 con (a0,
// pantalla) y pasa al paso 1. Con paso 1, si pantalla::estado vale 4, llama al metodo +44 de su pantalla::tabla_virtual, pone
// secuenciador::pantalla en 0, secuenciador::modo en 8 y el paso en 0.
Task game_mode_demo_fight_001397D0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t seq = g.arg(0);
    const std::uint32_t base = u32(seq);
    li(c, a1, 1u);
    c.r[v1].d[0] = g.read16(base + secuenciador::paso);
    g.cycles(8);
    if (c.r[v1].d[0] != paso_modo::espera_fin_modo) {
        g.cycles(2);
        if (c.r[v1].d[0] != paso_modo::preparar_modo) {
            g.cycles(6);
            co_return c.r[v0].d[0];
        }
        g.cycles(2);
        const std::uint64_t screen = co_await g.invoke(fn::operator_new_00100590, 0x00139808u, 80u);
        g.cycles(2);
        if (screen != 0u) {
            g.cycles(2);
            co_await g.invoke(fn::demo_fight_construct_00352E70, 0x00139818u, screen);
        }
        g.write32(base + secuenciador::pantalla, u32(screen));
        g.cycles(4);
        co_await g.invoke(fn::screen_reset_state_with_timer_1800_00352E50, 0x00139828u, g.read32(base + secuenciador::pantalla), 0u);
        g.cycles(3);
        co_await g.invoke(fn::task_add_child_00137320, 0x00139834u, seq, g.read32(base + secuenciador::pantalla));
        li(c, v1, g.read16(base + secuenciador::paso) + 1u);
        g.cycles(4);
        g.write16(base + secuenciador::paso, c.r[v1].w[0]);
    } else {
        const std::uint32_t screen = g.read32(base + secuenciador::pantalla);
        li(c, a0, screen);
        li(c, v1, 4u);
        li(c, a2, g.read32(screen + pantalla::estado));
        g.cycles(5);
        if (c.r[a2].d[0] == 4u) {
            g.cycles(2);
            if (screen != 0u) {
                g.cycles(4);
                co_await g.invoke(g.read32(g.read32(screen + pantalla::tabla_virtual) + 44u), 0x00139870u, screen);
            }
            g.write32(base + secuenciador::pantalla, 0u);
            li(c, v1, 8u);
            g.write32(base + secuenciador::modo, modo_juego::titulo_menu);
            g.write16(base + secuenciador::paso, paso_modo::preparar_modo);
            g.cycles(4);
        }
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// Paso comun de game_mode_demo_story_001398A0 y game_mode_opening_movie_00139B90 (mismo codigo que
// game_mode_demo_fight_001397D0 con otro tamano y otras funciones): con secuenciador::paso 0 reserva `size` bytes
// (operator_new_00100590), si no es 0 llama a `make` con el bloque, guarda el bloque en secuenciador::pantalla, llama a
// `reset` con (pantalla, 0) y a task_add_child_00137320 con (secuenciador, pantalla) y suma 1 al paso. Con paso 1, si
// pantalla::estado vale 4 llama al metodo +44 de la pantalla (si no es 0), pone pantalla en 0, modo en 8 y paso en 0. Las
// direcciones de retorno estan a +0x38, +0x48, +0x58, +0x64 y +0xA0 de `entry`.
static Task game_mode_screen_steps(Guest &g, std::uint32_t size, std::uint32_t make, std::uint32_t reset,
                                   std::uint32_t entry) {
    Cpu &c = *g.c;
    const std::uint64_t seq = g.arg(0);
    const std::uint32_t base = u32(seq);
    li(c, a1, 1u);
    c.r[v1].d[0] = g.read16(base + secuenciador::paso);
    g.cycles(8);
    if (c.r[v1].d[0] != paso_modo::espera_fin_modo) {
        g.cycles(2);
        if (c.r[v1].d[0] != paso_modo::preparar_modo) {
            g.cycles(6);
            co_return c.r[v0].d[0];
        }
        g.cycles(2);
        const std::uint64_t screen = co_await g.invoke(fn::operator_new_00100590, entry + 0x38u, size);
        g.cycles(2);
        if (screen != 0u) {
            g.cycles(2);
            co_await g.invoke(make, entry + 0x48u, screen);
        }
        g.write32(base + secuenciador::pantalla, u32(screen));
        g.cycles(4);
        co_await g.invoke(reset, entry + 0x58u, g.read32(base + secuenciador::pantalla), 0u);
        g.cycles(3);
        co_await g.invoke(fn::task_add_child_00137320, entry + 0x64u, seq, g.read32(base + secuenciador::pantalla));
        li(c, v1, g.read16(base + secuenciador::paso) + 1u);
        g.cycles(4);
        g.write16(base + secuenciador::paso, u16(c.r[v1].w[0]));
    } else {
        const std::uint32_t screen = g.read32(base + secuenciador::pantalla);
        li(c, a0, screen);
        li(c, v1, 4u);
        li(c, a2, g.read32(screen + pantalla::estado));
        g.cycles(5);
        if (c.r[a2].d[0] == 4u) {
            g.cycles(2);
            if (screen != 0u) {
                g.cycles(4);
                co_await g.invoke(g.read32(g.read32(screen + pantalla::tabla_virtual) + 44u), entry + 0xA0u, screen);
            }
            g.write32(base + secuenciador::pantalla, 0u);
            li(c, v1, 8u);
            g.write32(base + secuenciador::modo, modo_juego::titulo_menu);
            g.write16(base + secuenciador::paso, paso_modo::preparar_modo);
            g.cycles(4);
        }
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// game_mode_demo_story_001398A0: game_mode_screen_steps con 84 bytes, demo_story_construct_00353DA0 y
// demo_story_reset_00353D90.
Task game_mode_demo_story_001398A0(Guest &g) {
    return game_mode_screen_steps(g, 84u, 0x00353DA0u, 0x00353D90u, 0x001398A0u);
}

// game_mode_opening_movie_00139B90: game_mode_screen_steps con 76 bytes, opening_movie_construct_00357E00 y
// opening_movie_reset_00357DF0.
Task game_mode_opening_movie_00139B90(Guest &g) {
    return game_mode_screen_steps(g, 76u, 0x00357E00u, 0x00357DF0u, 0x00139B90u);
}

// game_mode_thousand_day_war_00139700: como game_mode_screen_steps, pero antes de reservar 132 bytes guarda 0xFFFF en la
// media palabra gp-29104, construye con thousand_day_war_construct_00222A30 y llama a thousand_day_war_reset_fields_00222A10 solo con la pantalla.
Task game_mode_thousand_day_war_00139700(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t seq = g.arg(0);
    const std::uint32_t base = u32(seq);
    li(c, a1, 1u);
    c.r[v1].d[0] = g.read16(base + secuenciador::paso);
    g.cycles(8);
    if (c.r[v1].d[0] != paso_modo::espera_fin_modo) {
        g.cycles(2);
        if (c.r[v1].d[0] != paso_modo::preparar_modo) {
            g.cycles(6);
            co_return c.r[v0].d[0];
        }
        li(c, v0, 0xFFFFFFFFu);
        g.cycles(4);
        g.write16(c.r[gp].w[0] - gp_::indice_seleccion_compartido, 0xFFFFu);
        const std::uint64_t screen = co_await g.invoke(fn::operator_new_00100590, 0x00139740u, 132u);
        g.cycles(2);
        if (screen != 0u) {
            g.cycles(2);
            co_await g.invoke(fn::thousand_day_war_construct_00222A30, 0x00139750u, screen);
        }
        g.write32(base + secuenciador::pantalla, u32(screen));
        g.cycles(3);
        co_await g.invoke(fn::thousand_day_war_reset_fields_00222A10, 0x0013975Cu, g.read32(base + secuenciador::pantalla));
        g.cycles(3);
        co_await g.invoke(fn::task_add_child_00137320, 0x00139768u, seq, g.read32(base + secuenciador::pantalla));
        li(c, v1, g.read16(base + secuenciador::paso) + 1u);
        g.cycles(4);
        g.write16(base + secuenciador::paso, u16(c.r[v1].w[0]));
    } else {
        const std::uint32_t screen = g.read32(base + secuenciador::pantalla);
        li(c, a0, screen);
        li(c, v1, 4u);
        li(c, a2, g.read32(screen + pantalla::estado));
        g.cycles(5);
        if (c.r[a2].d[0] == 4u) {
            g.cycles(2);
            if (screen != 0u) {
                g.cycles(4);
                co_await g.invoke(g.read32(g.read32(screen + pantalla::tabla_virtual) + 44u), 0x001397A4u, screen);
            }
            g.write32(base + secuenciador::pantalla, 0u);
            li(c, v1, 8u);
            g.write32(base + secuenciador::modo, modo_juego::titulo_menu);
            g.write16(base + secuenciador::paso, paso_modo::preparar_modo);
            g.cycles(4);
        }
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_001363D0: si a0 no es 0, escribe 0x4C0000-27072 en +40 y llama a afs_close_001546C0; llama a clear_if_owned_00316EE0 con (la
// palabra en gp-28672, palabra +8 + 192, o 0 si es 0); llama al metodo +8 de la tabla +176 de la palabra +8, de la tabla +4
// de la palabra +4 y de la tabla +12 de la palabra +24 (cada uno con a1 = 1 y si no es 0) y pone esas palabras en 0; pone en
// 0 la palabra gp-29148 y, si la media palabra baja de a1 (con signo) es > 0, llama a operator_delete_00100400. Devuelve a0.
Task release_children_then_delete_1363d0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = u32(self);
    const std::uint64_t flag = c.r[a1].d[0];
    g.cycles(7);
    if (self != 0u) {
        li(c, v0, 0x004C0000u - 27072u);
        g.cycles(4);
        g.write32(base + 40u, c.r[v0].w[0]);
        co_await g.invoke(fn::afs_close_001546C0, 0x001363FCu);
        std::uint32_t entry = g.read32(base + 8u);
        g.cycles(3);
        if (entry != 0u) {
            entry += 192u;
            g.cycles(1);
        }
        g.cycles(2);
        co_await g.invoke(fn::clear_if_owned_00316EE0, 0x00136414u, g.read32(c.r[gp].w[0] - gp_::puntero_contexto_grafico), entry);
        li(c, a0, g.read32(base + 8u));
        g.cycles(3);
        if (c.r[a0].d[0] != 0u) {
            g.cycles(4);
            co_await g.invoke(g.read32(g.read32(c.r[a0].w[0] + 176u) + 8u), 0x00136430u, c.r[a0].d[0], 1u);
        }
        g.write32(base + 8u, 0u);
        li(c, a0, g.read32(base + 4u));
        g.cycles(4);
        if (c.r[a0].d[0] != 0u) {
            g.cycles(4);
            co_await g.invoke(g.read32(g.read32(c.r[a0].w[0] + 4u) + 8u), 0x00136450u, c.r[a0].d[0], 1u);
        }
        g.write32(base + 4u, 0u);
        li(c, a0, g.read32(base + 24u));
        g.cycles(4);
        if (c.r[a0].d[0] != 0u) {
            g.cycles(4);
            co_await g.invoke(g.read32(g.read32(c.r[a0].w[0] + 12u) + 8u), 0x00136470u, c.r[a0].d[0], 1u);
        }
        c.r[v0].d[0] = u64(i64(i16(flag)));
        g.write32(base + 24u, 0u);
        g.cycles(5);
        g.write32(c.r[gp].w[0] - gp_::puntero_juego, 0u);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, 0x0013648Cu, self);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// init_globals_0049B200 (entrada): escribe 0.5f, 0.4f, 0.5f y 1.0f en pila + 32..+44 y llama a construct_00329C10 con (0x520000+31472,
// pila + 32); guarda 0x4C0000-10288 en 0x520000+31504 y llama a push_object_record_onto_global_list_001027D0 con (0x520000+31472, 0x1A0000-30944,
// 0x520000+31448). Despues llama a object_init_with_vec4_00329B50 con (0x520000+31536, (0.9f, 0.9f, 0.9f, 0), (0, -1.0f, 0, 1.0f)),
// guarda 0x4C0000-10320 en 0x520000+31568 y llama a push_object_record_onto_global_list_001027D0 con (0x520000+31536, 0x1A0000-31040, 0x520000+31520).
// Al final copia las palabras 0x460000+21728 y +21736 a 0x480000-23488 y -23480.
Task init_globals_49b200(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t frame = c.r[sp].w[0];
    li(c, v1, f32(0.5f));
    li(c, v0, f32(1.0f));
    g.write32(frame + 36u, f32(0.4f));
    g.write32(frame + 32u, f32(0.5f));
    g.write32(frame + 40u, f32(0.5f));
    g.write32(frame + 44u, f32(1.0f));
    g.cycles(14);
    co_await g.invoke(fn::construct_00329C10, 0x0049B238u, 0x00520000u + 31472u, frame + 32u);
    li(c, v1, 0x004C0000u - 10288u);
    li(c, v0, 0x00520000u);
    g.write32(0x00520000u + 31504u, c.r[v1].w[0]);
    g.cycles(11);
    co_await g.invoke(fn::push_object_record_onto_global_list_001027D0, 0x0049B264u, 0x00520000u + 31472u, 0x001A0000u - 30944u, 0x00520000u + 31448u);
    g.write32(frame + 52u, f32(-1.0f));
    g.write32(frame + 60u, f32(1.0f));
    li(c, v0, f32(0.9f));
    g.write32(frame + 48u, 0u);
    g.write32(frame + 56u, 0u);
    g.write32(frame + 16u, f32(0.9f));
    g.write32(frame + 20u, f32(0.9f));
    g.write32(frame + 24u, f32(0.9f));
    g.cycles(17);
    g.write32(frame + 28u, 0u);
    co_await g.invoke(fn::object_init_with_vec4_00329B50, 0x0049B2A8u, 0x00520000u + 31536u, frame + 16u, frame + 48u);
    li(c, v1, 0x004C0000u - 10320u);
    li(c, v0, 0x00520000u);
    g.write32(0x00520000u + 31568u, c.r[v1].w[0]);
    g.cycles(11);
    co_await g.invoke(fn::push_object_record_onto_global_list_001027D0, 0x0049B2D4u, 0x00520000u + 31536u, 0x001A0000u - 31040u, 0x00520000u + 31520u);
    li(c, v1, 0x00460000u);
    li(c, a0, 0x00480000u);
    c.f[0] = g.read32(0x00460000u + 21736u);
    g.write32(0x00480000u - 23488u, g.read32(0x00460000u + 21728u));
    li(c, v1, 0x00480000u);
    g.write32(0x00480000u - 23480u, c.f[0]);
    g.cycles(11);
    co_return c.r[v0].d[0];
}

// task_construct_00136ED0: pone en 0 la media palabra +0 y las palabras +4..+16 y escribe 0x4C0000-26912 en +20; reserva
// 96 bytes con operator_new_array_00100480 y, si no es 0, llama a construct_new_array_001022A0 con (bloque,
// 0x130000+28976, 0, 8, 10). Guarda el resultado en +4, 10 en +8, 0 en +12 y +16, 0x4C0000-26896 en +20, 0 en +24..+32,
// las tablas 0x4C0000-26992, -26984 y -26972 en +56, +20 y +36 (antes 0x4C0000-26880 en +36), a1 en la media palabra +44,
// 0 en +48 y en el byte +52 y devuelve a0.
Task task_construct_00136ED0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t kind = g.arg(1);
    const std::uint32_t base = u32(self);
    const std::uint32_t list = base + tarea_base::arreglo_propio;
    li(c, v0, 0x004C0000u - 26912u);
    g.write16(base, 0u);
    g.write32(base + tarea_base::tabla_virtual_secundaria, c.r[v0].w[0]);
    g.write32(base + tarea_base::arreglo_propio, 0u);
    g.write32(base + 8u, 0u);
    g.write32(base + 16u, 0u);
    g.write32(base + 12u, 0u);
    g.cycles(21);
    std::uint64_t items = co_await g.invoke(fn::operator_new_array_00100480, 0x00136F24u, 96u);
    g.cycles(2);
    if (items != 0u) {
        g.cycles(8);
        items = co_await g.invoke(fn::construct_new_array_001022A0, 0x00136FC0u, items, 0x00130000u + 28976u, 0u, 8u, 10u);
        g.cycles(2);
        co_await g.loop(0x00136F2Cu);
    }
    g.write32(list, u32(items));
    li(c, v0, 10u);
    g.write32(list + 4u, 10u);
    g.write32(list + 12u, 0u);
    li(c, v1, 0x004C0000u - 26896u);
    g.write32(list + 8u, 0u);
    g.write32(list + 16u, c.r[v1].w[0]);
    g.write32(base + tarea_base::tabla_virtual, 0x004C0000u - 26880u);
    li(c, a1, 0x004C0000u - 26992u);
    g.write32(base + tarea_base::enlace_arbol, 0u);
    li(c, a0, 0x004C0000u - 26984u);
    g.write32(base + 28u, 0u);
    li(c, v1, 0x004C0000u - 26972u);
    g.write32(base + 32u, 0u);
    g.write32(base + tarea_base::tabla_virtual_terciaria, c.r[a1].w[0]);
    g.write32(base + tarea_base::tabla_virtual_secundaria, c.r[a0].w[0]);
    g.write32(base + tarea_base::tabla_virtual, c.r[v1].w[0]);
    c.r[v0].d[0] = self;
    g.write16(base + tarea_base::clase_tarea, u16(kind));
    g.write32(base + tarea_base::estado_ejecucion, estado_tarea::sin_agregar);
    g.write8(base + 52u, 0u);
    g.cycles(29);
    g.write16(base, 0u);
    g.cycles(8);
    co_return c.r[v0].d[0];
}

// FUN_0031BE80: pasa a character_data_query_field_by_selector_00135290 (resultado de get_word_44_via_pointer_68_0031AA60, resultado de get_word_48_via_pointer_68_0031AA50(a0), 1, 0); si devuelve 0,
// devuelve 0. Si no, repite con 2 en el tercer argumento y, si el nuevo resultado es mayor que 0, se queda con el. Devuelve 0
// si ese valor coincide con get_word_4_via_pointer_68_0031AAC0, si vale 4 o si vale 7; si no devuelve 1.
Task compare_values_31be80(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    g.cycles(7);
    std::uint64_t first = co_await g.invoke(fn::get_word_44_via_pointer_68_0031AA60, 0x0031BE9Cu);
    g.cycles(3);
    std::uint64_t second = co_await g.invoke(fn::get_word_48_via_pointer_68_0031AA50, 0x0031BEA8u, self);
    g.cycles(5);
    std::uint64_t value = co_await g.invoke(fn::character_data_query_field_by_selector_00135290, 0x0031BEBCu, first, second, 1u, 0u);
    g.cycles(3);
    c.r[a0].d[0] = self;
    if (value == 0u) {
        g.cycles(2);
        c.r[v0].d[0] = 0u;
    } else {
        g.cycles(2);
        first = co_await g.invoke(fn::get_word_44_via_pointer_68_0031AA60, 0x0031BED8u);
        g.cycles(3);
        second = co_await g.invoke(fn::get_word_48_via_pointer_68_0031AA50, 0x0031BEE4u, self);
        g.cycles(5);
        const std::uint64_t again = co_await g.invoke(fn::character_data_query_field_by_selector_00135290, 0x0031BEF8u, first, second, 2u, 0u);
        g.cycles(2);
        c.r[a0].d[0] = self;
        if (i64(again) > 0) {
            value = again;
            g.cycles(1);
        }
        g.cycles(2);
        const std::uint64_t current = co_await g.invoke(fn::get_word_4_via_pointer_68_0031AAC0, 0x0031BF0Cu);
        g.cycles(2);
        if (value != current) {
            g.cycles(3);
            c.r[v0].d[0] = 0u;
            if (value != 4u) {
                g.cycles(3);
                li(c, v0, 1u);
                if (value != 7u) {
                    g.cycles(7);
                    co_return c.r[v0].d[0];
                }
                c.r[v0].d[0] = 0u;
                g.cycles(1);
            }
            g.cycles(2);
        } else {
            c.r[v0].d[0] = 0u;
            g.cycles(1);
        }
    }
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_00135CA0: con a0 distinto de 0 guarda 0x004C0000 - 27016 en a0 + 12 y, para los punteros de a0 + 0, + 4 y + 8 que
// no sean 0, llama a call_136980_if_set_then_136cf0_00136940 con el puntero, despues (si sigue sin ser 0) a su metodo +44 de la tabla de +56 con
// a1 = 1, y pone el campo en 0. Si los 16 bits bajos de a1 (con signo) son mayores que 0 llama a
// operator_delete_00100400(a0). Devuelve a0.
Task release_three_then_delete_135ca0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = u32(self);
    const std::uint64_t flag = c.r[a1].d[0];
    g.cycles(7);
    if (self != 0u) {
        li(c, v0, 0x004C0000u - 27016u);
        g.write32(base + 12u, c.r[v0].w[0]);
        static const std::uint32_t backs[3][2] = {
            {0x00135CDCu, 0x00135CF8u}, {0x00135D10u, 0x00135D2Cu}, {0x00135D44u, 0x00135D60u}};
        for (std::uint32_t i = 0; i < 3u; ++i) {
            const std::uint32_t field = base + 4u * i;
            li(c, a0, g.read32(field));
            g.cycles(i == 0u ? 6u : 3u);
            if (c.r[a0].d[0] != 0u) {
                g.cycles(2);
                co_await g.invoke(fn::call_136980_if_set_then_136cf0_00136940, backs[i][0]);
                li(c, a0, g.read32(field));
                g.cycles(3);
                if (c.r[a0].d[0] != 0u) {
                    g.cycles(4);
                    co_await g.invoke(g.read32(g.read32(c.r[a0].w[0] + 56u) + 44u), backs[i][1], c.r[a0].d[0], 1u);
                }
                g.write32(field, 0u);
                g.cycles(1);
            }
        }
        c.r[v0].d[0] = u64(i64(i16(flag & 0xFFFFu)));
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, 0x00135D7Cu, self);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_001364B0: pone 0 en gp - 29148 y llama en orden a menu_set_global_u16_pair_002B5740, video_mode_select_003527D0 y task_clear_current_global_word_00137930; reserva
// 16 bytes (operator_new_00100590) y, si no es 0, llama a construct_register_global_instance_00137900 con el bloque; llama a task_list_construct_with_capacity_001377F0 con
// (resultado de maybe_task_get_current_global_pointer_00137920, 64) y otra vez a maybe_task_get_current_global_pointer_00137920. Reserva 44 bytes y, si no es 0, guarda 0x004C0000 - 27072 en
// +40, ceros en +0 a +24 y el bloque en gp - 29148. Despues llama a call_31f0d0_with_512_00352720(sp + 32), queue_video_config_change_request_0031EDC0(*(gp - 28672) + 272,
// sp + 32), destroy_0031F080(sp + 32, -1), empty_hook_call_chain_first_002761B0, init_global_time_scale_nodes_0013F1B0, empty_hook_call_chain_second_003591A0, clear_global_half_word_pair_00153B90, new_block_then_register_003BD4D0,
// combat_init_pad_button_bit_maps_002AC4B0 (antes pone 0 en gp - 29116), reset_global_id_clear_word_0019D5D0 (antes pone 0 en gp - 28968, gp - 29108 y gp - 28600) y
// set_global_half_all_ones_00352EF0.
Task call_chain_1364b0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t frame = c.r[sp].w[0];
    const std::uint32_t globals = c.r[gp].w[0];
    g.cycles(5);
    g.write32(globals - 29148u, 0u);
    co_await g.invoke(fn::menu_set_global_u16_pair_002B5740, 0x001364C4u);
    g.cycles(2);
    co_await g.invoke(fn::video_mode_select_003527D0, 0x001364CCu);
    g.cycles(2);
    co_await g.invoke(fn::task_clear_current_global_word_00137930, 0x001364D4u);
    g.cycles(2);
    const std::uint64_t block = co_await g.invoke(fn::operator_new_00100590, 0x001364DCu, 16u);
    g.cycles(2);
    if (block != 0u) {
        g.cycles(2);
        co_await g.invoke(fn::construct_register_global_instance_00137900, 0x001364ECu, block);
    }
    g.cycles(2);
    const std::uint64_t list = co_await g.invoke(fn::maybe_task_get_current_global_pointer_00137920, 0x001364F4u);
    g.cycles(3);
    co_await g.invoke(fn::task_list_construct_with_capacity_001377F0, 0x00136500u, list, 64u);
    g.cycles(2);
    co_await g.invoke(fn::maybe_task_get_current_global_pointer_00137920, 0x00136508u);
    g.cycles(2);
    const std::uint64_t entry = co_await g.invoke(fn::operator_new_00100590, 0x00136510u, 44u);
    g.cycles(2);
    if (entry != 0u) {
        const std::uint32_t p = u32(entry);
        li(c, v1, 0x004C0000u - 27072u);
        g.write32(p + 40u, c.r[v1].w[0]);
        for (std::uint32_t off = 0; off <= 24u; off += 4u) g.write32(p + off, 0u);
        g.cycles(12);
        g.write32(globals - 29148u, p);
        co_await g.loop(0x00136518u);
    }
    g.cycles(2);
    co_await g.invoke(fn::call_31f0d0_with_512_00352720, 0x00136520u, frame + 32u);
    li(c, v0, g.read32(globals - 28672u));
    g.cycles(4);
    co_await g.invoke(fn::queue_video_config_change_request_0031EDC0, 0x00136530u, c.r[v0].w[0] + 272u, frame + 32u);
    g.cycles(3);
    co_await g.invoke(fn::destroy_0031F080, 0x0013653Cu, frame + 32u, 0xFFFFFFFFu);
    g.cycles(2);
    co_await g.invoke(fn::empty_hook_call_chain_first_002761B0, 0x00136544u);
    g.cycles(2);
    co_await g.invoke(fn::init_global_time_scale_nodes_0013F1B0, 0x0013654Cu);
    g.cycles(2);
    co_await g.invoke(fn::empty_hook_call_chain_second_003591A0, 0x00136554u);
    g.cycles(2);
    co_await g.invoke(fn::clear_global_half_word_pair_00153B90, 0x0013655Cu);
    g.cycles(2);
    co_await g.invoke(fn::new_block_then_register_003BD4D0, 0x00136564u);
    g.cycles(2);
    g.write32(globals - 29116u, 0u);
    co_await g.invoke(fn::combat_init_pad_button_bit_maps_002AC4B0, 0x0013656Cu);
    g.write32(globals - 28968u, 0u);
    g.write32(globals - 29108u, 0u);
    g.cycles(4);
    g.write32(globals - 28600u, 0u);
    co_await g.invoke(fn::reset_global_id_clear_word_0019D5D0, 0x0013657Cu);
    g.cycles(2);
    co_await g.invoke(fn::set_global_half_all_ones_00352EF0, 0x00136584u);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_00139E80: con a0 distinto de 0 guarda las tablas 0x004D0000 - 448, - 440 y - 428 en +56, +20 y +36 y
// 0x004D0000 - 368 en +1204, llama al metodo +104 de la tabla de +56; pone 0x004C0000 - 22960 en +1224 y llama a
// clear_fields_then_154ca0_00154110 y a file_request_destruct_00154CD0 con (a0 + 1208, 0); guarda 0x004D0000 + 2192 en +1204 y llama al
// metodo +16 de la tabla de a0 + 60 + 1144 con a0 + 60; termina con task_destruct_00136DC0(a0, 0). Si los 16 bits bajos de
// a1 (con signo) son mayores que 0 llama a operator_delete_00100400(a0). Devuelve a0.
Task destruct_then_delete_139e80(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = u32(self);
    const std::uint64_t flag = c.r[a1].d[0];
    g.cycles(7);
    if (self != 0u) {
        g.write32(base + tarea_tarjeta_memoria::tabla_virtual_unidad, 0x004D0000u - 448u);
        g.write32(base + tarea_tarjeta_memoria::tabla_virtual_caja, 0x004D0000u - 440u);
        li(c, v1, 0x004D0000u - 428u);
        li(c, v0, 0x004D0000u - 368u);
        g.write32(base + tarea_tarjeta_memoria::tabla_virtual, c.r[v1].w[0]);
        g.write32(base + tarea_tarjeta_memoria::tabla_virtual_miembro, c.r[v0].w[0]);
        g.cycles(16);
        co_await g.invoke(g.read32(g.read32(c.r[a0].w[0] + tarea_tarjeta_memoria::tabla_virtual_unidad) + 104u), 0x00139EDCu);
        li(c, a0, base + tarea_tarjeta_memoria::peticion_archivo);
        g.cycles(3);
        if (c.r[a0].d[0] != 0u) {
            li(c, v0, 0x004C0000u - 22960u);
            g.cycles(4);
            g.write32(base + 1224u, c.r[v0].w[0]);
            co_await g.invoke(fn::clear_fields_then_154ca0_00154110, 0x00139F30u);
            g.cycles(3);
            co_await g.invoke(fn::file_request_destruct_00154CD0, 0x00139F3Cu, base + tarea_tarjeta_memoria::peticion_archivo, 0u);
            g.cycles(2);
            li(c, a0, base + tarea_tarjeta_memoria::peticion_tarjeta);
            co_await g.loop(0x00139EECu);
        } else {
            li(c, a0, base + tarea_tarjeta_memoria::peticion_tarjeta);
            g.cycles(1);
        }
        g.cycles(2);
        if (c.r[a0].d[0] != 0u) {
            li(c, v0, 0x004D0000u + 2192u);
            g.write32(base + tarea_tarjeta_memoria::tabla_virtual_miembro, c.r[v0].w[0]);
            g.cycles(7);
            co_await g.invoke(g.read32(g.read32(c.r[a0].w[0] + 1144u) + 16u), 0x00139F60u);
            g.cycles(2);
            c.r[a0].d[0] = self;
            co_await g.loop(0x00139EF8u);
        } else {
            c.r[a0].d[0] = self;
            g.cycles(1);
        }
        g.cycles(2);
        co_await g.invoke(fn::task_destruct_00136DC0, 0x00139F00u, self, 0u);
        c.r[v0].d[0] = u64(i64(i16(flag & 0xFFFFu)));
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, 0x00139F18u, self);
        }
    }
    g.cycles(2);
    c.r[v0].d[0] = self;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// game_mode_language_select_0013A160: si los 16 bits bajos de return_constant_two_002B5760 no valen 2, pone secuenciador::modo en 5 y
// secuenciador::paso en 0. Si valen 2: con paso 0 reserva 112 bytes (operator_new_00100590), los construye con
// maybe_ConstructMenu si no es 0, los guarda en secuenciador::pantalla, llama a task_add_child_00137320 con
// (a0, pantalla) y suma 1 al paso. Con paso 1, si pantalla::estado vale 4, llama al metodo +44 de la tabla de +56 de la
// pantalla (si no es 0), pone pantalla en 0, modo en 5, paso en 0 y llama a create_object_if_empty_00135FE0 con get_game_001363C0.
Task game_mode_language_select_0013A160(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t seq = g.arg(0);
    const std::uint32_t base = u32(seq);
    g.cycles(6);
    const std::uint64_t value = co_await g.invoke(fn::return_constant_two_002B5760, 0x0013A178u);
    c.r[a0].d[0] = value & 0xFFFFu;
    li(c, v1, 2u);
    g.cycles(4);
    if (c.r[a0].d[0] == 2u) {
        c.r[v1].d[0] = g.read16(base + secuenciador::paso);
        li(c, a1, 1u);
        g.cycles(4);
        if (c.r[v1].d[0] != paso_modo::espera_fin_modo) {
            g.cycles(2);
            if (c.r[v1].d[0] != paso_modo::preparar_modo) {
                g.cycles(2);
            } else {
                g.cycles(2);
                const std::uint64_t screen = co_await g.invoke(fn::operator_new_00100590, 0x0013A1B0u, 112u);
                g.cycles(2);
                if (screen != 0u) {
                    g.cycles(2);
                    co_await g.invoke(fn::maybe_ConstructMenu_003564D0, 0x0013A1C0u, screen);
                }
                g.write32(base + secuenciador::pantalla, u32(screen));
                g.cycles(4);
                co_await g.invoke(fn::task_add_child_00137320, 0x0013A1D0u, seq, g.read32(base + secuenciador::pantalla));
                li(c, v1, g.read16(base + secuenciador::paso) + 1u);
                g.cycles(4);
                g.write16(base + secuenciador::paso, u16(c.r[v1].w[0]));
            }
        } else {
            const std::uint32_t screen = g.read32(base + secuenciador::pantalla);
            li(c, a0, screen);
            li(c, v1, 4u);
            li(c, a2, g.read32(screen + pantalla::estado));
            g.cycles(5);
            if (c.r[a2].d[0] != 4u) {
                g.cycles(5);
                co_return c.r[v0].d[0];
            }
            g.cycles(2);
            if (screen != 0u) {
                g.cycles(4);
                co_await g.invoke(g.read32(g.read32(screen + pantalla::tabla_virtual) + 44u), 0x0013A20Cu);
            }
            g.write32(base + secuenciador::pantalla, 0u);
            li(c, v0, 5u);
            g.write32(base + secuenciador::modo, modo_juego::memory_card);
            g.cycles(5);
            g.write16(base + secuenciador::paso, paso_modo::preparar_modo);
            const std::uint64_t game = co_await g.invoke(fn::get_game_001363C0, 0x0013A220u);
            g.cycles(2);
            co_await g.invoke(fn::create_object_if_empty_00135FE0, 0x0013A228u, game);
        }
        g.cycles(6);
        co_return c.r[v0].d[0];
    }
    li(c, v1, 5u);
    g.write32(base + secuenciador::modo, modo_juego::memory_card);
    g.write16(base + secuenciador::paso, paso_modo::preparar_modo);
    g.cycles(8);
    co_return c.r[v0].d[0];
}

// FUN_00138BD0: guarda a1 en a0 + 4, reserva (a1 * 12 + 16) bytes con operator_new_array_00100480 y, si no es 0, los
// construye con construct_new_array_001022A0 (bloque, 0x00140000 - 29456, 0x00140000 - 29856, 12, a1); guarda el resultado
// en a0 + 8. Reserva 80 bytes (operator_new_00100590) y, si no es 0, llama a task_construct_00136ED0(bloque, 1536), guarda
// las tablas 0x004C0000 - 26496, - 26488 y - 26476 en +56, +20 y +36, a0 en +60, 0 en el byte +64, la media palabra de
// (a0) + 4 en +66, ese valor limitado a 10 en +68 y ceros en +70, +72 y el byte +74. Guarda el bloque en a0 + 12, llama a
// task_add_child_00137320 con (*(a0), *(a0 + 12)) y pone el bit 0 en gp - 29140.
Task construct_array_and_task_138bd0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = u32(self);
    g.write32(base + 4u, c.r[a1].w[0]);
    const std::uint32_t count = g.read32(base + 4u);
    li(c, v0, count * 12u);
    g.cycles(15);
    std::uint64_t array = co_await g.invoke(fn::operator_new_array_00100480, 0x00138C0Cu, c.r[v0].w[0] + 16u);
    g.cycles(2);
    if (array != 0u) {
        g.cycles(9);
        array = co_await g.invoke(fn::construct_new_array_001022A0, 0x00138C38u, array, 0x00140000u - 29456u, 0x00140000u - 29856u, 12u,
                                  u64(i64(i32(count))));
        g.cycles(1);
    }
    g.cycles(3);
    g.write32(base + 8u, u32(array));
    const std::uint64_t block = co_await g.invoke(fn::operator_new_00100590, 0x00138C48u, 80u);
    g.cycles(2);
    if (block != 0u) {
        const std::uint32_t p = u32(block);
        g.cycles(3);
        co_await g.invoke(fn::task_construct_00136ED0, 0x00138C5Cu, block, 1536u);
        li(c, v1, 0x004C0000u - 26488u);
        g.write32(p + 56u, 0x004C0000u - 26496u);
        g.write32(p + 20u, c.r[v1].w[0]);
        g.write32(p + 36u, 0x004C0000u - 26476u);
        g.write32(p + 60u, base);
        g.write8(p + 64u, 0u);
        c.r[v0].d[0] = g.read16(g.read32(p + 60u) + 4u);
        g.cycles(16);
        li(c, v1, 10u);
        if (c.r[v0].sd[0] < 10) {
            c.r[v1].d[0] = c.r[v0].d[0];
            g.cycles(1);
        }
        g.write16(p + 66u, u16(c.r[v0].w[0]));
        g.write16(p + 68u, u16(c.r[v1].w[0]));
        g.write16(p + 70u, 0u);
        g.write16(p + 72u, 0u);
        g.write8(p + 74u, 0u);
        g.cycles(5);
    }
    g.write32(base + 12u, u32(block));
    g.cycles(4);
    co_await g.invoke(fn::task_add_child_00137320, 0x00138CC4u, g.read32(base), g.read32(base + 12u));
    li(c, v1, g.read32(c.r[gp].w[0] - gp_::mascara_banderas_globales) | 1u);
    g.write32(c.r[gp].w[0] - gp_::mascara_banderas_globales, c.r[v1].w[0]);
    g.cycles(10);
    co_return c.r[v0].d[0];
}

// game_mode_memory_card_00139D60: con secuenciador::paso 0 reserva 1296 bytes (operator_new_00100590) y, si no es 0, los
// construye con construct_00139FB0, guarda las tablas 0x004C0000 - 26336, - 26328 y - 26316 en +56, +20 y +36 y 0x004C0000 -
// 26256 en +1204, llama al metodo +100 de la tabla de +56 y a game_mode_shift_u16_history_1272_00139F80 con el bloque. Guarda el bloque en
// secuenciador::pantalla, llama a task_add_child_00137320 con (a0, pantalla) y suma 1 al paso. Con paso 1, si
// pantalla::estado vale 4, llama a set_flag_from_state_001CE870 con juego::reproductor_flujos de get_game_001363C0 (que llama dos veces),
// llama al metodo +44 de la tabla de la pantalla con a1 = 1 (si no es 0), pone pantalla en 0, modo en 6 y paso en 0.
Task game_mode_memory_card_00139D60(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t seq = g.arg(0);
    const std::uint32_t base = u32(seq);
    li(c, v1, 1u);
    c.r[a0].d[0] = g.read16(base + secuenciador::paso);
    g.cycles(9);
    if (c.r[a0].d[0] != paso_modo::espera_fin_modo) {
        g.cycles(2);
        if (c.r[a0].d[0] != paso_modo::preparar_modo) {
            g.cycles(6);
            co_return c.r[v0].d[0];
        }
        g.cycles(2);
        const std::uint64_t screen = co_await g.invoke(fn::operator_new_00100590, 0x00139D9Cu, 1296u);
        const std::uint32_t block = u32(screen);
        g.cycles(2);
        if (screen != 0u) {
            g.cycles(2);
            co_await g.invoke(fn::construct_00139FB0, 0x00139DACu, screen);
            g.write32(block + 56u, 0x004C0000u - 26336u);
            g.write32(block + 20u, 0x004C0000u - 26328u);
            li(c, v1, 0x004C0000u - 26316u);
            li(c, v0, 0x004C0000u - 26256u);
            g.write32(block + 36u, 0x004C0000u - 26316u);
            g.write32(block + 1204u, 0x004C0000u - 26256u);
            g.cycles(16);
            co_await g.invoke(g.read32(g.read32(block + 56u) + 100u), 0x00139DECu, screen);
            g.cycles(2);
            co_await g.invoke(fn::game_mode_shift_u16_history_1272_00139F80, 0x00139DF4u, screen);
        }
        g.write32(base + secuenciador::pantalla, block);
        g.cycles(4);
        co_await g.invoke(fn::task_add_child_00137320, 0x00139E04u, seq, g.read32(base + secuenciador::pantalla));
        li(c, v1, g.read16(base + secuenciador::paso) + 1u);
        g.cycles(4);
        g.write16(base + secuenciador::paso, u16(c.r[v1].w[0]));
    } else {
        li(c, v1, 4u);
        li(c, a0, g.read32(g.read32(base + secuenciador::pantalla) + pantalla::estado));
        g.cycles(5);
        if (c.r[a0].d[0] == 4u) {
            g.cycles(2);
            co_await g.invoke(fn::get_game_001363C0, 0x00139E30u);
            g.cycles(2);
            const std::uint64_t game = co_await g.invoke(fn::get_game_001363C0, 0x00139E38u);
            g.cycles(2);
            co_await g.invoke(fn::set_flag_from_state_001CE870, 0x00139E40u,
                              g.read32(u32(game) + juego::reproductor_flujos));
            const std::uint32_t screen = g.read32(base + secuenciador::pantalla);
            li(c, a0, screen);
            g.cycles(3);
            if (screen != 0u) {
                g.cycles(4);
                co_await g.invoke(g.read32(g.read32(screen + pantalla::tabla_virtual) + 44u), 0x00139E5Cu, screen, 1u);
            }
            g.write32(base + secuenciador::pantalla, 0u);
            li(c, v1, 6u);
            g.write32(base + secuenciador::modo, modo_juego::logos);
            g.write16(base + secuenciador::paso, paso_modo::preparar_modo);
            g.cycles(4);
        }
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// game_mode_boot_0013A400: con secuenciador::paso 0 llama dos veces a get_game_001363C0 y a stream_object_setup_001CCB90 con
// (juego::banco_sonidos, 8213, 0x001E0000) y suma 1 al paso. Con paso 1 llama dos veces a get_game_001363C0 y a
// sound_bank_load_step_return_pending_001CC980 con juego::banco_sonidos; si devuelve 0, suma 1 al paso. Con paso 2 llama a FUN_002B5760: si la media
// palabra baja vale 2, pone modo en 4 y paso en 0; si vale 0, llama a maybe_SetVoice y SetLanguage con 0 y pone modo en 5
// y paso en 0.
Task game_mode_boot_0013A400(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t seq = g.arg(0);
    const std::uint32_t base = u32(seq);
    li(c, v1, 2u);
    c.r[a0].d[0] = g.read16(base + secuenciador::paso);
    g.cycles(9);
    if (c.r[a0].d[0] != paso_modo::aplica_idioma) {
        li(c, v1, 1u);
        g.cycles(3);
        if (c.r[a0].d[0] != paso_modo::espera_fin_modo) {
            g.cycles(2);
            if (c.r[a0].d[0] != paso_modo::preparar_modo) {
                g.cycles(6);
                co_return c.r[v0].d[0];
            }
            g.cycles(2);
            co_await g.invoke(fn::get_game_001363C0, 0x0013A448u);
            g.cycles(2);
            const std::uint64_t game = co_await g.invoke(fn::get_game_001363C0, 0x0013A450u);
            g.cycles(4);
            co_await g.invoke(fn::stream_object_setup_001CCB90, 0x0013A460u,
                              g.read32(u32(game) + juego::banco_sonidos), 8213u, 0x001E0000u);
            li(c, v1, g.read16(base + secuenciador::paso) + 1u);
            g.cycles(4);
            g.write16(base + secuenciador::paso, u16(c.r[v1].w[0]));
        } else {
            g.cycles(2);
            co_await g.invoke(fn::get_game_001363C0, 0x0013A478u);
            g.cycles(2);
            const std::uint64_t game = co_await g.invoke(fn::get_game_001363C0, 0x0013A480u);
            g.cycles(2);
            const std::uint64_t busy = co_await g.invoke(fn::sound_bank_load_step_return_pending_001CC980, 0x0013A488u,
                                                         g.read32(u32(game) + juego::banco_sonidos));
            std::uint32_t count = 0u;
            g.cycles(2);
            if (busy != 0u) {
                li(c, v1, 1u);
                count = 1u;
                g.cycles(2);
            }
            li(c, v1, count);
            g.cycles(3);
            if (count == 0u) {
                li(c, v1, g.read16(base + secuenciador::paso) + 1u);
                g.cycles(4);
                g.write16(base + secuenciador::paso, u16(c.r[v1].w[0]));
            }
        }
    } else {
        g.cycles(2);
        const std::uint64_t state = co_await g.invoke(fn::return_constant_two_002B5760, 0x0013A4BCu);
        c.r[a0].d[0] = state & 65535u;
        li(c, v1, 2u);
        g.cycles(4);
        if (c.r[a0].d[0] != 2u) {
            g.cycles(2);
            if (c.r[a0].d[0] != 0u) {
                g.cycles(2);
            } else {
                g.cycles(2);
                co_await g.invoke(fn::maybe_SetVoice_002B5730, 0x0013A4E4u, 0u);
                g.cycles(2);
                co_await g.invoke(fn::SetLanguage_002B5720, 0x0013A4ECu, 0u);
                li(c, v1, 5u);
                g.write32(base + secuenciador::modo, modo_juego::memory_card);
                g.cycles(4);
                g.write16(base + secuenciador::paso, paso_modo::preparar_modo);
            }
        } else {
            li(c, v1, 4u);
            g.write32(base + secuenciador::modo, modo_juego::eleccion_idioma);
            g.write16(base + secuenciador::paso, paso_modo::preparar_modo);
            g.cycles(3);
        }
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_0013A920: si a0 no es 0, escribe 0x004C0000 - 26336, - 26328, - 26316 y - 26256 y despues 0x004D0000 - 448, - 440,
// - 428 y - 368 en +56, +20, +36 y +1204 y llama al metodo +104 de la tabla de +56. Si a0 + 1208 no es 0, escribe
// 0x004C0000 - 22960 en +1224 y llama a clear_fields_then_154ca0_00154110 y a file_request_destruct_00154CD0 con (a0 + 1208, 0). Si a0 + 60 no
// es 0, escribe 0x004D0000 + 2192 en +1204 y llama al metodo +16 de la tabla de +1204 con a0 + 60. Llama a
// task_destruct_00136DC0 con (a0, 0) y, si la media palabra baja de a1 (con signo) es > 0, a operator_delete_00100400.
// Devuelve a0.
Task screen_destruct_0013A920(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = u32(self);
    const std::uint64_t flag = c.r[a1].d[0];
    g.cycles(7);
    if (self != 0u) {
        li(c, v1, 0x004C0000u - 26316u);
        li(c, v0, 0x004C0000u - 26256u);
        g.write32(base + 56u, 0x004C0000u - 26336u);
        g.write32(base + 20u, 0x004C0000u - 26328u);
        g.write32(base + 36u, 0x004C0000u - 26316u);
        g.cycles(13);
        g.write32(base + 1204u, 0x004C0000u - 26256u);
        li(c, v1, 0x004D0000u - 428u);
        li(c, v0, 0x004D0000u - 368u);
        g.write32(base + 56u, 0x004D0000u - 448u);
        g.write32(base + 20u, 0x004D0000u - 440u);
        g.write32(base + 36u, 0x004D0000u - 428u);
        g.write32(base + 1204u, 0x004D0000u - 368u);
        g.cycles(16);
        co_await g.invoke(g.read32(g.read32(base + 56u) + 104u), 0x0013A9B0u, self);
        li(c, a0, base + 1208u);
        g.cycles(3);
        if (c.r[a0].d[0] != 0u) {
            li(c, v0, 0x004C0000u - 22960u);
            g.cycles(4);
            g.write32(base + 1224u, 0x004C0000u - 22960u);
            co_await g.invoke(fn::clear_fields_then_154ca0_00154110, 0x0013AA04u, base + 1208u);
            g.cycles(3);
            co_await g.invoke(fn::file_request_destruct_00154CD0, 0x0013AA10u, base + 1208u, 0u);
            g.cycles(2);
            li(c, a0, base + 60u);
            co_await g.loop(0x0013A9C0u);
        } else {
            li(c, a0, base + 60u);
            g.cycles(1);
        }
        g.cycles(2);
        if (c.r[a0].d[0] != 0u) {
            li(c, v0, 0x004D0000u + 2192u);
            g.write32(base + 1204u, 0x004D0000u + 2192u);
            g.cycles(7);
            co_await g.invoke(g.read32(g.read32(base + 60u + 1144u) + 16u), 0x0013AA34u, base + 60u);
            g.cycles(2);
            c.r[a0].d[0] = self;
            co_await g.loop(0x0013A9CCu);
        } else {
            c.r[a0].d[0] = self;
            g.cycles(1);
        }
        g.cycles(2);
        co_await g.invoke(fn::task_destruct_00136DC0, 0x0013A9D4u, self, 0u);
        c.r[v0].sd[0] = i16(flag & 0xFFFFu);
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, 0x0013A9ECu, self);
        }
    }
    g.cycles(2);
    c.r[v0].d[0] = self;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_0031B910: llama a construct_object_two_fields_15_0031B190 con a0 y escribe 0x004D0000 - 16064 en +0, 10 en +64, 2 en +68, a3 en +20, a1 en +44,
// a2 en +48, 0 en +24, +28, +32, +36, +40, +52, +56, +60 y en el byte +136. Llama a construct_clear_word_4_byte_14_003296A0 con a0 + 140, pide
// (+20) * 8 bytes a operator_new_array_00100480, los guarda en +24 y llama a libc_memset_00124DC0 con (bloque, 0, (+20) * 8).
// Escribe en +28, +32, +36 y +40 el bloque mas 0, 2, 4 y 6 veces (+20) y llama a libc_memset_00124DC0 con
// (a0 + 72, 0, 64, (+20) * 2). Pide 320 bytes a operator_new_array_00100480, los guarda en +56 y escribe en +60 el
// resultado + 63 redondeado a 64 hacia abajo. Llama a maybe_pad_port_open_aligned_buffer_001349F8 con (+44, +48, +60) y escribe 1 en +12 si devuelve 1 y
// 2 si no. Llama a pad_device_install_controller_for_mode_0031B660 con a0 y devuelve a0.
Task construct_0031B910(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = u32(self);
    const std::uint32_t arg1 = u32(c.r[a1].d[0]);
    const std::uint32_t arg2 = u32(c.r[a2].d[0]);
    const std::uint32_t arg3 = u32(c.r[a3].d[0]);
    g.cycles(11);
    co_await g.invoke(fn::construct_object_two_fields_15_0031B190, 0x0031B93Cu, self);
    g.write32(base, 0x004D0000u - 16064u);
    g.write32(base + 64u, 10u);
    g.write32(base + 68u, 2u);
    g.write32(base + 20u, arg3);
    g.write32(base + 44u, arg1);
    g.write32(base + 48u, arg2);
    g.write32(base + 24u, 0u);
    g.write32(base + 28u, 0u);
    g.write32(base + 32u, 0u);
    g.write32(base + 36u, 0u);
    g.write32(base + 40u, 0u);
    g.write32(base + 52u, 0u);
    g.write32(base + 56u, 0u);
    g.write32(base + 60u, 0u);
    li(c, v1, 10u);
    li(c, v0, 2u);
    g.cycles(21);
    g.write8(base + 136u, 0u);
    co_await g.invoke(fn::construct_clear_word_4_byte_14_003296A0, 0x0031B990u, base + 140u);
    li(c, v0, g.read32(base + 20u));
    g.cycles(3);
    const std::uint64_t table = co_await g.invoke(fn::operator_new_array_00100480, 0x0031B99Cu, c.r[v0].w[0] << 3);
    g.write32(base + 24u, u32(table));
    li(c, v0, g.read32(base + 20u));
    g.cycles(6);
    co_await g.invoke(fn::libc_memset_00124DC0, 0x0031B9B4u, table, 0u, c.r[v0].w[0] << 3);
    const std::uint32_t count = g.read32(base + 20u);
    const std::uint32_t start = g.read32(base + 24u);
    li(c, t0, count);
    li(c, t1, start);
    li(c, v1, start + (count << 1));
    li(c, v0, start + (((count << 1) + count) << 1));
    g.write32(base + 28u, start);
    g.write32(base + 36u, start + (count << 2));
    g.write32(base + 32u, start + (count << 1));
    g.cycles(17);
    g.write32(base + 40u, start + (((count << 1) + count) << 1));
    co_await g.invoke(fn::libc_memset_00124DC0, 0x0031B9F8u, base + 72u, 0u, 64u, count << 1);
    g.cycles(2);
    const std::uint64_t buffer = co_await g.invoke(fn::operator_new_array_00100480, 0x0031BA00u, 320u);
    g.write32(base + 56u, u32(buffer));
    const std::uint32_t rounded = u32(buffer) + 63u;
    li(c, v1, rounded);
    g.cycles(4);
    std::uint32_t blocks = u32(i32(rounded) >> 6);
    if (c.r[v1].sd[0] < 0) {
        blocks = u32(i32(rounded + 63u) >> 6);
        g.cycles(2);
    }
    li(c, v0, blocks);
    const std::uint32_t aligned = blocks << 6;
    g.cycles(5);
    g.write32(base + 60u, aligned);
    const std::uint64_t state =
        co_await g.invoke(fn::maybe_pad_port_open_aligned_buffer_001349F8, 0x0031BA2Cu, g.read32(base + 44u), g.read32(base + 48u), aligned);
    li(c, v1, 1u);
    g.cycles(3);
    if (state == 1u) {
        g.cycles(2);
        g.write32(base + 12u, 1u);
    } else {
        li(c, v0, 2u);
        g.write32(base + 12u, 2u);
        g.cycles(2);
    }
    g.cycles(2);
    co_await g.invoke(fn::pad_device_install_controller_for_mode_0031B660, 0x0031BA50u, self);
    c.r[v0].d[0] = self;
    g.cycles(8);
    co_return c.r[v0].d[0];
}

// memory_allocator_init_00101460: guarda a1 (bloque) en *a0 y escribe "MEM" en el bloque. Con math_round_up_to_multiple_00101BB0(32, 64) llena
// bloque + 4, escribe 32769 y 0xFFFF en las medias palabras +8 y +10 y con otra llamada deja bloque + resultado en +20; copia
// +20 en +12 y +16, escribe 0x00410000 - 30416 en +24 y 0 en +28. Sobre la cabecera de *(*a0 + 16) escribe "MEM", +4 =
// a2 - 2 * math_round_up_to_multiple_00101BB0(32, 64), +8 = 0, +10 = 0xFFFF, +20 = cabecera + math_round_up_to_multiple_00101BB0(32, 64), +12/+16 = *a0, +24 = 0x00410000 -
// 30416 y +28 = 0. Llama a memory_free_list_insert_block_00101610(a0 + 12, *(*a0 + 16)), escribe 1 en a0 + 8, convierte a2 a float (sin signo), lo
// divide dos veces por 1024.0 y lo pasa en f12 a convert_float_to_double_0011F118; termina con format_print_to_standard_output_00125FC8(0x00410000 - 30400, a1, a1 + a2, v0).
Task memory_allocator_init_00101460(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = u32(g.arg(0));
    const std::uint64_t block = c.r[a1].d[0];
    const std::uint32_t block_base = u32(block);
    const std::uint64_t size = c.r[a2].d[0];
    li(c, v1, 77u);
    li(c, v0, 69u);
    g.write32(self, block_base);
    g.write8(block_base, 77u);
    g.write8(block_base + 1u, 69u);
    g.write8(block_base + 2u, 77u);
    g.cycles(18);
    co_await g.invoke(fn::math_round_up_to_multiple_00101BB0, 0x001014A8u, 32u, 64u);
    g.write32(block_base + 4u, c.r[v0].w[0]);
    g.write16(block_base + 8u, 32769u);
    li(c, v0, 0xFFFFFFFFu);
    g.cycles(8);
    g.write16(block_base + 10u, 0xFFFFu);
    co_await g.invoke(fn::math_round_up_to_multiple_00101BB0, 0x001014C8u, 32u, 64u);
    g.write32(block_base + 20u, block_base + c.r[v0].w[0]);
    const std::uint32_t mark = 0x00410000u - 30416u;
    g.write32(block_base + 12u, g.read32(block_base + 20u));
    li(c, a3, g.read32(block_base + 20u));
    g.write32(block_base + 16u, c.r[a3].w[0]);
    g.write32(block_base + 24u, mark);
    g.write32(block_base + 28u, 0u);
    li(c, a2, g.read32(self));
    const std::uint32_t head = g.read32(c.r[a2].w[0] + 16u);
    li(c, v1, 77u);
    li(c, v0, 69u);
    g.write8(head, 77u);
    g.write8(head + 1u, 69u);
    g.write8(head + 2u, 77u);
    g.cycles(20);
    co_await g.invoke(fn::math_round_up_to_multiple_00101BB0, 0x00101518u, 32u, 64u);
    li(c, v1, u32(size) - (c.r[v0].w[0] << 1));
    g.write32(head + 4u, c.r[v1].w[0]);
    g.write16(head + 8u, 0u);
    li(c, v0, 0xFFFFFFFFu);
    g.cycles(9);
    g.write16(head + 10u, 0xFFFFu);
    co_await g.invoke(fn::math_round_up_to_multiple_00101BB0, 0x0010153Cu, 32u, 64u);
    g.write32(head + 20u, head + c.r[v0].w[0]);
    li(c, v0, mark);
    li(c, v1, g.read32(self));
    g.write32(head + 16u, c.r[v1].w[0]);
    g.write32(head + 12u, c.r[v1].w[0]);
    g.write32(head + 24u, mark);
    g.write32(head + 28u, 0u);
    li(c, v0, g.read32(self));
    g.cycles(13);
    co_await g.invoke(fn::memory_free_list_insert_block_00101610, 0x00101570u, self + 12u, g.read32(c.r[v0].w[0] + 16u));
    li(c, v0, 1u);
    g.cycles(3);
    g.write32(self + 8u, 1u);
    if (i64(size) >= 0) {
        g.cycles(3);
        c.f[0] = fp::cvt_s_w(u32(size));
    } else {
        c.r[v1].d[0] = word(u32(size) >> 1) | (size & 1u);
        c.r[v0].d[0] = size & 1u;
        c.f[0] = fp::cvt_s_w(c.r[v1].w[0]);
        c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[0]);
        g.cycles(7);
    }
    li(c, v0, f32(1024.0f));
    const std::uint32_t scale = 0x44800000u;
    c.f[0] = fp::ee::div(c.fcr31, c.f[0], scale);
    c.f[12] = fp::ee::div(c.fcr31, c.f[0], scale);
    g.cycles(11);
    co_await g.invoke(fn::convert_float_to_double_0011F118, 0x001015D0u);
    g.cycles(6);
    co_await g.invoke(fn::format_print_to_standard_output_00125FC8, 0x001015E8u, 0x00410000u - 30400u, block, block_base + u32(size),
                      c.r[v0].d[0]);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_00139040: cuenta los nodos de un arbol: devuelve 1 mas los nodos de los hijos *(a0 + 4) y *(a0 + 8); cada hijo
// apunta 24 bytes antes de su nodo, cuyos hijos estan en +28 y +32 del puntero. Los dos niveles siguientes van en linea
// y el tercero se cuenta llamando de nuevo a count_nodes_00139040(hijo + 24).
Task count_nodes_00139040(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t node = u32(g.arg(0));
    static constexpr std::uint32_t backs[8] = {0x00139098u, 0x001390B0u, 0x001390DCu, 0x001390F4u,
                                               0x00139134u, 0x0013914Cu, 0x00139178u, 0x00139190u};
    std::uint32_t total = 1u;
    g.cycles(12);
    for (std::uint32_t side = 0; side < 2u; ++side) {
        if (side == 1u) g.cycles(3);
        const std::uint32_t mid = g.read32(node + 4u + 4u * side);
        if (mid == 0u) continue;
        g.cycles(4);
        std::uint32_t mid_total = 1u;
        for (std::uint32_t mid_side = 0; mid_side < 2u; ++mid_side) {
            if (mid_side == 1u) g.cycles(3);
            const std::uint32_t low = g.read32(mid + 28u + 4u * mid_side);
            if (low == 0u) continue;
            g.cycles(4);
            std::uint32_t low_total = 1u;
            for (std::uint32_t low_side = 0; low_side < 2u; ++low_side) {
                if (low_side == 1u) g.cycles(3);
                const std::uint32_t leaf = g.read32(low + 28u + 4u * low_side);
                if (leaf == 0u) continue;
                g.cycles(2);
                co_await g.invoke(fn::count_nodes_00139040, backs[4u * side + 2u * mid_side + low_side], leaf + 24u);
                low_total += c.r[v0].w[0];
                g.cycles(1);
            }
            mid_total += low_total;
            g.cycles(1);
        }
        total += mid_total;
        g.cycles(1);
    }
    c.r[v0].d[0] = word(total);
    g.cycles(10);
    co_return c.r[v0].d[0];
}

// FUN_00136040: game_construct_00136040. a0 = juego. Llama a format_print_to_standard_output_00125FC8(0x0040B7D0), pone 0 en gp - 29140 y llama a
// set_bit_in_global_flag_word_00139280(0). Crea el banco de sonidos (operator_new_00100590(72) y sound_bank_construct_001CCFA0) en
// juego::banco_sonidos y llama a su metodo +12 de la tabla +68 con 4; crea el reproductor de flujos (12 bytes,
// construct_object_vtable_at_8_001CEDE0) en juego::reproductor_flujos y llama a voice_set_construct_001CECF0; llama a store_byte_between_calls_00100230(0). Arma en juego::tareas un
// bloque de 16 bytes (tabla 0x004B9678 en +12) con tres tareas en +0 (732 bytes, construct_with_array_0013B340), +4 (72 bytes,
// game_sequence_construct_0013A8C0) y +8 (80 bytes, task_construct_vtables_00154660), cada una iniciada (pad_init_both_ports_0013B2F0, game_sequencer_reset_0013A8A0,
// FUN_00154510) y agregada con call_137400_then_method_72_001373A0 a lo que devuelve maybe_task_get_current_global_pointer_00137920. Copia *0x005277E0 en +32, pone 0 en
// juego::carga_en_curso y en +36, llama a random_seed_mt19937_001AFAD0(1) y afs_open_001546F0, crea en +8 un objeto de
// 928 bytes (camera_construct_0015E9E0 con *(gp - 28672) y 4096) y lo configura con camera_view_create_frame_sprite_0015E640 y el rectangulo (0, 0,
// get_screen_width_512_float_003526F0, video_mode_screen_height_003526C0) en enteros; crea en +12 uno de 496 bytes (layer_owner_construct_with_three_lists_0031A290 con 100, 100,
// 100) y lo pasa a pointer_array_insert_at_index_00321C40. Termina con format_print_to_standard_output_00125FC8(0x0040B7F0).
Task game_construct_00136040(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t game = g.arg(0);
    const std::uint32_t base = u32(game);
    const std::uint32_t frame = c.r[sp].w[0];
    g.cycles(9);
    co_await g.invoke(fn::format_print_to_standard_output_00125FC8, 0x00136064u, 0x0040B7D0u);
    g.cycles(3);
    g.write32(c.r[gp].w[0] - gp_::mascara_banderas_globales, 0u);
    co_await g.invoke(fn::set_bit_in_global_flag_word_00139280, 0x00136070u, 0u);
    g.cycles(2);
    co_await g.invoke(fn::operator_new_00100590, 0x00136078u, 72u);
    g.cycles(2);
    std::uint64_t made = c.r[v0].d[0];
    if (made != 0u) {
        g.cycles(2);
        co_await g.invoke(fn::sound_bank_construct_001CCFA0, 0x00136088u, made);
    }
    g.write32(base + juego::banco_sonidos, u32(made));
    const std::uint32_t sounds = g.read32(base + juego::banco_sonidos);
    g.cycles(6);
    co_await g.invoke(g.read32(g.read32(sounds + banco_sonido::tabla_virtual) + 12u), 0x001360A0u, sounds, 4u);
    g.cycles(2);
    co_await g.invoke(fn::operator_new_00100590, 0x001360A8u, 12u);
    g.cycles(2);
    made = c.r[v0].d[0];
    if (made != 0u) {
        g.cycles(2);
        co_await g.invoke(fn::construct_object_vtable_at_8_001CEDE0, 0x001360B8u, made);
    }
    g.write32(base + juego::reproductor_flujos, u32(made));
    g.cycles(3);
    co_await g.invoke(fn::voice_set_construct_001CECF0, 0x001360C4u, g.read32(base + juego::reproductor_flujos));
    g.cycles(2);
    co_await g.invoke(fn::store_byte_between_calls_00100230, 0x001360CCu, 0u);
    g.cycles(2);
    co_await g.invoke(fn::operator_new_00100590, 0x001360D4u, 16u);
    g.cycles(2);
    if (c.r[v0].d[0] != 0u) {
        const std::uint32_t block = c.r[v0].w[0];
        li(c, v1, 0x004B9678u);
        g.write32(block + 12u, 0x004B9678u);
        g.write32(block, 0u);
        g.write32(block + 4u, 0u);
        g.cycles(7);
        g.write32(block + 8u, 0u);
        co_await g.loop(0x001360DCu);
    }
    g.write32(base + juego::tareas, c.r[v0].w[0]);
    const std::uint32_t tasks = g.read32(base + juego::tareas);
    g.cycles(4);
    struct Part {
        std::uint32_t size, construct, start, after_new, after_construct, after_start, after_list, after_add;
    };
    static constexpr Part kParts[3] = {
        {732u, 0x0013B340u, 0x0013B2F0u, 0x001360ECu, 0x001360FCu, 0x00136108u, 0x00136110u, 0x0013611Cu},
        {72u, 0x0013A8C0u, 0x0013A8A0u, 0x00136124u, 0x00136134u, 0x00136140u, 0x00136148u, 0x00136154u},
        {80u, 0x00154660u, 0x00154510u, 0x0013615Cu, 0x0013616Cu, 0x00136178u, 0x00136180u, 0x0013618Cu},
    };
    for (std::uint32_t i = 0u; i < 3u; ++i) {
        const Part &part = kParts[i];
        if (i != 0u) g.cycles(2);
        co_await g.invoke(fn::operator_new_00100590, part.after_new, part.size);
        g.cycles(2);
        made = c.r[v0].d[0];
        if (made != 0u) {
            g.cycles(2);
            co_await g.invoke(part.construct, part.after_construct, made);
        }
        g.write32(tasks + tareas_base::secuenciador * i, u32(made));
        g.cycles(3);
        co_await g.invoke(part.start, part.after_start, g.read32(tasks + tareas_base::secuenciador * i));
        g.cycles(2);
        co_await g.invoke(fn::maybe_task_get_current_global_pointer_00137920, part.after_list);
        g.cycles(3);
        co_await g.invoke(fn::call_137400_then_method_72_001373A0, part.after_add, c.r[v0].d[0], g.read32(tasks + tareas_base::secuenciador * i));
    }
    li(c, v0, g.read32(dato::contador_vblank));
    g.write32(base + juego::vblank_inicial, c.r[v0].w[0]);
    g.write8(base + juego::carga_en_curso, 0u);
    g.cycles(7);
    g.write32(base + 36u, 0u);
    co_await g.invoke(fn::random_seed_mt19937_001AFAD0, 0x001361A8u, 1u);
    g.cycles(2);
    co_await g.invoke(fn::afs_open_001546F0, 0x001361B0u);
    g.cycles(2);
    co_await g.invoke(fn::video_mode_screen_height_003526C0, 0x001361B8u);
    c.f[0] = fp::cvt_w_s(c.f[0]);
    const std::uint32_t height = c.f[0];
    g.cycles(4);
    co_await g.invoke(fn::get_screen_width_512_float_003526F0, 0x001361C8u);
    c.f[0] = fp::cvt_w_s(c.f[0]);
    li(c, v0, c.f[0]);
    g.write32(frame + 76u, height);
    g.write32(frame + 64u, 0u);
    g.write32(frame + 68u, 0u);
    g.cycles(8);
    g.write32(frame + 72u, c.r[v0].w[0]);
    co_await g.invoke(fn::operator_new_00100590, 0x001361E8u, 928u);
    g.cycles(2);
    made = c.r[v0].d[0];
    if (made != 0u) {
        g.cycles(4);
        co_await g.invoke(fn::camera_construct_0015E9E0, 0x00136200u, made, g.read32(c.r[gp].w[0] - gp_::puntero_contexto_grafico), 4096u);
    }
    g.write32(base + juego::camara_principal, u32(made));
    g.cycles(4);
    co_await g.invoke(fn::camera_view_create_frame_sprite_0015E640, 0x00136210u, g.read32(base + juego::camara_principal), frame + 64u);
    g.cycles(2);
    co_await g.invoke(fn::operator_new_00100590, 0x00136218u, 496u);
    g.cycles(2);
    made = c.r[v0].d[0];
    if (made != 0u) {
        const std::uint32_t object = u32(made);
        g.cycles(5);
        co_await g.invoke(fn::layer_owner_construct_with_three_lists_0031A290, 0x0013627Cu, made, 100u, 100u, 100u);
        const std::uint32_t inner = object + 240u;
        g.cycles(6);
        g.write32(object + 240u, inner + 4u);
        co_await g.invoke(fn::pointer_array_construct_with_capacity_00321E50, 0x00136294u, inner + 4u, 16u, 0u);
        g.cycles(2);
        co_await g.invoke(fn::set_table_then_calls_0031C550, 0x0013629Cu, inner + 32u);
        g.write32(inner + 240u, inner);
        li(c, v0, dato::tv_camara_vista);
        g.write32(object + 144u, dato::tv_camara_vista);
        g.cycles(7);
        co_await g.invoke(fn::set_pointer_236_update_flag_0031A180, 0x001362B8u, made, object + 272u);
        g.cycles(2);
        g.write32(base + 12u, object);
        co_await g.loop(0x00136224u);
    } else {
        g.write32(base + 12u, 0u);
        g.cycles(1);
    }
    const std::uint32_t view = g.read32(g.read32(base + juego::camara_principal) + 560u);
    li(c, v0, g.read32(base + juego::camara_principal));
    g.cycles(5);
    co_await g.invoke(fn::pointer_array_insert_at_index_00321C40, 0x00136238u, view, g.read32(base + 12u), g.read32(view + 16u));
    g.cycles(3);
    co_await g.invoke(fn::format_print_to_standard_output_00125FC8, 0x00136244u, 0x0040B7F0u);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_00138D40: a0 = menu. Segun el byte +64: con 1 llama a count_nodes_00139040(*(menu + 32) + 24) si +32 no es 0 y, si
// devuelve 0, borra el byte +1 de la entrada actual (tabla de 12 bytes en *(*(menu + 60) + 8), indice en +70), pone 0
// en +64 y suma 1 a la media palabra +0; con 0 lee pad_get_repeated_0013B120(get_pads_00135C90(), -1): el bit 16 resta
// 1 a la posicion +70 y el bit 64 le suma 1, con vuelta (byte +74) o tope segun el total +66, ajusta el inicio visible
// +72 con el alto +68 y llama a sound_bank_play_001CC8C0(banco, 1, 127, 64) salvo si llego al borde con +74 en 0;
// despues, si pad_get_pressed_0013B180(get_pads_00135C90(), -1) tiene el bit 16384, llama a
// sound_bank_play_001CC8C0(banco, 2, 127, 64) y, si el byte +0 de la entrada no es 0, pone 0 en *(menu + 60) + 16,
// llama a task_add_child_00137320(menu, *(entrada + 4)) y pone 1 en el byte +1 de la entrada y en +64.
Task step_menu_138d40(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self64 = g.arg(0);
    const std::uint32_t self = u32(self64);
    const auto position = [&g, self](std::uint32_t offset) -> std::int32_t {
        return i16(g.read16(self + offset));
    };
    const auto entry_at = [&g, self]() -> std::uint32_t {
        const std::uint32_t list = g.read32(self + 60u);
        return g.read32(list + 8u) + u32(g.read16(self + 70u)) * 12u;
    };
    const std::uint32_t state = g.read8(self + 64u);
    c.r[a0].d[0] = state;  // el original deja el estado en a0 (llega asi a get_pads_00135C90)
    c.r[v1].d[0] = 1u;  // el original compara el estado con v1 = 1
    g.cycles(9);
    if (state == 1u) {
        const std::uint32_t owner = g.read32(self + 32u);
        li(c, v1, owner);
        c.r[a0].d[0] = 0u;  // el original deja en a0 el resultado (0 si no hay dueno)
        g.cycles(3);
        std::uint64_t busy = 0u;
        if (owner != 0u) {
            g.cycles(2);
            co_await g.invoke(fn::count_nodes_00139040, 0x00138FCCu, owner + 24u);
            busy = c.r[v0].d[0];
            c.r[a0].d[0] = busy;
            g.cycles(1);
        }
        g.cycles(2);
        if (busy != 0u) {
            g.cycles(5);
            co_return c.r[v0].d[0];
        }
        const std::uint32_t index = g.read16(self + 70u);
        g.write8(entry_at() + 1u, 0u);
        c.r[a1].d[0] = index;  // el original deja el indice en a1 y el indice * 12 en a0
        li(c, a0, index * 12u);
        g.write8(self + 64u, 0u);
        const std::uint32_t count = g.read16(self) + 1u;
        g.write16(self, u16(count));
        c.r[v1].d[0] = count;
        g.cycles(12);
        g.cycles(6);
        co_return c.r[v0].d[0];
    }
    g.cycles(2);
    if (state != 0u) {
        g.cycles(2);
        g.cycles(6);
        co_return c.r[v0].d[0];
    }
    g.cycles(2);
    co_await g.invoke(fn::get_pads_00135C90, 0x00138D7Cu);
    g.cycles(3);
    co_await g.invoke(fn::pad_get_repeated_0013B120, 0x00138D88u, c.r[v0].d[0], 0xFFFFFFFFu);
    const std::uint32_t buttons = c.r[v0].w[0] & 0xFFFFu;
    g.cycles(4);
    // Ajusta el inicio visible +72 para que la posicion +70 quede dentro del alto +68.
    struct Backs {
        std::uint32_t loop_at, first, second, sound;
    };
    static constexpr Backs kUp = {0x00138E2Cu, 0x00138E3Cu, 0x00138E44u, 0x00138E58u};
    static constexpr Backs kDown = {0x00138EFCu, 0x00138F0Cu, 0x00138F14u, 0x00138F28u};
    for (std::uint32_t pass = 0u; pass < 2u; ++pass) {
        const bool up = pass == 0u;
        const Backs &backs = up ? kUp : kDown;
        if (!up) g.cycles(3);
        c.r[v0].d[0] = buttons & (up ? 16u : 64u);  // el original prueba el bit en v0
        if ((buttons & (up ? 16u : 64u)) == 0u) continue;
        std::uint32_t play = 1u;
        if (up) {
            g.write16(self + 70u, u16(position(70u) - 1));
            const std::int32_t now = position(70u);
            g.cycles(6);
            if (now < 0) {
                const std::uint32_t wrap = g.read8(self + 74u);
                g.cycles(3);
                std::int32_t value = 0;
                if (wrap != 0u) {
                    g.cycles(3);
                    value = now + position(66u);
                } else {
                    g.cycles(1);
                }
                g.write16(self + 70u, u16(value));
                g.cycles(4);
                std::int32_t top = 0;
                if (g.read8(self + 74u) != 0u) {
                    g.cycles(4);
                    top = position(66u) - position(68u);
                } else {
                    g.cycles(1);
                }
                g.write16(self + 72u, u16(top));
                play = g.read8(self + 74u);
                g.cycles(2);
            }
        } else {
            g.write16(self + 70u, u16(position(70u) + 1));
            const std::int32_t count = position(66u);
            const std::int32_t now = position(70u);
            g.cycles(8);
            if (!(now < count)) {
                const std::uint32_t wrap = g.read8(self + 74u);
                g.cycles(3);
                std::int32_t value = 0;
                if (wrap != 0u) {
                    g.cycles(2);
                    value = now - count;
                } else {
                    value = count - 1;
                    g.cycles(1);
                }
                g.write16(self + 70u, u16(value));
                g.cycles(4);
                std::int32_t top = 0;
                if (g.read8(self + 74u) != 0u) {
                    g.cycles(2);
                } else {
                    top = position(66u) - position(68u);
                    g.cycles(3);
                }
                g.write16(self + 72u, u16(top));
                play = g.read8(self + 74u);
                g.cycles(2);
            }
        }
        // el original lleva la bandera de sonido en a0 (arriba) o a1 (abajo, con a0 = cantidad)
        if (up) {
            c.r[a0].d[0] = play;
        } else {
            c.r[a0].d[0] = u64(i64(position(66u)));
            c.r[a1].d[0] = play;
        }
        const std::int32_t now = position(70u);
        const std::int32_t top = position(72u);
        // el original deja en v1/v0 la posicion y el inicio, o la diferencia y el resultado de la comparacion
        c.r[v1].d[0] = u64(i64(now));
        c.r[v0].d[0] = u64(i64(top));
        g.cycles(5);
        if (now < top) {
            g.cycles(2);
            g.write16(self + 72u, u16(now));
            co_await g.loop(backs.loop_at);
        } else {
            const std::int32_t visible = position(68u);
            li(c, v1, u32(now - top));
            c.r[v0].d[0] = (now - top < visible) ? 1u : 0u;
            g.cycles(5);
            if (!(now - top < visible)) {
                const std::int32_t next = position(72u) + 1;
                g.write16(self + 72u, u16(next));
                li(c, v0, u32(next));
                g.cycles(3);
            }
        }
        g.cycles(2);
        if (play != 0u) {
            g.cycles(2);
            co_await g.invoke(fn::get_game_001363C0, backs.first);
            g.cycles(2);
            co_await g.invoke(fn::get_game_001363C0, backs.second);
            const std::uint32_t sounds = g.read32(c.r[v0].w[0] + juego::banco_sonidos);
            g.cycles(5);
            co_await g.invoke(fn::sound_bank_play_001CC8C0, backs.sound, sounds, 1u, 127u, 64u);
        }
    }
    g.cycles(2);
    co_await g.invoke(fn::get_pads_00135C90, 0x00138F30u);
    g.cycles(3);
    co_await g.invoke(fn::pad_get_pressed_0013B180, 0x00138F3Cu, c.r[v0].d[0], 0xFFFFFFFFu);
    c.r[v1].d[0] = c.r[v0].w[0] & 16384u;
    g.cycles(4);
    if ((c.r[v0].w[0] & 16384u) == 0u) {
        g.cycles(5);
        co_return c.r[v0].d[0];
    }
    g.cycles(2);
    co_await g.invoke(fn::get_game_001363C0, 0x00138F54u);
    g.cycles(2);
    co_await g.invoke(fn::get_game_001363C0, 0x00138F5Cu);
    const std::uint32_t sounds = g.read32(c.r[v0].w[0] + juego::banco_sonidos);
    g.cycles(5);
    co_await g.invoke(fn::sound_bank_play_001CC8C0, 0x00138F70u, sounds, 2u, 127u, 64u);
    const std::uint32_t list = g.read32(self + 60u);
    const std::uint32_t entry = entry_at();
    const std::uint32_t index = g.read16(self + 70u);
    c.r[a2].d[0] = word(list);  // el original deja la lista en a2, el indice en a1 y el indice * 12 en a0
    c.r[a1].d[0] = index;
    li(c, a0, index * 12u);
    c.r[v1].d[0] = g.read8(entry);
    g.cycles(10);
    if (g.read8(entry) == 0u) {
        g.cycles(5);
        co_return c.r[v0].d[0];
    }
    g.write32(list + 16u, 0u);
    g.cycles(4);
    c.r[a2].d[0] = word(list);  // el original deja la lista en a2 (lw, con signo)
    co_await g.invoke(fn::task_add_child_00137320, 0x00138FA8u, self64, g.read32(entry + 4u));
    g.write8(entry + 1u, 1u);
    c.r[v1].d[0] = 1u;
    g.cycles(4);
    g.write8(self + 64u, 1u);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// lote l143.

// pad_read_both_ports_0013B2A0: a0 = puntero base. Repite 2 veces (contador desde 0): llama a pad_read_ports_0013BA40 con
// a0 = puntero+60 y avanza el puntero 336 bytes.
Task pad_read_both_ports_0013B2A0(Guest &g) {
    Cpu &c = *g.c;
    std::uint64_t contador = 0ull;
    std::uint64_t puntero = c.r[a0].d[0];
    g.cycles(6);
    bool repetir_pad;
    do {
        g.cycles(2);
        li(c, a0, u32(puntero) + 60u);
        co_await g.invoke(fn::pad_read_ports_0013BA40, 0x0013B2C0u);
        contador = word(u32(contador) + 1u);
        puntero = word(u32(puntero) + 336u);
        c.r[v1].d[0] = contador < u64(2ll) ? 1ull : 0ull;
        g.cycles(5);
        repetir_pad = c.r[v1].d[0] != 0ull;
        if (repetir_pad) {
            co_await g.loop(0x0013B2B8u);
        }
    } while (repetir_pad);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// pad_init_both_ports_0013B2F0: a0 = objeto. Para indice 0 y 1 llama calls_0013CF40 con a0 = elemento+60 y a1 = indice; el elemento
// avanza 336 bytes por iteracion. Retorna el v0 de la ultima llamada.
Task pad_init_both_ports_0013B2F0(Guest &g) {
    Cpu &c = *g.c;
    std::uint64_t indice = 0ull;
    std::uint64_t elemento = c.r[a0].d[0];
    g.cycles(6);
    bool repetir;
    do {
        li(c, a0, u32(elemento) + 60u);
        g.cycles(3);
        c.r[a1].d[0] = indice;
        co_await g.invoke(fn::calls_0013CF40, 0x0013B314u);
        indice = word(u32(indice) + 1u);
        c.r[v1].d[0] = indice < u64(2ll) ? 1ull : 0ull;
        g.cycles(4);
        repetir = c.r[v1].d[0] != 0ull;
        elemento = word(u32(elemento) + 336u);
        if (repetir) {
            co_await g.loop(0x0013B308u);
        }
    } while (repetir);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// engine_run_global_destructor_chain_00102770: lee la palabra en 0x004F0000-6968 (cabeza); mientras no sea 0: escribe en 0x004F0000-6968 la palabra
// en cabeza+0 y llama por tabla a la direccion en la palabra en cabeza+4 con a0 = palabra en cabeza+8 y a1 = -1;
// vuelve a leer la palabra en 0x004F0000-6968. Devuelve v0.
Task engine_run_global_destructor_chain_00102770(Guest &g) {
    Cpu &c = *g.c;
    c.r[v1].sd[0] = i32(0x004F0000u);
    li(c, a2, g.read32(c.r[v1].w[0] - 6968u));  // dato cabeza_lista_destructores_globales
    g.cycles(6);
    if (c.r[a2].d[0] != 0ull) {
        bool repetir;
        do {
            li(c, v1, g.read32(c.r[a2].w[0]));
            c.r[v0].sd[0] = i32(0x004F0000u);
            g.write32(c.r[v0].w[0] - 6968u, c.r[v1].w[0]);  // dato cabeza_lista_destructores_globales
            li(c, a0, g.read32(c.r[a2].w[0] + 8u));
            li(c, v0, g.read32(c.r[a2].w[0] + 4u));
            g.cycles(7);
            { const std::uint32_t t = c.r[v0].w[0]; li(c, a1, 0u - 1u); co_await g.invoke(t, 0x001027A4u); }
            c.r[v1].sd[0] = i32(0x004F0000u);
            li(c, a2, g.read32(c.r[v1].w[0] - 6968u));  // dato cabeza_lista_destructores_globales
            g.cycles(4);
            repetir = c.r[a2].d[0] != 0ull;
            if (repetir) { co_await g.loop(0x00102788u); }
        } while (repetir);
        g.cycles(1);
    }
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// RunFnPtrTable_00102800: con a0 = inicio y a1 = fin. Si a0 es menor que a1 (sin signo) repite desde a0 de 4 en 4 mientras la
// direccion sea menor que a1: lee la palabra en esa direccion y llama por tabla a la direccion que contiene.
// Devuelve v0.
Task RunFnPtrTable_00102800(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t fin = c.r[a1].d[0];
    g.cycles(4);
    c.r[v1].d[0] = c.r[a0].d[0] < fin ? 1ull : 0ull;
    g.cycles(4);
    const bool hay_tabla = c.r[v1].d[0] != 0ull;
    std::uint64_t cursor = c.r[a0].d[0];
    if (hay_tabla) {
        bool repetir;
        do {
            li(c, v0, g.read32(u32(cursor)));
            g.cycles(3);
            { const std::uint32_t t = c.r[v0].w[0]; co_await g.invoke(t, 0x00102834u); }
            cursor = word(u32(cursor) + 4u);
            c.r[v1].d[0] = cursor < fin ? 1ull : 0ull;
            g.cycles(2);
            g.cycles(1);
            g.cycles(2);
            repetir = c.r[v1].d[0] != 0ull;
            if (repetir) { co_await g.loop(0x00102828u); }
        } while (repetir);
        g.cycles(2);
        co_await g.loop(0x00102820u);
    }
    g.cycles(2);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// destroy_new_array_00101F90: a0 = objeto, a1 = destructor. Si el objeto no es 0 y el destructor no es 0, lee la
// palabra en objeto-16 (tamano) y la palabra en objeto-12 (cantidad); recorre desde objeto + tamano*cantidad hacia
// atras llamando al destructor con a0 = elemento y a1 = -1. Si el objeto no es 0 llama
// operator_delete_array_00100380 con a0 = objeto-16.
Task destroy_new_array_00101F90(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t objeto = c.r[a0].d[0];
    const std::uint64_t destructor = c.r[a1].d[0];
    g.cycles(11);
    if (objeto != 0ull) {
        g.cycles(2);
        if (destructor != 0ull) {
            const std::uint32_t tamano = g.read32(u32(objeto) - 16u);
            const std::uint64_t cantidad = word(g.read32(u32(objeto) - 12u));
            mmi::mult(c, 0, tamano, u32(cantidad));
            c.r[v0].d[0] = c.lo.d[0];
            const bool hay_elementos = 0ull < cantidad;
            std::uint64_t contador = 0ull;
            g.cycles(7);
            std::uint64_t elemento = word(u32(objeto) + c.r[v0].w[0]);
            if (hay_elementos) {
                bool repetir;
                do {
                    elemento = word(u32(elemento) - tamano);
                    li(c, a1, 0u - 1u);
                    g.cycles(4);
                    c.r[a0].d[0] = elemento;
                    co_await g.invoke(u32(destructor), 0x00101FF0u);
                    contador = word(u32(contador) + 1u);
                    c.r[v0].d[0] = contador < cantidad ? 1ull : 0ull;
                    g.cycles(4);
                    repetir = c.r[v0].d[0] != 0ull;
                    if (repetir) {
                        co_await g.loop(0x00101FE0u);
                    }
                } while (repetir);
            }
        }
        g.cycles(2);
        li(c, a0, u32(objeto) - 16u);
        co_await g.invoke(fn::operator_delete_array_00100380, 0x00102008u);
    }
    g.cycles(9);
    co_return c.r[v0].d[0];
}

// task_list_remove_child_and_notify_00137280: a0 = puntero a lista, a1 = objeto. Recorre los nodos igual que task_unlink_from_list_and_finalize_00136CF0 buscando el nodo cuya
// palabra en nodo+12 es igual a a1; si la palabra en lista+4 no es 0 lo desenlaza, escribe 0 en el byte del nodo y
// resta 1 a la palabra en lista+4. Despues llama a la funcion en (palabra en (palabra en a1+56)+76) con a0 = a1 y
// retorna v0 = 1.
Task task_list_remove_child_and_notify_00137280(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t destino_llamada = c.r[t9].w[0];
    li(c, a2, g.read32(c.r[a0].w[0]));
    li(c, v0, g.read32(c.r[a2].w[0] + 16u));
    li(c, v1, g.read32(c.r[a2].w[0] + 20u));
    li(c, v0, g.read32(c.r[v0].w[0] + 8u));
    g.cycles(8);
    if (c.r[v1].d[0] != c.r[v0].d[0]) {
        c.r[v0].d[0] = c.r[v0].d[0] << 32;
        c.r[v0].d[0] = u64(c.r[v0].sd[0] >> 32);
        g.cycles(2);
        bool repetir_lista;
        do {
            repetir_lista = false;
            c.r[a0].d[0] = c.r[v1].d[0] << 32;
            c.r[a0].d[0] = u64(c.r[a0].sd[0] >> 32);
            li(c, v1, g.read32(c.r[a0].w[0] + 12u));
            g.cycles(5);
            if (c.r[v1].d[0] == c.r[a1].d[0]) {
                li(c, v0, g.read32(c.r[a2].w[0] + 4u));
                g.cycles(3);
                if (c.r[v0].d[0] != 0ull) {
                    li(c, v1, g.read32(c.r[a0].w[0] + 8u));
                    li(c, v0, g.read32(c.r[a0].w[0] + 4u));
                    g.write32(c.r[v0].w[0] + 8u, c.r[v1].w[0]);
                    li(c, v1, g.read32(c.r[a0].w[0] + 4u));
                    li(c, v0, g.read32(c.r[a0].w[0] + 8u));
                    g.write32(c.r[v0].w[0] + 4u, c.r[v1].w[0]);
                    g.write8(c.r[a0].w[0], u8(0u));
                    li(c, v0, g.read32(c.r[a2].w[0] + 4u));
                    li(c, v0, c.r[v0].w[0] - 1u);
                    g.cycles(11);
                    g.write32(c.r[a2].w[0] + 4u, c.r[v0].w[0]);
                }
            } else {
                li(c, v1, g.read32(c.r[a0].w[0] + 8u));
                g.cycles(3);
                if (c.r[v1].d[0] != c.r[v0].d[0]) {
                    repetir_lista = true;
                    co_await g.loop(0x001372A8u);
                }
            }
        } while (repetir_lista);
    }
    destino_llamada = g.read32(c.r[a1].w[0] + 56u);
    destino_llamada = g.read32(destino_llamada + 76u);
    g.cycles(4);
    {
        const std::uint32_t objetivo2 = destino_llamada;
        c.r[a0].d[0] = c.r[a1].d[0];
        co_await g.invoke(objetivo2, 0x00137310u);
    }
    li(c, v0, 1u);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// pad_device_poll_and_update_state_0031B5C0: con a0 = objeto. Lee la palabra en objeto+52; si es 0 devuelve 0. Si no, llama por tabla a la
// direccion en (palabra en ((palabra en (palabra en objeto+52))+12)). Si el resultado es 0: lee la palabra en
// objeto+16 y, si es 4, llama a pad_device_install_controller_for_mode_0031B660 con a0 = objeto y vuelve a leerla; si la palabra en objeto+16 es 1 lee
// la palabra en objeto+4 y, si no es 15, llama a pad_device_install_controller_for_mode_0031B660 con a0 = objeto. Devuelve v0 = 1 en todos los caminos
// que llegan a la llamada por tabla.
Task pad_device_poll_and_update_state_0031B5C0(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t destino = c.r[t9].w[0];
    const std::uint64_t objeto = c.r[a0].d[0];
    li(c, a0, g.read32(c.r[a0].w[0] + 52u));
    g.cycles(7);
    const bool palabra_es_0 = c.r[a0].d[0] == 0ull;
    c.r[v0].d[0] = 0ull;
    if (!palabra_es_0) {
        destino = g.read32(c.r[a0].w[0]);
        destino = g.read32(destino + 12u);
        g.cycles(4);
        { const std::uint32_t t = destino; co_await g.invoke(t, 0x0031B5ECu); }
        g.cycles(2);
        bool salta_al_final = false;
        if (c.r[v0].d[0] == 0ull) {
            li(c, v1, g.read32(u32(objeto) + 16u));
            li(c, v0, 4u);
            g.cycles(4);
            const bool es_4 = c.r[v1].d[0] == c.r[v0].d[0];
            c.r[a0].d[0] = objeto;
            if (es_4) {
                g.cycles(2);
                { co_await g.invoke(fn::pad_device_install_controller_for_mode_0031B660, 0x0031B648u); }
                g.cycles(2);
                li(c, v1, g.read32(u32(objeto) + 16u));
                co_await g.loop(0x0031B608u);
            } else {
                li(c, v1, g.read32(u32(objeto) + 16u));
                g.cycles(1);
            }
            li(c, v0, 1u);
            g.cycles(3);
            const bool distinto_1 = c.r[v1].d[0] != c.r[v0].d[0];
            li(c, v0, 1u);
            if (distinto_1) {
                salta_al_final = true;
            } else {
                li(c, v1, g.read32(u32(objeto) + 4u));
                li(c, v0, 15u);
                g.cycles(4);
                const bool es_15 = c.r[v1].d[0] == c.r[v0].d[0];
                c.r[a0].d[0] = objeto;
                if (!es_15) {
                    g.cycles(2);
                    { co_await g.invoke(fn::pad_device_install_controller_for_mode_0031B660, 0x0031B62Cu); }
                }
            }
        }
        if (!salta_al_final) {
            li(c, v0, 1u);
            g.cycles(1);
        }
        g.cycles(2);
    } else {
        g.cycles(2);
        g.cycles(1);
    }
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// character_data_pack_four_bytes_00135618: a0 = indice a, a1 = indice b. Con la palabra en 0x00511390 + a*112 + b*28 + 16: si es 0 retorna v0 = 0.
// Si no llama pad_lookup_port_slot_buffer_00134C98 (a0 = a) y toma v0 como registro; si el byte en registro+114 no es 1 retorna 0; si el byte
// en registro+100 o el byte en registro+102 es menor que 2 retorna 0; si no retorna los bytes en registro+121, +122,
// +123 y +124 como una palabra (el byte en +121 es el menos significativo).
Task character_data_pack_four_bytes_00135618(Guest &g) {
    Cpu &c = *g.c;
    c.r[a2].d[0] = c.r[a0].d[0];
    li(c, v1, 112u);
    li(c, a0, 28u);
    mmi::mult(c, 1, c.r[a2].w[0], c.r[v1].w[0]);
    c.r[v1].d[0] = c.lo.d[1];
    mmi::mult(c, 0, c.r[a1].w[0], c.r[a0].w[0]);
    c.r[a0].d[0] = c.lo.d[0];
    li(c, a0, c.r[a0].w[0] + c.r[v1].w[0]);
    li(c, v0, dato::tabla_mandos_puerto_ranura + c.r[a0].w[0]);
    li(c, v1, g.read32(c.r[v0].w[0] + 16u));
    g.cycles(14);
    const bool sin_registro = c.r[v1].d[0] == 0ull;
    c.r[v0].d[0] = 0ull;
    if (!sin_registro) {
        g.cycles(2);
        c.r[a0].d[0] = c.r[a2].d[0];
        co_await g.invoke(fn::pad_lookup_port_slot_buffer_00134C98, 0x00135658u);
        c.r[a2].d[0] = c.r[v0].d[0];
        li(c, v1, 1u);
        c.r[v0].d[0] = g.read8(c.r[a2].w[0] + 114u);
        g.cycles(5);
        if (c.r[v0].d[0] != c.r[v1].d[0]) {
            g.cycles(2);
            c.r[v0].d[0] = 0ull;
            g.cycles(3);
            co_return c.r[v0].d[0];
        }
        c.r[v0].d[0] = g.read8(c.r[a2].w[0] + 100u);
        c.r[v0].d[0] = c.r[v0].d[0] < 2ull ? 1ull : 0ull;
        g.cycles(3);
        const bool menor_100 = c.r[v0].d[0] != 0ull;
        c.r[v0].d[0] = 0ull;
        if (!menor_100) {
            c.r[v0].d[0] = g.read8(c.r[a2].w[0] + 102u);
            c.r[v0].d[0] = c.r[v0].d[0] < 2ull ? 1ull : 0ull;
            g.cycles(4);
            const bool menor_102 = c.r[v0].d[0] != 0ull;
            c.r[v0].d[0] = 0ull;
            if (!menor_102) {
                c.r[a1].d[0] = g.read8(c.r[a2].w[0] + 122u);
                c.r[a0].d[0] = g.read8(c.r[a2].w[0] + 124u);
                c.r[v1].d[0] = g.read8(c.r[a2].w[0] + 123u);
                c.r[a1].d[0] = c.r[a1].d[0] << 8;
                c.r[v0].d[0] = g.read8(c.r[a2].w[0] + 121u);
                c.r[a0].d[0] = c.r[a0].d[0] << 24;
                c.r[v1].d[0] = c.r[v1].d[0] << 16;
                c.r[v0].d[0] = c.r[v0].d[0] + c.r[a0].d[0];
                c.r[v1].d[0] = c.r[v1].d[0] + c.r[a1].d[0];
                c.r[v0].d[0] = c.r[v0].d[0] + c.r[v1].d[0];
                c.r[v0].sd[0] = i32(c.r[v0].w[0]);
                g.cycles(12);
            }
        }
    }
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// array_destruct_elements_and_free_001021E0: a0 = objeto, a1 = parametro. Si el objeto no es 0 y la palabra en objeto+16 es menor que la palabra
// en objeto+8, y la palabra en objeto+12 no es 0, recorre hacia atras desde la palabra en objeto+0 + (palabra en
// +4)*(palabra en +16): resta la palabra en +4, llama a la funcion en la palabra de objeto+12 (a0 = elemento, a1 =
// -1) y decrementa la palabra en objeto+16 hasta que sea 0. Con el objeto no 0, si los 16 bits bajos del parametro
// con signo son mayores que 0 llama operator_delete_00100400. Retorna el objeto.
Task array_destruct_elements_and_free_001021E0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t objeto = c.r[a0].d[0];
    g.cycles(8);
    const std::uint64_t parametro = c.r[a1].d[0];
    if (objeto != 0ull) {
        std::uint64_t cmp_menor;
        li(c, a0, g.read32(u32(objeto) + 16u));
        li(c, v0, g.read32(u32(objeto) + 8u));
        cmp_menor = c.r[a0].d[0] < c.r[v0].d[0] ? 1ull : 0ull;
        g.cycles(5);
        if (cmp_menor != 0ull) {
            li(c, v0, g.read32(u32(objeto) + 12u));
            g.cycles(3);
            if (c.r[v0].d[0] != 0ull) {
                li(c, v0, g.read32(u32(objeto) + 4u));
                mmi::mult(c, 0, c.r[v0].w[0], c.r[a0].w[0]);
                c.r[v1].d[0] = c.lo.d[0];
                li(c, v0, g.read32(u32(objeto)));
                g.cycles(5);
                const bool sin_elementos = c.r[a0].d[0] == 0ull;
                std::uint64_t elemento = word(c.r[v0].w[0] + c.r[v1].w[0]);
                if (!sin_elementos) {
                    bool repetir;
                    do {
                        li(c, v1, g.read32(u32(objeto) + 4u));
                        li(c, a1, 0u - 1u);
                        li(c, v0, g.read32(u32(objeto) + 12u));
                        elemento = word(u32(elemento) - c.r[v1].w[0]);
                        g.cycles(6);
                        const std::uint32_t destino = c.r[v0].w[0];
                        c.r[a0].d[0] = elemento;
                        co_await g.invoke(destino, 0x0010224Cu);
                        li(c, v0, g.read32(u32(objeto) + 16u));
                        li(c, v0, c.r[v0].w[0] - 1u);
                        g.write32(u32(objeto) + 16u, c.r[v0].w[0]);
                        li(c, v0, g.read32(u32(objeto) + 16u));
                        g.cycles(6);
                        repetir = c.r[v0].d[0] != 0ull;
                        if (repetir) {
                            co_await g.loop(0x00102234u);
                        }
                    } while (repetir);
                    g.cycles(1);
                }
            }
        }
        c.r[v0].d[0] = parametro << 48;
        c.r[v0].d[0] = u64(c.r[v0].sd[0] >> 48);
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            c.r[a0].d[0] = objeto;
            co_await g.invoke(fn::operator_delete_00100400, 0x00102280u);
        }
    }
    c.r[v0].d[0] = objeto;
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// character_data_copy_six_bytes_commit_00135480: a0 = objeto, a1 = indice, a2 = puntero a 6 bytes. Llama pad_lookup_port_slot_buffer_00134C98 y, si el byte en v0+114 es 1,
// calcula una entrada en 0x00511390 (0x00510000+5008) + 28*indice + 112*objeto, toma la palabra en entrada+4 y copia
// 6 bytes a partir de palabra+12. Escribe 1 en palabra+4 y 6 en palabra+8, llama maybe_pad_send_actuator_six_bytes_00134680 (a0 = objeto, a1 =
// indice) y retorna 1 si su resultado es 1 y 0 si no. Si el byte no es 1 retorna 0.
Task character_data_copy_six_bytes_commit_00135480(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t indice = c.r[a1].d[0];
    const std::uint64_t objeto = c.r[a0].d[0];
    g.cycles(9);
    const std::uint64_t origen = c.r[a2].d[0];
    co_await g.invoke(fn::pad_lookup_port_slot_buffer_00134C98, 0x001354A4u);
    c.r[v1].d[0] = g.read8(c.r[v0].w[0] + 114u);
    li(c, v0, 1u);
    g.cycles(4);
    const bool byte_es_1 = c.r[v1].d[0] == c.r[v0].d[0];
    c.r[v0].d[0] = 0ull;
    if (byte_es_1) {
        li(c, v1, 28u);
        li(c, a0, 112u);
        mmi::mult(c, 0, u32(indice), c.r[v1].w[0]);
        c.r[v1].d[0] = c.lo.d[0];
        mmi::mult(c, 1, u32(objeto), c.r[a0].w[0]);
        c.r[a0].d[0] = c.lo.d[1];
        c.r[v0].sd[0] = i32(0x00510000u);
        c.r[a1].d[0] = 0ull;
        li(c, v0, c.r[v0].w[0] + 5008u);  // dato tabla_mandos_puerto_ranura
        li(c, v1, c.r[v1].w[0] + c.r[a0].w[0]);
        li(c, v0, c.r[v0].w[0] + c.r[v1].w[0]);
        li(c, a2, g.read32(c.r[v0].w[0] + 4u));
        li(c, a3, c.r[a2].w[0] + 12u);
        g.cycles(11);
        bool repetir;
        do {
            li(c, v0, u32(origen) + c.r[a1].w[0]);
            li(c, a0, c.r[a3].w[0] + c.r[a1].w[0]);
            c.r[v1].d[0] = g.read8(c.r[v0].w[0]);
            li(c, a1, c.r[a1].w[0] + 1u);
            c.r[v0].d[0] = c.r[a1].sd[0] < 6ll ? 1ull : 0ull;
            g.write8(c.r[a0].w[0], u8(c.r[v1].w[0]));
            g.cycles(8);
            repetir = c.r[v0].d[0] != 0ull;
            if (repetir) {
                co_await g.loop(0x001354E0u);
            }
        } while (repetir);
        std::uint64_t resultado = word(1u);
        li(c, v0, 6u);
        g.write32(c.r[a2].w[0] + 4u, u32(resultado));
        c.r[a0].d[0] = objeto;
        g.write32(c.r[a2].w[0] + 8u, c.r[v0].w[0]);
        g.cycles(7);
        c.r[a1].d[0] = indice;
        co_await g.invoke(fn::maybe_pad_send_actuator_six_bytes_00134680, 0x0013551Cu);
        c.r[v0].d[0] = c.r[v0].d[0] ^ 1ull;
        if (c.r[v0].d[0] != 0) {
            resultado = 0ull;
        }
        c.r[v0].d[0] = resultado;
        g.cycles(3);
    }
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// task_unlink_from_list_and_finalize_00136CF0: a0 = objeto (se conserva). Lee la palabra en gp-29144 y recorre la lista de nodos desde la palabra en
// (lista+20) hasta que el nodo sea igual a la palabra en (lista+16)+8. Si la palabra en nodo+12 es igual al objeto,
// y la palabra en lista+4 no es 0, desenlaza el nodo (palabras en nodo+4 y +8), escribe 0 en el byte del nodo y
// resta 1 a la palabra en lista+4; si no, sigue con la palabra en nodo+8. Luego llama a la funcion en
// (palabra en (palabra en objeto+56)+76) y a la de (palabra en (palabra en objeto+56)+64) con a0 = objeto, y
// escribe 4 en objeto+48.
Task task_unlink_from_list_and_finalize_00136CF0(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t destino = c.r[t9].w[0];
    const std::uint64_t objeto = c.r[a0].d[0];
    li(c, a0, g.read32(c.r[gp].w[0] - 29144u));
    li(c, v1, g.read32(c.r[a0].w[0]));
    li(c, v0, g.read32(c.r[v1].w[0] + 16u));
    li(c, v1, g.read32(c.r[v1].w[0] + 20u));
    li(c, v0, g.read32(c.r[v0].w[0] + 8u));
    g.cycles(11);
    if (c.r[v1].d[0] != c.r[v0].d[0]) {
        c.r[v0].d[0] = c.r[v0].d[0] << 32;
        c.r[v0].d[0] = u64(c.r[v0].sd[0] >> 32);
        g.cycles(2);
        bool repetir_nodo;
        do {
            repetir_nodo = false;
            c.r[a1].d[0] = c.r[v1].d[0] << 32;
            c.r[a1].d[0] = u64(c.r[a1].sd[0] >> 32);
            li(c, v1, g.read32(c.r[a1].w[0] + 12u));
            g.cycles(5);
            if (c.r[v1].d[0] == objeto) {
                li(c, a0, g.read32(c.r[a0].w[0]));
                li(c, v0, g.read32(c.r[a0].w[0] + 4u));
                g.cycles(4);
                if (c.r[v0].d[0] != 0ull) {
                    li(c, v1, g.read32(c.r[a1].w[0] + 8u));
                    li(c, v0, g.read32(c.r[a1].w[0] + 4u));
                    g.write32(c.r[v0].w[0] + 8u, c.r[v1].w[0]);
                    li(c, v1, g.read32(c.r[a1].w[0] + 4u));
                    li(c, v0, g.read32(c.r[a1].w[0] + 8u));
                    g.write32(c.r[v0].w[0] + 4u, c.r[v1].w[0]);
                    g.write8(c.r[a1].w[0], u8(0u));
                    li(c, v0, g.read32(c.r[a0].w[0] + 4u));
                    li(c, v0, c.r[v0].w[0] - 1u);
                    g.cycles(11);
                    g.write32(c.r[a0].w[0] + 4u, c.r[v0].w[0]);
                }
            } else {
                li(c, v1, g.read32(c.r[a1].w[0] + 8u));
                g.cycles(3);
                if (c.r[v1].d[0] != c.r[v0].d[0]) {
                    repetir_nodo = true;
                    co_await g.loop(0x00136D24u);
                }
            }
        } while (repetir_nodo);
    }
    destino = g.read32(u32(objeto) + 56u);
    destino = g.read32(destino + 76u);
    g.cycles(4);
    {
        const std::uint32_t objetivo = destino;
        c.r[a0].d[0] = objeto;
        co_await g.invoke(objetivo, 0x00136D90u);
    }
    destino = g.read32(u32(objeto) + 56u);
    destino = g.read32(destino + 64u);
    g.cycles(4);
    {
        const std::uint32_t objetivo = destino;
        c.r[a0].d[0] = objeto;
        co_await g.invoke(objetivo, 0x00136DA0u);
    }
    li(c, v1, 4u);
    g.write32(u32(objeto) + 48u, c.r[v1].w[0]);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// task_list_construct_with_capacity_001377F0: con a0 = objeto y a1 = cantidad. Llama a operator_new_00100590 con a0 = 28; si devuelve 0 escribe 0
// en objeto+0 y objeto+4 y devuelve v0. Si no (nuevo), escribe 0 en nuevo+24 y llama a operator_new_array_00100480
// con a0 = cantidad*16+16; si devuelve un puntero llama a construct_new_array_001022A0 (a0 = puntero, a1 =
// 0x00130000+30960, a2 = 0, a3 = 16, t0 = cantidad). Escribe en nuevo+8 el puntero (el resultado de
// construct_new_array_001022A0, o 0 si no hubo), en nuevo+0 la cantidad y 0 en nuevo+4; si la palabra en nuevo+0 no
// es 0 recorre esa cantidad de elementos de 16 bytes desde la palabra en nuevo+8 escribiendo 0 en el byte +0 y 0 en
// las palabras +4 y +8. Escribe a0 = 1 en el byte en nuevo+12 y nuevo+12 en las palabras en nuevo+16 y nuevo+20. Al
// final escribe nuevo en objeto+0 y 0 en objeto+4 y devuelve v0.
Task task_list_construct_with_capacity_001377F0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t cantidad = c.r[a1].d[0];
    const std::uint64_t objeto = c.r[a0].d[0];
    g.cycles(11);
    { li(c, a0, 28u); co_await g.invoke(fn::operator_new_00100590, 0x0013781Cu); }
    g.cycles(2);
    const bool hay_nuevo = c.r[v0].d[0] != 0ull;
    const std::uint64_t nuevo = c.r[v0].d[0];
    if (!hay_nuevo) {
        g.write32(u32(objeto), u32(nuevo));
        g.cycles(3);
        g.write32(u32(objeto) + 4u, 0u);
        g.cycles(8);
        co_return c.r[v0].d[0];
    }
    li(c, v0, u32(cantidad) << 4);
    li(c, a0, c.r[v0].w[0] + 16u);
    g.cycles(5);
    { g.write32(u32(nuevo) + 24u, 0u); co_await g.invoke(fn::operator_new_array_00100480, 0x00137844u); }
    g.cycles(2);
    const bool hay_array = c.r[v0].d[0] != 0ull;
    std::uint64_t bloque = c.r[v0].d[0];
    if (hay_array) {
        c.r[a1].sd[0] = i32(0x00130000u);
        c.r[a0].d[0] = bloque;
        li(c, a1, c.r[a1].w[0] + 30960u);
        c.r[a2].d[0] = 0ull;
        li(c, a3, 16u);
        g.cycles(8);
        { c.r[t0].d[0] = cantidad; co_await g.invoke(fn::construct_new_array_001022A0, 0x001378ACu); }
        g.cycles(2);
        bloque = c.r[v0].d[0];
        co_await g.loop(0x0013784Cu);
    }
    g.write32(u32(nuevo) + 8u, u32(bloque));
    g.write32(u32(nuevo), u32(cantidad));
    g.write32(u32(nuevo) + 4u, 0u);
    li(c, v1, g.read32(u32(nuevo)));
    li(c, a1, g.read32(u32(nuevo) + 8u));
    g.cycles(7);
    const bool cantidad_es_0 = c.r[v1].d[0] == 0ull;
    li(c, a0, c.r[v1].w[0] - 1u);
    if (!cantidad_es_0) {
        bool repetir;
        do {
            g.write8(c.r[a1].w[0], u8(0u));
            c.r[v1].d[0] = c.r[a0].d[0];
            g.write32(c.r[a1].w[0] + 4u, 0u);
            li(c, a0, c.r[a0].w[0] - 1u);
            g.write32(c.r[a1].w[0] + 8u, 0u);
            g.cycles(7);
            repetir = c.r[v1].d[0] != 0ull;
            li(c, a1, c.r[a1].w[0] + 16u);
            if (repetir) { co_await g.loop(0x00137868u); }
        } while (repetir);
        g.cycles(2);
        li(c, a0, 1u);
    } else {
        li(c, a0, 1u);
        g.cycles(1);
    }
    li(c, v1, u32(nuevo) + 12u);
    g.write8(u32(nuevo) + 12u, u8(c.r[a0].w[0]));
    g.write32(u32(nuevo) + 20u, c.r[v1].w[0]);
    g.cycles(5);
    g.write32(u32(nuevo) + 16u, c.r[v1].w[0]);
    co_await g.loop(0x00137824u);
    g.write32(u32(objeto), u32(nuevo));
    g.cycles(3);
    g.write32(u32(objeto) + 4u, 0u);
    g.cycles(8);
    co_return c.r[v0].d[0];
}

// task_splice_child_list_to_previous_00136780: con a0 = objeto. Guarda la palabra en objeto+24 (anterior) y llama a task_remove_link_from_owner_list_001368A0 con a0 = objeto+24
// y a1 = objeto. Si la palabra en objeto+32 (p) no es 0: lee a0 = palabra en p+28, escribe anterior en p+24 y, si la
// palabra en p+24 es 0, escribe 0 en p+28; luego mientras a0 no sea 0: lee v1 = palabra en a0+28, escribe anterior
// en a0+24 y, si la palabra en a0+24 es 0, escribe 0 en a0+28, y sigue con a0 = v1. Si anterior no es 0 y la palabra
// en anterior+32 (v1) no es 0: avanza por la palabra en +28 de cada elemento hasta que sea 0 y escribe en el ultimo
// +28 la palabra en objeto+32; si la palabra en anterior+32 es 0 escribe en anterior+32 la palabra en objeto+32. Al
// final escribe 0 en objeto+28 y en objeto+32, llama a task_link_clear_three_words_00136890 con a0 = objeto+24 y devuelve v0.
Task task_splice_child_list_to_previous_00136780(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t objeto = c.r[a0].d[0];
    const std::uint64_t anterior = word(g.read32(c.r[a0].w[0] + tarea_en_arbol::tarea_padre));
    c.r[a1].d[0] = objeto;
    g.cycles(9);
    { li(c, a0, u32(objeto) + tarea_en_arbol::tarea_padre); co_await g.invoke(fn::task_remove_link_from_owner_list_001368A0, 0x001367A4u); }
    li(c, v0, g.read32(u32(objeto) + tarea_en_arbol::primer_hijo));
    g.cycles(3);
    if (c.r[v0].d[0] != 0ull) {
        li(c, a0, g.read32(c.r[v0].w[0] + 28u));
        g.write32(c.r[v0].w[0] + 24u, u32(anterior));
        li(c, v1, g.read32(u32(objeto) + tarea_en_arbol::primer_hijo));
        li(c, v0, g.read32(c.r[v1].w[0] + 24u));
        g.cycles(6);
        if (c.r[v0].d[0] == 0ull) {
            g.cycles(2);
            g.write32(c.r[v1].w[0] + 28u, 0u);
            co_await g.loop(0x001367C8u);
        }
        g.cycles(2);
        if (c.r[a0].d[0] != 0ull) {
            bool repetir;
            do {
                li(c, v1, g.read32(c.r[a0].w[0] + 28u));
                g.write32(c.r[a0].w[0] + 24u, u32(anterior));
                li(c, v0, g.read32(c.r[a0].w[0] + 24u));
                g.cycles(5);
                if (c.r[v0].d[0] == 0ull) {
                    g.cycles(2);
                    g.write32(c.r[a0].w[0] + 28u, 0u);
                    co_await g.loop(0x001367E8u);
                } else {
                    g.cycles(1);
                }
                c.r[a0].d[0] = c.r[v1].d[0];
                g.cycles(3);
                repetir = c.r[v1].d[0] != 0ull;
                if (repetir) { co_await g.loop(0x001367D0u); }
            } while (repetir);
            g.cycles(1);
        }
        g.cycles(2);
        if (anterior != 0ull) {
            li(c, v1, g.read32(u32(anterior) + 32u));
            g.cycles(3);
            if (c.r[v1].d[0] != 0ull) {
                li(c, v0, g.read32(c.r[v1].w[0] + 28u));
                g.cycles(3);
                if (c.r[v0].d[0] != 0ull) {
                    bool repetir;
                    do {
                        c.r[v1].d[0] = c.r[v0].d[0];
                        li(c, v0, g.read32(c.r[v0].w[0] + 28u));
                        g.cycles(7);
                        repetir = c.r[v0].d[0] != 0ull;
                        if (repetir) { co_await g.loop(0x00136818u); }
                    } while (repetir);
                    g.cycles(2);
                }
                li(c, v0, g.read32(u32(objeto) + tarea_en_arbol::primer_hijo));
                g.cycles(3);
                g.write32(c.r[v1].w[0] + 28u, c.r[v0].w[0]);
            } else {
                li(c, v0, g.read32(u32(objeto) + tarea_en_arbol::primer_hijo));
                g.write32(u32(anterior) + 32u, c.r[v0].w[0]);
                g.cycles(2);
            }
        }
    }
    g.write32(u32(objeto) + tarea_en_arbol::hermano_siguiente, 0u);
    li(c, a0, u32(objeto) + tarea_en_arbol::tarea_padre);
    g.cycles(4);
    { g.write32(u32(objeto) + tarea_en_arbol::primer_hijo, 0u); co_await g.invoke(fn::task_link_clear_three_words_00136890, 0x00136874u); }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// sorted_table_insert_slot_by_key_003D4C38: con a0 = objeto y a1 = limite. Lee la palabra en 0x80070000+26368 (cantidad); si es mayor que 0
// recorre indices desde 0: llama a FUN_00076038 con a0 = objeto y a1 = media palabra en (0x80070000+26432 +
// indice*20); si limite (con signo) es menor que el resultado, copia cada elemento de 20 bytes a la posicion
// siguiente desde el indice cantidad-1 hacia abajo hasta el indice actual y devuelve el indice; si cantidad-1 es
// menor que el indice sale del bucle. Fuera del bucle devuelve v0 = indice.
Task sorted_table_insert_slot_by_key_003D4C38(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t base = u64(i32(0x80070000u));
    const std::uint32_t direccion_cantidad = u32(base) + 26368u;
    const std::uint32_t tabla = u32(base) + 26432u;
    const std::uint32_t tamano = 20u;
    const std::uint64_t objeto = c.r[a0].d[0];
    const std::uint64_t limite = c.r[a1].d[0];
    std::uint64_t indice = 0ull;
    li(c, v0, g.read32(direccion_cantidad));
    g.cycles(15);
    if (c.r[v0].sd[0] > 0) {
        g.cycles(3);
        bool repetir;
        do {
            mmi::mult(c, 0, u32(indice), tamano);
            c.r[v0].d[0] = c.lo.d[0];
            c.r[a0].d[0] = objeto;
            li(c, v0, c.r[v0].w[0] + tabla);
            g.cycles(6);
            { c.r[a1].d[0] = g.read16(c.r[v0].w[0]); co_await g.invoke(0x00076038u, 0x003D4C98u); }
            c.r[v0].d[0] = i64(limite) < c.r[v0].sd[0] ? 1ull : 0ull;
            g.cycles(3);
            const bool no_menor = c.r[v0].d[0] == 0ull;
            li(c, v0, g.read32(direccion_cantidad));
            if (!no_menor) {
                li(c, a0, c.r[v0].w[0] - 1u);
                c.r[v1].d[0] = c.r[a0].sd[0] < i64(indice) ? 1ull : 0ull;
                g.cycles(4);
                const bool termina = c.r[v1].d[0] != 0ull;
                mmi::mult(c, 0, c.r[a0].w[0], tamano);
                c.r[v0].d[0] = c.lo.d[0];
                if (termina) { break; }
                li(c, v1, c.r[v0].w[0] + tabla);
                g.cycles(1);
                bool copiar;
                do {
                    ldl(c.r[a1], (c.r[v1].w[0] + 7u));
                    ldr(c.r[a1], (c.r[v1].w[0]));
                    ldl(c.r[a2], (c.r[v1].w[0] + 15u));
                    ldr(c.r[a2], (c.r[v1].w[0] + 8u));
                    li(c, a3, g.read32(c.r[v1].w[0] + 16u));
                    sdl(c.r[a1], (c.r[v1].w[0] + 27u));
                    sdr(c.r[a1], (c.r[v1].w[0] + 20u));
                    sdl(c.r[a2], (c.r[v1].w[0] + 35u));
                    sdr(c.r[a2], (c.r[v1].w[0] + 28u));
                    g.write32(c.r[v1].w[0] + 36u, c.r[a3].w[0]);
                    li(c, a0, c.r[a0].w[0] - 1u);
                    li(c, v1, c.r[v1].w[0] - 20u);
                    c.r[v0].d[0] = c.r[a0].sd[0] < i64(indice) ? 1ull : 0ull;
                    g.cycles(16);
                    copiar = c.r[v0].d[0] == 0ull;
                    if (copiar) { co_await g.loop(0x003D4CB8u); }
                } while (copiar);
                g.cycles(2);
                c.r[v0].d[0] = indice;
                g.cycles(10);
                co_return c.r[v0].d[0];
            }
            indice = word(u32(indice) + 1u);
            c.r[v0].d[0] = i64(indice) < c.r[v0].sd[0] ? 1ull : 0ull;
            g.cycles(4);
            repetir = c.r[v0].d[0] != 0ull;
            if (repetir) { co_await g.loop(0x003D4C80u); }
        } while (repetir);
    }
    c.r[v0].d[0] = indice;
    g.cycles(1);
    g.cycles(10);
    co_return c.r[v0].d[0];
}

// memory_alloc_from_global_heap_00100270: a0 = valor (se guarda). Si el byte en gp-29168 es 0: llama heap_allocate_from_global_arena_locked_00124038 (a0 = 0x01A55C70) y
// memory_heap_alloc_with_lock_00124090 (a0 = v0), escribe 0 en la palabra en 0x004EE310, 1 en el byte en 0x004EE314 y 0 en el 16 bits en
// 0x004EE340; con d = 0, 12 y 24 escribe 0 en las palabras en 0x004EE310+d+12, +16 y +20; llama
// memory_allocator_init_00101460 y escribe 1 en el byte en gp-29168. Luego llama enter_global_critical_0031F200, call_100e80_100b20_00100DD0 (a0 =
// 0x004EE310, a1 = valor, a2 = 32, a3 = 1, t0 = 0, t1 = 0) y interrupts_unlock_global_0031F1B0; retorna v0 = el v0 de call_100e80_100b20_00100DD0.
Task memory_alloc_from_global_heap_00100270(Guest &g) {
    Cpu &c = *g.c;
    c.r[v0].d[0] = g.read8(c.r[gp].w[0] - 29168u);
    g.cycles(6);
    const bool inicializado = c.r[v0].d[0] != 0ull;
    const std::uint64_t valor = c.r[a0].d[0];
    if (!inicializado) {
        li(c, v1, 0xFFA55C70u);
        c.r[v0].sd[0] = i32(0x02000000u);
        g.cycles(10);
        li(c, a0, 0x01A55C70u);
        co_await g.invoke(fn::heap_allocate_from_global_arena_locked_00124038, 0x001002B0u);
        g.cycles(2);
        c.r[a0].d[0] = c.r[v0].d[0];
        co_await g.invoke(fn::memory_heap_alloc_with_lock_00124090, 0x001002B8u);
        c.r[a0].sd[0] = i32(0x004F0000u);
        li(c, a1, 0x005A9380u);
        c.r[v1].sd[0] = i32(0x02000000u);
        c.r[v0].sd[0] = i32(0x004F0000u);
        li(c, a2, 0x01A56C80u);
        g.write32(dato::monticulo_principal, 0u);
        li(c, v1, 1u);
        c.r[a3].d[0] = 0ull;
        g.write8(0x004EE314u, u8(c.r[v1].w[0]));
        li(c, a0, dato::monticulo_principal);
        g.write16(0x004EE340u, u16(0u));
        g.cycles(18);
        bool repetir;
        do {
            c.r[v1].d[0] = c.r[a3].d[0] & 65535ull;
            li(c, v0, c.r[a3].w[0] + 3u);
            c.r[a3].d[0] = c.r[v0].d[0] & 65535ull;
            li(c, v1, c.r[v1].w[0] << 2);
            li(c, v0, c.r[a0].w[0] + c.r[v1].w[0]);
            const bool menor_que_9 = c.r[a3].sd[0] < 9ll;
            g.write32(c.r[v0].w[0] + 12u, 0u);
            g.write32(c.r[v0].w[0] + 16u, 0u);
            g.cycles(10);
            repetir = menor_que_9;
            g.write32(c.r[v0].w[0] + 20u, 0u);
            if (repetir) { co_await g.loop(0x00100300u); }
        } while (repetir);
        g.cycles(2);
        co_await g.invoke(fn::memory_allocator_init_00101460, 0x00100330u);
        li(c, v0, 1u);
        g.write8(c.r[gp].w[0] - 29168u, u8(c.r[v0].w[0]));
        g.cycles(2);
    }
    g.cycles(2);
    co_await g.invoke(fn::enter_global_critical_0031F200, 0x00100340u);
    li(c, a0, dato::monticulo_principal);
    c.r[a1].d[0] = valor;
    li(c, a2, 32u);
    li(c, a3, 1u);
    c.r[t0].d[0] = 0ull;
    g.cycles(8);
    c.r[t1].d[0] = 0ull;
    co_await g.invoke(fn::call_100e80_100b20_00100DD0, 0x00100360u);
    g.cycles(2);
    const std::uint64_t resultado = c.r[v0].d[0];
    co_await g.invoke(fn::interrupts_unlock_global_0031F1B0, 0x00100368u);
    c.r[v0].d[0] = resultado;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// Cuerpo comun de operator_new_array_00100480 y operator_new_00100590 (gemelas con las direcciones de retorno y de
// salto desplazadas 0x110). Si el byte en gp-29168 es 0 llama heap_allocate_from_global_arena_locked_00124038 (a0 = 0x1A55C70) y memory_heap_alloc_with_lock_00124090, pone en
// el area 0x4EE310 en 0 la palabra en +0, 16 bits en +48 y 3 entradas de 12 bytes en +12/+16/+20 y escribe 1 en el byte
// en +4, llama memory_allocator_init_00101460 y pone el byte en 1. Siempre llama enter_global_critical_0031F200 y call_100e80_100b20_00100DD0 (a0 =
// 0x4EE310, a1 = tamano, a2 = 32, a3 = 0, t0 = 0, t1 = 0), y retorna el valor de call_100e80_100b20_00100DD0 tras llamar interrupts_unlock_global_0031F1B0.
static Task operator_new_comun_00100480(Guest &g, std::uint32_t desplaz) {
    Cpu &c = *g.c;
    c.r[v0].d[0] = g.read8(c.r[gp].w[0] - 29168u);
    g.cycles(6);
    const bool inicializado = c.r[v0].d[0] != 0ull;
    const std::uint64_t tamano = c.r[a0].d[0];
    if (!inicializado) {
        li(c, v1, 0xFFA55C70u);
        li(c, v0, 0x02000000u);
        g.cycles(10);
        li(c, a0, c.r[v1].w[0] + c.r[v0].w[0]);
        co_await g.invoke(fn::heap_allocate_from_global_arena_locked_00124038, 0x001004C0u + desplaz);
        g.cycles(2);
        c.r[a0].d[0] = c.r[v0].d[0];
        co_await g.invoke(fn::memory_heap_alloc_with_lock_00124090, 0x001004C8u + desplaz);
        li(c, v1, 0x00528380u);
        li(c, v0, 0x005A8380u);
        c.r[a0].sd[0] = i32(0x004F0000u);
        li(c, a1, 0x005A9380u);
        c.r[v1].sd[0] = i32(0x02000000u);
        c.r[v0].sd[0] = i32(0x004F0000u);
        li(c, a2, 0x01A56C80u);
        g.write32(dato::monticulo_principal, 0u);
        li(c, v1, 1u);
        c.r[v0].sd[0] = i32(0x004F0000u);
        c.r[a3].d[0] = 0ull;
        g.write8(0x004EE314u, u8(c.r[v1].w[0]));
        li(c, a0, dato::monticulo_principal);
        c.r[v0].sd[0] = i32(0x004F0000u);
        g.write16(0x004EE340u, u16(0u));
        g.cycles(18);
        std::uint64_t cmp_fin;
        bool repetir;
        do {
            c.r[v1].d[0] = c.r[a3].d[0] & 65535ull;
            li(c, v0, c.r[a3].w[0] + 3u);
            c.r[a3].d[0] = c.r[v0].d[0] & 65535ull;
            li(c, v1, c.r[v1].w[0] << 2);
            li(c, v0, c.r[a0].w[0] + c.r[v1].w[0]);
            cmp_fin = c.r[a3].sd[0] < 9ll ? 1ull : 0ull;
            g.write32(c.r[v0].w[0] + 12u, 0u);
            g.write32(c.r[v0].w[0] + 16u, 0u);
            g.cycles(10);
            repetir = cmp_fin != 0ull;
            g.write32(c.r[v0].w[0] + 20u, 0u);
            if (repetir) {
                co_await g.loop(0x00100510u + desplaz);
            }
        } while (repetir);
        g.cycles(2);
        co_await g.invoke(fn::memory_allocator_init_00101460, 0x00100540u + desplaz);
        li(c, v0, 1u);
        g.write8(c.r[gp].w[0] - 29168u, u8(c.r[v0].w[0]));
        g.cycles(2);
    }
    g.cycles(2);
    co_await g.invoke(fn::enter_global_critical_0031F200, 0x00100550u + desplaz);
    li(c, a0, dato::monticulo_principal);
    c.r[a1].d[0] = tamano;
    li(c, a2, 32u);
    c.r[a3].d[0] = 0ull;
    c.r[t0].d[0] = 0ull;
    g.cycles(8);
    c.r[t1].d[0] = 0ull;
    co_await g.invoke(fn::call_100e80_100b20_00100DD0, 0x00100570u + desplaz);
    g.cycles(2);
    const std::uint64_t resultado = c.r[v0].d[0];
    co_await g.invoke(fn::interrupts_unlock_global_0031F1B0, 0x00100578u + desplaz);
    c.r[v0].d[0] = resultado;
    g.cycles(5);
    co_return c.r[v0].d[0];
}
// operator_new_array_00100480: llama al cuerpo comun con direcciones sin desplazar.
Task operator_new_array_00100480(Guest &g) {
    return operator_new_comun_00100480(g, 0u);
}

// operator_new_00100590: llama a operator_new_comun_00100480 con direcciones desplazadas 0x110.
Task operator_new_00100590(Guest &g) {
    return operator_new_comun_00100480(g, 0x110u);
}

// task_destruct_00136DC0: a0 = objeto, a1 = indicador (los 16 bits bajos, con signo). Si el objeto es 0 retorna con
// v0 = objeto. Escribe 0x004B9690 en objeto+56 (tabla_virtual_terciaria), 0x004B9698 en objeto+20 (tabla_virtual_secundaria) y 0x004B96A4 en
// objeto+36 (tabla_virtual); si la palabra en objeto+48 (estado_ejecucion) es 3, 2 o 1 llama call_136980_if_set_then_136cf0_00136940 (a0 = objeto). Si
// objeto+24 (enlace_arbol) no es 0 escribe 0x004B9700 en objeto+36. Si objeto+4 (arreglo_propio) no es 0 escribe 0x004B96F0 en objeto+20, luego 0x004B96E0 en
// objeto+20 y, si la palabra en objeto+4 no es 0, llama operator_delete_array_00100380 con a0 = (palabra en objeto+4) - 16; escribe 0 en objeto+4. Si el
// indicador es mayor que 0 llama operator_delete_00100400 con a0 = objeto. Retorna v0 = objeto.
Task task_destruct_00136DC0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t objeto = c.r[a0].d[0];
    const std::uint32_t objeto32 = u32(objeto);
    g.cycles(7);
    const bool sin_objeto = objeto == 0ull;
    const std::uint64_t indicador = c.r[a1].d[0];
    if (sin_objeto) {
        g.cycles(2);
        c.r[v0].d[0] = objeto;
        g.cycles(5);
        co_return c.r[v0].d[0];
    }
    li(c, v1, 0x004B9690u);
    li(c, v0, 0x004B9698u);
    g.write32(objeto32 + tarea_base::tabla_virtual_terciaria, c.r[v1].w[0]);
    g.write32(objeto32 + tarea_base::tabla_virtual_secundaria, c.r[v0].w[0]);
    li(c, v1, dato::tv_tarea_base);
    li(c, v0, 3u);
    g.write32(objeto32 + tarea_base::tabla_virtual, c.r[v1].w[0]);
    li(c, v1, g.read32(objeto32 + tarea_base::estado_ejecucion));
    g.cycles(13);
    bool destruir_base = c.r[v1].d[0] == c.r[v0].d[0];
    if (!destruir_base) {
        li(c, v0, estado_tarea::activa);
        g.cycles(3);
        destruir_base = c.r[v1].d[0] == c.r[v0].d[0];
    }
    if (!destruir_base) {
        li(c, v0, 1u);
        g.cycles(3);
        destruir_base = c.r[v1].d[0] == c.r[v0].d[0];
    }
    if (destruir_base) {
        g.cycles(2);
        c.r[a0].d[0] = objeto;
        co_await g.invoke(fn::call_136980_if_set_then_136cf0_00136940, 0x00136E68u);
        g.cycles(2);
        li(c, v0, objeto32 + tarea_base::enlace_arbol);
        co_await g.loop(0x00136E2Cu);
    } else {
        li(c, v0, objeto32 + tarea_base::enlace_arbol);
        g.cycles(1);
    }
    g.cycles(2);
    if (c.r[v0].d[0] != 0ull) {
        li(c, v0, 0x004B9700u);
        g.cycles(4);
        g.write32(objeto32 + tarea_base::tabla_virtual, c.r[v0].w[0]);
        co_await g.loop(0x00136E34u);
    }
    li(c, v1, objeto32 + tarea_base::arreglo_propio);
    g.cycles(3);
    if (c.r[v1].d[0] != 0ull) {
        li(c, v0, 0x004B96F0u);
        g.cycles(4);
        g.write32(objeto32 + tarea_base::tabla_virtual_secundaria, c.r[v0].w[0]);
        li(c, v0, 0x004B96E0u);
        g.write32(objeto32 + tarea_base::tabla_virtual_secundaria, c.r[v0].w[0]);
        li(c, v0, g.read32(objeto32 + tarea_base::arreglo_propio));
        g.cycles(6);
        if (c.r[v0].d[0] != 0ull) {
            g.cycles(2);
            li(c, a0, c.r[v0].w[0] - 16u);
            co_await g.invoke(fn::operator_delete_array_00100380, 0x00136EB0u);
        }
        g.cycles(2);
        g.write32(objeto32 + tarea_base::arreglo_propio, 0u);
        co_await g.loop(0x00136E40u);
    }
    c.r[v0].sd[0] = i16(indicador);
    g.cycles(4);
    if (c.r[v0].sd[0] > 0) {
        g.cycles(2);
        c.r[a0].d[0] = objeto;
        co_await g.invoke(fn::operator_delete_00100400, 0x00136E58u);
    }
    g.cycles(2);
    c.r[v0].d[0] = objeto;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// engine_boot_init_system_and_modules_00101DA0: llama format_print_to_standard_output_00125FC8 con a0 = 0x408B00, 0x408B30 y 0x408B00; maybe_sif_rpc_init_once_00111EC0(0), maybe_boot_init_io_semaphores_and_globals_00120C40(0) y
// maybe_boot_send_rpc_command_34_001217B8(2). Repite iop_reboot_with_udnl_image_00117AE8 (a0 = 0x408B60) mientras devuelva 0 y luego maybe_iop_check_status_bit_resume_00117A98 mientras devuelva 0.
// Despues llama maybe_sif_rpc_init_once_00111EC0(0), maybe_iop_heap_bind_rpc_service_00116668, reset_global_clear_4_bytes_00116D48, clear_global_flag_and_buffer_00113878, maybe_boot_init_io_semaphores_and_globals_00120C40(0), maybe_boot_send_rpc_command_34_001217B8(2),
// maybe_engine_wait_semaphore_run_command_00121118(0), cdvd_print_disc_type_00101C20 y format_print_to_standard_output_00125FC8 con a0 = 0x408B00, 0x408B80 y 0x408B00. Reserva 4 bytes con
// operator_new_00100590; si el bloque no es 0 escribe en su palabra 0x4B9610. Guarda el resultado en la palabra en
// gp-29160.
Task engine_boot_init_system_and_modules_00101DA0(Guest &g) {
    Cpu &c = *g.c;
    g.cycles(5);
    li(c, a0, 0x00408B00u);
    co_await g.invoke(fn::format_print_to_standard_output_00125FC8, 0x00101DB4u);
    g.cycles(3);
    li(c, a0, 0x00408B30u);
    co_await g.invoke(fn::format_print_to_standard_output_00125FC8, 0x00101DC0u);
    g.cycles(3);
    li(c, a0, 0x00408B00u);
    co_await g.invoke(fn::format_print_to_standard_output_00125FC8, 0x00101DCCu);
    g.cycles(2);
    c.r[a0].d[0] = 0ull;
    co_await g.invoke(fn::maybe_sif_rpc_init_once_00111EC0, 0x00101DD4u);
    g.cycles(2);
    c.r[a0].d[0] = 0ull;
    co_await g.invoke(fn::maybe_boot_init_io_semaphores_and_globals_00120C40, 0x00101DDCu);
    g.cycles(2);
    li(c, a0, 2u);
    co_await g.invoke(fn::maybe_boot_send_rpc_command_34_001217B8, 0x00101DE4u);
    bool repetir;
    do {
        g.cycles(3);
        li(c, a0, 0x00408B60u);
        co_await g.invoke(fn::iop_reboot_with_udnl_image_00117AE8, 0x00101DF0u);
        c.r[v0].d[0] = 0ull < c.r[v0].d[0] ? 1ull : 0ull;
        c.r[v0].d[0] = c.r[v0].d[0] ^ 1ull;
        g.cycles(4);
        repetir = c.r[v0].d[0] != 0ull;
        if (repetir) {
            co_await g.loop(0x00101DE4u);
        }
    } while (repetir);
    do {
        g.cycles(2);
        co_await g.invoke(fn::maybe_iop_check_status_bit_resume_00117A98, 0x00101E08u);
        c.r[v0].d[0] = 0ull < c.r[v0].d[0] ? 1ull : 0ull;
        c.r[v0].d[0] = c.r[v0].d[0] ^ 1ull;
        g.cycles(6);
        repetir = c.r[v0].d[0] != 0ull;
        if (repetir) {
            co_await g.loop(0x00101E00u);
        }
    } while (repetir);
    g.cycles(2);
    c.r[a0].d[0] = 0ull;
    co_await g.invoke(fn::maybe_sif_rpc_init_once_00111EC0, 0x00101E28u);
    g.cycles(2);
    co_await g.invoke(fn::maybe_iop_heap_bind_rpc_service_00116668, 0x00101E30u);
    g.cycles(2);
    co_await g.invoke(fn::reset_global_clear_4_bytes_00116D48, 0x00101E38u);
    g.cycles(2);
    co_await g.invoke(fn::clear_global_flag_and_buffer_00113878, 0x00101E40u);
    g.cycles(2);
    c.r[a0].d[0] = 0ull;
    co_await g.invoke(fn::maybe_boot_init_io_semaphores_and_globals_00120C40, 0x00101E48u);
    g.cycles(2);
    li(c, a0, 2u);
    co_await g.invoke(fn::maybe_boot_send_rpc_command_34_001217B8, 0x00101E50u);
    g.cycles(2);
    c.r[a0].d[0] = 0ull;
    co_await g.invoke(fn::maybe_engine_wait_semaphore_run_command_00121118, 0x00101E58u);
    g.cycles(2);
    co_await g.invoke(fn::cdvd_print_disc_type_00101C20, 0x00101E60u);
    g.cycles(3);
    li(c, a0, 0x00408B00u);
    co_await g.invoke(fn::format_print_to_standard_output_00125FC8, 0x00101E6Cu);
    g.cycles(3);
    li(c, a0, 0x00408B80u);
    co_await g.invoke(fn::format_print_to_standard_output_00125FC8, 0x00101E78u);
    g.cycles(3);
    li(c, a0, 0x00408B00u);
    co_await g.invoke(fn::format_print_to_standard_output_00125FC8, 0x00101E84u);
    g.cycles(2);
    li(c, a0, 4u);
    co_await g.invoke(fn::operator_new_00100590, 0x00101E8Cu);
    g.cycles(2);
    if (c.r[v0].d[0] != 0ull) {
        li(c, v1, 0x004B9610u);
        g.cycles(4);
        g.write32(c.r[v0].w[0], c.r[v1].w[0]);
        co_await g.loop(0x00101E94u);
    }
    g.cycles(2);
    g.write32(c.r[gp].w[0] - 29160u, c.r[v0].w[0]);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// character_data_get_entry_byte_00135050: con a0 = indice, a1, a2 y a3 (a2 y a3 se guardan como locales de 64 bits). Calcula
// 0x00510000+5008 + a1*28 + a0*112 y lee la palabra en esa direccion+16; si es 0 devuelve 0. Si no, llama a
// pad_lookup_port_slot_buffer_00134C98 con a0 = indice y trabaja con el resultado en a0. Lee el byte en +114: si no es 1 devuelve 0; lee el
// byte en +100: si es menor que 2 (sin signo) devuelve 0. Lee el byte en +106 (v1): si a2 (con signo) no es menor
// que v1 devuelve 0; si a2 es -1 devuelve v1; en otro caso, segun a3 (1, 2, 3 o 4) devuelve el byte en
// a0 + a2*4 + 48, +49, +50 o +51 respectivamente; cualquier otro valor de a3 devuelve 0.
Task character_data_get_entry_byte_00135050(Guest &g) {
    Cpu &c = *g.c;
    c.r[t0].d[0] = c.r[a0].d[0];
    li(c, v1, 112u);
    li(c, a0, 28u);
    mmi::mult(c, 1, c.r[t0].w[0], c.r[v1].w[0]);
    c.r[v1].d[0] = c.lo.d[1];
    mmi::mult(c, 0, c.r[a1].w[0], c.r[a0].w[0]);
    c.r[a0].d[0] = c.lo.d[0];
    c.r[v0].sd[0] = i32(0x00510000u);
    li(c, v0, c.r[v0].w[0] + 5008u);  // dato tabla_mandos_puerto_ranura
    const std::uint64_t indice2 = c.r[a2].d[0];
    li(c, a0, c.r[a0].w[0] + c.r[v1].w[0]);
    li(c, v0, c.r[v0].w[0] + c.r[a0].w[0]);
    li(c, v1, g.read32(c.r[v0].w[0] + 16u));
    g.cycles(17);
    const bool palabra_es_0 = c.r[v1].d[0] == 0ull;
    const std::uint64_t modo = c.r[a3].d[0];
    if (palabra_es_0) {
        c.r[v0].d[0] = 0ull;
        g.cycles(1);
        g.cycles(1);
        g.cycles(4);
        co_return c.r[v0].d[0];
    }
    g.cycles(2);
    { c.r[a0].d[0] = c.r[t0].d[0]; co_await g.invoke(fn::pad_lookup_port_slot_buffer_00134C98, 0x0013509Cu); }
    c.r[a0].d[0] = c.r[v0].d[0];
    c.r[a1].d[0] = g.read8(c.r[a0].w[0] + 114u);
    li(c, v0, 1u);
    g.cycles(5);
    {
        const bool distinto_1 = c.r[a1].d[0] != c.r[v0].d[0];
        c.r[v0].d[0] = 0ull;
        if (distinto_1) {
            g.cycles(1);
            g.cycles(4);
            co_return c.r[v0].d[0];
        }
    }
    c.r[v0].d[0] = g.read8(c.r[a0].w[0] + 100u);
    c.r[v0].d[0] = c.r[v0].d[0] < u64(2ll) ? 1ull : 0ull;
    g.cycles(4);
    {
        const bool menor_2 = c.r[v0].d[0] != 0ull;
        c.r[v0].d[0] = 0ull;
        if (menor_2) {
            g.cycles(1);
            g.cycles(4);
            co_return c.r[v0].d[0];
        }
    }
    c.r[v1].d[0] = g.read8(c.r[a0].w[0] + 106u);
    c.r[v0].d[0] = i64(indice2) < c.r[v1].sd[0] ? 1ull : 0ull;
    g.cycles(4);
    const bool fuera_de_rango = c.r[v0].d[0] == 0ull;
    li(c, v0, 0u - 1u);
    if (!fuera_de_rango) {
        g.cycles(2);
        const bool indice2_es_m1 = indice2 == c.r[v0].d[0];
        li(c, v0, 2u);
        if (indice2_es_m1) {
            g.cycles(2);
            c.r[v0].d[0] = c.r[v1].d[0];
            g.cycles(1);
            g.cycles(4);
            co_return c.r[v0].d[0];
        }
        // lectura del byte en a0 + indice2*4 + desp
        auto leer_byte_tabla = [&](std::uint32_t desp) -> std::uint64_t {
            li(c, v1, u32(indice2) << 2);
            li(c, v1, c.r[a0].w[0] + c.r[v1].w[0]);
            g.cycles(4);
            c.r[v0].d[0] = g.read8(c.r[v1].w[0] + desp);
            g.cycles(1);
            g.cycles(4);
            return c.r[v0].d[0];
        };
        g.cycles(2);
        const bool modo_es_2 = modo == c.r[v0].d[0];
        c.r[v0].d[0] = i64(modo) < 3ll ? 1ull : 0ull;
        if (modo_es_2) {
            co_return leer_byte_tabla(49u);
        }
        g.cycles(2);
        const bool modo_menor_3 = c.r[v0].d[0] != 0ull;
        li(c, v0, 3u);
        if (modo_menor_3) {
            g.cycles(2);
            const bool modo_es_1 = modo == c.r[a1].d[0];
            c.r[v0].d[0] = 0ull;
            if (modo_es_1) {
                co_return leer_byte_tabla(48u);
            }
            g.cycles(2);
            g.cycles(4);
            co_return c.r[v0].d[0];
        }
        g.cycles(2);
        const bool modo_es_3 = modo == c.r[v0].d[0];
        li(c, v0, 4u);
        if (modo_es_3) {
            co_return leer_byte_tabla(50u);
        }
        g.cycles(2);
        const bool modo_es_4 = modo == c.r[v0].d[0];
        c.r[v0].d[0] = 0ull;
        if (modo_es_4) {
            co_return leer_byte_tabla(51u);
        }
        g.cycles(2);
        g.cycles(4);
        co_return c.r[v0].d[0];
    }
    c.r[v0].d[0] = 0ull;
    g.cycles(1);
    g.cycles(1);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// pad_get_analog_axis_with_deadzone_0031B280: a0 = objeto, a1 = indice (se guarda), f12 = valor (se copia en f20). Si la palabra en objeto+52 no es 0
// y el valor es menor que 1.0 llama pad_get_analog_if_mode_matches_0031A700 con a1 = 112; si v0 no es 0 lee el byte en v0+indice, lo convierte a
// float (f2) y le resta 128.0. Si f20 es menor que 0.0 lo pone en 0.0, si no lo multiplica por 128.0. Luego, si f2 es
// menor que -f20 le suma f20; si no, si f2 es menor o igual que f20 lo pone en 0.0 y si no le resta f20. Retorna con
// f0 = f2 / (128.0 - f20). En los demas casos retorna con f0 = 0.0.
Task pad_get_analog_axis_with_deadzone_0031B280(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t fp1 = c.f[1];
    std::uint32_t fp2 = c.f[2];
    std::uint32_t fp20 = c.f[20];
    li(c, a0, g.read32(c.r[a0].w[0] + 52u));
    const std::uint64_t indice = c.r[a1].d[0];
    g.cycles(8);
    const bool sin_palabra = c.r[a0].d[0] == 0ull;
    fp20 = c.f[12];
    if (!sin_palabra) {
        c.r[v0].sd[0] = i32(f32(1.0f));
        c.f[0] = c.r[v0].w[0];
        fpu_compare(c, fp::key(fp20) < fp::key(c.f[0]));
        g.cycles(6);
        const bool menor_que_uno = (c.fcr31 & kFpuCondition) != 0;
        li(c, a1, 112u);
        if (menor_que_uno) {
            g.cycles(2);
            co_await g.invoke(fn::pad_get_analog_if_mode_matches_0031A700, 0x0031B2C0u);
            g.cycles(2);
            if (c.r[v0].d[0] == 0ull) {
                c.f[0] = 0u;
                g.cycles(3);
                g.cycles(1);
                g.cycles(4);
                co_return c.r[v0].d[0];
            }
            li(c, v0, c.r[v0].w[0] + u32(indice));
            c.r[v0].d[0] = g.read8(c.r[v0].w[0]);
            g.cycles(4);
            li(c, v1, c.r[v0].w[0] >> 1);
            c.f[0] = c.r[v0].w[0];
            g.cycles(3);
            fp2 = fp::cvt_s_w(c.f[0]);
            c.r[v0].sd[0] = i32(f32(128.0f));
            fp1 = c.r[v0].w[0];
            c.f[0] = 0u;
            fpu_compare(c, fp::key(fp20) < fp::key(c.f[0]));
            g.cycles(7);
            const bool negativo = (c.fcr31 & kFpuCondition) != 0;
            fp2 = fp::ee::sub(c.fcr31, fp2, fp1);
            if (negativo) {
                g.cycles(2);
                fp20 = c.f[0];
                co_await g.loop(0x0031B31Cu);
            } else {
                fp20 = fp::ee::mul(c.fcr31, fp20, fp1);
                g.cycles(1);
            }
            c.f[0] = fp20 ^ fp::kSign;
            fpu_compare(c, fp::key(fp2) < fp::key(c.f[0]));
            g.cycles(4);
            if ((c.fcr31 & kFpuCondition) != 0) {
                g.cycles(2);
                fp2 = fp::ee::add(c.fcr31, fp2, fp20);
                co_await g.loop(0x0031B33Cu);
                c.r[v0].sd[0] = i32(f32(128.0f));
                g.cycles(1);
            } else {
                fpu_compare(c, fp::key(fp2) <= fp::key(fp20));
                g.cycles(3);
                if ((c.fcr31 & kFpuCondition) != 0) {
                    fp2 = 0u;
                    g.cycles(3);
                    c.r[v0].sd[0] = i32(f32(128.0f));
                    co_await g.loop(0x0031B340u);
                } else {
                    fp2 = fp::ee::sub(c.fcr31, fp2, fp20);
                    g.cycles(1);
                    c.r[v0].sd[0] = i32(f32(128.0f));
                    g.cycles(1);
                }
            }
            c.f[0] = c.r[v0].w[0];
            c.f[0] = fp::ee::sub(c.fcr31, c.f[0], fp20);
            c.f[0] = fp::ee::div(c.fcr31, fp2, c.f[0]);
            g.cycles(8);
            g.cycles(1);
            g.cycles(4);
            co_return c.r[v0].d[0];
        }
    }
    c.f[0] = 0u;
    g.cycles(3);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// character_data_query_field_by_selector_00135290: con a0 = indice, a1, a2 y a3 (a2 y a3 se guardan como locales de 64 bits). Calcula
// 0x00510000+5008 + a1*28 + a0*112 y lee la palabra en esa direccion+16; si es 0 devuelve 0. Si no, llama a
// pad_lookup_port_slot_buffer_00134C98 con a0 = indice y trabaja con el resultado en a0. Lee el byte en +114: si no es 1 devuelve 0; lee el
// byte en +113: si es 2 devuelve 0. Luego segun a2: con 2 lee el byte en +100 (si es igual a v1 devuelve 0) y
// devuelve la media palabra en +80+(byte en +105)*2; con 1 lee el byte en +101 (si es 243 devuelve 0, si no devuelve
// ese byte >> 4); con 3 lee el byte en +100 (si es igual a v1 devuelve 0) y devuelve el byte en +105; con 4 lee el
// byte en +100 (si es igual a v1 devuelve 0); si a3 es -1 devuelve el byte en +104; si no, con a3 menor que ese byte
// devuelve la media palabra en +80+a3*2 y si no 0; cualquier otro valor de a2 devuelve 0.
Task character_data_query_field_by_selector_00135290(Guest &g) {
    Cpu &c = *g.c;
    c.r[t0].d[0] = c.r[a0].d[0];
    li(c, v1, 112u);
    li(c, a0, 28u);
    mmi::mult(c, 1, c.r[t0].w[0], c.r[v1].w[0]);
    c.r[v1].d[0] = c.lo.d[1];
    mmi::mult(c, 0, c.r[a1].w[0], c.r[a0].w[0]);
    c.r[a0].d[0] = c.lo.d[0];
    c.r[v0].sd[0] = i32(0x00510000u);
    li(c, v0, c.r[v0].w[0] + 5008u);  // dato tabla_mandos_puerto_ranura
    const std::uint64_t modo = c.r[a2].d[0];
    li(c, a0, c.r[a0].w[0] + c.r[v1].w[0]);
    li(c, v0, c.r[v0].w[0] + c.r[a0].w[0]);
    li(c, v1, g.read32(c.r[v0].w[0] + 16u));
    g.cycles(17);
    const bool palabra_es_0 = c.r[v1].d[0] == 0ull;
    const std::uint64_t indice2 = c.r[a3].d[0];
    if (palabra_es_0) {
        c.r[v0].d[0] = 0ull;
        g.cycles(1);
        g.cycles(1);
        g.cycles(4);
        co_return c.r[v0].d[0];
    }
    g.cycles(2);
    { c.r[a0].d[0] = c.r[t0].d[0]; co_await g.invoke(fn::pad_lookup_port_slot_buffer_00134C98, 0x001352DCu); }
    c.r[a0].d[0] = c.r[v0].d[0];
    c.r[v1].d[0] = g.read8(c.r[a0].w[0] + 114u);
    li(c, v0, 1u);
    g.cycles(5);
    {
        const bool distinto_1 = c.r[v1].d[0] != c.r[v0].d[0];
        c.r[v0].d[0] = 0ull;
        if (distinto_1) {
            g.cycles(1);
            g.cycles(4);
            co_return c.r[v0].d[0];
        }
    }
    c.r[v0].d[0] = g.read8(c.r[a0].w[0] + 113u);
    li(c, a1, 2u);
    g.cycles(4);
    {
        const bool es_2 = c.r[v0].d[0] == c.r[a1].d[0];
        c.r[v0].d[0] = 0ull;
        if (es_2) {
            g.cycles(1);
            g.cycles(4);
            co_return c.r[v0].d[0];
        }
    }
    g.cycles(2);
    const bool modo_es_2 = modo == c.r[a1].d[0];
    c.r[v0].d[0] = i64(modo) < 3ll ? 1ull : 0ull;
    if (!modo_es_2) {
        g.cycles(2);
        const bool modo_menor_3 = c.r[v0].d[0] != 0ull;
        li(c, v0, 3u);
        if (modo_menor_3) {
            g.cycles(2);
            const bool modo_es_1 = modo == c.r[v1].d[0];
            c.r[v0].d[0] = 0ull;
            if (!modo_es_1) {
                g.cycles(2);
                g.cycles(4);
                co_return c.r[v0].d[0];
            }
            // modo 1
            c.r[v1].d[0] = g.read8(c.r[a0].w[0] + 101u);
            li(c, v0, 243u);
            g.cycles(4);
            const bool es_243 = c.r[v1].d[0] == c.r[v0].d[0];
            li(c, v0, c.r[v1].w[0] >> 4);
            if (es_243) {
                c.r[v0].d[0] = 0ull;
                g.cycles(1);
                g.cycles(1);
                g.cycles(4);
                co_return c.r[v0].d[0];
            }
            g.cycles(2);
            g.cycles(4);
            co_return c.r[v0].d[0];
        }
        g.cycles(2);
        const bool modo_es_3 = modo == c.r[v0].d[0];
        li(c, v0, 4u);
        if (modo_es_3) {
            // modo 3
            c.r[v0].d[0] = g.read8(c.r[a0].w[0] + 100u);
            g.cycles(3);
            const bool igual_v1 = c.r[v0].d[0] == c.r[v1].d[0];
            c.r[v0].d[0] = 0ull;
            if (igual_v1) {
                g.cycles(1);
                g.cycles(4);
                co_return c.r[v0].d[0];
            }
            g.cycles(2);
            c.r[v0].d[0] = g.read8(c.r[a0].w[0] + 105u);
            g.cycles(1);
            g.cycles(4);
            co_return c.r[v0].d[0];
        }
        g.cycles(2);
        const bool modo_es_4 = modo == c.r[v0].d[0];
        c.r[v0].d[0] = 0ull;
        if (!modo_es_4) {
            g.cycles(2);
            g.cycles(4);
            co_return c.r[v0].d[0];
        }
        // modo 4
        c.r[v0].d[0] = g.read8(c.r[a0].w[0] + 100u);
        g.cycles(3);
        const bool igual_v1 = c.r[v0].d[0] == c.r[v1].d[0];
        li(c, v0, 0u - 1u);
        if (igual_v1) {
            c.r[v0].d[0] = 0ull;
            g.cycles(1);
            g.cycles(1);
            g.cycles(4);
            co_return c.r[v0].d[0];
        }
        g.cycles(2);
        const bool indice2_distinto_m1 = indice2 != c.r[v0].d[0];
        c.r[v0].d[0] = g.read8(c.r[a0].w[0] + 104u);
        if (!indice2_distinto_m1) {
            g.cycles(2);
            g.cycles(4);
            co_return c.r[v0].d[0];
        }
        c.r[v0].d[0] = i64(indice2) < c.r[v0].sd[0] ? 1ull : 0ull;
        g.cycles(3);
        const bool no_menor = c.r[v0].d[0] == 0ull;
        li(c, v1, u32(indice2) << 1);
        if (no_menor) {
            c.r[v0].d[0] = 0ull;
            g.cycles(1);
            g.cycles(1);
            g.cycles(4);
            co_return c.r[v0].d[0];
        }
    } else {
        // modo 2
        c.r[v0].d[0] = g.read8(c.r[a0].w[0] + 100u);
        g.cycles(3);
        const bool igual_v1 = c.r[v0].d[0] == c.r[v1].d[0];
        c.r[v0].d[0] = 0ull;
        if (igual_v1) {
            g.cycles(1);
            g.cycles(4);
            co_return c.r[v0].d[0];
        }
        c.r[v1].d[0] = g.read8(c.r[a0].w[0] + 105u);
        g.cycles(3);
        li(c, v1, c.r[v1].w[0] << 1);
    }
    // lectura de la media palabra en +80 + v1 (v1 ya vale 2*indice)
    li(c, v1, c.r[a0].w[0] + c.r[v1].w[0]);
    g.cycles(3);
    c.r[v0].d[0] = g.read16(c.r[v1].w[0] + 80u);
    g.cycles(1);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// task_list_count_and_advance_states_00137140: a0 = lista (se guarda), objeto = a0. Con inicio = palabra en (palabra en lista+0)+20 y fin = palabra en
// (palabra en (palabra en lista+0)+16)+8 recorre los nodos (siguiente = palabra en nodo+8) hasta fin; escribe 0 en
// lista+4. Primer recorrido: por cada nodo con la palabra en (palabra en nodo+12)+48 igual a 3 suma 1 a la palabra en
// objeto+4, guarda la palabra en nodo+12 en objeto+8 y llama por tabla (palabra en (palabra en objeto+8)+56)+68 con
// a0 = palabra en objeto+8, y escribe 0 en objeto+8. Segundo recorrido (de nuevo de inicio a fin): por cada nodo con
// la palabra en (palabra en nodo+12)+48 igual a 2 escribe 3 en esa palabra y suma 1 a la palabra en objeto+4.
Task task_list_count_and_advance_states_00137140(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t destino;
    const std::uint64_t objeto = c.r[a0].d[0];
    const std::uint32_t objeto32 = u32(objeto);
    li(c, v1, g.read32(c.r[a0].w[0]));
    const std::uint64_t inicio = word(g.read32(c.r[v1].w[0] + 20u));
    li(c, v1, g.read32(c.r[v1].w[0] + 16u));
    std::uint64_t nodo = inicio;
    const std::uint64_t fin = word(g.read32(c.r[v1].w[0] + 8u));
    g.cycles(14);
    const bool vacia = inicio == fin;
    g.write32(c.r[a0].w[0] + 4u, 0u);
    if (!vacia) {
        bool repetir;
        do {
            c.r[a1].d[0] = nodo << 32;
            li(c, v1, 3u);
            c.r[a1].d[0] = u64(c.r[a1].sd[0] >> 32);
            li(c, a0, g.read32(c.r[a1].w[0] + 12u));
            li(c, a0, g.read32(c.r[a0].w[0] + 48u));
            g.cycles(7);
            if (c.r[a0].d[0] == c.r[v1].d[0]) {
                li(c, v0, g.read32(objeto32 + 4u));
                li(c, v0, c.r[v0].w[0] + 1u);
                g.write32(objeto32 + 4u, c.r[v0].w[0]);
                li(c, v0, g.read32(c.r[a1].w[0] + 12u));
                g.write32(objeto32 + 8u, c.r[v0].w[0]);
                li(c, a0, g.read32(objeto32 + 8u));
                destino = g.read32(c.r[a0].w[0] + 56u);
                destino = g.read32(destino + 68u);
                g.cycles(10);
                co_await g.invoke(destino, 0x00137240u);
                g.cycles(2);
                g.write32(objeto32 + 8u, 0u);
                co_await g.loop(0x00137198u);
            } else {
                g.cycles(1);
            }
            c.r[v1].d[0] = nodo << 32;
            c.r[v1].d[0] = u64(c.r[v1].sd[0] >> 32);
            nodo = word(g.read32(c.r[v1].w[0] + 8u));
            c.r[v1].d[0] = fin << 32;
            c.r[v1].d[0] = u64(c.r[v1].sd[0] >> 32);
            g.cycles(7);
            repetir = nodo != c.r[v1].d[0];
            if (repetir) { co_await g.loop(0x00137178u); }
        } while (repetir);
        g.cycles(1);
    }
    c.r[t0].d[0] = inicio << 32;
    c.r[a3].d[0] = fin << 32;
    c.r[t0].d[0] = u64(c.r[t0].sd[0] >> 32);
    c.r[a3].d[0] = u64(c.r[a3].sd[0] >> 32);
    g.cycles(6);
    if (c.r[t0].d[0] != c.r[a3].d[0]) {
        li(c, a0, 3u);
        li(c, a1, 2u);
        g.cycles(2);
        bool repetir2;
        do {
            c.r[v1].d[0] = c.r[t0].d[0] << 32;
            c.r[v1].d[0] = u64(c.r[v1].sd[0] >> 32);
            li(c, v1, g.read32(c.r[v1].w[0] + 12u));
            li(c, a2, c.r[v1].w[0] + 48u);
            li(c, v1, g.read32(c.r[v1].w[0] + 48u));
            g.cycles(7);
            if (c.r[v1].d[0] == c.r[a1].d[0]) {
                g.write32(c.r[a2].w[0], c.r[a0].w[0]);
                li(c, v1, g.read32(objeto32 + 4u));
                li(c, v1, c.r[v1].w[0] + 1u);
                g.cycles(5);
                g.write32(objeto32 + 4u, c.r[v1].w[0]);
                co_await g.loop(0x001371F8u);
            } else {
                g.cycles(1);
            }
            c.r[v1].d[0] = c.r[t0].d[0] << 32;
            c.r[v1].d[0] = u64(c.r[v1].sd[0] >> 32);
            li(c, t0, g.read32(c.r[v1].w[0] + 8u));
            g.cycles(5);
            repetir2 = c.r[t0].d[0] != c.r[a3].d[0];
            if (repetir2) { co_await g.loop(0x001371D8u); }
        } while (repetir2);
        g.cycles(1);
    }
    g.cycles(2);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// timer_alarm_table_add_entry_003D4D40: a0 (16 bits bajos), a1 y a2 son parametros. Lee la palabra en 0xB0001800 y suma a0 a ella. Si la
// palabra en 0x80076700 es menor que 64 busca el primer bit en 0 de los 64 bits en 0x80076708 (un bit por entrada),
// lo pone a 1 y llama FUN_00076058 (a0 = palabra de 0xB0001800, a1 = suma) y FUN_00076460. Rellena una entrada de 20
// bytes en 0x80076740 + 20*v0 (16 bits en +0 y +2, palabras en +4, +8, +12 y +16) e incrementa la palabra en
// 0x80076700. Si la palabra en 0x80076700 no es menor que 64 retorna -1.
Task timer_alarm_table_add_entry_003D4D40(Guest &g) {
    Cpu &c = *g.c;
    std::uint64_t arg1 = c.r[a1].d[0];
    std::uint64_t arg2 = c.r[a2].d[0];
    c.r[v0].d[0] = word(0xB0001800u);
    std::uint64_t suma = c.r[a0].d[0] & 65535ull;
    li(c, v1, g.read32(0x80076700u));
    const std::uint64_t palabra_hw = word(g.read32(c.r[v0].w[0]));
    c.r[v1].d[0] = c.r[v1].sd[0] < 64ll ? 1ull : 0ull;
    g.cycles(21);
    const bool hay_sitio = c.r[v1].d[0] != 0ull;
    suma = word(u32(suma) + u32(palabra_hw));
    if (!hay_sitio) {
        g.cycles(2);
        li(c, v0, 0u - 1u);
        g.cycles(11);
        co_return c.r[v0].d[0];
    }
    c.r[a1].sd[0] = i32(0x80070000u);
    c.r[v1].d[0] = 0ull;
    c.r[a0].d[0] = ld64(c.r[a1].w[0] + 26376u);
    c.r[v0].d[0] = c.r[a0].d[0] >> (c.r[v1].w[0] & 63u);
    g.cycles(4);
    std::uint64_t indice = 0ull;
    bool bit_libre = false;
    bool repetir;
    do {
        c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
        g.cycles(3);
        const bool bit_es_0 = c.r[v0].d[0] == 0ull;
        li(c, v0, 1u);
        if (bit_es_0) {
            co_await g.loop(0x003D4D9Cu);
            indice = c.r[v1].d[0];
            c.r[v0].d[0] = c.r[v0].d[0] << (c.r[v1].w[0] & 63u);
            c.r[v0].d[0] = c.r[a0].d[0] | c.r[v0].d[0];
            g.cycles(5);
            st64(c.r[a1].w[0] + 26376u, c.r[v0].d[0]);
            bit_libre = true;
            break;
        }
        li(c, v1, c.r[v1].w[0] + 1u);
        c.r[v0].d[0] = c.r[v1].sd[0] < 64ll ? 1ull : 0ull;
        g.cycles(4);
        repetir = c.r[v0].d[0] != 0ull;
        c.r[v0].d[0] = c.r[a0].d[0] >> (c.r[v1].w[0] & 63u);
        if (repetir) {
            co_await g.loop(0x003D4DC0u);
        }
    } while (repetir);
    if (!bit_libre) {
        indice = word(0u - 1u);
        g.cycles(1);
    }
    g.cycles(2);
    c.r[v0].d[0] = indice;
    if (i64(indice) >= 0) {
        const std::uint64_t valor_gp = c.r[gp].d[0];
        c.r[a1].d[0] = suma;
        g.cycles(4);
        c.r[a0].d[0] = palabra_hw;
        co_await g.invoke(0x00076058u, 0x003D4DF8u);
        li(c, a0, 20u);
        c.r[t0].sd[0] = i32(0x80070000u);
        mmi::mult(c, 0, c.r[v0].w[0], c.r[a0].w[0]);
        c.r[v0].d[0] = c.lo.d[0];
        li(c, v1, c.r[t0].w[0] + 26432u);
        li(c, a1, g.read32(0x80076700u));
        std::uint32_t direccion_palabra = c.r[v1].w[0] + 4u;
        li(c, a1, c.r[a1].w[0] + 1u);
        li(c, a0, c.r[v0].w[0] + c.r[v1].w[0]);
        li(c, a3, c.r[v1].w[0] + c.r[v0].w[0]);
        direccion_palabra = c.r[v0].w[0] + direccion_palabra;
        g.write16(c.r[a0].w[0] + 2u, u16(u32(palabra_hw)));
        g.write16(c.r[a0].w[0], u16(u32(suma)));
        c.r[a2].d[0] = c.r[a3].d[0];
        g.write32(direccion_palabra, u32(indice));
        c.r[v1].d[0] = c.r[a2].d[0];
        g.write32(c.r[a3].w[0] + 16u, u32(valor_gp));
        c.r[a0].d[0] = g.read16(c.r[t0].w[0] + 26432u);
        g.write32(c.r[a2].w[0] + 8u, u32(arg1));
        g.write32(c.r[v1].w[0] + 12u, u32(arg2));
        g.cycles(21);
        g.write32(0x80076700u, c.r[a1].w[0]);
        co_await g.invoke(0x00076460u, 0x003D4E4Cu);
        li(c, v0, g.read32(direccion_palabra));
        g.cycles(1);
    }
    g.cycles(11);
    co_return c.r[v0].d[0];
}

// pad_stick_to_angle_and_magnitude_0013B5E0: con a0 = objeto, f12 y f13. Escribe en la pila f12 en sp+96, 0 en sp+100, f13 en sp+104 y 0x3F800000
// en sp+108, llama a vec3_length_00323E30 con a0 = sp+96 y guarda su f0 (largo). Si f12 es igual a la palabra en
// (gp-32728) y f13 es igual a la palabra en (gp-32724), escribe 0 en objeto+0 y el largo en objeto+4 y devuelve v0 =
// 0x3F800000. Si no, llama a op_set_vec4_components_from_floats_0013B800 (a0 = sp+64, f12 = f12 menos la palabra en (gp-32728), f13 = f13 menos la
// palabra en (gp-32724), f14 = 0, f15 = 0x3F800000), vec4_normalized_copy_0013B7A0 (a0 = sp+80, a1 = resultado), op_set_vec4_components_from_floats_0013B800 (a0 =
// sp+48, f12 = 0, f13 = 0xBF800000, f14 = 0, f15 = 0x3F800000), call_vec3_dot_0013B780 (a0 = sp+80, a1 = resultado) y
// float_clamp_pointed_value_to_range_0013B740 (a0 = sp+124, a1 = gp-32716, a2 = gp-32720); llama a maybe_forward_angle_double_math_call_0011D270 con f12 = f0, a convert_float_to_double_0011F118 con
// f12 = f0 de maybe_forward_angle_double_math_call_0011D270 y a double_is_nan_0011CB60 con a0 = resultado. Si el resultado de double_is_nan_0011CB60 no es 0 escribe 0 en
// objeto+0 y el largo en objeto+4; si es 0 escribe en objeto+0 el f0 de maybe_forward_angle_double_math_call_0011D270 (con el signo invertido si f12
// es menor que la palabra en (gp-32728)) y el largo en objeto+4. Devuelve v0.
Task pad_stick_to_angle_and_magnitude_0013B5E0(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t fp1 = c.f[1];
    std::uint32_t fp20 = c.f[20];
    std::uint32_t fp21 = c.f[21];
    std::uint32_t fp22 = c.f[22];
    std::uint32_t fp23 = c.f[23];
    c.r[v0].sd[0] = i32(f32(1.0f));
    const std::uint64_t objeto = c.r[a0].d[0];
    li(c, a0, c.r[sp].w[0] + 96u);
    fp23 = c.f[12];
    g.write32(c.r[sp].w[0] + 108u, c.r[v0].w[0]);
    fp20 = c.f[13];
    g.write32(c.r[sp].w[0] + 100u, 0u);
    g.write32(c.r[sp].w[0] + 96u, fp23);
    g.cycles(17);
    { g.write32(c.r[sp].w[0] + 104u, fp20); co_await g.invoke(fn::vec3_length_00323E30, 0x0013B624u); }
    fp22 = c.f[0];
    c.f[0] = g.read32(c.r[gp].w[0] - 32728u);
    fp21 = 0u;
    fpu_compare(c, fp::key(c.f[0]) == fp::key(fp23));
    g.cycles(6);
    bool mismo_punto = (c.fcr31 & kFpuCondition) != 0;
    if (mismo_punto) {
        c.f[0] = g.read32(c.r[gp].w[0] - 32724u);
        fpu_compare(c, fp::key(c.f[0]) == fp::key(fp20));
        g.cycles(4);
        mismo_punto = (c.fcr31 & kFpuCondition) != 0;
    }
    // escribe fp21 en objeto+0 y fp22 en objeto+4 (primer retorno)
    auto escribir_y_volver = [&]() -> std::uint64_t {
        g.write32(u32(objeto), fp21);
        g.cycles(1);
        g.cycles(2);
        g.write32(u32(objeto) + 4u, fp22);
        g.cycles(8);
        return c.r[v0].d[0];
    };
    if (mismo_punto) {
        co_return escribir_y_volver();
    }
    fp1 = g.read32(c.r[gp].w[0] - 32728u);
    c.r[v0].sd[0] = i32(f32(1.0f));
    c.f[0] = g.read32(c.r[gp].w[0] - 32724u);
    li(c, a0, c.r[sp].w[0] + 64u);
    c.f[15] = c.r[v0].w[0];
    c.f[14] = 0u;
    c.f[12] = fp::ee::sub(c.fcr31, fp23, fp1);
    g.cycles(9);
    { c.f[13] = fp::ee::sub(c.fcr31, fp20, c.f[0]); co_await g.invoke(fn::op_set_vec4_components_from_floats_0013B800, 0x0013B67Cu); }
    c.r[a1].d[0] = c.r[v0].d[0];
    g.cycles(3);
    { li(c, a0, c.r[sp].w[0] + 80u); co_await g.invoke(fn::vec4_normalized_copy_0013B7A0, 0x0013B688u); }
    c.r[v0].sd[0] = i32(f32(-1.0f));
    li(c, a0, c.r[sp].w[0] + 48u);
    c.f[13] = c.r[v0].w[0];
    c.f[12] = 0u;
    c.r[v0].sd[0] = i32(f32(1.0f));
    c.f[15] = c.r[v0].w[0];
    g.cycles(8);
    { c.f[14] = c.f[12]; co_await g.invoke(fn::op_set_vec4_components_from_floats_0013B800, 0x0013B6A8u); }
    c.r[a1].d[0] = c.r[v0].d[0];
    g.cycles(3);
    { li(c, a0, c.r[sp].w[0] + 80u); co_await g.invoke(fn::call_vec3_dot_0013B780, 0x0013B6B4u); }
    g.write32(c.r[sp].w[0] + 124u, c.f[0]);
    li(c, a0, c.r[sp].w[0] + 124u);
    li(c, a1, c.r[gp].w[0] - 32716u);
    g.cycles(5);
    { li(c, a2, c.r[gp].w[0] - 32720u); co_await g.invoke(fn::float_clamp_pointed_value_to_range_0013B740, 0x0013B6C8u); }
    g.write32(c.r[sp].w[0] + 124u, c.f[0]);
    g.cycles(3);
    { c.f[12] = c.f[0]; co_await g.invoke(fn::maybe_forward_angle_double_math_call_0011D270, 0x0013B6D4u); }
    fp20 = c.f[0];
    g.cycles(3);
    { c.f[12] = fp20; co_await g.invoke(fn::convert_float_to_double_0011F118, 0x0013B6E0u); }
    g.cycles(2);
    { c.r[a0].d[0] = c.r[v0].d[0]; co_await g.invoke(fn::double_is_nan_0011CB60, 0x0013B6E8u); }
    g.cycles(2);
    if (c.r[v0].d[0] != 0ull) {
        co_await g.loop(0x0013B64Cu);
        co_return escribir_y_volver();
    }
    c.f[0] = g.read32(c.r[gp].w[0] - 32728u);
    fpu_compare(c, fp::key(fp23) < fp::key(c.f[0]));
    g.cycles(4);
    if ((c.fcr31 & kFpuCondition) == 0) {
        g.cycles(2);
        fp21 = fp20;
    } else {
        fp20 = fp20 ^ fp::kSign;
        fp21 = fp20;
        g.cycles(2);
    }
    g.cycles(2);
    g.write32(u32(objeto), fp21);
    co_await g.loop(0x0013B650u);
    g.cycles(2);
    g.write32(u32(objeto) + 4u, fp22);
    g.cycles(8);
    co_return c.r[v0].d[0];
}

// maybe_FrameEndWait: con a0 = objeto. Lee la palabra en 0x00520000+30688 (actual) y la palabra en objeto+32,
// escribe actual en objeto+32 y guarda la resta actual - anterior (delta); vuelve a leer la palabra en
// 0x00520000+30688 (lectura inicial). Escribe 0x3F800000 en la palabra en 0x00510000+5812, 0 en las palabras en
// +5832 y +5828 y 0 en el byte en +5824. Llama a video_mode_frames_per_second_00352790; calcula f12 = (delta como
// float) * (0x42700000 dividido por f0), y si f12 no es menor o igual que 0x40800000 lo reemplaza por 0x40800000.
// Llama a time_scale_clock_tree_update_0013EFC0 (a0 = 0x00510000+5792), maybe_task_get_current_global_pointer_00137920 y task_list_count_and_advance_states_00137140 (a0 = resultado anterior),
// pad_get_held_0013B1E0 con a1 = -1 y a0 = palabra en (palabra en ((palabra en (gp-29148))+juego::tareas)); si ese
// resultado & 65535 & 61680 es 0 llama dos veces a random_next_mt19937_001AF5B0. Carga f12 de la palabra en
// 0x00510000+5904, llama a voice_apply_all_001CE6E0 con a0 = palabra en objeto+juego::reproductor_flujos, suma 1 a la media
// palabra en (gp-31996) y a la palabra en objeto+36. Si el byte en objeto+juego::carga_en_curso no es 0, repite
// mientras la palabra en 0x00520000+30688 menos la lectura inicial sea 0.
Task maybe_FrameEndWait(Guest &g) {
    Cpu &c = *g.c;
#ifndef call
    ps2::pace::maker();  // MOD-HOOK: el hilo que hace las imagenes, que es el que espera cuando el equipo no llega (F-0290)
#endif
    std::uint32_t fp1 = c.f[1];
    c.r[v0].sd[0] = i32(0x00520000u);
    c.r[a3].sd[0] = i32(0x00520000u);
    c.r[a2].sd[0] = i32(0x00510000u);
    c.r[a1].sd[0] = i32(0x00510000u);
    c.r[v1].sd[0] = i32(0x00510000u);
    li(c, t2, g.read32(c.r[v0].w[0] + 30688u));  // dato contador_vblank
    c.r[t0].sd[0] = i32(f32(1.0f));
    li(c, t1, g.read32(c.r[a0].w[0] + 32u));
    const std::uint64_t objeto = c.r[a0].d[0];
    c.r[v0].sd[0] = i32(0x00510000u);
    g.write32(c.r[a0].w[0] + 32u, c.r[t2].w[0]);
    const std::uint64_t delta = word(c.r[t2].w[0] - c.r[t1].w[0]);
    const std::uint32_t lectura_inicial = g.read32(c.r[a3].w[0] + 30688u);  // dato contador_vblank
    g.write32(c.r[v0].w[0] + 5812u, c.r[t0].w[0]);
    g.write32(c.r[a2].w[0] + 5832u, 0u);
    g.write32(c.r[a1].w[0] + 5828u, 0u);
    g.cycles(23);
    { g.write8(c.r[v1].w[0] + 5824u, u8(0u)); co_await g.invoke(fn::video_mode_frames_per_second_00352790, 0x00135B5Cu); }
    c.r[v0].sd[0] = i32(f32(60.0f));
    fp1 = c.r[v0].w[0];
    fp1 = fp::ee::div(c.fcr31, fp1, c.f[0]);
    g.cycles(8);
    if (i64(delta) >= 0) {
        c.f[0] = u32(delta);
        g.cycles(3);
        c.f[0] = fp::cvt_s_w(c.f[0]);
    } else {
        li(c, v1, u32(delta) >> 1);
        c.r[v0].d[0] = delta & 1ull;
        c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
        c.f[0] = c.r[v1].w[0];
        c.f[0] = fp::cvt_s_w(c.f[0]);
        c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[0]);
        g.cycles(7);
    }
    c.f[12] = fp::ee::mul(c.fcr31, c.f[0], fp1);
    // MOD-HOOK: lo mas que avanza el mundo en una imagen, en sesentavos de segundo. El juego usa 4; con un equipo que no llega y hace menos imagenes, lo que
    // duran esos refrescos, para que no vaya mas lento (F-0290).
#ifndef call
    c.r[v0].sd[0] = i32(std::bit_cast<std::uint32_t>(ps2::pace::longest_step()));
#else
    c.r[v0].sd[0] = i32(f32(4.0f));  // lo que compara tools/re/override_check.cpp
#endif
    c.f[0] = c.r[v0].w[0];
    fpu_compare(c, fp::key(c.f[12]) <= fp::key(c.f[0]));
    g.cycles(7);
    if ((c.fcr31 & kFpuCondition) == 0) {
        c.f[12] = c.f[0];
        g.cycles(1);
    }
    c.r[a0].sd[0] = i32(0x00510000u);
    g.cycles(3);
    { li(c, a0, c.r[a0].w[0] + 5792u); co_await g.invoke(fn::time_scale_clock_tree_update_0013EFC0, 0x00135BD0u); }
    g.cycles(2);
    { co_await g.invoke(fn::maybe_task_get_current_global_pointer_00137920, 0x00135BD8u); }
    g.cycles(2);
    { c.r[a0].d[0] = c.r[v0].d[0]; co_await g.invoke(fn::task_list_count_and_advance_states_00137140, 0x00135BE0u); }
    li(c, v0, g.read32(c.r[gp].w[0] - gp_::puntero_juego));
    li(c, v0, g.read32(c.r[v0].w[0] + juego::tareas));
    li(c, a0, g.read32(c.r[v0].w[0]));
    g.cycles(5);
    { li(c, a1, 0u - 1u); co_await g.invoke(fn::pad_get_held_0013B1E0, 0x00135BF4u); }
    c.r[v0].d[0] = c.r[v0].d[0] & 65535ull;
    c.r[v0].d[0] = c.r[v0].d[0] & 61680ull;
    g.cycles(4);
    if (c.r[v0].d[0] == 0ull) {
        g.cycles(2);
        { co_await g.invoke(fn::random_next_mt19937_001AF5B0, 0x00135C0Cu); }
        g.cycles(2);
        { co_await g.invoke(fn::random_next_mt19937_001AF5B0, 0x00135C14u); }
    }
    c.r[v0].sd[0] = i32(0x00510000u);
    c.f[12] = g.read32(c.r[v0].w[0] + 5904u);  // dato paso_tiempo_combate
    g.cycles(4);
    { li(c, a0, g.read32(u32(objeto) + juego::reproductor_flujos)); co_await g.invoke(fn::voice_apply_all_001CE6E0, 0x00135C24u); }
    c.r[v1].d[0] = g.read16(c.r[gp].w[0] - 31996u);
    li(c, v1, c.r[v1].w[0] + 1u);
    g.write16(c.r[gp].w[0] - 31996u, u16(c.r[v1].w[0]));
    li(c, v1, g.read32(u32(objeto) + 36u));
    li(c, v1, c.r[v1].w[0] + 1u);
    g.write32(u32(objeto) + 36u, c.r[v1].w[0]);
    c.r[v1].d[0] = g.read8(u32(objeto) + juego::carga_en_curso);
    g.cycles(9);
    if (c.r[v1].d[0] != 0ull) {
        c.r[v1].sd[0] = i32(0x00520000u);
        g.cycles(1);
        bool repetir;
        do {
            // El contador lo cambia la interrupcion del refresco, que no llega antes de que el presupuesto quede negativo: las vueltas de
            // 7 ciclos que no lo dejan negativo se descuentan de una vez y se da solo la ultima, con los mismos ciclos (F-0196, F-0267).
            if (c.budget >= 7 && g.read32(c.r[v1].w[0] + 30688u) == lectura_inicial) c.budget %= 7;  // dato contador_vblank
            li(c, a0, g.read32(c.r[v1].w[0] + 30688u));  // dato contador_vblank
            li(c, a0, c.r[a0].w[0] - lectura_inicial);
            g.cycles(7);
            repetir = c.r[a0].d[0] == 0ull;
            if (repetir) { co_await g.loop(0x00135C4Cu); }
        } while (repetir);
    }
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// game_mode_debug_blank_0013A250: a0 = secuenciador (se guarda). Lee el 16 bits en secuenciador+0 (paso) y segun valga
// 0, 1 o 2 hace:
// paso 0: reserva 28 bytes con operator_new_00100590; si v0 no es 0 llama game_mode_debug_blank_construct_00138D10 (a0 = bloque, a1 =
// secuenciador); guarda el bloque en la palabra global en gp-29136, llama construct_array_and_task_00138BD0 con a1 = 8; reserva 68 bytes con
// operator_new_00100590 y si v0 no es 0 llama task_construct_00136ED0 (a1 = 1536) y escribe tres punteros en bloque+56,
// +20 y +36; llama game_mode_table_enable_entry_00138AB0 (a1 = 7, a2 = bloque de 68 bytes, a3 = 0x0040B860) y call_138900_001388D0 (a1 = 7); suma 1 al
// 16 bits en secuenciador+0.
// paso 1 (y paso 0 despues): llama get_byte_1_of_current_12_byte_entry_001388A0 con la palabra global; si v0 no es 0 suma 1 al 16 bits en
// secuenciador+0; si es 0 llama get_pads_00135C90 y pad_get_pressed_0013B180 (a1 = -1) y si el bit 13 del resultado no
// es 0 llama por tabla (palabra en (palabra global)+24, +8), escribe 6 en secuenciador+modo, 0 en la palabra global y 0
// en secuenciador+0 y llama clear_global_flag_bit_by_index_00139260 con a0 = 0 y a0 = 1.
// paso 2: llama get_byte_1_of_current_12_byte_entry_001388A0; si v0 es 0 resta 1 al 16 bits en secuenciador+0 y llama debug_blank_mode_empty_hook_00137A30 con a0 = a1 = a2 =
// 0. Retorna v0 como lo dejo la ultima llamada.
Task game_mode_debug_blank_0013A250(Guest &g) {
    Cpu &c = *g.c;
    li(c, v1, 2u);
    const std::uint64_t secuenciador = c.r[a0].d[0];
    const std::uint32_t secuenciador32 = u32(secuenciador);
    const std::uint32_t ranura_global = c.r[gp].w[0] - 29136u;
    const std::uint16_t paso = g.read16(c.r[a0].w[0]);
    c.r[a0].d[0] = paso;
    g.cycles(9);
    if (paso != 2) {
        li(c, v1, 1u);
        g.cycles(3);
        if (paso != 1) {
            g.cycles(2);
            if (paso != 0) {
                g.cycles(2);
                g.cycles(2);
                g.cycles(4);
                co_return c.r[v0].d[0];
            }
            g.cycles(2);
            li(c, a0, 28u);
            co_await g.invoke(fn::operator_new_00100590, 0x0013A298u);
            g.cycles(2);
            std::uint64_t bloque = c.r[v0].d[0];
            if (bloque != 0ull) {
                c.r[a0].d[0] = bloque;
                g.cycles(3);
                c.r[a1].d[0] = secuenciador;
                co_await g.invoke(fn::game_mode_debug_blank_construct_00138D10, 0x0013A2ACu);
            }
            c.r[a0].d[0] = bloque;
            li(c, a1, 8u);
            g.cycles(4);
            g.write32(ranura_global, u32(bloque));
            co_await g.invoke(fn::construct_array_and_task_00138BD0, 0x0013A2BCu);
            g.cycles(2);
            li(c, a0, 68u);
            co_await g.invoke(fn::operator_new_00100590, 0x0013A2C4u);
            g.cycles(2);
            bloque = c.r[v0].d[0];
            if (bloque != 0ull) {
                c.r[a0].d[0] = bloque;
                g.cycles(3);
                li(c, a1, 1536u);
                co_await g.invoke(fn::task_construct_00136ED0, 0x0013A35Cu);
                li(c, v0, 0x004BA600u);
                li(c, v1, 0x004BA608u);
                g.write32(u32(bloque) + 56u, c.r[v0].w[0]);
                g.write32(u32(bloque) + 20u, c.r[v1].w[0]);
                li(c, v0, dato::tv_tarea_derivada_4ba614);
                g.cycles(10);
                g.write32(u32(bloque) + 36u, c.r[v0].w[0]);
                co_await g.loop(0x0013A2CCu);
            }
            li(c, a0, g.read32(ranura_global));
            c.r[a2].d[0] = bloque;
            li(c, a1, 7u);
            g.cycles(6);
            li(c, a3, 0x0040B860u);
            co_await g.invoke(fn::game_mode_table_enable_entry_00138AB0, 0x0013A2E4u);
            li(c, a0, g.read32(ranura_global));
            g.cycles(3);
            li(c, a1, 7u);
            co_await g.invoke(fn::call_138900_001388D0, 0x0013A2F0u);
            c.r[v0].d[0] = g.read16(secuenciador32);
            li(c, v0, c.r[v0].w[0] + 1u);
            g.write16(secuenciador32, u16(c.r[v0].w[0]));
            g.cycles(3);
        }
        g.cycles(2);
        li(c, a0, g.read32(ranura_global));
        co_await g.invoke(fn::get_byte_1_of_current_12_byte_entry_001388A0, 0x0013A304u);
        g.cycles(2);
        if (c.r[v0].d[0] == 0ull) {
            g.cycles(2);
            co_await g.invoke(fn::get_pads_00135C90, 0x0013A38Cu);
            c.r[a0].d[0] = c.r[v0].d[0];
            g.cycles(3);
            li(c, a1, 0u - 1u);
            co_await g.invoke(fn::pad_get_pressed_0013B180, 0x0013A398u);
            c.r[v1].d[0] = c.r[v0].d[0] & 65535ull;
            c.r[v1].d[0] = c.r[v1].d[0] & 8192ull;
            g.cycles(4);
            if (c.r[v1].d[0] != 0ull) {
                li(c, a0, g.read32(ranura_global));
                g.cycles(3);
                if (c.r[a0].d[0] != 0ull) {
                    std::uint32_t destino = g.read32(c.r[a0].w[0] + 24u);
                    destino = g.read32(destino + 8u);
                    g.cycles(4);
                    li(c, a1, 1u);
                    co_await g.invoke(destino, 0x0013A3C4u);
                }
                li(c, v0, modo_juego::logos);
                c.r[a0].d[0] = 0ull;
                g.write32(secuenciador32 + secuenciador::modo, c.r[v0].w[0]);
                g.write32(ranura_global, 0u);
                g.cycles(6);
                g.write16(secuenciador32, u16(0u));
                co_await g.invoke(fn::clear_global_flag_bit_by_index_00139260, 0x0013A3DCu);
                g.cycles(2);
                li(c, a0, 1u);
                co_await g.invoke(fn::clear_global_flag_bit_by_index_00139260, 0x0013A3E4u);
                g.cycles(2);
                co_await g.loop(0x0013A348u);
                g.cycles(2);
            } else {
                g.cycles(1);
            }
            g.cycles(4);
            co_return c.r[v0].d[0];
        }
        c.r[v1].d[0] = g.read16(secuenciador32);
        li(c, v1, c.r[v1].w[0] + 1u);
        g.cycles(4);
        g.write16(secuenciador32, u16(c.r[v1].w[0]));
    } else {
        g.cycles(2);
        li(c, a0, g.read32(ranura_global));
        co_await g.invoke(fn::get_byte_1_of_current_12_byte_entry_001388A0, 0x0013A324u);
        g.cycles(2);
        if (c.r[v0].d[0] != 0ull) {
            g.cycles(1);
            g.cycles(4);
            co_return c.r[v0].d[0];
        }
        c.r[v0].d[0] = g.read16(secuenciador32);
        c.r[a0].d[0] = 0ull;
        c.r[a1].d[0] = 0ull;
        c.r[a2].d[0] = 0ull;
        li(c, v0, c.r[v0].w[0] - 1u);
        g.cycles(7);
        g.write16(secuenciador32, u16(c.r[v0].w[0]));
        co_await g.invoke(fn::debug_blank_mode_empty_hook_00137A30, 0x0013A348u);
    }
    g.cycles(2);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// exception_range_table_binary_search_00103DB0: a0 = valor (se guarda), a1 = estructura de salida. Escribe 0 en estructura+4 y +8 y llama
// exception_set_range_table_pointers_001040E0 (a0 = estructura, a1 = valor). Si v0 no es 0 hace una busqueda binaria entre la palabra en
// estructura+12 y la palabra en estructura+16 (entradas de 12 bytes; la cantidad sale de multiplicar por 0x2AAAAAAB)
// de la entrada con la palabra en entrada+0 <= V <= palabra en entrada+0 + (palabra en entrada+4 con el bit 0 en 0),
// donde V es el valor con el bit 0 en 0 (extendido con signo desde 32 bits); el acumulado usa V menos la palabra en
// entrada+0. Si la encuentra: si el bit 0 de la palabra en entrada+4 no es 0 escribe entrada+8 en estructura+4, si es
// 0 escribe la palabra en entrada+8; escribe la palabra en entrada+0 en estructura+0 y llama exception_skip_entry_uleb_values_00104080 (a0 =
// palabra en estructura+4). Luego repite exception_decode_packed_unsigned_int_00102860 (sp+76, sp+72, sp+68) acumulando hasta pasar el valor; al final
// escribe en estructura+8 la palabra en estructura+4 mas la palabra en sp+68. Retorna v0 como lo dejo la ultima
// llamada.
Task exception_range_table_binary_search_00103DB0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t estructura = c.r[a1].d[0];
    const std::uint32_t estructura32 = u32(estructura);
    g.write32(c.r[a1].w[0] + 4u, 0u);
    std::uint64_t s0_valor = c.r[a0].d[0];
    g.write32(c.r[a1].w[0] + 8u, 0u);
    c.r[a0].d[0] = estructura;
    g.cycles(12);
    c.r[a1].d[0] = s0_valor;
    co_await g.invoke(fn::exception_set_range_table_pointers_001040E0, 0x00103DE0u);
    g.cycles(2);
    if (c.r[v0].d[0] != 0ull) {
        li(c, t0, g.read32(estructura32 + 12u));
        c.r[v1].d[0] = s0_valor << 32;
        li(c, a2, g.read32(estructura32 + 16u));
        c.r[a1].sd[0] = i32(0x2AAA0000u);
        c.r[v1].d[0] = u64(c.r[v1].sd[0] >> 32);
        li(c, a0, 0u - 2u);
        g.cycles(6);
        c.r[v1].d[0] = c.r[v1].d[0] & c.r[a0].d[0];
        c.r[a1].d[0] = c.r[a1].d[0] | 43691ull;
        c.r[v1].d[0] = c.r[v1].d[0] << 32;
        c.r[t2].d[0] = 0ull;
        c.r[v1].d[0] = u64(c.r[v1].sd[0] >> 32);
        li(c, a2, c.r[a2].w[0] - c.r[t0].w[0]);
        mmi::mult(c, 0, c.r[a1].w[0], c.r[a2].w[0]);
        li(c, a2, c.r[a2].w[0] >> 31);
        c.r[a1].d[0] = c.hi.d[0];
        li(c, a1, u32(i32(c.r[a1].w[0]) >> 1));
        li(c, a1, c.r[a1].w[0] + c.r[a2].w[0]);
        li(c, t1, c.r[a1].w[0] - 1u);
        g.cycles(16);
        bool encontrado = false;
        if (c.r[t1].sd[0] >= 0ll) {
            bool repetir;
            do {
                li(c, a1, c.r[t2].w[0] + c.r[t1].w[0]);
                li(c, a3, u32(i32(c.r[a1].w[0]) >> 1));
                li(c, a1, c.r[a3].w[0] << 1);
                li(c, a1, c.r[a1].w[0] + c.r[a3].w[0]);
                li(c, a1, c.r[a1].w[0] << 2);
                li(c, t3, c.r[t0].w[0] + c.r[a1].w[0]);
                li(c, a2, g.read32(c.r[t3].w[0]));
                c.r[a1].d[0] = c.r[v1].d[0] < c.r[a2].d[0] ? 1ull : 0ull;
                g.cycles(10);
                if (c.r[a1].d[0] != 0ull) {
                    g.cycles(2);
                    li(c, t1, c.r[a3].w[0] - 1u);
                    co_await g.loop(0x00103E88u);
                } else {
                    li(c, a1, g.read32(c.r[t3].w[0] + 4u));
                    c.r[a1].d[0] = c.r[a1].d[0] & c.r[a0].d[0];
                    li(c, a1, c.r[a2].w[0] + c.r[a1].w[0]);
                    const bool fuera = c.r[a1].d[0] < c.r[v1].d[0];
                    g.cycles(6);
                    if (!fuera) {
                        encontrado = true;
                        break;
                    }
                    li(c, t2, c.r[a3].w[0] + 1u);
                    g.cycles(2);
                }
                g.cycles(3);
                repetir = !(c.r[t1].sd[0] < c.r[t2].sd[0]);
                if (repetir) { co_await g.loop(0x00103E40u); }
            } while (repetir);
            if (!encontrado) { g.cycles(1); }
        }
        if (encontrado) {
            g.cycles(2);
            co_await g.loop(0x00103E9Cu);
        } else {
            c.r[t3].d[0] = 0ull;
            g.cycles(1);
        }
        g.cycles(2);
        if (c.r[t3].d[0] == 0ull) {
            g.cycles(6);
            co_return c.r[v0].d[0];
        }
        li(c, v0, g.read32(c.r[t3].w[0] + 4u));
        c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
        g.cycles(4);
        if (c.r[v0].d[0] != 0ull) {
            li(c, v0, c.r[t3].w[0] + 8u);
            g.cycles(3);
            g.write32(estructura32 + 4u, c.r[v0].w[0]);
        } else {
            li(c, v0, g.read32(c.r[t3].w[0] + 8u));
            g.write32(estructura32 + 4u, c.r[v0].w[0]);
            g.cycles(2);
        }
        li(c, v0, g.read32(c.r[t3].w[0]));
        g.write32(estructura32, c.r[v0].w[0]);
        li(c, v0, g.read32(c.r[t3].w[0]));
        li(c, a0, g.read32(estructura32 + 4u));
        g.cycles(6);
        s0_valor = word(c.r[v1].w[0] - c.r[v0].w[0]);
        co_await g.invoke(fn::exception_skip_entry_uleb_values_00104080, 0x00103EE0u);
        c.r[a0].d[0] = c.r[v0].d[0];
        std::uint64_t s2_acumulado = 0ull;
        g.cycles(2);
        bool seguir;
        do {
            g.cycles(2);
            li(c, a1, c.r[sp].w[0] + 76u);
            co_await g.invoke(fn::exception_decode_packed_unsigned_int_00102860, 0x00103EF0u);
            li(c, v1, g.read32(c.r[sp].w[0] + 76u));
            g.cycles(3);
            const bool sin_dato = c.r[v1].d[0] == 0ull;
            c.r[a0].d[0] = c.r[v0].d[0];
            if (sin_dato) {
                g.cycles(6);
                co_return c.r[v0].d[0];
            }
            g.cycles(2);
            li(c, a1, c.r[sp].w[0] + 72u);
            co_await g.invoke(fn::exception_decode_packed_unsigned_int_00102860, 0x00103F04u);
            c.r[a0].d[0] = c.r[v0].d[0];
            g.cycles(3);
            li(c, a1, c.r[sp].w[0] + 68u);
            co_await g.invoke(fn::exception_decode_packed_unsigned_int_00102860, 0x00103F10u);
            li(c, v1, g.read32(c.r[sp].w[0] + 76u));
            li(c, a1, u32(s2_acumulado) + c.r[v1].w[0]);
            c.r[v1].d[0] = s0_valor < c.r[a1].d[0] ? 1ull : 0ull;
            g.cycles(5);
            const bool pasado = c.r[v1].d[0] != 0ull;
            c.r[a0].d[0] = c.r[v0].d[0];
            if (pasado) {
                g.cycles(6);
                co_return c.r[v0].d[0];
            }
            li(c, v1, g.read32(c.r[sp].w[0] + 72u));
            s2_acumulado = word(c.r[a1].w[0] + c.r[v1].w[0]);
            g.cycles(5);
            seguir = s2_acumulado < s0_valor;
            if (seguir) { co_await g.loop(0x00103EE8u); }
        } while (seguir);
        li(c, a0, g.read32(estructura32 + 4u));
        li(c, v1, g.read32(c.r[sp].w[0] + 68u));
        li(c, v1, c.r[a0].w[0] + c.r[v1].w[0]);
        g.cycles(5);
        g.write32(estructura32 + 8u, c.r[v1].w[0]);
        g.cycles(6);
        co_return c.r[v0].d[0];
    }
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// camera_debug_update_from_pad_input_00137F30: a0 = objeto. Llama get_pads_00135C90 y pad_get_held_0013B1E0 (guarda su valor en 16 bits), luego
// get_pads_00135C90 con camera_get_slot_float_196_or_sum_0013AE40, camera_get_slot_float_200_or_sum_0013ADE0, camera_get_slot_float_204_or_sum_0013AD80 y camera_get_slot_float_208_or_sum_0013AD20 (a1 = -1), mat4_set_identity_cached_00137DB0,
// mat4_pre_rotate_a_00137D00, mat4_copy_00137CA0 y vec4_transform_mat4_003239D0. Suma a las palabras en objeto+80, +84 y +88 y llama por la tabla
// de la palabra en objeto+100 (offsets 8 y 12, a0 = objeto+96) y por la de objeto+108 (offsets 8 y 12, a0 =
// objeto+104). Entre llamadas usa forward_to_fmodf_0011D2A0 con los valores 0x40490FDB, 0xC0490FDB y 0x40C90FDB; las ramas
// dependen de los bits 1024 y 2048 de los 16 bits guardados. Retorna el v0 de la ultima llamada.
Task camera_debug_update_from_pad_input_00137F30(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t metodo = c.r[t9].w[0];
    std::uint32_t fp1 = c.f[1];
    std::uint32_t fp2 = c.f[2];
    std::uint32_t fp3 = c.f[3];
    std::uint32_t fp4 = c.f[4];
    std::uint64_t palabra_16 = c.r[s0].d[0];
    std::uint64_t objeto = c.r[s1].d[0];
    std::uint32_t fp20 = c.f[20];
    std::uint32_t fp21 = c.f[21];
    std::uint32_t fp22 = c.f[22];
    std::uint32_t fp23 = c.f[23];
    std::uint32_t fp24 = c.f[24];
    std::uint32_t fp25 = c.f[25];
    c.r[v0].sd[0] = i32(0x00510000u);
    c.r[v1].sd[0] = i32(0x3D750000u);
    objeto = c.r[a0].d[0];
    fp2 = g.read32(c.r[v0].w[0] + 5816u);
    c.r[v0].d[0] = c.r[v1].d[0] | 49807ull;  // = 0.06f
    fp1 = c.r[v0].w[0];
    c.r[v0].sd[0] = i32(f32(3.0f));
    c.f[0] = c.r[v0].w[0];
    fp23 = fp::ee::mul(c.fcr31, fp1, fp2);
    g.cycles(22);
    fp22 = fp::ee::mul(c.fcr31, c.f[0], fp2);
    co_await g.invoke(fn::get_pads_00135C90, 0x00137F88u);
    c.r[a0].d[0] = c.r[v0].d[0];
    g.cycles(3);
    li(c, a1, 0u - 1u);
    co_await g.invoke(fn::pad_get_held_0013B1E0, 0x00137F94u);
    g.cycles(2);
    palabra_16 = c.r[v0].d[0] & 65535ull;
    co_await g.invoke(fn::get_pads_00135C90, 0x00137F9Cu);
    c.r[a0].d[0] = c.r[v0].d[0];
    g.cycles(3);
    li(c, a1, 0u - 1u);
    co_await g.invoke(fn::camera_get_slot_float_196_or_sum_0013AE40, 0x00137FA8u);
    g.cycles(2);
    fp25 = c.f[0];
    co_await g.invoke(fn::get_pads_00135C90, 0x00137FB0u);
    c.r[a0].d[0] = c.r[v0].d[0];
    g.cycles(3);
    li(c, a1, 0u - 1u);
    co_await g.invoke(fn::camera_get_slot_float_200_or_sum_0013ADE0, 0x00137FBCu);
    g.cycles(2);
    fp24 = c.f[0];
    co_await g.invoke(fn::get_pads_00135C90, 0x00137FC4u);
    c.r[a0].d[0] = c.r[v0].d[0];
    g.cycles(3);
    li(c, a1, 0u - 1u);
    co_await g.invoke(fn::camera_get_slot_float_204_or_sum_0013AD80, 0x00137FD0u);
    g.cycles(2);
    fp21 = c.f[0];
    co_await g.invoke(fn::get_pads_00135C90, 0x00137FD8u);
    c.r[a0].d[0] = c.r[v0].d[0];
    g.cycles(3);
    li(c, a1, 0u - 1u);
    co_await g.invoke(fn::camera_get_slot_float_208_or_sum_0013AD20, 0x00137FE4u);
    fp20 = c.f[0];
    g.cycles(3);
    li(c, a0, c.r[sp].w[0] + 80u);
    co_await g.invoke(fn::mat4_set_identity_cached_00137DB0, 0x00137FF0u);
    li(c, a0, c.r[sp].w[0] + 80u);
    g.cycles(3);
    li(c, a1, u32(objeto) + 96u);
    co_await g.invoke(fn::mat4_pre_rotate_a_00137D00, 0x00137FFCu);
    c.r[a1].d[0] = c.r[v0].d[0];
    g.cycles(1);
    g.cycles(2);
    li(c, a0, c.r[sp].w[0] + 144u);
    co_await g.invoke(fn::mat4_copy_00137CA0, 0x00138008u);
    c.f[0] = fp::ee::mul(c.fcr31, fp25, fp22);
    li(c, a0, c.r[sp].w[0] + 224u);
    li(c, a1, c.r[sp].w[0] + 208u);
    li(c, a2, c.r[sp].w[0] + 144u);
    g.write32(c.r[sp].w[0] + 212u, 0u);
    g.write32(c.r[sp].w[0] + 220u, 0u);
    g.write32(c.r[sp].w[0] + 208u, c.f[0]);
    c.f[0] = fp24 ^ fp::kSign;
    c.f[0] = fp::ee::mul(c.fcr31, c.f[0], fp22);
    g.cycles(11);
    g.write32(c.r[sp].w[0] + 216u, c.f[0]);
    co_await g.invoke(fn::vec4_transform_mat4_003239D0, 0x00138034u);
    c.r[v0].sd[0] = i32(f32(1.0f));
    g.write32(c.r[sp].w[0] + 240u, 0u);
    g.write32(c.r[sp].w[0] + 252u, c.r[v0].w[0]);
    fp3 = g.read32(u32(objeto) + 80u);
    ld128(align16(c.r[sp].w[0] + 224u), c.r[v0]);
    fp4 = 0u;
    g.write32(c.r[sp].w[0] + 244u, 0u);
    g.write32(c.r[sp].w[0] + 248u, 0u);
    st128(align16(c.r[sp].w[0] + 240u), c.r[v0]);
    fp2 = g.read32(c.r[sp].w[0] + 240u);
    fp1 = g.read32(c.r[sp].w[0] + 244u);
    c.f[0] = g.read32(c.r[sp].w[0] + 248u);
    fp2 = fp::ee::add(c.fcr31, fp3, fp2);
    g.write32(u32(objeto) + 80u, fp2);
    fp2 = g.read32(u32(objeto) + 84u);
    fp1 = fp::ee::add(c.fcr31, fp2, fp1);
    g.write32(u32(objeto) + 84u, fp1);
    fp1 = g.read32(u32(objeto) + 88u);
    c.f[0] = fp::ee::add(c.fcr31, fp1, c.f[0]);
    g.write32(u32(objeto) + 88u, c.f[0]);
    c.f[0] = g.read32(u32(objeto) + 84u);
    c.facc = fp::ee::add(c.fcr31, fp4, c.f[0]);
    c.f[0] = fp::ee::madd(c.fcr31, c.facc, fp20, fp22);
    g.write32(u32(objeto) + 84u, c.f[0]);
    metodo = g.read32(u32(objeto) + 100u);
    metodo = g.read32(metodo + 8u);
    g.cycles(28);
    li(c, a0, u32(objeto) + 96u); co_await g.invoke(metodo, 0x001380A4u);
    fp1 = 0u;
    c.r[v0].d[0] = word(0x40490FDBu);
    c.facc = fp::ee::add(c.fcr31, fp1, c.f[0]);
    fp1 = c.r[v0].w[0];
    c.f[12] = fp::ee::madd(c.fcr31, c.facc, fp21, fp23);
    fpu_compare(c, fp::key(c.f[12]) <= fp::key(fp1));
    g.cycles(9);
    if (!(c.fcr31 & kFpuCondition)) {
        c.r[v0].d[0] = word(0x40C90FDBu);
        c.f[13] = c.r[v0].w[0];
        g.cycles(5);
        c.f[12] = fp::ee::add(c.fcr31, fp1, c.f[12]);
        co_await g.invoke(fn::forward_to_fmodf_0011D2A0, 0x00138274u);
        c.r[v0].d[0] = word(0x40490FDBu);
        fp1 = c.r[v0].w[0];
        g.cycles(5);
        c.f[12] = fp::ee::sub(c.fcr31, c.f[0], fp1);
        co_await g.loop(0x001380E4u);
    } else {
        c.r[v0].d[0] = word(0xC0490FDBu);
        c.f[0] = c.r[v0].w[0];
        fpu_compare(c, fp::key(c.f[12]) < fp::key(c.f[0]));
        g.cycles(7);
        if ((c.fcr31 & kFpuCondition) != 0) {
            c.r[v0].d[0] = word(0x40C90FDBu);
            c.f[13] = c.r[v0].w[0];
            g.cycles(5);
            c.f[12] = fp::ee::sub(c.fcr31, c.f[12], fp1);
            co_await g.invoke(fn::forward_to_fmodf_0011D2A0, 0x0013829Cu);
            c.r[v0].d[0] = word(0x40490FDBu);
            fp1 = c.r[v0].w[0];
            g.cycles(5);
            c.f[12] = fp::ee::add(c.fcr31, fp1, c.f[0]);
            co_await g.loop(0x001380E4u);
        }
    }
    metodo = g.read32(u32(objeto) + 100u);
    metodo = g.read32(metodo + 12u);
    g.cycles(4);
    li(c, a0, u32(objeto) + 96u); co_await g.invoke(metodo, 0x001380F4u);
    palabra_16 = palabra_16 & 65535ull;
    c.r[v0].d[0] = palabra_16 & 1024ull;
    g.cycles(4);
    const bool bits_1024 = c.r[v0].d[0] != 0ull;
    if (bits_1024) {
        metodo = g.read32(u32(objeto) + 108u);
        metodo = g.read32(metodo + 8u);
        g.cycles(4);
        li(c, a0, u32(objeto) + 104u); co_await g.invoke(metodo, 0x001382C0u);
        c.r[v0].d[0] = word(0x40490FDBu);
        c.f[12] = fp::ee::add(c.fcr31, fp23, c.f[0]);
        fp1 = c.r[v0].w[0];
        fpu_compare(c, fp::key(c.f[12]) <= fp::key(fp1));
        g.cycles(8);
        if (!(c.fcr31 & kFpuCondition)) {
            c.r[v0].d[0] = word(0x40C90FDBu);
            c.f[13] = c.r[v0].w[0];
            g.cycles(5);
            c.f[12] = fp::ee::add(c.fcr31, fp1, c.f[12]);
            co_await g.invoke(fn::forward_to_fmodf_0011D2A0, 0x00138328u);
            c.r[v0].d[0] = word(0x40490FDBu);
            fp1 = c.r[v0].w[0];
            g.cycles(5);
            c.f[12] = fp::ee::sub(c.fcr31, c.f[0], fp1);
            co_await g.loop(0x001382FCu);
        } else {
            c.r[v0].d[0] = word(0xC0490FDBu);
            c.f[0] = c.r[v0].w[0];
            fpu_compare(c, fp::key(c.f[12]) < fp::key(c.f[0]));
            g.cycles(7);
            if ((c.fcr31 & kFpuCondition) != 0) {
                c.r[v0].d[0] = word(0x40C90FDBu);
                c.f[13] = c.r[v0].w[0];
                g.cycles(5);
                c.f[12] = fp::ee::sub(c.fcr31, c.f[12], fp1);
                co_await g.invoke(fn::forward_to_fmodf_0011D2A0, 0x00138350u);
                c.r[v0].d[0] = word(0x40490FDBu);
                fp1 = c.r[v0].w[0];
                g.cycles(5);
                c.f[12] = fp::ee::add(c.fcr31, fp1, c.f[0]);
                co_await g.loop(0x001382FCu);
            }
        }
        metodo = g.read32(u32(objeto) + 108u);
        metodo = g.read32(metodo + 12u);
        g.cycles(4);
        li(c, a0, u32(objeto) + 104u); co_await g.invoke(metodo, 0x0013830Cu);
        g.cycles(2);
        c.r[v0].d[0] = palabra_16 & 2048ull;
        co_await g.loop(0x00138108u);
    } else {
        c.r[v0].d[0] = palabra_16 & 2048ull;
        g.cycles(1);
    }
    g.cycles(2);
    if (c.r[v0].d[0] != 0ull) {
        metodo = g.read32(u32(objeto) + 108u);
        metodo = g.read32(metodo + 8u);
        g.cycles(4);
        li(c, a0, u32(objeto) + 104u); co_await g.invoke(metodo, 0x00138374u);
        c.r[v0].d[0] = word(0x40490FDBu);
        c.f[12] = fp::ee::sub(c.fcr31, c.f[0], fp23);
        fp1 = c.r[v0].w[0];
        fpu_compare(c, fp::key(c.f[12]) <= fp::key(fp1));
        g.cycles(8);
        if (!(c.fcr31 & kFpuCondition)) {
            c.r[v0].d[0] = word(0x40C90FDBu);
            c.f[13] = c.r[v0].w[0];
            g.cycles(5);
            c.f[12] = fp::ee::add(c.fcr31, fp1, c.f[12]);
            co_await g.invoke(fn::forward_to_fmodf_0011D2A0, 0x001383DCu);
            c.r[v0].d[0] = word(0x40490FDBu);
            fp1 = c.r[v0].w[0];
            g.cycles(5);
            c.f[12] = fp::ee::sub(c.fcr31, c.f[0], fp1);
            co_await g.loop(0x001383B0u);
        } else {
            c.r[v0].d[0] = word(0xC0490FDBu);
            c.f[0] = c.r[v0].w[0];
            fpu_compare(c, fp::key(c.f[12]) < fp::key(c.f[0]));
            g.cycles(7);
            if ((c.fcr31 & kFpuCondition) != 0) {
                c.r[v0].d[0] = word(0x40C90FDBu);
                c.f[13] = c.r[v0].w[0];
                g.cycles(5);
                c.f[12] = fp::ee::sub(c.fcr31, c.f[12], fp1);
                co_await g.invoke(fn::forward_to_fmodf_0011D2A0, 0x00138404u);
                c.r[v0].d[0] = word(0x40490FDBu);
                fp1 = c.r[v0].w[0];
                g.cycles(5);
                c.f[12] = fp::ee::add(c.fcr31, fp1, c.f[0]);
                co_await g.loop(0x001383B0u);
            }
        }
        metodo = g.read32(u32(objeto) + 108u);
        metodo = g.read32(metodo + 12u);
        g.cycles(4);
        li(c, a0, u32(objeto) + 104u); co_await g.invoke(metodo, 0x001383C0u);
        g.cycles(2);
        fp20 = g.read32(c.r[gp].w[0] - 32752u);
        co_await g.loop(0x00138114u);
    } else {
        fp20 = g.read32(c.r[gp].w[0] - 32752u);
        g.cycles(1);
    }
    c.r[v0].d[0] = word(0x40490FDBu);
    fp1 = c.r[v0].w[0];
    fpu_compare(c, fp::key(fp20) <= fp::key(fp1));
    g.cycles(7);
    if (!(c.fcr31 & kFpuCondition)) {
        c.r[v0].d[0] = word(0x40C90FDBu);
        c.f[13] = c.r[v0].w[0];
        g.cycles(5);
        c.f[12] = fp::ee::add(c.fcr31, fp1, fp20);
        co_await g.invoke(fn::forward_to_fmodf_0011D2A0, 0x0013842Cu);
        c.r[v0].d[0] = word(0x40490FDBu);
        fp1 = c.r[v0].w[0];
        g.cycles(5);
        fp20 = fp::ee::sub(c.fcr31, c.f[0], fp1);
        co_await g.loop(0x0013814Cu);
    } else {
        c.r[v0].d[0] = word(0xC0490FDBu);
        c.f[0] = c.r[v0].w[0];
        fpu_compare(c, fp::key(fp20) < fp::key(c.f[0]));
        g.cycles(7);
        if ((c.fcr31 & kFpuCondition) != 0) {
            c.r[v0].d[0] = word(0x40C90FDBu);
            c.f[13] = c.r[v0].w[0];
            g.cycles(5);
            c.f[12] = fp::ee::sub(c.fcr31, fp20, fp1);
            co_await g.invoke(fn::forward_to_fmodf_0011D2A0, 0x00138454u);
            c.r[v0].d[0] = word(0x40490FDBu);
            fp1 = c.r[v0].w[0];
            g.cycles(5);
            fp20 = fp::ee::add(c.fcr31, fp1, c.f[0]);
            co_await g.loop(0x0013814Cu);
        }
    }
    metodo = g.read32(u32(objeto) + 108u);
    metodo = g.read32(metodo + 8u);
    g.cycles(4);
    li(c, a0, u32(objeto) + 104u); co_await g.invoke(metodo, 0x0013815Cu);
    fpu_compare(c, fp::key(c.f[0]) < fp::key(fp20));
    g.cycles(3);
    if (!(!(c.fcr31 & kFpuCondition))) {
        c.f[12] = g.read32(c.r[gp].w[0] - 32748u);
        c.r[v0].d[0] = word(0x40490FDBu);
        fp1 = c.r[v0].w[0];
        fpu_compare(c, fp::key(c.f[12]) <= fp::key(fp1));
        g.cycles(8);
        if (!(c.fcr31 & kFpuCondition)) {
            c.r[v0].d[0] = word(0x40C90FDBu);
            c.f[13] = c.r[v0].w[0];
            g.cycles(5);
            c.f[12] = fp::ee::add(c.fcr31, fp1, c.f[12]);
            co_await g.invoke(fn::forward_to_fmodf_0011D2A0, 0x0013847Cu);
            c.r[v0].d[0] = word(0x40490FDBu);
            fp1 = c.r[v0].w[0];
            g.cycles(5);
            c.f[12] = fp::ee::sub(c.fcr31, c.f[0], fp1);
            co_await g.loop(0x001381A4u);
        } else {
            c.r[v0].d[0] = word(0xC0490FDBu);
            c.f[0] = c.r[v0].w[0];
            fpu_compare(c, fp::key(c.f[12]) < fp::key(c.f[0]));
            g.cycles(7);
            if ((c.fcr31 & kFpuCondition) != 0) {
                c.r[v0].d[0] = word(0x40C90FDBu);
                c.f[13] = c.r[v0].w[0];
                g.cycles(5);
                c.f[12] = fp::ee::sub(c.fcr31, c.f[12], fp1);
                co_await g.invoke(fn::forward_to_fmodf_0011D2A0, 0x001384A4u);
                c.r[v0].d[0] = word(0x40490FDBu);
                fp1 = c.r[v0].w[0];
                g.cycles(5);
                c.f[12] = fp::ee::add(c.fcr31, fp1, c.f[0]);
                co_await g.loop(0x001381A4u);
            }
        }
        metodo = g.read32(u32(objeto) + 108u);
        metodo = g.read32(metodo + 12u);
        g.cycles(4);
        li(c, a0, u32(objeto) + 104u); co_await g.invoke(metodo, 0x001381B4u);
    }
    fp20 = g.read32(c.r[gp].w[0] - 32744u);
    c.r[v0].d[0] = word(0x40490FDBu);
    fp1 = c.r[v0].w[0];
    fpu_compare(c, fp::key(fp20) <= fp::key(fp1));
    g.cycles(8);
    if (!(c.fcr31 & kFpuCondition)) {
        c.r[v0].d[0] = word(0x40C90FDBu);
        c.f[13] = c.r[v0].w[0];
        g.cycles(5);
        c.f[12] = fp::ee::add(c.fcr31, fp1, fp20);
        co_await g.invoke(fn::forward_to_fmodf_0011D2A0, 0x001384CCu);
        c.r[v0].d[0] = word(0x40490FDBu);
        fp1 = c.r[v0].w[0];
        g.cycles(5);
        fp20 = fp::ee::sub(c.fcr31, c.f[0], fp1);
        co_await g.loop(0x001381F0u);
    } else {
        c.r[v0].d[0] = word(0xC0490FDBu);
        c.f[0] = c.r[v0].w[0];
        fpu_compare(c, fp::key(fp20) < fp::key(c.f[0]));
        g.cycles(7);
        if ((c.fcr31 & kFpuCondition) != 0) {
            c.r[v0].d[0] = word(0x40C90FDBu);
            c.f[13] = c.r[v0].w[0];
            g.cycles(5);
            c.f[12] = fp::ee::sub(c.fcr31, fp20, fp1);
            co_await g.invoke(fn::forward_to_fmodf_0011D2A0, 0x001384F4u);
            c.r[v0].d[0] = word(0x40490FDBu);
            fp1 = c.r[v0].w[0];
            g.cycles(5);
            fp20 = fp::ee::add(c.fcr31, fp1, c.f[0]);
            co_await g.loop(0x001381F0u);
        }
    }
    metodo = g.read32(u32(objeto) + 108u);
    metodo = g.read32(metodo + 8u);
    g.cycles(4);
    li(c, a0, u32(objeto) + 104u); co_await g.invoke(metodo, 0x00138200u);
    fpu_compare(c, fp::key(c.f[0]) <= fp::key(fp20));
    g.cycles(3);
    if ((c.fcr31 & kFpuCondition) != 0) {
        g.cycles(1);
        g.cycles(10);
        co_return c.r[v0].d[0];
    }
    c.f[12] = g.read32(c.r[gp].w[0] - 32740u);
    c.r[v0].d[0] = word(0x40490FDBu);
    fp1 = c.r[v0].w[0];
    fpu_compare(c, fp::key(c.f[12]) <= fp::key(fp1));
    g.cycles(8);
    if (!(c.fcr31 & kFpuCondition)) {
        c.r[v0].d[0] = word(0x40C90FDBu);
        c.f[13] = c.r[v0].w[0];
        g.cycles(5);
        c.f[12] = fp::ee::add(c.fcr31, fp1, c.f[12]);
        co_await g.invoke(fn::forward_to_fmodf_0011D2A0, 0x0013851Cu);
        c.r[v0].d[0] = word(0x40490FDBu);
        fp1 = c.r[v0].w[0];
        g.cycles(5);
        c.f[12] = fp::ee::sub(c.fcr31, c.f[0], fp1);
        co_await g.loop(0x00138248u);
    } else {
        c.r[v0].d[0] = word(0xC0490FDBu);
        c.f[0] = c.r[v0].w[0];
        fpu_compare(c, fp::key(c.f[12]) < fp::key(c.f[0]));
        g.cycles(7);
        if ((c.fcr31 & kFpuCondition) != 0) {
            c.r[v0].d[0] = word(0x40C90FDBu);
            c.f[13] = c.r[v0].w[0];
            g.cycles(5);
            c.f[12] = fp::ee::sub(c.fcr31, c.f[12], fp1);
            co_await g.invoke(fn::forward_to_fmodf_0011D2A0, 0x00138544u);
            c.r[v0].d[0] = word(0x40490FDBu);
            fp1 = c.r[v0].w[0];
            g.cycles(5);
            c.f[12] = fp::ee::add(c.fcr31, fp1, c.f[0]);
            co_await g.loop(0x00138248u);
        }
    }
    metodo = g.read32(u32(objeto) + 108u);
    metodo = g.read32(metodo + 12u);
    g.cycles(4);
    li(c, a0, u32(objeto) + 104u); co_await g.invoke(metodo, 0x00138258u);
    g.cycles(2);
    g.cycles(10);
    co_return c.r[v0].d[0];
}

}  // namespace
