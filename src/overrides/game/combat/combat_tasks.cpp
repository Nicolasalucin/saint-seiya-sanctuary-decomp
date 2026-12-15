// combat: funciones limpias que llaman a otras del juego (corrutinas con Guest, como las del menu de overrides.cpp). Lo incluye
// overrides.cpp; el despacho (start con el marco del original), is_clean y los retornos en kCleanReturns estan alla.
// Registros: v0, v1 y f0 quedan como en el original (lo que escribe antes de llamar y no pisa la llamada sigue ahi). a0-a3 y los
// t* se dejan como el original solo cuando la llamada los usa como argumentos.
// Lote 10 (2026-12-14, pc1). Los destinos sin nombre van por su direccion: no se sabe que son.

namespace {

// FUN_0028A510: team_get_fighter (F-0142): el luchador del hueco a1 (16 bits bajos) del equipo, pasado por FUN_002B0C30; 0 si el
// hueco esta vacio. Es FUN_0028A550 (team_get_fighter_raw) mas esa llamada. Confianza: alta en lo que hace.
Task team_get_fighter_0028A510(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t slot_address = static_cast<std::uint32_t>(g.arg(0)) + 4u * static_cast<std::uint32_t>(g.arg(1) & 0xFFFFu);
    li(c, v0, slot_address);
    const std::uint64_t fighter = word(g.read32(slot_address + 64u));
    c.r[a0].d[0] = fighter;
    g.cycles(7);
    if (fighter == 0u) {
        g.cycles(2 + 2);
        co_return 0u;
    }
    g.cycles(2);
    const std::uint64_t result = co_await g.invoke(0x002B0C30u, 0x0028A534u, fighter);
    g.cycles(2 + 2);
    co_return result;
}

// FUN_00331280: llama a FUN_0014BFF0 con la palabra apuntada por a0 y devuelve lo que devuelve. Confianza: alta en lo que hace.
Task call_0014BFF0_on_first_word(Guest &g) {
    g.cycles(4);
    const std::uint64_t result = co_await g.invoke(0x0014BFF0u, 0x00331290u, word(g.read32(g.arg(0))));
    g.cycles(3);
    co_return result;
}

// FUN_002835B0: copia el decimal +140 de a1 a a0 (queda en f0) y sigue en FUN_0021F830 con los mismos a0 y a1. Confianza: alta.
Task copy_float_140_then_0021F830(Guest &g) {
    Cpu &c = *g.c;
    c.f[0] = g.read32(g.arg(1) + 140u);
    g.write32(g.arg(0) + 140u, c.f[0]);
    g.cycles(5);
    const std::uint64_t result = co_await g.invoke(0x0021F830u, 0x002835C4u);
    g.cycles(3);
    co_return result;
}

// FUN_001D06D0: pone el byte a0+337 en 1 y llama al metodo +60 de la tabla del objeto a0+192 con (a0, 0). v0 queda en 1 si el
// metodo no lo cambia. Confianza: alta en lo que hace; que objeto es, no se sabe.
Task set_337_and_call_method_60(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t object = g.arg(0);
    li(c, v0, 1u);
    g.write8(object + 337u, 1u);
    const std::uint32_t method = g.read32(g.read32(object + 192u) + 60u);
    g.cycles(8);
    const std::uint64_t result = co_await g.invoke(method, 0x001D06F0u, object, 0);
    g.cycles(3);
    co_return result;
}

// FUN_00331010: con p = palabra apuntada por a0, si el byte +8 del objeto p+12 es 0 llama a FUN_0014BAE0(p). v1 queda con ese
// byte; v0, con lo que devuelve la llamada o como estaba. Confianza: alta en lo que hace.
Task call_0014BAE0_unless_flag(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t inner = word(g.read32(g.arg(0)));
    c.r[a0].d[0] = inner;
    const std::uint32_t flag = g.read8(g.read32(inner + 12u) + 8u);
    c.r[v1].d[0] = flag;
    g.cycles(7);
    if (flag == 0u) {
        g.cycles(2);
        co_await g.invoke(0x0014BAE0u, 0x00331034u);
    }
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_00338220: pone en 0 la mitad a0+0, libera el arreglo de a0+4 (operator_delete_array, F-0153) y pone a0+4 en 0. Confianza:
// alta en lo que hace.
Task clear_and_delete_array_4(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t holder = g.arg(0);
    g.write16(holder, 0u);
    g.cycles(7);
    co_await g.invoke(0x00100380u, 0x0033823Cu, word(g.read32(holder + 4u)));
    g.write32(holder + 4u, 0u);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_00338800: como FUN_00338220, pero el arreglo lleva 16 bytes de cabecera antes del puntero (libera p-16) y solo si p no es 0.
// v1 queda con p. Confianza: alta en lo que hace.
Task clear_and_delete_array_4_with_header(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t holder = g.arg(0);
    g.write16(holder, 0u);
    const std::uint32_t array = g.read32(holder + 4u);
    li(c, v1, array);
    g.cycles(7);
    if (array != 0u) {
        g.cycles(2);
        co_await g.invoke(0x00100380u, 0x00338824u, array - 16u);
    }
    g.write32(holder + 4u, 0u);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_00281E90: llama a FUN_0028A570(a0 + 132*hueco + 276, a2) con hueco = a1 (16 bits bajos): entradas de 132 bytes desde +276.
// v1 queda con el hueco. Confianza: alta en lo que hace; que tabla es, no se sabe.
Task call_0028A570_on_entry(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t slot = static_cast<std::uint32_t>(g.arg(1) & 0xFFFFu);
    const std::uint32_t entry = static_cast<std::uint32_t>(g.arg(0)) + 132u * slot;
    c.r[v1].d[0] = slot;
    li(c, v0, entry);
    g.cycles(10);
    const std::uint64_t result = co_await g.invoke(0x0028A570u, 0x00281EB8u, word(entry + 276u), g.arg(2));
    g.cycles(3);
    co_return result;
}

// FUN_001D8700: los 16 bits bajos de FUN_001D8740(), salvo que sean 19: entonces 0. v1 queda en 19. Confianza: alta.
Task result_001D8740_unless_19(Guest &g) {
    Cpu &c = *g.c;
    g.cycles(4);
    const std::uint64_t value = static_cast<std::uint64_t>(co_await g.invoke(0x001D8740u, 0x001D8710u)) & 0xFFFFu;
    li(c, v1, 19u);
    g.cycles(4 + 2 + 2);
    co_return value == 19u ? 0u : value;
}

// FUN_00331240: con el objeto a0 llama a FUN_002B7430(palabra +8, 0), FUN_0014C610(palabra +0) y FUN_00151250(palabra +4), en
// ese orden. Confianza: alta en lo que hace.
Task call_three_on_members(Guest &g) {
    const std::uint64_t object = g.arg(0);
    g.cycles(7);
    co_await g.invoke(0x002B7430u, 0x0033125Cu, word(g.read32(object + 8u)), 0);
    g.cycles(2);
    co_await g.invoke(0x0014C610u, 0x00331264u, word(g.read32(object)));
    g.cycles(2);
    const std::uint64_t result = co_await g.invoke(0x00151250u, 0x0033126Cu, word(g.read32(object + 4u)));
    g.cycles(4);
    co_return result;
}

// FUN_00333740: reinicia el objeto a0 (+8 = 0, byte +12 = 1, mitades +14, +18 y +20 = 0) y, si la palabra +0 apunta a algo, copia
// su palabra +28 a a0+4 y llama a FUN_00333520(a0). v1 queda con la palabra +0; v0, con la +28 si la hay. Confianza: alta.
Task reset_and_call_00333520(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t object = g.arg(0);
    g.cycles(1);
    g.write32(object + 8u, 0u);
    g.write8(object + 12u, 1u);
    g.write16(object + 18u, 0u);
    g.write16(object + 14u, 0u);
    g.write16(object + 20u, 0u);
    const std::uint32_t source = g.read32(object);
    li(c, v1, source);
    g.cycles(10);
    if (source != 0u) {
        const std::uint32_t value = g.read32(source + 28u);
        li(c, v0, value);
        g.cycles(3);
        g.write32(object + 4u, value);
        co_await g.invoke(0x00333520u, 0x00333778u);
    }
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_001D5760: llama a FUN_00154D40 (file_request_construct, F-0153) con a0, guarda 0x004BA650 en +16, pone las palabras +20,
// +24 y +28 y las mitades +32 y +34 en 0, y devuelve a0. v1 queda con 0x004BA650. Parece el constructor de una clase derivada
// (0x004BA650 seria su tabla de metodos): inferencia, confianza baja. Confianza: alta en lo que hace.
Task file_request_derived_construct(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t object = g.arg(0);
    g.cycles(5);
    co_await g.invoke(0x00154D40u, 0x001D5774u);
    li(c, v1, 0x004BA650u);
    g.write32(object + 16u, 0x004BA650u);
    g.write32(object + 20u, 0u);
    g.write32(object + 24u, 0u);
    g.write32(object + 28u, 0u);
    g.write16(object + 32u, 0u);
    g.write16(object + 34u, 0u);
    g.cycles(13);
    co_return object;
}

// 002761E0 y 00276230 (iguales salvo el metodo y los retornos): con p = palabra a0+140, si p no es 0 llama a
// FUN_00281DC0(p) (clean::words_1992_1996_both_zero); despues llama al metodo `method` de la tabla de p (palabra p+56) con p.
// Confianza: alta en lo que hace.
Task call_method_of_member_140(Guest &g, std::uint32_t method_offset, std::uint32_t first_back, std::uint32_t second_back) {
    Cpu &c = *g.c;
    const std::uint64_t object = g.arg(0);
    std::uint64_t member = word(g.read32(object + 140u));
    c.r[a0].d[0] = member;
    g.cycles(7);
    if (member != 0u) {
        g.cycles(2);
        co_await g.invoke(0x00281DC0u, first_back);
    }
    member = word(g.read32(object + 140u));
    const std::uint32_t method = g.read32(g.read32(member + 56u) + method_offset);
    g.cycles(5);
    const std::uint64_t result = co_await g.invoke(method, second_back, member);
    g.cycles(4);
    co_return result;
}
// FUN_002761E0: metodo +104, segun la descripcion de arriba.
Task call_method_104_of_member_140(Guest &g) { return call_method_of_member_140(g, 104u, 0x00276204u, 0x00276218u); }
// FUN_00276230: metodo +108, segun la descripcion de arriba.
Task call_method_108_of_member_140(Guest &g) { return call_method_of_member_140(g, 108u, 0x00276254u, 0x00276268u); }

}  // namespace
