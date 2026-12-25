// graphics_vu: funciones limpias que llaman a otras del juego (corrutinas con Guest). Lo incluye overrides.cpp; el despacho,
// is_clean y los retornos en kCleanReturns estan alla.

namespace {

// FUN_0013FFC0: guarda a1 en la palabra 160 del objeto y llama a FUN_002B7520 con (lo guardado, objeto).
Task store_160_then_call_2b7520(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = static_cast<std::uint32_t>(g.arg(0));
    g.write32(object + 160u, static_cast<std::uint32_t>(g.arg(1)));
    move(c, a1, a0);
    set32(c.r[a0], g.read32(object + 160u));
    g.cycles(6);
    co_await g.invoke(0x002B7520u, 0x0013FFD8u);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_0013FF40: compara 32 bytes en a0 + 166 (FUN_00127840) y devuelve si dio 0.
Task equal_32_bytes_at_166(Guest &g) {
    Cpu &c = *g.c;
    set32(c.r[a0], c.r[a0].w[0] + 166u);
    li(c, a2, 32);
    g.cycles(5);
    co_await g.invoke(0x00127840u, 0x0013FF54u);
    g.cycles(5);
    co_return c.r[v0].d[0] == 0 ? 1u : 0u;
}

// FUN_001507E0: si [a0+128] no es nulo, FUN_0014CB60 sobre ese objeto.
Task call_14cb60_on_word_128(Guest &g) {
    Cpu &c = *g.c;
    set32(c.r[a0], g.read32(c.r[a0].w[0] + 128u));
    g.cycles(5);
    if (c.r[a0].d[0] != 0) {
        g.cycles(2);
        co_await g.invoke(0x0014CB60u, 0x001507FCu);
    }
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// Llamada virtual: metodo en [[a0+tabla]+16], con a0 + miembro como objeto.
Task call_member_method(Guest &g, std::uint32_t table_at, std::uint32_t member, std::uint32_t back) {
    Cpu &c = *g.c;
    move(c, v0, a0);
    const std::uint32_t table = g.read32(c.r[v0].w[0] + table_at);
    set32(c.r[t9], g.read32(table + 16u));
    set32(c.r[a0], c.r[v0].w[0] + member);
    g.cycles(7);
    co_await g.invoke(c.r[t9].w[0], back);
    g.cycles(3);
    co_return c.r[v0].d[0];
}
Task call_member_at_240(Guest &g) { return call_member_method(g, 248u, 240u, 0x0015082Cu); }  // FUN_00150810
Task call_member_at_144_00150840(Guest &g) { return call_member_method(g, 152u, 144u, 0x0015085Cu); }  // FUN_00150840

// lote 42
// Llamada virtual: metodo en [[[a0+8]]+12] sobre [a0+8]; devuelve 1.
Task call_method_12_of_word_8(Guest &g, std::uint32_t back) {
    Cpu &c = *g.c;
    set32(c.r[a0], g.read32(c.r[a0].w[0] + 8u));
    const std::uint32_t table = g.read32(c.r[a0].w[0]);
    set32(c.r[t9], g.read32(table + 12u));
    g.cycles(7);
    co_await g.invoke(c.r[t9].w[0], back);
    g.cycles(4);
    co_return 1u;
}
Task virtual_12_31eae0(Guest &g) { return call_method_12_of_word_8(g, 0x0031EAFCu); }  // FUN_0031EAE0
Task virtual_12_320100(Guest &g) { return call_method_12_of_word_8(g, 0x0032011Cu); }  // FUN_00320100
Task virtual_12_320130(Guest &g) { return call_method_12_of_word_8(g, 0x0032014Cu); }  // FUN_00320130
Task virtual_12_320160(Guest &g) { return call_method_12_of_word_8(g, 0x0032017Cu); }  // FUN_00320160
Task virtual_12_320190(Guest &g) { return call_method_12_of_word_8(g, 0x003201ACu); }  // FUN_00320190

// FUN_0013F400: destruye los 3 elementos de 44 bytes de 0x5116A0 (destructor 0x13F430).
Task destroy_array_at_5116a0(Guest &g) {
    Cpu &c = *g.c;
    li(c, a0, 0x005116A0u);
    li(c, a1, 0x0013F430u);
    li(c, a2, 44);
    li(c, a3, 3);
    g.cycles(9);
    co_await g.invoke(0x00102030u, 0x0013F424u);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_00327AB0 sobre el miembro a0+48, con tres banderas fijas.
Task call_327ab0_on_member_48(Guest &g, std::uint32_t first, std::uint32_t second, std::uint32_t fourth, std::uint32_t back) {
    Cpu &c = *g.c;
    set32(c.r[a0], c.r[a0].w[0] + 48u);
    li(c, a1, first);
    li(c, a2, second);
    li(c, a3, 0);
    li(c, t0, fourth);
    li(c, t1, 0);
    g.cycles(9);
    co_await g.invoke(0x00327AB0u, back);
    g.cycles(3);
    co_return c.r[v0].d[0];
}
Task member_48_mode_0_1(Guest &g) { return call_327ab0_on_member_48(g, 0, 1, 1, 0x0014C6A4u); }  // FUN_0014C680
Task member_48_mode_1_0(Guest &g) { return call_327ab0_on_member_48(g, 1, 0, 1, 0x0014C6D4u); }  // FUN_0014C6B0
Task member_48_mode_0_1_bis(Guest &g) { return call_327ab0_on_member_48(g, 0, 1, 1, 0x0014C704u); }  // FUN_0014C6E0
Task member_48_mode_0_2(Guest &g) { return call_327ab0_on_member_48(g, 0, 2, 1, 0x0014C734u); }  // FUN_0014C710

// FUN_00159BA0: FUN_00159E10 sobre a0 y a0+28, y pone a 0 el byte 56.
Task reset_two_halves_and_byte_56(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = c.r[a0].w[0];
    g.cycles(5);
    co_await g.invoke(0x00159E10u, 0x00159BB4u);
    set32(c.r[a0], self + 28u);
    g.cycles(2);
    co_await g.invoke(0x00159E10u, 0x00159BBCu);
    g.write8(self + 56u, 0);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// lote 43
// FUN_00321A30 sobre [a0] y [a0+28]; despues [a0+60] = 0.
Task close_two_and_clear_60(Guest &g) {  // FUN_00152840
    Cpu &c = *g.c;
    const std::uint32_t self = c.r[a0].w[0];
    set32(c.r[a0], g.read32(self));
    g.cycles(6);
    co_await g.invoke(0x00321A30u, 0x00152858u);
    set32(c.r[a0], g.read32(self + 28u));
    g.cycles(2);
    co_await g.invoke(0x00321A30u, 0x00152860u);
    g.write32(self + 60u, 0);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// Constructor: construye la base y escribe la tabla en a0+offset; devuelve a0.
Task construct_base_then_table(Guest &g, std::uint32_t base, std::uint32_t table, std::uint32_t offset, std::uint32_t back) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    g.cycles(5);
    co_await g.invoke(base, back);
    li(c, v1, table);
    g.write32(static_cast<std::uint32_t>(self) + offset, table);
    g.cycles(8);
    co_return self;
}
Task construct_153070(Guest &g) { return construct_base_then_table(g, 0x00318870u, 0x004BA530u, 12u, 0x00153084u); }
Task construct_321140(Guest &g) { return construct_base_then_table(g, 0x00322DF0u, 0x004CC5C0u, 0u, 0x00321154u); }
Task construct_324a40(Guest &g) { return construct_base_then_table(g, 0x00325260u, 0x004CC760u, 52u, 0x00324A54u); }
Task construct_328560(Guest &g) { return construct_base_then_table(g, 0x00323FA0u, 0x004CC940u, 8u, 0x00328574u); }

// FUN_003170F0: si [a0+44] no es 0 lo pasa a FUN_00324A80; devuelve ese puntero.
Task swap_buffers_of_member_44(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t member = static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(g.read32(c.r[a0].w[0] + 44u))));
    g.cycles(6);
    if (member == 0u) {
        g.cycles(4);
        co_return 0u;
    }
    c.r[a0].d[0] = member;
    c.r[v0].d[0] = 0;
    g.cycles(2);
    co_await g.invoke(0x00324A80u, 0x00317110u);
    g.cycles(5);
    co_return member;
}

// FUN_001889D0: FUN_00189070 sobre [a0]; despues [[[a0+4]+256]+4] = 1.
Task call_189070_then_mark_owner(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = c.r[a0].w[0];
    set32(c.r[a0], g.read32(self));
    g.cycles(6);
    co_await g.invoke(0x00189070u, 0x001889E8u);
    set32(c.r[v1], g.read32(self + 4u));
    li(c, a0, 1);
    set32(c.r[v1], g.read32(c.r[v1].w[0] + 256u));
    g.write32(c.r[v1].w[0] + 4u, 1u);
    g.cycles(8);
    co_return c.r[v0].d[0];
}

// FUN_0032E520: si [a0+308] esta vacio guarda a1; si no, FUN_003224D0 sobre el ocupante.
Task set_or_release_member_308_0032E520(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = c.r[a0].w[0];
    set32(c.r[v1], g.read32(self + 308u));
    g.cycles(5);
    if (c.r[v1].d[0] == 0) {
        g.write32(self + 308u, c.r[a1].w[0]);
        g.cycles(2);
        co_await g.loop(0x0032E53Cu);  // salto hacia atras del original
        g.cycles(4);
        co_return c.r[v0].d[0];
    }
    move(c, a0, v1);
    g.cycles(2);
    co_await g.invoke(0x003224D0u, 0x0032E53Cu);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_0013E860(a0); si devuelve algo, se lo pasa a use junto con el a1 original.
Task find_then_use(Guest &g, std::uint32_t use, std::uint32_t found_back, std::uint32_t used_back) {
    Cpu &c = *g.c;
    const std::uint64_t other = c.r[a1].d[0];
    g.cycles(5);
    co_await g.invoke(0x0013E860u, found_back);
    move(c, a1, v0);
    g.cycles(3);
    if (c.r[a1].d[0] == 0) {
        g.cycles(4);
        co_return c.r[v0].d[0];
    }
    c.r[a0].d[0] = other;
    g.cycles(2);
    co_await g.invoke(use, used_back);
    g.cycles(4);
    co_return c.r[v0].d[0];
}
Task find_then_319350(Guest &g) { return find_then_use(g, 0x00319350u, 0x0013EA64u, 0x0013EA78u); }  // FUN_0013EA50
Task find_then_3193a0(Guest &g) { return find_then_use(g, 0x003193A0u, 0x0013EAA4u, 0x0013EAB8u); }  // FUN_0013EA90

// lote 44
// Llama al metodo virtual [[a0+8]+28]; despues, con p = [a0+12]: [p+8] = 0 (byte) y [p] = 1.
Task call_slot_28_then_flag_owner(Guest &g, std::uint32_t back) {
    Cpu &c = *g.c;
    const std::uint32_t self = c.r[a0].w[0];
    set32(c.r[t9], g.read32(self + 8u));
    set32(c.r[t9], g.read32(c.r[t9].w[0] + 28u));
    g.cycles(7);
    co_await g.invoke(c.r[t9].w[0], back);
    set32(c.r[a0], g.read32(self + 12u));
    li(c, v1, 1);
    g.write8(c.r[a0].w[0] + 8u, 0);
    g.write32(c.r[a0].w[0], 1u);
    g.cycles(8);
    co_return c.r[v0].d[0];
}
Task notify_148db0(Guest &g) { return call_slot_28_then_flag_owner(g, 0x00148DCCu); }
Task notify_1498e0(Guest &g) { return call_slot_28_then_flag_owner(g, 0x001498FCu); }
Task notify_14a6d0(Guest &g) { return call_slot_28_then_flag_owner(g, 0x0014A6ECu); }

// FUN_00158B80: limpia [a0+112] y [a0+116] y muestrea la animacion de la camara.
Task reset_rig_and_sample(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = c.r[a0].w[0];
    g.write32(self + 112u, 0);
    g.write32(self + 116u, 0);
    g.cycles(5);
    co_await g.invoke(0x00158CA0u, 0x00158B94u);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

Task forward_member_592(Guest &g) {  // FUN_0015E240: FUN_00318C20(a0 + 592)
    Cpu &c = *g.c;
    set32(c.r[a0], c.r[a0].w[0] + 592u);
    g.cycles(4);
    co_await g.invoke(0x00318C20u, 0x0015E250u);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

Task camera_set_half_fov_0015E490(Guest &g) {  // camera_set_half_fov_0015E490: [a0+916] = f12 y metodo virtual [[a0+176]+52]
    Cpu &c = *g.c;
    const std::uint32_t self = c.r[a0].w[0];
    g.write32(self + 916u, c.f[12]);
    set32(c.r[t9], g.read32(self + 176u));
    set32(c.r[t9], g.read32(c.r[t9].w[0] + 52u));
    g.cycles(7);
    co_await g.invoke(c.r[t9].w[0], 0x0015E4ACu);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

Task release_member_and_detach(Guest &g) {  // FUN_0015EA50
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    set32(c.r[a0], g.read32(c.r[a0].w[0] + 8u));
    g.cycles(6);
    co_await g.invoke(0x00321A30u, 0x0015EA68u);
    g.write8(static_cast<std::uint32_t>(self) + 36u, 0);
    set32(c.r[a0], g.read32(c.r[gp].w[0] - 28672u));
    c.r[a1].d[0] = self;
    g.cycles(4);
    co_await g.invoke(0x00316EE0u, 0x0015EA78u);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_001C7420 con un texto u otro segun la media palabra [a0+112].
Task pick_label_by_112(Guest &g, std::uint32_t set, std::uint32_t clear, std::uint32_t back_set, std::uint32_t back_clear) {
    Cpu &c = *g.c;
    set32(c.r[v0], g.read16(c.r[a0].w[0] + 112u));
    const bool flagged = c.r[v0].d[0] != 0;
    set32(c.r[a1], c.r[gp].w[0] + (flagged ? set : clear));  // texto relativo a gp
    g.cycles(7);
    co_await g.invoke(0x001C7420u, flagged ? back_set : back_clear);
    g.cycles(flagged ? 4 : 3);
    co_return c.r[v0].d[0];
}
Task pick_label_1c74e0(Guest &g) { return pick_label_by_112(g, static_cast<std::uint32_t>(-32060), static_cast<std::uint32_t>(-32056), 0x001C74FCu, 0x001C750Cu); }
Task pick_label_1c7520(Guest &g) { return pick_label_by_112(g, static_cast<std::uint32_t>(-32068), static_cast<std::uint32_t>(-32064), 0x001C753Cu, 0x001C754Cu); }

Task forward_if_member_88(Guest &g) {  // FUN_001C7660
    Cpu &c = *g.c;
    set32(c.r[a0], g.read32(c.r[a0].w[0] + 88u));
    if (c.r[a0].d[0] == 0) {
        g.cycles(8);
        co_return c.r[v0].d[0];
    }
    g.cycles(7);
    co_await g.invoke(0x0025DA80u, 0x001C767Cu);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// Guarda a2 en la pila y, si hay miembro [a0+84], le pasa ese puntero.
Task pass_word_to_member_84(Guest &g, std::uint32_t target, std::uint32_t back) {
    Cpu &c = *g.c;
    const std::uint32_t stack = c.r[sp].w[0];
    g.write32(stack + 28u, c.r[a2].w[0]);
    set32(c.r[a0], g.read32(c.r[a0].w[0] + 84u));
    if (c.r[a0].d[0] == 0) {
        g.cycles(9);
        co_return c.r[v0].d[0];
    }
    set32(c.r[a2], stack + 28u);
    g.cycles(8);
    co_await g.invoke(target, back);
    g.cycles(3);
    co_return c.r[v0].d[0];
}
Task pass_word_1c8fa0(Guest &g) { return pass_word_to_member_84(g, 0x001CA1C0u, 0x001C8FC0u); }
Task pass_word_1c8fd0(Guest &g) { return pass_word_to_member_84(g, 0x001CA1F0u, 0x001C8FF0u); }

Task reset_hp_bar(Guest &g) {  // FUN_001C9090
    Cpu &c = *g.c;
    const std::uint32_t self = c.r[a0].w[0];
    c.f[0] = g.read32(c.r[a1].w[0]);
    g.write32(self + 104u, c.f[0]);
    g.write32(self + 100u, c.f[0]);
    g.write32(self + 108u, 0);
    g.write16(self + 116u, 0);
    g.write16(self + 118u, 0);
    g.cycles(9);
    co_await g.invoke(0x001C8330u, 0x001C90B4u);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

Task set_value_and_refresh(Guest &g) {  // FUN_001CA1C0
    Cpu &c = *g.c;
    const std::uint32_t self = c.r[a0].w[0];
    set32(c.r[v0], g.read32(c.r[a2].w[0]));
    c.f[0] = g.read32(c.r[a1].w[0]);
    g.write32(self + 24u, c.f[0]);
    g.write16(self + 44u, static_cast<std::uint16_t>(c.r[v0].w[0]));
    g.cycles(7);
    co_await g.invoke(0x001CA260u, 0x001CA1DCu);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// destroy_new_array sobre [a0+16] y lo deja en 0.
Task destroy_array_at_16(Guest &g, std::uint32_t back) {
    Cpu &c = *g.c;
    const std::uint32_t self = c.r[a0].w[0];
    li(c, a1, 0x0014C0B0u);
    set32(c.r[a0], g.read32(self + 16u));
    g.cycles(8);
    co_await g.invoke(0x00101F90u, back);
    g.write32(self + 16u, 0);
    g.cycles(5);
    co_return c.r[v0].d[0];
}
Task destroy_array_1cb9e0(Guest &g) { return destroy_array_at_16(g, 0x001CBA00u); }
Task destroy_array_1cbb40(Guest &g) { return destroy_array_at_16(g, 0x001CBB60u); }

Task base_then_clear_1036(Guest &g) {  // FUN_00275290
    Cpu &c = *g.c;
    const std::uint32_t self = c.r[a0].w[0];
    g.cycles(5);
    co_await g.invoke(0x0015E780u, 0x002752A4u);
    g.write32(self + 1036u, 0);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// Suma 1 al contador y, si estaba en 0, desactiva interrupciones.
Task count_enter_critical(Guest &g, std::uint32_t at, unsigned held, std::uint32_t back, std::uint32_t label) {
    Cpu &c = *g.c;
    set32(c.r[held], g.read32(at));
    set32(c.r[v1], c.r[held].w[0] + 1u);
    const bool first = c.r[held].d[0] == 0;
    g.write32(at, c.r[v1].w[0]);
    g.cycles(6);
    if (first) {
        g.cycles(2);
        co_await g.invoke(0x001184A0u, back);
        g.cycles(2);
        co_await g.loop(label);  // salto hacia atras del original
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}
Task enter_global_critical(Guest &g) { return count_enter_critical(g, g.c->r[gp].w[0] - 28664u, a0, 0x0031F228u, 0x0031F218u); }
Task enter_object_critical(Guest &g) { return count_enter_critical(g, g.c->r[a0].w[0], a1, 0x0031F2D8u, 0x0031F2C8u); }

// Constructor: base FUN_00322DF0, [a0+4] = 0 y tabla en a0; devuelve a0.
Task construct_with_empty_slot(Guest &g, std::uint32_t table, std::uint32_t back) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    g.cycles(5);
    co_await g.invoke(0x00322DF0u, back);
    g.write32(static_cast<std::uint32_t>(self) + 4u, 0);
    g.write32(static_cast<std::uint32_t>(self), table);
    g.cycles(9);
    co_return self;
}
Task construct_320560(Guest &g) { return construct_with_empty_slot(g, 0x004CC560u, 0x00320574u); }
Task construct_3207a0(Guest &g) { return construct_with_empty_slot(g, 0x004CC570u, 0x003207B4u); }

Task construct_329c10(Guest &g) {  // FUN_00329C10
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    g.cycles(5);
    co_await g.invoke(0x00329CA0u, 0x00329C24u);
    g.write32(static_cast<std::uint32_t>(self) + 16u, 0);
    g.write32(static_cast<std::uint32_t>(self) + 32u, 0x004CCA80u);
    g.cycles(9);
    co_return self;
}

Task replace_member_308(Guest &g) {  // FUN_0032E4E0: si hay [a0+308], lo cambia por FUN_00322440
    Cpu &c = *g.c;
    const std::uint32_t self = c.r[a0].w[0];
    set32(c.r[a0], g.read32(self + 308u));
    if (c.r[a0].d[0] == 0) {
        g.cycles(11);
        co_return c.r[v0].d[0];
    }
    g.cycles(9);
    co_await g.invoke(0x00322440u, 0x0032E504u);
    g.write32(self + 308u, c.r[v0].w[0]);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// lote 45
Task notify_14afa0(Guest &g) { return call_slot_28_then_flag_owner(g, 0x0014AFBCu); }
Task notify_14b9a0(Guest &g) { return call_slot_28_then_flag_owner(g, 0x0014B9BCu); }

Task store_144_call_slot_12_then_148890(Guest &g) {  // FUN_0014A7B0
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = c.r[a0].w[0];
    g.write32(object + 144u, c.r[a1].w[0]);
    set32(c.r[t9], g.read32(object + 8u));
    set32(c.r[t9], g.read32(c.r[t9].w[0] + 12u));
    g.cycles(8);
    co_await g.invoke(c.r[t9].w[0], 0x0014A7D0u);
    set32(c.r[a0], g.read32(object + 144u));
    c.r[a1].d[0] = self;
    g.cycles(3);
    co_await g.invoke(0x00148890u, 0x0014A7DCu);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// Una sola vez (bandera en +148): la prende, limpia [a0+word] y llama al metodo [[a0+56]+12] sobre a0 + 48.
Task start_once_148(Guest &g, std::uint32_t word, std::uint32_t back) {
    Cpu &c = *g.c;
    const std::uint32_t object = c.r[a0].w[0];
    set32(c.r[v1], g.read8(object + 148u));
    move(c, a1, a0);
    if (c.r[v1].d[0] != 0) {
        g.cycles(8);
        co_return c.r[v0].d[0];
    }
    li(c, v0, 1);
    g.write8(object + 148u, 1);
    g.write32(object + word, 0);
    set32(c.r[t9], g.read32(object + 56u));
    set32(c.r[t9], g.read32(c.r[t9].w[0] + 12u));
    set32(c.r[a0], object + 48u);
    g.cycles(12);
    co_await g.invoke(c.r[t9].w[0], back);
    g.cycles(3);
    co_return c.r[v0].d[0];
}
Task start_once_14a860(Guest &g) { return start_once_148(g, 160u, 0x0014A890u); }
Task start_once_14b180(Guest &g) { return start_once_148(g, 208u, 0x0014B1B0u); }

Task call_slot_16_if_idle(Guest &g) {  // FUN_001886F0
    Cpu &c = *g.c;
    const std::uint32_t object = c.r[a0].w[0];
    set32(c.r[v1], g.read32(object + 4u));
    set32(c.r[v1], g.read32(c.r[v1].w[0] + 256u));
    set32(c.r[v1], g.read8(c.r[v1].w[0] + 8u));
    if (c.r[v1].d[0] != 0) {
        g.cycles(10);
        co_return c.r[v0].d[0];
    }
    set32(c.r[v0], g.read32(object));
    set32(c.r[t9], g.read32(c.r[v0].w[0] + 72u));
    set32(c.r[t9], g.read32(c.r[t9].w[0] + 16u));
    set32(c.r[a0], c.r[v0].w[0] + 64u);
    g.cycles(12);
    co_await g.invoke(c.r[t9].w[0], 0x00188720u);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

Task construct_319160(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = c.r[a0].w[0];
    g.cycles(5);
    co_await g.invoke(0x0032E650u, 0x00319174u);
    li(c, v0, 0x004CBFC0u);
    set32(c.r[a0], object + 320u);
    g.write32(object + 144u, 0x004CBFC0u);
    g.cycles(5);
    co_await g.invoke(0x00327B90u, 0x00319188u);
    g.cycles(5);
    co_return self;
}

Task apply_identity_31a640(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    set32(c.r[a0], c.r[sp].w[0] + 32u);
    g.cycles(6);
    co_await g.invoke(0x00322CE0u, 0x0031A658u);
    c.r[a0].d[0] = self;
    set32(c.r[a1], c.r[sp].w[0] + 32u);
    li(c, a2, 0x00527670u);
    g.cycles(5);
    co_await g.invoke(0x0031A050u, 0x0031A66Cu);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// Candado global en gp-28664 alrededor de FUN_00320850 / FUN_00320B20 sobre el objeto de gp-28652.
Task locked_320850(Guest &g) {  // FUN_003205A0
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t global = c.r[gp].w[0];
    set32(c.r[a0], global - 28664u);
    g.cycles(6);
    co_await g.invoke(0x0031F2B0u, 0x003205B8u);
    set32(c.r[a0], g.read32(global - 28652u));
    c.r[a1].d[0] = self;
    g.cycles(3);
    co_await g.invoke(0x00320850u, 0x003205C4u);
    set32(c.r[a0], global - 28664u);
    g.cycles(2);
    co_await g.invoke(0x0031F260u, 0x003205CCu);
    g.cycles(4);
    co_return c.r[v0].d[0];
}
Task locked_320b20(Guest &g) {  // FUN_003205E0
    Cpu &c = *g.c;
    const std::uint32_t global = c.r[gp].w[0];
    set32(c.r[a0], global - 28664u);
    g.cycles(5);
    co_await g.invoke(0x0031F2B0u, 0x003205F4u);
    set32(c.r[a0], g.read32(global - 28652u));
    g.cycles(2);
    co_await g.invoke(0x00320B20u, 0x003205FCu);
    const std::uint64_t result = c.r[v0].d[0];
    set32(c.r[a0], global - 28664u);
    g.cycles(3);
    co_await g.invoke(0x0031F260u, 0x00320608u);
    c.r[v0].d[0] = result;
    g.cycles(5);
    co_return result;
}

Task delete_global_3247b0(Guest &g) {  // FUN_003247B0: borra el objeto de gp-28648
    Cpu &c = *g.c;
    const std::uint32_t at = c.r[gp].w[0] - 28648u;
    set32(c.r[a0], g.read32(at));
    if (c.r[a0].d[0] == 0) {
        g.cycles(8);
        co_return c.r[v0].d[0];
    }
    set32(c.r[t9], g.read32(c.r[a0].w[0] + 52u));
    set32(c.r[t9], g.read32(c.r[t9].w[0] + 8u));
    li(c, a1, 1);
    g.cycles(11);
    co_await g.invoke(c.r[t9].w[0], 0x003247DCu);
    g.write32(at, 0);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

Task construct_329320(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = c.r[a0].w[0];
    li(c, v0, 0x004CCA00u);
    g.write32(object + 48u, 0x004CCA00u);
    g.cycles(8);
    co_await g.invoke(0x00316440u, 0x00329340u);
    g.write32(object + 32u, 0);
    c.r[v0].d[0] = self;
    g.write32(object + 36u, 0);
    g.cycles(7);
    co_return self;
}

Task construct_3296c0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = c.r[a0].w[0];
    li(c, v0, 0x004CCA10u);
    g.write32(object + 4u, c.r[a1].w[0]);
    g.write8(object + 14u, 0);
    g.write32(object, 0x004CCA10u);
    g.cycles(10);
    co_await g.invoke(0x00329360u, 0x003296E8u);
    c.r[v0].d[0] = self;
    g.cycles(5);
    co_return self;
}

// FUN_00328560 sobre el objeto y registro de su destructor (0x328500) con FUN_001027D0.
Task register_static_object(Guest &g, std::uint32_t object, std::uint32_t node, std::uint32_t back_built, std::uint32_t back_done) {
    Cpu &c = *g.c;
    li(c, a0, object);
    g.cycles(5);
    co_await g.invoke(0x00328560u, back_built);
    li(c, a0, object);
    li(c, a1, 0x00328500u);
    li(c, a2, node);
    g.cycles(7);
    co_await g.invoke(0x001027D0u, back_done);
    g.cycles(3);
    co_return c.r[v0].d[0];
}
Task static_init_511738(Guest &g) { return register_static_object(g, 0x00511738u, 0x00511728u, 0x00492634u, 0x00492650u); }
Task static_init_527848(Guest &g) { return register_static_object(g, 0x00527848u, 0x00527838u, 0x0049ADB4u, 0x0049ADD0u); }
// lote 46
Task static_init_527aa0(Guest &g) { return register_static_object(g, 0x00527AA0u, 0x00527A90u, 0x0049AE04u, 0x0049AE20u); }

Task run_two_slot_12_calls_159b60(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = c.r[a0].w[0];
    set32(c.r[t9], g.read32(object + 24u));
    set32(c.r[t9], g.read32(c.r[t9].w[0] + 12u));
    g.cycles(7);
    co_await g.invoke(c.r[t9].w[0], 0x00159B7Cu);
    set32(c.r[t9], g.read32(object + 52u));
    set32(c.r[t9], g.read32(c.r[t9].w[0] + 12u));
    set32(c.r[a0], object + 28u);
    g.cycles(4);
    co_await g.invoke(c.r[t9].w[0], 0x00159B8Cu);
    g.write8(object + 56u, 0);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

Task construct_15eb10(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = c.r[a0].w[0];
    g.cycles(5);
    co_await g.invoke(0x00317520u, 0x0015EB24u);
    set32(c.r[a0], object + 64u);
    li(c, a1, 1u);
    g.cycles(3);
    co_await g.invoke(0x00148B00u, 0x0015EB30u);
    li(c, v1, 0x004BAA50u);
    c.r[v0].d[0] = self;
    g.write32(object + 4u, 0x004BAA50u);
    g.cycles(8);
    co_return self;
}

Task release_member_16(Guest &g, std::uint32_t back) {  // si hay objeto en +16 lo destruye (ranura 8 de su tabla) y lo anula
    Cpu &c = *g.c;
    const std::uint32_t object = c.r[a0].w[0];
    set32(c.r[a0], g.read32(object + 16u));
    g.cycles(7);
    if (c.r[a0].w[0] != 0u) {
        set32(c.r[t9], g.read32(c.r[a0].w[0] + 8u));
        set32(c.r[t9], g.read32(c.r[t9].w[0] + 8u));
        li(c, a1, 1u);
        g.cycles(4);
        co_await g.invoke(c.r[t9].w[0], back);
    }
    g.write32(object + 16u, 0);
    g.cycles(5);
    co_return c.r[v0].d[0];
}
Task release_member_16_1cba90(Guest &g) { return release_member_16(g, 0x001CBABCu); }
Task release_member_16_1cbbf0(Guest &g) { return release_member_16(g, 0x001CBC1Cu); }

// Llama a `callee` y arma en +60 una etiqueta: los 28 bits bajos de +52 con `tag`.
Task tag_address_after_call(Guest &g, std::uint32_t callee, std::uint32_t tag, std::uint32_t back) {
    Cpu &c = *g.c;
    const std::uint32_t object = c.r[a0].w[0];
    g.cycles(5);
    co_await g.invoke(callee, back);
    c.r[a0].d[0] = g.read32(object + 52u) & 0x0FFFFFFFu;
    c.r[v1].d[0] = c.r[a0].d[0] | tag;
    g.write32(object + 60u, c.r[v1].w[0]);
    g.cycles(11);
    co_return c.r[v0].d[0];
}
Task tag_address_32a310(Guest &g) { return tag_address_after_call(g, 0x003195D0u, 0x30028000u, 0x0032A324u); }
Task tag_address_32a350(Guest &g) { return tag_address_after_call(g, 0x00319630u, 0x30028000u, 0x0032A364u); }
Task tag_address_32aaa0(Guest &g) { return tag_address_after_call(g, 0x003195D0u, 0x30028000u, 0x0032AAB4u); }
Task tag_address_32aae0(Guest &g) { return tag_address_after_call(g, 0x00319630u, 0x30028000u, 0x0032AAF4u); }
Task tag_address_32b680(Guest &g) { return tag_address_after_call(g, 0x003195D0u, 0x40028000u, 0x0032B694u); }
Task tag_address_32b6c0(Guest &g) { return tag_address_after_call(g, 0x00319630u, 0x40028000u, 0x0032B6D4u); }
Task tag_address_32c340(Guest &g) { return tag_address_after_call(g, 0x003195D0u, 0x40028000u, 0x0032C354u); }
Task tag_address_32c380(Guest &g) { return tag_address_after_call(g, 0x00319630u, 0x40028000u, 0x0032C394u); }
Task tag_address_32d230(Guest &g) { return tag_address_after_call(g, 0x003195D0u, 0x40028000u, 0x0032D244u); }
Task tag_address_32d270(Guest &g) { return tag_address_after_call(g, 0x00319630u, 0x40028000u, 0x0032D284u); }
// lote 47
Task construct_two_tables(Guest &g, std::uint32_t base, std::uint32_t back, std::uint32_t first, std::uint32_t second) {  // constructor base y dos tablas en +0 y +64
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = c.r[a0].w[0];
    g.cycles(5);
    co_await g.invoke(base, back);
    li(c, v0, first);
    li(c, v1, second);
    g.write32(object, first);
    g.write32(object + 64u, second);
    c.r[v0].d[0] = self;
    g.cycles(11);
    co_return self;
}

Task construct_32d500(Guest &g) { return construct_two_tables(g, 0x0032D960u, 0x0032D514u, 0x004CCE80u, 0x004CCEA8u); }

Task construct_32d660(Guest &g) { return construct_two_tables(g, 0x0032DD00u, 0x0032D674u, 0x004CCEC0u, 0x004CCEE8u); }

Task construct_32dee0(Guest &g) { return construct_two_tables(g, 0x0032D960u, 0x0032DEF4u, 0x004CCF80u, 0x004CCFA8u); }

Task construct_32e040(Guest &g) { return construct_two_tables(g, 0x0032DD00u, 0x0032E054u, 0x004CCFC0u, 0x004CCFE8u); }

Task forward_to_member_and_field_32e330(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = c.r[a0].w[0];
    const std::uint64_t value = c.r[a1].d[0];
    set32(c.r[a0], g.read32(object + 304u));
    g.cycles(8);
    co_await g.invoke(0x00316540u, 0x0032E350u);
    set32(c.r[a0], object + 208u);
    c.r[a1].d[0] = value;
    g.cycles(3);
    co_await g.invoke(0x00316460u, 0x0032E35Cu);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

Task construct_14d940(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = c.r[a0].w[0];
    li(c, v1, 0x004BA238u);
    li(c, v0, 0xFFFFFFFFu);
    g.write32(object + 12u, 0x004BA238u);
    g.write32(object, 0);
    g.write32(object + 4u, 0);
    g.write32(object + 8u, 0xFFFFFFFFu);
    g.cycles(12);
    co_await g.invoke(0x002761A0u, 0x0014D970u);
    c.r[v0].d[0] = self;
    g.cycles(5);
    co_return self;
}

Task update_active_half_159b10(Guest &g) {  // procesa la mitad de 28 bytes elegida por el byte +56 y luego la alterna
    Cpu &c = *g.c;
    const std::uint32_t object = c.r[a0].w[0];
    li(c, v1, static_cast<std::uint32_t>(g.read8(object + 56u)));
    set32(c.r[v0], c.r[v1].w[0] * 28u);
    set32(c.r[a0], object + c.r[v0].w[0]);
    g.cycles(10);
    co_await g.invoke(0x00159BD0u, 0x00159B38u);
    li(c, v1, static_cast<std::uint32_t>(g.read8(object + 56u)) ^ 1u);
    g.write8(object + 56u, c.r[v1].w[0]);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

Task construct_317280(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = c.r[a0].w[0];
    c.r[a2].d[0] = c.r[a1].d[0];
    li(c, a1, 0u);
    g.cycles(7);
    co_await g.invoke(0x00317040u, 0x0031729Cu);
    li(c, v0, 0x004CBEB0u);
    li(c, v1, 1u);
    g.write8(object + 36u, 1);
    g.write32(object + 4u, 0x004CBEB0u);
    c.r[v0].d[0] = self;
    g.cycles(10);
    co_return self;
}

Task copy_name_13ff70(Guest &g) {  // strlen dos veces (resultado sin usar) y strcpy de a1 a +166
    Cpu &c = *g.c;
    const std::uint32_t object = c.r[a0].w[0];
    const std::uint64_t text = c.r[a1].d[0];
    c.r[a0].d[0] = text;
    g.cycles(8);
    co_await g.invoke(0x00127558u, 0x0013FF90u);
    c.r[a0].d[0] = text;
    g.cycles(2);
    co_await g.invoke(0x00127558u, 0x0013FF98u);
    set32(c.r[a0], object + 166u);
    c.r[a1].d[0] = text;
    g.cycles(3);
    co_await g.invoke(0x00127440u, 0x0013FFA4u);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

Task destroy_two_arrays_15a8b0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = c.r[a0].w[0];
    set32(c.r[a0], g.read32(object + 356u));
    li(c, a1, 0x0014D560u);
    g.cycles(8);
    co_await g.invoke(0x00101F90u, 0x0015A8D0u);
    g.write32(object + 356u, 0);
    set32(c.r[a0], g.read32(object + 360u));
    li(c, a1, 0x0014D8A0u);
    g.cycles(5);
    co_await g.invoke(0x00101F90u, 0x0015A8E4u);
    g.write32(object + 360u, 0);
    g.cycles(5);
    co_return c.r[v0].d[0];
}
// lote 49
Task hud_request_file_001C6500(Guest &g) {  // pide el archivo, reserva su tamano (+8) y lo lee
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = c.r[a0].w[0];
    g.cycles(5);
    co_await g.invoke(0x00154C20u, 0x001C6514u);
    c.r[a0].d[0] = self;
    g.cycles(2);
    co_await g.invoke(0x00154790u, 0x001C651Cu);
    c.r[a0].d[0] = c.r[v0].d[0];
    g.cycles(2);
    co_await g.invoke(0x00100270u, 0x001C6524u);
    g.write32(object + 8u, c.r[v0].w[0]);
    c.r[a0].d[0] = self;
    li(c, a1, g.read32(object + 8u));
    li(c, a2, 0u);
    li(c, a3, 0u);
    g.cycles(6);
    co_await g.invoke(0x001549B0u, 0x001C653Cu);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

Task clear_and_delete_1c76a0(Guest &g) {  // destructor: tres palabras a cero y libera si a1 (16 bits) > 0
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = c.r[a0].w[0];
    g.cycles(6);
    if (self != 0u) {
        c.r[v0].sd[0] = static_cast<std::int16_t>(c.r[a1].w[0]);
        g.write32(object, 0);
        g.write32(object + 4u, 0);
        g.write32(object + 8u, 0);
        g.cycles(6);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            co_await g.invoke(0x00100400u, 0x001C76D8u);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(5);
    co_return self;
}

Task set_table_and_delete(Guest &g, std::uint32_t table, std::uint32_t offset, std::uint32_t back) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = c.r[a0].w[0];
    c.r[v0].d[0] = self;
    g.cycles(6);
    if (self != 0u) {
        c.r[v0].sd[0] = static_cast<std::int16_t>(c.r[a1].w[0]);
        li(c, v1, table);
        g.write32(object + offset, table);
        g.cycles(6);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            co_await g.invoke(0x00100400u, back);
        }
        c.r[v0].d[0] = self;
        g.cycles(1);
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

Task destroy_316ce0(Guest &g) { return set_table_and_delete(g, 0x004CBE70u, 64u, 0x00316D18u); }

Task destroy_316d90(Guest &g) { return set_table_and_delete(g, 0x004CBE80u, 4u, 0x00316DC8u); }

Task clear_if_owned_316ee0(Guest &g) {  // si 00321AA0 lo pide y *a1 es este objeto, lo pone a cero
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = c.r[a0].w[0];
    const std::uint32_t slot = c.r[a1].w[0];
    li(c, a0, g.read32(object + 72u));
    g.cycles(8);
    co_await g.invoke(0x00321AA0u, 0x00316F00u);
    g.cycles(2);
    if (c.r[v0].d[0] != 0u) {
        li(c, v1, g.read32(slot));
        g.cycles(3);
        if (c.r[v1].d[0] == self) {
            g.write32(slot, 0);
            g.cycles(1);
        }
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

Task delete_child_317130(Guest &g) {  // byte +36 a cero; borra por su tabla el hijo de +44
    Cpu &c = *g.c;
    const std::uint32_t object = c.r[a0].w[0];
    g.write8(object + 36u, 0);
    li(c, a0, g.read32(object + 44u));
    g.cycles(8);
    if (c.r[a0].d[0] != 0u) {
        li(c, t9, g.read32(c.r[a0].w[0] + 52u));
        li(c, t9, g.read32(c.r[t9].w[0] + 8u));
        li(c, a1, 1u);
        g.cycles(6);
        co_await g.invoke(c.r[t9].w[0], 0x00317168u);
        g.write32(object + 44u, 0);
        g.cycles(1);
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}
// lote 50
Task destroy_31c670(Guest &g) { return set_table_and_delete(g, 0x004CC248u, 0u, 0x0031C6A8u); }

Task destroy_31f080(Guest &g) { return set_table_and_delete(g, 0x004CC480u, 48u, 0x0031F0B8u); }

Task destroy_326490(Guest &g) { return set_table_and_delete(g, 0x004CC7E8u, 20u, 0x003264C8u); }

Task destroy_3292d0(Guest &g) { return set_table_and_delete(g, 0x004CCA00u, 48u, 0x00329308u); }

Task destroy_329650(Guest &g) { return set_table_and_delete(g, 0x004CCA10u, 0u, 0x00329688u); }

Task destroy_329c50(Guest &g) { return set_table_and_delete(g, 0x004C2090u, 32u, 0x00329C88u); }

Task release_child_3173e0(Guest &g) {  // limpia +36 y suelta el hijo de +44 por su metodo virtual
    Cpu &c = *g.c;
    const std::uint32_t object = c.r[a0].w[0];
    g.write8(object + 36u, 0);
    li(c, a0, g.read32(object + 44u));
    g.cycles(8);
    if (c.r[a0].d[0] != 0u) {
        set32(c.r[t9], g.read32(c.r[a0].w[0] + 52u));
        set32(c.r[t9], g.read32(c.r[t9].w[0] + 8u));
        li(c, a1, 1u);
        g.cycles(6);
        co_await g.invoke(c.r[t9].w[0], 0x00317418u);
        g.write32(object + 44u, 0);
        g.cycles(1);
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

Task release_child_15b2b0(Guest &g) {  // si +12 esta puesto, lo borra y suelta el hijo de +8; deja +8 en cero
    Cpu &c = *g.c;
    const std::uint32_t object = c.r[a0].w[0];
    c.r[v1].d[0] = g.read8(object + 12u);
    g.cycles(6);
    if (c.r[v1].d[0] != 0u) {
        g.write8(object + 12u, 0);
        li(c, a0, g.read32(object + 8u));
        g.cycles(4);
        if (c.r[a0].d[0] != 0u) {
            set32(c.r[t9], g.read32(c.r[a0].w[0] + 12u));
            set32(c.r[t9], g.read32(c.r[t9].w[0] + 8u));
            li(c, a1, 1u);
            g.cycles(4);
            co_await g.invoke(c.r[t9].w[0], 0x0015B2E8u);
        }
        g.write32(object + 8u, 0);
        g.cycles(1);
    }
    g.write32(object + 8u, 0);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

Task call_slot_30dcd8(Guest &g) {  // llama la funcion [a2] de la tabla de la entrada a1 (68 bytes c/u) si hay tabla
    Cpu &c = *g.c;
    set32(c.r[v0], c.r[a1].w[0] << 4);
    set32(c.r[v0], c.r[v0].w[0] + c.r[a1].w[0]);
    c.r[a1].d[0] = c.r[a3].d[0];
    set32(c.r[v0], c.r[v0].w[0] << 2);
    set32(c.r[v1], c.r[a0].w[0] + c.r[v0].w[0]);
    li(c, v0, 0u);
    li(c, t1, g.read32(c.r[v1].w[0] + 7988u));
    set32(c.r[a2], c.r[a2].w[0] << 2);
    li(c, a3, 0u);
    set32(c.r[v1], c.r[a2].w[0] + c.r[t1].w[0]);
    c.r[a2].d[0] = c.r[t0].d[0];
    g.cycles(14);
    if (c.r[t1].d[0] != 0u) {
        li(c, v0, g.read32(c.r[v1].w[0]));
        g.cycles(3);
        co_await g.invoke(c.r[v0].w[0], 0x0030DD1Cu);
    }
    g.cycles(3);
    co_return c.r[v0].d[0];
}

Task locked_remove_3204b0(Guest &g) {  // bajo el candado de 0x4EE1F8, pasa el campo +4 a 00322440 y lo devuelve
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = c.r[a0].w[0];
    set32(c.r[a0], c.r[gp].w[0] - 28664u);
    g.cycles(7);
    co_await g.invoke(0x0031F2B0u, 0x003204CCu);
    const std::uint32_t field = g.read32(object + 4u);
    c.r[a0].d[0] = self;
    li(c, a1, field);
    g.cycles(4);
    co_await g.invoke(0x00322440u, 0x003204DCu);
    set32(c.r[a0], c.r[gp].w[0] - 28664u);
    g.cycles(2);
    co_await g.invoke(0x0031F260u, 0x003204E4u);
    li(c, v0, field);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

Task lazy_start(Guest &g, std::uint32_t target, std::uint32_t back) {  // la primera vez reubica +8, llama target y marca +12
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = c.r[a0].w[0];
    li(c, v1, g.read32(object + 12u));
    g.cycles(6);
    if (c.r[v1].d[0] == 0u) {
        li(c, v0, g.read32(object + 8u));
        g.cycles(3);
        if (c.r[v0].d[0] != 0u) {
            set32(c.r[v0], object + c.r[v0].w[0]);
            g.write32(object + 8u, c.r[v0].w[0]);
            g.cycles(2);
        }
        li(c, a0, g.read32(object + 8u));
        c.r[a1].d[0] = self;
        g.cycles(3);
        co_await g.invoke(target, back);
        li(c, v1, 1u);
        g.write32(object + 12u, 1u);
        g.cycles(2);
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

Task lazy_start_13d0a0(Guest &g) { return lazy_start(g, 0x0013D0F0u, 0x0013D0D8u); }

Task lazy_start_1481e0(Guest &g) { return lazy_start(g, 0x00148230u, 0x00148218u); }

Task lazy_start_148430(Guest &g) { return lazy_start(g, 0x00148480u, 0x00148468u); }

Task lazy_start_148540(Guest &g) { return lazy_start(g, 0x00148590u, 0x00148578u); }

Task is_idle_or_done_1884a0(Guest &g) {  // 1 si 0013EE30 da 0 o 3
    Cpu &c = *g.c;
    li(c, v0, g.read32(c.r[a0].w[0] + 4u));
    li(c, a0, g.read32(c.r[v0].w[0] + 256u));
    g.cycles(7);
    co_await g.invoke(0x0013EE30u, 0x001884BCu);
    li(c, v1, 3u);
    g.cycles(3);
    std::uint64_t result = 1u;
    if (c.r[v0].d[0] == 3u) {
        g.cycles(6);
    } else if (c.r[v0].d[0] == 0u) {
        g.cycles(8);
    } else {
        result = 0u;
        g.cycles(8);
    }
    c.r[v0].d[0] = result;
    co_return result;
}

Task construct_220240(Guest &g) {  // constructor: base 00319500, tabla, campos en cero y subobjeto en +64
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = c.r[a0].w[0];
    li(c, a1, 0u);
    g.cycles(6);
    co_await g.invoke(0x00319500u, 0x00220258u);
    set32(c.r[a0], object + 64u);
    li(c, v0, 0x004C3590u);
    g.write32(object, 0x004C3590u);
    g.write16(object + 48u, 0);
    g.write32(object + 52u, 0);
    g.write8(object + 56u, 0);
    g.write32(object + 60u, 0);
    g.cycles(9);
    co_await g.invoke(0x00329320u, 0x0022027Cu);
    c.r[v0].d[0] = self;
    g.cycles(5);
    co_return self;
}

Task get_pair_2f9938(Guest &g) {  // entrada de 002FA858: deja sus campos +12 y +16 en *a1 y *a2; -1 si no hay
    Cpu &c = *g.c;
    const std::uint32_t first = c.r[a1].w[0];
    const std::uint32_t second = c.r[a2].w[0];
    g.cycles(7);
    co_await g.invoke(0x002FA858u, 0x002F9954u);
    c.r[v1].d[0] = c.r[v0].d[0];
    li(c, v0, 0xFFFFFFFFu);
    g.cycles(3);
    if (c.r[v1].d[0] != 0u) {
        li(c, a0, g.read32(c.r[v1].w[0] + 12u));
        li(c, v0, 0u);
        g.write32(first, c.r[a0].w[0]);
        li(c, v1, g.read32(c.r[v1].w[0] + 16u));
        g.write32(second, c.r[v1].w[0]);
        g.cycles(5);
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

Task check_event_2ffdb8(Guest &g) {  // solo para a1 == 0x80000: 1 si 002FC6E8 y 002FC708 dan cero
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const bool ours = c.r[a1].d[0] == 0x80000u;
    li(c, v1, 0x80000u);
    li(c, v0, 0u);
    g.cycles(7);
    if (ours) {
        g.cycles(2);
        co_await g.invoke(0x002FC6E8u, 0x002FFDDCu);
        c.r[a0].d[0] = self;
        g.cycles(2);
        if (c.r[v0].d[0] == 0u) {
            g.cycles(2);
            co_await g.invoke(0x002FC708u, 0x002FFDECu);
            if (c.r[v0].d[0] == 0u) {
                li(c, v0, 1u);
                g.cycles(2);
            } else {
                li(c, v0, 0u);
                g.cycles(3);  // beqlz sin salto + move
            }
        } else {
            li(c, v0, 0u);
            g.cycles(1);
        }
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

Task query_slot_303e10(Guest &g) {  // si la ranura de +13868 esta activa y libre, pregunta a 002E2AB8 si devuelve 0
    Cpu &c = *g.c;
    const std::uint32_t object = c.r[a0].w[0];
    set32(c.r[a1], object + 13868u);
    li(c, v0, 0u);
    set32(c.r[v1], object + 3648u);
    li(c, a2, g.read32(c.r[a1].w[0] + 4u));
    set32(c.r[t0], object + 3560u);
    g.cycles(8);
    if (c.r[a2].sd[0] < 0) {
        g.cycles(3);
        co_return c.r[v0].d[0];
    }
    li(c, v1, g.read32(c.r[v1].w[0]));
    if (c.r[v1].d[0] != 0u) {
        g.cycles(5);
        co_return c.r[v0].d[0];
    }
    c.r[a0].d[0] = c.r[a2].d[0];
    li(c, a2, g.read32(c.r[t0].w[0] + 36u));
    li(c, a1, g.read32(c.r[a1].w[0] + 8u));
    li(c, a3, g.read32(c.r[t0].w[0] + 40u));
    g.cycles(8);
    co_await g.invoke(0x002E2AB8u, 0x00303E50u);
    c.r[v0].d[0] = c.r[v0].d[0] == 0u ? 1u : 0u;
    g.cycles(4);
    co_return c.r[v0].d[0];
}

Task poll_3062e0(Guest &g) {  // con error pendiente (002FE778) avisa 0xFF000183 y da 0; si no, 00306338 != 0
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    g.cycles(5);
    co_await g.invoke(0x002FE778u, 0x003062F4u);
    c.r[a0].d[0] = self;
    li(c, a1, 0xFF000183u);
    g.cycles(4);
    if (c.r[v0].d[0] != 0u) {
        li(c, a0, 0u);
        g.cycles(2);
        co_await g.invoke(0x002FE558u, 0x0030630Cu);
        li(c, v0, 0u);
        g.cycles(2);
    } else {
        g.cycles(2);
        co_await g.invoke(0x00306338u, 0x00306320u);
        c.r[v0].d[0] = c.r[v0].d[0] != 0u ? 1u : 0u;
        g.cycles(1);
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}
// lote 51
Task fetch_byte_30f978(Guest &g) {  // *a1 = -1; si 0030F320 da algo, *a1 = byte +4 del registro (+4 del objeto) + 128
    Cpu &c = *g.c;
    const std::uint32_t object = c.r[a0].w[0], out = c.r[a1].w[0];
    li(c, v0, 0xFFFFFFFFu);
    g.write32(out, 0xFFFFFFFFu);
    li(c, v1, g.read32(object + 4u));
    const std::uint32_t record = c.r[v1].w[0] + 128u;
    g.cycles(10);
    co_await g.invoke(0x0030F320u, 0x0030F9A0u);
    if (c.r[v0].d[0] != 0u) {
        c.r[v1].d[0] = g.read8(record + 4u);
        li(c, v0, 1u);
        g.write32(out, c.r[v1].w[0]);
        g.cycles(10);
    } else {
        g.cycles(6);
    }
    co_return c.r[v0].d[0];
}

Task release_311488(Guest &g) {  // si a0 no es nulo: lo marca libre, suelta +40 y +52 y baja el contador 0x406A08
    Cpu &c = *g.c;
    c.r[v0].d[0] = c.r[a0].d[0];
    if (c.r[v0].d[0] == 0u) {
        g.cycles(9);
        co_return c.r[v0].d[0];
    }
    const std::uint32_t object = c.r[v0].w[0];
    li(c, a0, g.read32(object + 40u));
    const std::uint32_t other = g.read32(object + 52u);
    g.write32(object, 0);
    g.cycles(9);
    co_await g.invoke(0x00311CD0u, 0x003114ACu);
    li(c, a0, other);
    g.cycles(2);
    co_await g.invoke(0x003109D0u, 0x003114B4u);
    li(c, v1, 0x00406A08u);
    li(c, v0, g.read32(0x00406A08u) - 1u);
    g.write32(0x00406A08u, c.r[v0].w[0]);
    g.cycles(9);
    co_return c.r[v0].d[0];
}

Task construct_3164f0(Guest &g) {  // tres ceros y cinco 1.0; matriz identidad en +32
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = c.r[a0].w[0];
    li(c, v0, 0x3F800000u);
    g.write32(object + 4u, 0);
    g.write32(object + 8u, 0);
    g.write32(object + 12u, 0);
    g.write32(object, 0x3F800000u);
    g.write32(object + 16u, 0x3F800000u);
    g.write32(object + 20u, 0x3F800000u);
    g.write32(object + 24u, 0x3F800000u);
    g.write32(object + 28u, 0x3F800000u);
    li(c, a0, object + 32u);
    g.cycles(15);
    co_await g.invoke(0x00322CE0u, 0x0031652Cu);
    c.r[v0].d[0] = self;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

Task construct_317850(Guest &g) {  // base 00316DE0, tabla en +4, enlace +8 a +12 y limpia la lista
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = c.r[a0].w[0];
    g.cycles(5);
    co_await g.invoke(0x00316DE0u, 0x00317864u);
    li(c, v1, 0x004CBF10u);
    li(c, v0, object + 8u);
    li(c, a0, object + 12u);
    g.write32(object + 4u, 0x004CBF10u);
    li(c, a1, 32u);
    g.write32(object + 8u, c.r[a0].w[0]);
    li(c, a2, 0u);
    g.cycles(9);
    co_await g.invoke(0x00321E50u, 0x00317888u);
    g.write8(object + 36u, 0);
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

Task replace_link_319350(Guest &g) {  // si hay enlace en +36, lo pasa por 00322440 (desplazado 64) y guarda el resultado
    Cpu &c = *g.c;
    const std::uint32_t object = c.r[a0].w[0];
    li(c, v1, g.read32(object + 36u));
    if (c.r[v1].d[0] == 0u) {
        g.cycles(10);
        co_return c.r[v0].d[0];
    }
    li(c, a0, c.r[v1].w[0] + 64u);
    g.cycles(10);
    if (c.r[a1].d[0] != 0u) {
        li(c, a1, c.r[a1].w[0] + 64u);
        g.cycles(1);
    }
    co_await g.invoke(0x00322440u, 0x0031937Cu);
    c.r[v1].d[0] = c.r[v0].d[0];
    g.cycles(8);
    if (c.r[v1].d[0] != 0u) {
        li(c, v1, c.r[v1].w[0] - 64u);
        g.cycles(1);
    }
    g.write32(object + 36u, c.r[v1].w[0]);
    co_return c.r[v0].d[0];
}

Task copy_record_329600(Guest &g) {  // copia +4, 6 bytes desde +8 (00124CB8) y el byte +14
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t target = c.r[a0].w[0], source = c.r[a1].w[0];
    li(c, v0, g.read32(source + 4u));
    li(c, a2, 6u);
    g.write32(target + 4u, c.r[v0].w[0]);
    li(c, a1, source + 8u);
    li(c, a0, target + 8u);
    g.cycles(12);
    co_await g.invoke(0x00124CB8u, 0x00329630u);
    c.r[v1].d[0] = g.read8(source + 14u);
    c.r[v0].d[0] = self;
    g.write8(target + 14u, c.r[v1].w[0]);
    g.cycles(8);
    co_return c.r[v0].d[0];
}

Task construct_32ced0(Guest &g) {  // base 003169D0, dos tablas (+0, +64) y cuatro campos en cero
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = c.r[a0].w[0];
    g.cycles(5);
    co_await g.invoke(0x003169D0u, 0x0032CEE4u);
    g.write32(object + 144u, 0);
    g.write32(object + 148u, 0);
    g.write32(object, 0x004CCDC0u);
    g.write32(object + 208u, 0);
    g.write32(object + 212u, 0);
    g.write32(object + 64u, 0x004CCDE8u);
    c.r[v0].d[0] = self;
    g.cycles(15);
    co_return c.r[v0].d[0];
}

// Llama el metodo de +28 con el argumento sacado del juego (+8, desplazado 672) y arma el aviso en +12.
Task notify_owner(Guest &g, std::uint32_t after_game, std::uint32_t after_method) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = c.r[a0].w[0];
    g.cycles(5);
    co_await g.invoke(0x001363C0u, after_game);
    li(c, a1, g.read32(c.r[v0].w[0] + 8u));
    g.cycles(3);
    if (c.r[a1].d[0] != 0u) {
        li(c, a1, c.r[a1].w[0] + 672u);
        g.cycles(1);
    }
    set32(c.r[t9], g.read32(object + 8u));
    set32(c.r[t9], g.read32(c.r[t9].w[0] + 28u));
    c.r[a0].d[0] = self;
    g.cycles(4);
    co_await g.invoke(c.r[t9].w[0], after_method);
    li(c, a0, g.read32(object + 12u));
    li(c, v1, 1u);
    g.write8(c.r[a0].w[0] + 8u, 0);
    g.write32(c.r[a0].w[0], 1u);
    g.cycles(8);
    co_return c.r[v0].d[0];
}
Task notify_148d50(Guest &g) { return notify_owner(g, 0x00148D64u, 0x00148D84u); }
Task notify_149880(Guest &g) { return notify_owner(g, 0x00149894u, 0x001498B4u); }
Task notify_14a670(Guest &g) { return notify_owner(g, 0x0014A684u, 0x0014A6A4u); }
Task notify_14af40(Guest &g) { return notify_owner(g, 0x0014AF54u, 0x0014AF74u); }
Task notify_14b940(Guest &g) { return notify_owner(g, 0x0014B954u, 0x0014B974u); }

Task start_once_148f70(Guest &g) {  // una sola vez (+148): metodo del miembro +48 y metodo del objeto de +180
    Cpu &c = *g.c;
    const std::uint32_t object = c.r[a0].w[0];
    c.r[v1].d[0] = g.read8(object + 148u);
    if (c.r[v1].d[0] != 0u) {
        g.cycles(10);
        co_return c.r[v0].d[0];
    }
    li(c, v0, 1u);
    g.write8(object + 148u, 1);
    set32(c.r[t9], g.read32(object + 56u));
    set32(c.r[t9], g.read32(c.r[t9].w[0] + 12u));
    li(c, a0, object + 48u);
    g.cycles(12);
    co_await g.invoke(c.r[t9].w[0], 0x00148FA0u);
    li(c, a0, g.read32(object + 180u));
    set32(c.r[t9], g.read32(c.r[a0].w[0] + 8u));
    set32(c.r[t9], g.read32(c.r[t9].w[0] + 12u));
    g.cycles(5);
    co_await g.invoke(c.r[t9].w[0], 0x00148FB4u);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

Task start_once_149ab0(Guest &g) {  // como 00148F70 con las dos llamadas al reves
    Cpu &c = *g.c;
    const std::uint32_t object = c.r[a0].w[0];
    c.r[v1].d[0] = g.read8(object + 148u);
    if (c.r[v1].d[0] != 0u) {
        g.cycles(10);
        co_return c.r[v0].d[0];
    }
    li(c, v0, 1u);
    g.write8(object + 148u, 1);
    li(c, a0, g.read32(object + 180u));
    set32(c.r[t9], g.read32(c.r[a0].w[0] + 8u));
    set32(c.r[t9], g.read32(c.r[t9].w[0] + 12u));
    g.cycles(13);
    co_await g.invoke(c.r[t9].w[0], 0x00149AE4u);
    set32(c.r[t9], g.read32(object + 56u));
    set32(c.r[t9], g.read32(c.r[t9].w[0] + 12u));
    li(c, a0, object + 48u);
    g.cycles(4);
    co_await g.invoke(c.r[t9].w[0], 0x00149AF4u);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

Task shut_down_15a770(Guest &g) {  // borra el hijo de +8 y suelta +4 y +0
    Cpu &c = *g.c;
    const std::uint32_t object = c.r[a0].w[0];
    li(c, a0, g.read32(object + 8u));
    g.cycles(7);
    if (c.r[a0].d[0] != 0u) {
        set32(c.r[t9], g.read32(c.r[a0].w[0] + 8u));
        set32(c.r[t9], g.read32(c.r[t9].w[0] + 8u));
        li(c, a1, 1u);
        g.cycles(4);
        co_await g.invoke(c.r[t9].w[0], 0x0015A79Cu);
    }
    g.write32(object + 8u, 0);
    li(c, a0, g.read32(object + 4u));
    li(c, a1, 0u);
    g.cycles(4);
    co_await g.invoke(0x002B7430u, 0x0015A7ACu);
    li(c, a0, g.read32(object));
    g.cycles(2);
    co_await g.invoke(0x00151250u, 0x0015A7B4u);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

Task shut_down_188970(Guest &g) {  // metodo del miembro +64 del hijo +0, limpia +384 y suelta +8 y +4
    Cpu &c = *g.c;
    const std::uint32_t object = c.r[a0].w[0];
    const std::uint32_t child = g.read32(object);
    set32(c.r[t9], g.read32(child + 72u));
    set32(c.r[t9], g.read32(c.r[t9].w[0] + 24u));
    li(c, a0, child + 64u);
    g.cycles(10);
    co_await g.invoke(c.r[t9].w[0], 0x00188998u);
    g.write8(child + 384u, 0);
    li(c, a0, g.read32(object + 8u));
    li(c, a1, 0u);
    g.cycles(4);
    co_await g.invoke(0x002B7430u, 0x001889A8u);
    li(c, a0, g.read32(object + 4u));
    g.cycles(2);
    co_await g.invoke(0x00151250u, 0x001889B0u);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

Task forward_220290(Guest &g) {  // si +56 esta en cero: 0014CB60 sobre +60 y 003191A0(objeto, a1)
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0], argument = c.r[a1].d[0];
    const std::uint32_t object = c.r[a0].w[0];
    c.r[v1].d[0] = g.read8(object + 56u);
    if (c.r[v1].d[0] != 0u) {
        g.cycles(13);
        co_return c.r[v0].d[0];
    }
    li(c, a0, g.read32(object + 60u));
    g.cycles(11);
    if (c.r[a0].d[0] != 0u) {
        g.cycles(2);
        co_await g.invoke(0x0014CB60u, 0x002202C4u);
    }
    c.r[a0].d[0] = self;
    c.r[a1].d[0] = argument;
    g.cycles(3);
    co_await g.invoke(0x003191A0u, 0x002202D0u);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

Task call_hook_2faa80(Guest &g) {  // si 0030B5E0(a0, 6) acepta, llama la funcion registrada en (+8460)->+20
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0], argument = c.r[a1].d[0];
    const std::uint32_t object = c.r[a0].w[0];
    li(c, a1, 6u);
    g.cycles(8);
    co_await g.invoke(0x0030B5E0u, 0x002FAAA0u);
    if (c.r[v0].d[0] == 0u) {
        g.cycles(6);
        co_return c.r[v0].d[0];
    }
    li(c, v0, g.read32(object + 8460u));
    li(c, v0, g.read32(c.r[v0].w[0] + 20u));
    c.r[a0].d[0] = self;
    g.cycles(6);
    if (c.r[v0].d[0] != 0u) {
        c.r[a1].d[0] = argument;
        g.cycles(2);
        co_await g.invoke(c.r[v0].w[0], 0x002FAAC0u);
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

Task call_slot_2fad60(Guest &g) {  // si 0030B5E0(a0, 6) acepta, 0030DCD8(a0, 3, 8, a1, 0)
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0], argument = c.r[a1].d[0];
    li(c, a1, 6u);
    g.cycles(8);
    co_await g.invoke(0x0030B5E0u, 0x002FAD80u);
    c.r[a0].d[0] = self;
    c.r[a3].d[0] = argument;
    li(c, a1, 3u);
    li(c, a2, 8u);
    li(c, t0, 0u);
    g.cycles(6);
    if (c.r[v0].d[0] != 0u) {
        g.cycles(2);
        co_await g.invoke(0x0030DCD8u, 0x002FADA0u);
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

Task query_307c20(Guest &g) {  // 1 si 00307080 da cero o si +8120->+4296 vale 1; si no, si +4276 es >= 3
    Cpu &c = *g.c;
    const std::uint32_t object = c.r[a0].w[0];
    g.cycles(5);
    co_await g.invoke(0x00307080u, 0x00307C34u);
    li(c, a1, 1u);
    if (c.r[v0].d[0] == 0u) {
        li(c, v0, 1u);
        g.cycles(8);
        co_return c.r[v0].d[0];
    }
    li(c, a0, g.read32(object + 8120u));
    li(c, a0, c.r[a0].w[0] + 4264u);
    li(c, v1, g.read32(c.r[a0].w[0] + 32u));
    li(c, v0, 1u);
    if (c.r[v1].d[0] == 1u) {
        g.cycles(11);
        co_return c.r[v0].d[0];
    }
    li(c, v0, static_cast<std::int32_t>(g.read32(c.r[a0].w[0] + 12u)) < 3 ? 0u : 1u);
    g.cycles(14);
    co_return c.r[v0].d[0];
}

// lote l95. Las funciones de cada grupo son iguales salvo por sus constantes: los puntos de retorno salen de la direccion (base).

// Metodo 32 del objeto en a0+8, despues FUN_0013EE30 sobre [a0+12]; si devuelve 1, escribe 2 en ese objeto y cambia +12 por la palabra 36
// de get_game_001363C0.
Task advance_child_12(Guest &g, std::uint32_t base) {
    Cpu &c = *g.c;
    const std::uint32_t self = c.r[a0].w[0];
    const std::uint32_t metodo = g.read32(g.read32(self + 8u) + 32u);
    g.cycles(7);
    co_await g.invoke(metodo, base + 0x1Cu);
    const std::uint64_t hijo = word(g.read32(self + 12u));
    g.cycles(3);
    c.r[a0].d[0] = hijo;
    co_await g.invoke(0x0013EE30u, base + 0x28u);
    li(c, v1, 1u);
    g.cycles(3);
    if (c.r[v0].d[0] == c.r[v1].d[0]) {
        li(c, v0, 2u);
        g.cycles(3);
        g.write32(hijo, 2u);
        co_await g.invoke(0x001363C0u, base + 0x48u);
        li(c, v1, g.read32(c.r[v0].w[0] + 36u));
        g.cycles(3);
        g.write32(hijo + 12u, c.r[v1].w[0]);
        co_await g.loop(base + 0x34u);  // salto hacia atras del original
    }
    g.cycles(2);
    g.cycles(3);
    co_return c.r[v0].d[0];
}
Task FUN_00148CF0(Guest &g) { return advance_child_12(g, 0x00148CF0u); }  // FUN_00148CF0
Task FUN_00149820(Guest &g) { return advance_child_12(g, 0x00149820u); }  // FUN_00149820
Task FUN_0014A610(Guest &g) { return advance_child_12(g, 0x0014A610u); }  // FUN_0014A610
Task FUN_0014AEE0(Guest &g) { return advance_child_12(g, 0x0014AEE0u); }  // FUN_0014AEE0
Task FUN_0014B8E0(Guest &g) { return advance_child_12(g, 0x0014B8E0u); }  // FUN_0014B8E0

// Entre FUN_0031F2B0 y FUN_0031F260: si el recurso [[a0+miembro]+16] esta vacio lo pide (FUN_0010F140, FUN_0010FFA8) y guarda el
// resultado en miembro-4; llama a FUN_00321C40 con a1 y a2 (a2 negativo = el numero de ese recurso).
Task play_on_member(Guest &g, std::uint32_t base, std::uint32_t miembro, std::uint32_t clase, std::uint32_t resta) {
    Cpu &c = *g.c;
    std::uint64_t indice = c.r[a2].d[0];
    const std::uint32_t self = c.r[a0].w[0];
    const std::uint64_t dato = c.r[a1].d[0];
    g.cycles(10);
    li(c, a0, c.r[gp].w[0] - 28664u);
    co_await g.invoke(0x0031F2B0u, base + 0x28u);
    li(c, v0, g.read32(self + miembro));
    li(c, v0, g.read32(c.r[v0].w[0] + 16u));
    g.cycles(4);
    const bool vacio = c.r[v0].d[0] == 0;
    li(c, a1, 0x00320000u);
    if (vacio) {
        li(c, a0, clase);
        li(c, a1, c.r[a1].w[0] - resta);
        g.cycles(4);
        li(c, a2, 0u - 1u);
        co_await g.invoke(0x0010F140u, base + 0x78u);
        g.write32(self + miembro - 4u, c.r[v0].w[0]);
        g.cycles(3);
        li(c, a0, clase);
        co_await g.invoke(0x0010FFA8u, base + 0x84u);
        g.cycles(2);
        co_await g.loop(base + 0x38u);  // salto hacia atras del original
    }
    g.cycles(2);
    if (static_cast<std::int64_t>(indice) < 0) {
        li(c, v0, g.read32(self + miembro));
        indice = word(g.read32(c.r[v0].w[0] + 16u));
        g.cycles(2);
    }
    li(c, a0, g.read32(self + miembro));
    c.r[a1].d[0] = dato;
    g.cycles(4);
    c.r[a2].d[0] = indice;
    co_await g.invoke(0x00321C40u, base + 0x58u);
    g.cycles(2);
    li(c, a0, c.r[gp].w[0] - 28664u);
    co_await g.invoke(0x0031F260u, base + 0x60u);
    g.cycles(2);
    g.cycles(5);
    co_return c.r[v0].d[0];
}
Task FUN_0031F370(Guest &g) { return play_on_member(g, 0x0031F370u, 260u, 1u, 2816u); }  // FUN_0031F370
Task FUN_0031F920(Guest &g) { return play_on_member(g, 0x0031F920u, 196u, 3u, 1360u); }  // FUN_0031F920
Task FUN_0031FBE0(Guest &g) { return play_on_member(g, 0x0031FBE0u, 164u, 2u, 656u); }  // FUN_0031FBE0

// Entre FUN_0031F250 y FUN_0031F240: reserva 20 bytes (FUN_003205E0), si hay memoria los construye; siempre llama a FUN_00321590 con
// [gp-28656] y el nodo (o 0). Devuelve 0.
Task add_node_to_list(Guest &g, std::uint32_t base, std::uint32_t corrimiento, std::uint32_t tabla) {
    Cpu &c = *g.c;
    li(c, a0, c.r[gp].w[0] - 28664u);
    g.cycles(6);
    co_await g.invoke(0x0031F250u, base + 0x18u);
    g.cycles(2);
    li(c, a0, 20u);
    co_await g.invoke(0x003205E0u, base + 0x20u);
    g.cycles(2);
    const std::uint64_t nodo = c.r[v0].d[0];
    if (c.r[v0].d[0] != 0) {
        std::uint64_t lista = word(g.read32(c.r[gp].w[0] - 28656u));
        g.cycles(3);
        const bool sin_lista = lista == 0;
        c.r[a0].d[0] = nodo;
        if (!sin_lista) {
            lista = word(static_cast<std::uint32_t>(lista) + corrimiento);
            g.cycles(1);
        }
        g.cycles(2);
        co_await g.invoke(0x00322DF0u, base + 0x40u);
        li(c, v0, 0x004C0000u);
        li(c, a0, 0x004D0000u);
        li(c, v0, c.r[v0].w[0] - 10416u);
        li(c, a0, c.r[a0].w[0] - 14944u);
        g.write32(nodo, c.r[v0].w[0]);
        li(c, v1, 32u);
        g.write32(nodo + 4u, 0u);
        li(c, v0, 0x004D0000u);
        g.write32(nodo, c.r[a0].w[0]);
        li(c, v0, c.r[v0].w[0] - tabla);
        g.write32(nodo + 8u, static_cast<std::uint32_t>(lista));
        g.write32(nodo + 12u, c.r[v1].w[0]);
        g.write32(nodo + 16u, 0u);
        g.write32(nodo, c.r[v0].w[0]);
        g.cycles(14);
    }
    li(c, a0, g.read32(c.r[gp].w[0] - 28656u));
    g.cycles(3);
    c.r[a1].d[0] = nodo;
    co_await g.invoke(0x00321590u, base + 0x84u);
    g.cycles(2);
    li(c, a0, c.r[gp].w[0] - 28664u);
    co_await g.invoke(0x0031F240u, base + 0x8Cu);
    c.r[v0].d[0] = 0;
    g.cycles(6);
    co_return c.r[v0].d[0];
}
Task FUN_0031F500(Guest &g) { return add_node_to_list(g, 0x0031F500u, 156u, 15072u); }  // FUN_0031F500
Task FUN_0031FAB0(Guest &g) { return add_node_to_list(g, 0x0031FAB0u, 148u, 15040u); }  // FUN_0031FAB0
Task FUN_0031FD70(Guest &g) { return add_node_to_list(g, 0x0031FD70u, 144u, 15024u); }  // FUN_0031FD70

// Suelta los dos objetos de a0+primero y a0+segundo llamando al metodo 8 de su tabla con a1 = 1; el primero solo si el bit 0 de
// a0+indicador esta apagado. Devuelve 1.
Task release_two_members(Guest &g, std::uint32_t base, std::uint32_t primero, std::uint32_t indicador, std::uint32_t segundo,
                         std::uint32_t tabla) {
    Cpu &c = *g.c;
    const std::uint32_t self = c.r[a0].w[0];
    li(c, a0, g.read32(self + primero));
    g.cycles(7);
    if (c.r[a0].d[0] != 0) {
        li(c, v0, g.read32(self + indicador));
        c.r[v0].d[0] &= 1ull;
        g.cycles(4);
        if (c.r[v0].d[0] == 0) {
            g.cycles(2);
            if (c.r[a0].d[0] != 0) {
                const std::uint32_t metodo = g.read32(g.read32(c.r[a0].w[0] + tabla) + 8u);
                g.cycles(4);
                li(c, a1, 1u);
                co_await g.invoke(metodo, base + 0x44u);
            }
        }
        g.write32(self + primero, 0u);
        g.write32(self + indicador, 0u);
        g.cycles(2);
    }
    li(c, a0, g.read32(self + segundo));
    g.cycles(3);
    if (c.r[a0].d[0] != 0) {
        g.cycles(2);
        if (c.r[a0].d[0] != 0) {
            const std::uint32_t metodo = g.read32(g.read32(c.r[a0].w[0] + 16u) + 8u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(metodo, base + 0x70u);
        }
        g.write32(self + segundo, 0u);
        g.cycles(1);
    }
    li(c, v0, 1u);
    g.cycles(5);
    co_return c.r[v0].d[0];
}
Task FUN_003244A0(Guest &g) { return release_two_members(g, 0x003244A0u, 128u, 148u, 132u, 20u); }  // FUN_003244A0
Task FUN_003261C0(Guest &g) { return release_two_members(g, 0x003261C0u, 240u, 252u, 248u, 24u); }  // FUN_003261C0

// Mientras FUN_0013EE30 de [a0+12] devuelva 1 y el metodo 32 de ese objeto devuelva 0, avanza las partes del objeto con a1.
Task update_parts_of_child(Guest &g, std::uint32_t base, std::uint32_t quinta) {
    Cpu &c = *g.c;
    const std::uint32_t self = c.r[a0].w[0];
    li(c, a0, g.read32(self + 12u));
    g.cycles(8);
    const std::uint64_t paso = c.r[a1].d[0];
    co_await g.invoke(0x0013EE30u, base + 0x20u);
    li(c, v1, 1u);
    g.cycles(3);
    if (c.r[v0].d[0] == c.r[v1].d[0]) {
        li(c, a0, g.read32(self + 12u));
        const std::uint32_t listo = g.read32(g.read32(c.r[a0].w[0] + 16u) + 32u);
        g.cycles(5);
        co_await g.invoke(listo, base + 0x48u);
        g.cycles(2);
        if (c.r[v0].d[0] != 0) {
            g.cycles(1);
            g.cycles(4);
            co_return c.r[v0].d[0];
        }
        const std::uint32_t tabla = g.read32(self + 56u);
        li(c, a0, self + 48u);
        const std::uint32_t metodo = g.read32(tabla + 16u);
        g.cycles(5);
        c.r[a1].d[0] = paso;
        co_await g.invoke(metodo, base + 0x64u);
        li(c, a0, g.read32(self + 160u));
        g.cycles(3);
        c.r[a1].d[0] = paso;
        co_await g.invoke(0x0014CB60u, base + 0x70u);
        c.r[a1].d[0] = paso;
        g.cycles(3);
        li(c, a0, self + 208u);
        co_await g.invoke(quinta, base + 0x7Cu);
        g.cycles(2);
        li(c, a0, g.read32(self + 160u));
        co_await g.invoke(0x0014CAF0u, base + 0x84u);
        g.cycles(2);
        co_await g.loop(base + 0x2Cu);  // salto hacia atras del original
    }
    g.cycles(2);
    g.cycles(4);
    co_return c.r[v0].d[0];
}
Task FUN_0014B0E0(Guest &g) { return update_parts_of_child(g, 0x0014B0E0u, 0x0031D280u); }  // FUN_0014B0E0
Task FUN_0014BAE0(Guest &g) { return update_parts_of_child(g, 0x0014BAE0u, 0x0031DB00u); }  // FUN_0014BAE0

// Constructores de paquetes: construyen la base (construct_0032CF90 o FUN_0032CED0), ponen las dos tablas (a0 y a0+64), llaman a las partes con
// (a0, 0, a1 & 0xFFFF, 1, 1), escriben la etiqueta en +48 y +56 y llaman a los metodos de la tabla. Devuelven a0.
void packet_tables(Cpu &c, Guest &g, std::uint64_t self, std::uint32_t tabla_a, std::uint32_t tabla_b) {
    li(c, v1, 0x004D0000u);
    li(c, v0, 0x004D0000u);
    li(c, v1, c.r[v1].w[0] - tabla_a);
    li(c, v0, c.r[v0].w[0] - tabla_b);
    li(c, a3, 1u);
    g.write32(self, c.r[v1].w[0]);
    g.write32(self + 64u, c.r[v0].w[0]);
}
void part_arguments(Cpu &c, std::uint64_t self, std::uint64_t numero) {
    li(c, a3, 1u);
    c.r[a0].d[0] = self;
    c.r[a1].d[0] = 0;
    c.r[a2].d[0] = numero;
    c.r[t0].d[0] = c.r[a3].d[0];
}

// Con etiqueta en el orden (v0, v1, a0) y el metodo 12 con los campos 47..57 de la etiqueta. parte2 y parte3 = 0 si no hay.
Task construct_packet_12(Guest &g, std::uint32_t base, std::uint32_t tabla_a, std::uint32_t tabla_b, std::uint32_t etiqueta,
                         std::uint32_t registros, std::uint32_t parte1, std::uint32_t parte2, std::uint32_t parte3) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    g.cycles(parte2 != 0 ? 8 : 7);
    const std::uint64_t dato = c.r[a1].d[0];
    co_await g.invoke(0x0032CF90u, base + (parte2 != 0 ? 0x20u : 0x1Cu));
    const std::uint64_t numero = dato & 65535ull;
    packet_tables(c, g, self, tabla_a, tabla_b);
    part_arguments(c, self, numero);
    g.cycles(parte2 != 0 ? 13 : 12);
    co_await g.invoke(parte1, base + (parte2 != 0 ? 0x54u : 0x4Cu));
    if (parte2 != 0) {
        part_arguments(c, self, numero);
        g.cycles(6);
        co_await g.invoke(parte2, base + 0x6Cu);
        part_arguments(c, self, numero);
        g.cycles(6);
        co_await g.invoke(parte3, base + 0x84u);
    }
    li(c, v0, etiqueta);
    c.r[v1].d[0] = 32768ull;
    c.r[a0].d[0] = c.r[v0].d[0] | 16384ull;
    li(c, v0, registros);
    st64(static_cast<std::uint32_t>(self) + 56u, c.r[v0].d[0]);
    c.r[v0].d[0] = c.r[a0].d[0] << 32;
    c.r[v0].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
    c.r[a0].d[0] = self;
    st64(static_cast<std::uint32_t>(self) + 48u, c.r[v0].d[0]);
    const std::uint32_t tabla = g.read32(self);
    c.r[v0].d[0] <<= 6;
    c.r[v0].d[0] >>= 53;
    c.r[a1].d[0] = c.r[v0].d[0] << 32;
    const std::uint32_t metodo = g.read32(tabla + 12u);
    g.cycles(16);
    c.r[a1].d[0] = static_cast<std::uint64_t>(c.r[a1].sd[0] >> 32);
    co_await g.invoke(metodo, base + (parte2 != 0 ? 0xC4u : 0x8Cu));
    const std::uint32_t metodo_32 = g.read32(g.read32(self) + 32u);
    c.r[a0].d[0] = self;
    g.cycles(5);
    c.r[a1].d[0] = 32768ull;
    co_await g.invoke(metodo_32, base + (parte2 != 0 ? 0xD8u : 0xA0u));
    const std::uint32_t siguiente = g.read32(self);
    c.r[a1].d[0] = dato;
    const std::uint32_t metodo_28 = g.read32(siguiente + 28u);
    g.cycles(5);
    c.r[a0].d[0] = self;
    co_await g.invoke(metodo_28, base + (parte2 != 0 ? 0xECu : 0xB4u));
    c.r[v0].d[0] = self;
    g.cycles(parte2 != 0 ? 7 : 6);
    co_return c.r[v0].d[0];
}
Task construct_0032A400(Guest &g) { return construct_packet_12(g, 0x0032A400u, 13568u, 13528u, 0x10020000u, 4u, 0x00319AB0u, 0u, 0u); }  // construct_0032A400
Task FUN_0032D320(Guest &g) { return construct_packet_12(g, 0x0032D320u, 12736u, 12696u, 0x300E0000u, 1042u, 0x00319AB0u, 0u, 0u); }  // FUN_0032D320
Task construct_0032B770(Guest &g) { return construct_packet_12(g, 0x0032B770u, 13248u, 13208u, 0x300E0000u, 1042u, 0x00319AB0u, 0x00319930u, 0x00319870u); }  // construct_0032B770
Task construct_0032C430(Guest &g) { return construct_packet_12(g, 0x0032C430u, 13056u, 13016u, 0x300E0000u, 1042u, 0x00319AB0u, 0x003199F0u, 0x00319930u); }  // construct_0032C430

// Con etiqueta en el orden (v0, a1, v1) y sin el metodo 12. parte3 = 0 si no hay.
Task construct_packet_32(Guest &g, std::uint32_t base, std::uint32_t tabla_a, std::uint32_t tabla_b, std::uint32_t etiqueta,
                         std::uint32_t registros, std::uint32_t parte1, std::uint32_t parte2, std::uint32_t parte3) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    g.cycles(8);
    const std::uint64_t dato = c.r[a1].d[0];
    co_await g.invoke(0x0032CED0u, base + 0x20u);
    const std::uint64_t numero = dato & 65535ull;
    packet_tables(c, g, self, tabla_a, tabla_b);
    part_arguments(c, self, numero);
    g.cycles(13);
    co_await g.invoke(parte1, base + 0x54u);
    part_arguments(c, self, numero);
    g.cycles(6);
    co_await g.invoke(parte2, base + 0x6Cu);
    if (parte3 != 0) {
        part_arguments(c, self, numero);
        g.cycles(6);
        co_await g.invoke(parte3, base + 0x84u);
    }
    li(c, v0, etiqueta);
    c.r[a1].d[0] = 32768ull;
    c.r[v1].d[0] = c.r[v0].d[0] | 16384ull;
    li(c, v0, registros);
    st64(static_cast<std::uint32_t>(self) + 56u, c.r[v0].d[0]);
    c.r[v0].d[0] = c.r[v1].d[0] << 32;
    c.r[v0].d[0] = c.r[a1].d[0] | c.r[v0].d[0];
    st64(static_cast<std::uint32_t>(self) + 48u, c.r[v0].d[0]);
    const std::uint32_t metodo_32 = g.read32(g.read32(self) + 32u);
    g.cycles(12);
    c.r[a0].d[0] = self;
    co_await g.invoke(metodo_32, base + (parte3 != 0 ? 0xB4u : 0x9Cu));
    const std::uint32_t siguiente = g.read32(self);
    c.r[a1].d[0] = dato;
    const std::uint32_t metodo_28 = g.read32(siguiente + 28u);
    g.cycles(5);
    c.r[a0].d[0] = self;
    co_await g.invoke(metodo_28, base + (parte3 != 0 ? 0xC8u : 0xB0u));
    c.r[v0].d[0] = self;
    g.cycles(7);
    co_return c.r[v0].d[0];
}
Task construct_0032AF40(Guest &g) { return construct_packet_32(g, 0x0032AF40u, 13376u, 13336u, 0x20060000u, 65u, 0x00319AB0u, 0x00319870u, 0u); }  // construct_0032AF40
Task construct_0032D960(Guest &g) { return construct_packet_32(g, 0x0032D960u, 12544u, 12504u, 0x300E0000u, 1042u, 0x00319AB0u, 0x003199F0u, 0u); }  // construct_0032D960
Task construct_0032BB80(Guest &g) { return construct_packet_32(g, 0x0032BB80u, 13184u, 13144u, 0x300E0000u, 1042u, 0x00319AB0u, 0x00319930u, 0x00319870u); }  // construct_0032BB80
Task construct_0032C840(Guest &g) { return construct_packet_32(g, 0x0032C840u, 12992u, 12952u, 0x300E0000u, 1042u, 0x00319AB0u, 0x003199F0u, 0x00319930u); }  // construct_0032C840
// lote 52
Task release_global_3175e0(Guest &g) {  // libera el objeto de gp-28696 (su primer campo con 00316EE0, despues el metodo +8) y lo anula
    Cpu &c = *g.c;
    li(c, a1, g.read32(c.r[gp].w[0] - 28696u));
    if (c.r[a1].d[0] == 0u) {
        g.cycles(8);
        co_return c.r[v0].d[0];
    }
    li(c, a0, g.read32(c.r[a1].w[0]));
    if (c.r[a0].d[0] != 0u) {
        g.cycles(10);
        co_await g.invoke(0x00316EE0u, 0x00317608u);
    } else {
        g.cycles(8);
    }
    li(c, a0, g.read32(c.r[gp].w[0] - 28696u));
    if (c.r[a0].d[0] != 0u) {
        li(c, t9, g.read32(c.r[a0].w[0] + 4u));
        li(c, t9, g.read32(c.r[t9].w[0] + 8u));
        li(c, a1, 1u);
        g.cycles(7);
        co_await g.invoke(c.r[t9].w[0], 0x00317624u);
    } else {
        g.cycles(3);
    }
    g.write32(c.r[gp].w[0] - 28696u, 0);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

Task ensure_child_317430(Guest &g) {  // si +44 esta vacio crea un objeto de 336 bytes (00324A40 con +40) y lo guarda
    Cpu &c = *g.c;
    const std::uint32_t object = c.r[a0].w[0];
    li(c, v1, g.read32(object + 44u));
    if (c.r[v1].d[0] != 0u) {
        g.cycles(11);
        co_return c.r[v0].d[0];
    }
    li(c, a0, 336u);
    g.cycles(8);
    co_await g.invoke(0x00100590u, 0x00317458u);
    c.r[a0].d[0] = c.r[v0].d[0];
    if (c.r[a0].d[0] != 0u) {
        li(c, a1, g.read32(object + 40u));
        g.cycles(5);
        co_await g.invoke(0x00324A40u, 0x0031746Cu);
        c.r[a0].d[0] = c.r[v0].d[0];
        g.cycles(3);
    } else {
        g.cycles(5);
    }
    g.write32(object + 44u, c.r[a0].w[0]);
    co_await g.loop(0x00317448u);  // salto hacia atras del original
    g.cycles(5);
    co_return c.r[v0].d[0];
}

Task spread_319090(Guest &g) {  // pasa a1 a *(a0+304), a a0+208 y al metodo +16 de a0+320
    Cpu &c = *g.c;
    const std::uint32_t object = c.r[a0].w[0];
    const std::uint64_t value = c.r[a1].d[0];
    li(c, a0, g.read32(object + 304u));
    g.cycles(8);
    co_await g.invoke(0x00316540u, 0x003190B0u);
    li(c, a0, object + 208u);
    c.r[a1].d[0] = value;
    g.cycles(3);
    co_await g.invoke(0x00316460u, 0x003190BCu);
    li(c, t9, g.read32(object + 328u));
    c.r[a1].d[0] = value;
    li(c, t9, g.read32(c.r[t9].w[0] + 16u));
    li(c, a0, object + 320u);
    g.cycles(5);
    co_await g.invoke(c.r[t9].w[0], 0x003190D0u);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

Task destroy_321df0(Guest &g) {  // libera el arreglo de +0 y, si a1 > 0, el objeto
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = c.r[a0].w[0];
    const std::int16_t flags = static_cast<std::int16_t>(c.r[a1].w[0]);
    if (self == 0u) {
        c.r[v0].d[0] = self;
        g.cycles(13);
        co_return c.r[v0].d[0];
    }
    li(c, a0, g.read32(object));
    g.cycles(9);
    co_await g.invoke(0x00100380u, 0x00321E14u);
    c.r[v0].sd[0] = flags;
    g.cycles(4);
    if (flags > 0) {
        c.r[a0].d[0] = self;
        g.cycles(2);
        co_await g.invoke(0x00100400u, 0x00321E2Cu);
        c.r[v0].d[0] = self;
        g.cycles(6);
    } else {
        c.r[v0].d[0] = self;
        g.cycles(5);
    }
    co_return c.r[v0].d[0];
}

Task destroy_32ed80(Guest &g) {  // 0032F7F0 con a1 = 0 y, si la marca es > 0, libera
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::int16_t flags = static_cast<std::int16_t>(c.r[a1].w[0]);
    if (self == 0u) {
        c.r[v0].d[0] = self;
        g.cycles(13);
        co_return c.r[v0].d[0];
    }
    li(c, a1, 0u);
    g.cycles(9);
    co_await g.invoke(0x0032F7F0u, 0x0032EDA4u);
    c.r[v0].sd[0] = flags;
    g.cycles(4);
    if (flags > 0) {
        c.r[a0].d[0] = self;
        g.cycles(2);
        co_await g.invoke(0x00100400u, 0x0032EDBCu);
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

Task texture_destruct_0014D560(Guest &g) {  // repone la tabla en +60, corre 0014D470 y, si la marca es > 0, libera
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = c.r[a0].w[0];
    const std::int16_t flags = static_cast<std::int16_t>(c.r[a1].w[0]);
    if (self == 0u) {
        c.r[v0].d[0] = self;
        g.cycles(13);
        co_return c.r[v0].d[0];
    }
    li(c, v0, 0x004BA228u);
    g.write32(object + 60u, 0x004BA228u);
    g.cycles(11);
    co_await g.invoke(0x0014D470u, 0x0014D58Cu);
    c.r[v0].sd[0] = flags;
    g.cycles(4);
    if (flags > 0) {
        c.r[a0].d[0] = self;
        g.cycles(2);
        co_await g.invoke(0x00100400u, 0x0014D5A4u);
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

Task release_pair_14cb00(Guest &g) {  // llama el metodo +12 de los objetos de +8 y +12, si estan
    Cpu &c = *g.c;
    const std::uint32_t object = c.r[a0].w[0];
    li(c, a0, g.read32(object + 8u));
    g.cycles(7);
    if (c.r[a0].d[0] != 0u) {
        li(c, t9, g.read32(c.r[a0].w[0] + 8u));
        li(c, t9, g.read32(c.r[t9].w[0] + 12u));
        g.cycles(4);
        co_await g.invoke(c.r[t9].w[0], 0x0014CB2Cu);
    }
    li(c, a0, g.read32(object + 12u));
    g.cycles(3);
    if (c.r[a0].d[0] != 0u) {
        li(c, t9, g.read32(c.r[a0].w[0] + 8u));
        li(c, t9, g.read32(c.r[t9].w[0] + 12u));
        g.cycles(4);
        co_await g.invoke(c.r[t9].w[0], 0x0014CB48u);
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// Base 003183C0 con a2 = 1 y despues la tabla 0x004BA520 y los campos en cero.
Task construct_sprite_base(Guest &g, std::uint32_t back) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = c.r[a0].w[0];
    c.f[12] = 0u;
    li(c, a2, 1u);
    li(c, a1, 0u);
    li(c, a3, 0u);
    g.cycles(10);
    co_await g.invoke(0x003183C0u, back);
    li(c, v1, 0x004BA520u);
    c.r[v0].d[0] = self;
    g.write32(object + 44u, 0x004BA520u);
    g.write8(object + 48u, 0);
    g.write32(object + 52u, 0);
    g.write16(object + 56u, 0);
    g.write32(object + 60u, 0);
    g.cycles(12);
    co_return c.r[v0].d[0];
}
Task construct_152d80(Guest &g) {
    g.c->r[t0].d[0] = g.c->r[a1].d[0];
    return construct_sprite_base(g, 0x00152DA8u);
}
Task construct_152de0(Guest &g) {
    li(*g.c, t0, 48u);
    return construct_sprite_base(g, 0x00152E08u);
}

Task any_ready_301358(Guest &g) {  // 1 si 00305E80, o 003013B8 y 00301400, dan algo
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    g.cycles(5);
    co_await g.invoke(0x00305E80u, 0x0030136Cu);
    c.r[a0].d[0] = self;
    if (c.r[v0].d[0] != 0u) {
        li(c, v0, 1u);
        g.cycles(8);
        co_return c.r[v0].d[0];
    }
    g.cycles(4);
    co_await g.invoke(0x003013B8u, 0x0030137Cu);
    c.r[a0].d[0] = self;
    if (c.r[v0].d[0] == 0u) {
        li(c, v0, 0u);
        g.cycles(7);
        co_return c.r[v0].d[0];
    }
    g.cycles(4);
    co_await g.invoke(0x00301400u, 0x0030138Cu);
    if (c.r[v0].d[0] == 0u) {
        li(c, v0, 0u);
        g.cycles(6);
    } else {
        li(c, v0, 1u);
        g.cycles(8);
    }
    co_return c.r[v0].d[0];
}

Task request_state_307710(Guest &g) {  // si el estado (+28 del bloque +4264) no es 1: 00307020, guarda a1 en +32 y pone 1
    Cpu &c = *g.c;
    const std::uint32_t value = c.r[a1].w[0];
    li(c, a0, g.read32(c.r[a0].w[0] + 8120u));
    const std::uint32_t block = c.r[a0].w[0] + 4264u;
    li(c, v0, g.read32(block + 28u));
    const bool same = c.r[v0].w[0] == 1u;
    li(c, a0, c.r[a0].w[0] + 4376u);
    g.cycles(12);
    if (!same) {
        g.cycles(2);
        co_await g.invoke(0x00307020u, 0x00307748u);
        g.write32(block + 32u, value);
        g.write32(block + 28u, 1u);
        g.cycles(2);
    }
    g.cycles(6);
    co_return c.r[v0].d[0];
}

Task check_ready_308f38(Guest &g) {  // solo con estado +72 == 4, +80 != 1 y +2412 == 1 != 0: devuelve si 0030BFA8 da algo
    Cpu &c = *g.c;
    const std::uint32_t object = c.r[a0].w[0];
    c.r[a1].d[0] = c.r[a0].d[0];
    li(c, v1, 4u);
    li(c, v0, g.read32(object + 72u));
    li(c, a2, object + 2384u);
    if (c.r[v0].d[0] != 4u) {
        li(c, v0, 0u);
        g.cycles(12);
        co_return c.r[v0].d[0];
    }
    li(c, v0, g.read32(object + 80u));
    li(c, v1, 1u);
    if (c.r[v0].d[0] == 1u) {
        li(c, v0, 0u);
        g.cycles(14);
        co_return c.r[v0].d[0];
    }
    li(c, v0, g.read32(object + 2412u));
    if (c.r[v0].d[0] == 1u) {
        li(c, v0, 0u);
        g.cycles(19);
        co_return c.r[v0].d[0];
    }
    g.cycles(16);
    co_await g.invoke(0x0030BFA8u, 0x00308F80u);
    c.r[v0].d[0] = c.r[v0].d[0] != 0u ? 1u : 0u;
    g.cycles(4);
    co_return c.r[v0].d[0];
}

Task run_step_30edc0(Guest &g) {  // si 0030B5E0 con 5 da algo: 0030EE18, 0030EF68 (su valor es el resultado) y 0030EEE0
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    li(c, a1, 5u);
    g.cycles(7);
    co_await g.invoke(0x0030B5E0u, 0x0030EDDCu);
    c.r[a0].d[0] = self;
    if (c.r[v0].d[0] == 0u) {
        g.cycles(7);
        co_return c.r[v0].d[0];
    }
    g.cycles(4);
    co_await g.invoke(0x0030EE18u, 0x0030EDECu);
    c.r[a0].d[0] = self;
    g.cycles(2);
    co_await g.invoke(0x0030EF68u, 0x0030EDF4u);
    const std::uint64_t result = c.r[v0].d[0];
    c.r[a0].d[0] = self;
    g.cycles(3);
    co_await g.invoke(0x0030EEE0u, 0x0030EE00u);
    c.r[v0].d[0] = result;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// Pide un bloque, lo prepara, sube el contador de `counter` y lo marca en uso.
Task take_block(Guest &g, std::uint32_t get, std::uint32_t after_get, std::uint32_t prepare, std::uint32_t after_prepare, std::uint32_t counter) {
    Cpu &c = *g.c;
    g.cycles(5);
    co_await g.invoke(get, after_get);
    const std::uint64_t block = c.r[v0].d[0];
    const std::uint32_t address = c.r[v0].w[0];
    c.r[a0].d[0] = block;
    if (block == 0u) {
        g.cycles(7);
        co_return c.r[v0].d[0];
    }
    g.cycles(5);
    co_await g.invoke(prepare, after_prepare);
    li(c, v1, counter);
    li(c, a1, 1u);
    li(c, a0, g.read32(counter));
    c.r[v0].d[0] = block;
    li(c, a0, c.r[a0].w[0] + 1u);
    g.write32(counter, c.r[a0].w[0]);
    g.write32(address, 1u);
    g.cycles(12);
    co_return c.r[v0].d[0];
}
Task take_block_3108e8(Guest &g) { return take_block(g, 0x00310940u, 0x003108FCu, 0x00310990u, 0x00310910u, 0x00406938u); }
Task take_block_311c10(Guest &g) { return take_block(g, 0x00311C68u, 0x00311C24u, 0x00311CB8u, 0x00311C38u, 0x00406DF0u); }

Task shut_down_3111f8(Guest &g) {  // si el contador 0x406A00 es > 0: cierra las cuatro partes y lo baja
    Cpu &c = *g.c;
    li(c, v0, 0x00400000u);
    li(c, v1, g.read32(0x00406A00u));
    if (c.r[v1].sd[0] <= 0) {
        g.cycles(11);
        co_return c.r[v0].d[0];
    }
    g.cycles(9);
    co_await g.invoke(0x00311C08u, 0x0031121Cu);
    g.cycles(2);
    co_await g.invoke(0x003108E0u, 0x00311224u);
    g.cycles(2);
    co_await g.invoke(0x00311A38u, 0x0031122Cu);
    g.cycles(2);
    co_await g.invoke(0x002E0A30u, 0x00311234u);
    li(c, v0, g.read32(0x00406A00u) - 1u);
    g.write32(0x00406A00u, c.r[v0].w[0]);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

Task construct_317520(Guest &g) {  // base 00317850, tabla en +4, a2 en +40 y ceros
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = c.r[a0].w[0], value = c.r[a2].w[0];
    g.cycles(7);
    co_await g.invoke(0x00317850u, 0x0031753Cu);
    g.write32(object + 40u, value);
    g.write32(object + 44u, 0);
    g.write32(object + 4u, 0x004CBED0u);
    c.r[v0].d[0] = self;
    for (std::uint32_t at = 48u; at <= 60u; at += 4u) g.write32(object + at, 0);
    g.cycles(15);
    co_return c.r[v0].d[0];
}

Task release_32e9c0(Guest &g) {  // si hay objeto en +672: 0032E4E0 sobre +32 y su metodo +8; anula +672, +676 y +592
    Cpu &c = *g.c;
    const std::uint32_t object = c.r[a0].w[0];
    li(c, a1, g.read32(object + 672u));
    if (c.r[a1].d[0] != 0u) {
        li(c, a0, object + 32u);
        g.cycles(8);
        co_await g.invoke(0x0032E4E0u, 0x0032E9E0u);
        li(c, a0, g.read32(object + 672u));
        if (c.r[a0].d[0] != 0u) {
            li(c, t9, g.read32(c.r[a0].w[0]));
            li(c, t9, g.read32(c.r[t9].w[0] + 8u));
            li(c, a1, 1u);
            g.cycles(7);
            co_await g.invoke(c.r[t9].w[0], 0x0032E9FCu);
        } else {
            g.cycles(3);
        }
        g.write32(object + 672u, 0);
        g.cycles(7);
    } else {
        g.cycles(12);
    }
    g.write32(object + 676u, 0);
    g.write32(object + 592u, 0);
    co_return c.r[v0].d[0];
}

Task reset_14c620(Guest &g) {  // campos de control, y arma el paquete de +48 con 00327AB0 y 00327AA0
    Cpu &c = *g.c;
    const std::uint32_t object = c.r[a0].w[0];
    li(c, a2, 1u);
    li(c, v0, 64u);
    li(c, a1, 0u);
    g.write8(object + 24u, 0);
    g.write32(object + 152u, 64u);
    li(c, a3, 0u);
    g.write32(object + 156u, 0);
    li(c, t0, 1u);
    g.write8(object + 148u, 0);
    li(c, t1, 0u);
    li(c, a0, object + 48u);
    g.cycles(16);
    co_await g.invoke(0x00327AB0u, 0x0014C660u);
    li(c, a0, object + 48u);
    li(c, a1, 0u);
    g.cycles(3);
    co_await g.invoke(0x00327AA0u, 0x0014C66Cu);
    g.cycles(4);
    co_return c.r[v0].d[0];
}
// lote 53
Task destroy_and_free(Guest &g, std::uint32_t table, std::uint32_t at, std::uint32_t base, std::uint32_t mode,
                       std::uint32_t back, std::uint32_t freed) {  // repone la tabla, corre el destructor base y, si la marca es > 0, libera
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = c.r[a0].w[0];
    const std::int16_t flags = static_cast<std::int16_t>(c.r[a1].w[0]);
    if (self == 0u) {
        c.r[v0].d[0] = self;
        g.cycles(13);
        co_return c.r[v0].d[0];
    }
    li(c, v0, table);
    li(c, a1, mode);
    g.write32(object + at, table);
    g.cycles(12);
    co_await g.invoke(base, back);
    c.r[v0].sd[0] = flags;
    g.cycles(4);
    if (flags > 0) {
        c.r[a0].d[0] = self;
        g.cycles(2);
        co_await g.invoke(0x00100400u, freed);
    }
    c.r[v0].d[0] = self;
    g.cycles(flags > 0 ? 6 : 5);
    co_return c.r[v0].d[0];
}
Task destroy_313960(Guest &g) { return destroy_and_free(g, 0x004CBC50u, 8u, 0x00323F50u, 0x0u, 0x00313990u, 0x003139A8u); }
Task destroy_3140d0(Guest &g) { return destroy_and_free(g, 0x004CBC90u, 8u, 0x003240B0u, 0x0u, 0x00314100u, 0x00314118u); }
Task destroy_317580(Guest &g) { return destroy_and_free(g, 0x004CBEF0u, 4u, 0x00316FC0u, 0x0u, 0x003175B0u, 0x003175C8u); }
Task destroy_318fc0(Guest &g) { return destroy_and_free(g, 0x004CBFA0u, 144u, 0x002B7570u, 0x0u, 0x00318FF0u, 0x00319008u); }
Task destroy_31a680(Guest &g) { return destroy_and_free(g, 0x004CC060u, 144u, 0x0031A1B0u, 0x0u, 0x0031A6B0u, 0x0031A6C8u); }
Task destroy_320500(Guest &g) { return destroy_and_free(g, 0x004CC560u, 0u, 0x003207E0u, 0x0u, 0x00320530u, 0x00320548u); }
Task destroy_3206e0(Guest &g) { return destroy_and_free(g, 0x004CC590u, 0u, 0x00322520u, 0x0u, 0x00320710u, 0x00320728u); }
Task destroy_320740(Guest &g) { return destroy_and_free(g, 0x004CC570u, 0u, 0x00322520u, 0x0u, 0x00320770u, 0x00320788u); }
Task destroy_3210e0(Guest &g) { return destroy_and_free(g, 0x004CC5C0u, 0u, 0x00322DA0u, 0x0u, 0x00321110u, 0x00321128u); }
Task destroy_3220d0(Guest &g) { return destroy_and_free(g, 0x004CC680u, 0u, 0x003210E0u, 0x0u, 0x00322100u, 0x00322118u); }
Task destroy_325760(Guest &g) { return destroy_and_free(g, 0x004CC790u, 52u, 0x00321F10u, 0xFFFFFFFFu, 0x00325790u, 0x003257A8u); }
Task destroy_326fa0(Guest &g) { return destroy_and_free(g, 0x004CC818u, 0u, 0x00322520u, 0x0u, 0x00326FD0u, 0x00326FE8u); }
Task destroy_327670(Guest &g) { return destroy_and_free(g, 0x004CC840u, 8u, 0x00323F50u, 0x0u, 0x003276A0u, 0x003276B8u); }
Task destroy_3277b0(Guest &g) { return destroy_and_free(g, 0x004CC860u, 8u, 0x00323F50u, 0x0u, 0x003277E0u, 0x003277F8u); }
Task destroy_327920(Guest &g) { return destroy_and_free(g, 0x004CC880u, 8u, 0x00323F50u, 0x0u, 0x00327950u, 0x00327968u); }
Task destroy_327b30(Guest &g) { return destroy_and_free(g, 0x004CC8A0u, 8u, 0x00323F50u, 0x0u, 0x00327B60u, 0x00327B78u); }

Task pair_of_306338(Guest &g) {  // lee el par de *(objeto+84) de 00306338 en *a1 y *a2; ceros si no hay
    Cpu &c = *g.c;
    const std::uint32_t first = c.r[a1].w[0], second = c.r[a2].w[0];
    g.cycles(7);
    co_await g.invoke(0x00306338u, 0x0030615Cu);
    if (c.r[v0].d[0] == 0u) {
        g.write32(first, 0);
        g.write32(second, 0);
        g.cycles(9);
        co_return c.r[v0].d[0];
    }
    li(c, v1, g.read32(c.r[v0].w[0] + 84u));
    if (c.r[v1].d[0] == 0u) {
        g.write32(first, 0);
        g.write32(second, 0);
    } else {
        const std::uint32_t pair = c.r[v1].w[0];
        li(c, v0, g.read32(pair + 4u));
        li(c, v1, g.read32(pair));
        g.write32(second, c.r[v0].w[0]);
        g.write32(first, c.r[v1].w[0]);
    }
    g.cycles(13);
    co_return c.r[v0].d[0];
}

Task start_if_idle_309918(Guest &g) {  // en estado 4 pide 0030DCD8(7, 7); si no sale, o en otro estado, vuelve a 1
    Cpu &c = *g.c;
    const std::uint32_t object = c.r[a0].w[0];
    li(c, v1, 4u);
    li(c, v0, g.read32(object + 72u));
    if (c.r[v0].d[0] == 4u) {
        li(c, a1, 7u);
        li(c, a2, 7u);
        li(c, a3, 0u);
        li(c, t0, 0u);
        g.cycles(13);
        co_await g.invoke(0x0030DCD8u, 0x0030994Cu);
        if (c.r[v0].d[0] != 0u) {
            g.cycles(5);
            co_return c.r[v0].d[0];
        }
        g.cycles(10);
    } else {
        g.cycles(15);
    }
    li(c, v1, 1u);
    li(c, v0, 0u);
    g.write32(object + 76u, 1u);
    g.write32(object + 72u, 1u);
    co_return c.r[v0].d[0];
}

Task copy_origin_30c480(Guest &g) {  // si 0030C5F8 responde: *a1 = +4048, *a2 = global 0x406870
    Cpu &c = *g.c;
    const std::uint32_t object = c.r[a0].w[0], first = c.r[a1].w[0], second = c.r[a2].w[0];
    g.cycles(9);
    co_await g.invoke(0x0030C5F8u, 0x0030C4A4u);
    if (c.r[v0].d[0] != 0u) {
        li(c, v1, g.read32(object + 3368u + 680u));
        li(c, a0, 0x00400000u);
        li(c, v0, 0u);
        g.write32(first, c.r[v1].w[0]);
        li(c, v1, g.read32(0x00406870u));
        g.write32(second, c.r[v1].w[0]);
        g.cycles(14);
    } else {
        g.cycles(8);
    }
    co_return c.r[v0].d[0];
}

Task construct_317040(Guest &g) {  // base 00317520, tabla en +4 y cola de 4 en +64
    Cpu &c = *g.c;
    const std::uint32_t object = c.r[a0].w[0];
    const std::uint64_t self = c.r[a0].d[0];
    g.cycles(6);
    co_await g.invoke(0x00317520u, 0x00317058u);
    li(c, v0, 0x004CBE90u);
    li(c, a0, object + 76u);
    g.write32(object + 4u, 0x004CBE90u);
    li(c, a1, 16u);
    g.write32(object + 64u, object + 76u);
    li(c, a2, 4u);
    g.write32(object + 72u, object + 76u);
    g.cycles(10);
    co_await g.invoke(0x00321E50u, 0x00317080u);
    g.write32(object + 68u, 0);
    c.r[v0].d[0] = self;
    g.cycles(7);
    co_return c.r[v0].d[0];
}

Task submit_3172d0(Guest &g) {  // con la marca +36: 00324E80 sobre *(+44) o a1, y 003176F0
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = c.r[a0].w[0];
    std::uint64_t item = c.r[a1].d[0];
    li(c, v1, g.read8(object + 36u));
    if (c.r[v1].d[0] == 0u) {
        g.cycles(13);
        co_return c.r[v0].d[0];
    }
    li(c, v0, g.read32(object + 44u));
    int before = 13;
    if (c.r[v0].d[0] != 0u) {
        item = c.r[v0].d[0];
        before = 15;
    }
    c.r[a0].d[0] = item;
    g.cycles(before);
    co_await g.invoke(0x00324E80u, 0x0031730Cu);
    c.r[a0].d[0] = self;
    c.r[a1].d[0] = item;
    g.cycles(3);
    co_await g.invoke(0x003176F0u, 0x00317318u);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

Task construct_318190(Guest &g) {  // tabla en +56 y dos colas 00321E50 (+4 y +32)
    Cpu &c = *g.c;
    const std::uint32_t object = c.r[a0].w[0];
    const std::uint64_t self = c.r[a0].d[0];
    li(c, v1, 0x004CBF58u);
    li(c, a2, 0u);
    g.write32(object + 56u, 0x004CBF58u);
    li(c, v0, object + 4u);
    g.write32(object, object + 4u);
    li(c, a0, object + 4u);
    g.cycles(12);
    co_await g.invoke(0x00321E50u, 0x003181C0u);
    li(c, v0, object + 28u);
    li(c, a1, 16u);
    li(c, a0, object + 32u);
    li(c, a2, 0u);
    g.write32(object + 28u, object + 32u);
    g.cycles(6);
    co_await g.invoke(0x00321E50u, 0x003181D8u);
    c.r[v0].d[0] = self;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

Task unreference_322070(Guest &g) {  // baja la cuenta +8; en cero llama el metodo +8 y 00321590
    Cpu &c = *g.c;
    const std::uint32_t object = c.r[a0].w[0];
    li(c, v0, g.read32(object + 8u) - 1u);
    const std::int64_t left = c.r[v0].sd[0];
    g.write32(object + 8u, c.r[v0].w[0]);
    if (left > 0) {
        li(c, v0, 0u);
        g.cycles(14);
        co_return c.r[v0].d[0];
    }
    li(c, v0, g.read32(object + 4u));
    li(c, a0, g.read32(c.r[v0].w[0] + 8u));
    li(c, t9, g.read32(c.r[a0].w[0]));
    li(c, t9, g.read32(c.r[t9].w[0] + 8u));
    g.cycles(14);
    co_await g.invoke(c.r[t9].w[0], 0x003220B0u);
    li(c, a1, g.read32(object + 4u));
    c.r[a0].d[0] = c.r[v0].d[0];
    g.cycles(3);
    co_await g.invoke(0x00321590u, 0x003220BCu);
    li(c, v0, 1u);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

Task parse_version_30fa68(Guest &g) {  // busca "Ver." y lee con 0030FAC8 dos numeros tras ella
    Cpu &c = *g.c;
    const std::uint64_t major = c.r[a1].d[0], minor = c.r[a2].d[0];
    li(c, v0, 0x00480000u);
    li(c, a1, 0x00478308u);
    g.cycles(9);
    co_await g.invoke(0x00127C08u, 0x0030FA8Cu);
    c.r[a1].d[0] = major;
    c.r[v1].d[0] = c.r[v0].d[0];
    li(c, a0, c.r[v1].w[0] + 4u);
    if (c.r[v1].d[0] == 0u) {
        g.cycles(9);
        co_return c.r[v0].d[0];
    }
    g.cycles(6);
    co_await g.invoke(0x0030FAC8u, 0x0030FAA4u);
    c.r[a1].d[0] = minor;
    li(c, a0, c.r[v0].w[0] + 1u);
    g.cycles(3);
    co_await g.invoke(0x0030FAC8u, 0x0030FAB0u);
    li(c, v0, 1u);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

Task mode_from_bits_312a08(Guest &g) {  // 16/24/32 dan 1/2/3; otro valor avisa por 003114D8 y da 0
    Cpu &c = *g.c;
    const std::uint64_t bits = c.r[a0].d[0];
    li(c, v0, 16u);
    c.r[a1].d[0] = bits < 17u ? 1u : 0u;
    li(c, v1, 1u);
    if (bits == 16u) {
        c.r[v0].d[0] = c.r[v1].d[0];
        g.cycles(10);
        co_return c.r[v0].d[0];
    }
    li(c, a2, 0x00480000u);
    int before = 12;
    if (bits >= 17u) {
        li(c, v0, 24u);
        li(c, v1, 2u);
        if (bits == 24u) {
            c.r[v0].d[0] = c.r[v1].d[0];
            g.cycles(15);
            co_return c.r[v0].d[0];
        }
        li(c, v0, 32u);
        li(c, v1, 3u);
        if (bits == 32u) {
            c.r[v0].d[0] = c.r[v1].d[0];
            g.cycles(18);
            co_return c.r[v0].d[0];
        }
        li(c, a2, 0x00480000u);
        before = 19;
    }
    li(c, a0, 0u);
    li(c, a2, 0x00478910u);
    li(c, a1, 0u);
    g.cycles(before);
    co_await g.invoke(0x003114D8u, 0x00312A54u);
    li(c, v1, 0u);
    c.r[v0].d[0] = 0u;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

Task check_header_312d40(Guest &g) {  // a0 != 0 y a1 >= 0: 00312C78 y compara 1 byte de +20
    Cpu &c = *g.c;
    const std::uint32_t object = c.r[a0].w[0];
    const bool present = c.r[a0].d[0] != 0u;
    c.r[v0].d[0] = c.r[a1].d[0];
    if (!present) {
        li(c, v0, 0u);
        g.cycles(12);
        co_return c.r[v0].d[0];
    }
    if (c.r[v0].sd[0] < 0) {
        li(c, v0, 0u);
        g.cycles(14);
        co_return c.r[v0].d[0];
    }
    g.cycles(10);
    co_await g.invoke(0x00312C78u, 0x00312D70u);
    li(c, a0, object + 20u);
    li(c, a1, 0x004789D8u);
    li(c, a2, 1u);
    if (c.r[v0].d[0] == 0u) {
        g.cycles(9);
        co_return c.r[v0].d[0];
    }
    g.cycles(7);
    co_await g.invoke(0x00127840u, 0x00312D8Cu);
    c.r[v0].d[0] = c.r[v0].d[0] < 1u ? 1u : 0u;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

Task construct_319500(Guest &g) {  // base 00322DF0 y campos iniciales (32768 en +16)
    Cpu &c = *g.c;
    const std::uint32_t object = c.r[a0].w[0];
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t owner = c.r[a1].w[0];
    g.cycles(7);
    co_await g.invoke(0x00322DF0u, 0x0031951Cu);
    g.write32(object + 36u, owner);
    g.write32(object + 4u, 0);
    g.write32(object, 0x004CBFE0u);
    li(c, v0, 32768u);
    g.write32(object + 20u, 0);
    g.write32(object + 16u, 32768u);
    c.r[v0].d[0] = self;
    g.write32(object + 24u, 0);
    g.write32(object + 28u, 0);
    g.write32(object + 32u, 0);
    g.cycles(17);
    co_return c.r[v0].d[0];
}

Task construct_322220(Guest &g) {  // base 00322DF0, tabla, a1 en +8, 32 en +12, a2 en +16
    Cpu &c = *g.c;
    const std::uint32_t object = c.r[a0].w[0];
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t first = c.r[a1].w[0], second = c.r[a2].w[0];
    g.cycles(9);
    co_await g.invoke(0x00322DF0u, 0x00322244u);
    li(c, v1, 0x004CC690u);
    g.write32(object + 12u, 32u);
    g.write32(object + 8u, first);
    c.r[v0].d[0] = self;
    g.write32(object + 16u, second);
    g.write32(object, 0x004CC690u);
    g.write32(object + 4u, 0);
    g.cycles(15);
    co_return c.r[v0].d[0];
}

// lote l96. Funciones gemelas: los puntos de retorno salen de la direccion (base).

// Deja a3 = banderas, t0 = 0, v0 = [a0+datos] y v1 corrido; quien llama suma a1 = v0 + v1.
void part_pointer(Cpu &c, Guest &g, std::uint64_t self, std::uint32_t datos, std::uint32_t banderas, int corrimiento) {
    li(c, a3, banderas);
    c.r[t0].d[0] = 0;
    li(c, v0, g.read32(self + datos));
    li(c, v1, c.r[v1].w[0] << corrimiento);
}

// Primera parte: el dato es [+124] + ((+122 & 1) * +116 * +118) * 16.
void part_first(Cpu &c, Guest &g, std::uint64_t self, std::uint32_t banderas) {
    c.r[v0].d[0] = g.read16(self + 122u);
    c.r[a2].d[0] = g.read16(self + 116u);
    c.r[v0].d[0] &= 1ull;
    mmi::mult(c, 0, c.r[v0].w[0], c.r[a2].w[0]);
    c.r[v1].d[0] = c.lo.d[0];
    c.r[v0].d[0] = g.read16(self + 118u);
    mmi::mult(c, 0, c.r[v0].w[0], c.r[v1].w[0]);
    c.r[v1].d[0] = c.lo.d[0];
    c.r[a0].d[0] = self;
    part_pointer(c, g, self, 124u, banderas, 4);
}

// Segunda parte: el dato es [+128] + (((+122 >> 1) & 1) * +116) * 16.
void part_second(Cpu &c, Guest &g, std::uint64_t self) {
    c.r[v0].d[0] = g.read16(self + 122u);
    c.r[a2].d[0] = g.read16(self + 116u);
    li(c, v0, static_cast<std::uint32_t>(static_cast<std::int32_t>(c.r[v0].w[0]) >> 1));
    c.r[v0].d[0] &= 1ull;
    mmi::mult(c, 0, c.r[v0].w[0], c.r[a2].w[0]);
    c.r[v1].d[0] = c.lo.d[0];
    c.r[a0].d[0] = self;
    part_pointer(c, g, self, 128u, 2u, 4);
}

// Partes tercera y cuarta: el dato es [datos] + (((+122 >> bit) & 1) * [cantidad]) << corrimiento, con a2 = +116.
void part_last(Cpu &c, Guest &g, std::uint64_t self, int bit, std::uint32_t cantidad, std::uint32_t datos, int corrimiento) {
    c.r[v1].d[0] = g.read16(self + 122u);
    c.r[v0].d[0] = g.read16(self + cantidad);
    li(c, v1, static_cast<std::uint32_t>(static_cast<std::int32_t>(c.r[v1].w[0]) >> bit));
    c.r[v1].d[0] &= 1ull;
    mmi::mult(c, 0, c.r[v1].w[0], c.r[v0].w[0]);
    c.r[v1].d[0] = c.lo.d[0];
    c.r[a2].d[0] = g.read16(self + 116u);
    c.r[a0].d[0] = self;
    part_pointer(c, g, self, datos, 1u, corrimiento);
}

// Pasa las cuatro partes del cuadro actual (+122) a FUN_00319AB0, FUN_00319930, FUN_00319870 y FUN_00319790, guarda +122 en +120 y
// llama a `cierre` con (a0, a1).
Task submit_frame_parts(Guest &g, std::uint32_t base, std::uint32_t banderas, std::uint32_t cierre) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint64_t dato = c.r[a1].d[0];
    part_first(c, g, self, banderas);
    g.cycles(18);
    li(c, a1, c.r[v0].w[0] + c.r[v1].w[0]);
    co_await g.invoke(0x00319AB0u, base + 0x48u);
    part_second(c, g, self);
    g.cycles(12);
    li(c, a1, c.r[v0].w[0] + c.r[v1].w[0]);
    co_await g.invoke(0x00319930u, base + 0x78u);
    part_last(c, g, self, 2, 112u, 132u, 2);
    g.cycles(13);
    li(c, a1, c.r[v0].w[0] + c.r[v1].w[0]);
    co_await g.invoke(0x00319870u, base + 0xACu);
    part_last(c, g, self, 3, 114u, 136u, 3);
    g.cycles(13);
    li(c, a1, c.r[v0].w[0] + c.r[v1].w[0]);
    co_await g.invoke(0x00319790u, base + 0xE0u);
    c.r[v0].d[0] = g.read16(self + 122u);
    c.r[a1].d[0] = dato;
    c.r[a0].d[0] = self;
    g.cycles(5);
    g.write16(self + 120u, c.r[v0].w[0]);
    co_await g.invoke(cierre, base + 0xF4u);
    g.cycles(5);
    co_return c.r[v0].d[0];
}
Task FUN_0032EAB0(Guest &g) { return submit_frame_parts(g, 0x0032EAB0u, 3u, 0x00329700u); }  // FUN_0032EAB0
Task FUN_0032EDE0(Guest &g) { return submit_frame_parts(g, 0x0032EDE0u, 2u, 0x00328700u); }  // FUN_0032EDE0

// Constructor: construye la base, prepara +112 con FUN_0032F8B0, pone las dos tablas, pasa las cuatro partes y llama al metodo 28 de la
// tabla con (a0, +116). Devuelve a0.
Task construct_frame_parts(Guest &g, std::uint32_t base, std::uint32_t primero, std::uint32_t banderas, std::uint32_t tabla_a,
                           std::uint32_t tabla_b) {
    Cpu &c = *g.c;
    const std::uint64_t dato = c.r[a1].d[0];
    const std::uint64_t self = c.r[a0].d[0];
    g.cycles(8);
    c.r[a1].d[0] = 0;
    co_await g.invoke(primero, base + 0x20u);
    c.r[a1].d[0] = dato;
    li(c, a0, static_cast<std::uint32_t>(self) + 112u);
    g.cycles(4);
    li(c, a2, banderas);
    co_await g.invoke(0x0032F8B0u, base + 0x30u);
    li(c, v1, 0x004D0000u);
    li(c, v0, 0x004D0000u);
    li(c, v1, c.r[v1].w[0] - tabla_a);
    li(c, v0, c.r[v0].w[0] - tabla_b);
    g.write32(self, c.r[v1].w[0]);
    g.write32(self + 64u, c.r[v0].w[0]);
    part_first(c, g, self, banderas);
    g.cycles(19);
    li(c, a1, c.r[v0].w[0] + c.r[v1].w[0]);
    co_await g.invoke(0x00319AB0u, base + 0x7Cu);
    part_second(c, g, self);
    g.cycles(12);
    li(c, a1, c.r[v0].w[0] + c.r[v1].w[0]);
    co_await g.invoke(0x00319930u, base + 0xACu);
    part_last(c, g, self, 2, 112u, 132u, 2);
    g.cycles(13);
    li(c, a1, c.r[v0].w[0] + c.r[v1].w[0]);
    co_await g.invoke(0x00319870u, base + 0xE0u);
    part_last(c, g, self, 3, 114u, 136u, 3);
    g.cycles(13);
    li(c, a1, c.r[v0].w[0] + c.r[v1].w[0]);
    co_await g.invoke(0x00319790u, base + 0x114u);
    const std::uint32_t tabla = g.read32(self);
    c.r[a1].d[0] = g.read16(self + 116u);
    const std::uint32_t metodo = g.read32(tabla + 28u);
    g.cycles(5);
    c.r[a0].d[0] = self;
    co_await g.invoke(metodo, base + 0x128u);
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}
Task FUN_0032EC40(Guest &g) { return construct_frame_parts(g, 0x0032EC40u, 0x003299E0u, 3u, 12064u, 12024u); }  // FUN_0032EC40
Task FUN_0032EF70(Guest &g) { return construct_frame_parts(g, 0x0032EF70u, 0x003289E0u, 2u, 12000u, 11960u); }  // FUN_0032EF70

// Parte de un tramo: cantidad = tramo * [a0+offset], FUN propia para los datos, y cola con FUN_003255F0.
struct SpanPart {
    std::uint32_t offset, fn, etiqueta, corrimiento, bits;
};

// Parte la tira de +28 vertices en tramos de [a0+80] (solapados en 2): por tramo arma la etiqueta +48, abre con FUN_00325650, agrega cuatro
// bloques con FUN_003255F0 y cierra con FUN_003168B0.
Task emit_strip_spans(Guest &g, std::uint32_t base, SpanPart segundo, SpanPart tercero) {
    Cpu &c = *g.c;
    const SpanPart partes[3] = {{40u, 0x00319760u, 0x6C000000u, 4u, 32769u}, segundo, tercero};
    std::uint32_t tramo = c.r[s0].w[0];
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint64_t destino = c.r[a1].d[0];
    std::uint64_t inicio = 0;
    std::uint64_t producto = 0;
    c.r[a1].d[0] = g.read16(self + 28u);
    li(c, v1, c.r[a1].w[0] - 2u);
    const bool hay = 0ll < c.r[v1].sd[0];
    g.cycles(14);
    if (hay) {
        for (bool again = true; again;) {
            li(c, a0, g.read32(self + 80u));
            li(c, v0, static_cast<std::uint32_t>(inicio) + c.r[a0].w[0]);
            const bool entra = c.r[v0].sd[0] < c.r[a1].sd[0];
            g.cycles(5);
            if (entra) {
                g.cycles(2);
                li(c, v0, c.r[a0].w[0] << 2);
            } else {
                li(c, a0, c.r[a1].w[0] - static_cast<std::uint32_t>(inicio));
                li(c, v0, c.r[a0].w[0] << 2);
                g.cycles(2);
            }
            c.r[v1].d[0] = static_cast<std::uint64_t>(c.r[a0].sd[0] << 32 >> 32);
            li(c, v0, c.r[v0].w[0] - 1u);
            li(c, v0, c.r[v0].w[0] >> 4);
            c.r[t0].d[0] = ld64(static_cast<std::uint32_t>(self) + 48u);
            li(c, v0, c.r[v0].w[0] + 1u);
            c.r[t1].d[0] = c.r[v1].d[0] & 32767ull;
            li(c, v0, c.r[v0].w[0] << 4);
            li(c, v1, 0u - 32768u);
            tramo = c.r[v0].w[0] >> 2;
            c.r[a0].d[0] = destino;
            li(c, v0, 0x01000000u);
            li(c, a1, static_cast<std::uint32_t>(self) + 48u);
            c.r[a3].d[0] = c.r[v0].d[0] | 257ull;
            li(c, a2, 16u);
            li(c, v0, 0x6C010000u);
            c.r[v1].d[0] = c.r[t0].d[0] & c.r[v1].d[0];
            c.r[t0].d[0] = c.r[v0].d[0] | 32768ull;
            c.r[v0].d[0] = c.r[v1].d[0] | c.r[t1].d[0];
            g.cycles(21);
            st64(static_cast<std::uint32_t>(self) + 48u, c.r[v0].d[0]);
            co_await g.invoke(0x00325650u, base + 0xB0u);
            for (int i = 0; i < 3; ++i) {
                c.r[v0].d[0] = g.read8(self + partes[i].offset);
                mmi::mult(c, 0, tramo, c.r[v0].w[0]);
                producto = c.lo.d[0];
                c.r[a0].d[0] = self;
                g.cycles(5);
                c.r[a1].d[0] = inicio;
                co_await g.invoke(partes[i].fn, base + 0xC4u + 0x3Cu * i);
                c.r[a1].d[0] = c.r[v0].d[0];
                li(c, v1, static_cast<std::uint32_t>(producto) << 16);
                li(c, v0, partes[i].etiqueta);
                li(c, a2, static_cast<std::uint32_t>(producto) << partes[i].corrimiento);
                c.r[v0].d[0] |= partes[i].bits;
                c.r[a0].d[0] = destino;
                c.r[t0].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
                li(c, v0, 0x01000000u);
                g.cycles(10);
                c.r[a3].d[0] = c.r[v0].d[0] | 259ull;
                co_await g.invoke(0x003255F0u, base + 0xECu + 0x3Cu * i);
            }
            c.r[a0].d[0] = self;
            g.cycles(3);
            c.r[a1].d[0] = inicio;
            co_await g.invoke(0x003196B0u, base + 0x170u);
            c.r[a1].d[0] = c.r[v0].d[0];
            li(c, v1, tramo << 16);
            li(c, v0, 0x7D000000u);
            li(c, a2, tramo << 3);
            c.r[v0].d[0] |= 49153ull;
            c.r[a0].d[0] = destino;
            c.r[t0].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
            li(c, v0, 0x01000000u);
            g.cycles(10);
            c.r[a3].d[0] = c.r[v0].d[0] | 259ull;
            co_await g.invoke(0x003255F0u, base + 0x198u);
            c.r[a0].d[0] = self;
            g.cycles(3);
            c.r[a1].d[0] = destino;
            co_await g.invoke(0x003168B0u, base + 0x1A4u);
            li(c, v1, g.read32(self + 80u));
            c.r[a1].d[0] = g.read16(self + 28u);
            li(c, v1, c.r[v1].w[0] - 2u);
            inicio = word(static_cast<std::uint32_t>(inicio) + c.r[v1].w[0]);
            li(c, v1, c.r[a1].w[0] - 2u);
            c.r[v1].d[0] = static_cast<std::int64_t>(inicio) < c.r[v1].sd[0] ? 1ull : 0ull;
            g.cycles(8);
            again = c.r[v1].d[0] != 0;
            if (again) co_await g.loop(base + 0x38u);  // salto hacia atras del original
        }
    }
    g.cycles(8);
    co_return c.r[v0].d[0];
}
Task FUN_0032B3B0(Guest &g) { return emit_strip_spans(g, 0x0032B3B0u, {42u, 0x00319700u, 0x64000000u, 3u, 32770u}, {43u, 0x003196D0u, 0x6E000000u, 2u, 49155u}); }  // FUN_0032B3B0
Task FUN_0032B890(Guest &g) { return emit_strip_spans(g, 0x0032B890u, {42u, 0x00319700u, 0x64000000u, 3u, 32770u}, {43u, 0x003196D0u, 0x6E000000u, 2u, 49155u}); }  // FUN_0032B890
Task FUN_0032C070(Guest &g) { return emit_strip_spans(g, 0x0032C070u, {41u, 0x00319730u, 0x6D000000u, 3u, 32770u}, {42u, 0x00319700u, 0x64000000u, 3u, 32771u}); }  // FUN_0032C070
Task FUN_0032C550(Guest &g) { return emit_strip_spans(g, 0x0032C550u, {41u, 0x00319730u, 0x6D000000u, 3u, 32770u}, {42u, 0x00319700u, 0x64000000u, 3u, 32771u}); }  // FUN_0032C550

// lote l97. Funciones gemelas: los puntos de retorno salen de la direccion (base).

// Bloque de datos de una parte del paquete: si el bit de [a0+4] esta apagado y a2 > 0, guarda a3 en +flag, a2 redondeado hacia arriba a multiplo de 4 en
// +mitad y el bloque en +destino (a1, o uno pedido con FUN_00100480 y construido con FUN_001022A0), y ajusta el bit en [a0+4].
struct PacketBlock {
    std::uint32_t bit, flag, mitad, destino, constructor, paso;
    int corrimiento;
};
Task set_packet_block(Guest &g, std::uint32_t base, PacketBlock b) {
    Cpu &c = *g.c;
    const std::uint32_t self = c.r[a0].w[0];
    std::uint64_t cantidad = 0;
    li(c, v1, g.read32(self + 4u));
    c.r[v1].d[0] &= b.bit;
    g.cycles(8);
    if (c.r[v1].d[0] == 0) {
        g.cycles(2);
        if (c.r[a2].sd[0] > 0) {
            const std::uint32_t dato = c.r[a1].w[0];
            const bool pedir = c.r[a1].d[0] == 0;
            li(c, v1, c.r[a2].w[0] << 2);
            g.write8(self + b.flag, c.r[a3].w[0]);
            li(c, v1, c.r[v1].w[0] - 1u);
            li(c, v1, c.r[v1].w[0] >> 4);
            li(c, v1, c.r[v1].w[0] + 1u);
            li(c, v1, c.r[v1].w[0] << 4);
            li(c, v1, c.r[v1].w[0] >> 2);
            g.cycles(9);
            g.write16(self + b.mitad, c.r[v1].w[0]);
            if (pedir) {
                cantidad = g.read16(self + b.mitad);
                li(c, v0, static_cast<std::uint32_t>(cantidad) << b.corrimiento);
                g.cycles(4);
                li(c, a0, c.r[v0].w[0] + 16u);
                co_await g.invoke(0x00100480u, base + (b.bit == 1u ? 0x80u : 0x84u));
                li(c, a1, b.constructor);
                c.r[t0].d[0] = cantidad;
                c.r[a0].d[0] = c.r[v0].d[0];
                c.r[a2].d[0] = 0;
                g.cycles(7);
                li(c, a3, b.paso);
                co_await g.invoke(0x001022A0u, base + (b.bit == 1u ? 0x9Cu : 0xA0u));
                g.write32(self + b.destino, c.r[v0].w[0]);
                g.cycles(3);
                c.r[t0].d[0] = 1;
                co_await g.loop(base + 0x50u);  // salto hacia atras del original
            } else {
                g.write32(self + b.destino, dato);
                g.cycles(1);
            }
            li(c, a1, g.read32(self + 4u));
            li(c, a0, 0u - (b.bit + 1u));
            if (b.bit == 1u) {
                c.r[v1].d[0] = c.r[t0].d[0] & 255ull;
            } else {
                li(c, v1, b.bit);
                if (c.r[t0].d[0] == 0) c.r[v1].d[0] = 0;
            }
            c.r[a0].d[0] = c.r[a1].d[0] & c.r[a0].d[0];
            c.r[v1].d[0] = c.r[a0].d[0] | c.r[v1].d[0];
            g.write32(self + 4u, c.r[v1].w[0]);
            g.cycles(b.bit == 1u ? 8 : 9);
            g.cycles(4);
            co_return c.r[v0].d[0];
        }
    }
    g.cycles(1);
    g.cycles(4);
    co_return c.r[v0].d[0];
}
Task FUN_00319AB0(Guest &g) { return set_packet_block(g, 0x00319AB0u, {1u, 40u, 30u, 8u, 0x001A7720u, 16u, 4}); }  // FUN_00319AB0
Task FUN_00319790(Guest &g) { return set_packet_block(g, 0x00319790u, {16u, 44u, 38u, 24u, 0x00319850u, 8u, 3}); }  // FUN_00319790
Task FUN_00319870(Guest &g) { return set_packet_block(g, 0x00319870u, {8u, 43u, 36u, 20u, 0x001AE770u, 4u, 2}); }  // FUN_00319870
Task FUN_00319930(Guest &g) { return set_packet_block(g, 0x00319930u, {4u, 42u, 34u, 16u, 0x001AE3D0u, 8u, 3}); }  // FUN_00319930
Task FUN_003199F0(Guest &g) { return set_packet_block(g, 0x003199F0u, {2u, 41u, 32u, 12u, 0x00319850u, 8u, 3}); }  // FUN_003199F0

// Recorre los [[a0+miembro]+16] elementos de ese recurso: cada uno (FUN_003219E0) que su metodo 8 marca se trata entre FUN_0031F2B0 y
// FUN_0031F260 con FUN_00321AA0; si el recurso queda vacio se libera lo pedido en miembro-4 (FUN_0010F160, FUN_0010FF40).
Task sweep_member(Guest &g, std::uint32_t base, std::uint32_t miembro, std::uint32_t clase) {
    Cpu &c = *g.c;
    const std::uint32_t self = c.r[a0].w[0];
    li(c, v1, g.read32(self + miembro));
    li(c, v1, g.read32(c.r[v1].w[0] + 16u));
    c.r[v1].d[0] = 0ll < c.r[v1].sd[0] ? 1ull : 0ull;
    g.cycles(11);
    std::uint64_t indice = 0;
    if (c.r[v1].d[0] == 0) {
        g.cycles(2);
        g.cycles(6);
        co_return c.r[v0].d[0];
    }
    for (;;) {
        li(c, a0, g.read32(self + miembro));
        g.cycles(3);
        c.r[a1].d[0] = indice;
        co_await g.invoke(0x003219E0u, base + 0x40u);
        const std::uint32_t tabla = g.read32(c.r[v0].w[0]);
        const std::uint64_t elemento = c.r[v0].d[0];
        const std::uint32_t metodo = g.read32(tabla + 8u);
        g.cycles(5);
        c.r[a0].d[0] = elemento;
        co_await g.invoke(metodo, base + 0x54u);
        g.cycles(2);
        const bool marcado = c.r[v0].d[0] != 0;
        li(c, a0, c.r[gp].w[0] - 28664u);
        if (marcado) {
            g.cycles(2);
            co_await g.invoke(0x0031F2B0u, base + 0x88u);
            li(c, a0, g.read32(self + miembro));
            g.cycles(3);
            c.r[a1].d[0] = elemento;
            co_await g.invoke(0x00321AA0u, base + 0x94u);
            li(c, v0, g.read32(self + miembro));
            li(c, v0, g.read32(c.r[v0].w[0] + 16u));
            g.cycles(4);
            if (c.r[v0].d[0] == 0) {
                li(c, a1, g.read32(self + miembro - 4u));
                g.cycles(3);
                li(c, a0, clase);
                co_await g.invoke(0x0010F160u, base + 0xB0u);
                g.cycles(2);
                const bool hecho = c.r[v0].d[0] != 0;
                li(c, a0, clase);
                if (!hecho) {
                    g.cycles(2);
                    co_await g.invoke(0x0010FF40u, base + 0xC0u);
                }
            }
            g.cycles(2);
            li(c, a0, c.r[gp].w[0] - 28664u);
            co_await g.invoke(0x0031F260u, base + 0xC8u);
            g.cycles(2);
            indice = word(static_cast<std::uint32_t>(indice) - 1u);
            co_await g.loop(base + 0x60u);  // salto hacia atras del original
        } else {
            g.cycles(1);
        }
        li(c, v1, g.read32(self + miembro));
        indice = word(static_cast<std::uint32_t>(indice) + 1u);
        li(c, v1, g.read32(c.r[v1].w[0] + 16u));
        c.r[v1].d[0] = static_cast<std::int64_t>(indice) < c.r[v1].sd[0] ? 1ull : 0ull;
        g.cycles(6);
        if (c.r[v1].d[0] == 0) break;
        co_await g.loop(base + 0x34u);
    }
    g.cycles(2);
    co_await g.loop(base + 0x2Cu);
    g.cycles(2);
    g.cycles(6);
    co_return c.r[v0].d[0];
}
Task FUN_0031F410(Guest &g) { return sweep_member(g, 0x0031F410u, 260u, 1u); }  // FUN_0031F410
Task FUN_0031F700(Guest &g) { return sweep_member(g, 0x0031F700u, 228u, 0u); }  // FUN_0031F700
Task FUN_0031F9C0(Guest &g) { return sweep_member(g, 0x0031F9C0u, 196u, 3u); }  // FUN_0031F9C0
Task FUN_0031FC80(Guest &g) { return sweep_member(g, 0x0031FC80u, 164u, 2u); }  // FUN_0031FC80

// Para cada uno de los [a0+264] objetos de la lista [a0+272] con +56 no nulo, llama a FUN_0013E9E0 sobre sus [obj+52] elementos de 28
// bytes, con a1 = modo y a2 = el a1 recibido.
Task apply_to_list_elements(Guest &g, std::uint32_t base, std::uint32_t modo) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t objeto = c.r[a0].w[0];
    li(c, v1, g.read32(objeto + 272u));
    g.cycles(11);
    const bool sin_lista = c.r[v1].d[0] == 0;
    const std::uint64_t dato = c.r[a1].d[0];
    if (!sin_lista) {
        c.r[v1].d[0] = g.read16(self + 264u);
        const bool hay = 0ll < c.r[v1].sd[0];
        g.cycles(4);
        std::uint64_t i = 0;
        if (hay) {
            for (bool again = true; again;) {
                li(c, v1, g.read32(self + 272u));
                c.r[a0].d[0] = i & 65535ull;
                li(c, a0, c.r[a0].w[0] << 2);
                li(c, v1, c.r[v1].w[0] + c.r[a0].w[0]);
                const std::uint64_t hijo = word(g.read32(c.r[v1].w[0]));
                g.cycles(7);
                if (hijo != 0) {
                    li(c, v1, g.read32(hijo + 56u));
                    g.cycles(3);
                    if (c.r[v1].d[0] != 0) {
                        c.r[v1].d[0] = g.read16(hijo + 52u);
                        const bool tiene = 0ll < c.r[v1].sd[0];
                        g.cycles(4);
                        std::uint64_t j = 0;
                        if (tiene) {
                            g.cycles(1);
                            for (bool sigue = true; sigue;) {
                                li(c, v0, g.read32(hijo + 56u));
                                c.r[a0].d[0] = j & 65535ull;
                                c.r[a1].d[0] = modo;
                                li(c, v1, c.r[a0].w[0] << 3);
                                c.r[a2].d[0] = dato;
                                li(c, v1, c.r[v1].w[0] - c.r[a0].w[0]);
                                li(c, v1, c.r[v1].w[0] << 2);
                                g.cycles(9);
                                li(c, a0, c.r[v0].w[0] + c.r[v1].w[0]);
                                co_await g.invoke(0x0013E9E0u, base + 0x9Cu);
                                c.r[v1].d[0] = g.read16(hijo + 52u);
                                li(c, a0, static_cast<std::uint32_t>(j) + 1u);
                                j = c.r[a0].d[0] & 65535ull;
                                c.r[v1].d[0] = static_cast<std::int64_t>(j) < c.r[v1].sd[0] ? 1ull : 0ull;
                                g.cycles(6);
                                sigue = c.r[v1].d[0] != 0;
                                if (sigue) co_await g.loop(base + 0x78u);  // salto hacia atras del original
                            }
                            g.cycles(1);
                        }
                    }
                }
                li(c, v1, static_cast<std::uint32_t>(i) + 1u);
                i = c.r[v1].d[0] & 65535ull;
                c.r[v1].d[0] = g.read16(self + 264u);
                c.r[v1].d[0] = static_cast<std::int64_t>(i) < c.r[v1].sd[0] ? 1ull : 0ull;
                g.cycles(6);
                again = c.r[v1].d[0] != 0;
                if (again) co_await g.loop(base + 0x3Cu);  // salto hacia atras del original
            }
        }
    }
    g.cycles(8);
    co_return c.r[v0].d[0];
}
Task FUN_00151510(Guest &g) { return apply_to_list_elements(g, 0x00151510u, 0u); }  // FUN_00151510
Task FUN_00151600(Guest &g) { return apply_to_list_elements(g, 0x00151600u, 1u); }  // FUN_00151600

// lote l98.

// FUN_00320F80: inserta el nodo a1 en la lista de [a0+4] antes del primero cuya palabra 12 supera la suya (FUN_003222F0 los enlaza), entre
// FUN_0031F2B0 y FUN_0031F260.
Task FUN_00320F80(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint64_t nodo = c.r[a1].d[0];
    const std::uint32_t lista = static_cast<std::uint32_t>(self);
    g.cycles(8);
    li(c, a0, c.r[gp].w[0] - 28664u);
    co_await g.invoke(0x0031F2B0u, 0x00320FA0u);
    li(c, a1, g.read32(lista + 4u));
    c.r[a0].d[0] = 0;
    li(c, v1, g.read32(static_cast<std::uint32_t>(nodo) + 12u));
    g.cycles(5);
    const bool vacia = c.r[a1].d[0] == 0;
    c.r[a2].d[0] = c.r[a1].d[0];
    if (!vacia) {
        for (bool again = true; again;) {
            li(c, v0, g.read32(c.r[a2].w[0] + 12u));
            const bool mayor = c.r[v1].sd[0] < c.r[v0].sd[0];
            g.cycles(4);
            if (mayor) {
                g.cycles(2);
                if (c.r[a0].d[0] != 0) break;
                g.cycles(2);
                c.r[a0].d[0] = nodo;
                co_await g.invoke(0x003222F0u, 0x00320FD4u);
                li(c, a0, c.r[gp].w[0] - 28664u);
                g.cycles(3);
                g.write32(lista + 4u, static_cast<std::uint32_t>(nodo));
                co_await g.invoke(0x0031F260u, 0x00320FE0u);
                g.cycles(2);
                g.cycles(4);
                co_return c.r[v0].d[0];
            }
            c.r[a0].d[0] = c.r[a2].d[0];
            li(c, a2, g.read32(c.r[a2].w[0] + 4u));
            g.cycles(4);
            again = c.r[a2].d[0] != 0;
            if (again) co_await g.loop(0x00320FB4u);  // salto hacia atras del original
        }
    }
    g.cycles(2);
    const bool primero = c.r[a0].d[0] == 0;
    c.r[a1].d[0] = nodo;
    g.cycles(2);
    if (primero) {
        g.write32(lista + 4u, static_cast<std::uint32_t>(nodo));
        co_await g.loop(0x00321008u);
    } else {
        co_await g.invoke(0x003222F0u, 0x00321008u);
    }
    g.cycles(2);
    li(c, a0, c.r[gp].w[0] - 28664u);
    co_await g.invoke(0x0031F260u, 0x00321010u);
    g.cycles(2);
    g.cycles(1);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_00329210: metodo 32 del objeto [a0+32] si existe; metodo 16 de cada elemento (FUN_003219E0) de [[a0+36]] con a1; despues
// FUN_00316380 con (a0, a1).
Task FUN_00329210(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t objeto = c.r[a0].w[0];
    li(c, a0, g.read32(objeto + 32u));
    g.cycles(9);
    const bool sin_objeto = c.r[a0].d[0] == 0;
    const std::uint64_t dato = c.r[a1].d[0];
    if (!sin_objeto) {
        const std::uint32_t metodo = g.read32(g.read32(c.r[a0].w[0] + 20u) + 32u);
        g.cycles(4);
        co_await g.invoke(metodo, 0x00329244u);
    }
    li(c, v1, g.read32(objeto + 36u));
    g.cycles(3);
    if (c.r[v1].d[0] != 0) {
        li(c, v0, g.read32(c.r[v1].w[0]));
        li(c, v0, g.read32(c.r[v0].w[0] + 16u));
        const bool hay = 0ll < c.r[v0].sd[0];
        g.cycles(5);
        std::uint64_t i = 0;
        if (hay) {
            for (bool again = true; again;) {
                li(c, a0, g.read32(c.r[v1].w[0]));
                g.cycles(3);
                c.r[a1].d[0] = i;
                co_await g.invoke(0x003219E0u, 0x00329270u);
                const std::uint32_t tabla = g.read32(c.r[v0].w[0] + 8u);
                c.r[a0].d[0] = c.r[v0].d[0];
                const std::uint32_t metodo = g.read32(tabla + 16u);
                g.cycles(5);
                c.r[a1].d[0] = dato;
                co_await g.invoke(metodo, 0x00329284u);
                li(c, v1, g.read32(objeto + 36u));
                i = word(static_cast<std::uint32_t>(i) + 1u);
                li(c, v0, g.read32(c.r[v1].w[0]));
                li(c, v0, g.read32(c.r[v0].w[0] + 16u));
                c.r[v0].d[0] = static_cast<std::int64_t>(i) < c.r[v0].sd[0] ? 1ull : 0ull;
                g.cycles(7);
                again = c.r[v0].d[0] != 0;
                if (again) co_await g.loop(0x00329264u);  // salto hacia atras del original
            }
        }
    }
    c.r[a0].d[0] = self;
    g.cycles(3);
    c.r[a1].d[0] = dato;
    co_await g.invoke(0x00316380u, 0x003292ACu);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// (a0, 0, a2, a3, t0 = 1) para las partes de los constructores.
void part_call(Cpu &c, std::uint64_t self, std::uint64_t numero, std::uint32_t banderas) {
    c.r[a0].d[0] = self;
    c.r[a1].d[0] = 0;
    c.r[a2].d[0] = numero;
    li(c, a3, banderas);
    li(c, t0, 1u);
}

// Tablas de 0032BF70, 0032CC40 y 003289E0: v0 = tabla de a0, v1 = la de a0+64 (quien llama la escribe); deja a0.
void set_vtables(Cpu &c, Guest &g, std::uint64_t self, std::uint32_t tabla_a, std::uint32_t tabla_b) {
    li(c, v0, 0x004D0000u);
    li(c, v1, 0x004D0000u);
    li(c, v0, c.r[v0].w[0] - tabla_a);
    li(c, v1, c.r[v1].w[0] - tabla_b);
    g.write32(self, c.r[v0].w[0]);
    c.r[a0].d[0] = self;
}

// construct_003289E0: constructor (base construct_003169D0): dos tablas, partes FUN_00319AB0, FUN_00319930 y FUN_00319870, etiqueta en +48/+56 y
// metodos 32 y 28. Devuelve a0.
Task construct_003289E0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    g.cycles(8);
    const std::uint64_t dato = c.r[a1].d[0];
    co_await g.invoke(0x003169D0u, 0x00328A00u);
    set_vtables(c, g, self, 13952u, 13912u);
    c.r[v0].d[0] = dato & 65535ull;
    g.write32(self + 64u, c.r[v1].w[0]);
    const std::uint64_t doble = word(c.r[v0].w[0] << 1);
    part_call(c, self, doble, 2u);
    g.cycles(14);
    co_await g.invoke(0x00319AB0u, 0x00328A38u);
    part_call(c, self, doble, 2u);
    g.cycles(6);
    co_await g.invoke(0x00319930u, 0x00328A50u);
    part_call(c, self, dato & 65535ull, 1u);
    g.cycles(6);
    c.r[t0].d[0] = c.r[a3].d[0];
    co_await g.invoke(0x00319870u, 0x00328A68u);
    li(c, v0, 0x500B0000u);
    c.r[a1].d[0] = 32768ull;
    c.r[v1].d[0] = c.r[v0].d[0] | 16384ull;
    li(c, v0, 0x00040000u);
    c.r[v1].d[0] <<= 32;
    c.r[v0].d[0] |= 9234ull;
    st64(static_cast<std::uint32_t>(self) + 56u, c.r[v0].d[0]);
    c.r[v0].d[0] = c.r[a1].d[0] | c.r[v1].d[0];
    st64(static_cast<std::uint32_t>(self) + 48u, c.r[v0].d[0]);
    const std::uint32_t metodo_32 = g.read32(g.read32(self) + 32u);
    g.cycles(13);
    c.r[a0].d[0] = self;
    co_await g.invoke(metodo_32, 0x00328A9Cu);
    const std::uint32_t tabla = g.read32(self);
    c.r[a1].d[0] = dato;
    const std::uint32_t metodo_28 = g.read32(tabla + 28u);
    g.cycles(5);
    c.r[a0].d[0] = self;
    co_await g.invoke(metodo_28, 0x00328AB0u);
    c.r[v0].d[0] = self;
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_003299E0: construye construct_003289E0 con 0, cambia las tablas, partes con 3, 2 y 1 veces a1 & 0xFFFF, etiqueta y metodo 28.
Task FUN_003299E0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t dato = c.r[a1].d[0];
    c.r[a1].d[0] = 0;
    g.cycles(9);
    const std::uint64_t self = c.r[a0].d[0];
    co_await g.invoke(0x003289E0u, 0x00329A04u);
    li(c, v0, 0x004D0000u);
    li(c, v1, 0x004D0000u);
    li(c, v0, c.r[v0].w[0] - 13752u);
    li(c, v1, c.r[v1].w[0] - 13792u);
    const std::uint64_t numero = dato & 65535ull;
    g.write32(self + 64u, c.r[v0].w[0]);
    li(c, v0, static_cast<std::uint32_t>(numero) << 1);
    g.write32(self, c.r[v1].w[0]);
    li(c, a2, c.r[v0].w[0] + static_cast<std::uint32_t>(numero));
    part_call(c, self, c.r[a2].d[0], 3u);
    g.cycles(14);
    co_await g.invoke(0x00319AB0u, 0x00329A3Cu);
    part_call(c, self, word(static_cast<std::uint32_t>(numero) << 1), 2u);
    g.cycles(6);
    co_await g.invoke(0x00319930u, 0x00329A54u);
    part_call(c, self, numero, 1u);
    g.cycles(6);
    c.r[t0].d[0] = c.r[a3].d[0];
    co_await g.invoke(0x00319870u, 0x00329A6Cu);
    li(c, v0, 0x900A0000u);
    c.r[v1].d[0] = 32768ull;
    c.r[v0].d[0] |= 16384ull;
    c.r[a1].d[0] = dato;
    c.r[a0].d[0] = c.r[v0].d[0] << 32;
    c.r[a0].d[0] = c.r[v1].d[0] | c.r[a0].d[0];
    li(c, v0, 4u);
    c.r[v1].d[0] = c.r[v0].d[0] << 32;
    st64(static_cast<std::uint32_t>(self) + 48u, c.r[a0].d[0]);
    c.r[v0].d[0] = word(0x24242412u);
    c.r[v0].d[0] |= c.r[v1].d[0];
    st64(static_cast<std::uint32_t>(self) + 56u, c.r[v0].d[0]);
    const std::uint32_t metodo = g.read32(g.read32(self) + 28u);
    g.cycles(17);
    c.r[a0].d[0] = self;
    co_await g.invoke(metodo, 0x00329AB0u);
    c.r[v0].d[0] = self;
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// construct_0032BF70: constructor sobre FUN_0032CED0: dos tablas, FUN_00319AB0 con el doble de a1 & 0xFFFF, FUN_00319930 y FUN_00319870,
// etiqueta y metodos 32 y 28.
Task construct_0032BF70(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    g.cycles(8);
    const std::uint64_t dato = c.r[a1].d[0];
    co_await g.invoke(0x0032CED0u, 0x0032BF90u);
    set_vtables(c, g, self, 13120u, 13080u);
    c.r[v0].d[0] = dato & 65535ull;
    g.write32(self + 64u, c.r[v1].w[0]);
    part_call(c, self, word(c.r[v0].w[0] << 1), 2u);
    g.cycles(13);
    co_await g.invoke(0x00319AB0u, 0x0032BFC4u);
    const std::uint64_t numero = dato & 65535ull;
    part_call(c, self, numero, 1u);
    c.r[t0].d[0] = c.r[a3].d[0];
    g.cycles(7);
    co_await g.invoke(0x00319930u, 0x0032BFE0u);
    part_call(c, self, numero, 1u);
    c.r[t0].d[0] = c.r[a3].d[0];
    g.cycles(6);
    co_await g.invoke(0x00319870u, 0x0032BFF8u);
    li(c, v0, 0x300E0000u);
    c.r[a1].d[0] = 32768ull;
    g.cycles(2);
    c.r[v1].d[0] = c.r[v0].d[0] | 16384ull;
    li(c, v0, 1042u);
    st64(static_cast<std::uint32_t>(self) + 56u, c.r[v0].d[0]);
    c.r[v0].d[0] = c.r[v1].d[0] << 32;
    c.r[v0].d[0] = c.r[a1].d[0] | c.r[v0].d[0];
    st64(static_cast<std::uint32_t>(self) + 48u, c.r[v0].d[0]);
    const std::uint32_t metodo_32 = g.read32(g.read32(self) + 32u);
    g.cycles(10);
    c.r[a0].d[0] = self;
    co_await g.invoke(metodo_32, 0x0032C028u);
    const std::uint32_t tabla = g.read32(self);
    c.r[a1].d[0] = dato;
    const std::uint32_t metodo_28 = g.read32(tabla + 28u);
    g.cycles(5);
    c.r[a0].d[0] = self;
    co_await g.invoke(metodo_28, 0x0032C03Cu);
    c.r[v0].d[0] = self;
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// construct_0032CC40: como construct_0032BF70, con las partes FUN_00319AB0, FUN_003199F0 y FUN_00319930.
Task construct_0032CC40(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    g.cycles(8);
    const std::uint64_t dato = c.r[a1].d[0];
    co_await g.invoke(0x0032CED0u, 0x0032CC60u);
    set_vtables(c, g, self, 12928u, 12888u);
    c.r[v0].d[0] = dato & 65535ull;
    g.write32(self + 64u, c.r[v1].w[0]);
    const std::uint64_t doble = word(c.r[v0].w[0] << 1);
    part_call(c, self, doble, 2u);
    g.cycles(14);
    co_await g.invoke(0x00319AB0u, 0x0032CC98u);
    part_call(c, self, doble, 2u);
    g.cycles(6);
    co_await g.invoke(0x003199F0u, 0x0032CCB0u);
    part_call(c, self, dato & 65535ull, 1u);
    c.r[t0].d[0] = c.r[a3].d[0];
    g.cycles(6);
    co_await g.invoke(0x00319930u, 0x0032CCC8u);
    li(c, v0, 0x300E0000u);
    c.r[a1].d[0] = 32768ull;
    c.r[v1].d[0] = c.r[v0].d[0] | 16384ull;
    li(c, v0, 1042u);
    st64(static_cast<std::uint32_t>(self) + 56u, c.r[v0].d[0]);
    c.r[v0].d[0] = c.r[v1].d[0] << 32;
    c.r[v0].d[0] = c.r[a1].d[0] | c.r[v0].d[0];
    st64(static_cast<std::uint32_t>(self) + 48u, c.r[v0].d[0]);
    const std::uint32_t metodo_32 = g.read32(g.read32(self) + 32u);
    g.cycles(12);
    c.r[a0].d[0] = self;
    co_await g.invoke(metodo_32, 0x0032CCF8u);
    const std::uint32_t tabla = g.read32(self);
    c.r[a1].d[0] = dato;
    const std::uint32_t metodo_28 = g.read32(tabla + 28u);
    g.cycles(5);
    c.r[a0].d[0] = self;
    co_await g.invoke(metodo_28, 0x0032CD0Cu);
    c.r[v0].d[0] = self;
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// lote l99.

// FUN_00320620: pide 4096 bytes (FUN_00100590), los prepara como nodo raiz con 127 elementos libres de 32 bytes enlazados y guarda el puntero
// en [gp-28652] (0 si no hay memoria).
Task FUN_00320620(Guest &g) {
    Cpu &c = *g.c;
    li(c, a0, 4096u);
    g.cycles(5);
    co_await g.invoke(0x00100590u, 0x00320634u);
    g.cycles(2);
    const std::uint64_t bloque = c.r[v0].d[0];
    const std::uint32_t base = c.r[v0].w[0];
    if (c.r[v0].d[0] == 0) {
        g.cycles(2);
        g.write32(c.r[gp].w[0] - 28652u, base);
        g.cycles(4);
        co_return c.r[v0].d[0];
    }
    g.cycles(2);
    c.r[a0].d[0] = bloque;
    co_await g.invoke(0x00322DF0u, 0x0032064Cu);
    li(c, v1, 0x004C0000u);
    li(c, v0, 0x004D0000u);
    li(c, v1, c.r[v1].w[0] - 10416u);
    li(c, a1, 0x00320000u);
    g.write32(base, c.r[v1].w[0]);
    li(c, a2, 0x00320000u);
    li(c, v0, c.r[v0].w[0] - 14976u);
    g.write32(base + 4u, 0u);
    g.write32(base, c.r[v0].w[0]);
    li(c, a0, base + 32u);
    li(c, a1, c.r[a1].w[0] + 1952u);
    li(c, a2, c.r[a2].w[0] + 1856u);
    li(c, a3, 32u);
    li(c, t0, 127u);
    g.cycles(16);
    g.write32(base + 8u, 0u);
    co_await g.invoke(0x001020B0u, 0x0032068Cu);
    li(c, v1, 127u);
    li(c, a0, c.r[v1].w[0] - 1u);
    g.cycles(4);
    const bool uno = c.r[a0].d[0] == 0;
    li(c, a1, base + 32u);
    if (!uno) {
        for (bool again = true; again;) {
            li(c, v1, c.r[a1].w[0] + 32u);
            li(c, a0, c.r[a0].w[0] - 1u);
            g.write32(c.r[a1].w[0] + 4u, c.r[v1].w[0]);
            c.r[a1].d[0] = c.r[v1].d[0];
            g.cycles(7);
            again = c.r[a0].d[0] != 0;
            if (again) co_await g.loop(0x0032069Cu);  // salto hacia atras del original
        }
    }
    li(c, v1, base + 32u);
    g.cycles(3);
    g.write32(base + 12u, c.r[v1].w[0]);
    co_await g.loop(0x0032063Cu);
    g.cycles(2);
    g.write32(c.r[gp].w[0] - 28652u, base);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_00319DC0: busca entre los [[a0+208]+16] elementos (FUN_003219E0) el primero que FUN_00321990 acepta para a1 y se lo pasa a
// FUN_00321AA0.
Task FUN_00319DC0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = c.r[a0].w[0];
    const std::uint64_t clave = c.r[a1].d[0];
    li(c, v1, g.read32(self + 208u));
    li(c, v1, g.read32(c.r[v1].w[0] + 16u));
    c.r[v1].d[0] = 0ll < c.r[v1].sd[0] ? 1ull : 0ull;
    g.cycles(13);
    std::uint64_t indice = 0;
    if (c.r[v1].d[0] == 0) {
        g.cycles(2);
        g.cycles(6);
        co_return c.r[v0].d[0];
    }
    for (;;) {
        li(c, a0, g.read32(self + 208u));
        g.cycles(3);
        c.r[a1].d[0] = indice;
        co_await g.invoke(0x003219E0u, 0x00319E08u);
        li(c, a0, g.read32(c.r[v0].w[0]));
        const std::uint32_t elemento = c.r[v0].w[0];
        g.cycles(4);
        c.r[a1].d[0] = clave;
        co_await g.invoke(0x00321990u, 0x00319E18u);
        c.r[v1].d[0] = 0ull < c.r[v0].d[0] ? 1ull : 0ull;
        c.r[v1].d[0] ^= 1ull;
        g.cycles(4);
        if (c.r[v1].d[0] == 0) {
            li(c, a0, g.read32(elemento));
            g.cycles(3);
            c.r[a1].d[0] = clave;
            co_await g.invoke(0x00321AA0u, 0x00319E34u);
            g.cycles(2);
            break;
        }
        li(c, v1, g.read32(self + 208u));
        indice = word(static_cast<std::uint32_t>(indice) + 1u);
        li(c, v1, g.read32(c.r[v1].w[0] + 16u));
        c.r[v1].d[0] = static_cast<std::int64_t>(indice) < c.r[v1].sd[0] ? 1ull : 0ull;
        g.cycles(6);
        if (c.r[v1].d[0] != 0) {
            co_await g.loop(0x00319DFCu);  // salto hacia atras del original
            continue;
        }
        g.cycles(2);
        co_await g.loop(0x00319DF4u);
        g.cycles(2);
        g.cycles(6);
        co_return c.r[v0].d[0];
    }
    g.cycles(1);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_00152CC0: copia +52, +56 y +60 de a1, llama a FUN_00321C40 con cada uno de los +56 bloques de 16 bytes de +52 reinicia +28..+42 y pone 1 en +48.
Task FUN_00152CC0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t destino = c.r[a0].w[0];
    const std::uint32_t origen = c.r[a1].w[0];
    li(c, a3, g.read32(origen + 52u));
    c.r[a2].d[0] = g.read16(origen + 56u);
    li(c, v1, 1u);
    g.write32(destino + 52u, c.r[a3].w[0]);
    li(c, a1, g.read32(origen + 60u));
    g.write16(destino + 56u, c.r[a2].w[0]);
    g.write32(destino + 60u, c.r[a1].w[0]);
    g.write8(destino + 48u, c.r[v1].w[0]);
    c.r[v1].d[0] = g.read16(destino + 56u);
    c.r[v1].d[0] = 0ll < c.r[v1].sd[0] ? 1ull : 0ull;
    g.cycles(17);
    std::uint64_t i = 0;
    if (c.r[v1].d[0] != 0) {
        for (bool again = true; again;) {
            li(c, a0, g.read32(self));
            c.r[v0].d[0] = i & 65535ull;
            li(c, v1, c.r[v0].w[0] << 4);
            li(c, v0, g.read32(self + 52u));
            li(c, a2, g.read32(c.r[a0].w[0] + 16u));
            g.cycles(7);
            li(c, a1, c.r[v0].w[0] + c.r[v1].w[0]);
            co_await g.invoke(0x00321C40u, 0x00152D40u);
            c.r[v1].d[0] = g.read16(self + 56u);
            li(c, a0, static_cast<std::uint32_t>(i) + 1u);
            i = c.r[a0].d[0] & 65535ull;
            c.r[v1].d[0] = static_cast<std::int64_t>(i) < c.r[v1].sd[0] ? 1ull : 0ull;
            g.cycles(6);
            again = c.r[v1].d[0] != 0;
            if (again) co_await g.loop(0x00152D24u);  // salto hacia atras del original
        }
        g.cycles(2);
        li(c, a1, g.read32(self + 60u));
        co_await g.loop(0x00152D08u);
    } else {
        li(c, a1, g.read32(self + 60u));
        g.cycles(1);
    }
    li(c, a0, 0x3F800000u);
    li(c, v1, 1u);
    g.write16(self + 40u, c.r[a1].w[0]);
    g.write32(self + 28u, 0u);
    g.write32(self + 32u, c.r[a0].w[0]);
    g.cycles(7);
    g.write8(self + 42u, c.r[v1].w[0]);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_00151450: constructor: si a1 (16 bits) no es 0 prepara +256 con FUN_0013EF40; luego FUN_00321E50 y FUN_0031C550, tablas y campos en
// cero (+268 = 1.0). Devuelve a0.
Task FUN_00151450(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t forma = c.r[a1].d[0];
    c.r[v0].d[0] = forma << 48;
    c.r[v0].d[0] = static_cast<std::uint64_t>(c.r[v0].sd[0] >> 48);
    g.cycles(9);
    const bool preparar = c.r[v0].d[0] != 0;
    const std::uint64_t self64 = c.r[a0].d[0];
    const std::uint32_t self = c.r[a0].w[0];
    if (preparar) {
        li(c, a0, self + 280u);
        g.cycles(3);
        g.write32(self + 256u, c.r[a0].w[0]);
        co_await g.invoke(0x0013EF40u, 0x001514ECu);
        g.cycles(2);
        li(c, a0, self + 4u);
        co_await g.loop(0x00151478u);  // salto hacia atras del original
    } else {
        li(c, a0, self + 4u);
        g.cycles(1);
    }
    li(c, a1, 16u);
    g.write32(self, c.r[a0].w[0]);
    g.cycles(4);
    c.r[a2].d[0] = 0;
    co_await g.invoke(0x00321E50u, 0x00151488u);
    g.cycles(2);
    li(c, a0, self + 32u);
    co_await g.invoke(0x0031C550u, 0x00151490u);
    li(c, v0, 0x004C0000u);
    li(c, a2, 0x004C0000u);
    g.write32(self + 240u, self);
    li(c, v0, c.r[v0].w[0] - 23408u);
    g.write32(self + 276u, c.r[v0].w[0]);
    li(c, a2, c.r[a2].w[0] - 23336u);
    li(c, a1, g.read32(self + 256u));
    li(c, a0, self + 280u);
    li(c, v1, 0x3F800000u);
    c.r[v0].d[0] = self64;
    g.write32(c.r[a1].w[0] + 16u, c.r[a2].w[0]);
    li(c, a1, g.read32(self + 256u));
    li(c, a0, c.r[a0].w[0] - c.r[a1].w[0]);
    g.write32(c.r[a1].w[0] + 20u, c.r[a0].w[0]);
    g.write32(self + 260u, 0u);
    g.write16(self + 264u, 0u);
    g.write8(self + 266u, 0u);
    g.write32(self + 268u, c.r[v1].w[0]);
    g.cycles(20);
    g.write32(self + 272u, 0u);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_00148B00: constructor: si a1 (16 bits) no es 0 prepara +68 y +84 (FUN_00323FA0, FUN_0013EF40); tablas, desplazamientos y FUN_00327F40.
// Devuelve a0.
Task FUN_00148B00(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t forma = c.r[a1].d[0];
    c.r[v0].d[0] = forma << 48;
    c.r[v0].d[0] = static_cast<std::uint64_t>(c.r[v0].sd[0] >> 48);
    g.cycles(9);
    const bool preparar = c.r[v0].d[0] != 0;
    const std::uint64_t self64 = c.r[a0].d[0];
    const std::uint32_t self = c.r[a0].w[0];
    if (preparar) {
        li(c, a0, self + 68u);
        li(c, v0, self + 84u);
        g.write32(self, c.r[a0].w[0]);
        g.cycles(5);
        g.write32(self + 4u, c.r[v0].w[0]);
        co_await g.invoke(0x00323FA0u, 0x00148B98u);
        g.cycles(2);
        li(c, a0, self + 84u);
        co_await g.invoke(0x0013EF40u, 0x00148BA0u);
        g.cycles(2);
        co_await g.loop(0x00148B24u);  // salto hacia atras del original
    }
    li(c, v0, 0x004C0000u);
    li(c, a3, 0x004C0000u);
    li(c, v0, c.r[v0].w[0] - 25072u);
    li(c, a2, 0x004C0000u);
    g.write32(self + 64u, c.r[v0].w[0]);
    li(c, a3, c.r[a3].w[0] - 25040u);
    li(c, a1, g.read32(self));
    li(c, a2, c.r[a2].w[0] - 25020u);
    li(c, v1, self + 68u);
    li(c, v0, self + 84u);
    li(c, a0, self + 16u);
    g.write32(c.r[a1].w[0] + 8u, c.r[a3].w[0]);
    li(c, a1, g.read32(self + 4u));
    g.write32(c.r[a1].w[0] + 16u, c.r[a2].w[0]);
    li(c, a1, g.read32(self));
    li(c, v1, c.r[v1].w[0] - c.r[a1].w[0]);
    g.write32(c.r[a1].w[0] + 12u, c.r[v1].w[0]);
    li(c, v1, g.read32(self + 4u));
    li(c, v0, c.r[v0].w[0] - c.r[v1].w[0]);
    g.write32(c.r[v1].w[0] + 20u, c.r[v0].w[0]);
    g.cycles(22);
    g.write32(self + 8u, 0u);
    co_await g.invoke(0x00327F40u, 0x00148B7Cu);
    g.cycles(2);
    c.r[v0].d[0] = self64;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// destruct_0032F7F0: libera los cuatro bloques +12..+24, pone +4..+10 en 0 y, si a1 (16 bits) es positivo, libera tambien el objeto
// (FUN_00100400). Devuelve a0.
Task destruct_0032F7F0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self64 = c.r[a0].d[0];
    const std::uint32_t self = c.r[a0].w[0];
    g.cycles(7);
    const bool nulo = c.r[a0].d[0] == 0;
    const std::uint64_t modo = c.r[a1].d[0];
    if (!nulo) {
        const std::uint32_t campos[4] = {12u, 16u, 20u, 24u};
        const std::uint32_t retornos[4] = {0x0032F820u, 0x0032F838u, 0x0032F850u, 0x0032F868u};
        for (int i = 0; i < 4; ++i) {
            li(c, v0, g.read32(self + campos[i]));
            g.cycles(i == 0 ? 3 : 4);
            if (c.r[v0].d[0] != 0) {
                g.cycles(2);
                li(c, a0, c.r[v0].w[0] - 16u);
                co_await g.invoke(0x00100380u, retornos[i]);
            }
            g.write32(self + campos[i], 0u);
        }
        c.r[v0].d[0] = modo << 48;
        g.write16(self + 4u, 0u);
        c.r[v0].d[0] = static_cast<std::uint64_t>(c.r[v0].sd[0] >> 48);
        g.write16(self + 6u, 0u);
        g.write16(self + 8u, 0u);
        g.cycles(8);
        const bool conservar = c.r[v0].sd[0] <= 0;
        g.write16(self + 10u, 0u);
        if (!conservar) {
            g.cycles(2);
            c.r[a0].d[0] = self64;
            co_await g.invoke(0x00100400u, 0x0032F890u);
        }
    }
    c.r[v0].d[0] = self64;
    g.cycles(6);
    co_return c.r[v0].d[0];
}
// lote 54
Task destroy_327cf0(Guest &g) { return destroy_and_free(g, 0x004CC8C0u, 8u, 0x00323F50u, 0x0u, 0x00327D20u, 0x00327D38u); }
Task destroy_327ee0(Guest &g) { return destroy_and_free(g, 0x004CC8E0u, 8u, 0x00323F50u, 0x0u, 0x00327F10u, 0x00327F28u); }
Task destroy_328010(Guest &g) { return destroy_and_free(g, 0x004CC900u, 8u, 0x00323F50u, 0x0u, 0x00328040u, 0x00328058u); }
Task destroy_328400(Guest &g) { return destroy_and_free(g, 0x004CC920u, 8u, 0x00323F50u, 0x0u, 0x00328430u, 0x00328448u); }
Task destroy_328500(Guest &g) { return destroy_and_free(g, 0x004CC940u, 8u, 0x00323F50u, 0x0u, 0x00328530u, 0x00328548u); }
Task destroy_3285f0(Guest &g) { return destroy_and_free(g, 0x004CC960u, 8u, 0x00323F50u, 0x0u, 0x00328620u, 0x00328638u); }
Task destroy_329af0(Guest &g) { return destroy_and_free(g, 0x004CCA60u, 32u, 0x00329BB0u, 0x0u, 0x00329B20u, 0x00329B38u); }
Task destroy_329bb0(Guest &g) { return destroy_and_free(g, 0x004CCA80u, 32u, 0x00329C50u, 0x0u, 0x00329BE0u, 0x00329BF8u); }
Task destroy_329ce0(Guest &g) { return destroy_and_free(g, 0x004CCAA0u, 32u, 0x00329AF0u, 0x0u, 0x00329D10u, 0x00329D28u); }
// lote 55
Task destroy_to_pool(Guest &g, std::uint32_t table, std::uint32_t base, std::uint32_t back, std::uint32_t freed) {  // como destroy_and_free, pero libera al pool de 20 (003205A0)
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = c.r[a0].w[0];
    const std::int16_t flags = static_cast<std::int16_t>(c.r[a1].w[0]);
    if (self == 0u) {
        c.r[v0].d[0] = self;
        g.cycles(13);
        co_return c.r[v0].d[0];
    }
    li(c, v0, table);
    li(c, a1, 0u);
    g.write32(object, table);
    g.cycles(12);
    co_await g.invoke(base, back);
    c.r[v0].sd[0] = flags;
    g.cycles(4);
    if (flags > 0) {
        c.r[a0].d[0] = self;
        li(c, a1, 20u);
        g.cycles(3);
        co_await g.invoke(0x003205A0u, freed);
    }
    c.r[v0].d[0] = self;
    g.cycles(flags > 0 ? 6 : 5);
    co_return c.r[v0].d[0];
}
Task destroy_3201c0(Guest &g) { return destroy_to_pool(g, 0x004CC520u, 0x003207E0u, 0x003201F0u, 0x0032020Cu); }
Task destroy_320230(Guest &g) { return destroy_to_pool(g, 0x004CC530u, 0x003207E0u, 0x00320260u, 0x0032027Cu); }
Task destroy_3202a0(Guest &g) { return destroy_to_pool(g, 0x004CC540u, 0x003207E0u, 0x003202D0u, 0x003202ECu); }
Task destroy_320310(Guest &g) { return destroy_to_pool(g, 0x004CC550u, 0x003207E0u, 0x00320340u, 0x0032035Cu); }
Task destroy_3207e0(Guest &g) { return destroy_to_pool(g, 0x004CC5A0u, 0x00322520u, 0x00320810u, 0x0032082Cu); }
Task destroy_31eb10(Guest &g) { return destroy_to_pool(g, 0x004CC450u, 0x003207E0u, 0x0031EB40u, 0x0031EB5Cu); }
Task destroy_31ed50(Guest &g) { return destroy_to_pool(g, 0x004CC470u, 0x003207E0u, 0x0031ED80u, 0x0031ED9Cu); }
Task destroy_322280(Guest &g) { return destroy_to_pool(g, 0x004CC690u, 0x003207E0u, 0x003222B0u, 0x003222CCu); }
Task release_14e1b0(Guest &g) {  // suelta el recurso de +8, cierra el de +4 y el de +0
    Cpu &c = *g.c;
    const std::uint32_t object = c.r[a0].w[0];
    li(c, v0, g.read32(object));
    li(c, a0, g.read32(c.r[v0].w[0] + 256u));
    g.cycles(7);
    co_await g.invoke(0x0013EE30u, 0x0014E1CCu);
    li(c, a0, g.read32(object + 8u));
    g.cycles(3);
    if (c.r[a0].d[0] != 0u) {
        li(c, a1, object);
        if (object != 0u) li(c, a1, g.read32(object + 4u));
        g.cycles(object != 0u ? 5 : 4);
        co_await g.invoke(0x002B74D0u, 0x0014E1ECu);
        g.write32(object + 8u, 0u);
        g.cycles(1);
    }
    li(c, a0, g.read32(object + 4u));
    li(c, a1, 0u);
    g.cycles(3);
    co_await g.invoke(0x002B7430u, 0x0014E1FCu);
    li(c, a0, g.read32(object));
    g.cycles(2);
    co_await g.invoke(0x00151250u, 0x0014E204u);
    g.cycles(4);
    co_return c.r[v0].d[0];
}
Task release_14e710(Guest &g) {  // suelta el recurso de +8, cierra el de +4 y el de +0
    Cpu &c = *g.c;
    const std::uint32_t object = c.r[a0].w[0];
    li(c, v0, g.read32(object));
    li(c, a0, g.read32(c.r[v0].w[0] + 256u));
    g.cycles(7);
    co_await g.invoke(0x0013EE30u, 0x0014E72Cu);
    li(c, a0, g.read32(object + 8u));
    g.cycles(3);
    if (c.r[a0].d[0] != 0u) {
        li(c, a1, object);
        if (object != 0u) li(c, a1, g.read32(object + 4u));
        g.cycles(object != 0u ? 5 : 4);
        co_await g.invoke(0x002B74D0u, 0x0014E74Cu);
        g.write32(object + 8u, 0u);
        g.cycles(1);
    }
    li(c, a0, g.read32(object + 4u));
    li(c, a1, 0u);
    g.cycles(3);
    co_await g.invoke(0x002B7430u, 0x0014E75Cu);
    li(c, a0, g.read32(object));
    g.cycles(2);
    co_await g.invoke(0x00151250u, 0x0014E764u);
    g.cycles(4);
    co_return c.r[v0].d[0];
}
Task construct_309480(Guest &g) {  // limpia 16 bytes (002E8ED0) y deja los campos en cero, con -1 en +36, +40 y +44
    Cpu &c = *g.c;
    const std::uint32_t object = c.r[a0].w[0];
    li(c, a1, 0u);
    li(c, a2, 16u);
    g.cycles(7);
    co_await g.invoke(0x002E8ED0u, 0x0030949Cu);
    li(c, v1, 0xFFFFFFFFu);
    li(c, v0, 1u);
    g.write32(object + 44u, 0xFFFFFFFFu);
    g.write32(object + 28u, 1u);
    for (std::uint32_t at = 0u; at <= 24u; at += 4u) g.write32(object + at, 0u);
    g.write32(object + 32u, 0u);
    g.write32(object + 36u, 0xFFFFFFFFu);
    g.write32(object + 40u, 0xFFFFFFFFu);
    g.cycles(18);
    co_return c.r[v0].d[0];
}
Task add_and_notify_3095d0(Guest &g) {  // suma a1 al contador +2384 y, si hay rutina para el aviso 36 (0030B5E0), la llama
    Cpu &c = *g.c;
    const std::uint32_t object = c.r[a0].w[0];
    const std::uint64_t self = c.r[a0].d[0], extra = c.r[a2].d[0];
    const std::uint32_t counters = object + 2384u;
    li(c, v0, g.read32(counters + 0u) + c.r[a1].w[0]);
    li(c, a1, 36u);
    g.write32(counters + 0u, c.r[v0].w[0]);
    g.cycles(13);
    co_await g.invoke(0x0030B5E0u, 0x00309604u);
    c.r[a0].d[0] = self;
    c.r[a1].d[0] = extra;
    li(c, a2, counters);
    g.cycles(4);
    if (c.r[v0].d[0] != 0u) {
        g.cycles(2);
        co_await g.invoke(c.r[v0].w[0], 0x0030961Cu);
    }
    g.cycles(6);
    co_return c.r[v0].d[0];
}
Task add_and_notify_309638(Guest &g) {  // suma a1 al contador +2388 y, si hay rutina para el aviso 37 (0030B5E0), la llama
    Cpu &c = *g.c;
    const std::uint32_t object = c.r[a0].w[0];
    const std::uint64_t self = c.r[a0].d[0], extra = c.r[a2].d[0];
    const std::uint32_t counters = object + 2384u;
    li(c, v0, g.read32(counters + 4u) + c.r[a1].w[0]);
    li(c, a1, 37u);
    g.write32(counters + 4u, c.r[v0].w[0]);
    g.cycles(13);
    co_await g.invoke(0x0030B5E0u, 0x0030966Cu);
    c.r[a0].d[0] = self;
    c.r[a1].d[0] = extra;
    li(c, a2, counters);
    g.cycles(4);
    if (c.r[v0].d[0] != 0u) {
        g.cycles(2);
        co_await g.invoke(c.r[v0].w[0], 0x00309684u);
    }
    g.cycles(6);
    co_return c.r[v0].d[0];
}
Task stop_309890(Guest &g) {  // si el estado +72 no es 1 y 00309918 da 0, pone +72 y +76 en 0 y avisa con 003098F8
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = c.r[a0].w[0];
    li(c, a1, 1u);
    li(c, v1, g.read32(object + 72u));
    li(c, v0, 0u);
    if (c.r[v1].d[0] == c.r[a1].d[0]) {
        g.cycles(12);
        co_return c.r[v0].d[0];
    }
    g.cycles(8);
    g.cycles(2);
    co_await g.invoke(0x00309918u, 0x003098B8u);
    li(c, a0, 1u);
    g.cycles(2);
    if (c.r[v0].d[0] != 0u) {
        g.cycles(4);
        co_return c.r[v0].d[0];
    }
    g.write32(object + 76u, 0u);
    g.write32(object + 72u, 0u);
    g.cycles(3);
    co_await g.invoke(0x003098F8u, 0x003098CCu);
    c.r[a0].d[0] = self;
    g.cycles(2);
    co_await g.invoke(0x00309978u, 0x003098D4u);
    const std::uint64_t result = c.r[v0].d[0];
    li(c, a0, 0u);
    g.cycles(3);
    co_await g.invoke(0x003098F8u, 0x003098E0u);
    c.r[v0].d[0] = result;
    g.cycles(5);
    co_return c.r[v0].d[0];
}
Task set_zclip_312448(Guest &g) {  // si 003124B0 acepta, guarda f13 en +64 y f12 en +60; antes avisa del error si no devuelve 1
    Cpu &c = *g.c;
    const std::uint32_t object = c.r[a0].w[0];
    const std::uint32_t near_bits = c.f[13], far_bits = c.f[12];
    g.cycles(9);
    co_await g.invoke(0x003124B0u, 0x0031246Cu);
    li(c, a2, 0x00478870u);
    li(c, v1, 1u);
    li(c, a0, 0u);
    li(c, a1, 0u);
    g.cycles(6);
    if (c.r[v0].d[0] != c.r[v1].d[0]) {
        g.cycles(2);
        co_await g.invoke(0x003114D8u, 0x0031248Cu);
    }
    g.write32(object + 64u, near_bits);
    g.write32(object + 60u, far_bits);
    g.cycles(8);
    co_return c.r[v0].d[0];
}
Task destroy_318cd0(Guest &g) {  // repone la tabla en +64, corre 003277B0 sobre +16 y, si la marca es > 0, libera
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = c.r[a0].w[0];
    const std::int16_t flags = static_cast<std::int16_t>(c.r[a1].w[0]);
    if (self == 0u) {
        c.r[v0].d[0] = self;
        g.cycles(13);
        co_return c.r[v0].d[0];
    }
    li(c, v0, 0x004CBF88u);
    li(c, a0, object + 16u);
    li(c, a1, 0xFFFFFFFFu);
    g.write32(object + 64u, 0x004CBF88u);
    g.cycles(13);
    co_await g.invoke(0x003277B0u, 0x00318D04u);
    c.r[v0].sd[0] = flags;
    g.cycles(4);
    if (flags > 0) {
        c.r[a0].d[0] = self;
        g.cycles(2);
        co_await g.invoke(0x00100400u, 0x00318D1Cu);
    }
    c.r[v0].d[0] = self;
    g.cycles(flags > 0 ? 6 : 5);
    co_return c.r[v0].d[0];
}
Task destroy_1501d0(Guest &g) {  // repone la tabla en +56, corre 00152840 y 00318090 y, si la marca es > 0, libera
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = c.r[a0].w[0];
    const std::int16_t flags = static_cast<std::int16_t>(c.r[a1].w[0]);
    if (self == 0u) {
        g.cycles(13);
        co_return c.r[v0].d[0];
    }
    li(c, v0, 0x004BA478u);
    g.write32(object + 56u, 0x004BA478u);
    g.cycles(11);
    co_await g.invoke(0x00152840u, 0x001501FCu);
    c.r[a0].d[0] = self;
    li(c, a1, 0u);
    g.cycles(3);
    co_await g.invoke(0x00318090u, 0x00150208u);
    c.r[v0].sd[0] = flags;
    g.cycles(4);
    if (flags > 0) {
        c.r[a0].d[0] = self;
        g.cycles(2);
        co_await g.invoke(0x00100400u, 0x00150220u);
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}
Task destroy_152ac0(Guest &g) {  // repone la tabla en +12, corre 00318700 y 003187A0 y, si la marca es > 0, libera
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = c.r[a0].w[0];
    const std::int16_t flags = static_cast<std::int16_t>(c.r[a1].w[0]);
    if (self == 0u) {
        g.cycles(13);
        co_return c.r[v0].d[0];
    }
    li(c, v0, 0x004BA530u);
    g.write32(object + 12u, 0x004BA530u);
    g.cycles(11);
    co_await g.invoke(0x00318700u, 0x00152AECu);
    c.r[a0].d[0] = self;
    li(c, a1, 0u);
    g.cycles(3);
    co_await g.invoke(0x003187A0u, 0x00152AF8u);
    c.r[v0].sd[0] = flags;
    g.cycles(4);
    if (flags > 0) {
        c.r[a0].d[0] = self;
        g.cycles(2);
        co_await g.invoke(0x00100400u, 0x00152B10u);
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}
Task destroy_152c50(Guest &g) {  // repone la tabla en +44, corre 00152B30 y 003182D0 y, si la marca es > 0, libera
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = c.r[a0].w[0];
    const std::int16_t flags = static_cast<std::int16_t>(c.r[a1].w[0]);
    if (self == 0u) {
        g.cycles(13);
        co_return c.r[v0].d[0];
    }
    li(c, v0, 0x004BA520u);
    g.write32(object + 44u, 0x004BA520u);
    g.cycles(11);
    co_await g.invoke(0x00152B30u, 0x00152C7Cu);
    c.r[a0].d[0] = self;
    li(c, a1, 0u);
    g.cycles(3);
    co_await g.invoke(0x003182D0u, 0x00152C88u);
    c.r[v0].sd[0] = flags;
    g.cycles(4);
    if (flags > 0) {
        c.r[a0].d[0] = self;
        g.cycles(2);
        co_await g.invoke(0x00100400u, 0x00152CA0u);
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}
Task destroy_159a60(Guest &g) {  // repone la tabla en +24, llama su metodo +12 y, si la marca es > 0, libera
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = c.r[a0].w[0];
    const std::int16_t flags = static_cast<std::int16_t>(c.r[a1].w[0]);
    if (self == 0u) {
        g.cycles(13);
        co_return c.r[v0].d[0];
    }
    li(c, v0, 0x004BA8A0u);
    g.write32(object + 24u, 0x004BA8A0u);
    li(c, t9, g.read32(object + 24u));
    li(c, t9, g.read32(c.r[t9].w[0] + 12u));
    g.cycles(14);
    co_await g.invoke(c.r[t9].w[0], 0x00159A98u);
    c.r[v0].sd[0] = flags;
    g.cycles(4);
    if (flags > 0) {
        c.r[a0].d[0] = self;
        g.cycles(2);
        co_await g.invoke(0x00100400u, 0x00159AB0u);
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}
Task construct_152050(Guest &g) {  // base 00319500, tabla en +0 y construye los tres miembros de +64, +144 y +240
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = c.r[a0].w[0];
    li(c, a1, 0u);
    g.cycles(6);
    co_await g.invoke(0x00319500u, 0x00152068u);
    li(c, v0, 65535u);
    li(c, v1, 0x004BA500u);
    li(c, a0, object + 64u);
    g.write32(object, 0x004BA500u);
    g.write16(object + 48u, 0u);
    g.write16(object + 50u, 65535u);
    g.write16(object + 52u, 0u);
    g.write32(object + 56u, 0u);
    g.cycles(10);
    co_await g.invoke(0x00329320u, 0x00152090u);
    li(c, a0, object + 144u);
    g.write32(object + 128u, 0u);
    g.cycles(3);
    co_await g.invoke(0x00327B90u, 0x0015209Cu);
    li(c, a0, object + 240u);
    g.cycles(2);
    co_await g.invoke(0x00327F40u, 0x001520A4u);
    c.r[v0].d[0] = self;
    g.cycles(5);
    co_return c.r[v0].d[0];
}
Task clear_001524E0(Guest &g) {  // 00321A30 sobre *(a0+28) y pone en cero +64..+124
    Cpu &c = *g.c;
    const std::uint32_t object = c.r[a0].w[0];
    li(c, a0, g.read32(object + 28u));
    g.cycles(6);
    co_await g.invoke(0x00321A30u, 0x001524F8u);
    for (std::uint32_t at = 64u; at <= 124u; at += 4u) g.write32(object + at, 0u);
    g.cycles(20);
    co_return c.r[v0].d[0];
}
Task release_1493b0(Guest &g) {  // borra el objeto de +180 (metodo +8 con 1) y los dos arreglos de +160 y +164
    Cpu &c = *g.c;
    const std::uint32_t object = c.r[a0].w[0];
    li(c, a0, g.read32(object + 180u));
    g.cycles(7);
    if (c.r[a0].d[0] != 0u) {
        li(c, t9, g.read32(c.r[a0].w[0] + 8u));
        li(c, t9, g.read32(c.r[t9].w[0] + 8u));
        li(c, a1, 1u);
        g.cycles(4);
        co_await g.invoke(c.r[t9].w[0], 0x001493DCu);
    }
    g.write32(object + 180u, 0u);
    li(c, a0, g.read32(object + 160u));
    g.cycles(3);
    co_await g.invoke(0x00100380u, 0x001493E8u);
    g.write32(object + 160u, 0u);
    li(c, v1, g.read32(object + 164u));
    g.cycles(4);
    if (c.r[v1].d[0] != 0u) {
        li(c, a0, c.r[v1].w[0] - 16u);
        g.cycles(2);
        co_await g.invoke(0x00100380u, 0x00149400u);
    }
    g.write32(object + 164u, 0u);
    g.write32(object + 144u, 0u);
    g.cycles(6);
    co_return c.r[v0].d[0];
}
Task submit_3216c0(Guest &g) {  // entre 0031F2B0 y 0031F260 pasa a0 a 00321C40; despues 0031ED30 con a0+32 y 0010F380
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    li(c, a0, c.r[28].w[0] - 28664u);
    g.cycles(6);
    co_await g.invoke(0x0031F2B0u, 0x003216D8u);
    li(c, v0, 0x00520000u);
    li(c, a0, g.read32(0x00527810u));
    li(c, a2, g.read32(c.r[a0].w[0] + 16u));
    c.r[a1].d[0] = self;
    g.cycles(5);
    co_await g.invoke(0x00321C40u, 0x003216ECu);
    li(c, a0, c.r[28].w[0] - 28664u);
    g.cycles(2);
    co_await g.invoke(0x0031F260u, 0x003216F4u);
    c.r[a0].d[0] = self;
    if (self != 0u) li(c, a0, static_cast<std::uint32_t>(self) + 32u);
    g.cycles(self != 0u ? 4 : 2);
    g.cycles(2);
    co_await g.invoke(0x0031ED30u, 0x0032170Cu);
    g.cycles(2);
    co_await g.invoke(0x0010F380u, 0x00321714u);
    g.cycles(4);
    co_return c.r[v0].d[0];
}
Task init_49ad30(Guest &g) {  // enlaza la lista de 00527810 consigo misma, 00321E50 y registra su destructor (001027D0)
    Cpu &c = *g.c;
    li(c, a0, 0x0052781Cu);
    li(c, v0, 0x00520000u);
    g.write32(0x00527810u, 0x0052781Cu);
    g.write32(0x00527818u, 0x0052781Cu);
    li(c, a1, 16u);
    li(c, a2, 0u);
    g.cycles(14);
    co_await g.invoke(0x00321E50u, 0x0049AD68u);
    li(c, a0, 0x00527810u);
    li(c, a1, 0x00321900u);
    li(c, a2, 0x005277F8u);
    g.write32(0x00527814u, 0u);
    g.cycles(7);
    co_await g.invoke(0x001027D0u, 0x0049AD84u);
    g.cycles(4);
    co_return c.r[v0].d[0];
}
Task may_act_308840(Guest &g) {  // con +56 y +20 del bloque +2564 activos, +688 en 0 y +716 < +180: devuelve si 00308E70 da algo
    Cpu &c = *g.c;
    const std::uint32_t block = c.r[a0].w[0] + 2564u, other = c.r[a0].w[0] + 3368u;
    c.r[a1].d[0] = c.r[a0].d[0];
    li(c, a2, block);
    li(c, v0, 1u);
    li(c, v1, g.read32(block + 56u));
    li(c, a1, other);
    g.cycles(8);
    bool pass = c.r[v1].d[0] != 0u;
    if (!pass) {
        g.cycles(3);
        co_return c.r[v0].d[0];
    }
    li(c, v1, g.read32(block + 20u));
    if (c.r[v1].d[0] == 0u) {
        g.cycles(5);
        co_return c.r[v0].d[0];
    }
    g.cycles(3);
    li(c, v1, g.read32(other + 688u));
    if (c.r[v1].d[0] != 0u) {
        g.cycles(5);
        co_return c.r[v0].d[0];
    }
    g.cycles(3);
    li(c, v1, g.read32(other + 716u));
    li(c, a1, g.read32(block + 180u));
    li(c, v1, c.r[v1].sd[0] < c.r[a1].sd[0] ? 1u : 0u);
    if (c.r[v1].d[0] == 0u) {
        g.cycles(7);
        co_return c.r[v0].d[0];
    }
    g.cycles(5);
    g.cycles(2);
    co_await g.invoke(0x00308E70u, 0x00308894u);
    c.r[v0].d[0] = c.r[v0].d[0] != 0u ? 1u : 0u;
    g.cycles(4);
    co_return c.r[v0].d[0];
}
Task construct_32e650(Guest &g) {  // base 00319020, tabla en +144, 003164F0 sobre +208 y marca 8 en +140 si a1 != 0
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0], flag = c.r[a1].d[0];
    const std::uint32_t object = c.r[a0].w[0];
    g.cycles(7);
    co_await g.invoke(0x00319020u, 0x0032E66Cu);
    li(c, v0, 0x004CD040u);
    li(c, a0, object + 208u);
    g.write32(object + 144u, 0x004CD040u);
    g.cycles(5);
    co_await g.invoke(0x003164F0u, 0x0032E680u);
    li(c, v1, g.read32(object + 140u));
    li(c, a0, flag == 0u ? 0u : 8u);
    g.write32(object + 304u, 0u);
    g.write32(object + 308u, 0u);
    c.r[v0].d[0] = self;
    c.r[v1].d[0] |= c.r[a0].d[0];
    g.write32(object + 140u, c.r[v1].w[0]);
    g.cycles(13);
    co_return c.r[v0].d[0];
}
// lote 56
Task destroy_15b3a0(Guest &g) {  // repone la tabla en +16, llama su metodo +12 y, si la marca es > 0, libera
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = c.r[a0].w[0];
    const std::int16_t flags = static_cast<std::int16_t>(c.r[a1].w[0]);
    if (self == 0u) {
        c.r[v0].d[0] = self;
        g.cycles(13);
        co_return c.r[v0].d[0];
    }
    li(c, v0, 0x004BAA20u);
    g.write32(object + 16u, 0x004BAA20u);
    li(c, t9, g.read32(object + 16u));
    li(c, t9, g.read32(c.r[t9].w[0] + 12u));
    g.cycles(14);
    co_await g.invoke(c.r[t9].w[0], 0x0015B3D8u);
    c.r[v0].sd[0] = flags;
    g.cycles(4);
    if (flags > 0) {
        c.r[a0].d[0] = self;
        g.cycles(2);
        co_await g.invoke(0x00100400u, 0x0015B3F0u);
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}
Task notify_if_ready_2faa10(Guest &g) {  // error FF0001A4 si 002FE778 lo pide; si no, llama la rutina del aviso 6 si la hay
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = c.r[a0].w[0];
    g.cycles(5);
    co_await g.invoke(0x002FE778u, 0x002FAA24u);
    li(c, a0, 0u);
    li(c, a1, 0xFF0001A4u);
    g.cycles(4);
    if (c.r[v0].d[0] != 0u) {
        g.cycles(2);
        co_await g.invoke(0x002FE558u, 0x002FAA3Cu);
        c.r[v0].d[0] = 0u;
        g.cycles(6);
        co_return c.r[v0].d[0];
    }
    c.r[a0].d[0] = self;
    li(c, a1, 6u);
    g.cycles(3);
    co_await g.invoke(0x0030B5E0u, 0x002FAA54u);
    c.r[a0].d[0] = self;
    g.cycles(2);
    if (c.r[v0].d[0] != 0u) {
        li(c, v1, g.read32(object + 8460u));
        li(c, v0, g.read32(c.r[v1].w[0] + 16u));
        g.cycles(4);
        co_await g.invoke(c.r[v0].w[0], 0x002FAA6Cu);
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}
Task close_slot_2fb170(Guest &g) {  // ficha a1 (116 bytes) desde +4872: si es de tipo 5 y tiene objeto en +20, llama su metodo +12 y lo suelta
    Cpu &c = *g.c;
    const std::uint32_t offset = c.r[a1].w[0] * 116u;
    li(c, v0, offset);
    const std::uint32_t entry = c.r[a0].w[0] + 4872u + offset, inner = entry + 16u;
    li(c, a0, entry);
    li(c, a2, 5u);
    li(c, v1, g.read32(entry));
    g.cycles(14);
    if (c.r[v1].d[0] != c.r[a2].d[0]) {
        g.cycles(4);
        co_return c.r[v0].d[0];
    }
    li(c, v0, g.read32(inner + 4u));
    c.r[a0].d[0] = c.r[v0].d[0];
    g.cycles(3);
    if (c.r[v0].d[0] == 0u) {
        g.cycles(4);
        co_return c.r[v0].d[0];
    }
    li(c, v0, g.read32(c.r[v0].w[0]));
    li(c, v1, g.read32(c.r[v0].w[0] + 12u));
    g.cycles(4);
    co_await g.invoke(c.r[v1].w[0], 0x002FB1C4u);
    g.write32(inner + 4u, 0u);
    g.cycles(5);
    co_return c.r[v0].d[0];
}
Task start_2fe348(Guest &g) {  // instala la tabla en 005229D8, el tamano en 004068DC y arranca (002FE3B0); si falla, deshace
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    li(c, v1, 0x005229D8u);
    li(c, v0, 0x00477C80u);
    g.write32(0x005229D8u, 0x00477C80u);
    li(c, a1, 0x00400000u);
    li(c, a0, 14072u);
    g.write32(0x004068DCu, 14072u);
    g.cycles(13);
    co_await g.invoke(0x002FE798u, 0x002FE37Cu);
    c.r[a0].d[0] = self;
    g.cycles(2);
    co_await g.invoke(0x002FE3B0u, 0x002FE384u);
    g.cycles(2);
    if (c.r[v0].d[0] != 0u) {
        g.cycles(3);
        co_return c.r[v0].d[0];
    }
    g.cycles(2);
    co_await g.invoke(0x002FE7C8u, 0x002FE394u);
    g.cycles(2);
    co_await g.invoke(0x002FE800u, 0x002FE39Cu);
    c.r[v0].d[0] = 0u;
    g.cycles(5);
    co_return c.r[v0].d[0];
}
Task poll_2ffe08(Guest &g) {  // si 002FC428 da 1, corre 002FFB78; devuelve por a1 si termino
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0], out = c.r[a1].d[0];
    const std::uint32_t where = c.r[a1].w[0], block = c.r[a0].w[0] + 8044u;
    li(c, v0, block);
    li(c, a1, g.read32(block + 16u));
    const std::uint32_t inner = g.read32(block + 8u);
    g.cycles(11);
    co_await g.invoke(0x002FC428u, 0x002FFE34u);
    li(c, a1, 0u);
    li(c, v1, 1u);
    c.r[a0].d[0] = self;
    g.cycles(4);
    if (c.r[v0].d[0] == c.r[v1].d[0]) {
        li(c, a1, g.read32(inner + 60u));
        g.cycles(2);
        co_await g.invoke(0x002FFB78u, 0x002FFE4Cu);
        li(c, a1, 1u);
        g.cycles(1);
    }
    if (out != 0u) g.write32(where, c.r[a1].w[0]);
    g.cycles(8);
    co_return c.r[v0].d[0];
}
Task query_30f480(Guest &g) {  // *a2 = 1 si 0030F320 y 0030F5C0(+4, byte a1) aceptan; si no, 0
    Cpu &c = *g.c;
    const std::uint32_t object = c.r[a0].w[0], where = c.r[a2].w[0];
    const std::uint32_t key = c.r[a1].w[0] & 255u;
    g.write32(where, 0u);
    const std::uint32_t inner = g.read32(object + 4u);
    g.cycles(10);
    co_await g.invoke(0x0030F320u, 0x0030F4A8u);
    li(c, a1, key);
    li(c, a0, inner);
    g.cycles(3);
    if (c.r[v0].d[0] != 0u) {
        g.cycles(2);
        co_await g.invoke(0x0030F5C0u, 0x0030F4BCu);
        const bool accepted = c.r[v0].d[0] != 0u;
        c.r[v0].d[0] = 1u;
        g.cycles(2);
        g.write32(where, accepted ? 1u : 0u);
        g.cycles(accepted ? 2 : 1);
    }
    g.cycles(6);
    co_return c.r[v0].d[0];
}
Task query_30fc90(Guest &g) {  // *a1 = *(+4)+180 si 0030F320 acepta y +12 llego a 110; si no, 0
    Cpu &c = *g.c;
    const std::uint32_t object = c.r[a0].w[0], where = c.r[a1].w[0];
    g.write32(where, 0u);
    li(c, v0, g.read32(object + 4u));
    const std::uint32_t block = c.r[v0].w[0] + 176u;
    g.cycles(11);
    co_await g.invoke(0x0030F320u, 0x0030FCBCu);
    g.cycles(2);
    if (c.r[v0].d[0] == 0u) {
        g.cycles(5);
        co_return c.r[v0].d[0];
    }
    li(c, v1, g.read32(object + 12u));
    li(c, v1, c.r[v1].sd[0] < 110 ? 1u : 0u);
    c.r[v0].d[0] = 0u;
    g.cycles(4);
    if (c.r[v1].d[0] == 0u) {
        li(c, v1, g.read32(block + 4u));
        li(c, v0, 1u);
        g.write32(where, c.r[v1].w[0]);
        g.cycles(3);
    }
    g.cycles(6);
    co_return c.r[v0].d[0];
}
Task matches_312e30(Guest &g) {  // si a0 existe y a1 >= 0 y 00312C78 da 2 o mas, devuelve si 00127840(a0+22, "004789A0", 1) != 0
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = c.r[a0].w[0];
    c.r[v0].d[0] = c.r[a1].d[0];
    g.cycles(6);
    if (self == 0u) {
        c.r[v0].d[0] = 0u;
        g.cycles(6);
        co_return c.r[v0].d[0];
    }
    g.cycles(2);
    if (c.r[v0].sd[0] < 0) {
        c.r[v0].d[0] = 0u;
        g.cycles(6);
        co_return c.r[v0].d[0];
    }
    g.cycles(2);
    co_await g.invoke(0x00312C78u, 0x00312E60u);
    li(c, v1, c.r[v0].d[0] < 2u ? 1u : 0u);
    c.r[v0].d[0] = 0u;
    li(c, a0, object + 22u);
    li(c, a1, 0x004789A0u);
    li(c, a2, 1u);
    g.cycles(7);
    if (c.r[v1].d[0] != 0u) {
        g.cycles(4);
        co_return c.r[v0].d[0];
    }
    g.cycles(2);
    co_await g.invoke(0x00127840u, 0x00312E84u);
    c.r[v0].d[0] = c.r[v0].d[0] != 0u ? 1u : 0u;
    g.cycles(5);
    co_return c.r[v0].d[0];
}
Task locked_call_3145a0(Guest &g) {  // 002C1F08 sobre *(a0+4) entre tomar y soltar el semaforo de 00527390
    Cpu &c = *g.c;
    const std::uint32_t object = c.r[a0].w[0];
    const std::uint64_t first = c.r[a1].d[0], second = c.r[a2].d[0];
    li(c, v0, 0x00520000u);
    li(c, a0, g.read32(0x00527390u));
    g.cycles(11);
    co_await g.invoke(0x0010F4A0u, 0x003145CCu);
    li(c, a0, g.read32(object + 4u));
    c.r[a1].d[0] = first;
    c.r[a2].d[0] = second;
    g.cycles(4);
    co_await g.invoke(0x002C1F08u, 0x003145DCu);
    const std::uint64_t result = c.r[v0].d[0];
    li(c, v0, 0x00520000u);
    li(c, a0, g.read32(0x00527390u));
    g.cycles(4);
    co_await g.invoke(0x0010F480u, 0x003145ECu);
    c.r[v0].d[0] = result;
    g.cycles(7);
    co_return c.r[v0].d[0];
}
Task construct_319020(Guest &g) {  // base 002B7680, tabla en +144 y cuatro 1.0f desde +160
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = c.r[a0].w[0];
    g.cycles(5);
    co_await g.invoke(0x002B7680u, 0x00319034u);
    const std::uint32_t one = 0x3F800000u;
    li(c, v1, one);
    g.write32(object + 176u, 0u);
    g.write32(object + 144u, 0x004CBFA0u);
    g.write32(object + 160u, one);
    c.r[v0].d[0] = self;
    g.write32(object + 164u, one);
    g.write32(object + 168u, one);
    g.write32(object + 172u, one);
    g.write32(object + 180u, 0u);
    g.write32(object + 184u, 0u);
    g.write32(object + 188u, one);
    g.write32(object + 204u, one);
    g.write32(object + 192u, 0u);
    g.write32(object + 196u, 0u);
    g.write32(object + 200u, 0u);
    g.cycles(21);
    co_return c.r[v0].d[0];
}
// lote 58
Task call_0013d7f0_0013d460(Guest &g) {
    Cpu &c = *g.c;
    li(c, a3, g.read32(c.r[a1].w[0] + 0u));
    g.cycles(4);
    co_await g.invoke(0x0013D460u, 0x0013D800u);
    g.cycles(3);
    co_return c.r[v0].d[0];
}
Task call_0014cc40_0014d3d0(Guest &g) {
    Cpu &c = *g.c;
    g.write32(c.r[a0].w[0] + 4u, c.r[a1].w[0]);
    g.cycles(4);
    co_await g.invoke(0x0014D3D0u, 0x0014CC50u);
    g.cycles(3);
    co_return c.r[v0].d[0];
}
Task call_0014cfd0_0014cd50(Guest &g) {
    Cpu &c = *g.c;
    g.cycles(4);
    co_await g.invoke(0x0014CD50u, 0x0014CFE0u);
    g.cycles(3);
    co_return c.r[v0].d[0];
}
Task call_00153e20_00136940(Guest &g) {
    Cpu &c = *g.c;
    g.cycles(4);
    co_await g.invoke(0x00136940u, 0x00153E30u);
    g.cycles(3);
    co_return c.r[v0].d[0];
}
Task call_0015b0c0_0015b0e0(Guest &g) {
    Cpu &c = *g.c;
    g.cycles(4);
    co_await g.invoke(0x0015B0E0u, 0x0015B0D0u);
    g.cycles(3);
    co_return c.r[v0].d[0];
}
Task call_001d8d10_00321aa0(Guest &g) {
    Cpu &c = *g.c;
    li(c, a0, g.read32(c.r[a0].w[0] + 0u));
    g.cycles(4);
    co_await g.invoke(0x00321AA0u, 0x001D8D20u);
    g.cycles(3);
    co_return c.r[v0].d[0];
}
Task call_00220b20_0014f8b0(Guest &g) {
    Cpu &c = *g.c;
    g.write32(c.r[a0].w[0] + 880u, 0u);
    g.cycles(4);
    co_await g.invoke(0x0014F8B0u, 0x00220B30u);
    g.cycles(3);
    co_return c.r[v0].d[0];
}
Task call_0032e6f0_00319350(Guest &g) {
    Cpu &c = *g.c;
    li(c, a0, g.read32(c.r[a0].w[0] + 672u));
    g.cycles(4);
    co_await g.invoke(0x00319350u, 0x0032E700u);
    g.cycles(3);
    co_return c.r[v0].d[0];
}
Task call_0032e710_003193a0(Guest &g) {
    Cpu &c = *g.c;
    li(c, a0, g.read32(c.r[a0].w[0] + 672u));
    g.cycles(4);
    co_await g.invoke(0x003193A0u, 0x0032E720u);
    g.cycles(3);
    co_return c.r[v0].d[0];
}
Task call_0014e190_001363c0(Guest &g) {
    Cpu &c = *g.c;
    g.cycles(4);
    co_await g.invoke(0x001363C0u, 0x0014E1A0u);
    li(c, v0, g.read32(c.r[v0].w[0] + 8u));
    g.cycles(4);
    co_return c.r[v0].d[0];
}
Task call_001d8d30_00321c40(Guest &g) {
    Cpu &c = *g.c;
    li(c, a0, g.read32(c.r[a0].w[0] + 0u));
    li(c, a2, g.read32(c.r[a0].w[0] + 16u));
    g.cycles(5);
    co_await g.invoke(0x00321C40u, 0x001D8D44u);
    g.cycles(3);
    co_return c.r[v0].d[0];
}
Task call_002f8af8_002ca0a0(Guest &g) {
    Cpu &c = *g.c;
    g.cycles(4);
    co_await g.invoke(0x002CA0A0u, 0x002F8B08u);
    c.r[v0].d[0] = 0u;
    g.cycles(4);
    co_return c.r[v0].d[0];
}
Task call_002f9c40_002fb810(Guest &g) {
    Cpu &c = *g.c;
    c.r[a2].d[0] = c.r[a1].d[0];
    li(c, a1, g.read32(c.r[a0].w[0] + 8196u));
    g.cycles(5);
    co_await g.invoke(0x002FB810u, 0x002F9C54u);
    g.cycles(3);
    co_return c.r[v0].d[0];
}
Task call_002fa4b0_002cbb90(Guest &g) {
    Cpu &c = *g.c;
    g.cycles(4);
    co_await g.invoke(0x002CBB90u, 0x002FA4C0u);
    c.r[v0].d[0] = 0u;
    g.cycles(4);
    co_return c.r[v0].d[0];
}
Task call_002fa4e8_002fa620(Guest &g) {
    Cpu &c = *g.c;
    c.r[a1].d[0] = 0u;
    g.cycles(4);
    co_await g.invoke(0x002FA620u, 0x002FA4F8u);
    c.r[v0].d[0] = 0u;
    g.cycles(4);
    co_return c.r[v0].d[0];
}
Task call_002fc6e8_0030b5e0(Guest &g) {
    Cpu &c = *g.c;
    li(c, a1, 49u);
    g.cycles(4);
    co_await g.invoke(0x0030B5E0u, 0x002FC6F8u);
    c.r[v0].d[0] = c.r[v0].d[0] != 0u ? 1u : 0u;
    g.cycles(4);
    co_return c.r[v0].d[0];
}
Task call_002fea90_002eb190(Guest &g) {
    Cpu &c = *g.c;
    g.cycles(4);
    co_await g.invoke(0x002EB190u, 0x002FEAA0u);
    c.r[v0].d[0] = 0u;
    g.cycles(4);
    co_return c.r[v0].d[0];
}
Task call_002fed00_002fb810(Guest &g) {
    Cpu &c = *g.c;
    c.r[a2].d[0] = c.r[a1].d[0];
    li(c, a1, g.read32(c.r[a0].w[0] + 8060u));
    g.cycles(5);
    co_await g.invoke(0x002FB810u, 0x002FED14u);
    g.cycles(3);
    co_return c.r[v0].d[0];
}
Task call_003010b0_002ee9c0(Guest &g) {
    Cpu &c = *g.c;
    g.cycles(4);
    co_await g.invoke(0x002EE9C0u, 0x003010C0u);
    c.r[v0].d[0] = 0u;
    g.cycles(4);
    co_return c.r[v0].d[0];
}
Task call_00304f38_002fb810(Guest &g) {
    Cpu &c = *g.c;
    c.r[a2].d[0] = c.r[a1].d[0];
    li(c, a1, g.read32(c.r[a0].w[0] + 8128u));
    g.cycles(5);
    co_await g.invoke(0x002FB810u, 0x00304F4Cu);
    g.cycles(3);
    co_return c.r[v0].d[0];
}
Task call_00309ec8_002fc428(Guest &g) {
    Cpu &c = *g.c;
    li(c, a1, g.read32(c.r[a0].w[0] + 7996u));
    g.cycles(4);
    co_await g.invoke(0x002FC428u, 0x00309ED8u);
    c.r[v0].d[0] = c.r[v0].d[0] != 0u ? 1u : 0u;
    g.cycles(4);
    co_return c.r[v0].d[0];
}
Task call_0030aae0_0030dd88(Guest &g) {
    Cpu &c = *g.c;
    li(c, a1, 1u);
    g.cycles(4);
    co_await g.invoke(0x0030DD88u, 0x0030AAF0u);
    c.r[v0].d[0] = c.r[v0].d[0] != 0u ? 1u : 0u;
    g.cycles(4);
    co_return c.r[v0].d[0];
}
Task call_0030c4e0_0030c5f8(Guest &g) {
    Cpu &c = *g.c;
    g.cycles(4);
    co_await g.invoke(0x0030C5F8u, 0x0030C4F0u);
    c.r[v0].d[0] = 0u;
    g.cycles(4);
    co_return c.r[v0].d[0];
}
Task call_00313b00_002cdf98(Guest &g) {
    Cpu &c = *g.c;
    li(c, a0, g.read32(c.r[a0].w[0] + 0u));
    g.cycles(4);
    co_await g.invoke(0x002CDF98u, 0x00313B10u);
    c.r[v0].d[0] = c.r[v0].d[0] != 0u ? 1u : 0u;
    g.cycles(4);
    co_return c.r[v0].d[0];
}
Task call_00314bf0_002c4cc8(Guest &g) {
    Cpu &c = *g.c;
    g.cycles(4);
    co_await g.invoke(0x002C4CC8u, 0x00314C00u);
    c.r[v0].d[0] = 0u;
    g.cycles(4);
    co_return c.r[v0].d[0];
}
Task call_002f8b18_002c9f70(Guest &g) {
    Cpu &c = *g.c;
    g.cycles(4);
    co_await g.invoke(0x002C9F70u, 0x002F8B28u);
    c.r[v0].d[0] = c.r[v0].d[0] ^ 4u;
    c.r[v0].d[0] = c.r[v0].d[0] < 1u ? 1u : 0u;
    g.cycles(5);
    co_return c.r[v0].d[0];
}
Task call_002f9e10_002cc2a8(Guest &g) {
    Cpu &c = *g.c;
    g.cycles(4);
    co_await g.invoke(0x002CC2A8u, 0x002F9E20u);
    c.r[v0].d[0] = c.r[v0].d[0] < 2u ? 1u : 0u;
    c.r[v0].d[0] = c.r[v0].d[0] < 1u ? 1u : 0u;
    g.cycles(5);
    co_return c.r[v0].d[0];
}
Task call_002fa508_002cc1b8(Guest &g) {
    Cpu &c = *g.c;
    li(c, v0, g.read32(c.r[a0].w[0] + 8188u));
    li(c, a0, g.read32(c.r[v0].w[0] + 0u));
    g.cycles(5);
    co_await g.invoke(0x002CC1B8u, 0x002FA51Cu);
    c.r[v0].d[0] = 0u;
    g.cycles(4);
    co_return c.r[v0].d[0];
}
Task call_002fd938_002fd960(Guest &g) {
    Cpu &c = *g.c;
    g.cycles(4);
    co_await g.invoke(0x002FD960u, 0x002FD948u);
    c.r[v0].d[0] = c.r[v0].d[0] ^ 447u;
    c.r[v0].d[0] = c.r[v0].d[0] < 1u ? 1u : 0u;
    g.cycles(5);
    co_return c.r[v0].d[0];
}
Task call_002fe850_002fc3c8(Guest &g) {
    Cpu &c = *g.c;
    li(c, a2, 1u);
    li(c, a1, g.read32(c.r[a0].w[0] + 7996u));
    g.cycles(5);
    co_await g.invoke(0x002FC3C8u, 0x002FE864u);
    c.r[v0].d[0] = 0u;
    g.cycles(4);
    co_return c.r[v0].d[0];
}
Task call_00307518_00306bb0(Guest &g) {
    Cpu &c = *g.c;
    li(c, a0, g.read32(c.r[a2].w[0] + 8120u));
    li(c, a0, c.r[a0].w[0] + 4376u);
    g.cycles(5);
    co_await g.invoke(0x00306BB0u, 0x0030752Cu);
    li(c, v0, 1u);
    g.cycles(4);
    co_return c.r[v0].d[0];
}
Task call_00307540_00306cb0(Guest &g) {
    Cpu &c = *g.c;
    li(c, a0, g.read32(c.r[a2].w[0] + 8120u));
    li(c, a0, c.r[a0].w[0] + 4376u);
    g.cycles(5);
    co_await g.invoke(0x00306CB0u, 0x00307554u);
    li(c, v0, 1u);
    g.cycles(4);
    co_return c.r[v0].d[0];
}
Task call_002f9a30_002cc2a8(Guest &g) {
    Cpu &c = *g.c;
    li(c, v0, g.read32(c.r[a0].w[0] + 8188u));
    li(c, a0, g.read32(c.r[v0].w[0] + 0u));
    g.cycles(5);
    co_await g.invoke(0x002CC2A8u, 0x002F9A44u);
    c.r[v0].d[0] = c.r[v0].d[0] ^ 3u;
    c.r[v0].d[0] = c.r[v0].d[0] < 1u ? 1u : 0u;
    g.cycles(5);
    co_return c.r[v0].d[0];
}
Task call_0030ec18_0030ec48(Guest &g) {
    Cpu &c = *g.c;
    c.r[v0].d[0] = c.r[a0].d[0];
    li(c, a1, c.r[v0].w[0] + 13808u);
    li(c, v0, c.r[v0].w[0] + 8520u);
    g.write32(c.r[v0].w[0] + 8u, c.r[a1].w[0]);
    li(c, a2, g.read32(c.r[v0].w[0] + 16u));
    g.cycles(8);
    co_await g.invoke(0x0030EC48u, 0x0030EC38u);
    c.r[v0].d[0] = 0u;
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// lote l100.

// Gemelas: si FUN_0013EE30 del objeto [[a0+k0]+256] devuelve 1, llama a FUN_00319DC0 sobre el objeto a1 (0 = [get_game_001363C0+12]) con
// la clave [a0+k1] (0 si a0 es nulo), FUN_002B74D0 con la clave y FUN_001505F0 con ese objeto, y avanza el hijo [[a0+k3]+k4] como
// advance_child_12.
struct ObjectOffsets {
    std::uint32_t k0, k1, k2, k3, k4;
};
Task apply_element(Guest &g, std::uint32_t base, ObjectOffsets o) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t objeto = c.r[a0].w[0];
    li(c, v0, g.read32(objeto + o.k0));
    li(c, a0, g.read32(c.r[v0].w[0] + 256u));
    g.cycles(9);
    std::uint64_t elemento = c.r[a1].d[0];
    co_await g.invoke(0x0013EE30u, base + 0x24u);
    li(c, v1, 1u);
    g.cycles(3);
    if (c.r[v0].d[0] == c.r[v1].d[0]) {
        g.cycles(2);
        if (elemento == 0) {
            g.cycles(2);
            co_await g.invoke(0x001363C0u, base + 0xB0u);
            g.cycles(2);
            elemento = word(g.read32(c.r[v0].w[0] + 12u));
            co_await g.loop(base + 0x38u);  // salto hacia atras del original
        }
        g.cycles(2);
        const bool nulo = self == 0;
        c.r[a1].d[0] = self;
        if (!nulo) {
            li(c, a1, g.read32(objeto + o.k1));
            g.cycles(1);
        }
        g.cycles(2);
        c.r[a0].d[0] = elemento;
        co_await g.invoke(0x00319DC0u, base + 0x4Cu);
        g.cycles(2);
        c.r[a1].d[0] = self;
        if (!nulo) {
            li(c, a1, g.read32(objeto + o.k1));
            g.cycles(1);
        }
        li(c, a0, 0x00520000u);
        g.cycles(3);
        li(c, a0, c.r[a0].w[0] + 30064u);
        co_await g.invoke(0x002B74D0u, base + 0x64u);
        li(c, a0, g.read32(objeto + o.k2));
        g.cycles(3);
        c.r[a1].d[0] = elemento;
        co_await g.invoke(0x001505F0u, base + 0x70u);
        li(c, v0, g.read32(objeto + o.k3));
        const std::uint64_t hijo = word(g.read32(c.r[v0].w[0] + o.k4));
        g.cycles(4);
        c.r[a0].d[0] = hijo;
        co_await g.invoke(0x0013EE30u, base + 0x80u);
        li(c, v1, 1u);
        g.cycles(3);
        if (c.r[v0].d[0] == c.r[v1].d[0]) {
            li(c, v0, 2u);
            g.cycles(3);
            g.write32(hijo, c.r[v0].w[0]);
            co_await g.invoke(0x001363C0u, base + 0x98u);
            li(c, v1, g.read32(c.r[v0].w[0] + 36u));
            g.write32(hijo + 12u, c.r[v1].w[0]);
            g.cycles(4);
            g.cycles(4);
            co_return c.r[v0].d[0];
        }
    }
    g.cycles(1);
    g.cycles(4);
    co_return c.r[v0].d[0];
}
Task FUN_0015A530(Guest &g) { return apply_element(g, 0x0015A530u, {0u, 4u, 0u, 8u, 12u}); }  // FUN_0015A530
Task FUN_00188730(Guest &g) { return apply_element(g, 0x00188730u, {4u, 8u, 4u, 0u, 76u}); }  // FUN_00188730

// FUN_0031F630: como play_on_member con el recurso de +228, a0 = 0 al pedirlo, y despues FUN_00105AB8 y FUN_001059F0 (sin el bit 0x300).
Task FUN_0031F630(Guest &g) {
    Cpu &c = *g.c;
    std::uint64_t indice = c.r[a2].d[0];
    const std::uint32_t self = c.r[a0].w[0];
    const std::uint64_t dato = c.r[a1].d[0];
    g.cycles(10);
    li(c, a0, c.r[gp].w[0] - 28664u);
    co_await g.invoke(0x0031F2B0u, 0x0031F658u);
    li(c, v0, g.read32(self + 228u));
    li(c, v0, g.read32(c.r[v0].w[0] + 16u));
    g.cycles(4);
    const bool vacio = c.r[v0].d[0] == 0;
    li(c, a1, 0x00320000u);
    if (vacio) {
        c.r[a0].d[0] = 0;
        li(c, a1, c.r[a1].w[0] - 2064u);
        g.cycles(4);
        li(c, a2, 0u - 1u);
        co_await g.invoke(0x0010F140u, 0x0031F6A8u);
        g.write32(self + 224u, c.r[v0].w[0]);
        g.cycles(3);
        c.r[a0].d[0] = 0;
        co_await g.invoke(0x0010FFA8u, 0x0031F6B4u);
        g.cycles(2);
        co_await g.invoke(0x00105AB8u, 0x0031F6BCu);
        c.r[v1].d[0] = static_cast<std::uint64_t>(static_cast<std::int64_t>(c.r[v0].d[0] << 32) >> 32);
        li(c, v0, 0u - 769u);
        c.r[v0].d[0] = c.r[v1].d[0] & c.r[v0].d[0];
        c.r[a0].d[0] = c.r[v0].d[0] << 32;
        g.cycles(7);
        c.r[a0].d[0] = static_cast<std::uint64_t>(c.r[a0].sd[0] >> 32);
        co_await g.invoke(0x001059F0u, 0x0031F6D8u);
        g.cycles(2);
        co_await g.loop(0x0031F668u);  // salto hacia atras del original
    }
    g.cycles(2);
    if (static_cast<std::int64_t>(indice) < 0) {
        li(c, v0, g.read32(self + 228u));
        indice = word(g.read32(c.r[v0].w[0] + 16u));
        g.cycles(2);
    }
    li(c, a0, g.read32(self + 228u));
    c.r[a1].d[0] = dato;
    g.cycles(4);
    c.r[a2].d[0] = indice;
    co_await g.invoke(0x00321C40u, 0x0031F688u);
    g.cycles(2);
    li(c, a0, c.r[gp].w[0] - 28664u);
    co_await g.invoke(0x0031F260u, 0x0031F690u);
    g.cycles(2);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_00320E20: recorre la lista de [a0+4]: cada nodo cuyo metodo 12 (de [nodo+8]) devuelve algo distinto de 0 se saca (FUN_00322440) y se
// destruye con su metodo 8. El cerrojo FUN_0031F2B0/FUN_0031F260 se suelta mientras corre el metodo.
Task FUN_00320E20(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = c.r[a0].w[0];
    li(c, a0, c.r[gp].w[0] - 28664u);
    g.cycles(9);
    co_await g.invoke(0x0031F2B0u, 0x00320E44u);
    std::uint64_t nodo = word(g.read32(self + 4u));
    g.cycles(3);
    if (nodo != 0) {
        for (bool again = true; again;) {
            g.cycles(2);
            li(c, a0, c.r[gp].w[0] - 28664u);
            co_await g.invoke(0x0031F260u, 0x00320E58u);
            li(c, a0, g.read32(static_cast<std::uint32_t>(nodo) + 8u));
            const std::uint32_t metodo = g.read32(g.read32(c.r[a0].w[0]) + 12u);
            g.cycles(5);
            co_await g.invoke(metodo, 0x00320E6Cu);
            const std::uint64_t borrar = c.r[v0].d[0] & 255ull;
            g.cycles(3);
            li(c, a0, c.r[gp].w[0] - 28664u);
            co_await g.invoke(0x0031F2B0u, 0x00320E78u);
            g.cycles(2);
            const std::uint64_t siguiente = word(g.read32(static_cast<std::uint32_t>(nodo) + 4u));
            if (borrar != 0) {
                li(c, a0, g.read32(self + 4u));
                g.cycles(3);
                c.r[a1].d[0] = nodo;
                co_await g.invoke(0x00322440u, 0x00320EA4u);
                g.cycles(2);
                const bool sin_nodo = nodo == 0;
                g.write32(self + 4u, c.r[v0].w[0]);
                if (sin_nodo) {
                    co_await g.loop(0x00320E80u);
                } else {
                    const std::uint32_t tabla = g.read32(static_cast<std::uint32_t>(nodo));
                    c.r[a0].d[0] = nodo;
                    const std::uint32_t destruir = g.read32(tabla + 8u);
                    g.cycles(5);
                    li(c, a1, 1u);
                    co_await g.invoke(destruir, 0x00320EC0u);
                    g.cycles(2);
                    co_await g.loop(0x00320E80u);
                }
            }
            g.cycles(2);
            again = siguiente != 0;
            nodo = siguiente;
            if (again) co_await g.loop(0x00320E50u);  // salto hacia atras del original
        }
    }
    g.cycles(2);
    li(c, a0, c.r[gp].w[0] - 28664u);
    co_await g.invoke(0x0031F260u, 0x00320E90u);
    g.cycles(2);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// construct_0032B2D0: constructor sobre FUN_0032CED0: dos tablas, FUN_00319AB0 con el doble de a1 & 0xFFFF, FUN_00319870 con a1 & 0xFFFF,
// etiqueta y metodos 32 y 28. Devuelve a0.
Task construct_0032B2D0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    g.cycles(7);
    const std::uint64_t dato = c.r[a1].d[0];
    co_await g.invoke(0x0032CED0u, 0x0032B2ECu);
    set_vtables(c, g, self, 13312u, 13272u);
    c.r[v0].d[0] = dato & 65535ull;
    g.write32(self + 64u, c.r[v1].w[0]);
    part_call(c, self, word(c.r[v0].w[0] << 1), 2u);
    g.cycles(13);
    co_await g.invoke(0x00319AB0u, 0x0032B320u);
    part_call(c, self, dato & 65535ull, 1u);
    c.r[t0].d[0] = c.r[a3].d[0];
    g.cycles(6);
    co_await g.invoke(0x00319870u, 0x0032B338u);
    li(c, v0, 0x20060000u);
    c.r[a1].d[0] = 32768ull;
    c.r[v1].d[0] = c.r[v0].d[0] | 16384ull;
    li(c, v0, 65u);
    st64(static_cast<std::uint32_t>(self) + 56u, c.r[v0].d[0]);
    c.r[v0].d[0] = c.r[v1].d[0] << 32;
    c.r[v0].d[0] = c.r[a1].d[0] | c.r[v0].d[0];
    st64(static_cast<std::uint32_t>(self) + 48u, c.r[v0].d[0]);
    const std::uint32_t metodo_32 = g.read32(g.read32(self) + 32u);
    g.cycles(12);
    c.r[a0].d[0] = self;
    co_await g.invoke(metodo_32, 0x0032B368u);
    const std::uint32_t tabla = g.read32(self);
    c.r[a1].d[0] = dato;
    const std::uint32_t metodo_28 = g.read32(tabla + 28u);
    g.cycles(5);
    c.r[a0].d[0] = self;
    co_await g.invoke(metodo_28, 0x0032B37Cu);
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// construct_0032DD00: como construct_0032B2D0, con las partes FUN_00319AB0 y FUN_003199F0 (ambas con el doble) y otra etiqueta.
Task construct_0032DD00(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    g.cycles(8);
    const std::uint64_t dato = c.r[a1].d[0];
    co_await g.invoke(0x0032CED0u, 0x0032DD20u);
    set_vtables(c, g, self, 12480u, 12440u);
    c.r[v0].d[0] = dato & 65535ull;
    g.write32(self + 64u, c.r[v1].w[0]);
    const std::uint64_t doble = word(c.r[v0].w[0] << 1);
    part_call(c, self, doble, 2u);
    g.cycles(14);
    co_await g.invoke(0x00319AB0u, 0x0032DD58u);
    part_call(c, self, doble, 2u);
    g.cycles(6);
    co_await g.invoke(0x003199F0u, 0x0032DD70u);
    li(c, v0, 0x300E0000u);
    c.r[a1].d[0] = 32768ull;
    c.r[v1].d[0] = c.r[v0].d[0] | 16384ull;
    li(c, v0, 1042u);
    st64(static_cast<std::uint32_t>(self) + 56u, c.r[v0].d[0]);
    c.r[v0].d[0] = c.r[v1].d[0] << 32;
    c.r[v0].d[0] = c.r[a1].d[0] | c.r[v0].d[0];
    st64(static_cast<std::uint32_t>(self) + 48u, c.r[v0].d[0]);
    const std::uint32_t metodo_32 = g.read32(g.read32(self) + 32u);
    g.cycles(12);
    c.r[a0].d[0] = self;
    co_await g.invoke(metodo_32, 0x0032DDA0u);
    const std::uint32_t tabla = g.read32(self);
    c.r[a1].d[0] = dato;
    const std::uint32_t metodo_28 = g.read32(tabla + 28u);
    g.cycles(5);
    c.r[a0].d[0] = self;
    co_await g.invoke(metodo_28, 0x0032DDB4u);
    c.r[v0].d[0] = self;
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// lote l101.

// FUN_0014B560: inicia el objeto: FUN_0031D830 con un cuarteto (1, 1, 0, 1) en la pila, los campos en 0, la forma de +48 (FUN_00327AB0,
// FUN_00327AA0) y la de +192 (FUN_0015F040, FUN_0015F030, FUN_0015F020 y FUN_0015F010, todas con 1.0).
Task FUN_0014B560(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = c.r[a0].w[0];
    li(c, v0, 0x3F800000u);
    li(c, a1, c.r[sp].w[0] + 32u);
    g.write32(c.r[sp].w[0] + 32u, c.r[v0].w[0]);
    li(c, a0, self + 208u);
    g.write32(c.r[sp].w[0] + 36u, c.r[v0].w[0]);
    g.write32(c.r[sp].w[0] + 44u, c.r[v0].w[0]);
    g.cycles(12);
    g.write32(c.r[sp].w[0] + 40u, 0u);
    co_await g.invoke(0x0031D830u, 0x0014B590u);
    g.write32(self + 416u, 0u);
    li(c, a2, 1u);
    li(c, v0, 64u);
    g.write8(self + 24u, 0u);
    g.write32(self + 152u, c.r[v0].w[0]);
    li(c, a0, self + 48u);
    g.write32(self + 156u, 0u);
    c.r[a1].d[0] = 0;
    c.r[a3].d[0] = 0;
    c.r[t0].d[0] = c.r[a2].d[0];
    c.r[t1].d[0] = 0;
    g.cycles(13);
    g.write8(self + 148u, 0u);
    co_await g.invoke(0x00327AB0u, 0x0014B5C4u);
    li(c, a0, self + 48u);
    g.cycles(3);
    c.r[a1].d[0] = 0;
    co_await g.invoke(0x00327AA0u, 0x0014B5D0u);
    g.write32(self + 184u, 0u);
    li(c, v0, 0x3F800000u);
    g.write32(self + 180u, 0u);
    c.f[12] = c.r[v0].w[0];
    g.write32(self + 176u, 0u);
    li(c, a0, self + 192u);
    g.cycles(8);
    g.write32(self + 172u, 0u);
    co_await g.invoke(0x0015F040u, 0x0014B5F0u);
    const std::uint32_t destinos[3] = {0x0015F030u, 0x0015F020u, 0x0015F010u};
    const std::uint32_t retornos[3] = {0x0014B600u, 0x0014B610u, 0x0014B620u};
    for (int i = 0; i < 3; ++i) {
        li(c, v0, 0x3F800000u);
        c.f[12] = c.r[v0].w[0];
        g.cycles(4);
        li(c, a0, self + 192u);
        co_await g.invoke(destinos[i], retornos[i]);
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_00153AC0: constructor: si a1 (16 bits) no es 0 prepara +408 con FUN_0013EF40; luego sprite_construct_0014C240, tablas y campos en 0 y +356 = 1.
// Devuelve a0.
Task FUN_00153AC0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t forma = c.r[a1].d[0];
    c.r[v0].d[0] = forma << 48;
    c.r[v0].d[0] = static_cast<std::uint64_t>(c.r[v0].sd[0] >> 48);
    g.cycles(9);
    const bool preparar = c.r[v0].d[0] != 0;
    const std::uint64_t self64 = c.r[a0].d[0];
    const std::uint32_t self = c.r[a0].w[0];
    if (preparar) {
        li(c, a0, self + 408u);
        g.cycles(3);
        g.write32(self + 12u, c.r[a0].w[0]);
        co_await g.invoke(0x0013EF40u, 0x00153B70u);
        g.cycles(2);
        c.r[a0].d[0] = self64;
        co_await g.loop(0x00153AE8u);  // salto hacia atras del original
    } else {
        c.r[a0].d[0] = self64;
        g.cycles(1);
    }
    g.cycles(2);
    c.r[a1].d[0] = 0;
    co_await g.invoke(0x0014C240u, 0x00153AF0u);
    li(c, v0, 0x004C0000u);
    li(c, t0, 0x004C0000u);
    li(c, v0, c.r[v0].w[0] - 23216u);
    li(c, a2, 0x004C0000u);
    g.write32(self + 8u, c.r[v0].w[0]);
    li(c, a1, 0x004C0000u);
    li(c, a3, g.read32(self + 12u));
    li(c, t0, c.r[t0].w[0] - 23088u);
    li(c, a2, c.r[a2].w[0] - 23168u);
    li(c, a1, c.r[a1].w[0] - 23148u);
    li(c, a0, self + 408u);
    li(c, v1, 1u);
    c.r[v0].d[0] = self64;
    g.write32(c.r[a3].w[0] + 16u, c.r[t0].w[0]);
    g.write32(self + 216u, c.r[a2].w[0]);
    g.write32(self + 220u, c.r[a1].w[0]);
    li(c, a1, g.read32(self + 12u));
    li(c, a0, c.r[a0].w[0] - c.r[a1].w[0]);
    g.write32(c.r[a1].w[0] + 20u, c.r[a0].w[0]);
    g.write8(self + 356u, c.r[v1].w[0]);
    for (std::uint32_t campo = 360u; campo <= 384u; campo += 4u) g.write32(self + campo, 0u);
    g.cycles(29);
    g.write32(self + 388u, 0u);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// destruct_003187A0: destructor: tabla en +12, destruye con su metodo 8 los miembros +0, +4 y +8 y, si a1 (16 bits) es positivo, libera el objeto
// (FUN_00100400). Devuelve a0.
Task destruct_003187A0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self64 = c.r[a0].d[0];
    const std::uint32_t self = c.r[a0].w[0];
    g.cycles(7);
    const bool nulo = self64 == 0;
    const std::uint64_t modo = c.r[a1].d[0];
    if (!nulo) {
        li(c, a0, g.read32(self));
        li(c, v0, 0x004D0000u);
        li(c, v0, c.r[v0].w[0] - 16520u);
        g.cycles(5);
        const bool sin_primero = c.r[a0].d[0] == 0;
        g.write32(self + 12u, c.r[v0].w[0]);
        if (!sin_primero) {
            g.cycles(2);
            if (c.r[a0].d[0] != 0) {
                const std::uint32_t metodo = g.read32(g.read32(c.r[a0].w[0] + 16u) + 8u);
                g.cycles(4);
                li(c, a1, 1u);
                co_await g.invoke(metodo, 0x003187E8u);
            }
            g.write32(self, 0u);
            g.cycles(1);
        }
        li(c, a0, g.read32(self + 4u));
        g.cycles(3);
        if (c.r[a0].d[0] != 0) {
            g.cycles(2);
            if (c.r[a0].d[0] != 0) {
                const std::uint32_t metodo = g.read32(g.read32(c.r[a0].w[0] + 16u) + 8u);
                g.cycles(4);
                li(c, a1, 1u);
                co_await g.invoke(metodo, 0x00318810u);
            }
            g.write32(self + 4u, 0u);
            g.cycles(1);
        }
        li(c, a0, g.read32(self + 8u));
        g.cycles(3);
        const bool sin_tercero = c.r[a0].d[0] == 0;
        c.r[v0].d[0] = modo << 48;
        if (!sin_tercero) {
            g.cycles(2);
            if (c.r[a0].d[0] != 0) {
                const std::uint32_t metodo = g.read32(g.read32(c.r[a0].w[0] + 16u) + 8u);
                g.cycles(4);
                li(c, a1, 1u);
                co_await g.invoke(metodo, 0x00318838u);
            }
            g.write32(self + 8u, 0u);
            c.r[v0].d[0] = modo << 48;
            g.cycles(2);
        }
        c.r[v0].d[0] = static_cast<std::uint64_t>(c.r[v0].sd[0] >> 48);
        g.cycles(3);
        const bool conservar = c.r[v0].sd[0] <= 0;
        c.r[v0].d[0] = self64;
        if (conservar) {
            g.cycles(5);
            co_return c.r[v0].d[0];
        }
        g.cycles(2);
        c.r[a0].d[0] = self64;
        co_await g.invoke(0x00100400u, 0x00318854u);
    }
    c.r[v0].d[0] = self64;
    g.cycles(1);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_00322130: construye la base (FUN_00321140), guarda a1 y a2 en +4 y +8, y si FUN_00320EF0 no encuentra el objeto en la lista 0x005277E8
// crea un nodo de 20 bytes para el (FUN_00100590, FUN_00322DF0) y lo inserta (FUN_00320F80). Devuelve a0.
Task FUN_00322130(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t base = c.r[a0].w[0];
    const std::uint64_t primero = c.r[a1].d[0];
    g.cycles(9);
    const std::uint64_t segundo = c.r[a2].d[0];
    co_await g.invoke(0x00321140u, 0x00322154u);
    li(c, v0, 0x004D0000u);
    li(c, a0, 0x00520000u);
    li(c, v0, c.r[v0].w[0] - 14720u);
    li(c, a0, c.r[a0].w[0] + 30696u);
    g.write32(base, c.r[v0].w[0]);
    c.r[a1].d[0] = self;
    g.write32(base + 4u, static_cast<std::uint32_t>(primero));
    g.cycles(9);
    g.write32(base + 8u, static_cast<std::uint32_t>(segundo));
    co_await g.invoke(0x00320EF0u, 0x00322178u);
    g.cycles(2);
    const bool sin = c.r[v0].d[0] == 0;
    std::uint64_t lista = word(0x00520000u);
    if (!sin) {
        g.cycles(2);
        c.r[v0].d[0] = self;
        g.cycles(6);
        co_return c.r[v0].d[0];
    }
    li(c, a0, 20u);
    g.cycles(3);
    lista = word(static_cast<std::uint32_t>(lista) + 30696u);
    co_await g.invoke(0x00100590u, 0x00322194u);
    g.cycles(2);
    const bool sin_memoria = c.r[v0].d[0] == 0;
    const std::uint64_t nodo = c.r[v0].d[0];
    if (!sin_memoria) {
        const std::uint32_t destino = static_cast<std::uint32_t>(nodo);
        g.cycles(2);
        c.r[a0].d[0] = nodo;
        co_await g.invoke(0x00322DF0u, 0x003221A4u);
        li(c, v0, 0x004C0000u);
        li(c, a0, 0x004D0000u);
        li(c, v0, c.r[v0].w[0] - 10416u);
        li(c, a0, c.r[a0].w[0] - 14928u);
        g.write32(destino, c.r[v0].w[0]);
        li(c, v1, 128u);
        g.write32(destino + 4u, 0u);
        li(c, v0, 1u);
        g.write32(destino, c.r[a0].w[0]);
        g.write32(destino + 8u, base);
        g.write32(destino + 12u, c.r[v1].w[0]);
        g.write8(destino + 16u, c.r[v0].w[0]);
        g.cycles(12);
    }
    c.r[a0].d[0] = lista;
    g.cycles(3);
    c.r[a1].d[0] = nodo;
    co_await g.invoke(0x00320F80u, 0x003221E0u);
    g.cycles(2);
    co_await g.loop(0x00322180u);
    g.cycles(2);
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// lote l102.

// FUN_0014CC60: copia +36/+38 de a1 a +52/+54; si a3 no es 0 y a1 tiene datos (+30) apunta +4 y llama a FUN_0014D3D0; si a2 no es 0 apunta
// +0 a la tabla de a1 (+28) y llama a FUN_0014D1D0.
Task FUN_0014CC60(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t destino = c.r[a0].w[0];
    const std::uint64_t dato64 = c.r[a1].d[0];
    const std::uint32_t dato = c.r[a1].w[0];
    c.r[v1].d[0] = g.read16(dato + 36u);
    const std::uint64_t tercero = c.r[a2].d[0];
    g.write16(destino + 52u, c.r[v1].w[0]);
    c.r[v1].d[0] = g.read16(dato + 38u);
    g.cycles(13);
    const bool sin = c.r[a3].d[0] == 0;
    g.write16(destino + 54u, c.r[v1].w[0]);
    if (!sin) {
        c.r[a1].d[0] = g.read16(dato + 30u);
        g.cycles(3);
        if (c.r[a1].d[0] != 0) {
            c.r[a0].d[0] = g.read16(dato + 28u);
            li(c, v1, g.read32(dato + 24u));
            li(c, a0, c.r[a0].w[0] + 8u);
            li(c, a0, dato + c.r[a0].w[0]);
            li(c, a0, c.r[a0].w[0] + 8u);
            g.cycles(7);
            li(c, v1, c.r[v1].w[0] + c.r[a0].w[0]);
        } else {
            c.r[v1].d[0] = 0;
            g.cycles(1);
        }
        g.cycles(2);
        if (c.r[v1].d[0] != 0) {
            g.cycles(2);
            if (c.r[a1].d[0] != 0) {
                c.r[v1].d[0] = g.read16(dato + 28u);
                li(c, v0, g.read32(dato + 24u));
                li(c, v1, c.r[v1].w[0] + 8u);
                li(c, v1, dato + c.r[v1].w[0]);
                li(c, v1, c.r[v1].w[0] + 8u);
                g.cycles(7);
                li(c, v0, c.r[v0].w[0] + c.r[v1].w[0]);
            } else {
                c.r[v0].d[0] = 0;
                g.cycles(1);
            }
            g.write32(destino + 4u, c.r[v0].w[0]);
            g.cycles(3);
            c.r[a0].d[0] = self;
            co_await g.invoke(0x0014D3D0u, 0x0014CCFCu);
        }
    }
    g.cycles(2);
    if (tercero != 0) {
        c.r[v0].d[0] = g.read16(dato + 28u);
        c.r[a0].d[0] = self;
        li(c, v0, c.r[v0].w[0] + 8u);
        li(c, v0, static_cast<std::uint32_t>(dato64) + c.r[v0].w[0]);
        li(c, v0, c.r[v0].w[0] + 8u);
        g.cycles(7);
        g.write32(destino, c.r[v0].w[0]);
        co_await g.invoke(0x0014D1D0u, 0x0014CD28u);
        g.cycles(2);
        co_await g.loop(0x0014CD04u);
    }
    g.cycles(2);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_00151810: busca entre los [a0+52] elementos de 28 bytes de [a0+56] el primero con +20 en 0, lo inicia (FUN_0013EB90, FUN_0013EAD0 y
// FUN_0013EA90) y termina.
Task FUN_00151810(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t objeto = c.r[a0].w[0];
    const std::uint64_t uno = c.r[a1].d[0];
    const std::uint64_t dos = c.r[a2].d[0];
    const std::uint64_t tres = c.r[t0].d[0];
    g.cycles(11);
    const std::uint64_t cuatro = c.r[t1].d[0];
    c.r[a2].d[0] = g.read16(objeto + 52u);
    const bool hay = 0ll < c.r[a2].sd[0];
    g.cycles(6);
    c.r[t0].d[0] = 0;
    if (hay) {
        li(c, a1, g.read32(objeto + 56u));
        g.cycles(1);
        for (bool again = true; again;) {
            c.r[a0].d[0] = c.r[t0].d[0] & 65535ull;
            li(c, v1, c.r[a0].w[0] << 3);
            li(c, v1, c.r[v1].w[0] - c.r[a0].w[0]);
            li(c, v1, c.r[v1].w[0] << 2);
            const std::uint64_t elemento = word(c.r[a1].w[0] + c.r[v1].w[0]);
            li(c, v1, g.read32(static_cast<std::uint32_t>(elemento) + 20u));
            g.cycles(8);
            if (c.r[v1].d[0] == 0) {
                c.r[a2].d[0] = c.r[a3].d[0];
                c.r[a0].d[0] = elemento;
                g.cycles(2);
                g.cycles(2);
                c.r[a1].d[0] = uno;
                co_await g.invoke(0x0013EB90u, 0x00151888u);
                c.r[a1].d[0] = uno;
                c.r[a2].d[0] = dos;
                c.r[a3].d[0] = tres;
                c.r[t0].d[0] = cuatro;
                g.cycles(6);
                c.r[a0].d[0] = elemento;
                co_await g.invoke(0x0013EAD0u, 0x001518A0u);
                c.r[a0].d[0] = elemento;
                g.cycles(3);
                c.r[a1].d[0] = self;
                co_await g.invoke(0x0013EA90u, 0x001518ACu);
                g.cycles(2);
                g.cycles(8);
                co_return c.r[v0].d[0];
            }
            li(c, v1, c.r[t0].w[0] + 1u);
            c.r[t0].d[0] = c.r[v1].d[0] & 65535ull;
            c.r[v1].d[0] = c.r[t0].sd[0] < c.r[a2].sd[0] ? 1ull : 0ull;
            g.cycles(3);
            g.cycles(2);
            again = c.r[v1].d[0] != 0;
            if (again) co_await g.loop(0x00151858u);  // salto hacia atras del original
        }
    }
    g.cycles(1);
    g.cycles(8);
    co_return c.r[v0].d[0];
}

// destruct_0015A7D0: destructor: tablas, metodo 24 de +8, FUN_0014C0B0 con 0 y, si a1 no es 0, el metodo 12 del miembro +368; si a1 (16 bits) es
// positivo libera el objeto (FUN_00100400). Devuelve a0.
Task destruct_0015A7D0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self64 = c.r[a0].d[0];
    const std::uint32_t self = c.r[a0].w[0];
    g.cycles(7);
    const bool nulo = self64 == 0;
    const std::uint64_t modo = c.r[a1].d[0];
    if (!nulo) {
        li(c, v0, 0x004C0000u);
        li(c, a3, 0x004C0000u);
        li(c, v0, c.r[v0].w[0] - 22176u);
        li(c, a1, 0x004C0000u);
        g.write32(self + 8u, c.r[v0].w[0]);
        li(c, v1, 0x004C0000u);
        li(c, a2, g.read32(self + 12u));
        li(c, a3, c.r[a3].w[0] - 22056u);
        li(c, a1, c.r[a1].w[0] - 22128u);
        li(c, v1, c.r[v1].w[0] - 22108u);
        li(c, v0, self + 368u);
        g.write32(c.r[a2].w[0] + 16u, c.r[a3].w[0]);
        g.write32(self + 216u, c.r[a1].w[0]);
        g.write32(self + 220u, c.r[v1].w[0]);
        li(c, v1, g.read32(self + 12u));
        li(c, v0, c.r[v0].w[0] - c.r[v1].w[0]);
        g.write32(c.r[v1].w[0] + 20u, c.r[v0].w[0]);
        const std::uint32_t metodo = g.read32(g.read32(c.r[a0].w[0] + 8u) + 24u);
        g.cycles(21);
        co_await g.invoke(metodo, 0x0015A840u);
        c.r[a0].d[0] = self64;
        g.cycles(3);
        c.r[a1].d[0] = 0;
        co_await g.invoke(0x0014C0B0u, 0x0015A84Cu);
        g.cycles(2);
        if (modo != 0) {
            li(c, a0, self + 368u);
            g.cycles(3);
            if (c.r[a0].d[0] != 0) {
                li(c, v0, 0x004C0000u);
                li(c, v0, c.r[v0].w[0] - 26128u);
                g.write32(self + 384u, c.r[v0].w[0]);
                const std::uint32_t soltar = g.read32(g.read32(c.r[a0].w[0] + 16u) + 12u);
                g.cycles(7);
                co_await g.invoke(soltar, 0x0015A87Cu);
            }
        }
        c.r[v0].d[0] = modo << 48;
        g.cycles(1);
        c.r[v0].d[0] = static_cast<std::uint64_t>(c.r[v0].sd[0] >> 48);
        g.cycles(3);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            c.r[a0].d[0] = self64;
            co_await g.invoke(0x00100400u, 0x0015A894u);
        }
    }
    c.r[v0].d[0] = self64;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// destruct_00317770: destructor: tabla en +4, borra con su metodo 8 los elementos de la lista +8 (FUN_00321B90), la vacia (FUN_00321DF0),
// FUN_00316D90 y, si a1 (16 bits) es positivo, libera el objeto (FUN_00100400). Devuelve a0.
Task destruct_00317770(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self64 = c.r[a0].d[0];
    const std::uint32_t self = c.r[a0].w[0];
    g.cycles(8);
    const bool nulo = self64 == 0;
    const std::uint64_t modo = c.r[a1].d[0];
    if (!nulo) {
        li(c, v0, g.read32(self + 8u));
        li(c, v1, 0x004D0000u);
        li(c, v1, c.r[v1].w[0] - 16624u);
        g.write32(self + 4u, c.r[v1].w[0]);
        li(c, v0, g.read32(c.r[v0].w[0] + 16u));
        g.cycles(7);
        const bool hay = c.r[v0].sd[0] > 0;
        std::uint64_t resto = word(c.r[v0].w[0] - 1u);
        if (hay) {
            for (bool again = true; again;) {
                li(c, a0, g.read32(self + 8u));
                g.cycles(3);
                c.r[a1].d[0] = 0;
                co_await g.invoke(0x00321B90u, 0x00317800u);
                g.cycles(2);
                if (c.r[v0].d[0] != 0) {
                    const std::uint32_t tabla = g.read32(c.r[v0].w[0] + 8u);
                    c.r[a0].d[0] = c.r[v0].d[0];
                    const std::uint32_t metodo = g.read32(tabla + 8u);
                    g.cycles(5);
                    li(c, a1, 1u);
                    co_await g.invoke(metodo, 0x0031781Cu);
                    g.cycles(1);
                }
                c.r[v0].d[0] = resto;
                g.cycles(3);
                again = c.r[v0].sd[0] > 0;
                resto = word(static_cast<std::uint32_t>(resto) - 1u);
                if (again) co_await g.loop(0x003177F4u);  // salto hacia atras del original
            }
            g.cycles(2);
            li(c, v0, self + 8u);
            co_await g.loop(0x003177B0u);
        } else {
            li(c, v0, self + 8u);
            g.cycles(1);
        }
        g.cycles(2);
        const bool sin_lista = c.r[v0].d[0] == 0;
        c.r[a0].d[0] = self64;
        if (!sin_lista) {
            li(c, a0, self + 12u);
            g.cycles(3);
            c.r[a1].d[0] = 0;
            co_await g.invoke(0x00321DF0u, 0x003177C4u);
            c.r[a0].d[0] = self64;
            g.cycles(1);
        }
        g.cycles(2);
        c.r[a1].d[0] = 0;
        co_await g.invoke(0x00316D90u, 0x003177D0u);
        c.r[v0].d[0] = modo << 48;
        c.r[v0].d[0] = static_cast<std::uint64_t>(c.r[v0].sd[0] >> 48);
        g.cycles(4);
        const bool conservar = c.r[v0].sd[0] <= 0;
        c.r[v0].d[0] = self64;
        if (conservar) {
            g.cycles(2);
            g.cycles(5);
            co_return c.r[v0].d[0];
        }
        g.cycles(2);
        c.r[a0].d[0] = self64;
        co_await g.invoke(0x00100400u, 0x003177E8u);
    }
    c.r[v0].d[0] = self64;
    g.cycles(1);
    g.cycles(2);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_0032F580: si el bit 2 de +8 y +10 coinciden, cambia de banco (bit 2 de +10) y copia el banco (FUN_00124C08); despues escribe
// [a2] en el elemento a1 del banco de escritura.
Task FUN_0032F580(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = c.r[a0].w[0];
    const std::uint64_t indice = c.r[a1].d[0];
    c.r[v1].d[0] = g.read16(self + 10u);
    c.r[a1].d[0] = g.read16(self + 8u);
    li(c, v1, static_cast<std::uint32_t>(static_cast<std::int32_t>(c.r[v1].w[0]) >> 2));
    li(c, a0, static_cast<std::uint32_t>(static_cast<std::int32_t>(c.r[a1].w[0]) >> 2));
    c.r[v1].d[0] &= 1ull;
    c.r[a0].d[0] &= 1ull;
    g.cycles(15);
    const bool igual = c.r[a0].d[0] == c.r[v1].d[0];
    const std::uint32_t fuente = c.r[a2].w[0];
    if (igual) {
        c.r[v0].d[0] = g.read16(self + 10u);
        c.r[v0].d[0] ^= 4ull;
        g.write16(self + 10u, c.r[v0].w[0]);
        c.r[v0].d[0] = g.read16(self + 10u);
        c.r[a2].d[0] = g.read16(self);
        li(c, a1, g.read32(self + 20u));
        li(c, v0, static_cast<std::uint32_t>(static_cast<std::int32_t>(c.r[v0].w[0]) >> 2));
        c.r[v0].d[0] &= 1ull;
        mmi::mult(c, 0, c.r[v0].w[0], c.r[a2].w[0]);
        c.r[v1].d[0] = c.lo.d[0];
        c.r[v0].d[0] = g.read16(self + 8u);
        li(c, v1, c.r[v1].w[0] << 2);
        li(c, a0, c.r[a1].w[0] + c.r[v1].w[0]);
        li(c, v0, static_cast<std::uint32_t>(static_cast<std::int32_t>(c.r[v0].w[0]) >> 2));
        c.r[v0].d[0] &= 1ull;
        mmi::mult(c, 1, c.r[v0].w[0], c.r[a2].w[0]);
        c.r[v1].d[0] = c.lo.d[1];
        c.r[v0].d[0] = g.read16(self + 4u);
        li(c, v1, c.r[v1].w[0] << 2);
        li(c, a1, c.r[a1].w[0] + c.r[v1].w[0]);
        g.cycles(20);
        li(c, a2, c.r[v0].w[0] << 2);
        co_await g.invoke(0x00124C08u, 0x0032F640u);
        g.cycles(2);
        c.r[a0].d[0] = g.read16(self + 10u);
        co_await g.loop(0x0032F5C0u);
    } else {
        c.r[a0].d[0] = g.read16(self + 10u);
        g.cycles(1);
    }
    c.r[v1].d[0] = g.read16(self);
    li(c, a2, g.read32(fuente));
    li(c, a0, static_cast<std::uint32_t>(static_cast<std::int32_t>(c.r[a0].w[0]) >> 2));
    c.r[a0].d[0] &= 1ull;
    mmi::mult(c, 0, c.r[a0].w[0], c.r[v1].w[0]);
    c.r[a1].d[0] = c.lo.d[0];
    li(c, a0, g.read32(self + 20u));
    li(c, a1, c.r[a1].w[0] << 2);
    li(c, v1, static_cast<std::uint32_t>(indice) << 2);
    li(c, a0, c.r[a0].w[0] + c.r[a1].w[0]);
    li(c, v1, c.r[a0].w[0] + c.r[v1].w[0]);
    g.cycles(12);
    g.write32(c.r[v1].w[0], c.r[a2].w[0]);
    g.cycles(6);
    co_return c.r[v0].d[0];
}
// lote 59
Task unlink_two_then_delete(Guest &g, std::uint32_t first, std::uint32_t first_off, std::uint32_t second,
                            std::uint32_t second_off, std::uint32_t callee, std::uint32_t back, std::uint32_t freed) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = c.r[a0].w[0];
    const std::int16_t flags = static_cast<std::int16_t>(c.r[a1].w[0]);
    if (self == 0u) {
        c.r[v0].d[0] = self;
        g.cycles(13);
        co_return self;
    }
    li(c, v1, first);
    li(c, v0, second);
    g.write32(object + first_off, first);
    li(c, a1, 0u);
    g.write32(object + second_off, second);
    g.cycles(15);
    co_await g.invoke(callee, back);
    g.cycles(4);
    if (flags > 0) {
        c.r[a0].d[0] = self;
        g.cycles(2);
        co_await g.invoke(0x00100400u, freed);
        g.cycles(6);
    } else {
        g.cycles(5);
    }
    c.r[v0].d[0] = self;
    co_return self;
}

// Direcciones de .sdata: el original las lee relativas a gp (0x004F51F0 en la imagen).
std::uint32_t sdata(const Cpu &c, std::uint32_t address) {
    const std::uint32_t offset = address - 0x004F51F0u;
    return offset + 0x8000u < 0x10000u ? c.r[28].w[0] + offset : address;
}

Task pick_colors_two(Guest &g, std::uint32_t w2, std::uint32_t w1, std::uint32_t wt0, std::uint32_t wt1, std::uint32_t width,
                     std::uint32_t back_low, std::uint32_t back_all) {
    Cpu &c = *g.c;
    const std::uint64_t mode = c.r[a1].d[0];
    if (mode == 0xFFFFu) {
        li(c, v1, 65535u);
        li(c, v0, 0x00480000u);
        li(c, a1, g.read32(0x00478CF0u));
        li(c, a3, 0u);
        li(c, t0, 0u);
        li(c, t1, 0u);
        c.r[a2].d[0] = c.r[a1].d[0];
        g.cycles(11);
        co_await g.invoke(0x003168E0u, back_all);
        g.cycles(3);
    } else if (mode == 0x8001u || mode == 0x8000u || mode == 0u) {
        const std::uint32_t before = mode == 0x8001u ? 7u : mode == 0x8000u ? 9u : 11u;
        li(c, v0, 0x00480000u);
        li(c, v1, 0x00480000u);
        li(c, a2, g.read32(sdata(c, w2)));
        li(c, a1, g.read32(sdata(c, w1)));
        li(c, t0, g.read32(sdata(c, wt0)));
        li(c, t1, g.read32(sdata(c, wt1)));
        li(c, a3, width);
        g.cycles(before + 9u);
        co_await g.invoke(0x003168E0u, back_low);
        g.cycles(5);
    } else {
        li(c, v1, 32768u);
        g.cycles(15);
    }
    co_return c.r[v0].d[0];
}

struct ColorSet { std::uint32_t w2, w1, t0, t1, width, back; };

Task pick_colors_three(Guest &g, ColorSet low, ColorSet mid, std::uint32_t back_all) {
    Cpu &c = *g.c;
    const std::uint64_t mode = c.r[a1].d[0];
    std::uint32_t before = 0;
    const ColorSet *set = nullptr;
    if (mode == 0x8003u) before = 7, set = &mid;
    else if (mode == 0x8002u) before = 9, set = &mid;
    else if (mode == 1u) before = 12, set = &mid;
    else if (mode == 0x8001u) before = 14, set = &low;
    else if (mode == 0x8000u) before = 17, set = &low;
    else if (mode == 0u) before = 19, set = &low;
    if (mode == 0xFFFFu) {
        li(c, v1, 65535u);
        li(c, v0, 0x00480000u);
        li(c, a1, g.read32(0x00478CF0u));
        li(c, a3, 0u);
        li(c, t0, 0u);
        li(c, t1, 0u);
        c.r[a2].d[0] = c.r[a1].d[0];
        g.cycles(11);
        co_await g.invoke(0x003168E0u, back_all);
        g.cycles(3);
    } else if (set != nullptr) {
        li(c, v0, 0x00480000u);
        li(c, v1, 0x00480000u);
        li(c, a2, g.read32(sdata(c, set->w2)));
        li(c, a1, g.read32(sdata(c, set->w1)));
        li(c, t0, g.read32(sdata(c, set->t0)));
        li(c, t1, g.read32(sdata(c, set->t1)));
        li(c, a3, set->width);
        g.cycles(before + 9u);
        co_await g.invoke(0x003168E0u, set->back);
        g.cycles(5);
    } else {
        li(c, v1, 32768u);
        g.cycles(23);
    }
    co_return c.r[v0].d[0];
}

Task destroy_31d860(Guest &g) { return unlink_two_then_delete(g, 0x004CC2E0u, 8u, 0x004CC2F4u, 12u, 0x00323F50u, 0x0031D89Cu, 0x0031D8B4u); }
Task destroy_31de40(Guest &g) { return unlink_two_then_delete(g, 0x004CC320u, 8u, 0x004CC334u, 12u, 0x00323F50u, 0x0031DE7Cu, 0x0031DE94u); }
Task destroy_31e2a0(Guest &g) { return unlink_two_then_delete(g, 0x004CC360u, 8u, 0x004CC374u, 12u, 0x00323F50u, 0x0031E2DCu, 0x0031E2F4u); }
Task destroy_328970(Guest &g) { return unlink_two_then_delete(g, 0x004CC980u, 0u, 0x004CC9A8u, 64u, 0x00316950u, 0x003289ACu, 0x003289C4u); }
Task destroy_329970(Guest &g) { return unlink_two_then_delete(g, 0x004CCA20u, 0u, 0x004CCA48u, 64u, 0x00328970u, 0x003299ACu, 0x003299C4u); }
Task destroy_329f90(Guest &g) { return unlink_two_then_delete(g, 0x004CCAC0u, 0u, 0x004CCAE8u, 64u, 0x0032CE40u, 0x00329FCCu, 0x00329FE4u); }
Task destroy_32a390(Guest &g) { return unlink_two_then_delete(g, 0x004CCB00u, 0u, 0x004CCB28u, 64u, 0x0032CF20u, 0x0032A3CCu, 0x0032A3E4u); }
Task destroy_32a6e0(Guest &g) { return unlink_two_then_delete(g, 0x004CCB40u, 0u, 0x004CCB68u, 64u, 0x0032CE40u, 0x0032A71Cu, 0x0032A734u); }
Task destroy_32ab20(Guest &g) { return unlink_two_then_delete(g, 0x004CCB80u, 0u, 0x004CCBA8u, 64u, 0x0032CF20u, 0x0032AB5Cu, 0x0032AB74u); }
Task destroy_32aed0(Guest &g) { return unlink_two_then_delete(g, 0x004CCBC0u, 0u, 0x004CCBE8u, 64u, 0x0032CE40u, 0x0032AF0Cu, 0x0032AF24u); }
Task destroy_32b260(Guest &g) { return unlink_two_then_delete(g, 0x004CCC00u, 0u, 0x004CCC28u, 64u, 0x0032CE40u, 0x0032B29Cu, 0x0032B2B4u); }
Task destroy_32b700(Guest &g) { return unlink_two_then_delete(g, 0x004CCC40u, 0u, 0x004CCC68u, 64u, 0x0032CF20u, 0x0032B73Cu, 0x0032B754u); }
Task destroy_32bb10(Guest &g) { return unlink_two_then_delete(g, 0x004CCC80u, 0u, 0x004CCCA8u, 64u, 0x0032CE40u, 0x0032BB4Cu, 0x0032BB64u); }
Task destroy_32bf00(Guest &g) { return unlink_two_then_delete(g, 0x004CCCC0u, 0u, 0x004CCCE8u, 64u, 0x0032CE40u, 0x0032BF3Cu, 0x0032BF54u); }
Task destroy_32c3c0(Guest &g) { return unlink_two_then_delete(g, 0x004CCD00u, 0u, 0x004CCD28u, 64u, 0x0032CF20u, 0x0032C3FCu, 0x0032C414u); }
Task destroy_32c7d0(Guest &g) { return unlink_two_then_delete(g, 0x004CCD40u, 0u, 0x004CCD68u, 64u, 0x0032CE40u, 0x0032C80Cu, 0x0032C824u); }
Task destroy_32cbd0(Guest &g) { return unlink_two_then_delete(g, 0x004CCD80u, 0u, 0x004CCDA8u, 64u, 0x0032CE40u, 0x0032CC0Cu, 0x0032CC24u); }
Task destroy_32cf20(Guest &g) { return unlink_two_then_delete(g, 0x004CCE00u, 0u, 0x004CCE28u, 64u, 0x00316950u, 0x0032CF5Cu, 0x0032CF74u); }
Task destroy_32d2b0(Guest &g) { return unlink_two_then_delete(g, 0x004CCE40u, 0u, 0x004CCE68u, 64u, 0x0032CF20u, 0x0032D2ECu, 0x0032D304u); }
Task destroy_32d490(Guest &g) { return unlink_two_then_delete(g, 0x004CCE80u, 0u, 0x004CCEA8u, 64u, 0x0032D8F0u, 0x0032D4CCu, 0x0032D4E4u); }
Task destroy_32d5f0(Guest &g) { return unlink_two_then_delete(g, 0x004CCEC0u, 0u, 0x004CCEE8u, 64u, 0x0032DC90u, 0x0032D62Cu, 0x0032D644u); }
Task destroy_32d8f0(Guest &g) { return unlink_two_then_delete(g, 0x004CCF00u, 0u, 0x004CCF28u, 64u, 0x0032CE40u, 0x0032D92Cu, 0x0032D944u); }
Task destroy_32dc90(Guest &g) { return unlink_two_then_delete(g, 0x004CCF40u, 0u, 0x004CCF68u, 64u, 0x0032CE40u, 0x0032DCCCu, 0x0032DCE4u); }
Task destroy_32de70(Guest &g) { return unlink_two_then_delete(g, 0x004CCF80u, 0u, 0x004CCFA8u, 64u, 0x0032D8F0u, 0x0032DEACu, 0x0032DEC4u); }
Task destroy_32dfd0(Guest &g) { return unlink_two_then_delete(g, 0x004CCFC0u, 0u, 0x004CCFE8u, 64u, 0x0032DC90u, 0x0032E00Cu, 0x0032E024u); }
Task destroy_32e1d0(Guest &g) { return unlink_two_then_delete(g, 0x004CD000u, 0u, 0x004CD028u, 64u, 0x0032CBD0u, 0x0032E20Cu, 0x0032E224u); }
Task colors_3288e0(Guest &g) { return pick_colors_two(g, 0x00478F98u, 0x00478DA0u, 0x004EE1D0u, 0x00478CC8u, 48u, 0x00328938u, 0x0032895Cu); }
Task colors_3298e0(Guest &g) { return pick_colors_two(g, 0x00478FA0u, 0x00478DA8u, 0x004EE1D4u, 0x00478CD0u, 28u, 0x00329938u, 0x0032995Cu); }
Task colors_329f00(Guest &g) { return pick_colors_two(g, 0x00478F20u, 0x00478D58u, 0x004EE194u, 0x00478C50u, 106u, 0x00329F58u, 0x00329F7Cu); }
Task colors_32a650(Guest &g) { return pick_colors_two(g, 0x00478EA8u, 0x00478D10u, 0x004EE158u, 0x00478BD8u, 218u, 0x0032A6A8u, 0x0032A6CCu); }
Task colors_32ae40(Guest &g) { return pick_colors_two(g, 0x00478EB0u, 0x00478D18u, 0x004EE15Cu, 0x00478BE0u, 110u, 0x0032AE98u, 0x0032AEBCu); }
Task colors_32b1d0(Guest &g) { return pick_colors_two(g, 0x00478F28u, 0x00478D60u, 0x004EE198u, 0x00478C58u, 70u, 0x0032B228u, 0x0032B24Cu); }
Task colors_32ba80(Guest &g) { return pick_colors_two(g, 0x00478EB8u, 0x00478D20u, 0x004EE160u, 0x00478BE8u, 70u, 0x0032BAD8u, 0x0032BAFCu); }
Task colors_32be70(Guest &g) { return pick_colors_two(g, 0x00478F30u, 0x00478D68u, 0x004EE19Cu, 0x00478C60u, 54u, 0x0032BEC8u, 0x0032BEECu); }
Task colors_32c740(Guest &g) { return pick_colors_two(g, 0x00478EC8u, 0x00478D38u, 0x004EE168u, 0x00478BF8u, 70u, 0x0032C798u, 0x0032C7BCu); }
Task colors_32d400(Guest &g) { return pick_colors_two(g, 0x00478EF8u, 0x00478D50u, 0x004EE180u, 0x00478C28u, 86u, 0x0032D458u, 0x0032D47Cu); }
Task colors_32d860(Guest &g) { return pick_colors_two(g, 0x00478EF0u, 0x00478D50u, 0x004EE17Cu, 0x00478C20u, 86u, 0x0032D8B8u, 0x0032D8DCu); }
Task colors_32a230(Guest &g) { return pick_colors_three(g, {0x00478E28u, 0x00478D10u, 0x004EE118u, 0x00478B60u, 218u, 0x0032A2A8u}, {0x00478E68u, 0x00478D10u, 0x004EE138u, 0x00478B98u, 198u, 0x0032A2D4u}, 0x0032A2F8u); }
Task colors_32a9c0(Guest &g) { return pick_colors_three(g, {0x00478E30u, 0x00478D18u, 0x004EE11Cu, 0x00478B68u, 110u, 0x0032AA38u}, {0x00478E70u, 0x00478D18u, 0x004EE13Cu, 0x00478BA0u, 98u, 0x0032AA64u}, 0x0032AA88u); }
Task colors_32b5a0(Guest &g) { return pick_colors_three(g, {0x00478DF8u, 0x00478D20u, 0x004EE100u, 0x00478B28u, 70u, 0x0032B618u}, {0x00478E80u, 0x00478D20u, 0x004EE144u, 0x00478BB0u, 62u, 0x0032B644u}, 0x0032B668u); }
Task colors_32c260(Guest &g) { return pick_colors_three(g, {0x00478E00u, 0x00478D38u, 0x004EE104u, 0x00478B30u, 70u, 0x0032C2D8u}, {0x00478E98u, 0x00478D38u, 0x004EE150u, 0x00478BC8u, 62u, 0x0032C304u}, 0x0032C328u); }
Task colors_32d150(Guest &g) { return pick_colors_three(g, {0x00478E18u, 0x00478D10u, 0x004EE110u, 0x00478B48u, 110u, 0x0032D1C8u}, {0x00478E90u, 0x00478D10u, 0x004EE14Cu, 0x00478BC0u, 94u, 0x0032D1F4u}, 0x0032D218u); }

// lote l103.

// destruct_0013ED30: destructor: tabla en +24, destruye (metodo 24) lo que devuelve FUN_0013E860, pone +4 y +20 en 0 y los 12 bytes de +8 en
// 0xFF, +0 en 0 y, si a1 (16 bits) es positivo, libera el objeto (FUN_00100400). Devuelve a0.
Task destruct_0013ED30(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self64 = c.r[a0].d[0];
    const std::uint32_t self = c.r[a0].w[0];
    g.cycles(7);
    const bool nulo = self64 == 0;
    const std::uint64_t modo = c.r[a1].d[0];
    if (!nulo) {
        li(c, v0, 0x004C0000u);
        li(c, v0, c.r[v0].w[0] - 26144u);
        g.cycles(4);
        g.write32(self + 24u, c.r[v0].w[0]);
        co_await g.invoke(0x0013E860u, 0x0013ED5Cu);
        g.cycles(2);
        if (c.r[v0].d[0] != 0) {
            const std::uint32_t tabla = g.read32(c.r[v0].w[0]);
            c.r[a0].d[0] = c.r[v0].d[0];
            const std::uint32_t metodo = g.read32(tabla + 24u);
            g.cycles(5);
            li(c, a1, 1u);
            co_await g.invoke(metodo, 0x0013ED78u);
        }
        g.write32(self + 20u, 0u);
        c.r[a1].d[0] = 0;
        g.write32(self + 4u, 0u);
        li(c, a0, 255u);
        g.cycles(4);
        for (bool again = true; again;) {
            for (std::uint32_t par = 0; par < 6u; par += 2u) {
                if (par == 0) {
                    c.r[v1].d[0] = c.r[a1].d[0] & 65535ull;
                } else {
                    li(c, v0, c.r[a1].w[0] + par);
                    c.r[v1].d[0] = c.r[v0].d[0] & 65535ull;
                }
                li(c, v0, c.r[a1].w[0] + par + 1u);
                li(c, v1, self + c.r[v1].w[0]);
                c.r[v0].d[0] &= 65535ull;
                g.write8(c.r[v1].w[0] + 8u, c.r[a0].w[0]);
                li(c, v0, self + c.r[v0].w[0]);
                g.write8(c.r[v0].w[0] + 8u, c.r[a0].w[0]);
            }
            li(c, v0, c.r[a1].w[0] + 6u);
            c.r[a1].d[0] = c.r[v0].d[0] & 65535ull;
            c.r[v0].d[0] = c.r[a1].sd[0] < 12ll ? 1ull : 0ull;
            g.cycles(28);
            again = c.r[v0].d[0] != 0;
            if (again) co_await g.loop(0x0013ED88u);  // salto hacia atras del original
        }
        c.r[v0].d[0] = modo << 48;
        c.r[v0].d[0] = static_cast<std::uint64_t>(c.r[v0].sd[0] >> 48);
        g.cycles(4);
        const bool conservar = c.r[v0].sd[0] <= 0;
        g.write32(self, 0u);
        if (!conservar) {
            g.cycles(2);
            c.r[a0].d[0] = self64;
            co_await g.invoke(0x00100400u, 0x0013EE10u);
        }
    }
    c.r[v0].d[0] = self64;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// destruct_00148A00: destructor de FUN_00148B00: tablas, metodo 12 de +64, FUN_00327EE0 con -1 y, si a1 no es 0, el metodo 12 del miembro +84 y
// FUN_00323F50 sobre +68; si a1 (16 bits) es positivo libera el objeto (FUN_00100400). Devuelve a0.
Task destruct_00148A00(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self64 = c.r[a0].d[0];
    const std::uint32_t self = c.r[a0].w[0];
    g.cycles(7);
    const bool nulo = self64 == 0;
    const std::uint64_t modo = c.r[a1].d[0];
    if (!nulo) {
        li(c, v0, 0x004C0000u);
        li(c, a3, 0x004C0000u);
        li(c, v0, c.r[v0].w[0] - 25072u);
        li(c, a2, 0x004C0000u);
        g.write32(self + 64u, c.r[v0].w[0]);
        li(c, a3, c.r[a3].w[0] - 25040u);
        li(c, a1, g.read32(self));
        li(c, a2, c.r[a2].w[0] - 25020u);
        li(c, v1, self + 68u);
        li(c, v0, self + 84u);
        g.write32(c.r[a1].w[0] + 8u, c.r[a3].w[0]);
        li(c, a1, g.read32(self + 4u));
        g.write32(c.r[a1].w[0] + 16u, c.r[a2].w[0]);
        li(c, a1, g.read32(self));
        li(c, v1, c.r[v1].w[0] - c.r[a1].w[0]);
        g.write32(c.r[a1].w[0] + 12u, c.r[v1].w[0]);
        li(c, v1, g.read32(self + 4u));
        li(c, v0, c.r[v0].w[0] - c.r[v1].w[0]);
        g.write32(c.r[v1].w[0] + 20u, c.r[v0].w[0]);
        const std::uint32_t metodo = g.read32(g.read32(c.r[a0].w[0] + 64u) + 12u);
        g.cycles(23);
        co_await g.invoke(metodo, 0x00148A78u);
        li(c, a0, self + 16u);
        g.cycles(3);
        li(c, a1, 0u - 1u);
        co_await g.invoke(0x00327EE0u, 0x00148A84u);
        g.cycles(2);
        if (modo != 0) {
            li(c, a0, self + 84u);
            g.cycles(3);
            if (c.r[a0].d[0] != 0) {
                li(c, v0, 0x004C0000u);
                li(c, v0, c.r[v0].w[0] - 26128u);
                g.write32(self + 100u, c.r[v0].w[0]);
                const std::uint32_t soltar = g.read32(g.read32(c.r[a0].w[0] + 16u) + 12u);
                g.cycles(7);
                co_await g.invoke(soltar, 0x00148AE0u);
                g.cycles(2);
                li(c, a0, self + 68u);
                co_await g.loop(0x00148A9Cu);
            } else {
                li(c, a0, self + 68u);
                g.cycles(1);
            }
            g.cycles(2);
            c.r[a1].d[0] = 0;
            co_await g.invoke(0x00323F50u, 0x00148AA4u);
        }
        c.r[v0].d[0] = modo << 48;
        c.r[v0].d[0] = static_cast<std::uint64_t>(c.r[v0].sd[0] >> 48);
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            c.r[a0].d[0] = self64;
            co_await g.invoke(0x00100400u, 0x00148ABCu);
        }
    }
    g.cycles(2);
    c.r[v0].d[0] = self64;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// sprite_construct_0014C240: constructor: si a1 (16 bits) no es 0 prepara +356 con FUN_0013EF40; FUN_0014C4C0 con 0, FUN_0031DEB0 sobre +208 con un color
// (128) y un vector en 0 en la pila, y las tablas. Devuelve a0.
Task sprite_construct_0014C240(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t forma = c.r[a1].d[0];
    c.r[v0].d[0] = forma << 48;
    c.r[v0].d[0] = static_cast<std::uint64_t>(c.r[v0].sd[0] >> 48);
    g.cycles(9);
    const bool preparar = c.r[v0].d[0] != 0;
    const std::uint64_t self64 = c.r[a0].d[0];
    const std::uint32_t self = c.r[a0].w[0];
    if (preparar) {
        li(c, a0, self + 356u);
        g.cycles(3);
        g.write32(self + 12u, c.r[a0].w[0]);
        co_await g.invoke(0x0013EF40u, 0x0014C304u);
        g.cycles(2);
        c.r[a0].d[0] = self64;
        co_await g.loop(0x0014C268u);  // salto hacia atras del original
    } else {
        c.r[a0].d[0] = self64;
        g.cycles(1);
    }
    g.cycles(2);
    c.r[a1].d[0] = 0;
    co_await g.invoke(0x0014C4C0u, 0x0014C270u);
    const std::uint32_t pila = c.r[sp].w[0];
    li(c, v0, 128u);
    li(c, a0, self + 208u);
    g.write8(pila + 76u, c.r[v0].w[0]);
    li(c, a1, pila + 48u);
    g.write8(pila + 77u, c.r[v0].w[0]);
    c.r[a2].d[0] = 0;
    g.write8(pila + 78u, c.r[v0].w[0]);
    li(c, a3, pila + 76u);
    g.write8(pila + 79u, c.r[v0].w[0]);
    c.r[t0].d[0] = 0;
    g.write32(pila + 48u, 0u);
    g.write32(pila + 52u, 0u);
    g.write32(pila + 56u, 0u);
    g.cycles(15);
    g.write32(pila + 60u, 0u);
    co_await g.invoke(0x0031DEB0u, 0x0014C2ACu);
    li(c, v0, 0x004C0000u);
    li(c, a3, 0x004C0000u);
    li(c, v0, c.r[v0].w[0] - 24368u);
    li(c, a1, 0x004C0000u);
    g.write32(self + 8u, c.r[v0].w[0]);
    li(c, a0, 0x004C0000u);
    li(c, a2, g.read32(self + 12u));
    li(c, a3, c.r[a3].w[0] - 24252u);
    li(c, a1, c.r[a1].w[0] - 24320u);
    li(c, a0, c.r[a0].w[0] - 24300u);
    li(c, v1, self + 356u);
    c.r[v0].d[0] = self64;
    g.write32(c.r[a2].w[0] + 16u, c.r[a3].w[0]);
    g.write32(self + 216u, c.r[a1].w[0]);
    g.write32(self + 220u, c.r[a0].w[0]);
    li(c, a0, g.read32(self + 12u));
    li(c, v1, c.r[v1].w[0] - c.r[a0].w[0]);
    g.cycles(19);
    g.write32(c.r[a0].w[0] + 20u, c.r[v1].w[0]);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_0014C4C0: constructor: si a1 (16 bits) no es 0 prepara +208 con FUN_0013EF40; FUN_00323FA0, FUN_00327B90, tablas y campos en 0
// (+44 y +204 = 1.0). Devuelve a0.
Task FUN_0014C4C0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t forma = c.r[a1].d[0];
    c.r[v0].d[0] = forma << 48;
    c.r[v0].d[0] = static_cast<std::uint64_t>(c.r[v0].sd[0] >> 48);
    g.cycles(10);
    const bool preparar = c.r[v0].d[0] != 0;
    const std::uint64_t self64 = c.r[a0].d[0];
    const std::uint32_t self = c.r[a0].w[0];
    if (preparar) {
        li(c, a0, self + 208u);
        g.cycles(3);
        g.write32(self + 12u, c.r[a0].w[0]);
        co_await g.invoke(0x0013EF40u, 0x0014C598u);
        g.cycles(2);
        co_await g.loop(0x0014C4ECu);  // salto hacia atras del original
    } else {
        g.cycles(1);
    }
    g.cycles(2);
    c.r[a0].d[0] = self64;
    co_await g.invoke(0x00323FA0u, 0x0014C4F4u);
    li(c, v0, 0x004C0000u);
    li(c, a2, 0x004C0000u);
    li(c, v0, c.r[v0].w[0] - 24112u);
    li(c, a2, c.r[a2].w[0] - 24064u);
    g.write32(self + 8u, c.r[v0].w[0]);
    li(c, v1, self + 160u);
    li(c, a1, g.read32(self + 12u));
    li(c, v0, 0x3F800000u);
    li(c, a0, self + 48u);
    g.write32(c.r[a1].w[0] + 16u, c.r[a2].w[0]);
    li(c, a1, g.read32(self + 12u));
    li(c, v1, c.r[v1].w[0] - c.r[a1].w[0]);
    g.write32(c.r[a1].w[0] + 20u, c.r[v1].w[0]);
    g.write32(self + 32u, 0u);
    g.write32(self + 36u, 0u);
    g.write32(self + 40u, 0u);
    g.cycles(18);
    g.write32(self + 44u, c.r[v0].w[0]);
    co_await g.invoke(0x00327B90u, 0x0014C53Cu);
    li(c, v0, 0x004C0000u);
    li(c, a2, 0x004C0000u);
    g.write32(self + 144u, 0u);
    li(c, v0, c.r[v0].w[0] - 24208u);
    g.write32(self + 8u, c.r[v0].w[0]);
    li(c, a2, c.r[a2].w[0] - 24160u);
    li(c, a1, g.read32(self + 12u));
    li(c, a0, self + 208u);
    li(c, v1, 0x3F800000u);
    c.r[v0].d[0] = self64;
    g.write32(c.r[a1].w[0] + 16u, c.r[a2].w[0]);
    li(c, a1, g.read32(self + 12u));
    li(c, a0, c.r[a0].w[0] - c.r[a1].w[0]);
    g.write32(c.r[a1].w[0] + 20u, c.r[a0].w[0]);
    g.write32(self + 160u, 0u);
    g.write32(self + 192u, 0u);
    g.write32(self + 196u, 0u);
    g.write32(self + 200u, 0u);
    g.cycles(20);
    g.write32(self + 204u, c.r[v1].w[0]);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_003178A0: si +228 no es 0, actualiza el objeto (FUN_00318BD0, FUN_003172D0, con +236 como dato si no es nulo) y, si la lista +560 no
// esta vacia, llama al metodo 40 del objeto (tabla en +176) y para cada elemento FUN_00322740 y su metodo 20 con una matriz en la pila.
Task FUN_003178A0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self64 = c.r[a0].d[0];
    const std::uint32_t self = c.r[a0].w[0];
    c.r[v1].d[0] = g.read8(self + 228u);
    g.cycles(9);
    const bool apagado = c.r[v1].d[0] == 0;
    std::uint64_t dato = c.r[a1].d[0];
    if (!apagado) {
        g.write32(c.r[gp].w[0] - 28692u, self);
        li(c, v0, g.read32(self + 236u));
        g.cycles(4);
        const bool sin_dato = c.r[v0].d[0] == 0;
        li(c, a0, self + 592u);
        if (!sin_dato) {
            dato = c.r[v0].d[0];
            g.cycles(1);
        }
        g.cycles(2);
        c.r[a1].d[0] = dato;
        co_await g.invoke(0x00318BD0u, 0x003178E0u);
        li(c, a0, self + 192u);
        g.cycles(3);
        c.r[a1].d[0] = dato;
        co_await g.invoke(0x003172D0u, 0x003178ECu);
        li(c, v1, g.read32(c.r[gp].w[0] - 28688u));
        g.cycles(3);
        if (c.r[v1].d[0] != self64) {
            g.write32(c.r[gp].w[0] - 28688u, self);
            g.cycles(1);
        }
        li(c, v1, g.read32(self + 560u));
        li(c, v1, g.read32(c.r[v1].w[0] + 16u));
        g.cycles(4);
        if (c.r[v1].sd[0] > 0) {
            const std::uint32_t tabla = g.read32(self + 176u);
            c.r[a0].d[0] = self64;
            const std::uint32_t metodo = g.read32(tabla + 40u);
            g.cycles(5);
            c.r[a1].d[0] = dato;
            co_await g.invoke(metodo, 0x00317920u);
            li(c, v1, g.read32(self + 560u));
            li(c, v1, g.read32(c.r[v1].w[0] + 16u));
            const bool hay = 0ll < c.r[v1].sd[0];
            g.cycles(5);
            std::uint64_t indice = 0;
            if (hay) {
                const std::uint32_t matriz = c.r[sp].w[0] + 64u;
                li(c, a0, matriz);
                g.cycles(1);
                for (bool again = true; again;) {
                    c.r[a1].d[0] = self64;
                    g.cycles(3);
                    li(c, a2, self + 320u);
                    co_await g.invoke(0x00322740u, 0x00317944u);
                    li(c, a0, g.read32(self + 560u));
                    g.cycles(3);
                    c.r[a1].d[0] = indice;
                    co_await g.invoke(0x003219E0u, 0x00317950u);
                    const std::uint32_t propia = g.read32(c.r[v0].w[0] + 144u);
                    c.r[a0].d[0] = c.r[v0].d[0];
                    c.r[a1].d[0] = dato;
                    const std::uint32_t dibujar = g.read32(propia + 20u);
                    g.cycles(6);
                    li(c, a2, matriz);
                    co_await g.invoke(dibujar, 0x00317968u);
                    li(c, v1, g.read32(self + 560u));
                    indice = word(static_cast<std::uint32_t>(indice) + 1u);
                    li(c, v1, g.read32(c.r[v1].w[0] + 16u));
                    c.r[v1].d[0] = static_cast<std::int64_t>(indice) < c.r[v1].sd[0] ? 1ull : 0ull;
                    g.cycles(6);
                    again = c.r[v1].d[0] != 0;
                    li(c, a0, matriz);
                    if (again) co_await g.loop(0x00317938u);  // salto hacia atras del original
                }
            }
        }
    }
    g.cycles(6);
    co_return c.r[v0].d[0];
}
// lote 60
Task destroy_virtual(Guest &g, std::uint32_t table, std::uint32_t table_off, std::uint32_t object_off,
                     std::uint32_t slot, std::uint32_t callee, std::uint32_t back_virtual, std::uint32_t back,
                     std::uint32_t freed) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = c.r[a0].w[0];
    const std::int16_t flags = static_cast<std::int16_t>(c.r[a1].w[0]);
    if (self == 0u) {
        c.r[v0].d[0] = self;
        g.cycles(13);
        co_return self;
    }
    li(c, v0, table);
    g.write32(object + table_off, table);
    li(c, t9, g.read32(object + object_off));
    li(c, t9, g.read32(c.r[t9].w[0] + slot));
    g.cycles(14);
    co_await g.invoke(c.r[t9].w[0], back_virtual);
    c.r[a0].d[0] = self;
    li(c, a1, 0u);
    g.cycles(3);
    co_await g.invoke(callee, back);
    c.r[v0].d[0] = static_cast<std::uint64_t>(static_cast<std::int64_t>(flags));
    g.cycles(4);
    if (flags > 0) {
        c.r[a0].d[0] = self;
        g.cycles(2);
        co_await g.invoke(0x00100400u, freed);
        g.cycles(6);
    } else {
        g.cycles(5);
    }
    c.r[v0].d[0] = self;
    co_return self;
}

Task wait_slot(Guest &g, std::uint32_t handle_off, std::uint32_t id_off, std::uint32_t slot, std::uint32_t back_start) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = c.r[a0].w[0];
    const std::uint64_t arg = c.r[a1].d[0];
    li(c, a0, c.r[28].w[0] - 28664u);
    g.cycles(8);
    co_await g.invoke(0x0031F2B0u, back_start + 0x20u);
    li(c, a0, g.read32(object + handle_off));
    c.r[a1].d[0] = arg;
    g.cycles(3);
    co_await g.invoke(0x00321AA0u, back_start + 0x2Cu);
    li(c, v0, g.read32(object + handle_off));
    li(c, v0, g.read32(c.r[v0].w[0] + 16u));
    li(c, a0, c.r[28].w[0] - 28664u);
    g.cycles(4);
    if (c.r[v0].d[0] == 0u) {
        li(c, a1, g.read32(object + id_off));
        li(c, a0, slot);
        g.cycles(3);
        co_await g.invoke(0x0010F160u, back_start + 0x48u);
        li(c, a0, slot);
        g.cycles(2);
        if (c.r[v0].d[0] == 0u) {
            g.cycles(2);
            co_await g.invoke(0x0010FF40u, back_start + 0x58u);
        }
        li(c, a0, c.r[28].w[0] - 28664u);
        g.cycles(3);
        co_await g.invoke(0x0031F260u, back_start + 0x64u);
    } else {
        g.cycles(2);
        co_await g.invoke(0x0031F260u, back_start + 0x64u);
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

Task create_child_once(Guest &g, std::uint32_t field, std::uint32_t start) {
    Cpu &c = *g.c;
    const std::uint32_t object = c.r[a0].w[0];
    const std::uint64_t kind = c.r[a1].d[0];
    const std::uint64_t first = c.r[a3].d[0];
    const std::uint64_t second = c.r[a2].d[0];
    li(c, v1, g.read32(object + field));
    if (c.r[v1].d[0] != 0u) {
        g.cycles(21);
        co_return c.r[v0].d[0];
    }
    li(c, v1, static_cast<std::uint32_t>(kind) & 0xFFFFu);
    if ((static_cast<std::uint32_t>(kind) & 0xFFFFu) == 0u) {
        g.cycles(24);
        co_return c.r[v0].d[0];
    }
    li(c, a0, 20u);
    g.cycles(18);
    co_await g.invoke(0x00100590u, start + 0x48u);
    const std::uint64_t child = c.r[v0].d[0];
    g.cycles(2);
    if (child != 0u) {
        c.r[a0].d[0] = child;
        g.cycles(2);
        co_await g.invoke(0x003291E0u, start + 0x58u);
    }
    g.write32(object + field, static_cast<std::uint32_t>(child));
    li(c, a3, static_cast<std::uint32_t>(kind) & 0xFFFFu);
    li(c, a0, g.read32(object + field));
    c.r[a1].d[0] = first;
    c.r[a2].d[0] = second;
    li(c, t0, 0u);
    g.cycles(7);
    co_await g.invoke(0x00329110u, start + 0x74u);
    g.cycles(8);
    co_return c.r[v0].d[0];
}

struct MoodColor { std::uint32_t w2, w1, t0, t1, width, stored; };

Task pick_color_timed(Guest &g, MoodColor m, std::uint32_t start) {
    Cpu &c = *g.c;
    const std::uint32_t object = c.r[a0].w[0];
    const std::uint64_t mode = c.r[a1].d[0];
    if (mode == 0xFFFFu) {
        li(c, v1, 65535u);
        li(c, v0, 0x00480000u);
        li(c, a3, 0u);
        li(c, a1, g.read32(0x00478CF0u));
        li(c, t0, 0u);
        li(c, t1, 0u);
        c.r[a2].d[0] = c.r[a1].d[0];
        g.cycles(13);
        co_await g.invoke(0x003168E0u, start + 0x8Cu);
        g.cycles(4);
    } else if (mode == 0x8001u || mode == 0x8000u || mode == 0u) {
        const std::uint32_t before = mode == 0x8001u ? 9u : mode == 0x8000u ? 11u : 13u;
        li(c, v1, 32768u);
        li(c, v0, 0x00480000u);
        li(c, t0, g.read32(sdata(c, m.w2)));
        li(c, a1, g.read32(sdata(c, m.w1)));
        li(c, a2, g.read32(sdata(c, m.t0)));
        li(c, t1, g.read32(sdata(c, m.t1)));
        li(c, a3, m.width);
        g.cycles(before + 10u);
        co_await g.invoke(0x003168E0u, start + 0x64u);
        li(c, v1, m.stored);
        g.write32(object + 212u, m.stored);
        g.cycles(7);
    } else {
        li(c, v1, 32768u);
        g.cycles(18);
    }
    co_return c.r[v0].d[0];
}

Task destroy_array(Guest &g, std::uint32_t field, std::uint32_t table, std::uint32_t table_off, std::uint32_t start) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = c.r[a0].w[0];
    const std::int16_t flags = static_cast<std::int16_t>(c.r[a1].w[0]);
    if (self == 0u) {
        c.r[v0].d[0] = self;
        g.cycles(13);
        co_return self;
    }
    li(c, a0, g.read32(object + field));
    li(c, v0, table);
    g.write32(object + table_off, table);
    g.cycles(12);
    if (c.r[a0].d[0] != 0u) {
        g.cycles(2);
        co_await g.invoke(0x00100380u, start + 0x38u);
    }
    c.r[v0].d[0] = static_cast<std::uint64_t>(static_cast<std::int64_t>(flags));
    g.cycles(4);
    if (flags > 0) {
        c.r[a0].d[0] = self;
        g.cycles(2);
        co_await g.invoke(0x00100400u, start + 0x50u);
        g.cycles(6);
    } else {
        g.cycles(5);
    }
    c.r[v0].d[0] = self;
    co_return self;
}

Task read_setting(Guest &g, bool minus_one, std::uint32_t field, bool byte, std::uint32_t start) {
    Cpu &c = *g.c;
    const std::uint32_t out = c.r[a2].w[0];
    const std::uint32_t id = c.r[a1].w[0] & 0xFFu;
    if (minus_one) {
        li(c, v0, 0xFFFFFFFFu);
        g.write32(out, 0xFFFFFFFFu);
    } else {
        g.write32(out, 0u);
    }
    li(c, a1, id);
    g.cycles(minus_one ? 11 : 10);
    co_await g.invoke(0x0030FF48u, start + (minus_one ? 0x2Cu : 0x28u));
    const std::uint32_t entry = c.r[v0].w[0];
    const bool found = c.r[v0].d[0] != 0u;
    li(c, a0, id);
    g.cycles(3);
    if (found) {
        g.cycles(2);
        co_await g.invoke(0x00310840u, start + (minus_one ? 0x40u : 0x3Cu));
        const bool match = c.r[v0].d[0] == (field == 26u ? 224u : 192u);
        li(c, v1, field == 26u ? 224u : 192u);
        li(c, v0, 0u);
        g.cycles(3);
        if (match) {
            li(c, v1, byte ? g.read8(entry + field) : g.read32(entry + field));
            li(c, v0, 1u);
            g.write32(out, c.r[v1].w[0]);
            g.cycles(3);
        }
    }
    g.cycles(6);
    co_return c.r[v0].d[0];
}

Task read_flagged_byte(Guest &g, bool minus_one, std::uint32_t field, std::uint32_t start) {
    Cpu &c = *g.c;
    const std::uint32_t out = c.r[a2].w[0];
    const std::uint32_t id = c.r[a1].w[0] & 0xFFu;
    if (minus_one) {
        li(c, v0, 0xFFFFFFFFu);
        g.write32(out, 0xFFFFFFFFu);
    } else {
        g.write32(out, 0u);
    }
    li(c, a1, id);
    g.cycles(minus_one ? 11 : 10);
    co_await g.invoke(0x0030FF48u, start + (minus_one ? 0x2Cu : 0x28u));
    const std::uint64_t entry = c.r[v0].d[0];
    li(c, a0, id);
    c.r[a1].d[0] = entry;
    g.cycles(4);
    if (entry != 0u) {
        g.cycles(2);
        co_await g.invoke(0x00310800u, start + (minus_one ? 0x44u : 0x40u));
        g.cycles(2);
        if (c.r[v0].d[0] != 0u) {
            li(c, v1, g.read8(static_cast<std::uint32_t>(entry) + field));
            li(c, v0, 1u);
            g.write32(out, c.r[v1].w[0]);
            g.cycles(9);
        } else {
            g.cycles(5);
        }
    } else {
        g.cycles(6);
    }
    co_return c.r[v0].d[0];
}

Task read_limited_byte(Guest &g, std::uint32_t field, std::uint32_t start) {
    Cpu &c = *g.c;
    const std::uint32_t out = c.r[a2].w[0];
    const std::uint32_t id = c.r[a1].w[0] & 0xFFu;
    g.write32(out, 0xFFFFFFFFu);
    li(c, a1, id);
    g.cycles(12);
    co_await g.invoke(0x0030FF48u, start + 0x30u);
    const std::uint64_t entry = c.r[v0].d[0];
    li(c, a0, id);
    c.r[a1].d[0] = entry;
    g.cycles(4);
    if (entry != 0u) {
        g.cycles(2);
        co_await g.invoke(0x00310800u, start + 0x48u);
        g.cycles(2);
        if (c.r[v0].d[0] != 0u) {
            const std::uint32_t value = g.read8(static_cast<std::uint32_t>(entry) + field);
            li(c, v1, value < 64u ? 1u : 0u);
            g.write32(out, value);
            g.cycles(4);
            if (value < 64u) {
                g.cycles(8);
            } else {
                g.write32(out, 0xFFFFFFFFu);
                g.cycles(9);
            }
            li(c, v0, 1u);
        } else {
            g.cycles(6);
        }
    } else {
        g.cycles(7);
    }
    co_return c.r[v0].d[0];
}

Task query_mode(Guest &g, std::uint32_t first_mode, std::uint32_t second_mode, std::uint32_t start) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t out = c.r[a2].w[0];
    const std::uint32_t source = c.r[a1].w[0];
    li(c, a1, first_mode);
    g.cycles(10);
    co_await g.invoke(0x0030DD88u, start + 0x28u);
    c.r[a0].d[0] = self;
    li(c, a1, second_mode);
    g.cycles(3);
    if (c.r[v0].d[0] != 0u) {
        g.cycles(2);
        co_await g.invoke(0x0030B5E0u, start + 0x3Cu);
        c.r[v1].d[0] = c.r[v0].d[0];
        li(c, v0, 1u);
        g.cycles(3);
        if (c.r[v1].d[0] == 1u) {
            g.write32(out, c.r[v1].w[0]);
            c.r[v0].d[0] = g.read32(source) == 0u ? 1u : 0u;
            g.cycles(11);
        } else {
            g.write32(out, 0u);
            li(c, v0, 0u);
            g.cycles(8);
        }
    } else {
        g.write32(out, 0u);
        li(c, v0, 0u);
        g.cycles(8);
    }
    co_return c.r[v0].d[0];
}

Task destroy_holder(Guest &g, std::uint32_t table, std::uint32_t start) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = c.r[a0].w[0];
    const std::int16_t flags = static_cast<std::int16_t>(c.r[a1].w[0]);
    if (self == 0u) {
        c.r[v0].d[0] = self;
        g.cycles(13);
        co_return self;
    }
    li(c, a0, g.read32(object + 4u));
    li(c, v0, table);
    g.write32(object, table);
    if (c.r[a0].d[0] != 0u) {
        li(c, t9, g.read32(c.r[a0].w[0]));
        li(c, t9, g.read32(c.r[t9].w[0] + 8u));
        li(c, a1, 1u);
        g.cycles(18);
        co_await g.invoke(c.r[t9].w[0], start + 0x48u);
    } else {
        g.cycles(12);
    }
    c.r[a0].d[0] = self;
    li(c, a1, 0u);
    g.cycles(3);
    co_await g.invoke(0x00322DA0u, start + 0x54u);
    c.r[v0].d[0] = static_cast<std::uint64_t>(static_cast<std::int64_t>(flags));
    g.cycles(4);
    if (flags > 0) {
        c.r[a0].d[0] = self;
        g.cycles(2);
        co_await g.invoke(0x00100400u, start + 0x6Cu);
        g.cycles(6);
    } else {
        g.cycles(5);
    }
    c.r[v0].d[0] = self;
    co_return self;
}

Task destroy_loaded(Guest &g, std::uint32_t table_a, std::uint32_t table_b, std::uint32_t loaded, std::uint32_t data,
                    std::uint32_t start) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = c.r[a0].w[0];
    const std::int16_t flags = static_cast<std::int16_t>(c.r[a1].w[0]);
    if (self == 0u) {
        c.r[v0].d[0] = self;
        g.cycles(13);
        co_return self;
    }
    li(c, v0, table_a);
    li(c, v1, table_b);
    g.write32(object + 12u, table_a);
    c.r[v0].d[0] = g.read8(object + loaded);
    g.write32(object + 8u, table_b);
    const bool is_loaded = c.r[v0].d[0] != 0u;
    std::uint32_t pointer = 0;
    if (is_loaded) {
        li(c, v0, g.read32(object + data));
        pointer = c.r[v0].w[0];
    }
    if (pointer != 0u) {
        li(c, a0, pointer - 16u);
        g.cycles(20);
        co_await g.invoke(0x00100380u, start + 0x50u);
        li(c, a0, object + 16u);
        li(c, a1, 0xFFFFFFFFu);
        g.cycles(3);
    } else {
        li(c, a0, object + 16u);
        li(c, a1, 0xFFFFFFFFu);
        g.cycles(is_loaded ? 20 : 18);
    }
    co_await g.invoke(0x00321F10u, start + 0x5Cu);
    c.r[a0].d[0] = self;
    li(c, a1, 0u);
    g.cycles(3);
    co_await g.invoke(0x00323F50u, start + 0x68u);
    c.r[v0].d[0] = static_cast<std::uint64_t>(static_cast<std::int64_t>(flags));
    g.cycles(4);
    if (flags > 0) {
        c.r[a0].d[0] = self;
        g.cycles(2);
        co_await g.invoke(0x00100400u, start + 0x80u);
        g.cycles(6);
    } else {
        g.cycles(5);
    }
    c.r[v0].d[0] = self;
    co_return self;
}

Task construct_quad(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = c.r[a0].w[0];
    const std::uint32_t first = c.r[a1].w[0];
    const std::uint32_t second = c.r[a2].w[0];
    const std::uint32_t third = c.r[a3].w[0];
    g.cycles(11);
    co_await g.invoke(0x00322DF0u, 0x0032702Cu);
    g.write32(object + 8u, first);
    li(c, v0, 0x004CC818u);
    g.write32(object + 12u, second);
    g.write32(object, 0x004CC818u);
    c.r[v0].d[0] = self;
    g.write32(object + 16u, third);
    g.write32(object + 4u, 0u);
    g.cycles(15);
    co_return self;
}

Task destroy_scene_node(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = c.r[a0].w[0];
    const std::int16_t flags = static_cast<std::int16_t>(c.r[a1].w[0]);
    if (self == 0u) {
        c.r[v0].d[0] = self;
        g.cycles(13);
        co_return self;
    }
    li(c, a1, 0u);
    li(c, v0, 0x004B9A60u);
    g.write32(object + 144u, 0x004B9A60u);
    g.cycles(12);
    co_await g.invoke(0x002B7430u, 0x00140020u);
    c.r[a0].d[0] = self;
    li(c, a1, 0u);
    g.cycles(3);
    co_await g.invoke(0x002B7570u, 0x0014002Cu);
    c.r[v0].d[0] = static_cast<std::uint64_t>(static_cast<std::int64_t>(flags));
    g.cycles(4);
    if (flags > 0) {
        c.r[a0].d[0] = self;
        g.cycles(2);
        co_await g.invoke(0x00100400u, 0x00140044u);
    }
    g.cycles(6);
    c.r[v0].d[0] = self;
    co_return self;
}

Task combine_three(Guest &g, std::uint32_t test, bool any, std::uint32_t start) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t channels = c.r[a0].w[0] + 8044u;
    li(c, a1, g.read32(channels + 24u));
    g.cycles(10);
    co_await g.invoke(test, start + 0x28u);
    c.r[a0].d[0] = self;
    li(c, a1, g.read32(channels + 20u));
    std::uint64_t result = c.r[v0].d[0];
    g.cycles(4);
    co_await g.invoke(test, start + 0x38u);
    c.r[a0].d[0] = self;
    li(c, a1, g.read32(channels + 28u));
    const std::uint64_t middle = c.r[v0].d[0];
    g.cycles(5);
    co_await g.invoke(test, start + 0x4Cu);
    result = any ? (result | middle) : (result & middle);
    c.r[v0].d[0] = any ? (result | c.r[v0].d[0]) : (result & c.r[v0].d[0]);
    g.cycles(8);
    co_return c.r[v0].d[0];
}

Task open_resource(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = c.r[a0].w[0];
    g.cycles(5);
    co_await g.invoke(0x00309908u, 0x002FA1C4u);
    std::uint64_t handle = 0;
    li(c, v1, 1u);
    if (c.r[v0].d[0] == 1u) {
        g.cycles(5);
        co_await g.invoke(0x002FA220u, 0x002FA1F0u);
        handle = c.r[v0].d[0];
        g.cycles(3);
    } else {
        li(c, a2, g.read32(object + 20u));
        li(c, a0, g.read32(object + 12u));
        li(c, a1, g.read32(object + 24u));
        g.cycles(7);
        co_await g.invoke(0x002CB708u, 0x002FA1E0u);
        handle = c.r[v0].d[0];
        g.cycles(4);
    }
    li(c, v0, 0u);
    if (handle != 0u) {
        c.r[a0].d[0] = handle;
        li(c, a1, 0u);
        g.cycles(3);
        co_await g.invoke(0x002CD928u, 0x002FA208u);
        c.r[v0].d[0] = handle;
        g.cycles(5);
    } else {
        g.cycles(4);
    }
    co_return c.r[v0].d[0];
}

Task start_entry(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = c.r[a0].w[0];
    const std::uint32_t index = c.r[a1].w[0];
    const std::uint32_t offset = ((index * 8u - index) * 4u + index) * 4u;
    const std::uint32_t entry = object + 4872u + offset;
    li(c, v0, offset);
    li(c, a1, 0u);
    c.r[a3].d[0] = c.r[a2].d[0];
    li(c, t0, entry);
    li(c, v1, g.read32(entry + 4u));
    li(c, a2, 12u);
    if (c.r[v1].d[0] == 0u) {
        li(c, a1, g.read32(entry + 76u));
        li(c, t0, 0u);
        g.cycles(19);
        co_await g.invoke(0x0030DCD8u, 0x002FC3A4u);
        c.r[a1].d[0] = c.r[v0].d[0];
        g.cycles(8);
    } else {
        g.cycles(23);
    }
    li(c, v1, 1u);
    g.write32(object + 68u, 1u);
    c.r[v0].d[0] = c.r[a1].d[0];
    co_return c.r[v0].d[0];
}

Task pick_stage(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = c.r[a0].w[0];
    g.cycles(5);
    co_await g.invoke(0x00308D90u, 0x003087DCu);
    c.r[a0].d[0] = self;
    if (c.r[v0].d[0] != 0u) {
        li(c, v0, g.read32(object + 72u));
        g.cycles(8);
        co_return c.r[v0].d[0];
    }
    g.cycles(4);
    co_await g.invoke(0x003088A8u, 0x003087ECu);
    if (c.r[v0].d[0] != 0u) {
        li(c, v0, g.read32(object + 72u));
        g.cycles(8);
        co_return c.r[v0].d[0];
    }
    li(c, a1, g.read32(object + 76u));
    li(c, a0, g.read32(object + 72u));
    const std::int32_t level = static_cast<std::int32_t>(c.r[a1].w[0]);
    if (level < 2) {
        li(c, v0, 1u);
        li(c, v1, level < 5 ? 1u : 0u);
        c.r[v0].d[0] = c.r[a0].d[0];
        g.cycles(11);
    } else if (level < 5) {
        li(c, v1, 1u);
        c.r[v0].d[0] = c.r[a0].d[0];
        g.cycles(12);
    } else {
        li(c, v1, 6u);
        c.r[v0].d[0] = c.r[a1].d[0] ^ 6u;
        if (c.r[v0].d[0] == 0u) c.r[a0].d[0] = c.r[v1].d[0];
        c.r[v0].d[0] = c.r[a0].d[0];
        g.cycles(16);
    }
    co_return c.r[v0].d[0];
}

Task add_progress(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t block = c.r[a0].w[0] + 3368u;
    g.cycles(7);
    co_await g.invoke(0x0030BE68u, 0x0030BE14u);
    c.r[a0].d[0] = self;
    li(c, a1, block);
    if (c.r[v0].d[0] != 0u) {
        li(c, v0, g.read32(block + 680u));
        li(c, v1, g.read32(block + 684u));
        li(c, v0, c.r[v0].w[0] + c.r[v1].w[0]);
        g.write32(block + 680u, c.r[v0].w[0]);
        g.cycles(9);
    } else {
        g.cycles(5);
    }
    co_await g.invoke(0x0030BEA0u, 0x0030BE38u);
    g.cycles(2);
    if (c.r[v0].d[0] != 0u) {
        li(c, v0, g.read32(block + 716u));
        li(c, v1, g.read32(block + 684u));
        li(c, v0, c.r[v0].w[0] + c.r[v1].w[0]);
        g.write32(block + 716u, c.r[v0].w[0]);
        g.cycles(9);
    } else {
        g.cycles(4);
    }
    co_return c.r[v0].d[0];
}

Task release_group(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = c.r[a0].w[0];
    li(c, a0, g.read32(c.r[28].w[0] - 28656u));
    c.r[a1].d[0] = self;
    g.cycles(7);
    co_await g.invoke(0x0031FB60u, 0x003211ECu);
    c.r[a1].d[0] = self;
    if (self != 0u) li(c, a1, object + 4u);
    li(c, a0, g.read32(c.r[28].w[0] - 28656u));
    g.cycles(self != 0u ? 5 : 4);
    co_await g.invoke(0x0031F8A0u, 0x00321200u);
    c.r[a1].d[0] = self;
    if (self != 0u) li(c, a1, object + 8u);
    li(c, a0, g.read32(c.r[28].w[0] - 28656u));
    g.cycles(self != 0u ? 5 : 4);
    co_await g.invoke(0x0031F5B0u, 0x00321214u);
    std::uint64_t last = self;
    if (self != 0u) last = static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(object + 12u)));
    li(c, a0, g.read32(c.r[28].w[0] - 28656u));
    c.r[a1].d[0] = last;
    g.cycles(self != 0u ? 6 : 5);
    co_await g.invoke(0x0031F2F0u, 0x0032122Cu);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

Task destroy_317200(Guest &g) { return destroy_virtual(g, 0x004CBEB0u, 4u, 4u, 20u, 0x00316FC0u, 0x00317238u, 0x00317244u, 0x0031725Cu); }
Task destroy_319480(Guest &g) { return destroy_virtual(g, 0x004CBFE0u, 0u, 0u, 12u, 0x00322520u, 0x003194B8u, 0x003194C4u, 0x003194DCu); }
Task destroy_32e5d0(Guest &g) { return destroy_virtual(g, 0x004CD040u, 144u, 144u, 28u, 0x00318FC0u, 0x0032E608u, 0x0032E614u, 0x0032E62Cu); }
Task release_31f2f0(Guest &g) { return wait_slot(g, 260u, 256u, 1u, 0x0031F2F0u); }
Task release_31f8a0(Guest &g) { return wait_slot(g, 196u, 192u, 3u, 0x0031F8A0u); }
Task release_31fb60(Guest &g) { return wait_slot(g, 164u, 160u, 2u, 0x0031FB60u); }
Task create_child_152e90(Guest &g) { return create_child_once(g, 8u, 0x00152E90u); }
Task create_child_152f30(Guest &g) { return create_child_once(g, 4u, 0x00152F30u); }
Task create_child_152fd0(Guest &g) { return create_child_once(g, 0u, 0x00152FD0u); }
Task colors_timed_32cb30(Guest &g) { return pick_color_timed(g, {0x004EE1A4u, 0x00478D80u, 0x00478F40u, 0x00478C70u, 46u, 241u}, 0x0032CB30u); }
Task colors_timed_32d550(Guest &g) { return pick_color_timed(g, {0x004EE1BCu, 0x00478D98u, 0x00478F70u, 0x00478CA0u, 54u, 225u}, 0x0032D550u); }
Task colors_timed_32dbf0(Guest &g) { return pick_color_timed(g, {0x004EE1B8u, 0x00478D98u, 0x00478F68u, 0x00478C98u, 54u, 225u}, 0x0032DBF0u); }
Task destroy_array_31ec20(Guest &g) { return destroy_array(g, 8u, 0x004CC460u, 52u, 0x0031EC20u); }
Task destroy_array_321f10(Guest &g) { return destroy_array(g, 0u, 0x004CC668u, 16u, 0x00321F10u); }
Task setting_30ffa0(Guest &g) { return read_setting(g, true, 25u, true, 0x0030FFA0u); }
Task setting_310170(Guest &g) { return read_setting(g, true, 26u, true, 0x00310170u); }
Task setting_310090(Guest &g) { return read_setting(g, false, 27u, true, 0x00310090u); }
Task setting_310100(Guest &g) { return read_setting(g, false, 28u, false, 0x00310100u); }
Task flagged_310378(Guest &g) { return read_flagged_byte(g, true, 33u, 0x00310378u); }
Task flagged_3103e8(Guest &g) { return read_flagged_byte(g, true, 34u, 0x003103E8u); }
Task flagged_310540(Guest &g) { return read_flagged_byte(g, false, 36u, 0x00310540u); }
Task limited_3105b0(Guest &g) { return read_limited_byte(g, 37u, 0x003105B0u); }
Task limited_310638(Guest &g) { return read_limited_byte(g, 38u, 0x00310638u); }
Task mode_30a9e0(Guest &g) { return query_mode(g, 3u, 6u, 0x0030A9E0u); }
Task mode_30aa60(Guest &g) { return query_mode(g, 2u, 5u, 0x0030AA60u); }
Task destroy_holder_3213e0(Guest &g) { return destroy_holder(g, 0x004CC620u, 0x003213E0u); }
Task destroy_holder_322520(Guest &g) { return destroy_holder(g, 0x004BD750u, 0x00322520u); }
Task destroy_loaded_31ca80(Guest &g) { return destroy_loaded(g, 0x004CC274u, 0x004CC260u, 54u, 48u, 0x0031CA80u); }
Task destroy_loaded_31d000(Guest &g) { return destroy_loaded(g, 0x004CC2B4u, 0x004CC2A0u, 50u, 44u, 0x0031D000u); }
Task construct_327000(Guest &g) { return construct_quad(g); }
Task destroy_13fff0(Guest &g) { return destroy_scene_node(g); }
Task combine_2ffbe8(Guest &g) { return combine_three(g, 0x002FC428u, false, 0x002FFBE8u); }
Task combine_2fff50(Guest &g) { return combine_three(g, 0x002FC3E8u, true, 0x002FFF50u); }
Task open_2fa1b0(Guest &g) { return open_resource(g); }
Task entry_2fc358(Guest &g) { return start_entry(g); }
Task stage_3087c8(Guest &g) { return pick_stage(g); }
Task progress_30bdf8(Guest &g) { return add_progress(g); }
Task release_group_3211d0(Guest &g) { return release_group(g); }

// lote l104.

// FUN_0014DC70: destructor: tablas, metodo 12 de +276, FUN_0031C500 sobre +32 con -1, vacia la lista de +4 (FUN_00321DF0) y, si a1 no es 0,
// el metodo 12 del miembro +280; si a1 (16 bits) es positivo libera el objeto (FUN_00100400). Devuelve a0.
Task FUN_0014DC70(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self64 = c.r[a0].d[0];
    const std::uint32_t self = c.r[a0].w[0];
    g.cycles(7);
    const bool nulo = self64 == 0;
    const std::uint64_t modo = c.r[a1].d[0];
    if (nulo) {
        g.cycles(2);
        c.r[v0].d[0] = self64;
        g.cycles(5);
        co_return c.r[v0].d[0];
    }
    li(c, v0, 0x004C0000u);
    li(c, a1, 0x004C0000u);
    li(c, v0, c.r[v0].w[0] - 23408u);
    li(c, a1, c.r[a1].w[0] - 23336u);
    g.write32(self + 276u, c.r[v0].w[0]);
    li(c, v1, g.read32(self + 256u));
    li(c, v0, self + 280u);
    g.write32(c.r[v1].w[0] + 16u, c.r[a1].w[0]);
    li(c, v1, g.read32(self + 256u));
    li(c, v0, c.r[v0].w[0] - c.r[v1].w[0]);
    g.write32(c.r[v1].w[0] + 20u, c.r[v0].w[0]);
    const std::uint32_t metodo = g.read32(g.read32(c.r[a0].w[0] + 276u) + 12u);
    g.cycles(15);
    co_await g.invoke(metodo, 0x0014DCC8u);
    g.cycles(2);
    li(c, a0, self + 32u);
    g.cycles(3);
    li(c, a1, 0u - 1u);
    co_await g.invoke(0x0031C500u, 0x0014DCDCu);
    g.cycles(2);
    li(c, a0, self + 4u);
    g.cycles(3);
    c.r[a1].d[0] = 0;
    co_await g.invoke(0x00321DF0u, 0x0014DCF0u);
    g.cycles(2);
    g.cycles(2);
    if (modo != 0) {
        g.cycles(2);
        li(c, a0, self + 280u);
        co_await g.loop(0x0014DCF8u);
        g.cycles(2);
        if (c.r[a0].d[0] != 0) {
            li(c, v0, 0x004C0000u);
            li(c, v0, c.r[v0].w[0] - 26128u);
            g.write32(self + 296u, c.r[v0].w[0]);
            const std::uint32_t soltar = g.read32(g.read32(c.r[a0].w[0] + 16u) + 12u);
            g.cycles(7);
            co_await g.invoke(soltar, 0x0014DD1Cu);
        }
    } else {
        co_await g.loop(0x0014DD1Cu);
    }
    c.r[v0].d[0] = modo << 48;
    c.r[v0].d[0] = static_cast<std::uint64_t>(c.r[v0].sd[0] >> 48);
    g.cycles(4);
    if (c.r[v0].sd[0] > 0) {
        g.cycles(2);
        c.r[a0].d[0] = self64;
        co_await g.invoke(0x00100400u, 0x0014DD34u);
    }
    g.cycles(2);
    c.r[v0].d[0] = self64;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_0014F5C0: si el byte 8 de [a0+256] es 0, llama al metodo 24 de +432 sobre +288 y, para cada uno de los [a0+264] objetos de [a0+272] no
// nulos, FUN_001507E0, FUN_00150840, FUN_00150810 y su metodo 24, todos con a1.
Task FUN_0014F5C0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = c.r[a0].w[0];
    li(c, v1, g.read32(self + 256u));
    c.r[v1].d[0] = g.read8(c.r[v1].w[0] + 8u);
    g.cycles(11);
    const bool oculto = c.r[v1].d[0] != 0;
    const std::uint64_t dato = c.r[a1].d[0];
    if (!oculto) {
        const std::uint32_t metodo = g.read32(g.read32(self + 432u) + 24u);
        g.cycles(4);
        li(c, a0, self + 288u);
        co_await g.invoke(metodo, 0x0014F5FCu);
        c.r[v1].d[0] = g.read16(self + 264u);
        const bool hay = 0ll < c.r[v1].sd[0];
        g.cycles(4);
        std::uint64_t i = 0;
        if (hay) {
            for (bool again = true; again;) {
                li(c, v1, g.read32(self + 272u));
                c.r[a0].d[0] = i & 65535ull;
                const std::uint32_t paso = c.r[a0].w[0] << 2;
                li(c, v1, c.r[v1].w[0] + paso);
                li(c, a0, g.read32(c.r[v1].w[0]));
                g.cycles(7);
                if (c.r[a0].d[0] != 0) {
                    g.cycles(2);
                    c.r[a1].d[0] = dato;
                    co_await g.invoke(0x001507E0u, 0x0014F630u);
                    li(c, v0, g.read32(self + 272u));
                    li(c, v0, c.r[v0].w[0] + paso);
                    li(c, a0, g.read32(c.r[v0].w[0]));
                    g.cycles(5);
                    c.r[a1].d[0] = dato;
                    co_await g.invoke(0x00150840u, 0x0014F644u);
                    li(c, v0, g.read32(self + 272u));
                    li(c, v0, c.r[v0].w[0] + paso);
                    li(c, a0, g.read32(c.r[v0].w[0]));
                    g.cycles(5);
                    c.r[a1].d[0] = dato;
                    co_await g.invoke(0x00150810u, 0x0014F658u);
                    li(c, v0, g.read32(self + 272u));
                    li(c, v0, c.r[v0].w[0] + paso);
                    li(c, a0, g.read32(c.r[v0].w[0]));
                    const std::uint32_t dibujar = g.read32(g.read32(c.r[a0].w[0]) + 24u);
                    g.cycles(7);
                    c.r[a1].d[0] = dato;
                    co_await g.invoke(dibujar, 0x0014F674u);
                    g.cycles(1);
                }
                li(c, v1, static_cast<std::uint32_t>(i) + 1u);
                i = c.r[v1].d[0] & 65535ull;
                c.r[v1].d[0] = g.read16(self + 264u);
                c.r[v1].d[0] = static_cast<std::int64_t>(i) < c.r[v1].sd[0] ? 1ull : 0ull;
                g.cycles(6);
                again = c.r[v1].d[0] != 0;
                if (again) co_await g.loop(0x0014F60Cu);  // salto hacia atras del original
            }
        }
    }
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_001500E0: constructor: si a1 (16 bits) no es 0 prepara +880 con FUN_0013EF40; FUN_00151450, FUN_00319160, FUN_00152880, tablas y
// campos, y FUN_0032E4B0. Devuelve a0.
Task FUN_001500E0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t forma = c.r[a1].d[0];
    c.r[v0].d[0] = forma << 48;
    c.r[v0].d[0] = static_cast<std::uint64_t>(c.r[v0].sd[0] >> 48);
    g.cycles(9);
    const bool preparar = c.r[v0].d[0] != 0;
    const std::uint64_t self64 = c.r[a0].d[0];
    const std::uint32_t self = c.r[a0].w[0];
    if (preparar) {
        li(c, a0, self + 880u);
        g.cycles(3);
        g.write32(self + 256u, c.r[a0].w[0]);
        co_await g.invoke(0x0013EF40u, 0x001501ACu);
        g.cycles(2);
        c.r[a0].d[0] = self64;
        co_await g.loop(0x00150108u);  // salto hacia atras del original
    } else {
        c.r[a0].d[0] = self64;
        g.cycles(1);
    }
    g.cycles(2);
    c.r[a1].d[0] = 0;
    co_await g.invoke(0x00151450u, 0x00150110u);
    li(c, a0, self + 288u);
    g.cycles(3);
    li(c, a1, 1u);
    co_await g.invoke(0x00319160u, 0x0015011Cu);
    g.cycles(2);
    li(c, a0, self + 704u);
    co_await g.invoke(0x00152880u, 0x00150124u);
    li(c, v0, 0x004C0000u);
    li(c, t2, 0x004C0000u);
    li(c, v0, c.r[v0].w[0] - 23600u);
    li(c, t0, 0x004C0000u);
    g.write32(self + 276u, c.r[v0].w[0]);
    li(c, a3, 0x004C0000u);
    li(c, t1, g.read32(self + 256u));
    li(c, t2, c.r[t2].w[0] - 23472u);
    li(c, t0, c.r[t0].w[0] - 23528u);
    li(c, a3, c.r[a3].w[0] - 23496u);
    li(c, a2, self + 880u);
    li(c, v1, 0x3F800000u);
    li(c, v0, 1u);
    li(c, a0, self + 288u);
    li(c, a1, self + 32u);
    g.write32(c.r[t1].w[0] + 16u, c.r[t2].w[0]);
    g.write32(self + 432u, c.r[t0].w[0]);
    g.write32(self + 760u, c.r[a3].w[0]);
    li(c, a3, g.read32(self + 256u));
    li(c, a2, c.r[a2].w[0] - c.r[a3].w[0]);
    g.write32(c.r[a3].w[0] + 20u, c.r[a2].w[0]);
    g.write32(self + 848u, 0u);
    g.write32(self + 852u, 0u);
    g.write32(self + 856u, 0u);
    g.write32(self + 860u, c.r[v1].w[0]);
    g.write32(self + 868u, 0u);
    g.write8(self + 872u, c.r[v0].w[0]);
    g.cycles(29);
    g.write32(self + 876u, 0u);
    co_await g.invoke(0x0032E4B0u, 0x00150198u);
    g.cycles(2);
    c.r[v0].d[0] = self64;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_003247F0: si [gp-28648] esta vacio crea el objeto de 112 bytes (FUN_00100590, FUN_003257C0, FUN_00321E50, FUN_00105C30), lo pasa a
// FUN_0031F630 y lo guarda; devuelve el objeto, o 0 si ya habia uno.
Task FUN_003247F0(Guest &g) {
    Cpu &c = *g.c;
    li(c, v0, g.read32(c.r[gp].w[0] - 28648u));
    g.cycles(7);
    const bool vacio = c.r[v0].d[0] == 0;
    li(c, a0, 112u);
    if (!vacio) {
        g.cycles(2);
        c.r[v0].d[0] = 0;
    } else {
        g.cycles(2);
        co_await g.invoke(0x00100590u, 0x0032481Cu);
        g.cycles(2);
        const std::uint64_t objeto = c.r[v0].d[0];
        const std::uint32_t base = c.r[v0].w[0];
        if (objeto == 0) {
            g.write32(c.r[gp].w[0] - 28648u, base);
            g.cycles(1);
            g.cycles(2);
            c.r[v0].d[0] = objeto;
            g.cycles(5);
            co_return c.r[v0].d[0];
        }
        c.r[a0].d[0] = objeto;
        g.cycles(3);
        li(c, a1, 64u);
        co_await g.invoke(0x003257C0u, 0x0032483Cu);
        li(c, v0, 0x004D0000u);
        li(c, v1, 0x004D0000u);
        li(c, v0, c.r[v0].w[0] - 14832u);
        const std::uint32_t lista = base + 68u;
        g.write32(base + 64u, c.r[v0].w[0]);
        li(c, v1, c.r[v1].w[0] - 14528u);
        li(c, v0, 0x004D0000u);
        g.write32(base + 52u, c.r[v1].w[0]);
        li(c, v0, c.r[v0].w[0] - 14516u);
        li(c, a0, lista + 12u);
        g.write32(base + 64u, c.r[v0].w[0]);
        li(c, a1, 64u);
        g.write32(base + 68u, c.r[a0].w[0]);
        li(c, a2, 4u);
        g.cycles(16);
        g.write32(base + 76u, c.r[a0].w[0]);
        co_await g.invoke(0x00321E50u, 0x0032487Cu);
        g.write32(lista + 4u, 0u);
        li(c, a0, 1u);
        g.cycles(4);
        g.write16(base + 110u, 0u);
        co_await g.invoke(0x00105C30u, 0x0032488Cu);
        g.write32(base + 104u, c.r[v0].w[0]);
        c.r[v1].d[0] = 64ull;
        li(c, a2, g.read32(base + 104u));
        li(c, v0, 0u - 65u);
        c.r[a1].d[0] = objeto;
        li(c, a0, g.read32(c.r[a2].w[0]));
        c.r[v0].d[0] = c.r[a0].d[0] & c.r[v0].d[0];
        c.r[v0].d[0] |= c.r[v1].d[0];
        g.cycles(10);
        const bool nulo = objeto == 0;
        g.write32(c.r[a2].w[0], c.r[v0].w[0]);
        if (!nulo) {
            li(c, a1, base + 64u);
            g.cycles(1);
        }
        li(c, a0, g.read32(c.r[gp].w[0] - 28656u));
        g.cycles(3);
        c.r[a2].d[0] = 0;
        co_await g.invoke(0x0031F630u, 0x003248C4u);
        g.cycles(2);
        g.write32(c.r[gp].w[0] - 28648u, base);
        co_await g.loop(0x00324828u);
        g.cycles(2);
        c.r[v0].d[0] = objeto;
        g.cycles(5);
        co_return c.r[v0].d[0];
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// lote l105.

// FUN_0014D7B0: inicia un par de objetos: si a1 y a2 no son 0 crea en +0 uno de 28 bytes (FUN_00326920); si t0 no es 0 crea en +4 uno de 24
// bytes (FUN_00326770); +8 = -1.
Task FUN_0014D7B0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t primero = c.r[a1].d[0];
    const std::uint64_t segundo = c.r[a2].d[0];
    const std::uint64_t tercero = c.r[a3].d[0];
    const std::uint64_t cuarto = c.r[t0].d[0];
    g.cycles(14);
    const bool sin = primero == 0;
    const std::uint32_t self = c.r[a0].w[0];
    std::uint64_t creado = c.r[s1].d[0];
    if (!sin) {
        g.cycles(2);
        if (segundo != 0) {
            g.cycles(2);
            li(c, a0, 28u);
            co_await g.invoke(0x00100590u, 0x0014D7F8u);
            g.cycles(2);
            const bool sin_memoria = c.r[v0].d[0] == 0;
            creado = c.r[v0].d[0];
            if (!sin_memoria) {
                li(c, a3, 27u);
                li(c, v0, 19u);
                c.r[a1].d[0] = primero;
                c.r[a2].d[0] = segundo;
                if (tercero == 0) c.r[a3].d[0] = c.r[v0].d[0];
                c.r[a0].d[0] = creado;
                g.cycles(8);
                c.r[t0].d[0] = 0;
                co_await g.invoke(0x00326920u, 0x0014D820u);
            }
            g.write32(self, static_cast<std::uint32_t>(creado));
            g.cycles(1);
        }
    }
    g.cycles(2);
    if (cuarto == 0) {
        li(c, v1, 0u - 1u);
        g.cycles(3);
        g.write32(self + 8u, c.r[v1].w[0]);
        g.cycles(9);
        co_return c.r[v0].d[0];
    }
    g.cycles(2);
    li(c, a0, 24u);
    co_await g.invoke(0x00100590u, 0x0014D840u);
    g.cycles(2);
    const bool hay = c.r[v0].d[0] != 0;
    creado = c.r[v0].d[0];
    if (hay) {
        c.r[a0].d[0] = creado;
        li(c, a1, 1u);
        c.r[a2].d[0] = 0;
        c.r[a3].d[0] = 0;
        g.cycles(6);
        c.r[t0].d[0] = 0;
        co_await g.invoke(0x00326770u, 0x0014D868u);
        g.cycles(2);
        co_await g.loop(0x0014D848u);
    }
    g.cycles(2);
    g.write32(self + 4u, static_cast<std::uint32_t>(creado));
    co_await g.loop(0x0014D82Cu);
    li(c, v1, 0u - 1u);
    g.cycles(3);
    g.write32(self + 8u, c.r[v1].w[0]);
    g.cycles(9);
    co_return c.r[v0].d[0];
}

// FUN_00152760: guarda a2 en +60, llama a FUN_00321C40 con cada uno de los a1 (16 bits) bloques de 272 bytes de a2 y pone +64..+128 en 0.
Task FUN_00152760(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = c.r[a0].w[0];
    const std::uint64_t bloques = c.r[a2].d[0];
    std::uint64_t i = 0;
    const std::uint64_t total = c.r[a1].d[0] & 65535ull;
    c.r[v1].d[0] = 0ll < static_cast<std::int64_t>(total) ? 1ull : 0ull;
    g.cycles(13);
    const bool hay = c.r[v1].d[0] != 0;
    g.write32(self + 60u, static_cast<std::uint32_t>(bloques));
    if (hay) {
        for (bool again = true; again;) {
            li(c, a0, g.read32(self));
            c.r[v1].d[0] = i & 65535ull;
            li(c, v0, c.r[v1].w[0] << 4);
            li(c, v0, c.r[v0].w[0] + c.r[v1].w[0]);
            li(c, v0, c.r[v0].w[0] << 4);
            li(c, a2, g.read32(c.r[a0].w[0] + 16u));
            g.cycles(8);
            li(c, a1, static_cast<std::uint32_t>(bloques) + c.r[v0].w[0]);
            co_await g.invoke(0x00321C40u, 0x001527FCu);
            li(c, v1, static_cast<std::uint32_t>(i) + 1u);
            i = c.r[v1].d[0] & 65535ull;
            c.r[v1].d[0] = static_cast<std::int64_t>(i) < static_cast<std::int64_t>(total) ? 1ull : 0ull;
            g.cycles(5);
            again = c.r[v1].d[0] != 0;
            if (again) co_await g.loop(0x001527DCu);  // salto hacia atras del original
        }
        g.cycles(2);
        g.write32(self + 64u, 0u);
        co_await g.loop(0x00152798u);
    } else {
        g.write32(self + 64u, 0u);
        g.cycles(1);
    }
    for (std::uint32_t campo = 68u; campo <= 124u; campo += 4u) g.write32(self + campo, 0u);
    g.cycles(17);
    g.write8(self + 128u, 0u);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_00326ED0: une el tramo a1 al tramo a0 de una lista: si es el mismo (+12, +8) hace AND de las banderas +16 y copia +4; si es contiguo y
// tiene las mismas banderas suma +8 y copia +4; en esos casos destruye a1 (metodo 8) si no es nulo. Si no, lo enlaza en +4 de a0.
Task FUN_00326ED0(Guest &g) {
    Cpu &c = *g.c;
    li(c, t1, g.read32(c.r[a1].w[0] + 12u));
    li(c, t0, g.read32(c.r[a0].w[0] + 12u));
    g.cycles(6);
    if (c.r[t0].d[0] == c.r[t1].d[0]) {
        li(c, a2, g.read32(c.r[a0].w[0] + 8u));
        li(c, v1, g.read32(c.r[a1].w[0] + 8u));
        g.cycles(4);
        if (c.r[a2].d[0] != c.r[v1].d[0]) {
            co_await g.loop(0x00326EE8u);
        } else {
            li(c, a3, g.read32(c.r[a1].w[0] + 16u));
            li(c, v1, g.read32(c.r[a1].w[0] + 4u));
            li(c, a2, g.read32(c.r[a0].w[0] + 16u));
            g.write32(c.r[a0].w[0] + 4u, c.r[v1].w[0]);
            c.r[a2].d[0] &= c.r[a3].d[0];
            g.write32(c.r[a1].w[0] + 4u, 0u);
            g.cycles(8);
            const bool nulo = c.r[a1].d[0] == 0;
            g.write32(c.r[a0].w[0] + 16u, c.r[a2].w[0]);
            if (nulo) {
                g.cycles(1);
                g.cycles(2);
                co_return c.r[v0].d[0];
            }
            const std::uint32_t tabla = g.read32(c.r[a1].w[0]);
            c.r[a0].d[0] = c.r[a1].d[0];
            const std::uint32_t metodo = g.read32(tabla + 8u);
            g.cycles(5);
            li(c, a1, 1u);
            co_await g.invoke(metodo, 0x00326F84u);
            g.cycles(2);
            co_await g.loop(0x00326F38u);
            g.cycles(2);
            g.cycles(2);
            co_return c.r[v0].d[0];
        }
    }
    li(c, a3, g.read32(c.r[a0].w[0] + 8u));
    li(c, v1, c.r[t0].w[0] + c.r[a3].w[0]);
    g.cycles(4);
    if (c.r[v1].d[0] == c.r[t1].d[0]) {
        li(c, a2, g.read32(c.r[a0].w[0] + 16u));
        li(c, v1, g.read32(c.r[a1].w[0] + 16u));
        g.cycles(4);
        if (c.r[a2].d[0] == c.r[v1].d[0]) {
            li(c, a2, g.read32(c.r[a1].w[0] + 8u));
            li(c, v1, g.read32(c.r[a1].w[0] + 4u));
            li(c, a2, c.r[a3].w[0] + c.r[a2].w[0]);
            g.write32(c.r[a0].w[0] + 8u, c.r[a2].w[0]);
            g.write32(c.r[a0].w[0] + 4u, c.r[v1].w[0]);
            g.cycles(7);
            const bool nulo = c.r[a1].d[0] == 0;
            g.write32(c.r[a1].w[0] + 4u, 0u);
            if (nulo) {
                g.cycles(1);
                g.cycles(2);
                co_return c.r[v0].d[0];
            }
            const std::uint32_t tabla = g.read32(c.r[a1].w[0]);
            c.r[a0].d[0] = c.r[a1].d[0];
            const std::uint32_t metodo = g.read32(tabla + 8u);
            g.cycles(5);
            li(c, a1, 1u);
            co_await g.invoke(metodo, 0x00326F38u);
            g.cycles(2);
            g.cycles(2);
            co_return c.r[v0].d[0];
        }
    }
    g.cycles(2);
    g.write32(c.r[a0].w[0] + 4u, c.r[a1].w[0]);
    co_await g.loop(0x00326F38u);
    g.cycles(2);
    g.cycles(2);
    co_return c.r[v0].d[0];
}

// FUN_0031A1B0: destructor: tabla en +144, borra los elementos de la lista +208 (FUN_00321B90: FUN_00321DF0 sobre +4 y FUN_00100400), la
// vacia, FUN_00318FC0 y, si a1 (16 bits) es positivo, libera el objeto. Devuelve a0.
Task FUN_0031A1B0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self64 = c.r[a0].d[0];
    const std::uint32_t self = c.r[a0].w[0];
    g.cycles(8);
    const bool nulo = self64 == 0;
    const std::uint64_t modo = c.r[a1].d[0];
    if (nulo) {
        c.r[v0].d[0] = self64;
        g.cycles(1);
        g.cycles(2);
        g.cycles(5);
        co_return c.r[v0].d[0];
    }
    li(c, a0, g.read32(self + 208u));
    li(c, v0, 0x004D0000u);
    li(c, v0, c.r[v0].w[0] - 16336u);
    g.write32(self + 144u, c.r[v0].w[0]);
    li(c, v0, g.read32(c.r[a0].w[0] + 16u));
    g.cycles(7);
    const bool hay = c.r[v0].sd[0] > 0;
    c.r[a1].d[0] = 0;
    if (hay) {
        for (;;) {
            g.cycles(2);
            co_await g.invoke(0x00321B90u, 0x0031A240u);
            const std::uint64_t elemento = c.r[v0].d[0];
            g.cycles(3);
            const bool ninguno = elemento == 0;
            li(c, a0, static_cast<std::uint32_t>(elemento) + 4u);
            if (!ninguno) {
                g.cycles(2);
                c.r[a1].d[0] = 0;
                co_await g.invoke(0x00321DF0u, 0x0031A254u);
                g.cycles(2);
                c.r[a0].d[0] = elemento;
                co_await g.invoke(0x00100400u, 0x0031A25Cu);
                g.cycles(1);
            }
            li(c, a0, g.read32(self + 208u));
            li(c, v0, g.read32(c.r[a0].w[0] + 16u));
            g.cycles(4);
            if (c.r[v0].sd[0] > 0) {
                co_await g.loop(0x0031A234u);  // salto hacia atras del original
                c.r[a1].d[0] = 0;
                g.cycles(1);
                continue;
            }
            g.cycles(2);
            li(c, v0, self + 208u);
            co_await g.loop(0x0031A1F0u);
            break;
        }
    } else {
        li(c, v0, self + 208u);
        g.cycles(1);
    }
    g.cycles(2);
    const bool sin_lista = c.r[v0].d[0] == 0;
    c.r[a0].d[0] = self64;
    if (!sin_lista) {
        li(c, a0, self + 212u);
        g.cycles(3);
        c.r[a1].d[0] = 0;
        co_await g.invoke(0x00321DF0u, 0x0031A204u);
        c.r[a0].d[0] = self64;
        g.cycles(1);
    }
    g.cycles(2);
    c.r[a1].d[0] = 0;
    co_await g.invoke(0x00318FC0u, 0x0031A210u);
    c.r[v0].d[0] = modo << 48;
    c.r[v0].d[0] = static_cast<std::uint64_t>(c.r[v0].sd[0] >> 48);
    g.cycles(4);
    const bool conservar = c.r[v0].sd[0] <= 0;
    c.r[v0].d[0] = self64;
    if (conservar) {
        g.cycles(2);
        g.cycles(5);
        co_return c.r[v0].d[0];
    }
    g.cycles(2);
    c.r[a0].d[0] = self64;
    co_await g.invoke(0x00100400u, 0x0031A228u);
    c.r[v0].d[0] = self64;
    g.cycles(1);
    g.cycles(2);
    g.cycles(5);
    co_return c.r[v0].d[0];
}
// kind: 0 = bit 0 del byte 35; 1 = bit 4; 2 = byte 31 a traves de 0x00310750; 3 = media palabra 26; 4 = bytes 25 y 26.
Task query_entry(Guest &g, int kind, std::uint32_t start) {
    Cpu &c = *g.c;
    const std::uint32_t out = c.r[a2].w[0];
    const std::uint32_t id = c.r[a1].w[0] & 0xFFu;
    g.write32(out, 0u);
    li(c, a1, id);
    g.cycles(10);
    co_await g.invoke(0x0030FF48u, start + 0x28u);
    const std::uint64_t entry = c.r[v0].d[0];
    const std::uint32_t object = c.r[v0].w[0];
    li(c, a0, id);
    if (kind < 2) {
        c.r[a1].d[0] = entry;
        g.cycles(4);
        if (entry != 0u) {
            g.cycles(2);
            co_await g.invoke(0x00310800u, start + 0x40u);
            g.cycles(2);
            if (c.r[v0].d[0] != 0u) {
                const std::uint32_t byte = g.read8(object + 35u);
                li(c, v0, 1u);
                li(c, v1, kind == 0 ? (byte & 1u) : ((byte & 16u) != 0u ? 1u : 0u));
                g.write32(out, c.r[v1].w[0]);
                g.cycles((kind == 0 ? 4 : 5) + 6);
            } else {
                g.cycles(5);
            }
        } else {
            g.cycles(6);
        }
        co_return c.r[v0].d[0];
    }
    g.cycles(3);
    if (entry != 0u) {
        g.cycles(2);
        co_await g.invoke(0x00310840u, start + 0x3Cu);
        if (kind == 4) {
            const bool match = c.r[v0].d[0] == 192u;
            li(c, v1, 192u);
            li(c, a0, 1u);
            g.cycles(3);
            if (match) {
                li(c, v1, g.read8(object + 25u));
                li(c, v0, 0u);
                g.cycles(3);
                if (c.r[v1].d[0] == 1u) {
                    li(c, v1, g.read8(object + 26u));
                    li(c, v0, 1u);
                    g.write32(out, c.r[v1].w[0]);
                    g.cycles(3);
                }
            } else {
                li(c, v0, 0u);
                g.cycles(2);
            }
        } else {
            const bool match = c.r[v0].d[0] == 224u;
            li(c, v1, 224u);
            li(c, v0, 0u);
            g.cycles(3);
            if (match && kind == 2) {
                li(c, a0, g.read8(object + 31u));
                g.cycles(2);
                co_await g.invoke(0x00310750u, start + 0x50u);
                g.write32(out, c.r[v0].w[0]);
                li(c, v0, 1u);
                g.cycles(2);
            } else if (match) {
                const std::uint32_t half = g.read32(object + 24u) >> 16u;
                li(c, v0, 1u);
                c.r[a0].d[0] = half ^ 0xFFFFu;
                li(c, v1, half == 0xFFFFu ? 0u : half);
                g.write32(out, c.r[v1].w[0]);
                g.cycles(5);
            }
        }
    }
    g.cycles(6);
    co_return c.r[v0].d[0];
}

#define DTOR_HEAD                                                        \
    Cpu &c = *g.c;                                                       \
    const std::uint64_t self = c.r[a0].d[0];                             \
    const std::uint32_t object = c.r[a0].w[0];                           \
    const std::int16_t flags = static_cast<std::int16_t>(c.r[a1].w[0]);  \
    if (self == 0u) {                                                    \
        c.r[v0].d[0] = self;                                             \
        g.cycles(13);                                                    \
        co_return self;                                                  \
    }
#define DTOR_TAIL(freed, skip)                                                  \
    c.r[v0].d[0] = static_cast<std::uint64_t>(static_cast<std::int64_t>(flags)); \
    g.cycles(4);                                                                \
    if (flags > 0) {                                                            \
        c.r[a0].d[0] = self;                                                    \
        g.cycles(2);                                                            \
        co_await g.invoke(0x00100400u, freed);                                  \
        g.cycles(6);                                                            \
    } else {                                                                    \
        g.cycles(skip);                                                         \
    }                                                                           \
    c.r[v0].d[0] = self;                                                        \
    co_return self;

Task wait_slot_saved(Guest &g, std::uint32_t handle_off, std::uint32_t id_off, std::uint32_t slot, std::uint32_t back_start) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = c.r[a0].w[0];
    const std::uint64_t arg = c.r[a1].d[0];
    li(c, a0, c.r[28].w[0] - 28664u);
    g.cycles(8);
    co_await g.invoke(0x0031F2B0u, back_start + 0x20u);
    li(c, a0, g.read32(object + handle_off));
    c.r[a1].d[0] = arg;
    g.cycles(3);
    co_await g.invoke(0x00321AA0u, back_start + 0x2Cu);
    li(c, v0, g.read32(object + handle_off));
    li(c, v0, g.read32(c.r[v0].w[0] + 16u));
    li(c, a0, c.r[28].w[0] - 28664u);
    g.cycles(4);
    if (c.r[v0].d[0] == 0u) {
        li(c, a1, g.read32(object + id_off));
        li(c, a0, slot);
        g.cycles(3);
        co_await g.invoke(0x0010F160u, back_start + 0x48u);
        li(c, a0, slot);
        g.cycles(2);
        if (c.r[v0].d[0] == 0u) {
            g.cycles(2);
            co_await g.invoke(0x0010FF40u, back_start + 0x58u);
        }
        li(c, a0, c.r[28].w[0] - 28664u);
        g.cycles(3);
        co_await g.invoke(0x0031F260u, back_start + 0x64u);
    } else {
        g.cycles(2);
        co_await g.invoke(0x0031F260u, back_start + 0x64u);
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

Task query_entry_310458(Guest &g) { return query_entry(g, 0, 0x00310458u); }
Task query_entry_3104c8(Guest &g) { return query_entry(g, 1, 0x003104C8u); }
Task query_entry_310308(Guest &g) { return query_entry(g, 2, 0x00310308u); }
Task query_entry_3101e0(Guest &g) { return query_entry(g, 3, 0x003101E0u); }
Task query_entry_310010(Guest &g) { return query_entry(g, 4, 0x00310010u); }
Task destroy_3190f0(Guest &g) {
    DTOR_HEAD
    li(c, v0, 0x004CBFC0u);
    g.write32(object + 144u, 0x004CBFC0u);
    li(c, a0, object + 320u);
    li(c, a1, 0xFFFFFFFFu);
    g.cycles(13);
    co_await g.invoke(0x00327B30u, 0x00319124u);
    c.r[a0].d[0] = self;
    li(c, a1, 0u);
    g.cycles(3);
    co_await g.invoke(0x0032E5D0u, 0x00319130u);
    DTOR_TAIL(0x00319148u, 5)
}
Task destroy_3245e0(Guest &g) {
    DTOR_HEAD
    li(c, v0, 0x004CC710u);
    g.write32(object + 152u, 0x004CC710u);
    li(c, t9, g.read32(object + 152u));
    li(c, t9, g.read32(c.r[t9].w[0] + 20u));
    g.cycles(14);
    co_await g.invoke(c.r[t9].w[0], 0x00324618u);
    c.r[a0].d[0] = self;
    li(c, a1, 0xFFFFFFFFu);
    g.cycles(3);
    co_await g.invoke(0x00327670u, 0x00324624u);
    DTOR_TAIL(0x0032463Cu, 5)
}
Task destroy_3272a0(Guest &g) {
    DTOR_HEAD
    li(c, v0, 0x004CC828u);
    g.write32(object + 0u, 0x004CC828u);
    li(c, v0, 0x004CC818u);
    g.write32(object + 0u, 0x004CC818u);
    li(c, a1, 0u);
    g.cycles(16);
    co_await g.invoke(0x00322520u, 0x003272E0u);
    DTOR_TAIL(0x003272F8u, 5)
}
Task destroy_316fc0(Guest &g) {
    DTOR_HEAD
    li(c, v1, 0x004CBE90u);
    g.write32(object + 4u, 0x004CBE90u);
    li(c, v0, object + 64u);
    g.cycles(12);
    if (c.r[v0].d[0] != 0u) {
    li(c, a0, object + 76u);
    li(c, a1, 0u);
    g.cycles(3);
    co_await g.invoke(0x00321DF0u, 0x00316FFCu);
    }
    c.r[a0].d[0] = self;
    li(c, a1, 0u);
    g.cycles(3);
    co_await g.invoke(0x00317490u, 0x00317008u);
    DTOR_TAIL(0x00317020u, 5)
}
Task destroy_13f430(Guest &g) {
    DTOR_HEAD
    li(c, v0, 0x004B9A40u);
    g.write32(object + 12u, 0x004B9A40u);
    li(c, t9, g.read32(object + 12u));
    li(c, t9, g.read32(c.r[t9].w[0] + 20u));
    g.cycles(14);
    co_await g.invoke(c.r[t9].w[0], 0x0013F468u);
    li(c, v0, 0x004B9A20u);
    g.write32(object + 12u, 0x004B9A20u);
    g.cycles(5);
    DTOR_TAIL(0x0013F494u, 6)
}
Task destroy_32eef0(Guest &g) {
    DTOR_HEAD
    li(c, v1, 0x004CD120u);
    g.write32(object + 0u, 0x004CD120u);
    li(c, v0, 0x004CD148u);
    g.write32(object + 64u, 0x004CD148u);
    li(c, a0, object + 112u);
    li(c, a1, 0u);
    g.cycles(16);
    co_await g.invoke(0x0032F7F0u, 0x0032EF30u);
    c.r[a0].d[0] = self;
    li(c, a1, 0u);
    g.cycles(3);
    co_await g.invoke(0x00328970u, 0x0032EF3Cu);
    DTOR_TAIL(0x0032EF54u, 6)
}
Task destroy_32ebc0(Guest &g) {
    DTOR_HEAD
    li(c, v1, 0x004CD0E0u);
    g.write32(object + 0u, 0x004CD0E0u);
    li(c, v0, 0x004CD108u);
    g.write32(object + 64u, 0x004CD108u);
    li(c, a0, object + 112u);
    g.cycles(15);
    if (c.r[a0].d[0] != 0u) {
    li(c, a1, 0u);
    g.cycles(2);
    co_await g.invoke(0x0032F7F0u, 0x0032EC04u);
    }
    c.r[a0].d[0] = self;
    li(c, a1, 0u);
    g.cycles(3);
    co_await g.invoke(0x00329970u, 0x0032EC10u);
    DTOR_TAIL(0x0032EC28u, 6)
}
Task destroy_316950(Guest &g) {
    DTOR_HEAD
    li(c, v1, 0x004CBE30u);
    g.write32(object + 0u, 0x004CBE30u);
    li(c, v0, 0x004CBE58u);
    g.write32(object + 64u, 0x004CBE58u);
    li(c, a0, object + 64u);
    li(c, a1, 0u);
    g.cycles(16);
    co_await g.invoke(0x00322520u, 0x00316990u);
    c.r[a0].d[0] = self;
    li(c, a1, 0u);
    g.cycles(3);
    co_await g.invoke(0x00319C50u, 0x0031699Cu);
    DTOR_TAIL(0x003169B4u, 5)
}
Task destroy_1599e0(Guest &g) {
    DTOR_HEAD
    li(c, v0, 0x004BA890u);
    g.write32(object + 60u, 0x004BA890u);
    li(c, t9, g.read32(object + 60u));
    li(c, t9, g.read32(c.r[t9].w[0] + 12u));
    g.cycles(14);
    co_await g.invoke(c.r[t9].w[0], 0x00159A18u);
    c.r[a0].d[0] = self;
    li(c, a1, 0x00159A60u);
    li(c, a2, 28u);
    li(c, a3, 2u);
    g.cycles(6);
    co_await g.invoke(0x00102030u, 0x00159A30u);
    DTOR_TAIL(0x00159A48u, 6)
}
Task init_block_30a538(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = c.r[a0].w[0];
    li(c, a1, 0u);
    li(c, a2, 886u);
    g.cycles(7);
    co_await g.invoke(0x002E8ED0u, 0x0030A554u);
    c.r[a0].d[0] = self;
    g.cycles(2);
    co_await g.invoke(0x0030A5A8u, 0x0030A55Cu);
    li(c, v0, 0xFFFFFFFFu);
    li(c, v1, 0xFFFFFFF8u);
    li(c, a0, 1u);
    const std::uint32_t minus_one = 0xFFFFFFFFu, minus_eight = 0xFFFFFFF8u;
    g.write32(object + 3496u, 0u);
    g.write32(object + 3540u, minus_one);
    g.write32(object + 3528u, minus_eight);
    g.write32(object + 3532u, 1u);
    g.write32(object + 3500u, 0u);
    g.write32(object + 3504u, minus_eight);
    g.write32(object + 3508u, 1u);
    g.write32(object + 3512u, minus_one);
    g.write32(object + 3516u, minus_one);
    g.write32(object + 3520u, 0u);
    g.write32(object + 3524u, 0u);
    g.write32(object + 3536u, 0u);
    g.cycles(19);
    co_return c.r[v0].d[0];
}
Task release_sections_321240(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = c.r[a0].w[0];
    li(c, a2, 0u);
    li(c, a0, g.read32(sdata(c, 0x004EE200u)));
    c.r[a1].d[0] = self;
    g.cycles(8);
    co_await g.invoke(0x0031FBE0u, 0x00321260u);
    c.r[a1].d[0] = self;
    if (self != 0u) {
        li(c, a1, object + 4u);
        g.cycles(1);
    }
    li(c, a0, g.read32(sdata(c, 0x004EE200u)));
    li(c, a2, 0u);
    g.cycles(5);
    co_await g.invoke(0x0031F920u, 0x00321278u);
    c.r[a1].d[0] = self;
    if (self != 0u) {
        li(c, a1, object + 8u);
        g.cycles(1);
    }
    li(c, a0, g.read32(sdata(c, 0x004EE200u)));
    li(c, a2, 0u);
    g.cycles(5);
    co_await g.invoke(0x0031F630u, 0x00321290u);
    std::uint64_t last = self;
    if (self != 0u) {
        last = static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(object + 12u)));
        g.cycles(1);
    }
    li(c, a0, g.read32(sdata(c, 0x004EE200u)));
    c.r[a1].d[0] = last;
    li(c, a2, 0u);
    g.cycles(6);
    co_await g.invoke(0x0031F370u, 0x003212ACu);
    g.cycles(4);
    co_return c.r[v0].d[0];
}
Task wait_entry_31f5b0(Guest &g) { return wait_slot_saved(g, 228u, 224u, 0u, 0x0031F5B0u); }
Task init_once_311128(Guest &g) {
    Cpu &c = *g.c;
    li(c, v0, 0x00400000u);
    li(c, v1, g.read32(0x00406A00u));
    g.cycles(7);
    if (static_cast<std::int32_t>(c.r[v1].w[0]) <= 0) {
        g.cycles(2);
        co_await g.invoke(0x00311198u, 0x0031114Cu);
        li(c, v1, 0x00527320u);
        g.write32(0x00527320u, c.r[v0].w[0]);
        g.cycles(4);
        co_await g.invoke(0x003111A8u, 0x0031115Cu);
        g.cycles(2);
        co_await g.invoke(0x00311A20u, 0x00311164u);
        g.cycles(2);
        co_await g.invoke(0x00311BB0u, 0x0031116Cu);
        g.cycles(2);
        co_await g.invoke(0x00310888u, 0x00311174u);
        const std::uint32_t count = g.read32(0x00406A00u) + 1u;
        li(c, v1, 0x00400000u);
        g.write32(0x00406A04u, 0u);
        li(c, v0, count);
        g.write32(0x00406A00u, count);
        g.cycles(5);
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}
Task update_parts_32e750(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = c.r[a0].w[0];
    const std::uint64_t arg = c.r[a1].d[0];
    const std::uint64_t extra = c.r[a2].d[0];
    li(c, v1, g.read8(object + 8u));
    g.cycles(10);
    if (c.r[v1].d[0] == 0u) {
        li(c, a0, g.read32(object + 592u));
        g.cycles(3);
        if (c.r[a0].d[0] != 0u) {
            g.cycles(2);
            co_await g.invoke(0x0014CB60u, 0x0032E78Cu);
        }
        li(c, a0, object + 448u);
        c.r[a1].d[0] = arg;
        g.cycles(3);
        co_await g.invoke(0x00327A50u, 0x0032E798u);
        li(c, a0, object + 544u);
        c.r[a1].d[0] = arg;
        g.cycles(3);
        co_await g.invoke(0x00327DD0u, 0x0032E7A4u);
        li(c, a0, object + 32u);
        c.r[a1].d[0] = arg;
        c.r[a2].d[0] = extra;
        g.cycles(4);
        co_await g.invoke(0x0032E2C0u, 0x0032E7B4u);
    }
    g.cycles(6);
    co_return c.r[v0].d[0];
}
Task draw_two_321620(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = c.r[a0].w[0];
    const std::uint64_t arg = c.r[a1].d[0];
    li(c, a0, c.r[28].w[0] - (0x004F51F0u - 0x004EE1F8u));
    g.cycles(8);
    co_await g.invoke(0x0031F2B0u, 0x00321640u);
    li(c, a0, g.read32(object + 92u));
    li(c, a2, g.read32(c.r[a0].w[0] + 16u));
    c.r[a1].d[0] = arg;
    g.cycles(4);
    co_await g.invoke(0x00321C40u, 0x00321650u);
    li(c, v0, 0x00520000u);
    li(c, a0, g.read32(0x00527810u));
    li(c, a2, g.read32(c.r[a0].w[0] + 16u));
    c.r[a1].d[0] = arg;
    g.cycles(5);
    co_await g.invoke(0x00321C40u, 0x00321664u);
    li(c, a0, c.r[28].w[0] - (0x004F51F0u - 0x004EE1F8u));
    g.cycles(2);
    co_await g.invoke(0x0031F260u, 0x0032166Cu);
    c.r[a0].d[0] = arg;
    g.cycles(2);
    if (arg != 0u) {
        li(c, a0, static_cast<std::uint32_t>(arg) + 32u);
        g.cycles(2);
    }
    g.cycles(2);
    co_await g.invoke(0x0031ED30u, 0x00321684u);
    g.cycles(5);
    co_return c.r[v0].d[0];
}
Task emit_packet_3191a0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = c.r[a0].w[0];
    const std::uint64_t packet = c.r[a1].d[0];
    li(c, v1, g.read32(object + 36u));
    g.cycles(8);
    if (c.r[v1].d[0] != 0u) {
        li(c, a0, g.read32(object + 32u));
        li(c, v0, 0x01000000u);
        g.cycles(3);
        if (c.r[a0].d[0] != 0u) {
            li(c, t9, g.read32(c.r[a0].w[0] + 48u));
            li(c, t9, g.read32(c.r[t9].w[0] + 12u));
            g.cycles(4);
            co_await g.invoke(c.r[t9].w[0], 0x003191DCu);
            li(c, v0, 0x01000000u);
            g.cycles(1);
        }
        c.r[a0].d[0] = packet;
        li(c, a3, 0x01000101u);
        li(c, a1, object + 16u);
        li(c, v0, 0x6C010000u);
        li(c, a2, 16u);
        li(c, t0, 0x6C010058u);
        g.cycles(7);
        co_await g.invoke(0x00325650u, 0x003191FCu);
        li(c, a0, g.read32(object + 36u));
        c.r[a1].d[0] = packet;
        g.cycles(3);
        co_await g.invoke(0x003167C0u, 0x00319208u);
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}
#undef DTOR_HEAD
#undef DTOR_TAIL
// Copia 8 + 4 bytes sin alinear (ldl/ldr, lwl/lwr): deja v1 con los primeros 8.
void copy_entry_bytes(Guest &g, std::uint32_t destination, std::uint32_t source) {
    Cpu &c = *g.c;
    std::uint64_t wide = 0;
    std::uint32_t tail = 0;
    for (std::uint32_t i = 0; i < 8u; ++i) wide |= static_cast<std::uint64_t>(g.read8(source + i)) << (8u * i);
    for (std::uint32_t i = 0; i < 4u; ++i) tail |= static_cast<std::uint32_t>(g.read8(source + 8u + i)) << (8u * i);
    for (std::uint32_t i = 0; i < 8u; ++i) g.write8(destination + i, static_cast<std::uint8_t>(wide >> (8u * i)));
    for (std::uint32_t i = 0; i < 4u; ++i) g.write8(destination + 8u + i, static_cast<std::uint8_t>(tail >> (8u * i)));
    for (std::uint32_t a : {source, source + 7u}) { g.read32(a & ~7u); g.read32((a & ~7u) + 4u); }
    for (std::uint32_t a : {source + 8u, source + 11u}) g.read32(a & ~3u);
    for (std::uint32_t a : {destination, destination + 7u}) for (std::uint32_t k = 0; k < 8u; k += 4u) g.write32((a & ~7u) + k, g.read32((a & ~7u) + k));
    for (std::uint32_t a : {destination + 8u, destination + 11u}) g.write32(a & ~3u, g.read32(a & ~3u));
    c.r[v1].d[0] = wide;
    li(c, a0, tail);
}

// lote l108.

// FUN_0014BA80: si la palabra en +160 no es 0, llama a la funcion en +12 de la tabla (puntero en +8), guarda el segundo
// argumento en +144 y llama a FUN_00148890 con ese valor (releido de +144) y el objeto.
Task FUN_0014BA80(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t objeto = c.r[a0].d[0];
    const std::uint32_t base = c.r[a0].w[0];
    const std::uint32_t parametro = c.r[a1].w[0];

    li(c, v1, g.read32(base + 160u));
    g.cycles(8);
    if (c.r[v1].d[0] != 0ull) {
        const std::uint32_t tabla = g.read32(base + 8u);
        const std::uint32_t metodo = g.read32(tabla + 12u);
        g.cycles(4);
        co_await g.invoke(metodo, 0x0014BAB8u);
        g.write32(base + 144u, parametro);
        li(c, a0, g.read32(base + 144u));
        g.cycles(4);
        c.r[a1].d[0] = objeto;
        co_await g.invoke(0x00148890u, 0x0014BAC8u);
        g.cycles(2);
        co_await g.loop(0x0014BAA0u);
    }
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_003200A0: si la palabra en gp - 28656 no es cero, retorna sin llamar a nada. Si es cero, llama a
// operator_new_00100590 con 288 y, si el resultado no es nulo, a FUN_0031FFB0 con a0 = resultado y a1 = a0 de entrada.
// Guarda v0 en gp - 28656 y llama a FUN_00321620 con a0 = a0 de entrada y a1 = v0.
Task FUN_003200A0(Guest &g) {
    Cpu &c = *g.c;
    li(c, v1, g.read32(c.r[gp].w[0] - 28656u));
    g.cycles(6);
    const std::uint64_t argumento = c.r[a0].d[0];
    if (c.r[v1].d[0] != 0ull) {
        g.cycles(5);
        co_return c.r[v0].d[0];
    }
    g.cycles(2);
    li(c, a0, 288u);
    co_await g.invoke(0x00100590u, 0x003200C8u);
    g.cycles(2);
    c.r[a0].d[0] = argumento;
    if (c.r[v0].d[0] != 0ull) {
        c.r[a0].d[0] = c.r[v0].d[0];
        g.cycles(3);
        c.r[a1].d[0] = argumento;
        co_await g.invoke(0x0031FFB0u, 0x003200DCu);
        c.r[a0].d[0] = argumento;
        g.cycles(1);
    }
    g.write32(c.r[gp].w[0] - 28656u, c.r[v0].w[0]);
    g.cycles(3);
    c.r[a1].d[0] = c.r[v0].d[0];
    co_await g.invoke(0x00321620u, 0x003200ECu);
    g.cycles(2);
    co_await g.loop(0x003200B8u);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_0013EE30: si la palabra en a0+0 es 2, llama a get_game_001363C0 y despues a FUN_001218A0 con la palabra de a0+12
// menos la palabra en +36 del resultado; si lo devuelto es 2 o mas (con signo), escribe 3 en a0+0. Devuelve la palabra
// en a0+0.
Task FUN_0013EE30(Guest &g) {
    Cpu &c = *g.c;
    li(c, v1, g.read32(c.r[a0].w[0]));
    li(c, v0, 2u);
    g.cycles(7);
    const std::uint32_t base = static_cast<std::uint32_t>(c.r[a0].d[0]);
    if (c.r[v1].d[0] == c.r[v0].d[0]) {
        g.cycles(2);
        co_await g.invoke(0x001363C0u, 0x0013EE5Cu);
        li(c, v1, g.read32(c.r[v0].w[0] + 36u));
        li(c, v0, g.read32(base + 12u));
        g.cycles(4);
        li(c, a0, c.r[v0].w[0] - c.r[v1].w[0]);
        co_await g.invoke(0x001218A0u, 0x0013EE6Cu);
        const bool menorQueDos = c.r[v0].sd[0] < 2ll;
        g.cycles(3);
        if (!menorQueDos) {
            li(c, v0, 3u);
            g.cycles(3);
            g.write32(base, c.r[v0].w[0]);
        }
        co_await g.loop(0x0013EE4Cu);
    }
    g.cycles(2);
    li(c, v0, g.read32(base));
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_00329590: si el byte en +14 del objeto no es 0, retorna sin mas. Si es 0, llama a FUN_0031B1C0 con el word en +4;
// si devuelve distinto de 0, llama a FUN_00135480 con los words en +44 y +48 del word en +4 y con el objeto + 8, y deja
// v1 = 1 si esa llamada devolvio 1 (si no, 0). Escribe v1 (0 si no hubo segunda llamada) en el byte +14.
Task FUN_00329590(Guest &g) {
    Cpu &c = *g.c;
    c.r[v1].d[0] = g.read8(c.r[a0].w[0] + 14u);
    g.cycles(6);
    const std::uint32_t base = c.r[a0].w[0];
    if (c.r[v1].d[0] != 0ull) {
        g.cycles(5);
        co_return c.r[v0].d[0];
    }
    g.cycles(2);
    li(c, a0, g.read32(base + 4u));
    co_await g.invoke(0x0031B1C0u, 0x003295B8u);
    g.cycles(2);
    c.r[v1].d[0] = 0ull;
    if (c.r[v0].d[0] != 0ull) {
        li(c, v0, g.read32(base + 4u));
        li(c, a0, g.read32(c.r[v0].w[0] + 44u));
        li(c, a1, g.read32(c.r[v0].w[0] + 48u));
        g.cycles(5);
        li(c, a2, base + 8u);
        co_await g.invoke(0x00135480u, 0x003295DCu);
        g.cycles(3);
        c.r[v1].d[0] = c.r[v0].d[0] == 1ull ? 1ull : 0ull;
        co_await g.loop(0x003295C0u);
    }
    g.cycles(2);
    g.write8(base + 14u, static_cast<std::uint8_t>(c.r[v1].w[0]));
    co_await g.loop(0x003295A8u);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_0032E2C0: llama a la funcion que esta en +24 de la tabla en +144 del objeto en a0. Despues recorre la lista que
// empieza en +308 del objeto, enlazada por +4, y por cada nodo llama a la funcion en +24 de la tabla en +0 del nodo, con
// a0 = nodo y a1 = a1 de entrada.
Task FUN_0032E2C0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t argumento = c.r[a1].d[0];
    const std::uint32_t objeto = c.r[a0].w[0];
    const std::uint32_t tabla = g.read32(objeto + 144u);
    const std::uint32_t metodo = g.read32(tabla + 24u);
    g.cycles(9);
    co_await g.invoke(metodo, 0x0032E2E4u);
    std::uint64_t nodo = word(g.read32(objeto + 308u));
    g.cycles(3);
    while (nodo != 0ull) {
        const std::uint32_t tabla_nodo = g.read32(static_cast<std::uint32_t>(nodo));
        c.r[a0].d[0] = nodo;
        const std::uint32_t metodo_nodo = g.read32(tabla_nodo + 24u);
        g.cycles(5);
        c.r[a1].d[0] = argumento;
        co_await g.invoke(metodo_nodo, 0x0032E304u);
        nodo = word(g.read32(static_cast<std::uint32_t>(nodo) + 4u));
        g.cycles(3);
        if (nodo != 0ull) {
            co_await g.loop(0x0032E2F0u);
        }
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_003241F0: si la palabra en +148 tiene alguno de los bits 1 o 2 (mascara 6), borra el bit 1 de esa palabra, llama a la
// funcion en +16 de la tabla (puntero en +8) y despues a FUN_003284E0 con 0x00527848 y el segundo argumento.
Task FUN_003241F0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t objeto = c.r[a0].w[0];
    const std::uint64_t parametro = c.r[a1].d[0];

    li(c, v1, g.read32(objeto + 148u));
    c.r[v1].d[0] &= 6ull;
    g.cycles(7);
    if (c.r[v1].d[0] != 0ull) {
        li(c, v1, g.read32(objeto + 148u));
        c.r[v0].d[0] = c.r[v1].d[0] & ~2ull;
        g.write32(objeto + 148u, c.r[v0].w[0]);
        const std::uint32_t tabla = g.read32(objeto + 8u);
        const std::uint32_t metodo = g.read32(tabla + 16u);
        g.cycles(8);
        co_await g.invoke(metodo, 0x00324234u);
        li(c, a0, 0x00520000u + 30792u);
        c.r[a1].d[0] = parametro;
        g.cycles(4);
        co_await g.invoke(0x003284E0u, 0x00324244u);
        g.cycles(2);
        co_await g.loop(0x0032420Cu);
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_0013E9E0: llama a FUN_0013E860. Si el resultado no es cero, llama con a1 igual al a2 recibido a una funcion de la tabla
// apuntada por la primera palabra del resultado: la del desplazamiento 12 si el a1 recibido no es cero, o la del 16 si es cero.
Task FUN_0013E9E0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t selector = c.r[a1].d[0];
    const std::uint64_t argument = c.r[a2].d[0];
    g.cycles(7);
    co_await g.invoke(0x0013E860u, 0x0013E9FCu);
    c.r[a0].d[0] = c.r[v0].d[0];
    g.cycles(3);
    if (c.r[a0].d[0] != 0ull) {
        g.cycles(2);
        if (selector != 0ull) {
            const std::uint32_t table = g.read32((c.r[a0].w[0]));
            const std::uint32_t method = g.read32((table + 12u));
            g.cycles(4);
            c.r[a1].d[0] = argument;
            co_await g.invoke(method, 0x0013EA20u);
            g.cycles(6);
            co_return c.r[v0].d[0];
        }
        const std::uint32_t table = g.read32((c.r[a0].w[0]));
        const std::uint32_t method = g.read32((table + 16u));
        g.cycles(4);
        c.r[a1].d[0] = argument;
        co_await g.invoke(method, 0x0013EA38u);
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_0014A7F0: recibe un objeto (a0) y un valor (a1). Llama a FUN_0013EE30 con la palabra +12 del objeto; si devuelve 1:
// llama a la entrada +16 de la tabla en +56 (objeto + 48, a1) y a FUN_0031E060 (objeto + 160, a1).
Task FUN_0014A7F0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t objeto = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(objeto);
    li(c, a0, g.read32(c.r[a0].w[0] + 12u));
    g.cycles(8);
    const std::uint64_t argumento = g.arg(1);
    const std::uint64_t estado = co_await g.invoke(0x0013EE30u, 0x0014A810u);
    li(c, v1, 1u);
    g.cycles(3);
    if (estado == 1ull) {
        const std::uint32_t tabla = g.read32(base + 56u);
        const std::uint32_t destino = g.read32(tabla + 16u);
        g.cycles(5);
        co_await g.invoke(destino, 0x0014A838u, base + 48u, argumento);
        g.cycles(3);
        co_await g.invoke(0x0031E060u, 0x0014A844u, base + 160u, argumento);
        g.cycles(2);
        co_await g.loop(0x0014A81Cu);
    }
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_003193A0: llama por puntero (entrada +32 de la tabla en +0 de a1) con a0 = a1 y a1 = word en +16 del objeto. Si
// el word en +36 del objeto es 0, escribe ahi a1; si no, llama a FUN_003224D0 con ese word + 64 y con a1 + 64 (o 0 si
// a1 es 0).
Task FUN_003193A0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = c.r[a0].w[0];
    const std::uint64_t argumento = c.r[a1].d[0];
    const std::uint32_t tabla = g.read32(static_cast<std::uint32_t>(argumento));
    li(c, a1, g.read32(base + 16u));
    const std::uint32_t destino = g.read32(tabla + 32u);
    g.cycles(11);
    c.r[a0].d[0] = argumento;
    co_await g.invoke(destino, 0x003193CCu);
    li(c, v1, g.read32(base + 36u));
    g.cycles(3);
    if (c.r[v1].d[0] == 0ull) {
        g.cycles(2);
        g.write32(base + 36u, static_cast<std::uint32_t>(argumento));
        co_await g.loop(0x003193ECu);
    } else {
        g.cycles(2);
        li(c, a0, c.r[v1].w[0] + 64u);
        std::uint64_t segundo = argumento;
        if (argumento != 0ull) {
            segundo = word(static_cast<std::uint32_t>(argumento) + 64u);
            g.cycles(1);
        }
        g.cycles(2);
        c.r[a1].d[0] = segundo;
        co_await g.invoke(0x003224D0u, 0x003193ECu);
    }
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_00148980: escribe 0 en +8 y +12 del objeto y, siempre con a0 = objeto + 16, llama a FUN_00327E60 (a1 = 1, a2 = 5,
// a3 = 128, t0 = 1), a FUN_00327E20 (a1 = 0, a2 = 0), a FUN_00327DF0 (a1 = 1, a2 = 2) y por puntero a la entrada +12 de
// la tabla en +24 del objeto.
Task FUN_00148980(Guest &g) {
    Cpu &c = *g.c;
    li(c, a1, 1u);
    li(c, a2, 5u);
    li(c, a3, 128u);
    g.write32(c.r[a0].w[0] + 8u, 0u);
    const std::uint32_t base = c.r[a0].w[0];
    g.write32(base + 12u, 0u);
    c.r[t0].d[0] = c.r[a1].d[0];
    g.cycles(12);
    li(c, a0, base + 16u);
    co_await g.invoke(0x00327E60u, 0x001489B0u);
    li(c, a0, base + 16u);
    c.r[a1].d[0] = 0ull;
    g.cycles(4);
    c.r[a2].d[0] = 0ull;
    co_await g.invoke(0x00327E20u, 0x001489C0u);
    li(c, a0, base + 16u);
    li(c, a1, 1u);
    g.cycles(4);
    li(c, a2, 2u);
    co_await g.invoke(0x00327DF0u, 0x001489D0u);
    const std::uint32_t tabla = g.read32(base + 24u);
    const std::uint32_t destino = g.read32(tabla + 12u);
    g.cycles(4);
    li(c, a0, base + 16u);
    co_await g.invoke(destino, 0x001489E0u);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_00153900: llama a FUN_00274D80 con el puntero de a0+360 y 1; si a0+364 no es cero llama a la funcion en +8 de la
// tabla apuntada por +60 de ese objeto, con el objeto y 1; llama a FUN_00274B20 con el puntero de a0+368 y 1, y a
// operator_delete_array_00100380 con el puntero de a0+380. Pone en 0 los campos +360, +364, +368, +380 y +388.
Task FUN_00153900(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = static_cast<std::uint32_t>(c.r[a0].d[0]);
    li(c, a0, g.read32(c.r[a0].w[0] + 360u));
    g.cycles(7);
    li(c, a1, 1u);
    co_await g.invoke(0x00274D80u, 0x0015391Cu);
    g.write32(base + 360u, 0u);
    li(c, a0, g.read32(base + 364u));
    g.cycles(4);
    if (c.r[a0].d[0] != 0ull) {
        const std::uint32_t tabla = g.read32(c.r[a0].w[0] + 60u);
        const std::uint32_t destino = g.read32(tabla + 8u);
        g.cycles(4);
        li(c, a1, 1u);
        co_await g.invoke(destino, 0x0015393Cu);
    }
    g.write32(base + 364u, 0u);
    li(c, a0, g.read32(base + 368u));
    g.cycles(4);
    li(c, a1, 1u);
    co_await g.invoke(0x00274B20u, 0x0015394Cu);
    g.write32(base + 368u, 0u);
    g.cycles(3);
    li(c, a0, g.read32(base + 380u));
    co_await g.invoke(0x00100380u, 0x00153958u);
    g.write32(base + 380u, 0u);
    g.write32(base + 388u, 0u);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_00148EF0: llama a FUN_0013EE30 con la palabra en +12; si devuelve 1, llama con el segundo argumento a la funcion en +16
// de la tabla en +56 (sobre el objeto desplazado 48 bytes) y a la funcion en +16 de la tabla (puntero en +8) del puntero en
// +180.
Task FUN_00148EF0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t objeto = c.r[a0].w[0];
    const std::uint64_t parametro = c.r[a1].d[0];

    li(c, a0, g.read32(objeto + 12u));
    g.cycles(8);
    co_await g.invoke(0x0013EE30u, 0x00148F10u);
    li(c, v1, 1u);
    g.cycles(3);
    if (c.r[v0].d[0] == c.r[v1].d[0]) {
        const std::uint32_t tabla = g.read32(objeto + 56u);
        li(c, a0, objeto + 48u);
        const std::uint32_t metodo = g.read32(tabla + 16u);
        g.cycles(5);
        c.r[a1].d[0] = parametro;
        co_await g.invoke(metodo, 0x00148F38u);

        li(c, a0, g.read32(objeto + 180u));
        const std::uint32_t tabla_hijo = g.read32(c.r[a0].w[0] + 8u);
        const std::uint32_t metodo_hijo = g.read32(tabla_hijo + 16u);
        g.cycles(5);
        c.r[a1].d[0] = parametro;
        co_await g.invoke(metodo_hijo, 0x00148F4Cu);
        g.cycles(2);
        co_await g.loop(0x00148F1Cu);
    }
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_0014A030: si el puntero en a0+180 no es cero, llama con a1=1 a la funcion en el desplazamiento 8 de la tabla apuntada por su
// campo +8. Llama a operator_delete_array_00100380 con el puntero de a0+160, con el de a0+164 menos 16 (solo si no es cero) y con
// el de a0+188. Escribe 0 en a0+180, a0+160, a0+164, a0+188 y a0+144.
Task FUN_0014A030(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = c.r[a0].w[0];
    li(c, a0, g.read32((self + 180u)));
    g.cycles(7);
    if (c.r[a0].d[0] != 0ull) {
        const std::uint32_t table = g.read32((c.r[a0].w[0] + 8u));
        const std::uint32_t method = g.read32((table + 8u));
        g.cycles(4);
        li(c, a1, 1u);
        co_await g.invoke(method, 0x0014A05Cu);
    }
    g.write32((self + 180u), 0u);
    g.cycles(3);
    li(c, a0, g.read32((self + 160u)));
    co_await g.invoke(0x00100380u, 0x0014A068u);
    g.write32((self + 160u), 0u);
    li(c, v0, g.read32((self + 164u)));
    g.cycles(4);
    if (c.r[v0].d[0] != 0ull) {
        g.cycles(2);
        li(c, a0, c.r[v0].w[0] - 16u);
        co_await g.invoke(0x00100380u, 0x0014A080u);
    }
    g.write32((self + 164u), 0u);
    g.cycles(3);
    li(c, a0, g.read32((self + 188u)));
    co_await g.invoke(0x00100380u, 0x0014A08Cu);
    g.write32((self + 188u), 0u);
    g.write32((self + 144u), 0u);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_00317180: si la palabra en +44 no es 0, no hace nada mas. Si es 0, llama a operator_new_00100590 con 336; si devuelve
// algo distinto de 0, llama a display_construct_00324BD0 sobre ese bloque con la palabra en gp-28672 mas 288. Guarda el
// resultado en +44 y llama a FUN_00325500.
Task FUN_00317180(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t objeto = c.r[a0].w[0];

    li(c, v1, g.read32(objeto + 44u));
    g.cycles(6);
    if (c.r[v1].d[0] != 0ull) {
        g.cycles(5);
        co_return c.r[v0].d[0];
    }
    g.cycles(2);
    li(c, a0, 336u);
    co_await g.invoke(0x00100590u, 0x003171A8u);
    g.cycles(2);
    if (c.r[v0].d[0] != 0ull) {
        li(c, v1, g.read32(c.r[gp].w[0] - 28672u));
        c.r[a0].d[0] = c.r[v0].d[0];
        g.cycles(4);
        li(c, a1, c.r[v1].w[0] + 288u);
        co_await g.invoke(0x00324BD0u, 0x003171C0u);
    }
    g.write32(objeto + 44u, c.r[v0].w[0]);
    c.r[a0].d[0] = c.r[v0].d[0];
    li(c, v1, 0x00480000u);
    li(c, v0, 0x00480000u);
    li(c, a1, g.read32(c.r[gp].w[0] - 28948u));
    li(c, a3, g.read32(c.r[v0].w[0] - 29480u));
    g.cycles(8);
    li(c, a2, g.read32(c.r[v1].w[0] - 29984u));
    co_await g.invoke(0x00325500u, 0x003171E0u);
    g.cycles(2);
    co_await g.loop(0x00317198u);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_003176F0: si el byte en a0+36 no es cero, lee la cantidad n en +16 del puntero guardado en a0+8 y, si es mayor
// que cero, recorre los indices de n-1 a 0: llama a FUN_003219E0 con el puntero de a0+8 y el indice, y luego a la
// funcion en +16 de la tabla apuntada por +8 del resultado, con ese resultado y a1.
Task FUN_003176F0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = static_cast<std::uint32_t>(c.r[a0].d[0]);
    c.r[v1].d[0] = g.read8(c.r[a0].w[0] + 36u);
    g.cycles(9);
    const bool activo = c.r[v1].d[0] != 0ull;
    const std::uint64_t argA1 = c.r[a1].d[0];
    if (activo) {
        li(c, v1, g.read32(base + 8u));
        li(c, v1, g.read32(c.r[v1].w[0] + 16u));
        g.cycles(4);
        if (c.r[v1].sd[0] > 0) {
            std::uint64_t indice = word(c.r[v1].w[0] - 1u);
            for (;;) {
                li(c, a0, g.read32(base + 8u));
                g.cycles(3);
                c.r[a1].d[0] = indice;
                co_await g.invoke(0x003219E0u, 0x00317730u);
                const std::uint32_t tabla = g.read32(c.r[v0].w[0] + 8u);
                c.r[a0].d[0] = c.r[v0].d[0];
                const std::uint32_t destino = g.read32(tabla + 16u);
                g.cycles(5);
                c.r[a1].d[0] = argA1;
                co_await g.invoke(destino, 0x00317744u);
                c.r[v1].d[0] = indice;
                g.cycles(3);
                const bool quedan = c.r[v1].sd[0] > 0;
                indice = word(static_cast<std::uint32_t>(indice) - 1u);
                if (!quedan) {
                    break;
                }
                co_await g.loop(0x00317724u);
            }
        }
    }
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_00320420: llama a FUN_0031F2B0 con gp-28664. Parte del nodo a0 y avanza por el enlace en +4 mientras el nodo siguiente no
// sea cero y su palabra en +12 sea mayor o igual (sin signo) que la de a1+12. Llama a FUN_003222F0 con el nodo alcanzado y a1, y
// despues a FUN_0031F260.
Task FUN_00320420(Guest &g) {
    Cpu &c = *g.c;
    std::uint64_t node = c.r[a0].d[0];
    const std::uint64_t item = c.r[a1].d[0];
    g.cycles(8);
    li(c, a0, c.r[gp].w[0] - 28664u);
    co_await g.invoke(0x0031F2B0u, 0x00320440u);
    const std::uint32_t itemKey = g.read32((static_cast<std::uint32_t>(item) + 12u));
    li(c, v1, itemKey);
    g.cycles(1);
    for (;;) {
        const std::uint32_t next = g.read32((static_cast<std::uint32_t>(node) + 4u));
        g.cycles(5);
        if (next == 0u) break;
        const std::uint32_t nextKey = g.read32((next + 12u));
        g.cycles(4);
        if (nextKey < itemKey) break;
        g.cycles(2);
        node = word(next);
        co_await g.loop(0x00320444u);
    }
    c.r[v0].d[0] = 1ull;
    c.r[a0].d[0] = node;
    g.cycles(3);
    c.r[a1].d[0] = item;
    co_await g.invoke(0x003222F0u, 0x0032047Cu);
    g.cycles(2);
    li(c, a0, c.r[gp].w[0] - 28664u);
    co_await g.invoke(0x0031F260u, 0x00320484u);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_0014F8B0: llama a FUN_0013EE30 con el puntero de a0+256; si a0+876 no es cero llama a FUN_002B74D0 con ese
// valor y a0+288 (o 0 si a0 es cero) y pone a0+876 en 0. Luego llama a FUN_002B7430 con a0+288 y 0, pone a0+876 en 0,
// llama a destroy_new_array_00101F90 con el puntero de a0+868 y 0x0013FFF0, pone a0+868 en 0, y llama a FUN_00152840
// con a0+704 y a FUN_00151250 con a0.
Task FUN_0014F8B0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t objeto = c.r[a0].d[0];
    const std::uint32_t base = static_cast<std::uint32_t>(objeto);
    g.cycles(6);
    li(c, a0, g.read32(c.r[a0].w[0] + 256u));
    co_await g.invoke(0x0013EE30u, 0x0014F8C8u);
    li(c, a0, g.read32(base + 876u));
    g.cycles(3);
    if (c.r[a0].d[0] != 0ull) {
        g.cycles(2);
        c.r[a1].d[0] = objeto;
        if (objeto != 0ull) {
            li(c, a1, base + 288u);
            g.cycles(1);
        }
        g.cycles(2);
        co_await g.invoke(0x002B74D0u, 0x0014F8E8u);
        g.write32(base + 876u, 0u);
        g.cycles(1);
    }
    li(c, a0, base + 288u);
    g.cycles(3);
    c.r[a1].d[0] = 0ull;
    co_await g.invoke(0x002B7430u, 0x0014F8F8u);
    g.write32(base + 876u, 0u);
    li(c, a0, g.read32(base + 868u));
    g.cycles(5);
    li(c, a1, 0x0013FFF0u);
    co_await g.invoke(0x00101F90u, 0x0014F90Cu);
    li(c, a0, base + 704u);
    g.cycles(3);
    g.write32(base + 868u, 0u);
    co_await g.invoke(0x00152840u, 0x0014F918u);
    g.cycles(2);
    c.r[a0].d[0] = objeto;
    co_await g.invoke(0x00151250u, 0x0014F920u);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// destruct_00220000: si el objeto (a0) no es 0: escribe 0x004C3590 en +0, llama por puntero a la entrada +28 de esa tabla,
// llama a FUN_003292D0 con el objeto + 64 y a1 = -1, llama a FUN_00319480 con el objeto y a1 = 0 y, si los 16 bits bajos
// del a1 de entrada, con signo, son mayores que 0, llama a operator_delete_00100400. Devuelve el objeto.
Task destruct_00220000(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t objeto = c.r[a0].d[0];
    const std::uint64_t argumento = c.r[a1].d[0];
    const std::uint32_t base = static_cast<std::uint32_t>(objeto);
    g.cycles(7);
    if (objeto != 0ull) {
        li(c, v0, 0x004C0000u + 13712u);
        g.write32(base, c.r[v0].w[0]);
        const std::uint32_t tabla = g.read32(c.r[a0].w[0]);
        const std::uint32_t destino = g.read32(tabla + 28u);
        g.cycles(7);
        co_await g.invoke(destino, 0x00220038u);
        li(c, a0, base + 64u);
        g.cycles(3);
        li(c, a1, 0u - 1u);
        co_await g.invoke(0x003292D0u, 0x00220044u);
        c.r[a0].d[0] = objeto;
        g.cycles(3);
        c.r[a1].d[0] = 0ull;
        co_await g.invoke(0x00319480u, 0x00220050u);
        c.r[v0].sd[0] = static_cast<std::int16_t>(argumento);
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            c.r[a0].d[0] = objeto;
            co_await g.invoke(0x00100400u, 0x00220068u);
        }
    }
    c.r[v0].d[0] = objeto;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_003165B0: llama a mat4_set_identity_00322CE0 con a0 y con a0+64. Despues escribe cuatro filas de 16 bytes, dos desde a0+128 y
// dos desde a0+160, cada una con tres palabras 0 y la cuarta 0x3F800000; escribe 0 en a0+192 y a0+196 y devuelve a0.
Task FUN_003165B0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t selfAddr = c.r[a0].w[0];
    g.cycles(5);
    co_await g.invoke(0x00322CE0u, 0x003165C4u);
    g.cycles(2);
    li(c, a0, selfAddr + 64u);
    co_await g.invoke(0x00322CE0u, 0x003165CCu);
    std::uint32_t row = selfAddr + 128u;
    g.cycles(3);
    for (;;) {
        g.write32((row), 0u);
        g.write32((row + 4u), 0u);
        g.write32((row + 8u), 0u);
        g.write32((row + 12u), 0x3F800000u);
        row += 16u;
        g.cycles(7);
        if (row == selfAddr + 160u) break;
        co_await g.loop(0x003165D8u);
    }
    g.cycles(2);
    for (;;) {
        g.write32((row), 0u);
        g.write32((row + 4u), 0u);
        g.write32((row + 8u), 0u);
        g.write32((row + 12u), 0x3F800000u);
        row += 16u;
        g.cycles(7);
        if (row == selfAddr + 192u) break;
        co_await g.loop(0x003165FCu);
    }
    li(c, a0, row);
    li(c, v1, 0x3F800000u);
    g.write32((selfAddr + 192u), 0u);
    c.r[v0].d[0] = self;
    g.write32((selfAddr + 196u), 0u);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_00149A20: recibe un objeto (a0) y un valor (a1). Llama a FUN_0013EE30 con la palabra +12 del objeto; si devuelve 1:
// llama a la entrada +16 de la tabla en +56 (objeto + 48, a1), a FUN_0014CB60 (palabra +184, a1), a la entrada +16 de la
// tabla en +8 de lo apuntado por +180 (ese puntero, a1) y a FUN_0014CAF0 (palabra +184).
Task FUN_00149A20(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t objeto = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(objeto);
    li(c, a0, g.read32(c.r[a0].w[0] + 12u));
    g.cycles(8);
    const std::uint64_t argumento = g.arg(1);
    const std::uint64_t estado = co_await g.invoke(0x0013EE30u, 0x00149A40u);
    li(c, v1, 1u);
    g.cycles(3);
    if (estado == 1ull) {
        const std::uint32_t tabla = g.read32(base + 56u);
        const std::uint32_t destino = g.read32(tabla + 16u);
        g.cycles(5);
        co_await g.invoke(destino, 0x00149A68u, base + 48u, argumento);
        const std::uint32_t primero = g.read32(base + 184u);
        g.cycles(3);
        co_await g.invoke(0x0014CB60u, 0x00149A74u, primero, argumento);
        const std::uint32_t hijo = g.read32(base + 180u);
        const std::uint32_t tabla_hijo = g.read32(hijo + 8u);
        const std::uint32_t destino_hijo = g.read32(tabla_hijo + 16u);
        g.cycles(5);
        co_await g.invoke(destino_hijo, 0x00149A88u, hijo, argumento);
        g.cycles(2);
        co_await g.invoke(0x0014CAF0u, 0x00149A90u, g.read32(base + 184u));
        g.cycles(2);
        co_await g.loop(0x00149A4Cu);
    }
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// destruct_001513C0: si el a0 de entrada no es nulo, escribe 0x004BA500 en +0, llama a FUN_00327EE0 (+240), FUN_00327B30
// (+144) y FUN_003292D0 (+64), todas con a1 = -1, y a FUN_00319480 (+0) con a1 = 0. Despues, si los 16 bits bajos del a1
// de entrada son mayores que cero con signo, llama a operator_delete_00100400 con el objeto. Devuelve el a0 de entrada.
Task destruct_001513C0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t objeto = c.r[a0].d[0];
    const std::uint64_t modo = c.r[a1].d[0];
    g.cycles(7);
    if (objeto != 0ull) {
        const std::uint32_t base = static_cast<std::uint32_t>(objeto);
        li(c, a0, base + 240u);
        li(c, v0, 0x004BA500u);
        li(c, a1, 0u - 1u);
        g.cycles(6);
        g.write32(base, c.r[v0].w[0]);
        co_await g.invoke(0x00327EE0u, 0x001513F4u);
        li(c, a0, base + 144u);
        g.cycles(3);
        li(c, a1, 0u - 1u);
        co_await g.invoke(0x00327B30u, 0x00151400u);
        li(c, a0, base + 64u);
        g.cycles(3);
        li(c, a1, 0u - 1u);
        co_await g.invoke(0x003292D0u, 0x0015140Cu);
        c.r[a0].d[0] = objeto;
        g.cycles(3);
        c.r[a1].d[0] = 0ull;
        co_await g.invoke(0x00319480u, 0x00151418u);
        // v0 queda con el modo extendido en signo al llamar a operator_delete.
        c.r[v0].sd[0] = static_cast<std::int16_t>(modo);
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            c.r[a0].d[0] = objeto;
            co_await g.invoke(0x00100400u, 0x00151430u);
        }
    }
    c.r[v0].d[0] = objeto;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_00316F30: recibe un objeto (a0), un puntero (a1) y un indice (a2). Si el indice es negativo o no es menor que la
// palabra +16 de lo apuntado por +64 del objeto, usa esa palabra como indice. Llama a FUN_00321990 (a1 = puntero); si devuelve
// 0, llama a FUN_00321C40 (la palabra +64, el puntero, el indice) y escribe el objeto en el puntero.
Task FUN_00316F30(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t objeto = g.arg(0);
    const std::uint64_t salida = g.arg(1);
    std::uint64_t indice = g.arg(2);
    const std::uint32_t base = static_cast<std::uint32_t>(objeto);
    g.cycles(9);
    bool en_rango = false;
    if (static_cast<std::int64_t>(indice) >= 0) {
        const std::uint32_t lista = g.read32(base + 64u);
        li(c, a0, lista);
        li(c, v0, g.read32(lista + 16u));
        g.cycles(5);
        en_rango = static_cast<std::int64_t>(indice) < c.r[v0].sd[0];
    }
    if (!en_rango) {
        const std::uint32_t lista = g.read32(base + 64u);
        li(c, a0, lista);
        g.cycles(3);
        indice = word(g.read32(lista + 16u));
        co_await g.loop(0x00316F68u);
    }
    g.cycles(2);
    c.r[a1].d[0] = salida;
    const std::uint64_t hallado = co_await g.invoke(0x00321990u, 0x00316F70u);
    g.cycles(2);
    if (hallado == 0ull) {
        const std::uint32_t lista = g.read32(base + 64u);
        g.cycles(4);
        co_await g.invoke(0x00321C40u, 0x00316F9Cu, lista, salida, indice);
        g.write32(static_cast<std::uint32_t>(salida), base);
    }
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// destruct_0015B300: recibe un objeto (a0) y un valor (a1); con objeto nulo solo devuelve 0. Si no, escribe 0x004BAA00 en +16 y
// llama a la entrada +12 de la tabla leida de +16; luego escribe 0x004BAA20 en +16 y llama a la entrada +12 de la tabla leida
// de +16. Si los 16 bits bajos de a1 son positivos con signo llama a operator_delete_00100400. Devuelve el objeto.
Task destruct_0015B300(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t objeto = g.arg(0);
    const std::uint64_t argumento = g.arg(1);
    const std::uint32_t base = static_cast<std::uint32_t>(objeto);
    g.cycles(7);
    if (objeto != 0ull) {
        li(c, v0, 0x004BAA00u);
        g.write32(base + 16u, 0x004BAA00u);
        const std::uint32_t primera_tabla = g.read32(c.r[a0].w[0] + 16u);
        const std::uint32_t primer_destino = g.read32(primera_tabla + 12u);
        g.cycles(7);
        co_await g.invoke(primer_destino, 0x0015B338u);
        g.cycles(2);
        li(c, v0, 0x004BAA20u);
        g.write32(base + 16u, 0x004BAA20u);
        const std::uint32_t segunda_tabla = g.read32(base + 16u);
        const std::uint32_t segundo_destino = g.read32(segunda_tabla + 12u);
        g.cycles(7);
        co_await g.invoke(segundo_destino, 0x0015B35Cu, objeto);
        const std::int16_t modo = static_cast<std::int16_t>(argumento);
        c.r[v0].sd[0] = modo;
        g.cycles(4);
        if (modo > 0) {
            g.cycles(2);
            co_await g.invoke(0x00100400u, 0x0015B374u, objeto);
        }
    }
    c.r[v0].d[0] = objeto;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_00320EF0: llama a FUN_0031F2B0 con gp-28664 y lee el primer nodo en a0+4. Si no es cero, vuelve a llamar a FUN_0031F2B0,
// avanza por el enlace en +4 hasta que el nodo sea cero o su palabra en +8 sea igual a a1, y llama a FUN_0031F260. En todos los
// casos llama despues a FUN_0031F260 una vez mas y devuelve el nodo (0 si no hubo coincidencia).
Task FUN_00320EF0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t key = c.r[a1].d[0];
    const std::uint32_t self = c.r[a0].w[0];
    g.cycles(8);
    li(c, a0, c.r[gp].w[0] - 28664u);
    co_await g.invoke(0x0031F2B0u, 0x00320F10u);
    std::uint64_t node = word(g.read32((self + 4u)));
    g.cycles(3);
    li(c, a0, c.r[gp].w[0] - 28664u);
    if (node == 0ull) {
        g.cycles(2);
        co_await g.loop(0x00320F50u);
    } else {
        g.cycles(2);
        co_await g.invoke(0x0031F2B0u, 0x00320F24u);
        for (;;) {
            if (node == 0ull) {
                c.r[v0].d[0] = 1ull;
                g.cycles(4);
                break;
            }
            g.cycles(4);
            li(c, v0, g.read32((static_cast<std::uint32_t>(node) + 8u)));
            g.cycles(3);
            if (c.r[v0].d[0] == key) break;
            g.cycles(2);
            node = word(g.read32((static_cast<std::uint32_t>(node) + 4u)));
            co_await g.loop(0x00320F24u);
        }
        g.cycles(2);
        li(c, a0, c.r[gp].w[0] - 28664u);
        co_await g.invoke(0x0031F260u, 0x00320F50u);
    }
    g.cycles(2);
    li(c, a0, c.r[gp].w[0] - 28664u);
    co_await g.invoke(0x0031F260u, 0x00320F58u);
    c.r[v0].d[0] = node;
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_0014D600: si a1 y a2 no son cero, pide 28 bytes con operator_new_00100590; si el resultado no es cero llama a
// FUN_00326920 con ese bloque, a1, a2, 0 y 0 (a3 y t0); escribe el resultado de operator_new en a0+0. En todos los
// caminos escribe 0 en a0+4 y -1 en a0+8.
Task FUN_0014D600(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t objeto = c.r[a0].d[0];
    const std::uint64_t argA1 = c.r[a1].d[0];
    const std::uint64_t argA2 = c.r[a2].d[0];
    const std::uint32_t base = static_cast<std::uint32_t>(objeto);
    g.cycles(10);
    if (argA1 != 0ull) {
        g.cycles(2);
        if (argA2 != 0ull) {
            g.cycles(2);
            li(c, a0, 28u);
            co_await g.invoke(0x00100590u, 0x0014D638u);
            g.cycles(2);
            const std::uint64_t bloque = c.r[v0].d[0];
            if (bloque != 0ull) {
                c.r[a1].d[0] = argA1;
                c.r[a2].d[0] = argA2;
                c.r[a0].d[0] = bloque;
                c.r[a3].d[0] = 0ull;
                g.cycles(6);
                c.r[t0].d[0] = 0ull;
                co_await g.invoke(0x00326920u, 0x0014D66Cu);
                g.cycles(2);
                g.write32(base, static_cast<std::uint32_t>(bloque));
                co_await g.loop(0x0014D644u);
            } else {
                g.write32(base, static_cast<std::uint32_t>(bloque));
                g.cycles(1);
            }
        }
    }
    g.write32(base + 4u, 0u);
    li(c, v1, 0u - 1u);
    g.cycles(4);
    g.write32(base + 8u, c.r[v1].w[0]);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_00325860: si el puntero en gp-28632 no es nulo, llama a la funcion en +8 de la tabla (puntero en +64) de cada uno de los
// punteros no nulos en +8, +0 y +4 (en ese orden) con 1 como segundo argumento, llama a operator_delete_00100400 sobre el
// puntero y pone a 0 la palabra en gp-28632.
Task FUN_00325860(Guest &g) {
    Cpu &c = *g.c;

    // Lee la funcion en +8 de la tabla cuyo puntero esta en +64 del objeto apuntado por a0.
    auto leer_metodo_00325860 = [&]() {
        const std::uint32_t tabla = g.read32(c.r[a0].w[0] + 64u);
        return g.read32(tabla + 8u);
    };

    const std::uint64_t contenedor = word(g.read32(c.r[gp].w[0] - 28632u));
    g.cycles(6);
    if (contenedor != 0ull) {
        const std::uint32_t base = static_cast<std::uint32_t>(contenedor);
        g.cycles(2);

        li(c, a0, g.read32(base + 8u));
        g.cycles(3);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t metodo = leer_metodo_00325860();
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(metodo, 0x0032589Cu);
        }
        li(c, a0, g.read32(base));
        g.cycles(3);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t metodo = leer_metodo_00325860();
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(metodo, 0x003258B8u);
        }
        li(c, a0, g.read32(base + 4u));
        g.cycles(3);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t metodo = leer_metodo_00325860();
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(metodo, 0x003258D4u);
        }
        g.cycles(2);
        c.r[a0].d[0] = contenedor;
        co_await g.invoke(0x00100400u, 0x003258DCu);

        g.write32(c.r[gp].w[0] - 28632u, 0u);
        g.cycles(1);
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_00220590: si el puntero en a0+52 no es cero, recorre tantos elementos de 28 bytes como indica el valor de 16 bits en a0+48:
// llama a FUN_0013E860 con cada elemento y pasa su resultado a FUN_00319350. Despues escribe 0 en a0+60, llama a
// destroy_new_array_00101F90 con el puntero de a0+52 y 0x00140000-4816, y escribe 0 en a0+52 y en a0+48 (16 bits).
Task FUN_00220590(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t selfAddr = c.r[a0].w[0];
    li(c, v0, g.read32((selfAddr + 52u)));
    g.cycles(8);
    if (c.r[v0].d[0] != 0ull) {
        c.r[v0].d[0] = g.read16((selfAddr + 48u));
        g.cycles(4);
        if (c.r[v0].d[0] != 0ull) {
            std::int32_t index = 0;
            std::uint32_t offset = 0u;
            g.cycles(1);
            for (;;) {
                li(c, v0, g.read32((selfAddr + 52u)));
                g.cycles(3);
                li(c, a0, c.r[v0].w[0] + offset);
                co_await g.invoke(0x0013E860u, 0x002205D0u);
                c.r[a1].d[0] = c.r[v0].d[0];
                g.cycles(3);
                c.r[a0].d[0] = self;
                co_await g.invoke(0x00319350u, 0x002205DCu);
                const std::int64_t count = g.read16((selfAddr + 48u));
                ++index;
                const bool more = index < count;
                c.r[v0].d[0] = more ? 1ull : 0ull;
                g.cycles(5);
                offset += 28u;
                if (!more) break;
                co_await g.loop(0x002205C4u);
            }
        }
    }
    g.write32((selfAddr + 60u), 0u);
    li(c, a0, g.read32((selfAddr + 52u)));
    g.cycles(5);
    li(c, a1, 0x00140000u - 4816u);
    co_await g.invoke(0x00101F90u, 0x00220604u);
    g.write32((selfAddr + 52u), 0u);
    g.write16((selfAddr + 48u), static_cast<std::uint16_t>(0u));
    g.cycles(8);
    co_return c.r[v0].d[0];
}

// FUN_00320D80: llama a FUN_00322DF0; escribe 0x004CC580 en +0 y 0 en +4 y +8; llama a construct_array_001020B0 con el
// objeto + 32, a1 = 0x003207A0, a2 = 0x00320740, a3 = 32 y t0 = 127. Despues, desde el objeto + 32, en 126 elementos de
// 32 bytes escribe en +4 la direccion del siguiente. Al final escribe el objeto + 32 en +12 y devuelve el objeto.
Task FUN_00320D80(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t objeto = c.r[a0].d[0];
    const std::uint32_t base = static_cast<std::uint32_t>(objeto);
    g.cycles(5);
    co_await g.invoke(0x00322DF0u, 0x00320D94u);
    li(c, v0, 0x004D0000u - 14976u);
    g.write32(base, c.r[v0].w[0]);
    li(c, a0, base + 32u);
    li(c, a1, 0x00320000u + 1952u);
    li(c, a2, 0x00320000u + 1856u);
    li(c, a3, 32u);
    li(c, t0, 127u);
    g.write32(base + 4u, 0u);
    g.cycles(13);
    g.write32(base + 8u, 0u);
    co_await g.invoke(0x001020B0u, 0x00320DC8u);
    li(c, v1, 127u - 1u);
    g.cycles(4);
    li(c, a0, base + 32u);
    for (;;) {
        li(c, v0, c.r[a0].w[0] + 32u);
        li(c, v1, c.r[v1].w[0] - 1u);
        g.write32(c.r[a0].w[0] + 4u, c.r[v0].w[0]);
        c.r[a0].d[0] = c.r[v0].d[0];
        g.cycles(7);
        if (c.r[v1].d[0] == 0ull) {
            break;
        }
        co_await g.loop(0x00320DD8u);
    }
    g.cycles(1);
    li(c, v0, base + 32u);
    g.write32(base + 12u, c.r[v0].w[0]);
    c.r[v0].d[0] = objeto;
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// destruct_003251C0: si el a0 de entrada no es nulo, escribe 0x004CC780 en +52, llama a FUN_0031E2A0 (+208), FUN_00328010
// (+160) y FUN_00327EE0 (+112 y +64), todas con a1 = -1, y a FUN_00325760 (+0) con a1 = 0. Despues, si los 16 bits bajos
// del a1 de entrada son mayores que cero con signo, llama a operator_delete_00100400 con el objeto. Devuelve el a0 de
// entrada.
Task destruct_003251C0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t objeto = c.r[a0].d[0];
    const std::uint64_t modo = c.r[a1].d[0];
    g.cycles(7);
    if (objeto != 0ull) {
        const std::uint32_t base = static_cast<std::uint32_t>(objeto);
        li(c, a0, base + 208u);
        li(c, v0, 0x004CC780u);
        li(c, a1, 0u - 1u);
        g.cycles(6);
        g.write32(base + 52u, c.r[v0].w[0]);
        co_await g.invoke(0x0031E2A0u, 0x003251F4u);
        li(c, a0, base + 160u);
        g.cycles(3);
        li(c, a1, 0u - 1u);
        co_await g.invoke(0x00328010u, 0x00325200u);
        li(c, a0, base + 112u);
        g.cycles(3);
        li(c, a1, 0u - 1u);
        co_await g.invoke(0x00327EE0u, 0x0032520Cu);
        li(c, a0, base + 64u);
        g.cycles(3);
        li(c, a1, 0u - 1u);
        co_await g.invoke(0x00327EE0u, 0x00325218u);
        c.r[a0].d[0] = objeto;
        g.cycles(3);
        c.r[a1].d[0] = 0ull;
        co_await g.invoke(0x00325760u, 0x00325224u);
        g.cycles(4);
        c.r[v0].d[0] = objeto;
        if (static_cast<std::int16_t>(modo) <= 0) {
            g.cycles(5);
            co_return c.r[v0].d[0];
        }
        g.cycles(2);
        c.r[a0].d[0] = objeto;
        co_await g.invoke(0x00100400u, 0x0032523Cu);
    }
    c.r[v0].d[0] = objeto;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_0013EEA0: recibe un objeto (a0) con un estado en +0. Si el estado es 2, llama a get_game_001363C0 y despues a
// FUN_001218A0 con la palabra +12 del objeto menos la palabra +36 de lo devuelto; si el resultado (con signo) no es menor que
// 2, pone el estado en 3. Luego (siempre) relee el estado: si es 1 o 2 llama a get_game_001363C0. En todos los casos termina
// dejando en 0 las palabras +0 y +4.
Task FUN_0013EEA0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t objeto = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(objeto);
    li(c, v1, 2u);
    const std::uint32_t estado_inicial = g.read32(c.r[a0].w[0]);
    li(c, a0, estado_inicial);
    g.cycles(8);
    if (estado_inicial == 2u) {
        g.cycles(2);
        const std::uint64_t juego = co_await g.invoke(0x001363C0u, 0x0013EEF0u);
        const std::uint32_t restado = g.read32(static_cast<std::uint32_t>(juego) + 36u);
        li(c, v1, restado);
        const std::uint32_t total = g.read32(base + 12u);
        li(c, v0, total);
        g.cycles(4);
        const std::uint64_t resultado = co_await g.invoke(0x001218A0u, 0x0013EF00u, total - restado);
        g.cycles(3);
        if (static_cast<std::int64_t>(resultado) >= 2) {
            li(c, v1, 3u);
            g.cycles(3);
            g.write32(base, 3u);
        }
        co_await g.loop(0x0013EEC0u);
    }
    const std::uint32_t estado = g.read32(base);
    li(c, a0, estado);
    li(c, v1, 2u);
    g.cycles(4);
    if (estado != 2u) {
        li(c, v1, 1u);
        g.cycles(3);
        if (estado != 1u) {
            g.write32(base, 0u);
            g.cycles(3);
            g.write32(base + 4u, 0u);
            g.cycles(4);
            co_return c.r[v0].d[0];
        }
    }
    g.cycles(2);
    co_await g.invoke(0x001363C0u, 0x0013EF20u);
    g.cycles(2);
    g.write32(base, 0u);
    co_await g.loop(0x0013EEE0u);
    g.cycles(2);
    g.write32(base + 4u, 0u);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_0015B020: recibe un objeto (a0). Si el byte +12 no es cero, lo pone en 0 y, si el puntero +8 no es nulo, llama a la
// entrada +8 de la tabla en su +12 (a1 = 1); despues pone +8 en 0. A continuacion (siempre) pone +8 en 0; si el puntero +4 no
// es nulo llama a la entrada +8 de la tabla en su +60 (a1 = 1) y pone +4 en 0; si el puntero +0 no es nulo llama a la entrada
// +8 de la tabla en su +8 (a1 = 1) y pone +0 en 0.
Task FUN_0015B020(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t marca = g.read8(c.r[a0].w[0] + 12u);
    c.r[v1].d[0] = marca;
    g.cycles(6);
    const std::uint64_t objeto = g.arg(0);
    const std::uint32_t base = static_cast<std::uint32_t>(objeto);
    if (marca != 0u) {
        g.write8(base + 12u, 0u);
        const std::uint32_t hijo = g.read32(base + 8u);
        li(c, a0, hijo);
        g.cycles(4);
        if (hijo != 0u) {
            const std::uint32_t tabla = g.read32(hijo + 12u);
            const std::uint32_t destino = g.read32(tabla + 8u);
            g.cycles(4);
            co_await g.invoke(destino, 0x0015B0A0u, hijo, 1);
        }
        g.cycles(2);
        g.write32(base + 8u, 0u);
        co_await g.loop(0x0015B038u);
    }
    g.write32(base + 8u, 0u);
    const std::uint32_t segundo = g.read32(base + 4u);
    li(c, a0, segundo);
    g.cycles(4);
    if (segundo != 0u) {
        const std::uint32_t tabla = g.read32(segundo + 60u);
        const std::uint32_t destino = g.read32(tabla + 8u);
        g.cycles(4);
        co_await g.invoke(destino, 0x0015B058u, segundo, 1);
    }
    g.write32(base + 4u, 0u);
    const std::uint32_t primero = g.read32(base);
    li(c, a0, primero);
    g.cycles(4);
    if (primero != 0u) {
        const std::uint32_t tabla = g.read32(primero + 8u);
        const std::uint32_t destino = g.read32(tabla + 8u);
        g.cycles(4);
        co_await g.invoke(destino, 0x0015B078u, primero, 1);
    }
    g.cycles(2);
    g.write32(base, 0u);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_00318700: recorre las tres palabras en +0, +4 y +8 del a0 de entrada. Por cada una no nula lee la palabra +16 del
// objeto apuntado, llama con a1 = 1 a la funcion que esta en +8 de esa tabla y pone la palabra a cero.
Task FUN_00318700(Guest &g) {
    Cpu &c = *g.c;
    static constexpr std::uint32_t retornos[3] = {0x00318734u, 0x0031875Cu, 0x00318784u};
    const std::uint32_t base = c.r[a0].w[0];
    for (std::uint32_t i = 0u; i < 3u; ++i) {
        const std::uint32_t campo = base + i * 4u;
        li(c, a0, g.read32(campo));
        g.cycles(i == 0u ? 7 : 3);
        if (c.r[a0].d[0] != 0ull) {
            g.cycles(2);
            const std::uint32_t tabla = g.read32(c.r[a0].w[0] + 16u);
            const std::uint32_t metodo = g.read32(tabla + 8u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(metodo, retornos[i]);
            g.write32(campo, 0u);
            g.cycles(1);
        }
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// destruct_00321040: recibe un objeto (a0) y un valor (a1); con objeto nulo solo devuelve 0. Si no, escribe 0x004CC5B0 en +0. Si
// el byte +16 no era cero, llama a FUN_0031F260 (a0 = gp - 28664), luego, si el puntero +8 no es nulo, llama a la entrada +8
// de la tabla a la que apunta (a1 = 1), y despues llama a FUN_0031F2B0 (a0 = gp - 28664). Siempre llama a FUN_00322520
// (objeto, 0) y, si los 16 bits bajos de a1 son positivos con signo, a operator_delete_00100400. Devuelve el objeto.
Task destruct_00321040(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t objeto = g.arg(0);
    const std::uint64_t argumento = g.arg(1);
    const std::uint32_t base = static_cast<std::uint32_t>(objeto);
    g.cycles(7);
    if (objeto != 0ull) {
        const std::uint32_t marca = g.read8(base + 16u);
        c.r[v0].d[0] = marca;
        li(c, v1, 0x004CC5B0u);
        g.cycles(5);
        g.write32(base, 0x004CC5B0u);
        if (marca != 0u) {
            g.cycles(2);
            co_await g.invoke(0x0031F260u, 0x00321078u, c.r[gp].w[0] - 28664u);
            const std::uint32_t hijo = g.read32(base + 8u);
            li(c, a0, hijo);
            g.cycles(3);
            if (hijo != 0u) {
                const std::uint32_t tabla = g.read32(hijo);
                const std::uint32_t destino = g.read32(tabla + 8u);
                g.cycles(4);
                co_await g.invoke(destino, 0x00321094u, hijo, 1);
            }
            g.cycles(2);
            co_await g.invoke(0x0031F2B0u, 0x0032109Cu, c.r[gp].w[0] - 28664u);
        }
        g.cycles(3);
        co_await g.invoke(0x00322520u, 0x003210A8u, objeto, 0);
        const std::int16_t modo = static_cast<std::int16_t>(argumento);
        g.cycles(4);
        c.r[v0].d[0] = objeto;
        if (modo <= 0) {
            g.cycles(5);
            co_return c.r[v0].d[0];
        }
        g.cycles(2);
        co_await g.invoke(0x00100400u, 0x003210C0u, objeto);
    }
    c.r[v0].d[0] = objeto;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_0014A4D0: toma la entrada de 8 bytes numero (a1 & 0xFFFF) de la tabla cuyo puntero esta en a0+160. Si el
// flotante en a0+172 es igual a cero usa el segundo flotante de la entrada (+4); si no, llama a libm_sinf_0011D110 y
// libm_cosf_0011CE70 con ese angulo y calcula cos * entrada[+4] + sin * entrada[+0]. Multiplica el valor por el
// flotante en a0+176 y lo deja en f0.
Task FUN_0014A4D0(Guest &g) {
    Cpu &c = *g.c;
    c.f[12] = g.read32(c.r[a0].w[0] + 172u);
    c.f[0] = 0u;
    const std::uint64_t argA1 = c.r[a1].d[0];
    fpu_compare(c, fp::key(c.f[0]) == fp::key(c.f[12]));
    g.cycles(11);
    const std::uint32_t base = static_cast<std::uint32_t>(c.r[a0].d[0]);
    std::uint32_t valor;
    if (!(c.fcr31 & kFpuCondition)) {
        g.cycles(2);
        co_await g.invoke(0x0011D110u, 0x0014A524u);
        c.f[12] = g.read32(base + 172u);
        g.cycles(3);
        const std::uint32_t seno = c.f[0];
        co_await g.invoke(0x0011CE70u, 0x0014A530u);
        li(c, v0, g.read32(base + 160u));
        c.r[v1].d[0] = argA1 & 65535ull;
        li(c, v1, c.r[v1].w[0] << 3);
        li(c, v0, c.r[v0].w[0] + c.r[v1].w[0]);
        const std::uint32_t segundo = g.read32(c.r[v0].w[0] + 4u);
        const std::uint32_t primero = g.read32(c.r[v0].w[0]);
        c.facc = fp::ee::mul(c.fcr31, c.f[0], segundo);
        g.cycles(9);
        valor = fp::ee::madd(c.fcr31, c.facc, seno, primero);
        co_await g.loop(0x0014A510u);
    } else {
        li(c, v1, g.read32(base + 160u));
        c.r[v0].d[0] = argA1 & 65535ull;
        li(c, v0, c.r[v0].w[0] << 3);
        li(c, v0, c.r[v0].w[0] + c.r[v1].w[0]);
        valor = g.read32(c.r[v0].w[0] + 4u);
        g.cycles(5);
    }
    c.f[0] = g.read32(base + 176u);
    g.cycles(3);
    c.f[0] = fp::ee::mul(c.fcr31, valor, c.f[0]);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_0014A570: usa el par de floats en la tabla del puntero en +160, con indice igual a los 16 bits bajos de a1 (8 bytes por
// entrada). Si el float en +172 no es 0, calcula primero * cos - segundo * sin de ese angulo con libm_sinf_0011D110 y
// libm_cosf_0011CE70; si es 0, usa el primer float. Deja en f0 ese valor multiplicado por el float en +176.
Task FUN_0014A570(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t objeto = c.r[a0].w[0];
    std::uint32_t resultado;

    c.f[12] = g.read32(objeto + 172u);
    c.f[0] = 0u;
    fpu_compare(c, fp::key(c.f[0]) == fp::key(c.f[12]));
    g.cycles(11);
    const bool angulo_cero = (c.fcr31 & kFpuCondition) != 0;

    li(c, v0, g.read32(objeto + 160u));
    c.r[v1].d[0] = c.r[a1].d[0] & 65535ull;
    li(c, v1, c.r[v1].w[0] << 3);
    li(c, v0, c.r[v0].w[0] + c.r[v1].w[0]);
    const std::uint32_t entrada = c.r[v0].w[0];

    if (!angulo_cero) {
        const std::uint32_t primero = g.read32(entrada);
        g.cycles(7);
        const std::uint32_t segundo = g.read32(entrada + 4u);
        co_await g.invoke(0x0011D110u, 0x0014A5D8u);
        c.f[12] = g.read32(objeto + 172u);
        g.cycles(3);
        const std::uint32_t seno = c.f[0];
        co_await g.invoke(0x0011CE70u, 0x0014A5E4u);
        c.facc = fp::ee::mul(c.fcr31, primero, c.f[0]);
        g.cycles(3);
        resultado = fp::ee::msub(c.fcr31, c.facc, segundo, seno);
        co_await g.loop(0x0014A5B0u);
    } else {
        resultado = g.read32(entrada);
        g.cycles(5);
    }
    c.f[0] = g.read32(objeto + 176u);
    g.cycles(3);
    c.f[0] = fp::ee::mul(c.fcr31, resultado, c.f[0]);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_0014ABA0: sobre el objeto en a0 escribe el byte 0 en +24, 64 en +152, 0 en +156 y el byte 0 en +148. Llama a
// FUN_00327AB0 y FUN_00327AA0 con a0 = objeto + 48, y despues a FUN_0015F040, FUN_0015F030, FUN_0015F020 y FUN_0015F010
// con a0 = objeto + 256 y f12 = 0x3F800000.
Task FUN_0014ABA0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t objeto = c.r[a0].d[0];
    const std::uint32_t base = c.r[a0].w[0];
    li(c, a2, 1u);
    li(c, v0, 64u);
    c.r[a1].d[0] = 0ull;
    g.write8(base + 24u, static_cast<std::uint8_t>(0u));
    g.write32(base + 152u, c.r[v0].w[0]);
    c.r[a3].d[0] = 0ull;
    g.write32(base + 156u, 0u);
    c.r[t0].d[0] = c.r[a2].d[0];
    g.write8(base + 148u, static_cast<std::uint8_t>(0u));
    c.r[t1].d[0] = 0ull;
    g.cycles(16);
    li(c, a0, static_cast<std::uint32_t>(objeto) + 48u);
    co_await g.invoke(0x00327AB0u, 0x0014ABE0u);
    li(c, a0, static_cast<std::uint32_t>(objeto) + 48u);
    g.cycles(3);
    c.r[a1].d[0] = 0ull;
    co_await g.invoke(0x00327AA0u, 0x0014ABECu);

    // Deja 0x3F800000 en v0 y f12, y objeto + 256 en a0.
    const auto preparar_0014ABA0 = [&]() {
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x3F800000u);
        c.f[12] = c.r[v0].w[0];
        g.cycles(4);
        li(c, a0, static_cast<std::uint32_t>(objeto) + 256u);
    };
    preparar_0014ABA0();
    co_await g.invoke(0x0015F040u, 0x0014ABFCu);
    preparar_0014ABA0();
    co_await g.invoke(0x0015F030u, 0x0014AC0Cu);
    preparar_0014ABA0();
    co_await g.invoke(0x0015F020u, 0x0014AC1Cu);
    preparar_0014ABA0();
    co_await g.invoke(0x0015F010u, 0x0014AC2Cu);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_00148690: llama a FUN_00148740 y despues a la funcion de la tabla (puntero en +24, entrada en +16) con el objeto
// desplazado 16 bytes y el segundo argumento. Luego recorre la lista que empieza en +8 (siguiente en +16): por cada nodo llama
// a la funcion en +32 de la tabla (puntero en +16) del puntero en +12; si devuelve 0, llama ademas a la funcion en +16 de la
// tabla (puntero en +8) del nodo, con el nodo y el segundo argumento.
Task FUN_00148690(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t objeto = c.r[a0].w[0];
    const std::uint64_t parametro = c.r[a1].d[0];

    g.cycles(7);
    co_await g.invoke(0x00148740u, 0x001486ACu);
    const std::uint32_t tabla = g.read32(objeto + 24u);
    li(c, a0, objeto + 16u);
    const std::uint32_t metodo = g.read32(tabla + 16u);
    g.cycles(5);
    c.r[a1].d[0] = parametro;
    co_await g.invoke(metodo, 0x001486C0u);

    std::uint64_t nodo = word(g.read32(objeto + 8u));
    g.cycles(3);
    if (nodo != 0ull) {
        while (true) {
            li(c, a0, g.read32(static_cast<std::uint32_t>(nodo) + 12u));
            const std::uint32_t tabla_elemento = g.read32(c.r[a0].w[0] + 16u);
            const std::uint32_t consulta = g.read32(tabla_elemento + 32u);
            g.cycles(5);
            co_await g.invoke(consulta, 0x001486E0u);
            g.cycles(2);
            if (c.r[v0].d[0] == 0ull) {
                const std::uint32_t tabla_nodo = g.read32(static_cast<std::uint32_t>(nodo) + 8u);
                c.r[a0].d[0] = nodo;
                const std::uint32_t metodo_nodo = g.read32(tabla_nodo + 16u);
                g.cycles(5);
                c.r[a1].d[0] = parametro;
                co_await g.invoke(metodo_nodo, 0x00148714u);
                g.cycles(2);
                co_await g.loop(0x001486E8u);
            }
            nodo = word(g.read32(static_cast<std::uint32_t>(nodo) + 16u));
            g.cycles(3);
            if (nodo == 0ull) {
                break;
            }
            co_await g.loop(0x001486CCu);
        }
        g.cycles(1);
    }
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// destruct_0014D8A0: si el objeto (a0) no es 0: escribe 0x004BA238 en +12; si el word en +0 no es 0, llama por puntero (tabla
// en +24 de ese word, entrada +8) con a1 = 1, y escribe 0 en +0; si el word en +4 no es 0, llama por puntero (tabla en
// +20, entrada +8) con a1 = 1; llama a FUN_00276190 y escribe 0 en +4; si los 16 bits bajos de a1, con signo, son
// mayores que 0, llama a operator_delete_00100400. Devuelve el objeto.
Task destruct_0014D8A0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t objeto = c.r[a0].d[0];
    const std::uint64_t argumento = c.r[a1].d[0];
    const std::uint32_t base = static_cast<std::uint32_t>(objeto);
    g.cycles(7);
    if (objeto != 0ull) {
        li(c, v0, 0x004C0000u - 24008u);
        g.write32(base + 12u, c.r[v0].w[0]);
        li(c, a0, g.read32(base));
        g.cycles(6);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t tabla = g.read32(c.r[a0].w[0] + 24u);
            const std::uint32_t destino = g.read32(tabla + 8u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(destino, 0x0014D8E4u);
        }
        g.write32(base, 0u);
        li(c, a0, g.read32(base + 4u));
        g.cycles(4);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t tabla = g.read32(c.r[a0].w[0] + 20u);
            const std::uint32_t destino = g.read32(tabla + 8u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(destino, 0x0014D904u);
        }
        c.r[a0].d[0] = objeto;
        g.cycles(3);
        g.write32(base + 4u, 0u);
        co_await g.invoke(0x00276190u, 0x0014D910u);
        c.r[v0].sd[0] = static_cast<std::int16_t>(argumento);
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            c.r[a0].d[0] = objeto;
            co_await g.invoke(0x00100400u, 0x0014D928u);
        }
    }
    c.r[v0].d[0] = objeto;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// destruct_00317CE0: si a0 no es cero, escribe 0x004CBF20 en a0+176 y 0x004CBF30 en a0+196, llama a FUN_00318CD0 con
// a0+592 y -1, a FUN_00321DF0 con a0+564 y 0 (solo si a0+560 no es cero), a FUN_00317490 con a0+192 y 0, y a
// FUN_0031A580 con a0 y 0; despues, si los 16 bits bajos de a1 con signo son mayores que cero, llama a
// operator_delete_00100400 con a0. Devuelve a0.
Task destruct_00317CE0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t objeto = c.r[a0].d[0];
    const std::uint64_t argA1 = c.r[a1].d[0];
    const std::uint32_t base = static_cast<std::uint32_t>(objeto);
    g.cycles(7);
    if (objeto != 0ull) {
        li(c, v1, 0x004CBF20u);
        li(c, v0, 0x004CBF30u);
        g.write32(base + 176u, c.r[v1].w[0]);
        li(c, a0, base + 592u);
        g.write32(base + 196u, c.r[v0].w[0]);
        g.cycles(9);
        li(c, a1, 0u - 1u);
        co_await g.invoke(0x00318CD0u, 0x00317D20u);
        li(c, v0, base + 560u);
        g.cycles(3);
        const bool hay560 = c.r[v0].d[0] != 0ull;
        li(c, a0, base + 192u);
        if (hay560) {
            li(c, a0, base + 564u);
            g.cycles(3);
            c.r[a1].d[0] = 0ull;
            co_await g.invoke(0x00321DF0u, 0x00317D38u);
            li(c, a0, base + 192u);
            g.cycles(1);
        }
        g.cycles(2);
        c.r[a1].d[0] = 0ull;
        co_await g.invoke(0x00317490u, 0x00317D44u);
        c.r[a0].d[0] = objeto;
        g.cycles(3);
        c.r[a1].d[0] = 0ull;
        co_await g.invoke(0x0031A580u, 0x00317D50u);
        g.cycles(4);
        c.r[v0].d[0] = objeto;
        if (static_cast<std::int16_t>(argA1) <= 0) {
            g.cycles(5);
            co_return c.r[v0].d[0];
        }
        g.cycles(2);
        c.r[a0].d[0] = objeto;
        co_await g.invoke(0x00100400u, 0x00317D68u);
    }
    c.r[v0].d[0] = objeto;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_00327070: llama a FUN_0031F2B0 con a0 = gp - 28664. Despues recorre la lista que empieza en la palabra +4 del a0 de
// entrada, enlazada por +4, mientras la palabra +12 del nodo sea menor (con signo) que la palabra +12 del a1 de entrada.
// Recuerda el ultimo elemento pasado (al inicio, el a0 de entrada) y llama a FUN_00326B70 con a0 = a1 de entrada. Si el
// recorrido se detuvo en un nodo no nulo, llama a FUN_00326ED0 con a0 = a1 de entrada y a1 = ese nodo. Luego llama a
// FUN_00326ED0 con a0 = el elemento recordado y a1 = a1 de entrada, y por ultimo a FUN_0031F260 con a0 = gp - 28664.
Task FUN_00327070(Guest &g) {
    Cpu &c = *g.c;
    std::uint64_t anterior = c.r[a0].d[0];
    const std::uint64_t nuevo = c.r[a1].d[0];
    li(c, a0, c.r[gp].w[0] - 28664u);
    g.cycles(9);
    co_await g.invoke(0x0031F2B0u, 0x00327094u);
    std::uint64_t nodo = word(g.read32(static_cast<std::uint32_t>(anterior) + 4u));
    li(c, v0, g.read32(static_cast<std::uint32_t>(nuevo) + 12u));
    g.cycles(2);
    for (;;) {
        c.r[v1].d[0] = nodo == 0ull ? 1ull : 0ull;
        g.cycles(4);
        if (nodo == 0ull) {
            break;
        }
        li(c, v1, g.read32(static_cast<std::uint32_t>(nodo) + 12u));
        g.cycles(4);
        if (c.r[v1].sd[0] >= c.r[v0].sd[0]) {
            break;
        }
        anterior = nodo;
        g.cycles(3);
        nodo = word(g.read32(static_cast<std::uint32_t>(nodo) + 4u));
        co_await g.loop(0x0032709Cu);
    }
    g.cycles(2);
    c.r[a0].d[0] = nuevo;
    co_await g.invoke(0x00326B70u, 0x003270D0u);
    g.cycles(2);
    c.r[a0].d[0] = anterior;
    if (nodo != 0ull) {
        c.r[a1].d[0] = nodo;
        g.cycles(3);
        c.r[a0].d[0] = nuevo;
        co_await g.invoke(0x00326ED0u, 0x003270E4u);
        c.r[a0].d[0] = anterior;
        g.cycles(1);
    }
    g.cycles(2);
    c.r[a1].d[0] = nuevo;
    co_await g.invoke(0x00326ED0u, 0x003270F0u);
    g.cycles(2);
    li(c, a0, c.r[gp].w[0] - 28664u);
    co_await g.invoke(0x0031F260u, 0x003270F8u);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_0013D2B0: si el word en +16 del objeto es 0: cuando el u16 en +8 no es 0 y el word en +12 no es 0, suma la
// direccion del objeto al word en +12. Despues llama a FUN_0013D360 una vez por cada elemento de 48 bytes (cantidad en
// el u16 en +8, releida tras cada llamada). Al final escribe 1 en +16.
Task FUN_0013D2B0(Guest &g) {
    Cpu &c = *g.c;
    li(c, v1, g.read32(c.r[a0].w[0] + 16u));
    g.cycles(8);
    const std::uint64_t objeto = c.r[a0].d[0];
    const std::uint32_t base = static_cast<std::uint32_t>(objeto);
    if (c.r[v1].d[0] == 0ull) {
        c.r[v1].d[0] = g.read16(base + 8u);
        g.cycles(3);
        if (c.r[v1].d[0] != 0ull) {
            li(c, v1, g.read32(base + 12u));
            g.cycles(3);
            if (c.r[v1].d[0] != 0ull) {
                li(c, v1, base + c.r[v1].w[0]);
                g.cycles(3);
                g.write32(base + 12u, c.r[v1].w[0]);
                co_await g.loop(0x0013D2E8u);
            }
            c.r[v1].d[0] = g.read16(base + 8u);
            g.cycles(4);
            if (c.r[v1].d[0] != 0ull) {
                g.cycles(1);
                for (std::uint32_t indice = 0u;; ++indice) {
                    li(c, v0, g.read32(base + 12u));
                    c.r[a1].d[0] = objeto;
                    g.cycles(4);
                    li(c, a0, c.r[v0].w[0] + indice * 48u);
                    co_await g.invoke(0x0013D360u, 0x0013D30Cu);
                    const std::uint32_t cantidad = g.read16(base + 8u);
                    c.r[v1].d[0] = indice + 1u < cantidad ? 1ull : 0ull;
                    g.cycles(5);
                    if (c.r[v1].d[0] == 0ull) {
                        break;
                    }
                    co_await g.loop(0x0013D2FCu);
                }
            }
        }
        li(c, v1, 1u);
        g.write32(base + 16u, c.r[v1].w[0]);
        g.cycles(4);
    } else {
        g.cycles(1);
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_0014F080: si el valor de 16 bits en a0+866 es cero devuelve 65535. Si no, llama a FUN_0013FF40 sobre los elementos de
// 272 bytes cuya base esta en a0+868, con el a1 recibido, y devuelve el indice del primero en que el resultado no es cero.
// Devuelve 65535 si ninguno cumple. La cantidad a0+866 se vuelve a leer en cada vuelta.
Task FUN_0014F080(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t arg1 = c.r[a1].d[0];
    const std::uint64_t count = g.read16((c.r[a0].w[0] + 866u));
    const std::uint32_t self = c.r[a0].w[0];
    c.r[v0].d[0] = count != 0ull ? 1ull : 0ull;
    g.cycles(11);
    if (count == 0ull) {
        c.r[v0].d[0] = 65535ull;
        g.cycles(8);
        co_return c.r[v0].d[0];
    }
    std::uint32_t index = 0u;
    for (;;) {
        const std::uint32_t base = g.read32((self + 868u));
        const std::uint32_t offset = index * 272u;
        li(c, v0, base);
        li(c, v1, offset);
        li(c, a0, base + offset);
        c.r[a1].d[0] = arg1;
        g.cycles(8);
        co_await g.invoke(0x0013FF40u, 0x0014F0D4u);
        const bool found = c.r[v0].d[0] != 0ull;
        g.cycles(4);
        if (found) {
            c.r[v0].d[0] = index;
            g.cycles(8);
            co_return c.r[v0].d[0];
        }
        const std::uint64_t currentCount = g.read16((self + 866u));
        li(c, v1, index + 1u);
        index = (index + 1u) & 65535u;
        const bool more = index < currentCount;
        c.r[v0].d[0] = more ? 1ull : 0ull;
        g.cycles(6);
        if (!more) break;
        co_await g.loop(0x0014F0B4u);
    }
    g.cycles(2);
    co_await g.loop(0x0014F0ACu);
    c.r[v0].d[0] = 65535ull;
    g.cycles(8);
    co_return c.r[v0].d[0];
}

// FUN_0014F6B0: llama a FUN_0013EE30 con la palabra en +256 del objeto; solo si devuelve 1 hace el resto. Si la palabra en
// +876 no es 0, llama a FUN_002B74D0 y la pone a 0. Si el segundo argumento es 0, lo sustituye por la palabra en +12 de lo que
// devuelve get_game_001363C0. Despues llama a FUN_00319DC0 con ese valor y a FUN_001505F0 con el objeto y ese valor.
Task FUN_0014F6B0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t objeto = c.r[a0].d[0];
    std::uint64_t valor = c.r[a1].d[0];

    // Deja en a1 el objeto desplazado 288 bytes, o 0 si el objeto es nulo.
    auto cargar_a1_0014F6B0 = [&]() {
        c.r[a1].d[0] = objeto;
        if (objeto != 0ull) {
            li(c, a1, static_cast<std::uint32_t>(objeto) + 288u);
            g.cycles(1);
        }
    };

    li(c, a0, g.read32(c.r[a0].w[0] + 256u));
    g.cycles(8);
    co_await g.invoke(0x0013EE30u, 0x0014F6D0u);
    li(c, v1, 1u);
    g.cycles(3);
    if (c.r[v0].d[0] == c.r[v1].d[0]) {
        li(c, a0, g.read32(static_cast<std::uint32_t>(objeto) + 876u));
        g.cycles(3);
        if (c.r[a0].d[0] != 0ull) {
            g.cycles(2);
            cargar_a1_0014F6B0();
            g.cycles(2);
            co_await g.invoke(0x002B74D0u, 0x0014F6FCu);
            g.write32(static_cast<std::uint32_t>(objeto) + 876u, 0u);
            g.cycles(1);
        }
        g.cycles(2);
        if (valor == 0ull) {
            g.cycles(2);
            co_await g.invoke(0x001363C0u, 0x0014F738u);
            g.cycles(2);
            valor = word(g.read32(c.r[v0].w[0] + 12u));
            co_await g.loop(0x0014F708u);
        }
        g.cycles(2);
        cargar_a1_0014F6B0();
        g.cycles(2);
        c.r[a0].d[0] = valor;
        co_await g.invoke(0x00319DC0u, 0x0014F71Cu);
        c.r[a0].d[0] = objeto;
        g.cycles(3);
        c.r[a1].d[0] = valor;
        co_await g.invoke(0x001505F0u, 0x0014F728u);
        g.cycles(2);
    } else {
        g.cycles(1);
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// lote l109.

// FUN_00153120: llama a la funcion de [[a0+8]+124] con a1 = 0, a2 = 0, a3 = cvt_w_s(f12)
// y t0 = cvt_w_s(f13).
Task FUN_00153120(Guest &g) {
    Cpu &c = *g.c;
    c.r[a1].d[0] = 0ull;
    c.f[0] = fp::cvt_w_s(c.f[12]);
    const std::uint32_t vtable = g.read32(c.r[a0].w[0] + 8u);
    li(c, a3, c.f[0]);
    const std::uint32_t method = g.read32(vtable + 124u);
    c.f[0] = fp::cvt_w_s(c.f[13]);
    li(c, t0, c.f[0]);
    g.cycles(11);
    c.r[a2].d[0] = 0ull;
    co_await g.invoke(method, 0x0015314Cu);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// construct_00140060: llama a FUN_002B7680, escribe 0x004B9A60 en a0+144 y 0 en a0+160, llama a
// mat4_set_identity_00322CE0 con a0+208 y pone a 0 el byte a0+166. Devuelve a0 de entrada.
Task construct_00140060(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t object = c.r[a0].d[0];
    const std::uint32_t base = static_cast<std::uint32_t>(object);
    g.cycles(5);
    co_await g.invoke(0x002B7680u, 0x00140074u);
    li(c, a0, base + 208u);
    li(c, v0, 0x004C0000u - 26016u);
    g.write32(base + 144u, c.r[v0].w[0]);
    g.cycles(6);
    g.write32(base + 160u, 0u);
    co_await g.invoke(0x00322CE0u, 0x0014008Cu);
    g.write8(base + 166u, 0u);
    g.cycles(6);
    c.r[v0].d[0] = object;
    co_return c.r[v0].d[0];
}

// FUN_00318BD0: llama a la funcion en +16 de la tabla que esta en +24 del objeto (a0), con el objeto +16, y despues a
// FUN_00316640 con el objeto y el a1 recibido.
Task FUN_00318BD0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t objectReg = c.r[a0].d[0];
    const std::uint32_t object = static_cast<std::uint32_t>(objectReg);
    const std::uint32_t vtable = g.read32(object + 24u);
    const std::uint64_t argument = c.r[a1].d[0];
    const std::uint32_t method = g.read32(vtable + 16u);
    g.cycles(10);
    li(c, a0, object + 16u);
    co_await g.invoke(method, 0x00318BF8u);
    c.r[a0].d[0] = objectReg;
    g.cycles(3);
    c.r[a1].d[0] = argument;
    co_await g.invoke(0x00316640u, 0x00318C04u);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_00329D40: llama a FUN_00329B50 y despues escribe en el objeto (a0 de entrada): +32 la constante
// 0x004CCAA0, +64 el f12 de entrada y +16 la palabra 2. Devuelve el objeto.
Task FUN_00329D40(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t object = c.r[a0].d[0];
    const std::uint32_t base = static_cast<std::uint32_t>(object);
    g.cycles(7);
    const std::uint32_t inputF12 = c.f[12];
    co_await g.invoke(0x00329B50u, 0x00329D5Cu);
    g.write32(base + 32u, 0x004D0000u - 13664u);
    g.write32(base + 64u, inputF12);
    g.write32(base + 16u, 2u);
    c.r[v0].d[0] = object;
    g.cycles(12);
    co_return c.r[v0].d[0];
}

// construct_0032CF90: llama a construct_003169D0 y despues escribe ceros en a0+144 y a0+148, 0x004CCE00 en a0+0 y 0x004CCE28
// en a0+64. Devuelve a0 de entrada.
Task construct_0032CF90(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t object = c.r[a0].d[0];
    const std::uint32_t base = static_cast<std::uint32_t>(object);
    g.cycles(5);
    co_await g.invoke(0x003169D0u, 0x0032CFA4u);
    g.write32(base + 144u, 0u);
    g.write32(base + 148u, 0u);
    g.write32(base, 0x004D0000u - 12800u);
    g.write32(base + 64u, 0x004D0000u - 12760u);
    g.cycles(13);
    c.r[v0].d[0] = object;
    co_return c.r[v0].d[0];
}

// FUN_00324FF0: arma en sp+16..sp+31 el bloque {0, 0, palabra en a1+8, palabra en a1+12}, lo copia en dos accesos de 64 bits
// a a0+272 y a0+280, y llama a FUN_0031E1C0 con a0 + 208 y a1 = 0.
Task FUN_00324FF0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t pila = c.r[sp].w[0];
    const std::uint32_t origen = c.r[a1].w[0];
    const std::uint32_t destino = c.r[a0].w[0];

    li(c, a2, g.read32(origen + 12u));
    g.write32(pila + 16u, 0u);
    li(c, v1, g.read32(origen + 8u));
    g.write32(pila + 20u, 0u);
    const auto primera = ld64(pila + 16u);
    g.write32(pila + 28u, c.r[a2].w[0]);
    g.write32(pila + 24u, c.r[v1].w[0]);
    c.r[a1].d[0] = 0ull;
    st64(destino + 272u, primera);
    c.r[v0].d[0] = ld64(pila + 24u);
    st64(destino + 280u, c.r[v0].d[0]);
    g.cycles(15);
    li(c, a0, destino + 208u);
    co_await g.invoke(0x0031E1C0u, 0x0032502Cu);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_00153490: llama a FUN_001535B0 con f12..f14 = palabras en a1+0, a1+4 y a1+8, f15 = (a2+8) - (a2+0),
// f16 = (a2+12) - (a2+4) y a1 = a3.
Task FUN_00153490(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t pares = c.r[a2].w[0];
    const std::uint32_t origen = c.r[a1].w[0];
    const std::uint32_t valor8 = g.read32(pares + 8u);
    const std::uint32_t valor0 = g.read32(pares);
    const std::uint32_t valor12 = g.read32(pares + 12u);
    c.f[0] = g.read32(pares + 4u);
    c.f[12] = g.read32(origen);
    c.f[13] = g.read32(origen + 4u);
    c.f[14] = g.read32(origen + 8u);
    c.f[15] = fp::ee::sub(c.fcr31, valor8, valor0);
    c.f[16] = fp::ee::sub(c.fcr31, valor12, c.f[0]);
    c.r[a1].d[0] = c.r[a3].d[0];
    g.cycles(13);
    co_await g.invoke(0x001535B0u, 0x001534C4u);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_00316DE0: escribe a1 en a0+0 y 0x4CBE80 en a0+4; si a1 no es cero, llama a 0x00316F30 con (a1, a0, -1).
// Devuelve a0.
Task FUN_00316DE0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t objeto = c.r[a0].d[0];
    const std::uint64_t arg1 = c.r[a1].d[0];
    li(c, v0, 0x004CBE80u);
    g.write32(objeto, static_cast<std::uint32_t>(arg1));
    g.cycles(9);
    g.write32(objeto + 4u, 0x004CBE80u);
    if (arg1 != 0ull) {
        g.cycles(4);
        co_await g.invoke(0x00316F30u, 0x00316E14u, arg1, objeto, -1);
    }
    g.cycles(5);
    co_return objeto;
}

// FUN_001505F0: llama a FUN_0013EE30 con a0 = la palabra en a0+256. Si devuelve 1, guarda 2 en +0 de esa direccion, llama
// a get_game_001363C0, copia la palabra en +36 de su resultado a +12 y llama a g.loop(0x00150614).
Task FUN_001505F0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t objeto = word(g.read32(c.r[a0].w[0] + 256u));
    const std::uint32_t base = static_cast<std::uint32_t>(objeto);
    g.cycles(6);
    c.r[a0].d[0] = objeto;
    co_await g.invoke(0x0013EE30u, 0x00150608u);

    li(c, v1, 1u);
    g.cycles(3);
    if (c.r[v0].d[0] == 1ull) {
        li(c, v0, 2u);
        g.cycles(3);
        g.write32(base, c.r[v0].w[0]);
        co_await g.invoke(0x001363C0u, 0x00150628u);

        li(c, v1, g.read32(c.r[v0].w[0] + 36u));
        g.cycles(3);
        g.write32(base + 12u, c.r[v1].w[0]);
        co_await g.loop(0x00150614u);
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_001891A0: llama a FUN_0013EE30 con la palabra de a0+76. Si devuelve 1, llama a la funcion guardada en +44 de
// la tabla apuntada por a0+72, con a0 = a0+64.
Task FUN_001891A0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = c.r[a0].w[0];
    g.cycles(6);
    li(c, a0, g.read32(c.r[a0].w[0] + 76u));
    co_await g.invoke(0x0013EE30u, 0x001891B8u);
    li(c, v1, 1u);
    g.cycles(3);
    if (c.r[v0].d[0] == c.r[v1].d[0]) {
        const std::uint32_t table = g.read32(object + 72u);
        const std::uint32_t method = g.read32(table + 44u);
        g.cycles(4);
        li(c, a0, object + 64u);
        co_await g.invoke(method, 0x001891DCu);
        g.cycles(2);
        co_await g.loop(0x001891C4u);
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_003170A0: si la palabra en a0+44 no es cero, llama a 0x0031A640 con 0x00527570 y luego a 0x00316E30 con a0 y la
// palabra de a0+44 leida de nuevo. Pasa por el punto de corte 0x003170B8; no repite el cuerpo.
Task FUN_003170A0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t objeto = c.r[a0].d[0];
    li(c, v1, g.read32(objeto + 44u));
    g.cycles(6);
    if (c.r[v1].d[0] != 0ull) {
        g.cycles(3);
        co_await g.invoke(0x0031A640u, 0x003170CCu, 0x00527570u);

        const std::uint32_t valor = g.read32(objeto + 44u);
        g.cycles(3);
        co_await g.invoke(0x00316E30u, 0x003170D8u, objeto, valor);
        g.cycles(2);
        co_await g.loop(0x003170B8u);
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_0013F690: si a0 no es 0, escribe 0x004B9A20 como tabla virtual y, si los 16 bits bajos de a1 (con signo) son
// mayores que 0, llama a operator delete. Devuelve a0.
Task FUN_0013F690(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t s0_luchador = c.r[a0].d[0];
    g.cycles(6);
    if (s0_luchador != 0ull) {
        c.r[v0].sd[0] = static_cast<std::int16_t>(c.r[a1].d[0]);
        li(c, v1, 0x004C0000u - 26080u);
        g.cycles(6);
        g.write32(static_cast<std::uint32_t>(s0_luchador) + luchador::tabla_virtual, c.r[v1].w[0]);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            co_await g.invoke(0x00100400u, 0x0013F6C8u);
        }
    }
    c.r[v0].d[0] = s0_luchador;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_00318980: copia las palabras en a1+12, a1+28, a1+44 y a1+60 a sp+32..sp+44, llama a vec4_dot_00323D60 con
// a0 = sp+32 y a1 = a0+112, y escribe f0 en a0+136.
Task FUN_00318980(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = c.r[a0].w[0];
    const std::uint32_t origen = c.r[a1].w[0];
    const std::uint32_t palabra60 = g.read32(origen + 60u);
    const std::uint32_t palabra44 = g.read32(origen + 44u);
    const std::uint32_t palabra28 = g.read32(origen + 28u);
    c.f[0] = g.read32(origen + 12u);
    li(c, a0, c.r[sp].w[0] + 32u);
    g.write32(c.r[sp].w[0] + 44u, palabra60);
    g.write32(c.r[sp].w[0] + 40u, palabra44);
    g.write32(c.r[sp].w[0] + 36u, palabra28);
    g.write32(c.r[sp].w[0] + 32u, c.f[0]);
    li(c, a1, base + 112u);
    g.cycles(15);
    co_await g.invoke(0x00323D60u, 0x003189BCu);
    g.write32(base + 136u, c.f[0]);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_0014BB80: si el byte a0+148 es 0, lo pone a 1, llama a la funcion de [[a0+56]+12] con a0+48,
// llama a FUN_0014CB00 con la palabra a0+160 y pone a 0 la palabra a0+208.
Task FUN_0014BB80(Guest &g) {
    Cpu &c = *g.c;
    c.r[v1].d[0] = g.read8(c.r[a0].w[0] + 148u);
    g.cycles(6);
    const std::uint32_t base = c.r[a0].w[0];
    if (c.r[v1].d[0] == 0ull) {
        li(c, v0, 1u);
        g.write8(base + 148u, static_cast<std::uint8_t>(c.r[v0].w[0]));
        const std::uint32_t vtable = g.read32(base + 56u);
        const std::uint32_t method = g.read32(vtable + 12u);
        g.cycles(6);
        li(c, a0, base + 48u);
        co_await g.invoke(method, 0x0014BBB0u);
        g.cycles(2);
        li(c, a0, g.read32(base + 160u));
        co_await g.invoke(0x0014CB00u, 0x0014BBB8u);
        g.write32(base + 208u, 0u);
        g.cycles(1);
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_0014D9B0: llama a FUN_0013EE30 con a0 = palabra en a0+256. Devuelve 1 si el resultado es 0 o 3, y 0 en
// cualquier otro caso.
Task FUN_0014D9B0(Guest &g) {
    Cpu &c = *g.c;
    li(c, a0, g.read32(c.r[a0].w[0] + 256u));
    g.cycles(6);
    co_await g.invoke(0x0013EE30u, 0x0014D9C8u);
    li(c, v1, 3u);
    g.cycles(3);
    if (c.r[v0].d[0] != c.r[v1].d[0]) {
        g.cycles(2);
        if (c.r[v0].d[0] != 0ull) {
            c.r[v0].d[0] = 0ull;
            g.cycles(6);
            co_return c.r[v0].d[0];
        }
    }
    c.r[v0].d[0] = 1ull;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_0014ECC0: llama a FUN_0013EE30 con a0 = palabra a0+256. Devuelve 1 si el resultado es 3 o 0,
// y 0 en otro caso.
Task FUN_0014ECC0(Guest &g) {
    Cpu &c = *g.c;
    li(c, a0, g.read32(c.r[a0].w[0] + 256u));
    g.cycles(6);
    co_await g.invoke(0x0013EE30u, 0x0014ECD8u);
    li(c, v1, 3u);
    g.cycles(3);
    const std::uint64_t result = c.r[v0].d[0];
    g.cycles(result == 3ull ? 6 : 8);
    c.r[v0].d[0] = (result == 3ull || result == 0ull) ? 1ull : 0ull;
    co_return c.r[v0].d[0];
}

// FUN_00148E90: si la palabra en a0+180 no es cero, guarda a1 en a0+144, llama a la funcion en +12 de la tabla en a0+8,
// llama a FUN_00148890 con a0 = la palabra en +144 y a1 = el a0 de entrada, y llama a g.loop(0x00148EA8).
Task FUN_00148E90(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t estado = g.read32(c.r[a0].w[0] + 180u);
    li(c, v1, estado);
    g.cycles(6);

    if (estado != 0u) {
        const std::uint64_t objeto = c.r[a0].d[0];
        const std::uint32_t base = static_cast<std::uint32_t>(objeto);
        g.write32(base + 144u, c.r[a1].w[0]);
        const std::uint32_t tabla = g.read32(base + 8u);
        const std::uint32_t destino = g.read32(tabla + 12u);
        g.cycles(5);
        co_await g.invoke(destino, 0x00148EC4u);

        li(c, a0, g.read32(base + 144u));
        g.cycles(3);
        c.r[a1].d[0] = objeto;
        co_await g.invoke(0x00148890u, 0x00148ED0u);
        g.cycles(2);
        co_await g.loop(0x00148EA8u);
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_001499C0: si la palabra en a0+180 no es cero, guarda a1 en a0+144, llama a la funcion cuya direccion esta en
// (palabra en a0+8)+12 y luego a 0x00148890 con la palabra de a0+144 y con a0. Pasa por el punto de corte 0x001499D8;
// no repite el cuerpo.
Task FUN_001499C0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t objeto = c.r[a0].d[0];
    li(c, v1, g.read32(objeto + 180u));
    g.cycles(6);
    if (c.r[v1].d[0] != 0ull) {
        g.write32(objeto + 144u, c.r[a1].w[0]);
        const std::uint32_t tabla = g.read32(objeto + 8u);
        const std::uint32_t destino = g.read32(tabla + 12u);
        g.cycles(5);
        co_await g.invoke(destino, 0x001499F4u);

        const std::uint32_t guardado = g.read32(objeto + 144u);
        g.cycles(3);
        co_await g.invoke(0x00148890u, 0x00149A00u, guardado, objeto);
        g.cycles(2);
        co_await g.loop(0x001499D8u);
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_0014B080: si la palabra en +160 del objeto (a0) no es 0, guarda a1 en +144, llama a la funcion en +12 de la tabla
// que esta en +8, llama a FUN_00148890 con la palabra en +144 y el objeto, y pasa por g.loop(0x0014B098).
Task FUN_0014B080(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t objectReg = c.r[a0].d[0];
    const std::uint32_t object = static_cast<std::uint32_t>(objectReg);
    li(c, v1, g.read32(object + 160u));
    g.cycles(6);
    if (c.r[v1].d[0] != 0ull) {
        g.write32(object + 144u, c.r[a1].w[0]);
        const std::uint32_t vtable = g.read32(object + 8u);
        const std::uint32_t method = g.read32(vtable + 12u);
        g.cycles(5);
        co_await g.invoke(method, 0x0014B0B4u);
        li(c, a0, g.read32(object + 144u));
        g.cycles(3);
        c.r[a1].d[0] = objectReg;
        co_await g.invoke(0x00148890u, 0x0014B0C0u);
        g.cycles(2);
        co_await g.loop(0x0014B098u);
    }
    g.cycles(2);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_00324660: escribe 0x004CC710 en a0+152, llama a FUN_003276D0, y despues guarda a3 (+136), a1 (+140),
// a2 (+144) y ceros en +128, +132 y +148. Devuelve a0 de entrada.
Task FUN_00324660(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t object = c.r[a0].d[0];
    const std::uint64_t arg1 = c.r[a1].d[0];
    const std::uint64_t arg2 = c.r[a2].d[0];
    const std::uint64_t arg3 = c.r[a3].d[0];
    const std::uint32_t base = static_cast<std::uint32_t>(object);
    li(c, v0, 0x004D0000u - 14576u);
    g.cycles(14);
    g.write32(base + 152u, c.r[v0].w[0]);
    co_await g.invoke(0x003276D0u, 0x00324698u);
    g.write32(base + 136u, static_cast<std::uint32_t>(arg3));
    g.write32(base + 140u, static_cast<std::uint32_t>(arg1));
    g.write32(base + 144u, static_cast<std::uint32_t>(arg2));
    g.write32(base + 128u, 0u);
    g.write32(base + 132u, 0u);
    g.write32(base + 148u, 0u);
    g.cycles(14);
    c.r[v0].d[0] = object;
    co_return c.r[v0].d[0];
}

// FUN_001883E0: toma el objeto de la palabra en a0 y llama a FUN_0013EE30 con su palabra en +76. Si devuelve 1, llama a
// la funcion en +44 de la tabla que esta en +72 del objeto, con el objeto +64, y pasa por g.loop(0x00188404).
Task FUN_001883E0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = g.read32(c.r[a0].w[0]);
    g.cycles(6);
    li(c, a0, g.read32(object + 76u));
    co_await g.invoke(0x0013EE30u, 0x001883F8u);
    li(c, v1, 1u);
    g.cycles(3);
    if (c.r[v0].d[0] == c.r[v1].d[0]) {
        const std::uint32_t vtable = g.read32(object + 72u);
        const std::uint32_t method = g.read32(vtable + 44u);
        g.cycles(4);
        li(c, a0, object + 64u);
        co_await g.invoke(method, 0x0018841Cu);
        g.cycles(2);
        co_await g.loop(0x00188404u);
    }
    g.cycles(2);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_0013FE90: llama a 0x003189D0 y copia 9 palabras de objeto+208+d a objeto+d, con d = columna*16 + fila*4
// (fila y columna de 0 a 2; la columna cambia mas rapido). f0 queda con la ultima palabra copiada.
Task FUN_0013FE90(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t objeto = c.r[a0].d[0];
    g.cycles(5);
    co_await g.invoke(0x003189D0u, 0x0013FEA4u);

    for (std::uint32_t fila = 0u; fila < 3u; ++fila) {
        for (std::uint32_t columna = 0u; columna < 3u; ++columna) {
            const std::uint32_t d = columna * 16u + fila * 4u;
            c.f[0] = g.read32(objeto + 208u + d);
            g.write32(objeto + d, c.f[0]);
        }
    }
    g.cycles(22);
    co_return c.r[v0].d[0];
}

// FUN_0049AA40: para las direcciones 0x005274F0 y 0x00527530 llama a FUN_00328B60 (con a1 = 0 y a1 = 1) y despues a
// FUN_001027D0 con a1 = 0x00328B00 y a2 = 0x005274E0 y 0x00527520.
Task FUN_0049AA40(Guest &g) {
    Cpu &c = *g.c;
    li(c, a0, 0x005274F0u);
    g.cycles(6);
    c.r[a1].d[0] = 0ull;
    co_await g.invoke(0x00328B60u, 0x0049AA58u);

    li(c, a0, 0x005274F0u);
    li(c, a1, 0x00328B00u);
    li(c, a2, 0x005274E0u);
    g.cycles(7);
    co_await g.invoke(0x001027D0u, 0x0049AA74u);

    li(c, a1, 1u);
    g.cycles(4);
    li(c, a0, 0x00527530u);
    co_await g.invoke(0x00328B60u, 0x0049AA84u);

    li(c, a0, 0x00527530u);
    li(c, a1, 0x00328B00u);
    li(c, a2, 0x00527520u);
    g.cycles(7);
    co_await g.invoke(0x001027D0u, 0x0049AAA0u);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_0014C320: pone a 0 las palabras a0+184, +180, +176 y +172 y llama a FUN_0015F040, FUN_0015F030,
// FUN_0015F020 y FUN_0015F010, todas con a0+192 y f12 = 1.0f.
Task FUN_0014C320(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t object = c.r[a0].d[0];
    const std::uint32_t base = static_cast<std::uint32_t>(object);
    // v0, f12 y a0 se cargan de nuevo antes de cada llamada.
    const auto setArgs_0014C320 = [&]() {
        li(c, v0, 0x3F800000u);
        c.f[12] = c.r[v0].w[0];
        li(c, a0, base + 192u);
    };
    g.write32(base + 184u, 0u);
    g.write32(base + 180u, 0u);
    g.write32(base + 176u, 0u);
    g.write32(base + 172u, 0u);
    g.cycles(12);
    setArgs_0014C320();
    co_await g.invoke(0x0015F040u, 0x0014C350u);
    g.cycles(4);
    setArgs_0014C320();
    co_await g.invoke(0x0015F030u, 0x0014C360u);
    g.cycles(4);
    setArgs_0014C320();
    co_await g.invoke(0x0015F020u, 0x0014C370u);
    g.cycles(4);
    setArgs_0014C320();
    co_await g.invoke(0x0015F010u, 0x0014C380u);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_00329530: si el byte a0+14 no es 0, pone a 0 6 bytes en sp+40 con libc_memset_00124DC0, llama a FUN_00135480
// con las palabras +44 y +48 del objeto de a0+4 y a2 = sp+40, y escribe en a0+14 un 0 si el resultado es 1 y un 1
// en otro caso.
Task FUN_00329530(Guest &g) {
    Cpu &c = *g.c;
    c.r[v1].d[0] = g.read8(c.r[a0].w[0] + 14u);
    g.cycles(6);
    if (c.r[v1].d[0] != 0ull) {
        const std::uint32_t object = c.r[a0].w[0];
        li(c, a0, c.r[sp].w[0] + 40u);
        c.r[a1].d[0] = 0ull;
        g.cycles(4);
        li(c, a2, 6u);
        co_await g.invoke(0x00124DC0u, 0x00329560u);
        li(c, v0, g.read32(object + 4u));
        li(c, a0, g.read32(c.r[v0].w[0] + 44u));
        li(c, a1, g.read32(c.r[v0].w[0] + 48u));
        g.cycles(5);
        li(c, a2, c.r[sp].w[0] + 40u);
        co_await g.invoke(0x00135480u, 0x00329574u);
        c.r[v1].d[0] = c.r[v0].d[0] != 1ull ? 1ull : 0ull;
        g.cycles(4);
        g.write8(object + 14u, static_cast<std::uint8_t>(c.r[v1].w[0]));
        co_await g.loop(0x00329548u);
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_00318D40: escribe 0x004CBF88 en a0+64 y llama a FUN_003166B0; llama a FUN_00327810 con a0+16 y tres
// argumentos de valor 128, y a FUN_00327780 con a0+16 y tres ceros. Escribe 0xCB7EFF00 en a0+8 y 0x537EFF01 en
// a0+12, y devuelve el a0 original.
Task FUN_00318D40(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t argA0 = c.r[a0].d[0];
    const std::uint32_t base = static_cast<std::uint32_t>(argA0);
    li(c, v0, 0x004D0000u - 16504u);
    g.cycles(8);
    g.write32(base + 64u, c.r[v0].w[0]);
    co_await g.invoke(0x003166B0u, 0x00318D60u);
    li(c, a0, base + 16u);
    li(c, a1, 128u);
    c.r[a2].d[0] = c.r[a1].d[0];
    c.r[a3].d[0] = c.r[a1].d[0];
    g.cycles(5);
    co_await g.invoke(0x00327810u, 0x00318D74u);
    li(c, a0, base + 16u);
    c.r[a1].d[0] = 0ull;
    c.r[a2].d[0] = 0ull;
    c.r[a3].d[0] = 0ull;
    g.cycles(5);
    co_await g.invoke(0x00327780u, 0x00318D88u);
    li(c, v1, 0x537EFF01u);
    g.write32(base + 8u, 0xCB7EFF00u);
    g.write32(base + 12u, c.r[v1].w[0]);
    c.r[v0].d[0] = argA0;
    g.cycles(11);
    co_return c.r[v0].d[0];
}

// construct_0032E240: llama a construct_0032CC40; guarda 0x004CD000 en +0, 0x004CD028 en +64, 0x400E400000008000 en +48 y 16686 en
// +56 del objeto recibido en a0; llama a la funcion en +32 de la tabla en objeto+0 y devuelve el objeto.
Task construct_0032E240(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t objeto = c.r[a0].d[0];
    const std::uint32_t base = static_cast<std::uint32_t>(objeto);
    g.cycles(5);
    co_await g.invoke(0x0032CC40u, 0x0032E254u);

    li(c, v0, 0x004CD000u);
    li(c, v1, 0x004CD028u);
    g.write32(base, c.r[v0].w[0]);
    g.write32(base + 64u, c.r[v1].w[0]);
    c.r[a1].d[0] = 32768ull;
    c.r[v1].d[0] = 0x400E400000008000ull;
    li(c, v0, 16686u);
    st64(base + 48u, c.r[v1].d[0]);
    st64(base + 56u, c.r[v0].d[0]);

    const std::uint32_t tabla = g.read32(base);
    const std::uint32_t destino = g.read32(tabla + 32u);
    g.cycles(18);
    c.r[a0].d[0] = objeto;
    co_await g.invoke(destino, 0x0032E29Cu);

    c.r[v0].d[0] = objeto;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_00321730: guarda el resultado de FUN_0010F350 y toma como indice la palabra en +16 del objeto apuntado por la
// palabra en 0x00527810. En cada vuelta resta 1 al indice y llama a FUN_003219E0 con la palabra en 0x00527818 y el
// indice. Sale si devuelve 0 o si la palabra en +80 de lo devuelto es igual al resultado guardado.
Task FUN_00321730(Guest &g) {
    Cpu &c = *g.c;
    g.cycles(5);
    co_await g.invoke(0x0010F350u, 0x00321744u);
    const std::uint64_t wanted = c.r[v0].d[0];
    li(c, v0, g.read32(0x00520000u + 30736u));
    std::uint64_t index = word(g.read32(c.r[v0].w[0] + 16u));
    g.cycles(4);
    for (;;) {
        li(c, v0, 0x00520000u);
        index = word(static_cast<std::uint32_t>(index) - 1u);
        li(c, a0, g.read32(0x00520000u + 30744u));
        g.cycles(5);
        c.r[a1].d[0] = index;
        co_await g.invoke(0x003219E0u, 0x00321768u);
        g.cycles(2);
        if (c.r[v0].d[0] == 0ull) {
            break;
        }
        li(c, v1, g.read32(c.r[v0].w[0] + 80u));
        g.cycles(3);
        if (wanted == c.r[v1].d[0]) {
            g.cycles(1);
            break;
        }
        co_await g.loop(0x00321754u);
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_00321E50: llama a operator_new_array_00100480 con a0 = a1 * 4. En el objeto (a0 de entrada) escribe:
// +0 el resultado, +4 y +8 a1, +12 a2 (o a1 si a2 es 0), +16 la palabra 0 y +20 el byte 0. Devuelve el objeto.
Task FUN_00321E50(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t object = c.r[a0].d[0];
    const std::uint64_t count = c.r[a1].d[0];
    const std::uint64_t requested = c.r[a2].d[0];
    const std::uint32_t base = static_cast<std::uint32_t>(object);
    g.cycles(10);
    li(c, a0, static_cast<std::uint32_t>(count) << 2);
    co_await g.invoke(0x00100480u, 0x00321E78u);
    g.write32(base, c.r[v0].w[0]);
    g.write32(base + 4u, static_cast<std::uint32_t>(count));
    g.cycles(4);
    g.write32(base + 8u, static_cast<std::uint32_t>(count));
    g.cycles(2);
    g.write32(base + 12u, static_cast<std::uint32_t>(requested != 0ull ? requested : count));
    c.r[v0].d[0] = object;
    g.write32(base + 16u, 0u);
    g.write8(base + 20u, static_cast<std::uint8_t>(0u));
    g.cycles(9);
    co_return c.r[v0].d[0];
}

// FUN_00329470: guarda el byte bajo de a1 en a0+9. Si el byte a0+14 (leido antes) no es 0, llama a FUN_0031B1C0 con
// la palabra de a0+4; si el resultado no es 0, llama a FUN_00135480 con las palabras +44 y +48 del objeto de a0+4
// y a2 = a0+8.
Task FUN_00329470(Guest &g) {
    Cpu &c = *g.c;
    c.r[v1].d[0] = g.read8(c.r[a0].w[0] + 14u);
    const std::uint32_t object = c.r[a0].w[0];
    g.cycles(7);
    const bool enabled = c.r[v1].d[0] != 0ull;
    g.write8(c.r[a0].w[0] + 9u, static_cast<std::uint8_t>(c.r[a1].w[0]));
    if (enabled) {
        g.cycles(2);
        li(c, a0, g.read32(object + 4u));
        co_await g.invoke(0x0031B1C0u, 0x0032949Cu);
        g.cycles(2);
        if (c.r[v0].d[0] == 0ull) {
            g.cycles(4);
            co_return c.r[v0].d[0];
        }
        li(c, v0, g.read32(object + 4u));
        li(c, a0, g.read32(c.r[v0].w[0] + 44u));
        li(c, a1, g.read32(c.r[v0].w[0] + 48u));
        g.cycles(5);
        li(c, a2, object + 8u);
        co_await g.invoke(0x00135480u, 0x003294B8u);
        g.cycles(2);
        co_await g.loop(0x0032948Cu);
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_003294D0: escribe el byte bajo de a1 en a0+8. Si el byte a0+14 (leido antes) no es cero, llama a
// FUN_0031B1C0 con a0 = palabra a0+4; si devuelve distinto de cero, llama a FUN_00135480 con las palabras en +44 y
// +48 de la estructura de a0+4 y con a2 = a0+8, y pasa por el salto hacia atras 003294EC.
Task FUN_003294D0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = c.r[a0].w[0];
    c.r[v1].d[0] = g.read8(base + 14u);
    g.cycles(7);
    g.write8(base + 8u, static_cast<std::uint8_t>(c.r[a1].w[0]));
    if (c.r[v1].d[0] != 0ull) {
        g.cycles(2);
        li(c, a0, g.read32(base + 4u));
        co_await g.invoke(0x0031B1C0u, 0x003294FCu);
        g.cycles(2);
        if (c.r[v0].d[0] == 0ull) {
            g.cycles(4);
            co_return c.r[v0].d[0];
        }
        li(c, v0, g.read32(base + 4u));
        li(c, a0, g.read32(c.r[v0].w[0] + 44u));
        li(c, a1, g.read32(c.r[v0].w[0] + 48u));
        li(c, a2, base + 8u);
        g.cycles(5);
        co_await g.invoke(0x00135480u, 0x00329518u);
        g.cycles(2);
        co_await g.loop(0x003294ECu);
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_00152880: llama a 0x00318190 (a1 = 96), escribe 0x4BA478 en a0+56 y pone a cero las 17 palabras desde a0+60
// hasta a0+124. Devuelve a0.
Task FUN_00152880(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t objeto = c.r[a0].d[0];
    g.cycles(6);
    co_await g.invoke(0x00318190u, 0x00152898u, objeto, 96);

    li(c, v1, 0x004BA478u);
    g.write32(objeto + 56u, 0x004BA478u);
    for (std::uint32_t desplazamiento = 60u; desplazamiento <= 124u; desplazamiento += 4u) {
        g.write32(objeto + desplazamiento, 0u);
    }
    g.cycles(25);
    co_return objeto;
}

// FUN_0015AF40: convierte a float los 4 enteros en a1+0..a1+12 y los guarda en +172..+184 del objeto apuntado por a0+0
// (el puntero se vuelve a leer antes de cada escritura). Despues llama a la funcion en +36 de la tabla en objeto+8.
Task FUN_0015AF40(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t origen = c.r[a1].w[0];
    const std::uint32_t puntero = c.r[a0].w[0];

    const std::uint32_t entero0 = g.read32(origen);
    const std::uint32_t entero1 = g.read32(origen + 4u);
    std::uint32_t objeto = g.read32(puntero);
    const std::uint32_t entero2 = g.read32(origen + 8u);
    const std::uint32_t entero3 = g.read32(origen + 12u);

    g.write32(objeto + 172u, fp::cvt_s_w(entero0));
    const auto real1 = fp::cvt_s_w(entero1);
    objeto = g.read32(puntero);
    g.write32(objeto + 176u, real1);
    const auto real2 = fp::cvt_s_w(entero2);
    objeto = g.read32(puntero);
    g.write32(objeto + 180u, real2);
    c.f[0] = fp::cvt_s_w(entero3);
    objeto = g.read32(puntero);
    g.write32(objeto + 184u, c.f[0]);
    li(c, v0, objeto);

    objeto = g.read32(puntero);
    li(c, a0, objeto);
    const std::uint32_t tabla = g.read32(objeto + 8u);
    const std::uint32_t destino = g.read32(tabla + 36u);
    g.cycles(23);
    co_await g.invoke(destino, 0x0015AF9Cu);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_0015AFB0: convierte de entero a float las 4 palabras de a1 (+0, +4, +8, +12) y las guarda en +32, +36, +164 y +168
// del objeto apuntado por la palabra en a0 (se relee antes de cada escritura). Despues llama a la funcion en +36 de la
// tabla que esta en +8 de ese objeto.
Task FUN_0015AFB0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t holder = c.r[a0].w[0];
    const std::uint32_t source = c.r[a1].w[0];
    const std::uint32_t raw0 = g.read32(source);
    const std::uint32_t raw1 = g.read32(source + 4u);
    std::uint32_t target = g.read32(holder);
    const std::uint32_t raw2 = g.read32(source + 8u);
    const std::uint32_t raw3 = g.read32(source + 12u);
    g.write32(target + 32u, fp::cvt_s_w(raw0));
    target = g.read32(holder);
    g.write32(target + 36u, fp::cvt_s_w(raw1));
    target = g.read32(holder);
    g.write32(target + 164u, fp::cvt_s_w(raw2));
    c.f[0] = fp::cvt_s_w(raw3);
    target = g.read32(holder);
    li(c, v0, target);
    g.write32(target + 168u, c.f[0]);
    li(c, a0, g.read32(holder));
    const std::uint32_t vtable = g.read32(c.r[a0].w[0] + 8u);
    const std::uint32_t method = g.read32(vtable + 36u);
    g.cycles(23);
    co_await g.invoke(method, 0x0015B00Cu);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_002B7710: si las palabras a0+32 y a0+28 difieren, llama a FUN_00325430 con a1 = 0 y a2 = 0, y el valor de
// retorno pasa a ser la palabra a0+28 con los bits 28 y 29 en cero (si no difieren es 0). Despues invierte el bit 0
// de la palabra a0+40 y copia a a0+28 y a0+32 la palabra en a0+20+4*(palabra a0+40).
Task FUN_002B7710(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t argA0 = c.r[a0].d[0];
    const std::uint32_t base = static_cast<std::uint32_t>(argA0);
    c.r[v0].d[0] = 0ull;
    li(c, a1, g.read32(base + 32u));
    li(c, v1, g.read32(base + 28u));
    g.cycles(8);
    if (c.r[a1].d[0] != c.r[v1].d[0]) {
        c.r[a1].d[0] = 0ull;
        c.r[a2].d[0] = 0ull;
        g.cycles(3);
        co_await g.invoke(0x00325430u, 0x002B773Cu);
        li(c, v0, g.read32(base + 28u) & 0xCFFFFFFFu);
        g.cycles(4);
    }
    const std::uint32_t invertido = g.read32(base + 40u) ^ 1u;
    g.write32(base + 40u, invertido);
    const std::uint32_t indice = g.read32(base + 40u);
    li(c, v1, g.read32((indice << 2) + base + 20u));
    g.write32(base + 28u, c.r[v1].w[0]);
    g.write32(base + 32u, c.r[v1].w[0]);
    g.cycles(13);
    co_return c.r[v0].d[0];
}

// construct_003169D0: llama a 0x00319D60 y luego a 0x00322DF0 con a0+64. Despues escribe en el objeto (a0) las palabras de
// los desplazamientos 68, 80, 64, 84, 88, 0, 64 (segunda vez), 72 y 76, en ese orden; 72 y 76 reciben la palabra
// leida de 0x00478CF0. Devuelve a0.
Task construct_003169D0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t objeto = c.r[a0].d[0];
    g.cycles(6);
    co_await g.invoke(0x00319D60u, 0x003169E8u);

    const std::uint64_t parte = word(static_cast<std::uint32_t>(objeto) + 64u);  // direccion objeto+64
    g.cycles(3);
    co_await g.invoke(0x00322DF0u, 0x003169F4u, parte);

    g.write32(parte + 4u, 0u);
    g.write32(objeto + 80u, 0u);
    g.write32(parte, 0x004BD750u);
    g.write32(objeto + 84u, 0u);
    g.write32(objeto + 88u, 0u);
    g.write32(objeto, 0x004CBE30u);
    g.write32(objeto + 64u, 0x004CBE58u);
    const std::uint32_t leido = g.read32(0x00478CF0u);
    li(c, v1, leido);
    g.write32(objeto + 72u, leido);
    g.write32(objeto + 76u, leido);
    g.cycles(23);
    co_return objeto;
}

// FUN_00316740: llama a mat4_set_identity_00322CE0 sobre a0, a0+64, a0+128 y a0+192, escribe 12 palabras
// entre a0+256 y a0+300 y devuelve a0.
Task FUN_00316740(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t object = c.r[a0].d[0];
    const std::uint32_t base = static_cast<std::uint32_t>(object);
    g.cycles(5);
    co_await g.invoke(0x00322CE0u, 0x00316754u);
    g.cycles(2);
    li(c, a0, base + 64u);
    co_await g.invoke(0x00322CE0u, 0x0031675Cu);
    g.cycles(2);
    li(c, a0, base + 128u);
    co_await g.invoke(0x00322CE0u, 0x00316764u);
    g.cycles(2);
    li(c, a0, base + 192u);
    co_await g.invoke(0x00322CE0u, 0x0031676Cu);

    const std::uint32_t oneBits = 0x3F800000u; // 1.0f
    g.write32(base + 288u, 32768u);
    g.write32(base + 256u, 0u);
    g.write32(base + 292u, 0x437F0000u); // 255.0f
    g.write32(base + 260u, 0u);
    g.write32(base + 296u, 0xC5000000u); // -2048.0f
    g.write32(base + 264u, 0u);
    g.write32(base + 268u, oneBits);
    g.write32(base + 272u, 0u);
    g.write32(base + 276u, 0u);
    g.write32(base + 280u, oneBits);
    g.write32(base + 284u, oneBits);
    g.write32(base + 300u, oneBits);
    li(c, v1, oneBits);
    c.r[v0].d[0] = object;
    g.cycles(21);
    co_return c.r[v0].d[0];
}

// FUN_003183C0: escribe 0x004CBF68 en a0+44 y a0+4 en a0+0, llama a FUN_00321E50 con a0 = a0+4, a1 = t0 y a2 = 0,
// y despues guarda f12 (+32), a1 (+40, 16 bits), a2 (+42, byte), a3 (+43, byte) y ceros en +28 y +36.
// Devuelve a0 de entrada.
Task FUN_003183C0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t object = c.r[a0].d[0];
    const std::uint64_t arg1 = c.r[a1].d[0];
    const std::uint64_t arg2 = c.r[a2].d[0];
    const std::uint64_t arg3 = c.r[a3].d[0];
    const std::uint32_t arg_float = c.f[12];
    const std::uint32_t base = static_cast<std::uint32_t>(object);
    g.write32(base + 44u, 0x004D0000u - 16536u);
    li(c, v0, base + 4u);
    c.r[a1].d[0] = c.r[t0].d[0];
    g.write32(base, c.r[v0].w[0]);
    c.r[a2].d[0] = 0ull;
    g.cycles(21);
    c.r[a0].d[0] = c.r[v0].d[0];
    co_await g.invoke(0x00321E50u, 0x00318414u);
    g.write32(base + 32u, arg_float);
    g.write16(base + 40u, static_cast<std::uint16_t>(arg1));
    g.write8(base + 42u, static_cast<std::uint8_t>(arg2));
    g.write8(base + 43u, static_cast<std::uint8_t>(arg3));
    g.write32(base + 28u, 0u);
    g.write32(base + 36u, 0u);
    g.cycles(15);
    c.r[v0].d[0] = object;
    co_return c.r[v0].d[0];
}

// FUN_00319290: recorre una lista que empieza en el puntero de a0+36. Por cada nodo llama a la funcion guardada en
// +16 de la tabla apuntada por nodo+0, con a0 = nodo y a1 = a1 de entrada. El siguiente nodo es la palabra en
// nodo+68 menos 64; termina cuando el puntero inicial o esa palabra es 0.
Task FUN_00319290(Guest &g) {
    Cpu &c = *g.c;
    std::uint64_t node = word(g.read32(c.r[a0].w[0] + 36u));
    g.cycles(7);
    const std::uint64_t argument = c.r[a1].d[0];
    while (node != 0ull) {
        const std::uint32_t table = g.read32(static_cast<std::uint32_t>(node));
        c.r[a0].d[0] = node;
        const std::uint32_t method = g.read32(table + 16u);
        g.cycles(5);
        c.r[a1].d[0] = argument;
        co_await g.invoke(method, 0x003192C0u);
        node = word(g.read32(static_cast<std::uint32_t>(node) + 68u));
        g.cycles(3);
        if (node != 0ull) {
            node = word(static_cast<std::uint32_t>(node) - 64u);
            g.cycles(1);
        }
        g.cycles(2);
        if (node != 0ull) {
            co_await g.loop(0x003192ACu);
        }
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_003192F0: recorre la lista que empieza en la palabra a0+36. Por cada nodo llama a la funcion de [[nodo]+12]
// con a0 = nodo y a1 = el a1 de entrada. El siguiente es la palabra nodo+68 menos 64, o 0 si esa palabra es 0.
Task FUN_003192F0(Guest &g) {
    Cpu &c = *g.c;
    std::uint64_t node = word(g.read32(c.r[a0].w[0] + 36u));
    g.cycles(7);
    const std::uint64_t arg1 = c.r[a1].d[0];
    if (node != 0ull) {
        for (;;) {
            const std::uint32_t vtable = g.read32(static_cast<std::uint32_t>(node));
            c.r[a0].d[0] = node;
            const std::uint32_t method = g.read32(vtable + 12u);
            g.cycles(5);
            c.r[a1].d[0] = arg1;
            co_await g.invoke(method, 0x00319320u);
            node = word(g.read32(static_cast<std::uint32_t>(node) + 68u));
            g.cycles(3);
            if (node != 0ull) {
                node = word(static_cast<std::uint32_t>(node) - 64u);
                g.cycles(1);
            }
            g.cycles(2);
            if (node == 0ull) break;
            co_await g.loop(0x0031930Cu);
        }
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_00321A30: si el byte en +20 del objeto (a0) es 0 y la palabra en +4 es menor (con signo) que la de +8, llama a
// operator delete[] con la palabra en +0, pide con operator new[] (palabra en +4) * 4 bytes, guarda el resultado en +0 y
// copia +4 en +8. Con el byte en 0 escribe 0 en +16.
Task FUN_00321A30(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t objectReg = c.r[a0].d[0];
    const std::uint32_t object = static_cast<std::uint32_t>(objectReg);
    c.r[v1].d[0] = g.read8(object + 20u);
    g.cycles(6);
    if (c.r[v1].d[0] == 0ull) {
        li(c, a0, g.read32(object + 8u));
        li(c, v1, g.read32(object + 4u));
        const bool below = c.r[v1].sd[0] < c.r[a0].sd[0];
        g.cycles(5);
        if (below) {
            g.cycles(2);
            li(c, a0, g.read32(object));
            co_await g.invoke(0x00100380u, 0x00321A6Cu);
            li(c, v0, g.read32(object + 4u));
            g.cycles(3);
            li(c, a0, c.r[v0].w[0] << 2);
            co_await g.invoke(0x00100480u, 0x00321A78u);
            li(c, v1, g.read32(object + 4u));
            g.write32(object, c.r[v0].w[0]);
            g.cycles(4);
            g.write32(object + 8u, c.r[v1].w[0]);
            co_await g.loop(0x00321A5Cu);
        }
        g.cycles(2);
        g.write32(object + 16u, 0u);
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// destruct_00153D80: si a0 no es cero, escribe 0x4BA600, 0x4BA608 y 0x4BA614 en a0+56, a0+20 y a0+36, llama a 0x00136DC0
// (a1 = 0) y, si los 16 bits bajos del a1 de entrada con signo son mayores que cero, llama a 0x00100400 con a0. Devuelve a0.
Task destruct_00153D80(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t objeto = c.r[a0].d[0];
    const std::uint64_t arg1 = c.r[a1].d[0];
    g.cycles(7);
    if (objeto != 0ull) {
        li(c, v0, 0x004BA614u);
        li(c, v1, 0x004BA608u);
        g.write32(objeto + 56u, 0x004BA600u);
        g.write32(objeto + 20u, 0x004BA608u);
        g.cycles(11);
        g.write32(objeto + 36u, 0x004BA614u);
        co_await g.invoke(0x00136DC0u, 0x00153DC8u, objeto, 0);

        const std::int64_t corto = static_cast<std::int16_t>(arg1);
        c.r[v0].sd[0] = corto;
        g.cycles(4);
        if (corto > 0) {
            g.cycles(2);
            co_await g.invoke(0x00100400u, 0x00153DE0u, objeto);
        }
    }
    g.cycles(6);
    co_return objeto;
}

// FUN_0015ABA0: llama a FUN_0013EE30 con a0 = palabra en a0+12. Si devuelve 1, toma la palabra en +40 de la
// estructura apuntada en gp-28648 (con el bit 0 invertido si el byte argA0+364 no es cero), la usa como indice de
// bloques de 64 bytes desde la palabra argA0+356, escribe en argA0+320 la palabra en +16 del bloque y llama a
// FUN_0014BAE0 con los a0 y a1 originales.
Task FUN_0015ABA0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t argA0 = c.r[a0].d[0];
    const std::uint64_t argA1 = c.r[a1].d[0];
    const std::uint32_t base = static_cast<std::uint32_t>(argA0);
    li(c, a0, g.read32(base + 12u));
    g.cycles(8);
    co_await g.invoke(0x0013EE30u, 0x0015ABC0u);
    li(c, v1, 1u);
    g.cycles(3);
    if (c.r[v0].d[0] == c.r[v1].d[0]) {
        const std::uint32_t estructura = g.read32(c.r[gp].w[0] - 28648u);
        const std::uint32_t marca = g.read8(base + 364u);
        g.cycles(4);
        std::uint32_t indice = g.read32(estructura + 40u);
        if (marca != 0u) {
            indice ^= 1u;
            g.cycles(1);
        }
        const std::uint32_t bloques = g.read32(base + 356u);
        li(c, v1, indice << 6);
        c.r[a1].d[0] = argA1;
        c.r[a0].d[0] = argA0;
        li(c, v0, g.read32(bloques + c.r[v1].w[0] + 16u));
        g.cycles(8);
        g.write32(base + 320u, c.r[v0].w[0]);
        co_await g.invoke(0x0014BAE0u, 0x0015AC00u);
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_00319220: lee un nodo en a0+36 y guarda a1 en a0+16. Mientras el nodo no sea cero llama a la funcion que esta en +32
// de la tabla apuntada por nodo+0, con a0 = nodo y a1 = el a1 de entrada. El nodo siguiente es la palabra en nodo+68
// menos 64; una palabra cero termina el recorrido.
Task FUN_00319220(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t argumento = c.r[a1].d[0];
    const std::uint32_t base = c.r[a0].w[0];

    std::uint64_t nodo = word(g.read32(base + 36u));
    g.cycles(8);
    g.write32(base + 16u, static_cast<std::uint32_t>(argumento));

    while (nodo != 0ull) {
        const std::uint32_t tabla = g.read32(static_cast<std::uint32_t>(nodo));
        c.r[a0].d[0] = nodo;
        const std::uint32_t destino = g.read32(tabla + 32u);
        g.cycles(5);
        c.r[a1].d[0] = argumento;
        co_await g.invoke(destino, 0x00319254u);

        nodo = word(g.read32(static_cast<std::uint32_t>(nodo) + 68u));
        g.cycles(3);
        if (nodo != 0ull) {
            nodo = word(static_cast<std::uint32_t>(nodo) - 64u);
            g.cycles(2);
        }
        g.cycles(2);
        if (nodo != 0ull) {
            co_await g.loop(0x00319240u);
        }
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

Task take_flag_30d338(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t slot = c.r[a0].w[0] + 3368u;
    const std::uint32_t out = c.r[a3].w[0];
    li(c, t0, slot);
    li(c, v0, 0x00406868u);
    c.r[a0].d[0] = c.r[a1].d[0];
    c.r[a1].d[0] = c.r[a2].d[0];
    li(c, v1, g.read32(slot + 716u));
    if (static_cast<std::int32_t>(c.r[v1].w[0]) < 0) {
        li(c, v0, 1u);
        g.write32(slot + 716u, 0u);
        g.write32(out, 1u);
        g.cycles(15);
    } else {
        li(c, a2, g.read32(slot + 716u));
        li(c, a3, g.read32(c.r[v0].w[0] + 8u));
        g.cycles(14);
        co_await g.invoke(0x002E2AB8u, 0x0030D384u);
        const bool any = c.r[v0].d[0] != 0u;
        li(c, v0, 1u);
        g.write32(out, any ? 1u : 0u);
        g.cycles(any ? 4 : 3);
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}
Task pick_name_2fe558(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = c.r[a0].w[0];
    const std::uint64_t fallback = c.r[a1].d[0];
    li(c, v0, 0u);
    if (fallback == 0u) {
        g.cycles(13);
        co_return c.r[v0].d[0];
    }
    if (self == 0u) {
        li(c, a0, 0x00406854u);
        g.cycles(13);
        co_await g.invoke(0x002FE5C8u, 0x002FE58Cu);
        c.r[v0].d[0] = fallback;
        g.cycles(7);
        co_return c.r[v0].d[0];
    }
    li(c, a0, object + 2544u);
    g.cycles(12);
    co_await g.invoke(0x002FE5C8u, 0x002FE5A0u);
    li(c, v0, g.read32(object + 72u));
    li(c, v1, 0u - c.r[v0].w[0]);
    g.cycles(3);
    if (static_cast<std::int32_t>(c.r[v0].w[0]) > 0) {
        g.write32(object + 72u, c.r[v1].w[0]);
        g.cycles(1);
    }
    c.r[v0].d[0] = fallback;
    g.cycles(6);
    co_return c.r[v0].d[0];
}
Task copy_first_30f608(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t out64 = c.r[a1].d[0];
    const std::uint32_t out = c.r[a1].w[0];
    li(c, v0, g.read32(c.r[a0].w[0] + 4u));
    const std::uint32_t entry = c.r[v0].w[0];
    g.cycles(8);
    co_await g.invoke(0x0030F320u, 0x0030F628u);
    const std::uint32_t source = entry + 64u;
    const bool found = c.r[v0].d[0] != 0u;
    c.r[a0].d[0] = out64;
    li(c, a1, 0u);
    li(c, a2, 13u);
    if (found) {
        g.cycles(6);
        co_await g.invoke(0x00124DC0u, 0x0030F640u);
        li(c, v0, 1u);
        copy_entry_bytes(g, out, source);
        g.cycles(9);
    } else {
        g.cycles(4);
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}
Task copy_second_30f678(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t out64 = c.r[a1].d[0];
    const std::uint32_t out = c.r[a1].w[0];
    g.write8(out, 0u);
    const std::uint32_t entry = g.read32(c.r[a0].w[0] + 4u);
    g.cycles(8);
    co_await g.invoke(0x0030F320u, 0x0030F698u);
    const std::uint32_t source = entry + 76u;
    const bool found = c.r[v0].d[0] != 0u;
    c.r[a0].d[0] = out64;
    li(c, a1, 0u);
    li(c, a2, 13u);
    if (found) {
        g.cycles(6);
        co_await g.invoke(0x00124DC0u, 0x0030F6B0u);
        li(c, v0, 1u);
        copy_entry_bytes(g, out, source);
        g.cycles(9);
    } else {
        g.cycles(4);
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}
Task copy_name_a_30fe58(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t out64 = c.r[a2].d[0];
    const std::uint32_t out = c.r[a2].w[0];
    li(c, a1, c.r[a1].w[0] & 0xFFu);
    g.write8(out, 0u);
    g.cycles(8);
    co_await g.invoke(0x0030FF48u, 0x0030FE78u);
    const std::uint64_t entry = c.r[v0].d[0];
    const std::uint32_t source = c.r[v0].w[0] + 0u;
    c.r[a0].d[0] = out64;
    li(c, a1, 0u);
    li(c, a2, 13u);
    if (entry != 0u) {
        g.cycles(7);
        co_await g.invoke(0x00124DC0u, 0x0030FE94u);
        li(c, v0, 1u);
        copy_entry_bytes(g, out, source);
        g.cycles(9);
    } else {
        g.cycles(5);
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}
Task copy_name_b_30fed0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t out64 = c.r[a2].d[0];
    const std::uint32_t out = c.r[a2].w[0];
    li(c, a1, c.r[a1].w[0] & 0xFFu);
    g.write8(out, 0u);
    g.cycles(8);
    co_await g.invoke(0x0030FF48u, 0x0030FEF0u);
    const std::uint64_t entry = c.r[v0].d[0];
    const std::uint32_t source = c.r[v0].w[0] + 12u;
    c.r[a0].d[0] = out64;
    li(c, a1, 0u);
    li(c, a2, 13u);
    if (entry != 0u) {
        g.cycles(7);
        co_await g.invoke(0x00124DC0u, 0x0030FF0Cu);
        li(c, v0, 1u);
        copy_entry_bytes(g, out, source);
        g.cycles(9);
    } else {
        g.cycles(5);
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}
Task clamp_time_3061a0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = c.r[a0].w[0];
    const std::uint64_t self = c.r[a0].d[0];
    g.cycles(6);
    co_await g.invoke(0x002FE778u, 0x003061B8u);
    const std::uint64_t first = c.r[v0].d[0];
    li(c, a1, 0xFF000187u);
    c.r[a0].d[0] = self;
    if (first != 0u) {
        li(c, a0, 0u);
        g.cycles(7);
        co_await g.invoke(0x002FE558u, 0x003061D4u);
        li(c, v0, 0u);
        g.cycles(7);
        co_return c.r[v0].d[0];
    }
    g.cycles(7);
    co_await g.invoke(0x00306218u, 0x003061E8u);
    li(c, v1, 1u);
    c.r[a1].d[0] = c.r[v0].d[0];
    li(c, v0, g.read32(object + 2408u));
    const bool one = c.r[v0].d[0] == 1u;
    li(c, a0, static_cast<std::int64_t>(first) < static_cast<std::int64_t>(c.r[a1].d[0]) ? 1u : 0u);
    g.cycles(5);
    if (one) {
        li(c, a1, c.r[a1].w[0] - c.r[a0].w[0]);
        g.cycles(1);
    }
    c.r[v0].d[0] = c.r[a1].d[0];
    g.cycles(6);
    co_return c.r[v0].d[0];
}
Task ring_read_30a2b8(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t index = c.r[a1].w[0];
    const std::uint32_t out = c.r[a3].w[0];
    const std::uint32_t base = c.r[a0].w[0] + 4872u + index * 116u;
    g.write32(out, 0xFFFFFFFFu);
    g.write32(out + 4u, 0xFFFFFFFFu);
    li(c, v0, 0u);
    li(c, a0, base + 56u);
    li(c, v1, base + 16u);
    li(c, a1, g.read32(base + 56u));
    c.r[t1].d[0] = c.r[a2].d[0];
    li(c, t0, g.read32(base + 28u));
    c.r[a2].d[0] = c.r[a3].d[0];
    const bool busy = c.r[a1].d[0] != 0u;
    li(c, a3, g.read32(base + 24u));
    if (busy) {
        li(c, v0, c.r[a3].w[0] + c.r[t0].w[0]);
        li(c, a1, c.r[t1].w[0] - c.r[t0].w[0]);
        li(c, v0, c.r[t1].d[0] < c.r[v0].d[0] ? 1u : 0u);
        if (c.r[v0].d[0] != 0u) c.r[a1].d[0] = c.r[t1].d[0];
        g.cycles(25);
        co_await g.invoke(0x0030A330u, 0x0030A31Cu);
        li(c, v0, 0u);
        g.cycles(4);
    } else {
        g.cycles(23);
    }
    co_return c.r[v0].d[0];
}
Task clear_table_30a110(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = c.r[a0].w[0];
    const std::uint32_t start = c.r[a1].w[0];
    const std::uint32_t aligned = (start + 7u) & 0xFFFFFFF8u;
    const std::uint32_t length = c.r[a2].w[0] - (aligned - start);
    li(c, v1, aligned - start);
    li(c, v0, 0xFFFFFFF8u);
    li(c, a0, aligned);
    li(c, a1, 0u);
    li(c, a2, length);
    g.cycles(16);
    co_await g.invoke(0x00124DC0u, 0x0030A150u);
    const bool negative = static_cast<std::int32_t>(length) < 0;
    li(c, v1, length + 15u);
    li(c, v0, negative ? 1u : 0u);
    g.write32(object, aligned);
    const std::int32_t rounded = static_cast<std::int32_t>(negative ? length + 15u : length);
    g.write32(object + 16u, 0u);
    g.write32(object + 4u, static_cast<std::uint32_t>(rounded >> 4));
    g.write32(object + 8u, 0u);
    g.write32(object + 12u, 0u);
    g.cycles(15);
    co_return c.r[v0].d[0];
}
Task over_limit_308d10(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = c.r[a0].w[0];
    const std::uint32_t index = g.read32(object + 8196u);
    const std::uint32_t entry = object + index * 116u + 4888u;
    li(c, a0, g.read32(entry + 4u));
    li(c, v1, g.read32(c.r[a0].w[0]));
    li(c, v0, g.read32(c.r[v1].w[0] + 36u));
    li(c, a1, 1u);
    g.cycles(17);
    co_await g.invoke(c.r[v0].w[0], 0x00308D54u);
    li(c, a1, g.read32(entry + 12u));
    li(c, a0, 100u);
    const std::int32_t value = static_cast<std::int32_t>(c.r[a1].w[0] * 80u);
    li(c, v1, static_cast<std::uint32_t>(value / 100));
    c.lo.d[0] = c.r[v1].d[0];
    c.hi.d[0] = static_cast<std::uint64_t>(static_cast<std::int64_t>(value % 100));
    li(c, v0, static_cast<std::int64_t>(c.r[v0].d[0]) < static_cast<std::int64_t>(c.r[v1].d[0]) ? 0u : 1u);
    g.cycles(15);
    co_return c.r[v0].d[0];
}
Task can_change_30b4b8(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint64_t from = c.r[a1].d[0];
    const std::uint64_t to = c.r[a2].d[0];
    li(c, v0, 6u);
    if (from == 6u) {
        li(c, v0, 1u);
        if (to != 1u) {
            g.cycles(21);
            co_return c.r[v0].d[0];
        }
        li(c, a1, 3u);
        g.cycles(14);
        co_await g.invoke(0x0030DD88u, 0x0030B4F4u);
        if (c.r[v0].d[0] == 0u) {
            g.cycles(7);
            co_return c.r[v0].d[0];
        }
        li(c, v0, 1u);
        g.cycles(10);
        co_return c.r[v0].d[0];
    }
    li(c, v0, 5u);
    if (from != 5u) {
        li(c, v0, 1u);
        g.cycles(19);
        co_return c.r[v0].d[0];
    }
    li(c, v0, 1u);
    if (to != 1u) {
        g.cycles(20);
        co_return c.r[v0].d[0];
    }
    c.r[a0].d[0] = self;
    li(c, a1, 2u);
    g.cycles(17);
    co_await g.invoke(0x0030DD88u, 0x0030B51Cu);
    if (c.r[v0].d[0] == 0u) {
        g.cycles(7);
        co_return c.r[v0].d[0];
    }
    li(c, v0, 1u);
    g.cycles(9);
    co_return c.r[v0].d[0];
}
Task run_then_notify_2ff310(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t notify = c.r[a1].d[0];
    const std::uint32_t target = c.r[a1].w[0];
    const std::uint64_t argument = c.r[a2].d[0];
    const std::uint64_t extra = c.r[a3].d[0];
    c.r[a1].d[0] = c.r[t0].d[0];
    c.r[a2].d[0] = c.r[t1].d[0];
    g.cycles(12);
    co_await g.invoke(0x002FF8C8u, 0x002FF340u);
    const std::uint64_t result = c.r[v0].d[0];
    li(c, v0, 1u);
    if (result != 1u) {
        c.r[v0].d[0] = result;
        g.cycles(11);
        co_return result;
    }
    c.r[a0].d[0] = argument;
    if (notify != 0u) {
        c.r[a1].d[0] = extra;
        g.cycles(8);
        co_await g.invoke(target, 0x002FF360u);
        c.r[v0].d[0] = result;
        g.cycles(8);
    } else {
        c.r[v0].d[0] = result;
        g.cycles(14);
    }
    co_return result;
}Task destroy_317490(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = c.r[a0].w[0];
    const std::int16_t flags = static_cast<std::int16_t>(c.r[a1].w[0]);
    g.cycles(7);
    if (self == 0u) {
        c.r[v0].d[0] = self;
        g.cycles(6);
        co_return self;
    }
    li(c, a0, g.read32(object + 44u));
    li(c, v0, 0x004CBED0u);
    g.write8(object + 36u, 0u);
    g.write32(object + 4u, 0x004CBED0u);
    g.cycles(6);
    if (c.r[a0].d[0] != 0u) {
        li(c, t9, g.read32(c.r[a0].w[0] + 52u));
        li(c, t9, g.read32(c.r[25].w[0] + 8u));
        li(c, a1, 1u);
        g.cycles(6);
        co_await g.invoke(c.r[25].w[0], 0x003174DCu);
        g.write32(object + 44u, 0u);
        g.cycles(1);
    }
    c.r[a0].d[0] = self;
    li(c, a1, 0u);
    g.cycles(3);
    co_await g.invoke(0x00317770u, 0x003174ECu);
    c.r[v0].d[0] = self;
    g.cycles(4);
    if (flags > 0) {
        c.r[a0].d[0] = self;
        g.cycles(2);
        co_await g.invoke(0x00100400u, 0x00317504u);
        c.r[v0].d[0] = self;
        g.cycles(6);
    } else {
        g.cycles(5);
    }
    co_return self;
}

Task destroy_pair_32ce40(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = c.r[a0].w[0];
    const std::int16_t flags = static_cast<std::int16_t>(c.r[a1].w[0]);
    g.cycles(7);
    if (self == 0u) {
        c.r[v0].d[0] = self;
        g.cycles(6);
        co_return self;
    }
    g.write32(object, 0x004CCDC0u);
    g.write32(object + 64u, 0x004CCDE8u);
    g.write32(object, 0x004CCE00u);
    li(c, v1, 0x004CCE00u);
    li(c, v0, 0x004CCE28u);
    li(c, a1, 0u);
    g.write32(object + 64u, 0x004CCE28u);
    g.cycles(15);
    co_await g.invoke(0x00316950u, 0x0032CE98u);
    c.r[v0].d[0] = self;
    g.cycles(4);
    if (flags > 0) {
        c.r[a0].d[0] = self;
        g.cycles(2);
        co_await g.invoke(0x00100400u, 0x0032CEB0u);
        c.r[v0].d[0] = self;
        g.cycles(6);
    } else {
        g.cycles(5);
    }
    co_return self;
}

Task destroy_arrays_329140(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = c.r[a0].w[0];
    const std::int16_t flags = static_cast<std::int16_t>(c.r[a1].w[0]);
    g.cycles(7);
    if (self == 0u) {
        c.r[v0].d[0] = self;
        g.cycles(6);
        co_return self;
    }
    li(c, v0, g.read8(object + 12u));
    li(c, v1, 0x004CC9E0u);
    g.write32(object + 16u, 0x004CC9E0u);
    g.cycles(5);
    if (c.r[v0].d[0] != 0u) {
        li(c, v0, g.read32(object));
        g.cycles(3);
        if (c.r[v0].d[0] != 0u) {
            li(c, a0, c.r[v0].w[0] - 16u);
            g.cycles(4);
            co_await g.invoke(0x00100380u, 0x0032918Cu);
        }
        li(c, a0, g.read32(object + 4u));
        g.cycles(3);
        if (c.r[a0].d[0] != 0u) {
            g.cycles(2);
            co_await g.invoke(0x00100380u, 0x003291A0u);
        }
        g.write8(object + 12u, 0u);
        g.cycles(1);
    }
    c.r[v0].sd[0] = flags;
    g.write32(object + 8u, 0u);
    g.cycles(4);
    if (flags > 0) {
        c.r[a0].d[0] = self;
        g.cycles(2);
        co_await g.invoke(0x00100400u, 0x003291BCu);
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return self;
}

Task destroy_members_320a60(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = c.r[a0].w[0];
    const std::int16_t flags = static_cast<std::int16_t>(c.r[a1].w[0]);
    g.cycles(7);
    if (self == 0u) {
        c.r[v0].d[0] = self;
        g.cycles(6);
        co_return self;
    }
    li(c, v0, 0x004CC580u);
    g.write32(object, 0x004CC580u);
    li(c, a0, object + 32u);
    li(c, a1, 0x00320740u);
    li(c, a2, 32u);
    li(c, a3, 127u);
    g.cycles(9);
    co_await g.invoke(0x00102030u, 0x00320AA0u);
    c.r[a0].d[0] = self;
    li(c, a1, 0u);
    li(c, v0, 0x004CC590u);
    g.write32(object, 0x004CC590u);
    g.cycles(8);
    co_await g.invoke(0x00322520u, 0x00320AC0u);
    c.r[v0].d[0] = self;
    g.cycles(4);
    if (flags > 0) {
        c.r[a0].d[0] = self;
        g.cycles(2);
        co_await g.invoke(0x00100400u, 0x00320AD8u);
        c.r[v0].d[0] = self;
        g.cycles(6);
    } else {
        g.cycles(5);
    }
    co_return self;
}

Task open_four_2fde38(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t source = c.r[a0].d[0];
    const std::uint32_t out = c.r[a1].w[0];
    li(c, v0, 0x00310000u);
    li(c, a1, 0x0030F928u);
    g.cycles(9);
    co_await g.invoke(0x002FE228u, 0x002FDE5Cu);
    g.write32(out + 16u, c.r[v0].w[0]);
    li(c, a1, 0x0030F978u);
    c.r[a0].d[0] = source;
    g.cycles(5);
    co_await g.invoke(0x002FE228u, 0x002FDE70u);
    g.write32(out + 20u, c.r[v0].w[0]);
    li(c, a1, 0x0030F9C8u);
    c.r[a0].d[0] = source;
    g.cycles(5);
    co_await g.invoke(0x002FE228u, 0x002FDE84u);
    li(c, v1, 0xFFFFFFFFu);
    c.r[a0].d[0] = source;
    li(c, a1, 0x0030FA18u);
    const bool missing = c.r[v0].d[0] == c.r[v1].d[0];
    g.write32(out + 24u, c.r[v0].w[0]);
    g.cycles(6);
    if (missing) {
        li(c, v0, 2u);
        g.write32(out + 24u, 2u);
        g.cycles(2);
    }
    g.cycles(2);
    co_await g.invoke(0x002FE228u, 0x002FDEACu);
    g.write32(out + 28u, c.r[v0].w[0]);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

Task find_four_2fdff8(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t list = c.r[a0].d[0];
    const std::uint64_t name = c.r[a1].d[0];
    const std::uint32_t out = c.r[a2].w[0];
    g.cycles(9);
    if (name == 0u) {
        g.cycles(6);
        co_return c.r[v0].d[0];
    }
    li(c, a2, 0x0030FFA0u);
    g.cycles(3);
    co_await g.invoke(0x002FE260u, 0x002FE028u);
    const std::uint32_t tables[3] = {0x00310010u, 0x00310090u, 0x00310100u};
    for (std::uint32_t i = 0; i < 3u; ++i) {
        g.write32(out + 4u * i, c.r[v0].w[0]);
        li(c, a2, tables[i]);
        c.r[a0].d[0] = list;
        c.r[a1].d[0] = name;
        g.cycles(6);
        co_await g.invoke(0x002FE260u, 0x002FE040u + 0x18u * i);
    }
    g.write32(out + 12u, c.r[v0].w[0]);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

Task store_slot_309118(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t first = c.r[a0].d[0];
    const std::uint64_t second = c.r[a1].d[0];
    li(c, v0, 0x00400000u);
    g.cycles(11);
    co_await g.invoke(0x003091B0u, 0x00309144u);
    const bool busy = c.r[v0].d[0] != 0u;
    li(c, v0, 0u);
    g.cycles(2);
    if (!busy) {
        g.cycles(2);
        co_await g.invoke(0x00309218u, 0x00309154u);
        const std::uint64_t slot = c.r[v0].d[0];
        li(c, v0, 0xFFFFFFFFu);
        c.r[a0].d[0] = first;
        g.cycles(4);
        if (slot == c.r[v0].d[0]) {
            li(c, a0, 0u);
            li(c, a1, 0xFF000206u);
            g.cycles(4);
            co_await g.invoke(0x002FE558u, 0x00309174u);
            li(c, v0, 0u);
            g.cycles(2);
        } else {
            c.r[a1].d[0] = second;
            g.cycles(2);
            co_await g.invoke(0x00309258u, 0x00309188u);
            li(c, v1, (static_cast<std::uint32_t>(slot) << 2u) + 0x004068BCu);
            g.write32(c.r[v1].w[0], c.r[v0].w[0]);
            g.cycles(3);
        }
    }
    g.cycles(7);
    co_return c.r[v0].d[0];
}

Task init_packet_3257c0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = c.r[a0].w[0];
    li(c, v1, c.r[a1].w[0] + 7u);
    g.write32(object + 52u, 0x004CC790u);
    li(c, a2, 128u);
    li(c, v0, c.r[v1].w[0] & 0xFFFFFFF8u);
    li(c, a1, c.r[v0].w[0] << 5u);
    g.cycles(13);
    co_await g.invoke(0x00321FE0u, 0x003257F4u);
    li(c, a2, g.read32(object + 8u));
    li(c, a0, 0x30000000u);
    li(c, a1, g.read32(object + 4u));
    c.r[v0].d[0] = self;
    g.write32(object + 40u, 0u);
    li(c, v1, g.read32(object + 40u));
    g.write32(object + 28u, 0u);
    g.write32(object + 32u, 0u);
    li(c, a2, c.r[a2].w[0] >> 5u);
    c.r[a1].d[0] |= c.r[a0].d[0];
    g.write32(object + 36u, c.r[a2].w[0]);
    li(c, a0, c.r[a2].w[0] << 4u);
    g.write32(object + 20u, c.r[a1].w[0]);
    li(c, v1, c.r[v1].w[0] << 2u);
    li(c, a0, c.r[a1].w[0] + c.r[a0].w[0]);
    g.write32(object + 24u, c.r[a0].w[0]);
    li(c, v1, c.r[v1].w[0] + object);
    li(c, v1, g.read32(c.r[v1].w[0] + 20u));
    g.write32(object + 32u, c.r[v1].w[0]);
    g.write32(object + 28u, c.r[v1].w[0]);
    g.cycles(24);
    co_return self;
}

Task classify_name_312da0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t text = c.r[a0].w[0] + 21u;
    c.r[v0].d[0] = c.r[a1].d[0];
    g.cycles(6);
    if (self == 0u) {
        li(c, v0, 0u);
        g.cycles(6);
        co_return c.r[v0].d[0];
    }
    g.cycles(2);
    if (c.r[v0].sd[0] < 0) {
        li(c, v0, 0u);
        g.cycles(6);
        co_return c.r[v0].d[0];
    }
    g.cycles(2);
    co_await g.invoke(0x00312C78u, 0x00312DD0u);
    li(c, v1, c.r[v0].d[0] < 2u ? 1u : 0u);
    li(c, v0, 0u);
    li(c, a1, 0x004789D0u);
    li(c, a2, 1u);
    g.cycles(6);
    if (c.r[v1].d[0] != 0u) {
        g.cycles(4);
        co_return c.r[v0].d[0];
    }
    li(c, a0, text);
    g.cycles(3);
    co_await g.invoke(0x00127840u, 0x00312DF4u);
    li(c, a0, text);
    li(c, a1, 0x004789D8u);
    li(c, a2, 1u);
    li(c, v1, 1u);
    g.cycles(6);
    if (c.r[v0].d[0] == 0u) {
        c.r[v0].d[0] = c.r[v1].d[0];
        g.cycles(5);
        co_return c.r[v0].d[0];
    }
    g.cycles(2);
    co_await g.invoke(0x00127840u, 0x00312E14u);
    li(c, v1, c.r[v0].d[0] != 0u ? 0u : 2u);
    c.r[v0].d[0] = c.r[v1].d[0];
    g.cycles(7);
    co_return c.r[v0].d[0];
}

Task try_offsets_2fd220(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t x = c.r[a0].w[0];
    const std::uint32_t y = c.r[a1].w[0];
    const std::uint64_t extra = c.r[a2].d[0];
    g.cycles(9);
    co_await g.invoke(0x002FD2B8u, 0x002FD244u);
    li(c, a0, x + 2u);
    li(c, a1, y - 2u);
    c.r[a2].d[0] = extra;
    g.cycles(4);
    if (c.r[v0].d[0] == 0u) {
        g.cycles(2);
        co_await g.invoke(0x002FD2B8u, 0x002FD25Cu);
        if (c.r[v0].d[0] != 0u) {
            li(c, v0, 1u);
            g.cycles(8);
            co_return c.r[v0].d[0];
        }
        li(c, a0, x + 1u);
        li(c, a1, y - 1u);
        c.r[a2].d[0] = extra;
        g.cycles(6);
        co_await g.invoke(0x002FD2B8u, 0x002FD274u);
        li(c, a0, x + 3u);
        li(c, a1, y - 3u);
        c.r[a2].d[0] = extra;
        g.cycles(4);
        if (c.r[v0].d[0] == 0u) {
            g.cycles(2);
            co_await g.invoke(0x002FD2B8u, 0x002FD298u);
            li(c, v0, c.r[v0].d[0] != 0u ? 1u : 0u);
            g.cycles(7);
            co_return c.r[v0].d[0];
        }
    }
    li(c, v0, 1u);
    g.cycles(8);
    co_return c.r[v0].d[0];
}

Task span_info_30bf10(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = c.r[a1].w[0];
    const std::uint32_t first = c.r[a2].w[0];
    const std::uint32_t second = c.r[a3].w[0];
    li(c, a1, 71u);
    g.cycles(13);
    co_await g.invoke(0x0030B5E0u, 0x0030BF44u);
    li(c, v1, 1u);
    if (c.r[v0].d[0] == c.r[v1].d[0]) {
        li(c, v0, g.read32(object + 720u));
        li(c, v1, g.read32(object + 680u));
        li(c, v1, c.r[v1].w[0] - c.r[v0].w[0]);
        g.write32(first, c.r[v1].w[0]);
        li(c, v0, g.read32(0x00406870u));
        g.write32(second, c.r[v0].w[0]);
        g.cycles(17);
    } else {
        li(c, v0, g.read32(object + 732u));
        li(c, v1, g.read32(object + 720u));
        li(c, v0, c.r[v0].w[0] - c.r[v1].w[0]);
        g.write32(first, c.r[v0].w[0]);
        li(c, v1, g.read32(object + 736u));
        g.write32(second, c.r[v1].w[0]);
        g.cycles(16);
    }
    co_return c.r[v0].d[0];
}

Task copy_tail_name_30f6e8(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t out64 = c.r[a1].d[0];
    const std::uint32_t out = static_cast<std::uint32_t>(out64);
    g.write8(out, 0u);
    li(c, v0, g.read32(c.r[a0].w[0] + 4u));
    const std::uint32_t text = c.r[v0].w[0] + 96u;
    g.cycles(9);
    co_await g.invoke(0x0030F368u, 0x0030F70Cu);
    c.r[a0].d[0] = out64;
    li(c, a1, 0u);
    li(c, a2, 33u);
    g.cycles(4);
    if (c.r[v0].d[0] == 0u) {
        g.cycles(5);
        co_return c.r[v0].d[0];
    }
    g.cycles(2);
    co_await g.invoke(0x00124DC0u, 0x0030F724u);
    li(c, v0, 1u);
    std::uint8_t bytes[32];
    for (std::uint32_t i = 0; i < 32u; ++i) bytes[i] = static_cast<std::uint8_t>(g.read8(text + i));
    for (std::uint32_t i = 0; i < 32u; ++i) g.write8(out + i, bytes[i]);
    for (std::uint32_t k = 0; k < 4u; ++k) {
        std::uint64_t word = 0;
        for (std::uint32_t i = 0; i < 8u; ++i) word |= static_cast<std::uint64_t>(bytes[k * 8u + i]) << (8u * i);
        c.r[k == 0u ? v1 : k == 1u ? a0 : k == 2u ? a1 : a2].d[0] = word;
        for (std::uint32_t a : {text + k * 8u, text + k * 8u + 7u}) { g.read32(a & ~7u); g.read32((a & ~7u) + 4u); }
        for (std::uint32_t a : {out + k * 8u, out + k * 8u + 7u}) for (std::uint32_t j = 0; j < 8u; j += 4u) g.write32((a & ~7u) + j, g.read32((a & ~7u) + j));
    }
    g.cycles(22);
    co_return c.r[v0].d[0];
}

Task update_total_30b210(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = g.read32(c.r[a0].w[0] + 13864u);
    li(c, v0, g.read32(object + 3536u));
    g.cycles(5);
    if (c.r[v0].sd[0] > 0) {
        g.write32(object + 3496u, c.r[v0].w[0]);
        g.cycles(6);
        co_return c.r[v0].d[0];
    }
    li(c, a0, g.read32(object + 3524u));
    li(c, a2, g.read32(object + 3528u));
    li(c, a1, g.read32(object + 3532u));
    g.cycles(6);
    bool direct = false;
    if (c.r[a0].sd[0] > 0) {
        g.cycles(2);
        direct = c.r[a2].sd[0] > 0;
    }
    if (!direct) {
        li(c, v0, g.read32(object + 4u));
        g.cycles(2);
        if (c.r[v0].sd[0] > 0) {
            g.write32(object + 3496u, c.r[v0].w[0]);
            g.cycles(5);
            co_return c.r[v0].d[0];
        }
        g.cycles(2);
        if (c.r[a0].sd[0] <= 0) li(c, a0, g.read32(object + 3500u));
        g.cycles(3);
        if (c.r[a2].sd[0] <= 0) {
            li(c, a2, g.read32(object + 3504u));
            li(c, a1, g.read32(object + 3508u));
            g.cycles(2);
        }
        g.cycles(1);
        if (c.r[a0].sd[0] <= 0) {
            g.write32(object + 3496u, c.r[v0].w[0]);
            g.cycles(5);
            co_return c.r[v0].d[0];
        }
        g.cycles(2);
        if (c.r[a2].sd[0] <= 0) {
            g.write32(object + 3496u, c.r[v0].w[0]);
            g.cycles(5);
            co_return c.r[v0].d[0];
        }
        g.cycles(1);
    }
    g.cycles(2);
    co_await g.invoke(0x002EF098u, 0x0030B280u);
    g.write32(object + 3496u, c.r[v0].w[0]);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

Task submit_rect_14d3d0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = c.r[a0].w[0];
    const std::uint32_t frame = c.r[29].w[0];
    li(c, t0, object);
    li(c, v1, g.read32(object + 32u));
    li(c, v0, g.read32(object + 36u));
    li(c, v1, g.read32(c.r[v1].w[0] + 4u));
    li(c, v1, g.read32(c.r[v1].w[0]));
    li(c, v1, g.read32(c.r[v1].w[0] + 12u));
    li(c, a2, static_cast<std::uint32_t>(c.r[v1].sd[0] >> 6));
    g.cycles(10);
    const bool other = c.r[v0].d[0] != 0u;
    li(c, v0, g.read32(object + 40u));
    g.cycles(3);
    if (!other) {
        if (c.r[v0].d[0] == 0u) {
            li(c, a1, 8u);
            li(c, a0, 2u);
        } else {
            li(c, a1, 16u);
            li(c, a0, 1u);
        }
        g.cycles(3);
    } else if (c.r[v0].d[0] == 0u) {
        li(c, a1, 16u);
        li(c, a0, 16u);
        g.cycles(2);
    }
    g.write32(frame + 28u, c.r[a0].w[0]);
    li(c, a3, c.r[a1].w[0] + 1u);
    g.write32(frame + 24u, c.r[a1].w[0]);
    g.write32(frame + 16u, 0u);
    g.write32(frame + 20u, 0u);
    li(c, a0, g.read32(object + 12u));
    li(c, a1, g.read32(object + 4u));
    li(c, t0, g.read32(object + 44u));
    li(c, t1, frame + 16u);
    g.cycles(10);
    co_await g.invoke(0x003274C0u, 0x0014D458u);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

Task run_entry_30ca10(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t item64 = c.r[a0].d[0], first64 = c.r[a1].d[0], second64 = c.r[a2].d[0];
    const std::uint32_t item = static_cast<std::uint32_t>(item64);
    const std::uint32_t first = static_cast<std::uint32_t>(first64);
    const std::uint32_t second = static_cast<std::uint32_t>(second64);
    c.r[t0].d[0] = item64;
    li(c, a1, 0xFF000221u);
    li(c, a0, 0u);
    li(c, v0, g.read32(item));
    c.r[a2].d[0] = first64;
    li(c, a3, g.read32(item + 4u));
    li(c, v1, ((c.r[v0].w[0] << 1u) + c.r[a3].w[0]) << 2u);
    li(c, v0, g.read32(0x00477FE0u + (c.r[v0].w[0] << 2u)));
    li(c, v1, g.read32(0x00478008u + c.r[v1].w[0]));
    c.r[a3].d[0] = second64;
    g.cycles(25);
    if (c.r[v1].d[0] == 0u) {
        g.cycles(2);
        co_await g.invoke(0x002FE558u, 0x0030CA7Cu);
        li(c, v1, 1u);
        g.write32(first, 0u);
        g.write32(second, 1u);
        g.cycles(9);
    } else {
        li(c, a0, c.r[v0].w[0]);
        c.r[a1].d[0] = item64;
        g.cycles(3);
        co_await g.invoke(c.r[v1].w[0], 0x0030CA9Cu);
        g.cycles(5);
    }
    co_return c.r[v0].d[0];
}

// lote l144.

// Parametros del cuerpo comun de FUN_003266F0 y destruct_003268A0: offsets del byte probado y de la palabra escrita,
// delta de la palabra escrita (0x004D0000 - delta), retornos de las dos llamadas y direccion del salto atras.
struct Params_destructor_3266F0 {
    std::uint32_t off_byte;
    std::uint32_t off_palabra;
    std::uint32_t delta;
    std::uint32_t ret_llamada;
    std::uint32_t ret_delete;
    std::uint32_t dir_loop;
};

// Cuerpo comun: a0 = objeto, a1 = argumento. Si el objeto no es 0: lee el byte en objeto+off_byte, escribe en
// objeto+off_palabra la palabra 0x004D0000 - delta y, si el byte es 0, llama FUN_00327070 con a0 = 0x00520000 + 31424 y
// a1 = palabra en objeto+0. Si el half con signo del argumento es > 0 llama operator_delete_00100400 con a0 = objeto.
// Retorna el objeto.
static Task destructor_comun_003266F0(Guest &g, Params_destructor_3266F0 p) {
    Cpu &c = *g.c;
    std::uint64_t arg1 = c.r[s0].d[0];
    std::uint64_t objeto = c.r[s1].d[0];
    objeto = c.r[a0].d[0];
    g.cycles(7);
    arg1 = c.r[a1].d[0];
    if (objeto != 0ull) {
        c.r[v0].d[0] = g.read8((static_cast<std::uint32_t>(objeto) + p.off_byte));
        c.r[v1].sd[0] = static_cast<std::int32_t>(0x004D0000u);
        li(c, v1, c.r[v1].w[0] - p.delta);
        g.cycles(5);
        const bool byte_cero = c.r[v0].d[0] == 0ull;
        g.write32((static_cast<std::uint32_t>(objeto) + p.off_palabra), c.r[v1].w[0]);
        if (byte_cero) {
            li(c, a1, g.read32((static_cast<std::uint32_t>(objeto))));
            c.r[a0].sd[0] = static_cast<std::int32_t>(0x00520000u);
            g.cycles(4);
            li(c, a0, c.r[a0].w[0] + 31424u);
            co_await g.invoke(0x00327070u, p.ret_llamada);
            g.cycles(2);
            c.r[v0].d[0] = arg1 << 48;
            co_await g.loop(p.dir_loop);
        } else {
            c.r[v0].d[0] = arg1 << 48;
            g.cycles(1);
        }
        c.r[v0].d[0] = static_cast<std::uint64_t>(c.r[v0].sd[0] >> 48);
        g.cycles(3);
        const bool no_borrar = c.r[v0].sd[0] <= 0;
        c.r[v0].d[0] = objeto;
        if (no_borrar) {
            g.cycles(2);
            g.cycles(4);
            co_return c.r[v0].d[0];
        }
        g.cycles(2);
        c.r[a0].d[0] = objeto;
        co_await g.invoke(0x00100400u, p.ret_delete);
    }
    c.r[v0].d[0] = objeto;
    g.cycles(1);
    g.cycles(2);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// Parametros que difieren entre destruct_00149580 y destruct_0014A220: direccion base (para retornos y saltos atras),
// constantes restadas a 0x004C0000 para v0 y a1, offset de la palabra a0 final y offset de la escritura de +200/+208.
struct Fun149580Params {
    std::uint32_t base;
    std::uint32_t resta_v0;
    std::uint32_t resta_a1;
    std::uint32_t offset_a0;
    std::uint32_t offset_escritura;
};

// Cuerpo compartido de destruct_00149580 y destruct_0014A220: a0 = objeto, a1 = argumento (se usa su half bajo con
// signo). Si objeto es 0 retorna. Escribe tablas en objeto+8, llama por la tabla de la palabra en objeto+8
// (offset 24), repite el esquema con otras constantes, vuelve a llamar por la tabla (offset 24) y llama a
// FUN_00327B30 y FUN_00323F50. Al final, segun a1, llama por la tabla de a0 (offset 12) y a operator_delete_00100400.
static Task fun_149580_comun(Guest &g, Fun149580Params p) {
    Cpu &c = *g.c;
    std::uint32_t metodo = c.r[t9].w[0];
    std::uint64_t arg1 = c.r[s0].d[0];
    std::uint64_t objeto = c.r[s1].d[0];
    objeto = c.r[a0].d[0];
    g.cycles(7);
    arg1 = c.r[a1].d[0];
    if (objeto == 0ull) {
        g.cycles(2);
        c.r[v0].d[0] = objeto;
        g.cycles(5);
        co_return c.r[v0].d[0];
    }
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x004C0000u);
    c.r[a1].sd[0] = static_cast<std::int32_t>(0x004C0000u);
    li(c, v0, c.r[v0].w[0] - p.resta_v0);
    li(c, a1, c.r[a1].w[0] - p.resta_a1);
    g.write32((static_cast<std::uint32_t>(objeto) + 8u), c.r[v0].w[0]);
    li(c, v1, g.read32((static_cast<std::uint32_t>(objeto) + 12u)));
    li(c, v0, static_cast<std::uint32_t>(objeto) + p.offset_a0);
    g.write32((c.r[v1].w[0] + 16u), c.r[a1].w[0]);
    li(c, v1, g.read32((static_cast<std::uint32_t>(objeto) + 12u)));
    li(c, v0, c.r[v0].w[0] - c.r[v1].w[0]);
    g.write32((c.r[v1].w[0] + 20u), c.r[v0].w[0]);
    metodo = g.read32((c.r[a0].w[0] + 8u));
    metodo = g.read32((metodo + 24u));
    g.cycles(15);
    co_await g.invoke(metodo, p.base + 0x58u);
    g.cycles(2);
    if (objeto != 0ull) {
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x004C0000u);
        c.r[a0].sd[0] = static_cast<std::int32_t>(0x004C0000u);
        li(c, v0, c.r[v0].w[0] - 24976u);
        li(c, a0, c.r[a0].w[0] - 24928u);
        g.write32((static_cast<std::uint32_t>(objeto) + 8u), c.r[v0].w[0]);
        li(c, v1, g.read32((static_cast<std::uint32_t>(objeto) + 12u)));
        li(c, v0, static_cast<std::uint32_t>(objeto) + 180u);
        g.write32((c.r[v1].w[0] + 16u), c.r[a0].w[0]);
        li(c, v1, g.read32((static_cast<std::uint32_t>(objeto) + 12u)));
        li(c, v0, c.r[v0].w[0] - c.r[v1].w[0]);
        g.cycles(12);
        const bool objeto_nulo = objeto == 0ull;
        g.write32((c.r[v1].w[0] + 20u), c.r[v0].w[0]);
        if (!objeto_nulo) {
            c.r[v0].sd[0] = static_cast<std::int32_t>(0x004C0000u);
            c.r[a1].sd[0] = static_cast<std::int32_t>(0x004C0000u);
            li(c, v0, c.r[v0].w[0] - 24112u);
            li(c, a1, c.r[a1].w[0] - 24064u);
            g.write32((static_cast<std::uint32_t>(objeto) + 8u), c.r[v0].w[0]);
            li(c, v1, g.read32((static_cast<std::uint32_t>(objeto) + 12u)));
            li(c, v0, static_cast<std::uint32_t>(objeto) + 160u);
            g.write32((c.r[v1].w[0] + 16u), c.r[a1].w[0]);
            li(c, v1, g.read32((static_cast<std::uint32_t>(objeto) + 12u)));
            li(c, v0, c.r[v0].w[0] - c.r[v1].w[0]);
            g.write32((c.r[v1].w[0] + 20u), c.r[v0].w[0]);
            metodo = g.read32((static_cast<std::uint32_t>(objeto) + 8u));
            metodo = g.read32((metodo + 24u));
            g.cycles(15);
            c.r[a0].d[0] = objeto;
            co_await g.invoke(metodo, p.base + 0xCCu);
            li(c, a0, static_cast<std::uint32_t>(objeto) + 48u);
            g.cycles(3);
            li(c, a1, 0u - 1u);
            co_await g.invoke(0x00327B30u, p.base + 0xD8u);
            c.r[a0].d[0] = objeto;
            g.cycles(3);
            c.r[a1].d[0] = 0ull;
            co_await g.invoke(0x00323F50u, p.base + 0xE4u);
            g.cycles(2);
        }
    }
    g.cycles(2);
    if (arg1 == 0ull) {
        co_await g.loop(p.base + 0x110u);
    } else {
        g.cycles(2);
        li(c, a0, static_cast<std::uint32_t>(objeto) + p.offset_a0);
        co_await g.loop(p.base + 0xECu);
        g.cycles(2);
        if (c.r[a0].d[0] != 0ull) {
            c.r[v0].sd[0] = static_cast<std::int32_t>(0x004C0000u);
            li(c, v0, c.r[v0].w[0] - 26128u);
            g.write32((static_cast<std::uint32_t>(objeto) + p.offset_escritura), c.r[v0].w[0]);
            metodo = g.read32((c.r[a0].w[0] + 16u));
            metodo = g.read32((metodo + 12u));
            g.cycles(7);
            co_await g.invoke(metodo, p.base + 0x110u);
        }
    }
    c.r[v0].d[0] = arg1 << 48;
    c.r[v0].d[0] = static_cast<std::uint64_t>(c.r[v0].sd[0] >> 48);
    g.cycles(4);
    if (c.r[v0].sd[0] > 0) {
        g.cycles(2);
        c.r[a0].d[0] = objeto;
        co_await g.invoke(0x00100400u, p.base + 0x128u);
    }
    g.cycles(2);
    c.r[v0].d[0] = objeto;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_003266F0: cuerpo comun con byte en objeto+16, palabra en objeto+20 (0x004D0000 - 14344).
Task FUN_003266F0(Guest &g) {
    return destructor_comun_003266F0(
        g, Params_destructor_3266F0{16u, 20u, 14344u, 0x00326754u, 0x00326738u, 0x00326724u});
}

// destruct_003268A0: cuerpo comun de FUN_003266F0 con byte en objeto+20, palabra en objeto+24 (0x004D0000 - 14328).
Task destruct_003268A0(Guest &g) {
    return destructor_comun_003266F0(
        g, Params_destructor_3266F0{20u, 24u, 14328u, 0x00326904u, 0x003268E8u, 0x003268D4u});
}

// destruct_00149580: a0 = objeto, a1 = argumento. Usa el cuerpo compartido con restas 24880 y 24828 y offset 184.
Task destruct_00149580(Guest &g) {
    return fun_149580_comun(g, Fun149580Params{0x00149580u, 24880u, 24828u, 184u, 200u});
}

// destruct_0014A220: a0 = objeto, a1 = argumento. Usa el cuerpo compartido con restas 24784 y 24732 y offset 192.
Task destruct_0014A220(Guest &g) {
    return fun_149580_comun(g, Fun149580Params{0x0014A220u, 24784u, 24732u, 192u, 208u});
}

// FUN_00321900: a0 = objeto, a1 = indicador (half con signo). Si el objeto no es nulo y el indicador no es 0 llama a
// FUN_00321DF0 (a0 = objeto+12, a1 = 0). Si el half del indicador es positivo llama a operator_delete_00100400.
// Retorna el objeto.
Task FUN_00321900(Guest &g) {
    Cpu &c = *g.c;
    std::uint64_t objeto = c.r[a0].d[0];
    g.cycles(7);
    const std::uint64_t indicador = c.r[a1].d[0];
    if (objeto != 0ull) {
        g.cycles(2);
        li(c, a0, static_cast<std::uint32_t>(objeto) + 12u);
        if (indicador != 0ull) {
            g.cycles(2);
            c.r[a1].d[0] = 0ull; co_await g.invoke(0x00321DF0u, 0x00321950u);
            g.cycles(2);
            c.r[v0].d[0] = indicador << 48;
            co_await g.loop(0x00321928u);
        } else {
            c.r[v0].d[0] = indicador << 48;
            g.cycles(1);
        }
        c.r[v0].d[0] = static_cast<std::uint64_t>(c.r[v0].sd[0] >> 48);
        g.cycles(3);
        const bool no_positivo = c.r[v0].sd[0] <= 0;
        c.r[v0].d[0] = objeto;
        if (no_positivo) {
            g.cycles(2);
            g.cycles(4);
            co_return c.r[v0].d[0];
        }
        g.cycles(2);
        c.r[a0].d[0] = objeto; co_await g.invoke(0x00100400u, 0x0032193Cu);
    }
    c.r[v0].d[0] = objeto;
    g.cycles(1);
    g.cycles(2);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_00324570: a0 = objeto. Si la palabra en objeto+128 es 0 reserva 24 bytes con operator_new_00100590 y, si no es
// nulo, los inicializa con FUN_00326770 (a1 = palabra en objeto+140, a2 = palabra en objeto+144, a3 = palabra en
// objeto+136, t0 = 0). Guarda el resultado en objeto+128 y retorna 1 si la palabra en su direccion no es 0. En
// cualquier otro caso retorna 0.
Task FUN_00324570(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t existente = g.read32(c.r[a0].w[0] + 128u);
    li(c, v0, existente);
    g.cycles(6);
    std::uint64_t objeto = c.r[a0].d[0];
    if (existente == 0u) {
        g.cycles(2);
        li(c, a0, 24u); co_await g.invoke(0x00100590u, 0x00324598u);
        g.cycles(2);
        if (c.r[v0].d[0] != 0ull) {
            li(c, a1, g.read32(static_cast<std::uint32_t>(objeto) + 140u));
            c.r[a0].d[0] = c.r[v0].d[0];
            li(c, a2, g.read32(static_cast<std::uint32_t>(objeto) + 144u));
            li(c, a3, g.read32(static_cast<std::uint32_t>(objeto) + 136u));
            g.cycles(6);
            c.r[t0].d[0] = 0ull; co_await g.invoke(0x00326770u, 0x003245B8u);
        }
        g.write32(static_cast<std::uint32_t>(objeto) + 128u, c.r[v0].w[0]);
        li(c, v0, g.read32(c.r[v0].w[0]));
        g.cycles(4);
        if (c.r[v0].d[0] != 0ull) {
            li(c, v0, 1u);
            g.cycles(1);
            g.cycles(4);
            co_return c.r[v0].d[0];
        }
        co_await g.loop(0x00324588u);
    }
    g.cycles(2);
    c.r[v0].d[0] = 0ull;
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_0015A210: a0 = objeto, a1 y a2 = punteros a palabras, a3 = indicador. Escribe 16 bits de la palabra en a2 en
// objeto+74, la palabra en a1 en objeto+64, el byte a3 en objeto+77 y 1 en los 16 bits de objeto+72. Si a3 no es 0
// pone f12 = 0, si no f12 = palabra en objeto+68. Llama a FUN_0015F010 (a0 = palabra en objeto+8 + 192) y luego por la
// tabla de la palabra en la palabra en objeto+8 (offset 8 y de ahi offset 36).
Task FUN_0015A210(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t metodo = c.r[t9].w[0];
    std::uint64_t objeto = c.r[s0].d[0];
    li(c, v1, g.read32((c.r[a2].w[0])));
    c.f[0] = g.read32((c.r[a1].w[0]));
    li(c, v0, 1u);
    objeto = c.r[a0].d[0];
    g.write16((c.r[a0].w[0] + 74u), static_cast<std::uint16_t>(c.r[v1].w[0]));
    g.write32((c.r[a0].w[0] + 64u), c.f[0]);
    g.write8((c.r[a0].w[0] + 77u), static_cast<std::uint8_t>(c.r[a3].w[0]));
    g.cycles(12);
    const bool a3_nulo = c.r[a3].d[0] == 0ull;
    g.write16((c.r[a0].w[0] + 72u), static_cast<std::uint16_t>(c.r[v0].w[0]));
    if (!a3_nulo) {
        c.f[12] = 0u;
        g.cycles(3);
        li(c, v0, g.read32((static_cast<std::uint32_t>(objeto) + 8u)));
    } else {
        c.f[12] = g.read32((static_cast<std::uint32_t>(objeto) + 68u));
        li(c, v0, g.read32((static_cast<std::uint32_t>(objeto) + 8u)));
        g.cycles(2);
    }
    g.cycles(2);
    li(c, a0, c.r[v0].w[0] + 192u);
    co_await g.invoke(0x0015F010u, 0x0015A25Cu);
    li(c, a0, g.read32((static_cast<std::uint32_t>(objeto) + 8u)));
    metodo = g.read32((c.r[a0].w[0] + 8u));
    metodo = g.read32((metodo + 36u));
    g.cycles(5);
    co_await g.invoke(metodo, 0x0015A270u);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_00319410: a0 = objeto. Lee la palabra en objeto+36; si no es 0 recorre una lista: guarda la palabra en nodo+68
// (menos 64 si no es 0), escribe 0 en nodo+68 y llama por la tabla del nodo (offset 24, a1 = 1) mientras el valor
// guardado no sea 0. Al final escribe 0 en objeto+36.
Task FUN_00319410(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t metodo = c.r[t9].w[0];
    std::uint64_t siguiente = c.r[s0].d[0];
    std::uint64_t objeto = c.r[s1].d[0];
    objeto = c.r[a0].d[0];
    li(c, a0, g.read32((c.r[a0].w[0] + 36u)));
    g.cycles(8);
    if (c.r[a0].d[0] != 0ull) {
        g.cycles(2);
        if (c.r[a0].d[0] != 0ull) {
            bool repetir;
            do {
                siguiente = word(g.read32((c.r[a0].w[0] + 68u)));
                g.cycles(3);
                if (siguiente != 0ull) {
                    siguiente = word(static_cast<std::uint32_t>(siguiente) - 64u);
                    g.cycles(1);
                }
                g.cycles(2);
                const bool nodo_nulo = c.r[a0].d[0] == 0ull;
                g.write32((c.r[a0].w[0] + 68u), 0u);
                if (!nodo_nulo) {
                    metodo = g.read32((c.r[a0].w[0]));
                    metodo = g.read32((metodo + 24u));
                    g.cycles(4);
                    li(c, a1, 1u);
                    co_await g.invoke(metodo, 0x00319460u);
                }
                g.cycles(2);
                repetir = siguiente != 0ull;
                c.r[a0].d[0] = siguiente;
                if (repetir) { co_await g.loop(0x00319438u); }
            } while (repetir);
        }
        g.write32((static_cast<std::uint32_t>(objeto) + 36u), 0u);
        g.cycles(1);
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_0032E560: a0 = objeto. Si (palabra en objeto+140 & 8) no es 0 y la palabra en objeto+308 no es 0:
// recorre la cadena que empieza en esa palabra; en cada nodo lee la palabra en nodo+4 (siguiente), la pone a 0 y llama
// por la tabla del nodo (palabra en nodo+0, offset 8) con a1 = 1. Luego escribe 0 en objeto+308. Retorna el v0 actual.
Task FUN_0032E560(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t metodo = c.r[t9].w[0];
    std::uint64_t siguiente = c.r[s0].d[0];
    std::uint64_t objeto = c.r[s1].d[0];
    li(c, v1, g.read32((c.r[a0].w[0] + 140u)));
    c.r[v1].d[0] = c.r[v1].d[0] & 8ull;
    g.cycles(8);
    const bool sin_bit = c.r[v1].d[0] == 0ull;
    objeto = c.r[a0].d[0];
    if (!sin_bit) {
        li(c, a0, g.read32((static_cast<std::uint32_t>(objeto) + 308u)));
        g.cycles(3);
        if (c.r[a0].d[0] != 0ull) {
            g.cycles(2);
            // a0 ya es distinto de 0 aqui y en cada vuelta (a0 = siguiente != 0)
            bool seguir;
            do {
                siguiente = word(g.read32((c.r[a0].w[0] + 4u)));
                g.cycles(3);
                g.write32((c.r[a0].w[0] + 4u), 0u);
                metodo = g.read32((c.r[a0].w[0]));
                metodo = g.read32((metodo + 8u));
                g.cycles(4);
                li(c, a1, 1u);
                co_await g.invoke(metodo, 0x0032E5B0u);
                g.cycles(2);
                seguir = siguiente != 0ull;
                c.r[a0].d[0] = siguiente;
                if (seguir) {
                    co_await g.loop(0x0032E594u);
                }
            } while (seguir);
            g.write32((static_cast<std::uint32_t>(objeto) + 308u), 0u);
            g.cycles(1);
        }
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_0015A280: a0 = objeto, a1 = puntero a una palabra X. Escribe el half 1 en objeto+72, lee X y la palabra en
// gp-28672 (Y). Convierte a float (cvt.s.w) las palabras en Y+56 y Y+60 y escribe en la palabra en objeto+8 (P): X en
// P+172 y P+176, (Y+56 - X) en P+180 y (Y+60 - X) en P+184. Llama por la tabla de P (offset 36, a0 = P), escribe el
// byte 0 en [objeto+8]+364 y la palabra 0 en [[objeto+0]+256]+4. Retorna el v0 de la llamada por la tabla.
Task FUN_0015A280(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t metodo = c.r[t9].w[0];
    std::uint32_t fp1 = c.f[1];
    std::uint32_t fp2 = c.f[2];
    std::uint64_t objeto = c.r[s0].d[0];
    li(c, v0, 1u);
    fp2 = g.read32((c.r[a1].w[0]));
    g.write16((c.r[a0].w[0] + 72u), static_cast<std::uint16_t>(c.r[v0].w[0]));
    objeto = c.r[a0].d[0];
    li(c, v0, g.read32((c.r[gp].w[0] - 28672u)));
    li(c, v1, g.read32((c.r[a0].w[0] + 8u)));
    fp1 = g.read32((c.r[v0].w[0] + 56u));
    c.f[0] = g.read32((c.r[v0].w[0] + 60u));
    fp1 = fp::cvt_s_w(fp1);
    c.f[0] = fp::cvt_s_w(c.f[0]);
    g.write32((c.r[v1].w[0] + 172u), fp2);
    fp1 = fp::ee::sub(c.fcr31, fp1, fp2);
    g.write32((c.r[v1].w[0] + 176u), fp2);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[0], fp2);
    g.write32((c.r[v1].w[0] + 180u), fp1);
    g.write32((c.r[v1].w[0] + 184u), c.f[0]);
    li(c, a0, g.read32((c.r[a0].w[0] + 8u)));
    metodo = g.read32((c.r[a0].w[0] + 8u));
    metodo = g.read32((metodo + 36u));
    g.cycles(24);
    co_await g.invoke(metodo, 0x0015A2E0u);
    li(c, v1, g.read32((static_cast<std::uint32_t>(objeto) + 8u)));
    g.write8((c.r[v1].w[0] + 364u), static_cast<std::uint8_t>(0u));
    li(c, v1, g.read32((static_cast<std::uint32_t>(objeto))));
    li(c, v1, g.read32((c.r[v1].w[0] + 256u)));
    g.write32((c.r[v1].w[0] + 4u), 0u);
    g.cycles(9);
    co_return c.r[v0].d[0];
}

// FUN_00326290: a0 = objeto, a1 = argumento1, a2 = argumento2. Si la palabra en objeto+240 es 0 reserva 28 bytes con
// operator_new_00100590 y, si no es nulo, los inicializa con FUN_00326920 (a1 = argumento1, a2 = argumento2, a3 =
// palabra en objeto+12, t0 = 0). Guarda el resultado en objeto+240 y retorna 1 si la palabra en su direccion no es 0.
// En cualquier otro caso retorna 0.
Task FUN_00326290(Guest &g) {
    Cpu &c = *g.c;
    std::uint64_t objeto = c.r[a0].d[0];
    const std::uint64_t argumento1 = c.r[a1].d[0];
    const std::uint32_t existente = g.read32(c.r[a0].w[0] + 240u);
    li(c, v0, existente);
    g.cycles(10);
    const std::uint64_t argumento2 = c.r[a2].d[0];
    if (existente == 0u) {
        g.cycles(2);
        li(c, a0, 28u); co_await g.invoke(0x00100590u, 0x003262C8u);
        g.cycles(2);
        if (c.r[v0].d[0] != 0ull) {
            li(c, a3, g.read32(static_cast<std::uint32_t>(objeto) + 12u));
            c.r[a1].d[0] = argumento1;
            c.r[a2].d[0] = argumento2;
            c.r[a0].d[0] = c.r[v0].d[0];
            g.cycles(6);
            c.r[t0].d[0] = 0ull; co_await g.invoke(0x00326920u, 0x003262E8u);
        }
        g.write32(static_cast<std::uint32_t>(objeto) + 240u, c.r[v0].w[0]);
        li(c, v0, g.read32(c.r[v0].w[0]));
        g.cycles(4);
        if (c.r[v0].d[0] != 0ull) {
            li(c, v0, 1u);
            g.cycles(1);
            g.cycles(6);
            co_return c.r[v0].d[0];
        }
        co_await g.loop(0x003262B8u);
    }
    g.cycles(2);
    c.r[v0].d[0] = 0ull;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_00150560: a0 = objeto, a1 = argumento. Si la palabra en objeto+272 no es nula y el half en objeto+264 es mayor
// que 0, recorre los indices desde 0 mientras sean menores que ese half: toma la palabra en (palabra en objeto+272) +
// indice*4 y, si no es nula, llama a FUN_00319220 con a0 = esa palabra y a1 = argumento.
Task FUN_00150560(Guest &g) {
    Cpu &c = *g.c;
    std::uint64_t objeto = c.r[a0].d[0];
    const std::uint32_t tabla = g.read32(c.r[a0].w[0] + 272u);
    li(c, v1, tabla);
    g.cycles(9);
    const std::uint64_t argumento = c.r[a1].d[0];
    if (tabla != 0u) {
        c.r[v1].d[0] = g.read16(static_cast<std::uint32_t>(objeto) + 264u);
        const bool hay = 0ll < c.r[v1].sd[0];
        g.cycles(4);
        std::uint64_t indice = 0ull;
        if (hay) {
            bool otra;
            do {
                li(c, v1, g.read32(static_cast<std::uint32_t>(objeto) + 272u));
                c.r[a0].d[0] = indice & 65535ull;
                li(c, a0, c.r[a0].w[0] << 2);
                li(c, v1, c.r[v1].w[0] + c.r[a0].w[0]);
                const std::uint32_t elemento = g.read32(c.r[v1].w[0]);
                li(c, a0, elemento);
                g.cycles(7);
                if (elemento != 0u) {
                    g.cycles(2);
                    c.r[a1].d[0] = argumento; co_await g.invoke(0x00319220u, 0x001505B8u);
                }
                li(c, v1, static_cast<std::uint32_t>(indice) + 1u);
                indice = c.r[v1].d[0] & 65535ull;
                c.r[v1].d[0] = g.read16(static_cast<std::uint32_t>(objeto) + 264u);
                c.r[v1].d[0] = static_cast<std::int64_t>(indice) < c.r[v1].sd[0] ? 1ull : 0ull;
                g.cycles(6);
                otra = c.r[v1].d[0] != 0ull;
                if (otra) { co_await g.loop(0x00150594u); }
            } while (otra);
        }
    }
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_001516F0: a0 = objeto, a1 = argumento. Si la palabra en objeto+56 no es 0 y el half en objeto+52 es > 0, llama
// FUN_0013E9E0 una vez por cada indice 0..half-1 con a0 = palabra en objeto+56 + 28*indice, a1 = 0 y a2 = argumento.
// Retorna el v0 actual.
Task FUN_001516F0(Guest &g) {
    Cpu &c = *g.c;
    std::uint64_t hay_cuenta = c.r[at].d[0];
    std::uint64_t indice = c.r[s0].d[0];
    std::uint64_t arg1 = c.r[s1].d[0];
    std::uint64_t objeto = c.r[s2].d[0];
    objeto = c.r[a0].d[0];
    li(c, v1, g.read32((c.r[a0].w[0] + 56u)));
    g.cycles(9);
    const bool sin_palabra_56 = c.r[v1].d[0] == 0ull;
    arg1 = c.r[a1].d[0];
    if (!sin_palabra_56) {
        c.r[v1].d[0] = g.read16((static_cast<std::uint32_t>(objeto) + 52u));
        hay_cuenta = 0ll < c.r[v1].sd[0] ? 1ull : 0ull;
        g.cycles(4);
        indice = 0ull;
        if (hay_cuenta != 0ull) {
            bool seguir;
            do {
                li(c, v0, g.read32((static_cast<std::uint32_t>(objeto) + 56u)));
                c.r[a0].d[0] = indice & 65535ull;
                li(c, v1, c.r[a0].w[0] << 3);
                c.r[a1].d[0] = 0ull;
                li(c, v1, c.r[v1].w[0] - c.r[a0].w[0]);
                c.r[a2].d[0] = arg1;
                li(c, v1, c.r[v1].w[0] << 2);
                g.cycles(9);
                li(c, a0, c.r[v0].w[0] + c.r[v1].w[0]);
                co_await g.invoke(0x0013E9E0u, 0x00151748u);
                c.r[v1].d[0] = g.read16((static_cast<std::uint32_t>(objeto) + 52u));
                li(c, a0, static_cast<std::uint32_t>(indice) + 1u);
                indice = c.r[a0].d[0] & 65535ull;
                c.r[v1].d[0] = static_cast<std::int64_t>(indice) < c.r[v1].sd[0] ? 1ull : 0ull;
                g.cycles(6);
                seguir = c.r[v1].d[0] != 0ull;
                if (seguir) {
                    co_await g.loop(0x00151724u);
                }
            } while (seguir);
        }
    }
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_00151780: a0 = objeto, a1 = argumento. Si la palabra en objeto+56 no es 0 y los 16 bits en objeto+52 son mayores
// que 0, recorre indices desde 0 mientras sean menores que esos 16 bits y llama a FUN_0013E9E0 con a0 = palabra en
// objeto+56 + indice*28, a1 = 1, a2 = argumento.
Task FUN_00151780(Guest &g) {
    Cpu &c = *g.c;
    std::uint64_t asm_tmp = c.r[at].d[0];
    std::uint64_t indice = c.r[s0].d[0];
    std::uint64_t arg1 = c.r[s1].d[0];
    std::uint64_t objeto = c.r[s2].d[0];
    objeto = c.r[a0].d[0];
    li(c, v1, g.read32((c.r[a0].w[0] + 56u)));
    g.cycles(9);
    const bool palabra_56_nula = c.r[v1].d[0] == 0ull;
    arg1 = c.r[a1].d[0];
    if (!palabra_56_nula) {
        c.r[v1].d[0] = g.read16((static_cast<std::uint32_t>(objeto) + 52u));
        asm_tmp = 0ll < c.r[v1].sd[0] ? 1ull : 0ull;
        g.cycles(4);
        const bool sin_elementos = asm_tmp == 0ull;
        indice = 0ull;
        if (!sin_elementos) {
            bool repetir;
            do {
                li(c, v0, g.read32((static_cast<std::uint32_t>(objeto) + 56u)));
                c.r[a0].d[0] = indice & 65535ull;
                li(c, v1, c.r[a0].w[0] << 3);
                li(c, a1, 1u);
                li(c, v1, c.r[v1].w[0] - c.r[a0].w[0]);
                c.r[a2].d[0] = arg1;
                li(c, v1, c.r[v1].w[0] << 2);
                g.cycles(9);
                li(c, a0, c.r[v0].w[0] + c.r[v1].w[0]);
                co_await g.invoke(0x0013E9E0u, 0x001517D8u);
                c.r[v1].d[0] = g.read16((static_cast<std::uint32_t>(objeto) + 52u));
                li(c, a0, static_cast<std::uint32_t>(indice) + 1u);
                indice = c.r[a0].d[0] & 65535ull;
                c.r[v1].d[0] = static_cast<std::int64_t>(indice) < c.r[v1].sd[0] ? 1ull : 0ull;
                g.cycles(6);
                repetir = c.r[v1].d[0] != 0ull;
                if (repetir) { co_await g.loop(0x001517B4u); }
            } while (repetir);
        }
    }
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_00324DF0: a0 = objeto, a1 = argumento. Toma la palabra en gp-28648 y la palabra en esa+40; elige la direccion
// 0x00527860+320 si no es 0 o 0x00527860+80 si es 0, lee ahi una palabra de 64 bits y calcula ((palabra & 32767) * 16 +
// 16) y su cociente por 16. Llama a FUN_003255F0 (a0 = argumento, a1 = direccion, a2 = tamano, a3 = 0x13000000, t0 =
// cociente | 0x50000000) y despues por la tabla de la palabra en objeto+168 (offset 16, a0 = objeto+160, a1 = objeto).
Task FUN_00324DF0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = 0x00520000u + 30816u;
    li(c, v1, base);
    li(c, v0, g.read32(c.r[gp].w[0] - 28648u));
    li(c, v0, g.read32(c.r[v0].w[0] + 40u));
    g.cycles(9);
    std::uint64_t objeto = c.r[a0].d[0];
    if (c.r[v0].d[0] != 0ull) {
        g.cycles(2);
        li(c, a2, c.r[v1].w[0] + 320u);
    } else {
        li(c, a2, c.r[v1].w[0] + 80u);
        g.cycles(1);
    }
    c.r[v1].d[0] = ld64(c.r[a2].w[0]);
    c.r[a0].d[0] = c.r[a1].d[0];
    c.r[a1].d[0] = c.r[a2].d[0];
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x50000000u);
    c.r[a3].sd[0] = static_cast<std::int32_t>(0x13000000u);
    const std::uint64_t tamano = ((c.r[v1].d[0] & 32767ull) << 4) + static_cast<std::uint64_t>(16ll);
    c.r[v1].d[0] = tamano;
    c.r[a2].d[0] = static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(tamano)));
    li(c, v1, static_cast<std::uint32_t>(static_cast<std::int32_t>(c.r[a2].w[0]) >> 4));
    g.cycles(13);
    c.r[t0].d[0] = c.r[v1].d[0] | c.r[v0].d[0]; co_await g.invoke(0x003255F0u, 0x00324E54u);
    std::uint32_t metodo = g.read32(static_cast<std::uint32_t>(objeto) + 168u);
    li(c, a0, static_cast<std::uint32_t>(objeto) + 160u);
    metodo = g.read32(metodo + 16u);
    g.cycles(5);
    c.r[a1].d[0] = objeto; co_await g.invoke(metodo, 0x00324E68u);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_0031EC90: a0 = objeto, a1 = argumento, a2 = tamano. Escribe 0x004D0000-15264 en objeto+52, calcula (a2+15)
// desplazado 4 bits a la derecha con signo (sumando 15 otra vez si es negativo), llama a operator_new_array_00100480
// (a0 = cantidad*16) y escribe en el objeto +12 (cantidad*16), +8 (v0), +20 (argumento), +4 (0x00320000-4800) y
// +16 (gp). Llama a FUN_0010F260 y escribe v0 en objeto+48. Retorna el objeto.
Task FUN_0031EC90(Guest &g) {
    Cpu &c = *g.c;
    std::uint64_t arg1 = c.r[s0].d[0];
    std::uint64_t objeto = c.r[s1].d[0];
    std::uint32_t cantidad = c.r[s2].w[0];
    c.r[v1].sd[0] = static_cast<std::int32_t>(0x004D0000u);
    li(c, v0, c.r[a2].w[0] + 15u);
    li(c, v1, c.r[v1].w[0] - 15264u);
    cantidad = static_cast<std::uint32_t>(static_cast<std::int32_t>(c.r[v0].w[0]) >> 4);
    objeto = c.r[a0].d[0];
    arg1 = c.r[a1].d[0];
    g.cycles(13);
    const bool no_negativo = c.r[v0].sd[0] >= 0;
    g.write32((c.r[a0].w[0] + 52u), c.r[v1].w[0]);
    if (!no_negativo) {
        li(c, v0, c.r[v0].w[0] + 15u);
        cantidad = static_cast<std::uint32_t>(static_cast<std::int32_t>(c.r[v0].w[0]) >> 4);
        g.cycles(2);
    }
    g.cycles(2);
    li(c, a0, cantidad << 4);
    co_await g.invoke(0x00100480u, 0x0031ECD4u);
    li(c, v1, cantidad << 4);
    c.r[a0].d[0] = objeto;
    g.write32((static_cast<std::uint32_t>(objeto) + 12u), c.r[v1].w[0]);
    c.r[v1].sd[0] = static_cast<std::int32_t>(0x00320000u);
    g.write32((static_cast<std::uint32_t>(objeto) + 8u), c.r[v0].w[0]);
    li(c, v1, c.r[v1].w[0] - 4800u);
    g.write32((static_cast<std::uint32_t>(objeto) + 20u), static_cast<std::uint32_t>(arg1));
    g.write32((static_cast<std::uint32_t>(objeto) + 4u), c.r[v1].w[0]);
    li(c, v1, c.r[gp].w[0]);
    g.cycles(11);
    g.write32((static_cast<std::uint32_t>(objeto) + 16u), c.r[v1].w[0]);
    co_await g.invoke(0x0010F260u, 0x0031ED00u);
    g.write32((static_cast<std::uint32_t>(objeto) + 48u), c.r[v0].w[0]);
    c.r[v0].d[0] = objeto;
    g.cycles(8);
    co_return c.r[v0].d[0];
}

// FUN_00321FE0: a0 = objeto, a1 = palabra A, a2 = palabra B. Escribe 0 en objeto+0 y +4, 0x004D0000 - 14744 en
// objeto+16, A en objeto+8 y B en objeto+12. Si A > 0 llama operator_new_array_00100480 con a0 = ((A - 1) / B + 1) * B
// + B y escribe en objeto+0 el resultado y en objeto+4 (resultado + B - 1) & (~B + 1). Retorna el objeto.
Task FUN_00321FE0(Guest &g) {
    Cpu &c = *g.c;
    std::uint64_t tamano = c.r[s0].d[0];
    std::uint64_t objeto = c.r[s1].d[0];
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x004D0000u);
    li(c, v0, c.r[v0].w[0] - 14744u);
    objeto = c.r[a0].d[0];
    tamano = c.r[a2].d[0];
    g.write32((c.r[a0].w[0]), 0u);
    g.write32((c.r[a0].w[0] + 4u), 0u);
    g.write32((c.r[a0].w[0] + 16u), c.r[v0].w[0]);
    g.write32((c.r[a0].w[0] + 8u), c.r[a1].w[0]);
    g.cycles(14);
    const bool hay_cuenta = c.r[a1].sd[0] > 0;
    g.write32((c.r[a0].w[0] + 12u), static_cast<std::uint32_t>(tamano));
    if (hay_cuenta) {
        li(c, v0, c.r[a1].w[0] - 1u);
        mmi::div(c, 0, c.r[v0].w[0], static_cast<std::uint32_t>(tamano));
        c.r[v0].d[0] = c.lo.d[0];
        li(c, v0, c.r[v0].w[0] + 1u);
        mmi::mult(c, 0, static_cast<std::uint32_t>(tamano), c.r[v0].w[0]);
        c.r[v0].d[0] = c.lo.d[0];
        g.cycles(7);
        li(c, a0, c.r[v0].w[0] + static_cast<std::uint32_t>(tamano));
        co_await g.invoke(0x00100480u, 0x0032203Cu);
        li(c, v1, static_cast<std::uint32_t>(tamano) - 1u);
        g.write32((static_cast<std::uint32_t>(objeto)), c.r[v0].w[0]);
        li(c, v1, c.r[v0].w[0] + c.r[v1].w[0]);
        c.r[v0].d[0] = ~(tamano | 0ull);
        li(c, v0, c.r[v0].w[0] + 1u);
        c.r[v0].d[0] = c.r[v0].d[0] & c.r[v1].d[0];
        g.cycles(8);
        g.write32((static_cast<std::uint32_t>(objeto) + 4u), c.r[v0].w[0]);
        co_await g.loop(0x00322018u);
    }
    g.cycles(2);
    c.r[v0].d[0] = objeto;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// destruct_003217A0: a0 = objeto, a1 = argumento. Si el objeto no es 0: escribe las palabras 0x004D0000 - 14800 en objeto+0,
// 0x004D0000 - 14784 en objeto+84 y 0x004D0000 - 14768 en objeto+88; si la direccion objeto+92 no es 0 llama
// FUN_00321DF0 (a0 = objeto+104, a1 = 0); llama FUN_0031EC20 (a0 = objeto+32, a1 = 0) y FUN_00320500 (a0 = objeto, a1 =
// 0). Si el half con signo del argumento es > 0 llama operator_delete_00100400 con a0 = objeto. Retorna el objeto.
Task destruct_003217A0(Guest &g) {
    Cpu &c = *g.c;
    std::uint64_t objeto = c.r[s0].d[0];
    std::uint64_t arg1 = c.r[s1].d[0];
    objeto = c.r[a0].d[0];
    g.cycles(7);
    arg1 = c.r[a1].d[0];
    if (objeto != 0ull) {
        c.r[v1].sd[0] = static_cast<std::int32_t>(0x004D0000u);
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x004D0000u);
        li(c, v1, c.r[v1].w[0] - 14800u);
        li(c, v0, c.r[v0].w[0] - 14784u);
        g.write32((static_cast<std::uint32_t>(objeto)), c.r[v1].w[0]);
        c.r[v1].sd[0] = static_cast<std::int32_t>(0x004D0000u);
        g.write32((static_cast<std::uint32_t>(objeto) + 84u), c.r[v0].w[0]);
        li(c, v1, c.r[v1].w[0] - 14768u);
        li(c, v0, static_cast<std::uint32_t>(objeto) + 92u);
        g.cycles(11);
        const bool sin_palabra_92 = c.r[v0].d[0] == 0ull;
        g.write32((static_cast<std::uint32_t>(objeto) + 88u), c.r[v1].w[0]);
        if (!sin_palabra_92) {
            li(c, a0, static_cast<std::uint32_t>(objeto) + 104u);
            g.cycles(3);
            c.r[a1].d[0] = 0ull;
            co_await g.invoke(0x00321DF0u, 0x003217F4u);
        }
        li(c, a0, static_cast<std::uint32_t>(objeto) + 32u);
        g.cycles(3);
        c.r[a1].d[0] = 0ull;
        co_await g.invoke(0x0031EC20u, 0x00321800u);
        c.r[a0].d[0] = objeto;
        g.cycles(3);
        c.r[a1].d[0] = 0ull;
        co_await g.invoke(0x00320500u, 0x0032180Cu);
        c.r[v0].d[0] = arg1 << 48;
        c.r[v0].d[0] = static_cast<std::uint64_t>(c.r[v0].sd[0] >> 48);
        g.cycles(4);
        const bool no_borrar = c.r[v0].sd[0] <= 0;
        c.r[v0].d[0] = objeto;
        if (no_borrar) {
            g.cycles(5);
            co_return c.r[v0].d[0];
        }
        g.cycles(2);
        c.r[a0].d[0] = objeto;
        co_await g.invoke(0x00100400u, 0x00321824u);
    }
    c.r[v0].d[0] = objeto;
    g.cycles(1);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// destruct_003248E0: a0 = objeto, a1 = argumento. Si objeto no es 0 escribe en objeto+52 y objeto+64 las constantes
// 0x004D0000-14528 y 0x004D0000-14516, llama a FUN_0031F5B0 (a0 = palabra en gp-28656, a1 = objeto+64), si la direccion
// objeto+68 no es 0 llama a FUN_00321DF0 (a0 = objeto+80, a1 = 0), llama a FUN_00325760 (a1 = 0) y, si el half bajo con
// signo de a1 es mayor que 0, a operator_delete_00100400. Retorna el objeto.
Task destruct_003248E0(Guest &g) {
    Cpu &c = *g.c;
    std::uint64_t objeto = c.r[s0].d[0];
    std::uint64_t arg1 = c.r[s1].d[0];
    objeto = c.r[a0].d[0];
    g.cycles(7);
    const bool objeto_nulo = objeto == 0ull;
    arg1 = c.r[a1].d[0];
    if (!objeto_nulo) {
        c.r[v1].sd[0] = static_cast<std::int32_t>(0x004D0000u);
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x004D0000u);
        li(c, v1, c.r[v1].w[0] - 14528u);
        li(c, v0, c.r[v0].w[0] - 14516u);
        g.write32((static_cast<std::uint32_t>(objeto) + 52u), c.r[v1].w[0]);
        c.r[a1].d[0] = objeto;
        g.cycles(8);
        const bool objeto_nulo_2 = objeto == 0ull;
        g.write32((static_cast<std::uint32_t>(objeto) + 64u), c.r[v0].w[0]);
        if (!objeto_nulo_2) {
            li(c, a1, c.r[a1].w[0] + 64u);
            g.cycles(1);
        }
        g.cycles(2);
        li(c, a0, g.read32((c.r[gp].w[0] - 28656u)));
        co_await g.invoke(0x0031F5B0u, 0x00324928u);
        li(c, v0, static_cast<std::uint32_t>(objeto) + 68u);
        g.cycles(3);
        const bool direccion_68_nula = c.r[v0].d[0] == 0ull;
        c.r[a0].d[0] = objeto;
        if (!direccion_68_nula) {
            li(c, a0, static_cast<std::uint32_t>(objeto) + 80u);
            g.cycles(3);
            c.r[a1].d[0] = 0ull;
            co_await g.invoke(0x00321DF0u, 0x00324940u);
            c.r[a0].d[0] = objeto;
            g.cycles(1);
        }
        g.cycles(2);
        c.r[a1].d[0] = 0ull;
        co_await g.invoke(0x00325760u, 0x0032494Cu);
        c.r[v0].d[0] = arg1 << 48;
        c.r[v0].d[0] = static_cast<std::uint64_t>(c.r[v0].sd[0] >> 48);
        g.cycles(4);
        const bool sin_borrar = c.r[v0].sd[0] <= 0;
        c.r[v0].d[0] = objeto;
        if (sin_borrar) {
            g.cycles(5);
            co_return c.r[v0].d[0];
        }
        g.cycles(2);
        c.r[a0].d[0] = objeto;
        co_await g.invoke(0x00100400u, 0x00324964u);
    }
    c.r[v0].d[0] = objeto;
    g.cycles(1);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// destruct_00324990: a0 = objeto, a1 = argumento. Si el objeto no es 0: escribe en objeto+52 la palabra 0x004D0000 - 14496
// y luego 0x004D0000 - 14464; llama FUN_0031E2A0 (a0 = objeto+208, a1 = -1), FUN_00328010 (a0 = objeto+160, a1 = -1),
// FUN_00327EE0 (a0 = objeto+112, a1 = -1), FUN_00327EE0 (a0 = objeto+64, a1 = -1) y FUN_00325760 (a0 = objeto, a1 = 0).
// Si el half con signo del argumento es > 0 llama operator_delete_00100400 con a0 = objeto. Retorna el objeto.
Task destruct_00324990(Guest &g) {
    Cpu &c = *g.c;
    std::uint64_t arg1 = c.r[s0].d[0];
    std::uint64_t objeto = c.r[s1].d[0];
    objeto = c.r[a0].d[0];
    g.cycles(7);
    arg1 = c.r[a1].d[0];
    if (objeto != 0ull) {
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x004D0000u);
        li(c, v0, c.r[v0].w[0] - 14496u);
        g.cycles(4);
        g.write32((static_cast<std::uint32_t>(objeto) + 52u), c.r[v0].w[0]);
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x004D0000u);
        li(c, a0, static_cast<std::uint32_t>(objeto) + 208u);
        li(c, v0, c.r[v0].w[0] - 14464u);
        li(c, a1, 0u - 1u);
        g.cycles(6);
        g.write32((static_cast<std::uint32_t>(objeto) + 52u), c.r[v0].w[0]);
        co_await g.invoke(0x0031E2A0u, 0x003249D4u);
        li(c, a0, static_cast<std::uint32_t>(objeto) + 160u);
        g.cycles(3);
        li(c, a1, 0u - 1u);
        co_await g.invoke(0x00328010u, 0x003249E0u);
        li(c, a0, static_cast<std::uint32_t>(objeto) + 112u);
        g.cycles(3);
        li(c, a1, 0u - 1u);
        co_await g.invoke(0x00327EE0u, 0x003249ECu);
        li(c, a0, static_cast<std::uint32_t>(objeto) + 64u);
        g.cycles(3);
        li(c, a1, 0u - 1u);
        co_await g.invoke(0x00327EE0u, 0x003249F8u);
        c.r[a0].d[0] = objeto;
        g.cycles(3);
        c.r[a1].d[0] = 0ull;
        co_await g.invoke(0x00325760u, 0x00324A04u);
        c.r[v0].d[0] = arg1 << 48;
        c.r[v0].d[0] = static_cast<std::uint64_t>(c.r[v0].sd[0] >> 48);
        g.cycles(4);
        const bool no_borrar = c.r[v0].sd[0] <= 0;
        c.r[v0].d[0] = objeto;
        if (no_borrar) {
            g.cycles(5);
            co_return c.r[v0].d[0];
        }
        g.cycles(2);
        c.r[a0].d[0] = objeto;
        co_await g.invoke(0x00100400u, 0x00324A1Cu);
    }
    c.r[v0].d[0] = objeto;
    g.cycles(1);
    g.cycles(5);
    co_return c.r[v0].d[0];
}
//  FUN_00325D80: a0 = objeto, a1 = argumento. Si la palabra en objeto+252 tiene algun bit de 6, borra el bit de valor 2
// (palabra & -3) de esa palabra, llama por la tabla de la palabra en objeto+120 (offset 16, a0 = objeto+112) y a
// FUN_003284E0 (a0 = 0x00520000+31392, a1 = argumento) y relee la palabra en objeto+244; si no, solo relee esa palabra.
// Si no es 0 llama por su tabla (offset 152 y luego 32, a1 = argumento). Termina llamando por la tabla de la palabra en
// objeto+40 (offset 16, a0 = objeto+32, a1 = argumento).
Task FUN_00325D80(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t metodo = c.r[t9].w[0];
    std::uint64_t arg1 = c.r[s0].d[0];
    std::uint64_t objeto = c.r[s1].d[0];
    objeto = c.r[a0].d[0];
    li(c, v0, g.read32((c.r[a0].w[0] + 252u)));
    c.r[v0].d[0] = c.r[v0].d[0] & 6ull;
    g.cycles(9);
    const bool con_bits = c.r[v0].d[0] != 0ull;
    arg1 = c.r[a1].d[0];
    if (con_bits) {
        li(c, v1, g.read32((static_cast<std::uint32_t>(objeto) + 252u)));
        li(c, v0, 0u - 3u);
        c.r[v0].d[0] = c.r[v1].d[0] & c.r[v0].d[0];
        g.write32((static_cast<std::uint32_t>(objeto) + 252u), c.r[v0].w[0]);
        metodo = g.read32((static_cast<std::uint32_t>(objeto) + 120u));
        metodo = g.read32((metodo + 16u));
        g.cycles(8);
        li(c, a0, static_cast<std::uint32_t>(objeto) + 112u);
        co_await g.invoke(metodo, 0x00325DFCu);
        c.r[a0].sd[0] = static_cast<std::int32_t>(0x00520000u);
        c.r[a1].d[0] = arg1;
        g.cycles(4);
        li(c, a0, c.r[a0].w[0] + 31392u);
        co_await g.invoke(0x003284E0u, 0x00325E0Cu);
        g.cycles(2);
        li(c, a0, g.read32((static_cast<std::uint32_t>(objeto) + 244u)));
        co_await g.loop(0x00325DA8u);
    } else {
        li(c, a0, g.read32((static_cast<std::uint32_t>(objeto) + 244u)));
        g.cycles(1);
    }
    g.cycles(2);
    if (c.r[a0].d[0] != 0ull) {
        metodo = g.read32((c.r[a0].w[0] + 152u));
        metodo = g.read32((metodo + 32u));
        g.cycles(4);
        c.r[a1].d[0] = arg1;
        co_await g.invoke(metodo, 0x00325DC0u);
    }
    metodo = g.read32((static_cast<std::uint32_t>(objeto) + 40u));
    c.r[a1].d[0] = arg1;
    metodo = g.read32((metodo + 16u));
    g.cycles(5);
    li(c, a0, static_cast<std::uint32_t>(objeto) + 32u);
    co_await g.invoke(metodo, 0x00325DD4u);
    g.cycles(2);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_0014E510: a0 = objeto, a1 = argumento. Llama FUN_0013EE30 con a0 = palabra en [[objeto]+256]. Si devuelve 1:
// si la palabra en objeto+8 no es 0 llama FUN_002B74D0 con a0 = esa palabra y a1 = objeto (o la palabra en objeto+4 si
// el objeto no es 0) y pone esa palabra a 0; si el argumento es 0 llama get_game_001363C0 y lo sustituye por la
// palabra en v0+12; llama FUN_00319DC0 (a0 = argumento, a1 = objeto o la palabra en objeto+4) y FUN_001505F0 (a0 =
// palabra en objeto+0, a1 = argumento). Retorna el v0 actual.
Task FUN_0014E510(Guest &g) {
    Cpu &c = *g.c;
    std::uint64_t arg1 = c.r[s0].d[0];
    std::uint64_t objeto = c.r[s1].d[0];
    objeto = c.r[a0].d[0];
    li(c, v0, g.read32((c.r[a0].w[0])));
    li(c, a0, g.read32((c.r[v0].w[0] + 256u)));
    g.cycles(9);
    arg1 = c.r[a1].d[0];
    co_await g.invoke(0x0013EE30u, 0x0014E534u);
    li(c, v1, 1u);
    g.cycles(3);
    if (c.r[v0].d[0] == c.r[v1].d[0]) {
        li(c, a0, g.read32((static_cast<std::uint32_t>(objeto) + 8u)));
        g.cycles(3);
        if (c.r[a0].d[0] != 0ull) {
            g.cycles(2);
            c.r[a1].d[0] = objeto;
            if (objeto != 0ull) {
                li(c, a1, g.read32((static_cast<std::uint32_t>(objeto) + 4u)));
                g.cycles(1);
            }
            g.cycles(2);
            co_await g.invoke(0x002B74D0u, 0x0014E560u);
            g.write32((static_cast<std::uint32_t>(objeto) + 8u), 0u);
            g.cycles(1);
        }
        g.cycles(2);
        if (arg1 == 0ull) {
            g.cycles(2);
            co_await g.invoke(0x001363C0u, 0x0014E59Cu);
            g.cycles(2);
            arg1 = word(g.read32((c.r[v0].w[0] + 12u)));
            co_await g.loop(0x0014E56Cu);
        }
        g.cycles(2);
        c.r[a1].d[0] = objeto;
        if (objeto != 0ull) {
            li(c, a1, g.read32((static_cast<std::uint32_t>(objeto) + 4u)));
            g.cycles(1);
        }
        g.cycles(2);
        c.r[a0].d[0] = arg1;
        co_await g.invoke(0x00319DC0u, 0x0014E580u);
        li(c, a0, g.read32((static_cast<std::uint32_t>(objeto))));
        g.cycles(3);
        c.r[a1].d[0] = arg1;
        co_await g.invoke(0x001505F0u, 0x0014E58Cu);
        g.cycles(2);
    } else {
        g.cycles(1);
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_00317330: a0 = objeto, a1 = origen. Copia las palabras en origen+0 y origen+4 a objeto+48 y objeto+52. Si la
// palabra en objeto+44 no es nula escribe ambas en sp+56 y sp+60 y llama a FUN_00325080 (a1 = sp+56), FUN_00325040 y
// FUN_00324FF0 (a0 = palabra en objeto+44, a1 = objeto+48). Copia las palabras en origen+12 y origen+8 a objeto+60 y
// objeto+56 y, si la palabra en objeto+44 no es nula, vuelve a llamar a FUN_00325040 y FUN_00324FF0.
Task FUN_00317330(Guest &g) {
    Cpu &c = *g.c;
    li(c, a2, g.read32(c.r[a1].w[0] + 4u));
    li(c, v1, g.read32(c.r[a1].w[0]));
    std::uint64_t objeto = c.r[a0].d[0];
    g.write32(c.r[a0].w[0] + 52u, c.r[a2].w[0]);
    g.write32(c.r[a0].w[0] + 48u, c.r[v1].w[0]);
    std::uint32_t palabra_44 = g.read32(c.r[a0].w[0] + 44u);
    li(c, a0, palabra_44);
    g.cycles(12);
    const std::uint64_t origen = c.r[a1].d[0];
    if (palabra_44 != 0u) {
        g.write32(c.r[sp].w[0] + 56u, c.r[v1].w[0]);
        li(c, a1, c.r[sp].w[0] + 56u);
        g.cycles(4);
        g.write32(c.r[sp].w[0] + 60u, c.r[a2].w[0]);
        co_await g.invoke(0x00325080u, 0x003173A4u);
        li(c, a0, g.read32(static_cast<std::uint32_t>(objeto) + 44u));
        g.cycles(3);
        li(c, a1, static_cast<std::uint32_t>(objeto) + 48u); co_await g.invoke(0x00325040u, 0x003173B0u);
        li(c, a0, g.read32(static_cast<std::uint32_t>(objeto) + 44u));
        g.cycles(3);
        li(c, a1, static_cast<std::uint32_t>(objeto) + 48u); co_await g.invoke(0x00324FF0u, 0x003173BCu);
        g.cycles(2);
        li(c, a1, g.read32(static_cast<std::uint32_t>(origen) + 12u));
        co_await g.loop(0x00317364u);
    } else {
        li(c, a1, g.read32(static_cast<std::uint32_t>(origen) + 12u));
        g.cycles(1);
    }
    li(c, v1, g.read32(static_cast<std::uint32_t>(origen) + 8u));
    palabra_44 = g.read32(static_cast<std::uint32_t>(objeto) + 44u);
    li(c, a0, palabra_44);
    g.write32(static_cast<std::uint32_t>(objeto) + 60u, c.r[a1].w[0]);
    g.cycles(5);
    g.write32(static_cast<std::uint32_t>(objeto) + 56u, c.r[v1].w[0]);
    if (palabra_44 != 0u) {
        g.cycles(2);
        li(c, a1, static_cast<std::uint32_t>(objeto) + 48u); co_await g.invoke(0x00325040u, 0x00317380u);
        li(c, a0, g.read32(static_cast<std::uint32_t>(objeto) + 44u));
        g.cycles(3);
        li(c, a1, static_cast<std::uint32_t>(objeto) + 48u); co_await g.invoke(0x00324FF0u, 0x0031738Cu);
        g.cycles(2);
    } else {
        g.cycles(1);
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_00318C20: a0 = objeto, a1 = puntero a 3 bytes. Lee los bytes en a1+0 (v0), a1+1 (a2) y a1+2 (a3), toma f12..f15
// como fp23, fp22, fp21 y fp20, llama FUN_00327780 con a0 = objeto+16 y a1 = primer byte y luego escribe en objeto+8
// y objeto+12 dos valores calculados en coma flotante con la constante 0x3F000000. Retorna el v0 actual.
Task FUN_00318C20(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t fp1 = c.f[1];
    std::uint32_t fp2 = c.f[2];
    std::uint32_t fp3 = c.f[3];
    std::uint32_t fp4 = c.f[4];
    std::uint64_t objeto = c.r[s0].d[0];
    std::uint32_t fp20 = c.f[20];
    std::uint32_t fp21 = c.f[21];
    std::uint32_t fp22 = c.f[22];
    std::uint32_t fp23 = c.f[23];
    c.r[v0].d[0] = g.read8((c.r[a1].w[0]));
    c.r[a2].d[0] = g.read8((c.r[a1].w[0] + 1u));
    c.r[a3].d[0] = g.read8((c.r[a1].w[0] + 2u));
    objeto = c.r[a0].d[0];
    li(c, a0, static_cast<std::uint32_t>(objeto) + 16u);
    fp23 = c.f[12];
    fp22 = c.f[13];
    fp21 = c.f[14];
    fp20 = c.f[15];
    g.cycles(18);
    c.r[a1].d[0] = c.r[v0].d[0];
    co_await g.invoke(0x00327780u, 0x00318C68u);
    fp2 = fp::ee::sub(c.fcr31, fp21, fp20);
    c.r[v1].sd[0] = static_cast<std::int32_t>(0x3F000000u);
    fp1 = fp::ee::add(c.fcr31, fp22, fp23);
    fp2 = fp::ee::mul(c.fcr31, fp2, fp1);
    fp4 = fp::ee::sub(c.fcr31, fp22, fp23);
    fp3 = fp::ee::div(c.fcr31, fp2, fp4);
    fp2 = fp::ee::add(c.fcr31, fp21, fp20);
    fp2 = fp::ee::add(c.fcr31, fp2, fp3);
    c.f[0] = c.r[v1].w[0];
    fp1 = fp::ee::mul(c.fcr31, fp22, fp23);
    fp2 = fp::ee::mul(c.fcr31, c.f[0], fp2);
    c.f[0] = fp::ee::sub(c.fcr31, fp20, fp21);
    c.f[0] = fp::ee::mul(c.fcr31, fp1, c.f[0]);
    c.f[0] = fp::ee::div(c.fcr31, c.f[0], fp4);
    g.write32((static_cast<std::uint32_t>(objeto) + 8u), fp2);
    g.write32((static_cast<std::uint32_t>(objeto) + 12u), c.f[0]);
    g.cycles(24);
    co_return c.r[v0].d[0];
}

// construct_0032A750: a0 = objeto, a1 = argumento. Llama a FUN_0032CED0, escribe las constantes 0x004D0000-13504 en objeto y
// 0x004D0000-13464 en objeto+64 y llama a FUN_00319AB0 (a1 = 0, a2 = 16 bits de a1, a3 = 1, t0 = 1). Escribe 4 en
// objeto+56 y un valor de 64 bits en objeto+48, llama por la tabla de la palabra en objeto (offsets 32 y 28, este
// ultimo con a1 = argumento). Retorna el objeto.
Task construct_0032A750(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t metodo = c.r[t9].w[0];
    std::uint64_t arg1 = c.r[s0].d[0];
    std::uint64_t objeto = c.r[s1].d[0];
    objeto = c.r[a0].d[0];
    g.cycles(7);
    arg1 = c.r[a1].d[0];
    co_await g.invoke(0x0032CED0u, 0x0032A76Cu);
    c.r[v1].sd[0] = static_cast<std::int32_t>(0x004D0000u);
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x004D0000u);
    li(c, v1, c.r[v1].w[0] - 13504u);
    li(c, v0, c.r[v0].w[0] - 13464u);
    li(c, a3, 1u);
    g.write32((static_cast<std::uint32_t>(objeto)), c.r[v1].w[0]);
    c.r[a2].d[0] = arg1 & 65535ull;
    g.write32((static_cast<std::uint32_t>(objeto) + 64u), c.r[v0].w[0]);
    c.r[a0].d[0] = objeto;
    c.r[a1].d[0] = 0ull;
    g.cycles(12);
    c.r[t0].d[0] = c.r[a3].d[0];
    co_await g.invoke(0x00319AB0u, 0x0032A79Cu);
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x10020000u);
    c.r[a1].d[0] = 0ull | 32768ull;
    c.r[v1].d[0] = c.r[v0].d[0] | 16384ull;
    li(c, v0, 4u);
    st64((static_cast<std::uint32_t>(objeto) + 56u), c.r[v0].d[0]);
    c.r[v0].d[0] = c.r[v1].d[0] << 32;
    c.r[v0].d[0] = c.r[a1].d[0] | c.r[v0].d[0];
    st64((static_cast<std::uint32_t>(objeto) + 48u), c.r[v0].d[0]);
    metodo = g.read32((static_cast<std::uint32_t>(objeto)));
    metodo = g.read32((metodo + 32u));
    g.cycles(12);
    c.r[a0].d[0] = objeto;
    co_await g.invoke(metodo, 0x0032A7CCu);
    metodo = g.read32((static_cast<std::uint32_t>(objeto)));
    c.r[a1].d[0] = arg1;
    metodo = g.read32((metodo + 28u));
    g.cycles(5);
    c.r[a0].d[0] = objeto;
    co_await g.invoke(metodo, 0x0032A7E0u);
    c.r[v0].d[0] = objeto;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_0032E7D0: a0 = objeto, a1 = valor guardado. Lee la palabra en objeto+676; si no es 0 llama a FUN_002B74D0 (a1 =
// objeto+32 salvo objeto 0) y escribe 0 en objeto+676. Si el valor guardado es 0 llama a get_game_001363C0 y lo
// reemplaza por la palabra en v0+12. Llama a FUN_00319DC0 (a0 = valor guardado) y FUN_0013EE30 (a0 = objeto); si su
// v0 es 1 escribe 2 en objeto, llama a get_game_001363C0 y escribe la palabra en v0+36 en objeto+12.
Task FUN_0032E7D0(Guest &g) {
    Cpu &c = *g.c;
    std::uint64_t guardado = c.r[s0].d[0];
    std::uint64_t objeto = c.r[s1].d[0];
    objeto = c.r[a0].d[0];
    li(c, a0, g.read32((c.r[a0].w[0] + 676u)));
    g.cycles(8);
    const bool palabra_676_nula = c.r[a0].d[0] == 0ull;
    guardado = c.r[a1].d[0];
    if (!palabra_676_nula) {
        g.cycles(2);
        const bool objeto_nulo = objeto == 0ull;
        c.r[a1].d[0] = objeto;
        if (!objeto_nulo) {
            li(c, a1, c.r[a1].w[0] + 32u);
            g.cycles(1);
        }
        g.cycles(2);
        co_await g.invoke(0x002B74D0u, 0x0032E804u);
        g.write32((static_cast<std::uint32_t>(objeto) + 676u), 0u);
        g.cycles(1);
    }
    g.cycles(2);
    if (guardado == 0ull) {
        g.cycles(2);
        co_await g.invoke(0x001363C0u, 0x0032E848u);
        g.cycles(2);
        guardado = word(g.read32((c.r[v0].w[0] + 12u)));
        co_await g.loop(0x0032E810u);
    }
    g.cycles(2);
    const bool objeto_nulo_2 = objeto == 0ull;
    c.r[a1].d[0] = objeto;
    if (!objeto_nulo_2) {
        li(c, a1, static_cast<std::uint32_t>(objeto) + 32u);
        g.cycles(1);
    }
    g.cycles(2);
    c.r[a0].d[0] = guardado;
    co_await g.invoke(0x00319DC0u, 0x0032E824u);
    g.cycles(2);
    c.r[a0].d[0] = objeto;
    co_await g.invoke(0x0013EE30u, 0x0032E82Cu);
    li(c, v1, 1u);
    g.cycles(3);
    if (c.r[v0].d[0] == c.r[v1].d[0]) {
        li(c, v0, 2u);
        g.cycles(3);
        g.write32((static_cast<std::uint32_t>(objeto)), c.r[v0].w[0]);
        co_await g.invoke(0x001363C0u, 0x0032E85Cu);
        li(c, v1, g.read32((c.r[v0].w[0] + 36u)));
        g.cycles(3);
        g.write32((static_cast<std::uint32_t>(objeto) + 12u), c.r[v1].w[0]);
        co_await g.loop(0x0032E838u);
    }
    g.cycles(2);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_00159D60: a0 = objeto. Llama a operator_delete_array_00100380 con la palabra en objeto+0 y la pone a 0. Para
// cada palabra en objeto+4, +8, +12 y +16 que no sea nula llama por la tabla (palabra en palabra+12 para la de +4 y
// palabra+8 para las demas, luego offset 8) con a1 = 1, y despues la pone a 0.
Task FUN_00159D60(Guest &g) {
    Cpu &c = *g.c;
    probe(c, 0x00159D60u);
    std::uint64_t objeto = c.r[a0].d[0];
    g.cycles(6);
    li(c, a0, g.read32(c.r[a0].w[0])); co_await g.invoke(0x00100380u, 0x00159D78u);
    g.write32(static_cast<std::uint32_t>(objeto), 0u);
    std::uint32_t hijo = g.read32(static_cast<std::uint32_t>(objeto) + 4u);
    li(c, a0, hijo);
    g.cycles(4);
    std::uint32_t metodo;
    if (hijo != 0u) {
        metodo = g.read32(hijo + 12u);
        metodo = g.read32(metodo + 8u);
        g.cycles(4);
        li(c, a1, 1u); co_await g.invoke(metodo, 0x00159D98u);
    }
    g.write32(static_cast<std::uint32_t>(objeto) + 4u, 0u);
    hijo = g.read32(static_cast<std::uint32_t>(objeto) + 8u);
    li(c, a0, hijo);
    g.cycles(4);
    if (hijo != 0u) {
        metodo = g.read32(hijo + 8u);
        metodo = g.read32(metodo + 8u);
        g.cycles(4);
        li(c, a1, 1u); co_await g.invoke(metodo, 0x00159DB8u);
    }
    g.write32(static_cast<std::uint32_t>(objeto) + 8u, 0u);
    hijo = g.read32(static_cast<std::uint32_t>(objeto) + 12u);
    li(c, a0, hijo);
    g.cycles(4);
    if (hijo != 0u) {
        metodo = g.read32(hijo + 8u);
        metodo = g.read32(metodo + 8u);
        g.cycles(4);
        li(c, a1, 1u); co_await g.invoke(metodo, 0x00159DD8u);
    }
    g.write32(static_cast<std::uint32_t>(objeto) + 12u, 0u);
    hijo = g.read32(static_cast<std::uint32_t>(objeto) + 16u);
    li(c, a0, hijo);
    g.cycles(4);
    if (hijo != 0u) {
        metodo = g.read32(hijo + 8u);
        metodo = g.read32(metodo + 8u);
        g.cycles(4);
        li(c, a1, 1u); co_await g.invoke(metodo, 0x00159DF8u);
    }
    g.write32(static_cast<std::uint32_t>(objeto) + 16u, 0u);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_00316E30: a0 = objeto, a1 = argumento. Lee el byte en objeto+36; si es 0 retorna el v0 actual. Si no es 0, toma
// la palabra en objeto+44 (si no es 0 sustituye el argumento por ella), llama FUN_003172D0 con a0 = objeto y a1 =
// argumento, copia a objeto+68 la palabra en [objeto+64]+16 y recorre hacia atras: mientras la palabra en objeto+68 sea
// > 0 la decrementa, lee el elemento de la lista [objeto+64] y, si no es 0, llama por su tabla (palabra en +4 del
// elemento, offset 12) con a1 = argumento. Retorna el v0 actual.
Task FUN_00316E30(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t metodo = c.r[t9].w[0];
    std::uint64_t arg1 = c.r[s0].d[0];
    std::uint64_t objeto = c.r[s1].d[0];
    objeto = c.r[a0].d[0];
    c.r[v1].d[0] = g.read8((c.r[a0].w[0] + 36u));
    g.cycles(8);
    const bool byte_cero = c.r[v1].d[0] == 0ull;
    arg1 = c.r[a1].d[0];
    if (!byte_cero) {
        li(c, v0, g.read32((static_cast<std::uint32_t>(objeto) + 44u)));
        g.cycles(3);
        const bool sin_palabra = c.r[v0].d[0] == 0ull;
        c.r[a0].d[0] = objeto;
        if (!sin_palabra) {
            arg1 = c.r[v0].d[0];
            g.cycles(1);
        }
        g.cycles(2);
        c.r[a1].d[0] = arg1;
        co_await g.invoke(0x003172D0u, 0x00316E68u);
        li(c, v1, g.read32((static_cast<std::uint32_t>(objeto) + 64u)));
        li(c, v1, g.read32((c.r[v1].w[0] + 16u)));
        g.write32((static_cast<std::uint32_t>(objeto) + 68u), c.r[v1].w[0]);
        li(c, v1, g.read32((static_cast<std::uint32_t>(objeto) + 68u)));
        g.cycles(4);
        for (;;) {
            g.cycles(2);
            if (c.r[v1].sd[0] <= 0) {
                g.cycles(2);
                c.r[a0].d[0] = 0ull;
                co_await g.loop(0x00316EA0u);
            } else {
                li(c, a1, g.read32((static_cast<std::uint32_t>(objeto) + 64u)));
                li(c, a0, c.r[v1].w[0] - 1u);
                li(c, v1, c.r[a0].w[0] << 2);
                li(c, a1, g.read32((c.r[a1].w[0])));
                li(c, v1, c.r[a1].w[0] + c.r[v1].w[0]);
                g.write32((static_cast<std::uint32_t>(objeto) + 68u), c.r[a0].w[0]);
                li(c, a0, g.read32((c.r[v1].w[0])));
                g.cycles(8);
            }
            g.cycles(2);
            if (c.r[a0].d[0] == 0ull) {
                break;
            }
            metodo = g.read32((c.r[a0].w[0] + 4u));
            metodo = g.read32((metodo + 12u));
            g.cycles(4);
            c.r[a1].d[0] = arg1;
            co_await g.invoke(metodo, 0x00316EB8u);
            g.cycles(2);
            li(c, v1, g.read32((static_cast<std::uint32_t>(objeto) + 68u)));
            co_await g.loop(0x00316E78u);
        }
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// destruct_00324B20: a0 = objeto, a1 = indicador (half con signo). Si el objeto no es nulo: escribe en objeto+52, llama a
// FUN_00325860, vuelve a escribir en objeto+52 y llama a FUN_0031E2A0 (a0 = objeto+208, a1 = -1), FUN_00328010
// (a0 = objeto+160, a1 = -1), FUN_00327EE0 (a0 = objeto+112 y luego objeto+64, a1 = -1) y FUN_00325760 (a1 = 0).
// Si el half del indicador es positivo llama a operator_delete_00100400. Retorna el objeto.
Task destruct_00324B20(Guest &g) {
    Cpu &c = *g.c;
    std::uint64_t objeto = c.r[a0].d[0];
    g.cycles(7);
    const std::uint64_t indicador = c.r[a1].d[0];
    if (objeto != 0ull) {
        li(c, v0, 0x004D0000u - 14480u);
        g.cycles(4);
        g.write32(static_cast<std::uint32_t>(objeto) + 52u, c.r[v0].w[0]);
        co_await g.invoke(0x00325860u, 0x00324B4Cu);
        g.cycles(2);
        li(c, a0, static_cast<std::uint32_t>(objeto) + 208u);
        li(c, v0, 0x004D0000u - 14464u);
        li(c, a1, 0u - 1u);
        g.cycles(6);
        g.write32(static_cast<std::uint32_t>(objeto) + 52u, c.r[v0].w[0]);
        co_await g.invoke(0x0031E2A0u, 0x00324B6Cu);
        li(c, a0, static_cast<std::uint32_t>(objeto) + 160u);
        g.cycles(3);
        li(c, a1, 0u - 1u); co_await g.invoke(0x00328010u, 0x00324B78u);
        li(c, a0, static_cast<std::uint32_t>(objeto) + 112u);
        g.cycles(3);
        li(c, a1, 0u - 1u); co_await g.invoke(0x00327EE0u, 0x00324B84u);
        li(c, a0, static_cast<std::uint32_t>(objeto) + 64u);
        g.cycles(3);
        li(c, a1, 0u - 1u); co_await g.invoke(0x00327EE0u, 0x00324B90u);
        c.r[a0].d[0] = objeto;
        g.cycles(3);
        c.r[a1].d[0] = 0ull; co_await g.invoke(0x00325760u, 0x00324B9Cu);
        c.r[v0].d[0] = indicador << 48;
        g.cycles(1);
        c.r[v0].d[0] = static_cast<std::uint64_t>(c.r[v0].sd[0] >> 48);
        g.cycles(3);
        const bool no_positivo = c.r[v0].sd[0] <= 0;
        c.r[v0].d[0] = objeto;
        if (no_positivo) {
            g.cycles(5);
            co_return c.r[v0].d[0];
        }
        g.cycles(2);
        c.r[a0].d[0] = objeto; co_await g.invoke(0x00100400u, 0x00324BB4u);
    }
    c.r[v0].d[0] = objeto;
    g.cycles(1);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// construct_0032A000: a0 = objeto, a1 = argumento. Llama a FUN_0032CED0, escribe en objeto+0 y objeto+64, llama a
// FUN_00319AB0 (a0 = objeto, a1 = 0, a2 = (argumento & 65535) * 2, a3 = 2, t0 = 1), escribe dobles palabras en
// objeto+56 (4) y objeto+48 (0x1002400000008000) y llama por la tabla de la palabra en objeto+0 (offset 32, a0 =
// objeto) y de nuevo (offset 28, a0 = objeto, a1 = argumento). Retorna el objeto.
Task construct_0032A000(Guest &g) {
    Cpu &c = *g.c;
    std::uint64_t objeto = c.r[a0].d[0];
    g.cycles(7);
    const std::uint64_t argumento = c.r[a1].d[0];
    co_await g.invoke(0x0032CED0u, 0x0032A01Cu);
    li(c, v0, 0x004D0000u - 13632u);
    li(c, v1, 0x004D0000u - 13592u);
    g.write32(static_cast<std::uint32_t>(objeto), c.r[v0].w[0]);
    c.r[a0].d[0] = objeto;
    c.r[v0].d[0] = argumento & 65535ull;
    g.write32(static_cast<std::uint32_t>(objeto) + 64u, c.r[v1].w[0]);
    li(c, a2, c.r[v0].w[0] << 1);
    c.r[a1].d[0] = 0ull;
    li(c, a3, 2u);
    g.cycles(13);
    li(c, t0, 1u); co_await g.invoke(0x00319AB0u, 0x0032A050u);
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x10020000u);
    c.r[a1].d[0] = 0ull | 32768ull;
    c.r[v1].d[0] = c.r[v0].d[0] | 16384ull;
    li(c, v0, 4u);
    st64(static_cast<std::uint32_t>(objeto) + 56u, c.r[v0].d[0]);
    c.r[v0].d[0] = c.r[v1].d[0] << 32;
    c.r[v0].d[0] = c.r[a1].d[0] | c.r[v0].d[0];
    st64(static_cast<std::uint32_t>(objeto) + 48u, c.r[v0].d[0]);
    std::uint32_t metodo = g.read32(static_cast<std::uint32_t>(objeto));
    metodo = g.read32(metodo + 32u);
    g.cycles(12);
    c.r[a0].d[0] = objeto; co_await g.invoke(metodo, 0x0032A080u);
    metodo = g.read32(static_cast<std::uint32_t>(objeto));
    c.r[a1].d[0] = argumento;
    metodo = g.read32(metodo + 28u);
    g.cycles(5);
    c.r[a0].d[0] = objeto; co_await g.invoke(metodo, 0x0032A094u);
    c.r[v0].d[0] = objeto;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_0013D0F0: a0 = objeto, a1 = desplazamiento. Si la palabra en objeto+4 no es 0 le suma el desplazamiento; si la
// palabra en objeto+8 no es 0 tambien. Si la palabra en objeto+8 sigue sin ser 0 y el half en objeto+2 es > 0, llama
// FUN_0013D1A0 una vez por cada indice 0..half-1 con a0 = palabra en objeto+8 + 48*indice y a1 = desplazamiento.
// Retorna el v0 actual.
Task FUN_0013D0F0(Guest &g) {
    Cpu &c = *g.c;
    std::uint64_t hay_cuenta = c.r[at].d[0];
    std::uint64_t indice = c.r[s0].d[0];
    std::uint64_t desplaz = c.r[s1].d[0];
    std::uint64_t objeto = c.r[s2].d[0];
    std::uint64_t byte_off = c.r[s3].d[0];
    objeto = c.r[a0].d[0];
    li(c, v1, g.read32((c.r[a0].w[0] + 4u)));
    g.cycles(10);
    const bool palabra_4 = c.r[v1].d[0] != 0ull;
    desplaz = c.r[a1].d[0];
    if (palabra_4) {
        li(c, v1, static_cast<std::uint32_t>(desplaz) + c.r[v1].w[0]);
        g.cycles(3);
        g.write32((static_cast<std::uint32_t>(objeto) + 4u), c.r[v1].w[0]);
        co_await g.loop(0x0013D118u);
    }
    li(c, v1, g.read32((static_cast<std::uint32_t>(objeto) + 8u)));
    g.cycles(3);
    if (c.r[v1].d[0] != 0ull) {
        li(c, v1, static_cast<std::uint32_t>(desplaz) + c.r[v1].w[0]);
        g.cycles(3);
        g.write32((static_cast<std::uint32_t>(objeto) + 8u), c.r[v1].w[0]);
        co_await g.loop(0x0013D124u);
    }
    li(c, v1, g.read32((static_cast<std::uint32_t>(objeto) + 8u)));
    g.cycles(3);
    if (c.r[v1].d[0] != 0ull) {
        c.r[v1].d[0] = g.read16((static_cast<std::uint32_t>(objeto) + 2u));
        hay_cuenta = 0ull < c.r[v1].d[0] ? 1ull : 0ull;
        g.cycles(4);
        indice = 0ull;
        if (hay_cuenta != 0ull) {
            byte_off = 0ull;
            g.cycles(1);
            bool seguir;
            do {
                li(c, v0, g.read32((static_cast<std::uint32_t>(objeto) + 8u)));
                c.r[a1].d[0] = desplaz;
                g.cycles(4);
                li(c, a0, c.r[v0].w[0] + static_cast<std::uint32_t>(byte_off));
                co_await g.invoke(0x0013D1A0u, 0x0013D154u);
                c.r[v1].d[0] = g.read16((static_cast<std::uint32_t>(objeto) + 2u));
                indice = word(static_cast<std::uint32_t>(indice) + 1u);
                c.r[v1].d[0] = indice < c.r[v1].d[0] ? 1ull : 0ull;
                g.cycles(5);
                seguir = c.r[v1].d[0] != 0ull;
                byte_off = word(static_cast<std::uint32_t>(byte_off) + 48u);
                if (seguir) {
                    co_await g.loop(0x0013D144u);
                }
            } while (seguir);
        }
    }
    g.cycles(2);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_00317640: a0 = objeto. Lee la palabra en gp-28696; si no es 0 retorna. Si es 0 llama a operator_new_00100590
// (a0 = 112) y, si devuelve algo, llama a FUN_00317040 (a1 = palabra en gp-28672, a2 = 4096) y escribe en +4 la
// constante 0x004D0000-16656. Guarda el puntero en gp-28696, llama por la tabla de la palabra en +4 (offset 16) y a
// FUN_00317330 (a1 = sp+48; escribe 0, 0, palabra en objeto y palabra en objeto+4 en sp+48, +52, +56 y +60). Escribe
// el byte 0 en (palabra en (palabra en gp-28696)+44)+324 y en (palabra en gp-28696)+36.
Task FUN_00317640(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t metodo = c.r[t9].w[0];
    std::uint64_t nuevo = c.r[s0].d[0];
    std::uint64_t objeto = c.r[s1].d[0];
    li(c, v1, g.read32((c.r[gp].w[0] - 28696u)));
    g.cycles(7);
    const bool palabra_nula = c.r[v1].d[0] == 0ull;
    objeto = c.r[a0].d[0];
    if (!palabra_nula) {
        g.cycles(2);
        g.cycles(4);
        co_return c.r[v0].d[0];
    }
    g.cycles(2);
    li(c, a0, 112u);
    co_await g.invoke(0x00100590u, 0x0031766Cu);
    g.cycles(2);
    const bool reserva_nula = c.r[v0].d[0] == 0ull;
    nuevo = c.r[v0].d[0];
    if (!reserva_nula) {
        li(c, a1, g.read32((c.r[gp].w[0] - 28672u)));
        c.r[a0].d[0] = nuevo;
        g.cycles(4);
        li(c, a2, 4096u);
        co_await g.invoke(0x00317040u, 0x00317684u);
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x004D0000u);
        li(c, v0, c.r[v0].w[0] - 16656u);
        g.write32((static_cast<std::uint32_t>(nuevo) + 4u), c.r[v0].w[0]);
        g.cycles(3);
    }
    g.write32((c.r[gp].w[0] - 28696u), static_cast<std::uint32_t>(nuevo));
    metodo = g.read32((static_cast<std::uint32_t>(nuevo) + 4u));
    metodo = g.read32((metodo + 16u));
    g.cycles(5);
    c.r[a0].d[0] = nuevo;
    co_await g.invoke(metodo, 0x003176A4u);
    li(c, v1, g.read32((static_cast<std::uint32_t>(objeto) + 4u)));
    li(c, a1, c.r[sp].w[0] + 48u);
    li(c, v0, g.read32((static_cast<std::uint32_t>(objeto))));
    li(c, a0, g.read32((c.r[gp].w[0] - 28696u)));
    g.write32((c.r[sp].w[0] + 48u), 0u);
    g.write32((c.r[sp].w[0] + 52u), 0u);
    g.write32((c.r[sp].w[0] + 60u), c.r[v1].w[0]);
    g.cycles(9);
    g.write32((c.r[sp].w[0] + 56u), c.r[v0].w[0]);
    co_await g.invoke(0x00317330u, 0x003176C8u);
    li(c, v1, g.read32((c.r[gp].w[0] - 28696u)));
    li(c, v1, g.read32((c.r[v1].w[0] + 44u)));
    g.write8((c.r[v1].w[0] + 324u), static_cast<std::uint8_t>(0u));
    li(c, v1, g.read32((c.r[gp].w[0] - 28696u)));
    g.cycles(6);
    g.write8((c.r[v1].w[0] + 36u), static_cast<std::uint8_t>(0u));
    co_await g.loop(0x0031765Cu);
    g.cycles(2);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// construct_003263E0: a0 = objeto. Llama a FUN_003264E0, escribe 0x004D0000-14400 en objeto+20 y llama a FUN_00328460 (a0 =
// objeto+32), FUN_003276D0 (a0 = objeto+112), escribe 0 en objeto+240, +244, +248 y +252 y llama a FUN_00328270 (a0 =
// objeto+32, a1 = 1, a2 = 0, a3 = 0), FUN_00328230 (a1 = 0, a2 = 0), FUN_003281F0 (a1 = 0, a2 = 1), FUN_003281C0 (a1 =
// 1, a2 = 1) y FUN_00328160 (a1 = 0, a2 = 0, a3 = 0, t0 = 0). Retorna el objeto.
Task construct_003263E0(Guest &g) {
    Cpu &c = *g.c;
    std::uint64_t objeto = c.r[s0].d[0];
    g.cycles(5);
    objeto = c.r[a0].d[0];
    co_await g.invoke(0x003264E0u, 0x003263F4u);
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x004D0000u);
    li(c, a0, static_cast<std::uint32_t>(objeto) + 32u);
    li(c, v0, c.r[v0].w[0] - 14400u);
    g.cycles(5);
    g.write32((static_cast<std::uint32_t>(objeto) + 20u), c.r[v0].w[0]);
    co_await g.invoke(0x00328460u, 0x00326408u);
    g.cycles(2);
    li(c, a0, static_cast<std::uint32_t>(objeto) + 112u);
    co_await g.invoke(0x003276D0u, 0x00326410u);
    li(c, a0, static_cast<std::uint32_t>(objeto) + 32u);
    li(c, a1, 1u);
    c.r[a2].d[0] = 0ull;
    c.r[a3].d[0] = 0ull;
    g.write32((static_cast<std::uint32_t>(objeto) + 240u), 0u);
    g.write32((static_cast<std::uint32_t>(objeto) + 244u), 0u);
    g.write32((static_cast<std::uint32_t>(objeto) + 248u), 0u);
    g.cycles(9);
    g.write32((static_cast<std::uint32_t>(objeto) + 252u), 0u);
    co_await g.invoke(0x00328270u, 0x00326434u);
    li(c, a0, static_cast<std::uint32_t>(objeto) + 32u);
    c.r[a1].d[0] = 0ull;
    g.cycles(4);
    c.r[a2].d[0] = 0ull;
    co_await g.invoke(0x00328230u, 0x00326444u);
    li(c, a0, static_cast<std::uint32_t>(objeto) + 32u);
    c.r[a1].d[0] = 0ull;
    g.cycles(4);
    li(c, a2, 1u);
    co_await g.invoke(0x003281F0u, 0x00326454u);
    li(c, a1, 1u);
    li(c, a0, static_cast<std::uint32_t>(objeto) + 32u);
    g.cycles(4);
    c.r[a2].d[0] = c.r[a1].d[0];
    co_await g.invoke(0x003281C0u, 0x00326464u);
    li(c, a0, static_cast<std::uint32_t>(objeto) + 32u);
    c.r[a1].d[0] = 0ull;
    c.r[a2].d[0] = 0ull;
    c.r[a3].d[0] = 0ull;
    g.cycles(6);
    c.r[t0].d[0] = 0ull;
    co_await g.invoke(0x00328160u, 0x0032647Cu);
    c.r[v0].d[0] = objeto;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_001521C0: a0 = objeto. Multiplica f12 por 0.5 (0x3F000000), llama a FUN_00152280 (a0 = objeto+64) y guarda su
// byte bajo en objeto+128. Si la palabra en objeto+64 no es nula y el float en objeto+64+4 es igual a 1.0
// (0x3F800000), recorre los indices 1 a 3: si la palabra en objeto+indice*16+64 no es nula llama a FUN_00321AA0
// (a0 = palabra en objeto+28) y luego pone a cero cuatro palabras desde esa direccion. Retorna el byte en objeto+128.
Task FUN_001521C0(Guest &g) {
    Cpu &c = *g.c;
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x3F000000u);
    c.f[0] = c.r[v0].w[0];
    c.f[12] = fp::ee::mul(c.fcr31, c.f[0], c.f[12]);
    std::uint64_t objeto = c.r[a0].d[0];
    g.cycles(11);
    li(c, a0, static_cast<std::uint32_t>(objeto) + 64u); co_await g.invoke(0x00152280u, 0x001521ECu);
    g.write8(static_cast<std::uint32_t>(objeto) + 128u, static_cast<std::uint8_t>(c.r[v0].w[0]));
    const std::uint32_t palabra_64 = g.read32(static_cast<std::uint32_t>(objeto) + 64u);
    li(c, v0, palabra_64);
    g.cycles(4);
    li(c, v1, static_cast<std::uint32_t>(objeto) + 64u);
    if (palabra_64 != 0u) {
        const std::uint32_t fp1 = g.read32(c.r[v1].w[0] + 4u);
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x3F800000u);
        c.f[0] = c.r[v0].w[0];
        fpu_compare(c, fp::key(c.f[0]) == fp::key(fp1));
        g.cycles(7);
        if ((c.fcr31 & kFpuCondition) != 0) {
            std::uint64_t indice = 1ull;
            std::uint32_t direccion = 0u;
            g.cycles(1);
            bool otra;
            do {
                c.r[v0].d[0] = indice & 65535ull;
                li(c, v0, c.r[v0].w[0] << 4);
                li(c, v0, c.r[v0].w[0] + static_cast<std::uint32_t>(objeto));
                const std::uint32_t palabra = g.read32(c.r[v0].w[0] + 64u);
                li(c, a1, palabra);
                g.cycles(6);
                direccion = c.r[v0].w[0] + 64u;
                if (palabra != 0u) {
                    g.cycles(2);
                    li(c, a0, g.read32(static_cast<std::uint32_t>(objeto) + 28u));
                    co_await g.invoke(0x00321AA0u, 0x0015223Cu);
                    g.cycles(1);
                }
                g.write32(direccion, 0u);
                li(c, v0, static_cast<std::uint32_t>(indice) + 1u);
                g.write32(direccion + 4u, 0u);
                indice = c.r[v0].d[0] & 65535ull;
                g.write32(direccion + 8u, 0u);
                c.r[v0].d[0] = static_cast<std::int64_t>(indice) < 4ll ? 1ull : 0ull;
                g.cycles(8);
                otra = c.r[v0].d[0] != 0ull;
                g.write32(direccion + 12u, 0u);
                if (otra) { co_await g.loop(0x0015221Cu); }
            } while (otra);
        }
    }
    c.r[v0].d[0] = g.read8(static_cast<std::uint32_t>(objeto) + 128u);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_0015A310: a0 = objeto. Llama a FUN_0013EE30 (a0 = palabra en (palabra en objeto)+256), escribe 4 en los 16 bits
// de objeto+72, copia la palabra en gp-32560 a +172 y +176 de la palabra en objeto+8, escribe en +180 y +184 las
// restas con las palabras en a2+56 y a2+60 convertidas. Guarda 0x3F660000|26214 en sp+44 y 0x3F800000 en sp+32, +36
// y +40, y llama por la tabla de la palabra en objeto+80 (offset 28, a1 = sp+32). Escribe 1 en el byte
// (palabra en objeto+8)+364 y 1 en (palabra en (palabra en objeto)+256)+4.
Task FUN_0015A310(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t metodo = c.r[t9].w[0];
    std::uint32_t palabra_a2 = c.f[1];
    std::uint32_t convertido_56 = c.f[2];
    std::uint32_t palabra_gp = c.f[3];
    std::uint64_t objeto = c.r[s0].d[0];
    li(c, v0, g.read32((c.r[a0].w[0])));
    objeto = c.r[a0].d[0];
    g.cycles(7);
    li(c, a0, g.read32((c.r[v0].w[0] + 256u)));
    co_await g.invoke(0x0013EE30u, 0x0015A32Cu);
    li(c, v0, 4u);
    c.r[v1].sd[0] = static_cast<std::int32_t>(0x3F800000u);
    g.write16((static_cast<std::uint32_t>(objeto) + 72u), static_cast<std::uint16_t>(c.r[v0].w[0]));
    c.r[a0].d[0] = objeto;
    li(c, a2, g.read32((c.r[gp].w[0] - 28672u)));
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x3F660000u);
    li(c, a3, g.read32((static_cast<std::uint32_t>(objeto) + 8u)));
    palabra_gp = g.read32((c.r[gp].w[0] - 32560u));
    c.r[v0].d[0] = c.r[v0].d[0] | 26214ull;
    palabra_a2 = g.read32((c.r[a2].w[0] + 56u));
    c.f[0] = g.read32((c.r[a2].w[0] + 60u));
    convertido_56 = fp::cvt_s_w(palabra_a2);
    palabra_a2 = fp::cvt_s_w(c.f[0]);
    g.write32((c.r[a3].w[0] + 172u), palabra_gp);
    c.f[0] = g.read32((c.r[gp].w[0] - 32560u));
    g.write32((c.r[a3].w[0] + 176u), c.f[0]);
    c.f[0] = g.read32((c.r[gp].w[0] - 32560u));
    c.f[0] = fp::ee::sub(c.fcr31, convertido_56, c.f[0]);
    g.write32((c.r[a3].w[0] + 180u), c.f[0]);
    c.f[0] = g.read32((c.r[gp].w[0] - 32560u));
    c.f[0] = fp::ee::sub(c.fcr31, palabra_a2, c.f[0]);
    g.write32((c.r[a3].w[0] + 184u), c.f[0]);
    g.write32((c.r[sp].w[0] + 44u), c.r[v0].w[0]);
    g.write32((c.r[sp].w[0] + 32u), c.r[v1].w[0]);
    g.write32((c.r[sp].w[0] + 36u), c.r[v1].w[0]);
    g.write32((c.r[sp].w[0] + 40u), c.r[v1].w[0]);
    metodo = g.read32((static_cast<std::uint32_t>(objeto) + 80u));
    metodo = g.read32((metodo + 28u));
    g.cycles(30);
    li(c, a1, c.r[sp].w[0] + 32u);
    co_await g.invoke(metodo, 0x0015A3A4u);
    li(c, v1, g.read32((static_cast<std::uint32_t>(objeto) + 8u)));
    li(c, a0, 1u);
    g.write8((c.r[v1].w[0] + 364u), static_cast<std::uint8_t>(c.r[a0].w[0]));
    li(c, v1, g.read32((static_cast<std::uint32_t>(objeto))));
    li(c, v1, g.read32((c.r[v1].w[0] + 256u)));
    g.write32((c.r[v1].w[0] + 4u), c.r[a0].w[0]);
    g.cycles(10);
    co_return c.r[v0].d[0];
}

// FUN_00321840: a0 = objeto, a1 = argumento1, a2 = argumento2, a3 = argumento3. Llama a FUN_00320560, luego a
// FUN_0031EC90 (a0 = objeto+32, a1 = 127 - (argumento2 & 65535), a2 = argumento3). Escribe en objeto+0, +84, +88, +92
// y +100 y llama a FUN_00321E50 (a0 = word(objeto+92)+12, a1 = 1, a2 = 0). Escribe 0 en word(objeto+92)+4,
// argumento2 & 65535 en objeto+12, argumento1 en objeto+128 y 16 en objeto+132. Retorna el objeto.
Task FUN_00321840(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t argumento3 = c.r[a3].d[0];
    std::uint64_t objeto = c.r[a0].d[0];
    const std::uint64_t argumento1 = c.r[a1].d[0];
    g.cycles(11);
    const std::uint64_t argumento2 = c.r[a2].d[0];
    co_await g.invoke(0x00320560u, 0x0032186Cu);
    li(c, v1, 127u);
    c.r[v0].d[0] = argumento2 & 65535ull;
    c.r[a2].d[0] = argumento3;
    li(c, a0, static_cast<std::uint32_t>(objeto) + 32u);
    g.cycles(6);
    li(c, a1, c.r[v1].w[0] - c.r[v0].w[0]); co_await g.invoke(0x0031EC90u, 0x00321884u);
    li(c, v0, 0x004D0000u - 14800u);
    const std::uint64_t base92 = word(static_cast<std::uint32_t>(objeto) + 92u);
    g.write32(static_cast<std::uint32_t>(objeto), c.r[v0].w[0]);
    li(c, a0, static_cast<std::uint32_t>(base92) + 12u);
    li(c, v1, 0x004D0000u - 14784u);
    li(c, v0, 0x004D0000u - 14768u);
    g.write32(static_cast<std::uint32_t>(objeto) + 84u, c.r[v1].w[0]);
    g.write32(static_cast<std::uint32_t>(objeto) + 88u, c.r[v0].w[0]);
    li(c, a1, 1u);
    g.write32(static_cast<std::uint32_t>(objeto) + 92u, c.r[a0].w[0]);
    c.r[a2].d[0] = 0ull;
    g.cycles(16);
    g.write32(static_cast<std::uint32_t>(objeto) + 100u, c.r[a0].w[0]);
    co_await g.invoke(0x00321E50u, 0x003218C4u);
    c.r[v0].d[0] = argumento2 & 65535ull;
    g.write32(static_cast<std::uint32_t>(base92) + 4u, 0u);
    g.write32(static_cast<std::uint32_t>(objeto) + 12u, c.r[v0].w[0]);
    li(c, v0, 16u);
    g.write32(static_cast<std::uint32_t>(objeto) + 128u, static_cast<std::uint32_t>(argumento1));
    g.write32(static_cast<std::uint32_t>(objeto) + 132u, c.r[v0].w[0]);
    c.r[v0].d[0] = objeto;
    g.cycles(14);
    co_return c.r[v0].d[0];
}

// destruct_0014C740: a0 = objeto, a1 = indicador (half con signo). Si el objeto no es nulo: escribe en objeto+8 y por la
// palabra en objeto+12 (offsets 16 y 20), llama por la tabla de la palabra en objeto+8 (offset 24), FUN_00327B30
// (a0 = objeto+48, a1 = -1) y FUN_00323F50 (a1 = 0). Si el indicador es distinto de 0 y objeto+160 no es nulo,
// escribe en objeto+176 y llama por la tabla de la palabra en objeto+160+16 (offset 12). Si el half del indicador es
// positivo llama a operator_delete_00100400. Retorna el objeto.
Task destruct_0014C740(Guest &g) {
    Cpu &c = *g.c;
    std::uint64_t objeto = c.r[a0].d[0];
    g.cycles(7);
    const std::uint64_t indicador = c.r[a1].d[0];
    if (objeto != 0ull) {
        li(c, v0, 0x004C0000u - 24112u);
        li(c, a1, 0x004C0000u - 24064u);
        g.write32(static_cast<std::uint32_t>(objeto) + 8u, c.r[v0].w[0]);
        li(c, v1, g.read32(static_cast<std::uint32_t>(objeto) + 12u));
        li(c, v0, static_cast<std::uint32_t>(objeto) + 160u);
        g.write32(c.r[v1].w[0] + 16u, c.r[a1].w[0]);
        li(c, v1, g.read32(static_cast<std::uint32_t>(objeto) + 12u));
        li(c, v0, c.r[v0].w[0] - c.r[v1].w[0]);
        g.write32(c.r[v1].w[0] + 20u, c.r[v0].w[0]);
        std::uint32_t metodo = g.read32(c.r[a0].w[0] + 8u);
        metodo = g.read32(metodo + 24u);
        g.cycles(15);
        co_await g.invoke(metodo, 0x0014C798u);
        li(c, a0, static_cast<std::uint32_t>(objeto) + 48u);
        g.cycles(3);
        li(c, a1, 0u - 1u); co_await g.invoke(0x00327B30u, 0x0014C7A4u);
        c.r[a0].d[0] = objeto;
        g.cycles(3);
        c.r[a1].d[0] = 0ull; co_await g.invoke(0x00323F50u, 0x0014C7B0u);
        g.cycles(2);
        if (indicador != 0ull) {
            const std::uint32_t sub160 = static_cast<std::uint32_t>(objeto) + 160u;
            li(c, a0, sub160);
            g.cycles(3);
            if (sub160 != 0u) {
                li(c, v0, 0x004C0000u - 26128u);
                g.write32(static_cast<std::uint32_t>(objeto) + 176u, c.r[v0].w[0]);
                metodo = g.read32(c.r[a0].w[0] + 16u);
                metodo = g.read32(metodo + 12u);
                g.cycles(7);
                co_await g.invoke(metodo, 0x0014C7E0u);
            }
        }
        const std::int64_t indicador16 = static_cast<std::int16_t>(indicador);
        c.r[v0].d[0] = static_cast<std::uint64_t>(indicador16);
        g.cycles(4);
        if (indicador16 > 0) {
            g.cycles(2);
            c.r[a0].d[0] = objeto; co_await g.invoke(0x00100400u, 0x0014C7F8u);
        }
    }
    c.r[v0].d[0] = objeto;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_0014CB60: a0 = objeto, a1 = argumento. Lee el byte en objeto+56; si es 0 salta a la rama final (v1 = 0). Si no
// lo es, lee el byte en objeto+57; si es 0, lee la palabra en objeto+28 y, si no es -1, la compara con la palabra en
// [objeto+32]+8 (si son iguales tambien va a la rama final). En caso contrario v1 = 1. Con v1 = 0 retorna el v0
// actual. Con v1 != 0 llama por la tabla de las palabras en objeto+8 y objeto+12 (offset 16 de la tabla de la palabra
// en +8 del objeto leido, a1 = argumento) si no son 0, llama FUN_003284E0 (a0 = 0x00510000 + 5944) con a1 = argumento,
// copia la palabra en objeto+28 a [objeto+32]+8, escribe el byte 0 en objeto+57 y retorna el v0 actual.
Task FUN_0014CB60(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t metodo = c.r[t9].w[0];
    std::uint64_t arg1 = c.r[s0].d[0];
    std::uint64_t objeto = c.r[s1].d[0];
    objeto = c.r[a0].d[0];
    c.r[v1].d[0] = g.read8((c.r[a0].w[0] + 56u));
    g.cycles(8);
    bool rama_final = c.r[v1].d[0] == 0ull;
    arg1 = c.r[a1].d[0];
    if (!rama_final) {
        c.r[v1].d[0] = g.read8((static_cast<std::uint32_t>(objeto) + 57u));
        g.cycles(3);
        if (c.r[v1].d[0] == 0ull) {
            li(c, a0, g.read32((static_cast<std::uint32_t>(objeto) + 28u)));
            li(c, v1, 0u - 1u);
            g.cycles(4);
            if (c.r[a0].d[0] != c.r[v1].d[0]) {
                li(c, v1, g.read32((static_cast<std::uint32_t>(objeto) + 32u)));
                li(c, v1, g.read32((c.r[v1].w[0] + 8u)));
                g.cycles(4);
                rama_final = c.r[a0].d[0] == c.r[v1].d[0];
            }
        }
    }
    if (rama_final) {
        g.cycles(2);
        c.r[v1].d[0] = 0ull;
        co_await g.loop(0x0014CBB0u);
    } else {
        c.r[v1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
        g.cycles(1);
    }
    g.cycles(2);
    if (c.r[v1].d[0] == 0ull) {
        g.cycles(1);
        g.cycles(4);
        co_return c.r[v0].d[0];
    }
    li(c, a0, g.read32((static_cast<std::uint32_t>(objeto) + 8u)));
    g.cycles(3);
    if (c.r[a0].d[0] != 0ull) {
        metodo = g.read32((c.r[a0].w[0] + 8u));
        metodo = g.read32((metodo + 16u));
        g.cycles(4);
        c.r[a1].d[0] = arg1;
        co_await g.invoke(metodo, 0x0014CBD4u);
    }
    li(c, a0, g.read32((static_cast<std::uint32_t>(objeto) + 12u)));
    g.cycles(3);
    if (c.r[a0].d[0] != 0ull) {
        metodo = g.read32((c.r[a0].w[0] + 8u));
        metodo = g.read32((metodo + 16u));
        g.cycles(4);
        c.r[a1].d[0] = arg1;
        co_await g.invoke(metodo, 0x0014CBF0u);
    }
    c.r[a0].sd[0] = static_cast<std::int32_t>(0x00510000u);
    c.r[a1].d[0] = arg1;
    g.cycles(4);
    li(c, a0, c.r[a0].w[0] + 5944u);
    co_await g.invoke(0x003284E0u, 0x0014CC00u);
    li(c, a0, g.read32((static_cast<std::uint32_t>(objeto) + 28u)));
    li(c, v1, g.read32((static_cast<std::uint32_t>(objeto) + 32u)));
    g.write32((c.r[v1].w[0] + 8u), c.r[a0].w[0]);
    g.write8((static_cast<std::uint32_t>(objeto) + 57u), static_cast<std::uint8_t>(0u));
    g.cycles(6);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_00159E10: a0 = objeto. Reserva 256 bytes con operator_new_array_00100480 y los pone a cero con
// libc_memset_00124DC0 (palabra en objeto+0). Luego pide con operator_new_00100590 bloques de 16, 96, 12 y 144 bytes;
// si el bloque no es nulo lo inicializa con FUN_0014D940, FUN_00327D50, FUN_00328560 o FUN_003139C0 (por orden) y
// lo guarda siempre en objeto+4, +8, +12 y +16; tras guardar el primero llama siempre a FUN_0014D600 (a0 = palabra en
// objeto+4, a1 = a2 = 8). Escribe 0 en el half en objeto+20.
Task FUN_00159E10(Guest &g) {
    Cpu &c = *g.c;
    std::uint64_t objeto = c.r[a0].d[0];
    g.cycles(7);
    li(c, a0, 256u); co_await g.invoke(0x00100480u, 0x00159E2Cu);
    g.write32(static_cast<std::uint32_t>(objeto), c.r[v0].w[0]);
    c.r[a1].d[0] = 0ull;
    li(c, a0, g.read32(static_cast<std::uint32_t>(objeto)));
    g.cycles(5);
    li(c, a2, 256u); co_await g.invoke(0x00124DC0u, 0x00159E40u);
    g.cycles(2);
    li(c, a0, 16u); co_await g.invoke(0x00100590u, 0x00159E48u);
    g.cycles(2);
    std::uint64_t bloque = c.r[v0].d[0];
    if (bloque != 0ull) {
        g.cycles(2);
        c.r[a0].d[0] = bloque; co_await g.invoke(0x0014D940u, 0x00159E58u);
    }
    g.write32(static_cast<std::uint32_t>(objeto) + 4u, static_cast<std::uint32_t>(bloque));
    li(c, a1, 8u);
    li(c, a0, g.read32(static_cast<std::uint32_t>(objeto) + 4u));
    g.cycles(5);
    c.r[a2].d[0] = c.r[a1].d[0]; co_await g.invoke(0x0014D600u, 0x00159E6Cu);
    g.cycles(2);
    li(c, a0, 96u); co_await g.invoke(0x00100590u, 0x00159E74u);
    g.cycles(2);
    bloque = c.r[v0].d[0];
    if (bloque != 0ull) {
        g.cycles(2);
        c.r[a0].d[0] = bloque; co_await g.invoke(0x00327D50u, 0x00159E84u);
    }
    li(c, a0, 12u);
    g.cycles(3);
    g.write32(static_cast<std::uint32_t>(objeto) + 8u, static_cast<std::uint32_t>(bloque));
    co_await g.invoke(0x00100590u, 0x00159E90u);
    g.cycles(2);
    bloque = c.r[v0].d[0];
    if (bloque != 0ull) {
        g.cycles(2);
        c.r[a0].d[0] = bloque; co_await g.invoke(0x00328560u, 0x00159EA0u);
    }
    li(c, a0, 144u);
    g.cycles(3);
    g.write32(static_cast<std::uint32_t>(objeto) + 12u, static_cast<std::uint32_t>(bloque));
    co_await g.invoke(0x00100590u, 0x00159EACu);
    g.cycles(2);
    bloque = c.r[v0].d[0];
    if (bloque != 0ull) {
        g.cycles(2);
        c.r[a0].d[0] = bloque; co_await g.invoke(0x003139C0u, 0x00159EC8u);
        g.cycles(2);
        g.write32(static_cast<std::uint32_t>(objeto) + 16u, static_cast<std::uint32_t>(bloque));
        co_await g.loop(0x00159EB8u);
    } else {
        g.write32(static_cast<std::uint32_t>(objeto) + 16u, static_cast<std::uint32_t>(bloque));
        g.cycles(1);
    }
    g.cycles(2);
    g.write16(static_cast<std::uint32_t>(objeto) + 20u, static_cast<std::uint16_t>(0u));
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// lote l145.

// FUN_001534D0: a0 = objeto, a1 = hijo, a2 = tercer argumento. Llama por la tabla de la palabra en a1+96 (offsets
// 12, 16, 20, 24 y 28, a0 = a1) y guarda cada resultado f0 en f23, f22, f21 y f20; luego llama FUN_001535B0 con a0
// = objeto, a1 = a2 y f12-f15 = esos cuatro valores. Retorna el v0 de la ultima llamada.
Task FUN_001534D0(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t metodo = c.r[t9].w[0];
    std::uint64_t param_a2 = c.r[s0].d[0];
    std::uint64_t param_a1 = c.r[s1].d[0];
    std::uint64_t objeto = c.r[s2].d[0];
    std::uint32_t fp20 = c.f[20];
    std::uint32_t fp21 = c.f[21];
    std::uint32_t fp22 = c.f[22];
    std::uint32_t fp23 = c.f[23];
    objeto = c.r[a0].d[0];
    param_a1 = c.r[a1].d[0];
    param_a2 = c.r[a2].d[0];
    metodo = g.read32((c.r[a1].w[0] + 96u));
    metodo = g.read32((metodo + 12u));
    g.cycles(16);
    { const std::uint32_t t = metodo; c.r[a0].d[0] = param_a1; co_await g.invoke(t, 0x00153510u); }
    metodo = g.read32((static_cast<std::uint32_t>(param_a1) + 96u));
    fp23 = c.f[0];
    metodo = g.read32((metodo + 16u));
    g.cycles(5);
    { const std::uint32_t t = metodo; c.r[a0].d[0] = param_a1; co_await g.invoke(t, 0x00153524u); }
    metodo = g.read32((static_cast<std::uint32_t>(param_a1) + 96u));
    fp22 = c.f[0];
    metodo = g.read32((metodo + 20u));
    g.cycles(5);
    { const std::uint32_t t = metodo; c.r[a0].d[0] = param_a1; co_await g.invoke(t, 0x00153538u); }
    metodo = g.read32((static_cast<std::uint32_t>(param_a1) + 96u));
    fp21 = c.f[0];
    metodo = g.read32((metodo + 24u));
    g.cycles(5);
    { const std::uint32_t t = metodo; c.r[a0].d[0] = param_a1; co_await g.invoke(t, 0x0015354Cu); }
    metodo = g.read32((static_cast<std::uint32_t>(param_a1) + 96u));
    fp20 = c.f[0];
    metodo = g.read32((metodo + 28u));
    g.cycles(5);
    { const std::uint32_t t = metodo; c.r[a0].d[0] = param_a1; co_await g.invoke(t, 0x00153560u); }
    c.r[a0].d[0] = objeto;
    c.r[a1].d[0] = param_a2;
    c.f[12] = fp23;
    c.f[13] = fp22;
    c.f[14] = fp21;
    c.f[15] = fp20;
    g.cycles(8);
    { c.f[16] = c.f[0]; co_await g.invoke(0x001535B0u, 0x00153580u); }
    g.cycles(10);
    { co_return c.r[v0].d[0]; }
}

// FUN_00319B70: a0 = objeto, a1 = valor. Si (a1 & 0xFFFF) es distinto de cero escribe el half en objeto+28, mezcla
// los 15 bits bajos en la palabra de 64 bits en objeto+48 y, si la palabra en objeto+24 es cero y el bit 16 de la
// palabra en objeto+4 esta apagado, reserva con operator_new_array_00100480 y construye con
// construct_new_array_001022A0. Retorna 1 (o 0 si el valor es cero).
Task FUN_00319B70(Guest &g) {
    Cpu &c = *g.c;
    std::uint64_t objeto = c.r[s0].d[0];
    std::uint64_t campo_38 = c.r[s1].d[0];
    bool omitir_cierre = false;
    c.r[a2].d[0] = c.r[a1].d[0] & 65535ull;
    g.cycles(7);
    { const bool t = c.r[a2].sd[0] <= 0; objeto = c.r[a0].d[0];
        if (!t) {
            g.write16((static_cast<std::uint32_t>(objeto) + 28u), static_cast<std::uint16_t>(c.r[a1].w[0]));
            li(c, v1, 0u - 32768u);
            c.r[a1].d[0] = ld64((static_cast<std::uint32_t>(objeto) + 48u));
            c.r[a0].d[0] = c.r[a2].d[0] & 32767ull;
            li(c, v0, g.read32((static_cast<std::uint32_t>(objeto) + 24u)));
            c.r[v1].d[0] = c.r[a1].d[0] & c.r[v1].d[0];
            c.r[v1].d[0] = c.r[v1].d[0] | c.r[a0].d[0];
            g.cycles(9);
            { const bool t = c.r[v0].d[0] != 0ull; st64((static_cast<std::uint32_t>(objeto) + 48u), c.r[v1].d[0]);
                if (!t) {
                    li(c, v0, g.read32((static_cast<std::uint32_t>(objeto) + 4u)));
                    c.r[v0].d[0] = c.r[v0].d[0] & 16ull;
                    g.cycles(4);
                    const bool tiene_bit_16 = c.r[v0].d[0] != 0ull;
                    li(c, v0, 1u);
                    omitir_cierre = tiene_bit_16;
                    if (!tiene_bit_16) {
                    g.cycles(2);
                    { const bool t = c.r[a2].sd[0] <= 0; li(c, v0, 1u);
                        if (!t) {
                            li(c, v1, c.r[a2].w[0] << 2);
                            g.write8((static_cast<std::uint32_t>(objeto) + 44u), static_cast<std::uint8_t>(c.r[v0].w[0]));
                            li(c, v0, c.r[v1].w[0] - 1u);
                            li(c, v0, c.r[v0].w[0] >> 4);
                            li(c, v0, c.r[v0].w[0] + 1u);
                            li(c, v0, c.r[v0].w[0] << 4);
                            li(c, v0, c.r[v0].w[0] >> 2);
                            g.write16((static_cast<std::uint32_t>(objeto) + 38u), static_cast<std::uint16_t>(c.r[v0].w[0]));
                            campo_38 = g.read16((static_cast<std::uint32_t>(objeto) + 38u));
                            li(c, v0, static_cast<std::uint32_t>(campo_38) << 3);
                            g.cycles(12);
                            { li(c, a0, c.r[v0].w[0] + 16u); co_await g.invoke(0x00100480u, 0x00319BF8u); }
                            c.r[a1].sd[0] = static_cast<std::int32_t>(0x00320000u);
                            c.r[t0].d[0] = campo_38;
                            c.r[a0].d[0] = c.r[v0].d[0];
                            li(c, a1, c.r[a1].w[0] - 26544u);
                            c.r[a2].d[0] = 0ull;
                            g.cycles(7);
                            { li(c, a3, 8u); co_await g.invoke(0x001022A0u, 0x00319C14u); }
                            li(c, v1, g.read32((static_cast<std::uint32_t>(objeto) + 4u)));
                            g.write32((static_cast<std::uint32_t>(objeto) + 24u), c.r[v0].w[0]);
                            li(c, v0, 0u - 17u);
                            c.r[v0].d[0] = c.r[v1].d[0] & c.r[v0].d[0];
                            c.r[v0].d[0] = c.r[v0].d[0] | 16ull;
                            g.write32((static_cast<std::uint32_t>(objeto) + 4u), c.r[v0].w[0]);
                            g.cycles(6);
                        }
                    }
                    }
                }
            }
            if (!omitir_cierre) {
                li(c, v0, 1u);
                g.cycles(1);
            }
            g.cycles(2);
        } else {
            c.r[v0].d[0] = 0ull;
            g.cycles(2);
        }
    }
    g.cycles(4);
    { co_return c.r[v0].d[0]; }
}

// destruct_0031E8B0: a0 = objeto, a1 = indicador. Si objeto es 0 retorna 0. Escribe en objeto+4, +112, +196, +200, +256,
// +260 y +272 los valores 0x004CC3A0, 0x004CC3B8, 0x004CC3C8, 0x004CC3D8, 0x004CC3F0, 0x004CC3FC y 0x004CC40C. Si
// objeto+272 no es 0 escribe 0x004CC440 en objeto+272 y llama FUN_0031F080 (a0 = objeto+288, a1 = -1). Llama
// destruct_003217A0
// (a0 = objeto+112, a1 = 0) y FUN_00317200 (a0 = objeto, a1 = 0). Si el valor de 16 bits con signo de a1 es mayor que 0
// llama operator_delete_00100400 con objeto. Retorna objeto.
Task destruct_0031E8B0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t objeto = c.r[a0].d[0];
    const std::uint64_t indicador = c.r[a1].d[0];
    const std::uint32_t obj = static_cast<std::uint32_t>(objeto);
    g.cycles(7);
    if (objeto != 0ull) {
        li(c, v1, 0x004D0000u - 15456u);
        li(c, v0, 0x004D0000u - 15432u);
        g.write32(obj + 4u, c.r[v1].w[0]);
        g.write32(obj + 112u, c.r[v0].w[0]);
        li(c, v1, 0x004D0000u - 15416u);
        li(c, v0, 0x004D0000u - 15400u);
        g.write32(obj + 196u, c.r[v1].w[0]);
        g.write32(obj + 200u, c.r[v0].w[0]);
        li(c, v1, 0x004D0000u - 15376u);
        li(c, v0, 0x004D0000u - 15364u);
        g.write32(obj + 256u, c.r[v1].w[0]);
        g.write32(obj + 260u, c.r[v0].w[0]);
        li(c, v1, 0x004D0000u - 15348u);
        li(c, v0, obj + 272u);
        g.cycles(23);
        const bool con_lista = c.r[v0].d[0] != 0ull;
        g.write32(obj + 272u, c.r[v1].w[0]);
        if (con_lista) {
            li(c, v0, 0x004D0000u - 15296u);
            li(c, a0, obj + 288u);
            li(c, a1, 0u - 1u);
            g.cycles(6);
            g.write32(obj + 272u, c.r[v0].w[0]);
            co_await g.invoke(0x0031F080u, 0x0031E97Cu);
            g.cycles(2);
            li(c, a0, obj + 112u);
            co_await g.loop(0x0031E92Cu);
        } else {
            li(c, a0, obj + 112u);
            g.cycles(1);
        }
        g.cycles(2);
        c.r[a1].d[0] = 0ull;
        co_await g.invoke(0x003217A0u, 0x0031E934u);
        c.r[a0].d[0] = objeto;
        g.cycles(3);
        c.r[a1].d[0] = 0ull;
        co_await g.invoke(0x00317200u, 0x0031E940u);
        c.r[v0].sd[0] = static_cast<std::int64_t>(static_cast<std::int16_t>(indicador));
        g.cycles(4);
        const bool sin_borrar = c.r[v0].sd[0] <= 0;
        c.r[v0].d[0] = objeto;
        if (sin_borrar) {
            g.cycles(2);
            g.cycles(4);
            co_return c.r[v0].d[0];
        }
        g.cycles(2);
        c.r[a0].d[0] = objeto;
        co_await g.invoke(0x00100400u, 0x0031E958u);
    }
    c.r[v0].d[0] = objeto;
    g.cycles(1);
    g.cycles(2);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_0031FFB0: a0 = objeto. Llama FUN_00321840 (a2 = 80, a3 = 4096), escribe punteros 0x004D0000 - N (N = 15216,
// 15200, 15184, 15160, 15144, 15128 y 15112) en las palabras en objeto+0, +84, +88, +144, +148, +152 y +156, escribe
// objeto+164+4 en objeto+164 y llama FUN_00321E50 cuatro veces (a0 = objeto+168, +200, +232 y +264, tamanos 8, 8, 4
// y 4, a2 = 0). Retorna el objeto.
Task FUN_0031FFB0(Guest &g) {
    Cpu &c = *g.c;
    std::uint64_t objeto = c.r[s0].d[0];
    li(c, a2, 80u);
    li(c, a3, 4096u);
    g.cycles(7);
    { objeto = c.r[a0].d[0]; co_await g.invoke(0x00321840u, 0x0031FFCCu); }
    c.r[v1].sd[0] = static_cast<std::int32_t>(0x004D0000u);
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x004D0000u);
    li(c, v1, c.r[v1].w[0] - 15216u);
    li(c, v0, c.r[v0].w[0] - 15200u);
    g.write32((static_cast<std::uint32_t>(objeto)), c.r[v1].w[0]);
    li(c, a1, 8u);
    g.write32((static_cast<std::uint32_t>(objeto) + 84u), c.r[v0].w[0]);
    c.r[v1].sd[0] = static_cast<std::int32_t>(0x004D0000u);
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x004D0000u);
    li(c, v1, c.r[v1].w[0] - 15184u);
    li(c, v0, c.r[v0].w[0] - 15160u);
    g.write32((static_cast<std::uint32_t>(objeto) + 88u), c.r[v1].w[0]);
    g.write32((static_cast<std::uint32_t>(objeto) + 144u), c.r[v0].w[0]);
    g.cycles(13);
    c.r[v1].sd[0] = static_cast<std::int32_t>(0x004D0000u);
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x004D0000u);
    li(c, v1, c.r[v1].w[0] - 15144u);
    li(c, v0, c.r[v0].w[0] - 15128u);
    g.write32((static_cast<std::uint32_t>(objeto) + 148u), c.r[v1].w[0]);
    g.write32((static_cast<std::uint32_t>(objeto) + 152u), c.r[v0].w[0]);
    g.cycles(6);
    c.r[v1].sd[0] = static_cast<std::int32_t>(0x004D0000u);
    g.cycles(1);
    li(c, v0, static_cast<std::uint32_t>(objeto) + 164u);
    g.cycles(1);
    li(c, v1, c.r[v1].w[0] - 15112u);
    li(c, a0, c.r[v0].w[0] + 4u);
    g.write32((static_cast<std::uint32_t>(objeto) + 156u), c.r[v1].w[0]);
    g.write32((static_cast<std::uint32_t>(objeto) + 164u), c.r[a0].w[0]);
    g.cycles(4);
    g.cycles(2);
    { c.r[a2].d[0] = 0ull; co_await g.invoke(0x00321E50u, 0x00320038u); }
    li(c, v0, static_cast<std::uint32_t>(objeto) + 196u);
    li(c, a1, 8u);
    li(c, a0, c.r[v0].w[0] + 4u);
    g.cycles(3);
    c.r[a2].d[0] = 0ull;
    g.cycles(3);
    { g.write32((static_cast<std::uint32_t>(objeto) + 196u), c.r[a0].w[0]); co_await g.invoke(0x00321E50u, 0x00320050u); }
    li(c, v0, static_cast<std::uint32_t>(objeto) + 228u);
    li(c, a1, 4u);
    li(c, a0, c.r[v0].w[0] + 4u);
    c.r[a2].d[0] = 0ull;
    g.cycles(4);
    g.cycles(2);
    { g.write32((static_cast<std::uint32_t>(objeto) + 228u), c.r[a0].w[0]); co_await g.invoke(0x00321E50u, 0x00320068u); }
    li(c, v0, static_cast<std::uint32_t>(objeto) + 260u);
    li(c, a1, 4u);
    li(c, a0, c.r[v0].w[0] + 4u);
    c.r[a2].d[0] = 0ull;
    g.cycles(6);
    { g.write32((static_cast<std::uint32_t>(objeto) + 260u), c.r[a0].w[0]); co_await g.invoke(0x00321E50u, 0x00320080u); }
    c.r[v0].d[0] = objeto;
    g.cycles(5);
    { co_return c.r[v0].d[0]; }
}

// FUN_003258F0: a0, a1, a2, a3 = argumentos. Si la palabra en gp-28632 no es 0 retorna v0. Si no, llama
// operator_new_00100590 con 12 y, si devuelve algo, llama operator_new_00100590 con 80 tres veces: la primera sigue con
// FUN_00325A70 (a0 = resultado del new de 80, a1 = a0 original, a2 = a1 original, a3 = a3 original) y guarda v0 en nuevo+8; la segunda
// llama FUN_00325C20 (a1 = a0 original, a2 = a1 original, a3 = a2 original) y guarda v0 en nuevo+0; cada new de 80 solo
// sigue si el anterior devolvio algo distinto de 0; la tercera llama
// FUN_00325C20 igual y guarda a0 en nuevo+4. Guarda el bloque de 12 en la palabra en gp-28632.
Task FUN_003258F0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t objeto = c.r[a0].d[0];
    const std::uint64_t arg1 = c.r[a1].d[0];
    const std::uint64_t arg2 = c.r[a2].d[0];
    li(c, v1, g.read32(c.r[gp].w[0] - 28632u));
    g.cycles(13);
    const std::uint64_t arg3 = c.r[a3].d[0];
    if (c.r[v1].d[0] != 0ull) {
        g.cycles(2);
        g.cycles(7);
        co_return c.r[v0].d[0];
    }
    g.cycles(2);
    li(c, a0, 12u);
    co_await g.invoke(0x00100590u, 0x00325934u);
    const std::uint64_t bloque = c.r[v0].d[0];
    g.cycles(3);
    li(c, a0, 80u);
    if (bloque != 0ull) {
        const std::uint32_t blk = static_cast<std::uint32_t>(bloque);
        g.cycles(2);
        co_await g.invoke(0x00100590u, 0x00325948u);
        g.cycles(2);
        c.r[a3].d[0] = arg3;
        if (c.r[v0].d[0] != 0ull) {
            c.r[a0].d[0] = c.r[v0].d[0];
            c.r[a1].d[0] = objeto;
            g.cycles(4);
            c.r[a2].d[0] = arg1;
            co_await g.invoke(0x00325A70u, 0x00325960u);
        }
        g.write32(blk + 8u, c.r[v0].w[0]);
        g.cycles(3);
        li(c, a0, 80u);
        co_await g.invoke(0x00100590u, 0x0032596Cu);
        g.cycles(2);
        const bool segundo_vacio = c.r[v0].d[0] == 0ull;
        c.r[a0].d[0] = c.r[v0].d[0];
        if (!segundo_vacio) {
            c.r[a1].d[0] = objeto;
            c.r[a2].d[0] = arg1;
            g.cycles(4);
            c.r[a3].d[0] = arg2;
            co_await g.invoke(0x00325C20u, 0x00325984u);
        }
        g.write32(blk, c.r[v0].w[0]);
        g.cycles(3);
        li(c, a0, 80u);
        co_await g.invoke(0x00100590u, 0x00325990u);
        c.r[a0].d[0] = c.r[v0].d[0];
        g.cycles(3);
        const bool tercero_vacio = c.r[a0].d[0] == 0ull;
        c.r[a1].d[0] = objeto;
        if (!tercero_vacio) {
            c.r[a2].d[0] = arg1;
            g.cycles(3);
            c.r[a3].d[0] = arg2;
            co_await g.invoke(0x00325C20u, 0x003259A8u);
            c.r[a0].d[0] = c.r[v0].d[0];
            g.cycles(1);
        }
        g.write32(blk + 4u, c.r[a0].w[0]);
        g.cycles(1);
    }
    g.cycles(2);
    g.write32(c.r[gp].w[0] - 28632u, static_cast<std::uint32_t>(bloque));
    co_await g.loop(0x00325924u);
    g.cycles(2);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_0014D470: a0 = objeto. Para las palabras en objeto+8 y +12 que no son 0 llama por la tabla de su palabra en +8
// (offset 8, a1 = 1) y las pone a 0. Para la palabra en objeto+16 llama por la tabla de su palabra en +20 (offset 20) y
// luego (offset 8, a1 = 1) y la pone a 0. Para la palabra en objeto+20 llama por la tabla de su palabra en +152 (offset
// 20) y luego (offset 8, a1 = 1) y la pone a 0. Escribe 0 en objeto+0, +4, +24 y +32. Retorna v0.
Task FUN_0014D470(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t obj = c.r[a0].w[0];
    std::uint32_t metodo;
    li(c, a0, g.read32(c.r[a0].w[0] + 8u));
    g.cycles(7);
    if (c.r[a0].d[0] != 0ull) {
        metodo = g.read32(c.r[a0].w[0] + 8u);
        metodo = g.read32(metodo + 8u);
        g.cycles(4);
        li(c, a1, 1u);
        co_await g.invoke(metodo, 0x0014D49Cu);
    }
    g.write32(obj + 8u, 0u);
    li(c, a0, g.read32(obj + 12u));
    g.cycles(4);
    if (c.r[a0].d[0] != 0ull) {
        metodo = g.read32(c.r[a0].w[0] + 8u);
        metodo = g.read32(metodo + 8u);
        g.cycles(4);
        li(c, a1, 1u);
        co_await g.invoke(metodo, 0x0014D4BCu);
    }
    g.write32(obj + 12u, 0u);
    li(c, a0, g.read32(obj + 16u));
    g.cycles(4);
    if (c.r[a0].d[0] != 0ull) {
        metodo = g.read32(c.r[a0].w[0] + 20u);
        metodo = g.read32(metodo + 20u);
        g.cycles(4);
        co_await g.invoke(metodo, 0x0014D4DCu);
    }
    li(c, a0, g.read32(obj + 16u));
    g.cycles(3);
    if (c.r[a0].d[0] != 0ull) {
        metodo = g.read32(c.r[a0].w[0] + 20u);
        metodo = g.read32(metodo + 8u);
        g.cycles(4);
        li(c, a1, 1u);
        co_await g.invoke(metodo, 0x0014D4F8u);
    }
    g.write32(obj + 16u, 0u);
    li(c, a0, g.read32(obj + 20u));
    g.cycles(4);
    if (c.r[a0].d[0] != 0ull) {
        metodo = g.read32(c.r[a0].w[0] + 152u);
        metodo = g.read32(metodo + 20u);
        g.cycles(4);
        co_await g.invoke(metodo, 0x0014D518u);
    }
    li(c, a0, g.read32(obj + 20u));
    g.cycles(3);
    if (c.r[a0].d[0] != 0ull) {
        metodo = g.read32(c.r[a0].w[0] + 152u);
        metodo = g.read32(metodo + 8u);
        g.cycles(4);
        li(c, a1, 1u);
        co_await g.invoke(metodo, 0x0014D534u);
    }
    g.write32(obj + 20u, 0u);
    g.write32(obj, 0u);
    g.write32(obj + 4u, 0u);
    g.write32(obj + 24u, 0u);
    g.write32(obj + 32u, 0u);
    g.cycles(9);
    co_return c.r[v0].d[0];
}

// FUN_001523F0: a0 = objeto, a1 = arg1, a2 = arg2, f12 = valor float. Compara el valor de f12 con 0 (igual).
// Escribe 0 en
// la palabra en a1+28. Si es igual: llama FUN_00321A30 con a0 = palabra en objeto+28, escribe 0 en objeto+64..124
// (cada 4
// bytes) y llama FUN_00152550 (a0 = objeto+64, a1 = arg1, f12 = valor); si no es igual llama FUN_00152550 con
// a0 = objeto+64 y, si su v0 no es 0, llama FUN_00321AA0 (a0 = palabra en objeto+28, a1 = v0). Despues lee la palabra
// en +16 de la palabra en objeto+28 y llama FUN_00321C40 con a1 = arg1; escribe el byte arg2 en arg1+42 y 0 en
// objeto+128. Retorna el v0 de la ultima llamada.
Task FUN_001523F0(Guest &g) {
    Cpu &c = *g.c;
    c.f[0] = 0u;
    const std::uint64_t objeto = c.r[a0].d[0];
    const std::uint64_t arg1 = c.r[a1].d[0];
    const std::uint64_t arg2 = c.r[a2].d[0];
    const std::uint32_t obj = static_cast<std::uint32_t>(objeto);
    const std::uint32_t fp20 = c.f[12];
    fpu_compare(c, fp::key(c.f[0]) == fp::key(fp20));
    g.cycles(14);
    const bool igual_a_cero = (c.fcr31 & kFpuCondition) != 0;
    g.write32(c.r[a1].w[0] + 28u, 0u);
    if (igual_a_cero) {
        g.cycles(2);
        li(c, a0, g.read32(obj + 28u));
        co_await g.invoke(0x00321A30u, 0x00152468u);
        c.f[12] = fp20;
        li(c, a0, obj + 64u);
        c.r[a1].d[0] = arg1;
        for (std::uint32_t desplazamiento = 64u; desplazamiento <= 120u; desplazamiento += 4u) {
            g.write32(obj + desplazamiento, 0u);
        }
        g.cycles(20);
        g.write32(obj + 124u, 0u);
        co_await g.invoke(0x00152550u, 0x001524B8u);
        g.cycles(2);
        li(c, a0, g.read32(obj + 28u));
        co_await g.loop(0x00152448u);
    } else {
        g.cycles(2);
        li(c, a0, obj + 64u);
        co_await g.invoke(0x00152550u, 0x00152430u);
        g.cycles(2);
        if (c.r[v0].d[0] != 0ull) {
            li(c, a0, g.read32(obj + 28u));
            g.cycles(3);
            c.r[a1].d[0] = c.r[v0].d[0];
            co_await g.invoke(0x00321AA0u, 0x00152444u);
        }
        li(c, a0, g.read32(obj + 28u));
        g.cycles(1);
    }
    li(c, a2, g.read32(c.r[a0].w[0] + 16u));
    g.cycles(3);
    c.r[a1].d[0] = arg1;
    co_await g.invoke(0x00321C40u, 0x00152454u);
    g.write8(static_cast<std::uint32_t>(arg1) + 42u, static_cast<std::uint8_t>(static_cast<std::uint32_t>(arg2)));
    g.cycles(3);
    g.write8(obj + 128u, 0u);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// construct_0032AB90: a0 = objeto, a1 = arg1. Llama construct_0032CF90 con los argumentos entrantes. Escribe 0x004D0000 - 13440 en
// objeto+0 y 0x004D0000 - 13400 en objeto+64. Llama FUN_00319AB0 y FUN_00319870 con a0 = objeto, a1 = 0, a2 = arg1
// & 65535,
// a3 = t0 = 1. Escribe en objeto+56 el valor 65 y en objeto+48 el valor 32768 | (0x20064000 << 32) (64 bits). Llama por
// la tabla de la palabra en objeto+0 con los offsets 12 (a1 = ((palabra escrita << 6) >> 53) << 32 con signo >>
// 32), 32 (a1 = 32768) y 28
// (a1 = arg1). Retorna el objeto.
Task construct_0032AB90(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t metodo = c.r[t9].w[0];
    const std::uint64_t objeto = c.r[a0].d[0];
    const std::uint32_t obj = static_cast<std::uint32_t>(objeto);
    g.cycles(8);
    const std::uint64_t arg1 = c.r[a1].d[0];
    co_await g.invoke(0x0032CF90u, 0x0032ABB0u);
    li(c, v1, 0x004D0000u - 13440u);
    li(c, v0, 0x004D0000u - 13400u);
    const std::uint64_t arg1_16 = arg1 & 65535ull;
    li(c, a3, 1u);
    g.write32(obj, c.r[v1].w[0]);
    c.r[a0].d[0] = objeto;
    g.write32(obj + 64u, c.r[v0].w[0]);
    c.r[a1].d[0] = 0ull;
    c.r[a2].d[0] = arg1_16;
    g.cycles(13);
    c.r[t0].d[0] = c.r[a3].d[0];
    co_await g.invoke(0x00319AB0u, 0x0032ABE4u);
    li(c, a3, 1u);
    c.r[a2].d[0] = arg1_16;
    c.r[a0].d[0] = objeto;
    c.r[a1].d[0] = 0ull;
    g.cycles(6);
    c.r[t0].d[0] = c.r[a3].d[0];
    co_await g.invoke(0x00319870u, 0x0032ABFCu);
    li(c, v0, 0x20060000u);
    c.r[v1].d[0] = 0ull | 32768ull;
    c.r[a0].d[0] = c.r[v0].d[0] | 16384ull;
    li(c, v0, 65u);
    st64(obj + 56u, c.r[v0].d[0]);
    c.r[v0].d[0] = c.r[a0].d[0] << 32;
    c.r[v0].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
    c.r[a0].d[0] = objeto;
    st64(obj + 48u, c.r[v0].d[0]);
    metodo = g.read32(obj);
    c.r[v0].d[0] = c.r[v0].d[0] << 6;
    c.r[v0].d[0] = c.r[v0].d[0] >> 53;
    c.r[a1].d[0] = c.r[v0].d[0] << 32;
    metodo = g.read32(metodo + 12u);
    g.cycles(16);
    c.r[a1].d[0] = static_cast<std::uint64_t>(c.r[a1].sd[0] >> 32);
    co_await g.invoke(metodo, 0x0032AC3Cu);
    metodo = g.read32(obj);
    c.r[a0].d[0] = objeto;
    metodo = g.read32(metodo + 32u);
    g.cycles(5);
    c.r[a1].d[0] = 0ull | 32768ull;
    co_await g.invoke(metodo, 0x0032AC50u);
    metodo = g.read32(obj);
    c.r[a1].d[0] = arg1;
    metodo = g.read32(metodo + 28u);
    g.cycles(5);
    c.r[a0].d[0] = objeto;
    co_await g.invoke(metodo, 0x0032AC64u);
    c.r[v0].d[0] = objeto;
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_0014E780: a0 = objeto, a1 = arg1, a2 = arg2, a3 = arg3. Llama dos veces FUN_0013D090 con a0 = arg1 y llama
// FUN_00150870 (a0 = palabra en objeto+0, a1 = arg1, a2 = arg3, a3 = 0, t0 = 0). Con el half en (palabra en
// objeto+0)+264
// mayor que 0 recorre indices desde 0: si arg2 no es 0 lee la palabra en (palabra en objeto+0)+272 indexada por el
// indice
// y, si la palabra leida no es 0, llama FUN_00151780 con a1 = 32. Escribe 0x3F800000 en sp+80, +84, +88 y +92 y
// llama por la
// tabla de la palabra en objeto+12 (offset 36, a0 = objeto, a1 = sp+80). Retorna el v0 de esa llamada.
Task FUN_0014E780(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t metodo = c.r[t9].w[0];
    const std::uint64_t arg1 = c.r[a1].d[0];
    const std::uint64_t objeto = c.r[a0].d[0];
    const std::uint64_t arg2 = c.r[a2].d[0];
    const std::uint64_t arg3 = c.r[a3].d[0];
    const std::uint32_t obj = static_cast<std::uint32_t>(objeto);
    g.cycles(12);
    c.r[a0].d[0] = arg1;
    co_await g.invoke(0x0013D090u, 0x0014E7B0u);
    g.cycles(2);
    c.r[a0].d[0] = arg1;
    co_await g.invoke(0x0013D090u, 0x0014E7B8u);
    li(c, a0, g.read32(obj));
    c.r[a1].d[0] = arg1;
    c.r[a2].d[0] = arg3;
    c.r[a3].d[0] = 0ull;
    g.cycles(6);
    c.r[t0].d[0] = 0ull;
    co_await g.invoke(0x00150870u, 0x0014E7D0u);
    li(c, v1, g.read32(obj));
    c.r[v0].d[0] = g.read16(c.r[v1].w[0] + 264u);
    const bool con_elementos = 0ll < c.r[v0].sd[0];
    g.cycles(5);
    std::uint64_t indice = 0ull;
    if (con_elementos) {
        bool repetir;
        do {
            g.cycles(2);
            if (arg2 != 0ull) {
                li(c, v0, g.read32(c.r[v1].w[0] + 272u));
                c.r[v1].d[0] = indice & 65535ull;
                li(c, v1, c.r[v1].w[0] << 2);
                li(c, v0, c.r[v0].w[0] + c.r[v1].w[0]);
                li(c, a0, g.read32(c.r[v0].w[0]));
                g.cycles(7);
                if (c.r[a0].d[0] != 0ull) {
                    g.cycles(2);
                    li(c, a1, 32u);
                    co_await g.invoke(0x00151780u, 0x0014E810u);
                }
            }
            li(c, v1, g.read32(obj));
            li(c, v0, static_cast<std::uint32_t>(indice) + 1u);
            indice = c.r[v0].d[0] & 65535ull;
            c.r[v0].d[0] = g.read16(c.r[v1].w[0] + 264u);
            c.r[v0].d[0] = static_cast<std::int64_t>(indice) < c.r[v0].sd[0] ? 1ull : 0ull;
            g.cycles(7);
            repetir = c.r[v0].d[0] != 0ull;
            if (repetir) {
                co_await g.loop(0x0014E7E4u);
            }
        } while (repetir);
        g.cycles(1);
    }
    li(c, v0, 0x3F800000u);
    g.write32(c.r[sp].w[0] + 80u, c.r[v0].w[0]);
    c.r[a0].d[0] = objeto;
    g.write32(c.r[sp].w[0] + 84u, c.r[v0].w[0]);
    g.write32(c.r[sp].w[0] + 88u, c.r[v0].w[0]);
    g.write32(c.r[sp].w[0] + 92u, c.r[v0].w[0]);
    metodo = g.read32(obj + 12u);
    metodo = g.read32(metodo + 36u);
    g.cycles(10);
    li(c, a1, c.r[sp].w[0] + 80u);
    co_await g.invoke(metodo, 0x0014E858u);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_0032F6A0: a0 = objeto, a1 = indice, a2 = puntero a 3 palabras. Si los bits 0 de los halfs en objeto+8 y +10
// son iguales, invierte el bit 0 del half en objeto+10 y copia con libc_memcpy_00124C08. Luego escribe las tres
// palabras apuntadas por a2 en la tabla de la palabra en objeto+12 (entradas de 16 bytes).
Task FUN_0032F6A0(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t fp1 = c.f[1];
    std::uint32_t fp2 = c.f[2];
    std::uint64_t param_a2 = c.r[s0].d[0];
    std::uint64_t param_a1 = c.r[s1].d[0];
    std::uint64_t objeto = c.r[s2].d[0];
    objeto = c.r[a0].d[0];
    param_a1 = c.r[a1].d[0];
    c.r[v1].d[0] = g.read16((c.r[a0].w[0] + 10u));
    c.r[a1].d[0] = g.read16((c.r[a0].w[0] + 8u));
    c.r[v1].d[0] = c.r[v1].d[0] & 1ull;
    c.r[a0].d[0] = c.r[a1].d[0] & 1ull;
    g.cycles(13);
    { const bool t = c.r[a0].d[0] == c.r[v1].d[0]; param_a2 = c.r[a2].d[0];
        if (t) {
            c.r[v0].d[0] = g.read16((static_cast<std::uint32_t>(objeto) + 10u));
            c.r[v0].d[0] = c.r[v0].d[0] ^ 1ull;
            g.write16((static_cast<std::uint32_t>(objeto) + 10u), static_cast<std::uint16_t>(c.r[v0].w[0]));
            c.r[v0].d[0] = g.read16((static_cast<std::uint32_t>(objeto) + 10u));
            c.r[a3].d[0] = g.read16((static_cast<std::uint32_t>(objeto) + 4u));
            c.r[a2].d[0] = g.read16((static_cast<std::uint32_t>(objeto) + 6u));
            li(c, a1, g.read32((static_cast<std::uint32_t>(objeto) + 12u)));
            c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
            mmi::mult(c, 0, c.r[v0].w[0], c.r[a3].w[0]);
            c.r[v0].d[0] = c.lo.d[0];
            mmi::mult(c, 0, c.r[a2].w[0], c.r[v0].w[0]);
            c.r[v1].d[0] = c.lo.d[0];
            c.r[v0].d[0] = g.read16((static_cast<std::uint32_t>(objeto) + 8u));
            li(c, v1, c.r[v1].w[0] << 4);
            li(c, a0, c.r[a1].w[0] + c.r[v1].w[0]);
            c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
            mmi::mult(c, 1, c.r[v0].w[0], c.r[a3].w[0]);
            c.r[v0].d[0] = c.lo.d[1];
            mmi::mult(c, 0, c.r[a2].w[0], c.r[v0].w[0]);
            c.r[v1].d[0] = c.lo.d[0];
            li(c, v1, c.r[v1].w[0] << 4);
            li(c, v0, c.r[a3].w[0] << 4);
            li(c, a1, c.r[a1].w[0] + c.r[v1].w[0]);
            g.cycles(21);
            { mmi::mult(c, 1, c.r[a2].w[0], c.r[v0].w[0]); c.r[a2].d[0] = c.lo.d[1]; co_await g.invoke(0x00124C08u, 0x0032F774u); }
            g.cycles(2);
            c.r[a0].d[0] = g.read16((static_cast<std::uint32_t>(objeto) + 10u));
            co_await g.loop(0x0032F6D8u);
        } else {
            c.r[a0].d[0] = g.read16((static_cast<std::uint32_t>(objeto) + 10u));
            g.cycles(1);
        }
    }
    c.r[v1].d[0] = g.read16((static_cast<std::uint32_t>(objeto) + 4u));
    c.r[a1].d[0] = g.read16((static_cast<std::uint32_t>(objeto) + 6u));
    c.r[a0].d[0] = c.r[a0].d[0] & 1ull;
    mmi::mult(c, 0, c.r[a0].w[0], c.r[v1].w[0]);
    c.r[v1].d[0] = c.lo.d[0];
    mmi::mult(c, 0, c.r[a1].w[0], c.r[v1].w[0]);
    c.r[a0].d[0] = c.lo.d[0];
    li(c, v1, g.read32((static_cast<std::uint32_t>(objeto) + 12u)));
    li(c, a0, c.r[a0].w[0] << 4);
    li(c, a0, c.r[v1].w[0] + c.r[a0].w[0]);
    mmi::mult(c, 1, static_cast<std::uint32_t>(param_a1), c.r[a1].w[0]);
    c.r[v1].d[0] = c.lo.d[1];
    fp2 = g.read32((static_cast<std::uint32_t>(param_a2)));
    fp1 = g.read32((static_cast<std::uint32_t>(param_a2) + 4u));
    li(c, v1, c.r[v1].w[0] << 4);
    c.f[0] = g.read32((static_cast<std::uint32_t>(param_a2) + 8u));
    li(c, v1, c.r[a0].w[0] + c.r[v1].w[0]);
    g.write32((c.r[v1].w[0]), fp2);
    g.write32((c.r[v1].w[0] + 4u), fp1);
    g.cycles(18);
    g.write32((c.r[v1].w[0] + 8u), c.f[0]);
    g.cycles(6);
    { co_return c.r[v0].d[0]; }
}

// FUN_0013F4B0: a0 = objeto. Guarda la palabra en objeto+0, llama FUN_0013F5C0 (a1 = objeto), recorre las listas
// de la palabra en objeto+8 (siguiente = palabra en +4) escribiendo la palabra guardada, enlaza con la palabra en
// +8 de la guardada, pone a cero objeto+4 y objeto+8 y llama FUN_0013F5B0. Retorna v0.
Task FUN_0013F4B0(Guest &g) {
    Cpu &c = *g.c;
    std::uint64_t lista = c.r[s0].d[0];
    std::uint64_t objeto = c.r[s1].d[0];
    objeto = c.r[a0].d[0];
    lista = word(g.read32((c.r[a0].w[0])));
    g.cycles(8);
    { c.r[a1].d[0] = objeto; co_await g.invoke(0x0013F5C0u, 0x0013F4D0u); }
    li(c, v0, g.read32((static_cast<std::uint32_t>(objeto) + 8u)));
    g.cycles(3);
    if (c.r[v0].d[0] != 0ull) {
        li(c, a0, g.read32((c.r[v0].w[0] + 4u)));
        g.write32((c.r[v0].w[0]), static_cast<std::uint32_t>(lista));
        li(c, v1, g.read32((static_cast<std::uint32_t>(objeto) + 8u)));
        li(c, v0, g.read32((c.r[v1].w[0])));
        g.cycles(6);
        if (c.r[v0].d[0] == 0ull) {
            g.cycles(2);
            g.write32((c.r[v1].w[0] + 4u), 0u);
            co_await g.loop(0x0013F4F4u);
        }
        g.cycles(2);
        if (c.r[a0].d[0] != 0ull) {
            { bool again;
            do {
                li(c, v1, g.read32((c.r[a0].w[0] + 4u)));
                g.write32((c.r[a0].w[0]), static_cast<std::uint32_t>(lista));
                li(c, v0, g.read32((c.r[a0].w[0])));
                g.cycles(5);
                if (c.r[v0].d[0] == 0ull) {
                    g.cycles(2);
                    g.write32((c.r[a0].w[0] + 4u), 0u);
                    co_await g.loop(0x0013F510u);
                }
                c.r[a0].d[0] = c.r[v1].d[0];
                g.cycles(3);
                again = c.r[v1].d[0] != 0ull;
                if (again) { co_await g.loop(0x0013F4FCu); }
            } while (again); }
            g.cycles(1);
        }
        g.cycles(2);
        if (lista != 0ull) {
            li(c, v1, g.read32((static_cast<std::uint32_t>(lista) + 8u)));
            g.cycles(3);
            if (c.r[v1].d[0] != 0ull) {
                li(c, v0, g.read32((c.r[v1].w[0] + 4u)));
                g.cycles(3);
                if (c.r[v0].d[0] != 0ull) {
                    { bool again;
                    do {
                        c.r[v1].d[0] = c.r[v0].d[0];
                        li(c, v0, g.read32((c.r[v0].w[0] + 4u)));
                        g.cycles(7);
                        again = c.r[v0].d[0] != 0ull;
                        if (again) { co_await g.loop(0x0013F540u); }
                    } while (again); }
                    g.cycles(2);
                }
                li(c, v0, g.read32((static_cast<std::uint32_t>(objeto) + 8u)));
                g.cycles(3);
                g.write32((c.r[v1].w[0] + 4u), c.r[v0].w[0]);
            } else {
                li(c, v0, g.read32((static_cast<std::uint32_t>(objeto) + 8u)));
                g.write32((static_cast<std::uint32_t>(lista) + 8u), c.r[v0].w[0]);
                g.cycles(2);
            }
        }
    }
    g.write32((static_cast<std::uint32_t>(objeto) + 4u), 0u);
    c.r[a0].d[0] = objeto;
    g.cycles(4);
    { g.write32((static_cast<std::uint32_t>(objeto) + 8u), 0u); co_await g.invoke(0x0013F5B0u, 0x0013F59Cu); }
    g.cycles(5);
    { co_return c.r[v0].d[0]; }
}

// FUN_0014E290: a0 = objeto, a1, a2, a3 = argumentos. Llama mat4_set_identity_00322CE0 con objeto+16, FUN_0013D090
// dos veces con a1 y FUN_00150870 con a0 = palabra en objeto+0, a1 = a1, a2 = a3, a3 = 0, t0 = 0. Si el valor de 16 bits en
// (objeto+0)+264 es mayor que 0 y a2 no es 0, recorre los indices y llama FUN_00151780 con (elemento de la tabla
// en (objeto+0)+272, 32) por cada elemento que no es 0. Escribe 0x3F800000 en sp+80, +84, +88 y +92 y llama por la
// tabla de la palabra en objeto+12 (offset 36, a1 = sp+80). Retorna v0.
Task FUN_0014E290(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t arg1 = c.r[a1].d[0];
    const std::uint64_t objeto = c.r[a0].d[0];
    const std::uint64_t arg2 = c.r[a2].d[0];
    const std::uint64_t arg3 = c.r[a3].d[0];
    const std::uint32_t obj = static_cast<std::uint32_t>(objeto);
    g.cycles(12);
    li(c, a0, obj + 16u);
    co_await g.invoke(0x00322CE0u, 0x0014E2C0u);
    g.cycles(2);
    c.r[a0].d[0] = arg1;
    co_await g.invoke(0x0013D090u, 0x0014E2C8u);
    g.cycles(2);
    c.r[a0].d[0] = arg1;
    co_await g.invoke(0x0013D090u, 0x0014E2D0u);
    li(c, a0, g.read32(obj));
    c.r[a1].d[0] = arg1;
    c.r[a2].d[0] = arg3;
    c.r[a3].d[0] = 0ull;
    g.cycles(6);
    c.r[t0].d[0] = 0ull;
    co_await g.invoke(0x00150870u, 0x0014E2E8u);
    li(c, v1, g.read32(obj));
    c.r[v0].d[0] = g.read16(c.r[v1].w[0] + 264u);
    g.cycles(5);
    if (0ll < c.r[v0].sd[0]) {
        std::uint64_t indice = 0ull;
        bool otra_vuelta;
        do {
            g.cycles(2);
            if (arg2 != 0ull) {
                li(c, v0, g.read32(c.r[v1].w[0] + 272u));
                c.r[v1].d[0] = indice & 65535ull;
                li(c, v1, c.r[v1].w[0] << 2);
                li(c, v0, c.r[v0].w[0] + c.r[v1].w[0]);
                li(c, a0, g.read32(c.r[v0].w[0]));
                g.cycles(7);
                if (c.r[a0].d[0] != 0ull) {
                    g.cycles(2);
                    li(c, a1, 32u);
                    co_await g.invoke(0x00151780u, 0x0014E328u);
                }
            }
            li(c, v1, g.read32(obj));
            li(c, v0, static_cast<std::uint32_t>(indice) + 1u);
            indice = c.r[v0].d[0] & 65535ull;
            c.r[v0].d[0] = g.read16(c.r[v1].w[0] + 264u);
            c.r[v0].d[0] = static_cast<std::int64_t>(indice) < c.r[v0].sd[0] ? 1ull : 0ull;
            g.cycles(7);
            otra_vuelta = c.r[v0].d[0] != 0ull;
            if (otra_vuelta) { co_await g.loop(0x0014E2FCu); }
        } while (otra_vuelta);
        g.cycles(1);
    }
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x3F800000u);
    g.write32(c.r[sp].w[0] + 80u, c.r[v0].w[0]);
    c.r[a0].d[0] = objeto;
    g.write32(c.r[sp].w[0] + 84u, c.r[v0].w[0]);
    g.write32(c.r[sp].w[0] + 88u, c.r[v0].w[0]);
    g.write32(c.r[sp].w[0] + 92u, c.r[v0].w[0]);
    std::uint32_t metodo = g.read32(obj + 12u);
    metodo = g.read32(metodo + 36u);
    g.cycles(10);
    li(c, a1, c.r[sp].w[0] + 80u);
    co_await g.invoke(metodo, 0x0014E370u);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_0015A110: a0 = objeto. Lee la palabra en objeto+8, el byte en objeto+77 y la palabra en (objeto+8 leida)+204.
// Con el
// byte en objeto+77 distinto de 0 suma esa palabra a la palabra en objeto+64 y compara (menor que) con la palabra en
// objeto+68; con el byte igual a 0 resta la palabra en objeto+64 y compara (menor o igual) con 0. Segun la
// condicion, si
// el half en objeto+74 es mayor que 0 escribe en objeto+77 el byte (0 < byte) ^ 1 y le resta 1 al half en
// objeto+74. Luego, si el
// half en objeto+74 es 0 llama por la tabla de a0 = [[objeto]+256] (metodo = [[a0+16]+28], a1 = 1); si
// no, llama FUN_0015F010 con a0 = (palabra en objeto+8)+192 y luego por la tabla de la palabra en objeto+8 (offsets 8 y
// 36). Retorna el v0 de la ultima llamada.
Task FUN_0015A110(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t metodo = c.r[t9].w[0];
    std::uint32_t fp1 = c.f[1];
    std::uint32_t fp2 = c.f[2];
    li(c, v0, g.read32(c.r[a0].w[0] + 8u));
    c.r[v1].d[0] = g.read8(c.r[a0].w[0] + 77u);
    fp2 = g.read32(c.r[v0].w[0] + 204u);
    g.cycles(8);
    const bool byte_77_nulo = c.r[v1].d[0] == 0ull;
    const std::uint64_t objeto = c.r[a0].d[0];
    const std::uint32_t obj = static_cast<std::uint32_t>(objeto);
    if (!byte_77_nulo) {
        fp1 = g.read32(obj + 64u);
        c.f[0] = g.read32(obj + 68u);
        c.f[12] = fp::ee::add(c.fcr31, fp2, fp1);
        fpu_compare(c, fp::key(c.f[12]) < fp::key(c.f[0]));
        g.cycles(6);
        if ((c.fcr31 & kFpuCondition) == 0) {
            c.r[v0].sd[0] = static_cast<std::int16_t>(g.read16(obj + 74u));
            g.cycles(3);
            const bool half_74_no_positivo = c.r[v0].sd[0] <= 0;
            c.f[12] = c.f[0];
            if (!half_74_no_positivo) {
                c.r[v0].d[0] = 0ull < c.r[v1].d[0] ? 1ull : 0ull;
                c.r[v0].d[0] = c.r[v0].d[0] ^ 1ull;
                g.write8(obj + 77u, static_cast<std::uint8_t>(c.r[v0].w[0]));
                c.r[v0].sd[0] = static_cast<std::int16_t>(g.read16(obj + 74u));
                li(c, v0, c.r[v0].w[0] - 1u);
                g.cycles(7);
                g.write16(obj + 74u, static_cast<std::uint16_t>(c.r[v0].w[0]));
            }
        }
    } else {
        fp1 = g.read32(obj + 64u);
        c.f[0] = 0u;
        c.f[12] = fp::ee::sub(c.fcr31, fp2, fp1);
        fpu_compare(c, fp::key(c.f[12]) <= fp::key(c.f[0]));
        g.cycles(7);
        if ((c.fcr31 & kFpuCondition) != 0) {
            c.r[v0].sd[0] = static_cast<std::int16_t>(g.read16(obj + 74u));
            g.cycles(3);
            const bool half_74_no_positivo = c.r[v0].sd[0] <= 0;
            c.f[12] = c.f[0];
            if (!half_74_no_positivo) {
                c.r[v0].d[0] = 0ull < c.r[v1].d[0] ? 1ull : 0ull;
                c.r[v0].d[0] = c.r[v0].d[0] ^ 1ull;
                g.write8(obj + 77u, static_cast<std::uint8_t>(c.r[v0].w[0]));
                c.r[v0].sd[0] = static_cast<std::int16_t>(g.read16(obj + 74u));
                li(c, v0, c.r[v0].w[0] - 1u);
                g.write16(obj + 74u, static_cast<std::uint16_t>(c.r[v0].w[0]));
                g.cycles(6);
            }
        }
    }
    c.r[v0].sd[0] = static_cast<std::int16_t>(g.read16(obj + 74u));
    g.cycles(3);
    if (c.r[v0].d[0] == 0ull) {
        li(c, v0, g.read32(obj));
        li(c, a0, g.read32(c.r[v0].w[0] + 256u));
        metodo = g.read32(c.r[a0].w[0] + 16u);
        metodo = g.read32(metodo + 28u);
        g.cycles(6);
        li(c, a1, 1u);
        co_await g.invoke(metodo, 0x0015A1D4u);
        g.cycles(2);
    } else {
        li(c, v0, g.read32(obj + 8u));
        g.cycles(3);
        li(c, a0, c.r[v0].w[0] + 192u);
        co_await g.invoke(0x0015F010u, 0x0015A1E8u);
        li(c, a0, g.read32(obj + 8u));
        metodo = g.read32(c.r[a0].w[0] + 8u);
        metodo = g.read32(metodo + 36u);
        g.cycles(5);
        co_await g.invoke(metodo, 0x0015A1FCu);
        g.cycles(1);
    }
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_0032F1C0: a0 = objeto, a1 = indice, a2 = puntero a un byte. Si los bits 3 de los halfs en objeto+8 y +10 son
// iguales, invierte el bit 3 del half en objeto+10 y copia con libc_memcpy_00124C08. Luego actualiza el bit 15 del
// half en +6 de la entrada de 8 bytes de la tabla de la palabra en objeto+24 segun el byte apuntado por a2.
Task FUN_0032F1C0(Guest &g) {
    Cpu &c = *g.c;
    std::uint64_t param_a2 = c.r[s0].d[0];
    std::uint64_t param_a1 = c.r[s1].d[0];
    std::uint64_t objeto = c.r[s2].d[0];
    objeto = c.r[a0].d[0];
    param_a1 = c.r[a1].d[0];
    c.r[v1].d[0] = g.read16((c.r[a0].w[0] + 10u));
    c.r[a1].d[0] = g.read16((c.r[a0].w[0] + 8u));
    li(c, v1, static_cast<std::uint32_t>(static_cast<std::int32_t>(c.r[v1].w[0]) >> 3));
    li(c, a0, static_cast<std::uint32_t>(static_cast<std::int32_t>(c.r[a1].w[0]) >> 3));
    c.r[v1].d[0] = c.r[v1].d[0] & 1ull;
    c.r[a0].d[0] = c.r[a0].d[0] & 1ull;
    g.cycles(15);
    { const bool t = c.r[a0].d[0] == c.r[v1].d[0]; param_a2 = c.r[a2].d[0];
        if (t) {
            c.r[v0].d[0] = g.read16((static_cast<std::uint32_t>(objeto) + 10u));
            c.r[v0].d[0] = c.r[v0].d[0] ^ 8ull;
            g.write16((static_cast<std::uint32_t>(objeto) + 10u), static_cast<std::uint16_t>(c.r[v0].w[0]));
            c.r[v0].d[0] = g.read16((static_cast<std::uint32_t>(objeto) + 10u));
            c.r[a2].d[0] = g.read16((static_cast<std::uint32_t>(objeto) + 2u));
            li(c, a1, g.read32((static_cast<std::uint32_t>(objeto) + 24u)));
            li(c, v0, static_cast<std::uint32_t>(static_cast<std::int32_t>(c.r[v0].w[0]) >> 3));
            c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
            mmi::mult(c, 0, c.r[v0].w[0], c.r[a2].w[0]);
            c.r[v1].d[0] = c.lo.d[0];
            c.r[v0].d[0] = g.read16((static_cast<std::uint32_t>(objeto) + 8u));
            li(c, v1, c.r[v1].w[0] << 3);
            li(c, a0, c.r[a1].w[0] + c.r[v1].w[0]);
            li(c, v0, static_cast<std::uint32_t>(static_cast<std::int32_t>(c.r[v0].w[0]) >> 3));
            c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
            mmi::mult(c, 1, c.r[v0].w[0], c.r[a2].w[0]);
            c.r[v1].d[0] = c.lo.d[1];
            c.r[v0].d[0] = g.read16((static_cast<std::uint32_t>(objeto) + 4u));
            li(c, v1, c.r[v1].w[0] << 3);
            li(c, a1, c.r[a1].w[0] + c.r[v1].w[0]);
            g.cycles(20);
            { li(c, a2, c.r[v0].w[0] << 3); co_await g.invoke(0x00124C08u, 0x0032F29Cu); }
            g.cycles(2);
            c.r[a0].d[0] = g.read16((static_cast<std::uint32_t>(objeto) + 10u));
            co_await g.loop(0x0032F200u);
        } else {
            c.r[a0].d[0] = g.read16((static_cast<std::uint32_t>(objeto) + 10u));
            g.cycles(1);
        }
    }
    c.r[a3].d[0] = 0ull;
    c.r[a2].d[0] = g.read8((static_cast<std::uint32_t>(param_a2)));
    c.r[a1].d[0] = 0ull | 32768ull;
    c.r[v1].d[0] = g.read16((static_cast<std::uint32_t>(objeto) + 2u));
    li(c, a0, static_cast<std::uint32_t>(static_cast<std::int32_t>(c.r[a0].w[0]) >> 3));
    if (c.r[a2].d[0] == 0) c.r[a3].d[0] = c.r[a1].d[0];
    c.r[a0].d[0] = c.r[a0].d[0] & 1ull;
    mmi::mult(c, 0, c.r[a0].w[0], c.r[v1].w[0]);
    c.r[a2].d[0] = c.lo.d[0];
    li(c, a1, g.read32((static_cast<std::uint32_t>(objeto) + 24u)));
    li(c, a2, c.r[a2].w[0] << 3);
    li(c, a0, static_cast<std::uint32_t>(param_a1) << 3);
    c.r[v1].d[0] = c.r[a3].d[0] & 32768ull;
    li(c, a1, c.r[a1].w[0] + c.r[a2].w[0]);
    li(c, a1, c.r[a1].w[0] + c.r[a0].w[0]);
    c.r[a0].sd[0] = static_cast<std::int16_t>(g.read16((c.r[a1].w[0] + 6u)));
    c.r[a0].d[0] = c.r[a0].d[0] & 32767ull;
    c.r[v1].d[0] = c.r[v1].d[0] | c.r[a0].d[0];
    g.cycles(19);
    g.write16((c.r[a1].w[0] + 6u), static_cast<std::uint16_t>(c.r[v1].w[0]));
    g.cycles(6);
    { co_return c.r[v0].d[0]; }
}

// FUN_00148590: a0 = objeto, a1 = delta. Si la palabra en objeto+0 no es cero le suma delta; igual con la
// palabra en objeto+4; suma delta a las palabras en +4 de lo apuntado por ellas si no son cero. Luego recorre 3
// indices sumando delta a la palabra en objeto+8+4*i y llama FUN_0013D0A0 si la palabra apuntada no es cero.
// Retorna v0.
Task FUN_00148590(Guest &g) {
    Cpu &c = *g.c;
    std::uint64_t indice = c.r[s0].d[0];
    std::uint64_t delta = c.r[s1].d[0];
    std::uint64_t objeto = c.r[s2].d[0];
    objeto = c.r[a0].d[0];
    li(c, v1, g.read32((c.r[a0].w[0])));
    g.cycles(9);
    { const bool t = c.r[v1].d[0] != 0ull; delta = c.r[a1].d[0];
        if (t) {
            li(c, v1, static_cast<std::uint32_t>(delta) + c.r[v1].w[0]);
            g.cycles(3);
            g.write32((static_cast<std::uint32_t>(objeto)), c.r[v1].w[0]);
            co_await g.loop(0x001485B4u);
        }
    }
    li(c, a0, g.read32((static_cast<std::uint32_t>(objeto))));
    g.cycles(3);
    if (c.r[a0].d[0] != 0ull) {
        li(c, v1, g.read32((c.r[a0].w[0] + 4u)));
        g.cycles(3);
        if (c.r[v1].d[0] != 0ull) {
            li(c, v1, static_cast<std::uint32_t>(delta) + c.r[v1].w[0]);
            g.write32((c.r[a0].w[0] + 4u), c.r[v1].w[0]);
            g.cycles(2);
        }
    }
    li(c, v1, g.read32((static_cast<std::uint32_t>(objeto) + 4u)));
    g.cycles(3);
    if (c.r[v1].d[0] != 0ull) {
        li(c, v1, static_cast<std::uint32_t>(delta) + c.r[v1].w[0]);
        g.cycles(3);
        g.write32((static_cast<std::uint32_t>(objeto) + 4u), c.r[v1].w[0]);
        co_await g.loop(0x001485E0u);
    }
    li(c, a0, g.read32((static_cast<std::uint32_t>(objeto) + 4u)));
    g.cycles(3);
    if (c.r[a0].d[0] != 0ull) {
        li(c, v1, g.read32((c.r[a0].w[0] + 4u)));
        g.cycles(3);
        if (c.r[v1].d[0] != 0ull) {
            li(c, v1, static_cast<std::uint32_t>(delta) + c.r[v1].w[0]);
            g.write32((c.r[a0].w[0] + 4u), c.r[v1].w[0]);
            g.cycles(2);
        }
    }
    indice = 0ull;
    g.cycles(1);
    { bool again;
    do {
        c.r[v1].d[0] = indice & 65535ull;
        li(c, v1, c.r[v1].w[0] << 2);
        li(c, v1, static_cast<std::uint32_t>(objeto) + c.r[v1].w[0]);
        li(c, a0, c.r[v1].w[0] + 8u);
        li(c, v1, g.read32((c.r[v1].w[0] + 8u)));
        g.cycles(7);
        if (c.r[v1].d[0] != 0ull) {
            li(c, v1, static_cast<std::uint32_t>(delta) + c.r[v1].w[0]);
            g.cycles(3);
            g.write32((c.r[a0].w[0]), c.r[v1].w[0]);
            co_await g.loop(0x00148620u);
        }
        li(c, a0, g.read32((c.r[a0].w[0])));
        g.cycles(3);
        if (c.r[a0].d[0] != 0ull) {
            g.cycles(2);
            { co_await g.invoke(0x0013D0A0u, 0x00148634u); }
            g.cycles(1);
        }
        li(c, v1, static_cast<std::uint32_t>(indice) + 1u);
        indice = c.r[v1].d[0] & 65535ull;
        c.r[v1].d[0] = static_cast<std::int64_t>(indice) < 3ll ? 1ull : 0ull;
        g.cycles(5);
        again = c.r[v1].d[0] != 0ull;
        if (again) { co_await g.loop(0x00148604u); }
    } while (again); }
    g.cycles(2);
    g.cycles(6);
    { co_return c.r[v0].d[0]; }
}

// FUN_0014B7E0: a0 = objeto, a1 = arg1. Si arg1 (16 bits con signo) no es 0 escribe objeto+420 en objeto+12 y llama
// FUN_0013EF40 con a0 = objeto+420. Llama FUN_0014C4C0 (a0 = objeto, a1 = 0). Escribe en sp+92..95 el byte 128, en
// sp+48,
// +56 y +60 el valor 0x3F800000, en sp+52 el valor 0x3EEF0000 | 6816 y en sp+64, +68, +72 y +76 el valor 0; llama
// FUN_0031D8D0 (a0 = objeto+208, a1 = sp+64, a2 = sp+48, a3 = 0, t0 = sp+92, t1 = 0). Escribe 0x004C0000 - 24528 en
// objeto+8, 0x004C0000 - 24412 en (palabra en objeto+12)+16, 0x004C0000 - 24480 en objeto+216, 0x004C0000 - 24460 en
// objeto+220 y (objeto+420 - palabra en objeto+12) en (palabra en objeto+12)+20. Retorna el objeto.
Task FUN_0014B7E0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t arg1 = c.r[a1].d[0];
    c.r[v0].d[0] = arg1 << 48;
    c.r[v0].d[0] = static_cast<std::uint64_t>(c.r[v0].sd[0] >> 48);
    g.cycles(9);
    const bool arg1_no_nulo = c.r[v0].d[0] != 0ull;
    const std::uint64_t objeto = c.r[a0].d[0];
    const std::uint32_t obj = static_cast<std::uint32_t>(objeto);
    if (arg1_no_nulo) {
        li(c, a0, obj + 420u);
        g.cycles(3);
        g.write32(obj + 12u, c.r[a0].w[0]);
        co_await g.invoke(0x0013EF40u, 0x0014B8C4u);
        g.cycles(2);
        c.r[a0].d[0] = objeto;
        co_await g.loop(0x0014B808u);
    } else {
        c.r[a0].d[0] = objeto;
        g.cycles(1);
    }
    g.cycles(2);
    c.r[a1].d[0] = 0ull;
    co_await g.invoke(0x0014C4C0u, 0x0014B810u);
    li(c, a0, 128u);
    li(c, v0, 0x3EEF0000u);
    li(c, v1, 0x3F800000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 6816ull;
    g.write8(c.r[sp].w[0] + 92u, static_cast<std::uint8_t>(c.r[a0].w[0]));
    li(c, a1, c.r[sp].w[0] + 64u);
    g.write8(c.r[sp].w[0] + 93u, static_cast<std::uint8_t>(c.r[a0].w[0]));
    li(c, a2, c.r[sp].w[0] + 48u);
    g.write8(c.r[sp].w[0] + 94u, static_cast<std::uint8_t>(c.r[a0].w[0]));
    c.r[a3].d[0] = 0ull;
    g.write8(c.r[sp].w[0] + 95u, static_cast<std::uint8_t>(c.r[a0].w[0]));
    li(c, t0, c.r[sp].w[0] + 92u);
    li(c, a0, obj + 208u);
    g.write32(c.r[sp].w[0] + 52u, c.r[v0].w[0]);
    g.write32(c.r[sp].w[0] + 48u, c.r[v1].w[0]);
    c.r[t1].d[0] = 0ull;
    g.write32(c.r[sp].w[0] + 56u, c.r[v1].w[0]);
    g.write32(c.r[sp].w[0] + 60u, c.r[v1].w[0]);
    g.write32(c.r[sp].w[0] + 64u, 0u);
    g.write32(c.r[sp].w[0] + 68u, 0u);
    g.write32(c.r[sp].w[0] + 72u, 0u);
    g.cycles(23);
    g.write32(c.r[sp].w[0] + 76u, 0u);
    co_await g.invoke(0x0031D8D0u, 0x0014B86Cu);
    li(c, v0, 0x004C0000u - 24528u);
    li(c, a3, 0x004C0000u - 24412u);
    li(c, a1, 0x004C0000u - 24480u);
    g.write32(obj + 8u, c.r[v0].w[0]);
    li(c, a0, 0x004C0000u - 24460u);
    li(c, a2, g.read32(obj + 12u));
    li(c, v1, obj + 420u);
    c.r[v0].d[0] = objeto;
    g.write32(c.r[a2].w[0] + 16u, c.r[a3].w[0]);
    g.write32(obj + 216u, c.r[a1].w[0]);
    g.write32(obj + 220u, c.r[a0].w[0]);
    li(c, a0, g.read32(obj + 12u));
    li(c, v1, c.r[v1].w[0] - c.r[a0].w[0]);
    g.cycles(19);
    g.write32(c.r[a0].w[0] + 20u, c.r[v1].w[0]);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_00329360: a0 = objeto. Llama FUN_0031B1C0 con la palabra en objeto+4; si devuelve 0 retorna. Si no, llama
// libc_memset_00124DC0 (sp+104, valor del byte en gp-30232, 6 bytes), FUN_00135050 con las palabras en +44 y +48
// del puntero, recorre los indices hacia abajo llamando FUN_00135050 y escribiendo bytes en sp+104 y sp+105, llama
// FUN_00135540 y libc_memset_00124DC0 (objeto+8, 0, 6 bytes).
Task FUN_00329360(Guest &g) {
    Cpu &c = *g.c;
    std::uint64_t objeto = c.r[s0].d[0];
    std::uint32_t ptr_sp105 = c.r[s1].w[0];
    std::uint64_t valor_44 = c.r[s2].d[0];
    std::uint64_t valor_48 = c.r[s3].d[0];
    std::uint64_t indice = c.r[s4].d[0];
    objeto = c.r[a0].d[0];
    g.cycles(10);
    { li(c, a0, g.read32((c.r[a0].w[0] + 4u))); co_await g.invoke(0x0031B1C0u, 0x00329388u); }
    g.cycles(2);
    if (c.r[v0].d[0] == 0ull) {
        g.cycles(2);
        g.cycles(8);
        { co_return c.r[v0].d[0]; }
    }
    li(c, v0, g.read32((static_cast<std::uint32_t>(objeto) + 4u)));
    li(c, a0, c.r[sp].w[0] + 104u);
    c.r[a1].sd[0] = static_cast<std::int8_t>(g.read8((c.r[gp].w[0] - 30232u)));
    valor_44 = word(g.read32((c.r[v0].w[0] + 44u)));
    valor_48 = word(g.read32((c.r[v0].w[0] + 48u)));
    g.cycles(7);
    { li(c, a2, 6u); co_await g.invoke(0x00124DC0u, 0x003293B4u); }
    li(c, a2, 0u - 1u);
    c.r[a0].d[0] = valor_44;
    c.r[a1].d[0] = valor_48;
    g.cycles(5);
    { c.r[a3].d[0] = c.r[a2].d[0]; co_await g.invoke(0x00135050u, 0x003293C8u); }
    indice = word(c.r[v0].w[0] - 1u);
    g.cycles(3);
    { const bool t = static_cast<std::int64_t>(indice) < 0; ptr_sp105 = c.r[sp].w[0] + 105u;
        if (!t) {
            c.r[a0].d[0] = valor_44;
            g.cycles(1);
            { bool again;
            do {
                c.r[a1].d[0] = valor_48;
                c.r[a2].d[0] = indice;
                g.cycles(4);
                { li(c, a3, 3u); co_await g.invoke(0x00135050u, 0x003293E8u); }
                g.cycles(2);
                { const bool t = c.r[v0].d[0] == 0ull; li(c, v1, 1u);
                    if (t) {
                        g.cycles(2);
                        g.write8((c.r[sp].w[0] + 104u), static_cast<std::uint8_t>(static_cast<std::uint32_t>(indice)));
                        co_await g.loop(0x00329400u);
                    } else {
                        g.cycles(2);
                        if (c.r[v0].d[0] == c.r[v1].d[0]) {
                            g.write8((ptr_sp105), static_cast<std::uint8_t>(static_cast<std::uint32_t>(indice)));
                            g.cycles(2);
                        }
                    }
                }
                indice = word(static_cast<std::uint32_t>(indice) - 1u);
                g.cycles(3);
                again = static_cast<std::int64_t>(indice) >= 0; c.r[a0].d[0] = valor_44;
                if (again) { co_await g.loop(0x003293D8u); }
            } while (again); }
            g.cycles(1);
        }
    }
    c.r[a0].d[0] = valor_44;
    c.r[a1].d[0] = valor_48;
    g.cycles(4);
    { li(c, a2, c.r[sp].w[0] + 104u); co_await g.invoke(0x00135540u, 0x00329420u); }
    li(c, a0, static_cast<std::uint32_t>(objeto) + 8u);
    c.r[a1].d[0] = 0ull;
    g.cycles(4);
    { li(c, a2, 6u); co_await g.invoke(0x00124DC0u, 0x00329430u); }
    g.cycles(2);
    co_await g.loop(0x00329390u);
    g.cycles(2);
    g.cycles(8);
    { co_return c.r[v0].d[0]; }
}

// FUN_0014E880: a0 = objeto, a1 = indicador. Si el valor de 16 bits con signo de a1 no es 0 escribe objeto+16 en
// objeto+304, objeto+48 en objeto+0 y objeto+336 en objeto+4, y llama FUN_0013EF40 (a0 = objeto+16), FUN_00151450
// (a0 = objeto+48, a1 = 0) y FUN_00319160 (a0 = objeto+336, a1 = 1). Escribe 0x004BA310 en objeto+12 y los valores 0x004BA360, 0x004BA33C y
// 0x004BA3A8 en las palabras en (objeto+0)+276, ((objeto+0)+256)+16 y (objeto+4)+144; escribe en las palabras en
// ((objeto+0)+256)+20, (objeto+0)+280 y (objeto+4)+416 las diferencias de direcciones; escribe 0 en objeto+8 y llama
// FUN_0032E4B0 con (palabra en objeto+4, (palabra en objeto+0)+32). Retorna objeto.
Task FUN_0014E880(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t indicador = c.r[a1].d[0];
    c.r[v0].sd[0] = static_cast<std::int64_t>(static_cast<std::int16_t>(indicador));
    g.cycles(9);
    const std::uint64_t objeto = c.r[a0].d[0];
    const std::uint32_t obj = static_cast<std::uint32_t>(objeto);
    if (c.r[v0].d[0] != 0ull) {
        li(c, a0, obj + 16u);
        li(c, v1, obj + 48u);
        g.write32(obj + 304u, c.r[a0].w[0]);
        li(c, v0, obj + 336u);
        g.write32(obj, c.r[v1].w[0]);
        g.cycles(7);
        g.write32(obj + 4u, c.r[v0].w[0]);
        co_await g.invoke(0x0013EF40u, 0x0014E950u);
        li(c, a0, obj + 48u);
        g.cycles(3);
        c.r[a1].d[0] = 0ull;
        co_await g.invoke(0x00151450u, 0x0014E95Cu);
        li(c, a0, obj + 336u);
        g.cycles(3);
        li(c, a1, 1u);
        co_await g.invoke(0x00319160u, 0x0014E968u);
        g.cycles(2);
        co_await g.loop(0x0014E8A4u);
    }
    li(c, v0, 0x004C0000u - 23792u);
    g.write32(obj + 12u, c.r[v0].w[0]);
    li(c, a1, g.read32(obj));
    li(c, t0, 0x004C0000u - 23712u);
    li(c, a3, 0x004C0000u - 23748u);
    li(c, a2, 0x004C0000u - 23640u);
    li(c, a0, obj + 16u);
    li(c, v1, obj + 48u);
    li(c, v0, obj + 336u);
    g.write32(c.r[a1].w[0] + 276u, c.r[t0].w[0]);
    li(c, a1, g.read32(obj));
    li(c, a1, g.read32(c.r[a1].w[0] + 256u));
    g.write32(c.r[a1].w[0] + 16u, c.r[a3].w[0]);
    li(c, a1, g.read32(obj + 4u));
    g.write32(c.r[a1].w[0] + 144u, c.r[a2].w[0]);
    li(c, a1, g.read32(obj));
    li(c, a1, g.read32(c.r[a1].w[0] + 256u));
    li(c, a0, c.r[a0].w[0] - c.r[a1].w[0]);
    g.write32(c.r[a1].w[0] + 20u, c.r[a0].w[0]);
    li(c, a0, g.read32(obj));
    li(c, v1, c.r[v1].w[0] - c.r[a0].w[0]);
    g.write32(c.r[a0].w[0] + 280u, c.r[v1].w[0]);
    li(c, v1, g.read32(obj + 4u));
    li(c, v0, c.r[v0].w[0] - c.r[v1].w[0]);
    g.write32(c.r[v1].w[0] + 416u, c.r[v0].w[0]);
    g.write32(obj + 8u, 0u);
    li(c, v0, g.read32(obj));
    li(c, a0, g.read32(obj + 4u));
    g.cycles(34);
    li(c, a1, c.r[v0].w[0] + 32u);
    co_await g.invoke(0x0032E4B0u, 0x0014E92Cu);
    g.cycles(2);
    c.r[v0].d[0] = objeto;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// destruct_0032FD70: a0 = objeto, a1 = arg1. Si el objeto no es 0: escribe 0x004D0000 - 11944 en objeto+16. Si la palabra en
// objeto+8 no es 0: si la palabra en objeto+12 no es 0 llama FUN_00321AA0 con a0 = palabra en (objeto+8)+560;
// escribe el
// byte 0 en (palabra en objeto+8)+228 y llama FUN_0015E800 con a0 = palabra en objeto+8. Despues, para las palabras en
// objeto+0, +4, +8 y +12, si no son 0 llama por la tabla de la palabra en ellas (offsets 12, 60, 176 y 144 y luego 8,
// con a1 = 1) y escribe 0 en objeto+0, +4 y +8. Escribe 0 en objeto+12 y, si arg1 (16 bits con signo) es mayor que 0,
// llama operator_delete_00100400 con a0 = objeto. Retorna el objeto.
Task destruct_0032FD70(Guest &g) {
    Cpu &c = *g.c;
    static constexpr std::uint32_t kPalabra[4] = {0u, 4u, 8u, 12u};
    static constexpr std::uint32_t kTabla[4] = {12u, 60u, 176u, 144u};
    static constexpr std::uint32_t kRet[4] = {0x0032FDE4u, 0x0032FE04u, 0x0032FE24u, 0x0032FE44u};
    static constexpr int kCiclos[4] = {3, 4, 4, 4};
    std::uint32_t metodo = c.r[t9].w[0];
    const std::uint64_t objeto = c.r[a0].d[0];
    const std::uint32_t obj = static_cast<std::uint32_t>(objeto);
    g.cycles(7);
    const bool objeto_nulo = objeto == 0ull;
    const std::uint64_t arg1 = c.r[a1].d[0];
    if (!objeto_nulo) {
        li(c, v0, 0x004D0000u - 11944u);
        g.write32(obj + 16u, c.r[v0].w[0]);
        li(c, v0, g.read32(obj + 8u));
        g.cycles(6);
        if (c.r[v0].d[0] != 0ull) {
            li(c, a1, g.read32(obj + 12u));
            g.cycles(3);
            if (c.r[a1].d[0] != 0ull) {
                g.cycles(2);
                li(c, a0, g.read32(c.r[v0].w[0] + 560u));
                co_await g.invoke(0x00321AA0u, 0x0032FDB8u);
            }
            li(c, v0, g.read32(obj + 8u));
            g.write8(c.r[v0].w[0] + 228u, 0u);
            g.cycles(4);
            li(c, a0, g.read32(obj + 8u));
            co_await g.invoke(0x0015E800u, 0x0032FDC8u);
        }
        for (int i = 0; i < 4; ++i) {
            li(c, a0, g.read32(obj + kPalabra[i]));
            g.cycles(kCiclos[i]);
            if (c.r[a0].d[0] != 0ull) {
                metodo = g.read32(c.r[a0].w[0] + kTabla[i]);
                metodo = g.read32(metodo + 8u);
                g.cycles(4);
                li(c, a1, 1u);
                co_await g.invoke(metodo, kRet[i]);
            }
            if (i < 3) {
                g.write32(obj + kPalabra[i], 0u);
            }
        }
        c.r[v0].d[0] = arg1 << 48;
        c.r[v0].d[0] = static_cast<std::uint64_t>(c.r[v0].sd[0] >> 48);
        g.cycles(4);
        const bool arg1_no_positivo = c.r[v0].sd[0] <= 0;
        g.write32(obj + 12u, 0u);
        if (!arg1_no_positivo) {
            g.cycles(2);
            c.r[a0].d[0] = objeto;
            co_await g.invoke(0x00100400u, 0x0032FE5Cu);
        }
    }
    c.r[v0].d[0] = objeto;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// destruct_00319C50: a0 = objeto, a1 = indicador. Si objeto es 0 retorna 0. Si no, escribe 0x004CC000 en objeto+0 y, segun
// los bits 1, 2, 4, 8 y 16 de la palabra en objeto+4, llama operator_delete_array_00100380 con la palabra en
// objeto+8, +12, +16, +20 o +24 menos 16 cuando esa palabra no es 0. Si el valor de 16 bits con signo de a1 es mayor que 0 llama operator_delete_00100400
// con objeto. Retorna objeto.
Task destruct_00319C50(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t objeto = c.r[a0].d[0];
    const std::uint64_t indicador = c.r[a1].d[0];
    const std::uint32_t obj = static_cast<std::uint32_t>(objeto);
    g.cycles(7);
    if (objeto != 0ull) {
        const std::uint32_t bits = g.read32(obj + 4u);
        li(c, v0, bits);
        li(c, v1, 0x004D0000u - 16384u);
        c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
        g.cycles(6);
        g.write32(obj, c.r[v1].w[0]);
        if (c.r[v0].d[0] != 0ull) {
            li(c, v0, g.read32(obj + 8u));
            g.cycles(3);
            li(c, a0, c.r[v0].w[0] - 16u);
            if (c.r[v0].d[0] != 0ull) {
                g.cycles(2);
                co_await g.invoke(0x00100380u, 0x00319C98u);
            }
        }
        li(c, v0, g.read32(obj + 4u));
        c.r[v0].d[0] = c.r[v0].d[0] & 2ull;
        g.cycles(4);
        if (c.r[v0].d[0] != 0ull) {
            li(c, v0, g.read32(obj + 12u));
            g.cycles(3);
            li(c, a0, c.r[v0].w[0] - 16u);
            if (c.r[v0].d[0] != 0ull) {
                g.cycles(2);
                co_await g.invoke(0x00100380u, 0x00319CBCu);
            }
        }
        li(c, v0, g.read32(obj + 4u));
        c.r[v0].d[0] = c.r[v0].d[0] & 4ull;
        g.cycles(4);
        if (c.r[v0].d[0] != 0ull) {
            li(c, v0, g.read32(obj + 16u));
            g.cycles(3);
            li(c, a0, c.r[v0].w[0] - 16u);
            if (c.r[v0].d[0] != 0ull) {
                g.cycles(2);
                co_await g.invoke(0x00100380u, 0x00319CE0u);
            }
        }
        li(c, v0, g.read32(obj + 4u));
        c.r[v0].d[0] = c.r[v0].d[0] & 8ull;
        g.cycles(4);
        if (c.r[v0].d[0] != 0ull) {
            li(c, v0, g.read32(obj + 20u));
            g.cycles(3);
            li(c, a0, c.r[v0].w[0] - 16u);
            if (c.r[v0].d[0] != 0ull) {
                g.cycles(2);
                co_await g.invoke(0x00100380u, 0x00319D04u);
            }
        }
        li(c, v0, g.read32(obj + 4u));
        c.r[v0].d[0] = c.r[v0].d[0] & 16ull;
        g.cycles(4);
        if (c.r[v0].d[0] != 0ull) {
            li(c, v0, g.read32(obj + 24u));
            g.cycles(3);
            li(c, a0, c.r[v0].w[0] - 16u);
            if (c.r[v0].d[0] != 0ull) {
                g.cycles(2);
                co_await g.invoke(0x00100380u, 0x00319D28u);
            }
            g.cycles(1);
        }
        c.r[v0].sd[0] = static_cast<std::int64_t>(static_cast<std::int16_t>(indicador));
        g.cycles(3);
        const bool sin_borrar = c.r[v0].sd[0] <= 0;
        c.r[v0].d[0] = objeto;
        if (sin_borrar) {
            g.cycles(5);
            co_return c.r[v0].d[0];
        }
        g.cycles(2);
        c.r[a0].d[0] = objeto;
        co_await g.invoke(0x00100400u, 0x00319D40u);
    }
    c.r[v0].d[0] = objeto;
    g.cycles(1);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_0014E390: a0 = objeto, a1 = argumento. Lee la palabra en objeto+0, la palabra en +256 de esa y el byte en +8 de
// esa. Si el byte es 0 llama por la tabla de la palabra en (objeto+4)+144 (offset 24) y recorre los indices de 0
// hasta el
// valor de 16 bits en (objeto+0)+264: por cada elemento de la tabla en (objeto+0)+272 que no es 0 llama FUN_001507E0,
// FUN_00150840 y FUN_00150810 con (elemento, a1) y despues por la tabla del elemento (offset 24, a1 = a1). Retorna v0.
static void cargar_elemento_0014E390(Guest &g, Cpu &c, std::uint32_t obj, std::uint32_t desplazamiento) {
    li(c, v0, g.read32(obj));
    li(c, v0, g.read32(c.r[v0].w[0] + 272u));
    li(c, v0, c.r[v0].w[0] + desplazamiento);
    li(c, a0, g.read32(c.r[v0].w[0]));
}
Task FUN_0014E390(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t objeto = c.r[a0].d[0];
    const std::uint32_t obj = static_cast<std::uint32_t>(objeto);
    li(c, v1, g.read32(c.r[a0].w[0]));
    li(c, v1, g.read32(c.r[v1].w[0] + 256u));
    c.r[v1].d[0] = g.read8(c.r[v1].w[0] + 8u);
    g.cycles(12);
    const std::uint64_t arg1 = c.r[a1].d[0];
    if (c.r[v1].d[0] == 0ull) {
        std::uint32_t metodo;
        li(c, a0, g.read32(obj + 4u));
        metodo = g.read32(c.r[a0].w[0] + 144u);
        metodo = g.read32(metodo + 24u);
        g.cycles(5);
        co_await g.invoke(metodo, 0x0014E3D4u);
        li(c, a0, g.read32(obj));
        c.r[v1].d[0] = g.read16(c.r[a0].w[0] + 264u);
        g.cycles(5);
        std::uint64_t indice = 0ull;
        if (0ll < c.r[v1].sd[0]) {
            bool otra_vuelta;
            do {
                std::uint32_t desplazamiento;
                li(c, v1, g.read32(c.r[a0].w[0] + 272u));
                c.r[a0].d[0] = indice & 65535ull;
                desplazamiento = c.r[a0].w[0] << 2;
                li(c, v1, c.r[v1].w[0] + desplazamiento);
                li(c, a0, g.read32(c.r[v1].w[0]));
                g.cycles(7);
                if (c.r[a0].d[0] != 0ull) {
                    g.cycles(2);
                    c.r[a1].d[0] = arg1;
                    co_await g.invoke(0x001507E0u, 0x0014E40Cu);
                    cargar_elemento_0014E390(g, c, obj, desplazamiento);
                    g.cycles(6);
                    c.r[a1].d[0] = arg1;
                    co_await g.invoke(0x00150840u, 0x0014E424u);
                    cargar_elemento_0014E390(g, c, obj, desplazamiento);
                    g.cycles(6);
                    c.r[a1].d[0] = arg1;
                    co_await g.invoke(0x00150810u, 0x0014E43Cu);
                    cargar_elemento_0014E390(g, c, obj, desplazamiento);
                    metodo = g.read32(c.r[a0].w[0]);
                    metodo = g.read32(metodo + 24u);
                    g.cycles(8);
                    c.r[a1].d[0] = arg1;
                    co_await g.invoke(metodo, 0x0014E45Cu);
                    g.cycles(1);
                }
                li(c, a0, g.read32(obj));
                li(c, v1, static_cast<std::uint32_t>(indice) + 1u);
                indice = c.r[v1].d[0] & 65535ull;
                c.r[v1].d[0] = g.read16(c.r[a0].w[0] + 264u);
                c.r[v1].d[0] = static_cast<std::int64_t>(indice) < c.r[v1].sd[0] ? 1ull : 0ull;
                g.cycles(7);
                otra_vuelta = c.r[v1].d[0] != 0ull;
                if (otra_vuelta) { co_await g.loop(0x0014E3E8u); }
            } while (otra_vuelta);
            g.cycles(1);
        }
    }
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// destruct_00148BE0: a0 = objeto, a1 = indicador. Si objeto es 0 retorna 0. Escribe 0x004B9E70 en objeto+8, 0x004B9EA0 en la
// palabra en (objeto+12)+16 y objeto+180 menos esa palabra en +20. Luego repite con 0x004BA1D0, 0x004BA200 y
// objeto+160,
// llama por la tabla de la palabra en objeto+8 (offset 24), FUN_00327B30 (a0 = objeto+48, a1 = -1) y FUN_00323F50
// (a0 = objeto, a1 = 0). Si a1 no es 0 pone 0x004B99F0 en objeto+196 y llama por la tabla de la palabra en
// (objeto+180)+16 (offset 12). Si el valor de 16 bits con signo de a1 es mayor que 0 llama operator_delete_00100400
// con objeto. Retorna objeto.
Task destruct_00148BE0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t objeto = c.r[a0].d[0];
    const std::uint64_t indicador = c.r[a1].d[0];
    const std::uint32_t obj = static_cast<std::uint32_t>(objeto);
    std::uint32_t metodo;
    g.cycles(7);
    if (objeto == 0ull) {
        g.cycles(2);
        c.r[v0].d[0] = objeto;
        g.cycles(5);
        co_return c.r[v0].d[0];
    }
    li(c, v0, 0x004C0000u - 24976u);
    li(c, a1, 0x004C0000u - 24928u);
    g.write32(obj + 8u, c.r[v0].w[0]);
    li(c, v1, g.read32(obj + 12u));
    li(c, v0, obj + 180u);
    g.write32(c.r[v1].w[0] + 16u, c.r[a1].w[0]);
    li(c, v1, g.read32(obj + 12u));
    li(c, v0, c.r[v0].w[0] - c.r[v1].w[0]);
    g.cycles(12);
    g.write32(c.r[v1].w[0] + 20u, c.r[v0].w[0]);
    li(c, v0, 0x004C0000u - 24112u);
    li(c, a1, 0x004C0000u - 24064u);
    g.write32(obj + 8u, c.r[v0].w[0]);
    li(c, v1, g.read32(obj + 12u));
    li(c, v0, obj + 160u);
    g.write32(c.r[v1].w[0] + 16u, c.r[a1].w[0]);
    li(c, v1, g.read32(obj + 12u));
    li(c, v0, c.r[v0].w[0] - c.r[v1].w[0]);
    g.write32(c.r[v1].w[0] + 20u, c.r[v0].w[0]);
    metodo = g.read32(c.r[a0].w[0] + 8u);
    metodo = g.read32(metodo + 24u);
    g.cycles(15);
    co_await g.invoke(metodo, 0x00148C68u);
    li(c, a0, obj + 48u);
    g.cycles(3);
    li(c, a1, 0u - 1u);
    co_await g.invoke(0x00327B30u, 0x00148C74u);
    c.r[a0].d[0] = objeto;
    g.cycles(3);
    c.r[a1].d[0] = 0ull;
    co_await g.invoke(0x00323F50u, 0x00148C80u);
    g.cycles(2);
    g.cycles(2);
    if (indicador == 0ull) {
        co_await g.loop(0x00148CACu);
    } else {
        g.cycles(2);
        li(c, a0, obj + 180u);
        co_await g.loop(0x00148C88u);
        g.cycles(2);
        if (c.r[a0].d[0] != 0ull) {
            li(c, v0, 0x004C0000u - 26128u);
            g.write32(obj + 196u, c.r[v0].w[0]);
            metodo = g.read32(c.r[a0].w[0] + 16u);
            metodo = g.read32(metodo + 12u);
            g.cycles(7);
            co_await g.invoke(metodo, 0x00148CACu);
        }
    }
    c.r[v0].sd[0] = static_cast<std::int64_t>(static_cast<std::int16_t>(indicador));
    g.cycles(4);
    if (c.r[v0].sd[0] > 0) {
        g.cycles(2);
        c.r[a0].d[0] = objeto;
        co_await g.invoke(0x00100400u, 0x00148CC4u);
    }
    g.cycles(2);
    c.r[v0].d[0] = objeto;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_0032F0B0: a0 = objeto, a1 = arg1, a2 = arg2 (direccion de un float). Compara el bit 0 de los halfs en objeto+8 y
// objeto+10; si son iguales invierte el bit 0 del half en objeto+10, lee los halfs en objeto+4 y +6 y la palabra en
// objeto+12, multiplica y llama libc_memcpy_00124C08. Luego llama libm_cosf_0011CE70 y libm_sinf_0011D110 con la
// palabra
// leida en arg2 y escribe en la direccion calculada (palabra en objeto+12 mas desplazamientos por los halfs y arg1)
// el resultado de cosf, el de sinf, el de sinf con el signo cambiado y otra vez el de cosf. Retorna el v0 final.
Task FUN_0032F0B0(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t fp20 = c.f[20];
    const std::uint64_t objeto = c.r[a0].d[0];
    const std::uint64_t arg1 = c.r[a1].d[0];
    const std::uint32_t obj = static_cast<std::uint32_t>(objeto);
    c.r[v1].d[0] = g.read16(c.r[a0].w[0] + 8u);
    c.r[v0].d[0] = g.read16(c.r[a0].w[0] + 10u);
    c.r[v1].d[0] = c.r[v1].d[0] & 1ull;
    c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
    g.cycles(14);
    const bool bits_iguales = c.r[v1].d[0] == c.r[v0].d[0];
    const std::uint64_t arg2 = c.r[a2].d[0];
    if (bits_iguales) {
        c.r[v0].d[0] = g.read16(obj + 10u);
        c.r[v0].d[0] = c.r[v0].d[0] ^ 1ull;
        g.write16(obj + 10u, static_cast<std::uint16_t>(c.r[v0].w[0]));
        c.r[v0].d[0] = g.read16(obj + 10u);
        c.r[a3].d[0] = g.read16(obj + 4u);
        c.r[a2].d[0] = g.read16(obj + 6u);
        li(c, a1, g.read32(obj + 12u));
        c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
        mmi::mult(c, 0, c.r[v0].w[0], c.r[a3].w[0]);
        c.r[v0].d[0] = c.lo.d[0];
        mmi::mult(c, 0, c.r[a2].w[0], c.r[v0].w[0]);
        c.r[v1].d[0] = c.lo.d[0];
        c.r[v0].d[0] = g.read16(obj + 8u);
        li(c, v1, c.r[v1].w[0] << 4);
        li(c, a0, c.r[a1].w[0] + c.r[v1].w[0]);
        c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
        mmi::mult(c, 1, c.r[v0].w[0], c.r[a3].w[0]);
        c.r[v0].d[0] = c.lo.d[1];
        mmi::mult(c, 0, c.r[a2].w[0], c.r[v0].w[0]);
        c.r[v1].d[0] = c.lo.d[0];
        li(c, v1, c.r[v1].w[0] << 4);
        li(c, v0, c.r[a3].w[0] << 4);
        li(c, a1, c.r[a1].w[0] + c.r[v1].w[0]);
        g.cycles(21);
        mmi::mult(c, 1, c.r[a2].w[0], c.r[v0].w[0]);
        c.r[a2].d[0] = c.lo.d[1];
        co_await g.invoke(0x00124C08u, 0x0032F19Cu);
        g.cycles(2);
        co_await g.loop(0x0032F0E8u);
    }
    g.cycles(2);
    c.f[12] = g.read32(static_cast<std::uint32_t>(arg2));
    co_await g.invoke(0x0011CE70u, 0x0032F0F0u);
    c.f[12] = g.read32(static_cast<std::uint32_t>(arg2));
    g.cycles(3);
    fp20 = c.f[0];
    co_await g.invoke(0x0011D110u, 0x0032F0FCu);
    c.r[a0].d[0] = g.read16(obj + 10u);
    c.r[v1].d[0] = g.read16(obj + 4u);
    c.r[a1].d[0] = g.read16(obj + 6u);
    c.r[a0].d[0] = c.r[a0].d[0] & 1ull;
    mmi::mult(c, 0, c.r[a0].w[0], c.r[v1].w[0]);
    c.r[v1].d[0] = c.lo.d[0];
    mmi::mult(c, 0, c.r[a1].w[0], c.r[v1].w[0]);
    c.r[a0].d[0] = c.lo.d[0];
    li(c, v1, g.read32(obj + 12u));
    li(c, a0, c.r[a0].w[0] << 4);
    li(c, a0, c.r[v1].w[0] + c.r[a0].w[0]);
    mmi::mult(c, 1, static_cast<std::uint32_t>(arg1), c.r[a1].w[0]);
    c.r[v1].d[0] = c.lo.d[1];
    li(c, v1, c.r[v1].w[0] + 2u);
    li(c, v1, c.r[v1].w[0] << 4);
    li(c, v1, c.r[a0].w[0] + c.r[v1].w[0]);
    g.write32(c.r[v1].w[0], fp20);
    g.write32(c.r[v1].w[0] + 4u, c.f[0]);
    c.f[0] = c.f[0] ^ fp::kSign;
    g.write32(c.r[v1].w[0] + 8u, c.f[0]);
    g.cycles(19);
    g.write32(c.r[v1].w[0] + 12u, fp20);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_00148740: a0 = objeto. Recorre la lista que empieza en la palabra en objeto+8 (siguiente = palabra en +16,
// anterior = palabra en +20). Para cada nodo con el byte en +24 distinto de cero lo saca de la lista, resta 1 a la
// palabra en objeto+12 y lo encadena por la palabra en +16 a la lista local anterior. Al final llama FUN_00148890
// con a0 = objeto y a1 = cada nodo de esa lista local. Retorna v0.
Task FUN_00148740(Guest &g) {
    Cpu &c = *g.c;
    std::uint64_t anterior = c.r[s0].d[0];
    std::uint64_t objeto = c.r[s1].d[0];
    objeto = c.r[a0].d[0];
    li(c, a3, g.read32((c.r[a0].w[0] + 8u)));
    g.cycles(8);
    { const bool t = c.r[a3].d[0] == 0ull; anterior = 0ull;
        if (!t) {
            { bool again;
            do {
                c.r[v1].d[0] = g.read8((c.r[a3].w[0] + 24u));
                g.cycles(3);
                { const bool t = c.r[v1].d[0] == 0ull; li(c, a2, g.read32((c.r[a3].w[0] + 16u)));
                    if (!t) {
                        li(c, a1, g.read32((static_cast<std::uint32_t>(objeto) + 8u)));
                        g.cycles(3);
                        if (c.r[a1].d[0] != c.r[a3].d[0]) {
                            { bool again;
                            do {
                                li(c, a1, g.read32((c.r[a1].w[0] + 16u)));
                                g.cycles(7);
                                again = c.r[a1].d[0] != c.r[a3].d[0];
                                if (again) { co_await g.loop(0x00148778u); }
                            } while (again); }
                            g.cycles(1);
                        }
                        li(c, a0, g.read32((c.r[a1].w[0] + 16u)));
                        g.cycles(3);
                        if (c.r[a0].d[0] != 0ull) {
                            li(c, v1, g.read32((c.r[a1].w[0] + 20u)));
                            g.write32((c.r[a0].w[0] + 20u), c.r[v1].w[0]);
                            g.cycles(3);
                        }
                        li(c, a0, g.read32((c.r[a1].w[0] + 20u)));
                        g.cycles(3);
                        if (c.r[a0].d[0] == 0ull) {
                            li(c, v1, g.read32((c.r[a1].w[0] + 16u)));
                            g.cycles(3);
                            g.write32((static_cast<std::uint32_t>(objeto) + 8u), c.r[v1].w[0]);
                            co_await g.loop(0x001487C8u);
                        } else {
                            li(c, v1, g.read32((c.r[a1].w[0] + 16u)));
                            g.write32((c.r[a0].w[0] + 16u), c.r[v1].w[0]);
                            g.cycles(3);
                        }
                        li(c, v1, g.read32((static_cast<std::uint32_t>(objeto) + 12u)));
                        li(c, v1, c.r[v1].w[0] - 1u);
                        g.write32((static_cast<std::uint32_t>(objeto) + 12u), c.r[v1].w[0]);
                        li(c, v1, g.read32((static_cast<std::uint32_t>(objeto) + 12u)));
                        g.cycles(6);
                        if (c.r[v1].d[0] == 0ull) {
                            g.cycles(2);
                            g.write32((static_cast<std::uint32_t>(objeto) + 8u), 0u);
                            co_await g.loop(0x001487E0u);
                        }
                        g.cycles(2);
                        if (anterior == 0ull) {
                            g.write32((c.r[a3].w[0] + 16u), 0u);
                            anterior = c.r[a3].d[0];
                            g.cycles(2);
                        } else {
                            g.write32((c.r[a3].w[0] + 16u), static_cast<std::uint32_t>(anterior));
                            g.cycles(3);
                            anterior = c.r[a3].d[0];
                        }
                    }
                }
                g.cycles(2);
                again = c.r[a2].d[0] != 0ull; c.r[a3].d[0] = c.r[a2].d[0];
                if (again) { co_await g.loop(0x00148760u); }
            } while (again); }
        }
    }
    g.cycles(2);
    if (anterior != 0ull) {
        { bool again;
        do {
            c.r[a1].d[0] = anterior;
            anterior = word(g.read32((static_cast<std::uint32_t>(anterior) + 16u)));
            g.cycles(4);
            { c.r[a0].d[0] = objeto; co_await g.invoke(0x00148890u, 0x00148838u); }
            g.cycles(3);
            again = anterior != 0ull;
            if (again) { co_await g.loop(0x00148828u); }
        } while (again); }
        g.cycles(1);
    }
    g.cycles(5);
    { co_return c.r[v0].d[0]; }
}

// destruct_003212C0: a0 = objeto, a1 = arg1. Si el objeto es 0 retorna 0. Escribe en objeto+0, +4, +8 y +12 las constantes
// 0x004D0000 - 14896, - 14884, - 14872 y - 14860. Con la direccion objeto+32 distinta de 0 lee la palabra en objeto+36,
// escribe 0x004D0000 - 14816 en objeto+32 y, si esa palabra no es 0, llama por su tabla (offset 8, a1 = 1); luego llama
// FUN_00322DA0 con a0 = objeto+32 y a1 = 0. Despues hace lo mismo con la palabra en objeto+28 y el destino objeto+24
// (FUN_00322DA0 con a0 = objeto+24). Si arg1 (16 bits con signo) es mayor que 0 llama operator_delete_00100400.
// Retorna el objeto.
Task destruct_003212C0(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t metodo = c.r[t9].w[0];
    const std::uint64_t objeto = c.r[a0].d[0];
    const std::uint32_t obj = static_cast<std::uint32_t>(objeto);
    g.cycles(7);
    const bool objeto_nulo = objeto == 0ull;
    const std::uint64_t arg1 = c.r[a1].d[0];
    if (objeto_nulo) {
        c.r[v0].d[0] = objeto;
        g.cycles(7);
        co_return c.r[v0].d[0];
    }
    g.write32(obj, 0x004D0000u - 14896u);
    g.write32(obj + 4u, 0x004D0000u - 14884u);
    g.write32(obj + 8u, 0x004D0000u - 14872u);
    li(c, v1, 0x004D0000u - 14860u);
    li(c, v0, obj + 32u);
    g.cycles(14);
    const bool con_direccion_32 = c.r[v0].d[0] != 0ull;
    g.write32(obj + 12u, c.r[v1].w[0]);
    if (con_direccion_32) {
        li(c, a0, g.read32(obj + 36u));
        li(c, v0, 0x004D0000u - 14816u);
        g.cycles(5);
        const bool palabra_36_nula = c.r[a0].d[0] == 0ull;
        g.write32(obj + 32u, c.r[v0].w[0]);
        if (!palabra_36_nula) {
            g.cycles(2);
            metodo = g.read32(c.r[a0].w[0]);
            metodo = g.read32(metodo + 8u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(metodo, 0x00321370u);
        }
        li(c, a0, obj + 32u);
        g.cycles(3);
        c.r[a1].d[0] = 0ull;
        co_await g.invoke(0x00322DA0u, 0x0032137Cu);
        g.cycles(2);
        li(c, v0, obj + 24u);
        co_await g.loop(0x00321318u);
    } else {
        li(c, v0, obj + 24u);
        g.cycles(1);
    }
    g.cycles(2);
    if (c.r[v0].d[0] != 0ull) {
        li(c, a0, g.read32(obj + 28u));
        li(c, v0, 0x004D0000u - 14816u);
        g.cycles(5);
        const bool palabra_28_nula = c.r[a0].d[0] == 0ull;
        g.write32(obj + 24u, c.r[v0].w[0]);
        if (!palabra_28_nula) {
            g.cycles(2);
            metodo = g.read32(c.r[a0].w[0]);
            metodo = g.read32(metodo + 8u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(metodo, 0x003213B0u);
        }
        li(c, a0, obj + 24u);
        g.cycles(3);
        c.r[a1].d[0] = 0ull;
        co_await g.invoke(0x00322DA0u, 0x003213BCu);
        g.cycles(2);
        c.r[v0].d[0] = arg1 << 48;
        co_await g.loop(0x00321324u);
    } else {
        c.r[v0].d[0] = arg1 << 48;
        g.cycles(1);
    }
    c.r[v0].d[0] = static_cast<std::uint64_t>(c.r[v0].sd[0] >> 48);
    g.cycles(3);
    const bool arg1_no_positivo = c.r[v0].sd[0] <= 0;
    c.r[v0].d[0] = objeto;
    if (arg1_no_positivo) {
        g.cycles(6);
        co_return c.r[v0].d[0];
    }
    g.cycles(2);
    c.r[a0].d[0] = objeto;
    co_await g.invoke(0x00100400u, 0x00321338u);
    c.r[v0].d[0] = objeto;
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_00152B30: a0 = objeto. Si el byte en objeto+48 es cero y la palabra en objeto+52 no, llama FUN_00321AA0 y
// FUN_00318700 por cada entrada de 16 bytes (cantidad = half en objeto+56) y destroy_new_array_00101F90 con la
// palabra en objeto+52; si el byte no es cero llama solo FUN_00321AA0 por entrada. Pone a cero objeto+52, +56,
// +28, +32, +42 y +40 (y el byte en +48 en la segunda rama) y llama FUN_00321A30. Retorna el v0 final.
Task FUN_00152B30(Guest &g) {
    Cpu &c = *g.c;
    std::uint64_t cond = c.r[at].d[0];
    std::uint64_t indice = c.r[s0].d[0];
    std::uint64_t objeto = c.r[s1].d[0];
    std::uint32_t desplaz = c.r[s2].w[0];
    c.r[v0].d[0] = g.read8((c.r[a0].w[0] + 48u));
    g.cycles(8);
    { const bool t = c.r[v0].d[0] != 0ull; objeto = c.r[a0].d[0];
        if (!t) {
            li(c, v0, g.read32((static_cast<std::uint32_t>(objeto) + 52u)));
            g.cycles(3);
            if (c.r[v0].d[0] != 0ull) {
                c.r[v0].d[0] = g.read16((static_cast<std::uint32_t>(objeto) + 56u));
                cond = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
                g.cycles(4);
                { const bool t = cond == 0ull; indice = 0ull;
                    if (!t) {
                        { bool again;
                        do {
                            li(c, v0, g.read32((static_cast<std::uint32_t>(objeto) + 52u)));
                            c.r[v1].d[0] = indice & 65535ull;
                            li(c, a0, g.read32((static_cast<std::uint32_t>(objeto))));
                            desplaz = c.r[v1].w[0] << 4;
                            g.cycles(6);
                            { li(c, a1, c.r[v0].w[0] + desplaz); co_await g.invoke(0x00321AA0u, 0x00152B84u); }
                            li(c, v0, g.read32((static_cast<std::uint32_t>(objeto) + 52u)));
                            g.cycles(3);
                            { li(c, a0, c.r[v0].w[0] + desplaz); co_await g.invoke(0x00318700u, 0x00152B90u); }
                            c.r[v0].d[0] = g.read16((static_cast<std::uint32_t>(objeto) + 56u));
                            li(c, v1, static_cast<std::uint32_t>(indice) + 1u);
                            indice = c.r[v1].d[0] & 65535ull;
                            c.r[v0].d[0] = static_cast<std::int64_t>(indice) < c.r[v0].sd[0] ? 1ull : 0ull;
                            g.cycles(6);
                            again = c.r[v0].d[0] != 0ull;
                            if (again) { co_await g.loop(0x00152B6Cu); }
                        } while (again); }
                    }
                }
            }
            li(c, a0, g.read32((static_cast<std::uint32_t>(objeto) + 52u)));
            c.r[a1].sd[0] = static_cast<std::int32_t>(0x00150000u);
            g.cycles(4);
            { li(c, a1, c.r[a1].w[0] + 10944u); co_await g.invoke(0x00101F90u, 0x00152BB8u); }
            g.cycles(2);
            g.write32((static_cast<std::uint32_t>(objeto) + 52u), 0u);
        } else {
            c.r[v0].d[0] = g.read16((static_cast<std::uint32_t>(objeto) + 56u));
            c.r[v0].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
            g.cycles(4);
            { const bool t = c.r[v0].d[0] != 0ull; indice = 0ull;
                if (t) {
                    { bool again;
                    do {
                        li(c, v0, g.read32((static_cast<std::uint32_t>(objeto) + 52u)));
                        c.r[v1].d[0] = indice & 65535ull;
                        li(c, a0, g.read32((static_cast<std::uint32_t>(objeto))));
                        li(c, v1, c.r[v1].w[0] << 4);
                        g.cycles(6);
                        { li(c, a1, c.r[v0].w[0] + c.r[v1].w[0]); co_await g.invoke(0x00321AA0u, 0x00152C10u); }
                        c.r[v0].d[0] = g.read16((static_cast<std::uint32_t>(objeto) + 56u));
                        li(c, v1, static_cast<std::uint32_t>(indice) + 1u);
                        indice = c.r[v1].d[0] & 65535ull;
                        c.r[v0].d[0] = static_cast<std::int64_t>(indice) < c.r[v0].sd[0] ? 1ull : 0ull;
                        g.cycles(6);
                        again = c.r[v0].d[0] != 0ull;
                        if (again) { co_await g.loop(0x00152BF8u); }
                    } while (again); }
                    g.cycles(2);
                    g.write32((static_cast<std::uint32_t>(objeto) + 52u), 0u);
                    co_await g.loop(0x00152BD4u);
                } else {
                    g.write32((static_cast<std::uint32_t>(objeto) + 52u), 0u);
                    g.cycles(1);
                }
            }
            g.write8((static_cast<std::uint32_t>(objeto) + 48u), static_cast<std::uint8_t>(0u));
            g.cycles(1);
        }
    }
    g.write16((static_cast<std::uint32_t>(objeto) + 56u), static_cast<std::uint16_t>(0u));
    g.cycles(3);
    { li(c, a0, g.read32((static_cast<std::uint32_t>(objeto)))); co_await g.invoke(0x00321A30u, 0x00152BE4u); }
    g.write32((static_cast<std::uint32_t>(objeto) + 28u), 0u);
    g.write32((static_cast<std::uint32_t>(objeto) + 32u), 0u);
    g.write8((static_cast<std::uint32_t>(objeto) + 42u), static_cast<std::uint8_t>(0u));
    g.cycles(5);
    g.write16((static_cast<std::uint32_t>(objeto) + 40u), static_cast<std::uint16_t>(0u));
    g.cycles(6);
    { co_return c.r[v0].d[0]; }
}

// FUN_0032F3E0: a0 = objeto, a1 = indice, a2 = puntero a 2 palabras. Si los bits 0 de los halfs en objeto+8 y +10
// son iguales, invierte el bit 0 del half en objeto+10 y copia con libc_memcpy_00124C08. Luego escribe en la tabla
// de la palabra en objeto+12 cuatro palabras: f = -x0, -x1, x0, x1 divididas por 2.0 (x0, x1 = palabras en a2+0 y
// a2+4).
Task FUN_0032F3E0(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t fp1 = c.f[1];
    std::uint32_t fp2 = c.f[2];
    std::uint32_t fp3 = c.f[3];
    std::uint32_t fp4 = c.f[4];
    std::uint64_t param_a2 = c.r[s0].d[0];
    std::uint64_t param_a1 = c.r[s1].d[0];
    std::uint64_t objeto = c.r[s2].d[0];
    objeto = c.r[a0].d[0];
    param_a1 = c.r[a1].d[0];
    c.r[v1].d[0] = g.read16((c.r[a0].w[0] + 10u));
    c.r[a1].d[0] = g.read16((c.r[a0].w[0] + 8u));
    c.r[v1].d[0] = c.r[v1].d[0] & 1ull;
    c.r[a0].d[0] = c.r[a1].d[0] & 1ull;
    g.cycles(13);
    { const bool t = c.r[a0].d[0] == c.r[v1].d[0]; param_a2 = c.r[a2].d[0];
        if (t) {
            c.r[v0].d[0] = g.read16((static_cast<std::uint32_t>(objeto) + 10u));
            c.r[v0].d[0] = c.r[v0].d[0] ^ 1ull;
            g.write16((static_cast<std::uint32_t>(objeto) + 10u), static_cast<std::uint16_t>(c.r[v0].w[0]));
            c.r[v0].d[0] = g.read16((static_cast<std::uint32_t>(objeto) + 10u));
            c.r[a3].d[0] = g.read16((static_cast<std::uint32_t>(objeto) + 4u));
            c.r[a2].d[0] = g.read16((static_cast<std::uint32_t>(objeto) + 6u));
            li(c, a1, g.read32((static_cast<std::uint32_t>(objeto) + 12u)));
            c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
            mmi::mult(c, 0, c.r[v0].w[0], c.r[a3].w[0]);
            c.r[v0].d[0] = c.lo.d[0];
            mmi::mult(c, 0, c.r[a2].w[0], c.r[v0].w[0]);
            c.r[v1].d[0] = c.lo.d[0];
            c.r[v0].d[0] = g.read16((static_cast<std::uint32_t>(objeto) + 8u));
            li(c, v1, c.r[v1].w[0] << 4);
            li(c, a0, c.r[a1].w[0] + c.r[v1].w[0]);
            c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
            mmi::mult(c, 1, c.r[v0].w[0], c.r[a3].w[0]);
            c.r[v0].d[0] = c.lo.d[1];
            mmi::mult(c, 0, c.r[a2].w[0], c.r[v0].w[0]);
            c.r[v1].d[0] = c.lo.d[0];
            li(c, v1, c.r[v1].w[0] << 4);
            li(c, v0, c.r[a3].w[0] << 4);
            li(c, a1, c.r[a1].w[0] + c.r[v1].w[0]);
            g.cycles(21);
            { mmi::mult(c, 1, c.r[a2].w[0], c.r[v0].w[0]); c.r[a2].d[0] = c.lo.d[1]; co_await g.invoke(0x00124C08u, 0x0032F4D8u); }
            g.cycles(2);
            c.r[a0].d[0] = g.read16((static_cast<std::uint32_t>(objeto) + 10u));
            co_await g.loop(0x0032F418u);
        } else {
            c.r[a0].d[0] = g.read16((static_cast<std::uint32_t>(objeto) + 10u));
            g.cycles(1);
        }
    }
    c.r[v1].d[0] = g.read16((static_cast<std::uint32_t>(objeto) + 4u));
    c.r[a2].d[0] = g.read16((static_cast<std::uint32_t>(objeto) + 6u));
    c.r[a0].d[0] = c.r[a0].d[0] & 1ull;
    mmi::mult(c, 0, c.r[a0].w[0], c.r[v1].w[0]);
    c.r[v1].d[0] = c.lo.d[0];
    mmi::mult(c, 0, c.r[a2].w[0], c.r[v1].w[0]);
    c.r[a0].d[0] = c.lo.d[0];
    li(c, v1, g.read32((static_cast<std::uint32_t>(objeto) + 12u)));
    li(c, a0, c.r[a0].w[0] << 4);
    li(c, a1, c.r[v1].w[0] + c.r[a0].w[0]);
    mmi::mult(c, 1, static_cast<std::uint32_t>(param_a1), c.r[a2].w[0]);
    c.r[v1].d[0] = c.lo.d[1];
    fp1 = g.read32((static_cast<std::uint32_t>(param_a2)));
    li(c, a0, c.r[v1].w[0] + 1u);
    c.r[v1].sd[0] = static_cast<std::int32_t>(0x40000000u);
    li(c, a0, c.r[a0].w[0] << 4);
    fp4 = c.r[v1].w[0];
    li(c, a0, c.r[a1].w[0] + c.r[a0].w[0]);
    fp3 = g.read32((static_cast<std::uint32_t>(param_a2) + 4u));
    c.f[0] = fp1 ^ fp::kSign;
    c.f[0] = fp::ee::div(c.fcr31, c.f[0], fp4);
    g.write32((c.r[a0].w[0]), c.f[0]);
    c.f[0] = fp3 ^ fp::kSign;
    fp2 = fp::ee::div(c.fcr31, c.f[0], fp4);
    fp1 = fp::ee::div(c.fcr31, fp1, fp4);
    g.write32((c.r[a0].w[0] + 4u), fp2);
    c.f[0] = fp::ee::div(c.fcr31, fp3, fp4);
    g.write32((c.r[a0].w[0] + 8u), fp1);
    g.cycles(27);
    g.write32((c.r[a0].w[0] + 12u), c.f[0]);
    g.cycles(6);
    { co_return c.r[v0].d[0]; }
}

// FUN_0014D690: a0 = objeto, a1, a2, a3 = argumentos, t0 = indicador. Si la palabra en objeto+0 no es 0 llama por la
// tabla de su palabra en +24 (offset 8, a1 = 1). Pone 0 en objeto+0. Si la palabra en objeto+4 no es 0 llama por la
// tabla de su palabra en +20 (offset 8, a1 = 1). Pone 0 en objeto+4. Si a1 y a2 no son 0 llama operator_new_00100590
// con 28 y, si devuelve algo, llama FUN_00326920 (a1, a2, a3 = 19 si a3 es 0 o 27 si no, t0 = 0) y guarda el valor
// devuelto por operator_new_00100590 en objeto+0. Si t0 era 0 escribe -1 en objeto+8 y retorna. Si no, llama operator_new_00100590 con 24 y, si
// devuelve algo,
// llama FUN_00326770 (a1 = 1, a2 = 0, a3 = 0, t0 = 0), y guarda el valor en objeto+4.
Task FUN_0014D690(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t objeto = c.r[a0].d[0];
    const std::uint64_t arg1 = c.r[a1].d[0];
    const std::uint64_t arg2 = c.r[a2].d[0];
    const std::uint64_t arg3 = c.r[a3].d[0];
    const std::uint64_t indicador = c.r[t0].d[0];
    const std::uint32_t obj = static_cast<std::uint32_t>(objeto);
    std::uint64_t nuevo = 0;
    std::uint32_t metodo;
    li(c, a0, g.read32(c.r[a0].w[0]));
    g.cycles(15);
    if (c.r[a0].d[0] != 0ull) {
        metodo = g.read32(c.r[a0].w[0] + 24u);
        metodo = g.read32(metodo + 8u);
        g.cycles(4);
        li(c, a1, 1u);
        co_await g.invoke(metodo, 0x0014D6DCu);
    }
    g.write32(obj, 0u);
    li(c, a0, g.read32(obj + 4u));
    g.cycles(4);
    if (c.r[a0].d[0] != 0ull) {
        metodo = g.read32(c.r[a0].w[0] + 20u);
        metodo = g.read32(metodo + 8u);
        g.cycles(4);
        li(c, a1, 1u);
        co_await g.invoke(metodo, 0x0014D6FCu);
    }
    g.cycles(2);
    g.write32(obj + 4u, 0u);
    if (arg1 != 0ull) {
        g.cycles(2);
        if (arg2 != 0ull) {
            g.cycles(2);
            li(c, a0, 28u);
            co_await g.invoke(0x00100590u, 0x0014D714u);
            g.cycles(2);
            nuevo = c.r[v0].d[0];
            if (c.r[v0].d[0] != 0ull) {
                li(c, a3, 27u);
                li(c, v0, 19u);
                c.r[a1].d[0] = arg1;
                c.r[a2].d[0] = arg2;
                if (arg3 == 0) c.r[a3].d[0] = c.r[v0].d[0];
                c.r[a0].d[0] = nuevo;
                g.cycles(8);
                c.r[t0].d[0] = 0ull;
                co_await g.invoke(0x00326920u, 0x0014D73Cu);
            }
            g.write32(obj, static_cast<std::uint32_t>(nuevo));
            g.cycles(1);
        }
    }
    g.cycles(2);
    if (indicador == 0ull) {
        li(c, v1, 0u - 1u);
        g.cycles(3);
        g.write32(obj + 8u, c.r[v1].w[0]);
        g.cycles(9);
        co_return c.r[v0].d[0];
    }
    g.cycles(2);
    li(c, a0, 24u);
    co_await g.invoke(0x00100590u, 0x0014D75Cu);
    g.cycles(2);
    nuevo = c.r[v0].d[0];
    if (c.r[v0].d[0] != 0ull) {
        c.r[a0].d[0] = nuevo;
        li(c, a1, 1u);
        c.r[a2].d[0] = 0ull;
        c.r[a3].d[0] = 0ull;
        g.cycles(6);
        c.r[t0].d[0] = 0ull;
        co_await g.invoke(0x00326770u, 0x0014D784u);
        g.cycles(2);
        co_await g.loop(0x0014D764u);
    }
    g.cycles(2);
    g.write32(obj + 4u, static_cast<std::uint32_t>(nuevo));
    co_await g.loop(0x0014D748u);
    li(c, v1, 0u - 1u);
    g.cycles(3);
    g.write32(obj + 8u, c.r[v1].w[0]);
    g.cycles(9);
    co_return c.r[v0].d[0];
}

// FUN_00325A70: a0 = objeto, a1/a2/a3 = arg1/arg2/arg3. Escribe 0x004D0000 - 14432 en objeto+64 y llama FUN_00328650
// (a1 = a2 = a3 = 0). Escribe arg3 en objeto+52. Segun arg3 (58, 50, 49, 48 u otro) fija tres desplazamientos: con 58 o
// 50 son 6, 1 y 6; con 49 o 48 son 5, 0 y 6; con otro valor son 0. Con ellos calcula (arg2 - 1) >> d0 y (arg1 - 1)
// >> d2,
// suma 1 y desplaza a la izquierda, y escribe los resultados en objeto+60 y objeto+56. Multiplica ambos, llama
// FUN_00327110
// (a0 = 0x00520000 + 31424, a1 = producto >> d1, a2 = 11, a3 = arg3), escribe el v0 en objeto+48 y llama
// FUN_003285C0 con
// a1 = (palabra en v0+12) >> 11. Retorna el objeto.
Task FUN_00325A70(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t objeto = c.r[a0].d[0];
    const std::uint64_t arg1 = c.r[a1].d[0];
    const std::uint64_t arg2 = c.r[a2].d[0];
    const std::uint64_t arg3 = c.r[a3].d[0];
    const std::uint32_t obj = static_cast<std::uint32_t>(objeto);
    li(c, v0, 0x004D0000u - 14432u);
    g.write32(obj + 64u, c.r[v0].w[0]);
    c.r[a1].d[0] = 0ull;
    c.r[a2].d[0] = 0ull;
    g.cycles(17);
    c.r[a3].d[0] = 0ull;
    co_await g.invoke(0x00328650u, 0x00325AB4u);
    li(c, v0, 58u);
    g.write32(obj + 52u, static_cast<std::uint32_t>(arg3));
    g.cycles(6);
    std::uint32_t desp_a0 = 0u;
    std::uint32_t desp_a1 = 0u;
    std::uint32_t desp_a2 = 0u;
    bool ruta_6 = arg3 == 58ull;
    bool ruta_5 = false;
    bool salta_ciclo = false;
    if (!ruta_6) {
        g.cycles(3);
        ruta_6 = arg3 == 50ull;
        if (!ruta_6) {
            g.cycles(2);
            if (arg3 == 49ull) {
                ruta_5 = true;
            } else {
                g.cycles(3);
                if (arg3 == 48ull) {
                    ruta_5 = true;
                } else {
                    g.cycles(2);
                    salta_ciclo = true;
                }
            }
        }
    }
    if (ruta_6) {
        desp_a2 = 6u;
        desp_a1 = 1u;
        desp_a0 = 6u;
        g.cycles(3);
    } else if (ruta_5) {
        desp_a2 = 6u;
        desp_a0 = 5u;
        desp_a1 = 0u;
        g.cycles(4);
    }
    if (!salta_ciclo) {
        g.cycles(1);
    }
    std::uint32_t valor_arg2 = static_cast<std::uint32_t>(
        static_cast<std::int32_t>(static_cast<std::uint32_t>(arg2) - 1u) >> desp_a0);
    std::uint32_t valor_arg1 = static_cast<std::uint32_t>(
        static_cast<std::int32_t>(static_cast<std::uint32_t>(arg1) - 1u) >> desp_a2);
    valor_arg2 = (valor_arg2 + 1u) << desp_a0;
    valor_arg1 = (valor_arg1 + 1u) << desp_a2;
    li(c, v0, valor_arg2);
    li(c, v1, valor_arg1);
    g.write32(obj + 60u, c.r[v0].w[0]);
    g.write32(obj + 56u, c.r[v1].w[0]);
    mmi::mult(c, 0, c.r[v1].w[0], c.r[v0].w[0]);
    c.r[v0].d[0] = c.lo.d[0];
    li(c, a0, 0x00520000u + 31424u);
    li(c, a2, 11u);
    c.r[a3].d[0] = arg3;
    g.cycles(16);
    li(c, a1, static_cast<std::uint32_t>(static_cast<std::int32_t>(c.r[v0].w[0]) >> desp_a1));
    co_await g.invoke(0x00327110u, 0x00325B54u);
    g.write32(obj + 48u, c.r[v0].w[0]);
    c.r[a2].d[0] = arg3;
    li(c, v0, g.read32(c.r[v0].w[0] + 12u));
    c.r[a0].d[0] = objeto;
    c.r[a3].d[0] = 0ull;
    g.cycles(7);
    li(c, a1, static_cast<std::uint32_t>(static_cast<std::int32_t>(c.r[v0].w[0]) >> 11));
    co_await g.invoke(0x003285C0u, 0x00325B70u);
    c.r[v0].d[0] = objeto;
    g.cycles(8);
    co_return c.r[v0].d[0];
}

// destruct_0014C390: a0 = objeto, a1 = indicador. Si objeto es 0 retorna 0. Escribe 0x004BA170 en objeto+8, 0x004BA1A0 en la
// palabra en (objeto+12)+16 y objeto+208 menos esa palabra en +20, y llama por la tabla de la palabra en objeto+8
// (offset 24). Repite con 0x004BA1D0, 0x004BA200 y objeto+160, llama por la tabla de objeto+8 (offset 24, a0 = objeto),
// FUN_00327B30 (a0 = objeto+48, a1 = -1) y FUN_00323F50 (a0 = objeto, a1 = 0). Si a1 no es 0 pone 0x004B99F0 en
// objeto+224 y llama por la tabla de la palabra en (objeto+208)+16 (offset 12). Si el valor de 16 bits con signo de
// a1 es mayor que 0 llama operator_delete_00100400 con objeto. Retorna objeto.
Task destruct_0014C390(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t objeto = c.r[a0].d[0];
    const std::uint64_t indicador = c.r[a1].d[0];
    const std::uint32_t obj = static_cast<std::uint32_t>(objeto);
    std::uint32_t metodo;
    g.cycles(7);
    if (objeto == 0ull) {
        g.cycles(2);
        c.r[v0].d[0] = objeto;
        g.cycles(5);
        co_return c.r[v0].d[0];
    }
    li(c, v0, 0x004C0000u - 24208u);
    li(c, a1, 0x004C0000u - 24160u);
    g.write32(obj + 8u, c.r[v0].w[0]);
    li(c, v1, g.read32(obj + 12u));
    li(c, v0, obj + 208u);
    g.write32(c.r[v1].w[0] + 16u, c.r[a1].w[0]);
    li(c, v1, g.read32(obj + 12u));
    li(c, v0, c.r[v0].w[0] - c.r[v1].w[0]);
    g.write32(c.r[v1].w[0] + 20u, c.r[v0].w[0]);
    metodo = g.read32(c.r[a0].w[0] + 8u);
    metodo = g.read32(metodo + 24u);
    g.cycles(15);
    co_await g.invoke(metodo, 0x0014C3E8u);
    g.cycles(2);
    li(c, v0, 0x004C0000u - 24112u);
    li(c, a1, 0x004C0000u - 24064u);
    g.write32(obj + 8u, c.r[v0].w[0]);
    li(c, v1, g.read32(obj + 12u));
    li(c, v0, obj + 160u);
    g.write32(c.r[v1].w[0] + 16u, c.r[a1].w[0]);
    li(c, v1, g.read32(obj + 12u));
    li(c, v0, c.r[v0].w[0] - c.r[v1].w[0]);
    g.write32(c.r[v1].w[0] + 20u, c.r[v0].w[0]);
    metodo = g.read32(obj + 8u);
    metodo = g.read32(metodo + 24u);
    g.cycles(15);
    c.r[a0].d[0] = objeto;
    co_await g.invoke(metodo, 0x0014C42Cu);
    li(c, a0, obj + 48u);
    g.cycles(3);
    li(c, a1, 0u - 1u);
    co_await g.invoke(0x00327B30u, 0x0014C438u);
    c.r[a0].d[0] = objeto;
    g.cycles(3);
    c.r[a1].d[0] = 0ull;
    co_await g.invoke(0x00323F50u, 0x0014C444u);
    g.cycles(2);
    g.cycles(2);
    if (indicador == 0ull) {
        co_await g.loop(0x0014C470u);
    } else {
        g.cycles(2);
        li(c, a0, obj + 208u);
        co_await g.loop(0x0014C44Cu);
        g.cycles(2);
        if (c.r[a0].d[0] != 0ull) {
            li(c, v0, 0x004C0000u - 26128u);
            g.write32(obj + 224u, c.r[v0].w[0]);
            metodo = g.read32(c.r[a0].w[0] + 16u);
            metodo = g.read32(metodo + 12u);
            g.cycles(7);
            co_await g.invoke(metodo, 0x0014C470u);
        }
    }
    c.r[v0].sd[0] = static_cast<std::int64_t>(static_cast<std::int16_t>(indicador));
    g.cycles(4);
    if (c.r[v0].sd[0] > 0) {
        g.cycles(2);
        c.r[a0].d[0] = objeto;
        co_await g.invoke(0x00100400u, 0x0014C488u);
    }
    g.cycles(2);
    c.r[v0].d[0] = objeto;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_0031DB00: a0 = objeto, a1 = otro objeto. Si la palabra en objeto+112 no es 0 llama por la tabla de su palabra
// en +20 (offset 32). Con el desplazamiento dado por la palabra en objeto+4 (5 bits bajos) desplaza las palabras en
// objeto+128, +132, +136 y +140; las desplazadas de +128 y +132 se suman a las palabras en a1+288 y a1+292, la de
// +136 se suma a (nuevo_80 & 0xFFFF) y la de +140 a los bits 16..31 de nuevo_80; actualiza las dobles palabras en
// objeto+80 y objeto+104 (16 bits bajos de cada suma, mascara 0xFFFFFFFF0000FFFF). Llama FUN_00325650 con a0 = a1,
// a1 = objeto+16, a2 = 96, a3 = 0x13000000, t0 = 0x50000006 y retorna su v0.
Task FUN_0031DB00(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t objeto = c.r[a0].d[0];
    const std::uint64_t otro = c.r[a1].d[0];
    const std::uint32_t obj = static_cast<std::uint32_t>(objeto);
    const std::uint32_t otro32 = static_cast<std::uint32_t>(otro);
    li(c, a0, g.read32(obj + 112u));
    g.cycles(8);
    if (c.r[a0].d[0] != 0ull) {
        std::uint32_t metodo = g.read32(c.r[a0].w[0] + 20u);
        metodo = g.read32(metodo + 32u);
        g.cycles(4);
        co_await g.invoke(metodo, 0x0031DB30u);
    }
    li(c, v0, g.read32(obj + 4u));
    const std::uint32_t desplazamiento = c.r[v0].w[0] & 31u;
    const std::uint64_t mascara_alta = 0xFFFFFFFF00000000ull;
    const std::uint64_t mascara_t1 = 0xFFFFull | mascara_alta;
    const std::uint64_t mascara_16 = 0xFFFFFFFFFFFF0000ull;
    const std::uint32_t palabra_128 = g.read32(obj + 128u);
    const std::uint32_t palabra_132 = g.read32(obj + 132u);
    const std::uint32_t suma_288 = g.read32(otro32 + 288u);
    const std::uint32_t suma_292 = g.read32(otro32 + 292u);
    std::uint64_t doble_80 = ld64(obj + 80u);
    const std::uint32_t palabra_136 = g.read32(obj + 136u);
    const std::uint32_t desp_128 = palabra_128 << desplazamiento;
    const std::uint32_t desp_132 = palabra_132 << desplazamiento;
    std::uint64_t doble_104 = ld64(obj + 104u);
    const std::uint32_t palabra_140 = g.read32(obj + 140u);
    const std::uint32_t bajo_a = (desp_128 + suma_288) & 65535u;
    const std::uint32_t suma_b = desp_132 + suma_292;
    const std::uint64_t alto_b = static_cast<std::uint64_t>(suma_b & 65535u) << 16;
    doble_80 = (doble_80 & mascara_16) | bajo_a;
    const std::uint64_t nuevo_80 = (doble_80 & mascara_t1) | alto_b;
    const std::uint32_t desp_136 = palabra_136 << desplazamiento;
    const std::uint32_t desp_140 = palabra_140 << desplazamiento;
    st64(obj + 80u, nuevo_80);
    const std::uint32_t bajo_c = static_cast<std::uint32_t>((nuevo_80 & 65535ull) + word(desp_136)) & 65535u;
    const std::uint64_t medio_80 = (nuevo_80 << 32) >> 48;
    const std::uint32_t suma_d = static_cast<std::uint32_t>(medio_80 + word(desp_140));
    doble_104 = (doble_104 & mascara_16) | bajo_c;
    const std::uint64_t alto_d = static_cast<std::uint64_t>(suma_d & 65535u) << 16;
    st64(obj + 104u, (doble_104 & mascara_t1) | alto_d);
    c.r[a0].d[0] = otro;
    li(c, a1, obj + 16u);
    c.r[t1].d[0] = mascara_t1;
    c.r[t2].d[0] = alto_b;
    c.r[t3].d[0] = doble_80;
    c.r[v1].d[0] = alto_d;
    li(c, a2, 96u);
    c.r[a3].sd[0] = static_cast<std::int32_t>(0x13000000u);
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x50000000u);
    g.cycles(56);
    c.r[t0].d[0] = c.r[v0].d[0] | 6ull;
    co_await g.invoke(0x00325650u, 0x0031DC10u);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_0031E710: a0 = objeto, a1 = puntero a datos. Si la palabra en objeto+44 no es cero llama FUN_003175E0, la
// tabla de objeto+4 (offset 20), FUN_003247B0, FUN_003211D0 (a0 = 0x00520000+30672) y display_clear_vram_003250B0.
// Copia datos de a1 a objeto+288..332, llama FUN_00104340, FUN_00321240, FUN_003247F0, la tabla de objeto+4
// (offset 16) y FUN_00317330; marca bytes en +324 de la palabra en objeto+44 y en objeto+36, llama FUN_00317640 y
// marca un byte en +36 del puntero global. Retorna 1.
Task FUN_0031E710(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t metodo = c.r[t9].w[0];
    std::uint64_t param_a1 = c.r[s0].d[0];
    std::uint64_t objeto = c.r[s1].d[0];
    objeto = c.r[a0].d[0];
    li(c, v0, g.read32((c.r[a0].w[0] + 44u)));
    g.cycles(8);
    { const bool t = c.r[v0].d[0] == 0ull; param_a1 = c.r[a1].d[0];
        if (!t) {
            g.cycles(2);
            { co_await g.invoke(0x003175E0u, 0x0031E738u); }
            metodo = g.read32((static_cast<std::uint32_t>(objeto) + 4u));
            metodo = g.read32((metodo + 20u));
            g.cycles(4);
            { const std::uint32_t t = metodo; c.r[a0].d[0] = objeto; co_await g.invoke(t, 0x0031E748u); }
            g.cycles(2);
            { co_await g.invoke(0x003247B0u, 0x0031E750u); }
            c.r[a0].sd[0] = static_cast<std::int32_t>(0x00520000u);
            g.cycles(3);
            { li(c, a0, c.r[a0].w[0] + 30672u); co_await g.invoke(0x003211D0u, 0x0031E75Cu); }
            g.cycles(2);
            { co_await g.invoke(0x003250B0u, 0x0031E764u); }
        }
    }
    c.r[a3].d[0] = ld64((static_cast<std::uint32_t>(param_a1)));
    c.r[a2].d[0] = ld64((static_cast<std::uint32_t>(param_a1) + 8u));
    li(c, v1, g.read32((static_cast<std::uint32_t>(param_a1) + 24u)));
    li(c, v0, g.read32((static_cast<std::uint32_t>(param_a1) + 28u)));
    li(c, a0, g.read32((static_cast<std::uint32_t>(param_a1) + 16u)));
    li(c, a1, g.read32((static_cast<std::uint32_t>(param_a1) + 20u)));
    st64((static_cast<std::uint32_t>(objeto) + 288u), c.r[a3].d[0]);
    st64((static_cast<std::uint32_t>(objeto) + 296u), c.r[a2].d[0]);
    c.r[a2].d[0] = c.r[v1].d[0] << 48;
    g.write32((static_cast<std::uint32_t>(objeto) + 312u), c.r[v1].w[0]);
    c.r[a3].d[0] = c.r[v0].d[0] << 48;
    g.write32((static_cast<std::uint32_t>(objeto) + 316u), c.r[v0].w[0]);
    li(c, t1, g.read32((static_cast<std::uint32_t>(param_a1) + 32u)));
    c.r[a2].d[0] = static_cast<std::uint64_t>(c.r[a2].sd[0] >> 48);
    li(c, t0, g.read32((static_cast<std::uint32_t>(param_a1) + 36u)));
    c.r[a3].d[0] = static_cast<std::uint64_t>(c.r[a3].sd[0] >> 48);
    li(c, v1, g.read32((static_cast<std::uint32_t>(param_a1) + 40u)));
    li(c, v0, g.read32((static_cast<std::uint32_t>(param_a1) + 44u)));
    g.write32((static_cast<std::uint32_t>(objeto) + 304u), c.r[a0].w[0]);
    g.write32((static_cast<std::uint32_t>(objeto) + 308u), c.r[a1].w[0]);
    c.r[a0].d[0] = c.r[a0].d[0] << 48;
    c.r[a1].d[0] = c.r[a1].d[0] << 48;
    c.r[a0].d[0] = static_cast<std::uint64_t>(c.r[a0].sd[0] >> 48);
    c.r[a1].d[0] = static_cast<std::uint64_t>(c.r[a1].sd[0] >> 48);
    g.write32((static_cast<std::uint32_t>(objeto) + 320u), c.r[t1].w[0]);
    g.write32((static_cast<std::uint32_t>(objeto) + 324u), c.r[t0].w[0]);
    g.write32((static_cast<std::uint32_t>(objeto) + 328u), c.r[v1].w[0]);
    g.cycles(29);
    { g.write32((static_cast<std::uint32_t>(objeto) + 332u), c.r[v0].w[0]); co_await g.invoke(0x00104340u, 0x0031E7D8u); }
    c.r[a0].sd[0] = static_cast<std::int32_t>(0x00520000u);
    g.cycles(3);
    { li(c, a0, c.r[a0].w[0] + 30672u); co_await g.invoke(0x00321240u, 0x0031E7E4u); }
    g.cycles(2);
    { co_await g.invoke(0x003247F0u, 0x0031E7ECu); }
    metodo = g.read32((static_cast<std::uint32_t>(objeto) + 4u));
    metodo = g.read32((metodo + 16u));
    g.cycles(4);
    { const std::uint32_t t = metodo; c.r[a0].d[0] = objeto; co_await g.invoke(t, 0x0031E7FCu); }
    c.r[a0].d[0] = objeto;
    g.cycles(3);
    { c.r[a1].d[0] = param_a1; co_await g.invoke(0x00317330u, 0x0031E808u); }
    li(c, v0, g.read32((static_cast<std::uint32_t>(objeto) + 44u)));
    li(c, v1, 1u);
    li(c, a0, static_cast<std::uint32_t>(param_a1) + 8u);
    g.write8((c.r[v0].w[0] + 324u), static_cast<std::uint8_t>(c.r[v1].w[0]));
    g.cycles(6);
    { g.write8((static_cast<std::uint32_t>(objeto) + 36u), static_cast<std::uint8_t>(c.r[v1].w[0])); co_await g.invoke(0x00317640u, 0x0031E820u); }
    li(c, v1, g.read32((c.r[gp].w[0] - 28696u)));
    li(c, v0, 1u);
    g.write8((c.r[v1].w[0] + 36u), static_cast<std::uint8_t>(c.r[v0].w[0]));
    g.cycles(8);
    { co_return c.r[v0].d[0]; }
}

// FUN_0031A290: a0 = objeto, a1/a2/a3 = tres argumentos. Llama FUN_00319020 con los argumentos entrantes, escribe
// 0x004D0000 - 16336 en objeto+144, objeto+208+4 en objeto+208 y llama FUN_00321E50 (a1 = 3, a2 = 0). Escribe 0 en
// objeto+236. Tres veces seguidas llama operator_new_00100590 (a0 = 28); si devuelve un valor distinto de 0 escribe
// nodo+4 en la palabra del nodo y llama FUN_00321E50 (a1 = a1, a2 y a3 entrantes en ese orden, a2 = 0). Luego lee la
// palabra en objeto+208, lee la palabra en +16 de ella y llama FUN_00321C40 con a1 = nodo. Retorna el objeto.
Task FUN_0031A290(Guest &g) {
    Cpu &c = *g.c;
    static constexpr std::uint32_t kRetNuevo[3] = {0x0031A2F0u, 0x0031A310u, 0x0031A330u};
    static constexpr std::uint32_t kRetInicio[3] = {0x0031A364u, 0x0031A380u, 0x0031A39Cu};
    static constexpr std::uint32_t kLoop[3] = {0x0031A2FCu, 0x0031A31Cu, 0x0031A33Cu};
    static constexpr std::uint32_t kRetEnlace[3] = {0x0031A308u, 0x0031A328u, 0x0031A348u};
    const std::uint64_t objeto = c.r[a0].d[0];
    const std::uint64_t fuente[3] = {c.r[a1].d[0], c.r[a2].d[0], c.r[a3].d[0]};
    const std::uint32_t obj = static_cast<std::uint32_t>(objeto);
    g.cycles(12);
    co_await g.invoke(0x00319020u, 0x0031A2C0u);
    li(c, v1, 0x004D0000u - 16336u);
    li(c, v0, obj + 208u);
    li(c, a0, c.r[v0].w[0] + 4u);
    g.write32(obj + 144u, c.r[v1].w[0]);
    li(c, a1, 3u);
    g.write32(obj + 208u, c.r[a0].w[0]);
    g.cycles(9);
    c.r[a2].d[0] = 0ull;
    co_await g.invoke(0x00321E50u, 0x0031A2E4u);
    std::uint64_t nodo = 0ull;
    for (int i = 0; i < 3; ++i) {
        if (i == 0) {
            li(c, a0, 28u);
            g.cycles(3);
            g.write32(obj + 236u, 0u);
        } else {
            g.cycles(2);
            li(c, a0, 28u);
        }
        co_await g.invoke(0x00100590u, kRetNuevo[i]);
        g.cycles(2);
        const bool con_nodo = c.r[v0].d[0] != 0ull;
        nodo = c.r[v0].d[0];
        if (con_nodo) {
            li(c, a0, static_cast<std::uint32_t>(nodo) + 4u);
            c.r[a1].d[0] = fuente[i];
            g.write32(static_cast<std::uint32_t>(nodo), c.r[a0].w[0]);
            g.cycles(5);
            c.r[a2].d[0] = 0ull;
            co_await g.invoke(0x00321E50u, kRetInicio[i]);
            g.cycles(2);
            li(c, a0, g.read32(obj + 208u));
            co_await g.loop(kLoop[i]);
        } else {
            li(c, a0, g.read32(obj + 208u));
            g.cycles(1);
        }
        li(c, a2, g.read32(c.r[a0].w[0] + 16u));
        g.cycles(3);
        c.r[a1].d[0] = nodo;
        co_await g.invoke(0x00321C40u, kRetEnlace[i]);
    }
    g.cycles(2);
    c.r[v0].d[0] = objeto;
    g.cycles(8);
    co_return c.r[v0].d[0];
}

// FUN_001496E0: a0 = objeto, a1 = arg1. Si arg1 (16 bits con signo) no es 0 escribe objeto+184 en objeto+12 y llama
// FUN_0013EF40 con a0 = objeto+184. Llama FUN_00323FA0 con a0 = objeto. Escribe 0x004C0000 - 24112 en objeto+8, en la
// palabra en objeto+12 escribe en +16 el valor 0x004C0000 - 24064 y en +20 el valor (objeto+160 - palabra en
// objeto+12),
// escribe en objeto+32, +36 y +40 el valor 0 y en objeto+44 el valor 0x3F800000 y llama FUN_00327B90 (a0 = objeto+48).
// Luego escribe 0 en objeto+144, 0x004C0000 - 24976 en objeto+8, 0x004C0000 - 24928 en (objeto+12)+16, objeto+180
// menos la palabra en (objeto+12)+20, luego 0x004C0000 - 24880 en objeto+8, 0x004C0000 - 24828 en (objeto+12)+16 y
// objeto+184 menos la palabra en (objeto+12)+20; escribe en objeto+160, +164 y +172 el valor 0, en +176 el valor 0x3F800000 y en objeto+180 el valor 0.
// Retorna el objeto.
Task FUN_001496E0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t arg1 = c.r[a1].d[0];
    c.r[v0].d[0] = arg1 << 48;
    c.r[v0].d[0] = static_cast<std::uint64_t>(c.r[v0].sd[0] >> 48);
    g.cycles(12);
    const bool arg1_no_nulo = c.r[v0].d[0] != 0ull;
    const std::uint64_t objeto = c.r[a0].d[0];
    const std::uint32_t obj = static_cast<std::uint32_t>(objeto);
    if (arg1_no_nulo) {
        li(c, a0, obj + 184u);
        g.cycles(3);
        g.write32(obj + 12u, c.r[a0].w[0]);
        co_await g.invoke(0x0013EF40u, 0x001497F4u);
        g.cycles(2);
        co_await g.loop(0x00149714u);
    } else {
        g.cycles(1);
    }
    g.cycles(4);
    c.r[a0].d[0] = objeto;
    co_await g.invoke(0x00323FA0u, 0x00149724u);
    li(c, v0, 0x004C0000u - 24112u);
    li(c, a2, 0x004C0000u - 24064u);
    g.write32(obj + 8u, c.r[v0].w[0]);
    li(c, v1, obj + 160u);
    li(c, a1, g.read32(obj + 12u));
    li(c, v0, 0x3F800000u);
    li(c, a0, obj + 48u);
    g.write32(c.r[a1].w[0] + 16u, c.r[a2].w[0]);
    li(c, a1, g.read32(obj + 12u));
    li(c, v1, c.r[v1].w[0] - c.r[a1].w[0]);
    g.write32(c.r[a1].w[0] + 20u, c.r[v1].w[0]);
    g.write32(obj + 32u, 0u);
    g.write32(obj + 36u, 0u);
    g.write32(obj + 40u, 0u);
    g.cycles(18);
    g.write32(obj + 44u, c.r[v0].w[0]);
    co_await g.invoke(0x00327B90u, 0x0014976Cu);
    g.write32(obj + 144u, 0u);
    li(c, v0, 0x004C0000u - 24976u);
    g.write32(obj + 8u, c.r[v0].w[0]);
    li(c, t0, g.read32(obj + 12u));
    li(c, t1, 0x004C0000u - 24928u);
    li(c, a3, obj + 180u);
    li(c, a2, 0x3F800000u);
    li(c, a0, 0x004C0000u - 24880u);
    li(c, a1, 0x004C0000u - 24828u);
    li(c, v1, obj + 184u);
    c.r[v0].d[0] = objeto;
    g.write32(c.r[t0].w[0] + 16u, c.r[t1].w[0]);
    li(c, t0, g.read32(obj + 12u));
    li(c, a3, c.r[a3].w[0] - c.r[t0].w[0]);
    g.write32(c.r[t0].w[0] + 20u, c.r[a3].w[0]);
    g.write32(obj + 160u, 0u);
    g.write32(obj + 164u, 0u);
    g.write32(obj + 172u, 0u);
    g.write32(obj + 176u, c.r[a2].w[0]);
    g.write32(obj + 8u, c.r[a0].w[0]);
    li(c, a0, g.read32(obj + 12u));
    g.write32(c.r[a0].w[0] + 16u, c.r[a1].w[0]);
    li(c, a0, g.read32(obj + 12u));
    li(c, v1, c.r[v1].w[0] - c.r[a0].w[0]);
    g.write32(c.r[a0].w[0] + 20u, c.r[v1].w[0]);
    g.cycles(31);
    g.write32(obj + 180u, 0u);
    g.cycles(8);
    co_return c.r[v0].d[0];
}

// construct_00325260: a0 = objeto. Llama FUN_003257C0, escribe 0x004D0000 - 14464 en objeto+52 y llama FUN_00327F40 con
// a0 = objeto+64 y con a0 = objeto+112. Llama FUN_00328070 (a0 = objeto+160, a1 = a2 = a3 = t0 = 0). Escribe en
// sp+60..63
// el byte 128 y en sp+32, +36, +40 y +44 el valor 0 y llama FUN_0031E310 (a0 = objeto+208, a1 = sp+32, a2 = sp+60).
// Escribe en objeto+288, +292, +304..+316 el valor 0 y en objeto+320..323 el byte 0 (objeto+324 el byte 1). Llama
// FUN_00327E60, FUN_00327E20 y FUN_00327DF0 con a0 = objeto+64; FUN_0031E220 (a0 = objeto+208, a1 = objeto+320);
// FUN_00327E60, FUN_00327E20 y FUN_00327DF0 con a0 = objeto+112. Retorna el objeto.
Task construct_00325260(Guest &g) {
    Cpu &c = *g.c;
    g.cycles(5);
    const std::uint64_t objeto = c.r[a0].d[0];
    const std::uint32_t obj = static_cast<std::uint32_t>(objeto);
    co_await g.invoke(0x003257C0u, 0x00325274u);
    li(c, a0, obj + 64u);
    li(c, v0, 0x004D0000u - 14464u);
    g.cycles(5);
    g.write32(obj + 52u, c.r[v0].w[0]);
    co_await g.invoke(0x00327F40u, 0x00325288u);
    g.cycles(2);
    li(c, a0, obj + 112u);
    co_await g.invoke(0x00327F40u, 0x00325290u);
    li(c, a0, obj + 160u);
    c.r[a1].d[0] = 0ull;
    c.r[a2].d[0] = 0ull;
    c.r[a3].d[0] = 0ull;
    g.cycles(6);
    c.r[t0].d[0] = 0ull;
    co_await g.invoke(0x00328070u, 0x003252A8u);
    li(c, v0, 128u);
    li(c, a0, obj + 208u);
    g.write8(c.r[sp].w[0] + 60u, static_cast<std::uint8_t>(c.r[v0].w[0]));
    li(c, a1, c.r[sp].w[0] + 32u);
    g.write8(c.r[sp].w[0] + 61u, static_cast<std::uint8_t>(c.r[v0].w[0]));
    li(c, a2, c.r[sp].w[0] + 60u);
    g.write8(c.r[sp].w[0] + 62u, static_cast<std::uint8_t>(c.r[v0].w[0]));
    c.r[a3].d[0] = 0ull;
    g.write8(c.r[sp].w[0] + 63u, static_cast<std::uint8_t>(c.r[v0].w[0]));
    g.write32(c.r[sp].w[0] + 32u, 0u);
    g.write32(c.r[sp].w[0] + 36u, 0u);
    g.write32(c.r[sp].w[0] + 40u, 0u);
    g.cycles(14);
    g.write32(c.r[sp].w[0] + 44u, 0u);
    co_await g.invoke(0x0031E310u, 0x003252E0u);
    li(c, a1, 1u);
    li(c, a0, obj + 64u);
    c.r[a2].d[0] = c.r[a1].d[0];
    c.r[a3].d[0] = 0ull;
    c.r[t0].d[0] = 0ull;
    g.write8(obj + 324u, static_cast<std::uint8_t>(c.r[a1].w[0]));
    g.write32(obj + 288u, 0u);
    g.write32(obj + 292u, 0u);
    g.write32(obj + 304u, 0u);
    g.write32(obj + 308u, 0u);
    g.write32(obj + 312u, 0u);
    g.write32(obj + 316u, 0u);
    g.write8(obj + 320u, 0u);
    g.write8(obj + 321u, 0u);
    g.write8(obj + 322u, 0u);
    g.cycles(17);
    g.write8(obj + 323u, 0u);
    co_await g.invoke(0x00327E60u, 0x00325324u);
    li(c, a0, obj + 64u);
    c.r[a1].d[0] = 0ull;
    g.cycles(4);
    c.r[a2].d[0] = 0ull;
    co_await g.invoke(0x00327E20u, 0x00325334u);
    li(c, a1, 1u);
    li(c, a0, obj + 64u);
    g.cycles(4);
    c.r[a2].d[0] = c.r[a1].d[0];
    co_await g.invoke(0x00327DF0u, 0x00325344u);
    li(c, a0, obj + 208u);
    g.cycles(3);
    li(c, a1, obj + 320u);
    co_await g.invoke(0x0031E220u, 0x00325350u);
    li(c, a1, 1u);
    li(c, a0, obj + 112u);
    li(c, a2, 5u);
    li(c, a3, 128u);
    g.cycles(6);
    c.r[t0].d[0] = c.r[a1].d[0];
    co_await g.invoke(0x00327E60u, 0x00325368u);
    li(c, a0, obj + 112u);
    c.r[a1].d[0] = 0ull;
    g.cycles(4);
    c.r[a2].d[0] = 0ull;
    co_await g.invoke(0x00327E20u, 0x00325378u);
    li(c, a0, obj + 112u);
    li(c, a1, 1u);
    g.cycles(4);
    li(c, a2, 2u);
    co_await g.invoke(0x00327DF0u, 0x00325388u);
    c.r[v0].d[0] = objeto;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// lote l146.

// Convierte a float (cvt.s.w) el valor de 16 bits ya cargado en v0 y lo deja en f0 (rama de sumar el valor si
// es negativo incluida); mismos ciclos que el original (3 si v0 >= 0, 7 si no). Usado por FUN_0015B0E0.
static void convertir_s16_0015B0E0(Guest &g) {
    Cpu &c = *g.c;
    if (c.r[v0].sd[0] >= 0) {
        c.f[0] = c.r[v0].w[0];
        g.cycles(3);
        c.f[0] = fp::cvt_s_w(c.f[0]);
    } else {
        li(c, v1, c.r[v0].w[0] >> 1);
        c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
        c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
        c.f[0] = c.r[v1].w[0];
        c.f[0] = fp::cvt_s_w(c.f[0]);
        c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[0]);
        g.cycles(7);
    }
}

// FUN_0032E880: a0 = objeto, a1 = arg1, a2 = destino. Guarda a2 (o 0x00520000 + 30064 si es 0) en objeto+676 y
// llama a FUN_002B7520 con la palabra en objeto+676 (a1 = objeto+32 o 0 si objeto es 0). Si arg1 es 0 llama a
// get_game_001363C0 y usa la palabra en v0+12. Con la palabra en objeto+4 igual a 2, 1 o 0 llama a FUN_003219E0
// (a1 = 0, 2 o 1) con la palabra en arg1+208 y a FUN_00321C40 (a2 = palabra en (palabra en v0)+16, a1 = objeto+32
// o 0). Escribe 0 en el byte en objeto+8 y 1 en la palabra en objeto+0. Retorna v0 de la ultima llamada
// (FUN_002B7520 o get_game_001363C0 si no hubo otras).
Task FUN_0032E880(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t objeto = c.r[a0].d[0];
    const std::uint32_t objeto32 = c.r[a0].w[0];
    g.cycles(8);
    std::uint64_t arg1 = c.r[a1].d[0];
    if (c.r[a2].d[0] == 0ull) {
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x00520000u);
        li(c, v0, c.r[v0].w[0] + 30064u);
        g.cycles(4);
        g.write32((objeto32 + 676u), c.r[v0].w[0]);
        co_await g.loop(0x0032E8A4u);
    } else {
        g.write32((objeto32 + 676u), c.r[a2].w[0]);
        g.cycles(1);
    }
    g.cycles(2);
    c.r[a1].d[0] = objeto;
    if (objeto != 0ull) {
        li(c, a1, objeto32 + 32u);
        g.cycles(1);
    }
    g.cycles(2);
    { li(c, a0, g.read32((objeto32 + 676u))); co_await g.invoke(0x002B7520u, 0x0032E8B8u); }
    g.cycles(2);
    if (arg1 == 0ull) {
        g.cycles(2);
        co_await g.invoke(0x001363C0u, 0x0032E99Cu);
        g.cycles(2);
        arg1 = word(g.read32((c.r[v0].w[0] + 12u)));
        co_await g.loop(0x0032E8C0u);
    }
    li(c, a0, g.read32((objeto32 + 4u)));
    li(c, v1, 2u);
    g.cycles(4);
    // Parametros de las llamadas a FUN_003219E0 / FUN_00321C40 segun la palabra en objeto+4.
    std::uint32_t valor_a1 = 0u;
    std::uint32_t retorno_a = 0x0032E964u;
    std::uint32_t retorno_b = 0x0032E974u;
    bool ciclos_dos_despues = false;
    if (c.r[a0].d[0] != c.r[v1].d[0]) {
        li(c, v1, 1u);
        g.cycles(3);
        if (c.r[a0].d[0] != c.r[v1].d[0]) {
            g.cycles(2);
            if (c.r[a0].d[0] != 0ull) {
                g.cycles(2);
                g.write8((objeto32 + 8u), static_cast<std::uint8_t>(0u));
                li(c, v1, 1u);
                g.cycles(3);
                g.write32((objeto32), c.r[v1].w[0]);
                g.cycles(6);
                { co_return c.r[v0].d[0]; }
            }
            g.cycles(2);
            valor_a1 = 1u;
            retorno_a = 0x0032E904u;
            retorno_b = 0x0032E914u;
        } else {
            g.cycles(2);
            valor_a1 = 2u;
            retorno_a = 0x0032E934u;
            retorno_b = 0x0032E944u;
        }
        ciclos_dos_despues = true;
    } else {
        g.cycles(2);
    }
    std::uint64_t objeto_32 = objeto;
    if (objeto != 0ull) {
        objeto_32 = word(objeto32 + 32u);
        g.cycles(1);
    }
    li(c, a0, g.read32((static_cast<std::uint32_t>(arg1) + 208u)));
    g.cycles(3);
    { li(c, a1, valor_a1); co_await g.invoke(0x003219E0u, retorno_a); }
    li(c, a0, g.read32((c.r[v0].w[0])));
    li(c, a2, g.read32((c.r[a0].w[0] + 16u)));
    g.cycles(4);
    { c.r[a1].d[0] = objeto_32; co_await g.invoke(0x00321C40u, retorno_b); }
    if (ciclos_dos_despues) {
        g.cycles(2);
    }
    g.write8((objeto32 + 8u), static_cast<std::uint8_t>(0u));
    g.cycles(1);
    li(c, v1, 1u);
    g.cycles(3);
    g.write32((objeto32), c.r[v1].w[0]);
    g.cycles(6);
    { co_return c.r[v0].d[0]; }
}

// FUN_0014A380: a0 = objeto, a1 = indicador (16 bits con signo). Si el indicador no es 0 llama FUN_0013EF40 con
// objeto+192 guardado en objeto+12; luego FUN_00323FA0, reescribe las tablas de metodos y los campos del objeto y
// llama FUN_00327B90 (objeto+48). Retorna el objeto.
Task FUN_0014A380(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t indicador = c.r[a1].d[0];
    c.r[v0].d[0] = indicador << 48;
    c.r[v0].d[0] = static_cast<std::uint64_t>(c.r[v0].sd[0] >> 48);
    g.cycles(12);
    const std::uint64_t objeto = c.r[a0].d[0];
    const std::uint32_t obj = static_cast<std::uint32_t>(objeto);
    if (c.r[v0].d[0] != 0ull) {
        li(c, a0, obj + 192u);
        g.cycles(3);
        g.write32((obj + 12u), c.r[a0].w[0]);
        co_await g.invoke(0x0013EF40u, 0x0014A49Cu);
        g.cycles(2);
        co_await g.loop(0x0014A3B4u);
    } else {
        g.cycles(1);
    }
    g.cycles(4);
    c.r[a0].d[0] = objeto;
    co_await g.invoke(0x00323FA0u, 0x0014A3C4u);
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x004C0000u);
    c.r[a2].sd[0] = static_cast<std::int32_t>(0x004C0000u);
    li(c, v0, c.r[v0].w[0] - 24112u);
    li(c, a2, c.r[a2].w[0] - 24064u);
    g.write32((obj + 8u), c.r[v0].w[0]);
    li(c, v1, obj + 160u);
    li(c, a1, g.read32((obj + 12u)));
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x3F800000u);
    li(c, a0, obj + 48u);
    g.write32((c.r[a1].w[0] + 16u), c.r[a2].w[0]);
    li(c, a1, g.read32((obj + 12u)));
    li(c, v1, c.r[v1].w[0] - c.r[a1].w[0]);
    g.write32((c.r[a1].w[0] + 20u), c.r[v1].w[0]);
    g.write32((obj + 32u), 0u);
    g.write32((obj + 36u), 0u);
    g.write32((obj + 40u), 0u);
    g.cycles(18);
    g.write32((obj + 44u), c.r[v0].w[0]);
    co_await g.invoke(0x00327B90u, 0x0014A40Cu);
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x004C0000u);
    c.r[t1].sd[0] = static_cast<std::int32_t>(0x004C0000u);
    g.write32((obj + 144u), 0u);
    li(c, v0, c.r[v0].w[0] - 24976u);
    g.write32((obj + 8u), c.r[v0].w[0]);
    c.r[a0].sd[0] = static_cast<std::int32_t>(0x004C0000u);
    li(c, t0, g.read32((obj + 12u)));
    li(c, t1, c.r[t1].w[0] - 24928u);
    c.r[a1].sd[0] = static_cast<std::int32_t>(0x004C0000u);
    li(c, a3, obj + 180u);
    c.r[a2].sd[0] = static_cast<std::int32_t>(0x3F800000u);
    li(c, a0, c.r[a0].w[0] - 24784u);
    g.cycles(12);
    li(c, a1, c.r[a1].w[0] - 24732u);
    li(c, v1, obj + 192u);
    c.r[v0].d[0] = objeto;
    g.write32((c.r[t0].w[0] + 16u), c.r[t1].w[0]);
    li(c, t0, g.read32((obj + 12u)));
    li(c, a3, c.r[a3].w[0] - c.r[t0].w[0]);
    g.write32((c.r[t0].w[0] + 20u), c.r[a3].w[0]);
    g.write32((obj + 160u), 0u);
    g.write32((obj + 164u), 0u);
    g.write32((obj + 172u), 0u);
    g.write32((obj + 176u), c.r[a2].w[0]);
    g.write32((obj + 8u), c.r[a0].w[0]);
    li(c, a0, g.read32((obj + 12u)));
    g.write32((c.r[a0].w[0] + 16u), c.r[a1].w[0]);
    li(c, a0, g.read32((obj + 12u)));
    li(c, v1, c.r[v1].w[0] - c.r[a0].w[0]);
    g.write32((c.r[a0].w[0] + 20u), c.r[v1].w[0]);
    g.write32((obj + 180u), 0u);
    g.write32((obj + 184u), 0u);
    g.cycles(21);
    g.write32((obj + 188u), 0u);
    g.cycles(8);
    co_return c.r[v0].d[0];
}

// FUN_0014AD90: a0 = objeto, a1 = arg1. Si arg1 (16 bits con signo) no es 0 escribe objeto+272 en la palabra en
// objeto+12 y llama a FUN_0013EF40. Llama a FUN_00323FA0, escribe en la palabra en objeto+8 y en la palabra en
// (palabra en objeto+12)+16 y +20 direcciones de tablas, llama a FUN_00327B90 y a FUN_0031E310 con un bloque
// de pila (sp+64, sp+92), vuelve a escribir en objeto+8, +168, +172, +256, +260, +264 y +268 y retorna objeto.
Task FUN_0014AD90(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t arg1 = c.r[a1].d[0];
    c.r[v0].d[0] = arg1 << 48;
    c.r[v0].d[0] = static_cast<std::uint64_t>(c.r[v0].sd[0] >> 48);
    g.cycles(10);
    const std::uint64_t objeto = c.r[a0].d[0];
    if (c.r[v0].d[0] != 0ull) {
        li(c, a0, static_cast<std::uint32_t>(objeto) + 272u);
        g.cycles(3);
        { g.write32((static_cast<std::uint32_t>(objeto) + 12u), c.r[a0].w[0]); co_await g.invoke(0x0013EF40u, 0x0014AEB4u); }
        g.cycles(2);
        co_await g.loop(0x0014ADBCu);
    } else {
        g.cycles(1);
    }
    g.cycles(2);
    { c.r[a0].d[0] = objeto; co_await g.invoke(0x00323FA0u, 0x0014ADC4u); }
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x004C0000u);
    c.r[a2].sd[0] = static_cast<std::int32_t>(0x004C0000u);
    li(c, v0, c.r[v0].w[0] - 24112u);
    li(c, a2, c.r[a2].w[0] - 24064u);
    g.write32((static_cast<std::uint32_t>(objeto) + 8u), c.r[v0].w[0]);
    li(c, v1, static_cast<std::uint32_t>(objeto) + 160u);
    li(c, a1, g.read32((static_cast<std::uint32_t>(objeto) + 12u)));
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x3F800000u);
    li(c, a0, static_cast<std::uint32_t>(objeto) + 48u);
    g.write32((c.r[a1].w[0] + 16u), c.r[a2].w[0]);
    li(c, a1, g.read32((static_cast<std::uint32_t>(objeto) + 12u)));
    li(c, v1, c.r[v1].w[0] - c.r[a1].w[0]);
    g.write32((c.r[a1].w[0] + 20u), c.r[v1].w[0]);
    g.write32((static_cast<std::uint32_t>(objeto) + 32u), 0u);
    g.write32((static_cast<std::uint32_t>(objeto) + 36u), 0u);
    g.write32((static_cast<std::uint32_t>(objeto) + 40u), 0u);
    g.cycles(18);
    { g.write32((static_cast<std::uint32_t>(objeto) + 44u), c.r[v0].w[0]); co_await g.invoke(0x00327B90u, 0x0014AE0Cu); }
    g.write32((static_cast<std::uint32_t>(objeto) + 144u), 0u);
    li(c, v0, 128u);
    g.write8((c.r[sp].w[0] + 92u), static_cast<std::uint8_t>(c.r[v0].w[0]));
    li(c, a0, static_cast<std::uint32_t>(objeto) + 160u);
    g.write8((c.r[sp].w[0] + 93u), static_cast<std::uint8_t>(c.r[v0].w[0]));
    li(c, a1, c.r[sp].w[0] + 64u);
    g.write8((c.r[sp].w[0] + 94u), static_cast<std::uint8_t>(c.r[v0].w[0]));
    li(c, a2, c.r[sp].w[0] + 92u);
    g.write8((c.r[sp].w[0] + 95u), static_cast<std::uint8_t>(c.r[v0].w[0]));
    c.r[a3].d[0] = 0ull;
    g.write32((c.r[sp].w[0] + 64u), 0u);
    g.write32((c.r[sp].w[0] + 68u), 0u);
    g.write32((c.r[sp].w[0] + 72u), 0u);
    g.cycles(15);
    { g.write32((c.r[sp].w[0] + 76u), 0u); co_await g.invoke(0x0031E310u, 0x0014AE48u); }
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x004C0000u);
    c.r[t0].sd[0] = static_cast<std::int32_t>(0x004C0000u);
    li(c, v0, c.r[v0].w[0] - 24688u);
    c.r[a2].sd[0] = static_cast<std::int32_t>(0x004C0000u);
    g.write32((static_cast<std::uint32_t>(objeto) + 8u), c.r[v0].w[0]);
    c.r[a1].sd[0] = static_cast<std::int32_t>(0x004C0000u);
    li(c, a3, g.read32((static_cast<std::uint32_t>(objeto) + 12u)));
    li(c, t0, c.r[t0].w[0] - 24572u);
    li(c, a2, c.r[a2].w[0] - 24640u);
    li(c, a1, c.r[a1].w[0] - 24620u);
    li(c, a0, static_cast<std::uint32_t>(objeto) + 272u);
    c.r[v1].sd[0] = static_cast<std::int32_t>(0x3F800000u);
    c.r[v0].d[0] = objeto;
    g.write32((c.r[a3].w[0] + 16u), c.r[t0].w[0]);
    g.write32((static_cast<std::uint32_t>(objeto) + 168u), c.r[a2].w[0]);
    g.write32((static_cast<std::uint32_t>(objeto) + 172u), c.r[a1].w[0]);
    li(c, a1, g.read32((static_cast<std::uint32_t>(objeto) + 12u)));
    li(c, a0, c.r[a0].w[0] - c.r[a1].w[0]);
    g.write32((c.r[a1].w[0] + 20u), c.r[a0].w[0]);
    g.write32((static_cast<std::uint32_t>(objeto) + 256u), 0u);
    g.write32((static_cast<std::uint32_t>(objeto) + 260u), 0u);
    g.write32((static_cast<std::uint32_t>(objeto) + 264u), 0u);
    g.cycles(24);
    g.write32((static_cast<std::uint32_t>(objeto) + 268u), c.r[v1].w[0]);
    g.cycles(6);
    { co_return c.r[v0].d[0]; }
}

// FUN_0014F760: a0 = objeto, a1 = valor, a2 = palabra a guardar en objeto+876 (si es 0 guarda 0x00520000 + 30064).
// Llama FUN_002B7520 con la palabra de objeto+876; si a1 es 0 lo reemplaza por la palabra de get_game_001363C0+12.
// Segun la palabra en +4 de la palabra de objeto+256 (2, 1 o 0) llama FUN_003219E0 con 0, 2 o 1 sobre la palabra de
// a1+208 y luego FUN_00321C40 con (objeto+288 si objeto != 0). Termina con FUN_00150640 y retorna su v0.
Task FUN_0014F760(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t objeto = c.r[a0].d[0];
    const std::uint32_t obj = static_cast<std::uint32_t>(objeto);
    g.cycles(8);
    std::uint64_t valor = c.r[a1].d[0];
    if (c.r[a2].d[0] != 0ull) {
        g.cycles(2);
        g.write32((obj + 876u), c.r[a2].w[0]);
    } else {
        c.r[a2].sd[0] = static_cast<std::int32_t>(0x00520000u);
        li(c, a2, c.r[a2].w[0] + 30064u);
        g.write32((obj + 876u), c.r[a2].w[0]);
        g.cycles(3);
    }
    g.cycles(2);
    c.r[a1].d[0] = objeto;
    if (objeto != 0ull) {
        li(c, a1, obj + 288u);
        g.cycles(1);
    }
    g.cycles(2);
    li(c, a0, g.read32((obj + 876u)));
    co_await g.invoke(0x002B7520u, 0x0014F7A8u);
    g.cycles(2);
    if (valor == 0ull) {
        g.cycles(2);
        co_await g.invoke(0x001363C0u, 0x0014F888u);
        g.cycles(2);
        valor = word(g.read32((c.r[v0].w[0] + 12u)));
        co_await g.loop(0x0014F7B0u);
    }
    li(c, v1, g.read32((obj + 256u)));
    li(c, v0, 2u);
    li(c, v1, g.read32((c.r[v1].w[0] + 4u)));
    g.cycles(5);
    std::uint64_t parametro;
    if (c.r[v1].d[0] != c.r[v0].d[0]) {
        li(c, v0, 1u);
        g.cycles(3);
        if (c.r[v1].d[0] != c.r[v0].d[0]) {
            g.cycles(2);
            if (c.r[v1].d[0] != 0ull) {
                g.cycles(2);
                li(c, a2, g.read32((obj + 876u)));
                c.r[a1].d[0] = valor;
                g.cycles(3);
                c.r[a0].d[0] = objeto;
                co_await g.invoke(0x00150640u, 0x0014F878u);
                g.cycles(2);
                g.cycles(5);
                co_return c.r[v0].d[0];
            }
            g.cycles(2);
            parametro = objeto;
            if (objeto != 0ull) {
                parametro = word(obj + 288u);
                g.cycles(1);
            }
            li(c, a0, g.read32((static_cast<std::uint32_t>(valor) + 208u)));
            g.cycles(3);
            li(c, a1, 1u);
            co_await g.invoke(0x003219E0u, 0x0014F7F8u);
            li(c, a0, g.read32((c.r[v0].w[0])));
            li(c, a2, g.read32((c.r[a0].w[0] + 16u)));
            g.cycles(4);
            c.r[a1].d[0] = parametro;
            co_await g.invoke(0x00321C40u, 0x0014F808u);
            g.cycles(2);
        } else {
            g.cycles(2);
            parametro = objeto;
            if (objeto != 0ull) {
                parametro = word(obj + 288u);
                g.cycles(1);
            }
            li(c, a0, g.read32((static_cast<std::uint32_t>(valor) + 208u)));
            g.cycles(3);
            li(c, a1, 2u);
            co_await g.invoke(0x003219E0u, 0x0014F828u);
            li(c, a0, g.read32((c.r[v0].w[0])));
            li(c, a2, g.read32((c.r[a0].w[0] + 16u)));
            g.cycles(4);
            c.r[a1].d[0] = parametro;
            co_await g.invoke(0x00321C40u, 0x0014F838u);
            g.cycles(2);
        }
    } else {
        g.cycles(2);
        parametro = objeto;
        if (objeto != 0ull) {
            parametro = word(obj + 288u);
            g.cycles(1);
        }
        li(c, a0, g.read32((static_cast<std::uint32_t>(valor) + 208u)));
        g.cycles(3);
        c.r[a1].d[0] = 0ull;
        co_await g.invoke(0x003219E0u, 0x0014F858u);
        li(c, a0, g.read32((c.r[v0].w[0])));
        li(c, a2, g.read32((c.r[a0].w[0] + 16u)));
        g.cycles(4);
        c.r[a1].d[0] = parametro;
        co_await g.invoke(0x00321C40u, 0x0014F868u);
    }
    li(c, a2, g.read32((obj + 876u)));
    g.cycles(1);
    c.r[a1].d[0] = valor;
    g.cycles(3);
    c.r[a0].d[0] = objeto;
    co_await g.invoke(0x00150640u, 0x0014F878u);
    g.cycles(2);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// destruct_0014AC40: corrutina traducida del original; llama a FUN_0031E2A0, FUN_00327B30, FUN_00323F50, operator_delete_00100400; 3
// llamada(s) por tabla o puntero; tiene saltos hacia atras.
Task destruct_0014AC40(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t temp9 = c.r[t9].w[0];
    std::uint64_t arg1 = c.r[s0].d[0];
    std::uint64_t objeto = c.r[s1].d[0];
    objeto = c.r[a0].d[0];
    g.cycles(7);
    { const bool t = objeto == 0ull; arg1 = c.r[a1].d[0];
        if (t) {
            g.cycles(2);
            c.r[v0].d[0] = objeto;
            g.cycles(5);
            { co_return c.r[v0].d[0]; }
        }
    }
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x004C0000u);
    c.r[a3].sd[0] = static_cast<std::int32_t>(0x004C0000u);
    li(c, v0, c.r[v0].w[0] - 24688u);
    c.r[a1].sd[0] = static_cast<std::int32_t>(0x004C0000u);
    g.write32((static_cast<std::uint32_t>(objeto) + 8u), c.r[v0].w[0]);
    c.r[v1].sd[0] = static_cast<std::int32_t>(0x004C0000u);
    li(c, a2, g.read32((static_cast<std::uint32_t>(objeto) + 12u)));
    li(c, a3, c.r[a3].w[0] - 24572u);
    li(c, a1, c.r[a1].w[0] - 24640u);
    li(c, v1, c.r[v1].w[0] - 24620u);
    li(c, v0, static_cast<std::uint32_t>(objeto) + 272u);
    g.write32((c.r[a2].w[0] + 16u), c.r[a3].w[0]);
    g.write32((static_cast<std::uint32_t>(objeto) + 168u), c.r[a1].w[0]);
    g.write32((static_cast<std::uint32_t>(objeto) + 172u), c.r[v1].w[0]);
    li(c, v1, g.read32((static_cast<std::uint32_t>(objeto) + 12u)));
    li(c, v0, c.r[v0].w[0] - c.r[v1].w[0]);
    g.write32((c.r[v1].w[0] + 20u), c.r[v0].w[0]);
    temp9 = g.read32((c.r[a0].w[0] + 8u));
    temp9 = g.read32((temp9 + 24u));
    g.cycles(21);
    { const std::uint32_t t = temp9; co_await g.invoke(t, 0x0014ACB0u); }
    li(c, a0, static_cast<std::uint32_t>(objeto) + 160u);
    g.cycles(3);
    { c.r[a1].d[0] = 0ull; co_await g.invoke(0x0031E2A0u, 0x0014ACBCu); }
    g.cycles(2);
    { const bool t = objeto == 0ull; if (t) { goto L_0014AD64; } }
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x004C0000u);
    c.r[a1].sd[0] = static_cast<std::int32_t>(0x004C0000u);
    li(c, v0, c.r[v0].w[0] - 24112u);
    li(c, a1, c.r[a1].w[0] - 24064u);
    g.write32((static_cast<std::uint32_t>(objeto) + 8u), c.r[v0].w[0]);
    li(c, v1, g.read32((static_cast<std::uint32_t>(objeto) + 12u)));
    li(c, v0, static_cast<std::uint32_t>(objeto) + 160u);
    g.write32((c.r[v1].w[0] + 16u), c.r[a1].w[0]);
    li(c, v1, g.read32((static_cast<std::uint32_t>(objeto) + 12u)));
    li(c, v0, c.r[v0].w[0] - c.r[v1].w[0]);
    g.write32((c.r[v1].w[0] + 20u), c.r[v0].w[0]);
    temp9 = g.read32((static_cast<std::uint32_t>(objeto) + 8u));
    temp9 = g.read32((temp9 + 24u));
    g.cycles(15);
    { const std::uint32_t t = temp9; c.r[a0].d[0] = objeto; co_await g.invoke(t, 0x0014AD00u); }
    li(c, a0, static_cast<std::uint32_t>(objeto) + 48u);
    g.cycles(3);
    { li(c, a1, 0u - 1u); co_await g.invoke(0x00327B30u, 0x0014AD0Cu); }
    c.r[a0].d[0] = objeto;
    g.cycles(3);
    { c.r[a1].d[0] = 0ull; co_await g.invoke(0x00323F50u, 0x0014AD18u); }
    g.cycles(2);
    { goto L_0014AD64; }
L_0014AD20:
    g.cycles(2);
    if (c.r[a0].d[0] != 0ull) {
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x004C0000u);
        li(c, v0, c.r[v0].w[0] - 26128u);
        g.write32((static_cast<std::uint32_t>(objeto) + 288u), c.r[v0].w[0]);
        temp9 = g.read32((c.r[a0].w[0] + 16u));
        temp9 = g.read32((temp9 + 12u));
        g.cycles(7);
        { const std::uint32_t t = temp9; co_await g.invoke(t, 0x0014AD44u); }
    }
L_0014AD44:
    c.r[v0].d[0] = arg1 << 48;
    c.r[v0].d[0] = static_cast<std::uint64_t>(c.r[v0].sd[0] >> 48);
    g.cycles(4);
    if (c.r[v0].sd[0] > 0) {
        g.cycles(2);
        { c.r[a0].d[0] = objeto; co_await g.invoke(0x00100400u, 0x0014AD5Cu); }
    }
    g.cycles(2);
    c.r[v0].d[0] = objeto;
    g.cycles(5);
    { co_return c.r[v0].d[0]; }
L_0014AD64:
    g.cycles(2);
    { const bool t = arg1 == 0ull; if (t) { co_await g.loop(0x0014AD44u); goto L_0014AD44; } }
    g.cycles(2);
    { li(c, a0, static_cast<std::uint32_t>(objeto) + 272u); co_await g.loop(0x0014AD20u); goto L_0014AD20; }
}

// FUN_0014E5C0: a0 = objeto, a1 = argumento, a2 = palabra. Escribe a2 en objeto+8 (si a2 es 0 escribe 0x00520000 +
// 30064). Llama FUN_002B7520 con a0 = palabra en objeto+8 y a1 = palabra en objeto+4 (o el propio objeto si es 0).
// Si el
// argumento es 0 llama get_game_001363C0 y lo toma de la palabra en +12 del resultado. Segun la palabra en +4 de la
// palabra en +256 de la palabra en objeto+0 (2, 1, 0 u otra) llama FUN_003219E0 con a1 = 0, 2 o 1 y FUN_00321C40, o
// salta directo; termina llamando FUN_00150640. Retorna el v0 de la ultima llamada.
Task FUN_0014E5C0(Guest &g) {
    Cpu &c = *g.c;
    std::uint64_t argumento = c.r[s0].d[0];
    std::uint64_t valor_s2 = c.r[s2].d[0];
    const std::uint64_t objeto = c.r[a0].d[0];
    g.cycles(8);
    argumento = c.r[a1].d[0];
    if (c.r[a2].d[0] != 0ull) {
        g.cycles(2);
        g.write32(static_cast<std::uint32_t>(objeto) + 8u, c.r[a2].w[0]);
    } else {
        c.r[a2].sd[0] = static_cast<std::int32_t>(0x00520000u);
        li(c, a2, c.r[a2].w[0] + 30064u);
        g.write32(static_cast<std::uint32_t>(objeto) + 8u, c.r[a2].w[0]);
        g.cycles(3);
    }
    g.cycles(2);
    c.r[a1].d[0] = objeto;
    if (objeto != 0ull) {
        li(c, a1, g.read32(static_cast<std::uint32_t>(objeto) + 4u));
        g.cycles(1);
    }
    g.cycles(2);
    li(c, a0, g.read32(static_cast<std::uint32_t>(objeto) + 8u));
    co_await g.invoke(0x002B7520u, 0x0014E608u);
    g.cycles(2);
    if (argumento == 0ull) {
        g.cycles(2);
        co_await g.invoke(0x001363C0u, 0x0014E6ECu);
        g.cycles(2);
        argumento = word(g.read32(c.r[v0].w[0] + 12u));
        co_await g.loop(0x0014E610u);
    }
    li(c, v1, g.read32(static_cast<std::uint32_t>(objeto)));
    li(c, v0, 2u);
    li(c, v1, g.read32(c.r[v1].w[0] + 256u));
    li(c, v1, g.read32(c.r[v1].w[0] + 4u));
    g.cycles(6);
    if (c.r[v1].d[0] != c.r[v0].d[0]) {
        li(c, v0, 1u);
        g.cycles(3);
        if (c.r[v1].d[0] != c.r[v0].d[0]) {
            g.cycles(2);
            if (c.r[v1].d[0] != 0ull) {
                g.cycles(2);
                li(c, a0, g.read32(static_cast<std::uint32_t>(objeto)));
                li(c, a2, g.read32(static_cast<std::uint32_t>(objeto) + 8u));
                g.cycles(3);
                c.r[a1].d[0] = argumento;
                co_await g.invoke(0x00150640u, 0x0014E6DCu);
                g.cycles(2);
                g.cycles(5);
                co_return c.r[v0].d[0];
            }
            g.cycles(2);
            valor_s2 = objeto;
            if (objeto != 0ull) {
                valor_s2 = word(g.read32(static_cast<std::uint32_t>(objeto) + 4u));
                g.cycles(1);
            }
            li(c, a0, g.read32(static_cast<std::uint32_t>(argumento) + 208u));
            g.cycles(3);
            li(c, a1, 1u);
            co_await g.invoke(0x003219E0u, 0x0014E65Cu);
            li(c, a0, g.read32(c.r[v0].w[0]));
            li(c, a2, g.read32(c.r[a0].w[0] + 16u));
            g.cycles(4);
            c.r[a1].d[0] = valor_s2;
            co_await g.invoke(0x00321C40u, 0x0014E66Cu);
            g.cycles(2);
        } else {
            g.cycles(2);
            valor_s2 = objeto;
            if (objeto != 0ull) {
                valor_s2 = word(g.read32(static_cast<std::uint32_t>(objeto) + 4u));
                g.cycles(1);
            }
            li(c, a0, g.read32(static_cast<std::uint32_t>(argumento) + 208u));
            g.cycles(3);
            li(c, a1, 2u);
            co_await g.invoke(0x003219E0u, 0x0014E68Cu);
            li(c, a0, g.read32(c.r[v0].w[0]));
            li(c, a2, g.read32(c.r[a0].w[0] + 16u));
            g.cycles(4);
            c.r[a1].d[0] = valor_s2;
            co_await g.invoke(0x00321C40u, 0x0014E69Cu);
            g.cycles(2);
        }
    } else {
        g.cycles(2);
        valor_s2 = objeto;
        if (objeto != 0ull) {
            valor_s2 = word(g.read32(static_cast<std::uint32_t>(objeto) + 4u));
            g.cycles(1);
        }
        li(c, a0, g.read32(static_cast<std::uint32_t>(argumento) + 208u));
        g.cycles(3);
        c.r[a1].d[0] = 0ull;
        co_await g.invoke(0x003219E0u, 0x0014E6BCu);
        li(c, a0, g.read32(c.r[v0].w[0]));
        li(c, a2, g.read32(c.r[a0].w[0] + 16u));
        g.cycles(4);
        c.r[a1].d[0] = valor_s2;
        co_await g.invoke(0x00321C40u, 0x0014E6CCu);
    }
    li(c, a0, g.read32(static_cast<std::uint32_t>(objeto)));
    g.cycles(1);
    li(c, a2, g.read32(static_cast<std::uint32_t>(objeto) + 8u));
    g.cycles(3);
    c.r[a1].d[0] = argumento;
    co_await g.invoke(0x00150640u, 0x0014E6DCu);
    g.cycles(2);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_003222F0: a0 = lista, a1 = arg1. Sigue dos cadenas en paralelo (desde la palabra en lista+4 y desde
// arg1) leyendo la palabra en nodo+4 hasta 9 niveles; si el ultimo nivel leido no es 0 llama recursivamente
// a FUN_003222F0 (a0 = nodo 8).  Al volver escribe en cada nivel la palabra en nodo+4 de un nodo con el del
// siguiente, de adentro hacia afuera. Al final escribe arg1 en la palabra en (palabra en sp+172)+4 y retorna arg1.
Task FUN_003222F0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t arg1 = c.r[a1].d[0];
    // nodo[0] = arg1, nodo[1] = palabra en a0+4, nodo[k] = palabra en nodo[k-2]+4.
    std::uint64_t nodo[9];
    nodo[0] = arg1;
    nodo[1] = word(g.read32((c.r[a0].w[0] + 4u)));
    g.cycles(15);
    g.write32((c.r[sp].w[0] + 172u), c.r[a0].w[0]);
    if (nodo[1] != 0ull) {
        g.cycles(2);
        int ultimo_nivel = 1;  // nivel mas profundo cuya condicion se cumplio
        bool llega_a_nueve = false;
        for (int k = 2; k <= 8; ++k) {
            if (nodo[k - 2] == 0ull) {
                break;
            }
            nodo[k] = word(g.read32((static_cast<std::uint32_t>(nodo[k - 2]) + 4u)));
            g.cycles(3);
            ultimo_nivel = k;
            if (nodo[k] == 0ull) {
                break;
            }
            g.cycles(2);
            llega_a_nueve = (k == 8);
        }
        if (llega_a_nueve) {
            // Nivel 9: lee la palabra en nodo[7]+4 en a1 y, si no es 0, llama recursivamente con a0 = nodo[8].
            li(c, a1, g.read32((static_cast<std::uint32_t>(nodo[7]) + 4u)));
            g.cycles(3);
            ultimo_nivel = 9;
            if (c.r[a1].d[0] != 0ull) {
                g.cycles(2);
                c.r[a0].d[0] = nodo[8];
                g.cycles(2);
                co_await g.invoke(0x003222F0u, 0x003223DCu);
            }
        }
        for (int k = ultimo_nivel; k >= 2; --k) {
            g.write32((static_cast<std::uint32_t>(nodo[k - 2]) + 4u), static_cast<std::uint32_t>(nodo[k - 1]));
            g.cycles(1);
        }
    }
    li(c, v0, g.read32((c.r[sp].w[0] + 172u)));
    g.write32((c.r[v0].w[0] + 4u), static_cast<std::uint32_t>(arg1));
    c.r[v0].d[0] = arg1;
    g.cycles(15);
    { co_return c.r[v0].d[0]; }
}

// FUN_00325C20: a0 = objeto, a1, a2, a3 = argumentos. Escribe en objeto+64 el valor 0x004D0000 - 14416, llama
// FUN_00327980 con a1 = a2 = a3 = 0, escribe a3 en objeto+52 y, segun el valor de a3 (58, 50, 10, 2, 49, 48, 1, 0 u
// otro), elige los desplazamientos de a1/a2 (6 y 6, 5 y 6 o 0 y 0) para calcular las palabras en objeto+60 y +56.
// Llama FUN_00327110 (a0 = 0x00520000 + 31424, a2 = 11, a3 = a3) y escribe su v0 en objeto+48; despues llama
// FUN_003278E0. Retorna el objeto.
Task FUN_00325C20(Guest &g) {
    Cpu &c = *g.c;
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x004D0000u);
    li(c, v0, c.r[v0].w[0] - 14416u);
    c.r[t0].d[0] = 0ull;
    const std::uint64_t objeto = c.r[a0].d[0];
    const std::uint64_t argumento1 = c.r[a1].d[0];
    const std::uint64_t argumento2 = c.r[a2].d[0];
    const std::uint64_t argumento3 = c.r[a3].d[0];
    g.write32(c.r[a0].w[0] + 64u, c.r[v0].w[0]);
    c.r[a1].d[0] = 0ull;
    c.r[a2].d[0] = 0ull;
    g.cycles(18);
    c.r[a3].d[0] = 0ull;
    co_await g.invoke(0x00327980u, 0x00325C68u);
    li(c, v1, 58u);
    g.write32(static_cast<std::uint32_t>(objeto) + 52u, static_cast<std::uint32_t>(argumento3));
    c.r[a2].d[0] = 0ull;
    c.r[a1].d[0] = 0ull;
    g.cycles(6);
    // Ruta: 0 = a1 y a2 valen 6 con v0 = 1; 1 = a1 = 5, a2 = 6 con v0 = 0; 2 = a1 y a2 quedan a 0 con v0 = 0
    int ruta = 0;
    const bool es_58 = argumento3 == c.r[v1].d[0];
    c.r[v0].d[0] = 0ull;
    if (!es_58) {
        li(c, v1, 50u);
        g.cycles(3);
        const bool es_50 = argumento3 == c.r[v1].d[0];
        li(c, v1, 10u);
        if (!es_50) {
            g.cycles(2);
            if (argumento3 != c.r[v1].d[0]) {
                li(c, v1, 2u);
                g.cycles(3);
                const bool es_2 = argumento3 == c.r[v1].d[0];
                li(c, v1, 49u);
                if (!es_2) {
                    g.cycles(2);
                    ruta = 1;
                    if (argumento3 != c.r[v1].d[0]) {
                        li(c, v1, 48u);
                        g.cycles(3);
                        const bool es_48 = argumento3 == c.r[v1].d[0];
                        li(c, v1, 1u);
                        if (!es_48) {
                            g.cycles(2);
                            if (argumento3 != c.r[v1].d[0]) {
                                g.cycles(2);
                                if (argumento3 != 0ull) {
                                    g.cycles(2);
                                    li(c, v1, static_cast<std::uint32_t>(argumento2) - 1u);
                                    ruta = 2;
                                }
                            }
                        }
                    }
                    if (ruta == 1) {
                        li(c, a2, 6u);
                        li(c, a1, 5u);
                        g.cycles(4);
                        c.r[v0].d[0] = 0ull;
                    }
                }
            }
        }
    }
    if (ruta == 0) {
        li(c, a2, 6u);
        li(c, v0, 1u);
        c.r[a1].d[0] = c.r[a2].d[0];
        g.cycles(3);
    }
    if (ruta != 2) {
        li(c, v1, static_cast<std::uint32_t>(argumento2) - 1u);
        g.cycles(1);
    }
    li(c, a0, static_cast<std::uint32_t>(argumento1) - 1u);
    li(c, v1, static_cast<std::uint32_t>(static_cast<std::int32_t>(c.r[v1].w[0]) >> (c.r[a1].w[0] & 31u)));
    li(c, a0, static_cast<std::uint32_t>(static_cast<std::int32_t>(c.r[a0].w[0]) >> (c.r[a2].w[0] & 31u)));
    li(c, v1, c.r[v1].w[0] + 1u);
    li(c, a0, c.r[a0].w[0] + 1u);
    li(c, v1, c.r[v1].w[0] << (c.r[a1].w[0] & 31u));
    li(c, a0, c.r[a0].w[0] << (c.r[a2].w[0] & 31u));
    g.write32(static_cast<std::uint32_t>(objeto) + 60u, c.r[v1].w[0]);
    g.write32(static_cast<std::uint32_t>(objeto) + 56u, c.r[a0].w[0]);
    mmi::mult(c, 0, c.r[a0].w[0], c.r[v1].w[0]);
    c.r[v1].d[0] = c.lo.d[0];
    li(c, a2, 11u);
    c.r[a3].d[0] = argumento3;
    c.r[a0].sd[0] = static_cast<std::int32_t>(0x00520000u);
    li(c, a1, static_cast<std::uint32_t>(static_cast<std::int32_t>(c.r[v1].w[0]) >> (c.r[v0].w[0] & 31u)));
    g.cycles(16);
    li(c, a0, c.r[a0].w[0] + 31424u);
    co_await g.invoke(0x00327110u, 0x00325D2Cu);
    g.write32(static_cast<std::uint32_t>(objeto) + 48u, c.r[v0].w[0]);
    c.r[a3].d[0] = argumento3;
    li(c, v1, g.read32(c.r[v0].w[0] + 12u));
    c.r[a0].d[0] = objeto;
    c.r[t0].d[0] = 0ull;
    li(c, v0, g.read32(static_cast<std::uint32_t>(objeto) + 56u));
    li(c, a1, static_cast<std::uint32_t>(static_cast<std::int32_t>(c.r[v1].w[0]) >> 11));
    li(c, v0, c.r[v0].w[0] - 1u);
    li(c, v0, static_cast<std::uint32_t>(static_cast<std::int32_t>(c.r[v0].w[0]) >> 6));
    g.cycles(11);
    li(c, a2, c.r[v0].w[0] + 1u);
    co_await g.invoke(0x003278E0u, 0x00325D58u);
    c.r[v0].d[0] = objeto;
    g.cycles(8);
    co_return c.r[v0].d[0];
}

// FUN_00326050: a0 = objeto. Si la palabra en objeto+240 no es 0, calcula dos valores t0 y t1 (limitados a 10 como
// maximo) recorriendo los bits de las medias palabras con signo en objeto+0 y objeto+2, y llama FUN_00328390 con
// a0 = objeto+32, a1 = palabra en (palabra de la tabla +12) >> 6, a2 = media palabra en objeto+4 y a3 = palabra en
// objeto+12. Despues, segun la palabra en objeto+244 y la palabra en +128 de ella, llama FUN_003282D0 con a0 =
// objeto+32.
// Retorna el v0 de la ultima llamada (o el v0 entrante si no hace ninguna).
Task FUN_00326050(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t objeto = c.r[a0].w[0];
    li(c, v1, g.read32(c.r[a0].w[0] + 240u));
    g.cycles(6);
    if (c.r[v1].d[0] != 0ull) {
        li(c, v0, g.read32(c.r[v1].w[0]));
        li(c, t0, 31u);
        c.r[a0].sd[0] = static_cast<std::int32_t>(0x80000000u);
        li(c, v0, g.read32(c.r[v0].w[0] + 12u));
        c.r[v1].sd[0] = static_cast<std::int16_t>(g.read16(objeto));
        li(c, a1, static_cast<std::uint32_t>(static_cast<std::int32_t>(c.r[v0].w[0]) >> 6));
        g.cycles(6);
        for (;;) {
            c.r[v0].d[0] = c.r[v1].d[0] & c.r[a0].d[0];
            c.r[v0].d[0] = 0ull < c.r[v0].d[0] ? 1ull : 0ull;
            c.r[v0].d[0] = c.r[v0].d[0] ^ 1ull;
            g.cycles(5);
            if (c.r[v0].d[0] == 0ull) {
                const bool menor = c.r[a0].d[0] < c.r[v1].d[0];
                g.cycles(3);
                c.r[v0].d[0] = 0ull;
                if (menor) {
                    g.cycles(2);
                    li(c, v0, 1u);
                }
                g.cycles(2);
                li(c, t0, c.r[t0].w[0] + c.r[v0].w[0]);
                break;
            }
            li(c, a0, c.r[a0].w[0] >> 1);
            g.cycles(3);
            const bool seguir = c.r[a0].d[0] != 0ull;
            li(c, t0, c.r[t0].w[0] - 1u);
            if (!seguir) {
                break;
            }
            co_await g.loop(0x00326080u);
        }
        const bool t0_menor_11 = c.r[t0].sd[0] < 11ll;
        g.cycles(3);
        if (!t0_menor_11) {
            li(c, t0, 10u);
            g.cycles(1);
        }
        c.r[v1].sd[0] = static_cast<std::int16_t>(g.read16(objeto + 2u));
        li(c, t1, 31u);
        c.r[a0].sd[0] = static_cast<std::int32_t>(0x80000000u);
        g.cycles(3);
        for (;;) {
            c.r[v0].d[0] = c.r[v1].d[0] & c.r[a0].d[0];
            c.r[v0].d[0] = 0ull < c.r[v0].d[0] ? 1ull : 0ull;
            c.r[v0].d[0] = c.r[v0].d[0] ^ 1ull;
            g.cycles(5);
            if (c.r[v0].d[0] == 0ull) {
                const bool menor = c.r[a0].d[0] < c.r[v1].d[0];
                g.cycles(3);
                c.r[v0].d[0] = 0ull;
                if (menor) {
                    g.cycles(2);
                    li(c, v0, 1u);
                }
                g.cycles(2);
                li(c, t1, c.r[t1].w[0] + c.r[v0].w[0]);
                break;
            }
            li(c, a0, c.r[a0].w[0] >> 1);
            g.cycles(3);
            const bool seguir = c.r[a0].d[0] != 0ull;
            li(c, t1, c.r[t1].w[0] - 1u);
            if (seguir) {
                co_await g.loop(0x003260DCu);
                continue;
            }
            g.cycles(1);
            break;
        }
        const bool t1_menor_11 = c.r[t1].sd[0] < 11ll;
        g.cycles(3);
        c.r[a2].sd[0] = static_cast<std::int16_t>(g.read16(objeto + 4u));
        if (!t1_menor_11) {
            li(c, t1, 10u);
            g.cycles(1);
        }
        li(c, a3, g.read32(objeto + 12u));
        g.cycles(3);
        li(c, a0, objeto + 32u);
        co_await g.invoke(0x00328390u, 0x0032613Cu);
    }
    li(c, a1, g.read32(objeto + 244u));
    g.cycles(3);
    li(c, a0, objeto + 32u);
    if (c.r[a1].d[0] != 0ull) {
        li(c, v1, g.read32(c.r[a1].w[0] + 128u));
        g.cycles(3);
        if (c.r[v1].d[0] == 0ull) {
            g.cycles(1);
            g.cycles(3);
            co_return c.r[v0].d[0];
        }
        li(c, v0, g.read32(c.r[v1].w[0]));
        li(c, a0, objeto + 32u);
        li(c, a2, g.read32(c.r[a1].w[0] + 136u));
        c.r[t0].d[0] = 0ull;
        li(c, a3, g.read32(c.r[a1].w[0] + 144u));
        li(c, t1, 1u);
        li(c, v0, g.read32(c.r[v0].w[0] + 12u));
        g.cycles(9);
        li(c, a1, static_cast<std::uint32_t>(static_cast<std::int32_t>(c.r[v0].w[0]) >> 6));
        co_await g.invoke(0x003282D0u, 0x00326178u);
        g.cycles(2);
        g.cycles(3);
        co_return c.r[v0].d[0];
    }
    c.r[a1].d[0] = 0ull;
    c.r[a2].d[0] = 0ull;
    c.r[a3].d[0] = 0ull;
    c.r[t0].d[0] = 0ull;
    g.cycles(6);
    li(c, t1, 1u);
    co_await g.invoke(0x003282D0u, 0x0032619Cu);
    g.cycles(2);
    co_await g.loop(0x00326178u);
    g.cycles(2);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_00148070: usa f12, f13 y f14. Limita f14 a 0x40C90FDB (limite); calcula la diferencia f13 - f12, la ajusta: suma
// 0x40C90FDB si es < -0x40490FDB y, si no, lo resta si es > 0x40490FDB; llama a libm_fabsf_0011CF48 con ella en f12.
// Si el resultado no es menor que el limite, calcula f12 + limite o f12 - limite segun el signo de la diferencia, lo
// ajusta igual (suma si < -0x40490FDB; si no, resta si >= 0x40490FDB) y lo deja en f0; si no, deja en f0 el valor de
// f13.
Task FUN_00148070(Guest &g) {
    Cpu &c = *g.c;
    c.r[v0].d[0] = word(0x40C90FDBu);
    g.cycles(4);
    c.f[0] = c.r[v0].w[0];
    std::uint32_t limite = c.f[14];
    fpu_compare(c, fp::key(limite) <= fp::key(c.f[0]));
    const std::uint32_t objetivo = c.f[12];
    g.cycles(10);
    const std::uint32_t actual = c.f[13];
    if (!(c.fcr31 & kFpuCondition)) {
        limite = c.f[0];
        g.cycles(1);
    }
    c.r[v0].d[0] = word(0xC0490FDBu);
    std::uint32_t diferencia = fp::ee::sub(c.fcr31, actual, objetivo);
    c.f[0] = c.r[v0].w[0];
    g.cycles(5);
    fpu_compare(c, fp::key(diferencia) < fp::key(c.f[0]));
    g.cycles(3);
    if (c.fcr31 & kFpuCondition) {
        c.r[v0].d[0] = word(0x40C90FDBu);
        c.f[0] = c.r[v0].w[0];
        diferencia = fp::ee::add(c.fcr31, diferencia, c.f[0]);
        g.cycles(5);
    }
    c.r[v0].d[0] = word(0x40490FDBu);
    c.f[0] = c.r[v0].w[0];
    fpu_compare(c, fp::key(diferencia) <= fp::key(c.f[0]));
    g.cycles(7);
    if ((c.fcr31 & kFpuCondition) == 0) {
        c.r[v0].d[0] = word(0x40C90FDBu);
        c.f[0] = c.r[v0].w[0];
        diferencia = fp::ee::sub(c.fcr31, diferencia, c.f[0]);
        g.cycles(5);
    }
    g.cycles(2);
    { c.f[12] = diferencia; co_await g.invoke(0x0011CF48u, 0x00148118u); }
    fpu_compare(c, fp::key(c.f[0]) < fp::key(limite));
    g.cycles(3);
    if ((c.fcr31 & kFpuCondition) == 0) {
        c.f[0] = 0u;
        fpu_compare(c, fp::key(diferencia) < fp::key(c.f[0]));
        g.cycles(5);
        if (c.fcr31 & kFpuCondition) {
            g.cycles(2);
            c.f[0] = fp::ee::sub(c.fcr31, objetivo, limite);
        } else {
            c.f[0] = fp::ee::add(c.fcr31, objetivo, limite);
            g.cycles(1);
        }
        c.r[v0].d[0] = word(0xC0490FDBu);
        std::uint32_t cota = c.r[v0].w[0];
        fpu_compare(c, fp::key(c.f[0]) < fp::key(cota));
        g.cycles(7);
        if (c.fcr31 & kFpuCondition) {
            c.r[v0].d[0] = word(0x40C90FDBu);
            cota = c.r[v0].w[0];
            c.f[0] = fp::ee::add(c.fcr31, c.f[0], cota);
            g.cycles(5);
        }
        c.r[v0].d[0] = word(0x40490FDBu);
        cota = c.r[v0].w[0];
        fpu_compare(c, fp::key(c.f[0]) < fp::key(cota));
        g.cycles(7);
        if ((c.fcr31 & kFpuCondition) != 0) {
            g.cycles(1);
            g.cycles(6);
            { co_return c.r[v0].d[0]; }
        }
        c.r[v0].d[0] = word(0x40C90FDBu);
        cota = c.r[v0].w[0];
        c.f[0] = fp::ee::sub(c.fcr31, c.f[0], cota);
        g.cycles(7);
        g.cycles(6);
        { co_return c.r[v0].d[0]; }
    }
    c.f[0] = actual;
    g.cycles(1);
    g.cycles(1);
    g.cycles(6);
    { co_return c.r[v0].d[0]; }
}

// destruct_00220CF0: destructor con a0 = objeto y a1 = indicador. Si objeto es 0 retorna 0. Si no, cambia las tablas de
// metodos en objeto+276 y llama el metodo en offset 12 de la tabla (palabra en objeto+276); luego repite el cambio de
// tablas, llama FUN_001501D0 (objeto+704), FUN_003190F0 (objeto+288) y FUN_0014DC70. Al final, si el indicador no es
// 0, escribe 0x004C0000 - 26128 en objeto+900 y llama el metodo en offset 12 de la tabla (palabra en (objeto+884)+16)
// con a0 = objeto+884 (no se lee palabra en objeto+884); si el indicador (16 bits con signo) es > 0,
// operator_delete_00100400.
Task destruct_00220CF0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t objeto = c.r[a0].d[0];
    const std::uint32_t obj = static_cast<std::uint32_t>(objeto);
    g.cycles(7);
    const std::uint64_t indicador = c.r[a1].d[0];
    if (objeto == 0ull) {
        g.cycles(2);
        c.r[v0].d[0] = objeto;
        g.cycles(5);
        co_return c.r[v0].d[0];
    }
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x004C0000u);
    c.r[a3].sd[0] = static_cast<std::int32_t>(0x004C0000u);
    li(c, v0, c.r[v0].w[0] + 13744u);
    c.r[a1].sd[0] = static_cast<std::int32_t>(0x004C0000u);
    g.write32((obj + 276u), c.r[v0].w[0]);
    c.r[v1].sd[0] = static_cast<std::int32_t>(0x004C0000u);
    li(c, a2, g.read32((obj + 256u)));
    li(c, a3, c.r[a3].w[0] + 13880u);
    li(c, a1, c.r[a1].w[0] + 13816u);
    li(c, v1, c.r[v1].w[0] + 13848u);
    li(c, v0, obj + 884u);
    g.write32((c.r[a2].w[0] + 16u), c.r[a3].w[0]);
    g.write32((obj + 432u), c.r[a1].w[0]);
    g.write32((obj + 760u), c.r[v1].w[0]);
    li(c, v1, g.read32((obj + 256u)));
    li(c, v0, c.r[v0].w[0] - c.r[v1].w[0]);
    g.write32((c.r[v1].w[0] + 20u), c.r[v0].w[0]);
    std::uint32_t destino = g.read32((c.r[a0].w[0] + 276u));
    destino = g.read32((destino + 12u));
    g.cycles(21);
    co_await g.invoke(destino, 0x00220D60u);
    g.cycles(2);
    if (objeto != 0ull) {
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x004C0000u);
        c.r[a3].sd[0] = static_cast<std::int32_t>(0x004C0000u);
        li(c, v0, c.r[v0].w[0] - 23600u);
        c.r[a1].sd[0] = static_cast<std::int32_t>(0x004C0000u);
        g.write32((obj + 276u), c.r[v0].w[0]);
        c.r[v1].sd[0] = static_cast<std::int32_t>(0x004C0000u);
        li(c, a2, g.read32((obj + 256u)));
        li(c, a3, c.r[a3].w[0] - 23472u);
        li(c, a1, c.r[a1].w[0] - 23528u);
        li(c, v1, c.r[v1].w[0] - 23496u);
        li(c, v0, obj + 880u);
        g.write32((c.r[a2].w[0] + 16u), c.r[a3].w[0]);
        g.write32((obj + 432u), c.r[a1].w[0]);
        g.write32((obj + 760u), c.r[v1].w[0]);
        li(c, v1, g.read32((obj + 256u)));
        li(c, v0, c.r[v0].w[0] - c.r[v1].w[0]);
        g.write32((c.r[v1].w[0] + 20u), c.r[v0].w[0]);
        destino = g.read32((obj + 276u));
        destino = g.read32((destino + 12u));
        g.cycles(21);
        c.r[a0].d[0] = objeto;
        co_await g.invoke(destino, 0x00220DBCu);
        li(c, a0, obj + 704u);
        g.cycles(3);
        c.r[a1].d[0] = 0ull;
        co_await g.invoke(0x001501D0u, 0x00220DC8u);
        li(c, a0, obj + 288u);
        g.cycles(3);
        c.r[a1].d[0] = 0ull;
        co_await g.invoke(0x003190F0u, 0x00220DD4u);
        c.r[a0].d[0] = objeto;
        g.cycles(3);
        c.r[a1].d[0] = 0ull;
        co_await g.invoke(0x0014DC70u, 0x00220DE0u);
        g.cycles(2);
    }
    g.cycles(2);
    if (indicador == 0ull) {
        co_await g.loop(0x00220E0Cu);
    } else {
        g.cycles(2);
        li(c, a0, obj + 884u);
        co_await g.loop(0x00220DE8u);
        g.cycles(2);
        if (c.r[a0].d[0] != 0ull) {
            c.r[v0].sd[0] = static_cast<std::int32_t>(0x004C0000u);
            li(c, v0, c.r[v0].w[0] - 26128u);
            g.write32((obj + 900u), c.r[v0].w[0]);
            destino = g.read32((c.r[a0].w[0] + 16u));
            destino = g.read32((destino + 12u));
            g.cycles(7);
            co_await g.invoke(destino, 0x00220E0Cu);
        }
    }
    c.r[v0].d[0] = indicador << 48;
    c.r[v0].d[0] = static_cast<std::uint64_t>(c.r[v0].sd[0] >> 48);
    g.cycles(4);
    if (c.r[v0].sd[0] > 0) {
        g.cycles(2);
        c.r[a0].d[0] = objeto;
        co_await g.invoke(0x00100400u, 0x00220E24u);
    }
    g.cycles(2);
    c.r[v0].d[0] = objeto;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_001510E0: a0 = objeto, a1 = arg1, a2 = arg2. Guarda arg1 en objeto+260 y copia la media palabra en arg1+264
// a objeto+264, reserva con FUN_00100480 (tamano media palabra en objeto+264 << 2) la tabla en objeto+272 y
// recorre los elementos de la tabla de arg1 (palabra en arg1+272): si la palabra del elemento es 0 escribe
// 0 en el elemento de objeto; si no reserva 288 con FUN_00100590, si no es 0 la inicializa (FUN_00319500,
// FUN_00329320, FUN_00327B90, FUN_00327F40), la guarda en el elemento de objeto y llama a FUN_00151DC0 (a1 =
// palabra del elemento de arg1, a2 = arg2). Al final copia el byte en arg1+266 y la palabra en arg1+268 a objeto.
Task FUN_001510E0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t objeto = c.r[a0].w[0];
    const std::uint32_t arg1 = c.r[a1].w[0];
    const std::uint64_t arg2 = c.r[a2].d[0];
    g.cycles(8);
    g.write32((objeto + 260u), arg1);
    c.r[v0].d[0] = g.read16((arg1 + 264u));
    g.write16((objeto + 264u), static_cast<std::uint16_t>(c.r[v0].w[0]));
    c.r[v0].d[0] = g.read16((objeto + 264u));
    g.cycles(10);
    { li(c, a0, c.r[v0].w[0] << 2); co_await g.invoke(0x00100480u, 0x00151128u); }
    g.write32((objeto + 272u), c.r[v0].w[0]);
    c.r[v1].d[0] = g.read16((objeto + 264u));
    g.cycles(5);
    std::uint64_t indice = 0ull;
    if (0ll < c.r[v1].sd[0]) {
        bool otra_vez;
        do {
            li(c, v1, g.read32((arg1 + 272u)));
            c.r[a0].d[0] = indice & 65535ull;
            const std::uint32_t desplazamiento = c.r[a0].w[0] << 2;
            li(c, v1, c.r[v1].w[0] + desplazamiento);
            const std::uint64_t elemento = word(g.read32((c.r[v1].w[0])));
            g.cycles(7);
            if (elemento == 0ull) {
                li(c, v1, g.read32((objeto + 272u)));
                li(c, v1, c.r[v1].w[0] + desplazamiento);
                g.cycles(4);
                { g.write32((c.r[v1].w[0]), 0u); co_await g.loop(0x00151190u); }
            } else {
                g.cycles(2);
                { li(c, a0, 288u); co_await g.invoke(0x00100590u, 0x00151160u); }
                g.cycles(2);
                const std::uint64_t nuevo = c.r[v0].d[0];
                if (nuevo != 0ull) {
                    c.r[a0].d[0] = nuevo;
                    g.cycles(3);
                    { c.r[a1].d[0] = 0ull; co_await g.invoke(0x00319500u, 0x001511C8u); }
                    c.r[v1].sd[0] = static_cast<std::int32_t>(0x004C0000u);
                    c.r[v0].d[0] = 0ull | 65535ull;
                    li(c, v1, c.r[v1].w[0] - 23296u);
                    li(c, a0, static_cast<std::uint32_t>(nuevo) + 64u);
                    g.write32((static_cast<std::uint32_t>(nuevo)), c.r[v1].w[0]);
                    g.write16((static_cast<std::uint32_t>(nuevo) + 48u), static_cast<std::uint16_t>(0u));
                    g.write16((static_cast<std::uint32_t>(nuevo) + 50u), static_cast<std::uint16_t>(c.r[v0].w[0]));
                    g.write16((static_cast<std::uint32_t>(nuevo) + 52u), static_cast<std::uint16_t>(0u));
                    g.cycles(10);
                    { g.write32((static_cast<std::uint32_t>(nuevo) + 56u), 0u); co_await g.invoke(0x00329320u, 0x001511F0u); }
                    li(c, a0, static_cast<std::uint32_t>(nuevo) + 144u);
                    g.cycles(3);
                    { g.write32((static_cast<std::uint32_t>(nuevo) + 128u), 0u); co_await g.invoke(0x00327B90u, 0x001511FCu); }
                    g.cycles(2);
                    { li(c, a0, static_cast<std::uint32_t>(nuevo) + 240u); co_await g.invoke(0x00327F40u, 0x00151204u); }
                    g.cycles(2);
                    co_await g.loop(0x00151168u);
                }
                li(c, v0, g.read32((objeto + 272u)));
                c.r[a1].d[0] = elemento;
                li(c, v0, c.r[v0].w[0] + desplazamiento);
                g.write32((c.r[v0].w[0]), static_cast<std::uint32_t>(nuevo));
                li(c, v0, g.read32((objeto + 272u)));
                li(c, v0, c.r[v0].w[0] + desplazamiento);
                g.cycles(6);
                li(c, a0, g.read32((c.r[v0].w[0])));
                g.cycles(3);
                { c.r[a2].d[0] = arg2; co_await g.invoke(0x00151DC0u, 0x0015118Cu); }
                g.cycles(1);
            }
            li(c, v1, static_cast<std::uint32_t>(indice) + 1u);
            indice = c.r[v1].d[0] & 65535ull;
            c.r[v1].d[0] = g.read16((objeto + 264u));
            c.r[v1].d[0] = static_cast<std::int64_t>(indice) < c.r[v1].sd[0] ? 1ull : 0ull;
            g.cycles(6);
            otra_vez = c.r[v1].d[0] != 0ull;
            if (otra_vez) { co_await g.loop(0x0015113Cu); }
        } while (otra_vez);
    }
    c.r[v1].d[0] = g.read8((arg1 + 266u));
    g.write8((objeto + 266u), static_cast<std::uint8_t>(c.r[v1].w[0]));
    c.f[0] = g.read32((arg1 + 268u));
    g.cycles(5);
    g.write32((objeto + 268u), c.f[0]);
    g.cycles(10);
    { co_return c.r[v0].d[0]; }
}

// FUN_0015A900: a0 = objeto. Pide 400 bytes con operator_new_00100590; si devuelve un puntero lo construye
// (FUN_0013EF40,
// sprite_construct_0014C240, cambio de tablas de metodos y campos en 0); si no, usa 0. Guarda el resultado en objeto+8,
// llama metodos por tabla (offsets 116, 36 y 28), sprite_set_depth_0014C5F0, FUN_00327E60, FUN_00327E20 y FUN_00327DF0,
// y escribe los campos objeto+72 y objeto+68.
Task FUN_0015A900(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t objeto = c.r[a0].d[0];
    const std::uint32_t obj = static_cast<std::uint32_t>(objeto);
    std::uint32_t destino;
    g.cycles(8);
    li(c, a0, 400u);
    co_await g.invoke(0x00100590u, 0x0015A920u);
    g.cycles(2);
    const std::uint64_t nuevo = c.r[v0].d[0];
    const std::uint32_t nuevo32 = static_cast<std::uint32_t>(nuevo);
    if (nuevo != 0ull) {
        li(c, a0, nuevo32 + 368u);
        g.cycles(4);
        g.write32((nuevo32 + 12u), c.r[a0].w[0]);
        co_await g.invoke(0x0013EF40u, 0x0015A9ECu);
        c.r[a0].d[0] = nuevo;
        g.cycles(3);
        c.r[a1].d[0] = 0ull;
        co_await g.invoke(0x0014C240u, 0x0015A9F8u);
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x004C0000u);
        c.r[a2].sd[0] = static_cast<std::int32_t>(0x004C0000u);
        li(c, v0, c.r[v0].w[0] - 22176u);
        c.r[a0].sd[0] = static_cast<std::int32_t>(0x004C0000u);
        g.write32((nuevo32 + 8u), c.r[v0].w[0]);
        c.r[v1].sd[0] = static_cast<std::int32_t>(0x004C0000u);
        li(c, a1, g.read32((nuevo32 + 12u)));
        li(c, a2, c.r[a2].w[0] - 22056u);
        li(c, a0, c.r[a0].w[0] - 22128u);
        li(c, v1, c.r[v1].w[0] - 22108u);
        li(c, v0, nuevo32 + 368u);
        g.write32((c.r[a1].w[0] + 16u), c.r[a2].w[0]);
        g.write32((nuevo32 + 216u), c.r[a0].w[0]);
        g.write32((nuevo32 + 220u), c.r[v1].w[0]);
        li(c, v1, g.read32((nuevo32 + 12u)));
        li(c, v0, c.r[v0].w[0] - c.r[v1].w[0]);
        g.write32((c.r[v1].w[0] + 20u), c.r[v0].w[0]);
        g.write32((nuevo32 + 356u), 0u);
        g.write32((nuevo32 + 360u), 0u);
        g.cycles(21);
        g.write8((nuevo32 + 364u), static_cast<std::uint8_t>(0u));
        co_await g.loop(0x0015A928u);
    }
    g.write32((obj + 8u), nuevo32);
    li(c, a0, g.read32((obj + 8u)));
    destino = g.read32((c.r[a0].w[0] + 8u));
    destino = g.read32((destino + 116u));
    g.cycles(6);
    li(c, a1, 1u);
    co_await g.invoke(destino, 0x0015A940u);
    c.f[12] = g.read32((c.r[gp].w[0] - 32568u));
    g.cycles(3);
    li(c, a0, g.read32((obj + 8u)));
    co_await g.invoke(0x0014C5F0u, 0x0015A94Cu);
    li(c, a0, g.read32((obj + 8u)));
    destino = g.read32((c.r[a0].w[0] + 8u));
    destino = g.read32((destino + 36u));
    g.cycles(5);
    co_await g.invoke(destino, 0x0015A960u);
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x3F660000u);
    c.r[v1].sd[0] = static_cast<std::int32_t>(0x3F800000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 26214ull;
    g.write32((c.r[sp].w[0] + 64u), c.r[v1].w[0]);
    g.write32((c.r[sp].w[0] + 76u), c.r[v0].w[0]);
    c.r[a0].d[0] = objeto;
    g.write32((c.r[sp].w[0] + 68u), c.r[v1].w[0]);
    g.write32((c.r[sp].w[0] + 72u), c.r[v1].w[0]);
    destino = g.read32((obj + 80u));
    destino = g.read32((destino + 28u));
    g.cycles(12);
    li(c, a1, c.r[sp].w[0] + 64u);
    co_await g.invoke(destino, 0x0015A990u);
    li(c, a0, obj + 16u);
    li(c, a1, 1u);
    c.r[a2].d[0] = 0ull;
    li(c, a3, 128u);
    g.cycles(6);
    li(c, t0, 3u);
    co_await g.invoke(0x00327E60u, 0x0015A9A8u);
    li(c, a0, obj + 16u);
    c.r[a1].d[0] = 0ull;
    g.cycles(4);
    c.r[a2].d[0] = 0ull;
    co_await g.invoke(0x00327E20u, 0x0015A9B8u);
    li(c, a0, obj + 16u);
    li(c, a1, 1u);
    g.cycles(4);
    li(c, a2, 2u);
    co_await g.invoke(0x00327DF0u, 0x0015A9C8u);
    li(c, a0, 1u);
    c.r[v1].sd[0] = static_cast<std::int32_t>(0x3F800000u);
    g.write16((obj + 72u), static_cast<std::uint16_t>(c.r[a0].w[0]));
    g.cycles(5);
    g.write32((obj + 68u), c.r[v1].w[0]);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_00151250: a0 = objeto. Llama FUN_0013EE30 con a0 = palabra en objeto+256. Si la palabra en objeto+272 no es 0,
// recorre las palabras de esa tabla (cantidad = media palabra en objeto+264): para cada una no nula, si la palabra en
// +56 no es 0 llama FUN_0013EA50 por cada elemento (media palabra en +52, paso de 28 bytes) y
// destroy_new_array_00101F90
// con a1 = 0x00140000 - 4816; luego pone a 0 las medias palabras +52 y +48, la +50 a 65535, y llama por la tabla de la
// palabra (offset 8, a1 = 1) y la anula. Despues llama operator_delete_array_00100380 con la palabra en objeto+272 y la
// pone a 0. Escribe 0 en objeto+260, 0 en la media palabra +264, 0 en el byte +266 y 0x3F800000 en objeto+268, y
// retorna el v0 de FUN_0013EEA0 (a0 = palabra en objeto+256).
Task FUN_00151250(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t metodo = c.r[t9].w[0];
    std::uint32_t direccion_s0 = c.r[s0].w[0];
    std::uint64_t indice_s1 = c.r[s1].d[0];
    std::uint64_t palabra_s2 = c.r[s2].d[0];
    std::uint64_t indice_s3 = c.r[s3].d[0];
    const std::uint64_t objeto = c.r[a0].d[0];
    g.cycles(10);
    li(c, a0, g.read32(c.r[a0].w[0] + 256u));
    co_await g.invoke(0x0013EE30u, 0x00151278u);
    li(c, v0, g.read32(static_cast<std::uint32_t>(objeto) + 272u));
    g.cycles(3);
    if (c.r[v0].d[0] != 0ull) {
        c.r[v0].d[0] = g.read16(static_cast<std::uint32_t>(objeto) + 264u);
        const bool hay_elementos = 0ll < c.r[v0].sd[0];
        g.cycles(4);
        indice_s3 = 0ull;
        if (hay_elementos) {
            bool seguir_externo;
            do {
                li(c, v0, g.read32(static_cast<std::uint32_t>(objeto) + 272u));
                c.r[v1].d[0] = indice_s3 & 65535ull;
                li(c, v1, c.r[v1].w[0] << 2);
                direccion_s0 = c.r[v0].w[0] + c.r[v1].w[0];
                palabra_s2 = word(g.read32(direccion_s0));
                g.cycles(7);
                if (palabra_s2 != 0ull) {
                    li(c, v0, g.read32(static_cast<std::uint32_t>(palabra_s2) + 56u));
                    g.cycles(3);
                    if (c.r[v0].d[0] != 0ull) {
                        c.r[v0].d[0] = g.read16(static_cast<std::uint32_t>(palabra_s2) + 52u);
                        const bool hay_subelementos = 0ll < c.r[v0].sd[0];
                        g.cycles(4);
                        indice_s1 = 0ull;
                        if (hay_subelementos) {
                            g.cycles(1);
                            bool seguir_interno;
                            do {
                                li(c, v0, g.read32(static_cast<std::uint32_t>(palabra_s2) + 56u));
                                c.r[a0].d[0] = indice_s1 & 65535ull;
                                c.r[a1].d[0] = palabra_s2;
                                li(c, v1, c.r[a0].w[0] << 3);
                                li(c, v1, c.r[v1].w[0] - c.r[a0].w[0]);
                                li(c, v1, c.r[v1].w[0] << 2);
                                g.cycles(8);
                                li(c, a0, c.r[v0].w[0] + c.r[v1].w[0]);
                                co_await g.invoke(0x0013EA50u, 0x001512F0u);
                                c.r[v0].d[0] = g.read16(static_cast<std::uint32_t>(palabra_s2) + 52u);
                                li(c, v1, static_cast<std::uint32_t>(indice_s1) + 1u);
                                indice_s1 = c.r[v1].d[0] & 65535ull;
                                c.r[v0].d[0] = static_cast<std::int64_t>(indice_s1) < c.r[v0].sd[0] ? 1ull : 0ull;
                                g.cycles(6);
                                seguir_interno = c.r[v0].d[0] != 0ull;
                                if (seguir_interno) { co_await g.loop(0x001512D0u); }
                            } while (seguir_interno);
                        }
                        li(c, a0, g.read32(static_cast<std::uint32_t>(palabra_s2) + 56u));
                        c.r[a1].sd[0] = static_cast<std::int32_t>(0x00140000u);
                        g.cycles(4);
                        li(c, a1, c.r[a1].w[0] - 4816u);
                        co_await g.invoke(0x00101F90u, 0x00151318u);
                        g.write32(static_cast<std::uint32_t>(palabra_s2) + 56u, 0u);
                        g.cycles(2);
                    }
                    g.write16(static_cast<std::uint32_t>(palabra_s2) + 52u, static_cast<std::uint16_t>(0u));
                    c.r[v0].d[0] = 0ull | 65535ull;
                    g.write16(static_cast<std::uint32_t>(palabra_s2) + 50u, static_cast<std::uint16_t>(c.r[v0].w[0]));
                    g.write16(static_cast<std::uint32_t>(palabra_s2) + 48u, static_cast<std::uint16_t>(0u));
                    g.cycles(4);
                }
                li(c, a0, g.read32(direccion_s0));
                g.cycles(3);
                if (c.r[a0].d[0] != 0ull) {
                    metodo = g.read32(c.r[a0].w[0]);
                    metodo = g.read32(metodo + 8u);
                    g.cycles(4);
                    li(c, a1, 1u);
                    co_await g.invoke(metodo, 0x0015134Cu);
                    g.cycles(1);
                }
                g.write32(direccion_s0, 0u);
                c.r[v0].d[0] = g.read16(static_cast<std::uint32_t>(objeto) + 264u);
                li(c, v1, static_cast<std::uint32_t>(indice_s3) + 1u);
                indice_s3 = c.r[v1].d[0] & 65535ull;
                c.r[v0].d[0] = static_cast<std::int64_t>(indice_s3) < c.r[v0].sd[0] ? 1ull : 0ull;
                g.cycles(7);
                seguir_externo = c.r[v0].d[0] != 0ull;
                if (seguir_externo) { co_await g.loop(0x00151294u); }
            } while (seguir_externo);
            g.cycles(1);
        }
        g.cycles(2);
        li(c, a0, g.read32(static_cast<std::uint32_t>(objeto) + 272u));
        co_await g.invoke(0x00100380u, 0x00151378u);
        g.write32(static_cast<std::uint32_t>(objeto) + 272u, 0u);
        g.cycles(1);
    }
    g.write32(static_cast<std::uint32_t>(objeto) + 260u, 0u);
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x3F800000u);
    g.write16(static_cast<std::uint32_t>(objeto) + 264u, static_cast<std::uint16_t>(0u));
    g.write8(static_cast<std::uint32_t>(objeto) + 266u, static_cast<std::uint8_t>(0u));
    g.write32(static_cast<std::uint32_t>(objeto) + 268u, c.r[v0].w[0]);
    g.cycles(7);
    li(c, a0, g.read32(static_cast<std::uint32_t>(objeto) + 256u));
    co_await g.invoke(0x0013EEA0u, 0x00151398u);
    g.cycles(8);
    co_return c.r[v0].d[0];
}

// FUN_00152280: corrutina traducida del original; llama a FUN_003181F0; tiene saltos hacia atras.
Task FUN_00152280(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t fp1 = c.f[1];
    std::uint32_t saved0 = c.r[s0].w[0];
    std::uint64_t saved1 = c.r[s1].d[0];
    std::uint64_t saved2 = c.r[s2].d[0];
    std::uint64_t saved3 = c.r[s3].d[0];
    std::uint64_t objeto = c.r[s4].d[0];
    std::uint32_t fp20 = c.f[20];
    std::uint32_t fp21 = c.f[21];
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x3F800000u);
    objeto = c.r[a0].d[0];
    saved3 = 0ull;
    saved2 = word(3u);
    saved1 = 0ull;
    fp20 = c.r[v0].w[0];
    fp21 = c.f[12];
    g.cycles(16);
L_001522C0:
    c.r[v0].d[0] = saved1 & 65535ull;
    li(c, v0, c.r[v0].w[0] << 4);
    saved0 = static_cast<std::uint32_t>(objeto) + c.r[v0].w[0];
    li(c, v0, g.read32((saved0)));
    g.cycles(6);
    { const bool t = c.r[v0].d[0] != 0ull; c.r[a0].d[0] = 0ull; if (t) { goto L_00152334; } }
L_001522D8:
    c.r[v1].d[0] = saved1 & 65535ull;
    g.cycles(3);
    if (c.r[v1].d[0] == 0ull) {
        saved3 = c.r[a0].d[0] & 255ull;
        g.cycles(1);
    }
    li(c, v0, g.read32((saved0)));
    g.cycles(3);
    if (c.r[v0].d[0] == 0ull) {
        g.cycles(2);
        saved2 = word(c.r[v1].w[0] - 1u);
        co_await g.loop(0x00152308u);
    } else {
        li(c, v0, static_cast<std::uint32_t>(saved1) + 1u);
        saved1 = c.r[v0].d[0] & 65535ull;
        c.r[v0].d[0] = static_cast<std::int64_t>(saved1) < 4ll ? 1ull : 0ull;
        g.cycles(5);
        { const bool t = c.r[v0].d[0] != 0ull; if (t) { co_await g.loop(0x001522C0u); goto L_001522C0; } }
    }
    g.cycles(2);
    if (static_cast<std::int64_t>(saved2) >= 0) {
        li(c, v0, static_cast<std::uint32_t>(saved2) << 4);
        li(c, v0, static_cast<std::uint32_t>(objeto) + c.r[v0].w[0]);
        c.f[0] = g.read32((c.r[v0].w[0] + 4u));
        c.f[0] = fp::ee::add(c.fcr31, c.f[0], fp20);
        g.write32((c.r[v0].w[0] + 4u), c.f[0]);
        li(c, v0, g.read32((c.r[v0].w[0])));
        g.write32((c.r[v0].w[0] + 32u), c.f[0]);
        g.cycles(7);
    }
    g.cycles(2);
    c.r[v0].d[0] = saved3;
    g.cycles(10);
    { co_return c.r[v0].d[0]; }
L_00152334:
    c.f[0] = g.read32((saved0 + 12u));
    fp1 = fp::ee::add(c.fcr31, c.f[0], fp21);
    g.write32((saved0 + 12u), fp1);
    c.f[0] = g.read32((saved0 + 8u));
    fpu_compare(c, fp::key(fp1) < fp::key(c.f[0]));
    g.cycles(7);
    if ((c.fcr31 & kFpuCondition) == 0) {
        c.f[0] = g.read32((saved0 + 8u));
        g.write32((saved0 + 12u), c.f[0]);
        g.write32((saved0 + 4u), fp20);
        fp20 = 0u;
        g.cycles(6);
    } else {
        fp1 = g.read32((saved0 + 12u));
        c.f[0] = g.read32((saved0 + 8u));
        c.f[0] = fp::ee::div(c.fcr31, fp1, c.f[0]);
        c.f[0] = fp::ee::mul(c.fcr31, fp20, c.f[0]);
        fp20 = fp::ee::sub(c.fcr31, fp20, c.f[0]);
        g.write32((saved0 + 4u), c.f[0]);
        g.cycles(6);
    }
    li(c, v0, g.read32((saved0)));
    fp1 = g.read32((saved0 + 4u));
    c.f[0] = 0u;
    g.write32((c.r[v0].w[0] + 32u), fp1);
    fp1 = g.read32((saved0 + 4u));
    fpu_compare(c, fp::key(c.f[0]) == fp::key(fp1));
    g.cycles(9);
    { const bool t = (c.fcr31 & kFpuCondition) != 0; if (t) { co_await g.loop(0x001522D8u); goto L_001522D8; } }
    li(c, a0, g.read32((saved0)));
    g.cycles(3);
    { c.f[12] = fp21; co_await g.invoke(0x003181F0u, 0x001523B0u); }
    g.cycles(2);
    { c.r[a0].d[0] = c.r[v0].d[0] & 255ull; co_await g.loop(0x001522D8u); goto L_001522D8; }
}

// FUN_0015A600: a0 = objeto, a1 = arg1. Llama a FUN_0013EE30 con la palabra en (palabra en objeto+0)+256;
// si retorna 1 termina con ese v0. Si no, y arg1 es 0, llama a get_game_001363C0 y usa la palabra en v0+12
// como arg1. Con la palabra en (palabra en (palabra en objeto+0)+256)+4 igual a 2, 1 o 0 llama a FUN_003219E0
// (a1 = 0, 2 o 1) con la palabra en arg1+208 y a FUN_00321C40 (a2 = palabra en (palabra en v0)+16); a1 =
// objeto+4 leido o 0. Antes llama a FUN_002B7520 (a0 = 0x00520000 + 30064). Termina con FUN_00150640 (a1 =
// arg1, a2 = 0) y escribe 0 en el byte y 1 en la palabra de la palabra en (palabra en objeto+8)+12. Retorna
// el v0 de FUN_00150640 (o el de FUN_0013EE30).
Task FUN_0015A600(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t objeto = c.r[a0].d[0];
    const std::uint32_t objeto32 = c.r[a0].w[0];
    li(c, v0, g.read32((c.r[a0].w[0])));
    li(c, a0, g.read32((c.r[v0].w[0] + 256u)));
    g.cycles(10);
    std::uint64_t arg1 = c.r[a1].d[0];
    co_await g.invoke(0x0013EE30u, 0x0015A628u);
    li(c, v1, 1u);
    g.cycles(3);
    if (c.r[v0].d[0] == c.r[v1].d[0]) {
        g.cycles(1);
        g.cycles(5);
        { co_return c.r[v0].d[0]; }
    }
    g.cycles(2);
    if (arg1 == 0ull) {
        g.cycles(2);
        co_await g.invoke(0x001363C0u, 0x0015A708u);
        g.cycles(2);
        arg1 = word(g.read32((c.r[v0].w[0] + 12u)));
        co_await g.loop(0x0015A63Cu);
    }
    g.cycles(2);
    c.r[a1].d[0] = objeto;
    if (objeto != 0ull) {
        g.cycles(2);
        li(c, a1, g.read32((objeto32 + 4u)));
    }
    c.r[a0].sd[0] = static_cast<std::int32_t>(0x00520000u);
    g.cycles(3);
    { li(c, a0, c.r[a0].w[0] + 30064u); co_await g.invoke(0x002B7520u, 0x0015A71Cu); }
    li(c, v1, g.read32((objeto32)));
    li(c, v0, 2u);
    li(c, v1, g.read32((c.r[v1].w[0] + 256u)));
    li(c, v1, g.read32((c.r[v1].w[0] + 4u)));
    g.cycles(6);
    // Parametros de las llamadas a FUN_003219E0 / FUN_00321C40 segun la palabra leida (2, 1, 0 u otra: sin llamadas).
    std::uint32_t valor_a1 = 0u;
    std::uint32_t retorno_a = 0u;
    std::uint32_t retorno_b = 0u;
    bool llamar = true;
    bool ciclos_dos_despues = false;
    bool ciclo_uno_final = true;
    if (c.r[v1].d[0] == c.r[v0].d[0]) {
        co_await g.loop(0x0015A6ACu);
        valor_a1 = 0u;
        retorno_a = 0x0015A6C4u;
        retorno_b = 0x0015A6D4u;
    } else {
        li(c, v0, 1u);
        g.cycles(3);
        if (c.r[v1].d[0] == c.r[v0].d[0]) {
            co_await g.loop(0x0015A67Cu);
            valor_a1 = 2u;
            retorno_a = 0x0015A694u;
            retorno_b = 0x0015A6A4u;
            ciclos_dos_despues = true;
        } else {
            g.cycles(2);
            if (c.r[v1].d[0] == 0ull) {
                co_await g.loop(0x0015A64Cu);
                valor_a1 = 1u;
                retorno_a = 0x0015A664u;
                retorno_b = 0x0015A674u;
                ciclos_dos_despues = true;
                ciclo_uno_final = false;
            } else {
                g.cycles(2);
                co_await g.loop(0x0015A6D4u);
                llamar = false;
            }
        }
    }
    if (llamar) {
        g.cycles(2);
        std::uint64_t objeto_cuatro = objeto;
        if (objeto != 0ull) {
            objeto_cuatro = word(g.read32((objeto32 + 4u)));
            g.cycles(1);
        }
        li(c, a0, g.read32((static_cast<std::uint32_t>(arg1) + 208u)));
        g.cycles(3);
        { li(c, a1, valor_a1); co_await g.invoke(0x003219E0u, retorno_a); }
        li(c, a0, g.read32((c.r[v0].w[0])));
        li(c, a2, g.read32((c.r[a0].w[0] + 16u)));
        g.cycles(4);
        { c.r[a1].d[0] = objeto_cuatro; co_await g.invoke(0x00321C40u, retorno_b); }
        if (ciclos_dos_despues) {
            g.cycles(2);
        }
    }
    li(c, a0, g.read32((objeto32)));
    if (ciclo_uno_final) {
        g.cycles(1);
    }
    c.r[a1].d[0] = arg1;
    g.cycles(3);
    { c.r[a2].d[0] = 0ull; co_await g.invoke(0x00150640u, 0x0015A6E4u); }
    li(c, a0, g.read32((objeto32 + 8u)));
    li(c, v1, 1u);
    li(c, a0, g.read32((c.r[a0].w[0] + 12u)));
    g.write8((c.r[a0].w[0] + 8u), static_cast<std::uint8_t>(0u));
    g.write32((c.r[a0].w[0]), c.r[v1].w[0]);
    g.cycles(7);
    g.cycles(5);
    { co_return c.r[v0].d[0]; }
}

// FUN_00188800: a0 = objeto, a1 = argumento. Llama FUN_0013EE30 con a0 = palabra en +256 de la palabra en objeto+4. Si
// el resultado no es 1: si el argumento es 0 llama get_game_001363C0 y lo toma de la palabra en +12 del resultado;
// segun
// la palabra en +4 de la palabra en +256 de la palabra en objeto+4 (2, 1, 0 u otra) llama FUN_003219E0 con a1 = 0,
// 2 o 1
// y FUN_00321C40, o salta directo; luego llama FUN_002B7520 y FUN_00150640 y escribe 1 en la palabra del objeto en +76
// de la palabra en objeto+0 y 0 en el byte +8 de la misma. Retorna el v0 de la ultima llamada.
Task FUN_00188800(Guest &g) {
    Cpu &c = *g.c;
    std::uint64_t argumento = c.r[s0].d[0];
    std::uint64_t valor_s2 = c.r[s2].d[0];
    const std::uint64_t objeto = c.r[a0].d[0];
    li(c, v0, g.read32(c.r[a0].w[0] + 4u));
    li(c, a0, g.read32(c.r[v0].w[0] + 256u));
    g.cycles(10);
    argumento = c.r[a1].d[0];
    co_await g.invoke(0x0013EE30u, 0x00188828u);
    li(c, v1, 1u);
    g.cycles(3);
    if (c.r[v0].d[0] != c.r[v1].d[0]) {
        g.cycles(2);
        if (argumento == 0ull) {
            g.cycles(2);
            co_await g.invoke(0x001363C0u, 0x00188948u);
            g.cycles(2);
            argumento = word(g.read32(c.r[v0].w[0] + 12u));
            co_await g.loop(0x0018883Cu);
        }
        li(c, v1, g.read32(static_cast<std::uint32_t>(objeto) + 4u));
        li(c, v0, 2u);
        li(c, v1, g.read32(c.r[v1].w[0] + 256u));
        li(c, v1, g.read32(c.r[v1].w[0] + 4u));
        g.cycles(6);
        bool directo = false;
        if (c.r[v1].d[0] != c.r[v0].d[0]) {
            li(c, v0, 1u);
            g.cycles(3);
            if (c.r[v1].d[0] != c.r[v0].d[0]) {
                g.cycles(2);
                if (c.r[v1].d[0] != 0ull) {
                    g.cycles(2);
                    directo = true;
                } else {
                    g.cycles(2);
                    valor_s2 = objeto;
                    if (objeto != 0ull) {
                        valor_s2 = word(g.read32(static_cast<std::uint32_t>(objeto) + 8u));
                        g.cycles(1);
                    }
                    li(c, a0, g.read32(static_cast<std::uint32_t>(argumento) + 208u));
                    g.cycles(3);
                    li(c, a1, 1u);
                    co_await g.invoke(0x003219E0u, 0x00188888u);
                    li(c, a0, g.read32(c.r[v0].w[0]));
                    li(c, a2, g.read32(c.r[a0].w[0] + 16u));
                    g.cycles(4);
                    c.r[a1].d[0] = valor_s2;
                    co_await g.invoke(0x00321C40u, 0x00188898u);
                    g.cycles(2);
                }
            } else {
                g.cycles(2);
                valor_s2 = objeto;
                if (objeto != 0ull) {
                    valor_s2 = word(g.read32(static_cast<std::uint32_t>(objeto) + 8u));
                    g.cycles(1);
                }
                li(c, a0, g.read32(static_cast<std::uint32_t>(argumento) + 208u));
                g.cycles(3);
                li(c, a1, 2u);
                co_await g.invoke(0x003219E0u, 0x001888B8u);
                li(c, a0, g.read32(c.r[v0].w[0]));
                li(c, a2, g.read32(c.r[a0].w[0] + 16u));
                g.cycles(4);
                c.r[a1].d[0] = valor_s2;
                co_await g.invoke(0x00321C40u, 0x001888C8u);
                g.cycles(2);
            }
        } else {
            g.cycles(2);
            valor_s2 = objeto;
            if (objeto != 0ull) {
                valor_s2 = word(g.read32(static_cast<std::uint32_t>(objeto) + 8u));
                g.cycles(1);
            }
            li(c, a0, g.read32(static_cast<std::uint32_t>(argumento) + 208u));
            g.cycles(3);
            c.r[a1].d[0] = 0ull;
            co_await g.invoke(0x003219E0u, 0x001888E8u);
            li(c, a0, g.read32(c.r[v0].w[0]));
            li(c, a2, g.read32(c.r[a0].w[0] + 16u));
            g.cycles(4);
            c.r[a1].d[0] = valor_s2;
            co_await g.invoke(0x00321C40u, 0x001888F8u);
        }
        c.r[a1].d[0] = objeto;
        if (!directo) {
            g.cycles(1);
        }
        g.cycles(2);
        if (objeto != 0ull) {
            li(c, a1, g.read32(static_cast<std::uint32_t>(objeto) + 8u));
            g.cycles(1);
        }
        c.r[a0].sd[0] = static_cast<std::int32_t>(0x00520000u);
        g.cycles(3);
        li(c, a0, c.r[a0].w[0] + 30064u);
        co_await g.invoke(0x002B7520u, 0x00188914u);
        li(c, a0, g.read32(static_cast<std::uint32_t>(objeto) + 4u));
        c.r[a1].d[0] = argumento;
        g.cycles(4);
        c.r[a2].d[0] = 0ull;
        co_await g.invoke(0x00150640u, 0x00188924u);
        li(c, a0, g.read32(static_cast<std::uint32_t>(objeto)));
        li(c, v1, 1u);
        li(c, a0, g.read32(c.r[a0].w[0] + 76u));
        g.write8(c.r[a0].w[0] + 8u, static_cast<std::uint8_t>(0u));
        g.write32(c.r[a0].w[0], c.r[v1].w[0]);
        g.cycles(7);
    } else {
        g.cycles(1);
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_00324E80: a0 = objeto. Llama FUN_00321C40 (a0 = palabra en +68 de la palabra en gp-28648, a1 = objeto) y por la
// tabla de la palabra en objeto+52 (offset 12) y, si el byte en objeto+324 no es 0, por la tabla de objeto+72 (offset
// 16, a0 = objeto+64). Copia las palabras en objeto+272..284 a sp+112 y sp+120 y a sp+128 y sp+136; si la palabra en
// objeto+280 es mayor que 0 la recorre en trozos de 64 llamando por la tabla de objeto+216 (offset 16, a0 = objeto+208)
// tras guardar 16 bytes en objeto+272 y objeto+280. Al final guarda 16 bytes en objeto+272 y objeto+280 y llama por la
// tabla de objeto+120 (offset 16, a0 = objeto+112). Retorna el v0 de la ultima llamada.
Task FUN_00324E80(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t metodo = c.r[t9].w[0];
    std::uint32_t direccion_s1 = c.r[s1].w[0];
    std::uint32_t direccion_s2 = c.r[s2].w[0];
    std::uint32_t direccion_s3 = c.r[s3].w[0];
    std::uint64_t trozos_s4 = c.r[s4].d[0];
    std::uint64_t resto_s5 = c.r[s5].d[0];
    li(c, v0, g.read32(c.r[gp].w[0] - 28648u));
    const std::uint64_t objeto = c.r[a0].d[0];
    li(c, a0, g.read32(c.r[v0].w[0] + 68u));
    li(c, a2, g.read32(c.r[a0].w[0] + 16u));
    g.cycles(14);
    c.r[a1].d[0] = objeto;
    co_await g.invoke(0x00321C40u, 0x00324EB8u);
    metodo = g.read32(static_cast<std::uint32_t>(objeto) + 52u);
    c.r[a0].d[0] = objeto;
    metodo = g.read32(metodo + 12u);
    g.cycles(5);
    c.r[a1].d[0] = objeto;
    co_await g.invoke(metodo, 0x00324ECCu);
    c.r[v1].d[0] = g.read8(static_cast<std::uint32_t>(objeto) + 324u);
    g.cycles(3);
    if (c.r[v1].d[0] != 0ull) {
        metodo = g.read32(static_cast<std::uint32_t>(objeto) + 72u);
        li(c, a0, static_cast<std::uint32_t>(objeto) + 64u);
        metodo = g.read32(metodo + 16u);
        g.cycles(5);
        c.r[a1].d[0] = objeto;
        co_await g.invoke(metodo, 0x00324EECu);
        li(c, a0, g.read32(static_cast<std::uint32_t>(objeto) + 272u));
        direccion_s1 = c.r[sp].w[0] + 136u;
        li(c, v1, g.read32(static_cast<std::uint32_t>(objeto) + 276u));
        direccion_s2 = c.r[sp].w[0] + 120u;
        resto_s5 = word(g.read32(static_cast<std::uint32_t>(objeto) + 280u));
        li(c, v0, g.read32(static_cast<std::uint32_t>(objeto) + 284u));
        g.write32(c.r[sp].w[0] + 128u, c.r[a0].w[0]);
        g.write32(c.r[sp].w[0] + 112u, c.r[a0].w[0]);
        g.write32(c.r[sp].w[0] + 132u, c.r[v1].w[0]);
        g.write32(c.r[sp].w[0] + 116u, c.r[v1].w[0]);
        g.write32(direccion_s1, static_cast<std::uint32_t>(resto_s5));
        g.write32(c.r[sp].w[0] + 140u, c.r[v0].w[0]);
        g.write32(c.r[sp].w[0] + 124u, c.r[v0].w[0]);
        g.cycles(15);
        g.write32(direccion_s2, static_cast<std::uint32_t>(resto_s5));
        if (static_cast<std::int64_t>(resto_s5) > 0) {
            g.cycles(2);
            trozos_s4 = word(static_cast<std::uint32_t>(static_cast<std::int32_t>(static_cast<std::uint32_t>(resto_s5)) >> 6));
            if (static_cast<std::int64_t>(resto_s5) < 0) {
                li(c, v0, static_cast<std::uint32_t>(resto_s5) + 63u);
                trozos_s4 = word(static_cast<std::uint32_t>(static_cast<std::int32_t>(c.r[v0].w[0]) >> 6));
                g.cycles(2);
            }
            direccion_s3 = c.r[sp].w[0] + 120u;
            g.cycles(1);
            bool seguir;
            do {
                g.cycles(2);
                c.r[v0].d[0] = resto_s5 & 63ull;
                if (trozos_s4 != 0ull) {
                    g.cycles(2);
                    li(c, v0, 64u);
                } else {
                    g.cycles(2);
                    if (static_cast<std::int64_t>(resto_s5) < 0) {
                        g.cycles(2);
                        if (c.r[v0].d[0] != 0ull) {
                            li(c, v0, c.r[v0].w[0] - 64u);
                            g.cycles(1);
                        }
                    }
                }
                g.write32(direccion_s2, c.r[v0].w[0]);
                li(c, a0, static_cast<std::uint32_t>(objeto) + 208u);
                c.r[v1].d[0] = ld64(c.r[sp].w[0] + 112u);
                c.r[v0].d[0] = ld64(direccion_s3);
                st64(static_cast<std::uint32_t>(objeto) + 272u, c.r[v1].d[0]);
                st64(static_cast<std::uint32_t>(objeto) + 280u, c.r[v0].d[0]);
                metodo = g.read32(static_cast<std::uint32_t>(objeto) + 216u);
                metodo = g.read32(metodo + 16u);
                g.cycles(10);
                c.r[a1].d[0] = objeto;
                co_await g.invoke(metodo, 0x00324F88u);
                li(c, v0, g.read32(c.r[sp].w[0] + 112u));
                resto_s5 = word(static_cast<std::uint32_t>(resto_s5) - 64u);
                trozos_s4 = word(static_cast<std::uint32_t>(trozos_s4) - 1u);
                li(c, v0, c.r[v0].w[0] + 64u);
                g.cycles(6);
                seguir = static_cast<std::int64_t>(resto_s5) > 0;
                g.write32(c.r[sp].w[0] + 112u, c.r[v0].w[0]);
                if (seguir) { co_await g.loop(0x00324F3Cu); }
            } while (seguir);
        }
        c.r[v0].d[0] = ld64(direccion_s1);
        li(c, a0, static_cast<std::uint32_t>(objeto) + 112u);
        c.r[v1].d[0] = ld64(c.r[sp].w[0] + 128u);
        st64(static_cast<std::uint32_t>(objeto) + 280u, c.r[v0].d[0]);
        st64(static_cast<std::uint32_t>(objeto) + 272u, c.r[v1].d[0]);
        metodo = g.read32(static_cast<std::uint32_t>(objeto) + 120u);
        metodo = g.read32(metodo + 16u);
        g.cycles(9);
        c.r[a1].d[0] = objeto;
        co_await g.invoke(metodo, 0x00324FC4u);
    }
    g.cycles(9);
    co_return c.r[v0].d[0];
}

// FUN_00329D90 y FUN_0032CFE0 comparten el cuerpo: a0 = objeto, a1 = destino de las llamadas. Mientras la posicion
// acumulada sea menor que (palabra de 16 bits en objeto+28) - 2, recorre bloques de min(resto, palabra en objeto+80)
// elementos: escribe la palabra de 64 bits en objeto+48 y llama FUN_00325650; luego FUN_00319760, FUN_003255F0,
// FUN_003196B0, FUN_003255F0 y FUN_003168B0. Retorna el v0 de la ultima llamada.
struct Graf9D90Params {
    std::uint32_t ret_325650;
    std::uint32_t ret_319760;
    std::uint32_t a3_primera;
    std::uint32_t ret_3255F0_a;
    std::uint32_t ret_3196B0;
    std::uint32_t v0_segunda;
    std::uint32_t or_segunda;
    std::uint32_t ret_3255F0_b;
    std::uint32_t ret_3168B0;
    std::uint32_t loop_destino;
};

static Task graf_9d90_helper(Guest &g, Graf9D90Params p) {
    Cpu &c = *g.c;
    const std::uint64_t objeto = c.r[a0].d[0];
    const std::uint32_t obj = static_cast<std::uint32_t>(objeto);
    const std::uint64_t destino = c.r[a1].d[0];
    c.r[a1].d[0] = g.read16((c.r[a0].w[0] + 28u));
    li(c, v1, c.r[a1].w[0] - 2u);
    g.cycles(14);
    std::uint64_t pos = 0ull;
    if (0ll < c.r[v1].sd[0]) {
        bool seguir;
        do {
            li(c, a0, g.read32((obj + 80u)));
            li(c, v0, static_cast<std::uint32_t>(pos) + c.r[a0].w[0]);
            const bool completo = c.r[v0].sd[0] < c.r[a1].sd[0];
            g.cycles(5);
            if (completo) {
                g.cycles(2);
                li(c, v0, c.r[a0].w[0] << 2);
            } else {
                li(c, a0, c.r[a1].w[0] - static_cast<std::uint32_t>(pos));
                li(c, v0, c.r[a0].w[0] << 2);
                g.cycles(2);
            }
            c.r[v1].d[0] = c.r[a0].d[0] << 32;
            li(c, v0, c.r[v0].w[0] - 1u);
            c.r[v1].d[0] = static_cast<std::uint64_t>(c.r[v1].sd[0] >> 32);
            li(c, v0, c.r[v0].w[0] >> 4);
            c.r[t0].d[0] = ld64((obj + 48u));
            li(c, v0, c.r[v0].w[0] + 1u);
            c.r[t1].d[0] = c.r[v1].d[0] & 32767ull;
            li(c, v0, c.r[v0].w[0] << 4);
            li(c, v1, 0u - 32768u);
            const std::uint32_t cuenta = c.r[v0].w[0] >> 2;
            c.r[a0].d[0] = destino;
            c.r[v0].sd[0] = static_cast<std::int32_t>(0x01000000u);
            li(c, a1, obj + 48u);
            c.r[a3].d[0] = c.r[v0].d[0] | 257ull;
            li(c, a2, 16u);
            c.r[v0].sd[0] = static_cast<std::int32_t>(0x6C010000u);
            c.r[v1].d[0] = c.r[t0].d[0] & c.r[v1].d[0];
            c.r[t0].d[0] = c.r[v0].d[0] | 32768ull;
            c.r[v0].d[0] = c.r[v1].d[0] | c.r[t1].d[0];
            g.cycles(21);
            st64((obj + 48u), c.r[v0].d[0]);
            co_await g.invoke(0x00325650u, p.ret_325650);
            c.r[v0].d[0] = g.read8((obj + 40u));
            mmi::mult(c, 0, cuenta, c.r[v0].w[0]);
            const std::uint64_t producto = c.lo.d[0];
            c.r[a0].d[0] = objeto;
            g.cycles(5);
            c.r[a1].d[0] = pos;
            co_await g.invoke(0x00319760u, p.ret_319760);
            c.r[a1].d[0] = c.r[v0].d[0];
            li(c, v1, static_cast<std::uint32_t>(producto) << 16);
            c.r[v0].sd[0] = static_cast<std::int32_t>(0x6C000000u);
            li(c, a2, static_cast<std::uint32_t>(producto) << 4);
            c.r[v0].d[0] = c.r[v0].d[0] | 32769ull;
            c.r[a0].d[0] = destino;
            c.r[t0].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
            c.r[v0].sd[0] = static_cast<std::int32_t>(0x01000000u);
            g.cycles(10);
            c.r[a3].d[0] = c.r[v0].d[0] | static_cast<std::uint64_t>(p.a3_primera);
            co_await g.invoke(0x003255F0u, p.ret_3255F0_a);
            c.r[a0].d[0] = objeto;
            g.cycles(3);
            c.r[a1].d[0] = pos;
            co_await g.invoke(0x003196B0u, p.ret_3196B0);
            c.r[a1].d[0] = c.r[v0].d[0];
            li(c, v1, cuenta << 16);
            c.r[v0].sd[0] = static_cast<std::int32_t>(p.v0_segunda);
            li(c, a2, cuenta << 3);
            c.r[v0].d[0] = c.r[v0].d[0] | static_cast<std::uint64_t>(p.or_segunda);
            c.r[a0].d[0] = destino;
            c.r[t0].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
            c.r[v0].sd[0] = static_cast<std::int32_t>(0x01000000u);
            g.cycles(10);
            c.r[a3].d[0] = c.r[v0].d[0] | 257ull;
            co_await g.invoke(0x003255F0u, p.ret_3255F0_b);
            c.r[a0].d[0] = objeto;
            g.cycles(3);
            c.r[a1].d[0] = destino;
            co_await g.invoke(0x003168B0u, p.ret_3168B0);
            li(c, v1, g.read32((obj + 80u)));
            c.r[a1].d[0] = g.read16((obj + 28u));
            li(c, v1, c.r[v1].w[0] - 2u);
            pos = word(static_cast<std::uint32_t>(pos) + c.r[v1].w[0]);
            li(c, v1, c.r[a1].w[0] - 2u);
            c.r[v1].d[0] = static_cast<std::int64_t>(pos) < c.r[v1].sd[0] ? 1ull : 0ull;
            g.cycles(8);
            seguir = c.r[v1].d[0] != 0ull;
            if (seguir) { co_await g.loop(p.loop_destino); }
        } while (seguir);
    }
    g.cycles(8);
    co_return c.r[v0].d[0];
}

Task FUN_00329D90(Guest &g) {
    return graf_9d90_helper(g, Graf9D90Params{0x00329E40u, 0x00329E54u, 514u, 0x00329E7Cu, 0x00329E88u,
                                              0x6D000000u, 49369u, 0x00329EB0u, 0x00329EBCu, 0x00329DC8u});
}

Task FUN_0032CFE0(Guest &g) {
    return graf_9d90_helper(g, Graf9D90Params{0x0032D090u, 0x0032D0A4u, 257u, 0x0032D0CCu, 0x0032D0D8u,
                                              0x7D000000u, 49153u, 0x0032D100u, 0x0032D10Cu, 0x0032D018u});
}

// FUN_0014ED10: a0 = objeto, a1 = arg1. Si objeto es 0 retorna 0. Si no, escribe en objeto+276 el valor 0x004C0000
// - 23600 y en la palabra en objeto+256 (+16 y +20), objeto+432 y objeto+760 valores 0x004C0000 menos 23472,
// 23528 y 23496, y llama por la tabla de la palabra en objeto+276 (offset 12). Si objeto+704 no es 0 escribe
// 0x004C0000 - 23432 en objeto+760 y llama a FUN_00152840 y FUN_00318090 (a1 = 0). Llama a FUN_003190F0 con
// objeto+288, repite las escrituras con 0x004C0000 menos 23408 y 23336 (objeto+276 y palabra en objeto+256)
// y llama por la tabla de objeto+276 (offset 12), a FUN_0031C500 (objeto+32, a1 = -1) y FUN_00321DF0 (objeto+4,
// a1 = 0). Si 16 bits de arg1 son positivos llama a operator_delete_00100400 con objeto. Retorna objeto.
Task FUN_0014ED10(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t objeto = c.r[a0].d[0];
    const std::uint32_t objeto32 = c.r[a0].w[0];
    g.cycles(7);
    const std::uint64_t arg1 = c.r[a1].d[0];
    if (objeto == 0ull) {
        g.cycles(2);
        c.r[v0].d[0] = objeto;
        g.cycles(5);
        { co_return c.r[v0].d[0]; }
    }
    li(c, v0, 0x004C0000u - 23600u);
    g.write32((objeto32 + 276u), c.r[v0].w[0]);
    li(c, a2, g.read32((objeto32 + 256u)));
    li(c, a3, 0x004C0000u - 23472u);
    li(c, a1, 0x004C0000u - 23528u);
    li(c, v1, 0x004C0000u - 23496u);
    li(c, v0, objeto32 + 880u);
    g.write32((c.r[a2].w[0] + 16u), c.r[a3].w[0]);
    g.write32((objeto32 + 432u), c.r[a1].w[0]);
    g.write32((objeto32 + 760u), c.r[v1].w[0]);
    li(c, v1, g.read32((objeto32 + 256u)));
    li(c, v0, c.r[v0].w[0] - c.r[v1].w[0]);
    g.write32((c.r[v1].w[0] + 20u), c.r[v0].w[0]);
    std::uint32_t metodo = g.read32((c.r[a0].w[0] + 276u));
    metodo = g.read32((metodo + 12u));
    g.cycles(21);
    co_await g.invoke(metodo, 0x0014ED80u);
    li(c, a0, objeto32 + 704u);
    g.cycles(3);
    if (c.r[a0].d[0] != 0ull) {
        li(c, v0, 0x004C0000u - 23432u);
        g.cycles(4);
        { g.write32((objeto32 + 760u), c.r[v0].w[0]); co_await g.invoke(0x00152840u, 0x0014EE60u); }
        li(c, a0, objeto32 + 704u);
        g.cycles(3);
        { c.r[a1].d[0] = 0ull; co_await g.invoke(0x00318090u, 0x0014EE6Cu); }
        g.cycles(2);
        li(c, a0, objeto32 + 288u);
        co_await g.loop(0x0014ED90u);
    } else {
        li(c, a0, objeto32 + 288u);
        g.cycles(1);
    }
    g.cycles(2);
    { c.r[a1].d[0] = 0ull; co_await g.invoke(0x003190F0u, 0x0014ED98u); }
    g.cycles(2);
    li(c, v0, 0x004C0000u - 23408u);
    li(c, a1, 0x004C0000u - 23336u);
    g.write32((objeto32 + 276u), c.r[v0].w[0]);
    li(c, v1, g.read32((objeto32 + 256u)));
    li(c, v0, objeto32 + 280u);
    g.write32((c.r[v1].w[0] + 16u), c.r[a1].w[0]);
    li(c, v1, g.read32((objeto32 + 256u)));
    li(c, v0, c.r[v0].w[0] - c.r[v1].w[0]);
    g.write32((c.r[v1].w[0] + 20u), c.r[v0].w[0]);
    metodo = g.read32((objeto32 + 276u));
    metodo = g.read32((metodo + 12u));
    g.cycles(15);
    { c.r[a0].d[0] = objeto; co_await g.invoke(metodo, 0x0014EDDCu); }
    g.cycles(2);
    li(c, a0, objeto32 + 32u);
    g.cycles(3);
    { li(c, a1, 0u - 1u); co_await g.invoke(0x0031C500u, 0x0014EDF0u); }
    g.cycles(2);
    li(c, a0, objeto32 + 4u);
    g.cycles(3);
    { c.r[a1].d[0] = 0ull; co_await g.invoke(0x00321DF0u, 0x0014EE04u); }
    g.cycles(2);
    g.cycles(2);
    if (arg1 == 0ull) {
        co_await g.loop(0x0014EE30u);
    } else {
        g.cycles(2);
        li(c, a0, objeto32 + 880u);
        co_await g.loop(0x0014EE0Cu);
        g.cycles(2);
        if (c.r[a0].d[0] != 0ull) {
            li(c, v0, 0x004C0000u - 26128u);
            g.write32((objeto32 + 896u), c.r[v0].w[0]);
            metodo = g.read32((c.r[a0].w[0] + 16u));
            metodo = g.read32((metodo + 12u));
            g.cycles(7);
            co_await g.invoke(metodo, 0x0014EE30u);
        }
    }
    c.r[v0].d[0] = arg1 << 48;
    c.r[v0].d[0] = static_cast<std::uint64_t>(c.r[v0].sd[0] >> 48);
    g.cycles(4);
    if (c.r[v0].sd[0] > 0) {
        g.cycles(2);
        { c.r[a0].d[0] = objeto; co_await g.invoke(0x00100400u, 0x0014EE48u); }
    }
    g.cycles(2);
    c.r[v0].d[0] = objeto;
    g.cycles(5);
    { co_return c.r[v0].d[0]; }
}

// Helper compartido por destruct_0014B630 y sprite_destruct_0014C0B0 (a0 = objeto, a1 = indicador de 16 bits). Si objeto
// es 0
// retorna 0. Si no, escribe tres tablas sucesivas en objeto+8 (0x004C0000 - 24528/24368, - 24208, - 24112), con sus
// palabras de objeto+12 (+16 y +20) y llama por la tabla (offset 24) tras cada una; entre medias llama a la funcion
// de limpieza (FUN_0031D860 / FUN_0031DE40), FUN_00327B30 (a1 = -1) y FUN_00323F50 (a1 = 0). Si el indicador (a1 como
// entero de 16 bits) es > 0 llama operator_delete_00100400 con el objeto. Retorna el objeto.
struct DtorGrafParams {
    std::uint32_t tabla1;       // 24528 / 24368: se resta a 0x004C0000 para objeto+8 (etapa 1)
    std::uint32_t a3_etapa1;    // 24412 / 24252
    std::uint32_t a1_etapa1;    // 24480 / 24320: va a objeto+216
    std::uint32_t v1_etapa1;    // 24460 / 24300: va a objeto+220
    std::uint32_t desp_etapa1;  // 420 / 356: objeto + desp_etapa1
    std::uint32_t ret_tabla1;   // retorno de la llamada por tabla de la etapa 1
    std::uint32_t limpieza;     // FUN_0031D860 / FUN_0031DE40
    std::uint32_t ret_limpieza;
    std::uint32_t ret_tabla2;
    std::uint32_t ret_tabla3;
    std::uint32_t ret_327B30;
    std::uint32_t ret_323F50;
    std::uint32_t desp_final;   // 436 / 372: objeto+desp_final recibe 0x004C0000 - 26128
    std::uint32_t ret_final;    // retorno de la llamada por tabla del final
    std::uint32_t ret_delete;
    std::uint32_t loop_final;   // salto hacia atras al bloque de retorno
    std::uint32_t loop_destino; // salto hacia atras al bloque de la etapa final
};

static Task dtor_graf_helper(Guest &g, DtorGrafParams p) {
    Cpu &c = *g.c;
    const std::uint64_t objeto = c.r[a0].d[0];
    const std::uint32_t obj = static_cast<std::uint32_t>(objeto);
    g.cycles(7);
    const std::uint64_t indicador = c.r[a1].d[0];
    if (objeto == 0ull) {
        g.cycles(2);
        c.r[v0].d[0] = objeto;
        g.cycles(5);
        co_return c.r[v0].d[0];
    }
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x004C0000u);
    c.r[a3].sd[0] = static_cast<std::int32_t>(0x004C0000u);
    li(c, v0, c.r[v0].w[0] - p.tabla1);
    c.r[a1].sd[0] = static_cast<std::int32_t>(0x004C0000u);
    g.write32((obj + 8u), c.r[v0].w[0]);
    c.r[v1].sd[0] = static_cast<std::int32_t>(0x004C0000u);
    li(c, a2, g.read32((obj + 12u)));
    li(c, a3, c.r[a3].w[0] - p.a3_etapa1);
    li(c, a1, c.r[a1].w[0] - p.a1_etapa1);
    li(c, v1, c.r[v1].w[0] - p.v1_etapa1);
    li(c, v0, obj + p.desp_etapa1);
    g.write32((c.r[a2].w[0] + 16u), c.r[a3].w[0]);
    g.write32((obj + 216u), c.r[a1].w[0]);
    g.write32((obj + 220u), c.r[v1].w[0]);
    li(c, v1, g.read32((obj + 12u)));
    li(c, v0, c.r[v0].w[0] - c.r[v1].w[0]);
    g.write32((c.r[v1].w[0] + 20u), c.r[v0].w[0]);
    std::uint32_t destino = g.read32((c.r[a0].w[0] + 8u));
    destino = g.read32((destino + 24u));
    g.cycles(21);
    co_await g.invoke(destino, p.ret_tabla1);
    li(c, a0, obj + 208u);
    g.cycles(3);
    c.r[a1].d[0] = 0ull;
    co_await g.invoke(p.limpieza, p.ret_limpieza);
    g.cycles(2);
    if (objeto != 0ull) {
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x004C0000u);
        c.r[a1].sd[0] = static_cast<std::int32_t>(0x004C0000u);
        li(c, v0, c.r[v0].w[0] - 24208u);
        li(c, a1, c.r[a1].w[0] - 24160u);
        g.write32((obj + 8u), c.r[v0].w[0]);
        li(c, v1, g.read32((obj + 12u)));
        li(c, v0, obj + 208u);
        g.write32((c.r[v1].w[0] + 16u), c.r[a1].w[0]);
        li(c, v1, g.read32((obj + 12u)));
        li(c, v0, c.r[v0].w[0] - c.r[v1].w[0]);
        g.write32((c.r[v1].w[0] + 20u), c.r[v0].w[0]);
        destino = g.read32((obj + 8u));
        destino = g.read32((destino + 24u));
        g.cycles(15);
        c.r[a0].d[0] = objeto;
        co_await g.invoke(destino, p.ret_tabla2);
        g.cycles(2);
        if (objeto != 0ull) {
            c.r[v0].sd[0] = static_cast<std::int32_t>(0x004C0000u);
            c.r[a1].sd[0] = static_cast<std::int32_t>(0x004C0000u);
            li(c, v0, c.r[v0].w[0] - 24112u);
            li(c, a1, c.r[a1].w[0] - 24064u);
            g.write32((obj + 8u), c.r[v0].w[0]);
            li(c, v1, g.read32((obj + 12u)));
            li(c, v0, obj + 160u);
            g.write32((c.r[v1].w[0] + 16u), c.r[a1].w[0]);
            li(c, v1, g.read32((obj + 12u)));
            li(c, v0, c.r[v0].w[0] - c.r[v1].w[0]);
            g.write32((c.r[v1].w[0] + 20u), c.r[v0].w[0]);
            destino = g.read32((obj + 8u));
            destino = g.read32((destino + 24u));
            g.cycles(15);
            c.r[a0].d[0] = objeto;
            co_await g.invoke(destino, p.ret_tabla3);
            li(c, a0, obj + 48u);
            g.cycles(3);
            li(c, a1, 0u - 1u);
            co_await g.invoke(0x00327B30u, p.ret_327B30);
            c.r[a0].d[0] = objeto;
            g.cycles(3);
            c.r[a1].d[0] = 0ull;
            co_await g.invoke(0x00323F50u, p.ret_323F50);
            g.cycles(2);
        }
    }
    g.cycles(2);
    if (indicador == 0ull) {
        co_await g.loop(p.loop_final);
    } else {
        g.cycles(2);
        li(c, a0, obj + p.desp_etapa1);
        co_await g.loop(p.loop_destino);
        g.cycles(2);
        if (c.r[a0].d[0] != 0ull) {
            c.r[v0].sd[0] = static_cast<std::int32_t>(0x004C0000u);
            li(c, v0, c.r[v0].w[0] - 26128u);
            g.write32((obj + p.desp_final), c.r[v0].w[0]);
            destino = g.read32((c.r[a0].w[0] + 16u));
            destino = g.read32((destino + 12u));
            g.cycles(7);
            co_await g.invoke(destino, p.ret_final);
        }
    }
    c.r[v0].d[0] = indicador << 48;
    c.r[v0].d[0] = static_cast<std::uint64_t>(c.r[v0].sd[0] >> 48);
    g.cycles(4);
    if (c.r[v0].sd[0] > 0) {
        g.cycles(2);
        c.r[a0].d[0] = objeto;
        co_await g.invoke(0x00100400u, p.ret_delete);
    }
    g.cycles(2);
    c.r[v0].d[0] = objeto;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

Task destruct_0014B630(Guest &g) {
    return dtor_graf_helper(g, DtorGrafParams{24528u, 24412u, 24480u, 24460u, 420u, 0x0014B6A0u, 0x0031D860u,
                                              0x0014B6ACu, 0x0014B6F0u, 0x0014B734u, 0x0014B740u, 0x0014B74Cu,
                                              436u, 0x0014B778u, 0x0014B790u, 0x0014B778u, 0x0014B754u});
}

// sprite_destruct_0014C0B0: igual que destruct_0014B630 con la funcion de limpieza FUN_0031DE40 y otros offsets (ver
// helper).
Task sprite_destruct_0014C0B0(Guest &g) {
    return dtor_graf_helper(g, DtorGrafParams{24368u, 24252u, 24320u, 24300u, 356u, 0x0014C120u, 0x0031DE40u,
                                              0x0014C12Cu, 0x0014C170u, 0x0014C1B4u, 0x0014C1C0u, 0x0014C1CCu,
                                              372u, 0x0014C1F8u, 0x0014C210u, 0x0014C1F8u, 0x0014C1D4u});
}

// FUN_00319E80: a0 = objeto, a1 y a2 se pasan a las llamadas por tabla (offsets 20 y 12). Lee la palabra en objeto+208
// y la usa con FUN_003219E0 para recorrer sus entradas (cada una tiene un contador en +16); suma los contadores, y si
// la suma es > 0 vuelve a recorrer: llama por la tabla de la palabra en +144 de cada entrada, hace FUN_00322E10 y un
// segundo recorrido doble. Retorna el v0 de la ultima llamada (o el v0 entrante si la palabra en +16 de la palabra en
// objeto+208 no es positiva).
Task FUN_00319E80(Guest &g) {
    Cpu &c = *g.c;
    std::uint64_t suma = 0ull;
    const std::uint64_t objeto = c.r[a0].d[0];
    const std::uint32_t obj = static_cast<std::uint32_t>(objeto);
    const std::uint64_t arg1 = c.r[a1].d[0];
    li(c, v1, g.read32((c.r[a0].w[0] + 208u)));
    const std::uint64_t arg2 = c.r[a2].d[0];
    li(c, v1, g.read32((c.r[v1].w[0] + 16u)));
    g.cycles(16);
    std::uint64_t indice = word(c.r[v1].w[0] - 1u);
    bool seguir;
    if (c.r[v1].sd[0] > 0) {
        do {
            li(c, a0, g.read32((obj + 208u)));
            g.cycles(3);
            c.r[a1].d[0] = indice;
            co_await g.invoke(0x003219E0u, 0x00319EDCu);
            li(c, a0, g.read32((c.r[v0].w[0])));
            c.r[v1].d[0] = indice;
            indice = word(static_cast<std::uint32_t>(indice) - 1u);
            li(c, a0, g.read32((c.r[a0].w[0] + 16u)));
            g.cycles(6);
            seguir = c.r[v1].sd[0] > 0;
            suma = word(static_cast<std::uint32_t>(suma) + c.r[a0].w[0]);
            if (seguir) { co_await g.loop(0x00319ED0u); }
        } while (seguir);
        g.cycles(2);
        co_await g.loop(0x00319EC0u);
    }
    g.cycles(2);
    if (static_cast<std::int64_t>(suma) <= 0) {
        g.cycles(2);
        g.cycles(9);
        co_return c.r[v0].d[0];
    }
    li(c, a0, g.read32((obj + 208u)));
    g.cycles(3);
    li(c, a1, 1u);
    co_await g.invoke(0x003219E0u, 0x00319F08u);
    std::uint64_t entrada = c.r[v0].d[0];
    li(c, v0, g.read32((c.r[v0].w[0])));
    li(c, v0, g.read32((c.r[v0].w[0] + 16u)));
    g.cycles(5);
    indice = word(c.r[v0].w[0] - 1u);
    if (c.r[v0].sd[0] > 0) {
        do {
            li(c, a0, g.read32((static_cast<std::uint32_t>(entrada))));
            g.cycles(3);
            c.r[a1].d[0] = indice;
            co_await g.invoke(0x003219E0u, 0x00319F28u);
            std::uint32_t destino = g.read32((c.r[v0].w[0] + 144u));
            c.r[a0].d[0] = c.r[v0].d[0];
            destino = g.read32((destino + 12u));
            g.cycles(5);
            c.r[a1].d[0] = arg2;
            co_await g.invoke(destino, 0x00319F3Cu);
            c.r[v0].d[0] = indice;
            g.cycles(3);
            seguir = c.r[v0].sd[0] > 0;
            indice = word(static_cast<std::uint32_t>(indice) - 1u);
            if (seguir) { co_await g.loop(0x00319F1Cu); }
        } while (seguir);
    }
    li(c, v0, g.read32((static_cast<std::uint32_t>(entrada))));
    c.r[a3].sd[0] = static_cast<std::int32_t>(0x00320000u);
    li(c, a0, c.r[sp].w[0] + 124u);
    li(c, a1, g.read32((c.r[v0].w[0])));
    li(c, a2, g.read32((c.r[v0].w[0] + 16u)));
    g.cycles(7);
    li(c, a3, c.r[a3].w[0] - 24528u);
    co_await g.invoke(0x00322E10u, 0x00319F64u);
    li(c, v1, g.read32((obj + 208u)));
    li(c, v1, g.read32((c.r[v1].w[0] + 16u)));
    g.cycles(5);
    std::uint64_t pasada = 0ull;
    if (0ll < c.r[v1].sd[0]) {
        do {
            li(c, a0, g.read32((obj + 208u)));
            g.cycles(3);
            c.r[a1].d[0] = pasada;
            co_await g.invoke(0x003219E0u, 0x00319F84u);
            li(c, v1, g.read32((c.r[v0].w[0])));
            entrada = c.r[v0].d[0];
            li(c, v1, g.read32((c.r[v1].w[0] + 16u)));
            c.r[v1].d[0] = 0ll < c.r[v1].sd[0] ? 1ull : 0ull;
            g.cycles(6);
            indice = 0ull;
            if (c.r[v1].d[0] != 0ull) {
                bool seguir_interno;
                do {
                    li(c, a0, g.read32((static_cast<std::uint32_t>(entrada))));
                    g.cycles(3);
                    c.r[a1].d[0] = indice;
                    co_await g.invoke(0x003219E0u, 0x00319FCCu);
                    std::uint32_t destino = g.read32((c.r[v0].w[0] + 144u));
                    c.r[a0].d[0] = c.r[v0].d[0];
                    c.r[a1].d[0] = arg1;
                    destino = g.read32((destino + 20u));
                    g.cycles(6);
                    c.r[a2].d[0] = arg2;
                    co_await g.invoke(destino, 0x00319FE4u);
                    li(c, v1, g.read32((static_cast<std::uint32_t>(entrada))));
                    indice = word(static_cast<std::uint32_t>(indice) + 1u);
                    li(c, v1, g.read32((c.r[v1].w[0] + 16u)));
                    c.r[v1].d[0] = static_cast<std::int64_t>(indice) < c.r[v1].sd[0] ? 1ull : 0ull;
                    g.cycles(6);
                    seguir_interno = c.r[v1].d[0] != 0ull;
                    if (seguir_interno) { co_await g.loop(0x00319FC0u); }
                } while (seguir_interno);
                g.cycles(2);
                co_await g.loop(0x00319FA0u);
            } else {
                g.cycles(1);
            }
            li(c, v1, g.read32((obj + 208u)));
            pasada = word(static_cast<std::uint32_t>(pasada) + 1u);
            li(c, v1, g.read32((c.r[v1].w[0] + 16u)));
            c.r[v1].d[0] = static_cast<std::int64_t>(pasada) < c.r[v1].sd[0] ? 1ull : 0ull;
            g.cycles(6);
            seguir = c.r[v1].d[0] != 0ull;
            if (seguir) { co_await g.loop(0x00319F78u); }
        } while (seguir);
        g.cycles(2);
        co_await g.loop(0x00319EC8u);
        g.cycles(2);
    }
    g.cycles(9);
    co_return c.r[v0].d[0];
}

// FUN_00327310: a0 = objeto, a1 = destino de las llamadas. Llama FUN_00325650 (a2 = 96, a1 = objeto+16) y FUN_003255F0
// con la palabra de 64 bits de objeto+96. Si la palabra en objeto+116 es < 32768 no hace mas; si no (>= 32768),
// calcula con 0x80010003 (producto alto) un contador y, si es > 0, repite FUN_003255F0 dos veces por iteracion
// avanzando un puntero (palabra en objeto+112 mas desplazamiento de la palabra de 64 bits de objeto+96). Retorna el v0
// de la ultima llamada.
Task FUN_00327310(Guest &g) {
    Cpu &c = *g.c;
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x50000000u);
    li(c, a2, 96u);
    c.r[a3].sd[0] = static_cast<std::int32_t>(0x13000000u);
    c.r[t0].d[0] = c.r[v0].d[0] | 6ull;
    const std::uint64_t objeto = c.r[a0].d[0];
    const std::uint32_t obj = static_cast<std::uint32_t>(objeto);
    const std::uint64_t destino = c.r[a1].d[0];
    c.r[a0].d[0] = destino;
    li(c, a1, obj + 16u);
    g.cycles(18);
    co_await g.invoke(0x00325650u, 0x00327358u);
    c.r[v1].d[0] = ld64((obj + 96u));
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x51000000u);
    li(c, a1, g.read32((obj + 112u)));
    c.r[a0].d[0] = destino;
    c.r[a3].d[0] = 0ull;
    c.r[v1].d[0] = c.r[v1].d[0] & 32767ull;
    c.r[a2].d[0] = c.r[v1].d[0] << 4;
    c.r[v1].d[0] = c.r[v1].d[0] << 32;
    c.r[a2].d[0] = c.r[a2].d[0] << 32;
    c.r[v1].d[0] = static_cast<std::uint64_t>(c.r[v1].sd[0] >> 32);
    c.r[a2].d[0] = static_cast<std::uint64_t>(c.r[a2].sd[0] >> 32);
    g.cycles(13);
    c.r[t0].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
    co_await g.invoke(0x003255F0u, 0x0032738Cu);
    li(c, a2, g.read32((obj + 116u)));
    g.cycles(5);
    if (!(c.r[a2].sd[0] < 32768ll)) {
        c.r[a1].d[0] = ld64((obj + 96u));
        c.r[v1].sd[0] = static_cast<std::int32_t>(0x80010000u);
        li(c, a0, g.read32((obj + 112u)));
        c.r[v1].d[0] = c.r[v1].d[0] | 3ull;
        std::uint64_t pasada = 0ull;
        c.r[a1].d[0] = c.r[a1].d[0] & 32767ull;
        c.r[a1].d[0] = c.r[a1].d[0] << 32;
        c.r[a1].d[0] = static_cast<std::uint64_t>(c.r[a1].sd[0] >> 32);
        li(c, a1, c.r[a1].w[0] << 4);
        std::uint64_t puntero = word(c.r[a0].w[0] + c.r[a1].w[0]);
        mmi::mult(c, 0, c.r[v1].w[0], c.r[a2].w[0]);
        li(c, a0, c.r[a2].w[0] >> 31);
        c.r[v1].d[0] = c.hi.d[0];
        li(c, v1, c.r[v1].w[0] + c.r[a2].w[0]);
        li(c, v1, static_cast<std::uint32_t>(static_cast<std::int32_t>(c.r[v1].w[0]) >> 14));
        li(c, v1, c.r[v1].w[0] + c.r[a0].w[0]);
        g.cycles(20);
        if (0ll < c.r[v1].sd[0]) {
            c.r[v0].sd[0] = static_cast<std::int32_t>(0x00480000u);
            c.r[v1].sd[0] = static_cast<std::int32_t>(0x51000000u);
            c.r[v0].d[0] = ld64((c.r[v0].w[0] - 28432u));
            c.r[a0].d[0] = c.r[v0].d[0] & 32767ull;
            c.r[v0].d[0] = c.r[a0].d[0] << 32;
            const std::uint64_t desp_a2 = c.r[a0].d[0] << 4;
            c.r[v0].d[0] = static_cast<std::uint64_t>(c.r[v0].sd[0] >> 32);
            const std::uint64_t palabra_t0 = c.r[v0].d[0] | c.r[v1].d[0];
            const std::uint32_t paso = c.r[v0].w[0] << 4;
            g.cycles(9);
            bool seguir;
            do {
                c.r[a1].sd[0] = static_cast<std::int32_t>(0x00480000u);
                c.r[v0].sd[0] = static_cast<std::int32_t>(0x50000000u);
                c.r[a0].d[0] = destino;
                li(c, a1, c.r[a1].w[0] - 28432u);
                li(c, a2, 16u);
                c.r[a3].sd[0] = static_cast<std::int32_t>(0x13000000u);
                g.cycles(8);
                c.r[t0].d[0] = c.r[v0].d[0] | 1ull;
                co_await g.invoke(0x003255F0u, 0x00327434u);
                c.r[a2].d[0] = desp_a2 << 32;
                c.r[a0].d[0] = destino;
                c.r[a2].d[0] = static_cast<std::uint64_t>(c.r[a2].sd[0] >> 32);
                c.r[a1].d[0] = puntero;
                c.r[a3].d[0] = 0ull;
                g.cycles(7);
                c.r[t0].d[0] = palabra_t0;
                co_await g.invoke(0x003255F0u, 0x00327450u);
                li(c, a1, g.read32((obj + 116u)));
                c.r[v1].d[0] = word(0x80010003u);
                puntero = word(static_cast<std::uint32_t>(puntero) + paso);
                pasada = word(static_cast<std::uint32_t>(pasada) + 1u);
                mmi::mult(c, 0, c.r[v1].w[0], c.r[a1].w[0]);
                li(c, a0, c.r[a1].w[0] >> 31);
                c.r[v1].d[0] = c.hi.d[0];
                li(c, v1, c.r[v1].w[0] + c.r[a1].w[0]);
                li(c, v1, static_cast<std::uint32_t>(static_cast<std::int32_t>(c.r[v1].w[0]) >> 14));
                li(c, v1, c.r[v1].w[0] + c.r[a0].w[0]);
                c.r[v1].d[0] = static_cast<std::int64_t>(pasada) < c.r[v1].sd[0] ? 1ull : 0ull;
                g.cycles(15);
                seguir = c.r[v1].d[0] != 0ull;
                if (seguir) { co_await g.loop(0x00327414u); }
            } while (seguir);
            g.cycles(1);
        }
    }
    g.cycles(10);
    co_return c.r[v0].d[0];
}

// FUN_0032A810: a0 = objeto, a1 = destino de las llamadas. Lee el entero de 16 bits en objeto+28 y, mientras la
// posicion acumulada sea menor que ese valor - 2, recorre bloques de min(resto, palabra en objeto+80) elementos:
// escribe
// la palabra de 64 bits en objeto+48 y llama FUN_00325650; luego FUN_00319760, FUN_003255F0, FUN_003196D0,
// FUN_003255F0, FUN_003196B0, FUN_003255F0 y FUN_003168B0. Retorna el v0 de la ultima llamada.
Task FUN_0032A810(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t objeto = c.r[a0].d[0];
    const std::uint32_t obj = static_cast<std::uint32_t>(objeto);
    const std::uint64_t destino = c.r[a1].d[0];
    c.r[a1].d[0] = g.read16((c.r[a0].w[0] + 28u));
    li(c, v1, c.r[a1].w[0] - 2u);
    g.cycles(14);
    std::uint64_t pos = 0ull;
    if (0ll < c.r[v1].sd[0]) {
        bool seguir;
        do {
            li(c, a0, g.read32((obj + 80u)));
            li(c, v0, static_cast<std::uint32_t>(pos) + c.r[a0].w[0]);
            const bool completo = c.r[v0].sd[0] < c.r[a1].sd[0];
            g.cycles(5);
            if (completo) {
                g.cycles(2);
                li(c, v0, c.r[a0].w[0] << 2);
            } else {
                li(c, a0, c.r[a1].w[0] - static_cast<std::uint32_t>(pos));
                li(c, v0, c.r[a0].w[0] << 2);
                g.cycles(2);
            }
            c.r[v1].d[0] = c.r[a0].d[0] << 32;
            li(c, v0, c.r[v0].w[0] - 1u);
            c.r[v1].d[0] = static_cast<std::uint64_t>(c.r[v1].sd[0] >> 32);
            li(c, v0, c.r[v0].w[0] >> 4);
            c.r[t0].d[0] = ld64((obj + 48u));
            li(c, v0, c.r[v0].w[0] + 1u);
            c.r[t1].d[0] = c.r[v1].d[0] & 32767ull;
            li(c, v0, c.r[v0].w[0] << 4);
            li(c, v1, 0u - 32768u);
            const std::uint32_t cuenta = c.r[v0].w[0] >> 2;
            c.r[a0].d[0] = destino;
            c.r[v0].sd[0] = static_cast<std::int32_t>(0x01000000u);
            li(c, a1, obj + 48u);
            c.r[a3].d[0] = c.r[v0].d[0] | 257ull;
            li(c, a2, 16u);
            c.r[v0].sd[0] = static_cast<std::int32_t>(0x6C010000u);
            c.r[v1].d[0] = c.r[t0].d[0] & c.r[v1].d[0];
            c.r[t0].d[0] = c.r[v0].d[0] | 32768ull;
            c.r[v0].d[0] = c.r[v1].d[0] | c.r[t1].d[0];
            g.cycles(21);
            st64((obj + 48u), c.r[v0].d[0]);
            co_await g.invoke(0x00325650u, 0x0032A8C0u);
            c.r[v0].d[0] = g.read8((obj + 40u));
            mmi::mult(c, 0, cuenta, c.r[v0].w[0]);
            std::uint64_t producto = c.lo.d[0];
            c.r[a0].d[0] = objeto;
            g.cycles(5);
            c.r[a1].d[0] = pos;
            co_await g.invoke(0x00319760u, 0x0032A8D4u);
            c.r[a1].d[0] = c.r[v0].d[0];
            li(c, v1, static_cast<std::uint32_t>(producto) << 16);
            c.r[v0].sd[0] = static_cast<std::int32_t>(0x6C000000u);
            li(c, a2, static_cast<std::uint32_t>(producto) << 4);
            c.r[v0].d[0] = c.r[v0].d[0] | 32769ull;
            c.r[a0].d[0] = destino;
            c.r[t0].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
            c.r[v0].sd[0] = static_cast<std::int32_t>(0x01000000u);
            g.cycles(10);
            c.r[a3].d[0] = c.r[v0].d[0] | 258ull;
            co_await g.invoke(0x003255F0u, 0x0032A8FCu);
            c.r[v0].d[0] = g.read8((obj + 43u));
            mmi::mult(c, 0, cuenta, c.r[v0].w[0]);
            producto = c.lo.d[0];
            c.r[a0].d[0] = objeto;
            g.cycles(5);
            c.r[a1].d[0] = pos;
            co_await g.invoke(0x003196D0u, 0x0032A910u);
            c.r[a1].d[0] = c.r[v0].d[0];
            li(c, v1, static_cast<std::uint32_t>(producto) << 16);
            c.r[v0].sd[0] = static_cast<std::int32_t>(0x6E000000u);
            li(c, a2, static_cast<std::uint32_t>(producto) << 2);
            c.r[v0].d[0] = c.r[v0].d[0] | 49154ull;
            c.r[a0].d[0] = destino;
            c.r[t0].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
            c.r[v0].sd[0] = static_cast<std::int32_t>(0x01000000u);
            g.cycles(10);
            c.r[a3].d[0] = c.r[v0].d[0] | 258ull;
            co_await g.invoke(0x003255F0u, 0x0032A938u);
            c.r[a0].d[0] = objeto;
            g.cycles(3);
            c.r[a1].d[0] = pos;
            co_await g.invoke(0x003196B0u, 0x0032A944u);
            c.r[a1].d[0] = c.r[v0].d[0];
            li(c, v1, cuenta << 16);
            c.r[v0].sd[0] = static_cast<std::int32_t>(0x7D000000u);
            li(c, a2, cuenta << 3);
            c.r[v0].d[0] = c.r[v0].d[0] | 49153ull;
            c.r[a0].d[0] = destino;
            c.r[t0].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
            c.r[v0].sd[0] = static_cast<std::int32_t>(0x01000000u);
            g.cycles(10);
            c.r[a3].d[0] = c.r[v0].d[0] | 258ull;
            co_await g.invoke(0x003255F0u, 0x0032A96Cu);
            c.r[a0].d[0] = objeto;
            g.cycles(3);
            c.r[a1].d[0] = destino;
            co_await g.invoke(0x003168B0u, 0x0032A978u);
            li(c, v1, g.read32((obj + 80u)));
            c.r[a1].d[0] = g.read16((obj + 28u));
            li(c, v1, c.r[v1].w[0] - 2u);
            pos = word(static_cast<std::uint32_t>(pos) + c.r[v1].w[0]);
            li(c, v1, c.r[a1].w[0] - 2u);
            c.r[v1].d[0] = static_cast<std::int64_t>(pos) < c.r[v1].sd[0] ? 1ull : 0ull;
            g.cycles(8);
            seguir = c.r[v1].d[0] != 0ull;
            if (seguir) { co_await g.loop(0x0032A848u); }
        } while (seguir);
    }
    g.cycles(8);
    co_return c.r[v0].d[0];
}

// FUN_0031CB20: a0 = objeto, a1 = arg1, a2 = cuenta, a3 = bandera. Llama a FUN_00323FA0, escribe 0x004D0000 -
// 15776 y 0x004D0000 - 15756 en objeto+8 y +12 y llama a FUN_00321FE0 (a0 = objeto+16, a2 = 128, a1 = (hi >> 4) *
// 24 + 48, con 0xAAAAAAAB y la cuenta de 16 bits redondeada). Guarda la cuenta (16 bits) en objeto+52 y la bandera
// (8 bits) en objeto+54, copia las palabras en objeto+20 y +24 a objeto+36 y +40, llama a libc_memset_00124DC0
// y escribe en la palabra en objeto+36 los valores 64 bits 0x100E400000000001, 14, 5, 8, la cuenta ORed con
// 0x3400000000008000 y 1298; escribe arg1 en objeto+44. Si el byte en objeto+54 no es 0 reserva (cuenta *
// 48 + 16) con operator_new_array_00100480, llama a construct_new_array_001022A0 (a1 = 0x00320000 - 13104,
// a3 = 48), guarda el resultado en objeto+48 y llama a libc_memset_00124DC0 con a2 = cuenta * 48. Retorna objeto.
Task FUN_0031CB20(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t objeto = c.r[a0].d[0];
    const std::uint32_t objeto32 = c.r[a0].w[0];
    const std::uint64_t arg1 = c.r[a1].d[0];
    const std::uint64_t arg2 = c.r[a2].d[0];
    g.cycles(11);
    const std::uint64_t bandera = c.r[a3].d[0];
    co_await g.invoke(0x00323FA0u, 0x0031CB4Cu);
    li(c, v1, 0x004D0000u - 15776u);
    li(c, v0, 0x004D0000u - 15756u);
    g.write32((objeto32 + 8u), c.r[v1].w[0]);
    const std::uint32_t cuenta16 = static_cast<std::uint32_t>(arg2 & 65535ull);
    g.write32((objeto32 + 12u), c.r[v0].w[0]);
    // multu del valor 0xAAAAAAAB por (((24 * cuenta16 - 1) >> 4) + 1) << 4; se usa la parte alta (hi).
    const std::uint32_t por_24 = ((cuenta16 << 1) + cuenta16) << 3;
    const std::uint32_t redondeado = ((((por_24 - 1u) >> 4) + 1u) << 4);
    mmi::multu(c, 0, 0xAAAAAAABu, redondeado);
    c.r[v0].d[0] = c.hi.d[0];
    li(c, a0, objeto32 + 16u);
    li(c, a2, 128u);
    li(c, v1, c.r[v0].w[0] >> 4);
    li(c, v0, c.r[v1].w[0] << 1);
    li(c, v0, c.r[v0].w[0] + c.r[v1].w[0]);
    li(c, v0, c.r[v0].w[0] << 3);
    g.cycles(26);
    { li(c, a1, c.r[v0].w[0] + 48u); co_await g.invoke(0x00321FE0u, 0x0031CBB4u); }
    li(c, a0, g.read32((objeto32 + 20u)));
    c.r[a1].d[0] = 0ull;
    li(c, a2, g.read32((objeto32 + 24u)));
    g.write16((objeto32 + 52u), static_cast<std::uint16_t>(static_cast<std::uint32_t>(arg2)));
    g.write8((objeto32 + 54u), static_cast<std::uint8_t>(static_cast<std::uint32_t>(bandera)));
    g.write32((objeto32 + 36u), c.r[a0].w[0]);
    g.cycles(8);
    { g.write32((objeto32 + 40u), c.r[a2].w[0]); co_await g.invoke(0x00124DC0u, 0x0031CBD4u); }
    // Valores de 64 bits que se escriben en la palabra en objeto+36.
    const std::uint64_t cabecera = 1ull | ((0x100E0000ull | 16384ull) << 32);
    const std::uint64_t etiqueta = 0x3400000000000000ull | 32768ull;
    li(c, t0, g.read32((objeto32 + 36u)));
    li(c, a3, 14u);
    c.r[t1].d[0] = cabecera;
    li(c, a2, 5u);
    li(c, a1, 8u);
    st64((c.r[t0].w[0]), c.r[t1].d[0]);
    c.r[a0].d[0] = etiqueta;
    li(c, v0, g.read32((objeto32 + 36u)));
    li(c, v1, 1298u);
    st64((c.r[v0].w[0] + 8u), c.r[a3].d[0]);
    li(c, v0, g.read32((objeto32 + 36u)));
    st64((c.r[v0].w[0] + 16u), c.r[a2].d[0]);
    li(c, v0, g.read32((objeto32 + 36u)));
    st64((c.r[v0].w[0] + 24u), c.r[a1].d[0]);
    c.r[a1].d[0] = g.read16((objeto32 + 52u));
    li(c, v0, g.read32((objeto32 + 36u)));
    c.r[a0].d[0] = c.r[a1].d[0] | c.r[a0].d[0];
    st64((c.r[v0].w[0] + 32u), c.r[a0].d[0]);
    li(c, v0, g.read32((objeto32 + 36u)));
    st64((c.r[v0].w[0] + 40u), c.r[v1].d[0]);
    c.r[v0].d[0] = g.read8((objeto32 + 54u));
    g.cycles(30);
    const bool con_bandera = c.r[v0].d[0] != 0ull;
    g.write32((objeto32 + 44u), static_cast<std::uint32_t>(arg1));
    if (con_bandera) {
        const std::uint64_t cuenta = g.read16((objeto32 + 52u));
        li(c, v0, static_cast<std::uint32_t>(cuenta) << 1);
        li(c, v0, c.r[v0].w[0] + static_cast<std::uint32_t>(cuenta));
        li(c, v0, c.r[v0].w[0] << 4);
        g.cycles(6);
        { li(c, a0, c.r[v0].w[0] + 16u); co_await g.invoke(0x00100480u, 0x0031CC6Cu); }
        c.r[a1].sd[0] = static_cast<std::int32_t>(0x00320000u);
        c.r[t0].d[0] = cuenta;
        c.r[a0].d[0] = c.r[v0].d[0];
        li(c, a1, c.r[a1].w[0] - 13104u);
        c.r[a2].d[0] = 0ull;
        g.cycles(7);
        { li(c, a3, 48u); co_await g.invoke(0x001022A0u, 0x0031CC88u); }
        c.r[v1].d[0] = g.read16((objeto32 + 52u));
        c.r[a0].d[0] = c.r[v0].d[0];
        g.write32((objeto32 + 48u), c.r[v0].w[0]);
        c.r[a1].d[0] = 0ull;
        li(c, v0, c.r[v1].w[0] << 1);
        li(c, v0, c.r[v0].w[0] + c.r[v1].w[0]);
        g.cycles(8);
        { li(c, a2, c.r[v0].w[0] << 4); co_await g.invoke(0x00124DC0u, 0x0031CCA8u); }
        g.cycles(2);
        co_await g.loop(0x0031CC4Cu);
    }
    g.cycles(2);
    c.r[v0].d[0] = objeto;
    g.cycles(7);
    { co_return c.r[v0].d[0]; }
}

// FUN_0032DA40: a0 = objeto, a1 = argumento. Recorre un desplazamiento (desde 0) mientras sea menor que la media
// palabra en objeto+28 menos 2; en cada vuelta lee la palabra en objeto+80 y llama FUN_00325650, FUN_00319760,
// FUN_003255F0 (dos veces con FUN_00319730 y FUN_003196B0 entre medias) y FUN_003168B0, usando los bytes en objeto+40
// y objeto+41 y la palabra en objeto+212. Retorna el v0 de la ultima llamada.
Task FUN_0032DA40(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t valor_s0 = c.r[s0].w[0];
    std::uint64_t producto_s4 = c.r[s4].d[0];
    const std::uint64_t objeto = c.r[a0].d[0];
    const std::uint64_t argumento = c.r[a1].d[0];
    c.r[a1].d[0] = g.read16(c.r[a0].w[0] + 28u);
    li(c, v1, c.r[a1].w[0] - 2u);
    const bool hay_vueltas = 0ll < c.r[v1].sd[0];
    g.cycles(14);
    std::uint64_t desplazamiento = 0ull;
    if (hay_vueltas) {
        bool seguir;
        do {
            li(c, a0, g.read32(static_cast<std::uint32_t>(objeto) + 80u));
            li(c, v0, static_cast<std::uint32_t>(desplazamiento) + c.r[a0].w[0]);
            const bool menor = c.r[v0].sd[0] < c.r[a1].sd[0];
            g.cycles(5);
            if (menor) {
                g.cycles(2);
                li(c, v0, c.r[a0].w[0] << 2);
            } else {
                li(c, a0, c.r[a1].w[0] - static_cast<std::uint32_t>(desplazamiento));
                li(c, v0, c.r[a0].w[0] << 2);
                g.cycles(2);
            }
            c.r[v1].d[0] = c.r[a0].d[0] << 32;
            li(c, v0, c.r[v0].w[0] - 1u);
            c.r[v1].d[0] = static_cast<std::uint64_t>(c.r[v1].sd[0] >> 32);
            li(c, v0, c.r[v0].w[0] >> 4);
            c.r[t0].d[0] = ld64(static_cast<std::uint32_t>(objeto) + 48u);
            li(c, v0, c.r[v0].w[0] + 1u);
            c.r[t1].d[0] = c.r[v1].d[0] & 32767ull;
            li(c, v0, c.r[v0].w[0] << 4);
            li(c, v1, 0u - 32768u);
            valor_s0 = c.r[v0].w[0] >> 2;
            c.r[a0].d[0] = argumento;
            c.r[v0].sd[0] = static_cast<std::int32_t>(0x01000000u);
            li(c, a1, static_cast<std::uint32_t>(objeto) + 48u);
            c.r[a3].d[0] = c.r[v0].d[0] | 257ull;
            li(c, a2, 16u);
            c.r[v0].sd[0] = static_cast<std::int32_t>(0x6C010000u);
            c.r[v1].d[0] = c.r[t0].d[0] & c.r[v1].d[0];
            c.r[t0].d[0] = c.r[v0].d[0] | 32768ull;
            c.r[v0].d[0] = c.r[v1].d[0] | c.r[t1].d[0];
            g.cycles(21);
            st64(static_cast<std::uint32_t>(objeto) + 48u, c.r[v0].d[0]);
            co_await g.invoke(0x00325650u, 0x0032DAF0u);
            c.r[v0].d[0] = g.read8(static_cast<std::uint32_t>(objeto) + 40u);
            mmi::mult(c, 0, valor_s0, c.r[v0].w[0]);
            producto_s4 = c.lo.d[0];
            c.r[a0].d[0] = objeto;
            g.cycles(5);
            c.r[a1].d[0] = desplazamiento;
            co_await g.invoke(0x00319760u, 0x0032DB04u);
            c.r[a1].d[0] = c.r[v0].d[0];
            li(c, v1, static_cast<std::uint32_t>(producto_s4) << 16);
            c.r[v0].sd[0] = static_cast<std::int32_t>(0x6C000000u);
            li(c, a2, static_cast<std::uint32_t>(producto_s4) << 4);
            c.r[v0].d[0] = c.r[v0].d[0] | 32769ull;
            c.r[a0].d[0] = argumento;
            c.r[t0].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
            c.r[v0].sd[0] = static_cast<std::int32_t>(0x01000000u);
            g.cycles(10);
            c.r[a3].d[0] = c.r[v0].d[0] | 516ull;
            co_await g.invoke(0x003255F0u, 0x0032DB2Cu);
            c.r[v0].d[0] = g.read8(static_cast<std::uint32_t>(objeto) + 41u);
            mmi::mult(c, 0, valor_s0, c.r[v0].w[0]);
            producto_s4 = c.lo.d[0];
            c.r[a0].d[0] = objeto;
            g.cycles(5);
            c.r[a1].d[0] = desplazamiento;
            co_await g.invoke(0x00319730u, 0x0032DB40u);
            c.r[a1].d[0] = c.r[v0].d[0];
            li(c, v1, static_cast<std::uint32_t>(producto_s4) << 16);
            c.r[v0].sd[0] = static_cast<std::int32_t>(0x6D000000u);
            li(c, a2, static_cast<std::uint32_t>(producto_s4) << 3);
            c.r[v0].d[0] = c.r[v0].d[0] | 32771ull;
            c.r[a0].d[0] = argumento;
            c.r[t0].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
            c.r[v0].sd[0] = static_cast<std::int32_t>(0x01000000u);
            g.cycles(10);
            c.r[a3].d[0] = c.r[v0].d[0] | 516ull;
            co_await g.invoke(0x003255F0u, 0x0032DB68u);
            c.r[a0].d[0] = objeto;
            g.cycles(3);
            c.r[a1].d[0] = desplazamiento;
            co_await g.invoke(0x003196B0u, 0x0032DB74u);
            li(c, t1, g.read32(static_cast<std::uint32_t>(objeto) + 212u));
            c.r[a1].d[0] = c.r[v0].d[0];
            c.r[v0].sd[0] = static_cast<std::int32_t>(0x01000000u);
            li(c, t0, valor_s0 << 16);
            c.r[a3].d[0] = c.r[v0].d[0] | 257ull;
            c.r[v1].sd[0] = static_cast<std::int32_t>(0x6D000000u);
            li(c, a2, valor_s0 << 3);
            c.r[a0].d[0] = argumento;
            c.r[v0].d[0] = c.r[t1].d[0] | 49152ull;
            c.r[v0].d[0] = c.r[v0].d[0] | c.r[t0].d[0];
            g.cycles(12);
            c.r[t0].d[0] = c.r[v0].d[0] | c.r[v1].d[0];
            co_await g.invoke(0x003255F0u, 0x0032DBA4u);
            c.r[a0].d[0] = objeto;
            g.cycles(3);
            c.r[a1].d[0] = argumento;
            co_await g.invoke(0x003168B0u, 0x0032DBB0u);
            li(c, v1, g.read32(static_cast<std::uint32_t>(objeto) + 80u));
            c.r[a1].d[0] = g.read16(static_cast<std::uint32_t>(objeto) + 28u);
            li(c, v1, c.r[v1].w[0] - 2u);
            desplazamiento = word(static_cast<std::uint32_t>(desplazamiento) + c.r[v1].w[0]);
            li(c, v1, c.r[a1].w[0] - 2u);
            c.r[v1].d[0] = static_cast<std::int64_t>(desplazamiento) < c.r[v1].sd[0] ? 1ull : 0ull;
            g.cycles(8);
            seguir = c.r[v1].d[0] != 0ull;
            if (seguir) { co_await g.loop(0x0032DA78u); }
        } while (seguir);
    }
    g.cycles(8);
    co_return c.r[v0].d[0];
}

// FUN_00152900: a0 = objeto, a1 = origen. Copia el entero de 16 bits de origen+8 a objeto+56, reserva con
// operator_new_array_00100480 (cantidad << 4 mas 16 bytes) y construye el arreglo con construct_new_array_001022A0
// (a3 = 16); guarda el puntero en objeto+52. Recorre las entradas de 48 bytes que empiezan en la palabra de origen+12:
// guarda el maximo de la palabra en entrada+0 en objeto+60, llama por tabla (offsets 12, 16 y 20 de la palabra en +12)
// con los punteros de entrada+36, +40 y +44, y llama FUN_00321C40. Al final escribe objeto+40, +28, +32 y +42.
Task FUN_00152900(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t objeto = c.r[a0].d[0];
    const std::uint32_t obj = static_cast<std::uint32_t>(objeto);
    const std::uint64_t origen = c.r[a1].d[0];
    c.r[v0].d[0] = g.read16((c.r[a1].w[0] + 8u));
    g.write16((c.r[a0].w[0] + 56u), static_cast<std::uint16_t>(c.r[v0].w[0]));
    const std::uint64_t cantidad = g.read16((c.r[a0].w[0] + 56u));
    li(c, v0, static_cast<std::uint32_t>(cantidad) << 4);
    g.cycles(17);
    li(c, a0, c.r[v0].w[0] + 16u);
    co_await g.invoke(0x00100480u, 0x00152944u);
    g.cycles(2);
    std::uint64_t arreglo = c.r[v0].d[0];
    if (c.r[v0].d[0] != 0ull) {
        c.r[a1].sd[0] = static_cast<std::int32_t>(0x00150000u);
        c.r[a2].sd[0] = static_cast<std::int32_t>(0x00150000u);
        c.r[t0].d[0] = cantidad;
        c.r[a0].d[0] = arreglo;
        li(c, a1, c.r[a1].w[0] + 12400u);
        li(c, a2, c.r[a2].w[0] + 10944u);
        g.cycles(9);
        li(c, a3, 16u);
        co_await g.invoke(0x001022A0u, 0x00152A84u);
        g.cycles(2);
        arreglo = c.r[v0].d[0];
        co_await g.loop(0x0015294Cu);
    }
    g.write32((obj + 52u), static_cast<std::uint32_t>(arreglo));
    g.write32((obj + 60u), 0u);
    c.r[v1].d[0] = g.read16((obj + 56u));
    std::uint64_t cursor = word(g.read32((static_cast<std::uint32_t>(origen) + 12u)));
    g.cycles(7);
    if (0ll < c.r[v1].sd[0]) {
        std::uint64_t indice = 0ull;
        bool seguir;
        do {
            li(c, v1, g.read32((static_cast<std::uint32_t>(cursor))));
            li(c, v0, g.read32((obj + 60u)));
            c.r[v0].d[0] = c.r[v0].d[0] < c.r[v1].d[0] ? 1ull : 0ull;
            g.cycles(5);
            if (c.r[v0].d[0] != 0ull) {
                g.cycles(2);
                g.write32((obj + 60u), c.r[v1].w[0]);
                co_await g.loop(0x00152980u);
            } else {
                g.cycles(1);
            }
            c.r[v0].d[0] = indice & 65535ull;
            const std::uint64_t entrada = cursor;
            const std::uint64_t desp = word(c.r[v0].w[0] << 4);
            li(c, v1, g.read32((obj + 52u)));
            cursor = word(static_cast<std::uint32_t>(cursor) + 48u);
            li(c, v0, g.read32((static_cast<std::uint32_t>(entrada) + 36u)));
            g.cycles(8);
            const std::uint64_t elemento = word(c.r[v1].w[0] + static_cast<std::uint32_t>(desp));
            if (c.r[v0].d[0] != 0ull) {
                std::uint32_t destino = g.read32((static_cast<std::uint32_t>(elemento) + 12u));
                c.r[a1].d[0] = g.read16((c.r[v0].w[0] + 4u));
                li(c, a2, g.read32((c.r[v0].w[0] + 8u)));
                li(c, a3, g.read32((c.r[v0].w[0] + 12u)));
                destino = g.read32((destino + 12u));
                g.cycles(7);
                c.r[a0].d[0] = elemento;
                co_await g.invoke(destino, 0x001529BCu);
                g.cycles(1);
            }
            li(c, v0, g.read32((static_cast<std::uint32_t>(entrada) + 40u)));
            g.cycles(3);
            if (c.r[v0].d[0] != 0ull) {
                std::uint32_t destino = g.read32((static_cast<std::uint32_t>(elemento) + 12u));
                c.r[a1].d[0] = g.read16((c.r[v0].w[0] + 4u));
                li(c, a2, g.read32((c.r[v0].w[0] + 8u)));
                li(c, a3, g.read32((c.r[v0].w[0] + 12u)));
                destino = g.read32((destino + 16u));
                g.cycles(7);
                c.r[a0].d[0] = elemento;
                co_await g.invoke(destino, 0x001529E8u);
            }
            li(c, v0, g.read32((static_cast<std::uint32_t>(entrada) + 44u)));
            g.cycles(3);
            if (c.r[v0].d[0] != 0ull) {
                std::uint32_t destino = g.read32((static_cast<std::uint32_t>(elemento) + 12u));
                c.r[a1].d[0] = g.read16((c.r[v0].w[0] + 4u));
                li(c, a2, g.read32((c.r[v0].w[0] + 8u)));
                li(c, a3, g.read32((c.r[v0].w[0] + 12u)));
                destino = g.read32((destino + 20u));
                g.cycles(7);
                c.r[a0].d[0] = elemento;
                co_await g.invoke(destino, 0x00152A10u);
            }
            li(c, a0, g.read32((obj)));
            li(c, v0, g.read32((obj + 52u)));
            li(c, a2, g.read32((c.r[a0].w[0] + 16u)));
            g.cycles(5);
            li(c, a1, c.r[v0].w[0] + static_cast<std::uint32_t>(desp));
            co_await g.invoke(0x00321C40u, 0x00152A24u);
            c.r[v1].d[0] = g.read16((obj + 56u));
            li(c, a0, static_cast<std::uint32_t>(indice) + 1u);
            indice = c.r[a0].d[0] & 65535ull;
            c.r[v1].d[0] = static_cast<std::int64_t>(indice) < c.r[v1].sd[0] ? 1ull : 0ull;
            g.cycles(6);
            seguir = c.r[v1].d[0] != 0ull;
            if (seguir) { co_await g.loop(0x00152968u); }
        } while (seguir);
        g.cycles(1);
    }
    li(c, a1, g.read32((obj + 60u)));
    c.r[a0].sd[0] = static_cast<std::int32_t>(0x3F800000u);
    li(c, v1, 1u);
    g.write16((obj + 40u), static_cast<std::uint16_t>(c.r[a1].w[0]));
    g.write32((obj + 28u), 0u);
    g.write32((obj + 32u), c.r[a0].w[0]);
    g.cycles(8);
    g.write8((obj + 42u), static_cast<std::uint8_t>(c.r[v1].w[0]));
    g.cycles(9);
    co_return c.r[v0].d[0];
}

// FUN_0015B0E0: a0 = objeto, a1 = origen. Lee la palabra en objeto+0; si es 0 reserva 384 bytes con
// operator_new_00100590, llama a sprite_construct_0014C240 (a1 = 1) si el bloque no es 0, guarda el bloque en objeto+0,
// llama por la tabla de la palabra en (bloque)+8 (offset 20), escribe 0 en bloque+32 y +36, carga 0x42C60000 en f12 y
// llama a sprite_set_depth_0014C5F0; si no es 0 llama por la tabla de esa palabra (offset 32). Luego convierte a float
// los 16 bits en origen+52 y +54 y los escribe en bloque+164, +168, +180 y +184 (ceros en +172 y +176), guarda origen
// en bloque+160 y llama por la tabla de la palabra en bloque+0 (offset 36). Retorna el v0 de esa llamada.
Task FUN_0015B0E0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t objeto = c.r[a0].w[0];
    li(c, a0, g.read32((c.r[a0].w[0])));
    g.cycles(9);
    const std::uint32_t origen = c.r[a1].w[0];
    if (c.r[a0].d[0] != 0ull) {
        std::uint32_t metodo = g.read32((c.r[a0].w[0] + 8u));
        metodo = g.read32((metodo + 32u));
        g.cycles(4);
        co_await g.invoke(metodo, 0x0015B114u);
        c.r[v0].d[0] = g.read16((origen + 52u));
        g.cycles(1);
    } else {
        g.cycles(2);
        { li(c, a0, 384u); co_await g.invoke(0x00100590u, 0x0015B240u); }
        g.cycles(2);
        const std::uint64_t bloque = c.r[v0].d[0];
        if (bloque != 0ull) {
            c.r[a0].d[0] = bloque;
            g.cycles(3);
            { li(c, a1, 1u); co_await g.invoke(0x0014C240u, 0x0015B254u); }
        }
        g.write32((objeto), static_cast<std::uint32_t>(bloque));
        li(c, a0, g.read32((objeto)));
        std::uint32_t metodo = g.read32((c.r[a0].w[0] + 8u));
        metodo = g.read32((metodo + 20u));
        g.cycles(6);
        co_await g.invoke(metodo, 0x0015B26Cu);
        li(c, v1, g.read32((objeto)));
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x42C60000u);
        c.f[12] = c.r[v0].w[0];
        g.write32((c.r[v1].w[0] + 32u), 0u);
        li(c, v0, g.read32((objeto)));
        g.write32((c.r[v0].w[0] + 36u), 0u);
        g.cycles(8);
        { li(c, a0, g.read32((objeto))); co_await g.invoke(0x0014C5F0u, 0x0015B28Cu); }
        g.cycles(2);
        c.r[v0].d[0] = g.read16((origen + 52u));
        co_await g.loop(0x0015B118u);
    }
    g.cycles(2);
    convertir_s16_0015B0E0(g);
    li(c, v0, g.read32((objeto)));
    g.write32((c.r[v0].w[0] + 164u), c.f[0]);
    c.r[v0].d[0] = g.read16((origen + 54u));
    g.cycles(5);
    convertir_s16_0015B0E0(g);
    li(c, v0, g.read32((objeto)));
    g.write32((c.r[v0].w[0] + 168u), c.f[0]);
    li(c, v0, g.read32((objeto)));
    g.write32((c.r[v0].w[0] + 172u), 0u);
    li(c, v0, g.read32((objeto)));
    g.write32((c.r[v0].w[0] + 176u), 0u);
    c.r[v0].d[0] = g.read16((origen + 52u));
    g.cycles(9);
    convertir_s16_0015B0E0(g);
    li(c, v0, g.read32((objeto)));
    g.write32((c.r[v0].w[0] + 180u), c.f[0]);
    c.r[v0].d[0] = g.read16((origen + 54u));
    g.cycles(5);
    convertir_s16_0015B0E0(g);
    li(c, v0, g.read32((objeto)));
    g.write32((c.r[v0].w[0] + 184u), c.f[0]);
    li(c, v0, g.read32((objeto)));
    g.write32((c.r[v0].w[0] + 160u), origen);
    li(c, a0, g.read32((objeto)));
    std::uint32_t metodo_final = g.read32((c.r[a0].w[0] + 8u));
    metodo_final = g.read32((metodo_final + 36u));
    g.cycles(9);
    co_await g.invoke(metodo_final, 0x0015B230u);
    g.cycles(2);
    g.cycles(5);
    { co_return c.r[v0].d[0]; }
}

// FUN_003189D0: a0 = objeto. Guarda a0 en sp+172 y escribe en objeto+140 la palabra leida con el bit 2 puesto. Si la
// palabra en objeto+132 no es 0, lee dos veces por ese puntero (la segunda en +16) y recorre cinco bucles anidados con
// cuenta decreciente (cuenta = valor - 1 mientras sea > 0). Cada nivel llama FUN_003219E0 (a0 = palabra en +132 del
// objeto del nivel, a1 = cuenta) y marca con el bit 2 la palabra en +140 del resultado; el nivel interior llama
// FUN_00318BC0, FUN_00318BB0, FUN_00318BA0 y a si misma FUN_003189D0. Retorna el v0 de la ultima llamada.
Task FUN_003189D0(Guest &g) {
    Cpu &c = *g.c;
    std::uint64_t cuenta_s6 = c.r[s6].d[0];
    std::uint64_t valor_s8 = c.r[s8].d[0];
    std::uint64_t cuenta_s5 = c.r[s5].d[0];
    std::uint64_t valor_s7 = c.r[s7].d[0];
    std::uint64_t cuenta_s4 = c.r[s4].d[0];
    std::uint64_t valor_s0 = c.r[s0].d[0];
    std::uint64_t cuenta_s3 = c.r[s3].d[0];
    std::uint64_t valor_s2 = c.r[s2].d[0];
    std::uint64_t cuenta_s1 = c.r[s1].d[0];
    li(c, a1, g.read32(c.r[a0].w[0] + 140u));
    li(c, v1, g.read32(c.r[a0].w[0] + 132u));
    g.write32(c.r[sp].w[0] + 172u, c.r[a0].w[0]);
    c.r[a1].d[0] = c.r[a1].d[0] | 2ull;
    g.cycles(17);
    g.write32(c.r[a0].w[0] + 140u, c.r[a1].w[0]);
    if (c.r[v1].d[0] != 0ull) {
        li(c, v1, g.read32(c.r[v1].w[0]));
        li(c, v1, g.read32(c.r[v1].w[0] + 16u));
        g.cycles(4);
        cuenta_s6 = word(c.r[v1].w[0] - 1u);
        if (c.r[v1].sd[0] > 0) {
            bool seguir6;
            do {
                li(c, v0, g.read32(c.r[sp].w[0] + 172u));
                li(c, v0, g.read32(c.r[v0].w[0] + 132u));
                li(c, a0, g.read32(c.r[v0].w[0]));
                g.cycles(5);
                c.r[a1].d[0] = cuenta_s6;
                co_await g.invoke(0x003219E0u, 0x00318A38u);
                li(c, v1, g.read32(c.r[v0].w[0] + 140u));
                c.r[v1].d[0] = c.r[v1].d[0] | 2ull;
                g.write32(c.r[v0].w[0] + 140u, c.r[v1].w[0]);
                li(c, v1, g.read32(c.r[v0].w[0] + 132u));
                g.cycles(6);
                valor_s8 = c.r[v0].d[0];
                if (c.r[v1].d[0] != 0ull) {
                    li(c, v1, g.read32(c.r[v1].w[0]));
                    li(c, v1, g.read32(c.r[v1].w[0] + 16u));
                    g.cycles(4);
                    cuenta_s5 = word(c.r[v1].w[0] - 1u);
                    if (c.r[v1].sd[0] > 0) {
                        bool seguir5;
                        do {
                            li(c, v0, g.read32(static_cast<std::uint32_t>(valor_s8) + 132u));
                            li(c, a0, g.read32(c.r[v0].w[0]));
                            g.cycles(4);
                            c.r[a1].d[0] = cuenta_s5;
                            co_await g.invoke(0x003219E0u, 0x00318A70u);
                            li(c, v1, g.read32(c.r[v0].w[0] + 140u));
                            c.r[v1].d[0] = c.r[v1].d[0] | 2ull;
                            g.write32(c.r[v0].w[0] + 140u, c.r[v1].w[0]);
                            li(c, v1, g.read32(c.r[v0].w[0] + 132u));
                            g.cycles(6);
                            valor_s7 = c.r[v0].d[0];
                            if (c.r[v1].d[0] != 0ull) {
                                li(c, v1, g.read32(c.r[v1].w[0]));
                                li(c, v1, g.read32(c.r[v1].w[0] + 16u));
                                g.cycles(4);
                                cuenta_s4 = word(c.r[v1].w[0] - 1u);
                                if (c.r[v1].sd[0] > 0) {
                                    bool seguir4;
                                    do {
                                        li(c, v0, g.read32(static_cast<std::uint32_t>(valor_s7) + 132u));
                                        li(c, a0, g.read32(c.r[v0].w[0]));
                                        g.cycles(4);
                                        c.r[a1].d[0] = cuenta_s4;
                                        co_await g.invoke(0x003219E0u, 0x00318AA8u);
                                        li(c, v1, g.read32(c.r[v0].w[0] + 140u));
                                        c.r[v1].d[0] = c.r[v1].d[0] | 2ull;
                                        g.write32(c.r[v0].w[0] + 140u, c.r[v1].w[0]);
                                        li(c, v1, g.read32(c.r[v0].w[0] + 132u));
                                        g.cycles(6);
                                        valor_s0 = c.r[v0].d[0];
                                        if (c.r[v1].d[0] != 0ull) {
                                            li(c, v1, g.read32(c.r[v1].w[0]));
                                            li(c, v1, g.read32(c.r[v1].w[0] + 16u));
                                            g.cycles(4);
                                            cuenta_s3 = word(c.r[v1].w[0] - 1u);
                                            if (c.r[v1].sd[0] > 0) {
                                                bool seguir3;
                                                do {
                                                    li(c, a0, g.read32(static_cast<std::uint32_t>(valor_s0) + 132u));
                                                    g.cycles(3);
                                                    c.r[a1].d[0] = cuenta_s3;
                                                    co_await g.invoke(0x00318BC0u, 0x00318ADCu);
                                                    valor_s2 = c.r[v0].d[0];
                                                    li(c, a1, 2u);
                                                    g.cycles(4);
                                                    c.r[a0].d[0] = valor_s2;
                                                    co_await g.invoke(0x00318BB0u, 0x00318AECu);
                                                    li(c, v1, g.read32(static_cast<std::uint32_t>(valor_s2) + 132u));
                                                    g.cycles(3);
                                                    if (c.r[v1].d[0] != 0ull) {
                                                        g.cycles(2);
                                                        li(c, a0, g.read32(c.r[v1].w[0]));
                                                        co_await g.invoke(0x00318BA0u, 0x00318B00u);
                                                        cuenta_s1 = c.r[v0].d[0];
                                                        c.r[v1].d[0] = cuenta_s1;
                                                        g.cycles(4);
                                                        cuenta_s1 = word(c.r[v1].w[0] - 1u);
                                                        if (c.r[v1].sd[0] > 0) {
                                                            bool seguir1;
                                                            do {
                                                                li(c, a0, g.read32(static_cast<std::uint32_t>(valor_s2) + 132u));
                                                                g.cycles(3);
                                                                c.r[a1].d[0] = cuenta_s1;
                                                                co_await g.invoke(0x00318BC0u, 0x00318B1Cu);
                                                                g.cycles(2);
                                                                c.r[a0].d[0] = c.r[v0].d[0];
                                                                co_await g.invoke(0x003189D0u, 0x00318B24u);
                                                                c.r[v1].d[0] = cuenta_s1;
                                                                g.cycles(3);
                                                                seguir1 = c.r[v1].sd[0] > 0;
                                                                cuenta_s1 = word(static_cast<std::uint32_t>(cuenta_s1) - 1u);
                                                                if (seguir1) { co_await g.loop(0x00318B10u); }
                                                            } while (seguir1);
                                                        }
                                                    }
                                                    c.r[v1].d[0] = cuenta_s3;
                                                    g.cycles(3);
                                                    seguir3 = c.r[v1].sd[0] > 0;
                                                    cuenta_s3 = word(static_cast<std::uint32_t>(cuenta_s3) - 1u);
                                                    if (seguir3) { co_await g.loop(0x00318AD0u); }
                                                } while (seguir3);
                                                g.cycles(1);
                                            }
                                        }
                                        c.r[v1].d[0] = cuenta_s4;
                                        g.cycles(3);
                                        seguir4 = c.r[v1].sd[0] > 0;
                                        cuenta_s4 = word(static_cast<std::uint32_t>(cuenta_s4) - 1u);
                                        if (seguir4) { co_await g.loop(0x00318A98u); }
                                    } while (seguir4);
                                    g.cycles(1);
                                }
                            }
                            c.r[v1].d[0] = cuenta_s5;
                            g.cycles(3);
                            seguir5 = c.r[v1].sd[0] > 0;
                            cuenta_s5 = word(static_cast<std::uint32_t>(cuenta_s5) - 1u);
                            if (seguir5) { co_await g.loop(0x00318A60u); }
                        } while (seguir5);
                        g.cycles(1);
                    }
                }
                c.r[v1].d[0] = cuenta_s6;
                g.cycles(3);
                seguir6 = c.r[v1].sd[0] > 0;
                cuenta_s6 = word(static_cast<std::uint32_t>(cuenta_s6) - 1u);
                if (seguir6) { co_await g.loop(0x00318A24u); }
            } while (seguir6);
            g.cycles(1);
        }
    }
    g.cycles(12);
    co_return c.r[v0].d[0];
}

// FUN_00220680: a0 = objeto, a1 = arg1, a2 = arg2, a3 = arg3. Llama a FUN_0013EE30 con la palabra en objeto+256
// y a FUN_0013D090 con arg1; escribe 1 en la media palabra en objeto+264 y reserva con FUN_00100480 (tamano
// 1 << 2) la tabla en objeto+272. Reserva 288 con FUN_00100590 y, si no es 0, llama a FUN_00152050; guarda
// el resultado en la palabra en la tabla. Llama a FUN_00151F80 y repite FUN_00151810 por cada elemento;
// luego llama a FUN_00327AB0, a la funcion de la tabla (offset 12 de la palabra en +152), a FUN_00327E60,
// FUN_00327E20, FUN_00327DF0, a la funcion de la tabla (offset 12 de la palabra en +248), a FUN_001516F0 y a
// FUN_00319220. Retorna 1.
Task FUN_00220680(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t objeto = c.r[a0].w[0];
    const std::uint64_t arg2 = c.r[a2].d[0];
    const std::uint64_t arg3 = c.r[a3].d[0];
    li(c, a0, g.read32((objeto + 256u)));
    g.cycles(14);
    const std::uint64_t arg1 = c.r[a1].d[0];
    { co_await g.invoke(0x0013EE30u, 0x002206B8u); }
    g.cycles(2);
    { c.r[a0].d[0] = arg1; co_await g.invoke(0x0013D090u, 0x002206C0u); }
    const std::uint64_t cantidad = g.read16((c.r[v0].w[0] + 2u));
    const std::uint64_t dato = c.r[v0].d[0];
    li(c, v0, 1u);
    g.write16((objeto + 264u), static_cast<std::uint16_t>(c.r[v0].w[0]));
    c.r[v0].d[0] = g.read16((objeto + 264u));
    g.cycles(7);
    { li(c, a0, c.r[v0].w[0] << 2); co_await g.invoke(0x00100480u, 0x002206DCu); }
    g.write32((objeto + 272u), c.r[v0].w[0]);
    g.cycles(3);
    { li(c, a0, 288u); co_await g.invoke(0x00100590u, 0x002206E8u); }
    g.cycles(2);
    const std::uint64_t nuevo = c.r[v0].d[0];
    if (nuevo != 0ull) {
        g.cycles(2);
        { c.r[a0].d[0] = nuevo; co_await g.invoke(0x00152050u, 0x002206F8u); }
    }
    li(c, v0, g.read32((objeto + 272u)));
    g.write32((c.r[v0].w[0]), static_cast<std::uint32_t>(nuevo));
    li(c, v0, g.read32((objeto + 272u)));
    li(c, a0, g.read32((c.r[v0].w[0])));
    g.cycles(6);
    { c.r[a1].d[0] = cantidad; co_await g.invoke(0x00151F80u, 0x00220710u); }
    const std::uint64_t total = cantidad & 65535ull;
    g.cycles(4);
    std::uint64_t indice = 0ull;
    if (total > 0ull) {
        bool otra_vez;
        do {
            li(c, a1, g.read32((objeto + 272u)));
            c.r[a0].d[0] = indice & 65535ull;
            li(c, v1, c.r[a0].w[0] << 1);
            li(c, v0, g.read32((static_cast<std::uint32_t>(dato) + 8u)));
            li(c, v1, c.r[v1].w[0] + c.r[a0].w[0]);
            c.r[a2].d[0] = 0ull;
            li(c, v1, c.r[v1].w[0] << 4);
            c.r[a3].d[0] = 0ull;
            c.r[t0].d[0] = arg2;
            c.r[t1].d[0] = arg3;
            li(c, a0, g.read32((c.r[a1].w[0])));
            g.cycles(13);
            { li(c, a1, c.r[v0].w[0] + c.r[v1].w[0]); co_await g.invoke(0x00151810u, 0x00220754u); }
            li(c, v0, static_cast<std::uint32_t>(indice) + 1u);
            indice = c.r[v0].d[0] & 65535ull;
            c.r[v0].d[0] = static_cast<std::int64_t>(indice) < static_cast<std::int64_t>(total) ? 1ull : 0ull;
            g.cycles(5);
            otra_vez = c.r[v0].d[0] != 0ull;
            if (otra_vez) { co_await g.loop(0x00220720u); }
        } while (otra_vez);
    }
    li(c, v0, g.read32((objeto + 272u)));
    li(c, a2, 1u);
    c.r[a1].d[0] = 0ull;
    c.r[a3].d[0] = 0ull;
    c.r[t0].d[0] = c.r[a2].d[0];
    c.r[t1].d[0] = 0ull;
    li(c, v0, g.read32((c.r[v0].w[0])));
    g.write16((c.r[v0].w[0] + 48u), static_cast<std::uint16_t>(0u));
    li(c, v0, g.read32((objeto + 272u)));
    li(c, v0, g.read32((c.r[v0].w[0])));
    g.cycles(12);
    { li(c, a0, c.r[v0].w[0] + 144u); co_await g.invoke(0x00327AB0u, 0x00220798u); }
    li(c, v0, g.read32((objeto + 272u)));
    li(c, v0, g.read32((c.r[v0].w[0])));
    std::uint32_t funcion = g.read32((c.r[v0].w[0] + 152u));
    funcion = g.read32((funcion + 12u));
    g.cycles(6);
    { li(c, a0, c.r[v0].w[0] + 144u); co_await g.invoke(funcion, 0x002207B0u); }
    li(c, v0, g.read32((objeto + 272u)));
    li(c, a1, 1u);
    c.r[a2].d[0] = 0ull;
    c.r[a3].d[0] = 0ull;
    c.r[t0].d[0] = c.r[a1].d[0];
    li(c, v0, g.read32((c.r[v0].w[0])));
    const std::uint64_t sub = word(c.r[v0].w[0] + 240u);
    g.cycles(9);
    { c.r[a0].d[0] = sub; co_await g.invoke(0x00327E60u, 0x002207D4u); }
    c.r[a0].d[0] = sub;
    c.r[a1].d[0] = 0ull;
    g.cycles(4);
    { c.r[a2].d[0] = 0ull; co_await g.invoke(0x00327E20u, 0x002207E4u); }
    li(c, a1, 1u);
    c.r[a0].d[0] = sub;
    g.cycles(4);
    { c.r[a2].d[0] = c.r[a1].d[0]; co_await g.invoke(0x00327DF0u, 0x002207F4u); }
    li(c, v0, g.read32((objeto + 272u)));
    li(c, v0, g.read32((c.r[v0].w[0])));
    funcion = g.read32((c.r[v0].w[0] + 248u));
    funcion = g.read32((funcion + 12u));
    g.cycles(6);
    { li(c, a0, c.r[v0].w[0] + 240u); co_await g.invoke(funcion, 0x0022080Cu); }
    li(c, v0, g.read32((objeto + 272u)));
    li(c, a0, g.read32((c.r[v0].w[0])));
    g.cycles(4);
    { li(c, a1, 216u); co_await g.invoke(0x001516F0u, 0x0022081Cu); }
    li(c, v0, g.read32((objeto + 272u)));
    li(c, a0, g.read32((c.r[v0].w[0])));
    g.cycles(2);
    g.cycles(2);
    { c.r[a1].d[0] = 0ull | 32768ull; co_await g.invoke(0x00319220u, 0x0022082Cu); }
    li(c, v0, 1u);
    g.cycles(10);
    { co_return c.r[v0].d[0]; }
}

// FUN_0014CFF0: a0 = objeto, a1 = arg1, a2 = arg2, a3 = modo, t0 conservado. Guarda arg1 y arg2 en 16 bits en
// objeto+52 y +54 y lee el byte en objeto+58. Reserva 256 bytes con operator_new_00100590 (en tres ramas, segun
// ese byte y segun si a3 < 2) y, si el resultado no es 0, llama a construct_003263E0 con a0 = bloque, a1 = arg1 o la
// palabra en (palabra en (palabra en objeto+32)+8) dividida entre 4, a2 = arg2, a3 = modo y t0 de entrada. El
// bloque se guarda en objeto+16. Luego llama por la tabla de la palabra en (palabra en objeto+16)+20 (offset 16)
// y, si el byte en objeto+58 no es 0, escribe arg1 y arg2 en 16 bits en el bloque. Cierra con FUN_00326320,
// FUN_00328270, FUN_00328230, FUN_003281F0, FUN_003281C0 y FUN_00328160 sobre bloque+32. Retorna el v0 de la
// ultima llamada.
Task FUN_0014CFF0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t t0_entrada = c.r[t0].d[0];
    const std::uint32_t objeto = c.r[a0].w[0];
    const std::uint64_t arg1 = c.r[a1].d[0];
    const std::uint64_t arg2 = c.r[a2].d[0];
    g.write16((c.r[a0].w[0] + 52u), static_cast<std::uint16_t>(static_cast<std::uint32_t>(arg1)));
    g.write16((c.r[a0].w[0] + 54u), static_cast<std::uint16_t>(static_cast<std::uint32_t>(arg2)));
    c.r[v0].d[0] = g.read8((c.r[a0].w[0] + 58u));
    g.cycles(18);
    const std::uint64_t modo = c.r[a3].d[0];
    if (c.r[v0].d[0] != 0ull) {
        li(c, v0, g.read32((objeto + 32u)));
        const bool modo_menor_2 = modo < static_cast<std::uint64_t>(2ll);
        li(c, v0, g.read32((c.r[v0].w[0])));
        g.cycles(5);
        const std::uint64_t tamano = word(g.read32((c.r[v0].w[0] + 8u)));
        if (modo_menor_2) {
            g.cycles(2);
            { li(c, a0, 256u); co_await g.invoke(0x00100590u, 0x0014D054u); }
            g.cycles(2);
            const std::uint64_t bloque = c.r[v0].d[0];
            if (bloque != 0ull) {
                g.cycles(2);
                if (!(static_cast<std::int64_t>(tamano) >= 0)) {
                    li(c, v0, static_cast<std::uint32_t>(tamano) + 3u);
                    li(c, a1, static_cast<std::uint32_t>(static_cast<std::int32_t>(c.r[v0].w[0]) >> 2));
                    g.cycles(2);
                } else {
                    li(c, a1, static_cast<std::uint32_t>(static_cast<std::int32_t>(static_cast<std::uint32_t>(tamano)) >> 2));
                }
                c.r[a3].d[0] = modo;
                c.r[t0].d[0] = t0_entrada;
                c.r[a0].d[0] = bloque;
                g.cycles(5);
                { c.r[a2].d[0] = arg2; co_await g.invoke(0x003263E0u, 0x0014D138u); }
                g.cycles(2);
                co_await g.loop(0x0014D05Cu);
                g.cycles(2);
                g.write32((objeto + 16u), static_cast<std::uint32_t>(bloque));
            } else {
                g.cycles(2);
                g.write32((objeto + 16u), static_cast<std::uint32_t>(bloque));
            }
        } else {
            g.cycles(2);
            { li(c, a0, 256u); co_await g.invoke(0x00100590u, 0x0014D06Cu); }
            g.cycles(2);
            const std::uint64_t bloque = c.r[v0].d[0];
            if (bloque != 0ull) {
                c.r[a1].d[0] = tamano;
                c.r[a3].d[0] = modo;
                c.r[t0].d[0] = t0_entrada;
                c.r[a0].d[0] = bloque;
                g.cycles(6);
                { c.r[a2].d[0] = arg2; co_await g.invoke(0x003263E0u, 0x0014D158u); }
                g.cycles(2);
                g.write32((objeto + 16u), static_cast<std::uint32_t>(bloque));
                co_await g.loop(0x0014D078u);
            } else {
                g.write32((objeto + 16u), static_cast<std::uint32_t>(bloque));
                g.cycles(1);
            }
        }
    } else {
        g.cycles(2);
        { li(c, a0, 256u); co_await g.invoke(0x00100590u, 0x0014D168u); }
        g.cycles(2);
        const std::uint64_t bloque = c.r[v0].d[0];
        if (bloque != 0ull) {
            c.r[a3].d[0] = modo;
            c.r[t0].d[0] = t0_entrada;
            c.r[a0].d[0] = bloque;
            c.r[a1].d[0] = arg1;
            g.cycles(6);
            { c.r[a2].d[0] = arg2; co_await g.invoke(0x003263E0u, 0x0014D190u); }
            g.cycles(2);
            co_await g.loop(0x0014D170u);
        }
        g.cycles(2);
        g.write32((objeto + 16u), static_cast<std::uint32_t>(bloque));
        co_await g.loop(0x0014D078u);
    }
    li(c, a0, g.read32((objeto + 16u)));
    li(c, v0, g.read32((objeto + 32u)));
    std::uint32_t metodo = g.read32((c.r[a0].w[0] + 20u));
    metodo = g.read32((metodo + 16u));
    g.cycles(6);
    { li(c, a1, g.read32((c.r[v0].w[0]))); co_await g.invoke(metodo, 0x0014D090u); }
    c.r[v0].d[0] = g.read8((objeto + 58u));
    g.cycles(3);
    if (c.r[v0].d[0] != 0ull) {
        li(c, v0, g.read32((objeto + 16u)));
        g.write16((c.r[v0].w[0]), static_cast<std::uint16_t>(static_cast<std::uint32_t>(arg1)));
        g.cycles(4);
        g.write16((c.r[v0].w[0] + 2u), static_cast<std::uint16_t>(static_cast<std::uint32_t>(arg2)));
        co_await g.loop(0x0014D09Cu);
    }
    li(c, a1, g.read32((objeto + 20u)));
    g.cycles(3);
    { li(c, a0, g.read32((objeto + 16u))); co_await g.invoke(0x00326320u, 0x0014D0A8u); }
    std::uint64_t bloque_obj = word(g.read32((objeto + 16u)));
    li(c, a1, 1u);
    c.r[a2].d[0] = 0ull;
    c.r[a3].d[0] = 0ull;
    g.cycles(6);
    { li(c, a0, static_cast<std::uint32_t>(bloque_obj) + 32u); co_await g.invoke(0x00328270u, 0x0014D0C0u); }
    li(c, a0, static_cast<std::uint32_t>(bloque_obj) + 32u);
    li(c, a1, 1u);
    g.cycles(4);
    { c.r[a2].d[0] = 0ull; co_await g.invoke(0x00328230u, 0x0014D0D0u); }
    li(c, a0, static_cast<std::uint32_t>(bloque_obj) + 32u);
    c.r[a1].d[0] = 0ull;
    g.cycles(4);
    { li(c, a2, 1u); co_await g.invoke(0x003281F0u, 0x0014D0E0u); }
    bloque_obj = word(g.read32((objeto + 16u)));
    c.r[a1].d[0] = 0ull;
    c.r[a2].d[0] = 0ull;
    g.cycles(5);
    { li(c, a0, static_cast<std::uint32_t>(bloque_obj) + 32u); co_await g.invoke(0x003281C0u, 0x0014D0F4u); }
    li(c, a0, static_cast<std::uint32_t>(bloque_obj) + 32u);
    c.r[a1].d[0] = 0ull;
    c.r[a2].d[0] = 0ull;
    c.r[a3].d[0] = 0ull;
    g.cycles(6);
    { c.r[t0].d[0] = 0ull; co_await g.invoke(0x00328160u, 0x0014D10Cu); }
    g.cycles(2);
    g.cycles(9);
    { co_return c.r[v0].d[0]; }
}

// FUN_00328700: a0 = objeto, a1 = destino de las llamadas. Lee el entero de 16 bits en objeto+28 y, mientras la
// posicion
// acumulada sea menor, recorre bloques de min(resto, palabra en objeto+80) elementos: arma y escribe la palabra de
// 64 bits
// en objeto+48 y llama FUN_00325650; luego llama FUN_00319760, FUN_003255F0, FUN_00319700, FUN_003255F0, FUN_003196D0,
// FUN_003255F0, FUN_003196B0, FUN_003255F0 y FUN_003168B0. Retorna el v0 de la ultima llamada.
Task FUN_00328700(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t objeto = c.r[a0].d[0];
    const std::uint32_t obj = static_cast<std::uint32_t>(objeto);
    const std::uint64_t destino = c.r[a1].d[0];
    c.r[a1].d[0] = g.read16((c.r[a0].w[0] + 28u));
    g.cycles(14);
    std::uint64_t pos = 0ull;
    if (0ll < c.r[a1].sd[0]) {
        bool seguir;
        do {
            li(c, a0, g.read32((obj + 80u)));
            li(c, v0, static_cast<std::uint32_t>(pos) + c.r[a0].w[0]);
            const bool completo = c.r[v0].sd[0] < c.r[a1].sd[0];
            g.cycles(5);
            if (completo) {
                g.cycles(2);
                li(c, v0, c.r[a0].w[0] << 2);
            } else {
                li(c, a0, c.r[a1].w[0] - static_cast<std::uint32_t>(pos));
                li(c, v0, c.r[a0].w[0] << 2);
                g.cycles(2);
            }
            c.r[v1].d[0] = c.r[a0].d[0] << 32;
            li(c, v0, c.r[v0].w[0] - 1u);
            c.r[v1].d[0] = static_cast<std::uint64_t>(c.r[v1].sd[0] >> 32);
            li(c, v0, c.r[v0].w[0] >> 4);
            c.r[t0].d[0] = ld64((obj + 48u));
            li(c, v0, c.r[v0].w[0] + 1u);
            c.r[t1].d[0] = c.r[v1].d[0] & 32767ull;
            li(c, v0, c.r[v0].w[0] << 4);
            li(c, v1, 0u - 32768u);
            const std::uint32_t cuenta = c.r[v0].w[0] >> 2;
            c.r[a0].d[0] = destino;
            c.r[v0].sd[0] = static_cast<std::int32_t>(0x01000000u);
            li(c, a1, obj + 48u);
            c.r[a3].d[0] = c.r[v0].d[0] | 257ull;
            li(c, a2, 16u);
            c.r[v0].sd[0] = static_cast<std::int32_t>(0x6C010000u);
            c.r[v1].d[0] = c.r[t0].d[0] & c.r[v1].d[0];
            c.r[t0].d[0] = c.r[v0].d[0] | 32768ull;
            c.r[v0].d[0] = c.r[v1].d[0] | c.r[t1].d[0];
            g.cycles(21);
            st64((obj + 48u), c.r[v0].d[0]);
            co_await g.invoke(0x00325650u, 0x003287B0u);
            c.r[v0].d[0] = g.read8((obj + 40u));
            mmi::mult(c, 0, cuenta, c.r[v0].w[0]);
            std::uint64_t producto = c.lo.d[0];
            c.r[a0].d[0] = objeto;
            g.cycles(5);
            c.r[a1].d[0] = pos;
            co_await g.invoke(0x00319760u, 0x003287C4u);
            c.r[a1].d[0] = c.r[v0].d[0];
            li(c, v1, static_cast<std::uint32_t>(producto) << 16);
            c.r[v0].sd[0] = static_cast<std::int32_t>(0x6C000000u);
            li(c, a2, static_cast<std::uint32_t>(producto) << 4);
            c.r[v0].d[0] = c.r[v0].d[0] | 32769ull;
            c.r[a0].d[0] = destino;
            c.r[t0].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
            c.r[v0].sd[0] = static_cast<std::int32_t>(0x01000000u);
            g.cycles(10);
            c.r[a3].d[0] = c.r[v0].d[0] | 516ull;
            co_await g.invoke(0x003255F0u, 0x003287ECu);
            c.r[a0].d[0] = objeto;
            c.r[a1].d[0] = pos;
            g.cycles(4);
            producto = word(cuenta << 16);
            co_await g.invoke(0x00319700u, 0x003287FCu);
            c.r[v1].d[0] = g.read8((obj + 42u));
            mmi::mult(c, 0, cuenta, c.r[v1].w[0]);
            c.r[a2].d[0] = c.lo.d[0];
            c.r[a1].d[0] = c.r[v0].d[0];
            c.r[v0].sd[0] = static_cast<std::int32_t>(0x6C000000u);
            c.r[a0].d[0] = destino;
            c.r[v1].d[0] = c.r[v0].d[0] | 32771ull;
            li(c, a2, c.r[a2].w[0] << 3);
            c.r[v0].sd[0] = static_cast<std::int32_t>(0x01000000u);
            c.r[t0].d[0] = producto | c.r[v1].d[0];
            g.cycles(11);
            c.r[a3].d[0] = c.r[v0].d[0] | 260ull;
            co_await g.invoke(0x003255F0u, 0x00328828u);
            c.r[v0].d[0] = g.read8((obj + 43u));
            mmi::mult(c, 0, cuenta, c.r[v0].w[0]);
            const std::uint64_t producto2 = c.lo.d[0];
            c.r[a0].d[0] = objeto;
            g.cycles(5);
            c.r[a1].d[0] = pos;
            co_await g.invoke(0x003196D0u, 0x0032883Cu);
            c.r[a1].d[0] = c.r[v0].d[0];
            li(c, v1, static_cast<std::uint32_t>(producto2) << 16);
            c.r[v0].sd[0] = static_cast<std::int32_t>(0x6E000000u);
            li(c, a2, static_cast<std::uint32_t>(producto2) << 2);
            c.r[v0].d[0] = c.r[v0].d[0] | 49156ull;
            c.r[a0].d[0] = destino;
            c.r[t0].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
            c.r[v0].sd[0] = static_cast<std::int32_t>(0x01000000u);
            g.cycles(10);
            c.r[a3].d[0] = c.r[v0].d[0] | 260ull;
            co_await g.invoke(0x003255F0u, 0x00328864u);
            c.r[a0].d[0] = objeto;
            g.cycles(3);
            c.r[a1].d[0] = pos;
            co_await g.invoke(0x003196B0u, 0x00328870u);
            c.r[a1].d[0] = c.r[v0].d[0];
            li(c, a2, cuenta << 3);
            c.r[v0].sd[0] = static_cast<std::int32_t>(0x7D000000u);
            c.r[a0].d[0] = destino;
            c.r[v1].d[0] = c.r[v0].d[0] | 49153ull;
            c.r[v0].sd[0] = static_cast<std::int32_t>(0x01000000u);
            c.r[t0].d[0] = producto | c.r[v1].d[0];
            g.cycles(9);
            c.r[a3].d[0] = c.r[v0].d[0] | 260ull;
            co_await g.invoke(0x003255F0u, 0x00328894u);
            c.r[a0].d[0] = objeto;
            g.cycles(3);
            c.r[a1].d[0] = destino;
            co_await g.invoke(0x003168B0u, 0x003288A0u);
            li(c, v1, g.read32((obj + 80u)));
            c.r[a1].d[0] = g.read16((obj + 28u));
            pos = word(static_cast<std::uint32_t>(pos) + c.r[v1].w[0]);
            c.r[v1].d[0] = static_cast<std::int64_t>(pos) < c.r[a1].sd[0] ? 1ull : 0ull;
            g.cycles(6);
            seguir = c.r[v1].d[0] != 0ull;
            if (seguir) { co_await g.loop(0x00328738u); }
        } while (seguir);
    }
    g.cycles(9);
    co_return c.r[v0].d[0];
}

// lote l147.

// Ayuda de FUN_0014A8A0, tras cada llamada a libm_floorf_0011CF70: fp1 = 0x4F000000; si f0 < 0x4F000000 convierte f0
// con cvt.w.s (v1 = resultado & 255, 6+4 ciclos); si no, convierte f0 - 0x4F000000 y hace OR con 0x80000000 antes de
// enmascarar con 255 (6+7 ciclos). Deja el byte en v1 y v0 = 0x4F000000 (o 0x80000000 en la segunda rama).
static void convertir_a_byte_0014A8A0(Guest &g, Cpu &c, std::uint32_t &fp1) {
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x4F000000u);
    fp1 = c.r[v0].w[0];
    fpu_compare(c, fp::key(fp1) <= fp::key(c.f[0]));
    g.cycles(6);
    if ((c.fcr31 & kFpuCondition) == 0) {
        c.f[0] = fp::cvt_w_s(c.f[0]);
        li(c, v1, c.f[0]);
        g.cycles(4);
        c.r[v1].d[0] = c.r[v1].d[0] & 255ull;
    } else {
        c.f[0] = fp::ee::sub(c.fcr31, c.f[0], fp1);
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x80000000u);
        c.f[0] = fp::cvt_w_s(c.f[0]);
        li(c, v1, c.f[0]);
        c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
        c.r[v1].d[0] = c.r[v1].d[0] & 255ull;
        g.cycles(7);
    }
}

// Deja en v1 el byte (&255) de c.f[0] convertido con cvt_w_s: si 0x4F000000 <= c.f[0] (como float) resta antes
// 0x4F000000 y hace OR con 0x80000000 (7 ciclos); si no convierte directo (6 + 4 ciclos).
static void FUN_0014BBD0_a_byte(Guest &g, Cpu &c) {
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x4F000000u);
    const std::uint32_t limite = c.r[v0].w[0];
    fpu_compare(c, fp::key(limite) <= fp::key(c.f[0]));
    g.cycles(6);
    if ((c.fcr31 & kFpuCondition) == 0) {
        c.f[0] = fp::cvt_w_s(c.f[0]);
        li(c, v1, c.f[0]);
        g.cycles(4);
        c.r[v1].d[0] = c.r[v1].d[0] & 255ull;
    } else {
        c.f[0] = fp::ee::sub(c.fcr31, c.f[0], limite);
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x80000000u);
        c.f[0] = fp::cvt_w_s(c.f[0]);
        li(c, v1, c.f[0]);
        c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
        c.r[v1].d[0] = c.r[v1].d[0] & 255ull;
        g.cycles(7);
    }
}

// FUN_00329700: a0 = objeto, a1 = arg1. Con n = halfword sin signo en objeto+28 (se relee en cada vuelta), si n > 0
// repite (do-while) mientras indice < n, con indice empezando en 0: en cada vuelta toma m = palabra en objeto+80 si
// indice + m < n y si no n - indice, escribe una palabra de 8 bytes en objeto+48 y llama FUN_00325650 (a0 = arg1,
// a1 = objeto+48, a2 = 16). Luego llama FUN_00319760, FUN_003255F0, FUN_00319700, FUN_003255F0, FUN_003196D0,
// FUN_003255F0, FUN_003196B0, FUN_003255F0 (FUN_00319760, FUN_00319700, FUN_003196D0 y FUN_003196B0 reciben
// a0 = objeto,
// a1 = indice) y FUN_003168B0 (a0 = objeto, a1 = arg1); despues suma la palabra en objeto+80 a indice. Retorna el v0 de
// la ultima llamada o el v0 entrante si n no es mayor que 0.
Task FUN_00329700(Guest &g) {
    Cpu &c = *g.c;
    std::uint64_t asm_tmp = c.r[at].d[0];
    std::uint64_t producto_a = c.r[s0].d[0];
    std::uint32_t cantidad = c.r[s1].w[0];
    std::uint64_t indice = c.r[s2].d[0];
    std::uint64_t arg1 = c.r[s3].d[0];
    std::uint64_t objeto = c.r[s4].d[0];
    std::uint64_t producto_b = c.r[s5].d[0];
    objeto = c.r[a0].d[0];
    arg1 = c.r[a1].d[0];
    c.r[a1].d[0] = g.read16((c.r[a0].w[0] + 28u));
    asm_tmp = 0ll < c.r[a1].sd[0] ? 1ull : 0ull;
    g.cycles(14);
    indice = 0ull;
    if (asm_tmp != 0ull) {
        bool again;
        do {
            li(c, a0, g.read32((static_cast<std::uint32_t>(objeto) + 80u)));
            li(c, v0, static_cast<std::uint32_t>(indice) + c.r[a0].w[0]);
            asm_tmp = c.r[v0].sd[0] < c.r[a1].sd[0] ? 1ull : 0ull;
            g.cycles(5);
            if (asm_tmp != 0ull) {
                g.cycles(2);
                li(c, v0, c.r[a0].w[0] << 2);
            } else {
                li(c, a0, c.r[a1].w[0] - static_cast<std::uint32_t>(indice));
                li(c, v0, c.r[a0].w[0] << 2);
                g.cycles(2);
            }
            c.r[v1].d[0] = c.r[a0].d[0] << 32;
            li(c, v0, c.r[v0].w[0] - 1u);
            c.r[v1].d[0] = static_cast<std::uint64_t>(c.r[v1].sd[0] >> 32);
            li(c, v0, c.r[v0].w[0] >> 4);
            c.r[t0].d[0] = ld64((static_cast<std::uint32_t>(objeto) + 48u));
            li(c, v0, c.r[v0].w[0] + 1u);
            c.r[t1].d[0] = c.r[v1].d[0] & 32767ull;
            li(c, v0, c.r[v0].w[0] << 4);
            li(c, v1, 0u - 32768u);
            cantidad = c.r[v0].w[0] >> 2;
            c.r[a0].d[0] = arg1;
            c.r[v0].sd[0] = static_cast<std::int32_t>(0x01000000u);
            li(c, a1, static_cast<std::uint32_t>(objeto) + 48u);
            c.r[a3].d[0] = c.r[v0].d[0] | 257ull;
            li(c, a2, 16u);
            c.r[v0].sd[0] = static_cast<std::int32_t>(0x6C010000u);
            c.r[v1].d[0] = c.r[t0].d[0] & c.r[v1].d[0];
            c.r[t0].d[0] = c.r[v0].d[0] | 32768ull;
            c.r[v0].d[0] = c.r[v1].d[0] | c.r[t1].d[0];
            g.cycles(21);
            { st64((static_cast<std::uint32_t>(objeto) + 48u), c.r[v0].d[0]); co_await g.invoke(0x00325650u, 0x003297B0u); }
            c.r[v0].d[0] = g.read8((static_cast<std::uint32_t>(objeto) + 40u));
            mmi::mult(c, 0, cantidad, c.r[v0].w[0]);
            producto_a = c.lo.d[0];
            c.r[a0].d[0] = objeto;
            g.cycles(5);
            { c.r[a1].d[0] = indice; co_await g.invoke(0x00319760u, 0x003297C4u); }
            c.r[a1].d[0] = c.r[v0].d[0];
            li(c, v1, static_cast<std::uint32_t>(producto_a) << 16);
            c.r[v0].sd[0] = static_cast<std::int32_t>(0x6C000000u);
            li(c, a2, static_cast<std::uint32_t>(producto_a) << 4);
            c.r[v0].d[0] = c.r[v0].d[0] | 32769ull;
            c.r[a0].d[0] = arg1;
            c.r[t0].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
            c.r[v0].sd[0] = static_cast<std::int32_t>(0x01000000u);
            g.cycles(10);
            { c.r[a3].d[0] = c.r[v0].d[0] | 773ull; co_await g.invoke(0x003255F0u, 0x003297ECu); }
            c.r[a0].d[0] = objeto;
            c.r[a1].d[0] = indice;
            g.cycles(4);
            { producto_a = word(cantidad << 16); co_await g.invoke(0x00319700u, 0x003297FCu); }
            c.r[v1].d[0] = g.read8((static_cast<std::uint32_t>(objeto) + 42u));
            mmi::mult(c, 0, cantidad, c.r[v1].w[0]);
            c.r[a2].d[0] = c.lo.d[0];
            c.r[a1].d[0] = c.r[v0].d[0];
            c.r[v0].sd[0] = static_cast<std::int32_t>(0x6C000000u);
            c.r[a0].d[0] = arg1;
            c.r[v1].d[0] = c.r[v0].d[0] | 32772ull;
            li(c, a2, c.r[a2].w[0] << 3);
            c.r[v0].sd[0] = static_cast<std::int32_t>(0x01000000u);
            c.r[t0].d[0] = producto_a | c.r[v1].d[0];
            g.cycles(11);
            { c.r[a3].d[0] = c.r[v0].d[0] | 261ull; co_await g.invoke(0x003255F0u, 0x00329828u); }
            c.r[v0].d[0] = g.read8((static_cast<std::uint32_t>(objeto) + 43u));
            mmi::mult(c, 0, cantidad, c.r[v0].w[0]);
            producto_b = c.lo.d[0];
            c.r[a0].d[0] = objeto;
            g.cycles(5);
            { c.r[a1].d[0] = indice; co_await g.invoke(0x003196D0u, 0x0032983Cu); }
            c.r[a1].d[0] = c.r[v0].d[0];
            li(c, v1, static_cast<std::uint32_t>(producto_b) << 16);
            c.r[v0].sd[0] = static_cast<std::int32_t>(0x6E000000u);
            li(c, a2, static_cast<std::uint32_t>(producto_b) << 2);
            c.r[v0].d[0] = c.r[v0].d[0] | 49157ull;
            c.r[a0].d[0] = arg1;
            c.r[t0].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
            c.r[v0].sd[0] = static_cast<std::int32_t>(0x01000000u);
            g.cycles(10);
            { c.r[a3].d[0] = c.r[v0].d[0] | 261ull; co_await g.invoke(0x003255F0u, 0x00329864u); }
            c.r[a0].d[0] = objeto;
            g.cycles(3);
            { c.r[a1].d[0] = indice; co_await g.invoke(0x003196B0u, 0x00329870u); }
            c.r[a1].d[0] = c.r[v0].d[0];
            li(c, a2, cantidad << 3);
            c.r[v0].sd[0] = static_cast<std::int32_t>(0x7D000000u);
            c.r[a0].d[0] = arg1;
            c.r[v1].d[0] = c.r[v0].d[0] | 49153ull;
            c.r[v0].sd[0] = static_cast<std::int32_t>(0x01000000u);
            c.r[t0].d[0] = producto_a | c.r[v1].d[0];
            g.cycles(9);
            { c.r[a3].d[0] = c.r[v0].d[0] | 261ull; co_await g.invoke(0x003255F0u, 0x00329894u); }
            c.r[a0].d[0] = objeto;
            g.cycles(3);
            { c.r[a1].d[0] = arg1; co_await g.invoke(0x003168B0u, 0x003298A0u); }
            li(c, v1, g.read32((static_cast<std::uint32_t>(objeto) + 80u)));
            c.r[a1].d[0] = g.read16((static_cast<std::uint32_t>(objeto) + 28u));
            indice = word(static_cast<std::uint32_t>(indice) + c.r[v1].w[0]);
            c.r[v1].d[0] = static_cast<std::int64_t>(indice) < c.r[a1].sd[0] ? 1ull : 0ull;
            g.cycles(6);
            again = c.r[v1].d[0] != 0ull;
            if (again) { co_await g.loop(0x00329738u); }
        } while (again);
    }
    g.cycles(9);
    { co_return c.r[v0].d[0]; }
}

// FUN_0013EFC0: a0 = objeto, f12 = paso. Si (float en objeto+28 <= 0.0) y no (float en objeto+36 <= 0.0) copia el
// float en objeto+40 a objeto+20. Calcula fp20 = f12 * (float en objeto+20); si no (float en objeto+28 <= 0.0) escribe
// 0.0 en objeto+24 y resta fp20 al float en objeto+28. Si (float en objeto+28 <= 0.0): si no (float en objeto+36 <=
// 0.0) y el byte en objeto+32 es 0 lo pone en 1, o si no es 0 resta fp20 al float en objeto+36; si (float en objeto+36
// <= 0.0) escribe 0.0 en objeto+40 y +36, 0 en el byte objeto+32 y 1.0 en objeto+20. Luego, si (float en objeto+28 <=
// 0.0): escribe 0.0 en objeto+28, resta 10000.0 al float en objeto+16 si no es <= 10000.0, escribe en objeto+16 esa
// suma con fp20, escribe en objeto+24 el incremento, o 8.0 si el incremento no es <= 8.0, y 0.0 si lo escrito es menor
// que 0.0. Despues, si la palabra en objeto+4 no es 0 llama a FUN_0013EFC0 con a0 = esa palabra; si la palabra en
// objeto+8 no es 0 llama a FUN_0013EFC0 con a0 = esa palabra (f12 = fp20 si (float en objeto+28 <= 0.0), si no f12 =
// 0.0). Retorna el v0 de la ultima llamada o el v0 entrante.
Task FUN_0013EFC0(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t fp1 = c.f[1];
    std::uint32_t fp2 = c.f[2];
    std::uint32_t fp3 = c.f[3];
    std::uint64_t objeto = c.r[s0].d[0];
    std::uint32_t fp20 = c.f[20];
    fp1 = 0u;
    c.f[0] = g.read32((c.r[a0].w[0] + 28u));
    fpu_compare(c, fp::key(c.f[0]) <= fp::key(fp1));
    g.cycles(9);
    { const bool cond_falsa = !(c.fcr31 & kFpuCondition); objeto = c.r[a0].d[0];
        if (!cond_falsa) {
            c.f[0] = g.read32((static_cast<std::uint32_t>(objeto) + 36u));
            fpu_compare(c, fp::key(c.f[0]) <= fp::key(fp1));
            g.cycles(4);
            if ((c.fcr31 & kFpuCondition) == 0) {
                c.f[0] = g.read32((static_cast<std::uint32_t>(objeto) + 40u));
                g.write32((static_cast<std::uint32_t>(objeto) + 20u), c.f[0]);
                g.cycles(2);
            }
        }
    }
    fp2 = g.read32((static_cast<std::uint32_t>(objeto) + 20u));
    fp1 = g.read32((static_cast<std::uint32_t>(objeto) + 28u));
    c.f[0] = 0u;
    fpu_compare(c, fp::key(fp1) <= fp::key(c.f[0]));
    g.cycles(7);
    { const bool cond_falsa = !(c.fcr31 & kFpuCondition); fp20 = fp::ee::mul(c.fcr31, c.f[12], fp2);
        if (cond_falsa) {
            g.write32((static_cast<std::uint32_t>(objeto) + 24u), c.f[0]);
            c.f[0] = g.read32((static_cast<std::uint32_t>(objeto) + 28u));
            c.f[0] = fp::ee::sub(c.fcr31, c.f[0], fp20);
            g.cycles(5);
            g.write32((static_cast<std::uint32_t>(objeto) + 28u), c.f[0]);
            co_await g.loop(0x0013F018u);
        }
    }
    c.f[0] = g.read32((static_cast<std::uint32_t>(objeto) + 28u));
    fp1 = 0u;
    fpu_compare(c, fp::key(c.f[0]) <= fp::key(fp1));
    g.cycles(6);
    if ((c.fcr31 & kFpuCondition) != 0) {
        c.f[0] = g.read32((static_cast<std::uint32_t>(objeto) + 36u));
        fpu_compare(c, fp::key(c.f[0]) <= fp::key(fp1));
        g.cycles(4);
        if ((c.fcr31 & kFpuCondition) == 0) {
            c.r[v1].d[0] = g.read8((static_cast<std::uint32_t>(objeto) + 32u));
            g.cycles(3);
            if (c.r[v1].d[0] == 0ull) {
                li(c, v1, 1u);
                g.cycles(3);
                g.write8((static_cast<std::uint32_t>(objeto) + 32u), static_cast<std::uint8_t>(c.r[v1].w[0]));
            } else {
                c.f[0] = g.read32((static_cast<std::uint32_t>(objeto) + 36u));
                c.f[0] = fp::ee::sub(c.fcr31, c.f[0], fp20);
                g.cycles(4);
                g.write32((static_cast<std::uint32_t>(objeto) + 36u), c.f[0]);
            }
        } else {
            g.write32((static_cast<std::uint32_t>(objeto) + 40u), fp1);
            c.r[v1].sd[0] = static_cast<std::int32_t>(0x3F800000u);
            g.write32((static_cast<std::uint32_t>(objeto) + 36u), fp1);
            g.write8((static_cast<std::uint32_t>(objeto) + 32u), static_cast<std::uint8_t>(0u));
            g.write32((static_cast<std::uint32_t>(objeto) + 20u), c.r[v1].w[0]);
            g.cycles(5);
        }
    }
    fp1 = g.read32((static_cast<std::uint32_t>(objeto) + 28u));
    c.f[0] = 0u;
    fpu_compare(c, fp::key(fp1) <= fp::key(c.f[0]));
    g.cycles(6);
    const bool cond_cierta = (c.fcr31 & kFpuCondition) != 0;
    if (cond_cierta) {
        g.write32((static_cast<std::uint32_t>(objeto) + 28u), c.f[0]);
        c.r[v1].sd[0] = static_cast<std::int32_t>(0x461C0000u);
        fp1 = g.read32((static_cast<std::uint32_t>(objeto) + 16u));
        c.r[v1].d[0] = c.r[v1].d[0] | 16384ull;
        c.f[0] = c.r[v1].w[0];
        fpu_compare(c, fp::key(fp1) <= fp::key(c.f[0]));
        g.cycles(9);
        if (!(c.fcr31 & kFpuCondition)) {
            c.f[0] = fp::ee::sub(c.fcr31, fp1, c.f[0]);
            g.cycles(3);
            g.write32((static_cast<std::uint32_t>(objeto) + 16u), c.f[0]);
            co_await g.loop(0x0013F11Cu);
        }
        fp2 = g.read32((static_cast<std::uint32_t>(objeto) + 16u));
        c.r[v1].sd[0] = static_cast<std::int32_t>(0x3F800000u);
        fp1 = c.r[v1].w[0];
        c.r[v1].sd[0] = static_cast<std::int32_t>(0x41000000u);
        c.f[0] = c.r[v1].w[0];
        fp3 = fp::ee::add(c.fcr31, fp2, fp20);
        fp2 = fp::ee::sub(c.fcr31, fp3, fp2);
        fp1 = fp::ee::mul(c.fcr31, fp2, fp1);
        fpu_compare(c, fp::key(fp1) <= fp::key(c.f[0]));
        g.write32((static_cast<std::uint32_t>(objeto) + 16u), fp3);
        g.cycles(12);
        { const bool cond_falsa = !(c.fcr31 & kFpuCondition); g.write32((static_cast<std::uint32_t>(objeto) + 24u), fp1);
            if (cond_falsa) {
                g.cycles(2);
                g.write32((static_cast<std::uint32_t>(objeto) + 24u), c.f[0]);
                co_await g.loop(0x0013F14Cu);
            }
        }
        fp1 = g.read32((static_cast<std::uint32_t>(objeto) + 24u));
        c.f[0] = 0u;
        fpu_compare(c, fp::key(fp1) < fp::key(c.f[0]));
        g.cycles(6);
        if (!(c.fcr31 & kFpuCondition)) {
            co_await g.loop(0x0013F0A8u);
        } else {
            g.cycles(2);
            g.write32((static_cast<std::uint32_t>(objeto) + 24u), c.f[0]);
            co_await g.loop(0x0013F0A8u);
        }
    }
    li(c, a0, g.read32((static_cast<std::uint32_t>(objeto) + 4u)));
    g.cycles(3);
    if (c.r[a0].d[0] != 0ull) {
        g.cycles(2);
        { co_await g.invoke(0x0013EFC0u, 0x0013F188u); }
        g.cycles(2);
        li(c, a0, g.read32((static_cast<std::uint32_t>(objeto) + 8u)));
        co_await g.loop(0x0013F0B8u);
    } else {
        li(c, a0, g.read32((static_cast<std::uint32_t>(objeto) + 8u)));
        g.cycles(1);
    }
    g.cycles(2);
    if (c.r[a0].d[0] == 0ull) {
        g.cycles(1);
        g.cycles(4);
        { co_return c.r[v0].d[0]; }
    }
    c.f[0] = g.read32((static_cast<std::uint32_t>(objeto) + 28u));
    c.f[12] = 0u;
    fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[12]));
    g.cycles(6);
    if ((c.fcr31 & kFpuCondition) != 0) {
        g.cycles(2);
        { c.f[12] = fp20; co_await g.invoke(0x0013EFC0u, 0x0013F0E0u); }
        g.cycles(2);
    } else {
        g.cycles(2);
        { co_await g.invoke(0x0013EFC0u, 0x0013F0F0u); }
    }
    g.cycles(2);
    g.cycles(4);
    { co_return c.r[v0].d[0]; }
}

// FUN_0032FB40: a0 = objeto, a1 = ancho, a2 = alto, a3 = arg3 (64 bits). Reserva 16 bytes con
// operator_new_00100590 y, si v0 no es 0, llama a FUN_0014D940 con a0 = bloque; guarda el bloque en objeto+0.
// Llama a FUN_0014D600 con a0 = palabra en objeto+0, a1 = a1 & 65535 y a2 = a2 & 65535. Reserva 64 bytes con
// operator_new_00100590 y, si v0 no es 0, llama a texture_construct_0014D5C0; guarda el bloque en objeto+4. Llama
// a FUN_0014CFD0 (a0 = palabra en objeto+4, a1 = 0, a2 = palabra en objeto+0, a3 = -1, t0 = 0) y a FUN_0014CFF0
// (a0 = palabra en objeto+4, a1 = ancho, a2 = alto, a3 = 0, t0 = 0). Con P = palabra en ((palabra en
// objeto+4)+16) llama a FUN_003281C0 (a0 = P+32, a1 = a2 = 1) y a FUN_00328160 (a0 = P+32, a1 = a2 = a3 = t0 =
// 0). Reserva 1344 bytes con operator_new_00100590 y, si v0 no es 0, llama a construct_002753E0 (a1 = palabra en
// (gp-28672), a2 = arg3); guarda el bloque en objeto+8. Escribe ancho, alto, 0 y 0 en la pila (sp+104, +108, +96,
// +100) y hace una llamada por tabla: palabra en ((palabra en ((palabra en objeto+8)+176))+56), con a0 = palabra
// en objeto+8, a1 = sp+96 y a2 = palabra en objeto+0. Pone el byte 1 en ((palabra en ((palabra en
// objeto+8)+236))+324) y llama a FUN_0015E850 (a0 = palabra en objeto+8, a1 = 0). Reserva 496 bytes con
// operator_new_00100590; si v0 no es 0 llama a FUN_0031A290 (a0 = bloque, a1 = a2 = a3 = 1), con Q = bloque+240
// llama a FUN_00321E50 (a0 = Q+4, a1 = 16, a2 = 0, y antes escribe Q+4 en bloque+240), a FUN_0031C550 (a0 =
// Q+32), escribe Q en Q+240, escribe en bloque+144 el valor 0x004B9650 (0x004C0000-27056) y llama a FUN_0031A180
// (a0 = bloque, a1 = bloque+272); en ambos casos guarda el bloque (o 0) en objeto+12. Por ultimo llama a
// FUN_00321C40 con a1 = palabra en objeto+12, a0 = palabra en ((palabra en objeto+8)+560) y a2 = palabra en
// (a0+16). Retorna v0 de la ultima llamada.
Task FUN_0032FB40(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t temp9 = c.r[t9].w[0];
    std::uint64_t objeto = c.r[a0].d[0];
    const std::uint32_t obj = static_cast<std::uint32_t>(objeto);
    std::uint64_t ancho = c.r[a1].d[0];
    std::uint64_t alto = c.r[a2].d[0];
    std::uint64_t arg3 = c.r[a3].d[0];
    std::uint64_t bloque = c.r[s1].d[0];
    std::uint64_t q240 = c.r[s0].d[0];
    std::uint64_t lectura = c.r[s4].d[0];
    li(c, a0, 16u);
    g.cycles(13);
    co_await g.invoke(0x00100590u, 0x0032FB74u);
    g.cycles(2);
    bloque = c.r[v0].d[0];
    if (c.r[v0].d[0] != 0ull) {
        g.cycles(2);
        c.r[a0].d[0] = bloque;
        co_await g.invoke(0x0014D940u, 0x0032FB84u);
    }
    g.write32(obj, static_cast<std::uint32_t>(bloque));
    ancho = ancho & 65535ull;
    li(c, a0, g.read32(obj));
    alto = alto & 65535ull;
    c.r[a1].d[0] = ancho;
    g.cycles(7);
    c.r[a2].d[0] = alto;
    co_await g.invoke(0x0014D600u, 0x0032FBA0u);
    g.cycles(2);
    li(c, a0, 64u);
    co_await g.invoke(0x00100590u, 0x0032FBA8u);
    g.cycles(2);
    lectura = c.r[v0].d[0];
    if (c.r[v0].d[0] != 0ull) {
        g.cycles(2);
        c.r[a0].d[0] = lectura;
        co_await g.invoke(0x0014D5C0u, 0x0032FBB8u);
    }
    g.write32(obj + 4u, static_cast<std::uint32_t>(lectura));
    c.r[a1].d[0] = 0ull;
    li(c, a0, g.read32(obj + 4u));
    li(c, a3, 0u - 1u);
    li(c, a2, g.read32(obj));
    g.cycles(7);
    c.r[t0].d[0] = 0ull;
    co_await g.invoke(0x0014CFD0u, 0x0032FBD4u);
    li(c, a0, g.read32(obj + 4u));
    c.r[a1].d[0] = ancho;
    c.r[a2].d[0] = alto;
    c.r[a3].d[0] = 0ull;
    g.cycles(6);
    c.r[t0].d[0] = 0ull;
    co_await g.invoke(0x0014CFF0u, 0x0032FBECu);
    li(c, v0, g.read32(obj + 4u));
    li(c, a1, 1u);
    c.r[a2].d[0] = c.r[a1].d[0];
    lectura = word(g.read32(c.r[v0].w[0] + 16u));
    g.cycles(6);
    li(c, a0, static_cast<std::uint32_t>(lectura) + 32u);
    co_await g.invoke(0x003281C0u, 0x0032FC04u);
    li(c, a0, static_cast<std::uint32_t>(lectura) + 32u);
    c.r[a1].d[0] = 0ull;
    c.r[a2].d[0] = 0ull;
    c.r[a3].d[0] = 0ull;
    g.cycles(6);
    c.r[t0].d[0] = 0ull;
    co_await g.invoke(0x00328160u, 0x0032FC1Cu);
    g.cycles(2);
    li(c, a0, 1344u);
    co_await g.invoke(0x00100590u, 0x0032FC24u);
    g.cycles(2);
    lectura = c.r[v0].d[0];
    if (c.r[v0].d[0] != 0ull) {
        li(c, a1, g.read32(c.r[gp].w[0] - 28672u));
        c.r[a2].d[0] = arg3;
        g.cycles(4);
        c.r[a0].d[0] = lectura;
        co_await g.invoke(0x002753E0u, 0x0032FC3Cu);
    }
    g.write32(obj + 8u, static_cast<std::uint32_t>(lectura));
    g.write32(c.r[sp].w[0] + 104u, static_cast<std::uint32_t>(ancho));
    g.write32(c.r[sp].w[0] + 108u, static_cast<std::uint32_t>(alto));
    g.write32(c.r[sp].w[0] + 96u, 0u);
    g.write32(c.r[sp].w[0] + 100u, 0u);
    li(c, a0, g.read32(obj + 8u));
    li(c, a2, g.read32(obj));
    temp9 = g.read32(c.r[a0].w[0] + 176u);
    temp9 = g.read32(temp9 + 56u);
    g.cycles(11);
    li(c, a1, c.r[sp].w[0] + 96u);
    co_await g.invoke(temp9, 0x0032FC68u);
    li(c, v0, g.read32(obj + 8u));
    li(c, v1, 1u);
    li(c, v0, g.read32(c.r[v0].w[0] + 236u));
    g.write8(c.r[v0].w[0] + 324u, static_cast<std::uint8_t>(c.r[v1].w[0]));
    li(c, a0, g.read32(obj + 8u));
    g.cycles(7);
    c.r[a1].d[0] = 0ull;
    co_await g.invoke(0x0015E850u, 0x0032FC84u);
    g.cycles(2);
    li(c, a0, 496u);
    co_await g.invoke(0x00100590u, 0x0032FC8Cu);
    g.cycles(2);
    bloque = c.r[v0].d[0];
    if (c.r[v0].d[0] != 0ull) {
        li(c, a1, 1u);
        c.r[a0].d[0] = bloque;
        c.r[a2].d[0] = c.r[a1].d[0];
        g.cycles(5);
        c.r[a3].d[0] = c.r[a1].d[0];
        co_await g.invoke(0x0031A290u, 0x0032FCC8u);
        q240 = word(static_cast<std::uint32_t>(bloque) + 240u);
        li(c, a1, 16u);
        li(c, a0, static_cast<std::uint32_t>(q240) + 4u);
        c.r[a2].d[0] = 0ull;
        g.cycles(6);
        g.write32(static_cast<std::uint32_t>(bloque) + 240u, c.r[a0].w[0]);
        co_await g.invoke(0x00321E50u, 0x0032FCE0u);
        g.cycles(2);
        li(c, a0, static_cast<std::uint32_t>(q240) + 32u);
        co_await g.invoke(0x0031C550u, 0x0032FCE8u);
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x004C0000u);
        g.write32(static_cast<std::uint32_t>(q240) + 240u, static_cast<std::uint32_t>(q240));
        li(c, v0, c.r[v0].w[0] - 27056u);
        c.r[a0].d[0] = bloque;
        g.write32(static_cast<std::uint32_t>(bloque) + 144u, c.r[v0].w[0]);
        g.cycles(7);
        li(c, a1, static_cast<std::uint32_t>(bloque) + 272u);
        co_await g.invoke(0x0031A180u, 0x0032FD04u);
        g.cycles(2);
        g.write32(obj + 12u, static_cast<std::uint32_t>(bloque));
        co_await g.loop(0x0032FC98u);
    } else {
        g.write32(obj + 12u, static_cast<std::uint32_t>(bloque));
        g.cycles(1);
    }
    li(c, v0, g.read32(obj + 8u));
    li(c, a0, g.read32(c.r[v0].w[0] + 560u));
    li(c, a2, g.read32(c.r[a0].w[0] + 16u));
    g.cycles(5);
    li(c, a1, g.read32(obj + 12u));
    co_await g.invoke(0x00321C40u, 0x0032FCACu);
    g.cycles(2);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_0032C940: a0 = objeto, a1 = arg1. Si (mitad en objeto+28) - 2 es mayor que 0, hace un do-while mientras indice <
// (mitad en objeto+28) - 2 (indice empieza en 0 y en cada vuelta suma (palabra en objeto+80) - 2). En cada vuelta
// escribe un doble en objeto+48 y llama a FUN_00325650, FUN_00319760, FUN_003255F0, FUN_00319730, FUN_003255F0,
// FUN_00319700, FUN_003255F0, FUN_003196B0, FUN_003255F0 y FUN_003168B0 (con a1 = arg1). Retorna el v0 de la ultima
// llamada o el v0 entrante.
Task FUN_0032C940(Guest &g) {
    Cpu &c = *g.c;
    std::uint64_t asm_tmp = c.r[at].d[0];
    std::uint32_t cantidad = c.r[s0].w[0];
    std::uint64_t indice = c.r[s1].d[0];
    std::uint64_t arg1 = c.r[s2].d[0];
    std::uint64_t objeto = c.r[s3].d[0];
    std::uint64_t producto = c.r[s4].d[0];
    objeto = c.r[a0].d[0];
    arg1 = c.r[a1].d[0];
    c.r[a1].d[0] = g.read16((c.r[a0].w[0] + 28u));
    li(c, v1, c.r[a1].w[0] - 2u);
    asm_tmp = 0ll < c.r[v1].sd[0] ? 1ull : 0ull;
    g.cycles(14);
    { const bool sin_vueltas = asm_tmp == 0ull; indice = 0ull;
        if (!sin_vueltas) {
            { bool again;
            do {
                li(c, a0, g.read32((static_cast<std::uint32_t>(objeto) + 80u)));
                li(c, v0, static_cast<std::uint32_t>(indice) + c.r[a0].w[0]);
                asm_tmp = c.r[v0].sd[0] < c.r[a1].sd[0] ? 1ull : 0ull;
                g.cycles(5);
                if (asm_tmp != 0ull) {
                    g.cycles(2);
                    li(c, v0, c.r[a0].w[0] << 2);
                } else {
                    li(c, a0, c.r[a1].w[0] - static_cast<std::uint32_t>(indice));
                    li(c, v0, c.r[a0].w[0] << 2);
                    g.cycles(2);
                }
                c.r[v1].d[0] = c.r[a0].d[0] << 32;
                li(c, v0, c.r[v0].w[0] - 1u);
                c.r[v1].d[0] = static_cast<std::uint64_t>(c.r[v1].sd[0] >> 32);
                li(c, v0, c.r[v0].w[0] >> 4);
                c.r[t0].d[0] = ld64((static_cast<std::uint32_t>(objeto) + 48u));
                li(c, v0, c.r[v0].w[0] + 1u);
                c.r[t1].d[0] = c.r[v1].d[0] & 32767ull;
                li(c, v0, c.r[v0].w[0] << 4);
                li(c, v1, 0u - 32768u);
                cantidad = c.r[v0].w[0] >> 2;
                c.r[a0].d[0] = arg1;
                c.r[v0].sd[0] = static_cast<std::int32_t>(0x01000000u);
                li(c, a1, static_cast<std::uint32_t>(objeto) + 48u);
                c.r[a3].d[0] = c.r[v0].d[0] | 257ull;
                li(c, a2, 16u);
                c.r[v0].sd[0] = static_cast<std::int32_t>(0x6C010000u);
                c.r[v1].d[0] = c.r[t0].d[0] & c.r[v1].d[0];
                c.r[t0].d[0] = c.r[v0].d[0] | 32768ull;
                c.r[v0].d[0] = c.r[v1].d[0] | c.r[t1].d[0];
                g.cycles(21);
                { st64((static_cast<std::uint32_t>(objeto) + 48u), c.r[v0].d[0]); co_await g.invoke(0x00325650u, 0x0032C9F0u); }
                c.r[v0].d[0] = g.read8((static_cast<std::uint32_t>(objeto) + 40u));
                mmi::mult(c, 0, cantidad, c.r[v0].w[0]);
                producto = c.lo.d[0];
                c.r[a0].d[0] = objeto;
                g.cycles(5);
                { c.r[a1].d[0] = indice; co_await g.invoke(0x00319760u, 0x0032CA04u); }
                c.r[a1].d[0] = c.r[v0].d[0];
                li(c, v1, static_cast<std::uint32_t>(producto) << 16);
                c.r[v0].sd[0] = static_cast<std::int32_t>(0x6C000000u);
                li(c, a2, static_cast<std::uint32_t>(producto) << 4);
                c.r[v0].d[0] = c.r[v0].d[0] | 32769ull;
                c.r[a0].d[0] = arg1;
                c.r[t0].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
                c.r[v0].sd[0] = static_cast<std::int32_t>(0x01000000u);
                g.cycles(10);
                { c.r[a3].d[0] = c.r[v0].d[0] | 517ull; co_await g.invoke(0x003255F0u, 0x0032CA2Cu); }
                c.r[v0].d[0] = g.read8((static_cast<std::uint32_t>(objeto) + 41u));
                mmi::mult(c, 0, cantidad, c.r[v0].w[0]);
                producto = c.lo.d[0];
                c.r[a0].d[0] = objeto;
                g.cycles(5);
                { c.r[a1].d[0] = indice; co_await g.invoke(0x00319730u, 0x0032CA40u); }
                c.r[a1].d[0] = c.r[v0].d[0];
                li(c, v1, static_cast<std::uint32_t>(producto) << 16);
                c.r[v0].sd[0] = static_cast<std::int32_t>(0x6D000000u);
                li(c, a2, static_cast<std::uint32_t>(producto) << 3);
                c.r[v0].d[0] = c.r[v0].d[0] | 32771ull;
                c.r[a0].d[0] = arg1;
                c.r[t0].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
                c.r[v0].sd[0] = static_cast<std::int32_t>(0x01000000u);
                g.cycles(10);
                { c.r[a3].d[0] = c.r[v0].d[0] | 517ull; co_await g.invoke(0x003255F0u, 0x0032CA68u); }
                c.r[v0].d[0] = g.read8((static_cast<std::uint32_t>(objeto) + 42u));
                mmi::mult(c, 0, cantidad, c.r[v0].w[0]);
                producto = c.lo.d[0];
                c.r[a0].d[0] = objeto;
                g.cycles(5);
                { c.r[a1].d[0] = indice; co_await g.invoke(0x00319700u, 0x0032CA7Cu); }
                c.r[a1].d[0] = c.r[v0].d[0];
                li(c, v1, static_cast<std::uint32_t>(producto) << 16);
                c.r[v0].sd[0] = static_cast<std::int32_t>(0x64000000u);
                li(c, a2, static_cast<std::uint32_t>(producto) << 3);
                c.r[v0].d[0] = c.r[v0].d[0] | 32773ull;
                c.r[a0].d[0] = arg1;
                c.r[t0].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
                c.r[v0].sd[0] = static_cast<std::int32_t>(0x01000000u);
                g.cycles(10);
                { c.r[a3].d[0] = c.r[v0].d[0] | 261ull; co_await g.invoke(0x003255F0u, 0x0032CAA4u); }
                c.r[a0].d[0] = objeto;
                g.cycles(3);
                { c.r[a1].d[0] = indice; co_await g.invoke(0x003196B0u, 0x0032CAB0u); }
                li(c, t1, g.read32((static_cast<std::uint32_t>(objeto) + 212u)));
                c.r[a1].d[0] = c.r[v0].d[0];
                c.r[v0].sd[0] = static_cast<std::int32_t>(0x01000000u);
                li(c, t0, cantidad << 16);
                c.r[a3].d[0] = c.r[v0].d[0] | 257ull;
                c.r[v1].sd[0] = static_cast<std::int32_t>(0x6D000000u);
                li(c, a2, cantidad << 3);
                c.r[a0].d[0] = arg1;
                c.r[v0].d[0] = c.r[t1].d[0] | 49152ull;
                c.r[v0].d[0] = c.r[v0].d[0] | c.r[t0].d[0];
                g.cycles(12);
                { c.r[t0].d[0] = c.r[v0].d[0] | c.r[v1].d[0]; co_await g.invoke(0x003255F0u, 0x0032CAE0u); }
                c.r[a0].d[0] = objeto;
                g.cycles(3);
                { c.r[a1].d[0] = arg1; co_await g.invoke(0x003168B0u, 0x0032CAECu); }
                li(c, v1, g.read32((static_cast<std::uint32_t>(objeto) + 80u)));
                c.r[a1].d[0] = g.read16((static_cast<std::uint32_t>(objeto) + 28u));
                li(c, v1, c.r[v1].w[0] - 2u);
                indice = word(static_cast<std::uint32_t>(indice) + c.r[v1].w[0]);
                li(c, v1, c.r[a1].w[0] - 2u);
                c.r[v1].d[0] = static_cast<std::int64_t>(indice) < c.r[v1].sd[0] ? 1ull : 0ull;
                g.cycles(8);
                again = c.r[v1].d[0] != 0ull;
                if (again) { co_await g.loop(0x0032C978u); }
            } while (again); }
        }
    }
    g.cycles(8);
    { co_return c.r[v0].d[0]; }
}

// FUN_00325E30: lee dos medidas de 16 bits con signo de objeto+0 y objeto+2 (helper FUN_00325E30_medidas).
static void FUN_00325E30_medidas(Guest &g, Cpu &c, std::uint64_t objeto) {
    c.r[v1].sd[0] = static_cast<std::int16_t>(g.read16((static_cast<std::uint32_t>(objeto))));
    c.r[v0].sd[0] = static_cast<std::int16_t>(g.read16((static_cast<std::uint32_t>(objeto) + 2u)));
}

// FUN_00325E30: a0 = objeto, a1 = arg1, a2 = origen, a3, t0 = bandera. Si a3 no es 0: compara la palabra en objeto+12
// con la lista 36, 44, 20, 27, 19, 10, 2, 49, 48, 1 (y luego con 0) para calcular bytes a partir del producto de las
// dos medidas: 36, 44 y 20 dan el producto dividido entre 2 (con aritmetica, +1 si es negativo), 27 y 19 dan el
// producto, 10 y 2 dan el producto por 2, 49, 48, 1 y 0 dan el producto por 4 y cualquier otro valor da 0. Con ese
// tamano llama operator_new_00100590(20); si v0 no es 0 llama FUN_00321FE0(v0, bytes, 128). Guarda v0 en objeto+248,
// copia bytes desde origen con libc_memcpy_00124C08 hacia la palabra en v0+4 y origen pasa a ser la palabra en
// (palabra en objeto+248)+4. Luego llama FUN_003274C0 con datos de objeto y, si arg1 es 0, pone el bit 2 en la palabra
// en objeto+252, y si no llama por tabla (palabra en ((palabra en objeto+120)+16)). Al final pone el bit 4 en la
// palabra en objeto+252 si bandera no es 0 o lo apaga si es 0. Retorna 0.
Task FUN_00325E30(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t temp9 = c.r[t9].w[0];
    std::uint64_t bandera = c.r[s0].d[0];
    std::uint64_t origen = c.r[s1].d[0];
    std::uint64_t arg1 = c.r[s2].d[0];
    std::uint64_t objeto = c.r[s3].d[0];
    std::uint64_t bytes = c.r[s4].d[0];
    objeto = c.r[a0].d[0];
    arg1 = c.r[a1].d[0];
    origen = c.r[a2].d[0];
    g.cycles(12);
    bandera = c.r[t0].d[0];
    if (c.r[a3].d[0] != 0ull) {
        li(c, v1, g.read32((static_cast<std::uint32_t>(objeto) + 12u)));
        static const std::uint32_t kCodigos[10] = {36u, 44u, 20u, 27u, 19u, 10u, 2u, 49u, 48u, 1u};
        int indice = 0;
        for (; indice < 10; ++indice) {
            li(c, v0, kCodigos[indice]);
            g.cycles(indice == 0 ? 4 : 3);
            if (c.r[v1].d[0] == c.r[v0].d[0]) break;
        }
        bool sin_medidas = false;
        if (indice == 10) {
            g.cycles(2);
            if (c.r[v1].d[0] != 0ull) {
                g.cycles(2);
                sin_medidas = true;
            } else {
                indice = 9;
            }
        }
        std::uint32_t ciclos_cola = 1;
        if (sin_medidas) {
            bytes = 0ull;
        } else if (indice >= 7) {
            FUN_00325E30_medidas(g, c, objeto);
            mmi::mult(c, 0, c.r[v1].w[0], c.r[v0].w[0]);
            c.r[v0].d[0] = c.lo.d[0];
            g.cycles(5);
            bytes = word(c.r[v0].w[0] << 2);
        } else if (indice >= 5) {
            FUN_00325E30_medidas(g, c, objeto);
            mmi::mult(c, 0, c.r[v1].w[0], c.r[v0].w[0]);
            c.r[v0].d[0] = c.lo.d[0];
            g.cycles(5);
            bytes = word(c.r[v0].w[0] << 1);
        } else if (indice >= 3) {
            FUN_00325E30_medidas(g, c, objeto);
            g.cycles(4);
            mmi::mult(c, 0, c.r[v1].w[0], c.r[v0].w[0]);
            bytes = c.lo.d[0];
        } else {
            FUN_00325E30_medidas(g, c, objeto);
            mmi::mult(c, 0, c.r[v1].w[0], c.r[v0].w[0]);
            c.r[v0].d[0] = c.lo.d[0];
            g.cycles(5);
            const bool no_negativo = c.r[v0].sd[0] >= 0;
            bytes = word(static_cast<std::uint32_t>(static_cast<std::int32_t>(c.r[v0].w[0]) >> 1));
            if (!no_negativo) {
                li(c, v0, c.r[v0].w[0] + 1u);
                bytes = word(static_cast<std::uint32_t>(static_cast<std::int32_t>(c.r[v0].w[0]) >> 1));
                ciclos_cola = 4;
            }
        }
        li(c, a0, 20u);
        g.cycles(ciclos_cola);
        g.cycles(2);
        { co_await g.invoke(0x00100590u, 0x00325F58u); }
        g.cycles(2);
        if (c.r[v0].d[0] != 0ull) {
            c.r[a0].d[0] = c.r[v0].d[0];
            c.r[a1].d[0] = bytes;
            g.cycles(4);
            { li(c, a2, 128u); co_await g.invoke(0x00321FE0u, 0x00325F70u); }
        }
        g.write32((static_cast<std::uint32_t>(objeto) + 248u), c.r[v0].w[0]);
        c.r[a1].d[0] = origen;
        li(c, a0, g.read32((c.r[v0].w[0] + 4u)));
        g.cycles(5);
        { c.r[a2].d[0] = bytes; co_await g.invoke(0x00124C08u, 0x00325F84u); }
        li(c, v0, g.read32((static_cast<std::uint32_t>(objeto) + 248u)));
        origen = word(g.read32((c.r[v0].w[0] + 4u)));
        g.cycles(2);
    }
    c.r[a2].sd[0] = static_cast<std::int16_t>(g.read16((static_cast<std::uint32_t>(objeto) + 8u)));
    c.r[a1].d[0] = origen;
    c.r[v1].sd[0] = static_cast<std::int16_t>(g.read16((static_cast<std::uint32_t>(objeto) + 6u)));
    li(c, a0, static_cast<std::uint32_t>(objeto) + 112u);
    li(c, v0, g.read32((static_cast<std::uint32_t>(objeto) + 240u)));
    li(c, t1, c.r[sp].w[0] + 96u);
    g.write32((c.r[sp].w[0] + 96u), 0u);
    g.write32((c.r[sp].w[0] + 100u), 0u);
    c.r[a3].sd[0] = static_cast<std::int16_t>(g.read16((static_cast<std::uint32_t>(objeto) + 10u)));
    g.write32((c.r[sp].w[0] + 108u), c.r[a2].w[0]);
    g.write32((c.r[sp].w[0] + 104u), c.r[v1].w[0]);
    li(c, v0, g.read32((c.r[v0].w[0])));
    li(c, t0, g.read32((static_cast<std::uint32_t>(objeto) + 16u)));
    li(c, v0, g.read32((c.r[v0].w[0] + 12u)));
    g.cycles(16);
    { li(c, a2, static_cast<std::uint32_t>(static_cast<std::int32_t>(c.r[v0].w[0]) >> 6)); co_await g.invoke(0x003274C0u, 0x00325FCCu); }
    g.cycles(2);
    if (arg1 == 0ull) {
        li(c, v0, g.read32((static_cast<std::uint32_t>(objeto) + 252u)));
        c.r[v0].d[0] = c.r[v0].d[0] | 2ull;
        g.cycles(4);
        g.write32((static_cast<std::uint32_t>(objeto) + 252u), c.r[v0].w[0]);
        co_await g.loop(0x00325FE8u);
    } else {
        temp9 = g.read32((static_cast<std::uint32_t>(objeto) + 120u));
        c.r[a1].d[0] = arg1;
        temp9 = g.read32((temp9 + 16u));
        g.cycles(5);
        { const std::uint32_t t = temp9; li(c, a0, static_cast<std::uint32_t>(objeto) + 112u); co_await g.invoke(t, 0x00325FE8u); }
    }
    g.cycles(2);
    if (bandera != 0ull) {
        li(c, v0, g.read32((static_cast<std::uint32_t>(objeto) + 252u)));
        c.r[v0].d[0] = c.r[v0].d[0] | 4ull;
        g.cycles(4);
        g.write32((static_cast<std::uint32_t>(objeto) + 252u), c.r[v0].w[0]);
    } else {
        li(c, v1, g.read32((static_cast<std::uint32_t>(objeto) + 252u)));
        li(c, v0, 0u - 5u);
        c.r[v0].d[0] = c.r[v1].d[0] & c.r[v0].d[0];
        g.write32((static_cast<std::uint32_t>(objeto) + 252u), c.r[v0].w[0]);
        g.cycles(4);
    }
    g.cycles(2);
    c.r[v0].d[0] = 0ull;
    g.cycles(8);
    { co_return c.r[v0].d[0]; }
}

// FUN_001400C0: a0 = objeto, a1 = cadena de bytes (queda en cadena). Llama por tabla a la palabra en ((palabra en
// objeto+8)+116) (a0 = objeto, a1 sin cambiar), escribe 0 en objeto+416, +420 y +492 y, si el primer byte de la
// cadena (con signo) no es 0, recorre la cadena en un do-while (sigue mientras el byte con signo siguiente no sea
// 0). Por cada byte a0: busca en la tabla de entradas de 6 bytes que empieza en 0x00410000-18096 (la busqueda
// termina cuando el byte leido vale -1) la primera entrada con byte igual a a0 y toma el halfword en entrada+2
// (si no hay ninguna, toma 65535); indice = ese valor & 65535. Llama a FUN_001442E0 (a0 = objeto, a1 = indice);
// fp20 = f0 de esa llamada. Si el byte en objeto+488 no es 0, fp23 = (float en (gp-32692))/2.0 - f0/2.0; si es 0,
// fp23 = 0. Llama a FUN_00144420 (a0 = objeto, f12 = fp23) y escribe en objeto+416 la suma (float en objeto+416
// antes de la llamada) + su resultado; llama a FUN_00144570 (a0 = objeto, a1 = indice, a2 = 0), lee objeto+416 en
// fp22, llama a FUN_00144420 con f12 = fp20 y otra vez con f12 = fp23, y escribe en objeto+416 la suma fp21 +
// (fp22 + resultado de la segunda llamada), con fp21 = resultado de la primera de esas dos. Si el byte en
// objeto+488 no es 0, fp20 = float en (gp-32692). Convierte la palabra en objeto+492 a float (con la rama para
// negativos), calcula ese valor + 2.0*fp20 y lo convierte a entero (con la rama de 0x4F000000 para valores
// grandes), y lo escribe en objeto+492. Avanza la cadena en 1. Retorna v0 tal como queda: el de la ultima llamada
// de la ultima vuelta, o el de la llamada por tabla si la cadena esta vacia.
Task FUN_001400C0(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t temp9 = c.r[t9].w[0];
    std::uint32_t fp1 = c.f[1];
    std::uint32_t fp2 = c.f[2];
    std::uint32_t fp3 = c.f[3];
    std::uint64_t cadena = c.r[s0].d[0];
    std::uint64_t objeto = c.r[a0].d[0];
    const std::uint32_t obj = static_cast<std::uint32_t>(objeto);
    std::uint64_t indice = c.r[s2].d[0];
    std::uint32_t fp20 = c.f[20];
    std::uint32_t fp21 = c.f[21];
    std::uint32_t fp22 = c.f[22];
    std::uint32_t fp23 = c.f[23];
    temp9 = g.read32(c.r[a0].w[0] + 8u);
    temp9 = g.read32(temp9 + 116u);
    g.cycles(14);
    cadena = c.r[a1].d[0];
    co_await g.invoke(temp9, 0x001400F8u);
    g.write32(obj + 416u, 0u);
    g.write32(obj + 420u, 0u);
    g.write32(obj + 492u, 0u);
    c.r[a0].sd[0] = static_cast<std::int8_t>(g.read8(static_cast<std::uint32_t>(cadena)));
    g.cycles(6);
    if (c.r[a0].d[0] != 0ull) {
        bool seguir_cadena;
        do {
            c.r[v0].sd[0] = static_cast<std::int32_t>(0x00410000u);
            li(c, v1, 0u - 1u);
            c.r[v0].sd[0] = static_cast<std::int8_t>(g.read8(c.r[v0].w[0] - 18096u));
            g.cycles(5);
            bool encontrado = false;
            c.r[a2].d[0] = 0ull;
            if (c.r[v0].d[0] != c.r[v1].d[0]) {
                c.r[a1].sd[0] = static_cast<std::int32_t>(0x00410000u);
                li(c, a1, c.r[a1].w[0] - 18096u);
                g.cycles(2);
                bool seguir_tabla;
                do {
                    c.r[v0].sd[0] = static_cast<std::int8_t>(g.read8(c.r[a1].w[0]));
                    g.cycles(3);
                    if (c.r[a0].d[0] == c.r[v0].d[0]) {
                        li(c, v1, c.r[a2].w[0] << 1);
                        c.r[v0].sd[0] = static_cast<std::int32_t>(0x00410000u);
                        li(c, v1, c.r[v1].w[0] + c.r[a2].w[0]);
                        li(c, v0, c.r[v0].w[0] - 18096u);
                        li(c, v1, c.r[v1].w[0] << 1);
                        li(c, v0, c.r[v0].w[0] + c.r[v1].w[0]);
                        g.cycles(8);
                        c.r[v0].d[0] = g.read16(c.r[v0].w[0] + 2u);
                        encontrado = true;
                        break;
                    }
                    li(c, a1, c.r[a1].w[0] + 6u);
                    c.r[v0].sd[0] = static_cast<std::int8_t>(g.read8(c.r[a1].w[0]));
                    g.cycles(4);
                    seguir_tabla = c.r[v0].d[0] != c.r[v1].d[0];
                    li(c, a2, c.r[a2].w[0] + 1u);
                    if (seguir_tabla) { co_await g.loop(0x0014012Cu); }
                } while (seguir_tabla);
            }
            if (!encontrado) {
                c.r[v0].d[0] = 0ull | 65535ull;
                c.r[v0].d[0] = c.r[v0].d[0] & 65535ull;
                g.cycles(2);
            }
            indice = c.r[v0].d[0] & 65535ull;
            c.r[a0].d[0] = objeto;
            g.cycles(4);
            c.r[a1].d[0] = indice;
            co_await g.invoke(0x001442E0u, 0x00140180u);
            c.r[v0].d[0] = g.read8(obj + 488u);
            g.cycles(3);
            fp20 = c.f[0];
            if (c.r[v0].d[0] != 0ull) {
                fp1 = g.read32(c.r[gp].w[0] - 32692u);
                c.r[v0].sd[0] = static_cast<std::int32_t>(0x40000000u);
                fp2 = c.r[v0].w[0];
                c.f[0] = fp::ee::div(c.fcr31, c.f[0], fp2);
                fp1 = fp::ee::div(c.fcr31, fp1, fp2);
                g.cycles(11);
                fp23 = fp::ee::sub(c.fcr31, fp1, c.f[0]);
            } else {
                fp23 = 0u;
                g.cycles(1);
            }
            fp21 = g.read32(obj + 416u);
            c.r[a0].d[0] = objeto;
            g.cycles(4);
            c.f[12] = fp23;
            co_await g.invoke(0x00144420u, 0x001401CCu);
            c.f[0] = fp::ee::add(c.fcr31, fp21, c.f[0]);
            c.r[a1].d[0] = indice;
            c.r[a0].d[0] = objeto;
            c.r[a2].d[0] = 0ull;
            g.cycles(6);
            g.write32(obj + 416u, c.f[0]);
            co_await g.invoke(0x00144570u, 0x001401E4u);
            fp22 = g.read32(obj + 416u);
            c.r[a0].d[0] = objeto;
            g.cycles(4);
            c.f[12] = fp20;
            co_await g.invoke(0x00144420u, 0x001401F4u);
            c.f[12] = fp23;
            c.r[a0].d[0] = objeto;
            g.cycles(4);
            fp21 = c.f[0];
            co_await g.invoke(0x00144420u, 0x00140204u);
            c.f[0] = fp::ee::add(c.fcr31, fp22, c.f[0]);
            c.f[0] = fp::ee::add(c.fcr31, fp21, c.f[0]);
            g.write32(obj + 416u, c.f[0]);
            c.r[v1].d[0] = g.read8(obj + 488u);
            g.cycles(6);
            if (c.r[v1].d[0] != 0ull) {
                fp20 = g.read32(c.r[gp].w[0] - 32692u);
                g.cycles(1);
            }
            li(c, v1, g.read32(obj + 492u));
            c.r[a0].sd[0] = static_cast<std::int32_t>(0x40000000u);
            fp3 = c.r[a0].w[0];
            g.cycles(5);
            if (c.r[v1].sd[0] >= 0) {
                c.f[0] = c.r[v1].w[0];
                g.cycles(3);
                fp2 = fp::cvt_s_w(c.f[0]);
            } else {
                li(c, a0, c.r[v1].w[0] >> 1);
                c.r[v1].d[0] = c.r[v1].d[0] & 1ull;
                c.r[a0].d[0] = c.r[a0].d[0] | c.r[v1].d[0];
                c.f[0] = c.r[a0].w[0];
                fp2 = fp::cvt_s_w(c.f[0]);
                fp2 = fp::ee::add(c.fcr31, fp2, fp2);
                g.cycles(7);
            }
            fp1 = 0u;
            c.r[v1].sd[0] = static_cast<std::int32_t>(0x4F000000u);
            c.f[0] = c.r[v1].w[0];
            c.facc = fp::ee::add(c.fcr31, fp1, fp2);
            fp1 = fp::ee::madd(c.fcr31, c.facc, fp3, fp20);
            fpu_compare(c, fp::key(c.f[0]) <= fp::key(fp1));
            g.cycles(9);
            if ((c.fcr31 & kFpuCondition) == 0) {
                c.f[0] = fp::cvt_w_s(fp1);
                li(c, a0, c.f[0]);
                g.cycles(4);
                g.write32(obj + 492u, c.r[a0].w[0]);
            } else {
                c.f[0] = fp::ee::sub(c.fcr31, fp1, c.f[0]);
                c.r[v1].sd[0] = static_cast<std::int32_t>(0x80000000u);
                c.f[0] = fp::cvt_w_s(c.f[0]);
                li(c, a0, c.f[0]);
                c.r[a0].d[0] = c.r[a0].d[0] | c.r[v1].d[0];
                g.write32(obj + 492u, c.r[a0].w[0]);
                g.cycles(7);
            }
            cadena = word(static_cast<std::uint32_t>(cadena) + 1u);
            c.r[a0].sd[0] = static_cast<std::int8_t>(g.read8(static_cast<std::uint32_t>(cadena)));
            g.cycles(4);
            seguir_cadena = c.r[a0].d[0] != 0ull;
            if (seguir_cadena) { co_await g.loop(0x00140110u); }
        } while (seguir_cadena);
    }
    g.cycles(10);
    co_return c.r[v0].d[0];
}

// FUN_0031CD50: a0 = objeto, a1 = arg1. Con n = halfword sin signo en objeto+48, si n > 0 recorre n pasos (do-while):
// en cada paso lee dos palabras en arg1+288 y arg1+292, las convierte con cvt_s_w y calcula con la escala 2^31
// (0x4F000000 como float) y la palabra en (palabra en objeto+44)+desplazamiento+0, +4 y +8 dos componentes
// empaquetados que guarda en 8 bytes en destino+8 (destino empieza en (palabra en objeto+36)+48, avanza 16 por paso,
// desplazamiento avanza 32 por paso). Llama vec4_scale_00323B10 con a0 = sp+160 y a1 = (palabra en
// objeto+44)+desplazamiento+16 y luego FUN_00323E90 con a0 = sp+160, empaqueta cuatro valores de sp+160, sp+164,
// sp+168 y sp+172 en 8 bytes en destino y escribe 1.0 (0x3F800000) en destino+4. Al final llama FUN_00325650 con a0 =
// arg1, a1 = palabra en objeto+36, a2 = palabra en objeto+40 y a3 = 0x13000000, t0 = ((palabra en objeto+40) >> 4,
// aritmetico) | 0x50000000. Retorna el v0 de esa llamada.
Task FUN_0031CD50(Guest &g) {
    Cpu &c = *g.c;
    std::uint64_t asm_tmp = c.r[at].d[0];
    std::uint32_t fp1 = c.f[1];
    std::uint32_t fp2 = c.f[2];
    std::uint32_t fp3 = c.f[3];
    std::uint32_t fp4 = c.f[4];
    std::uint32_t fp5 = c.f[5];
    std::uint32_t dir_a = c.r[s0].w[0];
    std::uint32_t destino = c.r[s1].w[0];
    std::uint64_t desplazamiento = c.r[s2].d[0];
    std::uint64_t contador = c.r[s3].d[0];
    std::uint64_t arg1 = c.r[s4].d[0];
    std::uint64_t objeto = c.r[s5].d[0];
    std::uint32_t dir_b = c.r[s6].w[0];
    std::uint32_t dir_c = c.r[s7].w[0];
    std::uint32_t fp20 = c.f[20];
    objeto = c.r[a0].d[0];
    arg1 = c.r[a1].d[0];
    li(c, a1, 1u);
    contador = 0ull;
    li(c, v1, g.read32((c.r[a0].w[0] + 4u)));
    c.r[v0].d[0] = g.read16((c.r[a0].w[0] + 48u));
    li(c, a2, g.read32((c.r[a0].w[0] + 36u)));
    li(c, v1, c.r[a1].w[0] << (c.r[v1].w[0] & 31u));
    c.f[0] = c.r[v1].w[0];
    asm_tmp = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
    destino = c.r[a2].w[0] + 48u;
    g.cycles(24);
    fp20 = fp::cvt_s_w(c.f[0]);
    if (asm_tmp != 0ull) {
        desplazamiento = 0ull;
        dir_a = c.r[sp].w[0] + 164u;
        dir_b = c.r[sp].w[0] + 168u;
        dir_c = c.r[sp].w[0] + 172u;
        g.cycles(4);
        bool again;
        do {
            fp2 = g.read32((static_cast<std::uint32_t>(arg1) + 292u));
            c.r[v0].sd[0] = static_cast<std::int32_t>(0x4F000000u);
            li(c, v1, g.read32((static_cast<std::uint32_t>(objeto) + 44u)));
            c.f[0] = c.r[v0].w[0];
            fp1 = g.read32((static_cast<std::uint32_t>(arg1) + 288u));
            fp4 = 0u;
            fp2 = fp::cvt_s_w(fp2);
            li(c, v0, c.r[v1].w[0] + static_cast<std::uint32_t>(desplazamiento));
            c.facc = fp::ee::add(c.fcr31, fp4, fp2);
            fp5 = g.read32((c.r[v0].w[0] + 4u));
            fp2 = fp::cvt_s_w(fp1);
            fp5 = fp::ee::madd(c.fcr31, c.facc, fp20, fp5);
            c.facc = fp::ee::add(c.fcr31, fp4, fp2);
            fp1 = g.read32((c.r[v0].w[0] + 8u));
            fp3 = g.read32((c.r[v0].w[0]));
            fp2 = fp::cvt_w_s(fp5);
            li(c, v0, fp2);
            fpu_compare(c, fp::key(c.f[0]) <= fp::key(fp1));
            c.r[v0].d[0] = c.r[v0].d[0] << 32;
            fp2 = fp::ee::madd(c.fcr31, c.facc, fp20, fp3);
            c.r[v0].d[0] = static_cast<std::uint64_t>(c.r[v0].sd[0] >> 32);
            fp2 = fp::cvt_w_s(fp2);
            c.r[v1].d[0] = c.r[v0].d[0] << 16;
            li(c, v0, fp2);
            c.r[v0].d[0] = c.r[v0].d[0] << 32;
            c.r[v0].d[0] = static_cast<std::uint64_t>(c.r[v0].sd[0] >> 32);
            g.cycles(29);
            const bool condicion = (c.fcr31 & kFpuCondition) != 0;
            c.r[a1].d[0] = c.r[v0].d[0] | c.r[v1].d[0];
            if (!condicion) {
                c.f[0] = fp::cvt_w_s(fp1);
                li(c, v1, c.f[0]);
                g.cycles(4);
                c.r[v1].d[0] = c.r[v1].d[0] << 32;
            } else {
                c.f[0] = fp::ee::sub(c.fcr31, fp1, c.f[0]);
                c.r[v0].sd[0] = static_cast<std::int32_t>(0x80000000u);
                c.f[0] = fp::cvt_w_s(c.f[0]);
                li(c, v1, c.f[0]);
                c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
                c.r[v1].d[0] = c.r[v1].d[0] << 32;
                g.cycles(7);
            }
            c.r[v0].sd[0] = static_cast<std::int32_t>(0x43800000u);
            c.r[v1].d[0] = c.r[v1].d[0] >> 32;
            li(c, a0, c.r[sp].w[0] + 160u);
            c.r[v1].d[0] = c.r[v1].d[0] << 32;
            c.r[v1].d[0] = c.r[v1].d[0] | c.r[a1].d[0];
            c.f[12] = c.r[v0].w[0];
            st64((destino + 8u), c.r[v1].d[0]);
            li(c, v0, g.read32((static_cast<std::uint32_t>(objeto) + 44u)));
            li(c, v0, c.r[v0].w[0] + static_cast<std::uint32_t>(desplazamiento));
            g.cycles(11);
            { li(c, a1, c.r[v0].w[0] + 16u); co_await g.invoke(0x00323B10u, 0x0031CE8Cu); }
            c.r[v0].sd[0] = static_cast<std::int32_t>(0x437F0000u);
            c.f[12] = 0u;
            c.f[13] = c.r[v0].w[0];
            g.cycles(5);
            { li(c, a0, c.r[sp].w[0] + 160u); co_await g.invoke(0x00323E90u, 0x0031CEA0u); }
            fp3 = g.read32((dir_a));
            c.r[v0].sd[0] = static_cast<std::int32_t>(0x3F800000u);
            fp2 = g.read32((c.r[sp].w[0] + 160u));
            contador = word(static_cast<std::uint32_t>(contador) + 1u);
            fp1 = g.read32((dir_b));
            desplazamiento = word(static_cast<std::uint32_t>(desplazamiento) + 32u);
            c.f[0] = g.read32((dir_c));
            fp3 = fp::cvt_w_s(fp3);
            li(c, v1, fp3);
            fp2 = fp::cvt_w_s(fp2);
            c.r[v1].d[0] = c.r[v1].d[0] << 32;
            c.r[v1].d[0] = static_cast<std::uint64_t>(c.r[v1].sd[0] >> 32);
            c.r[a0].d[0] = c.r[v1].d[0] << 8;
            li(c, v1, fp2);
            fp1 = fp::cvt_w_s(fp1);
            c.r[v1].d[0] = c.r[v1].d[0] << 32;
            c.r[v1].d[0] = static_cast<std::uint64_t>(c.r[v1].sd[0] >> 32);
            c.r[a0].d[0] = c.r[v1].d[0] | c.r[a0].d[0];
            li(c, v1, fp1);
            c.f[0] = fp::cvt_w_s(c.f[0]);
            c.r[v1].d[0] = c.r[v1].d[0] << 32;
            c.r[v1].d[0] = static_cast<std::uint64_t>(c.r[v1].sd[0] >> 32);
            c.r[v1].d[0] = c.r[v1].d[0] << 16;
            c.r[a0].d[0] = c.r[v1].d[0] | c.r[a0].d[0];
            li(c, v1, c.f[0]);
            c.r[v1].d[0] = c.r[v1].d[0] << 32;
            c.r[v1].d[0] = static_cast<std::uint64_t>(c.r[v1].sd[0] >> 32);
            c.r[v1].d[0] = c.r[v1].d[0] << 24;
            c.r[v1].d[0] = c.r[v1].d[0] | c.r[a0].d[0];
            st64((destino), c.r[v1].d[0]);
            g.write32((destino + 4u), c.r[v0].w[0]);
            c.r[v0].d[0] = g.read16((static_cast<std::uint32_t>(objeto) + 48u));
            c.r[v0].d[0] = static_cast<std::int64_t>(contador) < c.r[v0].sd[0] ? 1ull : 0ull;
            g.cycles(36);
            again = c.r[v0].d[0] != 0ull;
            destino = destino + 16u;
            if (again) { co_await g.loop(0x0031CDC0u); }
        } while (again);
    }
    li(c, a2, g.read32((static_cast<std::uint32_t>(objeto) + 40u)));
    li(c, a1, g.read32((static_cast<std::uint32_t>(objeto) + 36u)));
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x50000000u);
    c.r[a0].d[0] = arg1;
    c.r[a3].sd[0] = static_cast<std::int32_t>(0x13000000u);
    li(c, v1, static_cast<std::uint32_t>(static_cast<std::int32_t>(c.r[a2].w[0]) >> 4));
    g.cycles(8);
    { c.r[t0].d[0] = c.r[v1].d[0] | c.r[v0].d[0]; co_await g.invoke(0x00325650u, 0x0031CF50u); }
    g.cycles(12);
    { co_return c.r[v0].d[0]; }
}

// FUN_0032F8B0: a0 = objeto, a1 = ancho, a2 = alto (se guardan como 16 bits). Escribe a1 en objeto+4, a2 en
// objeto+6 y 0 en objeto+8 y +10. Escribe en objeto+0 el halfword (((halfword en objeto+4)+3)>>2)<<2 y en objeto+2 el
// halfword (((halfword en objeto+4)+1)>>1)<<1 (desplazamientos aritmeticos con correccion de signo). Hace cuatro reservas con
// operator_new_array_00100480 y, si cada una devuelve algo distinto de 0, la inicializa con
// construct_new_array_001022A0 (a2 = 0, t0 = cuenta propia de cada reserva): objeto+12 (tamano ancho*alto*32+16, a1 =
// 0x001A7720, a3 = 16, t0 = ancho*alto*2), objeto+16 (tamano ((ancho*4)>>1)*16+16, a1 = 0x001A7720, a3 = 16),
// objeto+20 (tamano halfword en objeto+0 * 8+16, a1 = 0x001AE770, a3 = 4) y objeto+24 (tamano halfword en
// objeto+2 * 16+16, a1 = 0x001A7700, a3 = 8, seguido de g.loop(0x0032FA38)). Guarda cada resultado (el de la
// reserva, o el de la construccion si la hubo) en objeto+12, +16, +20 y +24. Si ancho*2 > 0, recorre en do-while
// (paso 8 en el desplazamiento, contador de 1 hasta ancho*2) las entradas de objeto+24 y pone el bit 32768 en el
// halfword en entrada+6, conservando los 15 bits bajos. Retorna objeto.
Task FUN_0032F8B0(Guest &g) {
    Cpu &c = *g.c;
    std::uint64_t asm_tmp = c.r[at].d[0];
    std::uint64_t objeto = c.r[a0].d[0];
    const std::uint32_t obj = static_cast<std::uint32_t>(objeto);
    std::uint64_t cuenta_12 = c.r[s5].d[0];
    std::uint64_t cuenta_16 = c.r[s4].d[0];
    std::uint64_t cuenta_20 = c.r[s2].d[0];
    std::uint64_t cuenta_24 = c.r[s2].d[0];
    std::uint64_t ptr_12 = c.r[s6].d[0];
    std::uint64_t ptr_16 = c.r[s2].d[0];
    std::uint64_t ptr_20 = c.r[s1].d[0];
    std::uint64_t ptr_24 = c.r[s0].d[0];
    g.write16((c.r[a0].w[0] + 4u), static_cast<std::uint16_t>(c.r[a1].w[0]));
    g.write16((c.r[a0].w[0] + 6u), static_cast<std::uint16_t>(c.r[a2].w[0]));
    g.write16((c.r[a0].w[0] + 8u), static_cast<std::uint16_t>(0u));
    g.write16((c.r[a0].w[0] + 10u), static_cast<std::uint16_t>(0u));
    c.r[v0].d[0] = g.read16(obj + 4u);
    li(c, v1, c.r[v0].w[0] + 3u);
    g.cycles(18);
    li(c, v0, static_cast<std::uint32_t>(static_cast<std::int32_t>(c.r[v1].w[0]) >> 2));
    if (c.r[v1].sd[0] < 0) {
        li(c, v0, c.r[v1].w[0] + 3u);
        li(c, v0, static_cast<std::uint32_t>(static_cast<std::int32_t>(c.r[v0].w[0]) >> 2));
        g.cycles(2);
    }
    li(c, v0, c.r[v0].w[0] << 2);
    g.write16(obj, static_cast<std::uint16_t>(c.r[v0].w[0]));
    c.r[v0].d[0] = g.read16(obj + 4u);
    li(c, v1, c.r[v0].w[0] + 1u);
    g.cycles(6);
    li(c, v0, static_cast<std::uint32_t>(static_cast<std::int32_t>(c.r[v1].w[0]) >> 1));
    if (c.r[v1].sd[0] < 0) {
        li(c, v0, c.r[v1].w[0] + 1u);
        li(c, v0, static_cast<std::uint32_t>(static_cast<std::int32_t>(c.r[v0].w[0]) >> 1));
        g.cycles(2);
    }
    li(c, v0, c.r[v0].w[0] << 1);
    g.write16(obj + 2u, static_cast<std::uint16_t>(c.r[v0].w[0]));
    c.r[v1].d[0] = g.read16(obj + 4u);
    c.r[v0].d[0] = g.read16(obj + 6u);
    mmi::mult(c, 0, c.r[v1].w[0], c.r[v0].w[0]);
    c.r[v0].d[0] = c.lo.d[0];
    cuenta_12 = word(c.r[v0].w[0] << 1);
    li(c, v0, c.r[v0].w[0] << 5);
    g.cycles(10);
    li(c, a0, c.r[v0].w[0] + 16u);
    co_await g.invoke(0x00100480u, 0x0032F948u);
    g.cycles(2);
    ptr_12 = c.r[v0].d[0];
    if (c.r[v0].d[0] != 0ull) {
        li(c, a1, 0x001A7720u);
        c.r[t0].d[0] = cuenta_12;
        c.r[a0].d[0] = ptr_12;
        c.r[a2].d[0] = 0ull;
        g.cycles(8);
        li(c, a3, 16u);
        co_await g.invoke(0x001022A0u, 0x0032F970u);
        ptr_12 = c.r[v0].d[0];
        g.cycles(1);
    }
    g.write32(obj + 12u, static_cast<std::uint32_t>(ptr_12));
    c.r[v0].d[0] = g.read16(obj + 4u);
    li(c, v0, c.r[v0].w[0] << 2);
    g.cycles(6);
    cuenta_16 = word(static_cast<std::uint32_t>(static_cast<std::int32_t>(c.r[v0].w[0]) >> 1));
    if (c.r[v0].sd[0] < 0) {
        li(c, v0, c.r[v0].w[0] + 1u);
        cuenta_16 = word(static_cast<std::uint32_t>(static_cast<std::int32_t>(c.r[v0].w[0]) >> 1));
        g.cycles(2);
    }
    li(c, v0, static_cast<std::uint32_t>(cuenta_16) << 4);
    g.cycles(3);
    li(c, a0, c.r[v0].w[0] + 16u);
    co_await g.invoke(0x00100480u, 0x0032F9A0u);
    g.cycles(2);
    ptr_16 = c.r[v0].d[0];
    if (c.r[v0].d[0] != 0ull) {
        li(c, a1, 0x001A7720u);
        c.r[t0].d[0] = cuenta_16;
        c.r[a0].d[0] = ptr_16;
        c.r[a2].d[0] = 0ull;
        g.cycles(8);
        li(c, a3, 16u);
        co_await g.invoke(0x001022A0u, 0x0032F9C8u);
        ptr_16 = c.r[v0].d[0];
        g.cycles(1);
    }
    g.write32(obj + 16u, static_cast<std::uint32_t>(ptr_16));
    c.r[v0].d[0] = g.read16(obj);
    cuenta_20 = word(c.r[v0].w[0] << 1);
    li(c, v0, c.r[v0].w[0] << 3);
    g.cycles(7);
    li(c, a0, c.r[v0].w[0] + 16u);
    co_await g.invoke(0x00100480u, 0x0032F9E8u);
    g.cycles(2);
    ptr_20 = c.r[v0].d[0];
    if (c.r[v0].d[0] != 0ull) {
        li(c, a1, 0x001AE770u);
        c.r[t0].d[0] = cuenta_20;
        c.r[a0].d[0] = ptr_20;
        c.r[a2].d[0] = 0ull;
        g.cycles(8);
        li(c, a3, 4u);
        co_await g.invoke(0x001022A0u, 0x0032FA10u);
        ptr_20 = c.r[v0].d[0];
        g.cycles(1);
    }
    g.write32(obj + 20u, static_cast<std::uint32_t>(ptr_20));
    c.r[v0].d[0] = g.read16(obj + 2u);
    cuenta_24 = word(c.r[v0].w[0] << 1);
    li(c, v0, c.r[v0].w[0] << 4);
    g.cycles(7);
    li(c, a0, c.r[v0].w[0] + 16u);
    co_await g.invoke(0x00100480u, 0x0032FA30u);
    g.cycles(2);
    ptr_24 = c.r[v0].d[0];
    if (c.r[v0].d[0] != 0ull) {
        li(c, a1, 0x001A7700u);
        c.r[t0].d[0] = cuenta_24;
        c.r[a0].d[0] = ptr_24;
        c.r[a2].d[0] = 0ull;
        g.cycles(8);
        li(c, a3, 8u);
        co_await g.invoke(0x001022A0u, 0x0032FAACu);
        g.cycles(2);
        ptr_24 = c.r[v0].d[0];
        co_await g.loop(0x0032FA38u);
    }
    g.write32(obj + 24u, static_cast<std::uint32_t>(ptr_24));
    c.r[v0].d[0] = g.read16(obj + 4u);
    li(c, v0, c.r[v0].w[0] << 1);
    asm_tmp = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
    g.cycles(6);
    c.r[a1].d[0] = 0ull;
    if (asm_tmp != 0ull) {
        c.r[a0].d[0] = 0ull;
        g.cycles(1);
        bool seguir;
        do {
            li(c, v0, g.read32(obj + 24u));
            li(c, a1, c.r[a1].w[0] + 1u);
            li(c, v1, c.r[v0].w[0] + c.r[a0].w[0]);
            c.r[v0].sd[0] = static_cast<std::int16_t>(g.read16((c.r[v1].w[0] + 6u)));
            c.r[v0].d[0] = c.r[v0].d[0] & 32767ull;
            c.r[v0].d[0] = c.r[v0].d[0] | 32768ull;
            g.write16((c.r[v1].w[0] + 6u), static_cast<std::uint16_t>(c.r[v0].w[0]));
            c.r[v0].d[0] = g.read16(obj + 4u);
            li(c, v0, c.r[v0].w[0] << 1);
            c.r[v0].d[0] = c.r[a1].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
            g.cycles(12);
            seguir = c.r[v0].d[0] != 0ull;
            li(c, a0, c.r[a0].w[0] + 8u);
            if (seguir) { co_await g.loop(0x0032FA54u); }
        } while (seguir);
        g.cycles(2);
        c.r[v0].d[0] = objeto;
    } else {
        c.r[v0].d[0] = objeto;
        g.cycles(1);
    }
    g.cycles(10);
    co_return c.r[v0].d[0];
}

// FUN_00326B80: a0 = objeto, a1, a2, a3. Con r = (palabra en objeto+12) & ((1 << (a2 & 31)) - 1), ajuste = 0 si r es 0
// y (1 << (a2 & 31)) - r si no. Cuenta los bits en 1 de a3 y calcula producto = a1 * (32 / cuenta). Reserva 20 bytes
// con operator_new_00100590 (bloque_a); si v0 no es 0 llama FUN_00322DF0 y escribe en el bloque: +0 = 0x4C0000-10416 y
// luego 0x4D0000-14312, +4 = 0, +8 = producto, +12 = (palabra en objeto+12) + ajuste, +16 = a3. Cuenta los bits de
// ((palabra en objeto+16) | a3) y, si 32 menos esa cuenta es > 0, reserva otro bloque igual (+16 = ese OR) y lo guarda
// en bloque_a+4. Si ajuste es 0 suma producto a la palabra en objeto+12 y se lo resta a la de objeto+8. Si no, calcula
// ajuste + producto: si es < (palabra en objeto+8) reserva otro bloque (+8 = (palabra en objeto+8) - ese valor) que
// enlaza en objeto+4; luego, en ambos casos, escribe ajuste en objeto+8. Retorna bloque_a.
Task FUN_00326B80(Guest &g) {
    Cpu &c = *g.c;
    std::uint64_t valor0 = c.r[s0].d[0];
    std::uint64_t producto = c.r[s1].d[0];
    std::uint64_t ajuste = c.r[s2].d[0];
    std::uint64_t arg3 = c.r[s3].d[0];
    std::uint64_t bloque_a = c.r[s4].d[0];
    std::uint64_t objeto = c.r[s5].d[0];
    std::uint32_t valor6 = c.r[s6].w[0];
    li(c, v1, 1u);
    objeto = c.r[a0].d[0];
    li(c, v0, g.read32((c.r[a0].w[0] + 12u)));
    li(c, a0, c.r[v1].w[0] << (c.r[a2].w[0] & 31u));
    li(c, v1, c.r[a0].w[0] - 1u);
    c.r[v0].d[0] = c.r[v0].d[0] & c.r[v1].d[0];
    g.cycles(17);
    arg3 = c.r[a3].d[0];
    if (c.r[v0].d[0] != 0ull) {
        g.cycles(2);
        ajuste = word(c.r[a0].w[0] - c.r[v0].w[0]);
    } else {
        ajuste = 0ull;
        g.cycles(1);
    }
    c.r[a0].d[0] = arg3;
    g.cycles(3);
    c.r[v1].d[0] = 0ull;
    if (arg3 != 0ull) {
        bool seguir;
        do {
            c.r[v0].d[0] = c.r[a0].d[0] & 1ull;
            g.cycles(3);
            if (c.r[v0].d[0] != 0ull) {
                li(c, v1, c.r[v1].w[0] + 1u);
                g.cycles(2);
            }
            li(c, a0, c.r[a0].w[0] >> 1);
            g.cycles(4);
            seguir = c.r[a0].d[0] != 0ull;
            if (seguir) { co_await g.loop(0x00326BDCu); }
        } while (seguir);
    }
    li(c, v0, 32u);
    mmi::div(c, 0, c.r[v0].w[0], c.r[v1].w[0]);
    c.r[v0].d[0] = c.lo.d[0];
    mmi::mult(c, 0, c.r[a1].w[0], c.r[v0].w[0]);
    producto = c.lo.d[0];
    g.cycles(6);
    { li(c, a0, 20u); co_await g.invoke(0x00100590u, 0x00326C18u); }
    g.cycles(2);
    bloque_a = c.r[v0].d[0];
    if (c.r[v0].d[0] != 0ull) {
        li(c, v0, g.read32((static_cast<std::uint32_t>(objeto) + 12u)));
        c.r[a0].d[0] = bloque_a;
        g.cycles(4);
        { valor0 = word(c.r[v0].w[0] + static_cast<std::uint32_t>(ajuste)); co_await g.invoke(0x00322DF0u, 0x00326CA0u); }
        c.r[v1].sd[0] = static_cast<std::int32_t>(0x004C0000u);
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x004D0000u);
        li(c, v1, c.r[v1].w[0] - 10416u);
        li(c, v0, c.r[v0].w[0] - 14312u);
        g.write32((static_cast<std::uint32_t>(bloque_a)), c.r[v1].w[0]);
        g.write32((static_cast<std::uint32_t>(bloque_a) + 4u), 0u);
        g.write32((static_cast<std::uint32_t>(bloque_a)), c.r[v0].w[0]);
        g.write32((static_cast<std::uint32_t>(bloque_a) + 8u), static_cast<std::uint32_t>(producto));
        g.write32((static_cast<std::uint32_t>(bloque_a) + 12u), static_cast<std::uint32_t>(valor0));
        g.cycles(11);
        g.write32((static_cast<std::uint32_t>(bloque_a) + 16u), static_cast<std::uint32_t>(arg3));
        co_await g.loop(0x00326C20u);
    }
    li(c, v0, g.read32((static_cast<std::uint32_t>(objeto) + 16u)));
    c.r[v1].d[0] = 0ull;
    valor0 = c.r[v0].d[0] | arg3;
    g.cycles(5);
    c.r[a0].d[0] = valor0;
    if (valor0 != 0ull) {
        bool seguir;
        do {
            c.r[v0].d[0] = c.r[a0].d[0] & 1ull;
            g.cycles(3);
            if (c.r[v0].d[0] != 0ull) {
                li(c, v1, c.r[v1].w[0] + 1u);
                g.cycles(2);
            }
            li(c, a0, c.r[a0].w[0] >> 1);
            g.cycles(4);
            seguir = c.r[a0].d[0] != 0ull;
            if (seguir) { co_await g.loop(0x00326C34u); }
        } while (seguir);
    }
    li(c, v0, 32u);
    li(c, v0, c.r[v0].w[0] - c.r[v1].w[0]);
    g.cycles(4);
    li(c, a0, 20u);
    if (c.r[v0].sd[0] > 0) {
        g.cycles(2);
        { co_await g.invoke(0x00100590u, 0x00326CD4u); }
        g.cycles(2);
        const std::uint64_t bloque_b = c.r[v0].d[0];
        if (c.r[v0].d[0] != 0ull) {
            li(c, v0, g.read32((static_cast<std::uint32_t>(objeto) + 12u)));
            c.r[a0].d[0] = bloque_b;
            g.cycles(4);
            { valor6 = c.r[v0].w[0] + static_cast<std::uint32_t>(ajuste); co_await g.invoke(0x00322DF0u, 0x00326CF4u); }
            c.r[v1].sd[0] = static_cast<std::int32_t>(0x004C0000u);
            c.r[v0].sd[0] = static_cast<std::int32_t>(0x004D0000u);
            li(c, v1, c.r[v1].w[0] - 10416u);
            li(c, v0, c.r[v0].w[0] - 14312u);
            g.write32((static_cast<std::uint32_t>(bloque_b)), c.r[v1].w[0]);
            g.write32((static_cast<std::uint32_t>(bloque_b) + 4u), 0u);
            g.write32((static_cast<std::uint32_t>(bloque_b)), c.r[v0].w[0]);
            g.write32((static_cast<std::uint32_t>(bloque_b) + 8u), static_cast<std::uint32_t>(producto));
            g.write32((static_cast<std::uint32_t>(bloque_b) + 12u), valor6);
            g.cycles(11);
            g.write32((static_cast<std::uint32_t>(bloque_b) + 16u), static_cast<std::uint32_t>(valor0));
            co_await g.loop(0x00326CDCu);
        }
        g.cycles(2);
        g.write32((static_cast<std::uint32_t>(bloque_a) + 4u), static_cast<std::uint32_t>(bloque_b));
        co_await g.loop(0x00326C68u);
    }
    g.cycles(2);
    if (ajuste == 0ull) {
        li(c, v1, g.read32((static_cast<std::uint32_t>(objeto) + 12u)));
        li(c, v0, g.read32((static_cast<std::uint32_t>(objeto) + 8u)));
        li(c, v1, c.r[v1].w[0] + static_cast<std::uint32_t>(producto));
        li(c, v0, c.r[v0].w[0] - static_cast<std::uint32_t>(producto));
        g.write32((static_cast<std::uint32_t>(objeto) + 12u), c.r[v1].w[0]);
        g.cycles(7);
        g.write32((static_cast<std::uint32_t>(objeto) + 8u), c.r[v0].w[0]);
        co_await g.loop(0x00326C88u);
        g.cycles(2);
        c.r[v0].d[0] = bloque_a;
        g.cycles(10);
        { co_return c.r[v0].d[0]; }
    }
    li(c, v0, g.read32((static_cast<std::uint32_t>(objeto) + 8u)));
    producto = word(static_cast<std::uint32_t>(ajuste) + static_cast<std::uint32_t>(producto));
    c.r[v0].d[0] = static_cast<std::int64_t>(producto) < c.r[v0].sd[0] ? 1ull : 0ull;
    g.cycles(5);
    li(c, a0, 20u);
    if (c.r[v0].d[0] != 0ull) {
        g.cycles(2);
        { co_await g.invoke(0x00100590u, 0x00326D28u); }
        g.cycles(2);
        const std::uint64_t bloque_c = c.r[v0].d[0];
        if (c.r[v0].d[0] != 0ull) {
            li(c, v1, g.read32((static_cast<std::uint32_t>(objeto) + 12u)));
            c.r[a0].d[0] = bloque_c;
            li(c, v0, g.read32((static_cast<std::uint32_t>(objeto) + 8u)));
            const std::uint64_t valor_16 = word(g.read32((static_cast<std::uint32_t>(objeto) + 16u)));
            valor6 = c.r[v1].w[0] + static_cast<std::uint32_t>(producto);
            g.cycles(7);
            { producto = word(c.r[v0].w[0] - static_cast<std::uint32_t>(producto)); co_await g.invoke(0x00322DF0u, 0x00326D5Cu); }
            c.r[v1].sd[0] = static_cast<std::int32_t>(0x004C0000u);
            c.r[v0].sd[0] = static_cast<std::int32_t>(0x004D0000u);
            li(c, v1, c.r[v1].w[0] - 10416u);
            li(c, v0, c.r[v0].w[0] - 14312u);
            g.write32((static_cast<std::uint32_t>(bloque_c)), c.r[v1].w[0]);
            g.write32((static_cast<std::uint32_t>(bloque_c) + 4u), 0u);
            g.write32((static_cast<std::uint32_t>(bloque_c)), c.r[v0].w[0]);
            g.write32((static_cast<std::uint32_t>(bloque_c) + 8u), static_cast<std::uint32_t>(producto));
            g.write32((static_cast<std::uint32_t>(bloque_c) + 12u), valor6);
            g.cycles(11);
            g.write32((static_cast<std::uint32_t>(bloque_c) + 16u), static_cast<std::uint32_t>(valor_16));
            co_await g.loop(0x00326D30u);
        }
        li(c, v0, g.read32((static_cast<std::uint32_t>(objeto) + 4u)));
        g.write32((static_cast<std::uint32_t>(bloque_c) + 4u), c.r[v0].w[0]);
        g.cycles(4);
        g.write32((static_cast<std::uint32_t>(objeto) + 4u), static_cast<std::uint32_t>(bloque_c));
        co_await g.loop(0x00326C84u);
    }
    g.write32((static_cast<std::uint32_t>(objeto) + 8u), static_cast<std::uint32_t>(ajuste));
    g.cycles(1);
    g.cycles(2);
    c.r[v0].d[0] = bloque_a;
    g.cycles(10);
    { co_return c.r[v0].d[0]; }
}

// FUN_0031C6C0: a0 = objeto, a1 = arg1 (s4). Si la palabra X en objeto+44 no es 0, llama por tabla al destino leido en
// (palabra en X+20)+32. Si la mitad en objeto+52 es mayor que 0, repite esa cantidad de veces: calcula a partir de las
// palabras en arg1+288 y arg1+292 y de la entrada de la lista en (palabra en objeto+48) (pasos de 48) dos palabras de
// 64 bits que escribe con st64 en vertice+16 y vertice+8 (vertice = (palabra en objeto+36)+48, pasos de 24), llama a
// vec4_scale_00323B10 y FUN_00323E90, y copia las palabras en entrada+40, +32 y +36 a vertice+12, +0 y +4. Al final
// llama a FUN_00325650 con a0 = arg1 y retorna su v0.
Task FUN_0031C6C0(Guest &g) {
    Cpu &c = *g.c;
    std::uint64_t asm_tmp = c.r[at].d[0];
    std::uint32_t temp9 = c.r[t9].w[0];
    std::uint32_t fp1 = c.f[1];
    std::uint32_t fp2 = c.f[2];
    std::uint32_t fp3 = c.f[3];
    std::uint32_t fp4 = c.f[4];
    std::uint32_t fp5 = c.f[5];
    std::uint32_t dir_164 = c.r[s0].w[0];
    std::uint32_t vertice = c.r[s1].w[0];
    std::uint64_t desp48 = c.r[s2].d[0];
    std::uint64_t contador = c.r[s3].d[0];
    std::uint64_t arg1 = c.r[s4].d[0];
    std::uint64_t objeto = c.r[s5].d[0];
    std::uint32_t dir_168 = c.r[s6].w[0];
    std::uint32_t dir_172 = c.r[s7].w[0];
    std::uint32_t fp20 = c.f[20];
    objeto = c.r[a0].d[0];
    li(c, a0, g.read32((c.r[a0].w[0] + 44u)));
    g.cycles(15);
    { const bool sin_objeto44 = c.r[a0].d[0] == 0ull; arg1 = c.r[a1].d[0];
        if (!sin_objeto44) {
            temp9 = g.read32((c.r[a0].w[0] + 20u));
            temp9 = g.read32((temp9 + 32u));
            g.cycles(4);
            { const std::uint32_t t = temp9; co_await g.invoke(t, 0x0031C70Cu); }
        }
    }
    li(c, v1, g.read32((static_cast<std::uint32_t>(objeto) + 4u)));
    li(c, a0, 1u);
    c.r[v0].d[0] = g.read16((static_cast<std::uint32_t>(objeto) + 52u));
    contador = 0ull;
    li(c, a1, g.read32((static_cast<std::uint32_t>(objeto) + 36u)));
    li(c, v1, c.r[a0].w[0] << (c.r[v1].w[0] & 31u));
    c.f[0] = c.r[v1].w[0];
    asm_tmp = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
    vertice = c.r[a1].w[0] + 48u;
    g.cycles(11);
    { const bool sin_vertices = asm_tmp == 0ull; fp20 = fp::cvt_s_w(c.f[0]);
        if (!sin_vertices) {
            desp48 = 0ull;
            dir_164 = c.r[sp].w[0] + 164u;
            dir_168 = c.r[sp].w[0] + 168u;
            dir_172 = c.r[sp].w[0] + 172u;
            g.cycles(4);
            { bool again;
            do {
                fp2 = g.read32((static_cast<std::uint32_t>(arg1) + 292u));
                c.r[v0].sd[0] = static_cast<std::int32_t>(0x4F000000u);
                li(c, v1, g.read32((static_cast<std::uint32_t>(objeto) + 48u)));
                c.f[0] = c.r[v0].w[0];
                fp1 = g.read32((static_cast<std::uint32_t>(arg1) + 288u));
                fp4 = 0u;
                fp2 = fp::cvt_s_w(fp2);
                li(c, v0, c.r[v1].w[0] + static_cast<std::uint32_t>(desp48));
                c.facc = fp::ee::add(c.fcr31, fp4, fp2);
                fp5 = g.read32((c.r[v0].w[0] + 4u));
                fp2 = fp::cvt_s_w(fp1);
                fp5 = fp::ee::madd(c.fcr31, c.facc, fp20, fp5);
                c.facc = fp::ee::add(c.fcr31, fp4, fp2);
                fp1 = g.read32((c.r[v0].w[0] + 8u));
                fp3 = g.read32((c.r[v0].w[0]));
                fp2 = fp::cvt_w_s(fp5);
                li(c, v0, fp2);
                fpu_compare(c, fp::key(c.f[0]) <= fp::key(fp1));
                c.r[v0].d[0] = c.r[v0].d[0] << 32;
                fp2 = fp::ee::madd(c.fcr31, c.facc, fp20, fp3);
                c.r[v0].d[0] = static_cast<std::uint64_t>(c.r[v0].sd[0] >> 32);
                fp2 = fp::cvt_w_s(fp2);
                c.r[v1].d[0] = c.r[v0].d[0] << 16;
                li(c, v0, fp2);
                c.r[v0].d[0] = c.r[v0].d[0] << 32;
                c.r[v0].d[0] = static_cast<std::uint64_t>(c.r[v0].sd[0] >> 32);
                g.cycles(29);
                { const bool sin_condicion = (c.fcr31 & kFpuCondition) != 0; c.r[a1].d[0] = c.r[v0].d[0] | c.r[v1].d[0];
                    if (!sin_condicion) {
                        c.f[0] = fp::cvt_w_s(fp1);
                        li(c, v1, c.f[0]);
                        g.cycles(4);
                        c.r[v1].d[0] = c.r[v1].d[0] << 32;
                    } else {
                        c.f[0] = fp::ee::sub(c.fcr31, fp1, c.f[0]);
                        c.r[v0].sd[0] = static_cast<std::int32_t>(0x80000000u);
                        c.f[0] = fp::cvt_w_s(c.f[0]);
                        li(c, v1, c.f[0]);
                        c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
                        c.r[v1].d[0] = c.r[v1].d[0] << 32;
                        g.cycles(7);
                    }
                }
                c.r[v0].sd[0] = static_cast<std::int32_t>(0x43800000u);
                c.r[v1].d[0] = c.r[v1].d[0] >> 32;
                li(c, a0, c.r[sp].w[0] + 160u);
                c.r[v1].d[0] = c.r[v1].d[0] << 32;
                c.r[v1].d[0] = c.r[v1].d[0] | c.r[a1].d[0];
                c.f[12] = c.r[v0].w[0];
                st64((vertice + 16u), c.r[v1].d[0]);
                li(c, v0, g.read32((static_cast<std::uint32_t>(objeto) + 48u)));
                li(c, v0, c.r[v0].w[0] + static_cast<std::uint32_t>(desp48));
                g.cycles(11);
                { li(c, a1, c.r[v0].w[0] + 16u); co_await g.invoke(0x00323B10u, 0x0031C814u); }
                c.r[v0].sd[0] = static_cast<std::int32_t>(0x437F0000u);
                c.f[12] = 0u;
                c.f[13] = c.r[v0].w[0];
                g.cycles(5);
                { li(c, a0, c.r[sp].w[0] + 160u); co_await g.invoke(0x00323E90u, 0x0031C828u); }
                fp3 = g.read32((dir_164));
                contador = word(static_cast<std::uint32_t>(contador) + 1u);
                fp2 = g.read32((c.r[sp].w[0] + 160u));
                fp1 = g.read32((dir_168));
                c.f[0] = g.read32((dir_172));
                fp3 = fp::cvt_w_s(fp3);
                li(c, v0, fp3);
                fp2 = fp::cvt_w_s(fp2);
                c.r[v0].d[0] = c.r[v0].d[0] << 32;
                c.r[v0].d[0] = static_cast<std::uint64_t>(c.r[v0].sd[0] >> 32);
                c.r[v1].d[0] = c.r[v0].d[0] << 8;
                li(c, v0, fp2);
                fp1 = fp::cvt_w_s(fp1);
                c.r[v0].d[0] = c.r[v0].d[0] << 32;
                c.r[v0].d[0] = static_cast<std::uint64_t>(c.r[v0].sd[0] >> 32);
                c.r[v1].d[0] = c.r[v0].d[0] | c.r[v1].d[0];
                li(c, v0, fp1);
                c.f[0] = fp::cvt_w_s(c.f[0]);
                c.r[v0].d[0] = c.r[v0].d[0] << 32;
                c.r[v0].d[0] = static_cast<std::uint64_t>(c.r[v0].sd[0] >> 32);
                c.r[v0].d[0] = c.r[v0].d[0] << 16;
                c.r[v1].d[0] = c.r[v0].d[0] | c.r[v1].d[0];
                li(c, v0, c.f[0]);
                c.r[v0].d[0] = c.r[v0].d[0] << 32;
                c.r[v0].d[0] = static_cast<std::uint64_t>(c.r[v0].sd[0] >> 32);
                c.r[v0].d[0] = c.r[v0].d[0] << 24;
                c.r[v0].d[0] = c.r[v0].d[0] | c.r[v1].d[0];
                st64((vertice + 8u), c.r[v0].d[0]);
                li(c, v0, g.read32((static_cast<std::uint32_t>(objeto) + 48u)));
                li(c, v0, c.r[v0].w[0] + static_cast<std::uint32_t>(desp48));
                c.f[0] = g.read32((c.r[v0].w[0] + 40u));
                g.write32((vertice + 12u), c.f[0]);
                li(c, v0, g.read32((static_cast<std::uint32_t>(objeto) + 48u)));
                li(c, v0, c.r[v0].w[0] + static_cast<std::uint32_t>(desp48));
                c.f[0] = g.read32((c.r[v0].w[0] + 32u));
                g.write32((vertice), c.f[0]);
                li(c, v0, g.read32((static_cast<std::uint32_t>(objeto) + 48u)));
                li(c, v0, c.r[v0].w[0] + static_cast<std::uint32_t>(desp48));
                c.f[0] = g.read32((c.r[v0].w[0] + 36u));
                desp48 = word(static_cast<std::uint32_t>(desp48) + 48u);
                g.write32((vertice + 4u), c.f[0]);
                c.r[v0].d[0] = g.read16((static_cast<std::uint32_t>(objeto) + 52u));
                c.r[v0].d[0] = static_cast<std::int64_t>(contador) < c.r[v0].sd[0] ? 1ull : 0ull;
                g.cycles(46);
                again = c.r[v0].d[0] != 0ull; vertice = vertice + 24u;
                if (again) { co_await g.loop(0x0031C748u); }
            } while (again); }
        }
    }
    li(c, a2, g.read32((static_cast<std::uint32_t>(objeto) + 40u)));
    li(c, a1, g.read32((static_cast<std::uint32_t>(objeto) + 36u)));
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x50000000u);
    c.r[a0].d[0] = arg1;
    c.r[a3].sd[0] = static_cast<std::int32_t>(0x13000000u);
    li(c, v1, static_cast<std::uint32_t>(static_cast<std::int32_t>(c.r[a2].w[0]) >> 4));
    g.cycles(8);
    { c.r[t0].d[0] = c.r[v1].d[0] | c.r[v0].d[0]; co_await g.invoke(0x00325650u, 0x0031C900u); }
    g.cycles(12);
    { co_return c.r[v0].d[0]; }
}

// FUN_0014CD50: a0 = objeto, a1 = origen, a2 y a3 = palabras que guarda. Escribe a3 en objeto+28, 0 en el byte
// objeto+57, a2 en objeto+32 y el byte bajo de t0 en objeto+58. Si a1 es 0 escribe 0 en las palabras objeto+0 y
// objeto+4, 0 en el byte objeto+56 y retorna el v0 entrante. Si no, lee 16 bits de origen+28, +30, +36 y +38; guarda
// los de +36 y +38 en objeto+52 y +54 y escribe en objeto+0 el valor origen + (16 bits de origen+28) + 16. La
// palabra en objeto+4 es 0 si los 16 bits de origen+30 son 0, o la palabra en origen+24 mas el valor escrito en
// objeto+0 si no. Si la palabra en objeto+4 no es 0: llama a operator_new_00100590 (a0 = 128) y a FUN_003276D0 (solo
// si el resultado no es 0), guarda el resultado en objeto+12, escribe la palabra objeto+36 segun si el byte
// origen+35 es 4 y las palabras objeto+40 y objeto+44 segun el byte origen+34, llama a FUN_0014D3D0, reserva 160 con
// operator_new_00100590, llama a FUN_00324660 (solo si el resultado no es 0), guarda el resultado en objeto+20 y
// llama por la direccion en la palabra en (P+16), con P = palabra en (Q+152) y Q = palabra en objeto+20 (a1 =
// palabra en ((palabra en objeto+32)+4)). Si la palabra en objeto+0 no es 0: repite operator_new_00100590 (128) y
// FUN_003276D0, guarda el resultado en objeto+8, escribe la palabra en objeto+48 segun el byte origen+35 (1, 2, 3, 5
// u otro valor; en 5 y otro lee la palabra en ((palabra en (palabra en objeto+32))+4)), llama a FUN_0014D1D0 y
// FUN_0014CFF0 y escribe 1 en el byte objeto+56 (si la palabra en objeto+0 es 0 escribe 1 sin llamar). Retorna el v0
// de la ultima llamada (o el v0 entrante).
Task FUN_0014CD50(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t metodo = c.r[t9].w[0];
    std::uint64_t origen = c.r[s0].d[0];
    std::uint64_t objeto = c.r[s1].d[0];
    std::uint64_t bloque = c.r[s2].d[0];
    objeto = c.r[a0].d[0];
    g.write32((c.r[a0].w[0] + 28u), c.r[a3].w[0]);
    origen = c.r[a1].d[0];
    g.write8((c.r[a0].w[0] + 57u), static_cast<std::uint8_t>(0u));
    g.write32((c.r[a0].w[0] + 32u), c.r[a2].w[0]);
    g.cycles(12);
    const bool sin_origen = origen == 0ull;
    g.write8((c.r[a0].w[0] + 58u), static_cast<std::uint8_t>(c.r[t0].w[0]));
    const std::uint32_t obj = static_cast<std::uint32_t>(objeto);
    const std::uint32_t org = static_cast<std::uint32_t>(origen);
    if (sin_origen) {
        g.write32(obj, 0u);
        g.write32(obj + 4u, 0u);
        g.cycles(4);
        g.write8(obj + 56u, static_cast<std::uint8_t>(0u));
        g.cycles(6);
        co_return c.r[v0].d[0];
    }

    c.r[a0].d[0] = g.read16(org + 28u);
    c.r[a2].d[0] = g.read16(org + 36u);
    c.r[a1].d[0] = g.read16(org + 38u);
    c.r[v1].d[0] = g.read16(org + 30u);
    li(c, a0, c.r[a0].w[0] + 8u);
    g.write16(obj + 52u, static_cast<std::uint16_t>(c.r[a2].w[0]));
    li(c, a0, org + c.r[a0].w[0]);
    g.write16(obj + 54u, static_cast<std::uint16_t>(c.r[a1].w[0]));
    li(c, a0, c.r[a0].w[0] + 8u);
    g.cycles(11);
    const bool v1_es_0 = c.r[v1].d[0] == 0ull;
    g.write32(obj, c.r[a0].w[0]);
    if (!v1_es_0) {
        li(c, v1, g.read32(org + 24u));
        g.cycles(3);
        li(c, v1, c.r[v1].w[0] + c.r[a0].w[0]);
    } else {
        c.r[v1].d[0] = 0ull;
        g.cycles(1);
    }
    g.write32(obj + 4u, c.r[v1].w[0]);
    li(c, v1, g.read32(obj + 4u));
    g.cycles(4);
    if (c.r[v1].d[0] != 0ull) {
        g.cycles(2);
        li(c, a0, 128u);
        co_await g.invoke(0x00100590u, 0x0014CDD4u);
        g.cycles(2);
        const bool hay_bloque = c.r[v0].d[0] != 0ull;
        bloque = c.r[v0].d[0];
        if (hay_bloque) {
            g.cycles(2);
            c.r[a0].d[0] = bloque;
            co_await g.invoke(0x003276D0u, 0x0014CEB0u);
            g.cycles(2);
            c.r[v1].d[0] = g.read8(org + 35u);
            co_await g.loop(0x0014CDE0u);
        } else {
            c.r[v1].d[0] = g.read8(org + 35u);
            g.cycles(1);
        }
        li(c, v0, 4u);
        c.r[a0].d[0] = g.read8(org + 34u);
        g.cycles(4);
        const bool v1_no_es_4 = c.r[v1].d[0] != c.r[v0].d[0];
        g.write32(obj + 12u, static_cast<std::uint32_t>(bloque));
        if (!v1_no_es_4) {
            g.cycles(2);
            c.r[v0].d[0] = 0ull;
        } else {
            li(c, v0, 1u);
            g.cycles(1);
        }
        g.write32(obj + 36u, c.r[v0].w[0]);
        c.r[v0].d[0] = c.r[a0].d[0] & 255ull;
        c.r[a1].d[0] = c.r[v0].d[0] & 128ull;
        c.r[v1].d[0] = c.r[v0].d[0] & 63ull;
        li(c, a0, 1u);
        c.r[v0].d[0] = c.r[a0].d[0];
        if (c.r[a1].d[0] == 0) c.r[v0].d[0] = 0ull;
        g.cycles(9);
        const bool v1_es_1 = c.r[v1].d[0] == c.r[a0].d[0];
        g.write32(obj + 40u, c.r[v0].w[0]);
        if (v1_es_1) {
            li(c, v0, 2u);
            g.cycles(3);
            g.write32(obj + 44u, c.r[v0].w[0]);
            co_await g.loop(0x0014CE38u);
        } else {
            li(c, v0, 2u);
            g.cycles(3);
            if (c.r[v1].d[0] == c.r[v0].d[0]) {
                g.cycles(2);
                g.write32(obj + 44u, c.r[v0].w[0]);
            } else {
                g.write32(obj + 44u, 0u);
                g.cycles(1);
            }
        }
        g.cycles(2);
        c.r[a0].d[0] = objeto;
        co_await g.invoke(0x0014D3D0u, 0x0014CE40u);
        g.cycles(2);
        li(c, a0, 160u);
        co_await g.invoke(0x00100590u, 0x0014CE48u);
        g.cycles(2);
        const bool sin_bloque = c.r[v0].d[0] == 0ull;
        bloque = c.r[v0].d[0];
        if (!sin_bloque) {
            li(c, a1, g.read32(obj + 36u));
            li(c, a2, g.read32(obj + 40u));
            li(c, a3, g.read32(obj + 44u));
            g.cycles(5);
            c.r[a0].d[0] = bloque;
            co_await g.invoke(0x00324660u, 0x0014CE64u);
        }
        g.write32(obj + 20u, static_cast<std::uint32_t>(bloque));
        li(c, a0, g.read32(obj + 20u));
        li(c, v0, g.read32(obj + 32u));
        metodo = g.read32(c.r[a0].w[0] + 152u);
        metodo = g.read32(metodo + 16u);
        g.cycles(7);
        const std::uint32_t destino = metodo;
        li(c, a1, g.read32(c.r[v0].w[0] + 4u));
        co_await g.invoke(destino, 0x0014CE80u);
    }
    li(c, v1, g.read32(obj));
    g.cycles(3);
    if (c.r[v1].d[0] != 0ull) {
        g.cycles(2);
        li(c, a0, 128u);
        co_await g.invoke(0x00100590u, 0x0014CECCu);
        g.cycles(2);
        const bool hay_bloque = c.r[v0].d[0] != 0ull;
        bloque = c.r[v0].d[0];
        if (hay_bloque) {
            g.cycles(2);
            c.r[a0].d[0] = bloque;
            co_await g.invoke(0x003276D0u, 0x0014CF90u);
            g.cycles(2);
            c.r[a0].d[0] = g.read8(org + 35u);
            co_await g.loop(0x0014CED8u);
        } else {
            c.r[a0].d[0] = g.read8(org + 35u);
            g.cycles(1);
        }
        li(c, v1, 1u);
        g.cycles(3);
        const bool tipo_es_1 = c.r[a0].d[0] == c.r[v1].d[0];
        g.write32(obj + 8u, static_cast<std::uint32_t>(bloque));
        if (tipo_es_1) {
            li(c, v0, 2u);
            g.cycles(3);
            g.write32(obj + 48u, c.r[v0].w[0]);
            co_await g.loop(0x0014CF60u);
        } else {
            li(c, v0, 2u);
            g.cycles(3);
            if (c.r[a0].d[0] == c.r[v0].d[0]) {
                g.cycles(2);
                g.write32(obj + 48u, c.r[v1].w[0]);
                co_await g.loop(0x0014CF60u);
            } else {
                li(c, v0, 3u);
                g.cycles(3);
                if (c.r[a0].d[0] == c.r[v0].d[0]) {
                    g.cycles(2);
                    g.write32(obj + 48u, 0u);
                    co_await g.loop(0x0014CF60u);
                } else {
                    li(c, v0, 5u);
                    g.cycles(3);
                    if (c.r[a0].d[0] == c.r[v0].d[0]) {
                        li(c, v1, g.read32(obj + 32u));
                        li(c, v0, 19u);
                        li(c, v1, g.read32(c.r[v1].w[0]));
                        li(c, v1, g.read32(c.r[v1].w[0] + 4u));
                        g.cycles(6);
                        if (c.r[v1].d[0] == c.r[v0].d[0]) {
                            g.cycles(2);
                            g.write32(obj + 48u, c.r[v0].w[0]);
                        } else {
                            li(c, v0, 27u);
                            g.cycles(3);
                            g.write32(obj + 48u, c.r[v0].w[0]);
                        }
                    } else {
                        li(c, v1, g.read32(obj + 32u));
                        li(c, v0, 19u);
                        li(c, v1, g.read32(c.r[v1].w[0]));
                        li(c, v1, g.read32(c.r[v1].w[0] + 4u));
                        g.cycles(6);
                        if (c.r[v1].d[0] == c.r[v0].d[0]) {
                            li(c, v0, 20u);
                            g.cycles(3);
                            g.write32(obj + 48u, c.r[v0].w[0]);
                        } else {
                            li(c, v0, 44u);
                            g.write32(obj + 48u, c.r[v0].w[0]);
                            g.cycles(2);
                        }
                    }
                }
            }
        }
        g.cycles(2);
        c.r[a0].d[0] = objeto;
        co_await g.invoke(0x0014D1D0u, 0x0014CF68u);
        li(c, a3, g.read32(obj + 48u));
        c.r[a0].d[0] = objeto;
        c.r[a1].d[0] = g.read16(obj + 52u);
        c.r[a2].d[0] = g.read16(obj + 54u);
        g.cycles(6);
        c.r[t0].d[0] = c.r[a3].d[0];
        co_await g.invoke(0x0014CFF0u, 0x0014CF80u);
        g.cycles(2);
        li(c, v1, 1u);
        co_await g.loop(0x0014CE90u);
    } else {
        li(c, v1, 1u);
        g.cycles(1);
    }
    g.cycles(2);
    g.write8(obj + 56u, static_cast<std::uint8_t>(c.r[v1].w[0]));
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_00220860: a0 = objeto, a1 = arg1 (sp+204), a2 = arg2 (sp+200). Llama a FUN_0013EE30 con la palabra en
// objeto+256. Si la mitad en arg1+264 es mayor que 0 suma las mitades en +52 de las palabras no nulas de la lista en
// la palabra en arg1+272 (suma). Escribe 1 en la mitad de objeto+264, llama a operator_new_array_00100480 con (esa
// mitad << 2), guarda el resultado en objeto+272 y llama a operator_new_00100590 con 288; si devuelve distinto de 0
// llama a FUN_00152050 con el resultado. Guarda el resultado en la direccion dada por la palabra en objeto+272 y llama
// a FUN_00151F80 con (suma & 65535). Si la mitad en arg1+264 es mayor que 0 recorre esa lista y, por cada elemento no
// nulo con mitad en +52 mayor que 0, repite (mitad en elemento+52) veces FUN_0013EB80, FUN_0013D460 y FUN_0013EA90.
// Despues llama a FUN_001516F0 con 216, escribe 0 en la mitad en (palabra en la palabra en objeto+272)+48 y llama a
// FUN_00327AB0, por tabla (destino = palabra en (palabra en W+152)+12), FUN_00327E60, FUN_00327E20, FUN_00327DF0, por
// tabla (destino = palabra en (palabra en W+248)+12) y FUN_00319220. Retorna 1. W = palabra en (palabra en
// objeto+272).
Task FUN_00220860(Guest &g) {
    Cpu &c = *g.c;
    std::uint64_t asm_tmp = c.r[at].d[0];
    std::uint32_t temp9 = c.r[t9].w[0];
    std::uint64_t suma = c.r[s0].d[0];
    std::uint64_t nuevo = c.r[s1].d[0];
    std::uint64_t desp4 = c.r[s2].d[0];
    std::uint64_t destino = c.r[s3].d[0];
    std::uint64_t contador_int = c.r[s4].d[0];
    std::uint64_t contador = c.r[s5].d[0];
    std::uint64_t elemento = c.r[s6].d[0];
    std::uint64_t objeto = c.r[s7].d[0];
    std::uint64_t direccion = c.r[s8].d[0];
    objeto = c.r[a0].d[0];
    li(c, a0, g.read32((c.r[a0].w[0] + 256u)));
    g.write32((c.r[sp].w[0] + 204u), c.r[a1].w[0]);
    g.cycles(16);
    { g.write32((c.r[sp].w[0] + 200u), c.r[a2].w[0]); co_await g.invoke(0x0013EE30u, 0x002208A0u); }
    li(c, v0, g.read32((c.r[sp].w[0] + 204u)));
    suma = 0ull;
    c.r[v1].d[0] = g.read16((c.r[v0].w[0] + 264u));
    asm_tmp = 0ll < c.r[v1].sd[0] ? 1ull : 0ull;
    g.cycles(6);
    {
        const bool sin_cantidad = asm_tmp == 0ull;
        c.r[a1].d[0] = 0ull;
        if (sin_cantidad) {
            li(c, v0, 1u);
            g.cycles(1);
        } else {
            li(c, a0, g.read32((c.r[v0].w[0] + 272u)));
            g.cycles(1);
            { bool again;
            do {
                li(c, v0, g.read32((c.r[a0].w[0])));
                g.cycles(3);
                if (c.r[v0].d[0] != 0ull) {
                    c.r[v0].d[0] = g.read16((c.r[v0].w[0] + 52u));
                    suma = word(static_cast<std::uint32_t>(suma) + c.r[v0].w[0]);
                    g.cycles(2);
                }
                li(c, a1, c.r[a1].w[0] + 1u);
                c.r[v0].d[0] = c.r[a1].sd[0] < c.r[v1].sd[0] ? 1ull : 0ull;
                g.cycles(4);
                again = c.r[v0].d[0] != 0ull; li(c, a0, c.r[a0].w[0] + 4u);
                if (again) { co_await g.loop(0x002208BCu); }
            } while (again); }
            g.cycles(2);
            li(c, v0, 1u);
        }
    }
    g.write16((static_cast<std::uint32_t>(objeto) + 264u), static_cast<std::uint16_t>(c.r[v0].w[0]));
    c.r[v0].d[0] = g.read16((static_cast<std::uint32_t>(objeto) + 264u));
    g.cycles(4);
    { li(c, a0, c.r[v0].w[0] << 2); co_await g.invoke(0x00100480u, 0x00220AC8u); }
    g.write32((static_cast<std::uint32_t>(objeto) + 272u), c.r[v0].w[0]);
    g.cycles(3);
    { li(c, a0, 288u); co_await g.invoke(0x00100590u, 0x00220AD4u); }
    g.cycles(2);
    {
        const bool sin_nuevo = c.r[v0].d[0] == 0ull;
        nuevo = c.r[v0].d[0];
        if (sin_nuevo) {
            co_await g.loop(0x002208F0u);
        } else {
            g.cycles(2);
            co_await g.loop(0x002208E8u);
            g.cycles(2);
            { c.r[a0].d[0] = nuevo; co_await g.invoke(0x00152050u, 0x002208F0u); }
        }
    }
    li(c, v0, g.read32((static_cast<std::uint32_t>(objeto) + 272u)));
    g.write32((c.r[v0].w[0]), static_cast<std::uint32_t>(nuevo));
    li(c, v0, g.read32((static_cast<std::uint32_t>(objeto) + 272u)));
    li(c, a0, g.read32((c.r[v0].w[0])));
    g.cycles(6);
    { c.r[a1].d[0] = suma & 65535ull; co_await g.invoke(0x00151F80u, 0x00220908u); }
    li(c, v0, g.read32((c.r[sp].w[0] + 204u)));
    contador = 0ull;
    c.r[v0].d[0] = g.read16((c.r[v0].w[0] + 264u));
    asm_tmp = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
    g.cycles(6);
    {
        const bool sin_lista = asm_tmp == 0ull;
        st128((c.r[sp].w[0] + 160u) & ~15u, c.r[v0]);
        if (!sin_lista) {
            desp4 = 0ull;
            nuevo = 0ull;
            g.cycles(2);
            { bool again;
            do {
                li(c, v0, g.read32((c.r[sp].w[0] + 204u)));
                li(c, v0, g.read32((c.r[v0].w[0] + 272u)));
                li(c, v0, c.r[v0].w[0] + static_cast<std::uint32_t>(desp4));
                elemento = word(g.read32((c.r[v0].w[0])));
                g.cycles(6);
                if (elemento != 0ull) {
                    c.r[v0].d[0] = g.read16((static_cast<std::uint32_t>(elemento) + 52u));
                    asm_tmp = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
                    g.cycles(4);
                    {
                        const bool sin_hijos = asm_tmp == 0ull;
                        contador_int = 0ull;
                        if (!sin_hijos) {
                            suma = 0ull;
                            g.cycles(2);
                            { bool again;
                            do {
                                li(c, a0, g.read32((static_cast<std::uint32_t>(elemento) + 56u)));
                                li(c, v1, g.read32((static_cast<std::uint32_t>(objeto) + 272u)));
                                c.r[v0].sd[0] = static_cast<std::int32_t>(0x00110000u);
                                direccion = word(c.r[a0].w[0] + static_cast<std::uint32_t>(suma));
                                li(c, a0, g.read32((c.r[v1].w[0])));
                                li(c, v1, g.read32((static_cast<std::uint32_t>(direccion))));
                                li(c, a0, g.read32((c.r[a0].w[0] + 56u)));
                                c.r[v0].d[0] = c.r[v1].d[0] & c.r[v0].d[0];
                                c.r[v0].d[0] = c.r[v0].d[0] | 1ull;
                                destino = word(c.r[a0].w[0] + static_cast<std::uint32_t>(nuevo));
                                g.write32((c.r[sp].w[0] + 176u), c.r[v0].w[0]);
                                c.r[a1].d[0] = c.r[v0].d[0];
                                g.cycles(14);
                                { c.r[a0].d[0] = destino; co_await g.invoke(0x0013EB80u, 0x00220990u); }
                                li(c, a3, g.read32((c.r[sp].w[0] + 176u)));
                                c.r[a1].d[0] = direccion;
                                li(c, a2, g.read32((c.r[sp].w[0] + 200u)));
                                g.cycles(5);
                                { c.r[a0].d[0] = destino; co_await g.invoke(0x0013D460u, 0x002209A4u); }
                                li(c, v0, g.read32((static_cast<std::uint32_t>(objeto) + 272u)));
                                li(c, a1, g.read32((c.r[v0].w[0])));
                                g.cycles(4);
                                { c.r[a0].d[0] = destino; co_await g.invoke(0x0013EA90u, 0x002209B4u); }
                                c.r[v0].d[0] = g.read16((static_cast<std::uint32_t>(elemento) + 52u));
                                contador_int = word(static_cast<std::uint32_t>(contador_int) + 1u);
                                nuevo = word(static_cast<std::uint32_t>(nuevo) + 28u);
                                c.r[v0].d[0] = static_cast<std::int64_t>(contador_int) < c.r[v0].sd[0] ? 1ull : 0ull;
                                g.cycles(6);
                                again = c.r[v0].d[0] != 0ull; suma = word(static_cast<std::uint32_t>(suma) + 28u);
                                if (again) { co_await g.loop(0x00220958u); }
                            } while (again); }
                            g.cycles(1);
                        }
                    }
                }
                ld128((c.r[sp].w[0] + 160u) & ~15u, c.r[v0]);
                contador = word(static_cast<std::uint32_t>(contador) + 1u);
                c.r[v0].d[0] = static_cast<std::int64_t>(contador) < c.r[v0].sd[0] ? 1ull : 0ull;
                g.cycles(5);
                again = c.r[v0].d[0] != 0ull; desp4 = word(static_cast<std::uint32_t>(desp4) + 4u);
                if (again) { co_await g.loop(0x00220928u); }
            } while (again); }
            g.cycles(1);
        }
    }
    li(c, v0, g.read32((static_cast<std::uint32_t>(objeto) + 272u)));
    li(c, a0, g.read32((c.r[v0].w[0])));
    g.cycles(4);
    { li(c, a1, 216u); co_await g.invoke(0x001516F0u, 0x002209F8u); }
    li(c, v0, g.read32((static_cast<std::uint32_t>(objeto) + 272u)));
    li(c, a2, 1u);
    c.r[a1].d[0] = 0ull;
    c.r[a3].d[0] = 0ull;
    c.r[t0].d[0] = c.r[a2].d[0];
    c.r[t1].d[0] = 0ull;
    li(c, v0, g.read32((c.r[v0].w[0])));
    g.write16((c.r[v0].w[0] + 48u), static_cast<std::uint16_t>(0u));
    li(c, v0, g.read32((static_cast<std::uint32_t>(objeto) + 272u)));
    li(c, v0, g.read32((c.r[v0].w[0])));
    g.cycles(12);
    { li(c, a0, c.r[v0].w[0] + 144u); co_await g.invoke(0x00327AB0u, 0x00220A28u); }
    li(c, v0, g.read32((static_cast<std::uint32_t>(objeto) + 272u)));
    li(c, v0, g.read32((c.r[v0].w[0])));
    temp9 = g.read32((c.r[v0].w[0] + 152u));
    temp9 = g.read32((temp9 + 12u));
    g.cycles(6);
    { const std::uint32_t t = temp9; li(c, a0, c.r[v0].w[0] + 144u); co_await g.invoke(t, 0x00220A40u); }
    li(c, v0, g.read32((static_cast<std::uint32_t>(objeto) + 272u)));
    c.r[a1].d[0] = 0ull;
    li(c, a2, 1u);
    c.r[a3].d[0] = 0ull;
    c.r[t0].d[0] = 0ull;
    li(c, v0, g.read32((c.r[v0].w[0])));
    const std::uint64_t base240 = word(c.r[v0].w[0] + 240u);
    g.cycles(9);
    { c.r[a0].d[0] = base240; co_await g.invoke(0x00327E60u, 0x00220A64u); }
    c.r[a0].d[0] = base240;
    c.r[a1].d[0] = 0ull;
    g.cycles(4);
    { c.r[a2].d[0] = 0ull; co_await g.invoke(0x00327E20u, 0x00220A74u); }
    li(c, a1, 1u);
    c.r[a0].d[0] = base240;
    g.cycles(4);
    { c.r[a2].d[0] = c.r[a1].d[0]; co_await g.invoke(0x00327DF0u, 0x00220A84u); }
    li(c, v0, g.read32((static_cast<std::uint32_t>(objeto) + 272u)));
    li(c, v0, g.read32((c.r[v0].w[0])));
    temp9 = g.read32((c.r[v0].w[0] + 248u));
    temp9 = g.read32((temp9 + 12u));
    g.cycles(6);
    { const std::uint32_t t = temp9; li(c, a0, c.r[v0].w[0] + 240u); co_await g.invoke(t, 0x00220A9Cu); }
    li(c, v0, g.read32((static_cast<std::uint32_t>(objeto) + 272u)));
    li(c, a0, g.read32((c.r[v0].w[0])));
    g.cycles(4);
    { c.r[a1].d[0] = 0ull | 32768ull; co_await g.invoke(0x00319220u, 0x00220AACu); }
    g.cycles(2);
    li(c, v0, 1u);
    g.cycles(12);
    { co_return c.r[v0].d[0]; }
}

// FUN_001502A0: a0 = objeto, a1 = arg1. Si la palabra en objeto+272 no es 0 y la palabra en arg1 (float) no es igual a
// la palabra en objeto+268: escribe esa palabra en objeto+268, calcula el byte de 0x43000000 * (palabra en arg1) y, si
// 0 < (media palabra en objeto+264), recorre i = 0.. (do-while mientras i < esa media palabra). Cada vuelta toma
// elemento = palabra en ((palabra en objeto+272)+4*i); si no es 0 y (palabra en arg1) < 1.0 (float), con la media
// palabra en elemento+48 & 7 igual a 0: si la palabra en elemento+56 no es 0 llama FUN_0013E9E0 sobre entradas de 28
// bytes desde esa palabra (a1 = 0, a2 = 128; luego con elemento releido, a1 = 1, a2 = 64), llama FUN_00327AB0 (a0 =
// elemento+144), FUN_00327E60, FUN_00327E20 y FUN_00327DF0 (a0 = elemento+240) y los metodos en offset 12 de la tabla
// (palabra en elemento+152) con a0 = elemento+144 y de la tabla (palabra en elemento+248) con a0 = elemento+240. Si no
// es (palabra en arg1) < 1.0 llama FUN_001518F0 con a0 = elemento. Retorna el v0 de la ultima llamada (o el v0
// entrante).
Task FUN_001502A0(Guest &g) {
    Cpu &c = *g.c;
    std::uint64_t asm_tmp = c.r[at].d[0];
    std::uint32_t temp9 = c.r[t9].w[0];
    std::uint32_t fp1 = c.f[1];
    std::uint32_t fp2 = c.f[2];
    std::uint64_t indice = c.r[s0].d[0];
    std::uint64_t objeto = c.r[s1].d[0];
    std::uint32_t desplazamiento = c.r[s2].w[0];
    std::uint64_t byte_a0 = c.r[s3].d[0];
    std::uint64_t aux = c.r[s4].d[0];
    std::uint64_t elemento = c.r[s5].d[0];
    std::uint64_t arg1 = c.r[s6].d[0];
    arg1 = c.r[a1].d[0];
    li(c, v1, g.read32((c.r[a0].w[0] + 272u)));
    g.cycles(13);
    objeto = c.r[a0].d[0];
    if (c.r[v1].d[0] != 0ull) {
        fp2 = g.read32((static_cast<std::uint32_t>(arg1)));
        c.f[0] = g.read32((static_cast<std::uint32_t>(objeto) + 268u));
        fpu_compare(c, fp::key(c.f[0]) == fp::key(fp2));
        g.cycles(5);
        if ((c.fcr31 & kFpuCondition) == 0) {
            c.r[v1].sd[0] = static_cast<std::int32_t>(0x43000000u);
            fp1 = c.r[v1].w[0];
            fp1 = fp::ee::mul(c.fcr31, fp1, fp2);
            c.r[v1].sd[0] = static_cast<std::int32_t>(0x4F000000u);
            c.f[0] = c.r[v1].w[0];
            fpu_compare(c, fp::key(c.f[0]) <= fp::key(fp1));
            g.cycles(10);
            g.write32((static_cast<std::uint32_t>(objeto) + 268u), fp2);
            if ((c.fcr31 & kFpuCondition) == 0) {
                c.f[0] = fp::cvt_w_s(fp1);
                li(c, a0, c.f[0]);
                g.cycles(4);
                c.r[a0].d[0] = c.r[a0].d[0] & 255ull;
            } else {
                c.f[0] = fp::ee::sub(c.fcr31, fp1, c.f[0]);
                c.r[v1].sd[0] = static_cast<std::int32_t>(0x80000000u);
                c.f[0] = fp::cvt_w_s(c.f[0]);
                li(c, a0, c.f[0]);
                c.r[a0].d[0] = c.r[a0].d[0] | c.r[v1].d[0];
                c.r[a0].d[0] = c.r[a0].d[0] & 255ull;
                g.cycles(7);
            }
            c.r[v1].d[0] = g.read16((static_cast<std::uint32_t>(objeto) + 264u));
            c.r[a0].d[0] = c.r[a0].d[0] & 255ull;
            asm_tmp = 0ll < c.r[v1].sd[0] ? 1ull : 0ull;
            g.cycles(5);
            indice = 0ull;
            if (asm_tmp != 0ull) {
                byte_a0 = c.r[a0].d[0] & 255ull;
                g.cycles(1);
                bool seguir;
                do {
                    li(c, v1, g.read32((static_cast<std::uint32_t>(objeto) + 272u)));
                    c.r[a0].d[0] = indice & 65535ull;
                    desplazamiento = c.r[a0].w[0] << 2;
                    li(c, v1, c.r[v1].w[0] + desplazamiento);
                    elemento = word(g.read32((c.r[v1].w[0])));
                    g.cycles(7);
                    if (elemento != 0ull) {
                        fp1 = g.read32((static_cast<std::uint32_t>(arg1)));
                        c.r[v1].sd[0] = static_cast<std::int32_t>(0x3F800000u);
                        c.f[0] = c.r[v1].w[0];
                        fpu_compare(c, fp::key(fp1) < fp::key(c.f[0]));
                        g.cycles(7);
                        if (c.fcr31 & kFpuCondition) {
                            c.r[v1].d[0] = g.read16((static_cast<std::uint32_t>(elemento) + 48u));
                            c.r[v1].d[0] = c.r[v1].d[0] & 7ull;
                            g.cycles(4);
                            if (c.r[v1].d[0] == 0ull) {
                                li(c, v0, g.read32((static_cast<std::uint32_t>(elemento) + 56u)));
                                g.cycles(3);
                                if (c.r[v0].d[0] != 0ull) {
                                    c.r[v0].d[0] = g.read16((static_cast<std::uint32_t>(elemento) + 52u));
                                    asm_tmp = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
                                    g.cycles(4);
                                    aux = 0ull;
                                    if (asm_tmp != 0ull) {
                                        bool seguir_a;
                                        do {
                                            li(c, v0, g.read32((static_cast<std::uint32_t>(elemento) + 56u)));
                                            c.r[a0].d[0] = aux & 65535ull;
                                            c.r[a1].d[0] = 0ull;
                                            li(c, v1, c.r[a0].w[0] << 3);
                                            li(c, a2, 128u);
                                            li(c, v1, c.r[v1].w[0] - c.r[a0].w[0]);
                                            li(c, v1, c.r[v1].w[0] << 2);
                                            g.cycles(9);
                                            { li(c, a0, c.r[v0].w[0] + c.r[v1].w[0]); co_await g.invoke(0x0013E9E0u, 0x001503DCu); }
                                            c.r[v0].d[0] = g.read16((static_cast<std::uint32_t>(elemento) + 52u));
                                            li(c, v1, static_cast<std::uint32_t>(aux) + 1u);
                                            aux = c.r[v1].d[0] & 65535ull;
                                            c.r[v0].d[0] = static_cast<std::int64_t>(aux) < c.r[v0].sd[0] ? 1ull : 0ull;
                                            g.cycles(6);
                                            seguir_a = c.r[v0].d[0] != 0ull;
                                            if (seguir_a) { co_await g.loop(0x001503B8u); }
                                        } while (seguir_a);
                                        g.cycles(1);
                                    }
                                }
                                li(c, v0, g.read32((static_cast<std::uint32_t>(objeto) + 272u)));
                                li(c, v0, c.r[v0].w[0] + desplazamiento);
                                elemento = word(g.read32((c.r[v0].w[0])));
                                li(c, v0, g.read32((static_cast<std::uint32_t>(elemento) + 56u)));
                                g.cycles(6);
                                if (c.r[v0].d[0] != 0ull) {
                                    c.r[v0].d[0] = g.read16((static_cast<std::uint32_t>(elemento) + 52u));
                                    asm_tmp = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
                                    g.cycles(4);
                                    aux = 0ull;
                                    if (asm_tmp != 0ull) {
                                        bool seguir_b;
                                        do {
                                            li(c, v0, g.read32((static_cast<std::uint32_t>(elemento) + 56u)));
                                            c.r[a0].d[0] = aux & 65535ull;
                                            li(c, a1, 1u);
                                            li(c, v1, c.r[a0].w[0] << 3);
                                            li(c, a2, 64u);
                                            li(c, v1, c.r[v1].w[0] - c.r[a0].w[0]);
                                            li(c, v1, c.r[v1].w[0] << 2);
                                            g.cycles(9);
                                            { li(c, a0, c.r[v0].w[0] + c.r[v1].w[0]); co_await g.invoke(0x0013E9E0u, 0x00150444u); }
                                            c.r[v0].d[0] = g.read16((static_cast<std::uint32_t>(elemento) + 52u));
                                            li(c, v1, static_cast<std::uint32_t>(aux) + 1u);
                                            aux = c.r[v1].d[0] & 65535ull;
                                            c.r[v0].d[0] = static_cast<std::int64_t>(aux) < c.r[v0].sd[0] ? 1ull : 0ull;
                                            g.cycles(6);
                                            seguir_b = c.r[v0].d[0] != 0ull;
                                            if (seguir_b) { co_await g.loop(0x00150420u); }
                                        } while (seguir_b);
                                        g.cycles(1);
                                    }
                                }
                                li(c, v0, g.read32((static_cast<std::uint32_t>(objeto) + 272u)));
                                li(c, a2, 1u);
                                c.r[a1].d[0] = 0ull;
                                li(c, a3, 2u);
                                c.r[t0].d[0] = c.r[a2].d[0];
                                c.r[t1].d[0] = byte_a0;
                                li(c, v0, c.r[v0].w[0] + desplazamiento);
                                li(c, v0, g.read32((c.r[v0].w[0])));
                                g.cycles(10);
                                { li(c, a0, c.r[v0].w[0] + 144u); co_await g.invoke(0x00327AB0u, 0x00150488u); }
                                li(c, v0, g.read32((static_cast<std::uint32_t>(objeto) + 272u)));
                                li(c, a1, 1u);
                                li(c, a2, 5u);
                                li(c, a3, 120u);
                                c.r[t0].d[0] = c.r[a1].d[0];
                                li(c, v0, c.r[v0].w[0] + desplazamiento);
                                li(c, v0, g.read32((c.r[v0].w[0])));
                                aux = word(c.r[v0].w[0] + 240u);
                                g.cycles(10);
                                { c.r[a0].d[0] = aux; co_await g.invoke(0x00327E60u, 0x001504B0u); }
                                c.r[a0].d[0] = aux;
                                c.r[a1].d[0] = 0ull;
                                g.cycles(4);
                                { c.r[a2].d[0] = 0ull; co_await g.invoke(0x00327E20u, 0x001504C0u); }
                                c.r[a0].d[0] = aux;
                                li(c, a1, 1u);
                                g.cycles(4);
                                { li(c, a2, 2u); co_await g.invoke(0x00327DF0u, 0x001504D0u); }
                                li(c, v0, g.read32((static_cast<std::uint32_t>(objeto) + 272u)));
                                li(c, v0, c.r[v0].w[0] + desplazamiento);
                                li(c, v0, g.read32((c.r[v0].w[0])));
                                temp9 = g.read32((c.r[v0].w[0] + 152u));
                                temp9 = g.read32((temp9 + 12u));
                                g.cycles(7);
                                { const std::uint32_t t = temp9; li(c, a0, c.r[v0].w[0] + 144u); co_await g.invoke(t, 0x001504ECu); }
                                li(c, v0, g.read32((static_cast<std::uint32_t>(objeto) + 272u)));
                                li(c, v0, c.r[v0].w[0] + desplazamiento);
                                li(c, v0, g.read32((c.r[v0].w[0])));
                                temp9 = g.read32((c.r[v0].w[0] + 248u));
                                temp9 = g.read32((temp9 + 12u));
                                g.cycles(7);
                                { const std::uint32_t t = temp9; li(c, a0, c.r[v0].w[0] + 240u); co_await g.invoke(t, 0x00150508u); }
                                g.cycles(2);
                            }
                        } else {
                            g.cycles(2);
                            { c.r[a0].d[0] = elemento; co_await g.invoke(0x001518F0u, 0x00150518u); }
                        }
                    }
                    li(c, v1, static_cast<std::uint32_t>(indice) + 1u);
                    indice = c.r[v1].d[0] & 65535ull;
                    c.r[v1].d[0] = g.read16((static_cast<std::uint32_t>(objeto) + 264u));
                    c.r[v1].d[0] = static_cast<std::int64_t>(indice) < c.r[v1].sd[0] ? 1ull : 0ull;
                    g.cycles(6);
                    seguir = c.r[v1].d[0] != 0ull;
                    if (seguir) { co_await g.loop(0x00150354u); }
                } while (seguir);
            }
        }
    }
    g.cycles(10);
    { co_return c.r[v0].d[0]; }
}

// FUN_0014A8A0: a0 = objeto. Llama a FUN_003527C0; si v0 no es 0 convierte a entero (cvt.w.s) los floats de objeto+36,
// +244, +32 y +240, los pasa por la pila (sp+96..108) y guarda dos dobles palabras en objeto+224 y +232; si v0 es 0
// hace lo mismo tras multiplicar objeto+36 y +244 por 0x3F920000|18725 (pila sp+80..92). Luego llama a
// libm_floorf_0011CF70 cuatro veces con 0x43000000 * (float en objeto+268) y 0x437F0000 * (float en objeto+264, +260 y
// +256), convierte cada resultado a un byte (con la rama de 0x4F000000), escribe los cuatro bytes en sp+124..127 y
// llama a FUN_0031E220 (a0 = objeto+160, a1 = sp+124), FUN_00327A70 (a0 = objeto+48, a1 = a3 = byte de objeto+268,
// a2 = 0) y FUN_0031E1C0 (a0 = objeto+160, a1 = float de objeto+40 convertido). Si la palabra en objeto+156 no es 0
// llama a FUN_0031E150 y la pone en 0; si la palabra en objeto+152 no es 0 llama a FUN_0031E170 y la pone en 0
// (ambas con a0 = objeto+160). Retorna el v0 de la ultima llamada.
Task FUN_0014A8A0(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t fp1 = c.f[1];
    std::uint32_t fp2 = c.f[2];
    std::uint32_t fp3 = c.f[3];
    std::uint32_t fp4 = c.f[4];
    std::uint64_t byte_260 = c.r[s0].d[0];
    std::uint64_t byte_264 = c.r[s1].d[0];
    std::uint64_t byte_268 = c.r[s2].d[0];
    std::uint64_t objeto = c.r[s3].d[0];
    objeto = c.r[a0].d[0];
    const std::uint32_t obj = static_cast<std::uint32_t>(objeto);
    g.cycles(8);
    co_await g.invoke(0x003527C0u, 0x0014A8C0u);
    g.cycles(2);
    if (c.r[v0].d[0] != 0ull) {
        fp1 = g.read32(obj + 36u);
        fp3 = g.read32(obj + 244u);
        c.f[0] = g.read32(obj + 32u);
        fp2 = g.read32(obj + 240u);
        fp1 = fp::cvt_w_s(fp1);
        fp3 = fp::cvt_w_s(fp3);
        li(c, v1, fp1);
        li(c, v0, fp3);
        c.f[0] = fp::cvt_w_s(c.f[0]);
        g.write32((c.r[sp].w[0] + 100u), c.r[v1].w[0]);
        g.write32((c.r[sp].w[0] + 108u), c.r[v0].w[0]);
        fp2 = fp::cvt_w_s(fp2);
        li(c, v1, c.f[0]);
        li(c, v0, fp2);
        g.write32((c.r[sp].w[0] + 96u), c.r[v1].w[0]);
        g.write32((c.r[sp].w[0] + 104u), c.r[v0].w[0]);
        c.r[v1].d[0] = ld64((c.r[sp].w[0] + 96u));
        c.r[v0].d[0] = ld64((c.r[sp].w[0] + 104u));
        st64(obj + 224u, c.r[v1].d[0]);
        g.cycles(21);
        st64(obj + 232u, c.r[v0].d[0]);
    } else {
        fp1 = g.read32(obj + 36u);
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x3F920000u);
        fp3 = g.read32(obj + 244u);
        c.r[v0].d[0] = c.r[v0].d[0] | 18725ull;
        fp4 = c.r[v0].w[0];
        c.f[0] = g.read32(obj + 32u);
        fp2 = g.read32(obj + 240u);
        fp1 = fp::ee::mul(c.fcr31, fp4, fp1);
        fp3 = fp::ee::mul(c.fcr31, fp4, fp3);
        fp1 = fp::cvt_w_s(fp1);
        fp3 = fp::cvt_w_s(fp3);
        li(c, v1, fp1);
        li(c, v0, fp3);
        c.f[0] = fp::cvt_w_s(c.f[0]);
        g.write32((c.r[sp].w[0] + 84u), c.r[v1].w[0]);
        g.write32((c.r[sp].w[0] + 92u), c.r[v0].w[0]);
        fp2 = fp::cvt_w_s(fp2);
        li(c, v1, c.f[0]);
        li(c, v0, fp2);
        g.write32((c.r[sp].w[0] + 80u), c.r[v1].w[0]);
        g.write32((c.r[sp].w[0] + 88u), c.r[v0].w[0]);
        c.r[v1].d[0] = ld64((c.r[sp].w[0] + 80u));
        c.r[v0].d[0] = ld64((c.r[sp].w[0] + 88u));
        st64(obj + 224u, c.r[v1].d[0]);
        st64(obj + 232u, c.r[v0].d[0]);
        g.cycles(25);
    }
    fp1 = g.read32(obj + 268u);
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x43000000u);
    c.f[0] = c.r[v0].w[0];
    g.cycles(5);
    c.f[12] = fp::ee::mul(c.fcr31, c.f[0], fp1);
    co_await g.invoke(0x0011CF70u, 0x0014A994u);
    convertir_a_byte_0014A8A0(g, c, fp1);
    fp1 = g.read32(obj + 264u);
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x437F0000u);
    c.f[0] = c.r[v0].w[0];
    byte_268 = c.r[v1].d[0] & 255ull;
    g.cycles(6);
    c.f[12] = fp::ee::mul(c.fcr31, c.f[0], fp1);
    co_await g.invoke(0x0011CF70u, 0x0014A9F0u);
    convertir_a_byte_0014A8A0(g, c, fp1);
    fp1 = g.read32(obj + 260u);
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x437F0000u);
    c.f[0] = c.r[v0].w[0];
    byte_264 = c.r[v1].d[0] & 255ull;
    g.cycles(6);
    c.f[12] = fp::ee::mul(c.fcr31, c.f[0], fp1);
    co_await g.invoke(0x0011CF70u, 0x0014AA4Cu);
    convertir_a_byte_0014A8A0(g, c, fp1);
    fp1 = g.read32(obj + 256u);
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x437F0000u);
    c.f[0] = c.r[v0].w[0];
    byte_260 = c.r[v1].d[0] & 255ull;
    g.cycles(6);
    c.f[12] = fp::ee::mul(c.fcr31, c.f[0], fp1);
    co_await g.invoke(0x0011CF70u, 0x0014AAA8u);
    convertir_a_byte_0014A8A0(g, c, fp1);
    g.write8((c.r[sp].w[0] + 124u), static_cast<std::uint8_t>(c.r[v1].w[0]));
    li(c, a0, obj + 160u);
    li(c, a1, c.r[sp].w[0] + 124u);
    g.write8((c.r[sp].w[0] + 125u), static_cast<std::uint8_t>(static_cast<std::uint32_t>(byte_260)));
    g.write8((c.r[sp].w[0] + 126u), static_cast<std::uint8_t>(static_cast<std::uint32_t>(byte_264)));
    g.cycles(7);
    g.write8((c.r[sp].w[0] + 127u), static_cast<std::uint8_t>(static_cast<std::uint32_t>(byte_268)));
    co_await g.invoke(0x0031E220u, 0x0014AB08u);
    c.r[a1].d[0] = byte_268 & 255ull;
    li(c, a0, obj + 48u);
    c.r[a2].d[0] = 0ull;
    g.cycles(5);
    c.r[a3].d[0] = c.r[a1].d[0];
    co_await g.invoke(0x00327A70u, 0x0014AB1Cu);
    c.f[0] = g.read32(obj + 40u);
    c.f[0] = fp::cvt_w_s(c.f[0]);
    li(c, a1, c.f[0]);
    g.cycles(5);
    li(c, a0, obj + 160u);
    co_await g.invoke(0x0031E1C0u, 0x0014AB30u);
    li(c, a1, g.read32(obj + 156u));
    g.cycles(3);
    if (c.r[a1].d[0] != 0ull) {
        g.cycles(2);
        li(c, a0, obj + 160u);
        co_await g.invoke(0x0031E150u, 0x0014AB58u);
        g.cycles(2);
        g.write32(obj + 156u, 0u);
        co_await g.loop(0x0014AB3Cu);
    }
    li(c, a1, g.read32(obj + 152u));
    g.cycles(3);
    if (c.r[a1].d[0] != 0ull) {
        g.cycles(2);
        li(c, a0, obj + 160u);
        co_await g.invoke(0x0031E170u, 0x0014AB68u);
        g.cycles(2);
        g.write32(obj + 152u, 0u);
        co_await g.loop(0x0014AB48u);
    }
    g.cycles(2);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_0015AC20: a0 = objeto, a1 = arg1. Lee las palabras en (palabra en gp-28672)+56 y +60 (palabra_56, palabra_60).
// Llama a operator_new_array_00100480 con 144 y, si devuelve distinto de 0, a construct_new_array_001022A0 (a3 = 64,
// t0 = 2); guarda el resultado en objeto+356. Igual con 48 (a3 = 16) y lo guarda en objeto+360. Llama a FUN_0014BFF0
// con objeto y escribe en objeto+352 el byte en gp-32576. Luego hace 2 vueltas (do-while): llama a
// operator_new_00100590 con 28 y, si devuelve distinto de 0, a FUN_00326920 (a3 = arg1); guarda el resultado de
// operator_new_00100590 en (palabra en objeto+360)+desp16 y llama a FUN_0014CD50 y FUN_0014CFF0. Despues llama a
// FUN_003527C0: si devuelve distinto de 0 llama a FUN_0011FB48, FUN_0011F550 y FUN_0011FCD0; si devuelve 0 llama a
// FUN_00352690 y FUN_003526A0; en ambos casos escribe las palabras en objeto+32, +36, +164 y +168 y llama por la tabla
// (destino = palabra en (palabra en objeto+8)+36). Luego escribe objeto+172, +176, +180 y +184, llama a
// sprite_set_depth_0014C5F0, guarda en objeto+160 la palabra en objeto+356 y vuelve a llamar por esa tabla. Retorna el
// v0 de la ultima llamada.
Task FUN_0015AC20(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t temp9 = c.r[t9].w[0];
    std::uint32_t fp1 = c.f[1];
    std::uint32_t fp2 = c.f[2];
    std::uint32_t fp3 = c.f[3];
    std::uint64_t bloque = c.r[s0].d[0];
    std::uint64_t desp64 = c.r[s0].d[0];
    std::uint64_t constante64 = c.r[s0].d[0];
    std::uint64_t desp16 = c.r[s1].d[0];
    std::uint64_t nuevo = c.r[s2].d[0];
    std::uint64_t arg1 = c.r[s3].d[0];
    std::uint64_t objeto = c.r[s4].d[0];
    std::uint64_t contador = c.r[s5].d[0];
    std::uint64_t desp4 = c.r[s6].d[0];
    std::uint64_t palabra_60 = c.r[s7].d[0];
    std::uint64_t palabra_56 = c.r[s8].d[0];
    std::uint32_t fp20 = c.f[20];
    objeto = c.r[a0].d[0];
    arg1 = c.r[a1].d[0];
    li(c, v0, g.read32((c.r[gp].w[0] - 28672u)));
    palabra_56 = word(g.read32((c.r[v0].w[0] + 56u)));
    palabra_60 = word(g.read32((c.r[v0].w[0] + 60u)));
    g.cycles(19);
    { li(c, a0, 144u); co_await g.invoke(0x00100480u, 0x0015AC6Cu); }
    g.cycles(2);
    { bloque = c.r[v0].d[0];
        if (c.r[v0].d[0] != 0ull) {
            c.r[a1].sd[0] = static_cast<std::int32_t>(0x00150000u);
            c.r[a2].sd[0] = static_cast<std::int32_t>(0x00150000u);
            c.r[a0].d[0] = bloque;
            li(c, a1, c.r[a1].w[0] - 10816u);
            li(c, a2, c.r[a2].w[0] - 10912u);
            li(c, a3, 64u);
            g.cycles(8);
            { li(c, t0, 2u); co_await g.invoke(0x001022A0u, 0x0015AC94u); }
            bloque = c.r[v0].d[0];
            g.cycles(1);
        }
    }
    li(c, a0, 48u);
    g.cycles(3);
    { g.write32((static_cast<std::uint32_t>(objeto) + 356u), static_cast<std::uint32_t>(bloque)); co_await g.invoke(0x00100480u, 0x0015ACA4u); }
    g.cycles(2);
    { bloque = c.r[v0].d[0];
        if (c.r[v0].d[0] != 0ull) {
            c.r[a1].sd[0] = static_cast<std::int32_t>(0x00150000u);
            c.r[a2].sd[0] = static_cast<std::int32_t>(0x00150000u);
            c.r[a0].d[0] = bloque;
            li(c, a1, c.r[a1].w[0] - 9920u);
            li(c, a2, c.r[a2].w[0] - 10080u);
            li(c, a3, 16u);
            g.cycles(8);
            { li(c, t0, 2u); co_await g.invoke(0x001022A0u, 0x0015ACCCu); }
            bloque = c.r[v0].d[0];
            g.cycles(1);
        }
    }
    c.r[a0].d[0] = objeto;
    g.cycles(3);
    { g.write32((static_cast<std::uint32_t>(objeto) + 360u), static_cast<std::uint32_t>(bloque)); co_await g.invoke(0x0014BFF0u, 0x0015ACDCu); }
    c.r[v1].d[0] = g.read8((c.r[gp].w[0] - 32576u));
    li(c, v0, static_cast<std::uint32_t>(palabra_56) << 2);
    contador = 0ull;
    desp4 = 0ull;
    desp16 = 0ull;
    desp64 = 0ull;
    g.write32((c.r[sp].w[0] + 176u), c.r[v0].w[0]);
    g.write8((static_cast<std::uint32_t>(objeto) + 352u), static_cast<std::uint8_t>(c.r[v1].w[0]));
    g.cycles(8);
    { bool again;
    do {
        g.cycles(2);
        { li(c, a0, 28u); co_await g.invoke(0x00100590u, 0x0015AD04u); }
        g.cycles(2);
        { nuevo = c.r[v0].d[0];
            if (c.r[v0].d[0] != 0ull) {
                li(c, v0, g.read32((c.r[gp].w[0] - 28632u)));
                c.r[a0].d[0] = nuevo;
                li(c, a1, g.read32((c.r[sp].w[0] + 176u)));
                c.r[a2].d[0] = palabra_60;
                li(c, v0, c.r[v0].w[0] + static_cast<std::uint32_t>(desp4));
                li(c, v0, g.read32((c.r[v0].w[0])));
                li(c, t0, g.read32((c.r[v0].w[0] + 48u)));
                g.cycles(9);
                { c.r[a3].d[0] = arg1; co_await g.invoke(0x00326920u, 0x0015AD30u); }
            }
        }
        li(c, v0, g.read32((static_cast<std::uint32_t>(objeto) + 360u)));
        c.r[a1].d[0] = 0ull;
        li(c, a3, 0u - 1u);
        c.r[t0].d[0] = 0ull;
        li(c, v0, c.r[v0].w[0] + static_cast<std::uint32_t>(desp16));
        g.write32((c.r[v0].w[0]), static_cast<std::uint32_t>(nuevo));
        li(c, v1, g.read32((static_cast<std::uint32_t>(objeto) + 356u)));
        li(c, v0, g.read32((static_cast<std::uint32_t>(objeto) + 360u)));
        li(c, a0, c.r[v1].w[0] + static_cast<std::uint32_t>(desp64));
        g.cycles(11);
        { li(c, a2, c.r[v0].w[0] + static_cast<std::uint32_t>(desp16)); co_await g.invoke(0x0014CD50u, 0x0015AD5Cu); }
        li(c, v0, g.read32((static_cast<std::uint32_t>(objeto) + 356u)));
        c.r[a1].d[0] = palabra_56;
        c.r[a2].d[0] = palabra_60;
        c.r[a3].d[0] = arg1;
        c.r[t0].d[0] = arg1;
        g.cycles(7);
        { li(c, a0, c.r[v0].w[0] + static_cast<std::uint32_t>(desp64)); co_await g.invoke(0x0014CFF0u, 0x0015AD78u); }
        contador = word(static_cast<std::uint32_t>(contador) + 1u);
        desp4 = word(static_cast<std::uint32_t>(desp4) + 4u);
        c.r[v0].d[0] = static_cast<std::int64_t>(contador) < 2ll ? 1ull : 0ull;
        desp16 = word(static_cast<std::uint32_t>(desp16) + 16u);
        g.cycles(6);
        again = c.r[v0].d[0] != 0ull; desp64 = word(static_cast<std::uint32_t>(desp64) + 64u);
        if (again) { co_await g.loop(0x0015ACFCu); }
    } while (again); }
    g.cycles(2);
    { co_await g.invoke(0x003527C0u, 0x0015AD98u); }
    g.cycles(2);
    if (c.r[v0].d[0] != 0ull) {
        c.f[0] = static_cast<std::uint32_t>(palabra_56);
        c.r[v1].sd[0] = static_cast<std::int32_t>(0xBF000000u);
        c.r[v0].sd[0] = static_cast<std::int32_t>(0xBF170000u);
        g.write32((static_cast<std::uint32_t>(objeto) + 32u), c.r[v1].w[0]);
        c.f[0] = fp::cvt_s_w(c.f[0]);
        c.r[v0].d[0] = c.r[v0].d[0] | 2621ull;
        g.write32((static_cast<std::uint32_t>(objeto) + 36u), c.r[v0].w[0]);
        c.r[a0].d[0] = palabra_60;
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x3FB00000u);
        fp1 = c.r[v1].w[0];
        c.f[0] = fp::ee::sub(c.fcr31, c.f[0], fp1);
        c.r[v1].d[0] = c.r[v0].d[0] | 41943ull;
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x0A3D0000u);
        c.r[v1].d[0] = c.r[v1].d[0] << 32;
        c.r[v0].d[0] = c.r[v0].d[0] | 28836ull;
        constante64 = c.r[v0].d[0] | c.r[v1].d[0];
        c.f[0] = fp::ee::add(c.fcr31, fp1, c.f[0]);
        g.cycles(20);
        { g.write32((static_cast<std::uint32_t>(objeto) + 164u), c.f[0]); co_await g.invoke(0x0011FB48u, 0x0015ADF0u); }
        c.r[a0].d[0] = constante64;
        g.cycles(3);
        { c.r[a1].d[0] = c.r[v0].d[0]; co_await g.invoke(0x0011F550u, 0x0015ADFCu); }
        g.cycles(2);
        { c.r[a0].d[0] = c.r[v0].d[0]; co_await g.invoke(0x0011FCD0u, 0x0015AE04u); }
        c.r[v0].d[0] = word(0xBF170A3Du);
        fp1 = c.r[v0].w[0];
        c.f[0] = fp::ee::sub(c.fcr31, c.f[0], fp1);
        c.f[0] = fp::ee::add(c.fcr31, fp1, c.f[0]);
        g.write32((static_cast<std::uint32_t>(objeto) + 168u), c.f[0]);
        temp9 = g.read32((static_cast<std::uint32_t>(objeto) + 8u));
        temp9 = g.read32((temp9 + 36u));
        g.cycles(11);
        { const std::uint32_t t = temp9; c.r[a0].d[0] = objeto; co_await g.invoke(t, 0x0015AE30u); }
        g.cycles(2);
        li(c, v1, g.read32((c.r[gp].w[0] - 28672u)));
    } else {
        g.cycles(2);
        { co_await g.invoke(0x00352690u, 0x0015AE40u); }
        c.r[v0].d[0] = word(0x3D851EB8u);
        fp1 = c.r[v0].w[0];
        g.cycles(5);
        { fp20 = fp::ee::add(c.fcr31, fp1, c.f[0]); co_await g.invoke(0x003526A0u, 0x0015AE54u); }
        c.r[v1].sd[0] = static_cast<std::int32_t>(0xBF000000u);
        c.r[v0].sd[0] = static_cast<std::int32_t>(0xBF170000u);
        fp2 = c.r[v1].w[0];
        c.r[v0].d[0] = c.r[v0].d[0] | 2621ull;
        g.write32((static_cast<std::uint32_t>(objeto) + 32u), c.r[v1].w[0]);
        fp1 = c.r[v0].w[0];
        c.f[0] = fp::ee::sub(c.fcr31, c.f[0], fp2);
        g.write32((static_cast<std::uint32_t>(objeto) + 36u), c.r[v0].w[0]);
        c.f[0] = fp::ee::add(c.fcr31, fp2, c.f[0]);
        g.write32((static_cast<std::uint32_t>(objeto) + 164u), c.f[0]);
        c.f[0] = fp::ee::sub(c.fcr31, fp20, fp1);
        c.f[0] = fp::ee::add(c.fcr31, fp1, c.f[0]);
        g.write32((static_cast<std::uint32_t>(objeto) + 168u), c.f[0]);
        temp9 = g.read32((static_cast<std::uint32_t>(objeto) + 8u));
        temp9 = g.read32((temp9 + 36u));
        g.cycles(18);
        { const std::uint32_t t = temp9; c.r[a0].d[0] = objeto; co_await g.invoke(t, 0x0015AE9Cu); }
        li(c, v1, g.read32((c.r[gp].w[0] - 28672u)));
        g.cycles(1);
    }
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x42C80000u);
    fp3 = g.read32((c.r[gp].w[0] - 32572u));
    c.r[a0].d[0] = objeto;
    c.f[12] = c.r[v0].w[0];
    fp1 = g.read32((c.r[v1].w[0] + 56u));
    c.f[0] = g.read32((c.r[v1].w[0] + 60u));
    fp2 = fp::cvt_s_w(fp1);
    fp1 = fp::cvt_s_w(c.f[0]);
    g.write32((static_cast<std::uint32_t>(objeto) + 172u), fp3);
    c.f[0] = g.read32((c.r[gp].w[0] - 32572u));
    g.write32((static_cast<std::uint32_t>(objeto) + 176u), c.f[0]);
    c.f[0] = g.read32((c.r[gp].w[0] - 32572u));
    c.f[0] = fp::ee::sub(c.fcr31, fp2, c.f[0]);
    g.write32((static_cast<std::uint32_t>(objeto) + 180u), c.f[0]);
    c.f[0] = g.read32((c.r[gp].w[0] - 32572u));
    c.f[0] = fp::ee::sub(c.fcr31, fp1, c.f[0]);
    g.cycles(18);
    { g.write32((static_cast<std::uint32_t>(objeto) + 184u), c.f[0]); co_await g.invoke(0x0014C5F0u, 0x0015AEE8u); }
    li(c, v0, g.read32((static_cast<std::uint32_t>(objeto) + 356u)));
    g.write32((static_cast<std::uint32_t>(objeto) + 160u), c.r[v0].w[0]);
    temp9 = g.read32((static_cast<std::uint32_t>(objeto) + 8u));
    temp9 = g.read32((temp9 + 36u));
    g.cycles(6);
    { const std::uint32_t t = temp9; c.r[a0].d[0] = objeto; co_await g.invoke(t, 0x0015AF00u); }
    g.cycles(13);
    { co_return c.r[v0].d[0]; }
}

// FUN_001535B0: a0 = objeto, a1 = arg. Si a1 no es 0 la guarda en objeto+388. Si es 0 escribe 0 en objeto+388, suma 1
// a la media palabra en gp-29124 y: si la palabra en gp-29120 no es 0 y el producto (32 bits, con signo) de las
// palabras en (V+8) y (V+12), con V = esa palabra, es < cvt_w_s(f21*f20), llama FUN_0014D690 (si no, no llama), y si
// la palabra en gp-29120 es 0 reserva 16 bytes con operator_new_00100590 (FUN_0014D940 si no es 0), la guarda en
// gp-29120 y llama FUN_0014D7B0. Despues llama FUN_00274530 (a2 = 5, a3 = 3; v0 en objeto+380), reserva 4 bytes dos
// veces (FUN_00274DD0 y FUN_00274B70 si no es 0; bloques en objeto+360 y +368), llama FUN_00274D60, FUN_00274B80,
// FUN_00274B10, FUN_00274A00 (v0 en objeto+372) y FUN_002749D0 (v0 en objeto+376), reserva 64 bytes (FUN_0014D5C0 si
// no es 0; en objeto+364), llama FUN_0014CFD0, FUN_0014BFF0, sprite_set_depth_0014C5F0 y FUN_0014BBD0, escribe floats
// en objeto+32..+184 y enteros en objeto+392..+404, llama FUN_00274740 112 veces (a2 = indice) y el metodo en offset
// 116 de la tabla (palabra en (palabra en objeto+8)) con a0 = objeto. Retorna el v0 de esa ultima llamada.
Task FUN_001535B0(Guest &g) {
    Cpu &c = *g.c;
    std::uint64_t asm_tmp = c.r[at].d[0];
    std::uint32_t temp9 = c.r[t9].w[0];
    std::uint32_t fp1 = c.f[1];
    std::uint64_t puntero_tabla = c.r[s0].d[0];
    std::uint64_t contador = c.r[s1].d[0];
    std::uint64_t objeto = c.r[s2].d[0];
    std::uint32_t fp20 = c.f[20];
    std::uint32_t fp21 = c.f[21];
    std::uint32_t fp22 = c.f[22];
    std::uint32_t fp23 = c.f[23];
    std::uint32_t fp24 = c.f[24];
    objeto = c.r[a0].d[0];
    fp24 = c.f[12];
    fp23 = c.f[13];
    fp22 = c.f[14];
    fp21 = c.f[15];
    g.cycles(17);
    fp20 = c.f[16];
    // entrada_cuerpo: true = entra al cuerpo con c.f[0] ya convertido (sin el cvt ni el ciclo de la entrada normal)
    bool entrada_cuerpo = false;
    if (c.r[a1].d[0] != 0ull) {
        g.write32((static_cast<std::uint32_t>(objeto) + 388u), c.r[a1].w[0]);
        g.cycles(1);
    } else {
        g.write32((static_cast<std::uint32_t>(objeto) + 388u), 0u);
        c.r[v0].d[0] = g.read16((c.r[gp].w[0] - 29124u));
        li(c, a0, g.read32((c.r[gp].w[0] - 29120u)));
        li(c, v0, c.r[v0].w[0] + 1u);
        g.cycles(6);
        g.write16((c.r[gp].w[0] - 29124u), static_cast<std::uint16_t>(c.r[v0].w[0]));
        if (c.r[a0].d[0] != 0ull) {
            li(c, v0, g.read32((c.r[a0].w[0])));
            li(c, v1, g.read32((c.r[v0].w[0] + 8u)));
            li(c, v0, g.read32((c.r[v0].w[0] + 12u)));
            mmi::mult(c, 0, c.r[v1].w[0], c.r[v0].w[0]);
            c.r[v1].d[0] = c.lo.d[0];
            c.f[0] = fp::ee::mul(c.fcr31, fp21, fp20);
            c.f[0] = fp::cvt_w_s(c.f[0]);
            li(c, v0, c.f[0]);
            asm_tmp = c.r[v1].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
            g.cycles(11);
            if (asm_tmp == 0ull) {
                co_await g.loop(0x001535F8u);
            } else {
                c.f[0] = fp::cvt_w_s(fp21);
                c.r[a3].d[0] = 0ull;
                li(c, a1, c.f[0]);
                c.f[0] = fp::cvt_w_s(fp20);
                li(c, a2, c.f[0]);
                g.cycles(7);
                { li(c, t0, 1u); co_await g.invoke(0x0014D690u, 0x0015382Cu); }
                g.cycles(2);
                c.f[0] = fp::cvt_w_s(fp21);
                co_await g.loop(0x001535FCu);
                entrada_cuerpo = true;
            }
        } else {
            c.f[0] = fp::ee::mul(c.fcr31, fp21, fp20);
            c.f[0] = fp::cvt_w_s(c.f[0]);
            li(c, v0, c.f[0]);
            asm_tmp = c.r[v0].sd[0] < 16384ll ? 1ull : 0ull;
            g.cycles(7);
            if (asm_tmp != 0ull) {
                c.r[v0].sd[0] = static_cast<std::int32_t>(0x43000000u);
                fp21 = c.r[v0].w[0];
                fp20 = fp21;
                g.cycles(4);
            }
            g.cycles(2);
            { li(c, a0, 16u); co_await g.invoke(0x00100590u, 0x00153868u); }
            g.cycles(2);
            puntero_tabla = c.r[v0].d[0];
            if (c.r[v0].d[0] != 0ull) {
                g.cycles(2);
                { c.r[a0].d[0] = puntero_tabla; co_await g.invoke(0x0014D940u, 0x00153878u); }
            }
            c.f[0] = fp::cvt_w_s(fp21);
            c.r[a0].d[0] = puntero_tabla;
            c.r[a3].d[0] = 0ull;
            li(c, t0, 1u);
            li(c, a1, c.f[0]);
            c.f[0] = fp::cvt_w_s(fp20);
            li(c, a2, c.f[0]);
            g.cycles(9);
            { g.write32((c.r[gp].w[0] - 29120u), static_cast<std::uint32_t>(puntero_tabla)); co_await g.invoke(0x0014D7B0u, 0x0015389Cu); }
            g.cycles(2);
            co_await g.loop(0x001535F8u);
        }
    }
    if (!entrada_cuerpo) {
        c.f[0] = fp::cvt_w_s(fp21);
        g.cycles(1);
    }
    li(c, a2, 5u);
    li(c, a0, c.f[0]);
    c.f[0] = fp::cvt_w_s(fp20);
    li(c, a1, c.f[0]);
    g.cycles(6);
    { li(c, a3, 3u); co_await g.invoke(0x00274530u, 0x00153614u); }
    g.write32((static_cast<std::uint32_t>(objeto) + 380u), c.r[v0].w[0]);
    g.cycles(3);
    { li(c, a0, 4u); co_await g.invoke(0x00100590u, 0x00153620u); }
    g.cycles(2);
    puntero_tabla = c.r[v0].d[0];
    if (c.r[v0].d[0] != 0ull) {
        g.cycles(2);
        { c.r[a0].d[0] = puntero_tabla; co_await g.invoke(0x00274DD0u, 0x00153630u); }
    }
    g.write32((static_cast<std::uint32_t>(objeto) + 360u), static_cast<std::uint32_t>(puntero_tabla));
    li(c, a1, g.read32((static_cast<std::uint32_t>(objeto) + 380u)));
    g.cycles(4);
    { li(c, a0, g.read32((static_cast<std::uint32_t>(objeto) + 360u))); co_await g.invoke(0x00274D60u, 0x00153640u); }
    g.cycles(2);
    { li(c, a0, 4u); co_await g.invoke(0x00100590u, 0x00153648u); }
    g.cycles(2);
    puntero_tabla = c.r[v0].d[0];
    if (c.r[v0].d[0] != 0ull) {
        g.cycles(2);
        { c.r[a0].d[0] = puntero_tabla; co_await g.invoke(0x00274B70u, 0x00153658u); }
    }
    g.write32((static_cast<std::uint32_t>(objeto) + 368u), static_cast<std::uint32_t>(puntero_tabla));
    li(c, a0, g.read32((static_cast<std::uint32_t>(objeto) + 360u)));
    g.cycles(4);
    { c.r[a1].d[0] = 0ull; co_await g.invoke(0x00274B80u, 0x00153668u); }
    li(c, a0, g.read32((static_cast<std::uint32_t>(objeto) + 368u)));
    g.cycles(3);
    { c.r[a1].d[0] = c.r[v0].d[0]; co_await g.invoke(0x00274B10u, 0x00153674u); }
    li(c, a0, g.read32((static_cast<std::uint32_t>(objeto) + 368u)));
    g.cycles(3);
    { c.r[a1].d[0] = 0ull; co_await g.invoke(0x00274A00u, 0x00153680u); }
    g.write32((static_cast<std::uint32_t>(objeto) + 372u), c.r[v0].w[0]);
    g.cycles(3);
    { li(c, a0, g.read32((static_cast<std::uint32_t>(objeto) + 368u))); co_await g.invoke(0x002749D0u, 0x0015368Cu); }
    g.write32((static_cast<std::uint32_t>(objeto) + 376u), c.r[v0].w[0]);
    g.cycles(3);
    { li(c, a0, 64u); co_await g.invoke(0x00100590u, 0x00153698u); }
    g.cycles(2);
    puntero_tabla = c.r[v0].d[0];
    if (c.r[v0].d[0] != 0ull) {
        g.cycles(2);
        { c.r[a0].d[0] = puntero_tabla; co_await g.invoke(0x0014D5C0u, 0x001538ACu); }
        g.cycles(2);
        g.write32((static_cast<std::uint32_t>(objeto) + 364u), static_cast<std::uint32_t>(puntero_tabla));
        co_await g.loop(0x001536A4u);
    } else {
        g.write32((static_cast<std::uint32_t>(objeto) + 364u), static_cast<std::uint32_t>(puntero_tabla));
        g.cycles(1);
    }
    li(c, a2, g.read32((static_cast<std::uint32_t>(objeto) + 388u)));
    g.cycles(3);
    if (c.r[a2].d[0] != 0ull) {
        g.cycles(2);
        li(c, a0, g.read32((static_cast<std::uint32_t>(objeto) + 364u)));
    } else {
        li(c, a2, g.read32((c.r[gp].w[0] - 29120u)));
        li(c, a0, g.read32((static_cast<std::uint32_t>(objeto) + 364u)));
        g.cycles(2);
    }
    li(c, a3, 0u - 1u);
    li(c, a1, g.read32((static_cast<std::uint32_t>(objeto) + 380u)));
    g.cycles(4);
    { c.r[t0].d[0] = 0ull; co_await g.invoke(0x0014CFD0u, 0x001536D0u); }
    g.cycles(2);
    { c.r[a0].d[0] = objeto; co_await g.invoke(0x0014BFF0u, 0x001536D8u); }
    li(c, v0, g.read32((static_cast<std::uint32_t>(objeto) + 364u)));
    c.f[12] = fp22;
    c.r[a0].d[0] = objeto;
    g.write32((static_cast<std::uint32_t>(objeto) + 160u), c.r[v0].w[0]);
    g.write32((static_cast<std::uint32_t>(objeto) + 32u), fp24);
    g.cycles(7);
    { g.write32((static_cast<std::uint32_t>(objeto) + 36u), fp23); co_await g.invoke(0x0014C5F0u, 0x001536F4u); }
    g.write32((static_cast<std::uint32_t>(objeto) + 164u), fp21);
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x3F800000u);
    g.write32((static_cast<std::uint32_t>(objeto) + 168u), fp20);
    c.r[a0].d[0] = objeto;
    g.write32((static_cast<std::uint32_t>(objeto) + 172u), 0u);
    fp1 = c.r[v0].w[0];
    g.write32((static_cast<std::uint32_t>(objeto) + 176u), 0u);
    c.f[0] = g.read32((static_cast<std::uint32_t>(objeto) + 164u));
    c.f[0] = fp::ee::sub(c.fcr31, c.f[0], fp1);
    g.write32((static_cast<std::uint32_t>(objeto) + 180u), c.f[0]);
    c.f[0] = g.read32((static_cast<std::uint32_t>(objeto) + 168u));
    c.f[0] = fp::ee::sub(c.fcr31, c.f[0], fp1);
    g.cycles(14);
    { g.write32((static_cast<std::uint32_t>(objeto) + 184u), c.f[0]); co_await g.invoke(0x0014BBD0u, 0x0015372Cu); }
    c.f[0] = g.read32((static_cast<std::uint32_t>(objeto) + 164u));
    puntero_tabla = static_cast<std::uint64_t>(static_cast<std::int32_t>(0x00410000u));
    contador = 0ull;
    puntero_tabla = word(static_cast<std::uint32_t>(puntero_tabla) - 10896u);
    c.f[0] = fp::cvt_w_s(c.f[0]);
    li(c, v0, c.f[0]);
    g.write32((static_cast<std::uint32_t>(objeto) + 392u), c.r[v0].w[0]);
    c.f[0] = g.read32((static_cast<std::uint32_t>(objeto) + 168u));
    c.f[0] = fp::cvt_w_s(c.f[0]);
    li(c, v0, c.f[0]);
    g.write32((static_cast<std::uint32_t>(objeto) + 396u), c.r[v0].w[0]);
    c.f[0] = g.read32((static_cast<std::uint32_t>(objeto) + 180u));
    c.f[0] = fp::cvt_w_s(c.f[0]);
    li(c, v0, c.f[0]);
    li(c, v0, c.r[v0].w[0] + 1u);
    g.write32((static_cast<std::uint32_t>(objeto) + 400u), c.r[v0].w[0]);
    c.f[0] = g.read32((static_cast<std::uint32_t>(objeto) + 184u));
    c.f[0] = fp::cvt_w_s(c.f[0]);
    li(c, v0, c.f[0]);
    li(c, v0, c.r[v0].w[0] + 1u);
    g.write32((static_cast<std::uint32_t>(objeto) + 404u), c.r[v0].w[0]);
    g.cycles(25);
    do {
        li(c, a0, g.read32((static_cast<std::uint32_t>(objeto) + 368u)));
        c.r[a1].d[0] = 0ull;
        li(c, a3, g.read32((static_cast<std::uint32_t>(puntero_tabla))));
        g.cycles(5);
        { c.r[a2].d[0] = contador; co_await g.invoke(0x00274740u, 0x001537A4u); }
        contador = word(static_cast<std::uint32_t>(contador) + 1u);
        c.r[v0].d[0] = static_cast<std::int64_t>(contador) < 112ll ? 1ull : 0ull;
        g.cycles(4);
        puntero_tabla = word(static_cast<std::uint32_t>(puntero_tabla) + 4u);
        if (c.r[v0].d[0] != 0ull) { co_await g.loop(0x00153790u); }
    } while (c.r[v0].d[0] != 0ull);
    temp9 = g.read32((static_cast<std::uint32_t>(objeto) + 8u));
    temp9 = g.read32((temp9 + 116u));
    g.cycles(4);
    { const std::uint32_t t = temp9; c.r[a0].d[0] = objeto; co_await g.invoke(t, 0x001537C4u); }
    g.cycles(2);
    g.cycles(10);
    { co_return c.r[v0].d[0]; }
}

// FUN_0013D460: a0 = objeto, a1 = arg1, a2 = arg2; guarda a3 en la palabra en objeto+0. Llama a FUN_0013E860 con arg1
// (resultado res_a) y por la tabla (destino = palabra en (palabra en res_a)+8), a FUN_0013E100, a FUN_0013E860 con
// objeto (resultado res_b) y a FUN_00319760 con res_a. Segun la palabra en objeto+0 (bits 1048576 y 256) y los
// resultados llama a FUN_00319AB0, FUN_00319730 y FUN_003199F0; con el bit 16 a FUN_00319700 y FUN_00319930; con el
// bit 4096 a FUN_003196D0 y FUN_00319870; llama a FUN_003196B0 y, si devuelve distinto de 0, a FUN_00319790. Si el bit
// 65536 esta puesto escribe 255 en los 12 bytes desde objeto+8, llama a FUN_0013E740 y, recorre i desde 0 hasta el
// primer byte de arg1+8+i igual a 255 (o i = 12); por cada byte distinto de 255 llama a FUN_0032CE00 y copia ese byte
// a objeto+8+i. Termina con tres llamadas por tabla (destinos = palabra en ((palabra en res_a)+8), palabra en
// ((palabra en res_b)+12) y palabra en ((palabra en res_b)+28)), guarda arg1 en la palabra en objeto+4 y retorna el v0
// de la ultima llamada.
Task FUN_0013D460(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t metodo = c.r[t9].w[0];
    std::uint64_t byte_leido = c.r[s0].d[0];
    std::uint64_t indice16 = c.r[s1].d[0];
    std::uint64_t indice = c.r[s2].d[0];
    std::uint64_t res_b = c.r[s3].d[0];
    std::uint64_t res_a = c.r[s4].d[0];
    std::uint64_t objeto = c.r[s5].d[0];
    std::uint64_t arg1 = c.r[s6].d[0];
    std::uint64_t arg2 = c.r[s7].d[0];
    std::uint64_t res_c = c.r[s8].d[0];
    arg2 = c.r[a2].d[0];
    arg1 = c.r[a1].d[0];
    objeto = c.r[a0].d[0];
    g.write32((c.r[a0].w[0]), c.r[a3].w[0]);
    g.cycles(17);
    { c.r[a0].d[0] = arg1; co_await g.invoke(0x0013E860u, 0x0013D4A4u); }
    metodo = g.read32((c.r[v0].w[0]));
    res_a = c.r[v0].d[0];
    c.r[v1].d[0] = g.read16((c.r[v0].w[0] + 28u));
    c.r[a0].d[0] = res_a;
    metodo = g.read32((metodo + 8u));
    g.cycles(7);
    { const std::uint32_t t = metodo; g.write16((c.r[sp].w[0] + 160u), static_cast<std::uint16_t>(c.r[v1].w[0])); co_await g.invoke(t, 0x0013D4C0u); }
    li(c, a1, g.read32((static_cast<std::uint32_t>(objeto))));
    c.r[a3].d[0] = c.r[v0].d[0];
    c.r[a0].d[0] = objeto;
    g.cycles(5);
    { c.r[a2].d[0] = 0ull; co_await g.invoke(0x0013E100u, 0x0013D4D4u); }
    g.cycles(2);
    { c.r[a0].d[0] = objeto; co_await g.invoke(0x0013E860u, 0x0013D4DCu); }
    res_b = c.r[v0].d[0];
    c.r[a0].d[0] = res_a;
    g.cycles(4);
    { c.r[a1].d[0] = 0ull; co_await g.invoke(0x00319760u, 0x0013D4ECu); }
    g.cycles(2);
    // leer_palabra: true si hay que releer la palabra en objeto+0 (y contar 1 ciclo) antes de probar el bit 256
    bool leer_palabra = true;
    if (c.r[v0].d[0] != 0ull) {
        li(c, a0, g.read32((static_cast<std::uint32_t>(objeto))));
        c.r[v1].sd[0] = static_cast<std::int32_t>(0x00100000u);
        c.r[v1].d[0] = c.r[a0].d[0] & c.r[v1].d[0];
        g.cycles(5);
        if (c.r[v1].d[0] == 0ull) {
            c.r[a1].d[0] = c.r[v0].d[0];
            c.r[a0].d[0] = res_b;
            c.r[v0].d[0] = g.read16((c.r[sp].w[0] + 160u));
            li(c, a3, 1u);
            c.r[t0].d[0] = 0ull;
            g.cycles(7);
            { c.r[a2].d[0] = c.r[v0].d[0]; co_await g.invoke(0x00319AB0u, 0x0013D524u); }
            g.cycles(2);
            li(c, v0, g.read32((static_cast<std::uint32_t>(objeto))));
            leer_palabra = false;
        } else {
            c.r[a1].d[0] = c.r[v0].d[0];
            c.r[a0].d[0] = res_b;
            c.r[v0].d[0] = g.read16((c.r[sp].w[0] + 160u));
            li(c, a3, 2u);
            c.r[t0].d[0] = 0ull;
            c.r[v0].d[0] = c.r[v0].d[0];
            g.cycles(8);
            { li(c, a2, c.r[v0].w[0] << 1); co_await g.invoke(0x00319AB0u, 0x0013D54Cu); }
        }
    }
    if (leer_palabra) {
        li(c, v0, g.read32((static_cast<std::uint32_t>(objeto))));
        g.cycles(1);
    }
    c.r[v0].d[0] = c.r[v0].d[0] & 256ull;
    g.cycles(3);
    // leer_palabra: true si hay que releer la palabra en objeto+0 (y contar 1 ciclo) antes de probar el bit 16
    leer_palabra = true;
    if (c.r[v0].d[0] != 0ull) {
        c.r[a0].d[0] = res_a;
        g.cycles(3);
        { c.r[a1].d[0] = 0ull; co_await g.invoke(0x00319730u, 0x0013D714u); }
        g.cycles(2);
        if (c.r[v0].d[0] == 0ull) {
            co_await g.loop(0x0013D55Cu);
        } else {
            li(c, a0, g.read32((static_cast<std::uint32_t>(objeto))));
            c.r[v1].sd[0] = static_cast<std::int32_t>(0x00100000u);
            c.r[v1].d[0] = c.r[a0].d[0] & c.r[v1].d[0];
            g.cycles(5);
            if (c.r[v1].d[0] == 0ull) {
                c.r[a1].d[0] = c.r[v0].d[0];
                c.r[a0].d[0] = res_b;
                c.r[v0].d[0] = g.read16((c.r[sp].w[0] + 160u));
                li(c, a3, 1u);
                c.r[t0].d[0] = 0ull;
                g.cycles(7);
                { c.r[a2].d[0] = c.r[v0].d[0]; co_await g.invoke(0x003199F0u, 0x0013D74Cu); }
                g.cycles(2);
                li(c, v0, g.read32((static_cast<std::uint32_t>(objeto))));
                co_await g.loop(0x0013D560u);
                leer_palabra = false;
            } else {
                c.r[a1].d[0] = c.r[v0].d[0];
                c.r[a0].d[0] = res_b;
                c.r[v0].d[0] = g.read16((c.r[sp].w[0] + 160u));
                li(c, a3, 2u);
                c.r[t0].d[0] = 0ull;
                c.r[v0].d[0] = c.r[v0].d[0];
                g.cycles(8);
                { li(c, a2, c.r[v0].w[0] << 1); co_await g.invoke(0x003199F0u, 0x0013D774u); }
                g.cycles(2);
                co_await g.loop(0x0013D55Cu);
            }
        }
    }
    if (leer_palabra) {
        li(c, v0, g.read32((static_cast<std::uint32_t>(objeto))));
        g.cycles(1);
    }
    c.r[v0].d[0] = c.r[v0].d[0] & 16ull;
    g.cycles(3);
    // leer_palabra: true si hay que releer la palabra en objeto+0 (y contar 1 ciclo) antes de probar el bit 4096
    leer_palabra = true;
    if (c.r[v0].d[0] != 0ull) {
        c.r[a0].d[0] = res_a;
        g.cycles(3);
        { c.r[a1].d[0] = 0ull; co_await g.invoke(0x00319700u, 0x0013D788u); }
        g.cycles(2);
        if (c.r[v0].d[0] == 0ull) {
            co_await g.loop(0x0013D56Cu);
        } else {
            c.r[a1].d[0] = c.r[v0].d[0];
            c.r[a0].d[0] = res_b;
            c.r[v0].d[0] = g.read16((c.r[sp].w[0] + 160u));
            li(c, a3, 1u);
            c.r[t0].d[0] = 0ull;
            g.cycles(7);
            { c.r[a2].d[0] = c.r[v0].d[0]; co_await g.invoke(0x00319930u, 0x0013D7ACu); }
            g.cycles(2);
            li(c, v0, g.read32((static_cast<std::uint32_t>(objeto))));
            co_await g.loop(0x0013D570u);
            leer_palabra = false;
        }
    }
    if (leer_palabra) {
        li(c, v0, g.read32((static_cast<std::uint32_t>(objeto))));
        g.cycles(1);
    }
    c.r[v0].d[0] = c.r[v0].d[0] & 4096ull;
    g.cycles(3);
    if (c.r[v0].d[0] != 0ull) {
        c.r[a0].d[0] = res_a;
        g.cycles(3);
        { c.r[a1].d[0] = 0ull; co_await g.invoke(0x003196D0u, 0x0013D588u); }
        g.cycles(2);
        if (c.r[v0].d[0] != 0ull) {
            c.r[a1].d[0] = c.r[v0].d[0];
            c.r[a0].d[0] = res_b;
            c.r[v0].d[0] = g.read16((c.r[sp].w[0] + 160u));
            li(c, a3, 1u);
            c.r[t0].d[0] = 0ull;
            g.cycles(7);
            { c.r[a2].d[0] = c.r[v0].d[0]; co_await g.invoke(0x00319870u, 0x0013D5ACu); }
        }
    }
    c.r[a0].d[0] = res_a;
    g.cycles(3);
    { c.r[a1].d[0] = 0ull; co_await g.invoke(0x003196B0u, 0x0013D5B8u); }
    g.cycles(2);
    if (c.r[v0].d[0] != 0ull) {
        c.r[a1].d[0] = c.r[v0].d[0];
        c.r[a0].d[0] = res_b;
        c.r[v0].d[0] = g.read16((c.r[sp].w[0] + 160u));
        li(c, a3, 1u);
        c.r[t0].d[0] = 0ull;
        g.cycles(7);
        { c.r[a2].d[0] = c.r[v0].d[0]; co_await g.invoke(0x00319790u, 0x0013D5DCu); }
    }
    li(c, v1, g.read32((static_cast<std::uint32_t>(objeto))));
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x00010000u);
    c.r[v0].d[0] = c.r[v1].d[0] & c.r[v0].d[0];
    g.cycles(5);
    if (c.r[v0].d[0] != 0ull) {
        c.r[v1].d[0] = 0ull;
        li(c, v0, 255u);
        g.cycles(2);
        { bool again;
        do {
            c.r[a1].d[0] = c.r[v1].d[0] & 65535ull;
            li(c, a0, c.r[v1].w[0] + 1u);
            li(c, a1, static_cast<std::uint32_t>(objeto) + c.r[a1].w[0]);
            c.r[a0].d[0] = c.r[a0].d[0] & 65535ull;
            g.write8((c.r[a1].w[0] + 8u), static_cast<std::uint8_t>(c.r[v0].w[0]));
            li(c, a0, static_cast<std::uint32_t>(objeto) + c.r[a0].w[0]);
            g.write8((c.r[a0].w[0] + 8u), static_cast<std::uint8_t>(c.r[v0].w[0]));
            li(c, a0, c.r[v1].w[0] + 2u);
            c.r[a1].d[0] = c.r[a0].d[0] & 65535ull;
            li(c, a0, c.r[v1].w[0] + 3u);
            li(c, a1, static_cast<std::uint32_t>(objeto) + c.r[a1].w[0]);
            c.r[a0].d[0] = c.r[a0].d[0] & 65535ull;
            g.write8((c.r[a1].w[0] + 8u), static_cast<std::uint8_t>(c.r[v0].w[0]));
            li(c, a0, static_cast<std::uint32_t>(objeto) + c.r[a0].w[0]);
            g.write8((c.r[a0].w[0] + 8u), static_cast<std::uint8_t>(c.r[v0].w[0]));
            li(c, a0, c.r[v1].w[0] + 4u);
            c.r[a1].d[0] = c.r[a0].d[0] & 65535ull;
            li(c, a0, c.r[v1].w[0] + 5u);
            li(c, a1, static_cast<std::uint32_t>(objeto) + c.r[a1].w[0]);
            c.r[a0].d[0] = c.r[a0].d[0] & 65535ull;
            li(c, v1, c.r[v1].w[0] + 6u);
            g.write8((c.r[a1].w[0] + 8u), static_cast<std::uint8_t>(c.r[v0].w[0]));
            li(c, a0, static_cast<std::uint32_t>(objeto) + c.r[a0].w[0]);
            g.write8((c.r[a0].w[0] + 8u), static_cast<std::uint8_t>(c.r[v0].w[0]));
            c.r[v1].d[0] = c.r[v1].d[0] & 65535ull;
            c.r[a0].d[0] = c.r[v1].sd[0] < 12ll ? 1ull : 0ull;
            g.cycles(28);
            again = c.r[a0].d[0] != 0ull;
            if (again) { co_await g.loop(0x0013D5F8u); }
        } while (again); }
        g.cycles(2);
        { c.r[a0].d[0] = objeto; co_await g.invoke(0x0013E740u, 0x0013D670u); }
        res_c = c.r[v0].d[0];
        indice = 0ull;
        g.cycles(2);
        { bool seguir;
        do {
            seguir = false;
            indice16 = indice & 65535ull;
            li(c, v0, 255u);
            li(c, v1, static_cast<std::uint32_t>(arg1) + static_cast<std::uint32_t>(indice16));
            byte_leido = g.read8((c.r[v1].w[0] + 8u));
            g.cycles(6);
            if (byte_leido != c.r[v0].d[0]) {
                li(c, v0, static_cast<std::uint32_t>(byte_leido) << 4);
                c.r[a0].d[0] = res_c;
                li(c, v0, c.r[v0].w[0] + static_cast<std::uint32_t>(byte_leido));
                li(c, v0, c.r[v0].w[0] << 4);
                li(c, v0, static_cast<std::uint32_t>(arg2) + c.r[v0].w[0]);
                g.cycles(7);
                { li(c, a1, c.r[v0].w[0] + 64u); co_await g.invoke(0x0032CE00u, 0x0013D6ACu); }
                li(c, v0, static_cast<std::uint32_t>(indice) + 1u);
                li(c, v1, static_cast<std::uint32_t>(objeto) + static_cast<std::uint32_t>(indice16));
                indice = c.r[v0].d[0] & 65535ull;
                c.r[v0].d[0] = static_cast<std::int64_t>(indice) < 12ll ? 1ull : 0ull;
                g.cycles(6);
                { const bool t = c.r[v0].d[0] != 0ull; g.write8((c.r[v1].w[0] + 8u), static_cast<std::uint8_t>(static_cast<std::uint32_t>(byte_leido)));
                    if (t) { co_await g.loop(0x0013D678u); seguir = true; } else { g.cycles(1); } }
            }
        } while (seguir); }
    }
    metodo = g.read32((static_cast<std::uint32_t>(res_a)));
    metodo = g.read32((metodo + 8u));
    g.cycles(4);
    { const std::uint32_t t = metodo; c.r[a0].d[0] = res_a; co_await g.invoke(t, 0x0013D6D8u); }
    metodo = g.read32((static_cast<std::uint32_t>(res_b)));
    c.r[a1].d[0] = c.r[v0].d[0];
    metodo = g.read32((metodo + 12u));
    g.cycles(5);
    { const std::uint32_t t = metodo; c.r[a0].d[0] = res_b; co_await g.invoke(t, 0x0013D6ECu); }
    metodo = g.read32((static_cast<std::uint32_t>(res_b)));
    c.r[a1].d[0] = g.read16((c.r[sp].w[0] + 160u));
    metodo = g.read32((metodo + 28u));
    g.cycles(5);
    { const std::uint32_t t = metodo; c.r[a0].d[0] = res_b; co_await g.invoke(t, 0x0013D700u); }
    g.cycles(2);
    g.write32((static_cast<std::uint32_t>(objeto) + 4u), static_cast<std::uint32_t>(arg1));
    g.cycles(12);
    { co_return c.r[v0].d[0]; }
}

// FUN_0014B1C0: a0 = objeto. Si la palabra en objeto+160 no es 0 guarda en objeto+404 la palabra en (esa palabra)+16.
// Llama a FUN_003527C0: si devuelve 0 convierte a entero (cvt_w_s) las palabras en objeto+36 y +168 multiplicadas por
// 0x3F924925 y las palabras en objeto+32 y +164 sin multiplicar; si no, convierte las cuatro palabras (+36, +168, +32,
// +164) sin multiplicar. Guarda los resultados con st64 en objeto+368 y +376. Llama a FUN_0031D7D0 (a0 = objeto+208,
// a1 = sp+80) y cuatro veces a libm_floorf_0011CF70 con las palabras en objeto+204, +200, +196 y +192 por 128.0 la
// primera (0x43000000) y por 255.0 las demas (conserva los 8 bits bajos del entero). Escribe cuatro bytes en sp+140 a
// sp+143 y llama a FUN_0031D740, FUN_00327A70, FUN_0031D6A0 y FUN_0031D850. Si la palabra en objeto+156 no es 0 llama
// a FUN_0031D5C0 y la pone en 0; luego igual con la palabra en objeto+152 y FUN_0031D610. Retorna el v0 de la ultima
// llamada.
Task FUN_0014B1C0(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t fp1 = c.f[1];
    std::uint32_t fp2 = c.f[2];
    std::uint32_t fp3 = c.f[3];
    std::uint32_t fp4 = c.f[4];
    std::uint64_t conv_196 = c.r[s0].d[0];
    std::uint64_t conv_200 = c.r[s1].d[0];
    std::uint64_t conv_204 = c.r[s2].d[0];
    std::uint64_t objeto = c.r[s3].d[0];
    li(c, v0, g.read32((c.r[a0].w[0] + 160u)));
    g.cycles(9);
    { const bool sin_palabra = c.r[v0].d[0] == 0ull; objeto = c.r[a0].d[0];
        if (!sin_palabra) {
            li(c, v0, g.read32((c.r[v0].w[0] + 16u)));
            g.cycles(3);
            g.write32((static_cast<std::uint32_t>(objeto) + 404u), c.r[v0].w[0]);
        }
    }
    g.cycles(2);
    { co_await g.invoke(0x003527C0u, 0x0014B50Cu); }
    g.cycles(2);
    if (c.r[v0].d[0] == 0ull) {
        co_await g.loop(0x0014B240u);
        fp1 = g.read32((static_cast<std::uint32_t>(objeto) + 36u));
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x3F920000u);
        fp3 = g.read32((static_cast<std::uint32_t>(objeto) + 168u));
        c.r[v0].d[0] = c.r[v0].d[0] | 18725ull;
        fp4 = c.r[v0].w[0];
        c.f[0] = g.read32((static_cast<std::uint32_t>(objeto) + 32u));
        fp2 = g.read32((static_cast<std::uint32_t>(objeto) + 164u));
        fp1 = fp::ee::mul(c.fcr31, fp4, fp1);
        fp3 = fp::ee::mul(c.fcr31, fp4, fp3);
        fp1 = fp::cvt_w_s(fp1);
        fp3 = fp::cvt_w_s(fp3);
        li(c, v1, fp1);
        li(c, v0, fp3);
        c.f[0] = fp::cvt_w_s(c.f[0]);
        g.write32((c.r[sp].w[0] + 100u), c.r[v1].w[0]);
        g.write32((c.r[sp].w[0] + 108u), c.r[v0].w[0]);
        fp2 = fp::cvt_w_s(fp2);
        li(c, v1, c.f[0]);
        li(c, v0, fp2);
        g.write32((c.r[sp].w[0] + 96u), c.r[v1].w[0]);
        g.write32((c.r[sp].w[0] + 104u), c.r[v0].w[0]);
        c.r[v1].d[0] = ld64((c.r[sp].w[0] + 96u));
        c.r[v0].d[0] = ld64((c.r[sp].w[0] + 104u));
        st64((static_cast<std::uint32_t>(objeto) + 368u), c.r[v1].d[0]);
        st64((static_cast<std::uint32_t>(objeto) + 376u), c.r[v0].d[0]);
        g.cycles(25);
    } else {
        g.cycles(2);
        fp1 = g.read32((static_cast<std::uint32_t>(objeto) + 36u));
        co_await g.loop(0x0014B1F0u);
        fp3 = g.read32((static_cast<std::uint32_t>(objeto) + 168u));
        c.f[0] = g.read32((static_cast<std::uint32_t>(objeto) + 32u));
        fp2 = g.read32((static_cast<std::uint32_t>(objeto) + 164u));
        fp1 = fp::cvt_w_s(fp1);
        fp3 = fp::cvt_w_s(fp3);
        li(c, v1, fp1);
        li(c, v0, fp3);
        c.f[0] = fp::cvt_w_s(c.f[0]);
        g.write32((c.r[sp].w[0] + 116u), c.r[v1].w[0]);
        g.write32((c.r[sp].w[0] + 124u), c.r[v0].w[0]);
        fp2 = fp::cvt_w_s(fp2);
        li(c, v1, c.f[0]);
        li(c, v0, fp2);
        g.write32((c.r[sp].w[0] + 112u), c.r[v1].w[0]);
        g.write32((c.r[sp].w[0] + 120u), c.r[v0].w[0]);
        c.r[v1].d[0] = ld64((c.r[sp].w[0] + 112u));
        c.r[v0].d[0] = ld64((c.r[sp].w[0] + 120u));
        st64((static_cast<std::uint32_t>(objeto) + 368u), c.r[v1].d[0]);
        g.cycles(20);
        st64((static_cast<std::uint32_t>(objeto) + 376u), c.r[v0].d[0]);
    }
    fp4 = g.read32((static_cast<std::uint32_t>(objeto) + 176u));
    li(c, a0, static_cast<std::uint32_t>(objeto) + 208u);
    fp3 = g.read32((static_cast<std::uint32_t>(objeto) + 184u));
    li(c, a1, c.r[sp].w[0] + 80u);
    fp2 = g.read32((static_cast<std::uint32_t>(objeto) + 172u));
    fp1 = g.read32((static_cast<std::uint32_t>(objeto) + 180u));
    c.f[0] = fp::cvt_w_s(fp4);
    fp3 = fp::ee::sub(c.fcr31, fp3, fp4);
    fp1 = fp::ee::sub(c.fcr31, fp1, fp2);
    fp3 = fp::cvt_w_s(fp3);
    li(c, v0, fp3);
    fp1 = fp::cvt_w_s(fp1);
    g.write32((c.r[sp].w[0] + 92u), c.r[v0].w[0]);
    li(c, v0, fp1);
    fp1 = fp::cvt_w_s(fp2);
    g.write32((c.r[sp].w[0] + 88u), c.r[v0].w[0]);
    li(c, v1, fp1);
    li(c, v0, c.f[0]);
    g.write32((c.r[sp].w[0] + 80u), c.r[v1].w[0]);
    g.cycles(21);
    { g.write32((c.r[sp].w[0] + 84u), c.r[v0].w[0]); co_await g.invoke(0x0031D7D0u, 0x0014B2F8u); }
    fp1 = g.read32((static_cast<std::uint32_t>(objeto) + 204u));
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x43000000u);
    c.f[0] = c.r[v0].w[0];
    g.cycles(5);
    { c.f[12] = fp::ee::mul(c.fcr31, c.f[0], fp1); co_await g.invoke(0x0011CF70u, 0x0014B30Cu); }
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x4F000000u);
    fp1 = c.r[v0].w[0];
    fpu_compare(c, fp::key(fp1) <= fp::key(c.f[0]));
    g.cycles(6);
    if ((c.fcr31 & kFpuCondition) == 0) {
        c.f[0] = fp::cvt_w_s(c.f[0]);
        li(c, v1, c.f[0]);
        g.cycles(4);
        c.r[v1].d[0] = c.r[v1].d[0] & 255ull;
    } else {
        c.f[0] = fp::ee::sub(c.fcr31, c.f[0], fp1);
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x80000000u);
        c.f[0] = fp::cvt_w_s(c.f[0]);
        li(c, v1, c.f[0]);
        c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
        c.r[v1].d[0] = c.r[v1].d[0] & 255ull;
        g.cycles(7);
    }
    fp1 = g.read32((static_cast<std::uint32_t>(objeto) + 200u));
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x437F0000u);
    c.f[0] = c.r[v0].w[0];
    conv_204 = c.r[v1].d[0] & 255ull;
    g.cycles(6);
    { c.f[12] = fp::ee::mul(c.fcr31, c.f[0], fp1); co_await g.invoke(0x0011CF70u, 0x0014B368u); }
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x4F000000u);
    fp1 = c.r[v0].w[0];
    fpu_compare(c, fp::key(fp1) <= fp::key(c.f[0]));
    g.cycles(6);
    if ((c.fcr31 & kFpuCondition) == 0) {
        c.f[0] = fp::cvt_w_s(c.f[0]);
        li(c, v1, c.f[0]);
        g.cycles(4);
        c.r[v1].d[0] = c.r[v1].d[0] & 255ull;
    } else {
        c.f[0] = fp::ee::sub(c.fcr31, c.f[0], fp1);
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x80000000u);
        c.f[0] = fp::cvt_w_s(c.f[0]);
        li(c, v1, c.f[0]);
        c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
        c.r[v1].d[0] = c.r[v1].d[0] & 255ull;
        g.cycles(7);
    }
    fp1 = g.read32((static_cast<std::uint32_t>(objeto) + 196u));
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x437F0000u);
    c.f[0] = c.r[v0].w[0];
    conv_200 = c.r[v1].d[0] & 255ull;
    g.cycles(6);
    { c.f[12] = fp::ee::mul(c.fcr31, c.f[0], fp1); co_await g.invoke(0x0011CF70u, 0x0014B3C4u); }
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x4F000000u);
    fp1 = c.r[v0].w[0];
    fpu_compare(c, fp::key(fp1) <= fp::key(c.f[0]));
    g.cycles(6);
    if ((c.fcr31 & kFpuCondition) == 0) {
        c.f[0] = fp::cvt_w_s(c.f[0]);
        li(c, v1, c.f[0]);
        g.cycles(4);
        c.r[v1].d[0] = c.r[v1].d[0] & 255ull;
    } else {
        c.f[0] = fp::ee::sub(c.fcr31, c.f[0], fp1);
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x80000000u);
        c.f[0] = fp::cvt_w_s(c.f[0]);
        li(c, v1, c.f[0]);
        c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
        c.r[v1].d[0] = c.r[v1].d[0] & 255ull;
        g.cycles(7);
    }
    fp1 = g.read32((static_cast<std::uint32_t>(objeto) + 192u));
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x437F0000u);
    c.f[0] = c.r[v0].w[0];
    conv_196 = c.r[v1].d[0] & 255ull;
    g.cycles(6);
    { c.f[12] = fp::ee::mul(c.fcr31, c.f[0], fp1); co_await g.invoke(0x0011CF70u, 0x0014B420u); }
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x4F000000u);
    fp1 = c.r[v0].w[0];
    fpu_compare(c, fp::key(fp1) <= fp::key(c.f[0]));
    g.cycles(6);
    if ((c.fcr31 & kFpuCondition) == 0) {
        c.f[0] = fp::cvt_w_s(c.f[0]);
        li(c, v1, c.f[0]);
        g.cycles(4);
        c.r[v1].d[0] = c.r[v1].d[0] & 255ull;
    } else {
        c.f[0] = fp::ee::sub(c.fcr31, c.f[0], fp1);
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x80000000u);
        c.f[0] = fp::cvt_w_s(c.f[0]);
        li(c, v1, c.f[0]);
        c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
        c.r[v1].d[0] = c.r[v1].d[0] & 255ull;
        g.cycles(7);
    }
    c.r[v1].d[0] = c.r[v1].d[0] & 255ull;
    c.r[v0].d[0] = conv_196 & 255ull;
    li(c, v1, static_cast<std::uint32_t>(static_cast<std::int32_t>(c.r[v1].w[0]) >> 1));
    li(c, v0, static_cast<std::uint32_t>(static_cast<std::int32_t>(c.r[v0].w[0]) >> 1));
    c.r[v1].d[0] = c.r[v1].d[0] & 255ull;
    c.r[v0].d[0] = c.r[v0].d[0] & 255ull;
    li(c, a0, c.r[v1].w[0] + 1u);
    li(c, a1, c.r[sp].w[0] + 140u);
    li(c, v1, c.r[v0].w[0] + 1u);
    g.write8((c.r[sp].w[0] + 140u), static_cast<std::uint8_t>(c.r[a0].w[0]));
    c.r[v0].d[0] = conv_200 & 255ull;
    g.write8((c.r[sp].w[0] + 141u), static_cast<std::uint8_t>(c.r[v1].w[0]));
    li(c, v0, static_cast<std::uint32_t>(static_cast<std::int32_t>(c.r[v0].w[0]) >> 1));
    li(c, a0, static_cast<std::uint32_t>(objeto) + 208u);
    c.r[v0].d[0] = c.r[v0].d[0] & 255ull;
    g.write8((c.r[sp].w[0] + 143u), static_cast<std::uint8_t>(static_cast<std::uint32_t>(conv_204)));
    li(c, v0, c.r[v0].w[0] + 1u);
    g.cycles(19);
    { g.write8((c.r[sp].w[0] + 142u), static_cast<std::uint8_t>(c.r[v0].w[0])); co_await g.invoke(0x0031D740u, 0x0014B4B0u); }
    c.r[a1].d[0] = conv_204 & 255ull;
    li(c, a0, static_cast<std::uint32_t>(objeto) + 48u);
    c.r[a2].d[0] = 0ull;
    g.cycles(5);
    { c.r[a3].d[0] = c.r[a1].d[0]; co_await g.invoke(0x00327A70u, 0x0014B4C4u); }
    c.f[0] = g.read32((static_cast<std::uint32_t>(objeto) + 40u));
    c.f[0] = fp::cvt_w_s(c.f[0]);
    li(c, a1, c.f[0]);
    g.cycles(5);
    { li(c, a0, static_cast<std::uint32_t>(objeto) + 208u); co_await g.invoke(0x0031D6A0u, 0x0014B4D8u); }
    c.f[12] = g.read32((static_cast<std::uint32_t>(objeto) + 416u));
    g.cycles(3);
    { li(c, a0, static_cast<std::uint32_t>(objeto) + 208u); co_await g.invoke(0x0031D850u, 0x0014B4E4u); }
    li(c, a1, g.read32((static_cast<std::uint32_t>(objeto) + 156u)));
    g.cycles(3);
    if (c.r[a1].d[0] != 0ull) {
        g.cycles(2);
        { li(c, a0, static_cast<std::uint32_t>(objeto) + 208u); co_await g.invoke(0x0031D5C0u, 0x0014B524u); }
        g.cycles(2);
        g.write32((static_cast<std::uint32_t>(objeto) + 156u), 0u);
        co_await g.loop(0x0014B4F0u);
    }
    li(c, a1, g.read32((static_cast<std::uint32_t>(objeto) + 152u)));
    g.cycles(3);
    if (c.r[a1].d[0] != 0ull) {
        g.cycles(2);
        { li(c, a0, static_cast<std::uint32_t>(objeto) + 208u); co_await g.invoke(0x0031D610u, 0x0014B534u); }
        g.cycles(2);
        g.write32((static_cast<std::uint32_t>(objeto) + 152u), 0u);
        co_await g.loop(0x0014B4FCu);
    }
    g.cycles(2);
    g.cycles(6);
    { co_return c.r[v0].d[0]; }
}

// FUN_0014BBD0: a0 = objeto. Llama libm_floorf_0011CF70 con 0x43000000 * (palabra en objeto+204) y guarda el byte
// convertido (conv204). Si la palabra en objeto+160 no es 0, escribe en objeto+320 la palabra en (esa palabra)+16 y
// llama FUN_00327A70 (a0 = objeto+48, a2 = 0; a1 = 0 y a3 = conv204 si la palabra en (palabra en objeto+160)+44 es 2;
// si no a1 = a3 = conv204). Llama FUN_003527C0; con v0 = 0 o no, calcula con 0x41800000 los enteros que escribe en
// objeto+336 y objeto+344 (via sp+96..124). Luego llama FUN_0031DDF0 (a1 = sp+80), tres veces libm_floorf_0011CF70
// (0x437F0000 * palabras en objeto+200, +196 y +192, bytes conv200, conv196 y el ultimo), FUN_0031DD70 (a1 = sp+140) y
// FUN_0031DD10 (a0 = objeto+208). Si la palabra en objeto+156 no es 0 llama FUN_0031DC50 y escribe 0 en objeto+156;
// luego igual con objeto+152 y FUN_0031DCA0. Retorna el v0 de la ultima llamada.
Task FUN_0014BBD0(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t fp1 = c.f[1];
    std::uint32_t fp2 = c.f[2];
    std::uint32_t fp3 = c.f[3];
    std::uint32_t fp4 = c.f[4];
    std::uint32_t fp5 = c.f[5];
    std::uint64_t conv196 = c.r[s0].d[0];
    std::uint64_t conv200 = c.r[s1].d[0];
    std::uint64_t conv204 = c.r[s2].d[0];
    std::uint64_t objeto = c.r[s3].d[0];
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x43000000u);
    c.f[0] = c.r[v0].w[0];
    objeto = c.r[a0].d[0];
    fp1 = g.read32((c.r[a0].w[0] + 204u));
    g.cycles(12);
    { c.f[12] = fp::ee::mul(c.fcr31, c.f[0], fp1); co_await g.invoke(0x0011CF70u, 0x0014BC00u); }
    FUN_0014BBD0_a_byte(g, c);
    li(c, v0, g.read32((static_cast<std::uint32_t>(objeto) + 160u)));
    g.cycles(3);
    conv204 = c.r[v1].d[0] & 255ull;
    if (c.r[v0].d[0] != 0ull) {
        li(c, v1, g.read32((c.r[v0].w[0] + 16u)));
        g.write32((static_cast<std::uint32_t>(objeto) + 320u), c.r[v1].w[0]);
        li(c, v0, 2u);
        li(c, v1, g.read32((static_cast<std::uint32_t>(objeto) + 160u)));
        li(c, v1, g.read32((c.r[v1].w[0] + 44u)));
        g.cycles(7);
        if (c.r[v1].d[0] == c.r[v0].d[0]) {
            c.r[a3].d[0] = conv204 & 255ull;
            li(c, a0, static_cast<std::uint32_t>(objeto) + 48u);
            c.r[a1].d[0] = 0ull;
            g.cycles(5);
            { c.r[a2].d[0] = 0ull; co_await g.invoke(0x00327A70u, 0x0014BC80u); }
            g.cycles(2);
        } else {
            c.r[a1].d[0] = conv204 & 255ull;
            li(c, a0, static_cast<std::uint32_t>(objeto) + 48u);
            c.r[a2].d[0] = 0ull;
            g.cycles(5);
            { c.r[a3].d[0] = c.r[a1].d[0]; co_await g.invoke(0x00327A70u, 0x0014BC9Cu); }
            g.cycles(2);
        }
    }
    g.cycles(2);
    { co_await g.invoke(0x003527C0u, 0x0014BFA8u); }
    g.cycles(2);
    if (c.r[v0].d[0] == 0ull) {
        co_await g.loop(0x0014BD0Cu);
        c.f[0] = g.read32((static_cast<std::uint32_t>(objeto) + 36u));
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x3F920000u);
        c.r[v1].d[0] = c.r[v0].d[0] | 18725ull;
        fp4 = c.r[v1].w[0];
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x41800000u);
        fp2 = g.read32((static_cast<std::uint32_t>(objeto) + 168u));
        fp3 = c.r[v0].w[0];
        fp1 = g.read32((static_cast<std::uint32_t>(objeto) + 164u));
        c.f[0] = fp::ee::mul(c.fcr31, fp4, c.f[0]);
        c.f[0] = fp::ee::mul(c.fcr31, fp3, c.f[0]);
        c.f[0] = fp::cvt_w_s(c.f[0]);
        li(c, v1, c.f[0]);
        fp2 = fp::ee::mul(c.fcr31, fp4, fp2);
        g.write32((c.r[sp].w[0] + 100u), c.r[v1].w[0]);
        c.f[0] = g.read32((static_cast<std::uint32_t>(objeto) + 32u));
        fp2 = fp::ee::mul(c.fcr31, fp3, fp2);
        c.f[0] = fp::ee::mul(c.fcr31, fp3, c.f[0]);
        fp1 = fp::ee::mul(c.fcr31, fp3, fp1);
        fp2 = fp::cvt_w_s(fp2);
        c.f[0] = fp::cvt_w_s(c.f[0]);
        li(c, v0, fp2);
        li(c, v1, c.f[0]);
        fp1 = fp::cvt_w_s(fp1);
        g.write32((c.r[sp].w[0] + 108u), c.r[v0].w[0]);
        g.write32((c.r[sp].w[0] + 96u), c.r[v1].w[0]);
        c.r[v1].d[0] = ld64((c.r[sp].w[0] + 96u));
        li(c, v0, fp1);
        g.write32((c.r[sp].w[0] + 104u), c.r[v0].w[0]);
        c.r[v0].d[0] = ld64((c.r[sp].w[0] + 104u));
        st64((static_cast<std::uint32_t>(objeto) + 336u), c.r[v1].d[0]);
        st64((static_cast<std::uint32_t>(objeto) + 344u), c.r[v0].d[0]);
        g.cycles(32);
    } else {
        g.cycles(2);
        fp1 = g.read32((static_cast<std::uint32_t>(objeto) + 36u));
        co_await g.loop(0x0014BCA4u);
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x41800000u);
        fp3 = g.read32((static_cast<std::uint32_t>(objeto) + 168u));
        fp4 = c.r[v0].w[0];
        c.f[0] = g.read32((static_cast<std::uint32_t>(objeto) + 32u));
        fp2 = g.read32((static_cast<std::uint32_t>(objeto) + 164u));
        fp1 = fp::ee::mul(c.fcr31, fp4, fp1);
        fp3 = fp::ee::mul(c.fcr31, fp4, fp3);
        c.f[0] = fp::ee::mul(c.fcr31, fp4, c.f[0]);
        fp2 = fp::ee::mul(c.fcr31, fp4, fp2);
        fp1 = fp::cvt_w_s(fp1);
        fp3 = fp::cvt_w_s(fp3);
        li(c, v1, fp1);
        li(c, v0, fp3);
        c.f[0] = fp::cvt_w_s(c.f[0]);
        g.write32((c.r[sp].w[0] + 116u), c.r[v1].w[0]);
        g.write32((c.r[sp].w[0] + 124u), c.r[v0].w[0]);
        fp2 = fp::cvt_w_s(fp2);
        li(c, v1, c.f[0]);
        li(c, v0, fp2);
        g.write32((c.r[sp].w[0] + 112u), c.r[v1].w[0]);
        g.write32((c.r[sp].w[0] + 120u), c.r[v0].w[0]);
        c.r[v1].d[0] = ld64((c.r[sp].w[0] + 112u));
        c.r[v0].d[0] = ld64((c.r[sp].w[0] + 120u));
        st64((static_cast<std::uint32_t>(objeto) + 336u), c.r[v1].d[0]);
        g.cycles(26);
        st64((static_cast<std::uint32_t>(objeto) + 344u), c.r[v0].d[0]);
    }
    fp5 = g.read32((static_cast<std::uint32_t>(objeto) + 176u));
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x41800000u);
    fp2 = g.read32((static_cast<std::uint32_t>(objeto) + 184u));
    c.r[v1].d[0] = g.read8((static_cast<std::uint32_t>(objeto) + 352u));
    fp4 = c.r[v0].w[0];
    li(c, a0, static_cast<std::uint32_t>(objeto) + 208u);
    fp3 = g.read32((static_cast<std::uint32_t>(objeto) + 172u));
    li(c, a1, c.r[sp].w[0] + 80u);
    fp1 = g.read32((static_cast<std::uint32_t>(objeto) + 180u));
    c.f[0] = fp::ee::mul(c.fcr31, fp4, fp5);
    fp2 = fp::ee::sub(c.fcr31, fp2, fp5);
    fp2 = fp::ee::mul(c.fcr31, fp4, fp2);
    fp2 = fp::cvt_w_s(fp2);
    li(c, v0, fp2);
    fp1 = fp::ee::sub(c.fcr31, fp1, fp3);
    li(c, v0, c.r[v0].w[0] - c.r[v1].w[0]);
    g.write32((c.r[sp].w[0] + 92u), c.r[v0].w[0]);
    fp2 = fp::ee::mul(c.fcr31, fp4, fp1);
    fp1 = fp::ee::mul(c.fcr31, fp4, fp3);
    fp2 = fp::cvt_w_s(fp2);
    li(c, v0, fp2);
    fp1 = fp::cvt_w_s(fp1);
    li(c, v0, c.r[v0].w[0] - c.r[v1].w[0]);
    g.write32((c.r[sp].w[0] + 88u), c.r[v0].w[0]);
    li(c, v0, fp1);
    c.f[0] = fp::cvt_w_s(c.f[0]);
    li(c, v0, c.r[v1].w[0] + c.r[v0].w[0]);
    g.write32((c.r[sp].w[0] + 80u), c.r[v0].w[0]);
    li(c, v0, c.f[0]);
    li(c, v0, c.r[v1].w[0] + c.r[v0].w[0]);
    g.cycles(33);
    { g.write32((c.r[sp].w[0] + 84u), c.r[v0].w[0]); co_await g.invoke(0x0031DDF0u, 0x0014BE10u); }
    fp1 = g.read32((static_cast<std::uint32_t>(objeto) + 200u));
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x437F0000u);
    c.f[0] = c.r[v0].w[0];
    g.cycles(5);
    { c.f[12] = fp::ee::mul(c.fcr31, c.f[0], fp1); co_await g.invoke(0x0011CF70u, 0x0014BE24u); }
    FUN_0014BBD0_a_byte(g, c);
    fp1 = g.read32((static_cast<std::uint32_t>(objeto) + 196u));
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x437F0000u);
    c.f[0] = c.r[v0].w[0];
    conv200 = c.r[v1].d[0] & 255ull;
    g.cycles(6);
    { c.f[12] = fp::ee::mul(c.fcr31, c.f[0], fp1); co_await g.invoke(0x0011CF70u, 0x0014BE80u); }
    FUN_0014BBD0_a_byte(g, c);
    fp1 = g.read32((static_cast<std::uint32_t>(objeto) + 192u));
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x437F0000u);
    c.f[0] = c.r[v0].w[0];
    conv196 = c.r[v1].d[0] & 255ull;
    g.cycles(6);
    { c.f[12] = fp::ee::mul(c.fcr31, c.f[0], fp1); co_await g.invoke(0x0011CF70u, 0x0014BEDCu); }
    FUN_0014BBD0_a_byte(g, c);
    c.r[v0].d[0] = c.r[v1].d[0] & 255ull;
    li(c, a0, static_cast<std::uint32_t>(objeto) + 208u);
    li(c, v1, static_cast<std::uint32_t>(static_cast<std::int32_t>(c.r[v0].w[0]) >> 1));
    li(c, a1, c.r[sp].w[0] + 140u);
    c.r[v0].d[0] = conv196 & 255ull;
    c.r[v1].d[0] = c.r[v1].d[0] & 255ull;
    li(c, v0, static_cast<std::uint32_t>(static_cast<std::int32_t>(c.r[v0].w[0]) >> 1));
    li(c, v1, c.r[v1].w[0] + 1u);
    c.r[v0].d[0] = c.r[v0].d[0] & 255ull;
    g.write8((c.r[sp].w[0] + 140u), static_cast<std::uint8_t>(c.r[v1].w[0]));
    li(c, v0, c.r[v0].w[0] + 1u);
    g.write8((c.r[sp].w[0] + 143u), static_cast<std::uint8_t>(static_cast<std::uint32_t>(conv204)));
    g.write8((c.r[sp].w[0] + 141u), static_cast<std::uint8_t>(c.r[v0].w[0]));
    c.r[v0].d[0] = conv200 & 255ull;
    li(c, v0, static_cast<std::uint32_t>(static_cast<std::int32_t>(c.r[v0].w[0]) >> 1));
    c.r[v0].d[0] = c.r[v0].d[0] & 255ull;
    li(c, v0, c.r[v0].w[0] + 1u);
    g.cycles(19);
    { g.write8((c.r[sp].w[0] + 142u), static_cast<std::uint8_t>(c.r[v0].w[0])); co_await g.invoke(0x0031DD70u, 0x0014BF6Cu); }
    c.f[0] = g.read32((static_cast<std::uint32_t>(objeto) + 40u));
    c.f[0] = fp::cvt_w_s(c.f[0]);
    li(c, a1, c.f[0]);
    g.cycles(5);
    { li(c, a0, static_cast<std::uint32_t>(objeto) + 208u); co_await g.invoke(0x0031DD10u, 0x0014BF80u); }
    li(c, a1, g.read32((static_cast<std::uint32_t>(objeto) + 156u)));
    g.cycles(3);
    if (c.r[a1].d[0] != 0ull) {
        g.cycles(2);
        { li(c, a0, static_cast<std::uint32_t>(objeto) + 208u); co_await g.invoke(0x0031DC50u, 0x0014BFC0u); }
        g.cycles(2);
        g.write32((static_cast<std::uint32_t>(objeto) + 156u), 0u);
        co_await g.loop(0x0014BF8Cu);
    }
    li(c, a1, g.read32((static_cast<std::uint32_t>(objeto) + 152u)));
    g.cycles(3);
    if (c.r[a1].d[0] != 0ull) {
        g.cycles(2);
        { li(c, a0, static_cast<std::uint32_t>(objeto) + 208u); co_await g.invoke(0x0031DCA0u, 0x0014BFD0u); }
        g.cycles(2);
        g.write32((static_cast<std::uint32_t>(objeto) + 152u), 0u);
        co_await g.loop(0x0014BF98u);
    }
    g.cycles(2);
    g.cycles(6);
    { co_return c.r[v0].d[0]; }
}

// FUN_001518F0: a0 = objeto. Lee los 16 bits de objeto+48 y los enmascara con 39; segun el resultado (4, 2, 1, 32 u
// otro valor) llama a FUN_00327AB0 (a0 = objeto+144), FUN_00327E60, FUN_00327E20 y FUN_00327DF0 (a0 = objeto+240) con
// argumentos distintos por rama. Si la palabra en objeto+56 no es 0 y el valor de 16 bits en objeto+52 es mayor que 0,
// llama a FUN_0013E9E0 una vez por indice 0..(valor en objeto+52)-1 (do-while sobre el indice); en la rama de 4 el
// bucle no suma los 2 ciclos finales. Despues, si el bit 256 de los 16 bits en objeto+48 esta activo llama a
// FUN_00327AB0 (a0 = objeto+144); si el bit 128 esta activo llama a FUN_00327E60, FUN_00327E20 y FUN_00327DF0
// (a0 = objeto+240); si la palabra en objeto+56 no es 0 repite el bucle de FUN_0013E9E0 (a2 = 128). Termina
// llamando por la direccion en la palabra en (P+12), con P = palabra en objeto+152, con a0 = objeto+144 y luego por
// la de P = palabra en objeto+248 con a0 = objeto+240. Retorna el v0 de la ultima llamada.
Task FUN_001518F0(Guest &g) {
    Cpu &c = *g.c;
    std::uint64_t en_rango = c.r[at].d[0];
    std::uint32_t metodo = c.r[t9].w[0];
    std::uint64_t objeto = c.r[s0].d[0];
    std::uint64_t indice = c.r[s1].d[0];
    // Parametros del bucle de FUN_0013E9E0 que cada rama deja preparados: a1, direccion de retorno de la llamada,
    // direccion del salto hacia atras y si el bucle suma 2 ciclos al terminar.
    std::uint32_t bucle_a1 = 0;
    std::uint32_t bucle_ret = 0;
    std::uint32_t bucle_cabeza = 0;
    bool bucle_ciclos_finales = true;

    li(c, v0, 4u);
    c.r[v1].d[0] = g.read16((c.r[a0].w[0] + 48u));
    c.r[v1].d[0] = c.r[v1].d[0] & 39ull;
    g.cycles(9);
    const bool es_4 = c.r[v1].d[0] == c.r[v0].d[0];
    objeto = c.r[a0].d[0];
    const std::uint32_t obj = static_cast<std::uint32_t>(objeto);
    if (!es_4) {
        li(c, a2, 2u);
        g.cycles(3);
        if (c.r[v1].d[0] != c.r[a2].d[0]) {
            li(c, t0, 1u);
            g.cycles(3);
            if (c.r[v1].d[0] != c.r[t0].d[0]) {
                li(c, v0, 32u);
                g.cycles(3);
                if (c.r[v1].d[0] != c.r[v0].d[0]) {
                    // Valor distinto de 4, 2, 1 y 32.
                    g.cycles(2);
                    li(c, a0, obj + 144u);
                    c.r[a1].d[0] = 0ull;
                    c.r[a2].d[0] = c.r[t0].d[0];
                    c.r[a3].d[0] = 0ull;
                    g.cycles(5);
                    c.r[t1].d[0] = 0ull;
                    co_await g.invoke(0x00327AB0u, 0x00151A04u);
                    li(c, a0, obj + 240u);
                    li(c, a1, 1u);
                    li(c, a2, 7u);
                    c.r[a3].d[0] = 0ull;
                    g.cycles(6);
                    c.r[t0].d[0] = 0ull;
                    co_await g.invoke(0x00327E60u, 0x00151A1Cu);
                    li(c, a0, obj + 240u);
                    c.r[a1].d[0] = 0ull;
                    g.cycles(4);
                    c.r[a2].d[0] = 0ull;
                    co_await g.invoke(0x00327E20u, 0x00151A2Cu);
                    li(c, a0, obj + 240u);
                    li(c, a1, 1u);
                    g.cycles(4);
                    li(c, a2, 2u);
                    co_await g.invoke(0x00327DF0u, 0x00151A3Cu);
                    bucle_a1 = 0u;
                    bucle_ret = 0x00151A7Cu;
                    bucle_cabeza = 0x00151A58u;
                } else {
                    // Valor 32.
                    li(c, a0, obj + 144u);
                    c.r[a1].d[0] = c.r[a2].d[0];
                    c.r[a3].d[0] = 0ull;
                    c.r[t0].d[0] = 0ull;
                    g.cycles(6);
                    c.r[t1].d[0] = 0ull;
                    co_await g.invoke(0x00327AB0u, 0x00151958u);
                    li(c, a0, obj + 240u);
                    c.r[a1].d[0] = 0ull;
                    c.r[a2].d[0] = 0ull;
                    c.r[a3].d[0] = 0ull;
                    g.cycles(6);
                    c.r[t0].d[0] = 0ull;
                    co_await g.invoke(0x00327E60u, 0x00151970u);
                    li(c, a0, obj + 240u);
                    c.r[a1].d[0] = 0ull;
                    g.cycles(4);
                    c.r[a2].d[0] = 0ull;
                    co_await g.invoke(0x00327E20u, 0x00151980u);
                    li(c, a0, obj + 240u);
                    li(c, a1, 1u);
                    g.cycles(4);
                    li(c, a2, 2u);
                    co_await g.invoke(0x00327DF0u, 0x00151990u);
                    bucle_a1 = 1u;
                    bucle_ret = 0x001519D0u;
                    bucle_cabeza = 0x001519ACu;
                }
            } else {
                // Valor 1.
                li(c, a0, obj + 144u);
                c.r[a1].d[0] = 0ull;
                c.r[a3].d[0] = 0ull;
                g.cycles(5);
                c.r[t1].d[0] = 0ull;
                co_await g.invoke(0x00327AB0u, 0x00151AB0u);
                li(c, a1, 1u);
                li(c, a0, obj + 240u);
                c.r[a2].d[0] = 0ull;
                li(c, a3, 127u);
                g.cycles(6);
                c.r[t0].d[0] = c.r[a1].d[0];
                co_await g.invoke(0x00327E60u, 0x00151AC8u);
                li(c, a0, obj + 240u);
                c.r[a1].d[0] = 0ull;
                g.cycles(4);
                c.r[a2].d[0] = 0ull;
                co_await g.invoke(0x00327E20u, 0x00151AD8u);
                li(c, a0, obj + 240u);
                li(c, a1, 1u);
                g.cycles(4);
                li(c, a2, 2u);
                co_await g.invoke(0x00327DF0u, 0x00151AE8u);
                bucle_a1 = 1u;
                bucle_ret = 0x00151B28u;
                bucle_cabeza = 0x00151B04u;
            }
        } else {
            // Valor 2.
            c.r[a1].d[0] = c.r[a2].d[0];
            li(c, a0, obj + 144u);
            c.r[a2].d[0] = 0ull;
            c.r[a3].d[0] = 0ull;
            li(c, t0, 1u);
            g.cycles(7);
            c.r[t1].d[0] = 0ull;
            co_await g.invoke(0x00327AB0u, 0x00151B64u);
            li(c, a1, 1u);
            li(c, a0, obj + 240u);
            c.r[a2].d[0] = 0ull;
            li(c, a3, 127u);
            g.cycles(6);
            c.r[t0].d[0] = c.r[a1].d[0];
            co_await g.invoke(0x00327E60u, 0x00151B7Cu);
            li(c, a0, obj + 240u);
            c.r[a1].d[0] = 0ull;
            g.cycles(4);
            c.r[a2].d[0] = 0ull;
            co_await g.invoke(0x00327E20u, 0x00151B8Cu);
            li(c, a0, obj + 240u);
            li(c, a1, 1u);
            g.cycles(4);
            li(c, a2, 2u);
            co_await g.invoke(0x00327DF0u, 0x00151B9Cu);
            bucle_a1 = 1u;
            bucle_ret = 0x00151BDCu;
            bucle_cabeza = 0x00151BB8u;
        }
    } else {
        // Valor 4.
        li(c, a2, 1u);
        g.cycles(1);
        li(c, a0, obj + 144u);
        c.r[a1].d[0] = 0ull;
        c.r[a3].d[0] = 0ull;
        c.r[t0].d[0] = c.r[a2].d[0];
        g.cycles(6);
        c.r[t1].d[0] = 0ull;
        co_await g.invoke(0x00327AB0u, 0x00151C18u);
        li(c, a1, 1u);
        li(c, a0, obj + 240u);
        li(c, a2, 5u);
        li(c, a3, 120u);
        g.cycles(6);
        c.r[t0].d[0] = c.r[a1].d[0];
        co_await g.invoke(0x00327E60u, 0x00151C30u);
        li(c, a0, obj + 240u);
        c.r[a1].d[0] = 0ull;
        g.cycles(4);
        c.r[a2].d[0] = 0ull;
        co_await g.invoke(0x00327E20u, 0x00151C40u);
        li(c, a0, obj + 240u);
        li(c, a1, 1u);
        g.cycles(4);
        li(c, a2, 2u);
        co_await g.invoke(0x00327DF0u, 0x00151C50u);
        bucle_a1 = 1u;
        bucle_ret = 0x00151C90u;
        bucle_cabeza = 0x00151C6Cu;
        bucle_ciclos_finales = false;
    }

    // Si la palabra en objeto+56 no es 0 y el valor de 16 bits en objeto+52 es mayor que 0, llama a FUN_0013E9E0 por
    // cada indice.
    li(c, v0, g.read32(obj + 56u));
    g.cycles(3);
    if (c.r[v0].d[0] != 0ull) {
        c.r[v0].d[0] = g.read16(obj + 52u);
        en_rango = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
        g.cycles(4);
        indice = 0ull;
        if (en_rango != 0ull) {
            bool otra_vez;
            do {
                li(c, v0, g.read32(obj + 56u));
                c.r[a0].d[0] = indice & 65535ull;
                li(c, v1, c.r[a0].w[0] << 3);
                li(c, a1, bucle_a1);
                li(c, v1, c.r[v1].w[0] - c.r[a0].w[0]);
                li(c, a2, 64u);
                li(c, v1, c.r[v1].w[0] << 2);
                g.cycles(9);
                li(c, a0, c.r[v0].w[0] + c.r[v1].w[0]);
                co_await g.invoke(0x0013E9E0u, bucle_ret);
                c.r[v0].d[0] = g.read16(obj + 52u);
                li(c, v1, static_cast<std::uint32_t>(indice) + 1u);
                indice = c.r[v1].d[0] & 65535ull;
                c.r[v0].d[0] = static_cast<std::int64_t>(indice) < c.r[v0].sd[0] ? 1ull : 0ull;
                g.cycles(6);
                otra_vez = c.r[v0].d[0] != 0ull;
                if (otra_vez) { co_await g.loop(bucle_cabeza); }
            } while (otra_vez);
            if (bucle_ciclos_finales) g.cycles(2);
        }
    }

    // Bit 256 de los 16 bits en objeto+48: llama a FUN_00327AB0.
    c.r[v0].d[0] = g.read16(obj + 48u);
    c.r[v0].d[0] = c.r[v0].d[0] & 256ull;
    g.cycles(4);
    if (c.r[v0].d[0] != 0ull) {
        li(c, a2, 1u);
        li(c, a0, obj + 144u);
        c.r[a1].d[0] = 0ull;
        c.r[t1].d[0] = 0ull;
        c.r[a3].d[0] = c.r[a2].d[0];
        g.cycles(7);
        c.r[t0].d[0] = c.r[a2].d[0];
        co_await g.invoke(0x00327AB0u, 0x00151D64u);
        g.cycles(2);
        c.r[v0].d[0] = g.read16(obj + 48u);
        co_await g.loop(0x00151CBCu);
    } else {
        c.r[v0].d[0] = g.read16(obj + 48u);
        g.cycles(1);
    }
    // Bit 128 de los 16 bits en objeto+48: llama a FUN_00327E60, FUN_00327E20 y FUN_00327DF0.
    c.r[v0].d[0] = c.r[v0].d[0] & 128ull;
    g.cycles(3);
    if (c.r[v0].d[0] != 0ull) {
        li(c, a0, obj + 240u);
        c.r[a1].d[0] = 0ull;
        li(c, a2, 5u);
        c.r[a3].d[0] = 0ull;
        g.cycles(6);
        li(c, t0, 1u);
        co_await g.invoke(0x00327E60u, 0x00151D84u);
        li(c, a0, obj + 240u);
        c.r[a1].d[0] = 0ull;
        g.cycles(4);
        c.r[a2].d[0] = 0ull;
        co_await g.invoke(0x00327E20u, 0x00151D94u);
        li(c, a0, obj + 240u);
        li(c, a1, 1u);
        g.cycles(4);
        li(c, a2, 2u);
        co_await g.invoke(0x00327DF0u, 0x00151DA4u);
        g.cycles(2);
        li(c, v0, g.read32(obj + 56u));
        co_await g.loop(0x00151CCCu);
    } else {
        li(c, v0, g.read32(obj + 56u));
        g.cycles(1);
    }
    g.cycles(2);
    if (c.r[v0].d[0] != 0ull) {
        c.r[v0].d[0] = g.read16(obj + 52u);
        en_rango = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
        g.cycles(4);
        indice = 0ull;
        if (en_rango != 0ull) {
            bool otra_vez;
            do {
                li(c, v0, g.read32(obj + 56u));
                c.r[a0].d[0] = indice & 65535ull;
                li(c, v1, c.r[a0].w[0] << 3);
                c.r[a1].d[0] = 0ull;
                li(c, v1, c.r[v1].w[0] - c.r[a0].w[0]);
                li(c, a2, 128u);
                li(c, v1, c.r[v1].w[0] << 2);
                g.cycles(9);
                li(c, a0, c.r[v0].w[0] + c.r[v1].w[0]);
                co_await g.invoke(0x0013E9E0u, 0x00151D08u);
                c.r[v0].d[0] = g.read16(obj + 52u);
                li(c, v1, static_cast<std::uint32_t>(indice) + 1u);
                indice = c.r[v1].d[0] & 65535ull;
                c.r[v0].d[0] = static_cast<std::int64_t>(indice) < c.r[v0].sd[0] ? 1ull : 0ull;
                g.cycles(6);
                otra_vez = c.r[v0].d[0] != 0ull;
                if (otra_vez) { co_await g.loop(0x00151CE4u); }
            } while (otra_vez);
        }
    }
    metodo = g.read32(obj + 152u);
    metodo = g.read32(metodo + 12u);
    g.cycles(4);
    li(c, a0, obj + 144u);
    co_await g.invoke(metodo, 0x00151D30u);
    metodo = g.read32(obj + 248u);
    metodo = g.read32(metodo + 12u);
    g.cycles(4);
    li(c, a0, obj + 240u);
    co_await g.invoke(metodo, 0x00151D40u);
    g.cycles(2);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

}  // namespace
