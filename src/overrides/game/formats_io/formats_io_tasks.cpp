// formats_io (archivos AFS, TIM2, LZSS y pedidos de lectura): funciones limpias que llaman a otras del juego (corrutinas con Guest, como las de
// core_engine_tasks.cpp). Lo incluye overrides.cpp; el despacho (start con el marco del original), is_clean y los
// retornos en kCleanReturns estan alla. Registros: v0, v1 y f0 quedan como en el original. Los argumentos que el
// original pone antes de llamar se ponen igual; los que no toca quedan como los dejo la llamada anterior (o quien
// llamo). Los destinos sin nombre van por su direccion.
// l59-l74 (2026-12-15, pc2).

namespace {

// FUN_001566A0: llama a FUN_0014F6B0 con los registros como llegaron; devuelve lo que devuelve esa llamada.
Task forward_001566A0(Guest &g) {
    Cpu &c = *g.c;
    g.cycles(4);
    co_await g.invoke(0x0014F6B0u, 0x001566B0u);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_001566C0: llama a FUN_0014F760 con a2 = 0 y el resto de los registros como llegaron.
Task forward_a2_zero_001566C0(Guest &g) {
    Cpu &c = *g.c;
    g.cycles(4);
    c.r[a2].d[0] = 0ull;
    co_await g.invoke(0x0014F760u, 0x001566D0u);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_0025CDE0: llama a FUN_0014F5C0 con los registros como llegaron; devuelve lo que devuelve esa llamada.
Task forward_0025CDE0(Guest &g) {
    Cpu &c = *g.c;
    g.cycles(4);
    co_await g.invoke(0x0014F5C0u, 0x0025CDF0u);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_00274D60: guarda a1 en *a0 y llama a tim2_check_header_00274C80 con ese mismo valor (*a0) en a0.
Task store_then_check_tim2_00274D60(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = static_cast<std::uint32_t>(g.arg(0));
    g.write32(object, static_cast<std::uint32_t>(g.arg(1)));
    g.cycles(5);
    co_await g.invoke(0x00274C80u, 0x00274D74u, g.read32(object));
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_00154110: pone en cero +20, +28 (palabras) y +32 (media palabra) y sigue en FUN_00154CA0 con el mismo a0.
Task clear_fields_then_154ca0_154110(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = static_cast<std::uint32_t>(g.arg(0));
    g.write32(object + 20u, 0u);
    g.write32(object + 28u, 0u);
    g.cycles(6);
    g.write16(object + 32u, 0u);
    co_await g.invoke(0x00154CA0u, 0x00154128u);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// afs_close_001546C0: llama a FUN_00314260 con el archivo global (gp - 29112) y a1 = 1; despues borra el global.
Task afs_close_001546C0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t slot = c.r[gp].w[0] - 29112u;
    g.cycles(5);
    co_await g.invoke(0x00314260u, 0x001546D4u, g.read32(slot), 1u);
    g.write32(slot, 0u);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_001557C0 y FUN_00155F00: a1 = la media palabra de la tabla en a0 + base (indice a1 & 0xFFFF) y llama a
// FUN_0014F060; v0 queda con la direccion de la entrada.
Task forward_entry16_1557c0(Guest &g, std::uint32_t base, std::uint32_t back) {
    Cpu &c = *g.c;
    const std::uint32_t entry = ((static_cast<std::uint32_t>(g.arg(1)) & 0xFFFFu) << 1) + static_cast<std::uint32_t>(g.arg(0));
    li(c, v0, entry);
    g.cycles(7);
    c.r[a1].d[0] = g.read16(entry + base);
    co_await g.invoke(0x0014F060u, back);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

Task forward_entry1602_001557C0(Guest &g) { return forward_entry16_1557c0(g, 1602u, 0x001557DCu); }

Task forward_entry1582_155f00(Guest &g) { return forward_entry16_1557c0(g, 1582u, 0x00155F1Cu); }

// FUN_001540E0: compara a0 con la cadena de 0x0040D738 (a2 = 3, FUN_00127840); devuelve 1 si son iguales.
Task matches_prefix_40d738_1540e0(Guest &g) {
    Cpu &c = *g.c;
    g.cycles(6);
    co_await g.invoke(0x00127840u, 0x001540F8u, g.arg(0), 0x0040D738u, 3u);
    c.r[v0].d[0] = c.r[v0].d[0] == 0ull ? 1ull : 0ull;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_00154CA0: llama al metodo +28 de la tabla del objeto en +16 (con a0 como llego) y despues pone +8 en cero.
Task call_method28_clear8_154ca0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = static_cast<std::uint32_t>(g.arg(0));
    const std::uint32_t target = g.read32(g.read32(object + 16u) + 28u);
    g.cycles(7);
    co_await g.invoke(target, 0x00154CBCu);
    g.write32(object + 8u, 0u);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_001892C0: lzss_decompress_00189300(a0 + 16, a1, *(a0 + 8)), despues FUN_0010F6E0(0); devuelve *(a0 + 8).
Task decompress_then_10f6e0_1892c0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = static_cast<std::uint32_t>(g.arg(0));
    li(c, a2, g.read32(object + 8u));
    g.cycles(7);
    co_await g.invoke(0x00189300u, 0x001892DCu, object + 16u);
    g.cycles(2);
    c.r[a0].d[0] = 0ull;
    co_await g.invoke(0x0010F6E0u, 0x001892E4u);
    li(c, v0, g.read32(object + 8u));
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_00155950: si el miembro +968 no es nulo llama al metodo +32 de su tabla (+276) con a2 = 0.
Task call_method32_member968_155950(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t member = g.read32(static_cast<std::uint32_t>(g.arg(0)) + 968u);
    li(c, a0, member);
    g.cycles(5);
    if (c.r[a0].d[0] != 0ull) {
        const std::uint32_t target = g.read32(g.read32(member + 276u) + 32u);
        g.cycles(4);
        c.r[a2].d[0] = 0ull;
        co_await g.invoke(target, 0x00155974u);
    }
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_00154A30: v0 = 0; si a0 no es cero llama a FUN_00314130 con el archivo global (gp - 29112) y a1 = a0 - 1.
Task afs_call_314130_154a30(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t count = g.arg(0);
    c.r[v0].d[0] = 0ull;
    g.cycles(4);
    if (count != 0ull) {
        li(c, a1, static_cast<std::uint32_t>(count) - 1u);
        g.cycles(3);
        co_await g.invoke(0x00314130u, 0x00154A54u, g.read32(c.r[gp].w[0] - 29112u));
        g.cycles(2);
        co_await g.loop(0x00154A40u);
    }
    g.cycles(2);
    g.cycles(2);
    co_return c.r[v0].d[0];
}

// FUN_003AE550: pone 2, 2 y 0 en +964, +968 y +972, llama a FUN_0012CE90 con a0 = a0 + 964 y a1 = 0x00527F00,
// guarda lo que devuelve en +1120 y pone 1 en +1136.
Task open_handle_964_3ae550(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = static_cast<std::uint32_t>(g.arg(0));
    li(c, v0, 2u);
    g.write32(object + 964u, 2u);
    g.write32(object + 968u, 2u);
    g.write32(object + 972u, 0u);
    g.cycles(12);
    co_await g.invoke(0x0012CE90u, 0x003AE580u, object + 964u, 0x00527F00u);
    g.write32(object + 1120u, c.r[v0].w[0]);
    li(c, v1, 1u);
    g.write32(object + 1136u, 1u);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_001540A0: 1 si el miembro +8 no es nulo y sus 3 primeros caracteres coinciden con la cadena 0x0040D738
// (FUN_00127840 devuelve 0), si no 0.
Task member8_matches_prefix_40d738_1540a0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t member = g.read32(static_cast<std::uint32_t>(g.arg(0)) + 8u);
    li(c, a0, member);
    g.cycles(5);
    if (c.r[a0].d[0] != 0ull) {
        g.cycles(4);
        co_await g.invoke(0x00127840u, 0x001540C4u, member, 0x0040D738u, 3u);
        g.cycles(3);
        c.r[v0].d[0] = c.r[v0].d[0] == 0ull ? 1ull : 0ull;
    } else {
        c.r[v0].d[0] = 0ull;
        g.cycles(1);
    }
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_001563B0 y FUN_00156470: llaman a first(a0, a1) y despues a second(a0 + 916, a1) y, si el miembro +948 no es
// nulo, a second(miembro, a1). FUN_00156470 suma 1 a la media palabra +1570 al final.
Task forward_pair_916_948(Guest &g, std::uint32_t first, std::uint32_t second, std::uint32_t back_first,
                          std::uint32_t back_second, std::uint32_t back_member, bool count) {
    Cpu &c = *g.c;
    const std::uint32_t object = static_cast<std::uint32_t>(g.arg(0));
    const std::uint64_t value = g.arg(1);
    g.cycles(7);
    co_await g.invoke(first, back_first);
    g.cycles(3);
    co_await g.invoke(second, back_second, object + 916u, value);
    const std::uint32_t member = g.read32(object + 948u);
    li(c, a0, member);
    g.cycles(3);
    if (c.r[a0].d[0] != 0ull) {
        g.cycles(2);
        co_await g.invoke(second, back_member, member, value);
    }
    if (count) {
        li(c, v1, g.read16(object + 1570u) + 1u);
        g.write16(object + 1570u, static_cast<std::uint16_t>(c.r[v1].w[0]));
        g.cycles(8);
    } else {
        g.cycles(5);
    }
    co_return c.r[v0].d[0];
}
Task forward_pair_1d8d00_1563b0(Guest &g) {
    return forward_pair_916_948(g, 0x001D8D00u, 0x0034B330u, 0x001563CCu, 0x001563D8u, 0x001563ECu, false);
}
Task forward_pair_1d8d30_count_156470(Guest &g) {
    return forward_pair_916_948(g, 0x001D8D30u, 0x0034B450u, 0x0015648Cu, 0x00156498u, 0x001564ACu, true);
}

// FUN_00274B20 y FUN_00274D80 (destructores): si a0 no es nulo borra *a0 y, si la media palabra a1 es positiva,
// libera a0 con operator_delete_00100400. Devuelven a0.
Task clear_then_delete_if_flag(Guest &g, std::uint32_t back) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    g.cycles(6);
    if (self != 0ull) {
        c.r[v0].d[0] = static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int16_t>(g.arg(1))));
        g.cycles(4);
        g.write32(static_cast<std::uint32_t>(self), 0u);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            co_await g.invoke(0x00100400u, back);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(5);
    co_return c.r[v0].d[0];
}
Task clear_then_delete_if_flag_00274B20(Guest &g) { return clear_then_delete_if_flag(g, 0x00274B50u); }
Task clear_then_delete_if_flag_274d80(Guest &g) { return clear_then_delete_if_flag(g, 0x00274DB0u); }

// FUN_003AE290, FUN_003AE1F0 y FUN_003AE240: llaman a target con a0 = el manejador +1120; si devuelve no cero
// devuelven 0, si no ponen state en +1140 y 2 en +1136 y devuelven 1.
Task handle_request_state(Guest &g, std::uint32_t target, std::uint32_t back, std::uint32_t state, int variant) {
    Cpu &c = *g.c;
    const std::uint32_t object = static_cast<std::uint32_t>(g.arg(0));
    if (variant == 2) {
        li(c, a0, g.read32(object + 1120u));
        c.r[a2].d[0] = 0ull;
        g.cycles(7);
        co_await g.invoke(target, back);
    } else {
        g.cycles(6);
        co_await g.invoke(target, back, g.read32(object + 1120u));
    }
    g.cycles(2);
    if (c.r[v0].d[0] != 0ull) {
        g.cycles(2);
        c.r[v0].d[0] = 0ull;
    } else {
        g.write32(object + 1140u, state);
        g.write32(object + 1136u, 2u);
        if (variant == 0) {
            li(c, v1, 2u);
            g.cycles(4);
        } else if (variant == 1) {
            li(c, v1, 2u);
            g.cycles(5);
        } else {
            g.cycles(4);
        }
        li(c, v0, 1u);
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}
Task handle_request_state2_3ae290(Guest &g) { return handle_request_state(g, 0x0012D7E8u, 0x003AE2A8u, 2u, 0); }
Task handle_request_state5_3ae1f0(Guest &g) { return handle_request_state(g, 0x0012D068u, 0x003AE208u, 5u, 1); }
Task handle_request_state0_3ae240(Guest &g) { return handle_request_state(g, 0x0012D8B8u, 0x003AE25Cu, 0u, 2); }

// FUN_003AE3A0: llama a FUN_003AE010 y, si el manejador +1120 no es -1, lo cierra con FUN_0012CF28 y lo pone en
// -1; despues borra +1136.
Task close_handle_1120_3ae3a0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = static_cast<std::uint32_t>(g.arg(0));
    g.cycles(5);
    co_await g.invoke(0x003AE010u, 0x003AE3B4u);
    li(c, a0, g.read32(object + 1120u));
    li(c, v1, 0xFFFFFFFFu);
    g.cycles(4);
    if (c.r[a0].d[0] != c.r[v1].d[0]) {
        g.cycles(2);
        co_await g.invoke(0x0012CF28u, 0x003AE3D4u);
        li(c, v1, 0xFFFFFFFFu);
        g.cycles(3);
        g.write32(object + 1120u, 0xFFFFFFFFu);
        co_await g.loop(0x003AE3C4u);
    }
    g.cycles(2);
    g.write32(object + 1136u, 0u);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_00154260: con la media palabra *a0 en 1 llama a FUN_001542B0; en 0 la pasa a 1 y llama igual; con otro valor
// vuelve sin llamar (v0 como llego).
Task count_then_1542b0_154260(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = static_cast<std::uint32_t>(g.arg(0));
    li(c, v1, 1u);
    c.r[a1].d[0] = g.read16(object);
    g.cycles(6);
    if (c.r[a1].d[0] != c.r[v1].d[0]) {
        g.cycles(2);
        if (c.r[a1].d[0] != 0ull) {
            g.cycles(4);
            co_return c.r[v0].d[0];
        }
        li(c, v0, c.r[a1].w[0] + 1u);
        g.write16(object, static_cast<std::uint16_t>(c.r[v0].w[0]));
        g.cycles(2);
    }
    g.cycles(2);
    co_await g.invoke(0x001542B0u, 0x00154298u);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_00154660: task_construct_00136ED0(a0, 1024), tablas 0x004BA680 (+56), 0x004BA688 (+20) y 0x004BA694 (+36);
// borra +68, +72 y +76. Devuelve a0.
Task task_construct_vtables_154660(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t object = static_cast<std::uint32_t>(self);
    li(c, a1, 1024u);
    g.cycles(6);
    co_await g.invoke(0x00136ED0u, 0x00154678u);
    g.write32(object + 56u, 0x004BA680u);
    g.write32(object + 20u, 0x004BA688u);
    g.write32(object + 36u, 0x004BA694u);
    g.write32(object + 68u, 0u);
    g.write32(object + 72u, 0u);
    g.write32(object + 76u, 0u);
    li(c, v1, 0x004BA694u);
    c.r[v0].d[0] = self;
    g.cycles(17);
    co_return c.r[v0].d[0];
}

// FUN_0025CC90: file_request_construct_00154D40 sobre a0 + 8; pone la tabla 0x004BA650 en su +16, borra sus +20,
// +24, +28 y las medias palabras +32 y +34, y borra +44 y +48 de a0. Devuelve a0.
Task file_request_init_25cc90(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t object = static_cast<std::uint32_t>(self);
    const std::uint32_t request = object + 8u;
    g.cycles(8);
    co_await g.invoke(0x00154D40u, 0x0025CCB0u, request);
    li(c, v1, 0x004BA650u);
    c.r[v0].d[0] = self;
    g.write32(request + 16u, 0x004BA650u);
    g.write32(request + 20u, 0u);
    g.write32(request + 24u, 0u);
    g.write32(request + 28u, 0u);
    g.write16(request + 32u, 0u);
    g.write16(request + 34u, 0u);
    g.write32(object + 44u, 0u);
    g.write32(object + 48u, 0u);
    g.cycles(16);
    co_return c.r[v0].d[0];
}

// FUN_00157DD0 (destructor): si a0 no es nulo llama a FUN_0034C030 y, si la media palabra a1 es positiva, libera
// a0 con operator_delete_00100400. Devuelve a0.
Task destroy_then_delete_00157DD0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    g.cycles(7);
    if (self != 0ull) {
        g.cycles(2);
        co_await g.invoke(0x0034C030u, 0x00157DF4u);
        c.r[v0].d[0] = static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int16_t>(flags)));
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            co_await g.invoke(0x00100400u, 0x00157E0Cu, self);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_001581D0: task_construct_00136ED0(a0, 1536), tablas 0x004BA830 (+56), 0x004BA838 (+20) y 0x004BA844 (+36),
// borra +60, file_request_construct_00154D40 sobre a0 + 64 y borra el byte +84. Devuelve a0.
Task task_construct_request_1581d0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t object = static_cast<std::uint32_t>(self);
    li(c, a1, 1536u);
    g.cycles(6);
    co_await g.invoke(0x00136ED0u, 0x001581E8u);
    g.write32(object + 56u, 0x004BA830u);
    g.write32(object + 20u, 0x004BA838u);
    g.write32(object + 36u, 0x004BA844u);
    g.write32(object + 60u, 0u);
    li(c, v1, 0x004BA838u);
    li(c, v0, 0x004BA844u);
    g.cycles(12);
    co_await g.invoke(0x00154D40u, 0x00158218u, object + 64u);
    g.write8(object + 84u, 0u);
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_0025D350: si FUN_0025D080 (registros como llegaron) devuelve no cero, guarda a2 en +880, copia su media
// palabra +866 a la de a0 y llama a FUN_0025CFA0(a0); devuelve 1, o 0 si FUN_0025D080 devolvio 0.
Task attach_source_25d350(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t object = static_cast<std::uint32_t>(self);
    const std::uint32_t source = static_cast<std::uint32_t>(g.arg(2));
    g.cycles(7);
    co_await g.invoke(0x0025D080u, 0x0025D36Cu);
    g.cycles(2);
    if (c.r[v0].d[0] == 0ull) {
        g.cycles(2);
        c.r[v0].d[0] = 0ull;
    } else {
        g.write32(object + 880u, source);
        c.r[v0].d[0] = g.read16(source + 866u);
        g.write16(object + 866u, static_cast<std::uint16_t>(c.r[v0].w[0]));
        g.cycles(5);
        co_await g.invoke(0x0025CFA0u, 0x0025D390u, self);
        li(c, v0, 1u);
        g.cycles(1);
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_003AE340: borra +1108, +1116 y +1112 y llama a FUN_0012D168(manejador +1120, a0 + 1108).
Task request_read_1108_3ae340(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = static_cast<std::uint32_t>(g.arg(0));
    g.write32(object + 1108u, 0u);
    g.write32(object + 1116u, 0u);
    g.write32(object + 1112u, 0u);
    g.cycles(10);
    co_await g.invoke(0x0012D168u, 0x003AE368u, g.read32(object + 1120u), object + 1108u);
    g.cycles(2);
    if (c.r[v0].d[0] != 0ull) {
        g.cycles(2);
        c.r[v0].d[0] = 0ull;
    } else {
        g.write32(object + 1140u, 0u);
        g.write32(object + 1136u, 2u);
        li(c, v0, 1u);
        g.cycles(4);
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_003AE2E0: borra el byte +1020 y +1012 y llama a FUN_0012D6E0(manejador +1120, a1 como llego, 0, 1,
// a0 + 996, a0 + 1124).
Task request_seek_996_3ae2e0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = static_cast<std::uint32_t>(g.arg(0));
    c.r[a2].d[0] = 0ull;
    li(c, a3, 1u);
    g.write8(object + 1020u, 0u);
    g.write32(object + 1012u, 0u);
    li(c, t0, object + 996u);
    li(c, a0, g.read32(object + 1120u));
    li(c, t1, object + 1124u);
    g.cycles(12);
    co_await g.invoke(0x0012D6E0u, 0x003AE310u);
    g.cycles(2);
    if (c.r[v0].d[0] != 0ull) {
        g.cycles(2);
        c.r[v0].d[0] = 0ull;
    } else {
        g.write32(object + 1140u, 0u);
        g.write32(object + 1136u, 2u);
        li(c, v0, 1u);
        g.cycles(4);
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// Destructores de formats_io: si a0 no es nulo ponen table en +offset, llaman a target (a0 como llego; a1 = 0 si
// zero_a1, si no como llego) y, si la media palabra a1 original es positiva, liberan a0 con
// operator_delete_00100400. Devuelven a0.
Task table_destroy_delete(Guest &g, std::uint32_t table, std::uint32_t offset, std::uint32_t target,
                          std::uint32_t back, std::uint32_t back_delete, bool zero_a1) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    g.cycles(7);
    if (self != 0ull) {
        li(c, v0, table);
        g.write32(static_cast<std::uint32_t>(self) + offset, table);
        if (zero_a1) {
            c.r[a1].d[0] = 0ull;
            g.cycles(5);
        } else {
            g.cycles(4);
        }
        co_await g.invoke(target, back);
        c.r[v0].d[0] = static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int16_t>(flags)));
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            co_await g.invoke(0x00100400u, back_delete, self);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}
// FUN_00157E30: tabla 0x004BA7D8 en +20 y FUN_00223F40.
Task table_destroy_delete_157e30(Guest &g) {
    return table_destroy_delete(g, 0x004BA7D8u, 20u, 0x00223F40u, 0x00157E5Cu, 0x00157E74u, false);
}
// FUN_00157210: tabla 0x004BA7F0 en +8 y FUN_00327EE0 con a1 = 0.
Task table_destroy_delete_157210(Guest &g) {
    return table_destroy_delete(g, 0x004BA7F0u, 8u, 0x00327EE0u, 0x00157240u, 0x00157258u, true);
}
// FUN_00157270: tabla 0x004BA810 en +8 y FUN_00327B30 con a1 = 0.
Task table_destroy_delete_157270(Guest &g) {
    return table_destroy_delete(g, 0x004BA810u, 8u, 0x00327B30u, 0x001572A0u, 0x001572B8u, true);
}

// FUN_001546F0: operator_new_00100590(8) y, si no es nulo, FUN_00314300(objeto, 8310); lo guarda en gp-29112,
// arma owned_string_construct_00324110(sp+32, 0x0045B550), llama a FUN_003141B0(objeto, sp+32) y despues a
// FUN_003240B0(sp+32, -1). Devuelve lo que deja esa ultima llamada.
Task afs_open_001546F0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t frame = c.r[sp].w[0];
    g.cycles(5);
    co_await g.invoke(0x00100590u, 0x00154704u, 8u);
    const std::uint64_t made = c.r[v0].d[0];
    g.cycles(2);
    if (made != 0ull) {
        c.r[a0].d[0] = made;
        g.cycles(3);
        li(c, a1, 8310u);
        co_await g.invoke(0x00314300u, 0x00154718u);
    }
    li(c, a0, frame + 32u);
    li(c, a1, 0x0045B550u);
    g.write32(c.r[gp].w[0] - 29112u, static_cast<std::uint32_t>(made));
    g.cycles(5);
    co_await g.invoke(0x00324110u, 0x0015472Cu);
    li(c, a0, g.read32(c.r[gp].w[0] - 29112u));
    g.cycles(3);
    li(c, a1, frame + 32u);
    co_await g.invoke(0x003141B0u, 0x00154738u);
    li(c, a0, frame + 32u);
    g.cycles(3);
    li(c, a1, 0xFFFFFFFFu);
    co_await g.invoke(0x003240B0u, 0x00154744u);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_001550A0: llama al metodo +68 de la tabla en +276 con (sp+48, a0); copia la palabra *a1 a sp+60 (y a f0),
// llama al metodo +64 con (a0, sp+48) y, si +972 no es nulo, FUN_0032E6C0(+972) con f12 = *a1.
Task vcall_pair_001550A0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t object = static_cast<std::uint32_t>(self);
    const std::uint32_t value = static_cast<std::uint32_t>(g.arg(1));
    const std::uint32_t frame = c.r[sp].w[0];
    li(c, a0, frame + 48u);
    set32(c.r[t9], g.read32(object + 276u));
    set32(c.r[t9], g.read32(c.r[t9].w[0] + 68u));
    g.cycles(11);
    c.r[a1].d[0] = self;
    co_await g.invoke(c.r[t9].w[0], 0x001550CCu);
    c.f[0] = g.read32(value);
    c.r[a0].d[0] = self;
    g.write32(frame + 60u, c.f[0]);
    set32(c.r[t9], g.read32(object + 276u));
    set32(c.r[t9], g.read32(c.r[t9].w[0] + 64u));
    g.cycles(7);
    li(c, a1, frame + 48u);
    co_await g.invoke(c.r[t9].w[0], 0x001550E8u);
    li(c, a0, g.read32(object + 972u));
    g.cycles(3);
    if (c.r[a0].d[0] != 0ull) {
        g.cycles(2);
        c.f[12] = g.read32(value);
        co_await g.invoke(0x0032E6C0u, 0x001550FCu);
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_00156400: si la media palabra +1570 no es cero llama a FUN_001D8D10, a FUN_0034B3C0(a0 + 916, a1) y, si +948
// no es nulo, a FUN_0034B3C0(+948, a1); despues resta 1 a +1570.
Task dec_counter_1570_156400(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = static_cast<std::uint32_t>(g.arg(0));
    const std::uint64_t arg1 = g.arg(1);
    c.r[v1].d[0] = g.read16(object + 1570u);
    g.cycles(8);
    if (c.r[v1].sd[0] > 0) {
        g.cycles(2);
        co_await g.invoke(0x001D8D10u, 0x00156428u);
        li(c, a0, object + 916u);
        g.cycles(3);
        c.r[a1].d[0] = arg1;
        co_await g.invoke(0x0034B3C0u, 0x00156434u);
        li(c, a0, g.read32(object + 948u));
        g.cycles(3);
        if (c.r[a0].d[0] != 0ull) {
            g.cycles(2);
            c.r[a1].d[0] = arg1;
            co_await g.invoke(0x0034B3C0u, 0x00156448u);
        }
        c.r[v1].d[0] = g.read16(object + 1570u);
        set32(c.r[v1], c.r[v1].w[0] - 1u);
        g.write16(object + 1570u, static_cast<std::uint16_t>(c.r[v1].w[0]));
        g.cycles(3);
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_00154CD0 (destructor de file_request): si a0 no es nulo pone la tabla 0x004BA6D0 en +16, llama a su metodo
// +28, borra +8 y, si la media palabra a1 es positiva, libera a0 con operator_delete_00100400. Devuelve a0.
Task file_request_destruct_00154CD0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    const std::uint32_t object = static_cast<std::uint32_t>(self);
    g.cycles(7);
    if (self != 0ull) {
        li(c, v0, 0x004BA6D0u);
        g.write32(object + 16u, 0x004BA6D0u);
        set32(c.r[t9], g.read32(object + 16u));
        set32(c.r[t9], g.read32(c.r[t9].w[0] + 28u));
        g.cycles(7);
        co_await g.invoke(c.r[t9].w[0], 0x00154D08u);
        c.r[v0].d[0] = static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int16_t>(flags)));
        g.write32(object + 8u, 0u);
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            co_await g.invoke(0x00100400u, 0x00154D20u, self);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_001549B0: si a3 (largo) es cero lo toma del metodo +32 de la tabla en +16 menos a2 (desplazamiento); guarda
// el destino a1 y llena la ranura: +8 destino, +16 desplazamiento, +12 largo y estado 2; borra terminada.
Task file_request_read_001549B0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t request = static_cast<std::uint32_t>(g.arg(0));
    const std::uint32_t dest = static_cast<std::uint32_t>(g.arg(1));
    const std::uint32_t offset = static_cast<std::uint32_t>(g.arg(2));
    g.cycles(9);
    if (c.r[a3].d[0] == 0ull) {
        set32(c.r[t9], g.read32(c.r[a0].w[0] + 16u));
        set32(c.r[t9], g.read32(c.r[t9].w[0] + 32u));
        g.cycles(4);
        co_await g.invoke(c.r[t9].w[0], 0x00154A08u);
        g.cycles(2);
        set32(c.r[a3], c.r[v0].w[0] - offset);
        co_await g.loop(0x001549D4u);
    }
    g.write32(request + peticion_archivo::destino, dest);
    li(c, v1, 2u);
    li(c, a0, g.read32(request + peticion_archivo::ranura));
    g.write32(c.r[a0].w[0] + 8u, dest);
    g.write32(c.r[a0].w[0] + 16u, offset);
    g.write32(c.r[a0].w[0] + 12u, c.r[a3].w[0]);
    g.write16(c.r[a0].w[0], 2u);
    g.write8(request + peticion_archivo::terminada, 0u);
    g.cycles(15);
    co_return c.r[v0].d[0];
}

// FUN_0034BFB0: guarda a2 en sp+76, operator_new_00100590(24) y, si no es nulo, FUN_002242F0 sobre el; lo pone en
// +28 y llama a FUN_002240F0(+28, +16, a1, gp-29960, sp+76, 1); copia la media palabra +16 de ese objeto a +6.
Task construct_loader_34bfb0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = static_cast<std::uint32_t>(g.arg(0));
    const std::uint64_t arg1 = g.arg(1);
    const std::uint32_t frame = c.r[sp].w[0];
    g.write32(frame + 76u, c.r[a2].w[0]);
    g.cycles(10);
    co_await g.invoke(0x00100590u, 0x0034BFD8u, 24u);
    const std::uint64_t made = c.r[v0].d[0];
    g.cycles(2);
    if (made != 0ull) {
        g.cycles(2);
        co_await g.invoke(0x002242F0u, 0x0034BFE8u, made);
    }
    g.write32(object + 28u, static_cast<std::uint32_t>(made));
    c.r[a2].d[0] = arg1;
    li(c, a0, g.read32(object + 28u));
    li(c, a3, c.r[gp].w[0] - 29960u);
    li(c, a1, g.read32(object + 16u));
    li(c, t0, frame + 76u);
    g.cycles(8);
    li(c, t1, 1u);
    co_await g.invoke(0x002240F0u, 0x0034C008u);
    li(c, v1, g.read32(object + 28u));
    c.r[v1].d[0] = g.read16(c.r[v1].w[0] + 16u);
    g.write16(object + 6u, static_cast<std::uint16_t>(c.r[v1].w[0]));
    g.cycles(9);
    co_return c.r[v0].d[0];
}

// FUN_00155C10: busca la media palabra a1 (guardada en sp+46) con FUN_0034B6C0 en la lista a0 + 916, luego en la
// lista +948 si existe y, si sigue sin encontrarla, la clave gp-32588 en a0 + 916; el resultado queda en +952.
Task find_entry_155c10(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = static_cast<std::uint32_t>(g.arg(0));
    const std::uint32_t key = c.r[sp].w[0] + 46u;
    g.write16(key, static_cast<std::uint16_t>(c.r[a1].w[0]));
    g.cycles(8);
    co_await g.invoke(0x0034B6C0u, 0x00155C30u, object + 916u, key);
    g.write32(object + 952u, c.r[v0].w[0]);
    li(c, v1, g.read32(object + 952u));
    g.cycles(4);
    if (c.r[v1].d[0] == 0ull) {
        li(c, a0, g.read32(object + 948u));
        g.cycles(3);
        if (c.r[a0].d[0] != 0ull) {
            g.cycles(2);
            li(c, a1, key);
            co_await g.invoke(0x0034B6C0u, 0x00155C54u);
            g.write32(object + 952u, c.r[v0].w[0]);
            g.cycles(1);
        }
    }
    li(c, v1, g.read32(object + 952u));
    g.cycles(3);
    if (c.r[v1].d[0] == 0ull) {
        g.cycles(3);
        co_await g.invoke(0x0034B6C0u, 0x00155C78u, object + 916u, c.r[gp].w[0] - 32588u);
        g.cycles(2);
        g.write32(object + 952u, c.r[v0].w[0]);
        co_await g.loop(0x00155C64u);
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_0025CAA0: toma el desplazamiento de la tabla +28 de a0 indexada por la media palabra 0x0046ED56 y lo suma a
// +32; crea con operator_new_00100590(64) y FUN_0014D5C0 un objeto en +48 y llama a FUN_0014CD50(+48, posicion,
// a1, posicion, 0).
Task create_from_table_25caa0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = static_cast<std::uint32_t>(g.arg(0));
    const std::uint64_t second = g.arg(1);
    li(c, v1, g.read32(object + 28u));
    c.r[a1].d[0] = g.read16(0x0046ED56u);
    li(c, v0, g.read32(object + 32u));
    li(c, a0, c.r[a1].w[0] << 2);
    li(c, v1, c.r[v1].w[0] + c.r[a0].w[0]);
    li(c, v1, g.read32(c.r[v1].w[0]));
    const std::uint32_t position = c.r[v0].w[0] + c.r[v1].w[0];
    g.cycles(18);
    co_await g.invoke(0x00100590u, 0x0025CAE8u, 64u);
    const std::uint64_t made = c.r[v0].d[0];
    g.cycles(2);
    if (made != 0ull) {
        g.cycles(2);
        co_await g.invoke(0x0014D5C0u, 0x0025CAF8u, made);
    }
    g.write32(object + 48u, static_cast<std::uint32_t>(made));
    c.r[a2].d[0] = second;
    li(c, a0, g.read32(object + 48u));
    li(c, a1, position);
    li(c, a3, position);
    g.cycles(7);
    c.r[t0].d[0] = 0ull;
    co_await g.invoke(0x0014CD50u, 0x0025CB14u);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_00154930: si la peticion a0 tiene archivo (+4) llama a FUN_00135C80 y a FUN_001542B0 con su resultado; marca
// terminada (+1) si la media palabra de la ranura (+12) vale 4 y devuelve 1 si sigue sin terminar. Sin archivo
// devuelve 0.
Task file_request_pending_154930(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t request = static_cast<std::uint32_t>(g.arg(0));
    li(c, v0, g.read32(request + peticion_archivo::id_archivo));
    g.cycles(6);
    if (c.r[v0].d[0] == 0ull) {
        g.cycles(2);
        c.r[v0].d[0] = 0ull;
    } else {
        g.cycles(2);
        co_await g.invoke(0x00135C80u, 0x00154958u);
        g.cycles(2);
        c.r[a0].d[0] = c.r[v0].d[0];
        co_await g.invoke(0x001542B0u, 0x00154960u);
        c.r[v0].d[0] = g.read8(request + peticion_archivo::terminada);
        g.cycles(3);
        if (c.r[v0].d[0] == 0ull) {
            li(c, v1, g.read32(request + peticion_archivo::ranura));
            li(c, v0, 4u);
            c.r[v1].d[0] = g.read16(c.r[v1].w[0]);
            g.cycles(5);
            if (c.r[v1].d[0] == c.r[v0].d[0]) {
                li(c, v0, 1u);
                g.write8(request + peticion_archivo::terminada, 1u);
                g.cycles(2);
            }
        }
        c.r[v0].d[0] = g.read8(request + peticion_archivo::terminada) == 0u ? 1ull : 0ull;
        g.cycles(3);
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_00155000 (destructor): si a0 no es nulo repone las tablas 0x004BA830, destruye la peticion a0 + 64 con
// file_request_destruct (a1 = -1), llama a task_destruct_00136DC0(a0, 0) y, si la media palabra a1 es positiva,
// libera a0 con operator_delete_00100400. Devuelve a0.
Task loader_destruct_155000(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    const std::uint32_t object = static_cast<std::uint32_t>(self);
    g.cycles(7);
    if (self != 0ull) {
        g.write32(object + 56u, 0x004BA830u);
        g.write32(object + 20u, 0x004BA838u);
        g.write32(object + 36u, 0x004BA844u);
        li(c, v1, 0x004BA838u);
        li(c, v0, 0x004BA844u);
        g.cycles(12);
        co_await g.invoke(0x00154CD0u, 0x0015504Cu, object + 64u, 0xFFFFFFFFFFFFFFFFull);
        g.cycles(3);
        co_await g.invoke(0x00136DC0u, 0x00155058u, self, 0u);
        c.r[v0].d[0] = static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int16_t>(flags)));
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            co_await g.invoke(0x00100400u, 0x00155070u, self);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_002634C0: borra +592 y +688; si hay objeto en +692 llama a FUN_0032E6F0(a0, objeto), lo destruye con su
// metodo +24 (a1 = 1) y borra +692; libera el arreglo de +696 con operator_delete_array_00100380 y borra +696 y las
// medias palabras +700 y +702.
Task release_streams_2634c0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = static_cast<std::uint32_t>(g.arg(0));
    g.write32(object + 592u, 0u);
    g.write32(object + 688u, 0u);
    li(c, a1, g.read32(object + 692u));
    g.cycles(8);
    if (c.r[a1].d[0] != 0ull) {
        g.cycles(2);
        co_await g.invoke(0x0032E6F0u, 0x002634E8u);
        li(c, a0, g.read32(object + 692u));
        g.cycles(3);
        if (c.r[a0].d[0] != 0ull) {
            std::uint32_t method1 = g.read32(c.r[a0].w[0]);
            method1 = g.read32(method1 + 24u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(method1, 0x00263504u);
        }
        g.write32(object + 692u, 0u);
        g.cycles(1);
    }
    li(c, v1, g.read32(object + 696u));
    g.cycles(3);
    if (c.r[v1].d[0] != 0ull) {
        g.cycles(2);
        co_await g.invoke(0x00100380u, 0x0026351Cu, c.r[v1].w[0] - 16u);
    }
    g.write32(object + 696u, 0u);
    g.write16(object + 700u, 0u);
    g.write16(object + 702u, 0u);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_002641D0: llama a FUN_0032EA20 (argumentos como llegaron), guarda a3 en la media palabra +700 y llama a
// FUN_002636E0(a0, a1, a2, t0); si da cero devuelve 0, si no llama a FUN_00263540(a0), FUN_0021BD10(a0 + 448) y
// FUN_0021BB40(a0 + 544) y devuelve 1.
Task open_streams_2641d0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t first = g.arg(1);
    const std::uint64_t second = g.arg(2);
    const std::uint64_t count = g.arg(3);
    const std::uint64_t extra = c.r[t0].d[0];
    const std::uint32_t object = static_cast<std::uint32_t>(self);
    g.cycles(13);
    co_await g.invoke(0x0032EA20u, 0x00264204u);
    g.cycles(6);
    g.write16(object + 700u, static_cast<std::uint16_t>(count));
    co_await g.invoke(0x002636E0u, 0x0026421Cu, self, first, second, extra);
    g.cycles(2);
    if (c.r[v0].d[0] == 0ull) {
        g.cycles(2);
        c.r[v0].d[0] = 0ull;
    } else {
        g.cycles(2);
        co_await g.invoke(0x00263540u, 0x00264234u, self);
        g.cycles(2);
        co_await g.invoke(0x0021BD10u, 0x0026423Cu, object + 448u);
        g.cycles(2);
        co_await g.invoke(0x0021BB40u, 0x00264244u, object + 544u);
        li(c, v0, 1u);
        g.cycles(1);
    }
    g.cycles(8);
    co_return c.r[v0].d[0];
}

// FUN_00158710: guarda a2 (puntero destino) en +60 y, con el objeto de a0 + 64 (tabla en +80), llama a su metodo
// +12; registra a0 en la lista de FUN_00137920 con FUN_00137320 y pide el tamano con el metodo +32. Reserva ese
// tamano con FUN_00100270 si a3 no es cero (operator_new_array_00100480 si lo es), escribe el puntero en *(+60)
// y borra el byte +84.
Task alloc_from_source_158710(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t object = static_cast<std::uint32_t>(self);
    const std::uint64_t use_heap = g.arg(3);
    g.write32(object + 60u, static_cast<std::uint32_t>(g.arg(2)));
    std::uint32_t method2 = g.read32(object + 80u);
    method2 = g.read32(method2 + 12u);
    li(c, a0, object + 64u);
    g.cycles(11);
    co_await g.invoke(method2, 0x0015873Cu);
    g.cycles(2);
    co_await g.invoke(0x00137920u, 0x00158744u);
    li(c, a0, g.read32(c.r[v0].w[0] + 8u));
    g.cycles(3);
    co_await g.invoke(0x00137320u, 0x00158750u, c.r[a0].d[0], self);
    std::uint32_t method3 = g.read32(object + 80u);
    method3 = g.read32(method3 + 32u);
    li(c, a0, object + 64u);
    g.cycles(4);
    co_await g.invoke(method3, 0x00158760u);
    g.cycles(2);
    if (use_heap != 0ull) {
        g.cycles(2);
        co_await g.invoke(0x00100270u, 0x00158770u, c.r[v0].d[0]);
        li(c, v1, g.read32(object + 60u));
        g.cycles(3);
        g.write32(c.r[v1].w[0], c.r[v0].w[0]);
    } else {
        g.cycles(2);
        co_await g.invoke(0x00100480u, 0x00158784u, c.r[v0].d[0]);
        li(c, v1, g.read32(object + 60u));
        g.write32(c.r[v1].w[0], c.r[v0].w[0]);
        g.cycles(2);
    }
    g.write8(object + 84u, 0u);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_00263260: avisa a FUN_002B74D0(0x00527570, a0 + 32 o 0 si a0 es nulo); si a1 es nulo usa como destino el
// miembro +12 del objeto que devuelve FUN_001363C0. Despues llama a FUN_00319DC0(destino, a0 + 32 o 0) y a
// FUN_0032E7D0(a0, 0).
Task attach_target_263260(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    std::uint64_t target = g.arg(1);
    const std::uint32_t object = static_cast<std::uint32_t>(self);
    c.r[a1].d[0] = self;
    g.cycles(8);
    if (self != 0ull) {
        set32(c.r[a1], object + 32u);
        g.cycles(1);
    }
    g.cycles(3);
    co_await g.invoke(0x002B74D0u, 0x00263290u, 0x00527570u, c.r[a1].d[0]);
    g.cycles(2);
    if (target == 0ull) {
        g.cycles(2);
        co_await g.invoke(0x001363C0u, 0x002632C8u);
        g.cycles(2);
        target = static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(
            g.read32(c.r[v0].w[0] + 12u))));
        co_await g.loop(0x00263298u);
    }
    g.cycles(2);
    c.r[a1].d[0] = self;
    if (self != 0ull) {
        set32(c.r[a1], object + 32u);
        g.cycles(1);
    }
    g.cycles(2);
    co_await g.invoke(0x00319DC0u, 0x002632ACu, target, c.r[a1].d[0]);
    g.cycles(3);
    co_await g.invoke(0x0032E7D0u, 0x002632B8u, self, 0u);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_0034C030: destruye el arreglo +24 (destructor 0x0014E990) y lo pone en cero. Si el byte +20 no es cero solo
// borra +28, +8 y +16; si no, llama al metodo +8 (a1 = 1) del objeto +28 si existe y libera el bloque +8 con
// FUN_00100380, borrando ambos. Al final borra las medias palabras +2 y +6 y el byte +20.
Task release_buffers_0034C030(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = static_cast<std::uint32_t>(g.arg(0));
    g.cycles(8);
    co_await g.invoke(0x00101F90u, 0x0034C050u, g.read32(object + 24u), 0x0014E990u);
    g.write32(object + 24u, 0u);
    c.r[v1].d[0] = g.read8(object + 20u);
    g.cycles(4);
    if (c.r[v1].d[0] != 0ull) {
        g.write32(object + 28u, 0u);
        g.write32(object + 8u, 0u);
        g.cycles(4);
        g.write32(object + 16u, 0u);
        co_await g.loop(0x0034C08Cu);
    } else {
        li(c, a0, g.read32(object + 28u));
        g.cycles(3);
        if (c.r[a0].d[0] != 0ull) {
            std::uint32_t method1 = g.read32(c.r[a0].w[0] + 20u);
            method1 = g.read32(method1 + 8u);
            g.cycles(4);
            co_await g.invoke(method1, 0x0034C07Cu, c.r[a0].d[0], 1u);
        }
        g.write32(object + 28u, 0u);
        g.cycles(3);
        co_await g.invoke(0x00100380u, 0x0034C088u, g.read32(object + 8u));
        g.write32(object + 8u, 0u);
        g.cycles(1);
    }
    g.write16(object + 2u, 0u);
    g.write16(object + 6u, 0u);
    g.cycles(4);
    g.write8(object + 20u, 0u);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_00223F40: si la media palabra +18 tiene el bit 0x8000 lo apaga y libera el bloque +4 con FUN_00100380;
// despues borra +4, destruye el arreglo +12 (destructor 0x0014D560), libera el bloque +8, llama al metodo +8
// (a1 = 1) del objeto +0 si existe y borra +12, +8, +0 y la media palabra +16.
Task release_owned_223f40(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = static_cast<std::uint32_t>(g.arg(0));
    c.r[v1].d[0] = g.read16(object + 18u);
    c.r[v0].d[0] = c.r[v1].d[0] & 0x8000u;
    g.cycles(7);
    if (c.r[v0].d[0] != 0ull) {
        c.r[v0].d[0] = c.r[v1].d[0] & 0x7FFFu;
        g.write16(object + 18u, static_cast<std::uint16_t>(c.r[v0].w[0]));
        g.cycles(4);
        co_await g.invoke(0x00100380u, 0x00223FB8u, g.read32(object + 4u));
        g.cycles(2);
        g.write32(object + 4u, 0u);
        co_await g.loop(0x00223F5Cu);
    }
    g.write32(object + 4u, 0u);
    g.cycles(5);
    co_await g.invoke(0x00101F90u, 0x00223F70u, g.read32(object + 12u), 0x0014D560u);
    g.write32(object + 12u, 0u);
    g.cycles(3);
    co_await g.invoke(0x00100380u, 0x00223F7Cu, g.read32(object + 8u));
    g.write32(object + 8u, 0u);
    li(c, a0, g.read32(object));
    g.cycles(4);
    if (c.r[a0].d[0] != 0ull) {
        std::uint32_t method2 = g.read32(c.r[a0].w[0] + 16u);
        method2 = g.read32(method2 + 8u);
        g.cycles(4);
        co_await g.invoke(method2, 0x00223F9Cu, c.r[a0].d[0], 1u);
    }
    g.write32(object, 0u);
    g.cycles(3);
    g.write16(object + 16u, 0u);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_0025CF10: borra +880 y, para cada uno de los objetos +884 y +888 que exista, lo desconecta con
// FUN_001D8D10(a0, objeto), llama a su metodo +8 (a1 = 1) y lo pone en cero.
Task release_pair_25cf10(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t object = static_cast<std::uint32_t>(self);
    g.write32(object + 880u, 0u);
    li(c, a1, g.read32(object + 884u));
    g.cycles(7);
    if (c.r[a1].d[0] != 0ull) {
        g.cycles(2);
        co_await g.invoke(0x001D8D10u, 0x0025CF34u, self, c.r[a1].d[0]);
        li(c, a0, g.read32(object + 884u));
        g.cycles(3);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + 32u) + 8u);
            g.cycles(4);
            co_await g.invoke(method, 0x0025CF50u, c.r[a0].d[0], 1u);
        }
        g.write32(object + 884u, 0u);
        g.cycles(1);
    }
    li(c, a1, g.read32(object + 888u));
    g.cycles(3);
    if (c.r[a1].d[0] != 0ull) {
        g.cycles(2);
        co_await g.invoke(0x001D8D10u, 0x0025CF68u, self, c.r[a1].d[0]);
        li(c, a0, g.read32(object + 888u));
        g.cycles(3);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + 32u) + 8u);
            g.cycles(4);
            co_await g.invoke(method, 0x0025CF84u, c.r[a0].d[0], 1u);
        }
        g.write32(object + 888u, 0u);
        g.cycles(1);
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_00154140: devuelve el byte de FUN_00154930(a0). Si es cero, la peticion no tiene el puntero +20, tiene
// destino (+8) y FUN_00127840(destino, 0x0040D738, 3) da cero, reabre la peticion con FUN_00153FE0(a0, 0).
Task file_request_is_busy_00154140(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t object = static_cast<std::uint32_t>(self);
    g.cycles(6);
    co_await g.invoke(0x00154930u, 0x00154158u);
    const std::uint64_t busy = c.r[v0].d[0] & 255ull;
    g.cycles(3);
    if (busy == 0ull) {
        li(c, v0, g.read32(object + 20u));
        g.cycles(3);
        if (c.r[v0].d[0] == 0ull) {
            li(c, a0, g.read32(object + peticion_archivo::destino));
            g.cycles(3);
            if (c.r[a0].d[0] == 0ull) {
                g.cycles(2);
                c.r[v0].d[0] = 0ull;
                co_await g.loop(0x001541A0u);
            } else {
                g.cycles(4);
                co_await g.invoke(0x00127840u, 0x0015418Cu, c.r[a0].d[0], 0x0040D738u, 3u);
                g.cycles(2);
                if (c.r[v0].d[0] != 0ull) {
                    g.cycles(2);
                    c.r[v0].d[0] = 0ull;
                } else {
                    c.r[v0].d[0] = 1ull;
                    g.cycles(1);
                }
            }
            g.cycles(2);
            if (c.r[v0].d[0] != 0ull) {
                g.cycles(3);
                co_await g.invoke(0x00153FE0u, 0x001541B4u, self, 0u);
            }
        }
    }
    g.cycles(2);
    c.r[v0].d[0] = busy;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_00155B50: fija la entrada actual +956 de a0. Con un indice a1 menor que 9 la busca con
// FUN_0034B5A0(a0 + 916, &indice); si no, usa el bloque +12 del objeto +28 de +948 desplazado (a1 - 9) * 64, o
// cero si ese objeto no existe. Sin objeto +948 no cambia nada.
Task select_entry_155b50(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = static_cast<std::uint32_t>(g.arg(0));
    const std::uint32_t frame = c.r[sp].w[0];
    const std::uint64_t index = g.arg(1) & 65535ull;
    li(c, a0, static_cast<std::uint32_t>(index));
    c.r[v1].d[0] = index < 9ull ? 1ull : 0ull;
    g.cycles(8);
    g.write16(frame + 46u, static_cast<std::uint16_t>(index));
    if (c.r[v1].d[0] != 0ull) {
        g.cycles(3);
        co_await g.invoke(0x0034B5A0u, 0x00155BBCu, object + 916u, frame + 46u);
        g.cycles(2);
        g.write32(object + 956u, c.r[v0].w[0]);
        co_await g.loop(0x00155BA8u);
    } else {
        li(c, v1, g.read32(object + 948u));
        g.cycles(3);
        if (c.r[v1].d[0] == 0ull) {
            g.cycles(4);
            co_return c.r[v0].d[0];
        }
        li(c, v1, g.read32(c.r[v1].w[0] + 28u));
        c.r[a0].d[0] = (index - 9ull) & 65535ull;
        g.cycles(4);
        if (c.r[v1].d[0] != 0ull) {
            li(c, v1, g.read32(c.r[v1].w[0] + 12u));
            li(c, a0, c.r[a0].w[0] << 6);
            g.cycles(5);
            li(c, v1, c.r[v1].w[0] + c.r[a0].w[0]);
        } else {
            c.r[v1].d[0] = 0ull;
            g.cycles(1);
        }
        g.write32(object + 956u, c.r[v1].w[0]);
        g.cycles(1);
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_0034B330: recorre las ld16(a0 + 2) entradas de 768 bytes de la tabla +24 y llama a FUN_001D8D00(primera
// palabra de la entrada, a1) con cada una.
Task entries_apply_34b330(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = static_cast<std::uint32_t>(g.arg(0));
    const std::uint64_t value = g.arg(1);
    c.r[v1].d[0] = g.read16(object + 2u);
    c.r[v1].d[0] = 0 < c.r[v1].sd[0] ? 1ull : 0ull;
    g.cycles(11);
    if (c.r[v1].d[0] != 0ull) {
        std::uint64_t index = 0ull;
        for (;;) {
            li(c, v0, g.read32(object + 24u));
            c.r[a0].d[0] = index & 65535ull;
            li(c, v1, c.r[a0].w[0] * 768u);
            li(c, v0, c.r[v0].w[0] + c.r[v1].w[0]);
            li(c, a0, g.read32(c.r[v0].w[0]));
            g.cycles(9);
            co_await g.invoke(0x001D8D00u, 0x0034B388u, c.r[a0].d[0], value);
            c.r[v1].d[0] = g.read16(object + 2u);
            li(c, a0, static_cast<std::uint32_t>(index) + 1u);
            index = c.r[a0].d[0] & 65535ull;
            c.r[v1].d[0] = static_cast<std::int64_t>(index) < c.r[v1].sd[0] ? 1ull : 0ull;
            g.cycles(6);
            if (c.r[v1].d[0] == 0ull) break;
            co_await g.loop(0x0034B364u);
        }
        g.cycles(2);
        co_await g.loop(0x0034B35Cu);
    }
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// Recorridos de las ld16(a0 + 2) entradas de 768 bytes de la tabla +24 (si existe): llama a target(primera palabra
// de la entrada, a1) con cada una.
Task fio_entries_768_call(Guest &g, std::uint32_t target, std::uint32_t back_loop, std::uint32_t back_call) {
    Cpu &c = *g.c;
    const std::uint32_t object = static_cast<std::uint32_t>(g.arg(0));
    const std::uint64_t value = g.arg(1);
    li(c, v1, g.read32(object + 24u));
    g.cycles(9);
    if (c.r[v1].d[0] != 0ull) {
        c.r[v1].d[0] = g.read16(object + 2u);
        const bool any = 0 < c.r[v1].sd[0];
        g.cycles(4);
        if (any) {
            std::uint64_t index = 0ull;
            for (;;) {
                li(c, v0, g.read32(object + 24u));
                c.r[a0].d[0] = index & 65535ull;
                li(c, v1, c.r[a0].w[0] * 768u);
                li(c, v0, c.r[v0].w[0] + c.r[v1].w[0]);
                li(c, a0, g.read32(c.r[v0].w[0]));
                g.cycles(9);
                co_await g.invoke(target, back_call, c.r[a0].d[0], value);
                c.r[v1].d[0] = g.read16(object + 2u);
                li(c, a0, static_cast<std::uint32_t>(index) + 1u);
                index = c.r[a0].d[0] & 65535ull;
                c.r[v1].d[0] = static_cast<std::int64_t>(index) < c.r[v1].sd[0] ? 1ull : 0ull;
                g.cycles(6);
                if (c.r[v1].d[0] == 0ull) break;
                co_await g.loop(back_loop);
            }
        }
    }
    g.cycles(6);
    co_return c.r[v0].d[0];
}
// FUN_0034B3C0: con FUN_001D8D10.
Task fio_entries_768_call_34b3c0(Guest &g) {
    return fio_entries_768_call(g, 0x001D8D10u, 0x0034B3F4u, 0x0034B418u);
}
// FUN_0034B450: con FUN_001D8D30.
Task fio_entries_768_call_34b450(Guest &g) {
    return fio_entries_768_call(g, 0x001D8D30u, 0x0034B484u, 0x0034B4A8u);
}

// FUN_00154B70: arma la peticion de archivo a0 para el nombre a1: busca el indice con FUN_00154A70 y, si existe,
// toma la primera de las 128 ranuras libres de 20 bytes en 0x511750 (0 si no hay ninguna).
Task file_request_by_name_00154B70(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t request = static_cast<std::uint32_t>(g.arg(0));
    c.r[a0].d[0] = c.r[a1].d[0];
    g.cycles(7);
    c.r[a1].d[0] = 0ull;
    co_await g.invoke(0x00154A70u, 0x00154B8Cu);
    g.cycles(2);
    if (c.r[v0].d[0] != 0ull) {
        g.cycles(2);
        li(c, a0, 0x00510000u);
        g.write32(request + peticion_archivo::id_archivo, c.r[v0].w[0]);
        li(c, v1, 1u);
        c.r[a1].d[0] = 0ull;
        g.write8(request, 1u);
        li(c, a0, 0x00511750u);
        g.cycles(6);
        for (;;) {
            c.r[v1].d[0] = g.read16(c.r[a0].w[0]);
            g.cycles(3);
            if (c.r[v1].d[0] == 0ull) {
                li(c, a0, c.r[a1].w[0] << 2);
                li(c, a0, c.r[a0].w[0] + c.r[a1].w[0]);
                li(c, a0, c.r[a0].w[0] << 2);
                g.cycles(7);
                li(c, v1, 0x00511750u + c.r[a0].w[0]);
                break;
            }
            li(c, a1, c.r[a1].w[0] + 1u);
            c.r[v1].d[0] = c.r[a1].sd[0] < 128ll ? 1ull : 0ull;
            g.cycles(4);
            li(c, a0, c.r[a0].w[0] + 20u);
            if (c.r[v1].d[0] != 0ull) {
                co_await g.loop(0x00154BB4u);
                continue;
            }
            c.r[v1].d[0] = 0ull;
            g.cycles(1);
            break;
        }
        g.write32(request + peticion_archivo::ranura, c.r[v1].w[0]);
        li(c, a1, g.read32(request + peticion_archivo::ranura));
        li(c, v1, 1u);
        li(c, a0, g.read32(request + peticion_archivo::id_archivo));
        g.write32(c.r[a1].w[0] + 4u, c.r[a0].w[0]);
        g.write16(c.r[a1].w[0], 1u);
        g.write8(request + peticion_archivo::terminada, 0u);
        g.cycles(7);
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_00155980: crea el nodo de 32 bytes en +948 (FUN_0034C0C0), guarda a1 en +12 y a2 en +16 del nodo, lo aplica
// con FUN_0034BFB0(nodo, +1520, +908) si a2 no es nulo y, si a1 no es nulo, llama a FUN_0034BC20(nodo, self + 1514,
// campo +12 de +1524 mas ld32(gp - 32584) * 64).
Task node_create_155980(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = static_cast<std::uint32_t>(g.arg(0));
    const std::uint64_t first = c.r[a1].d[0];
    const std::uint64_t second = c.r[a2].d[0];
    g.cycles(10);
    li(c, a0, 32u);
    co_await g.invoke(0x00100590u, 0x001559A8u);
    g.cycles(2);
    if (c.r[v0].d[0] != 0ull) {
        const std::uint32_t node = c.r[v0].w[0];
        g.write32(node + 8u, 0u);
        g.write32(node + 12u, 0u);
        g.write32(node + 16u, 0u);
        g.write8(node + 20u, 0u);
        g.write32(node + 24u, 0u);
        g.cycles(7);
        g.write32(node + 28u, 0u);
        co_await g.loop(0x001559B0u);
    }
    g.write32(object + 948u, c.r[v0].w[0]);
    g.cycles(3);
    li(c, a0, g.read32(object + 948u));
    co_await g.invoke(0x0034C0C0u, 0x001559BCu);
    li(c, v1, g.read32(object + 948u));
    g.write32(c.r[v1].w[0] + 12u, static_cast<std::uint32_t>(first));
    li(c, v1, g.read32(object + 948u));
    g.cycles(5);
    g.write32(c.r[v1].w[0] + 16u, static_cast<std::uint32_t>(second));
    if (second != 0ull) {
        li(c, a0, g.read32(object + 948u));
        li(c, a1, g.read32(object + 1520u));
        g.cycles(4);
        li(c, a2, g.read32(object + 908u));
        co_await g.invoke(0x0034BFB0u, 0x001559E0u);
    }
    g.cycles(2);
    if (first != 0ull) {
        li(c, v0, g.read32(object + 1524u));
        li(c, a1, object + 1514u);
        li(c, v1, g.read32(c.r[gp].w[0] - 32584u));
        li(c, a0, g.read32(object + 948u));
        li(c, v0, g.read32(c.r[v0].w[0] + 12u));
        li(c, v1, c.r[v1].w[0] << 6);
        g.cycles(8);
        li(c, a2, c.r[v0].w[0] + c.r[v1].w[0]);
        co_await g.invoke(0x0034BC20u, 0x00155A08u);
        g.cycles(2);
    } else {
        g.cycles(1);
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_0034B4E0: si la tabla +24 existe recorre sus ld16(+2) entradas de 768 bytes: llama al metodo +36 (tabla +12) de
// cada una con a1 y luego a FUN_001502A0(primera palabra de la entrada, puntero a una copia del float +12 de a1).
Task entries_apply_float_34b4e0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = static_cast<std::uint32_t>(g.arg(0));
    const std::uint32_t frame = c.r[sp].w[0];
    li(c, v1, g.read32(object + 24u));
    g.cycles(10);
    const std::uint64_t value = c.r[a1].d[0];
    if (c.r[v1].d[0] != 0ull) {
        c.r[v1].d[0] = g.read16(object + 2u);
        const bool any = 0 < c.r[v1].sd[0];
        g.cycles(4);
        std::uint64_t index = 0ull;
        if (any) {
            for (;;) {
                li(c, v0, g.read32(object + 24u));
                c.r[a0].d[0] = index & 65535ull;
                li(c, v1, c.r[a0].w[0] << 1);
                li(c, v1, c.r[v1].w[0] + c.r[a0].w[0]);
                const std::uint32_t offset = c.r[v1].w[0] << 8;
                li(c, a0, c.r[v0].w[0] + offset);
                const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + 12u) + 36u);
                g.cycles(10);
                c.r[a1].d[0] = value;
                co_await g.invoke(method, 0x0034B540u);
                c.f[0] = g.read32(static_cast<std::uint32_t>(value) + 12u);
                g.write32(frame + 92u, c.f[0]);
                li(c, v0, g.read32(object + 24u));
                li(c, v0, c.r[v0].w[0] + offset);
                li(c, a0, g.read32(c.r[v0].w[0]));
                g.cycles(7);
                li(c, a1, frame + 92u);
                co_await g.invoke(0x001502A0u, 0x0034B55Cu);
                c.r[v1].d[0] = g.read16(object + 2u);
                li(c, a0, static_cast<std::uint32_t>(index) + 1u);
                index = c.r[a0].d[0] & 65535ull;
                c.r[v1].d[0] = static_cast<std::int64_t>(index) < c.r[v1].sd[0] ? 1ull : 0ull;
                g.cycles(6);
                if (c.r[v1].d[0] == 0ull) break;
                co_await g.loop(0x0034B518u);
            }
            g.cycles(1);
        }
    }
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_00154430: prepara la lectura de la peticion a0 con su ranura (+64, 20 bytes en 0x511750): FUN_00314130 con
// ld32(gp - 29112) y el tamano - 1 da +76; crea un objeto de 12 bytes (FUN_00314530 con +76) en +68 y uno de 20
// bytes (FUN_00321F80 con destino +8, tamano +12, 64, 0) en +72; llama a FUN_003145A0(+68, sector +16 >> 11, 0) y a
// FUN_00314700(+68, +72), y pone la ranura en estado 3.
Task file_read_prepare_154430(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t request = static_cast<std::uint32_t>(g.arg(0));
    li(c, v0, 0x00511750u);
    li(c, a1, g.read32(request + 64u));
    li(c, v1, c.r[a1].w[0] << 2);
    li(c, a0, g.read32(c.r[gp].w[0] - 29112u));
    li(c, v1, c.r[v1].w[0] + c.r[a1].w[0]);
    li(c, v1, c.r[v1].w[0] << 2);
    const std::uint32_t slot = c.r[v0].w[0] + c.r[v1].w[0];
    li(c, v0, g.read32(slot + 4u));
    g.cycles(17);
    li(c, a1, c.r[v0].w[0] - 1u);
    co_await g.invoke(0x00314130u, 0x00154474u);
    g.write32(request + 76u, c.r[v0].w[0]);
    g.cycles(3);
    li(c, a0, 12u);
    co_await g.invoke(0x00100590u, 0x00154480u);
    g.cycles(2);
    std::uint64_t created = c.r[v0].d[0];
    if (created != 0ull) {
        li(c, a1, g.read32(request + 76u));
        g.cycles(3);
        c.r[a0].d[0] = created;
        co_await g.invoke(0x00314530u, 0x00154494u);
    }
    li(c, a0, 20u);
    g.cycles(3);
    g.write32(request + 68u, static_cast<std::uint32_t>(created));
    co_await g.invoke(0x00100590u, 0x001544A0u);
    g.cycles(2);
    created = c.r[v0].d[0];
    if (created != 0ull) {
        li(c, a2, g.read32(slot + 12u));
        c.r[a0].d[0] = created;
        li(c, a1, g.read32(slot + 8u));
        li(c, a3, 64u);
        g.cycles(6);
        c.r[t0].d[0] = 0ull;
        co_await g.invoke(0x00321F80u, 0x001544C0u);
    }
    g.write32(request + 72u, static_cast<std::uint32_t>(created));
    c.r[a2].d[0] = 0ull;
    li(c, v0, g.read32(slot + 16u));
    li(c, a0, g.read32(request + 68u));
    g.cycles(6);
    li(c, a1, c.r[v0].w[0] >> 11);
    co_await g.invoke(0x003145A0u, 0x001544D8u);
    li(c, a1, g.read32(request + 72u));
    g.cycles(3);
    li(c, a0, g.read32(request + 68u));
    co_await g.invoke(0x00314700u, 0x001544E4u);
    li(c, v1, 3u);
    g.write16(slot, 3u);
    g.cycles(8);
    co_return c.r[v0].d[0];
}

// FUN_002240F0: llama a FUN_002241C0 (a2 = a3) y luego, para cada entrada i < media palabra +16 de a0, llama a
// FUN_0014CFD0(+12 + 64*i, valor del registro +4*i de la tabla +20 del descriptor +0 mas su base +24, a2, *t0 o
// ese mismo valor si es 0, t1).
Task entries_dispatch_2240f0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t list = c.r[a0].w[0];
    const std::uint64_t arg2 = c.r[a2].d[0];
    const std::uint32_t pointer = c.r[t0].w[0];
    const std::uint64_t arg5 = c.r[t1].d[0];
    c.r[a2].d[0] = c.r[a3].d[0];
    g.cycles(15);
    co_await g.invoke(0x002241C0u, 0x0022412Cu);
    c.r[v1].d[0] = g.read16(list + 16u);
    g.cycles(4);
    if (c.r[v1].d[0] != 0ull) {
        g.cycles(2);
        for (std::uint32_t i = 0u;;) {
            li(c, v1, g.read32(list));
            li(c, v0, g.read32(list + 12u));
            li(c, a3, g.read32(pointer));
            li(c, a1, g.read32(c.r[v1].w[0] + 20u));
            li(c, a0, c.r[v0].w[0] + i * 64u);
            li(c, v0, c.r[a1].w[0] + i * 4u);
            li(c, v1, g.read32(c.r[v1].w[0] + 24u));
            li(c, v0, g.read32(c.r[v0].w[0]));
            g.cycles(10);
            li(c, a1, c.r[v1].w[0] + c.r[v0].w[0]);
            if (c.r[a3].d[0] == 0ull) {
                c.r[a3].d[0] = c.r[a1].d[0];
                g.cycles(1);
            }
            c.r[a2].d[0] = arg2;
            g.cycles(3);
            c.r[t0].d[0] = arg5;
            co_await g.invoke(0x0014CFD0u, 0x0022417Cu);
            c.r[v1].d[0] = g.read16(list + 16u);
            ++i;
            c.r[v1].d[0] = static_cast<std::uint64_t>(i) < c.r[v1].d[0] ? 1ull : 0ull;
            g.cycles(6);
            if (c.r[v1].d[0] == 0ull) {
                break;
            }
            co_await g.loop(0x00224144u);
        }
    }
    g.cycles(10);
    co_return c.r[v0].d[0];
}

// FUN_00158640: paso de la lectura segun la media palabra +0: 0 -> avanza el estado; 1 -> llama al metodo +20 del
// lector +64 (tabla en +80) con *(+60), 0, 0 y avanza; 2 -> si el metodo +24 devuelve 0 en su byte bajo llama al
// metodo +28, borra +60, llama a FUN_00136940 y pone el byte +84 en 1.
Task read_step_158640(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t request = c.r[a0].w[0];
    li(c, v1, 2u);
    const std::uint64_t self = c.r[a0].d[0];
    c.r[a0].d[0] = g.read16(request);
    g.cycles(8);
    if (c.r[a0].d[0] != c.r[v1].d[0]) {
        li(c, v1, 1u);
        g.cycles(3);
        if (c.r[a0].d[0] != c.r[v1].d[0]) {
            g.cycles(2);
            if (c.r[a0].d[0] != 0ull) {
                g.cycles(5);
                co_return c.r[v0].d[0];
            }
        } else {
            li(c, v0, g.read32(request + 60u));
            li(c, a0, request + 64u);
            std::uint32_t method = g.read32(request + 80u);
            c.r[a2].d[0] = 0ull;
            li(c, a1, g.read32(c.r[v0].w[0]));
            method = g.read32(method + 20u);
            g.cycles(8);
            c.r[a3].d[0] = 0ull;
            co_await g.invoke(method, 0x001586ACu);
        }
        c.r[v1].d[0] = g.read16(request);
        li(c, v1, c.r[v1].w[0] + 1u);
        g.cycles(4);
        g.write16(request, static_cast<std::uint16_t>(c.r[v1].w[0]));
    } else {
        std::uint32_t method = g.read32(g.read32(request + 80u) + 24u);
        g.cycles(4);
        li(c, a0, request + 64u);
        co_await g.invoke(method, 0x001586CCu);
        c.r[v1].d[0] = c.r[v0].d[0] & 255ull;
        g.cycles(3);
        if (c.r[v1].d[0] == 0ull) {
            method = g.read32(g.read32(request + 80u) + 28u);
            g.cycles(4);
            li(c, a0, request + 64u);
            co_await g.invoke(method, 0x001586E8u);
            c.r[a0].d[0] = self;
            g.cycles(3);
            g.write32(request + 60u, 0u);
            co_await g.invoke(0x00136940u, 0x001586F4u);
            li(c, v1, 1u);
            g.write8(request + 84u, 1u);
            g.cycles(2);
        }
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_00154580: destructor del lector; pone las tablas 0x004BA680/0x004BA688/0x004BA694, libera los miembros +68
// (tabla en +0), +72 (tabla en +16) y +76 (tabla en +8) con su metodo +8 (a1 = 1), llama a FUN_00136DC0(a0, 0)
// y, si la media palabra a1 es positiva, operator_delete_00100400. Devuelve a0.
Task reader_destruct_154580(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    const std::uint32_t object = static_cast<std::uint32_t>(self);
    g.cycles(7);
    if (self != 0ull) {
        li(c, v0, 0x004BA680u);
        li(c, v1, 0x004BA688u);
        g.write32(object + 56u, c.r[v0].w[0]);
        g.write32(object + 20u, c.r[v1].w[0]);
        li(c, v0, 0x004BA694u);
        g.write32(object + 36u, c.r[v0].w[0]);
        li(c, a0, g.read32(object + 68u));
        g.cycles(12);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0]) + 8u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(method, 0x001545DCu);
        }
        g.write32(object + 68u, 0u);
        li(c, a0, g.read32(object + 72u));
        g.cycles(4);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + 16u) + 8u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(method, 0x001545FCu);
        }
        g.write32(object + 72u, 0u);
        li(c, a0, g.read32(object + 76u));
        g.cycles(4);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + 8u) + 8u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(method, 0x0015461Cu);
        }
        c.r[a0].d[0] = self;
        c.r[a1].d[0] = 0ull;
        g.cycles(4);
        g.write32(object + 76u, 0u);
        co_await g.invoke(0x00136DC0u, 0x0015462Cu);
        c.r[v0].d[0] = static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int16_t>(flags)));
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            c.r[a0].d[0] = self;
            co_await g.invoke(0x00100400u, 0x00154644u);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_0025CFA0: crea dos nodos con operator_new_00100590: el de 48 bytes con FUN_00329C10(nodo, escala 1,1,1,1 en
// sp+64) y tabla 0x004BD7D0 en +32, guardado en +884; el de 64 bytes con FUN_00329B50(nodo, sp+48 en cero, sp+80
// = 0,1,0,1) y tabla 0x004BD7B0 en +32, guardado en +888. Cada uno se registra con FUN_001D8D30(a0, nodo).
Task make_nodes_884_888_25cfa0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t object = static_cast<std::uint32_t>(self);
    const std::uint32_t frame = c.r[sp].w[0];
    li(c, a0, 48u);
    g.cycles(7);
    co_await g.invoke(0x00100590u, 0x0025CFBCu);
    std::uint64_t node = c.r[v0].d[0];
    g.cycles(2);
    if (node != 0ull) {
        li(c, v0, 0x3F800000u);
        c.r[a0].d[0] = node;
        g.write32(frame + 64u, c.r[v0].w[0]);
        li(c, a1, frame + 64u);
        g.write32(frame + 68u, c.r[v0].w[0]);
        g.write32(frame + 72u, c.r[v0].w[0]);
        g.write32(frame + 76u, c.r[v0].w[0]);
        g.cycles(8);
        co_await g.invoke(0x00329C10u, 0x0025D01Cu);
        li(c, v0, 0x004BD7D0u);
        g.cycles(4);
        g.write32(static_cast<std::uint32_t>(node) + 32u, c.r[v0].w[0]);
        co_await g.loop(0x0025CFC4u);
    }
    g.write32(object + 884u, static_cast<std::uint32_t>(node));
    li(c, a1, g.read32(object + 884u));
    g.cycles(4);
    c.r[a0].d[0] = self;
    co_await g.invoke(0x001D8D30u, 0x0025CFD4u);
    g.cycles(2);
    li(c, a0, 64u);
    co_await g.invoke(0x00100590u, 0x0025CFDCu);
    node = c.r[v0].d[0];
    g.cycles(2);
    if (node != 0ull) {
        li(c, v0, 0x3F800000u);
        c.r[a0].d[0] = node;
        g.write32(frame + 84u, c.r[v0].w[0]);
        li(c, a1, frame + 48u);
        g.write32(frame + 92u, c.r[v0].w[0]);
        li(c, a2, frame + 80u);
        g.write32(frame + 80u, 0u);
        g.write32(frame + 88u, 0u);
        g.write32(frame + 48u, 0u);
        g.write32(frame + 52u, 0u);
        g.write32(frame + 56u, 0u);
        g.write32(frame + 60u, 0u);
        g.cycles(13);
        co_await g.invoke(0x00329B50u, 0x0025D060u);
        li(c, v0, 0x004BD7B0u);
        g.cycles(4);
        g.write32(static_cast<std::uint32_t>(node) + 32u, c.r[v0].w[0]);
        co_await g.loop(0x0025CFE4u);
    }
    g.write32(object + 888u, static_cast<std::uint32_t>(node));
    li(c, a1, g.read32(object + 888u));
    g.cycles(4);
    c.r[a0].d[0] = self;
    co_await g.invoke(0x001D8D30u, 0x0025CFF4u);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_00153FE0: si a1 no es nulo lo guarda como destino; con destino copia el destino en +24, lo valida con
// FUN_00127840(destino, 0x0040D738, 3), copia las medias palabras +4/+6 de la cabecera a +32/+34 y pone los datos
// (cabecera + 8) en +20. +28 = 0 si el bit 0x8000 de +34 esta puesto; si no, +28 = datos + 4 * (+32), mas 4 si
// el bit 0x4000 esta puesto. v0 queda como llego o como lo deja FUN_00127840.
Task request_bind_header_153fe0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t request = static_cast<std::uint32_t>(g.arg(0));
    g.cycles(5);
    if (c.r[a1].d[0] != 0ull) {
        g.write32(request + peticion_archivo::destino, c.r[a1].w[0]);
        g.cycles(1);
    }
    li(c, v1, g.read32(request + peticion_archivo::destino));
    g.cycles(3);
    if (c.r[v1].d[0] == 0ull) {
        g.cycles(4);
        co_return c.r[v0].d[0];
    }
    g.write32(request + 24u, c.r[v1].w[0]);
    li(c, a0, g.read32(request + peticion_archivo::destino));
    g.cycles(4);
    if (c.r[a0].d[0] != 0ull) {
        li(c, a1, 0x0040D738u);
        li(c, a2, 3u);
        g.cycles(4);
        co_await g.invoke(0x00127840u, 0x00154024u);
    }
    li(c, a1, g.read32(request + peticion_archivo::destino));
    const std::uint32_t header = c.r[a1].w[0];
    c.r[a0].d[0] = g.read16(header + 6u);
    li(c, v1, header + 8u);
    g.write16(request + 34u, static_cast<std::uint16_t>(c.r[a0].w[0]));
    c.r[a0].d[0] = g.read16(header + 4u);
    g.write16(request + 32u, static_cast<std::uint16_t>(c.r[a0].w[0]));
    g.write32(request + 20u, c.r[v1].w[0]);
    c.r[v1].d[0] = g.read16(request + 34u) & 0x8000ull;
    g.cycles(11);
    if (c.r[v1].d[0] != 0ull) {
        g.cycles(2);
        g.write32(request + 28u, 0u);
        co_await g.loop(0x00154080u);
    } else {
        c.r[a0].d[0] = g.read16(request + 32u);
        li(c, v1, g.read32(request + 20u));
        li(c, a0, c.r[a0].w[0] << 2);
        li(c, v1, c.r[v1].w[0] + c.r[a0].w[0]);
        g.write32(request + 28u, c.r[v1].w[0]);
        c.r[v1].d[0] = g.read16(request + 34u) & 0x4000ull;
        g.cycles(9);
        if (c.r[v1].d[0] == 0ull) {
            g.cycles(4);
            co_return c.r[v0].d[0];
        }
        li(c, v1, g.read32(request + 28u) + 4u);
        g.write32(request + 28u, c.r[v1].w[0]);
        g.cycles(3);
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_0025CCF0: guarda a2 en +880, copia +866 de a2 y +264 de a1, reserva +264 punteros (FUN_00100480) en +272
// y por cada uno crea un objeto de 288 bytes (FUN_00152050), lo guarda y lo copia con FUN_00151DC0(nuevo,
// entrada de a1, (+880)->+868). Al final llama a FUN_0025CFA0(a0).
Task copy_entries_25ccf0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t object = static_cast<std::uint32_t>(self);
    const std::uint32_t source = static_cast<std::uint32_t>(g.arg(1));
    const std::uint32_t owner = c.r[a2].w[0];
    g.write32(object + 880u, owner);
    c.r[v0].d[0] = g.read16(owner + 866u);
    g.write16(object + 866u, static_cast<std::uint16_t>(c.r[v0].w[0]));
    c.r[v0].d[0] = g.read16(source + 264u);
    g.write16(object + 264u, static_cast<std::uint16_t>(c.r[v0].w[0]));
    c.r[v0].d[0] = g.read16(object + 264u);
    li(c, a0, c.r[v0].w[0] << 2);
    g.cycles(17);
    co_await g.invoke(0x00100480u, 0x0025CD34u);
    g.write32(object + 272u, c.r[v0].w[0]);
    c.r[v0].d[0] = g.read16(object + 264u);
    g.cycles(5);
    if (c.r[v0].sd[0] > 0) {
        std::uint64_t index = 0ull;
        std::uint64_t offset = 0ull;
        g.cycles(1);
        bool again;
        do {
            g.cycles(2);
            li(c, a0, 288u);
            co_await g.invoke(0x00100590u, 0x0025CD54u);
            const std::uint64_t entry = c.r[v0].d[0];
            g.cycles(2);
            if (entry != 0ull) {
                g.cycles(2);
                c.r[a0].d[0] = entry;
                co_await g.invoke(0x00152050u, 0x0025CD64u);
                g.cycles(1);
            }
            const std::uint32_t step = static_cast<std::uint32_t>(offset);
            li(c, v0, g.read32(object + 272u) + step);
            g.write32(c.r[v0].w[0], static_cast<std::uint32_t>(entry));
            li(c, a0, g.read32(object + 272u));
            li(c, v1, g.read32(source + 272u));
            li(c, v0, g.read32(object + 880u));
            li(c, a0, c.r[a0].w[0] + step);
            li(c, v1, c.r[v1].w[0] + step);
            li(c, a1, g.read32(c.r[v1].w[0]));
            li(c, a2, g.read32(c.r[v0].w[0] + 868u));
            g.cycles(12);
            li(c, a0, g.read32(c.r[a0].w[0]));
            co_await g.invoke(0x00151DC0u, 0x0025CD98u);
            c.r[v0].d[0] = g.read16(object + 264u);
            index = word(static_cast<std::uint32_t>(index) + 1u);
            c.r[v0].d[0] = static_cast<std::int64_t>(index) < c.r[v0].sd[0] ? 1ull : 0ull;
            g.cycles(5);
            again = c.r[v0].d[0] != 0ull;
            offset = word(static_cast<std::uint32_t>(offset) + 4u);
            if (again) {
                co_await g.loop(0x0025CD4Cu);
            }
        } while (again);
        g.cycles(1);
    }
    g.cycles(2);
    c.r[a0].d[0] = self;
    co_await g.invoke(0x0025CFA0u, 0x0025CDB8u);
    g.cycles(8);
    co_return c.r[v0].d[0];
}

// FUN_001BA160: crea un lector de 36 bytes (FUN_00154D40, tabla 0x004BA650) en +4, abre el archivo 6058 (metodo
// +12), reserva su tamano (metodo +32, FUN_00100480) en +0, lo lee (metodo +20 con a2 = a3 = 0), espera mientras
// el metodo +24 devuelva distinto de cero y termina con el metodo +28. Devuelve lo que deja este ultimo.
Task load_file6058_1ba160(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = static_cast<std::uint32_t>(g.arg(0));
    li(c, a0, 36u);
    g.cycles(7);
    co_await g.invoke(0x00100590u, 0x001BA17Cu);
    const std::uint64_t reader = c.r[v0].d[0];
    g.cycles(2);
    if (reader != 0ull) {
        const std::uint32_t at = static_cast<std::uint32_t>(reader);
        g.cycles(2);
        c.r[a0].d[0] = reader;
        co_await g.invoke(0x00154D40u, 0x001BA21Cu);
        li(c, v0, 0x004BA650u);
        g.write32(at + 16u, c.r[v0].w[0]);
        g.write32(at + 20u, 0u);
        g.write32(at + 24u, 0u);
        g.write32(at + 28u, 0u);
        g.write16(at + 32u, 0u);
        g.cycles(9);
        g.write16(at + 34u, 0u);
        co_await g.loop(0x001BA184u);
    }
    g.write32(object + 4u, static_cast<std::uint32_t>(reader));
    li(c, a0, g.read32(object + 4u));
    std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + 16u) + 12u);
    g.cycles(6);
    li(c, a1, 6058u);
    co_await g.invoke(method, 0x001BA19Cu);
    li(c, a0, g.read32(object + 4u));
    method = g.read32(g.read32(c.r[a0].w[0] + 16u) + 32u);
    g.cycles(5);
    co_await g.invoke(method, 0x001BA1B0u);
    g.cycles(2);
    c.r[a0].d[0] = c.r[v0].d[0];
    co_await g.invoke(0x00100480u, 0x001BA1B8u);
    g.write32(object, c.r[v0].w[0]);
    c.r[a2].d[0] = 0ull;
    li(c, a0, g.read32(object + 4u));
    li(c, a1, g.read32(object));
    method = g.read32(g.read32(c.r[a0].w[0] + 16u) + 20u);
    g.cycles(8);
    c.r[a3].d[0] = 0ull;
    co_await g.invoke(method, 0x001BA1D8u);
    bool again;
    do {
        li(c, a0, g.read32(object + 4u));
        method = g.read32(g.read32(c.r[a0].w[0] + 16u) + 24u);
        g.cycles(5);
        co_await g.invoke(method, 0x001BA1ECu);
        g.cycles(3);
        again = c.r[v0].d[0] != 0ull;
        if (again) {
            co_await g.loop(0x001BA1D8u);
        }
    } while (again);
    li(c, a0, g.read32(object + 4u));
    method = g.read32(g.read32(c.r[a0].w[0] + 16u) + 28u);
    g.cycles(5);
    co_await g.invoke(method, 0x001BA20Cu);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_00156580: si el metodo +32 de la tabla +16 del objeto +256 devuelve 0, marca con byte 1 en +57 las entradas
// de 64 bytes indicadas por las palabras gp-32612 y gp-32608 de la lista +12 de +1524 (la segunda va a
// FUN_0014CB60), y tambien +956; despues reparte (a1, a2) a +952 (metodo +32 de la tabla +12), FUN_0014F5C0,
// +968 (metodo +120 de la tabla +276) y +972 (metodo +116 de la tabla +16). Devuelve v0 del ultimo llamado.
Task dispatch_update_156580(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t arg1 = g.arg(1);
    const std::uint64_t arg2 = g.arg(2);
    const std::uint32_t object = static_cast<std::uint32_t>(self);
    li(c, a0, g.read32(object + 256u));
    std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + 16u) + 32u);
    g.cycles(12);
    co_await g.invoke(method, 0x001565B0u);
    g.cycles(2);
    if (c.r[v0].d[0] == 0ull) {
        li(c, v0, g.read32(object + 1524u));
        li(c, a0, 1u);
        li(c, v1, g.read32(c.r[gp].w[0] - 32612u));
        c.r[a1].d[0] = arg1;
        li(c, v0, g.read32(c.r[v0].w[0] + 12u));
        li(c, v1, c.r[v1].w[0] << 6);
        li(c, v0, c.r[v0].w[0] + c.r[v1].w[0]);
        g.write8(c.r[v0].w[0] + 57u, static_cast<std::uint8_t>(c.r[a0].w[0]));
        li(c, v0, g.read32(object + 1524u));
        li(c, v1, g.read32(c.r[gp].w[0] - 32608u));
        li(c, v0, g.read32(c.r[v0].w[0] + 12u));
        li(c, v1, c.r[v1].w[0] << 6);
        g.cycles(14);
        li(c, a0, c.r[v0].w[0] + c.r[v1].w[0]);
        co_await g.invoke(0x0014CB60u, 0x001565F0u);
        li(c, v1, g.read32(object + 956u));
        g.cycles(3);
        if (c.r[v1].d[0] != 0ull) {
            li(c, v0, 1u);
            g.write8(c.r[v1].w[0] + 57u, static_cast<std::uint8_t>(c.r[v0].w[0]));
            li(c, a0, g.read32(object + 956u));
            g.cycles(5);
            c.r[a1].d[0] = arg1;
            co_await g.invoke(0x0014CB60u, 0x00156610u);
        }
        li(c, a0, g.read32(object + 952u));
        g.cycles(3);
        if (c.r[a0].d[0] != 0ull) {
            method = g.read32(g.read32(c.r[a0].w[0] + 12u) + 32u);
            c.r[a1].d[0] = arg1;
            g.cycles(5);
            c.r[a2].d[0] = arg2;
            co_await g.invoke(method, 0x00156630u);
        }
        c.r[a0].d[0] = self;
        c.r[a1].d[0] = arg1;
        g.cycles(4);
        c.r[a2].d[0] = arg2;
        co_await g.invoke(0x0014F5C0u, 0x00156640u);
        li(c, a0, g.read32(object + 968u));
        g.cycles(3);
        if (c.r[a0].d[0] != 0ull) {
            method = g.read32(g.read32(c.r[a0].w[0] + 276u) + 120u);
            c.r[a1].d[0] = arg1;
            g.cycles(5);
            c.r[a2].d[0] = arg2;
            co_await g.invoke(method, 0x00156660u);
        }
        li(c, a0, g.read32(object + 972u));
        g.cycles(3);
        if (c.r[a0].d[0] != 0ull) {
            method = g.read32(g.read32(c.r[a0].w[0] + 16u) + 116u);
            c.r[a1].d[0] = arg1;
            g.cycles(5);
            c.r[a2].d[0] = arg2;
            co_await g.invoke(method, 0x00156680u);
        }
    }
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_00155A50: busca en la lista +916 (FUN_0034B6C0) el byte bajo de a1 y guarda el nodo en +952 (si no esta, en
// la lista +948 y despues la clave de gp-32588); con el byte alto: si es menor que 9 guarda en +956 el resultado de
// FUN_0034B5A0(+916), si no, la entrada de 64 bytes (byte alto - 9) de la lista +12 del objeto +28 de +948.
Task select_entries_155a50(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t key = g.arg(1) & 65535ull;
    const std::uint32_t object = static_cast<std::uint32_t>(self);
    const std::uint32_t frame = c.r[sp].w[0];
    c.r[v0].d[0] = g.arg(1) & 255ull;
    g.write16(frame + 62u, static_cast<std::uint16_t>(c.r[v0].w[0]));
    li(c, a0, object + 916u);
    g.cycles(11);
    li(c, a1, frame + 62u);
    co_await g.invoke(0x0034B6C0u, 0x00155A7Cu);
    g.write32(object + 952u, c.r[v0].w[0]);
    li(c, v1, g.read32(object + 952u));
    g.cycles(4);
    if (c.r[v1].d[0] == 0ull) {
        li(c, a0, g.read32(object + 948u));
        g.cycles(3);
        if (c.r[a0].d[0] != 0ull) {
            g.cycles(2);
            li(c, a1, frame + 62u);
            co_await g.invoke(0x0034B6C0u, 0x00155AA0u);
            g.write32(object + 952u, c.r[v0].w[0]);
            g.cycles(1);
        }
    }
    li(c, v1, g.read32(object + 952u));
    g.cycles(3);
    if (c.r[v1].d[0] == 0ull) {
        li(c, a0, object + 916u);
        g.cycles(3);
        li(c, a1, c.r[gp].w[0] - 32588u);
        co_await g.invoke(0x0034B6C0u, 0x00155B18u);
        g.cycles(2);
        g.write32(object + 952u, c.r[v0].w[0]);
        co_await g.loop(0x00155AB0u);
    }
    c.r[v1].d[0] = (key >> 8) & 255ull;
    g.write16(frame + 60u, static_cast<std::uint16_t>(c.r[v1].w[0]));
    c.r[a0].d[0] = g.read16(frame + 60u);
    c.r[v1].d[0] = c.r[a0].sd[0] < 9ll ? 1ull : 0ull;
    g.cycles(7);
    if (c.r[v1].d[0] != 0ull) {
        li(c, a0, object + 916u);
        g.cycles(3);
        li(c, a1, frame + 60u);
        co_await g.invoke(0x0034B5A0u, 0x00155B2Cu);
        g.cycles(2);
        g.write32(object + 956u, c.r[v0].w[0]);
        co_await g.loop(0x00155B04u);
    } else {
        li(c, v1, g.read32(object + 948u));
        g.cycles(3);
        if (c.r[v1].d[0] == 0ull) {
            g.cycles(5);
            co_return c.r[v0].d[0];
        }
        li(c, v1, g.read32(c.r[v1].w[0] + 28u));
        li(c, a0, c.r[a0].w[0] - 9u);
        g.cycles(4);
        c.r[a0].d[0] = c.r[a0].d[0] & 65535ull;
        if (c.r[v1].d[0] != 0ull) {
            li(c, v1, g.read32(c.r[v1].w[0] + 12u));
            li(c, a0, c.r[a0].w[0] << 6);
            g.cycles(5);
            li(c, v1, c.r[v1].w[0] + c.r[a0].w[0]);
        } else {
            c.r[v1].d[0] = 0ull;
            g.cycles(1);
        }
        g.write32(object + 956u, c.r[v1].w[0]);
        g.cycles(1);
    }
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_001580A0: constructor; si la media palabra a1 no es cero prepara las bases virtuales (+880 = self + 1696,
// +256 = self + 1760, FUN_00322CE0 y FUN_0013EF40), llama a FUN_001500E0(self, 0), pone las tablas
// 0x004BA700/0x004BA748/0x004BA768 en +276/+432/+760 y 0x004BA7B0 en la base virtual, inicia +984 con
// FUN_001020B0 (6 elementos de 88 bytes), carga dos matrices identidad parciales en +1552 y +1648 y llama a
// FUN_00157FB0(self). Devuelve self.
Task construct_1580a0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t object = static_cast<std::uint32_t>(self);
    c.r[v0].d[0] = static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int16_t>(g.arg(1))));
    g.cycles(9);
    if (c.r[v0].d[0] != 0ull) {
        li(c, a0, object + 1696u);
        li(c, v0, object + 1760u);
        g.write32(object + 880u, c.r[a0].w[0]);
        g.cycles(5);
        g.write32(object + 256u, c.r[v0].w[0]);
        co_await g.invoke(0x00322CE0u, 0x001581ACu);
        g.cycles(2);
        li(c, a0, object + 1760u);
        co_await g.invoke(0x0013EF40u, 0x001581B4u);
        g.cycles(2);
        c.r[a0].d[0] = self;
        co_await g.loop(0x001580C8u);
    } else {
        c.r[a0].d[0] = self;
        g.cycles(1);
    }
    g.cycles(2);
    c.r[a1].d[0] = 0ull;
    co_await g.invoke(0x001500E0u, 0x001580D0u);
    li(c, v0, 0x004BA700u);
    li(c, t2, 0x004BA748u);
    g.write32(object + 276u, c.r[v0].w[0]);
    li(c, t1, 0x004BA768u);
    li(c, t3, g.read32(object + 256u));
    g.cycles(12);
    li(c, v1, object + 1760u);
    li(c, v0, 1u);
    li(c, a0, object + 984u);
    li(c, a1, 0x001581D0u);
    li(c, a2, 0x00155000u);
    li(c, a3, 88u);
    g.write32(c.r[t3].w[0] + 16u, 0x004BA7B0u);
    li(c, t0, 6u);
    g.write32(object + 432u, c.r[t2].w[0]);
    g.write32(object + 760u, c.r[t1].w[0]);
    li(c, t1, g.read32(object + 256u));
    li(c, v1, c.r[v1].w[0] - c.r[t1].w[0]);
    g.write32(c.r[t1].w[0] + 20u, c.r[v1].w[0]);
    g.write8(object + 888u, 1u);
    g.write32(object + 924u, 0u);
    g.write32(object + 928u, 0u);
    g.write32(object + 932u, 0u);
    g.write8(object + 936u, 0u);
    g.write32(object + 940u, 0u);
    g.cycles(21);
    g.write32(object + 944u, 0u);
    co_await g.invoke(0x001020B0u, 0x00158154u);
    li(c, v0, 0x3F800000u);
    for (std::uint32_t offset = 1552u; offset < 1564u; offset += 4u) {
        g.write32(object + offset, 0u);
    }
    g.write32(object + 1564u, c.r[v0].w[0]);
    for (std::uint32_t offset = 1648u; offset < 1660u; offset += 4u) {
        g.write32(object + offset, 0u);
    }
    g.write32(object + 1660u, c.r[v0].w[0]);
    for (std::uint32_t offset = 1664u; offset < 1676u; offset += 4u) {
        g.write32(object + offset, 0u);
    }
    c.r[a0].d[0] = self;
    g.cycles(15);
    g.write32(object + 1676u, c.r[v0].w[0]);
    co_await g.invoke(0x00157FB0u, 0x00158190u);
    g.cycles(2);
    c.r[v0].d[0] = self;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_002241C0: si *a2 no es cero copia a un bloque nuevo (FUN_00100480 y FUN_00124C08) los *a2 bytes de a1, lo
// guarda en +4 y marca el bit 0x8000 de +18; si no, +4 = a1. Crea el lector de 36 bytes +0 (FUN_00154D40, tabla
// 0x004BA650), lo enlaza al bloque con FUN_00153FE0, copia su cuenta +32 a +16 y crea en +12 la tabla de esa cuenta
// de entradas de 64 bytes (FUN_00100480 y FUN_001022A0 con 0x0014D5C0/0x0014D560).
Task reader_create_2241c0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t size_ptr = g.arg(2);
    const std::uint32_t object = static_cast<std::uint32_t>(self);
    std::uint64_t data = g.arg(1);
    li(c, a0, g.read32(static_cast<std::uint32_t>(size_ptr)));
    g.cycles(11);
    if (c.r[a0].d[0] != 0ull) {
        g.cycles(2);
        co_await g.invoke(0x00100480u, 0x00224248u);
        g.write32(object + 4u, c.r[v0].w[0]);
        li(c, a2, g.read32(static_cast<std::uint32_t>(size_ptr)));
        li(c, a0, g.read32(object + 4u));
        g.cycles(5);
        c.r[a1].d[0] = data;
        co_await g.invoke(0x00124C08u, 0x0022425Cu);
        c.r[v0].d[0] = g.read16(object + 18u);
        data = word(g.read32(object + 4u));
        c.r[v0].d[0] = c.r[v0].d[0] | 32768ull;
        g.cycles(5);
        g.write16(object + 18u, static_cast<std::uint16_t>(c.r[v0].w[0]));
        co_await g.loop(0x002241F0u);
    } else {
        g.write32(object + 4u, static_cast<std::uint32_t>(data));
        g.cycles(1);
    }
    g.cycles(2);
    li(c, a0, 36u);
    co_await g.invoke(0x00100590u, 0x002241F8u);
    g.cycles(2);
    const std::uint64_t reader = c.r[v0].d[0];
    if (reader != 0ull) {
        g.cycles(2);
        c.r[a0].d[0] = reader;
        co_await g.invoke(0x00154D40u, 0x00224278u);
        const std::uint32_t base = static_cast<std::uint32_t>(reader);
        li(c, v0, 0x004BA650u);
        g.write32(base + 16u, c.r[v0].w[0]);
        g.write32(base + 20u, 0u);
        g.write32(base + 24u, 0u);
        g.write32(base + 28u, 0u);
        g.write16(base + 32u, 0u);
        g.cycles(9);
        g.write16(base + 34u, 0u);
        co_await g.loop(0x00224200u);
    }
    g.write32(object, static_cast<std::uint32_t>(reader));
    li(c, a0, g.read32(object));
    g.cycles(4);
    c.r[a1].d[0] = data;
    co_await g.invoke(0x00153FE0u, 0x00224210u);
    li(c, v0, g.read32(object));
    c.r[v0].d[0] = g.read16(c.r[v0].w[0] + 32u);
    g.write16(object + 16u, static_cast<std::uint16_t>(c.r[v0].w[0]));
    const std::uint64_t count = g.read16(object + 16u);
    li(c, v0, static_cast<std::uint32_t>(count) << 6);
    g.cycles(8);
    li(c, a0, c.r[v0].w[0] + 16u);
    co_await g.invoke(0x00100480u, 0x00224230u);
    g.cycles(2);
    std::uint64_t table = c.r[v0].d[0];
    if (table != 0ull) {
        li(c, a1, 0x0014D5C0u);
        li(c, a2, 0x0014D560u);
        c.r[t0].d[0] = count;
        c.r[a0].d[0] = table;
        g.cycles(9);
        li(c, a3, 64u);
        co_await g.invoke(0x001022A0u, 0x002242C0u);
        g.cycles(2);
        table = c.r[v0].d[0];
        co_await g.loop(0x00224238u);
    }
    g.cycles(2);
    g.write32(object + 12u, static_cast<std::uint32_t>(table));
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_001570F0: destructor con tablas 0x004CD060/0x004CD084/0x004CD0A4/0x004CD0B8 en +16/+176/+456/+552; llama al
// metodo +12 de la tabla +16, a FUN_003292D0(self + 608, -1), destruye +544 (FUN_00327EE0, tabla 0x004BA7F0) y +448
// (FUN_00327B30, tabla 0x004BA810) si existen, llama a FUN_003190F0(self + 32, 0), pone la tabla base 0x004B99F0,
// llama a su metodo +12 y libera self si la media palabra a1 es positiva.
Task destruct_001570F0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    const std::uint32_t object = static_cast<std::uint32_t>(self);
    g.cycles(7);
    if (self != 0ull) {
        li(c, v1, 0x004CD060u);
        li(c, v0, 0x004CD084u);
        g.write32(object + 16u, c.r[v1].w[0]);
        g.write32(object + 176u, c.r[v0].w[0]);
        li(c, v1, 0x004CD0A4u);
        li(c, v0, 0x004CD0B8u);
        g.write32(object + 456u, c.r[v1].w[0]);
        g.write32(object + 552u, c.r[v0].w[0]);
        std::uint32_t method = g.read32(g.read32(object + 16u) + 12u);
        g.cycles(16);
        co_await g.invoke(method, 0x0015714Cu);
        li(c, a0, object + 608u);
        g.cycles(3);
        c.r[a1].d[0] = 0xFFFFFFFFFFFFFFFFull;
        co_await g.invoke(0x003292D0u, 0x00157158u);
        li(c, a0, object + 544u);
        g.cycles(3);
        if (c.r[a0].d[0] != 0ull) {
            li(c, v0, 0x004BA7F0u);
            c.r[a1].d[0] = 0ull;
            g.cycles(5);
            g.write32(object + 552u, c.r[v0].w[0]);
            co_await g.invoke(0x00327EE0u, 0x001571D4u);
            g.cycles(2);
            li(c, a0, object + 448u);
            co_await g.loop(0x00157168u);
        } else {
            li(c, a0, object + 448u);
            g.cycles(1);
        }
        g.cycles(2);
        if (c.r[a0].d[0] != 0ull) {
            li(c, v0, 0x004BA810u);
            c.r[a1].d[0] = 0ull;
            g.cycles(5);
            g.write32(object + 456u, c.r[v0].w[0]);
            co_await g.invoke(0x00327B30u, 0x001571F0u);
            g.cycles(2);
            li(c, a0, object + 32u);
            co_await g.loop(0x00157174u);
        } else {
            li(c, a0, object + 32u);
            g.cycles(1);
        }
        g.cycles(2);
        c.r[a1].d[0] = 0ull;
        co_await g.invoke(0x003190F0u, 0x0015717Cu);
        g.cycles(2);
        li(c, v0, 0x004B99F0u);
        g.write32(object + 16u, c.r[v0].w[0]);
        method = g.read32(g.read32(object + 16u) + 12u);
        g.cycles(7);
        c.r[a0].d[0] = self;
        co_await g.invoke(method, 0x001571A0u);
        c.r[v0].d[0] = static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int16_t>(flags)));
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            c.r[a0].d[0] = self;
            co_await g.invoke(0x00100400u, 0x001571B8u);
        }
    }
    g.cycles(2);
    c.r[v0].d[0] = self;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_00157E90: si la media palabra +886 no es 255 y el byte +884 esta puesto, libera con FUN_00100380 los bloques
// propios pedidos: a1 -> +900 (marca +976), a2 -> +904 (+977), t0 -> +964 (+981), t1 -> +928 (+978) y
// t2 -> +932 (+979); borra la marca y el campo.
Task release_buffers_00157E90(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = static_cast<std::uint32_t>(g.arg(0));
    struct Buffer { std::uint64_t wanted; std::uint32_t mark; std::uint32_t field; std::uint32_t back; };
    const Buffer buffers[5] = {
        {c.r[a1].d[0], 976u, 900u, 0x00157EF8u}, {c.r[a2].d[0], 977u, 904u, 0x00157F1Cu},
        {c.r[t0].d[0], 981u, 964u, 0x00157F40u}, {c.r[t1].d[0], 978u, 928u, 0x00157F64u},
        {c.r[t2].d[0], 979u, 932u, 0x00157F88u}};
    li(c, v1, 255u);
    c.r[a0].d[0] = g.read16(object + 886u);
    g.cycles(15);
    if (c.r[a0].d[0] != c.r[v1].d[0]) {
        c.r[v1].d[0] = g.read8(object + 884u);
        g.cycles(3);
        if (c.r[v1].d[0] != 0ull) {
            for (std::uint32_t i = 0u; i < 5u; ++i) {
                const Buffer &b = buffers[i];
                g.cycles(2);
                if (b.wanted != 0ull) {
                    c.r[v1].d[0] = g.read8(object + b.mark);
                    g.cycles(3);
                    if (c.r[v1].d[0] != 0ull) {
                        g.write8(object + b.mark, 0u);
                        g.cycles(3);
                        li(c, a0, g.read32(object + b.field));
                        co_await g.invoke(0x00100380u, b.back);
                        g.write32(object + b.field, 0u);
                        g.cycles(1);
                    }
                }
            }
        }
    }
    g.cycles(8);
    co_return c.r[v0].d[0];
}

// FUN_002632E0: llama a FUN_002B7520(0x00527570, a0 ? a0 + 32 : 0); sin a1 toma el contexto +12 de FUN_001363C0;
// segun el tipo (+4) 0, 1 o 2 pide FUN_003219E0(contexto +208, 1/2/0) y llama a FUN_00321C40(resultado, a0 ? a0 + 32
// : 0, campo +16 de su tabla); termina con FUN_0032E880(a0, 0, 0) (con otro tipo solo hace esa ultima llamada).
Task bind_resource_2632e0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    std::uint64_t owner = c.r[a1].d[0];
    const std::uint32_t object = static_cast<std::uint32_t>(self);
    g.cycles(9);
    c.r[a1].d[0] = self;
    if (self != 0ull) {
        li(c, a1, object + 32u);
        g.cycles(1);
    }
    li(c, a0, 0x00527570u);
    g.cycles(3);
    co_await g.invoke(0x002B7520u, 0x00263314u);
    g.cycles(2);
    if (owner == 0ull) {
        g.cycles(2);
        co_await g.invoke(0x001363C0u, 0x002633F0u);
        g.cycles(2);
        owner = word(g.read32(c.r[v0].w[0] + 12u));
        co_await g.loop(0x0026331Cu);
    }
    li(c, v1, g.read32(object + 4u));
    li(c, v0, 2u);
    g.cycles(4);
    std::uint32_t pick = 0u;
    std::uint32_t back_pick = 0x002633C0u;
    std::uint32_t back_bind = 0x002633D0u;
    std::uint32_t tail = 0u;
    if (c.r[v1].d[0] != c.r[v0].d[0]) {
        li(c, v0, 1u);
        g.cycles(3);
        if (c.r[v1].d[0] != c.r[v0].d[0]) {
            g.cycles(2);
            if (c.r[v1].d[0] != 0ull) {
                g.cycles(2);
                c.r[a0].d[0] = self;
                c.r[a1].d[0] = 0ull;
                g.cycles(3);
                c.r[a2].d[0] = 0ull;
                co_await g.invoke(0x0032E880u, 0x002633E0u);
                g.cycles(7);
                co_return c.r[v0].d[0];
            }
            pick = 1u;
            back_pick = 0x00263360u;
            back_bind = 0x00263370u;
        } else {
            pick = 2u;
            back_pick = 0x00263390u;
            back_bind = 0x002633A0u;
        }
        tail = 2u;
    }
    g.cycles(2);
    std::uint64_t target = self;
    if (self != 0ull) {
        target = word(object + 32u);
        g.cycles(1);
    }
    li(c, a0, g.read32(static_cast<std::uint32_t>(owner) + 208u));
    g.cycles(3);
    li(c, a1, pick);
    co_await g.invoke(0x003219E0u, back_pick);
    li(c, a0, g.read32(c.r[v0].w[0]));
    li(c, a2, g.read32(c.r[a0].w[0] + 16u));
    g.cycles(4);
    c.r[a1].d[0] = target;
    co_await g.invoke(0x00321C40u, back_bind);
    g.cycles(tail);
    c.r[a0].d[0] = self;
    g.cycles(1);
    c.r[a1].d[0] = 0ull;
    g.cycles(3);
    c.r[a2].d[0] = 0ull;
    co_await g.invoke(0x0032E880u, 0x002633E0u);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_001572D0: destructor en cascada: pone las tablas 0x004CA960/0x004CA984/0x004CA9A4/0x004CA9B8 y llama al metodo
// +12 de +16, despues las tablas 0x004CD060/0x004CD084/0x004CD0A4/0x004CD0B8 con el mismo metodo; FUN_003292D0(+608,
// -1), destruye +544 (tabla 0x004BA7F0, FUN_00327EE0) y +448 (tabla 0x004BA810, FUN_00327B30), FUN_003190F0(+32, 0),
// pone la tabla base 0x004B99F0 con su metodo +12 y libera self si la media palabra a1 es positiva.
Task destruct_001572D0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    const std::uint32_t object = static_cast<std::uint32_t>(self);
    const auto put = [&](std::uint32_t t16, std::uint32_t t176, std::uint32_t t456, std::uint32_t t552) {
        li(c, v1, t16);
        li(c, v0, t176);
        g.write32(object + 16u, c.r[v1].w[0]);
        g.write32(object + 176u, c.r[v0].w[0]);
        li(c, v1, t456);
        li(c, v0, t552);
        g.write32(object + 456u, c.r[v1].w[0]);
        g.write32(object + 552u, c.r[v0].w[0]);
    };
    g.cycles(7);
    if (self != 0ull) {
        put(0x004CA960u, 0x004CA984u, 0x004CA9A4u, 0x004CA9B8u);
        std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + 16u) + 12u);
        g.cycles(16);
        co_await g.invoke(method, 0x0015732Cu);
        g.cycles(2);
        put(0x004CD060u, 0x004CD084u, 0x004CD0A4u, 0x004CD0B8u);
        method = g.read32(g.read32(object + 16u) + 12u);
        g.cycles(16);
        c.r[a0].d[0] = self;
        co_await g.invoke(method, 0x00157374u);
        li(c, a0, object + 608u);
        g.cycles(3);
        c.r[a1].d[0] = 0xFFFFFFFFFFFFFFFFull;
        co_await g.invoke(0x003292D0u, 0x00157380u);
        li(c, a0, object + 544u);
        g.cycles(3);
        if (c.r[a0].d[0] != 0ull) {
            li(c, v0, 0x004BA7F0u);
            c.r[a1].d[0] = 0ull;
            g.cycles(5);
            g.write32(object + 552u, c.r[v0].w[0]);
            co_await g.invoke(0x00327EE0u, 0x001573FCu);
            g.cycles(2);
            li(c, a0, object + 448u);
            co_await g.loop(0x00157390u);
        } else {
            li(c, a0, object + 448u);
            g.cycles(1);
        }
        g.cycles(2);
        if (c.r[a0].d[0] != 0ull) {
            li(c, v0, 0x004BA810u);
            c.r[a1].d[0] = 0ull;
            g.cycles(5);
            g.write32(object + 456u, c.r[v0].w[0]);
            co_await g.invoke(0x00327B30u, 0x00157418u);
            g.cycles(2);
            li(c, a0, object + 32u);
            co_await g.loop(0x0015739Cu);
        } else {
            li(c, a0, object + 32u);
            g.cycles(1);
        }
        g.cycles(2);
        c.r[a1].d[0] = 0ull;
        co_await g.invoke(0x003190F0u, 0x001573A4u);
        g.cycles(2);
        li(c, v0, 0x004B99F0u);
        g.write32(object + 16u, c.r[v0].w[0]);
        method = g.read32(g.read32(object + 16u) + 12u);
        g.cycles(7);
        c.r[a0].d[0] = self;
        co_await g.invoke(method, 0x001573C8u);
        c.r[v0].d[0] = static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int16_t>(flags)));
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            c.r[a0].d[0] = self;
            co_await g.invoke(0x00100400u, 0x001573E0u);
        }
    }
    g.cycles(2);
    c.r[v0].d[0] = self;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_00154D90: recorre los 6 canales de 88 bytes desde +1048; si alguno tiene el byte de inicio puesto o su metodo
// +24 (tabla +16) da distinto de 0 devuelve 0; si no devuelve 1 cuando FUN_0013EE30(+256) da 0 o 3 y 0 si no.
Task channels_ready_154d90(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = c.r[a0].w[0];
    std::uint64_t index = 0ull;
    g.cycles(6);
    for (;;) {
        c.r[v1].d[0] = index & 65535ull;
        li(c, v0, static_cast<std::uint32_t>(object + c.r[v1].w[0] * 88u));
        li(c, a0, c.r[v0].w[0] + 1048u);
        c.r[v0].d[0] = g.read8(c.r[v0].w[0] + 1048u);
        g.cycles(11);
        if (c.r[v0].d[0] != 0ull) {
            g.cycles(2);
            li(c, v0, 1u);
        } else {
            const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + 16u) + 24u);
            g.cycles(4);
            co_await g.invoke(method, 0x00154DECu);
        }
        c.r[v0].d[0] = c.r[v0].d[0] & 255ull;
        g.cycles(3);
        if (c.r[v0].d[0] != 0ull) {
            c.r[v0].d[0] = 0ull;
            g.cycles(2);
            break;
        }
        li(c, v0, static_cast<std::uint32_t>(index) + 1u);
        index = c.r[v0].d[0] & 65535ull;
        c.r[v0].d[0] = static_cast<std::int64_t>(index) < 6ll ? 1ull : 0ull;
        g.cycles(5);
        if (c.r[v0].d[0] != 0ull) {
            co_await g.loop(0x00154DA8u);
            continue;
        }
        li(c, a0, g.read32(object + 256u));
        g.cycles(3);
        co_await g.invoke(0x0013EE30u, 0x00154E18u);
        li(c, v1, 3u);
        g.cycles(3);
        if (c.r[v0].d[0] != c.r[v1].d[0]) {
            g.cycles(2);
            if (c.r[v0].d[0] != 0ull) {
                g.cycles(2);
                c.r[v0].d[0] = 0ull;
                g.cycles(2);
                break;
            }
        }
        c.r[v0].d[0] = 1ull;
        g.cycles(2);
        g.cycles(2);
        break;
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_00274C80: valida la cabecera de una imagen: firma "TIM2" (1) o "CLT2" (2) segun los cuatro primeros bytes
// (con el corto circuito del original) y version +4 = 3, o 4 con formato +5 igual a 0 o 1; si falla reporta el
// error con FUN_00125FC8 y devuelve 0.
Task tim2_check_header_00274C80(Guest &g) {
    Cpu &c = *g.c;
    li(c, t1, 84u);
    c.r[a1].d[0] = g.read8(c.r[a0].w[0]);
    g.cycles(6);
    bool clut = false;
    bool tim = true;
    if (c.r[a1].d[0] != c.r[t1].d[0]) {
        c.r[a2].d[0] = g.read8(c.r[a0].w[0] + 1u);
        li(c, v0, 73u);
        g.cycles(4);
        if (c.r[a2].d[0] != c.r[v0].d[0]) {
            c.r[a3].d[0] = g.read8(c.r[a0].w[0] + 2u);
            li(c, v0, 77u);
            g.cycles(4);
            if (c.r[a3].d[0] != c.r[v0].d[0]) {
                c.r[t0].d[0] = g.read8(c.r[a0].w[0] + 3u);
                li(c, v1, 50u);
                g.cycles(4);
                if (c.r[t0].d[0] != c.r[v1].d[0]) {
                    tim = false;
                    li(c, v0, 67u);
                    g.cycles(3);
                    if (c.r[a1].d[0] == c.r[v0].d[0]) {
                        clut = true;
                    } else {
                        li(c, v0, 76u);
                        g.cycles(3);
                        if (c.r[a2].d[0] == c.r[v0].d[0]) {
                            clut = true;
                        } else {
                            g.cycles(2);
                            if (c.r[a3].d[0] == c.r[t1].d[0]) {
                                clut = true;
                            } else {
                                g.cycles(2);
                                if (c.r[t0].d[0] == c.r[v1].d[0]) {
                                    clut = true;
                                }
                            }
                        }
                    }
                    if (!clut) {
                        li(c, a0, 0x00470000u);
                        g.cycles(3);
                        li(c, a0, c.r[a0].w[0] - 3712u);
                        co_await g.invoke(0x00125FC8u, 0x00274D04u);
                        g.cycles(2);
                        c.r[v0].d[0] = 0ull;
                        g.cycles(3);
                        co_return c.r[v0].d[0];
                    }
                }
            }
        }
    }
    if (tim) {
        g.cycles(2);
        li(c, v0, 1u);
    } else {
        li(c, v0, 2u);
        g.cycles(1);
    }
    c.r[a1].d[0] = g.read8(c.r[a0].w[0] + 4u);
    li(c, v1, 3u);
    g.cycles(4);
    if (c.r[a1].d[0] != c.r[v1].d[0]) {
        li(c, v1, 4u);
        g.cycles(3);
        if (c.r[a1].d[0] == c.r[v1].d[0]) {
            c.r[a0].d[0] = g.read8(c.r[a0].w[0] + 5u);
            g.cycles(3);
            if (c.r[a0].d[0] == 0ull) {
                g.cycles(3);
                co_return c.r[v0].d[0];
            }
            li(c, v1, 1u);
            g.cycles(3);
            if (c.r[a0].d[0] == c.r[v1].d[0]) {
                g.cycles(3);
                co_return c.r[v0].d[0];
            }
        }
        li(c, a0, 0x00470000u);
        g.cycles(3);
        li(c, a0, c.r[a0].w[0] - 3648u);
        co_await g.invoke(0x00125FC8u, 0x00274D50u);
        c.r[v0].d[0] = 0ull;
        g.cycles(1);
    }
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_00154A70: busca el nombre a0 en la tabla de nombres 0x003D7A90 con FUN_00126F60: prueba la entrada 0 (si
// coincide devuelve 0), luego sube desde a1 hasta 8310 y, si no aparece, baja desde a1 hasta 1. Devuelve el indice
// encontrado o 0.
Task file_id_by_name_00154A70(Guest &g) {
    Cpu &c = *g.c;
    c.r[v0].d[0] = 0ull;
    li(c, v1, c.r[v0].w[0] << 2);
    li(c, v0, 0x003D0000u);
    li(c, v0, c.r[v0].w[0] + 31376u);
    const std::uint64_t name = c.r[a0].d[0];
    li(c, v0, c.r[v0].w[0] + c.r[v1].w[0]);
    std::uint64_t down = c.r[a1].d[0];
    li(c, a0, g.read32(c.r[v0].w[0]));
    g.cycles(15);
    c.r[a1].d[0] = name;
    co_await g.invoke(0x00126F60u, 0x00154AACu);
    g.cycles(2);
    if (c.r[v0].d[0] == 0ull) {
        g.cycles(2);
        c.r[v0].d[0] = 0ull;
        g.cycles(6);
        co_return c.r[v0].d[0];
    }
    c.r[v0].d[0] = static_cast<std::int64_t>(down) < 8311ll ? 1ull : 0ull;
    g.cycles(3);
    std::uint64_t up = down;
    if (c.r[v0].d[0] != 0ull) {
        for (;;) {
            li(c, v0, 0x003D0000u);
            li(c, v1, static_cast<std::uint32_t>(up) << 2);
            li(c, v0, c.r[v0].w[0] + 31376u);
            li(c, v0, c.r[v0].w[0] + c.r[v1].w[0]);
            li(c, a0, g.read32(c.r[v0].w[0]));
            g.cycles(7);
            c.r[a1].d[0] = name;
            co_await g.invoke(0x00126F60u, 0x00154B24u);
            g.cycles(2);
            if (c.r[v0].d[0] == 0ull) {
                g.cycles(2);
                c.r[v0].d[0] = up;
                g.cycles(6);
                co_return c.r[v0].d[0];
            }
            up = word(static_cast<std::uint32_t>(up) + 1u);
            c.r[v0].d[0] = static_cast<std::int64_t>(up) < 8311ll ? 1ull : 0ull;
            g.cycles(4);
            if (c.r[v0].d[0] != 0ull) {
                co_await g.loop(0x00154B08u);
                continue;
            }
            g.cycles(2);
            co_await g.loop(0x00154AC0u);
            break;
        }
    }
    g.cycles(2);
    if (down != 0ull) {
        bool again;
        do {
            li(c, v0, 0x003D0000u);
            li(c, v1, static_cast<std::uint32_t>(down) << 2);
            li(c, v0, c.r[v0].w[0] + 31376u);
            li(c, v0, c.r[v0].w[0] + c.r[v1].w[0]);
            li(c, a0, g.read32(c.r[v0].w[0]));
            g.cycles(7);
            c.r[a1].d[0] = name;
            co_await g.invoke(0x00126F60u, 0x00154AE4u);
            g.cycles(2);
            if (c.r[v0].d[0] == 0ull) {
                g.cycles(2);
                c.r[v0].d[0] = down;
                g.cycles(6);
                co_return c.r[v0].d[0];
            }
            down = word(static_cast<std::uint32_t>(down) - 1u);
            g.cycles(3);
            again = down != 0ull;
            if (again) {
                co_await g.loop(0x00154AC8u);
            }
        } while (again);
    }
    g.cycles(2);
    c.r[v0].d[0] = 0ull;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_003AE3F0: arma un descriptor de 964 bytes: lo limpia con FUN_00124DC0, copia la cadena fija 0x00480188 con
// FUN_00127440, pone 24 en +6 y 96 en +12, copia 64 bytes de 0x00408010 a +16 con FUN_00124C08, copia las cadenas
// a1, a2, a3 y t0 a +192, +260, +324 y +388, repite tres veces los cuatro floats de t1 (+80) y de t2 (+128) en pasos
// de 16 bytes y deja los cuatro floats de t3 en +176.
Task build_descriptor_3ae3f0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t name4 = c.r[t0].d[0];
    const std::uint64_t name3 = c.r[a3].d[0];
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint64_t name1 = c.r[a1].d[0];
    const std::uint64_t name2 = c.r[a2].d[0];
    const std::uint32_t first = c.r[t1].w[0];
    const std::uint32_t second = c.r[t2].w[0];
    const std::uint32_t third = c.r[t3].w[0];
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    c.r[a1].d[0] = 0ull;
    g.cycles(21);
    li(c, a2, 964u);
    co_await g.invoke(0x00124DC0u, 0x003AE444u);
    c.r[a0].d[0] = self;
    g.cycles(4);
    li(c, a1, 0x00480000u + 392u);
    co_await g.invoke(0x00127440u, 0x003AE454u);
    li(c, v1, 24u);
    li(c, v0, 96u);
    g.write16(base + 6u, static_cast<std::uint16_t>(c.r[v1].w[0]));
    li(c, a0, base + 16u);
    g.write32(base + 12u, c.r[v0].w[0]);
    li(c, a1, 0x00410000u - 32752u);
    g.cycles(9);
    li(c, a2, 64u);
    co_await g.invoke(0x00124C08u, 0x003AE478u);
    c.r[a1].d[0] = name1;
    g.cycles(3);
    li(c, a0, base + 192u);
    co_await g.invoke(0x00127440u, 0x003AE484u);
    c.r[a1].d[0] = name2;
    g.cycles(3);
    li(c, a0, base + 260u);
    co_await g.invoke(0x00127440u, 0x003AE490u);
    c.r[a1].d[0] = name3;
    g.cycles(3);
    li(c, a0, base + 324u);
    co_await g.invoke(0x00127440u, 0x003AE49Cu);
    c.r[a1].d[0] = name4;
    g.cycles(3);
    li(c, a0, base + 388u);
    co_await g.invoke(0x00127440u, 0x003AE4A8u);
    const std::uint32_t fp7 = g.read32(first);
    c.r[a1].d[0] = 0ull;
    const std::uint32_t fp6 = g.read32(first + 4u);
    c.r[a0].d[0] = self;
    const std::uint32_t fp5 = g.read32(first + 8u);
    const std::uint32_t fp4 = g.read32(first + 12u);
    std::uint32_t fp3 = g.read32(second);
    std::uint32_t fp2 = g.read32(second + 4u);
    std::uint32_t fp1 = g.read32(second + 8u);
    c.f[0] = g.read32(second + 12u);
    g.cycles(10);
    bool again;
    do {
        g.write32(c.r[a0].w[0] + 80u, fp7);
        li(c, a1, c.r[a1].w[0] + 1u);
        g.write32(c.r[a0].w[0] + 84u, fp6);
        c.r[v1].d[0] = c.r[a1].sd[0] < 3ll ? 1ull : 0ull;
        g.write32(c.r[a0].w[0] + 88u, fp5);
        g.write32(c.r[a0].w[0] + 92u, fp4);
        g.write32(c.r[a0].w[0] + 128u, fp3);
        g.write32(c.r[a0].w[0] + 132u, fp2);
        g.write32(c.r[a0].w[0] + 136u, fp1);
        g.write32(c.r[a0].w[0] + 140u, c.f[0]);
        g.cycles(12);
        again = c.r[v1].d[0] != 0ull;
        li(c, a0, c.r[a0].w[0] + 16u);
        if (again) {
            co_await g.loop(0x003AE4D0u);
        }
    } while (again);
    fp3 = g.read32(third);
    fp2 = g.read32(third + 4u);
    fp1 = g.read32(third + 8u);
    c.f[0] = g.read32(third + 12u);
    g.write32(base + 176u, fp3);
    g.write32(base + 180u, fp2);
    g.write32(base + 184u, fp1);
    g.write32(base + 188u, c.f[0]);
    g.cycles(19);
    co_return c.r[v0].d[0];
}

// FUN_0034B5A0: copia la clave de 16 bits de a1 a +4; si +6 no es cero abre un lector local (pila + 80) con
// FUN_00154D40, pone la tabla 0x004BA650 en pila + 96, lo prepara con FUN_00153FE0(+16) y busca la clave con
// FUN_00153F20; devuelve 0 si no la encuentra (0xFFFF) y si no el puntero +12 de la tabla +28 mas indice * 64
// (0 si no hay tabla); en ambos casos cierra el lector con FUN_00154110 y FUN_00154CD0(.., 0).
Task find_entry_34b5a0(Guest &g) {
    Cpu &c = *g.c;
    c.r[v0].d[0] = g.read16(c.r[a1].w[0]);
    const std::uint32_t base = c.r[a0].w[0];
    g.write16(base + 4u, static_cast<std::uint16_t>(c.r[v0].w[0]));
    c.r[v0].d[0] = g.read16(base + 6u);
    g.cycles(12);
    const std::uint32_t key = c.r[a1].w[0];
    if (c.r[v0].d[0] == 0ull) {
        g.cycles(2);
        c.r[v0].d[0] = 0ull;
        g.cycles(7);
        co_return c.r[v0].d[0];
    }
    const std::uint64_t table = word(g.read32(base + 16u));
    const std::uint64_t reader = word(c.r[sp].w[0] + 80u);
    g.cycles(4);
    c.r[a0].d[0] = reader;
    co_await g.invoke(0x00154D40u, 0x0034B5E8u);
    c.r[a1].d[0] = table;
    const std::uint32_t slot = c.r[sp].w[0] + 96u;
    li(c, v0, 0x004C0000u - 22960u);
    c.r[a0].d[0] = reader;
    g.cycles(7);
    g.write32(slot, c.r[v0].w[0]);
    co_await g.invoke(0x00153FE0u, 0x0034B604u);
    c.r[a1].d[0] = g.read16(key);
    g.cycles(3);
    c.r[a0].d[0] = reader;
    co_await g.invoke(0x00153F20u, 0x0034B610u);
    c.r[v1].d[0] = c.r[v0].d[0] & 65535ull;
    c.r[v0].d[0] = 65535ull;
    g.cycles(4);
    if (c.r[v1].d[0] == c.r[v0].d[0]) {
        li(c, v0, 0x004C0000u - 22960u);
        c.r[a0].d[0] = reader;
        g.cycles(5);
        g.write32(slot, c.r[v0].w[0]);
        co_await g.invoke(0x00154110u, 0x0034B688u);
        c.r[a0].d[0] = reader;
        g.cycles(3);
        c.r[a1].d[0] = 0ull;
        co_await g.invoke(0x00154CD0u, 0x0034B694u);
        g.cycles(2);
        co_await g.loop(0x0034B5D0u);
        g.cycles(2);
        c.r[v0].d[0] = 0ull;
        g.cycles(7);
        co_return c.r[v0].d[0];
    }
    li(c, v0, g.read32(base + 28u));
    g.cycles(3);
    std::uint64_t result;
    if (c.r[v0].d[0] == 0ull) {
        result = 0ull;
        g.cycles(3);
    } else {
        li(c, v0, g.read32(c.r[v0].w[0] + 12u));
        li(c, v1, c.r[v1].w[0] << 6);
        g.cycles(4);
        result = word(c.r[v0].w[0] + c.r[v1].w[0]);
        g.cycles(2);
    }
    li(c, v0, 0x004C0000u - 22960u);
    li(c, a0, c.r[sp].w[0] + 80u);
    g.cycles(4);
    g.write32(slot, c.r[v0].w[0]);
    co_await g.invoke(0x00154110u, 0x0034B660u);
    li(c, a0, c.r[sp].w[0] + 80u);
    g.cycles(3);
    c.r[a1].d[0] = 0ull;
    co_await g.invoke(0x00154CD0u, 0x0034B66Cu);
    g.cycles(2);
    co_await g.loop(0x0034B648u);
    g.cycles(2);
    c.r[v0].d[0] = result;
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_00157440: destructor; si self no es nulo pone las tablas 0x004C9E60 (+276), 0x004C9EEC (en (+256)->+16),
// 0x004C9EA8 (+432) y 0x004C9EC8 (+760), guarda en (+256)->+20 la distancia de +892 y llama al metodo +12 de +276;
// luego repite con las tablas base 0x004BA3D0, 0x004BA450, 0x004BA418 y 0x004BA438 y la distancia de +880, destruye
// +704 (FUN_001501D0), +288 (FUN_003190F0) y la base (FUN_0014DC70); si a1 no es cero destruye +892 (tabla 0x004B99F0
// en +908 y metodo +12 de su tabla +16) y libera self si a1 es positivo.
Task destruct_00157440(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    g.cycles(7);
    const std::uint64_t flags = c.r[a1].d[0];
    if (self == 0ull) {
        g.cycles(2);
        c.r[v0].d[0] = self;
        g.cycles(5);
        co_return c.r[v0].d[0];
    }
    li(c, v0, 0x004D0000u - 24992u);
    li(c, a1, 0x004D0000u - 24920u);
    g.write32(base + 276u, c.r[v0].w[0]);
    li(c, a2, g.read32(base + 256u));
    li(c, a3, 0x004D0000u - 24852u);
    li(c, v1, 0x004D0000u - 24888u);
    li(c, v0, base + 892u);
    g.write32(c.r[a2].w[0] + 16u, c.r[a3].w[0]);
    g.write32(base + 432u, c.r[a1].w[0]);
    g.write32(base + 760u, c.r[v1].w[0]);
    li(c, v1, g.read32(base + 256u));
    li(c, v0, c.r[v0].w[0] - c.r[v1].w[0]);
    g.write32(c.r[v1].w[0] + 20u, c.r[v0].w[0]);
    std::uint32_t method = g.read32(c.r[a0].w[0] + 276u);
    method = g.read32(method + 12u);
    g.cycles(21);
    co_await g.invoke(method, 0x001574B0u);
    g.cycles(2);
    if (self != 0ull) {
        li(c, v0, 0x004C0000u - 23600u);
        li(c, a1, 0x004C0000u - 23528u);
        g.write32(base + 276u, c.r[v0].w[0]);
        li(c, a2, g.read32(base + 256u));
        li(c, a3, 0x004C0000u - 23472u);
        li(c, v1, 0x004C0000u - 23496u);
        li(c, v0, base + 880u);
        g.write32(c.r[a2].w[0] + 16u, c.r[a3].w[0]);
        g.write32(base + 432u, c.r[a1].w[0]);
        g.write32(base + 760u, c.r[v1].w[0]);
        li(c, v1, g.read32(base + 256u));
        li(c, v0, c.r[v0].w[0] - c.r[v1].w[0]);
        g.write32(c.r[v1].w[0] + 20u, c.r[v0].w[0]);
        method = g.read32(base + 276u);
        method = g.read32(method + 12u);
        g.cycles(21);
        c.r[a0].d[0] = self;
        co_await g.invoke(method, 0x0015750Cu);
        li(c, a0, base + 704u);
        g.cycles(3);
        c.r[a1].d[0] = 0ull;
        co_await g.invoke(0x001501D0u, 0x00157518u);
        li(c, a0, base + 288u);
        g.cycles(3);
        c.r[a1].d[0] = 0ull;
        co_await g.invoke(0x003190F0u, 0x00157524u);
        c.r[a0].d[0] = self;
        g.cycles(3);
        c.r[a1].d[0] = 0ull;
        co_await g.invoke(0x0014DC70u, 0x00157530u);
        g.cycles(2);
    }
    g.cycles(2);
    if (flags == 0ull) {
        co_await g.loop(0x0015755Cu);
    } else {
        g.cycles(2);
        li(c, a0, base + 892u);
        co_await g.loop(0x00157538u);
        g.cycles(2);
        if (c.r[a0].d[0] != 0ull) {
            li(c, v0, 0x004C0000u - 26128u);
            g.write32(base + 908u, c.r[v0].w[0]);
            method = g.read32(c.r[a0].w[0] + 16u);
            method = g.read32(method + 12u);
            g.cycles(7);
            co_await g.invoke(method, 0x0015755Cu);
        }
    }
    c.r[v0].d[0] = flags << 48;
    c.r[v0].d[0] = static_cast<std::uint64_t>(c.r[v0].sd[0] >> 48);
    g.cycles(4);
    if (c.r[v0].sd[0] > 0) {
        g.cycles(2);
        c.r[a0].d[0] = self;
        co_await g.invoke(0x00100400u, 0x00157574u);
    }
    g.cycles(2);
    c.r[v0].d[0] = self;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_0034B1D0: limpia la cabecera de a0 y copia de a1 los campos +0, +2, +4, +6 (16 bits), +8 y +16; si la cantidad
// +2 no es cero reserva cantidad * 768 + 16 bytes (FUN_00100480), construye el arreglo con FUN_001022A0 (funciones
// 0x0014E880 y 0x0014E990, 768 bytes) y lo guarda en +24, luego copia cada elemento con el metodo +16 de su tabla +12.
// Al final copia +28 y pone el byte +20 en 1.
Task copy_table_34b1d0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t dst = c.r[a0].d[0];
    const std::uint32_t out = static_cast<std::uint32_t>(dst);
    const std::uint32_t in = c.r[a1].w[0];
    g.write16(out + 2u, 0u);
    g.write16(out, 0u);
    g.write16(out + 6u, 0u);
    g.write16(out + 4u, 0u);
    g.write32(out + 8u, 0u);
    g.write32(out + 12u, 0u);
    g.write32(out + 16u, 0u);
    g.write32(out + 24u, 0u);
    g.write32(out + 28u, 0u);
    c.r[v1].d[0] = g.read16(in);
    g.write16(out, static_cast<std::uint16_t>(c.r[v1].w[0]));
    c.r[v1].d[0] = g.read16(in + 2u);
    g.write16(out + 2u, static_cast<std::uint16_t>(c.r[v1].w[0]));
    c.r[v1].d[0] = g.read16(in + 4u);
    g.write16(out + 4u, static_cast<std::uint16_t>(c.r[v1].w[0]));
    c.r[v1].d[0] = g.read16(in + 6u);
    g.write16(out + 6u, static_cast<std::uint16_t>(c.r[v1].w[0]));
    li(c, v1, g.read32(in + 8u));
    g.write32(out + 8u, c.r[v1].w[0]);
    li(c, v1, g.read32(in + 16u));
    g.write32(out + 16u, c.r[v1].w[0]);
    c.r[v1].d[0] = g.read16(out + 2u);
    g.cycles(32);
    bool via_250 = c.r[v1].d[0] == 0ull;
    if (!via_250) {
        const std::uint64_t count = c.r[v1].d[0] & 65535ull;
        li(c, v0, static_cast<std::uint32_t>(count) << 1);
        li(c, v0, c.r[v0].w[0] + static_cast<std::uint32_t>(count));
        li(c, v0, c.r[v0].w[0] << 8);
        g.cycles(7);
        li(c, a0, c.r[v0].w[0] + 16u);
        co_await g.invoke(0x00100480u, 0x0034B280u);
        g.cycles(2);
        std::uint64_t table = c.r[v0].d[0];
        if (c.r[v0].d[0] != 0ull) {
            li(c, a1, 0x00150000u - 6016u);
            li(c, a2, 0x00150000u - 5744u);
            c.r[t0].d[0] = count;
            c.r[a0].d[0] = table;
            g.cycles(9);
            li(c, a3, 768u);
            co_await g.invoke(0x001022A0u, 0x0034B2FCu);
            g.cycles(2);
            table = c.r[v0].d[0];
            co_await g.loop(0x0034B288u);
        }
        g.write32(out + 24u, static_cast<std::uint32_t>(table));
        c.r[v1].d[0] = g.read16(out + 2u);
        const bool any = 0ll < c.r[v1].sd[0];
        g.cycles(5);
        if (!any) {
            co_await g.loop(0x0034B250u);
            via_250 = true;
        } else {
            std::uint64_t index = 0ull;
            std::uint64_t offset = 0ull;
            g.cycles(1);
            bool again;
            do {
                li(c, v1, g.read32(out + 24u));
                li(c, v0, g.read32(in + 24u));
                li(c, a0, c.r[v1].w[0] + static_cast<std::uint32_t>(offset));
                std::uint32_t method = g.read32(c.r[a0].w[0] + 12u);
                method = g.read32(method + 16u);
                g.cycles(7);
                li(c, a1, c.r[v0].w[0] + static_cast<std::uint32_t>(offset));
                co_await g.invoke(method, 0x0034B2BCu);
                c.r[v1].d[0] = g.read16(out + 2u);
                index = word(static_cast<std::uint32_t>(index) + 1u);
                c.r[v1].d[0] = static_cast<std::int64_t>(index) < c.r[v1].sd[0] ? 1ull : 0ull;
                g.cycles(5);
                again = c.r[v1].d[0] != 0ull;
                offset = word(static_cast<std::uint32_t>(offset) + 768u);
                if (again) {
                    co_await g.loop(0x0034B2A0u);
                }
            } while (again);
            g.cycles(2);
            li(c, a0, g.read32(in + 28u));
            co_await g.loop(0x0034B254u);
        }
    }
    if (via_250) {
        li(c, a0, g.read32(in + 28u));
        g.cycles(1);
    }
    li(c, v1, 1u);
    g.write32(out + 28u, c.r[a0].w[0]);
    g.cycles(4);
    g.write8(out + 20u, static_cast<std::uint8_t>(c.r[v1].w[0]));
    g.cycles(8);
    co_return c.r[v0].d[0];
}

// FUN_0034C0F0: traduce el codigo a0 & 0xFFFF: 130, 120, 4200, 4020 y 4010 dan 1030; 110, 180 y 190 dan 1034;
// 1140 y 1130 dan 10; 80 y 40 dan 256; 70 y 30 dan 512. Cualquier otro da 0x300 | (FUN_001AF5B0 & 3) si
// FUN_002AFD00 no es cero, o 0.
Task map_code_34c0f0(Guest &g) {
    static constexpr std::uint32_t kCodes[14] = {130u, 120u, 4200u, 4020u, 4010u, 110u, 180u,
                                                 190u, 1140u, 1130u, 80u, 40u, 70u, 30u};
    static constexpr std::uint64_t kResults[14] = {1030ull, 1030ull, 1030ull, 1030ull, 1030ull, 1034ull, 1034ull,
                                                   1034ull, 10ull, 10ull, 256ull, 256ull, 512ull, 512ull};
    Cpu &c = *g.c;
    c.r[v1].d[0] = c.r[a0].d[0] & 65535ull;
    li(c, v0, kCodes[0]);
    g.cycles(7);
    for (int i = 0; i < 14; ++i) {
        if (i > 0) {
            li(c, v0, kCodes[i]);
            g.cycles(3);
        }
        if (c.r[v1].d[0] == c.r[v0].d[0]) {
            g.cycles(2);
            c.r[v0].d[0] = kResults[i];
            g.cycles(5);
            co_return c.r[v0].d[0];
        }
    }
    g.cycles(2);
    g.cycles(2);
    co_await g.invoke(0x002AFD00u, 0x0034C1E0u);
    std::uint64_t result = 0ull;
    g.cycles(2);
    if (c.r[v0].d[0] != 0ull) {
        g.cycles(2);
        co_await g.invoke(0x001AF5B0u, 0x0034C1F0u);
        c.r[v0].d[0] = c.r[v0].d[0] & 3ull;
        c.r[v0].d[0] = c.r[v0].d[0] | 768ull;
        result = c.r[v0].d[0] & 65535ull;
        g.cycles(3);
    }
    c.r[v0].d[0] = result;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_00263540: crea el objeto de 144 bytes (FUN_00100590 + FUN_0032EC40 con la cantidad +702), lo guarda en +692,
// llama a su metodo +12 con 88 y, para cada uno de los +702 elementos, fija color (0.0957, 0.5645, 0.6855, 0.2168),
// bytes (255, 255, 255, 128), escalas 0.1, la tabla de gp-31016 y lo registra con FUN_0032E710.
Task build_parts_263540(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    li(c, a0, 144u);
    g.cycles(14);
    co_await g.invoke(0x00100590u, 0x00263578u);
    g.cycles(2);
    const std::uint64_t made = c.r[v0].d[0];
    if (made != 0ull) {
        c.r[a1].d[0] = g.read16(base + 702u);
        g.cycles(3);
        c.r[a0].d[0] = made;
        co_await g.invoke(0x0032EC40u, 0x0026358Cu);
    }
    g.write32(base + 692u, static_cast<std::uint32_t>(made));
    li(c, a0, g.read32(base + 692u));
    std::uint32_t method = g.read32(c.r[a0].w[0]);
    method = g.read32(method + 12u);
    g.cycles(6);
    li(c, a1, 88u);
    co_await g.invoke(method, 0x002635A4u);
    c.r[v0].d[0] = g.read16(base + 702u);
    const bool any = 0ll < c.r[v0].sd[0];
    g.cycles(4);
    if (any) {
        std::uint64_t index = 0ull;
        const std::uint32_t sp_ = c.r[sp].w[0];
        g.cycles(7);
        bool again = false;
        do {
            li(c, v0, 0x3DC40000u);
            li(c, v1, 0x3F100000u);
            g.write32(sp_ + 164u, c.r[v0].w[0]);
            c.r[a1].d[0] = index;
            c.r[v0].d[0] = c.r[v1].d[0] | 32768ull;
            li(c, a2, c.r[sp].w[0] + 208u);
            g.write32(c.r[sp].w[0] + 160u, c.r[v0].w[0]);
            li(c, v0, 0x3F2F0000u);
            c.r[v1].d[0] = c.r[v0].d[0] | 32768ull;
            li(c, v0, 0x3E5E0000u);
            g.write32(sp_ + 168u, c.r[v1].w[0]);
            g.write32(sp_ + 172u, c.r[v0].w[0]);
            ld128((c.r[sp].w[0] + 160u) & ~15u, c.r[v0]);
            st128((c.r[sp].w[0] + 176u) & ~15u, c.r[v0]);
            li(c, v0, g.read32(base + 692u));
            g.cycles(17);
            li(c, a0, c.r[v0].w[0] + 112u);
            co_await g.invoke(0x0032F6A0u, 0x00263614u);
            li(c, v1, 255u);
            li(c, v0, 128u);
            g.write8(sp_ + 223u, static_cast<std::uint8_t>(c.r[v0].w[0]));
            c.r[a1].d[0] = index;
            g.write8(c.r[sp].w[0] + 220u, static_cast<std::uint8_t>(c.r[v1].w[0]));
            li(c, a2, c.r[sp].w[0] + 220u);
            g.write8(sp_ + 221u, static_cast<std::uint8_t>(c.r[v1].w[0]));
            g.write8(sp_ + 222u, static_cast<std::uint8_t>(c.r[v1].w[0]));
            li(c, v0, g.read32(base + 692u));
            g.cycles(11);
            li(c, a0, c.r[v0].w[0] + 112u);
            co_await g.invoke(0x0032F580u, 0x00263640u);
            li(c, v0, 0x3DCC0000u);
            c.r[a1].d[0] = index;
            c.r[v0].d[0] = c.r[v0].d[0] | 52429ull;
            li(c, a2, c.r[sp].w[0] + 200u);
            g.write32(c.r[sp].w[0] + 200u, c.r[v0].w[0]);
            g.write32(sp_ + 204u, c.r[v0].w[0]);
            li(c, v0, g.read32(base + 692u));
            g.cycles(9);
            li(c, a0, c.r[v0].w[0] + 112u);
            co_await g.invoke(0x0032F3E0u, 0x00263664u);
            li(c, v0, g.read32(base + 692u));
            c.r[a1].d[0] = index;
            li(c, a2, c.r[sp].w[0] + 176u);
            g.cycles(5);
            li(c, a0, c.r[v0].w[0] + 112u);
            co_await g.invoke(0x0032F300u, 0x00263678u);
            li(c, v0, g.read32(base + 692u));
            c.r[a1].d[0] = index;
            li(c, a2, c.r[gp].w[0] - 31016u);
            g.cycles(5);
            li(c, a0, c.r[v0].w[0] + 112u);
            co_await g.invoke(0x0032F1C0u, 0x0026368Cu);
            c.r[v0].d[0] = g.read16(base + 702u);
            index = word(static_cast<std::uint32_t>(index) + 1u);
            c.r[v0].d[0] = static_cast<std::int64_t>(index) < c.r[v0].sd[0] ? 1ull : 0ull;
            g.cycles(5);
            again = c.r[v0].d[0] != 0ull;
            if (again) {
                co_await g.loop(0x002635D0u);
            }
        } while (again);
    }
    li(c, a1, g.read32(base + 692u));
    g.cycles(3);
    c.r[a0].d[0] = self;
    co_await g.invoke(0x0032E710u, 0x002636ACu);
    g.cycles(12);
    co_return c.r[v0].d[0];
}

// FUN_001547D0: libera una peticion de archivo activa; si su ranura esta en el estado 3, cierra los tres objetos
// del cargador (+68, +72 y +76 con sus metodos +8), pone en 4 la ranura de 20 bytes de +64 y el paso +60 en 0,
// y deja la ranura de la peticion en 1 antes de soltarla.
Task file_request_release_001547D0(Guest &g) {
    Cpu &c = *g.c;
    c.r[v1].d[0] = g.read8(c.r[a0].w[0]);
    g.cycles(8);
    const std::uint64_t req = c.r[a0].d[0];
    const std::uint32_t rq = static_cast<std::uint32_t>(req);
    if (c.r[v1].d[0] == 0ull) {
        g.cycles(6);
        co_return c.r[v0].d[0];
    }
    g.write8(rq, 0u);
    g.write32(rq + peticion_archivo::destino, 0u);
    g.write32(rq + peticion_archivo::id_archivo, 0u);
    li(c, v1, g.read32(rq + peticion_archivo::ranura));
    g.cycles(6);
    if (c.r[v1].d[0] != 0ull) {
        c.r[v1].d[0] = g.read16(c.r[v1].w[0]);
        c.r[v1].d[0] = c.r[v1].d[0] ^ 3ull;
        g.cycles(4);
        c.r[v1].d[0] = c.r[v1].d[0] < 1ull ? 1ull : 0ull;
    } else {
        c.r[v1].d[0] = 0ull;
        g.cycles(1);
    }
    g.cycles(2);
    if (c.r[v1].d[0] != 0ull) {
        g.cycles(2);
        co_await g.invoke(0x00135C80u, 0x00154840u);
        li(c, a0, g.read32(c.r[v0].w[0] + 68u));
        g.cycles(3);
        const std::uint32_t loader = c.r[v0].w[0];
        if (c.r[a0].d[0] != 0ull) {
            c.r[a1].d[0] = g.read16(loader + 60u);
            li(c, v1, 2u);
            g.cycles(4);
            if (c.r[a1].d[0] == c.r[v1].d[0]) {
                g.cycles(2);
                co_await g.invoke(0x00314660u, 0x00154864u);
                li(c, v1, 2u);
                g.cycles(3);
                if (c.r[v0].d[0] == c.r[v1].d[0]) {
                    g.cycles(2);
                    li(c, a0, g.read32(loader + 68u));
                    co_await g.invoke(0x00314610u, 0x0015490Cu);
                    g.cycles(2);
                    li(c, a2, g.read32(loader + 64u));
                    co_await g.loop(0x00154874u);
                } else {
                    li(c, a2, g.read32(loader + 64u));
                    g.cycles(1);
                }
                li(c, v1, 0x00510000u);
                li(c, a0, g.read32(loader + 68u));
                li(c, v1, c.r[v1].w[0] + 5968u);
                li(c, a1, c.r[a2].w[0] << 2);
                li(c, a1, c.r[a1].w[0] + c.r[a2].w[0]);
                li(c, a1, c.r[a1].w[0] << 2);
                g.cycles(8);
                const std::uint32_t slot = c.r[v1].w[0] + c.r[a1].w[0];
                if (c.r[a0].d[0] != 0ull) {
                    std::uint32_t method = g.read32(c.r[a0].w[0]);
                    method = g.read32(method + 8u);
                    g.cycles(4);
                    li(c, a1, 1u);
                    co_await g.invoke(method, 0x001548A4u);
                }
                g.write32(loader + 68u, 0u);
                li(c, a0, g.read32(loader + 72u));
                g.cycles(4);
                if (c.r[a0].d[0] != 0ull) {
                    std::uint32_t method = g.read32(c.r[a0].w[0] + 16u);
                    method = g.read32(method + 8u);
                    g.cycles(4);
                    li(c, a1, 1u);
                    co_await g.invoke(method, 0x001548C4u);
                }
                g.write32(loader + 72u, 0u);
                li(c, a0, g.read32(loader + 76u));
                g.cycles(4);
                if (c.r[a0].d[0] != 0ull) {
                    std::uint32_t method = g.read32(c.r[a0].w[0] + 8u);
                    method = g.read32(method + 8u);
                    g.cycles(4);
                    li(c, a1, 1u);
                    co_await g.invoke(method, 0x001548E4u);
                }
                g.write32(loader + 76u, 0u);
                li(c, v1, 4u);
                g.write16(slot, static_cast<std::uint16_t>(c.r[v1].w[0]));
                g.write16(loader + 60u, 0u);
                g.cycles(4);
            }
        }
        li(c, v1, g.read32(rq + peticion_archivo::ranura));
        li(c, a0, 1u);
        g.cycles(4);
        g.write16(c.r[v1].w[0], static_cast<std::uint16_t>(c.r[a0].w[0]));
        co_await g.loop(0x00154824u);
    }
    li(c, v1, g.read32(rq + peticion_archivo::ranura));
    g.write16(c.r[v1].w[0], 0u);
    g.write32(rq + peticion_archivo::ranura, 0u);
    g.cycles(10);
    co_return c.r[v0].d[0];
}

// FUN_00154E60: destructor de la clase con tablas 0x004BA700 (+276, +256/+16, +432, +760, desplazamiento en
// +256/+20 hacia +1760): llama al metodo +12 de +276, destruye el arreglo de 6 elementos de 88 bytes en +984
// (FUN_00102030 con FUN_00155000), FUN_0034C030 sobre +916, vuelve a las tablas base 0x004BA3D0 (+880), destruye
// +704, +288 y la base; si a1 no es 0 restaura la tabla 0x004B99F0 en +1776 y llama a su metodo +12, y libera el
// objeto con FUN_00100400 cuando a1 > 0.
Task destruct_00154E60(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    g.cycles(7);
    const std::uint64_t flags = c.r[a1].d[0];
    if (self == 0ull) {
        g.cycles(2);
        c.r[v0].d[0] = self;
        g.cycles(5);
        co_return c.r[v0].d[0];
    }
    li(c, v0, 0x004C0000u);
    li(c, a3, 0x004C0000u);
    li(c, v0, c.r[v0].w[0] - 22784u);
    li(c, a1, 0x004C0000u);
    g.write32(base + 276u, c.r[v0].w[0]);
    li(c, v1, 0x004C0000u);
    li(c, a2, g.read32(base + 256u));
    li(c, a3, c.r[a3].w[0] - 22608u);
    li(c, a1, c.r[a1].w[0] - 22712u);
    li(c, v1, c.r[v1].w[0] - 22680u);
    li(c, v0, base + 1760u);
    g.write32(c.r[a2].w[0] + 16u, c.r[a3].w[0]);
    g.write32(base + 432u, c.r[a1].w[0]);
    g.write32(base + 760u, c.r[v1].w[0]);
    li(c, v1, g.read32(base + 256u));
    li(c, v0, c.r[v0].w[0] - c.r[v1].w[0]);
    g.write32(c.r[v1].w[0] + 20u, c.r[v0].w[0]);
    std::uint32_t method = g.read32(c.r[a0].w[0] + 276u);
    method = g.read32(method + 12u);
    g.cycles(21);
    co_await g.invoke(method, 0x00154ED0u);
    li(c, a1, 0x00150000u);
    li(c, a0, base + 984u);
    li(c, a1, c.r[a1].w[0] + 20480u);
    li(c, a2, 88u);
    g.cycles(6);
    li(c, a3, 6u);
    co_await g.invoke(0x00102030u, 0x00154EE8u);
    li(c, a0, base + 916u);
    g.cycles(3);
    if (c.r[a0].d[0] != 0ull) {
        g.cycles(2);
        co_await g.invoke(0x0034C030u, 0x00154FC8u);
        g.cycles(2);
        co_await g.loop(0x00154EF4u);
    }
    g.cycles(2);
    if (self != 0ull) {
        li(c, v0, 0x004C0000u);
        li(c, a3, 0x004C0000u);
        li(c, v0, c.r[v0].w[0] - 23600u);
        li(c, a1, 0x004C0000u);
        g.write32(base + 276u, c.r[v0].w[0]);
        li(c, v1, 0x004C0000u);
        li(c, a2, g.read32(base + 256u));
        li(c, a3, c.r[a3].w[0] - 23472u);
        li(c, a1, c.r[a1].w[0] - 23528u);
        li(c, v1, c.r[v1].w[0] - 23496u);
        li(c, v0, base + 880u);
        g.write32(c.r[a2].w[0] + 16u, c.r[a3].w[0]);
        g.write32(base + 432u, c.r[a1].w[0]);
        g.write32(base + 760u, c.r[v1].w[0]);
        li(c, v1, g.read32(base + 256u));
        li(c, v0, c.r[v0].w[0] - c.r[v1].w[0]);
        g.write32(c.r[v1].w[0] + 20u, c.r[v0].w[0]);
        method = g.read32(base + 276u);
        method = g.read32(method + 12u);
        g.cycles(21);
        c.r[a0].d[0] = self;
        co_await g.invoke(method, 0x00154F50u);
        li(c, a0, base + 704u);
        g.cycles(3);
        c.r[a1].d[0] = 0ull;
        co_await g.invoke(0x001501D0u, 0x00154F5Cu);
        li(c, a0, base + 288u);
        g.cycles(3);
        c.r[a1].d[0] = 0ull;
        co_await g.invoke(0x003190F0u, 0x00154F68u);
        c.r[a0].d[0] = self;
        g.cycles(3);
        c.r[a1].d[0] = 0ull;
        co_await g.invoke(0x0014DC70u, 0x00154F74u);
        g.cycles(2);
    }
    g.cycles(2);
    if (flags == 0ull) {
        co_await g.loop(0x00154FA0u);
    } else {
        g.cycles(2);
        li(c, a0, base + 1760u);
        co_await g.loop(0x00154F7Cu);
        g.cycles(2);
        if (c.r[a0].d[0] != 0ull) {
            li(c, v0, 0x004C0000u);
            li(c, v0, c.r[v0].w[0] - 26128u);
            g.write32(base + 1776u, c.r[v0].w[0]);
            method = g.read32(c.r[a0].w[0] + 16u);
            method = g.read32(method + 12u);
            g.cycles(7);
            co_await g.invoke(method, 0x00154FA0u);
        }
    }
    c.r[v0].d[0] = flags << 48;
    c.r[v0].d[0] = static_cast<std::uint64_t>(c.r[v0].sd[0] >> 48);
    g.cycles(4);
    if (c.r[v0].sd[0] > 0) {
        g.cycles(2);
        c.r[a0].d[0] = self;
        co_await g.invoke(0x00100400u, 0x00154FB8u);
    }
    g.cycles(2);
    c.r[v0].d[0] = self;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_00156770: si el byte +1513 esta en 0 y hay archivo en +960, lo lee con un lector en la pila (FUN_00154D40,
// tabla 0x004BA650, FUN_00153FE0): guarda la cantidad de entradas en +1540, arma en +1532 un arreglo de entradas de
// 64 bytes (FUN_00100480 y FUN_001022A0 con FUN_00152DE0 y FUN_00152C50) y en +1536 los codigos de 2 bytes, prepara
// cada entrada con FUN_0013D2B0 si hace falta y la carga con FUN_00152900; cierra el lector (FUN_00154110 y
// FUN_00154CD0) y marca +1513 en 1.
Task load_entries_156770(Guest &g) {
    Cpu &c = *g.c;
    c.r[v1].d[0] = g.read8(c.r[a0].w[0] + 1513u);
    g.cycles(13);
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    if (c.r[v1].d[0] == 0ull) {
        std::uint64_t file = word(g.read32(base + 960u));
        g.cycles(3);
        if (file != 0ull) {
            const std::uint64_t reader = word(c.r[sp].w[0] + 144u);
            g.cycles(3);
            c.r[a0].d[0] = reader;
            co_await g.invoke(0x00154D40u, 0x001567BCu);
            li(c, v0, 0x004C0000u);
            const std::uint32_t table = c.r[sp].w[0] + 160u;
            li(c, v0, c.r[v0].w[0] - 22960u);
            c.r[a1].d[0] = file;
            c.r[a0].d[0] = reader;
            g.cycles(7);
            g.write32(table, c.r[v0].w[0]);
            co_await g.invoke(0x00153FE0u, 0x001567D8u);
            c.r[v0].d[0] = g.read16(c.r[sp].w[0] + 176u);
            g.write16(base + 1540u, static_cast<std::uint16_t>(c.r[v0].w[0]));
            std::uint64_t count = g.read16(base + 1540u);
            li(c, v0, static_cast<std::uint32_t>(count) << 6);
            g.cycles(7);
            li(c, a0, c.r[v0].w[0] + 16u);
            co_await g.invoke(0x00100480u, 0x001567F4u);
            g.cycles(2);
            std::uint64_t entries = c.r[v0].d[0];
            if (c.r[v0].d[0] != 0ull) {
                li(c, a1, 0x00150000u);
                li(c, a2, 0x00150000u);
                c.r[t0].d[0] = count;
                c.r[a0].d[0] = entries;
                li(c, a1, c.r[a1].w[0] + 11744u);
                li(c, a2, c.r[a2].w[0] + 11344u);
                g.cycles(9);
                li(c, a3, 64u);
                co_await g.invoke(0x001022A0u, 0x00156820u);
                entries = c.r[v0].d[0];
                g.cycles(1);
            }
            g.write32(base + 1532u, static_cast<std::uint32_t>(entries));
            c.r[v0].d[0] = g.read16(base + 1540u);
            g.cycles(4);
            li(c, a0, c.r[v0].w[0] << 1);
            co_await g.invoke(0x00100480u, 0x00156834u);
            g.write32(base + 1536u, c.r[v0].w[0]);
            c.r[v0].d[0] = g.read16(base + 1540u);
            const bool any = 0ll < c.r[v0].sd[0];
            g.cycles(5);
            std::uint64_t index = 0ull;
            if (any) {
                const std::uint32_t codes = c.r[sp].w[0] + 172u;
                const std::uint32_t names = c.r[sp].w[0] + 164u;
                const std::uint32_t datas = c.r[sp].w[0] + 168u;
                g.cycles(3);
                bool again = false;
                do {
                    li(c, v1, g.read32(codes));
                    const std::uint64_t k = index & 65535ull;
                    li(c, a1, static_cast<std::uint32_t>(k) << 1);
                    li(c, v0, g.read32(base + 1536u));
                    li(c, a0, static_cast<std::uint32_t>(k) << 2);
                    li(c, v1, c.r[v1].w[0] + c.r[a1].w[0]);
                    c.r[v1].d[0] = g.read16(c.r[v1].w[0]);
                    li(c, v0, c.r[v0].w[0] + c.r[a1].w[0]);
                    g.write16(c.r[v0].w[0], static_cast<std::uint16_t>(c.r[v1].w[0]));
                    li(c, v1, g.read32(names));
                    li(c, v0, g.read32(datas));
                    li(c, v1, c.r[v1].w[0] + c.r[a0].w[0]);
                    li(c, v1, g.read32(c.r[v1].w[0]));
                    const std::uint64_t item = word(c.r[v0].w[0] + c.r[v1].w[0]);
                    li(c, v0, g.read32(static_cast<std::uint32_t>(item) + 16u));
                    c.r[v0].d[0] = 0ull < c.r[v0].d[0] ? 1ull : 0ull;
                    g.cycles(18);
                    if (c.r[v0].d[0] == 0ull) {
                        g.cycles(2);
                        c.r[a0].d[0] = item;
                        co_await g.invoke(0x0013D2B0u, 0x001568A4u);
                    }
                    li(c, v0, g.read32(base + 1532u));
                    li(c, v1, static_cast<std::uint32_t>(k) << 6);
                    c.r[a1].d[0] = item;
                    g.cycles(5);
                    li(c, a0, c.r[v0].w[0] + c.r[v1].w[0]);
                    co_await g.invoke(0x00152900u, 0x001568B8u);
                    c.r[v0].d[0] = g.read16(base + 1540u);
                    li(c, v1, static_cast<std::uint32_t>(index) + 1u);
                    index = c.r[v1].d[0] & 65535ull;
                    c.r[v0].d[0] = static_cast<std::int64_t>(index) < c.r[v0].sd[0] ? 1ull : 0ull;
                    g.cycles(6);
                    again = c.r[v0].d[0] != 0ull;
                    if (again) {
                        co_await g.loop(0x00156854u);
                    }
                } while (again);
            }
            li(c, v0, 0x004C0000u);
            li(c, a0, c.r[sp].w[0] + 144u);
            li(c, v0, c.r[v0].w[0] - 22960u);
            g.cycles(5);
            g.write32(table, c.r[v0].w[0]);
            co_await g.invoke(0x00154110u, 0x001568E4u);
            li(c, a0, c.r[sp].w[0] + 144u);
            g.cycles(3);
            c.r[a1].d[0] = 0ull;
            co_await g.invoke(0x00154CD0u, 0x001568F0u);
        }
        li(c, v1, 1u);
        g.write8(base + 1513u, static_cast<std::uint8_t>(c.r[v1].w[0]));
        g.cycles(2);
    }
    g.cycles(11);
    co_return c.r[v0].d[0];
}

// FUN_001542B0: maquina de estados en +60. En 0 busca en la tabla 0x00511750 (128 entradas de 20 bytes) la entrada
// con tipo 2 y menor valor +4 (por debajo de 8311), guarda su indice en +64 y pasa a 1 (si no hay, termina); en 1
// llama a FUN_00154430 y pasa a 2; en 2 consulta FUN_00314660 con +68 y, si devuelve 3, libera +68, +72 y +76 (metodo
// +8 de sus tablas +0, +16 y +8 con a1 = 1), pone el tipo de la entrada elegida en 4, el estado en 0 y repite.
Task step_slot_1542b0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    g.cycles(5);
    bool again;
    do {
        c.r[a0].d[0] = g.read16(base + 60u);
        li(c, a1, 2u);
        g.cycles(4);
        bool done = false;
        bool skip = false;
        if (c.r[a0].d[0] != c.r[a1].d[0]) {
            li(c, v1, 1u);
            g.cycles(3);
            if (c.r[a0].d[0] != c.r[v1].d[0]) {
                g.cycles(2);
                if (c.r[a0].d[0] != 0ull) {
                    g.cycles(2);
                    skip = true;
                } else {
                    li(c, a2, 0x00510000u);
                    li(c, t1, 0u - 1u);
                    c.r[t0].d[0] = 8311ull;
                    c.r[a3].d[0] = 0ull;
                    li(c, a2, c.r[a2].w[0] + 5968u);
                    g.cycles(5);
                    bool next;
                    do {
                        c.r[v1].d[0] = g.read16(c.r[a2].w[0]);
                        g.cycles(3);
                        if (c.r[v1].d[0] == c.r[a1].d[0]) {
                            li(c, a0, g.read32(c.r[a2].w[0] + 4u));
                            c.r[v1].d[0] = c.r[t0].d[0] & 65535ull;
                            const bool lower = c.r[a0].sd[0] < c.r[v1].sd[0];
                            g.cycles(5);
                            if (lower) {
                                c.r[t0].d[0] = c.r[a0].d[0] & 65535ull;
                                c.r[t1].d[0] = c.r[a3].d[0];
                                g.cycles(3);
                            }
                        }
                        li(c, a3, c.r[a3].w[0] + 1u);
                        c.r[v1].d[0] = c.r[a3].sd[0] < 128ll ? 1ull : 0ull;
                        g.cycles(4);
                        next = c.r[v1].d[0] != 0ull;
                        li(c, a2, c.r[a2].w[0] + 20u);
                        if (next) {
                            co_await g.loop(0x00154304u);
                        }
                    } while (next);
                    g.write32(base + 64u, c.r[t1].w[0]);
                    li(c, v1, 0u - 1u);
                    li(c, a0, g.read32(base + 64u));
                    g.cycles(5);
                    if (c.r[a0].d[0] == c.r[v1].d[0]) {
                        skip = true;
                    } else {
                        li(c, v0, 1u);
                        g.write16(base + 60u, static_cast<std::uint16_t>(c.r[v0].w[0]));
                        g.cycles(2);
                    }
                }
            }
            if (!skip) {
                g.cycles(2);
                c.r[a0].d[0] = self;
                co_await g.invoke(0x00154430u, 0x00154364u);
                li(c, v0, 2u);
                g.write16(base + 60u, static_cast<std::uint16_t>(c.r[v0].w[0]));
                g.cycles(2);
            }
        }
        if (!skip) {
            g.cycles(2);
            li(c, a0, g.read32(base + 68u));
            co_await g.invoke(0x00314660u, 0x00154374u);
            c.r[v1].d[0] = c.r[v0].d[0] ^ 3ull;
            c.r[v1].d[0] = 0ull < c.r[v1].d[0] ? 1ull : 0ull;
            g.cycles(4);
            if (c.r[v1].d[0] == 0ull) {
                li(c, a2, g.read32(base + 64u));
                li(c, v1, 0x00510000u);
                li(c, a0, g.read32(base + 68u));
                li(c, v1, c.r[v1].w[0] + 5968u);
                li(c, a1, ((c.r[a2].w[0] << 2) + c.r[a2].w[0]) << 2);
                g.cycles(9);
                const std::uint32_t entry = c.r[v1].w[0] + c.r[a1].w[0];
                if (c.r[a0].d[0] != 0ull) {
                    std::uint32_t method = g.read32(c.r[a0].w[0]);
                    method = g.read32(method + 8u);
                    g.cycles(4);
                    li(c, a1, 1u);
                    co_await g.invoke(method, 0x001543B8u);
                }
                g.write32(base + 68u, 0u);
                li(c, a0, g.read32(base + 72u));
                g.cycles(4);
                if (c.r[a0].d[0] != 0ull) {
                    std::uint32_t method = g.read32(c.r[a0].w[0] + 16u);
                    method = g.read32(method + 8u);
                    g.cycles(4);
                    li(c, a1, 1u);
                    co_await g.invoke(method, 0x001543D8u);
                }
                g.write32(base + 72u, 0u);
                li(c, a0, g.read32(base + 76u));
                g.cycles(4);
                if (c.r[a0].d[0] != 0ull) {
                    std::uint32_t method = g.read32(c.r[a0].w[0] + 8u);
                    method = g.read32(method + 8u);
                    g.cycles(4);
                    li(c, a1, 1u);
                    co_await g.invoke(method, 0x001543F8u);
                }
                g.write32(base + 76u, 0u);
                li(c, v1, 4u);
                g.write16(entry, static_cast<std::uint16_t>(c.r[v1].w[0]));
                done = true;
                g.write16(base + 60u, 0u);
                g.cycles(5);
            }
        }
        g.cycles(2);
        again = done;
        if (again) {
            co_await g.loop(0x001542C4u);
        }
    } while (again);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_00157C10: llama a FUN_0013EE30 con +256 y, si la media palabra +886 no es 255, limpia +898, +1512 y +1513,
// libera +1532 (FUN_00101F90) y +916 (FUN_0034C030). Si el byte +885 es cero primero libera +1536, los objetos +1520 y
// +1528 (solo si el byte +1516 es cero; tabla +12, +8), +1524 (tabla +20, +8), +964 y +960 (si el byte +980 no es cero),
// pone +884 en 1, llama a FUN_00157E90 con a1 a t2 en 1, a FUN_00157DD0 con +948 y a FUN_00155A50. Siempre termina
// liberando +968 (tabla +276, +8) y +972 (tabla +16, +8) y llamando a FUN_00157FB0 y FUN_0014F8B0.
Task release_stream_157c10(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    g.cycles(6);
    li(c, a0, g.read32(base + 256u));
    co_await g.invoke(0x0013EE30u, 0x00157C28u);
    c.r[a0].d[0] = g.read16(base + 886u);
    li(c, v1, 255u);
    g.cycles(4);
    if (c.r[a0].d[0] == c.r[v1].d[0]) {
        g.cycles(5);
        co_return c.r[v0].d[0];
    }
    g.write8(base + 898u, 0u);
    li(c, a1, 0x00150000u);
    g.write8(base + 1512u, 0u);
    g.write8(base + 1513u, 0u);
    li(c, a0, g.read32(base + 1532u));
    g.cycles(7);
    li(c, a1, c.r[a1].w[0] + 11344u);
    co_await g.invoke(0x00101F90u, 0x00157C5Cu);
    li(c, a0, base + 916u);
    g.cycles(3);
    g.write32(base + 1532u, 0u);
    co_await g.invoke(0x0034C030u, 0x00157C68u);
    c.r[v0].d[0] = g.read8(base + 885u);
    g.cycles(3);
    if (c.r[v0].d[0] != 0ull) {
        li(c, a0, g.read32(base + 968u));
        g.cycles(1);
    } else {
        g.cycles(2);
        li(c, a0, g.read32(base + 1536u));
        co_await g.invoke(0x00100380u, 0x00157CD4u);
        g.write32(base + 1536u, 0u);
        c.r[v0].d[0] = g.read8(base + 1516u);
        g.cycles(4);
        if (c.r[v0].d[0] == 0ull) {
            li(c, a0, g.read32(base + 1520u));
            g.cycles(3);
            if (c.r[a0].d[0] != 0ull) {
                std::uint32_t method = g.read32(c.r[a0].w[0] + 12u);
                method = g.read32(method + 8u);
                g.cycles(4);
                li(c, a1, 1u);
                co_await g.invoke(method, 0x00157D00u);
            }
            li(c, a0, g.read32(base + 1528u));
            g.cycles(3);
            if (c.r[a0].d[0] != 0ull) {
                std::uint32_t method = g.read32(c.r[a0].w[0] + 12u);
                method = g.read32(method + 8u);
                g.cycles(4);
                li(c, a1, 1u);
                co_await g.invoke(method, 0x00157D1Cu);
            }
        }
        g.write32(base + 1520u, 0u);
        g.write8(base + 1516u, 0u);
        li(c, a0, g.read32(base + 1524u));
        g.cycles(5);
        if (c.r[a0].d[0] != 0ull) {
            std::uint32_t method = g.read32(c.r[a0].w[0] + 20u);
            method = g.read32(method + 8u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(method, 0x00157D40u);
        }
        g.write32(base + 1524u, 0u);
        g.cycles(3);
        li(c, a0, g.read32(base + 964u));
        co_await g.invoke(0x00100380u, 0x00157D4Cu);
        g.write32(base + 964u, 0u);
        c.r[v0].d[0] = g.read8(base + 980u);
        g.cycles(4);
        if (c.r[v0].d[0] != 0ull) {
            g.write8(base + 980u, 0u);
            g.cycles(3);
            li(c, a0, g.read32(base + 960u));
            co_await g.invoke(0x00100380u, 0x00157DB0u);
            g.cycles(2);
            g.write32(base + 960u, 0u);
            co_await g.loop(0x00157D5Cu);
        }
        li(c, a1, 1u);
        c.r[a0].d[0] = self;
        g.write8(base + 884u, static_cast<std::uint8_t>(c.r[a1].w[0]));
        c.r[a2].d[0] = c.r[a1].d[0];
        c.r[a3].d[0] = c.r[a1].d[0];
        c.r[t0].d[0] = c.r[a1].d[0];
        c.r[t1].d[0] = c.r[a1].d[0];
        g.cycles(9);
        c.r[t2].d[0] = c.r[a1].d[0];
        co_await g.invoke(0x00157E90u, 0x00157D80u);
        li(c, a0, g.read32(base + 948u));
        g.cycles(3);
        li(c, a1, 1u);
        co_await g.invoke(0x00157DD0u, 0x00157D8Cu);
        c.r[a0].d[0] = self;
        c.r[a1].d[0] = 0ull;
        g.cycles(4);
        g.write32(base + 948u, 0u);
        co_await g.invoke(0x00155A50u, 0x00157D9Cu);
        g.cycles(2);
        li(c, a0, g.read32(base + 968u));
        co_await g.loop(0x00157C78u);
    }
    g.cycles(2);
    if (c.r[a0].d[0] != 0ull) {
        std::uint32_t method = g.read32(c.r[a0].w[0] + 276u);
        method = g.read32(method + 8u);
        g.cycles(4);
        li(c, a1, 1u);
        co_await g.invoke(method, 0x00157C90u);
    }
    g.write32(base + 968u, 0u);
    li(c, a0, g.read32(base + 972u));
    g.cycles(4);
    if (c.r[a0].d[0] != 0ull) {
        std::uint32_t method = g.read32(c.r[a0].w[0] + 16u);
        method = g.read32(method + 8u);
        g.cycles(4);
        li(c, a1, 1u);
        co_await g.invoke(method, 0x00157CB0u);
    }
    c.r[a0].d[0] = self;
    g.cycles(3);
    g.write32(base + 972u, 0u);
    co_await g.invoke(0x00157FB0u, 0x00157CBCu);
    g.cycles(2);
    c.r[a0].d[0] = self;
    co_await g.invoke(0x0014F8B0u, 0x00157CC4u);
    g.cycles(2);
    co_await g.loop(0x00157C38u);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_001575A0: intenta cerrar el objeto de a0. Si la halfword +886 es 255 devuelve 1; si el byte +884 ya esta
// activo devuelve 0. Si no, cuenta los canales activos: bytes +976..+981 con su puntero (+1044, +1132, +1220,
// +1308, +1396, +1484) distinto de 0. Si hay alguno devuelve 1; si no hay ninguno llama a los metodos +128, +132 y
// +136 de la tabla +276 cuando +900, +960 y +964 son distintos de 0, pone +884 = 1 y devuelve 0.
Task try_close_1575a0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    li(c, v1, 255u);
    li(c, a1, 1u);
    c.r[a0].d[0] = g.read16(base + 886u);
    g.cycles(9);
    c.r[v0].d[0] = 1ull;
    if (c.r[a0].d[0] != c.r[v1].d[0]) {
        c.r[v1].d[0] = g.read8(base + 884u);
        g.cycles(3);
        if (c.r[v1].d[0] == 0ull) {
            c.r[v1].d[0] = g.read8(base + 976u);
            g.cycles(3);
            c.r[a0].d[0] = 0ull;
            if (c.r[v1].d[0] != 0ull) {
                li(c, v1, g.read32(base + 1044u));
                g.cycles(3);
                if (c.r[v1].d[0] != 0ull) {
                    c.r[a0].d[0] = c.r[a1].d[0] & 65535ull;
                    g.cycles(1);
                }
            }
            static const std::uint32_t chan[5][2] = {
                {977u, 1132u}, {978u, 1220u}, {979u, 1308u}, {980u, 1396u}, {981u, 1484u}};
            for (const auto &ch : chan) {
                c.r[v1].d[0] = g.read8(base + ch[0]);
                g.cycles(3);
                if (c.r[v1].d[0] != 0ull) {
                    li(c, v1, g.read32(base + ch[1]));
                    g.cycles(3);
                    if (c.r[v1].d[0] != 0ull) {
                        li(c, v1, c.r[a0].w[0] + 1u);
                        c.r[a0].d[0] = c.r[v1].d[0] & 65535ull;
                        g.cycles(2);
                    }
                }
            }
            c.r[v1].d[0] = c.r[a0].d[0] & 65535ull;
            g.cycles(3);
            if (c.r[v1].d[0] == 0ull) {
                li(c, v0, g.read32(base + 900u));
                g.cycles(3);
                if (c.r[v0].d[0] != 0ull) {
                    std::uint32_t method = g.read32(base + 276u);
                    method = g.read32(method + 128u);
                    g.cycles(4);
                    c.r[a0].d[0] = self;
                    co_await g.invoke(method, 0x001576DCu);
                    g.cycles(2);
                    li(c, v0, g.read32(base + 960u));
                    co_await g.loop(0x001576A8u);
                } else {
                    li(c, v0, g.read32(base + 960u));
                    g.cycles(1);
                }
                g.cycles(2);
                if (c.r[v0].d[0] != 0ull) {
                    std::uint32_t method = g.read32(base + 276u);
                    method = g.read32(method + 132u);
                    g.cycles(4);
                    c.r[a0].d[0] = self;
                    co_await g.invoke(method, 0x001576F4u);
                    g.cycles(2);
                    li(c, v0, g.read32(base + 964u));
                    co_await g.loop(0x001576B4u);
                } else {
                    li(c, v0, g.read32(base + 964u));
                    g.cycles(1);
                }
                g.cycles(2);
                if (c.r[v0].d[0] != 0ull) {
                    std::uint32_t method = g.read32(base + 276u);
                    method = g.read32(method + 136u);
                    g.cycles(4);
                    c.r[a0].d[0] = self;
                    co_await g.invoke(method, 0x0015770Cu);
                    g.cycles(2);
                    li(c, v1, 1u);
                    co_await g.loop(0x001576C0u);
                } else {
                    li(c, v1, 1u);
                    g.cycles(1);
                }
                c.r[v0].d[0] = 0ull;
                g.cycles(3);
                g.write8(base + 884u, static_cast<std::uint8_t>(c.r[v1].w[0]));
            }
        } else {
            c.r[v0].d[0] = 0ull;
            g.cycles(1);
        }
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_00274530: arma una cabecera TIM2 de ancho a0 por alto a1. a2 es el formato (3: 4 bytes por pixel, 2: 3 bytes,
// 1: 2 bytes, 5: 1 byte, otro: medio byte) y a3 el modo de paleta (0 sin paleta, 1 o 3). Pide la memoria con
// FUN_00100480 (datos mas 144 bytes de cabecera y la paleta) y llena la cabecera de archivo y la de imagen alineada.
Task build_tim2_header_274530(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t width = c.r[a0].d[0];
    const std::uint64_t height = c.r[a1].d[0];
    std::uint64_t bytes = word(3u);
    std::uint64_t format = 0ull;
    g.cycles(13);
    if (c.r[a2].d[0] == bytes) {
        format = bytes & 255ull;
        g.cycles(3);
        bytes = word(4u);
        co_await g.loop(0x00274594u);
    } else {
        li(c, v0, 2u);
        g.cycles(3);
        if (c.r[a2].d[0] == c.r[v0].d[0]) {
            g.cycles(2);
            format = c.r[v0].d[0] & 255ull;
            co_await g.loop(0x00274594u);
        } else {
            bytes = word(1u);
            g.cycles(3);
            if (c.r[a2].d[0] == bytes) {
                format = bytes & 255ull;
                g.cycles(3);
                bytes = c.r[v0].d[0];
                co_await g.loop(0x00274594u);
            } else {
                li(c, v0, 5u);
                g.cycles(3);
                if (c.r[a2].d[0] == c.r[v0].d[0]) {
                    g.cycles(2);
                    format = c.r[v0].d[0] & 255ull;
                } else {
                    format = 4ull;
                    g.cycles(1);
                }
            }
        }
    }
    mmi::mult(c, 0, static_cast<std::uint32_t>(width), static_cast<std::uint32_t>(height));
    c.r[v0].d[0] = c.lo.d[0];
    mmi::mult(c, 0, static_cast<std::uint32_t>(bytes), c.r[v0].w[0]);
    std::uint64_t image_size = c.lo.d[0];
    c.r[v1].d[0] = format & 255ull;
    li(c, v0, 4u);
    g.cycles(6);
    if (c.r[v1].d[0] == c.r[v0].d[0]) {
        image_size = word(static_cast<std::uint32_t>(image_size) >> 1);
        g.cycles(1);
    }
    g.cycles(2);
    std::uint64_t clut_size = 0ull;
    std::uint64_t colors = 0ull;
    std::uint64_t clut_type = 0ull;
    if (c.r[a3].d[0] == 0ull) {
        g.cycles(4);
    } else {
        li(c, v0, 5u);
        g.cycles(3);
        if (c.r[v1].d[0] == c.r[v0].d[0]) {
            g.cycles(2);
            colors = 256ull;
        } else {
            colors = 16ull;
            g.cycles(1);
        }
        li(c, v0, 1u);
        g.cycles(3);
        if (c.r[a3].d[0] == c.r[v0].d[0]) {
            clut_type = c.r[v0].d[0] & 255ull;
            c.r[v0].d[0] = colors & 65535ull;
            g.cycles(4);
            clut_size = word(c.r[v0].w[0] << 1);
        } else {
            c.r[v0].d[0] = colors & 65535ull;
            clut_type = 3ull;
            clut_size = word(c.r[v0].w[0] << 2);
            g.cycles(3);
        }
    }
    li(c, v0, static_cast<std::uint32_t>(image_size) + 144u);
    g.cycles(3);
    li(c, a0, c.r[v0].w[0] + static_cast<std::uint32_t>(clut_size));
    co_await g.invoke(0x00100480u, 0x00274614u);
    const std::uint32_t file = c.r[v0].w[0];
    li(c, a0, 84u);
    li(c, v1, 73u);
    g.write8(file, 84u);
    li(c, a3, file + 16u);
    g.write8(file + 1u, 73u);
    li(c, a0, 77u);
    g.write8(file + 2u, 77u);
    li(c, v1, 50u);
    g.write8(file + 3u, 50u);
    li(c, a0, 4u);
    g.write8(file + 4u, 4u);
    li(c, v1, 1u);
    g.write8(file + 5u, 0u);
    li(c, a0, 48u);
    g.write16(file + 6u, 1u);
    for (std::uint32_t i = 8u; i < 16u; ++i) g.write8(file + i, 0u);
    li(c, v1, c.r[a3].w[0] + 48u);
    c.r[a1].d[0] = c.r[v1].d[0] & 127ull;
    g.write32(file + 24u, static_cast<std::uint32_t>(image_size));
    g.write32(file + 20u, static_cast<std::uint32_t>(clut_size));
    g.cycles(29);
    g.write16(file + 28u, 48u);
    const std::uint32_t pic = c.r[a3].w[0];
    if (c.r[a1].d[0] != 0ull) {
        c.r[v1].d[0] = g.read16(pic + 12u);
        li(c, a0, 128u);
        li(c, a0, c.r[a0].w[0] - c.r[a1].w[0]);
        c.r[a0].d[0] = c.r[a0].d[0] & 65535ull;
        li(c, v1, c.r[v1].w[0] + c.r[a0].w[0]);
        g.cycles(7);
        g.write16(pic + 12u, static_cast<std::uint16_t>(c.r[v1].w[0]));
        co_await g.loop(0x00274688u);
    }
    li(c, a2, g.read32(pic + 8u));
    li(c, v1, 1u);
    li(c, a1, g.read32(pic + 4u));
    c.r[a0].d[0] = g.read16(pic + 12u);
    li(c, a1, c.r[a2].w[0] + c.r[a1].w[0]);
    li(c, a0, c.r[a0].w[0] + c.r[a1].w[0]);
    g.write32(pic, c.r[a0].w[0]);
    g.write16(pic + 14u, static_cast<std::uint16_t>(colors));
    g.write8(pic + 16u, 0u);
    g.write8(pic + 17u, 1u);
    g.write8(pic + 18u, static_cast<std::uint8_t>(clut_type));
    g.write8(pic + 19u, static_cast<std::uint8_t>(format));
    g.write16(pic + 20u, static_cast<std::uint16_t>(width));
    g.write16(pic + 22u, static_cast<std::uint16_t>(height));
    st64(pic + 24u, 0ull);
    st64(pic + 32u, 0ull);
    g.write32(pic + 40u, 0u);
    g.cycles(19);
    g.write32(pic + 44u, 0u);
    g.cycles(10);
    co_return c.r[v0].d[0];
}

// FUN_0025D080: arma el modelo de a0 a partir del objeto a1 y el modelo a2. Para el objeto (FUN_0013EE30,
// FUN_0013D090) cuenta las piezas con el bit 8 en +8 (registros de 48 bytes); si hay alguna reserva en +272
// un arreglo (FUN_00100480) con un modelo de 288 bytes (FUN_00100590, FUN_00152050, FUN_00151F80), copia cada
// pieza marcada (FUN_0013EB80, FUN_0013D460, FUN_0013EA90) y lo prepara (FUN_001516F0, FUN_00327AB0,
// FUN_00327E60, FUN_00327E20, FUN_00327DF0 y los metodos +12 de +152 y +248). Devuelve 1, o 0 sin piezas.
Task build_model_25d080(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t target = 0u;
    const std::uint32_t self = c.r[a0].w[0];
    const std::uint32_t other = c.r[a2].w[0];
    const std::uint64_t object = c.r[a1].d[0];
    li(c, a0, g.read32(self + 256u));
    g.cycles(16);
    co_await g.invoke(0x0013EE30u, 0x0025D0C0u);
    g.cycles(2);
    c.r[a0].d[0] = object;
    co_await g.invoke(0x0013D090u, 0x0025D0C8u);
    const std::uint32_t data = c.r[v0].w[0];
    const std::uint64_t count = g.read16(data + 2u);
    c.r[a2].d[0] = 0ull;
    g.cycles(6);
    c.r[a1].d[0] = 0ull;
    if (count != 0ull) {
        li(c, a0, g.read32(data + 8u));
        g.cycles(1);
        for (;;) {
            c.r[v1].d[0] = c.r[a1].d[0] & 65535ull;
            li(c, v0, c.r[a0].w[0] + c.r[v1].w[0] * 48u);
            c.r[v0].d[0] = g.read16(c.r[v0].w[0] + 8u) & 8ull;
            g.cycles(9);
            if (c.r[v0].d[0] != 0ull) {
                c.r[a2].d[0] = (c.r[a2].d[0] + 1ull) & 65535ull;
                li(c, v0, c.r[a2].w[0]);
                g.cycles(2);
            }
            c.r[a1].d[0] = (c.r[a1].d[0] + 1ull) & 65535ull;
            li(c, v0, c.r[a1].w[0]);
            c.r[v0].d[0] = g.read16(data + 2u);
            c.r[v0].d[0] = c.r[a1].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
            g.cycles(6);
            if (c.r[v0].d[0] == 0ull) {
                break;
            }
            co_await g.loop(0x0025D0E4u);
        }
    }
    const std::uint64_t marked = c.r[a2].d[0] & 65535ull;
    g.cycles(3);
    if (marked == 0ull) {
        g.cycles(2);
        c.r[v0].d[0] = 0ull;
    } else {
        li(c, v0, 1u);
        g.write16(self + 264u, 1u);
        c.r[v0].d[0] = g.read16(self + 264u);
        g.cycles(5);
        li(c, a0, c.r[v0].w[0] << 2);
        co_await g.invoke(0x00100480u, 0x0025D150u);
        g.write32(self + 272u, c.r[v0].w[0]);
        g.cycles(3);
        li(c, a0, 288u);
        co_await g.invoke(0x00100590u, 0x0025D15Cu);
        g.cycles(2);
        const std::uint64_t model = c.r[v0].d[0];
        if (model != 0ull) {
            g.cycles(2);
            c.r[a0].d[0] = model;
            co_await g.invoke(0x00152050u, 0x0025D16Cu);
        }
        g.write32(g.read32(self + 272u), static_cast<std::uint32_t>(model));
        li(c, v0, g.read32(self + 272u));
        li(c, a0, g.read32(c.r[v0].w[0]));
        g.cycles(6);
        c.r[a1].d[0] = marked;
        co_await g.invoke(0x00151F80u, 0x0025D184u);
        g.cycles(4);
        if (count != 0ull) {
            std::uint32_t cursor = 0u;
            g.cycles(1);
            for (std::uint64_t i = 0ull;;) {
                li(c, v0, g.read32(data + 8u));
                c.r[a0].d[0] = i;
                li(c, v1, static_cast<std::uint32_t>(i) * 48u);
                li(c, v0, c.r[v0].w[0] + c.r[v1].w[0]);
                c.r[v0].d[0] = (g.read16(c.r[v0].w[0] + 8u) & 8ull) != 0ull ? 1ull : 0ull;
                g.cycles(11);
                if (c.r[v0].d[0] != 0ull) {
                    li(c, a1, g.read32(other + 272u));
                    li(c, a2, c.r[a0].w[0] << 2);
                    li(c, a0, g.read32(self + 272u));
                    li(c, a1, g.read32(c.r[a1].w[0] + c.r[a2].w[0]));
                    li(c, a0, g.read32(c.r[a0].w[0]));
                    const std::uint64_t source = word(g.read32(c.r[a1].w[0] + 56u));
                    li(c, a0, g.read32(c.r[a0].w[0] + 56u));
                    li(c, a1, g.read32(static_cast<std::uint32_t>(source)));
                    const std::uint64_t dest = word(c.r[a0].w[0] + cursor);
                    c.r[a0].d[0] = dest;
                    c.r[v1].sd[0] = static_cast<std::int32_t>(0x00110000u);
                    c.r[v0].sd[0] = static_cast<std::int32_t>(0x01000000u);
                    c.r[v0].d[0] |= 257ull;
                    c.r[v1].d[0] &= c.r[a1].d[0];
                    const std::uint64_t flags = c.r[v1].d[0] | c.r[v0].d[0];
                    g.cycles(18);
                    c.r[a1].d[0] = flags;
                    co_await g.invoke(0x0013EB80u, 0x0025D2ECu);
                    li(c, a2, g.read32(other + 868u));
                    c.r[a1].d[0] = source;
                    c.r[a3].d[0] = flags;
                    g.cycles(5);
                    c.r[a0].d[0] = dest;
                    co_await g.invoke(0x0013D460u, 0x0025D300u);
                    li(c, v0, g.read32(self + 272u));
                    li(c, a1, g.read32(c.r[v0].w[0]));
                    g.cycles(4);
                    c.r[a0].d[0] = dest;
                    co_await g.invoke(0x0013EA90u, 0x0025D310u);
                    g.cycles(2);
                    cursor += 28u;
                    co_await g.loop(0x0025D1C4u);
                }
                i = (i + 1ull) & 65535ull;
                li(c, v0, static_cast<std::uint32_t>(i));
                c.r[v0].d[0] = i < count ? 1ull : 0ull;
                g.cycles(5);
                if (c.r[v0].d[0] == 0ull) {
                    break;
                }
                co_await g.loop(0x0025D198u);
            }
        }
        li(c, v0, g.read32(self + 272u));
        g.write16(g.read32(c.r[v0].w[0]) + 50u, 0u);
        li(c, v0, g.read32(self + 272u));
        li(c, a0, g.read32(c.r[v0].w[0]));
        g.cycles(7);
        li(c, a1, 128u);
        co_await g.invoke(0x001516F0u, 0x0025D1F4u);
        li(c, a2, 1u);
        li(c, v1, 4u);
        c.r[a1].d[0] = 0ull;
        c.r[a3].d[0] = 1ull;
        c.r[t0].d[0] = 1ull;
        c.r[t1].d[0] = 0ull;
        li(c, v0, g.read32(g.read32(self + 272u)));
        g.write16(c.r[v0].w[0] + 48u, static_cast<std::uint16_t>(c.r[v1].w[0]));
        li(c, v0, g.read32(g.read32(self + 272u)));
        g.cycles(13);
        li(c, a0, c.r[v0].w[0] + 144u);
        co_await g.invoke(0x00327AB0u, 0x0025D228u);
        li(c, a1, 1u);
        c.r[a2].d[0] = 0ull;
        c.r[a3].d[0] = 0ull;
        li(c, t0, 3u);
        li(c, v0, g.read32(g.read32(self + 272u)));
        const std::uint64_t part = word(c.r[v0].w[0] + 240u);
        g.cycles(9);
        c.r[a0].d[0] = part;
        co_await g.invoke(0x00327E60u, 0x0025D24Cu);
        c.r[a0].d[0] = part;
        c.r[a1].d[0] = 0ull;
        g.cycles(4);
        c.r[a2].d[0] = 0ull;
        co_await g.invoke(0x00327E20u, 0x0025D25Cu);
        c.r[a0].d[0] = part;
        li(c, a1, 1u);
        g.cycles(4);
        li(c, a2, 2u);
        co_await g.invoke(0x00327DF0u, 0x0025D26Cu);
        li(c, v0, g.read32(g.read32(self + 272u)));
        target = g.read32(c.r[v0].w[0] + 152u);
        target = g.read32(target + 12u);
        g.cycles(6);
        li(c, a0, c.r[v0].w[0] + 144u);
        co_await g.invoke(target, 0x0025D284u);
        li(c, v0, g.read32(g.read32(self + 272u)));
        target = g.read32(c.r[v0].w[0] + 248u);
        target = g.read32(target + 12u);
        g.cycles(6);
        li(c, a0, c.r[v0].w[0] + 240u);
        co_await g.invoke(target, 0x0025D29Cu);
        g.cycles(2);
        li(c, v0, 1u);
    }
    g.cycles(12);
    co_return c.r[v0].d[0];
}

// FUN_003AE010: lee el estado de la tarjeta con FUN_0012DF98 (a0+1128, a0+1132). Si respondio 1 pone 4 en +1136
// y traduce el codigo de +1132 a un error en +1140 (0 o desconocido dejan 3 en +1136; 13, 0x9004, 0x8004 y
// 0x8003 no tocan nada). Devuelve 1 si FUN_0012DF98 devolvio 0.
Task card_status_3ae010(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = c.r[a0].w[0];
    struct Code {
        std::uint32_t code;
        std::uint32_t error;
    };
    static constexpr std::uint32_t kQuiet[4] = {13u, 36868u, 32772u, 32771u};
    static constexpr Code kCodes[17] = {
        {134u, 7u},   {47u, 6u},    {36865u, 9u},  {36866u, 10u}, {90u, 10u},  {23u, 13u},
        {28u, 13u},   {17u, 13u},   {19u, 12u},    {111u, 11u},   {22u, 11u},  {20u, 11u},
        {32769u, 11u}, {91u, 11u},  {32770u, 11u}, {16u, 11u},    {2u, 8u},
    };
    li(c, a0, self + 1128u);
    g.cycles(7);
    li(c, a1, self + 1132u);
    co_await g.invoke(0x0012DF98u, 0x003AE02Cu);
    li(c, v1, 1u);
    g.cycles(3);
    if (c.r[v0].d[0] == c.r[v1].d[0]) {
        li(c, v1, 4u);
        g.write32(self + 1136u, 4u);
        c.r[v1].d[0] = g.read16(self + 1132u);
        g.cycles(5);
        bool store = false;
        bool other = true;
        if (c.r[v1].d[0] == 0ull) {
            li(c, v1, 3u);
            g.cycles(1);
        } else {
            li(c, a0, 36867u);
            g.cycles(3);
            if (c.r[v1].d[0] == c.r[a0].d[0]) {
                li(c, v1, 24u);
                store = true;
            } else {
                bool quiet = false;
                for (const std::uint32_t code : kQuiet) {
                    li(c, a0, code);
                    g.cycles(3);
                    if (c.r[v1].d[0] == c.r[a0].d[0]) {
                        quiet = true;
                        break;
                    }
                }
                if (quiet) {
                    other = false;
                } else {
                    for (const Code &k : kCodes) {
                        li(c, a0, k.code);
                        g.cycles(3);
                        if (c.r[v1].d[0] == c.r[a0].d[0]) {
                            li(c, v1, k.error);
                            store = true;
                            break;
                        }
                    }
                    if (!store) {
                        g.cycles(2);
                        li(c, v1, 3u);
                    }
                }
            }
        }
        if (store) {
            g.cycles(3);
            g.write32(self + 1140u, c.r[v1].w[0]);
        } else if (other) {
            g.write32(self + 1136u, c.r[v1].w[0]);
            g.cycles(1);
        }
    }
    c.r[v0].d[0] = c.r[v0].d[0] == 0ull ? 1ull : 0ull;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

}  // namespace
