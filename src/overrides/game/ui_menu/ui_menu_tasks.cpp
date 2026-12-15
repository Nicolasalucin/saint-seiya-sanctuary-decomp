// ui_menu: funciones limpias que llaman a otras del juego (corrutinas con Guest, como las de combat_tasks.cpp). Lo incluye
// overrides.cpp; el despacho (start con el marco del original), is_clean y los retornos en kCleanReturns estan alla.
// Registros: v0, v1 y f0 quedan como en el original. Los argumentos que el original pone antes de llamar se ponen igual; los que
// no toca quedan como los dejo la llamada anterior (o quien llamo). Los destinos sin nombre van por su direccion.
// l23-l43 (2026-12-14, pc2).

namespace {

// FUN_00387170: llama a task_construct_00136ED0 con (a0, 1536); despues guarda 0x4CFA00 en +56, 0x4CFA08 en +20, 0x4CFA14 en
// +36, 0 en +60..+88, -1 en +92 y 0 en +96 y +100 (todo de a0). Devuelve a0; v1 queda en -1.
Task construct_387170(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t object = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(object);
    g.cycles(6);
    co_await g.invoke(0x00136ED0u, 0x00387188u, object, 1536u);
    li(c, v1, 0xFFFFFFFFu);
    g.write32(base + 56u, 0x004CFA00u);
    g.write32(base + 20u, 0x004CFA08u);
    g.write32(base + 36u, 0x004CFA14u);
    for (std::uint32_t offset = 60u; offset <= 88u; offset += 4u) g.write32(base + offset, 0u);
    g.write32(base + 92u, 0xFFFFFFFFu);
    g.write32(base + 96u, 0u);
    g.write32(base + 100u, 0u);
    g.cycles(26);
    co_return object;
}

// FUN_0036B180: con p = palabra +348 de a0, guarda 1.0 en p+16 y 0 en p+20; llama a FUN_00258240(p) con f12 = f13 = 0,
// FUN_00258230(p) con f12 = 0, FUN_00258220(p) con f12 = 5.0 y FUN_002581D0(p, 1). Despues guarda 0 en +48 de la palabra +348 de
// a0 (leida otra vez). Devuelve lo que devuelve la ultima llamada; v1 queda en esa palabra +348.
Task call_four_on_member_348_36b180(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t object = g.arg(0);
    li(c, v0, 0x3F800000u);
    c.f[12] = 0u;
    c.f[13] = 0u;
    const std::uint32_t member = g.read32(object + 348u);
    li(c, v1, member);
    g.write32(member + 16u, 0x3F800000u);
    g.write32(member + 20u, 0u);
    const std::uint64_t target = word(g.read32(object + 348u));
    g.cycles(14);
    co_await g.invoke(0x00258240u, 0x0036B1B8u, target);
    c.f[12] = 0u;
    g.cycles(3);
    co_await g.invoke(0x00258230u, 0x0036B1C4u, target);
    li(c, v0, 0x40A00000u);
    c.f[12] = 0x40A00000u;
    g.cycles(4);
    co_await g.invoke(0x00258220u, 0x0036B1D4u, target);
    g.cycles(3);
    const std::uint64_t result = co_await g.invoke(0x002581D0u, 0x0036B1E0u, target, 1);
    const std::uint32_t again = g.read32(object + 348u);
    li(c, v1, again);
    g.write32(again + 48u, 0u);
    g.cycles(7);
    co_return result;
}

// FUN_00258C90: con e = palabra +140 de a0 + 528 * (16 bits bajos de a1), llama al metodo +116 de la tabla de e (+8) con a0 = e y
// a1-a3 como llegaron; despues guarda 0 en e+416 y llama a FUN_00143FE0 con (e, a2, a3) como llegaron. Devuelve lo que devuelve
// esa llamada. v1 queda en 33 * (16 bits bajos de a1) si las llamadas no lo cambian.
Task call_on_entry_258c90(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t object = g.arg(0);
    const std::uint64_t third = g.arg(2);
    const std::uint64_t fourth = g.arg(3);
    const std::uint32_t index = static_cast<std::uint32_t>(g.arg(1) & 0xFFFFu);
    li(c, v1, 33u * index);
    const std::uint32_t offset = 528u * index;
    const std::uint32_t entries = g.read32(object + 140u);
    li(c, v0, entries);
    const std::uint32_t entry = entries + offset;
    const std::uint32_t method = g.read32(g.read32(entry + 8u) + 116u);
    g.cycles(18);
    co_await g.invoke(method, 0x00258CD8u, entry);
    g.write32(g.read32(object + 140u) + offset + 416u, 0u);
    const std::uint32_t again = g.read32(object + 140u);
    li(c, v0, again);
    g.cycles(8);
    const std::uint64_t result = co_await g.invoke(0x00143FE0u, 0x00258CF8u, again + offset, third, fourth);
    g.cycles(7);
    co_return result;
}

// FUN_002573B0: pone el byte +56 en 0 y 1 en +48; llama al metodo +112 de la tabla en +88 con (a0 + 80, a1 como llego) y al metodo
// +112 de la tabla en +472 con (a0 + 464, a1 como llego); despues, para la palabra +92 y la palabra +476, llama al metodo +28 de la
// tabla en su +16 con (esa palabra, 1). Devuelve lo que devuelve la ultima llamada.
Task call_four_methods_2573b0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t object = g.arg(0);
    const std::uint64_t second = g.arg(1);
    const std::uint32_t base = static_cast<std::uint32_t>(object);
    li(c, v0, 1u);
    g.write8(base + 56u, 0u);
    g.write32(base + 48u, 1u);
    std::uint32_t method = g.read32(g.read32(base + 88u) + 112u);
    g.cycles(13);
    co_await g.invoke(method, 0x002573E4u, base + 80u);
    method = g.read32(g.read32(base + 472u) + 112u);
    g.cycles(5);
    co_await g.invoke(method, 0x002573F8u, base + 464u, second);
    std::uint32_t member = g.read32(base + 92u);
    method = g.read32(g.read32(member + 16u) + 28u);
    g.cycles(5);
    co_await g.invoke(method, 0x0025740Cu, member, 1u);
    member = g.read32(base + 476u);
    method = g.read32(g.read32(member + 16u) + 28u);
    g.cycles(5);
    const std::uint64_t result = co_await g.invoke(method, 0x00257420u, member, 1u);
    g.cycles(5);
    co_return result;
}

// FUN_00359100: options_screen_construct_00359100 (F-0148). Llama a task_construct_00136ED0 con (a0, 1536); guarda 0x4CE6B0 en
// +56, 0x4CE6B8 en +20 y 0x4CE6C4 en +36; pone en 0 los bytes +60 y +118 y las palabras +68, +76, +80 y +88 a +112; guarda 0xFF01
// en los 16 bits de +84. Devuelve a0. v1 queda en 0xFF01.
Task options_screen_construct_00359100(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t object = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(object);
    g.cycles(6);
    co_await g.invoke(0x00136ED0u, 0x00359118u, object, 1536u);
    li(c, v1, 0xFF01u);
    g.write32(base + 56u, 0x004CE6B0u);
    g.write32(base + 20u, 0x004CE6B8u);
    g.write32(base + 36u, 0x004CE6C4u);
    g.write8(base + 60u, 0u);
    g.write32(base + 76u, 0u);
    g.write32(base + 80u, 0u);
    for (std::uint32_t offset = 88u; offset <= 112u; offset += 4u) g.write32(base + offset, 0u);
    g.write8(base + 118u, 0u);
    g.write32(base + 68u, 0u);
    g.write16(base + 84u, 0xFF01u);
    g.cycles(28);
    co_return object;
}

// FUN_003BDD60: llama a FUN_00137920 con los registros como llegaron y a FUN_001373A0 con (lo devuelto, a0); guarda f12 (como
// llego) en +80 de a0. Si a1 no es 0 y a2 no es -1 guarda a2 en +68, a1 en +72, 2 en +64 y 0 en los 16 bits de +0 y de +60.
// Devuelve lo que devuelve FUN_001373A0.
Task calls_3bdd60(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t object = g.arg(0);
    const std::uint64_t second = g.arg(1);
    const std::uint64_t third = g.arg(2);
    const std::uint32_t base = static_cast<std::uint32_t>(object);
    const std::uint32_t f12_bits = c.f[12];
    g.cycles(11);
    const std::uint64_t first = co_await g.invoke(0x00137920u, 0x003BDD8Cu);
    g.cycles(3);
    const std::uint64_t result = co_await g.invoke(0x001373A0u, 0x003BDD98u, first, object);
    g.cycles(2);
    g.write32(base + 80u, f12_bits);
    if (second != 0u) {
        li(c, v1, 0xFFFFFFFFu);
        g.cycles(3);
        if (third != 0xFFFFFFFFFFFFFFFFull) {
            g.write32(base + 68u, static_cast<std::uint32_t>(third));
            li(c, v1, 2u);
            g.write32(base + 72u, static_cast<std::uint32_t>(second));
            g.write32(base + 64u, 2u);
            g.write16(base, 0u);
            g.write16(base + 60u, 0u);
            g.cycles(6);
        }
    }
    g.cycles(7);
    co_return result;
}

// Forma comun de FUN_00221180, FUN_00359080, FUN_0037C760, FUN_0037C7E0, FUN_00381E20 y FUN_00387030: con a0 distinto de 0
// guarda las tres tablas en +56, +20 y +36, llama a `first` con (a0, a1 como llego) y a task_destruct_00136DC0(a0, 0). Si los
// 16 bits bajos de a1 (con signo) son mayores que 0 llama a operator_delete_00100400(a0). Devuelve a0. Los retornos de las tres
// llamadas son back, back + 12 y back + 36.
Task destruct_with_tables(Guest &g, std::uint32_t table56, std::uint32_t table20, std::uint32_t table36, std::uint32_t first,
                          std::uint32_t back) {
    Cpu &c = *g.c;
    const std::uint64_t object = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    const std::uint32_t base = static_cast<std::uint32_t>(object);
    g.cycles(7);
    if (object != 0u) {
        li(c, v1, table20);
        li(c, v0, table36);
        g.write32(base + 56u, table56);
        g.write32(base + 20u, table20);
        g.write32(base + 36u, table36);
        g.cycles(10);
        co_await g.invoke(first, back, object, flags);
        g.cycles(3);
        co_await g.invoke(0x00136DC0u, back + 12u, object, 0);
        const std::int64_t low = static_cast<std::int16_t>(flags & 0xFFFFu);
        c.r[v0].sd[0] = low;
        g.cycles(4);
        if (low > 0) {
            g.cycles(2);
            co_await g.invoke(0x00100400u, back + 36u, object);
        }
    }
    g.cycles(6);
    co_return object;
}

// FUN_00221180: destruct_with_tables con 0x4CEA80, 0x4CEA88, 0x4CEA94 y FUN_003677D0.
Task destruct_221180(Guest &g) { return destruct_with_tables(g, 0x004CEA80u, 0x004CEA88u, 0x004CEA94u, 0x003677D0u, 0x002211C4u); }

// FUN_00359080: destruct_with_tables con 0x4CE6B0, 0x4CE6B8, 0x4CE6C4 y FUN_00358E40.
Task destruct_359080(Guest &g) { return destruct_with_tables(g, 0x004CE6B0u, 0x004CE6B8u, 0x004CE6C4u, 0x00358E40u, 0x003590C4u); }

// FUN_0037C760: destruct_with_tables con 0x4CFA00, 0x4CFA08, 0x4CFA14 y FUN_00386E80.
Task destruct_37c760(Guest &g) { return destruct_with_tables(g, 0x004CFA00u, 0x004CFA08u, 0x004CFA14u, 0x00386E80u, 0x0037C7A4u); }

// FUN_0037C7E0: destruct_with_tables con 0x4D0F90, 0x4D0F98, 0x4D0FA4 y FUN_003BD700.
Task destruct_37c7e0(Guest &g) { return destruct_with_tables(g, 0x004D0F90u, 0x004D0F98u, 0x004D0FA4u, 0x003BD700u, 0x0037C824u); }

// FUN_00381E20: destruct_with_tables con 0x4D1080, 0x4D1088, 0x4D1094 y FUN_003BF720.
Task destruct_381e20(Guest &g) { return destruct_with_tables(g, 0x004D1080u, 0x004D1088u, 0x004D1094u, 0x003BF720u, 0x00381E64u); }

// FUN_00387030: destruct_with_tables con 0x4D1030, 0x4D1038, 0x4D1044 y FUN_003BDFB0.
Task destruct_387030(Guest &g) { return destruct_with_tables(g, 0x004D1030u, 0x004D1038u, 0x004D1044u, 0x003BDFB0u, 0x00387074u); }

// FUN_00382A00: para las palabras +96, +92 y +100 (en ese orden): si no es 0 llama al metodo +44 de la tabla en su +56 con
// (esa palabra, 1); despues la pone en 0. Devuelve v0 como quedo.
Task release_three_382a00(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = static_cast<std::uint32_t>(g.arg(0));
    static constexpr std::uint32_t kOffsets[3] = {96u, 92u, 100u};
    static constexpr std::uint32_t kBacks[3] = {0x00382A2Cu, 0x00382A4Cu, 0x00382A6Cu};
    for (int k = 0; k < 3; ++k) {
        const std::uint32_t member = g.read32(base + kOffsets[k]);
        li(c, a0, member);
        g.cycles(k == 0 ? 7 : 4);
        if (member != 0u) {
            const std::uint32_t method = g.read32(g.read32(member + 56u) + 44u);
            g.cycles(4);
            co_await g.invoke(method, kBacks[k], member, 1u);
        }
        g.write32(base + kOffsets[k], 0u);
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_0025AAB0: pone en 0 los 16 bits de +106. Para la palabra +108 y despues la +112: si no es 0 llama al metodo +8 de la
// tabla en su +36 con (esa palabra, 1); despues la pone en 0. Si la palabra +4 no es 0 llama a operator_delete_array_00100380
// con (esa palabra - 16); despues la pone en 0. Devuelve v0 como quedo; v1 queda con la palabra +4 leida.
Task clear_members_25aab0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = static_cast<std::uint32_t>(g.arg(0));
    g.write16(base + 106u, 0u);
    std::uint32_t member = g.read32(base + 108u);
    li(c, a0, member);
    g.cycles(8);
    if (member != 0u) {
        const std::uint32_t method = g.read32(g.read32(member + 36u) + 8u);
        g.cycles(4);
        co_await g.invoke(method, 0x0025AAE0u, member, 1u);
    }
    g.write32(base + 108u, 0u);
    member = g.read32(base + 112u);
    li(c, a0, member);
    g.cycles(4);
    if (member != 0u) {
        const std::uint32_t method = g.read32(g.read32(member + 36u) + 8u);
        g.cycles(4);
        co_await g.invoke(method, 0x0025AB00u, member, 1u);
    }
    g.write32(base + 112u, 0u);
    const std::uint32_t block = g.read32(base + 4u);
    li(c, v1, block);
    g.cycles(4);
    if (block != 0u) {
        g.cycles(2);
        co_await g.invoke(0x00100380u, 0x0025AB18u, block - 16u);
    }
    g.write32(base + 4u, 0u);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_0025EC10: para i de 0 a 3 llama a FUN_0025EBB0 con a0 = a0 + (16 bits bajos de a1, con signo) * 320 + i * 80 + 688 y f12
// como llego. Devuelve lo que devuelve la ultima llamada; v1 queda en 0.
Task call_four_25ec10(Guest &g) {
    Cpu &c = *g.c;
    const std::int32_t index = static_cast<std::int16_t>(g.arg(1) & 0xFFFFu);
    const std::uint32_t row = static_cast<std::uint32_t>(g.arg(0)) + static_cast<std::uint32_t>(index) * 320u;
    const std::uint32_t scale = c.f[12];
    g.cycles(13);
    for (std::uint32_t i = 0; i < 4u; ++i) {
        if (i != 0u) co_await g.loop(0x0025EC44u);
        li(c, v1, i);
        c.f[12] = scale;
        g.cycles(9);
        co_await g.invoke(0x0025EBB0u, 0x0025EC68u, row + i * 80u + 688u);
        li(c, v1, i + 1u < 4u ? 1u : 0u);
        g.cycles(4);
    }
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_0025AFD0: si la palabra +864 no es 0 llama al metodo +44 de la tabla en su +8 con (esa palabra). Llama a FUN_0013EE30 con
// (a0 + 48); si devolvio 1 guarda 2 en +48, llama a get_game_001363C0 con los registros como estan y guarda en +60 la palabra +36 de
// lo devuelto. Despues llama al metodo +44 de la tabla en +88 con (a0 + 80) y al metodo +44 de la tabla en +472 con (a0 + 464).
// Devuelve lo que devuelve la ultima llamada; v1 queda en 1.
Task update_25afd0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = static_cast<std::uint32_t>(g.arg(0));
    const std::uint32_t member = g.read32(base + 864u);
    li(c, a0, member);
    g.cycles(7);
    if (member != 0u) {
        const std::uint32_t method = g.read32(g.read32(member + 8u) + 44u);
        g.cycles(4);
        co_await g.invoke(method, 0x0025AFFCu, member);
    }
    g.cycles(2);
    const std::uint64_t state = co_await g.invoke(0x0013EE30u, 0x0025B004u, base + 48u);
    li(c, v1, 1u);
    g.cycles(3);
    if (state == 1u) {
        li(c, v0, 2u);
        g.cycles(3);
        g.write32(base + 48u, 2u);
        const std::uint64_t made = co_await g.invoke(0x001363C0u, 0x0025B044u);
        const std::uint32_t value = g.read32(static_cast<std::uint32_t>(made) + 36u);
        li(c, v0, value);
        g.cycles(3);
        g.write32(base + 60u, value);
        co_await g.loop(0x0025B010u);
    }
    std::uint32_t method = g.read32(g.read32(base + 88u) + 44u);
    g.cycles(4);
    co_await g.invoke(method, 0x0025B020u, base + 80u);
    method = g.read32(g.read32(base + 472u) + 44u);
    g.cycles(4);
    co_await g.invoke(method, 0x0025B030u, base + 464u);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_003ADC80: p = palabra +0 de a0 + 4 * (16 bits bajos de a1). Si la palabra en p no es 0 (q): si su palabra +0 no es 0 llama
// al metodo +8 de la tabla en su +16 con (esa palabra, 1); pone en 0 la palabra +0 de q, llama a operator_delete_array_00100380 con
// la palabra +4 de q, pone en 0 la palabra +4 y llama a operator_delete_00100400(q). Al final pone en 0 la palabra en p (releida).
// Devuelve v0 como quedo; v1 queda con esa direccion.
Task release_slot_3adc80(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t table = static_cast<std::uint32_t>(g.arg(0));
    const std::uint32_t offset = (static_cast<std::uint32_t>(g.arg(1)) & 0xFFFFu) << 2;
    const std::uint32_t entry = g.read32(g.read32(table) + offset);
    li(c, v1, g.read32(table) + offset);
    g.cycles(12);
    if (entry != 0u) {
        const std::uint32_t inner = g.read32(entry);
        g.cycles(3);
        if (inner != 0u) {
            const std::uint32_t method = g.read32(g.read32(inner + 16u) + 8u);
            g.cycles(4);
            co_await g.invoke(method, 0x003ADCCCu, inner, 1u);
        }
        g.write32(entry, 0u);
        g.cycles(3);
        co_await g.invoke(0x00100380u, 0x003ADCD8u, g.read32(entry + 4u));
        g.cycles(3);
        g.write32(entry + 4u, 0u);
        co_await g.invoke(0x00100400u, 0x003ADCE4u, entry);
    }
    const std::uint32_t slot = g.read32(table) + offset;
    li(c, v1, slot);
    g.write32(slot, 0u);
    g.cycles(9);
    co_return c.r[v0].d[0];
}

// FUN_0035FAB0: con a0 distinto de 0 guarda 0x4CE850 en +16; si la palabra +4 no es 0 llama al metodo +44 de la tabla en su +56 con
// (esa palabra, 1); pone en 0 las palabras +4, +8 y +12. Si los 16 bits bajos de a1 (con signo) son mayores que 0 llama a
// operator_delete_00100400(a0). Devuelve a0.
Task destruct_35fab0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t object = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    const std::uint32_t base = static_cast<std::uint32_t>(object);
    g.cycles(7);
    if (object != 0u) {
        li(c, v0, 0x004CE850u);
        g.write32(base + 16u, 0x004CE850u);
        const std::uint32_t member = g.read32(base + 4u);
        g.cycles(6);
        if (member != 0u) {
            const std::uint32_t method = g.read32(g.read32(member + 56u) + 44u);
            g.cycles(4);
            co_await g.invoke(method, 0x0035FAF4u, member, 1u);
        }
        const std::int64_t low = static_cast<std::int16_t>(flags & 0xFFFFu);
        c.r[v0].sd[0] = low;
        g.write32(base + 4u, 0u);
        g.write32(base + 8u, 0u);
        g.write32(base + 12u, 0u);
        g.cycles(6);
        if (low > 0) {
            g.cycles(2);
            co_await g.invoke(0x00100400u, 0x0035FB14u, object);
        }
    }
    g.cycles(6);
    co_return object;
}

// FUN_00384390: con a0 distinto de 0: si la palabra +4 no es 0 llama al metodo +8 de la tabla en su +16 con (esa palabra, 1); pone
// en 0 la palabra +4 y llama a destroy_new_array_00101F90 con (palabra +0, FUN_003AFE90); pone en 0 la palabra +0. Si los 16 bits
// bajos de a1 (con signo) son mayores que 0 llama a operator_delete_00100400(a0). Devuelve a0.
Task destruct_384390(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t object = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    const std::uint32_t base = static_cast<std::uint32_t>(object);
    g.cycles(7);
    if (object != 0u) {
        const std::uint32_t member = g.read32(base + 4u);
        g.cycles(3);
        if (member != 0u) {
            const std::uint32_t method = g.read32(g.read32(member + 16u) + 8u);
            g.cycles(4);
            co_await g.invoke(method, 0x003843C8u, member, 1u);
        }
        g.write32(base + 4u, 0u);
        g.cycles(5);
        co_await g.invoke(0x00101F90u, 0x003843DCu, g.read32(base), 0x003AFE90u);
        const std::int64_t low = static_cast<std::int16_t>(flags & 0xFFFFu);
        c.r[v0].sd[0] = low;
        g.cycles(4);
        g.write32(base, 0u);
        if (low > 0) {
            g.cycles(2);
            co_await g.invoke(0x00100400u, 0x003843F4u, object);
        }
    }
    g.cycles(6);
    co_return object;
}

// FUN_003AEDD0: para i desde 0 mientras i < palabra +8 (sin signo; se relee en cada vuelta) llama al metodo +44 de la tabla en
// +8 del elemento palabra +16 + 464 * i, con el elemento en a0 y el resto de los registros como estan. Devuelve v0 como quedo.
Task call_each_3aedd0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = static_cast<std::uint32_t>(g.arg(0));
    const std::uint32_t count = g.read32(base + 8u);
    li(c, v1, count != 0u ? 1u : 0u);
    g.cycles(10);
    if (count != 0u) {
        g.cycles(1);
        for (std::uint32_t i = 0, offset = 0;; offset += 464u) {
            const std::uint32_t element = g.read32(base + 16u) + offset;
            li(c, v0, g.read32(base + 16u));
            const std::uint32_t method = g.read32(g.read32(element + 8u) + 44u);
            g.cycles(6);
            co_await g.invoke(method, 0x003AEE1Cu, element);
            ++i;
            const bool more = i < g.read32(base + 8u);
            li(c, v1, more ? 1u : 0u);
            g.cycles(5);
            if (!more) break;
            co_await g.loop(0x003AEE04u);
        }
        g.cycles(2);
        co_await g.loop(0x003AEDF8u);
    }
    g.cycles(2 + 5);
    co_return c.r[v0].d[0];
}

// FUN_003B14B0: para i desde 0 mientras i < los 16 bits +8 (con signo; se releen en cada vuelta) llama al metodo +40 de la tabla en
// +8 del elemento palabra +4 + 384 * i, con el elemento en a0 y el resto de los registros como estan. Devuelve v0 como quedo.
Task call_each_3b14b0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = static_cast<std::uint32_t>(g.arg(0));
    const std::int32_t count = static_cast<std::int16_t>(g.read16(base + 8u));
    li(c, v1, count > 0 ? 1u : 0u);
    g.cycles(10);
    if (count > 0) {
        g.cycles(1);
        for (std::int32_t i = 0, offset = 0;; offset += 384) {
            const std::uint32_t element = g.read32(base + 4u) + static_cast<std::uint32_t>(offset);
            li(c, v0, g.read32(base + 4u));
            const std::uint32_t method = g.read32(g.read32(element + 8u) + 40u);
            g.cycles(6);
            co_await g.invoke(method, 0x003B14FCu, element);
            ++i;
            const bool more = i < static_cast<std::int16_t>(g.read16(base + 8u));
            li(c, v1, more ? 1u : 0u);
            g.cycles(5);
            if (!more) break;
            co_await g.loop(0x003B14E4u);
        }
        g.cycles(2);
        co_await g.loop(0x003B14D8u);
    }
    g.cycles(2 + 5);
    co_return c.r[v0].d[0];
}

// FUN_002B7680: guarda 0x4CBC30 en +144; llama a mat4_set_identity_00322CE0 con a0 y con a0 + 64; pone en 0 las palabras +128,
// +132, +136 y +140; pide operator_new_00100590(28). Si devolvio un puntero p distinto de 0 guarda p + 4 en p y llama a
// FUN_00321E50 con (p + 4, 16, 0). Guarda p en +132. Devuelve a0.
Task construct_2b7680(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t object = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(object);
    li(c, v0, 0x004CBC30u);
    g.cycles(9);
    g.write32(base + 144u, 0x004CBC30u);
    co_await g.invoke(0x00322CE0u, 0x002B76A4u, object);
    g.cycles(2);
    co_await g.invoke(0x00322CE0u, 0x002B76ACu, base + 64u);
    g.write32(base + 128u, 0u);
    g.write32(base + 132u, 0u);
    g.write32(base + 136u, 0u);
    g.cycles(6);
    g.write32(base + 140u, 0u);
    const std::uint64_t made = co_await g.invoke(0x00100590u, 0x002B76C4u, 28u);
    g.cycles(2);
    const std::uint32_t block = static_cast<std::uint32_t>(made);
    if (made != 0u) {
        g.write32(block, block + 4u);
        g.cycles(5);
        co_await g.invoke(0x00321E50u, 0x002B76ECu, block + 4u, 16u, 0u);
        g.cycles(2);
        g.write32(base + 132u, block);
        co_await g.loop(0x002B76D0u);
    } else {
        g.write32(base + 132u, block);
        g.cycles(1);
    }
    g.cycles(2 + 5);
    co_return object;
}

// FUN_00258900: para i = 0 .. 159 llama al metodo +16 de la tabla en +324 del elemento a0 + 336 * i (con el elemento en a0); si el
// byte bajo de lo devuelto es 0 devuelve 0. Si las 160 devolvieron distinto de 0 devuelve 1.
Task all_160_258900(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = static_cast<std::uint32_t>(g.arg(0));
    g.cycles(6);
    for (std::uint32_t i = 0;;) {
        li(c, v1, i * 7u);
        const std::uint32_t element = base + i * 336u;
        li(c, v0, i * 336u);
        const std::uint32_t method = g.read32(g.read32(element + 324u) + 16u);
        g.cycles(11);
        const std::uint64_t r = co_await g.invoke(method, 0x00258944u, element);
        g.cycles(3);
        if ((r & 0xFFu) == 0u) {
            g.cycles(2 + 5);
            co_return 0u;
        }
        i = (i + 1u) & 0xFFFFu;
        g.cycles(5);
        if (i >= 160u) break;
        li(c, v0, 1u);
        co_await g.loop(0x00258918u);
    }
    g.cycles(1 + 5);
    co_return 1u;
}

// FUN_0025C1F0: pone en 0 la palabra +68. Si el byte +848 es 0: si la palabra +72 no es 0 llama al metodo +8 de la tabla en su +12
// con (esa palabra, 1); si no, pone en 0 el byte +848. Pone en 0 la palabra +72. Despues, si la palabra +76 no es 0 llama al metodo
// +8 de la tabla en su +60 con (esa palabra, 1); pone en 0 la palabra +76. Devuelve v0 como quedo; v1 queda con el byte +848 leido.
Task release_two_25c1f0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = static_cast<std::uint32_t>(g.arg(0));
    g.write32(base + 68u, 0u);
    const std::uint32_t flag = g.read8(base + 848u);
    li(c, v1, flag);
    g.cycles(7);
    if (flag != 0u) {
        g.write32(base + 72u, 0u);
        g.cycles(3);
        g.write8(base + 848u, 0u);
        co_await g.loop(0x0025C22Cu);
    } else {
        const std::uint32_t first = g.read32(base + 72u);
        g.cycles(3);
        if (first != 0u) {
            const std::uint32_t method = g.read32(g.read32(first + 12u) + 8u);
            g.cycles(4);
            co_await g.invoke(method, 0x0025C228u, first, 1u);
        }
        g.write32(base + 72u, 0u);
        g.cycles(1);
    }
    const std::uint32_t second = g.read32(base + 76u);
    g.cycles(3);
    if (second != 0u) {
        const std::uint32_t method = g.read32(g.read32(second + 60u) + 8u);
        g.cycles(4);
        co_await g.invoke(method, 0x0025C248u, second, 1u);
    }
    g.cycles(2);
    g.write32(base + 76u, 0u);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_003936F0: segun los 16 bits +0 de a0 (en a1): 2 llama al metodo +104 de la tabla en +56 y despues a FUN_00136940(a0); 1 llama
// a FUN_00393350; 0 llama a FUN_00393420; otro valor no llama a nada. Devuelve v0 como quedo.
Task dispatch_state_3936f0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t object = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(object);
    const std::uint32_t state = g.read16(base);
    li(c, v1, 2u);
    li(c, a1, state);
    g.cycles(7);
    if (state == 2u) {
        const std::uint32_t method = g.read32(g.read32(base + 56u) + 104u);
        g.cycles(4);
        co_await g.invoke(method, 0x00393758u);
        g.cycles(2);
        co_await g.invoke(0x00136940u, 0x00393760u, object);
        g.cycles(1 + 3);
        co_return c.r[v0].d[0];
    }
    li(c, v1, 1u);
    g.cycles(3);
    if (state == 1u) {
        g.cycles(2);
        co_await g.invoke(0x00393350u, 0x00393740u);
        g.cycles(2 + 1 + 3);
        co_return c.r[v0].d[0];
    }
    g.cycles(2);
    if (state == 0u) {
        g.cycles(2);
        co_await g.invoke(0x00393420u, 0x00393730u);
        g.cycles(2 + 1 + 3);
        co_return c.r[v0].d[0];
    }
    g.cycles(2 + 3);
    co_return c.r[v0].d[0];
}

// FUN_002587F0: si la palabra +56 no es 0 llama al metodo +8 de la tabla en su +8 con (esa palabra, 1); pone en 0 la palabra +56.
// Para i = 0 .. 159 llama al metodo +24 de la tabla en +88 del elemento a0 + 336 * i, con el elemento + 80. Devuelve v0 como quedo.
Task release_and_call_160_2587f0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = static_cast<std::uint32_t>(g.arg(0));
    const std::uint32_t member = g.read32(base + 56u);
    li(c, a0, member);
    g.cycles(8);
    if (member != 0u) {
        const std::uint32_t method = g.read32(g.read32(member + 8u) + 8u);
        g.cycles(4);
        co_await g.invoke(method, 0x00258820u, member, 1u);
    }
    g.write32(base + 56u, 0u);
    g.cycles(2);
    for (std::uint32_t i = 0;;) {
        const std::uint32_t element = base + i * 336u;
        li(c, v1, i * 7u);
        li(c, v0, element);
        const std::uint32_t method = g.read32(g.read32(element + 88u) + 24u);
        g.cycles(11);
        co_await g.invoke(method, 0x00258854u, element + 80u);
        i = (i + 1u) & 0xFFFFu;
        li(c, v1, i < 160u ? 1u : 0u);
        g.cycles(5);
        if (i >= 160u) break;
        co_await g.loop(0x00258828u);
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_003AFB80: para i desde 0 mientras i < palabra +416 (sin signo; se relee en cada vuelta): si la palabra en (palabra +420) + 4 * i
// no es 0 llama al metodo +20 de la tabla en su +12 con esa palabra en a0. Devuelve v0 como quedo.
Task call_each_present_3afb80(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = static_cast<std::uint32_t>(g.arg(0));
    const std::uint32_t count = g.read32(base + 416u);
    li(c, v1, count);
    g.cycles(10);
    if (count != 0u) {
        g.cycles(1);
        for (std::uint32_t i = 0, offset = 0;;) {
            const std::uint32_t slot = g.read32(base + 420u) + offset;
            li(c, v1, slot);
            const std::uint32_t entry = g.read32(slot);
            li(c, a0, entry);
            g.cycles(5);
            if (entry != 0u) {
                const std::uint32_t method = g.read32(g.read32(entry + 12u) + 20u);
                g.cycles(4);
                co_await g.invoke(method, 0x003AFBD0u);
            }
            ++i;
            offset += 4u;
            const bool more = i < g.read32(base + 416u);
            li(c, v1, more ? 1u : 0u);
            g.cycles(5);
            if (!more) break;
            co_await g.loop(0x003AFBACu);
        }
        g.cycles(1);
    }
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_0025D9F0: recorre la lista que empieza en la palabra +88 de la palabra +20 de a0 (siguiente en +8). Para cada nodo cuya
// palabra +16 es 2 llama al metodo +236 de la tabla de su palabra +0 con esa palabra; si el byte bajo de lo devuelto es 0 el
// resultado pasa a 0. Devuelve 1 si ninguna devolvio 0 (o si la palabra +20 es 0).
Task all_kind2_25d9f0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = static_cast<std::uint32_t>(g.arg(0));
    std::uint32_t result = 1u;
    const std::uint32_t owner = g.read32(base + 20u);
    li(c, v0, owner);
    g.cycles(7);
    if (owner != 0u) {
        std::uint32_t node = g.read32(owner + 88u);
        g.cycles(1);
        for (;;) {
            const std::uint32_t kind = g.read32(node + 16u);
            li(c, v1, kind);
            li(c, v0, 2u);
            g.cycles(4);
            if (kind == 2u) {
                const std::uint32_t target = g.read32(node);
                const std::uint32_t method = g.read32(g.read32(target) + 236u);
                g.cycles(5);
                const std::uint64_t r = co_await g.invoke(method, 0x0025DA4Cu, target);
                c.r[v0].d[0] = r & 0xFFu;
                g.cycles(3);
                if ((r & 0xFFu) == 0u) {
                    g.cycles(2);
                    result = 0u;
                }
                co_await g.loop(0x0025DA20u);
            }
            node = g.read32(node + 8u);
            g.cycles(4);
            if (node == 0u) break;
            co_await g.loop(0x0025DA10u);
        }
    }
    g.cycles(2 + 5);
    co_return result;
}

// FUN_003AFE00: guarda a1 en +416 y lo que devuelve operator_new_array_00100480(a1 * 4) en +420; pone en 0 las a1 palabras de ese
// bloque (releyendo +416 en cada vuelta); llama a FUN_0014BFF0(a0); pone en 0 la palabra +432 y el byte +429 y guarda el byte bajo
// de a2 en +428. Devuelve v0 como quedo.
Task init_slots_3afe00(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t object = g.arg(0);
    const std::uint32_t count = static_cast<std::uint32_t>(g.arg(1));
    const std::uint32_t mode = static_cast<std::uint32_t>(g.arg(2));
    const std::uint32_t base = static_cast<std::uint32_t>(object);
    g.write32(base + 416u, count);
    g.cycles(9);
    const std::uint64_t block = co_await g.invoke(0x00100480u, 0x003AFE24u, count << 2);
    g.write32(base + 420u, static_cast<std::uint32_t>(block));
    const std::uint32_t stored = g.read32(base + 416u);
    li(c, v0, stored);
    li(c, a0, 0u);
    g.cycles(5);
    if (stored != 0u) {
        li(c, v1, 0u);
        g.cycles(1);
        for (std::uint32_t i = 0, offset = 0;;) {
            g.write32(g.read32(base + 420u) + offset, 0u);
            ++i;
            offset += 4u;
            const bool more = i < g.read32(base + 416u);
            li(c, a0, i);
            li(c, v1, offset);
            li(c, v0, more ? 1u : 0u);
            g.cycles(8);
            if (!more) break;
            co_await g.loop(0x003AFE3Cu);
        }
        g.cycles(1);
    }
    g.cycles(2);
    co_await g.invoke(0x0014BFF0u, 0x003AFE68u, object);
    g.write32(base + 432u, 0u);
    g.write8(base + 429u, 0u);
    g.write8(base + 428u, mode & 0xFFu);
    g.cycles(8);
    co_return c.r[v0].d[0];
}

// FUN_002585D0: si la palabra +56 no es 0 llama al metodo +24 de la tabla en +16 de su palabra +12 (con esa palabra +12); si el
// byte bajo de lo devuelto es 0 devuelve 0. Despues llama al metodo +20 de la tabla en a0 + 53876 con a0 + 64 y devuelve 1 si el
// byte bajo de lo devuelto no es 0, si no 0.
Task check_two_2585d0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = static_cast<std::uint32_t>(g.arg(0));
    const std::uint32_t member = g.read32(base + 56u);
    li(c, v0, member);
    g.cycles(6);
    if (member != 0u) {
        const std::uint32_t target = g.read32(member + 12u);
        const std::uint32_t method = g.read32(g.read32(target + 16u) + 24u);
        g.cycles(5);
        const std::uint64_t r = co_await g.invoke(method, 0x002585FCu, target);
        g.cycles(3);
        if ((r & 0xFFu) == 0u) {
            g.cycles(2 + 4);
            co_return 0u;
        }
    }
    li(c, v0, base + 64u + 0x00010000u);
    const std::uint32_t method = g.read32(g.read32(base + 53876u) + 20u);
    g.cycles(7);
    const std::uint64_t r = co_await g.invoke(method, 0x0025862Cu, base + 64u);
    g.cycles(3);
    if ((r & 0xFFu) == 0u) {
        g.cycles(2 + 4);
        co_return 0u;
    }
    g.cycles(1 + 4);
    co_return 1u;
}

// FUN_0025D860: si los 16 bits bajos de a1 (con signo) son -2 llama al metodo +28 de la tabla en +608 de la palabra +20 de a0, con
// esa palabra. Si no, recorre la lista que empieza en la palabra +88 de la palabra +20 (siguiente en +8) y, en el primer nodo cuyos
// 16 bits +20 (con signo) son iguales, llama al metodo +68 de la tabla de su palabra +0 con esa palabra. Devuelve v0 como quedo.
Task dispatch_by_id_25d860(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = static_cast<std::uint32_t>(g.arg(0));
    const std::int64_t id = static_cast<std::int16_t>(g.arg(1) & 0xFFFFu);
    c.r[a1].sd[0] = id;
    li(c, v1, 0xFFFFFFFEu);
    g.cycles(6);
    if (id == -2) {
        const std::uint32_t owner = g.read32(base + 20u);
        const std::uint32_t method = g.read32(g.read32(owner + 608u) + 28u);
        g.cycles(5);
        co_await g.invoke(method, 0x0025D8D4u, owner);
        g.cycles(2);
        co_await g.loop(0x0025D8B8u);
    } else {
        const std::uint32_t owner = g.read32(base + 20u);
        li(c, v1, owner);
        std::uint32_t node = g.read32(owner + 88u);
        li(c, a0, node);
        g.cycles(2);
        for (;;) {
            const std::int64_t key = static_cast<std::int16_t>(g.read16(node + 20u));
            c.r[v1].sd[0] = key;
            g.cycles(3);
            if (key == id) {
                const std::uint32_t target = g.read32(node);
                const std::uint32_t method = g.read32(g.read32(target) + 68u);
                g.cycles(5);
                co_await g.invoke(method, 0x0025D8A0u, target);
                g.cycles(2);
                break;
            }
            node = g.read32(node + 8u);
            li(c, a0, node);
            g.cycles(3);
            if (node == 0u) {
                g.cycles(1);
                break;
            }
            co_await g.loop(0x0025D880u);
        }
    }
    g.cycles(2 + 2);
    co_return c.r[v0].d[0];
}

// Forma comun de FUN_003B09B0 y FUN_003B0130: para i desde 0 mientras i < la palabra `count_at` (sin signo; se relee en cada
// vuelta) llama al metodo +44 de la tabla en +8 del elemento (palabra `base_at`) + stride * i, con el elemento en a0. Al terminar
// guarda 1 en la palabra +8. Devuelve v0 como quedo.
Task call_each_then_set_8(Guest &g, std::uint32_t entry_cycles, std::uint32_t count_at, std::uint32_t base_at,
                          std::uint32_t stride, std::uint32_t back, std::uint32_t top, std::uint32_t done) {
    Cpu &c = *g.c;
    const std::uint32_t base = static_cast<std::uint32_t>(g.arg(0));
    const std::uint32_t count = g.read32(base + count_at);
    li(c, v1, count != 0u ? 1u : 0u);
    g.cycles(entry_cycles);
    if (count == 0u) {
        li(c, v1, 1u);
        g.cycles(1);
    } else {
        g.cycles(1);
        for (std::uint32_t i = 0, offset = 0;;) {
            const std::uint32_t first = g.read32(base + base_at);
            li(c, v0, first);
            const std::uint32_t element = first + offset;
            const std::uint32_t method = g.read32(g.read32(element + 8u) + 44u);
            g.cycles(6);
            co_await g.invoke(method, back, element);
            ++i;
            offset += stride;
            const bool more = i < g.read32(base + count_at);
            li(c, v1, more ? 1u : 0u);
            g.cycles(5);
            if (!more) break;
            co_await g.loop(top);
        }
        g.cycles(2);
        li(c, v1, 1u);
        co_await g.loop(done);
    }
    g.cycles(2);
    g.write32(base + 8u, 1u);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_003B09B0: call_each_then_set_8 con la cuenta en +20, los elementos en +24 y paso 480.
Task call_each_3b09b0(Guest &g) { return call_each_then_set_8(g, 10u, 20u, 24u, 480u, 0x003B0A00u, 0x003B09E8u, 0x003B09DCu); }

// FUN_003B0130: call_each_then_set_8 con la cuenta en +24, los elementos en +16 y paso 384.
Task call_each_3b0130(Guest &g) { return call_each_then_set_8(g, 5u + 5u, 24u, 16u, 384u, 0x003B0180u, 0x003B0168u, 0x003B015Cu); }

// FUN_003AF960: llama a FUN_0014B8E0 con los registros como llegaron; despues, para i desde 0 mientras i < palabra +416 (sin signo;
// se relee en cada vuelta): si la palabra en (palabra +420) + 4 * i no es 0 llama al metodo +20 de la tabla en su +12 con esa
// palabra en a0. Devuelve v0 como quedo.
Task call_then_each_present_3af960(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = static_cast<std::uint32_t>(g.arg(0));
    g.cycles(7);
    co_await g.invoke(0x0014B8E0u, 0x003AF97Cu);
    const std::uint32_t count = g.read32(base + 416u);
    li(c, v1, count);
    g.cycles(4);
    if (count != 0u) {
        g.cycles(1);
        for (std::uint32_t i = 0, offset = 0;;) {
            const std::uint32_t slot = g.read32(base + 420u) + offset;
            li(c, v1, slot);
            const std::uint32_t entry = g.read32(slot);
            li(c, a0, entry);
            g.cycles(5);
            if (entry != 0u) {
                const std::uint32_t method = g.read32(g.read32(entry + 12u) + 20u);
                g.cycles(4);
                co_await g.invoke(method, 0x003AF9B4u);
                g.cycles(1);
            }
            ++i;
            offset += 4u;
            const bool more = i < g.read32(base + 416u);
            li(c, v1, more ? 1u : 0u);
            g.cycles(5);
            if (!more) break;
            co_await g.loop(0x003AF990u);
        }
        g.cycles(1);
    }
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_0025E350: llama a FUN_00149820 con a0 + 2128.
Task call_149820_25e350(Guest &g) {
    Cpu &c = *g.c;
    li(c, a0, static_cast<std::uint32_t>(g.arg(0)) + 2128u);
    return single_call(g, 4u, 0x00149820u, 0x0025E360u, 3u);
}

// FUN_002B7210: llama a FUN_00136940 con los registros como llegaron.
Task call_136940_2b7210(Guest &g) { return single_call(g, 4u, 0x00136940u, 0x002B7220u, 3u); }

// FUN_00360620: llama a FUN_00361500 con los registros como llegaron.
Task call_361500_360620(Guest &g) { return single_call(g, 4u, 0x00361500u, 0x00360630u, 3u); }

// FUN_00367DC0: llama a FUN_0036C640 con los registros como llegaron.
Task call_36c640_367dc0(Guest &g) { return single_call(g, 4u, 0x0036C640u, 0x00367DD0u, 3u); }

// FUN_0036A330: llama a FUN_0036C640 con los registros como llegaron.
Task call_36c640_36a330(Guest &g) { return single_call(g, 4u, 0x0036C640u, 0x0036A340u, 3u); }

// FUN_0036AF20: llama a FUN_0036C640 con los registros como llegaron.
Task call_36c640_36af20(Guest &g) { return single_call(g, 4u, 0x0036C640u, 0x0036AF30u, 3u); }

// FUN_00387220: llama a FUN_00136940 con los registros como llegaron.
Task call_136940_387220(Guest &g) { return single_call(g, 4u, 0x00136940u, 0x00387230u, 3u); }

// FUN_003950D0: llama a FUN_003950F0 con los registros como llegaron.
Task call_3950f0_3950d0(Guest &g) { return single_call(g, 4u, 0x003950F0u, 0x003950E0u, 3u); }

// FUN_003951E0: llama a FUN_00395A10 con los registros como llegaron.
Task call_395a10_3951e0(Guest &g) { return single_call(g, 4u, 0x00395A10u, 0x003951F0u, 3u); }

// FUN_00395280: llama a FUN_00395C20 con los registros como llegaron.
Task call_395c20_395280(Guest &g) { return single_call(g, 4u, 0x00395C20u, 0x00395290u, 3u); }

// FUN_00395C30: llama a FUN_00359430 con los registros como llegaron.
Task call_359430_395c30(Guest &g) { return single_call(g, 4u, 0x00359430u, 0x00395C40u, 3u); }

// FUN_0025F9E0: llama a color_animation_update_00223580 con f12 = float en 0x511710.
Task call_color_animation_update_25f9e0(Guest &g) {
    Cpu &c = *g.c;
    li(c, v0, 0x00510000u);
    c.f[12] = g.read32(0x00511710u);
    return single_call(g, 5u, 0x00223580u, 0x0025F9F4u, 3u);
}

// FUN_002B6240: llama a FUN_002B5760 con los registros como llegaron y guarda los 16 bits bajos del resultado en +76 de a0.
Task store_result_76_2b6240(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = static_cast<std::uint32_t>(g.arg(0));
    g.cycles(5);
    const std::uint64_t result = co_await g.invoke(0x002B5760u, 0x002B6254u);
    g.write16(base + 76u, static_cast<std::uint16_t>(result));
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_003873B0: llama a FUN_003952D0 con (sp + 28, palabra +100 de a0) y devuelve los 16 bits sin signo que quedan en sp + 28.
Task read_back_16_3873b0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t value = g.read32(static_cast<std::uint32_t>(g.arg(0)) + 100u);
    const std::uint32_t out = c.r[sp].w[0] + 28u;
    g.cycles(5);
    co_await g.invoke(0x003952D0u, 0x003873C4u, out, value);
    g.cycles(4);
    co_return g.read16(out);
}

// FUN_00221EC0: pone el byte +176 en 1 y los 16 bits +180 en -1 (de a0); llama a FUN_0025A0A0 con los registros como estan.
Task call_25a0a0_221ec0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = static_cast<std::uint32_t>(g.arg(0));
    g.write8(base + 176u, 1u);
    g.write16(base + 180u, 0xFFFFu);
    li(c, v0, 0xFFFFFFFFu);
    return single_call(g, 7u, 0x0025A0A0u, 0x00221EDCu, 3u);
}

// FUN_00255410: llama al metodo +104 de la tabla en +56 de a0, con los registros como llegaron.
Task call_method_104_255410(Guest &g) {
    const std::uint32_t target = g.read32(g.read32(static_cast<std::uint32_t>(g.arg(0)) + 56u) + 104u);
    return single_call(g, 6u, target, 0x00255428u, 3u);
}

// FUN_0025C0D0: guarda a1 en +68 y a2 en +72; llama a FUN_0025C100 con (a0, a1, a0 + 72, a0 + 76).
Task call_25c100_25c0d0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = static_cast<std::uint32_t>(g.arg(0));
    g.write32(base + 68u, static_cast<std::uint32_t>(g.arg(1)));
    g.write32(base + 72u, static_cast<std::uint32_t>(g.arg(2)));
    li(c, a2, base + 72u);
    li(c, a3, base + 76u);
    return single_call(g, 7u, 0x0025C100u, 0x0025C0ECu, 3u);
}

// FUN_0025C4F0: llama a FUN_002594E0 y despues a FUN_00259FA0 con el mismo a0.
Task call_pair_25c4f0(Guest &g) { return call_pair_same_a0(g, 0x002594E0u, 0x0025C504u, 0x00259FA0u, 0x0025C50Cu); }

// FUN_00367EC0: llama a FUN_0036C3C0 y despues a FUN_0036B350 con el mismo a0.
Task call_pair_367ec0(Guest &g) { return call_pair_same_a0(g, 0x0036C3C0u, 0x00367ED4u, 0x0036B350u, 0x00367EDCu); }

// FUN_003ADA30: pone en 0 la palabra en a0, llama a FUN_003AD830 con los registros como llegaron y devuelve el a0 de entrada.
Task clear_then_call_3ad830_3ada30(Guest &g) {
    const std::uint64_t self = g.arg(0);
    g.write32(static_cast<std::uint32_t>(self), 0u);
    g.cycles(6);
    co_await g.invoke(0x003AD830u, 0x003ADA48u);
    g.cycles(5);
    co_return self;
}

// FUN_00258BD0: llama al metodo +28 de la tabla en +16 del objeto en +28 de a0 (a0 = ese objeto).
Task call_member_method_28_258bd0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = g.read32(static_cast<std::uint32_t>(g.arg(0)) + 28u);
    const std::uint32_t target = g.read32(g.read32(object + 16u) + 28u);
    li(c, a0, object);
    return single_call(g, 7u, target, 0x00258BECu, 3u);
}

// FUN_00258C00: llama al metodo +24 de la tabla en +16 del objeto en +28 de a0 (a0 = ese objeto).
Task call_member_method_24_258c00(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = g.read32(static_cast<std::uint32_t>(g.arg(0)) + 28u);
    const std::uint32_t target = g.read32(g.read32(object + 16u) + 24u);
    li(c, a0, object);
    return single_call(g, 7u, target, 0x00258C1Cu, 3u);
}

// FUN_00258C30: llama al metodo +44 de la tabla en +24 de a0, con a0 + 16.
Task call_method_44_258c30(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = static_cast<std::uint32_t>(g.arg(0));
    const std::uint32_t target = g.read32(g.read32(base + 24u) + 44u);
    c.r[v0].d[0] = c.r[a0].d[0];
    li(c, a0, base + 16u);
    return single_call(g, 7u, target, 0x00258C4Cu, 3u);
}

// FUN_00258C60: llama al metodo +112 de la tabla en +24 de a0, con a0 + 16.
Task call_method_112_258c60(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = static_cast<std::uint32_t>(g.arg(0));
    const std::uint32_t target = g.read32(g.read32(base + 24u) + 112u);
    c.r[v0].d[0] = c.r[a0].d[0];
    li(c, a0, base + 16u);
    return single_call(g, 7u, target, 0x00258C7Cu, 3u);
}

// FUN_0025B480: copia las dos palabras de a1 a +16 y +20 de a0 y llama a FUN_0025B890 con los registros como llegaron.
Task copy_pair_then_call_25b480(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = static_cast<std::uint32_t>(g.arg(0));
    const std::uint32_t src = static_cast<std::uint32_t>(g.arg(1));
    const std::uint32_t first = g.read32(src);
    const std::uint32_t second = g.read32(src + 4u);
    c.f[0] = second;
    g.write32(base + 16u, first);
    g.write32(base + 20u, second);
    return single_call(g, 7u, 0x0025B890u, 0x0025B49Cu, 3u);
}

// FUN_0036E750: llama al metodo +132 de la tabla en +24 del objeto en +8 de a0, con ese objeto + 16.
Task call_member_method_132_36e750(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = g.read32(static_cast<std::uint32_t>(g.arg(0)) + 8u);
    const std::uint32_t target = g.read32(g.read32(object + 24u) + 132u);
    li(c, v0, object);
    li(c, a0, object + 16u);
    return single_call(g, 7u, target, 0x0036E76Cu, 3u);
}

// FUN_0036E780: llama al metodo +176 de la tabla en +768 del objeto en +8 de a0 (a0 = ese objeto).
Task call_member_method_176_36e780(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = g.read32(static_cast<std::uint32_t>(g.arg(0)) + 8u);
    const std::uint32_t target = g.read32(g.read32(object + 768u) + 176u);
    li(c, a0, object);
    return single_call(g, 7u, target, 0x0036E79Cu, 3u);
}

// FUN_0037EFA0: llama a FUN_003ADBA0 con (palabra +60 del objeto en gp - 28596, -1) y devuelve 1 si el resultado es 0, si no 0.
Task result_is_zero_37efa0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = g.read32(c.r[gp].w[0] - 28596u);
    li(c, v0, object);
    li(c, a0, g.read32(object + 60u));
    li(c, a1, 0xFFFFFFFFu);
    g.cycles(6);
    const std::uint64_t result = co_await g.invoke(0x003ADBA0u, 0x0037EFB8u);
    g.cycles(5);
    co_return result == 0u ? 1u : 0u;
}

// FUN_003BF030: llama al metodo +364 de la tabla en +768 del objeto en +60 de a0 (a0 = ese objeto).
Task call_member_method_364_3bf030(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = g.read32(static_cast<std::uint32_t>(g.arg(0)) + 60u);
    const std::uint32_t target = g.read32(g.read32(object + 768u) + 364u);
    li(c, a0, object);
    return single_call(g, 7u, target, 0x003BF04Cu, 3u);
}

// FUN_003BFE60: si la palabra +68 de a0 no es 0, llama a FUN_003C0200 con a1 = 0.
Task call_3c0200_if_set_3bfe60(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t value = g.read32(static_cast<std::uint32_t>(g.arg(0)) + 68u);
    li(c, v1, value);
    g.cycles(5);
    if (value != 0u) {
        g.cycles(2);
        c.r[a1].d[0] = 0u;
        co_await g.invoke(0x003C0200u, 0x003BFE7Cu);
    }
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_00337840: pone en 0 la palabra +420 de a0, llama a FUN_003B19C0 con (palabra +424 de a0, 1) y pone en 0 la palabra +424.
Task clear_and_call_3b19c0_337840(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = static_cast<std::uint32_t>(g.arg(0));
    g.write32(base + 420u, 0u);
    li(c, a0, g.read32(base + 424u));
    li(c, a1, 1u);
    g.cycles(8);
    co_await g.invoke(0x003B19C0u, 0x00337860u);
    g.write32(base + 424u, 0u);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_0035E970: guarda en +28 de a0 la palabra en a1, llama a FUN_0035E9B0 con los registros como llegaron y pone +20 de a0 en 1.
Task store_call_set_flag_35e970(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = static_cast<std::uint32_t>(g.arg(0));
    const std::uint32_t value = g.read32(static_cast<std::uint32_t>(g.arg(1)));
    li(c, v0, value);
    g.write32(base + 28u, value);
    g.cycles(7);
    co_await g.invoke(0x0035E9B0u, 0x0035E98Cu);
    li(c, v1, 1u);
    g.write32(base + 20u, 1u);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_0035F5F0: libera la palabra +20 de a0 con FUN_0035F460 y la pone en 0.
Task destroy_field_20_35f5f0(Guest &g) { return destroy_field_then_clear(g, 20u, 0x0035F460u, 0x0035F610u); }

// FUN_0036E300: libera la palabra +40 de a0 con sprite_destruct_0014C0B0 y la pone en 0.
Task destroy_sprites_40_36e300(Guest &g) { return destroy_field_then_clear(g, 40u, 0x0014C0B0u, 0x0036E320u); }

// FUN_003AF190: libera la palabra +16 de a0 con FUN_003AFE90 y la pone en 0.
Task destroy_field_16_3af190(Guest &g) { return destroy_field_then_clear(g, 16u, 0x003AFE90u, 0x003AF1B0u); }

// FUN_003B04A0: libera la palabra +16 de a0 con sprite_destruct_0014C0B0 y la pone en 0.
Task destroy_sprites_16_3b04a0(Guest &g) { return destroy_field_then_clear(g, 16u, 0x0014C0B0u, 0x003B04C0u); }

// FUN_003BEAD0: libera la palabra en a0 con FUN_003AFE90 y la pone en 0.
Task destroy_field_0_3bead0(Guest &g) { return destroy_field_then_clear(g, 0u, 0x003AFE90u, 0x003BEAF0u); }

// FUN_003B11E0: llama a sprite_construct_0014C240 con a1 = 1, despues a color_animation_reset_00223550 con a0 + 384,
// y devuelve el a0 de entrada.
Task construct_3b11e0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    li(c, a1, 1u);
    g.cycles(6);
    co_await g.invoke(0x0014C240u, 0x003B11F8u);
    g.cycles(2);
    li(c, a0, static_cast<std::uint32_t>(self) + 384u);
    co_await g.invoke(0x00223550u, 0x003B1200u);
    g.cycles(5);
    co_return self;
}

// FUN_003BF1F0: pone en 0 el byte +76 de a0 y llama al metodo +376 de la tabla en +768 del objeto en +60 de a0.
Task clear_then_member_method_376_3bf1f0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = static_cast<std::uint32_t>(g.arg(0));
    g.write8(base + 76u, 0u);
    const std::uint32_t object = g.read32(base + 60u);
    const std::uint32_t target = g.read32(g.read32(object + 768u) + 376u);
    li(c, a0, object);
    return single_call(g, 8u, target, 0x003BF210u, 3u);
}

// FUN_0025ACB0: llama al metodo +12 de la tabla en +12 de 0x5116A0, con (0x5116A0, a0 + 60).
Task call_5116a0_method_12_25acb0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t target = g.read32(g.read32(0x005116A0u + 12u) + 12u);
    li(c, a1, static_cast<std::uint32_t>(g.arg(0)) + 60u);
    li(c, a0, 0x005116A0u);
    return single_call(g, 9u, target, 0x0025ACD4u, 3u);
}

// FUN_00261D00: apaga el bit 0 del byte +4 de a0 y llama al metodo +28 de la tabla en +28 de a0 con a1 = 1.
Task clear_bit_then_method_28_261d00(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = static_cast<std::uint32_t>(g.arg(0));
    const std::uint32_t flags = g.read8(base + 4u) & 254u;
    li(c, v0, flags);
    g.write8(base + 4u, static_cast<std::uint8_t>(flags));
    const std::uint32_t target = g.read32(g.read32(base + 28u) + 28u);
    li(c, a1, 1u);
    return single_call(g, 9u, target, 0x00261D24u, 3u);
}

// FUN_00261D30: prende el bit 0 del byte +4 de a0 y llama al metodo +28 de la tabla en +28 de a0 con a1 = 0.
Task set_bit_then_method_28_261d30(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = static_cast<std::uint32_t>(g.arg(0));
    const std::uint32_t flags = g.read8(base + 4u) | 1u;
    li(c, v0, flags);
    g.write8(base + 4u, static_cast<std::uint8_t>(flags));
    const std::uint32_t target = g.read32(g.read32(base + 28u) + 28u);
    c.r[a1].d[0] = 0u;
    return single_call(g, 9u, target, 0x00261D54u, 3u);
}

// FUN_00257990: guarda 0x4C9B10 en +324 de a0, llama a FUN_0014AD90 con (a0 + 16, 1) y devuelve el a0 de entrada.
Task construct_257990(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    li(c, v0, 0x004C9B10u);
    li(c, a1, 1u);
    g.write32(static_cast<std::uint32_t>(self) + 324u, 0x004C9B10u);
    li(c, a0, static_cast<std::uint32_t>(self) + 16u);
    g.cycles(10);
    co_await g.invoke(0x0014AD90u, 0x002579B8u);
    g.cycles(5);
    co_return self;
}

// FUN_0025EE60: llama a FUN_0025EEA0 con a0 + 2048 y despues al metodo +92 de la tabla en +608 de a0, con a0.
Task call_25eea0_then_method_92_25ee60(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    li(c, a0, base + 2048u);
    g.cycles(6);
    co_await g.invoke(0x0025EEA0u, 0x0025EE78u);
    const std::uint32_t target = g.read32(g.read32(base + 608u) + 92u);
    c.r[a0].d[0] = self;
    g.cycles(4);
    co_await g.invoke(target, 0x0025EE88u);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_0025EF00: llama a FUN_0025EF40 con a0 + 1968 y despues al metodo +84 de la tabla en +608 de a0, con a0.
Task call_25ef40_then_method_84_25ef00(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    li(c, a0, base + 1968u);
    g.cycles(6);
    co_await g.invoke(0x0025EF40u, 0x0025EF18u);
    const std::uint32_t target = g.read32(g.read32(base + 608u) + 84u);
    c.r[a0].d[0] = self;
    g.cycles(4);
    co_await g.invoke(target, 0x0025EF28u);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_00361BC0: convierte a1 a float, lo guarda en la direccion de +32 de a0 y llama al metodo +44 de la tabla en +208 de a0.
Task store_float_then_method_44_361bc0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = static_cast<std::uint32_t>(g.arg(0));
    const std::uint32_t dest = g.read32(base + 32u);
    li(c, v0, dest);
    c.f[0] = fp::cvt_s_w(c.r[a1].w[0]);
    g.write32(dest, c.f[0]);
    const std::uint32_t target = g.read32(g.read32(base + 208u) + 44u);
    return single_call(g, 10u, target, 0x00361BE8u, 3u);
}

// Comun a 003859E0 y 00385A20: llama dos veces a get_game_001363C0 y despues a sound_bank_play_001CC8C0 con
// (banco de sonidos del juego, `sound`, 127, 64).
Task play_menu_sound(Guest &g, std::uint32_t sound, std::uint32_t back1, std::uint32_t back2, std::uint32_t back3) {
    Cpu &c = *g.c;
    g.cycles(4);
    co_await g.invoke(0x001363C0u, back1);
    g.cycles(2);
    co_await g.invoke(0x001363C0u, back2);
    li(c, a0, g.read32(c.r[v0].w[0] + juego::banco_sonidos));
    li(c, a1, sound);
    li(c, a2, 127u);
    li(c, a3, 64u);
    g.cycles(5);
    co_await g.invoke(0x001CC8C0u, back3);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_003859E0: play_menu_sound con el sonido 3.
Task play_menu_sound_3_3859e0(Guest &g) { return play_menu_sound(g, 3u, 0x003859F0u, 0x003859F8u, 0x00385A0Cu); }

// FUN_00385A20: play_menu_sound con el sonido 2.
Task play_menu_sound_2_385a20(Guest &g) { return play_menu_sound(g, 2u, 0x00385A30u, 0x00385A38u, 0x00385A4Cu); }

// FUN_003AFA60: guarda a1 en +424 de a0 y llama a FUN_0014B9A0 con a1 + 672 (o 0 si a1 es 0).
Task store_then_call_14b9a0_3afa60(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = static_cast<std::uint32_t>(g.arg(0));
    g.write32(base + 424u, c.r[a1].w[0]);
    const std::uint32_t value = g.read32(base + 424u);
    li(c, a1, value);
    std::uint32_t before = 8u;
    if (value != 0u) {
        li(c, a1, value + 672u);
        before += 1u;
    }
    return single_call(g, before, 0x0014B9A0u, 0x003AFA84u, 3u);
}

// FUN_003C2BF0: llama a FUN_00257150 y despues al metodo +44 de la tabla en +8 del objeto en +188 de a0 (a0 = ese objeto).
Task call_257150_then_member_method_44_3c2bf0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = static_cast<std::uint32_t>(g.arg(0));
    g.cycles(5);
    co_await g.invoke(0x00257150u, 0x003C2C04u);
    const std::uint32_t object = g.read32(base + 188u);
    li(c, a0, object);
    const std::uint32_t target = g.read32(g.read32(object + 8u) + 44u);
    g.cycles(5);
    co_await g.invoke(target, 0x003C2C18u);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_00361E10: libera +32 de a0 con operator_delete_00100400 y +28 con destroy_new_array_00101F90 (sprite_destruct_0014C0B0),
// y pone las dos palabras en 0.
Task destroy_fields_32_28_361e10(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = static_cast<std::uint32_t>(g.arg(0));
    li(c, a0, g.read32(base + 32u));
    g.cycles(6);
    co_await g.invoke(0x00100400u, 0x00361E28u);
    g.write32(base + 32u, 0u);
    li(c, a1, 0x0014C0B0u);
    li(c, a0, g.read32(base + 28u));
    g.cycles(5);
    co_await g.invoke(0x00101F90u, 0x00361E3Cu);
    g.write32(base + 28u, 0u);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_003B1220: libera +24 de a0 con destroy_new_array_00101F90 (destructor FUN_003B1170) y +52 con
// operator_delete_array_00100380, y pone las dos palabras en 0.
Task destroy_fields_24_52_3b1220(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = static_cast<std::uint32_t>(g.arg(0));
    li(c, a0, g.read32(base + 24u));
    li(c, a1, 0x003B1170u);
    g.cycles(8);
    co_await g.invoke(0x00101F90u, 0x003B1240u);
    g.write32(base + 24u, 0u);
    li(c, a0, g.read32(base + 52u));
    g.cycles(3);
    co_await g.invoke(0x00100380u, 0x003B124Cu);
    g.write32(base + 52u, 0u);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_003BDEC0: llama al metodo +44 de la tabla en +8 del objeto en +64 de a0 (a0 = ese objeto) y despues a
// FUN_001DAFA0 con la palabra +60 de a0.
Task member_method_44_then_1dafa0_3bdec0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = static_cast<std::uint32_t>(g.arg(0));
    const std::uint32_t object = g.read32(base + 64u);
    li(c, a0, object);
    const std::uint32_t target = g.read32(g.read32(object + 8u) + 44u);
    g.cycles(9);
    co_await g.invoke(target, 0x003BDEE4u);
    g.cycles(2);
    li(c, a0, g.read32(base + 60u));
    co_await g.invoke(0x001DAFA0u, 0x003BDEECu);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// Comun a 0025EA70, 0025EAC0, 0025EB10, 0025EB60, 002611C0 y 00261560: llama a FUN_002582B0 y despues a FUN_00258270
// con a0 + `offset`, f12 = el f12 de entrada y f13 = 0.
Task call_2582b0_258270_at(Guest &g, std::uint32_t offset, std::uint32_t back1, std::uint32_t back2) {
    Cpu &c = *g.c;
    const std::uint32_t base = static_cast<std::uint32_t>(g.arg(0));
    const std::uint32_t value = c.f[12];
    c.f[13] = 0u;
    li(c, a0, base + offset);
    g.cycles(9);
    co_await g.invoke(0x002582B0u, back1);
    c.f[13] = 0u;
    li(c, a0, base + offset);
    c.f[12] = value;
    g.cycles(4);
    co_await g.invoke(0x00258270u, back2);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_0025EA70: call_2582b0_258270_at con a0 + 1888.
Task call_2582b0_258270_25ea70(Guest &g) { return call_2582b0_258270_at(g, 1888u, 0x0025EA94u, 0x0025EAA4u); }

// FUN_0025EAC0: call_2582b0_258270_at con a0 + 1808.
Task call_2582b0_258270_25eac0(Guest &g) { return call_2582b0_258270_at(g, 1808u, 0x0025EAE4u, 0x0025EAF4u); }

// FUN_0025EB10: call_2582b0_258270_at con a0 + 1728.
Task call_2582b0_258270_25eb10(Guest &g) { return call_2582b0_258270_at(g, 1728u, 0x0025EB34u, 0x0025EB44u); }

// FUN_0025EB60: call_2582b0_258270_at con a0 + 1648.
Task call_2582b0_258270_25eb60(Guest &g) { return call_2582b0_258270_at(g, 1648u, 0x0025EB84u, 0x0025EB94u); }

// FUN_002611C0: call_2582b0_258270_at con a0 + 528.
Task call_2582b0_258270_2611c0(Guest &g) { return call_2582b0_258270_at(g, 528u, 0x002611E4u, 0x002611F4u); }

// FUN_00261560: call_2582b0_258270_at con a0 + 448.
Task call_2582b0_258270_261560(Guest &g) { return call_2582b0_258270_at(g, 448u, 0x00261584u, 0x00261594u); }

// FUN_00394FB0: llama a FUN_003797A0 con a0 + 24, a FUN_00379780 con a0 + 32 y a FUN_00379760 con a0 + 36 y a0 + 56;
// devuelve a0.
Task init_fields_394fb0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    li(c, a0, base + 24u);
    g.cycles(6);
    co_await g.invoke(0x003797A0u, 0x00394FC8u);
    li(c, a0, base + 32u);
    g.cycles(2);
    co_await g.invoke(0x00379780u, 0x00394FD0u);
    li(c, a0, base + 36u);
    g.cycles(2);
    co_await g.invoke(0x00379760u, 0x00394FD8u);
    li(c, a0, base + 56u);
    g.cycles(2);
    co_await g.invoke(0x00379760u, 0x00394FE0u);
    g.cycles(5);
    co_return self;
}

// FUN_003AD350: pone +12 de a0 en 0, libera +8 con operator_delete_array_00100380 y +16 con destroy_new_array_00101F90
// (destructor FUN_002557D0), y pone las dos palabras en 0.
Task destroy_fields_8_16_3ad350(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = static_cast<std::uint32_t>(g.arg(0));
    g.write32(base + 12u, 0u);
    li(c, a0, g.read32(base + 8u));
    g.cycles(7);
    co_await g.invoke(0x00100380u, 0x003AD36Cu);
    g.write32(base + 8u, 0u);
    li(c, a1, 0x002557D0u);
    li(c, a0, g.read32(base + 16u));
    g.cycles(5);
    co_await g.invoke(0x00101F90u, 0x003AD380u);
    g.write32(base + 16u, 0u);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// Comun a 003C2C30 y 003C2B30: llama a `first` con los registros como llegaron y despues al metodo `slot` de la tabla en
// `table` del objeto `object` (a0 = ese objeto, a1 = el a1 de entrada).
Task call_then_member_method(Guest &g, std::uint32_t first, std::uint32_t back1, std::uint32_t back2, std::uint32_t object_of,
                             std::uint32_t table, std::uint32_t slot, std::uint32_t between) {
    Cpu &c = *g.c;
    const std::uint32_t base = static_cast<std::uint32_t>(g.arg(0));
    const std::uint64_t other = g.arg(1);
    g.cycles(7);
    co_await g.invoke(first, back1);
    const std::uint32_t holder = g.read32(base + 188u);
    std::uint32_t object = holder;
    if (object_of != 0u) {
        li(c, v0, holder);
        object = g.read32(holder + object_of);
    }
    li(c, a0, object);
    const std::uint32_t target = g.read32(g.read32(object + table) + slot);
    c.r[a1].d[0] = other;
    g.cycles(between);
    co_await g.invoke(target, back2);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_003C2C30: llama a FUN_002572B0 y despues al metodo +112 de la tabla en +8 del objeto en +188 de a0.
Task call_2572b0_then_member_method_112_3c2c30(Guest &g) {
    return call_then_member_method(g, 0x002572B0u, 0x003C2C4Cu, 0x003C2C60u, 0u, 8u, 112u, 5u);
}

// FUN_003C2B30: llama a FUN_00256DE0 y despues al metodo +28 de la tabla en +16 del objeto en +12 del objeto en +188 de a0.
Task call_256de0_then_member_method_28_3c2b30(Guest &g) {
    return call_then_member_method(g, 0x00256DE0u, 0x003C2B4Cu, 0x003C2B64u, 12u, 16u, 28u, 6u);
}

// Si la palabra `field` de a0 no es 0, llama al metodo `slot` de la tabla en `table` de ese objeto con (objeto, 1);
// despues pone `field` en 0, y tambien `also` si no es 0.
Task delete_virtual_member(Guest &g, std::uint32_t field, std::uint32_t table, std::uint32_t slot, std::uint32_t back,
                           std::uint32_t also) {
    Cpu &c = *g.c;
    const std::uint32_t base = static_cast<std::uint32_t>(g.arg(0));
    const std::uint32_t object = g.read32(base + field);
    li(c, a0, object);
    g.cycles(7);
    if (object != 0u) {
        const std::uint32_t target = g.read32(g.read32(object + table) + slot);
        li(c, a1, 1u);
        g.cycles(4);
        co_await g.invoke(target, back);
    }
    g.write32(base + field, 0u);
    if (also != 0u) {
        g.write32(base + also, 0u);
    }
    g.cycles(also != 0u ? 6u : 5u);
    co_return c.r[v0].d[0];
}

// FUN_0025CA60: delete_virtual_member en +48 (metodo +8 de la tabla en +60).
Task delete_member_48_25ca60(Guest &g) { return delete_virtual_member(g, 48u, 60u, 8u, 0x0025CA8Cu, 0u); }

// FUN_002B6550: delete_virtual_member en +68 (metodo +44 de la tabla en +56).
Task delete_member_68_2b6550(Guest &g) { return delete_virtual_member(g, 68u, 56u, 44u, 0x002B657Cu, 0u); }

// FUN_00369940: delete_virtual_member en +420 (metodo +8 de la tabla en +8).
Task delete_member_420_369940(Guest &g) { return delete_virtual_member(g, 420u, 8u, 8u, 0x0036996Cu, 0u); }

// FUN_0036D820: delete_virtual_member en +28 (metodo +8 de la tabla en +8).
Task delete_member_28_36d820(Guest &g) { return delete_virtual_member(g, 28u, 8u, 8u, 0x0036D84Cu, 0u); }

// FUN_00385B70: delete_virtual_member en +76 (metodo +44 de la tabla en +56).
Task delete_member_76_385b70(Guest &g) { return delete_virtual_member(g, 76u, 56u, 44u, 0x00385B9Cu, 0u); }

// FUN_00386040: delete_virtual_member en +76 (metodo +44 de la tabla en +56).
Task delete_member_76_386040(Guest &g) { return delete_virtual_member(g, 76u, 56u, 44u, 0x0038606Cu, 0u); }

// FUN_003BD700: delete_virtual_member en +60 (metodo +44 de la tabla en +56).
Task delete_member_60_3bd700(Guest &g) { return delete_virtual_member(g, 60u, 56u, 44u, 0x003BD72Cu, 0u); }

// FUN_002B6990: delete_virtual_member en +68 (metodo +8 de la tabla en +8); tambien pone +72 en 0.
Task delete_member_68_2b6990(Guest &g) { return delete_virtual_member(g, 68u, 8u, 8u, 0x002B69BCu, 72u); }

// FUN_0035ED40: delete_virtual_member en +24 (metodo +44 de la tabla en +56); tambien pone +28 en 0.
Task delete_member_24_35ed40(Guest &g) { return delete_virtual_member(g, 24u, 56u, 44u, 0x0035ED6Cu, 28u); }

// FUN_0036E7B0: delete_virtual_member en +8 (metodo +156 de la tabla en +768); tambien pone +12 en 0.
Task delete_member_8_36e7b0(Guest &g) { return delete_virtual_member(g, 8u, 768u, 156u, 0x0036E7DCu, 12u); }

// Comun a 00261240 y 00261370: llama a `first`, `second` y `third` con a0 + `offset`; en la segunda f12 = el f12 de
// entrada y f13 = 0.
Task call_three_at(Guest &g, std::uint32_t offset, std::uint32_t first, std::uint32_t second, std::uint32_t third,
                   std::uint32_t back1, std::uint32_t back2, std::uint32_t back3) {
    Cpu &c = *g.c;
    const std::uint32_t base = static_cast<std::uint32_t>(g.arg(0));
    const std::uint32_t value = c.f[12];
    li(c, a0, base + offset);
    g.cycles(8);
    co_await g.invoke(first, back1);
    c.f[13] = 0u;
    li(c, a0, base + offset);
    c.f[12] = value;
    g.cycles(4);
    co_await g.invoke(second, back2);
    li(c, a0, base + offset);
    g.cycles(2);
    co_await g.invoke(third, back3);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_00261240: call_three_at con a0 + 2048 (FUN_002612E0, FUN_002612A0, FUN_00261290).
Task call_three_261240(Guest &g) {
    return call_three_at(g, 2048u, 0x002612E0u, 0x002612A0u, 0x00261290u, 0x00261260u, 0x00261270u, 0x00261278u);
}

// FUN_00261370: call_three_at con a0 + 1968 (FUN_00261410, FUN_002613D0, FUN_002613C0).
Task call_three_261370(Guest &g) {
    return call_three_at(g, 1968u, 0x00261410u, 0x002613D0u, 0x002613C0u, 0x00261390u, 0x002613A0u, 0x002613A8u);
}

// FUN_00359430: guarda (1, 3, 0, 100, 100, 100, 1) en las palabras +0..+24 de a0 y llama a FUN_003593A0 con a1 = -1.
Task init_then_call_3593a0_359430(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = static_cast<std::uint32_t>(g.arg(0));
    li(c, v1, 1u);
    li(c, a1, 0xFFFFFFFFu);
    li(c, v0, 100u);
    g.write32(base, 1u);
    g.write32(base + 4u, 3u);
    g.write32(base + 8u, 0u);
    g.write32(base + 12u, 100u);
    g.write32(base + 16u, 100u);
    g.write32(base + 20u, 100u);
    g.write32(base + 24u, 1u);
    return single_call(g, 14u, 0x003593A0u, 0x00359468u, 3u);
}

// FUN_0035FA60: si la palabra +4 de a0 es 0 devuelve 1; si no, llama al metodo +120 de la tabla en +56 de ese objeto.
Task member_method_120_or_one_35fa60(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = g.read32(static_cast<std::uint32_t>(g.arg(0)) + 4u);
    li(c, a0, object);
    g.cycles(4);
    if (object == 0u) {
        g.cycles(2);
        li(c, v0, 1u);
    } else {
        const std::uint32_t target = g.read32(g.read32(object + 56u) + 120u);
        g.cycles(4);
        co_await g.invoke(target, 0x0035FA88u);
    }
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_00223500: si a0 no es 0 y los 16 bits bajos de a1 (con signo) son mayores que 0, llama a operator_delete_00100400
// con los registros como llegaron. Devuelve a0.
Task delete_if_flag_223500(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    g.cycles(6);
    if (self != 0u) {
        const std::int16_t flag = static_cast<std::int16_t>(c.r[a1].w[0] & 0xFFFFu);
        c.r[v0].d[0] = static_cast<std::uint64_t>(static_cast<std::int64_t>(flag));
        g.cycles(4);
        if (flag > 0) {
            g.cycles(2);
            co_await g.invoke(0x00100400u, 0x00223530u);
        }
    }
    g.cycles(5);
    co_return self;
}

// FUN_0025A0F0: guarda el halfword 2 en +104 de a0 y llama a los metodos +112 (con los registros como llegaron) y +152
// (con a0 y f12 = 0) de la tabla en +56 de a0.
Task set_state_2_then_methods_25a0f0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    li(c, v0, 2u);
    g.write16(base + 104u, 2u);
    const std::uint32_t first = g.read32(g.read32(base + 56u) + 112u);
    g.cycles(9);
    co_await g.invoke(first, 0x0025A114u);
    const std::uint32_t second = g.read32(g.read32(base + 56u) + 152u);
    c.f[12] = 0u;
    c.r[a0].d[0] = self;
    g.cycles(5);
    co_await g.invoke(second, 0x0025A128u);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// Comun a 003601A0 y 00361D40: llama al metodo `slot` de la tabla en +8 del objeto en `field` de a0 (a0 = ese objeto)
// y despues al metodo `slot` de la tabla en +392 de ese objeto, con el objeto + 384.
Task member_and_part_method(Guest &g, std::uint32_t field, std::uint32_t slot, std::uint32_t back1, std::uint32_t back2) {
    Cpu &c = *g.c;
    const std::uint32_t base = static_cast<std::uint32_t>(g.arg(0));
    const std::uint32_t object = g.read32(base + field);
    li(c, a0, object);
    const std::uint32_t first = g.read32(g.read32(object + 8u) + slot);
    g.cycles(9);
    co_await g.invoke(first, back1);
    const std::uint32_t again = g.read32(base + field);
    li(c, v0, again);
    const std::uint32_t second = g.read32(g.read32(again + 392u) + slot);
    li(c, a0, again + 384u);
    g.cycles(5);
    co_await g.invoke(second, back2);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_003601A0: member_and_part_method con el objeto en +224 y el metodo +40.
Task member_and_part_method_40_3601a0(Guest &g) { return member_and_part_method(g, 224u, 40u, 0x003601C4u, 0x003601D8u); }

// FUN_00361D40: member_and_part_method con el objeto en +28 y el metodo +44.
Task member_and_part_method_44_361d40(Guest &g) { return member_and_part_method(g, 28u, 44u, 0x00361D64u, 0x00361D78u); }

// FUN_0036D7D0: llama al metodo +176 de la tabla en +768 del objeto en +8 de a0 y al metodo +44 de la tabla en +8 del
// objeto en +28 de a0 (a0 = cada objeto).
Task two_member_methods_36d7d0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = static_cast<std::uint32_t>(g.arg(0));
    const std::uint32_t first_object = g.read32(base + 8u);
    li(c, a0, first_object);
    const std::uint32_t first = g.read32(g.read32(first_object + 768u) + 176u);
    g.cycles(9);
    co_await g.invoke(first, 0x0036D7F4u);
    const std::uint32_t second_object = g.read32(base + 28u);
    li(c, a0, second_object);
    const std::uint32_t second = g.read32(g.read32(second_object + 8u) + 44u);
    g.cycles(5);
    co_await g.invoke(second, 0x0036D808u);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_003AE690: llama a FUN_00137920 con los registros como llegaron y despues a FUN_001373A0 con (su resultado, la
// palabra en a0 o 0 si a0 es 0).
Task call_137920_then_1373a0_3ae690(Guest &g) {
    Cpu &c = *g.c;
    std::uint64_t value = g.arg(0);
    g.cycles(5);
    if (value != 0u) {
        value = word(g.read32(static_cast<std::uint32_t>(value)));
        g.cycles(1);
    }
    g.cycles(2);
    const std::uint64_t result = co_await g.invoke(0x00137920u, 0x003AE6B0u);
    c.r[a1].d[0] = value;
    c.r[a0].d[0] = result;
    g.cycles(3);
    co_await g.invoke(0x001373A0u, 0x003AE6BCu);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_00261B70: llama a FUN_00258240 con los registros como llegaron, a FUN_00258230 con f12 = 0, a FUN_00258220 con
// f12 = el f14 de entrada y a FUN_002581D0 con a1 = 1, las tres ultimas con a0.
Task call_258240_chain_261b70(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t value = c.f[14];
    g.cycles(7);
    co_await g.invoke(0x00258240u, 0x00261B8Cu);
    c.f[12] = 0u;
    c.r[a0].d[0] = self;
    g.cycles(3);
    co_await g.invoke(0x00258230u, 0x00261B98u);
    c.f[12] = value;
    c.r[a0].d[0] = self;
    g.cycles(3);
    co_await g.invoke(0x00258220u, 0x00261BA4u);
    c.r[a0].d[0] = self;
    li(c, a1, 1u);
    g.cycles(3);
    co_await g.invoke(0x002581D0u, 0x00261BB0u);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_003BD480: en el objeto apuntado por gp - 28456 guarda 1 en +68, la palabra de gp - 28460 en +72, 0 en el byte +65
// y el byte carga_en_curso del juego (get_game_001363C0) en el byte +64; despues pone carga_en_curso en 0.
Task copy_loading_flag_3bd480(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t gpw = c.r[gp].w[0];
    li(c, v1, 1u);
    g.write32(g.read32(gpw - 28456u) + 68u, 1u);
    c.f[0] = g.read32(gpw - 28460u);
    g.write32(g.read32(gpw - 28456u) + 72u, c.f[0]);
    const std::uint32_t object = g.read32(gpw - 28456u);
    li(c, v0, object);
    g.write8(object + 65u, 0u);
    g.cycles(11);
    const std::uint64_t game = co_await g.invoke(0x001363C0u, 0x003BD4ACu);
    const std::uint32_t loading = g.read8(static_cast<std::uint32_t>(game) + juego::carga_en_curso);
    c.r[v1].d[0] = loading;
    const std::uint32_t again = g.read32(gpw - 28456u);
    li(c, v0, again);
    g.write8(again + 64u, loading);
    g.cycles(4);
    const std::uint64_t game2 = co_await g.invoke(0x001363C0u, 0x003BD4BCu);
    g.write8(static_cast<std::uint32_t>(game2) + juego::carga_en_curso, 0u);
    g.cycles(4);
    co_return game2;
}

// FUN_0035FBF0: llama a FUN_00361500 y guarda en +32 del objeto en +224 de a0 la palabra +8 de a0 menos la palabra
// +164 de ese objeto dividida por 2.0f.
Task store_half_difference_35fbf0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = static_cast<std::uint32_t>(g.arg(0));
    g.cycles(5);
    co_await g.invoke(0x00361500u, 0x0035FC04u);
    const std::uint32_t object = g.read32(base + 224u);
    li(c, a0, object);
    li(c, v1, 0x40000000u);
    c.f[0] = 0x40000000u;
    const std::uint32_t minuend = g.read32(base + 8u);
    const std::uint32_t value = g.read32(object + 164u);
    c.f[0] = fp::ee::div(c.fcr31, value, c.f[0]);
    c.f[0] = fp::ee::sub(c.fcr31, minuend, c.f[0]);
    g.write32(object + 32u, c.f[0]);
    g.cycles(12);
    co_return c.r[v0].d[0];
}

// Comun a 0025EBB0, 0025EEA0 y 0025EF40 (empiezan en `start`): guarda f12 en +16 y 0 en +20 de a0; llama a FUN_00258240
// con f13 = 0, a FUN_00258230 y FUN_00258220 con f12 = 0 y a FUN_002581D0 con a1 = 1, todas con a0. Con `load_f0`
// termina con f0 = la palabra +16 de a0.
Task reset_then_call_258240_chain(Guest &g, std::uint32_t start, bool load_f0) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    c.f[13] = 0u;
    g.write32(base + 16u, c.f[12]);
    g.write32(base + 20u, 0u);
    g.cycles(8);
    co_await g.invoke(0x00258240u, start + 0x20u);
    c.f[12] = 0u;
    c.r[a0].d[0] = self;
    g.cycles(3);
    co_await g.invoke(0x00258230u, start + 0x2Cu);
    c.f[12] = 0u;
    c.r[a0].d[0] = self;
    g.cycles(3);
    co_await g.invoke(0x00258220u, start + 0x38u);
    c.r[a0].d[0] = self;
    li(c, a1, 1u);
    g.cycles(3);
    co_await g.invoke(0x002581D0u, start + 0x44u);
    if (load_f0) {
        c.f[0] = g.read32(base + 16u);
    }
    g.cycles(load_f0 ? 5 : 4);
    co_return c.r[v0].d[0];
}

// FUN_0025EBB0: reset_then_call_258240_chain sin f0.
Task reset_then_call_258240_chain_25ebb0(Guest &g) { return reset_then_call_258240_chain(g, 0x0025EBB0u, false); }

// FUN_0025EEA0: reset_then_call_258240_chain; devuelve en f0 la palabra +16 de a0.
Task reset_then_call_258240_chain_25eea0(Guest &g) { return reset_then_call_258240_chain(g, 0x0025EEA0u, true); }

// FUN_0025EF40: reset_then_call_258240_chain; devuelve en f0 la palabra +16 de a0.
Task reset_then_call_258240_chain_25ef40(Guest &g) { return reset_then_call_258240_chain(g, 0x0025EF40u, true); }

// Comun a 00261160, 002612F0, 00261420 y 00261500 (empiezan en `start`): con a0 + `offset`, llama a FUN_00258240 con
// f13 = 0, a FUN_00258230 con f12 = 0, a FUN_00258220 con f12 = el f13 de entrada y a FUN_002581D0 con a1 = 1.
Task call_258240_chain_at(Guest &g, std::uint32_t start, std::uint32_t offset) {
    Cpu &c = *g.c;
    const std::uint32_t part = static_cast<std::uint32_t>(g.arg(0)) + offset;
    const std::uint32_t value = c.f[13];
    c.f[13] = 0u;
    li(c, a0, part);
    g.cycles(9);
    co_await g.invoke(0x00258240u, start + 0x24u);
    c.f[12] = 0u;
    li(c, a0, part);
    g.cycles(3);
    co_await g.invoke(0x00258230u, start + 0x30u);
    c.f[12] = value;
    li(c, a0, part);
    g.cycles(3);
    co_await g.invoke(0x00258220u, start + 0x3Cu);
    li(c, a0, part);
    li(c, a1, 1u);
    g.cycles(3);
    co_await g.invoke(0x002581D0u, start + 0x48u);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_00261160: call_258240_chain_at con a0 + 528.
Task call_258240_chain_528_261160(Guest &g) { return call_258240_chain_at(g, 0x00261160u, 528u); }

// FUN_002612F0: call_258240_chain_at con a0 + 2048.
Task call_258240_chain_2048_2612f0(Guest &g) { return call_258240_chain_at(g, 0x002612F0u, 2048u); }

// FUN_00261420: call_258240_chain_at con a0 + 1968.
Task call_258240_chain_1968_261420(Guest &g) { return call_258240_chain_at(g, 0x00261420u, 1968u); }

// FUN_00261500: call_258240_chain_at con a0 + 448.
Task call_258240_chain_448_261500(Guest &g) { return call_258240_chain_at(g, 0x00261500u, 448u); }

// Comun a 0025A0A0, 0025C640 y 0025C690 (empiezan en `start`): si la media palabra +104 de a0 no es 4, la pone en 4 y
// llama al metodo +152 de la tabla en +56 de a0 con f12 = 1.0.
Task set_104_to_4_then_method_152(Guest &g, std::uint32_t start) {
    Cpu &c = *g.c;
    const std::uint32_t self = static_cast<std::uint32_t>(g.arg(0));
    li(c, v1, 4u);
    const std::uint32_t current = g.read16(self + 104u);
    li(c, a1, current);
    g.cycles(6);
    if (current != 4u) {
        g.write16(self + 104u, 4u);
        li(c, v0, 0x3F800000u);
        const std::uint32_t target = g.read32(g.read32(self + 56u) + 152u);
        c.f[12] = 0x3F800000u;
        g.cycles(7);
        co_await g.invoke(target, start + 0x3Cu);
        g.cycles(2);
        co_await g.loop(start + 0x18u);
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_0025A0A0: set_104_to_4_then_method_152.
Task set_104_to_4_then_method_152_25a0a0(Guest &g) { return set_104_to_4_then_method_152(g, 0x0025A0A0u); }

// FUN_0025C640: set_104_to_4_then_method_152.
Task set_104_to_4_then_method_152_25c640(Guest &g) { return set_104_to_4_then_method_152(g, 0x0025C640u); }

// FUN_0025C690: set_104_to_4_then_method_152.
Task set_104_to_4_then_method_152_25c690(Guest &g) { return set_104_to_4_then_method_152(g, 0x0025C690u); }

// FUN_002B7520: si a1 no es 0, llama a FUN_00321C40 con a0 = la primera palabra del objeto en +132 de a0 y a2 = la
// palabra +16 de ese a0 (a1 como llego); guarda a0 en +128 de a1 y llama a FUN_003189D0 con a0.
Task link_then_call_3189d0_2b7520(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t other = static_cast<std::uint32_t>(g.arg(1));
    g.cycles(7);
    if (g.arg(1) != 0ull) {
        const std::uint32_t holder = g.read32(static_cast<std::uint32_t>(self) + 132u);
        li(c, v0, holder);
        const std::uint32_t first = g.read32(holder);
        li(c, a0, first);
        li(c, a2, g.read32(first + 16u));
        g.cycles(4);
        co_await g.invoke(0x00321C40u, 0x002B754Cu);
        c.r[a0].d[0] = self;
        g.write32(other + 128u, static_cast<std::uint32_t>(self));
        g.cycles(3);
        co_await g.invoke(0x003189D0u, 0x002B7558u);
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_0035D3E0: pone en 0 las palabras +12 a +32 y el byte +36 de a0, llama a FUN_00223550 con a0 + 48 y pone en 0 el
// byte +80 de a0 + 48. Devuelve a0.
Task clear_then_call_223550_35d3e0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    for (std::uint32_t offset = 12u; offset <= 32u; offset += 4u) {
        g.write32(base + offset, 0u);
    }
    g.write8(base + 36u, 0u);
    g.cycles(15);
    co_await g.invoke(0x00223550u, 0x0035D41Cu, base + 48u);
    g.write8(base + 48u + 80u, 0u);
    c.r[v0].d[0] = self;
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_003602B0: llama a FUN_00100400 con la palabra +32 de a0 y a FUN_00101F90(palabra, 0x0014C0B0) con +28 y +224;
// pone en 0 cada palabra despues de su llamada.
Task destroy_fields_32_28_224_3602b0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = static_cast<std::uint32_t>(g.arg(0));
    g.cycles(6);
    co_await g.invoke(0x00100400u, 0x003602C8u, g.read32(self + 32u));
    g.write32(self + 32u, 0u);
    g.cycles(5);
    co_await g.invoke(0x00101F90u, 0x003602DCu, g.read32(self + 28u), 0x0014C0B0u);
    g.write32(self + 28u, 0u);
    g.cycles(5);
    co_await g.invoke(0x00101F90u, 0x003602F0u, g.read32(self + 224u), 0x0014C0B0u);
    g.write32(self + 224u, 0u);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// save_data_init_00393A50: guarda 0x47584D43 en +0, 0xEEEEEEEE en +8 y 0xFFFFFFFF en +12 de a0; llama a FUN_00394F50
// con a0 + 16 y a FUN_003939E0 con a0. Devuelve a0.
Task save_data_init_00393A50(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    g.write32(base, 0x47584D43u);
    li(c, v1, 0xEEEEEEEEu);
    g.write32(base + 8u, 0xEEEEEEEEu);
    li(c, v0, 0xFFFFFFFFu);
    g.write32(base + 12u, 0xFFFFFFFFu);
    li(c, a1, 0x47584D43u);
    g.cycles(14);
    co_await g.invoke(0x00394F50u, 0x00393A88u, base + 16u);
    c.r[a0].d[0] = self;
    g.cycles(2);
    co_await g.invoke(0x003939E0u, 0x00393A90u);
    c.r[v0].d[0] = self;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_003AF140: llama a FUN_003AF4E0 con a0 = la palabra +16 de a0 + 464 * la palabra +56, a1 = a2 = 3, a3 = la palabra
// +56, f12 = 0.75, f13 = 0 y f14 = la palabra +64.
Task call_3af4e0_with_entry_3af140(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = static_cast<std::uint32_t>(g.arg(0));
    li(c, v0, 0x3F400000u);
    const std::uint32_t index = g.read32(self + 56u);
    li(c, a3, index);
    c.f[12] = 0x3F400000u;
    c.f[14] = g.read32(self + 64u);
    const std::uint32_t table = g.read32(self + 16u);
    li(c, v1, table);
    c.f[13] = 0u;
    li(c, a1, 3u);
    li(c, a2, 3u);
    li(c, v0, index * 464u);
    li(c, a0, table + index * 464u);
    g.cycles(17);
    co_await g.invoke(0x003AF4E0u, 0x003AF184u);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_003BD7A0: construct_with_tables con la tabla 0x004D0F90 (sin +64).
Task construct_3bd7a0(Guest &g) { return construct_with_tables(g, 0x003BD7B8u, 0x004D0F90u, false); }

// zodiac_holiday_construct_0037CC70: construct_with_tables con la tabla 0x004CF0B0.
Task zodiac_holiday_construct_0037CC70(Guest &g) { return construct_with_tables(g, 0x0037CC88u, 0x004CF0B0u, true); }

// FUN_00256EE0: guarda el byte a1 en +56 de a0 y llama al metodo +28 de la tabla en +16 del objeto en +92 de a0 y
// despues al del objeto en +476, las dos veces con a1.
Task store_byte_then_two_methods_28_256ee0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = static_cast<std::uint32_t>(g.arg(0));
    const std::uint64_t value = g.arg(1);
    g.write8(self + 56u, static_cast<std::uint32_t>(value));
    const std::uint32_t first = g.read32(self + 92u);
    li(c, a0, first);
    g.cycles(12);
    co_await g.invoke(g.read32(g.read32(first + 16u) + 28u), 0x00256F10u);
    const std::uint32_t second = g.read32(self + 476u);
    li(c, a0, second);
    c.r[a1].d[0] = value;
    g.cycles(5);
    co_await g.invoke(g.read32(g.read32(second + 16u) + 28u), 0x00256F24u);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_0025ADD0: guarda f12 en +32 de a0; si la palabra +864 de a0 no es 0, llama a FUN_0015F010 con ese objeto + 192 y
// despues al metodo +36 de la tabla en +8 de ese objeto.
Task store_float_then_member_864_25add0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = static_cast<std::uint32_t>(g.arg(0));
    g.write32(self + 32u, c.f[12]);
    const std::uint32_t member = g.read32(self + 864u);
    li(c, v1, member);
    g.cycles(7);
    if (member != 0u) {
        g.cycles(2);
        co_await g.invoke(0x0015F010u, 0x0025ADF4u, member + 192u);
        const std::uint32_t object = g.read32(self + 864u);
        li(c, a0, object);
        g.cycles(5);
        co_await g.invoke(g.read32(g.read32(object + 8u) + 36u), 0x0025AE08u);
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_002B6500: pide 76 bytes con FUN_00100590 y, si no es 0, llama a FUN_00357E00 con ellos; guarda el puntero en +68 de
// a0 y llama a FUN_00357DF0(ese puntero, 1).
Task create_member_68_2b6500(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = static_cast<std::uint32_t>(g.arg(0));
    g.cycles(7);
    co_await g.invoke(0x00100590u, 0x002B651Cu, 76u);
    const std::uint64_t object = c.r[v0].d[0];
    g.cycles(2);
    if (object != 0ull) {
        c.r[a0].d[0] = object;
        g.cycles(2);
        co_await g.invoke(0x00357E00u, 0x002B652Cu);
    }
    g.write32(self + 68u, static_cast<std::uint32_t>(object));
    g.cycles(4);
    co_await g.invoke(0x00357DF0u, 0x002B653Cu, g.read32(self + 68u), 1u);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_00369810: llama al metodo +196 de la tabla en +8 del objeto en +420 de a0; si devuelve distinto de 0, llama a
// FUN_0036C640 con a0. Devuelve 1 si la ultima llamada devolvio distinto de 0, si no 0.
Task member_method_196_then_36c640_369810(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t member = g.read32(static_cast<std::uint32_t>(self) + 420u);
    li(c, a0, member);
    g.cycles(9);
    co_await g.invoke(g.read32(g.read32(member + 8u) + 196u), 0x00369834u);
    c.r[v0].d[0] = c.r[v0].d[0] != 0ull ? 1ull : 0ull;
    g.cycles(3);
    if (c.r[v0].d[0] != 0ull) {
        c.r[a0].d[0] = self;
        g.cycles(2);
        co_await g.invoke(0x0036C640u, 0x00369848u);
        c.r[v0].d[0] = c.r[v0].d[0] != 0ull ? 1ull : 0ull;
        g.cycles(1);
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_003BDF60: si la palabra +60 de a0 no es 0, llama a FUN_001DAF30 con ella; si el byte bajo del resultado es 0, llama
// a FUN_001DAED0 con ella y f12 = la palabra en 0x00511710.
Task call_1daed0_if_1daf30_zero_3bdf60(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = static_cast<std::uint32_t>(g.arg(0));
    const std::uint32_t member = g.read32(self + 60u);
    li(c, a0, member);
    g.cycles(7);
    if (member != 0u) {
        g.cycles(2);
        co_await g.invoke(0x001DAF30u, 0x003BDF84u);
        c.r[v1].d[0] = c.r[v0].d[0] & 255ull;
        g.cycles(3);
        if (c.r[v1].d[0] == 0ull) {
            li(c, v0, 0x00510000u);
            c.f[12] = g.read32(0x00511710u);
            g.cycles(4);
            co_await g.invoke(0x001DAED0u, 0x003BDFA0u, g.read32(self + 60u));
        }
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_003BF6D0: llama a FUN_003BF460 con t0 = sp + 16, donde quedan las palabras de 0x00479150 y 0x00479154, f12 y 1.0;
// t1 = 0 y t2 = el t0 de entrada (los demas registros como llegaron).
Task call_3bf460_with_stack_vector_3bf6d0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t stack = c.r[sp].w[0];
    c.r[t2].d[0] = c.r[t0].d[0];
    const std::uint32_t first = g.read32(0x00479150u);
    li(c, t0, stack + 16u);
    g.write32(stack + 24u, c.f[12]);
    c.r[t1].d[0] = 0ull;
    c.f[0] = g.read32(0x00479154u);
    g.write32(stack + 16u, first);
    li(c, v0, 0x3F800000u);
    g.write32(stack + 28u, 0x3F800000u);
    g.write32(stack + 20u, c.f[0]);
    g.cycles(15);
    co_await g.invoke(0x003BF460u, 0x003BF70Cu);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_00222B60: store_table_then_delete con 0x004C36B0 en +4.
Task store_table_then_delete_222b60(Guest &g) { return store_table_then_delete(g, 4u, 0x004C36B0u, 0x00222B98u, false); }

// FUN_0025AA60: store_table_then_delete con 0x004C99A0 en +36.
Task store_table_then_delete_25aa60(Guest &g) { return store_table_then_delete(g, 36u, 0x004C99A0u, 0x0025AA98u, false); }

// FUN_0025E300: result_13ee30_is_3_or_0 con a0 = la palabra +2140 de a0.
Task result_13ee30_is_3_or_0_25e300(Guest &g) {
    Cpu &c = *g.c;
    li(c, a0, g.read32(static_cast<std::uint32_t>(g.arg(0)) + 2140u));
    return result_13ee30_is_3_or_0(g, 0x0025E318u, 6);
}

// Comun a 002B6360, 003BE2D0 y 003BF7F0: llama a task_construct_00136ED0(a0, 1536) volviendo a `back`; guarda `table` en +56,
// `table` + 8 en +20, `table` + 20 en +36 y 0 en las palabras de +60 a `last` (con `byte_76` tambien 0 en el byte +76).
// Devuelve a0; v1 queda en `table` + 20.
Task construct_clearing_words(Guest &g, std::uint32_t back, std::uint32_t table, std::uint32_t last, bool byte_76) {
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
    int count = 0;
    for (std::uint32_t offset = 60u; offset <= last; offset += 4u, ++count) g.write32(base + offset, 0u);
    if (byte_76) g.write8(base + 76u, 0u);
    c.r[v0].d[0] = self;
    g.cycles(14 + count + (byte_76 ? 1 : 0));
    co_return c.r[v0].d[0];
}

// logos_screen_construct_002B6360: construct_clearing_words con la tabla 0x004CBA00 y ceros de +60 a +72.
Task logos_screen_construct_002B6360(Guest &g) { return construct_clearing_words(g, 0x002B6378u, 0x004CBA00u, 72u, false); }

// FUN_003BE2D0: construct_clearing_words con la tabla 0x004D1030 y ceros de +60 a +68.
Task construct_3be2d0(Guest &g) { return construct_clearing_words(g, 0x003BE2E8u, 0x004D1030u, 68u, false); }

// FUN_003BF7F0: construct_clearing_words con la tabla 0x004D1080, ceros de +60 a +72 y 0 en el byte +76.
Task construct_3bf7f0(Guest &g) { return construct_clearing_words(g, 0x003BF808u, 0x004D1080u, 72u, true); }

// FUN_003C30C0: llama a FUN_00258030(a0); guarda 0x4D1120 en +56, 0x4D1128 en +20, 0x4D1134 en +36, 0x4D1170 en +72, 0 en
// +188 y +192 y 0 en la media palabra +196 (todo de a0). Devuelve a0; v1 queda en 0x4D1170.
Task construct_3c30c0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    g.cycles(5);
    co_await g.invoke(0x00258030u, 0x003C30D4u);
    g.write32(base + 56u, 0x004D1120u);
    g.write32(base + 20u, 0x004D1128u);
    g.write32(base + 36u, 0x004D1134u);
    g.write32(base + 72u, 0x004D1170u);
    li(c, v1, 0x004D1170u);
    g.write32(base + 188u, 0u);
    g.write32(base + 192u, 0u);
    g.write16(base + 196u, 0u);
    c.r[v0].d[0] = self;
    g.cycles(20);
    co_return c.r[v0].d[0];
}

// FUN_003BDE70: con p = la palabra +12 de la palabra +64 de a0, llama al metodo +24 de la tabla en +16 de p con p; si devuelve
// distinto de 0 llama a FUN_001DAF30 con la palabra +60 de a0. Devuelve 1 si la ultima llamada devolvio distinto de 0, si no 0.
Task method_24_then_1daf30_3bde70(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = static_cast<std::uint32_t>(g.arg(0));
    const std::uint32_t outer = g.read32(base + 64u);
    li(c, v0, outer);
    const std::uint32_t part = g.read32(outer + 12u);
    li(c, a0, part);
    const std::uint32_t method = g.read32(g.read32(part + 16u) + 24u);
    g.cycles(10);
    std::uint64_t result = co_await g.invoke(method, 0x003BDE98u);
    c.r[v0].d[0] = result != 0u ? 1u : 0u;
    g.cycles(3);
    if (result != 0u) {
        g.cycles(2);
        li(c, a0, g.read32(base + 60u));
        result = co_await g.invoke(0x001DAF30u, 0x003BDEACu);
        c.r[v0].d[0] = result != 0u ? 1u : 0u;
        g.cycles(1);
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_003C2A00: llama al metodo +104 de la tabla en +56 de a0 con a0; si la media palabra +104 de a0 no es 4 y el byte +176
// de a0 no es 0, llama a FUN_0025A0A0(a0).
Task method_104_then_25a0a0_3c2a00(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    const std::uint32_t method = g.read32(g.read32(base + 56u) + 104u);
    g.cycles(7);
    co_await g.invoke(method, 0x003C2A1Cu);
    const std::uint64_t half = g.read16(base + 104u);
    c.r[a0].d[0] = half;
    li(c, v1, 4u);
    g.cycles(4);
    if (half != 4u) {
        const std::uint64_t flag = g.read8(base + 176u);
        c.r[v1].d[0] = flag;
        g.cycles(3);
        if (flag != 0u) {
            g.cycles(2);
            co_await g.invoke(0x0025A0A0u, 0x003C2A40u, self);
        }
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_00258660: si la palabra +56 de a0 no es 0, llama al metodo +44 de la tabla en +8 de esa palabra con ella; despues, con
// p = a0 + 64, llama al metodo +16 de la tabla en la palabra p + 53812 con p.
Task two_member_methods_258660(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = static_cast<std::uint32_t>(g.arg(0));
    const std::uint32_t member = g.read32(base + 56u);
    li(c, a0, member);
    g.cycles(7);
    if (member != 0u) {
        const std::uint32_t method = g.read32(g.read32(member + 8u) + 44u);
        g.cycles(4);
        co_await g.invoke(method, 0x0025868Cu);
    }
    const std::uint32_t part = base + 64u;
    li(c, a0, part);
    li(c, v0, part + 0x00010000u);
    const std::uint32_t method = g.read32(g.read32(part + 0x00010000u - 11724u) + 16u);
    g.cycles(7);
    co_await g.invoke(method, 0x002586A8u);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_00337F60: con a0 distinto de 0 llama a FUN_00337B40 y, si los 16 bits bajos de a1 (con signo) son mayores que 0, a
// operator_delete_00100400(a0). Devuelve a0.
Task call_337b40_then_delete_337f60(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    g.cycles(7);
    if (self != 0u) {
        g.cycles(2);
        co_await g.invoke(0x00337B40u, 0x00337F84u);
        const std::int64_t low = static_cast<std::int16_t>(flags & 0xFFFFu);
        c.r[v0].sd[0] = low;
        g.cycles(4);
        if (low > 0) {
            g.cycles(2);
            co_await g.invoke(0x00100400u, 0x00337F9Cu, self);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_003847D0: si la palabra +100 de a0 no es 0, llama a FUN_003BEAD0 y a operator_delete_00100400 con ella; guarda 0 en +100,
// llama a destroy_new_array_00101F90 con la palabra +96 de a0 y 0x384390, y guarda 0 en +96.
Task release_members_100_96_3847d0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = static_cast<std::uint32_t>(g.arg(0));
    const std::uint32_t member = g.read32(base + 100u);
    g.cycles(7);
    if (member != 0u) {
        g.cycles(2);
        co_await g.invoke(0x003BEAD0u, 0x003847F4u, member);
        g.cycles(2);
        co_await g.invoke(0x00100400u, 0x003847FCu, member);
    }
    g.write32(base + 100u, 0u);
    li(c, a1, 0x00384390u);
    li(c, a0, g.read32(base + 96u));
    g.cycles(5);
    co_await g.invoke(0x00101F90u, 0x00384810u);
    g.write32(base + 96u, 0u);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_00394F50: llama a FUN_00359480(a0), FUN_00395000(a0 + 108) y FUN_00394FB0(a0 + 676); guarda 0 en los bytes +813 a +820
// de a0 y llama a FUN_00394EE0(a0). Devuelve a0.
Task init_parts_394f50(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    g.cycles(5);
    co_await g.invoke(0x00359480u, 0x00394F64u);
    g.cycles(2);
    co_await g.invoke(0x00395000u, 0x00394F6Cu, base + 108u);
    g.cycles(2);
    co_await g.invoke(0x00394FB0u, 0x00394F74u, base + 676u);
    for (std::uint32_t offset = 813u; offset <= 820u; ++offset) g.write8(base + offset, 0u);
    g.cycles(10);
    co_await g.invoke(0x00394EE0u, 0x00394F9Cu, self);
    c.r[v0].d[0] = self;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_003ADB20: con i = los 16 bits bajos de a1 y p = la palabra de la entrada i de la tabla en +0 de a0, llama al metodo +24
// de la tabla en +16 de p con p; despues llama a FUN_003ADA60(a0, a1).
Task entry_method_24_then_3ada60_3adb20(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t index = g.arg(1);
    c.r[v1].d[0] = (index & 0xFFFFu) << 2;
    const std::uint32_t slot = g.read32(static_cast<std::uint32_t>(self)) + c.r[v1].w[0];
    const std::uint32_t entry = g.read32(slot);
    li(c, v0, entry);
    const std::uint32_t part = g.read32(entry);
    li(c, a0, part);
    const std::uint32_t method = g.read32(g.read32(part + 16u) + 24u);
    g.cycles(16);
    co_await g.invoke(method, 0x003ADB60u);
    c.r[a0].d[0] = self;
    c.r[a1].d[0] = index;
    g.cycles(3);
    co_await g.invoke(0x003ADA60u, 0x003ADB6Cu);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_003AFA90: guarda f12 en +432 y 1 en el byte +429 de a0; si a1 no es 0 y f12 no es igual a 0, con p = la palabra +12 de
// a0 llama al metodo +28 de la tabla en +16 de p con (p, 1).
Task store_f12_then_method_28_3afa90(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = static_cast<std::uint32_t>(g.arg(0));
    li(c, v1, 1u);
    g.write32(base + 432u, c.f[12]);
    g.write8(base + 429u, 1u);
    g.cycles(6);
    if (g.arg(1) != 0u) {
        c.f[0] = 0u;
        fpu_compare(c, fp::key(c.f[0]) == fp::key(c.f[12]));
        g.cycles(5);
        if ((c.fcr31 & kFpuCondition) == 0) {
            const std::uint32_t part = g.read32(base + 12u);
            li(c, a0, part);
            const std::uint32_t method = g.read32(g.read32(part + 16u) + 28u);
            li(c, a1, 1u);
            g.cycles(5);
            co_await g.invoke(method, 0x003AFAD0u);
        }
    }
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_003BD740: guarda a1 en +60 de a0; llama a FUN_00137920(a0) y a call_137400_then_method_72_1373a0(resultado, a0); guarda
// a0 en +64 de la palabra +60 de a0; llama al metodo +80 de la tabla en +56 de esa palabra con ella y despues a
// task_add_child_00137320(a0, palabra +60 de a0).
Task link_member_60_3bd740(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    g.write32(base + 60u, c.r[a1].w[0]);
    g.cycles(6);
    const std::uint64_t made = co_await g.invoke(0x00137920u, 0x003BD758u);
    c.r[a0].d[0] = made;
    c.r[a1].d[0] = self;
    g.cycles(3);
    co_await g.invoke(0x001373A0u, 0x003BD764u);
    const std::uint32_t member = g.read32(base + 60u);
    li(c, v0, member);
    g.write32(member + 64u, base);
    const std::uint32_t again = g.read32(base + 60u);
    li(c, a0, again);
    const std::uint32_t method = g.read32(g.read32(again + 56u) + 80u);
    g.cycles(7);
    co_await g.invoke(method, 0x003BD780u);
    li(c, a1, g.read32(base + 60u));
    c.r[a0].d[0] = self;
    g.cycles(3);
    co_await g.invoke(0x00137320u, 0x003BD78Cu);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_002B74D0: si la palabra +132 de a0 no es 0 y FUN_00321AA0 con la palabra +0 de ella devuelve distinto de 0, guarda 0 en
// +128 de a1 y devuelve 1; si no devuelve 0.
Task check_321aa0_then_clear_128_2b74d0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t other = static_cast<std::uint32_t>(g.arg(1));
    const std::uint32_t member = g.read32(static_cast<std::uint32_t>(g.arg(0)) + 132u);
    li(c, v0, member);
    g.cycles(6);
    if (member != 0u) {
        g.cycles(2);
        li(c, a0, g.read32(member));
        const std::uint64_t result = co_await g.invoke(0x00321AA0u, 0x002B74F0u);
        g.cycles(2);
        if (result != 0u) {
            g.write32(other + 128u, 0u);
            li(c, v0, 1u);
            g.cycles(7);
            co_return c.r[v0].d[0];
        }
    }
    c.r[v0].d[0] = 0u;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_0037D560: p = operator_new_00100590(88); si no es 0 llama a FUN_003BDDE0(p); guarda p en +88 de a0 y llama a
// FUN_003BDD60 con (palabra +88 de a0, 0, -1) y f12 = 0.5.
Task create_member_88_37d560(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = static_cast<std::uint32_t>(g.arg(0));
    g.cycles(7);
    const std::uint64_t made = co_await g.invoke(0x00100590u, 0x0037D57Cu, 88u);
    g.cycles(2);
    if (made != 0u) {
        g.cycles(2);
        co_await g.invoke(0x003BDDE0u, 0x0037D58Cu, made);
    }
    g.write32(base + 88u, static_cast<std::uint32_t>(made));
    li(c, v0, 0x3F000000u);
    c.f[12] = 0x3F000000u;
    li(c, a0, g.read32(base + 88u));
    c.r[a1].d[0] = 0u;
    li(c, a2, 0xFFFFFFFFu);
    g.cycles(7);
    co_await g.invoke(0x003BDD60u, 0x0037D5A8u);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_003BDF00: con b = a1 (+ 672 si a1 no es 0), llama al metodo +112 de la tabla en +8 de la palabra +64 de a0 con (esa
// palabra, b); despues llama a FUN_001DB000 con (palabra +60 de a0, a1).
Task method_112_then_1db000_3bdf00(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = static_cast<std::uint32_t>(g.arg(0));
    const std::uint64_t value = g.arg(1);
    g.cycles(7);
    if (value != 0u) {
        li(c, a1, static_cast<std::uint32_t>(value) + 672u);
        g.cycles(1);
    }
    const std::uint32_t member = g.read32(base + 64u);
    li(c, a0, member);
    const std::uint32_t method = g.read32(g.read32(member + 8u) + 112u);
    g.cycles(5);
    co_await g.invoke(method, 0x003BDF34u);
    li(c, a0, g.read32(base + 60u));
    c.r[a1].d[0] = value;
    g.cycles(3);
    co_await g.invoke(0x001DB000u, 0x003BDF40u);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_00382B60: llama a FUN_003B2110(palabra +4 de a0, 1), FUN_00382AB0(a0) y FUN_003AFB80(palabra +0 de a0); despues, con
// p = la palabra +0 de a0, llama a FUN_003AF4E0(p, 2, 0) con f12 = la palabra +192 de p, f13 = 1.0 y f14 = 15.0.
Task call_four_382b60(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    li(c, a0, g.read32(base + 4u));
    li(c, a1, 1u);
    g.cycles(7);
    co_await g.invoke(0x003B2110u, 0x00382B7Cu);
    c.r[a0].d[0] = self;
    g.cycles(2);
    co_await g.invoke(0x00382AB0u, 0x00382B84u);
    li(c, a0, g.read32(base));
    g.cycles(2);
    co_await g.invoke(0x003AFB80u, 0x00382B8Cu);
    const std::uint32_t part = g.read32(base);
    li(c, a0, part);
    c.f[13] = 0x3F800000u;
    li(c, a1, 2u);
    li(c, v0, 0x41700000u);
    c.f[14] = 0x41700000u;
    c.f[12] = g.read32(part + 192u);
    c.r[a2].d[0] = 0u;
    g.cycles(9);
    co_await g.invoke(0x003AF4E0u, 0x00382BB0u);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_0035BAE0: con a0 distinto de 0 guarda 0x004CE700 en +76 de a0, llama a FUN_003AF190(a0, a1) y, si los 16 bits bajos
// de a1 (con signo) son mayores que 0, llama a operator_delete_00100400(a0). Devuelve a0.
Task store_table_then_3af190_then_delete_35bae0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    g.cycles(7);
    if (self != 0u) {
        li(c, v0, 0x004CE700u);
        g.write32(static_cast<std::uint32_t>(self) + 76u, 0x004CE700u);
        g.cycles(4);
        co_await g.invoke(0x003AF190u, 0x0035BB0Cu);
        const std::int64_t low = static_cast<std::int16_t>(flags & 0xFFFFu);
        c.r[v0].sd[0] = low;
        g.cycles(4);
        if (low > 0) {
            g.cycles(2);
            co_await g.invoke(0x00100400u, 0x0035BB24u, self);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_00222380: con a0 distinto de 0 llama a destroy_array_00102030(a0, 0x002223E0, 448, 32) y, si los 16 bits bajos de
// a1 (con signo) son mayores que 0, llama a operator_delete_00100400(a0). Devuelve a0.
Task destroy_array_then_delete_222380(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    g.cycles(7);
    if (self != 0u) {
        g.cycles(5);
        co_await g.invoke(0x00102030u, 0x002223B0u, self, 0x002223E0u, 448u, 32u);
        const std::int64_t low = static_cast<std::int16_t>(flags & 0xFFFFu);
        c.r[v0].sd[0] = low;
        g.cycles(4);
        if (low > 0) {
            g.cycles(2);
            co_await g.invoke(0x00100400u, 0x002223C8u, self);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_002580B0: si el byte en +80 de a0 es 0: si el bit 1 del byte en +0 de a0 es 0, carga f12 y f13 con las palabras en
// +88 y +92 de a0 y llama a FUN_00258110(a0, palabra en +84 de a0); despues carga f12 con la palabra en 0x00511710 y
// llama a FUN_00223580(a0).
Task call_258110_then_223580_2580b0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    const std::uint32_t flag = g.read8(base + 80u);
    c.r[v1].d[0] = flag;
    g.cycles(6);
    if (flag == 0u) {
        const bool bit = (g.read8(base) & 2u) != 0u;
        c.r[v0].d[0] = bit ? 1u : 0u;
        g.cycles(5);
        if (!bit) {
            c.f[12] = g.read32(base + 88u);
            c.f[13] = g.read32(base + 92u);
            g.cycles(4);
            li(c, a1, g.read32(base + 84u));
            co_await g.invoke(0x00258110u, 0x002580ECu);
        }
        li(c, v0, 0x00510000u);
        c.f[12] = g.read32(0x00511710u);
        g.cycles(4);
        co_await g.invoke(0x00223580u, 0x002580FCu, self);
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_002586C0: si la palabra en +56 de a0 no es 0, llama al metodo +48 de la tabla en +8 de esa palabra; despues, con
// p = a0 + 64, llama al metodo +12 de la tabla en la palabra p + 53812 con (p, a1).
Task two_member_methods_2586c0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = static_cast<std::uint32_t>(g.arg(0));
    const std::uint64_t arg1 = g.arg(1);
    const std::uint32_t member = g.read32(base + 56u);
    li(c, a0, member);
    g.cycles(8);
    if (member != 0u) {
        const std::uint32_t method = g.read32(g.read32(member + 8u) + 48u);
        g.cycles(4);
        co_await g.invoke(method, 0x002586F0u);
    }
    const std::uint32_t part = base + 64u;
    li(c, a0, part);
    li(c, v0, part + 0x00010000u);
    const std::uint32_t next = g.read32(g.read32(part + 0x00010000u - 11724u) + 12u);
    g.cycles(7);
    c.r[a1].d[0] = arg1;
    co_await g.invoke(next, 0x0025870Cu);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_002610C0: con a0 distinto de 0 guarda 0x004C9F80 en +24 de a0 y 0x004C9F88 en la direccion de la palabra en +0 de
// a0; si los 16 bits bajos de a1 (con signo) son mayores que 0, llama a operator_delete_00100400(a0). Devuelve a0.
Task store_tables_then_delete_2610c0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    g.cycles(6);
    if (self != 0u) {
        const std::uint32_t base = static_cast<std::uint32_t>(self);
        g.write32(base + 24u, 0x004C9F80u);
        const std::int64_t low = static_cast<std::int16_t>(flags & 0xFFFFu);
        c.r[v0].sd[0] = low;
        const std::uint32_t inner = g.read32(base);
        li(c, v1, inner);
        li(c, a1, 0x004C9F88u);
        g.cycles(10);
        g.write32(inner, 0x004C9F88u);
        if (low > 0) {
            g.cycles(2);
            co_await g.invoke(0x00100400u, 0x00261108u);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// continue_screen_construct_00335480: llama a FUN_00136ED0(a0, 1536); guarda 0x004CD640 en +56, 0x004CD648 en +20 y
// 0x004CD654 en +36 de a0, 0 en las palabras +60, +64, +76, +80 y +84 y en los bytes +68 y +70. Devuelve a0.
Task continue_screen_construct_00335480(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    g.cycles(6);
    co_await g.invoke(0x00136ED0u, 0x00335498u, self, 1536u);
    g.write32(base + 56u, 0x004CD640u);
    g.write32(base + 20u, 0x004CD648u);
    li(c, v1, 0x004CD654u);
    c.r[v0].d[0] = self;
    g.write32(base + 36u, 0x004CD654u);
    g.write32(base + 60u, 0u);
    g.write32(base + 64u, 0u);
    g.write32(base + 76u, 0u);
    g.write32(base + 80u, 0u);
    g.write32(base + 84u, 0u);
    g.write8(base + 68u, 0u);
    g.write8(base + 70u, 0u);
    g.cycles(21);
    co_return c.r[v0].d[0];
}

// FUN_0036D110: para las palabras en +20 y +24 de a0 (en ese orden): si no es 0, llama al metodo +8 de la tabla en +8 de
// esa palabra con (palabra, 1); despues guarda 0 en ella.
Task release_members_20_24_36d110(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = static_cast<std::uint32_t>(g.arg(0));
    std::uint32_t member = g.read32(base + 20u);
    li(c, a0, member);
    g.cycles(7);
    if (member != 0u) {
        const std::uint32_t method = g.read32(g.read32(member + 8u) + 8u);
        g.cycles(4);
        li(c, a1, 1u);
        co_await g.invoke(method, 0x0036D13Cu);
    }
    g.write32(base + 20u, 0u);
    member = g.read32(base + 24u);
    li(c, a0, member);
    g.cycles(4);
    if (member != 0u) {
        const std::uint32_t method = g.read32(g.read32(member + 8u) + 8u);
        g.cycles(4);
        li(c, a1, 1u);
        co_await g.invoke(method, 0x0036D15Cu);
    }
    g.write32(base + 24u, 0u);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_0037DC70: p = operator_new_00100590(88); si p no es 0 llama a FUN_003BDDE0(p); guarda p en +92 de a0; con f12 = 1.0f
// llama a FUN_003BDD60(p, 87, palabra en +92 de la palabra en gp - 28596); guarda 0 en el byte +88 de a0.
Task create_member_92_37dc70(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = static_cast<std::uint32_t>(g.arg(0));
    g.cycles(7);
    const std::uint64_t made = co_await g.invoke(0x00100590u, 0x0037DC8Cu, 88u);
    g.cycles(2);
    if (made != 0u) {
        g.cycles(2);
        co_await g.invoke(0x003BDDE0u, 0x0037DC9Cu, made);
    }
    g.write32(base + 92u, static_cast<std::uint32_t>(made));
    c.f[12] = 0x3F800000u;
    li(c, a0, g.read32(base + 92u));
    const std::uint32_t global = g.read32(c.r[gp].w[0] - 28596u);
    li(c, v0, global);
    li(c, a2, g.read32(global + 92u));
    li(c, a1, 87u);
    g.cycles(8);
    co_await g.invoke(0x003BDD60u, 0x0037DCBCu);
    g.write8(base + 88u, 0u);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_00394EE0: llama a FUN_00395C30(a0); pone en 0 los bytes +100 a +102 y las medias palabras +104 y +106; llama a
// FUN_00395A80(a0 + 108) y a FUN_003950D0(a0 + 676); pone en 0 los bytes +812 a +820.
Task init_parts_394ee0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = static_cast<std::uint32_t>(g.arg(0));
    g.cycles(5);
    co_await g.invoke(0x00395C30u, 0x00394EF4u);
    g.write8(base + 100u, 0u);
    g.write8(base + 101u, 0u);
    g.write8(base + 102u, 0u);
    g.write16(base + 104u, 0u);
    g.write16(base + 106u, 0u);
    g.cycles(7);
    co_await g.invoke(0x00395A80u, 0x00394F10u, base + 108u);
    g.cycles(2);
    co_await g.invoke(0x003950D0u, 0x00394F18u, base + 676u);
    for (std::uint32_t i = 812u; i <= 820u; ++i) g.write8(base + i, 0u);
    g.cycles(13);
    co_return c.r[v0].d[0];
}

// FUN_003B2490: llama a FUN_0013EF40(a0); guarda 0x004D0AA0 en +16 de a0, 1.0f en +60 y +108 y 0 en las palabras +20,
// +24, +28, +48, +52, +56, +80, +84, +96, +100 y +104. Devuelve a0.
Task construct_3b2490(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    g.cycles(5);
    co_await g.invoke(0x0013EF40u, 0x003B24A4u);
    li(c, v1, 0x3F800000u);
    g.write32(base + 16u, 0x004D0AA0u);
    for (const std::uint32_t off : {20u, 24u, 28u, 48u, 52u, 56u}) g.write32(base + off, 0u);
    g.write32(base + 60u, 0x3F800000u);
    for (const std::uint32_t off : {80u, 84u, 96u, 100u, 104u}) g.write32(base + off, 0u);
    g.write32(base + 108u, 0x3F800000u);
    c.r[v0].d[0] = self;
    g.cycles(22);
    co_return c.r[v0].d[0];
}

// FUN_00257920: con a0 distinto de 0 guarda 0x004C9B10 en +324 de a0, llama a FUN_0014AC40(a0 + 16, -1) y, si los 16 bits
// bajos de a1 (con signo) son mayores que 0, llama a operator_delete_00100400(a0). Devuelve a0.
Task store_table_then_14ac40_then_delete_257920(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    g.cycles(7);
    if (self != 0u) {
        li(c, v0, 0x004C9B10u);
        g.write32(static_cast<std::uint32_t>(self) + 324u, 0x004C9B10u);
        g.cycles(6);
        co_await g.invoke(0x0014AC40u, 0x00257954u, static_cast<std::uint32_t>(self) + 16u, 0xFFFFFFFFu);
        const std::int64_t low = static_cast<std::int16_t>(flags & 0xFFFFu);
        c.r[v0].sd[0] = low;
        g.cycles(4);
        if (low > 0) {
            g.cycles(2);
            co_await g.invoke(0x00100400u, 0x0025796Cu, self);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_00258560: si la palabra en +56 de a0 no es 0, llama al metodo +28 de la tabla en +16 de la palabra en +12 de ella
// (con esa palabra); despues, con p = a0 + 64, llama al metodo +24 de la tabla en la palabra p + 53812 con (p, a1).
Task two_member_methods_258560(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = static_cast<std::uint32_t>(g.arg(0));
    const std::uint64_t arg1 = g.arg(1);
    const std::uint32_t member = g.read32(base + 56u);
    li(c, v0, member);
    g.cycles(8);
    if (member != 0u) {
        const std::uint32_t part = g.read32(member + 12u);
        li(c, a0, part);
        const std::uint32_t method = g.read32(g.read32(part + 16u) + 28u);
        g.cycles(5);
        co_await g.invoke(method, 0x00258594u);
    }
    const std::uint32_t part = base + 64u;
    li(c, a0, part);
    li(c, v0, part + 0x00010000u);
    const std::uint32_t next = g.read32(g.read32(part + 0x00010000u - 11724u) + 24u);
    g.cycles(7);
    c.r[a1].d[0] = arg1;
    co_await g.invoke(next, 0x002585B0u);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_003B1170: con a0 distinto de 0 llama a FUN_00223500(a0 + 384, -1) y a FUN_0014C0B0(a0, -1) y, si los 16 bits bajos
// de a1 (con signo) son mayores que 0, llama a operator_delete_00100400(a0). Devuelve a0.
Task call_two_then_delete_3b1170(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    g.cycles(7);
    if (self != 0u) {
        g.cycles(3);
        co_await g.invoke(0x00223500u, 0x003B1198u, static_cast<std::uint32_t>(self) + 384u, 0xFFFFFFFFu);
        g.cycles(3);
        co_await g.invoke(0x0014C0B0u, 0x003B11A4u, self, 0xFFFFFFFFu);
        const std::int64_t low = static_cast<std::int16_t>(flags & 0xFFFFu);
        c.r[v0].sd[0] = low;
        g.cycles(4);
        if (low > 0) {
            g.cycles(2);
            co_await g.invoke(0x00100400u, 0x003B11BCu, self);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_00222500: con a0 distinto de 0: si a0 + 308 no es 0 guarda 0x004C36B0 en +312 de a0; si los 16 bits bajos de a1
// (con signo) son mayores que 0, llama a operator_delete_00100400(a0). Devuelve a0.
Task store_table_then_delete_222500(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    g.cycles(6);
    if (self != 0u) {
        const std::uint32_t inner = static_cast<std::uint32_t>(self) + 308u;
        li(c, v0, inner);
        g.cycles(3);
        if (inner != 0u) {
            li(c, v0, 0x004C36B0u);
            g.cycles(4);
            g.write32(static_cast<std::uint32_t>(self) + 312u, 0x004C36B0u);
            co_await g.loop(0x00222524u);
        }
        const std::int64_t low = static_cast<std::int16_t>(flags & 0xFFFFu);
        c.r[v0].sd[0] = low;
        g.cycles(4);
        if (low > 0) {
            g.cycles(2);
            co_await g.invoke(0x00100400u, 0x0022253Cu, self);
        }
    }
    g.cycles(2);
    c.r[v0].d[0] = self;
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_00360130: para los miembros en +28 y +224 de a0: llama al metodo +44 de la tabla en +8 del miembro (con el
// miembro) y al metodo +44 de la tabla en +392 del miembro (con miembro + 384).
Task member_methods_360130(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = static_cast<std::uint32_t>(g.arg(0));
    int before = 9;
    for (const std::uint32_t off : {28u, 224u}) {
        const std::uint32_t member = g.read32(base + off);
        li(c, a0, member);
        g.cycles(before);
        co_await g.invoke(g.read32(g.read32(member + 8u) + 44u), off == 28u ? 0x00360154u : 0x0036017Cu);
        const std::uint32_t again = g.read32(base + off);
        li(c, v0, again);
        g.cycles(5);
        co_await g.invoke(g.read32(g.read32(again + 392u) + 44u), off == 28u ? 0x00360168u : 0x00360190u, again + 384u);
        before = 5;
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_003B19C0: con a0 distinto de 0 pone en 0 la palabra +0, llama a destroy_new_array_00101F90(palabra en +4,
// 0x0014C0B0) y pone en 0 la palabra +4; si los 16 bits bajos de a1 (con signo) son mayores que 0, llama a
// operator_delete_00100400(a0). Devuelve a0.
Task release_array_then_delete_3b19c0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    g.cycles(7);
    if (self != 0u) {
        const std::uint32_t base = static_cast<std::uint32_t>(self);
        g.write32(base, 0u);
        g.cycles(5);
        co_await g.invoke(0x00101F90u, 0x003B19F0u, g.read32(base + 4u), 0x0014C0B0u);
        const std::int64_t low = static_cast<std::int16_t>(flags & 0xFFFFu);
        c.r[v0].sd[0] = low;
        g.write32(base + 4u, 0u);
        g.cycles(4);
        if (low > 0) {
            g.cycles(2);
            co_await g.invoke(0x00100400u, 0x003B1A08u, self);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_003BEFC0: pone 1 en el byte +76 de a0; toma la palabra apuntada por el miembro +68 (mas 672 si no es 0) y llama con
// ella al metodo +372 de la tabla en +768 del miembro +60; despues llama a FUN_003BEB30(a0, a1).
Task method_372_then_3beb30_3befc0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    const std::uint64_t arg1 = g.arg(1);
    g.write8(base + 76u, 1u);
    const std::uint32_t holder = g.read32(base + 68u);
    li(c, v0, holder);
    std::uint32_t value = g.read32(holder);
    g.cycles(11);
    if (value != 0u) {
        value += 672u;
        g.cycles(1);
    }
    const std::uint32_t member = g.read32(base + 60u);
    g.cycles(5);
    co_await g.invoke(g.read32(g.read32(member + 768u) + 372u), 0x003BF004u, member, value);
    g.cycles(3);
    co_await g.invoke(0x003BEB30u, 0x003BF010u, self, arg1);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_0025AA00: store_two_tables_then_delete con 0x004C99D0 y 0x004C99A0 en +36.
Task store_two_tables_then_delete_25aa00(Guest &g) {
    return store_two_tables_then_delete(g, 36u, 0x004C99D0u, 0x004C99A0u, 0x0025AA4Cu);
}

// FUN_00367600: store_table_call_method_then_delete con 0x004CEBD0 en +368 y metodo +20.
Task store_table_call_method_then_delete_367600(Guest &g) {
    return store_table_call_method_then_delete(g, 368u, 0x004CEBD0u, 20u, 0x00367638u, 0x00367650u);
}

// FUN_00369090: store_table_call_method_then_delete con 0x004CECD0 en +16 y metodo +20.
Task store_table_call_method_then_delete_369090(Guest &g) {
    return store_table_call_method_then_delete(g, 16u, 0x004CECD0u, 20u, 0x003690C8u, 0x003690E0u);
}

// FUN_003AF460: store_table_call_method_then_delete con 0x004D0A20 en +12 y metodo +16; pone en 0 la palabra +0.
Task store_table_call_method_then_delete_3af460(Guest &g) {
    return store_table_call_method_then_delete(g, 12u, 0x004D0A20u, 16u, 0x003AF498u, 0x003AF4B0u, true);
}

// FUN_003851B0: si el miembro +76 no es 0 llama a FUN_003AD920 y a operator_delete_00100400 con el; pone +76 en 0. Si el
// miembro +80 no es 0 llama al metodo +8 de su tabla en +36 con (miembro, 1); pone +80 en 0.
Task release_members_76_80_3851b0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = static_cast<std::uint32_t>(g.arg(0));
    const std::uint32_t first = g.read32(base + 76u);
    g.cycles(7);
    if (first != 0u) {
        g.cycles(2);
        co_await g.invoke(0x003AD920u, 0x003851D4u, first);
        g.cycles(2);
        co_await g.invoke(0x00100400u, 0x003851DCu, first);
    }
    g.write32(base + 76u, 0u);
    const std::uint32_t second = g.read32(base + 80u);
    li(c, a0, second);
    g.cycles(4);
    if (second != 0u) {
        g.cycles(4);
        co_await g.invoke(g.read32(g.read32(second + 36u) + 8u), 0x003851FCu, second, 1u);
    }
    g.write32(base + 80u, 0u);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_003B2420: llama a destroy_new_array_00101F90(miembro +24, 0x0014C0B0); si el miembro +28 no es 0 llama a
// operator_delete_array_00100380(miembro - 16); si el miembro +20 no es 0 llama al metodo +8 de su tabla en +60 con
// (miembro, 1). Pone en 0 los tres miembros.
Task release_members_3b2420(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = static_cast<std::uint32_t>(g.arg(0));
    g.cycles(8);
    co_await g.invoke(0x00101F90u, 0x003B2440u, g.read32(base + 24u), 0x0014C0B0u);
    g.write32(base + 24u, 0u);
    const std::uint32_t array = g.read32(base + 28u);
    li(c, v1, array);
    g.cycles(4);
    if (array != 0u) {
        g.cycles(2);
        co_await g.invoke(0x00100380u, 0x003B2458u, array - 16u);
    }
    g.write32(base + 28u, 0u);
    const std::uint32_t member = g.read32(base + 20u);
    li(c, a0, member);
    g.cycles(4);
    if (member != 0u) {
        g.cycles(4);
        co_await g.invoke(g.read32(g.read32(member + 60u) + 8u), 0x003B2478u, member, 1u);
    }
    g.write32(base + 20u, 0u);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_003C2B80: devuelve 1 si el byte bajo de FUN_00256F40(a0) no es 0 y el metodo +24 de la tabla en +16 del objeto en
// +12 del miembro +188 devuelve distinto de 0; si no, devuelve 0.
Task two_checks_3c2b80(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = static_cast<std::uint32_t>(g.arg(0));
    std::uint64_t result = 1u;
    g.cycles(7);
    const std::uint64_t first = co_await g.invoke(0x00256F40u, 0x003C2B9Cu);
    c.r[v0].d[0] = first & 255u;
    g.cycles(3);
    if ((first & 255u) == 0u) {
        result = 0u;
        g.cycles(1);
    }
    const std::uint32_t member = g.read32(base + 188u);
    li(c, v0, member);
    const std::uint32_t object = g.read32(member + 12u);
    g.cycles(6);
    const std::uint64_t second = co_await g.invoke(g.read32(g.read32(object + 16u) + 24u), 0x003C2BC4u, object);
    g.cycles(2);
    if (second == 0u) {
        result = 0u;
        g.cycles(1);
    }
    c.r[v0].d[0] = result;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_002223E0: con a0 distinto de 0: si a0 + 16 y a0 + 324 no son 0 guarda 0x004C36B0 en +328 de a0; si los 16 bits
// bajos de a1 (con signo) son mayores que 0, llama a operator_delete_00100400(a0). Devuelve a0.
Task store_table_then_delete_2223e0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    g.cycles(6);
    if (self != 0u) {
        const std::uint32_t base = static_cast<std::uint32_t>(self);
        li(c, v0, base + 16u);
        g.cycles(3);
        if (base + 16u != 0u) {
            li(c, v0, base + 324u);
            g.cycles(3);
            if (base + 324u != 0u) {
                li(c, v0, 0x004C36B0u);
                g.write32(base + 328u, 0x004C36B0u);
                g.cycles(3);
            }
        }
        const std::int64_t low = static_cast<std::int16_t>(flags & 0xFFFFu);
        c.r[v0].sd[0] = low;
        g.cycles(4);
        if (low > 0) {
            g.cycles(2);
            co_await g.invoke(0x00100400u, 0x00222434u, self);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_00257240: llama a FUN_0013EE30(a0 + 48); si devuelve 1 guarda 2 en +48, llama a get_game_001363C0 y guarda la palabra
// +36 del resultado en +60. Despues llama al metodo +44 de la tabla en +88 con a0 + 80 y al de la tabla en +472 con a0 + 464.
Task check_13ee30_then_methods_257240(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = static_cast<std::uint32_t>(g.arg(0));
    g.cycles(6);
    const std::uint64_t state = co_await g.invoke(0x0013EE30u, 0x00257258u, base + 48u);
    li(c, v1, 1u);
    g.cycles(3);
    if (state == 1u) {
        li(c, v0, 2u);
        g.cycles(3);
        g.write32(base + 48u, 2u);
        const std::uint64_t got = co_await g.invoke(0x001363C0u, 0x00257298u);
        const std::uint32_t value = g.read32(static_cast<std::uint32_t>(got) + 36u);
        li(c, v0, value);
        g.cycles(3);
        g.write32(base + 60u, value);
        co_await g.loop(0x00257264u);
    }
    g.cycles(4);
    co_await g.invoke(g.read32(g.read32(base + 88u) + 44u), 0x00257274u, base + 80u);
    g.cycles(4);
    co_await g.invoke(g.read32(g.read32(base + 472u) + 44u), 0x00257284u, base + 464u);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_00258030: llama a FUN_00259CE0(a0); guarda 0x004C9A00 en +56, 0x004C9A08 en +20, 0x004C9A14 en +36 y 0x004C9A50 en
// +72; pone en 0 las palabras +152, +156 y +184 y los bytes +176 a +179, y 1 en el byte +163. Devuelve a0.
Task construct_258030(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    g.cycles(5);
    co_await g.invoke(0x00259CE0u, 0x00258044u);
    g.write32(base + 56u, 0x004C9A00u);
    g.write32(base + 20u, 0x004C9A08u);
    g.write32(base + 36u, 0x004C9A14u);
    g.write32(base + 72u, 0x004C9A50u);
    g.write32(base + 152u, 0u);
    g.write32(base + 156u, 0u);
    g.write8(base + 163u, 1u);
    for (std::uint32_t i = 176u; i <= 179u; ++i) g.write8(base + i, 0u);
    g.write32(base + 184u, 0u);
    li(c, v1, 1u);
    c.r[v0].d[0] = self;
    g.cycles(26);
    co_return c.r[v0].d[0];
}

// FUN_00361090: llama a operator_delete_00100400(miembro +32), a destroy_new_array_00101F90(miembro +28, 0x0014C0B0) y a
// destroy_new_array_00101F90(miembro +224, 0x00140930); si el miembro +228 no es 0 llama al metodo +44 de su tabla en +56
// con (miembro, 1). Pone en 0 los cuatro miembros.
Task release_members_361090(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = static_cast<std::uint32_t>(g.arg(0));
    g.cycles(6);
    co_await g.invoke(0x00100400u, 0x003610A8u, g.read32(base + 32u));
    g.write32(base + 32u, 0u);
    g.cycles(5);
    co_await g.invoke(0x00101F90u, 0x003610BCu, g.read32(base + 28u), 0x0014C0B0u);
    g.write32(base + 28u, 0u);
    g.cycles(5);
    co_await g.invoke(0x00101F90u, 0x003610D0u, g.read32(base + 224u), 0x00140930u);
    g.write32(base + 224u, 0u);
    const std::uint32_t member = g.read32(base + 228u);
    li(c, a0, member);
    g.cycles(4);
    if (member != 0u) {
        g.cycles(4);
        co_await g.invoke(g.read32(g.read32(member + 56u) + 44u), 0x003610F0u, member, 1u);
    }
    g.write32(base + 228u, 0u);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_003BDFB0: si el miembro +64 no es 0 llama al metodo +8 de su tabla en +8 con (miembro, 1); si el miembro +68 no es 0
// llama al metodo +8 de su tabla en +60 con (miembro, 1); llama a FUN_001DB160(miembro +60, 1). Pone en 0 los tres.
Task release_members_3bdfb0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = static_cast<std::uint32_t>(g.arg(0));
    const std::uint32_t first = g.read32(base + 64u);
    li(c, a0, first);
    g.cycles(7);
    if (first != 0u) {
        g.cycles(4);
        co_await g.invoke(g.read32(g.read32(first + 8u) + 8u), 0x003BDFDCu, first, 1u);
    }
    g.write32(base + 64u, 0u);
    const std::uint32_t second = g.read32(base + 68u);
    li(c, a0, second);
    g.cycles(4);
    if (second != 0u) {
        g.cycles(4);
        co_await g.invoke(g.read32(g.read32(second + 60u) + 8u), 0x003BDFFCu, second, 1u);
    }
    g.write32(base + 68u, 0u);
    g.cycles(4);
    co_await g.invoke(0x001DB160u, 0x003BE00Cu, g.read32(base + 60u), 1u);
    g.write32(base + 60u, 0u);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_0025AE70: si el miembro +864 no es 0 llama al metodo +28 de la tabla en +16 de su objeto en +12; guarda el byte
// bajo de a1 en +56; llama al metodo +28 de la tabla en +16 de los miembros +92 y +476 con (miembro, a1).
Task store_byte_56_then_method_28_25ae70(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = static_cast<std::uint32_t>(g.arg(0));
    const std::uint64_t arg1 = g.arg(1);
    const std::uint32_t holder = g.read32(base + 864u);
    li(c, v0, holder);
    g.cycles(8);
    if (holder != 0u) {
        const std::uint32_t object = g.read32(holder + 12u);
        g.cycles(5);
        co_await g.invoke(g.read32(g.read32(object + 16u) + 28u), 0x0025AEA4u, object);
    }
    g.write8(base + 56u, static_cast<std::uint8_t>(arg1));
    const std::uint32_t first = g.read32(base + 92u);
    g.cycles(6);
    co_await g.invoke(g.read32(g.read32(first + 16u) + 28u), 0x0025AEBCu, first, arg1);
    const std::uint32_t second = g.read32(base + 476u);
    g.cycles(5);
    co_await g.invoke(g.read32(g.read32(second + 16u) + 28u), 0x0025AED0u, second, arg1);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_0036D090: llama al metodo +176 de la tabla en +768 del miembro +8 y al metodo +44 de la tabla en +8 del miembro +20;
// si la palabra +36 es 1, llama tambien al metodo +44 de la tabla en +8 del miembro +24.
Task three_methods_36d090(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = static_cast<std::uint32_t>(g.arg(0));
    const std::uint32_t first = g.read32(base + 8u);
    g.cycles(9);
    co_await g.invoke(g.read32(g.read32(first + 768u) + 176u), 0x0036D0B4u, first);
    const std::uint32_t second = g.read32(base + 20u);
    g.cycles(5);
    co_await g.invoke(g.read32(g.read32(second + 8u) + 44u), 0x0036D0C8u, second);
    const std::uint32_t mode = g.read32(base + 36u);
    li(c, a0, mode);
    li(c, v1, 1u);
    g.cycles(4);
    if (mode == 1u) {
        const std::uint32_t third = g.read32(base + 24u);
        g.cycles(5);
        co_await g.invoke(g.read32(g.read32(third + 8u) + 44u), 0x0036D0F4u, third);
        g.cycles(2);
        co_await g.loop(0x0036D0D8u);
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_00385C60: si el metodo +108 de la tabla en +56 devuelve distinto de 0, llama a FUN_003AD1B0(resultado, 8192) y a
// FUN_003AD200 con otro resultado del mismo metodo; despues guarda 1 en +72 y 0 en las medias palabras +0 y +60.
Task reset_state_385c60(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    const std::uint32_t method = g.read32(g.read32(base + 56u) + 108u);
    g.cycles(7);
    const std::uint64_t first = co_await g.invoke(method, 0x00385C7Cu);
    g.cycles(2);
    if (first != 0u) {
        g.cycles(4);
        const std::uint64_t second = co_await g.invoke(g.read32(g.read32(base + 56u) + 108u), 0x00385C94u, self);
        g.cycles(3);
        co_await g.invoke(0x003AD1B0u, 0x00385CA0u, second, 8192u);
        g.cycles(4);
        const std::uint64_t third = co_await g.invoke(g.read32(g.read32(base + 56u) + 108u), 0x00385CB0u, self);
        g.cycles(2);
        co_await g.invoke(0x003AD200u, 0x00385CB8u, third);
    }
    li(c, v1, 1u);
    g.write32(base + 72u, 1u);
    g.write16(base, 0u);
    g.write16(base + 60u, 0u);
    g.cycles(8);
    co_return c.r[v0].d[0];
}

// Comun a 23 funciones de 00255260 a 0025C5E0: toma la parte en +112 de a0 si la media palabra +106 es 2, la de +108 si
// es 1, y 0 si no; la deja en a1 (o en a2 con `in_a2`) y llama al metodo `method` de la tabla en +36 de la parte, con la
// parte en a0.
Task part_method_by_mode(Guest &g, std::uint32_t method, std::uint32_t back, bool in_a2) {
    Cpu &c = *g.c;
    const std::uint32_t base = static_cast<std::uint32_t>(g.arg(0));
    const std::uint32_t mode = g.read16(base + 106u);
    c.r[v1].d[0] = mode;
    std::uint32_t part = 0u;
    int before = 6;
    if (mode == 2u) {
        li(c, v0, 2u);
        part = g.read32(base + 112u);
        before += 2;
    } else {
        li(c, v0, 1u);
        before += 3;
        if (mode == 1u) {
            part = g.read32(base + 108u);
            before += 3;
        } else {
            before += 2;
        }
    }
    li(c, in_a2 ? a2 : a1, part);
    const std::uint32_t target = g.read32(g.read32(part + 36u) + method);
    g.cycles(before + 3);
    co_await g.invoke(target, back, part);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_00255260: part_method_by_mode con metodo +16.
Task part_method_by_mode_255260(Guest &g) { return part_method_by_mode(g, 16u, 0x002552A8u, false); }

// FUN_002552D0: part_method_by_mode con metodo +24.
Task part_method_by_mode_2552d0(Guest &g) { return part_method_by_mode(g, 24u, 0x00255318u, false); }

// FUN_00255340: part_method_by_mode con metodo +40.
Task part_method_by_mode_255340(Guest &g) { return part_method_by_mode(g, 40u, 0x00255388u, false); }

// FUN_00256B00: part_method_by_mode con metodo +36.
Task part_method_by_mode_256b00(Guest &g) { return part_method_by_mode(g, 36u, 0x00256B48u, false); }

// FUN_00256D70: part_method_by_mode con metodo +12 (la parte tambien en a2).
Task part_method_by_mode_256d70(Guest &g) { return part_method_by_mode(g, 12u, 0x00256DB8u, true); }

// FUN_002590C0: part_method_by_mode con metodo +36.
Task part_method_by_mode_2590c0(Guest &g) { return part_method_by_mode(g, 36u, 0x00259108u, false); }

// FUN_00259120: part_method_by_mode con metodo +12 (la parte tambien en a2).
Task part_method_by_mode_259120(Guest &g) { return part_method_by_mode(g, 12u, 0x00259168u, true); }

// FUN_00259AE0: part_method_by_mode con metodo +24.
Task part_method_by_mode_259ae0(Guest &g) { return part_method_by_mode(g, 24u, 0x00259B28u, false); }

// FUN_0025A1C0: part_method_by_mode con metodo +40.
Task part_method_by_mode_25a1c0(Guest &g) { return part_method_by_mode(g, 40u, 0x0025A208u, false); }

// FUN_0025A220: part_method_by_mode con metodo +36.
Task part_method_by_mode_25a220(Guest &g) { return part_method_by_mode(g, 36u, 0x0025A268u, false); }

// FUN_0025A280: part_method_by_mode con metodo +32.
Task part_method_by_mode_25a280(Guest &g) { return part_method_by_mode(g, 32u, 0x0025A2C8u, false); }

// FUN_0025A2F0: part_method_by_mode con metodo +28 (la parte tambien en a2).
Task part_method_by_mode_25a2f0(Guest &g) { return part_method_by_mode(g, 28u, 0x0025A338u, true); }

// FUN_0025A370: part_method_by_mode con metodo +24.
Task part_method_by_mode_25a370(Guest &g) { return part_method_by_mode(g, 24u, 0x0025A3B8u, false); }

// FUN_0025A3D0: part_method_by_mode con metodo +20 (la parte tambien en a2).
Task part_method_by_mode_25a3d0(Guest &g) { return part_method_by_mode(g, 20u, 0x0025A418u, true); }

// FUN_0025A430: part_method_by_mode con metodo +16.
Task part_method_by_mode_25a430(Guest &g) { return part_method_by_mode(g, 16u, 0x0025A478u, false); }

// FUN_0025A490: part_method_by_mode con metodo +12 (la parte tambien en a2).
Task part_method_by_mode_25a490(Guest &g) { return part_method_by_mode(g, 12u, 0x0025A4D8u, true); }

// FUN_0025A4F0: part_method_by_mode con metodo +100 (la parte tambien en a2).
Task part_method_by_mode_25a4f0(Guest &g) { return part_method_by_mode(g, 100u, 0x0025A538u, true); }

// FUN_0025A550: part_method_by_mode con metodo +96.
Task part_method_by_mode_25a550(Guest &g) { return part_method_by_mode(g, 96u, 0x0025A598u, false); }

// FUN_0025A5B0: part_method_by_mode con metodo +92.
Task part_method_by_mode_25a5b0(Guest &g) { return part_method_by_mode(g, 92u, 0x0025A5F8u, false); }

// FUN_0025A610: part_method_by_mode con metodo +88 (la parte tambien en a2).
Task part_method_by_mode_25a610(Guest &g) { return part_method_by_mode(g, 88u, 0x0025A658u, true); }

// FUN_0025C520: part_method_by_mode con metodo +16.
Task part_method_by_mode_25c520(Guest &g) { return part_method_by_mode(g, 16u, 0x0025C568u, false); }

// FUN_0025C580: part_method_by_mode con metodo +20 (la parte tambien en a2).
Task part_method_by_mode_25c580(Guest &g) { return part_method_by_mode(g, 20u, 0x0025C5C8u, true); }

// FUN_0025C5E0: part_method_by_mode con metodo +40.
Task part_method_by_mode_25c5e0(Guest &g) { return part_method_by_mode(g, 40u, 0x0025C628u, false); }

// FUN_00261040: si a0 no es 0, escribe 0x4D0000-22496 en +28, 0x4D0000-22428 en la palabra apuntada por +0 y la
// distancia de (a0+32) a esa palabra en +4 de la misma; pone en 0 +20 y +24. Si la media palabra baja de a1 (con
// signo) es > 0, llama a operator_delete_00100400. Devuelve a0.
Task store_tables_then_delete_261040(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t arg0 = g.arg(0);
    const std::uint32_t self = static_cast<std::uint32_t>(arg0);
    g.cycles(6);
    if (arg0 != 0u) {
        const std::int64_t low = static_cast<std::int16_t>(c.r[a1].d[0] & 0xFFFFu);
        g.write32(self + 28u, 0x004D0000u - 22496u);
        li(c, a2, 0x004D0000u - 22428u);
        const std::uint32_t head = g.read32(self);
        g.write32(head, 0x004D0000u - 22428u);
        const std::uint32_t reread = g.read32(self);
        li(c, a1, reread);
        li(c, v1, (self + 32u) - reread);
        g.write32(reread + 4u, (self + 32u) - reread);
        g.write32(self + 20u, 0u);
        g.write32(self + 24u, 0u);
        c.r[v0].sd[0] = low;
        g.cycles(16);
        if (low > 0) {
            g.cycles(2);
            co_await g.invoke(0x00100400u, 0x002610A0u);
        }
    }
    c.r[v0].d[0] = arg0;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// Comun a FUN_00381C50 y FUN_003BFF60: segun la palabra en `offset` de a0 sea 3, 2 o 1 llama a una de tres funciones
// (con los registros como estan); con otro valor no llama a nada.
Task call_by_state_3_2_1(Guest &g, std::uint32_t offset, std::uint32_t f3, std::uint32_t b3, std::uint32_t f2,
                         std::uint32_t b2, std::uint32_t f1, std::uint32_t b1) {
    Cpu &c = *g.c;
    li(c, v1, 3u);
    const std::uint32_t state = g.read32(static_cast<std::uint32_t>(g.arg(0)) + offset);
    li(c, a1, state);
    g.cycles(6);
    if (state == 3u) {
        g.cycles(2);
        co_await g.invoke(f3, b3);
    } else {
        li(c, v1, 2u);
        g.cycles(3);
        if (state == 2u) {
            g.cycles(2);
            co_await g.invoke(f2, b2);
        } else {
            li(c, v1, 1u);
            g.cycles(3);
            if (state != 1u) {
                g.cycles(4);
                co_return c.r[v0].d[0];
            }
            g.cycles(2);
            co_await g.invoke(f1, b1);
        }
        g.cycles(2);
    }
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_00381C50: call_by_state_3_2_1 con la palabra +72: 3 -> FUN_00380960, 2 -> FUN_00380BC0, 1 -> FUN_00380FB0.
Task call_by_state_381c50(Guest &g) {
    return call_by_state_3_2_1(g, 72u, 0x00380960u, 0x00381CB0u, 0x00380BC0u, 0x00381CA0u, 0x00380FB0u, 0x00381C90u);
}

// FUN_003BFF60: call_by_state_3_2_1 con la palabra +76: 3 -> FUN_003BFBA0, 2 -> FUN_003BFE60, 1 -> FUN_003BFE90.
Task call_by_state_3bff60(Guest &g) {
    return call_by_state_3_2_1(g, 76u, 0x003BFBA0u, 0x003BFFC0u, 0x003BFE60u, 0x003BFFB0u, 0x003BFE90u, 0x003BFFA0u);
}

// FUN_00255AA0: llama a FUN_00255CC0; despues, si la media palabra +104 de a0 no es 4 ni 1 y el byte +176 no es 0, pone
// +104 en 4, f12 = 1.0 y llama al metodo +152 de la tabla en +56 con a0.
Task call_255cc0_then_set_state_4_255aa0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    g.cycles(5);
    co_await g.invoke(0x00255CC0u, 0x00255AB4u);
    const std::uint32_t state = g.read16(base + 104u);
    c.r[a1].d[0] = state;
    li(c, a0, 4u);
    g.cycles(4);
    if (state != 4u) {
        li(c, v1, 1u);
        g.cycles(3);
        if (state != 1u) {
            const std::uint32_t flag = g.read8(base + 176u);
            c.r[v1].d[0] = flag;
            g.cycles(3);
            if (flag != 0u) {
                const std::uint32_t again = g.read16(base + 104u);
                c.r[v1].d[0] = again;
                g.cycles(3);
                if (again != 4u) {
                    g.write16(base + 104u, 4u);
                    li(c, v0, 0x3F800000u);
                    c.f[12] = 0x3F800000u;
                    const std::uint32_t target = g.read32(g.read32(base + 56u) + 152u);
                    g.cycles(7);
                    co_await g.invoke(target, 0x00255B04u, self);
                }
            }
        }
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// Comun a 0036E800, 0036E8B0, 0036EAB0, 0036EC90, 0036EE70, 0036EF00, 0036EF90, 003B2390, 003B2500 y 003B2630: si a0 no es 0, escribe la
// tabla `first` en +`offset` y llama a su metodo +`method` (con a0 como llego); despues escribe la tabla `second` en el
// mismo lugar y llama a su metodo +`method` con a0. Si la media palabra baja de a1 (con signo) es > 0, llama a
// operator_delete_00100400 con a0. Devuelve a0. Con `clear_head` (003B2500 y 003B2630) pone en 0 la palabra +0 despues
// de la segunda llamada.
Task two_tables_method_then_delete(Guest &g, std::uint32_t offset, std::uint32_t method, std::uint32_t first,
                                   std::uint32_t second, std::uint32_t back_first, std::uint32_t back_second,
                                   std::uint32_t back_delete, bool clear_head = false) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    const std::int16_t low = static_cast<std::int16_t>(c.r[a1].d[0] & 0xFFFFu);
    g.cycles(7);
    if (self != 0u) {
        li(c, v0, first);
        g.write32(base + offset, first);
        const std::uint32_t target_first = g.read32(g.read32(base + offset) + method);
        g.cycles(7);
        co_await g.invoke(target_first, back_first);
        g.cycles(2);
        li(c, v0, second);
        g.write32(base + offset, second);
        const std::uint32_t target_second = g.read32(g.read32(base + offset) + method);
        g.cycles(7);
        co_await g.invoke(target_second, back_second, self);
        if (clear_head) {
            g.write32(base, 0u);
            g.cycles(1);
        }
        c.r[v0].sd[0] = low;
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

// FUN_0036E800: two_tables_method_then_delete en +368, metodo +20, tablas 0x4D0000-5424 y 0x4D0000-5168.
Task two_tables_method_then_delete_36e800(Guest &g) {
    return two_tables_method_then_delete(g, 368u, 20u, 0x004D0000u - 5424u, 0x004D0000u - 5168u, 0x0036E838u,
                                         0x0036E85Cu, 0x0036E874u);
}

// FUN_0036E8B0: two_tables_method_then_delete en +368, metodo +20, tablas 0x4D0000-5360 y 0x4D0000-5168.
Task two_tables_method_then_delete_36e8b0(Guest &g) {
    return two_tables_method_then_delete(g, 368u, 20u, 0x004D0000u - 5360u, 0x004D0000u - 5168u, 0x0036E8E8u,
                                         0x0036E90Cu, 0x0036E924u);
}

// FUN_0036EAB0: two_tables_method_then_delete en +368, metodo +20, tablas 0x4D0000-5296 y 0x4D0000-5168.
Task two_tables_method_then_delete_36eab0(Guest &g) {
    return two_tables_method_then_delete(g, 368u, 20u, 0x004D0000u - 5296u, 0x004D0000u - 5168u, 0x0036EAE8u,
                                         0x0036EB0Cu, 0x0036EB24u);
}

// FUN_0036EC90: two_tables_method_then_delete en +368, metodo +20, tablas 0x4D0000-5232 y 0x4D0000-5168.
Task two_tables_method_then_delete_36ec90(Guest &g) {
    return two_tables_method_then_delete(g, 368u, 20u, 0x004D0000u - 5232u, 0x004D0000u - 5168u, 0x0036ECC8u,
                                         0x0036ECECu, 0x0036ED04u);
}

// FUN_0036EE70: two_tables_method_then_delete en +16, metodo +20, tablas 0x4D0000-5104 y 0x4D0000-4912.
Task two_tables_method_then_delete_36ee70(Guest &g) {
    return two_tables_method_then_delete(g, 16u, 20u, 0x004D0000u - 5104u, 0x004D0000u - 4912u, 0x0036EEA8u,
                                         0x0036EECCu, 0x0036EEE4u);
}

// FUN_0036EF00: two_tables_method_then_delete en +16, metodo +20, tablas 0x4D0000-5040 y 0x4D0000-4912.
Task two_tables_method_then_delete_36ef00(Guest &g) {
    return two_tables_method_then_delete(g, 16u, 20u, 0x004D0000u - 5040u, 0x004D0000u - 4912u, 0x0036EF38u,
                                         0x0036EF5Cu, 0x0036EF74u);
}

// FUN_0036EF90: two_tables_method_then_delete en +16, metodo +20, tablas 0x4D0000-4976 y 0x4D0000-4912.
Task two_tables_method_then_delete_36ef90(Guest &g) {
    return two_tables_method_then_delete(g, 16u, 20u, 0x004D0000u - 4976u, 0x004D0000u - 4912u, 0x0036EFC8u,
                                         0x0036EFECu, 0x0036F004u);
}

// FUN_003B2390: two_tables_method_then_delete en +16, metodo +12, tablas 0x4D0000+2720 y 0x4C0000-26128.
Task two_tables_method_then_delete_3b2390(Guest &g) {
    return two_tables_method_then_delete(g, 16u, 12u, 0x004D0000u + 2720u, 0x004C0000u - 26128u, 0x003B23C8u,
                                         0x003B23ECu, 0x003B2404u);
}

// FUN_003B2500: two_tables_method_then_delete en +12, metodo +16, tablas 0x4D0000+2624 y 0x4D0000+2592, con clear_head.
Task two_tables_method_then_delete_3b2500(Guest &g) {
    return two_tables_method_then_delete(g, 12u, 16u, 0x004D0000u + 2624u, 0x004D0000u + 2592u, 0x003B2538u,
                                         0x003B255Cu, 0x003B2578u, true);
}

// FUN_003B2630: two_tables_method_then_delete en +12, metodo +16, tablas 0x4D0000+2688 y 0x4D0000+2592, con clear_head.
Task two_tables_method_then_delete_3b2630(Guest &g) {
    return two_tables_method_then_delete(g, 12u, 16u, 0x004D0000u + 2688u, 0x004D0000u + 2592u, 0x003B2668u,
                                         0x003B268Cu, 0x003B26A8u, true);
}

// FUN_003B2590: si a0 no es 0, escribe 0x4D0000+2656 en +12 y llama a FUN_00223500 con a0+16 y a1 = -1; despues escribe
// 0x4D0000+2592 en +12, llama a su metodo +16 con a0 y pone en 0 la palabra +0. Si la media palabra baja de a1 de
// entrada (con signo) es > 0, llama a operator_delete_00100400 con a0. Devuelve a0.
Task call_223500_then_table_then_delete_3b2590(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    const std::int16_t low = static_cast<std::int16_t>(c.r[a1].d[0] & 0xFFFFu);
    g.cycles(7);
    if (self != 0u) {
        li(c, v0, 0x004D0000u + 2656u);
        g.cycles(6);
        g.write32(base + 12u, 0x004D0000u + 2656u);
        co_await g.invoke(0x00223500u, 0x003B25C4u, base + 16u, 0xFFFFFFFFu);
        g.cycles(2);
        li(c, v0, 0x004D0000u + 2592u);
        g.write32(base + 12u, 0x004D0000u + 2592u);
        const std::uint32_t target = g.read32(g.read32(base + 12u) + 16u);
        g.cycles(7);
        co_await g.invoke(target, 0x003B25E8u, self);
        g.write32(base, 0u);
        g.cycles(1);
        c.r[v0].sd[0] = low;
        g.cycles(4);
        if (low > 0) {
            g.cycles(2);
            co_await g.invoke(0x00100400u, 0x003B2604u, self);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// Comun a 0037D150, 0037D720, 0037DCF0, 0037E780, 0037E850 y 0037E920: llama a FUN_00395730 con a0 = 0x520000+31740 y copia las 12 palabras que
// devuelve en su marco (sp+32 a sp+76); dos de ellas (desde `first`) van tambien a +0 y +4 de a0. f0 = la palabra 11.
Task copy_395730_result(Guest &g, std::uint32_t back, std::uint32_t first) {
    Cpu &c = *g.c;
    const std::uint32_t self = static_cast<std::uint32_t>(g.arg(0));
    g.cycles(7);
    co_await g.invoke(0x00395730u, back, 0x00520000u + 31740u);
    const std::uint32_t from = static_cast<std::uint32_t>(c.r[v0].d[0]);
    std::uint32_t words[12];
    for (std::uint32_t i = 0; i < 12u; ++i) words[i] = g.read32(from + 4u * i);
    const std::uint32_t frame = static_cast<std::uint32_t>(c.r[sp].d[0]);
    for (std::uint32_t i = 0; i < 12u; ++i) g.write32(frame + 32u + 4u * i, words[i]);
    g.write32(self, words[first]);
    g.write32(self + 4u, words[first + 1u]);
    c.f[0] = words[11];
    g.cycles(30);
    co_return c.r[v0].d[0];
}

// FUN_0037D150: copy_395730_result; a +0 y +4 van las palabras 10 y 11.
Task copy_395730_result_37d150(Guest &g) { return copy_395730_result(g, 0x0037D16Cu, 10u); }

// FUN_0037D720: copy_395730_result; a +0 y +4 van las palabras 8 y 9.
Task copy_395730_result_37d720(Guest &g) { return copy_395730_result(g, 0x0037D73Cu, 8u); }

// FUN_0037DCF0: copy_395730_result; a +0 y +4 van las palabras 6 y 7.
Task copy_395730_result_37dcf0(Guest &g) { return copy_395730_result(g, 0x0037DD0Cu, 6u); }

// FUN_0037E920: copy_395730_result; a +0 y +4 van las palabras 0 y 1.
Task copy_395730_result_37e920(Guest &g) { return copy_395730_result(g, 0x0037E93Cu, 0u); }

// FUN_0037E780: copy_395730_result; a +0 y +4 van las palabras 4 y 5.
Task copy_395730_result_37e780(Guest &g) { return copy_395730_result(g, 0x0037E79Cu, 4u); }

// FUN_0037E850: copy_395730_result; a +0 y +4 van las palabras 2 y 3.
Task copy_395730_result_37e850(Guest &g) { return copy_395730_result(g, 0x0037E86Cu, 2u); }

// Comun a FUN_0035E120 y FUN_0035F460: si a0 no es 0, escribe la tabla `first` en +208 y llama a su metodo +16 (con a0
// como llego); despues escribe 0x4D0000-5888 en +208, llama a su metodo +16 con a0 y llama a destroy_array_00102030
// con a0+48, FUN_00223500, 80 y 2. Si la media palabra baja de a1 (con signo) es > 0, llama a operator_delete_00100400
// con a0. Devuelve a0.
Task two_tables_destroy_array_then_delete(Guest &g, std::uint32_t first, std::uint32_t back_first,
                                          std::uint32_t back_second, std::uint32_t back_array,
                                          std::uint32_t back_delete) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    const std::int16_t low = static_cast<std::int16_t>(c.r[a1].d[0] & 0xFFFFu);
    g.cycles(7);
    if (self != 0u) {
        li(c, v0, first);
        g.write32(base + 208u, first);
        const std::uint32_t target_first = g.read32(g.read32(base + 208u) + 16u);
        g.cycles(7);
        co_await g.invoke(target_first, back_first);
        g.cycles(2);
        li(c, v0, 0x004D0000u - 5888u);
        g.write32(base + 208u, 0x004D0000u - 5888u);
        const std::uint32_t target_second = g.read32(g.read32(base + 208u) + 16u);
        g.cycles(7);
        co_await g.invoke(target_second, back_second, self);
        g.cycles(6);
        co_await g.invoke(0x00102030u, back_array, base + 48u, 0x00223500u, 80u, 2u);
        c.r[v0].sd[0] = low;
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

// FUN_0035E120: two_tables_destroy_array_then_delete con la tabla 0x4D0000-6016.
Task two_tables_destroy_array_then_delete_35e120(Guest &g) {
    return two_tables_destroy_array_then_delete(g, 0x004D0000u - 6016u, 0x0035E158u, 0x0035E17Cu, 0x0035E194u,
                                                0x0035E1ACu);
}

// FUN_0035F460: two_tables_destroy_array_then_delete con la tabla 0x4D0000-5952.
Task two_tables_destroy_array_then_delete_35f460(Guest &g) {
    return two_tables_destroy_array_then_delete(g, 0x004D0000u - 5952u, 0x0035F498u, 0x0035F4BCu, 0x0035F4D4u,
                                                0x0035F4ECu);
}

// Comun a FUN_00360310 y FUN_00361110 (arman los objetos que destruyen FUN_0035E120 y FUN_0035F460): escribe
// 0x4D0000-5888 en +208, 0 en el byte +0, 1.0 en +4 y +16, 0 en +20, +28 y +32; llama a FUN_001020B0 con a0+48,
// FUN_00223550, FUN_00223500, 80 y 2; despues 0 en +24, 0.0 en +12 y +8, `table` en +208 y 0 en +224. Con `extra`
// (FUN_00361110) ademas 0 en +228 y +232 y 1 en el byte +236. Devuelve a0.
Task construct_with_array(Guest &g, std::uint32_t back, std::uint32_t table, bool extra) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    li(c, v1, 0x004D0000u - 5888u);
    g.write32(base + 208u, 0x004D0000u - 5888u);
    li(c, v0, 0x3F800000u);
    g.write8(base, 0u);
    g.write32(base + 4u, 0x3F800000u);
    g.write32(base + 16u, 0x3F800000u);
    g.write32(base + 20u, 0u);
    g.write32(base + 28u, 0u);
    g.write32(base + 32u, 0u);
    g.cycles(22);
    co_await g.invoke(0x001020B0u, back, base + 48u, 0x00223550u, 0x00223500u, 80u, 2u);
    c.f[0] = 0u;  // cvt.s.w de 0: 0.0
    g.write32(base + 24u, 0u);
    if (extra) {
        li(c, a0, table);
        li(c, v1, 1u);
    } else {
        li(c, v1, table);
    }
    c.r[v0].d[0] = self;
    g.write32(base + 12u, 0u);
    g.write32(base + 8u, 0u);
    g.write32(base + 208u, table);
    g.write32(base + 224u, 0u);
    if (extra) {
        g.write32(base + 228u, 0u);
        g.write32(base + 232u, 0u);
        g.write8(base + 236u, 1u);
        g.cycles(18);
    } else {
        g.cycles(14);
    }
    co_return c.r[v0].d[0];
}

// FUN_00360310: construct_with_array con la tabla 0x4D0000-6016.
Task construct_with_array_360310(Guest &g) { return construct_with_array(g, 0x00360368u, 0x004D0000u - 6016u, false); }

// FUN_00361110: construct_with_array con la tabla 0x4D0000-5952; ademas 0 en +228 y +232 y 1 en el byte +236.
Task construct_with_array_361110(Guest &g) { return construct_with_array(g, 0x00361168u, 0x004D0000u - 5952u, true); }

// FUN_003BDDE0: llama a FUN_00136ED0 con a1 = 1536; escribe 0x4C0000+14016/+14024/+14036 en +56/+20/+36 y luego
// 0x4D0000+4064/+4072/+4084 en los mismos; 0 en la media palabra +60, 0 en +64, -1 en +68 y 0 en +72, +76 y +80.
Task construct_3bdde0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    g.cycles(6);
    co_await g.invoke(0x00136ED0u, 0x003BDDF8u, self, 1536u);
    g.write32(base + 56u, 0x004C0000u + 14016u);
    g.write32(base + 20u, 0x004C0000u + 14024u);
    g.write32(base + 36u, 0x004C0000u + 14036u);
    g.write16(base + 60u, 0u);
    g.write32(base + 56u, 0x004D0000u + 4064u);
    g.write32(base + 20u, 0x004D0000u + 4072u);
    g.write32(base + 36u, 0x004D0000u + 4084u);
    g.write32(base + 64u, 0u);
    g.write32(base + 68u, 0xFFFFFFFFu);
    g.write32(base + 72u, 0u);
    g.write32(base + 76u, 0u);
    g.write32(base + 80u, 0u);
    li(c, a0, 0x004D0000u + 4084u);
    li(c, v1, 0xFFFFFFFFu);
    c.r[v0].d[0] = self;
    g.cycles(30);
    co_return c.r[v0].d[0];
}

// FUN_003C07E0: como FUN_003BDDE0 con 0x4D0000+4304/+4312/+4324; 0 en +64 y +68, 255 en +72, 0 en +76 y +80, 0 en el
// byte +84 y 0 en +88.
Task construct_3c07e0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    g.cycles(6);
    co_await g.invoke(0x00136ED0u, 0x003C07F8u, self, 1536u);
    g.write32(base + 56u, 0x004C0000u + 14016u);
    g.write32(base + 20u, 0x004C0000u + 14024u);
    g.write32(base + 36u, 0x004C0000u + 14036u);
    g.write16(base + 60u, 0u);
    g.write32(base + 56u, 0x004D0000u + 4304u);
    g.write32(base + 20u, 0x004D0000u + 4312u);
    g.write32(base + 36u, 0x004D0000u + 4324u);
    g.write32(base + 64u, 0u);
    g.write32(base + 68u, 0u);
    g.write32(base + 72u, 255u);
    g.write32(base + 76u, 0u);
    g.write32(base + 80u, 0u);
    g.write8(base + 84u, 0u);
    g.write32(base + 88u, 0u);
    li(c, a0, 0x004D0000u + 4324u);
    li(c, v1, 255u);
    c.r[v0].d[0] = self;
    g.cycles(32);
    co_return c.r[v0].d[0];
}

// FUN_0035AE30: calcula f12 = (palabra +56) + (float en 0x470000-5144) * (float en 0x510000+5904), por el
// acumulador. Si f12 no es menor que 1.0, deja f12 = 1.0, copia a +66 la media palabra (con signo) en +1156 del
// puntero +20 y escribe 3 en +52. Despues llama a FUN_0035B6C0 con a0 como llego.
Task clamp_then_call_35b6c0_35ae30(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = static_cast<std::uint32_t>(g.arg(0));
    li(c, v0, 0x00470000u);
    const std::uint32_t scale = g.read32(0x00470000u - 5144u);
    const std::uint32_t value = g.read32(base + 56u);
    li(c, v0, 0x00510000u);
    const std::uint32_t offset = g.read32(0x00510000u + 5904u);
    c.facc = fp::ee::add(c.fcr31, 0u, value);
    li(c, v0, 0x3F800000u);
    c.f[0] = 0x3F800000u;
    c.f[12] = fp::ee::madd(c.fcr31, c.facc, scale, offset);
    fpu_compare(c, fp::key(c.f[12]) < fp::key(c.f[0]));
    g.cycles(15);
    if (!(c.fcr31 & kFpuCondition)) {
        const std::uint32_t owner = g.read32(base + 20u);
        li(c, v0, 3u);
        c.f[12] = c.f[0];
        c.r[v1].sd[0] = static_cast<std::int16_t>(g.read16(owner + 1156u));
        g.write16(base + 66u, static_cast<std::uint16_t>(c.r[v1].w[0]));
        g.cycles(7);
        g.write32(base + 52u, 3u);
        co_await g.loop(0x0035AE6Cu);
    }
    g.cycles(2);
    co_await g.invoke(0x0035B6C0u, 0x0035AE74u);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_0025E370: segun la media palabra baja de a1 (con signo) llama con a0+2128 a FUN_0014C6E0 (0), FUN_0014C710 (1),
// FUN_0014C6B0 (2) o FUN_0014C680 (otro valor).
Task call_by_mode_25e370(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t target = static_cast<std::uint32_t>(g.arg(0)) + 2128u;
    const std::int16_t mode = static_cast<std::int16_t>(c.r[a1].d[0] & 0xFFFFu);
    c.r[v1].sd[0] = mode;
    g.cycles(5);
    if (mode == 0) {
        g.cycles(2);
        co_await g.invoke(0x0014C6E0u, 0x0025E3C4u, target);
        g.cycles(2);
        co_await g.loop(0x0025E3B4u);
    } else {
        li(c, v0, 1u);
        g.cycles(3);
        if (mode == 1) {
            g.cycles(2);
            co_await g.invoke(0x0014C710u, 0x0025E3D4u, target);
            g.cycles(2);
            co_await g.loop(0x0025E3B4u);
        } else {
            li(c, v0, 2u);
            g.cycles(3);
            g.cycles(2);
            if (mode == 2) {
                co_await g.invoke(0x0014C6B0u, 0x0025E3A4u, target);
                g.cycles(2);
            } else {
                co_await g.invoke(0x0014C680u, 0x0025E3B4u, target);
            }
        }
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_00222450: llama a FUN_002B4BD0 con a0+16, inicializa campos de a0 (+0 = 255; +408 y +412 = 100.0f; +420 y +424
// = 1.0f; el resto de +2..+433 que toca, en 0) y llama a FUN_002B49A0 con a0+16 y a1 = 255. Devuelve a0.
Task init_then_call_2b49a0_222450(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    g.cycles(6);
    co_await g.invoke(0x002B4BD0u, 0x00222468u, base + 16u);
    for (std::uint32_t i = 428u; i <= 433u; ++i) g.write8(base + i, 0u);
    li(c, a1, 255u);
    li(c, v1, 0x42C80000u);
    li(c, v0, 0x3F800000u);
    g.write16(base, 255u);
    g.write16(base + 2u, 0u);
    g.write32(base + 4u, 0u);
    g.write16(base + 8u, 0u);
    g.write16(base + 10u, 0u);
    g.write16(base + 400u, 0u);
    g.write16(base + 402u, 0u);
    g.write16(base + 404u, 0u);
    g.write32(base + 412u, 0x42C80000u);
    g.write32(base + 408u, 0x42C80000u);
    g.write32(base + 416u, 0u);
    g.write32(base + 420u, 0x3F800000u);
    g.write32(base + 424u, 0x3F800000u);
    for (std::uint32_t i = 428u; i <= 433u; ++i) g.write8(base + i, 0u);
    g.cycles(30);
    co_await g.invoke(0x002B49A0u, 0x002224E0u, base + 16u);
    c.r[v0].d[0] = self;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_00393810 (memory_card_load_file_00393810): llama a FUN_003AE550 con a0+60; con el objeto en +1208 y su tabla
// en +1224 llama al metodo +12 (a1 = 8265) y al metodo +32; pide operator_new_array_00100480 con lo que devolvio
// este ultimo y guarda el puntero en +1244; llama al metodo +20 con (+1208, +1244, 0, 0). Despues escribe 0 en +1268,
// 0xFFFF en las medias palabras +1272, +1274, +1276 y +1284 y 0 en +1286, +1288 y +0.
Task memory_card_load_file_00393810(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = static_cast<std::uint32_t>(g.arg(0));
    const std::uint32_t object = base + 1208u;
    g.cycles(6);
    co_await g.invoke(0x003AE550u, 0x00393828u, base + 60u);
    const std::uint32_t method12 = g.read32(g.read32(base + 1224u) + 12u);
    g.cycles(5);
    co_await g.invoke(method12, 0x0039383Cu, object, 8265u);
    const std::uint32_t method32 = g.read32(g.read32(base + 1224u) + 32u);
    g.cycles(4);
    co_await g.invoke(method32, 0x0039384Cu, object);
    g.cycles(2);
    co_await g.invoke(0x00100480u, 0x00393854u, c.r[v0].d[0]);
    g.write32(base + 1244u, c.r[v0].w[0]);
    const std::uint32_t method20 = g.read32(g.read32(base + 1224u) + 20u);
    const std::uint32_t buffer = g.read32(base + 1244u);
    g.cycles(8);
    co_await g.invoke(method20, 0x00393874u, object, buffer, 0u, 0u);
    g.write32(base + 1268u, 0u);
    c.r[v1].d[0] = 0xFFFFu;
    g.write16(base + 1284u, 0xFFFFu);
    g.write16(base + 1276u, 0xFFFFu);
    g.write16(base + 1274u, 0xFFFFu);
    g.write16(base + 1272u, 0xFFFFu);
    g.write16(base + 1286u, 0u);
    g.write16(base + 1288u, 0u);
    g.write16(base, 0u);
    g.cycles(13);
    co_return c.r[v0].d[0];
}

// FUN_00393770: libera con operator_delete_00100400 los punteros +1260 y +1256, y con operator_delete_array_00100380
// el +1244, dejandolos en 0. Si +1248 no es 0 llama a su metodo +44 (tabla en +56) con a1 = 1 y lo pone en 0. Si el
// byte +1290 es 0 y +1252 no es 0, llama a su metodo +156 (tabla en +768) con a1 = 1. Deja +1290 y +1252 en 0.
Task release_buffers_393770(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = static_cast<std::uint32_t>(g.arg(0));
    g.cycles(6);
    co_await g.invoke(0x00100400u, 0x00393788u, g.read32(base + 1260u));
    g.write32(base + 1260u, 0u);
    const std::uint32_t first = g.read32(base + 1248u);
    li(c, a0, first);
    g.cycles(4);
    if (first != 0u) {
        const std::uint32_t method = g.read32(g.read32(first + 56u) + 44u);
        g.cycles(4);
        co_await g.invoke(method, 0x003937A8u, first, 1u);
    }
    g.write32(base + 1248u, 0u);
    g.cycles(3);
    co_await g.invoke(0x00100400u, 0x003937B4u, g.read32(base + 1256u));
    g.write32(base + 1256u, 0u);
    c.r[v0].d[0] = g.read8(base + 1290u);
    g.cycles(4);
    if (c.r[v0].d[0] == 0u) {
        const std::uint32_t second = g.read32(base + 1252u);
        li(c, a0, second);
        g.cycles(3);
        if (second != 0u) {
            const std::uint32_t method = g.read32(g.read32(second + 768u) + 156u);
            g.cycles(4);
            co_await g.invoke(method, 0x003937E0u, second, 1u);
        }
        g.write32(base + 1252u, 0u);
        g.cycles(1);
    }
    g.write8(base + 1290u, 0u);
    g.write32(base + 1252u, 0u);
    g.cycles(4);
    co_await g.invoke(0x00100380u, 0x003937F4u, g.read32(base + 1244u));
    g.write32(base + 1244u, 0u);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_00258110: con a0 llama a FUN_002582B0 (f12 = f13 = 0), FUN_00258270 (f12 = f13 = 0), FUN_00258240 (f12 = el
// f12 de entrada, f13 = 0), FUN_00258230 (f12 = 0), FUN_00258220 (f12 = el f13 de entrada) y FUN_002581D0 (a1 = 1).
// Despues guarda a1 en la media palabra +2 y en +84, 0 en el byte +80, 1 en el byte +81 y los f12 y f13 de entrada
// en +88 y +92.
Task call_setters_258110(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    const std::uint32_t value = static_cast<std::uint32_t>(c.r[a1].d[0]);
    const std::uint32_t x = c.f[12];
    const std::uint32_t y = c.f[13];
    c.f[12] = 0u;
    g.cycles(14);
    c.f[13] = c.f[12];
    co_await g.invoke(0x002582B0u, 0x00258148u);
    c.f[12] = 0u;
    c.r[a0].d[0] = self;
    g.cycles(4);
    c.f[13] = c.f[12];
    co_await g.invoke(0x00258270u, 0x00258158u);
    c.f[13] = 0u;
    c.r[a0].d[0] = self;
    g.cycles(4);
    c.f[12] = x;
    co_await g.invoke(0x00258240u, 0x00258168u);
    c.f[12] = 0u;
    g.cycles(3);
    c.r[a0].d[0] = self;
    co_await g.invoke(0x00258230u, 0x00258174u);
    c.r[a0].d[0] = self;
    g.cycles(3);
    c.f[12] = y;
    co_await g.invoke(0x00258220u, 0x00258180u);
    c.r[a0].d[0] = self;
    g.cycles(3);
    li(c, a1, 1u);
    co_await g.invoke(0x002581D0u, 0x0025818Cu);
    g.write16(base + 2u, static_cast<std::uint16_t>(value));
    li(c, v1, 1u);
    g.write8(base + 80u, 0u);
    g.write8(base + 81u, 1u);
    g.write32(base + 84u, value);
    g.write32(base + 88u, x);
    g.write32(base + 92u, y);
    g.cycles(14);
    co_return c.r[v0].d[0];
}

// FUN_0025B060: si el puntero +864 no es 0 llama a su metodo +112 (tabla en +8). Escribe 0 en el byte +56 y 1 en +48;
// llama al metodo +112 de la tabla +88 con (a0+80, a1) y al de la tabla +472 con (a0+464, a1); despues llama con a1 = 1
// al metodo +28 (tabla en +16) de los punteros +92 y +476.
Task call_methods_25b060(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = static_cast<std::uint32_t>(g.arg(0));
    const std::uint64_t value = c.r[a1].d[0];
    const std::uint32_t child = g.read32(base + 864u);
    li(c, a0, child);
    g.cycles(8);
    if (child != 0u) {
        const std::uint32_t method = g.read32(g.read32(child + 8u) + 112u);
        g.cycles(4);
        co_await g.invoke(method, 0x0025B090u);
    }
    g.write8(base + 56u, 0u);
    li(c, v0, 1u);
    g.write32(base + 48u, 1u);
    li(c, a0, base + 80u);
    const std::uint32_t method80 = g.read32(g.read32(base + 88u) + 112u);
    g.cycles(8);
    c.r[a1].d[0] = value;
    co_await g.invoke(method80, 0x0025B0B0u);
    const std::uint32_t method464 = g.read32(g.read32(base + 472u) + 112u);
    c.r[a1].d[0] = value;
    g.cycles(5);
    li(c, a0, base + 464u);
    co_await g.invoke(method464, 0x0025B0C4u);
    const std::uint32_t first = g.read32(base + 92u);
    const std::uint32_t method_first = g.read32(g.read32(first + 16u) + 28u);
    g.cycles(5);
    co_await g.invoke(method_first, 0x0025B0D8u, first, 1u);
    const std::uint32_t second = g.read32(base + 476u);
    const std::uint32_t method_second = g.read32(g.read32(second + 16u) + 28u);
    g.cycles(5);
    co_await g.invoke(method_second, 0x0025B0ECu, second, 1u);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_0036E6B0: escribe 2 en +0 y 0 en +4. Llama al metodo +132 (tabla en +56) del puntero +96 del objeto +12; suma
// 8.0 al float que apunta lo que devolvio y lo guarda en +48 del objeto +8. Llama al metodo +36 (tabla en +24) del
// objeto +8 con a0 = objeto+16 y a get_game_001363C0; con el puntero +8 de lo que devolvio (mas 672 si no es 0) en a1 llama
// al metodo +172 (tabla en +768) del objeto +8.
Task set_state_2_then_call_methods_36e6b0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = static_cast<std::uint32_t>(g.arg(0));
    li(c, v0, 2u);
    g.write32(base, 2u);
    g.write32(base + 4u, 0u);
    li(c, v0, g.read32(base + 12u));
    const std::uint32_t inner = g.read32(c.r[v0].w[0] + 96u);
    const std::uint32_t method132 = g.read32(g.read32(inner + 56u) + 132u);
    g.cycles(13);
    co_await g.invoke(method132, 0x0036E6E4u, inner);
    const std::uint32_t sum = fp::ee::add(c.fcr31, 0x41000000u, g.read32(c.r[v0].w[0]));
    c.f[0] = sum;
    g.write32(g.read32(base + 8u) + 48u, sum);
    const std::uint32_t object = g.read32(base + 8u);
    li(c, v0, object);
    const std::uint32_t method36 = g.read32(g.read32(object + 24u) + 36u);
    g.cycles(11);
    co_await g.invoke(method36, 0x0036E710u, object + 16u);
    g.cycles(2);
    co_await g.invoke(0x001363C0u, 0x0036E718u);
    li(c, a1, g.read32(c.r[v0].w[0] + 8u));
    g.cycles(3);
    if (c.r[a1].d[0] != 0u) {
        li(c, a1, c.r[a1].w[0] + 672u);
        g.cycles(1);
    }
    const std::uint32_t target = g.read32(base + 8u);
    li(c, a0, target);
    const std::uint32_t method172 = g.read32(g.read32(target + 768u) + 172u);
    g.cycles(5);
    co_await g.invoke(method172, 0x0036E73Cu);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_003C0320: pide 40 bytes a operator_new_00100590 y, si no es 0, pone en 0 sus 10 palabras; guarda el puntero en
// +68 y pone en 0 su +32. Llama a FUN_003BF9F0 con (puntero +68, a1, a2, a3, palabra +80). Despues pone en 0 +88 y el
// byte +84.
Task new_block_then_call_3bf9f0_3c0320(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = static_cast<std::uint32_t>(g.arg(0));
    const std::uint64_t arg1 = c.r[a1].d[0];
    const std::uint64_t arg2 = c.r[a2].d[0];
    const std::uint64_t arg3 = c.r[a3].d[0];
    g.cycles(12);
    co_await g.invoke(0x00100590u, 0x003C0350u, 40u);
    g.cycles(2);
    if (c.r[v0].d[0] != 0u) {
        const std::uint32_t block = c.r[v0].w[0];
        for (std::uint32_t i = 0u; i < 40u; i += 4u) g.write32(block + i, 0u);
        g.cycles(11);
        co_await g.loop(0x003C0358u);
    }
    g.write32(base + 68u, c.r[v0].w[0]);
    c.r[a1].d[0] = arg1;
    li(c, v0, g.read32(base + 68u));
    c.r[a2].d[0] = arg2;
    g.write32(c.r[v0].w[0] + 32u, 0u);
    li(c, a0, g.read32(base + 68u));
    li(c, t0, g.read32(base + 80u));
    g.cycles(9);
    c.r[a3].d[0] = arg3;
    co_await g.invoke(0x003BF9F0u, 0x003C037Cu);
    g.write32(base + 88u, 0u);
    g.cycles(3);
    g.write8(base + 84u, 0u);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// Comun a FUN_00221930 y FUN_002219F0: arma en sp+48 un pedido con file_request_construct_00154D40, escribe
// 0x4C0000-22960 en sp+64, pone en 0 sp+68..76 y las medias palabras sp+80 y sp+82, y llama a FUN_00153FE0 con
// (sp+48, palabra +0 de a0). Toma la entrada = palabra en (palabra sp+68) + 4 * (media palabra baja de a1) mas la palabra
// sp+72. Vuelve a escribir 0x4C0000-22960 en sp+64, llama a FUN_00154110 y a file_request_destruct_00154CD0 (a1 = 0)
// con sp+48. Devuelve la entrada, o con `read_half` (002219F0) la media palabra que apunta.
Task file_request_entry(Guest &g, std::uint32_t back_construct, std::uint32_t back_load, std::uint32_t join,
                        std::uint32_t back_release, std::uint32_t back_destruct, bool read_half) {
    Cpu &c = *g.c;
    const std::uint32_t base = static_cast<std::uint32_t>(g.arg(0));
    const std::uint64_t index = c.r[a1].d[0];
    const std::uint32_t frame = c.r[sp].w[0];
    const std::uint32_t table = 0x004C0000u - 22960u;
    g.cycles(8);
    co_await g.invoke(0x00154D40u, back_construct, frame + 48u);
    li(c, a1, g.read32(base));
    li(c, v0, table);
    li(c, a0, frame + 48u);
    g.write32(frame + 68u, 0u);
    g.write32(frame + 72u, 0u);
    g.write32(frame + 76u, 0u);
    g.write16(frame + 80u, 0u);
    g.write16(frame + 82u, 0u);
    g.cycles(12);
    g.write32(frame + 64u, table);
    co_await g.invoke(0x00153FE0u, back_load);
    const std::uint32_t offset = static_cast<std::uint32_t>(index & 0xFFFFu) << 2;
    li(c, a0, offset);
    li(c, v0, g.read32(frame + 72u));
    li(c, v1, g.read32(g.read32(frame + 68u) + offset));
    g.cycles(8);
    const std::uint64_t entry = word(c.r[v0].w[0] + c.r[v1].w[0]);
    li(c, a0, frame + 48u);
    li(c, v0, table);
    g.cycles(5);
    g.write32(frame + 64u, table);
    co_await g.invoke(0x00154110u, back_release);
    g.cycles(3);
    co_await g.invoke(0x00154CD0u, back_destruct, frame + 48u, 0u);
    g.cycles(2);
    co_await g.loop(join);
    g.cycles(2);
    c.r[v0].d[0] = read_half ? g.read16(static_cast<std::uint32_t>(entry)) : entry;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_00221930: file_request_entry; devuelve la entrada.
Task file_request_entry_221930(Guest &g) {
    return file_request_entry(g, 0x00221950u, 0x00221980u, 0x002219A0u, 0x002219BCu, 0x002219C8u, false);
}

// FUN_002219F0: file_request_entry; devuelve la media palabra de la entrada.
Task file_request_entry_2219f0(Guest &g) {
    return file_request_entry(g, 0x00221A10u, 0x00221A40u, 0x00221A60u, 0x00221A7Cu, 0x00221A88u, true);
}

// FUN_0025BC70: llama a destroy_new_array_00101F90 con (puntero +864, 0x150000-16208) y pone en 0 +864 y +68. Si el byte +848 no es
// 0 lo pone en 0 y deja +72 en 0; si es 0 y +72 no es 0, llama a su metodo +8 (tabla en +12) con a1 = 1 y deja +72 en
// 0. Si +76 no es 0 llama a su metodo +8 (tabla en +60) con a1 = 1; deja +76 en 0.
Task release_children_25bc70(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = static_cast<std::uint32_t>(g.arg(0));
    g.cycles(8);
    co_await g.invoke(0x00101F90u, 0x0025BC90u, g.read32(base + 864u), 0x00150000u - 16208u);
    g.write32(base + 864u, 0u);
    g.write32(base + 68u, 0u);
    c.r[v1].d[0] = g.read8(base + 848u);
    g.cycles(5);
    if (c.r[v1].d[0] != 0u) {
        g.write32(base + 72u, 0u);
        g.cycles(3);
        g.write8(base + 848u, 0u);
        co_await g.loop(0x0025BCC4u);
    } else {
        const std::uint32_t first = g.read32(base + 72u);
        li(c, a0, first);
        g.cycles(3);
        if (first != 0u) {
            const std::uint32_t method = g.read32(g.read32(first + 12u) + 8u);
            g.cycles(4);
            co_await g.invoke(method, 0x0025BCC0u, first, 1u);
        }
        g.write32(base + 72u, 0u);
        g.cycles(1);
    }
    const std::uint32_t second = g.read32(base + 76u);
    li(c, a0, second);
    g.cycles(3);
    if (second != 0u) {
        const std::uint32_t method = g.read32(g.read32(second + 60u) + 8u);
        g.cycles(4);
        co_await g.invoke(method, 0x0025BCE0u, second, 1u);
    }
    g.cycles(2);
    g.write32(base + 76u, 0u);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_003574C0: pide 112 bytes a operator_new_00100590; si no es 0 llama a FUN_00317520 con (bloque, 0, 512), escribe
// 0x4D0000-6976 en +4, 0 en +64..+88, 128 en los bytes +92..+95 y 0 en los bytes +100, +101 y en +104. Guarda el bloque
// en +176 de a0, llama a maybe_CreateMenuResources (0x00356880) con el y devuelve 1.
Task new_block_then_call_356880_3574c0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = static_cast<std::uint32_t>(g.arg(0));
    g.cycles(7);
    co_await g.invoke(0x00100590u, 0x003574DCu, 112u);
    g.cycles(2);
    const std::uint64_t block = c.r[v0].d[0];
    if (block != 0u) {
        const std::uint32_t at = static_cast<std::uint32_t>(block);
        c.r[a0].d[0] = block;
        g.cycles(4);
        co_await g.invoke(0x00317520u, 0x00357508u, block, 0u, 512u);
        li(c, v1, 0x004D0000u - 6976u);
        li(c, v0, 128u);
        g.write32(at + 4u, 0x004D0000u - 6976u);
        for (std::uint32_t i = 64u; i <= 88u; i += 4u) g.write32(at + i, 0u);
        for (std::uint32_t i = 92u; i <= 95u; ++i) g.write8(at + i, 128u);
        g.write8(at + 100u, 0u);
        g.write8(at + 101u, 0u);
        g.cycles(19);
        g.write32(at + 104u, 0u);
        co_await g.loop(0x003574E4u);
    }
    g.write32(base + 176u, static_cast<std::uint32_t>(block));
    g.cycles(3);
    co_await g.invoke(0x00356880u, 0x003574F0u, g.read32(base + 176u));
    g.cycles(2);
    li(c, v0, 1u);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// Escribe en +56, +20 y +36 de `base` las tablas 0x4C0000+14016, +14024 y +14036 y llama a task_destruct_00136DC0 con
// (base, 0). La usan varias Tasks de este archivo, directamente o via tables_call_then_destruct.
// No es corrutina: devuelve la llamada para que la Task que la usa la espere con co_await.
static auto task_base_tables_then_destruct(Guest &g, std::uint64_t self, std::uint32_t cycles, std::uint32_t back) {
    Cpu &c = *g.c;
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    li(c, v1, 0x004C0000u + 14024u);
    g.write32(base + 56u, 0x004C0000u + 14016u);
    c.r[a0].d[0] = self;
    g.write32(base + 20u, 0x004C0000u + 14024u);
    li(c, v0, 0x004C0000u + 14036u);
    c.r[a1].d[0] = 0u;
    g.cycles(cycles);
    g.write32(base + 36u, 0x004C0000u + 14036u);
    return g.invoke(0x00136DC0u, back);
}

// Comun a FUN_00220EF0, FUN_002B6450, FUN_0037D4B0 y FUN_00385BB0: si a0 no es 0, escribe las tablas `t56`, `t20` y
// `t36` en +56, +20 y +36 y llama a `target` con a0; despues task_base_tables_then_destruct. Si la media palabra baja
// de a1 (con signo) es > 0, llama a operator_delete_00100400 con a0. Devuelve a0.
Task tables_call_then_destruct(Guest &g, std::uint32_t t56, std::uint32_t t20, std::uint32_t t36, std::uint32_t target,
                               std::uint32_t back_call, std::uint32_t back_destruct, std::uint32_t back_delete) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    const std::uint64_t flag = c.r[a1].d[0];
    g.cycles(7);
    if (self != 0u) {
        li(c, v1, t20);
        g.write32(base + 56u, t56);
        g.write32(base + 20u, t20);
        li(c, v0, t36);
        g.cycles(10);
        g.write32(base + 36u, t36);
        co_await g.invoke(target, back_call);
        g.cycles(2);
        co_await task_base_tables_then_destruct(g, self, 12u, back_destruct);
        c.r[v0].sd[0] = static_cast<std::int16_t>(flag & 0xFFFFu);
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

// FUN_00220EF0: tables_call_then_destruct con tablas 0x4C0000+13920, +13928 y +13940 y FUN_00222860.
Task tables_call_then_destruct_220ef0(Guest &g) {
    return tables_call_then_destruct(g, 0x004C0000u + 13920u, 0x004C0000u + 13928u, 0x004C0000u + 13940u, 0x00222860u,
                                     0x00220F34u, 0x00220F6Cu, 0x00220F84u);
}

// FUN_002B6450: tables_call_then_destruct con tablas 0x4D0000-6560, -6552 y -6540 y maybe_ReleaseHeldObject
// (0x00357DB0).
Task tables_call_then_destruct_2b6450(Guest &g) {
    return tables_call_then_destruct(g, 0x004D0000u - 6560u, 0x004D0000u - 6552u, 0x004D0000u - 6540u, 0x00357DB0u,
                                     0x002B6494u, 0x002B64CCu, 0x002B64E4u);
}

// FUN_002B5CF0: si a0 no es 0, escribe las tablas 0x4D0000-17744, -17736 y -17724 en +56, +20 y +36, pone en 0 +64 y
// sigue con task_base_tables_then_destruct. Si la media palabra baja de a1 (con signo) es > 0, llama a
// operator_delete_00100400 con a0. Devuelve a0.
Task tables_then_destruct_2b5cf0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    const std::uint64_t flag = c.r[a1].d[0];
    g.cycles(7);
    if (self != 0u) {
        li(c, v1, 0x004D0000u - 17736u);
        g.write32(base + 56u, 0x004D0000u - 17744u);
        g.write32(base + 20u, 0x004D0000u - 17736u);
        li(c, v0, 0x004D0000u - 17724u);
        g.write32(base + 36u, 0x004D0000u - 17724u);
        g.cycles(11);
        g.write32(base + 64u, 0u);
        co_await task_base_tables_then_destruct(g, self, 11u, 0x002B5D64u);
        c.r[v0].sd[0] = static_cast<std::int16_t>(flag & 0xFFFFu);
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            co_await g.invoke(0x00100400u, 0x002B5D7Cu, self);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_0025E240: si la media palabra baja de a1 (con signo) no es 0, escribe a0+40 en +0 y llama a
// task_construct_00136ED0 con (a0+40, 1536). Escribe 0x4D0000-24816 en +36 y, en el objeto que apunta +0, las tablas
// 0x4D0000-24792, -24784 y -24772 en +56, +20 y +36 y la distancia de ese objeto a a0+40 en +60. Pone en 0 +8, el
// byte +12, +16, +20 y la media palabra +32. Devuelve a0.
Task construct_25e240(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    c.r[v0].sd[0] = static_cast<std::int16_t>(c.r[a1].d[0] & 0xFFFFu);
    g.cycles(7);
    if (c.r[v0].d[0] != 0u) {
        g.cycles(4);
        g.write32(base, base + 40u);
        co_await g.invoke(0x00136ED0u, 0x0025E2D4u, base + 40u, 1536u);
        g.cycles(2);
        co_await g.loop(0x0025E25Cu);
    }
    li(c, a3, 0x004D0000u - 24792u);
    li(c, a2, 0x004D0000u - 24784u);
    li(c, a1, 0x004D0000u - 24772u);
    g.write32(base + 36u, 0x004D0000u - 24816u);
    g.write32(g.read32(base) + 56u, 0x004D0000u - 24792u);
    g.write32(g.read32(base) + 20u, 0x004D0000u - 24784u);
    g.write32(g.read32(base) + 36u, 0x004D0000u - 24772u);
    const std::uint32_t inner = g.read32(base);
    li(c, a0, inner);
    li(c, v1, base + 40u - inner);
    g.write32(inner + 60u, base + 40u - inner);
    g.write32(base + 8u, 0u);
    g.write8(base + 12u, 0u);
    g.write32(base + 16u, 0u);
    g.write32(base + 20u, 0u);
    g.cycles(26);
    g.write16(base + 32u, 0u);
    c.r[v0].d[0] = self;
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_003AF3A0: pide 52 bytes a operator_new_00100590; si no es 0 escribe 0 en +0, +8, +16, +32 y +36 y en el byte +4,
// 0x4D0000+2624 en +12, a1 en +20, a2 en +24, el f13 de entrada en +28, el f12 de entrada en +40 y 1.0f en +44. Llama a
// FUN_003AF750 con (a0, bloque).
Task new_block_then_call_3af750_3af3a0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t arg1 = static_cast<std::uint32_t>(c.r[a1].d[0]);
    const std::uint32_t arg2 = static_cast<std::uint32_t>(c.r[a2].d[0]);
    const std::uint32_t x = c.f[12];
    const std::uint32_t y = c.f[13];
    g.cycles(14);
    co_await g.invoke(0x00100590u, 0x003AF3D8u, 52u);
    g.cycles(2);
    if (c.r[v0].d[0] != 0u) {
        const std::uint32_t block = c.r[v0].w[0];
        li(c, a0, 0x004D0000u + 2624u);
        g.write32(block + 12u, 0x004D0000u + 2592u);
        g.write32(block, 0u);
        li(c, v1, 0x3F800000u);
        g.write8(block + 4u, 0u);
        g.write32(block + 8u, 0u);
        g.write32(block + 12u, 0x004D0000u + 2624u);
        g.write32(block + 16u, 0u);
        g.write32(block + 20u, arg1);
        g.write32(block + 24u, arg2);
        g.write32(block + 28u, y);
        g.write32(block + 32u, 0u);
        g.write32(block + 36u, 0u);
        g.write32(block + 40u, x);
        g.cycles(19);
        g.write32(block + 44u, 0x3F800000u);
        co_await g.loop(0x003AF3E0u);
    }
    c.r[a0].d[0] = self;
    g.cycles(3);
    c.r[a1].d[0] = c.r[v0].d[0];
    co_await g.invoke(0x003AF750u, 0x003AF3ECu);
    g.cycles(9);
    co_return c.r[v0].d[0];
}

// FUN_002B63C0: segun la media palabra +0: con 0 llama a task_add_child_00137320 con (a0, palabra +68), la incrementa
// y pone en 0 la media palabra +60; con 1, si la palabra +48 del objeto +68 es 4, llama al metodo +44 (tabla en +56)
// de ese objeto si no es 0, pone en 0 +68 y llama a FUN_00136940 con a0. Con otro valor no hace nada.
Task step_by_state_2b63c0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    li(c, a1, 1u);
    c.r[v1].d[0] = g.read16(base);
    g.cycles(7);
    if (c.r[v1].d[0] != 1u) {
        g.cycles(2);
        if (c.r[v1].d[0] != 0u) {
            g.cycles(5);
            co_return c.r[v0].d[0];
        }
        g.cycles(2);
        co_await g.invoke(0x00137320u, 0x002B63F4u, self, g.read32(base + 68u));
        li(c, v1, g.read16(base) + 1u);
        g.write16(base, static_cast<std::uint16_t>(c.r[v1].w[0]));
        g.cycles(5);
        g.write16(base + 60u, 0u);
    } else {
        const std::uint32_t child = g.read32(base + 68u);
        li(c, a0, child);
        li(c, v1, 4u);
        li(c, a2, g.read32(child + 48u));
        g.cycles(5);
        if (c.r[a2].d[0] == 4u) {
            g.cycles(2);
            if (child != 0u) {
                const std::uint32_t method = g.read32(g.read32(child + 56u) + 44u);
                g.cycles(4);
                co_await g.invoke(method, 0x002B6434u);
            }
            c.r[a0].d[0] = self;
            g.cycles(3);
            g.write32(base + 68u, 0u);
            co_await g.invoke(0x00136940u, 0x002B6440u);
        }
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_0037EA00: guarda a1 (byte) en +88 y a2 en +92; si el byte +88 no es 0 llama a FUN_003BF1F0 con la palabra +80
// del objeto global en gp-28596. Devuelve 1.
Task store_flag_then_call_3bf1f0_37ea00(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = c.r[a0].w[0];
    g.write8(base + 88u, static_cast<std::uint8_t>(c.r[a1].w[0]));
    g.write32(base + 92u, c.r[a2].w[0]);
    c.r[v0].d[0] = g.read8(base + 88u);
    g.cycles(7);
    if (c.r[v0].d[0] != 0u) {
        set32(c.r[v0], g.read32(c.r[gp].w[0] - 28596u));
        g.cycles(3);
        co_await g.invoke(0x003BF1F0u, 0x0037EA30u, g.read32(c.r[v0].w[0] + 80u));
        g.cycles(2);
        co_await g.loop(0x0037EA1Cu);
    }
    g.cycles(2);
    set32(c.r[v0], 1u);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_003AF4E0: arma en la pila dos vectores de 4 floats (f12 x3 y 1.0; f13 x3 y 1.0), pasa f14 en f12 y llama a
// FUN_003AF530 con (a0, a1, &vector_f12, &vector_f13) y t0 = a2.
Task build_vectors_then_call_3af530_3af4e0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t sp_ = c.r[sp].w[0];
    c.r[t0].d[0] = c.r[a2].d[0];
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x3F800000u);
    g.write32(sp_ + 32u, c.f[12]);
    g.write32(sp_ + 44u, c.r[v0].w[0]);
    g.write32(sp_ + 36u, c.f[12]);
    g.write32(sp_ + 28u, c.r[v0].w[0]);
    g.write32(sp_ + 40u, c.f[12]);
    set32(c.r[a2], sp_ + 32u);
    c.f[12] = c.f[14];
    set32(c.r[a3], sp_ + 16u);
    g.write32(sp_ + 16u, c.f[13]);
    g.write32(sp_ + 20u, c.f[13]);
    g.cycles(16);
    g.write32(sp_ + 24u, c.f[13]);
    co_await g.invoke(0x003AF530u, 0x003AF520u);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_003B1740: suma f12 al float +32 y lo limita al float +44; guarda f13 en +40 y llama a FUN_003B1530.
Task add_clamp_then_call_3b1530_3b1740(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = c.r[a0].w[0];
    c.f[0] = fp::ee::add(c.fcr31, g.read32(base + 32u), c.f[12]);
    g.write32(base + 32u, c.f[0]);
    const std::uint32_t limit = g.read32(base + 44u);
    c.f[0] = g.read32(base + 32u);
    fpu_compare(c, fp::key(c.f[0]) <= fp::key(limit));
    g.cycles(10);
    if (!(c.fcr31 & kFpuCondition)) {
        g.cycles(2);
        g.write32(base + 32u, limit);
        co_await g.loop(0x003B1768u);
    }
    g.cycles(2);
    g.write32(base + 40u, c.f[13]);
    co_await g.invoke(0x003B1530u, 0x003B1770u);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_003AFA00: si la palabra +424 es 0 la llena con la palabra +8 de lo que devuelve get_game_001363C0; despues llama a
// FUN_0014B9A0 con (a0, palabra +424 + 672), o (a0, 0) si la palabra +424 es 0.
Task fill_424_then_call_14b9a0_3afa00(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    li(c, v0, g.read32(base + 424u));
    g.cycles(6);
    if (c.r[v0].d[0] == 0u) {
        g.cycles(2);
        const std::uint64_t got = co_await g.invoke(0x001363C0u, 0x003AFA40u);
        li(c, v0, g.read32(static_cast<std::uint32_t>(got) + 8u));
        g.cycles(3);
        g.write32(base + 424u, c.r[v0].w[0]);
        co_await g.loop(0x003AFA18u);
    }
    std::uint32_t target = g.read32(base + 424u);
    g.cycles(3);
    if (target != 0u) {
        target += 672u;
        g.cycles(1);
    }
    g.cycles(2);
    co_await g.invoke(0x0014B9A0u, 0x003AFA30u, self, target);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_003600D0: con el objeto en +224 guarda en su float +416 el valor (6.0 + float +32 del objeto) + 0x3F8F5C29 *
// (float apuntado por la palabra +32 de a0) y llama al metodo +36 (tabla en +392) con el objeto + 384.
Task store_416_then_call_method_3600d0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = c.r[a0].w[0];
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x3F8F0000u);
    c.r[v1].d[0] = c.r[v0].d[0] | 23593ull;
    const std::uint32_t object = g.read32(base + 224u);
    li(c, a2, object);
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x40C00000u);
    li(c, a1, g.read32(base + 32u));
    const std::uint32_t factor = c.r[v1].w[0];
    const std::uint32_t sum = fp::ee::add(c.fcr31, 0x40C00000u, g.read32(object + 32u));
    c.facc = fp::ee::add(c.fcr31, 0u, sum);
    c.f[0] = fp::ee::madd(c.fcr31, c.facc, factor, g.read32(c.r[a1].w[0]));
    g.write32(object + 416u, c.f[0]);
    li(c, v0, g.read32(base + 224u));
    const std::uint32_t method = g.read32(g.read32(c.r[v0].w[0] + 392u) + 36u);
    g.cycles(21);
    co_await g.invoke(method, 0x00360124u, c.r[v0].w[0] + 384u);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_00361E70, FUN_00361F20, FUN_00361FD0, FUN_00362080, FUN_00362130: si a0 no es 0 escribe la tabla 0x4D0000 + `table`
// en +16 y llama a su metodo +24; despues escribe la tabla 0x4D0000-6064 en +16, llama al metodo +44 (tabla en +56) del
// objeto +4 con a1 = 1 si no es 0 y pone en 0 +4, +8 y +12. Si la media palabra baja de a1 es mayor que 0 llama a
// operator_delete_00100400 con a0. Devuelve a0.
Task set_table_release_then_delete(Guest &g, std::int32_t table, std::uint32_t back_method, std::uint32_t back_release,
                                   std::uint32_t back_delete) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint64_t flags = c.r[a1].d[0];
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    g.cycles(7);
    if (self != 0u) {
        li(c, v0, 0x004D0000u + static_cast<std::uint32_t>(table));
        g.write32(base + 16u, c.r[v0].w[0]);
        const std::uint32_t method = g.read32(g.read32(base + 16u) + 24u);
        g.cycles(7);
        co_await g.invoke(method, back_method);
        g.cycles(2);
        li(c, v0, 0x004D0000u - 6064u);
        g.write32(base + 16u, c.r[v0].w[0]);
        li(c, a0, g.read32(base + 4u));
        g.cycles(6);
        if (c.r[a0].d[0] != 0u) {
            const std::uint32_t release = g.read32(g.read32(c.r[a0].w[0] + 56u) + 44u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(release, back_release);
        }
        g.write32(base + 4u, 0u);
        g.write32(base + 8u, 0u);
        g.write32(base + 12u, 0u);
        g.cycles(3);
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

Task set_table_release_then_delete_361e70(Guest &g) {
    return set_table_release_then_delete(g, -6304, 0x00361EA8u, 0x00361ED8u, 0x00361EFCu);
}

Task set_table_release_then_delete_361f20(Guest &g) {
    return set_table_release_then_delete(g, -6256, 0x00361F58u, 0x00361F88u, 0x00361FACu);
}

Task set_table_release_then_delete_361fd0(Guest &g) {
    return set_table_release_then_delete(g, -6208, 0x00362008u, 0x00362038u, 0x0036205Cu);
}

Task set_table_release_then_delete_362080(Guest &g) {
    return set_table_release_then_delete(g, -6160, 0x003620B8u, 0x003620E8u, 0x0036210Cu);
}

Task set_table_release_then_delete_362130(Guest &g) {
    return set_table_release_then_delete(g, -6112, 0x00362168u, 0x00362198u, 0x003621BCu);
}

// FUN_0037D4B0: tables_call_then_destruct con tablas 0x4D0000+4064, +4072 y +4084 y FUN_003BDD50.
Task tables_call_then_destruct_37d4b0(Guest &g) {
    return tables_call_then_destruct(g, 0x004D0000u + 4064u, 0x004D0000u + 4072u, 0x004D0000u + 4084u, 0x003BDD50u,
                                     0x0037D4F4u, 0x0037D52Cu, 0x0037D544u);
}

// FUN_00385BB0: tables_call_then_destruct con tablas 0x4D0000+4304, +4312 y +4324 y FUN_003C04A0.
Task tables_call_then_destruct_385bb0(Guest &g) {
    return tables_call_then_destruct(g, 0x004D0000u + 4304u, 0x004D0000u + 4312u, 0x004D0000u + 4324u, 0x003C04A0u,
                                     0x00385BF4u, 0x00385C2Cu, 0x00385C44u);
}

// FUN_0037CBB0: si a0 no es 0, escribe las tablas 0x4D0000-3744, -3736 y -3724 en +56, +20 y +36 y llama al metodo
// +84 de la tabla +56; despues task_base_tables_then_destruct. Si la media palabra baja de a1 (con signo) es > 0,
// llama a operator_delete_00100400 con a0. Devuelve a0.
Task tables_method_then_destruct_37cbb0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    const std::uint64_t flag = c.r[a1].d[0];
    g.cycles(7);
    if (self != 0u) {
        li(c, v1, 0x004D0000u - 3736u);
        g.write32(base + 56u, 0x004D0000u - 3744u);
        g.write32(base + 20u, 0x004D0000u - 3736u);
        li(c, v0, 0x004D0000u - 3724u);
        g.write32(base + 36u, 0x004D0000u - 3724u);
        const std::uint32_t method = g.read32(g.read32(base + 56u) + 84u);
        g.cycles(13);
        co_await g.invoke(method, 0x0037CC00u);
        g.cycles(2);
        co_await task_base_tables_then_destruct(g, self, 12u, 0x0037CC38u);
        c.r[v0].sd[0] = static_cast<std::int16_t>(flag & 0xFFFFu);
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            co_await g.invoke(0x00100400u, 0x0037CC50u, self);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_00357360: con el objeto en +176, si su byte +108 no es 0 pone en 0 su byte +36, llama a FUN_00321A30 con su
// palabra +8, a FUN_00316EE0 con (palabra en gp-28672, objeto) y a maybe_QueueStreamRequest (0x003158A0) con su
// palabra +68; despues escribe -1 en +96 y pone en 0 los bytes +108 y +100. Pone en 0 el byte +184 de a0 y devuelve 1.
Task stop_stream_357360(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t object = word(g.read32(static_cast<std::uint32_t>(self) + 176u));
    const std::uint32_t at = static_cast<std::uint32_t>(object);
    c.r[v0].d[0] = g.read8(at + 108u);
    g.cycles(8);
    if (c.r[v0].d[0] != 0u) {
        g.write8(at + 36u, 0u);
        g.cycles(3);
        co_await g.invoke(0x00321A30u, 0x00357398u, g.read32(at + 8u));
        g.cycles(3);
        co_await g.invoke(0x00316EE0u, 0x003573A4u, g.read32(c.r[gp].w[0] - 28672u), object);
        g.cycles(2);
        co_await g.invoke(0x003158A0u, 0x003573ACu, g.read32(at + 68u));
        li(c, v0, 0xFFFFFFFFu);
        g.write32(at + 96u, 0xFFFFFFFFu);
        g.write8(at + 108u, 0u);
        g.cycles(5);
        g.write8(at + 100u, 0u);
        co_await g.loop(0x00357380u);
    }
    g.write8(static_cast<std::uint32_t>(self) + 184u, 0u);
    g.cycles(3);
    li(c, v0, 1u);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// continue_screen_open_003352E0: guarda a1 en +60. Si a3 no es 0 pone 1 en el byte +68, a3 en +64, 0 en el byte +69
// y -1 en la media palabra +72. Si no, pone en 0 el byte +68, crea con operator_new_00100590(16) un objeto que
// inicializa FUN_0014D940 (si no es 0), lo guarda en +64 y llama a FUN_0014D7B0 con (objeto, 256, 256, 0, 1);
// despues pone 0 en el byte +69 y -1 en la media palabra +72.
Task continue_screen_open_003352E0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    g.cycles(7);
    g.write32(base + 60u, c.r[a1].w[0]);
    if (c.r[a3].d[0] != 0u) {
        li(c, v1, 1u);
        g.write8(base + 68u, 1u);
        g.write32(base + 64u, c.r[a3].w[0]);
        g.write8(base + 69u, 0u);
        g.cycles(4);
        li(c, v1, 0xFFFFFFFFu);
        g.cycles(3);
        g.write16(base + 72u, 0xFFFFu);
        g.cycles(5);
        co_return c.r[v0].d[0];
    }
    g.cycles(3);
    g.write8(base + 68u, 0u);
    const std::uint64_t block = co_await g.invoke(0x00100590u, 0x00335324u, 16u);
    g.cycles(2);
    if (block != 0u) {
        g.cycles(2);
        co_await g.invoke(0x0014D940u, 0x00335334u, block);
    }
    g.write32(base + 64u, static_cast<std::uint32_t>(block));
    g.cycles(7);
    co_await g.invoke(0x0014D7B0u, 0x00335350u, g.read32(base + 64u), 256u, 256u, 0u, 1u);
    g.cycles(2);
    g.write8(base + 69u, 0u);
    co_await g.loop(0x0033530Cu);
    li(c, v1, 0xFFFFFFFFu);
    g.cycles(3);
    g.write16(base + 72u, 0xFFFFu);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_00258F30: si la media palabra baja de a1 no es 0 guarda a0 + 496 en +12 y llama a FUN_0013EF40 con ese puntero.
// Llama a FUN_001449E0 con (a0, 0) y escribe las tablas 0x4D0000-26384 en +8, -26336 en +216, -26316 en +220 y -26244
// en +16 del puntero +12; guarda en +20 de ese puntero la distancia hasta a0 + 496 y pone en 0 la media palabra +488
// y la palabra +492. Devuelve a0.
Task construct_258f30(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    c.r[v0].sd[0] = static_cast<std::int16_t>(c.r[a1].d[0] & 0xFFFFu);
    g.cycles(9);
    if (c.r[v0].d[0] != 0u) {
        li(c, a0, base + 496u);
        g.cycles(3);
        g.write32(base + 12u, base + 496u);
        co_await g.invoke(0x0013EF40u, 0x00258FC0u);
        g.cycles(2);
        c.r[a0].d[0] = self;
        co_await g.loop(0x00258F58u);
    } else {
        c.r[a0].d[0] = self;
        g.cycles(1);
    }
    g.cycles(2);
    co_await g.invoke(0x001449E0u, 0x00258F60u, self, 0u);
    li(c, v0, 0x004D0000u - 26384u);
    g.write32(base + 8u, c.r[v0].w[0]);
    li(c, a2, g.read32(base + 12u));
    li(c, a3, 0x004D0000u - 26244u);
    li(c, a1, 0x004D0000u - 26336u);
    li(c, a0, 0x004D0000u - 26316u);
    li(c, v1, base + 496u);
    c.r[v0].d[0] = self;
    g.write32(c.r[a2].w[0] + 16u, c.r[a3].w[0]);
    g.write32(base + 216u, c.r[a1].w[0]);
    g.write32(base + 220u, c.r[a0].w[0]);
    li(c, a0, g.read32(base + 12u));
    li(c, v1, c.r[v1].w[0] - c.r[a0].w[0]);
    g.write32(c.r[a0].w[0] + 20u, c.r[v1].w[0]);
    g.write16(base + 488u, 0u);
    g.cycles(21);
    g.write32(base + 492u, 0u);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_0025B100: libera (metodo +8 de la tabla +8, a1 = 1) el objeto +864 y pone en 0 +864 y +68. Si el byte +848 no es
// 0 pone en 0 +72 y el byte +848; si no, libera (metodo +8 de la tabla +12, a1 = 1) el objeto +72 y pone en 0 +72.
// Despues libera (metodo +8 de la tabla +60, a1 = 1) el objeto +76 y pone en 0 +76.
Task release_children_25b100(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = c.r[a0].w[0];
    li(c, a0, g.read32(base + 864u));
    g.cycles(7);
    if (c.r[a0].d[0] != 0u) {
        const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + 8u) + 8u);
        g.cycles(4);
        li(c, a1, 1u);
        co_await g.invoke(method, 0x0025B12Cu);
    }
    g.write32(base + 864u, 0u);
    g.write32(base + 68u, 0u);
    c.r[v1].d[0] = g.read8(base + 848u);
    g.cycles(5);
    if (c.r[v1].d[0] != 0u) {
        g.write32(base + 72u, 0u);
        g.cycles(3);
        g.write8(base + 848u, 0u);
        co_await g.loop(0x0025B160u);
    } else {
        li(c, a0, g.read32(base + 72u));
        g.cycles(3);
        if (c.r[a0].d[0] != 0u) {
            const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + 12u) + 8u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(method, 0x0025B15Cu);
        }
        g.write32(base + 72u, 0u);
        g.cycles(1);
    }
    li(c, a0, g.read32(base + 76u));
    g.cycles(3);
    if (c.r[a0].d[0] != 0u) {
        const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + 60u) + 8u);
        g.cycles(4);
        li(c, a1, 1u);
        co_await g.invoke(method, 0x0025B17Cu);
    }
    g.cycles(2);
    g.write32(base + 76u, 0u);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_0035AA20: calcula x = float +56 - (float en 0x46EBE8) * (float en 0x511710). Si x <= 0: escribe 1 en +52, 0 en el
// byte +64 y 1 en el byte +65, llama al metodo +32 de la tabla +16, pone 1 en el byte +60 del puntero +12, llama a
// FUN_0035A250 y usa x = 0. Despues llama a FUN_0035B6C0 con (a0, f12 = x).
Task advance_then_call_35b6c0_35aa20(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    c.r[v1].sd[0] = static_cast<std::int32_t>(0x00470000u);
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x00510000u);
    const std::uint32_t rate = g.read32(0x00470000u - 5144u);
    const std::uint32_t current = g.read32(base + 56u);
    const std::uint32_t step = g.read32(0x00510000u + 5904u);
    c.f[0] = 0u;
    c.facc = fp::ee::add(c.fcr31, c.f[0], current);
    std::uint32_t left = fp::ee::msub(c.fcr31, c.facc, rate, step);
    fpu_compare(c, fp::key(left) <= fp::key(c.f[0]));
    g.cycles(16);
    if (c.fcr31 & kFpuCondition) {
        li(c, v0, 1u);
        g.write32(base + 52u, 1u);
        g.write8(base + 64u, 0u);
        g.write8(base + 65u, 1u);
        const std::uint32_t method = g.read32(g.read32(base + 16u) + 32u);
        g.cycles(8);
        left = c.f[0];
        co_await g.invoke(method, 0x0035AA94u);
        li(c, v0, g.read32(base + 12u));
        li(c, v1, 1u);
        c.r[a0].d[0] = self;
        g.cycles(5);
        g.write8(c.r[v0].w[0] + 60u, 1u);
        co_await g.invoke(0x0035A250u, 0x0035AAA8u);
        g.cycles(2);
        c.r[a0].d[0] = self;
        co_await g.loop(0x0035AA64u);
    } else {
        c.r[a0].d[0] = self;
        g.cycles(1);
    }
    g.cycles(2);
    c.f[12] = left;
    co_await g.invoke(0x0035B6C0u, 0x0035AA6Cu);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_00360020: con el objeto en +28 calcula dx = (float +32) - f12 y dy = (float +36) - f13, llama a FUN_00361AC0 y suma
// dx al float +32 y dy a los floats +36 y +420 del objeto en +224. Llama al metodo +44 de la tabla +208, al metodo +36
// de la tabla +8 del objeto en +224 y al metodo +36 de la tabla +392 de ese objeto con a0 = objeto + 384.
Task move_by_offset_360020(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    g.cycles(5);
    li(c, v0, g.read32(base + 28u));
    const std::uint32_t x = g.read32(c.r[v0].w[0] + 32u);
    c.f[0] = g.read32(c.r[v0].w[0] + 36u);
    g.cycles(4);
    const std::uint32_t dx = fp::ee::sub(c.fcr31, x, c.f[12]);
    g.cycles(3);
    const std::uint32_t dy = fp::ee::sub(c.fcr31, c.f[0], c.f[13]);
    co_await g.invoke(0x00361AC0u, 0x00360050u);
    li(c, v0, g.read32(base + 224u));
    c.f[0] = fp::ee::add(c.fcr31, dx, g.read32(c.r[v0].w[0] + 32u));
    g.write32(c.r[v0].w[0] + 32u, c.f[0]);
    c.f[0] = fp::ee::add(c.fcr31, dy, g.read32(c.r[v0].w[0] + 36u));
    g.write32(c.r[v0].w[0] + 36u, c.f[0]);
    c.f[0] = fp::ee::add(c.fcr31, dy, g.read32(c.r[v0].w[0] + 420u));
    g.write32(c.r[v0].w[0] + 420u, c.f[0]);
    const std::uint32_t method44 = g.read32(g.read32(base + 208u) + 44u);
    g.cycles(16);
    c.r[a0].d[0] = self;
    co_await g.invoke(method44, 0x00360090u);
    li(c, a0, g.read32(base + 224u));
    const std::uint32_t method36 = g.read32(g.read32(c.r[a0].w[0] + 8u) + 36u);
    g.cycles(5);
    co_await g.invoke(method36, 0x003600A4u);
    li(c, v0, g.read32(base + 224u));
    const std::uint32_t inner36 = g.read32(g.read32(c.r[v0].w[0] + 392u) + 36u);
    g.cycles(5);
    li(c, a0, c.r[v0].w[0] + 384u);
    co_await g.invoke(inner36, 0x003600B8u);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_0036D5B0: escribe 2 en +0 y 0 en +4. Llama al metodo +132 de la tabla +56 del objeto +96 del puntero +12 y guarda
// en +48 del objeto en +8 el float devuelto (en *v0) mas 8.0. Llama al metodo +36 de la tabla +24 del objeto en +8 con
// a0 = objeto + 16 y a get_game_001363C0; con su palabra +8 (sumandole 672 si no es 0) en a1 llama al metodo +172 de la
// tabla +768 del objeto en +8 y despues al metodo +40 de la tabla +8 del objeto en +28.
Task set_state_2_then_call_methods_36d5b0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = c.r[a0].w[0];
    li(c, v0, 2u);
    g.write32(base, 2u);
    g.write32(base + 4u, 0u);
    li(c, v0, g.read32(base + 12u));
    li(c, a0, g.read32(c.r[v0].w[0] + 96u));
    const std::uint32_t method132 = g.read32(g.read32(c.r[a0].w[0] + 56u) + 132u);
    g.cycles(13);
    co_await g.invoke(method132, 0x0036D5E4u);
    c.f[0] = g.read32(c.r[v0].w[0]);
    li(c, v0, 0x41000000u);
    const std::uint32_t eight = c.r[v0].w[0];
    li(c, v0, g.read32(base + 8u));
    c.f[0] = fp::ee::add(c.fcr31, eight, c.f[0]);
    g.write32(c.r[v0].w[0] + 48u, c.f[0]);
    li(c, v0, g.read32(base + 8u));
    const std::uint32_t method36 = g.read32(g.read32(c.r[v0].w[0] + 24u) + 36u);
    g.cycles(11);
    li(c, a0, c.r[v0].w[0] + 16u);
    co_await g.invoke(method36, 0x0036D610u);
    g.cycles(2);
    co_await g.invoke(0x001363C0u, 0x0036D618u);
    li(c, a1, g.read32(c.r[v0].w[0] + 8u));
    g.cycles(3);
    if (c.r[a1].d[0] != 0u) {
        li(c, a1, c.r[a1].w[0] + 672u);
        g.cycles(1);
    }
    li(c, a0, g.read32(base + 8u));
    const std::uint32_t method172 = g.read32(g.read32(c.r[a0].w[0] + 768u) + 172u);
    g.cycles(5);
    co_await g.invoke(method172, 0x0036D63Cu);
    li(c, a0, g.read32(base + 28u));
    const std::uint32_t method40 = g.read32(g.read32(c.r[a0].w[0] + 8u) + 40u);
    g.cycles(5);
    co_await g.invoke(method40, 0x0036D650u);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_0037F9E0: llama a FUN_003ADB20 con (palabra +60 del puntero en gp-28596, 1) y guarda lo devuelto en sp + 60.
// Despues, dos veces (campo 7 en sp + 56 y campo 8 en sp + 52): con s = media palabra en gp-28960 llama dos veces a
// FUN_002219F0 y una a FUN_00221930 con (sp + 60, s), luego a FUN_00221920 con (sp + slot, lo
// devuelto) y a FUN_00221900 con (sp + slot, campo); lo devuelto va a +0 de a1 (campo 7) y a +4 de a1 (campo 8).
Task store_fields_7_8_37f9e0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t out = c.r[a1].w[0];
    li(c, v0, g.read32(c.r[gp].w[0] - 28596u));
    g.cycles(9);
    co_await g.invoke(0x003ADB20u, 0x0037FA04u, g.read32(c.r[v0].w[0] + 60u), 1u);
    g.write32(c.r[sp].w[0] + 60u, c.r[v0].w[0]);
    struct Half {
        std::uint32_t slot, index, back, offset;
    };
    static constexpr Half halves[2] = {{56u, 7u, 0x0037FA18u, 0u}, {52u, 8u, 0x0037FA5Cu, 4u}};
    for (const Half &h : halves) {
        const std::uint32_t frame = c.r[sp].w[0];
        const std::uint64_t s = g.read16(c.r[gp].w[0] - 28960u);
        g.cycles(5);
        co_await g.invoke(0x002219F0u, h.back, frame + 60u, s);
        g.cycles(3);
        co_await g.invoke(0x002219F0u, h.back + 12u, frame + 60u, s);
        g.cycles(3);
        const std::uint64_t entry = co_await g.invoke(0x00221930u, h.back + 24u, frame + 60u, s);
        g.cycles(3);
        co_await g.invoke(0x00221920u, h.back + 36u, frame + h.slot, entry);
        g.cycles(3);
        co_await g.invoke(0x00221900u, h.back + 48u, frame + h.slot, h.index);
        g.write32(out + h.offset, c.r[v0].w[0]);
    }
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_003C03D0: pide 40 bytes a operator_new_00100590 y, si los obtuvo, los pone en 0; guarda el bloque en +68 y t1 en
// su +32. Llama a FUN_003BF9F0 con (bloque, a2, a3, t0, palabra +80). Guarda a1 en +88 y 1 en el byte +84.
Task new_block_then_call_3bf9f0_3c03d0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = c.r[a0].w[0];
    const std::uint64_t value = c.r[a1].d[0];
    const std::uint64_t arg2 = c.r[a2].d[0];
    const std::uint64_t arg3 = c.r[a3].d[0];
    const std::uint64_t arg4 = c.r[t0].d[0];
    const std::uint64_t field = c.r[t1].d[0];
    g.cycles(16);
    co_await g.invoke(0x00100590u, 0x003C0410u, 40u);
    g.cycles(2);
    if (c.r[v0].d[0] != 0u) {
        for (std::uint32_t at = 0u; at < 40u; at += 4u) g.write32(c.r[v0].w[0] + at, 0u);
        g.cycles(11);
        co_await g.loop(0x003C0418u);
    }
    g.write32(base + 68u, c.r[v0].w[0]);
    li(c, v0, g.read32(base + 68u));
    g.write32(c.r[v0].w[0] + 32u, static_cast<std::uint32_t>(field));
    g.cycles(9);
    co_await g.invoke(0x003BF9F0u, 0x003C043Cu, g.read32(base + 68u), arg2, arg3, arg4, g.read32(base + 80u));
    g.write32(base + 88u, static_cast<std::uint32_t>(value));
    li(c, v1, 1u);
    g.cycles(4);
    g.write8(base + 84u, 1u);
    g.cycles(9);
    co_return c.r[v0].d[0];
}

// FUN_00259C30: si el byte +148 es 0 llama a destroy_new_array_00101F90 con (palabra +140, 0x250000 + 22480) y pone
// en 0 +140. Pone en 0 las medias palabras +144 y +106, libera (metodo +8 de la tabla +36, a1 = 1) los objetos +108 y
// +112 y los pone en 0; si +4 no es 0 llama a operator_delete_array_00100380 con +4 - 16 y pone en 0 +4.
Task release_buffers_259c30(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = c.r[a0].w[0];
    c.r[v1].d[0] = g.read8(base + 148u);
    g.cycles(6);
    if (c.r[v1].d[0] == 0u) {
        g.cycles(4);
        co_await g.invoke(0x00101F90u, 0x00259CBCu, g.read32(base + 140u), 0x00250000u + 22480u);
        g.cycles(2);
        g.write32(base + 140u, 0u);
        co_await g.loop(0x00259C48u);
    }
    g.write16(base + 144u, 0u);
    g.write16(base + 106u, 0u);
    li(c, a0, g.read32(base + 108u));
    g.cycles(5);
    if (c.r[a0].d[0] != 0u) {
        const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + 36u) + 8u);
        g.cycles(4);
        li(c, a1, 1u);
        co_await g.invoke(method, 0x00259C6Cu);
    }
    g.write32(base + 108u, 0u);
    li(c, a0, g.read32(base + 112u));
    g.cycles(4);
    if (c.r[a0].d[0] != 0u) {
        const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + 36u) + 8u);
        g.cycles(4);
        li(c, a1, 1u);
        co_await g.invoke(method, 0x00259C8Cu);
    }
    g.write32(base + 112u, 0u);
    li(c, v1, g.read32(base + 4u));
    g.cycles(4);
    if (c.r[v1].d[0] != 0u) {
        g.cycles(2);
        co_await g.invoke(0x00100380u, 0x00259CA4u, c.r[v1].w[0] - 16u);
    }
    g.cycles(2);
    g.write32(base + 4u, 0u);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_00271000: si a0 no es 0 escribe las tablas 0x4D0000-7360/-7352/-7340 en +56/+20/+36 y llama a maybe_Nothing
// (0x00353460); despues las tablas -7248/-7240/-7228, llama a maybe_ReleaseChildren (0x003537A0) y a
// task_destruct_00136DC0 con (a0, 0). Si la media palabra baja de a1 (con signo) es > 0 llama a
// operator_delete_00100400 con a0. Devuelve a0.
Task tables_then_destruct_271000(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    const std::uint64_t flag = c.r[a1].d[0];
    g.cycles(7);
    if (self != 0u) {
        li(c, v0, 0x004D0000u - 7360u);
        li(c, v1, 0x004D0000u - 7352u);
        g.write32(base + 56u, c.r[v0].w[0]);
        g.write32(base + 20u, c.r[v1].w[0]);
        li(c, v0, 0x004D0000u - 7340u);
        g.cycles(10);
        g.write32(base + 36u, c.r[v0].w[0]);
        co_await g.invoke(0x00353460u, 0x00271044u);
        g.cycles(2);
        li(c, v0, 0x004D0000u - 7248u);
        li(c, v1, 0x004D0000u - 7240u);
        g.write32(base + 56u, c.r[v0].w[0]);
        c.r[a0].d[0] = self;
        g.write32(base + 20u, c.r[v1].w[0]);
        li(c, v0, 0x004D0000u - 7228u);
        g.cycles(11);
        g.write32(base + 36u, c.r[v0].w[0]);
        co_await g.invoke(0x003537A0u, 0x00271078u);
        g.cycles(3);
        co_await g.invoke(0x00136DC0u, 0x00271084u, self, 0u);
        c.r[v0].sd[0] = static_cast<std::int16_t>(flag & 0xFFFFu);
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            co_await g.invoke(0x00100400u, 0x0027109Cu, self);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_0037D2E0: pide 96 bytes a operator_new_00100590; si los obtuvo llama a FUN_003862A0 con el bloque, escribe las
// tablas 0x4D0000-2512/-2504/-2492 en +56/+20/+36, 255 en +88 y 0 en +92. Guarda la palabra +100 de a0 en +92 del
// bloque y llama a FUN_003BD5D0 con (a0, bloque). Libera (metodo +44 de la tabla +56, a1 = 1) el objeto +88 y pone en
// 0 +88. Devuelve 1.
Task new_block_then_call_3bd5d0_37d2e0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    g.cycles(7);
    const std::uint64_t block = co_await g.invoke(0x00100590u, 0x0037D2FCu, 96u);
    const std::uint32_t at = static_cast<std::uint32_t>(block);
    g.cycles(2);
    if (block != 0u) {
        g.cycles(2);
        co_await g.invoke(0x003862A0u, 0x0037D348u, block);
        li(c, v1, 0x004D0000u - 2512u);
        li(c, v0, 0x004D0000u - 2504u);
        g.write32(at + 56u, c.r[v1].w[0]);
        g.write32(at + 20u, c.r[v0].w[0]);
        li(c, v1, 0x004D0000u - 2492u);
        li(c, v0, 255u);
        g.write32(at + 36u, c.r[v1].w[0]);
        g.write32(at + 88u, 255u);
        g.cycles(13);
        g.write32(at + 92u, 0u);
        co_await g.loop(0x0037D304u);
    }
    li(c, v0, g.read32(base + 100u));
    g.cycles(5);
    g.write32(at + 92u, c.r[v0].w[0]);
    co_await g.invoke(0x003BD5D0u, 0x0037D318u, self, block);
    li(c, a0, g.read32(base + 88u));
    g.cycles(3);
    if (c.r[a0].d[0] != 0u) {
        const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + 56u) + 44u);
        g.cycles(4);
        li(c, a1, 1u);
        co_await g.invoke(method, 0x0037D334u);
    }
    g.write32(base + 88u, 0u);
    li(c, v0, 1u);
    g.cycles(8);
    co_return c.r[v0].d[0];
}

// holiday_load_textures_003870B0: pide 12 bytes a operator_new_00100590 y, si los obtuvo, llama a FUN_003ADFF0 con el
// bloque; lo guarda en +60 y llama a FUN_003ADE80 con (bloque, 19). Llama a resource_set_load_003ADD10 con (bloque,
// 6077, sp + 60 con el byte en 3, 0) y con (bloque, 6072, sp + 56 con el byte en 1, 4). Escribe 1 en +96 y 0 en la
// media palabra +0, y llama a FUN_001373A0 con (lo devuelto por FUN_00137920, a0).
Task holiday_load_textures_003870B0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    const std::uint32_t frame = c.r[sp].w[0];
    g.cycles(7);
    const std::uint64_t block = co_await g.invoke(0x00100590u, 0x003870CCu, 12u);
    g.cycles(2);
    if (block != 0u) {
        g.cycles(2);
        co_await g.invoke(0x003ADFF0u, 0x003870DCu, block);
    }
    g.write32(base + 60u, static_cast<std::uint32_t>(block));
    g.cycles(4);
    co_await g.invoke(0x003ADE80u, 0x003870ECu, g.read32(base + 60u), 19u);
    g.write8(frame + 60u, 0u);
    g.write8(frame + 60u, g.read8(frame + 60u) | 1u);
    c.r[v0].d[0] = g.read8(frame + 60u) | 2u;
    g.write8(frame + 60u, c.r[v0].w[0]);
    g.cycles(12);
    co_await g.invoke(0x003ADD10u, 0x0038711Cu, g.read32(base + 60u), 6077u, frame + 60u, 0u);
    g.write8(frame + 56u, 0u);
    c.r[v0].d[0] = g.read8(frame + 56u) | 1u;
    g.write8(frame + 56u, c.r[v0].w[0]);
    g.cycles(9);
    co_await g.invoke(0x003ADD10u, 0x00387140u, g.read32(base + 60u), 6072u, frame + 56u, 4u);
    li(c, v0, 1u);
    g.write32(base + 96u, 1u);
    g.cycles(4);
    g.write16(base, 0u);
    const std::uint64_t list = co_await g.invoke(0x00137920u, 0x00387150u);
    g.cycles(3);
    co_await g.invoke(0x001373A0u, 0x0038715Cu, list, self);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_003ADA60: toma la entrada (a1 & 0xFFFF) de la tabla en la palabra +0 de a0. Si su byte +8 tiene el bit 0, llama a
// FUN_00100480 con la palabra +8 del bloque en su +4, a FUN_001892C0 con (bloque, lo devuelto) y a
// operator_delete_array_00100380 con el bloque; guarda lo devuelto en +4 y borra el bit 0. Si el byte +8 tiene el bit 2,
// llama a FUN_0025D510 con la palabra +4 y borra el bit 2. Devuelve la palabra +4 de la entrada.
Task refresh_entry_3ada60(Guest &g) {
    Cpu &c = *g.c;
    c.r[v0].d[0] = c.r[a1].d[0] & 0xFFFFu;
    li(c, v1, c.r[v0].w[0] << 2);
    li(c, v0, g.read32(c.r[a0].w[0]) + c.r[v1].w[0]);
    const std::uint32_t entry = g.read32(c.r[v0].w[0]);
    c.r[v0].d[0] = (g.read8(entry + 8u) & 1u) != 0u ? 1u : 0u;
    g.cycles(15);
    if (c.r[v0].d[0] != 0u) {
        const std::uint64_t block = word(g.read32(entry + 4u));
        g.cycles(3);
        const std::uint64_t made =
            co_await g.invoke(0x00100480u, 0x003ADAC4u, g.read32(static_cast<std::uint32_t>(block) + 8u));
        g.cycles(4);
        co_await g.invoke(0x001892C0u, 0x003ADAD4u, block, made);
        g.cycles(2);
        co_await g.invoke(0x00100380u, 0x003ADADCu, g.read32(entry + 4u));
        g.write32(entry + 4u, static_cast<std::uint32_t>(made));
        c.r[v0].d[0] = g.read8(entry + 8u) & 254u;
        g.cycles(5);
        g.write8(entry + 8u, static_cast<std::uint8_t>(c.r[v0].w[0]));
        co_await g.loop(0x003ADA9Cu);
    }
    c.r[v0].d[0] = (g.read8(entry + 8u) & 4u) != 0u ? 1u : 0u;
    g.cycles(5);
    if (c.r[v0].d[0] != 0u) {
        g.cycles(2);
        co_await g.invoke(0x0025D510u, 0x003ADAF8u, g.read32(entry + 4u));
        c.r[v0].d[0] = g.read8(entry + 8u) & 251u;
        g.cycles(4);
        g.write8(entry + 8u, static_cast<std::uint8_t>(c.r[v0].w[0]));
        co_await g.loop(0x003ADAB0u);
    }
    g.cycles(2);
    li(c, v0, g.read32(entry + 4u));
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_0025BEF0: escribe 0x4D0000-26208 en +36, 0 en +0, +4, +8, +16..+28, 1.0f en +12 y +32 y 0x4D0000-26160 en +36; llama a
// FUN_0013EF40 con a0 + 48; escribe 0x4D0000-25104 en +36, 0x4D0000-25060 en +64 y 0 en +68..+76; llama a FUN_0014C240
// con (a0 + 80, 1) y (a0 + 464, 1); pone en 0 los bytes +848 y +849 y la palabra +864, escribe 0x4D0000-25216 en +36 y
// 0x4D0000-25172 en +64 y devuelve a0.
Task construct_25bef0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    li(c, v1, 0x3F800000u);
    g.write32(base + 36u, 0x004D0000u - 26208u);
    g.write32(base + 0u, 0u);
    li(c, v0, 0x004D0000u - 26160u);
    g.write32(base + 4u, 0u);
    g.write32(base + 8u, 0u);
    g.write32(base + 12u, 0x3F800000u);
    g.write32(base + 16u, 0u);
    g.write32(base + 20u, 0u);
    g.write32(base + 24u, 0u);
    g.write32(base + 28u, 0u);
    g.write32(base + 32u, 0x3F800000u);
    g.write32(base + 36u, 0x004D0000u - 26160u);
    g.cycles(22);
    co_await g.invoke(0x0013EF40u, 0x0025BF48u, base + 48u);
    li(c, v1, 0x004D0000u - 25104u);
    li(c, v0, 0x004D0000u - 25060u);
    g.write32(base + 36u, 0x004D0000u - 25104u);
    g.write32(base + 64u, 0x004D0000u - 25060u);
    g.write32(base + 68u, 0u);
    g.write32(base + 72u, 0u);
    g.cycles(12);
    g.write32(base + 76u, 0u);
    co_await g.invoke(0x0014C240u, 0x0025BF78u, base + 80u, 1u);
    g.cycles(3);
    co_await g.invoke(0x0014C240u, 0x0025BF84u, base + 464u, 1u);
    g.write8(base + 848u, 0u);
    li(c, v0, 0x004D0000u - 25216u);
    li(c, v1, 0x004D0000u - 25172u);
    g.write8(base + 849u, 0u);
    g.write32(base + 36u, 0x004D0000u - 25216u);
    g.write32(base + 64u, 0x004D0000u - 25172u);
    c.r[v0].d[0] = self;
    g.write32(base + 864u, 0u);
    g.cycles(14);
    co_return c.r[v0].d[0];
}

// FUN_003BD4D0: pide un bloque de 100 bytes a FUN_00100590. Si no es 0, llama a task_construct_00136ED0 con (bloque, 1536),
// escribe las tablas 0x4D0000+3904, +3912 y +3924 en +56, +20 y +36 (antes 0x4C0000+14016, +14024 y +14036), pone en 0
// la media palabra +60 y las palabras +68, +76, +80 y +84, guarda el bloque en gp-28456 y la palabra en gp-28460 en +72.
// Despues llama a FUN_00137920 y a FUN_001373A0 con (lo devuelto, bloque).
Task new_block_then_register_3bd4d0(Guest &g) {
    Cpu &c = *g.c;
    g.cycles(5);
    const std::uint64_t block = co_await g.invoke(0x00100590u, 0x003BD4E4u, 100u);
    g.cycles(2);
    if (block != 0u) {
        const std::uint32_t base = static_cast<std::uint32_t>(block);
        g.cycles(3);
        co_await g.invoke(0x00136ED0u, 0x003BD514u, block, 1536u);
        g.write32(base + 56u, 0x004C0000u + 14016u);
        g.write32(base + 20u, 0x004C0000u + 14024u);
        g.write32(base + 36u, 0x004C0000u + 14036u);
        g.write16(base + 60u, 0u);
        li(c, a0, 0x004D0000u + 3904u);
        li(c, v1, 0x004D0000u + 3912u);
        li(c, v0, 0x004D0000u + 3924u);
        g.write32(base + 56u, 0x004D0000u + 3904u);
        g.write32(base + 20u, 0x004D0000u + 3912u);
        g.write32(base + 36u, 0x004D0000u + 3924u);
        g.write32(c.r[gp].w[0] - 28456u, base);
        g.write32(base + 68u, 0u);
        g.write32(base + 76u, 0u);
        g.write32(base + 80u, 0u);
        g.write32(base + 84u, 0u);
        c.f[0] = g.read32(c.r[gp].w[0] - 28460u);
        g.cycles(27);
        g.write32(base + 72u, c.f[0]);
        co_await g.loop(0x003BD4ECu);
    }
    g.cycles(2);
    const std::uint64_t list = co_await g.invoke(0x00137920u, 0x003BD4F4u);
    g.cycles(3);
    c.r[a1].d[0] = block;
    c.r[a0].d[0] = list;
    co_await g.invoke(0x001373A0u, 0x003BD500u);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_0025E190: si a0 no es 0, escribe 0x4D0000-24816 en +36, las tablas 0x4D0000-24792, -24784 y -24772 en +56, +20 y +36
// del objeto en la palabra +0 y en su +60 guarda (a0 + 40) - objeto. Si a1 no es 0 llama a FUN_00136DC0 con (a0 + 40, 0).
// Si la media palabra baja de a1 (con signo) es > 0, llama a operator_delete_00100400 con a0. Devuelve a0.
Task tables_then_destruct_25e190(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    const std::uint64_t flag = c.r[a1].d[0];
    g.cycles(7);
    if (self != 0u) {
        g.write32(base + 36u, 0x004D0000u - 24816u);
        g.write32(g.read32(base) + 56u, 0x004D0000u - 24792u);
        g.write32(g.read32(base) + 20u, 0x004D0000u - 24784u);
        g.write32(g.read32(base) + 36u, 0x004D0000u - 24772u);
        li(c, v1, g.read32(base));
        li(c, v0, base + 40u - c.r[v1].w[0]);
        li(c, a2, 0x004D0000u - 24792u);
        li(c, a1, 0x004D0000u - 24784u);
        li(c, a0, base + 40u);
        g.cycles(20);
        g.write32(c.r[v1].w[0] + 60u, c.r[v0].w[0]);
        if (flag != 0u) {
            g.cycles(2);
            co_await g.invoke(0x00136DC0u, 0x0025E224u, base + 40u, 0u);
            g.cycles(2);
            co_await g.loop(0x0025E200u);
        } else {
            g.cycles(1);
        }
        c.r[v0].sd[0] = static_cast<std::int16_t>(flag & 0xFFFFu);
        g.cycles(3);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            c.r[a0].d[0] = self;
            co_await g.invoke(0x00100400u, 0x0025E214u);
        }
    }
    g.cycles(2);
    c.r[v0].d[0] = self;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_00367940: llama a task_construct_00136ED0 con (a0, 1536); escribe las tablas 0x4D0000-5504, -5496 y -5484 en +56,
// +20 y +36, pone en 0 los bytes +60..+62 y +148..+150, las palabras +72..+108, +132..+144 y +152 y las medias palabras
// +112..+126, y 0xFFFF en la media palabra +128. Devuelve a0; v1 queda en -1.
Task construct_367940(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    g.cycles(6);
    co_await g.invoke(0x00136ED0u, 0x00367958u, self, 1536u);
    g.write32(base + 56u, 0x004D0000u - 5504u);
    g.write32(base + 20u, 0x004D0000u - 5496u);
    g.write32(base + 36u, 0x004D0000u - 5484u);
    g.write8(base + 60u, 0u);
    g.write8(base + 61u, 0u);
    g.write8(base + 62u, 0u);
    for (std::uint32_t at = 72u; at <= 108u; at += 4u) g.write32(base + at, 0u);
    g.write8(base + 148u, 0u);
    g.write8(base + 149u, 0u);
    g.write8(base + 150u, 0u);
    g.write32(base + 152u, 0u);
    g.write32(base + 136u, 0u);
    g.write32(base + 132u, 0u);
    for (std::uint32_t at = 112u; at <= 126u; at += 2u) g.write16(base + at, 0u);
    g.write16(base + 128u, 0xFFFFu);
    g.write32(base + 144u, 0u);
    g.write32(base + 140u, 0u);
    li(c, v1, 0xFFFFFFFFu);
    c.r[v0].d[0] = self;
    g.cycles(48);
    co_return c.r[v0].d[0];
}

// FUN_0037C6A0: si a0 no es 0, escribe las tablas 0x4D0000-3920, -3912 y -3900 en +56, +20 y +36 y 0 en gp-28596; si la
// palabra +60 no es 0 llama a su metodo +44 (tabla +56) con 1 y la pone en 0, igual con la palabra +64; despues llama a
// FUN_00136DC0 con (a0, 0). Si la media palabra baja de a1 (con signo) es > 0, llama a operator_delete_00100400 con a0.
// Devuelve a0.
Task release_children_then_destruct_37c6a0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    const std::uint64_t flag = c.r[a1].d[0];
    g.cycles(7);
    if (self != 0u) {
        g.write32(base + 56u, 0x004D0000u - 3920u);
        g.write32(base + 20u, 0x004D0000u - 3912u);
        g.write32(base + 36u, 0x004D0000u - 3900u);
        g.write32(c.r[gp].w[0] - 28596u, 0u);
        li(c, v1, 0x004D0000u - 3912u);
        li(c, v0, 0x004D0000u - 3900u);
        li(c, a0, g.read32(base + 60u));
        g.cycles(13);
        if (c.r[a0].d[0] != 0u) {
            const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + 56u) + 44u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(method, 0x0037C700u);
        }
        g.write32(base + 60u, 0u);
        li(c, a0, g.read32(base + 64u));
        g.cycles(4);
        if (c.r[a0].d[0] != 0u) {
            const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + 56u) + 44u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(method, 0x0037C720u);
        }
        g.cycles(4);
        g.write32(base + 64u, 0u);
        co_await g.invoke(0x00136DC0u, 0x0037C730u, self, 0u);
        c.r[v0].sd[0] = static_cast<std::int16_t>(flag & 0xFFFFu);
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            co_await g.invoke(0x00100400u, 0x0037C748u, self);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_003AE8C0: si la media palabra baja de a1 no es 0, guarda a0 + 60 en +0 y llama a task_construct_00136ED0 con
// (a0 + 60, 1536). Llama a FUN_0025E240 con (a0, 0); pone en 0 +40, +44, +48, +52 y +56, escribe 0x4D0000+2224 en +36, las
// tablas 0x4D0000+2248, +2256 y +2268 en +56, +20 y +36 del objeto en +0 y en su +60 guarda (a0 + 60) - objeto. Devuelve a0.
Task construct_3ae8c0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    c.r[v0].sd[0] = static_cast<std::int16_t>(c.r[a1].d[0] & 0xFFFFu);
    g.cycles(9);
    if (c.r[v0].d[0] != 0u) {
        g.cycles(4);
        g.write32(base, base + 60u);
        co_await g.invoke(0x00136ED0u, 0x003AE968u, base + 60u, 1536u);
        g.cycles(2);
        c.r[a0].d[0] = self;
        co_await g.loop(0x003AE8E8u);
    } else {
        c.r[a0].d[0] = self;
        g.cycles(1);
    }
    g.cycles(2);
    co_await g.invoke(0x0025E240u, 0x003AE8F0u, self, 0u);
    g.write32(base + 40u, 0u);
    g.write32(base + 44u, 0u);
    g.write32(base + 48u, 0u);
    g.write32(base + 36u, 0x004D0000u + 2224u);
    g.write32(g.read32(base) + 56u, 0x004D0000u + 2248u);
    g.write32(g.read32(base) + 20u, 0x004D0000u + 2256u);
    g.write32(g.read32(base) + 36u, 0x004D0000u + 2268u);
    const std::uint32_t object = g.read32(base);
    li(c, v1, base + 60u - object);
    g.write32(object + 60u, c.r[v1].w[0]);
    g.write32(base + 52u, 0u);
    g.cycles(26);
    g.write32(base + 56u, 0u);
    c.r[v0].d[0] = self;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_003BF720: si la palabra +68 no es 0 pone en 0 sus palabras +0..+8 y llama a operator_delete_00100400 con ella. Si la
// palabra +64 no es 0: llama al metodo +8 (tabla +8) de su palabra +0 y al metodo +44 (tabla +56) de su palabra +4, ambos con
// 1 si no son 0, las pone en 0 y llama a operator_delete_00100400 con ella. Si la palabra +60 no es 0 llama a su metodo +156
// (tabla +768) con 1. Pone en 0 +68, +64 y +60 y llama a FUN_00136940 con a0.
Task release_children_3bf720(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    li(c, a0, g.read32(base + 68u));
    g.cycles(8);
    if (c.r[a0].d[0] != 0u) {
        const std::uint32_t list = c.r[a0].w[0];
        g.write32(list + 8u, 0u);
        g.write32(list + 4u, 0u);
        g.cycles(4);
        g.write32(list, 0u);
        co_await g.invoke(0x00100400u, 0x003BF750u);
    }
    g.write32(base + 68u, 0u);
    const std::uint64_t holder = word(g.read32(base + 64u));
    g.cycles(4);
    if (holder != 0u) {
        const std::uint32_t at = static_cast<std::uint32_t>(holder);
        li(c, a0, g.read32(at));
        g.cycles(3);
        if (c.r[a0].d[0] != 0u) {
            const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + 8u) + 8u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(method, 0x003BF77Cu);
        }
        g.write32(at, 0u);
        li(c, a0, g.read32(at + 4u));
        g.cycles(4);
        if (c.r[a0].d[0] != 0u) {
            const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + 56u) + 44u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(method, 0x003BF79Cu);
        }
        g.cycles(3);
        g.write32(at + 4u, 0u);
        co_await g.invoke(0x00100400u, 0x003BF7A8u, holder);
    }
    g.write32(base + 64u, 0u);
    li(c, a0, g.read32(base + 60u));
    g.cycles(4);
    if (c.r[a0].d[0] != 0u) {
        const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + 768u) + 156u);
        g.cycles(4);
        li(c, a1, 1u);
        co_await g.invoke(method, 0x003BF7C8u);
    }
    g.cycles(3);
    g.write32(base + 60u, 0u);
    co_await g.invoke(0x00136940u, 0x003BF7D4u, self);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_0025AB30: llama a task_construct_00136ED0 con (a0, 1536); pone en 0 +60..+68, +76, +84, +88, +96, +100, +108, +112, el
// byte +92 y las medias palabras +104 y +106, 1.0f en +80, y escribe las tablas 0x4D0000-25616, -25608, -25596 y -25536 en
// +56, +20, +36 y +72 (antes otras de 0x4C0000 y 0x4D0000). Devuelve a0.
Task construct_25ab30(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    g.cycles(6);
    co_await g.invoke(0x00136ED0u, 0x0025AB48u, self, 1536u);
    g.write32(base + 72u, 0x004C0000u - 26080u);
    g.write32(base + 60u, 0u);
    g.write32(base + 64u, 0u);
    g.write32(base + 68u, 0u);
    g.write32(base + 72u, 0x004C0000u - 26048u);
    g.write32(base + 76u, 0u);
    g.write32(base + 80u, 0x3F800000u);
    g.write32(base + 84u, 0u);
    g.write32(base + 88u, 0u);
    g.write32(base + 100u, 0u);
    g.write32(base + 96u, 0u);
    g.write8(base + 92u, 0u);
    g.write32(base + 56u, 0x004D0000u - 25440u);
    g.write32(base + 20u, 0x004D0000u - 25432u);
    g.write32(base + 36u, 0x004D0000u - 25420u);
    g.write32(base + 72u, 0x004D0000u - 25360u);
    g.write32(base + 56u, 0x004D0000u - 25616u);
    g.write32(base + 20u, 0x004D0000u - 25608u);
    g.write32(base + 36u, 0x004D0000u - 25596u);
    g.write32(base + 72u, 0x004D0000u - 25536u);
    g.write16(base + 104u, 0u);
    g.write16(base + 106u, 0u);
    g.write32(base + 108u, 0u);
    g.write32(base + 112u, 0u);
    li(c, v1, 0x004D0000u - 25536u);
    c.r[v0].d[0] = self;
    g.cycles(50);
    co_return c.r[v0].d[0];
}

// FUN_00385F90: segun la palabra +72. Si es 1 llama a FUN_00385DD0. Si es 2: si la media palabra +0 es 0 llama a FUN_003BFFD0
// con la palabra +76, la incrementa y pone en 0 la media palabra +60; despues, si la media palabra +0 es 1 y la palabra +48
// del objeto en +76 es 4, llama a FUN_00136940 con a0.
Task update_by_state_385f90(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    li(c, v1, 2u);
    li(c, a1, g.read32(base + 72u));
    g.cycles(7);
    if (c.r[a1].d[0] != 2u) {
        li(c, v1, 1u);
        g.cycles(3);
        if (c.r[a1].d[0] != 1u) {
            g.cycles(2);
        } else {
            g.cycles(2);
            co_await g.invoke(0x00385DD0u, 0x00385FC8u);
            g.cycles(2);
        }
    } else {
        c.r[v1].d[0] = g.read16(base);
        g.cycles(3);
        if (c.r[v1].d[0] == 0u) {
            g.cycles(2);
            co_await g.invoke(0x003BFFD0u, 0x00386018u, g.read32(base + 76u));
            li(c, v1, g.read16(base) + 1u);
            g.write16(base, static_cast<std::uint16_t>(c.r[v1].w[0]));
            g.cycles(5);
            g.write16(base + 60u, 0u);
            co_await g.loop(0x00385FDCu);
        }
        c.r[a0].d[0] = g.read16(base);
        li(c, v1, 1u);
        g.cycles(4);
        if (c.r[a0].d[0] != 1u) {
            g.cycles(4);
            co_return c.r[v0].d[0];
        }
        li(c, a0, g.read32(g.read32(base + 76u) + 48u));
        li(c, v1, 4u);
        g.cycles(5);
        if (c.r[a0].d[0] != 4u) {
            g.cycles(4);
            co_return c.r[v0].d[0];
        }
        g.cycles(2);
        co_await g.invoke(0x00136940u, 0x00386008u, self);
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_003AF670: pide un bloque de 56 bytes a FUN_00100590; si no es 0 escribe 0x4D0000+2592 y despues 0x4D0000+2688 en
// +12, 0 en +0, +8, +16..+24 y +52 y en el byte +4, a1 en +28 y f12..f16 en +32..+48. Despues llama a FUN_003AF750 con
// (a0, bloque).
Task new_block_then_call_3af750_3af670(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t owner = g.arg(0);
    const std::uint32_t value = c.r[a1].w[0];
    const std::uint32_t f12 = c.f[12];
    const std::uint32_t f13 = c.f[13];
    const std::uint32_t f14 = c.f[14];
    const std::uint32_t f15 = c.f[15];
    const std::uint32_t f16 = c.f[16];
    g.cycles(18);
    const std::uint64_t block = co_await g.invoke(0x00100590u, 0x003AF6B8u, 56u);
    g.cycles(2);
    if (block != 0u) {
        const std::uint32_t base = static_cast<std::uint32_t>(block);
        li(c, v1, 0x004D0000u + 2688u);
        g.write32(base + 12u, 0x004D0000u + 2592u);
        g.write32(base + 0u, 0u);
        g.write8(base + 4u, 0u);
        g.write32(base + 8u, 0u);
        g.write32(base + 12u, 0x004D0000u + 2688u);
        g.write32(base + 16u, 0u);
        g.write32(base + 20u, 0u);
        g.write32(base + 24u, 0u);
        g.write32(base + 52u, 0u);
        g.write32(base + 28u, value);
        g.write32(base + 32u, f12);
        g.write32(base + 36u, f13);
        g.write32(base + 40u, f14);
        g.write32(base + 44u, f15);
        g.cycles(20);
        g.write32(base + 48u, f16);
        co_await g.loop(0x003AF6C0u);
    }
    g.cycles(3);
    co_await g.invoke(0x003AF750u, 0x003AF6CCu, owner, block);
    g.cycles(11);
    co_return c.r[v0].d[0];
}

// FUN_003862A0: llama a task_construct_00136ED0 con (a0, 1536); escribe en +56, +20 y +36 las tablas 0x4C0000+14016,
// +14024 y +14036, despues 0x4D0000-3744, -3736 y -3724, despues 0x4D0000-3840, -3832 y -3820 y por ultimo 0x4D0000-1648,
// -1640 y -1628; pone en 0 la media palabra +60, las palabras +64, +68, +72, +76 y +80 y la media palabra +86, y 255 en la
// media palabra +84. Devuelve a0.
Task construct_3862a0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    g.cycles(6);
    co_await g.invoke(0x00136ED0u, 0x003862B8u, self, 1536u);
    g.write32(base + 56u, 0x004C0000u + 14016u);
    g.write32(base + 20u, 0x004C0000u + 14024u);
    g.write32(base + 36u, 0x004C0000u + 14036u);
    g.write16(base + 60u, 0u);
    g.write32(base + 56u, 0x004D0000u - 3744u);
    g.write32(base + 20u, 0x004D0000u - 3736u);
    g.write32(base + 36u, 0x004D0000u - 3724u);
    g.write32(base + 64u, 0u);
    g.write32(base + 68u, 0u);
    g.write32(base + 72u, 0u);
    g.write32(base + 56u, 0x004D0000u - 3840u);
    g.write32(base + 20u, 0x004D0000u - 3832u);
    g.write32(base + 36u, 0x004D0000u - 3820u);
    g.write32(base + 56u, 0x004D0000u - 1648u);
    g.write32(base + 20u, 0x004D0000u - 1640u);
    g.write32(base + 36u, 0x004D0000u - 1628u);
    li(c, v1, 255u);
    c.r[v0].d[0] = self;
    g.write32(base + 76u, 0u);
    g.write32(base + 80u, 0u);
    g.write16(base + 84u, 255u);
    g.write16(base + 86u, 0u);
    g.cycles(50);
    co_return c.r[v0].d[0];
}

// FUN_00385CE0: como FUN_003862A0 pero con las ultimas tablas 0x4D0000-1792, -1784 y -1772, y al final pone en 0 la palabra
// +76 y las medias palabras +84 y +86, y 255 en las medias palabras +80 y +82. Devuelve a0.
Task construct_385ce0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    g.cycles(6);
    co_await g.invoke(0x00136ED0u, 0x00385CF8u, self, 1536u);
    g.write32(base + 56u, 0x004C0000u + 14016u);
    g.write32(base + 20u, 0x004C0000u + 14024u);
    g.write32(base + 36u, 0x004C0000u + 14036u);
    g.write16(base + 60u, 0u);
    g.write32(base + 56u, 0x004D0000u - 3744u);
    g.write32(base + 20u, 0x004D0000u - 3736u);
    g.write32(base + 36u, 0x004D0000u - 3724u);
    g.write32(base + 64u, 0u);
    g.write32(base + 68u, 0u);
    g.write32(base + 72u, 0u);
    g.write32(base + 56u, 0x004D0000u - 3840u);
    g.write32(base + 20u, 0x004D0000u - 3832u);
    g.write32(base + 36u, 0x004D0000u - 3820u);
    g.write32(base + 56u, 0x004D0000u - 1792u);
    g.write32(base + 20u, 0x004D0000u - 1784u);
    g.write32(base + 36u, 0x004D0000u - 1772u);
    li(c, v1, 255u);
    c.r[v0].d[0] = self;
    g.write32(base + 76u, 0u);
    g.write16(base + 80u, 255u);
    g.write16(base + 82u, 255u);
    g.write16(base + 84u, 0u);
    g.write16(base + 86u, 0u);
    g.cycles(51);
    co_return c.r[v0].d[0];
}

// FUN_00315D00: llama al metodo +12 de la tabla +8 de a1 con a1. Si devuelve 1: llama al metodo +16 de esa tabla con a1,
// a FUN_00314BE0 con 0x527370, a mwPlyEntryAfs_002F6B68 con (palabra +48 de a0, byte bajo de lo devuelto, bits 8..23 de
// lo devuelto) y a FUN_00314BD0 con 0x527370. Si devuelve 0: llama a FUN_00314BE0 con 0x527370, al metodo +16 con a1, a
// mwPlyEntryFname_002F6860 con (palabra +48 de a0, lo devuelto) y a FUN_00314BD0 con 0x527370. Con otro valor no llama a
// nada mas y devuelve ese valor.
Task entry_fname_or_afs_315d00(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = static_cast<std::uint32_t>(g.arg(0));
    const std::uint64_t obj = c.r[a1].d[0];
    const std::uint32_t table = static_cast<std::uint32_t>(obj);
    g.cycles(10);
    const std::uint64_t kind = co_await g.invoke(g.read32(g.read32(table + 8u) + 12u), 0x00315D28u, obj);
    li(c, v1, 1u);
    g.cycles(3);
    if (kind != 1u) {
        g.cycles(2);
        li(c, a0, 0x00520000u);
        if (kind != 0u) {
            g.cycles(6);
            co_return c.r[v0].d[0];
        }
        g.cycles(2);
        co_await g.invoke(0x00314BE0u, 0x00315D4Cu, 0x00520000u + 29552u);
        g.cycles(4);
        const std::uint64_t name = co_await g.invoke(g.read32(g.read32(table + 8u) + 16u), 0x00315D5Cu, obj);
        g.cycles(3);
        co_await g.invoke(0x002F6860u, 0x00315D68u, g.read32(base + 48u), name);
        g.cycles(3);
        co_await g.invoke(0x00314BD0u, 0x00315D74u, 0x00520000u + 29552u);
        g.cycles(2);
    } else {
        g.cycles(4);
        const std::uint64_t entry = co_await g.invoke(g.read32(g.read32(table + 8u) + 16u), 0x00315D8Cu, obj);
        g.cycles(4);
        co_await g.invoke(0x00314BE0u, 0x00315D9Cu, 0x00520000u + 29552u);
        li(c, v0, static_cast<std::uint32_t>(entry) >> 8);
        g.cycles(5);
        co_await g.invoke(0x002F6B68u, 0x00315DB0u, g.read32(base + 48u), entry & 255u, c.r[v0].d[0] & 65535u);
        g.cycles(3);
        co_await g.invoke(0x00314BD0u, 0x00315DBCu, 0x00520000u + 29552u);
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_002B7100: si a0 no es 0, escribe en +56, +20 y +36 las tablas 0x4D0000-17840, -17832 y -17820 y despues -17744, -17736
// y -17724, pone en 0 +64 y sigue con task_base_tables_then_destruct. Si la media palabra baja de a1 (con signo) es > 0,
// llama a operator_delete_00100400 con a0. Devuelve a0.
Task tables_then_destruct_2b7100(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    const std::uint64_t flag = c.r[a1].d[0];
    g.cycles(7);
    if (self != 0u) {
        g.write32(base + 56u, 0x004D0000u - 17840u);
        g.write32(base + 20u, 0x004D0000u - 17832u);
        g.write32(base + 36u, 0x004D0000u - 17820u);
        g.cycles(10);
        g.write32(base + 56u, 0x004D0000u - 17744u);
        g.write32(base + 20u, 0x004D0000u - 17736u);
        g.write32(base + 36u, 0x004D0000u - 17724u);
        g.write32(base + 64u, 0u);
        g.cycles(11);
        co_await task_base_tables_then_destruct(g, self, 11u, 0x002B719Cu);
        c.r[v0].sd[0] = static_cast<std::int16_t>(flag & 0xFFFFu);
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            co_await g.invoke(0x00100400u, 0x002B71B4u, self);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_00393350: si el float +1268 es > 0, le resta el float en 0x511710. Si no, segun la media palabra +1272 llama con a0 a
// FUN_003902E0 (4), FUN_00390B80 (3), FUN_003910B0 (2 o 0) o FUN_00391EF0 (1).
Task countdown_then_call_by_state_393350(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = static_cast<std::uint32_t>(g.arg(0));
    const std::uint32_t left = g.read32(base + 1268u);
    c.f[0] = 0u;
    fpu_compare(c, fp::key(left) <= fp::key(c.f[0]));
    g.cycles(7);
    if (!(c.fcr31 & kFpuCondition)) {
        li(c, v1, 0x00510000u);
        c.f[0] = fp::ee::sub(c.fcr31, left, g.read32(0x00510000u + 5904u));
        g.cycles(5);
        g.write32(base + 1268u, c.f[0]);
        co_await g.loop(0x003933F8u);
    } else {
        c.r[a1].d[0] = g.read16(base + 1272u);
        const std::uint64_t state = c.r[a1].d[0];
        li(c, v1, 4u);
        g.cycles(4);
        if (state == 4u) {
            g.cycles(2);
            co_await g.invoke(0x003902E0u, 0x003933F8u);
        } else {
            li(c, v1, 3u);
            g.cycles(3);
            if (state == 3u) {
                g.cycles(2);
                co_await g.invoke(0x00390B80u, 0x003933E8u);
                g.cycles(2);
            } else {
                li(c, v1, 2u);
                g.cycles(3);
                if (state == 2u) {
                    g.cycles(2);
                    co_await g.invoke(0x003910B0u, 0x003933D8u);
                    g.cycles(2);
                } else {
                    li(c, v1, 1u);
                    g.cycles(3);
                    if (state == 1u) {
                        g.cycles(2);
                        co_await g.invoke(0x00391EF0u, 0x003933C8u);
                        g.cycles(2);
                    } else {
                        g.cycles(2);
                        if (state != 0u) {
                            g.cycles(2);
                        } else {
                            g.cycles(2);
                            co_await g.invoke(0x003910B0u, 0x003933B8u);
                            g.cycles(2);
                        }
                    }
                }
            }
        }
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_003AF040: toma el elemento numero +12 de a0 en el arreglo +16 (464 bytes cada uno); escribe a1 en su +160, llama a
// FUN_0015F010 con elemento + 192 (f12 = 0), escribe en +164..+184 los floats +48 y +52 de a0, f12, f13, f12 + el +48 y
// f13 + el +52, llama al metodo +36 de su tabla +8; copia la palabra +0 de a0 a su +424 y llama a FUN_0014B9A0 con (elemento,
// +424 + 672 o 0); llama al metodo +28 de la tabla +16 del objeto +12 del elemento con (objeto, 1) e incrementa +12 de a0.
Task append_item_3af040(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = static_cast<std::uint32_t>(g.arg(0));
    const std::uint32_t index = g.read32(base + 12u);
    li(c, a2, index);
    const std::uint32_t x = c.f[12];
    const std::uint32_t y = c.f[13];
    li(c, v0, g.read32(base + 16u));
    const std::uint32_t left = g.read32(base + 48u);
    const std::uint32_t top = g.read32(base + 52u);
    c.f[12] = 0u;
    li(c, v1, index * 464u);
    const std::uint32_t item = c.r[v0].w[0] + c.r[v1].w[0];
    g.write32(item + 160u, c.r[a1].w[0]);
    g.cycles(26);
    co_await g.invoke(0x0015F010u, 0x003AF0A8u, item + 192u);
    g.write32(item + 164u, left);
    g.write32(item + 168u, top);
    g.write32(item + 172u, x);
    const std::uint32_t right = fp::ee::add(c.fcr31, x, left);
    g.write32(item + 176u, y);
    c.f[0] = fp::ee::add(c.fcr31, y, top);
    g.write32(item + 180u, right);
    g.write32(item + 184u, c.f[0]);
    g.cycles(12);
    co_await g.invoke(g.read32(g.read32(item + 8u) + 36u), 0x003AF0D8u, item);
    li(c, v0, g.read32(base));
    g.write32(item + 424u, c.r[v0].w[0]);
    li(c, a1, g.read32(item + 424u));
    g.cycles(5);
    if (c.r[a1].d[0] != 0u) {
        li(c, a1, c.r[a1].w[0] + 672u);
        g.cycles(1);
    }
    g.cycles(2);
    co_await g.invoke(0x0014B9A0u, 0x003AF0F8u, item, c.r[a1].d[0]);
    const std::uint32_t child = g.read32(item + 12u);
    g.cycles(5);
    co_await g.invoke(g.read32(g.read32(child + 16u) + 28u), 0x003AF10Cu, child, 1u);
    li(c, v1, g.read32(base + 12u) + 1u);
    g.write32(base + 12u, c.r[v1].w[0]);
    g.cycles(12);
    co_return c.r[v0].d[0];
}

// FUN_002600C0: guarda f12, f13 y f14 en +16, +20 y +24. Despues, para cada uno (eje 0, 1 y 2), llama a FUN_00194860,
// FUN_00194830 o FUN_00194820 (que dejan un valor en f0) y a FUN_00194840 con (a0, eje) y f12 = valor guardado - f0. Al
// final llama a FUN_00194810, FUN_00194800 y FUN_001947F0 con a0 y f12 = f12, f13 y f14 originales.
Task store_three_floats_then_calls_2600c0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    const std::uint32_t x = c.f[12];
    const std::uint32_t y = c.f[13];
    const std::uint32_t z = c.f[14];
    g.write32(base + 16u, x);
    g.write32(base + 20u, y);
    g.cycles(14);
    g.write32(base + 24u, z);
    co_await g.invoke(0x00194860u, 0x002600F8u);
    c.f[12] = fp::ee::sub(c.fcr31, x, c.f[0]);
    g.cycles(4);
    co_await g.invoke(0x00194840u, 0x00260108u, self, 0u);
    g.cycles(2);
    co_await g.invoke(0x00194830u, 0x00260110u, self);
    c.f[12] = fp::ee::sub(c.fcr31, y, c.f[0]);
    g.cycles(4);
    co_await g.invoke(0x00194840u, 0x00260120u, self, 1u);
    g.cycles(2);
    co_await g.invoke(0x00194820u, 0x00260128u, self);
    c.f[12] = fp::ee::sub(c.fcr31, z, c.f[0]);
    g.cycles(4);
    co_await g.invoke(0x00194840u, 0x00260138u, self, 2u);
    c.f[12] = x;
    g.cycles(3);
    co_await g.invoke(0x00194810u, 0x00260144u, self);
    c.f[12] = y;
    g.cycles(3);
    co_await g.invoke(0x00194800u, 0x00260150u, self);
    c.f[12] = z;
    g.cycles(3);
    co_await g.invoke(0x001947F0u, 0x0026015Cu, self);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_002B72C0: si el byte +92 no es 0 y el float +76 no es < 180.0f, copia el float +84 a +76. Si ademas la palabra +96
// no es -1, deja 1.0f en la pila y llama dos veces a get_game_001363C0; si +96 es >= 0 llama a FUN_001CF3B0 con (palabra
// +4 de la palabra juego::reproductor_flujos + 40 * (+96), direccion del 1.0f).
Task reset_angle_then_call_1cf3b0_2b72c0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    const std::uint32_t frame = c.r[sp].w[0];
    c.r[v1].d[0] = g.read8(base + 92u);
    g.cycles(6);
    if (c.r[v1].d[0] != 0u) {
        const std::uint32_t angle = g.read32(base + 76u);
        li(c, v1, 0x43340000u);
        c.f[0] = 0x43340000u;
        fpu_compare(c, fp::key(angle) < fp::key(c.f[0]));
        g.cycles(7);
        if ((c.fcr31 & kFpuCondition) == 0) {
            c.f[0] = g.read32(base + 84u);
            li(c, v1, 0xFFFFFFFFu);
            g.write32(base + 76u, c.f[0]);
            li(c, a1, g.read32(base + 96u));
            g.cycles(6);
            if (c.r[a1].d[0] != c.r[v1].d[0]) {
                li(c, v0, 0x3F800000u);
                g.write32(frame + 44u, 0x3F800000u);
                g.cycles(4);
                const std::int64_t index = static_cast<std::int32_t>(g.read32(base + 96u));
                co_await g.invoke(0x001363C0u, 0x002B731Cu);
                g.cycles(2);
                const std::uint64_t game = co_await g.invoke(0x001363C0u, 0x002B7324u);
                g.cycles(2);
                li(c, v1, g.read32(static_cast<std::uint32_t>(game) + juego::reproductor_flujos));
                if (index >= 0) {
                    li(c, v0, g.read32(c.r[v1].w[0] + 4u));
                    li(c, v1, static_cast<std::uint32_t>(index) * 40u);
                    g.cycles(7);
                    co_await g.invoke(0x001CF3B0u, 0x002B7348u, c.r[v0].w[0] + c.r[v1].w[0], frame + 44u);
                }
            }
        }
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_002B6F60: si la palabra +68 no es 0 llama al metodo +156 de su tabla +768 con a1 = 1; pone +68 y +72 en 0. Si la
// palabra +96 no es -1, llama dos veces a get_game_001363C0 y, si +96 es >= 0, a FUN_001CF3B0 con (palabra +4 de la
// palabra juego::reproductor_flujos + 40 * (+96), direccion de un 0 en la pila); despues pone +96 en -1.
Task release_then_stop_entry_2b6f60(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    const std::uint32_t frame = c.r[sp].w[0];
    li(c, a0, g.read32(base + 68u));
    g.cycles(8);
    if (c.r[a0].d[0] != 0u) {
        g.cycles(4);
        co_await g.invoke(g.read32(g.read32(c.r[a0].w[0] + 768u) + 156u), 0x002B6F90u, c.r[a0].d[0], 1u);
    }
    g.write32(base + 68u, 0u);
    li(c, v1, 0xFFFFFFFFu);
    g.write32(base + 72u, 0u);
    li(c, a0, g.read32(base + 96u));
    g.cycles(6);
    if (c.r[a0].d[0] == c.r[v1].d[0]) {
        g.cycles(6);
        co_return c.r[v0].d[0];
    }
    g.write32(frame + 60u, 0u);
    g.cycles(3);
    const std::int64_t index = static_cast<std::int32_t>(g.read32(base + 96u));
    co_await g.invoke(0x001363C0u, 0x002B6FBCu);
    g.cycles(2);
    const std::uint64_t game = co_await g.invoke(0x001363C0u, 0x002B6FC4u);
    g.cycles(2);
    li(c, v1, g.read32(static_cast<std::uint32_t>(game) + juego::reproductor_flujos));
    if (index >= 0) {
        li(c, v0, g.read32(c.r[v1].w[0] + 4u));
        li(c, v1, static_cast<std::uint32_t>(index) * 40u);
        g.cycles(7);
        co_await g.invoke(0x001CF3B0u, 0x002B6FF4u, c.r[v0].w[0] + c.r[v1].w[0], frame + 60u);
        g.cycles(2);
        li(c, v1, 0xFFFFFFFFu);
        co_await g.loop(0x002B6FD0u);
    } else {
        li(c, v1, 0xFFFFFFFFu);
        g.cycles(1);
    }
    g.cycles(2);
    g.write32(base + 96u, c.r[v1].w[0]);
    co_await g.loop(0x002B6FA8u);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_003C2A50: llama a FUN_00255CC0. Toma el objeto en la palabra +188; con FUN_0025A370 calcula
// (float en lo devuelto) / 2 - (float +164 del objeto) / 2, y con lo que devuelve FUN_0025A430 (x, y, z) arma en la pila
// (x + eso, y + 32.0f, z + 2.0f, 1.0f) y llama a FUN_0014C5C0 con (objeto, pila). Despues llama a FUN_0025A1C0 y a
// FUN_0015F010 con (objeto + 192, f12 = f0 devuelto) y al metodo +36 de la tabla +8 del objeto.
Task place_then_call_14c5c0_3c2a50(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t frame = c.r[sp].w[0];
    g.cycles(7);
    co_await g.invoke(0x00255CC0u, 0x003C2A6Cu);
    const std::uint64_t object = word(g.read32(static_cast<std::uint32_t>(self) + 188u));
    const std::uint32_t obj = static_cast<std::uint32_t>(object);
    const std::uint32_t width = g.read32(obj + 164u);
    g.cycles(4);
    const std::uint64_t size = co_await g.invoke(0x0025A370u, 0x003C2A7Cu, self);
    const std::uint32_t full = g.read32(static_cast<std::uint32_t>(size));
    li(c, v0, 0x40000000u);
    c.f[0] = fp::ee::div(c.fcr31, width, 0x40000000u);
    const std::uint32_t half = fp::ee::div(c.fcr31, full, 0x40000000u);
    const std::uint32_t offset = fp::ee::sub(c.fcr31, half, c.f[0]);
    g.cycles(12);
    const std::uint64_t place = co_await g.invoke(0x0025A430u, 0x003C2AACu, self);
    const std::uint32_t p = static_cast<std::uint32_t>(place);
    li(c, v1, 0x40000000u);
    c.f[0] = fp::ee::add(c.fcr31, g.read32(p), offset);
    const std::uint32_t depth = fp::ee::add(c.fcr31, g.read32(p + 8u), 0x40000000u);
    li(c, v1, 0x3F800000u);
    g.write32(frame + 76u, 0x3F800000u);
    const std::uint32_t height = fp::ee::add(c.fcr31, g.read32(p + 4u), 0x42000000u);
    g.write32(frame + 72u, depth);
    g.write32(frame + 68u, height);
    g.cycles(18);
    g.write32(frame + 64u, c.f[0]);
    co_await g.invoke(0x0014C5C0u, 0x003C2AF4u, object, frame + 64u);
    g.cycles(2);
    co_await g.invoke(0x0025A1C0u, 0x003C2AFCu, self);
    c.f[12] = c.f[0];
    g.cycles(3);
    co_await g.invoke(0x0015F010u, 0x003C2B08u, obj + 192u);
    g.cycles(4);
    co_await g.invoke(g.read32(g.read32(obj + 8u) + 36u), 0x003C2B18u, object);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_0037D210: si a1 no es 0, toma dos medias palabras con FUN_003952D0 (pila + 72 y pila + 76, cada una con la
// palabra +100), llama a FUN_003C1B30 con (+100, a2, media palabra +78 - media palabra +72 + 1) y a FUN_003BDB50 con
// (+88, lo devuelto, 1) y guarda a2 en +96; devuelve 0. Si a1 es 0, llama a FUN_003BDB10 con +88; si la palabra +64 de
// +88 es 0, llama dos veces a get_game_001363C0 y a sound_bank_play_001CC8C0 con (juego::banco_sonidos de lo devuelto,
// 3, 127, 64) y devuelve 1; si no, devuelve 0.
Task select_or_play_sound_37d210(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    const std::uint64_t value = g.arg(2);
    const std::uint32_t frame = c.r[sp].w[0];
    g.cycles(8);
    if (c.r[a1].d[0] != 0u) {
        g.cycles(3);
        co_await g.invoke(0x003952D0u, 0x0037D288u, frame + 72u, g.read32(base + 100u));
        const std::uint32_t first = g.read16(frame + 72u);
        g.cycles(4);
        co_await g.invoke(0x003952D0u, 0x0037D298u, frame + 76u, g.read32(base + 100u));
        li(c, v0, g.read16(frame + 78u) - first);
        g.cycles(6);
        const std::uint64_t item =
            co_await g.invoke(0x003C1B30u, 0x0037D2B0u, g.read32(base + 100u), value, c.r[v0].w[0] + 1u);
        g.cycles(4);
        co_await g.invoke(0x003BDB50u, 0x0037D2C0u, g.read32(base + 88u), item, 1u);
        g.cycles(2);
        g.write32(base + 96u, static_cast<std::uint32_t>(value));
        co_await g.loop(0x0037D274u);
    } else {
        g.cycles(2);
        co_await g.invoke(0x003BDB10u, 0x0037D238u, g.read32(base + 88u));
        li(c, v0, g.read32(g.read32(base + 88u) + 64u));
        g.cycles(4);
        if (c.r[v0].d[0] == 0u) {
            g.cycles(2);
            co_await g.invoke(0x001363C0u, 0x0037D250u);
            g.cycles(2);
            const std::uint64_t game = co_await g.invoke(0x001363C0u, 0x0037D258u);
            g.cycles(5);
            co_await g.invoke(0x001CC8C0u, 0x0037D26Cu, g.read32(static_cast<std::uint32_t>(game) + juego::banco_sonidos),
                              3u, 127u, 64u);
            g.cycles(2);
            li(c, v0, 1u);
            g.cycles(6);
            co_return c.r[v0].d[0];
        }
    }
    g.cycles(2);
    c.r[v0].d[0] = 0u;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_003B01C0: si la palabra +8 no es 0, llama al metodo +24 de la tabla +12 y, si devuelve distinto de 0, pone el byte
// +4 en 1. Si es 0: cuando el float +32 no es < +36 llama al metodo +20 de la tabla +12; si no, suma a +32 el float en
// 0x510000+5904, lo limita a +36 y llama a FUN_003B0280.
Task step_value_3b01c0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    li(c, v0, g.read32(base + 8u));
    g.cycles(6);
    if (c.r[v0].d[0] == 0u) {
        const std::uint32_t value = g.read32(base + 32u);
        c.f[0] = g.read32(base + 36u);
        fpu_compare(c, fp::key(value) < fp::key(c.f[0]));
        g.cycles(5);
        if (!(c.fcr31 & kFpuCondition)) {
            g.cycles(4);
            co_await g.invoke(g.read32(g.read32(base + 12u) + 20u), 0x003B0238u);
            g.cycles(2);
            co_await g.loop(0x003B0220u);
        } else {
            li(c, v0, 0x00510000u);
            c.f[0] = fp::ee::add(c.fcr31, g.read32(base + 32u), g.read32(0x00510000u + 5904u));
            g.write32(base + 32u, c.f[0]);
            const std::uint32_t limit = g.read32(base + 36u);
            c.f[0] = g.read32(base + 32u);
            fpu_compare(c, fp::key(c.f[0]) <= fp::key(limit));
            g.cycles(10);
            if ((c.fcr31 & kFpuCondition) == 0) {
                g.write32(base + 32u, limit);
                g.cycles(1);
            }
            g.cycles(2);
            co_await g.invoke(0x003B0280u, 0x003B0220u, self);
        }
        g.cycles(5);
        co_return c.r[v0].d[0];
    }
    g.cycles(4);
    co_await g.invoke(g.read32(g.read32(base + 12u) + 24u), 0x003B0250u);
    g.cycles(2);
    if (c.r[v0].d[0] != 0u) {
        li(c, v1, 1u);
        g.cycles(3);
        g.write8(base + 4u, 1u);
        co_await g.loop(0x003B0220u);
        g.cycles(2);
    } else {
        g.cycles(1);
    }
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_003BFE90: si la media palabra +0 es 0, le suma 1 y pone 0 en la media palabra +60 cuando la palabra +68 es 0 o cuando
// la media palabra +104 de la palabra +64 es 3. Despues, si +0 es 1 y la media palabra +104 de la palabra +64 es 3: si +68
// no es 0 llama a FUN_003BF860 con (+68, a0) y a FUN_003C0200 con (a0, 1); pone 1 en el byte +163 de la palabra +64, 2 en
// +76 y 0 en las medias palabras +0 y +60.
Task advance_steps_3bfe90(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    c.r[v1].d[0] = g.read16(base);
    g.cycles(6);
    if (c.r[v1].d[0] == 0u) {
        li(c, v1, g.read32(base + 68u));
        g.cycles(3);
        if (c.r[v1].d[0] != 0u) {
            li(c, v1, 3u);
            c.r[a0].d[0] = g.read16(g.read32(base + 64u) + 104u);
            g.cycles(5);
            if (c.r[a0].d[0] == 3u) {
                li(c, v1, g.read16(base) + 1u);
                g.write16(base, c.r[v1].w[0]);
                g.cycles(5);
                g.write16(base + 60u, 0u);
            }
        } else {
            li(c, v1, g.read16(base) + 1u);
            g.write16(base, c.r[v1].w[0]);
            g.write16(base + 60u, 0u);
            g.cycles(4);
        }
    }
    c.r[a0].d[0] = g.read16(base);
    li(c, v1, 1u);
    g.cycles(4);
    if (c.r[a0].d[0] == 1u) {
        li(c, v1, 3u);
        c.r[a0].d[0] = g.read16(g.read32(base + 64u) + 104u);
        g.cycles(5);
        if (c.r[a0].d[0] == 3u) {
            const std::uint32_t other = g.read32(base + 68u);
            li(c, a0, other);
            g.cycles(3);
            if (c.r[a0].d[0] != 0u) {
                g.cycles(2);
                co_await g.invoke(0x003BF860u, 0x003BFF24u, other, self);
                g.cycles(3);
                co_await g.invoke(0x003C0200u, 0x003BFF30u, self, 1u);
            }
            li(c, a0, g.read32(base + 64u));
            li(c, a1, 1u);
            li(c, v1, 2u);
            g.write8(c.r[a0].w[0] + 163u, 1u);
            g.write32(base + 76u, 2u);
            g.write16(base, 0u);
            g.write16(base + 60u, 0u);
            g.cycles(7);
        }
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_00358F90: si a0 no es 0, escribe las tablas 0x4D0000-6384, -6376 y -6364 en +56, +20 y +36. Llama a
// destroy_new_array_00101F90 con (+64, 0x150000-10080) y con (+68, texture_destruct_0014D560) y pone esas palabras en 0.
// Si +60 no es 0 llama al metodo +8 de su tabla +12 con (+60, 1); si +84 no es 0 llama al metodo +8 de su tabla +176 con
// (+84, 1). Pone en 0 +60, +84 y +80 y llama a task_destruct_00136DC0 con (a0, 0). Si la media palabra baja de a1 (con
// signo) es > 0, llama a operator_delete_00100400 con a0. Devuelve a0.
Task destruct_arrays_then_delete_358f90(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    const std::uint64_t flag = c.r[a1].d[0];
    g.cycles(7);
    if (self != 0u) {
        li(c, v1, 0x004D0000u - 6376u);
        li(c, v0, 0x004D0000u - 6364u);
        g.write32(base + 56u, 0x004D0000u - 6384u);
        g.write32(base + 20u, 0x004D0000u - 6376u);
        g.write32(base + 36u, 0x004D0000u - 6364u);
        g.cycles(13);
        co_await g.invoke(0x00101F90u, 0x00358FE0u, g.read32(base + 64u), 0x00150000u - 10080u);
        g.write32(base + 64u, 0u);
        g.cycles(5);
        co_await g.invoke(0x00101F90u, 0x00358FF4u, g.read32(base + 68u), 0x00150000u - 10912u);
        g.write32(base + 68u, 0u);
        const std::uint32_t first = g.read32(base + 60u);
        li(c, a0, first);
        g.cycles(4);
        if (c.r[a0].d[0] != 0u) {
            g.cycles(4);
            co_await g.invoke(g.read32(g.read32(first + 12u) + 8u), 0x00359014u, first, 1u);
        }
        g.write32(base + 60u, 0u);
        const std::uint32_t second = g.read32(base + 84u);
        li(c, a0, second);
        g.cycles(4);
        if (c.r[a0].d[0] != 0u) {
            g.cycles(4);
            co_await g.invoke(g.read32(g.read32(second + 176u) + 8u), 0x00359034u, second, 1u);
        }
        g.write32(base + 84u, 0u);
        g.cycles(5);
        g.write32(base + 80u, 0u);
        co_await g.invoke(0x00136DC0u, 0x00359048u, self, 0u);
        c.r[v0].sd[0] = static_cast<std::int16_t>(flag & 0xFFFFu);
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            co_await g.invoke(0x00100400u, 0x00359060u, self);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_0037CAC0: si a0 no es 0, escribe las tablas 0x4D0000-3840, -3832 y -3820 en +56, +20 y +36, despues las tablas
// 0x4D0000-3744, -3736 y -3724, y llama al metodo +84 de la tabla de +56 con a0; despues task_base_tables_then_destruct.
// Si la media palabra baja de a1 (con signo) es > 0, llama a operator_delete_00100400 con a0. Devuelve a0.
Task tables_method_then_destruct_37cac0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    const std::uint64_t flag = c.r[a1].d[0];
    g.cycles(7);
    if (self != 0u) {
        g.write32(base + 56u, 0x004D0000u - 3840u);
        g.write32(base + 20u, 0x004D0000u - 3832u);
        g.write32(base + 36u, 0x004D0000u - 3820u);
        g.cycles(10);
        li(c, v1, 0x004D0000u - 3736u);
        li(c, v0, 0x004D0000u - 3724u);
        g.write32(base + 56u, 0x004D0000u - 3744u);
        g.write32(base + 20u, 0x004D0000u - 3736u);
        g.write32(base + 36u, 0x004D0000u - 3724u);
        g.cycles(13);
        co_await g.invoke(g.read32(g.read32(base + 56u) + 84u), 0x0037CB38u);
        g.cycles(2);
        co_await task_base_tables_then_destruct(g, self, 12u, 0x0037CB70u);
        c.r[v0].sd[0] = static_cast<std::int16_t>(flag & 0xFFFFu);
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            co_await g.invoke(0x00100400u, 0x0037CB88u, self);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// Comun a FUN_002B6590, FUN_002B69E0 y FUN_002B7010: si a0 no es 0, escribe las tablas `t56`, `t56` + 8 y `t56` + 20 en
// +56, +20 y +36 y llama al metodo +84 de la tabla de +56 con a0. Despues escribe las tablas 0x4D0000-17744, -17736 y
// -17724, pone en 0 +64 y sigue con task_base_tables_then_destruct. Si la media palabra baja de a1 (con signo) es > 0,
// llama a operator_delete_00100400 con a0. Devuelve a0. Los retornos son back, back + 100 y back + 124.
static Task tables_method_then_2b5cf0_tables(Guest &g, std::uint32_t t56, std::uint32_t back) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    const std::uint64_t flag = c.r[a1].d[0];
    g.cycles(7);
    if (self != 0u) {
        li(c, v1, t56 + 8u);
        li(c, v0, t56 + 20u);
        g.write32(base + 56u, t56);
        g.write32(base + 20u, t56 + 8u);
        g.write32(base + 36u, t56 + 20u);
        g.cycles(13);
        co_await g.invoke(g.read32(g.read32(base + 56u) + 84u), back);
        g.cycles(2);
        li(c, v1, 0x004D0000u - 17736u);
        li(c, v0, 0x004D0000u - 17724u);
        g.write32(base + 56u, 0x004D0000u - 17744u);
        g.write32(base + 20u, 0x004D0000u - 17736u);
        g.write32(base + 36u, 0x004D0000u - 17724u);
        g.cycles(11);
        g.write32(base + 64u, 0u);
        co_await task_base_tables_then_destruct(g, self, 12u, back + 100u);
        c.r[v0].sd[0] = static_cast<std::int16_t>(flag & 0xFFFFu);
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            co_await g.invoke(0x00100400u, back + 124u, self);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_002B6590: tables_method_then_2b5cf0_tables con tablas 0x4D0000-17648, -17640 y -17628.
Task tables_method_then_destruct_2b6590(Guest &g) {
    return tables_method_then_2b5cf0_tables(g, 0x004D0000u - 17648u, 0x002B65E0u);
}

// FUN_002B69E0: tables_method_then_2b5cf0_tables con tablas 0x4D0000-17552, -17544 y -17532.
Task tables_method_then_destruct_2b69e0(Guest &g) {
    return tables_method_then_2b5cf0_tables(g, 0x004D0000u - 17552u, 0x002B6A30u);
}

// FUN_002B7010: tables_method_then_2b5cf0_tables con tablas 0x4D0000-17456, -17448 y -17436.
Task tables_method_then_destruct_2b7010(Guest &g) {
    return tables_method_then_2b5cf0_tables(g, 0x004D0000u - 17456u, 0x002B7060u);
}

// FUN_00259FA0: guarda 0.1f * float +84 y llama al metodo +156 de la tabla +56 (deja un valor en f0). Si la media palabra
// +104 es 4: f12 = f0 - lo guardado; si f12 <= 0 llama al metodo +116 y pone 1 en +104, si no llama al metodo +152. Si +104
// es 2: f12 = f0 + lo guardado; si f12 no es < 1.0f deja f12 = 1.0f y pone 3 en +104; despues llama al metodo +152.
Task step_by_tenth_259fa0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    li(c, v0, 0x3DCCCCCDu);
    c.f[0] = 0x3DCCCCCDu;
    const std::uint32_t step = fp::ee::mul(c.fcr31, c.f[0], g.read32(base + 84u));
    g.cycles(13);
    co_await g.invoke(g.read32(g.read32(base + 56u) + 156u), 0x00259FD4u);
    c.r[a0].d[0] = g.read16(base + 104u);
    li(c, v1, 4u);
    g.cycles(4);
    if (c.r[a0].d[0] != 4u) {
        li(c, v1, 2u);
        g.cycles(3);
        if (c.r[a0].d[0] != 2u) {
            g.cycles(2);
        } else {
            c.f[12] = fp::ee::add(c.fcr31, c.f[0], step);
            li(c, v0, 0x3F800000u);
            c.f[0] = 0x3F800000u;
            fpu_compare(c, fp::key(c.f[12]) < fp::key(c.f[0]));
            g.cycles(7);
            if ((c.fcr31 & kFpuCondition) == 0) {
                li(c, v0, 3u);
                c.f[12] = c.f[0];
                g.write16(base + 104u, 3u);
                g.cycles(3);
            }
            g.cycles(4);
            co_await g.invoke(g.read32(g.read32(base + 56u) + 152u), 0x0025A030u, self);
            g.cycles(2);
        }
    } else {
        c.f[12] = fp::ee::sub(c.fcr31, c.f[0], step);
        c.f[0] = 0u;
        fpu_compare(c, fp::key(c.f[12]) <= fp::key(c.f[0]));
        g.cycles(6);
        if ((c.fcr31 & kFpuCondition) != 0) {
            g.cycles(4);
            co_await g.invoke(g.read32(g.read32(base + 56u) + 116u), 0x0025A078u, self);
            li(c, v1, 1u);
            g.cycles(3);
            g.write16(base + 104u, 1u);
            co_await g.loop(0x0025A060u);
        } else {
            g.cycles(4);
            co_await g.invoke(g.read32(g.read32(base + 56u) + 152u), 0x0025A060u, self);
        }
    }
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// Comun a FUN_0037FE40 y FUN_00382180 despues de task_construct_00136ED0: escribe las tablas 0x4C0000+14016, +14024 y
// +14036 en +56, +20 y +36, 0 en la media palabra +60, las tablas 0x4D0000-3744, -3736 y -3724, 0 en +64, +68 y +72 y las
// tablas 0x4D0000-3840, -3832 y -3820. No es corrutina.
static void write_tables_3840(Guest &g, std::uint32_t base) {
    g.write32(base + 56u, 0x004C0000u + 14016u);
    g.write32(base + 20u, 0x004C0000u + 14024u);
    g.write32(base + 36u, 0x004C0000u + 14036u);
    g.write16(base + 60u, 0u);
    g.write32(base + 56u, 0x004D0000u - 3744u);
    g.write32(base + 20u, 0x004D0000u - 3736u);
    g.write32(base + 36u, 0x004D0000u - 3724u);
    g.write32(base + 64u, 0u);
    g.write32(base + 68u, 0u);
    g.write32(base + 72u, 0u);
    g.write32(base + 56u, 0x004D0000u - 3840u);
    g.write32(base + 20u, 0x004D0000u - 3832u);
    g.write32(base + 36u, 0x004D0000u - 3820u);
}

// FUN_0037FE40: llama a task_construct_00136ED0 con (a0, 1536) y a write_tables_3840. Despues escribe las tablas
// 0x4D0000-1792, -1784 y -1772, 0 en +76, 255 en las medias palabras +80 y +82, 0 en +84 y +86 y las tablas 0x4D0000-2688,
// -2680 y -2668. Devuelve a0.
Task construct_with_tables_37fe40(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    g.cycles(6);
    co_await g.invoke(0x00136ED0u, 0x0037FE58u, self, 1536u);
    write_tables_3840(g, base);
    g.write32(base + 56u, 0x004D0000u - 1792u);
    g.write32(base + 20u, 0x004D0000u - 1784u);
    g.write32(base + 36u, 0x004D0000u - 1772u);
    g.write32(base + 76u, 0u);
    g.write16(base + 80u, 255u);
    g.write16(base + 82u, 255u);
    g.write16(base + 84u, 0u);
    g.write16(base + 86u, 0u);
    g.write32(base + 56u, 0x004D0000u - 2688u);
    g.write32(base + 20u, 0x004D0000u - 2680u);
    g.write32(base + 36u, 0x004D0000u - 2668u);
    li(c, a0, 0x004D0000u - 2680u);
    li(c, a1, 0x004D0000u - 2688u);
    li(c, a2, 255u);
    li(c, a3, 0x004D0000u - 1772u);
    li(c, v1, 0x004D0000u - 2668u);
    c.r[v0].d[0] = self;
    g.cycles(60);
    co_return c.r[v0].d[0];
}

// FUN_00382180: llama a task_construct_00136ED0 con (a0, 1536) y a write_tables_3840. Despues escribe las tablas
// 0x4D0000-2176, -2168 y -2156, 0 en +76, +80 y +84, 255 en las medias palabras +88 a +98 y 0 en +100, +132, +136, +140 y
// +144. Devuelve a0.
Task construct_with_tables_382180(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    g.cycles(6);
    co_await g.invoke(0x00136ED0u, 0x00382198u, self, 1536u);
    write_tables_3840(g, base);
    g.write32(base + 56u, 0x004D0000u - 2176u);
    g.write32(base + 20u, 0x004D0000u - 2168u);
    g.write32(base + 36u, 0x004D0000u - 2156u);
    g.write32(base + 76u, 0u);
    g.write32(base + 80u, 0u);
    g.write32(base + 84u, 0u);
    for (std::uint32_t offset = 88u; offset <= 98u; offset += 2u) {
        g.write16(base + offset, 255u);
    }
    g.write32(base + 100u, 0u);
    g.write32(base + 132u, 0u);
    g.write32(base + 136u, 0u);
    g.write32(base + 140u, 0u);
    g.write32(base + 144u, 0u);
    li(c, a0, 0x004D0000u - 2156u);
    li(c, a1, 0x004D0000u - 2168u);
    li(c, a2, 0x004D0000u - 2176u);
    li(c, a3, 0x004D0000u - 3820u);
    li(c, v1, 255u);
    c.r[v0].d[0] = self;
    g.cycles(60);
    co_return c.r[v0].d[0];
}

// FUN_0025A910: si a0 no es 0, escribe 0x4D0000-25104 en +36 y 0x4D0000-25060 en +64 y llama al metodo +80 de la tabla de
// +36 con a0; despues sprite_destruct_0014C0B0 con (a0 + 464, -1) y con (a0 + 80, -1). Escribe 0x4C0000-26128 en +64 y
// llama al metodo +12 de esa tabla con a0 + 48. Escribe 0x4D0000-26160 y despues 0x4D0000-26208 en +36. Si la media palabra
// baja de a1 (con signo) es > 0, llama a operator_delete_00100400 con a0. Devuelve a0.
Task destruct_sprites_then_delete_25a910(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    const std::uint64_t flag = c.r[a1].d[0];
    g.cycles(7);
    if (self != 0u) {
        li(c, v1, 0x004D0000u - 25104u);
        li(c, v0, 0x004D0000u - 25060u);
        g.write32(base + 36u, 0x004D0000u - 25104u);
        g.write32(base + 64u, 0x004D0000u - 25060u);
        g.cycles(10);
        co_await g.invoke(g.read32(g.read32(base + 36u) + 80u), 0x0025A954u);
        g.cycles(3);
        co_await g.invoke(0x0014C0B0u, 0x0025A960u, base + 464u, 0xFFFFFFFFu);
        g.cycles(3);
        co_await g.invoke(0x0014C0B0u, 0x0025A96Cu, base + 80u, 0xFFFFFFFFu);
        const std::uint32_t member = base + 48u;
        li(c, a0, member);
        g.cycles(3);
        if (c.r[a0].d[0] != 0u) {
            li(c, v0, 0x004C0000u - 26128u);
            g.write32(base + 64u, 0x004C0000u - 26128u);
            g.cycles(7);
            co_await g.invoke(g.read32(g.read32(member + 16u) + 12u), 0x0025A9D8u, member);
            g.cycles(2);
            co_await g.loop(0x0025A978u);
        }
        g.cycles(2);
        li(c, v0, 0x004D0000u - 26160u);
        g.cycles(4);
        g.write32(base + 36u, 0x004D0000u - 26160u);
        li(c, v0, 0x004D0000u - 26208u);
        g.write32(base + 36u, 0x004D0000u - 26208u);
        g.cycles(3);
        c.r[v0].sd[0] = static_cast<std::int16_t>(flag & 0xFFFFu);
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            co_await g.invoke(0x00100400u, 0x0025A9B4u, self);
        }
    }
    g.cycles(2);
    c.r[v0].d[0] = self;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_002B6270: si a0 no es 0, escribe las tablas 0x4D0000-17920, -17912 y -17900 en +56, +20 y +36. Si +60 no es 0 llama
// al metodo +44 de su tabla +56 con (+60, 1); si +64 no es 0, al metodo +8 de su tabla +8 con (+64, 1); si +68 no es 0, al
// metodo +8 de su tabla +12 con (+68, 1); pone cada palabra en 0. Llama a destroy_new_array_00101F90 con (+72,
// texture_destruct_0014D560), pone +72 en 0 y llama a task_destruct_00136DC0 con (a0, 0). Si la media palabra baja de a1
// (con signo) es > 0, llama a operator_delete_00100400 con a0. Devuelve a0.
Task release_children_then_destruct_2b6270(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    const std::uint64_t flag = c.r[a1].d[0];
    g.cycles(7);
    if (self != 0u) {
        li(c, v1, 0x004D0000u - 17912u);
        li(c, v0, 0x004D0000u - 17900u);
        g.write32(base + 56u, 0x004D0000u - 17920u);
        g.write32(base + 20u, 0x004D0000u - 17912u);
        g.write32(base + 36u, 0x004D0000u - 17900u);
        const std::uint32_t first = g.read32(base + 60u);
        li(c, a0, first);
        g.cycles(12);
        if (c.r[a0].d[0] != 0u) {
            g.cycles(4);
            co_await g.invoke(g.read32(g.read32(first + 56u) + 44u), 0x002B62CCu, first, 1u);
        }
        g.write32(base + 60u, 0u);
        const std::uint32_t second = g.read32(base + 64u);
        li(c, a0, second);
        g.cycles(4);
        if (c.r[a0].d[0] != 0u) {
            g.cycles(4);
            co_await g.invoke(g.read32(g.read32(second + 8u) + 8u), 0x002B62ECu, second, 1u);
        }
        g.write32(base + 64u, 0u);
        const std::uint32_t third = g.read32(base + 68u);
        li(c, a0, third);
        g.cycles(4);
        if (c.r[a0].d[0] != 0u) {
            g.cycles(4);
            co_await g.invoke(g.read32(g.read32(third + 12u) + 8u), 0x002B630Cu, third, 1u);
        }
        g.write32(base + 68u, 0u);
        g.cycles(5);
        co_await g.invoke(0x00101F90u, 0x002B6320u, g.read32(base + 72u), 0x00150000u - 10912u);
        g.cycles(4);
        g.write32(base + 72u, 0u);
        co_await g.invoke(0x00136DC0u, 0x002B6330u, self, 0u);
        c.r[v0].sd[0] = static_cast<std::int16_t>(flag & 0xFFFFu);
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            co_await g.invoke(0x00100400u, 0x002B6348u, self);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_00337740: si a0 no es 0, escribe 0x4D0000-10608 en +8, 0x4D0000-10480 en +16 de la palabra +12, 0x4D0000-10560 en
// +216, 0x4D0000-10540 en +220, 0x4D0000-10492 en +416 y (a0 + 436 - palabra +12) en +20 de la palabra +12; llama al metodo
// +24 de la tabla de +8 con a0, a texture_destruct_0014D560 con (a0 + 356, 0) y a sprite_destruct_0014C0B0 con (a0, 0). Si
// a1 no es 0, escribe 0x4C0000-26128 en +452 y llama al metodo +12 de esa tabla con a0 + 436. Si la media palabra baja de
// a1 (con signo) es > 0, llama a operator_delete_00100400 con a0. Devuelve a0.
Task destruct_texture_sprite_337740(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    const std::uint64_t flag = c.r[a1].d[0];
    g.cycles(7);
    if (self != 0u) {
        g.write32(base + 8u, 0x004D0000u - 10608u);
        const std::uint32_t first = g.read32(base + 12u);
        g.write32(first + 16u, 0x004D0000u - 10480u);
        g.write32(base + 216u, 0x004D0000u - 10560u);
        g.write32(base + 220u, 0x004D0000u - 10540u);
        g.write32(base + 416u, 0x004D0000u - 10492u);
        const std::uint32_t second = g.read32(base + 12u);
        const std::uint32_t distance = base + 436u - second;
        g.write32(second + 20u, distance);
        li(c, t0, 0x004D0000u - 10480u);
        li(c, a3, first);
        li(c, a2, 0x004D0000u - 10560u);
        li(c, a1, 0x004D0000u - 10540u);
        li(c, v1, second);
        li(c, v0, distance);
        g.cycles(24);
        co_await g.invoke(g.read32(g.read32(base + 8u) + 24u), 0x003377BCu);
        g.cycles(3);
        co_await g.invoke(0x0014D560u, 0x003377C8u, base + 356u, 0u);
        g.cycles(3);
        co_await g.invoke(0x0014C0B0u, 0x003377D4u, self, 0u);
        g.cycles(2);
        if (flag != 0u) {
            const std::uint32_t member = base + 436u;
            li(c, a0, member);
            g.cycles(3);
            if (c.r[a0].d[0] != 0u) {
                li(c, v0, 0x004C0000u - 26128u);
                g.write32(base + 452u, 0x004C0000u - 26128u);
                g.cycles(7);
                co_await g.invoke(g.read32(g.read32(member + 16u) + 12u), 0x00337804u, member);
            }
        }
        c.r[v0].sd[0] = static_cast<std::int16_t>(flag & 0xFFFFu);
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            co_await g.invoke(0x00100400u, 0x0033781Cu, self);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_003576B0: deja en a2 sus 16 bits bajos y llama a FUN_00321840 con los argumentos que recibio. Despues escribe las
// palabras +144 a +168 (dos veces, con valores distintos), +0, +84 y +88 con direcciones fijas, 0 en +172, +176, +180 y el
// byte +184 y 1 en el byte +185. Devuelve a0.
Task call_321840_then_tables_3576b0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    c.r[a2].d[0] &= 0xFFFFu;
    g.cycles(6);
    co_await g.invoke(0x00321840u, 0x003576C8u);
    g.write32(base + 144u, 0x004C0000u - 10432u);
    g.write32(base + 148u, 0x004D0000u - 6864u);
    g.write32(base + 152u, 0x004D0000u - 6880u);
    g.write32(base + 156u, 0x004D0000u - 6896u);
    g.write32(base + 160u, 0x004D0000u - 6912u);
    g.write32(base + 164u, 0x004D0000u - 6928u);
    g.write32(base + 168u, 0x004D0000u - 6944u);
    g.write32(base, 0x004D0000u - 6848u);
    g.write32(base + 84u, 0x004D0000u - 6832u);
    g.write32(base + 88u, 0x004D0000u - 6816u);
    g.write32(base + 144u, 0x004D0000u - 6792u);
    g.write32(base + 148u, 0x004D0000u - 6776u);
    g.write32(base + 152u, 0x004D0000u - 6760u);
    g.write32(base + 156u, 0x004D0000u - 6744u);
    g.write32(base + 160u, 0x004D0000u - 6728u);
    g.write32(base + 164u, 0x004D0000u - 6712u);
    g.write32(base + 168u, 0x004D0000u - 6696u);
    g.write32(base + 172u, 0u);
    g.write32(base + 176u, 0u);
    g.write32(base + 180u, 0u);
    g.write8(base + 184u, 0u);
    g.write8(base + 185u, 1u);
    li(c, v1, 1u);
    c.r[v0].d[0] = self;
    g.cycles(62);
    co_return c.r[v0].d[0];
}

// FUN_0037D7E0: si a1 no es 0, pone 1 en el byte +88, llama a FUN_003C2880 con a2 y a FUN_003BDB50 con (+92, lo que
// devolvio, 0), guarda a2 en +100 y devuelve 0. Si a1 es 0 y el byte +88 es 0, llama dos veces a get_game_001363C0 y a
// sound_bank_play_001CC8C0 con (palabra juego::banco_sonidos, 3, 127, 64) y devuelve 1. Si no, llama a FUN_003BDB10 con
// +92, escribe -1 en +92 de la palabra en gp-28596 y, si la palabra +64 de +92 es 0, reproduce el mismo sonido y devuelve
// 1; si no devuelve 0.
Task select_or_play_sound_37d7e0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    const std::uint64_t value = g.arg(2);
    g.cycles(7);
    if (c.r[a1].d[0] != 0u) {
        li(c, v0, 1u);
        g.write8(base + 88u, 1u);
        g.cycles(4);
        const std::uint64_t item = co_await g.invoke(0x003C2880u, 0x0037D870u, value);
        g.cycles(4);
        co_await g.invoke(0x003BDB50u, 0x0037D880u, g.read32(base + 92u), item, 0u);
        g.cycles(2);
        g.write32(base + 100u, static_cast<std::uint32_t>(value));
        co_await g.loop(0x0037D858u);
    } else {
        c.r[v0].d[0] = g.read8(base + 88u);
        g.cycles(3);
        if (c.r[v0].d[0] == 0u) {
            g.cycles(2);
            co_await g.invoke(0x001363C0u, 0x0037D890u);
            g.cycles(2);
            const std::uint64_t game = co_await g.invoke(0x001363C0u, 0x0037D898u);
            g.cycles(5);
            co_await g.invoke(0x001CC8C0u, 0x0037D8ACu, g.read32(static_cast<std::uint32_t>(game) + juego::banco_sonidos),
                              3u, 127u, 64u);
            li(c, v0, 1u);
            g.cycles(6);
            co_return c.r[v0].d[0];
        }
        g.cycles(2);
        co_await g.invoke(0x003BDB10u, 0x0037D810u, g.read32(base + 92u));
        li(c, v0, g.read32(c.r[gp].w[0] - 28596u));
        li(c, v1, 0xFFFFFFFFu);
        g.write32(c.r[v0].w[0] + 92u, 0xFFFFFFFFu);
        li(c, v0, g.read32(g.read32(base + 92u) + 64u));
        g.cycles(7);
        if (c.r[v0].d[0] == 0u) {
            g.cycles(2);
            co_await g.invoke(0x001363C0u, 0x0037D834u);
            g.cycles(2);
            const std::uint64_t game = co_await g.invoke(0x001363C0u, 0x0037D83Cu);
            g.cycles(5);
            co_await g.invoke(0x001CC8C0u, 0x0037D850u, g.read32(static_cast<std::uint32_t>(game) + juego::banco_sonidos),
                              3u, 127u, 64u);
            g.cycles(2);
            li(c, v0, 1u);
            g.cycles(5);
            co_return c.r[v0].d[0];
        }
    }
    g.cycles(2);
    c.r[v0].d[0] = 0u;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_0037FF60: llama a FUN_003ADB20 con (+60 de la palabra en gp-28596, 1) y guarda lo que devuelve en la pila (sp+60).
// Tres veces, con la media palabra en gp-28960 como n: llama dos veces a FUN_002219F0 con (sp+60, n), a FUN_00221930 con
// (sp+60, n), a FUN_00221920 con (sp+56, sp+52 o sp+48; lo devuelto) y a FUN_00221900 con (esa direccion, 20, 21 o 22), y
// guarda lo que devuelve esta ultima en +0, +4 o +8 de a1.
Task read_three_values_37ff60(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t out = static_cast<std::uint32_t>(g.arg(1));
    const std::uint32_t frame = c.r[sp].w[0];
    static constexpr std::uint32_t backs[3][5] = {
        {0x0037FF98u, 0x0037FFA4u, 0x0037FFB0u, 0x0037FFBCu, 0x0037FFC8u},
        {0x0037FFDCu, 0x0037FFE8u, 0x0037FFF4u, 0x00380000u, 0x0038000Cu},
        {0x00380020u, 0x0038002Cu, 0x00380038u, 0x00380044u, 0x00380050u},
    };
    li(c, v0, g.read32(c.r[gp].w[0] - 28596u));
    g.cycles(9);
    const std::uint64_t handle = co_await g.invoke(0x003ADB20u, 0x0037FF84u, g.read32(c.r[v0].w[0] + 60u), 1u);
    g.write32(frame + 60u, static_cast<std::uint32_t>(handle));
    for (std::uint32_t pass = 0u; pass < 3u; ++pass) {
        const std::uint32_t index = g.read16(c.r[gp].w[0] - 28960u);
        const std::uint32_t slot = frame + 56u - 4u * pass;
        g.cycles(5);
        co_await g.invoke(0x002219F0u, backs[pass][0], frame + 60u, index);
        g.cycles(3);
        co_await g.invoke(0x002219F0u, backs[pass][1], frame + 60u, index);
        g.cycles(3);
        const std::uint64_t first = co_await g.invoke(0x00221930u, backs[pass][2], frame + 60u, index);
        g.cycles(3);
        co_await g.invoke(0x00221920u, backs[pass][3], slot, first);
        g.cycles(3);
        const std::uint64_t result = co_await g.invoke(0x00221900u, backs[pass][4], slot, 20u + pass);
        g.write32(out + 4u * pass, static_cast<std::uint32_t>(result));
    }
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_00222860: en este orden: +72 y +96 (si no es 0, metodo +44 de su tabla +56 con (palabra, 1)), +100 (si no es 0,
// metodo +8 de su tabla +16), operator_delete_array_00100380 con +104 y operator_delete_00100400 con +108 (sin
// condicion), y +116, +68 y +112 (como +72). Pone cada palabra en 0 y el byte +64 en 0.
Task release_members_222860(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    std::uint32_t member = g.read32(base + 72u);
    li(c, a0, member);
    g.cycles(7);
    if (c.r[a0].d[0] != 0u) {
        g.cycles(4);
        co_await g.invoke(g.read32(g.read32(member + 56u) + 44u), 0x0022288Cu, member, 1u);
    }
    g.write32(base + 72u, 0u);
    member = g.read32(base + 96u);
    li(c, a0, member);
    g.cycles(4);
    if (c.r[a0].d[0] != 0u) {
        g.cycles(4);
        co_await g.invoke(g.read32(g.read32(member + 56u) + 44u), 0x002228ACu, member, 1u);
    }
    g.write32(base + 96u, 0u);
    member = g.read32(base + 100u);
    li(c, a0, member);
    g.cycles(4);
    if (c.r[a0].d[0] != 0u) {
        g.cycles(4);
        co_await g.invoke(g.read32(g.read32(member + 16u) + 8u), 0x002228CCu, member, 1u);
    }
    g.write32(base + 100u, 0u);
    g.cycles(3);
    co_await g.invoke(0x00100380u, 0x002228D8u, g.read32(base + 104u));
    g.write32(base + 104u, 0u);
    g.cycles(3);
    co_await g.invoke(0x00100400u, 0x002228E4u, g.read32(base + 108u));
    g.write32(base + 108u, 0u);
    member = g.read32(base + 116u);
    li(c, a0, member);
    g.cycles(4);
    if (c.r[a0].d[0] != 0u) {
        g.cycles(4);
        co_await g.invoke(g.read32(g.read32(member + 56u) + 44u), 0x00222904u, member, 1u);
    }
    g.write32(base + 116u, 0u);
    member = g.read32(base + 68u);
    li(c, a0, member);
    g.cycles(4);
    if (c.r[a0].d[0] != 0u) {
        g.cycles(4);
        co_await g.invoke(g.read32(g.read32(member + 56u) + 44u), 0x00222924u, member, 1u);
    }
    g.write32(base + 68u, 0u);
    member = g.read32(base + 112u);
    li(c, a0, member);
    g.cycles(4);
    if (c.r[a0].d[0] != 0u) {
        g.cycles(4);
        co_await g.invoke(g.read32(g.read32(member + 56u) + 44u), 0x00222944u, member, 1u);
    }
    g.write32(base + 112u, 0u);
    g.write8(base + 64u, 0u);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_0036C000: si el float +380 no es < 10000.0f devuelve 1. Si lo es y el float +376 no es <= +384: si +380 es 0 llama
// al metodo +48 de la tabla +368; si +380 no es < 30.0f llama a FUN_0036B020 con a0 y deja +380 = 10000.0f; despues suma a
// +380 el float en 0x510000+5860 y pone +384 = 10.0f. En los dos casos suma a +376 el float en 0x510000+5860 y devuelve 0.
Task step_floats_36c000(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    li(c, v0, 0x461C4000u);
    c.f[0] = 0x461C4000u;
    const std::uint32_t current = g.read32(base + 380u);
    fpu_compare(c, fp::key(current) < fp::key(c.f[0]));
    g.cycles(10);
    if ((c.fcr31 & kFpuCondition) != 0) {
        std::uint32_t value = g.read32(base + 376u);
        c.f[0] = g.read32(base + 384u);
        fpu_compare(c, fp::key(value) <= fp::key(c.f[0]));
        g.cycles(5);
        if ((c.fcr31 & kFpuCondition) == 0) {
            c.f[0] = 0u;
            fpu_compare(c, fp::key(c.f[0]) == fp::key(current));
            g.cycles(5);
            if ((c.fcr31 & kFpuCondition) != 0) {
                g.cycles(4);
                co_await g.invoke(g.read32(g.read32(base + 368u) + 48u), 0x0036C0BCu);
                g.cycles(2);
                value = g.read32(base + 380u);
                co_await g.loop(0x0036C054u);
            } else {
                value = g.read32(base + 380u);
                g.cycles(1);
            }
            li(c, v0, 0x41F00000u);
            c.f[0] = 0x41F00000u;
            fpu_compare(c, fp::key(value) < fp::key(c.f[0]));
            g.cycles(6);
            if ((c.fcr31 & kFpuCondition) == 0) {
                g.cycles(2);
                co_await g.invoke(0x0036B020u, 0x0036C0CCu, self);
                li(c, v0, 0x461C4000u);
                g.cycles(4);
                g.write32(base + 380u, 0x461C4000u);
                co_await g.loop(0x0036C06Cu);
            }
            li(c, v0, 0x41200000u);
            c.f[0] = fp::ee::add(c.fcr31, g.read32(base + 380u), g.read32(0x00510000u + 5860u));
            g.write32(base + 380u, c.f[0]);
            g.write32(base + 384u, 0x41200000u);
            g.cycles(7);
        }
        c.r[v0].d[0] = 0u;
        c.f[0] = fp::ee::add(c.fcr31, g.read32(base + 376u), g.read32(0x00510000u + 5860u));
        g.cycles(7);
        g.write32(base + 376u, c.f[0]);
    } else {
        g.cycles(2);
        li(c, v0, 1u);
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_002216B0: si a0 no es 0, escribe las tablas 0x4D0000-26112, -26104 y -26092 en +56, +20 y +36 y 0x4D0000-26032 en
// +72 y llama a FUN_00257DF0; repite con 0x4D0000-25808, -25800, -25788 y -25728 y FUN_00259C30, y con 0x4D0000-25616,
// -25608, -25596 y -25536 y FUN_0025AAB0; despues llama a FUN_0025ACE0 con (a0, 0). Si la media palabra baja de a1 (con
// signo) es > 0, llama a operator_delete_00100400 con a0. Devuelve a0.
Task chained_destruct_2216b0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    const std::uint64_t flag = c.r[a1].d[0];
    g.cycles(7);
    if (self != 0u) {
        li(c, v1, 0x004D0000u - 26092u);
        li(c, v0, 0x004D0000u - 26032u);
        g.write32(base + 56u, 0x004D0000u - 26112u);
        g.write32(base + 20u, 0x004D0000u - 26104u);
        g.write32(base + 36u, 0x004D0000u - 26092u);
        g.cycles(13);
        g.write32(base + 72u, 0x004D0000u - 26032u);
        co_await g.invoke(0x00257DF0u, 0x00221700u);
        g.cycles(2);
        li(c, v1, 0x004D0000u - 25788u);
        li(c, v0, 0x004D0000u - 25728u);
        g.write32(base + 56u, 0x004D0000u - 25808u);
        g.write32(base + 20u, 0x004D0000u - 25800u);
        g.write32(base + 36u, 0x004D0000u - 25788u);
        g.cycles(14);
        g.write32(base + 72u, 0x004D0000u - 25728u);
        co_await g.invoke(0x00259C30u, 0x00221740u, self);
        g.cycles(2);
        li(c, v1, 0x004D0000u - 25596u);
        li(c, v0, 0x004D0000u - 25536u);
        g.write32(base + 56u, 0x004D0000u - 25616u);
        g.write32(base + 20u, 0x004D0000u - 25608u);
        g.write32(base + 36u, 0x004D0000u - 25596u);
        g.cycles(14);
        g.write32(base + 72u, 0x004D0000u - 25536u);
        co_await g.invoke(0x0025AAB0u, 0x00221780u, self);
        g.cycles(3);
        co_await g.invoke(0x0025ACE0u, 0x0022178Cu, self, 0u);
        c.r[v0].sd[0] = static_cast<std::int16_t>(flag & 0xFFFFu);
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            co_await g.invoke(0x00100400u, 0x002217A4u, self);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_003573E0: si el byte de a0 + 184 no es 0, pone en 0 el byte +100 del objeto de a0 + 176, llama a FUN_00315B70 con
// la palabra +68 de ese objeto y devuelve 1. Si no, toma el objeto de a0 + 176: si su byte +108 no es 0 marca el byte
// a0 + 184 con 1 y devuelve 1. Si no, crea con operator_new_00100590(12) un objeto que arma
// owned_string_construct_00324110 con la palabra de a0 + 180, lo guarda en +64 del objeto y llama con la palabra +68 a
// FUN_00315D00 (con +64), a maybe_SetStreamPause (con 0) y a FUN_00315B70. Pone -1 en +96, llama a FUN_00316F30 con la
// palabra de gp - 28672 y el objeto, marca con 1 los bytes +36 y +108 del objeto y el byte a0 + 184, y devuelve 1.
Task stream_text_start_3573e0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    c.r[v0].d[0] = g.read8(base + 184u);
    g.cycles(9);
    if (c.r[v0].d[0] != 0u) {
        const std::uint32_t object = g.read32(base + 176u);
        li(c, v0, object);
        g.write8(object + 100u, 0u);
        g.cycles(4);
        co_await g.invoke(0x00315B70u, 0x00357498u, g.read32(object + 68u));
        g.cycles(2);
        co_await g.loop(0x0035741Cu);
        g.cycles(2);
        li(c, v0, 1u);
    } else {
        const std::uint32_t object = g.read32(base + 176u);
        c.r[v0].d[0] = g.read8(object + 108u);
        g.cycles(4);
        const std::uint32_t text = g.read32(base + 180u);
        if (c.r[v0].d[0] != 0u) {
            li(c, v0, 1u);
            g.write8(base + 184u, 1u);
            g.cycles(4);
            li(c, v0, 1u);
            g.cycles(7);
            co_return c.r[v0].d[0];
        }
        g.cycles(2);
        const std::uint64_t made = co_await g.invoke(0x00100590u, 0x0035742Cu, 12u);
        g.cycles(2);
        if (made != 0u) {
            g.cycles(3);
            co_await g.invoke(0x00324110u, 0x00357440u, made, text);
        }
        g.write32(object + 64u, static_cast<std::uint32_t>(made));
        g.cycles(4);
        co_await g.invoke(0x00315D00u, 0x00357450u, g.read32(object + 68u), g.read32(object + 64u));
        g.cycles(3);
        co_await g.invoke(0x00315AC0u, 0x0035745Cu, g.read32(object + 68u), 0u);
        g.cycles(2);
        co_await g.invoke(0x00315B70u, 0x00357464u, g.read32(object + 68u));
        li(c, a2, 0xFFFFFFFFu);
        g.write32(object + 96u, 0xFFFFFFFFu);
        const std::uint32_t globals = c.r[gp].w[0];
        g.cycles(5);
        co_await g.invoke(0x00316F30u, 0x00357478u, g.read32(globals - 28672u), word(object));
        li(c, v0, 1u);
        g.write8(object + 36u, 1u);
        g.cycles(4);
        g.write8(object + 108u, 1u);
        co_await g.loop(0x00357414u);
        li(c, v0, 1u);
        g.write8(base + 184u, 1u);
        g.cycles(4);
        li(c, v0, 1u);
    }
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_003AFE90: si a0 no es 0, escribe las tablas 0x4D0000 + 2336 en +8, +2384 en +216, +2404 en +220, +2452 en +412,
// +2460 en +376 y +2472 en +392, la tabla +2548 en +16 del objeto de +12 y (a0 + 436) - ese objeto en su +20, y llama al
// metodo +24 de la tabla de +8 con a0. Despues llama a task_destruct_00136DC0(a0 + 356, 0) y a
// sprite_destruct_0014C0B0(a0, 0). Si a1 no es 0, escribe 0x4C0000 - 26128 en +452 y llama al metodo +12 de la tabla de
// +452 con a0 + 436. Si la media palabra baja de a1 (con signo) es > 0, llama a operator_delete_00100400(a0). Devuelve a0.
Task tables_then_destruct_3afe90(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    const std::uint64_t flag = c.r[a1].d[0];
    g.cycles(7);
    if (self != 0u) {
        g.write32(base + 8u, 0x004D0000u + 2336u);
        const std::uint32_t inner = g.read32(base + 12u);
        li(c, t1, inner);
        li(c, t2, 0x004D0000u + 2548u);
        li(c, t0, 0x004D0000u + 2384u);
        li(c, a3, 0x004D0000u + 2404u);
        li(c, a2, 0x004D0000u + 2452u);
        li(c, a1, 0x004D0000u + 2460u);
        g.write32(inner + 16u, 0x004D0000u + 2548u);
        g.write32(base + 216u, 0x004D0000u + 2384u);
        g.write32(base + 220u, 0x004D0000u + 2404u);
        g.write32(base + 412u, 0x004D0000u + 2452u);
        g.write32(base + 376u, 0x004D0000u + 2460u);
        g.write32(base + 392u, 0x004D0000u + 2472u);
        const std::uint32_t current = g.read32(base + 12u);
        li(c, v1, current);
        li(c, v0, base + 436u - current);
        g.write32(current + 20u, base + 436u - current);
        g.cycles(30);
        co_await g.invoke(g.read32(g.read32(base + 8u) + 24u), 0x003AFF24u);
        g.cycles(3);
        co_await g.invoke(0x00136DC0u, 0x003AFF30u, base + 356u, 0u);
        g.cycles(3);
        co_await g.invoke(0x0014C0B0u, 0x003AFF3Cu, self, 0u);
        g.cycles(2);
        if (flag != 0u) {
            li(c, a0, base + 436u);
            g.cycles(3);
            if (c.r[a0].d[0] != 0u) {
                li(c, v0, 0x004C0000u - 26128u);
                g.write32(base + 452u, 0x004C0000u - 26128u);
                g.cycles(7);
                co_await g.invoke(g.read32(g.read32(base + 452u) + 12u), 0x003AFF6Cu);
            }
        }
        c.r[v0].sd[0] = static_cast<std::int16_t>(flag & 0xFFFFu);
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            co_await g.invoke(0x00100400u, 0x003AFF84u, self);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_003849E0: crea con operator_new_00100590(112) un objeto; si no es 0 lo arma con task_construct_00136ED0(objeto,
// 1536), escribe en +56, +20 y +36 las tablas 0x4C0000 + 14016, + 14024 y + 14036, pone en 0 la media palabra +60, escribe
// las tablas 0x4D0000 - 3744, - 3736 y - 3724, pone en 0 +64, +68 y +72, escribe 0x4D0000 - 3840, - 3832 y - 3820 y
// despues - 1984, - 1976 y - 1964, pone en 0 la media palabra +76 y +80, +96, +100 y +104, y -1 en +108. Llama a
// FUN_003BD5D0(a0, objeto) y a FUN_00136940(a0).
Task construct_task_object_3849e0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    g.cycles(7);
    const std::uint64_t made = co_await g.invoke(0x00100590u, 0x003849FCu, 112u);
    g.cycles(2);
    if (made != 0u) {
        const std::uint32_t object = static_cast<std::uint32_t>(made);
        g.cycles(3);
        co_await g.invoke(0x00136ED0u, 0x00384A2Cu, made, 1536u);
        g.write32(object + 56u, 0x004C0000u + 14016u);
        g.write32(object + 20u, 0x004C0000u + 14024u);
        g.write32(object + 36u, 0x004C0000u + 14036u);
        g.write16(object + 60u, 0u);
        g.write32(object + 56u, 0x004D0000u - 3744u);
        g.write32(object + 20u, 0x004D0000u - 3736u);
        g.write32(object + 36u, 0x004D0000u - 3724u);
        g.write32(object + 64u, 0u);
        g.write32(object + 68u, 0u);
        g.write32(object + 72u, 0u);
        g.write32(object + 56u, 0x004D0000u - 3840u);
        g.write32(object + 20u, 0x004D0000u - 3832u);
        g.write32(object + 36u, 0x004D0000u - 3820u);
        g.write32(object + 56u, 0x004D0000u - 1984u);
        g.write32(object + 20u, 0x004D0000u - 1976u);
        g.write32(object + 36u, 0x004D0000u - 1964u);
        g.write16(object + 76u, 0u);
        g.write32(object + 80u, 0u);
        g.write32(object + 96u, 0u);
        g.write32(object + 100u, 0u);
        g.write32(object + 104u, 0u);
        g.write32(object + 108u, 0xFFFFFFFFu);
        li(c, a1, 0x004D0000u - 1984u);
        li(c, a0, 0x004D0000u - 1976u);
        li(c, v1, 0x004D0000u - 1964u);
        li(c, v0, 0xFFFFFFFFu);
        li(c, a3, 0x004D0000u - 3832u);
        li(c, a2, 0x004D0000u - 3820u);
        g.cycles(48);
        co_await g.loop(0x00384A04u);
    }
    g.cycles(3);
    co_await g.invoke(0x003BD5D0u, 0x00384A10u, self, made);
    g.cycles(2);
    co_await g.invoke(0x00136940u, 0x00384A18u, self);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_003AFFA0: si la media palabra baja de a1 no es 0, guarda a0 + 436 en +12 y llama a FUN_0013EF40(a0 + 436). Llama a
// sprite_construct_0014C240(a0, 0) y a task_construct_00136ED0(a0 + 356, 1536), escribe las mismas tablas que FUN_003AFE90
// (0x4D0000 + 2336 en +8, +2384 en +216, +2404 en +220, +2452 en +412, +2460 en +376, +2472 en +392, +2548 en +16 del
// objeto de +12 y (a0 + 436) - ese objeto en su +20) y pone en 0 +416, +420, +424, los bytes +428 y +429 y +432. Devuelve
// a0.
Task tables_construct_3affa0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    c.r[v0].sd[0] = static_cast<std::int16_t>(c.r[a1].d[0] & 0xFFFFu);
    g.cycles(9);
    if (c.r[v0].d[0] != 0u) {
        g.cycles(3);
        g.write32(base + 12u, base + 436u);
        co_await g.invoke(0x0013EF40u, 0x003B0070u, base + 436u);
        g.cycles(2);
        c.r[a0].d[0] = self;
        co_await g.loop(0x003AFFC8u);
    } else {
        c.r[a0].d[0] = self;
        g.cycles(1);
    }
    g.cycles(2);
    co_await g.invoke(0x0014C240u, 0x003AFFD0u, self, 0u);
    g.cycles(3);
    co_await g.invoke(0x00136ED0u, 0x003AFFDCu, base + 356u, 1536u);
    g.write32(base + 8u, 0x004D0000u + 2336u);
    const std::uint32_t inner = g.read32(base + 12u);
    li(c, t1, inner);
    li(c, t2, 0x004D0000u + 2548u);
    li(c, t0, 0x004D0000u + 2384u);
    li(c, a3, 0x004D0000u + 2404u);
    li(c, a2, 0x004D0000u + 2452u);
    li(c, a1, 0x004D0000u + 2460u);
    g.write32(inner + 16u, 0x004D0000u + 2548u);
    g.write32(base + 216u, 0x004D0000u + 2384u);
    g.write32(base + 220u, 0x004D0000u + 2404u);
    g.write32(base + 412u, 0x004D0000u + 2452u);
    g.write32(base + 376u, 0x004D0000u + 2460u);
    g.write32(base + 392u, 0x004D0000u + 2472u);
    const std::uint32_t current = g.read32(base + 12u);
    li(c, a0, current);
    li(c, v1, base + 436u - current);
    g.write32(current + 20u, base + 436u - current);
    g.write32(base + 416u, 0u);
    g.write32(base + 420u, 0u);
    g.write32(base + 424u, 0u);
    g.write8(base + 428u, 0u);
    g.write8(base + 429u, 0u);
    g.write32(base + 432u, 0u);
    c.r[v0].d[0] = self;
    g.cycles(9 + 3 + 5 + 3 + 1 + 2 + 1 + 2 + 6 + 2 + 3 + 2);
    co_return c.r[v0].d[0];
}

// FUN_00335370: si a0 no es 0, escribe las tablas 0x4D0000 - 10688, - 10680 y - 10668 en +56, +20 y +36, llama a
// operator_delete_array_00100380 con la palabra +84 y la pone en 0. Si +80 no es 0 llama al metodo +8 de la tabla de su
// +16 con a1 = 1; pone +80 en 0. Si +76 no es 0 llama a FUN_00336440 y a operator_delete_00100400 con ella; pone +76 en 0.
// Si el byte +68 es 0 y +64 no es 0, llama al metodo +8 de la tabla de su +12 con a1 = 1. Pone +64 y +60 en 0, llama a
// task_destruct_00136DC0(a0, 0) y, si la media palabra baja de a1 (con signo) es > 0, a operator_delete_00100400(a0).
// Devuelve a0.
Task release_parts_then_delete_335370(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    const std::uint64_t flag = c.r[a1].d[0];
    g.cycles(8);
    if (self != 0u) {
        li(c, v1, 0x004D0000u - 10680u);
        li(c, v0, 0x004D0000u - 10668u);
        g.write32(base + 56u, 0x004D0000u - 10688u);
        g.write32(base + 20u, 0x004D0000u - 10680u);
        g.write32(base + 36u, 0x004D0000u - 10668u);
        g.cycles(11);
        co_await g.invoke(0x00100380u, 0x003353BCu, g.read32(base + 84u));
        g.write32(base + 84u, 0u);
        li(c, a0, g.read32(base + 80u));
        g.cycles(4);
        if (c.r[a0].d[0] != 0u) {
            g.cycles(4);
            co_await g.invoke(g.read32(g.read32(c.r[a0].w[0] + 16u) + 8u), 0x003353DCu, c.r[a0].d[0], 1u);
        }
        g.write32(base + 80u, 0u);
        const std::uint64_t part = word(g.read32(base + 76u));
        g.cycles(4);
        if (part != 0u) {
            g.cycles(2);
            co_await g.invoke(0x00336440u, 0x003353F4u, part);
            g.cycles(2);
            co_await g.invoke(0x00100400u, 0x003353FCu, part);
        }
        g.write32(base + 76u, 0u);
        c.r[v0].d[0] = g.read8(base + 68u);
        g.cycles(4);
        if (c.r[v0].d[0] != 0u) {
            g.cycles(2);
            g.write32(base + 64u, 0u);
            co_await g.loop(0x0033542Cu);
        } else {
            li(c, a0, g.read32(base + 64u));
            g.cycles(3);
            if (c.r[a0].d[0] != 0u) {
                g.cycles(4);
                co_await g.invoke(g.read32(g.read32(c.r[a0].w[0] + 12u) + 8u), 0x00335428u, c.r[a0].d[0], 1u);
            }
            g.write32(base + 64u, 0u);
            g.cycles(1);
        }
        g.cycles(4);
        g.write32(base + 60u, 0u);
        co_await g.invoke(0x00136DC0u, 0x0033543Cu, self, 0u);
        c.r[v0].sd[0] = static_cast<std::int16_t>(flag & 0xFFFFu);
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            co_await g.invoke(0x00100400u, 0x00335454u, self);
        }
    }
    g.cycles(2);
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_0035B8B0: toma el bloque de a0 + 24; si no es 0 libera su +0 (metodo +8 de la tabla de su +8 con a1 = 1), llama a
// destroy_new_array_00101F90 con +4 y con +8 y 0x360000 - 17696, y a operator_delete_00100400 con el bloque. Pone +24 en
// 0. Con el bloque de +28 libera su +0 igual, llama al metodo +156 de la tabla de +768 de su +4 (si no es 0) con a1 = 1 y
// a operator_delete_00100400 con el bloque. Pone +28 en 0, llama a destroy_new_array_00101F90(+20, 0x360000 - 17968), pone
// +20 en 0, llama al metodo +156 de la tabla de +768 de +72 (si no es 0) con a1 = 1 y pone en 0 +72 y +44.
Task release_blocks_35b8b0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    std::uint64_t block = word(g.read32(base + 24u));
    g.cycles(7);
    if (block != 0u) {
        const std::uint32_t at = static_cast<std::uint32_t>(block);
        li(c, a0, g.read32(at));
        g.cycles(3);
        if (c.r[a0].d[0] != 0u) {
            g.cycles(4);
            co_await g.invoke(g.read32(g.read32(c.r[a0].w[0] + 8u) + 8u), 0x0035B8E8u, c.r[a0].d[0], 1u);
        }
        g.write32(at, 0u);
        g.cycles(5);
        co_await g.invoke(0x00101F90u, 0x0035B8FCu, g.read32(at + 4u), 0x00360000u - 17696u);
        g.write32(at + 4u, 0u);
        g.cycles(5);
        co_await g.invoke(0x00101F90u, 0x0035B910u, g.read32(at + 8u), 0x00360000u - 17696u);
        g.cycles(3);
        g.write32(at + 8u, 0u);
        co_await g.invoke(0x00100400u, 0x0035B91Cu, block);
    }
    g.write32(base + 24u, 0u);
    block = word(g.read32(base + 28u));
    g.cycles(4);
    if (block != 0u) {
        const std::uint32_t at = static_cast<std::uint32_t>(block);
        li(c, a0, g.read32(at));
        g.cycles(3);
        if (c.r[a0].d[0] != 0u) {
            g.cycles(4);
            co_await g.invoke(g.read32(g.read32(c.r[a0].w[0] + 8u) + 8u), 0x0035B948u, c.r[a0].d[0], 1u);
        }
        g.write32(at, 0u);
        li(c, a0, g.read32(at + 4u));
        g.cycles(4);
        if (c.r[a0].d[0] != 0u) {
            g.cycles(4);
            co_await g.invoke(g.read32(g.read32(c.r[a0].w[0] + 768u) + 156u), 0x0035B968u, c.r[a0].d[0], 1u);
        }
        g.cycles(3);
        g.write32(at + 4u, 0u);
        co_await g.invoke(0x00100400u, 0x0035B974u, block);
    }
    g.write32(base + 28u, 0u);
    g.cycles(5);
    co_await g.invoke(0x00101F90u, 0x0035B988u, g.read32(base + 20u), 0x00360000u - 17968u);
    g.write32(base + 20u, 0u);
    li(c, a0, g.read32(base + 72u));
    g.cycles(4);
    if (c.r[a0].d[0] != 0u) {
        g.cycles(4);
        co_await g.invoke(g.read32(g.read32(c.r[a0].w[0] + 768u) + 156u), 0x0035B9A8u, c.r[a0].d[0], 1u);
    }
    g.write32(base + 72u, 0u);
    g.write32(base + 44u, 0u);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_00380070: con el vector de a1 arma en la pila (sp + 80) x = a1[0] + (f12 - (+548 del objeto de a0 + 4 + +548 del
// objeto de a0 + 0)), a1[1], a1[2] y 1.0 y llama a sprite_set_position_0014C5C0(objeto de a0 + 4, a1). Despues arma en
// sp + 64 (a1[0] - +164 del objeto de a0 + 0, a1[1], a1[2], 1.0) y lo pasa con el objeto de a0 + 0; pasa sp + 80 con el
// objeto de a0 + 4 mas 384; y arma en sp + 48 (sp+80 + +548 del objeto de a0 + 0, sp+84, sp+88, 1.0) y lo pasa con el
// objeto de a0 + 0 mas 384.
Task place_sprites_380070(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    const std::uint32_t vec = c.r[a1].w[0];
    const std::uint32_t frame = c.r[sp].w[0];
    const std::uint32_t one = 0x3F800000u;
    li(c, v0, one);
    std::uint32_t z = g.read32(vec + 8u);
    std::uint32_t y = g.read32(vec + 4u);
    li(c, a2, g.read32(base + 4u));
    c.f[0] = g.read32(vec);
    li(c, v1, g.read32(base));
    z = fp::ee::add(c.fcr31, z, 0u);
    y = fp::ee::add(c.fcr31, y, 0u);
    std::uint32_t sum = fp::ee::add(c.fcr31, g.read32(c.r[a2].w[0] + 548u), g.read32(c.r[v1].w[0] + 548u));
    g.write32(frame + 92u, one);
    sum = fp::ee::sub(c.fcr31, c.f[12], sum);
    c.f[0] = fp::ee::add(c.fcr31, c.f[0], sum);
    g.write32(frame + 84u, y);
    g.write32(frame + 88u, z);
    g.write32(frame + 80u, c.f[0]);
    li(c, a0, g.read32(base + 4u));
    g.cycles(26);
    co_await g.invoke(0x0014C5C0u, 0x003800D8u);
    z = g.read32(vec + 8u);
    li(c, v1, g.read32(base));
    li(c, v0, one);
    y = g.read32(vec + 4u);
    c.f[0] = g.read32(vec);
    z = fp::ee::add(c.fcr31, z, 0u);
    y = fp::ee::add(c.fcr31, y, 0u);
    const std::uint32_t negated = g.read32(c.r[v1].w[0] + 164u) ^ fp::kSign;
    g.write32(frame + 76u, one);
    c.f[0] = fp::ee::add(c.fcr31, c.f[0], negated);
    g.write32(frame + 68u, y);
    g.write32(frame + 72u, z);
    g.write32(frame + 64u, c.f[0]);
    g.cycles(18);
    co_await g.invoke(0x0014C5C0u, 0x00380120u, g.read32(base), frame + 64u);
    li(c, v0, g.read32(base + 4u));
    g.cycles(4);
    co_await g.invoke(0x0014C5C0u, 0x00380130u, c.r[v0].w[0] + 384u, frame + 80u);
    li(c, v1, g.read32(base));
    std::uint32_t x = g.read32(frame + 80u);
    y = g.read32(frame + 84u);
    li(c, v0, one);
    c.f[0] = g.read32(frame + 88u);
    y = fp::ee::add(c.fcr31, y, 0u);
    c.f[0] = fp::ee::add(c.fcr31, c.f[0], 0u);
    g.write32(frame + 60u, one);
    x = fp::ee::add(c.fcr31, x, g.read32(c.r[v1].w[0] + 548u));
    g.write32(frame + 52u, y);
    g.write32(frame + 48u, x);
    g.write32(frame + 56u, c.f[0]);
    li(c, v0, g.read32(base));
    g.cycles(18);
    co_await g.invoke(0x0014C5C0u, 0x00380178u, c.r[v0].w[0] + 384u, frame + 48u);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// Conversion de una media palabra sin signo a float con la secuencia del original (rama de valor negativo incluida): deja
// el valor en v0 (y v1 en la otra rama), sus bits en f0, descuenta los ciclos y devuelve el float.
static std::uint32_t half_to_float(Cpu &c, std::uint32_t half) {
    c.r[v0].d[0] = half;
    if (c.r[v0].sd[0] >= 0) {
        c.f[0] = c.r[v0].w[0];
        c.budget -= 3;
        return fp::cvt_s_w(c.f[0]);
    }
    li(c, v1, c.r[v0].w[0] >> 1);
    c.r[v0].d[0] = c.r[v0].d[0] & 1u;
    c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
    c.f[0] = c.r[v1].w[0];
    const std::uint32_t value = fp::cvt_s_w(c.f[0]);
    c.budget -= 7;
    return fp::ee::add(c.fcr31, value, value);
}

// FUN_0035D4D0: convierte a float las medias palabras +52 y +54 de a1, llama al metodo +20 de la tabla de +8 con a0, guarda
// a1 en +160 y llama a FUN_0015F010(a0 + 192, f12 = 0). Escribe en +164/+168 y +180/+184 los dos valores y 0 en +172 y
// +176, llama al metodo +36 con a0 y a FUN_0014C6E0(a0). Llama al metodo +112 con a0 y a1 = a2 + 672 (0 si a2 es 0).
Task set_size_from_object_35d4d0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    const std::uint64_t source = c.r[a1].d[0];
    std::uint64_t extra = c.r[a2].d[0];
    g.cycles(12);
    const std::uint32_t width = half_to_float(c, g.read16(static_cast<std::uint32_t>(source) + 52u));
    g.cycles(3);
    const std::uint32_t height = half_to_float(c, g.read16(static_cast<std::uint32_t>(source) + 54u));
    g.cycles(4);
    co_await g.invoke(g.read32(g.read32(base + 8u) + 20u), 0x0035D56Cu, self);
    c.f[12] = 0u;
    g.cycles(4);
    g.write32(base + 160u, static_cast<std::uint32_t>(source));
    co_await g.invoke(0x0015F010u, 0x0035D57Cu, base + 192u);
    g.write32(base + 164u, width);
    g.write32(base + 168u, height);
    g.write32(base + 172u, 0u);
    g.write32(base + 176u, 0u);
    g.write32(base + 180u, width);
    g.write32(base + 184u, height);
    g.cycles(10);
    co_await g.invoke(g.read32(g.read32(base + 8u) + 36u), 0x0035D5A4u, self);
    g.cycles(2);
    co_await g.invoke(0x0014C6E0u, 0x0035D5ACu, self);
    g.cycles(2);
    if (extra != 0u) {
        extra = word(static_cast<std::uint32_t>(extra) + 672u);
        g.cycles(1);
    }
    g.cycles(5);
    co_await g.invoke(g.read32(g.read32(base + 8u) + 112u), 0x0035D5CCu, self, extra);
    g.cycles(8);
    co_return c.r[v0].d[0];
}

// FUN_0035E410: para los objetos de a0 + 20 y a0 + 28 que no sean 0: escribe 0x4D0000 - 5952 en +208 y llama al metodo +16
// de esa tabla con el objeto, escribe 0x4D0000 - 5888 y vuelve a llamar, llama a destroy_array_00102030(objeto + 48,
// 0x220000 + 13568, 80, 2) y a operator_delete_00100400(objeto); pone el campo en 0. Despues llama a
// destroy_new_array_00101F90(+24, 0x360000 - 7904) y pone +24 en 0.
Task release_two_objects_35e410(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    static const std::uint32_t backs[2][4] = {
        {0x0035E448u, 0x0035E46Cu, 0x0035E484u, 0x0035E48Cu}, {0x0035E4B8u, 0x0035E4DCu, 0x0035E4F4u, 0x0035E4FCu}};
    static const std::uint32_t fields[2] = {20u, 28u};
    for (int i = 0; i < 2; ++i) {
        const std::uint64_t object = word(g.read32(base + fields[i]));
        g.cycles(i == 0 ? 7 : 4);
        if (object != 0u) {
            const std::uint32_t at = static_cast<std::uint32_t>(object);
            li(c, v0, 0x004D0000u - 5952u);
            g.write32(at + 208u, 0x004D0000u - 5952u);
            g.cycles(7);
            co_await g.invoke(g.read32(g.read32(at + 208u) + 16u), backs[i][0], object);
            g.cycles(2);
            li(c, v0, 0x004D0000u - 5888u);
            g.write32(at + 208u, 0x004D0000u - 5888u);
            g.cycles(7);
            co_await g.invoke(g.read32(g.read32(at + 208u) + 16u), backs[i][1], object);
            g.cycles(6);
            co_await g.invoke(0x00102030u, backs[i][2], at + 48u, 0x00220000u + 13568u, 80u, 2u);
            g.cycles(2);
            co_await g.invoke(0x00100400u, backs[i][3], object);
        }
        g.write32(base + fields[i], 0u);
    }
    g.cycles(5);
    co_await g.invoke(0x00101F90u, 0x0035E510u, g.read32(base + 24u), 0x00360000u - 7904u);
    g.write32(base + 24u, 0u);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_00257DF0: si el byte de a0 + 148 es 0, llama a destroy_new_array_00101F90(+140, 0x250000 + 22480) y pone +140 en 0.
// Pone en 0 las medias palabras +144 y +106. Para +108 y +112 (si no son 0) llama al metodo +8 de la tabla de su +36 con
// a1 = 1; para +152, al de la tabla de su +16. Si +4 no es 0 llama a operator_delete_array_00100380(+4 - 16). Si +156 no
// es 0 llama a FUN_00223500(+156, -1) y a operator_delete_00100400(+156). Llama a operator_delete_array_00100380(+184). Pone
// esos campos en 0, los bytes +176, +177, +178 y +179 en 0 y el byte +163 en 1.
Task release_parts_257df0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    c.r[v0].d[0] = g.read8(base + 148u);
    g.cycles(7);
    if (c.r[v0].d[0] == 0u) {
        g.cycles(4);
        co_await g.invoke(0x00101F90u, 0x00257EE8u, g.read32(base + 140u), 0x00250000u + 22480u);
        g.cycles(2);
        g.write32(base + 140u, 0u);
        co_await g.loop(0x00257E0Cu);
    }
    g.write16(base + 144u, 0u);
    g.write16(base + 106u, 0u);
    li(c, a0, g.read32(base + 108u));
    g.cycles(5);
    if (c.r[a0].d[0] != 0u) {
        g.cycles(4);
        co_await g.invoke(g.read32(g.read32(c.r[a0].w[0] + 36u) + 8u), 0x00257E30u, c.r[a0].d[0], 1u);
    }
    g.write32(base + 108u, 0u);
    li(c, a0, g.read32(base + 112u));
    g.cycles(4);
    if (c.r[a0].d[0] != 0u) {
        g.cycles(4);
        co_await g.invoke(g.read32(g.read32(c.r[a0].w[0] + 36u) + 8u), 0x00257E50u, c.r[a0].d[0], 1u);
    }
    g.write32(base + 112u, 0u);
    li(c, v0, g.read32(base + 4u));
    g.cycles(4);
    if (c.r[v0].d[0] != 0u) {
        g.cycles(2);
        co_await g.invoke(0x00100380u, 0x00257E68u, c.r[v0].w[0] - 16u);
    }
    g.write32(base + 4u, 0u);
    li(c, a0, g.read32(base + 152u));
    g.cycles(4);
    if (c.r[a0].d[0] != 0u) {
        g.cycles(4);
        co_await g.invoke(g.read32(g.read32(c.r[a0].w[0] + 16u) + 8u), 0x00257E88u, c.r[a0].d[0], 1u);
    }
    g.write32(base + 152u, 0u);
    const std::uint64_t part = word(g.read32(base + 156u));
    g.cycles(4);
    if (part != 0u) {
        g.cycles(3);
        co_await g.invoke(0x00223500u, 0x00257EA4u, part, 0xFFFFFFFFu);
        g.cycles(2);
        co_await g.invoke(0x00100400u, 0x00257EACu, part);
    }
    g.write32(base + 156u, 0u);
    g.cycles(3);
    co_await g.invoke(0x00100380u, 0x00257EB8u, g.read32(base + 184u));
    g.write32(base + 184u, 0u);
    li(c, v1, 1u);
    g.write8(base + 176u, 0u);
    g.write8(base + 178u, 0u);
    g.write8(base + 177u, 0u);
    g.write8(base + 163u, 1u);
    g.write8(base + 179u, 0u);
    g.cycles(13);
    co_return c.r[v0].d[0];
}

// FUN_003C05A0: crea con operator_new_00100590(188) un objeto que arma FUN_00258030, lo guarda en a0 + 64 y llama a su
// metodo +184 de la tabla de +56 con (t0 original, 1, a3, 1, a1, 0). Llama a FUN_00256A00(objeto, a2), pone en 1 sus bytes
// +177, +178 y +172, llama a FUN_001373A0 con el resultado de FUN_00137920 y a0. Guarda en a0 + 80 los 16 bits bajos de
// a2 limitados entre las medias palabras de gp - 29276 y gp - 29272.
Task create_and_clamp_3c05a0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    const std::uint64_t second = c.r[a1].d[0];
    const std::uint64_t value = c.r[a2].d[0];
    const std::uint64_t fourth = c.r[a3].d[0];
    const std::uint64_t fifth = c.r[t0].d[0];
    g.cycles(15);
    const std::uint64_t made = co_await g.invoke(0x00100590u, 0x003C05DCu, 188u);
    g.cycles(2);
    if (made != 0u) {
        g.cycles(2);
        co_await g.invoke(0x00258030u, 0x003C05ECu, made);
    }
    g.write32(base + 64u, static_cast<std::uint32_t>(made));
    const std::uint32_t object = g.read32(base + 64u);
    g.cycles(11);
    co_await g.invoke(g.read32(g.read32(object + 56u) + 184u), 0x003C0618u, object, fifth, 1u, fourth, 1u, second, 0u);
    g.cycles(3);
    co_await g.invoke(0x00256A00u, 0x003C0624u, g.read32(base + 64u), value);
    li(c, v1, 1u);
    g.write8(g.read32(base + 64u) + 177u, 1u);
    g.write8(g.read32(base + 64u) + 178u, 1u);
    li(c, v0, g.read32(base + 64u));
    g.write8(c.r[v0].w[0] + 172u, 1u);
    g.cycles(8);
    const std::uint64_t list = co_await g.invoke(0x00137920u, 0x003C0644u);
    g.cycles(3);
    co_await g.invoke(0x001373A0u, 0x003C0650u, list, self);
    const std::uint32_t globals = c.r[gp].w[0];
    c.r[a1].d[0] = value & 0xFFFFu;
    c.r[v1].d[0] = c.r[a1].sd[0] < static_cast<std::int64_t>(g.read16(globals - 29276u)) ? 1u : 0u;
    c.r[a0].d[0] = g.read16(globals - 29276u);
    g.cycles(5);
    if (c.r[v1].d[0] != 0u) {
        g.cycles(2);
        c.r[a1].d[0] = c.r[a0].d[0] & 0xFFFFu;
        co_await g.loop(0x003C0678u);
    } else {
        c.r[v1].d[0] = g.read16(globals - 29272u);
        const bool above = c.r[v1].sd[0] < c.r[a1].sd[0];
        c.r[a0].d[0] = g.read16(globals - 29272u);
        g.cycles(4);
        if (above) {
            c.r[a1].d[0] = c.r[a0].d[0] & 0xFFFFu;
            g.cycles(1);
        }
    }
    c.r[v1].d[0] = c.r[a1].d[0] & 0xFFFFu;
    g.cycles(3);
    g.write32(base + 80u, c.r[v1].w[0]);
    g.cycles(9);
    co_return c.r[v0].d[0];
}

// FUN_00352F50: escribe 2 en la media palabra de a0, convierte a float las medias palabras +52 y +54 del objeto de a0 + 72
// y, en el objeto de a0 + 76, escribe 0x43938000 en +32 y 0x438C0000 en +36 y llama a sprite_set_depth_0014C5F0(objeto,
// f12 = palabra de a0 + 60). Escribe en +164/+168 los dos valores, 0 en +172 y +176 y los valores menos 1.0 en +180/+184,
// llama a FUN_0015F010(objeto + 192, f12 = 0x3F4CCCCD), a FUN_0014C6E0(objeto) y a los metodos +36 y +40 de la tabla de
// +8 del objeto.
Task setup_sprite_352f50(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    li(c, v0, 2u);
    c.r[a1].d[0] = self;
    g.write16(base, 2u);
    const std::uint64_t sprite = word(g.read32(base + 76u));
    const std::uint32_t at = static_cast<std::uint32_t>(sprite);
    li(c, a0, g.read32(base + 72u));
    g.cycles(13);
    const std::uint32_t width = half_to_float(c, g.read16(c.r[a0].w[0] + 52u));
    g.cycles(3);
    const std::uint32_t height = half_to_float(c, g.read16(c.r[a0].w[0] + 54u));
    li(c, v1, 0x43930000u | 32768u);
    li(c, v0, 0x438C0000u);
    g.write32(at + 32u, 0x43930000u | 32768u);
    g.write32(at + 36u, 0x438C0000u);
    c.f[12] = g.read32(base + 60u);
    g.cycles(8);
    co_await g.invoke(0x0014C5F0u, 0x00353000u, sprite);
    const std::uint32_t one = 0x3F800000u;
    g.write32(at + 164u, width);
    g.write32(at + 168u, height);
    g.write32(at + 172u, 0u);
    g.write32(at + 176u, 0u);
    g.write32(at + 180u, fp::ee::sub(c.fcr31, width, one));
    c.f[0] = fp::ee::sub(c.fcr31, height, one);
    g.write32(at + 184u, c.f[0]);
    li(c, v0, 0x3F4CCCCDu);
    c.f[12] = 0x3F4CCCCDu;
    g.cycles(15);
    co_await g.invoke(0x0015F010u, 0x0035303Cu, at + 192u);
    g.cycles(2);
    co_await g.invoke(0x0014C6E0u, 0x00353044u, sprite);
    g.cycles(4);
    co_await g.invoke(g.read32(g.read32(at + 8u) + 36u), 0x00353054u, sprite);
    g.cycles(4);
    co_await g.invoke(g.read32(g.read32(at + 8u) + 40u), 0x00353064u, sprite);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_003AE7B0: si a0 no es 0, escribe 0x4D0000 + 2224 en +36 y, en el objeto de +0, 0x4D0000 + 2248 en +56, + 2256 en
// +20, + 2268 en +36 y (a0 + 60) - objeto en +60. Si +52 no es 0 llama al metodo +8 de la tabla de su +12 con a1 = 1;
// pone +52 en 0, llama a operator_delete_array_00100380(+56) y pone +56, +40, +44 y +48 en 0. Llama a FUN_0025E190(a0, 0)
// y, si a1 no es 0, a task_destruct_00136DC0(a0 + 60, 0). Si la media palabra baja de a1 (con signo) es > 0, llama a
// operator_delete_00100400 con a0. Devuelve a0.
Task release_tables_3ae7b0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    const std::uint64_t flag = c.r[a1].d[0];
    g.cycles(7);
    if (self != 0u) {
        li(c, a2, 0x004D0000u + 2248u);
        li(c, a1, 0x004D0000u + 2256u);
        li(c, a0, 0x004D0000u + 2268u);
        g.write32(base + 36u, 0x004D0000u + 2224u);
        g.write32(g.read32(base) + 56u, 0x004D0000u + 2248u);
        g.write32(g.read32(base) + 20u, 0x004D0000u + 2256u);
        g.write32(g.read32(base) + 36u, 0x004D0000u + 2268u);
        li(c, v1, g.read32(base));
        li(c, v0, base + 60u - c.r[v1].w[0]);
        g.write32(c.r[v1].w[0] + 60u, c.r[v0].w[0]);
        li(c, a0, g.read32(base + 52u));
        g.cycles(22);
        if (c.r[a0].d[0] != 0u) {
            g.cycles(4);
            co_await g.invoke(g.read32(g.read32(c.r[a0].w[0] + 12u) + 8u), 0x003AE834u, c.r[a0].d[0], 1u);
        }
        g.write32(base + 52u, 0u);
        g.cycles(3);
        co_await g.invoke(0x00100380u, 0x003AE840u, g.read32(base + 56u));
        li(c, v0, base + 40u);
        g.cycles(3);
        g.write32(base + 56u, 0u);
        g.write32(base + 40u, 0u);
        g.write32(base + 44u, 0u);
        g.cycles(4);
        g.write32(base + 48u, 0u);
        co_await g.loop(0x003AE84Cu);
        g.cycles(3);
        co_await g.invoke(0x0025E190u, 0x003AE858u, self, 0u);
        g.cycles(2);
        if (flag != 0u) {
            g.cycles(3);
            co_await g.invoke(0x00136DC0u, 0x003AE89Cu, base + 60u, 0u);
            g.cycles(2);
            co_await g.loop(0x003AE864u);
        } else {
            g.cycles(1);
        }
        c.r[v0].sd[0] = static_cast<std::int16_t>(flag & 0xFFFFu);
        g.cycles(3);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            co_await g.invoke(0x00100400u, 0x003AE878u, self);
        }
    }
    g.cycles(2);
    c.r[v0].d[0] = self;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// Comun a FUN_00255590 y FUN_002556B0: si a0 no es 0, escribe `t36` en +36 y `t64` en +64 y llama al metodo +80 de la tabla
// de +36 con a0; escribe 0x4D0000 - 25104 en +36 y - 25060 en +64 y vuelve a llamar. Llama a sprite_destruct_0014C0B0 con
// a0 + 464 y a0 + 80 (a1 = -1), escribe 0x4C0000 - 26128 en +64 y llama al metodo +12 de la tabla de +64 con a0 + 48;
// escribe 0x4D0000 - 26160 y despues 0x4D0000 - 26208 en +36. Si la media palabra baja de a1 (con signo) es > 0, llama a
// operator_delete_00100400 con a0. Devuelve a0. `backs`: vueltas de las llamadas en orden, mas la del cierre y la de
// delete.
static Task release_sprites_twin(Guest &g, std::uint32_t t36, std::uint32_t t64, const std::uint32_t *backs) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    const std::uint64_t flag = c.r[a1].d[0];
    g.cycles(7);
    if (self != 0u) {
        li(c, v1, t36);
        li(c, v0, t64);
        g.write32(base + 36u, t36);
        g.write32(base + 64u, t64);
        g.cycles(10);
        co_await g.invoke(g.read32(g.read32(base + 36u) + 80u), backs[0], self);
        g.cycles(2);
        li(c, v1, 0x004D0000u - 25104u);
        li(c, v0, 0x004D0000u - 25060u);
        g.write32(base + 36u, 0x004D0000u - 25104u);
        g.write32(base + 64u, 0x004D0000u - 25060u);
        g.cycles(10);
        co_await g.invoke(g.read32(g.read32(base + 36u) + 80u), backs[1], self);
        g.cycles(3);
        co_await g.invoke(0x0014C0B0u, backs[2], base + 464u, 0xFFFFFFFFu);
        g.cycles(3);
        co_await g.invoke(0x0014C0B0u, backs[3], base + 80u, 0xFFFFFFFFu);
        g.cycles(3);
        li(c, v0, 0x004C0000u - 26128u);
        g.write32(base + 64u, 0x004C0000u - 26128u);
        g.cycles(7);
        co_await g.invoke(g.read32(g.read32(base + 64u) + 12u), backs[6], base + 48u);
        g.cycles(2);
        co_await g.loop(backs[4]);
        g.cycles(2);
        li(c, v0, 0x004D0000u - 26160u);
        g.cycles(4);
        g.write32(base + 36u, 0x004D0000u - 26160u);
        li(c, v0, 0x004D0000u - 26208u);
        g.write32(base + 36u, 0x004D0000u - 26208u);
        g.cycles(3);
        c.r[v0].sd[0] = static_cast<std::int16_t>(flag & 0xFFFFu);
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            co_await g.invoke(0x00100400u, backs[5], self);
        }
    }
    g.cycles(2);
    c.r[v0].d[0] = self;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_00255590: release_sprites_twin con las tablas 0x4D0000 - 25328 y 0x4D0000 - 25284.
Task release_sprites_255590(Guest &g) {
    static const std::uint32_t backs[7] = {0x002555D4u, 0x00255604u, 0x00255610u, 0x0025561Cu,
                                           0x00255628u, 0x00255664u, 0x00255688u};
    return release_sprites_twin(g, 0x004D0000u - 25328u, 0x004D0000u - 25284u, backs);
}

// FUN_002556B0: release_sprites_twin con las tablas 0x4D0000 - 25216 y 0x4D0000 - 25172.
Task release_sprites_2556b0(Guest &g) {
    static const std::uint32_t backs[7] = {0x002556F4u, 0x00255724u, 0x00255730u, 0x0025573Cu,
                                           0x00255748u, 0x00255784u, 0x002557A8u};
    return release_sprites_twin(g, 0x004D0000u - 25216u, 0x004D0000u - 25172u, backs);
}

// FUN_0035B9D0: si a0 no es 0, para +12 y +16 (si no son 0) llama al metodo +8 de la tabla de su +8 con a1 = 1; para +28,
// al metodo +156 de la tabla de su +768; para +20, al metodo +8 de la tabla de su +76. Llama a
// destroy_new_array_00101F90(+24, 0x150000 - 16208), a operator_delete_array_00100380(+32) y a FUN_00223500(a0 + 48, -1),
// poniendo esos campos en 0. Si la media palabra baja de a1 (con signo) es > 0, llama a operator_delete_00100400 con a0.
// Devuelve a0.
Task release_members_35b9d0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    const std::uint64_t flag = c.r[a1].d[0];
    g.cycles(7);
    if (self != 0u) {
        static const std::uint32_t fields[4] = {12u, 16u, 28u, 20u};
        static const std::uint32_t tables[4] = {8u, 8u, 768u, 76u};
        static const std::uint32_t methods[4] = {8u, 8u, 156u, 8u};
        static const std::uint32_t backs[4] = {0x0035BA08u, 0x0035BA28u, 0x0035BA48u, 0x0035BA68u};
        for (int i = 0; i < 4; ++i) {
            li(c, a0, g.read32(base + fields[i]));
            g.cycles(i == 0 ? 3 : 4);
            if (c.r[a0].d[0] != 0u) {
                g.cycles(4);
                const std::uint32_t target = g.read32(g.read32(c.r[a0].w[0] + tables[i]) + methods[i]);
                co_await g.invoke(target, backs[i], c.r[a0].d[0], 1u);
            }
            g.write32(base + fields[i], 0u);
        }
        g.cycles(5);
        co_await g.invoke(0x00101F90u, 0x0035BA7Cu, g.read32(base + 24u), 0x00150000u - 16208u);
        g.write32(base + 24u, 0u);
        g.cycles(3);
        co_await g.invoke(0x00100380u, 0x0035BA88u, g.read32(base + 32u));
        g.cycles(3);
        g.write32(base + 32u, 0u);
        g.cycles(2);
        co_await g.invoke(0x00223500u, 0x0035BABCu, base + 48u, 0xFFFFFFFFu);
        g.cycles(2);
        co_await g.loop(0x0035BA98u);
        c.r[v0].sd[0] = static_cast<std::int16_t>(flag & 0xFFFFu);
        g.cycles(3);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            co_await g.invoke(0x00100400u, 0x0035BAACu, self);
        }
    }
    g.cycles(2);
    c.r[v0].d[0] = self;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// Comun a seis destructores: si a0 no es 0, escribe 0x4D0000 - x, - x + 8 y - x + 20 en +56, +20 y +36 y llama al metodo
// +84 de la tabla de +56 con a0; escribe 0x4D0000 - 3840/- 3832/- 3820 y despues 0x4D0000 - 3744/- 3736/- 3724, vuelve a
// llamar al metodo +84 y termina con task_base_tables_then_destruct. Si la media palabra baja de a1 (con signo) es > 0,
// llama a operator_delete_00100400 con a0. Devuelve a0.
static Task tables_twice_then_destruct(Guest &g, std::uint32_t x, std::uint32_t back_first, std::uint32_t back_second,
                                       std::uint32_t back_destruct, std::uint32_t back_delete) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    const std::uint64_t flag = c.r[a1].d[0];
    g.cycles(7);
    if (self != 0u) {
        li(c, v1, 0x004D0000u - x + 8u);
        g.write32(base + 56u, 0x004D0000u - x);
        g.write32(base + 20u, 0x004D0000u - x + 8u);
        li(c, v0, 0x004D0000u - x + 20u);
        g.write32(base + 36u, 0x004D0000u - x + 20u);
        g.cycles(13);
        co_await g.invoke(g.read32(g.read32(base + 56u) + 84u), back_first, self);
        g.cycles(2);
        li(c, v1, 0x004D0000u - 3832u);
        g.write32(base + 56u, 0x004D0000u - 3840u);
        g.write32(base + 20u, 0x004D0000u - 3832u);
        g.cycles(10);
        g.write32(base + 36u, 0x004D0000u - 3820u);
        li(c, v1, 0x004D0000u - 3736u);
        g.write32(base + 56u, 0x004D0000u - 3744u);
        g.write32(base + 20u, 0x004D0000u - 3736u);
        li(c, v0, 0x004D0000u - 3724u);
        g.write32(base + 36u, 0x004D0000u - 3724u);
        g.cycles(13);
        co_await g.invoke(g.read32(g.read32(base + 56u) + 84u), back_second, self);
        g.cycles(2);
        co_await task_base_tables_then_destruct(g, self, 12u, back_destruct);
        c.r[v0].sd[0] = static_cast<std::int16_t>(flag & 0xFFFFu);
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

// FUN_0037D390: tables_twice_then_destruct con x = 1648.
Task tables_destruct_37d390(Guest &g) {
    return tables_twice_then_destruct(g, 1648u, 0x0037D3E0u, 0x0037D444u, 0x0037D47Cu, 0x0037D494u);
}

// FUN_0037E530: tables_twice_then_destruct con x = 1792.
Task tables_destruct_37e530(Guest &g) {
    return tables_twice_then_destruct(g, 1792u, 0x0037E580u, 0x0037E5E4u, 0x0037E61Cu, 0x0037E634u);
}

// FUN_00388390: tables_twice_then_destruct con x = 2176.
Task tables_destruct_388390(Guest &g) {
    return tables_twice_then_destruct(g, 2176u, 0x003883E0u, 0x00388444u, 0x0038847Cu, 0x00388494u);
}

// FUN_003884B0: tables_twice_then_destruct con x = 2080.
Task tables_destruct_3884b0(Guest &g) {
    return tables_twice_then_destruct(g, 2080u, 0x00388500u, 0x00388564u, 0x0038859Cu, 0x003885B4u);
}

// FUN_003885D0: tables_twice_then_destruct con x = 1984.
Task tables_destruct_3885d0(Guest &g) {
    return tables_twice_then_destruct(g, 1984u, 0x00388620u, 0x00388684u, 0x003886BCu, 0x003886D4u);
}

// FUN_003886F0: tables_twice_then_destruct con x = 1888.
Task tables_destruct_3886f0(Guest &g) {
    return tables_twice_then_destruct(g, 1888u, 0x00388740u, 0x003887A4u, 0x003887DCu, 0x003887F4u);
}

// Comun a siete destructores: si a0 no es 0, escribe 0x4D0000 - x, - x + 8 y - x + 20 en +56, +20 y +36; despues escribe
// 0x4D0000 - y, - y + 8 y - y + 20 en +56, +20 y +36 y llama al metodo +84 de la tabla de +56 con a0; escribe 0x4D0000 -
// 3840/- 3832/- 3820 y despues 0x4D0000 - 3744/- 3736/- 3724, vuelve a llamar al metodo +84 y termina con
// task_base_tables_then_destruct. Si la media palabra baja de a1 (con signo) es > 0, llama a operator_delete_00100400 con a0.
// Devuelve a0.
static Task tables_thrice_then_destruct(Guest &g, std::uint32_t x, std::uint32_t y, std::uint32_t back_first,
                                        std::uint32_t back_second, std::uint32_t back_destruct, std::uint32_t back_delete) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    const std::uint64_t flag = c.r[a1].d[0];
    g.cycles(7);
    if (self != 0u) {
        li(c, v1, 0x004D0000u - x + 8u);
        g.write32(base + 56u, 0x004D0000u - x);
        g.write32(base + 20u, 0x004D0000u - x + 8u);
        li(c, v0, 0x004D0000u - x + 20u);
        g.cycles(10);
        g.write32(base + 36u, 0x004D0000u - x + 20u);
        li(c, v1, 0x004D0000u - y + 8u);
        g.write32(base + 56u, 0x004D0000u - y);
        g.write32(base + 20u, 0x004D0000u - y + 8u);
        li(c, v0, 0x004D0000u - y + 20u);
        g.write32(base + 36u, 0x004D0000u - y + 20u);
        g.cycles(13);
        co_await g.invoke(g.read32(g.read32(base + 56u) + 84u), back_first, self);
        g.cycles(2);
        li(c, v1, 0x004D0000u - 3832u);
        g.write32(base + 56u, 0x004D0000u - 3840u);
        g.write32(base + 20u, 0x004D0000u - 3832u);
        g.cycles(10);
        g.write32(base + 36u, 0x004D0000u - 3820u);
        li(c, v1, 0x004D0000u - 3736u);
        g.write32(base + 56u, 0x004D0000u - 3744u);
        g.write32(base + 20u, 0x004D0000u - 3736u);
        li(c, v0, 0x004D0000u - 3724u);
        g.write32(base + 36u, 0x004D0000u - 3724u);
        g.cycles(13);
        co_await g.invoke(g.read32(g.read32(base + 56u) + 84u), back_second, self);
        g.cycles(2);
        co_await task_base_tables_then_destruct(g, self, 12u, back_destruct);
        c.r[v0].sd[0] = static_cast<std::int16_t>(flag & 0xFFFFu);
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

// FUN_0037FCF0: tables_thrice_then_destruct con x = 2688, y = 1792.
Task tables_destruct_37fcf0(Guest &g) {
    return tables_thrice_then_destruct(g, 2688u, 1792u, 0x0037FD68u, 0x0037FDCCu, 0x0037FE04u, 0x0037FE1Cu);
}

// FUN_00387240: tables_thrice_then_destruct con x = 3648, y = 1792.
Task tables_destruct_387240(Guest &g) {
    return tables_thrice_then_destruct(g, 3648u, 1792u, 0x003872B8u, 0x0038731Cu, 0x00387354u, 0x0038736Cu);
}

// FUN_003873E0: tables_thrice_then_destruct con x = 3504, y = 1792.
Task tables_destruct_3873e0(Guest &g) {
    return tables_thrice_then_destruct(g, 3504u, 1792u, 0x00387458u, 0x003874BCu, 0x003874F4u, 0x0038750Cu);
}

// FUN_00387550: tables_thrice_then_destruct con x = 3360, y = 1792.
Task tables_destruct_387550(Guest &g) {
    return tables_thrice_then_destruct(g, 3360u, 1792u, 0x003875C8u, 0x0038762Cu, 0x00387664u, 0x0038767Cu);
}

// FUN_003880F0: tables_thrice_then_destruct con x = 2400, y = 1648.
Task tables_destruct_3880f0(Guest &g) {
    return tables_thrice_then_destruct(g, 2400u, 1648u, 0x00388168u, 0x003881CCu, 0x00388204u, 0x0038821Cu);
}

// FUN_00388240: tables_thrice_then_destruct con x = 2288, y = 1648.
Task tables_destruct_388240(Guest &g) {
    return tables_thrice_then_destruct(g, 2288u, 1648u, 0x003882B8u, 0x0038831Cu, 0x00388354u, 0x0038836Cu);
}

// FUN_0036CEC0: si a0 + 36 vale 1, escribe f12 en +32 y 32.0 + f13 en +36 del objeto de a0 + 24 y llama al metodo +36 de
// la tabla de +8 de ese objeto; despues escribe f12 - 64.0 en +32 y 32.0 + f13 en +36 del objeto de a0 + 20 y llama a su
// metodo +36. Si no vale 1, escribe f12 y f13 en +32 y +36 del objeto de a0 + 20 y llama a su metodo +36. Despues, con o el
// objeto de a0 + 20 y p el de a0 + 8, escribe en p + 52 (f13 + (o+444 + (o+168 + o+440)) / 2) - (p+184) / 2 y llama al
// metodo +36 de la tabla de p + 24 con a0 = p + 16. Devuelve lo que devuelve esa llamada.
Task place_pair_36cec0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = static_cast<std::uint32_t>(g.arg(0));
    const std::uint32_t x = c.f[12];
    const std::uint32_t y = c.f[13];
    li(c, v0, 1u);
    li(c, v1, g.read32(base + 36u));
    g.cycles(12);
    if (c.r[v1].d[0] == 1u) {
        li(c, v1, g.read32(base + 24u));
        li(c, v0, 0x42000000u);
        c.f[0] = 0x42000000u;
        const std::uint32_t y2 = fp::ee::add(c.fcr31, c.f[0], y);
        g.write32(c.r[v1].w[0] + 32u, x);
        li(c, v0, g.read32(base + 24u));
        g.write32(c.r[v0].w[0] + 36u, y2);
        const std::uint32_t first = g.read32(base + 24u);
        g.cycles(13);
        co_await g.invoke(g.read32(g.read32(first + 8u) + 36u), 0x0036CF24u, first);
        li(c, v1, 0x42800000u);
        li(c, v0, g.read32(base + 20u));
        c.f[0] = fp::ee::sub(c.fcr31, x, 0x42800000u);
        g.write32(c.r[v0].w[0] + 32u, c.f[0]);
        li(c, v0, g.read32(base + 20u));
        g.write32(c.r[v0].w[0] + 36u, y2);
        const std::uint32_t second = g.read32(base + 20u);
        g.cycles(13);
        co_await g.invoke(g.read32(g.read32(second + 8u) + 36u), 0x0036CF58u, second);
        g.cycles(2);
        li(c, v1, g.read32(base + 20u));
    } else {
        li(c, v0, g.read32(base + 20u));
        g.write32(c.r[v0].w[0] + 32u, x);
        li(c, v0, g.read32(base + 20u));
        g.write32(c.r[v0].w[0] + 36u, y);
        const std::uint32_t second = g.read32(base + 20u);
        g.cycles(9);
        co_await g.invoke(g.read32(g.read32(second + 8u) + 36u), 0x0036CF84u, second);
        li(c, v1, g.read32(base + 20u));
        g.cycles(1);
    }
    const std::uint32_t o = c.r[v1].w[0];
    const std::uint32_t p = g.read32(base + 8u);
    const std::uint32_t sum = fp::ee::add(c.fcr31, g.read32(o + 168u), g.read32(o + 440u));
    std::uint32_t half = fp::ee::add(c.fcr31, g.read32(o + 444u), sum);
    half = fp::ee::div(c.fcr31, half, 0x40000000u);
    c.f[0] = fp::ee::div(c.fcr31, g.read32(p + 184u), 0x40000000u);
    half = fp::ee::add(c.fcr31, y, half);
    c.f[0] = fp::ee::sub(c.fcr31, half, c.f[0]);
    g.write32(p + 52u, c.f[0]);
    li(c, v0, g.read32(base + 8u));
    const std::uint32_t q = c.r[v0].w[0];
    g.cycles(19);
    co_await g.invoke(g.read32(g.read32(q + 24u) + 36u), 0x0036CFD4u, q + 16u);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_003BD310: si a0 no es 0, guarda las tablas 0x004D0000 + 3904, + 3912 y + 3924 en +56, +20 y +36 y 0 en gp - 28456;
// si +76 no es 0 llama al metodo +8 de la tabla de su +60 con a1 = 1, y pone +76 en 0. Si el byte +65 no es 0 lo pone en 0;
// si es 0 y +80 no es 0, llama al metodo +8 de la tabla de su +12 con a1 = 1. Pone +80 en 0, llama a
// destroy_new_array_00101F90 con (+84, 0x00150000 - 16208), pone +84 en 0 y termina con task_base_tables_then_destruct.
// Si la media palabra baja de a1 (con signo) es > 0, llama a operator_delete_00100400 con a0. Devuelve a0.
Task release_parts_then_delete_3bd310(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    const std::uint64_t flag = c.r[a1].d[0];
    g.cycles(7);
    if (self != 0u) {
        li(c, v1, 0x004D0000u + 3912u);
        li(c, v0, 0x004D0000u + 3924u);
        g.write32(base + 56u, 0x004D0000u + 3904u);
        g.write32(base + 20u, 0x004D0000u + 3912u);
        g.write32(base + 36u, 0x004D0000u + 3924u);
        g.write32(c.r[gp].w[0] - 28456u, 0u);
        const std::uint32_t first = g.read32(base + 76u);
        li(c, a0, first);
        g.cycles(13);
        if (first != 0u) {
            g.cycles(4);
            co_await g.invoke(g.read32(g.read32(first + 60u) + 8u), 0x003BD370u, first, 1u);
        }
        g.write32(base + 76u, 0u);
        c.r[v0].d[0] = g.read8(base + 65u);
        g.cycles(4);
        if (c.r[v0].d[0] != 0u) {
            g.write8(base + 65u, 0u);
            g.cycles(3);
            g.write32(base + 80u, 0u);
            co_await g.loop(0x003BD3A0u);
        } else {
            const std::uint32_t second = g.read32(base + 80u);
            li(c, a0, second);
            g.cycles(3);
            if (second != 0u) {
                g.cycles(4);
                co_await g.invoke(g.read32(g.read32(second + 12u) + 8u), 0x003BD39Cu, second, 1u);
            }
            g.write32(base + 80u, 0u);
            g.cycles(1);
        }
        g.cycles(4);
        co_await g.invoke(0x00101F90u, 0x003BD3B0u, g.read32(base + 84u), 0x00150000u - 16208u);
        g.cycles(2);
        g.write32(base + 84u, 0u);
        co_await task_base_tables_then_destruct(g, self, 12u, 0x003BD3E8u);
        c.r[v0].sd[0] = static_cast<std::int16_t>(flag & 0xFFFFu);
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            co_await g.invoke(0x00100400u, 0x003BD400u, self);
        }
    }
    g.cycles(2);
    c.r[v0].d[0] = self;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_003C06B0: llama a FUN_003AD1C0 con a3 y guarda el resultado en la pila +124; reserva 188 bytes (operator_new_00100590)
// y, si no es 0, los construye con FUN_00258030; guarda el bloque en +64. Llama a FUN_003AD1D0 con a3 y al metodo +188 de la
// tabla de +56 del bloque con (bloque, t0, 1, pila +124, resultado, 1, a1, 0); llama a FUN_00256A00 con (bloque, a2); pone
// 1 en los bytes +177, +178 y +172 del bloque; llama a FUN_00137920 y a FUN_001373A0 con (resultado, a0). Guarda en +80 la
// media palabra baja de a2 limitada entre las medias palabras de gp - 29284 y gp - 29280.
Task build_child_3c06b0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t arg_t0 = c.r[t0].d[0];
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    const std::uint64_t arg_a1 = c.r[a1].d[0];
    const std::uint64_t arg_a2 = c.r[a2].d[0];
    const std::uint64_t arg_a3 = c.r[a3].d[0];
    const std::uint32_t out = c.r[sp].w[0] + 124u;
    g.cycles(15);
    const std::uint64_t first = co_await g.invoke(0x003AD1C0u, 0x003C06ECu, arg_a3);
    g.write32(out, static_cast<std::uint32_t>(first));
    g.cycles(3);
    const std::uint64_t obj = co_await g.invoke(0x00100590u, 0x003C06F8u, 188u);
    g.cycles(2);
    if (obj != 0u) {
        g.cycles(2);
        co_await g.invoke(0x00258030u, 0x003C0708u, obj);
    }
    g.cycles(3);
    g.write32(base + 64u, static_cast<std::uint32_t>(obj));
    const std::uint64_t second = co_await g.invoke(0x003AD1D0u, 0x003C0714u, arg_a3);
    const std::uint32_t block = g.read32(base + 64u);
    g.cycles(11);
    co_await g.invoke(g.read32(g.read32(block + 56u) + 188u), 0x003C0740u, block, arg_t0, 1u, out, second, 1u, arg_a1,
                      0u);
    g.cycles(3);
    co_await g.invoke(0x00256A00u, 0x003C074Cu, g.read32(base + 64u), arg_a2);
    li(c, v1, 1u);
    g.write8(g.read32(base + 64u) + 177u, 1u);
    g.write8(g.read32(base + 64u) + 178u, 1u);
    li(c, v0, g.read32(base + 64u));
    g.cycles(8);
    g.write8(c.r[v0].w[0] + 172u, 1u);
    const std::uint64_t parent = co_await g.invoke(0x00137920u, 0x003C076Cu);
    g.cycles(3);
    co_await g.invoke(0x001373A0u, 0x003C0778u, parent, self);
    const std::uint64_t low = g.read16(c.r[gp].w[0] - 29284u);
    c.r[a1].d[0] = arg_a2 & 65535u;
    c.r[v1].d[0] = static_cast<std::int64_t>(c.r[a1].d[0]) < static_cast<std::int64_t>(low) ? 1u : 0u;
    g.cycles(5);
    c.r[a0].d[0] = low;
    if (c.r[v1].d[0] != 0u) {
        g.cycles(2);
        c.r[a1].d[0] = low & 65535u;
        co_await g.loop(0x003C07A0u);
    } else {
        const std::uint64_t high = g.read16(c.r[gp].w[0] - 29280u);
        c.r[v1].d[0] = high;
        g.cycles(4);
        c.r[a0].d[0] = high;
        if (static_cast<std::int64_t>(high) < static_cast<std::int64_t>(c.r[a1].d[0])) {
            c.r[a1].d[0] = high & 65535u;
            g.cycles(1);
        }
    }
    c.r[v1].d[0] = c.r[a1].d[0] & 65535u;
    g.cycles(3);
    g.write32(base + 80u, c.r[v1].w[0]);
    g.cycles(9);
    co_return c.r[v0].d[0];
}

// FUN_00259CE0: llama a task_construct_00136ED0 con (a0, 1536); escribe en orden las tablas de las bases intermedias en
// +56, +20, +36 y +72 (la ultima queda 0x004D0000 - 25808, - 25800, - 25788 y - 25728), 0 en +60..+112 salvo 1.0 en +80,
// 0 en +92 (byte), +104, +106 y +120 (medias palabras). Guarda en +124 FUN_0025CB30 con (primer campo de get_game_001363C0,
// 4), 0x00410000 - 11344 en +128 y 0 en +132..+148. Devuelve a0.
Task construct_259ce0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    g.cycles(6);
    co_await g.invoke(0x00136ED0u, 0x00259CF8u, self, 1536u);
    g.write32(base + 72u, 0x004C0000u - 26080u);
    g.write32(base + 60u, 0u);
    g.write32(base + 64u, 0u);
    g.write32(base + 68u, 0u);
    g.write32(base + 72u, 0x004C0000u - 26048u);
    g.write32(base + 76u, 0u);
    g.write32(base + 80u, 0x3F800000u);
    g.write32(base + 84u, 0u);
    g.write32(base + 88u, 0u);
    g.write32(base + 100u, 0u);
    g.write32(base + 96u, 0u);
    g.write8(base + 92u, 0u);
    g.write32(base + 56u, 0x004D0000u - 25440u);
    g.write32(base + 20u, 0x004D0000u - 25432u);
    g.write32(base + 36u, 0x004D0000u - 25420u);
    g.write32(base + 72u, 0x004D0000u - 25360u);
    g.write32(base + 56u, 0x004D0000u - 25616u);
    g.write32(base + 20u, 0x004D0000u - 25608u);
    g.write32(base + 36u, 0x004D0000u - 25596u);
    g.write32(base + 72u, 0x004D0000u - 25536u);
    g.write16(base + 104u, 0u);
    g.write16(base + 106u, 0u);
    g.write32(base + 108u, 0u);
    g.write32(base + 112u, 0u);
    g.write32(base + 56u, 0x004D0000u - 25808u);
    g.write32(base + 20u, 0x004D0000u - 25800u);
    g.write32(base + 36u, 0x004D0000u - 25788u);
    g.write32(base + 72u, 0x004D0000u - 25728u);
    li(c, t3, 0x004D0000u - 25420u);
    li(c, t2, 0x004D0000u - 25360u);
    li(c, t1, 0x004D0000u - 25616u);
    li(c, t0, 0x004D0000u - 25608u);
    li(c, a3, 0x004D0000u - 25596u);
    li(c, a2, 0x004D0000u - 25536u);
    li(c, a1, 0x004D0000u - 25808u);
    li(c, a0, 0x004D0000u - 25800u);
    li(c, v1, 0x004D0000u - 25788u);
    li(c, v0, 0x004D0000u - 25728u);
    g.cycles(59);
    g.write16(base + 120u, 0u);
    const std::uint64_t game = co_await g.invoke(0x001363C0u, 0x00259DE4u);
    g.cycles(3);
    const std::uint64_t value =
        co_await g.invoke(0x0025CB30u, 0x00259DF0u, g.read32(static_cast<std::uint32_t>(game)), 4u);
    g.write32(base + 124u, static_cast<std::uint32_t>(value));
    g.write32(base + 128u, 0x00410000u - 11344u);
    g.write32(base + 132u, 0u);
    g.write32(base + 136u, 0u);
    g.write32(base + 140u, 0u);
    g.write16(base + 144u, 0u);
    g.write16(base + 146u, 0u);
    g.write8(base + 148u, 0u);
    c.r[v0].d[0] = self;
    g.cycles(15);
    co_return c.r[v0].d[0];
}

// FUN_00385A60: segun +72: 1 llama a FUN_00385470, 2 llama a FUN_00385240. Con 3: si el paso (+0) es 0 llama a
// FUN_003BFFD0 con +76, suma 1 al paso y pone 0 en +60; con paso 1, si el estado (+48) de +76 vale 4, suma 1 al paso y pone
// 0 en +60; con paso 2 llama al metodo +96 de la tabla de +56 y, si el byte bajo devuelto vale 1, llama a FUN_00136940.
Task step_385a60(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    li(c, v1, 3u);
    li(c, a1, g.read32(base + 72u));
    g.cycles(7);
    if (c.r[a1].d[0] != 3u) {
        li(c, v1, 2u);
        g.cycles(3);
        if (c.r[a1].d[0] != 2u) {
            li(c, v1, 1u);
            g.cycles(3);
            if (c.r[a1].d[0] != 1u) {
                g.cycles(2);
            } else {
                g.cycles(2);
                co_await g.invoke(0x00385470u, 0x00385AA4u, self);
                g.cycles(2);
            }
        } else {
            g.cycles(2);
            co_await g.invoke(0x00385240u, 0x00385AB4u, self);
            g.cycles(2);
        }
    } else {
        c.r[v1].d[0] = g.read16(base);
        g.cycles(3);
        if (c.r[v1].d[0] == 0u) {
            g.cycles(2);
            co_await g.invoke(0x003BFFD0u, 0x00385B44u, g.read32(base + 76u));
            li(c, v1, g.read16(base) + 1u);
            g.write16(base, static_cast<std::uint16_t>(c.r[v1].w[0]));
            g.cycles(5);
            g.write16(base + 60u, 0u);
            co_await g.loop(0x00385AC8u);
        }
        c.r[a0].d[0] = g.read16(base);
        li(c, v1, 1u);
        g.cycles(4);
        if (c.r[a0].d[0] == 1u) {
            li(c, v1, 4u);
            li(c, a0, g.read32(g.read32(base + 76u) + 48u));
            g.cycles(5);
            if (c.r[a0].d[0] == 4u) {
                li(c, v1, g.read16(base) + 1u);
                g.write16(base, static_cast<std::uint16_t>(c.r[v1].w[0]));
                g.write16(base + 60u, 0u);
                g.cycles(4);
            }
        }
        c.r[a0].d[0] = g.read16(base);
        li(c, v1, 2u);
        g.cycles(4);
        if (c.r[a0].d[0] != 2u) {
            g.cycles(4);
            co_return c.r[v0].d[0];
        }
        g.cycles(4);
        const std::uint64_t done = co_await g.invoke(g.read32(g.read32(base + 56u) + 96u), 0x00385B1Cu, self);
        c.r[a0].d[0] = done & 255u;
        li(c, v1, 1u);
        g.cycles(4);
        if (c.r[a0].d[0] != 1u) {
            g.cycles(4);
            co_return c.r[v0].d[0];
        }
        g.cycles(2);
        co_await g.invoke(0x00136940u, 0x00385B34u, self);
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_003BD1E0: toma FUN_0025CB30 con (primer campo de get_game_001363C0, 7). Si el byte +65 es 0, reserva 16 bytes
// (operator_new_00100590), los construye con FUN_0014D940, los guarda en +80 y llama a FUN_0014D7B0 con (+80, media palabra
// +36 y +38 del resultado, 0, 1). Reserva 64 bytes, los construye con texture_construct_0014D5C0, los guarda en +76 y llama a
// FUN_0014CD50 con (+76, resultado, +80, -1, 0). Reserva 400 bytes (operator_new_array_00100480) y, si no es 0, llama a
// construct_new_array_001022A0 con (bloque, 0x00150000 - 15808, 0x00150000 - 16208, 384, 1); lo guarda en +84. Llama al
// metodo +20 de la tabla de +8 del arreglo, pone +76 en arreglo +160, llama a sprite_set_depth_0014C5F0 con f12 = +72 y al
// metodo +36 de la tabla de +8.
Task build_sprite_3bd1e0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    g.cycles(7);
    const std::uint64_t game = co_await g.invoke(0x001363C0u, 0x003BD1FCu);
    g.cycles(3);
    const std::uint64_t info = co_await g.invoke(0x0025CB30u, 0x003BD208u, g.read32(static_cast<std::uint32_t>(game)), 7u);
    const std::uint32_t info_base = static_cast<std::uint32_t>(info);
    c.r[v0].d[0] = g.read8(base + 65u);
    g.cycles(4);
    if (c.r[v0].d[0] == 0u) {
        g.cycles(2);
        const std::uint64_t texture = co_await g.invoke(0x00100590u, 0x003BD220u, 16u);
        g.cycles(2);
        if (texture != 0u) {
            g.cycles(2);
            co_await g.invoke(0x0014D940u, 0x003BD230u, texture);
        }
        g.write32(base + 80u, static_cast<std::uint32_t>(texture));
        g.cycles(7);
        co_await g.invoke(0x0014D7B0u, 0x003BD24Cu, g.read32(base + 80u), g.read16(info_base + 36u),
                          g.read16(info_base + 38u), 0u, 1u);
    }
    g.cycles(2);
    const std::uint64_t image = co_await g.invoke(0x00100590u, 0x003BD254u, 64u);
    g.cycles(2);
    if (image != 0u) {
        g.cycles(2);
        co_await g.invoke(0x0014D5C0u, 0x003BD264u, image);
    }
    g.write32(base + 76u, static_cast<std::uint32_t>(image));
    g.cycles(7);
    co_await g.invoke(0x0014CD50u, 0x003BD280u, g.read32(base + 76u), info, g.read32(base + 80u), 0xFFFFFFFFu, 0u);
    g.cycles(2);
    std::uint64_t array = co_await g.invoke(0x00100480u, 0x003BD288u, 400u);
    g.cycles(2);
    if (array != 0u) {
        g.cycles(8);
        array = co_await g.invoke(0x001022A0u, 0x003BD2B0u, array, 0x00150000u - 15808u, 0x00150000u - 16208u, 384u, 1u);
        g.cycles(1);
    }
    g.write32(base + 84u, static_cast<std::uint32_t>(array));
    const std::uint64_t sprite = word(g.read32(base + 84u));
    const std::uint32_t sprite_base = static_cast<std::uint32_t>(sprite);
    g.cycles(6);
    co_await g.invoke(g.read32(g.read32(sprite_base + 8u) + 20u), 0x003BD2CCu, sprite);
    li(c, v0, g.read32(base + 76u));
    g.write32(sprite_base + 160u, c.r[v0].w[0]);
    c.f[12] = g.read32(base + 72u);
    g.cycles(5);
    co_await g.invoke(0x0014C5F0u, 0x003BD2E0u, sprite);
    g.cycles(4);
    co_await g.invoke(g.read32(g.read32(sprite_base + 8u) + 36u), 0x003BD2F0u, sprite);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_00382290: con paso (+0) 0 reserva 76 bytes (operator_new_00100590), los construye con opening_movie_construct_00357E00,
// los guarda en +92, llama a opening_movie_reset_00357DF0 con (+92, media palabra +82) y a task_add_child_00137320 con
// (a0, +92), suma 1 al paso y pone 0 en +60. Con paso 1, si el estado (+48) de +92 vale 4, llama al metodo +44 de su tabla
// de +56 con a1 = 1 (si no es 0), pone +92 en 0, suma 1 al paso y pone 0 en +60. Con paso 2, si el byte +85 es 0 llama a
// FUN_00136940; si no, pone 4 en +72 y 0 en el paso y en +60.
Task opening_movie_step_382290(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    li(c, v1, 2u);
    c.r[a2].d[0] = g.read16(base);
    g.cycles(8);
    if (c.r[a2].d[0] != 2u) {
        li(c, a1, 1u);
        g.cycles(3);
        if (c.r[a2].d[0] != 1u) {
            g.cycles(2);
            if (c.r[a2].d[0] != 0u) {
                g.cycles(2);
            } else {
                g.cycles(2);
                const std::uint64_t movie = co_await g.invoke(0x00100590u, 0x003822D4u, 76u);
                g.cycles(2);
                if (movie != 0u) {
                    g.cycles(2);
                    co_await g.invoke(0x00357E00u, 0x003822E4u, movie);
                }
                g.write32(base + 92u, static_cast<std::uint32_t>(movie));
                g.cycles(4);
                co_await g.invoke(0x00357DF0u, 0x003822F4u, g.read32(base + 92u), g.read16(base + 82u));
                g.cycles(3);
                co_await g.invoke(0x00137320u, 0x00382300u, self, g.read32(base + 92u));
                li(c, v1, g.read16(base) + 1u);
                g.write16(base, static_cast<std::uint16_t>(c.r[v1].w[0]));
                g.cycles(5);
                g.write16(base + 60u, 0u);
            }
        } else {
            const std::uint32_t movie = g.read32(base + 92u);
            li(c, a0, movie);
            li(c, v1, 4u);
            li(c, a2, g.read32(movie + 48u));
            g.cycles(5);
            if (c.r[a2].d[0] != 4u) {
                g.cycles(5);
                co_return c.r[v0].d[0];
            }
            g.cycles(2);
            if (movie != 0u) {
                g.cycles(4);
                co_await g.invoke(g.read32(g.read32(movie + 56u) + 44u), 0x00382340u, movie);
            }
            g.write32(base + 92u, 0u);
            li(c, v1, g.read16(base) + 1u);
            g.write16(base, static_cast<std::uint16_t>(c.r[v1].w[0]));
            g.cycles(6);
            g.write16(base + 60u, 0u);
        }
    } else {
        c.r[v1].d[0] = g.read8(base + 85u);
        g.cycles(3);
        if (c.r[v1].d[0] == 0u) {
            g.cycles(2);
            co_await g.invoke(0x00136940u, 0x00382384u, self);
            g.cycles(2);
            co_await g.loop(0x00382374u);
        } else {
            li(c, v1, 4u);
            g.write32(base + 72u, 4u);
            g.write16(base, 0u);
            g.write16(base + 60u, 0u);
            g.cycles(4);
        }
    }
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_0036B200: libera +360 (operator_delete_array_00100380) y lo pone en 0; si a2 no es 0, reserva 8 bytes
// (operator_new_array_00100480), los guarda en +360 con (a2, 0) y los pone en +524 de +352. Llama a
// text_window_show_line_00142380 con (+352, media palabra baja de a1, 1), a FUN_00140900 con +352 y a sound_bank_play_001CC8C0
// con (+104 de +364, 29, 127, 64). Si FUN_0013EE30 con +28 de +352 no devuelve 1, llama al metodo +172 de la tabla de +768
// de +352 con (+352, +8 de get_game_001363C0 + 672, o 0). Pone 0 en +16 y +20 de +348 y llama con +348 a FUN_00258240
// (f12 = 1.0, f13 = 0), FUN_00258230 (f12 = 0), FUN_00258220 (f12 = 5.0) y FUN_002581D0 (a1 = 1); pone 0 en +48 de +348 y
// suma 1 a +328.
Task show_line_36b200(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    const std::uint64_t line = c.r[a1].d[0];
    const std::uint64_t count = c.r[a2].d[0];
    g.cycles(10);
    co_await g.invoke(0x00100380u, 0x0036B228u, g.read32(base + 360u));
    g.cycles(2);
    g.write32(base + 360u, 0u);
    if (count != 0u) {
        g.cycles(2);
        const std::uint64_t pair = co_await g.invoke(0x00100480u, 0x0036B238u, 8u);
        g.write32(base + 360u, static_cast<std::uint32_t>(pair));
        g.write32(g.read32(base + 360u), static_cast<std::uint32_t>(count));
        g.write32(g.read32(base + 360u) + 4u, 0u);
        li(c, v1, g.read32(base + 360u));
        li(c, v0, g.read32(base + 352u));
        g.write32(c.r[v0].w[0] + 524u, c.r[v1].w[0]);
        g.cycles(8);
    }
    g.cycles(4);
    co_await g.invoke(0x00142380u, 0x0036B268u, g.read32(base + 352u), line & 65535u, 1u);
    g.cycles(2);
    co_await g.invoke(0x00140900u, 0x0036B270u, g.read32(base + 352u));
    li(c, v0, g.read32(base + 364u));
    g.cycles(6);
    co_await g.invoke(0x001CC8C0u, 0x0036B288u, g.read32(c.r[v0].w[0] + 104u), 29u, 127u, 64u);
    li(c, v0, g.read32(base + 352u));
    g.cycles(3);
    const std::uint64_t state = co_await g.invoke(0x0013EE30u, 0x0036B294u, g.read32(c.r[v0].w[0] + 28u));
    li(c, v1, 1u);
    g.cycles(3);
    if (state != 1u) {
        g.cycles(2);
        const std::uint64_t game = co_await g.invoke(0x001363C0u, 0x0036B2A8u);
        li(c, a1, g.read32(static_cast<std::uint32_t>(game) + 8u));
        g.cycles(3);
        if (c.r[a1].d[0] != 0u) {
            li(c, a1, c.r[a1].w[0] + 672u);
            g.cycles(1);
        }
        const std::uint32_t window = g.read32(base + 352u);
        g.cycles(5);
        co_await g.invoke(g.read32(g.read32(window + 768u) + 172u), 0x0036B2CCu, window, c.r[a1].d[0]);
    }
    li(c, v1, g.read32(base + 348u));
    li(c, v0, 0x3F800000u);
    c.f[13] = 0u;
    c.f[12] = 0x3F800000u;
    g.write32(c.r[v1].w[0] + 16u, 0u);
    g.write32(c.r[v1].w[0] + 20u, 0u);
    const std::uint64_t effect = word(g.read32(base + 348u));
    g.cycles(9);
    co_await g.invoke(0x00258240u, 0x0036B2F0u, effect);
    c.f[12] = 0u;
    g.cycles(3);
    co_await g.invoke(0x00258230u, 0x0036B2FCu, effect);
    li(c, v0, 0x40A00000u);
    c.f[12] = 0x40A00000u;
    g.cycles(4);
    co_await g.invoke(0x00258220u, 0x0036B30Cu, effect);
    g.cycles(3);
    co_await g.invoke(0x002581D0u, 0x0036B318u, effect, 1u);
    li(c, v1, g.read32(base + 348u));
    g.write32(c.r[v1].w[0] + 48u, 0u);
    li(c, v1, g.read32(base + 328u) + 1u);
    g.write32(base + 328u, c.r[v1].w[0]);
    g.cycles(11);
    co_return c.r[v0].d[0];
}

// FUN_002217C0: si a0 no es 0, escribe las tablas 0x004D0000 - 26576/- 26568/- 26556/- 26496 y despues - 26112/- 26104/
// - 26092/- 26032 en +56, +20, +36 y +72, llama a FUN_00257DF0; escribe - 25808/- 25800/- 25788/- 25728, llama a
// FUN_00259C30; escribe - 25616/- 25608/- 25596/- 25536, llama a FUN_0025AAB0 y a FUN_0025ACE0 con a1 = 0. Si la media
// palabra baja de a1 (con signo) es > 0, llama a operator_delete_00100400. Devuelve a0.
Task tables_destruct_2217c0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    const std::uint64_t flag = c.r[a1].d[0];
    g.cycles(7);
    if (self != 0u) {
        li(c, v1, 0x004D0000u - 26556u);
        li(c, v0, 0x004D0000u - 26496u);
        g.write32(base + 56u, 0x004D0000u - 26576u);
        g.write32(base + 20u, 0x004D0000u - 26568u);
        g.write32(base + 36u, 0x004D0000u - 26556u);
        g.cycles(13);
        g.write32(base + 72u, 0x004D0000u - 26496u);
        li(c, v1, 0x004D0000u - 26092u);
        li(c, v0, 0x004D0000u - 26032u);
        g.write32(base + 56u, 0x004D0000u - 26112u);
        g.write32(base + 20u, 0x004D0000u - 26104u);
        g.write32(base + 36u, 0x004D0000u - 26092u);
        g.cycles(13);
        g.write32(base + 72u, 0x004D0000u - 26032u);
        co_await g.invoke(0x00257DF0u, 0x00221844u, self);
        g.cycles(2);
        li(c, v1, 0x004D0000u - 25788u);
        li(c, v0, 0x004D0000u - 25728u);
        g.write32(base + 56u, 0x004D0000u - 25808u);
        g.write32(base + 20u, 0x004D0000u - 25800u);
        g.write32(base + 36u, 0x004D0000u - 25788u);
        g.cycles(14);
        g.write32(base + 72u, 0x004D0000u - 25728u);
        co_await g.invoke(0x00259C30u, 0x00221884u, self);
        g.cycles(2);
        li(c, v1, 0x004D0000u - 25596u);
        li(c, v0, 0x004D0000u - 25536u);
        g.write32(base + 56u, 0x004D0000u - 25616u);
        g.write32(base + 20u, 0x004D0000u - 25608u);
        g.write32(base + 36u, 0x004D0000u - 25596u);
        g.cycles(14);
        g.write32(base + 72u, 0x004D0000u - 25536u);
        co_await g.invoke(0x0025AAB0u, 0x002218C4u, self);
        g.cycles(3);
        co_await g.invoke(0x0025ACE0u, 0x002218D0u, self, 0u);
        c.r[v0].sd[0] = static_cast<std::int16_t>(flag & 0xFFFFu);
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            co_await g.invoke(0x00100400u, 0x002218E8u, self);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_00336440: pone 0 en +4; libera con a1 = 1 (metodo +8 de la tabla indicada, si no es 0) y pone en 0: +8 (tabla +16),
// +0 (tabla +16); libera +16 con operator_delete_array_00100380; +20 (metodo +44 de la tabla +56), +48 (tabla +8), +32
// (tabla +36); +28 queda con 0 en +0, +4 y +8 y se libera con operator_delete_00100400. Si +52 no es 0, pone 0 en su +16,
// libera su +20 (metodo +156 de la tabla +768), pone 0 en +20 y +24 y lo libera con operator_delete_00100400. Llama a
// FUN_00337F60 con (+12, 1) y pone 0 en +52 y +12.
Task release_parts_336440(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    g.write32(base + 4u, 0u);
    std::uint32_t part = g.read32(base + 8u);
    li(c, a0, part);
    g.cycles(9);
    if (part != 0u) {
        g.cycles(4);
        co_await g.invoke(g.read32(g.read32(part + 16u) + 8u), 0x00336474u, part, 1u);
    }
    g.write32(base + 8u, 0u);
    part = g.read32(base);
    li(c, a0, part);
    g.cycles(4);
    if (part != 0u) {
        g.cycles(4);
        co_await g.invoke(g.read32(g.read32(part + 16u) + 8u), 0x00336494u, part, 1u);
    }
    g.write32(base, 0u);
    g.cycles(3);
    co_await g.invoke(0x00100380u, 0x003364A0u, g.read32(base + 16u));
    g.write32(base + 16u, 0u);
    part = g.read32(base + 20u);
    li(c, a0, part);
    g.cycles(4);
    if (part != 0u) {
        g.cycles(4);
        co_await g.invoke(g.read32(g.read32(part + 56u) + 44u), 0x003364C0u, part, 1u);
    }
    g.write32(base + 20u, 0u);
    part = g.read32(base + 48u);
    li(c, a0, part);
    g.cycles(4);
    if (part != 0u) {
        g.cycles(4);
        co_await g.invoke(g.read32(g.read32(part + 8u) + 8u), 0x003364E0u, part, 1u);
    }
    g.write32(base + 48u, 0u);
    part = g.read32(base + 32u);
    li(c, a0, part);
    g.cycles(4);
    if (part != 0u) {
        g.cycles(4);
        co_await g.invoke(g.read32(g.read32(part + 36u) + 8u), 0x00336500u, part, 1u);
    }
    g.write32(base + 32u, 0u);
    part = g.read32(base + 28u);
    li(c, a0, part);
    g.cycles(4);
    if (part != 0u) {
        g.write32(part, 0u);
        g.write32(part + 4u, 0u);
        g.cycles(4);
        g.write32(part + 8u, 0u);
        co_await g.invoke(0x00100400u, 0x00336520u, part);
    }
    g.write32(base + 28u, 0u);
    const std::uint64_t holder = word(g.read32(base + 52u));
    const std::uint32_t holder_base = static_cast<std::uint32_t>(holder);
    g.cycles(4);
    if (holder != 0u) {
        g.write32(holder_base + 16u, 0u);
        part = g.read32(holder_base + 20u);
        li(c, a0, part);
        g.cycles(4);
        if (part != 0u) {
            g.cycles(4);
            co_await g.invoke(g.read32(g.read32(part + 768u) + 156u), 0x00336550u, part, 1u);
        }
        g.write32(holder_base + 20u, 0u);
        g.cycles(4);
        g.write32(holder_base + 24u, 0u);
        co_await g.invoke(0x00100400u, 0x00336560u, holder);
    }
    g.write32(base + 52u, 0u);
    g.cycles(4);
    co_await g.invoke(0x00337F60u, 0x00336570u, g.read32(base + 12u), 1u);
    g.write32(base + 12u, 0u);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_00358E40: libera con a1 = 1 (metodo +8 de la tabla indicada, si no es 0) y pone en 0: +76 (tabla +12); +80 con
// destroy_new_array_00101F90 (a1 = 0x00150000 - 10912); +88 con operator_delete_00100400; +92 (metodo +156 de la tabla
// +768), +96 (tabla +16), +100 (metodo +44 de la tabla +56). Si +104 no es 0, escribe 0x004C0000 - 11504 en su +388, llama
// al metodo +24 de la tabla de +72 con su +64, pone 0 en el byte +384, llama a FUN_0014AC40 con (+64, -1) y lo libera con
// operator_delete_00100400. Despues +108 (tabla +8) y +112 (tabla +176).
Task release_parts_358e40(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    std::uint32_t part = g.read32(base + 76u);
    li(c, a0, part);
    g.cycles(8);
    if (part != 0u) {
        g.cycles(4);
        co_await g.invoke(g.read32(g.read32(part + 12u) + 8u), 0x00358E70u, part, 1u);
    }
    g.write32(base + 76u, 0u);
    g.cycles(5);
    co_await g.invoke(0x00101F90u, 0x00358E84u, g.read32(base + 80u), 0x00150000u - 10912u);
    g.write32(base + 80u, 0u);
    g.cycles(3);
    co_await g.invoke(0x00100400u, 0x00358E90u, g.read32(base + 88u));
    g.write32(base + 88u, 0u);
    part = g.read32(base + 92u);
    li(c, a0, part);
    g.cycles(4);
    if (part != 0u) {
        g.cycles(4);
        co_await g.invoke(g.read32(g.read32(part + 768u) + 156u), 0x00358EB0u, part, 1u);
    }
    g.write32(base + 92u, 0u);
    part = g.read32(base + 96u);
    li(c, a0, part);
    g.cycles(4);
    if (part != 0u) {
        g.cycles(4);
        co_await g.invoke(g.read32(g.read32(part + 16u) + 8u), 0x00358ED0u, part, 1u);
    }
    g.write32(base + 96u, 0u);
    part = g.read32(base + 100u);
    li(c, a0, part);
    g.cycles(4);
    if (part != 0u) {
        g.cycles(4);
        co_await g.invoke(g.read32(g.read32(part + 56u) + 44u), 0x00358EF0u, part, 1u);
    }
    g.write32(base + 100u, 0u);
    const std::uint64_t holder = word(g.read32(base + 104u));
    const std::uint32_t holder_base = static_cast<std::uint32_t>(holder);
    g.cycles(4);
    if (holder != 0u) {
        li(c, v0, 0x004C0000u - 11504u);
        g.write32(holder_base + 388u, 0x004C0000u - 11504u);
        g.cycles(7);
        co_await g.invoke(g.read32(g.read32(holder_base + 72u) + 24u), 0x00358F1Cu, holder_base + 64u);
        g.cycles(4);
        g.write8(holder_base + 384u, 0u);
        co_await g.invoke(0x0014AC40u, 0x00358F2Cu, holder_base + 64u, 0xFFFFFFFFu);
        g.cycles(2);
        co_await g.invoke(0x00100400u, 0x00358F34u, holder);
    }
    g.write32(base + 104u, 0u);
    part = g.read32(base + 108u);
    li(c, a0, part);
    g.cycles(4);
    if (part != 0u) {
        g.cycles(4);
        co_await g.invoke(g.read32(g.read32(part + 8u) + 8u), 0x00358F54u, part, 1u);
    }
    g.write32(base + 108u, 0u);
    part = g.read32(base + 112u);
    li(c, a0, part);
    g.cycles(4);
    if (part != 0u) {
        g.cycles(4);
        co_await g.invoke(g.read32(g.read32(part + 176u) + 8u), 0x00358F74u, part, 1u);
    }
    g.write32(base + 112u, 0u);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_0035ED90: si +4 no es 0, pone en su byte +163 1 si su media palabra +104 vale 3 y 0 si no. Si el byte +176 de +4 no
// es 0 y el metodo +120 de la tabla +56 de +4 devuelve distinto de 0, llama a los metodos +28 de la tabla +208 de +20 y de
// la tabla +448 con +20 + 240 y termina. Si no, toma pad_get_repeated_0013B120 con (get_pads_00135C90, -1), la media
// palabra +168 de +4 y el metodo +156 de la tabla +56 de +4 (f0); si el byte +176 no es 0 usa 0 en lugar de la pulsacion.
// Llama a los metodos +12 de la tabla +208 de +20 y de la tabla +448 con +20 + 240, con (media palabra, pulsacion, f12 = f0).
Task scroll_list_35ed90(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    std::uint32_t list = g.read32(base + 4u);
    li(c, a0, list);
    g.cycles(10);
    if (list != 0u) {
        c.r[v1].d[0] = g.read16(list + 104u);
        li(c, v0, 3u);
        g.cycles(4);
        if (c.r[v1].d[0] == 3u) {
            li(c, v0, 1u);
            g.cycles(3);
            g.write8(list + 163u, 1u);
        } else {
            g.write8(list + 163u, 0u);
            g.cycles(1);
        }
    }
    list = g.read32(base + 4u);
    li(c, a0, list);
    c.r[v0].d[0] = g.read8(list + 176u);
    g.cycles(4);
    if (c.r[v0].d[0] != 0u) {
        g.cycles(4);
        const std::uint64_t busy = co_await g.invoke(g.read32(g.read32(list + 56u) + 120u), 0x0035EDF8u, list);
        g.cycles(2);
        if (busy != 0u) {
            const std::uint32_t view = g.read32(base + 20u);
            g.cycles(5);
            co_await g.invoke(g.read32(g.read32(view + 208u) + 28u), 0x0035EE14u, view);
            li(c, v0, g.read32(base + 20u));
            g.cycles(5);
            co_await g.invoke(g.read32(g.read32(c.r[v0].w[0] + 448u) + 28u), 0x0035EE28u, c.r[v0].w[0] + 240u);
            g.cycles(8);
            co_return c.r[v0].d[0];
        }
    }
    g.cycles(2);
    const std::uint64_t pads = co_await g.invoke(0x00135C90u, 0x0035EE38u);
    g.cycles(3);
    const std::uint64_t pressed = co_await g.invoke(0x0013B120u, 0x0035EE44u, pads, 0xFFFFFFFFu);
    list = g.read32(base + 4u);
    const std::uint64_t index = g.read16(list + 168u);
    std::uint64_t button = pressed & 65535u;
    g.cycles(6);
    co_await g.invoke(g.read32(g.read32(list + 56u) + 156u), 0x0035EE5Cu, list);
    const std::uint32_t speed = c.f[0];
    c.r[v0].d[0] = g.read8(g.read32(base + 4u) + 176u);
    g.cycles(4);
    if (c.r[v0].d[0] != 0u) {
        button = 0u;
        g.cycles(1);
    }
    const std::uint32_t view = g.read32(base + 20u);
    c.f[12] = speed;
    g.cycles(7);
    co_await g.invoke(g.read32(g.read32(view + 208u) + 12u), 0x0035EE8Cu, view, index, button);
    li(c, v0, g.read32(base + 20u));
    c.f[12] = speed;
    g.cycles(8);
    co_await g.invoke(g.read32(g.read32(c.r[v0].w[0] + 448u) + 12u), 0x0035EEACu, c.r[v0].w[0] + 240u, index, button);
    g.cycles(2);
    co_await g.loop(0x0035EE28u);
    g.cycles(8);
    co_return c.r[v0].d[0];
}

// FUN_00260470: si a0 no es 0, escribe 0x004D0000 - 23024 en +608, 0x004D0000 - 22576 en la palabra +28 de +108,
// 0x004D0000 - 22824 en la palabra apuntada por la palabra 0 de +108, 0x004D0000 - 23016 en +104 y (a0 + 612) - (+80) en
// la palabra +4 de +80. Llama a FUN_00223500 con (a0 + 528, -1), (a0 + 448, -1), a destroy_array_00102030 con
// (a0 + 128, 0x00223500, 80, 4) y, como a0 + 80 no es 0, escribe 0x004D0000 - 24704 en +104 y 0x004D0000 - 24696 en la
// palabra 0 de +80. Llama a FUN_00223500 con (a0, 0). Si a1 no es 0 y a0 + 620 no es 0, escribe 0x004D0000 - 22496 en
// +648, 0x004D0000 - 22428 en la palabra 0 de +620, (a0 + 652) - (+620) en la palabra +4 de +620 y 0 en +640 y +644.
// Si la media palabra baja de a1 (con signo) es > 0, llama a operator_delete_00100400. Devuelve a0.
Task tables_destruct_260470(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    const std::uint64_t flag = c.r[a1].d[0];
    g.cycles(7);
    if (self != 0u) {
        g.write32(base + 608u, 0x004D0000u - 23024u);
        g.write32(g.read32(base + 108u) + 28u, 0x004D0000u - 22576u);
        const std::uint32_t inner = g.read32(g.read32(base + 108u));
        g.write32(inner, 0x004D0000u - 22824u);
        g.write32(base + 104u, 0x004D0000u - 23016u);
        const std::uint32_t part = g.read32(base + 80u);
        li(c, t0, 0x004D0000u - 22576u);
        li(c, a3, 0x004D0000u - 22824u);
        li(c, a2, inner);
        li(c, v1, part);
        li(c, v0, base + 612u - part);
        g.cycles(22);
        g.write32(part + 4u, base + 612u - part);
        co_await g.invoke(0x00223500u, 0x002604E4u, base + 528u, 0xFFFFFFFFu);
        g.cycles(3);
        co_await g.invoke(0x00223500u, 0x002604F0u, base + 448u, 0xFFFFFFFFu);
        g.cycles(6);
        co_await g.invoke(0x00102030u, 0x00260508u, base + 128u, 0x00220000u + 13568u, 80u, 4u);
        li(c, v0, base + 80u);
        g.cycles(3);
        if (c.r[v0].d[0] != 0u) {
            li(c, v1, 0x004D0000u - 24696u);
            g.write32(base + 104u, 0x004D0000u - 24704u);
            li(c, v0, g.read32(base + 80u));
            g.cycles(8);
            g.write32(c.r[v0].w[0], 0x004D0000u - 24696u);
            co_await g.loop(0x00260514u);
        }
        g.cycles(3);
        co_await g.invoke(0x00223500u, 0x00260520u, self, 0u);
        g.cycles(2);
        if (flag != 0u) {
            li(c, v0, base + 620u);
            g.cycles(3);
            if (c.r[v0].d[0] != 0u) {
                li(c, a0, 0x004D0000u - 22428u);
                g.write32(base + 648u, 0x004D0000u - 22496u);
                const std::uint32_t tail = g.read32(base + 620u);
                g.write32(tail, 0x004D0000u - 22428u);
                const std::uint32_t tail2 = g.read32(base + 620u);
                li(c, v1, tail2);
                g.write32(tail2 + 4u, base + 652u - tail2);
                g.write32(base + 640u, 0u);
                g.write32(base + 644u, 0u);
                g.cycles(13);
            }
        }
        c.r[v0].sd[0] = static_cast<std::int16_t>(flag & 0xFFFFu);
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            co_await g.invoke(0x00100400u, 0x00260580u, self);
        }
    }
    g.cycles(2);
    c.r[v0].d[0] = self;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_0035E2C0: escribe en 0x00527B98 el entero truncado del flotante apuntado por la palabra +32 de +20 y en 0x00527B9C,
// 0x00527BA0 y 0x00527BA4 el de los apuntados por las palabras +32, +272 y +512 de +24, cambiando 0 por 1 cuando el
// flotante es > 0. Llama a get_game_001363C0 dos veces y a FUN_001CE870 con la palabra juego::reproductor_flujos del
// juego. Llama a maybe_SetVoice con 0 si el flotante apuntado por la palabra +32 de +28 es 0 y con 1 si no.
// Escribe la media palabra gp - 28964 en 0x00527BA8 y devuelve lo de maybe_SetVoice.
Task store_settings_35e2c0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    const auto round_up = [&](std::uint32_t value) {
        if (c.r[v1].d[0] == 0u) {
            c.f[0] = 0u;
            fpu_compare(c, fp::key(value) <= fp::key(c.f[0]));
            g.cycles(5);
            if ((c.fcr31 & kFpuCondition) == 0) {
                li(c, v1, 1u);
                g.cycles(1);
            }
        }
    };
    const auto truncate_at = [&](std::uint32_t pointer) {
        const std::uint32_t value = g.read32(pointer);
        c.f[0] = fp::cvt_w_s(value);
        li(c, v1, c.f[0]);
        return value;
    };
    std::uint32_t pointer = g.read32(g.read32(base + 20u) + 32u);
    truncate_at(pointer);
    g.write32(0x00520000u + 31640u, c.r[v1].w[0]);
    pointer = g.read32(g.read32(base + 24u) + 32u);
    li(c, v0, pointer);
    std::uint32_t value = truncate_at(pointer);
    g.cycles(19);
    round_up(value);
    li(c, v0, 0x00520000u);
    g.write32(0x00520000u + 31644u, c.r[v1].w[0]);
    pointer = g.read32(g.read32(base + 24u) + 272u);
    li(c, v0, pointer);
    value = truncate_at(pointer);
    g.cycles(10);
    round_up(value);
    li(c, v0, 0x00520000u);
    g.write32(0x00520000u + 31648u, c.r[v1].w[0]);
    pointer = g.read32(g.read32(base + 24u) + 512u);
    li(c, v0, pointer);
    value = truncate_at(pointer);
    g.cycles(10);
    round_up(value);
    li(c, v0, 0x00520000u);
    g.cycles(3);
    g.write32(0x00520000u + 31652u, c.r[v1].w[0]);
    co_await g.invoke(0x001363C0u, 0x0035E3B0u);
    g.cycles(2);
    const std::uint64_t game = co_await g.invoke(0x001363C0u, 0x0035E3B8u);
    g.cycles(2);
    co_await g.invoke(0x001CE870u, 0x0035E3C0u, g.read32(static_cast<std::uint32_t>(game) + juego::reproductor_flujos));
    pointer = g.read32(g.read32(base + 28u) + 32u);
    li(c, v0, pointer);
    c.f[0] = 0u;
    value = g.read32(pointer);
    fpu_compare(c, fp::key(c.f[0]) == fp::key(value));
    g.cycles(7);
    if (c.fcr31 & kFpuCondition) {
        g.cycles(2);
        c.r[v0].d[0] = 0u;
    } else {
        li(c, v0, 1u);
        g.cycles(1);
    }
    g.cycles(2);
    co_await g.invoke(0x002B5730u, 0x0035E3F0u, c.r[v0].d[0] & 65535u);
    li(c, a0, g.read16(c.r[gp].w[0] - 28964u));
    li(c, v1, 0x00520000u);
    g.write32(0x00520000u + 31656u, c.r[a0].w[0]);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_00393200: pide 188 bytes a operator_new_00100590 y, si no es 0, llama a FUN_00258030 con ese bloque y escribe
// 0x004D0000 - 26576, - 26568, - 26556 y - 26496 y despues 0x004D0000 - 1216, - 1208, - 1196 y - 1136 en sus +56, +20, +36
// y +72. Guarda el bloque en a0 + 1248 y llama a FUN_00255910 con (bloque, 2, media palabra +1288 con signo) y a
// FUN_00138900 con (bloque + 164, a1). Escribe 1 en el byte +178 del bloque y llama al metodo +128 de su tabla +56 con
// (bloque, sp + 64), donde sp + 64 = 0, 0x42A00000, 0x461C4000 y 0x3F800000. Si FUN_0025A180 con el bloque no devuelve 0,
// llama a FUN_0025C320 con lo devuelto. Llama a FUN_0025A0F0 con (bloque, palabra +8 de get_game_001363C0 + 672, o 0 si es 0).
Task build_child_393200(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t arg1 = g.arg(1);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    g.cycles(9);
    const std::uint64_t child = co_await g.invoke(0x00100590u, 0x00393224u, 188u);
    g.cycles(2);
    if (child != 0u) {
        const std::uint32_t block = static_cast<std::uint32_t>(child);
        g.cycles(2);
        co_await g.invoke(0x00258030u, 0x003932D8u, child);
        g.write32(block + 56u, 0x004D0000u - 26576u);
        g.write32(block + 20u, 0x004D0000u - 26568u);
        g.write32(block + 36u, 0x004D0000u - 26556u);
        g.write32(block + 72u, 0x004D0000u - 26496u);
        g.write32(block + 56u, 0x004D0000u - 1216u);
        g.write32(block + 20u, 0x004D0000u - 1208u);
        g.write32(block + 36u, 0x004D0000u - 1196u);
        li(c, v1, 0x004D0000u - 1196u);
        li(c, v0, 0x004D0000u - 1136u);
        g.cycles(25);
        g.write32(block + 72u, 0x004D0000u - 1136u);
        co_await g.loop(0x0039322Cu);
    }
    g.write32(base + 1248u, static_cast<std::uint32_t>(child));
    const std::uint64_t depth = static_cast<std::uint64_t>(
        static_cast<std::int64_t>(static_cast<std::int16_t>(g.read16(base + 1288u))));
    g.cycles(5);
    co_await g.invoke(0x00255910u, 0x00393240u, g.read32(base + 1248u), 2u, depth);
    li(c, v0, g.read32(base + 1248u));
    g.cycles(4);
    co_await g.invoke(0x00138900u, 0x00393250u, c.r[v0].w[0] + 164u, arg1);
    const std::uint32_t shown = g.read32(base + 1248u);
    li(c, a2, shown);
    li(c, a3, 1u);
    li(c, v1, 0x461C4000u);
    li(c, v0, 0x3F800000u);
    g.write8(shown + 178u, 1u);
    const std::uint32_t frame = c.r[sp].w[0];
    g.write32(frame + 68u, 0x42A00000u);
    g.write32(frame + 72u, 0x461C4000u);
    g.write32(frame + 76u, 0x3F800000u);
    g.write32(frame + 64u, 0u);
    const std::uint32_t target = g.read32(base + 1248u);
    g.cycles(16);
    co_await g.invoke(g.read32(g.read32(target + 56u) + 128u), 0x00393290u, target, frame + 64u);
    g.cycles(2);
    const std::uint64_t found = co_await g.invoke(0x0025A180u, 0x00393298u, g.read32(base + 1248u));
    g.cycles(2);
    if (found != 0u) {
        g.cycles(2);
        co_await g.invoke(0x0025C320u, 0x003932A8u, found);
    }
    g.cycles(2);
    const std::uint64_t game = co_await g.invoke(0x001363C0u, 0x003932B0u);
    std::uint32_t slot = g.read32(static_cast<std::uint32_t>(game) + 8u);
    g.cycles(3);
    if (slot != 0u) {
        slot += 672u;
        g.cycles(1);
    }
    g.cycles(2);
    co_await g.invoke(0x0025A0F0u, 0x003932C8u, g.read32(base + 1248u), slot);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_002605C0: si la media palabra baja de a1 no es 0, escribe a0 + 612 en +620 y +80, a0 + 620 en +108,
// 0x004D0000 - 24448 en +612, 0x004D0000 - 22496 en +648, 0x004D0000 - 22428 en la palabra 0 de +620, (a0 + 652) - (+620)
// en la palabra +4 de +620, 0 en el byte +624 y en +640 y +644. Llama a color_animation_reset_00223550 con a0. Escribe
// 0x004D0000 - 24704 en +104, 0x004D0000 - 24696 en la palabra 0 de +80, 0 en +84, +88 y +92, -1 en +96, 0 en las medias
// palabras +100 y +102, 0x004D0000 - 23024 en +608, 0x004D0000 - 22576 en la palabra +28 de +108, 0x004D0000 - 22824 en la
// palabra apuntada por la palabra 0 de +108, 0x004D0000 - 23016 en +104 y (a0 + 612) - (+80) en la palabra +4 de +80.
// Llama a construct_array_001020B0 con (a0 + 128, 0x00223550, 0x00223500, 80, 4) y a color_animation_reset_00223550
// con a0 + 448 y a0 + 528. Devuelve a0.
Task construct_2605c0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    const std::uint64_t flag = c.r[a1].d[0];
    c.r[v0].sd[0] = static_cast<std::int16_t>(flag & 0xFFFFu);
    g.cycles(9);
    if (c.r[v0].d[0] != 0u) {
        g.write32(base + 620u, base + 612u);
        g.write32(base + 80u, base + 612u);
        g.write32(base + 108u, base + 620u);
        g.write32(base + 612u, 0x004D0000u - 24448u);
        g.write32(base + 648u, 0x004D0000u - 22496u);
        const std::uint32_t tail = g.read32(base + 620u);
        g.write32(tail, 0x004D0000u - 22428u);
        const std::uint32_t tail2 = g.read32(base + 620u);
        g.write32(tail2 + 4u, base + 652u - tail2);
        g.write8(base + 624u, 0u);
        g.write32(base + 640u, 0u);
        li(c, a0, 0x004D0000u - 22428u);
        li(c, v1, tail2);
        li(c, v0, base + 652u - tail2);
        g.cycles(23);
        g.write32(base + 644u, 0u);
        co_await g.loop(0x002605E4u);
    }
    g.cycles(2);
    co_await g.invoke(0x00223550u, 0x002605ECu, self);
    g.write32(base + 104u, 0x004D0000u - 24704u);
    g.write32(g.read32(base + 80u), 0x004D0000u - 24696u);
    g.write32(base + 84u, 0u);
    g.write32(base + 88u, 0u);
    g.write32(base + 92u, 0u);
    g.write32(base + 96u, 0xFFFFFFFFu);
    g.write16(base + 100u, 0u);
    g.write16(base + 102u, 0u);
    g.write32(base + 608u, 0x004D0000u - 23024u);
    g.write32(g.read32(base + 108u) + 28u, 0x004D0000u - 22576u);
    const std::uint32_t inner = g.read32(g.read32(base + 108u));
    g.write32(inner, 0x004D0000u - 22824u);
    g.write32(base + 104u, 0x004D0000u - 23016u);
    const std::uint32_t part = g.read32(base + 80u);
    li(c, t1, inner);
    li(c, t2, 0x004D0000u - 22824u);
    li(c, t3, 0x004D0000u - 22576u);
    li(c, v1, part);
    li(c, v0, base + 612u - part);
    g.cycles(41);
    g.write32(part + 4u, base + 612u - part);
    co_await g.invoke(0x001020B0u, 0x00260690u, base + 128u, 0x00220000u + 13648u, 0x00220000u + 13568u, 80u, 4u);
    g.cycles(2);
    co_await g.invoke(0x00223550u, 0x00260698u, base + 448u);
    g.cycles(2);
    co_await g.invoke(0x00223550u, 0x002606A0u, base + 528u);
    g.cycles(2);
    c.r[v0].d[0] = self;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_003159B0: si la palabra gp - 28952 no es 0, llama al metodo +32 de la tabla de +48 con +48. Si devuelve 1 o 2 y
// FUN_002F2E08 con +48 devuelve 0, pide 20 bytes a FUN_003205E0 y, si no es 0, llama a FUN_00322DF0 con el bloque y
// escribe 0x004C0000 - 10416 y despues 0x004D0000 - 14944 en +0, 0 en +4, (gp - 28952) + 152 en +8, 32 en +12, a0 en +16
// y 0x004D0000 - 16896 en +0, y suma 1 a +56 de a0. Llama a FUN_00321590 con (palabra gp - 28952, bloque).
Task add_entry_3159b0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    const std::uint64_t owner = word(g.read32(c.r[gp].w[0] - 28952u));
    g.cycles(9);
    if (owner != 0u) {
        const std::uint32_t item = g.read32(base + 48u);
        g.cycles(5);
        const std::uint64_t kind = co_await g.invoke(g.read32(g.read32(item) + 32u), 0x003159E8u, item);
        li(c, v1, 4u);
        g.cycles(3);
        li(c, v1, 3u);
        if (kind == 4u) {
            g.cycles(7);
            co_return c.r[v0].d[0];
        }
        g.cycles(2);
        if (kind == 3u) {
            g.cycles(7);
            co_return c.r[v0].d[0];
        }
        li(c, v1, 2u);
        g.cycles(3);
        li(c, v1, 1u);
        if (kind != 2u) {
            g.cycles(2);
            if (kind != 1u) {
                g.cycles(2);
                if (kind == 0u) {
                    g.cycles(7);
                    co_return c.r[v0].d[0];
                }
                g.cycles(8);
                co_return c.r[v0].d[0];
            }
        }
        g.cycles(2);
        const std::uint64_t busy = co_await g.invoke(0x002F2E08u, 0x00315A28u, g.read32(base + 48u));
        g.cycles(2);
        li(c, a0, 20u);
        if (busy == 0u) {
            g.cycles(2);
            const std::uint64_t entry = co_await g.invoke(0x003205E0u, 0x00315A38u);
            g.cycles(2);
            if (entry != 0u) {
                const std::uint32_t block = static_cast<std::uint32_t>(entry);
                g.cycles(2);
                std::uint64_t list = owner;
                if (owner != 0u) {
                    list = word(static_cast<std::uint32_t>(owner) + 152u);
                    g.cycles(1);
                }
                g.cycles(2);
                co_await g.invoke(0x00322DF0u, 0x00315A54u, entry);
                g.write32(block, 0x004C0000u - 10416u);
                g.write32(block + 4u, 0u);
                g.write32(block, 0x004D0000u - 14944u);
                g.write32(block + 8u, static_cast<std::uint32_t>(list));
                g.write32(block + 12u, 32u);
                g.write32(block + 16u, base);
                g.write32(block, 0x004D0000u - 16896u);
                const std::uint32_t total = g.read32(base + 56u) + 1u;
                g.write32(base + 56u, total);
                li(c, v1, 32u);
                li(c, v0, total);
                g.cycles(17);
            }
            g.cycles(3);
            co_await g.invoke(0x00321590u, 0x00315AA4u, owner, entry);
        }
    }
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// Si a0 no es 0, escribe tres niveles de tablas con n = x, 2688 y 1792 (cada nivel pone 0x004D0000 - n en +56, - n + 8 en
// +20 y - n + 20 en +36) y llama al metodo +84 de la tabla de +56; despues hace lo mismo que tables_thrice_then_destruct
// desde su primera llamada (niveles 3840 y 3744, metodo +84, task_destruct_00136DC0 y operator_delete_00100400 si el half
// de a1 es > 0). Devuelve a0.
static Task tables_four_then_destruct(Guest &g, std::uint32_t x, std::uint32_t back_first, std::uint32_t back_second,
                                      std::uint32_t back_destruct, std::uint32_t back_delete) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    const std::uint64_t flag = c.r[a1].d[0];
    g.cycles(7);
    if (self != 0u) {
        li(c, v1, 0x004D0000u - x + 8u);
        g.write32(base + 56u, 0x004D0000u - x);
        g.write32(base + 20u, 0x004D0000u - x + 8u);
        g.cycles(10);
        g.write32(base + 36u, 0x004D0000u - x + 20u);
        li(c, v1, 0x004D0000u - 2688u + 8u);
        g.write32(base + 56u, 0x004D0000u - 2688u);
        g.write32(base + 20u, 0x004D0000u - 2688u + 8u);
        g.cycles(10);
        g.write32(base + 36u, 0x004D0000u - 2688u + 20u);
        li(c, v1, 0x004D0000u - 1792u + 8u);
        g.write32(base + 56u, 0x004D0000u - 1792u);
        g.write32(base + 20u, 0x004D0000u - 1792u + 8u);
        li(c, v0, 0x004D0000u - 1792u + 20u);
        g.write32(base + 36u, 0x004D0000u - 1792u + 20u);
        g.cycles(13);
        co_await g.invoke(g.read32(g.read32(base + 56u) + 84u), back_first, self);
        g.cycles(2);
        li(c, v1, 0x004D0000u - 3832u);
        g.write32(base + 56u, 0x004D0000u - 3840u);
        g.write32(base + 20u, 0x004D0000u - 3832u);
        g.cycles(10);
        g.write32(base + 36u, 0x004D0000u - 3820u);
        li(c, v1, 0x004D0000u - 3736u);
        g.write32(base + 56u, 0x004D0000u - 3744u);
        g.write32(base + 20u, 0x004D0000u - 3736u);
        li(c, v0, 0x004D0000u - 3724u);
        g.write32(base + 36u, 0x004D0000u - 3724u);
        g.cycles(13);
        co_await g.invoke(g.read32(g.read32(base + 56u) + 84u), back_second, self);
        g.cycles(2);
        co_await task_base_tables_then_destruct(g, self, 12u, back_destruct);
        c.r[v0].sd[0] = static_cast<std::int16_t>(flag & 0xFFFFu);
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

// FUN_00387FA0: tables_thrice_then_destruct con x = 2512, y = 1648.
Task tables_destruct_387fa0(Guest &g) {
    return tables_thrice_then_destruct(g, 2512u, 1648u, 0x00388018u, 0x0038807Cu, 0x003880B4u, 0x003880CCu);
}

// FUN_003879E0: tables_four_then_destruct con x = 3040.
Task tables_destruct_3879e0(Guest &g) {
    return tables_four_then_destruct(g, 3040u, 0x00387A80u, 0x00387AE4u, 0x00387B1Cu, 0x00387B34u);
}

// FUN_00387CE0: tables_four_then_destruct con x = 2864.
Task tables_destruct_387ce0(Guest &g) {
    return tables_four_then_destruct(g, 2864u, 0x00387D80u, 0x00387DE4u, 0x00387E1Cu, 0x00387E34u);
}

// FUN_003876A0: tables_four_then_destruct con x = 3216.
Task tables_destruct_3876a0(Guest &g) {
    return tables_four_then_destruct(g, 3216u, 0x00387740u, 0x003877A4u, 0x003877DCu, 0x003877F4u);
}

// FUN_00381CC0: si a0 + 84 (p) no es 0: si p + 8 no es 0 llama al metodo +8 de su tabla de +60 con a1 = 1; pone p + 8 a 0,
// llama a destroy_new_array_00101F90 con p + 4 y con p + 0 (con sprite_destruct_0014C0B0) poniendolos a 0 y libera p con
// operator_delete_00100400. Pone +84 a 0. Para +132 (tabla +12), +136 (tabla +60) y +140 (tabla +8), si no es 0 llama al
// metodo +8 de esa tabla con a1 = 1, y pone el campo a 0. Si +80 (q) no es 0, llama a destroy_new_array_00101F90 con q + 0
// y sprite_destruct_0014C0B0, pone q + 0 a 0, llama a FUN_00223500 con q + 16 y -1 y libera q con operator_delete_00100400;
// pone +80 a 0. Si +76 no es 0 llama al metodo +44 de su tabla de +56 con a1 = 1; pone +76 a 0. Libera +144 y +100 con
// operator_delete_array_00100380 y los pone a 0.
Task release_parts_381cc0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = static_cast<std::uint32_t>(g.arg(0));
    const std::uint64_t holder = word(g.read32(base + 84u));
    const std::uint32_t holder_base = static_cast<std::uint32_t>(holder);
    g.cycles(7);
    if (holder != 0u) {
        const std::uint32_t part = g.read32(holder_base + 8u);
        li(c, a0, part);
        g.cycles(3);
        if (part != 0u) {
            g.cycles(4);
            co_await g.invoke(g.read32(g.read32(part + 60u) + 8u), 0x00381CF8u, part, 1u);
        }
        g.write32(holder_base + 8u, 0u);
        g.cycles(5);
        co_await g.invoke(0x00101F90u, 0x00381D0Cu, g.read32(holder_base + 4u), 0x0014C0B0u);
        g.write32(holder_base + 4u, 0u);
        g.cycles(5);
        co_await g.invoke(0x00101F90u, 0x00381D20u, g.read32(holder_base), 0x0014C0B0u);
        g.cycles(3);
        g.write32(holder_base, 0u);
        co_await g.invoke(0x00100400u, 0x00381D2Cu, holder);
    }
    g.write32(base + 84u, 0u);
    struct Slot {
        std::uint32_t field;
        std::uint32_t table;
        std::uint32_t back;
    };
    static constexpr Slot slots[] = {{132u, 12u, 0x00381D4Cu}, {136u, 60u, 0x00381D6Cu}, {140u, 8u, 0x00381D8Cu}};
    for (const Slot &s : slots) {
        const std::uint32_t part = g.read32(base + s.field);
        li(c, a0, part);
        g.cycles(4);
        if (part != 0u) {
            g.cycles(4);
            co_await g.invoke(g.read32(g.read32(part + s.table) + 8u), s.back, part, 1u);
        }
        g.write32(base + s.field, 0u);
    }
    const std::uint64_t list = word(g.read32(base + 80u));
    const std::uint32_t list_base = static_cast<std::uint32_t>(list);
    g.cycles(4);
    if (list != 0u) {
        g.cycles(4);
        co_await g.invoke(0x00101F90u, 0x00381DACu, g.read32(list_base), 0x0014C0B0u);
        g.cycles(4);
        g.write32(list_base, 0u);
        co_await g.invoke(0x00223500u, 0x00381DBCu, list_base + 16u, 0xFFFFFFFFu);
        g.cycles(2);
        co_await g.invoke(0x00100400u, 0x00381DC4u, list);
    }
    g.write32(base + 80u, 0u);
    const std::uint32_t menu = g.read32(base + 76u);
    li(c, a0, menu);
    g.cycles(4);
    if (menu != 0u) {
        g.cycles(4);
        co_await g.invoke(g.read32(g.read32(menu + 56u) + 44u), 0x00381DE4u, menu, 1u);
    }
    g.write32(base + 76u, 0u);
    g.cycles(3);
    co_await g.invoke(0x00100380u, 0x00381DF0u, g.read32(base + 144u));
    g.write32(base + 144u, 0u);
    g.cycles(3);
    co_await g.invoke(0x00100380u, 0x00381DFCu, g.read32(base + 100u));
    g.write32(base + 100u, 0u);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_00255440: si a0 no es 0, escribe las tablas 0x004D0000 - 25808 (+56), - 25800 (+20), - 25788 (+36) y - 25728 (+72);
// si el byte +148 es 0 llama a destroy_new_array_00101F90 con +140 y 0x002557D0 y pone +140 a 0. Pone a 0 los half +144 y
// +106; para +108 y +112, si no es 0 llama al metodo +8 de su tabla de +36 con a1 = 1, y pone el campo a 0. Si +4 no es 0
// llama a operator_delete_array_00100380 con +4 - 16; pone +4 a 0. Escribe las tablas - 25616, - 25608, - 25596 y - 25536,
// llama a FUN_0025AAB0 con a0 y a FUN_0025ACE0 con a0 y 0, y si el half de a1 es > 0 libera a0 con operator_delete_00100400.
// Devuelve a0.
Task destruct_255440(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    const std::uint64_t flag = c.r[a1].d[0];
    g.cycles(7);
    if (self != 0u) {
        constexpr std::uint32_t K = 0x004D0000u;
        g.write32(base + 56u, K - 25808u);
        g.write32(base + 20u, K - 25800u);
        li(c, v1, K - 25788u);
        g.write32(base + 36u, K - 25788u);
        g.write32(base + 72u, K - 25728u);
        const std::uint8_t kept = g.read8(base + 148u);
        c.r[v0].d[0] = kept;
        g.cycles(15);
        if (kept == 0u) {
            g.cycles(4);
            co_await g.invoke(0x00101F90u, 0x00255570u, g.read32(base + 140u), 0x002557D0u);
            g.cycles(2);
            g.write32(base + 140u, 0u);
            co_await g.loop(0x00255498u);
        }
        g.write16(base + 144u, 0u);
        g.write16(base + 106u, 0u);
        std::uint32_t part = g.read32(base + 108u);
        li(c, a0, part);
        g.cycles(5);
        if (part != 0u) {
            g.cycles(4);
            co_await g.invoke(g.read32(g.read32(part + 36u) + 8u), 0x002554BCu, part, 1u);
        }
        g.write32(base + 108u, 0u);
        part = g.read32(base + 112u);
        li(c, a0, part);
        g.cycles(4);
        if (part != 0u) {
            g.cycles(4);
            co_await g.invoke(g.read32(g.read32(part + 36u) + 8u), 0x002554DCu, part, 1u);
        }
        g.write32(base + 112u, 0u);
        const std::uint32_t buffer = g.read32(base + 4u);
        li(c, v0, buffer);
        g.cycles(4);
        if (buffer != 0u) {
            g.cycles(2);
            co_await g.invoke(0x00100380u, 0x002554F4u, buffer - 16u);
        }
        g.cycles(2);
        g.write32(base + 4u, 0u);
        g.write32(base + 56u, K - 25616u);
        g.write32(base + 20u, K - 25608u);
        li(c, v1, K - 25596u);
        g.write32(base + 36u, K - 25596u);
        li(c, v0, K - 25536u);
        g.cycles(14);
        g.write32(base + 72u, K - 25536u);
        co_await g.invoke(0x0025AAB0u, 0x00255534u, self);
        g.cycles(3);
        co_await g.invoke(0x0025ACE0u, 0x00255540u, self, 0ull);
        c.r[v0].sd[0] = static_cast<std::int16_t>(flag & 0xFFFFu);
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            co_await g.invoke(0x00100400u, 0x00255558u, self);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_0025FE70: si a0 no es 0, escribe 0x004D0000 - 24192 en +608, - 23728 en *(+108) + 28, - 23976 en **(+108), - 24184 en
// +104 y - 23992 en +672, y en *(+80) + 4 la distancia de *(+80) a a0 + 2128. Llama a FUN_00223500 con -1 y a0 + 2048, + 1968,
// + 1888, + 1808, + 1728 y + 1648; a destroy_array_00102030 con a0 + 688, FUN_00223500, 80 y 12; a texture_destruct_0014D560
// con a0 + 612 y 0, y a FUN_00260470 con a0 y 0. Si a1 no es 0 (y a0 + 2136 no es 0), escribe - 22496 en +2164, - 22428 en
// *(+2136) + 0, en *(+2136) + 4 la distancia de *(+2136) a a0 + 2168, y pone +2156 y +2160 a 0. Si el half de a1 es > 0 libera
// a0 con operator_delete_00100400. Devuelve a0.
Task destruct_25fe70(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    const std::uint64_t flag = c.r[a1].d[0];
    g.cycles(7);
    if (self != 0u) {
        constexpr std::uint32_t K = 0x004D0000u;
        g.write32(base + 608u, K - 24192u);
        li(c, t1, K - 23728u);
        li(c, t0, K - 23976u);
        li(c, a2, K - 24184u);
        g.write32(g.read32(base + 108u) + 28u, K - 23728u);
        const std::uint32_t inner = g.read32(g.read32(base + 108u));
        li(c, a3, inner);
        g.write32(inner, K - 23976u);
        g.write32(base + 104u, K - 24184u);
        g.write32(base + 672u, K - 23992u);
        const std::uint32_t pool = g.read32(base + 80u);
        li(c, v1, pool);
        li(c, v0, base + 2128u - pool);
        g.cycles(25);
        g.write32(pool + 4u, base + 2128u - pool);
        co_await g.invoke(0x00223500u, 0x0025FEF0u, base + 2048u, 0xFFFFFFFFu);
        static constexpr std::uint32_t rest[][2] = {
            {1968u, 0x0025FEFCu}, {1888u, 0x0025FF08u}, {1808u, 0x0025FF14u}, {1728u, 0x0025FF20u}, {1648u, 0x0025FF2Cu}};
        for (const auto &r : rest) {
            g.cycles(3);
            co_await g.invoke(0x00223500u, r[1], base + r[0], 0xFFFFFFFFu);
        }
        g.cycles(6);
        co_await g.invoke(0x00102030u, 0x0025FF44u, base + 688u, 0x00223500u, 80u, 12u);
        g.cycles(3);
        co_await g.invoke(0x0014D560u, 0x0025FF50u, base + 612u, 0ull);
        g.cycles(3);
        co_await g.invoke(0x00260470u, 0x0025FF5Cu, self, 0ull);
        g.cycles(2);
        if (flag != 0u) {
            li(c, v0, base + 2136u);
            g.cycles(3);
            if (c.r[v0].d[0] != 0u) {
                g.write32(base + 2164u, K - 22496u);
                li(c, a0, K - 22428u);
                g.write32(g.read32(base + 2136u), K - 22428u);
                const std::uint32_t node = g.read32(base + 2136u);
                li(c, v1, node);
                li(c, v0, base + 2168u - node);
                g.write32(node + 4u, base + 2168u - node);
                g.write32(base + 2156u, 0u);
                g.write32(base + 2160u, 0u);
                g.cycles(13);
            }
        }
        c.r[v0].sd[0] = static_cast<std::int16_t>(flag & 0xFFFFu);
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            co_await g.invoke(0x00100400u, 0x0025FFBCu, self);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_002B6820: deja 0, 0, 10.0 y 1.0 en sp + 64..76 y convierte a float las medias palabras +52 y +54 del objeto de a0 + 72.
// Reserva 384 bytes con operator_new_00100590 y, si no es 0, llama a sprite_construct_0014C240 con el bloque y 1; lo guarda
// en a0 + 68 (s). Llama al metodo +20 de la tabla de s + 8 con s, escribe a0 + 72 en s + 160, llama a
// sprite_set_position_0014C5C0(s, sp + 64) y a FUN_0015F010(s + 192, f12 = 0). Escribe en s + 164/+168 y +180/+184 los dos
// valores y 0 en +172 y +176, y llama a los metodos +40 y +36 de la tabla de s + 8 con s.
Task build_sprite_2b6820(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = static_cast<std::uint32_t>(g.arg(0));
    const std::uint32_t frame = c.r[sp].w[0];
    li(c, v1, 0x41200000u);
    g.write32(frame + 64u, 0u);
    g.write32(frame + 68u, 0u);
    g.write32(frame + 72u, 0x41200000u);
    g.write32(frame + 76u, 0x3F800000u);
    li(c, a0, g.read32(base + 72u));
    g.cycles(17);
    const std::uint32_t width = half_to_float(c, g.read16(c.r[a0].w[0] + 52u));
    g.cycles(3);
    const std::uint32_t height = half_to_float(c, g.read16(c.r[a0].w[0] + 54u));
    g.cycles(2);
    co_await g.invoke(0x00100590u, 0x002B68C8u, 384u);
    const std::uint64_t block = c.r[v0].d[0];
    g.cycles(2);
    if (block != 0u) {
        g.cycles(3);
        co_await g.invoke(0x0014C240u, 0x002B68DCu, block, 1u);
    }
    g.write32(base + 68u, static_cast<std::uint32_t>(block));
    std::uint32_t sprite = g.read32(base + 68u);
    g.cycles(6);
    co_await g.invoke(g.read32(g.read32(sprite + 8u) + 20u), 0x002B68F4u, sprite);
    li(c, v1, g.read32(base + 72u));
    li(c, v0, g.read32(base + 68u));
    g.write32(c.r[v0].w[0] + 160u, c.r[v1].w[0]);
    g.cycles(6);
    co_await g.invoke(0x0014C5C0u, 0x002B690Cu, g.read32(base + 68u), frame + 64u);
    li(c, v0, g.read32(base + 68u));
    c.f[12] = 0u;
    g.cycles(4);
    co_await g.invoke(0x0015F010u, 0x002B691Cu, c.r[v0].w[0] + 192u);
    const std::uint32_t values[6] = {width, height, 0u, 0u, width, height};
    for (std::uint32_t i = 0; i < 6u; ++i) {
        li(c, v0, g.read32(base + 68u));
        g.write32(c.r[v0].w[0] + 164u + 4u * i, values[i]);
    }
    sprite = g.read32(base + 68u);
    g.cycles(17);
    co_await g.invoke(g.read32(g.read32(sprite + 8u) + 40u), 0x002B6960u, sprite);
    sprite = g.read32(base + 68u);
    g.cycles(5);
    co_await g.invoke(g.read32(g.read32(sprite + 8u) + 36u), 0x002B6974u, sprite);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// Copia los 16 bytes alineados de `address & ~15` a los 128 bits de v0 (lq) y al reves (sq).
static void quad_to_v0(Guest &g, std::uint32_t address) {
    Cpu &c = *g.c;
    const std::uint32_t from = address & ~15u;
    c.r[v0].d[0] = g.read32(from) | (static_cast<std::uint64_t>(g.read32(from + 4u)) << 32);
    c.r[v0].d[1] = g.read32(from + 8u) | (static_cast<std::uint64_t>(g.read32(from + 12u)) << 32);
}

static void v0_to_quad(Guest &g, std::uint32_t address) {
    Cpu &c = *g.c;
    const std::uint32_t to = address & ~15u;
    for (std::uint32_t i = 0; i < 2u; ++i) {
        g.write32(to + 8u * i, static_cast<std::uint32_t>(c.r[v0].d[i]));
        g.write32(to + 8u * i + 4u, static_cast<std::uint32_t>(c.r[v0].d[i] >> 32));
    }
}

// FUN_0035C0A0: reserva 384 bytes con operator_new_00100590 y, si no es 0, llama a sprite_construct_0014C240 con el bloque y
// 1; lo guarda en *a0 y llama a FUN_0035D4D0(*a0, a3, a1). Reserva 848 bytes y, si no es 0, llama a
// text_window_construct_00140A90 con el bloque y 1; lo guarda en a0 + 4 (w). Con 512.0 y 64.0 en sp + 104/108, 0 en sp + 96/100
// y 0, 0, 0, 1.0 en sp + 112..124, llama a FUN_00142660(w, sp + 112, sp + 96, a2, 0) y a FUN_00143900(w + 16, 5). Llama al
// metodo +172 de la tabla de w + 768 con w y a1 + 672 (0 si a1 es 0), a FUN_0015F010(*a0 + 192, f12 = 0), al metodo +36 de la
// tabla de *a0 + 8 con *a0, a FUN_0015F010(w + 208, f12 = 0) y al metodo +36 de la tabla de w + 24 con w + 16.
Task build_sprite_window_35c0a0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t out = static_cast<std::uint32_t>(g.arg(0));
    std::uint64_t owner = c.r[a1].d[0];
    const std::uint64_t place = c.r[a2].d[0];
    const std::uint64_t source = c.r[a3].d[0];
    const std::uint32_t frame = c.r[sp].w[0];
    g.cycles(13);
    co_await g.invoke(0x00100590u, 0x0035C0D4u, 384u);
    const std::uint64_t sprite = c.r[v0].d[0];
    g.cycles(2);
    if (sprite != 0u) {
        g.cycles(3);
        co_await g.invoke(0x0014C240u, 0x0035C0E8u, sprite, 1u);
    }
    g.write32(out, static_cast<std::uint32_t>(sprite));
    g.cycles(5);
    co_await g.invoke(0x0035D4D0u, 0x0035C0FCu, g.read32(out), source, owner);
    li(c, v0, 0x3F800000u);
    g.write32(frame + 140u, 0x3F800000u);
    g.write32(frame + 128u, 0u);
    g.write32(frame + 132u, 0u);
    g.cycles(7);
    g.write32(frame + 136u, 0u);
    co_await g.invoke(0x00100590u, 0x0035C118u, 848u);
    const std::uint64_t window = c.r[v0].d[0];
    g.cycles(2);
    if (window != 0u) {
        g.cycles(3);
        co_await g.invoke(0x00140A90u, 0x0035C12Cu, window, 1u);
    }
    g.write32(out + 4u, static_cast<std::uint32_t>(window));
    g.write32(frame + 104u, 0x44000000u);
    g.write32(frame + 112u, 0u);
    g.write32(frame + 108u, 0x42800000u);
    g.write32(frame + 116u, 0u);
    g.write32(frame + 124u, 0x3F800000u);
    quad_to_v0(g, frame + 128u);
    g.write32(frame + 120u, 0u);
    g.write32(frame + 96u, 0u);
    g.write32(frame + 100u, 0u);
    v0_to_quad(g, frame + 112u);
    g.cycles(20);
    co_await g.invoke(0x00142660u, 0x0035C17Cu, g.read32(out + 4u), frame + 112u, frame + 96u, place, 0ull);
    li(c, v0, g.read32(out + 4u));
    g.cycles(4);
    co_await g.invoke(0x00143900u, 0x0035C18Cu, c.r[v0].w[0] + 16u, 5u);
    g.cycles(2);
    if (owner != 0u) {
        owner = word(static_cast<std::uint32_t>(owner) + 672u);
        g.cycles(1);
    }
    std::uint32_t target = g.read32(out + 4u);
    g.cycles(5);
    co_await g.invoke(g.read32(g.read32(target + 768u) + 172u), 0x0035C1ACu, target, owner);
    li(c, v0, g.read32(out));
    c.f[12] = 0u;
    g.cycles(4);
    co_await g.invoke(0x0015F010u, 0x0035C1BCu, c.r[v0].w[0] + 192u);
    target = g.read32(out);
    g.cycles(5);
    co_await g.invoke(g.read32(g.read32(target + 8u) + 36u), 0x0035C1D0u, target);
    li(c, v0, g.read32(out + 4u));
    c.f[12] = 0u;
    g.cycles(4);
    co_await g.invoke(0x0015F010u, 0x0035C1E0u, c.r[v0].w[0] + 208u);
    li(c, v0, g.read32(out + 4u));
    g.cycles(5);
    co_await g.invoke(g.read32(g.read32(c.r[v0].w[0] + 24u) + 36u), 0x0035C1F4u, c.r[v0].w[0] + 16u);
    g.cycles(8);
    co_return c.r[v0].d[0];
}

// FUN_003677D0: si a0 + 88 (p) no es 0: escribe 0x004C0000 - 11504 en p + 388, llama al metodo +24 de la tabla de p + 72 con
// p + 64, pone el byte p + 384 a 0, llama a FUN_0014AC40(p + 64, -1) y libera p con operator_delete_00100400. Pone +88 a 0.
// Para +92 y +96 (metodo +44 de la tabla de +56), +76 (metodo +8 de la tabla de +12) y +108 (metodo +8 de la tabla de +368),
// si no es 0 llama al metodo con a1 = 1, y pone el campo a 0. Llama a destroy_new_array_00101F90 con +84 y FUN_00223500, con
// +72 y sprite_destruct_0014C0B0 y con +80 y texture_destruct_0014D560, poniendo cada uno a 0. Para +100 (tabla +8) y +104
// (tabla +68), si no es 0 llama al metodo +8 con a1 = 1, y pone el campo a 0.
Task release_parts_3677d0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = static_cast<std::uint32_t>(g.arg(0));
    const std::uint64_t holder = word(g.read32(base + 88u));
    const std::uint32_t holder_base = static_cast<std::uint32_t>(holder);
    g.cycles(7);
    if (holder != 0u) {
        li(c, v0, 0x004C0000u - 11504u);
        g.write32(holder_base + 388u, 0x004C0000u - 11504u);
        g.cycles(7);
        co_await g.invoke(g.read32(g.read32(holder_base + 72u) + 24u), 0x00367808u, holder_base + 64u);
        g.cycles(4);
        g.write8(holder_base + 384u, 0u);
        co_await g.invoke(0x0014AC40u, 0x00367818u, holder_base + 64u, 0xFFFFFFFFu);
        g.cycles(2);
        co_await g.invoke(0x00100400u, 0x00367820u, holder);
    }
    g.write32(base + 88u, 0u);
    struct Slot {
        std::uint32_t field;
        std::uint32_t table;
        std::uint32_t method;
        std::uint32_t back;
    };
    static constexpr Slot first[] = {
        {92u, 56u, 44u, 0x00367840u}, {96u, 56u, 44u, 0x00367860u}, {76u, 12u, 8u, 0x00367880u}, {108u, 368u, 8u, 0x003678A0u}};
    static constexpr Slot last[] = {{100u, 8u, 8u, 0x003678FCu}, {104u, 68u, 8u, 0x0036791Cu}};
    for (const Slot &s : first) {
        const std::uint32_t part = g.read32(base + s.field);
        li(c, a0, part);
        g.cycles(4);
        if (part != 0u) {
            g.cycles(4);
            co_await g.invoke(g.read32(g.read32(part + s.table) + s.method), s.back, part, 1u);
        }
        g.write32(base + s.field, 0u);
    }
    static constexpr std::uint32_t arrays[][3] = {
        {84u, 0x00223500u, 0x003678B4u}, {72u, 0x0014C0B0u, 0x003678C8u}, {80u, 0x0014D560u, 0x003678DCu}};
    for (const auto &a : arrays) {
        g.cycles(5);
        co_await g.invoke(0x00101F90u, a[2], g.read32(base + a[0]), a[1]);
        g.write32(base + a[0], 0u);
    }
    for (const Slot &s : last) {
        const std::uint32_t part = g.read32(base + s.field);
        li(c, a0, part);
        g.cycles(4);
        if (part != 0u) {
            g.cycles(4);
            co_await g.invoke(g.read32(g.read32(part + s.table) + s.method), s.back, part, 1u);
        }
        g.write32(base + s.field, 0u);
    }
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_00380FB0: lee la media palabra *a0 (estado). Si es 1 llama a FUN_00381780, escribe 2 en a0 + 72, pone a 0 las medias
// palabras *a0 y a0 + 60, llama a FUN_0015F010(*(a0 + 140) + 192, f12 = 0) y al metodo +36 de la tabla de *(a0 + 140) + 8.
// Si es 0: con g = *(gp - 28596), si FUN_003ADBA0(*(g + 60), -1) devuelve 0, toma r = FUN_003ADB20(*(g + 60), media palabra
// a0 + 96), get_game_001363C0 y o = FUN_0025CB70(*resultado, 0); con 250.0, 0, 1000.0, 1.0 en sp + 80..92 y 240.0, 426.0 en
// sp + 104/108 reserva 80 bytes con operator_new_00100590 y, si no es 0, llama a FUN_003BF7F0 con el bloque; lo guarda en
// a0 + 76 (b) y llama a FUN_003BF460(b, o, r, *(g + 64), sp + 80, sp + 104, 0). Si FUN_0025A180(*(b + 60) + 812) no es 0
// llama a FUN_0025C270 con ese valor; suma 1 al estado y pone a 0 la media palabra a0 + 60.
Task state_step_380fb0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = static_cast<std::uint32_t>(g.arg(0));
    const std::uint32_t frame = c.r[sp].w[0];
    const std::uint32_t state = g.read16(base);
    li(c, v1, 1u);
    li(c, a1, state);
    g.cycles(10);
    if (state != 1u) {
        g.cycles(2);
        if (state != 0u) {
            g.cycles(8);
            co_return c.r[v0].d[0];
        }
        li(c, v0, g.read32(c.r[gp].w[0] - 28596u));
        g.cycles(4);
        co_await g.invoke(0x003ADBA0u, 0x00380FF8u, g.read32(c.r[v0].w[0] + 60u), 0xFFFFFFFFu);
        g.cycles(2);
        if (c.r[v0].d[0] == 0u) {
            li(c, v0, g.read32(c.r[gp].w[0] - 28596u));
            g.cycles(4);
            co_await g.invoke(0x003ADB20u, 0x00381010u, g.read32(c.r[v0].w[0] + 60u), g.read16(base + 96u));
            g.cycles(2);
            const std::uint64_t entry = c.r[v0].d[0];
            co_await g.invoke(0x001363C0u, 0x00381018u);
            g.cycles(3);
            co_await g.invoke(0x0025CB70u, 0x00381024u, g.read32(c.r[v0].w[0]), 0ull);
            const std::uint64_t object = c.r[v0].d[0];
            g.write32(frame + 88u, 0x447A0000u);
            g.write32(frame + 80u, 0x437A0000u);
            g.write32(frame + 104u, 0x43700000u);
            g.write32(frame + 92u, 0x3F800000u);
            g.write32(frame + 84u, 0u);
            g.write32(frame + 108u, 0x43D50000u);
            li(c, v1, 0x43700000u);
            li(c, v0, 0x43D50000u);
            g.cycles(14);
            co_await g.invoke(0x00100590u, 0x0038105Cu, 80u);
            const std::uint64_t block = c.r[v0].d[0];
            g.cycles(2);
            if (block != 0u) {
                g.cycles(2);
                co_await g.invoke(0x003BF7F0u, 0x0038106Cu, block);
            }
            g.write32(base + 76u, static_cast<std::uint32_t>(block));
            li(c, v0, g.read32(c.r[gp].w[0] - 28596u));
            g.cycles(10);
            co_await g.invoke(0x003BF460u, 0x00381094u, g.read32(base + 76u), object, entry, g.read32(c.r[v0].w[0] + 64u),
                              frame + 80u, frame + 104u, 0ull);
            li(c, v0, g.read32(g.read32(base + 76u) + 60u));
            g.cycles(4);
            co_await g.invoke(0x0025A180u, 0x003810A4u, c.r[v0].w[0] + 812u);
            c.r[a0].d[0] = c.r[v0].d[0];
            g.cycles(3);
            if (c.r[a0].d[0] != 0u) {
                g.cycles(2);
                co_await g.invoke(0x0025C270u, 0x003810B8u, c.r[a0].d[0]);
            }
            li(c, v1, g.read16(base) + 1u);
            g.write16(base, c.r[v1].w[0]);
            g.cycles(5);
            g.write16(base + 60u, 0u);
        }
    } else {
        g.cycles(2);
        co_await g.invoke(0x00381780u, 0x003810D4u);
        li(c, v0, 2u);
        g.write32(base + 72u, 2u);
        c.f[12] = 0u;
        g.write16(base, 0u);
        g.write16(base + 60u, 0u);
        li(c, v0, g.read32(base + 140u));
        g.cycles(8);
        co_await g.invoke(0x0015F010u, 0x003810F4u, c.r[v0].w[0] + 192u);
        const std::uint32_t sprite = g.read32(base + 140u);
        g.cycles(5);
        co_await g.invoke(g.read32(g.read32(sprite + 8u) + 36u), 0x00381108u, sprite);
    }
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_003379C0: si la palabra a0 + 40 es 1, con k = *(gp - 28968) (combate) copia a0 + 16 en x de objetivo y ojo de su
// camara_pelea, pone y del ojo = y del objetivo + a0 + 20 - a0 + 52 y z del ojo = (z del objetivo + a0 + 24) + 1.5 * a0 + 52.
// Si es 2 llama a FUN_00337880(a0). Si el byte a0 + 48 no es 0 y a0 + 52 < 120.0: v = a0 + 56 + 0.0011 * *(0x00511710) se guarda
// en a0 + 56 y a0 + 52 += 1.0045 * v * v. Despues a0 + 32 += pi * (a0 + 36 * *(0x00511710)) / 180.0 y, si no queda menor
// que pi * *(gp - 30228) / 180.0, se le resta ese valor.
Task fight_camera_step_3379c0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    li(c, v1, 1u);
    li(c, a0, g.read32(base + 40u));
    g.cycles(8);
    if (c.r[a0].d[0] == 1u) {
        li(c, a0, g.read32(c.r[gp].w[0] - 28968u));
        const std::uint32_t target = c.r[a0].w[0] + combate::camara_pelea + camara_pelea::objetivo;
        const std::uint32_t eye = c.r[a0].w[0] + combate::camara_pelea + camara_pelea::ojo;
        const std::uint32_t x = g.read32(base + 16u);
        li(c, v1, 0x3FC00000u);
        c.f[0] = 0u;
        g.write32(target, x);
        g.write32(eye, x);
        std::uint32_t sum = fp::ee::add(c.fcr31, g.read32(target + 4u), g.read32(base + 20u));
        g.write32(eye + 4u, fp::ee::sub(c.fcr31, sum, g.read32(base + 52u)));
        sum = fp::ee::add(c.fcr31, g.read32(target + 8u), g.read32(base + 24u));
        c.facc = fp::ee::add(c.fcr31, c.f[0], sum);
        c.f[0] = fp::ee::madd(c.fcr31, c.facc, 0x3FC00000u, g.read32(base + 52u));
        g.cycles(21);
        g.write32(eye + 8u, c.f[0]);
        co_await g.loop(0x003379E0u);
    }
    li(c, a0, g.read32(base + 40u));
    li(c, v1, 2u);
    g.cycles(4);
    if (c.r[a0].d[0] == 2u) {
        g.cycles(2);
        co_await g.invoke(0x00337880u, 0x00337B14u, self);
        g.cycles(2);
        li(c, v1, g.read8(base + 48u));
        co_await g.loop(0x003379F4u);
    } else {
        li(c, v1, g.read8(base + 48u));
        g.cycles(1);
    }
    g.cycles(2);
    if (c.r[v1].d[0] != 0u) {
        const std::uint32_t pos = g.read32(base + 52u);
        li(c, v1, 0x42F00000u);
        c.f[0] = 0x42F00000u;
        fpu_compare(c, fp::key(pos) < fp::key(c.f[0]));
        g.cycles(7);
        if (c.fcr31 & kFpuCondition) {
            li(c, v1, 0x00510000u);
            li(c, a1, 0x3A902DE0u);
            li(c, a0, 0x3F809375u);
            c.f[0] = 0x3F809375u;
            c.facc = fp::ee::add(c.fcr31, 0u, g.read32(base + 56u));
            const std::uint32_t speed = fp::ee::madd(c.fcr31, c.facc, 0x3A902DE0u, g.read32(0x00511710u));
            const std::uint32_t step = fp::ee::mul(c.fcr31, c.f[0], speed);
            g.write32(base + 56u, speed);
            c.f[0] = g.read32(base + 52u);
            c.facc = fp::ee::add(c.fcr31, 0u, c.f[0]);
            c.f[0] = fp::ee::madd(c.fcr31, c.facc, step, speed);
            g.write32(base + 52u, c.f[0]);
            g.cycles(19);
        }
    }
    li(c, a0, 0x43340000u);
    li(c, a1, 0x40490FDBu);
    li(c, v1, 0x00510000u);
    std::uint32_t angle = fp::ee::mul(c.fcr31, g.read32(base + 36u), g.read32(0x00511710u));
    angle = fp::ee::mul(c.fcr31, 0x40490FDBu, angle);
    const std::uint32_t full = fp::ee::mul(c.fcr31, 0x40490FDBu, g.read32(c.r[gp].w[0] - 30228u));
    angle = fp::ee::div(c.fcr31, angle, 0x43340000u);
    c.f[0] = fp::ee::add(c.fcr31, g.read32(base + 32u), angle);
    const std::uint32_t limit = fp::ee::div(c.fcr31, full, 0x43340000u);
    fpu_compare(c, fp::key(c.f[0]) < fp::key(limit));
    g.cycles(19);
    g.write32(base + 32u, c.f[0]);
    if (!(c.fcr31 & kFpuCondition)) {
        c.f[0] = fp::ee::sub(c.fcr31, c.f[0], limit);
        g.cycles(3);
        g.write32(base + 32u, c.f[0]);
        co_await g.loop(0x00337AB0u);
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_003C2F30: si a0 no es 0, escribe las tablas 0x004D0000 + 4384/+4392/+4404/+4464 en +56/+20/+36/+72, llama al metodo
// +8 de la tabla de +8 de la palabra +188 y al metodo +8 de la tabla de +60 de la palabra +192 (cada uno con a1 = 1 si no es 0,
// y pone el campo a 0) y pone la media palabra +196 a 0. Despues, con las tablas 0x004D0000 - 26112/-26104/-26092/-26032 llama
// a FUN_00257DF0(a0), con -25808/-25800/-25788/-25728 a FUN_00259C30(a0) y con -25616/-25608/-25596/-25536 a FUN_0025AAB0(a0)
// y FUN_0025ACE0(a0, 0). Si la media palabra baja de a1 (con signo) es > 0, llama a operator_delete_00100400 con a0. Devuelve a0.
Task destruct_3c2f30(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    const std::uint64_t flag = c.r[a1].d[0];
    const auto tables = [&](std::uint32_t t56, std::uint32_t t20, std::uint32_t t36, std::uint32_t t72) {
        li(c, v1, 0x004D0000u + t36);
        li(c, v0, 0x004D0000u + t72);
        g.write32(base + 56u, 0x004D0000u + t56);
        g.write32(base + 20u, 0x004D0000u + t20);
        g.write32(base + 36u, 0x004D0000u + t36);
    };
    g.cycles(7);
    if (self != 0u) {
        tables(4384u, 4392u, 4404u, 4464u);
        g.write32(base + 72u, 0x004D0000u + 4464u);
        struct Slot {
            std::uint32_t field;
            std::uint32_t table;
            std::uint32_t cycles;
            std::uint32_t back;
        };
        static constexpr Slot slots[] = {{188u, 8u, 15u, 0x003C2F98u}, {192u, 60u, 4u, 0x003C2FB8u}};
        for (const Slot &s : slots) {
            const std::uint32_t part = g.read32(base + s.field);
            li(c, a0, part);
            g.cycles(s.cycles);
            if (part != 0u) {
                g.cycles(4);
                co_await g.invoke(g.read32(g.read32(part + s.table) + 8u), s.back, part, 1u);
            }
            g.write32(base + s.field, 0u);
        }
        g.cycles(3);
        g.write16(base + 196u, 0u);
        tables(0u - 26112u, 0u - 26104u, 0u - 26092u, 0u - 26032u);
        g.cycles(14);
        g.write32(base + 72u, 0x004D0000u - 26032u);
        co_await g.invoke(0x00257DF0u, 0x003C2FFCu, self);
        g.cycles(2);
        tables(0u - 25808u, 0u - 25800u, 0u - 25788u, 0u - 25728u);
        g.cycles(14);
        g.write32(base + 72u, 0x004D0000u - 25728u);
        co_await g.invoke(0x00259C30u, 0x003C303Cu, self);
        g.cycles(2);
        tables(0u - 25616u, 0u - 25608u, 0u - 25596u, 0u - 25536u);
        g.cycles(14);
        g.write32(base + 72u, 0x004D0000u - 25536u);
        co_await g.invoke(0x0025AAB0u, 0x003C307Cu, self);
        g.cycles(3);
        co_await g.invoke(0x0025ACE0u, 0x003C3088u, self, 0ull);
        c.r[v0].sd[0] = static_cast<std::int16_t>(flag & 0xFFFFu);
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            co_await g.invoke(0x00100400u, 0x003C30A0u, self);
        }
    }
    g.cycles(6);
    co_return self;
}

// FUN_003BD800: lee la media palabra *a0 (estado). Si es 0: pone a 0 a0 + 72, copia a0 + 80 en sp + 60 y, si la palabra a0 + 68
// (n) no es negativa, llama a FUN_001CF3B0(*(*(get_game_001363C0() + 20) + 4) + 40 * n, sp + 60); suma 1 al estado y pone a 0
// la media palabra a0 + 60. Si es 1: con n = a0 + 68, termina si n >= 0 y el byte bajo de FUN_001CF330(entrada n) no es 0;
// despues termina si n >= 0 y el byte bajo de stream_voice_release_if_finished_001CF210(entrada n) es 0, y si no escribe -1 en
// a0 + 68, 0 en a0 + 64 y pone a 0 el estado y la media palabra a0 + 60. Antes de cada consulta llama dos veces a
// get_game_001363C0.
Task stream_step_3bd800(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = static_cast<std::uint32_t>(g.arg(0));
    const std::uint32_t frame = c.r[sp].w[0];
    const std::uint32_t state = g.read16(base);
    li(c, v1, 1u);
    li(c, a0, state);
    g.cycles(9);
    if (state != 1u) {
        g.cycles(2);
        if (state != 0u) {
            g.cycles(2);
        } else {
            g.write32(base + 72u, 0u);
            c.f[0] = g.read32(base + 80u);
            g.write32(frame + 60u, c.f[0]);
            g.cycles(5);
            const std::int32_t index = static_cast<std::int32_t>(g.read32(base + 68u));
            co_await g.invoke(0x001363C0u, 0x003BD848u);
            g.cycles(2);
            co_await g.invoke(0x001363C0u, 0x003BD850u);
            g.cycles(2);
            li(c, v1, g.read32(c.r[v0].w[0] + juego::reproductor_flujos));
            if (index >= 0) {
                li(c, v0, g.read32(c.r[v1].w[0] + 4u));
                li(c, v1, static_cast<std::uint32_t>(index) * 40u);
                g.cycles(7);
                co_await g.invoke(0x001CF3B0u, 0x003BD93Cu, c.r[v0].w[0] + c.r[v1].w[0], frame + 60u);
                g.cycles(2);
                li(c, v1, g.read16(base));
                co_await g.loop(0x003BD85Cu);
            } else {
                li(c, v1, g.read16(base));
                g.cycles(1);
            }
            li(c, v1, c.r[v1].w[0] + 1u);
            g.write16(base, c.r[v1].w[0]);
            g.cycles(4);
            g.write16(base + 60u, 0u);
        }
    } else {
        struct Query {
            std::uint32_t target;
            std::uint32_t back_first;
            std::uint32_t back_second;
            std::uint32_t back_query;
            std::uint32_t missing;
            bool stop_if_set;
        };
        static constexpr Query queries[] = {{0x001CF330u, 0x003BD874u, 0x003BD87Cu, 0x003BD8A0u, 0u, true},
                                            {0x001CF210u, 0x003BD8C0u, 0x003BD8C8u, 0x003BD8ECu, 1u, false}};
        for (const Query &q : queries) {
            g.cycles(2);
            co_await g.invoke(0x001363C0u, q.back_first);
            g.cycles(2);
            co_await g.invoke(0x001363C0u, q.back_second);
            li(c, a0, g.read32(base + 68u));
            g.cycles(3);
            li(c, v1, g.read32(c.r[v0].w[0] + juego::reproductor_flujos));
            if (c.r[a0].sd[0] >= 0) {
                li(c, v0, g.read32(c.r[v1].w[0] + 4u));
                li(c, v1, c.r[a0].w[0] * 40u);
                g.cycles(6);
                co_await g.invoke(q.target, q.back_query, c.r[v0].w[0] + c.r[v1].w[0]);
                g.cycles(2);
                c.r[v1].d[0] = c.r[v0].d[0];
            } else {
                li(c, v1, q.missing);
                g.cycles(1);
            }
            c.r[v1].d[0] &= 255u;
            g.cycles(3);
            if ((c.r[v1].d[0] != 0u) == q.stop_if_set) {
                g.cycles(5);
                co_return c.r[v0].d[0];
            }
        }
        li(c, v1, 0xFFFFFFFFu);
        g.write32(base + 68u, 0xFFFFFFFFu);
        g.write32(base + 64u, 0u);
        g.write16(base, 0u);
        g.write16(base + 60u, 0u);
        g.cycles(5);
    }
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_0036CA50: llama a FUN_0036E470(a0, t0) y crea con operator_new_00100590(528) + FUN_00140430(p, 1) una pieza que
// guarda en a0 + 20; en el marco deja el rectangulo {0, 0, 256.0, 48.0} y el cuarteto {0, 0, *(*(a0 + 8) + 56), 1.0} y llama a
// FUN_001448D0(pieza, cuarteto, rectangulo, 0), al metodo +44 de la tabla de +8 de la pieza y pone su byte +488 a 1. Si a3 es
// 1, repite lo mismo con otra pieza guardada en a0 + 24. Al final escribe a3 en a0 + 36, a1 en a0 + 28 y a2 en a0 + 32.
Task build_windows_36ca50(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t first = g.arg(1);
    const std::uint64_t second = g.arg(2);
    const std::uint64_t count = g.arg(3);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    const std::uint32_t frame = c.r[sp].w[0];
    const auto finish = [&] {
        g.write32(base + 36u, static_cast<std::uint32_t>(count));
        g.write32(base + 28u, static_cast<std::uint32_t>(first));
        g.cycles(4);
        g.write32(base + 32u, static_cast<std::uint32_t>(second));
        g.cycles(8);
    };
    struct Part {
        std::uint32_t field;
        std::uint32_t back_new;
        std::uint32_t back_init;
        std::uint32_t back_build;
        std::uint32_t back_method;
        std::uint32_t cycles;
        std::uint32_t quad;
        std::uint32_t rect;
    };
    static constexpr Part parts[] = {{20u, 0x0036CA8Cu, 0x0036CAA0u, 0x0036CB04u, 0x0036CB18u, 25u, 144u, 128u},
                                     {24u, 0x0036CB40u, 0x0036CB54u, 0x0036CBA0u, 0x0036CBB4u, 19u, 112u, 96u}};
    g.cycles(13);
    co_await g.invoke(0x0036E470u, 0x0036CA84u, self, c.r[t0].d[0]);
    for (const Part &p : parts) {
        g.cycles(2);
        co_await g.invoke(0x00100590u, p.back_new, 528u);
        g.cycles(2);
        const std::uint64_t piece = c.r[v0].d[0];
        if (piece != 0u) {
            g.cycles(3);
            co_await g.invoke(0x00140430u, p.back_init, piece, 1u);
        }
        g.write32(base + p.field, static_cast<std::uint32_t>(piece));
        if (p.field == 20u) {
            li(c, t0, g.read32(base + 8u));
            g.write32(frame + 160u, 0u);
            g.write32(frame + 164u, 0u);
            g.write32(frame + 172u, 0x3F800000u);
            c.f[0] = g.read32(c.r[t0].w[0] + 56u);
            g.write32(frame + 168u, c.f[0]);
            li(c, v1, 0x43800000u);
        }
        g.write32(frame + p.rect + 8u, 0x43800000u);
        g.write32(frame + p.rect + 12u, 0x42400000u);
        g.write32(frame + p.rect, 0u);
        g.write32(frame + p.rect + 4u, 0u);
        quad_to_v0(g, frame + 160u);
        v0_to_quad(g, frame + p.quad);
        li(c, a0, g.read32(base + p.field));
        g.cycles(p.cycles);
        co_await g.invoke(0x001448D0u, p.back_build, c.r[a0].w[0], frame + p.quad, frame + p.rect, 0ull);
        const std::uint32_t part = g.read32(base + p.field);
        g.cycles(5);
        co_await g.invoke(g.read32(g.read32(part + 8u) + 44u), p.back_method, part);
        li(c, v1, g.read32(base + p.field));
        li(c, a0, 1u);
        g.cycles(4);
        g.write8(c.r[v1].w[0] + 488u, 1u);
        if (p.field == 20u) {
            if (count != 1u) {
                finish();
                co_return c.r[v0].d[0];
            }
        } else {
            co_await g.loop(0x0036CB28u);
        }
    }
    finish();
    co_return c.r[v0].d[0];
}

// FUN_003BCAA0: segun la media palabra *a0 (estado). 3: llama a FUN_003BC8F0(a0). 2: si la palabra a0 + 68 es 0 llama a
// FUN_003BCC10(a0); si no pasa al estado 3. 1: si la media palabra a0 + 60 es 1, pone a 0 a0 + 88/+92/+96, escribe 420.0 y
// 300.0 en +32/+36 de la palabra a0 + 84 (p), llama al metodo +36 de la tabla de +8 de p y pasa al estado 2; si es 0, llama a
// FUN_003BD1E0(a0) y al metodo +112 de la tabla de p con a1 = *(get_game_001363C0() + 8) + 672 (o 0) y suma 1 a a0 + 60.
// 0: si a0 + 60 es 0 y la palabra a0 + 68 es 2 la pone a 0; si es 1 la pone a 0 y pasa al estado 1.
Task state_step_3bcaa0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    const std::uint32_t state = g.read16(base);
    li(c, a1, 3u);
    li(c, v1, state);
    g.cycles(7);
    const auto finish = [&] { g.cycles(5); };
    if (state == 3u) {
        g.cycles(2);
        co_await g.invoke(0x003BC8F0u, 0x003BCBDCu, self);
        finish();
        co_return c.r[v0].d[0];
    }
    li(c, a2, 2u);
    g.cycles(3);
    if (state == 2u) {
        li(c, v1, g.read32(base + 68u));
        g.cycles(3);
        if (c.r[v1].w[0] == 0u) {
            g.cycles(2);
            co_await g.invoke(0x003BCC10u, 0x003BCBF4u, self);
            g.cycles(2);
            co_await g.loop(0x003BCBDCu);
        } else {
            g.write16(base, 3u);
            g.cycles(3);
            g.write16(base + 60u, 0u);
        }
        finish();
        co_return c.r[v0].d[0];
    }
    li(c, a1, 1u);
    g.cycles(3);
    if (state == 1u) {
        li(c, v1, g.read16(base + 60u));
        g.cycles(3);
        if (c.r[v1].w[0] == 1u) {
            g.write32(base + 88u, 0u);
            g.write32(base + 92u, 0u);
            g.write32(base + 96u, 0u);
            const std::uint32_t part = g.read32(base + 84u);
            li(c, v1, 0x43D20000u);
            li(c, v0, 0x43960000u);
            g.write32(part + 32u, 0x43D20000u);
            g.write32(part + 36u, 0x43960000u);
            g.cycles(12);
            co_await g.invoke(g.read32(g.read32(part + 8u) + 36u), 0x003BCBACu, part);
            li(c, v1, 2u);
            g.write16(base, 2u);
            g.cycles(4);
            g.write16(base + 60u, 0u);
        } else {
            g.cycles(2);
            if (c.r[v1].w[0] != 0u) {
                g.cycles(2);
            } else {
                g.cycles(2);
                co_await g.invoke(0x003BD1E0u, 0x003BCB40u, self);
                g.cycles(2);
                co_await g.invoke(0x001363C0u, 0x003BCB48u);
                std::uint32_t owner = g.read32(c.r[v0].w[0] + 8u);
                g.cycles(3);
                if (owner != 0u) {
                    owner += 672u;
                    g.cycles(1);
                }
                const std::uint32_t part = g.read32(base + 84u);
                g.cycles(5);
                co_await g.invoke(g.read32(g.read32(part + 8u) + 112u), 0x003BCB6Cu, part, owner);
                li(c, v1, g.read16(base + 60u) + 1u);
                g.cycles(4);
                g.write16(base + 60u, c.r[v1].w[0]);
            }
        }
        finish();
        co_return c.r[v0].d[0];
    }
    g.cycles(2);
    if (state != 0u) {
        g.cycles(2);
    } else {
        li(c, v1, g.read16(base + 60u));
        g.cycles(3);
        if (c.r[v1].w[0] != 0u) {
            g.cycles(2);
        } else {
            li(c, v1, g.read32(base + 68u));
            g.cycles(3);
            if (c.r[v1].w[0] == 2u) {
                g.cycles(2);
                g.write32(base + 68u, 0u);
                co_await g.loop(0x003BCBDCu);
                finish();
                co_return c.r[v0].d[0];
            }
            g.cycles(2);
            if (c.r[v1].w[0] != 1u) {
                g.cycles(1);
                g.cycles(3);
                co_return c.r[v0].d[0];
            }
            g.write32(base + 68u, 0u);
            g.write16(base, 1u);
            g.cycles(4);
            g.write16(base + 60u, 0u);
        }
    }
    finish();
    co_return c.r[v0].d[0];
}

// FUN_00385470: segun la media palabra *a0 (estado). 1: crea con operator_new_00100590(92) + FUN_003C07E0 un objeto que guarda
// en a0 + 76, llama al metodo +112 de la tabla a0 + 56 con el objeto, con g = *(gp - 28596) llama a FUN_003C0070(objeto,
// *(g + 80), 0, 1, *(g + 64)) y a FUN_0037F210(*(objeto + 64), media palabra a0 + 84), escribe 2 en a0 + 72 y pone a 0 el
// estado y a0 + 60. 0: termina si el metodo +88 devuelve 0 o FUN_003ADBA0(*(g + 60), 2) no devuelve 0; si el metodo +108
// devuelve 0, o si FUN_003AD1E0(metodo +108) no devuelve 0, llama al metodo +92, suma 1 al estado y pone a 0 a0 + 60.
Task state_step_385470(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    const std::uint32_t state = g.read16(base);
    li(c, v1, 1u);
    li(c, a1, state);
    g.cycles(8);
    const auto method = [&](std::uint32_t offset) { return g.read32(g.read32(base + 56u) + offset); };
    if (state == 1u) {
        g.cycles(2);
        co_await g.invoke(0x00100590u, 0x00385518u, 92u);
        g.cycles(2);
        const std::uint64_t object = c.r[v0].d[0];
        if (object != 0u) {
            g.cycles(2);
            co_await g.invoke(0x003C07E0u, 0x00385528u, object);
        }
        g.write32(base + 76u, static_cast<std::uint32_t>(object));
        g.cycles(6);
        co_await g.invoke(method(112u), 0x00385540u, self, g.read32(base + 76u));
        li(c, v0, g.read32(c.r[gp].w[0] - 28596u));
        g.cycles(7);
        co_await g.invoke(0x003C0070u, 0x0038555Cu, g.read32(base + 76u), g.read32(c.r[v0].w[0] + 80u), 0ull, 1u,
                          g.read32(c.r[v0].w[0] + 64u));
        li(c, v0, g.read32(base + 76u));
        g.cycles(4);
        co_await g.invoke(0x0037F210u, 0x0038556Cu, g.read32(c.r[v0].w[0] + 64u), g.read16(base + 84u));
        li(c, v1, 2u);
        g.write32(base + 72u, 2u);
        g.write16(base, 0u);
        g.write16(base + 60u, 0u);
        g.cycles(4);
        g.cycles(6);
        co_return c.r[v0].d[0];
    }
    g.cycles(2);
    if (state != 0u) {
        g.cycles(8);
        co_return c.r[v0].d[0];
    }
    g.cycles(4);
    co_await g.invoke(method(88u), 0x003854B0u, self);
    g.cycles(2);
    if (c.r[v0].d[0] == 0u) {
        g.cycles(5);
        co_return c.r[v0].d[0];
    }
    li(c, v0, g.read32(c.r[gp].w[0] - 28596u));
    g.cycles(4);
    co_await g.invoke(0x003ADBA0u, 0x003854C8u, g.read32(c.r[v0].w[0] + 60u), 2u);
    g.cycles(2);
    if (c.r[v0].d[0] != 0u) {
        g.cycles(5);
        co_return c.r[v0].d[0];
    }
    g.cycles(4);
    co_await g.invoke(method(108u), 0x003854E0u, self);
    g.cycles(2);
    if (c.r[v0].d[0] == 0u) {
        g.cycles(1);
    } else {
        g.cycles(4);
        co_await g.invoke(method(108u), 0x003854F8u, self);
        g.cycles(2);
        co_await g.invoke(0x003AD1E0u, 0x00385500u, c.r[v0].d[0]);
        g.cycles(2);
        if (c.r[v0].d[0] == 0u) {
            g.cycles(5);
            co_return c.r[v0].d[0];
        }
        g.cycles(2);
    }
    g.cycles(3);
    co_await g.invoke(method(92u), 0x00385594u, self);
    li(c, v1, g.read16(base) + 1u);
    g.write16(base, c.r[v1].w[0]);
    g.cycles(5);
    g.write16(base + 60u, 0u);
    co_await g.loop(0x0038557Cu);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_003B1CC0: con d = 5.0 * f12, x = *(a0 + 80) / 2 e y = *(a0 + 84) / 2, segun la palabra a0 + 32 (modo). 4: suma f12 a
// a0 + 68 y si pasa de 15.0 pone el modo a 0. 2: resta d a a0 + 52; si queda por debajo de -y, pasa el exceso a a0 + 48, deja
// -y y pone el modo a 0. 3: resta d a a0 + 48; si queda por debajo de -x, pasa el exceso a a0 + 52, deja -x y pone el modo a 2.
// 1: suma d a a0 + 52; si pasa de y, resta el exceso de a0 + 48, deja y y pone el modo a 3. 0: suma d a a0 + 48; si pasa de x,
// suma el exceso a a0 + 52, deja x y pone el modo a 1. Despues llama a FUN_003B1E40(a0).
Task slide_step_3b1cc0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    const std::uint32_t mode = g.read32(base + 32u);
    li(c, a1, mode);
    c.f[0] = 0x40A00000u;
    const std::uint32_t step = fp::ee::mul(c.fcr31, c.f[0], c.f[12]);
    li(c, v0, 4u);
    const std::uint32_t half_x = fp::ee::div(c.fcr31, g.read32(base + 80u), 0x40000000u);
    c.f[0] = g.read32(base + 84u);
    const std::uint32_t half_y = fp::ee::div(c.fcr31, c.f[0], 0x40000000u);
    g.cycles(19);
    const auto condition = [&] { return (c.fcr31 & kFpuCondition) != 0; };
    if (mode == 4u) {
        const std::uint32_t time = fp::ee::add(c.fcr31, g.read32(base + 68u), c.f[12]);
        li(c, v0, 0x41700000u);
        c.f[0] = 0x41700000u;
        fpu_compare(c, fp::key(time) <= fp::key(c.f[0]));
        g.cycles(8);
        g.write32(base + 68u, time);
        if (!condition()) {
            g.write32(base + 32u, 0u);
            g.cycles(1);
        }
    } else {
        li(c, v0, 2u);
        g.cycles(3);
        if (mode == 2u) {
            c.f[0] = fp::ee::sub(c.fcr31, g.read32(base + 52u), step);
            const std::uint32_t limit = half_y ^ fp::kSign;
            fpu_compare(c, fp::key(c.f[0]) < fp::key(limit));
            g.cycles(6);
            g.write32(base + 52u, c.f[0]);
            if (condition()) {
                c.f[0] = fp::ee::add(c.fcr31, c.f[0], half_y);
                c.f[0] = fp::ee::sub(c.fcr31, g.read32(base + 48u), c.f[0]);
                g.write32(base + 48u, c.f[0]);
                g.write32(base + 52u, limit);
                g.cycles(7);
                g.write32(base + 32u, 0u);
            }
        } else {
            li(c, v1, 3u);
            g.cycles(3);
            if (mode == 3u) {
                c.f[0] = fp::ee::sub(c.fcr31, g.read32(base + 48u), step);
                const std::uint32_t limit = half_x ^ fp::kSign;
                fpu_compare(c, fp::key(c.f[0]) < fp::key(limit));
                g.cycles(6);
                g.write32(base + 48u, c.f[0]);
                if (condition()) {
                    const std::uint32_t excess = fp::ee::add(c.fcr31, c.f[0], half_x);
                    c.f[0] = fp::ee::add(c.fcr31, excess, g.read32(base + 52u));
                    g.write32(base + 52u, c.f[0]);
                    g.write32(base + 48u, limit);
                    g.cycles(7);
                    g.write32(base + 32u, 2u);
                }
            } else {
                li(c, v0, 1u);
                g.cycles(3);
                if (mode == 1u) {
                    c.f[0] = fp::ee::add(c.fcr31, step, g.read32(base + 52u));
                    fpu_compare(c, fp::key(c.f[0]) <= fp::key(half_y));
                    g.cycles(5);
                    g.write32(base + 52u, c.f[0]);
                    if (!condition()) {
                        c.f[0] = fp::ee::sub(c.fcr31, c.f[0], half_y);
                        c.f[0] = fp::ee::sub(c.fcr31, g.read32(base + 48u), c.f[0]);
                        g.write32(base + 48u, c.f[0]);
                        g.write32(base + 52u, half_y);
                        g.cycles(7);
                        g.write32(base + 32u, 3u);
                    }
                } else {
                    g.cycles(2);
                    if (mode != 0u) {
                        g.cycles(2);
                    } else {
                        c.f[0] = fp::ee::add(c.fcr31, step, g.read32(base + 48u));
                        fpu_compare(c, fp::key(c.f[0]) <= fp::key(half_x));
                        g.cycles(5);
                        g.write32(base + 48u, c.f[0]);
                        if (!condition()) {
                            const std::uint32_t excess = fp::ee::sub(c.fcr31, c.f[0], half_x);
                            c.f[0] = fp::ee::add(c.fcr31, excess, g.read32(base + 52u));
                            g.write32(base + 52u, c.f[0]);
                            g.write32(base + 48u, half_x);
                            g.cycles(7);
                            g.write32(base + 32u, 1u);
                        }
                    }
                }
            }
        }
    }
    g.cycles(2);
    co_await g.invoke(0x003B1E40u, 0x003B1E34u, self);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_0025EC90: con w = media palabra a1 + 36 y h = media palabra a1 + 38, escribe en el bloque *(a0 + 2128 + 188) (o *188 si
// a0 es 0) los flotantes {0, 0, 0, h - 1, w - 1, 0, w - 1, h - 1}. Despues llama con f12 = w a FUN_0025EAC0(a0) y
// FUN_0025EFB0(a0), con f12 = h a FUN_0025EA70(a0) y FUN_0025EFA0(a0), con f12 = w al metodo +80 y con f12 = h al metodo +88 de
// la tabla a0 + 608.
Task set_size_25ec90(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t source = static_cast<std::uint32_t>(g.arg(1));
    const std::uint32_t holder = self != 0u ? static_cast<std::uint32_t>(self) + 2128u : 0u;
    li(c, a1, holder);
    const auto block = [&] { return g.read32(holder + 188u); };
    const auto minus_one = [&](std::uint32_t offset) { return fp::cvt_s_w(g.read16(source + offset) - 1u); };
    g.write32(block(), 0u);
    g.write32(block() + 4u, 0u);
    const std::uint32_t height = minus_one(38u);
    g.write32(block() + 8u, 0u);
    g.write32(block() + 12u, height);
    g.write32(block() + 16u, minus_one(36u));
    g.write32(block() + 20u, 0u);
    li(c, v1, g.read16(source + 36u) - 1u);
    li(c, a0, g.read16(source + 38u) - 1u);
    g.write32(block() + 24u, fp::cvt_s_w(c.r[v1].w[0]));
    g.write32(block() + 28u, fp::cvt_s_w(c.r[a0].w[0]));
    const auto load = [&](std::uint32_t offset) {
        li(c, v0, g.read16(source + offset));
        c.f[0] = c.r[v0].w[0];
        c.f[12] = fp::cvt_s_w(c.f[0]);
        g.cycles(3);
    };
    g.cycles(45 + (self != 0u ? 1 : 0));
    load(36u);
    g.cycles(2);
    co_await g.invoke(0x0025EAC0u, 0x0025ED78u, self);
    g.cycles(2);
    co_await g.invoke(0x0025EFB0u, 0x0025ED80u, self);
    g.cycles(3);
    load(38u);
    g.cycles(2);
    co_await g.invoke(0x0025EA70u, 0x0025EDBCu, self);
    g.cycles(2);
    co_await g.invoke(0x0025EFA0u, 0x0025EDC4u, self);
    g.cycles(3);
    load(36u);
    g.cycles(4);
    co_await g.invoke(g.read32(g.read32(static_cast<std::uint32_t>(self) + 608u) + 80u), 0x0025EE08u, self);
    g.cycles(3);
    load(38u);
    g.cycles(4);
    co_await g.invoke(g.read32(g.read32(static_cast<std::uint32_t>(self) + 608u) + 88u), 0x0025EE4Cu, self);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// Media palabra con signo de base + offset, extendida a 32 bits.
static std::uint32_t half_signed(Guest &g, std::uint32_t address) {
    return static_cast<std::uint32_t>(static_cast<std::int32_t>(static_cast<std::int16_t>(g.read16(address))));
}

// Parte comun de FUN_00359C60/FUN_00359E20: si la fila a0 + 36 queda antes de la primera visible a0 + 38 la deja como primera
// (y devuelve true, el bucle); si no, y la diferencia no es menor que la media palabra a0 + 34, suma 1 a a0 + 38.
static bool cursor_scroll_359c60(Guest &g, std::uint32_t base) {
    Cpu &c = *g.c;
    li(c, v1, half_signed(g, base + 36u));
    li(c, v0, half_signed(g, base + 38u));
    g.cycles(5);
    if (c.r[v1].sd[0] < c.r[v0].sd[0]) {
        g.cycles(2);
        g.write16(base + 38u, c.r[v1].w[0]);
        return true;
    }
    li(c, v1, c.r[v1].w[0] - c.r[v0].w[0]);
    li(c, v0, half_signed(g, base + 34u));
    const bool inside = c.r[v1].sd[0] < c.r[v0].sd[0];
    li(c, v0, inside ? 1u : 0u);
    g.cycles(5);
    if (!inside) {
        li(c, v0, half_signed(g, base + 38u) + 1u);
        g.write16(base + 38u, c.r[v0].w[0]);
        g.cycles(3);
    }
    return false;
}

// FUN_00359C60: con e = *(a0 + 20) + 144 * (media palabra a0 + 36), llama a FUN_003AEEE0(*(e + 20)) y, si *(e + 24) no es 0,
// al metodo +28 de la tabla +16 de *(*(e + 24) + 12) y de *(*(e + 24) + 396) con a1 = 1 y pone a 0 el byte e + 128. Resta 1
// a a0 + 36; si queda negativa la lleva a (byte a0 + 40 ? a0 + 36 + media palabra a0 + 32 : 0) y a0 + 38 a (byte a0 + 40 ?
// a0 + 32 - a0 + 34 : 0). Ajusta a0 + 38 y, con la nueva e, f12 = 20.0 y f13 = 7.0, llama a FUN_003AEEF0(*(e + 20)), a los
// dos metodos con a1 = 0 (si *(e + 24) no es 0, poniendo el byte e + 128 a 1 y la palabra e + 96 a 0) y a
// sound_bank_play_001CC8C0(*(get_game_001363C0() + banco_sonidos), 1, 127, 64).
Task cursor_up_359c60(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = static_cast<std::uint32_t>(g.arg(0));
    const auto entry = [&] {
        li(c, v1, g.read32(base + 20u));
        li(c, v0, g.read16(base + 36u) * 144u);
        return c.r[v1].w[0] + c.r[v0].w[0];
    };
    li(c, a1, g.read16(base + 36u));
    li(c, v0, g.read32(base + 20u));
    li(c, v1, c.r[a1].w[0] * 144u);
    std::uint32_t row = c.r[v0].w[0] + c.r[v1].w[0];
    g.cycles(13);
    co_await g.invoke(0x003AEEE0u, 0x00359C94u, g.read32(row + 20u));
    li(c, v0, g.read32(row + 24u));
    g.cycles(3);
    if (c.r[v0].w[0] != 0u) {
        std::uint32_t part = g.read32(c.r[v0].w[0] + 12u);
        g.cycles(5);
        co_await g.invoke(g.read32(g.read32(part + 16u) + 28u), 0x00359CB4u, part, 1u);
        part = g.read32(g.read32(row + 24u) + 396u);
        g.cycles(6);
        co_await g.invoke(g.read32(g.read32(part + 16u) + 28u), 0x00359CCCu, part, 1u);
        g.write8(row + 128u, 0u);
        g.cycles(1);
    }
    li(c, v0, half_signed(g, base + 36u) - 1u);
    g.write16(base + 36u, c.r[v0].w[0]);
    li(c, v1, half_signed(g, base + 36u));
    g.cycles(6);
    if (c.r[v1].sd[0] < 0) {
        g.cycles(3);
        if (g.read8(base + 40u) != 0u) {
            g.cycles(3);
            li(c, v0, c.r[v1].w[0] + half_signed(g, base + 32u));
        } else {
            li(c, v0, 0u);
            g.cycles(1);
        }
        g.write16(base + 36u, c.r[v0].w[0]);
        g.cycles(4);
        if (g.read8(base + 40u) != 0u) {
            li(c, v1, half_signed(g, base + 32u));
            g.cycles(4);
            li(c, v0, c.r[v1].w[0] - half_signed(g, base + 34u));
        } else {
            li(c, v0, 0u);
            g.cycles(1);
        }
        g.write16(base + 38u, c.r[v0].w[0]);
        g.cycles(1);
    }
    if (cursor_scroll_359c60(g, base)) co_await g.loop(0x00359D60u);
    c.f[12] = 0x41A00000u;
    c.f[13] = 0x40E00000u;
    row = entry();
    g.cycles(12);
    co_await g.invoke(0x003AEEF0u, 0x00359D90u, g.read32(row + 20u));
    li(c, v0, g.read32(row + 24u));
    g.cycles(3);
    if (c.r[v0].w[0] != 0u) {
        std::uint32_t part = g.read32(c.r[v0].w[0] + 12u);
        g.cycles(5);
        co_await g.invoke(g.read32(g.read32(part + 16u) + 28u), 0x00359DB0u, part, 0ull);
        part = g.read32(g.read32(row + 24u) + 396u);
        g.cycles(6);
        co_await g.invoke(g.read32(g.read32(part + 16u) + 28u), 0x00359DC8u, part, 0ull);
        li(c, v0, 1u);
        g.write8(row + 128u, 1u);
        g.write32(row + 96u, 0u);
        g.cycles(3);
    }
    g.cycles(2);
    co_await g.invoke(0x001363C0u, 0x00359DDCu);
    g.cycles(2);
    co_await g.invoke(0x001363C0u, 0x00359DE4u);
    g.cycles(5);
    co_await g.invoke(0x001CC8C0u, 0x00359DF8u, g.read32(c.r[v0].w[0] + juego::banco_sonidos), 1u, 127u, 64u);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_00359E20: igual que FUN_00359C60 pero suma 1 a a0 + 36; si no queda menor que la media palabra a0 + 32 (n) la lleva a
// (byte a0 + 40 ? a0 + 36 - n : n - 1) y a0 + 38 a (byte a0 + 40 ? 0 : n - media palabra a0 + 34).
Task cursor_down_359e20(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = static_cast<std::uint32_t>(g.arg(0));
    const auto entry = [&] {
        li(c, v1, g.read32(base + 20u));
        li(c, v0, g.read16(base + 36u) * 144u);
        return c.r[v1].w[0] + c.r[v0].w[0];
    };
    li(c, a1, g.read16(base + 36u));
    li(c, v0, g.read32(base + 20u));
    li(c, v1, c.r[a1].w[0] * 144u);
    std::uint32_t row = c.r[v0].w[0] + c.r[v1].w[0];
    g.cycles(13);
    co_await g.invoke(0x003AEEE0u, 0x00359E54u, g.read32(row + 20u));
    li(c, v0, g.read32(row + 24u));
    g.cycles(3);
    if (c.r[v0].w[0] != 0u) {
        std::uint32_t part = g.read32(c.r[v0].w[0] + 12u);
        g.cycles(5);
        co_await g.invoke(g.read32(g.read32(part + 16u) + 28u), 0x00359E74u, part, 1u);
        part = g.read32(g.read32(row + 24u) + 396u);
        g.cycles(6);
        co_await g.invoke(g.read32(g.read32(part + 16u) + 28u), 0x00359E8Cu, part, 1u);
        g.write8(row + 128u, 0u);
        g.cycles(1);
    }
    li(c, v0, half_signed(g, base + 36u) + 1u);
    g.write16(base + 36u, c.r[v0].w[0]);
    li(c, a0, half_signed(g, base + 32u));
    li(c, v1, half_signed(g, base + 36u));
    const bool below = c.r[v1].sd[0] < c.r[a0].sd[0];
    li(c, v0, below ? 1u : 0u);
    g.cycles(8);
    if (!below) {
        g.cycles(3);
        if (g.read8(base + 40u) != 0u) {
            g.cycles(2);
            li(c, v0, c.r[v1].w[0] - c.r[a0].w[0]);
        } else {
            li(c, v0, c.r[a0].w[0] - 1u);
            g.cycles(1);
        }
        g.write16(base + 36u, c.r[v0].w[0]);
        g.cycles(4);
        if (g.read8(base + 40u) != 0u) {
            g.cycles(2);
            li(c, v0, 0u);
        } else {
            li(c, v1, half_signed(g, base + 32u));
            li(c, v0, c.r[v1].w[0] - half_signed(g, base + 34u));
            g.cycles(3);
        }
        g.write16(base + 38u, c.r[v0].w[0]);
        g.cycles(1);
    }
    if (cursor_scroll_359c60(g, base)) co_await g.loop(0x00359F24u);
    c.f[12] = 0x41A00000u;
    c.f[13] = 0x40E00000u;
    row = entry();
    g.cycles(12);
    co_await g.invoke(0x003AEEF0u, 0x00359F54u, g.read32(row + 20u));
    li(c, v0, g.read32(row + 24u));
    g.cycles(3);
    if (c.r[v0].w[0] != 0u) {
        std::uint32_t part = g.read32(c.r[v0].w[0] + 12u);
        g.cycles(5);
        co_await g.invoke(g.read32(g.read32(part + 16u) + 28u), 0x00359F74u, part, 0ull);
        part = g.read32(g.read32(row + 24u) + 396u);
        g.cycles(6);
        co_await g.invoke(g.read32(g.read32(part + 16u) + 28u), 0x00359F8Cu, part, 0ull);
        li(c, v0, 1u);
        g.write8(row + 128u, 1u);
        g.write32(row + 96u, 0u);
        g.cycles(3);
    }
    g.cycles(2);
    co_await g.invoke(0x001363C0u, 0x00359FA0u);
    g.cycles(2);
    co_await g.invoke(0x001363C0u, 0x00359FA8u);
    g.cycles(5);
    co_await g.invoke(0x001CC8C0u, 0x00359FBCu, g.read32(c.r[v0].w[0] + juego::banco_sonidos), 1u, 127u, 64u);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_0036E470: con o = *(*(a0 + 12) + 96), toma x = *(m + 8), y = *(m + 4) y z = *m de tres llamadas al metodo +132 de la
// tabla o + 56. Crea con operator_new_00100590(848) + text_window_construct_00140A90(p, 1) una pieza que guarda en a0 + 8; deja
// en el marco el cuarteto {z + 8.0, y, x + 10.0, 1.0}, el rectangulo {0, 0, 256.0, 64.0} y, con n = media palabra *(gp -
// 28960), toma de un lector (file_request_construct_00154D40/FUN_00153FE0/FUN_00154110/file_request_destruct_00154CD0 sobre sp
// + 96 con el resultado de FUN_003ADB20(*(*(a0 + 12) + 100), 2)) la entrada s = *(sp + 120) + *(*(sp + 116) + 4 * n). Llama a
// FUN_00142660(pieza, cuarteto, rectangulo, s, 0), a los metodos +180 (con a1) y +176 de la tabla pieza + 768 con
// FUN_00140900(pieza) entre medio, y escribe 1 en *a0 y 0 en a0 + 4.
Task build_panel_36e470(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t mode = g.arg(1);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    const std::uint32_t frame = c.r[sp].w[0];
    struct Read {
        std::uint32_t cycles;
        std::uint32_t back;
        std::uint32_t offset;
    };
    static constexpr Read reads[] = {{15u, 0x0036E4ACu, 8u}, {7u, 0x0036E4C8u, 4u}, {7u, 0x0036E4E4u, 0u}};
    std::uint32_t values[3] = {};
    for (std::uint32_t i = 0; i < 3u; ++i) {
        li(c, v0, g.read32(base + 12u));
        const std::uint32_t owner = g.read32(c.r[v0].w[0] + 96u);
        g.cycles(reads[i].cycles);
        co_await g.invoke(g.read32(g.read32(owner + 56u) + 132u), reads[i].back, owner);
        values[i] = g.read32(c.r[v0].w[0] + reads[i].offset);
    }
    g.write32(frame + 180u, values[1]);
    c.f[0] = fp::ee::add(c.fcr31, 0x41200000u, values[0]);
    li(c, v1, 0x3F800000u);
    g.write32(frame + 188u, 0x3F800000u);
    g.write32(frame + 184u, c.f[0]);
    c.f[0] = fp::ee::add(c.fcr31, 0x41000000u, values[2]);
    g.cycles(14);
    g.write32(frame + 176u, c.f[0]);
    co_await g.invoke(0x00100590u, 0x0036E51Cu, 848u);
    g.cycles(2);
    const std::uint64_t piece = c.r[v0].d[0];
    if (piece != 0u) {
        g.cycles(3);
        co_await g.invoke(0x00140A90u, 0x0036E530u, piece, 1u);
    }
    g.write32(base + 8u, static_cast<std::uint32_t>(piece));
    g.write32(frame + 172u, 0x3F800000u);
    g.write32(frame + 160u, 0u);
    g.write32(frame + 152u, 0x43800000u);
    g.write32(frame + 164u, 0u);
    g.write32(frame + 156u, 0x42800000u);
    g.write32(frame + 168u, 0u);
    g.write32(frame + 144u, 0u);
    g.write32(frame + 148u, 0u);
    quad_to_v0(g, frame + 176u);
    v0_to_quad(g, frame + 160u);
    li(c, v0, g.read32(base + 12u));
    g.cycles(18);
    co_await g.invoke(0x003ADB20u, 0x0036E578u, g.read32(c.r[v0].w[0] + 100u), 2u);
    const std::uint32_t index = g.read16(c.r[gp].w[0] - 28960u);
    const std::uint64_t source = c.r[v0].d[0];
    g.cycles(4);
    co_await g.invoke(0x00154D40u, 0x0036E588u, frame + 96u);
    const std::uint32_t reader = frame + 112u;
    li(c, v0, 0x004C0000u - 22960u);
    g.write32(reader, 0x004C0000u - 22960u);
    g.write32(frame + 116u, 0u);
    g.write32(frame + 120u, 0u);
    g.write32(frame + 124u, 0u);
    g.write16(frame + 128u, 0u);
    g.cycles(12);
    g.write16(frame + 130u, 0u);
    co_await g.invoke(0x00153FE0u, 0x0036E5B8u, frame + 96u, source);
    li(c, a0, index << 2);
    li(c, v1, g.read32(g.read32(frame + 116u) + c.r[a0].w[0]));
    li(c, v0, g.read32(frame + 120u));
    g.cycles(8);
    const std::uint32_t text = c.r[v0].w[0] + c.r[v1].w[0];
    li(c, v0, 0x004C0000u - 22960u);
    g.cycles(5);
    g.write32(reader, 0x004C0000u - 22960u);
    co_await g.invoke(0x00154110u, 0x0036E640u, frame + 96u);
    g.cycles(3);
    co_await g.invoke(0x00154CD0u, 0x0036E64Cu, frame + 96u, 0ull);
    g.cycles(2);
    li(c, a0, g.read32(base + 8u));
    co_await g.loop(0x0036E5D8u);
    g.cycles(5);
    co_await g.invoke(0x00142660u, 0x0036E5ECu, c.r[a0].d[0], frame + 160u, frame + 144u, text, 0ull);
    std::uint32_t part = g.read32(base + 8u);
    g.cycles(5);
    co_await g.invoke(g.read32(g.read32(part + 768u) + 180u), 0x0036E600u, part, mode);
    g.cycles(2);
    co_await g.invoke(0x00140900u, 0x0036E608u, g.read32(base + 8u));
    part = g.read32(base + 8u);
    g.cycles(5);
    co_await g.invoke(g.read32(g.read32(part + 768u) + 176u), 0x0036E61Cu, part);
    li(c, v1, 1u);
    g.write32(base, 1u);
    g.cycles(4);
    g.write32(base + 4u, 0u);
    g.cycles(9);
    co_return c.r[v0].d[0];
}

// FUN_00315B70: con m = *(gp - 28952), si m no es 0 toma r = metodo +32 de la tabla de *(a0 + 48). Si r es 0, o si r es 1,
// 2 o 3 y FUN_002F2E08(*(a0 + 48)) no devuelve 0, crea con FUN_003205E0(20) + FUN_00322DF0 un objeto {tabla, 0, d, 32, a0}
// con tabla final 0x004D0000 - 16864 y d = m + 144 (r = 0) o tabla 0x004D0000 - 16896 y d = m + 152 (r = 1, 2 o 3), suma 1
// a la palabra a0 + 56 si el objeto no es 0 y llama a FUN_00321590(m, objeto).
Task queue_request_315b70(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    const std::uint64_t manager = word(g.read32(c.r[gp].w[0] - 28952u));
    g.cycles(9);
    if (manager == 0u) {
        g.cycles(7);
        co_return c.r[v0].d[0];
    }
    const std::uint32_t owner = g.read32(base + 48u);
    g.cycles(5);
    co_await g.invoke(g.read32(g.read32(owner) + 32u), 0x00315BA8u, owner);
    const std::uint64_t result = c.r[v0].d[0];
    g.cycles(3);
    li(c, v1, 3u);
    if (result == 4u) {
        g.cycles(7);
        co_return c.r[v0].d[0];
    }
    g.cycles(2);
    bool direct = false;
    if (result != 3u) {
        g.cycles(3);
        li(c, v1, 1u);
        if (result != 2u) {
            g.cycles(2);
            if (result != 1u) {
                g.cycles(2);
                li(c, a0, 20u);
                if (result != 0u) {
                    g.cycles(8);
                    co_return c.r[v0].d[0];
                }
                direct = true;
            }
        }
    }
    if (!direct) {
        g.cycles(2);
        co_await g.invoke(0x002F2E08u, 0x00315C64u, g.read32(base + 48u));
        g.cycles(2);
        li(c, a0, 20u);
        if (c.r[v0].d[0] == 0u) {
            g.cycles(7);
            co_return c.r[v0].d[0];
        }
    }
    g.cycles(2);
    co_await g.invoke(0x003205E0u, direct ? 0x00315BE8u : 0x00315C74u, 20u);
    g.cycles(2);
    const std::uint64_t object = c.r[v0].d[0];
    if (object != 0u) {
        const std::uint64_t data = word(static_cast<std::uint32_t>(manager) + (direct ? 144u : 152u));
        g.cycles(5);
        co_await g.invoke(0x00322DF0u, direct ? 0x00315C04u : 0x00315C90u, object);
        const std::uint32_t at = static_cast<std::uint32_t>(object);
        g.write32(at, 0x004C0000u - 10416u);
        g.write32(at + 4u, 0u);
        g.write32(at, 0x004D0000u - 14944u);
        g.write32(at + 8u, static_cast<std::uint32_t>(data));
        g.write32(at + 12u, 32u);
        g.write32(at + 16u, base);
        g.write32(at, direct ? 0x004D0000u - 16864u : 0x004D0000u - 16896u);
        li(c, v1, 32u);
        li(c, a0, 0x004D0000u - 14944u);
        li(c, v0, g.read32(base + 56u) + 1u);
        g.write32(base + 56u, c.r[v0].w[0]);
        g.cycles(17);
    }
    g.cycles(3);
    co_await g.invoke(0x00321590u, direct ? 0x00315C54u : 0x00315CE0u, manager, object);
    g.cycles(direct ? 9u : 7u);
    co_return c.r[v0].d[0];
}

// FUN_00220FA0: segun la media palabra a0 + 60. Con 0 arma en la pila un bloque de valores iniciales (todo 0, salvo +68 = 3 y
// +80 = -1), crea un objeto de 156 bytes con operator_new_00100590 + FUN_00367940, lo guarda en a0 + 68, copia el bloque a sus
// campos +112..+150, pone -1 en +152, llama a task_add_child_00137320(a0, objeto) y suma 1 a a0 + 60. Con 1, si el campo +48
// del objeto vale 4, llama al metodo +44 de su tabla +56, pone 0 en a0 + 68, llama a FUN_00222860(a0) y, si el byte a0 + 65 no
// es 0, limpia el estado (a0 + 64 = 1); si es 0 llama a FUN_00136940(a0).
Task create_or_release_220fa0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    const std::uint32_t frame = c.r[sp].w[0];
    li(c, a1, 1u);
    const std::uint32_t state = g.read16(base + 60u);
    c.r[v1].d[0] = state;
    g.cycles(9);
    if (state != 1u) {
        g.cycles(2);
        if (state != 0u) {
            g.cycles(2);
        } else {
            g.write8(frame + 101u, 0u);
            g.write32(frame + 88u, 0u);
            g.write8(frame + 102u, 0u);
            g.write32(frame + 84u, 0u);
            g.write16(frame + 80u, 0xFFFFu);
            g.write16(frame + 78u, 0u);
            g.write16(frame + 68u, 3u);
            g.write16(frame + 76u, 0u);
            g.write16(frame + 74u, 0u);
            g.write16(frame + 72u, 0u);
            g.write16(frame + 70u, 0u);
            g.write16(frame + 66u, 0u);
            g.write32(frame + 96u, 0u);
            g.write32(frame + 92u, 0u);
            g.write8(frame + 100u, 0u);
            g.write16(frame + 64u, 0u);
            g.cycles(23);
            co_await g.invoke(0x00100590u, 0x00221030u, 156u);
            g.cycles(2);
            const std::uint64_t object = c.r[v0].d[0];
            if (object != 0u) {
                g.cycles(2);
                co_await g.invoke(0x00367940u, 0x00221040u, object);
            }
            g.write32(base + 68u, static_cast<std::uint32_t>(object));
            const std::uint32_t to = g.read32(base + 68u);
            for (std::uint32_t at = 0; at < 18u; at += 2u) g.write16(to + 112u + at, g.read16(frame + 64u + at));
            g.write32(to + 132u, g.read32(frame + 84u));
            g.write32(to + 136u, g.read32(frame + 88u));
            g.write32(to + 140u, g.read32(frame + 92u));
            c.f[0] = g.read32(frame + 96u);
            g.write32(to + 144u, c.f[0]);
            for (std::uint32_t at = 0; at < 3u; ++at) g.write8(to + 148u + at, g.read8(frame + 100u + at));
            li(c, v1, 0xFFFFFFFFu);
            g.write32(g.read32(base + 68u) + 152u, 0xFFFFFFFFu);
            li(c, t2, to);
            li(c, t1, g.read16(frame + 64u));
            li(c, t0, g.read16(frame + 76u));
            li(c, a3, g.read16(frame + 78u));
            li(c, a2, g.read8(frame + 100u));
            li(c, v0, g.read32(base + 68u));
            g.cycles(40);
            co_await g.invoke(0x00137320u, 0x002210E0u, self, g.read32(base + 68u));
            li(c, v1, g.read16(base + 60u) + 1u);
            g.cycles(4);
            g.write16(base + 60u, static_cast<std::uint16_t>(c.r[v1].w[0]));
        }
    } else {
        const std::uint32_t object = g.read32(base + 68u);
        li(c, a0, object);
        li(c, v1, 4u);
        li(c, a2, g.read32(object + 48u));
        g.cycles(5);
        if (c.r[a2].w[0] != 4u) {
            g.cycles(6);
            co_return c.r[v0].d[0];
        }
        g.cycles(2);
        if (object != 0u) {
            const std::uint32_t method = g.read32(g.read32(object + 56u) + 44u);
            c.r[t9].d[0] = word(method);
            g.cycles(4);
            co_await g.invoke(method, 0x0022111Cu, object);
        }
        g.cycles(3);
        g.write32(base + 68u, 0u);
        co_await g.invoke(0x00222860u, 0x00221128u, self);
        c.r[v1].d[0] = g.read8(base + 65u);
        g.cycles(3);
        if (c.r[v1].d[0] == 0u) {
            g.cycles(2);
            co_await g.invoke(0x00136940u, 0x00221160u, self);
            g.cycles(2);
            co_await g.loop(0x00221150u);
        } else {
            g.write16(base, 0u);
            li(c, v1, 1u);
            g.write16(base + 60u, 0u);
            g.write8(base + 124u, 0u);
            g.write8(base + 65u, 0u);
            g.write16(base + 66u, 0u);
            g.write8(base + 64u, 1u);
            g.cycles(7);
        }
    }
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_003371F0: guarda a2 en a0 + 16, a1 en la media palabra a0 + 28 y a3 en a0 + 24; pone a0 + 8 = x + 512.0 y a0 + 12 = y +
// 128.0 (x, y en a0 + 0 y a0 + 4). Con f0 = video_mode_screen_height_003526C0() calcula h = f0 - 2.0 * *(0x00410000 - 11352) -
// 32.0. Crea un objeto de 848 bytes con operator_new_00100590 + text_window_construct_00140A90(objeto, 1) y lo guarda en a0 +
// 20. Arma en la pila {44.0, h, 1500.0, 1.0} y una copia de a0 + 0..+12, prepara el lector de pila +80 con
// file_request_construct_00154D40, FUN_00153FE0(lector, a2), toma d = *(lector + 24) + *(*(lector + 20) + 4 * (gp - 28960)), lo
// cierra con FUN_00154110 y file_request_destruct_00154CD0(lector, 0), llama a FUN_00142660(objeto, {44.0, ...}, copia, d, *(a0
// + 24)) y a los metodos +172 y +180 de la tabla +768 del objeto, y deja +30, +32, +44 en 0, +40 y +42 en 0xFFFF y +52 en -1.
Task setup_object_3371f0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    const std::uint32_t frame = c.r[sp].w[0];
    const std::uint32_t two = 0x40000000u;
    g.write32(base + 16u, c.r[a2].w[0]);
    g.write16(base + 28u, static_cast<std::uint16_t>(c.r[a1].w[0]));
    g.write32(base + 24u, c.r[a3].w[0]);
    const std::uint64_t value = word(g.read32(base + 16u));
    std::uint32_t f20 = g.read32(0x00410000u - 11352u);
    g.write32(base + 8u, fp::ee::add(c.fcr31, g.read32(base), 0x44000000u));
    c.f[0] = fp::ee::add(c.fcr31, g.read32(base + 4u), 0x43000000u);
    g.write32(base + 12u, c.f[0]);
    li(c, v0, 0x00410000u);
    g.cycles(27);
    co_await g.invoke(0x003526C0u, 0x0033725Cu);
    c.facc = fp::ee::add(c.fcr31, 0u, c.f[0]);
    c.f[0] = fp::ee::msub(c.fcr31, c.facc, two, f20);
    f20 = fp::ee::sub(c.fcr31, c.f[0], 0x42000000u);
    g.cycles(8);
    co_await g.invoke(0x00100590u, 0x0033727Cu, 848u);
    g.cycles(2);
    const std::uint64_t object = c.r[v0].d[0];
    if (object != 0u) {
        g.cycles(3);
        co_await g.invoke(0x00140A90u, 0x00337290u, object, 1u);
    }
    g.write32(base + 20u, static_cast<std::uint32_t>(object));
    g.write32(frame + 144u, 0x42300000u);
    g.write32(frame + 148u, f20);
    const std::uint32_t index = g.read16(c.r[gp].w[0] - 28960u);
    g.write32(frame + 152u, 0x44BB8000u);
    g.write32(frame + 156u, 0x3F800000u);
    for (std::uint32_t i = 0; i < 4u; ++i) g.write32(frame + 128u + 4u * i, g.read32(base + 4u * i));
    c.f[0] = g.read32(base);
    li(c, v0, 0x3F800000u);
    g.cycles(20);
    co_await g.invoke(0x00154D40u, 0x003372E0u, frame + 80u);
    g.write32(frame + 96u, 0x004C0000u - 22960u);
    g.write32(frame + 100u, 0u);
    g.write32(frame + 104u, 0u);
    g.write32(frame + 108u, 0u);
    g.write16(frame + 112u, 0u);
    g.write16(frame + 114u, 0u);
    g.cycles(13);
    co_await g.invoke(0x00153FE0u, 0x00337314u, frame + 80u, value);
    li(c, a0, index << 2);
    li(c, v0, g.read32(frame + 104u));
    li(c, v1, g.read32(g.read32(frame + 100u) + (index << 2)));
    g.cycles(8);
    const std::uint64_t data = word(c.r[v0].w[0] + c.r[v1].w[0]);
    g.cycles(5);
    g.write32(frame + 96u, 0x004C0000u - 22960u);
    co_await g.invoke(0x00154110u, 0x003373C0u, frame + 80u);
    g.cycles(3);
    co_await g.invoke(0x00154CD0u, 0x003373CCu, frame + 80u, 0u);
    g.cycles(2);
    li(c, a0, g.read32(base + 20u));
    co_await g.loop(0x00337334u);
    g.cycles(5);
    co_await g.invoke(0x00142660u, 0x00337348u, g.read32(base + 20u), frame + 144u, frame + 128u, data,
                      g.read32(base + 24u));
    g.cycles(2);
    co_await g.invoke(0x001363C0u, 0x00337350u);
    std::uint32_t target = g.read32(c.r[v0].w[0] + 8u);
    g.cycles(3);
    if (target != 0u) {
        target += 672u;
        g.cycles(1);
    }
    for (std::uint32_t pass = 0; pass < 2u; ++pass) {
        const std::uint32_t owner = g.read32(base + 20u);
        const std::uint32_t method = g.read32(g.read32(owner + 768u) + (pass == 0u ? 172u : 180u));
        c.r[t9].d[0] = word(method);
        g.cycles(5);
        if (pass == 0u) {
            co_await g.invoke(method, 0x00337374u, owner, target);
        } else {
            co_await g.invoke(method, 0x00337388u, owner, 0u);
        }
    }
    g.write16(base + 30u, 0u);
    g.write32(base + 44u, 0u);
    g.write16(base + 42u, 0xFFFFu);
    g.write16(base + 40u, 0xFFFFu);
    g.write32(base + 52u, 0xFFFFFFFFu);
    g.write16(base + 32u, 0u);
    c.r[a0].d[0] = 0xFFFFu;
    li(c, v1, 0xFFFFFFFFu);
    g.cycles(17);
    co_return c.r[v0].d[0];
}

// FUN_0025B1A0: guarda a1 en +68 y a2 en +72 de a0 y llama a FUN_0025C100 con (a0, a1, a0 + 72, a0 + 76). Pide 384
// bytes a operator_new (operator_new_00100590); si no es 0 llama a sprite_construct_0014C240 con (objeto, 1). Guarda el
// objeto en +864 y llama al metodo +20 de su tabla (+8) con el objeto. Copia la palabra +76 de a0 en +160 del objeto y
// llama a sprite_set_position_0014C5C0 con (objeto, a0). Con las medias palabras +36 (ancho) y +38 (alto) de a1 escribe
// en el objeto: +164 = ancho, +168 = alto, +172 = 0, +176 = 0, +180 = ancho - 1.0 y +184 = alto - 1.0 (flotantes).
// Llama al metodo +36 de la tabla del objeto con el objeto. Despues lee de nuevo la palabra +68 de a0 y guarda en +16
// el ancho y en +20 el alto de ese puntero (flotantes). Devuelve lo que devolvio el metodo +36.
Task init_child_25b1a0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t source = g.arg(1);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    const std::uint32_t src = static_cast<std::uint32_t>(source);
    g.write32(base + 68u, src);
    g.write32(base + 72u, static_cast<std::uint32_t>(g.arg(2)));
    g.cycles(12);
    co_await g.invoke(0x0025C100u, 0x0025B1D0u, self, source, base + 72u, base + 76u);
    g.cycles(2);
    const std::uint64_t made = co_await g.invoke(0x00100590u, 0x0025B1D8u, 384u);
    g.cycles(2);
    if (made != 0u) {
        g.cycles(3);
        co_await g.invoke(0x0014C240u, 0x0025B1ECu, made, 1u);
    }
    g.write32(base + 864u, static_cast<std::uint32_t>(made));
    std::uint32_t object = g.read32(base + 864u);
    std::uint32_t method = g.read32(g.read32(object + 8u) + 20u);
    g.cycles(6);
    co_await g.invoke(method, 0x0025B204u, object);
    const std::uint32_t value = g.read32(base + 76u);
    object = g.read32(base + 864u);
    li(c, v1, value);
    li(c, v0, object);
    g.write32(object + 160u, value);
    object = g.read32(base + 864u);
    g.cycles(6);
    co_await g.invoke(0x0014C5C0u, 0x0025B21Cu, object, self);
    const std::uint32_t width = g.read16(src + 36u);
    c.f[0] = fp::cvt_s_w(width);
    g.cycles(3 + 3);
    object = g.read32(base + 864u);
    const std::uint32_t height = g.read16(src + 38u);
    g.write32(object + 164u, c.f[0]);
    c.f[0] = fp::cvt_s_w(height);
    g.cycles(4 + 3);
    object = g.read32(base + 864u);
    g.write32(object + 168u, c.f[0]);
    object = g.read32(base + 864u);
    g.write32(object + 172u, 0u);
    object = g.read32(base + 864u);
    g.write32(object + 176u, 0u);
    std::uint32_t fp1 = fp::cvt_s_w(width);
    g.cycles(8 + 3);
    object = g.read32(base + 864u);
    c.f[0] = fp::ee::sub(c.fcr31, fp1, 0x3F800000u);
    g.write32(object + 180u, c.f[0]);
    fp1 = fp::cvt_s_w(height);
    g.cycles(7 + 3);
    object = g.read32(base + 864u);
    c.f[0] = fp::ee::sub(c.fcr31, fp1, 0x3F800000u);
    g.write32(object + 184u, c.f[0]);
    li(c, v1, 0x3F800000u);
    li(c, v0, object);
    object = g.read32(base + 864u);
    method = g.read32(g.read32(object + 8u) + 36u);
    g.cycles(11);
    const std::uint64_t result = co_await g.invoke(method, 0x0025B340u, object);
    const std::uint32_t target_ptr = g.read32(base + 68u);
    li(c, a1, target_ptr);
    const std::uint32_t tall = g.read16(target_ptr + 38u);
    fp1 = fp::cvt_s_w(tall);
    const std::uint32_t wide = g.read16(target_ptr + 36u);
    li(c, v1, wide);
    c.f[0] = fp::cvt_s_w(wide);
    g.write32(base + 16u, c.f[0]);
    g.write32(base + 20u, fp1);
    g.cycles(4 + 3 + 3 + 3 + 8);
    co_return result;
}

// FUN_0035C7E0: mueve el cursor de una lista. Medias palabras de a0: +0 cantidad, +2 filas visibles, +4 cursor, +6
// primera fila visible; byte +8: si no es 0 la lista da la vuelta. Con a1 > 0 suma 1 al cursor; si llega a la cantidad
// lo lleva a cursor - cantidad (con vuelta) o a cantidad - 1 (sin vuelta) y pone la primera visible en 0 (con vuelta) o
// en cantidad - visibles (sin vuelta). Con a1 < 0 resta 1; si queda negativo lo lleva a cursor + cantidad (con vuelta)
// o a 0 y pone la primera visible en cantidad - visibles (con vuelta) o en 0. En los dos casos, si el cursor queda
// antes de la primera visible la primera visible pasa a ser el cursor; si no, y cursor - primera no es menor que las
// visibles, suma 1 a la primera visible. Si el cursor cambio, llama a text_window_show_line_00142380 con (palabra +28,
// media palabra de la tabla +32 en el cursor, 1), a FUN_00140900 con la palabra +28, dos veces a get_game_001363C0 y a
// sound_bank_play_001CC8C0 con (juego::banco_sonidos de lo devuelto, 1, 127, 64).
Task scroll_cursor_35c7e0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = static_cast<std::uint32_t>(g.arg(0));
    const std::int64_t delta = static_cast<std::int64_t>(g.arg(1));
    const std::uint32_t before = g.read16(base + 4u);
    li(c, v1, before);
    const auto half = [&](std::uint32_t offset) {
        return static_cast<std::int32_t>(static_cast<std::int16_t>(g.read16(base + offset)));
    };
    g.cycles(6);
    if (delta > 0) {
        g.write16(base + 4u, static_cast<std::uint16_t>(half(4u) + 1));
        const std::int32_t count = half(0u);
        std::int32_t cursor = half(4u);
        li(c, a3, static_cast<std::uint32_t>(count));
        li(c, a2, static_cast<std::uint32_t>(cursor));
        g.cycles(8);
        if (!(cursor < count)) {
            const std::uint32_t wrap = g.read8(base + 8u);
            g.cycles(3);
            std::int32_t value;
            if (wrap != 0u) {
                g.cycles(2);
                value = cursor - count;
            } else {
                value = count - 1;
                g.cycles(1);
            }
            g.write16(base + 4u, static_cast<std::uint16_t>(value));
            const std::uint32_t wrap_again = g.read8(base + 8u);
            g.cycles(4);
            std::int32_t top;
            if (wrap_again != 0u) {
                g.cycles(2);
                top = 0;
            } else {
                const std::int32_t total = half(0u);
                li(c, a2, static_cast<std::uint32_t>(total));
                top = total - half(2u);
                g.cycles(3);
            }
            g.write16(base + 6u, static_cast<std::uint16_t>(top));
            g.cycles(1);
        }
        cursor = half(4u);
        const std::int32_t top = half(6u);
        g.cycles(5);
        if (cursor < top) {
            li(c, a2, static_cast<std::uint32_t>(cursor));
            li(c, a0, static_cast<std::uint32_t>(top));
            g.cycles(2);
            g.write16(base + 6u, static_cast<std::uint16_t>(cursor));
            co_await g.loop(0x0035C88Cu);
        } else {
            const std::int32_t offset = cursor - top;
            li(c, a2, static_cast<std::uint32_t>(offset));
            const bool inside = offset < half(2u);
            li(c, a0, inside ? 1u : 0u);
            g.cycles(5);
            if (!inside) {
                const std::int32_t next = half(6u) + 1;
                li(c, a0, static_cast<std::uint32_t>(next));
                g.write16(base + 6u, static_cast<std::uint16_t>(next));
                g.cycles(3);
            }
        }
    }
    g.cycles(2);
    if (delta < 0) {
        g.write16(base + 4u, static_cast<std::uint16_t>(half(4u) - 1));
        std::int32_t cursor = half(4u);
        li(c, a1, static_cast<std::uint32_t>(cursor));
        g.cycles(6);
        if (cursor < 0) {
            const std::uint32_t wrap = g.read8(base + 8u);
            g.cycles(3);
            std::int32_t value;
            if (wrap != 0u) {
                g.cycles(3);
                value = cursor + half(0u);
            } else {
                value = 0;
                g.cycles(1);
            }
            g.write16(base + 4u, static_cast<std::uint16_t>(value));
            const std::uint32_t wrap_again = g.read8(base + 8u);
            g.cycles(4);
            std::int32_t top;
            if (wrap_again != 0u) {
                const std::int32_t total = half(0u);
                li(c, a1, static_cast<std::uint32_t>(total));
                g.cycles(4);
                top = total - half(2u);
            } else {
                top = 0;
                g.cycles(1);
            }
            g.write16(base + 6u, static_cast<std::uint16_t>(top));
            g.cycles(1);
        }
        cursor = half(4u);
        const std::int32_t top = half(6u);
        li(c, a1, static_cast<std::uint32_t>(cursor));
        g.cycles(5);
        if (cursor < top) {
            li(c, a0, static_cast<std::uint32_t>(top));
            g.cycles(2);
            g.write16(base + 6u, static_cast<std::uint16_t>(cursor));
            co_await g.loop(0x0035C924u);
        } else {
            const std::int32_t offset = cursor - top;
            li(c, a1, static_cast<std::uint32_t>(offset));
            const bool inside = offset < half(2u);
            li(c, a0, inside ? 1u : 0u);
            g.cycles(5);
            if (!inside) {
                const std::int32_t next = half(6u) + 1;
                li(c, a0, static_cast<std::uint32_t>(next));
                g.write16(base + 6u, static_cast<std::uint16_t>(next));
                g.cycles(3);
            }
        }
    }
    const std::uint32_t after = g.read16(base + 4u);
    li(c, a0, after);
    g.cycles(4);
    if (before != after) {
        const std::uint32_t entry_addr = g.read32(base + 32u) + (after << 1);
        li(c, v1, after << 1);
        li(c, v0, entry_addr);
        g.cycles(7);
        co_await g.invoke(0x00142380u, 0x0035C968u, g.read32(base + 28u), static_cast<std::uint32_t>(g.read16(entry_addr)),
                          1u);
        g.cycles(2);
        co_await g.invoke(0x00140900u, 0x0035C970u, g.read32(base + 28u));
        g.cycles(2);
        co_await g.invoke(0x001363C0u, 0x0035C978u);
        g.cycles(2);
        const std::uint64_t game = co_await g.invoke(0x001363C0u, 0x0035C980u);
        g.cycles(5);
        co_await g.invoke(0x001CC8C0u, 0x0035C994u, g.read32(static_cast<std::uint32_t>(game) + juego::banco_sonidos), 1u,
                          127u, 64u);
        g.cycles(2);
        co_await g.loop(0x0035C934u);
    }
    g.cycles(2 + 3);
    co_return c.r[v0].d[0];
}

// FUN_0025FC50: si los 16 bits bajos de a1 no son 0, arma en a0 la parte de +2320: +2328 = a0 + 2320, +80 = a0 + 2320,
// +108 = a0 + 2328, +2140 = a0 + 2360, +2320 = 0x4CA080, +2356 = 0x4CA820, *(+2328) = 0x4CA864, *(+2328) + 4 = a0 +
// 2360 menos ese puntero, byte +2332 = 0, +2348 = 0 y +2352 = 0, y llama a FUN_0013EF40 con a0 + 2360. Despues llama a
// FUN_002605C0 con (a0, 0) y a texture_construct_0014D5C0 con a0 + 612; pone las tablas +608 = 0x4CA180, *(+108) + 28 =
// 0x4CA350, **(+108) = 0x4CA258, +104 = 0x4CA188 y +672 = 0x4CA248, guarda en *(+80) + 4 la distancia de ese puntero a
// a0 + 2128 y llama a FUN_002600A0 con a0 + 676. Llama a construct_array_001020B0 con (a0 + 688, 0x00223550,
// 0x00223500, 80, 12), a color_animation_reset_00223550 con a0 + 1648, +1728, +1808, +1888, +1968 y +2048, al metodo
// +16 de la tabla +608 con a0 y a FUN_0014A380 con (a0 + 2128, 0). Al final pone +608 = 0x4CA3A0, *(+108) + 28 =
// 0x4CA5A4, **(+108) = 0x4CA4AC, +104 = 0x4CA3A8, +672 = 0x4CA468, +2136 = 0x4CA478 y *(+2140) + 16 = 0x4CA5E8, guarda
// en *(+80) + 4 la distancia a a0 + 2320 y en *(+2140) + 20 la distancia a a0 + 2360, y devuelve a0.
Task construct_25fc50(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    const bool build_base = (g.arg(1) & 0xFFFFu) != 0u;
    g.cycles(10);
    if (build_base) {
        g.write32(base + 2328u, base + 2320u);
        g.write32(base + 80u, base + 2320u);
        g.write32(base + 108u, base + 2328u);
        g.write32(base + 2140u, base + 2360u);
        g.write32(base + 2320u, 0x004CA080u);
        g.write32(base + 2356u, 0x004CA820u);
        g.write32(g.read32(base + 2328u), 0x004CA864u);
        const std::uint32_t inner = g.read32(base + 2328u);
        g.write32(inner + 4u, (base + 2360u) - inner);
        g.write8(base + 2332u, 0u);
        g.write32(base + 2348u, 0u);
        g.write32(base + 2352u, 0u);
        li(c, a1, 0x004CA080u);
        li(c, v1, inner);
        li(c, v0, (base + 2360u) - inner);
        g.cycles(24);
        co_await g.invoke(0x0013EF40u, 0x0025FE48u, base + 2360u);
        g.cycles(2);
        co_await g.loop(0x0025FC7Cu);
    } else {
        g.cycles(1);
    }
    g.cycles(3);
    co_await g.invoke(0x002605C0u, 0x0025FC88u, self, 0u);
    g.cycles(2);
    co_await g.invoke(0x0014D5C0u, 0x0025FC90u, base + 612u);
    g.write32(base + 608u, 0x004CA180u);
    g.write32(g.read32(base + 108u) + 28u, 0x004CA350u);
    const std::uint32_t table = g.read32(g.read32(base + 108u));
    g.write32(table, 0x004CA258u);
    g.write32(base + 104u, 0x004CA188u);
    g.write32(base + 672u, 0x004CA248u);
    const std::uint32_t part = g.read32(base + 80u);
    li(c, v1, part);
    li(c, v0, (base + 2128u) - part);
    g.write32(part + 4u, (base + 2128u) - part);
    g.cycles(24);
    co_await g.invoke(0x002600A0u, 0x0025FCF0u, base + 676u, 0x004CA188u, table, 0x004CA258u, 0x004CA350u);
    g.cycles(8);
    co_await g.invoke(0x001020B0u, 0x0025FD10u, base + 688u, 0x00223550u, 0x00223500u, 80u, 12u);
    g.cycles(2);
    co_await g.invoke(0x00223550u, 0x0025FD18u, base + 1648u);
    g.cycles(2);
    co_await g.invoke(0x00223550u, 0x0025FD20u, base + 1728u);
    g.cycles(2);
    co_await g.invoke(0x00223550u, 0x0025FD28u, base + 1808u);
    g.cycles(2);
    co_await g.invoke(0x00223550u, 0x0025FD30u, base + 1888u);
    g.cycles(2);
    co_await g.invoke(0x00223550u, 0x0025FD38u, base + 1968u);
    g.cycles(2);
    co_await g.invoke(0x00223550u, 0x0025FD40u, base + 2048u);
    const std::uint32_t method = g.read32(g.read32(base + 608u) + 16u);
    g.cycles(4);
    co_await g.invoke(method, 0x0025FD50u, self);
    g.cycles(3);
    co_await g.invoke(0x0014A380u, 0x0025FD5Cu, base + 2128u, 0u);
    g.write32(base + 608u, 0x004CA3A0u);
    g.write32(g.read32(base + 108u) + 28u, 0x004CA5A4u);
    const std::uint32_t last_table = g.read32(g.read32(base + 108u));
    g.write32(last_table, 0x004CA4ACu);
    g.write32(base + 104u, 0x004CA3A8u);
    g.write32(base + 672u, 0x004CA468u);
    g.write32(base + 2136u, 0x004CA478u);
    g.write32(g.read32(base + 2140u) + 16u, 0x004CA5E8u);
    const std::uint32_t first = g.read32(base + 80u);
    g.write32(first + 4u, (base + 2320u) - first);
    const std::uint32_t second = g.read32(base + 2140u);
    g.write32(second + 20u, (base + 2360u) - second);
    li(c, t3, 0x004CA5A4u);
    li(c, t2, 0x004CA4ACu);
    li(c, t1, last_table);
    li(c, t0, 0x004CA3A8u);
    li(c, a3, 0x004CA468u);
    li(c, a2, 0x004CA5E8u);
    li(c, a1, first);
    li(c, a0, second);
    li(c, v1, (base + 2360u) - second);
    g.cycles(35 + 6);
    co_return self;
}

// FUN_0035D5F0: con p = palabra +4 de a0: si p no es 0 pone su byte +163 en 1 si la media palabra +104 es 3 y en 0 si
// no. Si el byte +176 de p no es 0 llama al metodo +120 de la tabla +56 de p; si eso no devuelve 0 llama al metodo +28
// de la tabla +208 de las palabras +20 y +24 de a0, al metodo +28 de la tabla +448 con (+24) + 240, al de la tabla +688
// con (+24) + 480 y al metodo +28 de la tabla +208 de la palabra +28. Si no: llama a get_pads_00135C90 y a
// pad_get_held_0013B1E0 con (lo devuelto, -1) (c = 16 bits bajos), a get_pads_00135C90 y a pad_get_repeated_0013B120
// con (lo devuelto, -1) (d = 16 bits bajos), lee la media palabra +168 de p (m) y llama al metodo +156 de la tabla +56
// de p (f12 = lo que deja en f0); si el byte +176 de p no es 0, c y d pasan a 0. Llama al metodo +12 de la tabla +208
// de la palabra +20 con (m, d), de la palabra +24 con (m, c), de la tabla +448 con ((+24) + 240, m, c), de la tabla
// +688 con ((+24) + 480, m, c) y de la tabla +208 de la palabra +28 con (m, d). En los dos casos termina con el metodo
// +32 de la tabla de la palabra +16 de a0, con a0, y devuelve lo que devuelve.
Task update_parts_35d5f0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    const auto method_of = [&](std::uint32_t object, std::uint32_t table, std::uint32_t slot) {
        return g.read32(g.read32(object + table) + slot);
    };
    std::uint32_t owner = g.read32(base + 4u);
    g.cycles(11);
    if (owner != 0u) {
        const std::uint32_t state = g.read16(owner + 104u);
        li(c, v1, state);
        g.cycles(4);
        if (state == 3u) {
            li(c, v0, 1u);
            g.cycles(3);
            g.write8(owner + 163u, 1u);
        } else {
            li(c, v0, 3u);
            g.write8(owner + 163u, 0u);
            g.cycles(1);
        }
    }
    owner = g.read32(base + 4u);
    li(c, a0, owner);  // el original deja p en a0 (llega asi a get_pads_00135C90)
    const std::uint32_t active = g.read8(owner + 176u);
    li(c, v0, active);
    g.cycles(4);
    if (active != 0u) {
        g.cycles(4);
        const std::uint64_t done = co_await g.invoke(method_of(owner, 56u, 120u), 0x0035D65Cu, owner);
        g.cycles(2);
        if (done != 0u) {
            std::uint32_t part = g.read32(base + 20u);
            g.cycles(5);
            co_await g.invoke(method_of(part, 208u, 28u), 0x0035D678u, part);
            part = g.read32(base + 24u);
            g.cycles(5);
            co_await g.invoke(method_of(part, 208u, 28u), 0x0035D68Cu, part);
            part = g.read32(base + 24u);
            li(c, v0, part);
            g.cycles(5);
            co_await g.invoke(method_of(part, 448u, 28u), 0x0035D6A0u, part + 240u);
            part = g.read32(base + 24u);
            li(c, v0, part);
            g.cycles(5);
            co_await g.invoke(method_of(part, 688u, 28u), 0x0035D6B4u, part + 480u);
            part = g.read32(base + 28u);
            g.cycles(5);
            co_await g.invoke(method_of(part, 208u, 28u), 0x0035D6C8u, part);
            const std::uint32_t holder = g.read32(base + 16u);
            g.cycles(1);
            const std::uint32_t last = g.read32(holder + 32u);
            g.cycles(3);
            co_await g.invoke(last, 0x0035D6D8u, self);
            g.cycles(2 + 7);
            co_return c.r[v0].d[0];
        }
    }
    g.cycles(2);
    const std::uint64_t first = co_await g.invoke(0x00135C90u, 0x0035D6E8u);
    g.cycles(3);
    const std::uint64_t color = (co_await g.invoke(0x0013B1E0u, 0x0035D6F4u, first, 0xFFFFFFFFu)) & 0xFFFFu;
    g.cycles(2);
    const std::uint64_t second = co_await g.invoke(0x00135C90u, 0x0035D6FCu);
    g.cycles(3);
    const std::uint64_t other = (co_await g.invoke(0x0013B120u, 0x0035D708u, second, 0xFFFFFFFFu)) & 0xFFFFu;
    owner = g.read32(base + 4u);
    const std::uint64_t mode = g.read16(owner + 168u);
    g.cycles(6);
    co_await g.invoke(method_of(owner, 56u, 156u), 0x0035D720u, owner);
    const std::uint32_t flag = g.read8(g.read32(base + 4u) + 176u);
    li(c, v0, flag);
    g.cycles(4);
    const std::uint32_t fp20 = c.f[0];
    std::uint64_t c_value = color;
    std::uint64_t d_value = other;
    if (flag != 0u) {
        c_value = 0u;
        d_value = 0u;
        g.cycles(2);
    }
    std::uint32_t part = g.read32(base + 20u);
    c.f[12] = fp20;
    g.cycles(7);
    co_await g.invoke(method_of(part, 208u, 12u), 0x0035D754u, part, mode, d_value);
    part = g.read32(base + 24u);
    c.f[12] = fp20;
    g.cycles(8);
    co_await g.invoke(method_of(part, 208u, 12u), 0x0035D774u, part, mode, c_value);
    part = g.read32(base + 24u);
    li(c, v0, part);
    c.f[12] = fp20;
    g.cycles(8);
    co_await g.invoke(method_of(part, 448u, 12u), 0x0035D794u, part + 240u, mode, c_value);
    part = g.read32(base + 24u);
    li(c, v0, part);
    c.f[12] = fp20;
    g.cycles(8);
    co_await g.invoke(method_of(part, 688u, 12u), 0x0035D7B4u, part + 480u, mode, c_value);
    part = g.read32(base + 28u);
    c.f[12] = fp20;
    g.cycles(7);
    co_await g.invoke(method_of(part, 208u, 12u), 0x0035D7D0u, part, mode, d_value);
    g.cycles(2);
    const std::uint32_t holder = g.read32(base + 16u);
    co_await g.loop(0x0035D6CCu);
    const std::uint32_t last = g.read32(holder + 32u);
    g.cycles(3);
    co_await g.invoke(last, 0x0035D6D8u, self);
    g.cycles(2 + 7);
    co_return c.r[v0].d[0];
}

// FUN_0037F7D0: crea un elemento y lo pasa a FUN_003BD5D0 con (a0, elemento); devuelve 1. Con a1 = 0: pide 112 bytes a
// operator_new (operator_new_00100590) y, si no es 0, llama a task_construct_00136ED0 con (elemento, 1536) y pone las
// tablas +56/+20/+36 en 0x4C36C0/0x4C36C8/0x4C36D4, despues 0x4CF160/0x4CF168/0x4CF174 (con +60 = 0 de 16 bits y +64,
// +68, +72 en 0), despues 0x4CF100/0x4CF108/0x4CF114 y por ultimo 0x4CF840/0x4CF848/0x4CF854, con +76 = 0 de 16 bits,
// +80, +96, +100 y +104 en 0 y +108 en -1; despues (aunque sea 0) guarda 2 en la media palabra +76. Con a1 distinto de
// 0 y a2 = 0: pide 104 bytes y, si no es 0, llama a FUN_00385CE0 con el y pone +56/+20/+36 en
// 0x4CF250/0x4CF258/0x4CF264, el byte +88 en 0, +92 en 0, +96 en 87 y +100 en 0. Con a2 = 1: pide 96 bytes y, si no es
// 0, llama a FUN_003862A0 con el y pone +56/+20/+36 en 0x4CF630/0x4CF638/0x4CF644, +88 en 255 y +92 en 0. Con otro a2
// no crea nada.
Task create_item_37f7d0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t kind = g.arg(1);
    const std::uint64_t variant = g.arg(2);
    g.cycles(7);
    if (kind != 0u) {
        g.cycles(2);
        if (variant != 0u) {
            li(c, v0, 1u);
            g.cycles(3);
            if (variant == 1u) {
                g.cycles(2);
                const std::uint64_t made = co_await g.invoke(0x00100590u, 0x0037F808u, 96u);
                g.cycles(2);
                if (made != 0u) {
                    const std::uint32_t item = static_cast<std::uint32_t>(made);
                    g.cycles(2);
                    co_await g.invoke(0x003862A0u, 0x0037F818u, made);
                    g.write32(item + 56u, 0x004CF630u);
                    g.write32(item + 20u, 0x004CF638u);
                    g.write32(item + 36u, 0x004CF644u);
                    g.write32(item + 88u, 255u);
                    g.write32(item + 92u, 0u);
                    li(c, v1, 0x004CF644u);
                    li(c, v0, 255u);
                    g.cycles(12);
                }
                g.cycles(3);
                co_await g.invoke(0x003BD5D0u, 0x0037F854u, self, made);
            }
            g.cycles(2 + 6);
            co_return 1u;
        }
        g.cycles(2);
        const std::uint64_t made = co_await g.invoke(0x00100590u, 0x0037F864u, 104u);
        g.cycles(2);
        if (made != 0u) {
            const std::uint32_t item = static_cast<std::uint32_t>(made);
            g.cycles(2);
            co_await g.invoke(0x00385CE0u, 0x0037F874u, made);
            g.write32(item + 56u, 0x004CF250u);
            g.write32(item + 20u, 0x004CF258u);
            g.write32(item + 36u, 0x004CF264u);
            g.write8(item + 88u, 0u);
            g.write32(item + 92u, 0u);
            g.write32(item + 96u, 87u);
            g.write32(item + 100u, 0u);
            li(c, v1, 0x004CF264u);
            li(c, v0, 87u);
            g.cycles(14);
        }
        g.cycles(3);
        co_await g.invoke(0x003BD5D0u, 0x0037F8B8u, self, made);
        g.cycles(2);
        co_await g.loop(0x0037F854u);
        g.cycles(2);
    } else {
        g.cycles(3);
        const std::uint64_t made = co_await g.invoke(0x00100590u, 0x0037F8CCu, 112u);
        const std::uint32_t item = static_cast<std::uint32_t>(made);
        g.cycles(2);
        if (made != 0u) {
            g.cycles(3);
            co_await g.invoke(0x00136ED0u, 0x0037F8E0u, made, 1536u);
            g.write32(item + 56u, 0x004C36C0u);
            g.write32(item + 20u, 0x004C36C8u);
            g.write32(item + 36u, 0x004C36D4u);
            g.write16(item + 60u, 0u);
            g.write32(item + 56u, 0x004CF160u);
            g.write32(item + 20u, 0x004CF168u);
            g.write32(item + 36u, 0x004CF174u);
            g.write32(item + 64u, 0u);
            g.write32(item + 68u, 0u);
            g.write32(item + 72u, 0u);
            g.write32(item + 56u, 0x004CF100u);
            g.write32(item + 20u, 0x004CF108u);
            g.write32(item + 36u, 0x004CF114u);
            g.write32(item + 56u, 0x004CF840u);
            g.write32(item + 20u, 0x004CF848u);
            g.write32(item + 36u, 0x004CF854u);
            g.write16(item + 76u, 0u);
            g.write32(item + 80u, 0u);
            g.write32(item + 96u, 0u);
            g.write32(item + 100u, 0u);
            g.write32(item + 104u, 0u);
            g.write32(item + 108u, 0xFFFFFFFFu);
            li(c, v1, 0x004CF854u);
            li(c, v0, 0xFFFFFFFFu);
            li(c, a3, 0x004CF108u);
            li(c, a2, 0x004CF114u);
            g.cycles(47);
        }
        g.cycles(4);
        g.write16(item + 76u, 2u);
        co_await g.invoke(0x003BD5D0u, 0x0037F9ACu, self, made);
        g.cycles(2);
        co_await g.loop(0x0037F854u);
        g.cycles(2);
    }
    g.cycles(6);
    co_return 1u;
}


// FUN_003BE020: abre el lector de pila sp + 144 con file_request_construct_00154D40 y FUN_00153FE0(lector, a2). Crea
// con operator_new_00100590 (328) + FUN_001DB240 un objeto que guarda en a0 + 60 y llama a
// particles2d_construct_001DB070(objeto, *(sp + 168) + **(sp + 164), a1) con f12 = 5.0. Crea con
// operator_new_00100590(64) + texture_construct_0014D5C0 otro que guarda en a0 + 68 y llama a FUN_0014CD50(objeto, *(sp
// + 168) + *(*(sp + 164) + 4), a1, -1, 0). Con h = media palabra +52 y w = media palabra +54 de ese objeto, crea con
// operator_new_00100590(384) + sprite_construct_0014C240(p, 1) una pieza en a0 + 64, llama al metodo +20 de su tabla
// +8, guarda a0 + 68 en pieza + 160, llama a sprite_set_position_0014C5C0(pieza, {0, 0, 0, 1.0}) y a FUN_0015F010(pieza
// + 192) con f12 = 1.0, escribe 2.0 * h, 2.0 * w, 0, 0, h y w en pieza + 164..+184, llama a FUN_0014C6E0(pieza), al
// metodo +36 y a FUN_001373A0(FUN_00137920(), a0), y cierra el lector con FUN_00154110 y
// file_request_destruct_00154CD0(lector, 0).
Task build_window_3be020(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t size_arg = g.arg(1);
    const std::uint64_t source = g.arg(2);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    const std::uint32_t frame = c.r[sp].w[0];
    const std::uint32_t table = 0x004C0000u - 22960u;
    g.cycles(15);
    co_await g.invoke(0x00154D40u, 0x003BE05Cu, frame + 144u);
    li(c, v0, table);
    g.write32(frame + 160u, table);
    g.write32(frame + 164u, 0u);
    g.write32(frame + 168u, 0u);
    g.write32(frame + 172u, 0u);
    g.write16(frame + 176u, 0u);
    g.cycles(12);
    g.write16(frame + 178u, 0u);
    co_await g.invoke(0x00153FE0u, 0x003BE08Cu, frame + 144u, source);
    g.cycles(2);
    co_await g.invoke(0x00100590u, 0x003BE094u, 328u);
    g.cycles(2);
    const std::uint64_t shape = c.r[v0].d[0];
    if (shape != 0u) {
        g.cycles(2);
        co_await g.invoke(0x001DB240u, 0x003BE0A4u, shape);
    }
    g.write32(base + 60u, static_cast<std::uint32_t>(shape));
    li(c, v1, g.read32(frame + 164u));
    li(c, v0, g.read32(c.r[v1].w[0]));
    c.f[12] = 0x40A00000u;
    g.cycles(12);
    co_await g.invoke(0x001DB070u, 0x003BE0D4u, g.read32(base + 60u), g.read32(frame + 168u) + c.r[v0].w[0], size_arg);
    g.cycles(2);
    co_await g.invoke(0x00100590u, 0x003BE0DCu, 64u);
    g.cycles(2);
    const std::uint64_t box = c.r[v0].d[0];
    if (box != 0u) {
        g.cycles(2);
        co_await g.invoke(0x0014D5C0u, 0x003BE0ECu, box);
    }
    g.write32(base + 68u, static_cast<std::uint32_t>(box));
    li(c, v1, g.read32(g.read32(frame + 164u) + 4u));
    li(c, v0, g.read32(frame + 168u));
    g.cycles(10);
    co_await g.invoke(0x0014CD50u, 0x003BE114u, g.read32(base + 68u), c.r[v0].w[0] + c.r[v1].w[0], size_arg, 0xFFFFFFFFu,
                      0ull);
    li(c, a0, g.read32(base + 68u));
    const std::uint32_t height = g.read16(c.r[a0].w[0] + 52u);
    c.r[v0].d[0] = height;
    c.f[0] = height;
    g.cycles(7);
    const std::uint32_t fh = fp::cvt_s_w(height);
    const std::uint32_t width = g.read16(c.r[a0].w[0] + 54u);
    c.r[v0].d[0] = width;
    c.f[0] = width;
    g.cycles(6);
    const std::uint32_t fw = fp::cvt_s_w(width);
    g.cycles(2);
    co_await g.invoke(0x00100590u, 0x003BE188u, 384u);
    g.cycles(2);
    const std::uint64_t piece = c.r[v0].d[0];
    if (piece != 0u) {
        g.cycles(3);
        co_await g.invoke(0x0014C240u, 0x003BE19Cu, piece, 1u);
    }
    g.write32(base + 64u, static_cast<std::uint32_t>(piece));
    std::uint32_t part = g.read32(base + 64u);
    g.cycles(6);
    co_await g.invoke(g.read32(g.read32(part + 8u) + 20u), 0x003BE1B4u, part);
    li(c, a0, g.read32(base + 68u));
    li(c, v0, 0x3F800000u);
    li(c, v1, g.read32(base + 64u));
    g.write32(c.r[v1].w[0] + 160u, c.r[a0].w[0]);
    g.write32(frame + 140u, 0x3F800000u);
    g.write32(frame + 128u, 0u);
    g.write32(frame + 132u, 0u);
    g.write32(frame + 136u, 0u);
    g.cycles(11);
    co_await g.invoke(0x0014C5C0u, 0x003BE1E0u, g.read32(base + 64u), frame + 128u);
    li(c, v1, g.read32(base + 64u));
    li(c, v0, 0x3F800000u);
    c.f[12] = 0x3F800000u;
    g.cycles(5);
    co_await g.invoke(0x0015F010u, 0x003BE1F4u, c.r[v1].w[0] + 192u);
    li(c, v1, 0x40000000u);
    c.f[0] = fp::ee::mul(c.fcr31, 0x40000000u, fh);
    g.write32(g.read32(base + 64u) + 164u, c.f[0]);
    c.f[0] = fp::ee::mul(c.fcr31, 0x40000000u, fw);
    g.write32(g.read32(base + 64u) + 168u, c.f[0]);
    g.write32(g.read32(base + 64u) + 172u, 0u);
    g.write32(g.read32(base + 64u) + 176u, 0u);
    g.write32(g.read32(base + 64u) + 180u, fh);
    g.write32(g.read32(base + 64u) + 184u, fw);
    li(c, v0, g.read32(base + 64u));
    g.cycles(19);
    co_await g.invoke(0x0014C6E0u, 0x003BE240u, g.read32(base + 64u));
    part = g.read32(base + 64u);
    g.cycles(5);
    co_await g.invoke(g.read32(g.read32(part + 8u) + 36u), 0x003BE254u, part);
    g.cycles(2);
    co_await g.invoke(0x00137920u, 0x003BE25Cu);
    g.cycles(3);
    co_await g.invoke(0x001373A0u, 0x003BE268u, c.r[v0].d[0], self);
    li(c, v0, table);
    g.cycles(6);
    g.write32(frame + 160u, table);
    co_await g.invoke(0x00154110u, 0x003BE288u, frame + 144u);
    g.cycles(3);
    co_await g.invoke(0x00154CD0u, 0x003BE294u, frame + 144u, 0ull);
    g.cycles(2);
    co_await g.loop(0x003BE270u);
    g.cycles(12);
    co_return c.r[v0].d[0];
}

// FUN_00382660: segun la media palabra de a0 (con o = objeto en gp - 28596):
// 3: si screen_fade_is_done_00188A10(*(o + 68)) no es 0 llama a FUN_00136940(a0).
// 2: con r = juego::reproductor_flujos de get_game_001363C0 (que llama dos veces) e i = *(o + 92), sale si i >= 0 y el
// byte bajo de FUN_001CF190(*(r + 4) + 40 * i) no es 0; si no, con i de nuevo y i >= 0 llama a FUN_001CE930(r, i) con
// f12 = 1.0 y a FUN_001CF5B0(*(r + 4) + 40 * i, 0) con f12 = 0; despues avanza.
// 1: avanza solo si *(o + 96) vale 2.
// 0: si *(o + 92) vale -1 guarda alli stream_player_play_file_001CEAA0(r, 87); llama a
// holiday_load_textures_003870B0(o) y avanza.
// Avanzar es sumar 1 a la media palabra de a0 y escribir 0 en la media palabra a0 + 60.
Task step_state_382660(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    const std::uint32_t global = c.r[gp].w[0] - 28596u;
    const std::uint32_t state = g.read16(base);
    li(c, v1, 3u);
    c.r[a1].d[0] = state;
    g.cycles(9);
    if (state == 3u) {
        li(c, v0, g.read32(global));
        g.cycles(3);
        co_await g.invoke(0x00188A10u, 0x003827B0u, g.read32(c.r[v0].w[0] + 68u));
        g.cycles(2);
        if (c.r[v0].d[0] == 0u) {
            g.cycles(6);
            co_return c.r[v0].d[0];
        }
        g.cycles(2);
        co_await g.invoke(0x00136940u, 0x003827C0u, self);
        g.cycles(7);
        co_return c.r[v0].d[0];
    }
    li(c, a0, 2u);
    g.cycles(3);
    if (state == 2u) {
        g.cycles(2);
        co_await g.invoke(0x001363C0u, 0x0038272Cu);
        g.cycles(2);
        co_await g.invoke(0x001363C0u, 0x00382734u);
        li(c, v1, g.read32(global));
        const std::uint32_t index = g.read32(c.r[v1].w[0] + 92u);
        li(c, a0, index);
        g.cycles(4);
        li(c, a1, g.read32(c.r[v0].w[0] + juego::reproductor_flujos));
        if (static_cast<std::int32_t>(index) >= 0) {
            li(c, v0, g.read32(c.r[a1].w[0] + 4u));
            li(c, v1, index * 40u);
            g.cycles(6);
            co_await g.invoke(0x001CF190u, 0x0038275Cu, c.r[v0].w[0] + c.r[v1].w[0]);
            g.cycles(2);
            c.r[v1].d[0] = c.r[v0].d[0];
        } else {
            c.r[v1].d[0] = 0u;
            g.cycles(1);
        }
        c.r[v1].d[0] &= 255u;
        g.cycles(3);
        if (c.r[v1].d[0] != 0u) {
            g.cycles(6);
            co_return c.r[v0].d[0];
        }
        li(c, v0, g.read32(global));
        g.cycles(3);
        const std::uint64_t slot = word(g.read32(c.r[v0].w[0] + 92u));
        co_await g.invoke(0x001363C0u, 0x00382780u);
        g.cycles(2);
        co_await g.invoke(0x001363C0u, 0x00382788u);
        g.cycles(2);
        const std::uint64_t streams = word(g.read32(c.r[v0].w[0] + juego::reproductor_flujos));
        if (static_cast<std::int64_t>(slot) >= 0) {
            li(c, v0, 0x3F800000u);
            c.f[12] = 0x3F800000u;
            g.cycles(5);
            co_await g.invoke(0x001CE930u, 0x003827DCu, streams, slot);
            li(c, v0, g.read32(static_cast<std::uint32_t>(streams) + 4u));
            li(c, v1, static_cast<std::uint32_t>(slot) * 40u);
            c.f[12] = 0u;
            g.cycles(8);
            co_await g.invoke(0x001CF5B0u, 0x003827FCu, c.r[v0].w[0] + c.r[v1].w[0], 0ull);
            g.cycles(2);
            co_await g.loop(0x00382794u);
        } else {
            g.cycles(1);
        }
        li(c, v1, g.read16(base) + 1u);
        g.write16(base, static_cast<std::uint16_t>(c.r[v1].w[0]));
        g.cycles(4);
        g.write16(base + 60u, 0u);
        g.cycles(7);
        co_return c.r[v0].d[0];
    }
    li(c, v1, 1u);
    g.cycles(3);
    if (state == 1u) {
        li(c, v1, g.read32(g.read32(global) + 96u));
        g.cycles(4);
        if (c.r[v1].d[0] != 2u) {
            g.cycles(6);
            co_return c.r[v0].d[0];
        }
    } else {
        g.cycles(2);
        if (state != 0u) {
            g.cycles(2);
            g.cycles(7);
            co_return c.r[v0].d[0];
        }
        li(c, v1, g.read32(g.read32(global) + 92u));
        li(c, v0, 0xFFFFFFFFu);
        g.cycles(5);
        if (c.r[v1].w[0] == 0xFFFFFFFFu) {
            g.cycles(2);
            co_await g.invoke(0x001363C0u, 0x003826C8u);
            g.cycles(2);
            co_await g.invoke(0x001363C0u, 0x003826D0u);
            g.cycles(3);
            co_await g.invoke(0x001CEAA0u, 0x003826DCu, g.read32(c.r[v0].w[0] + juego::reproductor_flujos), 87u);
            li(c, v1, g.read32(global));
            g.write32(c.r[v1].w[0] + 92u, c.r[v0].w[0]);
            g.cycles(2);
        }
        g.cycles(2);
        co_await g.invoke(0x003870B0u, 0x003826ECu, g.read32(global));
    }
    li(c, v1, g.read16(base) + 1u);
    g.write16(base, static_cast<std::uint16_t>(c.r[v1].w[0]));
    g.cycles(5);
    g.write16(base + 60u, 0u);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_003BCF80: con k = 60.0 / video_mode_frames_per_second_00352790() (f0) y b = los 16 bits bajos de
// pad_get_pressed_0013B180(get_pads_00135C90(), -1), cuenta n = cuantos de los bits 16, 64, 128, 32, 4096, 16384,
// 32768, 8192, 1024, 256, 2048 y 512 estan en b. Con s = *(0x004809F0 + 4 * n) y d = *0x005116E4 suma k * (3.0 * s) * d
// a la palabra *a0 y luego k * (0.015 * *a0) * d a *(a0 + 4) (0.015 es 0x3C75C28F), y deja las dos palabras en [0,
// 4.0].
Task step_pointer_3bcf80(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    g.cycles(7);
    co_await g.invoke(0x00352790u, 0x003BCF9Cu);
    li(c, v0, 0x42700000u);
    const std::uint32_t factor = fp::ee::div(c.fcr31, 0x42700000u, c.f[0]);
    g.cycles(9);
    co_await g.invoke(0x00135C90u, 0x003BCFC0u);
    g.cycles(3);
    co_await g.invoke(0x0013B180u, 0x003BCFCCu, c.r[v0].d[0], 0xFFFFFFFFu);
    const std::uint64_t bits = c.r[v0].d[0] & 65535u;
    c.r[v1].d[0] = bits;
    static constexpr std::uint32_t masks[] = {16u,   64u,    128u, 32u,  4096u, 16384u,
                                              32768u, 8192u, 1024u, 256u, 2048u, 512u};
    std::uint32_t count = 0;
    g.cycles(1);
    for (std::uint32_t i = 0; i < 12u; ++i) {
        const Reg r = i == 11u ? v1 : a0;
        c.r[r].d[0] = bits & masks[i];
        g.cycles(3);
        if (c.r[r].d[0] != 0u) {
            li(c, r, count + 1u);
            count = (count + 1u) & 65535u;
            g.cycles(2);
        }
    }
    li(c, a1, 0x004809F0u + (count << 2));
    const std::uint32_t scale = g.read32(c.r[a1].w[0]);
    const std::uint32_t delta = g.read32(0x005116E4u);
    c.f[0] = g.read32(base);
    c.facc = fp::ee::add(c.fcr31, 0u, c.f[0]);
    c.f[0] = fp::ee::mul(c.fcr31, factor, fp::ee::mul(c.fcr31, 0x40400000u, scale));
    c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[0], delta);
    g.write32(base, c.f[0]);
    const std::uint32_t step = fp::ee::mul(c.fcr31, factor, fp::ee::mul(c.fcr31, 0x3C75C28Fu, g.read32(base)));
    c.f[0] = g.read32(base + 4u);
    c.facc = fp::ee::add(c.fcr31, 0u, c.f[0]);
    c.f[0] = fp::ee::madd(c.fcr31, c.facc, step, g.read32(0x005116E4u));
    g.write32(base + 4u, c.f[0]);
    li(c, a0, 0x3C75C28Fu);
    li(c, v1, 0x00510000u);
    c.f[0] = g.read32(base);
    fpu_compare(c, fp::key(c.f[0]) < fp::key(0u));
    g.cycles(34);
    if ((c.fcr31 & kFpuCondition) != 0) {
        g.cycles(2);
        g.write32(base, 0u);
        co_await g.loop(0x003BD148u);
    }
    li(c, v1, 0x40800000u);
    c.f[0] = 0x40800000u;
    fpu_compare(c, fp::key(g.read32(base)) <= fp::key(c.f[0]));
    g.cycles(7);
    if ((c.fcr31 & kFpuCondition) == 0) {
        g.cycles(2);
        g.write32(base, c.f[0]);
        co_await g.loop(0x003BD164u);
    }
    c.f[0] = 0u;
    fpu_compare(c, fp::key(g.read32(base + 4u)) < fp::key(c.f[0]));
    g.cycles(6);
    if ((c.fcr31 & kFpuCondition) != 0) {
        g.cycles(2);
        g.write32(base + 4u, c.f[0]);
        co_await g.loop(0x003BD17Cu);
    }
    li(c, v1, 0x40800000u);
    c.f[0] = 0x40800000u;
    fpu_compare(c, fp::key(g.read32(base + 4u)) < fp::key(c.f[0]));
    g.cycles(7);
    if ((c.fcr31 & kFpuCondition) == 0) {
        g.cycles(2);
        g.write32(base + 4u, c.f[0]);
        co_await g.loop(0x003BD198u);
    }
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_003C2C80: recibe ocho argumentos (a0..a3, t0..t3). Llama a FUN_002579D0(a0, t0, t1, a2, 1,
// FUN_0025CB70(*get_game_001363C0(), a3), t3), al metodo +128 de la tabla a0 + 56 con {0, 0, 10.0 + *0x0046F2A8, 1.0},
// al +144 con {0, 0} y FUN_00256A00(a0, (t2 & 0xFFFF) + 1), y al +168 con {0, 32.0}. Crea con operator_new_00100590(64)
// + texture_construct_0014D5C0 un objeto en a0 + 192 y llama a FUN_0014CD50(objeto, FUN_0025CB30(*get_game_001363C0(),
// 8), *(FUN_0025A140(a0) + 72), -1, 0). Crea con operator_new_00100590(384) + sprite_construct_0014C240(p, 1) una pieza
// en a0 + 188, llama al metodo +20 de su tabla +8, guarda el objeto en pieza + 160, 0 en +172, 24.0 en +176 si a1 &
// 0xFFFF no es 0 (si no 0), y con h = media palabra +52 y w = media palabra +54 del objeto escribe h en +180 y +164,
// *(pieza + 176) + (w >> 1) en +184 y w >> 1 en +168. Termina con FUN_0015F010(pieza + 192) con f12 = 0 y el metodo
// +36.
Task build_entry_3c2c80(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t flag = g.arg(1);
    const std::uint64_t arg2 = g.arg(2);
    const std::uint64_t arg3 = g.arg(3);
    const std::uint64_t arg4 = g.arg(4);
    const std::uint64_t arg5 = g.arg(5);
    const std::uint64_t arg6 = g.arg(6);
    const std::uint64_t arg7 = g.arg(7);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    const std::uint32_t frame = c.r[sp].w[0];
    g.cycles(19);
    co_await g.invoke(0x001363C0u, 0x003C2CCCu);
    g.cycles(3);
    co_await g.invoke(0x0025CB70u, 0x003C2CD8u, g.read32(c.r[v0].w[0]), arg3);
    g.cycles(8);
    co_await g.invoke(0x002579D0u, 0x003C2CF8u, self, arg4, arg5, arg2, 1u, c.r[v0].d[0], arg7);
    li(c, v1, 0x3F800000u);
    li(c, v0, 0x00470000u);
    g.write32(frame + 144u, 0u);
    g.write32(frame + 148u, 0u);
    g.write32(frame + 156u, 0x3F800000u);
    c.f[0] = fp::ee::add(c.fcr31, 0x41200000u, g.read32(0x0046F2A8u));
    g.write32(frame + 152u, c.f[0]);
    g.cycles(15);
    co_await g.invoke(g.read32(g.read32(base + 56u) + 128u), 0x003C2D34u, self, frame + 144u);
    g.write32(frame + 168u, 0u);
    g.write32(frame + 172u, 0u);
    g.cycles(7);
    co_await g.invoke(g.read32(g.read32(base + 56u) + 144u), 0x003C2D50u, self, frame + 168u);
    li(c, v0, static_cast<std::uint32_t>(arg6 & 65535u) + 1u);
    g.cycles(5);
    co_await g.invoke(0x00256A00u, 0x003C2D64u, self, c.r[v0].d[0] & 65535u);
    li(c, v0, 0x42000000u);
    g.write32(frame + 160u, 0u);
    g.write32(frame + 164u, 0x42000000u);
    g.cycles(8);
    co_await g.invoke(g.read32(g.read32(base + 56u) + 168u), 0x003C2D84u, self, frame + 160u);
    g.cycles(2);
    co_await g.invoke(0x00100590u, 0x003C2D8Cu, 64u);
    g.cycles(2);
    const std::uint64_t box = c.r[v0].d[0];
    if (box != 0u) {
        g.cycles(2);
        co_await g.invoke(0x0014D5C0u, 0x003C2D9Cu, box);
    }
    g.cycles(3);
    g.write32(base + 192u, static_cast<std::uint32_t>(box));
    co_await g.invoke(0x0025A140u, 0x003C2DA8u, self);
    g.cycles(2);
    const std::uint64_t value = word(g.read32(c.r[v0].w[0] + 72u));
    co_await g.invoke(0x001363C0u, 0x003C2DB0u);
    g.cycles(3);
    co_await g.invoke(0x0025CB30u, 0x003C2DBCu, g.read32(c.r[v0].w[0]), 8u);
    g.cycles(6);
    co_await g.invoke(0x0014CD50u, 0x003C2DD4u, g.read32(base + 192u), c.r[v0].d[0], value, 0xFFFFFFFFu, 0ull);
    g.cycles(2);
    co_await g.invoke(0x00100590u, 0x003C2DDCu, 384u);
    g.cycles(2);
    const std::uint64_t made = c.r[v0].d[0];
    if (made != 0u) {
        g.cycles(3);
        co_await g.invoke(0x0014C240u, 0x003C2DF0u, made, 1u);
    }
    g.write32(base + 188u, static_cast<std::uint32_t>(made));
    const std::uint32_t piece = g.read32(base + 188u);
    g.cycles(6);
    co_await g.invoke(g.read32(g.read32(piece + 8u) + 20u), 0x003C2E08u, piece);
    li(c, v1, g.read32(base + 192u));
    c.r[v0].d[0] = flag & 65535u;
    c.f[0] = 0u;
    g.write32(piece + 160u, c.r[v1].w[0]);
    g.cycles(6);
    g.write32(piece + 172u, 0u);
    if (c.r[v0].d[0] == 0u) {
        g.cycles(2);
        g.write32(piece + 176u, 0u);
    } else {
        li(c, v0, 0x41C00000u);
        g.write32(piece + 176u, 0x41C00000u);
        g.cycles(2);
    }
    std::uint32_t height = g.read16(g.read32(base + 192u) + 52u);
    c.r[v0].d[0] = height;
    g.cycles(7);
    c.f[0] = fp::cvt_s_w(height);
    g.write32(piece + 180u, c.f[0]);
    std::uint32_t half = g.read16(g.read32(base + 192u) + 54u) >> 1;
    li(c, v0, half);
    c.f[0] = fp::ee::add(c.fcr31, g.read32(piece + 176u), fp::cvt_s_w(half));
    g.write32(piece + 184u, c.f[0]);
    height = g.read16(g.read32(base + 192u) + 52u);
    c.r[v0].d[0] = height;
    g.cycles(17);
    c.f[0] = fp::cvt_s_w(height);
    g.write32(piece + 164u, c.f[0]);
    c.f[12] = 0u;
    half = g.read16(g.read32(base + 192u) + 54u) >> 1;
    li(c, v0, half);
    c.f[0] = fp::cvt_s_w(half);
    g.cycles(11);
    g.write32(piece + 168u, c.f[0]);
    co_await g.invoke(0x0015F010u, 0x003C2EF4u, piece + 192u);
    g.cycles(4);
    co_await g.invoke(g.read32(g.read32(piece + 8u) + 36u), 0x003C2F04u, piece);
    g.cycles(11);
    co_return c.r[v0].d[0];
}

// FUN_0037C860: segun la media palabra de a0:
// 0: llama a FUN_00384E80, crea con operator_new_00100590(104) + FUN_00387170 un objeto en a0 + 64, llama a
// holiday_load_textures_003870B0(objeto), lo guarda tambien en gp - 28596, crea con operator_new_00100590(64) +
// FUN_003BD7A0 otro en a0 + 60 y avanza.
// 1: si *(*(a0 + 64) + 96) vale 2, crea con operator_new_00100590(88) + task_construct_00136ED0(p, 1536) un objeto con
// tablas finales +56 = 0x004CF8A0, +20 = 0x004CF8A8 y +36 = 0x004CF8B4, media palabra +60 = 0, +64..+80 = 0 y +84 = -1,
// llama a FUN_003BD740(*(a0 + 60), objeto) y avanza.
// 2: si *(*(a0 + 60) + 48) vale 4, escribe 3 en *(a0 + 64) + 96 y 0 en la media palabra *(a0 + 64), y avanza.
// 3: si *(*(a0 + 64) + 48) vale 4, borra gp - 28596, llama al metodo +44 de la tabla +56 con 1 sobre *(a0 + 60) y *(a0
// + 64) si no son 0, los borra y llama a FUN_00136940(a0).
// Avanzar es sumar 1 a la media palabra de a0.
Task step_state_37c860(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    const std::uint32_t global = c.r[gp].w[0] - 28596u;
    const std::uint32_t state = g.read16(base);
    li(c, a1, 3u);
    c.r[a2].d[0] = state;
    g.cycles(8);
    if (state == 3u) {
        li(c, v1, 4u);
        li(c, a0, g.read32(g.read32(base + 64u) + 48u));
        g.cycles(5);
        if (c.r[a0].w[0] != 4u) {
            g.cycles(5);
            co_return c.r[v0].d[0];
        }
        g.write32(global, 0u);
        for (const std::uint32_t offset : {60u, 64u}) {
            li(c, a0, g.read32(base + offset));
            g.cycles(4);
            if (c.r[a0].d[0] != 0u) {
                const std::uint32_t object = c.r[a0].w[0];
                g.cycles(4);
                co_await g.invoke(g.read32(g.read32(object + 56u) + 44u), offset == 60u ? 0x0037CA5Cu : 0x0037CA7Cu, object,
                                  1u);
            }
            if (offset == 60u) g.write32(base + 60u, 0u);
        }
        g.cycles(3);
        g.write32(base + 64u, 0u);
        co_await g.invoke(0x00136940u, 0x0037CA88u, self);
        g.cycles(6);
        co_return c.r[v0].d[0];
    }
    li(c, a0, 2u);
    g.cycles(3);
    if (state == 2u) {
        li(c, v1, 4u);
        li(c, a0, g.read32(g.read32(base + 60u) + 48u));
        g.cycles(5);
        if (c.r[a0].w[0] != 4u) {
            g.cycles(5);
            co_return c.r[v0].d[0];
        }
        const std::uint32_t item = g.read32(base + 64u);
        g.write32(item + 96u, 3u);
        g.write16(item, 0u);
        li(c, v1, g.read16(base) + 1u);
        g.cycles(7);
        g.write16(base, static_cast<std::uint16_t>(c.r[v1].w[0]));
        g.cycles(6);
        co_return c.r[v0].d[0];
    }
    li(c, v1, 1u);
    g.cycles(3);
    if (state == 1u) {
        li(c, v1, g.read32(g.read32(base + 64u) + 96u));
        g.cycles(4);
        if (c.r[v1].w[0] != 2u) {
            g.cycles(5);
            co_return c.r[v0].d[0];
        }
        g.cycles(2);
        co_await g.invoke(0x00100590u, 0x0037C918u, 88u);
        g.cycles(2);
        const std::uint64_t made = c.r[v0].d[0];
        if (made != 0u) {
            g.cycles(3);
            co_await g.invoke(0x00136ED0u, 0x0037C92Cu, made, 1536u);
            const std::uint32_t object = static_cast<std::uint32_t>(made);
            g.write16(object + 60u, 0u);
            g.write32(object + 56u, 0x004CF8A0u);
            g.write32(object + 20u, 0x004CF8A8u);
            g.write32(object + 36u, 0x004CF8B4u);
            g.write32(object + 64u, 0u);
            g.write32(object + 68u, 0u);
            g.write32(object + 72u, 0u);
            g.write32(object + 76u, 0u);
            g.write32(object + 80u, 0u);
            g.write32(object + 84u, 0xFFFFFFFFu);
            li(c, v0, 0xFFFFFFFFu);
            li(c, v1, 0x004CF8B4u);
            li(c, a0, 0x004CF8A8u);
            li(c, a1, 0x004CF8A0u);
            li(c, a2, 0x004CF114u);
            li(c, a3, 0x004CF108u);
            g.cycles(44);
        }
        g.cycles(3);
        co_await g.invoke(0x003BD740u, 0x0037C9E8u, g.read32(base + 60u), made);
        li(c, v1, g.read16(base) + 1u);
        g.cycles(4);
        g.write16(base, static_cast<std::uint16_t>(c.r[v1].w[0]));
        g.cycles(6);
        co_return c.r[v0].d[0];
    }
    g.cycles(2);
    if (state != 0u) {
        g.cycles(8);
        co_return c.r[v0].d[0];
    }
    g.cycles(2);
    co_await g.invoke(0x00384E80u, 0x0037C8B0u);
    g.cycles(2);
    co_await g.invoke(0x00100590u, 0x0037C8B8u, 104u);
    g.cycles(2);
    const std::uint64_t item = c.r[v0].d[0];
    if (item != 0u) {
        g.cycles(2);
        co_await g.invoke(0x00387170u, 0x0037C8C8u, item);
    }
    g.write32(base + 64u, static_cast<std::uint32_t>(item));
    g.cycles(3);
    co_await g.invoke(0x003870B0u, 0x0037C8D4u, g.read32(base + 64u));
    li(c, v0, g.read32(base + 64u));
    g.cycles(4);
    g.write32(global, c.r[v0].w[0]);
    co_await g.invoke(0x00100590u, 0x0037C8E4u, 64u);
    g.cycles(2);
    const std::uint64_t list = c.r[v0].d[0];
    if (list != 0u) {
        g.cycles(2);
        co_await g.invoke(0x003BD7A0u, 0x0037CA98u, list);
        g.cycles(2);
        g.write32(base + 60u, static_cast<std::uint32_t>(list));
        co_await g.loop(0x0037C8F0u);
    } else {
        g.write32(base + 60u, 0u);
        g.cycles(1);
    }
    li(c, v1, g.read16(base) + 1u);
    g.cycles(4);
    g.write16(base, static_cast<std::uint16_t>(c.r[v1].w[0]));
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_002B6680: con p = *(a0 + 68), d = *0x00511710 y segun la media palabra de a0:
// 0: suma *(a0 + 88) * d a *(a0 + 80); al llegar a 1.0 lo deja en 1.0 y avanza.
// 1: suma d a *(a0 + 76); al llegar a *(a0 + 84) avanza.
// 2: resta *(a0 + 88) * d de *(a0 + 80); al llegar a 0 lo deja en 0 y avanza.
// 3: llama al metodo +44 de la tabla p + 8, avanza y sigue como 4.
// 4: llama al metodo +24 de la tabla *(*(p + 12) + 16) sobre *(p + 12); si devuelve algo distinto de 0 llama a
// FUN_00136940(a0) y sale.
// Avanzar es sumar 1 a la media palabra de a0 y escribir 0 en la media palabra a0 + 60. Al final llama a FUN_0015F010(p
// + 192) con f12 = *(a0 + 80) y al metodo +36 de la tabla p + 8.
Task step_state_2b6680(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    const std::uint32_t state = g.read16(base);
    const auto advance = [&](std::uint32_t cycles) {
        li(c, v0, g.read16(base) + 1u);
        g.write16(base, static_cast<std::uint16_t>(c.r[v0].w[0]));
        g.cycles(cycles);
        g.write16(base + 60u, 0u);
    };
    c.r[v1].d[0] = state;
    li(c, v0, 4u);
    g.cycles(7);
    bool wait = state == 4u;
    bool direct = false;  // estado sin caso: salta a 0x002B67F0 con p ya leido (un ciclo menos)
    if (state != 4u) {
        li(c, v0, 3u);
        g.cycles(3);
        if (state == 3u) {
            const std::uint32_t part = g.read32(base + 68u);
            li(c, a0, part);
            g.cycles(5);
            co_await g.invoke(g.read32(g.read32(part + 8u) + 44u), 0x002B67ACu, part);
            advance(4);
            wait = true;
        } else {
            li(c, v0, 2u);
            g.cycles(3);
            if (state == 2u) {
                c.f[0] = 0u;
                c.facc = fp::ee::add(c.fcr31, 0u, g.read32(base + 80u));
                const std::uint32_t value =
                    fp::ee::msub(c.fcr31, c.facc, g.read32(base + 88u), g.read32(0x00511710u));
                li(c, v0, 0x00510000u);
                fpu_compare(c, fp::key(value) <= fp::key(c.f[0]));
                g.cycles(11);
                g.write32(base + 80u, value);
                if ((c.fcr31 & kFpuCondition) != 0) {
                    g.write32(base + 80u, 0u);
                    advance(6);
                }
            } else {
                li(c, v0, 1u);
                g.cycles(3);
                if (state == 1u) {
                    const std::uint32_t value =
                        fp::ee::add(c.fcr31, g.read32(base + 76u), g.read32(0x00511710u));
                    li(c, v0, 0x00510000u);
                    g.write32(base + 76u, value);
                    c.f[0] = g.read32(base + 84u);
                    fpu_compare(c, fp::key(value) < fp::key(c.f[0]));
                    g.cycles(9);
                    if ((c.fcr31 & kFpuCondition) == 0) advance(5);
                } else {
                    g.cycles(2);
                    if (state != 0u) {
                        g.cycles(2);
                        direct = true;
                    } else {
                        c.facc = fp::ee::add(c.fcr31, 0u, g.read32(base + 80u));
                        const std::uint32_t value =
                            fp::ee::madd(c.fcr31, c.facc, g.read32(base + 88u), g.read32(0x00511710u));
                        li(c, v0, 0x3F800000u);
                        c.f[0] = 0x3F800000u;
                        fpu_compare(c, fp::key(value) < fp::key(c.f[0]));
                        g.cycles(13);
                        g.write32(base + 80u, value);
                        if ((c.fcr31 & kFpuCondition) == 0) {
                            g.write32(base + 80u, 0x3F800000u);
                            advance(6);
                        }
                    }
                }
            }
        }
    }
    if (wait) {
        const std::uint32_t owner = g.read32(g.read32(base + 68u) + 12u);
        li(c, v0, g.read32(base + 68u));
        g.cycles(6);
        co_await g.invoke(g.read32(g.read32(owner + 16u) + 24u), 0x002B67D4u, owner);
        g.cycles(2);
        if (c.r[v0].d[0] != 0u) {
            g.cycles(2);
            co_await g.invoke(0x00136940u, 0x002B67E4u, self);
            g.cycles(5);
            co_return c.r[v0].d[0];
        }
    }
    li(c, v0, g.read32(base + 68u));
    c.f[12] = g.read32(base + 80u);
    g.cycles(direct ? 3 : 4);
    co_await g.invoke(0x0015F010u, 0x002B67FCu, c.r[v0].w[0] + 192u);
    const std::uint32_t part = g.read32(base + 68u);
    g.cycles(5);
    co_await g.invoke(g.read32(g.read32(part + 8u) + 36u), 0x002B6810u, part);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_003823A0: segun la media palabra de a0:
// 0: crea con operator_new_00100590(1824) y scene_player_construct_001BED40(nuevo, a0) un objeto en a0 + 96 y llama a
// scene_player_reset_001BE3B0. Si la media palabra a0 + 80 no es 0xFFFF, crea con operator_new_00100590(592) y
// FUN_00352560 otro en a0 + 100 y llama a FUN_00352390(a0 + 100, media palabra a0 + 80, *(*(a0 + 96) + 140)); si el
// byte bajo del resultado es 1 avanza y sale; si no, llama al metodo +44 de *(a0 + 100) con 1 y deja 0 en a0 + 100.
// Despues llama a scene_player_load_script_001BE290(*(a0 + 96), *(a0 + 76), 0) y pasa a 10.
// 1: si FUN_00352150(*(a0 + 100)) devuelve 0 llama a task_add_child_00137320(a0, *(a0 + 100)) y a
// scene_player_load_script_001BE290(*(a0 + 96), *(a0 + 76), 1) y avanza.
// 2: si *(*(a0 + 96) + 1816) es 0 y la media palabra de *(a0 + 96) es menor que 7 sale; si no, escribe 1 en el byte
// *(a0 + 100) + 578 y avanza.
// 3: cuando la media palabra de *(a0 + 100) llega a 20 escribe 0 en el byte *(a0 + 96) + 1032 y avanza.
// 4: cuando *(*(a0 + 100) + 48) vale 4 llama al metodo +44 de *(a0 + 100) con 1, deja 0 en a0 + 100 y pasa a 10.
// 10: cuando el byte *(*(a0 + 96) + 108) es 0 llama al metodo +44 de *(a0 + 96) con 1, deja 0 en a0 + 96 y pasa a 20.
// 20: si el byte a0 + 85 es 0 llama a FUN_00136940(a0); si no, escribe 4 en a0 + 72 y pasa a 0.
// Avanzar es sumar 1 a la media palabra de a0; cada cambio de estado escribe 0 en la media palabra a0 + 60.
Task step_state_3823a0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    const auto set_state = [&](std::uint32_t value, std::uint32_t cycles) {
        li(c, v1, value);
        g.write16(base, static_cast<std::uint16_t>(value));
        g.cycles(cycles);
        g.write16(base + 60u, 0u);
    };
    const std::uint32_t state = g.read16(base);
    li(c, v1, 20u);
    c.r[a2].d[0] = state;
    g.cycles(8);
    if (state == 20u) {
        c.r[v1].d[0] = g.read8(base + 85u);
        g.cycles(3);
        if (c.r[v1].d[0] == 0u) {
            g.cycles(2);
            co_await g.invoke(0x00136940u, 0x00382638u, self);
            g.cycles(2);
            co_await g.loop(0x00382614u);
        } else {
            li(c, v1, 4u);
            g.write32(base + 72u, 4u);
            g.write16(base, 0u);
            g.write16(base + 60u, 0u);
            g.cycles(4);
        }
        g.cycles(6);
        co_return c.r[v0].d[0];
    }
    li(c, v1, 10u);
    g.cycles(3);
    if (state == 10u) {
        const std::uint32_t list = g.read32(base + 96u);
        li(c, a0, list);
        c.r[v1].d[0] = g.read8(list + 108u);
        g.cycles(4);
        if (c.r[v1].d[0] != 0u) {
            g.cycles(5);
            co_return c.r[v0].d[0];
        }
        g.cycles(2);
        if (list != 0u) {
            g.cycles(4);
            co_await destroy_member(g, word(list), 56u, 44u, 0x003825E4u);
        }
        g.write32(base + 96u, 0u);
        set_state(20u, 5);
        g.cycles(6);
        co_return c.r[v0].d[0];
    }
    li(c, a1, 4u);
    g.cycles(3);
    if (state == 4u) {
        const std::uint32_t item = g.read32(base + 100u);
        li(c, a0, item);
        li(c, v1, g.read32(item + 48u));
        g.cycles(4);
        if (c.r[v1].w[0] != 4u) {
            g.cycles(5);
            co_return c.r[v0].d[0];
        }
        g.cycles(2);
        if (item != 0u) {
            g.cycles(4);
            co_await destroy_member(g, word(item), 56u, 44u, 0x003825A8u);
        }
        g.write32(base + 100u, 0u);
        set_state(10u, 5);
        g.cycles(6);
        co_return c.r[v0].d[0];
    }
    li(c, v1, 3u);
    g.cycles(3);
    if (state == 3u) {
        const std::uint32_t item = g.read32(base + 100u);
        const bool waiting = g.read16(item) < 20u;
        c.r[v1].d[0] = waiting ? 1u : 0u;
        g.cycles(5);
        if (waiting) {
            g.cycles(5);
            co_return c.r[v0].d[0];
        }
        g.write8(g.read32(base + 96u) + 1032u, 0u);
        set_state(state + 1u, 7);
        g.cycles(6);
        co_return c.r[v0].d[0];
    }
    li(c, v1, 2u);
    g.cycles(3);
    if (state == 2u) {
        const std::uint32_t list = g.read32(base + 96u);
        li(c, a0, list);
        c.r[v1].d[0] = g.read32(list + 1816u) == 0u ? 1u : 0u;
        g.cycles(6);
        if (c.r[v1].d[0] != 0u) {
            c.r[v1].d[0] = g.read16(list) < 7u ? 0u : 1u;
            g.cycles(3);
        }
        g.cycles(2);
        if (c.r[v1].d[0] == 0u) {
            g.cycles(5);
            co_return c.r[v0].d[0];
        }
        li(c, a0, 1u);
        g.write8(g.read32(base + 100u) + 578u, 1u);
        set_state(state + 1u, 8);
        g.cycles(6);
        co_return c.r[v0].d[0];
    }
    li(c, v1, 1u);
    g.cycles(3);
    if (state == 1u) {
        g.cycles(2);
        co_await g.invoke(0x00352150u, 0x003824CCu, g.read32(base + 100u));
        g.cycles(2);
        if (c.r[v0].d[0] != 0u) {
            g.cycles(5);
            co_return c.r[v0].d[0];
        }
        g.cycles(3);
        co_await g.invoke(0x00137320u, 0x003824E0u, self, g.read32(base + 100u));
        g.cycles(4);
        co_await g.invoke(0x001BE290u, 0x003824F0u, g.read32(base + 96u), g.read32(base + 76u), 1u);
        set_state(state + 1u, 5);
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
    co_await g.invoke(0x00100590u, 0x00382414u, 1824u);
    g.cycles(2);
    const std::uint64_t list = c.r[v0].d[0];
    if (list != 0u) {
        g.cycles(3);
        co_await g.invoke(0x001BED40u, 0x00382428u, list, self);
    }
    g.write32(base + 96u, static_cast<std::uint32_t>(list));
    g.cycles(3);
    co_await g.invoke(0x001BE3B0u, 0x00382434u, g.read32(base + 96u));
    const std::uint32_t code = g.read16(base + 80u);
    c.r[v1].d[0] = code;
    li(c, v0, 0xFFFFu);
    g.cycles(4);
    if (code != 0xFFFFu) {
        g.cycles(2);
        co_await g.invoke(0x00100590u, 0x0038244Cu, 592u);
        g.cycles(2);
        const std::uint64_t item = c.r[v0].d[0];
        if (item != 0u) {
            g.cycles(2);
            co_await g.invoke(0x00352560u, 0x0038245Cu, item);
        }
        g.write32(base + 100u, static_cast<std::uint32_t>(item));
        li(c, v0, g.read32(base + 96u));
        g.cycles(6);
        co_await g.invoke(0x00352390u, 0x00382474u, g.read32(base + 100u), g.read16(base + 80u),
                          g.read32(c.r[v0].w[0] + 140u));
        c.r[v1].d[0] = c.r[v0].d[0] & 0xFFu;
        li(c, a1, 1u);
        g.cycles(4);
        if (c.r[v1].d[0] == 1u) {
            set_state(g.read16(base) + 1u, 5);
            co_await g.loop(0x00382614u);
            g.cycles(6);
            co_return c.r[v0].d[0];
        }
        const std::uint32_t created = g.read32(base + 100u);
        li(c, a0, created);
        g.cycles(3);
        if (created != 0u) {
            g.cycles(4);
            co_await destroy_member(g, word(created), 56u, 44u, 0x003824A0u);
        }
        g.write32(base + 100u, 0u);
        g.cycles(1);
    }
    g.cycles(4);
    co_await g.invoke(0x001BE290u, 0x003824B4u, g.read32(base + 96u), g.read32(base + 76u), 0u);
    set_state(10u, 4);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_003BCC10: llama a FUN_003BCF80(a0 + 88). Suma a *(a0 + 96) el valor *(a0 + 88) * *0x005116E4 limitado a [0.75,
// 1.5]; si queda negativo lo deja en 0 y si llega a 6.0 le resta 6.0. Con k = 1 si *(a0 + 96) es menor que 3.0 y 0 si
// no, elige la fila n = (16 bits de *(a0 + 92) como entero) * 2 + 1 - k; si n llega a 8 usa n = 6 +
// (*(get_game_001363C0() + 36) & 1). La fila n de la tabla 0x004809B0 tiene cuatro medias palabras x, y, w, h; en o =
// *(a0 + 84) escribe x, y, x + w - 1.0 y y + h - 1.0 en +172..+184 y w, h en +164 y +168, y llama al metodo +36 de la
// tabla o + 8. Despues escribe 420.0 en o + 32, acerca *(o + 36) a 300.0 - 15.0 * *(a0 + 88) con paso 0.0075 si esta
// por encima y 0.05 si no, multiplicado por *0x005116E4, y vuelve a llamar al metodo +36 de la tabla o + 8.
Task update_rect_3bcc10(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    g.cycles(7);
    co_await g.invoke(0x003BCF80u, 0x003BCC2Cu, base + 88u);
    li(c, v0, 0x00510000u);
    li(c, v1, 0x3F400000u);
    std::uint32_t step = fp::ee::mul(c.fcr31, g.read32(base + 88u), g.read32(0x005116E4u));
    c.f[0] = 0x3F400000u;
    fpu_compare(c, fp::key(step) < fp::key(c.f[0]));
    g.cycles(10);
    const std::uint64_t owner = word(g.read32(base + 84u));
    const std::uint32_t object = static_cast<std::uint32_t>(owner);
    if ((c.fcr31 & kFpuCondition) != 0) {
        step = c.f[0];
        g.cycles(1);
    }
    li(c, v0, 0x3FC00000u);
    c.f[0] = 0x3FC00000u;
    fpu_compare(c, fp::key(step) < fp::key(c.f[0]));
    g.cycles(6);
    if ((c.fcr31 & kFpuCondition) == 0) {
        step = c.f[0];
        g.cycles(1);
    }
    const std::uint32_t phase = fp::ee::add(c.fcr31, g.read32(base + 96u), step);
    c.f[0] = 0u;
    fpu_compare(c, fp::key(phase) < fp::key(c.f[0]));
    g.cycles(7);
    g.write32(base + 96u, phase);
    if ((c.fcr31 & kFpuCondition) != 0) {
        g.cycles(2);
        g.write32(base + 96u, 0u);
        co_await g.loop(0x003BCC90u);
    }
    std::uint32_t value = g.read32(base + 96u);
    li(c, v0, 0x40C00000u);
    c.f[0] = 0x40C00000u;
    fpu_compare(c, fp::key(value) < fp::key(c.f[0]));
    g.cycles(7);
    if ((c.fcr31 & kFpuCondition) == 0) {
        c.f[0] = fp::ee::sub(c.fcr31, value, c.f[0]);
        g.cycles(3);
        g.write32(base + 96u, c.f[0]);
        co_await g.loop(0x003BCCACu);
    }
    value = g.read32(base + 96u);
    c.f[0] = 0x40400000u;
    fpu_compare(c, fp::key(value) < fp::key(c.f[0]));
    g.cycles(7);
    li(c, v0, 1u);
    if ((c.fcr31 & kFpuCondition) == 0) {
        c.r[v0].d[0] = 0u;
        g.cycles(1);
    }
    const std::uint32_t pick = g.read32(base + 92u);
    const std::uint64_t half = c.r[v0].d[0] ^ 1u;
    li(c, v0, 0x4F000000u);
    c.f[0] = 0x4F000000u;
    fpu_compare(c, fp::key(c.f[0]) <= fp::key(pick));
    g.cycles(8);
    c.r[a0].d[0] = half & 0xFFu;
    if ((c.fcr31 & kFpuCondition) == 0) {
        c.f[0] = fp::cvt_w_s(pick);
        g.cycles(4);
        c.r[v1].d[0] = c.f[0] & 0xFFFFu;
    } else {
        c.f[0] = fp::cvt_w_s(fp::ee::sub(c.fcr31, pick, c.f[0]));
        li(c, v0, 0x80000000u);
        c.r[v1].d[0] = c.f[0] & 0xFFFFu;
        g.cycles(7);
    }
    std::uint32_t row = ((c.r[v1].w[0] << 1) + c.r[a0].w[0]) & 0xFFFFu;
    c.r[v0].d[0] = row;
    g.cycles(7);
    if (row >= 8u) {
        g.cycles(2);
        co_await g.invoke(0x001363C0u, 0x003BCD3Cu);
        row = ((g.read32(c.r[v0].w[0] + 36u) & 1u) + 6u) & 0xFFFFu;
        c.r[v0].d[0] = row;
        g.cycles(4);
    }
    const std::uint32_t entry = 0x004809B0u + (row << 3);
    const std::uint32_t x = g.read16(entry);
    const std::uint32_t y = g.read16(entry + 2u);
    const std::uint32_t right = (x + g.read16(entry + 4u)) & 0xFFFFu;
    const std::uint32_t bottom = (y + g.read16(entry + 6u)) & 0xFFFFu;
    g.cycles(23);
    g.cycles(3);
    g.write32(object + 172u, fp::cvt_s_w(x));
    g.cycles(2);
    g.cycles(3);
    g.write32(object + 176u, fp::cvt_s_w(y));
    g.cycles(2);
    g.cycles(3);
    li(c, a0, 0x3F800000u);
    g.cycles(6);
    g.write32(object + 180u, fp::ee::sub(c.fcr31, fp::cvt_s_w(right), 0x3F800000u));
    g.cycles(3);
    g.write32(object + 184u, fp::ee::sub(c.fcr31, fp::cvt_s_w(bottom), 0x3F800000u));
    c.r[a3].d[0] = right;
    c.r[a2].d[0] = bottom;
    c.r[a1].d[0] = right;
    li(c, v1, 0x3F800000u);
    li(c, v0, bottom - y);
    g.write32(object + 164u, fp::cvt_s_w(right - x));
    c.f[0] = fp::cvt_s_w(bottom - y);
    g.write32(object + 168u, c.f[0]);
    g.cycles(20);
    co_await g.invoke(g.read32(g.read32(object + 8u) + 36u), 0x003BCEC0u, owner);
    li(c, v1, 0x43D20000u);
    g.write32(object + 32u, 0x43D20000u);
    const std::uint32_t current = g.read32(object + 36u);
    c.facc = fp::ee::add(c.fcr31, 0u, 0x43960000u);
    const std::uint32_t target = fp::ee::msub(c.fcr31, c.facc, 0x41700000u, g.read32(base + 88u));
    fpu_compare(c, fp::key(target) < fp::key(current));
    g.cycles(15);
    std::uint32_t rate = 0x3D4CCCCDu;
    if ((c.fcr31 & kFpuCondition) != 0) {
        rate = 0x3BF5C28Fu;
        g.cycles(5);
    } else {
        g.cycles(4);
    }
    li(c, v0, 0x00510000u);
    const std::uint32_t delta = fp::ee::mul(c.fcr31, rate, fp::ee::sub(c.fcr31, target, current));
    c.facc = fp::ee::add(c.fcr31, 0u, current);
    c.f[0] = fp::ee::madd(c.fcr31, c.facc, delta, g.read32(0x005116E4u));
    g.write32(object + 36u, c.f[0]);
    g.cycles(12);
    co_await g.invoke(g.read32(g.read32(object + 8u) + 36u), 0x003BCF50u, owner);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_00335F20: arma una ventana en a0. Guarda a3 en a0 + 4. Si a2 no es 0 pone 1 en el byte a0 + 41, crea con
// operator_new_00100590(64) un bloque en a0 + 12, llama a FUN_00337C60(*(a0 + 12), &a2, t0 ? 1 : 2) y segun
// FUN_001D8740(media palabra a2 + 1078) escribe en la media palabra a0 + 58: 15 -> 5, 1..4 -> el mismo, otro -> 0; si
// a2 es 0 pone 0 en a0 + 41. Despues crea dos objetos con file_request_construct_00154D40 en a0 y a0 + 8 (cargados con
// FUN_00153FE0), un arreglo de 12 bytes en a0 + 16 (FUN_00336340), un objeto de FUN_00258030 en a0 + 20
// (menu_list_construct_00255B20), ajusta su posicion con el metodo +128, arma un bloque de 12 bytes en a0 + 28 y un
// objeto de FUN_0025E240 en a0 + 32, y lo registra con FUN_001373A0.
Task init_window_335f20(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t source = g.arg(1);
    const std::uint32_t param = static_cast<std::uint32_t>(g.arg(2));
    const std::uint32_t extra = static_cast<std::uint32_t>(g.arg(3));
    const std::uint64_t flag = g.arg(4);
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    const std::uint32_t frame = c.r[sp].w[0];
    g.write32(frame + 92u, param);
    g.write32(base + 4u, extra);
    li(c, v0, param);
    g.cycles(15);
    if (param == 0u) {
        g.cycles(2);
        g.write8(base + 41u, 0u);
        co_await g.loop(0x0033601Cu);
    } else {
        li(c, v0, 1u);
        g.cycles(4);
        g.write8(base + 41u, 1u);
        co_await g.invoke(0x00100590u, 0x00335F6Cu, 64u);
        g.cycles(2);
        const std::uint32_t block = c.r[v0].w[0];
        if (c.r[v0].d[0] != 0u) {
            li(c, v1, 0x3F800000u);
            g.write8(block, 0u);
            g.write8(block + 1u, 0u);
            g.write32(block + 16u, 0u);
            g.write32(block + 20u, 0u);
            g.write32(block + 24u, 0u);
            g.write32(block + 28u, 0x3F800000u);
            g.write32(block + 32u, 0u);
            g.write32(block + 40u, 0u);
            g.write32(block + 44u, 0u);
            g.write8(block + 48u, 0u);
            g.write32(block + 52u, 0u);
            g.cycles(14);
            g.write32(block + 56u, 0u);
            co_await g.loop(0x00335F74u);
        }
        g.write32(base + 12u, block);
        li(c, v0, 2u);
        g.cycles(7);
        co_await g.invoke(0x00337C60u, 0x00335F90u, g.read32(base + 12u), frame + 92u, flag == 0u ? 2u : 1u);
        const std::uint32_t info = g.read32(frame + 92u);
        g.cycles(3);
        co_await g.invoke(0x001D8740u, 0x00335F9Cu, static_cast<std::uint64_t>(g.read16(info + 1078u)));
        const std::uint32_t kind = c.r[v0].w[0] & 0xFFFFu;
        c.r[v1].d[0] = kind;
        g.cycles(4);
        if (kind == 15u) {
            li(c, v0, 5u);
            g.write16(base + 58u, 5u);
            g.cycles(2);
        } else {
            std::uint32_t value = 0u;
            for (std::uint32_t candidate = 4u; candidate != 0u; --candidate) {
                li(c, v0, candidate);
                g.cycles(3);
                if (kind == candidate) {
                    value = candidate;
                    break;
                }
            }
            if (value == 0u) g.cycles(2);
            g.cycles(2);
            g.write16(base + 58u, static_cast<std::uint16_t>(value));
        }
    }
    for (std::uint32_t slot = 0u; slot <= 8u; slot += 8u) {
        const std::uint32_t back = slot == 0u ? 0x00336024u : 0x00336044u;
        g.cycles(2);
        co_await g.invoke(0x00100590u, back, 36u);
        g.cycles(2);
        const std::uint64_t made = c.r[v0].d[0];
        const std::uint32_t object = static_cast<std::uint32_t>(made);
        if (made != 0u) {
            g.cycles(2);
            co_await g.invoke(0x00154D40u, slot == 0u ? 0x00336274u : 0x003362A0u, made);
            li(c, v0, 0x004BA650u);
            g.write32(object + 16u, 0x004BA650u);
            g.write32(object + 20u, 0u);
            g.write32(object + 24u, 0u);
            g.write32(object + 28u, 0u);
            g.write16(object + 32u, 0u);
            g.cycles(9);
            g.write16(object + 34u, 0u);
            co_await g.loop(slot == 0u ? 0x0033602Cu : 0x0033604Cu);
        }
        g.write32(base + slot, object);
        if (slot == 0u) {
            g.cycles(4);
            co_await g.invoke(0x00153FE0u, 0x0033603Cu, g.read32(base), source);
        } else {
            const std::uint32_t first = g.read32(base);
            li(c, v1, g.read32(g.read32(first + 20u) + 4u));
            li(c, v0, g.read32(first + 24u));
            g.cycles(8);
            co_await g.invoke(0x00153FE0u, 0x0033606Cu, g.read32(base + 8u), c.r[v0].w[0] + c.r[v1].w[0]);
        }
    }
    g.cycles(2);
    co_await g.invoke(0x00100480u, 0x00336074u, 12u);
    g.write32(base + 16u, c.r[v0].w[0]);
    g.cycles(4);
    co_await g.invoke(0x00336340u, 0x00336084u, self, g.read32(base + 16u));
    g.cycles(2);
    co_await g.invoke(0x00100590u, 0x0033608Cu, 188u);
    g.cycles(2);
    const std::uint64_t item = c.r[v0].d[0];
    if (item != 0u) {
        const std::uint32_t object = static_cast<std::uint32_t>(item);
        g.cycles(2);
        co_await g.invoke(0x00258030u, 0x003362CCu, item);
        g.write32(object + 56u, 0x004C9830u);
        g.write32(object + 20u, 0x004C9838u);
        li(c, v1, 0x004C9844u);
        li(c, v0, 0x004C9880u);
        g.write32(object + 36u, 0x004C9844u);
        g.cycles(13);
        g.write32(object + 72u, 0x004C9880u);
        co_await g.loop(0x00336094u);
    }
    g.write32(base + 20u, static_cast<std::uint32_t>(item));
    g.cycles(9);
    co_await g.invoke(0x00255B20u, 0x003360B8u, g.read32(base + 20u), g.read32(base + 16u), 1u, 0xFFFFFFFFu, 1u, 2u,
                      g.read32(base + 4u));
    li(c, v0, g.read32(base + 20u));
    g.write8(c.r[v0].w[0] + 163u, 0u);
    g.cycles(7);
    // el original carga la ventana con signo en a0
    co_await call_method(g, word(g.read32(base + 20u)), 56u, 140u, 0x003360D4u);
    const std::uint32_t start = g.read32(c.r[v0].w[0] + 4u);
    const std::uint32_t margin = g.read32(0x0040D3A8u);
    li(c, v0, 0x00410000u);
    g.cycles(6);
    co_await g.invoke(0x003526C0u, 0x003360ECu);
    const std::uint32_t span = fp::ee::sub(c.fcr31, c.f[0], start);
    li(c, v1, 0x44890000u);
    li(c, v0, 0x44898000u);
    g.write32(frame + 108u, 0x3F800000u);
    g.write32(frame + 96u, 0u);
    g.write32(frame + 104u, 0x44898000u);
    c.f[0] = 0u;
    c.facc = fp::ee::add(c.fcr31, 0u, span);
    c.f[0] = fp::ee::msub(c.fcr31, c.facc, 0x40000000u, margin);
    g.write32(frame + 100u, c.f[0]);
    const std::uint32_t window = g.read32(base + 20u);
    g.cycles(17);
    co_await g.invoke(g.read32(g.read32(window + 56u) + 128u), 0x00336130u, window, frame + 96u);
    g.cycles(2);
    co_await g.invoke(0x0025A180u, 0x00336138u, g.read32(base + 20u));
    g.cycles(2);
    if (c.r[v0].d[0] != 0u) {
        g.cycles(2);
        co_await g.invoke(0x0025C320u, 0x00336148u, c.r[v0].d[0]);
    }
    g.cycles(2);
    co_await g.invoke(0x0025A180u, 0x00336150u, g.read32(base + 20u));
    g.cycles(2);
    if (c.r[v0].d[0] != 0u) {
        g.cycles(2);
        co_await g.invoke(0x0025C270u, 0x00336160u, c.r[v0].d[0]);
    }
    const std::uint32_t first = g.read32(base);
    li(c, v1, g.read32(g.read32(first + 20u) + 8u));
    li(c, v0, g.read32(first + 24u));
    std::uint64_t data = word(c.r[v0].w[0] + c.r[v1].w[0]);
    g.cycles(7);
    co_await g.invoke(0x0025D510u, 0x0033617Cu, data);
    g.cycles(2);
    co_await g.invoke(0x00100590u, 0x00336184u, 12u);
    g.cycles(2);
    if (c.r[v0].d[0] != 0u) {
        const std::uint32_t pair = c.r[v0].w[0];
        g.write32(pair, 0u);
        g.write32(pair + 4u, 0u);
        g.cycles(4);
        g.write32(pair + 8u, 0u);
        co_await g.loop(0x0033618Cu);
    }
    g.write32(base + 28u, c.r[v0].w[0]);
    g.write32(g.read32(base + 28u), g.read32(base + 8u));
    li(c, v1, g.read32(base + 4u));
    li(c, v0, g.read32(base + 28u));
    g.write32(c.r[v0].w[0] + 4u, c.r[v1].w[0]);
    g.cycles(9);
    co_await g.invoke(0x00100590u, 0x003361B0u, 104u);
    g.cycles(2);
    const std::uint64_t view = c.r[v0].d[0];
    if (view != 0u) {
        g.cycles(3);
        co_await g.invoke(0x0025E240u, 0x003361C4u, view, 1u);
    }
    g.write32(base + 32u, static_cast<std::uint32_t>(view));
    g.cycles(3);
    co_await g.invoke(0x0025E010u, 0x003361D0u, g.read32(base + 32u));
    g.cycles(3);
    co_await g.invoke(0x0025D9E0u, 0x003361DCu, g.read32(base + 32u), g.read32(base + 28u));
    g.cycles(3);
    co_await g.invoke(0x0025DD90u, 0x003361E8u, g.read32(base + 32u), data);
    g.cycles(2);
    co_await g.invoke(0x0025DAF0u, 0x003361F0u, g.read32(base + 32u));
    data = word(g.read32(base + 32u));
    g.cycles(3);
    if (data != 0u) {
        data = word(g.read32(static_cast<std::uint32_t>(data)));
        g.cycles(1);
    }
    g.cycles(2);
    co_await g.invoke(0x00137920u, 0x00336208u);
    g.cycles(3);
    co_await g.invoke(0x001373A0u, 0x00336214u, c.r[v0].d[0], data);
    g.write32(base + 44u, 0u);
    li(c, v1, 0xFFFFFFFFu);
    g.write16(base + 36u, 0u);
    g.write16(base + 38u, 0xFFFFu);
    g.cycles(6);
    g.write8(base + 40u, 0u);
    g.cycles(9);
    co_return c.r[v0].d[0];
}

}  // namespace
