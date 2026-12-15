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
    const std::uint32_t base = static_cast<std::uint32_t>(object);
    g.cycles(6);
    co_await g.invoke(0x00136ED0u, 0x0013B358u, object, 0);
    li(c, v1, 0x004B9998u);
    li(c, v0, 0x004B99A4u);
    g.write32(base + 56u, 0x004B9990u);
    g.write32(base + 20u, 0x004B9998u);
    g.write32(base + 36u, 0x004B99A4u);
    g.cycles(17);
    co_await g.invoke(0x001020B0u, 0x0013B39Cu, base + 60u, 0x0013CFD0u, 0x00135EC0u, 336u, 2u);
    li(c, v1, 1u);
    g.write8(base + 52u, 1u);
    g.cycles(7);
    co_return object;
}

// FUN_0031BBB0: llama a FUN_00322DF0 con a0-a3 como llegaron; despues guarda 0x4CC170 en +0, 0 en +4, a2 en +8, los 16 bits
// bajos de a3 en +12 y a1 en +16 (todo de a0) y devuelve a0. v1 queda en 0x4CC170.
Task construct_31bbb0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t object = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(object);
    const std::uint32_t second = static_cast<std::uint32_t>(g.arg(1));
    const std::uint32_t third = static_cast<std::uint32_t>(g.arg(2));
    const std::uint64_t low16 = g.arg(3) & 0xFFFFu;
    g.cycles(11);
    co_await g.invoke(0x00322DF0u, 0x0031BBDCu);
    li(c, v1, 0x004CC170u);
    g.write32(base + 12u, static_cast<std::uint32_t>(low16));
    g.write32(base + 8u, third);
    g.write32(base + 16u, second);
    g.write32(base, 0x004CC170u);
    g.write32(base + 4u, 0u);
    g.cycles(16);
    co_return object;
}

// FUN_00352720: arma en su marco (sp+16) los valores 0, 0, 512, 512 y llama a FUN_0031F0D0 con a0 como llego, a1 = sp+16, a2 = 0,
// a3 = 1, t0 = 3 si la palabra en gp-28620 es 2 (si no, 2), t1 = 0, t2 = 0, t3 = 49. f0 queda en 512 (entero) antes de llamar.
// Devuelve lo que devuelve esa llamada.
Task call_31f0d0_with_512_352720(Guest &g) {
    Cpu &c = *g.c;
    const bool is_two = ld32(reg(c, gp) - 28620u) == 2u;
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
    const std::uint64_t result = co_await g.invoke(0x0031F0D0u, 0x00352784u);
    g.cycles(3);
    co_return result;
}

// FUN_00137320: task_add_child_00137320 (F-0148). a0 = padre, a1 = hijo. Llama a FUN_00137400 con a0 = palabra +40 del padre;
// despues guarda esa palabra en +40 del hijo, 2 en pantalla::estado (+48) y 0 en los 16 bits de +0 del hijo, llama al metodo +72
// de la tabla del hijo (+56) con a0 = hijo y al metodo +56 de la tabla del padre con (padre, hijo). Devuelve 1.
Task task_add_child_00137320(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t parent = g.arg(0);
    const std::uint64_t child = g.arg(1);
    const std::uint32_t child_base = static_cast<std::uint32_t>(child);
    const std::uint64_t first = word(g.read32(parent + 40u));
    g.cycles(10);
    co_await g.invoke(0x00137400u, 0x00137348u, first);
    g.write32(child_base + 40u, static_cast<std::uint32_t>(first));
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
    const std::uint32_t base = static_cast<std::uint32_t>(object);
    li(c, v1, 0x004CC6F0u);
    li(c, v0, 0xFFFFFFFFu);
    g.write32(base, 0u);
    g.write32(base + 8u, 0x004CC6F0u);
    g.cycles(13);
    g.write32(base + 4u, 0xFFFFFFFFu);
    if (text != 0u) {
        g.cycles(2);
        const std::uint64_t length = co_await g.invoke(0x00127558u, 0x0032414Cu, text);
        g.cycles(2);
        const std::uint64_t buffer = co_await g.invoke(0x00100480u, 0x00324154u, static_cast<std::uint32_t>(length) + 1u);
        g.write32(base, static_cast<std::uint32_t>(buffer));
        g.cycles(4);
        co_await g.invoke(0x00127440u, 0x00324164u, buffer, text);
    }
    g.cycles(6);
    co_return object;
}

// FUN_001370C0: con a0 distinto de 0 guarda 0x4B96E0 en +16; si la palabra +0 no es 0 llama a operator_delete_array_00100380 con
// esa palabra - 16; guarda 0 en +0. Si los 16 bits bajos de a1 (con signo) son mayores que 0 llama a operator_delete_00100400(a0).
// Devuelve a0.
Task destruct_1370c0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t object = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    const std::uint32_t base = static_cast<std::uint32_t>(object);
    g.cycles(7);
    if (object != 0u) {
        g.write32(base + 16u, 0x004B96E0u);
        const std::uint32_t array = g.read32(base);
        li(c, v0, array);
        g.cycles(6);
        if (array != 0u) {
            g.cycles(2);
            co_await g.invoke(0x00100380u, 0x001370FCu, array - 16u);
        }
        const std::int64_t low = static_cast<std::int16_t>(flags & 0xFFFFu);
        c.r[v0].sd[0] = low;
        g.cycles(4);
        g.write32(base, 0u);
        if (low > 0) {
            g.cycles(2);
            co_await g.invoke(0x00100400u, 0x00137114u, object);
        }
    }
    g.cycles(6);
    co_return object;
}

// FUN_00137990: con a0 distinto de 0 guarda 0x4B9730 en +56, 0x4B9738 en +20 y 0x4B9744 en +36 y llama a
// task_destruct_00136DC0(a0, 0). Si los 16 bits bajos de a1 (con signo) son mayores que 0 llama a operator_delete_00100400(a0).
// Devuelve a0.
Task destruct_137990(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t object = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    const std::uint32_t base = static_cast<std::uint32_t>(object);
    g.cycles(7);
    if (object != 0u) {
        li(c, v1, 0x004B9738u);
        li(c, v0, 0x004B9744u);
        g.write32(base + 56u, 0x004B9730u);
        g.write32(base + 20u, 0x004B9738u);
        g.write32(base + 36u, 0x004B9744u);
        g.cycles(11);
        co_await g.invoke(0x00136DC0u, 0x001379D8u, object, 0);
        const std::int64_t low = static_cast<std::int16_t>(flags & 0xFFFFu);
        c.r[v0].sd[0] = low;
        g.cycles(4);
        if (low > 0) {
            g.cycles(2);
            co_await g.invoke(0x00100400u, 0x001379F0u, object);
        }
    }
    g.cycles(6);
    co_return object;
}

// FUN_00138AE0: con a0 distinto de 0 guarda 0x4B9880 en +56, 0x4B9888 en +20 y 0x4B9894 en +36 y llama a
// task_destruct_00136DC0(a0, 0). Si los 16 bits bajos de a1 (con signo) son mayores que 0 llama a operator_delete_00100400(a0).
// Devuelve a0.
Task destruct_138ae0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t object = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    const std::uint32_t base = static_cast<std::uint32_t>(object);
    g.cycles(7);
    if (object != 0u) {
        li(c, v1, 0x004B9888u);
        li(c, v0, 0x004B9894u);
        g.write32(base + 56u, 0x004B9880u);
        g.write32(base + 20u, 0x004B9888u);
        g.write32(base + 36u, 0x004B9894u);
        g.cycles(11);
        co_await g.invoke(0x00136DC0u, 0x00138B28u, object, 0);
        const std::int64_t low = static_cast<std::int16_t>(flags & 0xFFFFu);
        c.r[v0].sd[0] = low;
        g.cycles(4);
        if (low > 0) {
            g.cycles(2);
            co_await g.invoke(0x00100400u, 0x00138B40u, object);
        }
    }
    g.cycles(6);
    co_return object;
}

// FUN_00222AE0: con a0 distinto de 0 guarda 0x4C36C0 en +56, 0x4C36C8 en +20 y 0x4C36D4 en +36 y llama a
// task_destruct_00136DC0(a0, 0). Si los 16 bits bajos de a1 (con signo) son mayores que 0 llama a operator_delete_00100400(a0).
// Devuelve a0.
Task destruct_222ae0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t object = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    const std::uint32_t base = static_cast<std::uint32_t>(object);
    g.cycles(7);
    if (object != 0u) {
        li(c, v1, 0x004C36C8u);
        li(c, v0, 0x004C36D4u);
        g.write32(base + 56u, 0x004C36C0u);
        g.write32(base + 20u, 0x004C36C8u);
        g.write32(base + 36u, 0x004C36D4u);
        g.cycles(11);
        co_await g.invoke(0x00136DC0u, 0x00222B28u, object, 0);
        const std::int64_t low = static_cast<std::int16_t>(flags & 0xFFFFu);
        c.r[v0].sd[0] = low;
        g.cycles(4);
        if (low > 0) {
            g.cycles(2);
            co_await g.invoke(0x00100400u, 0x00222B40u, object);
        }
    }
    g.cycles(6);
    co_return object;
}

// FUN_00138B60: con a0 distinto de 0, mientras el byte +1 no sea 0 llama a FUN_00136940 con a0 = palabra +4 y pone el byte +1 en
// 0; despues pone el byte +0 en 0. Si los 16 bits bajos de a1 (con signo) son mayores que 0 llama a operator_delete_00100400(a0).
// Devuelve a0.
Task destruct_138b60(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t object = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    const std::uint32_t base = static_cast<std::uint32_t>(object);
    g.cycles(7);
    if (object != 0u) {
        const std::uint32_t pending = g.read8(base + 1u);
        li(c, v0, pending);
        g.cycles(3);
        if (pending != 0u) {
            g.cycles(2);
            co_await g.invoke(0x00136940u, 0x00138BB0u, g.read32(base + 4u));
            g.cycles(2);
            g.write8(base + 1u, 0u);
            co_await g.loop(0x00138B88u);
        }
        const std::int64_t low = static_cast<std::int16_t>(flags & 0xFFFFu);
        c.r[v0].sd[0] = low;
        g.cycles(4);
        g.write8(base, 0u);
        if (low > 0) {
            g.cycles(2);
            co_await g.invoke(0x00100400u, 0x00138BA0u, object);
        }
    }
    g.cycles(2 + 5);
    co_return object;
}

// FUN_0049AAB0: llama a FUN_0031A290 con (0x527570, 256, 256, 256); guarda 0x4CC060 en 0x527600; llama a FUN_001027D0 con
// (0x527570, 0x0031A680, 0x527560); llama a FUN_0031C550 con 0x527670; llama a FUN_001027D0 con (0x527670, 0x0031C500, 0x527660).
// Devuelve lo que devuelve la ultima llamada.
Task calls_49aab0(Guest &g) {
    Cpu &c = *g.c;
    g.cycles(8);
    co_await g.invoke(0x0031A290u, 0x0049AAD0u, 0x00527570u, 256u, 256u, 256u);
    li(c, v1, 0x004CC060u);
    li(c, v0, 0x00520000u);
    g.write32(0x00527600u, 0x004CC060u);
    g.cycles(11);
    co_await g.invoke(0x001027D0u, 0x0049AAFCu, 0x00527570u, 0x0031A680u, 0x00527560u);
    g.cycles(3);
    co_await g.invoke(0x0031C550u, 0x0049AB08u, 0x00527670u);
    g.cycles(7);
    const std::uint64_t result = co_await g.invoke(0x001027D0u, 0x0049AB24u, 0x00527670u, 0x0031C500u, 0x00527660u);
    g.cycles(3);
    co_return result;
}

// FUN_0013CF40: guarda los 16 bits bajos de a1 en +0 de a0 y 0 en el byte +2; llama a FUN_0031B060 con a0-a1 como llegaron y
// a FUN_0031ACF0 con (lo devuelto, los 16 bits de +0 con signo, 0); llama a FUN_00100590(16) y, si devuelve distinto de 0, a
// FUN_003296C0 con (ese puntero, lo que devolvio FUN_0031ACF0). Guarda ese puntero en +328, llama a FUN_00329470 con (palabra +328, 0)
// y a FUN_0013CDF0(a0). Devuelve lo que devuelve la ultima llamada.
Task calls_13cf40(Guest &g) {
    const std::uint64_t object = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(object);
    g.write16(base, static_cast<std::uint32_t>(g.arg(1)) & 0xFFFFu);
    g.write8(base + 2u, 0u);
    g.cycles(9);
    const std::uint64_t first = co_await g.invoke(0x0031B060u, 0x0013CF64u);
    const int low = static_cast<std::int16_t>(g.read16(base));
    g.cycles(4);
    const std::uint64_t second = co_await g.invoke(0x0031ACF0u, 0x0013CF74u, first, low, 0);
    g.cycles(3);
    const std::uint64_t block = co_await g.invoke(0x00100590u, 0x0013CF80u, 16u);
    g.cycles(2);
    if (block != 0u) {
        g.cycles(3);
        co_await g.invoke(0x003296C0u, 0x0013CF94u, block, second);
    }
    g.write32(base + 328u, static_cast<std::uint32_t>(block));
    g.cycles(4);
    co_await g.invoke(0x00329470u, 0x0013CFA4u, g.read32(base + 328u), 0);
    g.cycles(2);
    const std::uint64_t result = co_await g.invoke(0x0013CDF0u, 0x0013CFACu, object);
    g.cycles(6);
    co_return result;
}

// FUN_00102030: destroy_array_00102030. a0 = inicio, a1 = funcion, a2 = tamano, a3 = cantidad. Recorre de atras hacia adelante los
// a3 elementos de a2 bytes desde a0 + a2 * a3 y llama a a1 con (elemento, -1) para cada uno. hi/lo quedan con a2 * a3. Devuelve lo
// que devuelve la ultima llamada (v0 como llego si a3 es 0).
Task destroy_array_00102030(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t start_address = static_cast<std::uint32_t>(g.arg(0));
    const std::uint32_t function = static_cast<std::uint32_t>(g.arg(1));
    const std::uint32_t size = static_cast<std::uint32_t>(g.arg(2));
    std::uint64_t count = g.arg(3);
    g.cycles(4);
    mmi::mult(c, 0, size, static_cast<std::uint32_t>(count));
    c.r[v1].d[0] = c.lo.d[0];
    g.cycles(8);
    std::uint32_t element = start_address + c.r[v1].w[0];
    if (count != 0u) {
        for (;;) {
            element -= size;
            g.cycles(4);
            co_await g.invoke(function, 0x00102078u, element, -1);
            count = word(static_cast<std::uint32_t>(count) - 1u);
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

// FUN_00135DA0: con a0 distinto de 0 guarda 0x4B98D0 en +56, 0x4B98D8 en +20 y 0x4B98E4 en +36, llama a FUN_0013A890 con a0-a1
// como llegaron y a task_destruct_00136DC0(a0, 0). Si los 16 bits bajos de a1 (con signo) son mayores que 0 llama a
// operator_delete_00100400(a0). Devuelve a0.
Task destruct_135da0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t object = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    const std::uint32_t base = static_cast<std::uint32_t>(object);
    g.cycles(7);
    if (object != 0u) {
        li(c, v1, 0x004B98D8u);
        li(c, v0, 0x004B98E4u);
        g.write32(base + 56u, 0x004B98D0u);
        g.write32(base + 20u, 0x004B98D8u);
        g.write32(base + 36u, 0x004B98E4u);
        g.cycles(10);
        co_await g.invoke(0x0013A890u, 0x00135DE4u);
        g.cycles(3);
        co_await g.invoke(0x00136DC0u, 0x00135DF0u, object, 0);
        const std::int64_t low = static_cast<std::int16_t>(flags & 0xFFFFu);
        c.r[v0].sd[0] = low;
        g.cycles(4);
        if (low > 0) {
            g.cycles(2);
            co_await g.invoke(0x00100400u, 0x00135E08u, object);
        }
    }
    g.cycles(6);
    co_return object;
}

// FUN_00135EC0: con a0 distinto de 0 guarda 0x4B9668 en +332; si la palabra +328 no es 0 llama al metodo +8 de la tabla en su +0
// con (esa palabra, 1); pone +328 en 0. Si los 16 bits bajos de a1 (con signo) son mayores que 0 llama a
// operator_delete_00100400(a0). Devuelve a0.
Task destruct_135ec0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t object = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    const std::uint32_t base = static_cast<std::uint32_t>(object);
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
        const std::int64_t low = static_cast<std::int16_t>(flags & 0xFFFFu);
        c.r[v0].sd[0] = low;
        g.cycles(4);
        g.write32(base + 328u, 0u);
        if (low > 0) {
            g.cycles(2);
            co_await g.invoke(0x00100400u, 0x00135F1Cu, object);
        }
    }
    g.cycles(6);
    co_return object;
}

// FUN_0049AE30 (entrada de F-0012): llama a FUN_00327000 con (0x527AC0, 0, -1, 0); guarda 0x4CC828 en 0x527AC0; llama a
// operator_new_00100590(20) y, si devolvio distinto de 0, a FUN_00327000 con (lo devuelto, 0x100000, 0, 0). Guarda v0 como quedo
// en 0x527AC4 y llama a FUN_001027D0 con (0x527AC0, 0x3272A0, 0x527AB0). Devuelve lo que devuelve esa llamada.
Task init_49ae30(Guest &g) {
    Cpu &c = *g.c;
    g.cycles(10);
    co_await g.invoke(0x00327000u, 0x0049AE58u, 0x00527AC0u, 0, -1, 0);
    li(c, v1, 0x004CC828u);
    li(c, v0, 0x00520000u);
    g.write32(0x00527AC0u, 0x004CC828u);
    g.cycles(6);
    const std::uint64_t block = co_await g.invoke(0x00100590u, 0x0049AE70u, 20u);
    g.cycles(2);
    if (block != 0u) {
        g.cycles(5);
        co_await g.invoke(0x00327000u, 0x0049AE8Cu, block, 0x00100000u, 0, 0);
    }
    g.write32(0x00527AC4u, static_cast<std::uint32_t>(c.r[v0].d[0]));
    g.cycles(8);
    const std::uint64_t result = co_await g.invoke(0x001027D0u, 0x0049AEACu, 0x00527AC0u, 0x003272A0u, 0x00527AB0u);
    g.cycles(4);
    co_return result;
}

// FUN_00138590: si el byte +60 no es 0 lo pone en 0 y, para i = 0 y 1, llama a get_pads_00135C90 con los registros como estan
// y a FUN_0013AC40 con (lo devuelto, byte +112 + i, i). Devuelve v0 como quedo.
Task poll_two_138590(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = static_cast<std::uint32_t>(g.arg(0));
    const std::uint32_t flag = g.read8(base + 60u);
    li(c, v1, flag);
    g.cycles(7);
    if (flag != 0u) {
        g.write8(base + 60u, 0u);
        g.cycles(2);
        for (std::uint32_t i = 0; i < 2u; ++i) {
            if (i != 0u) co_await g.loop(0x001385BCu);
            g.cycles(2);
            const std::uint64_t pads = co_await g.invoke(0x00135C90u, 0x001385C4u);
            const std::uint32_t value = g.read8(base + i + 112u);
            g.cycles(7);
            co_await g.invoke(0x0013AC40u, 0x001385E0u, pads, value, i);
            li(c, v1, i + 1u < 2u ? 1u : 0u);
            g.cycles(5);
        }
        g.cycles(2);
        co_await g.loop(0x001385ACu);
    }
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_00314D90: con a0 distinto de 0 guarda 0x4CBCF0 en +0 y 0x4CBCFC en +4, llama a FUN_0010F470 con (palabra +32) y a
// FUN_003210E0 con (a0 + 4, 0). Si los 16 bits bajos de a1 (con signo) son mayores que 0 llama a operator_delete_00100400(a0).
// Devuelve a0.
Task destruct_314d90(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t object = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    const std::uint32_t base = static_cast<std::uint32_t>(object);
    g.cycles(7);
    if (object != 0u) {
        const std::uint32_t inner = g.read32(base + 32u);
        li(c, v1, 0x004CBCF0u);
        li(c, v0, 0x004CBCFCu);
        g.write32(base, 0x004CBCF0u);
        g.write32(base + 4u, 0x004CBCFCu);
        g.cycles(8);
        co_await g.invoke(0x0010F470u, 0x00314DCCu, inner);
        g.cycles(3);
        co_await g.invoke(0x003210E0u, 0x00314DD8u, base + 4u, 0);
        const std::int16_t low = static_cast<std::int16_t>(flags & 0xFFFFu);
        g.cycles(4);
        if (low <= 0) {
            g.cycles(5);
            co_return object;
        }
        g.cycles(2);
        co_await g.invoke(0x00100400u, 0x00314DF0u, object);
    }
    g.cycles(6);
    co_return object;
}

// FUN_0031AC70: llama a FUN_003205E0(20); si devolvio distinto de 0 llama a FUN_0031BBB0 con (lo devuelto, 0, a0 + 144 o 0 si a0
// es 0, 32) y se queda con lo que devuelve. Llama al metodo +8 de la tabla en +0 de la palabra +8 de ese valor con (esa palabra) y
// a FUN_00321590 con (lo devuelto, el valor). Devuelve 0.
Task create_31ac70(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t parent = g.arg(0);
    g.cycles(7);
    std::uint64_t holder = co_await g.invoke(0x003205E0u, 0x0031AC8Cu, 20u);
    g.cycles(3);
    if (holder != 0u) {
        g.cycles(2);
        std::uint64_t owner = parent;
        if (parent != 0u) {
            owner = word(static_cast<std::uint32_t>(parent) + 144u);
            g.cycles(1);
        }
        g.cycles(4);
        holder = co_await g.invoke(0x0031BBB0u, 0x0031ACB4u, holder, 0, owner, 32u);
        g.cycles(1);
    }
    const std::uint32_t inner = g.read32(static_cast<std::uint32_t>(holder) + 8u);
    const std::uint32_t method = g.read32(g.read32(inner) + 8u);
    g.cycles(5);
    const std::uint64_t made = co_await g.invoke(method, 0x0031ACCCu, inner);
    g.cycles(3);
    co_await g.invoke(0x00321590u, 0x0031ACD8u, made, holder);
    g.cycles(6);
    co_return 0;
}

// FUN_0031C270: llama a FUN_0031C430 con los registros como llegaron. Si la palabra +208 no es 0, para i desde (palabra +16 de su
// palabra +0) - 1 hasta 0 llama a FUN_003219E0 con (palabra +0 de la palabra +208, i) y al metodo +12 de la tabla en +32 de lo
// devuelto, con (lo devuelto, a0). Devuelve v0 como quedo.
Task call_each_reverse_31c270(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t object = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(object);
    g.cycles(6);
    co_await g.invoke(0x0031C430u, 0x0031C288u);
    const std::uint32_t holder = g.read32(base + 208u);
    li(c, v1, holder);
    g.cycles(3);
    if (holder != 0u) {
        const std::uint32_t count = g.read32(g.read32(holder) + 16u);
        li(c, v1, count);
        g.cycles(4);
        std::int32_t i = static_cast<std::int32_t>(count) - 1;
        if (static_cast<std::int32_t>(count) > 0) {
            for (;;) {
                const std::uint32_t list = g.read32(g.read32(base + 208u));
                g.cycles(4);
                const std::uint64_t item = co_await g.invoke(0x003219E0u, 0x0031C2B4u, list, i);
                const std::uint32_t method = g.read32(g.read32(static_cast<std::uint32_t>(item) + 32u) + 12u);
                g.cycles(5);
                co_await g.invoke(method, 0x0031C2C8u, item, object);
                li(c, v1, static_cast<std::uint32_t>(i));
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

// FUN_00134EB0: lee la palabra +16 de 0x511390 + 112 * a0 + 28 * a1. Si es 0 devuelve 99. Si no, llama a FUN_00134C98(a0) y lee
// el byte +112 de lo devuelto: si es 6 y el byte +113 es 2 devuelve 5; en otro caso devuelve el byte +112.
Task lookup_134eb0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t first = g.arg(0);
    const std::uint64_t second = g.arg(1);
    c.r[a2].d[0] = first;
    mmi::mult(c, 1, static_cast<std::uint32_t>(first), 112u);
    const std::uint32_t row = static_cast<std::uint32_t>(c.lo.d[1]);
    mmi::mult(c, 0, static_cast<std::uint32_t>(second), 28u);
    const std::uint32_t column = static_cast<std::uint32_t>(c.lo.d[0]);
    li(c, a0, column + row);
    const std::uint32_t entry = g.read32(0x00511390u + column + row + 16u);
    li(c, v1, entry);
    g.cycles(14);
    if (entry == 0u) {
        g.cycles(1 + 2);
        co_return 99u;
    }
    g.cycles(2);
    const std::uint64_t record = co_await g.invoke(0x00134C98u, 0x00134EF0u, first);
    const std::uint32_t at = static_cast<std::uint32_t>(record);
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
// con (a0 + 60, FUN_00135EC0, 336, 2) y a task_destruct_00136DC0(a0, 0). Si los 16 bits bajos de a1 (con signo) son mayores que 0
// llama a operator_delete_00100400(a0). Devuelve a0.
Task destruct_135e20(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t object = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    const std::uint32_t base = static_cast<std::uint32_t>(object);
    g.cycles(7);
    if (object != 0u) {
        li(c, v1, 0x004B9998u);
        li(c, v0, 0x004B99A4u);
        g.write32(base + 56u, 0x004B9990u);
        g.write32(base + 20u, 0x004B9998u);
        g.write32(base + 36u, 0x004B99A4u);
        g.cycles(15);
        co_await g.invoke(0x00102030u, 0x00135E78u, base + 60u, 0x00135EC0u, 336u, 2u);
        g.cycles(3);
        co_await g.invoke(0x00136DC0u, 0x00135E84u, object, 0);
        const std::int64_t low = static_cast<std::int16_t>(flags & 0xFFFFu);
        c.r[v0].sd[0] = low;
        g.cycles(4);
        if (low > 0) {
            g.cycles(2);
            co_await g.invoke(0x00100400u, 0x00135E9Cu, object);
        }
    }
    g.cycles(6);
    co_return object;
}

// FUN_00137040: con a0 distinto de 0 guarda 0x4B96F0 y despues 0x4B96E0 en +16; si la palabra +0 no es 0 llama a
// operator_delete_array_00100380 con esa palabra - 16; pone en 0 la palabra +0. Si los 16 bits bajos de a1 (con signo) son mayores
// que 0 llama a operator_delete_00100400(a0). Devuelve a0.
Task destruct_137040(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t object = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    const std::uint32_t base = static_cast<std::uint32_t>(object);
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
            co_await g.invoke(0x00100380u, 0x0013708Cu, array - 16u);
        }
        g.write32(base, 0u);
        g.cycles(1);
        const std::int64_t low = static_cast<std::int16_t>(flags & 0xFFFFu);
        c.r[v0].sd[0] = low;
        g.cycles(4);
        if (low > 0) {
            g.cycles(2);
            co_await g.invoke(0x00100400u, 0x001370A8u, object);
        }
    }
    g.cycles(6);
    co_return object;
}

// FUN_00135F40: con a0 distinto de 0 guarda 0x4BAC10 en +176 y 0x4BAC20 en +196; llama a FUN_0015E780 con a0-a1 como llegaron, a
// FUN_00159710(a0 + 784, -1), a FUN_00148A00(a0 + 672, -1) si a0 + 672 no es 0, y a FUN_00317CE0(a0, 0). Si los 16 bits bajos de
// a1 (con signo) son mayores que 0 llama a operator_delete_00100400(a0). Devuelve a0.
Task destruct_135f40(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t object = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    const std::uint32_t base = static_cast<std::uint32_t>(object);
    g.cycles(7);
    if (object != 0u) {
        li(c, v1, 0x004BAC10u);
        li(c, v0, 0x004BAC20u);
        g.write32(base + 176u, 0x004BAC10u);
        g.cycles(7);
        g.write32(base + 196u, 0x004BAC20u);
        co_await g.invoke(0x0015E780u, 0x00135F78u);
        g.cycles(3);
        co_await g.invoke(0x00159710u, 0x00135F84u, base + 784u, -1);
        li(c, a0, base + 672u);
        g.cycles(3);
        if (base + 672u != 0u) {
            g.cycles(2);
            co_await g.invoke(0x00148A00u, 0x00135F98u, base + 672u, -1);
        }
        g.cycles(3);
        co_await g.invoke(0x00317CE0u, 0x00135FA4u, object, 0);
        const std::int64_t low = static_cast<std::int16_t>(flags & 0xFFFFu);
        c.r[v0].sd[0] = low;
        g.cycles(4);
        if (low > 0) {
            g.cycles(2);
            co_await g.invoke(0x00100400u, 0x00135FBCu, object);
        }
    }
    g.cycles(6);
    co_return object;
}

// FUN_001365D0: con a0 distinto de 0 guarda 0x4B9650 en +144; si a0 + 240 no es 0 llama a FUN_0031C500(a0 + 272, -1) y, si a0 + 240
// sigue sin ser 0, a FUN_00321DF0(a0 + 244, 0); llama a FUN_0031A1B0(a0, 0). Si los 16 bits bajos de a1 (con signo) son mayores
// que 0 llama a operator_delete_00100400(a0). Devuelve a0.
Task destruct_1365d0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t object = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    const std::uint32_t base = static_cast<std::uint32_t>(object);
    g.cycles(7);
    if (object != 0u) {
        li(c, v1, 0x004B9650u);
        li(c, v0, base + 240u);
        g.write32(base + 144u, 0x004B9650u);
        g.cycles(5);
        if (base + 240u != 0u) {
            g.cycles(3);
            co_await g.invoke(0x0031C500u, 0x0013660Cu, base + 272u, -1);
            li(c, v0, base + 240u);
            g.cycles(3);
            if (base + 240u != 0u) {
                g.cycles(3);
                co_await g.invoke(0x00321DF0u, 0x00136624u, base + 244u, 0);
            }
        }
        g.cycles(3);
        co_await g.invoke(0x0031A1B0u, 0x00136630u, object, 0);
        const std::int64_t low = static_cast<std::int16_t>(flags & 0xFFFFu);
        c.r[v0].sd[0] = low;
        g.cycles(4);
        if (low > 0) {
            g.cycles(2);
            co_await g.invoke(0x00100400u, 0x00136648u, object);
        }
    }
    g.cycles(6);
    co_return object;
}

// FUN_001391D0: suma el float en 0x5116B8 al float +76. Segun los 16 bits +0 (en a1): 2 llama a FUN_00138D40 y los pone en 0; 1
// llama a FUN_00138D40; 0 les suma 1; otro valor no hace nada mas. Devuelve v0 como quedo.
Task step_state_1391d0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = static_cast<std::uint32_t>(g.arg(0));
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
        co_await g.invoke(0x00138D40u, 0x00139244u);
        g.write16(base, 0u);
        g.cycles(1 + 1 + 3);
        co_return c.r[v0].d[0];
    }
    li(c, v1, 1u);
    g.cycles(3);
    if (state == 1u) {
        g.cycles(2);
        co_await g.invoke(0x00138D40u, 0x00139234u);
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

// FUN_00101F30: llama a FUN_00102770 con los registros como llegaron.
Task call_102770_101f30(Guest &g) { return single_call(g, 4u, 0x00102770u, 0x00101F40u, 3u); }

// FUN_00102750: llama a FUN_00121888 con los registros como llegaron.
Task call_121888_102750(Guest &g) { return single_call(g, 4u, 0x00121888u, 0x00102760u, 3u); }

// FUN_0013B780: llama a vec3_dot_00323DD0 con los registros como llegaron.
Task call_vec3_dot_13b780(Guest &g) { return single_call(g, 4u, 0x00323DD0u, 0x0013B790u, 3u); }

// FUN_003D5020: llama a FUN_00076160 con a0 reducido a sus 16 bits bajos.
Task call_76160_3d5020(Guest &g) {
    Cpu &c = *g.c;
    c.r[a0].d[0] &= 0xFFFFull;
    return single_call(g, 4u, 0x00076160u, 0x003D5030u, 4u);
}

// 0049B440 (entrada de F-0012): llama a save_data_init_00393A50 con a0 = 0x527B80.
Task call_save_data_init_49b440(Guest &g) {
    Cpu &c = *g.c;
    li(c, a0, 0x00527B80u);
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

// FUN_00102720: igual que FUN_001026F0 (llama a la funcion en 0x3D3A00), con retorno propio.
Task call_pointer_3d3a00_102720(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t target = g.read32(0x003D3A00u);
    li(c, v0, target);
    return single_call(g, 6u, target, 0x00102738u, 3u);
}

// FUN_001388D0: llama a FUN_00138900 con a0 = (palabra +12 de a0) + 66 y a1 reducido a sus 16 bits bajos.
Task call_138900_1388d0(Guest &g) {
    Cpu &c = *g.c;
    c.r[a1].d[0] &= 0xFFFFull;
    const std::uint32_t member = g.read32(static_cast<std::uint32_t>(g.arg(0)) + 12u);
    li(c, v0, member);
    li(c, a0, member + 66u);
    return single_call(g, 6u, 0x00138900u, 0x001388E8u, 3u);
}

// FUN_00274390: llama a FUN_00314C60 con los registros como llegaron y despues a FUN_00314AB0 con (40, 128).
Task call_two_274390(Guest &g) {
    Cpu &c = *g.c;
    g.cycles(4);
    co_await g.invoke(0x00314C60u, 0x002743A0u);
    g.cycles(3);
    co_await g.invoke(0x00314AB0u, 0x002743ACu, 40u, 128u);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_0031B1C0: llama a FUN_00134EB0 con (palabra +44 de a0, palabra +48 de a0); devuelve 1 si el resultado es 6 y 0 si no.
Task result_is_6_31b1c0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = static_cast<std::uint32_t>(g.arg(0));
    const std::uint32_t second = g.read32(base + 48u);
    const std::uint32_t first = g.read32(base + 44u);
    g.cycles(5);
    const std::uint64_t result = co_await g.invoke(0x00134EB0u, 0x0031B1D4u, first, second);
    g.cycles(5);
    co_return (result ^ 6u) == 0u ? 1u : 0u;
}

// Comun a los envoltorios que liberan un campo: llama a destroy_new_array_00101F90 con (palabra +`offset` de a0, `dtor`),
// despues pone esa palabra en 0. Devuelve v0 como quedo.
Task destroy_field_then_clear(Guest &g, std::uint32_t offset, std::uint32_t dtor, std::uint32_t back) {
    Cpu &c = *g.c;
    const std::uint32_t base = static_cast<std::uint32_t>(g.arg(0));
    li(c, a0, g.read32(base + offset));
    li(c, a1, dtor);
    g.cycles(8);
    co_await g.invoke(0x00101F90u, back);
    g.write32(base + offset, 0u);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_00100230: llama a FUN_0031F200 con los registros como llegaron, guarda el byte bajo del a0 de entrada en 0x4EE314
// y llama a FUN_0031F1B0.
Task store_byte_between_calls_100230(Guest &g) {
    Cpu &c = *g.c;
    const std::uint8_t value = static_cast<std::uint8_t>(g.arg(0));
    g.cycles(5);
    co_await g.invoke(0x0031F200u, 0x00100244u);
    li(c, v0, 0x004F0000u);
    g.cycles(3);
    g.write8(0x004EE314u, value);
    co_await g.invoke(0x0031F1B0u, 0x00100250u);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_0031BB10: llama al metodo +16 del objeto en +8 de a0 y devuelve 1.
Task call_method_16_then_one_31bb10(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = g.read32(static_cast<std::uint32_t>(g.arg(0)) + 8u);
    const std::uint32_t target = g.read32(g.read32(object) + 16u);
    li(c, a0, object);
    g.cycles(7);
    co_await g.invoke(target, 0x0031BB2Cu);
    g.cycles(4);
    co_return 1u;
}

// 00492480 (entrada de F-0012): llama a FUN_001027D0 con (0x4EE310, 0x1006A0, 0x4EE300).
Task call_1027d0_492480(Guest &g) {
    Cpu &c = *g.c;
    li(c, a0, 0x004EE310u);
    li(c, a1, 0x001006A0u);
    li(c, a2, 0x004EE300u);
    return single_call(g, 9u, 0x001027D0u, 0x004924A4u, 3u);
}

// FUN_0031B250: llama al metodo +16 de a0 con a1 = 0x479098 y devuelve 1 si el resultado es 0, si no 0.
Task method_16_is_zero_31b250(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t target = g.read32(g.read32(static_cast<std::uint32_t>(g.arg(0))) + 16u);
    li(c, a1, 0x00479098u);
    g.cycles(7);
    const std::uint64_t result = co_await g.invoke(target, 0x0031B26Cu);
    g.cycles(5);
    co_return result == 0u ? 1u : 0u;
}

// CallFnPtrTable (00101F50): llama a RunFnPtrTable con (fnptr_table_4B9530, fnptr_table_4B9530_end, 0x4DD030, 0x4ED1DC).
Task call_fnptr_table_101f50(Guest &g) {
    Cpu &c = *g.c;
    li(c, a0, 0x004B9530u);
    li(c, a1, 0x004B9610u);
    li(c, a2, 0x004DD030u);
    li(c, a3, 0x004ED1DCu);
    return single_call(g, 11u, 0x00102800u, 0x00101F7Cu, 3u);
}

// FUN_0031B020: guarda a0 en gp - 30264 y a1 en gp - 30260, llama a FUN_001175B8 con (0x479070, 0, 0) y a FUN_00134798 con a0 = 0.
Task store_pair_then_call_31b020(Guest &g) {
    Cpu &c = *g.c;
    g.write32(c.r[gp].w[0] - 30264u, static_cast<std::uint32_t>(g.arg(0)));
    g.write32(c.r[gp].w[0] - 30260u, static_cast<std::uint32_t>(g.arg(1)));
    li(c, a0, 0x00479070u);
    c.r[a1].d[0] = 0u;
    c.r[a2].d[0] = 0u;
    g.cycles(9);
    co_await g.invoke(0x001175B8u, 0x0031B044u);
    g.cycles(2);
    c.r[a0].d[0] = 0u;
    co_await g.invoke(0x00134798u, 0x0031B04Cu);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_00136940: si la palabra +32 de a0 no es 0, llama a FUN_00136980 con ella; despues llama a FUN_00136CF0 con a0.
Task call_136980_if_set_then_136cf0_136940(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t member = g.read32(static_cast<std::uint32_t>(self) + 32u);
    li(c, a0, member);
    g.cycles(7);
    if (member != 0u) {
        g.cycles(2);
        co_await g.invoke(0x00136980u, 0x00136964u);
    }
    g.cycles(2);
    c.r[a0].d[0] = self;
    co_await g.invoke(0x00136CF0u, 0x0013696Cu);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_00137A40: llama a los metodos +80 y +84 de la tabla en +56 de a0, con a0.
Task call_methods_80_84_137a40(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    g.cycles(7);
    co_await g.invoke(g.read32(g.read32(base + 56u) + 80u), 0x00137A5Cu);
    const std::uint32_t second = g.read32(g.read32(base + 56u) + 84u);
    c.r[a0].d[0] = self;
    g.cycles(4);
    co_await g.invoke(second, 0x00137A6Cu);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_0031C550: guarda 0x4CC228 en +216 de a0, llama a FUN_003165B0, pone +208 en 0, llama a FUN_0031C430 con a0
// y devuelve el a0 de entrada.
Task set_table_then_calls_31c550(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    li(c, v0, 0x004CC228u);
    g.write32(base + 216u, 0x004CC228u);
    g.cycles(8);
    co_await g.invoke(0x003165B0u, 0x0031C570u);
    c.r[a0].d[0] = self;
    g.write32(base + 208u, 0u);
    g.cycles(3);
    co_await g.invoke(0x0031C430u, 0x0031C57Cu);
    g.cycles(5);
    co_return self;
}

// video_mode_select_003527D0: llama a FUN_002B5760 y guarda en gp - 28620 un 2 si los 16 bits bajos del resultado son 2,
// si no un 1. Devuelve el resultado.
Task video_mode_select_003527D0(Guest &g) {
    Cpu &c = *g.c;
    g.cycles(4);
    const std::uint64_t result = co_await g.invoke(0x002B5760u, 0x003527E0u);
    c.r[a0].d[0] = result & 0xFFFFull;
    const std::uint32_t mode = (result & 0xFFFFull) == 2u ? 2u : 1u;
    g.cycles(mode == 2u ? 4u : 5u);
    li(c, v1, mode);
    g.write32(c.r[gp].w[0] - 28620u, mode);
    g.cycles(4);
    co_return result;
}

// Comun a 0049ABA0, 0049ABE0 y 0049AC20 (entradas de F-0012): llama a FUN_0031BAE0 con `object` y despues a
// FUN_001027D0 con (`object`, 0x31BA90, `third`).
Task init_object_pair(Guest &g, std::uint32_t object, std::uint32_t third, std::uint32_t back1, std::uint32_t back2) {
    Cpu &c = *g.c;
    li(c, a0, object);
    g.cycles(5);
    co_await g.invoke(0x0031BAE0u, back1);
    li(c, a0, object);
    li(c, a1, 0x0031BA90u);
    li(c, a2, third);
    g.cycles(7);
    co_await g.invoke(0x001027D0u, back2);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// 0049ABA0 (entrada de F-0012): init_object_pair con (0x479090, 0x527788).
Task init_object_49aba0(Guest &g) { return init_object_pair(g, 0x00479090u, 0x00527788u, 0x0049ABB4u, 0x0049ABD0u); }

// 0049ABE0 (entrada de F-0012): init_object_pair con (0x479098, 0x527798).
Task init_object_49abe0(Guest &g) { return init_object_pair(g, 0x00479098u, 0x00527798u, 0x0049ABF4u, 0x0049AC10u); }

// 0049AC20 (entrada de F-0012): init_object_pair con (0x4790A0, 0x5277A8).
Task init_object_49ac20(Guest &g) { return init_object_pair(g, 0x004790A0u, 0x005277A8u, 0x0049AC34u, 0x0049AC50u); }

// FUN_001029A0: si la palabra en a0 y la palabra +8 de a0 no son 0, llama a la funcion en +8 con (palabra en a0, -1).
Task call_pointer_if_set_1029a0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = static_cast<std::uint32_t>(g.arg(0));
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

// FUN_0031BDE0: llama a FUN_0031AA60 y FUN_0031AA50 con a0, despues a FUN_00135780 con (primer resultado, segundo resultado)
// y devuelve 1 si el ultimo resultado es 1, si no 0.
Task result_is_one_31bde0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    g.cycles(5);
    const std::uint64_t first = co_await g.invoke(0x0031AA60u, 0x0031BDF4u);
    c.r[a0].d[0] = self;
    g.cycles(3);
    const std::uint64_t second = co_await g.invoke(0x0031AA50u, 0x0031BE00u);
    c.r[a0].d[0] = first;
    c.r[a1].d[0] = second;
    g.cycles(3);
    const std::uint64_t result = co_await g.invoke(0x00135780u, 0x0031BE0Cu);
    g.cycles(6);
    co_return result == 1u ? 1u : 0u;
}

// Comun a 0031C090, 0031C150 y 0031C210: llama a FUN_0031AB20 con los registros como llegaron, guarda `kind` en +4 de a1
// y `table` en a0, y devuelve a0.
Task init_with_table(Guest &g, std::uint32_t table, std::uint32_t kind, std::uint32_t back) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t other = static_cast<std::uint32_t>(g.arg(1));
    g.cycles(7);
    co_await g.invoke(0x0031AB20u, back);
    li(c, v1, table);
    g.write32(other + 4u, kind);
    g.write32(static_cast<std::uint32_t>(self), table);
    g.cycles(11);
    co_return self;
}

// FUN_0031C090: init_with_table con (0x4CC180, 7).
Task init_with_table_31c090(Guest &g) { return init_with_table(g, 0x004CC180u, 7u, 0x0031C0ACu); }

// FUN_0031C150: init_with_table con (0x4CC1D0, 15).
Task init_with_table_31c150(Guest &g) { return init_with_table(g, 0x004CC1D0u, 15u, 0x0031C16Cu); }

// FUN_0031C210: init_with_table con (0x4CC200, 4).
Task init_with_table_31c210(Guest &g) { return init_with_table(g, 0x004CC200u, 4u, 0x0031C22Cu); }

// FUN_0031A9C0: llama a FUN_00124C08 con (a0 + 4, a0 + 36, 32) y a FUN_00134D48 con las palabras +44 y +48 del objeto
// en +68 de a0 y a0 + 36; devuelve 1.
Task copy_then_call_134d48_31a9c0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = static_cast<std::uint32_t>(g.arg(0));
    li(c, a2, 32u);
    li(c, a0, base + 4u);
    li(c, a1, base + 36u);
    g.cycles(8);
    co_await g.invoke(0x00124C08u, 0x0031A9E0u);
    const std::uint32_t object = g.read32(base + 68u);
    li(c, v0, object);
    li(c, a0, g.read32(object + 44u));
    li(c, a1, g.read32(object + 48u));
    li(c, a2, base + 36u);
    g.cycles(5);
    co_await g.invoke(0x00134D48u, 0x0031A9F4u);
    g.cycles(5);
    co_return 1u;
}

// FUN_0031BE30: llama a FUN_0031AA60 y FUN_0031AA50 con a0, despues a FUN_00135290 con (primer resultado, segundo
// resultado, 4, -1) y devuelve 1 si el ultimo resultado no es 0, si no 0.
Task result_nonzero_31be30(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    g.cycles(5);
    const std::uint64_t first = co_await g.invoke(0x0031AA60u, 0x0031BE44u);
    c.r[a0].d[0] = self;
    g.cycles(3);
    const std::uint64_t second = co_await g.invoke(0x0031AA50u, 0x0031BE50u);
    c.r[a0].d[0] = first;
    c.r[a1].d[0] = second;
    li(c, a2, 4u);
    li(c, a3, 0xFFFFFFFFu);
    g.cycles(5);
    const std::uint64_t result = co_await g.invoke(0x00135290u, 0x0031BE64u);
    g.cycles(5);
    co_return result != 0u ? 1u : 0u;
}

// FUN_004924B0: guarda 0x004EE364 en 0x004EE360, llama a FUN_00321E50(0x004EE364, 4, 0) y despues a
// FUN_001027D0(0x004EE360, 0x00101EC0, 0x004EE348).
Task call_321e50_then_1027d0_4924b0(Guest &g) {
    Cpu &c = *g.c;
    g.write32(0x004EE360u, 0x004EE364u);
    g.cycles(9);
    co_await g.invoke(0x00321E50u, 0x004924D4u, 0x004EE364u, 4u, 0u);
    g.cycles(7);
    co_await g.invoke(0x001027D0u, 0x004924F0u, 0x004EE360u, 0x00101EC0u, 0x004EE348u);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_004925D0: llama a FUN_001020B0(0x005116A0, 0x0013F640, 0x0013F430, 44, 3) y despues a
// FUN_001027D0(0, 0x0013F400, 0x00511690).
Task call_1020b0_then_1027d0_4925d0(Guest &g) {
    Cpu &c = *g.c;
    g.cycles(11);
    co_await g.invoke(0x001020B0u, 0x004925FCu, 0x005116A0u, 0x0013F640u, 0x0013F430u, 44u, 3u);
    g.cycles(6);
    co_await g.invoke(0x001027D0u, 0x00492614u, 0u, 0x0013F400u, 0x00511690u);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_001373A0: llama a FUN_00137400 con los registros como llegaron; despues, en el objeto a1, guarda a0 en +40, 2 en
// +48 y 0 en la media palabra +0, y llama al metodo +72 de la tabla en +56 de ese objeto. Devuelve 1.
Task call_137400_then_method_72_1373a0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t owner = static_cast<std::uint32_t>(g.arg(0));
    const std::uint64_t object = g.arg(1);
    const std::uint32_t base = static_cast<std::uint32_t>(object);
    g.cycles(7);
    co_await g.invoke(0x00137400u, 0x001373BCu);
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

// FUN_00139380: llama a FUN_0013EE30 con los registros como llegaron. Si devuelve 1, guarda 2 en +0 de a0 y la palabra
// +36 del juego (get_game_001363C0) en +12 de a0.
Task copy_game_field_36_if_13ee30_one_139380(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = static_cast<std::uint32_t>(g.arg(0));
    g.cycles(5);
    co_await g.invoke(0x0013EE30u, 0x00139394u);
    li(c, v1, 1u);
    g.cycles(3);
    if (c.r[v0].d[0] == 1ull) {
        g.write32(self, 2u);
        g.cycles(3);
        co_await g.invoke(0x001363C0u, 0x001393B4u);
        li(c, v1, g.read32(c.r[v0].w[0] + 36u));
        g.cycles(3);
        g.write32(self + 12u, c.r[v1].w[0]);
        co_await g.loop(0x001393A0u);
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_0031C590: llama a FUN_00111EC0(0) y a FUN_00116668; despues pide 4 bytes con FUN_00100590 y, si no es 0, guarda
// 0x004CC238 en la primera palabra. El resultado queda en gp - 28680.
Task create_object_4cc238_31c590(Guest &g) {
    Cpu &c = *g.c;
    g.cycles(4);
    co_await g.invoke(0x00111EC0u, 0x0031C5A0u, 0u);
    g.cycles(2);
    co_await g.invoke(0x00116668u, 0x0031C5A8u);
    g.cycles(2);
    co_await g.invoke(0x00100590u, 0x0031C5B0u, 4u);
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

// FUN_0031C620: llama a FUN_001175B8(0x004790B0, 0, 0); despues pide 4 bytes con FUN_00100590 y, si no es 0, guarda
// 0x004CC248 en la primera palabra. El resultado queda en gp - 28676.
Task create_object_4cc248_31c620(Guest &g) {
    Cpu &c = *g.c;
    g.cycles(7);
    co_await g.invoke(0x001175B8u, 0x0031C63Cu, 0x004790B0u, 0u, 0u);
    g.cycles(2);
    co_await g.invoke(0x00100590u, 0x0031C644u, 4u);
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

// Comun a 0013A8C0, 003BD7A0 y 0037CC70: llama a FUN_00136ED0(a0, 1536) y despues guarda en a0 las tablas `table` en +56,
// `table` + 8 en +20 y `table` + 20 en +36, y 0 en +60 (y en +64 si `clear_64`). Devuelve a0.
Task construct_with_tables(Guest &g, std::uint32_t back, std::uint32_t table, bool clear_64) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    li(c, a1, 1536u);
    g.cycles(6);
    co_await g.invoke(0x00136ED0u, back);
    g.write32(base + 56u, table);
    g.write32(base + 20u, table + 8u);
    g.write32(base + 36u, table + 20u);
    li(c, v1, table + 20u);
    g.write32(base + 60u, 0u);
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

// Comun a 00101BD0, 00136FF0, 001023F0, 001377A0, 00222B60, 0025AA60, 0031AAD0, 0031AFD0, 0031B140, 0031BA90, 0031C500,
// 0031C5D0 y 00324180: con a0 distinto de 0 guarda `table` en a0 + `offset`
// (con `clear_gp` tambien 0 en gp - 29144) y, si los 16 bits bajos de a1 (con signo) son mayores que 0, llama a
// operator_delete_00100400(a0) volviendo a `back`. Devuelve a0; v1 queda en `table`. `null_tail` son los ciclos del final
// cuando a0 es 0 (4 en las de 0031AAD0 a 00324180, 5 en las demas).
Task store_table_then_delete(Guest &g, std::uint32_t offset, std::uint32_t table, std::uint32_t back, bool clear_gp,
                             int null_tail = 5) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    g.cycles(6);
    if (self != 0u) {
        const std::int64_t low = static_cast<std::int16_t>(flags & 0xFFFFu);
        c.r[v0].sd[0] = low;
        li(c, v1, table);
        g.write32(static_cast<std::uint32_t>(self) + offset, table);
        if (clear_gp) g.write32(c.r[gp].w[0] - 29144u, 0u);
        g.cycles(clear_gp ? 7 : 6);
        if (low > 0) {
            g.cycles(2);
            co_await g.invoke(0x00100400u, back, self);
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
Task store_table_then_delete_101bd0(Guest &g) { return store_table_then_delete(g, 0u, 0x004B9610u, 0x00101C08u, false); }

// FUN_00136FF0: store_table_then_delete con 0x004B9700 en +12.
Task store_table_then_delete_136ff0(Guest &g) { return store_table_then_delete(g, 12u, 0x004B9700u, 0x00137028u, false); }

// FUN_001023F0: store_table_then_delete con 0x004B9620 en +0.
Task store_table_then_delete_1023f0(Guest &g) { return store_table_then_delete(g, 0u, 0x004B9620u, 0x00102428u, false); }

// FUN_001377A0: store_table_then_delete con 0x004B9718 en +12 y 0 en gp - 29144.
Task store_table_then_delete_1377a0(Guest &g) { return store_table_then_delete(g, 12u, 0x004B9718u, 0x001377DCu, true); }

// Comun a 001393D0 y 0025E300: llama a FUN_0013EE30 (con el a0 que haya) volviendo a `back`; devuelve 1 si el resultado es 3
// o 0, y 0 si no. v1 queda en 3.
Task result_13ee30_is_3_or_0(Guest &g, std::uint32_t back, int before) {
    Cpu &c = *g.c;
    g.cycles(before);
    const std::uint64_t result = co_await g.invoke(0x0013EE30u, back);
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
Task init_fields_then_method_24_31ab20(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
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

// Comun a 0031BC80, 0031BCD0, 0031BD20 y 0031BD70 (empiezan en `start`): llama al metodo +44 de la tabla en +0 de a0 con a0;
// si devuelve 0 devuelve 128, si no llama a FUN_0031A740(a0) y devuelve el byte + `offset` de lo que devuelve.
Task method_44_then_byte_of_31a740(Guest &g, std::uint32_t start, std::uint32_t offset) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t method = g.read32(g.read32(static_cast<std::uint32_t>(self)) + 44u);
    g.cycles(7);
    const std::uint64_t result = co_await g.invoke(method, start + 0x1Cu);
    g.cycles(2);
    c.r[a0].d[0] = self;
    if (result == 0u) {
        g.cycles(2);
        li(c, v0, 128u);
    } else {
        g.cycles(2);
        const std::uint64_t entry = co_await g.invoke(0x0031A740u, start + 0x34u);
        c.r[v0].d[0] = g.read8(static_cast<std::uint32_t>(entry) + offset);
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
Task store_table_then_delete_31aad0(Guest &g) { return store_table_then_delete(g, 0u, 0x004CC080u, 0x0031AB08u, false, 4); }

// FUN_0031AFD0: store_table_then_delete con 0x004CC110 en +0 (4 ciclos al final con a0 = 0).
Task store_table_then_delete_31afd0(Guest &g) { return store_table_then_delete(g, 0u, 0x004CC110u, 0x0031B008u, false, 4); }

// FUN_0031B140: store_table_then_delete con 0x004CC128 en +0 (4 ciclos al final con a0 = 0).
Task store_table_then_delete_31b140(Guest &g) { return store_table_then_delete(g, 0u, 0x004CC128u, 0x0031B178u, false, 4); }

// FUN_0031BA90: store_table_then_delete con 0x004CC160 en +0 (4 ciclos al final con a0 = 0).
Task store_table_then_delete_31ba90(Guest &g) { return store_table_then_delete(g, 0u, 0x004CC160u, 0x0031BAC8u, false, 4); }

// FUN_0031C500: store_table_then_delete con 0x004CC228 en +216 (4 ciclos al final con a0 = 0).
Task store_table_then_delete_31c500(Guest &g) { return store_table_then_delete(g, 216u, 0x004CC228u, 0x0031C538u, false, 4); }

// FUN_0031C5D0: store_table_then_delete con 0x004CC238 en +0 (4 ciclos al final con a0 = 0).
Task store_table_then_delete_31c5d0(Guest &g) { return store_table_then_delete(g, 0u, 0x004CC238u, 0x0031C608u, false, 4); }

// FUN_00324180: store_table_then_delete con 0x004CC6D0 en +0 (4 ciclos al final con a0 = 0).
Task store_table_then_delete_324180(Guest &g) { return store_table_then_delete(g, 0u, 0x004CC6D0u, 0x003241B8u, false, 4); }

// FUN_00498CA0: llama a FUN_00321140(0x00512E60); guarda 0x004CAE10 en 0x00512E60, 0 en 0x00512E68 y 3 en 0x00512E6C;
// despues llama a FUN_001027D0(0x00512E60, 0x00274430, 0x00512E50).
Task init_global_512e60_498ca0(Guest &g) {
    Cpu &c = *g.c;
    g.cycles(5);
    co_await g.invoke(0x00321140u, 0x00498CB4u, 0x00512E60u);
    li(c, v1, 3u);
    li(c, v0, 0x00510000u);
    g.write32(0x00512E60u, 0x004CAE10u);
    g.write32(0x00512E68u, 0u);
    g.write32(0x00512E6Cu, 3u);
    g.cycles(16);
    co_await g.invoke(0x001027D0u, 0x00498CF4u, 0x00512E60u, 0x00274430u, 0x00512E50u);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_00498D80: llama a FUN_00314E10(0x00527370) y a FUN_001027D0(0x00527370, 0x00314D90, 0x00527358); guarda 0 en
// 0x005273D0 y llama a FUN_001027D0(0x005273C0, 0x00314B60, 0x005273B0).
Task init_globals_527370_498d80(Guest &g) {
    Cpu &c = *g.c;
    g.cycles(5);
    co_await g.invoke(0x00314E10u, 0x00498D94u, 0x00527370u);
    g.cycles(7);
    co_await g.invoke(0x001027D0u, 0x00498DB0u, 0x00527370u, 0x00314D90u, 0x00527358u);
    li(c, v0, 0x00520000u);
    g.write32(0x005273D0u, 0u);
    g.cycles(9);
    co_await g.invoke(0x001027D0u, 0x00498DD4u, 0x005273C0u, 0x00314B60u, 0x005273B0u);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_0049AB30: guarda 0x0052776C en 0x00527760 y en 0x00527768; llama a FUN_00321E50(0x0052776C, 2, 0); guarda 0 en
// 0x00527764 y llama a FUN_001027D0(0x00527760, 0x0031B070, 0x00527750).
Task init_global_527760_49ab30(Guest &g) {
    Cpu &c = *g.c;
    g.write32(0x00527760u, 0x0052776Cu);
    li(c, v0, 0x00520000u);
    g.write32(0x00527768u, 0x0052776Cu);
    g.cycles(14);
    co_await g.invoke(0x00321E50u, 0x0049AB68u, 0x0052776Cu, 2u, 0u);
    g.write32(0x00527764u, 0u);
    g.cycles(7);
    co_await g.invoke(0x001027D0u, 0x0049AB84u, 0x00527760u, 0x0031B070u, 0x00527750u);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_0013B820: llama a FUN_00359190(a0) y despues a FUN_00359360(resultado, media palabra con signo en +0 de a0); si da
// distinto de 0 y la palabra en +328 de a0 no es 0, llama a FUN_00329460 con esa palabra y devuelve su resultado; si no,
// devuelve 0.
Task call_359360_then_329460_13b820(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = static_cast<std::uint32_t>(g.arg(0));
    g.cycles(5);
    const std::uint64_t first = co_await g.invoke(0x00359190u, 0x0013B834u);
    c.r[a1].sd[0] = static_cast<std::int16_t>(g.read16(base));
    c.r[a0].d[0] = first;
    g.cycles(3);
    const std::uint64_t found = co_await g.invoke(0x00359360u, 0x0013B840u);
    g.cycles(2);
    if (found != 0u) {
        const std::uint32_t member = g.read32(base + 328u);
        li(c, a0, member);
        g.cycles(3);
        if (member != 0u) {
            g.cycles(2);
            co_await g.invoke(0x00329460u, 0x0013B85Cu);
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
    const std::uint32_t base = static_cast<std::uint32_t>(g.arg(0));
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
        const std::uint32_t next = g.read32(g.read32(static_cast<std::uint32_t>(got)) + 12u);
        c.r[a1].d[0] = arg1;
        c.r[a0].d[0] = got;
        g.cycles(5);
        co_await g.invoke(next, 0x0031B234u);
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_004926E0: escribe 1.0f en sp+16, sp+20, sp+24 y sp+28; llama a FUN_00329C10(0x004661F0, sp+16); guarda 0x004BD7D0
// en 0x00466210 y llama a FUN_001027D0(0x004661F0, 0x00198720, 0x00512C30).
Task init_global_4661f0_4926e0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t frame = c.r[sp].w[0];
    li(c, v0, 0x3F800000u);
    g.write32(frame + 16u, 0x3F800000u);
    g.write32(frame + 20u, 0x3F800000u);
    g.write32(frame + 24u, 0x3F800000u);
    g.write32(frame + 28u, 0x3F800000u);
    g.cycles(11);
    co_await g.invoke(0x00329C10u, 0x0049270Cu, 0x004661F0u, frame + 16u);
    li(c, v1, 0x004BD7D0u);
    li(c, v0, 0x00460000u);
    g.write32(0x00466210u, 0x004BD7D0u);
    g.cycles(11);
    co_await g.invoke(0x001027D0u, 0x00492738u, 0x004661F0u, 0x00198720u, 0x00512C30u);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_00274430: con a0 distinto de 0 guarda 0x004CAE10 en +0 de a0, llama a FUN_003210E0(a0, 0) y, si los 16 bits bajos de
// a1 (con signo) son mayores que 0, llama a operator_delete_00100400(a0). Devuelve a0.
Task store_table_then_3210e0_then_delete_274430(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    g.cycles(7);
    if (self != 0u) {
        li(c, v0, 0x004CAE10u);
        g.write32(static_cast<std::uint32_t>(self), 0x004CAE10u);
        g.cycles(5);
        co_await g.invoke(0x003210E0u, 0x00274460u, self, 0u);
        const std::int64_t low = static_cast<std::int16_t>(flags & 0xFFFFu);
        c.r[v0].sd[0] = low;
        g.cycles(4);
        if (low > 0) {
            g.cycles(2);
            co_await g.invoke(0x00100400u, 0x00274478u, self);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_0031BC20: llama al metodo +48 de la tabla en +0 de a0; si devuelve 0 devuelve 0; si no, llama a FUN_0031A740(a0) y
// devuelve el byte en resultado + a1.
Task method_48_then_byte_of_31a740_31bc20(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t index = static_cast<std::uint32_t>(g.arg(1));
    const std::uint32_t method = g.read32(g.read32(static_cast<std::uint32_t>(self)) + 48u);
    g.cycles(9);
    const std::uint64_t ok = co_await g.invoke(method, 0x0031BC44u);
    g.cycles(2);
    c.r[a0].d[0] = self;
    if (ok == 0u) {
        g.cycles(2);
        c.r[v0].d[0] = 0u;
    } else {
        g.cycles(2);
        const std::uint64_t table = co_await g.invoke(0x0031A740u, 0x0031BC5Cu);
        c.r[v0].d[0] = g.read8(static_cast<std::uint32_t>(table) + index);
        g.cycles(2);
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_0013A080: con a0 distinto de 0 guarda 0x004BA650 en +16 de a0, llama a FUN_00154110(a0) y a
// file_request_destruct_00154CD0(a0, 0) y, si los 16 bits bajos de a1 (con signo) son mayores que 0, llama a
// operator_delete_00100400(a0). Devuelve a0.
Task store_table_then_154110_then_delete_13a080(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    g.cycles(7);
    if (self != 0u) {
        li(c, v0, 0x004BA650u);
        g.write32(static_cast<std::uint32_t>(self) + 16u, 0x004BA650u);
        g.cycles(4);
        co_await g.invoke(0x00154110u, 0x0013A0ACu, self);
        g.cycles(3);
        co_await g.invoke(0x00154CD0u, 0x0013A0B8u, self, 0u);
        const std::int64_t low = static_cast<std::int16_t>(flags & 0xFFFFu);
        c.r[v0].sd[0] = low;
        g.cycles(4);
        if (low > 0) {
            g.cycles(2);
            co_await g.invoke(0x00100400u, 0x0013A0D0u, self);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// Comun a 00138730, 0013A0F0, 00367600, 00369090 y 003AF460: con a0 distinto de 0 guarda `table` en a0 + `offset` y llama
// al metodo `method` de esa tabla con a0; con `clear_head` pone en 0 la palabra +0 de a0. Si los 16 bits bajos de a1 (con
// signo) son mayores que 0, llama a operator_delete_00100400(a0). Devuelve a0.
Task store_table_call_method_then_delete(Guest &g, std::uint32_t offset, std::uint32_t table, std::uint32_t method,
                                         std::uint32_t back_method, std::uint32_t back_delete, bool clear_head = false) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    g.cycles(7);
    if (self != 0u) {
        const std::uint32_t base = static_cast<std::uint32_t>(self);
        li(c, v0, table);
        g.write32(base + offset, table);
        const std::uint32_t target = g.read32(g.read32(base + offset) + method);
        g.cycles(7);
        co_await g.invoke(target, back_method, self);
        const std::int64_t low = static_cast<std::int16_t>(flags & 0xFFFFu);
        c.r[v0].sd[0] = low;
        if (clear_head) g.write32(base, 0u);
        g.cycles(4);
        if (low > 0) {
            g.cycles(2);
            co_await g.invoke(0x00100400u, back_delete, self);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_00138730: store_table_call_method_then_delete con 0x004B99F0 en +16 y metodo +12.
Task store_table_call_method_then_delete_138730(Guest &g) {
    return store_table_call_method_then_delete(g, 16u, 0x004B99F0u, 12u, 0x00138768u, 0x00138780u);
}

// FUN_0013A0F0: store_table_call_method_then_delete con 0x004D0890 en +1144 y metodo +16.
Task store_table_call_method_then_delete_13a0f0(Guest &g) {
    return store_table_call_method_then_delete(g, 1144u, 0x004D0890u, 16u, 0x0013A128u, 0x0013A140u);
}

// Comun a 00103090 y 0025AA00: con a0 distinto de 0 guarda `first` y despues `second` en a0 + `offset`; si los 16 bits
// bajos de a1 (con signo) son mayores que 0, llama a operator_delete_00100400(a0). Devuelve a0.
Task store_two_tables_then_delete(Guest &g, std::uint32_t offset, std::uint32_t first, std::uint32_t second,
                                  std::uint32_t back) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    g.cycles(6);
    if (self != 0u) {
        const std::uint32_t base = static_cast<std::uint32_t>(self);
        g.write32(base + offset, first);
        g.write32(base + offset, second);
        li(c, v0, second);
        g.cycles(7);
        const std::int64_t low = static_cast<std::int16_t>(flags & 0xFFFFu);
        c.r[v0].sd[0] = low;
        g.cycles(4);
        if (low > 0) {
            g.cycles(2);
            co_await g.invoke(0x00100400u, back, self);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_00103090: store_two_tables_then_delete con 0x004B9630 y 0x004B9620 en +0.
Task store_two_tables_then_delete_103090(Guest &g) {
    return store_two_tables_then_delete(g, 0u, 0x004B9630u, 0x004B9620u, 0x001030DCu);
}

// FUN_001362E0: con a0 distinto de 0 llama a FUN_0031C500(a0 + 32, -1) y a FUN_00321DF0(a0 + 4, 0); si los 16 bits bajos
// de a1 (con signo) son mayores que 0, llama a operator_delete_00100400(a0). Devuelve a0.
Task release_parts_then_delete_1362e0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    g.cycles(7);
    if (self != 0u) {
        const std::uint32_t base = static_cast<std::uint32_t>(self);
        g.cycles(3);
        co_await g.invoke(0x0031C500u, 0x00136308u, base + 32u, 0xFFFFFFFFu);
        g.cycles(2);
        if (self != 0u) {
            g.cycles(3);
            co_await g.invoke(0x00321DF0u, 0x0013631Cu, base + 4u, 0u);
        }
        const std::int64_t low = static_cast<std::int16_t>(flags & 0xFFFFu);
        c.r[v0].sd[0] = low;
        g.cycles(4);
        if (low > 0) {
            g.cycles(2);
            co_await g.invoke(0x00100400u, 0x00136334u, self);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_00135FE0: si la palabra en a0 es 0, crea con operator_new_00100590(52) un objeto, lo inicializa con FUN_0025CC90
// (si no es 0), lo guarda en a0 y llama a FUN_0025CBB0 con el.
Task create_object_if_empty_135fe0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t holder = static_cast<std::uint32_t>(g.arg(0));
    const std::uint32_t current = g.read32(holder);
    li(c, v1, current);
    g.cycles(7);
    if (current != 0u) {
        g.cycles(2);
        g.cycles(4);
        co_return c.r[v0].d[0];
    }
    g.cycles(2);
    const std::uint64_t made = co_await g.invoke(0x00100590u, 0x0013600Cu, 52u);
    g.cycles(2);
    if (made != 0u) {
        g.cycles(2);
        co_await g.invoke(0x0025CC90u, 0x0013601Cu, made);
    }
    g.write32(holder, static_cast<std::uint32_t>(made));
    g.cycles(3);
    co_await g.invoke(0x0025CBB0u, 0x00136028u, g.read32(holder));
    g.cycles(2);
    co_await g.loop(0x00135FFCu);
    g.cycles(2);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// Comun a 0031C030, 0031C0F0 y 0031C1B0: con a0 distinto de 0 guarda `table` en +0 de a0 y llama a
// store_table_then_delete_31aad0(a0, 0); si los 16 bits bajos de a1 (con signo) son mayores que 0, llama a
// operator_delete_00100400(a0). Devuelve a0.
Task store_table_then_31aad0_then_delete(Guest &g, std::uint32_t table, std::uint32_t back_call, std::uint32_t back_delete) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    g.cycles(7);
    if (self != 0u) {
        li(c, v0, table);
        g.write32(static_cast<std::uint32_t>(self), table);
        g.cycles(5);
        co_await g.invoke(0x0031AAD0u, back_call, self, 0u);
        const std::int64_t low = static_cast<std::int16_t>(flags & 0xFFFFu);
        c.r[v0].sd[0] = low;
        g.cycles(4);
        if (low <= 0) {
            c.r[v0].d[0] = self;
            g.cycles(5);
            co_return c.r[v0].d[0];
        }
        g.cycles(2);
        co_await g.invoke(0x00100400u, back_delete, self);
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
Task store_table_then_delete_array_then_delete_3240b0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    g.cycles(7);
    if (self != 0u) {
        const std::uint32_t base = static_cast<std::uint32_t>(self);
        const std::uint32_t array = g.read32(base);
        li(c, v0, 0x004CC6F0u);
        g.write32(base + 8u, 0x004CC6F0u);
        g.cycles(5);
        co_await g.invoke(0x00100380u, 0x003240E0u, array);
        const std::int64_t low = static_cast<std::int16_t>(flags & 0xFFFFu);
        c.r[v0].sd[0] = low;
        g.cycles(4);
        if (low <= 0) {
            c.r[v0].d[0] = self;
            g.cycles(5);
            co_return c.r[v0].d[0];
        }
        g.cycles(2);
        co_await g.invoke(0x00100400u, 0x003240F8u, self);
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// Comun a FUN_00101EC0 y FUN_00136350: si a0 no es 0 y a1 no es 0, llama a FUN_00321DF0 con a0+4 y a1 = 0; despues, si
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
            co_await g.invoke(0x00321DF0u, back_call, static_cast<std::uint32_t>(self) + 4u, 0u);
            g.cycles(2);
            co_await g.loop(join);
        } else {
            g.cycles(1);
        }
        const std::int64_t low = static_cast<std::int16_t>(flags & 0xFFFFu);
        c.r[v0].sd[0] = low;
        g.cycles(3);
        if (low > 0) {
            g.cycles(2);
            co_await g.invoke(0x00100400u, back_delete, self);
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

// FUN_0031BB40: si a0 no es 0, escribe 0x4D0000-16016 en +0 y llama a FUN_003207E0 con a1 = 0; despues, si la media
// palabra baja de a1 de entrada (con signo) es > 0, llama a FUN_003205A0 con a1 = 20. Devuelve a0.
Task store_table_then_3207e0_3205a0_31bb40(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::int16_t low = static_cast<std::int16_t>(c.r[a1].d[0] & 0xFFFFu);
    g.cycles(7);
    if (self != 0u) {
        li(c, v0, 0x004D0000u - 16016u);
        c.r[a1].d[0] = 0u;
        g.cycles(5);
        g.write32(static_cast<std::uint32_t>(self), 0x004D0000u - 16016u);
        co_await g.invoke(0x003207E0u, 0x0031BB70u);
        g.cycles(4);
        c.r[v0].d[0] = self;
        if (low <= 0) {
            g.cycles(5);
            co_return c.r[v0].d[0];
        }
        c.r[a0].d[0] = self;
        g.cycles(3);
        li(c, a1, 20u);
        co_await g.invoke(0x003205A0u, 0x0031BB8Cu);
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_0031B070: si a0 no es 0: si a1 no es 0 llama a FUN_00321DF0 con (a0+12, 0); despues, si la media palabra baja
// de a1 (con signo) es > 0, llama a operator_delete_00100400 con a0. Devuelve a0.
Task call_321df0_then_delete_31b070(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t flag = c.r[a1].d[0];
    g.cycles(7);
    if (self != 0u) {
        g.cycles(2);
        li(c, a0, static_cast<std::uint32_t>(self) + 12u);
        if (flag != 0u) {
            g.cycles(2);
            co_await g.invoke(0x00321DF0u, 0x0031B0C0u, static_cast<std::uint32_t>(self) + 12u, 0u);
            g.cycles(2);
            co_await g.loop(0x0031B098u);
        } else {
            g.cycles(1);
        }
        c.r[v0].sd[0] = static_cast<std::int16_t>(flag & 0xFFFFu);
        g.cycles(3);
        const bool keep = c.r[v0].sd[0] <= 0;
        c.r[v0].d[0] = self;
        if (keep) {
            g.cycles(6);
            co_return c.r[v0].d[0];
        }
        g.cycles(2);
        co_await g.invoke(0x00100400u, 0x0031B0ACu, self);
    }
    c.r[v0].d[0] = self;
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_001387E0: si la media palabra baja de a1 (con signo) no es 0, escribe a0+12 en +0 y a0+48 en +4, llama a
// FUN_0013EF40 con a0+12 y a FUN_00319160 con (a0+48, 1). Escribe 0x4C0000-26592 en +8; en el objeto +0 escribe
// 0x4C0000-26564 en +16 y su distancia a a0+12 en +20; en el objeto +4 escribe 0x4C0000-26528 en +144 y su distancia a
// a0+48 en +416. Devuelve a0.
Task construct_1387e0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    c.r[v0].sd[0] = static_cast<std::int16_t>(c.r[a1].d[0] & 0xFFFFu);
    g.cycles(9);
    if (c.r[v0].d[0] != 0u) {
        li(c, v0, base + 48u);
        g.write32(base, base + 12u);
        g.cycles(5);
        g.write32(base + 4u, base + 48u);
        co_await g.invoke(0x0013EF40u, 0x0013886Cu, base + 12u);
        g.cycles(3);
        co_await g.invoke(0x00319160u, 0x00138878u, base + 48u, 1u);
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
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x00410000u);
    g.cycles(10);
    const std::uint32_t factor = g.read32(0x00410000u - 11352u);
    co_await g.invoke(0x003526C0u, 0x0049AFE8u);
    c.r[v1].sd[0] = static_cast<std::int32_t>(0x00480000u);
    c.facc = fp::ee::add(c.fcr31, 0u, c.f[0]);
    c.f[0] = fp::ee::msub(c.fcr31, c.facc, two, factor);
    g.write32(0x00480000u - 28040u, c.f[0]);
    g.cycles(10);
    co_return c.r[v0].d[0];
}

// FUN_002743C0: llama en orden a FUN_0031C590, FUN_00101DA0, FUN_0031C620, FUN_0031B020(2, 1, 0), FUN_001CCD90,
// FUN_00314D50(1), FUN_001CCC70, FUN_003AE5A0 y FUN_00320620.
Task call_chain_2743c0(Guest &g) {
    Cpu &c = *g.c;
    g.cycles(4);
    co_await g.invoke(0x0031C590u, 0x002743D0u);
    g.cycles(2);
    co_await g.invoke(0x00101DA0u, 0x002743D8u);
    g.cycles(2);
    co_await g.invoke(0x0031C620u, 0x002743E0u);
    g.cycles(4);
    co_await g.invoke(0x0031B020u, 0x002743F0u, 2u, 1u, 0u);
    g.cycles(2);
    co_await g.invoke(0x001CCD90u, 0x002743F8u);
    g.cycles(2);
    co_await g.invoke(0x00314D50u, 0x00274400u, 1u);
    g.cycles(2);
    co_await g.invoke(0x001CCC70u, 0x00274408u);
    g.cycles(2);
    co_await g.invoke(0x003AE5A0u, 0x00274410u);
    g.cycles(2);
    co_await g.invoke(0x00320620u, 0x00274418u);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_0031ACF0: si a2 + a1 * (palabra +156) es mayor (con signo) que la palabra +16 del objeto en 0x00527760, devuelve 0;
// si no, llama a FUN_003219E0 con la palabra en 0x00527768.
Task check_limit_then_call_3219e0_31acf0(Guest &g) {
    Cpu &c = *g.c;
    li(c, v0, g.read32(c.r[a0].w[0] + 156u));
    mmi::mult(c, 0, c.r[a1].w[0], c.r[v0].w[0]);
    c.r[v1].d[0] = c.lo.d[0];
    li(c, a1, c.r[a2].w[0] + c.r[v1].w[0]);
    li(c, v0, g.read32(g.read32(0x00520000u + 30560u) + 16u));
    const bool below = c.r[v0].sd[0] < c.r[a1].sd[0];
    g.cycles(11);
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x00520000u);
    if (!below) {
        g.cycles(2);
        co_await g.invoke(0x003219E0u, 0x0031AD30u, g.read32(0x00520000u + 30568u));
        g.cycles(2);
        co_await g.loop(0x0031AD20u);
    } else {
        c.r[v0].d[0] = 0u;
        g.cycles(1);
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_00135780: si la palabra +16 de 0x511390 + 112 * a0 + 28 * a1 es 0 devuelve 0; si no, llama a FUN_00135618(a0, a1)
// y devuelve 1 si lo devuelto es 0x3FFFF.
Task entry_is_3ffff_135780(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t first = g.arg(0);
    const std::uint64_t second = g.arg(1);
    c.r[a2].d[0] = first;
    li(c, v1, 112u);
    li(c, a0, 28u);
    mmi::mult(c, 1, static_cast<std::uint32_t>(first), 112u);
    const std::uint32_t row = static_cast<std::uint32_t>(c.lo.d[1]);
    mmi::mult(c, 0, static_cast<std::uint32_t>(second), 28u);
    const std::uint32_t column = static_cast<std::uint32_t>(c.lo.d[0]);
    li(c, a0, column + row);
    li(c, v1, g.read32(0x00511390u + column + row + 16u));
    g.cycles(14);
    c.r[v0].d[0] = 0u;
    if (c.r[v1].d[0] != 0u) {
        g.cycles(2);
        const std::uint64_t got = co_await g.invoke(0x00135618u, 0x001357C0u, first);
        c.r[v1].d[0] = word(0x0003FFFFu);
        c.r[v0].d[0] = (got ^ c.r[v1].d[0]) == 0u ? 1u : 0u;
        g.cycles(4);
    }
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_00100DD0: suma lo que devuelven FUN_00101BB0(32, 64) y FUN_00101BB0(a1, 64), llama a FUN_00100E80 con (a0, suma, a3)
// y a FUN_00100B20 con (a0, lo devuelto, suma, a2, a3); guarda t0 y t1 en +24 y +28 de lo devuelto y devuelve su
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
    const std::uint64_t head = co_await g.invoke(0x00101BB0u, 0x00100E14u, 32u, 64u);
    g.cycles(4);
    const std::uint64_t body = co_await g.invoke(0x00101BB0u, 0x00100E24u, second, 64u);
    const std::uint64_t total = word(static_cast<std::uint32_t>(head) + static_cast<std::uint32_t>(body));
    g.cycles(5);
    const std::uint64_t made = co_await g.invoke(0x00100E80u, 0x00100E38u, first, total, fourth);
    g.cycles(6);
    const std::uint64_t result = co_await g.invoke(0x00100B20u, 0x00100E50u, first, made, total, third, fourth);
    const std::uint32_t at = static_cast<std::uint32_t>(result);
    g.write32(at + 24u, static_cast<std::uint32_t>(fifth));
    g.write32(at + 28u, static_cast<std::uint32_t>(sixth));
    li(c, v0, g.read32(at + 20u));
    g.cycles(12);
    co_return c.r[v0].d[0];
}

// FUN_0013B880: llama a FUN_00359190 y a FUN_00359360 con (lo devuelto, media palabra +0 de a0 con signo). Si devuelve
// distinto de 0 y la palabra +328 no es 0: guarda f12 en +324 y llama a FUN_00329470 con (palabra +328, a1 & 0xFF).
// Si a1 no es 0, llama a FUN_00359360 con (0x527B90, media palabra +0) y, si devuelve distinto de 0, a FUN_00329590
// con la palabra +328; si a1 es 0, llama a FUN_00329530 con la palabra +328.
Task call_329470_by_flag_13b880(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = static_cast<std::uint32_t>(g.arg(0));
    const std::uint64_t flag = c.r[a1].d[0];
    const std::uint32_t value = c.f[12];
    g.cycles(9);
    const std::uint64_t list = co_await g.invoke(0x00359190u, 0x0013B8A4u);
    c.r[a1].sd[0] = static_cast<std::int16_t>(g.read16(base));
    g.cycles(3);
    c.r[a0].d[0] = list;
    co_await g.invoke(0x00359360u, 0x0013B8B0u);
    g.cycles(2);
    if (c.r[v0].d[0] != 0u) {
        li(c, v1, g.read32(base + 328u));
        g.cycles(3);
        if (c.r[v1].d[0] != 0u) {
            g.write32(base + 324u, value);
            g.cycles(4);
            co_await g.invoke(0x00329470u, 0x0013B8D4u, g.read32(base + 328u), flag & 0xFFu);
            g.cycles(2);
            if (flag != 0u) {
                c.r[a1].sd[0] = static_cast<std::int16_t>(g.read16(base));
                li(c, a0, 0x00520000u + 31632u);
                g.cycles(4);
                co_await g.invoke(0x00359360u, 0x0013B8ECu);
                g.cycles(2);
                if (c.r[v0].d[0] == 0u) {
                    g.cycles(6);
                    co_return c.r[v0].d[0];
                }
                g.cycles(2);
                co_await g.invoke(0x00329590u, 0x0013B8FCu, g.read32(base + 328u));
                g.cycles(7);
                co_return c.r[v0].d[0];
            }
            g.cycles(2);
            co_await g.invoke(0x00329530u, 0x0013B90Cu, g.read32(base + 328u));
        }
    }
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_0049AC70: escribe las tablas 0x4D0000-14896/-14884/-14872/-14860 en 0x520000+30672..+30684 y 0 en los 8 bytes de
// +30688. Llama a FUN_00322DF0 con 0x520000+30696 y escribe en ese objeto la tabla 0x4D0000-14816 en +0 y 0 en +4; hace
// lo mismo con 0x520000+30704. Despues llama a FUN_001027D0 con (0x520000+30672, 0x320000+4800, 0x520000+30648).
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
    co_await g.invoke(0x00322DF0u, 0x0049ACD4u, area + 30696u);
    li(c, v0, 0x004D0000u - 14816u);
    g.write32(area + 30696u + 4u, 0u);
    g.write32(area + 30696u, c.r[v0].w[0]);
    g.cycles(8);
    co_await g.invoke(0x00322DF0u, 0x0049ACF4u, area + 30704u);
    li(c, v0, 0x004D0000u - 14816u);
    g.write32(area + 30704u, c.r[v0].w[0]);
    g.cycles(11);
    g.write32(area + 30704u + 4u, 0u);
    co_await g.invoke(0x001027D0u, 0x0049AD20u, area + 30672u, 0x00320000u + 4800u, area + 30648u);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_00138670: si la media palabra baja de a1 no es 0 guarda a0 + 20 en +0 y a0 + 48 en +4, llama a FUN_0013EF40 con
// a0 + 20 y a FUN_00319160 con (a0 + 48, 1). Escribe la tabla 0x4C0000-26704 en +16, -26668 en +16 del puntero +0 y
// -26632 en +144 del puntero +4; guarda en +20 del puntero +0 la distancia hasta a0 + 20 y en +416 del puntero +4 la
// distancia hasta a0 + 48; pone en 0 +8 y +12. Devuelve a0.
Task construct_138670(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    c.r[v0].sd[0] = static_cast<std::int16_t>(c.r[a1].d[0] & 0xFFFFu);
    g.cycles(9);
    if (c.r[v0].d[0] != 0u) {
        li(c, a0, base + 20u);
        li(c, v0, base + 48u);
        g.write32(base, base + 20u);
        g.cycles(5);
        g.write32(base + 4u, base + 48u);
        co_await g.invoke(0x0013EF40u, 0x00138704u);
        g.cycles(3);
        co_await g.invoke(0x00319160u, 0x00138710u, base + 48u, 1u);
        g.cycles(2);
        co_await g.loop(0x00138694u);
    }
    li(c, v0, 0x004C0000u - 26704u);
    li(c, a3, 0x004C0000u - 26668u);
    li(c, a2, 0x004C0000u - 26632u);
    g.write32(base + 16u, c.r[v0].w[0]);
    li(c, a1, g.read32(base));
    li(c, a0, base + 20u);
    li(c, v1, base + 48u);
    c.r[v0].d[0] = self;
    g.write32(c.r[a1].w[0] + 16u, c.r[a3].w[0]);
    li(c, a1, g.read32(base + 4u));
    g.write32(c.r[a1].w[0] + 144u, c.r[a2].w[0]);
    li(c, a1, g.read32(base));
    li(c, a0, c.r[a0].w[0] - c.r[a1].w[0]);
    g.write32(c.r[a1].w[0] + 20u, c.r[a0].w[0]);
    li(c, a0, g.read32(base + 4u));
    li(c, v1, c.r[v1].w[0] - c.r[a0].w[0]);
    g.write32(c.r[a0].w[0] + 416u, c.r[v1].w[0]);
    g.write32(base + 8u, 0u);
    g.cycles(23);
    g.write32(base + 12u, 0u);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_00314E10: escribe la tabla 0x4D0000-17288 en +0 y llama a FUN_00321140 con a0 + 4. Escribe las tablas
// 0x4D0000-17168 en +0 y -17156 en +4, 1 en +12 y +16, 0 en +8, +24 y +28, 4 en +60 y 16 en +20; guarda en +32 lo
// devuelto por FUN_0010F460 y llama a libc_memset_00124DC0 con (a0 + 36, 0, 24). Escribe 61, 62, 77, 78, 79 y 94 en
// +36..+56. Devuelve a0.
Task construct_314e10(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    li(c, v0, 0x004D0000u - 17288u);
    g.write32(base, c.r[v0].w[0]);
    g.cycles(9);
    co_await g.invoke(0x00321140u, 0x00314E34u, base + 4u);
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
    co_await g.invoke(0x0010F460u, 0x00314E7Cu);
    g.write32(base + 32u, c.r[v0].w[0]);
    g.cycles(5);
    co_await g.invoke(0x00124DC0u, 0x00314E90u, base + 36u, 0u, 24u);
    static constexpr std::uint32_t kValues[] = {61u, 62u, 77u, 78u, 79u, 94u};
    for (std::uint32_t i = 0; i < 6u; ++i) g.write32(base + 36u + 4u * i, kValues[i]);
    li(c, v1, 94u);
    c.r[v0].d[0] = self;
    g.cycles(17);
    co_return c.r[v0].d[0];
}

// FUN_003AE5A0: para cada una de las cadenas 0x480000+400, +432 y +464 llama a FUN_001175B8 con (cadena, 0, 0) y, si
// devuelve < 0, a FUN_00125FC8 con 0x480000+496, +528 o +560. Despues llama a FUN_0012BDC0 y a FUN_0012CC88 con 0.
Task iop_load_card_and_pad_modules_003AE5A0(Guest &g) {
    Cpu &c = *g.c;
    static constexpr std::uint32_t kName[3] = {400u, 432u, 464u};
    static constexpr std::uint32_t kMessage[3] = {496u, 528u, 560u};
    static constexpr std::uint32_t kBack[3] = {0x003AE5BCu, 0x003AE5D8u, 0x003AE5F4u};
    static constexpr std::uint32_t kBackMessage[3] = {0x003AE620u, 0x003AE634u, 0x003AE648u};
    static constexpr std::uint32_t kJoin[3] = {0x003AE5C4u, 0x003AE5E0u, 0x003AE5FCu};
    for (int i = 0; i < 3; ++i) {
        g.cycles(i == 0 ? 7 : 5);
        co_await g.invoke(0x001175B8u, kBack[i], 0x00480000u + kName[i], 0u, 0u);
        g.cycles(2);
        if (c.r[v0].sd[0] < 0) {
            g.cycles(3);
            co_await g.invoke(0x00125FC8u, kBackMessage[i], 0x00480000u + kMessage[i]);
            g.cycles(2);
            co_await g.loop(kJoin[i]);
        }
    }
    g.cycles(2);
    co_await g.invoke(0x0012BDC0u, 0x003AE604u);
    g.cycles(2);
    co_await g.invoke(0x0012CC88u, 0x003AE60Cu, 0u);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_00274490: segun la palabra +4 de a0. Si es 2 llama a get_game_001363C0 y a FUN_00135B00 con lo devuelto. Si es 1 y la
// palabra en gp-28696 no es 0, llama a get_game_001363C0 y a FUN_00136040 con lo devuelto e incrementa +4. Si es 0 llama a
// FUN_001364B0 e incrementa +4. Devuelve 0.
Task main_loop_run_00274490(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = static_cast<std::uint32_t>(g.arg(0));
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
            co_await g.invoke(0x001364B0u, 0x002744D0u);
            li(c, v0, g.read32(base + 4u) + 1u);
            g.cycles(4);
            g.write32(base + 4u, c.r[v0].w[0]);
        } else {
            li(c, v0, g.read32(c.r[gp].w[0] - 28696u));
            g.cycles(3);
            if (c.r[v0].d[0] != 0u) {
                g.cycles(2);
                const std::uint64_t game = co_await g.invoke(0x001363C0u, 0x002744F4u);
                g.cycles(2);
                co_await g.invoke(0x00136040u, 0x002744FCu, game);
                li(c, v0, g.read32(base + 4u) + 1u);
                g.cycles(4);
                g.write32(base + 4u, c.r[v0].w[0]);
            }
        }
    } else {
        g.cycles(2);
        const std::uint64_t game = co_await g.invoke(0x001363C0u, 0x00274514u);
        g.cycles(2);
        co_await g.invoke(0x00135B00u, 0x0027451Cu, game);
    }
    g.cycles(1);
    c.r[v0].d[0] = 0u;
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_0031A920: con el objeto en +68 llama a FUN_00135290 con (su +44, su +48, 1, 0); si devuelve 0, devuelve 0. Si no, la
// vuelve a llamar con 2 y, si eso es > 0, usa ese valor. Devuelve 1 si el valor no es 0 y es distinto de la palabra +4 del
// objeto en +68; si no, 0.
Task call_135290_twice_31a920(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = static_cast<std::uint32_t>(g.arg(0));
    const std::uint32_t info = g.read32(base + 68u);
    g.cycles(11);
    std::uint64_t found = co_await g.invoke(0x00135290u, 0x0031A94Cu, g.read32(info + 44u), g.read32(info + 48u), 1u, 0u);
    g.cycles(3);
    if (found == 0u) {
        g.cycles(2);
        c.r[v0].d[0] = 0u;
    } else {
        const std::uint32_t again = g.read32(base + 68u);
        g.cycles(6);
        co_await g.invoke(0x00135290u, 0x0031A978u, g.read32(again + 44u), g.read32(again + 48u), 2u, 0u);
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
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    li(c, a1, 1536u);
    c.r[a0].d[0] = self;
    g.cycles(7);
    co_await g.invoke(0x00136ED0u, 0x00139FCCu);
    g.write32(base + 1204u, 0x004D0000u + 2192u);
    g.write32(base + 1180u, 0xFFFFFFFFu);
    g.write32(base + 1196u, 0u);
    g.write32(base + 1200u, 0xFFFFFFFFu);
    g.write32(base + 56u, 0x004D0000u - 448u);
    g.write32(base + 20u, 0x004D0000u - 440u);
    g.write32(base + 36u, 0x004D0000u - 428u);
    const std::uint32_t inner = base + 1208u;
    g.cycles(22);
    g.write32(base + 1204u, 0x004D0000u - 368u);
    li(c, a1, 0x004D0000u - 448u);
    li(c, v1, 0x004D0000u - 428u);
    li(c, v0, 0x004D0000u - 368u);
    co_await g.invoke(0x00154D40u, 0x0013A024u, inner);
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

// FUN_0013B930: llama a FUN_00359190 y a FUN_00359360 con (lo devuelto, media palabra +0 de a0 con signo). Si devuelve
// distinto de 0 y la palabra +328 no es 0: guarda f12 en +320. Si f12 > 0, llama a FUN_00359360 con (0x527B90, media palabra
// +0) y, si devuelve distinto de 0, a FUN_003294D0 con (palabra +328, 1) y a FUN_00329590 con la palabra +328; si no, a
// FUN_003294D0 con (palabra +328, 0) y a FUN_00329530 con la palabra +328.
Task call_3294d0_by_value_13b930(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = static_cast<std::uint32_t>(g.arg(0));
    const std::uint32_t value = c.f[12];
    g.cycles(7);
    const std::uint64_t list = co_await g.invoke(0x00359190u, 0x0013B94Cu);
    c.r[a1].sd[0] = static_cast<std::int16_t>(g.read16(base));
    g.cycles(3);
    c.r[a0].d[0] = list;
    co_await g.invoke(0x00359360u, 0x0013B958u);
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
                c.r[a1].sd[0] = static_cast<std::int16_t>(g.read16(base));
                li(c, a0, 0x00520000u + 31632u);
                g.cycles(4);
                co_await g.invoke(0x00359360u, 0x0013B990u);
                g.cycles(2);
                if (c.r[v0].d[0] == 0u) {
                    g.cycles(5);
                    co_return c.r[v0].d[0];
                }
                g.cycles(3);
                co_await g.invoke(0x003294D0u, 0x0013B9A4u, g.read32(base + 328u), 1u);
                g.cycles(2);
                co_await g.invoke(0x00329590u, 0x0013B9ACu, g.read32(base + 328u));
                g.cycles(6);
                co_return c.r[v0].d[0];
            }
            g.cycles(3);
            co_await g.invoke(0x003294D0u, 0x0013B9C0u, g.read32(base + 328u), 0u);
            g.cycles(2);
            co_await g.invoke(0x00329530u, 0x0013B9C8u, g.read32(base + 328u));
        }
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_00492500: llama a task_construct_00136ED0 con (0x511610, 512); escribe las tablas 0x4C0000-26832, -26824 y -26812 en
// 0x511648, 0x511624 y 0x511634, 0 en el byte 0x51164C y en 0x511650, 0x511660..0x511668, 0x511670 y 0x511678, 1.0f en
// 0x51166C y 0x4C0000-26720 en 0x511674 y 0x51167C. Despues llama a FUN_001027D0 con (0x511610, 0x137990, 0x511600).
Task init_globals_492500(Guest &g) {
    Cpu &c = *g.c;
    constexpr std::uint32_t kBase = 0x00510000u;
    g.cycles(6);
    co_await g.invoke(0x00136ED0u, 0x00492518u, kBase + 5648u, 512u);
    g.write32(kBase + 5704u, 0x004C0000u - 26832u);
    g.write32(kBase + 5668u, 0x004C0000u - 26824u);
    g.write32(kBase + 5684u, 0x004C0000u - 26812u);
    g.write8(kBase + 5708u, 0u);
    g.write32(kBase + 5712u, 0u);
    g.write32(kBase + 5728u, 0u);
    g.write32(kBase + 5732u, 0u);
    g.write32(kBase + 5736u, 0u);
    g.write32(kBase + 5740u, 0x3F800000u);
    g.write32(kBase + 5748u, 0x004C0000u - 26720u);
    g.write32(kBase + 5744u, 0u);
    g.write32(kBase + 5756u, 0x004C0000u - 26720u);
    li(c, v1, 0x004C0000u - 26720u);
    li(c, v0, kBase);
    g.cycles(42);
    g.write32(kBase + 5752u, 0u);
    co_await g.invoke(0x001027D0u, 0x004925C0u, kBase + 5648u, 0x00130000u + 31120u, kBase + 5632u);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_0031BF60: llama a FUN_0031A750; si devuelve 0 (byte bajo) llama a FUN_0031A6E0 con (a0, 255, 112) y devuelve 0. Si no,
// toma la media palabra +2 de lo que devuelven FUN_0031A740 (anterior) y FUN_0031A6F0 (actual) y llama con a0 a FUN_0031AAB0
// con ~anterior, a FUN_0031AAA0 con ~anterior & cambio, a FUN_0031AA90 con anterior & cambio y a FUN_0031AA80 con
// ~(anterior | actual), todos & 0xFFFF (cambio = anterior ^ actual). Devuelve 1.
Task update_bits_31bf60(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    g.cycles(9);
    co_await g.invoke(0x0031A750u, 0x0031BF84u);
    c.r[v0].d[0] &= 255u;
    g.cycles(3);
    c.r[a0].d[0] = self;
    if (c.r[v0].d[0] == 0u) {
        g.cycles(4);
        co_await g.invoke(0x0031A6E0u, 0x0031BFA0u, self, 255u, 112u);
        g.cycles(2);
        c.r[v0].d[0] = 0u;
    } else {
        g.cycles(2);
        const std::uint64_t first = co_await g.invoke(0x0031A740u, 0x0031BFB0u);
        g.cycles(3);
        const std::uint64_t second = co_await g.invoke(0x0031A6F0u, 0x0031BFBCu, self);
        const std::uint64_t before = g.read16(static_cast<std::uint32_t>(first) + 2u);
        const std::uint64_t now = g.read16(static_cast<std::uint32_t>(second) + 2u);
        const std::uint64_t not_before = ~before;
        g.cycles(6);
        co_await g.invoke(0x0031AAB0u, 0x0031BFD4u, self, not_before & 0xFFFFu);
        const std::uint64_t changed = before ^ now;
        c.r[v0].d[0] = not_before & changed;
        g.cycles(5);
        co_await g.invoke(0x0031AAA0u, 0x0031BFE8u, self, c.r[v0].d[0] & 0xFFFFu);
        c.r[v0].d[0] = before & changed;
        g.cycles(4);
        co_await g.invoke(0x0031AA90u, 0x0031BFF8u, self, c.r[v0].d[0] & 0xFFFFu);
        c.r[v0].d[0] = ~(before | now);
        g.cycles(4);
        co_await g.invoke(0x0031AA80u, 0x0031C008u, self, c.r[v0].d[0] & 0xFFFFu);
        li(c, v0, 1u);
        g.cycles(1);
    }
    g.cycles(8);
    co_return c.r[v0].d[0];
}

// FUN_001392A0: si a0 no es 0, escribe 0x4C0000-26744 en +24; si +8 no es 0 llama a FUN_00101F90 con (+8, 0x140000-29856) y
// pone +8 en 0; si +12 no es 0 llama a FUN_00136940 con +12, despues al metodo +44 de la tabla +56 de +12 con (+12, 1) si sigue
// sin ser 0, pone +12 en 0, llama a get_game_001363C0 dos veces y a sound_bank_play_001CC8C0 con (juego::banco_sonidos de lo
// devuelto, 3, 127, 64). Si la media palabra baja de a1 (con signo) es > 0, llama a operator_delete_00100400 con a0. Devuelve
// a0.
Task release_children_then_delete_1392a0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    const std::uint64_t flag = c.r[a1].d[0];
    g.cycles(7);
    if (self != 0u) {
        g.write32(base + 24u, 0x004C0000u - 26744u);
        g.cycles(6);
        const std::uint32_t first = g.read32(base + 8u);
        if (first != 0u) {
            g.cycles(3);
            co_await g.invoke(0x00101F90u, 0x001392E0u, first, 0x00140000u - 29856u);
            g.write32(base + 8u, 0u);
            g.cycles(1);
        }
        g.cycles(3);
        const std::uint32_t second = g.read32(base + 12u);
        if (second != 0u) {
            g.cycles(2);
            co_await g.invoke(0x00136940u, 0x001392F8u, second);
            const std::uint32_t again = g.read32(base + 12u);
            g.cycles(3);
            if (again != 0u) {
                g.cycles(4);
                co_await g.invoke(g.read32(g.read32(again + 56u) + 44u), 0x00139314u, again, 1u);
            }
            g.cycles(2);
            g.write32(base + 12u, 0u);
            co_await g.invoke(0x001363C0u, 0x0013931Cu);
            g.cycles(2);
            const std::uint64_t game = co_await g.invoke(0x001363C0u, 0x00139324u);
            g.cycles(5);
            co_await g.invoke(0x001CC8C0u, 0x00139338u, g.read32(static_cast<std::uint32_t>(game) + juego::banco_sonidos), 3u,
                              127u, 64u);
        }
        c.r[v0].sd[0] = static_cast<std::int16_t>(flag & 0xFFFFu);
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            co_await g.invoke(0x00100400u, 0x00139350u, self);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_0031B850: si a0 no es 0, escribe 0x4D0000-16064 en +0 y 15 en +4; si +52 no es 0 llama al metodo +8 de su tabla con
// (+52, 1) y pone +52 en 0; llama a FUN_00100380 con +56 si no es 0 y con +24, a FUN_00329650 con (a0 + 140, -1) y a
// FUN_0031B140 con (a0, 0). Si la media palabra baja de a1 (con signo) es > 0, llama a operator_delete_00100400 con a0.
// Devuelve a0.
Task release_children_then_delete_31b850(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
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
            co_await g.invoke(0x00100380u, 0x0031B8B8u, block);
        }
        g.cycles(2);
        co_await g.invoke(0x00100380u, 0x0031B8C0u, g.read32(base + 24u));
        g.cycles(3);
        co_await g.invoke(0x00329650u, 0x0031B8CCu, base + 140u, 0xFFFFFFFFu);
        c.r[a0].d[0] = self;
        c.r[a1].d[0] = 0u;
        g.cycles(3);
        co_await g.invoke(0x0031B140u, 0x0031B8D8u);
        c.r[v0].sd[0] = static_cast<std::int16_t>(flag & 0xFFFFu);
        g.cycles(4);
        if (c.r[v0].sd[0] <= 0) {
            c.r[v0].d[0] = self;
            g.cycles(5);
            co_return c.r[v0].d[0];
        }
        c.r[v0].d[0] = self;
        c.r[a0].d[0] = self;
        g.cycles(2);
        co_await g.invoke(0x00100400u, 0x0031B8F0u);
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// game_mode_demo_fight_001397D0: con secuenciador::paso 0 reserva 80 bytes (FUN_00100590), los construye con FUN_00352E70 si no
// es 0, los guarda en secuenciador::pantalla, llama a FUN_00352E50 con (pantalla, 0) y a task_add_child_00137320 con (a0,
// pantalla) y pasa al paso 1. Con paso 1, si pantalla::estado vale 4, llama al metodo +44 de su pantalla::tabla_virtual, pone
// secuenciador::pantalla en 0, secuenciador::modo en 8 y el paso en 0.
Task game_mode_demo_fight_001397D0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t seq = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(seq);
    li(c, a1, 1u);
    c.r[v1].d[0] = g.read16(base + secuenciador::paso);
    g.cycles(8);
    if (c.r[v1].d[0] != 1u) {
        g.cycles(2);
        if (c.r[v1].d[0] != 0u) {
            g.cycles(6);
            co_return c.r[v0].d[0];
        }
        g.cycles(2);
        const std::uint64_t screen = co_await g.invoke(0x00100590u, 0x00139808u, 80u);
        g.cycles(2);
        if (screen != 0u) {
            g.cycles(2);
            co_await g.invoke(0x00352E70u, 0x00139818u, screen);
        }
        g.write32(base + secuenciador::pantalla, static_cast<std::uint32_t>(screen));
        g.cycles(4);
        co_await g.invoke(0x00352E50u, 0x00139828u, g.read32(base + secuenciador::pantalla), 0u);
        g.cycles(3);
        co_await g.invoke(0x00137320u, 0x00139834u, seq, g.read32(base + secuenciador::pantalla));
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
            g.write32(base + secuenciador::modo, 8u);
            g.write16(base + secuenciador::paso, 0u);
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
    const std::uint32_t base = static_cast<std::uint32_t>(seq);
    li(c, a1, 1u);
    c.r[v1].d[0] = g.read16(base + secuenciador::paso);
    g.cycles(8);
    if (c.r[v1].d[0] != 1u) {
        g.cycles(2);
        if (c.r[v1].d[0] != 0u) {
            g.cycles(6);
            co_return c.r[v0].d[0];
        }
        g.cycles(2);
        const std::uint64_t screen = co_await g.invoke(0x00100590u, entry + 0x38u, size);
        g.cycles(2);
        if (screen != 0u) {
            g.cycles(2);
            co_await g.invoke(make, entry + 0x48u, screen);
        }
        g.write32(base + secuenciador::pantalla, static_cast<std::uint32_t>(screen));
        g.cycles(4);
        co_await g.invoke(reset, entry + 0x58u, g.read32(base + secuenciador::pantalla), 0u);
        g.cycles(3);
        co_await g.invoke(0x00137320u, entry + 0x64u, seq, g.read32(base + secuenciador::pantalla));
        li(c, v1, g.read16(base + secuenciador::paso) + 1u);
        g.cycles(4);
        g.write16(base + secuenciador::paso, static_cast<std::uint16_t>(c.r[v1].w[0]));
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
            g.write32(base + secuenciador::modo, 8u);
            g.write16(base + secuenciador::paso, 0u);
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
// media palabra gp-29104, construye con thousand_day_war_construct_00222A30 y llama a FUN_00222A10 solo con la pantalla.
Task game_mode_thousand_day_war_00139700(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t seq = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(seq);
    li(c, a1, 1u);
    c.r[v1].d[0] = g.read16(base + secuenciador::paso);
    g.cycles(8);
    if (c.r[v1].d[0] != 1u) {
        g.cycles(2);
        if (c.r[v1].d[0] != 0u) {
            g.cycles(6);
            co_return c.r[v0].d[0];
        }
        li(c, v0, 0xFFFFFFFFu);
        g.cycles(4);
        g.write16(c.r[gp].w[0] - 29104u, 0xFFFFu);
        const std::uint64_t screen = co_await g.invoke(0x00100590u, 0x00139740u, 132u);
        g.cycles(2);
        if (screen != 0u) {
            g.cycles(2);
            co_await g.invoke(0x00222A30u, 0x00139750u, screen);
        }
        g.write32(base + secuenciador::pantalla, static_cast<std::uint32_t>(screen));
        g.cycles(3);
        co_await g.invoke(0x00222A10u, 0x0013975Cu, g.read32(base + secuenciador::pantalla));
        g.cycles(3);
        co_await g.invoke(0x00137320u, 0x00139768u, seq, g.read32(base + secuenciador::pantalla));
        li(c, v1, g.read16(base + secuenciador::paso) + 1u);
        g.cycles(4);
        g.write16(base + secuenciador::paso, static_cast<std::uint16_t>(c.r[v1].w[0]));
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
            g.write32(base + secuenciador::modo, 8u);
            g.write16(base + secuenciador::paso, 0u);
            g.cycles(4);
        }
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_001363D0: si a0 no es 0, escribe 0x4C0000-27072 en +40 y llama a afs_close_001546C0; llama a FUN_00316EE0 con (la
// palabra en gp-28672, palabra +8 + 192, o 0 si es 0); llama al metodo +8 de la tabla +176 de la palabra +8, de la tabla +4
// de la palabra +4 y de la tabla +12 de la palabra +24 (cada uno con a1 = 1 y si no es 0) y pone esas palabras en 0; pone en
// 0 la palabra gp-29148 y, si la media palabra baja de a1 (con signo) es > 0, llama a operator_delete_00100400. Devuelve a0.
Task release_children_then_delete_1363d0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    const std::uint64_t flag = c.r[a1].d[0];
    g.cycles(7);
    if (self != 0u) {
        li(c, v0, 0x004C0000u - 27072u);
        g.cycles(4);
        g.write32(base + 40u, c.r[v0].w[0]);
        co_await g.invoke(0x001546C0u, 0x001363FCu);
        std::uint32_t entry = g.read32(base + 8u);
        g.cycles(3);
        if (entry != 0u) {
            entry += 192u;
            g.cycles(1);
        }
        g.cycles(2);
        co_await g.invoke(0x00316EE0u, 0x00136414u, g.read32(c.r[gp].w[0] - 28672u), entry);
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
        c.r[v0].d[0] = static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int16_t>(flag)));
        g.write32(base + 24u, 0u);
        g.cycles(5);
        g.write32(c.r[gp].w[0] - 29148u, 0u);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            co_await g.invoke(0x00100400u, 0x0013648Cu, self);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_0049B200 (entrada): escribe 0.5f, 0.4f, 0.5f y 1.0f en pila + 32..+44 y llama a FUN_00329C10 con (0x520000+31472,
// pila + 32); guarda 0x4C0000-10288 en 0x520000+31504 y llama a FUN_001027D0 con (0x520000+31472, 0x1A0000-30944,
// 0x520000+31448). Despues llama a FUN_00329B50 con (0x520000+31536, (0.9f, 0.9f, 0.9f, 0), (0, -1.0f, 0, 1.0f)),
// guarda 0x4C0000-10320 en 0x520000+31568 y llama a FUN_001027D0 con (0x520000+31536, 0x1A0000-31040, 0x520000+31520).
// Al final copia las palabras 0x460000+21728 y +21736 a 0x480000-23488 y -23480.
Task init_globals_49b200(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t frame = c.r[sp].w[0];
    li(c, v1, 0x3F000000u);
    li(c, v0, 0x3F800000u);
    g.write32(frame + 36u, 0x3ECCCCCDu);
    g.write32(frame + 32u, 0x3F000000u);
    g.write32(frame + 40u, 0x3F000000u);
    g.write32(frame + 44u, 0x3F800000u);
    g.cycles(14);
    co_await g.invoke(0x00329C10u, 0x0049B238u, 0x00520000u + 31472u, frame + 32u);
    li(c, v1, 0x004C0000u - 10288u);
    li(c, v0, 0x00520000u);
    g.write32(0x00520000u + 31504u, c.r[v1].w[0]);
    g.cycles(11);
    co_await g.invoke(0x001027D0u, 0x0049B264u, 0x00520000u + 31472u, 0x001A0000u - 30944u, 0x00520000u + 31448u);
    g.write32(frame + 52u, 0xBF800000u);
    g.write32(frame + 60u, 0x3F800000u);
    li(c, v0, 0x3F666666u);
    g.write32(frame + 48u, 0u);
    g.write32(frame + 56u, 0u);
    g.write32(frame + 16u, 0x3F666666u);
    g.write32(frame + 20u, 0x3F666666u);
    g.write32(frame + 24u, 0x3F666666u);
    g.cycles(17);
    g.write32(frame + 28u, 0u);
    co_await g.invoke(0x00329B50u, 0x0049B2A8u, 0x00520000u + 31536u, frame + 16u, frame + 48u);
    li(c, v1, 0x004C0000u - 10320u);
    li(c, v0, 0x00520000u);
    g.write32(0x00520000u + 31568u, c.r[v1].w[0]);
    g.cycles(11);
    co_await g.invoke(0x001027D0u, 0x0049B2D4u, 0x00520000u + 31536u, 0x001A0000u - 31040u, 0x00520000u + 31520u);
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
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    const std::uint32_t list = base + 4u;
    li(c, v0, 0x004C0000u - 26912u);
    g.write16(base, 0u);
    g.write32(base + 20u, c.r[v0].w[0]);
    g.write32(base + 4u, 0u);
    g.write32(base + 8u, 0u);
    g.write32(base + 16u, 0u);
    g.write32(base + 12u, 0u);
    g.cycles(21);
    std::uint64_t items = co_await g.invoke(0x00100480u, 0x00136F24u, 96u);
    g.cycles(2);
    if (items != 0u) {
        g.cycles(8);
        items = co_await g.invoke(0x001022A0u, 0x00136FC0u, items, 0x00130000u + 28976u, 0u, 8u, 10u);
        g.cycles(2);
        co_await g.loop(0x00136F2Cu);
    }
    g.write32(list, static_cast<std::uint32_t>(items));
    li(c, v0, 10u);
    g.write32(list + 4u, 10u);
    g.write32(list + 12u, 0u);
    li(c, v1, 0x004C0000u - 26896u);
    g.write32(list + 8u, 0u);
    g.write32(list + 16u, c.r[v1].w[0]);
    g.write32(base + 36u, 0x004C0000u - 26880u);
    li(c, a1, 0x004C0000u - 26992u);
    g.write32(base + 24u, 0u);
    li(c, a0, 0x004C0000u - 26984u);
    g.write32(base + 28u, 0u);
    li(c, v1, 0x004C0000u - 26972u);
    g.write32(base + 32u, 0u);
    g.write32(base + 56u, c.r[a1].w[0]);
    g.write32(base + 20u, c.r[a0].w[0]);
    g.write32(base + 36u, c.r[v1].w[0]);
    c.r[v0].d[0] = self;
    g.write16(base + 44u, static_cast<std::uint16_t>(kind));
    g.write32(base + 48u, 0u);
    g.write8(base + 52u, 0u);
    g.cycles(29);
    g.write16(base, 0u);
    g.cycles(8);
    co_return c.r[v0].d[0];
}

// FUN_0031BE80: pasa a FUN_00135290 (resultado de FUN_0031AA60, resultado de FUN_0031AA50(a0), 1, 0); si devuelve 0,
// devuelve 0. Si no, repite con 2 en el tercer argumento y, si el nuevo resultado es mayor que 0, se queda con el. Devuelve 0
// si ese valor coincide con FUN_0031AAC0, si vale 4 o si vale 7; si no devuelve 1.
Task compare_values_31be80(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    g.cycles(7);
    std::uint64_t first = co_await g.invoke(0x0031AA60u, 0x0031BE9Cu);
    g.cycles(3);
    std::uint64_t second = co_await g.invoke(0x0031AA50u, 0x0031BEA8u, self);
    g.cycles(5);
    std::uint64_t value = co_await g.invoke(0x00135290u, 0x0031BEBCu, first, second, 1u, 0u);
    g.cycles(3);
    c.r[a0].d[0] = self;
    if (value == 0u) {
        g.cycles(2);
        c.r[v0].d[0] = 0u;
    } else {
        g.cycles(2);
        first = co_await g.invoke(0x0031AA60u, 0x0031BED8u);
        g.cycles(3);
        second = co_await g.invoke(0x0031AA50u, 0x0031BEE4u, self);
        g.cycles(5);
        const std::uint64_t again = co_await g.invoke(0x00135290u, 0x0031BEF8u, first, second, 2u, 0u);
        g.cycles(2);
        c.r[a0].d[0] = self;
        if (static_cast<std::int64_t>(again) > 0) {
            value = again;
            g.cycles(1);
        }
        g.cycles(2);
        const std::uint64_t current = co_await g.invoke(0x0031AAC0u, 0x0031BF0Cu);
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
// no sean 0, llama a FUN_00136940 con el puntero, despues (si sigue sin ser 0) a su metodo +44 de la tabla de +56 con
// a1 = 1, y pone el campo en 0. Si los 16 bits bajos de a1 (con signo) son mayores que 0 llama a
// operator_delete_00100400(a0). Devuelve a0.
Task release_three_then_delete_135ca0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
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
                co_await g.invoke(0x00136940u, backs[i][0]);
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
        c.r[v0].d[0] = static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int16_t>(flag & 0xFFFFu)));
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            co_await g.invoke(0x00100400u, 0x00135D7Cu, self);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_001364B0: pone 0 en gp - 29148 y llama en orden a FUN_002B5740, video_mode_select_003527D0 y FUN_00137930; reserva
// 16 bytes (operator_new_00100590) y, si no es 0, llama a FUN_00137900 con el bloque; llama a FUN_001377F0 con
// (resultado de FUN_00137920, 64) y otra vez a FUN_00137920. Reserva 44 bytes y, si no es 0, guarda 0x004C0000 - 27072 en
// +40, ceros en +0 a +24 y el bloque en gp - 29148. Despues llama a FUN_00352720(sp + 32), FUN_0031EDC0(*(gp - 28672) + 272,
// sp + 32), FUN_0031F080(sp + 32, -1), FUN_002761B0, FUN_0013F1B0, FUN_003591A0, FUN_00153B90, FUN_003BD4D0,
// FUN_002AC4B0 (antes pone 0 en gp - 29116), FUN_0019D5D0 (antes pone 0 en gp - 28968, gp - 29108 y gp - 28600) y
// FUN_00352EF0.
Task call_chain_1364b0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t frame = c.r[sp].w[0];
    const std::uint32_t globals = c.r[gp].w[0];
    g.cycles(5);
    g.write32(globals - 29148u, 0u);
    co_await g.invoke(0x002B5740u, 0x001364C4u);
    g.cycles(2);
    co_await g.invoke(0x003527D0u, 0x001364CCu);
    g.cycles(2);
    co_await g.invoke(0x00137930u, 0x001364D4u);
    g.cycles(2);
    const std::uint64_t block = co_await g.invoke(0x00100590u, 0x001364DCu, 16u);
    g.cycles(2);
    if (block != 0u) {
        g.cycles(2);
        co_await g.invoke(0x00137900u, 0x001364ECu, block);
    }
    g.cycles(2);
    const std::uint64_t list = co_await g.invoke(0x00137920u, 0x001364F4u);
    g.cycles(3);
    co_await g.invoke(0x001377F0u, 0x00136500u, list, 64u);
    g.cycles(2);
    co_await g.invoke(0x00137920u, 0x00136508u);
    g.cycles(2);
    const std::uint64_t entry = co_await g.invoke(0x00100590u, 0x00136510u, 44u);
    g.cycles(2);
    if (entry != 0u) {
        const std::uint32_t p = static_cast<std::uint32_t>(entry);
        li(c, v1, 0x004C0000u - 27072u);
        g.write32(p + 40u, c.r[v1].w[0]);
        for (std::uint32_t off = 0; off <= 24u; off += 4u) g.write32(p + off, 0u);
        g.cycles(12);
        g.write32(globals - 29148u, p);
        co_await g.loop(0x00136518u);
    }
    g.cycles(2);
    co_await g.invoke(0x00352720u, 0x00136520u, frame + 32u);
    li(c, v0, g.read32(globals - 28672u));
    g.cycles(4);
    co_await g.invoke(0x0031EDC0u, 0x00136530u, c.r[v0].w[0] + 272u, frame + 32u);
    g.cycles(3);
    co_await g.invoke(0x0031F080u, 0x0013653Cu, frame + 32u, 0xFFFFFFFFu);
    g.cycles(2);
    co_await g.invoke(0x002761B0u, 0x00136544u);
    g.cycles(2);
    co_await g.invoke(0x0013F1B0u, 0x0013654Cu);
    g.cycles(2);
    co_await g.invoke(0x003591A0u, 0x00136554u);
    g.cycles(2);
    co_await g.invoke(0x00153B90u, 0x0013655Cu);
    g.cycles(2);
    co_await g.invoke(0x003BD4D0u, 0x00136564u);
    g.cycles(2);
    g.write32(globals - 29116u, 0u);
    co_await g.invoke(0x002AC4B0u, 0x0013656Cu);
    g.write32(globals - 28968u, 0u);
    g.write32(globals - 29108u, 0u);
    g.cycles(4);
    g.write32(globals - 28600u, 0u);
    co_await g.invoke(0x0019D5D0u, 0x0013657Cu);
    g.cycles(2);
    co_await g.invoke(0x00352EF0u, 0x00136584u);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_00139E80: con a0 distinto de 0 guarda las tablas 0x004D0000 - 448, - 440 y - 428 en +56, +20 y +36 y
// 0x004D0000 - 368 en +1204, llama al metodo +104 de la tabla de +56; pone 0x004C0000 - 22960 en +1224 y llama a
// FUN_00154110 y a file_request_destruct_00154CD0 con (a0 + 1208, 0); guarda 0x004D0000 + 2192 en +1204 y llama al
// metodo +16 de la tabla de a0 + 60 + 1144 con a0 + 60; termina con task_destruct_00136DC0(a0, 0). Si los 16 bits bajos de
// a1 (con signo) son mayores que 0 llama a operator_delete_00100400(a0). Devuelve a0.
Task destruct_then_delete_139e80(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    const std::uint64_t flag = c.r[a1].d[0];
    g.cycles(7);
    if (self != 0u) {
        g.write32(base + 56u, 0x004D0000u - 448u);
        g.write32(base + 20u, 0x004D0000u - 440u);
        li(c, v1, 0x004D0000u - 428u);
        li(c, v0, 0x004D0000u - 368u);
        g.write32(base + 36u, c.r[v1].w[0]);
        g.write32(base + 1204u, c.r[v0].w[0]);
        g.cycles(16);
        co_await g.invoke(g.read32(g.read32(c.r[a0].w[0] + 56u) + 104u), 0x00139EDCu);
        li(c, a0, base + 1208u);
        g.cycles(3);
        if (c.r[a0].d[0] != 0u) {
            li(c, v0, 0x004C0000u - 22960u);
            g.cycles(4);
            g.write32(base + 1224u, c.r[v0].w[0]);
            co_await g.invoke(0x00154110u, 0x00139F30u);
            g.cycles(3);
            co_await g.invoke(0x00154CD0u, 0x00139F3Cu, base + 1208u, 0u);
            g.cycles(2);
            li(c, a0, base + 60u);
            co_await g.loop(0x00139EECu);
        } else {
            li(c, a0, base + 60u);
            g.cycles(1);
        }
        g.cycles(2);
        if (c.r[a0].d[0] != 0u) {
            li(c, v0, 0x004D0000u + 2192u);
            g.write32(base + 1204u, c.r[v0].w[0]);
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
        co_await g.invoke(0x00136DC0u, 0x00139F00u, self, 0u);
        c.r[v0].d[0] = static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int16_t>(flag & 0xFFFFu)));
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            co_await g.invoke(0x00100400u, 0x00139F18u, self);
        }
    }
    g.cycles(2);
    c.r[v0].d[0] = self;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// game_mode_language_select_0013A160: si los 16 bits bajos de FUN_002B5760 no valen 2, pone secuenciador::modo en 5 y
// secuenciador::paso en 0. Si valen 2: con paso 0 reserva 112 bytes (operator_new_00100590), los construye con
// maybe_ConstructMenu si no es 0, los guarda en secuenciador::pantalla, llama a task_add_child_00137320 con
// (a0, pantalla) y suma 1 al paso. Con paso 1, si pantalla::estado vale 4, llama al metodo +44 de la tabla de +56 de la
// pantalla (si no es 0), pone pantalla en 0, modo en 5, paso en 0 y llama a FUN_00135FE0 con get_game_001363C0.
Task game_mode_language_select_0013A160(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t seq = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(seq);
    g.cycles(6);
    const std::uint64_t value = co_await g.invoke(0x002B5760u, 0x0013A178u);
    c.r[a0].d[0] = value & 0xFFFFu;
    li(c, v1, 2u);
    g.cycles(4);
    if (c.r[a0].d[0] == 2u) {
        c.r[v1].d[0] = g.read16(base + secuenciador::paso);
        li(c, a1, 1u);
        g.cycles(4);
        if (c.r[v1].d[0] != 1u) {
            g.cycles(2);
            if (c.r[v1].d[0] != 0u) {
                g.cycles(2);
            } else {
                g.cycles(2);
                const std::uint64_t screen = co_await g.invoke(0x00100590u, 0x0013A1B0u, 112u);
                g.cycles(2);
                if (screen != 0u) {
                    g.cycles(2);
                    co_await g.invoke(0x003564D0u, 0x0013A1C0u, screen);
                }
                g.write32(base + secuenciador::pantalla, static_cast<std::uint32_t>(screen));
                g.cycles(4);
                co_await g.invoke(0x00137320u, 0x0013A1D0u, seq, g.read32(base + secuenciador::pantalla));
                li(c, v1, g.read16(base + secuenciador::paso) + 1u);
                g.cycles(4);
                g.write16(base + secuenciador::paso, static_cast<std::uint16_t>(c.r[v1].w[0]));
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
            g.write32(base + secuenciador::modo, 5u);
            g.cycles(5);
            g.write16(base + secuenciador::paso, 0u);
            const std::uint64_t game = co_await g.invoke(0x001363C0u, 0x0013A220u);
            g.cycles(2);
            co_await g.invoke(0x00135FE0u, 0x0013A228u, game);
        }
        g.cycles(6);
        co_return c.r[v0].d[0];
    }
    li(c, v1, 5u);
    g.write32(base + secuenciador::modo, 5u);
    g.write16(base + secuenciador::paso, 0u);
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
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    g.write32(base + 4u, c.r[a1].w[0]);
    const std::uint32_t count = g.read32(base + 4u);
    li(c, v0, count * 12u);
    g.cycles(15);
    std::uint64_t array = co_await g.invoke(0x00100480u, 0x00138C0Cu, c.r[v0].w[0] + 16u);
    g.cycles(2);
    if (array != 0u) {
        g.cycles(9);
        array = co_await g.invoke(0x001022A0u, 0x00138C38u, array, 0x00140000u - 29456u, 0x00140000u - 29856u, 12u,
                                  static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(count))));
        g.cycles(1);
    }
    g.cycles(3);
    g.write32(base + 8u, static_cast<std::uint32_t>(array));
    const std::uint64_t block = co_await g.invoke(0x00100590u, 0x00138C48u, 80u);
    g.cycles(2);
    if (block != 0u) {
        const std::uint32_t p = static_cast<std::uint32_t>(block);
        g.cycles(3);
        co_await g.invoke(0x00136ED0u, 0x00138C5Cu, block, 1536u);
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
        g.write16(p + 66u, static_cast<std::uint16_t>(c.r[v0].w[0]));
        g.write16(p + 68u, static_cast<std::uint16_t>(c.r[v1].w[0]));
        g.write16(p + 70u, 0u);
        g.write16(p + 72u, 0u);
        g.write8(p + 74u, 0u);
        g.cycles(5);
    }
    g.write32(base + 12u, static_cast<std::uint32_t>(block));
    g.cycles(4);
    co_await g.invoke(0x00137320u, 0x00138CC4u, g.read32(base), g.read32(base + 12u));
    li(c, v1, g.read32(c.r[gp].w[0] - 29140u) | 1u);
    g.write32(c.r[gp].w[0] - 29140u, c.r[v1].w[0]);
    g.cycles(10);
    co_return c.r[v0].d[0];
}

// game_mode_memory_card_00139D60: con secuenciador::paso 0 reserva 1296 bytes (operator_new_00100590) y, si no es 0, los
// construye con FUN_00139FB0, guarda las tablas 0x004C0000 - 26336, - 26328 y - 26316 en +56, +20 y +36 y 0x004C0000 -
// 26256 en +1204, llama al metodo +100 de la tabla de +56 y a FUN_00139F80 con el bloque. Guarda el bloque en
// secuenciador::pantalla, llama a task_add_child_00137320 con (a0, pantalla) y suma 1 al paso. Con paso 1, si
// pantalla::estado vale 4, llama a FUN_001CE870 con juego::reproductor_flujos de get_game_001363C0 (que llama dos veces),
// llama al metodo +44 de la tabla de la pantalla con a1 = 1 (si no es 0), pone pantalla en 0, modo en 6 y paso en 0.
Task game_mode_memory_card_00139D60(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t seq = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(seq);
    li(c, v1, 1u);
    c.r[a0].d[0] = g.read16(base + secuenciador::paso);
    g.cycles(9);
    if (c.r[a0].d[0] != 1u) {
        g.cycles(2);
        if (c.r[a0].d[0] != 0u) {
            g.cycles(6);
            co_return c.r[v0].d[0];
        }
        g.cycles(2);
        const std::uint64_t screen = co_await g.invoke(0x00100590u, 0x00139D9Cu, 1296u);
        const std::uint32_t block = static_cast<std::uint32_t>(screen);
        g.cycles(2);
        if (screen != 0u) {
            g.cycles(2);
            co_await g.invoke(0x00139FB0u, 0x00139DACu, screen);
            g.write32(block + 56u, 0x004C0000u - 26336u);
            g.write32(block + 20u, 0x004C0000u - 26328u);
            li(c, v1, 0x004C0000u - 26316u);
            li(c, v0, 0x004C0000u - 26256u);
            g.write32(block + 36u, 0x004C0000u - 26316u);
            g.write32(block + 1204u, 0x004C0000u - 26256u);
            g.cycles(16);
            co_await g.invoke(g.read32(g.read32(block + 56u) + 100u), 0x00139DECu, screen);
            g.cycles(2);
            co_await g.invoke(0x00139F80u, 0x00139DF4u, screen);
        }
        g.write32(base + secuenciador::pantalla, block);
        g.cycles(4);
        co_await g.invoke(0x00137320u, 0x00139E04u, seq, g.read32(base + secuenciador::pantalla));
        li(c, v1, g.read16(base + secuenciador::paso) + 1u);
        g.cycles(4);
        g.write16(base + secuenciador::paso, static_cast<std::uint16_t>(c.r[v1].w[0]));
    } else {
        li(c, v1, 4u);
        li(c, a0, g.read32(g.read32(base + secuenciador::pantalla) + pantalla::estado));
        g.cycles(5);
        if (c.r[a0].d[0] == 4u) {
            g.cycles(2);
            co_await g.invoke(0x001363C0u, 0x00139E30u);
            g.cycles(2);
            const std::uint64_t game = co_await g.invoke(0x001363C0u, 0x00139E38u);
            g.cycles(2);
            co_await g.invoke(0x001CE870u, 0x00139E40u,
                              g.read32(static_cast<std::uint32_t>(game) + juego::reproductor_flujos));
            const std::uint32_t screen = g.read32(base + secuenciador::pantalla);
            li(c, a0, screen);
            g.cycles(3);
            if (screen != 0u) {
                g.cycles(4);
                co_await g.invoke(g.read32(g.read32(screen + pantalla::tabla_virtual) + 44u), 0x00139E5Cu, screen, 1u);
            }
            g.write32(base + secuenciador::pantalla, 0u);
            li(c, v1, 6u);
            g.write32(base + secuenciador::modo, 6u);
            g.write16(base + secuenciador::paso, 0u);
            g.cycles(4);
        }
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// game_mode_boot_0013A400: con secuenciador::paso 0 llama dos veces a get_game_001363C0 y a FUN_001CCB90 con
// (juego::banco_sonidos, 8213, 0x001E0000) y suma 1 al paso. Con paso 1 llama dos veces a get_game_001363C0 y a
// FUN_001CC980 con juego::banco_sonidos; si devuelve 0, suma 1 al paso. Con paso 2 llama a FUN_002B5760: si la media
// palabra baja vale 2, pone modo en 4 y paso en 0; si vale 0, llama a maybe_SetVoice y SetLanguage con 0 y pone modo en 5
// y paso en 0.
Task game_mode_boot_0013A400(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t seq = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(seq);
    li(c, v1, 2u);
    c.r[a0].d[0] = g.read16(base + secuenciador::paso);
    g.cycles(9);
    if (c.r[a0].d[0] != 2u) {
        li(c, v1, 1u);
        g.cycles(3);
        if (c.r[a0].d[0] != 1u) {
            g.cycles(2);
            if (c.r[a0].d[0] != 0u) {
                g.cycles(6);
                co_return c.r[v0].d[0];
            }
            g.cycles(2);
            co_await g.invoke(0x001363C0u, 0x0013A448u);
            g.cycles(2);
            const std::uint64_t game = co_await g.invoke(0x001363C0u, 0x0013A450u);
            g.cycles(4);
            co_await g.invoke(0x001CCB90u, 0x0013A460u,
                              g.read32(static_cast<std::uint32_t>(game) + juego::banco_sonidos), 8213u, 0x001E0000u);
            li(c, v1, g.read16(base + secuenciador::paso) + 1u);
            g.cycles(4);
            g.write16(base + secuenciador::paso, static_cast<std::uint16_t>(c.r[v1].w[0]));
        } else {
            g.cycles(2);
            co_await g.invoke(0x001363C0u, 0x0013A478u);
            g.cycles(2);
            const std::uint64_t game = co_await g.invoke(0x001363C0u, 0x0013A480u);
            g.cycles(2);
            const std::uint64_t busy = co_await g.invoke(0x001CC980u, 0x0013A488u,
                                                         g.read32(static_cast<std::uint32_t>(game) + juego::banco_sonidos));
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
                g.write16(base + secuenciador::paso, static_cast<std::uint16_t>(c.r[v1].w[0]));
            }
        }
    } else {
        g.cycles(2);
        const std::uint64_t state = co_await g.invoke(0x002B5760u, 0x0013A4BCu);
        c.r[a0].d[0] = state & 65535u;
        li(c, v1, 2u);
        g.cycles(4);
        if (c.r[a0].d[0] != 2u) {
            g.cycles(2);
            if (c.r[a0].d[0] != 0u) {
                g.cycles(2);
            } else {
                g.cycles(2);
                co_await g.invoke(0x002B5730u, 0x0013A4E4u, 0u);
                g.cycles(2);
                co_await g.invoke(0x002B5720u, 0x0013A4ECu, 0u);
                li(c, v1, 5u);
                g.write32(base + secuenciador::modo, 5u);
                g.cycles(4);
                g.write16(base + secuenciador::paso, 0u);
            }
        } else {
            li(c, v1, 4u);
            g.write32(base + secuenciador::modo, 4u);
            g.write16(base + secuenciador::paso, 0u);
            g.cycles(3);
        }
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_0013A920: si a0 no es 0, escribe 0x004C0000 - 26336, - 26328, - 26316 y - 26256 y despues 0x004D0000 - 448, - 440,
// - 428 y - 368 en +56, +20, +36 y +1204 y llama al metodo +104 de la tabla de +56. Si a0 + 1208 no es 0, escribe
// 0x004C0000 - 22960 en +1224 y llama a FUN_00154110 y a file_request_destruct_00154CD0 con (a0 + 1208, 0). Si a0 + 60 no
// es 0, escribe 0x004D0000 + 2192 en +1204 y llama al metodo +16 de la tabla de +1204 con a0 + 60. Llama a
// task_destruct_00136DC0 con (a0, 0) y, si la media palabra baja de a1 (con signo) es > 0, a operator_delete_00100400.
// Devuelve a0.
Task screen_destruct_0013A920(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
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
            co_await g.invoke(0x00154110u, 0x0013AA04u, base + 1208u);
            g.cycles(3);
            co_await g.invoke(0x00154CD0u, 0x0013AA10u, base + 1208u, 0u);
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
        co_await g.invoke(0x00136DC0u, 0x0013A9D4u, self, 0u);
        c.r[v0].sd[0] = static_cast<std::int16_t>(flag & 0xFFFFu);
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            co_await g.invoke(0x00100400u, 0x0013A9ECu, self);
        }
    }
    g.cycles(2);
    c.r[v0].d[0] = self;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_0031B910: llama a FUN_0031B190 con a0 y escribe 0x004D0000 - 16064 en +0, 10 en +64, 2 en +68, a3 en +20, a1 en +44,
// a2 en +48, 0 en +24, +28, +32, +36, +40, +52, +56, +60 y en el byte +136. Llama a FUN_003296A0 con a0 + 140, pide
// (+20) * 8 bytes a operator_new_array_00100480, los guarda en +24 y llama a libc_memset_00124DC0 con (bloque, 0, (+20) * 8).
// Escribe en +28, +32, +36 y +40 el bloque mas 0, 2, 4 y 6 veces (+20) y llama a libc_memset_00124DC0 con
// (a0 + 72, 0, 64, (+20) * 2). Pide 320 bytes a operator_new_array_00100480, los guarda en +56 y escribe en +60 el
// resultado + 63 redondeado a 64 hacia abajo. Llama a FUN_001349F8 con (+44, +48, +60) y escribe 1 en +12 si devuelve 1 y
// 2 si no. Llama a FUN_0031B660 con a0 y devuelve a0.
Task construct_0031B910(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    const std::uint32_t arg1 = static_cast<std::uint32_t>(c.r[a1].d[0]);
    const std::uint32_t arg2 = static_cast<std::uint32_t>(c.r[a2].d[0]);
    const std::uint32_t arg3 = static_cast<std::uint32_t>(c.r[a3].d[0]);
    g.cycles(11);
    co_await g.invoke(0x0031B190u, 0x0031B93Cu, self);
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
    co_await g.invoke(0x003296A0u, 0x0031B990u, base + 140u);
    li(c, v0, g.read32(base + 20u));
    g.cycles(3);
    const std::uint64_t table = co_await g.invoke(0x00100480u, 0x0031B99Cu, c.r[v0].w[0] << 3);
    g.write32(base + 24u, static_cast<std::uint32_t>(table));
    li(c, v0, g.read32(base + 20u));
    g.cycles(6);
    co_await g.invoke(0x00124DC0u, 0x0031B9B4u, table, 0u, c.r[v0].w[0] << 3);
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
    co_await g.invoke(0x00124DC0u, 0x0031B9F8u, base + 72u, 0u, 64u, count << 1);
    g.cycles(2);
    const std::uint64_t buffer = co_await g.invoke(0x00100480u, 0x0031BA00u, 320u);
    g.write32(base + 56u, static_cast<std::uint32_t>(buffer));
    const std::uint32_t rounded = static_cast<std::uint32_t>(buffer) + 63u;
    li(c, v1, rounded);
    g.cycles(4);
    std::uint32_t blocks = static_cast<std::uint32_t>(static_cast<std::int32_t>(rounded) >> 6);
    if (c.r[v1].sd[0] < 0) {
        blocks = static_cast<std::uint32_t>(static_cast<std::int32_t>(rounded + 63u) >> 6);
        g.cycles(2);
    }
    li(c, v0, blocks);
    const std::uint32_t aligned = blocks << 6;
    g.cycles(5);
    g.write32(base + 60u, aligned);
    const std::uint64_t state =
        co_await g.invoke(0x001349F8u, 0x0031BA2Cu, g.read32(base + 44u), g.read32(base + 48u), aligned);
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
    co_await g.invoke(0x0031B660u, 0x0031BA50u, self);
    c.r[v0].d[0] = self;
    g.cycles(8);
    co_return c.r[v0].d[0];
}

// memory_allocator_init_00101460: guarda a1 (bloque) en *a0 y escribe "MEM" en el bloque. Con FUN_00101BB0(32, 64) llena
// bloque + 4, escribe 32769 y 0xFFFF en las medias palabras +8 y +10 y con otra llamada deja bloque + resultado en +20; copia
// +20 en +12 y +16, escribe 0x00410000 - 30416 en +24 y 0 en +28. Sobre la cabecera de *(*a0 + 16) escribe "MEM", +4 =
// a2 - 2 * FUN_00101BB0(32, 64), +8 = 0, +10 = 0xFFFF, +20 = cabecera + FUN_00101BB0(32, 64), +12/+16 = *a0, +24 = 0x00410000 -
// 30416 y +28 = 0. Llama a FUN_00101610(a0 + 12, *(*a0 + 16)), escribe 1 en a0 + 8, convierte a2 a float (sin signo), lo
// divide dos veces por 1024.0 y lo pasa en f12 a FUN_0011F118; termina con FUN_00125FC8(0x00410000 - 30400, a1, a1 + a2, v0).
Task memory_allocator_init_00101460(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = static_cast<std::uint32_t>(g.arg(0));
    const std::uint64_t block = c.r[a1].d[0];
    const std::uint32_t block_base = static_cast<std::uint32_t>(block);
    const std::uint64_t size = c.r[a2].d[0];
    li(c, v1, 77u);
    li(c, v0, 69u);
    g.write32(self, block_base);
    g.write8(block_base, 77u);
    g.write8(block_base + 1u, 69u);
    g.write8(block_base + 2u, 77u);
    g.cycles(18);
    co_await g.invoke(0x00101BB0u, 0x001014A8u, 32u, 64u);
    g.write32(block_base + 4u, c.r[v0].w[0]);
    g.write16(block_base + 8u, 32769u);
    li(c, v0, 0xFFFFFFFFu);
    g.cycles(8);
    g.write16(block_base + 10u, 0xFFFFu);
    co_await g.invoke(0x00101BB0u, 0x001014C8u, 32u, 64u);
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
    co_await g.invoke(0x00101BB0u, 0x00101518u, 32u, 64u);
    li(c, v1, static_cast<std::uint32_t>(size) - (c.r[v0].w[0] << 1));
    g.write32(head + 4u, c.r[v1].w[0]);
    g.write16(head + 8u, 0u);
    li(c, v0, 0xFFFFFFFFu);
    g.cycles(9);
    g.write16(head + 10u, 0xFFFFu);
    co_await g.invoke(0x00101BB0u, 0x0010153Cu, 32u, 64u);
    g.write32(head + 20u, head + c.r[v0].w[0]);
    li(c, v0, mark);
    li(c, v1, g.read32(self));
    g.write32(head + 16u, c.r[v1].w[0]);
    g.write32(head + 12u, c.r[v1].w[0]);
    g.write32(head + 24u, mark);
    g.write32(head + 28u, 0u);
    li(c, v0, g.read32(self));
    g.cycles(13);
    co_await g.invoke(0x00101610u, 0x00101570u, self + 12u, g.read32(c.r[v0].w[0] + 16u));
    li(c, v0, 1u);
    g.cycles(3);
    g.write32(self + 8u, 1u);
    if (static_cast<std::int64_t>(size) >= 0) {
        g.cycles(3);
        c.f[0] = fp::cvt_s_w(static_cast<std::uint32_t>(size));
    } else {
        c.r[v1].d[0] = word(static_cast<std::uint32_t>(size) >> 1) | (size & 1u);
        c.r[v0].d[0] = size & 1u;
        c.f[0] = fp::cvt_s_w(c.r[v1].w[0]);
        c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[0]);
        g.cycles(7);
    }
    li(c, v0, 0x44800000u);
    const std::uint32_t scale = 0x44800000u;
    c.f[0] = fp::ee::div(c.fcr31, c.f[0], scale);
    c.f[12] = fp::ee::div(c.fcr31, c.f[0], scale);
    g.cycles(11);
    co_await g.invoke(0x0011F118u, 0x001015D0u);
    g.cycles(6);
    co_await g.invoke(0x00125FC8u, 0x001015E8u, 0x00410000u - 30400u, block, block_base + static_cast<std::uint32_t>(size),
                      c.r[v0].d[0]);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_00139040: cuenta los nodos de un arbol: devuelve 1 mas los nodos de los hijos *(a0 + 4) y *(a0 + 8); cada hijo
// apunta 24 bytes antes de su nodo, cuyos hijos estan en +28 y +32 del puntero. Los dos niveles siguientes van en linea
// y el tercero se cuenta llamando de nuevo a FUN_00139040(hijo + 24).
Task count_nodes_00139040(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t node = static_cast<std::uint32_t>(g.arg(0));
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
                co_await g.invoke(0x00139040u, backs[4u * side + 2u * mid_side + low_side], leaf + 24u);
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

// FUN_00136040: game_construct_00136040. a0 = juego. Llama a FUN_00125FC8(0x0040B7D0), pone 0 en gp - 29140 y llama a
// FUN_00139280(0). Crea el banco de sonidos (operator_new_00100590(72) y sound_bank_construct_001CCFA0) en
// juego::banco_sonidos y llama a su metodo +12 de la tabla +68 con 4; crea el reproductor de flujos (12 bytes,
// FUN_001CEDE0) en juego::reproductor_flujos y llama a FUN_001CECF0; llama a FUN_00100230(0). Arma en juego::tareas un
// bloque de 16 bytes (tabla 0x004B9678 en +12) con tres tareas en +0 (732 bytes, FUN_0013B340), +4 (72 bytes,
// game_sequence_construct_0013A8C0) y +8 (80 bytes, FUN_00154660), cada una iniciada (FUN_0013B2F0, FUN_0013A8A0,
// FUN_00154510) y agregada con FUN_001373A0 a lo que devuelve FUN_00137920. Copia *0x005277E0 en +32, pone 0 en
// juego::carga_en_curso y en +36, llama a random_seed_mt19937_001AFAD0(1) y afs_open_001546F0, crea en +8 un objeto de
// 928 bytes (camera_construct_0015E9E0 con *(gp - 28672) y 4096) y lo configura con FUN_0015E640 y el rectangulo (0, 0,
// FUN_003526F0, video_mode_screen_height_003526C0) en enteros; crea en +12 uno de 496 bytes (FUN_0031A290 con 100, 100,
// 100) y lo pasa a FUN_00321C40. Termina con FUN_00125FC8(0x0040B7F0).
Task game_construct_00136040(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t game = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(game);
    const std::uint32_t frame = c.r[sp].w[0];
    g.cycles(9);
    co_await g.invoke(0x00125FC8u, 0x00136064u, 0x0040B7D0u);
    g.cycles(3);
    g.write32(c.r[gp].w[0] - 29140u, 0u);
    co_await g.invoke(0x00139280u, 0x00136070u, 0u);
    g.cycles(2);
    co_await g.invoke(0x00100590u, 0x00136078u, 72u);
    g.cycles(2);
    std::uint64_t made = c.r[v0].d[0];
    if (made != 0u) {
        g.cycles(2);
        co_await g.invoke(0x001CCFA0u, 0x00136088u, made);
    }
    g.write32(base + juego::banco_sonidos, static_cast<std::uint32_t>(made));
    const std::uint32_t sounds = g.read32(base + juego::banco_sonidos);
    g.cycles(6);
    co_await g.invoke(g.read32(g.read32(sounds + 68u) + 12u), 0x001360A0u, sounds, 4u);
    g.cycles(2);
    co_await g.invoke(0x00100590u, 0x001360A8u, 12u);
    g.cycles(2);
    made = c.r[v0].d[0];
    if (made != 0u) {
        g.cycles(2);
        co_await g.invoke(0x001CEDE0u, 0x001360B8u, made);
    }
    g.write32(base + juego::reproductor_flujos, static_cast<std::uint32_t>(made));
    g.cycles(3);
    co_await g.invoke(0x001CECF0u, 0x001360C4u, g.read32(base + juego::reproductor_flujos));
    g.cycles(2);
    co_await g.invoke(0x00100230u, 0x001360CCu, 0u);
    g.cycles(2);
    co_await g.invoke(0x00100590u, 0x001360D4u, 16u);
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
        co_await g.invoke(0x00100590u, part.after_new, part.size);
        g.cycles(2);
        made = c.r[v0].d[0];
        if (made != 0u) {
            g.cycles(2);
            co_await g.invoke(part.construct, part.after_construct, made);
        }
        g.write32(tasks + 4u * i, static_cast<std::uint32_t>(made));
        g.cycles(3);
        co_await g.invoke(part.start, part.after_start, g.read32(tasks + 4u * i));
        g.cycles(2);
        co_await g.invoke(0x00137920u, part.after_list);
        g.cycles(3);
        co_await g.invoke(0x001373A0u, part.after_add, c.r[v0].d[0], g.read32(tasks + 4u * i));
    }
    li(c, v0, g.read32(0x005277E0u));
    g.write32(base + 32u, c.r[v0].w[0]);
    g.write8(base + juego::carga_en_curso, 0u);
    g.cycles(7);
    g.write32(base + 36u, 0u);
    co_await g.invoke(0x001AFAD0u, 0x001361A8u, 1u);
    g.cycles(2);
    co_await g.invoke(0x001546F0u, 0x001361B0u);
    g.cycles(2);
    co_await g.invoke(0x003526C0u, 0x001361B8u);
    c.f[0] = fp::cvt_w_s(c.f[0]);
    const std::uint32_t height = c.f[0];
    g.cycles(4);
    co_await g.invoke(0x003526F0u, 0x001361C8u);
    c.f[0] = fp::cvt_w_s(c.f[0]);
    li(c, v0, c.f[0]);
    g.write32(frame + 76u, height);
    g.write32(frame + 64u, 0u);
    g.write32(frame + 68u, 0u);
    g.cycles(8);
    g.write32(frame + 72u, c.r[v0].w[0]);
    co_await g.invoke(0x00100590u, 0x001361E8u, 928u);
    g.cycles(2);
    made = c.r[v0].d[0];
    if (made != 0u) {
        g.cycles(4);
        co_await g.invoke(0x0015E9E0u, 0x00136200u, made, g.read32(c.r[gp].w[0] - 28672u), 4096u);
    }
    g.write32(base + 8u, static_cast<std::uint32_t>(made));
    g.cycles(4);
    co_await g.invoke(0x0015E640u, 0x00136210u, g.read32(base + 8u), frame + 64u);
    g.cycles(2);
    co_await g.invoke(0x00100590u, 0x00136218u, 496u);
    g.cycles(2);
    made = c.r[v0].d[0];
    if (made != 0u) {
        const std::uint32_t object = static_cast<std::uint32_t>(made);
        g.cycles(5);
        co_await g.invoke(0x0031A290u, 0x0013627Cu, made, 100u, 100u, 100u);
        const std::uint32_t inner = object + 240u;
        g.cycles(6);
        g.write32(object + 240u, inner + 4u);
        co_await g.invoke(0x00321E50u, 0x00136294u, inner + 4u, 16u, 0u);
        g.cycles(2);
        co_await g.invoke(0x0031C550u, 0x0013629Cu, inner + 32u);
        g.write32(inner + 240u, inner);
        li(c, v0, 0x004B9650u);
        g.write32(object + 144u, 0x004B9650u);
        g.cycles(7);
        co_await g.invoke(0x0031A180u, 0x001362B8u, made, object + 272u);
        g.cycles(2);
        g.write32(base + 12u, object);
        co_await g.loop(0x00136224u);
    } else {
        g.write32(base + 12u, 0u);
        g.cycles(1);
    }
    const std::uint32_t view = g.read32(g.read32(base + 8u) + 560u);
    li(c, v0, g.read32(base + 8u));
    g.cycles(5);
    co_await g.invoke(0x00321C40u, 0x00136238u, view, g.read32(base + 12u), g.read32(view + 16u));
    g.cycles(3);
    co_await g.invoke(0x00125FC8u, 0x00136244u, 0x0040B7F0u);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_00138D40: a0 = menu. Segun el byte +64: con 1 llama a FUN_00139040(*(menu + 32) + 24) si +32 no es 0 y, si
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
    const std::uint32_t self = static_cast<std::uint32_t>(self64);
    const auto position = [&g, self](std::uint32_t offset) -> std::int32_t {
        return static_cast<std::int16_t>(g.read16(self + offset));
    };
    const auto entry_at = [&g, self]() -> std::uint32_t {
        const std::uint32_t list = g.read32(self + 60u);
        return g.read32(list + 8u) + static_cast<std::uint32_t>(g.read16(self + 70u)) * 12u;
    };
    const std::uint32_t state = g.read8(self + 64u);
    c.r[a0].d[0] = state;  // el original deja el estado en a0 (llega asi a get_pads_00135C90)
    c.r[v1].d[0] = 1u;  // el original compara el estado con v1 = 1
    g.cycles(9);
    if (state == 1u) {
        const std::uint32_t owner = g.read32(self + 32u);
        c.r[v1].d[0] = owner;
        g.cycles(3);
        std::uint64_t busy = 0u;
        if (owner != 0u) {
            g.cycles(2);
            co_await g.invoke(0x00139040u, 0x00138FCCu, owner + 24u);
            busy = c.r[v0].d[0];
            g.cycles(1);
        }
        g.cycles(2);
        if (busy != 0u) {
            g.cycles(5);
            co_return c.r[v0].d[0];
        }
        g.write8(entry_at() + 1u, 0u);
        g.write8(self + 64u, 0u);
        const std::uint32_t count = g.read16(self) + 1u;
        g.write16(self, static_cast<std::uint16_t>(count));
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
    co_await g.invoke(0x00135C90u, 0x00138D7Cu);
    g.cycles(3);
    co_await g.invoke(0x0013B120u, 0x00138D88u, c.r[v0].d[0], 0xFFFFFFFFu);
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
            g.write16(self + 70u, static_cast<std::uint16_t>(position(70u) - 1));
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
                g.write16(self + 70u, static_cast<std::uint16_t>(value));
                g.cycles(4);
                std::int32_t top = 0;
                if (g.read8(self + 74u) != 0u) {
                    g.cycles(4);
                    top = position(66u) - position(68u);
                } else {
                    g.cycles(1);
                }
                g.write16(self + 72u, static_cast<std::uint16_t>(top));
                play = g.read8(self + 74u);
                g.cycles(2);
            }
        } else {
            g.write16(self + 70u, static_cast<std::uint16_t>(position(70u) + 1));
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
                g.write16(self + 70u, static_cast<std::uint16_t>(value));
                g.cycles(4);
                std::int32_t top = 0;
                if (g.read8(self + 74u) != 0u) {
                    g.cycles(2);
                } else {
                    top = position(66u) - position(68u);
                    g.cycles(3);
                }
                g.write16(self + 72u, static_cast<std::uint16_t>(top));
                play = g.read8(self + 74u);
                g.cycles(2);
            }
        }
        // el original lleva la bandera de sonido en a0 (arriba) o a1 (abajo, con a0 = cantidad)
        if (up) {
            c.r[a0].d[0] = play;
        } else {
            c.r[a0].d[0] = static_cast<std::uint64_t>(static_cast<std::int64_t>(position(66u)));
            c.r[a1].d[0] = play;
        }
        const std::int32_t now = position(70u);
        const std::int32_t top = position(72u);
        g.cycles(5);
        if (now < top) {
            g.cycles(2);
            g.write16(self + 72u, static_cast<std::uint16_t>(now));
            co_await g.loop(backs.loop_at);
        } else {
            const std::int32_t visible = position(68u);
            g.cycles(5);
            if (!(now - top < visible)) {
                g.write16(self + 72u, static_cast<std::uint16_t>(position(72u) + 1));
                g.cycles(3);
            }
        }
        g.cycles(2);
        if (play != 0u) {
            g.cycles(2);
            co_await g.invoke(0x001363C0u, backs.first);
            g.cycles(2);
            co_await g.invoke(0x001363C0u, backs.second);
            const std::uint32_t sounds = g.read32(c.r[v0].w[0] + juego::banco_sonidos);
            g.cycles(5);
            co_await g.invoke(0x001CC8C0u, backs.sound, sounds, 1u, 127u, 64u);
        }
    }
    g.cycles(2);
    co_await g.invoke(0x00135C90u, 0x00138F30u);
    g.cycles(3);
    co_await g.invoke(0x0013B180u, 0x00138F3Cu, c.r[v0].d[0], 0xFFFFFFFFu);
    c.r[v1].d[0] = c.r[v0].w[0] & 16384u;
    g.cycles(4);
    if ((c.r[v0].w[0] & 16384u) == 0u) {
        g.cycles(5);
        co_return c.r[v0].d[0];
    }
    g.cycles(2);
    co_await g.invoke(0x001363C0u, 0x00138F54u);
    g.cycles(2);
    co_await g.invoke(0x001363C0u, 0x00138F5Cu);
    const std::uint32_t sounds = g.read32(c.r[v0].w[0] + juego::banco_sonidos);
    g.cycles(5);
    co_await g.invoke(0x001CC8C0u, 0x00138F70u, sounds, 2u, 127u, 64u);
    const std::uint32_t list = g.read32(self + 60u);
    const std::uint32_t entry = entry_at();
    c.r[v1].d[0] = g.read8(entry);
    g.cycles(10);
    if (g.read8(entry) == 0u) {
        g.cycles(5);
        co_return c.r[v0].d[0];
    }
    g.write32(list + 16u, 0u);
    g.cycles(4);
    c.r[a2].d[0] = word(list);  // el original deja la lista en a2 (lw, con signo)
    co_await g.invoke(0x00137320u, 0x00138FA8u, self64, g.read32(entry + 4u));
    g.write8(entry + 1u, 1u);
    c.r[v1].d[0] = 1u;
    g.cycles(4);
    g.write8(self + 64u, 1u);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

}  // namespace
