// combat: funciones limpias que llaman a otras del juego (corrutinas con Guest, como las del menu de overrides.cpp). Lo incluye
// overrides.cpp; el despacho (start con el marco del original), is_clean y los retornos en kCleanReturns estan alla.
// Registros: v0, v1 y f0 quedan como en el original (lo que escribe antes de llamar y no pisa la llamada sigue ahi). a0-a3 y los
// t* se dejan como el original solo cuando la llamada los usa como argumentos.
// Lote 10 (2026-12-14, pc1). Los destinos sin nombre van por su direccion: no se sabe que son.

namespace {

// FUN_0028A510: team_get_fighter (F-0142): el luchador del hueco a1 (16 bits bajos) del equipo, pasado por FUN_002B0C30; 0 si el
// hueco esta vacio. Es FUN_0028A550 (team_get_fighter_raw_0028A550) mas esa llamada. Confianza: alta en lo que hace.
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
Task clear_and_delete_array_4_with_header_00338800(Guest &g) {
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
Task call_three_on_members_00331240(Guest &g) {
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
Task file_request_derived_construct_001D5760(Guest &g) {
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
// FUN_00281DC0(p) (clean::words_1992_1996_both_zero_00281DC0); despues llama al metodo `method` de la tabla de p (palabra p+56) con p.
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
Task call_method_104_of_member_140_002761E0(Guest &g) { return call_method_of_member_140(g, 104u, 0x00276204u, 0x00276218u); }
// FUN_00276230: metodo +108, segun la descripcion de arriba.
Task call_method_108_of_member_140_00276230(Guest &g) { return call_method_of_member_140(g, 108u, 0x00276254u, 0x00276268u); }

// lote l106.

// FUN_00276730: pasos de +420: 0 pide la camara o anota al perdedor, guarda los datos en +112..+124, llama a FUN_00276B40 y sigue con el 1;
// 1 llama a FUN_00188AC0 y FUN_00188A10 y avanza si dio distinto de 0; 2 pone la partida en 14 si el u16 de [[a0+140]] vale 1.
Task FUN_00276730(Guest &g) {
    Cpu &c = *g.c;
    std::uint64_t luchador_perdedor = c.r[s1].d[0];
    std::uint64_t self = 0;
    std::uint32_t base = 0;
    c.r[v1].d[0] = g.read8(c.r[a0].w[0] + 423u);
    g.cycles(7);
    {
        const bool activo = c.r[v1].d[0] != 0;
        self = c.r[a0].d[0];
        base = c.r[a0].w[0];
        if (activo) {
            li(c, v1, 0x00510000u);
            li(c, v1, c.r[v1].w[0] + 5880u);
            g.write32(c.r[v1].w[0] + 40u, 0u);
            g.write32(c.r[v1].w[0] + 36u, 0u);
            g.write8(c.r[v1].w[0] + 32u, 0u);
            g.cycles(7);
            g.write32(c.r[v1].w[0] + 20u, 0u);
            co_await g.loop(0x0027674Cu);
        }
    }
    c.r[a0].d[0] = g.read16(base + 420u);
    li(c, v1, 2u);
    g.cycles(4);
    if (c.r[a0].d[0] == c.r[v1].d[0]) goto paso_dos;
    li(c, v1, 1u);
    g.cycles(3);
    if (c.r[a0].d[0] == c.r[v1].d[0]) goto paso_uno;
    g.cycles(2);
    if (c.r[a0].d[0] != 0) {
        g.cycles(2);
        g.cycles(2);
        g.cycles(4);
        co_return c.r[v0].d[0];
    }
    g.cycles(2);
    co_await g.invoke(0x001363C0u, 0x00276780u);
    li(c, a1, g.read32(c.r[v0].w[0] + 8u));
    g.cycles(3);
    if (c.r[a1].d[0] == 0) goto sin_objeto;
    g.cycles(2);
    li(c, a1, c.r[a1].w[0] + 672u);
    goto sin_objeto;
anotar:
    c.f[0] = g.read32(static_cast<std::uint32_t>(luchador_perdedor) + luchador::estado_vida);
    g.write32(base + 112u, c.f[0]);
    c.r[v0].d[0] = g.read16(static_cast<std::uint32_t>(luchador_perdedor) + 16524u);
    g.write16(base + 116u, c.r[v0].w[0]);
    g.cycles(4);
guardado:
    g.cycles(2);
    c.r[a0].d[0] = self;
    co_await g.invoke(0x00276B40u, 0x002767D0u);
    c.r[v0].d[0] = g.read16(base + 420u);
    li(c, v0, c.r[v0].w[0] + 1u);
    g.write16(base + 420u, c.r[v0].w[0]);
    g.cycles(3);
paso_uno:
    li(c, v0, 0x00510000u);
    li(c, v1, g.read32(base + 140u));
    c.f[12] = g.read32(c.r[v0].w[0] + 5860u);
    li(c, v0, g.read32(c.r[v1].w[0] + 128u));
    g.cycles(6);
    li(c, a0, g.read32(c.r[v0].w[0]));
    co_await g.invoke(0x00188AC0u, 0x002767F4u);
    li(c, v0, g.read32(base + 140u));
    li(c, v0, g.read32(c.r[v0].w[0] + 128u));
    g.cycles(4);
    li(c, a0, g.read32(c.r[v0].w[0]));
    co_await g.invoke(0x00188A10u, 0x00276804u);
    g.cycles(2);
    if (c.r[v0].d[0] == 0) {
        g.cycles(1);
        g.cycles(4);
        co_return c.r[v0].d[0];
    }
    c.r[v1].d[0] = g.read16(base + 420u);
    li(c, v1, c.r[v1].w[0] + 1u);
    g.cycles(4);
    g.write16(base + 420u, c.r[v1].w[0]);
    g.cycles(2);
    g.cycles(4);
    co_return c.r[v0].d[0];
paso_dos:
    li(c, a0, g.read32(base + 140u));
    li(c, v1, 1u);
    c.r[a0].d[0] = g.read16(c.r[a0].w[0]);
    g.cycles(5);
    if (c.r[a0].d[0] != c.r[v1].d[0]) {
        g.cycles(1);
        g.cycles(4);
        co_return c.r[v0].d[0];
    }
    li(c, v1, 14u);
    g.write16(base, c.r[v1].w[0]);
    g.write16(base + 420u, 0u);
    g.write8(base + 435u, 0u);
    g.cycles(4);
    g.cycles(2);
    g.cycles(4);
    co_return c.r[v0].d[0];
sin_objeto:
    li(c, v0, 0x00460000u);
    li(c, v1, g.read32(base + 140u));
    c.f[12] = g.read32(c.r[v0].w[0] + 21712u);
    li(c, v0, g.read32(c.r[v1].w[0] + 128u));
    g.cycles(6);
    li(c, a0, g.read32(c.r[v0].w[0]));
    co_await g.invoke(0x00188F20u, 0x0027687Cu);
    li(c, v0, 0x00460000u);
    c.f[12] = g.read32(c.r[v0].w[0] + 21720u);
    g.cycles(4);
    li(c, a0, g.read32(base + 140u));
    co_await g.invoke(0x00281850u, 0x0027688Cu);
    g.write8(base + 64u, 0u);
    c.r[a1].d[0] = 0;
    g.write8(base + 65u, 0u);
    g.write8(base + 66u, 0u);
    g.write32(base + 68u, 0u);
    li(c, v0, g.read32(base + 140u));
    g.cycles(8);
    li(c, a0, c.r[v0].w[0] + 276u);
    co_await g.invoke(0x0028A510u, 0x002768ACu);
    luchador_perdedor = c.r[v0].d[0];
    c.r[a1].d[0] = 0;
    li(c, v0, g.read32(base + 140u));
    g.cycles(5);
    li(c, a0, c.r[v0].w[0] + 408u);
    co_await g.invoke(0x0028A510u, 0x002768C0u);
    li(c, v1, g.read32(base + 140u));
    c.r[v1].d[0] = g.read8(c.r[v1].w[0] + 2234u);
    g.cycles(4);
    if (c.r[v1].d[0] == 0) {
        co_await g.loop(0x002767B8u);  // salto hacia atras del original
        goto anotar;
    }
    g.cycles(2);
    c.f[0] = g.read32(static_cast<std::uint32_t>(luchador_perdedor) + luchador::estado_vida);
    co_await g.loop(0x00276798u);
    g.write32(base + 112u, c.f[0]);
    c.f[0] = g.read32(c.r[v0].w[0] + 16316u);
    g.write32(base + 120u, c.f[0]);
    c.r[v1].d[0] = g.read16(static_cast<std::uint32_t>(luchador_perdedor) + 16524u);
    g.write16(base + 116u, c.r[v1].w[0]);
    c.r[v0].d[0] = g.read16(c.r[v0].w[0] + 16524u);
    g.cycles(8);
    g.write16(base + 124u, c.r[v0].w[0]);
    goto guardado;
}

// match_construct_0027B330: construye la partida: base (FUN_00136ED0), tablas, campos en 0 (+88 y +128 en -1), FUN_001020B0 sobre +448 y 32
// elementos de 448 bytes (FUN_002B49A0); en partida+448+14336 escribe 0xFFFF. Devuelve a0.
Task match_construct_0027B330(Guest &g) {
    Cpu &c = *g.c;
    li(c, a1, 1536u);
    const std::uint64_t self64 = c.r[a0].d[0];
    const std::uint32_t self = c.r[a0].w[0];
    g.cycles(8);
    co_await g.invoke(0x00136ED0u, 0x0027B350u);
    li(c, v1, 0x004D0000u);
    li(c, v0, 0x004D0000u);
    li(c, v1, c.r[v1].w[0] - 20896u);
    const std::uint64_t tabla = word(self + 448u);
    const std::uint32_t elementos = static_cast<std::uint32_t>(tabla);
    g.write32(self + 56u, c.r[v1].w[0]);
    li(c, v0, c.r[v0].w[0] - 20888u);
    li(c, v1, 0x004D0000u);
    g.write32(self + 20u, c.r[v0].w[0]);
    li(c, v1, c.r[v1].w[0] - 20876u);
    li(c, a1, 0x00220000u);
    g.write32(self + 36u, c.r[v1].w[0]);
    li(c, a2, 0x00220000u);
    g.write8(self + 66u, 0u);
    li(c, v0, 0u - 1u);
    g.write8(self + 108u, 0u);
    c.r[a0].d[0] = tabla;
    g.write8(self + 109u, 0u);
    li(c, a1, c.r[a1].w[0] + 9296u);
    g.write8(self + 110u, 0u);
    li(c, a2, c.r[a2].w[0] + 9184u);
    g.write8(self + 64u, 0u);
    li(c, a3, 448u);
    g.write8(self + 65u, 0u);
    li(c, t0, 32u);
    g.write32(self + 68u, 0u);
    g.write32(self + 112u, 0u);
    g.write16(self + 116u, 0u);
    g.write32(self + 120u, 0u);
    g.write16(self + 124u, 0u);
    g.write32(self + 96u, 0u);
    g.write32(self + 92u, 0u);
    for (std::uint32_t campo = 86u; campo >= 72u; campo -= 2u) g.write16(self + campo, 0u);
    g.write16(self + 88u, c.r[v0].w[0]);
    g.write32(self + 104u, 0u);
    g.write32(self + 100u, 0u);
    g.write8(self + 108u, 0u);
    g.write8(self + 109u, 0u);
    g.write8(self + 110u, 0u);
    g.write32(self + 128u, c.r[v0].w[0]);
    for (std::uint32_t campo = 132u; campo <= 152u; campo += 4u) g.write32(self + campo, 0u);
    g.cycles(54);
    g.write32(self + 156u, 0u);
    co_await g.invoke(0x001020B0u, 0x0027B428u);
    std::uint64_t indice = 0;
    g.cycles(1);
    for (bool again = true; again;) {
        c.r[a1].d[0] = indice & 65535ull;
        li(c, a0, 255u);
        li(c, v0, c.r[a1].w[0] << 3);
        li(c, v1, 0x42C80000u);
        li(c, a1, c.r[v0].w[0] - c.r[a1].w[0]);
        li(c, a1, c.r[a1].w[0] << 6);
        li(c, v0, 0x3F800000u);
        li(c, a1, elementos + c.r[a1].w[0]);
        const std::uint32_t e = c.r[a1].w[0];
        g.write16(e, c.r[a0].w[0]);
        g.write16(e + 2u, 0u);
        li(c, a0, e + 16u);
        g.write32(e + 4u, 0u);
        g.write16(e + 8u, 0u);
        g.write16(e + 10u, 0u);
        g.write16(e + 400u, 0u);
        g.write16(e + 402u, 0u);
        g.write16(e + 404u, 0u);
        g.write32(e + 412u, c.r[v1].w[0]);
        g.write32(e + 408u, c.r[v1].w[0]);
        g.write32(e + 416u, 0u);
        g.write32(e + 420u, c.r[v0].w[0]);
        g.write32(e + 424u, c.r[v0].w[0]);
        for (std::uint32_t campo = 428u; campo <= 432u; ++campo) g.write8(e + campo, 0u);
        g.cycles(29);
        g.write8(e + 433u, 0u);
        co_await g.invoke(0x002B49A0u, 0x0027B4A0u);
        li(c, v0, static_cast<std::uint32_t>(indice) + 1u);
        indice = c.r[v0].d[0] & 65535ull;
        c.r[v0].d[0] = static_cast<std::int64_t>(indice) < 32ll ? 1ull : 0ull;
        g.cycles(5);
        again = c.r[v0].d[0] != 0;
        if (again) co_await g.loop(0x0027B42Cu);  // salto hacia atras del original
    }
    c.r[v1].d[0] = 65535ull;
    c.r[v0].d[0] = self64;
    g.write16(elementos + configuracion_partida::escenario, c.r[v1].w[0]);
    g.write16(elementos + configuracion_partida::tiempo, 0u);
    g.write32(self + 14816u, 0u);
    g.write32(self + 14824u, 0u);
    g.write32(self + 14828u, 0u);
    g.cycles(13);
    co_return c.r[v0].d[0];
}

// FUN_001D62F0: con [a0+84] >= 1.0 ajusta el objeto de [a0+24] y al de [a0+28] solo le pasa [a1] por su metodo 220; si no, al reves. El
// ajuste resta [a1] al valor +28 (solo si es >= [a1]). Despues FUN_001588C0.
Task FUN_001D62F0(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t valor = 0;
    li(c, v0, 0x3F800000u);
    c.f[0] = c.r[v0].w[0];
    const std::uint32_t self = c.r[a0].w[0];
    valor = g.read32(c.r[a0].w[0] + 84u);
    fpu_compare(c, fp::key(valor) < fp::key(c.f[0]));
    g.cycles(11);
    const bool menor = (c.fcr31 & kFpuCondition) != 0;
    const std::uint64_t paso = c.r[a1].d[0];
    const std::uint32_t destino = c.r[a1].w[0];
    // lee el valor +28 de [a0+64] si el u16 en +16 de [x+732] no es 0
    const auto leer = [&]() {
        valor = 0u;
        g.cycles(3);
        if (c.r[v1].d[0] != 0) {
            li(c, v0, g.read32(c.r[a0].w[0] + 64u));
            g.cycles(3);
            if (c.r[v0].d[0] != 0) {
                valor = g.read32(c.r[v0].w[0] + 28u);
                g.cycles(1);
            }
        }
    };
    const auto preparar = [&](std::uint32_t objeto) {
        li(c, v0, g.read32(self + objeto));
        valor = 0u;
        li(c, a0, c.r[v0].w[0] + 704u);
        li(c, v0, g.read32(c.r[v0].w[0] + 732u));
        c.r[v1].d[0] = g.read16(c.r[v0].w[0] + 16u);
        g.cycles(7);
        if (c.r[v1].d[0] != 0) {
            li(c, v0, g.read32(c.r[a0].w[0] + 64u));
            g.cycles(3);
            if (c.r[v0].d[0] != 0) {
                valor = g.read32(c.r[v0].w[0] + 28u);
                g.cycles(1);
            }
        }
        c.f[0] = g.read32(destino);
        fpu_compare(c, fp::key(valor) < fp::key(c.f[0]));
        g.cycles(4);
    };
    const auto escribir = [&]() {
        li(c, v0, g.read32(c.r[a0].w[0] + 28u));
        c.r[v0].d[0] = g.read16(c.r[v0].w[0] + 16u);
        g.cycles(4);
        const bool sin = c.r[v0].d[0] == 0;
        c.f[0] = fp::ee::sub(c.fcr31, valor, c.f[0]);
        if (!sin) {
            li(c, v0, g.read32(c.r[a0].w[0] + 64u));
            g.cycles(3);
            if (c.r[v0].d[0] != 0) {
                g.write32(c.r[v0].w[0] + 28u, c.f[0]);
                g.cycles(1);
            }
        }
    };
    if (!menor) {
        preparar(24u);
        if ((c.fcr31 & kFpuCondition) == 0) {
            leer();
            escribir();
            li(c, a0, g.read32(self + 24u));
            c.f[12] = 0u;
            const std::uint32_t metodo = g.read32(g.read32(c.r[a0].w[0] + 276u) + 220u);
            g.cycles(6);
            co_await g.invoke(metodo, 0x001D63ACu);
        }
        li(c, a0, g.read32(self + 28u));
        const std::uint32_t otro = g.read32(g.read32(c.r[a0].w[0] + 276u) + 220u);
        g.cycles(5);
        c.f[12] = g.read32(destino);
        co_await g.invoke(otro, 0x001D63C0u);
        c.f[0] = g.read32(destino);
        li(c, a1, c.r[sp].w[0] + 60u);
        c.f[0] = c.f[0] ^ fp::kSign;
        g.write32(c.r[sp].w[0] + 60u, c.f[0]);
        li(c, v0, g.read32(self + 52u));
        g.cycles(7);
        li(c, a0, c.r[v0].w[0] + 784u);
        co_await g.invoke(0x001588C0u, 0x001D63DCu);
        g.cycles(2);
        g.cycles(4);
        co_return c.r[v0].d[0];
    }
    {
        li(c, a0, g.read32(self + 24u));
        const std::uint32_t metodo = g.read32(g.read32(c.r[a0].w[0] + 276u) + 220u);
        g.cycles(5);
        c.f[12] = g.read32(destino);
        co_await g.invoke(metodo, 0x001D63F8u);
    }
    preparar(28u);
    if ((c.fcr31 & kFpuCondition) == 0) {
        leer();
        escribir();
        li(c, a0, g.read32(self + 28u));
        c.f[12] = 0u;
        const std::uint32_t metodo = g.read32(g.read32(c.r[a0].w[0] + 276u) + 220u);
        g.cycles(6);
        co_await g.invoke(metodo, 0x001D6488u);
    }
    li(c, v0, g.read32(self + 52u));
    c.r[a1].d[0] = paso;
    g.cycles(4);
    li(c, a0, c.r[v0].w[0] + 784u);
    co_await g.invoke(0x001588C0u, 0x001D6498u);
    g.cycles(2);
    co_await g.loop(0x001D63DCu);
    g.cycles(2);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// match_state_07_round_end_00277230: fin de ronda: pasos 0, 1, 10, 11 y 12 de partida::paso; segun el tipo de fin pone el estado siguiente de la
// partida (FUN_00276B40).
Task match_state_07_round_end_00277230(Guest &g) {
    Cpu &c = *g.c;
    std::uint64_t self64 = c.r[s0].d[0];
    std::uint32_t self = 0;
    std::uint32_t fp1 = 0, fp2 = 0;
    li(c, v1, 12u);
    self64 = c.r[a0].d[0];
    self = c.r[a0].w[0];
    c.r[a0].d[0] = g.read16(c.r[a0].w[0] + partida::paso);
    g.cycles(8);
    if (c.r[a0].d[0] != c.r[v1].d[0]) {
        li(c, v1, paso_partida::sonido_cierre);
        g.cycles(3);
        if (c.r[a0].d[0] != c.r[v1].d[0]) {
            li(c, v1, 10u);
            g.cycles(3);
            if (c.r[a0].d[0] != c.r[v1].d[0]) {
                li(c, v1, 1u);
                g.cycles(3);
                if (c.r[a0].d[0] != c.r[v1].d[0]) {
                    g.cycles(2);
                    if (c.r[a0].d[0] != 0) {
                        g.cycles(2);
                        g.cycles(2);
                        g.cycles(3);
                        co_return c.r[v0].d[0];
                    }
                    li(c, v0, g.read32(self + partida::combate));
                    g.write8(c.r[v0].w[0] + combate::control_bloqueado, c.r[v1].w[0]);
                    g.cycles(4);
                    li(c, a0, g.read32(self + partida::combate));
                    co_await g.invoke(0x0027E220u, 0x00277294u);
                    c.r[v1].d[0] = g.read8(self + 435u);
                    g.cycles(3);
                    if (c.r[v1].d[0] == 0) {
                        li(c, v1, paso_partida::fin_carrera);
                        g.cycles(3);
                        g.write16(self + partida::paso, c.r[v1].w[0]);
                        g.cycles(2);
                        g.cycles(3);
                        co_return c.r[v0].d[0];
                    }
                    c.r[v1].d[0] = g.read16(self + partida::paso);
                    li(c, v1, c.r[v1].w[0] + 1u);
                    g.cycles(4);
                    g.write16(self + partida::paso, c.r[v1].w[0]);
                    g.cycles(2);
                    g.cycles(3);
                    co_return c.r[v0].d[0];
                }
                g.cycles(2);
                li(c, a0, g.read32(self + partida::combate));
                co_await g.invoke(0x0027DFB0u, 0x002772C4u);
                g.cycles(2);
                if (c.r[v0].d[0] == 0) {
                    g.cycles(1);
                    g.cycles(3);
                    co_return c.r[v0].d[0];
                }
                li(c, v0, g.read32(self + partida::combate));
                li(c, v0, g.read32(c.r[v0].w[0] + 132u));
                li(c, v0, g.read32(c.r[v0].w[0]));
                li(c, a0, g.read32(c.r[v0].w[0] + 256u));
                const std::uint32_t metodo = g.read32(g.read32(c.r[a0].w[0] + 16u) + 28u);
                g.cycles(8);
                li(c, a1, 1u);
                co_await g.invoke(metodo, 0x002772ECu);
                li(c, v1, paso_partida::fin_carrera);
                g.cycles(3);
                g.write16(self + partida::paso, c.r[v1].w[0]);
                g.cycles(2);
                g.cycles(3);
                co_return c.r[v0].d[0];
            }
            g.write32(self + partida::espera, 0u);
            c.r[v0].d[0] = g.read16(self + partida::paso);
            li(c, v0, c.r[v0].w[0] + 1u);
            g.write16(self + partida::paso, c.r[v0].w[0]);
            g.cycles(4);
        }
        g.cycles(2);
        c.r[a0].d[0] = self64;
        co_await g.invoke(0x0027A340u, 0x00277310u);
        g.cycles(2);
        if (c.r[v0].d[0] == 0) {
            g.cycles(1);
            g.cycles(3);
            co_return c.r[v0].d[0];
        }
        li(c, a0, g.read32(self + partida::combate));
        li(c, v1, 0x00470000u);
        fp1 = g.read32(self + partida::espera);
        c.f[0] = g.read32(c.r[v1].w[0] + 64u);
        fp2 = g.read32(c.r[a0].w[0] + combate::dt);
        fp1 = fp::ee::add(c.fcr31, fp1, fp2);
        fpu_compare(c, fp::key(fp1) < fp::key(c.f[0]));
        g.cycles(9);
        const bool esperar = (c.fcr31 & kFpuCondition) != 0;
        g.write32(self + partida::espera, fp1);
        if (esperar) {
            g.cycles(1);
            g.cycles(3);
            co_return c.r[v0].d[0];
        }
        g.cycles(2);
        c.r[a0].d[0] = self64;
        co_await g.invoke(0x0027A0F0u, 0x00277344u);
        c.r[v1].d[0] = g.read16(self + partida::paso);
        li(c, v1, c.r[v1].w[0] + 1u);
        g.cycles(4);
        g.write16(self + partida::paso, c.r[v1].w[0]);
    } else {
        c.r[v0].d[0] = g.read8(self + 65u);
        g.cycles(3);
        if (c.r[v0].d[0] != 0) {
            li(c, v0, 8u);
            g.write16(self, c.r[v0].w[0]);
            g.write16(self + partida::paso, paso_partida::crea_combate);
            g.cycles(5);
            g.write8(self + 435u, 0u);
            co_await g.loop(0x002773C8u);
        } else {
            li(c, v1, g.read32(self + partida::tipo_fin));
            li(c, v0, 4u);
            g.cycles(4);
            if (c.r[v1].d[0] != c.r[v0].d[0]) {
                li(c, v0, 3u);
                g.cycles(3);
                if (c.r[v1].d[0] != c.r[v0].d[0]) {
                    g.cycles(2);
                    if (c.r[v1].d[0] != 0) {
                        li(c, v0, 2u);
                        g.cycles(3);
                        if (c.r[v1].d[0] != c.r[v0].d[0]) {
                            li(c, v0, 1u);
                            g.cycles(3);
                            if (c.r[v1].d[0] != c.r[v0].d[0]) {
                                g.cycles(2);
                                li(c, v0, 11u);
                                goto escribir_estado;
                            }
                        }
                        li(c, v0, 9u);
                        g.write16(self, c.r[v0].w[0]);
                        g.write16(self + partida::paso, paso_partida::crea_combate);
                        g.cycles(5);
                        g.write8(self + 435u, 0u);
                        goto avanzar;
                    }
                }
            }
            li(c, v0, 11u);
            g.cycles(1);
        escribir_estado:
            g.write16(self, c.r[v0].w[0]);
            g.write16(self + partida::paso, paso_partida::crea_combate);
            g.write8(self + 435u, 0u);
            g.cycles(3);
        }
    avanzar:
        g.cycles(2);
        c.r[a0].d[0] = self64;
        co_await g.invoke(0x00276B40u, 0x002773D0u);
    }
    g.cycles(2);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// lote l107.

// FUN_001CFD00: multiplica objeto+308 por el float global 0x00511710; si el producto es mayor que 0 lo suma a objeto+316. Suma el
// producto a objeto+304; si queda <= 0 pone +304 y +308 en 0; si no, y queda menor que 50, resta a +308 el global por 0.1 (si +304
// > 40) o por 0.075, con minimo -0.5. Copia +304 a los elementos de 28 bytes de +104 (cuenta en +130) llamando a FUN_001D88C0, y a
// otros campos; llama a camera_rig_advance_animation_001588C0, FUN_001FAB80, FUN_001B7E60 y FUN_001F6260 (con a2 = 0..3 puesto
// segun +304). Si +208 no es cero y +330 no es 0xFFFF, llama a FUN_001CC650 (f12 = 0.5 + 0.5 * (+304 / 60)). Devuelve v0.
Task FUN_001CFD00(Guest &g) {
    Cpu &c = *g.c;
    li(c, v0, 0x00510000u);
    c.f[0] = 0u;
    std::uint32_t avance = g.read32((c.r[a0].w[0] + 308u));
    const std::uint32_t factor_global = g.read32((c.r[v0].w[0] + 5904u));
    avance = fp::ee::mul(c.fcr31, avance, factor_global);
    fpu_compare(c, fp::key(avance) <= fp::key(c.f[0]));
    g.cycles(13);
    const std::uint32_t objeto = c.r[a0].w[0];
    if (!(c.fcr31 & kFpuCondition)) {
        c.f[0] = g.read32((objeto + 316u));
        c.f[0] = fp::ee::add(c.fcr31, c.f[0], avance);
        g.cycles(4);
        g.write32((objeto + 316u), c.f[0]);
        co_await g.loop(0x001CFD34u);
    }
    c.f[0] = g.read32((objeto + 304u));
    const std::uint32_t cero = 0u;
    const std::uint32_t nuevo_304 = fp::ee::add(c.fcr31, c.f[0], avance);
    fpu_compare(c, fp::key(nuevo_304) <= fp::key(cero));
    g.cycles(6);
    g.write32((objeto + 304u), nuevo_304);
    if ((c.fcr31 & kFpuCondition) != 0) {
        g.write32((objeto + 304u), cero);
        g.cycles(3);
        g.write32((objeto + 308u), cero);
        co_await g.loop(0x001CFDE0u);
    } else {
        li(c, v0, 0x42480000u);
        c.f[0] = c.r[v0].w[0];
        fpu_compare(c, fp::key(nuevo_304) < fp::key(c.f[0]));
        g.cycles(6);
        if ((c.fcr31 & kFpuCondition) != 0) {
            li(c, v0, 0x42200000u);
            c.f[0] = c.r[v0].w[0];
            fpu_compare(c, fp::key(nuevo_304) <= fp::key(c.f[0]));
            g.cycles(6);
            if ((c.fcr31 & kFpuCondition) == 0) {
                c.f[0] = g.read32((objeto + 308u));
                li(c, v0, 0x3DCCCCCDu);
                const std::uint32_t factor = c.r[v0].w[0];
                c.facc = fp::ee::add(c.fcr31, cero, c.f[0]);
                c.f[0] = fp::ee::msub(c.fcr31, c.facc, factor, factor_global);
                g.cycles(9);
                g.write32((objeto + 308u), c.f[0]);
            } else {
                c.f[0] = g.read32((objeto + 308u));
                li(c, v0, 0x3D99999Au);
                const std::uint32_t factor = c.r[v0].w[0];
                c.facc = fp::ee::add(c.fcr31, cero, c.f[0]);
                c.f[0] = fp::ee::msub(c.fcr31, c.facc, factor, factor_global);
                g.write32((objeto + 308u), c.f[0]);
                g.cycles(8);
            }
            const std::uint32_t nuevo_308 = g.read32((objeto + 308u));
            li(c, v0, 0xBF000000u);
            c.f[0] = c.r[v0].w[0];
            fpu_compare(c, fp::key(nuevo_308) < fp::key(c.f[0]));
            g.cycles(7);
            if ((c.fcr31 & kFpuCondition) != 0) {
                g.write32((objeto + 308u), c.f[0]);
                g.cycles(1);
            }
        }
    }
    c.r[v0].d[0] = g.read16((objeto + 130u));
    const bool hay_elementos = 0ll < c.r[v0].sd[0];
    g.cycles(4);
    if (hay_elementos) {
        std::uint64_t indice = 0ull;
        std::uint64_t desp = 0ull;
        g.cycles(1);
        for (;;) {
            li(c, v0, g.read32((objeto + 104u)));
            c.f[0] = g.read32((objeto + 304u));
            li(c, a1, c.r[gp].w[0] - 31740u);
            li(c, v0, c.r[v0].w[0] + static_cast<std::uint32_t>(desp));
            g.write32((c.r[v0].w[0] + 20u), c.f[0]);
            li(c, v0, g.read32((objeto + 104u)));
            g.cycles(8);
            li(c, a0, c.r[v0].w[0] + static_cast<std::uint32_t>(desp));
            co_await g.invoke(0x001D88C0u, 0x001CFE14u);
            c.r[v0].d[0] = g.read16((objeto + 130u));
            indice = word(static_cast<std::uint32_t>(indice) + 1u);
            c.r[v0].d[0] = static_cast<std::int64_t>(indice) < c.r[v0].sd[0] ? 1ull : 0ull;
            g.cycles(5);
            desp = word(static_cast<std::uint32_t>(desp) + 28u);
            if (c.r[v0].d[0] == 0ull) {
                break;
            }
            co_await g.loop(0x001CFDF4u);
        }
        g.cycles(2);
        c.f[0] = g.read32((objeto + 304u));
    } else {
        c.f[0] = g.read32((objeto + 304u));
        g.cycles(1);
    }
    li(c, v0, g.read32((objeto + 80u)));
    g.write32((c.r[v0].w[0] + 112u), c.f[0]);
    li(c, a0, g.read32((objeto + 80u)));
    g.cycles(5);
    li(c, a1, c.r[gp].w[0] - 31736u);
    co_await g.invoke(0x001588C0u, 0x001CFE64u);
    li(c, v1, g.read32((objeto + 244u)));
    li(c, v0, 0x00510000u);
    c.f[12] = g.read32((c.r[v0].w[0] + 5904u));
    g.cycles(5);
    li(c, a0, c.r[v1].w[0] + 192u);
    co_await g.invoke(0x001FAB80u, 0x001CFE78u);
    li(c, v0, g.read32((objeto + 244u)));
    li(c, v1, c.r[v0].w[0] + 896u);
    li(c, v0, g.read32((c.r[v0].w[0] + 924u)));
    c.r[v0].d[0] = g.read16((c.r[v0].w[0] + 16u));
    g.cycles(6);
    const bool copiar = c.r[v0].d[0] != 0ull;
    c.f[0] = g.read32((objeto + 304u));
    if (copiar) {
        li(c, v0, g.read32((c.r[v1].w[0] + 64u)));
        g.cycles(3);
        if (c.r[v0].d[0] != 0ull) {
            g.write32((c.r[v0].w[0] + 28u), c.f[0]);
            g.cycles(1);
        }
    }
    li(c, a0, g.read32((objeto + 200u)));
    li(c, a1, c.r[gp].w[0] - 31732u);
    g.cycles(4);
    c.r[a2].d[0] = 0ull;
    co_await g.invoke(0x001B7E60u, 0x001CFEB0u);
    const std::uint32_t valor_304 = g.read32((objeto + 304u));
    li(c, v0, 0x42200000u);
    c.f[0] = c.r[v0].w[0];
    fpu_compare(c, fp::key(valor_304) <= fp::key(c.f[0]));
    g.cycles(7);
    c.r[a2].d[0] = 0ull;
    if (!(c.fcr31 & kFpuCondition)) {
        g.cycles(2);
        li(c, a2, 3u);
        co_await g.loop(0x001CFF00u);
    } else {
        li(c, v0, 0x41F00000u);
        c.f[0] = c.r[v0].w[0];
        fpu_compare(c, fp::key(valor_304) <= fp::key(c.f[0]));
        g.cycles(6);
        if (!(c.fcr31 & kFpuCondition)) {
            g.cycles(2);
            li(c, a2, 2u);
            co_await g.loop(0x001CFF00u);
        } else {
            li(c, v0, 0x41A00000u);
            c.f[0] = c.r[v0].w[0];
            fpu_compare(c, fp::key(valor_304) <= fp::key(c.f[0]));
            g.cycles(6);
            if ((c.fcr31 & kFpuCondition) == 0) {
                li(c, a2, 1u);
                g.cycles(1);
            }
        }
    }
    li(c, v0, g.read32((objeto + 244u)));
    c.r[a1].d[0] = 0ull;
    g.cycles(4);
    li(c, a0, c.r[v0].w[0] + 192u);
    co_await g.invoke(0x001F6260u, 0x001CFF10u);
    const std::uint32_t final_304 = g.read32((objeto + 304u));
    li(c, v1, 0x3F000000u);
    li(c, a0, 0x42700000u);
    const std::uint32_t divisor = c.r[a0].w[0];
    const std::uint32_t medio = c.r[v1].w[0];
    c.f[0] = 0u;
    li(c, a0, g.read32((objeto + 208u)));
    c.facc = fp::ee::add(c.fcr31, c.f[0], medio);
    c.f[0] = fp::ee::div(c.fcr31, final_304, divisor);
    g.cycles(13);
    c.f[12] = fp::ee::madd(c.fcr31, c.facc, medio, c.f[0]);
    if (c.r[a0].d[0] != 0ull) {
        c.r[a1].d[0] = g.read16((objeto + 330u));
        c.r[v1].d[0] = 65535ull;
        g.cycles(4);
        if (c.r[a1].d[0] != c.r[v1].d[0]) {
            g.cycles(2);
            li(c, a2, 64u);
            co_await g.invoke(0x001CC650u, 0x001CFF5Cu);
            g.cycles(2);
            g.cycles(5);
            co_return c.r[v0].d[0];
        }
    }
    g.cycles(1);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_001CFF90: a0 = objeto, a1 = segundo. Lee el contador de 16 bits objeto+328 y toma sus bits 1 y 2. Sobre el puntero leido de
// objeto+212 escribe en +172 el valor 84*k (k = 1 o 2) si el bit 1 esta activo y 0 si no, 0 en +176, 83.0 en +164, 104.0 en +168 y
// sus sumas en +180 y +184, y llama a un metodo por tabla. Escribe los campos 548 a 568 y llama a otro metodo. Si segundo no es cero
// repite ambos pasos sobre +768 (campos 164 a 184) y sobre los campos 1316 a 1336. Al final suma 1 a objeto+328.
Task FUN_001CFF90(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t segundo = c.r[a1].d[0];
    const std::uint32_t contador = g.read16((c.r[a0].w[0] + 328u));
    li(c, a1, g.read32((c.r[a0].w[0] + 212u)));
    const std::uint32_t bits = (contador >> 1) & 3u;
    const bool activo = (bits & 1u) != 0u;
    const std::uint32_t k = (bits >> 1) + 1u;
    g.cycles(15);
    const std::uint64_t objeto = c.r[a0].d[0];
    if (activo) {
        li(c, v1, k * 7u);
        const std::uint32_t desplazamiento = fp::cvt_s_w(k * 84u);
        g.cycles(13);
        g.write32((c.r[a1].w[0] + 172u), desplazamiento);
    } else {
        g.write32((c.r[a1].w[0] + 172u), 0u);
        g.cycles(1);
    }
    g.write32((c.r[a1].w[0] + 176u), 0u);
    li(c, v0, 0x42A60000u);
    g.cycles(2);
    g.write32((c.r[a1].w[0] + 164u), c.r[v0].w[0]);
    li(c, v0, 0x42D00000u);
    g.cycles(2);
    g.write32((c.r[a1].w[0] + 168u), c.r[v0].w[0]);
    g.cycles(1);
    const std::uint32_t x = g.read32((c.r[a1].w[0] + 172u));
    g.cycles(1);
    const std::uint32_t base_x = g.read32((c.r[a1].w[0] + 164u));
    g.write32((c.r[a1].w[0] + 180u), fp::ee::add(c.fcr31, x, base_x));
    g.cycles(3);
    const std::uint32_t y = g.read32((c.r[a1].w[0] + 176u));
    const std::uint32_t base_y = g.read32((c.r[a1].w[0] + 168u));
    g.cycles(2);
    c.f[0] = fp::ee::add(c.fcr31, y, base_y);
    g.write32((c.r[a1].w[0] + 184u), c.f[0]);
    const std::uint32_t tabla_001D0048 = g.read32((c.r[a1].w[0] + 8u));
    const std::uint32_t metodo_001D0048 = g.read32(tabla_001D0048 + 36u);
    g.cycles(6);
    c.r[a0].d[0] = c.r[a1].d[0];
    co_await g.invoke(metodo_001D0048, 0x001D0048u);
    c.f[0] = activo ? 1u : 0u;
    li(c, a1, 0x42D00000u);
    li(c, a2, g.read32((static_cast<std::uint32_t>(objeto) + 212u)));
    const std::uint32_t factor = c.r[a1].w[0];
    c.f[0] = fp::cvt_s_w(c.f[0]);
    g.cycles(6);
    li(c, v1, 0x42CE0000u);
    li(c, v0, 0x42BE0000u);
    const std::uint32_t producto = fp::ee::mul(c.fcr31, factor, c.f[0]);
    g.write32((c.r[a2].w[0] + 556u), producto);
    g.write32((c.r[a2].w[0] + 560u), c.r[a1].w[0]);
    g.write32((c.r[a2].w[0] + 548u), c.r[v1].w[0]);
    g.write32((c.r[a2].w[0] + 552u), c.r[v0].w[0]);
    {
        const std::uint32_t sumando = g.read32(c.r[a2].w[0] + 556u);
        c.f[0] = fp::ee::add(c.fcr31, sumando, g.read32(c.r[a2].w[0] + 548u));
        g.write32(c.r[a2].w[0] + 564u, c.f[0]);
    }
    {
        const std::uint32_t sumando = g.read32(c.r[a2].w[0] + 560u);
        c.f[0] = fp::ee::add(c.fcr31, sumando, g.read32(c.r[a2].w[0] + 552u));
        g.write32(c.r[a2].w[0] + 568u, c.f[0]);
    }
    const std::uint32_t tabla_001D00AC = g.read32((c.r[a2].w[0] + 392u));
    const std::uint32_t metodo_001D00AC = g.read32(tabla_001D00AC + 36u);
    g.cycles(19);
    li(c, a0, c.r[a2].w[0] + 384u);
    co_await g.invoke(metodo_001D00AC, 0x001D00ACu);
    g.cycles(2);
    if (segundo != 0ull) {
        li(c, v0, g.read32((static_cast<std::uint32_t>(objeto) + 212u)));
        g.cycles(3);
        li(c, a0, c.r[v0].w[0] + 768u);
        if (activo) {
            li(c, v1, k * 7u);
            const std::uint32_t desplazamiento = fp::cvt_s_w(k * 84u);
            g.cycles(13);
            g.write32((c.r[a0].w[0] + 172u), desplazamiento);
        } else {
            g.write32((c.r[a0].w[0] + 172u), 0u);
            g.cycles(1);
        }
        g.write32((c.r[a0].w[0] + 176u), 0u);
        li(c, v0, 0x42A60000u);
        g.write32((c.r[a0].w[0] + 164u), c.r[v0].w[0]);
        li(c, v0, 0x42D00000u);
        g.write32((c.r[a0].w[0] + 168u), c.r[v0].w[0]);
        {
            const std::uint32_t sumando = g.read32(c.r[a0].w[0] + 172u);
            c.f[0] = fp::ee::add(c.fcr31, sumando, g.read32(c.r[a0].w[0] + 164u));
            g.write32(c.r[a0].w[0] + 180u, c.f[0]);
        }
        {
            const std::uint32_t sumando = g.read32(c.r[a0].w[0] + 176u);
            c.f[0] = fp::ee::add(c.fcr31, sumando, g.read32(c.r[a0].w[0] + 168u));
            g.write32(c.r[a0].w[0] + 184u, c.f[0]);
        }
        const std::uint32_t tabla_001D013C = g.read32((c.r[a0].w[0] + 8u));
        const std::uint32_t metodo_001D013C = g.read32(tabla_001D013C + 36u);
        g.cycles(17);
        co_await g.invoke(metodo_001D013C, 0x001D013Cu);
        li(c, a2, g.read32((static_cast<std::uint32_t>(objeto) + 212u)));
        li(c, a1, 0x42D00000u);
        li(c, v1, 0x42CE0000u);
        li(c, v0, 0x42BE0000u);
        g.write32((c.r[a2].w[0] + 1324u), producto);
        g.write32((c.r[a2].w[0] + 1328u), c.r[a1].w[0]);
        g.write32((c.r[a2].w[0] + 1316u), c.r[v1].w[0]);
        g.write32((c.r[a2].w[0] + 1320u), c.r[v0].w[0]);
        {
            const std::uint32_t sumando = g.read32(c.r[a2].w[0] + 1324u);
            c.f[0] = fp::ee::add(c.fcr31, sumando, g.read32(c.r[a2].w[0] + 1316u));
            g.write32(c.r[a2].w[0] + 1332u, c.f[0]);
        }
        {
            const std::uint32_t sumando = g.read32(c.r[a2].w[0] + 1328u);
            c.f[0] = fp::ee::add(c.fcr31, sumando, g.read32(c.r[a2].w[0] + 1320u));
            g.write32(c.r[a2].w[0] + 1336u, c.f[0]);
        }
        const std::uint32_t tabla_001D018C = g.read32((c.r[a2].w[0] + 1160u));
        const std::uint32_t metodo_001D018C = g.read32(tabla_001D018C + 36u);
        g.cycles(20);
        li(c, a0, c.r[a2].w[0] + 1152u);
        co_await g.invoke(metodo_001D018C, 0x001D018Cu);
    }
    c.r[v1].d[0] = g.read16((static_cast<std::uint32_t>(objeto) + 328u));
    li(c, v1, c.r[v1].w[0] + 1u);
    g.write16((static_cast<std::uint32_t>(objeto) + 328u), static_cast<std::uint16_t>(c.r[v1].w[0]));
    g.cycles(11);
    co_return c.r[v0].d[0];
}

// FUN_001D01C0: con n = palabra apuntada por a1, mas 1, pide un bloque de n * 768 + 16 bytes (operator_new_array_00100480) y, si no
// es cero, llama a construct_new_array_001022A0 con 2 * n elementos de 384 bytes. Guarda el arreglo en objeto+212 y 2 * n en
// objeto+352. Para cada elemento llama al metodo virtual +20, escribe en +160 la suma de dos valores obtenidos al principio, segun
// el indice 0..3 llama a sprite_set_position_0014C5C0 con datos puestos en la pila, escribe los floats +164..+184 (distintos para
// indices pares e impares) y llama al metodo virtual +36. Devuelve v0.
Task FUN_001D01C0(Guest &g) {
    Cpu &c = *g.c;
    li(c, v0, g.read32((c.r[a1].w[0])));
    li(c, v0, c.r[v0].w[0] + 1u);
    const std::uint64_t cuenta = word(c.r[v0].w[0] << 1);
    li(c, v0, c.r[v0].w[0] << 2);
    li(c, v0, c.r[v0].w[0] + static_cast<std::uint32_t>(cuenta));
    li(c, v0, c.r[v0].w[0] << 7);
    const std::uint32_t objeto = c.r[a0].w[0];
    li(c, v1, g.read32((c.r[gp].w[0] - 31968u)));
    li(c, a0, g.read32((c.r[a0].w[0] + 240u)));
    li(c, v1, c.r[v1].w[0] << 6);
    li(c, a1, g.read32((c.r[a0].w[0] + 8u)));
    li(c, a0, c.r[v0].w[0] + 16u);
    li(c, v0, g.read32((c.r[a1].w[0] + 12u)));
    g.cycles(27);
    const std::uint32_t valor_160 = c.r[v0].w[0] + c.r[v1].w[0];
    co_await g.invoke(0x00100480u, 0x001D022Cu);
    g.cycles(2);
    std::uint64_t arreglo = c.r[v0].d[0];
    if (c.r[v0].d[0] != 0ull) {
        li(c, a1, 0x00150000u);
        li(c, a2, 0x00150000u);
        c.r[a0].d[0] = arreglo;
        li(c, a1, c.r[a1].w[0] - 15808u);
        li(c, a2, c.r[a2].w[0] - 16208u);
        li(c, a3, 384u);
        g.cycles(9);
        c.r[t0].d[0] = cuenta;
        co_await g.invoke(0x001022A0u, 0x001D0274u);
        g.cycles(2);
        arreglo = c.r[v0].d[0];
        co_await g.loop(0x001D0234u);
    }
    g.write32((objeto + 212u), static_cast<std::uint32_t>(arreglo));
    c.r[v1].d[0] = 0ll < static_cast<std::int64_t>(cuenta) ? 1ull : 0ull;
    g.cycles(5);
    g.write32((objeto + 352u), static_cast<std::uint32_t>(cuenta));
    if (c.r[v1].d[0] != 0ull) {
        std::uint64_t indice = 0ull;
        std::uint64_t desp = 0ull;
        const std::uint32_t pila_212 = c.r[sp].w[0] + 212u;
        const std::uint32_t pila_216 = c.r[sp].w[0] + 216u;
        const std::uint32_t pila_220 = c.r[sp].w[0] + 220u;
        const std::uint32_t pila_196 = c.r[sp].w[0] + 196u;
        g.cycles(5);

        // Suma +172 con +164 en +180 y +176 con +168 en +184 del elemento apuntado por a0.
        const auto sumar_001D01C0 = [&]() {
            std::uint32_t sumando = g.read32((c.r[a0].w[0] + 172u));
            c.f[0] = g.read32((c.r[a0].w[0] + 164u));
            c.f[0] = fp::ee::add(c.fcr31, sumando, c.f[0]);
            g.write32((c.r[a0].w[0] + 180u), c.f[0]);
            sumando = g.read32((c.r[a0].w[0] + 176u));
            c.f[0] = g.read32((c.r[a0].w[0] + 168u));
            c.f[0] = fp::ee::add(c.fcr31, sumando, c.f[0]);
            g.write32((c.r[a0].w[0] + 184u), c.f[0]);
        };

        for (;;) {
            li(c, v0, g.read32((objeto + 212u)));
            li(c, a0, c.r[v0].w[0] + static_cast<std::uint32_t>(desp));
            std::uint32_t tabla = g.read32((c.r[a0].w[0] + 8u));
            std::uint32_t metodo = g.read32((tabla + 20u));
            g.cycles(6);
            co_await g.invoke(metodo, 0x001D02A8u);
            li(c, v1, g.read32((objeto + 212u)));
            li(c, v0, 3u);
            li(c, v1, c.r[v1].w[0] + static_cast<std::uint32_t>(desp));
            g.cycles(5);
            g.write32((c.r[v1].w[0] + 160u), valor_160);
            if (indice == 3ull) {
                li(c, v0, 0x428A0000u);
                g.write32((c.r[sp].w[0] + 160u), c.r[v0].w[0]);
                li(c, v1, 0x43AA0000u);
                li(c, v0, c.r[sp].w[0] + 164u);
                li(c, a1, c.r[sp].w[0] + 160u);
                g.write32((c.r[v0].w[0]), c.r[v1].w[0]);
                li(c, v1, 0x3F800000u);
                li(c, v0, c.r[sp].w[0] + 168u);
                g.write32((c.r[v0].w[0]), c.r[v1].w[0]);
                li(c, v0, c.r[sp].w[0] + 172u);
                g.write32((c.r[v0].w[0]), c.r[v1].w[0]);
                li(c, v0, g.read32((objeto + 212u)));
                g.cycles(14);
                li(c, a0, c.r[v0].w[0] + static_cast<std::uint32_t>(desp));
                co_await g.invoke(0x0014C5C0u, 0x001D03D0u);
            } else {
                li(c, v0, 1u);
                g.cycles(3);
                if (indice == 1ull) {
                    li(c, v0, 0x43D80000u);
                    g.write32((c.r[sp].w[0] + 176u), c.r[v0].w[0]);
                    li(c, v1, 0x43AA0000u);
                    li(c, v0, c.r[sp].w[0] + 180u);
                    li(c, a1, c.r[sp].w[0] + 176u);
                    g.write32((c.r[v0].w[0]), c.r[v1].w[0]);
                    li(c, v1, 0x3F800000u);
                    li(c, v0, c.r[sp].w[0] + 184u);
                    g.write32((c.r[v0].w[0]), c.r[v1].w[0]);
                    li(c, v0, c.r[sp].w[0] + 188u);
                    g.write32((c.r[v0].w[0]), c.r[v1].w[0]);
                    li(c, v0, g.read32((objeto + 212u)));
                    g.cycles(14);
                    li(c, a0, c.r[v0].w[0] + static_cast<std::uint32_t>(desp));
                    co_await g.invoke(0x0014C5C0u, 0x001D0390u);
                    g.cycles(2);
                } else {
                    li(c, v0, 2u);
                    g.cycles(3);
                    if (indice == 2ull) {
                        li(c, v0, c.r[sp].w[0] + 200u);
                        g.write32((c.r[v0].w[0]), 0u);
                        li(c, v1, 0x3F800000u);
                        li(c, v0, 0x43A80000u);
                        g.write32((c.r[sp].w[0] + 192u), 0u);
                        g.write32((pila_196), c.r[v0].w[0]);
                        li(c, a1, c.r[sp].w[0] + 192u);
                        li(c, v0, c.r[sp].w[0] + 204u);
                        g.write32((c.r[v0].w[0]), c.r[v1].w[0]);
                        li(c, v0, g.read32((objeto + 212u)));
                        g.cycles(12);
                        li(c, a0, c.r[v0].w[0] + static_cast<std::uint32_t>(desp));
                        co_await g.invoke(0x0014C5C0u, 0x001D0350u);
                        g.cycles(2);
                    } else {
                        g.cycles(2);
                        if (indice != 0ull) {
                            g.cycles(2);
                        } else {
                            li(c, v0, 0x43A80000u);
                            li(c, v1, 0x43B50000u);
                            g.write32((pila_212), c.r[v0].w[0]);
                            c.r[v0].d[0] = c.r[v1].d[0] | 32768ull;
                            g.write32((pila_216), 0u);
                            g.write32((c.r[sp].w[0] + 208u), c.r[v0].w[0]);
                            li(c, a1, c.r[sp].w[0] + 208u);
                            li(c, v0, 0x3F800000u);
                            g.write32((pila_220), c.r[v0].w[0]);
                            li(c, v0, g.read32((objeto + 212u)));
                            g.cycles(12);
                            li(c, a0, c.r[v0].w[0] + static_cast<std::uint32_t>(desp));
                            co_await g.invoke(0x0014C5C0u, 0x001D0318u);
                            g.cycles(2);
                        }
                    }
                }
            }
            c.r[v0].d[0] = indice & 1ull;
            g.cycles(3);
            if (c.r[v0].d[0] != 0ull) {
                li(c, a0, g.read32((objeto + 212u)));
                li(c, a1, 0x42D00000u);
                li(c, v1, 0x42CE0000u);
                li(c, v0, 0x42BE0000u);
                li(c, a0, c.r[a0].w[0] + static_cast<std::uint32_t>(desp));
                g.write32((c.r[a0].w[0] + 172u), 0u);
                g.write32((c.r[a0].w[0] + 176u), c.r[a1].w[0]);
                g.write32((c.r[a0].w[0] + 164u), c.r[v1].w[0]);
                g.write32((c.r[a0].w[0] + 168u), c.r[v0].w[0]);
                sumar_001D01C0();
                tabla = g.read32((c.r[a0].w[0] + 8u));
                metodo = g.read32((tabla + 36u));
                g.cycles(21);
                co_await g.invoke(metodo, 0x001D0430u);
                g.cycles(2);
            } else {
                li(c, a0, g.read32((objeto + 212u)));
                li(c, v1, 0x42A60000u);
                li(c, v0, 0x42D00000u);
                li(c, a0, c.r[a0].w[0] + static_cast<std::uint32_t>(desp));
                g.write32((c.r[a0].w[0] + 172u), 0u);
                g.write32((c.r[a0].w[0] + 176u), 0u);
                g.write32((c.r[a0].w[0] + 164u), c.r[v1].w[0]);
                g.write32((c.r[a0].w[0] + 168u), c.r[v0].w[0]);
                sumar_001D01C0();
                tabla = g.read32((c.r[a0].w[0] + 8u));
                metodo = g.read32((tabla + 36u));
                g.cycles(20);
                co_await g.invoke(metodo, 0x001D0488u);
            }
            indice = word(static_cast<std::uint32_t>(indice) + 1u);
            c.r[v1].d[0] = static_cast<std::int64_t>(indice) < static_cast<std::int64_t>(cuenta) ? 1ull : 0ull;
            g.cycles(4);
            desp = word(static_cast<std::uint32_t>(desp) + 384u);
            if (c.r[v1].d[0] == 0ull) {
                break;
            }
            co_await g.loop(0x001D0290u);
        }
        g.cycles(2);
        co_await g.loop(0x001D0248u);
    }
    g.cycles(2);
    g.cycles(11);
    co_return c.r[v0].d[0];
}

// FUN_001D04D0: reserva 4 bytes, guarda ahi a1 y los pone en +220; reserva 976 bytes, llama a FUN_003322B0 si no son nulos y los
// pone en +216. Arma datos en la pila, llama a get_game_001363C0, file_request_construct_00154D40, FUN_00153FE0, FUN_00154110,
// FUN_00154CD0, FUN_0025CB70 y FUN_00331E70, y despues a los metodos +180 y +372 del objeto de +216.
Task FUN_001D04D0(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t valorA;
    std::uint32_t valorB;
    std::uint32_t valorC;
    std::uint64_t valor;
    std::uint64_t arg2;
    std::uint64_t objeto;
    std::uint32_t bloque128;
    std::uint64_t valor220;
    std::uint64_t indice;
    objeto = c.r[a0].d[0];
    arg2 = c.r[a2].d[0];
    valor = c.r[a1].d[0];
    g.cycles(13);
    li(c, a0, 4u);
    co_await g.invoke(0x00100590u, 0x001D0504u);
    g.cycles(2);
    if (c.r[v0].d[0] != 0ull) {
        g.cycles(2);
        g.write32((c.r[v0].w[0]), static_cast<std::uint32_t>(valor));
        co_await g.loop(0x001D050Cu);
    }
    g.write32((static_cast<std::uint32_t>(objeto) + 220u), c.r[v0].w[0]);
    g.cycles(3);
    li(c, a0, 976u);
    co_await g.invoke(0x00100590u, 0x001D0518u);
    g.cycles(2);
    const bool creado = c.r[v0].d[0] != 0ull;
    valor = c.r[v0].d[0];
    if (creado) {
        c.r[a0].d[0] = valor;
        g.cycles(3);
        li(c, a1, 1u);
        co_await g.invoke(0x003322B0u, 0x001D052Cu);
    }
    g.write32((static_cast<std::uint32_t>(objeto) + 216u), static_cast<std::uint32_t>(valor));
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x00480000u);
    valorC = g.read32((c.r[v0].w[0] - 28336u));
    li(c, a0, c.r[sp].w[0] + 184u);
    valorB = 0u;
    c.r[v1].sd[0] = static_cast<std::int32_t>(0x00480000u);
    g.write32((c.r[sp].w[0] + 160u), 0u);
    g.write32((c.r[sp].w[0] + 164u), 0u);
    g.write32((c.r[sp].w[0] + 168u), 0u);
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x00480000u);
    valorA = g.read32((c.r[v0].w[0] - 28332u));
    valorB = fp::ee::add(c.fcr31, valorC, valorB);
    g.write32((c.r[sp].w[0] + 176u), valorB);
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x41C00000u);
    c.f[0] = c.r[v0].w[0];
    valorB = g.read32((c.r[gp].w[0] - 31744u));
    c.f[0] = fp::ee::add(c.fcr31, valorA, c.f[0]);
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x3F800000u);
    g.write32((c.r[sp].w[0] + 188u), c.r[v0].w[0]);
    g.write32((c.r[sp].w[0] + 172u), c.r[v0].w[0]);
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x00480000u);
    g.write32((c.r[sp].w[0] + 180u), c.f[0]);
    c.f[0] = g.read32((c.r[v0].w[0] - 28372u));
    g.write32((c.r[a0].w[0]), valorB);
    valorA = g.read32((c.r[v1].w[0] - 28376u));
    ld128((c.r[sp].w[0] + 176u) & ~15u, c.r[v0]);
    g.write32((c.r[sp].w[0] + 204u), c.f[0]);
    g.write32((c.r[sp].w[0] + 200u), valorA);
    g.cycles(30);
    st128((c.r[sp].w[0] + 160u) & ~15u, c.r[v0]);
    co_await g.invoke(0x001363C0u, 0x001D05A4u);
    valor = word(g.read32((c.r[v0].w[0])));
    indice = g.read16((c.r[gp].w[0] - 28960u));
    valor220 = word(g.read32((static_cast<std::uint32_t>(objeto) + 220u)));
    g.cycles(5);
    li(c, a0, c.r[sp].w[0] + 112u);
    co_await g.invoke(0x00154D40u, 0x001D05B8u);
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x004C0000u);
    bloque128 = c.r[sp].w[0] + 128u;
    li(c, v0, c.r[v0].w[0] - 22960u);
    g.write32((c.r[sp].w[0] + 132u), 0u);
    g.write32((c.r[sp].w[0] + 136u), 0u);
    g.write32((bloque128), c.r[v0].w[0]);
    g.write32((c.r[sp].w[0] + 140u), 0u);
    g.write16((c.r[sp].w[0] + 144u), static_cast<std::uint16_t>(0u));
    g.write16((c.r[sp].w[0] + 146u), static_cast<std::uint16_t>(0u));
    li(c, a1, g.read32((static_cast<std::uint32_t>(valor220))));
    g.cycles(12);
    li(c, a0, c.r[sp].w[0] + 112u);
    co_await g.invoke(0x00153FE0u, 0x001D05E8u);
    li(c, v1, g.read32((c.r[sp].w[0] + 132u)));
    c.r[v0].d[0] = indice & 65535ull;
    li(c, a0, c.r[v0].w[0] << 2);
    li(c, v0, g.read32((c.r[sp].w[0] + 136u)));
    li(c, v1, c.r[v1].w[0] + c.r[a0].w[0]);
    li(c, v1, g.read32((c.r[v1].w[0])));
    g.cycles(8);
    valor220 = word(c.r[v0].w[0] + c.r[v1].w[0]);
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x004C0000u);
    li(c, a0, c.r[sp].w[0] + 112u);
    li(c, v0, c.r[v0].w[0] - 22960u);
    g.cycles(5);
    g.write32((bloque128), c.r[v0].w[0]);
    co_await g.invoke(0x00154110u, 0x001D0694u);
    li(c, a0, c.r[sp].w[0] + 112u);
    g.cycles(3);
    c.r[a1].d[0] = 0ull;
    co_await g.invoke(0x00154CD0u, 0x001D06A0u);
    g.cycles(2);
    c.r[a0].d[0] = valor;
    co_await g.loop(0x001D0608u);
    g.cycles(2);
    li(c, a1, 1u);
    co_await g.invoke(0x0025CB70u, 0x001D0610u);
    li(c, a0, g.read32((static_cast<std::uint32_t>(objeto) + 216u)));
    c.r[t0].d[0] = c.r[v0].d[0];
    li(c, t2, g.read32((static_cast<std::uint32_t>(objeto) + 84u)));
    c.r[t1].d[0] = valor220;
    li(c, a1, c.r[sp].w[0] + 160u);
    li(c, a2, c.r[sp].w[0] + 200u);
    g.cycles(8);
    li(c, a3, 1u);
    co_await g.invoke(0x00331E70u, 0x001D0630u);
    li(c, a0, g.read32((static_cast<std::uint32_t>(objeto) + 216u)));
    const std::uint32_t metodo180 = g.read32(g.read32((c.r[a0].w[0] + 768u)) + 180u);
    g.cycles(5);
    c.r[a1].d[0] = arg2 & 65535ull;
    co_await g.invoke(metodo180, 0x001D0644u);
    g.cycles(2);
    co_await g.invoke(0x001363C0u, 0x001D064Cu);
    li(c, a1, g.read32((c.r[v0].w[0] + 8u)));
    g.cycles(3);
    if (c.r[a1].d[0] != 0ull) {
        li(c, a1, c.r[a1].w[0] + 672u);
        g.cycles(1);
    }
    li(c, a0, g.read32((static_cast<std::uint32_t>(objeto) + 216u)));
    const std::uint32_t metodo372 = g.read32(g.read32((c.r[a0].w[0] + 768u)) + 372u);
    g.cycles(5);
    co_await g.invoke(metodo372, 0x001D0670u);
    g.cycles(2);
    g.cycles(8);
    co_return c.r[v0].d[0];
}

// FUN_001D3940: lee la palabra apuntada por a1 (indice) y el id de 16 bits en +24 de la entrada de 28 bytes (lista en
// a0+204); para ids 29..37 usa en su lugar el valor de gp-31964. Con ese id lee una palabra de la tabla 0x003DFF20.
// Si el id no esta en 29..37 y la palabra +4 de ese dato no es cero, crea con metodos virtuales (+12, +32, +20) y
// operator_new_array_00100480 un bloque para la entrada (gp-31848). Si el id no esta en 29..37 y la palabra +8 no es
// cero, crea otro (gp-31844). Despues mira la entrada de indice ^ 1: si su id (resuelto igual) no esta en 29..37 y la
// palabra [[0x003DFF20 + id_otra * 4] + id_propio * 4 + 40] no es cero, crea un tercer bloque (gp-31840). Devuelve
// v0.
Task FUN_001D3940(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t objeto = c.r[a0].w[0];
    const std::uint32_t indice_ptr = c.r[a1].w[0];
    li(c, v1, g.read32((c.r[a0].w[0] + 204u)));
    li(c, a1, g.read32((c.r[a1].w[0])));
    li(c, a0, c.r[a1].w[0] << 3);
    li(c, a0, c.r[a0].w[0] - c.r[a1].w[0]);
    li(c, a0, c.r[a0].w[0] << 2);
    const std::uint32_t entrada = c.r[v1].w[0] + c.r[a0].w[0];

    // Devuelve el metodo en +ranura de la tabla del elemento (36 bytes, indice en gp-desp_gp) de la lista apuntada por base.
    const auto metodo_001D3940 = [&](std::uint32_t desp_gp, std::uint32_t base, std::uint32_t ranura) -> std::uint32_t {
        li(c, a0, g.read32((c.r[gp].w[0] - desp_gp)));
        li(c, v0, g.read32((base)));
        li(c, v1, c.r[a0].w[0] << 3);
        li(c, v1, c.r[v1].w[0] + c.r[a0].w[0]);
        li(c, v1, c.r[v1].w[0] << 2);
        li(c, a0, c.r[v0].w[0] + c.r[v1].w[0]);
        const std::uint32_t tabla = g.read32((c.r[a0].w[0] + 16u));
        return g.read32((tabla + ranura));
    };
    // Guarda v0 en base + indice * 4 + 4, lo vuelve a leer en a1 y devuelve el metodo +20 del elemento.
    const auto guardar_001D3940 = [&](std::uint32_t desp_gp, std::uint32_t base) -> std::uint32_t {
        li(c, v1, g.read32((c.r[gp].w[0] - desp_gp)));
        c.r[a2].d[0] = 0ull;
        li(c, v1, c.r[v1].w[0] << 2);
        li(c, v1, c.r[v1].w[0] + base);
        g.write32((c.r[v1].w[0] + 4u), c.r[v0].w[0]);
        li(c, a1, g.read32((c.r[gp].w[0] - desp_gp)));
        li(c, v1, g.read32((base)));
        li(c, a0, c.r[a1].w[0] << 3);
        li(c, v0, c.r[a1].w[0] << 2);
        li(c, a0, c.r[a0].w[0] + c.r[a1].w[0]);
        li(c, v0, c.r[v0].w[0] + base);
        li(c, a0, c.r[a0].w[0] << 2);
        li(c, a1, g.read32((c.r[v0].w[0] + 4u)));
        li(c, a0, c.r[v1].w[0] + c.r[a0].w[0]);
        const std::uint32_t tabla = g.read32((c.r[a0].w[0] + 16u));
        return g.read32((tabla + 20u));
    };

    c.r[a0].d[0] = g.read16((entrada + 24u));
    c.r[v1].d[0] = c.r[a0].sd[0] < 29ll ? 1ull : 0ull;
    g.cycles(19);
    c.r[a2].d[0] = 0ull;
    if (c.r[v1].d[0] == 0ull) {
        g.cycles(3);
        if (c.r[a0].sd[0] < 38ll) {
            c.r[a2].d[0] = 1ull;
            g.cycles(1);
        }
    }
    g.cycles(2);
    if (c.r[a2].d[0] != 0ull) {
        g.cycles(2);
        li(c, v1, c.r[gp].w[0] - 31964u);
    } else {
        li(c, v1, entrada + 24u);
        g.cycles(1);
    }
    c.r[a1].d[0] = g.read16((c.r[v1].w[0]));
    li(c, a0, 0x003E0000u);
    li(c, a0, c.r[a0].w[0] - 224u);
    const std::uint32_t desp_id = c.r[a1].w[0] << 2;
    c.r[v1].d[0] = c.r[a1].sd[0] < 29ll ? 1ull : 0ull;
    li(c, a0, c.r[a0].w[0] + desp_id);
    const std::uint32_t dato = g.read32((c.r[a0].w[0]));
    g.cycles(9);
    c.r[a2].d[0] = 0ull;
    if (c.r[v1].d[0] == 0ull) {
        g.cycles(3);
        if (c.r[a1].sd[0] < 38ll) {
            g.cycles(2);
            c.r[a2].d[0] = 1ull;
        }
    }
    g.cycles(2);
    if (c.r[a2].d[0] != 0ull) {
        co_await g.loop(0x001D3AB4u);
    } else {
        g.cycles(2);
        li(c, a1, g.read32((dato + 4u)));
        co_await g.loop(0x001D39ECu);
        g.cycles(2);
        if (c.r[a1].d[0] != 0ull) {
            std::uint32_t metodo = metodo_001D3940(31848u, entrada, 12u);
            g.cycles(10);
            co_await g.invoke(metodo, 0x001D3C44u);
            metodo = metodo_001D3940(31848u, entrada, 32u);
            g.cycles(10);
            co_await g.invoke(metodo, 0x001D3C6Cu);
            g.cycles(2);
            c.r[a0].d[0] = c.r[v0].d[0];
            co_await g.invoke(0x00100480u, 0x001D3C74u);
            metodo = guardar_001D3940(31848u, entrada);
            g.cycles(18);
            c.r[a3].d[0] = 0ull;
            co_await g.invoke(metodo, 0x001D3CBCu);
            g.cycles(2);
            li(c, a2, g.read32((indice_ptr)));
            co_await g.loop(0x001D39F8u);
        } else {
            li(c, a2, g.read32((indice_ptr)));
            g.cycles(1);
        }
        li(c, a1, g.read32((dato + 8u)));
        li(c, v1, g.read32((objeto + 204u)));
        li(c, a0, c.r[a2].w[0] << 3);
        li(c, a0, c.r[a0].w[0] - c.r[a2].w[0]);
        li(c, a0, c.r[a0].w[0] << 2);
        g.cycles(7);
        const std::uint32_t entrada_b = c.r[v1].w[0] + c.r[a0].w[0];
        if (c.r[a1].d[0] != 0ull) {
            std::uint32_t metodo = metodo_001D3940(31844u, entrada_b, 12u);
            g.cycles(10);
            co_await g.invoke(metodo, 0x001D3A3Cu);
            metodo = metodo_001D3940(31844u, entrada_b, 32u);
            g.cycles(10);
            co_await g.invoke(metodo, 0x001D3A64u);
            g.cycles(2);
            c.r[a0].d[0] = c.r[v0].d[0];
            co_await g.invoke(0x00100480u, 0x001D3A6Cu);
            metodo = guardar_001D3940(31844u, entrada_b);
            g.cycles(18);
            c.r[a3].d[0] = 0ull;
            co_await g.invoke(metodo, 0x001D3AB4u);
        }
    }

    li(c, a3, g.read32((indice_ptr)));
    li(c, a2, g.read32((objeto + 204u)));
    c.r[a0].d[0] = c.r[a3].d[0] ^ 1ull;
    li(c, v1, c.r[a0].w[0] << 3);
    li(c, v1, c.r[v1].w[0] - c.r[a0].w[0]);
    li(c, v1, c.r[v1].w[0] << 2);
    li(c, a1, c.r[a2].w[0] + c.r[v1].w[0]);
    c.r[a0].d[0] = g.read16((c.r[a1].w[0] + 24u));
    c.r[v1].d[0] = c.r[a0].sd[0] < 29ll ? 1ull : 0ull;
    g.cycles(11);
    c.r[t0].d[0] = 0ull;
    if (c.r[v1].d[0] == 0ull) {
        g.cycles(3);
        if (c.r[a0].sd[0] < 38ll) {
            c.r[t0].d[0] = 1ull;
            g.cycles(1);
        }
    }
    g.cycles(2);
    if (c.r[t0].d[0] != 0ull) {
        g.cycles(2);
        li(c, v1, c.r[gp].w[0] - 31964u);
    } else {
        li(c, v1, c.r[a1].w[0] + 24u);
        g.cycles(1);
    }
    c.r[a0].d[0] = g.read16((c.r[v1].w[0]));
    c.r[v1].d[0] = c.r[a0].sd[0] < 29ll ? 1ull : 0ull;
    g.cycles(4);
    c.r[a1].d[0] = 0ull;
    if (c.r[v1].d[0] == 0ull) {
        g.cycles(3);
        if (c.r[a0].sd[0] < 38ll) {
            c.r[a1].d[0] = 1ull;
            g.cycles(1);
        }
    }
    g.cycles(2);
    if (c.r[a1].d[0] != 0ull) {
        g.cycles(1);
        g.cycles(7);
        co_return c.r[v0].d[0];
    }
    c.r[v1].d[0] = c.r[a0].d[0] & 65535ull;
    li(c, a0, 0x003E0000u);
    li(c, a1, c.r[v1].w[0] << 2);
    li(c, a0, c.r[a0].w[0] - 224u);
    li(c, v1, c.r[a3].w[0] << 3);
    li(c, a0, c.r[a0].w[0] + c.r[a1].w[0]);
    li(c, v1, c.r[v1].w[0] - c.r[a3].w[0]);
    li(c, a0, g.read32((c.r[a0].w[0])));
    li(c, v1, c.r[v1].w[0] << 2);
    const std::uint32_t entrada_propia = c.r[a2].w[0] + c.r[v1].w[0];
    li(c, v1, desp_id + c.r[a0].w[0]);
    li(c, a1, g.read32((c.r[v1].w[0] + 40u)));
    g.cycles(14);
    if (c.r[a1].d[0] == 0ull) {
        g.cycles(1);
        g.cycles(7);
        co_return c.r[v0].d[0];
    }
    std::uint32_t metodo = metodo_001D3940(31840u, entrada_propia, 12u);
    g.cycles(10);
    co_await g.invoke(metodo, 0x001D3B8Cu);
    metodo = metodo_001D3940(31840u, entrada_propia, 32u);
    g.cycles(10);
    co_await g.invoke(metodo, 0x001D3BB4u);
    g.cycles(2);
    c.r[a0].d[0] = c.r[v0].d[0];
    co_await g.invoke(0x00100480u, 0x001D3BBCu);
    metodo = guardar_001D3940(31840u, entrada_propia);
    g.cycles(18);
    c.r[a3].d[0] = 0ull;
    co_await g.invoke(metodo, 0x001D3C04u);
    g.cycles(2);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_001D3CF0: si +284 no es negativo llama a FUN_001CF3B0 con su entrada de 40 bytes. Si +244 lleva a un puntero no nulo en
// +16632, limpia +36 de este y llama a FUN_0034B180. Si +288 no es negativo llama a FUN_001CF3B0 igual que con +284. Escribe
// -1 en +288 y +284. Luego, segun cada puntero, libera o llama a funciones con los bloques +224, +204, +232, +236, +200,
// +212, +216 y +220 y los pone en 0; tambien llama a FUN_001B56C0 con el objeto.
Task FUN_001D3CF0(Guest &g) {
    Cpu &c = *g.c;
    std::uint64_t objeto = 0;
    std::uint64_t id284 = 0;
    std::uint64_t id288 = 0;
    std::uint64_t bloque224 = 0;
    std::uint64_t desplazamiento = 0;
    std::uint64_t indice = 0;
    g.write32((c.r[sp].w[0] + 76u), 0u);
    id284 = word(g.read32((c.r[a0].w[0] + 284u)));
    g.cycles(9);
    objeto = c.r[a0].d[0];
    co_await g.invoke(0x001363C0u, 0x001D3D14u);
    g.cycles(2);
    co_await g.invoke(0x001363C0u, 0x001D3D1Cu);
    g.cycles(2);
    li(c, v0, g.read32((c.r[v0].w[0] + juego::reproductor_flujos)));
    if (static_cast<std::int64_t>(id284) >= 0) {
        li(c, v0, g.read32((c.r[v0].w[0] + 4u)));
        li(c, v1, static_cast<std::uint32_t>(id284) << 2);
        li(c, v1, c.r[v1].w[0] + static_cast<std::uint32_t>(id284));
        li(c, a1, c.r[sp].w[0] + 76u);
        li(c, v1, c.r[v1].w[0] << 3);
        g.cycles(7);
        li(c, a0, c.r[v0].w[0] + c.r[v1].w[0]);
        co_await g.invoke(0x001CF3B0u, 0x001D3EC4u);
        g.cycles(2);
        li(c, v0, g.read32((static_cast<std::uint32_t>(objeto) + 244u)));
        co_await g.loop(0x001D3D28u);
    } else {
        li(c, v0, g.read32((static_cast<std::uint32_t>(objeto) + 244u)));
        g.cycles(1);
    }
    g.cycles(2);
    if (c.r[v0].d[0] != 0ull) {
        li(c, v0, g.read32((c.r[v0].w[0] + 16632u)));
        g.cycles(3);
        if (c.r[v0].d[0] != 0ull) {
            g.write32((c.r[v0].w[0] + 36u), 0u);
            li(c, a1, g.read32((c.r[v0].w[0] + 36u)));
            g.cycles(4);
            li(c, a0, c.r[v0].w[0] + 36u);
            if (c.r[a1].d[0] != 0ull) {
                c.r[v0].d[0] = g.read16((c.r[a1].w[0] + 14u));
                g.cycles(3);
                if (c.r[v0].d[0] == 0ull) {
                    c.r[v1].d[0] = c.r[v0].d[0] | 1ull;
                    li(c, v0, c.r[a1].w[0] + 32u);
                    g.write16((c.r[a1].w[0] + 14u), static_cast<std::uint16_t>(c.r[v1].w[0]));
                    g.write32((c.r[a1].w[0] + 28u), c.r[v0].w[0]);
                    g.cycles(4);
                }
            }
            g.cycles(2);
            co_await g.invoke(0x0034B180u, 0x001D3D70u);
        }
    }
    g.write32((c.r[sp].w[0] + 72u), 0u);
    g.cycles(3);
    id288 = word(g.read32((static_cast<std::uint32_t>(objeto) + 288u)));
    co_await g.invoke(0x001363C0u, 0x001D3D7Cu);
    g.cycles(2);
    co_await g.invoke(0x001363C0u, 0x001D3D84u);
    g.cycles(2);
    li(c, v0, g.read32((c.r[v0].w[0] + juego::reproductor_flujos)));
    if (static_cast<std::int64_t>(id288) >= 0) {
        li(c, v0, g.read32((c.r[v0].w[0] + 4u)));
        li(c, v1, static_cast<std::uint32_t>(id288) << 2);
        li(c, v1, c.r[v1].w[0] + static_cast<std::uint32_t>(id288));
        li(c, a1, c.r[sp].w[0] + 72u);
        li(c, v1, c.r[v1].w[0] << 3);
        g.cycles(7);
        li(c, a0, c.r[v0].w[0] + c.r[v1].w[0]);
        co_await g.invoke(0x001CF3B0u, 0x001D3EE8u);
        g.cycles(2);
        li(c, v0, 0u - 1u);
        co_await g.loop(0x001D3D90u);
    } else {
        li(c, v0, 0u - 1u);
        g.cycles(1);
    }
    g.write32((static_cast<std::uint32_t>(objeto) + 288u), c.r[v0].w[0]);
    g.write32((static_cast<std::uint32_t>(objeto) + 284u), c.r[v0].w[0]);
    bloque224 = word(g.read32((static_cast<std::uint32_t>(objeto) + 224u)));
    g.cycles(5);
    if (bloque224 != 0ull) {
        li(c, a0, g.read32((static_cast<std::uint32_t>(bloque224) + 16u)));
        g.cycles(3);
        if (c.r[a0].d[0] != 0ull) {
            g.write32((c.r[a0].w[0]), 0u);
            g.write32((c.r[a0].w[0] + 4u), 0u);
            g.cycles(4);
            g.write32((c.r[a0].w[0] + 8u), 0u);
            co_await g.invoke(0x00100400u, 0x001D3DC0u);
        }
        g.write32((static_cast<std::uint32_t>(bloque224) + 16u), 0u);
        li(c, a0, g.read32((static_cast<std::uint32_t>(bloque224) + 12u)));
        g.cycles(4);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t tabla = g.read32((c.r[a0].w[0] + 36u));
            const std::uint32_t metodo = g.read32(tabla + 8u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(metodo, 0x001D3DE0u);
        }
        g.write32((static_cast<std::uint32_t>(bloque224) + 12u), 0u);
        li(c, a0, g.read32((static_cast<std::uint32_t>(bloque224) + 8u)));
        g.cycles(4);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t tabla2 = g.read32((c.r[a0].w[0] + 16u));
            const std::uint32_t metodo2 = g.read32(tabla2 + 8u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(metodo2, 0x001D3E00u);
        }
        g.write32((static_cast<std::uint32_t>(bloque224) + 8u), 0u);
        g.cycles(1);
    }
    li(c, v0, g.read32((static_cast<std::uint32_t>(objeto) + 204u)));
    g.cycles(3);
    if (c.r[v0].d[0] != 0ull) {
        indice = 0ull;
        desplazamiento = 0ull;
        g.cycles(2);
        for (;;) {
            li(c, v0, g.read32((static_cast<std::uint32_t>(objeto) + 204u)));
            li(c, v0, c.r[v0].w[0] + static_cast<std::uint32_t>(desplazamiento));
            g.cycles(4);
            li(c, a0, g.read32((c.r[v0].w[0] + 20u)));
            co_await g.invoke(0x00100380u, 0x001D3F08u);
            li(c, v1, g.read32((static_cast<std::uint32_t>(objeto) + 204u)));
            indice = word(static_cast<std::uint32_t>(indice) + 1u);
            c.r[v0].d[0] = static_cast<std::int64_t>(indice) < 2ll ? 1ull : 0ull;
            li(c, v1, c.r[v1].w[0] + static_cast<std::uint32_t>(desplazamiento));
            g.write32((c.r[v1].w[0] + 20u), 0u);
            g.cycles(7);
            const bool seguir = c.r[v0].d[0] != 0ull;
            desplazamiento = word(static_cast<std::uint32_t>(desplazamiento) + 28u);
            if (!seguir) break;
            co_await g.loop(0x001D3EF8u);
        }
        g.cycles(2);
        li(c, a0, g.read32((static_cast<std::uint32_t>(objeto) + 232u)));
        co_await g.loop(0x001D3E14u);
    } else {
        li(c, a0, g.read32((static_cast<std::uint32_t>(objeto) + 232u)));
        g.cycles(1);
    }
    g.cycles(2);
    if (c.r[a0].d[0] != 0ull) {
        const std::uint32_t tabla3 = g.read32((c.r[a0].w[0] + 12u));
        const std::uint32_t metodo3 = g.read32(tabla3 + 8u);
        g.cycles(4);
        li(c, a1, 1u);
        co_await g.invoke(metodo3, 0x001D3E2Cu);
    }
    c.r[a0].d[0] = objeto;
    g.cycles(3);
    g.write32((static_cast<std::uint32_t>(objeto) + 232u), 0u);
    co_await g.invoke(0x001B56C0u, 0x001D3E38u);
    g.cycles(2);
    li(c, a0, g.read32((static_cast<std::uint32_t>(objeto) + 236u)));
    co_await g.invoke(0x00100380u, 0x001D3E40u);
    g.write32((static_cast<std::uint32_t>(objeto) + 236u), 0u);
    li(c, a0, g.read32((static_cast<std::uint32_t>(objeto) + 200u)));
    g.cycles(4);
    if (c.r[a0].d[0] != 0ull) {
        const std::uint32_t tabla4 = g.read32((c.r[a0].w[0] + 68u));
        const std::uint32_t metodo4 = g.read32(tabla4 + 8u);
        g.cycles(4);
        li(c, a1, 1u);
        co_await g.invoke(metodo4, 0x001D3E60u);
    }
    g.write32((static_cast<std::uint32_t>(objeto) + 200u), 0u);
    c.r[a1].sd[0] = static_cast<std::int32_t>(0x00150000u);
    li(c, a0, g.read32((static_cast<std::uint32_t>(objeto) + 212u)));
    g.cycles(5);
    li(c, a1, c.r[a1].w[0] - 16208u);
    co_await g.invoke(0x00101F90u, 0x001D3E74u);
    g.write32((static_cast<std::uint32_t>(objeto) + 212u), 0u);
    li(c, a0, g.read32((static_cast<std::uint32_t>(objeto) + 216u)));
    g.cycles(4);
    if (c.r[a0].d[0] != 0ull) {
        const std::uint32_t tabla5 = g.read32((c.r[a0].w[0] + 768u));
        const std::uint32_t metodo5 = g.read32(tabla5 + 156u);
        g.cycles(4);
        li(c, a1, 1u);
        co_await g.invoke(metodo5, 0x001D3E94u);
    }
    g.write32((static_cast<std::uint32_t>(objeto) + 216u), 0u);
    g.cycles(3);
    li(c, a0, g.read32((static_cast<std::uint32_t>(objeto) + 220u)));
    co_await g.invoke(0x00100400u, 0x001D3EA0u);
    g.cycles(2);
    g.write32((static_cast<std::uint32_t>(objeto) + 220u), 0u);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_001D42A0: a0 = objeto, a1 = puntero del que lee un numero, a2 y a3 = parametros. Escribe objeto+344, +348 y +244, llama a
// fighter_play_motion_002A6AA0, FUN_00100270, FUN_001892C0 y un metodo por tabla. Pide 72 bytes con operator_new_00100590 (si no es
// cero llama a FUN_001B8B50), guarda el puntero en objeto+200 y llama a 001B8AF0, 001B7210, 00154D40, 00153FE0, 001B3C60, 001B7670,
// 001B6F00, 00154110 y 00154CD0, varias con una zona en sp+112. Despues llama a 001D5A00 y 001D5900 y pone a cero objeto+292,
// +304 y +308.
Task FUN_001D42A0(Guest &g) {
    Cpu &c = *g.c;
    c.f[12] = 0u;
    const std::uint64_t objeto = c.r[a0].d[0];
    const std::uint64_t param_a2 = c.r[a2].d[0];
    const std::uint64_t param_a3 = c.r[a3].d[0];
    g.write32((c.r[a0].w[0] + 344u), 0u);
    c.r[a2].d[0] = 0ull;
    g.write32((c.r[a0].w[0] + 348u), 0u);
    g.write32((c.r[a0].w[0] + 244u), static_cast<std::uint32_t>(param_a2));
    const std::uint32_t numero = g.read32((c.r[a1].w[0]));
    li(c, a0, g.read32((c.r[a0].w[0] + 244u)));
    g.cycles(20);
    c.r[a1].d[0] = 0ull;
    co_await g.invoke(0x002A6AA0u, 0x001D42F0u);
    li(c, v0, g.read32((static_cast<std::uint32_t>(objeto) + 224u)));
    li(c, v0, g.read32((c.r[v0].w[0])));
    li(c, v1, g.read32((c.r[v0].w[0] + 24u)));
    li(c, v0, g.read32((c.r[v0].w[0] + 20u)));
    li(c, v0, g.read32((c.r[v0].w[0])));
    const std::uint64_t recurso = word(c.r[v1].w[0] + c.r[v0].w[0]);
    g.cycles(8);
    li(c, a0, g.read32((static_cast<std::uint32_t>(recurso) + 8u)));
    co_await g.invoke(0x00100270u, 0x001D4310u);
    g.write32((static_cast<std::uint32_t>(objeto) + 236u), c.r[v0].w[0]);
    li(c, a1, g.read32((static_cast<std::uint32_t>(objeto) + 236u)));
    g.cycles(4);
    c.r[a0].d[0] = recurso;
    co_await g.invoke(0x001892C0u, 0x001D4320u);
    const std::uint32_t tabla_001D4334 = g.read32((static_cast<std::uint32_t>(objeto) + 192u));
    li(c, a1, g.read32((static_cast<std::uint32_t>(objeto) + 236u)));
    const std::uint32_t metodo_001D4334 = g.read32(tabla_001D4334 + 44u);
    g.cycles(5);
    c.r[a0].d[0] = objeto;
    co_await g.invoke(metodo_001D4334, 0x001D4334u);
    g.cycles(2);
    li(c, a0, 72u);
    co_await g.invoke(0x00100590u, 0x001D433Cu);
    g.cycles(2);
    const std::uint64_t nuevo = c.r[v0].d[0];
    if (nuevo != 0ull) {
        g.cycles(2);
        c.r[a0].d[0] = nuevo;
        co_await g.invoke(0x001B8B50u, 0x001D434Cu);
    }
    g.write32((static_cast<std::uint32_t>(objeto) + 200u), static_cast<std::uint32_t>(nuevo));
    g.cycles(3);
    li(c, a0, g.read32((static_cast<std::uint32_t>(objeto) + 200u)));
    co_await g.invoke(0x001B8AF0u, 0x001D4358u);
    li(c, a0, g.read32((static_cast<std::uint32_t>(objeto) + 200u)));
    g.cycles(3);
    li(c, a1, 1u);
    co_await g.invoke(0x001B7210u, 0x001D4364u);
    const std::uint64_t dato_236 = word(g.read32((static_cast<std::uint32_t>(objeto) + 236u)));
    const std::uint64_t zona_112 = word(c.r[sp].w[0] + 112u);
    g.cycles(4);
    c.r[a0].d[0] = zona_112;
    co_await g.invoke(0x00154D40u, 0x001D4374u);
    c.r[a1].d[0] = dato_236;
    const std::uint32_t zona_128 = c.r[sp].w[0] + 128u;
    li(c, v0, 0x004C0000u - 22960u);
    c.r[a0].d[0] = zona_112;
    g.cycles(7);
    g.write32(zona_128, c.r[v0].w[0]);
    co_await g.invoke(0x00153FE0u, 0x001D4390u);
    g.cycles(2);
    c.r[a1].d[0] = param_a2;
    if (param_a2 != 0ull) {
        li(c, a1, static_cast<std::uint32_t>(param_a2) + 192u);
        g.cycles(1);
    }
    g.cycles(2);
    c.r[a0].d[0] = objeto;
    co_await g.invoke(0x001B3C60u, 0x001D43A4u);
    g.cycles(2);
    c.r[a1].d[0] = param_a2;
    if (param_a2 != 0ull) {
        li(c, a1, static_cast<std::uint32_t>(param_a2) + 192u);
        g.cycles(1);
    }
    li(c, a0, g.read32((static_cast<std::uint32_t>(objeto) + 200u)));
    g.cycles(3);
    c.r[a2].d[0] = 0ull;
    co_await g.invoke(0x001B7670u, 0x001D43BCu);
    li(c, a0, g.read32((static_cast<std::uint32_t>(objeto) + 200u)));
    c.r[t1].d[0] = param_a3;
    li(c, v0, g.read32((static_cast<std::uint32_t>(objeto) + 204u)));
    li(c, v1, numero * 28u);
    li(c, a1, c.r[gp].w[0] - 31856u);
    li(c, a2, c.r[gp].w[0] - 31852u);
    li(c, t0, c.r[sp].w[0] + 112u);
    li(c, v0, c.r[v0].w[0] + c.r[v1].w[0]);
    li(c, v0, g.read32((c.r[v0].w[0])));
    li(c, v1, g.read32((c.r[v0].w[0] + 132u)));
    li(c, v0, g.read32((c.r[v0].w[0] + 128u)));
    li(c, v0, g.read32((c.r[v0].w[0])));
    g.cycles(16);
    li(c, a3, c.r[v1].w[0] + c.r[v0].w[0]);
    co_await g.invoke(0x001B6F00u, 0x001D43FCu);
    g.cycles(2);
    li(c, a0, c.r[sp].w[0] + 112u);
    li(c, v0, 0x004C0000u - 22960u);
    g.cycles(4);
    g.write32(zona_128, c.r[v0].w[0]);
    co_await g.invoke(0x00154110u, 0x001D4448u);
    li(c, a0, c.r[sp].w[0] + 112u);
    g.cycles(3);
    c.r[a1].d[0] = 0ull;
    co_await g.invoke(0x00154CD0u, 0x001D4454u);
    g.cycles(2);
    li(c, a0, g.read32((static_cast<std::uint32_t>(objeto) + 224u)));
    co_await g.loop(0x001D4404u);
    li(c, a1, g.read32((static_cast<std::uint32_t>(objeto) + 96u)));
    li(c, a2, g.read32((static_cast<std::uint32_t>(objeto) + 84u)));
    g.cycles(4);
    c.r[a3].d[0] = g.read16((static_cast<std::uint32_t>(param_a2) + 1088u));
    co_await g.invoke(0x001D5A00u, 0x001D4414u);
    li(c, v0, g.read32((static_cast<std::uint32_t>(objeto) + 96u)));
    li(c, a1, g.read32((static_cast<std::uint32_t>(objeto) + 84u)));
    li(c, a2, g.read32((c.r[v0].w[0])));
    g.cycles(5);
    li(c, a0, g.read32((static_cast<std::uint32_t>(objeto) + 224u)));
    co_await g.invoke(0x001D5900u, 0x001D4428u);
    g.write32((static_cast<std::uint32_t>(objeto) + 304u), 0u);
    g.write32((static_cast<std::uint32_t>(objeto) + 308u), 0u);
    g.cycles(4);
    g.write32((static_cast<std::uint32_t>(objeto) + 292u), 0u);
    g.cycles(9);
    co_return c.r[v0].d[0];
}

// FUN_001D4EA0: devuelve 1 si el metodo +24 de [[a0+224]] o de alguno de los elementos activos (2 bloques de 4 elementos de 36
// bytes, a partir de +204) devuelve distinto de 0; a los que devuelven 0 les llama el metodo +28. Si el byte +336 no es 0 llama 4
// veces a FUN_00153FE0 y lo borra. Si +240 no es 0 y el metodo +24 de su +4 devuelve distinto de 0, devuelve 1; si no, y ese +4 no es 0,
// reserva 24 bytes, llama a FUN_002242F0 y FUN_002240F0, llama al metodo +8 del +4 anterior y lo borra. En esos casos devuelve 0.
Task FUN_001D4EA0(Guest &g) {
    Cpu &c = *g.c;
    std::uint64_t desplazamiento36;
    std::uint64_t desplazamiento28;
    std::uint64_t indice4;
    std::uint64_t entrada;
    std::uint64_t indice;
    std::uint64_t objeto;
    li(c, v0, g.read32((c.r[a0].w[0] + 224u)));
    g.cycles(11);
    objeto = c.r[a0].d[0];
    if (c.r[v0].d[0] != 0ull) {
        li(c, a0, g.read32((c.r[v0].w[0])));
        g.cycles(3);
        bool respondio = false;
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t metodo = g.read32(g.read32((c.r[a0].w[0] + 16u)) + 24u);
            g.cycles(4);
            co_await g.invoke(metodo, 0x001D4EE8u);
            g.cycles(2);
            if (c.r[v0].d[0] != 0ull) {
                c.r[v0].d[0] = 1ull;
                g.cycles(1);
                respondio = true;
            }
        }
        if (!respondio) {
            g.cycles(2);
            c.r[v0].d[0] = 0ull;
            co_await g.loop(0x001D4EF4u);
        }
        g.cycles(2);
        if (c.r[v0].d[0] != 0ull) {
            g.cycles(2);
            li(c, v0, 1u);
            g.cycles(9);
            co_return c.r[v0].d[0];
        }
    }
    li(c, v0, g.read32((static_cast<std::uint32_t>(objeto) + 204u)));
    g.cycles(3);
    if (c.r[v0].d[0] != 0ull) {
        indice = 0ull;
        desplazamiento28 = 0ull;
        g.cycles(2);
        for (;;) {
            li(c, v0, g.read32((static_cast<std::uint32_t>(objeto) + 204u)));
            entrada = word(c.r[v0].w[0] + static_cast<std::uint32_t>(desplazamiento28));
            li(c, v0, g.read32((static_cast<std::uint32_t>(entrada))));
            g.cycles(5);
            bool cortado = false;
            if (c.r[v0].d[0] != 0ull) {
                indice4 = 0ull;
                desplazamiento36 = 0ull;
                g.cycles(3);
                for (;;) {
                    li(c, v0, g.read32((static_cast<std::uint32_t>(entrada))));
                    li(c, a0, c.r[v0].w[0] + static_cast<std::uint32_t>(desplazamiento36));
                    c.r[v0].d[0] = g.read8((c.r[a0].w[0]));
                    g.cycles(5);
                    if (c.r[v0].d[0] == 0ull) {
                        g.cycles(1);
                    } else {
                        const std::uint32_t metodo = g.read32(g.read32((c.r[a0].w[0] + 16u)) + 24u);
                        g.cycles(4);
                        co_await g.invoke(metodo, 0x001D5088u);
                        g.cycles(2);
                        if (c.r[v0].d[0] != 0ull) {
                            g.cycles(2);
                            c.r[v0].d[0] = 1ull;
                            co_await g.loop(0x001D4F70u);
                            cortado = true;
                            break;
                        }
                        li(c, v0, g.read32((static_cast<std::uint32_t>(entrada))));
                        li(c, a0, c.r[v0].w[0] + static_cast<std::uint32_t>(desplazamiento36));
                        const std::uint32_t metodo28 = g.read32(g.read32((c.r[a0].w[0] + 16u)) + 28u);
                        g.cycles(6);
                        co_await g.invoke(metodo28, 0x001D50A8u);
                        g.cycles(2);
                        co_await g.loop(0x001D4F58u);
                    }
                    indice4 = word(static_cast<std::uint32_t>(indice4) + 1u);
                    c.r[v0].d[0] = static_cast<std::int64_t>(indice4) < 4ll ? 1ull : 0ull;
                    g.cycles(4);
                    desplazamiento36 = word(static_cast<std::uint32_t>(desplazamiento36) + 36u);
                    if (c.r[v0].d[0] == 0ull) break;
                    co_await g.loop(0x001D4F40u);
                }
            }
            if (!cortado) {
                c.r[v0].d[0] = 0ull;
                g.cycles(2);
            }
            g.cycles(2);
            if (c.r[v0].d[0] != 0ull) {
                g.cycles(2);
                li(c, v0, 1u);
                g.cycles(9);
                co_return c.r[v0].d[0];
            }
            indice = word(static_cast<std::uint32_t>(indice) + 1u);
            c.r[v0].d[0] = static_cast<std::int64_t>(indice) < 2ll ? 1ull : 0ull;
            g.cycles(4);
            desplazamiento28 = word(static_cast<std::uint32_t>(desplazamiento28) + 28u);
            if (c.r[v0].d[0] == 0ull) break;
            co_await g.loop(0x001D4F20u);
        }
        c.r[v0].d[0] = g.read8((static_cast<std::uint32_t>(objeto) + 336u));
        g.cycles(3);
        if (c.r[v0].d[0] != 0ull) {
            // Aqui entrada apunta dentro del bloque de objeto+204 y avanza de 4 en 4.
            entrada = word(g.read32((static_cast<std::uint32_t>(objeto) + 204u)));
            indice4 = 0ull;
            desplazamiento36 = 0ull;
            const std::uint64_t base28 = word(static_cast<std::uint32_t>(entrada) + 28u);
            g.cycles(4);
            for (;;) {
                li(c, v0, g.read32((static_cast<std::uint32_t>(base28))));
                li(c, a1, g.read32((static_cast<std::uint32_t>(entrada) + 4u)));
                g.cycles(4);
                li(c, a0, c.r[v0].w[0] + static_cast<std::uint32_t>(desplazamiento36));
                co_await g.invoke(0x00153FE0u, 0x001D4FB4u);
                indice4 = word(static_cast<std::uint32_t>(indice4) + 1u);
                entrada = word(static_cast<std::uint32_t>(entrada) + 4u);
                c.r[v0].d[0] = static_cast<std::int64_t>(indice4) < 4ll ? 1ull : 0ull;
                g.cycles(5);
                const bool sigue = c.r[v0].d[0] != 0ull;
                desplazamiento36 = word(static_cast<std::uint32_t>(desplazamiento36) + 36u);
                if (!sigue) break;
                co_await g.loop(0x001D4FA4u);
            }
            g.write8((static_cast<std::uint32_t>(objeto) + 336u), static_cast<std::uint8_t>(0u));
            g.cycles(1);
        }
    }
    li(c, v0, g.read32((static_cast<std::uint32_t>(objeto) + 240u)));
    g.cycles(3);
    if (c.r[v0].d[0] == 0ull) {
        g.cycles(2);
        c.r[v0].d[0] = 0ull;
        g.cycles(9);
        co_return c.r[v0].d[0];
    }
    li(c, a0, g.read32((c.r[v0].w[0] + 4u)));
    g.cycles(3);
    bool respondio240 = false;
    if (c.r[a0].d[0] != 0ull) {
        const std::uint32_t metodo = g.read32(g.read32((c.r[a0].w[0] + 16u)) + 24u);
        g.cycles(4);
        co_await g.invoke(metodo, 0x001D4FF4u);
        g.cycles(2);
        if (c.r[v0].d[0] != 0ull) {
            c.r[v0].d[0] = 1ull;
            g.cycles(1);
            respondio240 = true;
        }
    }
    if (!respondio240) {
        g.cycles(2);
        c.r[v0].d[0] = 0ull;
        co_await g.loop(0x001D5000u);
    }
    g.cycles(2);
    if (c.r[v0].d[0] != 0ull) {
        li(c, v0, 1u);
        g.cycles(1);
        g.cycles(9);
        co_return c.r[v0].d[0];
    }
    const std::uint64_t bloque240 = word(g.read32((static_cast<std::uint32_t>(objeto) + 240u)));
    li(c, v0, g.read32((static_cast<std::uint32_t>(bloque240) + 4u)));
    g.cycles(4);
    const bool hay_anterior = c.r[v0].d[0] != 0ull;
    const std::uint64_t valor84 = word(g.read32((static_cast<std::uint32_t>(objeto) + 84u)));
    if (hay_anterior) {
        g.cycles(2);
        li(c, a0, 24u);
        co_await g.invoke(0x00100590u, 0x001D5020u);
        g.cycles(2);
        const bool creado = c.r[v0].d[0] != 0ull;
        const std::uint64_t nuevo = c.r[v0].d[0];
        if (creado) {
            g.cycles(2);
            c.r[a0].d[0] = nuevo;
            co_await g.invoke(0x002242F0u, 0x001D5030u);
        }
        g.write32((static_cast<std::uint32_t>(bloque240) + 8u), static_cast<std::uint32_t>(nuevo));
        c.r[a2].d[0] = valor84;
        li(c, a0, g.read32((static_cast<std::uint32_t>(bloque240) + 8u)));
        li(c, a3, c.r[gp].w[0] - 31980u);
        li(c, a1, g.read32((static_cast<std::uint32_t>(bloque240))));
        li(c, t0, c.r[gp].w[0] - 31976u);
        g.cycles(8);
        c.r[t1].d[0] = 0ull;
        co_await g.invoke(0x002240F0u, 0x001D5050u);
        li(c, a0, g.read32((static_cast<std::uint32_t>(bloque240) + 4u)));
        g.cycles(3);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t metodo = g.read32(g.read32((c.r[a0].w[0] + 16u)) + 8u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(metodo, 0x001D506Cu);
        }
        g.write32((static_cast<std::uint32_t>(bloque240) + 4u), 0u);
        g.cycles(1);
    }
    g.cycles(2);
    c.r[v0].d[0] = 0ull;
    g.cycles(9);
    co_return c.r[v0].d[0];
}

// FUN_001D5A00: recibe a0 (objeto), a1 y a3 (indice, 16 bits); la entrada es la palabra leida en a1+12 mas indice *
// 64. Pide 1136 bytes a operator_new_00100590; si no es nulo llama a FUN_0013EF40, sprite_construct_0014C240,
// FUN_00151450 y FUN_00319160 y escribe punteros de tablas y desplazamientos. Guarda el puntero en objeto+8, llama
// por tabla, llama a sprite_set_position_0014C5C0, escribe en (objeto+8)->(+0) valores calculados con los u16 +52 y
// +54 de la entrada, llama a FUN_0015F010 y termina con otra llamada por tabla.
Task FUN_001D5A00(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t metodo;
    c.r[v0].d[0] = c.r[a3].d[0] & 65535ull;
    li(c, v1, c.r[v0].w[0] << 6);
    const std::uint64_t objeto = c.r[a0].d[0];
    li(c, a0, 1136u);
    li(c, v0, g.read32((c.r[a1].w[0] + 12u)));
    g.cycles(13);
    const std::uint32_t entrada = c.r[v0].w[0] + c.r[v1].w[0];
    co_await g.invoke(0x00100590u, 0x001D5A34u);
    g.cycles(2);
    const std::uint64_t nuevo = c.r[v0].d[0];
    if (nuevo != 0ull) {
        li(c, a0, static_cast<std::uint32_t>(nuevo) + 20u);
        li(c, a1, static_cast<std::uint32_t>(nuevo) + 48u);
        g.write32((static_cast<std::uint32_t>(nuevo) + 60u), c.r[a0].w[0]);
        li(c, v1, static_cast<std::uint32_t>(nuevo) + 416u);
        g.write32((static_cast<std::uint32_t>(nuevo) + 672u), c.r[a0].w[0]);
        li(c, v0, static_cast<std::uint32_t>(nuevo) + 704u);
        g.write32((static_cast<std::uint32_t>(nuevo)), c.r[a1].w[0]);
        g.write32((static_cast<std::uint32_t>(nuevo) + 4u), c.r[v1].w[0]);
        g.cycles(11);
        g.write32((static_cast<std::uint32_t>(nuevo) + 8u), c.r[v0].w[0]);
        co_await g.invoke(0x0013EF40u, 0x001D5C50u);
        li(c, a0, static_cast<std::uint32_t>(nuevo) + 48u);
        g.cycles(3);
        c.r[a1].d[0] = 0ull;
        co_await g.invoke(0x0014C240u, 0x001D5C5Cu);
        li(c, a0, static_cast<std::uint32_t>(nuevo) + 416u);
        g.cycles(3);
        c.r[a1].d[0] = 0ull;
        co_await g.invoke(0x00151450u, 0x001D5C68u);
        li(c, a0, static_cast<std::uint32_t>(nuevo) + 704u);
        g.cycles(3);
        c.r[a1].d[0] = word(1u);
        co_await g.invoke(0x00319160u, 0x001D5C74u);
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x004D0000u);
        li(c, v0, c.r[v0].w[0] - 11760u);
        g.write32((static_cast<std::uint32_t>(nuevo) + 16u), c.r[v0].w[0]);
        li(c, a2, g.read32((static_cast<std::uint32_t>(nuevo))));
        li(c, t3, 0x004D0000u - 11716u);
        li(c, t2, 0x004D0000u - 11632u);
        li(c, t1, 0x004D0000u - 11612u);
        li(c, t0, 0x004D0000u - 11564u);
        li(c, a3, 0x004D0000u - 11492u);
        li(c, a1, static_cast<std::uint32_t>(nuevo) + 20u);
        li(c, a0, static_cast<std::uint32_t>(nuevo) + 48u);
        g.write32((c.r[a2].w[0] + 8u), 0x004D0000u - 11680u);
        li(c, v1, static_cast<std::uint32_t>(nuevo) + 416u);
        li(c, a2, g.read32((static_cast<std::uint32_t>(nuevo))));
        li(c, v0, static_cast<std::uint32_t>(nuevo) + 704u);
        li(c, a2, g.read32((c.r[a2].w[0] + 12u)));
        g.write32((c.r[a2].w[0] + 16u), c.r[t3].w[0]);
        li(c, a2, g.read32((static_cast<std::uint32_t>(nuevo))));
        g.write32((c.r[a2].w[0] + 216u), c.r[t2].w[0]);
        li(c, a2, g.read32((static_cast<std::uint32_t>(nuevo))));
        g.write32((c.r[a2].w[0] + 220u), c.r[t1].w[0]);
        li(c, a2, g.read32((static_cast<std::uint32_t>(nuevo) + 4u)));
        g.write32((c.r[a2].w[0] + 276u), c.r[t0].w[0]);
        li(c, a2, g.read32((static_cast<std::uint32_t>(nuevo) + 8u)));
        g.write32((c.r[a2].w[0] + 144u), c.r[a3].w[0]);
        li(c, a2, g.read32((static_cast<std::uint32_t>(nuevo))));
        li(c, a2, g.read32((c.r[a2].w[0] + 12u)));
        li(c, a1, c.r[a1].w[0] - c.r[a2].w[0]);
        g.write32((c.r[a2].w[0] + 20u), c.r[a1].w[0]);
        li(c, a1, g.read32((static_cast<std::uint32_t>(nuevo))));
        li(c, a0, c.r[a0].w[0] - c.r[a1].w[0]);
        g.write32((c.r[a1].w[0] + 356u), c.r[a0].w[0]);
        li(c, a0, g.read32((static_cast<std::uint32_t>(nuevo) + 4u)));
        li(c, v1, c.r[v1].w[0] - c.r[a0].w[0]);
        g.write32((c.r[a0].w[0] + 280u), c.r[v1].w[0]);
        li(c, v1, g.read32((static_cast<std::uint32_t>(nuevo) + 8u)));
        li(c, v0, c.r[v0].w[0] - c.r[v1].w[0]);
        g.write32((c.r[v1].w[0] + 416u), c.r[v0].w[0]);
        g.cycles(47);
        g.write32((static_cast<std::uint32_t>(nuevo) + 12u), 0u);
        co_await g.loop(0x001D5A3Cu);
    }
    g.write32((static_cast<std::uint32_t>(objeto) + 8u), static_cast<std::uint32_t>(nuevo));
    li(c, a0, g.read32((static_cast<std::uint32_t>(objeto) + 8u)));
    metodo = g.read32((c.r[a0].w[0] + 16u));
    metodo = g.read32((metodo + 12u));
    g.cycles(6);
    co_await g.invoke(metodo, 0x001D5A54u);
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x477F0000u);
    g.write32((c.r[sp].w[0] + 80u), 0u);
    c.r[v0].d[0] = c.r[v0].d[0] | 65280ull;
    g.write32((c.r[sp].w[0] + 84u), 0u);
    g.write32((c.r[sp].w[0] + 88u), c.r[v0].w[0]);
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x3F800000u);
    g.write32((c.r[sp].w[0] + 92u), c.r[v0].w[0]);
    li(c, v0, g.read32((static_cast<std::uint32_t>(objeto) + 8u)));
    li(c, a0, g.read32((c.r[v0].w[0])));
    g.cycles(11);
    li(c, a1, c.r[sp].w[0] + 80u);
    co_await g.invoke(0x0014C5C0u, 0x001D5A80u);
    c.r[v0].d[0] = g.read16((entrada + 52u));
    g.cycles(6);
    c.f[0] = c.r[v0].w[0];
    const std::uint32_t ancho = fp::cvt_s_w(c.f[0]);
    li(c, v0, g.read32((static_cast<std::uint32_t>(objeto) + 8u)));
    c.r[v1].d[0] = word(0x3FE66666u);
    c.f[0] = c.r[v1].w[0];
    c.f[0] = fp::ee::mul(c.fcr31, c.f[0], ancho);
    li(c, v0, g.read32((c.r[v0].w[0])));
    g.write32((c.r[v0].w[0] + 164u), c.f[0]);
    c.r[v0].d[0] = g.read16((entrada + 54u));
    g.cycles(14);
    c.f[0] = c.r[v0].w[0];
    const std::uint32_t alto = fp::cvt_s_w(c.f[0]);
    li(c, v1, g.read32((static_cast<std::uint32_t>(objeto) + 8u)));
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x3FE60000u);
    c.r[a0].d[0] = c.r[v0].d[0] | 26214ull;
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x44000000u);
    c.f[0] = c.r[v0].w[0];
    const std::uint32_t factor = c.r[a0].w[0];
    c.f[12] = 0u;
    li(c, v0, g.read32((c.r[v1].w[0])));
    g.write32((c.r[v0].w[0] + 168u), fp::ee::mul(c.fcr31, factor, alto));
    li(c, v0, g.read32((static_cast<std::uint32_t>(objeto) + 8u)));
    li(c, v0, g.read32((c.r[v0].w[0])));
    c.f[0] = fp::ee::sub(c.fcr31, c.f[0], g.read32((c.r[v0].w[0] + 164u)));
    g.write32((c.r[v0].w[0] + 32u), c.f[0]);
    li(c, v0, g.read32((static_cast<std::uint32_t>(objeto) + 8u)));
    li(c, v0, g.read32((c.r[v0].w[0])));
    g.write32((c.r[v0].w[0] + 36u), 0u);
    li(c, v0, g.read32((static_cast<std::uint32_t>(objeto) + 8u)));
    li(c, v0, g.read32((c.r[v0].w[0])));
    g.write32((c.r[v0].w[0] + 172u), 0u);
    li(c, v0, g.read32((static_cast<std::uint32_t>(objeto) + 8u)));
    li(c, v0, g.read32((c.r[v0].w[0])));
    g.write32((c.r[v0].w[0] + 176u), 0u);
    li(c, v0, g.read32((static_cast<std::uint32_t>(objeto) + 8u)));
    li(c, v0, g.read32((c.r[v0].w[0])));
    g.cycles(28);
    li(c, a0, c.r[v0].w[0] + 192u);
    co_await g.invoke(0x0015F010u, 0x001D5B78u);
    c.r[v0].d[0] = g.read16((entrada + 52u));
    g.cycles(6);
    c.f[0] = c.r[v0].w[0];
    c.f[0] = fp::cvt_s_w(c.f[0]);
    li(c, v0, g.read32((static_cast<std::uint32_t>(objeto) + 8u)));
    li(c, v0, g.read32((c.r[v0].w[0])));
    g.write32((c.r[v0].w[0] + 180u), c.f[0]);
    c.r[v0].d[0] = g.read16((entrada + 54u));
    g.cycles(9);
    c.f[0] = c.r[v0].w[0];
    c.f[0] = fp::cvt_s_w(c.f[0]);
    li(c, v0, g.read32((static_cast<std::uint32_t>(objeto) + 8u)));
    li(c, v0, g.read32((c.r[v0].w[0])));
    g.write32((c.r[v0].w[0] + 184u), c.f[0]);
    li(c, v0, g.read32((static_cast<std::uint32_t>(objeto) + 8u)));
    li(c, v0, g.read32((c.r[v0].w[0])));
    g.write32((c.r[v0].w[0] + 160u), entrada);
    li(c, v0, g.read32((static_cast<std::uint32_t>(objeto) + 8u)));
    li(c, a0, g.read32((c.r[v0].w[0])));
    metodo = g.read32((c.r[a0].w[0] + 8u));
    metodo = g.read32((metodo + 36u));
    g.cycles(12);
    co_await g.invoke(metodo, 0x001D5C1Cu);
    g.cycles(8);
    co_return c.r[v0].d[0];
}

// FUN_001D6050: escribe 32.0 mas el flotante +92 en +64 del objeto de +36. Si +40 y +44 no son 0, llama dos veces al metodo +128
// (a1 = 40 y 41) y, a cada resultado no nulo, al metodo +96. Si el flotante +92 no es mayor que 0 escribe 12.0. Llama a
// FUN_00352680 y FUN_00352670 y recorre 4 entradas de 1136 bytes: escribe +164, +168, +32 y +36, llama a FUN_0015F010 y al
// metodo +36 de cada una.
Task FUN_001D6050(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t valorA;
    std::uint32_t valorB;
    std::uint32_t divisor;
    std::uint64_t objeto;
    std::uint64_t bits;
    std::uint32_t entrada;
    std::uint64_t indice;
    std::uint32_t mitadB;
    std::uint32_t mitadA;
    std::uint32_t difB;
    std::uint32_t difA;
    std::uint32_t base;
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x42000000u);
    c.f[0] = c.r[v0].w[0];
    objeto = c.r[a0].d[0];
    valorA = g.read32((c.r[a0].w[0] + 92u));
    li(c, v0, g.read32((c.r[a0].w[0] + 36u)));
    c.f[0] = fp::ee::add(c.fcr31, c.f[0], valorA);
    g.write32((c.r[v0].w[0] + 64u), c.f[0]);
    li(c, a0, g.read32((c.r[a0].w[0] + 40u)));
    g.cycles(20);
    if (c.r[a0].d[0] != 0ull) {
        li(c, v0, g.read32((static_cast<std::uint32_t>(objeto) + 44u)));
        g.cycles(3);
        if (c.r[v0].d[0] != 0ull) {
            const std::uint32_t tabla = g.read32((c.r[a0].w[0] + 56u));
            li(c, a1, 40u);
            li(c, a3, g.read32((static_cast<std::uint32_t>(objeto) + 48u)));
            c.r[a2].d[0] = 0ull;
            const std::uint32_t metodo40 = g.read32((tabla + 128u));
            g.cycles(7);
            c.r[t0].d[0] = 0ull;
            co_await g.invoke(metodo40, 0x001D60C8u);
            g.cycles(2);
            if (c.r[v0].d[0] != 0ull) {
                c.r[a0].d[0] = c.r[v0].d[0];
                const std::uint32_t metodoA = g.read32(g.read32((c.r[v0].w[0] + 144u)) + 96u);
                g.cycles(5);
                li(c, a1, static_cast<std::uint32_t>(objeto) + 64u);
                co_await g.invoke(metodoA, 0x001D60E4u);
            }
            li(c, a0, g.read32((static_cast<std::uint32_t>(objeto) + 40u)));
            li(c, a1, 41u);
            li(c, a3, g.read32((static_cast<std::uint32_t>(objeto) + 48u)));
            c.r[a2].d[0] = 0ull;
            const std::uint32_t metodo41 = g.read32(g.read32((c.r[a0].w[0] + 56u)) + 128u);
            g.cycles(8);
            c.r[t0].d[0] = 0ull;
            co_await g.invoke(metodo41, 0x001D6104u);
            g.cycles(2);
            if (c.r[v0].d[0] != 0ull) {
                c.r[a0].d[0] = c.r[v0].d[0];
                const std::uint32_t metodoB = g.read32(g.read32((c.r[v0].w[0] + 144u)) + 96u);
                g.cycles(5);
                li(c, a1, static_cast<std::uint32_t>(objeto) + 64u);
                co_await g.invoke(metodoB, 0x001D6120u);
            }
        }
    }
    valorA = g.read32((static_cast<std::uint32_t>(objeto) + 92u));
    c.f[0] = 0u;
    fpu_compare(c, fp::key(valorA) <= fp::key(c.f[0]));
    g.cycles(6);
    if ((c.fcr31 & kFpuCondition) != 0) {
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x41400000u);
        g.cycles(3);
        g.write32((static_cast<std::uint32_t>(objeto) + 92u), c.r[v0].w[0]);
        co_await g.loop(0x001D6138u);
    }
    g.cycles(2);
    co_await g.invoke(0x00352680u, 0x001D6140u);
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x40000000u);
    valorA = c.r[v0].w[0];
    mitadA = fp::ee::div(c.fcr31, c.f[0], valorA);
    g.cycles(8);
    co_await g.invoke(0x00352670u, 0x001D6160u);
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x40000000u);
    li(c, a0, g.read32((static_cast<std::uint32_t>(objeto) + 12u)));
    valorA = c.r[v0].w[0];
    c.r[v1].sd[0] = static_cast<std::int32_t>(0x43000000u);
    valorB = g.read32((static_cast<std::uint32_t>(objeto) + 96u));
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x41400000u);
    divisor = c.r[v0].w[0];
    mitadB = fp::ee::div(c.fcr31, c.f[0], valorA);
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x4F000000u);
    entrada = c.r[a0].w[0] + 2272u;
    valorB = fp::ee::div(c.fcr31, valorB, divisor);
    valorA = c.r[v1].w[0];
    c.f[0] = c.r[v0].w[0];
    valorA = fp::ee::mul(c.fcr31, valorA, valorB);
    fpu_compare(c, fp::key(c.f[0]) <= fp::key(valorA));
    g.cycles(18);
    if ((c.fcr31 & kFpuCondition) == 0) {
        c.f[0] = fp::cvt_w_s(valorA);
        li(c, v1, c.f[0]);
        g.cycles(4);
        c.r[v1].d[0] = c.r[v1].d[0] & 255ull;
    } else {
        c.f[0] = fp::ee::sub(c.fcr31, valorA, c.f[0]);
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x80000000u);
        c.f[0] = fp::cvt_w_s(c.f[0]);
        li(c, v1, c.f[0]);
        c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
        c.r[v1].d[0] = c.r[v1].d[0] & 255ull;
        g.cycles(7);
    }
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x43800000u);
    c.r[v1].d[0] = c.r[v1].d[0] & 255ull;
    valorA = c.r[v0].w[0];
    bits = c.r[v1].d[0] & 48ull;
    c.f[0] = 0u;
    indice = 0ull;
    c.facc = fp::ee::add(c.fcr31, c.f[0], valorA);
    base = fp::ee::madd(c.fcr31, c.facc, valorA, valorB);
    difA = fp::ee::sub(c.fcr31, mitadA, base);
    difB = fp::ee::sub(c.fcr31, mitadB, base);
    g.cycles(10);
    for (;;) {
        li(c, v0, g.read32((entrada)));
        g.write32((c.r[v0].w[0] + 164u), base);
        li(c, v0, g.read32((entrada)));
        g.cycles(5);
        g.write32((c.r[v0].w[0] + 168u), base);
        if (bits != 0ull) {
            li(c, v0, g.read32((entrada)));
            c.f[12] = 0u;
            g.cycles(4);
            li(c, a0, c.r[v0].w[0] + 192u);
            co_await g.invoke(0x0015F010u, 0x001D6220u);
            g.cycles(2);
        } else {
            li(c, v1, g.read32((entrada)));
            c.r[v0].sd[0] = static_cast<std::int32_t>(0x3F800000u);
            c.f[12] = c.r[v0].w[0];
            g.cycles(5);
            li(c, a0, c.r[v1].w[0] + 192u);
            co_await g.invoke(0x0015F010u, 0x001D623Cu);
            g.cycles(1);
        }
        c.r[v0].d[0] = indice & 1ull;
        g.cycles(3);
        if (c.r[v0].d[0] != 0ull) {
            li(c, v0, g.read32((entrada)));
            g.cycles(3);
            g.write32((c.r[v0].w[0] + 32u), mitadA);
        } else {
            li(c, v0, g.read32((entrada)));
            g.write32((c.r[v0].w[0] + 32u), difA);
            g.cycles(2);
        }
        li(c, v0, static_cast<std::uint32_t>(static_cast<std::int32_t>(static_cast<std::uint32_t>(indice)) >> 1));
        c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
        g.cycles(4);
        if (c.r[v0].d[0] != 0ull) {
            li(c, v0, g.read32((entrada)));
            g.cycles(3);
            g.write32((c.r[v0].w[0] + 36u), mitadB);
        } else {
            li(c, v0, g.read32((entrada)));
            g.write32((c.r[v0].w[0] + 36u), difB);
            g.cycles(2);
        }
        li(c, a0, g.read32((entrada)));
        const std::uint32_t metodo36 = g.read32(g.read32((c.r[a0].w[0] + 8u)) + 36u);
        g.cycles(5);
        co_await g.invoke(metodo36, 0x001D629Cu);
        indice = word(static_cast<std::uint32_t>(indice) + 1u);
        c.r[v1].d[0] = static_cast<std::int64_t>(indice) < 4ll ? 1ull : 0ull;
        g.cycles(4);
        const bool sigue = c.r[v1].d[0] != 0ull;
        entrada = entrada + 1136u;
        if (!sigue) break;
        co_await g.loop(0x001D61FCu);
    }
    g.cycles(2);
    g.cycles(10);
    co_return c.r[v0].d[0];
}

// FUN_001D64B0: llama a FUN_001AF5B0 y convierte el resultado (sin signo) a flotante dividido por 2^32; actualiza objeto + 88,
// escribe en +896 de (objeto + 52), llama a FUN_001588C0, escribe objeto + 72 y, si objeto + 44 no es 0, llama al metodo +96 de su
// tabla. Escribe dos valores de 16 bits en la pila segun objeto + 84, escribe +28 de dos estructuras (desde objeto + 24 y + 28) si sus
// punteros no son 0, llama dos veces a FUN_00155A50 y a un metodo por tabla, y al final a FUN_001D6BD0.
Task FUN_001D64B0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t objeto64 = c.r[a0].d[0];
    const std::uint32_t objeto = c.r[a0].w[0];
    g.cycles(9);
    co_await g.invoke(0x001AF5B0u, 0x001D64D4u);
    g.cycles(2);
    std::uint32_t aleatorio;
    if (c.r[v0].sd[0] >= 0) {
        const std::uint32_t entero = c.r[v0].w[0];
        g.cycles(3);
        aleatorio = fp::cvt_s_w(entero);
    } else {
        const std::uint32_t mitad = (c.r[v0].w[0] >> 1) | (c.r[v0].w[0] & 1u);
        aleatorio = fp::cvt_s_w(mitad);
        aleatorio = fp::ee::add(c.fcr31, aleatorio, aleatorio);
        g.cycles(7);
    }
    li(c, a2, 0x41400000u);  // 12.0f
    const std::uint32_t uno = 0x3F800000u;  // 1.0f
    const std::uint32_t fraccion = fp::ee::div(c.fcr31, aleatorio, 0x4F800000u);  // / 2^32
    li(c, a1, c.r[gp].w[0] - 31888u);
    const std::uint32_t cero = 0u;
    c.facc = fp::ee::add(c.fcr31, cero, cero);
    const std::uint32_t factor = fp::ee::madd(c.fcr31, c.facc, uno, fraccion);
    c.facc = fp::ee::add(c.fcr31, cero, 0x41A00000u);  // 20.0f
    const std::uint32_t limite = g.read32(objeto + 84u);
    const std::uint32_t previo = g.read32(objeto + 88u);
    const std::uint32_t diferencia = fp::ee::sub(c.fcr31, limite, previo);
    const std::uint32_t avance = fp::ee::div(c.fcr31, diferencia, c.r[a2].w[0]);
    const std::uint32_t nuevo = fp::ee::add(c.fcr31, previo, avance);
    g.write32(objeto + 88u, nuevo);
    const std::uint32_t resto = fp::ee::sub(c.fcr31, 0x3F000000u, nuevo);  // 0.5f - nuevo
    li(c, v0, g.read32(objeto + 52u));
    c.f[0] = fp::ee::madd(c.fcr31, c.facc, 0x41900000u, resto);  // 18.0f
    g.write32(c.r[v0].w[0] + 896u, c.f[0]);
    li(c, v0, g.read32(objeto + 52u));
    g.cycles(31);
    li(c, a0, c.r[v0].w[0] + 784u);
    co_await g.invoke(0x001588C0u, 0x001D6580u);
    const std::uint32_t valor84 = g.read32(objeto + 84u);
    const std::uint32_t desfase = fp::ee::sub(c.fcr31, valor84, 0x3F000000u);  // - 0.5f
    c.f[0] = fp::ee::mul(c.fcr31, 0x41000000u, desfase);                       // 8.0f
    g.write32(objeto + 72u, c.f[0]);
    li(c, a0, g.read32(objeto + 44u));
    g.cycles(12);
    if (c.r[a0].d[0] != 0ull) {
        const std::uint32_t tabla = g.read32(c.r[a0].w[0] + 144u);
        const std::uint32_t metodo = g.read32(tabla + 96u);
        g.cycles(4);
        li(c, a1, objeto + 64u);
        co_await g.invoke(metodo, 0x001D65C0u);
    }
    const std::uint32_t nivel = g.read32(objeto + 84u);
    g.write16(c.r[sp].w[0] + 108u, static_cast<std::uint16_t>(1034u));
    g.write16(c.r[sp].w[0] + 110u, static_cast<std::uint16_t>(1034u));
    fpu_compare(c, fp::key(nivel) <= fp::key(0x3E800000u));  // 0.25f
    g.cycles(11);
    if ((c.fcr31 & kFpuCondition) != 0) {
        g.cycles(3);
        g.write16(c.r[sp].w[0] + 108u, static_cast<std::uint16_t>(1024u));
        co_await g.loop(0x001D660Cu);
    } else {
        fpu_compare(c, fp::key(nivel) < fp::key(0x3F400000u));  // 0.75f
        g.cycles(6);
        if ((c.fcr31 & kFpuCondition) == 0) {
            g.write16(c.r[sp].w[0] + 110u, static_cast<std::uint16_t>(1024u));
            g.cycles(2);
        }
    }
    const std::uint32_t medio = 0x3F000000u;   // 0.5f
    const std::uint32_t valor = g.read32(objeto + 84u);
    const std::uint32_t escala = 0x41900000u;  // 18.0f
    const std::uint32_t base = 0x41A00000u;    // 20.0f
    const std::uint32_t datos24 = g.read32(objeto + 24u);
    std::uint32_t delta_a = fp::ee::sub(c.fcr31, medio, valor);
    const std::uint32_t grupo24 = datos24 + 704u;
    const std::uint32_t estado24 = g.read32(datos24 + 732u);
    std::uint32_t delta_b = fp::ee::sub(c.fcr31, valor, medio);
    delta_a = fp::ee::mul(c.fcr31, delta_a, escala);
    const std::uint32_t activo24 = g.read16(estado24 + 16u);
    g.cycles(14);
    delta_b = fp::ee::mul(c.fcr31, delta_b, escala);
    if (activo24 != 0u) {
        const std::uint32_t destino24 = g.read32(grupo24 + 64u);
        g.cycles(3);
        if (destino24 != 0u) {
            g.write32(destino24 + 28u, fp::ee::add(c.fcr31, base, delta_a));
            g.cycles(5);
        }
    }
    const std::uint32_t datos28 = g.read32(objeto + 28u);
    li(c, v1, datos28 + 704u);
    const std::uint32_t estado28 = g.read32(datos28 + 732u);
    const std::uint32_t activo28 = g.read16(estado28 + 16u);
    g.cycles(6);
    if (activo28 != 0u) {
        li(c, v1, g.read32(c.r[v1].w[0] + 64u));
        g.cycles(3);
        if (c.r[v1].d[0] != 0ull) {
            g.write32(c.r[v1].w[0] + 28u, fp::ee::add(c.fcr31, base, delta_b));
            g.cycles(5);
        }
    }
    g.cycles(3);
    for (std::uint32_t i = 0u;;) {
        c.r[a1].d[0] = g.read16(c.r[sp].w[0] + 108u + i * 2u);
        g.cycles(3);
        li(c, a0, g.read32(objeto + i * 4u + 24u));
        co_await g.invoke(0x00155A50u, 0x001D66B4u);
        li(c, a0, g.read32(objeto + i * 4u + 24u));
        c.f[0] = g.read32(0x00510000u + 5904u);
        const std::uint32_t tabla = g.read32(c.r[a0].w[0] + 276u);
        const std::uint32_t metodo = g.read32(tabla + 220u);
        g.cycles(7);
        c.f[12] = fp::ee::mul(c.fcr31, factor, c.f[0]);
        co_await g.invoke(metodo, 0x001D66D0u);
        ++i;
        c.r[v0].d[0] = i < 2u ? 1ull : 0ull;
        g.cycles(5);
        if (c.r[v0].d[0] == 0ull) {
            break;
        }
        co_await g.loop(0x001D66A8u);
    }
    g.cycles(2);
    c.r[a0].d[0] = objeto64;
    co_await g.invoke(0x001D6BD0u, 0x001D66ECu);
    g.cycles(2);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_001D6D00: si a1 es 0, escribe 1 en objeto + 114, rellena en dos vueltas los campos +164..+184 de dos estructuras (desde
// objeto + 12, separadas 1136 bytes), llama a dos metodos por tabla en cada una y escribe 60.0 en objeto + 80. Despues llama a
// FUN_0013EE30; si devuelve 1, resta a objeto + 80 el valor de 0x00511710. Si el resultado es <= -20 llama al metodo +24 de las dos
// estructuras; si esta entre -20 y 0 llama a FUN_0015F010 y al metodo +36 de cada una; si es > 0 escribe campos de la segunda
// estructura (solo si resultado / 60 > 0.5) y llama a su metodo +36.
Task FUN_001D6D00(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t objeto = c.r[a0].w[0];
    std::uint32_t entrada = g.read32(objeto + 12u);
    g.cycles(10);
    if (c.r[a1].d[0] == 0ull) {
        g.write8(objeto + 114u, static_cast<std::uint8_t>(1u));
        g.cycles(5);
        for (std::uint32_t i = 0u;;) {
            const std::uint32_t tabla164 = g.read32(entrada);
            li(c, a0, entrada);
            const std::uint32_t valor127 = fp::cvt_s_w(i * 127u + 127u);
            const std::uint32_t valor128 = fp::cvt_s_w(i * 128u);
            const std::uint32_t tope = 0x42FE0000u;  // 127.0f
            g.write32(tabla164 + 164u, valor127);
            const std::uint32_t tabla168 = g.read32(entrada);
            g.write32(tabla168 + 168u, valor127);
            const std::uint32_t tabla172 = g.read32(entrada);
            g.write32(tabla172 + 172u, valor128);
            const std::uint32_t tabla176 = g.read32(entrada);
            g.write32(tabla176 + 176u, 0u);
            const std::uint32_t tabla180 = g.read32(entrada);
            c.f[0] = fp::ee::add(c.fcr31, tope, g.read32(tabla180 + 172u));
            g.write32(tabla180 + 180u, c.f[0]);
            const std::uint32_t tabla184 = g.read32(entrada);
            g.write32(tabla184 + 184u, tope);
            const std::uint32_t tabla20 = g.read32(entrada + 16u);
            li(c, a1, g.read32(objeto + 48u));
            const std::uint32_t metodo20 = g.read32(tabla20 + 20u);
            g.cycles(29);
            c.r[a2].d[0] = 0ull;
            co_await g.invoke(metodo20, 0x001D6F50u);
            li(c, a0, g.read32(entrada));
            const std::uint32_t tabla36 = g.read32(c.r[a0].w[0] + 8u);
            const std::uint32_t metodo36 = g.read32(tabla36 + 36u);
            g.cycles(5);
            co_await g.invoke(metodo36, 0x001D6F64u);
            g.cycles(2);
            if (i == 0u) {
                entrada += 1136u;
                g.cycles(1);
            }
            ++i;
            g.cycles(5);
            if (i >= 2u) {
                break;
            }
            co_await g.loop(0x001D6EDCu);
        }
        li(c, v0, 0x42700000u);  // 60.0f
        g.cycles(3);
        g.write32(objeto + 80u, c.r[v0].w[0]);
        co_await g.loop(0x001D6D2Cu);
    } else {
        entrada += 1136u;
        g.cycles(1);
    }
    li(c, v0, g.read32(objeto + 12u));
    li(c, v0, g.read32(c.r[v0].w[0]));
    g.cycles(4);
    li(c, a0, g.read32(c.r[v0].w[0] + 12u));
    co_await g.invoke(0x0013EE30u, 0x001D6D3Cu);
    li(c, v1, 1u);
    g.cycles(3);
    if (c.r[v0].d[0] == c.r[v1].d[0]) {
        const std::uint32_t contador = g.read32(objeto + 80u);
        const std::uint32_t paso = g.read32(0x00510000u + 5904u);
        const std::uint32_t cero = 0u;
        const std::uint32_t resto = fp::ee::sub(c.fcr31, contador, paso);
        fpu_compare(c, fp::key(resto) <= fp::key(cero));
        g.cycles(8);
        const bool agotado = (c.fcr31 & kFpuCondition) != 0;
        g.write32(objeto + 80u, resto);
        if (agotado) {
            li(c, v0, 0xC1A00000u);  // -20.0f
            c.f[0] = c.r[v0].w[0];
            fpu_compare(c, fp::key(resto) <= fp::key(c.f[0]));
            g.cycles(6);
            const bool pasado = (c.fcr31 & kFpuCondition) != 0;
            std::uint32_t actual = g.read32(objeto + 12u);
            if (pasado) {
                g.cycles(1);
                for (std::uint32_t i = 0u;;) {
                    const std::uint32_t tabla = g.read32(actual + 16u);
                    li(c, a1, g.read32(objeto + 48u));
                    const std::uint32_t metodo = g.read32(tabla + 24u);
                    g.cycles(5);
                    li(c, a0, actual);
                    co_await g.invoke(metodo, 0x001D6D98u);
                    ++i;
                    c.r[v1].d[0] = i < 2u ? 1ull : 0ull;
                    g.cycles(4);
                    actual += 1136u;
                    if (c.r[v1].d[0] == 0ull) {
                        break;
                    }
                    co_await g.loop(0x001D6D84u);
                }
                g.cycles(2);
            } else {
                g.cycles(1);
                for (std::uint32_t i = 0u;;) {
                    const std::uint32_t valor = g.read32(objeto + 80u);
                    const std::uint32_t veinte = 0x41A00000u;  // 20.0f
                    const std::uint32_t puntero = g.read32(actual);
                    li(c, v0, 0x3F800000u);  // 1.0f
                    c.f[0] = c.r[v0].w[0];
                    const std::uint32_t cociente = fp::ee::div(c.fcr31, valor, veinte);
                    li(c, a0, puntero + 192u);
                    g.cycles(13);
                    c.f[12] = fp::ee::add(c.fcr31, c.f[0], cociente);
                    co_await g.invoke(0x0015F010u, 0x001D6DE8u);
                    li(c, a0, g.read32(actual));
                    const std::uint32_t tabla = g.read32(c.r[a0].w[0] + 8u);
                    const std::uint32_t metodo = g.read32(tabla + 36u);
                    g.cycles(5);
                    co_await g.invoke(metodo, 0x001D6DFCu);
                    ++i;
                    c.r[v1].d[0] = i < 2u ? 1ull : 0ull;
                    g.cycles(4);
                    actual += 1136u;
                    if (c.r[v1].d[0] == 0ull) {
                        break;
                    }
                    co_await g.loop(0x001D6DB4u);
                }
                g.cycles(2);
            }
        } else {
            li(c, v1, 0x42700000u);  // 60.0f
            li(c, v0, 0x3F000000u);  // 0.5f
            c.f[0] = c.r[v0].w[0];
            std::uint32_t fraccion = fp::ee::div(c.fcr31, resto, c.r[v1].w[0]);
            fpu_compare(c, fp::key(fraccion) <= fp::key(c.f[0]));
            g.cycles(11);
            if ((c.fcr31 & kFpuCondition) == 0) {
                fraccion = fp::ee::sub(c.fcr31, fraccion, c.f[0]);
                li(c, a2, 0x40000000u);  // 2.0f
                li(c, a1, 0x42FE0000u);  // 127.0f
                li(c, a0, g.read32(entrada));
                const std::uint32_t dos = c.r[a2].w[0];
                const std::uint32_t tope = c.r[a1].w[0];
                const std::uint32_t producto = fp::ee::mul(c.fcr31, dos, fraccion);
                c.facc = fp::ee::add(c.fcr31, cero, tope);
                const std::uint32_t valor = fp::ee::madd(c.fcr31, c.facc, tope, producto);
                g.write32(c.r[a0].w[0] + 164u, valor);
                li(c, v1, g.read32(entrada));
                g.write32(c.r[v1].w[0] + 168u, valor);
                li(c, v0, g.read32(entrada));
                const std::uint32_t mitad_x = fp::ee::div(c.fcr31, g.read32(c.r[v0].w[0] + 164u), dos);
                const std::uint32_t pos_x = fp::ee::sub(c.fcr31, 0x43E00000u, mitad_x);  // 448.0f - mitad_x
                g.write32(c.r[v0].w[0] + 32u, pos_x);
                li(c, v0, g.read32(entrada));
                const std::uint32_t mitad_y = fp::ee::div(c.fcr31, g.read32(c.r[v0].w[0] + 168u), dos);
                c.f[0] = fp::ee::sub(c.fcr31, 0x42800000u, mitad_y);  // 64.0f - mitad_y
                g.write32(c.r[v0].w[0] + 36u, c.f[0]);
                g.cycles(27);
            }
            li(c, a0, g.read32(entrada));
            const std::uint32_t tabla = g.read32(c.r[a0].w[0] + 8u);
            const std::uint32_t metodo = g.read32(tabla + 36u);
            g.cycles(5);
            co_await g.invoke(metodo, 0x001D6EC0u);
        }
        g.cycles(2);
    } else {
        g.cycles(1);
    }
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_001DA730: si el byte +72 es 0 llama a un metodo del objeto +76. Luego libera o llama a metodos de los punteros +76, +108, +116, +132,
// +112, +104, +100, +92, +96, +68 y +124 (este con 80 entradas y el puntero +320) y de los dos punteros desde +60, poniendolos
// en 0; al final escribe 0 en +148.
Task FUN_001DA730(Guest &g) {
    Cpu &c = *g.c;
    std::uint64_t objeto = 0;
    std::uint64_t bloque132 = 0;
    std::uint64_t bloque124 = 0;
    std::uint64_t entrada = 0;
    std::uint64_t elemento = 0;
    std::uint64_t puntero = 0;
    std::uint64_t indice = 0;
    c.r[v0].d[0] = g.read8((c.r[a0].w[0] + 72u));
    g.cycles(10);
    objeto = c.r[a0].d[0];
    if (c.r[v0].d[0] == 0ull) {
        li(c, a0, g.read32((static_cast<std::uint32_t>(objeto) + 76u)));
        g.cycles(3);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t tabla = g.read32((c.r[a0].w[0] + 12u));
            const std::uint32_t metodo = g.read32(tabla + 8u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(metodo, 0x001DA774u);
        }
        g.write32((static_cast<std::uint32_t>(objeto) + 76u), 0u);
        g.cycles(1);
    }
    g.write32((static_cast<std::uint32_t>(objeto) + 76u), 0u);
    g.cycles(3);
    li(c, a0, g.read32((static_cast<std::uint32_t>(objeto) + 108u)));
    co_await g.invoke(0x00100380u, 0x001DA784u);
    g.write32((static_cast<std::uint32_t>(objeto) + 108u), 0u);
    li(c, a0, g.read32((static_cast<std::uint32_t>(objeto) + 116u)));
    g.cycles(4);
    if (c.r[a0].d[0] != 0ull) {
        const std::uint32_t tabla2 = g.read32((c.r[a0].w[0] + 16u));
        const std::uint32_t metodo2 = g.read32(tabla2 + 8u);
        g.cycles(4);
        li(c, a1, 1u);
        co_await g.invoke(metodo2, 0x001DA7A4u);
    }
    g.write32((static_cast<std::uint32_t>(objeto) + 116u), 0u);
    bloque132 = word(g.read32((static_cast<std::uint32_t>(objeto) + 132u)));
    g.cycles(4);
    if (bloque132 != 0ull) {
        li(c, v0, 0x004C0000u - 11504u);
        g.write32((static_cast<std::uint32_t>(bloque132) + 388u), c.r[v0].w[0]);
        const std::uint32_t tabla3 = g.read32((static_cast<std::uint32_t>(bloque132) + 72u));
        const std::uint32_t metodo3 = g.read32(tabla3 + 24u);
        g.cycles(7);
        li(c, a0, static_cast<std::uint32_t>(bloque132) + 64u);
        co_await g.invoke(metodo3, 0x001DA7D0u);
        li(c, a0, static_cast<std::uint32_t>(bloque132) + 64u);
        li(c, a1, 0u - 1u);
        g.cycles(4);
        g.write8((static_cast<std::uint32_t>(bloque132) + 384u), static_cast<std::uint8_t>(0u));
        co_await g.invoke(0x0014AC40u, 0x001DA7E0u);
        g.cycles(2);
        c.r[a0].d[0] = bloque132;
        co_await g.invoke(0x00100400u, 0x001DA7E8u);
    }
    g.write32((static_cast<std::uint32_t>(objeto) + 132u), 0u);
    li(c, a0, g.read32((static_cast<std::uint32_t>(objeto) + 112u)));
    g.cycles(4);
    if (c.r[a0].d[0] != 0ull) {
        const std::uint32_t tabla4 = g.read32((c.r[a0].w[0] + 16u));
        const std::uint32_t metodo4 = g.read32(tabla4 + 8u);
        g.cycles(4);
        li(c, a1, 1u);
        co_await g.invoke(metodo4, 0x001DA808u);
    }
    g.write32((static_cast<std::uint32_t>(objeto) + 112u), 0u);
    g.cycles(3);
    li(c, a0, g.read32((static_cast<std::uint32_t>(objeto) + 104u)));
    co_await g.invoke(0x00100380u, 0x001DA814u);
    g.write32((static_cast<std::uint32_t>(objeto) + 104u), 0u);
    g.cycles(3);
    li(c, a0, g.read32((static_cast<std::uint32_t>(objeto) + 100u)));
    co_await g.invoke(0x00100380u, 0x001DA820u);
    g.write32((static_cast<std::uint32_t>(objeto) + 100u), 0u);
    li(c, a0, g.read32((static_cast<std::uint32_t>(objeto) + 92u)));
    g.cycles(4);
    if (c.r[a0].d[0] != 0ull) {
        g.write32((c.r[a0].w[0]), 0u);
        g.write32((c.r[a0].w[0] + 4u), 0u);
        g.cycles(4);
        g.write32((c.r[a0].w[0] + 8u), 0u);
        co_await g.invoke(0x00100400u, 0x001DA840u);
    }
    g.write32((static_cast<std::uint32_t>(objeto) + 92u), 0u);
    li(c, a0, g.read32((static_cast<std::uint32_t>(objeto) + 96u)));
    g.cycles(4);
    if (c.r[a0].d[0] != 0ull) {
        const std::uint32_t tabla5 = g.read32((c.r[a0].w[0] + 36u));
        const std::uint32_t metodo5 = g.read32(tabla5 + 8u);
        g.cycles(4);
        li(c, a1, 1u);
        co_await g.invoke(metodo5, 0x001DA860u);
    }
    g.write32((static_cast<std::uint32_t>(objeto) + 96u), 0u);
    g.cycles(3);
    li(c, a0, g.read32((static_cast<std::uint32_t>(objeto) + 68u)));
    co_await g.invoke(0x00100380u, 0x001DA86Cu);
    g.write32((static_cast<std::uint32_t>(objeto) + 68u), 0u);
    bloque124 = word(g.read32((static_cast<std::uint32_t>(objeto) + 124u)));
    g.cycles(4);
    if (bloque124 != 0ull) {
        li(c, a0, g.read32((static_cast<std::uint32_t>(bloque124) + 320u)));
        g.cycles(3);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t tabla6 = g.read32((c.r[a0].w[0] + 60u));
            const std::uint32_t metodo6 = g.read32(tabla6 + 8u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(metodo6, 0x001DA898u);
        }
        g.write32((static_cast<std::uint32_t>(bloque124) + 320u), 0u);
        indice = 0ull;
        entrada = bloque124;
        g.cycles(3);
        for (;;) {
            elemento = word(g.read32((static_cast<std::uint32_t>(entrada))));
            g.cycles(3);
            if (elemento != 0ull) {
                li(c, a0, g.read32((static_cast<std::uint32_t>(elemento) + 4u)));
                g.cycles(3);
                if (c.r[a0].d[0] != 0ull) {
                    const std::uint32_t tabla7 = g.read32((c.r[a0].w[0] + 8u));
                    const std::uint32_t metodo7 = g.read32(tabla7 + 8u);
                    g.cycles(4);
                    li(c, a1, 1u);
                    co_await g.invoke(metodo7, 0x001DA8CCu);
                    g.cycles(1);
                }
                g.write32((static_cast<std::uint32_t>(elemento) + 4u), 0u);
                c.r[a0].d[0] = elemento;
                g.cycles(4);
                g.write32((static_cast<std::uint32_t>(elemento) + 16u), 0u);
                co_await g.invoke(0x00100400u, 0x001DA8E0u);
            }
            indice = word(static_cast<std::uint32_t>(indice) + 1u);
            g.write32((static_cast<std::uint32_t>(entrada)), 0u);
            c.r[v0].d[0] = static_cast<std::int64_t>(indice) < 80ll ? 1ull : 0ull;
            g.cycles(5);
            const bool seguir = c.r[v0].d[0] != 0ull;
            entrada = word(static_cast<std::uint32_t>(entrada) + 4u);
            if (!seguir) break;
            co_await g.loop(0x001DA8A4u);
        }
        g.cycles(2);
        c.r[a0].d[0] = bloque124;
        co_await g.invoke(0x00100400u, 0x001DA8FCu);
    }
    g.write32((static_cast<std::uint32_t>(objeto) + 124u), 0u);
    indice = 0ull;
    puntero = objeto;
    g.cycles(3);
    for (;;) {
        li(c, a0, g.read32((static_cast<std::uint32_t>(puntero) + 60u)));
        g.cycles(3);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t tabla8 = g.read32((c.r[a0].w[0] + 56u));
            const std::uint32_t metodo8 = g.read32(tabla8 + 44u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(metodo8, 0x001DA924u);
            g.cycles(1);
        }
        indice = word(static_cast<std::uint32_t>(indice) + 1u);
        g.write32((static_cast<std::uint32_t>(puntero) + 60u), 0u);
        c.r[v1].d[0] = static_cast<std::int64_t>(indice) < 2ll ? 1ull : 0ull;
        g.cycles(5);
        const bool seguir = c.r[v1].d[0] != 0ull;
        puntero = word(static_cast<std::uint32_t>(puntero) + 4u);
        if (!seguir) break;
        co_await g.loop(0x001DA908u);
    }
    g.write32((static_cast<std::uint32_t>(objeto) + 148u), 0u);
    g.cycles(9);
    co_return c.r[v0].d[0];
}

// FUN_00276280: segun el campo de 16 bits +420 del objeto. 4: FUN_0027A8A0 y FUN_00136940. 3: si +140 no es nulo, llama a un metodo suyo y
// lo pone en 0. 2: si +140 no es nulo, FUN_00283350. 1: llama a un metodo propio y, si devuelve distinto de 0 y FUN_001CE750
// tambien, escribe 3 en +60 y llama a FUN_0025CA60. 0: si +140 es nulo o FUN_00281DC0 devuelve un byte distinto de 0, llama a
// metodos, FUN_00136940 sobre +140 y los 32 punteros desde +288, FUN_0027F980 y FUN_001CF3B0 en bucle. En los casos 0 a 3 que
// completan, incrementa +420. Otros valores: retorna.
Task FUN_00276280(Guest &g) {
    Cpu &c = *g.c;
    std::uint64_t objeto = 0;
    std::uint64_t indice = 0;
    std::uint64_t total = 0;
    std::uint64_t indice_flujo = 0;
    std::uint64_t desplazamiento = 0;
    std::uint32_t flujos = 0;
    li(c, v1, 4u);
    c.r[a1].d[0] = g.read16((c.r[a0].w[0] + 420u));
    g.cycles(11);
    objeto = c.r[a0].d[0];
    if (c.r[a1].d[0] != c.r[v1].d[0]) {
        li(c, v1, 3u);
        g.cycles(3);
        if (c.r[a1].d[0] != c.r[v1].d[0]) {
            li(c, v1, 2u);
            g.cycles(3);
            if (c.r[a1].d[0] != c.r[v1].d[0]) {
                li(c, v1, 1u);
                g.cycles(3);
                if (c.r[a1].d[0] == c.r[v1].d[0]) {
                    const std::uint32_t tabla = g.read32((c.r[a0].w[0] + 56u));
                    const std::uint32_t metodo = g.read32(tabla + 88u);
                    g.cycles(4);
                    co_await g.invoke(metodo, 0x002763ECu);
                    g.cycles(2);
                    if (c.r[v0].d[0] == 0ull) {
                        g.cycles(1);
                        g.cycles(7);
                        co_return c.r[v0].d[0];
                    }
                    g.cycles(2);
                    co_await g.invoke(0x001363C0u, 0x002763FCu);
                    g.cycles(2);
                    co_await g.invoke(0x001363C0u, 0x00276404u);
                    g.cycles(2);
                    li(c, a0, g.read32((c.r[v0].w[0] + juego::reproductor_flujos)));
                    co_await g.invoke(0x001CE750u, 0x0027640Cu);
                    g.cycles(2);
                    if (c.r[v0].d[0] == 0ull) {
                        g.cycles(1);
                        g.cycles(7);
                        co_return c.r[v0].d[0];
                    }
                    li(c, v0, 3u);
                    g.cycles(3);
                    g.write32((static_cast<std::uint32_t>(objeto) + 60u), c.r[v0].w[0]);
                    co_await g.invoke(0x001363C0u, 0x00276420u);
                    g.cycles(2);
                    li(c, a0, g.read32((c.r[v0].w[0])));
                    co_await g.invoke(0x0025CA60u, 0x00276428u);
                    c.r[v1].d[0] = g.read16((static_cast<std::uint32_t>(objeto) + 420u));
                    li(c, v1, c.r[v1].w[0] + 1u);
                    g.cycles(4);
                    g.write16((static_cast<std::uint32_t>(objeto) + 420u), static_cast<std::uint16_t>(c.r[v1].w[0]));
                } else {
                    g.cycles(2);
                    if (c.r[a1].d[0] != 0ull) {
                        g.cycles(2);
                    } else {
                        li(c, a0, g.read32((static_cast<std::uint32_t>(objeto) + 140u)));
                        g.cycles(3);
                        c.r[v1].d[0] = c.r[v1].d[0] & 255ull;
                        if (c.r[a0].d[0] != 0ull) {
                            g.cycles(2);
                            co_await g.invoke(0x00281DC0u, 0x002762F4u);
                            c.r[v1].d[0] = c.r[v0].d[0] & 255ull;
                            g.cycles(1);
                        }
                        g.cycles(2);
                        if (c.r[v1].d[0] == 0ull) {
                            g.cycles(1);
                            g.cycles(7);
                            co_return c.r[v0].d[0];
                        }
                        const std::uint32_t tabla2 = g.read32((static_cast<std::uint32_t>(objeto) + 56u));
                        const std::uint32_t metodo2 = g.read32(tabla2 + 84u);
                        g.cycles(4);
                        c.r[a0].d[0] = objeto;
                        co_await g.invoke(metodo2, 0x00276310u);
                        li(c, a0, g.read32((static_cast<std::uint32_t>(objeto) + 140u)));
                        g.cycles(3);
                        if (c.r[a0].d[0] != 0ull) {
                            g.cycles(2);
                            co_await g.invoke(0x00136940u, 0x00276324u);
                            indice = 0ull;
                            g.cycles(1);
                            for (;;) {
                                c.r[v0].d[0] = indice & 65535ull;
                                li(c, v0, c.r[v0].w[0] << 2);
                                li(c, v0, static_cast<std::uint32_t>(objeto) + c.r[v0].w[0]);
                                li(c, a0, g.read32((c.r[v0].w[0] + 288u)));
                                g.cycles(6);
                                if (c.r[a0].d[0] != 0ull) {
                                    g.cycles(2);
                                    co_await g.invoke(0x00136940u, 0x00276348u);
                                }
                                li(c, v0, static_cast<std::uint32_t>(indice) + 1u);
                                indice = c.r[v0].d[0] & 65535ull;
                                c.r[v0].d[0] = static_cast<std::int64_t>(indice) < 32ll ? 1ull : 0ull;
                                g.cycles(5);
                                const bool seguir = c.r[v0].d[0] != 0ull;
                                if (!seguir) break;
                                co_await g.loop(0x00276328u);
                            }
                            g.cycles(2);
                            li(c, a0, g.read32((static_cast<std::uint32_t>(objeto) + 140u)));
                            co_await g.invoke(0x0027F980u, 0x00276364u);
                        }
                        li(c, a0, g.read32((static_cast<std::uint32_t>(objeto) + 14824u)));
                        g.cycles(3);
                        if (c.r[a0].d[0] != 0ull) {
                            const std::uint32_t tabla3 = g.read32((c.r[a0].w[0] + 56u));
                            const std::uint32_t metodo3 = g.read32(tabla3 + 104u);
                            g.cycles(4);
                            co_await g.invoke(metodo3, 0x00276380u);
                        }
                        li(c, a0, g.read32((static_cast<std::uint32_t>(objeto) + 14828u)));
                        g.cycles(3);
                        if (c.r[a0].d[0] != 0ull) {
                            const std::uint32_t tabla4 = g.read32((c.r[a0].w[0] + 56u));
                            const std::uint32_t metodo4 = g.read32(tabla4 + 104u);
                            g.cycles(4);
                            co_await g.invoke(metodo4, 0x0027639Cu);
                        }
                        g.cycles(2);
                        g.write32((c.r[sp].w[0] + 108u), 0u);
                        co_await g.invoke(0x001363C0u, 0x002763A4u);
                        g.cycles(2);
                        co_await g.invoke(0x001363C0u, 0x002763ACu);
                        c.r[v1].sd[0] = static_cast<std::int32_t>(0x00470000u);
                        c.r[a0].sd[0] = static_cast<std::int32_t>(0x00470000u);
                        li(c, v1, g.read32((c.r[v1].w[0] - 31088u)));
                        flujos = g.read32((c.r[v0].w[0] + juego::reproductor_flujos));
                        total = word(g.read32((c.r[a0].w[0] - 31088u)));
                        c.r[v1].d[0] = 0ll < c.r[v1].sd[0] ? 1ull : 0ull;
                        g.cycles(8);
                        indice_flujo = 0ull;
                        if (c.r[v1].d[0] != 0ull) {
                            desplazamiento = 0ull;
                            g.cycles(1);
                            for (;;) {
                                li(c, v0, g.read32((flujos + 4u)));
                                li(c, a1, c.r[sp].w[0] + 108u);
                                g.cycles(4);
                                li(c, a0, c.r[v0].w[0] + static_cast<std::uint32_t>(desplazamiento));
                                co_await g.invoke(0x001CF3B0u, 0x002764C0u);
                                indice_flujo = word(static_cast<std::uint32_t>(indice_flujo) + 1u);
                                c.r[v1].d[0] = static_cast<std::int64_t>(indice_flujo) < static_cast<std::int64_t>(total) ? 1ull : 0ull;
                                g.cycles(4);
                                const bool seguir = c.r[v1].d[0] != 0ull;
                                desplazamiento = word(static_cast<std::uint32_t>(desplazamiento) + 40u);
                                if (!seguir) break;
                                co_await g.loop(0x002764B0u);
                            }
                            g.cycles(2);
                            c.r[v1].d[0] = g.read16((static_cast<std::uint32_t>(objeto) + 420u));
                            co_await g.loop(0x002763D0u);
                        } else {
                            c.r[v1].d[0] = g.read16((static_cast<std::uint32_t>(objeto) + 420u));
                            g.cycles(1);
                        }
                        li(c, v1, c.r[v1].w[0] + 1u);
                        g.cycles(3);
                        g.write16((static_cast<std::uint32_t>(objeto) + 420u), static_cast<std::uint16_t>(c.r[v1].w[0]));
                    }
                }
            } else {
                li(c, a0, g.read32((static_cast<std::uint32_t>(objeto) + 140u)));
                g.cycles(3);
                if (c.r[a0].d[0] != 0ull) {
                    g.cycles(2);
                    co_await g.invoke(0x00283350u, 0x0027644Cu);
                }
                c.r[v1].d[0] = g.read16((static_cast<std::uint32_t>(objeto) + 420u));
                li(c, v1, c.r[v1].w[0] + 1u);
                g.cycles(4);
                g.write16((static_cast<std::uint32_t>(objeto) + 420u), static_cast<std::uint16_t>(c.r[v1].w[0]));
            }
        } else {
            li(c, a0, g.read32((static_cast<std::uint32_t>(objeto) + 140u)));
            g.cycles(3);
            if (c.r[a0].d[0] != 0ull) {
                g.cycles(2);
                if (c.r[a0].d[0] != 0ull) {
                    const std::uint32_t tabla5 = g.read32((c.r[a0].w[0] + 56u));
                    const std::uint32_t metodo5 = g.read32(tabla5 + 44u);
                    g.cycles(4);
                    li(c, a1, 1u);
                    co_await g.invoke(metodo5, 0x00276480u);
                }
                g.write32((static_cast<std::uint32_t>(objeto) + 140u), 0u);
                g.cycles(1);
            }
            c.r[v1].d[0] = g.read16((static_cast<std::uint32_t>(objeto) + 420u));
            li(c, v1, c.r[v1].w[0] + 1u);
            g.cycles(4);
            g.write16((static_cast<std::uint32_t>(objeto) + 420u), static_cast<std::uint16_t>(c.r[v1].w[0]));
        }
    } else {
        g.cycles(2);
        co_await g.invoke(0x0027A8A0u, 0x0027649Cu);
        g.cycles(2);
        c.r[a0].d[0] = objeto;
        co_await g.invoke(0x00136940u, 0x002764A4u);
    }
    g.cycles(2);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_00276B40: pone en 0 los campos +72..+110 del objeto a0 (-1 en +88), llama a team_get_fighter_0028A510 y, segun el tipo de partida,
// fija una bandera. Llama a FUN_002B4550, FUN_003B5330, FUN_003B51E0, FUN_003B51B0, FUN_003B50C0 y FUN_003B4390 con valores del
// luchador convertidos a entero de 16 bits; escribe en +78 el valor +84 del reloj convertido y, si la bandera no es 0, escribe en
// +80 el campo +22 del guion.
Task FUN_00276B40(Guest &g) {
    Cpu &c = *g.c;
    std::uint64_t datos_luchador = 0;
    std::uint64_t medidores = 0;
    std::uint64_t bandera = 0;
    std::uint64_t datos_partida = 0;
    li(c, v0, 0u - 1u);
    c.r[a1].d[0] = 0ull;
    datos_partida = c.r[a0].d[0];
    g.write32((c.r[a0].w[0] + 96u), 0u);
    g.write32((c.r[a0].w[0] + 92u), 0u);
    g.write16((c.r[a0].w[0] + 86u), static_cast<std::uint16_t>(0u));
    g.write16((c.r[a0].w[0] + 84u), static_cast<std::uint16_t>(0u));
    g.write16((c.r[a0].w[0] + 82u), static_cast<std::uint16_t>(0u));
    g.write16((c.r[a0].w[0] + 80u), static_cast<std::uint16_t>(0u));
    g.write16((c.r[a0].w[0] + 78u), static_cast<std::uint16_t>(0u));
    g.write16((c.r[a0].w[0] + 76u), static_cast<std::uint16_t>(0u));
    g.write16((c.r[a0].w[0] + 74u), static_cast<std::uint16_t>(0u));
    g.write16((c.r[a0].w[0] + 72u), static_cast<std::uint16_t>(0u));
    g.write16((c.r[a0].w[0] + 88u), static_cast<std::uint16_t>(c.r[v0].w[0]));
    g.write32((c.r[a0].w[0] + 104u), 0u);
    g.write32((c.r[a0].w[0] + 100u), 0u);
    g.write8((c.r[a0].w[0] + 108u), static_cast<std::uint8_t>(0u));
    g.write8((c.r[a0].w[0] + 109u), static_cast<std::uint8_t>(0u));
    g.write8((c.r[a0].w[0] + 110u), static_cast<std::uint8_t>(0u));
    li(c, v0, g.read32((c.r[a0].w[0] + partida::combate)));
    g.cycles(28);
    li(c, a0, c.r[v0].w[0] + combate::equipos);
    co_await g.invoke(0x0028A510u, 0x00276BB0u);
    li(c, a0, g.read32((static_cast<std::uint32_t>(datos_partida) + partida::tipo_partida)));
    datos_luchador = c.r[v0].d[0];
    li(c, v0, 2u);
    bandera = 0ull;
    g.cycles(6);
    medidores = word(static_cast<std::uint32_t>(datos_luchador) + 16532u);
    bool sumar_estado = true;  // falso: a0 ya quedo cargado con un ciclo menos
    if (c.r[a0].d[0] != c.r[v0].d[0]) {
        li(c, v1, 1u);
        g.cycles(3);
        if (c.r[a0].d[0] != c.r[v1].d[0]) {
            li(c, v0, 5u);
            g.cycles(3);
            if (c.r[a0].d[0] != c.r[v0].d[0]) {
                g.cycles(2);
                li(c, a0, static_cast<std::uint32_t>(datos_luchador) + luchador::estado);
                sumar_estado = false;
            } else {
                bandera = c.r[v1].d[0] & 255ull;
                g.cycles(1);
            }
        }
    }
    if (sumar_estado) {
        li(c, a0, static_cast<std::uint32_t>(datos_luchador) + luchador::estado);
        g.cycles(1);
    }
    g.cycles(2);
    co_await g.invoke(0x002B4550u, 0x00276BF8u);
    c.f[12] = c.f[0];
    g.cycles(3);
    c.r[a0].d[0] = medidores;
    co_await g.invoke(0x003B5330u, 0x00276C04u);
    std::uint32_t valor_f = g.read32((static_cast<std::uint32_t>(datos_luchador) + luchador::estado_danio_acumulado));
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x4F000000u);
    c.f[0] = c.r[v0].w[0];
    fpu_compare(c, fp::key(c.f[0]) <= fp::key(valor_f));
    g.cycles(7);
    if ((c.fcr31 & kFpuCondition) == 0) {
        c.f[0] = fp::cvt_w_s(valor_f);
        li(c, a1, c.f[0]);
        g.cycles(4);
        c.r[a1].d[0] = c.r[a1].d[0] & 65535ull;
    } else {
        c.f[0] = fp::ee::sub(c.fcr31, valor_f, c.f[0]);
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x80000000u);
        c.f[0] = fp::cvt_w_s(c.f[0]);
        li(c, a1, c.f[0]);
        c.r[a1].d[0] = c.r[a1].d[0] | c.r[v0].d[0];
        c.r[a1].d[0] = c.r[a1].d[0] & 65535ull;
        g.cycles(7);
    }
    g.cycles(2);
    c.r[a0].d[0] = medidores;
    co_await g.invoke(0x003B51E0u, 0x00276C54u);
    c.r[a1].d[0] = g.read16((static_cast<std::uint32_t>(datos_luchador) + 16524u));
    g.cycles(3);
    c.r[a0].d[0] = medidores;
    co_await g.invoke(0x003B51B0u, 0x00276C60u);
    valor_f = g.read32((static_cast<std::uint32_t>(datos_luchador) + luchador::estado + estado_luchador::medidor));
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x4F000000u);
    c.f[0] = c.r[v0].w[0];
    fpu_compare(c, fp::key(c.f[0]) <= fp::key(valor_f));
    g.cycles(7);
    if ((c.fcr31 & kFpuCondition) == 0) {
        c.f[0] = fp::cvt_w_s(valor_f);
        li(c, a1, c.f[0]);
        g.cycles(4);
        c.r[a1].d[0] = c.r[a1].d[0] & 65535ull;
    } else {
        c.f[0] = fp::ee::sub(c.fcr31, valor_f, c.f[0]);
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x80000000u);
        c.f[0] = fp::cvt_w_s(c.f[0]);
        li(c, a1, c.f[0]);
        c.r[a1].d[0] = c.r[a1].d[0] | c.r[v0].d[0];
        c.r[a1].d[0] = c.r[a1].d[0] & 65535ull;
        g.cycles(7);
    }
    g.cycles(2);
    c.r[a0].d[0] = medidores;
    co_await g.invoke(0x003B50C0u, 0x00276CB0u);
    c.r[a0].d[0] = medidores;
    c.r[a1].d[0] = bandera;
    g.cycles(4);
    li(c, a2, static_cast<std::uint32_t>(datos_partida) + 72u);
    co_await g.invoke(0x003B4390u, 0x00276CC0u);
    li(c, a0, g.read32((static_cast<std::uint32_t>(datos_partida) + partida::combate)));
    c.r[v1].sd[0] = static_cast<std::int32_t>(0x4F000000u);
    c.f[0] = c.r[v1].w[0];
    li(c, v1, g.read32((c.r[a0].w[0] + combate::hud)));
    li(c, v1, g.read32((c.r[v1].w[0] + hud::reloj)));
    valor_f = g.read32((c.r[v1].w[0] + 84u));
    fpu_compare(c, fp::key(c.f[0]) <= fp::key(valor_f));
    g.cycles(9);
    if ((c.fcr31 & kFpuCondition) == 0) {
        c.f[0] = fp::cvt_w_s(valor_f);
        li(c, a0, c.f[0]);
        g.cycles(4);
        c.r[a0].d[0] = c.r[a0].d[0] & 65535ull;
    } else {
        c.f[0] = fp::ee::sub(c.fcr31, valor_f, c.f[0]);
        c.r[v1].sd[0] = static_cast<std::int32_t>(0x80000000u);
        c.f[0] = fp::cvt_w_s(c.f[0]);
        li(c, a0, c.f[0]);
        c.r[a0].d[0] = c.r[a0].d[0] | c.r[v1].d[0];
        c.r[a0].d[0] = c.r[a0].d[0] & 65535ull;
        g.cycles(7);
    }
    g.cycles(2);
    g.write16((static_cast<std::uint32_t>(datos_partida) + 78u), static_cast<std::uint16_t>(c.r[a0].w[0]));
    if (bandera != 0ull) {
        li(c, v1, g.read32((static_cast<std::uint32_t>(datos_partida) + partida::combate)));
        li(c, v1, g.read32((c.r[v1].w[0] + combate::guion)));
        c.r[v1].d[0] = g.read16((c.r[v1].w[0] + 22u));
        g.cycles(5);
        g.write16((static_cast<std::uint32_t>(datos_partida) + 80u), static_cast<std::uint16_t>(c.r[v1].w[0]));
        co_await g.loop(0x00276D18u);
    }
    g.cycles(2);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_00277D20: recorre 2 elementos de 132 bytes del combate (base +276); si el elemento tiene objeto y FUN_002B0C40 da un valor no
// cero en +16620, y su metodo +172 devuelve 0, llama a get_pads_00135C90 y pad_get_pressed_0013B180 con el valor del metodo +224;
// con el bit 8 puesto, partida == 6, combate == 1 y paso == 11 escribe mando_pausa, limpia campos en 0x005116F8 y pone paso = 20.
// Si ningun elemento llego a llamar a get_pads_00135C90, hace la misma comprobacion con los mandos 0 y 1. Devuelve v0.
Task FUN_00277D20(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t s3_partida = c.r[a0].w[0];
    bool revisar_mandos = true;
    std::uint64_t indice = 0ull;
    g.cycles(10);

    // Con a0 = 0x00510000: pone en 0x005116F8 los campos +40, +36, +32 (byte) y +20 en cero; deja v1 = 20.
    const auto limpiar_00277D20 = [&]() {
        li(c, a0, c.r[a0].w[0] + 5880u);
        li(c, v1, 20u);
        g.write32((c.r[a0].w[0] + 40u), 0u);
        g.write32((c.r[a0].w[0] + 36u), 0u);
        g.write8((c.r[a0].w[0] + 32u), static_cast<std::uint8_t>(0u));
        g.write32((c.r[a0].w[0] + 20u), 0u);
    };

    for (;;) {
        li(c, a0, g.read32((s3_partida + partida::combate)));
        c.r[a2].d[0] = indice & 65535ull;
        li(c, a1, c.r[a2].w[0] << 5);
        li(c, v1, 0u - 1u);
        li(c, a1, c.r[a1].w[0] + c.r[a2].w[0]);
        li(c, a1, c.r[a1].w[0] << 2);
        li(c, a0, c.r[a0].w[0] + c.r[a1].w[0]);
        li(c, a1, c.r[a0].w[0] + 276u);
        c.r[a0].sd[0] = static_cast<std::int16_t>(g.read16((c.r[a0].w[0] + 404u)));
        g.cycles(11);
        if (c.r[a0].d[0] == c.r[v1].d[0]) {
            g.cycles(2);
            c.r[a0].d[0] = 0ull;
        } else {
            li(c, v1, c.r[a0].w[0] << 2);
            li(c, v1, c.r[a1].w[0] + c.r[v1].w[0]);
            li(c, a0, g.read32((c.r[v1].w[0] + 64u)));
            g.cycles(3);
        }
        g.cycles(2);
        if (c.r[a0].d[0] != 0ull) {
            g.cycles(2);
            co_await g.invoke(0x002B0C40u, 0x00277D98u);
            const std::uint64_t objeto = word(g.read32((c.r[v0].w[0] + 16620u)));
            g.cycles(3);
            if (objeto != 0ull) {
                std::uint32_t tabla = g.read32((static_cast<std::uint32_t>(objeto) + 56u));
                std::uint32_t metodo = g.read32((tabla + 172u));
                g.cycles(4);
                c.r[a0].d[0] = objeto;
                co_await g.invoke(metodo, 0x00277DB4u);
                c.r[v1].d[0] = c.r[v0].d[0] & 65535ull;
                g.cycles(3);
                if (c.r[v1].d[0] == 0ull) {
                    g.cycles(2);
                    revisar_mandos = false;
                    co_await g.invoke(0x00135C90u, 0x00277DC8u);
                    tabla = g.read32((static_cast<std::uint32_t>(objeto) + 56u));
                    const std::uint64_t mandos = c.r[v0].d[0];
                    metodo = g.read32((tabla + 224u));
                    g.cycles(5);
                    c.r[a0].d[0] = objeto;
                    co_await g.invoke(metodo, 0x00277DDCu);
                    c.r[a1].d[0] = c.r[v0].d[0] << 48;
                    c.r[a0].d[0] = mandos;
                    g.cycles(4);
                    c.r[a1].d[0] = static_cast<std::uint64_t>(c.r[a1].sd[0] >> 48);
                    co_await g.invoke(0x0013B180u, 0x00277DECu);
                    c.r[v1].d[0] = c.r[v0].d[0] & 65535ull;
                    c.r[v1].d[0] = c.r[v1].d[0] & 8ull;
                    g.cycles(4);
                    if (c.r[v1].d[0] != 0ull) {
                        tabla = g.read32((static_cast<std::uint32_t>(objeto) + 56u));
                        metodo = g.read32((tabla + 224u));
                        g.cycles(4);
                        c.r[a0].d[0] = objeto;
                        co_await g.invoke(metodo, 0x00277E0Cu);
                        c.r[a0].d[0] = g.read16((s3_partida));
                        c.r[a1].d[0] = c.r[v0].d[0] << 48;
                        li(c, v1, 6u);
                        g.cycles(5);
                        c.r[a1].d[0] = static_cast<std::uint64_t>(c.r[a1].sd[0] >> 48);
                        if (c.r[a0].d[0] == c.r[v1].d[0]) {
                            li(c, a0, g.read32((s3_partida + partida::combate)));
                            li(c, v1, 1u);
                            c.r[a0].d[0] = g.read16((c.r[a0].w[0]));
                            g.cycles(5);
                            if (c.r[a0].d[0] == c.r[v1].d[0]) {
                                c.r[a0].d[0] = g.read16((s3_partida + partida::paso));
                                li(c, v1, paso_partida::sonido_cierre);
                                g.cycles(4);
                                if (c.r[a0].d[0] == c.r[v1].d[0]) {
                                    li(c, a0, 0x00510000u);
                                    g.write16((s3_partida + partida::mando_pausa), static_cast<std::uint16_t>(c.r[a1].w[0]));
                                    limpiar_00277D20();
                                    g.write16((s3_partida + partida::paso), static_cast<std::uint16_t>(c.r[v1].w[0]));
                                    g.cycles(9);
                                }
                            }
                        }
                    }
                }
            }
        }
        li(c, v1, static_cast<std::uint32_t>(indice) + 1u);
        indice = c.r[v1].d[0] & 65535ull;
        c.r[v1].d[0] = static_cast<std::int64_t>(indice) < 2ll ? 1ull : 0ull;
        g.cycles(5);
        if (c.r[v1].d[0] == 0ull) {
            break;
        }
        co_await g.loop(0x00277D48u);
    }
    g.cycles(2);
    if (revisar_mandos) {
        std::uint64_t mando = 0ull;
        g.cycles(1);
        for (;;) {
            g.cycles(2);
            co_await g.invoke(0x00135C90u, 0x00277E98u);
            c.r[a0].d[0] = c.r[v0].d[0];
            g.cycles(3);
            c.r[a1].d[0] = mando;
            co_await g.invoke(0x0013B180u, 0x00277EA4u);
            c.r[v1].d[0] = c.r[v0].d[0] & 65535ull;
            c.r[v1].d[0] = c.r[v1].d[0] & 8ull;
            c.r[v1].d[0] = 0ull < c.r[v1].d[0] ? 1ull : 0ull;
            c.r[v1].d[0] = c.r[v1].d[0] ^ 1ull;
            g.cycles(6);
            if (c.r[v1].d[0] == 0ull) {
                c.r[a0].d[0] = g.read16((s3_partida));
                li(c, v1, 6u);
                g.cycles(4);
                if (c.r[a0].d[0] != c.r[v1].d[0]) {
                    g.cycles(1);
                    g.cycles(7);
                    co_return c.r[v0].d[0];
                }
                li(c, a0, g.read32((s3_partida + partida::combate)));
                li(c, v1, 1u);
                c.r[a0].d[0] = g.read16((c.r[a0].w[0]));
                g.cycles(5);
                if (c.r[a0].d[0] != c.r[v1].d[0]) {
                    g.cycles(1);
                    g.cycles(7);
                    co_return c.r[v0].d[0];
                }
                c.r[a0].d[0] = g.read16((s3_partida + partida::paso));
                li(c, v1, paso_partida::sonido_cierre);
                g.cycles(4);
                if (c.r[a0].d[0] != c.r[v1].d[0]) {
                    g.cycles(1);
                    g.cycles(7);
                    co_return c.r[v0].d[0];
                }
                li(c, a0, 0x00510000u);
                g.write16((s3_partida + partida::mando_pausa), static_cast<std::uint16_t>(static_cast<std::uint32_t>(mando)));
                limpiar_00277D20();
                g.cycles(10);
                g.write16((s3_partida + partida::paso), static_cast<std::uint16_t>(c.r[v1].w[0]));
                co_await g.loop(0x00277E84u);
                g.cycles(2);
                g.cycles(7);
                co_return c.r[v0].d[0];
            }
            li(c, v1, static_cast<std::uint32_t>(mando) + 1u);
            mando = c.r[v1].d[0] << 48;
            mando = static_cast<std::uint64_t>(static_cast<std::int64_t>(mando) >> 48);
            c.r[v1].d[0] = static_cast<std::int64_t>(mando) < 2ll ? 1ull : 0ull;
            g.cycles(6);
            if (c.r[v1].d[0] == 0ull) {
                break;
            }
            co_await g.loop(0x00277E90u);
        }
        g.cycles(2);
        co_await g.loop(0x00277E84u);
    }
    g.cycles(2);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// match_state_04_prepare_round_002783C0: si el paso no es 0, retorna. Si no, escribe el byte carga_en_curso, llama a
// FUN_00160640 y FUN_002AEDD0 si hay escenario y, segun el tiempo, llama a hud_clock_place_hidden_001C6D50 o marca las banderas
// del reloj y escribe su +80. Llama a FUN_0027FD70, recorre 32 entradas de 448 bytes (las que no tienen 255 en +448), escribe
// campos de combate, llama a otras funciones (dos mas si el tipo de partida es 5, 2 o 1) y deja la media palabra +0 de la partida en 5 y el paso en 0.
Task match_state_04_prepare_round_002783C0(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t tiempo_f;
    std::uint64_t objeto;
    std::uint32_t jugador;
    std::uint64_t destino;
    std::uint64_t indice;
    std::uint64_t s4_partida;
    std::uint32_t origen868;
    // Entero sin signo (en valor) convertido a flotante; si es negativo como entero de 64 bits se parte en dos y se suma.
    auto aFlotante_002783C0 = [&](std::uint64_t valor) -> std::uint32_t {
        std::uint32_t resultado;
        if (static_cast<std::int64_t>(valor) >= 0) {
            c.f[0] = static_cast<std::uint32_t>(valor);
            g.cycles(3);
            resultado = fp::cvt_s_w(c.f[0]);
        } else {
            li(c, v1, static_cast<std::uint32_t>(valor) >> 1);
            c.r[v0].d[0] = valor & 1ull;
            c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
            c.f[0] = c.r[v1].w[0];
            resultado = fp::cvt_s_w(c.f[0]);
            resultado = fp::ee::add(c.fcr31, resultado, resultado);
            g.cycles(7);
        }
        return resultado;
    };
    c.r[v1].d[0] = g.read16((c.r[a0].w[0] + partida::paso));
    g.cycles(11);
    s4_partida = c.r[a0].d[0];
    if (c.r[v1].d[0] != 0ull) {
        g.cycles(2);
        g.cycles(8);
        co_return c.r[v0].d[0];
    }
    g.cycles(2);
    objeto = word(1u);
    co_await g.invoke(0x001363C0u, 0x002783FCu);
    g.write8((c.r[v0].w[0] + juego::carga_en_curso), static_cast<std::uint8_t>(static_cast<std::uint32_t>(objeto)));
    li(c, v0, g.read32((static_cast<std::uint32_t>(s4_partida) + partida::combate)));
    objeto = word(g.read32((c.r[v0].w[0] + combate::escenario)));
    g.cycles(5);
    if (objeto != 0ull) {
        g.cycles(2);
        c.r[a0].d[0] = objeto;
        co_await g.invoke(0x00160640u, 0x00278418u);
        g.cycles(2);
        c.r[a0].d[0] = objeto;
        co_await g.invoke(0x002AEDD0u, 0x00278420u);
    }
    c.r[a0].d[0] = g.read16((static_cast<std::uint32_t>(s4_partida) + partida::tiempo));
    g.cycles(3);
    if (c.r[a0].d[0] == 0ull) {
        li(c, v0, g.read32((static_cast<std::uint32_t>(s4_partida) + partida::combate)));
        li(c, v0, g.read32((c.r[v0].w[0] + combate::hud)));
        g.cycles(4);
        li(c, a0, g.read32((c.r[v0].w[0] + hud::reloj)));
        co_await g.invoke(0x001C6D50u, 0x00278628u);
        g.cycles(2);
        li(c, v0, g.read32((static_cast<std::uint32_t>(s4_partida) + partida::combate)));
        co_await g.loop(0x00278500u);
    } else {
        li(c, v0, g.read32((static_cast<std::uint32_t>(s4_partida) + partida::combate)));
        li(c, v0, g.read32((c.r[v0].w[0] + combate::hud)));
        li(c, a1, g.read32((c.r[v0].w[0] + hud::reloj)));
        c.r[v0].d[0] = g.read16((c.r[a1].w[0] + reloj_combate::banderas));
        c.r[v0].d[0] = c.r[v0].d[0] | 64ull;
        g.cycles(7);
        g.write16((c.r[a1].w[0] + reloj_combate::banderas), static_cast<std::uint16_t>(c.r[v0].w[0]));
        tiempo_f = aFlotante_002783C0(c.r[a0].d[0]);
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x4F000000u);
        c.f[0] = c.r[v0].w[0];
        fpu_compare(c, fp::key(c.f[0]) <= fp::key(tiempo_f));
        g.cycles(6);
        if ((c.fcr31 & kFpuCondition) == 0) {
            c.f[0] = fp::cvt_w_s(tiempo_f);
            li(c, a0, c.f[0]);
            g.cycles(4);
            c.r[a0].d[0] = c.r[a0].d[0] & 65535ull;
        } else {
            c.f[0] = fp::ee::sub(c.fcr31, tiempo_f, c.f[0]);
            c.r[v0].sd[0] = static_cast<std::int32_t>(0x80000000u);
            c.f[0] = fp::cvt_w_s(c.f[0]);
            li(c, a0, c.f[0]);
            c.r[a0].d[0] = c.r[a0].d[0] | c.r[v0].d[0];
            c.r[a0].d[0] = c.r[a0].d[0] & 65535ull;
            g.cycles(7);
        }
        g.cycles(2);
        tiempo_f = aFlotante_002783C0(c.r[a0].d[0]);
        c.r[v0].d[0] = word(0x3F7D70A4u);
        c.f[0] = c.r[v0].w[0];
        c.f[0] = fp::ee::add(c.fcr31, c.f[0], tiempo_f);
        g.write32((c.r[a1].w[0] + 80u), c.f[0]);
        li(c, v0, g.read32((static_cast<std::uint32_t>(s4_partida) + partida::combate)));
        g.cycles(7);
    }
    li(c, v0, g.read32((c.r[v0].w[0] + 1156u)));
    li(c, v1, g.read32((c.r[v0].w[0] + 84u)));
    c.r[v0].d[0] = g.read16((c.r[v1].w[0] + 66u));
    c.r[v0].d[0] = c.r[v0].d[0] & 65533ull;
    g.write16((c.r[v1].w[0] + 66u), static_cast<std::uint16_t>(c.r[v0].w[0]));
    g.cycles(7);
    li(c, a0, g.read32((static_cast<std::uint32_t>(s4_partida) + partida::combate)));
    co_await g.invoke(0x0027FD70u, 0x0027851Cu);
    indice = 0ull;
    g.cycles(1);
    for (;;) {
        c.r[a0].d[0] = indice & 65535ull;
        li(c, v0, 255u);
        li(c, v1, c.r[a0].w[0] << 3);
        li(c, v1, c.r[v1].w[0] - c.r[a0].w[0]);
        li(c, v1, c.r[v1].w[0] << 6);
        jugador = static_cast<std::uint32_t>(s4_partida) + c.r[v1].w[0];
        c.r[v1].d[0] = g.read16((jugador + 448u));
        g.cycles(9);
        const bool distinto = c.r[v1].d[0] != c.r[v0].d[0];
        objeto = word(jugador + 448u);
        if (!distinto) {
            g.cycles(1);
        } else {
            li(c, v0, c.r[a0].w[0] << 2);
            li(c, v0, static_cast<std::uint32_t>(s4_partida) + c.r[v0].w[0]);
            li(c, a0, jugador + 464u);
            li(c, v0, g.read32((c.r[v0].w[0] + 160u)));
            g.cycles(6);
            destino = word(c.r[v0].w[0] + 16224u);
            co_await g.invoke(0x002B4550u, 0x00278648u);
            c.f[12] = c.f[0];
            g.cycles(3);
            c.r[a0].d[0] = destino;
            co_await g.invoke(0x002B43A0u, 0x00278654u);
            c.f[12] = g.read32((jugador + 568u));
            c.f[0] = 0u;
            fpu_compare(c, fp::key(c.f[12]) == fp::key(c.f[0]));
            g.cycles(6);
            if ((c.fcr31 & kFpuCondition) != 0) {
                c.r[a1].d[0] = g.read16((static_cast<std::uint32_t>(objeto)));
                g.cycles(3);
                c.r[a0].d[0] = destino;
                co_await g.invoke(0x002B3F20u, 0x002786DCu);
                g.cycles(2);
                co_await g.loop(0x00278678u);
            } else {
                g.cycles(2);
                c.r[a0].d[0] = destino;
                co_await g.invoke(0x002B40B0u, 0x00278674u);
                g.cycles(1);
            }
            c.r[v0].sd[0] = static_cast<std::int32_t>(0x43480000u);
            tiempo_f = g.read32((jugador + 856u));
            c.f[0] = c.r[v0].w[0];
            fpu_compare(c, fp::key(tiempo_f) <= fp::key(c.f[0]));
            g.cycles(7);
            if ((c.fcr31 & kFpuCondition) == 0) {
                tiempo_f = c.f[0];
                g.cycles(1);
            }
            c.r[a0].d[0] = destino;
            g.write32((static_cast<std::uint32_t>(destino) + 92u), tiempo_f);
            c.f[12] = g.read32((jugador + 868u));
            g.cycles(5);
            origen868 = jugador + 868u;
            co_await g.invoke(0x002B4330u, 0x002786ACu);
            c.f[12] = g.read32((jugador + 872u));
            c.r[a0].d[0] = destino;
            g.cycles(4);
            objeto = word(jugador + 872u);
            co_await g.invoke(0x002B4320u, 0x002786BCu);
            c.f[0] = g.read32((origen868));
            g.write32((static_cast<std::uint32_t>(destino) + 276u), c.f[0]);
            c.f[0] = g.read32((static_cast<std::uint32_t>(objeto)));
            g.cycles(5);
            g.write32((static_cast<std::uint32_t>(destino) + 280u), c.f[0]);
            co_await g.loop(0x00278548u);
        }
        li(c, v0, static_cast<std::uint32_t>(indice) + 1u);
        indice = c.r[v0].d[0] & 65535ull;
        c.r[v0].d[0] = static_cast<std::int64_t>(indice) < 32ll ? 1ull : 0ull;
        g.cycles(5);
        if (c.r[v0].d[0] == 0ull) break;
        co_await g.loop(0x00278520u);
    }
    li(c, v0, g.read32((static_cast<std::uint32_t>(s4_partida) + partida::combate)));
    g.write8((c.r[v0].w[0] + combate::saltar_entrada), static_cast<std::uint8_t>(0u));
    li(c, v0, g.read32((static_cast<std::uint32_t>(s4_partida) + partida::combate)));
    g.write8((c.r[v0].w[0] + 2239u), static_cast<std::uint8_t>(0u));
    li(c, v0, g.read32((static_cast<std::uint32_t>(s4_partida) + partida::combate)));
    g.write16((c.r[v0].w[0] + 2244u), static_cast<std::uint16_t>(0u));
    li(c, v0, g.read32((static_cast<std::uint32_t>(s4_partida) + partida::combate)));
    li(c, a0, g.read32((c.r[v0].w[0] + combate::guion)));
    g.cycles(10);
    if (c.r[a0].d[0] != 0ull) {
        g.cycles(2);
        co_await g.invoke(0x00333740u, 0x0027858Cu);
    }
    g.cycles(2);
    li(c, a0, g.read32((static_cast<std::uint32_t>(s4_partida) + partida::combate)));
    co_await g.invoke(0x00280420u, 0x00278594u);
    li(c, v1, g.read32((static_cast<std::uint32_t>(s4_partida) + partida::tipo_partida)));
    li(c, v0, 5u);
    g.cycles(4);
    bool tipo_5_2_1 = c.r[v1].d[0] == c.r[v0].d[0];
    if (!tipo_5_2_1) {
        li(c, v0, 2u);
        g.cycles(3);
        tipo_5_2_1 = c.r[v1].d[0] == c.r[v0].d[0];
    }
    if (!tipo_5_2_1) {
        li(c, v0, 1u);
        g.cycles(3);
        tipo_5_2_1 = c.r[v1].d[0] == c.r[v0].d[0];
    }
    if (tipo_5_2_1) {
        li(c, v0, g.read32((static_cast<std::uint32_t>(s4_partida) + partida::combate)));
        c.r[a1].d[0] = 0ull;
        g.cycles(4);
        li(c, a0, c.r[v0].w[0] + combate::equipos);
        co_await g.invoke(0x0028A510u, 0x002786F8u);
        objeto = word(c.r[v0].w[0] + 16532u);
        g.cycles(3);
        c.r[a0].d[0] = objeto;
        co_await g.invoke(0x003B5370u, 0x00278704u);
        li(c, v0, 1u);
        g.cycles(3);
        g.write8((static_cast<std::uint32_t>(objeto)), static_cast<std::uint8_t>(c.r[v0].w[0]));
        co_await g.loop(0x002785BCu);
    }
    g.cycles(2);
    li(c, a0, g.read32((static_cast<std::uint32_t>(s4_partida) + partida::combate)));
    co_await g.invoke(0x00281900u, 0x002785C4u);
    g.cycles(2);
    co_await g.invoke(0x001363C0u, 0x002785CCu);
    li(c, a1, g.read32((c.r[v0].w[0] + 8u)));
    g.cycles(3);
    if (c.r[a1].d[0] != 0ull) {
        li(c, a1, c.r[a1].w[0] + 672u);
        g.cycles(1);
    }
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x00460000u);
    li(c, v1, g.read32((static_cast<std::uint32_t>(s4_partida) + partida::combate)));
    c.f[12] = g.read32((c.r[v0].w[0] + 21712u));
    li(c, v0, g.read32((c.r[v1].w[0] + 128u)));
    g.cycles(6);
    li(c, a0, g.read32((c.r[v0].w[0])));
    co_await g.invoke(0x00189000u, 0x002785F4u);
    li(c, a0, g.read32((static_cast<std::uint32_t>(s4_partida) + partida::combate)));
    li(c, a1, 1u);
    li(c, v1, 5u);
    g.write8((c.r[a0].w[0] + combate::control_bloqueado), static_cast<std::uint8_t>(c.r[a1].w[0]));
    g.write8((static_cast<std::uint32_t>(s4_partida) + 14820u), static_cast<std::uint8_t>(0u));
    g.write16((static_cast<std::uint32_t>(s4_partida)), static_cast<std::uint16_t>(c.r[v1].w[0]));
    g.write16((static_cast<std::uint32_t>(s4_partida) + partida::paso), static_cast<std::uint16_t>(0u));
    g.cycles(9);
    g.write8((static_cast<std::uint32_t>(s4_partida) + 435u), static_cast<std::uint8_t>(0u));
    co_await g.loop(0x002783ECu);
    g.cycles(2);
    g.cycles(8);
    co_return c.r[v0].d[0];
}

// match_state_00_create_battle_00279A20: recibe a0 (partida). Escribe 255 en +416 y +418 y recorre 32 registros de
// 448 bytes desde +448: si su u16 +0 no es 255 y es menor que 29, y el u16 de partida+416+2*(u16 +8 del registro)
// vale 255, copia ahi el u16 +0. Pone a 0 las palabras +160..+287 y +288..+415 y varios campos. Llama a
// get_game_001363C0, pide 2272 bytes a operator_new_00100590 (FUN_00283420 si no es nulo), guarda el puntero en
// partida::combate, llama a FUN_00282AE0, get_game_001363C0, FUN_0025CAA0, FUN_00282760 y FUN_00282630 y escribe
// campos finales.
Task match_state_00_create_battle_00279A20(Guest &g) {
    Cpu &c = *g.c;
    li(c, t0, 255u);
    c.r[t1].d[0] = 0ull;
    g.write16((c.r[a0].w[0] + 418u), static_cast<std::uint16_t>(c.r[t0].w[0]));
    const std::uint64_t partida_dir = c.r[a0].d[0];
    g.write16((c.r[a0].w[0] + 416u), static_cast<std::uint16_t>(c.r[t0].w[0]));
    c.r[a0].d[0] = 0ull + static_cast<std::uint64_t>(2ll);
    c.r[a1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    g.cycles(11);
    for (;;) {
        c.r[v1].d[0] = c.r[t1].d[0] & 65535ull;
        li(c, v0, c.r[v1].w[0] << 3);
        li(c, v0, c.r[v0].w[0] - c.r[v1].w[0]);
        li(c, v0, c.r[v0].w[0] << 6);
        li(c, v0, static_cast<std::uint32_t>(partida_dir) + c.r[v0].w[0]);
        c.r[a2].d[0] = g.read16((c.r[v0].w[0] + 448u));
        g.cycles(8);
        const bool vacio = c.r[a2].d[0] == c.r[t0].d[0];
        li(c, a3, c.r[v0].w[0] + 448u);
        if (!vacio) {
            c.r[v1].d[0] = c.r[a2].d[0] & 65535ull;
            c.r[v0].d[0] = c.r[v1].sd[0] < 29ll ? 1ull : 0ull;
            g.cycles(4);
            if (c.r[v0].d[0] != 0ull) {
                g.cycles(2);
                c.r[v0].d[0] = 0ull;
                co_await g.loop(0x00279A98u);
            } else {
                const bool menor_38 = c.r[v1].sd[0] < 38ll;
                g.cycles(3);
                if (menor_38) {
                    g.cycles(2);
                    c.r[v0].d[0] = c.r[a1].d[0];
                } else {
                    c.r[v0].d[0] = c.r[a0].d[0];
                    g.cycles(2);
                }
            }
            c.r[v0].d[0] = c.r[v0].d[0] & 65535ull;
            g.cycles(3);
            if (c.r[v0].d[0] == 0ull) {
                c.r[v0].d[0] = g.read16((c.r[a3].w[0] + 8u));
                li(c, v0, c.r[v0].w[0] << 1);
                li(c, v0, static_cast<std::uint32_t>(partida_dir) + c.r[v0].w[0]);
                li(c, v1, c.r[v0].w[0] + 416u);
                c.r[v0].d[0] = g.read16((c.r[v0].w[0] + 416u));
                g.cycles(7);
                if (c.r[v0].d[0] == c.r[t0].d[0]) {
                    g.write16((c.r[v1].w[0]), static_cast<std::uint16_t>(c.r[a2].w[0]));
                    g.cycles(2);
                }
            }
        }
        li(c, v0, c.r[t1].w[0] + 1u);
        c.r[t1].d[0] = c.r[v0].d[0] & 65535ull;
        c.r[v0].d[0] = c.r[t1].sd[0] < 32ll ? 1ull : 0ull;
        g.cycles(5);
        if (c.r[v0].d[0] == 0ull) {
            break;
        }
        co_await g.loop(0x00279A4Cu);
    }
    c.r[a0].d[0] = 0ull;
    g.cycles(1);
    for (;;) {
        c.r[v1].d[0] = c.r[a0].d[0] & 65535ull;
        li(c, v0, c.r[a0].w[0] + 8u);
        li(c, v1, c.r[v1].w[0] << 2);
        c.r[a0].d[0] = c.r[v0].d[0] & 65535ull;
        li(c, v1, static_cast<std::uint32_t>(partida_dir) + c.r[v1].w[0]);
        c.r[v0].d[0] = c.r[a0].sd[0] < 32ll ? 1ull : 0ull;
        for (std::uint32_t desp = 0u; desp < 28u; desp += 4u) {
            g.write32((c.r[v1].w[0] + 160u + desp), 0u);
            g.write32((c.r[v1].w[0] + 288u + desp), 0u);
        }
        g.write32((c.r[v1].w[0] + 188u), 0u);
        g.cycles(23);
        g.write32((c.r[v1].w[0] + 316u), 0u);
        if (c.r[v0].d[0] == 0ull) {
            break;
        }
        co_await g.loop(0x00279AE0u);
    }
    g.write16((static_cast<std::uint32_t>(partida_dir) + 14800u), static_cast<std::uint16_t>(0u));
    const std::uint32_t uno = 1u;
    g.write32((static_cast<std::uint32_t>(partida_dir) + 60u), uno);
    li(c, v0, 0u - 1u);
    g.write8((static_cast<std::uint32_t>(partida_dir) + 64u), static_cast<std::uint8_t>(0u));
    g.write8((static_cast<std::uint32_t>(partida_dir) + 65u), static_cast<std::uint8_t>(0u));
    g.write32((static_cast<std::uint32_t>(partida_dir) + partida::tipo_fin), 0u);
    g.write32((static_cast<std::uint32_t>(partida_dir) + 112u), 0u);
    g.write16((static_cast<std::uint32_t>(partida_dir) + 116u), static_cast<std::uint16_t>(0u));
    g.write32((static_cast<std::uint32_t>(partida_dir) + 120u), 0u);
    g.write16((static_cast<std::uint32_t>(partida_dir) + 124u), static_cast<std::uint16_t>(0u));
    g.write32((static_cast<std::uint32_t>(partida_dir) + 96u), 0u);
    g.write32((static_cast<std::uint32_t>(partida_dir) + 92u), 0u);
    g.write16((static_cast<std::uint32_t>(partida_dir) + 86u), static_cast<std::uint16_t>(0u));
    g.write16((static_cast<std::uint32_t>(partida_dir) + 84u), static_cast<std::uint16_t>(0u));
    g.write16((static_cast<std::uint32_t>(partida_dir) + 82u), static_cast<std::uint16_t>(0u));
    g.write16((static_cast<std::uint32_t>(partida_dir) + 80u), static_cast<std::uint16_t>(0u));
    g.write16((static_cast<std::uint32_t>(partida_dir) + 78u), static_cast<std::uint16_t>(0u));
    g.write16((static_cast<std::uint32_t>(partida_dir) + 76u), static_cast<std::uint16_t>(0u));
    g.write16((static_cast<std::uint32_t>(partida_dir) + 74u), static_cast<std::uint16_t>(0u));
    g.write16((static_cast<std::uint32_t>(partida_dir) + 72u), static_cast<std::uint16_t>(0u));
    g.write16((static_cast<std::uint32_t>(partida_dir) + 88u), static_cast<std::uint16_t>(c.r[v0].w[0]));
    g.write32((static_cast<std::uint32_t>(partida_dir) + 104u), 0u);
    g.write32((static_cast<std::uint32_t>(partida_dir) + 100u), 0u);
    g.write8((static_cast<std::uint32_t>(partida_dir) + 108u), static_cast<std::uint8_t>(0u));
    g.write8((static_cast<std::uint32_t>(partida_dir) + 109u), static_cast<std::uint8_t>(0u));
    g.cycles(28);
    g.write8((static_cast<std::uint32_t>(partida_dir) + 110u), static_cast<std::uint8_t>(0u));
    co_await g.invoke(0x001363C0u, 0x00279BACu);
    g.write8((c.r[v0].w[0] + juego::carga_en_curso), static_cast<std::uint8_t>(uno));
    g.cycles(3);
    li(c, a0, 2272u);
    co_await g.invoke(0x00100590u, 0x00279BB8u);
    g.cycles(2);
    const std::uint64_t combate_nuevo = c.r[v0].d[0];
    if (combate_nuevo != 0ull) {
        g.cycles(2);
        c.r[a0].d[0] = combate_nuevo;
        co_await g.invoke(0x00283420u, 0x00279BC8u);
    }
    g.write32((static_cast<std::uint32_t>(partida_dir) + partida::combate), static_cast<std::uint32_t>(combate_nuevo));
    g.cycles(3);
    li(c, a0, g.read32((static_cast<std::uint32_t>(partida_dir) + partida::combate)));
    co_await g.invoke(0x00282AE0u, 0x00279BD4u);
    li(c, v0, g.read32((static_cast<std::uint32_t>(partida_dir) + partida::combate)));
    g.cycles(3);
    const std::uint64_t valor_1152 = word(g.read32((c.r[v0].w[0] + 1152u)));
    co_await g.invoke(0x001363C0u, 0x00279BE0u);
    li(c, a0, g.read32((c.r[v0].w[0])));
    g.cycles(3);
    c.r[a1].d[0] = valor_1152;
    co_await g.invoke(0x0025CAA0u, 0x00279BECu);
    c.r[a1].d[0] = g.read16((static_cast<std::uint32_t>(partida_dir) + partida::escenario));
    g.cycles(3);
    li(c, a0, g.read32((static_cast<std::uint32_t>(partida_dir) + partida::combate)));
    co_await g.invoke(0x00282760u, 0x00279BF8u);
    c.r[a1].d[0] = g.read16((static_cast<std::uint32_t>(partida_dir) + partida::escenario));
    g.cycles(3);
    li(c, a0, g.read32((static_cast<std::uint32_t>(partida_dir) + partida::combate)));
    co_await g.invoke(0x00282630u, 0x00279C04u);
    c.r[a1].d[0] = g.read16((static_cast<std::uint32_t>(partida_dir) + partida::escenario));
    li(c, v1, 1u);
    li(c, a0, g.read32((static_cast<std::uint32_t>(partida_dir) + partida::combate)));
    g.write16((c.r[a0].w[0] + 2242u), static_cast<std::uint16_t>(c.r[a1].w[0]));
    g.write8((static_cast<std::uint32_t>(partida_dir) + 433u), static_cast<std::uint8_t>(0u));
    g.write16((static_cast<std::uint32_t>(partida_dir)), static_cast<std::uint16_t>(c.r[v1].w[0]));
    g.write16((static_cast<std::uint32_t>(partida_dir) + partida::paso), static_cast<std::uint16_t>(0u));
    g.cycles(9);
    g.write8((static_cast<std::uint32_t>(partida_dir) + 435u), static_cast<std::uint8_t>(0u));
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// match_check_round_end_00279EF0: devuelve 1 o 0. Si la palabra de 16 bits del combate no es 1, devuelve 0. Con combate+sin_entrada
// distinto de cero: para cada uno de 2 equipos cuenta los luchadores (team_get_fighter_0028A510, 16 ranuras) y los que devuelven 0
// en el metodo +96; si en algun equipo las cuentas son iguales el resultado es 1. Con sin_entrada en cero llama a FUN_0027B780 y,
// si devuelve no cero, el resultado es 1 salvo que saltar_entrada y combate+2239 sean cero y el metodo +92 del primer luchador
// devuelva no cero. En ambos casos, si hud_clock_expired_001C6D00 da no cero, escribe 1 en partida+65 y el resultado es 1. Si el
// resultado es 1, escribe 1 en combate+control_bloqueado.
Task match_check_round_end_00279EF0(Guest &g) {
    Cpu &c = *g.c;
    std::uint64_t terminado = 0ull;
    li(c, v0, 1u);
    const std::uint32_t s5_partida = c.r[a0].w[0];
    li(c, a0, g.read32((c.r[a0].w[0] + partida::combate)));
    c.r[v1].d[0] = g.read16((c.r[a0].w[0]));
    g.cycles(16);
    if (c.r[v1].d[0] == c.r[v0].d[0]) {
        c.r[v0].d[0] = g.read8((c.r[a0].w[0] + combate::sin_entrada));
        g.cycles(3);
        if (c.r[v0].d[0] == 0ull) {
            g.cycles(2);
            co_await g.invoke(0x0027B780u, 0x0027A04Cu);
            g.cycles(2);
            if (c.r[v0].d[0] != 0ull) {
                li(c, v1, g.read32((s5_partida + partida::combate)));
                c.r[v0].d[0] = g.read8((c.r[v1].w[0] + combate::saltar_entrada));
                g.cycles(4);
                if (c.r[v0].d[0] == 0ull) {
                    c.r[v0].d[0] = g.read8((c.r[v1].w[0] + 2239u));
                    g.cycles(3);
                    if (c.r[v0].d[0] == 0ull) {
                        li(c, a0, c.r[v1].w[0] + 276u);
                        g.cycles(3);
                        c.r[a1].d[0] = 0ull;
                        co_await g.invoke(0x0028A510u, 0x0027A08Cu);
                        const std::uint32_t tabla = g.read32((c.r[v0].w[0] + luchador::tabla_virtual));
                        const std::uint32_t metodo = g.read32((tabla + 92u));
                        g.cycles(4);
                        c.r[a0].d[0] = c.r[v0].d[0];
                        co_await g.invoke(metodo, 0x0027A09Cu);
                        c.r[v0].d[0] = c.r[v0].d[0] & 255ull;
                        g.cycles(3);
                        if (c.r[v0].d[0] == 0ull) {
                            g.cycles(2);
                            terminado = 1ull;
                        }
                    } else {
                        g.cycles(2);
                        terminado = 1ull;
                    }
                } else {
                    g.cycles(2);
                    terminado = 1ull;
                }
            }
            co_await g.loop(0x00279FF0u);
        } else {
            std::uint64_t algun_equipo = 0ull;
            std::uint64_t equipo = 0ull;
            g.cycles(2);
            for (;;) {
                c.r[v1].d[0] = equipo & 65535ull;
                std::uint64_t presentes = 0ull;
                li(c, v0, c.r[v1].w[0] << 5);
                std::uint64_t en_cero = 0ull;
                li(c, v0, c.r[v0].w[0] + c.r[v1].w[0]);
                std::uint64_t ranura = 0ull;
                const std::uint64_t desp_equipo = word(c.r[v0].w[0] << 2);
                g.cycles(7);
                for (;;) {
                    li(c, v0, g.read32((s5_partida + partida::combate)));
                    c.r[a1].d[0] = ranura;
                    li(c, v0, c.r[v0].w[0] + static_cast<std::uint32_t>(desp_equipo));
                    g.cycles(5);
                    li(c, a0, c.r[v0].w[0] + 276u);
                    co_await g.invoke(0x0028A510u, 0x00279F74u);
                    g.cycles(2);
                    if (c.r[v0].d[0] != 0ull) {
                        const std::uint32_t tabla = g.read32((c.r[v0].w[0] + luchador::tabla_virtual));
                        li(c, v1, static_cast<std::uint32_t>(presentes) + 1u);
                        c.r[a0].d[0] = c.r[v0].d[0];
                        const std::uint32_t metodo = g.read32((tabla + 96u));
                        g.cycles(6);
                        presentes = c.r[v1].d[0] & 65535ull;
                        co_await g.invoke(metodo, 0x00279F94u);
                        c.r[v0].d[0] = c.r[v0].d[0] & 255ull;
                        g.cycles(3);
                        if (c.r[v0].d[0] == 0ull) {
                            li(c, v0, static_cast<std::uint32_t>(en_cero) + 1u);
                            en_cero = c.r[v0].d[0] & 65535ull;
                            g.cycles(2);
                        }
                    }
                    li(c, v0, static_cast<std::uint32_t>(ranura) + 1u);
                    ranura = c.r[v0].d[0] & 65535ull;
                    c.r[v0].d[0] = static_cast<std::int64_t>(ranura) < 16ll ? 1ull : 0ull;
                    g.cycles(5);
                    if (c.r[v0].d[0] == 0ull) {
                        break;
                    }
                    co_await g.loop(0x00279F60u);
                }
                c.r[v1].d[0] = presentes & 65535ull;
                c.r[v0].d[0] = en_cero & 65535ull;
                g.cycles(4);
                if (c.r[v1].d[0] == c.r[v0].d[0]) {
                    algun_equipo = 1ull;
                    g.cycles(1);
                }
                li(c, v0, static_cast<std::uint32_t>(equipo) + 1u);
                equipo = c.r[v0].d[0] & 65535ull;
                c.r[v0].d[0] = static_cast<std::int64_t>(equipo) < 2ll ? 1ull : 0ull;
                g.cycles(5);
                if (c.r[v0].d[0] == 0ull) {
                    break;
                }
                co_await g.loop(0x00279F44u);
            }
            g.cycles(2);
            if (algun_equipo != 0ull) {
                terminado = 1ull;
                g.cycles(1);
            }
        }
        li(c, v0, g.read32((s5_partida + partida::combate)));
        li(c, v0, g.read32((c.r[v0].w[0] + combate::hud)));
        g.cycles(4);
        bool tiempo_agotado = false;
        if (c.r[v0].d[0] != 0ull) {
            li(c, a0, g.read32((c.r[v0].w[0] + hud::reloj)));
            g.cycles(3);
            if (c.r[a0].d[0] != 0ull) {
                g.cycles(2);
                co_await g.invoke(0x001C6D00u, 0x0027A014u);
                g.cycles(2);
                if (c.r[v0].d[0] != 0ull) {
                    tiempo_agotado = true;
                    g.cycles(1);
                }
            }
        }
        g.cycles(2);
        if (tiempo_agotado) {
            li(c, v0, 1u);
            terminado = 1ull;
            g.write8((s5_partida + 65u), static_cast<std::uint8_t>(c.r[v0].w[0]));
            g.cycles(3);
        }
    }
    g.cycles(2);
    if (terminado != 0ull) {
        li(c, v0, g.read32((s5_partida + partida::combate)));
        li(c, v1, 1u);
        g.cycles(4);
        g.write8((c.r[v0].w[0] + combate::control_bloqueado), static_cast<std::uint8_t>(c.r[v1].w[0]));
        co_await g.loop(0x0027A03Cu);
    }
    g.cycles(2);
    c.r[v0].d[0] = terminado;
    g.cycles(11);
    co_return c.r[v0].d[0];
}

// FUN_0027A0F0: recibe a0 (partida). Obtiene dos luchadores con team_get_fighter_0028A510 (combate::equipos y
// combate+408). Llama a FUN_00292FD0 con el primero si no es nulo, y con el segundo si no es nulo y su id es
// menor que 29. Si combate::sin_entrada no es 0, copia estado_vida y el u16 +16524 de ambos a la partida y, segun
// las vidas y el resultado de FUN_002B4670, escribe 1, 2, 3 o 4 en tipo_fin. Si es 0, copia los datos del primero,
// escribe tipo_fin = 2, llama por tabla (+92) y en un caso escribe tipo_fin = 1.
Task FUN_0027A0F0(Guest &g) {
    Cpu &c = *g.c;
    c.r[a1].d[0] = 0ull;
    const std::uint64_t partida_dir = c.r[a0].d[0];
    li(c, v0, g.read32((c.r[a0].w[0] + partida::combate)));
    g.cycles(10);
    li(c, a0, c.r[v0].w[0] + combate::equipos);
    co_await g.invoke(0x0028A510u, 0x0027A118u);
    const std::uint64_t primero = c.r[v0].d[0];
    c.r[a1].d[0] = 0ull;
    li(c, v0, g.read32((static_cast<std::uint32_t>(partida_dir) + partida::combate)));
    g.cycles(5);
    li(c, a0, c.r[v0].w[0] + 408u);
    co_await g.invoke(0x0028A510u, 0x0027A12Cu);
    g.cycles(2);
    const std::uint64_t segundo = c.r[v0].d[0];
    if (primero != 0ull) {
        g.cycles(2);
        li(c, a0, static_cast<std::uint32_t>(primero) + luchador::bba_personaje);
        co_await g.invoke(0x00292FD0u, 0x0027A13Cu);
    }
    g.cycles(2);
    if (segundo != 0ull) {
        c.r[a0].d[0] = g.read16((static_cast<std::uint32_t>(segundo) + luchador::id_personaje));
        c.r[v1].d[0] = c.r[a0].sd[0] < 29ll ? 1ull : 0ull;
        g.cycles(4);
        if (c.r[v1].d[0] != 0ull) {
            g.cycles(2);
            c.r[v1].d[0] = 0ull;
            co_await g.loop(0x0027A16Cu);
        } else {
            const bool menor_38 = c.r[a0].sd[0] < 38ll;
            g.cycles(3);
            if (menor_38) {
                g.cycles(2);
                c.r[v1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
            } else {
                c.r[v1].d[0] = 0ull + static_cast<std::uint64_t>(2ll);
                g.cycles(1);
            }
        }
        c.r[v1].d[0] = c.r[v1].d[0] & 65535ull;
        g.cycles(3);
        if (c.r[v1].d[0] == 0ull) {
            g.cycles(2);
            li(c, a0, static_cast<std::uint32_t>(segundo) + luchador::bba_personaje);
            co_await g.invoke(0x00292FD0u, 0x0027A180u);
        }
    }
    li(c, v1, g.read32((static_cast<std::uint32_t>(partida_dir) + partida::combate)));
    c.r[v1].d[0] = g.read8((c.r[v1].w[0] + combate::sin_entrada));
    g.cycles(4);
    if (c.r[v1].d[0] != 0ull) {
        const std::uint32_t datos = static_cast<std::uint32_t>(partida_dir);
        const std::uint32_t uno = static_cast<std::uint32_t>(primero);
        const std::uint32_t dos = static_cast<std::uint32_t>(segundo);
        std::uint32_t vida = g.read32((uno + luchador::estado_vida));
        c.f[0] = 0u;
        g.write32((datos + 112u), vida);
        vida = g.read32((dos + luchador::estado_vida));
        g.write32((datos + 120u), vida);
        c.r[a0].d[0] = g.read16((uno + 16524u));
        g.write16((datos + 116u), static_cast<std::uint16_t>(c.r[a0].w[0]));
        c.r[a0].d[0] = g.read16((dos + 16524u));
        g.write16((datos + 124u), static_cast<std::uint16_t>(c.r[a0].w[0]));
        const std::uint32_t vida_uno = g.read32((uno + luchador::estado_vida));
        fpu_compare(c, fp::key(vida_uno) <= fp::key(c.f[0]));
        g.cycles(14);
        li(c, v1, 1u);
        if (c.fcr31 & kFpuCondition) {
            c.r[v1].d[0] = 0ull;
            g.cycles(1);
        }
        c.r[v1].d[0] = c.r[v1].d[0] & 255ull;
        g.cycles(3);
        if (c.r[v1].d[0] == 0ull) {
            const std::uint32_t vida_dos = g.read32((dos + luchador::estado_vida));
            c.f[0] = 0u;
            fpu_compare(c, fp::key(vida_dos) <= fp::key(c.f[0]));
            g.cycles(6);
            li(c, v1, 1u);
            if (c.fcr31 & kFpuCondition) {
                c.r[v1].d[0] = 0ull;
                g.cycles(1);
            }
            c.r[v1].d[0] = c.r[v1].d[0] & 255ull;
            g.cycles(3);
            if (c.r[v1].d[0] == 0ull) {
                li(c, v1, 3u);
                g.write32((datos + partida::tipo_fin), c.r[v1].w[0]);
                g.cycles(4);
                g.write8((datos + 65u), static_cast<std::uint8_t>(0u));
                co_await g.loop(0x0027A220u);
                g.cycles(7);
                co_return c.r[v0].d[0];
            }
            co_await g.loop(0x0027A1D8u);
        }
        fpu_compare(c, fp::key(vida_uno) <= fp::key(0u));
        g.cycles(5);
        bool sin_vida = (c.fcr31 & kFpuCondition) != 0;
        if (!sin_vida) {
            c.f[0] = g.read32((dos + luchador::estado_vida));
            fpu_compare(c, fp::key(c.f[0]) <= fp::key(0u));
            g.cycles(4);
            sin_vida = (c.fcr31 & kFpuCondition) != 0;
        }
        if (!sin_vida) {
            li(c, a0, uno + luchador::estado);
            g.cycles(3);
            li(c, a1, dos + luchador::estado);
            co_await g.invoke(0x002B4670u, 0x0027A208u);
            c.r[v1].d[0] = c.r[v0].d[0] << 48;
            c.r[v1].d[0] = static_cast<std::uint64_t>(c.r[v1].sd[0] >> 48);
            g.cycles(4);
            if (c.r[v1].d[0] == 0ull) {
                li(c, v1, 4u);
                g.write32((datos + partida::tipo_fin), c.r[v1].w[0]);
                g.cycles(9);
                co_return c.r[v0].d[0];
            }
            li(c, a0, uno + luchador::estado);
            g.cycles(3);
            li(c, a1, dos + luchador::estado);
            co_await g.invoke(0x002B4670u, 0x0027A274u);
            c.r[a0].d[0] = c.r[v0].d[0] << 48;
            li(c, v1, 1u);
            c.r[a0].d[0] = static_cast<std::uint64_t>(c.r[a0].sd[0] >> 48);
            g.cycles(5);
            if (c.r[a0].d[0] == c.r[v1].d[0]) {
                g.cycles(2);
            } else {
                li(c, v1, 2u);
                g.cycles(3);
            }
            g.write32((datos + partida::tipo_fin), c.r[v1].w[0]);
            co_await g.loop(0x0027A220u);
            g.cycles(7);
            co_return c.r[v0].d[0];
        }
        g.write8((datos + 65u), static_cast<std::uint8_t>(0u));
        c.f[0] = 0u;
        const std::uint32_t vida_final = g.read32((uno + luchador::estado_vida));
        fpu_compare(c, fp::key(vida_final) <= fp::key(c.f[0]));
        g.cycles(6);
        li(c, v1, (c.fcr31 & kFpuCondition) == 0 ? 1u : 2u);
        g.cycles(3);
        g.write32((datos + partida::tipo_fin), c.r[v1].w[0]);
        co_await g.loop(0x0027A220u);
        g.cycles(2);
    } else {
        c.f[0] = g.read32((static_cast<std::uint32_t>(primero) + luchador::estado_vida));
        li(c, v0, 2u);
        g.write32((static_cast<std::uint32_t>(partida_dir) + 112u), c.f[0]);
        c.r[v1].d[0] = g.read16((static_cast<std::uint32_t>(primero) + 16524u));
        g.write16((static_cast<std::uint32_t>(partida_dir) + 116u), static_cast<std::uint16_t>(c.r[v1].w[0]));
        g.write32((static_cast<std::uint32_t>(partida_dir) + partida::tipo_fin), c.r[v0].w[0]);
        std::uint32_t metodo = g.read32((static_cast<std::uint32_t>(primero) + luchador::tabla_virtual));
        metodo = g.read32((metodo + 92u));
        g.cycles(10);
        c.r[a0].d[0] = primero;
        co_await g.invoke(metodo, 0x0027A2F4u);
        g.cycles(2);
        if (c.r[v0].d[0] != 0ull) {
            c.r[v1].d[0] = g.read8((static_cast<std::uint32_t>(partida_dir) + 65u));
            g.cycles(3);
            if (c.r[v1].d[0] == 0ull) {
                li(c, v1, g.read32((static_cast<std::uint32_t>(partida_dir) + partida::combate)));
                c.r[v1].d[0] = g.read8((c.r[v1].w[0] + combate::saltar_entrada));
                g.cycles(4);
                if (c.r[v1].d[0] != 0ull) {
                    li(c, v1, 1u);
                    g.cycles(3);
                    g.write32((static_cast<std::uint32_t>(partida_dir) + partida::tipo_fin), c.r[v1].w[0]);
                    co_await g.loop(0x0027A220u);
                    g.cycles(7);
                    co_return c.r[v0].d[0];
                }
            }
        }
        g.cycles(1);
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// destruct_0027AAE0: a0 = objeto, a1 = modo. Si el objeto es cero devuelve 0. Si no, escribe direcciones de tabla en el objeto, llama a
// un metodo por tabla y a destroy_array_00102030 (objeto+16688). Segun comprobaciones de direccion o puntero distinto de cero llama a
// FUN_00329BB0, a otro metodo, a destroy_array_00102030 (objeto+7136), FUN_001B5EF0 y FUN_00338800; llama siempre a FUN_00338300 y a
// otros dos metodos por tabla. Si modo no es cero puede llamar a un metodo mas. Si modo (16 bits con signo) es positivo llama a
// operator_delete_00100400 con el objeto. Devuelve el objeto.
Task destruct_0027AAE0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t s1_luchador = c.r[a0].d[0];
    g.cycles(7);
    const bool nulo = s1_luchador == 0ull;
    const std::uint64_t modo = c.r[a1].d[0];
    if (nulo) {
        g.cycles(2);
        c.r[v0].d[0] = s1_luchador;
        g.cycles(5);
        co_return c.r[v0].d[0];
    }
    li(c, v0, 0x004D0000u - 19520u);
    g.write32((static_cast<std::uint32_t>(s1_luchador) + luchador::tabla_virtual), c.r[v0].w[0]);
    li(c, v1, 0x004D0000u - 19496u);
    g.write32((static_cast<std::uint32_t>(s1_luchador) + 76u), c.r[v1].w[0]);
    li(c, v0, 0x004D0000u - 19404u);
    g.write32((static_cast<std::uint32_t>(s1_luchador) + 468u), c.r[v0].w[0]);
    li(c, a3, g.read32((static_cast<std::uint32_t>(s1_luchador) + 448u)));
    li(c, t0, 0x004D0000u - 19108u);
    li(c, a2, 0x004D0000u - 19332u);
    li(c, a1, 0x004D0000u - 19300u);
    li(c, v1, 0x004D0000u - 19156u);
    li(c, v0, static_cast<std::uint32_t>(s1_luchador) + 17888u);
    g.write32((c.r[a3].w[0] + 16u), c.r[t0].w[0]);
    g.write32((static_cast<std::uint32_t>(s1_luchador) + 624u), c.r[a2].w[0]);
    g.write32((static_cast<std::uint32_t>(s1_luchador) + 952u), c.r[a1].w[0]);
    g.write32((static_cast<std::uint32_t>(s1_luchador) + 16216u), c.r[v1].w[0]);
    li(c, v1, g.read32((static_cast<std::uint32_t>(s1_luchador) + 448u)));
    li(c, v0, c.r[v0].w[0] - c.r[v1].w[0]);
    g.write32((c.r[v1].w[0] + 20u), c.r[v0].w[0]);
    const std::uint32_t tabla_0027AB74 = g.read32((c.r[a0].w[0] + 12u));
    const std::uint32_t metodo_0027AB74 = g.read32(tabla_0027AB74 + 36u);
    g.cycles(30);
    co_await g.invoke(metodo_0027AB74, 0x0027AB74u);
    li(c, a0, static_cast<std::uint32_t>(s1_luchador) + 16688u);
    li(c, a1, 0x001A0000u - 31040u);
    li(c, a2, 64u);
    g.cycles(6);
    li(c, a3, 2u);
    co_await g.invoke(0x00102030u, 0x0027AB8Cu);
    li(c, a0, static_cast<std::uint32_t>(s1_luchador) + 16640u);
    g.cycles(3);
    if (c.r[a0].d[0] != 0ull) {
        c.r[a1].d[0] = 0ull;
        li(c, v0, 0x004C0000u - 10288u);
        g.cycles(5);
        g.write32((static_cast<std::uint32_t>(s1_luchador) + 16672u), c.r[v0].w[0]);
        co_await g.invoke(0x00329BB0u, 0x0027ACA0u);
        g.cycles(2);
        li(c, v0, static_cast<std::uint32_t>(s1_luchador) + luchador::estado);
        co_await g.loop(0x0027AB9Cu);
    } else {
        li(c, v0, static_cast<std::uint32_t>(s1_luchador) + luchador::estado);
        g.cycles(1);
    }
    g.cycles(2);
    if (c.r[v0].d[0] != 0ull) {
        li(c, v0, static_cast<std::uint32_t>(s1_luchador) + 16532u);
        g.cycles(3);
        if (c.r[v0].d[0] != 0ull) {
            li(c, v0, 0x004C0000u + 14000u);
            g.write32((static_cast<std::uint32_t>(s1_luchador) + 16536u), c.r[v0].w[0]);
            g.cycles(3);
        }
    }
    li(c, a0, static_cast<std::uint32_t>(s1_luchador) + 192u);
    g.cycles(3);
    if (c.r[a0].d[0] != 0ull) {
        li(c, v0, 0x004D0000u - 20192u);
        g.write32((static_cast<std::uint32_t>(s1_luchador) + 468u), c.r[v0].w[0]);
        li(c, a2, g.read32((static_cast<std::uint32_t>(s1_luchador) + 448u)));
        li(c, a3, 0x004D0000u - 19944u);
        li(c, a1, 0x004D0000u - 20120u);
        li(c, v1, 0x004D0000u - 20088u);
        li(c, v0, static_cast<std::uint32_t>(s1_luchador) + 15168u);
        g.write32((c.r[a2].w[0] + 16u), c.r[a3].w[0]);
        g.write32((static_cast<std::uint32_t>(s1_luchador) + 624u), c.r[a1].w[0]);
        g.write32((static_cast<std::uint32_t>(s1_luchador) + 952u), c.r[v1].w[0]);
        li(c, v1, g.read32((static_cast<std::uint32_t>(s1_luchador) + 448u)));
        li(c, v0, c.r[v0].w[0] - c.r[v1].w[0]);
        g.write32((c.r[v1].w[0] + 20u), c.r[v0].w[0]);
        const std::uint32_t tabla_0027ACFC = g.read32((c.r[a0].w[0] + 276u));
        const std::uint32_t metodo_0027ACFC = g.read32(tabla_0027ACFC + 12u);
        g.cycles(21);
        co_await g.invoke(metodo_0027ACFC, 0x0027ACFCu);
        li(c, a0, static_cast<std::uint32_t>(s1_luchador) + 7136u);
        li(c, a1, 0x00280000u - 21056u);
        li(c, a2, 560u);
        g.cycles(6);
        li(c, a3, 14u);
        co_await g.invoke(0x00102030u, 0x0027AD14u);
        li(c, a0, static_cast<std::uint32_t>(s1_luchador) + 192u);
        g.cycles(3);
        c.r[a1].d[0] = 0ull;
        co_await g.invoke(0x001B5EF0u, 0x0027AD20u);
        g.cycles(2);
        co_await g.loop(0x0027ABC8u);
    }
    g.cycles(2);
    // El objeto no es cero en este punto (arriba se retorna si lo es).
    li(c, v1, 0x004D0000u - 18848u);
    li(c, v0, 0x004D0000u - 18824u);
    g.write32((static_cast<std::uint32_t>(s1_luchador) + luchador::tabla_virtual), c.r[v1].w[0]);
    g.write32((static_cast<std::uint32_t>(s1_luchador) + 76u), c.r[v0].w[0]);
    const std::uint32_t tabla_0027ABF8 = g.read32((static_cast<std::uint32_t>(s1_luchador) + luchador::tabla_virtual));
    const std::uint32_t metodo_0027ABF8 = g.read32(tabla_0027ABF8 + 36u);
    g.cycles(10);
    c.r[a0].d[0] = s1_luchador;
    co_await g.invoke(metodo_0027ABF8, 0x0027ABF8u);
    g.cycles(2);
    li(c, a0, static_cast<std::uint32_t>(s1_luchador) + 44u);
    co_await g.invoke(0x00338300u, 0x0027AC00u);
    li(c, a0, static_cast<std::uint32_t>(s1_luchador) + 44u);
    g.cycles(3);
    if (c.r[a0].d[0] != 0ull) {
        li(c, v0, 0x004D0000u - 20712u);
        g.cycles(4);
        g.write32((static_cast<std::uint32_t>(s1_luchador) + 76u), c.r[v0].w[0]);
        co_await g.invoke(0x00338300u, 0x0027AD38u);
        li(c, a0, static_cast<std::uint32_t>(s1_luchador) + 60u);
        g.cycles(3);
        if (c.r[a0].d[0] != 0ull) {
            li(c, v0, 0x004D0000u - 20728u);
            g.cycles(4);
            g.write32((static_cast<std::uint32_t>(s1_luchador) + 72u), c.r[v0].w[0]);
            co_await g.invoke(0x00338800u, 0x0027AD78u);
            g.cycles(2);
            li(c, a0, static_cast<std::uint32_t>(s1_luchador) + 44u);
            co_await g.loop(0x0027AD48u);
        } else {
            li(c, a0, static_cast<std::uint32_t>(s1_luchador) + 44u);
            g.cycles(1);
        }
        g.cycles(2);
        if (c.r[a0].d[0] != 0ull) {
            li(c, v0, 0x004D0000u - 20728u);
            g.cycles(4);
            g.write32((static_cast<std::uint32_t>(s1_luchador) + 56u), c.r[v0].w[0]);
            co_await g.invoke(0x00338800u, 0x0027AD60u);
            g.cycles(2);
        }
        co_await g.loop(0x0027AC0Cu);
    }
    g.cycles(2);
    li(c, v0, 0x004C0000u - 26048u);
    g.write32((static_cast<std::uint32_t>(s1_luchador) + luchador::tabla_virtual), c.r[v0].w[0]);
    const std::uint32_t tabla_0027AC30 = g.read32((static_cast<std::uint32_t>(s1_luchador) + luchador::tabla_virtual));
    const std::uint32_t metodo_0027AC30 = g.read32(tabla_0027AC30 + 20u);
    g.cycles(7);
    c.r[a0].d[0] = s1_luchador;
    co_await g.invoke(metodo_0027AC30, 0x0027AC30u);
    g.cycles(2);
    li(c, v0, 0x004C0000u - 26080u);
    g.cycles(4);
    g.write32((static_cast<std::uint32_t>(s1_luchador) + luchador::tabla_virtual), c.r[v0].w[0]);
    g.cycles(2);
    if (modo == 0ull) {
        co_await g.loop(0x0027AC6Cu);
    } else {
        g.cycles(2);
        li(c, a0, static_cast<std::uint32_t>(s1_luchador) + 17888u);
        co_await g.loop(0x0027AC48u);
        g.cycles(2);
        if (c.r[a0].d[0] != 0ull) {
            li(c, v0, 0x004C0000u - 26128u);
            g.write32((static_cast<std::uint32_t>(s1_luchador) + 17904u), c.r[v0].w[0]);
            const std::uint32_t tabla_0027AC6C = g.read32((c.r[a0].w[0] + 16u));
            const std::uint32_t metodo_0027AC6C = g.read32(tabla_0027AC6C + 12u);
            g.cycles(7);
            co_await g.invoke(metodo_0027AC6C, 0x0027AC6Cu);
        }
    }
    c.r[v0].d[0] = modo << 48;
    c.r[v0].d[0] = static_cast<std::uint64_t>(c.r[v0].sd[0] >> 48);
    g.cycles(4);
    if (c.r[v0].sd[0] > 0) {
        g.cycles(2);
        c.r[a0].d[0] = s1_luchador;
        co_await g.invoke(0x00100400u, 0x0027AC84u);
    }
    g.cycles(2);
    c.r[v0].d[0] = s1_luchador;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_0027AFE0: copia campos de la estructura a1 a la estructura a0 (desplazamientos 0 a 433), llamando a FUN_0027B290 para el
// bloque de +16 y a FUN_0027B1C0 para el de +324; el tramo de +140 se copia en un bucle de 18 pares de palabras. Devuelve a0.
Task FUN_0027AFE0(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t valorA;
    std::uint32_t valorB;
    std::uint32_t valorC;
    std::uint32_t valorD;
    std::uint32_t valorE;
    std::uint32_t valorF;
    std::uint64_t origen;
    std::uint64_t objeto;
    c.r[t0].d[0] = g.read16((c.r[a1].w[0]));
    c.r[a3].d[0] = g.read16((c.r[a1].w[0] + 2u));
    li(c, a2, g.read32((c.r[a1].w[0] + 4u)));
    objeto = c.r[a0].d[0];
    g.write16((c.r[a0].w[0]), static_cast<std::uint16_t>(c.r[t0].w[0]));
    origen = c.r[a1].d[0];
    g.write16((c.r[a0].w[0] + 2u), static_cast<std::uint16_t>(c.r[a3].w[0]));
    c.r[v1].d[0] = g.read16((c.r[a1].w[0] + 8u));
    c.r[v0].d[0] = g.read16((c.r[a1].w[0] + 10u));
    g.write32((c.r[a0].w[0] + 4u), c.r[a2].w[0]);
    g.write16((c.r[a0].w[0] + 8u), static_cast<std::uint16_t>(c.r[v1].w[0]));
    g.write16((c.r[a0].w[0] + 10u), static_cast<std::uint16_t>(c.r[v0].w[0]));
    li(c, a1, static_cast<std::uint32_t>(origen) + 16u);
    g.cycles(19);
    li(c, a0, static_cast<std::uint32_t>(objeto) + 16u);
    co_await g.invoke(0x0027B290u, 0x0027B02Cu);
    c.r[a2].sd[0] = static_cast<std::int16_t>(g.read16((static_cast<std::uint32_t>(origen) + 96u)));
    valorF = g.read32((static_cast<std::uint32_t>(origen) + 104u));
    c.r[a1].d[0] = g.read16((static_cast<std::uint32_t>(origen) + 98u));
    valorE = g.read32((static_cast<std::uint32_t>(origen) + 108u));
    c.r[a0].d[0] = g.read16((static_cast<std::uint32_t>(origen) + 100u));
    valorD = g.read32((static_cast<std::uint32_t>(origen) + 112u));
    c.r[v0].d[0] = g.read16((static_cast<std::uint32_t>(origen) + 102u));
    valorC = g.read32((static_cast<std::uint32_t>(origen) + 116u));
    valorB = g.read32((static_cast<std::uint32_t>(origen) + 120u));
    c.r[a3].d[0] = g.read8((static_cast<std::uint32_t>(origen) + 132u));
    valorA = g.read32((static_cast<std::uint32_t>(origen) + 124u));
    c.r[v1].d[0] = g.read16((static_cast<std::uint32_t>(origen) + 134u));
    g.write16((static_cast<std::uint32_t>(objeto) + 96u), static_cast<std::uint16_t>(c.r[a2].w[0]));
    c.f[0] = g.read32((static_cast<std::uint32_t>(origen) + 128u));
    g.write16((static_cast<std::uint32_t>(objeto) + 98u), static_cast<std::uint16_t>(c.r[a1].w[0]));
    std::uint32_t fuente = static_cast<std::uint32_t>(origen) + 140u;
    g.write16((static_cast<std::uint32_t>(objeto) + 100u), static_cast<std::uint16_t>(c.r[a0].w[0]));
    std::uint32_t destino = static_cast<std::uint32_t>(objeto) + 140u;
    g.write16((static_cast<std::uint32_t>(objeto) + 102u), static_cast<std::uint16_t>(c.r[v0].w[0]));
    std::int32_t quedan = 18;
    g.write32((static_cast<std::uint32_t>(objeto) + 104u), valorF);
    li(c, v0, g.read32((static_cast<std::uint32_t>(origen) + 136u)));
    g.write32((static_cast<std::uint32_t>(objeto) + 108u), valorE);
    g.write32((static_cast<std::uint32_t>(objeto) + 112u), valorD);
    g.write32((static_cast<std::uint32_t>(objeto) + 116u), valorC);
    g.write32((static_cast<std::uint32_t>(objeto) + 120u), valorB);
    g.write32((static_cast<std::uint32_t>(objeto) + 124u), valorA);
    g.write32((static_cast<std::uint32_t>(objeto) + 128u), c.f[0]);
    g.write8((static_cast<std::uint32_t>(objeto) + 132u), static_cast<std::uint8_t>(c.r[a3].w[0]));
    g.write16((static_cast<std::uint32_t>(objeto) + 134u), static_cast<std::uint16_t>(c.r[v1].w[0]));
    g.write32((static_cast<std::uint32_t>(objeto) + 136u), c.r[v0].w[0]);
    g.cycles(31);
    for (;;) {
        li(c, v1, g.read32(fuente));
        quedan -= 1;
        li(c, v0, g.read32((fuente + 4u)));
        g.write32(destino, c.r[v1].w[0]);
        g.write32((destino + 4u), c.r[v0].w[0]);
        fuente += 8u;
        g.cycles(8);
        const bool sigue = quedan > 0;
        destino += 8u;
        if (!sigue) break;
        co_await g.loop(0x0027B0A8u);
    }
    valorE = g.read32((static_cast<std::uint32_t>(origen) + 284u));
    c.r[a3].d[0] = g.read8((static_cast<std::uint32_t>(origen) + 312u));
    valorD = g.read32((static_cast<std::uint32_t>(origen) + 288u));
    c.r[a2].d[0] = g.read16((static_cast<std::uint32_t>(origen) + 314u));
    valorC = g.read32((static_cast<std::uint32_t>(origen) + 292u));
    c.r[v1].d[0] = g.read16((static_cast<std::uint32_t>(origen) + 316u));
    valorB = g.read32((static_cast<std::uint32_t>(origen) + 296u));
    c.r[v0].d[0] = g.read16((static_cast<std::uint32_t>(origen) + 318u));
    valorA = g.read32((static_cast<std::uint32_t>(origen) + 300u));
    li(c, a0, static_cast<std::uint32_t>(objeto) + 324u);
    c.f[0] = g.read32((static_cast<std::uint32_t>(origen) + 304u));
    li(c, a1, static_cast<std::uint32_t>(origen) + 324u);
    g.write32((static_cast<std::uint32_t>(objeto) + 284u), valorE);
    g.write32((static_cast<std::uint32_t>(objeto) + 288u), valorD);
    g.write32((static_cast<std::uint32_t>(objeto) + 292u), valorC);
    g.write32((static_cast<std::uint32_t>(objeto) + 296u), valorB);
    g.write32((static_cast<std::uint32_t>(objeto) + 300u), valorA);
    valorA = g.read32((static_cast<std::uint32_t>(origen) + 308u));
    g.write32((static_cast<std::uint32_t>(objeto) + 304u), c.f[0]);
    c.f[0] = g.read32((static_cast<std::uint32_t>(origen) + 320u));
    g.write32((static_cast<std::uint32_t>(objeto) + 308u), valorA);
    g.write8((static_cast<std::uint32_t>(objeto) + 312u), static_cast<std::uint8_t>(c.r[a3].w[0]));
    g.write16((static_cast<std::uint32_t>(objeto) + 314u), static_cast<std::uint16_t>(c.r[a2].w[0]));
    g.write16((static_cast<std::uint32_t>(objeto) + 316u), static_cast<std::uint16_t>(c.r[v1].w[0]));
    g.write16((static_cast<std::uint32_t>(objeto) + 318u), static_cast<std::uint16_t>(c.r[v0].w[0]));
    g.cycles(27);
    g.write32((static_cast<std::uint32_t>(objeto) + 320u), c.f[0]);
    co_await g.invoke(0x0027B1C0u, 0x0027B134u);
    const std::uint16_t mitad400 = g.read16((static_cast<std::uint32_t>(origen) + 400u));
    valorD = g.read32((static_cast<std::uint32_t>(origen) + 408u));
    const std::uint16_t mitad402 = g.read16((static_cast<std::uint32_t>(origen) + 402u));
    valorC = g.read32((static_cast<std::uint32_t>(origen) + 412u));
    const std::uint16_t mitad404 = g.read16((static_cast<std::uint32_t>(origen) + 404u));
    valorB = g.read32((static_cast<std::uint32_t>(origen) + 416u));
    valorA = g.read32((static_cast<std::uint32_t>(origen) + 420u));
    const std::uint8_t byte428 = g.read8((static_cast<std::uint32_t>(origen) + 428u));
    c.f[0] = g.read32((static_cast<std::uint32_t>(origen) + 424u));
    const std::uint8_t byte429 = g.read8((static_cast<std::uint32_t>(origen) + 429u));
    const std::uint8_t byte430 = g.read8((static_cast<std::uint32_t>(origen) + 430u));
    c.r[v0].d[0] = objeto;
    g.write16((static_cast<std::uint32_t>(objeto) + 400u), mitad400);
    g.write16((static_cast<std::uint32_t>(objeto) + 402u), mitad402);
    g.write16((static_cast<std::uint32_t>(objeto) + 404u), mitad404);
    g.write32((static_cast<std::uint32_t>(objeto) + 408u), valorD);
    const std::uint8_t byte431 = g.read8((static_cast<std::uint32_t>(origen) + 431u));
    g.write32((static_cast<std::uint32_t>(objeto) + 412u), valorC);
    const std::uint8_t byte432 = g.read8((static_cast<std::uint32_t>(origen) + 432u));
    g.write32((static_cast<std::uint32_t>(objeto) + 416u), valorB);
    c.r[v1].d[0] = g.read8((static_cast<std::uint32_t>(origen) + 433u));
    g.write32((static_cast<std::uint32_t>(objeto) + 420u), valorA);
    g.write32((static_cast<std::uint32_t>(objeto) + 424u), c.f[0]);
    g.write8((static_cast<std::uint32_t>(objeto) + 428u), byte428);
    g.write8((static_cast<std::uint32_t>(objeto) + 429u), byte429);
    g.write8((static_cast<std::uint32_t>(objeto) + 430u), byte430);
    g.write8((static_cast<std::uint32_t>(objeto) + 431u), byte431);
    g.write8((static_cast<std::uint32_t>(objeto) + 432u), byte432);
    g.write8((static_cast<std::uint32_t>(objeto) + 433u), static_cast<std::uint8_t>(c.r[v1].w[0]));
    g.cycles(34);
    co_return c.r[v0].d[0];
}

// battle_phase_run_end_talk_0027BCB0: llama a FUN_00281200 y FUN_0028A510 (a0 = objeto + 276) y actua segun los 16 bits de objeto + 60.
// Con 3: escribe 1 en objeto + 2018 y en objeto (16 bits) y 0 en objeto + 60. Con 2: llama a FUN_00188AC0 y FUN_00188A10; si este
// devuelve distinto de 0 llama al metodo +364 de la tabla en +768 de (objeto + 2256) y, si devuelve distinto de 0, suma 1 a
// objeto + 60. Con 1: llama a FUN_001C7690; si el byte devuelto es 0 y FUN_001CF210 (o el valor negativo de objeto + 2204) da un byte
// distinto de 0, llama al metodo +376, escribe -1 en objeto + 2204, llama a FUN_00188F20 y suma 1 a objeto + 60. Con 0: procesa los
// punteros en +76 y +80 de la estructura de objeto + 1156, hace llamadas y escrituras, y suma 1 a objeto + 60. Con otro valor solo
// retorna.
Task battle_phase_run_end_talk_0027BCB0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t objeto = c.r[a0].w[0];
    g.cycles(7);
    co_await g.invoke(0x00281200u, 0x0027BCCCu);
    li(c, a0, objeto + 276u);
    g.cycles(3);
    c.r[a1].d[0] = 0ull;
    co_await g.invoke(0x0028A510u, 0x0027BCD8u);
    const std::uint32_t estado = g.read16(objeto + 60u);
    li(c, v1, 3u);
    g.cycles(4);
    const std::uint64_t luchador = c.r[v0].d[0];
    const std::uint32_t luchador32 = static_cast<std::uint32_t>(luchador);

    // Lee los 16 bits de elemento + 66: es cierto si el bit 1 esta puesto y el bit 2 no.
    const auto marcado_0027BCB0 = [&g](std::uint32_t elemento) -> bool {
        const std::uint32_t bits = g.read16(elemento + 66u);
        g.cycles(5);
        if ((bits & 2u) == 0u) {
            return false;
        }
        g.cycles(5);
        if ((bits & 4u) != 0u) {
            return false;
        }
        g.cycles(1);
        return true;
    };

    if (estado == 3u) {
        li(c, v1, 1u);
        g.write8(objeto + 2018u, static_cast<std::uint8_t>(c.r[v1].w[0]));
        g.write16(objeto, static_cast<std::uint16_t>(c.r[v1].w[0]));
        g.write16(objeto + 60u, static_cast<std::uint16_t>(0u));
        g.cycles(4);
    } else {
        li(c, v1, 2u);
        g.cycles(3);
        if (estado == 2u) {
            li(c, v1, g.read32(objeto + 128u));
            li(c, v0, 0x00510000u);
            li(c, a0, g.read32(c.r[v1].w[0]));
            g.cycles(5);
            c.f[12] = g.read32(c.r[v0].w[0] + 5904u);
            co_await g.invoke(0x00188AC0u, 0x0027BFFCu);
            li(c, v0, g.read32(objeto + 128u));
            g.cycles(1);
            g.cycles(2);
            li(c, a0, g.read32(c.r[v0].w[0]));
            co_await g.invoke(0x00188A10u, 0x0027C008u);
            g.cycles(2);
            if (c.r[v0].d[0] != 0ull) {
                li(c, a0, g.read32(objeto + 2256u));
                const std::uint32_t tabla = g.read32(c.r[a0].w[0] + 768u);
                const std::uint32_t metodo = g.read32(tabla + 364u);
                g.cycles(5);
                co_await g.invoke(metodo, 0x0027C024u);
                g.cycles(2);
                if (c.r[v0].d[0] != 0ull) {
                    li(c, v1, g.read16(objeto + 60u) + 1u);
                    g.cycles(4);
                    g.write16(objeto + 60u, static_cast<std::uint16_t>(c.r[v1].w[0]));
                }
            }
        } else {
            li(c, a1, 1u);
            g.cycles(3);
            if (estado == 1u) {
                li(c, v0, g.read32(objeto + 1156u));
                g.cycles(3);
                li(c, a0, g.read32(c.r[v0].w[0] + 96u));
                co_await g.invoke(0x001C7690u, 0x0027BF3Cu);
                c.r[v1].d[0] = c.r[v0].d[0] & 255ull;
                g.cycles(3);
                if (c.r[v1].d[0] == 0ull) {
                    g.cycles(2);
                    co_await g.invoke(0x001363C0u, 0x0027BF50u);
                    g.cycles(2);
                    co_await g.invoke(0x001363C0u, 0x0027BF58u);
                    li(c, a0, g.read32(objeto + 2204u));
                    g.cycles(3);
                    li(c, v1, g.read32(c.r[v0].w[0] + juego::reproductor_flujos));
                    if (c.r[a0].sd[0] >= 0) {
                        const std::uint32_t indice = c.r[a0].w[0];
                        li(c, v0, g.read32(c.r[v1].w[0] + 4u));
                        li(c, v1, ((indice << 2) + indice) << 3);
                        g.cycles(6);
                        li(c, a0, c.r[v0].w[0] + c.r[v1].w[0]);
                        co_await g.invoke(0x001CF210u, 0x0027BF7Cu);
                        g.cycles(2);
                        c.r[v1].d[0] = c.r[v0].d[0];
                    } else {
                        li(c, v1, 1u);
                        g.cycles(1);
                    }
                    c.r[v1].d[0] = c.r[v1].d[0] & 255ull;
                    g.cycles(3);
                    if (c.r[v1].d[0] != 0ull) {
                        li(c, a0, g.read32(objeto + 2256u));
                        const std::uint32_t tabla = g.read32(c.r[a0].w[0] + 768u);
                        const std::uint32_t metodo = g.read32(tabla + 376u);
                        g.cycles(5);
                        co_await g.invoke(metodo, 0x0027BFA8u);
                        li(c, v0, 0u - 1u);
                        g.cycles(3);
                        g.write32(objeto + 2204u, c.r[v0].w[0]);
                        co_await g.invoke(0x001363C0u, 0x0027BFB4u);
                        li(c, a1, g.read32(c.r[v0].w[0] + 8u));
                        g.cycles(3);
                        if (c.r[a1].d[0] != 0ull) {
                            li(c, a1, c.r[a1].w[0] + 672u);
                            g.cycles(1);
                        }
                        li(c, v1, g.read32(objeto + 128u));
                        li(c, v0, 0x00460000u);
                        li(c, a0, g.read32(c.r[v1].w[0]));
                        g.cycles(5);
                        c.f[12] = g.read32(c.r[v0].w[0] + 21712u);
                        co_await g.invoke(0x00188F20u, 0x0027BFD8u);
                        li(c, v1, g.read16(objeto + 60u) + 1u);
                        g.cycles(4);
                        g.write16(objeto + 60u, static_cast<std::uint16_t>(c.r[v1].w[0]));
                    }
                }
            } else {
                g.cycles(2);
                if (estado != 0u) {
                    g.cycles(2);
                    g.cycles(5);
                    co_return c.r[v0].d[0];
                }
                const std::uint32_t datos76 = g.read32(objeto + 1156u);
                const std::uint32_t elemento76 = g.read32(datos76 + 76u);
                g.cycles(4);
                if (elemento76 != 0u) {
                    li(c, a0, g.read32(elemento76 + 88u));
                    g.cycles(3);
                    if (c.r[a0].d[0] != 0ull) {
                        g.cycles(2);
                        co_await g.invoke(0x001C9A50u, 0x0027BD34u);
                    }
                    g.write32(c.r[sp].w[0] + 76u, 0u);
                    const bool marcado = marcado_0027BCB0(elemento76);
                    g.cycles(2);
                    if (marcado) {
                        li(c, a0, g.read32(elemento76 + 96u));
                        g.cycles(3);
                        if (c.r[a0].d[0] != 0ull) {
                            g.cycles(2);
                            li(c, a1, c.r[sp].w[0] + 76u);
                            co_await g.invoke(0x001C96B0u, 0x0027BD7Cu);
                        }
                    }
                }
                const std::uint32_t datos80 = g.read32(objeto + 1156u);
                const std::uint32_t elemento80 = g.read32(datos80 + 80u);
                g.cycles(4);
                if (elemento80 != 0u) {
                    li(c, a0, g.read32(elemento80 + 88u));
                    g.cycles(3);
                    if (c.r[a0].d[0] != 0ull) {
                        g.cycles(2);
                        li(c, a1, 1u);
                        co_await g.invoke(0x001C9A50u, 0x0027BDA0u);
                    }
                    g.write32(c.r[sp].w[0] + 72u, 0u);
                    const bool marcado = marcado_0027BCB0(elemento80);
                    g.cycles(2);
                    if (marcado) {
                        li(c, a0, g.read32(elemento80 + 96u));
                        g.cycles(3);
                        if (c.r[a0].d[0] != 0ull) {
                            g.cycles(2);
                            li(c, a1, c.r[sp].w[0] + 72u);
                            co_await g.invoke(0x001C96B0u, 0x0027BDE8u);
                        }
                    }
                }
                g.cycles(2);
                li(c, a0, g.read32(objeto + 1156u));
                co_await g.invoke(0x00292140u, 0x0027BDF0u);
                const std::uint32_t datos = g.read32(objeto + 1156u);
                const std::uint32_t uno = 0x3F800000u;  // 1.0f
                li(c, a0, g.read32(datos + 84u));
                const std::uint32_t bits = g.read16(c.r[a0].w[0] + 66u) & 65533u;
                g.write16(c.r[a0].w[0] + 66u, static_cast<std::uint16_t>(bits));
                g.write32(objeto + 104u, 0u);
                g.write32(objeto + 100u, 0u);
                g.write8(objeto + 96u, static_cast<std::uint8_t>(0u));
                g.write32(objeto + 84u, uno);
                li(c, v0, g.read32(objeto + 1156u));
                li(c, a0, g.read32(c.r[v0].w[0] + 96u));
                g.cycles(14);
                li(c, a1, c.r[gp].w[0] - 30860u);
                co_await g.invoke(0x001C7420u, 0x0027BE28u);
                const std::uint32_t tabla_luchador = g.read32(luchador32 + luchador::tabla_virtual);
                const std::uint32_t metodo_luchador = g.read32(tabla_luchador + 92u);
                g.cycles(4);
                c.r[a0].d[0] = luchador;
                co_await g.invoke(metodo_luchador, 0x0027BE38u);
                g.cycles(2);
                if (c.r[v0].d[0] != 0ull) {
                    g.cycles(2);
                    c.r[a0].d[0] = luchador;
                    co_await g.invoke(0x0029E310u, 0x0027BE48u);
                }
                const std::uint32_t indice_flujo = g.read16(luchador32 + luchador::id_personaje);
                g.cycles(3);
                const std::uint32_t valor_gp = g.read16(c.r[gp].w[0] - 28964u);
                co_await g.invoke(0x001363C0u, 0x0027BE54u);
                g.cycles(2);
                co_await g.invoke(0x001363C0u, 0x0027BE5Cu);
                const std::uint32_t flujos = g.read32(c.r[v0].w[0] + juego::reproductor_flujos);
                li(c, v1, indice_flujo << 2);
                c.r[a2].d[0] = valor_gp;
                li(c, v0, 0x00480000u - 28144u + c.r[v1].w[0]);
                li(c, a0, g.read32(c.r[v0].w[0]));
                g.cycles(11);
                li(c, a1, 0x00470000u - 3264u);
                co_await g.invoke(0x00154200u, 0x0027BE88u);
                li(c, a0, flujos);
                g.cycles(3);
                c.r[a1].d[0] = c.r[v0].d[0];
                co_await g.invoke(0x001CEAA0u, 0x0027BE94u);
                g.write32(objeto + 2204u, c.r[v0].w[0]);
                g.cycles(3);
                const std::uint32_t indice = g.read32(objeto + 2204u);
                co_await g.invoke(0x001363C0u, 0x0027BEA0u);
                g.cycles(2);
                co_await g.invoke(0x001363C0u, 0x0027BEA8u);
                g.cycles(2);
                const std::uint32_t flujos2 = g.read32(c.r[v0].w[0] + juego::reproductor_flujos);
                if (static_cast<std::int32_t>(indice) >= 0) {
                    li(c, v0, 0x3F800000u);  // 1.0f
                    li(c, a0, flujos2);
                    c.f[12] = c.r[v0].w[0];
                    g.cycles(5);
                    li(c, a1, indice);
                    co_await g.invoke(0x001CE930u, 0x0027BEC4u);
                    li(c, v0, g.read32(flujos2 + 4u));
                    li(c, v1, ((indice << 2) + indice) << 3);
                    c.r[a1].d[0] = 0ull;
                    c.f[12] = 0u;
                    g.cycles(8);
                    li(c, a0, c.r[v0].w[0] + c.r[v1].w[0]);
                    co_await g.invoke(0x001CF5B0u, 0x0027BEE4u);
                }
                li(c, a0, g.read32(objeto + 2256u));
                li(c, a1, 1u);
                g.cycles(4);
                c.r[a2].d[0] = c.r[a1].d[0];
                co_await g.invoke(0x00142380u, 0x0027BEF4u);
                g.cycles(2);
                co_await g.invoke(0x001363C0u, 0x0027BEFCu);
                li(c, a1, g.read32(c.r[v0].w[0] + 8u));
                g.cycles(3);
                if (c.r[a1].d[0] != 0ull) {
                    li(c, a1, c.r[a1].w[0] + 672u);
                    g.cycles(1);
                }
                li(c, a0, g.read32(objeto + 2256u));
                const std::uint32_t tabla = g.read32(c.r[a0].w[0] + 768u);
                const std::uint32_t metodo = g.read32(tabla + 372u);
                g.cycles(5);
                co_await g.invoke(metodo, 0x0027BF20u);
                li(c, v1, g.read16(objeto + 60u) + 1u);
                g.cycles(4);
                g.write16(objeto + 60u, static_cast<std::uint16_t>(c.r[v1].w[0]));
            }
        }
    }
    g.cycles(1);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_0027DFB0: recibe a0 (combate). Escribe 0 en +104, +100 y +96 y un valor en +84, y suma dt al acumulador
// +2208. Si el acumulador no es <= limite, pone +104, +100, +96 en 0 y +84 en 1.0, y devuelve 1. Si no, suma dt al
// acumulador +2212 y, si no es <= periodo, le resta el periodo y llama hasta dos veces a sound_bank_play_001CC8C0
// (segun los punteros +2220 y +2224). Despues, segun +2208 contra dos umbrales, llama a FUN_0015F010 y a metodos
// por tabla sobre el objeto +132, y devuelve 0.
Task FUN_0027DFB0(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t metodo;
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x3F800000u);
    const std::uint32_t uno = c.r[v0].w[0];
    const std::uint32_t cero = 0u;
    const std::uint64_t combate_dir = c.r[a0].d[0];
    g.write32((c.r[a0].w[0] + 104u), 0u);
    g.write32((c.r[a0].w[0] + 100u), 0u);
    g.write8((c.r[a0].w[0] + 96u), static_cast<std::uint8_t>(0u));
    g.write32((c.r[a0].w[0] + 84u), c.r[v0].w[0]);
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x00470000u);
    g.write32((c.r[a0].w[0] + 104u), 0u);
    const std::uint32_t factor = g.read32((c.r[v0].w[0] + 336u));
    g.write32((c.r[a0].w[0] + 100u), 0u);
    g.write8((c.r[a0].w[0] + 96u), static_cast<std::uint8_t>(0u));
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x00470000u);
    const std::uint32_t base = g.read32((c.r[v0].w[0] + 336u));
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x00470000u);
    c.f[0] = g.read32((c.r[v0].w[0] + 344u));
    g.write32((c.r[a0].w[0] + 84u), base);
    const std::uint32_t limite = fp::ee::mul(c.fcr31, c.f[0], base);
    const std::uint32_t dt = g.read32((c.r[a0].w[0] + combate::dt));
    c.f[0] = g.read32((c.r[a0].w[0] + 2208u));
    c.f[0] = fp::ee::add(c.fcr31, c.f[0], dt);
    fpu_compare(c, fp::key(c.f[0]) <= fp::key(limite));
    g.cycles(32);
    const bool fin = !(c.fcr31 & kFpuCondition);
    g.write32((c.r[a0].w[0] + 2208u), c.f[0]);
    const std::uint32_t datos = static_cast<std::uint32_t>(combate_dir);
    if (fin) {
        g.write32((datos + 104u), cero);
        g.write32((datos + 100u), cero);
        g.write8((datos + 96u), static_cast<std::uint8_t>(0u));
        g.cycles(6);
        g.write32((datos + 84u), uno);
        co_await g.loop(0x0027E140u);
        c.r[v0].d[0] = 1ull;
        g.cycles(9);
        co_return c.r[v0].d[0];
    }
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x00470000u);
    c.f[0] = g.read32((c.r[v0].w[0] + 376u));
    const std::uint32_t paso = g.read32((datos + combate::dt));
    std::uint32_t reloj = g.read32((datos + 2212u));
    c.f[0] = fp::ee::mul(c.fcr31, c.f[0], factor);
    reloj = fp::ee::add(c.fcr31, reloj, paso);
    fpu_compare(c, fp::key(reloj) <= fp::key(c.f[0]));
    g.cycles(9);
    const bool cumplido = !(c.fcr31 & kFpuCondition);
    g.write32((datos + 2212u), reloj);
    if (cumplido) {
        c.f[0] = fp::ee::sub(c.fcr31, reloj, c.f[0]);
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x3F000000u);
        g.write32((datos + 2212u), c.f[0]);
        std::uint32_t razon = g.read32((datos + 2208u));
        c.f[0] = c.r[v0].w[0];
        li(c, v0, g.read32((datos + 2216u)));
        c.facc = fp::ee::add(c.fcr31, cero, c.f[0]);
        razon = fp::ee::div(c.fcr31, razon, limite);
        razon = fp::ee::sub(c.fcr31, uno, razon);
        g.cycles(12);
        const std::uint32_t volumen = fp::ee::madd(c.fcr31, c.facc, c.f[0], razon);
        if (c.r[v0].d[0] != 0ull) {
            li(c, a1, g.read32((datos + 2220u)));
            g.cycles(3);
            if (c.r[a1].d[0] != 0ull) {
                li(c, a0, g.read32((c.r[v0].w[0] + 16612u)));
                g.cycles(3);
                if (c.r[a0].d[0] != 0ull) {
                    c.r[v0].sd[0] = static_cast<std::int32_t>(0x42FE0000u);
                    c.f[0] = c.r[v0].w[0];
                    c.f[0] = fp::ee::mul(c.fcr31, c.f[0], volumen);
                    c.f[0] = fp::cvt_w_s(c.f[0]);
                    li(c, a2, c.f[0]);
                    g.cycles(8);
                    li(c, a3, 64u);
                    co_await g.invoke(0x001CC8C0u, 0x0027E1CCu);
                }
            }
        }
        li(c, a1, g.read32((datos + 2224u)));
        g.cycles(3);
        if (c.r[a1].d[0] != 0ull) {
            c.r[v0].sd[0] = static_cast<std::int32_t>(0x42FE0000u);
            li(c, a0, g.read32((datos + combate::banco_sonidos)));
            c.f[0] = c.r[v0].w[0];
            c.f[0] = fp::ee::mul(c.fcr31, c.f[0], volumen);
            c.f[0] = fp::cvt_w_s(c.f[0]);
            li(c, a2, c.f[0]);
            g.cycles(9);
            li(c, a3, 64u);
            co_await g.invoke(0x001CC8C0u, 0x0027E1FCu);
            g.cycles(2);
        }
        co_await g.loop(0x0027E054u);
    }
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x00470000u);
    c.r[v1].sd[0] = static_cast<std::int32_t>(0x00470000u);
    const std::uint32_t total = g.read32((c.r[v0].w[0] + 336u));
    const std::uint32_t parte = g.read32((c.r[v1].w[0] + 352u));
    const std::uint32_t tiempo = g.read32((datos + 2208u));
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x00470000u);
    c.f[0] = g.read32((c.r[v0].w[0] + 360u));
    const std::uint32_t inicio = fp::ee::mul(c.fcr31, parte, total);
    fpu_compare(c, fp::key(tiempo) < fp::key(inicio));
    g.cycles(11);
    const bool antes = (c.fcr31 & kFpuCondition) != 0;
    c.f[0] = fp::ee::mul(c.fcr31, c.f[0], total);
    if (!antes) {
        fpu_compare(c, fp::key(tiempo) < fp::key(c.f[0]));
        g.cycles(3);
        if (c.fcr31 & kFpuCondition) {
            std::uint32_t avance = fp::ee::sub(c.fcr31, tiempo, inicio);
            const std::uint32_t modelo = g.read32((datos + 132u));
            c.r[v0].sd[0] = static_cast<std::int32_t>(0x00470000u);
            c.f[0] = fp::ee::sub(c.fcr31, c.f[0], inicio);
            li(c, v1, g.read32((modelo + 8u)));
            avance = fp::ee::div(c.fcr31, avance, c.f[0]);
            li(c, a0, c.r[v1].w[0] + 192u);
            c.f[0] = g.read32((c.r[v0].w[0] + 368u));
            g.cycles(10);
            c.f[12] = fp::ee::mul(c.fcr31, c.f[0], avance);
            co_await g.invoke(0x0015F010u, 0x0027E0B4u);
            li(c, a0, g.read32((modelo + 8u)));
            metodo = g.read32((c.r[a0].w[0] + 8u));
            metodo = g.read32((metodo + 36u));
            g.cycles(5);
            co_await g.invoke(metodo, 0x0027E0C8u);
            li(c, v0, g.read32((datos + 132u)));
            li(c, v0, g.read32((c.r[v0].w[0])));
            li(c, a0, g.read32((c.r[v0].w[0] + 256u)));
            metodo = g.read32((c.r[a0].w[0] + 16u));
            metodo = g.read32((metodo + 28u));
            g.cycles(7);
            c.r[a1].d[0] = 0ull;
            co_await g.invoke(metodo, 0x0027E0E4u);
            g.cycles(2);
            c.r[v0].d[0] = 0ull;
            g.cycles(8);
            co_return c.r[v0].d[0];
        }
    }
    fpu_compare(c, fp::key(tiempo) < fp::key(c.f[0]));
    g.cycles(3);
    if ((c.fcr31 & kFpuCondition) == 0) {
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x00470000u);
        const std::uint32_t modelo = g.read32((datos + 132u));
        c.f[12] = g.read32((c.r[v0].w[0] + 368u));
        li(c, v0, g.read32((modelo + 8u)));
        g.cycles(6);
        li(c, a0, c.r[v0].w[0] + 192u);
        co_await g.invoke(0x0015F010u, 0x0027E110u);
        li(c, a0, g.read32((modelo + 8u)));
        metodo = g.read32((c.r[a0].w[0] + 8u));
        metodo = g.read32((metodo + 36u));
        g.cycles(5);
        co_await g.invoke(metodo, 0x0027E124u);
        li(c, v0, g.read32((datos + 132u)));
        li(c, v0, g.read32((c.r[v0].w[0])));
        li(c, a0, g.read32((c.r[v0].w[0] + 256u)));
        metodo = g.read32((c.r[a0].w[0] + 16u));
        metodo = g.read32((metodo + 28u));
        g.cycles(7);
        c.r[a1].d[0] = 0ull;
        co_await g.invoke(metodo, 0x0027E140u);
    }
    c.r[v0].d[0] = 0ull;
    g.cycles(9);
    co_return c.r[v0].d[0];
}

// FUN_0027FA90: a0 = objeto. Pone a cero 32 palabras, objeto+140..+267. Para i de 0 a 31 llama a
// team_get_fighter_raw_0028A550 (a0 = objeto+276 + (i>>4)*132, a1 = i&15); si hay resultado llama a FUN_002B0C30 y,
// si este y FUN_002A1730 devuelven distinto de cero, llama a FUN_002B0BE0, obtiene un valor por metodo de
// objeto+1976, lo guarda en objeto+140 + 4*(resultado de 002B0BE0 en 16 bits) y llama a un metodo de ese valor. Luego
// recorre 2 x 16 con team_get_fighter_0028A510 y FUN_002A14C0. Si el byte combate::sin_entrada no es cero pone a cero
// objeto+268 y +272 y retorna. Si no, guarda en +268 y +272 el resultado del metodo de objeto+1976 (a1 = 38 y 44) y
// llama a un metodo de cada uno si no es cero.
Task FUN_0027FA90(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t s2_combate = c.r[a0].d[0];
    c.r[a0].d[0] = 0ull;
    g.cycles(8);
    for (;;) {
        const std::uint32_t indice = c.r[a0].w[0] & 65535u;
        li(c, v1, static_cast<std::uint32_t>(s2_combate) + (indice << 2));
        const std::uint32_t ranura = c.r[v1].w[0];
        c.r[a0].d[0] = (indice + 8u) & 65535u;
        c.r[v0].d[0] = c.r[a0].sd[0] < 32ll ? 1ull : 0ull;
        g.write32((ranura + 140u), 0u);
        g.write32((ranura + 144u), 0u);
        g.write32((ranura + 148u), 0u);
        g.write32((ranura + 152u), 0u);
        g.write32((ranura + 156u), 0u);
        g.write32((ranura + 160u), 0u);
        g.write32((ranura + 164u), 0u);
        g.cycles(15);
        const bool seguir = c.r[v0].d[0] != 0ull;
        g.write32((ranura + 168u), 0u);
        if (!seguir) break;
        co_await g.loop(0x0027FAB0u);
    }
    g.cycles(1);
    for (std::uint64_t i = 0ull;;) {
        const std::uint32_t numero = static_cast<std::uint32_t>(i);
        c.r[v0].d[0] = numero & 15u;
        li(c, v1, static_cast<std::uint32_t>(s2_combate) + (numero >> 4) * 132u);
        g.cycles(9);
        c.r[a1].d[0] = c.r[v0].d[0];
        g.cycles(3);
        li(c, a0, c.r[v1].w[0] + 276u);
        co_await g.invoke(0x0028A550u, 0x0027FB2Cu);
        g.cycles(2);
        if (c.r[v0].d[0] != 0ull) {
            g.cycles(2);
            c.r[a0].d[0] = c.r[v0].d[0];
            co_await g.invoke(0x002B0C30u, 0x0027FB3Cu);
            const std::uint64_t peleador = c.r[v0].d[0];
            g.cycles(3);
            if (peleador != 0ull) {
                g.cycles(2);
                c.r[a0].d[0] = peleador;
                co_await g.invoke(0x002A1730u, 0x0027FB50u);
                g.cycles(2);
                if (c.r[v0].d[0] != 0ull) {
                    g.cycles(2);
                    c.r[a0].d[0] = peleador;
                    co_await g.invoke(0x002B0BE0u, 0x0027FB60u);
                    li(c, a0, g.read32((static_cast<std::uint32_t>(s2_combate) + 1976u)));
                    c.r[v0].d[0] = c.r[v0].d[0] & 65535ull;
                    li(c, v0, c.r[v0].w[0] << 2);
                    li(c, a3, g.read32((static_cast<std::uint32_t>(s2_combate) + 116u)));
                    li(c, v0, static_cast<std::uint32_t>(s2_combate) + c.r[v0].w[0]);
                    li(c, a1, 15u);
                    c.r[a2].d[0] = 0ull;
                    const std::uint32_t destino = c.r[v0].w[0] + 140u;
                    const std::uint32_t tabla_0027FB90 = g.read32((c.r[a0].w[0] + 56u));
                    const std::uint32_t metodo_0027FB90 = g.read32(tabla_0027FB90 + 128u);
                    g.cycles(12);
                    c.r[t0].d[0] = 0ull;
                    co_await g.invoke(metodo_0027FB90, 0x0027FB90u);
                    g.write32(destino, c.r[v0].w[0]);
                    li(c, a0, g.read32(destino));
                    const std::uint32_t tabla_0027FBA8 = g.read32((c.r[a0].w[0] + 144u));
                    const std::uint32_t metodo_0027FBA8 = g.read32(tabla_0027FBA8 + 76u);
                    g.cycles(6);
                    li(c, a1, 1u);
                    co_await g.invoke(metodo_0027FBA8, 0x0027FBA8u);
                }
            }
        }
        li(c, v0, static_cast<std::uint32_t>(i) + 1u);
        i = c.r[v0].d[0] & 65535ull;
        c.r[v0].d[0] = static_cast<std::int64_t>(i) < 32ll ? 1ull : 0ull;
        g.cycles(5);
        if (c.r[v0].d[0] == 0ull) break;
        co_await g.loop(0x0027FAF0u);
    }
    g.cycles(1);
    for (std::uint64_t fila = 0ull;;) {
        c.r[v1].d[0] = fila;
        li(c, v0, static_cast<std::uint32_t>(s2_combate) + static_cast<std::uint32_t>(fila) * 132u);
        const std::uint64_t equipo = word(c.r[v0].w[0] + 276u);
        g.cycles(8);
        for (std::uint64_t columna = 0ull;;) {
            c.r[a0].d[0] = equipo;
            g.cycles(3);
            c.r[a1].d[0] = columna;
            co_await g.invoke(0x0028A510u, 0x0027FBECu);
            c.r[a0].d[0] = c.r[v0].d[0];
            g.cycles(3);
            if (c.r[a0].d[0] != 0ull) {
                g.cycles(2);
                co_await g.invoke(0x002A14C0u, 0x0027FC00u);
            }
            li(c, v1, static_cast<std::uint32_t>(columna) + 1u);
            columna = c.r[v1].d[0] & 65535ull;
            c.r[v1].d[0] = static_cast<std::int64_t>(columna) < 16ll ? 1ull : 0ull;
            g.cycles(5);
            if (c.r[v1].d[0] == 0ull) break;
            co_await g.loop(0x0027FBE0u);
        }
        li(c, v1, static_cast<std::uint32_t>(fila) + 1u);
        fila = c.r[v1].d[0] & 65535ull;
        c.r[v1].d[0] = static_cast<std::int64_t>(fila) < 2ll ? 1ull : 0ull;
        g.cycles(5);
        if (c.r[v1].d[0] == 0ull) break;
        co_await g.loop(0x0027FBC0u);
    }
    c.r[v1].d[0] = g.read8((static_cast<std::uint32_t>(s2_combate) + combate::sin_entrada));
    g.cycles(3);
    if (c.r[v1].d[0] != 0ull) {
        g.write32((static_cast<std::uint32_t>(s2_combate) + 268u), 0u);
        g.write32((static_cast<std::uint32_t>(s2_combate) + 272u), 0u);
        g.cycles(2);
        g.cycles(2);
        g.cycles(6);
        co_return c.r[v0].d[0];
    }
    li(c, a0, g.read32((static_cast<std::uint32_t>(s2_combate) + 1976u)));
    li(c, a1, 38u);
    li(c, a3, g.read32((static_cast<std::uint32_t>(s2_combate) + 116u)));
    c.r[a2].d[0] = 0ull;
    const std::uint32_t tabla_0027FC64 = g.read32((c.r[a0].w[0] + 56u));
    const std::uint32_t metodo_0027FC64 = g.read32(tabla_0027FC64 + 128u);
    g.cycles(8);
    c.r[t0].d[0] = 0ull;
    co_await g.invoke(metodo_0027FC64, 0x0027FC64u);
    g.write32((static_cast<std::uint32_t>(s2_combate) + 268u), c.r[v0].w[0]);
    li(c, a0, g.read32((static_cast<std::uint32_t>(s2_combate) + 268u)));
    g.cycles(4);
    if (c.r[a0].d[0] != 0ull) {
        const std::uint32_t tabla_0027FC84 = g.read32((c.r[a0].w[0] + 144u));
        const std::uint32_t metodo_0027FC84 = g.read32(tabla_0027FC84 + 76u);
        g.cycles(4);
        li(c, a1, 1u);
        co_await g.invoke(metodo_0027FC84, 0x0027FC84u);
    }
    li(c, a0, g.read32((static_cast<std::uint32_t>(s2_combate) + 1976u)));
    li(c, a1, 44u);
    li(c, a3, g.read32((static_cast<std::uint32_t>(s2_combate) + 120u)));
    c.r[a2].d[0] = 0ull;
    const std::uint32_t tabla_0027FCA4 = g.read32((c.r[a0].w[0] + 56u));
    const std::uint32_t metodo_0027FCA4 = g.read32(tabla_0027FCA4 + 128u);
    g.cycles(8);
    c.r[t0].d[0] = 0ull;
    co_await g.invoke(metodo_0027FCA4, 0x0027FCA4u);
    g.write32((static_cast<std::uint32_t>(s2_combate) + 272u), c.r[v0].w[0]);
    li(c, a0, g.read32((static_cast<std::uint32_t>(s2_combate) + 272u)));
    g.cycles(4);
    if (c.r[a0].d[0] != 0ull) {
        const std::uint32_t tabla_0027FCC4 = g.read32((c.r[a0].w[0] + 144u));
        const std::uint32_t metodo_0027FCC4 = g.read32(tabla_0027FCC4 + 76u);
        g.cycles(4);
        li(c, a1, 1u);
        co_await g.invoke(metodo_0027FCC4, 0x0027FCC4u);
        g.cycles(2);
        co_await g.loop(0x0027FC3Cu);
        g.cycles(2);
    } else {
        g.cycles(1);
    }
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_00280A10: llama a FUN_0028A510 (a0 = a0 + 276, a1 = 0). Si el resultado no es 0, obtiene un segundo puntero con FUN_002B0C30
// (si +96 del primero no es 0) y da dos vueltas (indice 0: puntero en +76 y primer resultado; indice 1: puntero en +80 y segundo
// puntero; ambos punteros desde objeto + 1156). Si el puntero del indice no es 0 y el luchador es 0, llama a FUN_001C8170 con 255.
// Si ninguno es 0, escribe el byte +120 y llama a FUN_001C9000; segun los 16 bits de luchador + 1078 (< 29, < 38 u otro) llama a
// FUN_001C8170, o bien a FUN_001C8F20, FUN_002B4520, FUN_001C8FD0, FUN_002B42F0, FUN_002B4270, FUN_00292D20, FUN_001C8FA0 y, segun
// sus resultados, a otras.
Task FUN_00280A10(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t objeto = c.r[a0].w[0];
    c.r[a1].d[0] = 0ull;
    li(c, a0, objeto + combate::equipos);
    g.cycles(14);
    co_await g.invoke(0x0028A510u, 0x00280A48u);
    std::uint64_t luchador = c.r[v0].d[0];
    g.cycles(3);
    std::uint64_t segundo = 0ull;
    if (luchador != 0ull) {
        li(c, a0, g.read32(static_cast<std::uint32_t>(luchador) + 96u));
        g.cycles(3);
        if (c.r[a0].d[0] != 0ull) {
            g.cycles(2);
            co_await g.invoke(0x002B0C30u, 0x00280A68u);
            segundo = c.r[v0].d[0];
            g.cycles(1);
        }
        const std::uint32_t umbral = g.read16(0x00470000u - 1192u);
        g.cycles(3);
        std::uint32_t indice = 0u;
        for (;;) {
            g.cycles(4);
            std::uint32_t barra = 0u;
            if (indice == 1u) {
                const std::uint32_t datos = g.read32(objeto + combate::hud);
                barra = g.read32(datos + 80u);
                g.cycles(2);
            } else {
                g.cycles(2);
                if (indice == 0u) {
                    const std::uint32_t datos = g.read32(objeto + combate::hud);
                    g.cycles(3);
                    barra = g.read32(datos + 76u);
                } else {
                    g.cycles(2);
                }
            }
            g.cycles(2);
            if (barra != 0u) {
                const std::uint32_t datos_luchador = static_cast<std::uint32_t>(luchador);
                g.cycles(2);
                if (luchador != 0ull) {
                    g.cycles(2);
                    c.r[a0].d[0] = luchador;
                    co_await g.invoke(0x00292AA0u, 0x00280AC8u);
                    g.write8(barra + 120u, static_cast<std::uint8_t>(c.r[v0].w[0]));
                    li(c, a0, barra);
                    c.f[0] = g.read32(datos_luchador + luchador::estado_vida);
                    li(c, a1, c.r[sp].w[0] + 164u);
                    g.cycles(6);
                    g.write32(c.r[sp].w[0] + 164u, c.f[0]);
                    co_await g.invoke(0x001C9000u, 0x00280AE0u);
                    c.r[a1].d[0] = g.read16(datos_luchador + luchador::id_personaje);
                    g.cycles(4);
                    // v0 queda en 0, 1 o 2 segun a1.
                    if (c.r[a1].sd[0] < 29ll) {
                        g.cycles(2);
                        c.r[v0].d[0] = 0ull;
                        co_await g.loop(0x00280B10u);
                    } else {
                        g.cycles(3);
                        if (c.r[a1].sd[0] < 38ll) {
                            g.cycles(2);
                            c.r[v0].d[0] = 1ull;
                        } else {
                            c.r[v0].d[0] = 2ull;
                            g.cycles(2);
                        }
                    }
                    g.cycles(3);
                    if (c.r[v0].d[0] != 0ull) {
                        g.cycles(2);
                        li(c, a0, barra);
                        co_await g.invoke(0x001C8170u, 0x00280B24u);
                        g.cycles(2);
                    } else {
                        c.r[v0].d[0] = g.read16(datos_luchador + 16524u);
                        li(c, a0, barra);
                        li(c, a1, c.r[sp].w[0] + 174u);
                        g.cycles(5);
                        g.write16(c.r[sp].w[0] + 174u, static_cast<std::uint16_t>(c.r[v0].w[0]));
                        co_await g.invoke(0x001C8F20u, 0x00280B4Cu);
                        const std::uint32_t valor16306 = g.read16(datos_luchador + 16306u);
                        g.cycles(3);
                        li(c, a0, datos_luchador + luchador::estado);
                        co_await g.invoke(0x002B4520u, 0x00280B58u);
                        g.write32(c.r[sp].w[0] + 160u, c.f[0]);
                        c.r[a2].d[0] = valor16306;
                        li(c, a0, barra);
                        g.cycles(5);
                        li(c, a1, c.r[sp].w[0] + 160u);
                        co_await g.invoke(0x001C8FD0u, 0x00280B6Cu);
                        g.cycles(2);
                        li(c, a0, datos_luchador + luchador::estado);
                        co_await g.invoke(0x002B42F0u, 0x00280B74u);
                        li(c, v0, g.read32(barra + 88u));
                        g.cycles(3);
                        if (c.r[v0].d[0] != 0ull) {
                            g.cycles(2);
                            g.write32(c.r[v0].w[0] + 20u, c.f[0]);
                        }
                        c.f[12] = g.read32(datos_luchador + luchador::dt);
                        g.cycles(3);
                        li(c, a0, datos_luchador + luchador::estado);
                        co_await g.invoke(0x002B4270u, 0x00280C74u);
                        g.cycles(2);
                        if (c.r[v0].d[0] == 0ull) {
                            co_await g.loop(0x00280BD8u);
                        } else {
                            g.cycles(2);
                            co_await g.loop(0x00280B88u);
                            std::uint32_t factor = 0x3F800000u;  // 1.0f
                            li(c, v0, g.read32(objeto + 1160u));
                            g.cycles(5);
                            if (c.r[v0].d[0] != 0ull) {
                                g.cycles(2);
                                c.r[a0].d[0] = g.read16(c.r[v0].w[0] + 448u);
                                co_await g.invoke(0x002B38A0u, 0x00280BA4u);
                                factor = c.f[0];
                                g.cycles(1);
                            }
                            g.cycles(2);
                            li(c, a0, datos_luchador + luchador::estado);
                            co_await g.invoke(0x002B42F0u, 0x00280BB0u);
                            c.r[a1].d[0] = g.read16(datos_luchador + luchador::id_personaje);
                            c.f[12] = fp::ee::mul(c.fcr31, factor, c.f[0]);
                            g.cycles(4);
                            li(c, a0, datos_luchador + luchador::estado);
                            co_await g.invoke(0x002B3D70u, 0x00280BC0u);
                            g.cycles(2);
                            li(c, a0, datos_luchador + luchador::estado);
                            co_await g.invoke(0x002B4300u, 0x00280BC8u);
                            li(c, a0, barra);
                            g.cycles(3);
                            li(c, a1, c.r[gp].w[0] - 30864u);
                            co_await g.invoke(0x001C78A0u, 0x00280BD4u);
                            g.cycles(1);
                        }
                        std::uint32_t valor = g.read16(datos_luchador + 17636u);
                        g.cycles(4);
                        if (valor < umbral) {
                            valor = 0u;
                            g.cycles(2);
                        }
                        g.write32(c.r[sp].w[0] + 156u, valor);
                        const std::uint32_t bits = g.read16(barra + 66u);
                        c.r[v0].d[0] = bits & 2u;
                        g.cycles(6);
                        bool marcado = false;  // bit 1 puesto y bit 2 no
                        if (c.r[v0].d[0] != 0ull) {
                            c.r[v0].d[0] = (bits & 4u) != 0u ? 0ull : 1ull;
                            g.cycles(5);
                            if (c.r[v0].d[0] != 0ull) {
                                g.cycles(2);
                                marcado = true;
                            }
                        }
                        g.cycles(2);
                        if (!marcado) {
                            co_await g.loop(0x00280C40u);
                        } else {
                            g.cycles(2);
                            co_await g.loop(0x00280C28u);
                            li(c, a0, g.read32(barra + 96u));
                            g.cycles(3);
                            if (c.r[a0].d[0] != 0ull) {
                                g.cycles(2);
                                li(c, a1, c.r[sp].w[0] + 156u);
                                co_await g.invoke(0x001C96B0u, 0x00280C3Cu);
                                g.cycles(1);
                            }
                        }
                        g.cycles(2);
                        li(c, a0, datos_luchador + luchador::bba_personaje);
                        co_await g.invoke(0x00292D20u, 0x00280C48u);
                        g.write32(c.r[sp].w[0] + 168u, c.f[0]);
                        li(c, a0, barra);
                        c.r[a2].d[0] = g.read16(datos_luchador + luchador::bba_pedido);
                        g.cycles(5);
                        li(c, a1, c.r[sp].w[0] + 168u);
                        co_await g.invoke(0x001C8FA0u, 0x00280C5Cu);
                        g.cycles(2);
                    }
                } else {
                    li(c, a0, barra);
                    g.cycles(3);
                    li(c, a1, 255u);
                    co_await g.invoke(0x001C8170u, 0x00280CA4u);
                    g.cycles(1);
                }
            }
            li(c, v1, indice + 1u);
            indice = c.r[v1].w[0] & 65535u;
            c.r[v1].d[0] = indice < 2u ? 1ull : 0ull;
            g.cycles(5);
            luchador = segundo;
            if (c.r[v1].d[0] == 0ull) {
                break;
            }
            co_await g.loop(0x00280A78u);
        }
        g.cycles(1);
    }
    g.cycles(11);
    co_return c.r[v0].d[0];
}

// FUN_00281ED0: a0 = objeto, a1..a3 y t0, t1 = parametros. Llama a get_pads_00135C90 y FUN_0013AC40; escribe en objeto+2234 un 1 si
// el byte 0x0048A2C0 + (t0 & 0xFFFF) no es cero y un 0 si lo es; si objeto+124 es cero llama a FUN_00282760. Segun objeto+112,
// objeto+124 y objeto+2234 llama a camera_set_half_fov_0015E490 y FUN_00330C20. Llama a FUN_002AE850. Pide con 00100590 bloques de
// 1168 y 832 bytes, los inicializa si no son cero y guarda los punteros en objeto+128 y +132. Si objeto+136 es cero crea otro de 144
// bytes, lo guarda ahi, llama a un metodo por tabla y a 001CCB90 y escribe en su +140 un valor que depende del byte anterior.
// Llama 2 veces a 0028A880 sobre objeto+276 + i*132, a 00289870 y a un metodo por tabla. Crea bloques de 16 (solo si objeto+1152
// es cero), 100 y 544 bytes (y de 64 y 864 si t1 no es cero) y guarda sus punteros en el objeto. Al final llama a 0028BE40 y
// escribe campos entre objeto+2196 y +2244.
Task FUN_00281ED0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t param_a3 = c.r[a3].d[0];
    const std::uint64_t param_t1 = c.r[t1].d[0];
    const std::uint64_t param_a2 = c.r[a2].d[0];
    const std::uint64_t objeto = c.r[a0].d[0];
    const std::uint64_t param_a1 = c.r[a1].d[0];
    const std::uint64_t param_t0 = c.r[t0].d[0];
    g.cycles(19);
    co_await g.invoke(0x00135C90u, 0x00281F1Cu);
    c.r[a0].d[0] = c.r[v0].d[0];
    li(c, a1, 1u);
    g.cycles(4);
    li(c, a2, 0u - 1u);
    co_await g.invoke(0x0013AC40u, 0x00281F2Cu);
    const std::uint32_t indice = static_cast<std::uint32_t>(param_t0 & 65535ull);
    li(c, v0, 0x00490000u - 23872u + indice);
    c.r[v0].d[0] = g.read8((c.r[v0].w[0]));
    c.r[v0].d[0] = 0ull < c.r[v0].d[0] ? 1ull : 0ull;
    g.write8((static_cast<std::uint32_t>(objeto) + 2234u), static_cast<std::uint8_t>(c.r[v0].w[0]));
    li(c, v0, g.read32((static_cast<std::uint32_t>(objeto) + 124u)));
    g.cycles(10);
    if (c.r[v0].d[0] == 0ull) {
        c.r[a0].d[0] = objeto;
        g.cycles(3);
        c.r[a1].d[0] = param_t0;
        co_await g.invoke(0x00282760u, 0x002822A8u);
        g.cycles(2);
        li(c, a0, g.read32((static_cast<std::uint32_t>(objeto) + 112u)));
        co_await g.loop(0x00281F58u);
    } else {
        li(c, a0, g.read32((static_cast<std::uint32_t>(objeto) + 112u)));
        g.cycles(1);
    }
    g.cycles(2);
    if (c.r[a0].d[0] != 0ull) {
        li(c, v0, 0x00470000u);
        g.cycles(3);
        c.f[12] = g.read32((c.r[v0].w[0] + 8u));
        co_await g.invoke(0x0015E490u, 0x00281F6Cu);
    }
    li(c, a0, g.read32((static_cast<std::uint32_t>(objeto) + 124u)));
    g.cycles(3);
    if (c.r[a0].d[0] != 0ull) {
        li(c, v0, 0x00470000u);
        g.cycles(3);
        c.f[12] = g.read32((c.r[v0].w[0] + 8u));
        co_await g.invoke(0x0015E490u, 0x00281F84u);
    }
    c.r[v0].d[0] = g.read8((static_cast<std::uint32_t>(objeto) + 2234u));
    g.cycles(3);
    if (c.r[v0].d[0] != 0ull) {
        li(c, a0, g.read32((static_cast<std::uint32_t>(objeto) + 1160u)));
        li(c, a2, 128u);
        li(c, a1, 2u);
        g.cycles(5);
        c.r[a3].d[0] = c.r[a2].d[0];
        co_await g.invoke(0x00330C20u, 0x00281FA4u);
    }
    li(c, a1, g.read32((static_cast<std::uint32_t>(objeto) + 116u)));
    li(c, a2, g.read32((static_cast<std::uint32_t>(objeto) + 120u)));
    g.cycles(4);
    li(c, a0, g.read32((static_cast<std::uint32_t>(objeto) + 1160u)));
    co_await g.invoke(0x002AE850u, 0x00281FB4u);
    g.cycles(2);
    li(c, a0, 1168u);
    co_await g.invoke(0x00100590u, 0x00281FBCu);
    g.cycles(2);
    const std::uint64_t bloque_1168 = c.r[v0].d[0];
    if (bloque_1168 != 0ull) {
        const std::uint32_t nuevo = static_cast<std::uint32_t>(bloque_1168);
        li(c, a0, nuevo + 16u);
        li(c, v0, nuevo + 420u);
        g.write32((nuevo), c.r[a0].w[0]);
        li(c, v1, nuevo + 448u);
        g.write32((nuevo + 704u), c.r[v0].w[0]);
        li(c, v0, nuevo + 736u);
        g.write32((nuevo + 4u), c.r[v1].w[0]);
        g.cycles(10);
        g.write32((nuevo + 8u), c.r[v0].w[0]);
        co_await g.invoke(0x001B6380u, 0x002822D8u);
        g.cycles(2);
        li(c, a0, nuevo + 420u);
        co_await g.invoke(0x0013EF40u, 0x002822E0u);
        li(c, a0, nuevo + 448u);
        g.cycles(3);
        c.r[a1].d[0] = 0ull;
        co_await g.invoke(0x00151450u, 0x002822ECu);
        li(c, a0, nuevo + 736u);
        g.cycles(3);
        c.r[a1].d[0] = word(1u);
        co_await g.invoke(0x00319160u, 0x002822F8u);
        li(c, v0, 0x004C0000u - 11712u);
        g.write32((nuevo + 12u), c.r[v0].w[0]);
        li(c, a2, g.read32((nuevo)));
        li(c, t2, 0x004C0000u - 11664u);
        li(c, t1, 0x004C0000u - 11612u);
        li(c, t0, 0x004C0000u - 11648u);
        li(c, a3, 0x004C0000u - 11540u);
        li(c, a1, nuevo + 16u);
        li(c, a0, nuevo + 420u);
        li(c, v1, nuevo + 448u);
        li(c, v0, nuevo + 736u);
        g.write32((c.r[a2].w[0] + 388u), c.r[t2].w[0]);
        li(c, a2, g.read32((nuevo + 4u)));
        g.write32((c.r[a2].w[0] + 276u), c.r[t1].w[0]);
        li(c, a2, g.read32((nuevo + 4u)));
        li(c, a2, g.read32((c.r[a2].w[0] + 256u)));
        g.write32((c.r[a2].w[0] + 16u), c.r[t0].w[0]);
        li(c, a2, g.read32((nuevo + 8u)));
        g.write32((c.r[a2].w[0] + 144u), c.r[a3].w[0]);
        li(c, a2, g.read32((nuevo)));
        li(c, a1, c.r[a1].w[0] - c.r[a2].w[0]);
        g.write32((c.r[a2].w[0] + 400u), c.r[a1].w[0]);
        li(c, a1, g.read32((nuevo + 4u)));
        li(c, a1, g.read32((c.r[a1].w[0] + 256u)));
        li(c, a0, c.r[a0].w[0] - c.r[a1].w[0]);
        g.write32((c.r[a1].w[0] + 20u), c.r[a0].w[0]);
        li(c, a0, g.read32((nuevo + 4u)));
        li(c, v1, c.r[v1].w[0] - c.r[a0].w[0]);
        g.write32((c.r[a0].w[0] + 280u), c.r[v1].w[0]);
        li(c, v1, g.read32((nuevo + 8u)));
        li(c, v0, c.r[v0].w[0] - c.r[v1].w[0]);
        g.cycles(38);
        g.write32((c.r[v1].w[0] + 416u), c.r[v0].w[0]);
        co_await g.loop(0x00281FC4u);
    }
    g.write32((static_cast<std::uint32_t>(objeto) + 128u), static_cast<std::uint32_t>(bloque_1168));
    g.cycles(3);
    li(c, a0, g.read32((static_cast<std::uint32_t>(objeto) + 128u)));
    co_await g.invoke(0x001889D0u, 0x00281FD0u);
    li(c, v0, 0x00470000u);
    const std::uint32_t dato_128 = g.read32((static_cast<std::uint32_t>(objeto) + 128u));
    const std::uint32_t valor_flotante = g.read32((c.r[v0].w[0] - 3416u));
    li(c, v0, 0x00470000u);
    c.f[12] = g.read32((c.r[v0].w[0] - 3416u));
    li(c, v0, g.read32(dato_128));
    g.cycles(8);
    li(c, a0, c.r[v0].w[0] + 64u);
    co_await g.invoke(0x0014C5F0u, 0x00281FF0u);
    li(c, v0, g.read32(dato_128));
    const std::uint32_t tabla_00282004 = g.read32((c.r[v0].w[0] + 72u));
    const std::uint32_t metodo_00282004 = g.read32(tabla_00282004 + 36u);
    g.cycles(5);
    li(c, a0, c.r[v0].w[0] + 64u);
    co_await g.invoke(metodo_00282004, 0x00282004u);
    g.cycles(2);
    li(c, a0, 832u);
    co_await g.invoke(0x00100590u, 0x0028200Cu);
    g.cycles(2);
    const std::uint64_t bloque_832 = c.r[v0].d[0];
    if (bloque_832 != 0ull) {
        const std::uint32_t nuevo = static_cast<std::uint32_t>(bloque_832);
        li(c, a0, nuevo + 84u);
        li(c, v1, nuevo + 112u);
        g.write32((nuevo + 368u), c.r[a0].w[0]);
        li(c, v0, nuevo + 400u);
        g.write32((nuevo), c.r[v1].w[0]);
        g.cycles(8);
        g.write32((nuevo + 4u), c.r[v0].w[0]);
        co_await g.invoke(0x0013EF40u, 0x002823B0u);
        li(c, a0, nuevo + 112u);
        g.cycles(3);
        c.r[a1].d[0] = 0ull;
        co_await g.invoke(0x00151450u, 0x002823BCu);
        li(c, a0, nuevo + 400u);
        g.cycles(3);
        c.r[a1].d[0] = word(1u);
        co_await g.invoke(0x00319160u, 0x002823C8u);
        li(c, v0, 0x004C0000u - 22352u);
        g.write32((nuevo + 80u), c.r[v0].w[0]);
        li(c, a2, g.read32((nuevo)));
        li(c, t1, 0x004C0000u - 22280u);
        li(c, t0, 0x004C0000u - 22316u);
        li(c, a3, 0x004C0000u - 22208u);
        li(c, a1, nuevo + 84u);
        li(c, v1, nuevo + 112u);
        li(c, v0, nuevo + 400u);
        li(c, a0, nuevo + 16u);
        g.write32((c.r[a2].w[0] + 276u), c.r[t1].w[0]);
        li(c, a2, g.read32((nuevo)));
        li(c, a2, g.read32((c.r[a2].w[0] + 256u)));
        g.write32((c.r[a2].w[0] + 16u), c.r[t0].w[0]);
        li(c, a2, g.read32((nuevo + 4u)));
        g.write32((c.r[a2].w[0] + 144u), c.r[a3].w[0]);
        li(c, a2, g.read32((nuevo)));
        li(c, a2, g.read32((c.r[a2].w[0] + 256u)));
        li(c, a1, c.r[a1].w[0] - c.r[a2].w[0]);
        g.write32((c.r[a2].w[0] + 20u), c.r[a1].w[0]);
        li(c, a1, g.read32((nuevo)));
        li(c, v1, c.r[v1].w[0] - c.r[a1].w[0]);
        g.write32((c.r[a1].w[0] + 280u), c.r[v1].w[0]);
        li(c, v1, g.read32((nuevo + 4u)));
        li(c, v0, c.r[v0].w[0] - c.r[v1].w[0]);
        g.write32((c.r[v1].w[0] + 416u), c.r[v0].w[0]);
        g.cycles(32);
        g.write32((nuevo + 8u), 0u);
        co_await g.invoke(0x00327F40u, 0x00282448u);
        g.write16((nuevo + 72u), static_cast<std::uint16_t>(0u));
        g.write16((nuevo + 74u), static_cast<std::uint16_t>(0u));
        g.write8((nuevo + 76u), static_cast<std::uint8_t>(0u));
        g.cycles(5);
        g.write8((nuevo + 77u), static_cast<std::uint8_t>(0u));
        co_await g.loop(0x00282014u);
    }
    g.write32((static_cast<std::uint32_t>(objeto) + 132u), static_cast<std::uint32_t>(bloque_832));
    g.cycles(3);
    li(c, a0, g.read32((static_cast<std::uint32_t>(objeto) + 132u)));
    co_await g.invoke(0x0015A900u, 0x00282020u);
    const std::uint32_t dato_132 = g.read32((static_cast<std::uint32_t>(objeto) + 132u));
    li(c, v0, 0x3F800000u);
    c.f[0] = c.r[v0].w[0];
    li(c, a0, g.read32(dato_132 + 8u));
    g.cycles(6);
    c.f[12] = fp::ee::sub(c.fcr31, valor_flotante, c.f[0]);
    co_await g.invoke(0x0014C5F0u, 0x00282038u);
    li(c, a0, g.read32(dato_132 + 8u));
    const std::uint32_t tabla_0028204C = g.read32((c.r[a0].w[0] + 8u));
    const std::uint32_t metodo_0028204C = g.read32(tabla_0028204C + 36u);
    g.cycles(5);
    co_await g.invoke(metodo_0028204C, 0x0028204Cu);
    li(c, v0, g.read32((static_cast<std::uint32_t>(objeto) + 136u)));
    g.cycles(3);
    if (c.r[v0].d[0] == 0ull) {
        g.cycles(2);
        li(c, a0, 144u);
        co_await g.invoke(0x00100590u, 0x00282060u);
        g.cycles(2);
        const std::uint64_t bloque_144 = c.r[v0].d[0];
        if (bloque_144 != 0ull) {
            g.cycles(2);
            c.r[a0].d[0] = bloque_144;
            co_await g.invoke(0x0021FB40u, 0x00282464u);
            li(c, v0, 0x004D0000u - 20384u);
            li(c, v1, 0x004D0000u - 20364u);
            g.write32((static_cast<std::uint32_t>(bloque_144) + 68u), c.r[v0].w[0]);
            g.write32((static_cast<std::uint32_t>(bloque_144) + 128u), c.r[v1].w[0]);
            li(c, v0, 0x004D0000u - 20356u);
            g.write32((static_cast<std::uint32_t>(bloque_144) + 92u), c.r[v0].w[0]);
            li(c, v1, 0x004D0000u - 20344u);
            g.write32((static_cast<std::uint32_t>(bloque_144) + 108u), c.r[v1].w[0]);
            li(c, v0, 0x3F800000u);
            g.write32((static_cast<std::uint32_t>(bloque_144) + 140u), c.r[v0].w[0]);
            li(c, v1, 0x004D0000u - 20512u);
            g.write32((static_cast<std::uint32_t>(bloque_144) + 68u), c.r[v1].w[0]);
            li(c, v0, 0x004D0000u - 20492u);
            g.write32((static_cast<std::uint32_t>(bloque_144) + 128u), c.r[v0].w[0]);
            li(c, v1, 0x004D0000u - 20484u);
            li(c, v0, 0x004D0000u - 20472u);
            g.write32((static_cast<std::uint32_t>(bloque_144) + 92u), c.r[v1].w[0]);
            g.cycles(27);
            g.write32((static_cast<std::uint32_t>(bloque_144) + 108u), c.r[v0].w[0]);
            co_await g.loop(0x00282068u);
        }
        g.write32((static_cast<std::uint32_t>(objeto) + 136u), static_cast<std::uint32_t>(bloque_144));
        li(c, a0, g.read32((static_cast<std::uint32_t>(objeto) + 136u)));
        const std::uint32_t tabla_00282080 = g.read32((c.r[a0].w[0] + 68u));
        const std::uint32_t metodo_00282080 = g.read32(tabla_00282080 + 12u);
        g.cycles(6);
        li(c, a1, 5u);
        co_await g.invoke(metodo_00282080, 0x00282080u);
        li(c, a0, g.read32((static_cast<std::uint32_t>(objeto) + 136u)));
        li(c, a1, 8211u);
        g.cycles(4);
        li(c, a2, 0u - 1u);
        co_await g.invoke(0x001CCB90u, 0x00282090u);
        c.r[v1].d[0] = param_t0 & 65535ull;
        li(c, v0, 0x00490000u - 23872u);
        li(c, v0, c.r[v0].w[0] + c.r[v1].w[0]);
        c.r[v0].d[0] = g.read8((c.r[v0].w[0]));
        g.cycles(7);
        if (c.r[v0].d[0] != 0ull) {
            li(c, v0, 0x00470000u);
            li(c, v1, g.read32((static_cast<std::uint32_t>(objeto) + 136u)));
            c.f[0] = g.read32((c.r[v0].w[0] + 288u));
            g.cycles(5);
            g.write32((c.r[v1].w[0] + 140u), c.f[0]);
        } else {
            li(c, v0, 0x00470000u);
            li(c, v1, g.read32((static_cast<std::uint32_t>(objeto) + 136u)));
            c.f[0] = g.read32((c.r[v0].w[0] + 296u));
            g.write32((c.r[v1].w[0] + 140u), c.f[0]);
            g.cycles(4);
        }
    }
    li(c, v0, 0u - 1u);
    g.write32((static_cast<std::uint32_t>(objeto) + 2200u), c.r[v0].w[0]);
    g.write32((static_cast<std::uint32_t>(objeto) + 2204u), c.r[v0].w[0]);
    g.cycles(4);
    for (std::uint64_t i = 0ull;;) {
        c.r[v1].d[0] = i;
        c.r[a1].d[0] = i;
        li(c, v0, static_cast<std::uint32_t>(objeto) + static_cast<std::uint32_t>(i) * 132u);
        g.cycles(8);
        li(c, a0, c.r[v0].w[0] + 276u);
        co_await g.invoke(0x0028A880u, 0x00282100u);
        li(c, v0, static_cast<std::uint32_t>(i) + 1u);
        i = c.r[v0].d[0] & 65535ull;
        c.r[v0].d[0] = static_cast<std::int64_t>(i) < 2ll ? 1ull : 0ull;
        g.cycles(5);
        if (c.r[v0].d[0] == 0ull) break;
        co_await g.loop(0x002820E0u);
    }
    g.cycles(2);
    li(c, a0, static_cast<std::uint32_t>(objeto) + 544u);
    co_await g.invoke(0x00289870u, 0x0028211Cu);
    g.write32((static_cast<std::uint32_t>(objeto) + 80u), 0u);
    li(c, v0, 0x3F800000u);
    g.write32((static_cast<std::uint32_t>(objeto) + 84u), c.r[v0].w[0]);
    g.write32((static_cast<std::uint32_t>(objeto) + 88u), 0u);
    li(c, a0, 0x00510000u + 5880u);
    g.write32((static_cast<std::uint32_t>(objeto) + 92u), 0u);
    g.write32((static_cast<std::uint32_t>(objeto) + 104u), 0u);
    g.write32((static_cast<std::uint32_t>(objeto) + 100u), 0u);
    g.write8((static_cast<std::uint32_t>(objeto) + 96u), static_cast<std::uint8_t>(0u));
    const std::uint32_t tabla_00282154 = g.read32((c.r[a0].w[0] + 12u));
    const std::uint32_t metodo_00282154 = g.read32(tabla_00282154 + 12u);
    g.cycles(14);
    li(c, a1, static_cast<std::uint32_t>(objeto) + 64u);
    co_await g.invoke(metodo_00282154, 0x00282154u);
    li(c, v0, g.read32((static_cast<std::uint32_t>(objeto) + 1152u)));
    g.cycles(3);
    if (c.r[v0].d[0] == 0ull) {
        g.cycles(2);
        li(c, a0, 16u);
        co_await g.invoke(0x00100590u, 0x002824D8u);
        g.cycles(2);
        const std::uint64_t bloque_16 = c.r[v0].d[0];
        if (bloque_16 != 0ull) {
            g.cycles(2);
            c.r[a0].d[0] = bloque_16;
            co_await g.invoke(0x0014D940u, 0x002824E8u);
        }
        g.write32((static_cast<std::uint32_t>(objeto) + 1152u), static_cast<std::uint32_t>(bloque_16));
        li(c, a1, 256u);
        li(c, a0, g.read32((static_cast<std::uint32_t>(objeto) + 1152u)));
        c.r[a2].d[0] = c.r[a1].d[0];
        c.r[a3].d[0] = 0ull;
        g.cycles(7);
        li(c, t0, 1u);
        co_await g.invoke(0x0014D7B0u, 0x00282504u);
        g.cycles(2);
        co_await g.loop(0x00282160u);
    }
    g.cycles(2);
    li(c, a0, 100u);
    co_await g.invoke(0x00100590u, 0x00282168u);
    g.cycles(2);
    const std::uint64_t bloque_100 = c.r[v0].d[0];
    if (bloque_100 != 0ull) {
        g.cycles(2);
        c.r[a0].d[0] = bloque_100;
        co_await g.invoke(0x00292760u, 0x00282514u);
        g.cycles(2);
        g.write32((static_cast<std::uint32_t>(objeto) + 1156u), static_cast<std::uint32_t>(bloque_100));
        co_await g.loop(0x00282174u);
    } else {
        g.write32((static_cast<std::uint32_t>(objeto) + 1156u), static_cast<std::uint32_t>(bloque_100));
        g.cycles(1);
    }
    c.r[v0].d[0] = g.read8((static_cast<std::uint32_t>(objeto) + 2234u));
    g.cycles(3);
    if (c.r[v0].d[0] != 0ull) {
        li(c, a0, g.read32((static_cast<std::uint32_t>(objeto) + 1156u)));
        c.r[a1].d[0] = param_a1;
        li(c, t0, g.read32((static_cast<std::uint32_t>(objeto) + 1152u)));
        c.r[a2].d[0] = param_a2;
        g.cycles(6);
        c.r[a3].d[0] = param_a3;
        co_await g.invoke(0x00292550u, 0x00282198u);
        g.cycles(2);
        li(c, a0, 544u);
    } else {
        li(c, a0, g.read32((static_cast<std::uint32_t>(objeto) + 1156u)));
        c.r[a1].d[0] = param_a1;
        li(c, t0, g.read32((static_cast<std::uint32_t>(objeto) + 1152u)));
        c.r[a2].d[0] = param_a2;
        g.cycles(6);
        li(c, a3, 255u);
        co_await g.invoke(0x00292550u, 0x002821B8u);
        li(c, a0, 544u);
        g.cycles(1);
    }
    g.cycles(2);
    co_await g.invoke(0x00100590u, 0x002821C4u);
    g.cycles(2);
    const std::uint64_t bloque_544 = c.r[v0].d[0];
    if (bloque_544 != 0ull) {
        g.cycles(2);
        c.r[a0].d[0] = bloque_544;
        co_await g.invoke(0x00290360u, 0x002821D4u);
    }
    g.write32((static_cast<std::uint32_t>(objeto) + 1976u), static_cast<std::uint32_t>(bloque_544));
    c.r[a1].d[0] = 0ull;
    li(c, a0, g.read32((static_cast<std::uint32_t>(objeto) + 1976u)));
    g.cycles(5);
    li(c, a2, static_cast<std::uint32_t>(objeto) + 64u);
    co_await g.invoke(0x00290320u, 0x002821E8u);
    li(c, v0, g.read32((static_cast<std::uint32_t>(objeto) + 124u)));
    g.cycles(3);
    g.write32((c.r[gp].w[0] - 29108u), c.r[v0].w[0]);
    if (param_t1 != 0ull) {
        g.cycles(2);
        li(c, a0, 64u);
        co_await g.invoke(0x00100590u, 0x002821FCu);
        g.cycles(2);
        const std::uint64_t bloque_64 = c.r[v0].d[0];
        if (bloque_64 != 0ull) {
            g.cycles(2);
            c.r[a0].d[0] = bloque_64;
            co_await g.invoke(0x003337B0u, 0x0028220Cu);
        }
        g.write32((static_cast<std::uint32_t>(objeto) + 1984u), static_cast<std::uint32_t>(bloque_64));
        li(c, a0, g.read32((static_cast<std::uint32_t>(objeto) + 1984u)));
        g.cycles(4);
        c.r[a1].d[0] = param_t1;
        co_await g.invoke(0x00333790u, 0x0028221Cu);
        g.cycles(2);
        li(c, a0, 864u);
        co_await g.invoke(0x00100590u, 0x00282224u);
        g.cycles(2);
        const std::uint64_t bloque_864 = c.r[v0].d[0];
        if (bloque_864 != 0ull) {
            g.cycles(2);
            c.r[a0].d[0] = bloque_864;
            co_await g.invoke(0x00389790u, 0x00282524u);
            g.cycles(2);
            g.write32((static_cast<std::uint32_t>(objeto) + 1988u), static_cast<std::uint32_t>(bloque_864));
            co_await g.loop(0x00282230u);
        } else {
            g.write32((static_cast<std::uint32_t>(objeto) + 1988u), static_cast<std::uint32_t>(bloque_864));
            g.cycles(1);
        }
    }
    li(c, v0, 1u);
    li(c, a0, static_cast<std::uint32_t>(objeto) + 1164u);
    g.write8((static_cast<std::uint32_t>(objeto) + 2237u), static_cast<std::uint8_t>(c.r[v0].w[0]));
    g.write8((static_cast<std::uint32_t>(objeto) + 2238u), static_cast<std::uint8_t>(0u));
    g.write8((static_cast<std::uint32_t>(objeto) + 2239u), static_cast<std::uint8_t>(0u));
    g.cycles(7);
    g.write16((static_cast<std::uint32_t>(objeto) + 2244u), static_cast<std::uint16_t>(0u));
    co_await g.invoke(0x0028BE40u, 0x0028224Cu);
    li(c, v1, 0u - 1u);
    li(c, a0, indice << 2);
    g.write16((static_cast<std::uint32_t>(objeto) + 2232u), static_cast<std::uint16_t>(c.r[v1].w[0]));
    li(c, v1, 1u);
    g.write8((static_cast<std::uint32_t>(objeto) + 2235u), static_cast<std::uint8_t>(c.r[v1].w[0]));
    g.write8((static_cast<std::uint32_t>(objeto) + 2240u), static_cast<std::uint8_t>(0u));
    li(c, v1, 0x00410000u - 30848u);
    g.write32((static_cast<std::uint32_t>(objeto) + 2216u), 0u);
    li(c, v1, c.r[v1].w[0] + c.r[a0].w[0]);
    g.write32((static_cast<std::uint32_t>(objeto) + 2220u), 0u);
    li(c, v1, g.read32((c.r[v1].w[0])));
    g.write32((static_cast<std::uint32_t>(objeto) + 2224u), 0u);
    g.write32((static_cast<std::uint32_t>(objeto) + 2196u), c.r[v1].w[0]);
    g.write8((static_cast<std::uint32_t>(objeto) + 2230u), static_cast<std::uint8_t>(0u));
    g.write8((static_cast<std::uint32_t>(objeto) + 2231u), static_cast<std::uint8_t>(0u));
    g.write8((static_cast<std::uint32_t>(objeto) + 2228u), static_cast<std::uint8_t>(0u));
    g.write8((static_cast<std::uint32_t>(objeto) + 2229u), static_cast<std::uint8_t>(0u));
    g.cycles(20);
    g.write8((static_cast<std::uint32_t>(objeto) + 2236u), static_cast<std::uint8_t>(0u));
    g.cycles(13);
    co_return c.r[v0].d[0];
}

// FUN_00282760: recibe a0 (objeto) y a1 (indice, 16 bits). Pide 1424 bytes a operator_new_00100590 y, si no es
// nulo, llama a FUN_0015E020; guarda el puntero en objeto+112. Copia los bytes +8..+11 de la entrada de 16 bytes
// indice de la tabla 0x0048B660 a la pila, convierte los bytes +12 y +13 a float y llama a FUN_0015E240. Pide dos
// veces 496 bytes y, por cada puntero no nulo, llama a FUN_0031A290, FUN_00321E50, FUN_0031C550 y FUN_0031A180; los
// guarda en objeto+116 y +120. Pide 928 bytes (FUN_0015E9E0 si no es nulo), guarda en objeto+124, llama a
// FUN_003526C0, FUN_003526F0, FUN_0015E640, FUN_0015E850 y FUN_00321C40 (dos veces), llama a FUN_0015E490 si
// objeto+112 u objeto+124 no son nulos y termina con otra copia de la entrada y otra llamada a FUN_0015E240.
Task FUN_00282760(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t indice = c.r[a1].d[0];
    const std::uint64_t objeto = c.r[a0].d[0];
    g.cycles(10);
    li(c, a0, 1424u);
    co_await g.invoke(0x00100590u, 0x00282788u);
    g.cycles(2);
    const std::uint64_t primero = c.r[v0].d[0];
    if (primero != 0ull) {
        li(c, a2, 100u);
        c.r[a0].d[0] = primero;
        li(c, a1, 17024u);
        c.r[a3].d[0] = c.r[a2].d[0];
        g.cycles(6);
        c.r[t0].d[0] = c.r[a2].d[0];
        co_await g.invoke(0x0015E020u, 0x002827A8u);
    }
    g.write32((static_cast<std::uint32_t>(objeto) + 112u), static_cast<std::uint32_t>(primero));
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x00490000u);
    const std::uint64_t indice16 = indice & 65535ull;
    li(c, v0, c.r[v0].w[0] - 18848u);
    li(c, v1, static_cast<std::uint32_t>(indice16) << 4);
    li(c, a3, c.r[v0].w[0] + c.r[v1].w[0]);
    const std::uint32_t entrada = c.r[a3].w[0];
    c.r[a2].d[0] = g.read8((entrada + 8u));
    c.r[a1].d[0] = g.read8((entrada + 9u));
    c.r[a0].d[0] = g.read8((entrada + 10u));
    c.r[v1].d[0] = g.read8((entrada + 11u));
    c.r[v0].d[0] = g.read8((entrada + 12u));
    g.write8((c.r[sp].w[0] + 108u), static_cast<std::uint8_t>(c.r[a2].w[0]));
    g.write8((c.r[sp].w[0] + 109u), static_cast<std::uint8_t>(c.r[a1].w[0]));
    g.write8((c.r[sp].w[0] + 110u), static_cast<std::uint8_t>(c.r[a0].w[0]));
    g.cycles(16);
    g.write8((c.r[sp].w[0] + 111u), static_cast<std::uint8_t>(c.r[v1].w[0]));
    g.cycles(3);
    c.f[0] = c.r[v0].w[0];
    c.f[14] = fp::cvt_s_w(c.f[0]);
    c.r[v0].d[0] = g.read8((entrada + 13u));
    g.cycles(6);
    c.f[0] = c.r[v0].w[0];
    c.f[15] = fp::cvt_s_w(c.f[0]);
    li(c, a0, g.read32((static_cast<std::uint32_t>(objeto) + 112u)));
    c.f[12] = g.read32((entrada));
    c.f[13] = g.read32((entrada + 4u));
    g.cycles(5);
    li(c, a1, c.r[sp].w[0] + 108u);
    co_await g.invoke(0x0015E240u, 0x00282858u);
    g.cycles(2);
    li(c, a0, 496u);
    co_await g.invoke(0x00100590u, 0x00282860u);
    g.cycles(2);
    const std::uint64_t nuevo_116 = c.r[v0].d[0];
    if (nuevo_116 != 0ull) {
        li(c, a1, 60u);
        c.r[a0].d[0] = nuevo_116;
        c.r[a2].d[0] = c.r[a1].d[0];
        g.cycles(5);
        c.r[a3].d[0] = c.r[a1].d[0];
        co_await g.invoke(0x0031A290u, 0x00282A20u);
        const std::uint64_t lista_116 = word(static_cast<std::uint32_t>(nuevo_116) + 240u);
        li(c, a1, 16u);
        li(c, a0, static_cast<std::uint32_t>(lista_116) + 4u);
        c.r[a2].d[0] = 0ull;
        g.cycles(6);
        g.write32((static_cast<std::uint32_t>(nuevo_116) + 240u), c.r[a0].w[0]);
        co_await g.invoke(0x00321E50u, 0x00282A38u);
        g.cycles(2);
        li(c, a0, static_cast<std::uint32_t>(lista_116) + 32u);
        co_await g.invoke(0x0031C550u, 0x00282A40u);
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x004C0000u);
        g.write32((static_cast<std::uint32_t>(lista_116) + 240u), static_cast<std::uint32_t>(lista_116));
        li(c, v0, c.r[v0].w[0] - 27056u);
        c.r[a0].d[0] = nuevo_116;
        g.write32((static_cast<std::uint32_t>(nuevo_116) + 144u), c.r[v0].w[0]);
        g.cycles(7);
        li(c, a1, static_cast<std::uint32_t>(nuevo_116) + 272u);
        co_await g.invoke(0x0031A180u, 0x00282A5Cu);
        g.cycles(2);
        li(c, a0, 496u);
        co_await g.loop(0x0028286Cu);
    } else {
        li(c, a0, 496u);
        g.cycles(1);
    }
    g.cycles(2);
    g.write32((static_cast<std::uint32_t>(objeto) + 116u), static_cast<std::uint32_t>(nuevo_116));
    co_await g.invoke(0x00100590u, 0x00282874u);
    g.cycles(2);
    const std::uint64_t nuevo_120 = c.r[v0].d[0];
    if (nuevo_120 != 0ull) {
        li(c, a1, 60u);
        c.r[a0].d[0] = nuevo_120;
        c.r[a2].d[0] = c.r[a1].d[0];
        g.cycles(5);
        c.r[a3].d[0] = c.r[a1].d[0];
        co_await g.invoke(0x0031A290u, 0x00282A78u);
        const std::uint64_t lista_120 = word(static_cast<std::uint32_t>(nuevo_120) + 240u);
        li(c, a1, 16u);
        li(c, a0, static_cast<std::uint32_t>(lista_120) + 4u);
        c.r[a2].d[0] = 0ull;
        g.cycles(6);
        g.write32((static_cast<std::uint32_t>(nuevo_120) + 240u), c.r[a0].w[0]);
        co_await g.invoke(0x00321E50u, 0x00282A90u);
        g.cycles(2);
        li(c, a0, static_cast<std::uint32_t>(lista_120) + 32u);
        co_await g.invoke(0x0031C550u, 0x00282A98u);
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x004C0000u);
        g.write32((static_cast<std::uint32_t>(lista_120) + 240u), static_cast<std::uint32_t>(lista_120));
        li(c, v0, c.r[v0].w[0] - 27056u);
        c.r[a0].d[0] = nuevo_120;
        g.write32((static_cast<std::uint32_t>(nuevo_120) + 144u), c.r[v0].w[0]);
        g.cycles(7);
        li(c, a1, static_cast<std::uint32_t>(nuevo_120) + 272u);
        co_await g.invoke(0x0031A180u, 0x00282AB4u);
        g.cycles(2);
        li(c, a0, 928u);
        co_await g.loop(0x00282880u);
    } else {
        li(c, a0, 928u);
        g.cycles(1);
    }
    g.cycles(2);
    g.write32((static_cast<std::uint32_t>(objeto) + 120u), static_cast<std::uint32_t>(nuevo_120));
    co_await g.invoke(0x00100590u, 0x00282888u);
    g.cycles(2);
    const std::uint64_t nuevo_124 = c.r[v0].d[0];
    if (nuevo_124 != 0ull) {
        li(c, a1, g.read32((c.r[gp].w[0] - 28672u)));
        c.r[a0].d[0] = nuevo_124;
        g.cycles(4);
        c.r[a2].d[0] = 0ull | 49152ull;
        co_await g.invoke(0x0015E9E0u, 0x002828A0u);
    }
    g.cycles(2);
    g.write32((static_cast<std::uint32_t>(objeto) + 124u), static_cast<std::uint32_t>(nuevo_124));
    co_await g.invoke(0x003526C0u, 0x002828A8u);
    c.f[0] = fp::cvt_w_s(c.f[0]);
    const std::uint64_t entero = word(c.f[0]);
    g.cycles(4);
    co_await g.invoke(0x003526F0u, 0x002828B8u);
    c.f[0] = fp::cvt_w_s(c.f[0]);
    g.write32((c.r[sp].w[0] + 92u), static_cast<std::uint32_t>(entero));
    g.write32((c.r[sp].w[0] + 80u), 0u);
    g.write32((c.r[sp].w[0] + 84u), 0u);
    li(c, v0, c.f[0]);
    g.write32((c.r[sp].w[0] + 88u), c.r[v0].w[0]);
    li(c, a0, g.read32((static_cast<std::uint32_t>(objeto) + 124u)));
    g.cycles(10);
    li(c, a1, c.r[sp].w[0] + 80u);
    co_await g.invoke(0x0015E640u, 0x002828E0u);
    li(c, v0, g.read32((static_cast<std::uint32_t>(objeto) + 124u)));
    li(c, v0, g.read32((c.r[v0].w[0] + 236u)));
    g.write8((c.r[v0].w[0] + 324u), static_cast<std::uint8_t>(0u));
    li(c, a0, g.read32((static_cast<std::uint32_t>(objeto) + 124u)));
    g.cycles(6);
    c.r[a1].d[0] = 0ull;
    co_await g.invoke(0x0015E850u, 0x002828F8u);
    li(c, v0, g.read32((static_cast<std::uint32_t>(objeto) + 124u)));
    g.write8((c.r[v0].w[0] + 228u), static_cast<std::uint8_t>(0u));
    li(c, v0, g.read32((static_cast<std::uint32_t>(objeto) + 124u)));
    li(c, a0, g.read32((c.r[v0].w[0] + 560u)));
    li(c, a2, g.read32((c.r[a0].w[0] + 16u)));
    g.cycles(7);
    li(c, a1, g.read32((static_cast<std::uint32_t>(objeto) + 116u)));
    co_await g.invoke(0x00321C40u, 0x00282914u);
    li(c, v0, g.read32((static_cast<std::uint32_t>(objeto) + 124u)));
    li(c, a0, g.read32((c.r[v0].w[0] + 560u)));
    li(c, a2, g.read32((c.r[a0].w[0] + 16u)));
    g.cycles(5);
    li(c, a1, g.read32((static_cast<std::uint32_t>(objeto) + 120u)));
    co_await g.invoke(0x00321C40u, 0x00282928u);
    li(c, a0, g.read32((static_cast<std::uint32_t>(objeto) + 112u)));
    g.cycles(3);
    if (c.r[a0].d[0] != 0ull) {
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x00470000u);
        g.cycles(3);
        c.f[12] = g.read32((c.r[v0].w[0] + 8u));
        co_await g.invoke(0x0015E490u, 0x00282940u);
    }
    li(c, a0, g.read32((static_cast<std::uint32_t>(objeto) + 124u)));
    g.cycles(3);
    if (c.r[a0].d[0] != 0ull) {
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x00470000u);
        g.cycles(3);
        c.f[12] = g.read32((c.r[v0].w[0] + 8u));
        co_await g.invoke(0x0015E490u, 0x00282958u);
    }
    c.r[v1].d[0] = indice16 & 65535ull;
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x00490000u);
    li(c, v0, c.r[v0].w[0] - 18848u);
    li(c, v1, c.r[v1].w[0] << 4);
    li(c, a3, c.r[v0].w[0] + c.r[v1].w[0]);
    const std::uint32_t entrada_final = c.r[a3].w[0];
    c.r[a2].d[0] = g.read8((entrada_final + 8u));
    c.r[a1].d[0] = g.read8((entrada_final + 9u));
    c.r[a0].d[0] = g.read8((entrada_final + 10u));
    c.r[v1].d[0] = g.read8((entrada_final + 11u));
    c.r[v0].d[0] = g.read8((entrada_final + 12u));
    g.write8((c.r[sp].w[0] + 104u), static_cast<std::uint8_t>(c.r[a2].w[0]));
    g.write8((c.r[sp].w[0] + 105u), static_cast<std::uint8_t>(c.r[a1].w[0]));
    g.write8((c.r[sp].w[0] + 106u), static_cast<std::uint8_t>(c.r[a0].w[0]));
    g.cycles(15);
    g.write8((c.r[sp].w[0] + 107u), static_cast<std::uint8_t>(c.r[v1].w[0]));
    g.cycles(3);
    c.f[0] = c.r[v0].w[0];
    c.f[14] = fp::cvt_s_w(c.f[0]);
    c.r[v0].d[0] = g.read8((entrada_final + 13u));
    g.cycles(6);
    c.f[0] = c.r[v0].w[0];
    c.f[15] = fp::cvt_s_w(c.f[0]);
    li(c, a0, g.read32((static_cast<std::uint32_t>(objeto) + 124u)));
    c.f[12] = g.read32((entrada_final));
    c.f[13] = g.read32((entrada_final + 4u));
    g.cycles(5);
    li(c, a1, c.r[sp].w[0] + 104u);
    co_await g.invoke(0x0015E240u, 0x00282A04u);
    g.cycles(8);
    co_return c.r[v0].d[0];
}

// FUN_002AC4B0: obtiene un valor con FUN_00359190 y, para los indices 0 y 1, llama a FUN_00359360, pone en 0 doce valores de 16 bits de la
// entrada de 24 bytes en 0x00512E80 y activa bits (0x2000, 0x4000, 0x1000, 0x8000, 0x400, 0x100, 0x800, 0x200) en las posiciones
// que devuelve FUN_00359380 para los codigos 2, 1, 3, 0, 6, 7, 4 y 5.
Task FUN_002AC4B0(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t base = 0;
    std::uint64_t indice_actual = 0;
    std::uint64_t indice = 0;
    std::uint64_t valor = 0;
    g.cycles(7);
    co_await g.invoke(0x00359190u, 0x002AC4CCu);
    valor = c.r[v0].d[0];
    indice = 0ull;
    g.cycles(2);
    for (;;) {
        indice_actual = indice & 65535ull;
        c.r[a0].d[0] = valor;
        g.cycles(4);
        c.r[a1].d[0] = indice_actual;
        co_await g.invoke(0x00359360u, 0x002AC4E4u);
        c.r[a0].d[0] = indice_actual;
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x00510000u);
        li(c, v1, c.r[a0].w[0] << 1);
        li(c, v0, c.r[v0].w[0] + 11904u);
        li(c, v1, c.r[v1].w[0] + c.r[a0].w[0]);
        c.r[a1].d[0] = 0ull;
        li(c, v1, c.r[v1].w[0] << 3);
        base = c.r[v0].w[0] + c.r[v1].w[0];
        g.cycles(9);
        for (;;) {
            c.r[v0].d[0] = c.r[a1].d[0] & 65535ull;
            li(c, v1, c.r[v0].w[0] << 1);
            li(c, v1, base + c.r[v1].w[0]);
            li(c, v0, c.r[a1].w[0] + 6u);
            g.write16((c.r[v1].w[0]), static_cast<std::uint16_t>(0u));
            c.r[a1].d[0] = c.r[v0].d[0] & 65535ull;
            g.write16((c.r[v1].w[0] + 2u), static_cast<std::uint16_t>(0u));
            c.r[v0].d[0] = c.r[a1].sd[0] < 12ll ? 1ull : 0ull;
            g.write16((c.r[v1].w[0] + 4u), static_cast<std::uint16_t>(0u));
            g.write16((c.r[v1].w[0] + 6u), static_cast<std::uint16_t>(0u));
            g.write16((c.r[v1].w[0] + 8u), static_cast<std::uint16_t>(0u));
            g.cycles(13);
            const bool seguir = c.r[v0].d[0] != 0ull;
            g.write16((c.r[v1].w[0] + 10u), static_cast<std::uint16_t>(0u));
            if (!seguir) break;
            co_await g.loop(0x002AC508u);
        }
        c.r[a0].d[0] = valor;
        c.r[a1].d[0] = indice_actual;
        g.cycles(4);
        li(c, a2, 2u);
        co_await g.invoke(0x00359380u, 0x002AC54Cu);
        li(c, v0, c.r[v0].w[0] << 1);
        c.r[a0].d[0] = valor;
        li(c, v1, base + c.r[v0].w[0]);
        c.r[a1].d[0] = indice_actual;
        c.r[v0].d[0] = g.read16((c.r[v1].w[0]));
        li(c, a2, 1u);
        c.r[v0].d[0] = c.r[v0].d[0] | 8192ull;
        g.cycles(9);
        g.write16((c.r[v1].w[0]), static_cast<std::uint16_t>(c.r[v0].w[0]));
        co_await g.invoke(0x00359380u, 0x002AC570u);
        li(c, v0, c.r[v0].w[0] << 1);
        c.r[a0].d[0] = valor;
        li(c, v1, base + c.r[v0].w[0]);
        c.r[a1].d[0] = indice_actual;
        c.r[v0].d[0] = g.read16((c.r[v1].w[0]));
        li(c, a2, 3u);
        c.r[v0].d[0] = c.r[v0].d[0] | 16384ull;
        g.cycles(9);
        g.write16((c.r[v1].w[0]), static_cast<std::uint16_t>(c.r[v0].w[0]));
        co_await g.invoke(0x00359380u, 0x002AC594u);
        li(c, v0, c.r[v0].w[0] << 1);
        c.r[a0].d[0] = valor;
        li(c, v1, base + c.r[v0].w[0]);
        c.r[a1].d[0] = indice_actual;
        c.r[v0].d[0] = g.read16((c.r[v1].w[0]));
        c.r[a2].d[0] = 0ull;
        c.r[v0].d[0] = c.r[v0].d[0] | 4096ull;
        g.cycles(9);
        g.write16((c.r[v1].w[0]), static_cast<std::uint16_t>(c.r[v0].w[0]));
        co_await g.invoke(0x00359380u, 0x002AC5B8u);
        li(c, v0, c.r[v0].w[0] << 1);
        c.r[a0].d[0] = valor;
        li(c, v1, base + c.r[v0].w[0]);
        c.r[a1].d[0] = indice_actual;
        c.r[v0].d[0] = g.read16((c.r[v1].w[0]));
        li(c, a2, 6u);
        c.r[v0].d[0] = c.r[v0].d[0] | 32768ull;
        g.cycles(9);
        g.write16((c.r[v1].w[0]), static_cast<std::uint16_t>(c.r[v0].w[0]));
        co_await g.invoke(0x00359380u, 0x002AC5DCu);
        li(c, v0, c.r[v0].w[0] << 1);
        c.r[a0].d[0] = valor;
        li(c, v1, base + c.r[v0].w[0]);
        c.r[a1].d[0] = indice_actual;
        c.r[v0].d[0] = g.read16((c.r[v1].w[0]));
        li(c, a2, 7u);
        c.r[v0].d[0] = c.r[v0].d[0] | 1024ull;
        g.cycles(9);
        g.write16((c.r[v1].w[0]), static_cast<std::uint16_t>(c.r[v0].w[0]));
        co_await g.invoke(0x00359380u, 0x002AC600u);
        li(c, v0, c.r[v0].w[0] << 1);
        c.r[a0].d[0] = valor;
        li(c, v1, base + c.r[v0].w[0]);
        c.r[a1].d[0] = indice_actual;
        c.r[v0].d[0] = g.read16((c.r[v1].w[0]));
        li(c, a2, 4u);
        c.r[v0].d[0] = c.r[v0].d[0] | 256ull;
        g.cycles(9);
        g.write16((c.r[v1].w[0]), static_cast<std::uint16_t>(c.r[v0].w[0]));
        co_await g.invoke(0x00359380u, 0x002AC624u);
        li(c, v0, c.r[v0].w[0] << 1);
        c.r[a1].d[0] = indice_actual;
        li(c, v1, base + c.r[v0].w[0]);
        c.r[a0].d[0] = valor;
        c.r[v0].d[0] = g.read16((c.r[v1].w[0]));
        li(c, a2, 5u);
        c.r[v0].d[0] = c.r[v0].d[0] | 2048ull;
        g.cycles(9);
        g.write16((c.r[v1].w[0]), static_cast<std::uint16_t>(c.r[v0].w[0]));
        co_await g.invoke(0x00359380u, 0x002AC648u);
        li(c, a0, c.r[v0].w[0] << 1);
        li(c, v1, static_cast<std::uint32_t>(indice) + 1u);
        li(c, a1, base + c.r[a0].w[0]);
        indice = c.r[v1].d[0] & 65535ull;
        c.r[a0].d[0] = g.read16((c.r[a1].w[0]));
        c.r[v1].d[0] = static_cast<std::int64_t>(indice) < 2ll ? 1ull : 0ull;
        c.r[a0].d[0] = c.r[a0].d[0] | 512ull;
        g.cycles(9);
        const bool seguir = c.r[v1].d[0] != 0ull;
        g.write16((c.r[a1].w[0]), static_cast<std::uint16_t>(c.r[a0].w[0]));
        if (!seguir) break;
        co_await g.loop(0x002AC4D4u);
    }
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_00338360: guarda a1 (16 bits) en objeto + 0, pide cantidad * 36 + 16 bytes con FUN_00100480 y, si no devuelve 0, llama a
// FUN_001022A0; guarda el puntero en +4 y, si no es 0, rellena cada elemento de 36 bytes (0xFFFF, 0xFFFE, 0xFFFF en +0, +2, +4 y 0
// en +24, +28, +32). Escribe 0 en +8, repite lo mismo con la cantidad en +16 y el puntero en +20, y escribe 0 en +24 (16 bits).
Task FUN_00338360(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t objeto = c.r[a0].w[0];
    const std::uint32_t argumento = c.r[a1].w[0];
    g.write16(objeto, static_cast<std::uint16_t>(argumento));
    const std::uint32_t cantidad = g.read16(objeto);
    li(c, v0, ((cantidad << 3) + cantidad) << 2);
    g.cycles(18);
    li(c, a0, c.r[v0].w[0] + 16u);
    co_await g.invoke(0x00100480u, 0x003383A8u);
    g.cycles(2);
    std::uint64_t vector = c.r[v0].d[0];
    if (vector != 0ull) {
        c.r[t0].d[0] = cantidad;
        c.r[a0].d[0] = vector;
        li(c, a1, 0x00340000u - 30624u);
        c.r[a2].d[0] = 0ull;
        g.cycles(8);
        li(c, a3, 36u);
        co_await g.invoke(0x001022A0u, 0x00338500u);
        g.cycles(2);
        vector = c.r[v0].d[0];
        co_await g.loop(0x003383B0u);
    }
    g.write32(objeto + 4u, static_cast<std::uint32_t>(vector));
    const std::uint32_t puntero = g.read32(objeto + 4u);
    g.cycles(4);
    if (puntero != 0u) {
        const std::uint32_t total = g.read16(objeto);
        g.cycles(4);
        c.r[t0].d[0] = 0ull;
        if (total != 0u) {
            g.cycles(3);
            g.cycles(2);
            // a1, a2, a3 y t0 quedan visibles en la siguiente llamada.
            for (;;) {
                li(c, a1, g.read32(objeto + 4u));
                const std::uint32_t i = c.r[t0].w[0] & 65535u;
                c.r[a3].d[0] = i;
                li(c, a2, (i << 3) + i);
                c.r[t0].d[0] = (i + 1u) & 65535u;
                const std::uint32_t elemento = c.r[a1].w[0] + (c.r[a2].w[0] << 2);
                g.write16(elemento, static_cast<std::uint16_t>(0xFFFFu));
                g.write16(elemento + 2u, static_cast<std::uint16_t>(0xFFFEu));
                g.write16(elemento + 4u, static_cast<std::uint16_t>(0xFFFFu));
                g.write32(elemento + 24u, 0u);
                g.write32(elemento + 28u, 0u);
                g.write32(elemento + 32u, 0u);
                const bool quedan = c.r[t0].sd[0] < static_cast<std::int64_t>(g.read16(objeto));
                g.cycles(18);
                if (!quedan) {
                    break;
                }
                co_await g.loop(0x003383E4u);
            }
            g.cycles(1);
        }
    }
    g.write16(objeto + 8u, static_cast<std::uint16_t>(0u));
    g.write16(objeto + 16u, static_cast<std::uint16_t>(argumento));
    const std::uint32_t cantidad2 = g.read16(objeto + 16u);
    li(c, v0, ((cantidad2 << 3) + cantidad2) << 2);
    g.cycles(9);
    li(c, a0, c.r[v0].w[0] + 16u);
    co_await g.invoke(0x00100480u, 0x00338454u);
    g.cycles(2);
    std::uint64_t vector2 = c.r[v0].d[0];
    if (vector2 != 0ull) {
        c.r[t0].d[0] = cantidad2;
        c.r[a0].d[0] = vector2;
        li(c, a1, 0x00340000u - 30624u);
        c.r[a2].d[0] = 0ull;
        g.cycles(8);
        li(c, a3, 36u);
        co_await g.invoke(0x001022A0u, 0x00338528u);
        g.cycles(2);
        vector2 = c.r[v0].d[0];
        co_await g.loop(0x0033845Cu);
    }
    g.write32(objeto + 20u, static_cast<std::uint32_t>(vector2));
    li(c, v1, g.read32(objeto + 20u));
    g.cycles(4);
    if (c.r[v1].d[0] != 0ull) {
        c.r[v1].d[0] = g.read16(objeto + 16u);
        g.cycles(4);
        if (c.r[v1].d[0] != 0ull) {
            g.cycles(3);
            g.cycles(2);
            for (std::uint32_t i = 0u;;) {
                const std::uint32_t inicio = g.read32(objeto + 20u);
                const std::uint32_t elemento = inicio + i * 36u;
                i = (i + 1u) & 65535u;
                g.write16(elemento, static_cast<std::uint16_t>(0xFFFFu));
                g.write16(elemento + 2u, static_cast<std::uint16_t>(0xFFFEu));
                g.write16(elemento + 4u, static_cast<std::uint16_t>(0xFFFFu));
                g.write32(elemento + 24u, 0u);
                g.write32(elemento + 28u, 0u);
                g.write32(elemento + 32u, 0u);
                c.r[v1].d[0] = i < g.read16(objeto + 16u) ? 1ull : 0ull;
                g.cycles(18);
                if (c.r[v1].d[0] == 0ull) {
                    break;
                }
                co_await g.loop(0x00338490u);
            }
        }
    }
    g.cycles(2);
    g.write16(objeto + 24u, static_cast<std::uint16_t>(0u));
    g.cycles(9);
    co_return c.r[v0].d[0];
}

// FUN_003B27A0: lee el campo de 16 bits +60 del objeto a0. Si es 0: crea con operator_new_00100590 un bloque de 20 bytes (si no es nulo,
// file_request_construct_00154D40), lo guarda en +76, llama a tres metodos de su tabla y a operator_new_array_00100480, guarda el
// resultado en +80 e incrementa +60. Si es 1: llama a un metodo del objeto +76; si devuelve un byte distinto de 0 retorna. Si no,
// reserva 4 bytes (+84), arma una peticion en la pila (FUN_00153FE0, FUN_00154110, file_request_destruct_00154CD0), llena una lista
// recorriendo FUN_002219F0..FUN_00221900, crea un objeto de 188 bytes (+88), lo configura con varias llamadas, libera la lista,
// escribe 1 en +0 y 0 en +60. Con cualquier otro valor de +60 retorna sin mas.
Task FUN_003B27A0(Guest &g) {
    Cpu &c = *g.c;
    std::uint64_t objeto = 0;
    std::uint64_t nuevo = 0;
    std::uint64_t puntero84 = 0;
    std::uint64_t objeto_pila = 0;
    std::uint64_t valor_gp = 0;
    std::uint64_t datos = 0;
    std::uint64_t lista = 0;
    std::uint64_t cantidad = 0;
    std::uint64_t indice = 0;
    std::uint64_t valor = 0;
    std::uint64_t lista84 = 0;
    std::uint64_t nuevo188 = 0;
    li(c, v1, 1u);
    objeto = c.r[a0].d[0];
    c.r[a0].d[0] = g.read16((c.r[a0].w[0] + 60u));
    g.cycles(14);
    if (c.r[a0].d[0] != c.r[v1].d[0]) {
        g.cycles(2);
        if (c.r[a0].d[0] != 0ull) {
            g.cycles(2);
            g.cycles(2);
        } else {
            g.cycles(2);
            li(c, a0, 20u);
            co_await g.invoke(0x00100590u, 0x003B27F0u);
            g.cycles(2);
            nuevo = c.r[v0].d[0];
            if (c.r[v0].d[0] != 0ull) {
                g.cycles(2);
                c.r[a0].d[0] = nuevo;
                co_await g.invoke(0x00154D40u, 0x003B2800u);
            }
            g.write32((static_cast<std::uint32_t>(objeto) + 76u), static_cast<std::uint32_t>(nuevo));
            c.r[v0].sd[0] = static_cast<std::int32_t>(0x00480000u);
            li(c, a0, g.read32((static_cast<std::uint32_t>(objeto) + 76u)));
            li(c, v0, c.r[v0].w[0] + 608u);
            c.r[v1].d[0] = g.read16((static_cast<std::uint32_t>(objeto) + 70u));
            const std::uint32_t tabla = g.read32((c.r[a0].w[0] + 16u));
            li(c, v1, c.r[v1].w[0] << 2);
            li(c, v0, c.r[v0].w[0] + c.r[v1].w[0]);
            const std::uint32_t metodo = g.read32(tabla + 12u);
            g.cycles(11);
            li(c, a1, g.read32((c.r[v0].w[0])));
            co_await g.invoke(metodo, 0x003B282Cu);
            li(c, a0, g.read32((static_cast<std::uint32_t>(objeto) + 76u)));
            const std::uint32_t tabla2 = g.read32((c.r[a0].w[0] + 16u));
            const std::uint32_t metodo2 = g.read32(tabla2 + 32u);
            g.cycles(5);
            co_await g.invoke(metodo2, 0x003B2840u);
            g.cycles(2);
            c.r[a0].d[0] = c.r[v0].d[0];
            co_await g.invoke(0x00100480u, 0x003B2848u);
            g.write32((static_cast<std::uint32_t>(objeto) + 80u), c.r[v0].w[0]);
            c.r[a2].d[0] = 0ull;
            li(c, a0, g.read32((static_cast<std::uint32_t>(objeto) + 76u)));
            li(c, a1, g.read32((static_cast<std::uint32_t>(objeto) + 80u)));
            const std::uint32_t tabla3 = g.read32((c.r[a0].w[0] + 16u));
            const std::uint32_t metodo3 = g.read32(tabla3 + 20u);
            g.cycles(8);
            c.r[a3].d[0] = 0ull;
            co_await g.invoke(metodo3, 0x003B2868u);
            c.r[v1].d[0] = g.read16((static_cast<std::uint32_t>(objeto) + 60u));
            li(c, v1, c.r[v1].w[0] + 1u);
            g.cycles(4);
            g.write16((static_cast<std::uint32_t>(objeto) + 60u), static_cast<std::uint16_t>(c.r[v1].w[0]));
            g.cycles(2);
        }
    } else {
        li(c, a0, g.read32((static_cast<std::uint32_t>(objeto) + 76u)));
        const std::uint32_t tabla4 = g.read32((c.r[a0].w[0] + 16u));
        const std::uint32_t metodo4 = g.read32(tabla4 + 24u);
        g.cycles(5);
        co_await g.invoke(metodo4, 0x003B288Cu);
        c.r[v1].d[0] = c.r[v0].d[0] & 255ull;
        g.cycles(3);
        if (c.r[v1].d[0] != 0ull) {
            g.cycles(1);
            g.cycles(9);
            co_return c.r[v0].d[0];
        }
        g.cycles(2);
        li(c, a0, 4u);
        co_await g.invoke(0x00100590u, 0x003B28A0u);
        g.cycles(2);
        if (c.r[v0].d[0] != 0ull) {
            li(c, v1, g.read32((static_cast<std::uint32_t>(objeto) + 80u)));
            g.cycles(3);
            g.write32((c.r[v0].w[0]), c.r[v1].w[0]);
            co_await g.loop(0x003B28A8u);
        }
        g.write32((static_cast<std::uint32_t>(objeto) + 84u), c.r[v0].w[0]);
        valor_gp = g.read16((c.r[gp].w[0] - 28960u));
        puntero84 = word(g.read32((static_cast<std::uint32_t>(objeto) + 84u)));
        g.cycles(5);
        li(c, a0, c.r[sp].w[0] + 128u);
        co_await g.invoke(0x00154D40u, 0x003B28BCu);
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x004C0000u);
        objeto_pila = word(c.r[sp].w[0] + 144u);
        li(c, v0, c.r[v0].w[0] - 22960u);
        g.write32((c.r[sp].w[0] + 148u), 0u);
        g.write32((c.r[sp].w[0] + 152u), 0u);
        g.write32((static_cast<std::uint32_t>(objeto_pila)), c.r[v0].w[0]);
        g.write32((c.r[sp].w[0] + 156u), 0u);
        g.write16((c.r[sp].w[0] + 160u), static_cast<std::uint16_t>(0u));
        g.write16((c.r[sp].w[0] + 162u), static_cast<std::uint16_t>(0u));
        li(c, a1, g.read32((static_cast<std::uint32_t>(puntero84))));
        g.cycles(12);
        li(c, a0, c.r[sp].w[0] + 128u);
        co_await g.invoke(0x00153FE0u, 0x003B28ECu);
        li(c, v1, g.read32((c.r[sp].w[0] + 148u)));
        c.r[v0].d[0] = valor_gp & 65535ull;
        li(c, a0, c.r[v0].w[0] << 2);
        li(c, v0, g.read32((c.r[sp].w[0] + 152u)));
        li(c, v1, c.r[v1].w[0] + c.r[a0].w[0]);
        li(c, v1, g.read32((c.r[v1].w[0])));
        g.cycles(8);
        datos = word(c.r[v0].w[0] + c.r[v1].w[0]);
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x004C0000u);
        li(c, a0, c.r[sp].w[0] + 128u);
        li(c, v0, c.r[v0].w[0] - 22960u);
        g.cycles(5);
        g.write32((static_cast<std::uint32_t>(objeto_pila)), c.r[v0].w[0]);
        co_await g.invoke(0x00154110u, 0x003B2B74u);
        li(c, a0, c.r[sp].w[0] + 128u);
        g.cycles(3);
        c.r[a1].d[0] = 0ull;
        co_await g.invoke(0x00154CD0u, 0x003B2B80u);
        g.cycles(2);
        c.r[v0].d[0] = g.read16((static_cast<std::uint32_t>(datos)));
        co_await g.loop(0x003B2910u);
        li(c, v1, c.r[v0].w[0] - 1u);
        g.cycles(3);
        li(c, v0, static_cast<std::uint32_t>(static_cast<std::int32_t>(c.r[v1].w[0]) >> 1));
        if (c.r[v1].sd[0] < 0) {
            li(c, v0, c.r[v1].w[0] + 1u);
            li(c, v0, static_cast<std::uint32_t>(static_cast<std::int32_t>(c.r[v0].w[0]) >> 1));
            g.cycles(2);
        }
        c.r[v1].d[0] = c.r[v0].d[0] & 65535ull;
        li(c, v0, c.r[v1].w[0] << 1);
        li(c, v0, c.r[v0].w[0] + c.r[v1].w[0]);
        cantidad = c.r[v0].d[0] & 65535ull;
        li(c, v0, static_cast<std::uint32_t>(cantidad) + 1u);
        g.cycles(7);
        li(c, a0, c.r[v0].w[0] << 2);
        co_await g.invoke(0x00100480u, 0x003B2940u);
        const bool hay_elementos = 0ll < static_cast<std::int64_t>(cantidad);
        lista = c.r[v0].d[0];
        g.cycles(4);
        indice = 0ull;
        if (hay_elementos) {
            for (;;) {
                c.r[a0].d[0] = indice & 65535ull;
                li(c, v0, 3u);
                valor = 0ull;
                mmi::div(c, 0, c.r[a0].w[0], c.r[v0].w[0]);
                c.r[v1].d[0] = c.hi.d[0];
                li(c, v0, 1u);
                g.cycles(8);
                if (c.r[v1].d[0] == c.r[v0].d[0]) {
                    c.r[v0].d[0] = word(0x55555556u);
                    mmi::mult(c, 0, c.r[v0].w[0], c.r[a0].w[0]);
                    li(c, v1, c.r[a0].w[0] >> 31);
                    c.r[v0].d[0] = c.hi.d[0];
                    li(c, v0, c.r[v0].w[0] + c.r[v1].w[0]);
                    li(c, v0, c.r[v0].w[0] << 1);
                    li(c, v0, c.r[v0].w[0] + 2u);
                    valor = c.r[v0].d[0] & 65535ull;
                    g.cycles(10);
                } else {
                    g.cycles(2);
                    if (c.r[v1].d[0] != 0ull) {
                        g.cycles(2);
                    } else {
                        c.r[v0].d[0] = word(0x55555556u);
                        mmi::mult(c, 0, c.r[v0].w[0], c.r[a0].w[0]);
                        li(c, v1, c.r[a0].w[0] >> 31);
                        c.r[v0].d[0] = c.hi.d[0];
                        li(c, v0, c.r[v0].w[0] + c.r[v1].w[0]);
                        li(c, v0, c.r[v0].w[0] << 1);
                        li(c, v0, c.r[v0].w[0] + 1u);
                        g.cycles(11);
                        valor = c.r[v0].d[0] & 65535ull;
                    }
                }
                valor_gp = g.read16((c.r[gp].w[0] - 28960u));
                lista84 = word(g.read32((static_cast<std::uint32_t>(objeto) + 84u)));
                c.r[a1].d[0] = valor_gp;
                g.cycles(5);
                c.r[a0].d[0] = lista84;
                co_await g.invoke(0x002219F0u, 0x003B29ECu);
                c.r[a0].d[0] = lista84;
                g.cycles(3);
                c.r[a1].d[0] = valor_gp;
                co_await g.invoke(0x002219F0u, 0x003B29F8u);
                c.r[a0].d[0] = lista84;
                g.cycles(3);
                c.r[a1].d[0] = valor_gp;
                co_await g.invoke(0x00221930u, 0x003B2A04u);
                c.r[a1].d[0] = c.r[v0].d[0];
                g.cycles(3);
                li(c, a0, c.r[sp].w[0] + 204u);
                co_await g.invoke(0x00221920u, 0x003B2A10u);
                c.r[a1].d[0] = valor;
                g.cycles(3);
                li(c, a0, c.r[sp].w[0] + 204u);
                co_await g.invoke(0x00221900u, 0x003B2A1Cu);
                c.r[a0].d[0] = indice & 65535ull;
                li(c, v1, static_cast<std::uint32_t>(indice) + 1u);
                li(c, a0, c.r[a0].w[0] << 2);
                indice = c.r[v1].d[0] & 65535ull;
                li(c, a0, static_cast<std::uint32_t>(lista) + c.r[a0].w[0]);
                c.r[v1].d[0] = static_cast<std::int64_t>(indice) < static_cast<std::int64_t>(cantidad) ? 1ull : 0ull;
                g.cycles(8);
                const bool seguir = c.r[v1].d[0] != 0ull;
                g.write32((c.r[a0].w[0]), c.r[v0].w[0]);
                if (!seguir) break;
                co_await g.loop(0x003B2950u);
            }
            g.cycles(1);
        }
        li(c, v0, static_cast<std::uint32_t>(cantidad) << 2);
        li(c, v0, c.r[v0].w[0] + static_cast<std::uint32_t>(lista));
        li(c, a0, 188u);
        g.cycles(5);
        g.write32((c.r[v0].w[0] - 4u), 0u);
        co_await g.invoke(0x00100590u, 0x003B2A54u);
        g.cycles(2);
        nuevo188 = c.r[v0].d[0];
        if (c.r[v0].d[0] != 0ull) {
            g.cycles(2);
            c.r[a0].d[0] = nuevo188;
            co_await g.invoke(0x00258030u, 0x003B2B90u);
            c.r[v1].sd[0] = static_cast<std::int32_t>(0x004D0000u);
            c.r[v0].sd[0] = static_cast<std::int32_t>(0x004D0000u);
            li(c, v1, c.r[v1].w[0] - 26576u);
            li(c, v0, c.r[v0].w[0] - 26568u);
            g.write32((static_cast<std::uint32_t>(nuevo188) + 56u), c.r[v1].w[0]);
            c.r[v1].sd[0] = static_cast<std::int32_t>(0x004D0000u);
            g.write32((static_cast<std::uint32_t>(nuevo188) + 20u), c.r[v0].w[0]);
            li(c, v1, c.r[v1].w[0] - 26556u);
            li(c, v0, 0x004D0000u - 26496u);
            g.write32((static_cast<std::uint32_t>(nuevo188) + 36u), c.r[v1].w[0]);
            g.cycles(13);
            g.write32((static_cast<std::uint32_t>(nuevo188) + 72u), c.r[v0].w[0]);
            co_await g.loop(0x003B2A5Cu);
        }
        g.write32((static_cast<std::uint32_t>(objeto) + 88u), static_cast<std::uint32_t>(nuevo188));
        li(c, a1, 10u);
        li(c, a0, g.read32((static_cast<std::uint32_t>(objeto) + 88u)));
        c.r[a2].d[0] = 0ull;
        g.cycles(6);
        c.r[a3].d[0] = 0ull;
        co_await g.invoke(0x00258D20u, 0x003B2A74u);
        li(c, a0, g.read32((static_cast<std::uint32_t>(objeto) + 88u)));
        c.r[a1].d[0] = lista;
        c.r[a3].sd[0] = static_cast<std::int16_t>(g.read16((static_cast<std::uint32_t>(objeto) + 72u)));
        li(c, a2, 2u);
        li(c, t2, g.read32((static_cast<std::uint32_t>(objeto) + 64u)));
        c.r[t0].d[0] = 0ull;
        g.cycles(8);
        li(c, t1, 8u);
        co_await g.invoke(0x00255B20u, 0x003B2A94u);
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x41200000u);
        c.r[v1].sd[0] = static_cast<std::int32_t>(0x3F800000u);
        const std::uint32_t diez = c.r[v0].w[0];
        g.write32((c.r[sp].w[0] + 176u), 0u);
        g.write32((c.r[sp].w[0] + 180u), 0u);
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x00470000u);
        g.write32((c.r[sp].w[0] + 188u), c.r[v1].w[0]);
        c.f[0] = g.read32((c.r[v0].w[0] - 3416u));
        c.f[0] = fp::ee::add(c.fcr31, diez, c.f[0]);
        g.write32((c.r[sp].w[0] + 184u), c.f[0]);
        li(c, a0, g.read32((static_cast<std::uint32_t>(objeto) + 88u)));
        const std::uint32_t tabla5 = g.read32((c.r[a0].w[0] + 56u));
        const std::uint32_t metodo5 = g.read32(tabla5 + 128u);
        g.cycles(15);
        li(c, a1, c.r[sp].w[0] + 176u);
        co_await g.invoke(metodo5, 0x003B2AD0u);
        g.cycles(2);
        li(c, a0, g.read32((static_cast<std::uint32_t>(objeto) + 88u)));
        co_await g.invoke(0x0025A180u, 0x003B2AD8u);
        g.cycles(2);
        if (c.r[v0].d[0] != 0ull) {
            g.cycles(2);
            c.r[a0].d[0] = c.r[v0].d[0];
            co_await g.invoke(0x0025C320u, 0x003B2AE8u);
        }
        g.cycles(2);
        li(c, a0, g.read32((static_cast<std::uint32_t>(objeto) + 88u)));
        co_await g.invoke(0x0025A180u, 0x003B2AF0u);
        g.cycles(2);
        if (c.r[v0].d[0] != 0ull) {
            g.cycles(2);
            c.r[a0].d[0] = c.r[v0].d[0];
            co_await g.invoke(0x0025C270u, 0x003B2B00u);
        }
        li(c, v0, g.read32((static_cast<std::uint32_t>(objeto) + 88u)));
        c.r[a1].d[0] = 0ull;
        g.cycles(4);
        li(c, a0, c.r[v0].w[0] + 164u);
        co_await g.invoke(0x00138900u, 0x003B2B10u);
        li(c, v0, g.read32((static_cast<std::uint32_t>(objeto) + 88u)));
        li(c, v1, 3u);
        g.cycles(4);
        g.write16((c.r[v0].w[0] + 174u), static_cast<std::uint16_t>(c.r[v1].w[0]));
        co_await g.invoke(0x001363C0u, 0x003B2B20u);
        li(c, a1, g.read32((c.r[v0].w[0] + 8u)));
        g.cycles(3);
        if (c.r[a1].d[0] != 0ull) {
            li(c, a1, c.r[a1].w[0] + 672u);
            g.cycles(1);
        }
        g.cycles(2);
        li(c, a0, g.read32((static_cast<std::uint32_t>(objeto) + 88u)));
        co_await g.invoke(0x0025A0F0u, 0x003B2B38u);
        g.cycles(2);
        c.r[a0].d[0] = lista;
        co_await g.invoke(0x00100380u, 0x003B2B40u);
        li(c, v1, 1u);
        g.write16((static_cast<std::uint32_t>(objeto)), static_cast<std::uint16_t>(c.r[v1].w[0]));
        g.write16((static_cast<std::uint32_t>(objeto) + 60u), static_cast<std::uint16_t>(0u));
        g.cycles(3);
        g.cycles(2);
        g.cycles(9);
        co_return c.r[v0].d[0];
    }
    g.cycles(9);
    co_return c.r[v0].d[0];
}

// FUN_003B4C50: lee de a0 las medias palabras +40 y +42 y llama a FUN_003B54D0 dos veces (la segunda tras pasar el
// flotante +44 a entero de 16 bits). Para las parejas +48/+52, +56/+58 y +60/+64, si la suma no es cero llama a
// FUN_003B53E0 con f12 igual al primero dividido por la suma; si el byte +1 no es cero usa 5. Suma como flotantes
// +40, lo devuelto por las dos llamadas a FUN_003B54D0, dos veces lo de la pareja +56/+58 y una lo de la pareja
// +60/+64 (5 en lugar de ambos si el byte +1 no es cero; lo de +48/+52 se descarta), pasa la suma a entero de 16 bits
// con signo y devuelve el indice (0 a 5) de la primera media palabra de la tabla 0x00480878 que no sea menor.
Task FUN_003B4C50(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t valorA;
    std::uint32_t valorB;
    std::uint64_t resultado2;
    std::uint64_t resultado1;
    std::uint64_t mitad40;
    std::uint64_t resultado4;
    std::uint64_t objeto;
    // Entero sin signo (en valor) convertido a flotante; si es negativo como entero de 64 bits se parte en dos y se suma.
    auto aFlotante_003B4C50 = [&](std::uint64_t valor) -> std::uint32_t {
        std::uint32_t resultado;
        if (static_cast<std::int64_t>(valor) >= 0) {
            c.f[0] = static_cast<std::uint32_t>(valor);
            g.cycles(3);
            resultado = fp::cvt_s_w(c.f[0]);
        } else {
            li(c, v1, static_cast<std::uint32_t>(valor) >> 1);
            c.r[v0].d[0] = valor & 1ull;
            c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
            c.f[0] = c.r[v1].w[0];
            resultado = fp::cvt_s_w(c.f[0]);
            resultado = fp::ee::add(c.fcr31, resultado, resultado);
            g.cycles(7);
        }
        return resultado;
    };
    c.r[a1].sd[0] = static_cast<std::int32_t>(0x00480000u);
    li(c, a1, c.r[a1].w[0] + 2040u);
    objeto = c.r[a0].d[0];
    mitad40 = g.read16((c.r[a0].w[0] + 40u));
    c.r[a0].d[0] = g.read16((c.r[a0].w[0] + 42u));
    g.cycles(13);
    co_await g.invoke(0x003B54D0u, 0x003B4C84u);
    valorA = g.read32((static_cast<std::uint32_t>(objeto) + 44u));
    resultado1 = c.r[v0].d[0] & 65535ull;
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x4F000000u);
    c.f[0] = c.r[v0].w[0];
    fpu_compare(c, fp::key(c.f[0]) <= fp::key(valorA));
    g.cycles(8);
    if ((c.fcr31 & kFpuCondition) == 0) {
        c.f[0] = fp::cvt_w_s(valorA);
        li(c, a0, c.f[0]);
        g.cycles(4);
        c.r[a0].d[0] = c.r[a0].d[0] & 65535ull;
    } else {
        c.f[0] = fp::ee::sub(c.fcr31, valorA, c.f[0]);
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x80000000u);
        c.f[0] = fp::cvt_w_s(c.f[0]);
        li(c, a0, c.f[0]);
        c.r[a0].d[0] = c.r[a0].d[0] | c.r[v0].d[0];
        c.r[a0].d[0] = c.r[a0].d[0] & 65535ull;
        g.cycles(7);
    }
    c.r[a1].sd[0] = static_cast<std::int32_t>(0x00480000u);
    g.cycles(3);
    li(c, a1, c.r[a1].w[0] + 2056u);
    co_await g.invoke(0x003B54D0u, 0x003B4CDCu);
    valorB = g.read32((static_cast<std::uint32_t>(objeto) + 48u));
    valorA = g.read32((static_cast<std::uint32_t>(objeto) + 52u));
    c.f[0] = 0u;
    valorA = fp::ee::add(c.fcr31, valorB, valorA);
    fpu_compare(c, fp::key(c.f[0]) == fp::key(valorA));
    g.cycles(8);
    resultado2 = c.r[v0].d[0] & 65535ull;
    if ((c.fcr31 & kFpuCondition) == 0) {
        c.f[12] = fp::ee::div(c.fcr31, valorB, valorA);
        c.r[a0].sd[0] = static_cast<std::int32_t>(0x00480000u);
        g.cycles(7);
        li(c, a0, c.r[a0].w[0] + 2080u);
        co_await g.invoke(0x003B53E0u, 0x003B4D18u);
    }
    c.r[a1].d[0] = g.read16((static_cast<std::uint32_t>(objeto) + 56u));
    c.r[v0].d[0] = g.read16((static_cast<std::uint32_t>(objeto) + 58u));
    li(c, v0, c.r[a1].w[0] + c.r[v0].w[0]);
    c.r[a0].d[0] = c.r[v0].d[0] & 65535ull;
    g.cycles(6);
    if (c.r[a0].d[0] != 0ull) {
        g.cycles(2);
        valorA = aFlotante_003B4C50(c.r[a1].d[0]);
        g.cycles(2);
        c.f[0] = aFlotante_003B4C50(c.r[a0].d[0]);
        c.f[12] = fp::ee::div(c.fcr31, valorA, c.f[0]);
        c.r[a0].sd[0] = static_cast<std::int32_t>(0x00480000u);
        g.cycles(7);
        li(c, a0, c.r[a0].w[0] + 2112u);
        co_await g.invoke(0x003B53E0u, 0x003B4DACu);
        g.cycles(2);
        c.r[v0].d[0] = c.r[v0].d[0] & 65535ull;
    } else {
        li(c, v0, 5u);
        g.cycles(1);
    }
    valorB = g.read32((static_cast<std::uint32_t>(objeto) + 60u));
    valorA = g.read32((static_cast<std::uint32_t>(objeto) + 64u));
    c.f[0] = 0u;
    valorA = fp::ee::add(c.fcr31, valorB, valorA);
    fpu_compare(c, fp::key(c.f[0]) == fp::key(valorA));
    g.cycles(8);
    resultado4 = c.r[v0].d[0] & 65535ull;
    if ((c.fcr31 & kFpuCondition) == 0) {
        c.f[12] = fp::ee::div(c.fcr31, valorB, valorA);
        c.r[a0].sd[0] = static_cast<std::int32_t>(0x00480000u);
        g.cycles(7);
        li(c, a0, c.r[a0].w[0] + 2144u);
        co_await g.invoke(0x003B53E0u, 0x003B4DF4u);
        g.cycles(2);
        c.r[v0].d[0] = c.r[v0].d[0] & 65535ull;
    } else {
        li(c, v0, 5u);
        g.cycles(1);
    }
    c.r[a0].d[0] = c.r[v0].d[0] & 65535ull;
    c.r[v0].d[0] = g.read8((static_cast<std::uint32_t>(objeto) + 1u));
    g.cycles(4);
    if (c.r[v0].d[0] != 0ull) {
        c.r[a0].d[0] = 0ull + static_cast<std::uint64_t>(5ll);
        resultado4 = c.r[a0].d[0];
        g.cycles(2);
    }
    g.cycles(2);
    valorA = aFlotante_003B4C50(mitad40);
    g.cycles(2);
    c.f[0] = aFlotante_003B4C50(resultado1);
    g.cycles(2);
    valorA = fp::ee::add(c.fcr31, valorA, c.f[0]);
    c.f[0] = aFlotante_003B4C50(resultado2);
    g.cycles(2);
    valorA = fp::ee::add(c.fcr31, c.f[0], valorA);
    c.f[0] = aFlotante_003B4C50(resultado4);
    g.cycles(2);
    valorA = fp::ee::add(c.fcr31, c.f[0], valorA);
    c.f[0] = aFlotante_003B4C50(resultado4);
    g.cycles(2);
    valorA = fp::ee::add(c.fcr31, c.f[0], valorA);
    c.f[0] = aFlotante_003B4C50(c.r[a0].d[0]);
    c.f[0] = fp::ee::add(c.fcr31, c.f[0], valorA);
    std::uint32_t tabla = 0x00480000u + 2168u;
    std::uint32_t indice = 0u;
    c.f[0] = fp::cvt_w_s(c.f[0]);
    li(c, v0, c.f[0]);
    c.r[v0].d[0] = c.r[v0].d[0] << 48;
    c.r[v0].d[0] = static_cast<std::uint64_t>(c.r[v0].sd[0] >> 48);
    c.r[v1].d[0] = c.r[v0].d[0] & 65535ull;
    g.cycles(10);
    for (;;) {
        c.r[v0].d[0] = g.read16(tabla);
        const bool menor = c.r[v0].sd[0] < c.r[v1].sd[0];
        g.cycles(4);
        if (!menor) {
            g.cycles(2);
            c.r[v0].d[0] = indice & 65535u;
            break;
        }
        indice += 1u;
        c.r[v0].d[0] = static_cast<std::int32_t>(indice) < 5 ? 1ull : 0ull;
        g.cycles(4);
        tabla += 2u;
        if (c.r[v0].d[0] != 0ull) {
            co_await g.loop(0x003B4F60u);
            continue;
        }
        c.r[v0].d[0] = indice & 65535u;
        g.cycles(1);
        break;
    }
    g.cycles(8);
    co_return c.r[v0].d[0];
}

}  // namespace
