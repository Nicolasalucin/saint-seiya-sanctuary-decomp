// fighter: funciones limpias que llaman a otras del juego (corrutinas con Guest, como las de combat_tasks.cpp). Lo incluye
// overrides.cpp; el despacho (start con el marco del original), is_clean y los retornos en kCleanReturns estan alla.
// Registros: v0, v1 y f0 quedan como en el original. Los argumentos que el original pone antes de llamar se ponen igual.
// Lote 11 (2026-12-14, pc1). Todas tienen marco de 16 y solo hacen una llamada; los destinos sin nombre van por su direccion.

namespace {

// Llama a Target con los registros como estan y devuelve lo que devuelve (4 ciclos antes, 3 despues). Se despacha con
// start(c, depth, 16, ...). Los siete que siguen no tocan los argumentos (confianza: alta en lo que hacen).
template <std::uint32_t Target, std::uint32_t Back> Task forward_call(Guest &g) {
    g.cycles(4);
    const std::uint64_t result = co_await g.invoke(Target, Back);
    g.cycles(3);
    co_return result;
}

// FUN_0028AA40: un reenvio a FUN_001FA0C0.
constexpr auto call_001FA0C0 = forward_call<0x001FA0C0u, 0x0028AA50u>;
// FUN_0028AA60: un reenvio a FUN_001FA070.
constexpr auto call_001FA070 = forward_call<0x001FA070u, 0x0028AA70u>;
// FUN_0028DA50: un reenvio a FUN_00158230.
constexpr auto call_00158230 = forward_call<0x00158230u, 0x0028DA60u>;
// FUN_0028DA70: un reenvio a FUN_00157C10.
constexpr auto call_00157C10 = forward_call<0x00157C10u, 0x0028DA80u>;
// FUN_002B1960: un reenvio a FUN_002B1600.
constexpr auto call_002B1600 = forward_call<0x002B1600u, 0x002B1970u>;
// FUN_00292B30: fighter_update_bba_0800 (F-0145), que es un reenvio a FUN_00296E40.
constexpr auto fighter_update_bba_0800_00292B30 = forward_call<0x00296E40u, 0x00292B40u>;
// FUN_00296E40: fighter_update_attack_0200 (F-0142), que es un reenvio a FUN_002A5FC0.
constexpr auto fighter_update_attack_0200_00296E40 = forward_call<0x002A5FC0u, 0x00296E50u>;

// FUN_002928B0: FUN_001FA0C0 con a0 + 192. Confianza: alta en lo que hace.
Task call_001FA0C0_at_192(Guest &g) {
    g.cycles(4);
    const std::uint64_t result =
        co_await g.invoke(0x001FA0C0u, 0x002928C0u, word(static_cast<std::uint32_t>(g.arg(0)) + 192u));
    g.cycles(3);
    co_return result;
}

// FUN_002953F0: FUN_00295680 con a1 = 1. Confianza: alta en lo que hace.
Task call_00295680_with_1(Guest &g) {
    g.cycles(4);
    g.c->r[a1].d[0] = 1u;
    const std::uint64_t result = co_await g.invoke(0x00295680u, 0x00295400u);
    g.cycles(3);
    co_return result;
}

// FUN_002A6980: FUN_002B47C0 (fighter_status_dead_time_below_limit, F-0142, media) con a0 + 16224. Confianza: alta en lo que hace.
Task fighter_status_dead_time_below_limit_at_16224(Guest &g) {
    g.cycles(4);
    const std::uint64_t result =
        co_await g.invoke(0x002B47C0u, 0x002A6990u, word(static_cast<std::uint32_t>(g.arg(0)) + 16224u));
    g.cycles(3);
    co_return result;
}

// FUN_002B0C00: FUN_0028A690 con la palabra +88 de a0. Confianza: alta en lo que hace.
Task call_0028A690_on_word_88(Guest &g) {
    g.cycles(4);
    const std::uint64_t result =
        co_await g.invoke(0x0028A690u, 0x002B0C10u, word(g.read32(static_cast<std::uint32_t>(g.arg(0)) + 88u)));
    g.cycles(3);
    co_return result;
}

// FUN_0028FE40: lee el puntero global gp-28968 (queda en v0) y llama a FUN_00183D00 con a0 igual y a1 = su palabra +120.
// Confianza: alta en lo que hace.
Task call_00183D00_with_global_120(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t global = word(g.read32(c.r[gp].w[0] - 28968u));
    c.r[v0].d[0] = global;
    g.cycles(5);
    c.r[a1].d[0] = word(g.read32(static_cast<std::uint32_t>(global) + 120u));
    const std::uint64_t result = co_await g.invoke(0x00183D00u, 0x0028FE54u);
    g.cycles(3);
    co_return result;
}

// FUN_0028FEA0: FUN_001838D0 (object_pool_reserve, F-0147) con a1 = 18 y a2 = 128. Confianza: alta en lo que hace.
Task object_pool_reserve_18_128_0028FEA0(Guest &g) {
    Cpu &c = *g.c;
    c.r[a1].d[0] = 18u;
    g.cycles(5);
    c.r[a2].d[0] = 128u;
    const std::uint64_t result = co_await g.invoke(0x001838D0u, 0x0028FEB4u);
    g.cycles(3);
    co_return result;
}

// FUN_0029F3F0: carga el decimal de 0x0046F808 en f13 (v0 queda en 0x00470000) y llama a FUN_0029F410. Confianza: alta.
Task call_0029F410_with_float_0046F808(Guest &g) {
    Cpu &c = *g.c;
    c.r[v0].d[0] = 0x00470000u;
    g.cycles(5);
    c.f[13] = g.read32(0x0046F808u);
    const std::uint64_t result = co_await g.invoke(0x0029F410u, 0x0029F404u);
    g.cycles(3);
    co_return result;
}

// FUN_002A2490: pone en 0 los bytes +80 y +0 de a0 y llama a FUN_002A2460. Confianza: alta en lo que hace.
Task clear_bytes_then_002A2460(Guest &g) {
    const std::uint32_t base = static_cast<std::uint32_t>(g.arg(0));
    g.write8(base + 80u, 0u);
    g.cycles(5);
    g.write8(base, 0u);
    const std::uint64_t result = co_await g.invoke(0x002A2460u, 0x002A24A4u);
    g.cycles(3);
    co_return result;
}

// FUN_002B35A0: pone 0xFFFF en la mitad +76 de a0 (v0 queda en 0xFFFF) y llama a FUN_002B1600. Confianza: alta en lo que hace.
Task set_half_76_then_002B1600(Guest &g) {
    Cpu &c = *g.c;
    c.r[v0].d[0] = 0xFFFFu;
    g.cycles(5);
    g.write16(static_cast<std::uint32_t>(g.arg(0)) + 76u, 0xFFFFu);
    const std::uint64_t result = co_await g.invoke(0x002B1600u, 0x002B35B4u);
    g.cycles(3);
    co_return result;
}

}  // namespace

// Lote 15 (2026-12-14, pc1). Los destinos y metodos sin nombre van por su direccion; confianza alta en lo que hacen.
namespace {

// Llama a Target con los registros como estan y devuelve el a0 recibido.
template <std::uint32_t Target, std::uint32_t Back> Task call_then_return_self(Guest &g) {
    const std::uint64_t self = g.arg(0);
    g.cycles(5);
    co_await g.invoke(Target, Back);
    g.c->r[v0].d[0] = self;
    g.cycles(5);
    co_return self;
}
// FUN_002A9F90: FUN_00323F00 y devuelve a0.
constexpr auto call_00323F00_return_self = call_then_return_self<0x00323F00u, 0x002A9FA4u>;

// Entrada a una escena BBA: FUN_0029E440 con a1 = 8, a2 = Kind, a3 = 0 y v0 = 0.
template <std::uint32_t Kind, std::uint32_t Back> Task enter_bba_scene(Guest &g) {
    Cpu &c = *g.c;
    c.r[v0].d[0] = 0u;
    c.r[a3].d[0] = 0u;
    set32(c.r[a2], Kind);
    g.cycles(8);
    set32(c.r[a1], 8u);
    co_await g.invoke(0x0029E440u, Back);
    g.cycles(3);
    co_return c.r[v0].d[0];
}
// FUN_00294180 (F-0145): el que recibe la escena, 0x0A01.
constexpr auto fighter_enter_bba_scene_victim_0A01_00294180 = enter_bba_scene<2561u, 0x002941A0u>;
// FUN_002941B0 (F-0145): el que ataca, 0x0A00.
constexpr auto fighter_enter_bba_scene_attacker_0A00_002941B0 = enter_bba_scene<2560u, 0x002941D0u>;

// FUN_002A2460: FUN_002A23F0 sobre a0 y sobre a0 + 80.
Task call_002A23F0_twice(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = static_cast<std::uint32_t>(g.arg(0));
    g.cycles(5);
    co_await g.invoke(0x002A23F0u, 0x002A2474u);
    g.cycles(2);
    set32(c.r[a0], object + 80u);
    co_await g.invoke(0x002A23F0u, 0x002A247Cu);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_002B1980: FUN_002B1670 y deja la mitad +76 en -1 y la +78 en 0.
Task reset_halves_76_78(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = static_cast<std::uint32_t>(g.arg(0));
    g.cycles(5);
    co_await g.invoke(0x002B1670u, 0x002B1994u);
    set32(c.r[v1], 0u - 1u);
    g.write16(object + 76u, c.r[v1].w[0]);
    g.write16(object + 78u, 0u);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_002B35C0: guarda a2 en la mitad +76, llama a FUN_002B1670 y despues a FUN_0028FB70 sobre a0 + 80.
Task set_half_76_and_init(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = static_cast<std::uint32_t>(g.arg(0));
    g.write16(object + 76u, c.r[a2].w[0]);
    g.cycles(6);
    co_await g.invoke(0x002B1670u, 0x002B35D8u);
    g.cycles(2);
    set32(c.r[a0], object + 80u);
    co_await g.invoke(0x0028FB70u, 0x002B35E0u);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_00292860: llama al metodo +32 de la tabla virtual (+16) del objeto +448 y devuelve 1 si su byte es 0.
Task member_448_method_32_is_zero_00292860(Guest &g) {
    Cpu &c = *g.c;
    set32(c.r[a0], g.read32(c.r[a0].w[0] + 448u));
    const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + 16u) + 32u);
    g.cycles(7);
    co_await g.invoke(method, 0x0029287Cu);
    c.r[v0].d[0] = (c.r[v0].d[0] & 255u) == 0u ? 1u : 0u;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_002A8BC0: FUN_0028DA50 con a0 + 192 y a1 + 192, y FUN_002A80B0 con a0.
Task call_0028DA50_at_192_then_002A80B0(Guest &g) {
    Cpu &c = *g.c;
    set32(c.r[a1], c.r[a1].w[0] + 192u);
    const std::uint64_t self = g.arg(0);
    g.cycles(7);
    set32(c.r[a0], static_cast<std::uint32_t>(self) + 192u);
    co_await g.invoke(0x0028DA50u, 0x002A8BDCu);
    g.cycles(2);
    c.r[a0].d[0] = self;
    co_await g.invoke(0x002A80B0u, 0x002A8BE4u);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_002B1670: guarda a1 en +60, apunta el objeto +16620 de a1 de vuelta a a0, pone +72 en 0 y llama al metodo +188 de la
// tabla virtual (+56).
Task attach_and_call_method_188_002B1670(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = static_cast<std::uint32_t>(g.arg(0));
    g.write32(object + 60u, c.r[a1].w[0]);
    set32(c.r[v0], g.read32(object + 60u));
    g.write32(c.r[v0].w[0] + 16620u, object);
    g.write32(object + 72u, 0u);
    const std::uint32_t method = g.read32(g.read32(object + 56u) + 188u);
    g.cycles(10);
    co_await g.invoke(method, 0x002B1698u);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_0028FE60: FUN_00183D00 con a1 = global +120 (la base esta en gp - 28968); despues la mitad +528 queda en 0xFFFF y la
// palabra +532 en 0.
Task call_00183D00_then_clear_528(Guest &g) {
    Cpu &c = *g.c;
    set32(c.r[v0], g.read32(c.r[gp].w[0] - 28968u));
    set32(c.r[a1], g.read32(c.r[v0].w[0] + 120u));
    g.cycles(7);
    const std::uint32_t object = static_cast<std::uint32_t>(g.arg(0));
    co_await g.invoke(0x00183D00u, 0x0028FE7Cu);
    c.r[v1].d[0] = 65535u;
    g.write16(object + 528u, c.r[v1].w[0]);
    g.write32(object + 532u, 0u);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_00299A60: pone la mitad +16958 en 8 y el byte +17688 en 1, llama a FUN_00299AA0 y deja el byte +16984 en 0.
Task call_00299AA0_with_state_8(Guest &g) {
    Cpu &c = *g.c;
    set32(c.r[v1], 8u);
    set32(c.r[v0], 1u);
    const std::uint32_t object = static_cast<std::uint32_t>(g.arg(0));
    g.write16(object + 16958u, c.r[v1].w[0]);
    g.cycles(9);
    g.write8(object + 17688u, c.r[v0].w[0]);
    co_await g.invoke(0x00299AA0u, 0x00299A84u);
    g.write8(object + 16984u, 0u);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_0029DF70: si la mitad +1736 no es 0, FUN_002A6AA0 con a1 = 0 y a2 = 1, y vuelve a la salida comun por el punto de
// 0x0029DF84 (no repite la llamada). Devuelve v0.
Task call_002A6AA0_if_half_1736(Guest &g) {
    Cpu &c = *g.c;
    c.r[v1].d[0] = g.read16(c.r[a0].w[0] + 1736u);
    g.cycles(5);
    if (c.r[v1].d[0] != 0u) {
        c.r[a1].d[0] = 0u;
        g.cycles(3);
        set32(c.r[a2], 1u);
        co_await g.invoke(0x002A6AA0u, 0x0029DF98u);
        g.cycles(2);
        co_await g.loop(0x0029DF84u);
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_002B3A70: FUN_001D5880, pone 0x004CB9B0 en +192 (una tabla, por el valor) y el byte +356 en 0; devuelve a0.
Task construct_with_table_004CB9B0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t object = static_cast<std::uint32_t>(self);
    g.cycles(5);
    co_await g.invoke(0x001D5880u, 0x002B3A84u);
    c.r[v1].sd[0] = static_cast<std::int32_t>(0x004D0000u);
    c.r[v0].d[0] = self;
    set32(c.r[v1], c.r[v1].w[0] - 18000u);
    g.write32(object + 192u, c.r[v1].w[0]);
    g.write8(object + 356u, 0u);
    g.cycles(9);
    co_return self;
}

// FUN_002A9DD0: pone 0x004B97A0 en +4 (la tabla virtual), llama a su metodo +12 y devuelve a0.
Task set_table_004B97A0_and_call_method_12(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = static_cast<std::uint32_t>(g.arg(0));
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x004C0000u);
    set32(c.r[v0], c.r[v0].w[0] - 26720u);
    g.write32(object + 4u, c.r[v0].w[0]);
    const std::uint32_t method = g.read32(g.read32(object + 4u) + 12u);
    g.cycles(10);
    const std::uint64_t self = g.arg(0);
    co_await g.invoke(method, 0x002A9DF8u);
    c.r[v0].d[0] = self;
    g.cycles(5);
    co_return self;
}

// FUN_00135C90 y FUN_0013B180 (con su resultado y la mitad +76 de a0 con signo); devuelve 1 si la mitad que vuelve tiene algun
// bit de Mask. Es la forma de tres pruebas de botones o banderas.
template <std::uint32_t Mask, std::uint32_t FirstBack, std::uint32_t SecondBack> Task query_76_has_bits(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = static_cast<std::uint32_t>(g.arg(0));
    g.cycles(5);
    co_await g.invoke(0x00135C90u, FirstBack);
    c.r[a1].sd[0] = static_cast<std::int16_t>(g.read16(object + 76u));
    g.cycles(3);
    c.r[a0].d[0] = c.r[v0].d[0];
    co_await g.invoke(0x0013B180u, SecondBack);
    c.r[v0].d[0] = (c.r[v0].d[0] & 0xFFFFu & Mask) != 0u ? 1u : 0u;
    g.cycles(7);
    co_return c.r[v0].d[0];
}
// FUN_002B1CC0 y FUN_002B1D00: iguales (bits 0xF0F0). FUN_002B1D40: bit 0x2000.
constexpr auto query_76_has_F0F0_a = query_76_has_bits<0xF0F0u, 0x002B1CD4u, 0x002B1CE0u>;
constexpr auto query_76_has_F0F0_b = query_76_has_bits<0xF0F0u, 0x002B1D14u, 0x002B1D20u>;
constexpr auto query_76_has_2000 = query_76_has_bits<0x2000u, 0x002B1D54u, 0x002B1D60u>;

// FUN_00290320: guarda a1 en la mitad +528, pide FUN_00137920 y llama a FUN_001847F0 con a1 = 0, a2 = 35, a3 = la palabra +8
// de lo que volvio y t0 = 0.
Task store_528_and_call_001847F0(Guest &g) {
    Cpu &c = *g.c;
    g.write16(c.r[a0].w[0] + 528u, c.r[a1].w[0]);
    g.cycles(6);
    const std::uint64_t self = g.arg(0);
    co_await g.invoke(0x00137920u, 0x00290338u);
    set32(c.r[a3], g.read32(c.r[v0].w[0] + 8u));
    c.r[a0].d[0] = self;
    c.r[a1].d[0] = 0u;
    set32(c.r[a2], 35u);
    g.cycles(6);
    c.r[t0].d[0] = 0u;
    co_await g.invoke(0x001847F0u, 0x00290350u);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_002B2210: llama al metodo +80 de la tabla virtual (+56) y devuelve lo que devuelve.
Task call_method_80(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + 56u) + 80u);
    g.cycles(6);
    co_await g.invoke(method, 0x002B2228u);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

}  // namespace

// Lote 16 (2026-12-14, pc1). Mismas reglas que el lote 15.
namespace {

// FUN_00292490: llama a FUN_001C7660 con el objeto +96, a FUN_001C6BE0 con +84 y a FUN_001C8950 con +76 y +80.
Task call_on_members_96_84_76_80(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = static_cast<std::uint32_t>(g.arg(0));
    g.cycles(6);
    set32(c.r[a0], g.read32(object + 96u));
    co_await g.invoke(0x001C7660u, 0x002924A8u);
    g.cycles(2);
    set32(c.r[a0], g.read32(object + 84u));
    co_await g.invoke(0x001C6BE0u, 0x002924B0u);
    g.cycles(2);
    set32(c.r[a0], g.read32(object + 76u));
    co_await g.invoke(0x001C8950u, 0x002924B8u);
    g.cycles(2);
    set32(c.r[a0], g.read32(object + 80u));
    co_await g.invoke(0x001C8950u, 0x002924C0u);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// Ocho entradas de la misma plantilla (cambian Mode, Second y Third): si el byte +16972 es 0, FUN_002A6B00 con a1 = Mode; siempre, FUN_00299340 con el
// luchador, a1 = Second y a2 = Third.
template <std::uint32_t Mode, std::uint32_t Second, std::uint32_t Third, std::uint32_t FirstBack, std::uint32_t SecondBack>
Task call_00299340_with_pair(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    c.r[v0].d[0] = g.read8(c.r[a0].w[0] + 16972u);
    g.cycles(6);
    if (c.r[v0].d[0] == 0u) {
        g.cycles(2);
        set32(c.r[a1], Mode);
        co_await g.invoke(0x002A6B00u, FirstBack);
    }
    c.r[a0].d[0] = self;
    set32(c.r[a1], Second);
    g.cycles(4);
    set32(c.r[a2], Third);
    co_await g.invoke(0x00299340u, SecondBack);
    g.cycles(4);
    co_return c.r[v0].d[0];
}
// FUN_00299140 .. FUN_00299300.
constexpr auto call_00299340_1033_1220 = call_00299340_with_pair<2u, 1033u, 1220u, 0x00299160u, 0x00299170u>;
constexpr auto call_00299340_1032_1210 = call_00299340_with_pair<2u, 1032u, 1210u, 0x002991A0u, 0x002991B0u>;
constexpr auto call_00299340_1031_1270 = call_00299340_with_pair<2u, 1031u, 1270u, 0x002991E0u, 0x002991F0u>;
constexpr auto call_00299340_1029_1250 = call_00299340_with_pair<2u, 1029u, 1250u, 0x00299220u, 0x00299230u>;
constexpr auto call_00299340_1028_1230 = call_00299340_with_pair<2u, 1028u, 1230u, 0x00299260u, 0x00299270u>;
constexpr auto call_00299340_1026_1060 = call_00299340_with_pair<1u, 1026u, 1060u, 0x002992A0u, 0x002992B0u>;
constexpr auto call_00299340_1025_1050 = call_00299340_with_pair<1u, 1025u, 1050u, 0x002992E0u, 0x002992F0u>;
constexpr auto call_00299340_1024_1040 = call_00299340_with_pair<1u, 1024u, 1040u, 0x00299320u, 0x00299330u>;

// FUN_002A7C20: FUN_002B49A0 sobre luchador::estado, FUN_002B3F20 con el estado y a1 = id del personaje, y FUN_002A7940 con
// a1 = +17760 y a2 = +17763.
Task call_setup_on_fighter_status(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t fighter = static_cast<std::uint32_t>(self);
    g.cycles(6);
    set32(c.r[a0], fighter + luchador::estado);
    co_await g.invoke(0x002B49A0u, 0x002A7C38u);
    c.r[a1].d[0] = g.read16(fighter + luchador::id_personaje);
    g.cycles(3);
    set32(c.r[a0], fighter + luchador::estado);
    co_await g.invoke(0x002B3F20u, 0x002A7C44u);
    c.r[a0].d[0] = self;
    set32(c.r[a1], fighter + 17760u);
    g.cycles(4);
    set32(c.r[a2], fighter + 17763u);
    co_await g.invoke(0x002A7940u, 0x002A7C54u);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// Forma de destructor: con a0 no nulo deja la tabla 0x004D0000 - TableBelow en +Field y, si a1 (16 bits con signo) es mayor
// que 0, llama a FUN_00100400. Devuelve a0.
template <std::uint32_t TableBelow, std::uint32_t Field, std::uint32_t Back> Task set_table_and_maybe_release(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    g.cycles(6);
    if (self != 0u) {
        c.r[v0].d[0] = c.r[a1].d[0] << 48;
        c.r[v1].sd[0] = static_cast<std::int32_t>(0x004D0000u);
        set32(c.r[v1], c.r[v1].w[0] - TableBelow);
        c.r[v0].d[0] = static_cast<std::uint64_t>(c.r[v0].sd[0] >> 48);
        g.cycles(6);
        const bool release = c.r[v0].sd[0] > 0;
        g.write32(static_cast<std::uint32_t>(self) + Field, c.r[v1].w[0]);
        if (release) {
            g.cycles(2);
            co_await g.invoke(0x00100400u, Back);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(5);
    co_return self;
}
// FUN_0028DEE0: tabla 0x004CB240 en +336.
constexpr auto destroy_with_table_004CB240 = set_table_and_maybe_release<19904u, 336u, 0x0028DF18u>;
// FUN_0028FCA0: tabla 0x004CB298 en +124.
constexpr auto destroy_with_table_004CB298 = set_table_and_maybe_release<19816u, 124u, 0x0028FCD8u>;

// FUN_0029A920: pone la palabra +16864 en 0 y llama a FUN_00299430 con a1 = la mitad +16958; si su byte es 0, llama ademas a
// FUN_00299300 y sigue por la salida comun (punto de 0x0029A948).
Task call_00299430_or_00299300(Guest &g) {
    Cpu &c = *g.c;
    g.write32(c.r[a0].w[0] + 16864u, 0u);
    c.r[a1].d[0] = g.read16(c.r[a0].w[0] + 16958u);
    g.cycles(7);
    const std::uint64_t self = g.arg(0);
    co_await g.invoke(0x00299430u, 0x0029A93Cu);
    c.r[v1].d[0] = c.r[v0].d[0] & 255u;
    g.cycles(3);
    if (c.r[v1].d[0] == 0u) {
        g.cycles(2);
        c.r[a0].d[0] = self;
        co_await g.invoke(0x00299300u, 0x0029A958u);
        g.cycles(2);
        co_await g.loop(0x0029A948u);
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_002A6600: toma el objeto +16620; si existe y su metodo +200 (tabla virtual en +56) devuelve algo, devuelve eso + 188; si
// no, 0.
Task member_16620_method_200_plus_188(Guest &g) {
    Cpu &c = *g.c;
    set32(c.r[a0], g.read32(c.r[a0].w[0] + 16620u));
    g.cycles(4);
    if (c.r[a0].d[0] != 0u) {
        const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + 56u) + 200u);
        g.cycles(4);
        co_await g.invoke(method, 0x002A6620u);
        g.cycles(2);
        if (c.r[v0].d[0] != 0u) {
            g.cycles(2);
            set32(c.r[v0], c.r[v0].w[0] + 188u);
            g.cycles(5);
            co_return c.r[v0].d[0];
        }
    }
    c.r[v0].d[0] = 0u;
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_002B19B0: FUN_002B16B0 y deja las tablas 0x004CB7D0 en +56, 0x004CB7D8 en +20 y 0x004CB7E4 en +36; devuelve a0.
Task construct_with_three_tables_002B19B0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t object = static_cast<std::uint32_t>(self);
    g.cycles(5);
    co_await g.invoke(0x002B16B0u, 0x002B19C4u);
    c.r[v1].sd[0] = static_cast<std::int32_t>(0x004D0000u);
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x004D0000u);
    set32(c.r[v1], c.r[v1].w[0] - 18480u);
    set32(c.r[v0], c.r[v0].w[0] - 18472u);
    g.write32(object + 56u, c.r[v1].w[0]);
    c.r[v1].sd[0] = static_cast<std::int32_t>(0x004D0000u);
    g.write32(object + 20u, c.r[v0].w[0]);
    set32(c.r[v1], c.r[v1].w[0] - 18460u);
    c.r[v0].d[0] = self;
    g.write32(object + 36u, c.r[v1].w[0]);
    g.cycles(14);
    co_return self;
}

// FUN_00298820 (F-0142): si FUN_002989C0 devuelve algo y el decimal +16868 es mayor que 10, FUN_00297550.
Task fighter_update_airborne_0404_00298820(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    g.cycles(5);
    co_await g.invoke(0x002989C0u, 0x00298834u);
    g.cycles(2);
    if (c.r[v0].d[0] != 0u) {
        const std::uint32_t amount = g.read32(static_cast<std::uint32_t>(self) + 16868u);
        c.r[v1].sd[0] = static_cast<std::int32_t>(0x41200000u);  // 10.0
        c.f[0] = c.r[v1].w[0];
        fpu_compare(c, fp::key(amount) <= fp::key(c.f[0]));
        g.cycles(7);
        if ((c.fcr31 & kFpuCondition) == 0) {
            g.cycles(2);
            c.r[a0].d[0] = self;
            co_await g.invoke(0x00297550u, 0x00298860u);
        }
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// Forma de tres funciones: metodo +20 de la tabla virtual (+336) del objeto a1; si devuelve algo, llama a Target con lo devuelto
// y a0 (ResultFirst dice cual va en a0) y devuelve el byte de Target; si no, 0.
template <std::uint32_t Target, bool ResultFirst, std::uint32_t FirstBack, std::uint32_t SecondBack>
Task query_method_20_then_call(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t method = g.read32(g.read32(c.r[a1].w[0] + 336u) + 20u);
    const std::uint64_t self = g.arg(0);
    g.cycles(8);
    c.r[a0].d[0] = c.r[a1].d[0];
    co_await g.invoke(method, FirstBack);
    g.cycles(2);
    if (c.r[v0].d[0] != 0u) {
        if constexpr (ResultFirst) {
            c.r[a1].d[0] = self;
            g.cycles(3);
            c.r[a0].d[0] = c.r[v0].d[0];
        } else {
            c.r[a0].d[0] = self;
            g.cycles(3);
            c.r[a1].d[0] = c.r[v0].d[0];
        }
        co_await g.invoke(Target, SecondBack);
        g.cycles(2);
    } else {
        c.r[v0].d[0] = 0u;
        g.cycles(2);
    }
    c.r[v0].d[0] &= 255u;
    g.cycles(4);
    co_return c.r[v0].d[0];
}
// FUN_0028C030: FUN_0028BF00(devuelto, a0). FUN_0028C090: FUN_0028BF00(a0, devuelto). FUN_0028C250: FUN_0028C0F0(devuelto, a0).
constexpr auto query_20_then_0028BF00 = query_method_20_then_call<0x0028BF00u, true, 0x0028C050u, 0x0028C064u>;
constexpr auto query_20_then_0028BF00_swapped = query_method_20_then_call<0x0028BF00u, false, 0x0028C0B0u, 0x0028C0C4u>;
constexpr auto query_20_then_0028C0F0 = query_method_20_then_call<0x0028C0F0u, true, 0x0028C270u, 0x0028C284u>;

}  // namespace

// Lote 17 (2026-12-14, pc1).
namespace {

// Reenvios de la misma plantilla que las consultas del lote 16. FUN_0028C2B0: FUN_0028C0F0(a0, devuelto). FUN_0028C660:
// FUN_0028C540(a0, devuelto).
constexpr auto query_20_then_0028C0F0_swapped = query_method_20_then_call<0x0028C0F0u, false, 0x0028C2D0u, 0x0028C2E4u>;
constexpr auto query_20_then_0028C540 = query_method_20_then_call<0x0028C540u, false, 0x0028C680u, 0x0028C694u>;

// FUN_0028D970: llama a FUN_0028D730(a0, a1 = i, f12 = 1.0) para i de 0 a 13.
Task call_0028D730_for_14_indices(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    std::uint64_t index = 0u;
    g.cycles(6);
    bool again = true;
    while (again) {
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x3F800000u);  // 1.0
        c.r[a0].d[0] = self;
        c.f[12] = c.r[v0].w[0];
        g.cycles(5);
        c.r[a1].d[0] = index;
        co_await g.invoke(0x0028D730u, 0x0028D99Cu);
        set32(c.r[v1], static_cast<std::uint32_t>(index) + 1u);
        index = c.r[v1].d[0] & 65535u;
        c.r[v1].d[0] = static_cast<std::int64_t>(index) < 14 ? 1u : 0u;
        g.cycles(5);
        again = c.r[v1].d[0] != 0u;
        if (again) co_await g.loop(0x0028D988u);
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_00292CA0: sobre el objeto a0+16224, FUN_002B3C50 (a1 = 4); FUN_002B4580 con f12 = 100.0 si devolvio algo, con 0 si no.
Task set_002B4580_by_002B3C50(Guest &g) {
    Cpu &c = *g.c;
    set32(c.r[a1], 4u);
    const std::uint32_t member = static_cast<std::uint32_t>(g.arg(0)) + 16224u;
    g.cycles(7);
    set32(c.r[a0], member);
    co_await g.invoke(0x002B3C50u, 0x00292CBCu);
    g.cycles(2);
    if (c.r[v0].d[0] != 0u) {
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x42C80000u);  // 100.0
        c.f[12] = c.r[v0].w[0];
        g.cycles(4);
        set32(c.r[a0], member);
        co_await g.invoke(0x002B4580u, 0x00292CD4u);
        g.cycles(2);
    } else {
        c.f[12] = 0u;
        g.cycles(3);
        set32(c.r[a0], member);
        co_await g.invoke(0x002B4580u, 0x00292CE8u);
        g.cycles(1);
    }
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_00293E80 (F-0145): deja +40, +36 y el byte +32 en 0 y escala_tiempo en 1.0, llama a FUN_0029E440 (a1 = 8, a2 = 2816,
// a3 = 0), pone el byte +16984 en 0 y llama a FUN_00293EE0.
Task fighter_enter_vanish_0B00_00293E80(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t fighter = static_cast<std::uint32_t>(self);
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x3F800000u);  // 1.0
    set32(c.r[a2], 2816u);
    set32(c.r[a1], 8u);
    g.write32(fighter + 40u, 0u);
    g.write32(fighter + 36u, 0u);
    g.write8(fighter + 32u, 0u);
    g.write32(fighter + luchador::escala_tiempo, c.r[v0].w[0]);
    c.r[v0].d[0] = 0u;
    c.r[a3].d[0] = 0u;
    g.cycles(15);
    co_await g.invoke(0x0029E440u, 0x00293EBCu);
    c.r[a0].d[0] = self;
    g.cycles(3);
    g.write8(fighter + 16984u, 0u);
    co_await g.invoke(0x00293EE0u, 0x00293EC8u);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_0029F790: FUN_001453D0 llena un objeto de pila (sp+40) con los nodos de a0 y a1; el metodo +8 de ese objeto (tabla
// en +4) devuelve un decimal en f0, que pasa en f12 al metodo +12 de la tabla apuntada por a0+16828, con a0 = a0+16824.
Task pass_node_value_to_member_16824(Guest &g) {
    Cpu &c = *g.c;
    set32(c.r[a2], g.read32(c.r[a1].w[0] + luchador::puntero_nodo));
    const std::uint32_t fighter = c.r[a0].w[0];
    set32(c.r[a1], g.read32(fighter + luchador::puntero_nodo));
    g.cycles(8);
    set32(c.r[a0], c.r[sp].w[0] + 40u);
    co_await g.invoke(0x001453D0u, 0x0029F7B0u);
    set32(c.r[a0], c.r[sp].w[0] + 40u);
    const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + 4u) + 8u);
    g.cycles(5);
    co_await g.invoke(method, 0x0029F7C4u);
    const std::uint32_t target = g.read32(g.read32(fighter + 16828u) + 12u);
    c.f[12] = c.f[0];
    g.cycles(5);
    set32(c.r[a0], fighter + 16824u);
    co_await g.invoke(target, 0x0029F7D8u);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_002A6660: toma el objeto +16620 de a0; si existe y su metodo +200 (tabla en +56) devuelve algo, copia las tres mitades
// de a1 a lo devuelto +188, +190 y +192.
Task copy_three_halves_to_method_200_result_002A6660(Guest &g) {
    Cpu &c = *g.c;
    set32(c.r[a0], g.read32(c.r[a0].w[0] + 16620u));
    g.cycles(6);
    const bool present = c.r[a0].d[0] != 0u;
    const std::uint32_t source = c.r[a1].w[0];
    if (present) {
        const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + 56u) + 200u);
        g.cycles(4);
        co_await g.invoke(method, 0x002A6688u);
        g.cycles(2);
        if (c.r[v0].d[0] != 0u) {
            c.r[a1].d[0] = g.read16(source);
            c.r[a0].d[0] = g.read16(source + 2u);
            c.r[v1].d[0] = g.read16(source + 4u);
            g.write16(c.r[v0].w[0] + 188u, static_cast<std::uint16_t>(c.r[a1].w[0]));
            g.write16(c.r[v0].w[0] + 190u, static_cast<std::uint16_t>(c.r[a0].w[0]));
            g.write16(c.r[v0].w[0] + 192u, static_cast<std::uint16_t>(c.r[v1].w[0]));
            g.cycles(6);
        }
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_002B1C00: FUN_00135C90, FUN_0013B240 con a1 = la mitad +76 de a0, y FUN_0013B880 con lo devuelto, el a1 recibido y el
// f12 recibido.
Task call_0013B880_with_element_76(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = c.r[a0].w[0];
    const std::uint64_t argument = g.arg(1);
    const std::uint32_t amount = c.f[12];
    g.cycles(9);
    co_await g.invoke(0x00135C90u, 0x002B1C24u);
    c.r[a1].d[0] = g.read16(object + 76u);
    g.cycles(3);
    c.r[a0].d[0] = c.r[v0].d[0];
    co_await g.invoke(0x0013B240u, 0x002B1C30u);
    c.r[a1].d[0] = argument;
    c.r[a0].d[0] = c.r[v0].d[0];
    g.cycles(4);
    c.f[12] = amount;
    co_await g.invoke(0x0013B880u, 0x002B1C40u);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_003BC870: pone en 0 las palabras +0..+12 de a0, llama a FUN_003C28D0 con a0 = la mitad +1078 de a1, y guarda lo
// devuelto en +0, a1 en +4 y 0 en +8, +12 y +16.
Task construct_from_half_1078_003BC870(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = c.r[a0].w[0];
    g.write32(object, 0u);
    g.write32(object + 4u, 0u);
    g.write32(object + 12u, 0u);
    g.write32(object + 8u, 0u);
    c.r[a0].d[0] = g.read16(c.r[a1].w[0] + 1078u);
    g.cycles(12);
    const std::uint32_t source = c.r[a1].w[0];
    co_await g.invoke(0x003C28D0u, 0x003BC8A0u);
    g.write32(object, c.r[v0].w[0]);
    g.write32(object + 4u, source);
    g.write32(object + 16u, 0u);
    g.write32(object + 8u, 0u);
    g.write32(object + 12u, 0u);
    g.cycles(10);
    co_return c.r[v0].d[0];
}

// Tres actualizaciones en el aire (F-0142): si FUN_002989C0 devuelve algo, FUN_00297840 y FUN_00288D30 sobre la camara de la
// pelea con f12 y f13 de constantes que estan justo debajo de 0x00470000; dos de ellas ponen ademas el byte +16984 en 0.
template <std::uint32_t First, std::uint32_t Second, bool Clears, std::uint32_t QueryBack, std::uint32_t LoopAt,
          std::uint32_t StepBack, std::uint32_t CameraBack>
Task airborne_update_with_camera(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    g.cycles(5);
    co_await g.invoke(0x002989C0u, QueryBack);
    g.cycles(2);
    if (c.r[v0].d[0] != 0u) {
        g.cycles(2);
        c.r[a0].d[0] = self;
        co_await g.invoke(0x00297840u, StepBack);
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x00470000u);
        set32(c.r[v1], g.read32(c.r[gp].w[0] - 28968u));
        c.f[12] = g.read32(c.r[v0].w[0] - First);
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x00470000u);
        c.f[13] = g.read32(c.r[v0].w[0] - Second);
        g.cycles(7);
        set32(c.r[a0], c.r[v1].w[0] + combate::camara_pelea);
        co_await g.invoke(0x00288D30u, CameraBack);
        g.cycles(2);
        if constexpr (Clears) g.write8(static_cast<std::uint32_t>(self) + 16984u, 0u);
        co_await g.loop(LoopAt);
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}
// FUN_00298500, FUN_00298560 y FUN_002987C0.
constexpr auto fighter_update_airborne_0409_00298500 =
    airborne_update_with_camera<2096u, 2088u, true, 0x00298514u, 0x0029851Cu, 0x0029852Cu, 0x00298548u>;
constexpr auto fighter_update_airborne_0408_00298560 =
    airborne_update_with_camera<2112u, 2104u, true, 0x00298574u, 0x0029857Cu, 0x0029858Cu, 0x002985A8u>;
constexpr auto fighter_update_airborne_0405_002987C0 =
    airborne_update_with_camera<2144u, 2136u, false, 0x002987D4u, 0x002987DCu, 0x002987ECu, 0x00298808u>;

// Metodo Method (de la tabla cuyo puntero esta en +468 de a0), llamado sobre a0+192, una vez por cada uno de tres campos de a0, en el orden dado.
template <std::uint32_t Method, std::uint32_t X, std::uint32_t Y, std::uint32_t Z, std::uint32_t BackX, std::uint32_t BackY,
          std::uint32_t BackZ>
Task call_member_192_method_on_three_fields(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = static_cast<std::uint32_t>(g.arg(0));
    std::uint32_t method = g.read32(g.read32(object + 468u) + Method);
    set32(c.r[a0], object + 192u);
    g.cycles(9);
    set32(c.r[a1], object + X);
    co_await g.invoke(method, BackX);
    method = g.read32(g.read32(object + 468u) + Method);
    set32(c.r[a0], object + 192u);
    g.cycles(5);
    set32(c.r[a1], object + Y);
    co_await g.invoke(method, BackY);
    method = g.read32(g.read32(object + 468u) + Method);
    set32(c.r[a0], object + 192u);
    g.cycles(5);
    set32(c.r[a1], object + Z);
    co_await g.invoke(method, BackZ);
    g.cycles(4);
    co_return c.r[v0].d[0];
}
// FUN_002A7C70: metodo +168 con +16688, +16752 y +16640. FUN_002A7CD0: metodo +164 con +16640, +16688 y +16752.
constexpr auto call_member_192_method_168_002A7C70 =
    call_member_192_method_on_three_fields<168u, 16688u, 16752u, 16640u, 0x002A7C94u, 0x002A7CA8u, 0x002A7CBCu>;
constexpr auto call_member_192_method_164 =
    call_member_192_method_on_three_fields<164u, 16640u, 16688u, 16752u, 0x002A7CF4u, 0x002A7D08u, 0x002A7D1Cu>;

// FUN_002B35F0: FUN_002B16B0, tablas 0x004CB8C0 en +56, 0x004CB8C8 en +20 y 0x004CB8D4 en +36, mitad +76 = 0xFFFF y
// FUN_0028FBD0 sobre a0+80; devuelve a0.
Task construct_with_member_80(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t object = static_cast<std::uint32_t>(self);
    g.cycles(5);
    co_await g.invoke(0x002B16B0u, 0x002B3604u);
    c.r[v1].sd[0] = static_cast<std::int32_t>(0x004D0000u);
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x004D0000u);
    set32(c.r[v1], c.r[v1].w[0] - 18240u);
    set32(c.r[v0], c.r[v0].w[0] - 18232u);
    g.write32(object + 56u, c.r[v1].w[0]);
    set32(c.r[a0], object + 80u);
    c.r[v1].sd[0] = static_cast<std::int32_t>(0x004D0000u);
    g.write32(object + 20u, c.r[v0].w[0]);
    set32(c.r[v1], c.r[v1].w[0] - 18220u);
    c.r[v0].d[0] = 65535u;
    g.write32(object + 36u, c.r[v1].w[0]);
    g.cycles(13);
    g.write16(object + 76u, static_cast<std::uint16_t>(c.r[v0].w[0]));
    co_await g.invoke(0x0028FBD0u, 0x002B3638u);
    c.r[v0].d[0] = self;
    g.cycles(5);
    co_return self;
}

}  // namespace

// Lote 18 (2026-12-14, pc1). 001D8620 quedo en la traduccion automatica (tabla de saltos).
namespace {

// FUN_00292D20: si la media con signo en +0 no es -1, FUN_0011D2A0 con f12 = el decimal +4 y f13 = la constante de 0x00470130,
// divide lo devuelto por esa constante y sigue por la salida comun (punto de 0x00292D3C).
Task call_0011D2A0_unless_minus_one(Guest &g) {
    Cpu &c = *g.c;
    c.r[v1].sd[0] = static_cast<std::int16_t>(g.read16(c.r[a0].w[0]));
    c.f[0] = 0u;
    set32(c.r[v0], 0u - 1u);
    g.cycles(7);
    if (c.r[v1].d[0] != c.r[v0].d[0]) {
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x00470000u);
        const std::uint32_t divisor = g.read32(c.r[v0].w[0] + 304u);
        c.f[12] = g.read32(c.r[a0].w[0] + 4u);
        g.cycles(5);
        c.f[13] = divisor;
        co_await g.invoke(0x0011D2A0u, 0x00292D58u);
        c.f[0] = fp::ee::div(c.fcr31, c.f[0], divisor);
        g.cycles(7);
        co_await g.loop(0x00292D3Cu);
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_002A6AA0 (F-0142): FUN_00155F30 sobre a0+192, byte +1760 en 1 y +1761 en 0; si la accion es 512, ademas FUN_0029F3F0
// con f12 = 1.0.
Task fighter_play_motion_002A6AA0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t fighter = static_cast<std::uint32_t>(self);
    g.cycles(6);
    set32(c.r[a0], fighter + 192u);
    co_await g.invoke(0x00155F30u, 0x002A6AB8u);
    set32(c.r[a0], 1u);
    set32(c.r[v1], 512u);
    g.write8(fighter + 1760u, static_cast<std::uint8_t>(c.r[a0].w[0]));
    g.write8(fighter + 1761u, 0u);
    c.r[a0].d[0] = g.read16(fighter + luchador::accion);
    g.cycles(7);
    if (c.r[a0].d[0] == c.r[v1].d[0]) {
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x3F800000u);  // 1.0
        c.f[12] = c.r[v0].w[0];
        g.cycles(4);
        c.r[a0].d[0] = self;
        co_await g.invoke(0x0029F3F0u, 0x002A6AECu);
        g.cycles(2);
        co_await g.loop(0x002A6AD4u);
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_002A94F0: arma en la pila dos vectores (0,0,0,1), en sp+32 y sp+48, llama a FUN_00329B50(a0, sp+48, sp+32) y deja la
// tabla 0x004BD7B0 en a0+32; devuelve a0.
Task construct_with_two_unit_vectors_002A94F0(Guest &g) {
    Cpu &c = *g.c;
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x3F800000u);  // 1.0
    set32(c.r[a1], c.r[sp].w[0] + 48u);
    set32(c.r[a2], c.r[sp].w[0] + 32u);
    const std::uint64_t self = g.arg(0);
    const std::uint32_t stack = c.r[sp].w[0];
    g.write32(stack + 44u, c.r[v0].w[0]);
    g.write32(stack + 60u, c.r[v0].w[0]);
    for (std::uint32_t offset : {32u, 36u, 40u, 48u, 52u}) g.write32(stack + offset, 0u);
    g.cycles(16);
    g.write32(stack + 56u, 0u);
    co_await g.invoke(0x00329B50u, 0x002A9530u);
    c.r[v1].sd[0] = static_cast<std::int32_t>(0x004C0000u);
    c.r[v0].d[0] = self;
    set32(c.r[v1], c.r[v1].w[0] - 10320u);
    g.write32(static_cast<std::uint32_t>(self) + 32u, c.r[v1].w[0]);
    g.cycles(8);
    co_return self;
}

// FUN_002AAD90 y FUN_002AADF0: con el control bloqueado devuelven 0; si no, FUN_002A9910 con t0 = la media +14 de la entrada
// (a1 & 0xFFFF) de la tabla de 24 bytes en 0x00512E80, a3 = t1 = 0, y a2/t2 = 1/0 (AAD90) o 0/1 (AADF0).
template <std::uint32_t Second, std::uint32_t Sixth, std::uint32_t Back> Task call_002A9910_with_table_entry(Guest &g) {
    Cpu &c = *g.c;
    set32(c.r[v0], g.read32(c.r[gp].w[0] - 28968u));
    c.r[v0].d[0] = g.read8(c.r[v0].w[0] + combate::control_bloqueado);
    g.cycles(6);
    if (c.r[v0].d[0] != 0u) {
        g.cycles(2);
        c.r[v0].d[0] = 0u;
    } else {
        const std::uint32_t index = c.r[a1].w[0] & 0xFFFFu;
        set32(c.r[v1], index * 24u);
        set32(c.r[v0], 0x00510000u + 11904u + c.r[v1].w[0]);
        c.r[t0].d[0] = g.read16(c.r[v0].w[0] + 14u);
        set32(c.r[a2], Second);
        c.r[a3].d[0] = 0u;
        c.r[t1].d[0] = 0u;
        g.cycles(13);
        set32(c.r[t2], Sixth);
        co_await g.invoke(0x002A9910u, Back);
    }
    g.cycles(3);
    co_return c.r[v0].d[0];
}
constexpr auto call_002A9910_first_form = call_002A9910_with_table_entry<1u, 0u, 0x002AADE4u>;
constexpr auto call_002A9910_second_form = call_002A9910_with_table_entry<0u, 1u, 0x002AAE44u>;

// FUN_002B1C60: FUN_002AADF0(FUN_002B15F0(a0), media +76); si devuelve algo, 1. Si no, lo mismo con FUN_002AAD90: 2 o 0.
Task try_002AADF0_then_002AAD90(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t object = static_cast<std::uint32_t>(self);
    g.cycles(5);
    co_await g.invoke(0x002B15F0u, 0x002B1C74u);
    c.r[a1].d[0] = g.read16(object + 76u);
    g.cycles(3);
    c.r[a0].d[0] = c.r[v0].d[0];
    co_await g.invoke(0x002AADF0u, 0x002B1C80u);
    g.cycles(2);
    if (c.r[v0].d[0] != 0u) {
        g.cycles(2);
        set32(c.r[v0], 1u);
    } else {
        g.cycles(2);
        c.r[a0].d[0] = self;
        co_await g.invoke(0x002B15F0u, 0x002B1C98u);
        c.r[a1].d[0] = g.read16(object + 76u);
        g.cycles(3);
        c.r[a0].d[0] = c.r[v0].d[0];
        co_await g.invoke(0x002AAD90u, 0x002B1CA4u);
        set32(c.r[v1], 2u);
        if (c.r[v0].d[0] == 0u) c.r[v1].d[0] = 0u;
        c.r[v0].d[0] = c.r[v1].d[0];
        g.cycles(3);
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_002B1FC0: FUN_002B15F0 y FUN_002A96D0 con lo devuelto, a1 = la media +76 y t0 = la media +8 de su entrada en la tabla de
// 0x00512E80; devuelve 0.
Task call_002A96D0_with_table_entry(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t id = g.read16(c.r[a0].w[0] + 76u);
    g.cycles(5);
    co_await g.invoke(0x002B15F0u, 0x002B1FD4u);
    c.r[a0].d[0] = c.r[v0].d[0];
    c.r[a1].d[0] = id;
    set32(c.r[v1], id * 24u);
    c.r[a2].d[0] = 0u;
    c.r[a3].d[0] = 0u;
    set32(c.r[v0], 0x00510000u + 11904u + c.r[v1].w[0]);
    c.r[t0].d[0] = g.read16(c.r[v0].w[0] + 8u);
    g.cycles(14);
    c.r[t1].d[0] = 0u;
    co_await g.invoke(0x002A96D0u, 0x002B200Cu);
    c.r[v0].d[0] = 0u;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// Entradas al estado tumbado (F-0142): FUN_0029E440(a1 = 6, a2 = Message, a3 = 0), FUN_002A6AA0 con el movimiento Motion, y en
// el luchador deja en 0 los bytes +1760, +16928 y +16984 y en 1 los +17104 y +17105.
template <std::uint32_t Message, std::uint32_t Motion, std::uint32_t FirstBack, std::uint32_t SecondBack>
Task fighter_enter_lying(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t fighter = static_cast<std::uint32_t>(self);
    c.r[v0].d[0] = 0u;
    set32(c.r[a2], Message);
    c.r[a3].d[0] = 0u;
    g.cycles(10);
    set32(c.r[a1], 6u);
    co_await g.invoke(0x0029E440u, FirstBack);
    c.f[12] = 0u;
    c.r[a0].d[0] = self;
    set32(c.r[a1], Motion);
    g.cycles(5);
    set32(c.r[a2], 1u);
    co_await g.invoke(0x002A6AA0u, SecondBack);
    g.write8(fighter + 1760u, 0u);
    set32(c.r[v1], 1u);
    g.write8(fighter + 16928u, 0u);
    g.write8(fighter + 17104u, static_cast<std::uint8_t>(c.r[v1].w[0]));
    g.write8(fighter + 17105u, static_cast<std::uint8_t>(c.r[v1].w[0]));
    g.write8(fighter + 16984u, 0u);
    g.cycles(10);
    co_return c.r[v0].d[0];
}
// FUN_002973B0 y FUN_00297420.
constexpr auto fighter_enter_lying_0601_002973B0 = fighter_enter_lying<1537u, 1120u, 0x002973D8u, 0x002973ECu>;
constexpr auto fighter_enter_lying_0600_00297420 = fighter_enter_lying<1536u, 1110u, 0x00297448u, 0x0029745Cu>;

// FUN_0029E310 (F-0142): FUN_0029E440(a1 = 8, a2 = 4, a3 = 0), movimiento 2120 con f12 = 5.0 y los bytes +17216, +17217,
// +17296 y +17297 en 1.
Task fighter_enter_action_0004_0029E310(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t fighter = static_cast<std::uint32_t>(self);
    c.r[v0].d[0] = 0u;
    set32(c.r[a2], 4u);
    c.r[a3].d[0] = 0u;
    g.cycles(10);
    set32(c.r[a1], 8u);
    co_await g.invoke(0x0029E440u, 0x0029E338u);
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x40A00000u);  // 5.0
    c.r[a0].d[0] = self;
    c.f[12] = c.r[v0].w[0];
    set32(c.r[a1], 2120u);
    g.cycles(6);
    set32(c.r[a2], 1u);
    co_await g.invoke(0x002A6AA0u, 0x0029E350u);
    set32(c.r[v1], 1u);
    for (std::uint32_t offset : {17216u, 17296u, 17217u, 17297u}) g.write8(fighter + offset, static_cast<std::uint8_t>(c.r[v1].w[0]));
    g.cycles(9);
    co_return c.r[v0].d[0];
}

// FUN_002A6150: si el decimal +16932 es negativo lo pone en 0 y sigue (punto de 0x002A6170); llama a FUN_002A61C0 y
// multiplica vel_x y vel_z por la constante de 0x0046F930.
Task scale_horizontal_velocity_after_002A61C0(Guest &g) {
    Cpu &c = *g.c;
    c.f[0] = 0u;
    const std::uint32_t remaining = g.read32(c.r[a0].w[0] + 16932u);
    fpu_compare(c, fp::key(remaining) < fp::key(c.f[0]));
    g.cycles(8);
    const std::uint64_t self = g.arg(0);
    const std::uint32_t fighter = static_cast<std::uint32_t>(self);
    if ((c.fcr31 & kFpuCondition) != 0) {
        g.cycles(2);
        g.write32(fighter + 16932u, c.f[0]);
        co_await g.loop(0x002A6170u);
    }
    g.cycles(2);
    c.r[a0].d[0] = self;
    co_await g.invoke(0x002A61C0u, 0x002A6178u);
    c.r[v1].sd[0] = static_cast<std::int32_t>(0x00470000u);
    const std::uint32_t factor = g.read32(c.r[v1].w[0] - 1744u);
    c.f[0] = g.read32(fighter + luchador::vel_x);
    c.f[0] = fp::ee::mul(c.fcr31, c.f[0], factor);
    g.write32(fighter + luchador::vel_x, c.f[0]);
    c.f[0] = g.read32(fighter + luchador::vel_z);
    c.f[0] = fp::ee::mul(c.fcr31, c.f[0], factor);
    g.cycles(9);
    g.write32(fighter + luchador::vel_z, c.f[0]);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_002B1600: suelta el objeto de a0+60 (pone en 0 su +16620 y el puntero) y, si el estado +48 es 2 o 3, llama a
// FUN_00136940 y sigue por la salida comun (punto de 0x002B1644).
Task release_member_60_and_maybe_00136940(Guest &g) {
    Cpu &c = *g.c;
    set32(c.r[v1], g.read32(c.r[a0].w[0] + 60u));
    g.cycles(5);
    if (c.r[v1].d[0] != 0u) {
        g.write32(c.r[v1].w[0] + 16620u, 0u);
        g.write32(c.r[a0].w[0] + 60u, 0u);
        g.cycles(2);
    }
    set32(c.r[a1], g.read32(c.r[a0].w[0] + 48u));
    set32(c.r[v1], 2u);
    g.cycles(4);
    const bool is_two = c.r[a1].d[0] == c.r[v1].d[0];
    c.r[a2].d[0] = 1u;
    if (!is_two) {
        set32(c.r[v1], 3u);
        g.cycles(3);
        if (c.r[a1].d[0] != c.r[v1].d[0]) {
            c.r[a2].d[0] = 0u;
            g.cycles(1);
        }
    }
    g.cycles(2);
    if (c.r[a2].d[0] != 0u) {
        g.cycles(2);
        co_await g.invoke(0x00136940u, 0x002B1654u);
        g.cycles(2);
        co_await g.loop(0x002B1644u);
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_0028FCF0: metodo +128 (tabla en a0+56) con a1 = a3, a2 = a1 y a3 = la palabra +120 del combate; si devuelve un objeto,
// le llama su metodo +96 (tabla en +144) con a1 = el a2 recibido. Devuelve el objeto.
Task create_through_method_128_and_init(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t parameter = g.arg(2);
    std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + 56u) + 128u);
    c.r[a2].d[0] = c.r[a1].d[0];
    set32(c.r[v0], g.read32(c.r[gp].w[0] - 28968u));
    c.r[a1].d[0] = c.r[a3].d[0];
    g.cycles(12);
    set32(c.r[a3], g.read32(c.r[v0].w[0] + 120u));
    co_await g.invoke(method, 0x0028FD20u);
    const std::uint64_t created = c.r[v0].d[0];
    g.cycles(3);
    if (created != 0u) {
        const std::uint32_t table = g.read32(static_cast<std::uint32_t>(created) + 144u);
        c.r[a1].d[0] = parameter;
        method = g.read32(table + 96u);
        g.cycles(5);
        c.r[a0].d[0] = created;
        co_await g.invoke(method, 0x0028FD40u);
    }
    c.r[v0].d[0] = created;
    g.cycles(6);
    co_return created;
}

// FUN_002920D0: destructor: con a0 no nulo, tabla 0x004CB3B0 en +16, FUN_00101F90(puntero +0, 0x001C5E60), puntero en 0 y,
// si a1 (16 bits con signo) es mayor que 0, FUN_00100400. Devuelve a0.
Task destroy_object_with_array_at_0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t object = static_cast<std::uint32_t>(self);
    g.cycles(7);
    const std::uint64_t release = g.arg(1);
    if (self != 0u) {
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x004D0000u);
        c.r[a1].sd[0] = static_cast<std::int32_t>(0x001C0000u);
        set32(c.r[v0], c.r[v0].w[0] - 19536u);
        g.write32(object + 16u, c.r[v0].w[0]);
        set32(c.r[a0], g.read32(object));
        g.cycles(7);
        set32(c.r[a1], c.r[a1].w[0] + 24160u);
        co_await g.invoke(0x00101F90u, 0x00292108u);
        c.r[v0].d[0] = release << 48;
        c.r[v0].d[0] = static_cast<std::uint64_t>(c.r[v0].sd[0] >> 48);
        g.cycles(4);
        const bool keep = c.r[v0].sd[0] <= 0;
        g.write32(object, 0u);
        if (!keep) {
            g.cycles(2);
            c.r[a0].d[0] = self;
            co_await g.invoke(0x00100400u, 0x00292120u);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return self;
}

// Dos actualizaciones en el aire (F-0142): si FUN_002989C0 devuelve algo, Step y FUN_00288D30 sobre la camara de la pelea; si
// no, FUN_002985C0 con a1 = Message y a2 = Second.
template <std::uint32_t Step, std::uint32_t First, std::uint32_t SecondOffset, std::uint32_t Message, std::uint32_t Second,
          std::uint32_t QueryBack, std::uint32_t StepBack, std::uint32_t CameraBack, std::uint32_t ElseBack>
Task airborne_update_or_002985C0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    g.cycles(5);
    co_await g.invoke(0x002989C0u, QueryBack);
    g.cycles(2);
    if (c.r[v0].d[0] != 0u) {
        g.cycles(2);
        c.r[a0].d[0] = self;
        co_await g.invoke(Step, StepBack);
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x00470000u);
        set32(c.r[v1], g.read32(c.r[gp].w[0] - 28968u));
        c.f[12] = g.read32(c.r[v0].w[0] - First);
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x00470000u);
        c.f[13] = g.read32(c.r[v0].w[0] - SecondOffset);
        g.cycles(7);
        set32(c.r[a0], c.r[v1].w[0] + combate::camara_pelea);
        co_await g.invoke(0x00288D30u, CameraBack);
        g.cycles(2);
    } else {
        c.r[a0].d[0] = self;
        set32(c.r[a1], Message);
        g.cycles(4);
        set32(c.r[a2], Second);
        co_await g.invoke(0x002985C0u, ElseBack);
        g.cycles(1);
    }
    g.cycles(3);
    co_return c.r[v0].d[0];
}
// FUN_00298750 y FUN_00298870.
constexpr auto fighter_update_airborne_0407_00298750 =
    airborne_update_or_002985C0<0x00297840u, 2128u, 2120u, 1031u, 1271u, 0x00298764u, 0x00298774u, 0x00298790u, 0x002987A8u>;
constexpr auto fighter_update_airborne_0402_00298870 =
    airborne_update_or_002985C0<0x00297640u, 2160u, 2152u, 1026u, 1061u, 0x00298884u, 0x00298894u, 0x002988B0u, 0x002988C8u>;

}  // namespace
// Lote 19 (2026-12-14, pc1).
namespace {

// FUN_002AAE50 y las otras 9 de su forma: si combate+control_bloqueado es 0, llama a get_pads_00135C90, pasa lo devuelto y los
// 16 bits bajos de a0 a Second y prueba esos bits contra la media en 0x00510000+Offset+24*a0. Devuelve 0 o 1.
template <std::uint32_t Second, std::uint32_t Offset, std::uint32_t PadsBack, std::uint32_t SecondBack>
Task pad_table_bit_test(Guest &g) {
    Cpu &c = *g.c;
    set32(c.r[v0], g.read32(c.r[gp].w[0] - 28968u));
    c.r[v0].d[0] = g.read8(c.r[v0].w[0] + combate::control_bloqueado);
    g.cycles(7);
    const std::uint64_t self = g.arg(0);
    if (c.r[v0].d[0] != 0u) {
        g.cycles(2);
        c.r[v0].d[0] = 0u;
    } else {
        g.cycles(2);
        co_await g.invoke(0x00135C90u, PadsBack);
        c.r[a1].d[0] = self << 48;
        c.r[a0].d[0] = c.r[v0].d[0];
        g.cycles(4);
        c.r[a1].d[0] = static_cast<std::uint64_t>(c.r[a1].sd[0] >> 48);
        co_await g.invoke(Second, SecondBack);
        c.r[a0].d[0] = self & 0xFFFFu;
        c.r[a1].d[0] = c.r[v0].d[0] & 0xFFFFu;
        set32(c.r[v1], c.r[a0].w[0] << 1);
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x00510000u);
        set32(c.r[v1], c.r[v1].w[0] + c.r[a0].w[0]);
        set32(c.r[v0], c.r[v0].w[0] + Offset);
        set32(c.r[v1], c.r[v1].w[0] << 3);
        set32(c.r[v0], c.r[v0].w[0] + c.r[v1].w[0]);
        c.r[v0].d[0] = g.read16(c.r[v0].w[0]);
        c.r[v0].d[0] = c.r[v0].d[0] & c.r[a1].d[0];
        c.r[v0].d[0] = 0u < c.r[v0].d[0] ? 1u : 0u;
        g.cycles(11);
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}
constexpr auto pad_table_bit_002AAE50 = pad_table_bit_test<0x0013B180u, 11916u, 0x002AAE7Cu, 0x002AAE8Cu>;
constexpr auto pad_table_bit_002AAED0 = pad_table_bit_test<0x0013B180u, 11914u, 0x002AAEFCu, 0x002AAF0Cu>;
constexpr auto pad_table_bit_002ABEC0 = pad_table_bit_test<0x0013B1E0u, 11918u, 0x002ABEECu, 0x002ABEFCu>;
constexpr auto pad_table_bit_002ABF40 = pad_table_bit_test<0x0013B1E0u, 11910u, 0x002ABF6Cu, 0x002ABF7Cu>;
constexpr auto pad_table_bit_002ABFC0 = pad_table_bit_test<0x0013B1E0u, 11908u, 0x002ABFECu, 0x002ABFFCu>;
constexpr auto pad_table_bit_002AC040 = pad_table_bit_test<0x0013B1E0u, 11906u, 0x002AC06Cu, 0x002AC07Cu>;
constexpr auto pad_table_bit_002AC0C0 = pad_table_bit_test<0x0013B180u, 11912u, 0x002AC0ECu, 0x002AC0FCu>;
constexpr auto pad_table_bit_002AC140 = pad_table_bit_test<0x0013B180u, 11918u, 0x002AC16Cu, 0x002AC17Cu>;
constexpr auto pad_table_bit_002AC1C0 = pad_table_bit_test<0x0013B180u, 11910u, 0x002AC1ECu, 0x002AC1FCu>;
constexpr auto pad_table_bit_002AC240 = pad_table_bit_test<0x0013B180u, 11908u, 0x002AC26Cu, 0x002AC27Cu>;

// FUN_002988E0 y FUN_00298950: la plantilla de 002985C0.
constexpr auto fighter_update_airborne_0401_002988E0 =
    airborne_update_or_002985C0<0x00297840u, 2176u, 2168u, 1025u, 1051u, 0x002988F4u, 0x00298904u, 0x00298920u, 0x00298938u>;
constexpr auto fighter_update_airborne_0400_00298950 =
    airborne_update_or_002985C0<0x00297840u, 2192u, 2184u, 1024u, 1041u, 0x00298964u, 0x00298974u, 0x00298990u, 0x002989A8u>;

// FUN_0028FD60 y FUN_0028FDD0: como 0028FCF0, con t0 = a3 de entrada, a1 = a2 y a2 = 0; despues el metodo MethodAfter.
template <std::uint32_t MethodAfter, std::uint32_t CreateBack, std::uint32_t InitBack>
Task create_through_method_128_t0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t parameter = g.arg(1);
    c.r[t0].d[0] = c.r[a3].d[0];
    set32(c.r[v0], g.read32(c.r[gp].w[0] - 28968u));
    c.r[a1].d[0] = c.r[a2].d[0];
    std::uint32_t method = g.read32(c.r[a0].w[0] + 56u);
    set32(c.r[a3], g.read32(c.r[v0].w[0] + 120u));
    method = g.read32(method + 128u);
    g.cycles(13);
    c.r[a2].d[0] = 0u;
    co_await g.invoke(method, CreateBack);
    const std::uint64_t created = c.r[v0].d[0];
    g.cycles(3);
    if (created != 0u) {
        method = g.read32(static_cast<std::uint32_t>(created) + 144u);
        c.r[a1].d[0] = parameter;
        method = g.read32(method + MethodAfter);
        g.cycles(5);
        c.r[a0].d[0] = created;
        co_await g.invoke(method, InitBack);
    }
    c.r[v0].d[0] = created;
    g.cycles(6);
    co_return created;
}
constexpr auto create_through_method_128_0028FD60 = create_through_method_128_t0<100u, 0x0028FD94u, 0x0028FDB4u>;
constexpr auto create_through_method_128_0028FDD0 = create_through_method_128_t0<96u, 0x0028FE04u, 0x0028FE24u>;

// FUN_002954A0, 00295420, 00295370, 002952F0 y 00295270: con +16916 == 0 llama a 0028E700 y 0028E660 con a1 = Value sobre
// +15104, guarda lo devuelto en la variante y suma 1 a +16916; con 1 llama a fighter_update_attack_0200_00296E40.
template <std::uint32_t Value, std::uint32_t FirstBack, std::uint32_t SecondBack, std::uint32_t AttackBack>
Task update_variant_by_step(Guest &g) {
    Cpu &c = *g.c;
    set32(c.r[a1], 1u);
    g.write8(c.r[a0].w[0] + 16294u, static_cast<std::uint8_t>(c.r[a1].w[0]));
    c.r[v1].d[0] = g.read16(c.r[a0].w[0] + 16916u);
    g.cycles(8);
    const std::uint32_t self = static_cast<std::uint32_t>(g.arg(0));
    if (c.r[v1].d[0] != c.r[a1].d[0]) {
        g.cycles(2);
        if (c.r[v1].d[0] != 0u) {
            g.cycles(5);
            co_return c.r[v0].d[0];
        }
        if constexpr (Value == 1u) {
            g.cycles(2);
            set32(c.r[a0], self + 15104u);
        } else {
            set32(c.r[a0], self + 15104u);
            g.cycles(3);
            set32(c.r[a1], Value);
        }
        co_await g.invoke(0x0028E700u, FirstBack);
        set32(c.r[a0], self + 15104u);
        g.cycles(3);
        set32(c.r[a1], Value);
        co_await g.invoke(0x0028E660u, SecondBack);
        g.write16(self + luchador::variante, static_cast<std::uint16_t>(c.r[v0].w[0]));
        c.r[v1].d[0] = g.read16(self + 16916u);
        set32(c.r[v1], c.r[v1].w[0] + 1u);
        g.cycles(5);
        g.write16(self + 16916u, static_cast<std::uint16_t>(c.r[v1].w[0]));
    } else {
        g.cycles(2);
        co_await g.invoke(0x00296E40u, AttackBack);
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}
constexpr auto fighter_update_technique_0801_002954A0 = update_variant_by_step<1u, 0x002954D8u, 0x002954E4u, 0x00295500u>;
constexpr auto fighter_update_technique_0802_00295420 = update_variant_by_step<2u, 0x0029545Cu, 0x00295468u, 0x00295484u>;
constexpr auto fighter_update_technique_0803_00295370 = update_variant_by_step<3u, 0x002953ACu, 0x002953B8u, 0x002953D4u>;
constexpr auto fighter_update_technique_0804_002952F0 = update_variant_by_step<4u, 0x0029532Cu, 0x00295338u, 0x00295354u>;
constexpr auto fighter_update_technique_0805_00295270 = update_variant_by_step<5u, 0x002952ACu, 0x002952B8u, 0x002952D4u>;

// FUN_002B16B0: task_construct_00136ED0 con a1 = 512, despues punteros en +56, +20 y +36 y ceros en +60 y +64..+68.
Task construct_002B16B0(Guest &g) {
    Cpu &c = *g.c;
    set32(c.r[a1], 512u);
    g.cycles(6);
    const std::uint64_t self = g.arg(0);
    const std::uint32_t s = static_cast<std::uint32_t>(self);
    co_await g.invoke(0x00136ED0u, 0x002B16C8u);
    c.r[v1].sd[0] = static_cast<std::int32_t>(0x004D0000u);
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x004D0000u);
    set32(c.r[v1], c.r[v1].w[0] - 18720u);
    set32(c.r[v0], c.r[v0].w[0] - 18712u);
    g.write32(s + 56u, c.r[v1].w[0]);
    c.r[v1].sd[0] = static_cast<std::int32_t>(0x004D0000u);
    g.write32(s + 20u, c.r[v0].w[0]);
    set32(c.r[v1], c.r[v1].w[0] - 18700u);
    c.r[v0].d[0] = self;
    g.write32(s + 36u, c.r[v1].w[0]);
    g.write32(s + 60u, 0u);
    g.write8(s + 64u, 0u);
    g.write8(s + 68u, 0u);
    g.write8(s + 67u, 0u);
    g.write8(s + 66u, 0u);
    g.write8(s + 65u, 0u);
    g.cycles(20);
    co_return c.r[v0].d[0];
}

// FUN_00292760: task_construct_00136ED0 con a1 = 1536, despues punteros en +56, +20 y +36, ceros en +60..+84 y +96, y el
// decimal 0x42C60000 en +88 y +92.
Task construct_00292760(Guest &g) {
    Cpu &c = *g.c;
    set32(c.r[a1], 1536u);
    g.cycles(6);
    const std::uint64_t self = g.arg(0);
    const std::uint32_t s = static_cast<std::uint32_t>(self);
    co_await g.invoke(0x00136ED0u, 0x00292778u);
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x004D0000u);
    c.r[v1].sd[0] = static_cast<std::int32_t>(0x004D0000u);
    set32(c.r[v0], c.r[v0].w[0] - 19632u);
    set32(c.r[v1], c.r[v1].w[0] - 19624u);
    g.write32(s + 56u, c.r[v0].w[0]);
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x004D0000u);
    g.write32(s + 20u, c.r[v1].w[0]);
    set32(c.r[v0], c.r[v0].w[0] - 19612u);
    c.r[v1].sd[0] = static_cast<std::int32_t>(0x42C60000u);
    g.write32(s + 36u, c.r[v0].w[0]);
    g.write32(s + 60u, 0u);
    c.r[v0].d[0] = self;
    g.write8(s + 64u, 0u);
    g.write32(s + 72u, 0u);
    g.write32(s + 76u, 0u);
    g.write32(s + 80u, 0u);
    g.write32(s + 84u, 0u);
    g.write32(s + 88u, c.r[v1].w[0]);
    g.write32(s + 92u, c.r[v1].w[0]);
    g.write32(s + 96u, 0u);
    g.cycles(24);
    co_return c.r[v0].d[0];
}

// FUN_002B1F30: si 00295410 de lo que devuelve control_get_fighter_002B15F0 no es 0 y 002ABBD0(+76) supera la media de
// 0x00470030, llama a 002953F0 sobre ese mismo luchador. Devuelve 0.
Task call_002953F0_over_threshold(Guest &g) {
    Cpu &c = *g.c;
    g.cycles(5);
    const std::uint64_t self = g.arg(0);
    co_await g.invoke(0x002B15F0u, 0x002B1F44u);
    g.cycles(2);
    c.r[a0].d[0] = c.r[v0].d[0];
    co_await g.invoke(0x00295410u, 0x002B1F4Cu);
    g.cycles(2);
    if (c.r[v0].d[0] != 0u) {
        g.cycles(2);
        c.r[a0].d[0] = g.read16(static_cast<std::uint32_t>(self) + 76u);
        co_await g.invoke(0x002ABBD0u, 0x002B1F64u);
        c.r[v1].d[0] = c.r[v0].d[0] & 0xFFFFu;
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x00470000u);
        c.r[v0].d[0] = g.read16(c.r[v0].w[0] + 48u);
        const bool over = c.r[v0].sd[0] < c.r[v1].sd[0];
        g.cycles(6);
        if (over) {
            g.cycles(2);
            c.r[a0].d[0] = self;
            co_await g.invoke(0x002B15F0u, 0x002B1F84u);
            g.cycles(2);
            c.r[a0].d[0] = c.r[v0].d[0];
            co_await g.invoke(0x002953F0u, 0x002B1F8Cu);
            g.cycles(2);
        }
        co_await g.loop(0x002B1F54u);
    }
    g.cycles(2);
    c.r[v0].d[0] = 0u;
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_002B2190: si 00296FA0 de lo que devuelve control_get_fighter_002B15F0 no es 0, devuelve el byte bajo de 002B2CE0 y, si
// es 0, el de 002B2AB0 con a1 = 1. Si no, devuelve 0.
Task call_002B2CE0_or_002B2AB0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    g.cycles(7);
    std::uint64_t result = 0u;
    co_await g.invoke(0x002B15F0u, 0x002B21ACu);
    g.cycles(2);
    c.r[a0].d[0] = c.r[v0].d[0];
    co_await g.invoke(0x00296FA0u, 0x002B21B4u);
    g.cycles(2);
    if (c.r[v0].d[0] != 0u) {
        g.cycles(2);
        c.r[a0].d[0] = self;
        co_await g.invoke(0x002B2CE0u, 0x002B21CCu);
        result = c.r[v0].d[0] & 0xFFu;
        g.cycles(3);
        if (result == 0u) {
            c.r[a0].d[0] = self;
            g.cycles(3);
            set32(c.r[a1], 1u);
            co_await g.invoke(0x002B2AB0u, 0x002B21E4u);
            g.cycles(2);
            result = c.r[v0].d[0] & 0xFFu;
        }
        co_await g.loop(0x002B21BCu);
    }
    g.cycles(2);
    c.r[v0].d[0] = result;
    g.cycles(5);
    co_return result;
}

// FUN_0028D9D0: para i de 0 a 13 guarda i en +7436 + 560*i y llama a 0028D730 con a0 sin cambiar, a1 = i y f12 =
// 1.0.
Task call_0028D730_fourteen_times(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    std::uint64_t index = 0u;
    g.cycles(6);
    bool again;
    do {
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x3F800000u);
        c.r[v1].d[0] = index & 0xFFFFu;
        c.f[12] = c.r[v0].w[0];
        c.r[a0].d[0] = self;
        c.r[a1].d[0] = index;
        set32(c.r[v0], c.r[v1].w[0] << 3);
        set32(c.r[v1], c.r[v0].w[0] - c.r[v1].w[0]);
        set32(c.r[v0], c.r[v1].w[0] << 2);
        set32(c.r[v0], c.r[v1].w[0] + c.r[v0].w[0]);
        set32(c.r[v0], c.r[v0].w[0] << 4);
        set32(c.r[v0], static_cast<std::uint32_t>(self) + c.r[v0].w[0]);
        g.cycles(13);
        g.write16(c.r[v0].w[0] + 7436u, static_cast<std::uint16_t>(index));
        co_await g.invoke(0x0028D730u, 0x0028DA1Cu);
        set32(c.r[v1], static_cast<std::uint32_t>(index) + 1u);
        index = c.r[v1].d[0] & 0xFFFFu;
        c.r[v1].d[0] = static_cast<std::int64_t>(index) < 14 ? 1u : 0u;
        g.cycles(5);
        again = c.r[v1].d[0] != 0u;
        if (again) co_await g.loop(0x0028D9E8u);
    } while (again);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_0029DFB0: si 00152150 (a0+896) devuelve en f0 algo <= f12, llama a 0029DF70 con f12 = el f13 de entrada y devuelve 1.
Task call_0029DF70_when_close(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    set32(c.r[a0], static_cast<std::uint32_t>(self) + 896u);
    std::uint64_t result = 0u;
    const std::uint32_t limit = c.f[12];
    g.cycles(12);
    const std::uint32_t second = c.f[13];
    co_await g.invoke(0x00152150u, 0x0029DFE0u);
    fpu_compare(c, fp::key(c.f[0]) <= fp::key(limit));
    g.cycles(3);
    if ((c.fcr31 & kFpuCondition) != 0) {
        c.r[a0].d[0] = self;
        result = 1u;
        g.cycles(4);
        c.f[12] = second;
        co_await g.invoke(0x0029DF70u, 0x0029E004u);
        g.cycles(2);
        co_await g.loop(0x0029DFECu);
    }
    g.cycles(2);
    c.r[v0].d[0] = result;
    g.cycles(7);
    co_return result;
}

// FUN_0029FBE0: con el puntero de +16632 y su media +48 menor que la de +50, llama a 0034B0B0 y 0034B7B0 y guarda lo que
// devuelve la segunda en +1144.
Task call_0034B7B0_from_record(Guest &g) {
    Cpu &c = *g.c;
    set32(c.r[v1], g.read32(c.r[a0].w[0] + 16632u));
    g.cycles(6);
    const std::uint32_t self = static_cast<std::uint32_t>(g.arg(0));
    if (c.r[v1].d[0] != 0u) {
        c.r[a1].d[0] = g.read16(c.r[v1].w[0] + 48u);
        set32(c.r[a0], c.r[v1].w[0] + 36u);
        c.r[v1].d[0] = g.read16(c.r[v1].w[0] + 50u);
        const bool below = c.r[a1].sd[0] < c.r[v1].sd[0];
        g.cycles(6);
        if (below) {
            g.cycles(2);
            co_await g.invoke(0x0034B0B0u, 0x0029FC18u);
            set32(c.r[v0], g.read32(self + 16632u));
            set32(c.r[a0], self + 1108u);
            set32(c.r[a1], c.r[sp].w[0] + 46u);
            c.r[v0].d[0] = g.read16(c.r[v0].w[0] + 52u);
            g.write16(c.r[sp].w[0] + 46u, static_cast<std::uint16_t>(c.r[v0].w[0]));
            c.r[v0].d[0] = g.read16(self + luchador::id_personaje);
            c.r[v0].d[0] = c.r[v0].d[0] ^ 104u;
            g.cycles(9);
            c.r[a2].d[0] = c.r[v0].d[0] < 1u ? 1u : 0u;
            co_await g.invoke(0x0034B7B0u, 0x0029FC3Cu);
            g.write32(self + 1144u, c.r[v0].w[0]);
            g.cycles(1);
        }
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

}  // namespace

// Lote 20 (2026-12-14, pc1).
namespace {

// FUN_002924D0: llama a 001C6C40 con la palabra en a0+84, cambia los bits 0x10 y 0x20 de la media en +66 de ese puntero,
// copia la palabra combate+112 a +76 del puntero en a0+96 y llama a 001C8B30 con a0+76 y con a0+80.
Task call_001C8B30_pair_002924D0(Guest &g) {
    Cpu &c = *g.c;
    set32(c.r[v0], g.read32(c.r[gp].w[0] - 28968u));
    const std::uint32_t self = static_cast<std::uint32_t>(g.arg(0));
    set32(c.r[a1], g.read32(c.r[v0].w[0] + 112u));
    set32(c.r[a0], g.read32(c.r[a0].w[0] + 84u));
    g.cycles(8);
    co_await g.invoke(0x001C6C40u, 0x002924F0u);
    set32(c.r[v1], g.read32(self + 84u));
    c.r[v0].d[0] = g.read16(c.r[v1].w[0] + 66u);
    c.r[v0].d[0] = c.r[v0].d[0] | 16u;
    g.write16(c.r[v1].w[0] + 66u, static_cast<std::uint16_t>(c.r[v0].w[0]));
    c.r[v0].d[0] = g.read16(c.r[v1].w[0] + 66u);
    c.r[v0].d[0] = c.r[v0].d[0] & 65503u;
    g.write16(c.r[v1].w[0] + 66u, static_cast<std::uint16_t>(c.r[v0].w[0]));
    set32(c.r[v1], g.read32(c.r[gp].w[0] - 28968u));
    set32(c.r[v0], g.read32(self + 96u));
    set32(c.r[v1], g.read32(c.r[v1].w[0] + 112u));
    g.write32(c.r[v0].w[0] + 76u, c.r[v1].w[0]);
    set32(c.r[v0], g.read32(c.r[gp].w[0] - 28968u));
    set32(c.r[a1], g.read32(c.r[v0].w[0] + 112u));
    set32(c.r[a0], g.read32(self + 76u));
    g.cycles(15);
    co_await g.invoke(0x001C8B30u, 0x0029252Cu);
    set32(c.r[v0], g.read32(c.r[gp].w[0] - 28968u));
    set32(c.r[a1], g.read32(c.r[v0].w[0] + 112u));
    set32(c.r[a0], g.read32(self + 80u));
    g.cycles(4);
    co_await g.invoke(0x001C8B30u, 0x0029253Cu);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_0029DBF0: si la media en a0+16818 difiere de la media en gp-30536, pone a cero +36, +40 y el byte +32, escribe
// 1.0 en +20, llama a 0029E440 con a1 = 2 y a2 = 257 y a 002A6AA0 con 3.0, a1 = 10 y a2 = 1, y pone a cero la media
// +17630.
Task fighter_enter_walk_0101_0029DBF0(Guest &g) {
    Cpu &c = *g.c;
    c.r[a1].d[0] = g.read16(c.r[gp].w[0] - 30536u);
    c.r[v1].d[0] = g.read16(c.r[a0].w[0] + 16818u);
    g.cycles(7);
    const bool differs = c.r[a1].d[0] != c.r[v1].d[0];
    const std::uint64_t parameter = g.arg(0);
    const std::uint32_t self = static_cast<std::uint32_t>(parameter);
    if (differs) {
        g.write32(self + 40u, 0u);
        c.r[v0].d[0] = 0u;
        g.write32(self + 36u, 0u);
        c.r[a3].d[0] = 0u;
        c.r[v1].sd[0] = static_cast<std::int32_t>(0x3F800000u);
        g.write8(self + 32u, 0u);
        g.write32(self + 20u, c.r[v1].w[0]);
        set32(c.r[a2], 257u);
        set32(c.r[a1], 2u);
        g.cycles(11);
        co_await g.invoke(0x0029E440u, 0x0029DC40u);
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x40400000u);
        c.r[a0].d[0] = parameter;
        c.f[12] = c.r[v0].w[0];
        set32(c.r[a1], 10u);
        set32(c.r[a2], 1u);
        g.cycles(6);
        co_await g.invoke(0x002A6AA0u, 0x0029DC58u);
        g.cycles(2);
        g.write16(self + 17630u, 0u);
        co_await g.loop(0x0029DC0Cu);
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_002AC2C0: la plantilla de 002AAE50.
constexpr auto pad_table_bit_002AC2C0 = pad_table_bit_test<0x0013B180u, 11906u, 0x002AC2ECu, 0x002AC2FCu>;

// FUN_0029D9A0: si la accion es distinta de la media en gp-30532, pone a cero +36 y +40, llama a 0029E440 y 002A6AA0, pone
// a 1 los bytes +17216 y +17296, deja a 0 los bytes +17217 y +17297 y a 0 los golpes seguidos.
Task fighter_enter_free_run_0102_0029D9A0(Guest &g) {
    Cpu &c = *g.c;
    c.r[a1].d[0] = g.read16(c.r[gp].w[0] - 30532u);
    c.r[v1].d[0] = g.read16(c.r[a0].w[0] + luchador::accion);
    g.cycles(7);
    const bool differs = c.r[a1].d[0] != c.r[v1].d[0];
    const std::uint64_t parameter = g.arg(0);
    const std::uint32_t self = static_cast<std::uint32_t>(parameter);
    if (differs) {
        g.write32(self + 40u, 0u);
        c.r[v0].d[0] = 0u;
        g.write32(self + 36u, 0u);
        c.r[a3].d[0] = 0u;
        c.r[v1].sd[0] = static_cast<std::int32_t>(0x3F800000u);
        g.write8(self + 32u, 0u);
        g.write32(self + luchador::escala_tiempo, c.r[v1].w[0]);
        set32(c.r[a2], 258u);
        set32(c.r[a1], 2u);
        g.cycles(11);
        co_await g.invoke(0x0029E440u, 0x0029D9F0u);
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x40400000u);
        c.r[a0].d[0] = parameter;
        c.f[12] = c.r[v0].w[0];
        set32(c.r[a1], 90u);
        set32(c.r[a2], 1u);
        g.cycles(6);
        co_await g.invoke(0x002A6AA0u, 0x0029DA08u);
        set32(c.r[v1], 1u);
        for (const std::uint32_t offset : {17216u, 17296u, 17217u, 17297u})
            g.write8(self + offset, static_cast<std::uint8_t>(c.r[v1].w[0]));
        g.write8(self + 17217u, 0u);
        g.write8(self + 17297u, 0u);
        g.cycles(9);
        g.write16(self + luchador::golpes_seguidos, 0u);
        co_await g.loop(0x0029D9BCu);
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_002A6580: si 002B3D40 sobre el estado devuelve algo, suma el dt a +17812; hasta 300.0 llama a 002A72F0 con a1 = 56,
// y por encima resta 300.0 y llama a 002A73E0.
Task advance_timer_002A6580(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t parameter = g.arg(0);
    const std::uint32_t self = static_cast<std::uint32_t>(parameter);
    g.cycles(6);
    set32(c.r[a0], self + luchador::estado);
    co_await g.invoke(0x002B3D40u, 0x002A6598u);
    g.cycles(2);
    if (c.r[v0].d[0] != 0u) {
        c.f[2] = g.read32(self + luchador::dt);
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x43960000u);
        c.f[1] = g.read32(self + 17812u);
        c.f[0] = c.r[v0].w[0];
        c.f[1] = fp::ee::add(c.fcr31, c.f[1], c.f[2]);
        fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
        g.cycles(9);
        const bool within = (c.fcr31 & kFpuCondition) != 0u;
        g.write32(self + 17812u, c.f[1]);
        if (within) {
            c.r[a0].d[0] = parameter;
            g.cycles(3);
            set32(c.r[a1], 56u);
            co_await g.invoke(0x002A72F0u, 0x002A65D0u);
            g.cycles(5);
            co_return c.r[v0].d[0];
        }
        c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
        c.r[a0].d[0] = parameter;
        set32(c.r[a1], 56u);
        g.cycles(5);
        g.write32(self + 17812u, c.f[0]);
        co_await g.invoke(0x002A73E0u, 0x002A65ECu);
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_002938F0: sube +16872 a 10.0 si es menor; si el byte +17080, o los bytes +17218 y +17298, no son cero llama a 0029B970.
Task fighter_update_scripted_fall_0D01_002938F0(Guest &g) {
    Cpu &c = *g.c;
    c.r[v1].sd[0] = static_cast<std::int32_t>(0x41200000u);
    c.f[0] = c.r[v1].w[0];
    c.f[1] = g.read32(c.r[a0].w[0] + 16872u);
    fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
    g.cycles(8);
    if ((c.fcr31 & kFpuCondition) != 0u) {
        g.cycles(2);
        g.write32(c.r[a0].w[0] + 16872u, c.f[0]);
        co_await g.loop(0x00293910u);
    }
    c.r[v1].d[0] = g.read8(c.r[a0].w[0] + 17080u);
    g.cycles(3);
    bool flagged = false;
    if (c.r[v1].d[0] != 0u) {
        g.cycles(2);
        c.r[v1].d[0] = 1u;
        flagged = true;
        co_await g.loop(0x00293938u);
    } else {
        c.r[v1].d[0] = g.read8(c.r[a0].w[0] + 17218u);
        g.cycles(3);
        if (c.r[v1].d[0] != 0u) {
            c.r[v1].d[0] = g.read8(c.r[a0].w[0] + 17298u);
            g.cycles(3);
            if (c.r[v1].d[0] != 0u) {
                c.r[v1].d[0] = 1u;
                g.cycles(1);
                flagged = true;
            }
        }
        if (!flagged) {
            g.cycles(2);
            c.r[v1].d[0] = 0u;
            co_await g.loop(0x00293938u);
        }
    }
    g.cycles(2);
    if (c.r[v1].d[0] != 0u) {
        g.cycles(2);
        co_await g.invoke(0x0029B970u, 0x00293968u);
        g.cycles(2);
        co_await g.loop(0x00293940u);
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_00295680: si la media con signo en +17476 no es -1: cuando difiere de a1 devuelve 1 si el byte +17478 es cero;
// cuando coincide, con +17478 a cero pone +17488 a 1, y si no, escribe -1 en +17476 y cero en +17480, +17488 y
// +17489, llama a 0028F340 sobre a0+15104 y devuelve 1.
Task check_slot_17476_00295680(Guest &g) {
    Cpu &c = *g.c;
    set32(c.r[a2], 0u - 1u);
    c.r[v1].sd[0] = static_cast<std::int16_t>(g.read16(c.r[a0].w[0] + 17476u));
    g.cycles(6);
    const bool empty = c.r[v1].d[0] == c.r[a2].d[0];
    c.r[v0].d[0] = 0u;
    if (!empty) {
        c.r[v1].d[0] = c.r[a1].d[0] & 0xFFFFu;
        c.r[a1].sd[0] = static_cast<std::int16_t>(g.read16(c.r[a0].w[0] + 17476u));
        g.cycles(4);
        if (c.r[a1].d[0] != c.r[v1].d[0]) {
            c.r[v1].d[0] = g.read8(c.r[a0].w[0] + 17478u);
            g.cycles(3);
            if (c.r[v1].d[0] == 0u) {
                g.cycles(2);
                c.r[v0].d[0] = 1u;
            }
        } else {
            g.write8(c.r[a0].w[0] + 17488u, 0u);
            c.r[v1].d[0] = g.read8(c.r[a0].w[0] + 17478u);
            g.cycles(4);
            if (c.r[v1].d[0] == 0u) {
                set32(c.r[v1], 1u);
                g.cycles(3);
                g.write8(c.r[a0].w[0] + 17488u, static_cast<std::uint8_t>(c.r[v1].w[0]));
            } else {
                c.f[12] = g.read32(c.r[a0].w[0] + 17484u);
                set32(c.r[a1], 1u);
                g.write16(c.r[a0].w[0] + 17476u, static_cast<std::uint16_t>(c.r[a2].w[0]));
                g.write32(c.r[a0].w[0] + 17480u, 0u);
                g.write8(c.r[a0].w[0] + 17488u, 0u);
                g.write8(c.r[a0].w[0] + 17489u, 0u);
                g.cycles(8);
                set32(c.r[a0], c.r[a0].w[0] + 15104u);
                co_await g.invoke(0x0028F340u, 0x002956F8u);
                c.r[v0].d[0] = 1u;
                g.cycles(1);
            }
        }
    }
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_00296E60: llama a 0029E440 con a1 = 3, a2 = 512 y a3 = 1, pone a 1 los bytes +17216, +17217, +17296 y +17297,
// llama a 0029F140 si no hay rival, despues a 0029F3F0 con 1.0 y deja +17476 = -1 y a cero la palabra +17480 y los
// bytes +17488 y +17489.
Task fighter_enter_attack_0200_00296E60(Guest &g) {
    Cpu &c = *g.c;
    set32(c.r[a3], 1u);
    set32(c.r[a2], 512u);
    set32(c.r[a1], 3u);
    g.cycles(8);
    const std::uint64_t parameter = g.arg(0);
    const std::uint32_t self = static_cast<std::uint32_t>(parameter);
    co_await g.invoke(0x0029E440u, 0x00296E80u);
    set32(c.r[v0], 1u);
    for (const std::uint32_t offset : {17216u, 17296u, 17217u, 17297u})
        g.write8(self + offset, static_cast<std::uint8_t>(c.r[v0].w[0]));
    set32(c.r[v0], g.read32(self + luchador::rival));
    g.cycles(8);
    if (c.r[v0].d[0] == 0u) {
        g.cycles(2);
        c.r[a0].d[0] = parameter;
        co_await g.invoke(0x0029F140u, 0x00296ED0u);
        g.cycles(2);
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x3F800000u);
        co_await g.loop(0x00296EA4u);
    } else {
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x3F800000u);
        g.cycles(1);
    }
    c.f[12] = c.r[v0].w[0];
    g.cycles(3);
    c.r[a0].d[0] = parameter;
    co_await g.invoke(0x0029F3F0u, 0x00296EB0u);
    set32(c.r[v1], 0u - 1u);
    g.write16(self + 17476u, static_cast<std::uint16_t>(c.r[v1].w[0]));
    g.write32(self + 17480u, 0u);
    g.write8(self + 17488u, 0u);
    g.write8(self + 17489u, 0u);
    g.cycles(10);
    co_return c.r[v0].d[0];
}

// FUN_00297DE0 y FUN_00297E70: convierten a float la media en 0x00470000-HalfOffset, llaman a 0029DFB0 con ese valor en f12 y
// la palabra en 0x00470000-FloatOffset en f13; si devuelve algo llaman a 0029DE50 con 4.0 y a1 = 0.
template <std::uint32_t HalfOffset, std::uint32_t FloatOffset, std::uint32_t CheckBack, std::uint32_t LoopBack,
          std::uint32_t CallBack>
Task timed_call_0029DE50(Guest &g) {
    Cpu &c = *g.c;
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x00470000u);
    c.r[v0].d[0] = g.read16(c.r[v0].w[0] - HalfOffset);
    g.cycles(7);
    const bool negative = c.r[v0].sd[0] < 0;
    const std::uint64_t parameter = g.arg(0);
    if (!negative) {
        c.f[0] = c.r[v0].w[0];
        g.cycles(3);
        c.f[12] = fp::cvt_s_w(c.f[0]);
    } else {
        set32(c.r[v1], c.r[v0].w[0] >> 1);
        c.r[v0].d[0] = c.r[v0].d[0] & 1u;
        c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
        c.f[0] = c.r[v1].w[0];
        c.f[12] = fp::cvt_s_w(c.f[0]);
        c.f[12] = fp::ee::add(c.fcr31, c.f[12], c.f[12]);
        g.cycles(7);
    }
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x00470000u);
    c.f[13] = g.read32(c.r[v0].w[0] - FloatOffset);
    g.cycles(4);
    c.r[a0].d[0] = parameter;
    co_await g.invoke(0x0029DFB0u, CheckBack);
    g.cycles(2);
    if (c.r[v0].d[0] != 0u) {
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x40800000u);
        c.r[a0].d[0] = parameter;
        c.f[12] = c.r[v0].w[0];
        g.cycles(5);
        c.r[a1].d[0] = 0u;
        co_await g.invoke(0x0029DE50u, CallBack);
        g.cycles(2);
        co_await g.loop(LoopBack);
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}
constexpr auto fighter_update_ground_recovery_0411_00297DE0 = timed_call_0029DE50<1784u, 1768u, 0x00297E34u, 0x00297E3Cu, 0x00297E58u>;
constexpr auto fighter_update_ground_recovery_0410_00297E70 = timed_call_0029DE50<1792u, 1776u, 0x00297EC4u, 0x00297ECCu, 0x00297EE8u>;

// FUN_002A60C0: llama a 002A61C0, pone vel_y = -(+16936) + (+16864); si el byte +17688 no es cero lo borra y
// multiplica vel_x y vel_z por la palabra en 0x00470000-1752; en los dos casos suma a +16864 la palabra en
// 0x00470000-1736.
Task update_velocity_002A60C0(Guest &g) {
    Cpu &c = *g.c;
    g.cycles(5);
    const std::uint32_t self = static_cast<std::uint32_t>(g.arg(0));
    co_await g.invoke(0x002A61C0u, 0x002A60D4u);
    c.f[0] = g.read32(self + 16936u);
    c.f[0] = c.f[0] ^ fp::kSign;
    g.write32(self + luchador::vel_y, c.f[0]);
    c.f[1] = g.read32(self + 16864u);
    c.f[0] = g.read32(self + luchador::vel_y);
    c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
    g.write32(self + luchador::vel_y, c.f[0]);
    c.r[v1].d[0] = g.read8(self + 17688u);
    g.cycles(10);
    if (c.r[v1].d[0] != 0u) {
        g.write8(self + 17688u, 0u);
        c.r[v1].sd[0] = static_cast<std::int32_t>(0x00470000u);
        c.f[1] = g.read32(c.r[v1].w[0] - 1752u);
        c.f[0] = g.read32(self + luchador::vel_x);
        c.f[0] = fp::ee::mul(c.fcr31, c.f[0], c.f[1]);
        g.write32(self + luchador::vel_x, c.f[0]);
        c.f[0] = g.read32(self + luchador::vel_z);
        c.f[0] = fp::ee::mul(c.fcr31, c.f[0], c.f[1]);
        g.cycles(10);
        g.write32(self + luchador::vel_z, c.f[0]);
        co_await g.loop(0x002A60FCu);
    }
    c.r[v1].sd[0] = static_cast<std::int32_t>(0x00470000u);
    c.f[1] = g.read32(self + 16864u);
    c.f[0] = g.read32(c.r[v1].w[0] - 1736u);
    c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
    g.cycles(6);
    g.write32(self + 16864u, c.f[0]);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_002A7720: pone +7120 = -1, llama a 0028CE70 con a0+192 y combate+1164; si la media en +1078 es menor que 29 tambien a
// 0028CE60; despues a 002B0AB0.
Task func_002A7720(Guest &g) {
    Cpu &c = *g.c;
    set32(c.r[v0], 0u - 1u);
    g.write32(c.r[a0].w[0] + 7120u, c.r[v0].w[0]);
    const std::uint64_t parameter = g.arg(0);
    const std::uint32_t self = static_cast<std::uint32_t>(parameter);
    set32(c.r[v0], g.read32(c.r[gp].w[0] - 28968u));
    set32(c.r[a0], self + 192u);
    g.cycles(10);
    set32(c.r[a1], c.r[v0].w[0] + 1164u);
    co_await g.invoke(0x0028CE70u, 0x002A7748u);
    c.r[v1].d[0] = g.read16(self + 1078u);
    c.r[v0].d[0] = c.r[v1].sd[0] < 29 ? 1u : 0u;
    g.cycles(4);
    if (c.r[v0].d[0] != 0u) {
        g.cycles(2);
        c.r[v0].d[0] = 0u;
        co_await g.loop(0x002A7770u);
    } else {
        c.r[at].d[0] = c.r[v1].sd[0] < 38 ? 1u : 0u;
        g.cycles(3);
        if (c.r[at].d[0] != 0u) {
            g.cycles(2);
            c.r[v0].d[0] = 1u;
        } else {
            c.r[v0].d[0] = 2u;
            g.cycles(1);
        }
    }
    c.r[v0].d[0] = c.r[v0].d[0] & 0xFFFFu;
    g.cycles(3);
    if (c.r[v0].d[0] == 0u) {
        set32(c.r[v0], g.read32(c.r[gp].w[0] - 28968u));
        set32(c.r[a0], self + 192u);
        g.cycles(4);
        set32(c.r[a1], c.r[v0].w[0] + 1164u);
        co_await g.invoke(0x0028CE60u, 0x002A778Cu);
    }
    g.cycles(2);
    c.r[a0].d[0] = parameter;
    co_await g.invoke(0x002B0AB0u, 0x002A7794u);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_002A7D30: devuelve 1 si 001CC980 devuelve algo para +16612 o +16616, o el metodo 24 de la tabla en +16 del puntero en
// +16632; los punteros nulos se saltan.
Task func_002A7D30(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = static_cast<std::uint32_t>(g.arg(0));
    set32(c.r[a0], g.read32(c.r[a0].w[0] + 16612u));
    g.cycles(8);
    std::uint64_t result = 0u;
    if (c.r[a0].d[0] != 0u) {
        g.cycles(2);
        co_await g.invoke(0x001CC980u, 0x002A7D58u);
        g.cycles(2);
        if (c.r[v0].d[0] != 0u) {
            result = 1u;
            g.cycles(1);
        }
    }
    set32(c.r[a0], g.read32(self + 16616u));
    g.cycles(3);
    if (c.r[a0].d[0] != 0u) {
        g.cycles(2);
        co_await g.invoke(0x001CC980u, 0x002A7D78u);
        g.cycles(2);
        if (c.r[v0].d[0] != 0u) {
            result = 1u;
            g.cycles(1);
        }
    }
    set32(c.r[a0], g.read32(self + 16632u));
    g.cycles(3);
    if (c.r[a0].d[0] != 0u) {
        std::uint32_t method = g.read32(c.r[a0].w[0] + 16u);
        method = g.read32(method + 24u);
        g.cycles(4);
        co_await g.invoke(method, 0x002A7DA0u);
        g.cycles(2);
        if (c.r[v0].d[0] != 0u) {
            result = 1u;
            g.cycles(1);
        }
    }
    c.r[v0].d[0] = result;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_002A9B10: f0 = 0.0 si combate+control_bloqueado no es cero; si no, 1.0 cuando 002AB590 o 002AB270 devuelven 13 o mas,
// y 0.0 cuando las dos devuelven menos.
Task func_002A9B10(Guest &g) {
    Cpu &c = *g.c;
    set32(c.r[v0], g.read32(c.r[gp].w[0] - 28968u));
    c.r[v0].d[0] = g.read8(c.r[v0].w[0] + combate::control_bloqueado);
    g.cycles(7);
    const bool locked = c.r[v0].d[0] != 0u;
    const std::uint64_t parameter = g.arg(0);
    if (locked) {
        c.f[0] = 0u;
        g.cycles(3);
    } else {
        g.cycles(2);
        co_await g.invoke(0x002AB590u, 0x002A9B40u);
        c.r[v0].d[0] = c.r[v0].d[0] & 0xFFFFu;
        c.r[at].d[0] = c.r[v0].sd[0] < 13 ? 1u : 0u;
        g.cycles(4);
        if (c.r[at].d[0] == 0u) {
            c.r[v0].sd[0] = static_cast<std::int32_t>(0x3F800000u);
            c.f[0] = c.r[v0].w[0];
            g.cycles(4);
        } else {
            g.cycles(2);
            c.r[a0].d[0] = parameter;
            co_await g.invoke(0x002AB270u, 0x002A9B68u);
            c.r[v0].d[0] = c.r[v0].d[0] & 0xFFFFu;
            c.r[at].d[0] = c.r[v0].sd[0] < 13 ? 1u : 0u;
            g.cycles(4);
            if (c.r[at].d[0] == 0u) {
                c.r[v0].sd[0] = static_cast<std::int32_t>(0x3F800000u);
                c.f[0] = c.r[v0].w[0];
                g.cycles(4);
            } else {
                c.f[0] = 0u;
                g.cycles(1);
            }
        }
        g.cycles(1);
    }
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_002B1D90: devuelve 0. Si 0013B180 (con lo que da get_pads_00135C90 y la media en +76) devuelve algo, llama a 002B15F0 y
// al float +16880 de lo devuelto le resta la palabra en 0x00470000-1824, sin dejarlo pasar de 0x00470000-1848 ni bajar de 0.
Task pads_adjust_002B1D90(Guest &g) {
    Cpu &c = *g.c;
    g.cycles(5);
    const std::uint64_t parameter = g.arg(0);
    const std::uint32_t self = static_cast<std::uint32_t>(parameter);
    co_await g.invoke(0x00135C90u, 0x002B1DA4u);
    c.r[a1].sd[0] = static_cast<std::int16_t>(g.read16(self + 76u));
    g.cycles(3);
    c.r[a0].d[0] = c.r[v0].d[0];
    co_await g.invoke(0x0013B180u, 0x002B1DB0u);
    g.cycles(2);
    if (c.r[v0].d[0] != 0u) {
        g.cycles(2);
        c.r[a0].d[0] = parameter;
        co_await g.invoke(0x002B15F0u, 0x002B1DC8u);
        c.r[v1].sd[0] = static_cast<std::int32_t>(0x00470000u);
        c.f[2] = g.read32(c.r[v1].w[0] - 1824u);
        c.f[3] = g.read32(c.r[v0].w[0] + 16880u);
        c.f[1] = g.read32(c.r[v1].w[0] - 1848u);
        c.f[2] = fp::ee::sub(c.fcr31, c.f[3], c.f[2]);
        c.f[0] = g.read32(c.r[v1].w[0] - 1848u);
        fpu_compare(c, fp::key(c.f[2]) <= fp::key(c.f[0]));
        g.cycles(11);
        const bool within = (c.fcr31 & kFpuCondition) != 0u;
        g.write32(c.r[v0].w[0] + 16880u, c.f[2]);
        if (!within) {
            g.cycles(2);
            g.write32(c.r[v0].w[0] + 16880u, c.f[1]);
            co_await g.loop(0x002B1DF4u);
        }
        c.f[1] = g.read32(c.r[v0].w[0] + 16880u);
        c.f[0] = 0u;
        fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
        g.cycles(6);
        if ((c.fcr31 & kFpuCondition) != 0u) {
            g.cycles(2);
            g.write32(c.r[v0].w[0] + 16880u, c.f[0]);
        }
        co_await g.loop(0x002B1DB8u);
    }
    g.cycles(2);
    c.r[v0].d[0] = 0u;
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_002923E0: devuelve 1 solo si 001C7560 (+96) y 001C6B60 (+84) devuelven algo y 001C8770 devuelve algo para +80 y, cuando
// la media en +66 no es 255, tambien para +76.
Task all_ready_002923E0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = static_cast<std::uint32_t>(g.arg(0));
    g.cycles(6);
    set32(c.r[a0], g.read32(c.r[a0].w[0] + 96u));
    co_await g.invoke(0x001C7560u, 0x002923F8u);
    c.r[v0].d[0] = c.r[v0].d[0] & 0xFFu;
    g.cycles(3);
    if (c.r[v0].d[0] == 0u) {
        g.cycles(2);
        c.r[v0].d[0] = 0u;
    } else {
        g.cycles(2);
        set32(c.r[a0], g.read32(self + 84u));
        co_await g.invoke(0x001C6B60u, 0x00292414u);
        c.r[v0].d[0] = c.r[v0].d[0] & 0xFFu;
        g.cycles(3);
        if (c.r[v0].d[0] != 0u) {
            c.r[v1].d[0] = g.read16(self + 66u);
            set32(c.r[v0], 255u);
            g.cycles(4);
            if (c.r[v1].d[0] != c.r[v0].d[0]) {
                g.cycles(2);
                set32(c.r[a0], g.read32(self + 76u));
                co_await g.invoke(0x001C8770u, 0x00292438u);
                c.r[v0].d[0] = c.r[v0].d[0] & 0xFFu;
                g.cycles(3);
                if (c.r[v0].d[0] == 0u) {
                    g.cycles(2);
                    c.r[v0].d[0] = 0u;
                    g.cycles(4);
                    co_return c.r[v0].d[0];
                }
            }
            g.cycles(2);
            set32(c.r[a0], g.read32(self + 80u));
            co_await g.invoke(0x001C8770u, 0x00292454u);
            c.r[v0].d[0] = c.r[v0].d[0] & 0xFFu;
            g.cycles(3);
            if (c.r[v0].d[0] == 0u) {
                g.cycles(2);
                c.r[v0].d[0] = 0u;
            } else {
                g.cycles(2);
                set32(c.r[v0], 1u);
            }
        } else {
            c.r[v0].d[0] = 0u;
            g.cycles(1);
        }
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_00296EF0: devuelve 1 si 002B3D40 sobre el estado devuelve algo, el byte +16954 no es cero y la accion es una de
// 2049..2053.
Task is_action_2049_to_2053_00296EF0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = static_cast<std::uint32_t>(g.arg(0));
    set32(c.r[a0], self + luchador::estado);
    g.cycles(8);
    std::uint64_t result = 0u;
    co_await g.invoke(0x002B3D40u, 0x00296F10u);
    g.cycles(2);
    if (c.r[v0].d[0] != 0u) {
        c.r[v0].d[0] = g.read8(self + 16954u);
        g.cycles(3);
        const bool set = c.r[v0].d[0] != 0u;
        c.r[v1].d[0] = 0u;
        if (set) {
            c.r[v1].d[0] = 1u;
            g.cycles(1);
        }
        g.cycles(2);
        if (c.r[v1].d[0] != 0u) {
            c.r[v1].d[0] = g.read16(self + luchador::accion);
            bool listed = false;
            for (std::uint32_t id = 2053u; id >= 2049u && !listed; --id) {
                set32(c.r[v0], id);
                g.cycles(id == 2053u ? 4 : 3);
                listed = c.r[v1].d[0] == c.r[v0].d[0];
            }
            if (!listed) {
                g.cycles(2);
                c.r[v0].d[0] = result;
                g.cycles(5);
                co_return c.r[v0].d[0];
            }
            result = 1u;
            g.cycles(1);
        }
    }
    c.r[v0].d[0] = result;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_002A8950: guarda en +1084 los 16 bits bajos de a2 (1 si son cero), llama a 001F8F30 y 001D8740, guarda el resultado en
// +17744 si es menor que 24 y 001D8620 devuelve algo, borra +17748..+17765 y llama a 002A80B0.
Task reset_block_17744_002A8950(Guest &g) {
    Cpu &c = *g.c;
    c.r[v0].d[0] = c.r[a2].d[0] & 0xFFFFu;
    g.cycles(7);
    const bool given = c.r[v0].d[0] != 0u;
    const std::uint64_t parameter = g.arg(0);
    const std::uint32_t self = static_cast<std::uint32_t>(parameter);
    if (!given) {
        set32(c.r[v0], 1u);
        g.cycles(1);
    }
    g.write32(self + 1084u, c.r[v0].w[0]);
    set32(c.r[a2], 1u);
    g.write8(self + 1090u, static_cast<std::uint8_t>(c.r[a2].w[0]));
    g.cycles(5);
    set32(c.r[a0], self + 192u);
    co_await g.invoke(0x001F8F30u, 0x002A8984u);
    g.cycles(2);
    c.r[a0].d[0] = g.read16(self + 1078u);
    co_await g.invoke(0x001D8740u, 0x002A898Cu);
    const std::uint64_t id = c.r[v0].d[0] & 0xFFFFu;
    c.r[at].d[0] = static_cast<std::int64_t>(id) < 24 ? 1u : 0u;
    g.cycles(4);
    if (c.r[at].d[0] != 0u) {
        g.cycles(2);
        c.r[a0].d[0] = id;
        co_await g.invoke(0x001D8620u, 0x002A89A4u);
        g.cycles(2);
        if (c.r[v0].d[0] != 0u) {
            g.write16(self + 17744u, static_cast<std::uint16_t>(id));
            g.cycles(1);
        }
    }
    g.write32(self + 17748u, 0u);
    c.r[a0].d[0] = parameter;
    g.write32(self + 17752u, 0u);
    g.write8(self + 17756u, 0u);
    g.write8(self + 17757u, 0u);
    g.write16(self + 17758u, 0u);
    for (std::uint32_t offset = 17760u; offset <= 17764u; ++offset) g.write8(self + offset, 0u);
    g.cycles(13);
    g.write8(self + 17765u, 0u);
    co_await g.invoke(0x002A80B0u, 0x002A89E4u);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_002A8B10: si a0 no es cero, escribe en +16 y +56 las direcciones constantes, llama a 00154110 y 00154CD0, y a 00100400 si
// la media con signo de a1 es positiva. Devuelve a0.
Task func_002A8B10(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t parameter = g.arg(0);
    const std::uint32_t self = static_cast<std::uint32_t>(parameter);
    g.cycles(7);
    const bool null = parameter == 0u;
    const std::uint64_t flags = g.arg(1);
    if (!null) {
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x004D0000u);
        c.r[v1].sd[0] = static_cast<std::int32_t>(0x004D0000u);
        set32(c.r[v0], c.r[v0].w[0] - 19072u);
        set32(c.r[v1], c.r[v1].w[0] - 19032u);
        g.write32(self + 16u, c.r[v0].w[0]);
        set32(c.r[v0], self + 36u);
        g.cycles(8);
        const bool second = c.r[v0].d[0] != 0u;
        g.write32(self + 56u, c.r[v1].w[0]);
        if (second) {
            c.r[v0].sd[0] = static_cast<std::int32_t>(0x004C0000u);
            set32(c.r[v0], c.r[v0].w[0] - 2968u);
            g.cycles(4);
            g.write32(self + 56u, c.r[v0].w[0]);
            co_await g.loop(0x002A8B4Cu);
        }
        g.cycles(2);
        if (parameter != 0u) {
            c.r[v0].sd[0] = static_cast<std::int32_t>(0x004C0000u);
            c.r[a0].d[0] = parameter;
            set32(c.r[v0], c.r[v0].w[0] - 22960u);
            g.cycles(5);
            g.write32(self + 16u, c.r[v0].w[0]);
            co_await g.invoke(0x00154110u, 0x002A8B68u);
            c.r[a0].d[0] = parameter;
            g.cycles(3);
            c.r[a1].d[0] = 0u;
            co_await g.invoke(0x00154CD0u, 0x002A8B74u);
        }
        c.r[v0].d[0] = flags << 48;
        c.r[v0].d[0] = static_cast<std::uint64_t>(c.r[v0].sd[0] >> 48);
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            c.r[a0].d[0] = parameter;
            co_await g.invoke(0x00100400u, 0x002A8B8Cu);
        }
    }
    g.cycles(2);
    c.r[v0].d[0] = parameter;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_0029E1A0: llama a 0028F6B0 sobre a0+15104 y pone el byte +15108 a 1; con la animacion terminada, en la accion 1538 llama
// a 0029E440 y 002A6AA0, y en la accion 0 a 0029DE50.
Task finish_animation_0029E1A0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t parameter = g.arg(0);
    const std::uint32_t self = static_cast<std::uint32_t>(parameter);
    g.cycles(6);
    set32(c.r[a0], self + 15104u);
    co_await g.invoke(0x0028F6B0u, 0x0029E1B8u);
    set32(c.r[v1], 1u);
    g.write8(self + 15108u, static_cast<std::uint8_t>(c.r[v1].w[0]));
    c.r[v1].d[0] = g.read8(self + luchador::animacion_terminada);
    g.cycles(5);
    if (c.r[v1].d[0] != 0u) {
        c.r[a0].d[0] = g.read16(self + luchador::accion);
        set32(c.r[v1], accion_luchador::derrotado);
        g.cycles(4);
        if (c.r[a0].d[0] != c.r[v1].d[0]) {
            g.cycles(2);
            if (c.r[a0].d[0] != 0u) {
                g.cycles(5);
                co_return c.r[v0].d[0];
            }
            c.r[v0].sd[0] = static_cast<std::int32_t>(0x40800000u);
            c.r[a0].d[0] = parameter;
            c.f[12] = c.r[v0].w[0];
            g.cycles(5);
            c.r[a1].d[0] = 0u;
            co_await g.invoke(0x0029DE50u, 0x0029E200u);
            g.cycles(2);
        } else {
            c.r[v0].d[0] = 0u;
            set32(c.r[a2], 1537u);
            set32(c.r[a1], 6u);
            c.r[a3].d[0] = 0u;
            g.cycles(7);
            c.r[a0].d[0] = parameter;
            co_await g.invoke(0x0029E440u, 0x0029E224u);
            c.f[12] = 0u;
            c.r[a0].d[0] = parameter;
            set32(c.r[a1], 1120u);
            g.cycles(5);
            set32(c.r[a2], 1u);
            co_await g.invoke(0x002A6AA0u, 0x0029E238u);
            g.write8(self + 1760u, 0u);
            g.cycles(1);
        }
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

}  // namespace

// Lote 21 (2026-12-14, pc1).
namespace {

// FUN_0029FB30: llama a la entrada +32 de la tabla del objeto en +448; si devuelve 0, limpia los bytes +16913 y +16912 con sus llamadas.
Task func_0029FB30(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t parameter = g.arg(0);
    const std::uint32_t self = static_cast<std::uint32_t>(parameter);
    set32(c.r[a0], g.read32(self + 448u));
    const std::uint32_t table = g.read32(c.r[a0].w[0] + 16u);
    const std::uint32_t target = g.read32(table + 32u);
    g.cycles(9);
    co_await g.invoke(target, 0x0029FB54u);
    g.cycles(2);
    if (c.r[v0].d[0] == 0u) {
        c.r[v1].d[0] = g.read8(self + 16913u);
        g.cycles(3);
        if (c.r[v1].d[0] != 0u) {
            set32(c.r[a0], self + 192u);
            g.cycles(3);
            g.write8(self + 16913u, 0u);
            co_await g.invoke(0x0028DBD0u, 0x0029FB88u);
            g.cycles(2);
            set32(c.r[a0], self + luchador::estado);
            co_await g.invoke(0x002B4D00u, 0x0029FB90u);
            set32(c.r[a0], self + luchador::estado);
            g.cycles(3);
            c.r[a1].d[0] = 0u;
            co_await g.invoke(0x002B4CF0u, 0x0029FB9Cu);
            c.r[a1].d[0] = g.read16(self + luchador::id_personaje);
            g.cycles(3);
            c.r[a0].d[0] = parameter;
            co_await g.invoke(0x002B0A00u, 0x0029FBA8u);
            g.cycles(2);
            g.write8(self + 16912u, 0u);
            co_await g.loop(0x0029FB68u);
        }
        c.r[v1].d[0] = g.read8(self + 16912u);
        g.cycles(3);
        if (c.r[v1].d[0] != 0u) {
            set32(c.r[a0], self + 192u);
            g.cycles(3);
            g.write8(self + 16912u, 0u);
            co_await g.invoke(0x0028D260u, 0x0029FBBCu);
            g.cycles(2);
            set32(c.r[a0], self + 192u);
            co_await g.invoke(0x0028D1D0u, 0x0029FBC4u);
            g.cycles(2);
            co_await g.loop(0x0029FB74u);
        }
        g.cycles(2);
    } else {
        g.cycles(1);
    }
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_002B1E60: si 002950D0 devuelve algo y 002A9B10 devuelve 0.0, pasa a 0029DE50 la mitad en 0x0046F8B0 como
// float.
Task func_002B1E60(Guest &g) {
    Cpu &c = *g.c;
    g.cycles(5);
    const std::uint64_t saved0 = c.r[a0].d[0];
    co_await g.invoke(0x002B15F0u, 0x002B1E74u);
    g.cycles(2);
    c.r[a0].d[0] = c.r[v0].d[0];
    co_await g.invoke(0x002950D0u, 0x002B1E7Cu);
    g.cycles(2);
    if (c.r[v0].d[0] != 0u) {
        g.cycles(2);
        c.r[a0].d[0] = g.read16(static_cast<std::uint32_t>(saved0) + 76u);
        co_await g.invoke(0x002A9B10u, 0x002B1E94u);
        fpu_compare(c, fp::key(0u) == fp::key(c.f[0]));
        g.cycles(5);
        if ((c.fcr31 & kFpuCondition) == 0u) {
            co_await g.loop(0x002B1E84u);
        } else {
            g.cycles(2);
            c.r[a0].d[0] = saved0;
            co_await g.invoke(0x002B15F0u, 0x002B1EB0u);
            c.r[v1].sd[0] = static_cast<std::int32_t>(0x00470000u);
            c.r[v1].d[0] = g.read16(c.r[v1].w[0] - 1872u);
            g.cycles(4);
            if (c.r[v1].sd[0] < 0) {
                set32(c.r[a0], c.r[v1].w[0] >> 1);
                c.r[v1].d[0] = c.r[v1].d[0] & 1u;
                c.r[a0].d[0] = c.r[a0].d[0] | c.r[v1].d[0];
                c.f[0] = c.r[a0].w[0];
                c.f[12] = fp::cvt_s_w(c.f[0]);
                c.f[12] = fp::ee::add(c.fcr31, c.f[12], c.f[12]);
                g.cycles(7);
            } else {
                c.f[0] = c.r[v1].w[0];
                g.cycles(3);
                c.f[12] = fp::cvt_s_w(c.f[0]);
            }
            c.r[a0].d[0] = c.r[v0].d[0];
            g.cycles(3);
            c.r[a1].d[0] = 0u;
            co_await g.invoke(0x0029DE50u, 0x002B1EF4u);
            g.cycles(2);
            co_await g.loop(0x002B1E84u);
        }
    }
    g.cycles(2);
    c.r[v0].d[0] = 0u;
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_002985C0: si la accion es a1, +1736 no es a2 y vel_y no es negativa, escribe el byte +1064 y llama a 002A6AA0.
Task func_002985C0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t parameter = g.arg(0);
    const std::uint32_t self = static_cast<std::uint32_t>(parameter);
    c.r[v1].d[0] = c.r[a1].d[0] & 0xFFFFu;
    c.r[a0].d[0] = g.read16(c.r[a0].w[0] + luchador::accion);
    g.cycles(8);
    if (c.r[a0].d[0] == c.r[v1].d[0]) {
        c.r[v1].d[0] = g.read16(self + 1736u);
        c.r[a0].d[0] = c.r[a2].d[0] & 0xFFFFu;
        g.cycles(4);
        if (c.r[a0].d[0] != c.r[v1].d[0]) {
            const std::uint32_t vertical = g.read32(self + luchador::vel_y);
            c.f[0] = 0u;
            fpu_compare(c, fp::key(vertical) < fp::key(c.f[0]));
            g.cycles(6);
            if ((c.fcr31 & kFpuCondition) == 0u) {
                c.r[v0].sd[0] = static_cast<std::int32_t>(0x00470000u);
                c.r[v0].d[0] = g.read16(c.r[v0].w[0] - 1864u);
                g.cycles(4);
                const bool negative = c.r[v0].sd[0] < 0;
                g.write8(self + 1064u, 0u);
                if (!negative) {
                    c.f[0] = c.r[v0].w[0];
                    g.cycles(3);
                    c.f[12] = fp::cvt_s_w(c.f[0]);
                } else {
                    set32(c.r[v1], c.r[v0].w[0] >> 1);
                    c.r[v0].d[0] = c.r[v0].d[0] & 1u;
                    c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
                    c.f[0] = c.r[v1].w[0];
                    c.f[12] = fp::cvt_s_w(c.f[0]);
                    c.f[12] = fp::ee::add(c.fcr31, c.f[12], c.f[12]);
                    g.cycles(7);
                }
                c.r[a1].d[0] = c.r[a2].d[0];
                c.r[a0].d[0] = parameter;
                g.cycles(4);
                c.r[a2].d[0] = 0u;
                co_await g.invoke(0x002A6AA0u, 0x00298650u);
                g.write8(self + 1760u, 0u);
                set32(c.r[v1], 1u);
                g.write8(self + 1761u, static_cast<std::uint8_t>(c.r[v1].w[0]));
                g.write8(self + 16984u, 0u);
                g.cycles(4);
            }
        }
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_0029CFF0: con +16816 igual a 2, 1 o 0 llama a 0029E440 con 275 y a 002A6AA0 con 10.
Task fighter_enter_ai_walk_0113_0029CFF0(Guest &g) {
    Cpu &c = *g.c;
    set32(c.r[v1], 2u);
    const std::uint64_t saved0 = c.r[a0].d[0];
    const std::uint32_t self = static_cast<std::uint32_t>(saved0);
    c.r[a0].d[0] = g.read16(c.r[a0].w[0] + 16816u);
    g.cycles(8);
    bool skip = false;
    const bool equals_two = c.r[a0].d[0] == c.r[v1].d[0];
    c.r[a1].d[0] = 0u;
    if (!equals_two) {
        set32(c.r[v1], 1u);
        g.cycles(3);
        if (c.r[a0].d[0] != c.r[v1].d[0]) {
            g.cycles(2);
            if (c.r[a0].d[0] != 0u) {
                g.cycles(2);
                skip = true;
            }
        }
    }
    if (!skip) {
        c.r[a1].d[0] = 1u;
        g.cycles(1);
    }
    g.cycles(2);
    if (c.r[a1].d[0] != 0u) {
        g.write32(self + 40u, 0u);
        c.r[v0].d[0] = 0u;
        g.write32(self + 36u, 0u);
        c.r[a3].d[0] = c.r[v0].d[0] << 48;
        c.r[v1].sd[0] = static_cast<std::int32_t>(0x3F800000u);
        g.write8(self + 32u, 0u);
        c.r[a3].sd[0] = c.r[a3].sd[0] >> 48;
        g.write32(self + 20u, c.r[v1].w[0]);
        set32(c.r[a2], 275u);
        set32(c.r[a1], 2u);
        g.cycles(12);
        c.r[a0].d[0] = saved0;
        co_await g.invoke(0x0029E440u, 0x0029D070u);
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x40400000u);
        c.r[a0].d[0] = saved0;
        c.f[12] = c.r[v0].w[0];
        set32(c.r[a1], 10u);
        g.cycles(6);
        set32(c.r[a2], 1u);
        co_await g.invoke(0x002A6AA0u, 0x0029D088u);
        g.write8(self + 15108u, 0u);
        g.cycles(3);
        g.write16(self + 17630u, 0u);
        co_await g.loop(0x0029D038u);
    }
    g.cycles(2);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// Forma comun de FUN_0029D420, FUN_0029D4D0, FUN_0029D580 y FUN_0029D630: si +16818 difiere de la mitad en gp, llama a
// 0029E440 con `Code`, a 002A6AA0 con `Argument` y a 0029F3F0.
template <std::uint32_t GpOffset, std::uint32_t Code, std::uint32_t Argument, std::uint32_t First, std::uint32_t Second,
          std::uint32_t Third, std::uint32_t Back>
Task func_on_half_differs(Guest &g) {
    Cpu &c = *g.c;
    c.r[a1].d[0] = g.read16(c.r[gp].w[0] - GpOffset);
    c.r[v1].d[0] = g.read16(c.r[a0].w[0] + 16818u);
    g.cycles(7);
    const bool differs = c.r[a1].d[0] != c.r[v1].d[0];
    const std::uint64_t saved0 = c.r[a0].d[0];
    const std::uint32_t self = static_cast<std::uint32_t>(saved0);
    if (differs) {
        g.write32(self + 40u, 0u);
        c.r[v0].d[0] = 0u;
        g.write32(self + 36u, 0u);
        c.r[a3].d[0] = c.r[v0].d[0] << 48;
        c.r[v1].sd[0] = static_cast<std::int32_t>(0x3F800000u);
        g.write8(self + 32u, 0u);
        c.r[a3].sd[0] = c.r[a3].sd[0] >> 48;
        g.write32(self + 20u, c.r[v1].w[0]);
        set32(c.r[a2], Code);
        g.cycles(11);
        set32(c.r[a1], 2u);
        co_await g.invoke(0x0029E440u, First);
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x40400000u);
        c.r[a0].d[0] = saved0;
        c.f[12] = c.r[v0].w[0];
        set32(c.r[a1], Argument);
        g.cycles(6);
        set32(c.r[a2], 1u);
        co_await g.invoke(0x002A6AA0u, Second);
        g.write8(self + 15108u, 0u);
        set32(c.r[v1], 1u);
        g.write8(self + 17216u, static_cast<std::uint8_t>(c.r[v1].w[0]));
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x3F800000u);
        g.write8(self + 17296u, static_cast<std::uint8_t>(c.r[v1].w[0]));
        c.f[12] = c.r[v0].w[0];
        g.write8(self + 17217u, static_cast<std::uint8_t>(c.r[v1].w[0]));
        c.r[a0].d[0] = saved0;
        g.write8(self + 17297u, static_cast<std::uint8_t>(c.r[v1].w[0]));
        g.write8(self + 17217u, 0u);
        g.write8(self + 17297u, 0u);
        g.cycles(13);
        g.write16(self + 17630u, 0u);
        co_await g.invoke(0x0029F3F0u, Third);
        g.cycles(2);
        co_await g.loop(Back);
    }
    g.cycles(2);
    g.cycles(3);
    co_return c.r[v0].d[0];
}
constexpr auto fighter_enter_step_side_down_0105_0029D420 = func_on_half_differs<30516u, 261u, 40u, 0x0029D470u, 0x0029D488u, 0x0029D4BCu, 0x0029D43Cu>;
constexpr auto fighter_enter_step_side_up_0106_0029D4D0 = func_on_half_differs<30520u, 262u, 30u, 0x0029D520u, 0x0029D538u, 0x0029D56Cu, 0x0029D4ECu>;
constexpr auto fighter_enter_step_back_0104_0029D580 = func_on_half_differs<30524u, 260u, 20u, 0x0029D5D0u, 0x0029D5E8u, 0x0029D61Cu, 0x0029D59Cu>;
constexpr auto fighter_enter_step_forward_0103_0029D630 = func_on_half_differs<30528u, 259u, 10u, 0x0029D680u, 0x0029D698u, 0x0029D6CCu, 0x0029D64Cu>;

// FUN_002999A0: sube +16872 a 10.0 si esta por debajo; con el byte +1024 llama a 0029E440, a 001F9EA0 si hay +16904 y +16908,
// y a 002A6AA0 con 1120.
Task fighter_update_stagger_0308_002999A0(Guest &g) {
    Cpu &c = *g.c;
    c.r[v1].sd[0] = static_cast<std::int32_t>(0x41200000u);
    c.f[0] = c.r[v1].w[0];
    const std::uint32_t current = g.read32(c.r[a0].w[0] + 16872u);
    fpu_compare(c, fp::key(current) < fp::key(c.f[0]));
    g.cycles(9);
    const bool below = (c.fcr31 & kFpuCondition) != 0u;
    const std::uint64_t saved0 = c.r[a0].d[0];
    const std::uint32_t self = static_cast<std::uint32_t>(saved0);
    if (below) {
        g.cycles(2);
        g.write32(self + 16872u, c.f[0]);
        co_await g.loop(0x002999C4u);
    }
    c.r[v1].d[0] = g.read8(self + 1024u);
    g.cycles(3);
    if (c.r[v1].d[0] == 0u) {
        g.cycles(2);
        g.cycles(3);
        co_return c.r[v0].d[0];
    }
    c.r[v0].d[0] = 0u;
    set32(c.r[a2], 1537u);
    c.r[a3].d[0] = c.r[v0].d[0] << 48;
    set32(c.r[a1], 6u);
    c.r[a3].sd[0] = c.r[a3].sd[0] >> 48;
    g.cycles(7);
    c.r[a0].d[0] = saved0;
    co_await g.invoke(0x0029E440u, 0x002999FCu);
    c.r[a2].d[0] = g.read16(self + 16904u);
    g.cycles(3);
    if (c.r[a2].d[0] != 0u) {
        set32(c.r[v0], g.read32(self + 16908u));
        g.cycles(3);
        if (c.r[v0].d[0] != 0u) {
            set32(c.r[a0], c.r[v0].w[0] + 192u);
            g.cycles(3);
            c.r[a1].d[0] = saved0;
            co_await g.invoke(0x001F9EA0u, 0x00299A20u);
            g.write16(self + 16904u, 0u);
            g.write32(self + 16908u, 0u);
            g.cycles(2);
        }
    }
    c.f[12] = 0u;
    c.r[a0].d[0] = saved0;
    set32(c.r[a1], 1120u);
    g.cycles(5);
    set32(c.r[a2], 1u);
    co_await g.invoke(0x002A6AA0u, 0x00299A3Cu);
    g.write8(self + 1760u, 0u);
    g.cycles(3);
    g.write8(self + 16961u, 0u);
    co_await g.loop(0x002999D0u);
    g.cycles(2);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_0029E380: llama a 0028DBD0 y a 0029DE50 con 4.0; con id_personaje de 29 en adelante llama a la entrada +212 de la
// tabla en +468; escribe 1 en los bytes +17216, +17296, +17217 y +17297.
Task func_0029E380(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t parameter = g.arg(0);
    const std::uint32_t self = static_cast<std::uint32_t>(parameter);
    g.cycles(6);
    set32(c.r[a0], self + 192u);
    co_await g.invoke(0x0028DBD0u, 0x0029E398u);
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x40800000u);
    c.r[a0].d[0] = parameter;
    c.f[12] = c.r[v0].w[0];
    g.cycles(5);
    c.r[a1].d[0] = 0u;
    co_await g.invoke(0x0029DE50u, 0x0029E3ACu);
    c.r[a0].d[0] = g.read16(self + luchador::id_personaje);
    c.r[v1].d[0] = c.r[a0].sd[0] < 29 ? 1u : 0u;
    g.cycles(4);
    if (c.r[v1].d[0] != 0u) {
        g.cycles(2);
        c.r[v1].d[0] = 0u;
        co_await g.loop(0x0029E3D4u);
    } else {
        const bool low = c.r[a0].sd[0] < 38;
        g.cycles(3);
        if (low) {
            g.cycles(2);
            c.r[v1].d[0] = 1u;
        } else {
            c.r[v1].d[0] = 2u;
            g.cycles(1);
        }
    }
    c.r[v1].d[0] = c.r[v1].d[0] & 0xFFFFu;
    c.r[v1].d[0] = c.r[v1].d[0] < 1u ? 1u : 0u;
    g.cycles(5);
    if (c.r[v1].d[0] == 0u) {
        const std::uint32_t table = g.read32(self + 468u);
        set32(c.r[a0], self + 192u);
        const std::uint32_t target = g.read32(table + 212u);
        g.cycles(5);
        set32(c.r[a1], c.r[gp].w[0] - 30540u);
        co_await g.invoke(target, 0x0029E41Cu);
        g.cycles(2);
        set32(c.r[v1], 1u);
        co_await g.loop(0x0029E3ECu);
    } else {
        set32(c.r[v1], 1u);
        g.cycles(1);
    }
    g.write8(self + 17216u, static_cast<std::uint8_t>(c.r[v1].w[0]));
    g.write8(self + 17296u, static_cast<std::uint8_t>(c.r[v1].w[0]));
    g.write8(self + 17217u, static_cast<std::uint8_t>(c.r[v1].w[0]));
    g.cycles(5);
    g.write8(self + 17297u, static_cast<std::uint8_t>(c.r[v1].w[0]));
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_002B39B0: busca con 0028A510 desde +276 y +408 de a1; si las dos devuelven algo, copia campos a a0 y llama a 001D50F0
// con los dos id_personaje.
Task func_002B39B0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t saved3 = c.r[a0].d[0];
    const std::uint64_t saved2 = c.r[a1].d[0];
    const std::uint32_t object = static_cast<std::uint32_t>(saved3);
    const std::uint32_t source = static_cast<std::uint32_t>(saved2);
    set32(c.r[a0], source + 276u);
    c.r[a1].d[0] = 0u;
    g.cycles(11);
    co_await g.invoke(0x0028A510u, 0x002B39DCu);
    const std::uint64_t first = c.r[v0].d[0];
    set32(c.r[a0], source + 408u);
    g.cycles(4);
    c.r[a1].d[0] = 0u;
    co_await g.invoke(0x0028A510u, 0x002B39ECu);
    g.cycles(2);
    const bool missing = first == 0u;
    const std::uint64_t second = c.r[v0].d[0];
    if (!missing) {
        g.cycles(2);
        if (second != 0u) {
            g.cycles(2);
            c.r[a0].d[0] = saved3;
            co_await g.invoke(0x001D5610u, 0x002B3A04u);
            set32(c.r[v0], g.read32(source + 1152u));
            g.write32(object + 84u, c.r[v0].w[0]);
            set32(c.r[v0], g.read32(c.r[gp].w[0] - 28968u));
            set32(c.r[v0], g.read32(c.r[v0].w[0] + combate::camara));
            set32(c.r[v0], c.r[v0].w[0] + camara::controlador);
            g.write32(object + 80u, c.r[v0].w[0]);
            set32(c.r[v0], g.read32(source + 1976u));
            g.write32(object + 112u, c.r[v0].w[0]);
            set32(c.r[v0], g.read32(static_cast<std::uint32_t>(first) + 3520u));
            g.write32(object + 116u, c.r[v0].w[0]);
            set32(c.r[v0], g.read32(static_cast<std::uint32_t>(second) + 3520u));
            g.write32(object + 120u, c.r[v0].w[0]);
            c.r[a1].d[0] = g.read16(static_cast<std::uint32_t>(first) + luchador::id_personaje);
            c.r[a2].d[0] = g.read16(static_cast<std::uint32_t>(second) + luchador::id_personaje);
            g.cycles(16);
            c.r[a0].d[0] = saved3;
            co_await g.invoke(0x001D50F0u, 0x002B3A44u);
            set32(c.r[v1], 1u);
            g.write8(object + 356u, static_cast<std::uint8_t>(c.r[v1].w[0]));
            g.cycles(2);
        }
    }
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_0029AB00: sin el byte +17080 y sin +17218 con +17298 llama a 0029BA40; con ellos, si el byte +1024 no es cero
// pasa a 0029DE50 la mitad en 0x0046F898 como float y si es cero retorna sin llamar.
Task fighter_update_guard_break_0112_0029AB00(Guest &g) {
    Cpu &c = *g.c;
    c.r[v1].d[0] = g.read8(c.r[a0].w[0] + 17080u);
    g.cycles(5);
    if (c.r[v1].d[0] != 0u) {
        g.cycles(2);
        c.r[v1].d[0] = 1u;
        co_await g.loop(0x0029AB30u);
    } else {
        bool clear = true;
        c.r[v1].d[0] = g.read8(c.r[a0].w[0] + 17218u);
        g.cycles(3);
        if (c.r[v1].d[0] != 0u) {
            c.r[v1].d[0] = g.read8(c.r[a0].w[0] + 17298u);
            g.cycles(3);
            if (c.r[v1].d[0] != 0u) {
                c.r[v1].d[0] = 1u;
                g.cycles(1);
                clear = false;
            }
        }
        if (clear) {
            g.cycles(2);
            c.r[v1].d[0] = 0u;
            co_await g.loop(0x0029AB30u);
        }
    }
    c.r[v1].d[0] = c.r[v1].d[0] & 0xFFu;
    g.cycles(3);
    if (c.r[v1].d[0] == 0u) {
        g.cycles(2);
        co_await g.invoke(0x0029BA40u, 0x0029ABA8u);
        g.cycles(2);
        co_await g.loop(0x0029AB88u);
    } else {
        c.r[v1].d[0] = g.read8(c.r[a0].w[0] + 1024u);
        g.cycles(3);
        if (c.r[v1].d[0] == 0u) {
            g.cycles(1);
            g.cycles(2);
            co_return c.r[v0].d[0];
        }
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x00470000u);
        c.r[v0].d[0] = g.read16(c.r[v0].w[0] - 1896u);
        g.cycles(4);
        if (c.r[v0].sd[0] >= 0) {
            c.f[0] = c.r[v0].w[0];
            g.cycles(3);
            c.f[12] = fp::cvt_s_w(c.f[0]);
        } else {
            set32(c.r[v1], c.r[v0].w[0] >> 1);
            c.r[v0].d[0] = c.r[v0].d[0] & 1u;
            c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
            c.f[0] = c.r[v1].w[0];
            c.f[12] = fp::cvt_s_w(c.f[0]);
            c.f[12] = fp::ee::add(c.fcr31, c.f[12], c.f[12]);
            g.cycles(7);
        }
        g.cycles(2);
        c.r[a1].d[0] = 0u;
        co_await g.invoke(0x0029DE50u, 0x0029AB88u);
    }
    g.cycles(2);
    g.cycles(2);
    co_return c.r[v0].d[0];
}

// FUN_00297490: con la accion distinta de 1284 sube tiempo_invulnerable a 10.0 si esta por debajo; reinicia +17748 a
// +17758 y, con el byte +1024 distinto de cero, segun +16818 llama a 002973B0 (1281, 1284, 1282) o a 00297420
// (1280).
Task fighter_update_ground_hit_00297490(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = c.r[a0].w[0];
    set32(c.r[v1], 1284u);
    c.r[a1].d[0] = g.read16(self + luchador::accion);
    g.cycles(6);
    if (c.r[a1].d[0] != c.r[v1].d[0]) {
        const std::uint32_t invulnerable = g.read32(self + luchador::tiempo_invulnerable);
        c.r[v1].sd[0] = static_cast<std::int32_t>(0x41200000u);
        c.f[0] = c.r[v1].w[0];
        fpu_compare(c, fp::key(invulnerable) < fp::key(c.f[0]));
        g.cycles(7);
        if ((c.fcr31 & kFpuCondition) != 0u) {
            g.write32(self + luchador::tiempo_invulnerable, c.f[0]);
            g.cycles(1);
        }
    }
    g.write32(self + 17748u, 0u);
    set32(c.r[v1], 1u);
    g.write32(self + 17752u, 0u);
    g.write8(self + 17756u, 0u);
    g.write8(self + 17757u, 0u);
    g.write16(self + luchador::bba_pedido, 0u);
    g.write8(self + 17105u, static_cast<std::uint8_t>(c.r[v1].w[0]));
    c.r[v1].d[0] = g.read8(self + luchador::animacion_terminada);
    g.cycles(10);
    if (c.r[v1].d[0] != 0u) {
        c.r[a1].d[0] = g.read16(self + luchador::accion);
        set32(c.r[v1], 1281u);
        g.cycles(4);
        if (c.r[a1].d[0] != c.r[v1].d[0]) {
            set32(c.r[v1], 1284u);
            g.cycles(3);
            if (c.r[a1].d[0] != c.r[v1].d[0]) {
                set32(c.r[v1], 1282u);
                g.cycles(3);
                if (c.r[a1].d[0] != c.r[v1].d[0]) {
                    set32(c.r[v1], 1280u);
                    g.cycles(3);
                    if (c.r[a1].d[0] != c.r[v1].d[0]) {
                        g.cycles(2);
                        g.cycles(2);
                        co_return c.r[v0].d[0];
                    }
                    g.cycles(2);
                    co_await g.invoke(0x00297420u, 0x00297534u);
                    g.cycles(2);
                    g.cycles(1);
                    g.cycles(2);
                    co_return c.r[v0].d[0];
                }
            }
        }
        g.cycles(2);
        co_await g.invoke(0x002973B0u, 0x00297544u);
    }
    g.cycles(1);
    g.cycles(2);
    co_return c.r[v0].d[0];
}

// FUN_00293DB0: con +1078 de 29 en adelante llama a la entrada +212 de la tabla en +468 con (60.0 - +16868) / 60.0; si +16868
// pasa de 60.0 llama a 00293EE0.
Task fighter_update_vanish_0B00_00293DB0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t saved0 = c.r[a0].d[0];
    const std::uint32_t self = static_cast<std::uint32_t>(saved0);
    c.r[a0].d[0] = g.read16(c.r[a0].w[0] + 1078u);
    c.r[v1].d[0] = c.r[a0].sd[0] < 29 ? 1u : 0u;
    g.cycles(8);
    if (c.r[v1].d[0] != 0u) {
        g.cycles(2);
        c.r[v1].d[0] = 0u;
        co_await g.loop(0x00293DE8u);
    } else {
        const bool low = c.r[a0].sd[0] < 38;
        g.cycles(3);
        if (low) {
            g.cycles(2);
            c.r[v1].d[0] = 1u;
        } else {
            c.r[v1].d[0] = 2u;
            g.cycles(1);
        }
    }
    c.r[v1].d[0] = c.r[v1].d[0] & 0xFFFFu;
    c.r[v1].d[0] = c.r[v1].d[0] < 1u ? 1u : 0u;
    g.cycles(5);
    std::uint32_t timer = 0;
    if (c.r[v1].d[0] == 0u) {
        c.f[0] = g.read32(self + 16868u);
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x42700000u);
        const std::uint32_t sixty = c.r[v0].w[0];
        set32(c.r[a0], self + 192u);
        c.f[0] = fp::ee::sub(c.fcr31, sixty, c.f[0]);
        c.f[0] = fp::ee::div(c.fcr31, c.f[0], sixty);
        g.write32(c.r[sp].w[0] + 44u, c.f[0]);
        const std::uint32_t table = g.read32(self + 468u);
        const std::uint32_t target = g.read32(table + 212u);
        g.cycles(11);
        set32(c.r[a1], c.r[sp].w[0] + 44u);
        co_await g.invoke(target, 0x00293E54u);
        g.cycles(2);
        timer = g.read32(self + 16868u);
        co_await g.loop(0x00293E00u);
    } else {
        timer = g.read32(self + 16868u);
        g.cycles(1);
    }
    c.r[v1].sd[0] = static_cast<std::int32_t>(0x42700000u);
    c.f[0] = c.r[v1].w[0];
    fpu_compare(c, fp::key(timer) <= fp::key(c.f[0]));
    g.cycles(6);
    if ((c.fcr31 & kFpuCondition) == 0u) {
        g.cycles(2);
        c.r[a0].d[0] = saved0;
        co_await g.invoke(0x00293EE0u, 0x00293E64u);
        g.cycles(2);
        co_await g.loop(0x00293E18u);
    }
    g.cycles(2);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_002B1750: con a0 distinto de cero escribe las tablas de 0x004Cxxxx en +56, +20 y +36, llama a la entrada +180, escribe
// el segundo juego, llama otra vez y a 00136DC0; con a1 positivo llama a 00100400. Devuelve a0.
Task func_002B1750(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t saved1 = c.r[a0].d[0];
    const std::uint32_t object = static_cast<std::uint32_t>(saved1);
    g.cycles(7);
    const bool null = saved1 == 0u;
    const std::uint64_t saved0 = c.r[a1].d[0];
    if (!null) {
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x004D0000u);
        c.r[v1].sd[0] = static_cast<std::int32_t>(0x004D0000u);
        set32(c.r[v0], c.r[v0].w[0] - 18480u);
        set32(c.r[v1], c.r[v1].w[0] - 18472u);
        g.write32(object + 56u, c.r[v0].w[0]);
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x004D0000u);
        g.write32(object + 20u, c.r[v1].w[0]);
        set32(c.r[v0], c.r[v0].w[0] - 18460u);
        g.write32(object + 36u, c.r[v0].w[0]);
        std::uint32_t table = g.read32(c.r[a0].w[0] + 56u);
        std::uint32_t target = g.read32(table + 180u);
        g.cycles(13);
        co_await g.invoke(target, 0x002B17A0u);
        g.cycles(2);
        if (saved1 != 0u) {
            c.r[v0].sd[0] = static_cast<std::int32_t>(0x004D0000u);
            c.r[v1].sd[0] = static_cast<std::int32_t>(0x004D0000u);
            set32(c.r[v0], c.r[v0].w[0] - 18720u);
            set32(c.r[v1], c.r[v1].w[0] - 18712u);
            g.write32(object + 56u, c.r[v0].w[0]);
            c.r[v0].sd[0] = static_cast<std::int32_t>(0x004D0000u);
            g.write32(object + 20u, c.r[v1].w[0]);
            set32(c.r[v0], c.r[v0].w[0] - 18700u);
            g.write32(object + 36u, c.r[v0].w[0]);
            table = g.read32(object + 56u);
            target = g.read32(table + 180u);
            g.cycles(13);
            c.r[a0].d[0] = saved1;
            co_await g.invoke(target, 0x002B17DCu);
            c.r[a0].d[0] = saved1;
            g.cycles(3);
            c.r[a1].d[0] = 0u;
            co_await g.invoke(0x00136DC0u, 0x002B17E8u);
        }
        c.r[v0].d[0] = saved0 << 48;
        c.r[v0].sd[0] = c.r[v0].sd[0] >> 48;
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            c.r[a0].d[0] = saved1;
            co_await g.invoke(0x00100400u, 0x002B1800u);
        }
    }
    c.r[v0].d[0] = saved1;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_002B1B30: con +65 en cero y +16928 de lo que devuelve 002B15F0, consulta 002ABF40, 002AC2C0, 002AC240, 002AC040 y
// 002ABFC0 con la mitad en +76; si todas dan lo pedido llama a 00294800 y devuelve su byte bajo.
Task func_002B1B30(Guest &g) {
    Cpu &c = *g.c;
    c.r[v0].d[0] = g.read8(c.r[a0].w[0] + 65u);
    g.cycles(7);
    const bool clear = c.r[v0].d[0] == 0u;
    const std::uint64_t saved1 = c.r[a0].d[0];
    const std::uint32_t self = static_cast<std::uint32_t>(saved1);
    if (!clear) {
        c.r[v0].d[0] = 0u;
        g.cycles(1);
        g.cycles(2);
        g.cycles(4);
        co_return c.r[v0].d[0];
    }
    g.cycles(2);
    co_await g.invoke(0x002B15F0u, 0x002B1B60u);
    c.r[v0].d[0] = g.read8(c.r[v0].w[0] + 16928u);
    g.cycles(3);
    if (c.r[v0].d[0] == 0u) {
        g.cycles(2);
        c.r[v0].d[0] = 0u;
        co_await g.loop(0x002B1B50u);
        g.cycles(2);
    } else {
        c.r[a0].d[0] = g.read16(self + 76u);
        g.cycles(3);
        std::uint64_t result = 0;
        co_await g.invoke(0x002ABF40u, 0x002B1B80u);
        c.r[v0].d[0] = c.r[v0].d[0] & 0xFFu;
        g.cycles(3);
        if (c.r[v0].d[0] == 0u) {
            g.cycles(2);
            c.r[a0].d[0] = g.read16(self + 76u);
            co_await g.invoke(0x002AC2C0u, 0x002B1B9Cu);
            g.cycles(2);
            bool done = false;
            if (c.r[v0].d[0] == 0u) {
                g.cycles(2);
                c.r[a0].d[0] = g.read16(self + 76u);
                co_await g.invoke(0x002AC240u, 0x002B1BACu);
                g.cycles(2);
                done = c.r[v0].d[0] == 0u;
            }
            if (!done) {
                g.cycles(2);
                c.r[a0].d[0] = g.read16(self + 76u);
                co_await g.invoke(0x002AC040u, 0x002B1BBCu);
                g.cycles(2);
                done = c.r[v0].d[0] == 0u;
            }
            if (!done) {
                g.cycles(2);
                c.r[a0].d[0] = g.read16(self + 76u);
                co_await g.invoke(0x002ABFC0u, 0x002B1BCCu);
                g.cycles(2);
                done = c.r[v0].d[0] == 0u;
            }
            if (!done) {
                g.cycles(2);
                c.r[a0].d[0] = saved1;
                co_await g.invoke(0x002B15F0u, 0x002B1BDCu);
                c.r[a0].d[0] = c.r[v0].d[0];
                g.cycles(3);
                c.r[a1].d[0] = 0u;
                co_await g.invoke(0x00294800u, 0x002B1BE8u);
                g.cycles(2);
                result = c.r[v0].d[0] & 0xFFu;
            }
            co_await g.loop(0x002B1B8Cu);
        }
        g.cycles(2);
        c.r[v0].d[0] = result & 0xFFu;
        co_await g.loop(0x002B1B50u);
        g.cycles(2);
        g.cycles(4);
        co_return c.r[v0].d[0];
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_002940A0: sin golpes_anulados pasa a 002B42E0 el resultado de 002B36D0 por f13; llama a 002B3670 con el f12
// original, pasa su resultado por f14 a 002B42D0 y entrega a 003B5210 ese mismo resultado, sin multiplicar,
// convertido a entero de 16 bits.
Task func_002940A0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t saved0 = c.r[a0].d[0];
    const std::uint32_t self = static_cast<std::uint32_t>(saved0);
    set32(c.r[v1], g.read32(c.r[gp].w[0] - 28968u));
    std::uint32_t second = c.f[13];
    const std::uint32_t third = c.f[14];
    c.r[v1].d[0] = g.read8(c.r[v1].w[0] + combate::golpes_anulados);
    g.cycles(13);
    const bool enabled = c.r[v1].d[0] == 0u;
    const std::uint32_t first = c.f[12];
    if (enabled) {
        g.cycles(2);
        co_await g.invoke(0x002B36D0u, 0x002940E4u);
        c.f[12] = fp::ee::mul(c.fcr31, c.f[0], second);
        g.cycles(3);
        set32(c.r[a0], self + 16224u);
        co_await g.invoke(0x002B42E0u, 0x002940F0u);
        g.cycles(2);
        c.f[12] = first;
        co_await g.invoke(0x002B3670u, 0x002940F8u);
        second = c.f[0];
        set32(c.r[a0], self + 16224u);
        g.cycles(4);
        c.f[12] = fp::ee::mul(c.fcr31, second, third);
        co_await g.invoke(0x002B42D0u, 0x00294108u);
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x4F000000u);
        c.f[0] = c.r[v0].w[0];
        fpu_compare(c, fp::key(c.f[0]) <= fp::key(second));
        g.cycles(6);
        if ((c.fcr31 & kFpuCondition) != 0u) {
            c.f[0] = fp::ee::sub(c.fcr31, second, c.f[0]);
            c.r[v0].sd[0] = static_cast<std::int32_t>(0x80000000u);
            c.f[0] = fp::cvt_w_s(c.f[0]);
            set32(c.r[a1], c.f[0]);
            c.r[a1].d[0] = c.r[a1].d[0] | c.r[v0].d[0];
            c.r[a1].d[0] = c.r[a1].d[0] & 0xFFFFu;
            g.cycles(7);
            g.cycles(2);
            set32(c.r[a0], self + 16532u);
            co_await g.invoke(0x003B5210u, 0x00294154u);
            g.cycles(2);
            co_await g.loop(0x002940D4u);
            g.cycles(2);
            g.cycles(6);
            co_return c.r[v0].d[0];
        }
        c.f[0] = fp::cvt_w_s(second);
        set32(c.r[a1], c.f[0]);
        g.cycles(4);
        c.r[a1].d[0] = c.r[a1].d[0] & 0xFFFFu;
        g.cycles(2);
        set32(c.r[a0], self + 16532u);
        co_await g.invoke(0x003B5210u, 0x00294154u);
        g.cycles(2);
        co_await g.loop(0x002940D4u);
    }
    g.cycles(2);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_00293FC0: con el byte +16532 distinto de cero llama a 003B50F0 con a0+16532 y un segundo argumento segun la accion:
// 2305 da 4; 512 da 2 o 3 segun a2; de 2049 a 2053 da 1 o 5 segun el byte bajo de a1; 2048 da 0; cualquier otra da 5.
Task func_00293FC0(Guest &g) {
    Cpu &c = *g.c;
    c.r[v1].d[0] = g.read8(c.r[a0].w[0] + 16532u);
    g.cycles(5);
    if (c.r[v1].d[0] != 0u) {
        c.r[v1].d[0] = g.read16(c.r[a0].w[0] + luchador::accion);
        set32(c.r[v0], accion_luchador::revive);
        g.cycles(4);
        const bool other = c.r[v1].d[0] != c.r[v0].d[0];
        c.r[a3].d[0] = 5u;
        bool direct = false; // sale con a1 ya puesto, sin copiar a3
        if (other) {
            const auto differs = [&](std::uint32_t code) {
                set32(c.r[v0], code);
                return c.r[v1].d[0] != c.r[v0].d[0];
            };
            bool more = differs(512u);
            g.cycles(3);
            if (more) {
                bool by_a1 = true; // decide a3 segun el byte bajo de a1
                more = differs(2053u);
                g.cycles(3);
                if (more) {
                    more = differs(2052u);
                    g.cycles(1);
                    g.cycles(2);
                    if (more) {
                        more = differs(2051u);
                        g.cycles(3);
                    }
                    if (more) {
                        more = differs(2050u);
                        g.cycles(3);
                    }
                    if (more) {
                        more = differs(2049u);
                        g.cycles(3);
                    }
                    if (more) {
                        by_a1 = false;
                        more = differs(2048u);
                        g.cycles(3);
                        g.cycles(2);
                        if (more) {
                            c.r[a1].d[0] = c.r[a3].d[0];
                            direct = true;
                        } else {
                            c.r[a3].d[0] = 0u;
                        }
                    }
                }
                if (by_a1) {
                    c.r[v0].d[0] = c.r[a1].d[0] & 0xFFu;
                    g.cycles(3);
                    if (c.r[v0].d[0] == 0u) {
                        g.cycles(2);
                        c.r[a3].d[0] = 1u;
                    } else {
                        g.cycles(2);
                        c.r[a3].d[0] = 5u;
                    }
                }
            } else {
                g.cycles(2);
                if (c.r[a2].d[0] != 0u) {
                    g.cycles(2);
                    c.r[a3].d[0] = 2u;
                } else {
                    g.cycles(2);
                    c.r[a3].d[0] = 3u;
                }
            }
        } else {
            c.r[a3].d[0] = 4u;
            g.cycles(1);
        }
        if (!direct) {
            c.r[a1].d[0] = c.r[a3].d[0];
            g.cycles(1);
        }
        g.cycles(2);
        set32(c.r[a0], c.r[a0].w[0] + 16532u);
        co_await g.invoke(0x003B50F0u, 0x0029408Cu);
    }
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_00298670: con +16868 menor que 35.0 pone a cero +16852, +17072 y +16964; si no, escribe a2 en +17072 y +16964
// y, con +17080, o con +17218 y +17298, y +1024 distinto de cero, pone a cero +16852 y llama a 002A0FD0 y 00297740.
Task fighter_update_airborne_wall_hit_0403_00298670(Guest &g) {
    Cpu &c = *g.c;
    c.r[v1].sd[0] = static_cast<std::int32_t>(0x420C0000u);
    set32(c.r[a2], 1u);
    c.f[0] = c.r[v1].w[0];
    g.write8(c.r[a0].w[0] + 166u, static_cast<std::uint8_t>(c.r[a2].w[0]));
    const std::uint64_t saved0 = c.r[a0].d[0];
    const std::uint32_t self = static_cast<std::uint32_t>(saved0);
    g.write32(self + 17748u, 0u);
    g.write32(self + 17752u, 0u);
    g.write8(self + 17756u, 0u);
    g.write8(self + 17757u, 0u);
    g.write16(self + 17758u, 0u);
    const std::uint32_t timer = g.read32(self + 16868u);
    fpu_compare(c, fp::key(timer) < fp::key(c.f[0]));
    g.cycles(18);
    const bool early = (c.fcr31 & kFpuCondition) != 0u;
    set32(c.r[a1], self + 16852u);
    if (early) {
        g.write32(c.r[a1].w[0], 0u);
        g.write8(self + 17072u, 0u);
        g.cycles(4);
        g.write16(self + 16964u, 0u);
        co_await g.loop(0x00298710u);
        g.cycles(2);
    } else {
        g.write8(self + 17072u, static_cast<std::uint8_t>(c.r[a2].w[0]));
        g.write16(self + 16964u, static_cast<std::uint16_t>(c.r[a2].w[0]));
        c.r[v1].d[0] = g.read8(self + 17080u);
        g.cycles(5);
        if (c.r[v1].d[0] != 0u) {
            g.cycles(2);
            c.r[v1].d[0] = c.r[a2].d[0] & 0xFFu;
            co_await g.loop(0x002986E8u);
        } else {
            c.r[v1].d[0] = g.read8(self + 17218u);
            g.cycles(3);
            bool none = c.r[v1].d[0] == 0u;
            if (!none) {
                c.r[v1].d[0] = g.read8(self + 17298u);
                g.cycles(3);
                none = c.r[v1].d[0] == 0u;
            }
            if (!none) {
                c.r[v1].d[0] = c.r[a2].d[0] & 0xFFu;
                g.cycles(1);
            } else {
                g.cycles(2);
                c.r[v1].d[0] = 0u;
                co_await g.loop(0x002986E8u);
            }
        }
        g.cycles(2);
        if (c.r[v1].d[0] == 0u) {
            g.cycles(1);
            g.cycles(3);
            co_return c.r[v0].d[0];
        }
        c.r[v1].d[0] = g.read8(self + 1024u);
        g.cycles(3);
        if (c.r[v1].d[0] == 0u) {
            g.cycles(1);
            g.cycles(3);
            co_return c.r[v0].d[0];
        }
        g.write32(c.r[a1].w[0], 0u);
        g.cycles(3);
        c.r[a0].d[0] = saved0;
        co_await g.invoke(0x002A0FD0u, 0x00298708u);
        g.cycles(2);
        c.r[a0].d[0] = saved0;
        co_await g.invoke(0x00297740u, 0x00298710u);
        g.cycles(2);
        g.cycles(3);
        co_return c.r[v0].d[0];
    }
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_002B26C0: si 002B2CE0 devuelve cero y +66 es cero, consulta 002ABF40 y con 002B15F0, 002AC1C0 y 0029B740 deja
// 1; con el resultado llama a 002B2AB0 o 002B2EB0 y devuelve el byte.
Task func_002B26C0(Guest &g) {
    Cpu &c = *g.c;
    g.cycles(6);
    const std::uint64_t saved0 = c.r[a0].d[0];
    const std::uint32_t self = static_cast<std::uint32_t>(saved0);
    co_await g.invoke(0x002B2CE0u, 0x002B26D8u);
    std::uint64_t saved1 = c.r[v0].d[0] & 0xFFu;
    g.cycles(3);
    if (saved1 == 0u) {
        c.r[v0].d[0] = g.read8(self + 66u);
        g.cycles(3);
        if (c.r[v0].d[0] != 0u) {
            c.r[v0].d[0] = 0u;
            g.cycles(1);
        } else {
            c.r[a0].d[0] = g.read16(self + 76u);
            g.cycles(3);
            saved1 = 0u;
            co_await g.invoke(0x002ABF40u, 0x002B2724u);
            g.cycles(2);
            if (c.r[v0].d[0] != 0u) {
                g.cycles(2);
                c.r[a0].d[0] = saved0;
                co_await g.invoke(0x002B15F0u, 0x002B273Cu);
                c.r[a0].d[0] = g.read16(self + 76u);
                g.cycles(3);
                saved1 = c.r[v0].d[0];
                co_await g.invoke(0x002AC1C0u, 0x002B2748u);
                c.r[a0].d[0] = saved1;
                c.r[a1].d[0] = c.r[v0].d[0];
                g.cycles(4);
                set32(c.r[a2], 1u);
                co_await g.invoke(0x0029B740u, 0x002B2758u);
                g.cycles(2);
                saved1 = 1u;
                co_await g.loop(0x002B272Cu);
            }
            g.cycles(2);
            c.r[v0].d[0] = saved1 & 0xFFu;
            co_await g.loop(0x002B26F4u);
        }
        saved1 = c.r[v0].d[0] & 0xFFu;
        g.cycles(1);
    }
    c.r[v0].d[0] = saved1 & 0xFFu;
    g.cycles(3);
    if (c.r[v0].d[0] == 0u) {
        c.r[a0].d[0] = saved0;
        g.cycles(3);
        set32(c.r[a1], 1u);
        co_await g.invoke(0x002B2AB0u, 0x002B276Cu);
        g.cycles(2);
        saved1 = c.r[v0].d[0] & 0xFFu;
        co_await g.loop(0x002B2704u);
    }
    c.r[v0].d[0] = saved1 & 0xFFu;
    g.cycles(3);
    if (c.r[v0].d[0] == 0u) {
        g.cycles(2);
        c.r[a0].d[0] = saved0;
        co_await g.invoke(0x002B2EB0u, 0x002B277Cu);
        g.cycles(2);
        co_await g.loop(0x002B2710u);
    }
    g.cycles(2);
    c.r[v0].d[0] = saved1;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_00290360: llama a 00136ED0, 0013F640, 00161610 y 00161460, escribe las tablas de 0x004Cxxxx y 0x004Dxxxx y deja sus
// campos iniciales. Devuelve a0.
Task func_00290360(Guest &g) {
    Cpu &c = *g.c;
    set32(c.r[a1], 1536u);
    g.cycles(6);
    const std::uint64_t saved0 = c.r[a0].d[0];
    const std::uint32_t self = static_cast<std::uint32_t>(saved0);
    co_await g.invoke(0x00136ED0u, 0x00290378u);
    g.cycles(2);
    set32(c.r[a0], self + 60u);
    co_await g.invoke(0x0013F640u, 0x00290380u);
    g.cycles(2);
    set32(c.r[a0], self + 104u);
    co_await g.invoke(0x00161610u, 0x00290388u);
    c.r[v1].sd[0] = static_cast<std::int32_t>(0x004C0000u);
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x004C0000u);
    set32(c.r[v1], c.r[v1].w[0] - 19936u);
    set32(c.r[v0], c.r[v0].w[0] - 19928u);
    g.write32(self + 56u, c.r[v1].w[0]);
    set32(c.r[a0], self + 160u);
    c.r[v1].sd[0] = static_cast<std::int32_t>(0x004C0000u);
    g.write32(self + 20u, c.r[v0].w[0]);
    set32(c.r[v1], c.r[v1].w[0] - 19916u);
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x004C0000u);
    set32(c.r[v0], c.r[v0].w[0] - 19856u);
    g.write32(self + 36u, c.r[v1].w[0]);
    g.write32(self + 72u, c.r[v0].w[0]);
    g.write32(self + 128u, 0u);
    g.write8(self + 132u, 0u);
    g.write32(self + 136u, 0u);
    g.write8(self + 140u, 0u);
    g.write8(self + 141u, 0u);
    g.write16(self + 142u, 0u);
    g.write16(self + 144u, 0u);
    g.write32(self + 148u, 0u);
    g.cycles(23);
    g.write32(self + 152u, 0u);
    co_await g.invoke(0x00161460u, 0x002903E4u);
    g.write16(self + 512u, 0u);
    c.r[v1].sd[0] = static_cast<std::int32_t>(0x004D0000u);
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x004D0000u);
    set32(c.r[v1], c.r[v1].w[0] - 19792u);
    g.write32(self + 516u, 0u);
    set32(c.r[v0], c.r[v0].w[0] - 19784u);
    g.write32(self + 56u, c.r[v1].w[0]);
    c.r[v1].sd[0] = static_cast<std::int32_t>(0x004D0000u);
    g.write32(self + 20u, c.r[v0].w[0]);
    set32(c.r[v1], c.r[v1].w[0] - 19772u);
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x004D0000u);
    g.write32(self + 36u, c.r[v1].w[0]);
    set32(c.r[v0], c.r[v0].w[0] - 19712u);
    g.write32(self + 72u, c.r[v0].w[0]);
    c.r[v1].d[0] = 65535u;
    g.write16(self + 528u, static_cast<std::uint16_t>(c.r[v1].w[0]));
    c.r[v0].d[0] = saved0;
    g.write32(self + 532u, 0u);
    g.cycles(22);
    co_return c.r[v0].d[0];
}

// FUN_00293EE0: reinicia +32 a +40, la escala de tiempo (1.0), el estado de vida y los golpes seguidos y llama a la entrada
// +184; sin sin_entrada llama a 002B0BE0 y a la entrada +76 del objeto que sale.
Task func_00293EE0(Guest &g) {
    Cpu &c = *g.c;
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x3F800000u);
    set32(c.r[a1], 1u);
    g.write32(c.r[a0].w[0] + 40u, 0u);
    const std::uint64_t saved0 = c.r[a0].d[0];
    const std::uint32_t self = static_cast<std::uint32_t>(saved0);
    g.write32(self + 36u, 0u);
    g.write8(self + 32u, 0u);
    g.write32(self + luchador::escala_tiempo, c.r[v0].w[0]);
    g.write32(self + 40u, 0u);
    g.write32(self + 36u, 0u);
    g.write8(self + 32u, 0u);
    g.write32(self + luchador::escala_tiempo, c.r[v0].w[0]);
    g.write32(self + luchador::estado_vida, 0u);
    g.write16(self + luchador::golpes_seguidos, 0u);
    g.write16(self + 17636u, 0u);
    const std::uint32_t table = g.read32(self + 468u);
    const std::uint32_t target = g.read32(table + 184u);
    g.cycles(21);
    set32(c.r[a0], self + 192u);
    co_await g.invoke(target, 0x00293F34u);
    set32(c.r[v1], g.read32(c.r[gp].w[0] - 28968u));
    c.r[v1].d[0] = g.read8(c.r[v1].w[0] + combate::sin_entrada);
    g.cycles(4);
    if (c.r[v1].d[0] == 0u) {
        g.cycles(2);
        c.r[a0].d[0] = saved0;
        co_await g.invoke(0x002B0BE0u, 0x00293F80u);
        set32(c.r[v1], g.read32(c.r[gp].w[0] - 28968u));
        c.r[v0].d[0] = c.r[v0].d[0] & 0xFFFFu;
        set32(c.r[v0], c.r[v0].w[0] << 2);
        set32(c.r[v0], c.r[v0].w[0] + c.r[v1].w[0]);
        set32(c.r[a0], g.read32(c.r[v0].w[0] + 140u));
        const std::uint32_t other = g.read32(c.r[a0].w[0] + 144u);
        const std::uint32_t method = g.read32(other + 76u);
        g.cycles(9);
        set32(c.r[a1], 1u);
        co_await g.invoke(method, 0x00293FA4u);
        g.cycles(2);
        set32(c.r[a0], g.read32(c.r[gp].w[0] - 28968u));
        co_await g.loop(0x00293F48u);
    } else {
        set32(c.r[a0], g.read32(c.r[gp].w[0] - 28968u));
        g.cycles(1);
    }
    c.r[v1].d[0] = g.read8(c.r[a0].w[0] + 2234u);
    g.cycles(3);
    if (c.r[v1].d[0] == 0u) {
        c.r[v1].d[0] = g.read16(self + 16838u);
        c.r[v1].d[0] = c.r[v1].d[0] & 1u;
        g.cycles(4);
        if (c.r[v1].d[0] != 0u) {
            set32(c.r[v1], 1u);
            g.write8(c.r[a0].w[0] + 2239u, static_cast<std::uint8_t>(c.r[v1].w[0]));
            g.cycles(2);
        }
        g.write16(self + 16838u, 0u);
        g.cycles(3);
    } else {
        g.cycles(1);
    }
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_002A6870: limita f12 a 200.0 y lo guarda en +16316, llama a 0028DBD0 y 0029DE50; con +1078 de 29 en adelante llama a
// la entrada +212; deja en 1 los bytes +17216, +17217, +17296 y +17297.
Task func_002A6870(Guest &g) {
    Cpu &c = *g.c;
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x43480000u);
    c.f[0] = c.r[v0].w[0];
    fpu_compare(c, fp::key(c.f[12]) <= fp::key(c.f[0]));
    g.cycles(8);
    const bool below = (c.fcr31 & kFpuCondition) != 0u;
    const std::uint64_t saved0 = c.r[a0].d[0];
    const std::uint32_t self = static_cast<std::uint32_t>(saved0);
    if (!below) {
        c.f[12] = c.f[0];
        g.cycles(1);
    }
    g.write32(self + 16316u, c.f[12]);
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x3F800000u);
    g.write32(self + 16492u, c.r[v0].w[0]);
    set32(c.r[a0], self + 192u);
    g.cycles(6);
    g.write32(self + 16496u, c.r[v0].w[0]);
    co_await g.invoke(0x0028DBD0u, 0x002A68ACu);
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x40800000u);
    c.r[a0].d[0] = saved0;
    c.f[12] = c.r[v0].w[0];
    g.cycles(5);
    c.r[a1].d[0] = 0u;
    co_await g.invoke(0x0029DE50u, 0x002A68C0u);
    c.r[a0].d[0] = g.read16(self + 1078u);
    c.r[v1].d[0] = c.r[a0].sd[0] < 29 ? 1u : 0u;
    g.cycles(4);
    if (c.r[v1].d[0] != 0u) {
        g.cycles(2);
        c.r[v1].d[0] = 0u;
        co_await g.loop(0x002A68E8u);
    } else {
        const bool low = c.r[a0].sd[0] < 38;
        g.cycles(3);
        if (low) {
            g.cycles(2);
            c.r[v1].d[0] = 1u;
        } else {
            c.r[v1].d[0] = 2u;
            g.cycles(1);
        }
    }
    c.r[v1].d[0] = c.r[v1].d[0] & 0xFFFFu;
    c.r[v1].d[0] = c.r[v1].d[0] < 1u ? 1u : 0u;
    g.cycles(5);
    if (c.r[v1].d[0] == 0u) {
        const std::uint32_t table = g.read32(self + 468u);
        set32(c.r[a0], self + 192u);
        const std::uint32_t target = g.read32(table + 212u);
        g.cycles(5);
        set32(c.r[a1], c.r[gp].w[0] - 30540u);
        co_await g.invoke(target, 0x002A6934u);
        g.cycles(2);
        set32(c.r[v1], 1u);
        co_await g.loop(0x002A6900u);
    } else {
        set32(c.r[v1], 1u);
        g.cycles(1);
    }
    const std::uint8_t one = static_cast<std::uint8_t>(c.r[v1].w[0]);
    g.write8(self + 17216u, one);
    g.write8(self + 17296u, one);
    g.write8(self + 17217u, one);
    g.write8(self + 17297u, one);
    g.cycles(6);
    g.write16(self + 16838u, 0u);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_00299050: con +16972 en cero llama a 002A6B00; llama a 002A60C0 y 0029E440, con +16904 distinto de cero a
// 001F9EA0 y despues a 002A6AA0; si lo leido de 0x00470068 es 0.0 escribe 0.0 en tiempo_invulnerable, y si no, lo
// sube hasta lo leido.
Task fighter_enter_airborne_0406_00299050(Guest &g) {
    Cpu &c = *g.c;
    c.r[v0].d[0] = g.read8(c.r[a0].w[0] + 16972u);
    g.cycles(6);
    const bool busy = c.r[v0].d[0] != 0u;
    const std::uint64_t saved0 = c.r[a0].d[0];
    const std::uint32_t self = static_cast<std::uint32_t>(saved0);
    if (!busy) {
        g.cycles(2);
        set32(c.r[a1], 2u);
        co_await g.invoke(0x002A6B00u, 0x00299070u);
        g.cycles(2);
        c.r[a0].d[0] = saved0;
    } else {
        c.r[a0].d[0] = saved0;
        g.cycles(1);
    }
    g.cycles(2);
    co_await g.invoke(0x002A60C0u, 0x002990ECu);
    c.r[v0].d[0] = 0u;
    set32(c.r[a2], 1030u);
    c.r[a3].d[0] = c.r[v0].d[0] << 48;
    set32(c.r[a1], 5u);
    c.r[a3].d[0] = static_cast<std::uint64_t>(c.r[a3].sd[0] >> 48);
    g.cycles(7);
    c.r[a0].d[0] = saved0;
    co_await g.invoke(0x0029E440u, 0x00299108u);
    c.r[a2].d[0] = g.read16(self + 16904u);
    g.cycles(3);
    if (c.r[a2].d[0] == 0u) {
        co_await g.loop(0x00299094u);
    } else {
        g.cycles(2);
        set32(c.r[v0], g.read32(self + 16908u));
        co_await g.loop(0x00299078u);
        g.cycles(2);
        if (c.r[v0].d[0] != 0u) {
            set32(c.r[a0], c.r[v0].w[0] + 192u);
            g.cycles(3);
            c.r[a1].d[0] = saved0;
            co_await g.invoke(0x001F9EA0u, 0x0029908Cu);
            g.write16(self + 16904u, 0u);
            g.write32(self + 16908u, 0u);
            g.cycles(2);
        }
    }
    c.f[12] = 0u;
    c.r[a0].d[0] = saved0;
    set32(c.r[a1], 1260u);
    g.cycles(5);
    c.r[a2].d[0] = 0u;
    co_await g.invoke(0x002A6AA0u, 0x002990A8u);
    c.r[v1].sd[0] = static_cast<std::int32_t>(0x00470000u);
    const std::uint32_t limit = g.read32(c.r[v1].w[0] + 104u);
    c.f[0] = 0u;
    fpu_compare(c, fp::key(c.f[0]) == fp::key(limit));
    g.cycles(7);
    if ((c.fcr31 & kFpuCondition) != 0u) {
        g.cycles(2);
        g.write32(self + luchador::tiempo_invulnerable, c.f[0]);
        co_await g.loop(0x002990D8u);
    } else {
        c.f[0] = g.read32(self + luchador::tiempo_invulnerable);
        fpu_compare(c, fp::key(c.f[0]) < fp::key(limit));
        g.cycles(4);
        if ((c.fcr31 & kFpuCondition) != 0u) {
            g.write32(self + luchador::tiempo_invulnerable, limit);
            g.cycles(1);
        }
    }
    g.cycles(2);
    g.write8(self + 16961u, 0u);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_0029ABC0: si la accion no es la de gp-30460, reinicia +32 a +40 y la escala de tiempo y llama a 002A74B0,
// 0029E440, 002A6AA0, 0028F6B0 y 0029F3F0; si lo leido de 0x00470070 es 0.0 escribe 0.0 en tiempo_invulnerable, y si
// no, lo sube hasta lo leido.
Task fighter_enter_guard_break_0112_0029ABC0(Guest &g) {
    Cpu &c = *g.c;
    c.r[a1].d[0] = g.read16(c.r[gp].w[0] - 30460u);
    c.r[v1].d[0] = g.read16(c.r[a0].w[0] + luchador::accion);
    g.cycles(7);
    const bool other = c.r[a1].d[0] != c.r[v1].d[0];
    const std::uint64_t saved0 = c.r[a0].d[0];
    const std::uint32_t self = static_cast<std::uint32_t>(saved0);
    if (!other) {
        g.cycles(2);
        g.cycles(3);
        co_return c.r[v0].d[0];
    }
    g.write32(self + 40u, 0u);
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x3F800000u);
    g.write32(self + 36u, 0u);
    set32(c.r[a1], 40u);
    g.write8(self + 32u, 0u);
    set32(c.r[a2], 1u);
    g.cycles(8);
    g.write32(self + luchador::escala_tiempo, c.r[v0].w[0]);
    co_await g.invoke(0x002A74B0u, 0x0029AC04u);
    c.r[v0].d[0] = 0u;
    set32(c.r[a2], 274u);
    c.r[a3].d[0] = c.r[v0].d[0] << 48;
    set32(c.r[a1], 4u);
    c.r[a3].d[0] = static_cast<std::uint64_t>(c.r[a3].sd[0] >> 48);
    g.cycles(7);
    c.r[a0].d[0] = saved0;
    co_await g.invoke(0x0029E440u, 0x0029AC20u);
    c.f[12] = 0u;
    c.r[a0].d[0] = saved0;
    set32(c.r[a1], 1160u);
    g.cycles(5);
    c.r[a2].d[0] = 0u;
    co_await g.invoke(0x002A6AA0u, 0x0029AC34u);
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x00470000u);
    const std::uint32_t limit = g.read32(c.r[v0].w[0] + 112u);
    c.f[0] = 0u;
    fpu_compare(c, fp::key(c.f[0]) == fp::key(limit));
    g.cycles(7);
    if ((c.fcr31 & kFpuCondition) != 0u) {
        g.cycles(2);
        g.write32(self + luchador::tiempo_invulnerable, c.f[0]);
        co_await g.loop(0x0029AC64u);
    } else {
        c.f[0] = g.read32(self + luchador::tiempo_invulnerable);
        fpu_compare(c, fp::key(c.f[0]) < fp::key(limit));
        g.cycles(4);
        if ((c.fcr31 & kFpuCondition) != 0u) {
            g.write32(self + luchador::tiempo_invulnerable, limit);
            g.cycles(1);
        }
    }
    g.cycles(2);
    set32(c.r[a0], self + 15104u);
    co_await g.invoke(0x0028F6B0u, 0x0029AC6Cu);
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x3F800000u);
    set32(c.r[v1], 1u);
    c.f[12] = c.r[v0].w[0];
    g.write8(self + 15108u, static_cast<std::uint8_t>(c.r[v1].w[0]));
    g.cycles(6);
    c.r[a0].d[0] = saved0;
    co_await g.invoke(0x0029F3F0u, 0x0029AC84u);
    g.write8(self + 16961u, 0u);
    g.cycles(3);
    g.write8(self + 16984u, 0u);
    co_await g.loop(0x0029ABDCu);
    g.cycles(2);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

}  // namespace

// Lote 22 (2026-12-14, pc1).
namespace {

// FUN_00297550 / 00297740 / 00297840: llaman a 002A74B0 (a1 = 37, a2 = 1), 0029E440 (a1 = 6, a2 = Action) y 002A6AA0
// (a1 = Anim); escriben +1760, +1761, +16928, +17104 y +16984, multiplican +16232 por 0.1 y, con +16620 distinto de cero,
// llaman a la entrada +220 de la tabla en +56. Con CheckBack distinto de cero antes llaman a 00298100 y salen si da distinto
// de cero.
template <std::uint32_t Action, std::uint32_t Anim, std::uint32_t MessageBack, std::uint32_t ActionBack, std::uint32_t AnimBack,
          std::uint32_t MethodBack, std::uint32_t CheckBack>
Task reset_into_action(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t saved = c.r[a0].d[0];
    const std::uint32_t self = static_cast<std::uint32_t>(saved);
    if constexpr (CheckBack != 0u) {
        g.cycles(5);
        co_await g.invoke(0x00298100u, CheckBack);
        g.cycles(2);
        if (c.r[v0].d[0] != 0u) {
            g.cycles(4);
            co_return c.r[v0].d[0];
        }
        c.r[a0].d[0] = saved;
        set32(c.r[a1], 37u);
        g.cycles(4);
        set32(c.r[a2], 1u);
    } else {
        set32(c.r[a1], 37u);
        set32(c.r[a2], 1u);
        g.cycles(7);
    }
    co_await g.invoke(0x002A74B0u, MessageBack);
    c.r[v0].d[0] = 0u;
    set32(c.r[a2], Action);
    c.r[a3].d[0] = 0u;
    set32(c.r[a1], 6u);
    g.cycles(7);
    c.r[a0].d[0] = saved;
    co_await g.invoke(0x0029E440u, ActionBack);
    c.f[12] = 0u;
    c.r[a0].d[0] = saved;
    set32(c.r[a1], Anim);
    g.cycles(5);
    c.r[a2].d[0] = 0u;
    co_await g.invoke(0x002A6AA0u, AnimBack);
    g.write8(self + 1760u, 0u);
    set32(c.r[a0], 1u);
    g.write8(self + 1761u, static_cast<std::uint8_t>(c.r[a0].w[0]));
    c.r[v1].sd[0] = static_cast<std::int32_t>(0x3DCC0000u);
    g.write8(self + 16928u, 0u);
    c.r[v1].d[0] = c.r[v1].d[0] | 52429u;  // 0.1
    const std::uint32_t scale = g.read32(self + 16232u);
    c.f[0] = c.r[v1].w[0];
    c.f[0] = fp::ee::mul(c.fcr31, c.f[0], scale);
    g.write32(self + 16232u, c.f[0]);
    g.write8(self + 17104u, static_cast<std::uint8_t>(c.r[a0].w[0]));
    set32(c.r[a0], g.read32(self + luchador::control));
    g.cycles(15);
    if (c.r[a0].d[0] != 0u) {
        c.r[a1].sd[0] = static_cast<std::int32_t>(0x00470000u);
        set32(c.r[a1], c.r[a1].w[0] - 3012u);
        c.r[v0].d[0] = g.read16(c.r[a1].w[0] + 2u);
        g.cycles(5);
        c.f[0] = c.r[v0].w[0];  // lhu: nunca negativo
        g.cycles(3);
        c.f[12] = fp::cvt_s_w(c.f[0]);
        const std::uint32_t table = g.read32(c.r[a0].w[0] + 56u);
        const std::uint32_t target = g.read32(table + 220u);
        g.cycles(4);
        c.r[a1].d[0] = g.read8(c.r[a1].w[0]);
        co_await g.invoke(target, MethodBack);
    }
    g.write8(self + 16984u, 0u);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

constexpr auto fighter_enter_ground_hit_0504_00297550 =
    reset_into_action<1284u, 1240u, 0x0029756Cu, 0x00297588u, 0x0029759Cu, 0x00297624u, 0u>;
constexpr auto fighter_enter_ground_hit_0501_00297740 =
    reset_into_action<1281u, 1080u, 0x0029776Cu, 0x00297788u, 0x0029779Cu, 0x00297824u, 0x00297754u>;
constexpr auto fighter_enter_ground_hit_0500_00297840 =
    reset_into_action<1280u, 1070u, 0x0029786Cu, 0x00297888u, 0x0029789Cu, 0x00297924u, 0x00297854u>;

// FUN_00297F00 / 00298000: ponen en 0 +40, +36 y +32 y la escala de tiempo en 1.0, llaman a 002A74B0 (a1 = 43), 0029E440
// (a1 = 2, a2 = Action) y 002A6AA0 (a1 = 190, f12 = 0), ponen +16928 en 0; el tiempo invulnerable queda en 0 si el u16 en
// 0x00470000 - Offset es 0 y, si no, sube hasta ese valor; llaman a 002A18F0 (a1 = 1, a2 = 47).
template <std::uint32_t Action, std::uint32_t Offset, std::uint32_t MessageBack, std::uint32_t ActionBack,
          std::uint32_t AnimBack, std::uint32_t ZeroResume, std::uint32_t LastBack>
Task enter_action_invulnerable(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t saved = c.r[a0].d[0];
    const std::uint32_t self = static_cast<std::uint32_t>(saved);
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x3F800000u);
    set32(c.r[a1], 43u);
    c.r[a2].d[0] = 0u;
    g.write32(self + 40u, 0u);
    g.write32(self + 36u, 0u);
    g.write8(self + 32u, 0u);
    g.cycles(12);
    g.write32(self + luchador::escala_tiempo, c.r[v0].w[0]);
    co_await g.invoke(0x002A74B0u, MessageBack);
    c.r[v0].d[0] = 0u;
    set32(c.r[a2], Action);
    c.r[a3].d[0] = 0u;
    set32(c.r[a1], 2u);
    g.cycles(7);
    c.r[a0].d[0] = saved;
    co_await g.invoke(0x0029E440u, ActionBack);
    c.f[12] = 0u;
    c.r[a0].d[0] = saved;
    set32(c.r[a1], 190u);
    g.cycles(5);
    c.r[a2].d[0] = 0u;
    co_await g.invoke(0x002A6AA0u, AnimBack);
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x00470000u);
    c.r[v0].d[0] = g.read16(c.r[v0].w[0] - Offset);
    g.cycles(4);
    g.write8(self + 16928u, 0u);
    c.f[0] = c.r[v0].w[0];  // lhu: nunca negativo
    g.cycles(3);
    std::uint32_t limit = fp::cvt_s_w(c.f[0]);
    c.f[0] = 0u;
    fpu_compare(c, fp::key(c.f[0]) == fp::key(limit));
    g.cycles(5);
    if ((c.fcr31 & kFpuCondition) != 0u) {
        g.cycles(2);
        g.write32(self + luchador::tiempo_invulnerable, c.f[0]);
        co_await g.loop(ZeroResume);
    } else {
        c.f[0] = g.read32(self + luchador::tiempo_invulnerable);
        fpu_compare(c, fp::key(c.f[0]) < fp::key(limit));
        g.cycles(4);
        if ((c.fcr31 & kFpuCondition) != 0u) {
            g.write32(self + luchador::tiempo_invulnerable, limit);
            g.cycles(1);
        }
    }
    c.r[a0].d[0] = saved;
    set32(c.r[a1], 1u);
    set32(c.r[a2], 47u);
    c.r[a3].d[0] = 0u;
    g.cycles(6);
    c.r[t0].d[0] = 0u;
    co_await g.invoke(0x002A18F0u, LastBack);
    g.cycles(2);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

constexpr auto fighter_enter_ground_recovery_0411_00297F00 = enter_action_invulnerable<1041u, 1800u, 0x00297F30u, 0x00297F4Cu, 0x00297F60u,
                                                         0x00297FC0u, 0x00297FD8u>;
constexpr auto fighter_enter_ground_recovery_0410_00298000 = enter_action_invulnerable<1040u, 1808u, 0x00298030u, 0x0029804Cu, 0x00298060u,
                                                         0x002980C0u, 0x002980D8u>;

// FUN_00299340: llama a 002A60C0 y 0029E440 (a1 = 5, a2 y a3 = a1 y el resultado extendidos a 16 bits); si el u16 en +16904
// y la palabra en +16908 no son cero llama a 001F9EA0 y pone los dos en 0; llama a 002A6AA0 (a1 = a2 de entrada, f12 = 0);
// escribe +1760 y +1761; el tiempo invulnerable queda en 0 si el float en 0x00470068 es 0 y, si no, sube hasta ese valor;
// pone en 0 +17072, +16961, +16964 y +16984.
Task fighter_enter_airborne_00299340(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t saved = c.r[a0].d[0];
    const std::uint32_t self = static_cast<std::uint32_t>(saved);
    const std::uint64_t first = c.r[a1].d[0];
    const std::uint64_t second = c.r[a2].d[0];
    g.cycles(9);
    co_await g.invoke(0x002A60C0u, 0x00299364u);
    c.r[v0].d[0] = 0u;
    c.r[a2].d[0] = first << 48;
    c.r[a3].d[0] = c.r[v0].d[0] << 48;
    c.r[a2].d[0] = static_cast<std::uint64_t>(c.r[a2].sd[0] >> 48);
    c.r[a3].d[0] = static_cast<std::uint64_t>(c.r[a3].sd[0] >> 48);
    set32(c.r[a1], 5u);
    g.cycles(8);
    c.r[a0].d[0] = saved;
    co_await g.invoke(0x0029E440u, 0x00299384u);
    c.r[a2].d[0] = g.read16(self + 16904u);
    g.cycles(3);
    if (c.r[a2].d[0] != 0u) {
        set32(c.r[v0], g.read32(self + 16908u));
        g.cycles(3);
        if (c.r[v0].d[0] != 0u) {
            set32(c.r[a0], c.r[v0].w[0] + 192u);
            g.cycles(3);
            c.r[a1].d[0] = saved;
            co_await g.invoke(0x001F9EA0u, 0x002993A8u);
            g.write16(self + 16904u, 0u);
            g.write32(self + 16908u, 0u);
            g.cycles(2);
        }
    }
    c.f[12] = 0u;
    c.r[a1].d[0] = second;
    c.r[a0].d[0] = saved;
    g.cycles(5);
    c.r[a2].d[0] = 0u;
    co_await g.invoke(0x002A6AA0u, 0x002993C4u);
    g.write8(self + 1760u, 0u);
    set32(c.r[v1], 1u);
    g.write8(self + 1761u, static_cast<std::uint8_t>(c.r[v1].w[0]));
    c.f[0] = 0u;
    c.r[v1].sd[0] = static_cast<std::int32_t>(0x00470000u);
    const std::uint32_t limit = g.read32(c.r[v1].w[0] + 104u);
    fpu_compare(c, fp::key(c.f[0]) == fp::key(limit));
    g.cycles(9);
    if ((c.fcr31 & kFpuCondition) != 0u) {
        g.cycles(2);
        g.write32(self + luchador::tiempo_invulnerable, c.f[0]);
        co_await g.loop(0x002993FCu);
    } else {
        c.f[0] = g.read32(self + luchador::tiempo_invulnerable);
        fpu_compare(c, fp::key(c.f[0]) < fp::key(limit));
        g.cycles(4);
        if ((c.fcr31 & kFpuCondition) != 0u) {
            g.write32(self + luchador::tiempo_invulnerable, limit);
            g.cycles(1);
        }
    }
    g.write8(self + 17072u, 0u);
    g.write8(self + 16961u, 0u);
    g.write16(self + 16964u, 0u);
    g.cycles(5);
    g.write8(self + 16984u, 0u);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_002998B0: con estado_vida <= 0 llama a 0029E250 si animacion_terminada no es cero. Si es mayor, llama a 001520F0 sobre
// +896 y resta +16884 al resultado, con 0 como minimo; sin animacion terminada sale si 0029DFB0 da 0; despues llama a
// 0029F3F0 (f12 = 1.0) y 0029DE50 (f12 = u16 en 0x00470000 - 1888, a1 = 0).
Task fighter_update_stagger_002998B0(Guest &g) {
    Cpu &c = *g.c;
    c.f[0] = 0u;
    const std::uint32_t health = g.read32(c.r[a0].w[0] + luchador::estado_vida);
    fpu_compare(c, fp::key(health) <= fp::key(c.f[0]));
    g.cycles(8);
    const std::uint64_t saved = c.r[a0].d[0];
    const std::uint32_t self = static_cast<std::uint32_t>(saved);
    if ((c.fcr31 & kFpuCondition) != 0u) {
        c.r[v1].d[0] = g.read8(self + luchador::animacion_terminada);
        g.cycles(3);
        if (c.r[v1].d[0] == 0u) {
            g.cycles(1);
            g.cycles(3);
            co_return c.r[v0].d[0];
        }
        g.cycles(2);
        co_await g.invoke(0x0029E250u, 0x002998E4u);
        g.cycles(2);
        g.cycles(3);
        co_return c.r[v0].d[0];
    }
    g.cycles(2);
    set32(c.r[a0], self + 896u);
    co_await g.invoke(0x001520F0u, 0x002998F4u);
    const std::uint32_t offset = g.read32(self + 16884u);
    const std::uint32_t zero = 0u;
    c.f[12] = fp::ee::sub(c.fcr31, c.f[0], offset);
    fpu_compare(c, fp::key(c.f[12]) < fp::key(zero));
    g.cycles(7);
    if ((c.fcr31 & kFpuCondition) != 0u) {
        c.f[12] = zero;
        g.cycles(1);
    }
    c.r[v0].d[0] = g.read8(self + luchador::animacion_terminada);
    g.cycles(3);
    if (c.r[v0].d[0] == 0u) {
        c.r[a0].d[0] = saved;
        g.cycles(3);
        c.f[13] = c.f[12];
        co_await g.invoke(0x0029DFB0u, 0x0029992Cu);
        g.cycles(2);
        if (c.r[v0].d[0] == 0u) {
            g.cycles(1);
            g.cycles(3);
            co_return c.r[v0].d[0];
        }
    }
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x3F800000u);
    c.f[12] = c.r[v0].w[0];
    g.cycles(4);
    c.r[a0].d[0] = saved;
    co_await g.invoke(0x0029F3F0u, 0x00299944u);
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x00470000u);
    c.r[v0].d[0] = g.read16(c.r[v0].w[0] - 1888u);
    g.cycles(4);
    c.f[0] = c.r[v0].w[0];  // lhu: nunca negativo
    g.cycles(3);
    c.f[12] = fp::cvt_s_w(c.f[0]);
    c.r[a0].d[0] = saved;
    g.cycles(3);
    c.r[a1].d[0] = 0u;
    co_await g.invoke(0x0029DE50u, 0x00299988u);
    g.cycles(2);
    co_await g.loop(0x002998E4u);
    g.cycles(2);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_002A72F0: escala el dt por un factor segun 002B3C50 sobre el estado (11: float en 0x0046FEB8; si no, 10: en
// 0x0046FEB0; despues 15: en 0x0046FEE0). Con el resultado mayor que 0 llama a 0021F9E0 con a1 | (+7120 & 0xFFFF0000) y, si
// da 0, a 002A73E0. Devuelve 1.
Task func_002A72F0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t saved = c.r[a0].d[0];
    const std::uint32_t self = static_cast<std::uint32_t>(saved);
    const std::uint64_t sound = c.r[a1].d[0];
    std::uint32_t step = g.read32(c.r[a0].w[0] + luchador::dt);
    set32(c.r[a1], 11u);
    g.cycles(11);
    set32(c.r[a0], self + luchador::estado);
    co_await g.invoke(0x002B3C50u, 0x002A731Cu);
    g.cycles(2);
    if (c.r[v0].d[0] == 0u) {
        set32(c.r[a0], self + luchador::estado);
        g.cycles(3);
        set32(c.r[a1], 10u);
        co_await g.invoke(0x002B3C50u, 0x002A7378u);
        g.cycles(2);
        if (c.r[v0].d[0] != 0u) {
            c.r[v0].sd[0] = static_cast<std::int32_t>(0x00470000u);
            c.f[0] = g.read32(c.r[v0].w[0] - 336u);
            g.cycles(4);
            step = fp::ee::mul(c.fcr31, step, c.f[0]);
        }
        co_await g.loop(0x002A7330u);
    } else {
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x00470000u);
        c.f[0] = g.read32(c.r[v0].w[0] - 328u);
        step = fp::ee::mul(c.fcr31, step, c.f[0]);
        g.cycles(3);
    }
    set32(c.r[a0], self + luchador::estado);
    g.cycles(3);
    set32(c.r[a1], 15u);
    co_await g.invoke(0x002B3C50u, 0x002A733Cu);
    g.cycles(2);
    if (c.r[v0].d[0] != 0u) {
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x00470000u);
        c.f[0] = g.read32(c.r[v0].w[0] - 288u);
        step = fp::ee::mul(c.fcr31, step, c.f[0]);
        g.cycles(3);
    }
    c.f[0] = 0u;
    fpu_compare(c, fp::key(step) <= fp::key(c.f[0]));
    g.cycles(5);
    if ((c.fcr31 & kFpuCondition) == 0u) {
        set32(c.r[a0], g.read32(c.r[gp].w[0] - 28968u));
        c.r[v0].sd[0] = static_cast<std::int32_t>(0xFFFF0000u);
        set32(c.r[v1], g.read32(self + 7120u));
        set32(c.r[a0], g.read32(c.r[a0].w[0] + combate::banco_sonidos));
        c.r[v0].d[0] = c.r[v1].d[0] & c.r[v0].d[0];
        g.cycles(7);
        c.r[a1].d[0] = sound | c.r[v0].d[0];
        co_await g.invoke(0x0021F9E0u, 0x002A73ACu);
        g.cycles(2);
        if (c.r[v0].d[0] == 0u) {
            c.r[a0].d[0] = saved;
            g.cycles(3);
            c.r[a1].d[0] = sound;
            co_await g.invoke(0x002A73E0u, 0x002A73C0u);
            g.cycles(2);
        }
        co_await g.loop(0x002A7364u);
    }
    g.cycles(2);
    set32(c.r[v0], 1u);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_002B1A40: con a0 distinto de cero escribe tres punteros en +56, +20 y +36 y llama a la entrada +180 de la tabla en
// +56; si a0 + 80 no es cero guarda otro puntero en +204 y llama a 0028FB60; escribe otros tres punteros, vuelve a llamar a
// la entrada +180 y a 00136DC0 (a1 = 0); con a1 positivo (16 bits) llama a 00100400. Devuelve a0.
Task func_002B1A40(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t saved = c.r[a0].d[0];
    const std::uint32_t self = static_cast<std::uint32_t>(saved);
    g.cycles(7);
    const std::uint64_t flags = c.r[a1].d[0];
    if (saved != 0u) {
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x004D0000u);
        c.r[v1].sd[0] = static_cast<std::int32_t>(0x004D0000u);
        set32(c.r[v0], c.r[v0].w[0] - 18240u);
        set32(c.r[v1], c.r[v1].w[0] - 18232u);
        g.write32(self + 56u, c.r[v0].w[0]);
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x004D0000u);
        g.write32(self + 20u, c.r[v1].w[0]);
        set32(c.r[v0], c.r[v0].w[0] - 18220u);
        g.write32(self + 36u, c.r[v0].w[0]);
        const std::uint32_t table = g.read32(c.r[a0].w[0] + 56u);
        const std::uint32_t target = g.read32(table + 180u);
        g.cycles(13);
        co_await g.invoke(target, 0x002B1A90u);
        set32(c.r[a0], self + 80u);
        g.cycles(3);
        if (c.r[a0].d[0] != 0u) {
            c.r[v0].sd[0] = static_cast<std::int32_t>(0x004D0000u);
            set32(c.r[v0], c.r[v0].w[0] - 19816u);
            g.cycles(4);
            g.write32(self + 204u, c.r[v0].w[0]);
            co_await g.invoke(0x0028FB60u, 0x002B1B14u);
            g.cycles(2);
            co_await g.loop(0x002B1A9Cu);
        }
        g.cycles(2);
        if (saved != 0u) {
            c.r[v0].sd[0] = static_cast<std::int32_t>(0x004D0000u);
            c.r[v1].sd[0] = static_cast<std::int32_t>(0x004D0000u);
            set32(c.r[v0], c.r[v0].w[0] - 18720u);
            set32(c.r[v1], c.r[v1].w[0] - 18712u);
            g.write32(self + 56u, c.r[v0].w[0]);
            c.r[v0].sd[0] = static_cast<std::int32_t>(0x004D0000u);
            g.write32(self + 20u, c.r[v1].w[0]);
            set32(c.r[v0], c.r[v0].w[0] - 18700u);
            g.write32(self + 36u, c.r[v0].w[0]);
            const std::uint32_t second_table = g.read32(self + 56u);
            const std::uint32_t second_target = g.read32(second_table + 180u);
            g.cycles(13);
            c.r[a0].d[0] = saved;
            co_await g.invoke(second_target, 0x002B1AD8u);
            c.r[a0].d[0] = saved;
            g.cycles(3);
            c.r[a1].d[0] = 0u;
            co_await g.invoke(0x00136DC0u, 0x002B1AE4u);
        }
        c.r[v0].d[0] = flags << 48;
        c.r[v0].d[0] = static_cast<std::uint64_t>(c.r[v0].sd[0] >> 48);
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            c.r[a0].d[0] = saved;
            co_await g.invoke(0x00100400u, 0x002B1AFCu);
        }
    }
    g.cycles(2);
    c.r[v0].d[0] = saved;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_002B27A0: toma el byte que da 002B2CE0; si es 0 y el byte en +66 es 0, con el u16 en +76 llama a 002ABF40 y, si no da
// 0, a 002B15F0, 002AC1C0 y 0029B740 (a2 = 1). Si el byte sigue en 0 lo reemplaza por el de 002B2AB0 (a1 = 1); si aun es 0
// llama a 002B3260 y, si da 0, a 002B30E0 (f12 = 1.0). Devuelve ese byte.
Task func_002B27A0(Guest &g) {
    Cpu &c = *g.c;
    g.cycles(6);
    const std::uint64_t saved = c.r[a0].d[0];
    const std::uint32_t self = static_cast<std::uint32_t>(saved);
    co_await g.invoke(0x002B2CE0u, 0x002B27B8u);
    std::uint64_t result = c.r[v0].d[0] & 255u;
    g.cycles(3);
    if (result == 0u) {
        c.r[v0].d[0] = g.read8(self + 66u);
        g.cycles(3);
        if (c.r[v0].d[0] != 0u) {
            c.r[v0].d[0] = 0u;
            g.cycles(1);
        } else {
            c.r[a0].d[0] = g.read16(self + 76u);
            g.cycles(3);
            result = 0u;
            co_await g.invoke(0x002ABF40u, 0x002B2804u);
            g.cycles(2);
            if (c.r[v0].d[0] != 0u) {
                g.cycles(2);
                c.r[a0].d[0] = saved;
                co_await g.invoke(0x002B15F0u, 0x002B281Cu);
                c.r[a0].d[0] = g.read16(self + 76u);
                g.cycles(3);
                result = c.r[v0].d[0];
                co_await g.invoke(0x002AC1C0u, 0x002B2828u);
                c.r[a0].d[0] = result;
                c.r[a1].d[0] = c.r[v0].d[0];
                g.cycles(4);
                set32(c.r[a2], 1u);
                co_await g.invoke(0x0029B740u, 0x002B2838u);
                g.cycles(2);
                result = 1u;
                co_await g.loop(0x002B280Cu);
            }
            g.cycles(2);
            c.r[v0].d[0] = result & 255u;
            co_await g.loop(0x002B27D4u);
        }
        result = c.r[v0].d[0] & 255u;
        g.cycles(1);
    }
    c.r[v0].d[0] = result & 255u;
    g.cycles(3);
    if (c.r[v0].d[0] == 0u) {
        c.r[a0].d[0] = saved;
        g.cycles(3);
        set32(c.r[a1], 1u);
        co_await g.invoke(0x002B2AB0u, 0x002B284Cu);
        g.cycles(2);
        result = c.r[v0].d[0] & 255u;
        co_await g.loop(0x002B27E4u);
    }
    c.r[v0].d[0] = result & 255u;
    g.cycles(3);
    if (c.r[v0].d[0] == 0u) {
        g.cycles(2);
        c.r[a0].d[0] = saved;
        co_await g.invoke(0x002B3260u, 0x002B285Cu);
        c.r[v0].d[0] = c.r[v0].d[0] & 255u;
        g.cycles(3);
        if (c.r[v0].d[0] == 0u) {
            c.r[v0].sd[0] = static_cast<std::int32_t>(0x3F800000u);
            c.f[12] = c.r[v0].w[0];
            g.cycles(4);
            c.r[a0].d[0] = saved;
            co_await g.invoke(0x002B30E0u, 0x002B2878u);
            g.cycles(2);
        }
        co_await g.loop(0x002B27F0u);
    }
    g.cycles(2);
    c.r[v0].d[0] = result;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_002A6E50: si +16616 es 0 devuelve 1. Si no, escala el dt segun 002B3C50 sobre el estado (11: float en 0x0046FEB8; si
// no, 10: en 0x0046FEB0; despues 15: en 0x0046FEE0). Con el resultado mayor que 0 llama a 0021F9E0(+16616, a1) y, si da 0,
// a 002A6F40. Devuelve 1.
Task func_002A6E50(Guest &g) {
    Cpu &c = *g.c;
    set32(c.r[v0], g.read32(c.r[a0].w[0] + 16616u));
    const std::uint64_t saved = c.r[a0].d[0];
    const std::uint32_t self = static_cast<std::uint32_t>(saved);
    g.cycles(9);
    const bool present = c.r[v0].d[0] != 0u;
    const std::uint64_t argument = c.r[a1].d[0];
    if (present) {
        std::uint32_t step = g.read32(self + luchador::dt);
        set32(c.r[a0], self + luchador::estado);
        g.cycles(4);
        set32(c.r[a1], 11u);
        co_await g.invoke(0x002B3C50u, 0x002A6E8Cu);
        g.cycles(2);
        if (c.r[v0].d[0] == 0u) {
            set32(c.r[a0], self + luchador::estado);
            g.cycles(3);
            set32(c.r[a1], 10u);
            co_await g.invoke(0x002B3C50u, 0x002A6F08u);
            g.cycles(2);
            if (c.r[v0].d[0] != 0u) {
                c.r[v0].sd[0] = static_cast<std::int32_t>(0x00470000u);
                c.f[0] = g.read32(c.r[v0].w[0] - 336u);
                g.cycles(4);
                step = fp::ee::mul(c.fcr31, step, c.f[0]);
            }
            co_await g.loop(0x002A6EA0u);
        } else {
            c.r[v0].sd[0] = static_cast<std::int32_t>(0x00470000u);
            c.f[0] = g.read32(c.r[v0].w[0] - 328u);
            step = fp::ee::mul(c.fcr31, step, c.f[0]);
            g.cycles(3);
        }
        set32(c.r[a0], self + luchador::estado);
        g.cycles(3);
        set32(c.r[a1], 15u);
        co_await g.invoke(0x002B3C50u, 0x002A6EACu);
        g.cycles(2);
        if (c.r[v0].d[0] != 0u) {
            c.r[v0].sd[0] = static_cast<std::int32_t>(0x00470000u);
            c.f[0] = g.read32(c.r[v0].w[0] - 288u);
            step = fp::ee::mul(c.fcr31, step, c.f[0]);
            g.cycles(3);
        }
        c.f[0] = 0u;
        fpu_compare(c, fp::key(step) <= fp::key(c.f[0]));
        g.cycles(5);
        if ((c.fcr31 & kFpuCondition) == 0u) {
            set32(c.r[a0], g.read32(self + 16616u));
            g.cycles(3);
            c.r[a1].d[0] = argument;
            co_await g.invoke(0x0021F9E0u, 0x002A6EE0u);
            g.cycles(2);
            if (c.r[v0].d[0] == 0u) {
                c.r[a0].d[0] = saved;
                g.cycles(3);
                c.r[a1].d[0] = argument;
                co_await g.invoke(0x002A6F40u, 0x002A6EF4u);
                g.cycles(2);
            }
        }
        co_await g.loop(0x002A6E74u);
    }
    g.cycles(2);
    set32(c.r[v0], 1u);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_002B1860: llama a 002B14F0; si da distinto de 0 mira +2 de a2. Con 11: si +76 de a0 (con signo) no es negativo y es
// igual a a1 & 0xFFFF, pone +76 en -1 y devuelve 1. Con un valor distinto de 11 y 13: segun +78 de a0 (2: 64; 1: 16) guarda
// eso en *a3, pone +78 en 0 y devuelve 1. En los demas casos devuelve 0.
Task func_002B1860(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t data = c.r[a2].d[0];
    const std::uint64_t object = c.r[a0].d[0];
    const std::uint64_t index = c.r[a1].d[0];
    const std::uint64_t out = c.r[a3].d[0];
    const std::uint32_t self = static_cast<std::uint32_t>(object);
    std::uint64_t result = 0u;
    g.cycles(13);
    co_await g.invoke(0x002B14F0u, 0x002B1894u);
    g.cycles(2);
    if (c.r[v0].d[0] != 0u) {
        c.r[v1].d[0] = g.read16(static_cast<std::uint32_t>(data) + 2u);
        set32(c.r[v0], 13u);
        g.cycles(4);
        if (c.r[v1].d[0] != c.r[v0].d[0]) {
            set32(c.r[v0], 11u);
            g.cycles(3);
            if (c.r[v1].d[0] != c.r[v0].d[0]) {
                c.r[v1].sd[0] = static_cast<std::int16_t>(g.read16(self + 76u));
                g.cycles(3);
                if (c.r[v1].sd[0] >= 0) {
                    c.r[v0].d[0] = index & 65535u;
                    g.cycles(3);
                    if (c.r[v1].d[0] == c.r[v0].d[0]) {
                        set32(c.r[v0], 0u - 1u);
                        result = 1u;
                        g.cycles(4);
                        g.write16(self + 76u, static_cast<std::uint16_t>(c.r[v0].w[0]));
                    }
                }
            } else {
                c.r[v1].d[0] = g.read16(self + 78u);
                set32(c.r[v0], 2u);
                g.cycles(4);
                const bool two = c.r[v1].d[0] == c.r[v0].d[0];
                c.r[a0].d[0] = 0u;
                if (!two) {
                    set32(c.r[v0], 1u);
                    g.cycles(3);
                    if (c.r[v1].d[0] != c.r[v0].d[0]) {
                        g.cycles(2);
                    } else {
                        g.cycles(2);
                        set32(c.r[a0], 16u);
                    }
                } else {
                    set32(c.r[a0], 64u);
                    g.cycles(1);
                }
                g.cycles(2);
                if (c.r[a0].d[0] != 0u) {
                    g.write32(static_cast<std::uint32_t>(out), c.r[a0].w[0]);
                    result = 1u;
                    g.write16(self + 78u, 0u);
                    g.cycles(3);
                }
            }
        }
    }
    c.r[v0].d[0] = result;
    g.cycles(9);
    co_return c.r[v0].d[0];
}

// FUN_00292670: si el byte +64 es 0 y +60 no es 0, llama a la entrada +8 de la tabla +12 de ese objeto. Pone +60 y +64 en 0.
// Despues, para +72 (tabla +16, entrada +8) y para +76, +80, +84 y +96 (tabla +56, entrada +44): si no es 0 llama a la
// entrada con a1 = 1, y pone el campo en 0.
Task func_00292670(Guest &g) {
    Cpu &c = *g.c;
    c.r[v1].d[0] = g.read8(c.r[a0].w[0] + 64u);
    g.cycles(6);
    const bool busy = c.r[v1].d[0] != 0u;
    const std::uint64_t object = c.r[a0].d[0];
    const std::uint32_t self = static_cast<std::uint32_t>(object);
    if (!busy) {
        set32(c.r[a0], g.read32(self + 60u));
        g.cycles(3);
        if (c.r[a0].d[0] != 0u) {
            std::uint32_t method = g.read32(c.r[a0].w[0] + 12u);
            method = g.read32(method + 8u);
            g.cycles(4);
            set32(c.r[a1], 1u);
            co_await g.invoke(method, 0x002926A4u);
        }
    }
    g.write32(self + 60u, 0u);
    g.write8(self + 64u, 0u);
    set32(c.r[a0], g.read32(self + 72u));
    g.cycles(5);
    if (c.r[a0].d[0] != 0u) {
        std::uint32_t method = g.read32(c.r[a0].w[0] + 16u);
        method = g.read32(method + 8u);
        g.cycles(4);
        set32(c.r[a1], 1u);
        co_await g.invoke(method, 0x002926C8u);
    }
    g.write32(self + 72u, 0u);
    set32(c.r[a0], g.read32(self + 76u));
    g.cycles(4);
    if (c.r[a0].d[0] != 0u) {
        std::uint32_t method = g.read32(c.r[a0].w[0] + 56u);
        method = g.read32(method + 44u);
        g.cycles(4);
        set32(c.r[a1], 1u);
        co_await g.invoke(method, 0x002926E8u);
    }
    g.write32(self + 76u, 0u);
    set32(c.r[a0], g.read32(self + 80u));
    g.cycles(4);
    if (c.r[a0].d[0] != 0u) {
        std::uint32_t method = g.read32(c.r[a0].w[0] + 56u);
        method = g.read32(method + 44u);
        g.cycles(4);
        set32(c.r[a1], 1u);
        co_await g.invoke(method, 0x00292708u);
    }
    g.write32(self + 80u, 0u);
    set32(c.r[a0], g.read32(self + 84u));
    g.cycles(4);
    if (c.r[a0].d[0] != 0u) {
        std::uint32_t method = g.read32(c.r[a0].w[0] + 56u);
        method = g.read32(method + 44u);
        g.cycles(4);
        set32(c.r[a1], 1u);
        co_await g.invoke(method, 0x00292728u);
    }
    g.write32(self + 84u, 0u);
    set32(c.r[a0], g.read32(self + 96u));
    g.cycles(4);
    if (c.r[a0].d[0] != 0u) {
        std::uint32_t method = g.read32(c.r[a0].w[0] + 56u);
        method = g.read32(method + 44u);
        g.cycles(4);
        set32(c.r[a1], 1u);
        co_await g.invoke(method, 0x00292748u);
    }
    g.write32(self + 96u, 0u);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// fighter_add_hp (002A5340): si el reloj del HUD no es 0 y 001C6D00 da distinto de 0, o si el combate anula golpes, no hace
// nada. Si no, suma f12 a la vida (tope 200, 0x43480000), resta f12 al dano acumulado y pone el byte +16340 en 0; con a1
// distinto de 0, una vida menor que 0.1 (0x3DCCCCCD) queda en 0.1.
Task fighter_add_hp_002A5340(Guest &g) {
    Cpu &c = *g.c;
    std::uint64_t blocked = 0u;
    const std::uint32_t self = c.r[a0].w[0];
    const std::uint64_t floor = c.r[a1].d[0];
    set32(c.r[v1], g.read32(c.r[gp].w[0] - 28968u));
    set32(c.r[v1], g.read32(c.r[v1].w[0] + combate::hud));
    g.cycles(13);
    const bool has_hud = c.r[v1].d[0] != 0u;
    const std::uint32_t amount = c.f[12];
    if (has_hud) {
        set32(c.r[a0], g.read32(c.r[v1].w[0] + hud::reloj));
        g.cycles(3);
        if (c.r[a0].d[0] != 0u) {
            g.cycles(2);
            co_await g.invoke(0x001C6D00u, 0x002A5388u);
            g.cycles(2);
            if (c.r[v0].d[0] != 0u) {
                blocked = 1u;
                g.cycles(1);
            }
        }
    }
    c.r[v1].d[0] = blocked & 255u;
    g.cycles(3);
    if (c.r[v1].d[0] == 0u) {
        set32(c.r[v1], g.read32(c.r[gp].w[0] - 28968u));
        c.r[v1].d[0] = g.read8(c.r[v1].w[0] + combate::golpes_anulados);
        g.cycles(4);
        if (c.r[v1].d[0] == 0u) {
            std::uint32_t health = g.read32(self + luchador::estado_vida);
            c.r[v1].sd[0] = static_cast<std::int32_t>(0x43480000u);
            c.f[0] = c.r[v1].w[0];
            health = fp::ee::add(c.fcr31, amount, health);
            fpu_compare(c, fp::key(health) <= fp::key(c.f[0]));
            g.cycles(8);
            if ((c.fcr31 & kFpuCondition) == 0u) {
                health = c.f[0];
                g.cycles(1);
            }
            g.write32(self + luchador::estado_vida, health);
            c.f[0] = g.read32(self + luchador::estado_danio_acumulado);
            c.f[0] = fp::ee::sub(c.fcr31, c.f[0], amount);
            g.write32(self + luchador::estado_danio_acumulado, c.f[0]);
            g.cycles(6);
            const bool no_floor = floor == 0u;
            g.write8(self + 16340u, 0u);
            if (!no_floor) {
                health = g.read32(self + luchador::estado_vida);
                c.r[v1].sd[0] = static_cast<std::int32_t>(0x3DCCCCCDu);
                c.f[0] = c.r[v1].w[0];
                fpu_compare(c, fp::key(health) < fp::key(c.f[0]));
                g.cycles(8);
                if ((c.fcr31 & kFpuCondition) != 0u) {
                    g.write32(self + luchador::estado_vida, c.f[0]);
                    g.cycles(1);
                }
            }
        }
    }
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_0028D350: recorre 14 registros de 560 bytes. Para cada uno cuyo u16 en +7488 (desde a0) no es 0xFFFF encadena
// 0014F060, 00137CA0, 00145530, 001FD0E0, 003239D0, 001FD0B0, 001FD070 y 001FD020 con buffers de la pila.
Task func_0028D350(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t owner = c.r[a0].d[0];
    std::uint64_t index = 0u;
    g.cycles(8);
    for (;;) {
        c.r[a1].d[0] = index & 65535u;
        c.r[v1].d[0] = 65535u;
        set32(c.r[a0], c.r[a1].w[0] << 3);
        set32(c.r[a1], c.r[a0].w[0] - c.r[a1].w[0]);
        set32(c.r[a0], c.r[a1].w[0] << 2);
        set32(c.r[a0], c.r[a1].w[0] + c.r[a0].w[0]);
        set32(c.r[a0], c.r[a0].w[0] << 4);
        set32(c.r[a0], static_cast<std::uint32_t>(owner) + c.r[a0].w[0]);
        c.r[a1].d[0] = g.read16(c.r[a0].w[0] + 7488u);
        g.cycles(11);
        const bool used = c.r[a1].d[0] != c.r[v1].d[0];
        const std::uint32_t record = c.r[a0].w[0] + 6944u;
        if (used) {
            g.cycles(2);
            c.r[a0].d[0] = owner;
            co_await g.invoke(0x0014F060u, 0x0028D3C4u);
            set32(c.r[a1], c.r[v0].w[0] + 64u);
            g.cycles(3);
            set32(c.r[a0], c.r[sp].w[0] + 176u);
            co_await g.invoke(0x00137CA0u, 0x0028D3D0u);
            g.cycles(2);
            set32(c.r[a0], c.r[sp].w[0] + 176u);
            co_await g.invoke(0x00145530u, 0x0028D3D8u);
            const std::uint64_t handle = c.r[v0].d[0];
            set32(c.r[a0], c.r[sp].w[0] + 80u);
            g.cycles(4);
            set32(c.r[a1], c.r[sp].w[0] + 176u);
            co_await g.invoke(0x001FD0E0u, 0x0028D3E8u);
            set32(c.r[a0], c.r[sp].w[0] + 144u);
            set32(c.r[a1], record + 464u);
            g.cycles(4);
            set32(c.r[a2], c.r[sp].w[0] + 80u);
            co_await g.invoke(0x003239D0u, 0x0028D3F8u);
            set32(c.r[a0], c.r[sp].w[0] + 160u);
            g.cycles(3);
            set32(c.r[a1], c.r[sp].w[0] + 144u);
            co_await g.invoke(0x001FD0B0u, 0x0028D404u);
            c.r[a0].d[0] = handle;
            g.cycles(3);
            c.r[a1].d[0] = c.r[v0].d[0];
            co_await g.invoke(0x001FD070u, 0x0028D410u);
            set32(c.r[a0], record);
            g.cycles(3);
            set32(c.r[a1], c.r[sp].w[0] + 176u);
            co_await g.invoke(0x001FD020u, 0x0028D41Cu);
            g.cycles(2);
            co_await g.loop(0x0028D3A0u);
        } else {
            g.cycles(1);
        }
        set32(c.r[v1], static_cast<std::uint32_t>(index) + 1u);
        index = c.r[v1].d[0] & 65535u;
        c.r[v1].d[0] = static_cast<std::int64_t>(index) < 14 ? 1u : 0u;
        g.cycles(5);
        if (c.r[v1].d[0] == 0u) {
            break;
        }
        co_await g.loop(0x0028D370u);
    }
    g.cycles(2);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_00298100: con la vida mayor que 0 y el tiempo de accion mayor que el u16 en 0x0046F8E8, llama a la entrada +216 de la
// tabla +56 del control: con 2 llama a 00297F00 y con 1 a 00298000, y devuelve 1. En los demas casos devuelve 0.
Task fighter_try_ground_recovery_00298100(Guest &g) {
    Cpu &c = *g.c;
    c.f[0] = 0u;
    const std::uint64_t object = c.r[a0].d[0];
    const std::uint32_t self = static_cast<std::uint32_t>(object);
    std::uint32_t value = g.read32(c.r[a0].w[0] + luchador::estado_vida);
    fpu_compare(c, fp::key(value) <= fp::key(c.f[0]));
    g.cycles(10);
    const bool dead = (c.fcr31 & kFpuCondition) != 0u;
    std::uint64_t result = 0u;
    if (!dead) {
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x00470000u);
        c.r[v0].d[0] = g.read16(c.r[v0].w[0] - 1816u);
        g.cycles(4);
        value = g.read32(self + luchador::tiempo_accion);
        c.f[0] = c.r[v0].w[0];
        g.cycles(3);
        c.f[0] = fp::cvt_s_w(c.f[0]);
        fpu_compare(c, fp::key(value) <= fp::key(c.f[0]));
        g.cycles(3);
        if ((c.fcr31 & kFpuCondition) == 0u) {
            set32(c.r[a0], g.read32(self + luchador::control));
            g.cycles(3);
            if (c.r[a0].d[0] != 0u) {
                std::uint32_t method = g.read32(c.r[a0].w[0] + 56u);
                method = g.read32(method + 216u);
                g.cycles(4);
                co_await g.invoke(method, 0x00298188u);
                c.r[v1].d[0] = c.r[v0].d[0] & 65535u;
                set32(c.r[v0], 2u);
                g.cycles(4);
                if (c.r[v1].d[0] != c.r[v0].d[0]) {
                    set32(c.r[v0], 1u);
                    g.cycles(3);
                    if (c.r[v1].d[0] != c.r[v0].d[0]) {
                        g.cycles(2);
                        if (c.r[v1].d[0] == 0u) {
                            c.r[v0].d[0] = result;
                            g.cycles(1);
                            g.cycles(5);
                            co_return c.r[v0].d[0];
                        }
                        g.cycles(2);
                        c.r[v0].d[0] = result;
                        g.cycles(5);
                        co_return c.r[v0].d[0];
                    }
                    g.cycles(2);
                    c.r[a0].d[0] = object;
                    co_await g.invoke(0x00298000u, 0x002981BCu);
                    g.cycles(2);
                    result = 1u;
                } else {
                    g.cycles(2);
                    c.r[a0].d[0] = object;
                    co_await g.invoke(0x00297F00u, 0x002981CCu);
                    result = 1u;
                    g.cycles(1);
                }
            }
        }
    }
    c.r[v0].d[0] = result;
    g.cycles(1);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// fighter_update_fall_010D (0029B870): escala +24 segun 002B3C50 sobre +16224 (11: float en 0x0046FEB8; si no, 10: en
// 0x0046FEB0; despues 15: en 0x0046FEE0) y guarda en +17108 ese valor por -10.0. Con el byte +17080, o los bytes +17218 y
// +17298, distintos de 0 llama a 0029B970.
Task fighter_update_fall_010D_0029B870(Guest &g) {
    Cpu &c = *g.c;
    set32(c.r[a1], 11u);
    const std::uint64_t object = c.r[a0].d[0];
    const std::uint32_t self = static_cast<std::uint32_t>(object);
    std::uint32_t step = g.read32(c.r[a0].w[0] + 24u);
    g.cycles(9);
    set32(c.r[a0], self + 16224u);
    co_await g.invoke(0x002B3C50u, 0x0029B894u);
    g.cycles(2);
    if (c.r[v0].d[0] == 0u) {
        set32(c.r[a0], self + 16224u);
        g.cycles(3);
        set32(c.r[a1], 10u);
        co_await g.invoke(0x002B3C50u, 0x0029B920u);
        g.cycles(2);
        if (c.r[v0].d[0] != 0u) {
            c.r[v0].sd[0] = static_cast<std::int32_t>(0x00470000u);
            c.f[0] = g.read32(c.r[v0].w[0] - 336u);
            g.cycles(4);
            step = fp::ee::mul(c.fcr31, step, c.f[0]);
        }
        co_await g.loop(0x0029B8A8u);
    } else {
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x00470000u);
        c.f[0] = g.read32(c.r[v0].w[0] - 328u);
        step = fp::ee::mul(c.fcr31, step, c.f[0]);
        g.cycles(3);
    }
    set32(c.r[a0], self + 16224u);
    g.cycles(3);
    set32(c.r[a1], 15u);
    co_await g.invoke(0x002B3C50u, 0x0029B8B4u);
    g.cycles(2);
    if (c.r[v0].d[0] != 0u) {
        c.r[v1].sd[0] = static_cast<std::int32_t>(0x00470000u);
        c.f[0] = g.read32(c.r[v1].w[0] - 288u);
        step = fp::ee::mul(c.fcr31, step, c.f[0]);
        g.cycles(3);
    }
    c.r[v1].sd[0] = static_cast<std::int32_t>(0xC1200000u);
    c.f[0] = c.r[v1].w[0];
    c.f[0] = fp::ee::mul(c.fcr31, c.f[0], step);
    g.write32(self + 17108u, c.f[0]);
    c.r[v1].d[0] = g.read8(self + 17080u);
    g.cycles(8);
    if (c.r[v1].d[0] != 0u) {
        g.cycles(2);
        c.r[v1].d[0] = 1u;
        co_await g.loop(0x0029B904u);
    } else {
        c.r[v1].d[0] = g.read8(self + 17218u);
        g.cycles(3);
        bool off = c.r[v1].d[0] == 0u;
        if (!off) {
            c.r[v1].d[0] = g.read8(self + 17298u);
            g.cycles(3);
            off = c.r[v1].d[0] == 0u;
            if (!off) {
                c.r[v1].d[0] = 1u;
                g.cycles(1);
            }
        }
        if (off) {
            g.cycles(2);
            c.r[v1].d[0] = 0u;
            co_await g.loop(0x0029B904u);
        }
    }
    g.cycles(2);
    if (c.r[v1].d[0] != 0u) {
        g.cycles(2);
        c.r[a0].d[0] = object;
        co_await g.invoke(0x0029B970u, 0x0029B950u);
        g.cycles(2);
        co_await g.loop(0x0029B90Cu);
    }
    g.cycles(2);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// fighter_update_ai_walk_0113 (0029CEF0): si 00292B50 da 0, llama a 0029F3F0 con f12 = 1.0. Despues, con el byte +17080, o
// los bytes +17218 y +17298: si +16868 es mayor que 10.0 llama a 0029DE50(a1 = 0) con f12 = el u16 en 0x0046F888. Sin ellos
// llama a 0029BA40.
Task fighter_update_ai_walk_0113_0029CEF0(Guest &g) {
    Cpu &c = *g.c;
    g.cycles(5);
    const std::uint64_t object = c.r[a0].d[0];
    const std::uint32_t self = static_cast<std::uint32_t>(object);
    co_await g.invoke(0x00292B50u, 0x0029CF04u);
    g.cycles(2);
    if (c.r[v0].d[0] == 0u) {
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x3F800000u);
        c.f[12] = c.r[v0].w[0];
        g.cycles(4);
        c.r[a0].d[0] = object;
        co_await g.invoke(0x0029F3F0u, 0x0029CF1Cu);
        c.r[v1].d[0] = g.read8(self + luchador::toca_suelo);
        g.cycles(3);
        if (c.r[v1].d[0] != 0u) {
            g.cycles(2);
            c.r[v1].d[0] = 1u;
            co_await g.loop(0x0029CF44u);
        } else {
            c.r[v1].d[0] = g.read8(self + 17218u);
            g.cycles(3);
            bool off = c.r[v1].d[0] == 0u;
            if (!off) {
                c.r[v1].d[0] = g.read8(self + 17298u);
                g.cycles(3);
                off = c.r[v1].d[0] == 0u;
                if (!off) {
                    c.r[v1].d[0] = 1u;
                    g.cycles(1);
                }
            }
            if (off) {
                g.cycles(2);
                c.r[v1].d[0] = 0u;
                co_await g.loop(0x0029CF44u);
            }
        }
        c.r[v1].d[0] = c.r[v1].d[0] & 255u;
        g.cycles(3);
        if (c.r[v1].d[0] == 0u) {
            g.cycles(2);
            c.r[a0].d[0] = object;
            co_await g.invoke(0x0029BA40u, 0x0029CFD0u);
            g.cycles(2);
            co_await g.loop(0x0029CFB0u);
        } else {
            const std::uint32_t value = g.read32(self + luchador::tiempo_accion);
            c.r[v1].sd[0] = static_cast<std::int32_t>(0x41200000u);
            c.f[0] = c.r[v1].w[0];
            fpu_compare(c, fp::key(value) <= fp::key(c.f[0]));
            g.cycles(7);
            if ((c.fcr31 & kFpuCondition) != 0u) {
                g.cycles(1);
                g.cycles(3);
                co_return c.r[v0].d[0];
            }
            c.r[v0].sd[0] = static_cast<std::int32_t>(0x00470000u);
            c.r[v0].d[0] = g.read16(c.r[v0].w[0] - 1912u);
            g.cycles(4);
            c.f[0] = c.r[v0].w[0];
            g.cycles(3);
            c.f[12] = fp::cvt_s_w(c.f[0]);
            c.r[a0].d[0] = object;
            g.cycles(3);
            c.r[a1].d[0] = 0u;
            co_await g.invoke(0x0029DE50u, 0x0029CFB0u);
        }
        g.cycles(2);
        g.cycles(3);
        co_return c.r[v0].d[0];
    }
    g.cycles(1);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_002A5FC0: con los bytes +166 y +16985 en 0, rival presente y 002B0C30 distinto de 0: si +16816 del resultado no es
// 8, 7, 5 ni 6, y +16818 no es 267, 266, 265, 262, 261, 258 ni 257, llama a 0029F410 con f12 = 1.0 y f13 = 0.5.
Task func_002A5FC0(Guest &g) {
    Cpu &c = *g.c;
    c.r[v1].d[0] = g.read8(c.r[a0].w[0] + 166u);
    g.cycles(6);
    const bool busy = c.r[v1].d[0] != 0u;
    const std::uint64_t object = c.r[a0].d[0];
    const std::uint32_t self = static_cast<std::uint32_t>(object);
    if (!busy) {
        c.r[v1].d[0] = g.read8(self + 16985u);
        g.cycles(3);
        if (c.r[v1].d[0] == 0u) {
            set32(c.r[a0], g.read32(self + luchador::rival));
            g.cycles(3);
            if (c.r[a0].d[0] != 0u) {
                g.cycles(2);
                co_await g.invoke(0x002B0C30u, 0x002A5FF8u);
                g.cycles(2);
                if (c.r[v0].d[0] != 0u) {
                    const auto matches = [&](std::uint32_t id, std::int32_t cost) {
                        set32(c.r[v1], id);
                        g.cycles(cost);
                        return c.r[a0].d[0] == c.r[v1].d[0];
                    };
                    c.r[a0].d[0] = g.read16(c.r[v0].w[0] + 16816u);
                    if (!matches(8u, 4) && !matches(7u, 3) && !matches(5u, 3) && !matches(6u, 3)) {
                        c.r[a0].d[0] = g.read16(c.r[v0].w[0] + 16818u);
                        if (!matches(267u, 4) && !matches(266u, 3) && !matches(265u, 3) && !matches(262u, 3) &&
                            !matches(261u, 3) && !matches(258u, 3) && !matches(257u, 3)) {
                            c.r[v0].sd[0] = static_cast<std::int32_t>(0x3F800000u);
                            c.r[a0].d[0] = object;
                            c.f[12] = c.r[v0].w[0];
                            c.r[v0].sd[0] = static_cast<std::int32_t>(0x3F000000u);
                            c.f[13] = c.r[v0].w[0];
                            g.cycles(7);
                            co_await g.invoke(0x0029F410u, 0x002A60A8u);
                        }
                    }
                }
            }
        }
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_0028BD40: dos llamadas a la entrada +16 de la tabla +336 de a1 dan el primer casillero (0 si el u16 es 2, si no 10) y
// la cantidad (10 si es 2, si no 192). Guarda a1 en el primer casillero libre de la tabla de punteros de a0, escribe el
// indice en +494 de a1 y suma 1 a +808 de a0. Sin casillero libre escribe en la direccion 0, como el original.
Task func_0028BD40(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t pool = c.r[a0].d[0];
    const std::uint64_t item = c.r[a1].d[0];
    std::uint64_t slot = c.r[s1].d[0];
    std::uint32_t method = g.read32(c.r[a1].w[0] + 336u);
    method = g.read32(method + 16u);
    g.cycles(12);
    c.r[a0].d[0] = item;
    co_await g.invoke(method, 0x0028BD70u);
    c.r[v1].d[0] = c.r[v0].d[0] & 65535u;
    set32(c.r[v0], 2u);
    g.cycles(4);
    if (c.r[v1].d[0] != c.r[v0].d[0]) {
        g.cycles(2);
        set32(c.r[v0], 10u);
    } else {
        c.r[v0].d[0] = 0u;
        g.cycles(1);
    }
    method = g.read32(static_cast<std::uint32_t>(item) + 336u);
    const std::uint64_t first = c.r[v0].d[0] & 65535u;
    method = g.read32(method + 16u);
    g.cycles(5);
    c.r[a0].d[0] = item;
    co_await g.invoke(method, 0x0028BDA0u);
    c.r[a0].d[0] = c.r[v0].d[0] & 65535u;
    set32(c.r[v1], 2u);
    g.cycles(4);
    if (c.r[a0].d[0] != c.r[v1].d[0]) {
        g.cycles(2);
        set32(c.r[v1], 192u);
    } else {
        set32(c.r[v1], 10u);
        g.cycles(1);
    }
    c.r[a2].d[0] = first & 65535u;
    c.r[v1].d[0] = c.r[v1].d[0] & 65535u;
    set32(c.r[a1], c.r[a2].w[0] + c.r[v1].w[0]);
    const bool any = c.r[a2].sd[0] < c.r[a1].sd[0];
    g.cycles(6);
    if (any) {
        for (;;) {
            c.r[a0].d[0] = c.r[a2].d[0] & 65535u;
            set32(c.r[v1], c.r[a0].w[0] << 2);
            set32(c.r[a3], static_cast<std::uint32_t>(pool) + c.r[v1].w[0]);
            set32(c.r[v1], g.read32(c.r[a3].w[0]));
            g.cycles(6);
            if (c.r[v1].d[0] == 0u) {
                g.cycles(2);
                slot = c.r[a0].d[0];
                g.write32(c.r[a3].w[0], static_cast<std::uint32_t>(item));
                g.write16(static_cast<std::uint32_t>(item) + 494u, static_cast<std::uint16_t>(slot));
                c.r[v1].d[0] = g.read16(static_cast<std::uint32_t>(pool) + 808u);
                set32(c.r[v1], c.r[v1].w[0] + 1u);
                g.write16(static_cast<std::uint32_t>(pool) + 808u, static_cast<std::uint16_t>(c.r[v1].w[0]));
                g.cycles(12);
                co_return c.r[v0].d[0];
            }
            set32(c.r[v1], c.r[a2].w[0] + 1u);
            c.r[a2].d[0] = c.r[v1].d[0] & 65535u;
            c.r[v1].d[0] = c.r[a2].sd[0] < c.r[a1].sd[0] ? 1u : 0u;
            g.cycles(5);
            if (c.r[v1].d[0] == 0u) {
                break;
            }
            co_await g.loop(0x0028BDD4u);
        }
    }
    c.r[a3].d[0] = 0u;
    g.cycles(1);
    g.write32(c.r[a3].w[0], static_cast<std::uint32_t>(item));
    g.write16(static_cast<std::uint32_t>(item) + 494u, static_cast<std::uint16_t>(slot));
    c.r[v1].d[0] = g.read16(static_cast<std::uint32_t>(pool) + 808u);
    set32(c.r[v1], c.r[v1].w[0] + 1u);
    g.write16(static_cast<std::uint32_t>(pool) + 808u, static_cast<std::uint16_t>(c.r[v1].w[0]));
    g.cycles(12);
    co_return c.r[v0].d[0];
}

// FUN_002B13F0: si la entrada +172 de la tabla +56 da 0 y el float en 0x00511710 es 0, llama a 00135C90, a la entrada +224,
// a 0013B240 y a 0013CAB0. Despues, con combate::dt distinto de 0 y el reloj del hud sin responder 001C6D00, si 002B14F0
// da distinto de 0 llama a la entrada +184.
Task func_002B13F0(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t method = g.read32(c.r[a0].w[0] + 56u);
    method = g.read32(method + 172u);
    g.cycles(8);
    const std::uint64_t object = c.r[a0].d[0];
    const std::uint32_t self = static_cast<std::uint32_t>(object);
    co_await g.invoke(method, 0x002B1410u);
    c.r[v1].d[0] = c.r[v0].d[0] & 65535u;
    g.cycles(3);
    if (c.r[v1].d[0] == 0u) {
        c.r[v1].sd[0] = static_cast<std::int32_t>(0x00510000u);
        c.f[0] = g.read32(c.r[v1].w[0] + 5904u);
        const std::uint32_t zero = 0u;
        fpu_compare(c, fp::key(zero) == fp::key(c.f[0]));
        g.cycles(7);
        if ((c.fcr31 & kFpuCondition) != 0u) {
            g.cycles(2);
            co_await g.invoke(0x00135C90u, 0x002B1440u);
            method = g.read32(self + 56u);
            const std::uint64_t first = c.r[v0].d[0];
            method = g.read32(method + 224u);
            g.cycles(5);
            c.r[a0].d[0] = object;
            co_await g.invoke(method, 0x002B1454u);
            c.r[a0].d[0] = first;
            g.cycles(3);
            c.r[a1].d[0] = c.r[v0].d[0] & 65535u;
            co_await g.invoke(0x0013B240u, 0x002B1460u);
            g.cycles(2);
            c.r[a0].d[0] = c.r[v0].d[0];
            co_await g.invoke(0x0013CAB0u, 0x002B1468u);
        }
    }
    set32(c.r[v1], g.read32(c.r[gp].w[0] - 28968u));
    c.f[0] = 0u;
    const std::uint32_t step = g.read32(c.r[v1].w[0] + combate::dt);
    fpu_compare(c, fp::key(c.f[0]) == fp::key(step));
    g.cycles(6);
    if ((c.fcr31 & kFpuCondition) == 0u) {
        set32(c.r[v1], g.read32(c.r[v1].w[0] + combate::hud));
        g.cycles(3);
        std::uint64_t answered = 0u;
        if (c.r[v1].d[0] != 0u) {
            set32(c.r[a0], g.read32(c.r[v1].w[0] + hud::reloj));
            g.cycles(3);
            if (c.r[a0].d[0] != 0u) {
                g.cycles(2);
                co_await g.invoke(0x001C6D00u, 0x002B14A0u);
                g.cycles(2);
                if (c.r[v0].d[0] != 0u) {
                    answered = 1u;
                    g.cycles(1);
                }
            }
        }
        c.r[v1].d[0] = answered & 255u;
        g.cycles(3);
        if (c.r[v1].d[0] == 0u) {
            g.cycles(2);
            c.r[a0].d[0] = object;
            co_await g.invoke(0x002B14F0u, 0x002B14C0u);
            g.cycles(2);
            if (c.r[v0].d[0] != 0u) {
                method = g.read32(self + 56u);
                method = g.read32(method + 184u);
                g.cycles(4);
                c.r[a0].d[0] = object;
                co_await g.invoke(method, 0x002B14D8u);
            }
        }
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_002B14F0: devuelve 0 con el byte +64 o combate::control_bloqueado distintos de 0, si la entrada +96 de la tabla +12
// del objeto +60 da 0, o si su +16876 no es <= 0 o su +24 es <= 0.001. Si no, devuelve 1 cuando combate::sin_entrada es 0,
// cuando el objeto no tiene +96, o cuando la entrada +96 de ese otro da distinto de 0.
Task func_002B14F0(Guest &g) {
    Cpu &c = *g.c;
    c.r[v0].d[0] = g.read8(c.r[a0].w[0] + 64u);
    g.cycles(6);
    const bool busy = c.r[v0].d[0] != 0u;
    const std::uint32_t self = c.r[a0].w[0];
    if (!busy) {
        set32(c.r[v0], g.read32(c.r[gp].w[0] - 28968u));
        c.r[v0].d[0] = g.read8(c.r[v0].w[0] + combate::control_bloqueado);
        g.cycles(4);
        if (c.r[v0].d[0] == 0u) {
            set32(c.r[a0], g.read32(self + 60u));
            std::uint32_t method = g.read32(c.r[a0].w[0] + 12u);
            method = g.read32(method + 96u);
            g.cycles(5);
            co_await g.invoke(method, 0x002B153Cu);
            c.r[v0].d[0] = c.r[v0].d[0] & 255u;
            g.cycles(3);
            if (c.r[v0].d[0] == 0u) {
                g.cycles(2);
                c.r[v0].d[0] = 0u;
                g.cycles(4);
                co_return c.r[v0].d[0];
            }
            set32(c.r[v1], g.read32(self + 60u));
            c.f[0] = 0u;
            std::uint32_t value = g.read32(c.r[v1].w[0] + 16876u);
            fpu_compare(c, fp::key(value) <= fp::key(c.f[0]));
            g.cycles(6);
            if ((c.fcr31 & kFpuCondition) == 0u) {
                g.cycles(2);
                c.r[v0].d[0] = 0u;
                g.cycles(4);
                co_return c.r[v0].d[0];
            }
            value = g.read32(c.r[v1].w[0] + 24u);
            set32(c.r[v0], 0x3A83126Fu);
            c.f[0] = c.r[v0].w[0];
            fpu_compare(c, fp::key(value) <= fp::key(c.f[0]));
            g.cycles(8);
            if ((c.fcr31 & kFpuCondition) != 0u) {
                g.cycles(2);
                c.r[v0].d[0] = 0u;
                g.cycles(4);
                co_return c.r[v0].d[0];
            }
            set32(c.r[v0], g.read32(c.r[gp].w[0] - 28968u));
            c.r[v0].d[0] = g.read8(c.r[v0].w[0] + combate::sin_entrada);
            g.cycles(4);
            if (c.r[v0].d[0] == 0u) {
                set32(c.r[v0], 1u);
                g.cycles(1);
                g.cycles(4);
                co_return c.r[v0].d[0];
            }
            set32(c.r[a0], g.read32(c.r[v1].w[0] + 96u));
            g.cycles(3);
            if (c.r[a0].d[0] == 0u) {
                set32(c.r[v0], 1u);
                g.cycles(1);
                g.cycles(4);
                co_return c.r[v0].d[0];
            }
            method = g.read32(c.r[a0].w[0] + 12u);
            method = g.read32(method + 96u);
            g.cycles(4);
            co_await g.invoke(method, 0x002B15ACu);
            c.r[v0].d[0] = c.r[v0].d[0] & 255u;
            g.cycles(3);
            if (c.r[v0].d[0] != 0u) {
                set32(c.r[v0], 1u);
                g.cycles(1);
                g.cycles(4);
                co_return c.r[v0].d[0];
            }
        }
    }
    g.cycles(2);
    c.r[v0].d[0] = 0u;
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_002A8A00: llama a las entradas de tabla de los objetos en +16612, +16616 y +16632 (a1 = 1), a 00100400 con +16624 y a
// 00100380 con +16628, y deja esos punteros en 0. Despues llama a la entrada +16 de la tabla +12, tres veces a la entrada
// +168 de la tabla +468 (+16688, +16752, +16640) y a 0028DA70, 001FABF0 y 001F6CD0 con el objeto +192.
Task func_002A8A00(Guest &g) {
    Cpu &c = *g.c;
    g.write8(c.r[a0].w[0] + 16608u, 0u);
    const std::uint64_t object = c.r[a0].d[0];
    const std::uint32_t self = static_cast<std::uint32_t>(object);
    g.write8(c.r[a0].w[0] + 16609u, 0u);
    set32(c.r[a0], g.read32(c.r[a0].w[0] + 16612u));
    g.cycles(9);
    std::uint32_t method = 0u;
    if (c.r[a0].d[0] != 0u) {
        method = g.read32(c.r[a0].w[0] + 68u);
        method = g.read32(method + 8u);
        g.cycles(4);
        set32(c.r[a1], 1u);
        co_await g.invoke(method, 0x002A8A34u);
    }
    g.write32(self + 16612u, 0u);
    set32(c.r[a0], g.read32(self + 16616u));
    g.cycles(4);
    if (c.r[a0].d[0] != 0u) {
        method = g.read32(c.r[a0].w[0] + 68u);
        method = g.read32(method + 8u);
        g.cycles(4);
        set32(c.r[a1], 1u);
        co_await g.invoke(method, 0x002A8A54u);
    }
    g.write32(self + 16616u, 0u);
    g.cycles(3);
    set32(c.r[a0], g.read32(self + 16624u));
    co_await g.invoke(0x00100400u, 0x002A8A60u);
    g.write32(self + 16624u, 0u);
    set32(c.r[a0], g.read32(self + 16632u));
    g.cycles(4);
    if (c.r[a0].d[0] != 0u) {
        method = g.read32(c.r[a0].w[0] + 16u);
        method = g.read32(method + 8u);
        g.cycles(4);
        set32(c.r[a1], 1u);
        co_await g.invoke(method, 0x002A8A80u);
    }
    g.write32(self + 16632u, 0u);
    g.cycles(3);
    set32(c.r[a0], g.read32(self + 16628u));
    co_await g.invoke(0x00100380u, 0x002A8A8Cu);
    g.write32(self + 16628u, 0u);
    method = g.read32(self + 12u);
    method = g.read32(method + 16u);
    g.cycles(5);
    c.r[a0].d[0] = object;
    co_await g.invoke(method, 0x002A8AA0u);
    method = g.read32(self + 468u);
    set32(c.r[a0], self + 192u);
    method = g.read32(method + 168u);
    g.cycles(5);
    set32(c.r[a1], self + 16688u);
    co_await g.invoke(method, 0x002A8AB4u);
    method = g.read32(self + 468u);
    set32(c.r[a0], self + 192u);
    method = g.read32(method + 168u);
    g.cycles(5);
    set32(c.r[a1], self + 16752u);
    co_await g.invoke(method, 0x002A8AC8u);
    method = g.read32(self + 468u);
    set32(c.r[a0], self + 192u);
    method = g.read32(method + 168u);
    g.cycles(5);
    set32(c.r[a1], self + 16640u);
    co_await g.invoke(method, 0x002A8ADCu);
    g.cycles(2);
    set32(c.r[a0], self + 192u);
    co_await g.invoke(0x0028DA70u, 0x002A8AE4u);
    g.cycles(2);
    set32(c.r[a0], self + 192u);
    co_await g.invoke(0x001FABF0u, 0x002A8AECu);
    g.cycles(2);
    set32(c.r[a0], self + 192u);
    co_await g.invoke(0x001F6CD0u, 0x002A8AF4u);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_0028F340: recorre las entradas 1 a 11 (paso 92) de a0. En las que tienen puntero nulo en +8 y el u16 en +12
// distinto de 0 guarda en ese u16 el indice del primer elemento (paso 16) cuyo u16 no es menor que f12 pasado a u16. Al
// final guarda f12 en a0 y, si a1 no es 0, llama a 0028E7F0 con f12 = 0.
Task func_0028F340(Guest &g) {
    Cpu &c = *g.c;
    c.r[v1].sd[0] = static_cast<std::int32_t>(0x4F000000u);
    const std::uint32_t limit = c.r[v1].w[0];
    c.f[0] = c.f[12];
    fpu_compare(c, fp::key(limit) <= fp::key(c.f[0]));
    g.cycles(7);
    if ((c.fcr31 & kFpuCondition) == 0u) {
        c.f[0] = fp::cvt_w_s(c.f[0]);
        set32(c.r[a2], c.f[0]);
        g.cycles(4);
        c.r[a2].d[0] = c.r[a2].d[0] & 65535u;
    } else {
        c.f[0] = fp::ee::sub(c.fcr31, c.f[0], limit);
        c.r[v1].sd[0] = static_cast<std::int32_t>(0x80000000u);
        c.f[0] = fp::cvt_w_s(c.f[0]);
        set32(c.r[a2], c.f[0]);
        c.r[a2].d[0] = c.r[a2].d[0] | c.r[v1].d[0];
        c.r[a2].d[0] = c.r[a2].d[0] & 65535u;
        g.cycles(7);
    }
    c.r[t0].d[0] = c.r[a2].d[0] & 65535u;
    c.r[t2].d[0] = 1u;
    g.cycles(2);
    for (;;) {
        c.r[a2].d[0] = c.r[t2].d[0] & 65535u;
        set32(c.r[v1], c.r[a2].w[0] << 1);
        set32(c.r[v1], c.r[v1].w[0] + c.r[a2].w[0]);
        set32(c.r[v1], c.r[v1].w[0] << 3);
        set32(c.r[v1], c.r[v1].w[0] - c.r[a2].w[0]);
        set32(c.r[v1], c.r[v1].w[0] << 2);
        set32(c.r[v1], c.r[a0].w[0] + c.r[v1].w[0]);
        set32(c.r[a2], g.read32(c.r[v1].w[0] + 8u));
        set32(c.r[a3], c.r[v1].w[0] + 8u);
        c.r[v1].d[0] = c.r[a2].d[0] ^ 0u;
        c.r[v1].d[0] = c.r[v1].d[0] < 1u ? 1u : 0u;
        g.cycles(13);
        if (c.r[v1].d[0] == 0u) {
            c.r[v1].d[0] = g.read16(c.r[a3].w[0] + 4u);
            g.cycles(3);
            if (c.r[v1].d[0] != 0u) {
                c.r[t1].d[0] = 0u;
                g.cycles(2);
                for (;;) {
                    c.r[v1].d[0] = c.r[t1].d[0] & 65535u;
                    set32(c.r[v1], c.r[v1].w[0] << 4);
                    set32(c.r[v1], c.r[a2].w[0] + c.r[v1].w[0]);
                    c.r[v1].d[0] = g.read16(c.r[v1].w[0]);
                    c.r[at].d[0] = c.r[v1].sd[0] < c.r[t0].sd[0] ? 1u : 0u;
                    g.cycles(7);
                    if (c.r[at].d[0] == 0u) {
                        break;
                    }
                    set32(c.r[v1], c.r[t1].w[0] + 1u);
                    g.cycles(3);
                    c.r[t1].d[0] = c.r[v1].d[0] & 65535u;
                    co_await g.loop(0x0028F3D8u);
                }
                g.cycles(2);
                g.write16(c.r[a3].w[0] + 4u, static_cast<std::uint16_t>(c.r[t1].w[0]));
                co_await g.loop(0x0028F400u);
            }
        }
        set32(c.r[v1], c.r[t2].w[0] + 1u);
        c.r[t2].d[0] = c.r[v1].d[0] & 65535u;
        c.r[v1].d[0] = c.r[t2].sd[0] < 12 ? 1u : 0u;
        g.cycles(5);
        if (c.r[v1].d[0] == 0u) {
            break;
        }
        co_await g.loop(0x0028F390u);
    }
    g.cycles(2);
    const bool refresh = c.r[a1].d[0] != 0u;
    g.write32(c.r[a0].w[0], c.f[12]);
    if (refresh) {
        c.f[12] = 0u;
        g.cycles(3);
        co_await g.invoke(0x0028E7F0u, 0x0028F43Cu);
        g.cycles(2);
        co_await g.loop(0x0028F41Cu);
    }
    g.cycles(2);
    g.cycles(2);
    co_return c.r[v0].d[0];
}

// FUN_002B0C50: inicializa el objeto de a0 (tablas, floats 0 y 1.0, u16 +84 = a2) llamando a 00338560 y 00338360. Con los
// 16 bits bajos de a1 distintos de 0 antes guarda a0+176 en +80 y llama a 00322CE0. Devuelve el objeto.
Task func_002B0C50(Guest &g) {
    Cpu &c = *g.c;
    c.r[v0].d[0] = c.r[a1].d[0] << 48;
    c.r[v0].d[0] = static_cast<std::uint64_t>(c.r[v0].sd[0] >> 48);
    const std::uint64_t object = c.r[a0].d[0];
    const std::uint32_t self = static_cast<std::uint32_t>(object);
    g.cycles(9);
    const bool nested = c.r[v0].d[0] != 0u;
    const std::uint32_t id = c.r[a2].w[0];
    if (nested) {
        set32(c.r[a0], self + 176u);
        g.cycles(3);
        g.write32(self + 80u, c.r[a0].w[0]);
        co_await g.invoke(0x00322CE0u, 0x002B0D48u);
        g.cycles(2);
        co_await g.loop(0x002B0C74u);
    }
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x004C0000u);
    c.r[v1].sd[0] = static_cast<std::int32_t>(0x004C0000u);
    set32(c.r[v0], c.r[v0].w[0] - 26080u);
    set32(c.r[v1], c.r[v1].w[0] - 26048u);
    g.write32(self + 12u, c.r[v0].w[0]);
    set32(c.r[a0], self + 44u);
    g.write32(self, 0u);
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x3F800000u);
    g.write32(self + 4u, 0u);
    g.write32(self + 8u, 0u);
    g.write32(self + 12u, c.r[v1].w[0]);
    g.write32(self + 16u, 0u);
    g.write32(self + 20u, c.r[v0].w[0]);
    g.write32(self + 24u, 0u);
    g.write32(self + 28u, 0u);
    g.write32(self + 40u, 0u);
    g.write32(self + 36u, 0u);
    g.cycles(19);
    g.write8(self + 32u, 0u);
    co_await g.invoke(0x00338560u, 0x002B0CC0u);
    c.r[v1].sd[0] = static_cast<std::int32_t>(0x004D0000u);
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x004D0000u);
    set32(c.r[v1], c.r[v1].w[0] - 18848u);
    set32(c.r[v0], c.r[v0].w[0] - 18824u);
    g.write32(self + 12u, c.r[v1].w[0]);
    set32(c.r[a0], self + 44u);
    g.write32(self + 76u, c.r[v0].w[0]);
    c.r[v1].d[0] = 65535u;
    g.write16(self + 84u, static_cast<std::uint16_t>(id));
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x3F800000u);
    g.write32(self + 88u, 0u);
    set32(c.r[a1], 64u);
    g.write16(self + 92u, static_cast<std::uint16_t>(c.r[v1].w[0]));
    g.write32(self + 104u, c.r[v0].w[0]);
    g.write16(self + 108u, 0u);
    g.write16(self + 110u, 0u);
    g.write32(self + 112u, 0u);
    g.write32(self + 116u, 0u);
    g.write32(self + 120u, 0u);
    g.write32(self + 124u, c.r[v0].w[0]);
    g.write32(self + 128u, 0u);
    g.write32(self + 132u, 0u);
    g.write32(self + 136u, 0u);
    g.write32(self + 140u, c.r[v0].w[0]);
    g.write32(self + 144u, 0u);
    g.write32(self + 148u, 0u);
    g.write32(self + 152u, 0u);
    g.cycles(29);
    g.write32(self + 156u, c.r[v0].w[0]);
    co_await g.invoke(0x00338360u, 0x002B0D34u);
    g.cycles(2);
    c.r[v0].d[0] = object;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_00292550: guarda a2 y a3 en los u16 +66 y +68, 99.0 en +88 y +92, y en +70 si ninguno vale 255. Con t0 distinto de 0
// lo guarda en +60; si no, pide 16 bytes, llama a 0014D940 y 0014D7B0 y guarda el bloque en +60. Despues llama a 00137920 y
// 00137320, pide 20 bytes para +72 y escribe a1 en su +12.
Task func_00292550(Guest &g) {
    Cpu &c = *g.c;
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x42C60000u);
    const std::uint64_t object = c.r[a0].d[0];
    const std::uint32_t self = static_cast<std::uint32_t>(object);
    g.write16(c.r[a0].w[0] + 66u, static_cast<std::uint16_t>(c.r[a2].w[0]));
    g.write16(c.r[a0].w[0] + 68u, static_cast<std::uint16_t>(c.r[a3].w[0]));
    g.write32(c.r[a0].w[0] + 88u, c.r[v0].w[0]);
    g.write32(c.r[a0].w[0] + 92u, c.r[v0].w[0]);
    c.r[v0].d[0] = g.read16(c.r[a0].w[0] + 66u);
    c.r[v0].d[0] = c.r[v0].d[0] ^ 255u;
    c.r[v0].d[0] = 0u < c.r[v0].d[0] ? 1u : 0u;
    g.cycles(16);
    const bool first_none = c.r[v0].d[0] == 0u;
    const std::uint32_t id = c.r[a1].w[0];
    if (!first_none) {
        c.r[v0].d[0] = g.read16(self + 68u);
        c.r[v0].d[0] = c.r[v0].d[0] ^ 255u;
        c.r[v0].d[0] = 0u < c.r[v0].d[0] ? 1u : 0u;
        g.cycles(3);
    }
    g.cycles(2);
    const bool create = c.r[t0].d[0] == 0u;
    g.write8(self + 70u, static_cast<std::uint8_t>(c.r[v0].w[0]));
    if (!create) {
        g.write32(self + 60u, c.r[t0].w[0]);
        set32(c.r[v0], 1u);
        g.write8(self + 64u, static_cast<std::uint8_t>(c.r[v0].w[0]));
        g.cycles(3);
    } else {
        g.cycles(2);
        set32(c.r[a0], 16u);
        co_await g.invoke(0x00100590u, 0x00292600u);
        g.cycles(2);
        const bool failed = c.r[v0].d[0] == 0u;
        const std::uint64_t block = c.r[v0].d[0];
        if (!failed) {
            g.cycles(2);
            c.r[a0].d[0] = block;
            co_await g.invoke(0x0014D940u, 0x00292610u);
        }
        g.write32(self + 60u, static_cast<std::uint32_t>(block));
        set32(c.r[a1], 256u);
        set32(c.r[a0], g.read32(self + 60u));
        c.r[a2].d[0] = c.r[a1].d[0];
        c.r[a3].d[0] = 0u;
        g.cycles(7);
        set32(c.r[t0], 1u);
        co_await g.invoke(0x0014D7B0u, 0x0029262Cu);
        g.cycles(2);
        g.write8(self + 64u, 0u);
        co_await g.loop(0x002925B0u);
    }
    g.cycles(2);
    co_await g.invoke(0x00137920u, 0x002925B8u);
    set32(c.r[a0], g.read32(c.r[v0].w[0] + 8u));
    g.cycles(3);
    c.r[a1].d[0] = object;
    co_await g.invoke(0x00137320u, 0x002925C4u);
    g.cycles(2);
    set32(c.r[a0], 20u);
    co_await g.invoke(0x00100590u, 0x002925CCu);
    g.cycles(2);
    if (c.r[v0].d[0] != 0u) {
        c.r[v1].sd[0] = static_cast<std::int32_t>(0x004D0000u);
        set32(c.r[v1], c.r[v1].w[0] - 19536u);
        g.write32(c.r[v0].w[0] + 16u, c.r[v1].w[0]);
        g.write32(c.r[v0].w[0], 0u);
        g.write32(c.r[v0].w[0] + 4u, 0u);
        g.write32(c.r[v0].w[0] + 8u, 0u);
        g.cycles(8);
        g.write16(c.r[v0].w[0] + 12u, 0u);
        co_await g.loop(0x002925D4u);
    }
    g.write32(self + 72u, c.r[v0].w[0]);
    g.cycles(3);
    set32(c.r[a0], g.read32(self + 72u));
    co_await g.invoke(0x001C66C0u, 0x002925E0u);
    set32(c.r[v0], g.read32(self + 72u));
    g.write16(c.r[v0].w[0] + 12u, static_cast<std::uint16_t>(id));
    g.cycles(4);
    set32(c.r[a0], g.read32(self + 72u));
    co_await g.invoke(0x001C6600u, 0x002925F0u);
    g.cycles(2);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// fighter_check_hits (002A40E0): con el tiempo de invulnerabilidad <= 0 recorre las 14 entradas (usa las primeras 10, paso
// 432 desde +7136). Con la primera activa cuyo u16 +496 es 0 o 1 y el u16 +508 no es 0, llama a 0028A550 y 002A4200 y pone
// el byte +16957 en 1.
Task fighter_check_hits_002A40E0(Guest &g) {
    Cpu &c = *g.c;
    c.f[0] = 0u;
    g.write8(c.r[a0].w[0] + 16988u, 0u);
    const std::uint32_t value = g.read32(c.r[a0].w[0] + luchador::tiempo_invulnerable);
    fpu_compare(c, fp::key(value) <= fp::key(c.f[0]));
    g.cycles(11);
    const bool shielded = (c.fcr31 & kFpuCondition) == 0u;
    const std::uint64_t object = c.r[a0].d[0];
    const std::uint32_t self = static_cast<std::uint32_t>(object);
    if (!shielded) {
        std::uint64_t index = 0u;
        set32(c.r[a1], 1u);
        c.r[a0].d[0] = 1u;
        g.cycles(3);
        bool again = false;
        do {
            c.r[a2].d[0] = index & 65535u;
            c.r[at].d[0] = c.r[a2].sd[0] < 10 ? 1u : 0u;
            g.cycles(4);
            if (c.r[at].d[0] != 0u) {
                set32(c.r[v1], c.r[a2].w[0] << 3);
                set32(c.r[a2], c.r[v1].w[0] - c.r[a2].w[0]);
                set32(c.r[v1], c.r[a2].w[0] << 2);
                set32(c.r[v1], c.r[a2].w[0] + c.r[v1].w[0]);
                set32(c.r[v1], c.r[v1].w[0] << 4);
                set32(c.r[v1], c.r[v1].w[0] + self);
                const std::uint64_t entry =
                    static_cast<std::uint64_t>(static_cast<std::int32_t>(c.r[v1].w[0] + 7136u));
                const std::uint32_t hit = static_cast<std::uint32_t>(entry);
                c.r[v1].d[0] = g.read8(c.r[v1].w[0] + 7616u);
                g.cycles(10);
                if (c.r[v1].d[0] != 0u) {
                    c.r[v1].d[0] = g.read16(hit + 496u);
                    g.cycles(3);
                    const bool plain = c.r[v1].d[0] == 0u;
                    c.r[a2].d[0] = c.r[a0].d[0];
                    if (!plain) {
                        g.cycles(2);
                        if (c.r[v1].d[0] != c.r[a1].d[0]) {
                            c.r[a2].d[0] = 0u;
                            g.cycles(1);
                        }
                    }
                    g.cycles(2);
                    if (c.r[a2].d[0] != 0u) {
                        c.r[v1].d[0] = g.read16(hit + 508u);
                        g.cycles(3);
                        if (c.r[v1].d[0] != 0u) {
                            set32(c.r[a0], g.read32(hit + 488u));
                            set32(c.r[v0], g.read32(c.r[gp].w[0] - 28968u));
                            set32(c.r[v1], c.r[a0].w[0] >> 16);
                            c.r[a1].d[0] = c.r[a0].d[0] & 65535u;
                            c.r[a0].d[0] = c.r[v1].d[0] & 65535u;
                            set32(c.r[v1], c.r[a0].w[0] << 5);
                            set32(c.r[v1], c.r[v1].w[0] + c.r[a0].w[0]);
                            set32(c.r[v1], c.r[v1].w[0] << 2);
                            set32(c.r[v0], c.r[v0].w[0] + c.r[v1].w[0]);
                            g.cycles(11);
                            set32(c.r[a0], c.r[v0].w[0] + 276u);
                            co_await g.invoke(0x0028A550u, 0x002A41A8u);
                            c.r[a1].d[0] = index & 65535u;
                            c.r[a3].d[0] = entry;
                            c.r[a0].d[0] = object;
                            c.r[a2].d[0] = c.r[v0].d[0];
                            g.cycles(6);
                            c.r[t0].d[0] = 0u;
                            co_await g.invoke(0x002A4200u, 0x002A41C0u);
                            set32(c.r[v1], 1u);
                            g.cycles(3);
                            g.write8(self + 16957u, static_cast<std::uint8_t>(c.r[v1].w[0]));
                            break;
                        }
                    }
                }
            }
            set32(c.r[v1], static_cast<std::uint32_t>(index) + 1u);
            index = c.r[v1].d[0] & 65535u;
            c.r[v1].d[0] = static_cast<std::int64_t>(index) < 14 ? 1u : 0u;
            g.cycles(5);
            again = c.r[v1].d[0] != 0u;
            if (again) {
                co_await g.loop(0x002A4118u);
            }
        } while (again);
    }
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_002A92D0: destructor. Llama a la entrada +36 de la tabla +12, a 00338300 con el objeto +44 (y 00338800 si self+44
// no es 0), a la entrada +20 de la tabla y, con los 16 bits bajos de a1 mayores que 0, a 00100400.
Task func_002A92D0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t object = c.r[a0].d[0];
    const std::uint32_t self = static_cast<std::uint32_t>(object);
    g.cycles(7);
    const bool none = object == 0u;
    const std::uint64_t flags = c.r[a1].d[0];
    if (none) {
        g.cycles(2);
        c.r[v0].d[0] = object;
        g.cycles(5);
        co_return c.r[v0].d[0];
    }
    c.r[v1].sd[0] = static_cast<std::int32_t>(0x004D0000u);
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x004D0000u);
    set32(c.r[v1], c.r[v1].w[0] - 18848u);
    set32(c.r[v0], c.r[v0].w[0] - 18824u);
    g.write32(self + luchador::tabla_virtual, c.r[v1].w[0]);
    g.write32(self + 76u, c.r[v0].w[0]);
    std::uint32_t method = g.read32(c.r[a0].w[0] + 12u);
    method = g.read32(method + 36u);
    g.cycles(10);
    co_await g.invoke(method, 0x002A9314u);
    g.cycles(2);
    set32(c.r[a0], self + 44u);
    co_await g.invoke(0x00338300u, 0x002A931Cu);
    set32(c.r[a0], self + 44u);
    g.cycles(3);
    if (c.r[a0].d[0] != 0u) {
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x004D0000u);
        set32(c.r[v0], c.r[v0].w[0] - 20712u);
        g.cycles(4);
        g.write32(self + 76u, c.r[v0].w[0]);
        co_await g.invoke(0x00338300u, 0x002A9390u);
        set32(c.r[a0], self + 60u);
        g.cycles(3);
        if (c.r[a0].d[0] != 0u) {
            c.r[v0].sd[0] = static_cast<std::int32_t>(0x004D0000u);
            set32(c.r[v0], c.r[v0].w[0] - 20728u);
            g.cycles(4);
            g.write32(self + 72u, c.r[v0].w[0]);
            co_await g.invoke(0x00338800u, 0x002A93D0u);
            g.cycles(2);
            set32(c.r[a0], self + 44u);
            co_await g.loop(0x002A93A0u);
        } else {
            set32(c.r[a0], self + 44u);
            g.cycles(1);
        }
        g.cycles(2);
        if (c.r[a0].d[0] != 0u) {
            c.r[v0].sd[0] = static_cast<std::int32_t>(0x004D0000u);
            set32(c.r[v0], c.r[v0].w[0] - 20728u);
            g.cycles(4);
            g.write32(self + 56u, c.r[v0].w[0]);
            co_await g.invoke(0x00338800u, 0x002A93B8u);
            g.cycles(2);
        }
        co_await g.loop(0x002A9328u);
    }
    g.cycles(2);
    if (object != 0u) {
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x004C0000u);
        set32(c.r[v0], c.r[v0].w[0] - 26048u);
        g.write32(self + luchador::tabla_virtual, c.r[v0].w[0]);
        method = g.read32(self + luchador::tabla_virtual);
        method = g.read32(method + 20u);
        g.cycles(7);
        c.r[a0].d[0] = object;
        co_await g.invoke(method, 0x002A934Cu);
        g.cycles(2);
        if (object != 0u) {
            c.r[v0].sd[0] = static_cast<std::int32_t>(0x004C0000u);
            set32(c.r[v0], c.r[v0].w[0] - 26080u);
            g.write32(self + luchador::tabla_virtual, c.r[v0].w[0]);
            g.cycles(3);
        }
    }
    c.r[v0].d[0] = flags << 48;
    c.r[v0].d[0] = static_cast<std::uint64_t>(c.r[v0].sd[0] >> 48);
    g.cycles(4);
    if (c.r[v0].sd[0] > 0) {
        g.cycles(2);
        c.r[a0].d[0] = object;
        co_await g.invoke(0x00100400u, 0x002A9378u);
    }
    g.cycles(2);
    c.r[v0].d[0] = object;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

}  // namespace

// Lote 23 (2026-12-14, pc1).
namespace {

// FUN_00299E20 y otras nueve con el mismo cuerpo: si a0 + 17218 o a0 + 17298 (bytes) no son 0 llaman a 002A61C0 y
// 0029E440 (a1 = 4, a2 = `numero`), ponen a 1 los bytes +17216/17217/17296/17297, sueltan lo guardado en +16904/+16908,
// llaman a 002A6AA0 (a1 = `valor`, a2 = 0, f12 = 0), con el float de 0x00470058: si es 0 escriben 0 en +16872, si no lo suben hasta ese float; y llaman a 002A6B00.
// Si los dos bytes son 0 llaman a 0029A920.
struct Plantilla {
    std::uint32_t numero, valor, ultimo, ret_61C0, ret_E440, ret_9EA0, ret_6AA0, ret_6B00, ret_A920, loop_aviso, loop_igual, loop_otro;
};
enum class Forma { A, B, C };

Task plantilla_tareas(Guest &g, Plantilla p, Forma forma) {
    Cpu &c = *g.c;
    std::uint64_t s0 = 0;
    bool check = true;
    if (forma == Forma::C) {
        c.r[v0].d[0] = c.r[a1].d[0] & 255u;
        g.cycles(6);
        check = c.r[v0].d[0] == 0u;
        s0 = c.r[a0].d[0];
    }
    bool active = true;
    if (check) {
        if (forma == Forma::C) {
            c.r[v0].d[0] = g.read8(static_cast<std::uint32_t>(s0) + 17218u);
            g.cycles(3);
        } else {
            c.r[v0].d[0] = g.read8(c.r[a0].w[0] + 17218u);
            g.cycles(6);
        }
        const bool first = c.r[v0].d[0] != 0u;
        if (forma != Forma::C) s0 = c.r[a0].d[0];
        if (first) {
            g.cycles(2);
            c.r[v0].d[0] = 1u;
            co_await g.loop(p.loop_aviso);
        } else {
            c.r[v0].d[0] = g.read8(static_cast<std::uint32_t>(s0) + 17298u);
            g.cycles(3);
            if (c.r[v0].d[0] != 0u) {
                g.cycles(2);
                c.r[v0].d[0] = 1u;
            } else {
                c.r[v0].d[0] = 0u;
                g.cycles(1);
            }
        }
        if (forma == Forma::A) {
            g.cycles(2);
        } else {
            c.r[v0].d[0] &= 255u;
            g.cycles(3);
        }
        active = c.r[v0].d[0] != 0u;
    }
    const std::uint32_t self = static_cast<std::uint32_t>(s0);
    if (!active) {
        g.cycles(2);
        c.r[a0].d[0] = s0;
        co_await g.invoke(0x0029A920u, p.ret_A920);
        g.cycles(2);
        if (forma == Forma::A) co_await g.loop(p.loop_otro);
        if (forma == Forma::C) {
            g.cycles(3);
            co_return c.r[v0].d[0];
        }
    } else {
        g.cycles(2);
        c.r[a0].d[0] = s0;
        co_await g.invoke(0x002A61C0u, p.ret_61C0);
        c.r[v0].d[0] = 0u;
        set32(c.r[a2], p.numero);
        c.r[a3].d[0] = c.r[v0].d[0] << 48;
        set32(c.r[a1], 4u);
        c.r[a3].d[0] = static_cast<std::uint64_t>(c.r[a3].sd[0] >> 48);
        g.cycles(7);
        c.r[a0].d[0] = s0;
        co_await g.invoke(0x0029E440u, p.ret_E440);
        set32(c.r[v0], 1u);
        g.write8(self + 17216u, static_cast<std::uint8_t>(c.r[v0].w[0]));
        g.write8(self + 17296u, static_cast<std::uint8_t>(c.r[v0].w[0]));
        g.write8(self + 17217u, static_cast<std::uint8_t>(c.r[v0].w[0]));
        g.write8(self + 17297u, static_cast<std::uint8_t>(c.r[v0].w[0]));
        c.r[a2].d[0] = g.read16(self + 16904u);
        g.cycles(8);
        if (c.r[a2].d[0] != 0u) {
            set32(c.r[v0], g.read32(self + 16908u));
            g.cycles(3);
            if (c.r[v0].d[0] != 0u) {
                set32(c.r[a0], c.r[v0].w[0] + 192u);
                g.cycles(3);
                c.r[a1].d[0] = s0;
                co_await g.invoke(0x001F9EA0u, p.ret_9EA0);
                g.write16(self + 16904u, 0u);
                g.write32(self + 16908u, 0u);
                g.cycles(2);
            }
        }
        c.f[12] = 0u;
        c.r[a0].d[0] = s0;
        set32(c.r[a1], p.valor);
        g.cycles(5);
        c.r[a2].d[0] = 0u;
        co_await g.invoke(0x002A6AA0u, p.ret_6AA0);
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x00470000u);
        c.f[1] = g.read32(c.r[v0].w[0] + 88u);
        c.f[0] = 0u;
        fpu_compare(c, fp::key(c.f[0]) == fp::key(c.f[1]));
        g.cycles(7);
        if ((c.fcr31 & kFpuCondition) != 0u) {
            g.cycles(2);
            g.write32(self + luchador::tiempo_invulnerable, c.f[0]);
            co_await g.loop(p.loop_igual);
        } else {
            c.f[0] = g.read32(self + luchador::tiempo_invulnerable);
            fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[1]));
            g.cycles(4);
            if ((c.fcr31 & kFpuCondition) != 0u) {
                g.write32(self + luchador::tiempo_invulnerable, c.f[1]);
                g.cycles(1);
            }
        }
        c.r[a0].d[0] = s0;
        g.cycles(3);
        if (p.ultimo != 0u)
            set32(c.r[a1], 1u);
        else
            c.r[a1].d[0] = 0u;
        co_await g.invoke(0x002A6B00u, p.ret_6B00);
        g.write8(self + 16961u, 0u);
        g.cycles(forma == Forma::A ? 1 : 3);
    }
    if (forma == Forma::A) {
        g.cycles(2);
        g.write8(self + 16984u, 0u);
        g.cycles(4);
    } else {
        if (active) {
            g.write8(self + 16984u, 0u);
            g.cycles(1);
        }
        g.cycles(3);
    }
    co_return c.r[v0].d[0];
}

Task fighter_enter_stagger_0307_00299E20(Guest &g) {
    return plantilla_tareas(g, {775u, 1200u, 1u, 0x00299E60u, 0x00299E7Cu, 0x00299EB4u, 0x00299ED0u, 0x00299F0Cu, 0x00299F30u, 0x00299E50u, 0x00299F00u, 0x00299F10u}, Forma::A);
}

Task fighter_enter_stagger_0306_00299F50(Guest &g) {
    return plantilla_tareas(g, {774u, 1190u, 0u, 0x00299F90u, 0x00299FACu, 0x00299FE4u, 0x0029A000u, 0x0029A03Cu, 0x0029A060u, 0x00299F80u, 0x0029A030u, 0x0029A040u}, Forma::A);
}

Task fighter_enter_stagger_0300_0029A680(Guest &g) {
    return plantilla_tareas(g, {768u, 1000u, 0u, 0x0029A6C0u, 0x0029A6DCu, 0x0029A714u, 0x0029A730u, 0x0029A76Cu, 0x0029A790u, 0x0029A6B0u, 0x0029A760u, 0x0029A770u}, Forma::A);
}

Task fighter_enter_stagger_030A_00299BC0(Guest &g) {
    return plantilla_tareas(g, {778u, 1190u, 0u, 0x00299C04u, 0x00299C20u, 0x00299C58u, 0x00299C74u, 0x00299CB0u, 0x00299CCCu, 0x00299BF0u, 0x00299CA4u, 0u}, Forma::B);
}

Task fighter_enter_stagger_0309_00299CF0(Guest &g) {
    return plantilla_tareas(g, {777u, 1190u, 0u, 0x00299D34u, 0x00299D50u, 0x00299D88u, 0x00299DA4u, 0x00299DE0u, 0x00299DFCu, 0x00299D20u, 0x00299DD4u, 0u}, Forma::B);
}

Task fighter_enter_stagger_0305_0029A080(Guest &g) {
    return plantilla_tareas(g, {773u, 1180u, 0u, 0x0029A0C4u, 0x0029A0E0u, 0x0029A118u, 0x0029A134u, 0x0029A170u, 0x0029A18Cu, 0x0029A0B0u, 0x0029A164u, 0u}, Forma::B);
}

Task fighter_enter_stagger_0304_0029A1B0(Guest &g) {
    return plantilla_tareas(g, {772u, 1170u, 0u, 0x0029A1F4u, 0x0029A210u, 0x0029A248u, 0x0029A264u, 0x0029A2A0u, 0x0029A2BCu, 0x0029A1E0u, 0x0029A294u, 0u}, Forma::B);
}

Task fighter_enter_stagger_0302_0029A420(Guest &g) {
    return plantilla_tareas(g, {770u, 1020u, 1u, 0x0029A464u, 0x0029A480u, 0x0029A4B8u, 0x0029A4D4u, 0x0029A510u, 0x0029A52Cu, 0x0029A450u, 0x0029A504u, 0u}, Forma::B);
}

Task fighter_enter_stagger_0301_0029A550(Guest &g) {
    return plantilla_tareas(g, {769u, 1010u, 1u, 0x0029A594u, 0x0029A5B0u, 0x0029A5E8u, 0x0029A604u, 0x0029A640u, 0x0029A65Cu, 0x0029A580u, 0x0029A634u, 0u}, Forma::B);
}

Task fighter_enter_stagger_0303_0029A2E0(Guest &g) {
    return plantilla_tareas(g, {771u, 1030u, 0u, 0x0029A348u, 0x0029A364u, 0x0029A39Cu, 0x0029A3B8u, 0x0029A3F4u, 0x0029A330u, 0x0029A31Cu, 0x0029A3E8u, 0u}, Forma::C);
}

// FUN_00299430: segun a1 (16 bits) llama a una de diez funciones y devuelve 1; con cualquier otro valor devuelve 0.
Task fighter_start_airborne_reaction_00299430(Guest &g) {
    Cpu &c = *g.c;
    struct Caso { std::uint32_t valor, destino, vuelta; };
    static constexpr Caso casos[] = {{22u, 0x00299140u, 0x00299554u}, {21u, 0x00299180u, 0x00299544u},
                                     {8u, 0x002991C0u, 0x00299534u},  {7u, 0x00299050u, 0x00299524u},
                                     {6u, 0x00299200u, 0x00299514u},  {5u, 0x00299240u, 0x00299504u},
                                     {4u, 0x00298C10u, 0x002994F4u},  {3u, 0x00299280u, 0x002994E4u},
                                     {2u, 0x002992C0u, 0x002994D4u},  {1u, 0x00299300u, 0x002994C4u}};
    c.r[a1].d[0] &= 65535u;
    c.r[v0].d[0] = 0u;
    set32(c.r[v1], 22u);
    g.cycles(6);
    bool found = false;
    for (const Caso &caso : casos) {
        if (caso.valor != 22u) {
            set32(c.r[v1], caso.valor);
            g.cycles(3);
        }
        if (c.r[a1].d[0] != c.r[v1].d[0]) continue;
        found = true;
        g.cycles(2);
        co_await g.invoke(caso.destino, caso.vuelta);
        g.cycles(caso.valor != 22u ? 2 : 1);
        c.r[v0].d[0] = 1u;
        g.cycles(1);
        break;
    }
    if (found) {
        g.cycles(2);
    } else {
        g.cycles(4);
    }
    co_return c.r[v0].d[0];
}

// FUN_0029B740: si 002B3C50 (a0 = a0+16224, a1 = 17) devuelve 0 y la accion no es la de gp-30464 (16 bits),
// llama a 0029E440 (a1 = 1, a2 = 271), a 002A6AA0 si a2 no es 0, y pone a 1 los bytes +17216/17217/17296/17297.
Task fighter_enter_guard_010F_0029B740(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t s2 = c.r[a0].d[0];
    const std::uint64_t s1 = c.r[a1].d[0];
    const std::uint64_t s0 = c.r[a2].d[0];
    const std::uint32_t self = static_cast<std::uint32_t>(s2);
    set32(c.r[a0], self + luchador::estado);
    g.cycles(11);
    set32(c.r[a1], 17u);
    co_await g.invoke(0x002B3C50u, 0x0029B76Cu);
    g.cycles(2);
    if (c.r[v0].d[0] == 0u) {
        c.r[a0].d[0] = g.read16(c.r[gp].w[0] - 30464u);
        c.r[v1].d[0] = g.read16(self + luchador::accion);
        g.cycles(4);
        if (c.r[a0].d[0] == c.r[v1].d[0]) {
            g.cycles(7);
            co_return c.r[v0].d[0];
        }
        g.write32(self + 40u, 0u);
        c.r[v0].d[0] = 0u;
        g.write32(self + 36u, 0u);
        c.r[a3].d[0] = 0u;
        c.r[v1].sd[0] = static_cast<std::int32_t>(0x3F800000u);  // 1.0
        g.write8(self + 32u, 0u);
        g.write32(self + luchador::escala_tiempo, c.r[v1].w[0]);
        set32(c.r[a2], 271u);
        set32(c.r[a1], 1u);
        g.cycles(12);
        c.r[a0].d[0] = s2;
        co_await g.invoke(0x0029E440u, 0x0029B7BCu);
        g.cycles(2);
        if (s0 != 0u) {
            c.r[v0].sd[0] = static_cast<std::int32_t>(0x40400000u);  // 3.0
            c.r[a0].d[0] = s2;
            c.f[12] = c.r[v0].w[0];
            set32(c.r[a1], 100u);
            g.cycles(6);
            set32(c.r[a2], 1u);
            co_await g.invoke(0x002A6AA0u, 0x0029B848u);
            g.cycles(2);
            g.write8(self + 15108u, 0u);
            co_await g.loop(0x0029B7C8u);
        } else {
            g.write8(self + 15108u, 0u);
            g.cycles(1);
        }
        set32(c.r[v1], 1u);
        g.write8(self + 1760u, 0u);
        g.write16(self + luchador::golpes_seguidos, 0u);
        g.write8(self + 17216u, static_cast<std::uint8_t>(c.r[v1].w[0]));
        g.write8(self + 17296u, static_cast<std::uint8_t>(c.r[v1].w[0]));
        g.write8(self + 17217u, static_cast<std::uint8_t>(c.r[v1].w[0]));
        g.cycles(8);
        g.write8(self + 17297u, static_cast<std::uint8_t>(c.r[v1].w[0]));
        if (s1 != 0u) {
            c.f[1] = g.read32(self + luchador::pausa_guardia_justa);
            c.f[0] = 0u;
            fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
            g.cycles(6);
            if ((c.fcr31 & kFpuCondition) != 0u) {
                set32(c.r[a0], g.read32(c.r[gp].w[0] - 28968u));
                set32(c.r[v1], 6u);
                c.r[a0].d[0] = g.read16(c.r[a0].w[0] + combate::camara_pelea + camara_pelea::modo);
                g.cycles(5);
                if (c.r[a0].d[0] != c.r[v1].d[0]) {
                    c.r[v1].sd[0] = static_cast<std::int32_t>(0x00470000u);
                    c.f[0] = g.read32(c.r[v1].w[0] - 1952u);
                    g.write32(self + luchador::ventana_guardia_justa, c.f[0]);
                    g.cycles(3);
                }
            }
            c.r[v1].sd[0] = static_cast<std::int32_t>(0x00470000u);
            c.f[0] = g.read32(c.r[v1].w[0] + 136u);
            g.cycles(4);
            g.write32(self + luchador::pausa_guardia_justa, c.f[0]);
            co_await g.loop(0x0029B784u);
            g.cycles(7);
            co_return c.r[v0].d[0];
        }
    }
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_0029BAF0: con id de personaje entre 29 y 65535 llama a 0029DE50 con f12 = los 16 bits de 0x0046F870; con menos de
// 29 exige accion 267, a0+1736 = 51 y a0+16868 por encima del float de 0x0046F950 antes de llamar a 0028F6B0,
// 0029E440 (a1 = 2, a2 = 268), 002A6AA0 (a1 = 52) y 002A74B0 (a1 = 46).
Task fighter_enter_run_stop_010C_0029BAF0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t s0 = c.r[a0].d[0];
    const std::uint32_t self = static_cast<std::uint32_t>(s0);
    c.r[a0].d[0] = g.read16(c.r[a0].w[0] + luchador::id_personaje);
    c.r[v1].d[0] = c.r[a0].sd[0] < 29 ? 1u : 0u;
    g.cycles(8);
    if (c.r[v1].d[0] != 0u) {
        g.cycles(2);
        c.r[v1].d[0] = 0u;
        co_await g.loop(0x0029BB28u);
    } else {
        const bool below = c.r[a0].sd[0] < 38;
        g.cycles(3);
        if (below) {
            g.cycles(2);
            c.r[v1].d[0] = 1u;
        } else {
            c.r[v1].d[0] = 2u;
            g.cycles(1);
        }
    }
    c.r[v1].d[0] &= 65535u;
    g.cycles(3);
    if (c.r[v1].d[0] == 0u) {
        c.r[a0].d[0] = g.read16(self + luchador::accion);
        set32(c.r[v1], accion_luchador::carrera);
        g.cycles(4);
        if (c.r[a0].d[0] != c.r[v1].d[0]) {
            g.cycles(4);
            co_return c.r[v0].d[0];
        }
        c.r[a0].d[0] = g.read16(self + 1736u);
        set32(c.r[v1], 51u);
        g.cycles(4);
        if (c.r[a0].d[0] != c.r[v1].d[0]) {
            g.cycles(4);
            co_return c.r[v0].d[0];
        }
        c.r[v1].sd[0] = static_cast<std::int32_t>(0x00470000u);
        c.f[1] = g.read32(self + luchador::tiempo_accion);
        c.f[0] = g.read32(c.r[v1].w[0] - 1712u);
        fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
        g.cycles(6);
        if ((c.fcr31 & kFpuCondition) != 0u) {
            g.cycles(4);
            co_return c.r[v0].d[0];
        }
        g.cycles(2);
        set32(c.r[a0], self + 15104u);
        co_await g.invoke(0x0028F6B0u, 0x0029BB74u);
        c.r[v0].d[0] = 0u;
        set32(c.r[a2], 268u);
        c.r[a3].d[0] = 0u;
        set32(c.r[a1], 2u);
        g.cycles(7);
        c.r[a0].d[0] = s0;
        co_await g.invoke(0x0029E440u, 0x0029BB90u);
        c.f[12] = 0u;
        c.r[a0].d[0] = s0;
        set32(c.r[a1], 52u);
        c.r[a2].d[0] = 0u;
        g.cycles(6);
        g.write8(self + 15108u, 0u);
        co_await g.invoke(0x002A6AA0u, 0x0029BBA8u);
        c.r[a0].d[0] = s0;
        set32(c.r[a1], 46u);
        g.cycles(4);
        c.r[a2].d[0] = 0u;
        co_await g.invoke(0x002A74B0u, 0x0029BBB8u);
        set32(c.r[v1], 1u);
        g.write8(self + 17808u, static_cast<std::uint8_t>(c.r[v1].w[0]));
        g.cycles(7);
        co_return c.r[v0].d[0];
    }
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x00470000u);
    c.r[v0].d[0] = g.read16(c.r[v0].w[0] - 1936u);
    g.cycles(4);
    // los 16 bits leidos nunca son negativos: la rama de conversion sin signo del original no se alcanza
    c.f[0] = c.r[v0].w[0];
    g.cycles(3);
    c.f[12] = fp::cvt_s_w(c.f[0]);
    c.r[a0].d[0] = s0;
    g.cycles(3);
    c.r[a1].d[0] = 0u;
    co_await g.invoke(0x0029DE50u, 0x0029BC14u);
    g.cycles(2);
    co_await g.loop(0x0029BBC0u);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_0028DA90: si a1 (16 bits) no es 0 llama a 00322CE0 y 0013EF40; despues llama a 001FAC30, escribe punteros y
// constantes en el objeto de a0 y en el de a0+256, llama a 001020B0, pone a 0 los bytes +14784..14809, llama a 003BA410
// y devuelve a0.
Task func_0028DA90(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t s0 = c.r[a1].d[0];
    c.r[v0].sd[0] = static_cast<std::int64_t>(s0 << 48) >> 48;
    g.cycles(9);
    const bool wide = c.r[v0].d[0] != 0u;
    const std::uint64_t s1 = c.r[a0].d[0];
    const std::uint32_t self = static_cast<std::uint32_t>(s1);
    if (wide) {
        set32(c.r[a0], self + 14912u);
        set32(c.r[v0], self + 14976u);
        g.write32(self + 880u, c.r[a0].w[0]);
        g.cycles(5);
        g.write32(self + 256u, c.r[v0].w[0]);
        co_await g.invoke(0x00322CE0u, 0x0028DBACu);
        g.cycles(2);
        set32(c.r[a0], self + 14976u);
        co_await g.invoke(0x0013EF40u, 0x0028DBB4u);
        g.cycles(2);
        c.r[a0].d[0] = s1;
        co_await g.loop(0x0028DAB8u);
    } else {
        c.r[a0].d[0] = s1;
        g.cycles(1);
    }
    g.cycles(2);
    c.r[a1].d[0] = 0u;
    co_await g.invoke(0x001FAC30u, 0x0028DAC0u);
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x004D0000u);
    set32(c.r[t4], 0x004D0000u);
    set32(c.r[v0], c.r[v0].w[0] - 20192u);
    c.r[t2].sd[0] = static_cast<std::int32_t>(0x004D0000u);
    g.write32(self + 276u, c.r[v0].w[0]);
    c.r[t1].sd[0] = static_cast<std::int32_t>(0x004D0000u);
    set32(c.r[t3], g.read32(self + 256u));
    set32(c.r[t4], c.r[t4].w[0] - 19944u);
    c.r[a1].sd[0] = static_cast<std::int32_t>(0x00290000u);
    c.r[a2].sd[0] = static_cast<std::int32_t>(0x00280000u);
    set32(c.r[t2], c.r[t2].w[0] - 20120u);
    set32(c.r[t1], c.r[t1].w[0] - 20088u);
    set32(c.r[v1], self + 14976u);
    set32(c.r[v0], 0u - 1u);
    set32(c.r[a0], self + 6944u);
    set32(c.r[a1], c.r[a1].w[0] - 8832u);
    set32(c.r[a2], c.r[a2].w[0] - 21056u);
    set32(c.r[a3], 560u);
    g.write32(c.r[t3].w[0] + 16u, c.r[t4].w[0]);
    set32(c.r[t0], 14u);
    g.write32(self + 432u, c.r[t2].w[0]);
    g.write32(self + 760u, c.r[t1].w[0]);
    set32(c.r[t1], g.read32(self + 256u));
    set32(c.r[v1], c.r[v1].w[0] - c.r[t1].w[0]);
    g.write32(c.r[t1].w[0] + 20u, c.r[v1].w[0]);
    g.cycles(27);
    g.write32(self + 6928u, c.r[v0].w[0]);
    co_await g.invoke(0x001020B0u, 0x0028DB2Cu);
    c.r[a0].d[0] = 0u;
    g.cycles(1);
    bool again = true;
    while (again) {
        set32(c.r[v1], self + c.r[a0].w[0]);
        g.write8(c.r[v1].w[0] + 14784u, 0u);
        set32(c.r[a0], c.r[a0].w[0] + 8u);
        g.write8(c.r[v1].w[0] + 14785u, 0u);
        c.r[v0].d[0] = c.r[a0].d[0] < 18u ? 1u : 0u;
        for (std::uint32_t offset = 14786u; offset < 14791u; ++offset) g.write8(c.r[v1].w[0] + offset, 0u);
        g.cycles(12);
        again = c.r[v0].d[0] != 0u;
        g.write8(c.r[v1].w[0] + 14791u, 0u);
        if (again) co_await g.loop(0x0028DB30u);
    }
    set32(c.r[v1], c.r[a0].w[0] + self);
    set32(c.r[v0], c.r[a0].w[0] + 1u);
    g.write8(c.r[v1].w[0] + 14784u, 0u);
    set32(c.r[v0], c.r[v0].w[0] + self);
    g.write8(c.r[v0].w[0] + 14784u, 0u);
    set32(c.r[a0], self + 14816u);
    g.write32(self + 14864u, 0u);
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x3F800000u);  // 1.0
    g.write32(self + 14868u, 0u);
    g.write32(self + 14872u, 0u);
    g.cycles(12);
    g.write32(self + 14876u, c.r[v0].w[0]);
    co_await g.invoke(0x003BA410u, 0x0028DB90u);
    g.cycles(2);
    c.r[v0].d[0] = s1;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_0028D080: para i = 0..9 toma el objeto a0 + i*2416 (+6944), llama a sus metodos +16 (en +0 y en +336 de su tabla)
// y guarda el objeto en la primera casilla libre del arreglo de punteros de a1 que empieza en el indice que dan los dos
// valores devueltos; guarda el indice en +7438 del registro y suma 1 a a1+808.
Task func_0028D080(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t list = c.r[a0].d[0];
    const std::uint64_t slots = c.r[a1].d[0];
    std::uint64_t slot = c.r[s2].d[0];
    std::uint64_t index = 0u;
    g.cycles(12);
    bool more = true;
    while (more) {
        c.r[v1].d[0] = index & 65535u;
        set32(c.r[v0], c.r[v1].w[0] << 3);
        set32(c.r[v1], c.r[v0].w[0] - c.r[v1].w[0]);
        set32(c.r[v0], c.r[v1].w[0] << 2);
        set32(c.r[v0], c.r[v1].w[0] + c.r[v0].w[0]);
        set32(c.r[v0], c.r[v0].w[0] << 4);
        const std::uint32_t record = static_cast<std::uint32_t>(list) + c.r[v0].w[0];
        set32(c.r[t9], g.read32(record + 7280u));
        const std::uint64_t object = static_cast<std::uint64_t>(static_cast<std::int32_t>(record + 6944u));
        set32(c.r[t9], g.read32(c.r[t9].w[0] + 16u));
        g.cycles(12);
        c.r[a0].d[0] = object;
        co_await g.invoke(c.r[t9].w[0], 0x0028D0E0u);
        c.r[v1].d[0] = c.r[v0].d[0] & 65535u;
        set32(c.r[v0], 2u);
        g.cycles(4);
        if (c.r[v1].d[0] != c.r[v0].d[0]) {
            g.cycles(2);
            set32(c.r[v0], 10u);
        } else {
            c.r[v0].d[0] = 0u;
            g.cycles(1);
        }
        set32(c.r[t9], g.read32(static_cast<std::uint32_t>(object) + 336u));
        const std::uint64_t first = c.r[v0].d[0] & 65535u;
        set32(c.r[t9], g.read32(c.r[t9].w[0] + 16u));
        g.cycles(5);
        c.r[a0].d[0] = object;
        co_await g.invoke(c.r[t9].w[0], 0x0028D110u);
        c.r[a0].d[0] = c.r[v0].d[0] & 65535u;
        set32(c.r[v1], 2u);
        g.cycles(4);
        if (c.r[a0].d[0] != c.r[v1].d[0]) {
            g.cycles(2);
            set32(c.r[v1], 192u);
        } else {
            set32(c.r[v1], 10u);
            g.cycles(1);
        }
        c.r[a2].d[0] = first & 65535u;
        c.r[v1].d[0] &= 65535u;
        set32(c.r[a1], c.r[a2].w[0] + c.r[v1].w[0]);
        const bool any = c.r[a2].sd[0] < c.r[a1].sd[0];
        g.cycles(6);
        bool free_found = false;
        bool scan = any;
        while (scan) {
            c.r[a0].d[0] = c.r[a2].d[0] & 65535u;
            set32(c.r[v1], c.r[a0].w[0] << 2);
            set32(c.r[a3], static_cast<std::uint32_t>(slots) + c.r[v1].w[0]);
            set32(c.r[v1], g.read32(c.r[a3].w[0]));
            g.cycles(6);
            if (c.r[v1].d[0] == 0u) {
                g.cycles(2);
                slot = c.r[a0].d[0];
                free_found = true;
                break;
            }
            set32(c.r[v1], c.r[a2].w[0] + 1u);
            c.r[a2].d[0] = c.r[v1].d[0] & 65535u;
            c.r[v1].d[0] = c.r[a2].sd[0] < c.r[a1].sd[0] ? 1u : 0u;
            g.cycles(5);
            scan = c.r[v1].d[0] != 0u;
            if (scan) co_await g.loop(0x0028D144u);
        }
        if (!free_found) {
            c.r[a3].d[0] = 0u;
            g.cycles(1);
        }
        g.write32(c.r[a3].w[0], static_cast<std::uint32_t>(object));
        set32(c.r[v1], static_cast<std::uint32_t>(index) + 1u);
        g.write16(record + 7438u, static_cast<std::uint16_t>(slot));
        index = c.r[v1].d[0] & 65535u;
        c.r[a0].d[0] = g.read16(static_cast<std::uint32_t>(slots) + 808u);
        c.r[v1].d[0] = static_cast<std::int64_t>(index) < 10 ? 1u : 0u;
        set32(c.r[a0], c.r[a0].w[0] + 1u);
        g.cycles(9);
        more = c.r[v1].d[0] != 0u;
        g.write16(static_cast<std::uint32_t>(slots) + 808u, static_cast<std::uint16_t>(c.r[a0].w[0]));
        if (more) co_await g.loop(0x0028D0B0u);
    }
    g.cycles(10);
    co_return c.r[v0].d[0];
}

// FUN_002B4850: copia los campos +80..+124 y +268..+304 y 18 pares de palabras desde +124 del objeto de a1 al de a0,
// entre una llamada a 0027B290 y otra a 0027B1C0; al final repone en a0+80 el valor que a1+80 tenia al entrar.
Task func_002B4850(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t target = c.r[a0].d[0];
    const std::uint32_t self = static_cast<std::uint32_t>(target);
    const std::uint64_t kept = static_cast<std::uint64_t>(static_cast<std::int16_t>(g.read16(c.r[a1].w[0] + 80u)));
    g.cycles(9);
    const std::uint32_t from = c.r[a1].w[0];
    co_await g.invoke(0x0027B290u, 0x002B4874u);
    c.r[a2].sd[0] = static_cast<std::int16_t>(g.read16(from + 80u));
    c.f[6] = g.read32(from + 88u);
    c.r[a1].d[0] = g.read16(from + 82u);
    c.f[5] = g.read32(from + 92u);
    c.r[a0].d[0] = g.read16(from + 84u);
    c.f[4] = g.read32(from + 96u);
    c.r[v0].d[0] = g.read16(from + 86u);
    c.f[3] = g.read32(from + 100u);
    c.f[2] = g.read32(from + 104u);
    c.r[a3].d[0] = g.read8(from + 116u);
    c.f[1] = g.read32(from + 108u);
    c.r[v1].d[0] = g.read16(from + 118u);
    g.write16(self + 80u, static_cast<std::uint16_t>(c.r[a2].w[0]));
    c.f[0] = g.read32(from + 112u);
    g.write16(self + 82u, static_cast<std::uint16_t>(c.r[a1].w[0]));
    set32(c.r[a2], from + 124u);
    g.write16(self + 84u, static_cast<std::uint16_t>(c.r[a0].w[0]));
    set32(c.r[a1], self + 124u);
    g.write16(self + 86u, static_cast<std::uint16_t>(c.r[v0].w[0]));
    set32(c.r[a0], 18u);
    g.write32(self + 88u, c.f[6]);
    set32(c.r[v0], g.read32(from + 120u));
    g.write32(self + 92u, c.f[5]);
    g.write32(self + 96u, c.f[4]);
    g.write32(self + 100u, c.f[3]);
    g.write32(self + 104u, c.f[2]);
    g.write32(self + 108u, c.f[1]);
    g.write32(self + 112u, c.f[0]);
    g.write8(self + 116u, static_cast<std::uint8_t>(c.r[a3].w[0]));
    g.write16(self + 118u, static_cast<std::uint16_t>(c.r[v1].w[0]));
    g.write32(self + 120u, c.r[v0].w[0]);
    g.cycles(31);
    bool more = true;
    while (more) {
        set32(c.r[v1], g.read32(c.r[a2].w[0]));
        set32(c.r[a0], c.r[a0].w[0] - 1u);
        set32(c.r[v0], g.read32(c.r[a2].w[0] + 4u));
        g.write32(c.r[a1].w[0], c.r[v1].w[0]);
        g.write32(c.r[a1].w[0] + 4u, c.r[v0].w[0]);
        set32(c.r[a2], c.r[a2].w[0] + 8u);
        g.cycles(8);
        more = c.r[a0].sd[0] > 0;
        set32(c.r[a1], c.r[a1].w[0] + 8u);
        if (more) co_await g.loop(0x002B48F0u);
    }
    c.f[5] = g.read32(from + 268u);
    c.r[a3].d[0] = g.read8(from + 296u);
    c.f[4] = g.read32(from + 272u);
    c.r[a2].d[0] = g.read16(from + 298u);
    c.f[3] = g.read32(from + 276u);
    c.r[v1].d[0] = g.read16(from + 300u);
    c.f[2] = g.read32(from + 280u);
    c.r[v0].d[0] = g.read16(from + 302u);
    c.f[1] = g.read32(from + 284u);
    set32(c.r[a0], self + 308u);
    c.f[0] = g.read32(from + 288u);
    set32(c.r[a1], from + 308u);
    g.write32(self + 268u, c.f[5]);
    g.write32(self + 272u, c.f[4]);
    g.write32(self + 276u, c.f[3]);
    g.write32(self + 280u, c.f[2]);
    g.write32(self + 284u, c.f[1]);
    c.f[1] = g.read32(from + 292u);
    g.write32(self + 288u, c.f[0]);
    c.f[0] = g.read32(from + 304u);
    g.write32(self + 292u, c.f[1]);
    g.write8(self + 296u, static_cast<std::uint8_t>(c.r[a3].w[0]));
    g.write16(self + 298u, static_cast<std::uint16_t>(c.r[a2].w[0]));
    g.write16(self + 300u, static_cast<std::uint16_t>(c.r[v1].w[0]));
    g.write16(self + 302u, static_cast<std::uint16_t>(c.r[v0].w[0]));
    g.cycles(27);
    g.write32(self + 304u, c.f[0]);
    co_await g.invoke(0x0027B1C0u, 0x002B497Cu);
    g.write16(self + 80u, static_cast<std::uint16_t>(kept));
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_00292B50: si la variante es 0 o mas, limpia +17748..+17757 y el pedido, pone la variante y llama a la cadena
// 29E440, 29F3F0, 28E700, 28E660, 285FE0, 3B5340 y 2B4550; devuelve 1 si lo hizo.
Task fighter_enter_bba_0800_00292B50(Guest &g) {
    Cpu &c = *g.c;
    set32(c.r[v1], 1u);
    c.r[v0].d[0] = 0u;
    const std::uint64_t me = c.r[a0].d[0];
    const std::uint32_t self = static_cast<std::uint32_t>(me);
    g.write8(c.r[a0].w[0] + 16914u, static_cast<std::uint8_t>(c.r[v1].w[0]));
    set32(c.r[a0], g.read32(c.r[gp].w[0] - 28968u));
    set32(c.r[v1], 6u);
    c.r[a0].d[0] = g.read16(c.r[a0].w[0] + combate::camara_pelea + camara_pelea::modo);
    g.cycles(13);
    const bool mode_six = c.r[a0].d[0] == c.r[v1].d[0];
    std::uint64_t variant = ~std::uint64_t{0};
    if (!mode_six) {
        c.r[v1].sd[0] = static_cast<std::int16_t>(g.read16(self + luchador::bba_personaje));
        g.cycles(3);
        if (c.r[v1].d[0] != variant) {
            c.r[v1].d[0] = g.read8(self + 17756u);
            g.cycles(3);
            if (c.r[v1].d[0] == 0u) {
                c.r[v1].d[0] = g.read16(self + luchador::bba_pedido);
                g.cycles(3);
                if (c.r[v1].sd[0] > 0) {
                    set32(c.r[v1], c.r[v1].w[0] - 1u);
                    variant = static_cast<std::uint64_t>(static_cast<std::int64_t>(c.r[v1].d[0] << 48) >> 48);
                    g.cycles(3);
                }
            }
        }
    }
    c.r[v1].d[0] = variant << 48;
    c.r[v1].sd[0] >>= 48;
    g.cycles(4);
    if (c.r[v1].sd[0] >= 0) {
        g.write32(self + 17748u, 0u);
        g.write32(self + 17752u, 0u);
        g.write8(self + 17756u, 0u);
        g.write8(self + 17757u, 0u);
        g.write16(self + luchador::bba_pedido, 0u);
        set32(c.r[v0], g.read32(self + luchador::rival));
        g.cycles(8);
        if (c.r[v0].d[0] == 0u) {
            g.cycles(2);
            c.r[a0].d[0] = me;
            co_await g.invoke(0x0029F140u, 0x00292C80u);
            g.cycles(2);
            set32(c.r[a3], 5u);
            co_await g.loop(0x00292BE8u);
        } else {
            set32(c.r[a3], 5u);
            g.cycles(1);
        }
        set32(c.r[a2], 2048u);
        set32(c.r[a1], 3u);
        g.cycles(4);
        c.r[a0].d[0] = me;
        co_await g.invoke(0x0029E440u, 0x00292BF8u);
        c.r[v0].sd[0] = 0x3F800000;
        c.f[12] = c.r[v0].w[0];
        g.cycles(4);
        c.r[a0].d[0] = me;
        co_await g.invoke(0x0029F3F0u, 0x00292C08u);
        g.write16(self + luchador::golpes_seguidos, 0u);
        set32(c.r[v0], 1u);
        g.write8(self + 17216u, static_cast<std::uint8_t>(c.r[v0].w[0]));
        set32(c.r[a0], self + 15104u);
        g.write8(self + 17296u, static_cast<std::uint8_t>(c.r[v0].w[0]));
        c.r[a1].d[0] = 0u;
        g.write8(self + 17217u, static_cast<std::uint8_t>(c.r[v0].w[0]));
        g.write8(self + 17297u, static_cast<std::uint8_t>(c.r[v0].w[0]));
        g.cycles(10);
        g.write16(self + luchador::bba_variante, static_cast<std::uint16_t>(variant));
        co_await g.invoke(0x0028E700u, 0x00292C30u);
        set32(c.r[a0], self + 15104u);
        g.cycles(3);
        c.r[a1].d[0] = 0u;
        co_await g.invoke(0x0028E660u, 0x00292C3Cu);
        g.write16(self + luchador::variante, static_cast<std::uint16_t>(c.r[v0].w[0]));
        c.r[a1].d[0] = me;
        set32(c.r[v0], g.read32(c.r[gp].w[0] - 28968u));
        g.cycles(5);
        set32(c.r[a0], c.r[v0].w[0] + combate::camara_pelea);
        co_await g.invoke(0x00285FE0u, 0x00292C50u);
        c.r[v0].sd[0] = 0x00480000;
        c.r[a1].d[0] = g.read16(c.r[v0].w[0] + 1792u);
        g.cycles(4);
        set32(c.r[a0], self + 16532u);
        co_await g.invoke(0x003B5340u, 0x00292C60u);
        g.cycles(2);
        set32(c.r[a0], self + luchador::estado);
        co_await g.invoke(0x002B4550u, 0x00292C68u);
        g.write32(self + 16324u, c.f[0]);
        c.r[v0].d[0] = 1u;
        g.cycles(4);
    } else {
        g.cycles(1);
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_00295510: segun el personaje (menor que 29, menor que 38 u otro) y el byte +17624 indexado por (a1 - 2048), si el
// byte +17756 esta en cero pone la accion a1 (29E440, 29F3F0, 2A3B70, 2B4340) y devuelve 1.
Task fighter_enter_technique_00295510(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t action = c.r[a1].d[0];
    const std::uint64_t me = c.r[a0].d[0];
    const std::uint32_t self = static_cast<std::uint32_t>(me);
    c.r[v1].d[0] = g.read16(c.r[a0].w[0] + luchador::id_personaje);
    c.r[v0].d[0] = c.r[v1].sd[0] < 29 ? 1u : 0u;
    g.cycles(11);
    const bool below = c.r[v0].d[0] != 0u;
    std::uint64_t done = 0u;
    if (below) {
        g.cycles(2);
        c.r[v0].d[0] = 0u;
        co_await g.loop(0x00295554u);
    } else {
        const bool middle = c.r[v1].sd[0] < 38;
        g.cycles(3);
        if (middle) {
            g.cycles(2);
            c.r[v0].d[0] = 1u;
        } else {
            c.r[v0].d[0] = 2u;
            g.cycles(1);
        }
    }
    c.r[v0].d[0] &= 65535u;
    g.cycles(3);
    if (c.r[v0].d[0] == 0u) {
        c.r[v0].d[0] = action << 48;
        c.r[v0].sd[0] >>= 48;
        c.r[v0].d[0] &= 65535u;
        set32(c.r[v0], c.r[v0].w[0] - 2048u);
        c.r[v0].d[0] &= 65535u;
        set32(c.r[v0], c.r[v0].w[0] + self);
        c.r[v0].d[0] = g.read8(c.r[v0].w[0] + 17624u);
        g.cycles(9);
        if (c.r[v0].d[0] != 0u) {
            c.r[v1].d[0] = g.read16(c.r[gp].w[0] - 30448u);
            c.r[v0].d[0] = action & 65535u;
            g.cycles(4);
            if (c.r[v1].d[0] != c.r[v0].d[0]) {
                c.r[v0].d[0] = g.read8(self + 17756u);
                g.cycles(3);
                if (c.r[v0].d[0] == 0u) {
                    set32(c.r[v0], g.read32(self + luchador::rival));
                    g.cycles(3);
                    const bool alone = c.r[v0].d[0] == 0u;
                    done = 1u;
                    if (alone) {
                        g.cycles(2);
                        c.r[a0].d[0] = me;
                        co_await g.invoke(0x0029F140u, 0x00295640u);
                        g.cycles(2);
                        g.write32(self + 40u, 0u);
                        co_await g.loop(0x002955B0u);
                    } else {
                        g.write32(self + 40u, 0u);
                        g.cycles(1);
                    }
                    c.r[a2].d[0] = action << 48;
                    g.write32(self + 36u, 0u);
                    c.r[v0].sd[0] = 0x3F800000;
                    g.write8(self + 32u, 0u);
                    c.r[a2].sd[0] >>= 48;
                    set32(c.r[a3], 1u);
                    g.write32(self + luchador::escala_tiempo, c.r[v0].w[0]);
                    set32(c.r[a1], 3u);
                    g.cycles(10);
                    c.r[a0].d[0] = me;
                    co_await g.invoke(0x0029E440u, 0x002955D8u);
                    c.r[v0].sd[0] = 0x3F800000;
                    c.f[12] = c.r[v0].w[0];
                    g.cycles(4);
                    c.r[a0].d[0] = me;
                    co_await g.invoke(0x0029F3F0u, 0x002955E8u);
                    g.cycles(2);
                    c.r[a0].d[0] = me;
                    co_await g.invoke(0x002A3B70u, 0x002955F0u);
                    g.write16(self + luchador::golpes_seguidos, 0u);
                    set32(c.r[v0], 1u);
                    g.write8(self + 17216u, static_cast<std::uint8_t>(c.r[v0].w[0]));
                    set32(c.r[a0], self + luchador::estado);
                    g.write8(self + 17296u, static_cast<std::uint8_t>(c.r[v0].w[0]));
                    g.write8(self + 17217u, static_cast<std::uint8_t>(c.r[v0].w[0]));
                    g.cycles(8);
                    g.write8(self + 17297u, static_cast<std::uint8_t>(c.r[v0].w[0]));
                    co_await g.invoke(0x002B4340u, 0x00295610u);
                    g.cycles(2);
                    if (c.r[v0].d[0] != 0u) {
                        c.r[v0].sd[0] = 0x00480000;
                        c.r[a1].d[0] = g.read16(c.r[v0].w[0] + 1768u);
                        g.cycles(4);
                        set32(c.r[a0], self + 16532u);
                        co_await g.invoke(0x003B5340u, 0x00295628u);
                    }
                }
            }
        }
    }
    g.cycles(2);
    c.r[v0].d[0] = done;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_002B3260: pide 002AAAE0 con el u16 +76; segun el float que deja en la pila (cero, menor que el de 0x00470010 u otro)
// compara el u16 +16818 del objeto de 002B15F0 con 273, -30320(gp), -30328(gp) o -30324(gp) y, si difiere, llama a 29DE50,
// 29DBF0 o 29D9A0; devuelve 1 si llamo.
Task player_control_free_move_002B3260(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t me = c.r[a0].d[0];
    const std::uint32_t self = static_cast<std::uint32_t>(me);
    c.r[a1].d[0] = g.read16(self + 76u);
    set32(c.r[a0], c.r[sp].w[0] + 56u);
    g.cycles(9);
    std::uint64_t done = 0u;
    co_await g.invoke(0x002AAAE0u, 0x002B3284u);
    c.f[1] = g.read32(c.r[sp].w[0] + 60u);
    c.f[0] = 0u;
    fpu_compare(c, fp::key(c.f[0]) == fp::key(c.f[1]));
    g.cycles(6);
    if ((c.fcr31 & kFpuCondition) != 0u) {
        g.cycles(2);
        c.r[a0].d[0] = me;
        co_await g.invoke(0x002B15F0u, 0x002B331Cu);
        c.r[v1].d[0] = g.read16(c.r[v0].w[0] + 16818u);
        set32(c.r[v0], 273u);
        g.cycles(4);
        if (c.r[v1].d[0] == c.r[v0].d[0]) {
            co_await g.loop(0x002B330Cu);
        } else {
            g.cycles(2);
            c.r[a0].d[0] = me;
            co_await g.invoke(0x002B15F0u, 0x002B3334u);
            c.r[v0].d[0] = g.read16(c.r[v0].w[0] + 16818u);
            c.r[v1].d[0] = g.read16(c.r[gp].w[0] - 30320u);
            g.cycles(4);
            if (c.r[v1].d[0] == c.r[v0].d[0]) {
                co_await g.loop(0x002B330Cu);
            } else {
                g.cycles(2);
                c.r[a0].d[0] = me;
                co_await g.invoke(0x002B15F0u, 0x002B334Cu);
                c.r[a0].d[0] = c.r[v0].d[0];
                c.r[v0].sd[0] = 0x40800000;
                c.f[12] = c.r[v0].w[0];
                g.cycles(5);
                c.r[a1].d[0] = 0u;
                co_await g.invoke(0x0029DE50u, 0x002B3360u);
                g.cycles(2);
                done = 1u;
                co_await g.loop(0x002B330Cu);
            }
        }
    } else {
        c.r[v0].sd[0] = 0x00470000;
        c.f[0] = g.read32(c.r[v0].w[0] + 16u);
        fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
        g.cycles(5);
        if ((c.fcr31 & kFpuCondition) != 0u) {
            g.cycles(2);
            c.r[a0].d[0] = me;
            co_await g.invoke(0x002B15F0u, 0x002B32B8u);
            c.r[v0].d[0] = g.read16(c.r[v0].w[0] + 16818u);
            c.r[v1].d[0] = g.read16(c.r[gp].w[0] - 30328u);
            g.cycles(4);
            if (c.r[v1].d[0] != c.r[v0].d[0]) {
                g.cycles(2);
                c.r[a0].d[0] = me;
                co_await g.invoke(0x002B15F0u, 0x002B32D0u);
                g.cycles(2);
                c.r[a0].d[0] = c.r[v0].d[0];
                co_await g.invoke(0x0029DBF0u, 0x002B32D8u);
                g.cycles(2);
                done = 1u;
            }
        } else {
            g.cycles(2);
            c.r[a0].d[0] = me;
            co_await g.invoke(0x002B15F0u, 0x002B32E8u);
            c.r[v0].d[0] = g.read16(c.r[v0].w[0] + 16818u);
            c.r[v1].d[0] = g.read16(c.r[gp].w[0] - 30324u);
            g.cycles(4);
            if (c.r[v1].d[0] != c.r[v0].d[0]) {
                g.cycles(2);
                c.r[a0].d[0] = me;
                co_await g.invoke(0x002B15F0u, 0x002B3300u);
                g.cycles(2);
                c.r[a0].d[0] = c.r[v0].d[0];
                co_await g.invoke(0x0029D9A0u, 0x002B3308u);
                done = 1u;
                g.cycles(1);
            }
        }
    }
    g.cycles(2);
    c.r[v0].d[0] = done;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_002A3FC0: con a1 en cero copia los floats +16228..+16240 de a2 al luchador (antes llama a 2B0A80 si no hay rival) y llama a
// 2B3D20 (con el u16 +16282) y 2B3CE0, devolviendo 1; con a1 distinto de cero devuelve 0 si hay rival, y si no, segun la accion (2049..2053) llama o no a 2B0A80.
Task func_002A3FC0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t me = c.r[a0].d[0];
    const std::uint32_t self = static_cast<std::uint32_t>(me);
    const bool with_flag = c.r[a1].d[0] != 0u;
    const std::uint64_t source = c.r[a2].d[0];
    const std::uint32_t from = static_cast<std::uint32_t>(source);
    g.cycles(8);
    set32(c.r[v0], g.read32(self + luchador::rival));
    g.cycles(3);
    if (!with_flag) {
        if (c.r[v0].d[0] == 0u) {
            g.cycles(2);
            c.r[a1].d[0] = source;
            co_await g.invoke(0x002B0A80u, 0x002A40C0u);
            g.cycles(2);
            c.f[0] = g.read32(from + 16228u);
            co_await g.loop(0x002A4004u);
        } else {
            c.f[0] = g.read32(from + 16228u);
            g.cycles(1);
        }
        set32(c.r[a0], self + luchador::estado);
        c.r[a2].d[0] = source;
        g.write32(self + 16932u, c.f[0]);
        c.f[0] = g.read32(from + 16232u);
        g.write32(self + 16232u, c.f[0]);
        c.f[0] = g.read32(from + 16236u);
        g.write32(self + 16936u, c.f[0]);
        c.f[0] = g.read32(from + 16240u);
        g.write32(self + 16884u, c.f[0]);
        c.r[a1].d[0] = g.read16(from + 16282u);
        g.cycles(12);
        const std::uint32_t block = from + 16224u;
        co_await g.invoke(0x002B3D20u, 0x002A4034u);
        c.r[a1].d[0] = g.read16(block + 60u);
        c.f[12] = g.read32(block + 64u);
        g.cycles(4);
        set32(c.r[a0], self + luchador::estado);
        co_await g.invoke(0x002B3CE0u, 0x002A4044u);
        g.cycles(2);
        set32(c.r[v0], 1u);
        g.cycles(6);
        co_return c.r[v0].d[0];
    }
    if (c.r[v0].d[0] == 0u) {
        c.r[v1].d[0] = g.read16(self + luchador::accion);
        set32(c.r[v0], 2053u);
        g.cycles(4);
        bool listed = c.r[v1].d[0] == c.r[v0].d[0];
        c.r[a0].d[0] = 0u;
        for (std::uint32_t action = 2052u; !listed && action >= 2049u; --action) {
            set32(c.r[v0], action);
            g.cycles(3);
            listed = c.r[v1].d[0] == c.r[v0].d[0];
        }
        if (listed) {
            c.r[a0].d[0] = 1u;
            c.r[v0].d[0] = c.r[a0].d[0] & 255u;
            g.cycles(2);
        } else {
            g.cycles(2);
            c.r[v0].d[0] = c.r[a0].d[0] & 255u;
        }
        g.cycles(2);
        if (c.r[v0].d[0] != 0u) {
            co_await g.loop(0x002A3FECu);
        } else {
            c.r[a0].d[0] = me;
            g.cycles(3);
            c.r[a1].d[0] = source;
            co_await g.invoke(0x002B0A80u, 0x002A40B0u);
            g.cycles(2);
            co_await g.loop(0x002A3FECu);
        }
    }
    g.cycles(2);
    c.r[v0].d[0] = 0u;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_002A3E70: si el float +16872 es menor o igual que 0, el u16 +492 de a2 es menor que 10 y el u16 +496 no es 2,
// busca un luchador con 0028A550 a partir de la palabra +484 de a1, copia en el los floats +372..+384 de a1 y llama a
// 2B3D20, 2B3CE0 y 2A4200; devuelve 1 si lo hizo.
Task func_002A3E70(Guest &g) {
    Cpu &c = *g.c;
    c.r[v0].d[0] = 0u;
    c.f[0] = 0u;
    set32(c.r[v1], 1u);
    const std::uint64_t me = c.r[a0].d[0];
    const std::uint32_t self = static_cast<std::uint32_t>(me);
    const std::uint64_t data = c.r[a1].d[0];
    const std::uint32_t values = static_cast<std::uint32_t>(data);
    c.f[1] = g.read32(c.r[a0].w[0] + 16872u);
    fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
    g.cycles(16);
    const bool expired = (c.fcr31 & kFpuCondition) != 0u;
    const std::uint64_t entry = c.r[a2].d[0];
    const std::uint32_t item = static_cast<std::uint32_t>(entry);
    if (expired) {
        c.r[v1].d[0] = 0u;
        g.cycles(1);
    }
    c.r[v1].d[0] &= 255u;
    g.cycles(3);
    if (c.r[v1].d[0] == 0u) {
        c.r[v1].d[0] = g.read16(item + 492u);
        const bool small = c.r[v1].sd[0] < 10;
        g.cycles(4);
        if (small) {
            c.r[a0].d[0] = g.read16(item + 496u);
            set32(c.r[v1], 2u);
            g.cycles(4);
            if (c.r[a0].d[0] != c.r[v1].d[0]) {
                set32(c.r[a0], g.read32(values + 484u));
                set32(c.r[v0], g.read32(c.r[gp].w[0] - 28968u));
                set32(c.r[v1], c.r[a0].w[0] >> 16);
                c.r[a1].d[0] = c.r[a0].d[0] & 65535u;
                c.r[a0].d[0] = c.r[v1].d[0] & 65535u;
                set32(c.r[v1], c.r[a0].w[0] << 5);
                set32(c.r[v1], c.r[v1].w[0] + c.r[a0].w[0]);
                set32(c.r[v1], c.r[v1].w[0] << 2);
                set32(c.r[v0], c.r[v0].w[0] + c.r[v1].w[0]);
                g.cycles(11);
                set32(c.r[a0], c.r[v0].w[0] + 276u);
                co_await g.invoke(0x0028A550u, 0x002A3F0Cu);
                const std::uint64_t found = c.r[v0].d[0];
                set32(c.r[v0], g.read32(self + 96u));
                g.cycles(4);
                if (c.r[v0].d[0] == 0u) {
                    c.r[a0].d[0] = me;
                    g.cycles(3);
                    c.r[a1].d[0] = found;
                    co_await g.invoke(0x002B0A80u, 0x002A3F98u);
                    g.cycles(2);
                    c.f[0] = g.read32(values + 372u);
                    co_await g.loop(0x002A3F20u);
                } else {
                    c.f[0] = g.read32(values + 372u);
                    g.cycles(1);
                }
                set32(c.r[a0], self + 16224u);
                c.r[a2].d[0] = found;
                g.write32(self + 16932u, c.f[0]);
                c.f[0] = g.read32(values + 376u);
                g.write32(self + 16232u, c.f[0]);
                c.f[0] = g.read32(values + 380u);
                g.write32(self + 16936u, c.f[0]);
                c.f[0] = g.read32(values + 384u);
                g.write32(self + 16884u, c.f[0]);
                c.r[a1].d[0] = g.read16(values + 426u);
                g.cycles(12);
                const std::uint32_t block = values + 368u;
                co_await g.invoke(0x002B3D20u, 0x002A3F50u);
                c.r[a1].d[0] = g.read16(block + 60u);
                c.f[12] = g.read32(block + 64u);
                g.cycles(4);
                set32(c.r[a0], self + 16224u);
                co_await g.invoke(0x002B3CE0u, 0x002A3F60u);
                c.r[a1].d[0] = g.read16(item + 492u);
                c.r[a2].d[0] = found;
                c.r[t0].d[0] = data;
                c.r[a3].d[0] = entry;
                g.cycles(6);
                c.r[a0].d[0] = me;
                co_await g.invoke(0x002A4200u, 0x002A3F78u);
                set32(c.r[v1], 1u);
                c.r[v0].d[0] = 1u;
                g.write8(self + 16957u, static_cast<std::uint8_t>(c.r[v1].w[0]));
                g.cycles(5);
                g.cycles(7);
                co_return c.r[v0].d[0];
            }
        }
    }
    g.cycles(1);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_002B23D0: prueba 002B2CE0, 0029C120, el byte +66, 002B2AB0, 002AC0C0 y 002ABEC0 en orden, y segun lo que dan llama
// a 0029B740, 00295510 o 0029BAF0 con el objeto de 002B15F0; devuelve 1 si alguna de las pruebas lo marco.
Task func_002B23D0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t me = c.r[a0].d[0];
    const std::uint32_t self = static_cast<std::uint32_t>(me);
    g.cycles(7);
    std::uint64_t done = 0u;
    co_await g.invoke(0x002B2CE0u, 0x002B23ECu);
    g.cycles(2);
    if (c.r[v0].d[0] != 0u) {
        done = 1u;
        g.cycles(1);
    }
    g.cycles(2);
    c.r[a0].d[0] = me;
    co_await g.invoke(0x002B15F0u, 0x002B2400u);
    g.cycles(2);
    c.r[a0].d[0] = c.r[v0].d[0];
    co_await g.invoke(0x0029C120u, 0x002B2408u);
    g.cycles(2);
    if (c.r[v0].d[0] != 0u) {
        c.r[v0].d[0] = done & 255u;
        g.cycles(3);
        if (c.r[v0].d[0] == 0u) {
            c.r[v0].d[0] = g.read8(self + 66u);
            g.cycles(3);
            if (c.r[v0].d[0] == 0u) {
                c.r[a0].d[0] = g.read16(self + 76u);
                g.cycles(3);
                done = 0u;
                co_await g.invoke(0x002ABF40u, 0x002B2468u);
                g.cycles(2);
                if (c.r[v0].d[0] != 0u) {
                    g.cycles(2);
                    c.r[a0].d[0] = me;
                    co_await g.invoke(0x002B15F0u, 0x002B2480u);
                    c.r[a0].d[0] = g.read16(self + 76u);
                    g.cycles(3);
                    const std::uint64_t object = c.r[v0].d[0];
                    co_await g.invoke(0x002AC1C0u, 0x002B248Cu);
                    c.r[a0].d[0] = object;
                    c.r[a1].d[0] = c.r[v0].d[0];
                    g.cycles(4);
                    set32(c.r[a2], 1u);
                    co_await g.invoke(0x0029B740u, 0x002B249Cu);
                    g.cycles(2);
                    done = 1u;
                    co_await g.loop(0x002B2470u);
                }
                g.cycles(2);
                c.r[v0].d[0] = done & 255u;
                co_await g.loop(0x002B242Cu);
            } else {
                c.r[v0].d[0] = 0u;
                g.cycles(1);
            }
            done = c.r[v0].d[0] & 255u;
            g.cycles(1);
        }
    }
    c.r[v0].d[0] = done & 255u;
    g.cycles(3);
    if (c.r[v0].d[0] == 0u) {
        c.r[a0].d[0] = me;
        g.cycles(3);
        c.r[a1].d[0] = 0u;
        co_await g.invoke(0x002B2AB0u, 0x002B24B0u);
        g.cycles(2);
        done = c.r[v0].d[0] & 255u;
        co_await g.loop(0x002B243Cu);
    }
    c.r[v0].d[0] = done & 255u;
    g.cycles(3);
    if (c.r[v0].d[0] == 0u) {
        g.cycles(2);
        c.r[a0].d[0] = g.read16(self + 76u);
        co_await g.invoke(0x002AC0C0u, 0x002B24C0u);
        g.cycles(2);
        if (c.r[v0].d[0] == 0u) {
            co_await g.loop(0x002B2448u);
        } else {
            c.r[a0].d[0] = me;
            g.cycles(3);
            const std::uint64_t action = 2049u;
            co_await g.invoke(0x002B15F0u, 0x002B24D4u);
            c.r[a1].d[0] = action << 48;
            c.r[a0].d[0] = c.r[v0].d[0];
            g.cycles(4);
            c.r[a1].sd[0] >>= 48;
            co_await g.invoke(0x00295510u, 0x002B24E4u);
            g.cycles(2);
            done = 1u;
            co_await g.loop(0x002B2448u);
        }
    }
    c.r[v0].d[0] = done & 255u;
    g.cycles(3);
    if (c.r[v0].d[0] == 0u) {
        g.cycles(2);
        c.r[a0].d[0] = g.read16(self + 76u);
        co_await g.invoke(0x002ABEC0u, 0x002B24F4u);
        c.r[v0].d[0] &= 255u;
        g.cycles(3);
        if (c.r[v0].d[0] != 0u) {
            co_await g.loop(0x002B2454u);
        } else {
            g.cycles(2);
            c.r[a0].d[0] = me;
            co_await g.invoke(0x002B15F0u, 0x002B2508u);
            g.cycles(2);
            c.r[a0].d[0] = c.r[v0].d[0];
            co_await g.invoke(0x0029BAF0u, 0x002B2510u);
            g.cycles(2);
            done = 1u;
            co_await g.loop(0x002B2454u);
        }
    }
    g.cycles(2);
    c.r[v0].d[0] = done;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_0028AA80: con a0 distinto de cero pone las tablas de 0x004Cxxxx/0x004Dxxxx en +276, +432, +760 y en la subbase
// (+256), llama a los metodos +12 antes y despues de 00102030 y 001F9090, al metodo +12 de +14976 si a1 no es cero, y
// llama a 00100400 con a0 si a1 es mayor que 0; devuelve a0.
Task func_0028AA80(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t me = c.r[a0].d[0];
    const std::uint32_t self = static_cast<std::uint32_t>(me);
    g.cycles(7);
    const bool none = me == 0u;
    const std::uint64_t mode = c.r[a1].d[0];
    if (none) {
        g.cycles(2);
        c.r[v0].d[0] = me;
        g.cycles(5);
        co_return c.r[v0].d[0];
    }
    c.r[v0].sd[0] = 0x004D0000;
    c.r[a3].sd[0] = 0x004D0000;
    set32(c.r[v0], c.r[v0].w[0] - 20192u);
    c.r[a1].sd[0] = 0x004D0000;
    g.write32(self + 276u, c.r[v0].w[0]);
    c.r[v1].sd[0] = 0x004D0000;
    set32(c.r[a2], g.read32(self + 256u));
    set32(c.r[a3], c.r[a3].w[0] - 19944u);
    set32(c.r[a1], c.r[a1].w[0] - 20120u);
    set32(c.r[v1], c.r[v1].w[0] - 20088u);
    set32(c.r[v0], self + 14976u);
    g.write32(c.r[a2].w[0] + 16u, c.r[a3].w[0]);
    g.write32(self + 432u, c.r[a1].w[0]);
    g.write32(self + 760u, c.r[v1].w[0]);
    set32(c.r[v1], g.read32(self + 256u));
    set32(c.r[v0], c.r[v0].w[0] - c.r[v1].w[0]);
    g.write32(c.r[v1].w[0] + 20u, c.r[v0].w[0]);
    set32(c.r[t9], g.read32(c.r[a0].w[0] + 276u));
    set32(c.r[t9], g.read32(c.r[t9].w[0] + 12u));
    g.cycles(21);
    co_await g.invoke(c.r[t9].w[0], 0x0028AAF0u);
    c.r[a1].sd[0] = 0x00280000;
    set32(c.r[a0], self + 6944u);
    set32(c.r[a1], c.r[a1].w[0] - 21056u);
    set32(c.r[a2], 560u);
    g.cycles(6);
    set32(c.r[a3], 14u);
    co_await g.invoke(0x00102030u, 0x0028AB08u);
    g.cycles(2);
    if (me != 0u) {
        c.r[v0].sd[0] = 0x004C0000;
        c.r[a3].sd[0] = 0x004C0000;
        set32(c.r[v0], c.r[v0].w[0] + 6704u);
        c.r[a1].sd[0] = 0x004C0000;
        g.write32(self + 276u, c.r[v0].w[0]);
        c.r[v1].sd[0] = 0x004C0000;
        set32(c.r[a2], g.read32(self + 256u));
        set32(c.r[a3], c.r[a3].w[0] + 6944u);
        set32(c.r[a1], c.r[a1].w[0] + 6776u);
        set32(c.r[v1], c.r[v1].w[0] + 6808u);
        set32(c.r[v0], self + 6992u);
        g.write32(c.r[a2].w[0] + 16u, c.r[a3].w[0]);
        g.write32(self + 432u, c.r[a1].w[0]);
        g.write32(self + 760u, c.r[v1].w[0]);
        set32(c.r[v1], g.read32(self + 256u));
        set32(c.r[v0], c.r[v0].w[0] - c.r[v1].w[0]);
        g.write32(c.r[v1].w[0] + 20u, c.r[v0].w[0]);
        set32(c.r[t9], g.read32(self + 276u));
        set32(c.r[t9], g.read32(c.r[t9].w[0] + 12u));
        g.cycles(21);
        c.r[a0].d[0] = me;
        co_await g.invoke(c.r[t9].w[0], 0x0028AB64u);
        c.r[a0].d[0] = me;
        g.cycles(3);
        c.r[a1].d[0] = 0u;
        co_await g.invoke(0x001F9090u, 0x0028AB70u);
        g.cycles(2);
    }
    g.cycles(2);
    if (mode == 0u) {
        co_await g.loop(0x0028AB9Cu);
    } else {
        g.cycles(2);
        set32(c.r[a0], self + 14976u);
        co_await g.loop(0x0028AB78u);
        g.cycles(2);
        if (c.r[a0].d[0] != 0u) {
            c.r[v0].sd[0] = 0x004C0000;
            set32(c.r[v0], c.r[v0].w[0] - 26128u);
            g.write32(self + 14992u, c.r[v0].w[0]);
            set32(c.r[t9], g.read32(c.r[a0].w[0] + 16u));
            set32(c.r[t9], g.read32(c.r[t9].w[0] + 12u));
            g.cycles(7);
            co_await g.invoke(c.r[t9].w[0], 0x0028AB9Cu);
        }
    }
    c.r[v0].d[0] = mode << 48;
    c.r[v0].sd[0] >>= 48;
    g.cycles(4);
    if (c.r[v0].sd[0] > 0) {
        g.cycles(2);
        c.r[a0].d[0] = me;
        co_await g.invoke(0x00100400u, 0x0028ABB4u);
    }
    g.cycles(2);
    c.r[v0].d[0] = me;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_00299750: pide por el metodo +128 un objeto con a1=13; si lo da, llama a 001F9F90, a sus metodos +100 y +88, a
// 001AF5B0, y con el numero que devuelve 001AF5B0 arma tres flotantes en la pila que pasa a su metodo +88.
Task func_00299750(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t f1 = c.f[1];
    std::uint32_t f2 = c.f[2];
    std::uint32_t f3 = c.f[3];
    std::uint32_t f4 = c.f[4];
    std::uint32_t f5 = c.f[5];
    std::uint32_t f6 = c.f[6];
    c.r[v0].sd[0] = 0x41000000;
    c.r[a2].d[0] = 0u;
    c.r[t0].d[0] = 0u;
    const std::uint64_t me = c.r[a0].d[0];
    const std::uint64_t arg = c.r[a1].d[0];
    set32(c.r[v1], g.read32(c.r[gp].w[0] - 28968u));
    set32(c.r[a0], g.read32(c.r[v1].w[0] + 1976u));
    g.write32(c.r[sp].w[0] + 92u, c.r[v0].w[0]);
    const std::uint32_t table = g.read32(c.r[a0].w[0] + 56u);
    set32(c.r[a3], g.read32(c.r[v1].w[0] + 120u));
    const std::uint32_t maker = g.read32(table + 128u);
    g.cycles(18);
    set32(c.r[a1], 13u);
    co_await g.invoke(maker, 0x00299798u);
    const std::uint64_t object = c.r[v0].d[0];
    const std::uint32_t obj = static_cast<std::uint32_t>(object);
    g.cycles(3);
    if (object != 0u) {
        set32(c.r[a0], static_cast<std::uint32_t>(me) + 192u);
        c.r[a1].d[0] = object;
        g.cycles(4);
        set32(c.r[a2], 13u);
        co_await g.invoke(0x001F9F90u, 0x002997B4u);
        std::uint32_t method = g.read32(obj + 144u);
        c.r[a1].d[0] = arg;
        method = g.read32(method + 100u);
        g.cycles(5);
        c.r[a0].d[0] = object;
        co_await g.invoke(method, 0x002997C8u);
        method = g.read32(obj + 144u);
        c.r[a0].d[0] = object;
        set32(c.r[a1], 5u);
        method = g.read32(method + 88u);
        g.cycles(6);
        set32(c.r[a2], c.r[sp].w[0] + 92u);
        co_await g.invoke(method, 0x002997E0u);
        g.cycles(2);
        co_await g.invoke(0x001AF5B0u, 0x002997E8u);
        g.cycles(2);
        if (c.r[v0].sd[0] >= 0) {
            c.f[0] = c.r[v0].w[0];
            g.cycles(3);
            f1 = fp::cvt_s_w(c.f[0]);
        } else {
            set32(c.r[v1], c.r[v0].w[0] >> 1);
            c.r[v0].d[0] &= 1u;
            c.r[v1].d[0] |= c.r[v0].d[0];
            c.f[0] = c.r[v1].w[0];
            f1 = fp::cvt_s_w(c.f[0]);
            f1 = fp::ee::add(c.fcr31, f1, f1);
            g.cycles(7);
        }
        c.r[v1].sd[0] = 0x4F800000;
        c.r[v0].sd[0] = 0x3F190000;
        c.f[0] = c.r[v1].w[0];
        c.r[v0].d[0] |= 39322u;
        c.r[a3].sd[0] = 0x3F630000;
        g.write32(c.r[sp].w[0] + 76u, c.r[v0].w[0]);
        f6 = fp::ee::div(c.fcr31, f1, c.f[0]);
        c.r[v1].sd[0] = 0x3F4B0000;
        c.r[a0].d[0] = object;
        set32(c.r[a1], 3u);
        f5 = c.r[v0].w[0];
        f3 = 0u;
        c.r[v0].sd[0] = 0x3ECC0000;
        c.r[t0].d[0] = c.r[v0].d[0] | 52429u;
        f4 = c.r[t0].w[0];
        c.r[v0].sd[0] = 0x3F230000;
        f2 = c.r[a3].w[0];
        c.facc = fp::ee::add(c.fcr31, f3, f4);
        f3 = fp::ee::madd(c.fcr31, c.facc, f5, f6);
        f1 = c.r[v1].w[0];
        c.f[0] = c.r[v0].w[0];
        f2 = fp::ee::mul(c.fcr31, f3, f2);
        f1 = fp::ee::mul(c.fcr31, f3, f1);
        c.f[0] = fp::ee::mul(c.fcr31, f3, c.f[0]);
        g.write32(c.r[sp].w[0] + 64u, f2);
        g.write32(c.r[sp].w[0] + 68u, f1);
        g.write32(c.r[sp].w[0] + 72u, c.f[0]);
        std::uint32_t last = g.read32(obj + 144u);
        last = g.read32(last + 88u);
        g.cycles(32);
        set32(c.r[a2], c.r[sp].w[0] + 64u);
        co_await g.invoke(last, 0x00299898u);
    }
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_002A51D0: salvo que la pelea tenga los golpes anulados, llama a 002A5AF0 y con su flotante al metodo +396 de a0 (y
// de a1 si 002B3C50(5) da no cero), suma los medidores con 002B43A0 y, si 002B3C50(8) da no cero y la vida de a0 es 0 o
// menos, la repone y llama a 00294800.
Task fighter_take_direct_hit_002A51D0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t selfWhole = c.r[a0].d[0];
    const std::uint32_t self = static_cast<std::uint32_t>(selfWhole);
    set32(c.r[v1], g.read32(c.r[gp].w[0] - 28968u));
    c.r[v1].d[0] = g.read8(c.r[v1].w[0] + combate::golpes_anulados);
    g.cycles(12);
    const bool allowed = c.r[v1].d[0] == 0u;
    const std::uint64_t otherWhole = c.r[a1].d[0];
    const std::uint32_t other = static_cast<std::uint32_t>(otherWhole);
    if (!allowed) {
        g.cycles(2);
        g.cycles(7);
        co_return c.r[v0].d[0];
    }
    c.r[a0].d[0] = otherWhole;
    g.cycles(3);
    c.r[a1].d[0] = selfWhole;
    co_await g.invoke(0x002A5AF0u, 0x002A5214u);
    std::uint32_t method = g.read32(self + luchador::tabla_virtual);
    const std::uint32_t amount = c.f[0];
    c.r[a0].d[0] = selfWhole;
    c.r[a1].d[0] = 0u;
    method = g.read32(method + 396u);
    g.cycles(7);
    c.f[12] = amount ^ fp::kSign;
    co_await g.invoke(method, 0x002A5230u);
    c.r[v0].sd[0] = 0x00470000;
    c.r[v1].sd[0] = 0x00470000;
    c.f[0] = g.read32(c.r[v0].w[0] - 1392u);
    set32(c.r[a0], self + luchador::estado);
    const std::uint32_t scale = g.read32(c.r[v1].w[0] - 1392u);
    g.cycles(7);
    c.f[12] = fp::ee::mul(c.fcr31, amount, c.f[0]);
    co_await g.invoke(0x002B43A0u, 0x002A524Cu);
    set32(c.r[a0], self + luchador::estado);
    g.cycles(3);
    set32(c.r[a1], 5u);
    co_await g.invoke(0x002B3C50u, 0x002A5258u);
    g.cycles(2);
    if (c.r[v0].d[0] != 0u) {
        c.r[v0].sd[0] = 0x00470000;
        std::uint32_t reply = g.read32(other + luchador::tabla_virtual);
        const std::uint32_t factor = g.read32(c.r[v0].w[0] - 344u);
        c.r[a0].d[0] = otherWhole;
        c.f[0] = amount ^ fp::kSign;
        set32(c.r[a1], 1u);
        reply = g.read32(reply + 396u);
        g.cycles(9);
        c.f[12] = fp::ee::mul(c.fcr31, c.f[0], factor);
        co_await g.invoke(reply, 0x002A5284u);
        c.f[0] = fp::ee::mul(c.fcr31, amount, scale);
        set32(c.r[a0], other + luchador::estado);
        g.cycles(4);
        c.f[12] = fp::ee::mul(c.fcr31, factor, c.f[0]);
        co_await g.invoke(0x002B43A0u, 0x002A5294u);
    }
    set32(c.r[a0], self + luchador::estado);
    g.cycles(3);
    set32(c.r[a1], 8u);
    co_await g.invoke(0x002B3C50u, 0x002A52A0u);
    g.cycles(2);
    if (c.r[v0].d[0] != 0u) {
        std::uint32_t health = g.read32(self + luchador::estado_vida);
        c.f[0] = 0u;
        fpu_compare(c, fp::key(health) <= fp::key(c.f[0]));
        g.cycles(6);
        const bool alive = !(c.fcr31 & kFpuCondition);
        set32(c.r[v1], 1u);
        if (!alive) {
            c.r[v1].d[0] = 0u;
            g.cycles(1);
        }
        c.r[v1].d[0] &= 255u;
        g.cycles(3);
        if (c.r[v1].d[0] == 0u) {
            set32(c.r[a0], self + luchador::estado);
            g.cycles(3);
            set32(c.r[a1], 8u);
            co_await g.invoke(0x002B3C30u, 0x002A52DCu);
            health = g.read32(self + luchador::estado_vida_max);
            c.r[v0].sd[0] = 0x43480000;
            c.f[0] = c.r[v0].w[0];
            fpu_compare(c, fp::key(health) <= fp::key(c.f[0]));
            g.cycles(7);
            if ((c.fcr31 & kFpuCondition) == 0) {
                health = c.f[0];
                g.cycles(1);
            }
            g.write32(self + luchador::estado_vida, health);
            c.r[a0].d[0] = selfWhole;
            g.cycles(4);
            set32(c.r[a1], 1u);
            co_await g.invoke(0x00294800u, 0x002A530Cu);
            g.cycles(2);
            co_await g.loop(0x002A5200u);
            g.cycles(2);
            g.cycles(7);
            co_return c.r[v0].d[0];
        }
    }
    g.cycles(1);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_0028CF10: recorre 4 bloques de 144 bytes desde a0+6944, pide el metodo +16 del bloque y de bloque+336, busca el
// primer hueco libre del vector de a1 en el rango que sale de esos dos, guarda ahi el bloque, anota el indice en +13038
// y suma 1 a a1+808.
Task func_0028CF10(Guest &g) {
    Cpu &c = *g.c;
    std::uint64_t slot = c.r[s2].d[0];
    const std::uint64_t owner = c.r[a0].d[0];
    const std::uint64_t list = c.r[a1].d[0];
    std::uint64_t count = 0u;
    g.cycles(12);
    bool again = true;
    do {
        const std::uint64_t index = count & 65535u;
        set32(c.r[v1], static_cast<std::uint32_t>(index) + 10u);
        set32(c.r[v0], c.r[v1].w[0] << 3);
        set32(c.r[v1], c.r[v0].w[0] - c.r[v1].w[0]);
        set32(c.r[v0], c.r[v1].w[0] << 2);
        set32(c.r[v0], c.r[v1].w[0] + c.r[v0].w[0]);
        set32(c.r[v0], c.r[v0].w[0] << 4);
        set32(c.r[v0], static_cast<std::uint32_t>(owner) + c.r[v0].w[0]);
        std::uint32_t method = g.read32(c.r[v0].w[0] + 7280u);
        const std::uint64_t block = word(c.r[v0].w[0] + 6944u);
        const std::uint32_t base = static_cast<std::uint32_t>(block);
        method = g.read32(method + 16u);
        g.cycles(13);
        c.r[a0].d[0] = block;
        co_await g.invoke(method, 0x0028CF74u);
        c.r[v1].d[0] = c.r[v0].d[0] & 65535u;
        set32(c.r[v0], 2u);
        g.cycles(4);
        if (c.r[v1].d[0] != c.r[v0].d[0]) {
            g.cycles(2);
            set32(c.r[v0], 10u);
        } else {
            c.r[v0].d[0] = 0u;
            g.cycles(1);
        }
        method = g.read32(base + 336u);
        const std::uint64_t first = c.r[v0].d[0] & 65535u;
        method = g.read32(method + 16u);
        g.cycles(5);
        c.r[a0].d[0] = block;
        co_await g.invoke(method, 0x0028CFA4u);
        c.r[a0].d[0] = c.r[v0].d[0] & 65535u;
        set32(c.r[v1], 2u);
        g.cycles(4);
        if (c.r[a0].d[0] != c.r[v1].d[0]) {
            g.cycles(2);
            set32(c.r[v1], 192u);
        } else {
            set32(c.r[v1], 10u);
            g.cycles(1);
        }
        c.r[a2].d[0] = first & 65535u;
        c.r[v1].d[0] &= 65535u;
        set32(c.r[a1], c.r[a2].w[0] + c.r[v1].w[0]);
        const bool any = c.r[a2].sd[0] < c.r[a1].sd[0];
        g.cycles(6);
        bool found = false;
        if (any) {
            bool more = true;
            do {
                c.r[a0].d[0] = c.r[a2].d[0] & 65535u;
                set32(c.r[v1], c.r[a0].w[0] << 2);
                set32(c.r[a3], static_cast<std::uint32_t>(list) + c.r[v1].w[0]);
                set32(c.r[v1], g.read32(c.r[a3].w[0]));
                g.cycles(6);
                if (c.r[v1].d[0] == 0u) {
                    g.cycles(2);
                    slot = c.r[a0].d[0];
                    found = true;
                    break;
                }
                set32(c.r[v1], c.r[a2].w[0] + 1u);
                c.r[a2].d[0] = c.r[v1].d[0] & 65535u;
                c.r[v1].d[0] = c.r[a2].sd[0] < c.r[a1].sd[0] ? 1u : 0u;
                g.cycles(5);
                more = c.r[v1].d[0] != 0u;
                if (more) {
                    co_await g.loop(0x0028CFD8u);
                }
            } while (more);
            if (!found) {
                g.cycles(1);
            }
        }
        if (!found) {
            c.r[a3].d[0] = 0u;
            g.cycles(1);
        }
        set32(c.r[v1], static_cast<std::uint32_t>(index) << 3);
        g.write32(c.r[a3].w[0], base);
        set32(c.r[a0], c.r[v1].w[0] - static_cast<std::uint32_t>(index));
        set32(c.r[v1], static_cast<std::uint32_t>(count) + 1u);
        count = c.r[v1].d[0] & 65535u;
        set32(c.r[v1], c.r[a0].w[0] << 2);
        set32(c.r[a0], c.r[a0].w[0] + c.r[v1].w[0]);
        set32(c.r[a0], c.r[a0].w[0] << 4);
        c.r[v1].d[0] = static_cast<std::int64_t>(count) < 4ll ? 1u : 0u;
        set32(c.r[a0], static_cast<std::uint32_t>(owner) + c.r[a0].w[0]);
        g.write16(c.r[a0].w[0] + 13038u, static_cast<std::uint16_t>(slot));
        c.r[a0].d[0] = g.read16(static_cast<std::uint32_t>(list) + 808u);
        set32(c.r[a0], c.r[a0].w[0] + 1u);
        g.cycles(15);
        again = c.r[v1].d[0] != 0u;
        g.write16(static_cast<std::uint32_t>(list) + 808u, static_cast<std::uint16_t>(c.r[a0].w[0]));
        if (again) {
            co_await g.loop(0x0028CF40u);
        }
    } while (again);
    g.cycles(10);
    co_return c.r[v0].d[0];
}

}  // namespace

// Lote 24 (2026-12-14, pc1).
namespace {

// FUN_0029B410: devuelve 1 (y llama a 0029B590 con a1, salvo con la accion 273) solo si el tipo sacado de id_personaje
// da 0 (ids 0..28 dan 0, 29..37 dan 1, el resto 2; si no es 0 devuelve 0) y se cumple alguna condicion de accion,
// estado, fase o ventana de guardia.
Task func_0029B410(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t whole = c.r[a0].d[0];
    const std::uint32_t self = c.r[a0].w[0];
    const std::uint64_t mode = c.r[a1].d[0];
    std::uint64_t done = 0, flag = 0;
    c.r[a0].d[0] = g.read16(c.r[a0].w[0] + luchador::id_personaje);
    c.r[v0].d[0] = c.r[a0].sd[0] < 29 ? 1u : 0u;
    g.cycles(12);
    if (c.r[v0].d[0] != 0u) {
        g.cycles(2);
        c.r[v0].d[0] = 0u;
        co_await g.loop(0x0029B458u);
    } else {
        const bool middle = c.r[a0].sd[0] < 38;
        g.cycles(3);
        if (middle) {
            g.cycles(2);
            c.r[v0].d[0] = 1u;
        } else {
            c.r[v0].d[0] = 2u;
            g.cycles(1);
        }
    }
    c.r[v0].d[0] &= 65535u;
    g.cycles(3);
    if (c.r[v0].d[0] != 0u) {
        g.cycles(2);
        c.r[v0].d[0] = done;
        g.cycles(7);
        co_return c.r[v0].d[0];
    }
    c.r[v1].d[0] = g.read16(self + luchador::accion);
    set32(c.r[v0], accion_luchador::guardia_justa);
    g.cycles(4);
    if (c.r[v1].d[0] == c.r[v0].d[0]) {
        done = 1u;
        g.cycles(3);
        c.r[v0].d[0] = done;
        g.cycles(7);
        co_return c.r[v0].d[0];
    }
    c.r[v0].d[0] = c.r[a0].sd[0] < 29 ? 1u : 0u;
    g.cycles(3);
    if (c.r[v0].d[0] != 0u) {
        g.cycles(2);
        c.r[v0].d[0] = 0u;
        co_await g.loop(0x0029B498u);
    } else {
        const bool middle = c.r[a0].sd[0] < 38;
        g.cycles(3);
        if (middle) {
            g.cycles(2);
            c.r[v0].d[0] = 1u;
        } else {
            c.r[v0].d[0] = 2u;
            g.cycles(1);
        }
    }
    c.r[v0].d[0] &= 65535u;
    g.cycles(3);
    if (c.r[v0].d[0] != 0u) {
        c.r[v0].d[0] = flag;
        g.cycles(1);
    } else {
        set32(c.r[a0], self + luchador::estado);
        g.cycles(3);
        set32(c.r[a1], 2u);
        co_await g.invoke(0x002B3C50u, 0x0029B4ECu);
        g.cycles(2);
        if (c.r[v0].d[0] != 0u) {
            g.cycles(2);
            c.r[v0].d[0] = 1u;
            co_await g.loop(0x0029B4A8u);
        } else {
            c.r[v1].d[0] = g.read16(self + luchador::estado_accion);
            c.r[v0].d[0] = g.read16(c.r[gp].w[0] - 30580u);
            g.cycles(4);
            bool check = true;
            if (c.r[v0].d[0] == c.r[v1].d[0]) {
                const std::uint32_t phase = g.read32(self + 16900u);
                c.f[0] = 0u;
                fpu_compare(c, fp::key(phase) <= fp::key(c.f[0]));
                g.cycles(6);
                if ((c.fcr31 & kFpuCondition) != 0) {
                    co_await g.loop(0x0029B504u);
                } else {
                    g.cycles(2);
                    c.r[v0].d[0] = 1u;
                    co_await g.loop(0x0029B4A8u);
                    check = false;
                }
            }
            if (check) {
                set32(c.r[v0], 1u);
                g.cycles(3);
                bool other = c.r[v1].d[0] != c.r[v0].d[0];
                if (other) {
                    g.cycles(2);
                    other = c.r[v1].d[0] != 0u;
                }
                if (other) {
                    g.cycles(2);
                    c.r[v0].d[0] = flag;
                    co_await g.loop(0x0029B4A8u);
                } else {
                    const std::uint32_t window = g.read32(self + luchador::ventana_guardia_justa);
                    c.f[0] = 0u;
                    fpu_compare(c, fp::key(window) <= fp::key(c.f[0]));
                    g.cycles(6);
                    if ((c.fcr31 & kFpuCondition) == 0) {
                        g.cycles(2);
                        flag = 1u;
                    }
                    co_await g.loop(0x0029B4A4u);
                    c.r[v0].d[0] = flag;
                    g.cycles(1);
                }
            }
        }
    }
    g.cycles(2);
    if (c.r[v0].d[0] == 0u) {
        g.cycles(2);
        c.r[v0].d[0] = done;
        g.cycles(7);
        co_return c.r[v0].d[0];
    }
    c.r[a0].d[0] = whole;
    g.cycles(3);
    c.r[a1].d[0] = mode;
    co_await g.invoke(0x0029B590u, 0x0029B4BCu);
    g.cycles(2);
    done = 1u;
    g.cycles(2);
    c.r[v0].d[0] = done;
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_002A9E10: si (*a0, *a1) es igual a (*a2, *a3) devuelve 0 en f0. Si no, arma el vector de diferencia en la pila,
// llama a 00323F00 y 00323DD0, limita el resultado con los floats de gp - 30372 y gp - 30376, le aplica 0011D270 y
// devuelve eso en f0, negado si *a2 < *a0; si 0011CB60 (tras 0011F118) no da 0 devuelve 0.
Task func_002A9E10(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t from_x = c.r[a0].d[0];
    std::uint64_t to_x = 0;
    std::uint32_t result = 0u;
    std::uint32_t x = g.read32(c.r[a0].w[0]);
    c.f[0] = g.read32(c.r[a2].w[0]);
    fpu_compare(c, fp::key(x) == fp::key(c.f[0]));
    g.cycles(13);
    bool same = (c.fcr31 & kFpuCondition) != 0;
    to_x = c.r[a2].d[0];
    if (same) {
        const std::uint32_t y = g.read32(c.r[a1].w[0]);
        c.f[0] = g.read32(c.r[a3].w[0]);
        fpu_compare(c, fp::key(y) == fp::key(c.f[0]));
        g.cycles(5);
        same = (c.fcr31 & kFpuCondition) != 0;
    }
    if (!same) {
        const std::uint32_t frame = c.r[sp].w[0];
        const std::uint32_t to_y = g.read32(c.r[a3].w[0]);
        c.r[v0].sd[0] = static_cast<std::int32_t>(0xBF800000u);
        std::uint32_t dy = g.read32(c.r[a1].w[0]);
        g.write32(frame + 84u, c.r[v0].w[0]);
        x = g.read32(static_cast<std::uint32_t>(to_x));
        c.r[v0].sd[0] = 0x3F800000;
        c.f[0] = g.read32(static_cast<std::uint32_t>(from_x));
        g.write32(frame + 104u, 0u);
        g.write32(frame + 92u, c.r[v0].w[0]);
        set32(c.r[a0], frame + 64u);
        g.write32(frame + 108u, c.r[v0].w[0]);
        g.write32(frame + 76u, c.r[v0].w[0]);
        dy = fp::ee::sub(c.fcr31, to_y, dy);
        g.write32(frame + 64u, 0u);
        g.write32(frame + 68u, 0u);
        g.write32(frame + 72u, 0u);
        g.write32(frame + 80u, 0u);
        c.f[0] = fp::ee::sub(c.fcr31, x, c.f[0]);
        g.write32(frame + 88u, 0u);
        g.write32(frame + 100u, dy);
        g.write32(frame + 96u, c.f[0]);
        ld128((frame + 96u) & ~15u, c.r[v0]);
        g.cycles(24);
        st128((frame + 64u) & ~15u, c.r[v0]);
        co_await g.invoke(0x00323F00u, 0x002A9EC0u);
        c.r[v0].sd[0] = 0x3F800000;
        g.write32(frame + 112u, 0u);
        g.write32(frame + 124u, c.r[v0].w[0]);
        set32(c.r[a0], frame + 112u);
        ld128((frame + 64u) & ~15u, c.r[v0]);
        set32(c.r[a1], frame + 80u);
        g.write32(frame + 116u, 0u);
        g.write32(frame + 120u, 0u);
        g.cycles(10);
        st128((frame + 112u) & ~15u, c.r[v0]);
        co_await g.invoke(0x00323DD0u, 0x002A9EE8u);
        std::uint32_t limit = g.read32(c.r[gp].w[0] - 30372u);
        fpu_compare(c, fp::key(c.f[0]) < fp::key(limit));
        g.cycles(4);
        const bool below = (c.fcr31 & kFpuCondition) != 0;
        std::uint32_t bound = g.read32(c.r[gp].w[0] - 30372u);
        if (below) {
            g.cycles(2);
            c.f[0] = bound;
            co_await g.loop(0x002A9F08u);
        } else {
            limit = g.read32(c.r[gp].w[0] - 30376u);
            fpu_compare(c, fp::key(c.f[0]) <= fp::key(limit));
            g.cycles(4);
            const bool above = (c.fcr31 & kFpuCondition) == 0;
            bound = g.read32(c.r[gp].w[0] - 30376u);
            if (above) {
                g.cycles(2);
                c.f[0] = bound;
                co_await g.loop(0x002A9F08u);
            }
        }
        g.cycles(2);
        c.f[12] = c.f[0];
        co_await g.invoke(0x0011D270u, 0x002A9F10u);
        std::uint32_t angle = c.f[0];
        g.cycles(3);
        c.f[12] = angle;
        co_await g.invoke(0x0011F118u, 0x002A9F1Cu);
        g.cycles(2);
        c.r[a0].d[0] = c.r[v0].d[0];
        co_await g.invoke(0x0011CB60u, 0x002A9F24u);
        g.cycles(2);
        if (c.r[v0].d[0] == 0u) {
            x = g.read32(static_cast<std::uint32_t>(to_x));
            c.f[0] = g.read32(static_cast<std::uint32_t>(from_x));
            fpu_compare(c, fp::key(x) < fp::key(c.f[0]));
            g.cycles(5);
            if ((c.fcr31 & kFpuCondition) != 0) angle ^= fp::kSign;
            result = angle;
            g.cycles(4);
        }
        co_await g.loop(0x002A9E58u);
    }
    g.cycles(2);
    c.f[0] = result;
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_002B30E0: pide un vector a 002AAAE0 (a1 = u16 en a0 + 76); si su segundo float es mayor que 0.1, arma en la pila
// una direccion a partir de la camara del combate, llama dos veces al metodo en +12 de una tabla y a 0029F570.
Task func_002B30E0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t whole = c.r[a0].d[0];
    const std::uint32_t self = c.r[a0].w[0];
    c.r[a1].d[0] = g.read16(self + 76u);
    const std::uint32_t amount = c.f[12];
    g.cycles(9);
    const std::uint32_t frame = c.r[sp].w[0];
    set32(c.r[a0], frame + 192u);
    co_await g.invoke(0x002AAAE0u, 0x002B3104u);
    const std::uint32_t height = g.read32(frame + 196u);
    c.r[v1].d[0] = word(0x3DCCCCCDu);
    c.f[0] = c.r[v1].w[0];
    fpu_compare(c, fp::key(height) <= fp::key(c.f[0]));
    g.cycles(8);
    if ((c.fcr31 & kFpuCondition) == 0) {
        set32(c.r[v0], g.read32(c.r[gp].w[0] - 28968u));
        set32(c.r[a1], g.read32(c.r[v0].w[0] + combate::camara));
        g.cycles(4);
        set32(c.r[a0], frame + 96u);
        co_await g.invoke(0x002A9FD0u, 0x002B313Cu);
        g.cycles(2);
        set32(c.r[a0], frame + 96u);
        co_await g.invoke(0x00145530u, 0x002B3144u);
        g.cycles(2);
        c.r[a0].d[0] = c.r[v0].d[0];
        co_await g.invoke(0x00145500u, 0x002B314Cu);
        c.r[v0].sd[0] = 0x3F800000;
        set32(c.r[a0], frame + 48u);
        c.f[12] = 0u;
        c.f[14] = c.r[v0].w[0];
        c.f[13] = c.f[12];
        g.cycles(7);
        c.f[15] = c.f[14];
        co_await g.invoke(0x0013B800u, 0x002B3168u);
        c.r[a1].d[0] = c.r[v0].d[0];
        set32(c.r[a0], frame + 64u);
        g.cycles(4);
        set32(c.r[a2], frame + 96u);
        co_await g.invoke(0x003239D0u, 0x002B3178u);
        set32(c.r[a0], frame + 80u);
        g.cycles(3);
        set32(c.r[a1], frame + 64u);
        co_await g.invoke(0x001FD0B0u, 0x002B3184u);
        set32(c.r[a0], frame + 80u);
        g.cycles(3);
        set32(c.r[a1], c.r[gp].w[0] - 30280u);
        co_await g.invoke(0x002A9FC0u, 0x002B3190u);
        g.cycles(2);
        set32(c.r[a0], frame + 80u);
        co_await g.invoke(0x002A9F90u, 0x002B3198u);
        g.cycles(2);
        set32(c.r[a0], frame + 80u);
        co_await g.invoke(0x00194870u, 0x002B31A0u);
        g.write32(frame + 200u, c.f[0]);
        g.cycles(3);
        set32(c.r[a0], frame + 80u);
        co_await g.invoke(0x00194890u, 0x002B31ACu);
        g.write32(frame + 204u, c.f[0]);
        set32(c.r[a0], c.r[gp].w[0] - 30284u);
        set32(c.r[a1], c.r[gp].w[0] - 30288u);
        set32(c.r[a2], frame + 204u);
        g.cycles(6);
        set32(c.r[a3], frame + 200u);
        co_await g.invoke(0x002A9E10u, 0x002B31C4u);
        c.r[v0].sd[0] = 0x40490000;
        set32(c.r[a0], frame + 184u);
        c.r[v0].d[0] |= 4059u;
        const std::uint32_t pi = c.r[v0].w[0];
        g.cycles(6);
        c.f[12] = fp::ee::add(c.fcr31, pi, c.f[0]);
        co_await g.invoke(0x002A9DD0u, 0x002B31DCu);
        c.r[v0].sd[0] = 0x004C0000;
        set32(c.r[a0], frame + 176u);
        set32(c.r[v0], c.r[v0].w[0] - 26720u);
        g.write32(frame + 180u, c.r[v0].w[0]);
        std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + 4u) + 12u);
        g.cycles(8);
        c.f[12] = g.read32(frame + 192u);
        co_await g.invoke(method, 0x002B31FCu);
        c.r[v0].sd[0] = 0x004C0000;
        set32(c.r[a0], frame + 168u);
        set32(c.r[v0], c.r[v0].w[0] - 26720u);
        g.write32(frame + 172u, c.r[v0].w[0]);
        const std::uint32_t first = g.read32(frame + 184u);
        method = g.read32(c.r[a0].w[0] + 4u);
        c.f[0] = g.read32(frame + 176u);
        method = g.read32(method + 12u);
        g.cycles(10);
        c.f[12] = fp::ee::add(c.fcr31, first, c.f[0]);
        co_await g.invoke(method, 0x002B3224u);
        g.cycles(2);
        c.r[a0].d[0] = whole;
        co_await g.invoke(0x002B15F0u, 0x002B322Cu);
        c.f[12] = amount;
        c.r[a0].d[0] = c.r[v0].d[0];
        g.cycles(4);
        set32(c.r[a1], frame + 168u);
        co_await g.invoke(0x0029F570u, 0x002B323Cu);
        g.cycles(2);
        co_await g.loop(0x002B3124u);
    }
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_002936B0: parte del float en a0 + 24, lo multiplica por uno de los floats de 0x0046FEB0 / 0x0046FEB8 / 0x0046FEE0
// segun los bits 10, 11 y 15 (002B3C50 sobre a0 + 16224) y desplaza el vector en +48 del objeto de a0 + 80; con los
// floats +17712..+17720 actualiza tambien la velocidad +17716.
Task func_002936B0(Guest &g) {
    Cpu &c = *g.c;
    set32(c.r[a1], 11u);
    const std::uint32_t self = c.r[a0].w[0];
    std::uint32_t scale = g.read32(self + luchador::dt);
    g.cycles(10);
    set32(c.r[a0], self + luchador::estado);
    co_await g.invoke(0x002B3C50u, 0x002936D8u);
    g.cycles(2);
    if (c.r[v0].d[0] == 0u) {
        set32(c.r[a0], self + luchador::estado);
        g.cycles(3);
        set32(c.r[a1], 10u);
        co_await g.invoke(0x002B3C50u, 0x002937F8u);
        g.cycles(2);
        if (c.r[v0].d[0] != 0u) {
            c.r[v0].sd[0] = 0x00470000;
            c.f[0] = g.read32(c.r[v0].w[0] - 336u);
            g.cycles(4);
            scale = fp::ee::mul(c.fcr31, scale, c.f[0]);
        }
        co_await g.loop(0x002936ECu);
    } else {
        c.r[v0].sd[0] = 0x00470000;
        c.f[0] = g.read32(c.r[v0].w[0] - 328u);
        scale = fp::ee::mul(c.fcr31, scale, c.f[0]);
        g.cycles(3);
    }
    set32(c.r[a0], self + luchador::estado);
    g.cycles(3);
    set32(c.r[a1], 15u);
    co_await g.invoke(0x002B3C50u, 0x002936F8u);
    g.cycles(2);
    if (c.r[v0].d[0] != 0u) {
        c.r[v0].sd[0] = 0x00470000;
        c.f[0] = g.read32(c.r[v0].w[0] - 288u);
        scale = fp::ee::mul(c.fcr31, scale, c.f[0]);
        g.cycles(3);
    }
    set32(c.r[a1], g.read32(self + luchador::puntero_nodo));
    const std::uint32_t frame = c.r[sp].w[0];
    set32(c.r[a0], frame + 64u);
    g.cycles(4);
    const std::uint32_t position = c.r[a1].w[0] + 48u;
    co_await g.invoke(0x00137CA0u, 0x0029371Cu);
    g.cycles(2);
    set32(c.r[a0], frame + 64u);
    co_await g.invoke(0x00145530u, 0x00293724u);
    g.cycles(2);
    c.r[a0].d[0] = c.r[v0].d[0];
    co_await g.invoke(0x00145500u, 0x0029372Cu);
    set32(c.r[a0], frame + 176u);
    g.cycles(3);
    set32(c.r[a1], frame + 64u);
    co_await g.invoke(0x00137CA0u, 0x00293738u);
    c.f[0] = g.read32(self + 17712u);
    c.r[v0].sd[0] = 0x3F800000;
    set32(c.r[a0], frame + 144u);
    set32(c.r[a1], frame + 128u);
    set32(c.r[a2], frame + 176u);
    c.f[0] = fp::ee::mul(c.fcr31, scale, c.f[0]);
    g.write32(frame + 140u, c.r[v0].w[0]);
    g.write32(frame + 128u, 0u);
    g.write32(frame + 132u, 0u);
    g.cycles(11);
    g.write32(frame + 136u, c.f[0]);
    co_await g.invoke(0x003239D0u, 0x00293764u);
    c.r[v1].sd[0] = 0x3F800000;
    g.write32(frame + 160u, 0u);
    g.write32(frame + 172u, c.r[v1].w[0]);
    const std::uint32_t x = g.read32(position);
    c.r[v1].sd[0] = 0x3F000000;
    g.write32(frame + 164u, 0u);
    c.f[0] = c.r[v1].w[0];
    g.write32(frame + 168u, 0u);
    ld128((frame + 144u) & ~15u, c.r[v1]);
    const std::uint32_t half = fp::ee::mul(c.fcr31, c.f[0], scale);
    st128((frame + 160u) & ~15u, c.r[v1]);
    std::uint32_t dx = g.read32(frame + 160u);
    std::uint32_t dy = g.read32(frame + 164u);
    c.f[0] = g.read32(frame + 168u);
    dx = fp::ee::add(c.fcr31, x, dx);
    g.write32(position, dx);
    dy = fp::ee::add(c.fcr31, g.read32(position + 4u), dy);
    g.write32(position + 4u, dy);
    c.f[0] = fp::ee::add(c.fcr31, g.read32(position + 8u), c.f[0]);
    g.write32(position + 8u, c.f[0]);
    c.f[0] = g.read32(position + 4u);
    std::uint32_t speed = g.read32(self + 17716u);
    c.facc = fp::ee::add(c.fcr31, 0u, c.f[0]);
    c.f[0] = fp::ee::madd(c.fcr31, c.facc, scale, speed);
    g.write32(position + 4u, c.f[0]);
    c.f[0] = g.read32(self + 17716u);
    speed = g.read32(self + 17720u);
    c.facc = fp::ee::add(c.fcr31, 0u, c.f[0]);
    c.f[0] = fp::ee::madd(c.fcr31, c.facc, half, speed);
    g.cycles(34);
    g.write32(self + 17716u, c.f[0]);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_00296FE0: sube tiempo_invulnerable a 10 si es menor, limpia +17748..+17757 y el pedido, llama a 0029DFB0 y, segun
// lo que devuelve, +16960 y el suelo, a 0029DE50, 0029B740 y 0029BA40; al final pone a 1 +17216/17217/17296/17297.
Task fighter_update_get_up_00296FE0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t whole = c.r[a0].d[0];
    c.r[v0].sd[0] = 0x41200000;
    c.f[0] = c.r[v0].w[0];
    const std::uint32_t left = g.read32(c.r[a0].w[0] + luchador::tiempo_invulnerable);
    fpu_compare(c, fp::key(left) < fp::key(c.f[0]));
    g.cycles(9);
    const bool raise = (c.fcr31 & kFpuCondition) != 0;
    const std::uint32_t self = c.r[a0].w[0];
    if (raise) {
        g.cycles(2);
        g.write32(self + luchador::tiempo_invulnerable, c.f[0]);
        co_await g.loop(0x00297004u);
    }
    c.r[v0].sd[0] = 0x00470000;
    g.write32(self + 17748u, 0u);
    c.r[v0].d[0] = g.read16(c.r[v0].w[0] - 1928u);
    g.write32(self + 17752u, 0u);
    g.write8(self + 17756u, 0u);
    g.write8(self + 17757u, 0u);
    g.cycles(8);
    g.write16(self + luchador::bba_pedido, 0u);
    c.f[0] = c.r[v0].w[0];
    g.cycles(3);
    c.f[13] = fp::cvt_s_w(c.f[0]);
    c.r[v0].sd[0] = 0x00470000;
    c.f[12] = g.read32(c.r[v0].w[0] + 192u);
    g.cycles(4);
    c.r[a0].d[0] = whole;
    co_await g.invoke(0x0029DFB0u, 0x0029705Cu);
    g.cycles(2);
    bool read_ground = true;
    if (c.r[v0].d[0] != 0u) {
        c.r[v0].d[0] = g.read8(self + 16960u);
        g.cycles(3);
        if (c.r[v0].d[0] == 0u) {
            c.r[v0].sd[0] = 0x40800000;
            c.r[a0].d[0] = whole;
            c.f[12] = c.r[v0].w[0];
            g.cycles(5);
            c.r[a1].d[0] = 0u;
            co_await g.invoke(0x0029DE50u, 0x00297084u);
            c.r[v1].sd[0] = 0x00470000;
            const std::uint32_t minimum = g.read32(c.r[v1].w[0] + 96u);
            c.f[0] = 0u;
            fpu_compare(c, fp::key(c.f[0]) == fp::key(minimum));
            g.cycles(7);
            if ((c.fcr31 & kFpuCondition) != 0) {
                g.write32(self + luchador::tiempo_invulnerable, c.f[0]);
                g.cycles(1);
            } else {
                c.f[0] = g.read32(self + luchador::tiempo_invulnerable);
                fpu_compare(c, fp::key(c.f[0]) < fp::key(minimum));
                g.cycles(4);
                if ((c.fcr31 & kFpuCondition) != 0) {
                    g.cycles(2);
                    g.write32(self + luchador::tiempo_invulnerable, minimum);
                }
            }
        } else {
            c.r[a0].d[0] = whole;
            c.r[a1].d[0] = 0u;
            g.cycles(4);
            set32(c.r[a2], 1u);
            co_await g.invoke(0x0029B740u, 0x002970C8u);
            g.cycles(2);
            c.r[v1].d[0] = g.read8(self + luchador::toca_suelo);
            read_ground = false;
        }
    }
    if (read_ground) {
        c.r[v1].d[0] = g.read8(self + luchador::toca_suelo);
        g.cycles(1);
    }
    g.cycles(2);
    if (c.r[v1].d[0] != 0u) {
        g.cycles(2);
        c.r[v1].d[0] = 1u;
        co_await g.loop(0x00297104u);
    } else {
        c.r[v1].d[0] = g.read8(self + 17218u);
        g.cycles(3);
        bool both = c.r[v1].d[0] != 0u;
        if (both) {
            c.r[v1].d[0] = g.read8(self + 17298u);
            g.cycles(3);
            both = c.r[v1].d[0] != 0u;
        }
        if (both) {
            c.r[v1].d[0] = 1u;
            g.cycles(1);
        } else {
            g.cycles(2);
            c.r[v1].d[0] = 0u;
            co_await g.loop(0x00297104u);
        }
    }
    c.r[v1].d[0] &= 255u;
    g.cycles(3);
    if (c.r[v1].d[0] == 0u) {
        g.cycles(2);
        c.r[a0].d[0] = whole;
        co_await g.invoke(0x0029BA40u, 0x00297140u);
        g.cycles(2);
        set32(c.r[v1], 1u);
        co_await g.loop(0x00297114u);
    } else {
        set32(c.r[v1], 1u);
        g.cycles(1);
    }
    g.write8(self + 17216u, c.r[v1].w[0]);
    g.write8(self + 17296u, c.r[v1].w[0]);
    g.write8(self + 17217u, c.r[v1].w[0]);
    g.cycles(5);
    g.write8(self + 17297u, c.r[v1].w[0]);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_002B2250: devuelve un byte: 1 si +67 es 0 y el float que devuelve 002A9B10 no es 0, o lo que devuelve 002B2AB0
// con a1 = 1. Si queda en 0, segun la accion, +66 y 002ABF40, llama a 0029B740 o a 0029DE50 (y si llama a alguna de las
// dos devuelve 1).
Task func_002B2250(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t whole = c.r[a0].d[0];
    std::uint64_t found = 0;
    c.r[v0].d[0] = g.read8(c.r[a0].w[0] + 67u);
    g.cycles(8);
    const bool search = c.r[v0].d[0] == 0u;
    const std::uint32_t self = c.r[a0].w[0];
    if (search) {
        g.cycles(2);
        c.r[a0].d[0] = g.read16(self + 76u);
        co_await g.invoke(0x002A9B10u, 0x002B229Cu);
        fpu_compare(c, fp::key(0u) == fp::key(c.f[0]));
        g.cycles(5);
        if ((c.fcr31 & kFpuCondition) == 0) {
            g.cycles(2);
            c.r[a0].d[0] = whole;
            co_await g.invoke(0x002B15F0u, 0x002B22C0u);
            g.cycles(2);
            c.r[a0].d[0] = c.r[v0].d[0];
            co_await g.invoke(0x00295120u, 0x002B22C8u);
            g.cycles(2);
            found = 1u;
            co_await g.loop(0x002B22B0u);
        }
        g.cycles(2);
        c.r[v0].d[0] = found & 255u;
        co_await g.loop(0x002B2274u);
    } else {
        c.r[v0].d[0] = 0u;
        g.cycles(1);
    }
    found = c.r[v0].d[0] & 255u;
    g.cycles(3);
    if (found == 0u) {
        c.r[a0].d[0] = whole;
        g.cycles(3);
        set32(c.r[a1], 1u);
        co_await g.invoke(0x002B2AB0u, 0x002B22DCu);
        g.cycles(2);
        found = c.r[v0].d[0] & 255u;
        co_await g.loop(0x002B2280u);
    }
    c.r[v0].d[0] = found & 255u;
    g.cycles(3);
    if (c.r[v0].d[0] == 0u) {
        g.cycles(2);
        c.r[a0].d[0] = whole;
        co_await g.invoke(0x002B15F0u, 0x002B22ECu);
        c.r[v1].d[0] = g.read16(c.r[v0].w[0] + 16818u);
        set32(c.r[v0], 273u);
        g.cycles(4);
        if (c.r[v1].d[0] == c.r[v0].d[0]) {
            co_await g.loop(0x002B228Cu);
        } else {
            c.r[v0].d[0] = g.read8(self + 66u);
            g.cycles(3);
            if (c.r[v0].d[0] == 0u) {
                c.r[a0].d[0] = g.read16(self + 76u);
                g.cycles(3);
                found = 0u;
                co_await g.invoke(0x002ABF40u, 0x002B2320u);
                g.cycles(2);
                if (c.r[v0].d[0] != 0u) {
                    g.cycles(2);
                    c.r[a0].d[0] = whole;
                    co_await g.invoke(0x002B15F0u, 0x002B2330u);
                    c.r[a0].d[0] = g.read16(self + 76u);
                    g.cycles(3);
                    const std::uint64_t target = c.r[v0].d[0];
                    co_await g.invoke(0x002AC1C0u, 0x002B233Cu);
                    c.r[a0].d[0] = target;
                    c.r[a1].d[0] = c.r[v0].d[0];
                    g.cycles(4);
                    set32(c.r[a2], 1u);
                    co_await g.invoke(0x0029B740u, 0x002B234Cu);
                    g.cycles(2);
                    found = 1u;
                } else {
                    g.cycles(2);
                    c.r[a0].d[0] = whole;
                    co_await g.invoke(0x002B15F0u, 0x002B235Cu);
                    c.r[v0].d[0] = g.read16(c.r[v0].w[0] + 16818u);
                    c.r[v1].d[0] = g.read16(c.r[gp].w[0] - 30292u);
                    g.cycles(4);
                    if (c.r[v1].d[0] != c.r[v0].d[0]) {
                        g.cycles(2);
                        c.r[a0].d[0] = whole;
                        co_await g.invoke(0x002B15F0u, 0x002B2374u);
                        const std::uint32_t value = g.read32(c.r[v0].w[0] + 16868u);
                        c.r[v0].sd[0] = 0x00470000;
                        c.f[0] = g.read32(c.r[v0].w[0] + 128u);
                        fpu_compare(c, fp::key(value) < fp::key(c.f[0]));
                        g.cycles(6);
                        if ((c.fcr31 & kFpuCondition) == 0) {
                            g.cycles(2);
                            c.r[a0].d[0] = whole;
                            co_await g.invoke(0x002B15F0u, 0x002B2394u);
                            c.r[a0].d[0] = c.r[v0].d[0];
                            c.r[v0].sd[0] = 0x40800000;
                            c.f[12] = c.r[v0].w[0];
                            g.cycles(5);
                            c.r[a1].d[0] = 0u;
                            co_await g.invoke(0x0029DE50u, 0x002B23A8u);
                            found = 1u;
                            g.cycles(1);
                        }
                    }
                }
                g.cycles(2);
                c.r[v0].d[0] = found & 255u;
                co_await g.loop(0x002B230Cu);
            } else {
                c.r[v0].d[0] = 0u;
                g.cycles(1);
            }
            g.cycles(2);
            found = c.r[v0].d[0] & 255u;
            co_await g.loop(0x002B228Cu);
        }
    }
    g.cycles(2);
    c.r[v0].d[0] = found;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_002B43A0: suma f12 (si es positivo, por lo que devuelve 002B3750) al cosmo, o a 200 si el medidor no queda por
// debajo del float de 0x004700D8, lo limita a 0..200, y recalcula nivel_cosmo con los u16 de 0x004700C8 (4 si el
// medidor llega).
Task fighter_update_cosmo_002B43A0(Guest &g) {
    Cpu &c = *g.c;
    c.f[0] = 0u;
    const std::uint32_t amount = c.f[12];
    fpu_compare(c, fp::key(amount) <= fp::key(c.f[0]));
    g.cycles(9);
    const bool negative = (c.fcr31 & kFpuCondition) != 0;
    const std::uint32_t self = c.r[a0].w[0];
    if (!negative) {
        g.cycles(2);
        c.r[a0].d[0] = g.read16(self + estado_luchador::nivel_medidor);
        co_await g.invoke(0x002B3750u, 0x002B43CCu);
        g.cycles(2);
        c.f[12] = fp::ee::mul(c.fcr31, amount, c.f[0]);
    } else {
        c.r[v1].sd[0] = 0x3F800000;
        c.f[0] = c.r[v1].w[0];
        c.f[12] = fp::ee::mul(c.fcr31, amount, c.f[0]);
        g.cycles(3);
    }
    c.r[v1].sd[0] = 0x00470000;
    c.r[a0].sd[0] = 0x00470000;
    c.f[0] = g.read32(c.r[v1].w[0] + 216u);
    const std::uint32_t meter = g.read32(self + estado_luchador::medidor);
    std::uint32_t base = g.read32(self + estado_luchador::cosmo);
    fpu_compare(c, fp::key(meter) < fp::key(c.f[0]));
    g.cycles(8);
    const bool low = (c.fcr31 & kFpuCondition) != 0;
    const std::uint32_t full = g.read32(c.r[a0].w[0] + 216u);
    if (!low) {
        c.r[v1].sd[0] = 0x43480000;
        base = c.r[v1].w[0];
        g.cycles(2);
    }
    std::uint32_t cosmo = fp::ee::add(c.fcr31, c.f[12], base);
    c.f[0] = 0u;
    fpu_compare(c, fp::key(cosmo) < fp::key(c.f[0]));
    g.cycles(6);
    if ((c.fcr31 & kFpuCondition) != 0) {
        cosmo = c.f[0];
        g.cycles(1);
    }
    c.r[v1].sd[0] = 0x43480000;
    c.f[0] = c.r[v1].w[0];
    fpu_compare(c, fp::key(cosmo) <= fp::key(c.f[0]));
    g.cycles(6);
    if ((c.fcr31 & kFpuCondition) == 0) {
        cosmo = c.f[0];
        g.cycles(1);
    }
    g.write32(self + estado_luchador::cosmo, cosmo);
    c.f[0] = g.read32(self + estado_luchador::medidor);
    fpu_compare(c, fp::key(c.f[0]) < fp::key(full));
    g.cycles(5);
    if ((c.fcr31 & kFpuCondition) == 0) {
        set32(c.r[v1], 4u);
        g.cycles(3);
        g.write16(self + estado_luchador::nivel_cosmo, c.r[v1].w[0]);
        co_await g.loop(0x002B44D0u);
    } else {
        c.r[a1].sd[0] = 0x00470000;
        g.write16(self + estado_luchador::nivel_cosmo, 0u);
        c.r[a2].d[0] = 0u;
        set32(c.r[a1], c.r[a1].w[0] + 200u);
        g.cycles(4);
        for (;;) {
            c.r[v1].d[0] = c.r[a2].d[0] & 65535u;
            set32(c.r[v1], c.r[v1].w[0] << 1);
            set32(c.r[v1], c.r[a1].w[0] + c.r[v1].w[0]);
            c.r[v1].d[0] = g.read16(c.r[v1].w[0]);
            g.cycles(9);
            const std::uint32_t step = fp::cvt_s_w(c.r[v1].w[0]);
            c.f[0] = g.read32(self + estado_luchador::cosmo);
            fpu_compare(c, fp::key(c.f[0]) < fp::key(step));
            g.cycles(4);
            if ((c.fcr31 & kFpuCondition) != 0) break;
            c.r[a0].d[0] = g.read16(self + estado_luchador::nivel_cosmo);
            set32(c.r[v1], c.r[a2].w[0] + 1u);
            c.r[a2].d[0] = c.r[v1].d[0] & 65535u;
            c.r[v1].d[0] = c.r[a2].sd[0] < 5 ? 1u : 0u;
            set32(c.r[a0], c.r[a0].w[0] + 1u);
            g.cycles(7);
            const bool more = c.r[v1].d[0] != 0u;
            g.write16(self + estado_luchador::nivel_cosmo, c.r[a0].w[0]);
            if (!more) break;
            co_await g.loop(0x002B4464u);
        }
    }
    c.f[0] = 0u;
    fpu_compare(c, fp::key(c.f[12]) <= fp::key(c.f[0]));
    g.cycles(5);
    if ((c.fcr31 & kFpuCondition) == 0) {
        g.cycles(2);
        set32(c.r[a0], self + 308u);
        co_await g.invoke(0x003B5090u, 0x002B4500u);
        g.cycles(2);
        co_await g.loop(0x002B44E4u);
    }
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_0029A970: si estado_accion no es 4, 5 ni 6 suelta el objeto de +16904/+16908 (001F9EA0). Si es 4, 5 o 6, y +16342
// no es 0, cambia ese objeto por el de +16342/+16344 (001F9F20 o 001F9EE0), llama a la funcion en +92 de la tabla
// virtual y, si devuelve 0, lo vuelve a soltar; en ambos casos llama a 002B3D30 sobre el estado.
Task func_0029A970(Guest &g) {
    Cpu &c = *g.c;
    set32(c.r[v1], 6u);
    const std::uint64_t me = c.r[a0].d[0];
    const std::uint32_t self = static_cast<std::uint32_t>(me);
    c.r[a0].d[0] = g.read16(c.r[a0].w[0] + luchador::estado_accion);
    g.cycles(8);
    bool match = c.r[a0].d[0] == c.r[v1].d[0];
    c.r[a1].d[0] = 0u;
    for (std::uint32_t id = 5u; !match && id >= 4u; --id) {
        set32(c.r[v1], id);
        g.cycles(3);
        match = c.r[a0].d[0] == c.r[v1].d[0];
    }
    if (match) {
        c.r[a1].d[0] = 1u;
        c.r[v1].d[0] = c.r[a1].d[0] & 255u;
        g.cycles(2);
    } else {
        g.cycles(2);
        c.r[v1].d[0] = c.r[a1].d[0] & 255u;
    }
    g.cycles(2);
    if (c.r[v1].d[0] == 0u) {
        c.r[a2].d[0] = g.read16(self + 16904u);
        g.cycles(3);
        if (c.r[a2].d[0] == 0u) {
            g.cycles(4);
            co_return c.r[v0].d[0];
        }
        set32(c.r[v1], g.read32(self + 16908u));
        g.cycles(3);
        if (c.r[v1].d[0] == 0u) {
            g.cycles(4);
            co_return c.r[v0].d[0];
        }
        set32(c.r[a0], c.r[v1].w[0] + 192u);
        g.cycles(3);
        c.r[a1].d[0] = me;
        co_await g.invoke(0x001F9EA0u, 0x0029A9E4u);
        g.write16(self + 16904u, 0u);
        g.cycles(3);
        g.write32(self + 16908u, 0u);
        g.cycles(2);
    } else {
        c.r[v0].d[0] = g.read16(self + 16342u);
        g.cycles(3);
        if (c.r[v0].d[0] != 0u) {
            c.r[a2].d[0] = g.read16(self + 16904u);
            g.cycles(3);
            if (c.r[a2].d[0] != 0u) {
                set32(c.r[v0], g.read32(self + 16908u));
                g.cycles(3);
                if (c.r[v0].d[0] != 0u) {
                    set32(c.r[a0], c.r[v0].w[0] + 192u);
                    g.cycles(3);
                    c.r[a1].d[0] = me;
                    co_await g.invoke(0x001F9EA0u, 0x0029AA20u);
                    g.write16(self + 16904u, 0u);
                    g.write32(self + 16908u, 0u);
                    g.cycles(2);
                }
            }
            set32(c.r[v1], g.read32(self + 16344u));
            g.cycles(3);
            if (c.r[v1].d[0] != 0u) {
                c.r[v0].d[0] = g.read16(self + 16342u);
                c.r[a1].d[0] = me;
                g.write16(self + 16904u, c.r[v0].w[0]);
                g.write32(self + 16908u, c.r[v1].w[0]);
                set32(c.r[v0], g.read32(self + 16908u));
                c.r[a2].d[0] = g.read16(self + 16904u);
                g.cycles(8);
                set32(c.r[a0], c.r[v0].w[0] + 192u);
                co_await g.invoke(0x001F9F20u, 0x0029AA54u);
            }
            g.cycles(2);
            set32(c.r[a0], self + luchador::estado);
            co_await g.invoke(0x002B3D30u, 0x0029AA5Cu);
            g.cycles(2);
            c.r[a2].d[0] = g.read16(self + 16904u);
        } else {
            c.r[a2].d[0] = g.read16(self + 16904u);
            g.cycles(1);
        }
        g.cycles(2);
        if (c.r[a2].d[0] == 0u) {
            co_await g.loop(0x0029AA7Cu);
        } else {
            g.cycles(2);
            set32(c.r[v0], g.read32(self + 16908u));
            co_await g.loop(0x0029AA68u);
            g.cycles(2);
            if (c.r[v0].d[0] != 0u) {
                set32(c.r[a0], c.r[v0].w[0] + 192u);
                g.cycles(3);
                c.r[a1].d[0] = me;
                co_await g.invoke(0x001F9EE0u, 0x0029AA7Cu);
            }
        }
        std::uint32_t method = g.read32(self + luchador::tabla_virtual);
        method = g.read32(method + 92u);
        g.cycles(4);
        c.r[a0].d[0] = me;
        co_await g.invoke(method, 0x0029AA8Cu);
        c.r[v1].d[0] = c.r[v0].d[0] & 255u;
        g.cycles(3);
        if (c.r[v1].d[0] != 0u) {
            g.cycles(4);
            co_return c.r[v0].d[0];
        }
        c.r[a2].d[0] = g.read16(self + 16904u);
        g.cycles(3);
        if (c.r[a2].d[0] != 0u) {
            set32(c.r[v0], g.read32(self + 16908u));
            g.cycles(3);
            if (c.r[v0].d[0] != 0u) {
                set32(c.r[a0], c.r[v0].w[0] + 192u);
                g.cycles(3);
                c.r[a1].d[0] = me;
                co_await g.invoke(0x001F9EA0u, 0x0029AABCu);
                g.write16(self + 16904u, 0u);
                g.write32(self + 16908u, 0u);
                g.cycles(2);
            }
        }
        g.cycles(2);
        set32(c.r[a0], self + luchador::estado);
        co_await g.invoke(0x002B3D30u, 0x0029AACCu);
        g.cycles(2);
    }
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_002A5AF0: devuelve en f0 un producto: f12 x float +16492 de a0 x float +16496 de a1 x los factores de 002B3730 y
// 002B3710 (nivel_cosmo de cada uno), el de 0x0046FAC0 si +17638 de a1 no es 0, una reduccion por golpes_seguidos de a1
// con piso, una interpolacion segun 002B4740 y, para algunos id_personaje de a0, el de 0x0046FAC8.
Task fighter_compute_damage_002A5AF0(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t own = g.read32(c.r[a0].w[0] + 16492u);
    c.f[0] = g.read32(c.r[a1].w[0] + 16496u);
    const std::uint32_t self = c.r[a0].w[0];
    const std::uint32_t other = c.r[a1].w[0];
    std::uint32_t total = c.f[12];
    own = fp::ee::mul(c.fcr31, total, own);
    c.r[a0].d[0] = g.read16(c.r[a0].w[0] + luchador::estado_nivel_cosmo);
    g.cycles(15);
    total = fp::ee::mul(c.fcr31, own, c.f[0]);
    co_await g.invoke(0x002B3730u, 0x002A5B2Cu);
    c.r[a0].d[0] = g.read16(other + luchador::estado_nivel_cosmo);
    g.cycles(3);
    total = fp::ee::mul(c.fcr31, total, c.f[0]);
    co_await g.invoke(0x002B3710u, 0x002A5B38u);
    c.r[v0].d[0] = g.read8(other + 17638u);
    g.cycles(3);
    const bool reduce = c.r[v0].d[0] != 0u;
    total = fp::ee::mul(c.fcr31, total, c.f[0]);
    if (reduce) {
        c.r[v0].sd[0] = 0x00470000;
        c.f[0] = g.read32(c.r[v0].w[0] - 1344u);
        total = fp::ee::mul(c.fcr31, total, c.f[0]);
        g.cycles(3);
    }
    c.r[v0].d[0] = g.read16(other + luchador::golpes_seguidos);
    g.cycles(3);
    if (c.r[v0].sd[0] > 0) {
        set32(c.r[v1], c.r[v0].w[0] - 1u);
        c.r[a1].d[0] = 0u;
        c.r[v0].sd[0] = 0x00470000;
        c.r[a0].d[0] = c.r[v1].d[0] & 65535u;
        c.f[0] = g.read32(c.r[v0].w[0] - 1312u);
        const bool steps = 0 < c.r[a0].sd[0];
        g.cycles(8);
        const std::uint32_t floor = fp::ee::mul(c.fcr31, total, c.f[0]);
        if (steps) {
            c.r[v0].sd[0] = 0x00470000;
            set32(c.r[v1], 1u);
            c.f[0] = g.read32(c.r[v0].w[0] - 1320u);
            g.cycles(3);
            for (;;) {
                total = fp::ee::mul(c.fcr31, total, c.f[0]);
                fpu_compare(c, fp::key(total) < fp::key(floor));
                g.cycles(4);
                const bool under = (c.fcr31 & kFpuCondition) != 0;
                c.r[v0].d[0] = c.r[v1].d[0];
                if (!under) {
                    c.r[v0].d[0] = 0u;
                    g.cycles(1);
                }
                c.r[v0].d[0] = c.r[v0].d[0] ^ 1u;
                g.cycles(3);
                if (c.r[v0].d[0] == 0u) {
                    g.cycles(2);
                    total = floor;
                } else {
                    set32(c.r[v0], c.r[a1].w[0] + 1u);
                    c.r[a1].d[0] = c.r[v0].d[0] & 65535u;
                    c.r[v0].d[0] = c.r[a1].sd[0] < c.r[a0].sd[0] ? 1u : 0u;
                    g.cycles(5);
                    if (c.r[v0].d[0] != 0u) {
                        co_await g.loop(0x002A5B88u);
                        continue;
                    }
                    g.cycles(1);
                }
                break;
            }
        }
    }
    c.r[v0].sd[0] = 0x00470000;
    const std::uint32_t base = g.read32(c.r[v0].w[0] - 1296u);
    g.cycles(4);
    set32(c.r[a0], other + luchador::estado);
    co_await g.invoke(0x002B4740u, 0x002A5BD8u);
    c.r[v0].sd[0] = 0x3F800000;
    c.r[a0].d[0] = g.read16(self + luchador::id_personaje);
    std::uint32_t span = c.r[v0].w[0];
    const std::uint32_t zero = 0u;
    span = fp::ee::sub(c.fcr31, span, base);
    c.r[v0].d[0] = c.r[a0].sd[0] < 29 ? 1u : 0u;
    c.facc = fp::ee::add(c.fcr31, zero, base);
    c.f[0] = fp::ee::madd(c.fcr31, c.facc, span, c.f[0]);
    g.cycles(10);
    const bool first = c.r[v0].d[0] != 0u;
    total = fp::ee::mul(c.fcr31, total, c.f[0]);
    if (first) {
        g.cycles(2);
        c.r[v0].d[0] = 0u;
        co_await g.loop(0x002A5C18u);
    } else {
        const bool middle = c.r[a0].sd[0] < 38;
        g.cycles(3);
        if (middle) {
            g.cycles(2);
            c.r[v0].d[0] = 1u;
        } else {
            c.r[v0].d[0] = 2u;
            g.cycles(1);
        }
    }
    c.r[v0].d[0] &= 65535u;
    g.cycles(3);
    if (c.r[v0].d[0] == 0u) {
        g.cycles(2);
        co_await g.invoke(0x001D8690u, 0x002A5C3Cu);
        c.r[v0].d[0] &= 255u;
        g.cycles(3);
        if (c.r[v0].d[0] == 0u) {
            c.r[v0].sd[0] = 0x00470000;
            c.f[0] = g.read32(c.r[v0].w[0] - 1336u);
            g.cycles(4);
            total = fp::ee::mul(c.fcr31, total, c.f[0]);
        }
        co_await g.loop(0x002A5C24u);
    }
    g.cycles(2);
    c.f[0] = total;
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_002B3F20: fija medidor con el float de 002B37B0(a1), limitado entre 0 y el float de 0x004700D8, recalcula
// nivel_medidor con los u16 de 0x004700E0 y nivel_cosmo con los de 0x004700C8 (4 si el medidor llega al limite).
Task fighter_status_set_gauge_level_002B3F20(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = c.r[a0].w[0];
    g.cycles(6);
    c.r[a0].d[0] = c.r[a1].d[0];
    co_await g.invoke(0x002B37B0u, 0x002B3F38u);
    std::uint32_t value = 0u;
    fpu_compare(c, fp::key(c.f[0]) < fp::key(value));
    g.cycles(5);
    const bool negative = (c.fcr31 & kFpuCondition) != 0;
    g.write32(self + estado_luchador::medidor, c.f[0]);
    if (negative) {
        g.cycles(2);
        g.write32(self + estado_luchador::medidor, value);
        co_await g.loop(0x002B3F4Cu);
    }
    c.r[v1].sd[0] = 0x00470000;
    c.r[a0].sd[0] = 0x00470000;
    c.f[0] = g.read32(c.r[v1].w[0] + 216u);
    value = g.read32(self + estado_luchador::medidor);
    fpu_compare(c, fp::key(value) <= fp::key(c.f[0]));
    g.cycles(7);
    const bool above = (c.fcr31 & kFpuCondition) == 0;
    const std::uint32_t full = g.read32(c.r[a0].w[0] + 216u);
    if (above) {
        g.cycles(2);
        g.write32(self + estado_luchador::medidor, full);
        co_await g.loop(0x002B3F68u);
    }
    c.r[a1].sd[0] = 0x00470000;
    g.write16(self + estado_luchador::nivel_medidor, 0u);
    c.r[a2].d[0] = 0u;
    set32(c.r[a1], c.r[a1].w[0] + 224u);
    g.cycles(4);
    bool again = false;
    do {
        c.r[v1].d[0] = c.r[a2].d[0] & 65535u;
        set32(c.r[v1], c.r[v1].w[0] << 1);
        set32(c.r[v1], c.r[a1].w[0] + c.r[v1].w[0]);
        c.r[v1].d[0] = g.read16(c.r[v1].w[0]);
        g.cycles(6);
        c.f[0] = c.r[v1].w[0];
        g.cycles(3);
        value = fp::cvt_s_w(c.f[0]);
        c.f[0] = g.read32(self + estado_luchador::medidor);
        fpu_compare(c, fp::key(c.f[0]) < fp::key(value));
        g.cycles(4);
        if ((c.fcr31 & kFpuCondition) == 0) {
            c.r[v1].d[0] = g.read16(self + estado_luchador::nivel_medidor);
            set32(c.r[v1], c.r[v1].w[0] + 1u);
            g.cycles(4);
            g.write16(self + estado_luchador::nivel_medidor, c.r[v1].w[0]);
            co_await g.loop(0x002B3FC8u);
        }
        set32(c.r[v1], c.r[a2].w[0] + 1u);
        c.r[a2].d[0] = c.r[v1].d[0] & 65535u;
        c.r[v1].d[0] = c.r[a2].sd[0] < 7 ? 1u : 0u;
        g.cycles(5);
        again = c.r[v1].d[0] != 0u;
        if (again) co_await g.loop(0x002B3F78u);
    } while (again);
    c.f[0] = g.read32(self + estado_luchador::medidor);
    fpu_compare(c, fp::key(c.f[0]) < fp::key(full));
    g.cycles(4);
    if ((c.fcr31 & kFpuCondition) == 0) {
        set32(c.r[v1], 4u);
        g.cycles(3);
        g.write16(self + estado_luchador::nivel_cosmo, c.r[v1].w[0]);
        co_await g.loop(0x002B4068u);
    } else {
        c.r[a1].sd[0] = 0x00470000;
        g.write16(self + estado_luchador::nivel_cosmo, 0u);
        c.r[a2].d[0] = 0u;
        set32(c.r[a1], c.r[a1].w[0] + 200u);
        g.cycles(4);
        for (;;) {
            c.r[v1].d[0] = c.r[a2].d[0] & 65535u;
            g.cycles(1);
            set32(c.r[v1], c.r[v1].w[0] << 1);
            set32(c.r[v1], c.r[a1].w[0] + c.r[v1].w[0]);
            c.r[v1].d[0] = g.read16(c.r[v1].w[0]);
            g.cycles(5);
            c.f[0] = c.r[v1].w[0];
            g.cycles(3);
            value = fp::cvt_s_w(c.f[0]);
            c.f[0] = g.read32(self + estado_luchador::cosmo);
            fpu_compare(c, fp::key(c.f[0]) < fp::key(value));
            g.cycles(4);
            if ((c.fcr31 & kFpuCondition) == 0) {
                c.r[a0].d[0] = g.read16(self + estado_luchador::nivel_cosmo);
                set32(c.r[v1], c.r[a2].w[0] + 1u);
                c.r[a2].d[0] = c.r[v1].d[0] & 65535u;
                c.r[v1].d[0] = c.r[a2].sd[0] < 5 ? 1u : 0u;
                set32(c.r[a0], c.r[a0].w[0] + 1u);
                g.cycles(7);
                const bool more = c.r[v1].d[0] != 0u;
                g.write16(self + estado_luchador::nivel_cosmo, c.r[a0].w[0]);
                if (more) {
                    co_await g.loop(0x002B3FFCu);
                    continue;
                }
            }
            break;
        }
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_0028CCD0: busca un hueco libre en la tabla de punteros del objeto de gp - 28968 (+1164; el rango depende de lo que
// devuelve la funcion en +16 de la tabla de a1), guarda ahi a1, llena sus campos +480..+508 y llama a 0016AF20.
Task func_0028CCD0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t arg4 = c.r[t0].d[0];
    const std::uint64_t arg3 = c.r[a3].d[0];
    const std::uint64_t owner = c.r[a0].d[0];
    const std::uint64_t object = c.r[a1].d[0];
    const std::uint64_t arg2 = c.r[a2].d[0];
    const std::uint32_t entry = static_cast<std::uint32_t>(object);
    std::uint32_t method = g.read32(c.r[a1].w[0] + 336u);
    const std::uint32_t scale = c.f[12];
    set32(c.r[v0], g.read32(c.r[gp].w[0] - 28968u));
    c.r[a0].d[0] = object;
    method = g.read32(method + 16u);
    g.cycles(23);
    const std::uint32_t table = c.r[v0].w[0] + 1164u;
    co_await g.invoke(method, 0x0028CD2Cu);
    c.r[v1].d[0] = c.r[v0].d[0] & 65535u;
    set32(c.r[v0], 2u);
    g.cycles(4);
    if (c.r[v1].d[0] != c.r[v0].d[0]) {
        g.cycles(2);
        set32(c.r[v0], 10u);
    } else {
        c.r[v0].d[0] = 0u;
        g.cycles(1);
    }
    method = g.read32(entry + 336u);
    const std::uint64_t start_index = c.r[v0].d[0] & 65535u;
    method = g.read32(method + 16u);
    g.cycles(5);
    c.r[a0].d[0] = object;
    co_await g.invoke(method, 0x0028CD5Cu);
    c.r[v1].d[0] = c.r[v0].d[0] & 65535u;
    set32(c.r[v0], 2u);
    g.cycles(4);
    if (c.r[v1].d[0] != c.r[v0].d[0]) {
        g.cycles(2);
        set32(c.r[v0], 192u);
    } else {
        set32(c.r[v0], 10u);
        g.cycles(1);
    }
    c.r[a1].d[0] = start_index & 65535u;
    c.r[v0].d[0] &= 65535u;
    set32(c.r[a0], c.r[a1].w[0] + c.r[v0].w[0]);
    const bool any = c.r[a1].sd[0] < c.r[a0].sd[0];
    g.cycles(6);
    std::uint64_t index = c.r[s5].d[0];
    bool found = false;
    if (any) {
        bool again = false;
        do {
            c.r[v1].d[0] = c.r[a1].d[0] & 65535u;
            set32(c.r[v0], c.r[v1].w[0] << 2);
            set32(c.r[a2], table + c.r[v0].w[0]);
            set32(c.r[v0], g.read32(c.r[a2].w[0]));
            g.cycles(6);
            if (c.r[v0].d[0] == 0u) {
                g.cycles(2);
                index = c.r[v1].d[0];
                found = true;
                break;
            }
            set32(c.r[v0], c.r[a1].w[0] + 1u);
            c.r[a1].d[0] = c.r[v0].d[0] & 65535u;
            c.r[v0].d[0] = c.r[a1].sd[0] < c.r[a0].sd[0] ? 1u : 0u;
            g.cycles(5);
            again = c.r[v0].d[0] != 0u;
            if (again) co_await g.loop(0x0028CD90u);
        } while (again);
        if (!found) g.cycles(1);
    }
    if (!found) {
        c.r[a2].d[0] = 0u;
        g.cycles(1);
    }
    g.write32(c.r[a2].w[0], entry);
    set32(c.r[v1], 1u);
    g.write16(entry + 494u, static_cast<std::uint32_t>(index));
    c.r[v0].sd[0] = 0x3F800000;
    c.r[a2].d[0] = g.read16(table + 808u);
    c.r[a0].d[0] = object;
    const std::uint32_t frame = c.r[sp].w[0];
    set32(c.r[a1], frame + 160u);
    set32(c.r[a2], c.r[a2].w[0] + 1u);
    g.write16(table + 808u, c.r[a2].w[0]);
    set32(c.r[a2], g.read32(static_cast<std::uint32_t>(owner) + 6928u));
    g.write32(entry + 484u, c.r[a2].w[0]);
    g.write16(entry + 496u, static_cast<std::uint32_t>(arg2));
    g.write16(entry + 508u, 0u);
    g.write16(entry + 498u, static_cast<std::uint32_t>(arg3));
    g.write16(entry + 500u, static_cast<std::uint32_t>(arg4));
    g.write16(entry + 502u, 0u);
    g.write16(entry + 504u, c.r[v1].w[0]);
    g.write32(frame + 172u, c.r[v0].w[0]);
    g.write32(frame + 160u, scale);
    g.write32(frame + 164u, scale);
    g.cycles(22);
    g.write32(frame + 168u, scale);
    co_await g.invoke(0x0016AF20u, 0x0028CE24u);
    set32(c.r[v1], 1u);
    g.write8(entry + 480u, c.r[v1].w[0]);
    g.cycles(14);
    co_return c.r[v0].d[0];
}

// FUN_002B2530: cadena de consultas sobre el objeto que da 002B15F0(a0) (0029C120, 0029C2C0, 0029BF40, 0029C1F0) y sobre el
// u16 en +76; segun sus resultados llama a 002B2AB0, 00295510 o 0029B740. Devuelve el indicador local.
Task func_002B2530(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    std::uint64_t flag = 0;
    g.cycles(7);
    co_await g.invoke(0x002B2CE0u, 0x002B254Cu);
    g.cycles(2);
    if (c.r[v0].d[0] != 0u) {
        flag = 1u;
        g.cycles(1);
    }
    g.cycles(2);
    c.r[a0].d[0] = self;
    co_await g.invoke(0x002B15F0u, 0x002B2560u);
    g.cycles(2);
    c.r[a0].d[0] = c.r[v0].d[0];
    co_await g.invoke(0x0029C120u, 0x002B2568u);
    g.cycles(2);
    if (c.r[v0].d[0] != 0u) {
        c.r[v0].d[0] = flag & 255u;
        g.cycles(3);
        if (c.r[v0].d[0] == 0u) {
            c.r[v0].d[0] = g.read8(base + 66u);
            g.cycles(3);
            if (c.r[v0].d[0] == 0u) {
                c.r[a0].d[0] = g.read16(base + 76u);
                g.cycles(3);
                flag = 0u;
                co_await g.invoke(0x002ABF40u, 0x002B265Cu);
                g.cycles(2);
                if (c.r[v0].d[0] != 0u) {
                    g.cycles(2);
                    c.r[a0].d[0] = self;
                    co_await g.invoke(0x002B15F0u, 0x002B2674u);
                    c.r[a0].d[0] = g.read16(base + 76u);
                    g.cycles(3);
                    flag = c.r[v0].d[0];
                    co_await g.invoke(0x002AC1C0u, 0x002B2680u);
                    c.r[a0].d[0] = flag;
                    c.r[a1].d[0] = c.r[v0].d[0];
                    g.cycles(4);
                    set32(c.r[a2], 1u);
                    co_await g.invoke(0x0029B740u, 0x002B2690u);
                    g.cycles(2);
                    flag = 1u;
                    co_await g.loop(0x002B2664u);
                }
                g.cycles(2);
                c.r[v0].d[0] = flag & 255u;
                co_await g.loop(0x002B258Cu);
            } else {
                c.r[v0].d[0] = 0u;
                g.cycles(1);
            }
            flag = c.r[v0].d[0] & 255u;
            g.cycles(1);
        }
    }
    c.r[v0].d[0] = flag & 255u;
    g.cycles(3);
    if (c.r[v0].d[0] == 0u) {
        g.cycles(2);
        c.r[a0].d[0] = self;
        co_await g.invoke(0x002B15F0u, 0x002B25A4u);
        g.cycles(2);
        c.r[a0].d[0] = c.r[v0].d[0];
        co_await g.invoke(0x0029C2C0u, 0x002B25ACu);
        g.cycles(2);
        if (c.r[v0].d[0] != 0u) {
            g.cycles(2);
            c.r[a0].d[0] = g.read16(base + 76u);
            co_await g.invoke(0x002AAF50u, 0x002B25BCu);
            c.r[v1].d[0] = c.r[v0].d[0] & 65535u;
            c.r[v0].sd[0] = 0x00470000;
            c.r[v0].d[0] = g.read16(c.r[v0].w[0] + 32u);
            const bool less = c.r[v0].sd[0] < c.r[v1].sd[0];
            g.cycles(6);
            if (less) {
                g.cycles(2);
                c.r[a0].d[0] = self;
                co_await g.invoke(0x002B15F0u, 0x002B25DCu);
                g.cycles(2);
                c.r[a0].d[0] = c.r[v0].d[0];
                co_await g.invoke(0x0029BF40u, 0x002B25E4u);
                flag = 1u;
                g.cycles(1);
            }
        }
    }
    g.cycles(2);
    c.r[a0].d[0] = self;
    co_await g.invoke(0x002B15F0u, 0x002B25F0u);
    g.cycles(2);
    c.r[a0].d[0] = c.r[v0].d[0];
    co_await g.invoke(0x0029C1F0u, 0x002B25F8u);
    g.cycles(2);
    if (c.r[v0].d[0] != 0u) {
        c.r[v0].d[0] = flag & 255u;
        g.cycles(3);
        if (c.r[v0].d[0] == 0u) {
            c.r[a0].d[0] = self;
            g.cycles(3);
            c.r[a1].d[0] = 0u;
            co_await g.invoke(0x002B2AB0u, 0x002B26A4u);
            g.cycles(2);
            flag = c.r[v0].d[0] & 255u;
            co_await g.loop(0x002B260Cu);
        }
        c.r[v0].d[0] = flag & 255u;
        g.cycles(3);
        if (c.r[v0].d[0] == 0u) {
            g.cycles(2);
            c.r[a0].d[0] = g.read16(base + 76u);
            co_await g.invoke(0x002AC0C0u, 0x002B2620u);
            g.cycles(2);
            if (c.r[v0].d[0] != 0u) {
                c.r[a0].d[0] = self;
                g.cycles(3);
                flag = word(2049u);
                co_await g.invoke(0x002B15F0u, 0x002B2634u);
                c.r[a1].d[0] = flag << 48;
                c.r[a0].d[0] = c.r[v0].d[0];
                g.cycles(4);
                c.r[a1].d[0] = static_cast<std::uint64_t>(c.r[a1].sd[0] >> 48);
                co_await g.invoke(0x00295510u, 0x002B2644u);
                flag = 1u;
                g.cycles(1);
            }
        }
    }
    g.cycles(2);
    c.r[v0].d[0] = flag;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_00292240: con el u16 en a0 igual a 16 crea tres objetos (001C6080, dos 001C6180 y 001C5F50), los pasa a 00137320 y
// escribe 32 en a0; con 0 llama a 001C6550 y, si el byte que devuelve es 0, escribe 16; con otro valor no hace nada.
Task func_00292240(Guest &g) {
    Cpu &c = *g.c;
    set32(c.r[v1], 32u);
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    c.r[a0].d[0] = g.read16(c.r[a0].w[0]);
    g.cycles(12);
    if (c.r[a0].d[0] != c.r[v1].d[0]) {
        set32(c.r[v1], 16u);
        g.cycles(3);
        if (c.r[a0].d[0] != c.r[v1].d[0]) {
            g.cycles(2);
            if (c.r[a0].d[0] != 0u) {
                g.cycles(2);
                g.cycles(7);
                co_return c.r[v0].d[0];
            }
            g.cycles(2);
            set32(c.r[a0], g.read32(base + 72u));
            co_await g.invoke(0x001C6550u, 0x00292294u);
            c.r[v1].d[0] = c.r[v0].d[0] & 255u;
            g.cycles(3);
            if (c.r[v1].d[0] == 0u) {
                set32(c.r[v1], 16u);
                g.cycles(3);
                g.write16(base, c.r[v1].w[0]);
            }
        } else {
            const std::uint64_t argument = word(g.read32(base + 60u));
            std::uint64_t count = 0u;
            const std::uint32_t object = g.read32(base + 72u);
            std::uint64_t offset = 0u;
            g.write32(object + 4u, static_cast<std::uint32_t>(argument));
            g.cycles(5);
            bool again = false;
            do {
                set32(c.r[v0], g.read32(object));
                set32(c.r[a0], c.r[v0].w[0] + static_cast<std::uint32_t>(offset));
                std::uint32_t method = g.read32(c.r[a0].w[0] + 16u);
                method = g.read32(method + 44u);
                g.cycles(6);
                c.r[a1].d[0] = argument;
                co_await g.invoke(method, 0x002922D8u);
                count = word(static_cast<std::uint32_t>(count) + 1u);
                c.r[v0].d[0] = static_cast<std::int64_t>(count) < 3 ? 1u : 0u;
                g.cycles(4);
                again = c.r[v0].d[0] != 0u;
                offset = word(static_cast<std::uint32_t>(offset) + 40u);
                if (again) co_await g.loop(0x002922C0u);
            } while (again);
            set32(c.r[a0], g.read32(base + 72u));
            g.cycles(3);
            set32(c.r[a1], c.r[gp].w[0] - 30636u);
            co_await g.invoke(0x001C6080u, 0x002922F4u);
            g.write32(base + 84u, c.r[v0].w[0]);
            set32(c.r[v1], g.read32(base + 84u));
            c.r[v0].d[0] = g.read16(c.r[v1].w[0] + 66u);
            c.r[v0].d[0] &= 65533u;
            g.write16(c.r[v1].w[0] + 66u, c.r[v0].w[0]);
            set32(c.r[a1], g.read32(base + 84u));
            g.cycles(8);
            c.r[a0].d[0] = self;
            co_await g.invoke(0x00137320u, 0x00292314u);
            c.r[v1].d[0] = g.read16(base + 66u);
            set32(c.r[v0], 255u);
            g.cycles(4);
            if (c.r[v1].d[0] != c.r[v0].d[0]) {
                g.write32(c.r[sp].w[0] + 108u, c.r[v1].w[0]);
                set32(c.r[a1], c.r[gp].w[0] - 30632u);
                set32(c.r[a0], g.read32(base + 72u));
                g.cycles(5);
                set32(c.r[a2], c.r[sp].w[0] + 108u);
                co_await g.invoke(0x001C6180u, 0x00292338u);
                g.write32(base + 76u, c.r[v0].w[0]);
                set32(c.r[a1], base + 88u);
                set32(c.r[a0], g.read32(base + 76u));
                std::uint32_t method = g.read32(c.r[a0].w[0] + 56u);
                method = g.read32(method + 96u);
                g.cycles(7);
                set32(c.r[a2], c.r[gp].w[0] - 30628u);
                co_await g.invoke(method, 0x00292354u);
                set32(c.r[a1], g.read32(base + 76u));
                g.cycles(3);
                c.r[a0].d[0] = self;
                co_await g.invoke(0x00137320u, 0x00292360u);
            }
            c.r[v0].d[0] = g.read16(base + 68u);
            set32(c.r[a1], c.r[gp].w[0] - 30624u);
            g.write32(c.r[sp].w[0] + 104u, c.r[v0].w[0]);
            set32(c.r[a0], g.read32(base + 72u));
            g.cycles(6);
            set32(c.r[a2], c.r[sp].w[0] + 104u);
            co_await g.invoke(0x001C6180u, 0x00292378u);
            g.write32(base + 80u, c.r[v0].w[0]);
            set32(c.r[a1], base + 92u);
            set32(c.r[a0], g.read32(base + 80u));
            std::uint32_t method = g.read32(c.r[a0].w[0] + 56u);
            method = g.read32(method + 96u);
            g.cycles(7);
            set32(c.r[a2], c.r[gp].w[0] - 30620u);
            co_await g.invoke(method, 0x00292394u);
            set32(c.r[a1], g.read32(base + 80u));
            g.cycles(3);
            c.r[a0].d[0] = self;
            co_await g.invoke(0x00137320u, 0x002923A0u);
            g.cycles(2);
            set32(c.r[a0], g.read32(base + 72u));
            co_await g.invoke(0x001C5F50u, 0x002923A8u);
            g.write32(base + 96u, c.r[v0].w[0]);
            set32(c.r[a1], g.read32(base + 96u));
            g.cycles(4);
            c.r[a0].d[0] = self;
            co_await g.invoke(0x00137320u, 0x002923B8u);
            set32(c.r[v1], 32u);
            g.write16(base, c.r[v1].w[0]);
            g.cycles(2);
        }
    }
    g.cycles(1);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_002A6B00: segun a1 (u16: 2, 1 o 0; otro no hace nada) llama a 002A6CA0 o 002A7080 y, si control != 0, llama a la
// funcion en +220 de su tabla con f12 y a1 leidos cerca de 0x0046F430. Devuelve lo que devolvio la primera llamada.
Task func_002A6B00(Guest &g) {
    Cpu &c = *g.c;
    c.r[v1].d[0] = c.r[a1].d[0] & 65535u;
    set32(c.r[v0], 2u);
    const std::uint32_t self = c.r[a0].w[0];
    g.cycles(9);
    const bool two = c.r[v1].d[0] == c.r[v0].d[0];
    std::uint64_t result = 0u;
    bool one = false;
    if (!two) {
        set32(c.r[v0], 1u);
        g.cycles(3);
        one = c.r[v1].d[0] == c.r[v0].d[0];
        if (!one) {
            g.cycles(2);
            if (c.r[v1].d[0] != 0u) {
                g.cycles(2);
                c.r[v0].d[0] = result;
                g.cycles(5);
                co_return c.r[v0].d[0];
            }
            set32(c.r[a1], 12u);
            set32(c.r[a2], 13u);
            set32(c.r[a3], 14u);
            g.cycles(5);
            c.r[t0].d[0] = 0u;
            co_await g.invoke(0x002A6CA0u, 0x002A6B54u);
            set32(c.r[a0], g.read32(self + luchador::control));
            g.cycles(3);
            result = c.r[v0].d[0];
            if (c.r[a0].d[0] != 0u) {
                c.r[v0].sd[0] = 0x00470000;
                c.r[v0].d[0] = g.read16(c.r[v0].w[0] - 3022u);
                g.cycles(4);
                c.f[0] = c.r[v0].w[0];
                g.cycles(3);
                c.f[12] = fp::cvt_s_w(c.f[0]);
                std::uint32_t method = g.read32(c.r[a0].w[0] + 56u);
                c.r[v0].sd[0] = 0x00470000;
                method = g.read32(method + 220u);
                g.cycles(5);
                c.r[a1].d[0] = g.read8(c.r[v0].w[0] - 3024u);
                co_await g.invoke(method, 0x002A6BACu);
                g.cycles(2);
            }
        }
    }
    if (two || one) {
        std::uint32_t offset = 3016u;
        std::uint32_t resume = 0x002A6C88u;
        if (two) {
            g.cycles(2);
            set32(c.r[a1], 18u);
            co_await g.invoke(0x002A7080u, 0x002A6C30u);
        } else {
            offset = 3020u;
            resume = 0x002A6C20u;
            set32(c.r[a1], 15u);
            set32(c.r[a2], 16u);
            set32(c.r[a3], 17u);
            g.cycles(5);
            c.r[t0].d[0] = 0u;
            co_await g.invoke(0x002A6CA0u, 0x002A6BC8u);
        }
        set32(c.r[a0], g.read32(self + luchador::control));
        g.cycles(3);
        result = c.r[v0].d[0];
        if (c.r[a0].d[0] != 0u) {
            c.r[a1].sd[0] = 0x00470000;
            set32(c.r[a1], c.r[a1].w[0] - offset);
            c.r[v0].d[0] = g.read16(c.r[a1].w[0] + 2u);
            g.cycles(5);
            c.f[0] = c.r[v0].w[0];
            g.cycles(3);
            c.f[12] = fp::cvt_s_w(c.f[0]);
            std::uint32_t method = g.read32(c.r[a0].w[0] + 56u);
            method = g.read32(method + 220u);
            g.cycles(4);
            c.r[a1].d[0] = g.read8(c.r[a1].w[0]);
            co_await g.invoke(method, resume);
            if (one) g.cycles(2);
        }
    }
    c.r[v0].d[0] = result;
    g.cycles(1);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_0029DA40: reinicia campos de a0 (+16990, +32, +36, +40, +20 = 1.0); segun el reloj del hud y 00292B50 calcula un
// factor desde a0+24 (escalado por los floats cerca de 0x0046FEB0) para 003B5050, y llama a 0029BA40 o no segun los
// bytes +17080, +17218 y +17298.
Task fighter_update_walk_0101_0029DA40(Guest &g) {
    Cpu &c = *g.c;
    c.r[v1].sd[0] = 0x3F800000;
    std::uint64_t busy = 0u;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    g.write8(c.r[a0].w[0] + 16990u, 0u);
    g.write32(c.r[a0].w[0] + 40u, 0u);
    g.write32(c.r[a0].w[0] + 36u, 0u);
    g.write8(c.r[a0].w[0] + 32u, 0u);
    g.write32(c.r[a0].w[0] + 20u, c.r[v1].w[0]);
    set32(c.r[v1], g.read32(c.r[gp].w[0] - 28968u));
    set32(c.r[v1], g.read32(c.r[v1].w[0] + combate::hud));
    g.cycles(18);
    std::uint64_t delayed = 0u;
    if (c.r[v1].d[0] != 0u) {
        set32(c.r[a0], g.read32(c.r[v1].w[0] + hud::reloj));
        g.cycles(3);
        if (c.r[a0].d[0] != 0u) {
            g.cycles(2);
            co_await g.invoke(0x001C6D00u, 0x0029DA9Cu);
            g.cycles(2);
            if (c.r[v0].d[0] != 0u) {
                busy = 1u;
                g.cycles(1);
            }
        }
    }
    g.cycles(2);
    if (busy != 0u) {
        c.r[v0].sd[0] = 0x40400000;
        c.r[a0].d[0] = self;
        c.f[12] = c.r[v0].w[0];
        g.cycles(5);
        c.r[a1].d[0] = 0u;
        co_await g.invoke(0x0029DE50u, 0x0029DAD4u);
        g.cycles(2);
        delayed = 1u;
        co_await g.loop(0x0029DAB0u);
    }
    g.cycles(2);
    if (delayed != 0u) {
        g.cycles(2);
    } else {
        g.cycles(2);
        c.r[a0].d[0] = self;
        co_await g.invoke(0x00292B50u, 0x0029DAE4u);
        g.cycles(2);
        if (c.r[v0].d[0] == 0u) {
            std::uint32_t factor = g.read32(base + 24u);
            set32(c.r[a0], base + 16224u);
            set32(c.r[a1], 11u);
            g.cycles(5);
            const std::uint64_t target = word(base + 16532u);
            co_await g.invoke(0x002B3C50u, 0x0029DB00u);
            g.cycles(2);
            if (c.r[v0].d[0] == 0u) {
                set32(c.r[a0], base + 16224u);
                g.cycles(3);
                set32(c.r[a1], 10u);
                co_await g.invoke(0x002B3C50u, 0x0029DB90u);
                g.cycles(2);
                if (c.r[v0].d[0] != 0u) {
                    c.r[v0].sd[0] = 0x00470000;
                    c.f[0] = g.read32(c.r[v0].w[0] - 336u);
                    g.cycles(4);
                    factor = fp::ee::mul(c.fcr31, factor, c.f[0]);
                }
                co_await g.loop(0x0029DB14u);
            } else {
                c.r[v0].sd[0] = 0x00470000;
                c.f[0] = g.read32(c.r[v0].w[0] - 328u);
                factor = fp::ee::mul(c.fcr31, factor, c.f[0]);
                g.cycles(3);
            }
            set32(c.r[a0], base + 16224u);
            g.cycles(3);
            set32(c.r[a1], 15u);
            co_await g.invoke(0x002B3C50u, 0x0029DB20u);
            g.cycles(2);
            if (c.r[v0].d[0] != 0u) {
                c.r[v0].sd[0] = 0x00470000;
                c.f[0] = g.read32(c.r[v0].w[0] - 288u);
                factor = fp::ee::mul(c.fcr31, factor, c.f[0]);
                g.cycles(3);
            }
            c.r[a0].d[0] = target;
            c.r[a1].d[0] = 0u;
            g.cycles(4);
            c.f[12] = factor;
            co_await g.invoke(0x003B5050u, 0x0029DB44u);
            g.write8(base + 15108u, 0u);
            c.r[v1].d[0] = g.read8(base + 17080u);
            g.cycles(4);
            if (c.r[v1].d[0] != 0u) {
                g.cycles(2);
                c.r[v1].d[0] = 1u;
                co_await g.loop(0x0029DB70u);
            } else {
                c.r[v1].d[0] = g.read8(base + 17218u);
                g.cycles(3);
                bool both = c.r[v1].d[0] != 0u;
                if (both) {
                    c.r[v1].d[0] = g.read8(base + 17298u);
                    g.cycles(3);
                    both = c.r[v1].d[0] != 0u;
                }
                if (both) {
                    c.r[v1].d[0] = 1u;
                    g.cycles(1);
                } else {
                    g.cycles(2);
                    c.r[v1].d[0] = 0u;
                    co_await g.loop(0x0029DB70u);
                }
            }
            c.r[v1].d[0] &= 255u;
            g.cycles(3);
            if (c.r[v1].d[0] == 0u) {
                g.cycles(2);
                c.r[a0].d[0] = self;
                co_await g.invoke(0x0029BA40u, 0x0029DBC0u);
                g.cycles(2);
                co_await g.loop(0x0029DB7Cu);
            }
            g.cycles(2);
        }
        g.cycles(1);
    }
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_002AAAE0: con control_bloqueado escribe (0, 0) en a0. Si no, pide el vector a 0013AC90 para el mando a1; si su
// segundo float es 0 lo arma desde los bits 0xF0 de 0013B1E0 (angulo segun la combinacion y 1.0).
Task func_002AAAE0(Guest &g) {
    Cpu &c = *g.c;
    set32(c.r[v1], g.read32(c.r[gp].w[0] - 28968u));
    c.r[v1].d[0] = g.read8(c.r[v1].w[0] + combate::control_bloqueado);
    g.cycles(9);
    const bool locked = c.r[v1].d[0] != 0u;
    const std::uint32_t out = c.r[a0].w[0];
    if (locked) {
        g.write32(out, 0u);
        g.cycles(3);
        g.write32(out + 4u, 0u);
    } else {
        std::uint64_t pad = c.r[a1].d[0] << 48;
        g.cycles(3);
        pad = static_cast<std::uint64_t>(static_cast<std::int64_t>(pad) >> 48);
        co_await g.invoke(0x00135C90u, 0x002AAB1Cu);
        set32(c.r[a0], c.r[sp].w[0] + 72u);
        c.r[a1].d[0] = c.r[v0].d[0];
        g.cycles(4);
        c.r[a2].d[0] = pad;
        co_await g.invoke(0x0013AC90u, 0x002AAB2Cu);
        const std::uint32_t second = c.r[sp].w[0] + 76u;
        c.f[0] = g.read32(second);
        fpu_compare(c, fp::key(0u) == fp::key(c.f[0]));
        g.cycles(7);
        if ((c.fcr31 & kFpuCondition) != 0) {
            g.cycles(2);
            co_await g.invoke(0x00135C90u, 0x002AAB64u);
            c.r[a1].d[0] = pad;
            g.cycles(3);
            c.r[a0].d[0] = c.r[v0].d[0];
            co_await g.invoke(0x0013B1E0u, 0x002AAB70u);
            c.r[v1].d[0] = c.r[v0].d[0] & 65535u;
            c.r[v1].d[0] &= 240u;
            c.r[v1].d[0] &= 65535u;
            g.cycles(5);
            if (c.r[v1].d[0] != 0u) {
                c.r[a0].d[0] = c.r[v1].d[0] & 65535u;
                struct Direction {
                    std::uint32_t buttons, angle;
                };
                static constexpr Direction kDirections[] = {{96u, 0x4016CBE4u}, {192u, 0xC016CBE4u}, {48u, 0x3F490FDBu},
                                                            {144u, 0xBF490FDBu}, {32u, 0x3FC90FDBu}, {128u, 0xBFC90FDBu},
                                                            {64u, 0x40490FDBu}};
                bool found = false;
                for (const Direction &entry : kDirections) {
                    set32(c.r[v1], entry.buttons);
                    g.cycles(entry.buttons == 96u ? 4 : 3);
                    if (c.r[a0].d[0] == c.r[v1].d[0]) {
                        c.r[v1].d[0] = word(entry.angle);
                        g.cycles(entry.buttons == 96u ? 3 : 4);
                        g.write32(c.r[sp].w[0] + 72u, c.r[v1].w[0]);
                        found = true;
                        break;
                    }
                }
                bool none = false;
                if (!found) {
                    set32(c.r[v1], 16u);
                    g.cycles(3);
                    g.cycles(2);
                    none = c.r[a0].d[0] != c.r[v1].d[0];
                    if (!none) g.write32(c.r[sp].w[0] + 72u, 0u);
                }
                c.r[v1].sd[0] = 0x3F800000;
                if (!none) g.cycles(1);
                g.cycles(2);
                g.write32(second, c.r[v1].w[0]);
            }
            co_await g.loop(0x002AAB48u);
        }
        c.f[0] = g.read32(c.r[sp].w[0] + 72u);
        g.write32(out, c.f[0]);
        c.f[0] = g.read32(c.r[sp].w[0] + 76u);
        g.cycles(5);
        g.write32(out + 4u, c.f[0]);
    }
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_002B3D70: suma al medidor f12 * el float de 002B3770(a1), limitado entre 0 y el float de 0x004700D8, y recalcula
// nivel_medidor (u16 de 0x004700E0) y nivel_cosmo (u16 de 0x004700C8; 4 si el medidor llega al limite).
Task fighter_status_add_gauge_002B3D70(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = c.r[a0].w[0];
    const std::uint32_t before = g.read32(c.r[a0].w[0] + estado_luchador::medidor);
    const std::uint32_t scale = c.f[12];
    g.cycles(10);
    c.r[a0].d[0] = c.r[a1].d[0];
    co_await g.invoke(0x002B3770u, 0x002B3D98u);
    std::uint32_t value = 0u;
    c.facc = fp::ee::add(c.fcr31, value, before);
    c.f[0] = fp::ee::madd(c.fcr31, c.facc, scale, c.f[0]);
    fpu_compare(c, fp::key(c.f[0]) < fp::key(value));
    g.cycles(7);
    const bool negative = (c.fcr31 & kFpuCondition) != 0;
    g.write32(self + estado_luchador::medidor, c.f[0]);
    if (negative) {
        g.cycles(2);
        g.write32(self + estado_luchador::medidor, value);
        co_await g.loop(0x002B3DB4u);
    }
    c.r[v1].sd[0] = 0x00470000;
    c.r[a0].sd[0] = 0x00470000;
    c.f[0] = g.read32(c.r[v1].w[0] + 216u);
    value = g.read32(self + estado_luchador::medidor);
    fpu_compare(c, fp::key(value) <= fp::key(c.f[0]));
    g.cycles(7);
    const bool above = (c.fcr31 & kFpuCondition) == 0;
    const std::uint32_t full = g.read32(c.r[a0].w[0] + 216u);
    if (above) {
        g.cycles(2);
        g.write32(self + estado_luchador::medidor, full);
        co_await g.loop(0x002B3DD0u);
    }
    c.r[a1].sd[0] = 0x00470000;
    g.write16(self + estado_luchador::nivel_medidor, 0u);
    c.r[a2].d[0] = 0u;
    set32(c.r[a1], c.r[a1].w[0] + 224u);
    g.cycles(4);
    bool again = false;
    do {
        c.r[v1].d[0] = c.r[a2].d[0] & 65535u;
        set32(c.r[v1], c.r[v1].w[0] << 1);
        set32(c.r[v1], c.r[a1].w[0] + c.r[v1].w[0]);
        c.r[v1].d[0] = g.read16(c.r[v1].w[0]);
        g.cycles(6);
        c.f[0] = c.r[v1].w[0];
        g.cycles(3);
        value = fp::cvt_s_w(c.f[0]);
        c.f[0] = g.read32(self + estado_luchador::medidor);
        fpu_compare(c, fp::key(c.f[0]) < fp::key(value));
        g.cycles(4);
        if ((c.fcr31 & kFpuCondition) == 0) {
            c.r[v1].d[0] = g.read16(self + estado_luchador::nivel_medidor);
            set32(c.r[v1], c.r[v1].w[0] + 1u);
            g.cycles(4);
            g.write16(self + estado_luchador::nivel_medidor, c.r[v1].w[0]);
            co_await g.loop(0x002B3E30u);
        }
        set32(c.r[v1], c.r[a2].w[0] + 1u);
        c.r[a2].d[0] = c.r[v1].d[0] & 65535u;
        c.r[v1].d[0] = c.r[a2].sd[0] < 7 ? 1u : 0u;
        g.cycles(5);
        again = c.r[v1].d[0] != 0u;
        if (again) co_await g.loop(0x002B3DE0u);
    } while (again);
    c.f[0] = g.read32(self + estado_luchador::medidor);
    fpu_compare(c, fp::key(c.f[0]) < fp::key(full));
    g.cycles(4);
    if ((c.fcr31 & kFpuCondition) == 0) {
        set32(c.r[v1], 4u);
        g.cycles(3);
        g.write16(self + estado_luchador::nivel_cosmo, c.r[v1].w[0]);
        co_await g.loop(0x002B3ED0u);
    } else {
        c.r[a1].sd[0] = 0x00470000;
        g.write16(self + estado_luchador::nivel_cosmo, 0u);
        c.r[a2].d[0] = 0u;
        set32(c.r[a1], c.r[a1].w[0] + 200u);
        g.cycles(4);
        for (;;) {
            c.r[v1].d[0] = c.r[a2].d[0] & 65535u;
            set32(c.r[v1], c.r[v1].w[0] << 1);
            set32(c.r[v1], c.r[a1].w[0] + c.r[v1].w[0]);
            c.r[v1].d[0] = g.read16(c.r[v1].w[0]);
            g.cycles(6);
            c.f[0] = c.r[v1].w[0];
            g.cycles(3);
            value = fp::cvt_s_w(c.f[0]);
            c.f[0] = g.read32(self + estado_luchador::cosmo);
            fpu_compare(c, fp::key(c.f[0]) < fp::key(value));
            g.cycles(4);
            if ((c.fcr31 & kFpuCondition) == 0) {
                c.r[a0].d[0] = g.read16(self + estado_luchador::nivel_cosmo);
                set32(c.r[v1], c.r[a2].w[0] + 1u);
                c.r[a2].d[0] = c.r[v1].d[0] & 65535u;
                c.r[v1].d[0] = c.r[a2].sd[0] < 5 ? 1u : 0u;
                set32(c.r[a0], c.r[a0].w[0] + 1u);
                g.cycles(7);
                const bool more = c.r[v1].d[0] != 0u;
                g.write16(self + estado_luchador::nivel_cosmo, c.r[a0].w[0]);
                if (more) {
                    co_await g.loop(0x002B3E64u);
                    continue;
                }
            }
            break;
        }
    }
    g.cycles(2);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_0028DBD0: para los indices 0 y 7 (hasta 14) reinicia en siete ranuras de 560 bytes los u16 desde +7440, el byte
// +7424 = 1 y el byte +7394 = 1; entre las dos ultimas pasadas llama a 0028D1D0 y 0028D970 con a0.
Task func_0028DBD0(Guest &g) {
    Cpu &c = *g.c;
    c.r[a2].d[0] = 0u;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    set32(c.r[v1], 1u);
    g.cycles(6);
    // Calcula en `address` la base de la entrada `counter` y avanza el contador de 7 en 7.
    const auto step = [&c, base](int counter, int index, int scratch, int address) {
        c.r[index].d[0] = c.r[counter].d[0] & 65535u;
        set32(c.r[scratch], c.r[counter].w[0] + 7u);
        c.r[counter].d[0] = c.r[scratch].d[0] & 65535u;
        set32(c.r[scratch], c.r[index].w[0] << 3);
        set32(c.r[address], c.r[scratch].w[0] - c.r[index].w[0]);
        set32(c.r[index], c.r[address].w[0] << 2);
        c.r[scratch].d[0] = c.r[counter].sd[0] < 14 ? 1u : 0u;
        set32(c.r[index], c.r[address].w[0] + c.r[index].w[0]);
        set32(c.r[index], c.r[index].w[0] << 4);
        set32(c.r[index], base + c.r[index].w[0]);
    };
    bool again = false;
    do {
        step(a2, a0, v0, a1);
        for (std::uint32_t slot = 0; slot < 7u; ++slot) {
            const std::uint32_t at = c.r[a0].w[0] + slot * 560u;
            g.write16(at + 7440u, 0u);
            g.write16(at + 7452u, 0u);
            g.write16(at + 7442u, 0u);
            g.write16(at + 7444u, c.r[v1].w[0]);
            g.write16(at + 7446u, 0u);
            if (slot == 6u) {
                g.cycles(53);
                again = c.r[v0].d[0] != 0u;
            }
            g.write16(at + 7448u, c.r[v1].w[0]);
        }
        if (again) co_await g.loop(0x0028DBE8u);
    } while (again);
    c.r[a2].d[0] = 0u;
    set32(c.r[v1], 1u);
    g.cycles(2);
    do {
        step(a2, a0, v0, a1);
        for (std::uint32_t slot = 0; slot < 6u; ++slot) g.write8(c.r[a0].w[0] + 7424u + slot * 560u, c.r[v1].w[0]);
        g.cycles(18);
        again = c.r[v0].d[0] != 0u;
        g.write8(c.r[a0].w[0] + 10784u, c.r[v1].w[0]);
        if (again) co_await g.loop(0x0028DCC4u);
    } while (again);
    g.cycles(2);
    c.r[a0].d[0] = self;
    co_await g.invoke(0x0028D1D0u, 0x0028DD14u);
    g.cycles(2);
    c.r[a0].d[0] = self;
    co_await g.invoke(0x0028D970u, 0x0028DD1Cu);
    c.r[a3].d[0] = 0u;
    set32(c.r[a0], 1u);
    g.cycles(2);
    do {
        step(a3, a1, v1, a2);
        for (std::uint32_t slot = 0; slot < 6u; ++slot) g.write8(c.r[a1].w[0] + 7394u + slot * 560u, c.r[a0].w[0]);
        g.cycles(18);
        again = c.r[v1].d[0] != 0u;
        g.write8(c.r[a1].w[0] + 10754u, c.r[a0].w[0]);
        if (again) co_await g.loop(0x0028DD24u);
    } while (again);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_0029B590: lleva a a0 a una serie de llamadas (dos 0013EF70, 002A74B0, 0029E440, 002A6AA0, 001521C0, 002A18F0),
// ajusta tiempo_invulnerable y varios campos; sin golpes_anulados llama a 002B43A0 y 003B5340; termina en 0029F3F0.
Task fighter_enter_just_guard_0111_0029B590(Guest &g) {
    Cpu &c = *g.c;
    c.r[v1].sd[0] = 0x00470000;
    c.r[v0].sd[0] = 0x00470000;
    c.f[12] = g.read32(c.r[v1].w[0] - 2000u);
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    set32(c.r[a0], g.read32(c.r[gp].w[0] - 28968u));
    c.f[13] = g.read32(c.r[v0].w[0] - 2008u);
    const std::uint64_t kind = c.r[a1].d[0];
    g.cycles(13);
    set32(c.r[a0], c.r[a0].w[0] + 64u);
    co_await g.invoke(0x0013EF70u, 0x0029B5C4u);
    c.r[v0].sd[0] = 0x00470000;
    c.f[12] = g.read32(c.r[v0].w[0] - 1984u);
    c.r[v0].sd[0] = 0x00470000;
    c.f[13] = g.read32(c.r[v0].w[0] - 1992u);
    g.cycles(6);
    c.r[a0].d[0] = self;
    co_await g.invoke(0x0013EF70u, 0x0029B5DCu);
    c.r[a0].d[0] = self;
    set32(c.r[a1], 43u);
    g.cycles(4);
    c.r[a2].d[0] = 0u;
    co_await g.invoke(0x002A74B0u, 0x0029B5ECu);
    c.r[v0].sd[0] = 0x00470000;
    c.r[v1].sd[0] = 0x00470000;
    const std::uint32_t limit = g.read32(c.r[v0].w[0] - 2016u);
    const std::uint32_t rate = g.read32(c.r[v1].w[0] - 2024u);
    c.f[0] = 0u;
    fpu_compare(c, fp::key(c.f[0]) == fp::key(limit));
    g.cycles(9);
    const bool zero = (c.fcr31 & kFpuCondition) != 0;
    g.write32(base + 16876u, rate);
    if (zero) {
        g.cycles(2);
        g.write32(base + luchador::tiempo_invulnerable, c.f[0]);
        co_await g.loop(0x0029B624u);
    } else {
        c.f[0] = g.read32(base + luchador::tiempo_invulnerable);
        fpu_compare(c, fp::key(c.f[0]) < fp::key(limit));
        g.cycles(4);
        if ((c.fcr31 & kFpuCondition) != 0) {
            g.write32(base + luchador::tiempo_invulnerable, limit);
            g.cycles(1);
        }
    }
    c.r[v0].d[0] = 0u;
    set32(c.r[a2], 273u);
    c.r[a3].d[0] = c.r[v0].d[0] << 48;
    set32(c.r[a1], 1u);
    c.r[a3].d[0] = static_cast<std::uint64_t>(c.r[a3].sd[0] >> 48);
    g.cycles(7);
    c.r[a0].d[0] = self;
    co_await g.invoke(0x0029E440u, 0x0029B640u);
    c.f[12] = 0u;
    c.r[a0].d[0] = self;
    set32(c.r[a1], 140u);
    g.cycles(5);
    c.r[a2].d[0] = 0u;
    co_await g.invoke(0x002A6AA0u, 0x0029B654u);
    c.r[v0].sd[0] = 0x3F800000;
    set32(c.r[a0], base + 896u);
    c.f[12] = c.r[v0].w[0];
    g.cycles(5);
    c.r[a1].d[0] = 0u;
    co_await g.invoke(0x001521C0u, 0x0029B668u);
    g.write8(base + 1760u, 0u);
    set32(c.r[v0], 1u);
    g.write16(base + luchador::golpes_seguidos, 0u);
    c.r[a1].d[0] = kind & 65535u;
    g.write8(base + 17216u, c.r[v0].w[0]);
    c.r[a0].d[0] = self;
    g.write8(base + 17296u, c.r[v0].w[0]);
    set32(c.r[a2], 19u);
    g.write8(base + 17217u, c.r[v0].w[0]);
    c.r[a3].d[0] = 0u;
    g.write8(base + 17297u, c.r[v0].w[0]);
    g.cycles(13);
    c.r[t0].d[0] = 0u;
    co_await g.invoke(0x002A18F0u, 0x0029B69Cu);
    set32(c.r[v0], g.read32(c.r[gp].w[0] - 28968u));
    c.r[v0].d[0] = g.read8(c.r[v0].w[0] + combate::golpes_anulados);
    g.cycles(4);
    if (c.r[v0].d[0] == 0u) {
        c.r[v0].sd[0] = 0x00470000;
        c.f[12] = g.read32(c.r[v0].w[0] - 1352u);
        g.cycles(4);
        set32(c.r[a0], base + luchador::estado);
        co_await g.invoke(0x002B43A0u, 0x0029B6BCu);
        c.r[v0].sd[0] = 0x00480000;
        c.r[a1].d[0] = g.read16(c.r[v0].w[0] + 1776u);
        g.cycles(4);
        set32(c.r[a0], base + 16532u);
        co_await g.invoke(0x003B5340u, 0x0029B6CCu);
    }
    c.r[v0].sd[0] = 0x00470000;
    c.r[v0].d[0] = g.read16(c.r[v0].w[0] - 1960u);
    g.cycles(4);
    c.f[0] = c.r[v0].w[0];
    g.cycles(3);
    c.f[0] = fp::cvt_s_w(c.f[0]);
    c.r[v0].sd[0] = 0x3F800000;
    c.r[a0].d[0] = self;
    c.f[12] = c.r[v0].w[0];
    g.cycles(5);
    g.write32(base + 16900u, c.f[0]);
    co_await g.invoke(0x0029F3F0u, 0x0029B718u);
    g.cycles(2);
    g.write8(base + 16961u, 0u);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_002ACA70: arma en v0 una mascara segun el u16 +108 de lo que devuelve 002B15F0 y los bits de a1; con los bits 16,
// 64, 32 y 128 de a1 le agrega con OR el resultado de una rutina por cada uno, sobre el valor del metodo +224 de a0.
Task func_002ACA70(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    std::uint64_t mask = 0u;
    g.cycles(9);
    std::uint64_t keys = c.r[a1].d[0];
    co_await g.invoke(0x002B15F0u, 0x002ACA94u);
    c.r[v1].d[0] = g.read16(c.r[v0].w[0] + 108u);
    set32(c.r[v0], 2u);
    g.cycles(4);
    bool none = false;
    if (c.r[v1].d[0] != c.r[v0].d[0]) {
        set32(c.r[v0], 1u);
        g.cycles(3);
        if (c.r[v1].d[0] != c.r[v0].d[0]) {
            g.cycles(2);
            if (c.r[v1].d[0] != 0u) {
                g.cycles(2);
                none = true;
            } else {
                c.r[v0].d[0] = keys & 65535u;
                c.r[v0].d[0] &= 3u;
                g.cycles(4);
                if (c.r[v0].d[0] != 0u) {
                    c.r[v0].d[0] = mask | 240u;
                    g.cycles(3);
                    mask = c.r[v0].d[0] & 65535u;
                }
            }
        } else {
            c.r[v1].d[0] = keys & 65535u;
            c.r[v0].d[0] = c.r[v1].d[0] & 1u;
            g.cycles(4);
            if (c.r[v0].d[0] != 0u) {
                c.r[v0].d[0] = mask | 32u;
                mask = c.r[v0].d[0] & 65535u;
                g.cycles(2);
            }
            c.r[v0].d[0] = c.r[v1].d[0] & 2u;
            g.cycles(3);
            if (c.r[v0].d[0] != 0u) {
                c.r[v0].d[0] = mask | 128u;
                g.cycles(3);
                mask = c.r[v0].d[0] & 65535u;
            }
        }
    } else {
        c.r[v1].d[0] = keys & 65535u;
        c.r[v0].d[0] = c.r[v1].d[0] & 1u;
        g.cycles(4);
        if (c.r[v0].d[0] != 0u) {
            c.r[v0].d[0] = mask | 128u;
            mask = c.r[v0].d[0] & 65535u;
            g.cycles(2);
        }
        c.r[v0].d[0] = c.r[v1].d[0] & 2u;
        g.cycles(3);
        if (c.r[v0].d[0] != 0u) {
            c.r[v0].d[0] = mask | 32u;
            mask = c.r[v0].d[0] & 65535u;
            g.cycles(2);
        }
    }
    keys &= 65535u;
    if (!none) g.cycles(1);
    struct Step {
        std::uint32_t bit, routine, after_method, after_routine, resume;
    };
    static constexpr Step kSteps[] = {{16u, 0x002AAD50u, 0x002ACB84u, 0x002ACB8Cu, 0x002ACB48u},
                                      {64u, 0x002AAD10u, 0x002ACBA8u, 0x002ACBB0u, 0x002ACB54u},
                                      {32u, 0x002AACD0u, 0x002ACBCCu, 0x002ACBD4u, 0x002ACB60u},
                                      {128u, 0x002AAC90u, 0x002ACBF0u, 0x002ACBF8u, 0x002ACB6Cu}};
    for (const Step &step : kSteps) {
        c.r[v0].d[0] = keys & step.bit;
        g.cycles(3);
        if (c.r[v0].d[0] == 0u) continue;
        std::uint32_t method = g.read32(static_cast<std::uint32_t>(self) + 56u);
        method = g.read32(method + 224u);
        g.cycles(4);
        c.r[a0].d[0] = self;
        co_await g.invoke(method, step.after_method);
        g.cycles(2);
        c.r[a0].d[0] = c.r[v0].d[0];
        co_await g.invoke(step.routine, step.after_routine);
        c.r[v0].d[0] = mask | c.r[v0].d[0];
        g.cycles(3);
        mask = c.r[v0].d[0] & 65535u;
        co_await g.loop(step.resume);
    }
    g.cycles(2);
    c.r[v0].d[0] = mask;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_003BC620: suma f12 al reloj +16 de a0, avanza por las entradas de 24 bytes (+12) mientras su u16 quede por debajo
// (llamando a 003BBF80) y, con a2 distinto de 0, si pasa de a1 le resta a1 y vuelve al principio (+8).
Task func_003BC620(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    const std::uint64_t length = c.r[a1].d[0];
    set32(c.r[v1], g.read32(c.r[a0].w[0]));
    g.cycles(10);
    const bool idle = c.r[v1].d[0] == 0u;
    const std::uint64_t wrap = c.r[a2].d[0];
    bool usable = !idle;
    if (usable) {
        set32(c.r[v1], g.read32(base + 8u));
        g.cycles(3);
        usable = c.r[v1].d[0] != 0u;
    }
    if (usable) {
        set32(c.r[v1], g.read32(base + 12u));
        g.cycles(3);
        usable = c.r[v1].d[0] != 0u;
    }
    if (usable) {
        c.f[0] = g.read32(base + 16u);
        c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[12]);
        g.write32(base + 16u, c.f[0]);
        set32(c.r[a1], g.read32(base + 12u));
        c.r[v1].d[0] = g.read16(c.r[a1].w[0]);
        g.cycles(7);
        c.f[0] = c.r[v1].w[0];
        g.cycles(3);
        std::uint32_t end = fp::cvt_s_w(c.f[0]);
        c.f[0] = g.read32(base + 16u);
        fpu_compare(c, fp::key(end) < fp::key(c.f[0]));
        g.cycles(4);
        if ((c.fcr31 & kFpuCondition) != 0) {
            bool again = false;
            bool ended = false;
            do {
                g.cycles(2);
                c.r[a0].d[0] = self;
                co_await g.invoke(0x003BBF80u, 0x003BC770u);
                set32(c.r[a1], g.read32(base + 12u));
                g.cycles(3);
                if (c.r[a1].d[0] == 0u) {
                    ended = true;
                    co_await g.loop(0x003BC6B4u);
                    break;
                }
                set32(c.r[v1], c.r[a1].w[0] + 24u);
                g.write32(base + 12u, c.r[v1].w[0]);
                set32(c.r[a1], g.read32(base + 12u));
                c.r[v1].d[0] = g.read16(c.r[a1].w[0]);
                g.cycles(6);
                c.f[0] = c.r[v1].w[0];
                g.cycles(3);
                end = fp::cvt_s_w(c.f[0]);
                c.f[0] = g.read32(base + 16u);
                fpu_compare(c, fp::key(end) < fp::key(c.f[0]));
                g.cycles(4);
                again = (c.fcr31 & kFpuCondition) != 0;
                if (again) co_await g.loop(0x003BC768u);
            } while (again);
            if (!ended) {
                g.cycles(2);
                co_await g.loop(0x003BC6B4u);
            }
        }
        g.cycles(2);
        if (c.r[a1].d[0] != 0u) {
            g.cycles(2);
            if (wrap != 0u) {
                const std::uint32_t clock = g.read32(base + 16u);
                c.r[v1].sd[0] = 0x4F000000;
                c.f[0] = c.r[v1].w[0];
                fpu_compare(c, fp::key(c.f[0]) <= fp::key(clock));
                g.cycles(7);
                if ((c.fcr31 & kFpuCondition) == 0) {
                    c.f[0] = fp::cvt_w_s(clock);
                    set32(c.r[a0], c.f[0]);
                    g.cycles(4);
                    c.r[a0].d[0] &= 65535u;
                } else {
                    c.f[0] = fp::ee::sub(c.fcr31, clock, c.f[0]);
                    c.r[v1].sd[0] = static_cast<std::int32_t>(0x80000000u);
                    c.f[0] = fp::cvt_w_s(c.f[0]);
                    set32(c.r[a0], c.f[0]);
                    c.r[a0].d[0] |= c.r[v1].d[0];
                    c.r[a0].d[0] &= 65535u;
                    g.cycles(7);
                }
                c.r[a0].d[0] &= 65535u;
                c.r[v1].d[0] = length & 65535u;
                c.r[v1].d[0] = c.r[a0].sd[0] < c.r[v1].sd[0] ? 1u : 0u;
                g.cycles(5);
                if (c.r[v1].d[0] == 0u) {
                    g.cycles(2);
                    const bool negative = static_cast<std::int64_t>(length) < 0;
                    const std::uint32_t current = g.read32(base + 16u);
                    if (!negative) {
                        c.f[0] = static_cast<std::uint32_t>(length);
                        g.cycles(3);
                        c.f[0] = fp::cvt_s_w(c.f[0]);
                    } else {
                        set32(c.r[a0], static_cast<std::uint32_t>(length) >> 1);
                        c.r[v1].d[0] = length & 1u;
                        c.r[a0].d[0] |= c.r[v1].d[0];
                        c.f[0] = c.r[a0].w[0];
                        c.f[0] = fp::cvt_s_w(c.f[0]);
                        c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[0]);
                        g.cycles(7);
                    }
                    c.f[0] = fp::ee::sub(c.fcr31, current, c.f[0]);
                    g.write32(base + 16u, c.f[0]);
                    set32(c.r[v1], g.read32(base + 8u));
                    g.write32(base + 12u, c.r[v1].w[0]);
                    g.cycles(6);
                    g.cycles(5);
                    co_return c.r[v0].d[0];
                }
            }
        }
    }
    g.cycles(1);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_002B2CE0: sin el byte +68 y con 002AC140, elige una accion: 0029CCA0 si el u16 +108 es el de gp-30296 o si no
// pega ninguna prueba; si no, la de la primera prueba que acierte: 002AA020 lleva a 0029C820, 002A9BA0 a 0029C5E0 y
// 002AA250 a 0029CA60. Devuelve lo que dio la accion.
Task func_002B2CE0(Guest &g) {
    Cpu &c = *g.c;
    std::uint64_t result = 0u;
    c.r[v0].d[0] = g.read8(c.r[a0].w[0] + 68u);
    g.cycles(9);
    const bool busy = c.r[v0].d[0] != 0u;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    g.cycles(2);
    if (busy) {
        c.r[v0].d[0] = 0u;
    } else {
        c.r[a0].d[0] = g.read16(base + 76u);
        co_await g.invoke(0x002AC140u, 0x002B2D14u);
        g.cycles(2);
        if (c.r[v0].d[0] != 0u) {
            g.cycles(2);
            c.r[a0].d[0] = self;
            co_await g.invoke(0x002B15F0u, 0x002B2D34u);
            c.r[v0].d[0] = g.read16(c.r[v0].w[0] + 108u);
            c.r[v1].d[0] = g.read16(c.r[gp].w[0] - 30296u);
            g.cycles(4);
            std::uint32_t action = 0x0029CCA0u, after_get = 0x002B2D4Cu, after_action = 0x002B2D54u;
            if (c.r[v1].d[0] != c.r[v0].d[0]) {
                struct Probe {
                    std::uint32_t after_get, after_pad, after_buttons, test, after_test, hit_get, action, after_action;
                };
                static constexpr Probe kProbes[] = {
                    {0x002B2D68u, 0x002B2D70u, 0x002B2D80u, 0x002AA020u, 0x002B2D8Cu, 0x002B2D9Cu, 0x0029C820u,
                     0x002B2DA4u},
                    {0x002B2DB8u, 0x002B2DC0u, 0x002B2DD0u, 0x002A9BA0u, 0x002B2DDCu, 0x002B2DECu, 0x0029C5E0u,
                     0x002B2DF4u},
                    {0x002B2E08u, 0x002B2E10u, 0x002B2E20u, 0x002AA250u, 0x002B2E2Cu, 0x002B2E3Cu, 0x0029CA60u,
                     0x002B2E44u}};
                after_get = 0x002B2E54u;
                after_action = 0x002B2E5Cu;
                for (const Probe &option : kProbes) {
                    const std::uint64_t pad = g.read16(base + 76u);
                    g.cycles(3);
                    c.r[a0].d[0] = self;
                    co_await g.invoke(0x002B15F0u, option.after_get);
                    g.cycles(2);
                    const std::uint64_t data = c.r[v0].d[0];
                    co_await g.invoke(0x00135C90u, option.after_pad);
                    c.r[a1].d[0] = pad << 48;
                    c.r[a0].d[0] = c.r[v0].d[0];
                    g.cycles(4);
                    c.r[a1].d[0] = static_cast<std::uint64_t>(c.r[a1].sd[0] >> 48);
                    co_await g.invoke(0x0013B1E0u, option.after_buttons);
                    c.r[a0].d[0] = data;
                    g.cycles(3);
                    c.r[a1].d[0] = c.r[v0].d[0];
                    co_await g.invoke(option.test, option.after_test);
                    g.cycles(2);
                    if (c.r[v0].d[0] != 0u) {
                        action = option.action;
                        after_get = option.hit_get;
                        after_action = option.after_action;
                        break;
                    }
                }
            }
            g.cycles(2);
            c.r[a0].d[0] = self;
            co_await g.invoke(0x002B15F0u, after_get);
            g.cycles(2);
            c.r[a0].d[0] = c.r[v0].d[0];
            co_await g.invoke(action, after_action);
            g.cycles(2);
            result = c.r[v0].d[0] & 255u;
            co_await g.loop(0x002B2D1Cu);
            g.cycles(2);
            if (result != 0u) {
                g.cycles(2);
                set32(c.r[a0], base + 80u);
                co_await g.invoke(0x0028FC40u, 0x002B2E6Cu);
                g.cycles(2);
                c.r[a0].d[0] = self;
                co_await g.invoke(0x002B15F0u, 0x002B2E74u);
                set32(c.r[v0], g.read32(c.r[v0].w[0] + 96u));
                g.cycles(3);
                if (c.r[v0].d[0] == 0u) {
                    c.r[v0].sd[0] = 0x3F800000;
                    c.f[12] = c.r[v0].w[0];
                    g.cycles(4);
                    c.r[a0].d[0] = self;
                    co_await g.invoke(0x002B30E0u, 0x002B2E90u);
                    g.cycles(2);
                }
                co_await g.loop(0x002B2D24u);
            }
            g.cycles(2);
            c.r[v0].d[0] = result;
        } else {
            g.cycles(4);
        }
    }
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_0029DC70: sin 00292B50, calcula dos veces un factor desde dt (escalado segun 002B3C50) para 003B5050 y 003B4FB0,
// avisa al rival por 002B0C20/0028A4C0, llama a 0029BA40 segun los bytes +17218 y +17298 y toca_suelo, y, con
// animacion_terminada y el u16 +1736 distinto de 0, a 002A6AA0.
Task fighter_update_idle_0100_0029DC70(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    g.cycles(7);
    co_await g.invoke(0x00292B50u, 0x0029DC8Cu);
    g.cycles(2);
    if (c.r[v0].d[0] == 0u) {
        struct Pass {
            std::uint32_t after_11, after_10, merge, after_15, routine, after_routine;
        };
        static constexpr Pass kPasses[] = {
            {0x0029DCA8u, 0x0029DDDCu, 0x0029DCBCu, 0x0029DCC8u, 0x003B5050u, 0x0029DCECu},
            {0x0029DD00u, 0x0029DE00u, 0x0029DD14u, 0x0029DD20u, 0x003B4FB0u, 0x0029DD44u}};
        for (const Pass &pass : kPasses) {
            std::uint32_t factor = g.read32(base + luchador::dt);
            set32(c.r[a0], base + luchador::estado);
            set32(c.r[a1], 11u);
            g.cycles(5);
            const std::uint64_t target = word(base + 16532u);
            co_await g.invoke(0x002B3C50u, pass.after_11);
            g.cycles(2);
            if (c.r[v0].d[0] == 0u) {
                set32(c.r[a0], base + luchador::estado);
                g.cycles(3);
                set32(c.r[a1], 10u);
                co_await g.invoke(0x002B3C50u, pass.after_10);
                g.cycles(2);
                if (c.r[v0].d[0] != 0u) {
                    c.r[v0].sd[0] = 0x00470000;
                    c.f[0] = g.read32(c.r[v0].w[0] - 336u);
                    g.cycles(4);
                    factor = fp::ee::mul(c.fcr31, factor, c.f[0]);
                }
                co_await g.loop(pass.merge);
            } else {
                c.r[v0].sd[0] = 0x00470000;
                c.f[0] = g.read32(c.r[v0].w[0] - 328u);
                factor = fp::ee::mul(c.fcr31, factor, c.f[0]);
                g.cycles(3);
            }
            set32(c.r[a0], base + luchador::estado);
            g.cycles(3);
            set32(c.r[a1], 15u);
            co_await g.invoke(0x002B3C50u, pass.after_15);
            g.cycles(2);
            if (c.r[v0].d[0] != 0u) {
                c.r[v0].sd[0] = 0x00470000;
                c.f[0] = g.read32(c.r[v0].w[0] - 288u);
                factor = fp::ee::mul(c.fcr31, factor, c.f[0]);
                g.cycles(3);
            }
            c.r[a0].d[0] = target;
            c.r[a1].d[0] = 0u;
            g.cycles(4);
            c.f[12] = factor;
            co_await g.invoke(pass.routine, pass.after_routine);
        }
        const std::uint64_t rival = word(g.read32(base + luchador::rival));
        g.cycles(3);
        if (rival != 0u) {
            g.cycles(2);
            c.r[a0].d[0] = self;
            co_await g.invoke(0x002B0C20u, 0x0029DD58u);
            c.r[a1].d[0] = rival;
            g.cycles(3);
            c.r[a0].d[0] = c.r[v0].d[0];
            co_await g.invoke(0x0028A4C0u, 0x0029DD64u);
        }
        c.r[v1].d[0] = g.read8(base + luchador::toca_suelo);
        g.cycles(3);
        if (c.r[v1].d[0] != 0u) {
            g.cycles(2);
            c.r[v1].d[0] = 1u;
            co_await g.loop(0x0029DD8Cu);
        } else {
            c.r[v1].d[0] = g.read8(base + 17218u);
            g.cycles(3);
            bool both = c.r[v1].d[0] != 0u;
            if (both) {
                c.r[v1].d[0] = g.read8(base + 17298u);
                g.cycles(3);
                both = c.r[v1].d[0] != 0u;
            }
            if (both) {
                c.r[v1].d[0] = 1u;
                g.cycles(1);
            } else {
                g.cycles(2);
                c.r[v1].d[0] = 0u;
                co_await g.loop(0x0029DD8Cu);
            }
        }
        c.r[v1].d[0] &= 255u;
        g.cycles(3);
        if (c.r[v1].d[0] == 0u) {
            g.cycles(2);
            c.r[a0].d[0] = self;
            co_await g.invoke(0x0029BA40u, 0x0029DE30u);
            g.cycles(2);
            c.r[v1].d[0] = g.read16(base + 1736u);
            co_await g.loop(0x0029DD9Cu);
        } else {
            c.r[v1].d[0] = g.read16(base + 1736u);
            g.cycles(1);
        }
        g.cycles(2);
        bool done = c.r[v1].d[0] != 0u;
        if (done) {
            c.r[v1].d[0] = g.read8(base + luchador::animacion_terminada);
            g.cycles(3);
            done = c.r[v1].d[0] != 0u;
        }
        if (done) {
            c.r[v0].sd[0] = 0x41000000;
            c.r[a0].d[0] = self;
            c.f[12] = c.r[v0].w[0];
            c.r[a1].d[0] = 0u;
            g.cycles(6);
            set32(c.r[a2], 1u);
            co_await g.invoke(0x002A6AA0u, 0x0029DDC8u);
            g.cycles(2);
            g.cycles(5);
            co_return c.r[v0].d[0];
        }
    }
    g.cycles(1);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_003BBF80: despacha segun el u16 +2 de a1 (1..5): 002ACE20 + 002A74B0, 002A74B0, 002A71D0, 003BC180, o
// (con sin_entrada) 002B0C30 + 002A7080; los de 2, 3 y 5 pasan el float +4 de a1 como u16.
Task func_003BBF80(Guest &g) {
    Cpu &c = *g.c;
    c.r[a2].d[0] = g.read16(c.r[a1].w[0] + 2u);
    set32(c.r[v1], 5u);
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    g.cycles(9);
    const bool fifth = c.r[a2].d[0] == c.r[v1].d[0];
    const std::uint32_t entry = c.r[a1].w[0];
    // El float +4 de la entrada como entero sin signo de 16 bits, en v1.
    const auto to_u16 = [&g, &c, entry]() {
        const std::uint32_t value = g.read32(entry + 4u);
        c.r[v0].sd[0] = 0x4F000000;
        c.f[0] = c.r[v0].w[0];
        fpu_compare(c, fp::key(c.f[0]) <= fp::key(value));
        g.cycles(7);
        if ((c.fcr31 & kFpuCondition) == 0) {
            c.f[0] = fp::cvt_w_s(value);
            set32(c.r[v1], c.f[0]);
            g.cycles(4);
            c.r[v1].d[0] &= 65535u;
        } else {
            c.f[0] = fp::ee::sub(c.fcr31, value, c.f[0]);
            c.r[v0].sd[0] = static_cast<std::int32_t>(0x80000000u);
            c.f[0] = fp::cvt_w_s(c.f[0]);
            set32(c.r[v1], c.f[0]);
            c.r[v1].d[0] |= c.r[v0].d[0];
            c.r[v1].d[0] &= 65535u;
            g.cycles(7);
        }
    };
    if (!fifth) {
        // Compara con `kind`; cada prueba fallida cuesta 3 ciclos.
        const auto is = [&g, &c](std::uint32_t kind) {
            set32(c.r[v1], kind);
            g.cycles(3);
            return c.r[a2].d[0] == c.r[v1].d[0];
        };
        if (is(4u)) {
            g.cycles(2);
            co_await g.invoke(0x003BC180u, 0x003BC0D4u);
            g.cycles(2);
        } else if (is(3u)) {
            to_u16();
            set32(c.r[a0], g.read32(base + 4u));
            c.r[a1].d[0] = c.r[v1].d[0] & 65535u;
            g.cycles(4);
            c.r[a2].d[0] = 0u;
            co_await g.invoke(0x002A71D0u, 0x003BC0C4u);
            g.cycles(2);
        } else if (is(2u)) {
            to_u16();
            set32(c.r[a0], g.read32(base + 4u));
            c.r[a1].d[0] = c.r[v1].d[0] & 65535u;
            g.cycles(4);
            c.r[a2].d[0] = 0u;
            co_await g.invoke(0x002A74B0u, 0x003BC064u);
            g.cycles(2);
        } else if (is(1u)) {
            set32(c.r[v1], g.read32(c.r[gp].w[0] - 28968u));
            set32(c.r[a0], g.read32(c.r[v1].w[0] + combate::escenario));
            g.cycles(4);
            if (c.r[a0].d[0] != 0u) {
                g.cycles(2);
                set32(c.r[a1], g.read32(base + 4u));
                co_await g.invoke(0x002ACE20u, 0x003BBFF4u);
                set32(c.r[a0], g.read32(base + 4u));
                c.r[a1].d[0] = c.r[v0].d[0] & 65535u;
                g.cycles(4);
                c.r[a2].d[0] = 0u;
                co_await g.invoke(0x002A74B0u, 0x003BC004u);
                g.cycles(2);
            }
        } else {
            g.cycles(2);
            g.cycles(4);
            co_return c.r[v0].d[0];
        }
    } else {
        set32(c.r[v1], g.read32(c.r[gp].w[0] - 28968u));
        c.r[v1].d[0] = g.read8(c.r[v1].w[0] + combate::sin_entrada);
        g.cycles(4);
        if (c.r[v1].d[0] != 0u) {
            set32(c.r[v1], g.read32(base + 4u));
            set32(c.r[a0], g.read32(c.r[v1].w[0] + 96u));
            g.cycles(4);
            if (c.r[a0].d[0] != 0u) {
                g.cycles(2);
                co_await g.invoke(0x002B0C30u, 0x003BC104u);
                c.r[a0].d[0] = c.r[v0].d[0];
                g.cycles(3);
                if (c.r[a0].d[0] != 0u) {
                    to_u16();
                    g.cycles(2);
                    c.r[a1].d[0] = c.r[v1].d[0] & 65535u;
                    co_await g.invoke(0x002A7080u, 0x003BC160u);
                }
            }
        }
    }
    g.cycles(1);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_00292D80: si el s16 +0 no es -1: con el byte +12 en 0 y el u16 +14 distinto de 0 avanza +8 en f12 y borra la
// entrada si pasa del float de 0x470138; con +12 distinto de 0 llama a 001D8620, acumula en +4 y recalcula +14.
// Copia +12 en +13 y devuelve 0, 1 o 2.
Task func_00292D80(Guest &g) {
    Cpu &c = *g.c;
    set32(c.r[v0], 0u - 1u);
    const std::uint32_t self = c.r[a0].w[0];
    std::uint64_t result = 0u;
    bool resume = false;
    c.r[v1].sd[0] = static_cast<std::int16_t>(g.read16(self));
    const std::uint32_t step = c.f[12];
    g.cycles(14);
    const bool none = c.r[v1].d[0] == c.r[v0].d[0];
    const std::uint32_t scale = c.f[13];
    if (!none) {
        c.r[v0].d[0] = g.read8(self + 12u);
        g.cycles(3);
        if (c.r[v0].d[0] == 0u) {
            c.r[v0].d[0] = g.read16(self + 14u);
            g.cycles(3);
            if (c.r[v0].d[0] == 0u) {
                g.write32(self + 4u, 0u);
                g.write32(self + 8u, 0u);
                g.write8(self + 12u, 0u);
                g.write8(self + 13u, 0u);
                g.cycles(6);
                g.write16(self + 14u, 0u);
                resume = true;
            } else {
                std::uint32_t time = g.read32(self + 8u);
                c.r[v0].sd[0] = 0x00470000;
                c.f[0] = g.read32(c.r[v0].w[0] + 312u);
                time = fp::ee::add(c.fcr31, time, step);
                fpu_compare(c, fp::key(time) <= fp::key(c.f[0]));
                g.cycles(7);
                const bool below = (c.fcr31 & kFpuCondition) != 0;
                g.write32(self + 8u, time);
                if (!below) {
                    g.write32(self + 4u, 0u);
                    g.write32(self + 8u, 0u);
                    g.write8(self + 12u, 0u);
                    g.write8(self + 13u, 0u);
                    g.write16(self + 14u, 0u);
                    g.cycles(5);
                }
            }
        } else {
            resume = true;
            c.r[v0].sd[0] = 0x00470000;
            const std::uint32_t divisor = g.read32(c.r[v0].w[0] + 304u);
            g.cycles(4);
            c.r[a0].d[0] = g.read16(self);
            co_await g.invoke(0x001D8620u, 0x00292E20u);
            g.cycles(2);
            std::uint32_t value;
            if (c.r[v0].sd[0] >= 0) {
                c.f[0] = c.r[v0].w[0];
                g.cycles(3);
                value = fp::cvt_s_w(c.f[0]);
            } else {
                set32(c.r[v1], c.r[v0].w[0] >> 1);
                c.r[v0].d[0] &= 1u;
                c.r[v1].d[0] |= c.r[v0].d[0];
                c.f[0] = c.r[v1].w[0];
                value = fp::cvt_s_w(c.f[0]);
                value = fp::ee::add(c.fcr31, value, value);
                g.cycles(7);
            }
            c.r[v0].sd[0] = 0x00470000;
            c.f[0] = g.read32(c.r[v0].w[0] + 304u);
            const std::uint32_t total = g.read32(self + 4u);
            const std::uint32_t limit = fp::ee::mul(c.fcr31, c.f[0], value);
            fpu_compare(c, fp::key(total) < fp::key(limit));
            g.cycles(7);
            if ((c.fcr31 & kFpuCondition) != 0) {
                c.r[a1].sd[0] = static_cast<std::int16_t>(g.read16(self));
                c.r[v0].sd[0] = 0x42700000;
                const std::uint32_t rate = c.r[v0].w[0];
                c.r[a0].sd[0] = 0x00470000;
                c.r[v1].d[0] = g.read16(self + 14u);
                c.f[0] = 0u;
                set32(c.r[a0], c.r[a0].w[0] - 1088u);
                c.facc = fp::ee::add(c.fcr31, c.f[0], total);
                set32(c.r[v0], c.r[a1].w[0] << 3);
                set32(c.r[a1], c.r[v0].w[0] - c.r[a1].w[0]);
                set32(c.r[v0], c.r[v1].w[0] << 2);
                set32(c.r[v1], c.r[a1].w[0] << 2);
                set32(c.r[v1], c.r[a0].w[0] + c.r[v1].w[0]);
                set32(c.r[v0], c.r[v0].w[0] + c.r[v1].w[0]);
                c.f[0] = g.read32(c.r[v0].w[0]);
                c.f[0] = fp::ee::mul(c.fcr31, rate, c.f[0]);
                c.f[0] = fp::ee::div(c.fcr31, divisor, c.f[0]);
                c.f[0] = fp::ee::mul(c.fcr31, step, c.f[0]);
                c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[0], scale);
                fpu_compare(c, fp::key(c.f[0]) <= fp::key(limit));
                g.cycles(22);
                const bool below = (c.fcr31 & kFpuCondition) != 0;
                g.write32(self + 4u, c.f[0]);
                if (!below) {
                    g.cycles(2);
                    g.write32(self + 4u, limit);
                }
                co_await g.loop(0x00292E6Cu);
            }
            std::uint32_t ratio = g.read32(self + 4u);
            c.r[v0].sd[0] = 0x4F000000;
            c.f[0] = c.r[v0].w[0];
            ratio = fp::ee::div(c.fcr31, ratio, divisor);
            fpu_compare(c, fp::key(c.f[0]) <= fp::key(ratio));
            g.cycles(10);
            if ((c.fcr31 & kFpuCondition) == 0) {
                c.f[0] = fp::cvt_w_s(ratio);
                set32(c.r[v1], c.f[0]);
                g.cycles(4);
                c.r[v1].d[0] &= 65535u;
            } else {
                c.f[0] = fp::ee::sub(c.fcr31, ratio, c.f[0]);
                c.r[v0].sd[0] = static_cast<std::int32_t>(0x80000000u);
                c.f[0] = fp::cvt_w_s(c.f[0]);
                set32(c.r[v1], c.f[0]);
                c.r[v1].d[0] |= c.r[v0].d[0];
                c.r[v1].d[0] &= 65535u;
                g.cycles(7);
            }
            g.write16(self + 14u, c.r[v1].w[0]);
            g.write32(self + 8u, 0u);
            c.r[v0].d[0] = g.read16(self + 14u);
            g.cycles(5);
            if (c.r[v0].sd[0] > 0) {
                c.r[v1].d[0] = g.read8(self + 13u);
                result = word(2u);
                set32(c.r[v0], 1u);
                g.cycles(5);
                if (c.r[v1].d[0] == 0u) {
                    result = c.r[v0].d[0];
                }
            }
        }
    }
    if (resume) {
        co_await g.loop(0x00292E00u);
    }
    c.r[v1].d[0] = g.read8(self + 12u);
    c.r[v0].d[0] = result;
    g.cycles(4);
    g.write8(self + 13u, c.r[v1].w[0]);
    g.cycles(8);
    co_return c.r[v0].d[0];
}

// FUN_002A9910: recorre 20 entradas (0013B420 sobre lo que devuelve 0013B260); devuelve 0 enseguida si a3, t0 y t1 son
// 0. Con a2 distinto de 0 (byte sp+223) la entrada tiene que pasar 002AA480 y, si hay +control con objeto, 002ACA70 y
// 0013B3C0. Con a2 igual a 0 y t2 distinto de 0 (byte sp+222) se descarta la que pasa 002AA480. En ambos casos despues
// tiene que pasar las mascaras a3/t0/t1 sobre sus u16 +0/+2/+4. Devuelve 1 si alguna pasa.
Task func_002A9910(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t frame = c.r[sp].w[0];
    const std::uint64_t mask = c.r[a3].d[0];
    const std::uint64_t low = mask & 65535u;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    const std::uint64_t second = c.r[t0].d[0];
    const std::uint64_t third = c.r[t1].d[0];
    g.write8(frame + 223u, c.r[a2].w[0]);
    g.cycles(19);
    const bool any = low != 0u;
    g.write8(frame + 222u, c.r[t2].w[0]);
    if (!any) {
        c.r[v0].d[0] = second & 65535u;
        g.cycles(3);
        if (c.r[v0].d[0] == 0u) {
            c.r[v0].d[0] = third & 65535u;
            g.cycles(3);
            if (c.r[v0].d[0] == 0u) {
                g.cycles(2);
                c.r[v0].d[0] = 0u;
                g.cycles(12);
                co_return c.r[v0].d[0];
            }
        }
    }
    g.cycles(2);
    const std::uint64_t kind = c.r[a1].d[0] & 65535u;
    co_await g.invoke(0x00135C90u, 0x002A9984u);
    c.r[a0].d[0] = c.r[v0].d[0];
    g.cycles(3);
    c.r[a1].d[0] = kind;
    co_await g.invoke(0x0013B260u, 0x002A9990u);
    st128((frame + 192u) & ~15u, c.r[v0]);
    std::uint64_t index = 0u;
    c.r[v0].d[0] = second & 65535u;
    st128((frame + 176u) & ~15u, c.r[v0]);
    c.r[v0].d[0] = third & 65535u;
    st128((frame + 160u) & ~15u, c.r[v0]);
    g.cycles(6);
    bool again = false;
    do {
        ld128((frame + 192u) & ~15u, c.r[v0]);
        c.r[a1].d[0] = index;
        g.cycles(4);
        set32(c.r[a0], c.r[v0].w[0] + 14u);
        co_await g.invoke(0x0013B420u, 0x002A99B8u);
        const std::uint64_t item = c.r[v0].d[0];
        const std::uint32_t entry = static_cast<std::uint32_t>(item);
        c.r[v0].d[0] = g.read8(frame + 223u);
        g.cycles(4);
        bool advanced = false;
        bool skip = false;
        if (c.r[v0].d[0] != 0u) {
            c.r[a1].d[0] = g.read16(entry);
            g.cycles(3);
            c.r[a0].d[0] = self;
            co_await g.invoke(0x002AA480u, 0x002A9A70u);
            c.r[v0].d[0] &= 255u;
            g.cycles(3);
            if (c.r[v0].d[0] == 0u) {
                co_await g.loop(0x002A9A48u);
                skip = true;
            } else {
                set32(c.r[a0], g.read32(base + luchador::control));
                g.cycles(3);
                bool matched = false;
                if (c.r[a0].d[0] != 0u) {
                    std::uint32_t method = g.read32(c.r[a0].w[0] + 56u);
                    method = g.read32(method + 196u);
                    g.cycles(4);
                    co_await g.invoke(method, 0x002A9A98u);
                    g.cycles(2);
                    if (c.r[v0].d[0] != 0u) {
                        c.r[a0].d[0] = c.r[v0].d[0];
                        g.cycles(3);
                        set32(c.r[a1], 1u);
                        co_await g.invoke(0x002ACA70u, 0x002A9AACu);
                        g.cycles(2);
                        const std::uint64_t wanted = c.r[v0].d[0] & 65535u;
                        co_await g.invoke(0x00135C90u, 0x002A9AB4u);
                        c.r[a0].d[0] = c.r[v0].d[0];
                        g.cycles(3);
                        c.r[a1].d[0] = kind;
                        co_await g.invoke(0x0013B260u, 0x002A9AC0u);
                        c.r[a1].d[0] = wanted;
                        g.cycles(3);
                        set32(c.r[a0], c.r[v0].w[0] + 14u);
                        co_await g.invoke(0x0013B3C0u, 0x002A9ACCu);
                        c.r[v0].d[0] &= 255u;
                        g.cycles(3);
                        matched = c.r[v0].d[0] == 0u;
                    }
                }
                if (matched) {
                    g.cycles(2);
                    set32(c.r[v0], static_cast<std::uint32_t>(index) + 1u);
                    co_await g.loop(0x002A9A4Cu);
                    advanced = true;
                } else {
                    co_await g.loop(0x002A99E8u);
                }
            }
        } else {
            c.r[v0].d[0] = g.read8(frame + 222u);
            g.cycles(3);
            if (c.r[v0].d[0] != 0u) {
                c.r[a1].d[0] = g.read16(entry);
                g.cycles(3);
                c.r[a0].d[0] = self;
                co_await g.invoke(0x002AA480u, 0x002A99E0u);
                g.cycles(2);
                skip = c.r[v0].d[0] != 0u;
            }
        }
        if (!advanced && !skip) {
            g.cycles(2);
            if (mask != 0u) {
                c.r[v0].d[0] = g.read16(entry);
                c.r[v0].d[0] &= low;
                g.cycles(4);
                skip = c.r[v0].d[0] == 0u;
            }
            if (!skip) {
                g.cycles(2);
                if (second != 0u) {
                    c.r[v1].d[0] = g.read16(entry + 2u);
                    ld128((frame + 176u) & ~15u, c.r[v0]);
                    c.r[v0].d[0] &= c.r[v1].d[0];
                    g.cycles(5);
                    skip = c.r[v0].d[0] == 0u;
                    if (!skip) {
                        g.cycles(1);
                    }
                }
            }
            if (!skip) {
                g.cycles(2);
                if (third != 0u) {
                    c.r[v1].d[0] = g.read16(entry + 4u);
                    ld128((frame + 160u) & ~15u, c.r[v0]);
                    c.r[v0].d[0] &= c.r[v1].d[0];
                    g.cycles(5);
                    skip = c.r[v0].d[0] == 0u;
                    if (!skip) {
                        g.cycles(1);
                    }
                }
            }
            if (!skip) {
                g.cycles(2);
                set32(c.r[v0], 1u);
                g.cycles(12);
                co_return c.r[v0].d[0];
            }
        }
        if (!advanced) {
            set32(c.r[v0], static_cast<std::uint32_t>(index) + 1u);
            g.cycles(1);
        }
        index = c.r[v0].d[0] & 65535u;
        c.r[v0].d[0] = static_cast<std::int64_t>(index) < 20 ? 1u : 0u;
        g.cycles(4);
        again = c.r[v0].d[0] != 0u;
        if (again) {
            co_await g.loop(0x002A99A8u);
        }
    } while (again);
    g.cycles(2);
    c.r[v0].d[0] = 0u;
    g.cycles(12);
    co_return c.r[v0].d[0];
}

// FUN_002ACC20: arma en s1 una mascara segun a1: los bits 0 y 1 salen de a1 o de 002AA480/002AA250 segun el u16 +108
// de 002B15F0; los bits 2 y 3 de 16 y 64; los bits 4..7 de a1 contra lo que devuelven 002AAD50, 002AAD10, 002AACD0 y
// 002AAC90 sobre el metodo +224.
Task func_002ACC20(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    std::uint64_t mask = 0u;
    g.cycles(9);
    std::uint64_t input = c.r[a1].d[0];
    co_await g.invoke(0x002B15F0u, 0x002ACC44u);
    c.r[v1].d[0] = g.read16(c.r[v0].w[0] + 108u);
    set32(c.r[v0], 2u);
    g.cycles(4);
    // Prende `bit` en la mascara si `test` de input; las dos formas que usa el original.
    const auto add = [&g, &c, &mask](std::uint64_t bit, int cost) {
        c.r[v0].d[0] = mask | bit;
        if (cost == 3) {
            g.cycles(3);
        }
        mask = c.r[v0].d[0] & 65535u;
        if (cost == 2) {
            g.cycles(2);
        }
    };
    bool masked = false;
    if (c.r[v1].d[0] != c.r[v0].d[0]) {
        set32(c.r[v0], 1u);
        g.cycles(3);
        if (c.r[v1].d[0] != c.r[v0].d[0]) {
            g.cycles(2);
            if (c.r[v1].d[0] != 0u) {
                g.cycles(2);
                input &= 65535u;
                masked = true;
            } else {
                g.cycles(2);
                c.r[a0].d[0] = self;
                co_await g.invoke(0x002B15F0u, 0x002ACC78u);
                c.r[a0].d[0] = c.r[v0].d[0];
                g.cycles(3);
                c.r[a1].d[0] = input;
                co_await g.invoke(0x002AA480u, 0x002ACC84u);
                g.cycles(2);
                if (c.r[v0].d[0] != 0u) {
                    add(1u, 2);
                }
                g.cycles(2);
                c.r[a0].d[0] = self;
                co_await g.invoke(0x002B15F0u, 0x002ACC9Cu);
                c.r[a0].d[0] = c.r[v0].d[0];
                g.cycles(3);
                c.r[a1].d[0] = input;
                co_await g.invoke(0x002AA250u, 0x002ACCA8u);
                g.cycles(2);
                if (c.r[v0].d[0] != 0u) {
                    add(2u, 3);
                }
            }
        } else {
            c.r[v1].d[0] = input & 65535u;
            c.r[v0].d[0] = c.r[v1].d[0] & 32u;
            g.cycles(4);
            if (c.r[v0].d[0] != 0u) {
                add(1u, 2);
            }
            c.r[v0].d[0] = c.r[v1].d[0] & 128u;
            g.cycles(3);
            if (c.r[v0].d[0] != 0u) {
                add(2u, 3);
            }
        }
    } else {
        c.r[v1].d[0] = input & 65535u;
        c.r[v0].d[0] = c.r[v1].d[0] & 128u;
        g.cycles(4);
        if (c.r[v0].d[0] != 0u) {
            add(1u, 2);
        }
        c.r[v0].d[0] = c.r[v1].d[0] & 32u;
        g.cycles(3);
        if (c.r[v0].d[0] != 0u) {
            add(2u, 2);
        }
    }
    if (!masked) {
        input &= 65535u;
        g.cycles(1);
    }
    c.r[v0].d[0] = input & 16u;
    g.cycles(3);
    if (c.r[v0].d[0] != 0u) {
        add(4u, 2);
    }
    c.r[v0].d[0] = input & 64u;
    g.cycles(3);
    if (c.r[v0].d[0] != 0u) {
        add(8u, 2);
    }
    struct Query {
        std::uint32_t after_method, routine, after_routine;
        std::uint64_t bit;
    };
    static constexpr Query kQueries[] = {{0x002ACD54u, 0x002AAD50u, 0x002ACD5Cu, 16u},
                                         {0x002ACD84u, 0x002AAD10u, 0x002ACD8Cu, 64u},
                                         {0x002ACDB4u, 0x002AACD0u, 0x002ACDBCu, 32u},
                                         {0x002ACDE4u, 0x002AAC90u, 0x002ACDECu, 128u}};
    for (const Query &query : kQueries) {
        std::uint32_t method = g.read32(base + 56u);
        method = g.read32(method + 224u);
        g.cycles(4);
        c.r[a0].d[0] = self;
        co_await g.invoke(method, query.after_method);
        g.cycles(2);
        c.r[a0].d[0] = c.r[v0].d[0];
        co_await g.invoke(query.routine, query.after_routine);
        c.r[v0].d[0] &= 65535u;
        c.r[v0].d[0] &= input;
        g.cycles(4);
        if (c.r[v0].d[0] != 0u) {
            add(query.bit, 2);
        }
    }
    c.r[v0].d[0] = mask;
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_002B28A0: toma la accion de 002B2CE0 (o 2B2AB0, 002A9B10, 29B740 y 29DE50 segun +67, +66, el u16 +16818 de
// 002B15F0 y sin_entrada) y devuelve su byte; con sin_entrada en 0 y sin accion llama a 002B3260.
Task func_002B28A0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    g.cycles(6);
    co_await g.invoke(0x002B2CE0u, 0x002B28B8u);
    std::uint64_t result = c.r[v0].d[0] & 255u;
    g.cycles(3);
    if (result == 0u) {
        c.r[v0].d[0] = g.read8(base + 67u);
        g.cycles(3);
        const bool waiting = c.r[v0].d[0] == 0u;
        result = 0u;
        if (waiting) {
            g.cycles(2);
            c.r[a0].d[0] = g.read16(base + 76u);
            co_await g.invoke(0x002A9B10u, 0x002B2928u);
            const std::uint32_t zero = 0u;
            fpu_compare(c, fp::key(zero) == fp::key(c.f[0]));
            g.cycles(5);
            if (!(c.fcr31 & kFpuCondition)) {
                g.cycles(2);
                c.r[a0].d[0] = self;
                co_await g.invoke(0x002B15F0u, 0x002B294Cu);
                g.cycles(2);
                c.r[a0].d[0] = c.r[v0].d[0];
                co_await g.invoke(0x00295120u, 0x002B2954u);
                g.cycles(2);
                result = 1u;
                co_await g.loop(0x002B293Cu);
            }
            g.cycles(2);
            c.r[v0].d[0] = result & 255u;
            co_await g.loop(0x002B28D4u);
        } else {
            c.r[v0].d[0] = 0u;
            g.cycles(1);
        }
        result = c.r[v0].d[0] & 255u;
        g.cycles(1);
    }
    c.r[v0].d[0] = result & 255u;
    g.cycles(3);
    if (c.r[v0].d[0] == 0u) {
        c.r[a0].d[0] = self;
        g.cycles(3);
        set32(c.r[a1], 1u);
        co_await g.invoke(0x002B2AB0u, 0x002B2968u);
        g.cycles(2);
        result = c.r[v0].d[0] & 255u;
        co_await g.loop(0x002B28E4u);
    }
    c.r[v0].d[0] = result & 255u;
    g.cycles(3);
    if (c.r[v0].d[0] == 0u) {
        g.cycles(2);
        c.r[a0].d[0] = self;
        co_await g.invoke(0x002B15F0u, 0x002B2978u);
        c.r[v1].d[0] = g.read16(c.r[v0].w[0] + 16818u);
        set32(c.r[v0], 273u);
        g.cycles(4);
        if (c.r[v1].d[0] == c.r[v0].d[0]) {
            co_await g.loop(0x002B28F0u);
        } else {
            c.r[v0].d[0] = g.read8(base + 66u);
            g.cycles(3);
            if (c.r[v0].d[0] == 0u) {
                c.r[a0].d[0] = g.read16(base + 76u);
                g.cycles(3);
                result = 0u;
                co_await g.invoke(0x002ABF40u, 0x002B29ACu);
                g.cycles(2);
                if (c.r[v0].d[0] != 0u) {
                    g.cycles(2);
                    c.r[a0].d[0] = self;
                    co_await g.invoke(0x002B15F0u, 0x002B29BCu);
                    c.r[a0].d[0] = g.read16(base + 76u);
                    g.cycles(3);
                    const std::uint64_t data = c.r[v0].d[0];
                    co_await g.invoke(0x002AC1C0u, 0x002B29C8u);
                    c.r[a0].d[0] = data;
                    c.r[a1].d[0] = c.r[v0].d[0];
                    g.cycles(4);
                    set32(c.r[a2], 1u);
                    co_await g.invoke(0x0029B740u, 0x002B29D8u);
                    g.cycles(2);
                    result = 1u;
                } else {
                    g.cycles(2);
                    c.r[a0].d[0] = self;
                    co_await g.invoke(0x002B15F0u, 0x002B29E8u);
                    c.r[v0].d[0] = g.read16(c.r[v0].w[0] + 16818u);
                    c.r[v1].d[0] = g.read16(c.r[gp].w[0] - 30292u);
                    g.cycles(4);
                    if (c.r[v1].d[0] != c.r[v0].d[0]) {
                        g.cycles(2);
                        c.r[a0].d[0] = self;
                        co_await g.invoke(0x002B15F0u, 0x002B2A00u);
                        const std::uint32_t distance = g.read32(c.r[v0].w[0] + 16868u);
                        c.r[v0].sd[0] = 0x00470000;
                        c.f[0] = g.read32(c.r[v0].w[0] + 128u);
                        fpu_compare(c, fp::key(distance) < fp::key(c.f[0]));
                        g.cycles(6);
                        if ((c.fcr31 & kFpuCondition) == 0) {
                            g.cycles(2);
                            c.r[a0].d[0] = self;
                            co_await g.invoke(0x002B15F0u, 0x002B2A20u);
                            c.r[a0].d[0] = c.r[v0].d[0];
                            c.r[v0].sd[0] = 0x40800000;
                            c.f[12] = c.r[v0].w[0];
                            g.cycles(5);
                            c.r[a1].d[0] = 0u;
                            co_await g.invoke(0x0029DE50u, 0x002B2A34u);
                            result = 1u;
                            g.cycles(1);
                        }
                    }
                }
                g.cycles(2);
                c.r[v0].d[0] = result & 255u;
                co_await g.loop(0x002B2998u);
            } else {
                c.r[v0].d[0] = 0u;
                g.cycles(1);
            }
            g.cycles(2);
            result = c.r[v0].d[0] & 255u;
            co_await g.loop(0x002B28F0u);
        }
    }
    set32(c.r[v0], g.read32(c.r[gp].w[0] - 28968u));
    c.r[v0].d[0] = g.read8(c.r[v0].w[0] + combate::sin_entrada);
    g.cycles(4);
    if (c.r[v0].d[0] != 0u) {
        g.cycles(2);
        c.r[a0].d[0] = self;
        co_await g.invoke(0x002B15F0u, 0x002B2A48u);
        set32(c.r[v0], g.read32(c.r[v0].w[0] + 96u));
        g.cycles(3);
        if (c.r[v0].d[0] == 0u) {
            g.cycles(2);
            c.r[a0].d[0] = self;
            co_await g.invoke(0x002B15F0u, 0x002B2A78u);
            c.r[a0].d[0] = c.r[v0].d[0];
            c.r[v0].sd[0] = 0x40800000;
            c.f[12] = c.r[v0].w[0];
            g.cycles(5);
            c.r[a1].d[0] = 0u;
            co_await g.invoke(0x0029DE50u, 0x002B2A8Cu);
            g.cycles(2);
            result = 1u;
            co_await g.loop(0x002B2A54u);
        }
        c.r[v0].d[0] = result & 255u;
        g.cycles(3);
        if (c.r[v0].d[0] == 0u) {
            g.cycles(2);
            c.r[a0].d[0] = self;
            co_await g.invoke(0x002B2EB0u, 0x002B2A68u);
            g.cycles(2);
            result = c.r[v0].d[0] & 255u;
        }
        co_await g.loop(0x002B2918u);
    } else {
        c.r[v0].d[0] = result & 255u;
        g.cycles(3);
        if (c.r[v0].d[0] == 0u) {
            g.cycles(2);
            c.r[a0].d[0] = self;
            co_await g.invoke(0x002B3260u, 0x002B2914u);
            result = c.r[v0].d[0] & 255u;
            g.cycles(1);
        }
    }
    g.cycles(2);
    c.r[v0].d[0] = result;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

}  // namespace

// Lote 25 (2026-12-14, pc1).
namespace {

// FUN_002A9BA0, FUN_002AA020, FUN_002AA250 y FUN_002AA480: mismo cuerpo, cambian el orden de los bits de a1 y los retornos.
// Con el byte combate::control_bloqueado distinto de 0 devuelve 0. Con la media +110 de a0 en 1 o 2 devuelve 1 si a1 tiene el
// bit Kind1 o Kind2; con otro valor distinto de 0, devuelve 0. Con +110 en 0 arma vectores en la pila, hace la consulta que
// termina en 002AA6B0 y devuelve 1 si a1 tiene el bit del resultado (0, 1, 2 o 3); otro resultado devuelve 0.
template <std::uint32_t Kind1, std::uint32_t Kind2, std::uint32_t Res0, std::uint32_t Res1, std::uint32_t Res2,
          std::uint32_t Res3, std::uint32_t B0, std::uint32_t B1, std::uint32_t B2, std::uint32_t B3, std::uint32_t B4,
          std::uint32_t B5, std::uint32_t B6, std::uint32_t B7, std::uint32_t B8, std::uint32_t B9, std::uint32_t B10,
          std::uint32_t B11, std::uint32_t B12, std::uint32_t B13, std::uint32_t B14>
Task input_bit_by_query(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t frame = c.r[sp].w[0];
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint64_t buttons = c.r[a1].d[0];
    std::uint64_t result = 0u;
    set32(c.r[v1], g.read32(c.r[gp].w[0] - 28968u));
    c.r[v0].d[0] = g.read8(c.r[v1].w[0] + combate::control_bloqueado);
    g.cycles(11);
    if (c.r[v0].d[0] != 0u) {
        c.r[v0].d[0] = 0u;
        g.cycles(7);
        co_return c.r[v0].d[0];
    }
    // v0 = bits de a1 contra la mascara; con alguno puesto el resultado pasa a ser el valor dado.
    const auto pick = [&](std::uint32_t mask, std::uint64_t value, std::uint32_t taken) {
        c.r[v0].d[0] = buttons & 65535u & mask;
        g.cycles(4);
        if (c.r[v0].d[0] != 0u) {
            g.cycles(taken);
            result = value;
        }
    };
    c.r[a0].d[0] = g.read16(static_cast<std::uint32_t>(self) + 110u);
    g.cycles(3);
    bool done = false;
    if (c.r[a0].d[0] != 0u) {
        set32(c.r[v0], 2u);
        g.cycles(3);
        if (c.r[a0].d[0] != 2u) {
            set32(c.r[v1], 1u);
            g.cycles(3);
            if (c.r[a0].d[0] != 1u) {
                g.cycles(2);
                done = true;
            } else {
                pick(Kind1, 1u, 2);
            }
        } else {
            pick(Kind2, 1u, 2);
        }
    } else {
        set32(c.r[a1], g.read32(c.r[v1].w[0] + 124u));
        g.cycles(3);
        set32(c.r[a0], frame + 112u);
        co_await g.invoke(0x002A9FD0u, B0);
        g.cycles(2);
        set32(c.r[a0], frame + 112u);
        co_await g.invoke(0x00145530u, B1);
        g.cycles(2);
        c.r[a0].d[0] = c.r[v0].d[0];
        co_await g.invoke(0x00145500u, B2);
        c.r[v0].sd[0] = 0x3F800000;
        set32(c.r[a0], frame + 64u);
        c.f[12] = 0u;
        c.f[14] = c.r[v0].w[0];
        c.f[13] = c.f[12];
        g.cycles(7);
        c.f[15] = c.f[14];
        co_await g.invoke(0x0013B800u, B3);
        c.r[a1].d[0] = c.r[v0].d[0];
        set32(c.r[a0], frame + 80u);
        g.cycles(4);
        set32(c.r[a2], frame + 112u);
        co_await g.invoke(0x003239D0u, B4);
        set32(c.r[a0], frame + 96u);
        g.cycles(3);
        set32(c.r[a1], frame + 80u);
        co_await g.invoke(0x001FD0B0u, B5);
        set32(c.r[a0], frame + 96u);
        g.cycles(3);
        set32(c.r[a1], c.r[gp].w[0] - 30380u);
        co_await g.invoke(0x002A9FC0u, B6);
        g.cycles(2);
        set32(c.r[a0], frame + 96u);
        co_await g.invoke(0x002A9F90u, B7);
        g.cycles(2);
        set32(c.r[a0], frame + 96u);
        co_await g.invoke(0x00194870u, B8);
        g.write32(frame + 200u, c.f[0]);
        g.cycles(3);
        set32(c.r[a0], frame + 96u);
        co_await g.invoke(0x00194890u, B9);
        g.write32(frame + 204u, c.f[0]);
        set32(c.r[a0], c.r[gp].w[0] - 30384u);
        set32(c.r[a1], c.r[gp].w[0] - 30388u);
        set32(c.r[a2], frame + 204u);
        g.cycles(6);
        set32(c.r[a3], frame + 200u);
        co_await g.invoke(0x002A9E10u, B10);
        c.r[v0].sd[0] = 0x40490000;
        set32(c.r[a0], frame + 192u);
        c.r[v0].d[0] = c.r[v0].d[0] | 4059u;
        const std::uint32_t pi = c.r[v0].w[0];
        g.cycles(6);
        c.f[12] = fp::ee::add(c.fcr31, pi, c.f[0]);
        co_await g.invoke(0x002A9DD0u, B11);
        set32(c.r[a1], g.read32(static_cast<std::uint32_t>(self) + luchador::puntero_nodo));
        g.cycles(3);
        set32(c.r[a0], frame + 184u);
        co_await g.invoke(0x00145270u, B12);
        c.r[v0].sd[0] = 0x004C0000;
        set32(c.r[a0], frame + 176u);
        set32(c.r[v0], c.r[v0].w[0] - 26720u);
        g.write32(frame + 180u, c.r[v0].w[0]);
        const std::uint32_t turned = g.read32(frame + 184u);
        std::uint32_t entry = g.read32(c.r[a0].w[0] + 4u);
        c.f[0] = g.read32(frame + 192u);
        entry = g.read32(entry + 12u);
        g.cycles(10);
        c.f[12] = fp::ee::sub(c.fcr31, turned, c.f[0]);
        co_await g.invoke(entry, B13);
        g.cycles(2);
        set32(c.r[a0], frame + 176u);
        co_await g.invoke(0x002AA6B0u, B14);
        c.r[a0].d[0] = c.r[v0].d[0] & 65535u;
        set32(c.r[v0], 3u);
        g.cycles(4);
        if (c.r[a0].d[0] != 3u) {
            set32(c.r[v0], 2u);
            g.cycles(3);
            if (c.r[a0].d[0] != 2u) {
                set32(c.r[v1], 1u);
                g.cycles(3);
                if (c.r[a0].d[0] != 1u) {
                    g.cycles(2);
                    if (c.r[a0].d[0] != 0u) {
                        g.cycles(2);
                    } else {
                        pick(Res0, 1u, 2);
                    }
                } else {
                    pick(Res1, 1u, 2);
                }
            } else {
                pick(Res2, 1u, 2);
            }
        } else {
            pick(Res3, 1u, 1);
        }
    }
    if (!done) {
        c.r[v0].d[0] = result;
        g.cycles(1);
    } else {
        c.r[v0].d[0] = result;
    }
    g.cycles(2);
    g.cycles(5);
    co_return c.r[v0].d[0];
}
constexpr auto func_002A9BA0 = input_bit_by_query<64u, 16u, 32u, 128u, 16u, 64u, 0x002A9C34u, 0x002A9C3Cu, 0x002A9C44u, 0x002A9C60u, 0x002A9C70u, 0x002A9C7Cu, 0x002A9C88u, 0x002A9C90u, 0x002A9C98u, 0x002A9CA4u, 0x002A9CBCu, 0x002A9CD4u, 0x002A9CE0u, 0x002A9D08u, 0x002A9D10u>;
constexpr auto func_002AA020 = input_bit_by_query<16u, 64u, 128u, 32u, 64u, 16u, 0x002AA0B4u, 0x002AA0BCu, 0x002AA0C4u, 0x002AA0E0u, 0x002AA0F0u, 0x002AA0FCu, 0x002AA108u, 0x002AA110u, 0x002AA118u, 0x002AA124u, 0x002AA13Cu, 0x002AA154u, 0x002AA160u, 0x002AA188u, 0x002AA190u>;
constexpr auto func_002AA250 = input_bit_by_query<128u, 32u, 64u, 16u, 32u, 128u, 0x002AA2E4u, 0x002AA2ECu, 0x002AA2F4u, 0x002AA310u, 0x002AA320u, 0x002AA32Cu, 0x002AA338u, 0x002AA340u, 0x002AA348u, 0x002AA354u, 0x002AA36Cu, 0x002AA384u, 0x002AA390u, 0x002AA3B8u, 0x002AA3C0u>;
constexpr auto func_002AA480 = input_bit_by_query<32u, 128u, 16u, 64u, 128u, 32u, 0x002AA514u, 0x002AA51Cu, 0x002AA524u, 0x002AA540u, 0x002AA550u, 0x002AA55Cu, 0x002AA568u, 0x002AA570u, 0x002AA578u, 0x002AA584u, 0x002AA59Cu, 0x002AA5B4u, 0x002AA5C0u, 0x002AA5E8u, 0x002AA5F0u>;

// FUN_002AAF50, FUN_002AB270, FUN_002AB590 y FUN_002AB8B0: mismo cuerpo, cambian el offset de la tabla (Offset) y los
// retornos. Lee la media de la entrada a0 (16 bits) de la tabla 0x00510000 + Offset, paso 24. Por cada bit puesto
// (15, 12, 14, 13, 10, 8, 11 y 9, en ese orden) llama a 00135C90 y se queda con el maximo entre el acumulado (que empieza
// en 0) y un campo de su bloque a0 * 336. Devuelve ese maximo convertido a entero y recortado a 16 bits. El byte
// combate::control_bloqueado en 0 elige la rama con la tabla; si no, el maximo es 0.
template <std::uint32_t Offset, std::uint32_t Loop0, std::uint32_t Loop1, std::uint32_t Loop2, std::uint32_t Loop3,
          std::uint32_t Loop4, std::uint32_t Loop5, std::uint32_t Loop6, std::uint32_t Loop7, std::uint32_t Back0,
          std::uint32_t Back1, std::uint32_t Back2, std::uint32_t Back3, std::uint32_t Back4, std::uint32_t Back5,
          std::uint32_t Back6, std::uint32_t Back7>
Task max_field_by_table_bits(Guest &g) {
    Cpu &c = *g.c;
    set32(c.r[v0], g.read32(c.r[gp].w[0] - 28968u));
    std::uint32_t best = 0u;
    c.r[v0].d[0] = g.read8(c.r[v0].w[0] + combate::control_bloqueado);
    g.cycles(10);
    // fp20 -> entero sin signo (cvt_w_s con la correccion de 2^31) y recorte a 16 bits.
    const auto convert = [&] {
        c.r[v0].sd[0] = 0x4F000000;
        c.f[0] = c.r[v0].w[0];
        fpu_compare(c, fp::key(c.f[0]) <= fp::key(best));
        g.cycles(6);
        if ((c.fcr31 & kFpuCondition) == 0) {
            c.f[0] = fp::cvt_w_s(best);
            set32(c.r[v0], c.f[0]);
            g.cycles(4);
            c.r[v0].d[0] = c.r[v0].d[0] & 65535u;
        } else {
            c.f[0] = fp::ee::sub(c.fcr31, best, c.f[0]);
            c.r[v1].sd[0] = static_cast<std::int32_t>(0x80000000u);
            c.f[0] = fp::cvt_w_s(c.f[0]);
            set32(c.r[v0], c.f[0]);
            c.r[v0].d[0] = c.r[v0].d[0] | c.r[v1].d[0];
            c.r[v0].d[0] = c.r[v0].d[0] & 65535u;
            g.cycles(7);
        }
        g.cycles(2);
    };
    if (c.r[v0].d[0] != 0u) {
        convert();
        g.cycles(1);
        g.cycles(5);
        co_return c.r[v0].d[0];
    }
    const std::uint32_t index = static_cast<std::uint32_t>(c.r[a0].d[0] & 65535u);
    c.r[v0].sd[0] = 0x00510000;
    set32(c.r[v1], index << 1);
    set32(c.r[v0], c.r[v0].w[0] + Offset);
    set32(c.r[v1], c.r[v1].w[0] + index);
    set32(c.r[v1], c.r[v1].w[0] << 3);
    set32(c.r[v0], c.r[v0].w[0] + c.r[v1].w[0]);
    const std::uint64_t flags = g.read16(c.r[v0].w[0]);
    c.r[v0].d[0] = flags & 32768u;
    g.cycles(11);
    // v0 = base de lo que devolvio 00135C90 + index * 336.
    const auto address = [&] {
        set32(c.r[v1], index << 3);
        set32(c.r[a0], c.r[v1].w[0] - index);
        set32(c.r[v1], c.r[a0].w[0] << 2);
        set32(c.r[v1], c.r[v1].w[0] - c.r[a0].w[0]);
        set32(c.r[v1], c.r[v1].w[0] << 4);
        set32(c.r[v0], c.r[v0].w[0] + c.r[v1].w[0]);
    };
    if (c.r[v0].d[0] != 0u) {
        g.cycles(2);
        co_await g.invoke(0x00135C90u, Back0);
        address();
        const std::uint32_t value = g.read32(c.r[v0].w[0] + 260u);
        c.f[0] = best;
        fpu_compare(c, fp::key(c.f[0]) < fp::key(value));
        g.cycles(11);
        if (c.fcr31 & kFpuCondition) {
            g.cycles(2);
            best = value;
        }
        co_await g.loop(Loop0);
    }
    c.r[v0].d[0] = flags & 4096u;
    g.cycles(3);
    if (c.r[v0].d[0] != 0u) {
        g.cycles(2);
        co_await g.invoke(0x00135C90u, Back1);
        address();
        c.f[0] = g.read32(c.r[v0].w[0] + 252u);
        fpu_compare(c, fp::key(best) < fp::key(c.f[0]));
        g.cycles(10);
        if (c.fcr31 & kFpuCondition) {
            g.cycles(2);
            best = c.f[0];
        }
        co_await g.loop(Loop1);
    }
    c.r[v0].d[0] = flags & 16384u;
    g.cycles(3);
    if (c.r[v0].d[0] != 0u) {
        g.cycles(2);
        co_await g.invoke(0x00135C90u, Back2);
        address();
        c.f[0] = g.read32(c.r[v0].w[0] + 256u);
        fpu_compare(c, fp::key(best) < fp::key(c.f[0]));
        g.cycles(10);
        if (c.fcr31 & kFpuCondition) {
            g.cycles(2);
            best = c.f[0];
        }
        co_await g.loop(Loop2);
    }
    c.r[v0].d[0] = flags & 8192u;
    g.cycles(3);
    if (c.r[v0].d[0] != 0u) {
        g.cycles(2);
        co_await g.invoke(0x00135C90u, Back3);
        address();
        c.f[0] = g.read32(c.r[v0].w[0] + 264u);
        fpu_compare(c, fp::key(best) < fp::key(c.f[0]));
        g.cycles(10);
        if (c.fcr31 & kFpuCondition) {
            g.cycles(2);
            best = c.f[0];
        }
        co_await g.loop(Loop3);
    }
    c.r[v0].d[0] = flags & 1024u;
    g.cycles(3);
    if (c.r[v0].d[0] != 0u) {
        g.cycles(2);
        co_await g.invoke(0x00135C90u, Back4);
        address();
        c.f[0] = g.read32(c.r[v0].w[0] + 268u);
        fpu_compare(c, fp::key(best) < fp::key(c.f[0]));
        g.cycles(10);
        if (c.fcr31 & kFpuCondition) {
            g.cycles(2);
            best = c.f[0];
        }
        co_await g.loop(Loop4);
    }
    c.r[v0].d[0] = flags & 256u;
    g.cycles(3);
    if (c.r[v0].d[0] != 0u) {
        g.cycles(2);
        co_await g.invoke(0x00135C90u, Back5);
        address();
        c.f[0] = g.read32(c.r[v0].w[0] + 272u);
        fpu_compare(c, fp::key(best) < fp::key(c.f[0]));
        g.cycles(10);
        if (c.fcr31 & kFpuCondition) {
            g.cycles(2);
            best = c.f[0];
        }
        co_await g.loop(Loop5);
    }
    c.r[v0].d[0] = flags & 2048u;
    g.cycles(3);
    if (c.r[v0].d[0] != 0u) {
        g.cycles(2);
        co_await g.invoke(0x00135C90u, Back6);
        address();
        c.f[0] = g.read32(c.r[v0].w[0] + 276u);
        fpu_compare(c, fp::key(best) < fp::key(c.f[0]));
        g.cycles(10);
        if (c.fcr31 & kFpuCondition) {
            g.cycles(2);
            best = c.f[0];
        }
        co_await g.loop(Loop6);
    }
    c.r[v0].d[0] = flags & 512u;
    g.cycles(3);
    if (c.r[v0].d[0] != 0u) {
        g.cycles(2);
        co_await g.invoke(0x00135C90u, Back7);
        address();
        c.f[0] = g.read32(c.r[v0].w[0] + 280u);
        fpu_compare(c, fp::key(best) < fp::key(c.f[0]));
        g.cycles(10);
        if (c.fcr31 & kFpuCondition) {
            g.cycles(2);
            best = c.f[0];
        }
        co_await g.loop(Loop7);
    }
    convert();
    g.cycles(5);
    co_return c.r[v0].d[0];
}
constexpr auto func_002AAF50 = max_field_by_table_bits<11918u, 0x002AAFA4u, 0x002AAFB0u, 0x002AAFBCu, 0x002AAFC8u, 0x002AAFD4u, 0x002AAFE0u, 0x002AAFECu, 0x002AAFF8u, 0x002AB098u, 0x002AB0D4u, 0x002AB10Cu, 0x002AB144u, 0x002AB17Cu, 0x002AB1B4u, 0x002AB1ECu, 0x002AB224u>;
constexpr auto func_002AB270 = max_field_by_table_bits<11908u, 0x002AB2C4u, 0x002AB2D0u, 0x002AB2DCu, 0x002AB2E8u, 0x002AB2F4u, 0x002AB300u, 0x002AB30Cu, 0x002AB318u, 0x002AB3B8u, 0x002AB3F4u, 0x002AB42Cu, 0x002AB464u, 0x002AB49Cu, 0x002AB4D4u, 0x002AB50Cu, 0x002AB544u>;
constexpr auto func_002AB590 = max_field_by_table_bits<11906u, 0x002AB5E4u, 0x002AB5F0u, 0x002AB5FCu, 0x002AB608u, 0x002AB614u, 0x002AB620u, 0x002AB62Cu, 0x002AB638u, 0x002AB6D8u, 0x002AB714u, 0x002AB74Cu, 0x002AB784u, 0x002AB7BCu, 0x002AB7F4u, 0x002AB82Cu, 0x002AB864u>;
constexpr auto func_002AB8B0 = max_field_by_table_bits<11912u, 0x002AB904u, 0x002AB910u, 0x002AB91Cu, 0x002AB928u, 0x002AB934u, 0x002AB940u, 0x002AB94Cu, 0x002AB958u, 0x002AB9F8u, 0x002ABA34u, 0x002ABA6Cu, 0x002ABAA4u, 0x002ABADCu, 0x002ABB14u, 0x002ABB4Cu, 0x002ABB84u>;

// FUN_0028CA20 (self en a0, otro en a1): pregunta un modo (lo16) a cada objeto por el metodo +16 de su tabla (+336) y
// segun el par llama a una de ocho funciones con (self, otro); devuelve el byte bajo de esa llamada, o 0 si no llama.
// Si el primer modo de self es 0 y el de otro tambien, llama a 0016AE70 sin mas.
Task func_0028CA20(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint64_t other = c.r[a1].d[0];
    std::uint64_t result = 0u;
    set32(c.r[t9], g.read32(static_cast<std::uint32_t>(self) + 336u));
    set32(c.r[t9], g.read32(c.r[t9].w[0] + 16u));
    g.cycles(10);
    co_await g.invoke(c.r[t9].w[0], 0x0028CA48u);
    c.r[v0].d[0] &= 65535u;
    g.cycles(3);
    if (c.r[v0].d[0] == 0u) {
        set32(c.r[t9], g.read32(static_cast<std::uint32_t>(other) + 336u));
        set32(c.r[t9], g.read32(c.r[t9].w[0] + 16u));
        g.cycles(4);
        c.r[a0].d[0] = other;
        co_await g.invoke(c.r[t9].w[0], 0x0028CC00u);
        c.r[v0].d[0] &= 65535u;
        g.cycles(3);
        if (c.r[v0].d[0] == 0u) {
            c.r[a0].d[0] = self;
            g.cycles(3);
            c.r[a1].d[0] = other;
            co_await g.invoke(0x0016AE70u, 0x0028CC18u);
            g.cycles(1);
            g.cycles(5);
            co_return c.r[v0].d[0];
        }
        co_await g.loop(0x0028CA54u);
    }
    set32(c.r[t9], g.read32(static_cast<std::uint32_t>(self) + 336u));
    c.r[a0].d[0] = self;
    set32(c.r[t9], g.read32(c.r[t9].w[0] + 16u));
    g.cycles(5);
    co_await g.invoke(c.r[t9].w[0], 0x0028CA68u);
    c.r[v1].d[0] = c.r[v0].d[0] & 65535u;
    set32(c.r[v0], 2u);
    g.cycles(4);
    // modo de self: 2, 1, 0; para cada uno, el modo de otro elige la funcion (target 0 = ninguna).
    std::uint32_t mode_return = 0u;
    std::uint32_t target2 = 0u, target1 = 0u, target0 = 0u, return2 = 0u, return1 = 0u, return0 = 0u;
    std::uint32_t after1 = 2u;
    if (c.r[v1].d[0] != c.r[v0].d[0]) {
        set32(c.r[v0], 1u);
        g.cycles(3);
        if (c.r[v1].d[0] != c.r[v0].d[0]) {
            g.cycles(2);
            if (c.r[v1].d[0] != 0u) {
                g.cycles(2);
                c.r[v0].d[0] = result;
                g.cycles(2);
                g.cycles(5);
                co_return c.r[v0].d[0];
            }
            mode_return = 0x0028CAA4u;
            target2 = 0x0028C090u, return2 = 0x0028CB04u;
            target1 = 0x0028C910u, return1 = 0x0028CAF0u;
            target0 = 0x0016AE70u, return0 = 0x0028CADCu;
        } else {
            mode_return = 0x0028CB1Cu;
            target2 = 0x0028C2B0u, return2 = 0x0028CB7Cu;
            target1 = 0x0028C660u, return1 = 0x0028CB68u;
            target0 = 0x0028C7E0u, return0 = 0x0028CB54u;
        }
    } else {
        mode_return = 0x0028CB94u;
        target1 = 0x0028C250u, return1 = 0x0028CBE0u;
        target0 = 0x0028C030u, return0 = 0x0028CBCCu;
        after1 = 1u;
    }
    set32(c.r[t9], g.read32(static_cast<std::uint32_t>(other) + 336u));
    set32(c.r[t9], g.read32(c.r[t9].w[0] + 16u));
    g.cycles(4);
    c.r[a0].d[0] = other;
    co_await g.invoke(c.r[t9].w[0], mode_return);
    c.r[v1].d[0] = c.r[v0].d[0] & 65535u;
    set32(c.r[v0], 2u);
    g.cycles(4);
    std::uint32_t target = target2, back = return2, after = 2u;
    if (c.r[v1].d[0] != c.r[v0].d[0]) {
        set32(c.r[v0], 1u);
        g.cycles(3);
        if (c.r[v1].d[0] != c.r[v0].d[0]) {
            g.cycles(2);
            target = target0, back = return0;
            if (c.r[v1].d[0] != 0u) {
                g.cycles(2);
                target = 0u;
            }
        } else {
            target = target1, back = return1, after = after1;
        }
    }
    if (target != 0u) {
        c.r[a0].d[0] = self;
        g.cycles(3);
        c.r[a1].d[0] = other;
        co_await g.invoke(target, back);
        g.cycles(after);
        result = c.r[v0].d[0] & 255u;
    }
    c.r[v0].d[0] = result;
    g.cycles(1);
    g.cycles(2);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_002B3380: espera (003385A0 sobre sp+32) mientras la media leida no sea 0xFFFF y despues encadena consultas y
// llamadas sobre el indice +76 de a0 y el objeto que devuelve 002B15F0.
Task func_002B3380(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t frame = c.r[sp].w[0];
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = static_cast<std::uint32_t>(self);
    g.cycles(6);
    c.r[a0].d[0] = g.read16(c.r[a0].w[0] + 76u);
    co_await g.invoke(0x002AC340u, 0x002B3398u);
    bool again = false;
    do {
        g.cycles(2);
        c.r[a0].d[0] = self;
        co_await g.invoke(0x002B15F0u, 0x002B33A0u);
        c.f[12] = 0u;
        set32(c.r[a1], c.r[v0].w[0] + 44u);
        g.cycles(4);
        set32(c.r[a0], frame + 32u);
        co_await g.invoke(0x003385A0u, 0x002B33B0u);
        c.r[v0].d[0] = g.read16(frame + 32u);
        c.r[v0].d[0] ^= 65535u;
        c.r[v0].d[0] = c.r[v0].d[0] != 0u ? 1u : 0u;
        g.cycles(5);
        again = c.r[v0].d[0] != 0u;
        if (again)
            co_await g.loop(0x002B3398u);
    } while (again);
    g.cycles(2);
    co_await g.invoke(0x00135C90u, 0x002B33CCu);
    c.r[a1].sd[0] = static_cast<std::int16_t>(g.read16(object + 76u));
    g.cycles(3);
    c.r[a0].d[0] = c.r[v0].d[0];
    co_await g.invoke(0x0013B180u, 0x002B33D8u);
    c.r[a1].d[0] = c.r[v0].d[0];
    g.cycles(3);
    set32(c.r[a0], object + 80u);
    co_await g.invoke(0x0028FBF0u, 0x002B33E4u);
    g.cycles(2);
    c.r[a0].d[0] = self;
    co_await g.invoke(0x002B15F0u, 0x002B33ECu);
    set32(c.r[v0], g.read32(c.r[v0].w[0] + 96u));
    g.cycles(3);
    if (c.r[v0].d[0] != 0u) {
        g.cycles(2);
        c.r[a0].d[0] = g.read16(object + 76u);
        co_await g.invoke(0x002AAE50u, 0x002B3400u);
        g.cycles(2);
        if (c.r[v0].d[0] != 0u) {
            g.cycles(2);
            c.r[a0].d[0] = self;
            co_await g.invoke(0x002B15F0u, 0x002B3410u);
            g.cycles(2);
            c.r[a0].d[0] = c.r[v0].d[0];
            co_await g.invoke(0x002B0A90u, 0x002B3418u);
        }
    }
    g.cycles(2);
    c.r[a0].d[0] = g.read16(object + 76u);
    co_await g.invoke(0x002AAED0u, 0x002B3420u);
    g.cycles(2);
    if (c.r[v0].d[0] != 0u) {
        g.cycles(2);
        c.r[a0].d[0] = self;
        co_await g.invoke(0x002B15F0u, 0x002B34ECu);
        g.cycles(2);
        c.r[a0].d[0] = c.r[v0].d[0];
        co_await g.invoke(0x0029F140u, 0x002B34F4u);
        g.cycles(2);
        c.r[v0].d[0] = g.read8(object + 65u);
        co_await g.loop(0x002B342Cu);
    } else {
        c.r[v0].d[0] = g.read8(object + 65u);
        g.cycles(1);
    }
    g.cycles(2);
    if (c.r[v0].d[0] == 0u) {
        g.cycles(2);
        c.r[a0].d[0] = self;
        co_await g.invoke(0x002B15F0u, 0x002B343Cu);
        c.r[v0].d[0] = g.read8(c.r[v0].w[0] + 16928u);
        g.cycles(3);
        bool check = false;
        if (c.r[v0].d[0] != 0u) {
            g.cycles(2);
            c.r[a0].d[0] = g.read16(object + 76u);
            co_await g.invoke(0x002ABF40u, 0x002B3450u);
            c.r[v0].d[0] &= 255u;
            g.cycles(3);
            check = c.r[v0].d[0] == 0u;
        }
        if (check) {
            g.cycles(2);
            c.r[a0].d[0] = g.read16(object + 76u);
            co_await g.invoke(0x002AC2C0u, 0x002B3464u);
            g.cycles(2);
            if (c.r[v0].d[0] == 0u) {
                g.cycles(2);
                c.r[a0].d[0] = g.read16(object + 76u);
                co_await g.invoke(0x002AC240u, 0x002B3474u);
                g.cycles(2);
                check = c.r[v0].d[0] != 0u;
            }
        }
        if (check) {
            g.cycles(2);
            c.r[a0].d[0] = g.read16(object + 76u);
            co_await g.invoke(0x002AC040u, 0x002B3484u);
            g.cycles(2);
            if (c.r[v0].d[0] != 0u) {
                g.cycles(2);
                c.r[a0].d[0] = g.read16(object + 76u);
                co_await g.invoke(0x002ABFC0u, 0x002B3494u);
                g.cycles(2);
                if (c.r[v0].d[0] != 0u) {
                    g.cycles(2);
                    c.r[a0].d[0] = self;
                    co_await g.invoke(0x002B15F0u, 0x002B34A4u);
                    c.r[a0].d[0] = c.r[v0].d[0];
                    g.cycles(3);
                    c.r[a1].d[0] = 0u;
                    co_await g.invoke(0x00294800u, 0x002B34B0u);
                }
            }
        }
    }
    g.cycles(2);
    c.r[a0].d[0] = self;
    co_await g.invoke(0x002B0F20u, 0x002B34B8u);
    g.cycles(2);
    c.r[a0].d[0] = self;
    co_await g.invoke(0x002B15F0u, 0x002B34C0u);
    g.cycles(2);
    c.r[a0].d[0] = c.r[v0].d[0];
    co_await g.invoke(0x00296EF0u, 0x002B34C8u);
    g.cycles(2);
    bool reload = true;
    if (c.r[v0].d[0] != 0u) {
        g.cycles(2);
        c.r[a0].d[0] = self;
        co_await g.invoke(0x002B2CE0u, 0x002B3504u);
        c.r[v1].d[0] = c.r[v0].d[0] & 255u;
        g.cycles(3);
        if (c.r[v1].d[0] != 0u) {
            co_await g.loop(0x002B34D0u);
        } else {
            c.r[a0].d[0] = self;
            g.cycles(3);
            set32(c.r[a1], 1u);
            co_await g.invoke(0x002B2AB0u, 0x002B351Cu);
            g.cycles(2);
            c.r[v1].d[0] = g.read8(object + 65u);
            co_await g.loop(0x002B34D4u);
            reload = false;
        }
    }
    if (reload) {
        c.r[v1].d[0] = g.read8(object + 65u);
        g.cycles(1);
    }
    g.cycles(2);
    if (c.r[v1].d[0] != 0u) {
        g.cycles(2);
        g.cycles(3);
        co_return c.r[v0].d[0];
    }
    g.cycles(2);
    c.r[a0].d[0] = self;
    co_await g.invoke(0x002B15F0u, 0x002B352Cu);
    c.r[a0].d[0] = g.read16(c.r[v0].w[0] + 1078u);
    c.r[v1].d[0] = c.r[a0].sd[0] < 29 ? 1u : 0u;
    g.cycles(4);
    if (c.r[v1].d[0] != 0u) {
        g.cycles(2);
        c.r[v1].d[0] = 0u;
        co_await g.loop(0x002B3554u);
    } else {
        const bool middle = c.r[a0].sd[0] < 38;
        g.cycles(3);
        if (middle) {
            g.cycles(2);
            c.r[v1].d[0] = 1u;
        } else {
            c.r[v1].d[0] = 2u;
            g.cycles(1);
        }
    }
    c.r[v1].d[0] &= 65535u;
    g.cycles(3);
    if (c.r[v1].d[0] == 0u) {
        g.cycles(2);
        c.r[a0].d[0] = self;
        co_await g.invoke(0x002B15F0u, 0x002B3568u);
        c.r[a0].d[0] = g.read16(object + 76u);
        g.cycles(3);
        const std::uint32_t found = c.r[v0].w[0];
        co_await g.invoke(0x002AB8B0u, 0x002B3574u);
        set32(c.r[a0], found + 17744u);
        g.cycles(3);
        c.r[a1].d[0] = c.r[v0].d[0] != 0u ? 1u : 0u;
        co_await g.invoke(0x00292F80u, 0x002B3580u);
        g.cycles(2);
        co_await g.loop(0x002B34DCu);
        g.cycles(2);
    } else {
        g.cycles(1);
    }
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_002B2EB0: prueba cuatro consultas de entrada (002AA020, 002A9BA0, 002AA480, 002AA250) con el dato que sale del
// indice +76 de a0; la primera que responde llama a su funcion si la media +16818 no vale ya la constante de gp. Sin
// ninguna, con esa media distinta de gp-30300 y de 273 llama a 0029DE50 con 4.0. Devuelve 1 si llamo a alguna.
Task func_002B2EB0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = static_cast<std::uint32_t>(self);
    struct Step {
        std::uint32_t expected, query, action, r[7];
    };
    static constexpr Step kSteps[4] = {
        {30316u, 0x002AA020u, 0x0029D4D0u,
         {0x002B2ED8u, 0x002B2EE0u, 0x002B2EF0u, 0x002B2EFCu, 0x002B2F0Cu, 0x002B2F24u, 0x002B2F2Cu}},
        {30312u, 0x002A9BA0u, 0x0029D420u,
         {0x002B2F40u, 0x002B2F48u, 0x002B2F58u, 0x002B2F64u, 0x002B2F74u, 0x002B2F8Cu, 0x002B2F94u}},
        {30308u, 0x002AA480u, 0x0029D630u,
         {0x002B2FA8u, 0x002B2FB0u, 0x002B2FC0u, 0x002B2FCCu, 0x002B2FDCu, 0x002B2FF4u, 0x002B2FFCu}},
        {30304u, 0x002AA250u, 0x0029D580u,
         {0x002B3010u, 0x002B3018u, 0x002B3028u, 0x002B3034u, 0x002B3044u, 0x002B305Cu, 0x002B3064u}},
    };
    std::uint64_t done = 0u;
    bool answered = false;
    for (int i = 0; i < 4 && !answered; ++i) {
        const Step &s = kSteps[i];
        const std::uint64_t index = g.read16(object + 76u);
        g.cycles(i == 0 ? 10 : 3);
        c.r[a0].d[0] = self;
        co_await g.invoke(0x002B15F0u, s.r[0]);
        g.cycles(2);
        const std::uint64_t found = c.r[v0].d[0];
        co_await g.invoke(0x00135C90u, s.r[1]);
        c.r[a1].d[0] = index << 48;
        c.r[a0].d[0] = c.r[v0].d[0];
        g.cycles(4);
        c.r[a1].d[0] = static_cast<std::uint64_t>(c.r[a1].sd[0] >> 48);
        co_await g.invoke(0x0013B1E0u, s.r[2]);
        c.r[a0].d[0] = found;
        g.cycles(3);
        c.r[a1].d[0] = c.r[v0].d[0];
        co_await g.invoke(s.query, s.r[3]);
        g.cycles(2);
        answered = c.r[v0].d[0] != 0u;
        if (!answered)
            continue;
        g.cycles(2);
        c.r[a0].d[0] = self;
        co_await g.invoke(0x002B15F0u, s.r[4]);
        c.r[v0].d[0] = g.read16(c.r[v0].w[0] + 16818u);
        c.r[v1].d[0] = g.read16(c.r[gp].w[0] - s.expected);
        g.cycles(4);
        if (c.r[v1].d[0] != c.r[v0].d[0]) {
            g.cycles(2);
            c.r[a0].d[0] = self;
            co_await g.invoke(0x002B15F0u, s.r[5]);
            g.cycles(2);
            c.r[a0].d[0] = c.r[v0].d[0];
            co_await g.invoke(s.action, s.r[6]);
            g.cycles(2);
            done = 1u;
        }
    }
    if (!answered) {
        g.cycles(2);
        c.r[a0].d[0] = self;
        co_await g.invoke(0x002B15F0u, 0x002B3074u);
        c.r[v0].d[0] = g.read16(c.r[v0].w[0] + 16818u);
        c.r[v1].d[0] = g.read16(c.r[gp].w[0] - 30300u);
        g.cycles(4);
        if (c.r[v1].d[0] != c.r[v0].d[0]) {
            g.cycles(2);
            c.r[a0].d[0] = self;
            co_await g.invoke(0x002B15F0u, 0x002B308Cu);
            c.r[v1].d[0] = g.read16(c.r[v0].w[0] + 16818u);
            set32(c.r[v0], 273u);
            g.cycles(4);
            if (c.r[v1].d[0] != c.r[v0].d[0]) {
                g.cycles(2);
                c.r[a0].d[0] = self;
                co_await g.invoke(0x002B15F0u, 0x002B30A4u);
                c.r[a0].d[0] = c.r[v0].d[0];
                c.r[v0].sd[0] = 0x40800000;
                c.f[12] = c.r[v0].w[0];
                g.cycles(5);
                c.r[a1].d[0] = 0u;
                co_await g.invoke(0x0029DE50u, 0x002B30B8u);
                done = 1u;
                g.cycles(1);
            }
        }
    }
    c.r[v0].d[0] = done;
    g.cycles(8);
    co_return c.r[v0].d[0];
}

// FUN_002B2AB0 (a0 = objeto, a1 = bandera): con el byte +65 en 0 y la media +8 del registro 24*(media +76) de la tabla
// 00512E80 distinta de 0, intenta por turnos hasta tres llamadas (con 002A9910) y devuelve 1 si 00295510 (sonidos 2051,
// 2050, 2052 o 2053) devuelve un byte bajo distinto de 0; las pruebas siguientes se saltan cuando ya hay resultado.
Task func_002B2AB0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = static_cast<std::uint32_t>(self);
    const std::uint64_t flag = c.r[a1].d[0];
    std::uint64_t range = 0u, result = 0u;
    // v0 = direccion del registro de 24 bytes de la tabla para el indice dado.
    const auto entry = [&](std::uint64_t index) {
        c.r[v0].sd[0] = 0x00510000;
        set32(c.r[v0], c.r[v0].w[0] + 11904u);
        set32(c.r[v1], static_cast<std::uint32_t>(index) << 1);
        set32(c.r[v1], c.r[v1].w[0] + static_cast<std::uint32_t>(index));
        set32(c.r[v1], c.r[v1].w[0] << 3);
        set32(c.r[v0], c.r[v0].w[0] + c.r[v1].w[0]);
    };
    c.r[v0].d[0] = g.read8(c.r[a0].w[0] + 65u);
    g.cycles(13);
    if (c.r[v0].d[0] == 0u) {
        c.r[a0].d[0] = g.read16(object + 76u);
        entry(c.r[a0].d[0]);
        range = g.read16(c.r[v0].w[0] + 8u);
        g.cycles(10);
    }
    if (range == 0u) {
        g.cycles(2);
        c.r[v0].d[0] = 0u;
        g.cycles(9);
        co_return c.r[v0].d[0];
    }
    g.cycles(2);
    co_await g.invoke(0x002ABBD0u, 0x002B2B24u);
    c.r[v1].d[0] = c.r[v0].d[0] & 65535u;
    c.r[v0].sd[0] = 0x00470000;
    c.r[v0].d[0] = g.read16(c.r[v0].w[0] + 40u);
    const bool near = c.r[v0].sd[0] < c.r[v1].sd[0];
    g.cycles(6);
    if (near) {
        c.r[a0].d[0] = self;
        g.cycles(3);
        co_await g.invoke(0x002B15F0u, 0x002B2C44u);
        c.r[a1].d[0] = 2051u;
        c.r[a0].d[0] = c.r[v0].d[0];
        g.cycles(4);
        co_await g.invoke(0x00295510u, 0x002B2C54u);
        g.cycles(2);
        result = c.r[v0].d[0] & 255u;
        co_await g.loop(0x002B2B3Cu);
    }
    c.r[v0].d[0] = result & 255u;
    g.cycles(3);
    if (c.r[v0].d[0] == 0u) {
        const std::uint64_t index = g.read16(object + 76u);
        entry(index);
        const std::uint64_t other = g.read16(c.r[v0].w[0] + 6u);
        g.cycles(10);
        if (other != 0u) {
            g.cycles(2);
            c.r[a0].d[0] = self;
            co_await g.invoke(0x002B15F0u, 0x002B2B78u);
            c.r[a1].d[0] = index;
            c.r[a3].d[0] = other;
            c.r[a0].d[0] = c.r[v0].d[0];
            c.r[a2].d[0] = 0u;
            c.r[t0].d[0] = range;
            c.r[t1].d[0] = 0u;
            g.cycles(8);
            c.r[t2].d[0] = 0u;
            co_await g.invoke(0x002A9910u, 0x002B2B98u);
            g.cycles(2);
            if (c.r[v0].d[0] != 0u) {
                c.r[a0].d[0] = self;
                g.cycles(3);
                co_await g.invoke(0x002B15F0u, 0x002B2BACu);
                c.r[a1].d[0] = 2050u;
                c.r[a0].d[0] = c.r[v0].d[0];
                g.cycles(4);
                co_await g.invoke(0x00295510u, 0x002B2BBCu);
                result = c.r[v0].d[0] & 255u;
                g.cycles(1);
            }
        }
    }
    c.r[v0].d[0] = result & 255u;
    g.cycles(3);
    if (c.r[v0].d[0] == 0u) {
        g.cycles(2);
        c.r[a0].d[0] = self;
        co_await g.invoke(0x002B15F0u, 0x002B2C64u);
        c.r[a1].d[0] = g.read16(object + 76u);
        c.r[a0].d[0] = c.r[v0].d[0];
        set32(c.r[a2], 1u);
        c.r[a3].d[0] = 0u;
        c.r[t0].d[0] = range;
        c.r[t1].d[0] = 0u;
        g.cycles(8);
        c.r[t2].d[0] = 0u;
        co_await g.invoke(0x002A9910u, 0x002B2C84u);
        g.cycles(2);
        if (c.r[v0].d[0] != 0u) {
            c.r[a0].d[0] = self;
            g.cycles(3);
            co_await g.invoke(0x002B15F0u, 0x002B2C98u);
            c.r[a1].d[0] = 2052u;
            c.r[a0].d[0] = c.r[v0].d[0];
            g.cycles(4);
            co_await g.invoke(0x00295510u, 0x002B2CA8u);
            g.cycles(2);
            result = c.r[v0].d[0] & 255u;
        }
        co_await g.loop(0x002B2BCCu);
    }
    g.cycles(2);
    if (flag != 0u) {
        c.r[v0].d[0] = result & 255u;
        g.cycles(3);
        if (c.r[v0].d[0] == 0u) {
            g.cycles(2);
            c.r[a0].d[0] = self;
            co_await g.invoke(0x002B15F0u, 0x002B2BE8u);
            c.r[a1].d[0] = g.read16(object + 76u);
            c.r[t0].d[0] = range;
            c.r[a0].d[0] = c.r[v0].d[0];
            c.r[a2].d[0] = 0u;
            c.r[a3].d[0] = 0u;
            c.r[t1].d[0] = 0u;
            g.cycles(8);
            c.r[t2].d[0] = 0u;
            co_await g.invoke(0x002A9910u, 0x002B2C08u);
            g.cycles(2);
            if (c.r[v0].d[0] != 0u) {
                c.r[a0].d[0] = self;
                g.cycles(3);
                co_await g.invoke(0x002B15F0u, 0x002B2C1Cu);
                c.r[a1].d[0] = 2053u;
                c.r[a0].d[0] = c.r[v0].d[0];
                g.cycles(4);
                co_await g.invoke(0x00295510u, 0x002B2C2Cu);
                result = c.r[v0].d[0] & 255u;
                g.cycles(1);
            }
        }
    }
    g.cycles(2);
    c.r[v0].d[0] = result;
    g.cycles(9);
    co_return c.r[v0].d[0];
}

// FUN_002B49A0 (objeto en a0): deja +92 en el minimo entre 1.0 y +88, limpia +96..+120 y 18 entradas de 8 bytes desde
// +124, pone 1.0 en +268..+280 y 0 en +284..+296, y llama a 002B4D00. Escribe 0.1 en +8. Si +104 es menor que el float
// en 0x004700D8, +82 = cuantos valores de la tabla 0x004700C8 (5 halfwords) quedan sin superar a +96, contando desde el
// principio; si no, +82 = 4. +84 = +82; +86 = cuantos valores de la tabla 0x004700E0 (7) no son mayores que +104.
// Al final +304 = 0, +300 = halfword +298 y +302 = 0. Las tablas se leen como halfwords sin signo.
Task func_002B49A0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = static_cast<std::uint32_t>(self);
    c.r[v0].sd[0] = 0x3F800000;
    c.f[0] = c.r[v0].w[0];
    c.f[1] = g.read32(object + 88u);
    fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
    g.cycles(10);
    const bool below = (c.fcr31 & kFpuCondition) != 0;
    g.write32(object + 92u, c.f[1]);
    if (below) {
        g.cycles(2);
        g.write32(object + 92u, c.f[0]);
        co_await g.loop(0x002B49C8u);
    }
    g.write32(object + 96u, 0u);
    c.f[0] = 0u;
    g.write8(object + 116u, 0u);
    c.r[a0].d[0] = 0u;
    g.write16(object + 118u, 0u);
    g.write32(object + 120u, 0u);
    g.cycles(6);
    bool again;
    do {
        c.r[v1].d[0] = c.r[a0].d[0] & 65535u;
        set32(c.r[v0], c.r[a0].w[0] + 6u);
        set32(c.r[v1], c.r[v1].w[0] << 3);
        c.r[a0].d[0] = c.r[v0].d[0] & 65535u;
        set32(c.r[v1], object + c.r[v1].w[0]);
        c.r[v0].d[0] = c.r[a0].sd[0] < 18 ? 1u : 0u;
        const std::uint32_t group = c.r[v1].w[0];
        for (std::uint32_t offset = 124u; offset < 164u; offset += 8u) {
            g.write8(group + offset, 0u);
            g.write32(group + offset + 4u, 0u);
        }
        g.write8(group + 164u, 0u);
        g.cycles(19);
        again = c.r[v0].d[0] != 0u;
        g.write32(group + 168u, 0u);
        if (again)
            co_await g.loop(0x002B49E0u);
    } while (again);
    g.write32(object + 112u, c.f[0]);
    c.r[v0].sd[0] = 0x3F800000;
    g.write32(object + 268u, c.r[v0].w[0]);
    c.r[a0].d[0] = self;
    g.write32(object + 272u, c.r[v0].w[0]);
    g.write32(object + 284u, c.f[0]);
    g.write32(object + 288u, c.f[0]);
    g.write32(object + 292u, c.f[0]);
    g.write8(object + 296u, 0u);
    g.write32(object + 276u, c.r[v0].w[0]);
    g.write32(object + 280u, c.r[v0].w[0]);
    g.cycles(13);
    g.write32(object + 104u, c.f[0]);
    co_await g.invoke(0x002B4D00u, 0x002B4A60u);
    c.r[a0].sd[0] = 0x3DCC0000;
    c.r[v1].sd[0] = 0x00470000;
    c.r[a0].d[0] |= 52429u;
    g.write32(object + 8u, c.r[a0].w[0]);
    c.f[0] = g.read32(c.r[v1].w[0] + 216u);
    c.f[1] = g.read32(object + 104u);
    fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
    g.cycles(9);
    if (!(c.fcr31 & kFpuCondition)) {
        set32(c.r[v1], 4u);
        g.cycles(3);
        g.write16(object + 82u, c.r[v1].w[0]);
        co_await g.loop(0x002B4B00u);
    } else {
        c.r[a1].sd[0] = 0x00470000;
        g.write16(object + 82u, 0u);
        c.r[a2].d[0] = 0u;
        set32(c.r[a1], c.r[a1].w[0] + 200u);
        g.cycles(4);
        for (;;) {
            set32(c.r[v1], (c.r[a2].w[0] & 65535u) << 1);
            set32(c.r[v1], c.r[a1].w[0] + c.r[v1].w[0]);
            c.r[v1].d[0] = g.read16(c.r[v1].w[0]);
            g.cycles(6);
            c.f[0] = c.r[v1].w[0];
            g.cycles(3);
            c.f[1] = fp::cvt_s_w(c.f[0]);
            c.f[0] = g.read32(object + 96u);
            fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[1]));
            g.cycles(4);
            if ((c.fcr31 & kFpuCondition) == 0) {
                c.r[a0].d[0] = g.read16(object + 82u);
                set32(c.r[v1], c.r[a2].w[0] + 1u);
                c.r[a2].d[0] = c.r[v1].d[0] & 65535u;
                c.r[v1].d[0] = c.r[a2].sd[0] < 5 ? 1u : 0u;
                set32(c.r[a0], c.r[a0].w[0] + 1u);
                g.cycles(7);
                const bool more = c.r[v1].d[0] != 0u;
                g.write16(object + 82u, c.r[a0].w[0]);
                if (more) {
                    co_await g.loop(0x002B4A94u);
                    continue;
                }
            }
            break;
        }
    }
    c.r[v1].d[0] = g.read16(object + 82u);
    c.r[a2].d[0] = 0u;
    g.write16(object + 84u, c.r[v1].w[0]);
    g.write16(object + 86u, 0u);
    c.r[a1].sd[0] = 0x00470000;
    set32(c.r[a1], c.r[a1].w[0] + 224u);
    g.cycles(6);
    do {
        set32(c.r[v1], (c.r[a2].w[0] & 65535u) << 1);
        set32(c.r[v1], c.r[a1].w[0] + c.r[v1].w[0]);
        c.r[v1].d[0] = g.read16(c.r[v1].w[0]);
        g.cycles(6);
        c.f[0] = c.r[v1].w[0];
        g.cycles(3);
        c.f[1] = fp::cvt_s_w(c.f[0]);
        c.f[0] = g.read32(object + 104u);
        fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[1]));
        g.cycles(4);
        if (!(c.fcr31 & kFpuCondition)) {
            c.r[v1].d[0] = g.read16(object + 86u);
            set32(c.r[v1], c.r[v1].w[0] + 1u);
            g.cycles(4);
            g.write16(object + 86u, c.r[v1].w[0]);
            co_await g.loop(0x002B4B68u);
        }
        set32(c.r[v1], c.r[a2].w[0] + 1u);
        c.r[a2].d[0] = c.r[v1].d[0] & 65535u;
        c.r[v1].d[0] = c.r[a2].sd[0] < 7 ? 1u : 0u;
        g.cycles(5);
        again = c.r[v1].d[0] != 0u;
        if (again)
            co_await g.loop(0x002B4B18u);
    } while (again);
    g.write32(object + 304u, 0u);
    c.r[v1].d[0] = g.read16(object + 298u);
    g.write16(object + 300u, c.r[v1].w[0]);
    g.cycles(5);
    g.write16(object + 302u, 0u);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_002A96D0 (self en a0, lo16 de a1, byte a2, mascaras lo16 en a3, t0 y t1): si las tres mascaras son 0 devuelve 0.
// Pide 00135C90 y 0013B240(eso, lo16 de a1) y recorre 20 entradas (0013B500 con lo devuelto +14). Si el byte a2 no es 0,
// antes de filtrar llama a 002AA480(self, halfword +0 de la entrada): si da 0 la salta; si +16620 de self no es nulo y
// su metodo +196 (tabla +56) devuelve un objeto, con 002ACA70(objeto, 1) como indice comprueba 0013B3C0 y la salta si da
// 0. La entrada pasa si en +0, +2 y +4 tiene algun bit de cada mascara no nula; a la que pasa se le borran esos bits
// (and con el complemento). Devuelve 1 si paso alguna.
Task func_002A96D0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t frame = c.r[sp].w[0];
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint64_t first = c.r[a3].d[0];
    const std::uint64_t first_low = first & 65535u;
    const std::uint64_t second = c.r[t0].d[0];
    const std::uint64_t third = c.r[t1].d[0];
    g.cycles(18);
    g.write8(frame + 287u, c.r[a2].w[0]);
    if (first_low == 0u) {
        c.r[v0].d[0] = second & 65535u;
        g.cycles(3);
        if (c.r[v0].d[0] == 0u) {
            c.r[v0].d[0] = third & 65535u;
            g.cycles(3);
            if (c.r[v0].d[0] == 0u) {
                g.cycles(2);
                c.r[v0].d[0] = 0u;
                g.cycles(12);
                co_return c.r[v0].d[0];
            }
        }
    }
    const std::uint64_t kind = c.r[a1].d[0] & 65535u;
    g.cycles(3);
    g.write8(frame + 256u, 0u);
    co_await g.invoke(0x00135C90u, 0x002A9744u);
    c.r[a0].d[0] = c.r[v0].d[0];
    g.cycles(3);
    c.r[a1].d[0] = kind;
    co_await g.invoke(0x0013B240u, 0x002A9750u);
    st128((frame + 240u) & ~15u, c.r[v0]);
    std::uint64_t index = 0u;
    std::uint32_t entry = 0u;
    std::uint64_t dropped = 0u;
    c.r[v0].d[0] = second & 65535u;
    st128((frame + 224u) & ~15u, c.r[v0]);
    c.r[v0].d[0] = third & 65535u;
    st128((frame + 208u) & ~15u, c.r[v0]);
    c.r[v0].d[0] = ~first_low;
    st128((frame + 192u) & ~15u, c.r[v0]);
    ld128((frame + 224u) & ~15u, c.r[v0]);
    c.r[v0].d[0] = ~c.r[v0].d[0];
    st128((frame + 176u) & ~15u, c.r[v0]);
    ld128((frame + 208u) & ~15u, c.r[v0]);
    c.r[v0].d[0] = ~c.r[v0].d[0];
    st128((frame + 160u) & ~15u, c.r[v0]);
    g.cycles(14);
    bool again;
    do {
        ld128((frame + 240u) & ~15u, c.r[v0]);
        c.r[a1].d[0] = index;
        g.cycles(4);
        set32(c.r[a0], c.r[v0].w[0] + 14u);
        co_await g.invoke(0x0013B500u, 0x002A9798u);
        entry = c.r[v0].w[0];
        c.r[v0].d[0] = g.read8(frame + 287u);
        g.cycles(4);
        if (c.r[v0].d[0] != 0u) {
            c.r[a1].d[0] = g.read16(entry);
            g.cycles(3);
            c.r[a0].d[0] = self;
            co_await g.invoke(0x002AA480u, 0x002A9870u);
            c.r[v0].d[0] &= 255u;
            g.cycles(3);
            if (c.r[v0].d[0] == 0u) {
                co_await g.loop(0x002A9848u);
                goto next;
            }
            set32(c.r[a0], g.read32(static_cast<std::uint32_t>(self) + 16620u));
            g.cycles(3);
            if (c.r[a0].d[0] == 0u) {
                co_await g.loop(0x002A97A8u);
                goto filter;
            }
            set32(c.r[t9], g.read32(c.r[a0].w[0] + 56u));
            set32(c.r[t9], g.read32(c.r[t9].w[0] + 196u));
            g.cycles(4);
            co_await g.invoke(c.r[t9].w[0], 0x002A9898u);
            g.cycles(2);
            if (c.r[v0].d[0] == 0u) {
                co_await g.loop(0x002A97A8u);
                goto filter;
            }
            c.r[a0].d[0] = c.r[v0].d[0];
            g.cycles(3);
            set32(c.r[a1], 1u);
            co_await g.invoke(0x002ACA70u, 0x002A98ACu);
            g.cycles(2);
            dropped = c.r[v0].d[0] & 65535u;
            co_await g.invoke(0x00135C90u, 0x002A98B4u);
            c.r[a0].d[0] = c.r[v0].d[0];
            g.cycles(3);
            c.r[a1].d[0] = kind;
            co_await g.invoke(0x0013B260u, 0x002A98C0u);
            c.r[a1].d[0] = dropped;
            g.cycles(3);
            set32(c.r[a0], c.r[v0].w[0] + 14u);
            co_await g.invoke(0x0013B3C0u, 0x002A98CCu);
            c.r[v0].d[0] &= 255u;
            g.cycles(3);
            if (c.r[v0].d[0] == 0u) {
                co_await g.loop(0x002A9848u);
                goto next;
            }
            g.cycles(2);
            co_await g.loop(0x002A97A8u);
        }
    filter:
        g.cycles(2);
        if (first != 0u) {
            c.r[v0].d[0] = g.read16(entry);
            c.r[v0].d[0] &= first_low;
            g.cycles(4);
            if (c.r[v0].d[0] == 0u)
                goto next;
        }
        g.cycles(2);
        if (second != 0u) {
            c.r[v1].d[0] = g.read16(entry + 2u);
            ld128((frame + 224u) & ~15u, c.r[v0]);
            c.r[v0].d[0] &= c.r[v1].d[0];
            g.cycles(5);
            if (c.r[v0].d[0] == 0u)
                goto next;
            g.cycles(1);
        }
        g.cycles(2);
        if (third != 0u) {
            c.r[v1].d[0] = g.read16(entry + 4u);
            ld128((frame + 208u) & ~15u, c.r[v0]);
            c.r[v0].d[0] &= c.r[v1].d[0];
            g.cycles(5);
            if (c.r[v0].d[0] == 0u)
                goto next;
            g.cycles(1);
        }
        ld128((frame + 192u) & ~15u, c.r[v0]);
        c.r[a1].d[0] = g.read16(entry);
        c.r[a2].d[0] = c.r[v0].d[0] & 65535u;
        ld128((frame + 176u) & ~15u, c.r[v0]);
        c.r[a0].d[0] = c.r[v0].d[0] & 65535u;
        ld128((frame + 160u) & ~15u, c.r[v0]);
        c.r[v1].d[0] = c.r[v0].d[0] & 65535u;
        c.r[v0].d[0] = 1u;
        g.write8(frame + 256u, c.r[v0].w[0]);
        c.r[v0].d[0] = c.r[a1].d[0] & c.r[a2].d[0];
        g.write16(entry, c.r[v0].w[0]);
        c.r[v0].d[0] = g.read16(entry + 2u);
        c.r[v0].d[0] &= c.r[a0].d[0];
        g.write16(entry + 2u, c.r[v0].w[0]);
        c.r[v0].d[0] = g.read16(entry + 4u);
        c.r[v0].d[0] &= c.r[v1].d[0];
        g.write16(entry + 4u, c.r[v0].w[0]);
        g.cycles(18);
    next:
        set32(c.r[v0], static_cast<std::uint32_t>(index) + 1u);
        index = c.r[v0].d[0] & 65535u;
        c.r[v0].d[0] = static_cast<std::int64_t>(index) < 20 ? 1u : 0u;
        g.cycles(5);
        again = c.r[v0].d[0] != 0u;
        if (again)
            co_await g.loop(0x002A9788u);
    } while (again);
    g.cycles(2);
    c.r[v0].d[0] = g.read8(frame + 256u);
    g.cycles(12);
    co_return c.r[v0].d[0];
}

// FUN_0029AFA0 (luchador en a0): con control_bloqueado del combate llama a 0029DE50(a0, 0, 2.0 en f12) y sale. Si no,
// limpia +32..+40 y pone escala_tiempo en 1.0. Si el reloj del hud no es nulo y 001C6D00 devuelve no cero, llama a
// 0029DE50(self, 0, 3.0). Si no: con estado_vida <= 0 llama a 0029E250; escala dt segun 002B3C50 con 11, 10 y 15
// (constantes en 0x0046FEB0, 0x0046FEB8 y 0x0046FEE0), llama a 003B5050(self + 16532, 1, dt) y a 00292B50. Si este
// devuelve 0: con halfword +1736 distinto de 100 y animacion terminada llama a 002A6AA0(self, a1 = 100, 1, 0.0) y pone
// el byte +1760 en 0; si no toca_suelo y no estan los dos bytes +17218 y +17298, llama a 0029BA40.
Task fighter_update_guard_010F_0029AFA0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = static_cast<std::uint32_t>(self);
    set32(c.r[v1], g.read32(c.r[gp].w[0] - 28968u));
    c.r[v1].d[0] = g.read8(c.r[v1].w[0] + combate::control_bloqueado);
    g.cycles(10);
    if (c.r[v1].d[0] != 0u) {
        c.r[v0].sd[0] = 0x40800000;
        c.f[12] = c.r[v0].w[0];
        g.cycles(4);
        c.r[a1].d[0] = 0u;
        co_await g.invoke(0x0029DE50u, 0x0029B134u);
        g.cycles(2);
    } else {
        g.write32(object + 40u, 0u);
        c.r[v1].sd[0] = 0x3F800000;
        g.write32(object + 36u, 0u);
        bool handled = false;
        g.write8(object + 32u, 0u);
        g.write32(object + luchador::escala_tiempo, c.r[v1].w[0]);
        set32(c.r[v1], g.read32(c.r[gp].w[0] - 28968u));
        set32(c.r[v1], g.read32(c.r[v1].w[0] + combate::hud));
        g.cycles(10);
        bool wanted = false;
        if (c.r[v1].d[0] != 0u) {
            set32(c.r[a0], g.read32(c.r[v1].w[0] + hud::reloj));
            g.cycles(3);
            if (c.r[a0].d[0] != 0u) {
                g.cycles(2);
                co_await g.invoke(0x001C6D00u, 0x0029B004u);
                g.cycles(2);
                if (c.r[v0].d[0] != 0u) {
                    wanted = true;
                    g.cycles(1);
                }
            }
        }
        g.cycles(2);
        if (wanted) {
            c.r[v0].sd[0] = 0x40400000;
            c.r[a0].d[0] = self;
            c.f[12] = c.r[v0].w[0];
            g.cycles(5);
            c.r[a1].d[0] = 0u;
            co_await g.invoke(0x0029DE50u, 0x0029B150u);
            g.cycles(2);
            handled = true;
            co_await g.loop(0x0029B018u);
        }
        g.cycles(2);
        if (!handled) {
            c.f[1] = g.read32(object + luchador::estado_vida);
            c.f[0] = 0u;
            fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
            g.cycles(6);
            const bool alive = !(c.fcr31 & kFpuCondition);
            set32(c.r[v0], 1u);
            if (!alive) {
                c.r[v0].d[0] = 0u;
                g.cycles(1);
            }
            c.r[v0].d[0] &= 255u;
            g.cycles(3);
            if (c.r[v0].d[0] == 0u) {
                g.cycles(2);
                c.r[a0].d[0] = self;
                co_await g.invoke(0x0029E250u, 0x0029B050u);
            }
            std::uint32_t scaled = g.read32(object + luchador::dt);
            set32(c.r[a0], object + luchador::estado);
            set32(c.r[a1], 11u);
            g.cycles(5);
            const std::uint64_t part = word(object + 16532u);
            co_await g.invoke(0x002B3C50u, 0x0029B064u);
            g.cycles(2);
            if (c.r[v0].d[0] == 0u) {
                set32(c.r[a0], object + luchador::estado);
                g.cycles(3);
                set32(c.r[a1], 10u);
                co_await g.invoke(0x002B3C50u, 0x0029B164u);
                g.cycles(2);
                if (c.r[v0].d[0] != 0u) {
                    c.r[v0].sd[0] = 0x00470000;
                    c.f[0] = g.read32(c.r[v0].w[0] - 336u);
                    g.cycles(4);
                    scaled = fp::ee::mul(c.fcr31, scaled, c.f[0]);
                }
                co_await g.loop(0x0029B078u);
            } else {
                c.r[v0].sd[0] = 0x00470000;
                c.f[0] = g.read32(c.r[v0].w[0] - 328u);
                scaled = fp::ee::mul(c.fcr31, scaled, c.f[0]);
                g.cycles(3);
            }
            set32(c.r[a0], object + luchador::estado);
            g.cycles(3);
            set32(c.r[a1], 15u);
            co_await g.invoke(0x002B3C50u, 0x0029B084u);
            g.cycles(2);
            if (c.r[v0].d[0] != 0u) {
                c.r[v0].sd[0] = 0x00470000;
                c.f[0] = g.read32(c.r[v0].w[0] - 288u);
                scaled = fp::ee::mul(c.fcr31, scaled, c.f[0]);
                g.cycles(3);
            }
            c.r[a0].d[0] = part;
            set32(c.r[a1], 1u);
            g.cycles(4);
            c.f[12] = scaled;
            co_await g.invoke(0x003B5050u, 0x0029B0A8u);
            g.cycles(2);
            c.r[a0].d[0] = self;
            co_await g.invoke(0x00292B50u, 0x0029B0B0u);
            g.cycles(2);
            if (c.r[v0].d[0] == 0u) {
                c.r[v1].d[0] = g.read16(object + 1736u);
                set32(c.r[a1], 100u);
                g.cycles(4);
                if (c.r[v1].d[0] != c.r[a1].d[0]) {
                    c.r[v1].d[0] = g.read8(object + luchador::animacion_terminada);
                    g.cycles(3);
                    if (c.r[v1].d[0] != 0u) {
                        c.f[12] = 0u;
                        c.r[a0].d[0] = self;
                        g.cycles(4);
                        set32(c.r[a2], 1u);
                        co_await g.invoke(0x002A6AA0u, 0x0029B0E4u);
                        g.write8(object + 1760u, 0u);
                        g.cycles(1);
                    }
                }
                c.r[v1].d[0] = g.read8(object + luchador::toca_suelo);
                g.cycles(3);
                if (c.r[v1].d[0] != 0u) {
                    g.cycles(2);
                    c.r[v1].d[0] = 1u;
                    co_await g.loop(0x0029B110u);
                } else {
                    c.r[v1].d[0] = g.read8(object + 17218u);
                    g.cycles(3);
                    if (c.r[v1].d[0] != 0u) {
                        c.r[v1].d[0] = g.read8(object + 17298u);
                        g.cycles(3);
                    }
                    if (c.r[v1].d[0] != 0u) {
                        c.r[v1].d[0] = 1u;
                        g.cycles(1);
                    } else {
                        g.cycles(2);
                        c.r[v1].d[0] = 0u;
                        co_await g.loop(0x0029B110u);
                    }
                }
                c.r[v1].d[0] &= 255u;
                g.cycles(3);
                if (c.r[v1].d[0] == 0u) {
                    g.cycles(2);
                    c.r[a0].d[0] = self;
                    co_await g.invoke(0x0029BA40u, 0x0029B194u);
                    g.cycles(2);
                    co_await g.loop(0x0029B11Cu);
                }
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

// FUN_002981F0 (self en a0): sube +16872 a 10.0 si es menor, reinicia +16990, +17748..+17758, +17072 = 1, +17108 = -10.0
// y +17112 = 3.0; llama a los metodos +60 (sp+128) y +64 (sp+64) de la tabla +12 y suma a +17108 y +17112 la diferencia
// de Y contra el nodo (la mayor de las dos) menos 2.0. Con toca_suelo, o con los bytes +17218 y +17298, pone 0 en +16852,
// llama a 002A0FD0, 00297640 y 00288D30 (camara del combate, floats de 0x0046F790 y 0x0046F798). Si no, con el byte
// +16986 a 0, suma a +16852 el dt (escalado segun 002B3C50 con 11, 10 y 15) por el float de 0x0046F920. Deja +16832 en 0.
Task fighter_update_airborne_040A_002981F0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t frame = c.r[sp].w[0];
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = static_cast<std::uint32_t>(self);
    c.r[v0].sd[0] = 0x41200000;
    c.f[0] = c.r[v0].w[0];
    c.f[1] = g.read32(object + luchador::tiempo_invulnerable);
    fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
    g.cycles(11);
    if ((c.fcr31 & kFpuCondition) != 0) {
        g.cycles(2);
        g.write32(object + luchador::tiempo_invulnerable, c.f[0]);
        co_await g.loop(0x0029821Cu);
    }
    g.write8(object + 16990u, 0u);
    set32(c.r[a2], 1u);
    g.write32(object + 17748u, 0u);
    set32(c.r[v1], 0xC1200000u);
    g.write32(object + 17752u, 0u);
    c.r[v0].sd[0] = 0x40400000;
    g.write8(object + 17756u, 0u);
    set32(c.r[a0], frame + 128u);
    g.write8(object + 17757u, 0u);
    c.r[a1].d[0] = self;
    g.write16(object + luchador::bba_pedido, 0u);
    g.write8(object + 17072u, c.r[a2].w[0]);
    g.write32(object + 17108u, c.r[v1].w[0]);
    g.write32(object + 17112u, c.r[v0].w[0]);
    set32(c.r[t9], g.read32(object + luchador::tabla_virtual));
    set32(c.r[t9], g.read32(c.r[t9].w[0] + 60u));
    g.cycles(18);
    const std::uint32_t speed = object + luchador::vel_y;
    co_await g.invoke(c.r[t9].w[0], 0x00298264u);
    set32(c.r[v0], g.read32(object + luchador::puntero_nodo));
    set32(c.r[v1], frame + 128u);
    set32(c.r[t9], g.read32(object + luchador::tabla_virtual));
    c.f[0] = g.read32(c.r[v1].w[0] + 52u);
    set32(c.r[a0], frame + 64u);
    c.r[a1].d[0] = self;
    c.f[1] = g.read32(c.r[v0].w[0] + 52u);
    set32(c.r[t9], g.read32(c.r[t9].w[0] + 64u));
    g.cycles(10);
    std::uint32_t height = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
    co_await g.invoke(c.r[t9].w[0], 0x0029828Cu);
    set32(c.r[v1], g.read32(object + luchador::puntero_nodo));
    set32(c.r[a0], frame + 64u);
    c.f[0] = g.read32(c.r[a0].w[0] + 52u);
    c.f[1] = g.read32(c.r[v1].w[0] + 52u);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
    fpu_compare(c, fp::key(height) <= fp::key(c.f[0]));
    g.cycles(8);
    if ((c.fcr31 & kFpuCondition) == 0) {
        g.cycles(2);
        c.r[v1].sd[0] = 0x40000000;
    } else {
        height = c.f[0];
        c.r[v1].sd[0] = 0x40000000;
        g.cycles(2);
    }
    c.f[1] = c.r[v1].w[0];
    c.f[0] = g.read32(object + 17108u);
    c.f[1] = fp::ee::sub(c.fcr31, height, c.f[1]);
    c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
    g.write32(object + 17108u, c.f[0]);
    c.f[0] = g.read32(object + 17112u);
    c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
    g.write32(object + 17112u, c.f[0]);
    c.r[v1].d[0] = g.read8(object + luchador::toca_suelo);
    g.cycles(11);
    if (c.r[v1].d[0] != 0u) {
        g.cycles(2);
        c.r[v1].d[0] = 1u;
        co_await g.loop(0x00298304u);
    } else {
        c.r[v1].d[0] = g.read8(object + 17218u);
        g.cycles(3);
        if (c.r[v1].d[0] != 0u) {
            c.r[v1].d[0] = g.read8(object + 17298u);
            g.cycles(3);
        }
        if (c.r[v1].d[0] != 0u) {
            c.r[v1].d[0] = 1u;
            g.cycles(1);
        } else {
            g.cycles(2);
            c.r[v1].d[0] = 0u;
            co_await g.loop(0x00298304u);
        }
    }
    g.cycles(2);
    if (c.r[v1].d[0] != 0u) {
        c.r[a0].d[0] = self;
        g.cycles(3);
        g.write32(speed, 0u);
        co_await g.invoke(0x002A0FD0u, 0x00298348u);
        g.cycles(2);
        c.r[a0].d[0] = self;
        co_await g.invoke(0x00297640u, 0x00298350u);
        c.r[v0].sd[0] = 0x00470000;
        set32(c.r[v1], g.read32(c.r[gp].w[0] - 28968u));
        c.f[12] = g.read32(c.r[v0].w[0] - 2160u);
        c.r[v0].sd[0] = 0x00470000;
        c.f[13] = g.read32(c.r[v0].w[0] - 2152u);
        g.cycles(7);
        set32(c.r[a0], c.r[v1].w[0] + combate::camara_pelea);
        co_await g.invoke(0x00288D30u, 0x0029836Cu);
        g.cycles(2);
        co_await g.loop(0x0029831Cu);
        g.cycles(2);
        g.cycles(5);
        co_return c.r[v0].d[0];
    }
    c.r[v1].d[0] = g.read8(object + 16986u);
    g.cycles(3);
    if (c.r[v1].d[0] != 0u) {
        g.write32(object + 16832u, 0u);
        g.cycles(1);
        g.cycles(2);
        g.cycles(5);
        co_return c.r[v0].d[0];
    }
    std::uint32_t scaled = g.read32(object + luchador::dt);
    set32(c.r[a0], object + luchador::estado);
    set32(c.r[a1], 11u);
    g.cycles(5);
    co_await g.invoke(0x002B3C50u, 0x00298388u);
    g.cycles(2);
    if (c.r[v0].d[0] == 0u) {
        set32(c.r[a0], object + luchador::estado);
        g.cycles(3);
        set32(c.r[a1], 10u);
        co_await g.invoke(0x002B3C50u, 0x002983ECu);
        g.cycles(2);
        if (c.r[v0].d[0] != 0u) {
            c.r[v0].sd[0] = 0x00470000;
            c.f[0] = g.read32(c.r[v0].w[0] - 336u);
            g.cycles(4);
            scaled = fp::ee::mul(c.fcr31, scaled, c.f[0]);
        }
        co_await g.loop(0x0029839Cu);
    } else {
        c.r[v0].sd[0] = 0x00470000;
        c.f[0] = g.read32(c.r[v0].w[0] - 328u);
        scaled = fp::ee::mul(c.fcr31, scaled, c.f[0]);
        g.cycles(3);
    }
    set32(c.r[a0], object + luchador::estado);
    g.cycles(3);
    set32(c.r[a1], 15u);
    co_await g.invoke(0x002B3C50u, 0x002983A8u);
    g.cycles(2);
    if (c.r[v0].d[0] != 0u) {
        c.r[v1].sd[0] = 0x00470000;
        c.f[0] = g.read32(c.r[v1].w[0] - 288u);
        scaled = fp::ee::mul(c.fcr31, scaled, c.f[0]);
        g.cycles(3);
    }
    c.r[v1].sd[0] = 0x00470000;
    c.f[1] = g.read32(speed);
    c.f[2] = g.read32(c.r[v1].w[0] - 1760u);
    c.f[0] = 0u;
    c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
    c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[2], scaled);
    g.cycles(9);
    g.write32(speed, c.f[0]);
    co_await g.loop(0x00298318u);
    g.write32(object + 16832u, 0u);
    g.cycles(1);
    g.cycles(2);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_0029F570 (self en a0, objeto en a1, float en f12): con f12 >= 1.0 pide el valor del metodo +8 del objeto y lo pasa
// al metodo +12 de self+16824. Si no, llama a 00148070(f12 = float de self+16824, f13 = float del objeto,
// f14 = 0.943... * f12 * dt escalado segun 002B3C50 con 11, 10 y 15), pasa el resultado a (-pi, pi] con 0011D2A0 y lo
// entrega al mismo metodo +12. Despues arma una matriz en la pila (00137DB0, 00137D00 con self+16824, 00137CA0) y
// copia sus 3x3 al objeto del puntero_nodo.
Task func_0029F570(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t frame = c.r[sp].w[0];
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = static_cast<std::uint32_t>(self);
    c.r[v0].sd[0] = 0x3F800000;
    c.f[0] = c.r[v0].w[0];
    const std::uint64_t source = c.r[a1].d[0];
    const std::uint32_t from = static_cast<std::uint32_t>(source);
    const std::uint32_t amount = c.f[12];
    fpu_compare(c, fp::key(amount) < fp::key(c.f[0]));
    g.cycles(14);
    if (!(c.fcr31 & kFpuCondition)) {
        set32(c.r[t9], g.read32(from + 4u));
        set32(c.r[t9], g.read32(c.r[t9].w[0] + 8u));
        g.cycles(4);
        c.r[a0].d[0] = source;
        co_await g.invoke(c.r[t9].w[0], 0x0029F750u);
        set32(c.r[t9], g.read32(object + 16828u));
        c.f[12] = c.f[0];
        set32(c.r[t9], g.read32(c.r[t9].w[0] + 12u));
        g.cycles(5);
        set32(c.r[a0], object + 16824u);
        co_await g.invoke(c.r[t9].w[0], 0x0029F764u);
        g.cycles(2);
        co_await g.loop(0x0029F65Cu);
    } else {
        std::uint32_t scaled = g.read32(object + luchador::dt);
        set32(c.r[a0], object + luchador::estado);
        set32(c.r[a1], 11u);
        g.cycles(5);
        const std::uint32_t angle = object + 16824u;
        co_await g.invoke(0x002B3C50u, 0x0029F5BCu);
        g.cycles(2);
        if (c.r[v0].d[0] == 0u) {
            set32(c.r[a0], object + luchador::estado);
            g.cycles(3);
            set32(c.r[a1], 10u);
            co_await g.invoke(0x002B3C50u, 0x0029F6D8u);
            g.cycles(2);
            if (c.r[v0].d[0] != 0u) {
                c.r[v0].sd[0] = 0x00470000;
                c.f[0] = g.read32(c.r[v0].w[0] - 336u);
                g.cycles(4);
                scaled = fp::ee::mul(c.fcr31, scaled, c.f[0]);
            }
            co_await g.loop(0x0029F5D0u);
        } else {
            c.r[v0].sd[0] = 0x00470000;
            c.f[0] = g.read32(c.r[v0].w[0] - 328u);
            scaled = fp::ee::mul(c.fcr31, scaled, c.f[0]);
            g.cycles(3);
        }
        set32(c.r[a0], object + luchador::estado);
        g.cycles(3);
        set32(c.r[a1], 15u);
        co_await g.invoke(0x002B3C50u, 0x0029F5DCu);
        g.cycles(2);
        if (c.r[v0].d[0] != 0u) {
            c.r[v0].sd[0] = 0x00470000;
            c.f[0] = g.read32(c.r[v0].w[0] - 288u);
            scaled = fp::ee::mul(c.fcr31, scaled, c.f[0]);
            g.cycles(3);
        }
        c.r[v0].d[0] = word(0x3F71463Bu);
        c.f[0] = c.r[v0].w[0];
        c.f[12] = g.read32(angle);
        c.f[0] = fp::ee::mul(c.fcr31, c.f[0], amount);
        c.f[13] = g.read32(from);
        g.cycles(8);
        c.f[14] = fp::ee::mul(c.fcr31, c.f[0], scaled);
        co_await g.invoke(0x00148070u, 0x0029F610u);
        c.r[v0].d[0] = word(0x40490FDBu);
        c.f[2] = c.r[v0].w[0];
        fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[2]));
        g.cycles(7);
        if (!(c.fcr31 & kFpuCondition)) {
            c.r[v0].d[0] = word(0x40C90FDBu);
            c.f[13] = c.r[v0].w[0];
            g.cycles(5);
            c.f[12] = fp::ee::add(c.fcr31, c.f[2], c.f[0]);
            co_await g.invoke(0x0011D2A0u, 0x0029F704u);
            c.r[v0].d[0] = word(0x40490FDBu);
            c.f[1] = c.r[v0].w[0];
            g.cycles(5);
            c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
            co_await g.loop(0x0029F648u);
        } else {
            c.r[v0].d[0] = word(0xC0490FDBu);
            c.f[1] = c.r[v0].w[0];
            fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[1]));
            g.cycles(7);
            if ((c.fcr31 & kFpuCondition) != 0) {
                c.r[v0].d[0] = word(0x40C90FDBu);
                c.f[13] = c.r[v0].w[0];
                g.cycles(5);
                c.f[12] = fp::ee::sub(c.fcr31, c.f[0], c.f[2]);
                co_await g.invoke(0x0011D2A0u, 0x0029F72Cu);
                c.r[v0].d[0] = word(0x40490FDBu);
                c.f[1] = c.r[v0].w[0];
                g.cycles(5);
                c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
                co_await g.loop(0x0029F648u);
            }
        }
        set32(c.r[t9], g.read32(object + 16828u));
        c.f[12] = c.f[0];
        set32(c.r[t9], g.read32(c.r[t9].w[0] + 12u));
        g.cycles(5);
        set32(c.r[a0], object + 16824u);
        co_await g.invoke(c.r[t9].w[0], 0x0029F65Cu);
    }
    g.cycles(2);
    set32(c.r[a0], frame + 80u);
    co_await g.invoke(0x00137DB0u, 0x0029F664u);
    set32(c.r[a0], frame + 80u);
    g.cycles(3);
    set32(c.r[a1], object + 16824u);
    co_await g.invoke(0x00137D00u, 0x0029F670u);
    set32(c.r[a0], frame + 144u);
    g.cycles(3);
    c.r[a1].d[0] = c.r[v0].d[0];
    co_await g.invoke(0x00137CA0u, 0x0029F67Cu);
    set32(c.r[v1], g.read32(object + luchador::puntero_nodo));
    const std::uint32_t node = c.r[v1].w[0];
    for (std::uint32_t column = 0u; column < 3u; ++column) {
        for (std::uint32_t row = 0u; row < 3u; ++row) {
            c.f[0] = g.read32(frame + 144u + row * 16u + column * 4u);
            if (column == 2u && row == 2u)
                g.cycles(20);
            g.write32(node + row * 16u + column * 4u, c.f[0]);
        }
    }
    g.cycles(8);
    co_return c.r[v0].d[0];
}

// FUN_0029B1C0 (luchador en a0, argumento en a1, halfword en a3): con accion 273 llama a 0029F3F0 (1.0 en f12), pone
// el byte +16961 en 0 y devuelve 2. Si no: clase por id_personaje (<29: 0, <38: 1, resto: 2). Con clase 0 consulta
// 002B3C50 con 2; si da 0 decide una marca segun estado_accion, el halfword de gp-30580, +16900 y
// ventana_guardia_justa. Con la marca llama a 0029B590(self, a1) y devuelve 2. Sin ella, con 002B3C50(1) != 0 o a3 == 1
// llama a 0029ABC0 y 002A7080(self, 27) y devuelve 1 (a3 == 1) o sigue con 0. Con resultado 0 llama a 002A74B0,
// 002A6150, 0029E440, 002A6AA0 y 0029F3F0 y escribe +16876, +17216, +17217, +17296, +17297, +1760, golpes_seguidos
// y +16961.
Task fighter_guard_impact_0029B1C0(Guest &g) {
    Cpu &c = *g.c;
    set32(c.r[v0], 273u);
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = static_cast<std::uint32_t>(self);
    const std::uint64_t second = c.r[a1].d[0];
    std::uint64_t selector = c.r[a3].d[0];
    std::uint64_t mark = 0u;
    std::uint64_t result = 0u;
    c.r[v1].d[0] = g.read16(c.r[a0].w[0] + luchador::accion);
    g.cycles(14);
    if (c.r[v1].d[0] == c.r[v0].d[0]) {
        c.r[v0].sd[0] = 0x3F800000;
        c.f[12] = c.r[v0].w[0];
        g.cycles(4);
        co_await g.invoke(0x0029F3F0u, 0x0029B320u);
        g.write8(object + 16961u, 0u);
        g.cycles(3);
        set32(c.r[v0], 2u);
    } else {
        c.r[v1].d[0] = g.read16(object + luchador::id_personaje);
        c.r[v0].d[0] = c.r[v1].sd[0] < 29 ? 1u : 0u;
        g.cycles(4);
        if (c.r[v0].d[0] != 0u) {
            g.cycles(2);
            c.r[v0].d[0] = 0u;
            co_await g.loop(0x0029B220u);
        } else {
            const bool below = c.r[v1].sd[0] < 38;
            g.cycles(3);
            if (below) {
                g.cycles(2);
                c.r[v0].d[0] = 1u;
            } else {
                c.r[v0].d[0] = 2u;
                g.cycles(1);
            }
        }
        c.r[v0].d[0] &= 0xFFFFu;
        g.cycles(3);
        if (c.r[v0].d[0] == 0u) goto L_0029B334;
    L_0029B22C:
        c.r[v0].d[0] = mark & 255u;
        g.cycles(1);
    L_0029B230:
        g.cycles(2);
        if (c.r[v0].d[0] != 0u) {
            c.r[a0].d[0] = self;
            g.cycles(3);
            c.r[a1].d[0] = second;
            co_await g.invoke(0x0029B590u, 0x0029B3C8u);
            g.cycles(2);
            result = 2u;
            co_await g.loop(0x0029B308u);
        } else {
            set32(c.r[a0], object + luchador::estado);
            g.cycles(3);
            set32(c.r[a1], 1u);
            co_await g.invoke(0x002B3C50u, 0x0029B244u);
            g.cycles(2);
            if (c.r[v0].d[0] != 0u) {
                selector = 0u;
                result = 0u;
                g.cycles(2);
            }
            c.r[v1].d[0] = selector & 0xFFFFu;
            set32(c.r[v0], 1u);
            g.cycles(4);
            if (c.r[v1].d[0] == c.r[v0].d[0]) {
                g.cycles(2);
                c.r[a0].d[0] = self;
                co_await g.invoke(0x0029ABC0u, 0x0029B3D8u);
                c.r[a0].d[0] = self;
                g.cycles(3);
                set32(c.r[a1], 27u);
                co_await g.invoke(0x002A7080u, 0x0029B3E4u);
                g.cycles(2);
                result = 1u;
                co_await g.loop(0x0029B264u);
            }
            c.r[v0].d[0] = result & 0xFFFFu;
            g.cycles(3);
            if (c.r[v0].d[0] == 0u) {
                g.cycles(2);
                c.r[a0].d[0] = g.read16(object + luchador::id_personaje);
                co_await g.invoke(0x001D8690u, 0x0029B278u);
                c.r[v1].d[0] = c.r[v0].d[0] & 255u;
                set32(c.r[a1], 41u);
                set32(c.r[v0], 42u);
                c.r[a0].d[0] = self;
                if (c.r[v1].d[0] == 0u) c.r[a1].d[0] = c.r[v0].d[0];
                g.cycles(7);
                c.r[a2].d[0] = 0u;
                co_await g.invoke(0x002A74B0u, 0x0029B294u);
                g.cycles(2);
                c.r[a0].d[0] = self;
                co_await g.invoke(0x002A6150u, 0x0029B29Cu);
                c.r[v0].sd[0] = 0x00470000;
                c.r[v1].d[0] = 0u;
                c.f[0] = g.read32(c.r[v0].w[0] - 2032u);
                c.r[a3].d[0] = c.r[v1].d[0] << 48;
                c.r[a3].sd[0] = c.r[a3].sd[0] >> 48;
                set32(c.r[a2], 272u);
                set32(c.r[a1], 1u);
                c.r[a0].d[0] = self;
                g.cycles(10);
                g.write32(object + 16876u, c.f[0]);
                co_await g.invoke(0x0029E440u, 0x0029B2C4u);
                c.f[12] = 0u;
                c.r[a0].d[0] = self;
                set32(c.r[a1], 110u);
                g.cycles(5);
                c.r[a2].d[0] = 0u;
                co_await g.invoke(0x002A6AA0u, 0x0029B2D8u);
                g.write8(object + 1760u, 0u);
                set32(c.r[v1], 1u);
                g.write8(object + 17216u, c.r[v1].w[0]);
                c.r[v0].sd[0] = 0x3F800000;
                g.write8(object + 17296u, c.r[v1].w[0]);
                c.f[12] = c.r[v0].w[0];
                g.write8(object + 17217u, c.r[v1].w[0]);
                c.r[a0].d[0] = self;
                g.write8(object + 17297u, c.r[v1].w[0]);
                g.cycles(11);
                g.write16(object + luchador::golpes_seguidos, 0u);
                co_await g.invoke(0x0029F3F0u, 0x0029B304u);
                g.write8(object + 16961u, 0u);
                g.cycles(1);
            }
        }
        g.cycles(2);
        c.r[v0].d[0] = result;
        g.cycles(8);
        co_return c.r[v0].d[0];
    L_0029B334:
        set32(c.r[a0], object + luchador::estado);
        g.cycles(3);
        set32(c.r[a1], 2u);
        co_await g.invoke(0x002B3C50u, 0x0029B340u);
        g.cycles(2);
        if (c.r[v0].d[0] == 0u) {
            c.r[v1].d[0] = g.read16(object + luchador::estado_accion);
            c.r[v0].d[0] = g.read16(c.r[gp].w[0] - 30580u);
            g.cycles(4);
            if (c.r[v0].d[0] == c.r[v1].d[0]) {
                c.f[1] = g.read32(object + 16900u);
                c.f[0] = 0u;
                fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
                g.cycles(6);
                if ((c.fcr31 & kFpuCondition) != 0u) {
                    co_await g.loop(0x0029B358u);
                    goto L_0029B358;
                }
                g.cycles(2);
                c.r[v0].d[0] = 1u;
                co_await g.loop(0x0029B230u);
                goto L_0029B230;
            }
        L_0029B358:
            set32(c.r[v0], 1u);
            g.cycles(3);
            if (c.r[v1].d[0] != c.r[v0].d[0]) {
                g.cycles(2);
                if (c.r[v1].d[0] != 0u) {
                    g.cycles(2);
                    c.r[v0].d[0] = mark & 255u;
                    co_await g.loop(0x0029B230u);
                    goto L_0029B230;
                }
            }
            c.f[1] = g.read32(object + luchador::ventana_guardia_justa);
            c.f[0] = 0u;
            fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
            g.cycles(6);
            if ((c.fcr31 & kFpuCondition) != 0u) {
                co_await g.loop(0x0029B22Cu);
                goto L_0029B22C;
            }
            g.cycles(2);
            mark = 1u;
            co_await g.loop(0x0029B22Cu);
            goto L_0029B22C;
        }
        g.cycles(2);
        c.r[v0].d[0] = 1u;
        co_await g.loop(0x0029B230u);
        goto L_0029B230;
    }
    g.cycles(8);
    co_return c.r[v0].d[0];
}

// FUN_002A4F80 (a0, a1 luchadores, a2 puntero): con golpes_anulados del combate sale. Llama a 002A5AF0(a1, a0) y toma
// f0; si la clase por id_personaje de a0 es 0 y 001D8690 devuelve 0, lo multiplica por la constante de 0x0046FAD0.
// Llama a 002B43A0 sobre a0. Con golpes_anulados llama a 002B36D0, 002B42E0, 002B3670, 002B42D0 y
// 003B5210(a1 + 16532, entero del valor). Despues, mientras el byte +70 del puntero no sea 0 y el reloj del hud no de
// 001C6D00 != 0: llama a la entrada virtual +396 de a0 con el valor negado; si estado_vida queda > 0 y no hay mas que
// hacer (+16904/+16908: 001F9EA0), llama a 00299300 y sale.
Task fighter_take_chip_damage_002A4F80(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = static_cast<std::uint32_t>(self);
    const std::uint64_t whole = c.r[a1].d[0];
    const std::uint32_t other = static_cast<std::uint32_t>(whole);
    std::uint64_t pointer = 0u;
    std::uint32_t amount = 0u;
    std::uint32_t weight = 0u;
    set32(c.r[v1], g.read32(c.r[gp].w[0] - 28968u));
    c.r[v1].d[0] = g.read8(c.r[v1].w[0] + combate::golpes_anulados);
    g.cycles(13);
    pointer = c.r[a2].d[0];
    if (c.r[v1].d[0] != 0u) {
        g.cycles(2);
        g.cycles(7);
        co_return c.r[v0].d[0];
    }
    c.f[12] = g.read32(static_cast<std::uint32_t>(pointer));
    c.r[a0].d[0] = whole;
    g.cycles(4);
    c.r[a1].d[0] = self;
    co_await g.invoke(0x002A5AF0u, 0x002A4FCCu);
    c.r[a0].d[0] = g.read16(object + luchador::id_personaje);
    c.r[v0].d[0] = c.r[a0].sd[0] < 29 ? 1u : 0u;
    g.cycles(4);
    amount = c.f[0];
    if (c.r[v0].d[0] != 0u) {
        g.cycles(2);
        c.r[v0].d[0] = 0u;
        co_await g.loop(0x002A4FF4u);
    } else {
        const bool below = c.r[a0].sd[0] < 38;
        g.cycles(3);
        if (below) {
            g.cycles(2);
            c.r[v0].d[0] = 1u;
        } else {
            c.r[v0].d[0] = 2u;
            g.cycles(1);
        }
    }
    c.r[v0].d[0] &= 0xFFFFu;
    g.cycles(3);
    if (c.r[v0].d[0] == 0u) {
        g.cycles(2);
        co_await g.invoke(0x001D8690u, 0x002A5008u);
        c.r[v0].d[0] &= 255u;
        g.cycles(3);
        if (c.r[v0].d[0] == 0u) {
            c.r[v0].sd[0] = 0x00470000;
            c.f[0] = g.read32(c.r[v0].w[0] - 1328u);
            amount = fp::ee::mul(c.fcr31, amount, c.f[0]);
            g.cycles(3);
        }
    }
    c.r[v0].sd[0] = 0x00470000;
    set32(c.r[a0], object + luchador::estado);
    c.f[0] = g.read32(c.r[v0].w[0] - 1384u);
    g.cycles(5);
    c.f[12] = fp::ee::mul(c.fcr31, amount, c.f[0]);
    co_await g.invoke(0x002B43A0u, 0x002A5034u);
    set32(c.r[v1], g.read32(c.r[gp].w[0] - 28968u));
    c.r[v1].d[0] = g.read8(c.r[v1].w[0] + combate::golpes_anulados);
    g.cycles(4);
    weight = g.read32(static_cast<std::uint32_t>(pointer));
    if (c.r[v1].d[0] == 0u) goto L_002A511C;
    c.r[v1].d[0] = g.read8(static_cast<std::uint32_t>(pointer) + 70u);
    g.cycles(1);
L_002A5048:
    g.cycles(2);
    if (c.r[v1].d[0] == 0u) {
        g.cycles(1);
        g.cycles(7);
        co_return c.r[v0].d[0];
    }
    set32(c.r[v1], g.read32(c.r[gp].w[0] - 28968u));
    set32(c.r[v1], g.read32(c.r[v1].w[0] + combate::hud));
    g.cycles(4);
    pointer = 0u;
    if (c.r[v1].d[0] != 0u) {
        set32(c.r[a0], g.read32(c.r[v1].w[0] + hud::reloj));
        g.cycles(3);
        if (c.r[a0].d[0] != 0u) {
            g.cycles(2);
            co_await g.invoke(0x001C6D00u, 0x002A5074u);
            g.cycles(2);
            if (c.r[v0].d[0] != 0u) {
                pointer = 1u;
                g.cycles(1);
            }
        }
    }
    c.r[v1].d[0] = pointer & 255u;
    g.cycles(3);
    if (c.r[v1].d[0] != 0u) {
        g.cycles(1);
        g.cycles(7);
        co_return c.r[v0].d[0];
    }
    c.r[v0].sd[0] = 0x00470000;
    set32(c.r[t9], g.read32(object + luchador::tabla_virtual));
    c.f[0] = g.read32(c.r[v0].w[0] - 1304u);
    c.r[a0].d[0] = self;
    c.f[1] = amount ^ fp::kSign;
    c.r[a1].d[0] = 0u;
    set32(c.r[t9], g.read32(c.r[t9].w[0] + 396u));
    g.cycles(9);
    {
        const std::uint32_t target = c.r[t9].w[0];
        c.f[12] = fp::ee::mul(c.fcr31, c.f[1], c.f[0]);
        co_await g.invoke(target, 0x002A50B0u);
    }
    c.f[1] = g.read32(object + luchador::estado_vida);
    c.f[0] = 0u;
    fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
    g.cycles(6);
    {
        const bool dead = (c.fcr31 & kFpuCondition) != 0u;
        set32(c.r[v1], 1u);
        if (dead) {
            c.r[v1].d[0] = 0u;
            g.cycles(1);
        }
    }
    c.r[v1].d[0] &= 255u;
    g.cycles(3);
    if (c.r[v1].d[0] != 0u) {
        g.cycles(1);
        g.cycles(7);
        co_return c.r[v0].d[0];
    }
    c.r[a2].d[0] = g.read16(object + 16904u);
    g.cycles(3);
    if (c.r[a2].d[0] != 0u) {
        set32(c.r[v0], g.read32(object + 16908u));
        g.cycles(3);
        if (c.r[v0].d[0] != 0u) {
            set32(c.r[a0], c.r[v0].w[0] + 192u);
            g.cycles(3);
            c.r[a1].d[0] = self;
            co_await g.invoke(0x001F9EA0u, 0x002A50FCu);
            g.write16(object + 16904u, 0u);
            g.write32(object + 16908u, 0u);
            g.cycles(2);
        }
    }
    g.cycles(2);
    c.r[a0].d[0] = self;
    co_await g.invoke(0x00299300u, 0x002A510Cu);
    g.cycles(2);
    co_await g.loop(0x002A4FB4u);
    g.cycles(2);
    g.cycles(7);
    co_return c.r[v0].d[0];
L_002A511C:
    g.cycles(2);
    c.f[12] = weight;
    co_await g.invoke(0x002B36D0u, 0x002A5124u);
    c.r[v0].sd[0] = 0x00470000;
    set32(c.r[a0], other + luchador::estado);
    c.f[1] = g.read32(c.r[v0].w[0] + 264u);
    g.cycles(5);
    c.f[12] = fp::ee::mul(c.fcr31, c.f[0], c.f[1]);
    co_await g.invoke(0x002B42E0u, 0x002A5138u);
    g.cycles(2);
    c.f[12] = weight;
    co_await g.invoke(0x002B3670u, 0x002A5140u);
    weight = c.f[0];
    c.r[v0].sd[0] = 0x00470000;
    c.f[0] = g.read32(c.r[v0].w[0] + 272u);
    set32(c.r[a0], other + luchador::estado);
    g.cycles(6);
    c.f[12] = fp::ee::mul(c.fcr31, weight, c.f[0]);
    co_await g.invoke(0x002B42D0u, 0x002A5158u);
    c.r[v0].sd[0] = 0x4F000000;
    c.f[0] = c.r[v0].w[0];
    fpu_compare(c, fp::key(c.f[0]) <= fp::key(weight));
    g.cycles(6);
    if ((c.fcr31 & kFpuCondition) == 0u) {
        c.f[0] = fp::cvt_w_s(weight);
        set32(c.r[a1], c.f[0]);
        g.cycles(4);
        c.r[a1].d[0] &= 0xFFFFu;
    } else {
        c.f[0] = fp::ee::sub(c.fcr31, weight, c.f[0]);
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x80000000u);
        c.f[0] = fp::cvt_w_s(c.f[0]);
        set32(c.r[a1], c.f[0]);
        c.r[a1].d[0] |= c.r[v0].d[0];
        c.r[a1].d[0] &= 0xFFFFu;
        g.cycles(7);
    }
    g.cycles(2);
    set32(c.r[a0], other + 16532u);
    co_await g.invoke(0x003B5210u, 0x002A51A4u);
    g.cycles(2);
    c.r[v1].d[0] = g.read8(static_cast<std::uint32_t>(pointer) + 70u);
    co_await g.loop(0x002A5048u);
    goto L_002A5048;
}

// Escrituras comunes a los dos objetos de 144 bytes que arma func_002A8330: punteros de 0x004CB060..0x004CB008 y 1.0 en +140.
void campos_002A8330(Guest &g, Cpu &c, std::uint32_t object) {
    c.r[v0].sd[0] = 0x004D0000;
    c.r[v1].sd[0] = 0x004D0000;
    set32(c.r[v0], c.r[v0].w[0] - 20384u);
    set32(c.r[v1], c.r[v1].w[0] - 20364u);
    g.write32(object + 68u, c.r[v0].w[0]);
    c.r[v0].sd[0] = 0x004D0000;
    g.write32(object + 128u, c.r[v1].w[0]);
    set32(c.r[v0], c.r[v0].w[0] - 20356u);
    c.r[v1].sd[0] = 0x004D0000;
    g.write32(object + 92u, c.r[v0].w[0]);
    set32(c.r[v1], c.r[v1].w[0] - 20344u);
    g.write32(object + 108u, c.r[v1].w[0]);
    c.r[v0].sd[0] = 0x3F800000;
    c.r[v1].sd[0] = 0x004D0000;
    g.write32(object + 140u, c.r[v0].w[0]);
    set32(c.r[v1], c.r[v1].w[0] - 20512u);
    c.r[v0].sd[0] = 0x004D0000;
    g.write32(object + 68u, c.r[v1].w[0]);
    set32(c.r[v0], c.r[v0].w[0] - 20492u);
    c.r[v1].sd[0] = 0x004D0000;
    g.write32(object + 128u, c.r[v0].w[0]);
    set32(c.r[v1], c.r[v1].w[0] - 20484u);
    c.r[v0].sd[0] = 0x004D0000;
    set32(c.r[v0], c.r[v0].w[0] - 20472u);
    g.write32(object + 92u, c.r[v1].w[0]);
    g.cycles(27);
    g.write32(object + 108u, c.r[v0].w[0]);
}

// FUN_002A8330 (luchador en a0, otro en a1): solo con clase por id_personaje 0 (<29). Con el indice k que devuelve
// 001D8700: si la tabla 0x0045BFA0[k] no es 0, crea un objeto de 144 bytes (00100590 y 0021FB40), lo guarda en +16612
// y llama a su entrada virtual +120 con el +16612 del otro. Si 001587B0(k) != 0 hace lo mismo con +16616. Despues, si
// la tabla 0x0045C0C0[k][halfword de gp-28964] no es 0, crea uno de 60 bytes (00100590, 00154D40, 0034B180), lo guarda
// en +16632 y llama a 00153FE0 con el +16628 del otro.
Task func_002A8330(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = c.r[a0].w[0];
    std::uint32_t other = 0u;
    std::uint64_t index = 0u;
    std::uint64_t made = 0u;
    c.r[a0].d[0] = g.read16(c.r[a0].w[0] + 1078u);
    c.r[v1].d[0] = c.r[a0].sd[0] < 29 ? 1u : 0u;
    g.cycles(11);
    other = c.r[a1].w[0];
    if (c.r[v1].d[0] != 0u) {
        g.cycles(2);
        c.r[v1].d[0] = 0u;
        co_await g.loop(0x002A8374u);
    } else {
        const bool below = c.r[a0].sd[0] < 38;
        g.cycles(3);
        if (below) {
            g.cycles(2);
            c.r[v1].d[0] = 1u;
        } else {
            c.r[v1].d[0] = 2u;
            g.cycles(1);
        }
    }
    c.r[v1].d[0] &= 0xFFFFu;
    g.cycles(3);
    if (c.r[v1].d[0] != 0u) {
        g.cycles(2);
        g.cycles(6);
        co_return c.r[v0].d[0];
    }
    g.cycles(2);
    co_await g.invoke(0x001D8700u, 0x002A8398u);
    index = c.r[v0].d[0] & 0xFFFFu;
    c.r[v0].sd[0] = 0x00460000;
    set32(c.r[v1], static_cast<std::uint32_t>(index) << 2);
    set32(c.r[v0], c.r[v0].w[0] - 16480u);
    set32(c.r[v0], c.r[v0].w[0] + c.r[v1].w[0]);
    set32(c.r[v0], g.read32(c.r[v0].w[0]));
    g.cycles(8);
    if (c.r[v0].d[0] != 0u) {
        g.cycles(2);
        set32(c.r[a0], 144u);
        co_await g.invoke(0x00100590u, 0x002A83C0u);
        g.cycles(2);
        {
            const bool allocated = c.r[v0].d[0] != 0u;
            made = c.r[v0].d[0];
            if (allocated) {
                g.cycles(2);
                c.r[a0].d[0] = made;
                co_await g.invoke(0x0021FB40u, 0x002A84A0u);
                campos_002A8330(g, c, static_cast<std::uint32_t>(made));
                co_await g.loop(0x002A83C8u);
            }
        }
        g.write32(object + 16612u, static_cast<std::uint32_t>(made));
        set32(c.r[a0], g.read32(object + 16612u));
        set32(c.r[t9], g.read32(c.r[a0].w[0] + 68u));
        set32(c.r[t9], g.read32(c.r[t9].w[0] + 120u));
        g.cycles(6);
        {
            const std::uint32_t target = c.r[t9].w[0];
            set32(c.r[a1], g.read32(other + 16612u));
            co_await g.invoke(target, 0x002A83E0u);
        }
    }
    g.cycles(2);
    c.r[a0].d[0] = index;
    co_await g.invoke(0x001587B0u, 0x002A83E8u);
    g.cycles(2);
    if (c.r[v0].d[0] != 0u) goto L_002A850C;
L_002A83F0:
    c.r[v1].sd[0] = 0x00460000;
    set32(c.r[a0], static_cast<std::uint32_t>(index) << 3);
    set32(c.r[v1], c.r[v1].w[0] - 16192u);
    set32(c.r[a0], c.r[v1].w[0] + c.r[a0].w[0]);
    c.r[v1].d[0] = g.read16(c.r[gp].w[0] - 28964u);
    set32(c.r[v1], c.r[v1].w[0] << 2);
    set32(c.r[v1], c.r[v1].w[0] + c.r[a0].w[0]);
    set32(c.r[v1], g.read32(c.r[v1].w[0]));
    g.cycles(10);
    if (c.r[v1].d[0] == 0u) {
        g.cycles(1);
        g.cycles(6);
        co_return c.r[v0].d[0];
    }
    g.cycles(2);
    set32(c.r[a0], 60u);
    co_await g.invoke(0x00100590u, 0x002A8420u);
    g.cycles(2);
    {
        const bool failed = c.r[v0].d[0] == 0u;
        made = c.r[v0].d[0];
        if (!failed) {
            g.cycles(2);
            c.r[a0].d[0] = made;
            co_await g.invoke(0x00154D40u, 0x002A8430u);
            const std::uint32_t timer = static_cast<std::uint32_t>(made);
            c.r[v1].sd[0] = 0x004C0000;
            c.r[v0].sd[0] = 0x004C0000;
            set32(c.r[v1], c.r[v1].w[0] - 22960u);
            set32(c.r[v0], c.r[v0].w[0] - 2968u);
            g.write32(timer + 16u, c.r[v1].w[0]);
            set32(c.r[a0], timer + 36u);
            g.write32(timer + 20u, 0u);
            g.write32(timer + 24u, 0u);
            g.write32(timer + 28u, 0u);
            g.write16(timer + 32u, 0u);
            g.write16(timer + 34u, 0u);
            g.write32(timer + 56u, c.r[v0].w[0]);
            g.cycles(14);
            g.write32(timer + 36u, 0u);
            co_await g.invoke(0x0034B180u, 0x002A8468u);
            c.r[v1].sd[0] = 0x004D0000;
            c.r[v0].sd[0] = 0x004D0000;
            set32(c.r[v1], c.r[v1].w[0] - 19072u);
            set32(c.r[v0], c.r[v0].w[0] - 19032u);
            g.write32(timer + 16u, c.r[v1].w[0]);
            g.write32(timer + 56u, c.r[v0].w[0]);
            g.cycles(6);
        }
    }
    g.write32(object + 16632u, static_cast<std::uint32_t>(made));
    set32(c.r[a1], g.read32(other + 16628u));
    g.cycles(4);
    set32(c.r[a0], g.read32(object + 16632u));
    co_await g.invoke(0x00153FE0u, 0x002A8490u);
    g.cycles(2);
    co_await g.loop(0x002A8380u);
    g.cycles(2);
    g.cycles(6);
    co_return c.r[v0].d[0];
L_002A850C:
    g.cycles(2);
    set32(c.r[a0], 144u);
    co_await g.invoke(0x00100590u, 0x002A8514u);
    g.cycles(2);
    {
        const bool allocated = c.r[v0].d[0] != 0u;
        made = c.r[v0].d[0];
        if (allocated) {
            g.cycles(2);
            c.r[a0].d[0] = made;
            co_await g.invoke(0x0021FB40u, 0x002A8544u);
            campos_002A8330(g, c, static_cast<std::uint32_t>(made));
            co_await g.loop(0x002A851Cu);
        }
    }
    g.write32(object + 16616u, static_cast<std::uint32_t>(made));
    set32(c.r[a0], g.read32(object + 16616u));
    set32(c.r[t9], g.read32(c.r[a0].w[0] + 68u));
    set32(c.r[t9], g.read32(c.r[t9].w[0] + 120u));
    g.cycles(6);
    {
        const std::uint32_t target = c.r[t9].w[0];
        set32(c.r[a1], g.read32(other + 16616u));
        co_await g.invoke(target, 0x002A8534u);
    }
    g.cycles(2);
    co_await g.loop(0x002A83F0u);
    goto L_002A83F0;
}

// FUN_002A7DD0 (luchador en a0): con el byte +16609 en 0 llama a 001FA110(self + 192), 001CC980 sobre +16612 y +16616 y
// la entrada virtual +24 de +16632 y cuenta cuantas condiciones quedan; si no queda ninguna inicializa self + 15104
// (0028F800), los ocho bloques de 16 bytes en +17492 (0xFF), los bytes +17624..+17629, recorre los punteros +16.. de
// +1156 con 0028F760 y los agrega a los bloques segun sus halfwords, llama a 0028F6B0 y 001F6D90 y pone +16609 en 1.
// Devuelve 1 si no quedaba nada en marcha, 0 si no.
Task func_002A7DD0(Guest &g) {
    Cpu &c = *g.c;
    std::uint64_t object = 0u;
    std::uint64_t done = 0u;
    std::uint64_t count = 0u;
    std::uint64_t flag = 0u;
    c.r[v0].d[0] = g.read8(c.r[a0].w[0] + 16609u);
    g.cycles(9);
    {
        const bool clear = c.r[v0].d[0] == 0u;
        object = c.r[a0].d[0];
        if (!clear) {
            g.cycles(2);
            c.r[v0].d[0] = 0u;
        } else {
            const std::uint32_t self = static_cast<std::uint32_t>(object);
            set32(c.r[a0], self + 192u);
            done = 1u;
            g.cycles(4);
            count = 0u;
            co_await g.invoke(0x001FA110u, 0x002A7E0Cu);
            g.cycles(2);
            if (c.r[v0].d[0] != 0u) {
                set32(c.r[v0], static_cast<std::uint32_t>(count) + 1u);
                count = c.r[v0].d[0] & 0xFFFFu;
                g.cycles(2);
            }
            set32(c.r[a0], g.read32(self + 16612u));
            g.cycles(3);
            {
                const bool none = c.r[a0].d[0] == 0u;
                flag = 0u;
                if (!none) {
                    g.cycles(2);
                    co_await g.invoke(0x001CC980u, 0x002A7E30u);
                    g.cycles(2);
                    if (c.r[v0].d[0] != 0u) {
                        flag = 1u;
                        g.cycles(1);
                    }
                }
            }
            set32(c.r[a0], g.read32(self + 16616u));
            g.cycles(3);
            if (c.r[a0].d[0] != 0u) {
                g.cycles(2);
                co_await g.invoke(0x001CC980u, 0x002A7E50u);
                g.cycles(2);
                if (c.r[v0].d[0] != 0u) {
                    flag = 1u;
                    g.cycles(1);
                }
            }
            set32(c.r[a0], g.read32(self + 16632u));
            g.cycles(3);
            if (c.r[a0].d[0] == 0u) goto L_002A7EA0;
            set32(c.r[t9], g.read32(c.r[a0].w[0] + 16u));
            set32(c.r[t9], g.read32(c.r[t9].w[0] + 24u));
            g.cycles(4);
            {
                const std::uint32_t target = c.r[t9].w[0];
                co_await g.invoke(target, 0x002A7E78u);
            }
            g.cycles(2);
            if (c.r[v0].d[0] == 0u) goto L_002A7EA0;
            g.cycles(2);
            flag = 1u;
            goto L_002A7EA0;
        L_002A7E88:
            count = c.r[v0].d[0] & 0xFFFFu;
            g.cycles(1);
        L_002A7E8C:
            c.r[v0].d[0] = count & 0xFFFFu;
            g.cycles(3);
            if (c.r[v0].d[0] == 0u) goto L_002A7EB0;
        L_002A7E98:
            g.cycles(2);
            c.r[v0].d[0] = done;
            g.cycles(7);
            co_return c.r[v0].d[0];
        L_002A7EA0:
            g.cycles(2);
            if (flag == 0u) {
                co_await g.loop(0x002A7E8Cu);
                goto L_002A7E8C;
            }
            g.cycles(2);
            set32(c.r[v0], static_cast<std::uint32_t>(count) + 1u);
            co_await g.loop(0x002A7E88u);
            goto L_002A7E88;
        L_002A7EB0:
            set32(c.r[a0], static_cast<std::uint32_t>(object) + 15104u);
            g.cycles(3);
            done = 0u;
            co_await g.invoke(0x0028F800u, 0x002A7EBCu);
            c.r[v1].d[0] = 0u;
            set32(c.r[a2], 0u - 1u);
            g.cycles(2);
            {
                bool again;
                do {
                    c.r[a0].d[0] = c.r[v1].d[0] & 0xFFFFu;
                    c.r[v0].d[0] = 0u;
                    set32(c.r[a0], c.r[a0].w[0] << 4);
                    set32(c.r[a0], c.r[a0].w[0] + static_cast<std::uint32_t>(object));
                    g.write8(c.r[a0].w[0] + 17492u, 0u);
                    set32(c.r[a3], c.r[a0].w[0] + 17492u);
                    g.cycles(7);
                    {
                        bool inner;
                        do {
                            c.r[a0].d[0] = c.r[v0].d[0] & 0xFFFFu;
                            for (std::uint32_t step = 1u; step <= 4u; ++step) {
                                set32(c.r[a1], c.r[a3].w[0] + c.r[a0].w[0]);
                                set32(c.r[a0], c.r[v0].w[0] + step);
                                g.write8(c.r[a1].w[0] + 1u, c.r[a2].w[0]);
                                c.r[a0].d[0] &= 0xFFFFu;
                            }
                            set32(c.r[v0], c.r[v0].w[0] + 5u);
                            set32(c.r[a0], c.r[a3].w[0] + c.r[a0].w[0]);
                            c.r[v0].d[0] &= 0xFFFFu;
                            g.write8(c.r[a0].w[0] + 1u, c.r[a2].w[0]);
                            c.r[a0].d[0] = c.r[v0].sd[0] < 15 ? 1u : 0u;
                            g.cycles(24);
                            inner = c.r[a0].d[0] != 0u;
                            if (inner) co_await g.loop(0x002A7EE0u);
                        } while (inner);
                    }
                    set32(c.r[v0], c.r[v1].w[0] + 1u);
                    c.r[v1].d[0] = c.r[v0].d[0] & 0xFFFFu;
                    c.r[v0].d[0] = c.r[v1].sd[0] < 8 ? 1u : 0u;
                    g.cycles(5);
                    again = c.r[v0].d[0] != 0u;
                    if (again) co_await g.loop(0x002A7EC4u);
                } while (again);
            }
            for (std::uint32_t offset = 17624u; offset <= 17629u; ++offset) g.write8(static_cast<std::uint32_t>(object) + offset, 0u);
            set32(c.r[v1], g.read32(static_cast<std::uint32_t>(object) + 1156u));
            set32(c.r[v0], g.read32(c.r[v1].w[0] + 8u));
            g.cycles(11);
            {
                const bool empty = !(0u < c.r[v0].d[0]);
                count = 0u;
                if (!empty) {
                    bool again;
                    do {
                        c.r[v0].d[0] = count & 0xFFFFu;
                        set32(c.r[a0], static_cast<std::uint32_t>(object) + 15104u);
                        set32(c.r[v0], c.r[v0].w[0] << 2);
                        set32(c.r[v0], c.r[v1].w[0] + c.r[v0].w[0]);
                        flag = word(g.read32(c.r[v0].w[0] + 16u));
                        g.cycles(7);
                        c.r[a1].d[0] = flag;
                        co_await g.invoke(0x0028F760u, 0x002A7F9Cu);
                        c.r[a1].d[0] = count & 0xFFFFu;
                        {
                            const bool low = c.r[a1].sd[0] < 2;
                            g.cycles(4);
                            if (!low) {
                                const bool middle = c.r[a1].sd[0] < 7;
                                g.cycles(3);
                                if (middle) {
                                    c.r[v0].d[0] = g.read16(static_cast<std::uint32_t>(flag));
                                    g.cycles(3);
                                    const bool typed = c.r[v0].d[0] != 0u;
                                    c.r[a2].d[0] = 0u;
                                    if (!typed) {
                                        c.r[v0].d[0] = g.read16(static_cast<std::uint32_t>(flag) + 2u);
                                        set32(c.r[a0], 1u);
                                        g.cycles(4);
                                        if (c.r[v0].d[0] == c.r[a0].d[0]) {
                                            c.r[v1].d[0] = g.read16(static_cast<std::uint32_t>(flag) + 4u);
                                            c.r[v0].d[0] = 0xFFFFu;
                                            g.cycles(4);
                                            if (c.r[v1].d[0] != c.r[v0].d[0]) {
                                                c.r[a2].d[0] = c.r[a0].d[0] & 255u;
                                                g.cycles(1);
                                            }
                                        }
                                    }
                                    g.cycles(2);
                                    if (c.r[a2].d[0] != 0u) {
                                        set32(c.r[v0], c.r[a1].w[0] - 1u);
                                        set32(c.r[v1], 255u);
                                        c.r[v0].d[0] &= 0xFFFFu;
                                        set32(c.r[v0], static_cast<std::uint32_t>(object) + c.r[v0].w[0]);
                                        g.cycles(4);
                                        g.write8(c.r[v0].w[0] + 17624u, c.r[v1].w[0]);
                                        g.cycles(2);
                                    }
                                }
                            }
                        }
                        c.r[v0].d[0] = g.read16(static_cast<std::uint32_t>(flag));
                        g.cycles(3);
                        {
                            const bool typed = c.r[v0].d[0] != 0u;
                            c.r[v1].d[0] = 0u;
                            if (!typed) {
                                c.r[v0].d[0] = g.read16(static_cast<std::uint32_t>(flag) + 2u);
                                const bool small = c.r[v0].d[0] < 2u;
                                g.cycles(4);
                                if (small) {
                                    c.r[v1].d[0] = g.read16(static_cast<std::uint32_t>(flag) + 6u);
                                    g.cycles(1);
                                }
                            }
                        }
                        c.r[v0].d[0] = c.r[v1].d[0] & 0xFFFFu;
                        set32(c.r[v1], c.r[v0].w[0] << 4);
                        set32(c.r[a1], c.r[v1].w[0] + static_cast<std::uint32_t>(object));
                        set32(c.r[v0], static_cast<std::uint32_t>(count) + 1u);
                        c.r[a0].d[0] = g.read8(c.r[a1].w[0] + 17492u);
                        set32(c.r[v1], c.r[a1].w[0] + 17492u);
                        set32(c.r[v1], c.r[v1].w[0] + c.r[a0].w[0]);
                        set32(c.r[a0], c.r[a0].w[0] + 1u);
                        g.write8(c.r[a1].w[0] + 17492u, c.r[a0].w[0]);
                        g.write8(c.r[v1].w[0] + 1u, static_cast<std::uint32_t>(count));
                        set32(c.r[v1], g.read32(static_cast<std::uint32_t>(object) + 1156u));
                        count = c.r[v0].d[0] & 0xFFFFu;
                        set32(c.r[v0], g.read32(c.r[v1].w[0] + 8u));
                        c.r[v0].d[0] = count < c.r[v0].d[0] ? 1u : 0u;
                        g.cycles(16);
                        again = c.r[v0].d[0] != 0u;
                        if (again) co_await g.loop(0x002A7F80u);
                    } while (again);
                }
            }
            g.cycles(2);
            set32(c.r[a0], static_cast<std::uint32_t>(object) + 15104u);
            co_await g.invoke(0x0028F6B0u, 0x002A8070u);
            set32(c.r[a0], static_cast<std::uint32_t>(object) + 192u);
            c.r[a1].d[0] = 0u;
            g.cycles(4);
            c.r[a2].d[0] = 0u;
            co_await g.invoke(0x001F6D90u, 0x002A8080u);
            set32(c.r[v0], 1u);
            g.cycles(3);
            g.write8(static_cast<std::uint32_t>(object) + 16609u, c.r[v0].w[0]);
            co_await g.loop(0x002A7E98u);
            goto L_002A7E98;
        }
    }
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_002A7940 (luchador en a0, bytes en a1 y a2): por cada bit puesto de a1[1] (2,4,8,16,64,128), a1[2] (1,2,4),
// a2[0] (4,32,64), a2[1] (64) y a2[2] (4) llama a 002B3CE0(self + 16224, n) con f12 = -1.0.
Task func_002A7940(Guest &g) {
    Cpu &c = *g.c;
    struct Step {
        std::uint32_t mask, id, ret, loop, base, next;
    };
    // base/next: de donde sale el byte del paso siguiente (1 = a1, 2 = a2; 0 = no se lee mas).
    static constexpr Step steps[] = {
        {2u, 1u, 0x002A7A90u, 0x002A7974u, 1u, 1u},    {4u, 2u, 0x002A7AACu, 0x002A7988u, 1u, 1u},
        {8u, 3u, 0x002A7AC8u, 0x002A799Cu, 1u, 1u},    {16u, 4u, 0x002A7AE4u, 0x002A79B0u, 1u, 1u},
        {64u, 5u, 0x002A7B00u, 0x002A79C4u, 1u, 1u},   {128u, 6u, 0x002A7B1Cu, 0x002A79D8u, 1u, 2u},
        {1u, 7u, 0x002A7B38u, 0x002A79ECu, 1u, 2u},    {2u, 8u, 0x002A7B54u, 0x002A7A00u, 1u, 2u},
        {4u, 9u, 0x002A7B70u, 0x002A7A14u, 2u, 0u},    {4u, 10u, 0x002A7B8Cu, 0x002A7A28u, 2u, 0u},
        {32u, 12u, 0x002A7BA8u, 0x002A7A3Cu, 2u, 0u},  {64u, 11u, 0x002A7BC4u, 0x002A7A50u, 2u, 1u},
        {64u, 13u, 0x002A7BE0u, 0x002A7A64u, 2u, 2u},  {4u, 14u, 0x002A7BFCu, 0x002A7A74u, 0u, 0u},
    };
    c.r[v1].d[0] = g.read8(c.r[a1].w[0] + 1u);
    const std::uint32_t object = c.r[a0].w[0];
    const std::uint32_t first = c.r[a1].w[0];
    const std::uint32_t second = c.r[a2].w[0];
    g.cycles(12);
    for (std::size_t i = 0; i < std::size(steps); ++i) {
        const Step &step = steps[i];
        c.r[v1].d[0] &= step.mask;
        c.r[v1].d[0] = 0u < c.r[v1].d[0] ? 1u : 0u;
        if (i != 0) g.cycles(4);
        const std::uint32_t source = (step.base == 1u ? first : second) + step.next;
        if (c.r[v1].d[0] != 0u) {
            c.r[v0].sd[0] = static_cast<std::int32_t>(0xBF800000u);
            set32(c.r[a0], object + 16224u);
            c.f[12] = c.r[v0].w[0];
            g.cycles(5);
            set32(c.r[a1], step.id);
            co_await g.invoke(0x002B3CE0u, step.ret);
            g.cycles(2);
            if (step.base != 0u) c.r[v1].d[0] = g.read8(source);
            co_await g.loop(step.loop);
        } else if (step.base != 0u) {
            c.r[v1].d[0] = g.read8(source);
            g.cycles(1);
        }
    }
    g.cycles(2);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_002ABBD0 (id en a0): si el byte de combate::control_bloqueado esta en 0, lee el halfword de 0x00512E88 + id*24 y,
// por cada bit puesto (32768, 4096, 16384, 8192, 1024, 256, 2048, 512), llama a 00135C90 y a 0013CB10 sobre
// v0 + id*336 + desplazamiento. Devuelve el mayor de los halfwords que da 0013CB10, o 0.
Task func_002ABBD0(Guest &g) {
    Cpu &c = *g.c;
    struct Step {
        std::uint32_t mask, ret_record, ret_value, offset, loop;
    };
    static constexpr Step steps[] = {
        {32768u, 0x002ABC8Cu, 0x002ABCACu, 332u, 0x002ABC20u}, {4096u, 0x002ABCCCu, 0x002ABCECu, 316u, 0x002ABC2Cu},
        {16384u, 0x002ABD10u, 0x002ABD30u, 324u, 0x002ABC38u}, {8192u, 0x002ABD54u, 0x002ABD74u, 340u, 0x002ABC44u},
        {1024u, 0x002ABD98u, 0x002ABDB8u, 348u, 0x002ABC50u},  {256u, 0x002ABDDCu, 0x002ABDFCu, 356u, 0x002ABC5Cu},
        {2048u, 0x002ABE20u, 0x002ABE40u, 364u, 0x002ABC68u},  {512u, 0x002ABE64u, 0x002ABE84u, 372u, 0x002ABC74u},
    };
    std::uint64_t id = 0u;
    std::uint64_t flags = 0u;
    std::uint64_t best = 0u;
    set32(c.r[v0], g.read32(c.r[gp].w[0] - 28968u));
    c.r[v0].d[0] = g.read8(c.r[v0].w[0] + combate::control_bloqueado);
    g.cycles(9);
    if (c.r[v0].d[0] == 0u) {
        id = c.r[a0].d[0] & 0xFFFFu;
        c.r[v0].sd[0] = 0x00510000;
        set32(c.r[v1], static_cast<std::uint32_t>(id) << 1);
        set32(c.r[v0], c.r[v0].w[0] + 11912u);
        set32(c.r[v1], c.r[v1].w[0] + static_cast<std::uint32_t>(id));
        set32(c.r[v1], c.r[v1].w[0] << 3);
        set32(c.r[v0], c.r[v0].w[0] + c.r[v1].w[0]);
        flags = g.read16(c.r[v0].w[0]);
        c.r[v0].d[0] = flags & steps[0].mask;
        g.cycles(11);
        for (std::size_t i = 0; i < std::size(steps); ++i) {
            const Step &step = steps[i];
            if (i != 0) {
                c.r[v0].d[0] = flags & step.mask;
                g.cycles(3);
            }
            if (c.r[v0].d[0] == 0u) continue;
            g.cycles(2);
            co_await g.invoke(0x00135C90u, step.ret_record);
            set32(c.r[v1], static_cast<std::uint32_t>(id) << 3);
            set32(c.r[a0], c.r[v1].w[0] - static_cast<std::uint32_t>(id));
            set32(c.r[v1], c.r[a0].w[0] << 2);
            set32(c.r[v1], c.r[v1].w[0] - c.r[a0].w[0]);
            set32(c.r[v1], c.r[v1].w[0] << 4);
            set32(c.r[v0], c.r[v0].w[0] + c.r[v1].w[0]);
            g.cycles(8);
            set32(c.r[a0], c.r[v0].w[0] + step.offset);
            co_await g.invoke(0x0013CB10u, step.ret_value);
            bool keep;
            if (i == 0) {
                c.r[v0].d[0] &= 0xFFFFu;
                keep = 0 < c.r[v0].sd[0];
                g.cycles(4);
            } else {
                c.r[v1].d[0] = c.r[v0].d[0] & 0xFFFFu;
                c.r[v0].d[0] = best & 0xFFFFu;
                keep = c.r[v0].sd[0] < c.r[v1].sd[0];
                g.cycles(5);
            }
            if (keep) {
                g.cycles(2);
                best = i == 0 ? c.r[v0].d[0] : c.r[v1].d[0];
            }
            co_await g.loop(step.loop);
        }
        g.cycles(2);
        c.r[v0].d[0] = best;
    } else {
        g.cycles(2);
        c.r[v0].d[0] = 0u;
    }
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_0029F7F0 (luchador en a0, otro en a1, a2, puntero en a3): escribe a1 = 1 en +16912 y solo sigue con
// id_personaje < 29. Con las acciones 512, 2049..2053 o 2305 y combate::sin_entrada llama a 003C1AD0 con los datos de
// +17428..+17468. Llama a 0013EF70 y 002B43A0; con a2 != 0 aplica factores al +16224 del otro (002B42E0, 002B42D0,
// 003B5210) y vuelve a llamar a 002B42E0 y 0013EF70. Marca +16956 o +16955.
Task func_0029F7F0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = static_cast<std::uint32_t>(self);
    std::uint64_t source = 0u;
    std::uint64_t apply = 0u;
    std::uint64_t other = 0u;
    std::uint32_t scale = 0u;
    other = c.r[a1].d[0];
    set32(c.r[a1], 1u);
    apply = c.r[a2].d[0];
    g.write8(c.r[a0].w[0] + 16912u, c.r[a1].w[0]);
    c.r[a0].d[0] = g.read16(c.r[a0].w[0] + luchador::id_personaje);
    c.r[v1].d[0] = c.r[a0].sd[0] < 29 ? 1u : 0u;
    g.cycles(16);
    {
        const bool below = c.r[v1].d[0] != 0u;
        source = c.r[a3].d[0];
        if (below) {
            g.cycles(2);
            c.r[v1].d[0] = 0u;
            co_await g.loop(0x0029F848u);
        } else {
            const bool low = c.r[a0].sd[0] < 38;
            g.cycles(3);
            if (low) {
                g.cycles(2);
                c.r[v1].d[0] = c.r[a1].d[0] & 0xFFFFu;
            } else {
                c.r[v1].d[0] = 2u;
                g.cycles(1);
            }
        }
    }
    c.r[v1].d[0] &= 0xFFFFu;
    g.cycles(3);
    if (c.r[v1].d[0] == 0u) {
        c.r[a0].d[0] = g.read16(object + luchador::accion);
        set32(c.r[v1], accion_luchador::ataque);
        g.cycles(4);
        if (c.r[a0].d[0] != c.r[v1].d[0]) {
            for (const std::uint32_t action : {2053u, 2051u, 2049u, 2052u, 2050u, 2305u}) {
                set32(c.r[v1], action);
                g.cycles(3);
                if (c.r[a0].d[0] == c.r[v1].d[0]) break;
            }
            if (c.r[a0].d[0] != c.r[v1].d[0]) {
                g.cycles(2);
                goto L_0029F914;
            }
        }
        set32(c.r[a1], g.read32(c.r[gp].w[0] - 28968u));
        c.r[v1].d[0] = g.read8(c.r[a1].w[0] + combate::sin_entrada);
        g.cycles(4);
        if (c.r[v1].d[0] != 0u) {
            c.r[a0].d[0] = g.read16(object + 17428u);
            c.r[v1].d[0] = 0xFFFFu;
            g.cycles(4);
            if (c.r[a0].d[0] != c.r[v1].d[0]) {
                set32(c.r[a0], c.r[a1].w[0] + combate::camara_pelea);
                c.r[a2].d[0] = g.read16(object + 17430u);
                c.r[a1].d[0] = g.read16(object + 17428u);
                c.f[12] = g.read32(object + 17436u);
                c.r[a3].d[0] = g.read8(object + 17432u);
                c.f[13] = g.read32(object + 17440u);
                c.r[t1].d[0] = g.read8(object + 17452u);
                c.f[14] = g.read32(object + 17444u);
                c.f[15] = g.read32(object + 17448u);
                c.f[16] = g.read32(object + 17456u);
                c.f[17] = g.read32(object + 17460u);
                c.f[18] = g.read32(object + 17464u);
                c.f[19] = g.read32(object + 17468u);
                g.cycles(15);
                c.r[t0].d[0] = self;
                co_await g.invoke(0x003C1AD0u, 0x0029F910u);
                g.write8(object + 17432u, 0u);
                g.cycles(1);
            }
        }
    L_0029F914:
        g.cycles(2);
        if (source == 0u) goto L_0029FA78;
        c.r[a0].d[0] = g.read16(static_cast<std::uint32_t>(source) + 424u);
        set32(c.r[v1], 1u);
        g.cycles(4);
        if (c.r[a0].d[0] != c.r[v1].d[0]) {
            c.f[12] = g.read32(static_cast<std::uint32_t>(source) + 420u);
            c.f[13] = g.read32(static_cast<std::uint32_t>(source) + 416u);
            g.cycles(4);
            c.r[a0].d[0] = self;
            co_await g.invoke(0x0013EF70u, 0x0029F93Cu);
        }
    }
    L_0029F93C:
        set32(c.r[v1], g.read32(c.r[gp].w[0] - 28968u));
        g.cycles(1);
    L_0029F940:
        c.r[v1].d[0] = g.read8(c.r[v1].w[0] + 2228u);
        g.cycles(3);
        if (c.r[v1].d[0] != 0u) goto L_0029F97C;
        c.f[12] = 0u;
        g.cycles(3);
        if (source == 0u) goto L_0029FAA0;
        c.r[v0].d[0] = g.read8(static_cast<std::uint32_t>(source) + 352u);
        g.cycles(3);
        if (c.r[v0].d[0] != 0u) {
            c.r[v0].sd[0] = 0x00470000;
            const std::uint32_t factor = g.read32(static_cast<std::uint32_t>(source) + 368u);
            c.f[0] = g.read32(c.r[v0].w[0] - 1376u);
            c.f[12] = fp::ee::mul(c.fcr31, c.f[0], factor);
            g.cycles(4);
        }
    L_0029F974:
        g.cycles(2);
        set32(c.r[a0], object + luchador::estado);
        co_await g.invoke(0x002B43A0u, 0x0029F97Cu);
    L_0029F97C:
        g.cycles(2);
        if (apply != 0u) {
            set32(c.r[v0], g.read32(c.r[gp].w[0] - 28968u));
            c.r[v0].d[0] = g.read8(c.r[v0].w[0] + combate::golpes_anulados);
            g.cycles(4);
            const bool blocked = c.r[v0].d[0] != 0u;
            scale = g.read32(object + luchador::estado);
            if (!blocked) {
                g.cycles(2);
                c.f[12] = scale;
                co_await g.invoke(0x002B36D0u, 0x0029F99Cu);
                c.r[v0].sd[0] = 0x3F800000;
                set32(c.r[a0], static_cast<std::uint32_t>(other) + 16224u);
                g.cycles(5);
                c.f[12] = fp::ee::mul(c.fcr31, c.f[0], c.r[v0].w[0]);
                co_await g.invoke(0x002B42E0u, 0x0029F9B0u);
                g.cycles(2);
                c.f[12] = scale;
                co_await g.invoke(0x002B3670u, 0x0029F9B8u);
                scale = c.f[0];
                c.r[v0].sd[0] = 0x3F800000;
                c.f[0] = c.r[v0].w[0];
                set32(c.r[a0], static_cast<std::uint32_t>(other) + 16224u);
                g.cycles(6);
                c.f[12] = fp::ee::mul(c.fcr31, scale, c.f[0]);
                co_await g.invoke(0x002B42D0u, 0x0029F9D0u);
                c.r[v0].sd[0] = 0x4F000000;
                c.f[0] = c.r[v0].w[0];
                fpu_compare(c, fp::key(c.f[0]) <= fp::key(scale));
                g.cycles(6);
                if ((c.fcr31 & kFpuCondition) == 0) {
                    c.f[0] = fp::cvt_w_s(scale);
                    set32(c.r[a1], c.f[0]);
                    g.cycles(4);
                    c.r[a1].d[0] &= 0xFFFFu;
                } else {
                    c.f[0] = fp::ee::sub(c.fcr31, scale, c.f[0]);
                    c.r[v0].sd[0] = static_cast<std::int32_t>(0x80000000u);
                    c.f[0] = fp::cvt_w_s(c.f[0]);
                    set32(c.r[a1], c.f[0]);
                    c.r[a1].d[0] |= c.r[v0].d[0];
                    c.r[a1].d[0] &= 0xFFFFu;
                    g.cycles(7);
                }
                g.cycles(2);
                set32(c.r[a0], static_cast<std::uint32_t>(other) + 16532u);
                co_await g.invoke(0x003B5210u, 0x0029FA1Cu);
            }
            c.f[12] = 0u;
            g.cycles(3);
            set32(c.r[a0], object + luchador::estado);
            co_await g.invoke(0x002B42E0u, 0x0029FA28u);
            c.r[v0].sd[0] = 0x00470000;
            c.f[12] = g.read32(c.r[v0].w[0] - 1968u);
            c.r[v0].sd[0] = 0x00470000;
            c.f[13] = g.read32(c.r[v0].w[0] - 1976u);
            g.cycles(6);
            c.r[a0].d[0] = self;
            co_await g.invoke(0x0013EF70u, 0x0029FA40u);
        }
        set32(c.r[a0], 1u);
        g.cycles(3);
        {
            const bool none = source == 0u;
            c.r[a1].d[0] = 1u;
            if (!none) {
                c.r[v1].d[0] = g.read8(static_cast<std::uint32_t>(source) + 352u);
                g.cycles(3);
                if (c.r[v1].d[0] != 0u) {
                    g.write8(object + 16956u, c.r[a0].w[0]);
                    c.r[a1].d[0] = 0u;
                    g.cycles(2);
                }
            }
        }
        g.cycles(2);
        if (c.r[a1].d[0] != 0u) {
            set32(c.r[v1], 1u);
            g.cycles(3);
            g.write8(object + 16955u, c.r[v1].w[0]);
            co_await g.loop(0x0029FA68u);
        }
        g.cycles(2);
        g.cycles(7);
        co_return c.r[v0].d[0];
    L_0029FA78:
        c.r[a0].d[0] = g.read16(object + luchador::estado + estado_luchador::ataque_freno_activo);
        set32(c.r[v1], 1u);
        g.cycles(4);
        if (c.r[a0].d[0] == c.r[v1].d[0]) {
            co_await g.loop(0x0029F93Cu);
            goto L_0029F93C;
        }
        c.f[12] = g.read32(object + luchador::estado + estado_luchador::ataque_freno_duracion);
        c.f[13] = g.read32(object + luchador::estado + estado_luchador::ataque_freno_escala);
        g.cycles(4);
        c.r[a0].d[0] = self;
        co_await g.invoke(0x0013EF70u, 0x0029FA98u);
        g.cycles(2);
        set32(c.r[v1], g.read32(c.r[gp].w[0] - 28968u));
        co_await g.loop(0x0029F940u);
        goto L_0029F940;
    L_0029FAA0:
        c.r[v1].d[0] = g.read16(object + luchador::accion);
        set32(c.r[v0], 2053u);
        g.cycles(4);
        {
            const bool first = c.r[v1].d[0] == c.r[v0].d[0];
            c.f[12] = g.read32(object + luchador::estado);
            if (!first) {
                for (const std::uint32_t action : {2052u, 2051u, 2050u, 2049u}) {
                    set32(c.r[v0], action);
                    g.cycles(3);
                    if (c.r[v1].d[0] == c.r[v0].d[0]) break;
                }
                if (c.r[v1].d[0] != c.r[v0].d[0]) {
                    g.cycles(2);
                    c.r[v0].sd[0] = 0x00470000;
                    c.f[0] = g.read32(c.r[v0].w[0] - 1368u);
                    g.cycles(3);
                    c.f[12] = fp::ee::mul(c.fcr31, c.f[12], c.f[0]);
                    co_await g.loop(0x0029F974u);
                    goto L_0029F974;
                }
            }
        }
        c.r[v0].sd[0] = 0x00470000;
        c.f[0] = g.read32(c.r[v0].w[0] - 1376u);
        g.cycles(4);
        c.f[12] = fp::ee::mul(c.fcr31, c.f[12], c.f[0]);
        co_await g.loop(0x0029F974u);
        goto L_0029F974;
}

// FUN_002A4B90 (luchador en a0): con id_personaje < 29 descuenta a ventana_guardia_justa, a pausa_guardia_justa y
// al flotante +16900 el paso dt, multiplicado por los factores de 0046FEB8/0046FEB0/0046FEE0 segun lo que devuelva
// 002B3C50 con los indices 11, 10 y 15; ninguno baja de 0.
Task func_002A4B90(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = c.r[a0].w[0];
    std::uint32_t fp20 = 0;
    c.r[a0].d[0] = g.read16(self + luchador::id_personaje);
    c.r[v1].d[0] = c.r[a0].sd[0] < 29 ? 1 : 0;
    g.cycles(9);
    if (c.r[v1].d[0] != 0) {
        g.cycles(2);
        c.r[v1].d[0] = 0;
        co_await g.loop(0x002A4BCCu);
    } else {
        c.r[at].d[0] = c.r[a0].sd[0] < 38 ? 1 : 0;
        g.cycles(3);
        if (c.r[at].d[0] != 0) {
            g.cycles(2);
            c.r[v1].d[0] = 1;
        } else {
            c.r[v1].d[0] = 2;
            g.cycles(1);
        }
    }
    c.r[v1].d[0] &= 65535u;
    g.cycles(3);
    if (c.r[v1].d[0] == 0) {
        c.f[1] = g.read32(self + luchador::ventana_guardia_justa);
        c.f[0] = 0;
        fpu_compare(c, fp::key(c.f[1]) == fp::key(c.f[0]));
        g.cycles(6);
        if (!(c.fcr31 & kFpuCondition)) goto L_002A4D30;
    L_002A4BF0:
        c.r[a0].d[0] = g.read16(self + luchador::accion);
        set32(c.r[v1], accion_luchador::golpe_en_guardia);
        g.cycles(4);
        if (c.r[a0].d[0] != c.r[v1].d[0]) {
            set32(c.r[v1], accion_luchador::guardia_justa);
            g.cycles(3);
            if (c.r[a0].d[0] != c.r[v1].d[0]) {
                set32(c.r[v1], 271u);
                g.cycles(3);
                if (c.r[a0].d[0] == c.r[v1].d[0]) goto L_002A4CA4;
                g.cycles(2);
                c.f[1] = g.read32(self + luchador::pausa_guardia_justa);
                goto L_002A4C2C;
            }
        }
        g.cycles(2);
        g.write32(self + luchador::pausa_guardia_justa, 0);
        goto L_002A4CA4;
    L_002A4C2C:
        c.f[0] = 0;
        fpu_compare(c, fp::key(c.f[1]) == fp::key(c.f[0]));
        g.cycles(5);
        if (!(c.fcr31 & kFpuCondition)) {
            fp20 = g.read32(self + luchador::dt);
            set32(c.r[a0], self + luchador::estado);
            g.cycles(4);
            set32(c.r[a1], 11u);
            co_await g.invoke(0x002B3C50u, 0x002A4C50u);
            g.cycles(2);
            if (c.r[v0].d[0] == 0) {
                set32(c.r[a0], self + luchador::estado);
                g.cycles(3);
                set32(c.r[a1], 10u);
                co_await g.invoke(0x002B3C50u, 0x002A4DC8u);
                g.cycles(2);
                if (c.r[v0].d[0] != 0) {
                    set32(c.r[v0], 0x00470000u);
                    c.f[0] = g.read32(c.r[v0].w[0] - 336);
                    g.cycles(4);
                    fp20 = fp::ee::mul(c.fcr31, fp20, c.f[0]);
                }
                co_await g.loop(0x002A4C64u);
            } else {
                set32(c.r[v0], 0x00470000u);
                c.f[0] = g.read32(c.r[v0].w[0] - 328);
                fp20 = fp::ee::mul(c.fcr31, fp20, c.f[0]);
                g.cycles(3);
            }
            set32(c.r[a0], self + luchador::estado);
            g.cycles(3);
            set32(c.r[a1], 15u);
            co_await g.invoke(0x002B3C50u, 0x002A4C70u);
            g.cycles(2);
            if (c.r[v0].d[0] != 0) {
                set32(c.r[v1], 0x00470000u);
                c.f[0] = g.read32(c.r[v1].w[0] - 288);
                fp20 = fp::ee::mul(c.fcr31, fp20, c.f[0]);
                g.cycles(3);
            }
            c.f[1] = g.read32(self + luchador::pausa_guardia_justa);
            c.f[0] = 0;
            c.f[1] = fp::ee::sub(c.fcr31, c.f[1], fp20);
            fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
            g.cycles(7);
            g.write32(self + luchador::pausa_guardia_justa, c.f[1]);
            if (c.fcr31 & kFpuCondition) {
                g.write32(self + luchador::pausa_guardia_justa, c.f[0]);
                g.cycles(1);
            }
        }
    L_002A4CA4:
        c.f[1] = g.read32(self + 16900);
        c.f[0] = 0;
        fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
        g.cycles(6);
        if (c.fcr31 & kFpuCondition) {
            g.cycles(1);
            g.cycles(4);
            co_return c.r[v0].d[0];
        }
        fp20 = g.read32(self + luchador::dt);
        set32(c.r[a0], self + luchador::estado);
        g.cycles(4);
        set32(c.r[a1], 11u);
        co_await g.invoke(0x002B3C50u, 0x002A4CCCu);
        g.cycles(2);
        if (c.r[v0].d[0] == 0) {
            set32(c.r[a0], self + luchador::estado);
            g.cycles(3);
            set32(c.r[a1], 10u);
            co_await g.invoke(0x002B3C50u, 0x002A4DECu);
            g.cycles(2);
            if (c.r[v0].d[0] != 0) {
                set32(c.r[v0], 0x00470000u);
                c.f[0] = g.read32(c.r[v0].w[0] - 336);
                g.cycles(4);
                fp20 = fp::ee::mul(c.fcr31, fp20, c.f[0]);
            }
            co_await g.loop(0x002A4CE0u);
        } else {
            set32(c.r[v0], 0x00470000u);
            c.f[0] = g.read32(c.r[v0].w[0] - 328);
            fp20 = fp::ee::mul(c.fcr31, fp20, c.f[0]);
            g.cycles(3);
        }
        set32(c.r[a0], self + luchador::estado);
        g.cycles(3);
        set32(c.r[a1], 15u);
        co_await g.invoke(0x002B3C50u, 0x002A4CECu);
        g.cycles(2);
        if (c.r[v0].d[0] != 0) {
            set32(c.r[v1], 0x00470000u);
            c.f[0] = g.read32(c.r[v1].w[0] - 288);
            fp20 = fp::ee::mul(c.fcr31, fp20, c.f[0]);
            g.cycles(3);
        }
        c.f[1] = g.read32(self + 16900);
        c.f[0] = 0;
        c.f[1] = fp::ee::sub(c.fcr31, c.f[1], fp20);
        fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
        g.cycles(7);
        g.write32(self + 16900, c.f[1]);
        if (!(c.fcr31 & kFpuCondition)) {
            g.cycles(1);
            g.cycles(4);
            co_return c.r[v0].d[0];
        }
        g.write32(self + 16900, c.f[0]);
        g.cycles(3);
        g.cycles(4);
        co_return c.r[v0].d[0];
    L_002A4D30:
        fp20 = g.read32(self + luchador::dt);
        set32(c.r[a0], self + luchador::estado);
        g.cycles(4);
        set32(c.r[a1], 11u);
        co_await g.invoke(0x002B3C50u, 0x002A4D40u);
        g.cycles(2);
        if (c.r[v0].d[0] == 0) {
            set32(c.r[a0], self + luchador::estado);
            g.cycles(3);
            set32(c.r[a1], 10u);
            co_await g.invoke(0x002B3C50u, 0x002A4DA4u);
            g.cycles(2);
            if (c.r[v0].d[0] != 0) {
                set32(c.r[v0], 0x00470000u);
                c.f[0] = g.read32(c.r[v0].w[0] - 336);
                g.cycles(4);
                fp20 = fp::ee::mul(c.fcr31, fp20, c.f[0]);
            }
            co_await g.loop(0x002A4D54u);
        } else {
            set32(c.r[v0], 0x00470000u);
            c.f[0] = g.read32(c.r[v0].w[0] - 328);
            fp20 = fp::ee::mul(c.fcr31, fp20, c.f[0]);
            g.cycles(3);
        }
        set32(c.r[a0], self + luchador::estado);
        g.cycles(3);
        set32(c.r[a1], 15u);
        co_await g.invoke(0x002B3C50u, 0x002A4D60u);
        g.cycles(2);
        if (c.r[v0].d[0] != 0) {
            set32(c.r[v1], 0x00470000u);
            c.f[0] = g.read32(c.r[v1].w[0] - 288);
            fp20 = fp::ee::mul(c.fcr31, fp20, c.f[0]);
            g.cycles(3);
        }
        c.f[1] = g.read32(self + luchador::ventana_guardia_justa);
        c.f[0] = 0;
        c.f[1] = fp::ee::sub(c.fcr31, c.f[1], fp20);
        fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
        g.cycles(7);
        g.write32(self + luchador::ventana_guardia_justa, c.f[1]);
        if (c.fcr31 & kFpuCondition) {
            g.cycles(2);
            g.write32(self + luchador::ventana_guardia_justa, c.f[0]);
        }
        co_await g.loop(0x002A4BF0u);
        goto L_002A4BF0;
    }
    g.cycles(1);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_0029C340 (luchador en a0): si accion coincide con alguno de los tres valores de 16 bits en gp-30492, gp-30488 o
// gp-30484, antes llama a 002A5FC0 (tercero) o a 0029F3F0 (los otros dos). Si la parte entera de tiempo_accion no es
// menor que el entero de 16 bits en 0046F958 pone +15108 a 0. Llama a 0029DFB0 con 8.0 y el entero de 0046F868 como
// flotantes y, segun lo que devuelva y sus bytes, a 0029BA40, 0029DE50, a la rutina de la accion (263..266) o a
// 0029CE40 y 0028F6B0.
Task fighter_update_dash_0029C340(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t whole = c.r[a0].d[0];
    const std::uint32_t self = static_cast<std::uint32_t>(whole);
    c.r[v1].d[0] = g.read16(self + luchador::accion);
    c.r[v0].d[0] = g.read16(c.r[gp].w[0] - 30492);
    g.cycles(7);
    if (c.r[v0].d[0] == c.r[v1].d[0]) goto L_0029C544;
    c.r[v0].d[0] = g.read16(c.r[gp].w[0] - 30488);
    g.cycles(3);
    if (c.r[v0].d[0] == c.r[v1].d[0]) goto L_0029C544;
    c.r[v0].d[0] = g.read16(c.r[gp].w[0] - 30484);
    g.cycles(3);
    if (c.r[v0].d[0] == c.r[v1].d[0]) {
        g.cycles(2);
        co_await g.invoke(0x002A5FC0u, 0x0029C37Cu);
    }
    c.f[1] = g.read32(self + luchador::tiempo_accion);
    g.cycles(1);
L_0029C380:
    set32(c.r[v0], 0x4F000000u);
    c.f[0] = c.r[v0].w[0];
    fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[1]));
    g.cycles(6);
    if (!(c.fcr31 & kFpuCondition)) {
        c.f[0] = fp::cvt_w_s(c.f[1]);
        set32(c.r[a0], c.f[0]);
        g.cycles(4);
        c.r[a0].d[0] &= 65535u;
    } else {
        c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x80000000u);
        c.f[0] = fp::cvt_w_s(c.f[0]);
        set32(c.r[a0], c.f[0]);
        c.r[a0].d[0] |= c.r[v0].d[0];
        c.r[a0].d[0] &= 65535u;
        g.cycles(7);
    }
    g.cycles(2);
    c.f[0] = c.r[a0].w[0];
    g.cycles(3);
    c.f[1] = fp::cvt_s_w(c.f[0]);
    set32(c.r[v0], 0x00470000u);
    c.r[v0].d[0] = g.read16(c.r[v0].w[0] - 1704);
    g.cycles(4);
    c.f[0] = c.r[v0].w[0];
    g.cycles(3);
    c.f[0] = fp::cvt_s_w(c.f[0]);
    fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
    g.cycles(3);
    if (!(c.fcr31 & kFpuCondition)) {
        g.cycles(2);
        g.write8(self + 15108, 0);
        co_await g.loop(0x0029C438u);
    }
    set32(c.r[v0], 0x00470000u);
    c.r[v0].d[0] = g.read16(c.r[v0].w[0] - 1944);
    g.cycles(4);
    c.f[0] = c.r[v0].w[0];
    g.cycles(3);
    c.f[13] = fp::cvt_s_w(c.f[0]);
    set32(c.r[v0], 0x41000000u);
    c.f[12] = c.r[v0].w[0];
    g.cycles(4);
    c.r[a0].d[0] = whole;
    co_await g.invoke(0x0029DFB0u, 0x0029C480u);
    g.cycles(2);
    if (c.r[v0].d[0] == 0) goto L_0029C5A0;
    c.r[v1].d[0] = g.read8(self + luchador::toca_suelo);
    g.cycles(3);
    if (c.r[v1].d[0] != 0) {
        g.cycles(2);
        c.r[v1].d[0] = 1;
        co_await g.loop(0x0029C4B0u);
    } else {
        c.r[v1].d[0] = g.read8(self + 17218);
        g.cycles(3);
        if (c.r[v1].d[0] == 0) goto L_0029C56C;
        c.r[v1].d[0] = g.read8(self + 17298);
        g.cycles(3);
        if (c.r[v1].d[0] == 0) goto L_0029C56C;
        c.r[v1].d[0] = 1;
        g.cycles(1);
    }
L_0029C4B0:
    c.r[v1].d[0] &= 255u;
    g.cycles(3);
    if (c.r[v1].d[0] == 0) {
        g.cycles(2);
        c.r[a0].d[0] = whole;
        co_await g.invoke(0x0029BA40u, 0x0029C57Cu);
        g.cycles(2);
        co_await g.loop(0x0029C53Cu);
    } else {
        c.r[v1].d[0] = g.read8(self + 17808);
        g.cycles(3);
        if (c.r[v1].d[0] == 0) {
            set32(c.r[v0], 0x40800000u);
            c.r[a0].d[0] = whole;
            c.f[12] = c.r[v0].w[0];
            g.cycles(5);
            c.r[a1].d[0] = 0;
            co_await g.invoke(0x0029DE50u, 0x0029C598u);
            g.cycles(2);
            co_await g.loop(0x0029C53Cu);
        } else {
            c.r[a0].d[0] = g.read16(self + luchador::accion);
            set32(c.r[v1], accion_luchador::embestida_lateral_abajo);
            g.cycles(4);
            if (c.r[a0].d[0] != c.r[v1].d[0]) {
                set32(c.r[v1], accion_luchador::embestida_lateral_arriba);
                g.cycles(3);
                if (c.r[a0].d[0] != c.r[v1].d[0]) {
                    set32(c.r[v1], 264u);
                    g.cycles(3);
                    if (c.r[a0].d[0] != c.r[v1].d[0]) {
                        set32(c.r[v1], 263u);
                        g.cycles(3);
                        if (c.r[a0].d[0] != c.r[v1].d[0]) {
                            g.cycles(2);
                        } else {
                            g.cycles(2);
                            c.r[a0].d[0] = whole;
                            co_await g.invoke(0x0029CCA0u, 0x0029C50Cu);
                            g.cycles(2);
                        }
                    } else {
                        g.cycles(2);
                        c.r[a0].d[0] = whole;
                        co_await g.invoke(0x0029CA60u, 0x0029C51Cu);
                        g.cycles(2);
                    }
                } else {
                    g.cycles(2);
                    c.r[a0].d[0] = whole;
                    co_await g.invoke(0x0029C820u, 0x0029C52Cu);
                    g.cycles(2);
                }
            } else {
                g.cycles(2);
                c.r[a0].d[0] = whole;
                co_await g.invoke(0x0029C5E0u, 0x0029C53Cu);
            }
        }
    }
    g.cycles(2);
    g.cycles(3);
    co_return c.r[v0].d[0];
L_0029C544:
    set32(c.r[v0], 0x3F800000u);
    c.f[12] = c.r[v0].w[0];
    g.cycles(4);
    c.r[a0].d[0] = whole;
    co_await g.invoke(0x0029F3F0u, 0x0029C554u);
    g.cycles(2);
    c.f[1] = g.read32(self + luchador::tiempo_accion);
    co_await g.loop(0x0029C380u);
    goto L_0029C380;
L_0029C56C:
    g.cycles(2);
    c.r[v1].d[0] = 0;
    co_await g.loop(0x0029C4B0u);
    goto L_0029C4B0;
L_0029C5A0:
    g.cycles(2);
    c.r[a0].d[0] = whole;
    co_await g.invoke(0x0029CE40u, 0x0029C5A8u);
    g.cycles(2);
    if (c.r[v0].d[0] != 0) {
        c.r[v1].d[0] = g.read8(self + 15108);
        g.cycles(3);
        if (c.r[v1].d[0] != 0) {
            g.cycles(2);
            set32(c.r[a0], self + 15104);
            co_await g.invoke(0x0028F6B0u, 0x0029C5C4u);
            g.cycles(2);
            g.write8(self + 15108, 0);
            co_await g.loop(0x0029C53Cu);
            g.cycles(2);
            g.cycles(3);
            co_return c.r[v0].d[0];
        }
    }
    g.cycles(1);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

}  // namespace

// Lote 26 (2026-12-14, pc1).
namespace {

// FUN_002AA6B0 (self en a0): seis limites de angulo en gp-30412..-30392, cada uno llevado a [-pi, pi] con una vuelta de
// 0011D2A0 (f12 = angulo corrido, f13 = 2 pi) y comparado con el f0 que devuelve el metodo +8 de la tabla de self (+4).
// Los limites van de a pares: el segundo solo se mira segun el resultado del primero; devuelve 0, 2 o 3 en el par
// 0, 1 o 2, o 1 si ninguno corta.
Task func_002AA6B0(Guest &g) {
    Cpu &c = *g.c;
    constexpr std::uint32_t kPi = 0x40490FDBu, kMinusPi = 0xC0490FDBu, kTwoPi = 0x40C90FDBu;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = static_cast<std::uint32_t>(self);
    // Por limite: desplazamiento desde gp, etiqueta donde se juntan las ramas y retorno del metodo.
    constexpr std::uint32_t kOffset[6] = {30412u, 30408u, 30404u, 30400u, 30396u, 30392u};
    constexpr std::uint32_t kJoin[6] = {0x002AA6F8u, 0x002AA750u, 0x002AA7B0u, 0x002AA808u, 0x002AA868u, 0x002AA8C0u};
    constexpr std::uint32_t kBack[6] = {0x002AA708u, 0x002AA760u, 0x002AA7C0u, 0x002AA818u, 0x002AA878u, 0x002AA8D0u};
    // Comparacion de cada limite (<= o <) y resultado que hace seguir (primero del par) o devolver (segundo).
    constexpr bool kInclusive[6] = {true, false, false, true, true, false};
    constexpr bool kWanted[6] = {false, true, true, false, false, true};
    constexpr std::uint32_t kCode[3] = {0u, 2u, 3u};
    for (int i = 0; i < 6; ++i) {
        std::uint32_t bound = g.read32(c.r[gp].w[0] - kOffset[i]);
        set32(c.r[v0], kPi);
        fpu_compare(c, fp::key(bound) <= fp::key(kPi));
        g.cycles(i == 0 ? 11 : 8);
        if ((c.fcr31 & kFpuCondition) == 0) {
            set32(c.r[v0], kTwoPi);
            c.f[13] = kTwoPi;
            g.cycles(5);
            c.f[12] = fp::ee::add(c.fcr31, kPi, bound);
            co_await g.invoke(0x0011D2A0u, 0x002AA8F8u + 0x50u * i);
            set32(c.r[v0], kPi);
            g.cycles(5);
            bound = fp::ee::sub(c.fcr31, c.f[0], kPi);
            co_await g.loop(kJoin[i]);
        } else {
            set32(c.r[v0], kMinusPi);
            c.f[0] = kMinusPi;
            fpu_compare(c, fp::key(bound) < fp::key(c.f[0]));
            g.cycles(7);
            if ((c.fcr31 & kFpuCondition) != 0) {
                set32(c.r[v0], kTwoPi);
                c.f[13] = kTwoPi;
                g.cycles(5);
                c.f[12] = fp::ee::sub(c.fcr31, bound, kPi);
                co_await g.invoke(0x0011D2A0u, 0x002AA920u + 0x50u * i);
                set32(c.r[v0], kPi);
                g.cycles(5);
                bound = fp::ee::add(c.fcr31, kPi, c.f[0]);
                co_await g.loop(kJoin[i]);
            }
        }
        set32(c.r[t9], g.read32(object + 4u));
        set32(c.r[t9], g.read32(c.r[t9].w[0] + 8u));
        g.cycles(4);
        c.r[a0].d[0] = self;
        co_await g.invoke(c.r[t9].w[0], kBack[i]);
        fpu_compare(c, kInclusive[i] ? fp::key(c.f[0]) <= fp::key(bound) : fp::key(c.f[0]) < fp::key(bound));
        g.cycles(3);
        const bool wanted = ((c.fcr31 & kFpuCondition) != 0) == kWanted[i];
        if ((i & 1) == 0) {
            if (!wanted) ++i;  // el segundo limite del par no se mira
        } else if (wanted) {
            g.cycles(2);
            set32(c.r[v0], kCode[i / 2]);
            g.cycles(5);
            co_return c.r[v0].d[0];
        }
    }
    set32(c.r[v0], 1u);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// Constantes que FUN_002A85D0 escribe en cada objeto de 144 bytes tras su constructor 0021FB40 (tablas en 0x4Cxxxx).
void init_object_002A85D0(Guest &g, std::uint32_t object) {
    g.write32(object + 68u, 0x004CB060u);
    g.write32(object + 128u, 0x004CB074u);
    g.write32(object + 92u, 0x004CB07Cu);
    g.write32(object + 108u, 0x004CB088u);
    g.write32(object + 140u, 0x3F800000u);
    g.write32(object + 68u, 0x004CAFE0u);
    g.write32(object + 128u, 0x004CAFF4u);
    g.write32(object + 92u, 0x004CAFFCu);
    g.write32(object + 108u, 0x004CB008u);
    set32(g.c->r[v0], 0x004CB008u);
    set32(g.c->r[v1], 0x004CAFFCu);
}

// FUN_002A85D0 (self en a0): solo para id_personaje < 29. Crea un objeto de 144 bytes en +16612 (si la tabla de
// 0x45BFA0 da un puntero), otro en +16616 (si 001587B0 devuelve algo) y uno de 60 bytes en +16632 con su bufer en
// +16628. v0 queda como lo dejen las llamadas.
Task func_002A85D0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = static_cast<std::uint32_t>(c.r[a0].d[0]);
    c.r[a0].d[0] = g.read16(c.r[a0].w[0] + luchador::id_personaje);
    c.r[v1].d[0] = c.r[a0].sd[0] < 29 ? 1u : 0u;
    g.cycles(11);
    if (c.r[v1].d[0] != 0u) {
        g.cycles(2);
        c.r[v1].d[0] = 0u;
        co_await g.loop(0x002A8614u);
    } else {
        const bool below = c.r[a0].sd[0] < 38;
        g.cycles(3);
        if (below) {
            g.cycles(2);
            c.r[v1].d[0] = 1u;
        } else {
            c.r[v1].d[0] = 2u;
            g.cycles(1);
        }
    }
    g.cycles(3);
    if (c.r[v1].d[0] != 0u) {
        g.cycles(8);
        co_return c.r[v0].d[0];
    }
    g.cycles(2);
    co_await g.invoke(0x001D8700u, 0x002A8638u);
    const std::uint32_t index = c.r[v0].w[0] & 65535u;
    set32(c.r[v1], index << 2);
    set32(c.r[v0], 0x0045BFA0u + (index << 2));
    const std::uint64_t resource = word(g.read32(c.r[v0].w[0]));
    g.cycles(8);
    std::uint64_t effect = 0u;
    if (resource != 0u) {
        g.cycles(2);
        set32(c.r[a0], 144u);
        co_await g.invoke(0x00100590u, 0x002A8660u);
        g.cycles(2);
        effect = c.r[v0].d[0];
        if (c.r[v0].d[0] != 0u) {
            g.cycles(2);
            c.r[a0].d[0] = effect;
            co_await g.invoke(0x0021FB40u, 0x002A87C0u);
            init_object_002A85D0(g, static_cast<std::uint32_t>(effect));
            g.cycles(27);
            co_await g.loop(0x002A8668u);
        }
        g.write32(object + 16612u, static_cast<std::uint32_t>(effect));
        set32(c.r[a0], g.read32(object + 16612u));
        set32(c.r[t9], g.read32(c.r[a0].w[0] + 68u));
        set32(c.r[t9], g.read32(c.r[t9].w[0] + 12u));
        g.cycles(6);
        set32(c.r[a1], 2u);
        co_await g.invoke(c.r[t9].w[0], 0x002A8680u);
        set32(c.r[a0], g.read32(object + 16612u));
        c.r[a1].d[0] = resource;
        g.cycles(4);
        set32(c.r[a2], 0u - 1u);
        co_await g.invoke(0x001CCB90u, 0x002A8690u);
        set32(c.r[v0], g.read32(c.r[gp].w[0] - 28968u));
        g.cycles(3);
        bool without_input = false;
        if (c.r[v0].d[0] != 0u) {
            c.r[v0].d[0] = g.read8(c.r[v0].w[0] + combate::sin_entrada);
            g.cycles(3);
            without_input = c.r[v0].d[0] != 0u;
        }
        set32(c.r[v0], 0x00470000u);
        set32(c.r[v1], g.read32(object + 16612u));
        if (without_input) {
            c.f[0] = g.read32(c.r[v0].w[0] + 288u);
            g.write32(c.r[v1].w[0] + 140u, c.f[0]);
            g.cycles(4);
        } else {
            c.f[0] = g.read32(c.r[v0].w[0] + 296u);
            g.cycles(5);
            g.write32(c.r[v1].w[0] + 140u, c.f[0]);
            co_await g.loop(0x002A86B8u);
        }
    }
    g.cycles(2);
    set32(c.r[a0], index);
    co_await g.invoke(0x001587B0u, 0x002A86C0u);
    const std::uint64_t second = c.r[v0].d[0];
    g.cycles(3);
    if (second != 0u) {
        g.cycles(2);
        set32(c.r[a0], 144u);
        co_await g.invoke(0x00100590u, 0x002A8848u);
        g.cycles(2);
        effect = c.r[v0].d[0];
        if (c.r[v0].d[0] != 0u) {
            g.cycles(2);
            c.r[a0].d[0] = effect;
            co_await g.invoke(0x0021FB40u, 0x002A88ACu);
            init_object_002A85D0(g, static_cast<std::uint32_t>(effect));
            g.cycles(27);
            co_await g.loop(0x002A8850u);
        }
        g.write32(object + 16616u, static_cast<std::uint32_t>(effect));
        set32(c.r[a0], g.read32(object + 16616u));
        set32(c.r[t9], g.read32(c.r[a0].w[0] + 68u));
        set32(c.r[t9], g.read32(c.r[t9].w[0] + 12u));
        g.cycles(6);
        set32(c.r[a1], 1u);
        co_await g.invoke(c.r[t9].w[0], 0x002A8868u);
        set32(c.r[a0], g.read32(object + 16616u));
        c.r[a1].d[0] = second;
        g.cycles(4);
        set32(c.r[a2], 0u - 1u);
        co_await g.invoke(0x001CCB90u, 0x002A8878u);
        set32(c.r[v1], g.read32(c.r[gp].w[0] - 28968u));
        g.cycles(3);
        bool without_input = false;
        if (c.r[v1].d[0] != 0u) {
            c.r[v1].d[0] = g.read8(c.r[v1].w[0] + combate::sin_entrada);
            g.cycles(3);
            without_input = c.r[v1].d[0] != 0u;
        }
        set32(c.r[v1], 0x00470000u);
        set32(c.r[a0], g.read32(object + 16616u));
        c.f[0] = g.read32(c.r[v1].w[0] + (without_input ? 288u : 296u));
        g.cycles(5);
        g.write32(c.r[a0].w[0] + 140u, c.f[0]);
        co_await g.loop(0x002A86CCu);
    }
    set32(c.r[a0], index << 3);
    set32(c.r[a0], 0x0045C0C0u + (index << 3));
    c.r[v1].d[0] = g.read16(c.r[gp].w[0] - 28964u);
    set32(c.r[v1], (c.r[v1].w[0] << 2) + c.r[a0].w[0]);
    const std::uint64_t data = word(g.read32(c.r[v1].w[0]));
    g.cycles(10);
    if (data == 0u) {
        g.cycles(7);
        co_return c.r[v0].d[0];
    }
    g.cycles(2);
    set32(c.r[a0], 60u);
    co_await g.invoke(0x00100590u, 0x002A86FCu);
    g.cycles(2);
    const std::uint64_t holder64 = c.r[v0].d[0];
    const std::uint32_t holder = c.r[v0].w[0];
    if (holder64 != 0u) {
        g.cycles(2);
        c.r[a0].d[0] = holder64;
        co_await g.invoke(0x00154D40u, 0x002A870Cu);
        g.write32(holder + 16u, 0x004BA650u);
        set32(c.r[a0], holder + 36u);
        g.write32(holder + 20u, 0u);
        g.write32(holder + 24u, 0u);
        g.write32(holder + 28u, 0u);
        g.write16(holder + 32u, 0u);
        g.write16(holder + 34u, 0u);
        g.write32(holder + 56u, 0x004BF468u);
        set32(c.r[v1], 0x004BA650u);
        set32(c.r[v0], 0x004BF468u);
        g.cycles(14);
        g.write32(holder + 36u, 0u);
        co_await g.invoke(0x0034B180u, 0x002A8744u);
        g.write32(holder + 16u, 0x004CB580u);
        g.write32(holder + 56u, 0x004CB5A8u);
        set32(c.r[v1], 0x004CB580u);
        set32(c.r[v0], 0x004CB5A8u);
        g.cycles(6);
    }
    g.write32(object + 16632u, holder);
    set32(c.r[a0], g.read32(object + 16632u));
    set32(c.r[t9], g.read32(c.r[a0].w[0] + 16u));
    set32(c.r[t9], g.read32(c.r[t9].w[0] + 12u));
    g.cycles(6);
    c.r[a1].d[0] = data;
    co_await g.invoke(c.r[t9].w[0], 0x002A8774u);
    set32(c.r[a0], g.read32(object + 16632u));
    set32(c.r[t9], g.read32(c.r[a0].w[0] + 16u));
    set32(c.r[t9], g.read32(c.r[t9].w[0] + 32u));
    g.cycles(5);
    co_await g.invoke(c.r[t9].w[0], 0x002A8788u);
    g.cycles(2);
    c.r[a0].d[0] = c.r[v0].d[0];
    co_await g.invoke(0x00100480u, 0x002A8790u);
    g.write32(object + 16628u, c.r[v0].w[0]);
    c.r[a2].d[0] = 0u;
    set32(c.r[a0], g.read32(object + 16632u));
    set32(c.r[a1], g.read32(object + 16628u));
    set32(c.r[t9], g.read32(c.r[a0].w[0] + 16u));
    set32(c.r[t9], g.read32(c.r[t9].w[0] + 20u));
    g.cycles(8);
    c.r[a3].d[0] = 0u;
    co_await g.invoke(c.r[t9].w[0], 0x002A87B0u);
    g.cycles(2);
    co_await g.loop(0x002A8620u);
    g.cycles(8);
    co_return c.r[v0].d[0];
}

}  // namespace

// Lote 27 (2026-12-14, pc1).
namespace {

// Destructor que borra: si self no es cero, escribe en self+offset la tabla `table`, llama a `parent` (0 = ninguna) y, con
// los 16 bits bajos de a1 positivos, libera con 00100400. Devuelve self. `clear_a1`: el original pone a1 en 0 antes.
Task deleting_destructor_l27(Guest &g, std::uint32_t offset, std::uint32_t table, std::uint32_t parent,
                             std::uint32_t parent_back, std::uint32_t free_back, bool clear_a1) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint64_t flags = c.r[a1].d[0];
    g.cycles(7);
    if (self != 0ull) {
        if (clear_a1) c.r[a1].d[0] = 0ull;
        set32(c.r[v0], table);
        g.cycles(clear_a1 ? 5 : 4);
        g.write32(self + offset, table);
        co_await g.invoke(parent, parent_back);
        c.r[v0].sd[0] = static_cast<std::int64_t>(flags << 48) >> 48;
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            c.r[a0].d[0] = self;
            co_await g.invoke(0x00100400u, free_back);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// El mismo destructor sin clase base: la tabla queda en v1 y se escribe en self+offset antes de mirar a1.
Task deleting_destructor_leaf_l27(Guest &g, std::uint32_t offset, std::uint32_t table, std::uint32_t free_back) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    g.cycles(6);
    if (self != 0ull) {
        const std::int64_t flags = static_cast<std::int64_t>(c.r[a1].d[0] << 48) >> 48;
        set32(c.r[v1], table);
        c.r[v0].sd[0] = flags;
        g.cycles(6);
        g.write32(self + offset, table);
        if (flags > 0) {
            g.cycles(2);
            co_await g.invoke(0x00100400u, free_back);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// Recorre las 16 ranuras de self+64. A cada puntero no nulo le llama el metodo `method` de la tabla en +12 o, si `method`
// es 0, a 002B0A90. `scratch` es el registro que el original usa de indice. Con `then_0028A0B0` la llama al final con self.
Task visit_slots_l27(Guest &g, int scratch, std::uint32_t method, std::uint32_t back, std::uint32_t label,
                     bool then_0028A0B0) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    std::uint64_t slot = 0ull;
    g.cycles(6);
    for (;;) {
        set32(c.r[scratch], static_cast<std::uint32_t>(self) + (static_cast<std::uint32_t>(slot) << 2));
        set32(c.r[a0], g.read32(c.r[scratch].w[0] + 64u));
        g.cycles(6);
        if (c.r[a0].d[0] != 0ull) {
            if (method != 0u) {
                const std::uint32_t target = g.read32(g.read32(c.r[a0].w[0] + 12u) + method);
                g.cycles(4);
                co_await g.invoke(target, back);
            } else {
                g.cycles(2);
                co_await g.invoke(0x002B0A90u, back);
            }
        }
        set32(c.r[scratch], static_cast<std::uint32_t>(slot) + 1u);
        slot = c.r[scratch].d[0] & 65535ull;
        c.r[scratch].d[0] = slot < 16ull ? 1ull : 0ull;
        g.cycles(5);
        if (c.r[scratch].d[0] == 0ull) break;
        co_await g.loop(label);
    }
    if (then_0028A0B0) {
        g.cycles(2);
        c.r[a0].d[0] = self;
        co_await g.invoke(0x0028A0B0u, 0x0028A1FCu);
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

Task func_0027B580(Guest &g) {
    return deleting_destructor_l27(g, 12u, 0x004D0000u - 20728u, 0x00338800u, 0x0027B5ACu, 0x0027B5C4u, false);
}
Task func_0027B680(Guest &g) {
    return deleting_destructor_l27(g, 12u, 0x004D0000u - 20696u, 0x00338220u, 0x0027B6ACu, 0x0027B6C4u, false);
}
Task func_0027B6E0(Guest &g) {
    return deleting_destructor_l27(g, 292u, 0x004D0000u - 20680u, 0x00289940u, 0x0027B70Cu, 0x0027B724u, false);
}
Task func_001D7130(Guest &g) {
    return deleting_destructor_l27(g, 32u, 0x004C0000u - 1568u, 0x00329CE0u, 0x001D7160u, 0x001D7178u, true);
}
Task func_0027ADC0(Guest &g) {
    return deleting_destructor_l27(g, 336u, 0x004D0000u - 20800u, 0x0028DEE0u, 0x0027ADF0u, 0x0027AE08u, true);
}
Task func_00282FD0(Guest &g) { return deleting_destructor_leaf_l27(g, 848u, 0x004D0000u - 20536u, 0x00283008u); }
Task func_00284B50(Guest &g) { return deleting_destructor_leaf_l27(g, 196u, 0x004D0000u - 20256u, 0x00284B88u); }

Task func_00289DC0(Guest &g) { return visit_slots_l27(g, v1, 0u, 0x00289DF8u, 0x00289DD8u, false); }
Task team_update_motion_00289E20(Guest &g) { return visit_slots_l27(g, v1, 76u, 0x00289E60u, 0x00289E38u, false); }
Task func_0028A120(Guest &g) { return visit_slots_l27(g, v1, 88u, 0x0028A160u, 0x0028A138u, false); }
Task func_0028A280(Guest &g) { return visit_slots_l27(g, v1, 80u, 0x0028A2C0u, 0x0028A298u, false); }
Task func_0028A1A0(Guest &g) { return visit_slots_l27(g, v0, 84u, 0x0028A1E0u, 0x0028A1B8u, true); }

// FUN_0028A0B0 (self en a0): mientras 00338040 deje en sp+48 un valor distinto de 0xFFFF, se lo pasa a 00289EA0.
Task func_0028A0B0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    set32(c.r[v0], g.read32(c.r[gp].w[0] - 28968u));
    const std::uint32_t scale = g.read32(c.r[v0].w[0] + 108u);
    set32(c.r[a0], c.r[sp].w[0] + 48u);
    g.cycles(8);
    for (;;) {
        set32(c.r[a1], static_cast<std::uint32_t>(self) + 44u);
        g.cycles(3);
        c.f[12] = scale;
        co_await g.invoke(0x00338040u, 0x0028A0DCu);
        c.r[v1].d[0] = g.read16(c.r[sp].w[0] + 48u);
        c.r[v1].d[0] = c.r[v1].d[0] ^ 65535ull;
        c.r[v1].d[0] = 0ull < c.r[v1].d[0] ? 1ull : 0ull;
        g.cycles(5);
        if (c.r[v1].d[0] == 0ull) break;
        c.r[a0].d[0] = self;
        g.cycles(3);
        set32(c.r[a1], c.r[sp].w[0] + 48u);
        co_await g.invoke(0x00289EA0u, 0x0028A0FCu);
        g.cycles(2);
        set32(c.r[a0], c.r[sp].w[0] + 48u);
        co_await g.loop(0x0028A0D0u);
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_002802C0 (self en a0): 00289DC0 sobre self+276 y self+408 (dos bloques de 132 bytes).
Task func_002802C0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    std::uint64_t index = 0ull;
    g.cycles(6);
    for (;;) {
        c.r[v1].d[0] = index;
        set32(c.r[v0], static_cast<std::uint32_t>(self) + static_cast<std::uint32_t>(index) * 132u);
        g.cycles(7);
        set32(c.r[a0], c.r[v0].w[0] + 276u);
        co_await g.invoke(0x00289DC0u, 0x002802F4u);
        set32(c.r[v1], static_cast<std::uint32_t>(index) + 1u);
        index = c.r[v1].d[0] & 65535ull;
        c.r[v1].d[0] = index < 2ull ? 1ull : 0ull;
        g.cycles(5);
        if (c.r[v1].d[0] == 0ull) break;
        co_await g.loop(0x002802D8u);
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_00282AE0 (self en a0): pide 16 bytes (00100590), si hay los pasa por 0014D940, guarda el puntero en self+1152 y
// llama a 0014D7B0(puntero, 256, 256, 0, 1).
Task func_00282AE0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    g.cycles(7);
    set32(c.r[a0], 16u);
    co_await g.invoke(0x00100590u, 0x00282AFCu);
    g.cycles(2);
    const std::uint64_t block = c.r[v0].d[0];
    if (block != 0ull) {
        g.cycles(2);
        c.r[a0].d[0] = block;
        co_await g.invoke(0x0014D940u, 0x00282B0Cu);
    }
    g.write32(self + 1152u, static_cast<std::uint32_t>(block));
    set32(c.r[a1], 256u);
    set32(c.r[a0], g.read32(self + 1152u));
    c.r[a2].d[0] = c.r[a1].d[0];
    c.r[a3].d[0] = 0ull;
    g.cycles(7);
    set32(c.r[t0], 1u);
    co_await g.invoke(0x0014D7B0u, 0x00282B28u);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_001D6000 (self en a0): con self+3392 no nulo llama su metodo (+168, +32); despues escribe el byte a1 en
// [self+256]+8.
Task func_001D6000(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    set32(c.r[a0], g.read32(c.r[a0].w[0] + 3392u));
    g.cycles(8);
    const std::uint64_t value = c.r[a1].d[0];
    if (c.r[a0].d[0] != 0ull) {
        const std::uint32_t target = g.read32(g.read32(c.r[a0].w[0] + 168u) + 32u);
        g.cycles(4);
        co_await g.invoke(target, 0x001D6030u);
    }
    set32(c.r[v1], g.read32(self + 256u));
    g.write8(c.r[v1].w[0] + 8u, static_cast<std::uint32_t>(value));
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_001D4100: 0 si 0013EE30 devuelve algo distinto de 0 y de 3; si no, 1.
Task func_001D4100(Guest &g) {
    Cpu &c = *g.c;
    set32(c.r[v0], g.read32(c.r[a0].w[0]));
    set32(c.r[a0], g.read32(c.r[v0].w[0] + 12u));
    g.cycles(7);
    co_await g.invoke(0x0013EE30u, 0x001D411Cu);
    set32(c.r[v1], 3u);
    g.cycles(3);
    if (c.r[v0].d[0] != c.r[v1].d[0]) {
        g.cycles(2);
        if (c.r[v0].d[0] != 0ull) {
            g.cycles(2);
            c.r[v0].d[0] = 0ull;
            g.cycles(4);
            co_return c.r[v0].d[0];
        }
    }
    c.r[v0].d[0] = 1ull;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_00338300 (self en a0): pone en 0 self+0 y self+16 y libera (00100380, puntero - 16) los de self+4 y self+20.
Task func_00338300(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    g.write16(self, 0u);
    set32(c.r[v1], g.read32(self + 4u));
    g.cycles(7);
    if (c.r[v1].d[0] != 0ull) {
        g.cycles(2);
        set32(c.r[a0], c.r[v1].w[0] - 16u);
        co_await g.invoke(0x00100380u, 0x00338324u);
    }
    g.write32(self + 4u, 0u);
    g.write16(self + 16u, 0u);
    set32(c.r[v1], g.read32(self + 20u));
    g.cycles(5);
    if (c.r[v1].d[0] != 0ull) {
        g.cycles(2);
        set32(c.r[a0], c.r[v1].w[0] - 16u);
        co_await g.invoke(0x00100380u, 0x00338340u);
    }
    g.write32(self + 20u, 0u);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_00283EC0 (self en a0): con el halfword de self+0 en 3 o 2 lo pone en 4 y, si self+112 no es nulo, llama su metodo
// (+144, +88) con (1, 0) y borra el puntero.
Task func_00283EC0(Guest &g) {
    Cpu &c = *g.c;
    set32(c.r[v1], 3u);
    const std::uint64_t self = c.r[a0].d[0];
    c.r[a0].d[0] = g.read16(c.r[a0].w[0]);
    g.cycles(8);
    if (c.r[a0].d[0] != c.r[v1].d[0]) {
        set32(c.r[v1], 2u);
        g.cycles(3);
        if (c.r[a0].d[0] != c.r[v1].d[0]) {
            g.cycles(5);
            co_return c.r[v0].d[0];
        }
    }
    set32(c.r[v1], 4u);
    g.write16(self, 4u);
    set32(c.r[a0], g.read32(self + 112u));
    g.cycles(5);
    if (c.r[a0].d[0] != 0ull) {
        const std::uint32_t target = g.read32(g.read32(c.r[a0].w[0] + 144u) + 88u);
        set32(c.r[a1], 1u);
        g.cycles(5);
        c.r[a2].d[0] = 0ull;
        co_await g.invoke(target, 0x00283F1Cu);
        g.write32(self + 112u, 0u);
        g.cycles(1);
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

}  // namespace

// Lote 28 (2026-12-14, pc1).
namespace {

// Destructor con tres tablas (+56, +20, +36): las escribe, llama a `parent`, a 00136DC0(self, 0) y, con los 16 bits bajos
// de a1 positivos, libera con 00100400. Devuelve self.
Task destruct_three_tables_l28(Guest &g, std::uint32_t first, std::uint32_t second, std::uint32_t third,
                               std::uint32_t parent, std::uint32_t parent_back, std::uint32_t detach_back,
                               std::uint32_t free_back) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint64_t flags = c.r[a1].d[0];
    g.cycles(7);
    if (self != 0ull) {
        set32(c.r[v0], third);
        set32(c.r[v1], second);
        g.write32(self + 56u, first);
        g.write32(self + 20u, second);
        g.cycles(10);
        g.write32(self + 36u, third);
        co_await g.invoke(parent, parent_back);
        c.r[a0].d[0] = self;
        g.cycles(3);
        c.r[a1].d[0] = 0ull;
        co_await g.invoke(0x00136DC0u, detach_back);
        c.r[v0].sd[0] = static_cast<std::int64_t>(flags << 48) >> 48;
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            c.r[a0].d[0] = self;
            co_await g.invoke(0x00100400u, free_back);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// Cuenta, sobre las 16 ranuras de self+64, los objetos que devuelve 002B0C30 y cuyo metodo `method` da distinto de cero.
Task count_slots_l28(Guest &g, std::uint32_t method, std::uint32_t lookup_back, std::uint32_t method_back,
                     std::uint32_t label) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    std::uint64_t count = 0ull;
    std::uint64_t slot = 0ull;
    g.cycles(8);
    for (;;) {
        set32(c.r[v0], static_cast<std::uint32_t>(self) + (static_cast<std::uint32_t>(slot) << 2));
        set32(c.r[a0], g.read32(c.r[v0].w[0] + 64u));
        g.cycles(6);
        if (c.r[a0].d[0] != 0ull) {
            g.cycles(2);
            co_await g.invoke(0x002B0C30u, lookup_back);
            g.cycles(2);
        } else {
            c.r[v0].d[0] = 0ull;
            g.cycles(1);
        }
        g.cycles(2);
        if (c.r[v0].d[0] != 0ull) {
            const std::uint32_t target = g.read32(g.read32(c.r[v0].w[0] + 12u) + method);
            g.cycles(4);
            c.r[a0].d[0] = c.r[v0].d[0];
            co_await g.invoke(target, method_back);
            g.cycles(2);
            if (c.r[v0].d[0] != 0ull) {
                set32(c.r[v0], static_cast<std::uint32_t>(count) + 1u);
                count = c.r[v0].d[0] & 65535ull;
                g.cycles(2);
            }
        }
        set32(c.r[v0], static_cast<std::uint32_t>(slot) + 1u);
        slot = c.r[v0].d[0] & 65535ull;
        c.r[v0].d[0] = slot < 16ull ? 1ull : 0ull;
        g.cycles(5);
        if (c.r[v0].d[0] == 0ull) break;
        co_await g.loop(label);
    }
    c.r[v0].d[0] = count;
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// Llama al metodo `method` de cada puntero no nulo de las 16 ranuras de self+64, pasandole a1.
Task forward_to_slots_l28(Guest &g, std::uint32_t method, std::uint32_t back, std::uint32_t label) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint64_t argument = c.r[a1].d[0];
    std::uint64_t slot = 0ull;
    g.cycles(8);
    for (;;) {
        set32(c.r[v1], static_cast<std::uint32_t>(self) + (static_cast<std::uint32_t>(slot) << 2));
        set32(c.r[a0], g.read32(c.r[v1].w[0] + 64u));
        g.cycles(6);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t target = g.read32(g.read32(c.r[a0].w[0] + 12u) + method);
            g.cycles(4);
            c.r[a1].d[0] = argument;
            co_await g.invoke(target, back);
        }
        set32(c.r[v1], static_cast<std::uint32_t>(slot) + 1u);
        slot = c.r[v1].d[0] & 65535ull;
        c.r[v1].d[0] = slot < 16ull ? 1ull : 0ull;
        g.cycles(5);
        if (c.r[v1].d[0] == 0ull) break;
        co_await g.loop(label);
    }
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// Las tres tablas base (0x4C0000 + 14016, 14024, 14036) en +56, +20 y +36 de un objeto de tarea, +60 a cero y despues las
// propias; el original deja en a0 la segunda propia y en v1 la tercera.
void write_task_tables_l28(Guest &g, std::uint64_t self, std::uint32_t first, std::uint32_t second,
                           std::uint32_t third) {
    Cpu &c = *g.c;
    g.write32(self + 56u, 0x004C0000u + 14016u);
    g.write32(self + 20u, 0x004C0000u + 14024u);
    g.write32(self + 36u, 0x004C0000u + 14036u);
    g.write16(self + 60u, 0u);
    g.write32(self + 56u, first);
    g.write32(self + 20u, second);
    g.write32(self + 36u, third);
    set32(c.r[a0], second);
    set32(c.r[v1], third);
    c.r[v0].d[0] = self;
}

Task func_001DAA90(Guest &g) {
    return destruct_three_tables_l28(g, 0x004C0000u - 752u, 0x004C0000u - 744u, 0x004C0000u - 732u, 0x001DA730u,
                                     0x001DAAD4u, 0x001DAAE0u, 0x001DAAF8u);
}
Task func_002832D0(Guest &g) {
    return destruct_three_tables_l28(g, 0x004D0000u - 19632u, 0x004D0000u - 19624u, 0x004D0000u - 19612u,
                                     0x00292670u, 0x00283314u, 0x00283320u, 0x00283338u);
}

Task func_00289C50(Guest &g) { return count_slots_l28(g, 96u, 0x00289C90u, 0x00289CB4u, 0x00289C70u); }
Task func_00289D00(Guest &g) { return count_slots_l28(g, 92u, 0x00289D40u, 0x00289D64u, 0x00289D20u); }
Task func_0028A3A0(Guest &g) { return forward_to_slots_l28(g, 44u, 0x0028A3E8u, 0x0028A3C0u); }
Task func_0028A430(Guest &g) { return forward_to_slots_l28(g, 40u, 0x0028A478u, 0x0028A450u); }

// FUN_0028A300 (self en a0): 1 si el metodo +48 de todos los punteros de las 16 ranuras de self+64 da un byte distinto
// de cero.
Task func_0028A300(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    std::uint64_t all = 1ull;
    std::uint64_t slot = 0ull;
    g.cycles(8);
    for (;;) {
        set32(c.r[v0], static_cast<std::uint32_t>(self) + (static_cast<std::uint32_t>(slot) << 2));
        set32(c.r[a0], g.read32(c.r[v0].w[0] + 64u));
        g.cycles(6);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t target = g.read32(g.read32(c.r[a0].w[0] + 12u) + 48u);
            g.cycles(4);
            co_await g.invoke(target, 0x0028A348u);
            c.r[v0].d[0] = c.r[v0].d[0] & 255ull;
            g.cycles(3);
            if (c.r[v0].d[0] == 0ull) {
                all = 0ull;
                g.cycles(1);
            }
        }
        set32(c.r[v0], static_cast<std::uint32_t>(slot) + 1u);
        slot = c.r[v0].d[0] & 65535ull;
        c.r[v0].d[0] = slot < 16ull ? 1ull : 0ull;
        g.cycles(5);
        if (c.r[v0].d[0] == 0ull) break;
        co_await g.loop(0x0028A320u);
    }
    c.r[v0].d[0] = all;
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_001D3490 (self en a0): metodo +36 de la tabla en +192, 001B5550, 00101F90 sobre +204 y el metodo de borrado
// (+8, con a1 = 1) de los objetos de +240, +228 y +224; deja esos campos y el byte +337 en cero.
Task func_001D3490(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t first = g.read32(g.read32(c.r[a0].w[0] + 192u) + 36u);
    g.cycles(7);
    co_await g.invoke(first, 0x001D34ACu);
    g.cycles(2);
    c.r[a0].d[0] = self;
    co_await g.invoke(0x001B5550u, 0x001D34B4u);
    set32(c.r[a0], g.read32(self + 204u));
    g.cycles(4);
    set32(c.r[a1], 0x001D0000u + 14464u);
    co_await g.invoke(0x00101F90u, 0x001D34C4u);
    g.write32(self + 204u, 0u);
    set32(c.r[a0], g.read32(self + 240u));
    g.cycles(4);
    if (c.r[a0].d[0] != 0ull) {
        const std::uint32_t target = g.read32(g.read32(c.r[a0].w[0] + 116u) + 8u);
        g.cycles(4);
        set32(c.r[a1], 1u);
        co_await g.invoke(target, 0x001D34E4u);
    }
    g.write32(self + 240u, 0u);
    set32(c.r[a0], g.read32(self + 228u));
    g.cycles(4);
    if (c.r[a0].d[0] != 0ull) {
        const std::uint32_t target = g.read32(g.read32(c.r[a0].w[0] + 80u) + 8u);
        g.cycles(4);
        set32(c.r[a1], 1u);
        co_await g.invoke(target, 0x001D3504u);
    }
    g.write32(self + 228u, 0u);
    set32(c.r[a0], g.read32(self + 224u));
    g.cycles(4);
    if (c.r[a0].d[0] != 0ull) {
        const std::uint32_t target = g.read32(g.read32(c.r[a0].w[0] + 20u) + 8u);
        g.cycles(4);
        set32(c.r[a1], 1u);
        co_await g.invoke(target, 0x001D3524u);
    }
    g.write32(self + 224u, 0u);
    g.write8(self + 337u, 0u);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_001D37F0 (self en a0): destructor; escribe la tabla en +116, llama a 001D6FB0, libera *self con 00100380, borra el
// objeto de +8 y, con los 16 bits bajos de a1 positivos, se libera.
Task func_001D37F0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint64_t flags = c.r[a1].d[0];
    g.cycles(7);
    if (self != 0ull) {
        set32(c.r[v0], 0x004C0000u - 1520u);
        g.cycles(4);
        g.write32(self + 116u, c.r[v0].w[0]);
        co_await g.invoke(0x001D6FB0u, 0x001D381Cu);
        g.cycles(2);
        set32(c.r[a0], g.read32(self));
        co_await g.invoke(0x00100380u, 0x001D3824u);
        g.write32(self, 0u);
        set32(c.r[a0], g.read32(self + 8u));
        g.cycles(4);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t target = g.read32(g.read32(c.r[a0].w[0] + 20u) + 8u);
            g.cycles(4);
            set32(c.r[a1], 1u);
            co_await g.invoke(target, 0x001D3844u);
        }
        c.r[v0].sd[0] = static_cast<std::int64_t>(flags << 48) >> 48;
        g.cycles(4);
        const bool release = c.r[v0].sd[0] > 0;
        g.write32(self + 8u, 0u);
        if (release) {
            g.cycles(2);
            c.r[a0].d[0] = self;
            co_await g.invoke(0x00100400u, 0x001D385Cu);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_001D4E10 (self en a0): si +284 no es -1, tras dos 001363C0 pregunta a 001CF190 por el flujo de 40 bytes de ese
// indice; devuelve 1 si contesta distinto de cero y 0 en los demas casos.
Task func_001D4E10(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    set32(c.r[v0], 0u - 1u);
    set32(c.r[v1], g.read32(c.r[a0].w[0] + 284u));
    g.cycles(7);
    if (c.r[v1].d[0] != c.r[v0].d[0]) {
        g.cycles(2);
        co_await g.invoke(0x001363C0u, 0x001D4E34u);
        g.cycles(2);
        co_await g.invoke(0x001363C0u, 0x001D4E3Cu);
        set32(c.r[a0], g.read32(self + 284u));
        g.cycles(3);
        const bool none = c.r[a0].sd[0] < 0;
        set32(c.r[v0], g.read32(c.r[v0].w[0] + juego::reproductor_flujos));
        if (!none) {
            set32(c.r[v0], g.read32(c.r[v0].w[0] + 4u));
            set32(c.r[v1], c.r[a0].w[0] * 40u);
            g.cycles(6);
            set32(c.r[a0], c.r[v0].w[0] + c.r[v1].w[0]);
            co_await g.invoke(0x001CF190u, 0x001D4E60u);
            g.cycles(2);
            c.r[v0].d[0] = c.r[v0].d[0] & 255ull;
        } else {
            c.r[v0].d[0] = 0ull;
            g.cycles(2);
        }
        g.cycles(2);
        if (c.r[v0].d[0] != 0ull) {
            g.cycles(2);
            set32(c.r[v0], 1u);
            g.cycles(4);
            co_return c.r[v0].d[0];
        }
    }
    c.r[v0].d[0] = 0ull;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_001D5880 (self en a0): constructor; llama a 001B6880, pone la tabla en +192 y limpia +200..+340.
Task func_001D5880(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    g.cycles(5);
    co_await g.invoke(0x001B6880u, 0x001D5894u);
    set32(c.r[v1], 0x004C0000u - 1648u);
    c.r[v0].d[0] = self;
    g.write32(self + 192u, c.r[v1].w[0]);
    for (std::uint32_t offset = 200u; offset <= 240u; offset += 4u) g.write32(self + offset, 0u);
    g.write32(self + 276u, 0u);
    g.write32(self + 280u, 0u);
    for (std::uint32_t offset = 334u; offset <= 337u; ++offset) g.write8(self + offset, 0u);
    g.write32(self + 340u, 0u);
    g.cycles(26);
    co_return c.r[v0].d[0];
}

// FUN_001D6A00 (self en a0): para los dos punteros de self+24 no nulos llama a 001561C0, limpia [[p+256]+4] y llama a los
// metodos +140 (con self+48) y +184 (con 1) de la tabla en +276; termina con 001D64B0(self).
Task func_001D6A00(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    std::uint64_t index = 0ull;
    std::uint64_t cursor = self;
    g.cycles(8);
    for (;;) {
        set32(c.r[a0], g.read32(cursor + 24u));
        g.cycles(3);
        if (c.r[a0].d[0] != 0ull) {
            c.f[12] = 0u;
            set32(c.r[a1], 150u);
            g.cycles(4);
            c.r[a2].d[0] = 0ull;
            co_await g.invoke(0x001561C0u, 0x001D6A3Cu);
            set32(c.r[v0], g.read32(cursor + 24u));
            set32(c.r[v0], g.read32(c.r[v0].w[0] + 256u));
            g.write32(c.r[v0].w[0] + 4u, 0u);
            set32(c.r[a0], g.read32(cursor + 24u));
            const std::uint32_t place = g.read32(g.read32(c.r[a0].w[0] + 276u) + 140u);
            g.cycles(8);
            set32(c.r[a1], g.read32(self + 48u));
            co_await g.invoke(place, 0x001D6A5Cu);
            set32(c.r[a0], g.read32(cursor + 24u));
            const std::uint32_t show = g.read32(g.read32(c.r[a0].w[0] + 276u) + 184u);
            g.cycles(5);
            set32(c.r[a1], 1u);
            co_await g.invoke(show, 0x001D6A70u);
        }
        index = word(static_cast<std::uint32_t>(index) + 1u);
        c.r[v0].d[0] = static_cast<std::int64_t>(index) < 2ll ? 1ull : 0ull;
        g.cycles(4);
        const bool again = c.r[v0].d[0] != 0ull;
        cursor = word(static_cast<std::uint32_t>(cursor) + 4u);
        if (!again) break;
        co_await g.loop(0x001D6A20u);
    }
    g.cycles(2);
    c.r[a0].d[0] = self;
    co_await g.invoke(0x001D64B0u, 0x001D6A88u);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_001DAB10 (self en a0): constructor; 00136ED0(self, 1536), las tres tablas y los campos +60..+148 en cero.
Task func_001DAB10(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    set32(c.r[a1], 1536u);
    g.cycles(6);
    co_await g.invoke(0x00136ED0u, 0x001DAB28u);
    g.write32(self + 56u, 0x004C0000u - 752u);
    set32(c.r[v0], 0x004C0000u - 744u);
    g.write32(self + 20u, c.r[v0].w[0]);
    set32(c.r[v1], 0x004C0000u - 732u);
    c.r[v0].d[0] = self;
    g.write32(self + 36u, c.r[v1].w[0]);
    for (std::uint32_t offset : {68u, 76u, 92u, 96u, 100u, 104u, 108u, 112u, 116u, 124u, 132u, 148u, 60u, 64u})
        g.write32(self + offset, 0u);
    g.cycles(28);
    co_return c.r[v0].d[0];
}

}  // namespace

namespace {

// FUN_00222960 (self en a0): destructor con tres tablas; despues de 0027A8A0 llama a 00139280(0), destruye el arreglo de
// self+448 con 00102030 y sigue como los demas (00136DC0 y, segun a1, 00100400).
Task func_00222960(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint64_t flags = c.r[a1].d[0];
    g.cycles(7);
    if (self != 0ull) {
        set32(c.r[v0], 0x004D0000u - 20876u);
        set32(c.r[v1], 0x004D0000u - 20888u);
        g.write32(self + 56u, 0x004D0000u - 20896u);
        g.write32(self + 20u, c.r[v1].w[0]);
        g.cycles(10);
        g.write32(self + 36u, c.r[v0].w[0]);
        co_await g.invoke(0x0027A8A0u, 0x002229A4u);
        g.cycles(2);
        c.r[a0].d[0] = 0ull;
        co_await g.invoke(0x00139280u, 0x002229ACu);
        set32(c.r[a0], static_cast<std::uint32_t>(self) + 448u);
        g.cycles(3);
        if (c.r[a0].d[0] != 0ull) {
            set32(c.r[a2], 448u);
            set32(c.r[a1], 0x00220000u + 9184u);
            g.cycles(5);
            set32(c.r[a3], 32u);
            co_await g.invoke(0x00102030u, 0x002229CCu);
        }
        c.r[a0].d[0] = self;
        g.cycles(3);
        c.r[a1].d[0] = 0ull;
        co_await g.invoke(0x00136DC0u, 0x002229D8u);
        c.r[v0].sd[0] = static_cast<std::int64_t>(flags << 48) >> 48;
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            c.r[a0].d[0] = self;
            co_await g.invoke(0x00100400u, 0x002229F0u);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_0027A640 (self en a0): devuelve 0 si el objeto de +148 existe y su estado (+48) no es 4; si es 4 llama a su metodo
// +44 (tabla en +56) con a1 = 1, limpia +148 y devuelve 1, lo mismo que sin objeto.
Task func_0027A640(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    set32(c.r[a1], 1u);
    set32(c.r[a0], g.read32(c.r[a0].w[0] + 148u));
    g.cycles(9);
    std::uint64_t done = 1ull;
    if (c.r[a0].d[0] != 0ull) {
        set32(c.r[v0], g.read32(c.r[a0].w[0] + 48u));
        c.r[v0].d[0] = c.r[v0].d[0] ^ 4ull;
        c.r[v0].d[0] = c.r[v0].d[0] < 1ull ? 1ull : 0ull;
        g.cycles(5);
        if (c.r[v0].d[0] == 0ull) {
            g.cycles(2);
            done = 0ull;
            co_await g.loop(0x0027A694u);
        } else {
            g.cycles(2);
            if (c.r[a0].d[0] != 0ull) {
                const std::uint32_t target = g.read32(g.read32(c.r[a0].w[0] + 56u) + 44u);
                g.cycles(4);
                co_await g.invoke(target, 0x0027A690u);
            }
            g.write32(self + 148u, 0u);
            g.cycles(1);
        }
    }
    g.cycles(2);
    c.r[v0].d[0] = done;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_0027A6C0 (self en a0): destructor; tablas propias, 003B2D00, las tablas base, 00136DC0 y, segun a1, 00100400.
Task func_0027A6C0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint64_t flags = c.r[a1].d[0];
    g.cycles(7);
    if (self != 0ull) {
        set32(c.r[v0], 0x004D0000u + 2788u);
        set32(c.r[v1], 0x004D0000u + 2776u);
        g.write32(self + 56u, 0x004D0000u + 2768u);
        g.write32(self + 20u, c.r[v1].w[0]);
        g.cycles(10);
        g.write32(self + 36u, c.r[v0].w[0]);
        co_await g.invoke(0x003B2D00u, 0x0027A704u);
        g.cycles(2);
        set32(c.r[v1], 0x004C0000u + 14024u);
        g.write32(self + 56u, 0x004C0000u + 14016u);
        c.r[a0].d[0] = self;
        g.write32(self + 20u, c.r[v1].w[0]);
        set32(c.r[v0], 0x004C0000u + 14036u);
        c.r[a1].d[0] = 0ull;
        g.cycles(12);
        g.write32(self + 36u, c.r[v0].w[0]);
        co_await g.invoke(0x00136DC0u, 0x0027A73Cu);
        c.r[v0].sd[0] = static_cast<std::int64_t>(flags << 48) >> 48;
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            c.r[a0].d[0] = self;
            co_await g.invoke(0x00100400u, 0x0027A754u);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_0027AE20 (self en a0): destructor; tablas propias, metodo +180 de la de +56, 00136DC0 y, segun a1, 00100400.
Task func_0027AE20(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint64_t flags = c.r[a1].d[0];
    g.cycles(7);
    if (self != 0ull) {
        set32(c.r[v0], 0x004D0000u - 18700u);
        set32(c.r[v1], 0x004D0000u - 18712u);
        g.write32(self + 56u, 0x004D0000u - 18720u);
        g.write32(self + 20u, c.r[v1].w[0]);
        g.write32(self + 36u, c.r[v0].w[0]);
        const std::uint32_t target = g.read32(g.read32(c.r[a0].w[0] + 56u) + 180u);
        g.cycles(13);
        co_await g.invoke(target, 0x0027AE70u);
        c.r[a0].d[0] = self;
        g.cycles(3);
        c.r[a1].d[0] = 0ull;
        co_await g.invoke(0x00136DC0u, 0x0027AE7Cu);
        c.r[v0].sd[0] = static_cast<std::int64_t>(flags << 48) >> 48;
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            c.r[a0].d[0] = self;
            co_await g.invoke(0x00100400u, 0x0027AE94u);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_0027B5E0 (self en a0): destructor; tabla en +32, 00338300, los miembros de +16 (tabla en +28) y de self (tabla en
// +12) por 00338800 y, segun a1, 00100400.
Task func_0027B5E0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint64_t flags = c.r[a1].d[0];
    g.cycles(7);
    if (self != 0ull) {
        set32(c.r[v0], 0x004D0000u - 20712u);
        g.cycles(4);
        g.write32(self + 32u, c.r[v0].w[0]);
        co_await g.invoke(0x00338300u, 0x0027B60Cu);
        set32(c.r[a0], static_cast<std::uint32_t>(self) + 16u);
        g.cycles(3);
        if (c.r[a0].d[0] != 0ull) {
            set32(c.r[v0], 0x004D0000u - 20728u);
            g.cycles(4);
            g.write32(self + 28u, c.r[v0].w[0]);
            co_await g.invoke(0x00338800u, 0x0027B664u);
            g.cycles(2);
            co_await g.loop(0x0027B618u);
        }
        g.cycles(2);
        c.r[a0].d[0] = self;
        set32(c.r[v0], 0x004D0000u - 20728u);
        g.cycles(5);
        g.write32(self + 12u, c.r[v0].w[0]);
        co_await g.invoke(0x00338800u, 0x0027B634u);
        c.r[v0].sd[0] = static_cast<std::int64_t>(flags << 48) >> 48;
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            c.r[a0].d[0] = self;
            co_await g.invoke(0x00100400u, 0x0027B64Cu);
        }
    }
    g.cycles(2);
    c.r[v0].d[0] = self;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_0027B940 (self en a0): segun el halfword *self: con 2 y escena en +1980 llama a 001D06D0; en todos los casos deja
// 1 en el byte +2231.
Task func_0027B940(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    set32(c.r[v1], 4u);
    c.r[a0].d[0] = g.read16(c.r[a0].w[0]);
    g.cycles(8);
    if (c.r[a0].d[0] != c.r[v1].d[0]) {
        set32(c.r[v1], 3u);
        g.cycles(3);
        if (c.r[a0].d[0] != c.r[v1].d[0]) {
            set32(c.r[v1], 2u);
            g.cycles(3);
            if (c.r[a0].d[0] != c.r[v1].d[0]) {
                set32(c.r[v1], 1u);
                g.cycles(3);
                g.cycles(c.r[a0].d[0] == c.r[v1].d[0] ? 1 : 2);
                set32(c.r[v1], 1u);
                g.write8(self + 2231u, c.r[v1].w[0]);
                g.cycles(5);
                co_return c.r[v0].d[0];
            }
            set32(c.r[a0], g.read32(self + combate::escena));
            g.cycles(3);
            if (c.r[a0].d[0] != 0ull) {
                g.cycles(2);
                co_await g.invoke(0x001D06D0u, 0x0027B9A0u);
            }
        }
    }
    set32(c.r[v1], 1u);
    g.cycles(1);
    g.write8(self + 2231u, c.r[v1].w[0]);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_0027FCF0 (self en a0): a cada uno de los 16 que da 0028A510(self+408, i) le pone +16838 en cero y llama a 00293E80
// y a 002B47A0 (sobre su estado).
Task func_0027FCF0(Guest &g) {
    Cpu &c = *g.c;
    std::uint64_t index = 0ull;
    const std::uint64_t team = word(c.r[a0].w[0] + 408u);
    g.cycles(7);
    for (;;) {
        c.r[a0].d[0] = team;
        g.cycles(3);
        c.r[a1].d[0] = index;
        co_await g.invoke(0x0028A510u, 0x0027FD18u);
        const std::uint64_t fighter = c.r[v0].d[0];
        g.cycles(3);
        if (fighter != 0ull) {
            c.r[a0].d[0] = fighter;
            g.cycles(3);
            g.write16(fighter + 16838u, 0u);
            co_await g.invoke(0x00293E80u, 0x0027FD30u);
            g.cycles(2);
            set32(c.r[a0], static_cast<std::uint32_t>(fighter) + luchador::estado);
            co_await g.invoke(0x002B47A0u, 0x0027FD38u);
        }
        set32(c.r[v1], static_cast<std::uint32_t>(index) + 1u);
        index = c.r[v1].d[0] & 65535ull;
        c.r[v1].d[0] = index < 16ull ? 1ull : 0ull;
        g.cycles(5);
        if (c.r[v1].d[0] == 0ull) break;
        co_await g.loop(0x0027FD0Cu);
    }
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_0027FD70 (self en a0): por los dos equipos (bloques de 132 bytes desde self+276) y sus 16 puestos, a cada puntero
// que da 0028A510 le pone +16838 en cero y llama a 002A7C20.
Task func_0027FD70(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    std::uint64_t team = 0ull;
    g.cycles(8);
    for (;;) {
        c.r[v1].d[0] = team;
        set32(c.r[v0], static_cast<std::uint32_t>(self) + static_cast<std::uint32_t>(team) * 132u);
        const std::uint64_t slots = word(c.r[v0].w[0] + 276u);
        std::uint64_t index = 0ull;
        g.cycles(8);
        for (;;) {
            c.r[a0].d[0] = slots;
            g.cycles(3);
            c.r[a1].d[0] = index;
            co_await g.invoke(0x0028A510u, 0x0027FDBCu);
            c.r[a0].d[0] = c.r[v0].d[0];
            g.cycles(3);
            if (c.r[a0].d[0] != 0ull) {
                g.cycles(2);
                g.write16(c.r[a0].w[0] + 16838u, 0u);
                co_await g.invoke(0x002A7C20u, 0x0027FDD0u);
            }
            set32(c.r[v1], static_cast<std::uint32_t>(index) + 1u);
            index = c.r[v1].d[0] & 65535ull;
            c.r[v1].d[0] = index < 16ull ? 1ull : 0ull;
            g.cycles(5);
            if (c.r[v1].d[0] == 0ull) break;
            co_await g.loop(0x0027FDB0u);
        }
        set32(c.r[v1], static_cast<std::uint32_t>(team) + 1u);
        team = c.r[v1].d[0] & 65535ull;
        c.r[v1].d[0] = team < 2ull ? 1ull : 0ull;
        g.cycles(5);
        if (c.r[v1].d[0] == 0ull) break;
        co_await g.loop(0x0027FD90u);
    }
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_00280FE0 (self en a0): el mismo recorrido que 0027FD70; limpia la palabra +16992 (bba_atacante) de cada uno.
Task func_00280FE0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    std::uint64_t team = 0ull;
    g.cycles(8);
    for (;;) {
        c.r[v1].d[0] = team;
        set32(c.r[v0], static_cast<std::uint32_t>(self) + static_cast<std::uint32_t>(team) * 132u);
        const std::uint64_t slots = word(c.r[v0].w[0] + 276u);
        std::uint64_t index = 0ull;
        g.cycles(8);
        for (;;) {
            c.r[a0].d[0] = slots;
            g.cycles(3);
            c.r[a1].d[0] = index;
            co_await g.invoke(0x0028A510u, 0x0028102Cu);
            g.cycles(2);
            if (c.r[v0].d[0] != 0ull) {
                g.write32(c.r[v0].w[0] + luchador::bba_atacante, 0u);
                g.cycles(1);
            }
            set32(c.r[v1], static_cast<std::uint32_t>(index) + 1u);
            index = c.r[v1].d[0] & 65535ull;
            c.r[v1].d[0] = index < 16ull ? 1ull : 0ull;
            g.cycles(5);
            if (c.r[v1].d[0] == 0ull) break;
            co_await g.loop(0x00281020u);
        }
        set32(c.r[v1], static_cast<std::uint32_t>(team) + 1u);
        team = c.r[v1].d[0] & 65535ull;
        c.r[v1].d[0] = team < 2ull ? 1ull : 0ull;
        g.cycles(5);
        if (c.r[v1].d[0] == 0ull) break;
        co_await g.loop(0x00281000u);
    }
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_00281850 (self en a0): si +2200 no es -1, detiene ese flujo (001CF3B0, con f12 guardado en sp+60) y lo deja en -1;
// despues llama al metodo +116 (tabla en +68) del banco de sonidos con a1 = 1.
Task func_00281850(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    set32(c.r[v1], 0u - 1u);
    set32(c.r[a0], g.read32(c.r[a0].w[0] + 2200u));
    g.cycles(9);
    if (c.r[a0].d[0] != c.r[v1].d[0]) {
        g.write32(c.r[sp].w[0] + 60u, c.f[12]);
        g.cycles(3);
        const std::uint64_t stream = word(g.read32(self + 2200u));
        co_await g.invoke(0x001363C0u, 0x00281894u);
        g.cycles(2);
        co_await g.invoke(0x001363C0u, 0x0028189Cu);
        g.cycles(2);
        const bool valid = static_cast<std::int64_t>(stream) >= 0;
        set32(c.r[v1], g.read32(c.r[v0].w[0] + juego::reproductor_flujos));
        if (valid) {
            set32(c.r[v0], g.read32(c.r[v1].w[0] + 4u));
            set32(c.r[a1], c.r[sp].w[0] + 60u);
            set32(c.r[v1], static_cast<std::uint32_t>(stream) * 40u);
            g.cycles(7);
            set32(c.r[a0], c.r[v0].w[0] + c.r[v1].w[0]);
            co_await g.invoke(0x001CF3B0u, 0x002818CCu);
            g.cycles(2);
            set32(c.r[v1], 0u - 1u);
            co_await g.loop(0x002818A8u);
        } else {
            set32(c.r[v1], 0u - 1u);
            g.cycles(1);
        }
        g.cycles(2);
        g.write32(self + 2200u, c.r[v1].w[0]);
        co_await g.loop(0x00281874u);
    }
    set32(c.r[a0], g.read32(self + combate::banco_sonidos));
    g.cycles(3);
    if (c.r[a0].d[0] != 0ull) {
        const std::uint32_t target = g.read32(g.read32(c.r[a0].w[0] + 68u) + 116u);
        g.cycles(4);
        set32(c.r[a1], 1u);
        co_await g.invoke(target, 0x002818E4u);
        g.cycles(2);
        co_await g.loop(0x00281880u);
    }
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_00281DF0 (self en a0): crea un objeto de 360 bytes (002B3A70), lo guarda en +1980, lo pasa por 002B39B0 y le copia
// los punteros de +136 y +112.
Task func_00281DF0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    g.cycles(7);
    set32(c.r[a0], 360u);
    co_await g.invoke(0x00100590u, 0x00281E0Cu);
    g.cycles(2);
    const std::uint64_t created = c.r[v0].d[0];
    if (created != 0ull) {
        g.cycles(2);
        c.r[a0].d[0] = created;
        co_await g.invoke(0x002B3A70u, 0x00281E1Cu);
    }
    g.write32(self + 1980u, static_cast<std::uint32_t>(created));
    set32(c.r[a0], g.read32(self + 1980u));
    g.cycles(4);
    c.r[a1].d[0] = self;
    co_await g.invoke(0x002B39B0u, 0x00281E2Cu);
    set32(c.r[a0], g.read32(self + 136u));
    set32(c.r[v1], g.read32(self + 1980u));
    g.write32(c.r[v1].w[0] + 208u, c.r[a0].w[0]);
    set32(c.r[a0], g.read32(self + 112u));
    g.cycles(6);
    c.r[a1].d[0] = c.r[a0].d[0];
    if (c.r[a0].d[0] != 0ull) {
        set32(c.r[a1], c.r[a0].w[0] + 928u);
        g.cycles(1);
    }
    set32(c.r[v1], g.read32(self + 1980u));
    g.write32(c.r[v1].w[0] + 276u, c.r[a1].w[0]);
    g.write32(c.r[v1].w[0] + 280u, c.r[a0].w[0]);
    set32(c.r[a1], g.read32(c.r[v1].w[0] + 240u));
    g.cycles(6);
    if (c.r[a1].d[0] != 0ull) {
        set32(c.r[a0], g.read32(c.r[v1].w[0] + 280u));
        set32(c.r[v1], g.read32(c.r[v1].w[0] + 276u));
        g.write32(c.r[a1].w[0] + 48u, c.r[v1].w[0]);
        g.write32(c.r[a1].w[0] + 52u, c.r[a0].w[0]);
        g.cycles(4);
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_00283020 (self en a0): destructor; tabla en +192, su metodo +24, 001D57C0(self, 0) y, segun a1, 00100400.
Task func_00283020(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint64_t flags = c.r[a1].d[0];
    g.cycles(7);
    if (self != 0ull) {
        set32(c.r[v0], 0x004D0000u - 18000u);
        g.write32(self + 192u, c.r[v0].w[0]);
        const std::uint32_t target = g.read32(g.read32(c.r[a0].w[0] + 192u) + 24u);
        g.cycles(7);
        co_await g.invoke(target, 0x00283058u);
        c.r[a0].d[0] = self;
        g.cycles(3);
        c.r[a1].d[0] = 0ull;
        co_await g.invoke(0x001D57C0u, 0x00283064u);
        g.cycles(1);
        c.r[v0].sd[0] = static_cast<std::int64_t>(flags << 48) >> 48;
        g.cycles(3);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            c.r[a0].d[0] = self;
            co_await g.invoke(0x00100400u, 0x0028307Cu);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_00284AA0 (self en a0): constructor; tabla en +196, cabecera limpia con 0xFFFF en +18, 00322CE0(self+32) y campos en
// +96..+112 y +128..+188 con 0 o 1.0f.
Task func_00284AA0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    set32(c.r[v1], 0x004D0000u - 20256u);
    c.r[v0].d[0] = 65535ull;
    g.write32(c.r[a0].w[0] + 196u, c.r[v1].w[0]);
    g.write16(c.r[a0].w[0], 0u);
    g.write16(c.r[a0].w[0] + 2u, 0u);
    g.write32(c.r[a0].w[0] + 4u, 0u);
    g.write32(c.r[a0].w[0] + 8u, 0u);
    g.write32(c.r[a0].w[0] + 12u, 0u);
    g.write16(c.r[a0].w[0] + 18u, c.r[v0].w[0]);
    g.cycles(16);
    set32(c.r[a0], static_cast<std::uint32_t>(self) + 32u);
    co_await g.invoke(0x00322CE0u, 0x00284AE0u);
    g.write32(self + 96u, 0u);
    set32(c.r[v1], 0x3F800000u);
    g.write32(self + 100u, 0u);
    c.r[v0].d[0] = self;
    g.write32(self + 104u, 0u);
    g.write32(self + 108u, c.r[v1].w[0]);
    g.write32(self + 112u, 0u);
    for (std::uint32_t offset = 128u; offset <= 188u; offset += 4u) {
        const bool one = offset == 140u || offset == 156u || offset == 172u || offset == 188u;
        g.write32(self + offset, one ? c.r[v1].w[0] : 0u);
    }
    g.cycles(27);
    co_return c.r[v0].d[0];
}

}  // namespace

namespace {

// FUN_00331040 (self en a0): si 0013EE30([[self]+12]) da 1, cierra lo que haya en +12 (002B74D0), toma el recurso de a1 (o
// el de [001363C0()+12]) y lo pasa por 00319DC0 y 001505F0.
Task func_00331040(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    set32(c.r[v0], g.read32(c.r[a0].w[0]));
    set32(c.r[a0], g.read32(c.r[v0].w[0] + 12u));
    g.cycles(9);
    std::uint64_t resource = c.r[a1].d[0];
    co_await g.invoke(0x0013EE30u, 0x00331064u);
    set32(c.r[v1], 1u);
    g.cycles(3);
    if (c.r[v0].d[0] == c.r[v1].d[0]) {
        set32(c.r[a0], g.read32(self + 12u));
        g.cycles(3);
        if (c.r[a0].d[0] != 0ull) {
            g.cycles(2);
            c.r[a1].d[0] = self;
            if (self != 0ull) {
                set32(c.r[a1], g.read32(self + 8u));
                g.cycles(1);
            }
            g.cycles(2);
            co_await g.invoke(0x002B74D0u, 0x00331090u);
            g.write32(self + 12u, 0u);
            g.cycles(1);
        }
        g.cycles(2);
        if (resource == 0ull) {
            g.cycles(2);
            co_await g.invoke(0x001363C0u, 0x003310CCu);
            g.cycles(2);
            resource = word(g.read32(c.r[v0].w[0] + 12u));
            co_await g.loop(0x0033109Cu);
        }
        g.cycles(2);
        c.r[a1].d[0] = self;
        if (self != 0ull) {
            set32(c.r[a1], g.read32(self + 8u));
            g.cycles(1);
        }
        g.cycles(2);
        c.r[a0].d[0] = resource;
        co_await g.invoke(0x00319DC0u, 0x003310B0u);
        set32(c.r[a0], g.read32(self + 4u));
        g.cycles(3);
        c.r[a1].d[0] = resource;
        co_await g.invoke(0x001505F0u, 0x003310BCu);
        g.cycles(2);
    } else {
        g.cycles(1);
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_00338250 (self en a0, cantidad en a1): guarda la cantidad en el halfword +0, pide 4 bytes por elemento (00100480),
// deja el puntero en +4, pone en cero cada palabra y el halfword +8.
Task func_00338250(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    g.write16(c.r[a0].w[0], c.r[a1].w[0]);
    c.r[v0].d[0] = g.read16(c.r[a0].w[0]);
    g.cycles(8);
    set32(c.r[a0], c.r[v0].w[0] << 2);
    co_await g.invoke(0x00100480u, 0x00338270u);
    g.write32(self + 4u, c.r[v0].w[0]);
    set32(c.r[v1], g.read32(self + 4u));
    g.cycles(4);
    if (c.r[v1].d[0] != 0ull) {
        c.r[v1].d[0] = g.read16(self);
        c.r[at].d[0] = 0ll < c.r[v1].sd[0] ? 1ull : 0ull;
        g.cycles(4);
        c.r[a2].d[0] = 0ull;
        if (c.r[at].d[0] != 0ull) {
            for (;;) {
                set32(c.r[a0], g.read32(self + 4u));
                c.r[v1].d[0] = c.r[a2].d[0] & 65535ull;
                set32(c.r[a1], c.r[v1].w[0] << 2);
                set32(c.r[v1], c.r[a2].w[0] + 1u);
                c.r[a2].d[0] = c.r[v1].d[0] & 65535ull;
                set32(c.r[v1], c.r[a0].w[0] + c.r[a1].w[0]);
                g.write32(c.r[v1].w[0], 0u);
                c.r[v1].d[0] = g.read16(self);
                c.r[v1].d[0] = c.r[a2].sd[0] < c.r[v1].sd[0] ? 1ull : 0ull;
                g.cycles(11);
                if (c.r[v1].d[0] == 0ull) break;
                co_await g.loop(0x00338290u);
            }
            g.cycles(1);
        }
    }
    g.write16(self + 8u, 0u);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_00352830 (self en a0): destructor; tablas propias, las tablas base, 00136DC0 y, segun a1, 00100400.
Task func_00352830(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint64_t flags = c.r[a1].d[0];
    g.cycles(7);
    if (self != 0ull) {
        set32(c.r[v1], 0x004D0000u - 7544u);
        g.write32(self + 56u, 0x004D0000u - 7552u);
        g.write32(self + 20u, c.r[v1].w[0]);
        g.cycles(10);
        g.write32(self + 36u, 0x004D0000u - 7532u);
        set32(c.r[v1], 0x004C0000u + 14024u);
        g.write32(self + 56u, 0x004C0000u + 14016u);
        c.r[a1].d[0] = 0ull;
        g.write32(self + 20u, c.r[v1].w[0]);
        set32(c.r[v0], 0x004C0000u + 14036u);
        g.cycles(11);
        g.write32(self + 36u, c.r[v0].w[0]);
        co_await g.invoke(0x00136DC0u, 0x003528A0u);
        c.r[v0].sd[0] = static_cast<std::int64_t>(flags << 48) >> 48;
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            c.r[a0].d[0] = self;
            co_await g.invoke(0x00100400u, 0x003528B8u);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_00352DB0 (self en a0): segun el halfword *self: 0 llama a 00352A00, 1 a 003528D0 y 2, con el estado (+48) del objeto
// de +68 en 4, lo cierra (metodo +44) y llama a 00136940(self).
Task demo_fight_update_00352DB0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    set32(c.r[v1], 2u);
    c.r[a1].d[0] = g.read16(c.r[a0].w[0]);
    g.cycles(7);
    if (c.r[a1].d[0] != c.r[v1].d[0]) {
        set32(c.r[v1], 1u);
        g.cycles(3);
        if (c.r[a1].d[0] != c.r[v1].d[0]) {
            g.cycles(2);
            if (c.r[a1].d[0] != 0ull) {
                g.cycles(5);
                co_return c.r[v0].d[0];
            }
            g.cycles(2);
            co_await g.invoke(0x00352A00u, 0x00352DF0u);
            g.cycles(2);
        } else {
            g.cycles(2);
            co_await g.invoke(0x003528D0u, 0x00352E00u);
            g.cycles(2);
        }
    } else {
        set32(c.r[a0], g.read32(self + 68u));
        set32(c.r[v1], 4u);
        set32(c.r[a1], g.read32(c.r[a0].w[0] + 48u));
        g.cycles(5);
        if (c.r[a1].d[0] == c.r[v1].d[0]) {
            g.cycles(2);
            if (c.r[a0].d[0] != 0ull) {
                const std::uint32_t target = g.read32(g.read32(c.r[a0].w[0] + 56u) + 44u);
                g.cycles(4);
                set32(c.r[a1], 1u);
                co_await g.invoke(target, 0x00352E34u);
            }
            c.r[a0].d[0] = self;
            g.cycles(3);
            g.write32(self + 68u, 0u);
            co_await g.invoke(0x00136940u, 0x00352E40u);
        }
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_00352E70 (self en a0): constructor; 00136ED0(self, 1536), tablas base y propias, +68 en cero.
Task demo_fight_construct_00352E70(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    set32(c.r[a1], 1536u);
    g.cycles(6);
    co_await g.invoke(0x00136ED0u, 0x00352E88u);
    write_task_tables_l28(g, self, 0x004D0000u - 7552u, 0x004D0000u - 7544u, 0x004D0000u - 7532u);
    g.write32(self + 68u, 0u);
    g.cycles(25);
    co_return c.r[v0].d[0];
}

// FUN_003B2DE0 (self en a0): constructor; 00136ED0(self, 1536), tablas base y propias, +64 y +76..+88 en cero.
Task func_003B2DE0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    set32(c.r[a1], 1536u);
    g.cycles(6);
    co_await g.invoke(0x00136ED0u, 0x003B2DF8u);
    write_task_tables_l28(g, self, 0x004D0000u + 2768u, 0x004D0000u + 2776u, 0x004D0000u + 2788u);
    for (std::uint32_t offset : {64u, 76u, 80u, 84u, 88u}) g.write32(self + offset, 0u);
    g.cycles(29);
    co_return c.r[v0].d[0];
}

// FUN_00388C80 (self en a0, f12): con el halfword de [gp-28968] en 1 o 5 llama a 00389670, 00388DE0, 00388D00, 00389410
// y 00388AB0(self+784, f12).
Task func_00388C80(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    set32(c.r[v1], 1u);
    set32(c.r[a0], g.read32(c.r[gp].w[0] - 28968u));
    c.r[a0].d[0] = g.read16(c.r[a0].w[0]);
    g.cycles(10);
    const std::uint32_t step = c.f[12];
    if (c.r[a0].d[0] != c.r[v1].d[0]) {
        set32(c.r[v1], 5u);
        g.cycles(3);
        if (c.r[a0].d[0] != c.r[v1].d[0]) {
            g.cycles(6);
            co_return c.r[v0].d[0];
        }
    }
    g.cycles(2);
    c.r[a0].d[0] = self;
    co_await g.invoke(0x00389670u, 0x00388CC4u);
    g.cycles(2);
    c.r[a0].d[0] = self;
    co_await g.invoke(0x00388DE0u, 0x00388CCCu);
    g.cycles(2);
    c.r[a0].d[0] = self;
    co_await g.invoke(0x00388D00u, 0x00388CD4u);
    g.cycles(2);
    c.r[a0].d[0] = self;
    co_await g.invoke(0x00389410u, 0x00388CDCu);
    set32(c.r[a0], static_cast<std::uint32_t>(self) + 784u);
    g.cycles(3);
    c.f[12] = step;
    co_await g.invoke(0x00388AB0u, 0x00388CE8u);
    g.cycles(2);
    co_await g.loop(0x00388CB4u);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_003B2D00 (self en a0): suelta los miembros de +64 (salvo que el byte +68 este puesto), +76, +80, +84 y +88 y los
// deja en cero.
Task func_003B2D00(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    set32(c.r[a0], g.read32(c.r[a0].w[0] + 64u));
    g.cycles(7);
    if (c.r[a0].d[0] != 0ull) {
        c.r[v0].d[0] = g.read8(self + 68u);
        g.cycles(3);
        if (c.r[v0].d[0] == 0ull) {
            g.cycles(2);
            const std::uint32_t target = g.read32(g.read32(c.r[a0].w[0] + 12u) + 8u);
            g.cycles(4);
            set32(c.r[a1], 1u);
            co_await g.invoke(target, 0x003B2D40u);
        }
    }
    g.write32(self + 64u, 0u);
    set32(c.r[a0], g.read32(self + 76u));
    g.cycles(4);
    if (c.r[a0].d[0] != 0ull) {
        const std::uint32_t target = g.read32(g.read32(c.r[a0].w[0] + 16u) + 8u);
        g.cycles(4);
        set32(c.r[a1], 1u);
        co_await g.invoke(target, 0x003B2D60u);
    }
    g.write32(self + 76u, 0u);
    g.cycles(3);
    set32(c.r[a0], g.read32(self + 80u));
    co_await g.invoke(0x00100380u, 0x003B2D6Cu);
    g.write32(self + 80u, 0u);
    g.cycles(3);
    set32(c.r[a0], g.read32(self + 84u));
    co_await g.invoke(0x00100400u, 0x003B2D78u);
    g.write32(self + 84u, 0u);
    set32(c.r[a0], g.read32(self + 88u));
    g.cycles(4);
    if (c.r[a0].d[0] != 0ull) {
        const std::uint32_t target = g.read32(g.read32(c.r[a0].w[0] + 56u) + 44u);
        g.cycles(4);
        set32(c.r[a1], 1u);
        co_await g.invoke(target, 0x003B2D98u);
    }
    g.write32(self + 88u, 0u);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

}  // namespace

// Lote 29 (2026-12-14, pc1).
namespace {

// Deja en v0 los 16 bits bajos de `flags` con signo y dice si son positivos.
bool positive_half_l29(Cpu &c, std::uint64_t flags) {
    c.r[v0].sd[0] = static_cast<std::int64_t>(flags << 48) >> 48;
    return c.r[v0].sd[0] > 0;
}

// Metodo `slot` de la tabla que el objeto guarda en `table_field`.
std::uint32_t method_l29(Guest &g, std::uint32_t object, std::uint32_t table_field, std::uint32_t slot) {
    return g.read32(g.read32(object + table_field) + slot);
}

// Deja en `reg` 32 bits con extension de signo: el valor i*132 (tamano de una entrada de equipo) sumado a base.
void team_entry_l29(Cpu &c, std::uint64_t team, std::uint64_t base) {
    c.r[v1].d[0] = team & 65535ull;
    set32(c.r[v0], c.r[v1].w[0] << 5);
    set32(c.r[v0], c.r[v0].w[0] + c.r[v1].w[0]);
    set32(c.r[v0], c.r[v0].w[0] << 2);
    set32(c.r[v0], static_cast<std::uint32_t>(base) + c.r[v0].w[0]);
}

// Avanza un contador de 16 bits; v1 queda en 1 mientras sea menor que `limit`.
bool advance_l29(Cpu &c, std::uint64_t &counter, std::int64_t limit) {
    set32(c.r[v1], static_cast<std::uint32_t>(counter) + 1u);
    counter = c.r[v1].d[0] & 65535ull;
    c.r[v1].d[0] = static_cast<std::int64_t>(counter) < limit ? 1ull : 0ull;
    return c.r[v1].d[0] != 0ull;
}

// FUN_0028A880 (nodo en a0, id en a1): engancha el nodo al final de la lista de [gp-28968]+72 y lo inicializa.
Task func_0028A880(Guest &g) {
    Cpu &c = *g.c;
    set32(c.r[v0], g.read32(c.r[gp].w[0] - 28968u));
    set32(c.r[a2], c.r[v0].w[0] + 64u);
    set32(c.r[v0], g.read32(c.r[v0].w[0] + 72u));
    g.cycles(7);
    if (c.r[v0].d[0] == 0ull) {
        g.cycles(2);
        g.write32(c.r[a2].w[0] + 8u, c.r[a0].w[0]);
        co_await g.loop(0x0028A8DCu);
    } else {
        set32(c.r[v1], c.r[v0].w[0] + 4u);
        set32(c.r[v0], g.read32(c.r[v0].w[0] + 4u));
        g.cycles(4);
        bool tail_found = c.r[v0].d[0] == 0ull;
        if (!tail_found) {
            set32(c.r[v1], c.r[v0].w[0] + 4u);
            set32(c.r[v0], g.read32(c.r[v0].w[0] + 4u));
            g.cycles(4);
            if (c.r[v0].d[0] != 0ull) {
                for (;;) {
                    set32(c.r[v1], c.r[v0].w[0] + 4u);
                    set32(c.r[v0], g.read32(c.r[v0].w[0] + 4u));
                    g.cycles(7);
                    if (c.r[v0].d[0] == 0ull) break;
                    co_await g.loop(0x0028A8BCu);
                }
            }
            g.write32(c.r[v1].w[0], c.r[a0].w[0]);
            g.cycles(1);
        }
        if (tail_found) {
            g.cycles(2);
            g.write32(c.r[v1].w[0], c.r[a0].w[0]);
            co_await g.loop(0x0028A8DCu);
        }
    }
    g.write32(c.r[a0].w[0], c.r[a2].w[0]);
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x3F800000u);
    g.write32(c.r[a0].w[0] + 16u, 0u);
    g.write32(c.r[a0].w[0] + 20u, c.r[v0].w[0]);
    g.write32(c.r[a0].w[0] + 24u, 0u);
    g.write32(c.r[a0].w[0] + 28u, 0u);
    g.write32(c.r[a0].w[0] + 40u, 0u);
    g.write32(c.r[a0].w[0] + 36u, 0u);
    g.write8(c.r[a0].w[0] + 32u, 0u);
    g.write16(c.r[a0].w[0] + 60u, static_cast<std::uint16_t>(c.r[a1].w[0]));
    set32(c.r[a0], c.r[a0].w[0] + 44u);
    g.cycles(13);
    set32(c.r[a1], 1024u);
    co_await g.invoke(0x00338250u, 0x0028A910u);
    g.cycles(2);
    g.cycles(2);
    co_return c.r[v0].d[0];
}

// FUN_001D57C0 (self en a0): destructor con tabla en +192; cierra los miembros y libera si a1 es positivo.
Task func_001D57C0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint64_t flags = c.r[a1].d[0];
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    g.cycles(7);
    if (self != 0ull) {
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x004C0000u);
        set32(c.r[v0], c.r[v0].w[0] - 1648u);
        g.write32(base + 192u, c.r[v0].w[0]);
        std::uint32_t target = method_l29(g, c.r[a0].w[0], 192u, 24u);
        g.cycles(7);
        co_await g.invoke(target, 0x001D57F8u);
        g.cycles(2);
        if (self != 0ull) {
            c.r[v0].sd[0] = static_cast<std::int32_t>(0x004C0000u);
            set32(c.r[v0], c.r[v0].w[0] - 3152u);
            g.write32(base + 192u, c.r[v0].w[0]);
            target = method_l29(g, base, 192u, 24u);
            g.cycles(7);
            c.r[a0].d[0] = self;
            co_await g.invoke(target, 0x001D581Cu);
            g.cycles(2);
            if (self != 0ull) {
                c.r[v0].sd[0] = static_cast<std::int32_t>(0x004C0000u);
                c.r[a0].d[0] = self;
                set32(c.r[v0], c.r[v0].w[0] - 22960u);
                g.cycles(5);
                g.write32(base + 16u, c.r[v0].w[0]);
                co_await g.invoke(0x00154110u, 0x001D5838u);
                c.r[a0].d[0] = self;
                g.cycles(3);
                c.r[a1].d[0] = 0ull;
                co_await g.invoke(0x00154CD0u, 0x001D5844u);
            }
        }
        const bool release = positive_half_l29(c, flags);
        g.cycles(4);
        if (release) {
            g.cycles(2);
            c.r[a0].d[0] = self;
            co_await g.invoke(0x00100400u, 0x001D585Cu);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_0027AA20 (self en a0): destructor con dos niveles de tablas (+56, +20, +36).
Task func_0027AA20(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint64_t flags = c.r[a1].d[0];
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    g.cycles(7);
    if (self != 0ull) {
        set32(c.r[v0], 0x004D0000u - 7472u);
        set32(c.r[v1], 0x004D0000u - 7464u);
        g.write32(base + 56u, c.r[v0].w[0]);
        g.write32(base + 20u, c.r[v1].w[0]);
        set32(c.r[v0], 0x004D0000u - 7452u);
        g.cycles(10);
        g.write32(base + 36u, c.r[v0].w[0]);
        co_await g.invoke(0x00353080u, 0x0027AA64u);
        g.cycles(2);
        if (self != 0ull) {
            set32(c.r[v0], 0x004D0000u - 7248u);
            set32(c.r[v1], 0x004D0000u - 7240u);
            g.write32(base + 56u, c.r[v0].w[0]);
            c.r[a0].d[0] = self;
            g.write32(base + 20u, c.r[v1].w[0]);
            set32(c.r[v0], 0x004D0000u - 7228u);
            g.cycles(11);
            g.write32(base + 36u, c.r[v0].w[0]);
            co_await g.invoke(0x003537A0u, 0x0027AA98u);
            c.r[a0].d[0] = self;
            g.cycles(3);
            c.r[a1].d[0] = 0ull;
            co_await g.invoke(0x00136DC0u, 0x0027AAA4u);
        }
        const bool release = positive_half_l29(c, flags);
        g.cycles(4);
        if (release) {
            g.cycles(2);
            c.r[a0].d[0] = self;
            co_await g.invoke(0x00100400u, 0x0027AABCu);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_002806F0 (self en a0): por cada luchador de los 2 equipos, borra los bytes 65-68 del objeto en +16620.
Task func_002806F0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    std::uint64_t team = 0ull;
    g.write8(c.r[a0].w[0] + 2235u, 0u);
    g.cycles(9);
    for (;;) {
        std::uint64_t slot = 0ull;
        team_entry_l29(c, team, self);
        const std::uint64_t entry = word(c.r[v0].w[0] + 276u);
        g.cycles(7);
        for (;;) {
            c.r[a0].d[0] = entry;
            g.cycles(3);
            c.r[a1].d[0] = slot;
            co_await g.invoke(0x0028A510u, 0x0028073Cu);
            g.cycles(2);
            if (c.r[v0].d[0] != 0ull) {
                set32(c.r[v1], g.read32(c.r[v0].w[0] + 16620u));
                g.cycles(3);
                if (c.r[v1].d[0] != 0ull) {
                    g.write8(c.r[v1].w[0] + 68u, 0u);
                    g.write8(c.r[v1].w[0] + 67u, 0u);
                    g.write8(c.r[v1].w[0] + 66u, 0u);
                    g.write8(c.r[v1].w[0] + 65u, 0u);
                    g.cycles(4);
                }
            }
            const bool more = advance_l29(c, slot, 16);
            g.cycles(5);
            if (!more) break;
            co_await g.loop(0x00280730u);
        }
        const bool more = advance_l29(c, team, 2);
        g.cycles(5);
        if (!more) break;
        co_await g.loop(0x00280714u);
    }
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_001D3880 (self en a0): destructor de un bloque con cinco reservas; libera self si a1 es positivo.
Task func_001D3880(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint64_t flags = c.r[a1].d[0];
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    g.cycles(7);
    if (self != 0ull) {
        set32(c.r[v0], g.read32(base));
        g.cycles(3);
        if (c.r[v0].d[0] != 0ull) {
            g.cycles(2);
            set32(c.r[a0], c.r[v0].w[0] + 36u);
            co_await g.invoke(0x00154110u, 0x001D38B0u);
            set32(c.r[v0], g.read32(base));
            g.cycles(3);
            set32(c.r[a0], c.r[v0].w[0] + 72u);
            co_await g.invoke(0x00154110u, 0x001D38BCu);
            set32(c.r[v0], g.read32(base));
            g.cycles(3);
            set32(c.r[a0], c.r[v0].w[0] + 108u);
            co_await g.invoke(0x00154110u, 0x001D38C8u);
        }
        g.cycles(2);
        set32(c.r[a0], g.read32(base + 8u));
        co_await g.invoke(0x00100380u, 0x001D38D0u);
        g.write32(base + 8u, 0u);
        g.cycles(3);
        set32(c.r[a0], g.read32(base + 12u));
        co_await g.invoke(0x00100380u, 0x001D38DCu);
        g.write32(base + 12u, 0u);
        g.cycles(3);
        set32(c.r[a0], g.read32(base + 16u));
        co_await g.invoke(0x00100380u, 0x001D38E8u);
        g.write32(base + 16u, 0u);
        g.cycles(3);
        set32(c.r[a0], g.read32(base + 4u));
        co_await g.invoke(0x00100380u, 0x001D38F4u);
        g.write32(base + 4u, 0u);
        set32(c.r[a0], g.read32(base));
        g.cycles(5);
        set32(c.r[a1], 0x00140000u - 24448u);
        co_await g.invoke(0x00101F90u, 0x001D3908u);
        const bool release = positive_half_l29(c, flags);
        g.cycles(4);
        g.write32(base, 0u);
        if (release) {
            g.cycles(2);
            c.r[a0].d[0] = self;
            co_await g.invoke(0x00100400u, 0x001D3920u);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_00280950 (self en a0, f12): pone +20 = f12 y limpia +32, +36 y +40 de cada luchador de los 2 equipos.
Task func_00280950(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t value = c.f[12];
    std::uint64_t team = 0ull;
    g.cycles(10);
    for (;;) {
        std::uint64_t slot = 0ull;
        team_entry_l29(c, team, self);
        const std::uint64_t entry = word(c.r[v0].w[0] + 276u);
        g.cycles(8);
        for (;;) {
            c.r[a0].d[0] = entry;
            g.cycles(3);
            c.r[a1].d[0] = slot;
            co_await g.invoke(0x0028A550u, 0x002809A4u);
            g.cycles(2);
            if (c.r[v0].d[0] != 0ull) {
                g.write32(c.r[v0].w[0] + 40u, 0u);
                g.write32(c.r[v0].w[0] + 36u, 0u);
                g.write8(c.r[v0].w[0] + 32u, 0u);
                g.write32(c.r[v0].w[0] + 20u, value);
                g.cycles(5);
            }
            const bool more = advance_l29(c, slot, 16);
            g.cycles(5);
            if (!more) break;
            co_await g.loop(0x00280998u);
        }
        const bool more = advance_l29(c, team, 2);
        g.cycles(5);
        if (!more) break;
        co_await g.loop(0x00280978u);
    }
    g.cycles(8);
    co_return c.r[v0].d[0];
}

// FUN_00280890 (self en a0): a cada luchador cuyo metodo +96 da distinto de cero lo pasa a 0029E380.
Task func_00280890(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    std::uint64_t team = 0ull;
    g.cycles(9);
    for (;;) {
        std::uint64_t slot = 0ull;
        team_entry_l29(c, team, self);
        const std::uint64_t entry = word(c.r[v0].w[0] + 276u);
        g.cycles(7);
        for (;;) {
            c.r[a0].d[0] = entry;
            g.cycles(3);
            c.r[a1].d[0] = slot;
            co_await g.invoke(0x0028A510u, 0x002808DCu);
            const std::uint64_t fighter = c.r[v0].d[0];
            g.cycles(3);
            if (fighter != 0ull) {
                const std::uint32_t target = method_l29(g, static_cast<std::uint32_t>(fighter), 12u, 96u);
                g.cycles(4);
                c.r[a0].d[0] = fighter;
                co_await g.invoke(target, 0x002808F8u);
                g.cycles(2);
                if (c.r[v0].d[0] != 0ull) {
                    g.cycles(2);
                    c.r[a0].d[0] = fighter;
                    co_await g.invoke(0x0029E380u, 0x00280908u);
                }
            }
            const bool more = advance_l29(c, slot, 16);
            g.cycles(5);
            if (!more) break;
            co_await g.loop(0x002808D0u);
        }
        const bool more = advance_l29(c, team, 2);
        g.cycles(5);
        if (!more) break;
        co_await g.loop(0x002808B4u);
    }
    g.cycles(8);
    co_return c.r[v0].d[0];
}

// FUN_00276660 (self en a0): destructor con tablas en +12 y +56 y un miembro en +44.
Task func_00276660(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint64_t flags = c.r[a1].d[0];
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    g.cycles(7);
    if (self != 0ull) {
        set32(c.r[v1], 0x004D0000u - 20240u);
        set32(c.r[v0], 0x004D0000u - 20216u);
        g.write32(base + 12u, c.r[v1].w[0]);
        g.cycles(7);
        g.write32(base + 56u, c.r[v0].w[0]);
        co_await g.invoke(0x0028A6D0u, 0x00276698u);
        set32(c.r[a0], base + 44u);
        g.cycles(3);
        if (c.r[a0].d[0] != 0ull) {
            set32(c.r[v0], 0x004D0000u - 20696u);
            g.cycles(4);
            g.write32(base + 56u, c.r[v0].w[0]);
            co_await g.invoke(0x00338220u, 0x0027670Cu);
            g.cycles(2);
            co_await g.loop(0x002766A4u);
        }
        g.cycles(2);
        if (self != 0ull) {
            set32(c.r[v0], 0x004C0000u - 26048u);
            g.write32(base + 12u, c.r[v0].w[0]);
            const std::uint32_t target = method_l29(g, base, 12u, 20u);
            g.cycles(7);
            c.r[a0].d[0] = self;
            co_await g.invoke(target, 0x002766C8u);
            g.cycles(2);
            if (self != 0ull) {
                set32(c.r[v0], 0x004C0000u - 26080u);
                g.write32(base + 12u, c.r[v0].w[0]);
                g.cycles(3);
            }
        }
        const bool release = positive_half_l29(c, flags);
        g.cycles(4);
        if (release) {
            g.cycles(2);
            c.r[a0].d[0] = self;
            co_await g.invoke(0x00100400u, 0x002766F4u);
        }
    }
    g.cycles(2);
    c.r[v0].d[0] = self;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_00276D50 (self en a0): tras 002AE7D0, elige el estado de +0 segun +68, +431 y +432.
Task match_after_result_00276D50(Guest &g) {
    Cpu &c = *g.c;
    set32(c.r[v0], g.read32(c.r[a0].w[0] + 140u));
    const std::uint32_t base = c.r[a0].w[0];
    g.cycles(7);
    set32(c.r[a0], g.read32(c.r[v0].w[0] + 1160u));
    co_await g.invoke(0x002AE7D0u, 0x00276D6Cu);
    const auto set_state = [&](std::uint32_t state) {
        set32(c.r[v1], state);
        g.write16(base, static_cast<std::uint16_t>(c.r[v1].w[0]));
        g.write16(base + partida::paso, paso_partida::crea_combate);
        g.write8(base + 435u, 0u);
    };
    set32(c.r[v1], g.read32(base + partida::tipo_fin));
    set32(c.r[a0], 1u);
    g.cycles(4);
    if (c.r[v1].d[0] == c.r[a0].d[0]) {
        c.r[v1].d[0] = g.read8(base + 432u);
        g.cycles(3);
        if (c.r[v1].d[0] != 0ull) {
            set_state(14u);
            g.cycles(5);
        } else {
            set_state(4u);
            g.cycles(4);
        }
    } else {
        c.r[v1].d[0] = g.read8(base + 431u);
        g.cycles(3);
        if (c.r[v1].d[0] != 0ull) {
            g.write8(base + 66u, static_cast<std::uint8_t>(c.r[a0].w[0]));
            set_state(12u);
            g.cycles(6);
            co_await g.loop(0x00276DECu);
        } else {
            c.r[v1].d[0] = g.read8(base + 432u);
            g.cycles(3);
            set_state(c.r[v1].d[0] != 0ull ? 14u : 4u);
            g.cycles(5);
        }
    }
    g.cycles(2);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_00333340 (self en a0): descuenta de +20 los luchadores que no cumplen el metodo +92 y lo acumula en +22.
Task func_00333340(Guest &g) {
    Cpu &c = *g.c;
    c.r[v1].d[0] = g.read16(c.r[a0].w[0] + 20u);
    g.cycles(8);
    const std::uint32_t base = c.r[a0].w[0];
    if (c.r[v1].d[0] != 0ull) {
        std::uint64_t passed = 0ull;
        std::uint64_t slot = 0ull;
        g.cycles(2);
        for (;;) {
            c.r[a0].d[0] = g.read16(base + 16u);
            c.r[a1].d[0] = slot & 65535ull;
            set32(c.r[v0], g.read32(c.r[gp].w[0] - 28968u));
            set32(c.r[v1], c.r[a0].w[0] << 5);
            set32(c.r[v1], c.r[v1].w[0] + c.r[a0].w[0]);
            set32(c.r[v1], c.r[v1].w[0] << 2);
            set32(c.r[v0], c.r[v0].w[0] + c.r[v1].w[0]);
            g.cycles(9);
            set32(c.r[a0], c.r[v0].w[0] + 276u);
            co_await g.invoke(0x0028A510u, 0x00333394u);
            c.r[a0].d[0] = c.r[v0].d[0];
            g.cycles(3);
            if (c.r[a0].d[0] != 0ull) {
                const std::uint32_t target = method_l29(g, c.r[a0].w[0], 12u, 92u);
                g.cycles(4);
                co_await g.invoke(target, 0x003333B0u);
                g.cycles(2);
                if (c.r[v0].d[0] != 0ull) {
                    set32(c.r[v1], static_cast<std::uint32_t>(passed) + 1u);
                    passed = c.r[v1].d[0] & 65535ull;
                    g.cycles(2);
                }
            }
            slot = word(static_cast<std::uint32_t>(slot) + 1u);
            c.r[v1].d[0] = static_cast<std::int64_t>(slot) < 16 ? 1ull : 0ull;
            g.cycles(4);
            if (c.r[v1].d[0] == 0ull) break;
            co_await g.loop(0x00333370u);
        }
        c.r[a1].d[0] = g.read16(base + 20u);
        c.r[a0].d[0] = passed & 65535ull;
        c.r[v1].d[0] = g.read16(base + 22u);
        set32(c.r[a0], c.r[a1].w[0] - c.r[a0].w[0]);
        c.r[a0].d[0] = c.r[a0].d[0] & 65535ull;
        set32(c.r[v1], c.r[v1].w[0] + c.r[a0].w[0]);
        g.write16(base + 22u, static_cast<std::uint16_t>(c.r[v1].w[0]));
        g.cycles(9);
        g.write16(base + 20u, 0u);
        co_await g.loop(0x00333360u);
    }
    g.cycles(2);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_00282560 (self en a0): destructor con cuatro tablas (+68, +128, +92, +108) y un miembro en +72.
Task func_00282560(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint64_t flags = c.r[a1].d[0];
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    g.cycles(7);
    if (self != 0ull) {
        set32(c.r[v1], 0x004D0000u - 20384u);
        set32(c.r[v0], 0x004D0000u - 20364u);
        g.write32(base + 68u, c.r[v1].w[0]);
        g.write32(base + 128u, c.r[v0].w[0]);
        set32(c.r[v1], 0x004D0000u - 20356u);
        set32(c.r[v0], 0x004D0000u - 20344u);
        g.write32(base + 92u, c.r[v1].w[0]);
        g.cycles(13);
        g.write32(base + 108u, c.r[v0].w[0]);
        if (self != 0ull) {
            set32(c.r[v1], 0x004C0000u + 13488u);
            set32(c.r[v0], 0x004C0000u + 13508u);
            g.write32(base + 68u, c.r[v1].w[0]);
            g.write32(base + 128u, c.r[v0].w[0]);
            set32(c.r[v1], 0x004C0000u + 13516u);
            set32(c.r[v0], 0x004C0000u + 13528u);
            g.write32(base + 92u, c.r[v1].w[0]);
            g.cycles(13);
            g.write32(base + 108u, c.r[v0].w[0]);
            co_await g.invoke(0x0021FA50u, 0x002825E4u);
            set32(c.r[a0], base + 72u);
            g.cycles(3);
            c.r[a1].d[0] = 0ull;
            co_await g.invoke(0x00136DC0u, 0x002825F0u);
            c.r[a0].d[0] = self;
            g.cycles(3);
            c.r[a1].d[0] = 0ull;
            co_await g.invoke(0x001CCEB0u, 0x002825FCu);
        }
        const bool release = positive_half_l29(c, flags);
        g.cycles(4);
        if (release) {
            g.cycles(2);
            c.r[a0].d[0] = self;
            co_await g.invoke(0x00100400u, 0x00282614u);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

}  // namespace

namespace {

// Carga en a0 el miembro guardado en `address`; si existe deja en `target` su metodo de borrado y a1 = 1.
bool member_to_delete_l29(Guest &g, std::uint32_t address, std::uint32_t table, std::uint32_t slot, std::uint32_t &target) {
    Cpu &c = *g.c;
    set32(c.r[a0], g.read32(address));
    if (c.r[a0].d[0] == 0ull) return false;
    target = method_l29(g, c.r[a0].w[0], table, slot);
    g.cycles(4);
    set32(c.r[a1], 1u);
    return true;
}

// FUN_00283350 (self en a0): borra los miembros de +1156, +1160, +1976, +1980, +1984 y +1988.
Task func_00283350(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = c.r[a0].w[0];
    std::uint32_t target = 0u;
    g.cycles(7);
    if (member_to_delete_l29(g, base + 1156u, 56u, 44u, target)) co_await g.invoke(target, 0x0028337Cu);
    g.write32(base + 1156u, 0u);
    g.cycles(4);
    if (member_to_delete_l29(g, base + 1160u, 56u, 44u, target)) co_await g.invoke(target, 0x0028339Cu);
    g.write32(base + 1160u, 0u);
    g.write32(c.r[gp].w[0] - 29108u, 0u);
    g.cycles(5);
    if (member_to_delete_l29(g, base + 1976u, 56u, 44u, target)) co_await g.invoke(target, 0x002833C0u);
    g.write32(base + 1976u, 0u);
    g.cycles(4);
    if (member_to_delete_l29(g, base + 1980u, 192u, 20u, target)) co_await g.invoke(target, 0x002833E0u);
    g.write32(base + 1980u, 0u);
    g.cycles(3);
    set32(c.r[a0], g.read32(base + 1984u));
    co_await g.invoke(0x00100400u, 0x002833ECu);
    g.write32(base + 1984u, 0u);
    g.cycles(4);
    if (member_to_delete_l29(g, base + 1988u, 848u, 8u, target)) co_await g.invoke(target, 0x0028340Cu);
    g.write32(base + 1988u, 0u);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_001DADF0 (self en a0): destructor con tablas en +56, +20 y +36 y miembros en +72 a +84.
Task func_001DADF0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint64_t flags = c.r[a1].d[0];
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    g.cycles(7);
    if (self != 0ull) {
        set32(c.r[v0], 0x004C0000u - 672u);
        set32(c.r[v1], 0x004C0000u - 664u);
        g.write32(base + 56u, c.r[v0].w[0]);
        g.write32(base + 20u, c.r[v1].w[0]);
        set32(c.r[v0], 0x004C0000u - 652u);
        g.write32(base + 36u, c.r[v0].w[0]);
        std::uint32_t target = 0u;
        g.cycles(12);
        if (member_to_delete_l29(g, base + 80u, 16u, 8u, target)) co_await g.invoke(target, 0x001DAE4Cu);
        g.write32(base + 80u, 0u);
        g.cycles(4);
        if (member_to_delete_l29(g, base + 84u, 16u, 8u, target)) co_await g.invoke(target, 0x001DAE6Cu);
        g.write32(base + 84u, 0u);
        g.cycles(3);
        set32(c.r[a0], g.read32(base + 72u));
        co_await g.invoke(0x00100380u, 0x001DAE78u);
        g.write32(base + 72u, 0u);
        g.cycles(3);
        set32(c.r[a0], g.read32(base + 76u));
        co_await g.invoke(0x00100380u, 0x001DAE84u);
        c.r[a0].d[0] = self;
        c.r[a1].d[0] = 0ull;
        g.cycles(4);
        g.write32(base + 76u, 0u);
        co_await g.invoke(0x00136DC0u, 0x001DAE94u);
        const bool release = positive_half_l29(c, flags);
        g.cycles(4);
        if (release) {
            g.cycles(2);
            c.r[a0].d[0] = self;
            co_await g.invoke(0x00100400u, 0x001DAEACu);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_0027A770 (self en a0, equipo en a1): crea el objeto de +148 para el luchador activo del equipo.
Task func_0027A770(Guest &g) {
    Cpu &c = *g.c;
    set32(c.r[v0], 0u - 1u);
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    set32(c.r[v1], g.read32(base + 140u));
    const std::uint64_t team = c.r[a1].d[0];
    c.r[a1].d[0] = team & 65535ull;
    set32(c.r[a0], c.r[a1].w[0] << 5);
    set32(c.r[a0], c.r[a0].w[0] + c.r[a1].w[0]);
    set32(c.r[a0], c.r[a0].w[0] << 2);
    set32(c.r[v1], c.r[v1].w[0] + c.r[a0].w[0]);
    set32(c.r[a0], c.r[v1].w[0] + 276u);
    c.r[v1].sd[0] = static_cast<std::int16_t>(g.read16(c.r[v1].w[0] + 404u));
    g.cycles(19);
    if (c.r[v1].d[0] == c.r[v0].d[0]) {
        g.cycles(2);
        c.r[a0].d[0] = 0ull;
    } else {
        set32(c.r[v0], c.r[v1].w[0] << 2);
        set32(c.r[v0], c.r[v0].w[0] + c.r[a0].w[0]);
        set32(c.r[a0], g.read32(c.r[v0].w[0] + 64u));
        g.cycles(3);
    }
    g.cycles(2);
    co_await g.invoke(0x002B0C30u, 0x0027A7D8u);
    const std::uint64_t fighter = c.r[v0].d[0];
    g.cycles(3);
    set32(c.r[a0], 92u);
    co_await g.invoke(0x00100590u, 0x0027A7E4u);
    g.cycles(2);
    const std::uint64_t object = c.r[v0].d[0];
    if (object != 0ull) {
        g.cycles(2);
        c.r[a0].d[0] = object;
        co_await g.invoke(0x003B2DE0u, 0x0027A7F4u);
    }
    g.write32(base + 148u, static_cast<std::uint32_t>(object));
    g.cycles(3);
    c.r[a0].d[0] = g.read16(static_cast<std::uint32_t>(fighter) + luchador::id_personaje);
    co_await g.invoke(0x001D8740u, 0x0027A800u);
    c.r[a1].d[0] = c.r[v0].d[0];
    c.r[a2].d[0] = team << 48;
    set32(c.r[v0], g.read32(base + 140u));
    set32(c.r[a0], g.read32(base + 148u));
    set32(c.r[a3], g.read32(c.r[v0].w[0] + 1152u));
    g.cycles(7);
    c.r[a2].sd[0] = c.r[a2].sd[0] >> 48;
    co_await g.invoke(0x003B2DB0u, 0x0027A81Cu);
    set32(c.r[a1], g.read32(base + 148u));
    g.cycles(3);
    c.r[a0].d[0] = self;
    co_await g.invoke(0x00137320u, 0x0027A828u);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_0027DDB0 (self en a0, a1 y a2): si no esta ocupado y a2 lo admite, guarda el par y pasa al estado 3.
Task battle_start_reborn_scene_0027DDB0(Guest &g) {
    Cpu &c = *g.c;
    c.r[v0].d[0] = g.read8(c.r[a0].w[0] + 2231u);
    g.cycles(7);
    const std::uint32_t base = c.r[a0].w[0];
    if (c.r[v0].d[0] != 0ull) {
        g.cycles(2);
        c.r[v0].d[0] = 0ull;
        g.cycles(1);
        g.cycles(4);
        co_return c.r[v0].d[0];
    }
    c.r[a0].d[0] = g.read16(c.r[a2].w[0] + 1078u);
    c.r[v1].d[0] = c.r[a0].sd[0] < 29 ? 1ull : 0ull;
    g.cycles(4);
    c.r[v0].d[0] = 0ull;
    if (c.r[v1].d[0] != 0ull) {
        g.cycles(2);
        c.r[v1].d[0] = 0ull;
        co_await g.loop(0x0027DDF4u);
    } else {
        c.r[1].d[0] = c.r[a0].sd[0] < 38 ? 1ull : 0ull;
        g.cycles(3);
        if (c.r[1].d[0] == 0ull) {
            c.r[v1].d[0] = 2ull;
            g.cycles(1);
        } else {
            g.cycles(2);
            c.r[v1].d[0] = 1ull;
        }
    }
    c.r[v1].d[0] = c.r[v1].d[0] & 65535ull;
    g.cycles(3);
    if (c.r[v1].d[0] == 0ull) {
        c.r[a0].d[0] = g.read16(c.r[a2].w[0] + 1088u);
        set32(c.r[v1], 3u);
        g.cycles(4);
        if (c.r[a0].d[0] != c.r[v1].d[0]) {
            g.write32(base + combate::escena_atacante, c.r[a1].w[0]);
            g.write32(base + combate::escena_victima, c.r[a2].w[0]);
            set32(c.r[v0], g.read32(base + combate::escena_atacante));
            std::uint64_t part = word(c.r[v0].w[0] + 16224u);
            g.cycles(6);
            c.r[a0].d[0] = part;
            co_await g.invoke(0x002B4550u, 0x0027DE28u);
            g.write32(static_cast<std::uint32_t>(part) + 100u, c.f[0]);
            set32(c.r[v0], g.read32(base + combate::escena_victima));
            part = word(c.r[v0].w[0] + 16224u);
            g.cycles(5);
            c.r[a0].d[0] = part;
            co_await g.invoke(0x002B4550u, 0x0027DE3Cu);
            g.write32(static_cast<std::uint32_t>(part) + 100u, c.f[0]);
            set32(c.r[v0], 1u);
            g.write8(base + combate::control_bloqueado, static_cast<std::uint8_t>(c.r[v0].w[0]));
            set32(c.r[v0], 3u);
            g.write16(base, static_cast<std::uint16_t>(c.r[v0].w[0]));
            c.r[v0].d[0] = 1ull;
            g.write16(base + combate::paso, 0u);
            g.cycles(9);
            g.cycles(4);
            co_return c.r[v0].d[0];
        }
    }
    g.cycles(1);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_002807B0 (self en a0): con +2234 activo pone a 1 los bytes 65-68 de cada luchador; si no, marca +2235.
Task func_002807B0(Guest &g) {
    Cpu &c = *g.c;
    c.r[v1].d[0] = g.read8(c.r[a0].w[0] + 2234u);
    g.cycles(9);
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    if (c.r[v1].d[0] != 0ull) {
        g.write8(base + combate::control_bloqueado, 0u);
        std::uint64_t team = 0ull;
        g.cycles(2);
        for (;;) {
            std::uint64_t slot = 0ull;
            team_entry_l29(c, team, self);
            const std::uint64_t entry = word(c.r[v0].w[0] + 276u);
            g.cycles(7);
            for (;;) {
                c.r[a0].d[0] = entry;
                g.cycles(3);
                c.r[a1].d[0] = slot;
                co_await g.invoke(0x0028A510u, 0x00280804u);
                g.cycles(2);
                if (c.r[v0].d[0] != 0ull) {
                    set32(c.r[a0], g.read32(c.r[v0].w[0] + 16620u));
                    g.cycles(3);
                    if (c.r[a0].d[0] != 0ull) {
                        set32(c.r[v1], 1u);
                        g.write8(c.r[a0].w[0] + 65u, 1u);
                        g.write8(c.r[a0].w[0] + 66u, 1u);
                        g.write8(c.r[a0].w[0] + 67u, 1u);
                        g.write8(c.r[a0].w[0] + 68u, 1u);
                        g.cycles(6);
                    }
                }
                const bool more = advance_l29(c, slot, 16);
                g.cycles(5);
                if (!more) break;
                co_await g.loop(0x002807F8u);
            }
            const bool more = advance_l29(c, team, 2);
            g.cycles(5);
            if (!more) break;
            co_await g.loop(0x002807DCu);
        }
        g.cycles(2);
    } else {
        set32(c.r[v1], 1u);
        g.cycles(3);
        g.write8(base + combate::control_bloqueado, static_cast<std::uint8_t>(c.r[v1].w[0]));
        co_await g.loop(0x00280858u);
        g.cycles(2);
    }
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_00284830 (nodo en a0): devuelve el final de la cadena de +8, siguiendo desde el octavo eslabon con 00284910.
Task func_00284830(Guest &g) {
    Cpu &c = *g.c;
    c.r[v0].d[0] = c.r[a0].d[0];
    set32(c.r[a0], g.read32(c.r[a0].w[0] + 8u));
    g.cycles(7);
    if (c.r[a0].d[0] == 0ull) {
        g.cycles(1);
        g.cycles(3);
        co_return c.r[v0].d[0];
    }
    // Los seis primeros eslabones alternan v1 y v0; `depth` cuenta los no nulos vistos desde el segundo.
    unsigned from = a0;
    unsigned depth = 0u;
    for (; depth < 6u; ++depth) {
        const unsigned next = (depth & 1u) == 0u ? v1 : v0;
        set32(c.r[next], g.read32(c.r[from].w[0] + 8u));
        g.cycles(3);
        if (c.r[next].d[0] == 0ull) break;
        from = next;
    }
    if (depth == 6u) {
        const std::uint64_t node = word(g.read32(c.r[v0].w[0] + 8u));
        g.cycles(3);
        if (node != 0ull) {
            std::uint64_t last = node;
            g.cycles(2);
            c.r[a0].d[0] = node;
            co_await g.invoke(0x00284910u, 0x002848CCu);
            g.cycles(2);
            if (c.r[v0].d[0] != 0ull) {
                g.cycles(2);
                c.r[a0].d[0] = node;
                co_await g.invoke(0x00284910u, 0x002848E4u);
                g.cycles(2);
                c.r[a0].d[0] = c.r[v0].d[0];
                co_await g.invoke(0x00284830u, 0x002848ECu);
                g.cycles(2);
                last = c.r[v0].d[0];
                co_await g.loop(0x002848D4u);
            }
            g.cycles(2);
            c.r[v0].d[0] = last;
            co_await g.loop(0x002848A0u);
        }
    }
    // Retorno: se copia el ultimo eslabon de registro en registro hasta a0, un ciclo por copia.
    const unsigned copies[6][2] = {{v1, v0}, {v0, v1}, {v1, v0}, {v0, v1}, {v1, v0}, {a0, v1}};
    for (unsigned i = 6u - depth; i < 6u; ++i) {
        c.r[copies[i][0]].d[0] = c.r[copies[i][1]].d[0];
        g.cycles(1);
    }
    c.r[v0].d[0] = c.r[a0].d[0];
    g.cycles(3);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_00281BD0 (self en a0): tras 0027F980, apaga dos banderas y llama a los metodos de sus miembros y de los 2 equipos.
Task func_00281BD0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    g.cycles(6);
    co_await g.invoke(0x0027F980u, 0x00281BE8u);
    set32(c.r[v0], g.read32(base + 112u));
    g.write8(c.r[v0].w[0] + 228u, 0u);
    set32(c.r[v0], g.read32(base + 124u));
    g.write8(c.r[v0].w[0] + 228u, 0u);
    set32(c.r[a0], g.read32(base + 128u));
    std::uint32_t target = method_l29(g, c.r[a0].w[0], 12u, 24u);
    g.cycles(9);
    co_await g.invoke(target, 0x00281C0Cu);
    set32(c.r[a0], g.read32(base + 132u));
    target = method_l29(g, c.r[a0].w[0], 80u, 20u);
    g.cycles(5);
    c.r[a1].d[0] = 0ull;
    co_await g.invoke(target, 0x00281C20u);
    set32(c.r[a0], g.read32(base + 1156u));
    target = method_l29(g, c.r[a0].w[0], 56u, 84u);
    g.cycles(5);
    co_await g.invoke(target, 0x00281C34u);
    set32(c.r[a0], g.read32(base + 1160u));
    g.cycles(3);
    if (c.r[a0].d[0] != 0ull) {
        const std::uint32_t table = g.read32(c.r[a0].w[0] + 56u);
        set32(c.r[a2], g.read32(base + 120u));
        target = g.read32(table + 136u);
        g.cycles(5);
        set32(c.r[a1], g.read32(base + 116u));
        co_await g.invoke(target, 0x00281C54u);
    }
    std::uint64_t team = 0ull;
    g.cycles(1);
    for (;;) {
        c.r[v1].d[0] = team & 65535ull;
        set32(c.r[a1], g.read32(base + 120u));
        team_entry_l29(c, team, self);
        target = method_l29(g, c.r[v0].w[0], 288u, 40u);
        g.cycles(10);
        set32(c.r[a0], c.r[v0].w[0] + 276u);
        co_await g.invoke(target, 0x00281C80u);
        const bool more = advance_l29(c, team, 2);
        g.cycles(5);
        if (!more) break;
        co_await g.loop(0x00281C58u);
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_0028A930 (self en a0): constructor; inicializa la cabecera, limpia 16 punteros en +64 y deja -1 en +60 y +128.
Task func_0028A930(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = c.r[a0].w[0];
    set32(c.r[v0], 0x004C0000u - 26080u);
    g.write32(object + 12u, c.r[v0].w[0]);
    set32(c.r[v1], 0x004C0000u - 26048u);
    g.write32(object, 0u);
    set32(c.r[v0], 0x3F800000u);
    g.write32(object + 4u, 0u);
    const std::uint64_t self = c.r[a0].d[0];
    g.write32(object + 8u, 0u);
    g.write32(object + 12u, c.r[v1].w[0]);
    g.write32(object + 16u, 0u);
    g.write32(object + 20u, c.r[v0].w[0]);
    g.write32(object + 24u, 0u);
    g.write32(object + 28u, 0u);
    g.write32(object + 40u, 0u);
    g.write32(object + 36u, 0u);
    g.write8(object + 32u, 0u);
    g.cycles(23);
    set32(c.r[a0], object + 44u);
    co_await g.invoke(0x003382E0u, 0x0028A98Cu);
    set32(c.r[v0], 0x004D0000u - 20240u);
    set32(c.r[v1], 0x004D0000u - 20216u);
    g.write32(object + 12u, c.r[v0].w[0]);
    c.r[a0].d[0] = 0ull;
    set32(c.r[v0], 0u - 1u);
    g.write32(object + 56u, c.r[v1].w[0]);
    g.write16(object + 60u, static_cast<std::uint16_t>(c.r[v0].w[0]));
    g.cycles(9);
    for (;;) {
        c.r[v1].d[0] = c.r[a0].d[0] & 65535ull;
        set32(c.r[v0], c.r[a0].w[0] + 8u);
        set32(c.r[v1], c.r[v1].w[0] << 2);
        c.r[a0].d[0] = c.r[v0].d[0] & 65535ull;
        set32(c.r[v1], object + c.r[v1].w[0]);
        c.r[v0].d[0] = c.r[a0].sd[0] < 16 ? 1ull : 0ull;
        for (std::uint32_t offset = 64u; offset <= 92u; offset += 4u) g.write32(c.r[v1].w[0] + offset, 0u);
        g.cycles(15);
        if (c.r[v0].d[0] == 0ull) break;
        co_await g.loop(0x0028A9B0u);
    }
    set32(c.r[v1], 0u - 1u);
    c.r[v0].d[0] = self;
    g.write16(object + 128u, static_cast<std::uint16_t>(c.r[v1].w[0]));
    g.cycles(5);
    g.cycles(2);
    co_return c.r[v0].d[0];
}

// FUN_00388D00: recorre los 16 luchadores de [[gp-28968]+408] y marca +65 en los efectos, salvo el primero del tipo de [gp-29536].
Task func_00388D00(Guest &g) {
    Cpu &c = *g.c;
    std::uint64_t matches = 0ull;
    std::uint64_t slot = 0ull;
    set32(c.r[v0], g.read32(c.r[gp].w[0] - 28968u));
    const std::uint64_t team = word(c.r[v0].w[0] + 408u);
    g.cycles(10);
    for (;;) {
        c.r[a0].d[0] = team;
        g.cycles(3);
        c.r[a1].d[0] = slot;
        co_await g.invoke(0x0028A510u, 0x00388D34u);
        const std::uint64_t fighter = c.r[v0].d[0];
        g.cycles(3);
        if (fighter != 0ull) {
            const std::uint32_t base = static_cast<std::uint32_t>(fighter);
            std::uint32_t target = method_l29(g, base, 12u, 92u);
            g.cycles(4);
            c.r[a0].d[0] = fighter;
            co_await g.invoke(target, 0x00388D50u);
            g.cycles(2);
            if (c.r[v0].d[0] != 0ull) {
                set32(c.r[a0], g.read32(base + luchador::control));
                g.cycles(3);
                if (c.r[a0].d[0] != 0ull) {
                    target = method_l29(g, c.r[a0].w[0], 56u, 200u);
                    g.cycles(4);
                    co_await g.invoke(target, 0x00388D74u);
                    g.cycles(2);
                    if (c.r[v0].d[0] != 0ull) {
                        c.r[v1].d[0] = matches & 65535ull;
                        g.cycles(3);
                        if (c.r[v1].sd[0] > 0) {
                            set32(c.r[v1], 1u);
                            g.write8(c.r[v0].w[0] + 65u, static_cast<std::uint8_t>(c.r[v1].w[0]));
                            g.cycles(2);
                        }
                    }
                }
                c.r[v1].d[0] = g.read16(base + luchador::estado_accion);
                c.r[a0].d[0] = g.read16(c.r[gp].w[0] - 29536u);
                g.cycles(4);
                if (c.r[a0].d[0] == c.r[v1].d[0]) {
                    set32(c.r[v1], static_cast<std::uint32_t>(matches) + 1u);
                    matches = c.r[v1].d[0] & 65535ull;
                    g.cycles(2);
                }
            }
        }
        const bool more = advance_l29(c, slot, 16);
        g.cycles(5);
        if (!more) break;
        co_await g.loop(0x00388D28u);
    }
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_001D3540 (self en a0): destructor con miembros en +0 a +16; libera self si a1 es positivo.
Task func_001D3540(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint64_t flags = c.r[a1].d[0];
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    g.cycles(7);
    if (self != 0ull) {
        set32(c.r[v0], 0x004C0000u - 1544u);
        g.write32(base + 20u, c.r[v0].w[0]);
        set32(c.r[a0], g.read32(base + 16u));
        g.cycles(6);
        if (c.r[a0].d[0] != 0ull) {
            g.write32(c.r[a0].w[0], 0u);
            g.write32(c.r[a0].w[0] + 4u, 0u);
            g.cycles(4);
            g.write32(c.r[a0].w[0] + 8u, 0u);
            co_await g.invoke(0x00100400u, 0x001D3584u);
        }
        g.write32(base + 16u, 0u);
        std::uint32_t target = 0u;
        g.cycles(4);
        if (member_to_delete_l29(g, base + 12u, 36u, 8u, target)) co_await g.invoke(target, 0x001D35A4u);
        g.write32(base + 12u, 0u);
        g.cycles(4);
        if (member_to_delete_l29(g, base + 8u, 16u, 8u, target)) co_await g.invoke(target, 0x001D35C4u);
        g.write32(base + 8u, 0u);
        g.cycles(4);
        if (member_to_delete_l29(g, base, 16u, 8u, target)) co_await g.invoke(target, 0x001D35E4u);
        g.write32(base, 0u);
        g.cycles(3);
        set32(c.r[a0], g.read32(base + 4u));
        co_await g.invoke(0x00100380u, 0x001D35F0u);
        const bool release = positive_half_l29(c, flags);
        g.cycles(4);
        g.write32(base + 4u, 0u);
        if (release) {
            g.cycles(2);
            c.r[a0].d[0] = self;
            co_await g.invoke(0x00100400u, 0x001D3608u);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_0027D160 (self en a0, equipo en a1, byte en a2): pasa a 0027D250 los datos del luchador activo de cada equipo.
Task func_0027D160(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    c.r[a0].d[0] = c.r[a1].d[0] & 65535ull;
    const std::uint64_t mark = c.r[a2].d[0];
    set32(c.r[v0], c.r[a0].w[0] << 5);
    set32(c.r[v1], c.r[a0].w[0] + 1u);
    set32(c.r[a0], c.r[v0].w[0] + c.r[a0].w[0]);
    set32(c.r[a0], c.r[a0].w[0] << 2);
    c.r[v0].d[0] = c.r[v1].d[0] & 1ull;
    set32(c.r[a0], base + c.r[a0].w[0]);
    g.cycles(16);
    set32(c.r[a2], c.r[a0].w[0] + 276u);
    if (c.r[v1].sd[0] < 0) {
        g.cycles(2);
        if (c.r[v0].d[0] != 0ull) {
            set32(c.r[v0], c.r[v0].w[0] - 2u);
            g.cycles(1);
        }
    }
    c.r[v1].sd[0] = static_cast<std::int16_t>(g.read16(c.r[a2].w[0] + 128u));
    c.r[a1].d[0] = c.r[v0].d[0] & 65535ull;
    set32(c.r[a0], c.r[a1].w[0] << 5);
    set32(c.r[v0], 0u - 1u);
    set32(c.r[a0], c.r[a0].w[0] + c.r[a1].w[0]);
    set32(c.r[a0], c.r[a0].w[0] << 2);
    set32(c.r[a0], base + c.r[a0].w[0]);
    g.cycles(9);
    set32(c.r[a1], c.r[a0].w[0] + 276u);
    if (c.r[v1].d[0] == c.r[v0].d[0]) {
        g.cycles(2);
        c.r[a0].d[0] = 0ull;
    } else {
        set32(c.r[v0], c.r[v1].w[0] << 2);
        set32(c.r[v0], c.r[v0].w[0] + c.r[a2].w[0]);
        set32(c.r[a0], g.read32(c.r[v0].w[0] + 64u));
        g.cycles(3);
    }
    c.r[v1].sd[0] = static_cast<std::int16_t>(g.read16(c.r[a1].w[0] + 128u));
    set32(c.r[v0], 0u - 1u);
    g.cycles(4);
    std::uint64_t other = 0ull;
    if (c.r[v1].d[0] == c.r[v0].d[0]) {
        g.cycles(2);
    } else {
        set32(c.r[v0], c.r[v1].w[0] << 2);
        set32(c.r[v0], c.r[v0].w[0] + c.r[a1].w[0]);
        other = word(g.read32(c.r[v0].w[0] + 64u));
        g.cycles(3);
    }
    g.cycles(2);
    co_await g.invoke(0x002B0C30u, 0x0027D210u);
    c.r[a0].d[0] = other;
    g.cycles(3);
    const std::uint64_t first = c.r[v0].d[0];
    co_await g.invoke(0x002B0C30u, 0x0027D21Cu);
    c.r[a1].d[0] = first;
    c.r[a0].d[0] = self;
    g.cycles(4);
    c.r[a2].d[0] = c.r[v0].d[0];
    co_await g.invoke(0x0027D250u, 0x0027D22Cu);
    g.write8(base + 2016u, static_cast<std::uint8_t>(mark));
    g.cycles(7);
    co_return c.r[v0].d[0];
}

}  // namespace

// FUN_00389670 (self en a0): recorre 16 ranuras y cuenta en self+2 y self+4.
Task func_00389670(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    std::uint64_t slot = 0ull;
    g.write16(base + 2u, 0u);
    g.write16(base + 4u, 0u);
    set32(c.r[v0], g.read32(c.r[gp].w[0] - 28968u));
    const std::uint64_t table = word(c.r[v0].w[0] + 408u);
    g.cycles(12);
    for (;;) {
        c.r[a0].d[0] = table;
        g.cycles(3);
        c.r[a1].d[0] = slot;
        co_await g.invoke(0x0028A510u, 0x003896ACu);
        const std::uint64_t item = c.r[v0].d[0];
        const std::uint32_t item_address = static_cast<std::uint32_t>(item);
        g.cycles(3);
        if (item != 0ull) {
            const std::uint32_t target = method_l29(g, item_address, 12u, 92u);
            g.cycles(4);
            c.r[a0].d[0] = item;
            co_await g.invoke(target, 0x003896C8u);
            g.cycles(2);
            if (c.r[v0].d[0] != 0ull) {
                set32(c.r[a0], g.read32(item_address + 16620u));
                g.cycles(3);
                if (c.r[a0].d[0] != 0ull) {
                    const std::uint32_t next = method_l29(g, c.r[a0].w[0], 56u, 200u);
                    g.cycles(4);
                    co_await g.invoke(next, 0x003896ECu);
                    g.cycles(2);
                    if (c.r[v0].d[0] != 0ull) {
                        c.r[v1].d[0] = g.read16(base + 2u);
                        set32(c.r[v1], c.r[v1].w[0] + 1u);
                        g.write16(base + 2u, static_cast<std::uint16_t>(c.r[v1].w[0]));
                        g.cycles(5);
                        c.r[a0].d[0] = g.read16(c.r[v0].w[0] + 180u);
                        co_await g.invoke(0x0033F240u, 0x00389708u);
                        c.r[a0].d[0] = c.r[v0].d[0] & 65535ull;
                        set32(c.r[v1], 2u);
                        g.cycles(4);
                        if (c.r[a0].d[0] == c.r[v1].d[0]) {
                            c.r[v1].d[0] = g.read16(base + 4u);
                            set32(c.r[v1], c.r[v1].w[0] + 1u);
                            g.write16(base + 4u, static_cast<std::uint16_t>(c.r[v1].w[0]));
                            g.cycles(4);
                        }
                    }
                }
            }
        }
        const bool more = advance_l29(c, slot, 16);
        g.cycles(5);
        if (!more) break;
        co_await g.loop(0x003896A0u);
    }
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_001D1780 (self en a0, valor en a1): recorre las entradas de +104 y avisa a los objetos de +212.
Task func_001D1780(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint64_t argument = c.r[a1].d[0];
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    set32(c.r[a1], g.read32(base + 276u));
    g.cycles(11);
    set32(c.r[a0], g.read32(c.r[a0].w[0] + 200u));
    co_await g.invoke(0x001B77F0u, 0x001D17ACu);
    c.r[v0].d[0] = g.read16(base + 130u);
    c.r[1].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
    g.cycles(4);
    std::uint64_t index = 0ull;
    if (c.r[1].d[0] != 0ull) {
        std::uint64_t offset = 0ull;
        g.cycles(1);
        for (;;) {
            set32(c.r[v0], g.read32(base + 104u));
            set32(c.r[v0], c.r[v0].w[0] + static_cast<std::uint32_t>(offset));
            set32(c.r[a1], g.read32(c.r[v0].w[0] + 16u));
            g.cycles(5);
            set32(c.r[a0], g.read32(base + 200u));
            co_await g.invoke(0x001B6D70u, 0x001D17D4u);
            c.r[v0].d[0] = g.read16(base + 130u);
            index = word(static_cast<std::uint32_t>(index) + 1u);
            c.r[v0].d[0] = static_cast<std::int64_t>(index) < c.r[v0].sd[0] ? 1ull : 0ull;
            g.cycles(5);
            offset = word(static_cast<std::uint32_t>(offset) + 28u);
            if (c.r[v0].d[0] == 0ull) break;
            co_await g.loop(0x001D17C0u);
        }
    }
    set32(c.r[v0], g.read32(base + 64u));
    c.r[a1].d[0] = argument;
    set32(c.r[v0], c.r[v0].w[0] + 784u);
    g.write32(base + 80u, c.r[v0].w[0]);
    const std::uint32_t target = method_l29(g, base, 192u, 60u);
    g.cycles(8);
    c.r[a0].d[0] = self;
    co_await g.invoke(target, 0x001D1808u);
    set32(c.r[v1], g.read32(base + 212u));
    g.cycles(3);
    if (c.r[v1].d[0] != 0ull) {
        set32(c.r[v1], g.read32(base + 352u));
        c.r[1].d[0] = 0ll < c.r[v1].sd[0] ? 1ull : 0ull;
        g.cycles(4);
        if (c.r[1].d[0] != 0ull) {
            std::uint64_t entry = 0ull;
            std::uint64_t offset = 0ull;
            g.cycles(1);
            for (;;) {
                set32(c.r[v0], g.read32(base + 212u));
                set32(c.r[a0], c.r[v0].w[0] + static_cast<std::uint32_t>(offset));
                const std::uint32_t method = method_l29(g, c.r[a0].w[0], 8u, 44u);
                g.cycles(6);
                co_await g.invoke(method, 0x001D1840u);
                set32(c.r[v1], g.read32(base + 352u));
                entry = word(static_cast<std::uint32_t>(entry) + 1u);
                c.r[v1].d[0] = static_cast<std::int64_t>(entry) < c.r[v1].sd[0] ? 1ull : 0ull;
                g.cycles(5);
                offset = word(static_cast<std::uint32_t>(offset) + 384u);
                if (c.r[v1].d[0] == 0ull) break;
                co_await g.loop(0x001D1828u);
            }
            g.cycles(1);
        }
    }
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_00280320 (self en a0): si +2234 no es cero, por cada equipo recorre 16 ranuras y llama a FUN_002B0A80.
Task func_00280320(Guest &g) {
    Cpu &c = *g.c;
    c.r[v1].d[0] = g.read8(c.r[a0].w[0] + 2234u);
    g.cycles(10);
    const std::uint64_t self = c.r[a0].d[0];
    if (c.r[v1].d[0] != 0ull) {
        std::uint64_t team = 0ull;
        g.cycles(1);
        for (;;) {
            team_entry_l29(c, team, self);
            const std::uint64_t owner = word(c.r[v0].w[0] + 276u);
            g.cycles(8);
            c.r[a0].d[0] = owner;
            co_await g.invoke(0x0028A690u, 0x0028036Cu);
            c.r[a0].sd[0] = static_cast<std::int16_t>(g.read16(c.r[v0].w[0] + 128u));
            set32(c.r[v1], 0u - 1u);
            g.cycles(4);
            std::uint64_t object = 0ull;
            if (c.r[a0].d[0] != c.r[v1].d[0]) {
                set32(c.r[v1], c.r[a0].w[0] << 2);
                set32(c.r[v1], c.r[v0].w[0] + c.r[v1].w[0]);
                object = word(g.read32(c.r[v1].w[0] + 64u));
                g.cycles(3);
            } else {
                g.cycles(2);
            }
            g.cycles(2);
            if (object != 0ull) {
                std::uint64_t slot = 0ull;
                g.cycles(1);
                for (;;) {
                    c.r[a0].d[0] = owner;
                    g.cycles(3);
                    c.r[a1].d[0] = slot;
                    co_await g.invoke(0x0028A550u, 0x002803A8u);
                    c.r[a0].d[0] = c.r[v0].d[0];
                    g.cycles(3);
                    if (c.r[a0].d[0] != 0ull) {
                        set32(c.r[v1], g.read32(c.r[a0].w[0] + 96u));
                        g.cycles(3);
                        if (c.r[v1].d[0] == 0ull) {
                            g.cycles(2);
                            c.r[a1].d[0] = object;
                            co_await g.invoke(0x002B0A80u, 0x002803C8u);
                        }
                    }
                    const bool more = advance_l29(c, slot, 16);
                    g.cycles(5);
                    if (!more) break;
                    co_await g.loop(0x0028039Cu);
                }
                g.cycles(1);
            }
            const bool more_teams = advance_l29(c, team, 2);
            g.cycles(5);
            if (!more_teams) break;
            co_await g.loop(0x0028034Cu);
        }
    }
    g.cycles(8);
    co_return c.r[v0].d[0];
}

// FUN_001D5900 (self en a0, valores en a1 y a2): arma el bloque de +16 y el objeto de +12.
Task func_001D5900(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t second = c.r[a1].d[0];
    const std::uint64_t first = c.r[a2].d[0];
    const std::uint32_t base = c.r[a0].w[0];
    g.cycles(10);
    set32(c.r[a0], 12u);
    co_await g.invoke(0x00100590u, 0x001D5928u);
    g.cycles(2);
    if (c.r[v0].d[0] != 0ull) {
        g.write32(c.r[v0].w[0], 0u);
        g.write32(c.r[v0].w[0] + 4u, 0u);
        g.cycles(4);
        g.write32(c.r[v0].w[0] + 8u, 0u);
        co_await g.loop(0x001D5930u);
    }
    g.write32(base + 16u, c.r[v0].w[0]);
    set32(c.r[v0], g.read32(base + 16u));
    g.write32(c.r[v0].w[0], static_cast<std::uint32_t>(first));
    set32(c.r[v0], g.read32(base + 16u));
    g.write32(c.r[v0].w[0] + 4u, static_cast<std::uint32_t>(second));
    set32(c.r[v0], g.read32(base));
    set32(c.r[v1], g.read32(c.r[v0].w[0] + 20u));
    set32(c.r[v0], g.read32(c.r[v0].w[0] + 24u));
    set32(c.r[v1], g.read32(c.r[v1].w[0] + 4u));
    const std::uint64_t source = word(c.r[v0].w[0] + c.r[v1].w[0]);
    g.cycles(12);
    c.r[a0].d[0] = source;
    co_await g.invoke(0x0025D510u, 0x001D5960u);
    g.cycles(2);
    set32(c.r[a0], 104u);
    co_await g.invoke(0x00100590u, 0x001D5968u);
    g.cycles(2);
    const std::uint64_t made = c.r[v0].d[0];
    if (made != 0ull) {
        c.r[a0].d[0] = made;
        g.cycles(3);
        set32(c.r[a1], 1u);
        co_await g.invoke(0x0025E240u, 0x001D597Cu);
    }
    g.write32(base + 12u, static_cast<std::uint32_t>(made));
    g.cycles(3);
    set32(c.r[a0], g.read32(base + 12u));
    co_await g.invoke(0x0025E010u, 0x001D5988u);
    set32(c.r[a1], g.read32(base + 16u));
    g.cycles(3);
    set32(c.r[a0], g.read32(base + 12u));
    co_await g.invoke(0x0025D9E0u, 0x001D5994u);
    set32(c.r[a0], g.read32(base + 12u));
    g.cycles(3);
    c.r[a1].d[0] = source;
    co_await g.invoke(0x0025DD90u, 0x001D59A0u);
    g.cycles(2);
    set32(c.r[a0], g.read32(base + 12u));
    co_await g.invoke(0x0025DAF0u, 0x001D59A8u);
    std::uint64_t held = word(g.read32(base + 12u));
    g.cycles(3);
    if (held != 0ull) {
        held = word(g.read32(static_cast<std::uint32_t>(held)));
        g.cycles(1);
    }
    g.cycles(2);
    co_await g.invoke(0x00137920u, 0x001D59C0u);
    c.r[a1].d[0] = held;
    g.cycles(3);
    c.r[a0].d[0] = c.r[v0].d[0];
    co_await g.invoke(0x001373A0u, 0x001D59CCu);
    g.cycles(2);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_0027A540 (self en a0): devuelve 1 si el objeto de +140, los de +160 y los de +14824 y +14828 dan verdadero.
Task func_0027A540(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = c.r[a0].w[0];
    set32(c.r[a0], g.read32(base + 140u));
    const std::uint32_t first = method_l29(g, c.r[a0].w[0], 56u, 112u);
    g.cycles(10);
    co_await g.invoke(first, 0x0027A568u);
    c.r[v0].d[0] &= 255ull;
    g.cycles(3);
    bool ready = c.r[v0].d[0] != 0ull;
    if (ready) {
        std::uint64_t index = 0ull;
        g.cycles(1);
        for (;;) {
            c.r[v0].d[0] = index & 65535ull;
            set32(c.r[v0], c.r[v0].w[0] << 2);
            set32(c.r[v0], base + c.r[v0].w[0]);
            set32(c.r[a0], g.read32(c.r[v0].w[0] + 160u));
            g.cycles(6);
            if (c.r[a0].d[0] != 0ull) {
                const std::uint32_t method = method_l29(g, c.r[a0].w[0], 12u, 48u);
                g.cycles(4);
                co_await g.invoke(method, 0x0027A5A0u);
                c.r[v0].d[0] &= 255ull;
                g.cycles(3);
                if (c.r[v0].d[0] == 0ull) {
                    ready = false;
                    break;
                }
            }
            set32(c.r[v0], static_cast<std::uint32_t>(index) + 1u);
            index = c.r[v0].d[0] & 65535ull;
            c.r[v0].d[0] = static_cast<std::int64_t>(index) < 32ll ? 1ull : 0ull;
            g.cycles(5);
            if (c.r[v0].d[0] == 0ull) break;
            co_await g.loop(0x0027A578u);
        }
    }
    if (ready) {
        set32(c.r[a0], g.read32(base + 14824u));
        g.cycles(3);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t second = method_l29(g, c.r[a0].w[0], 56u, 108u);
            g.cycles(4);
            co_await g.invoke(second, 0x0027A5ECu);
            c.r[v0].d[0] &= 255ull;
            g.cycles(3);
            ready = c.r[v0].d[0] != 0ull;
            if (ready) {
                set32(c.r[a0], g.read32(base + 14828u));
                const std::uint32_t third = method_l29(g, c.r[a0].w[0], 56u, 108u);
                g.cycles(5);
                co_await g.invoke(third, 0x0027A614u);
                c.r[v0].d[0] &= 255ull;
                g.cycles(3);
                ready = c.r[v0].d[0] != 0ull;
            }
        }
    }
    if (ready) {
        set32(c.r[v0], 1u);
        g.cycles(1);
    } else {
        g.cycles(2);
        c.r[v0].d[0] = 0ull;
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_00282ED0 (self en a0, flags en a1): destructor con tres niveles de tablas en +68, +128, +92 y +108.
Task func_00282ED0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint64_t flags = c.r[a1].d[0];
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    g.cycles(7);
    if (self != 0ull) {
        set32(c.r[v1], 0x004D0000u - 20512u);
        set32(c.r[v0], 0x004D0000u - 20492u);
        g.write32(base + 68u, c.r[v1].w[0]);
        g.write32(base + 128u, c.r[v0].w[0]);
        set32(c.r[v1], 0x004D0000u - 20484u);
        set32(c.r[v0], 0x004D0000u - 20472u);
        g.write32(base + 92u, c.r[v1].w[0]);
        g.cycles(13);
        g.write32(base + 108u, c.r[v0].w[0]);
        set32(c.r[v1], 0x004D0000u - 20384u);
        set32(c.r[v0], 0x004D0000u - 20364u);
        g.write32(base + 68u, c.r[v1].w[0]);
        g.write32(base + 128u, c.r[v0].w[0]);
        set32(c.r[v1], 0x004D0000u - 20356u);
        set32(c.r[v0], 0x004D0000u - 20344u);
        g.write32(base + 92u, c.r[v1].w[0]);
        g.cycles(13);
        g.write32(base + 108u, c.r[v0].w[0]);
        set32(c.r[v1], 0x004C0000u + 13488u);
        set32(c.r[v0], 0x004C0000u + 13508u);
        g.write32(base + 68u, c.r[v1].w[0]);
        g.write32(base + 128u, c.r[v0].w[0]);
        set32(c.r[v1], 0x004C0000u + 13516u);
        set32(c.r[v0], 0x004C0000u + 13528u);
        g.write32(base + 92u, c.r[v1].w[0]);
        g.cycles(13);
        g.write32(base + 108u, c.r[v0].w[0]);
        co_await g.invoke(0x0021FA50u, 0x00282F88u);
        set32(c.r[a0], base + 72u);
        g.cycles(3);
        c.r[a1].d[0] = 0ull;
        co_await g.invoke(0x00136DC0u, 0x00282F94u);
        c.r[a0].d[0] = self;
        g.cycles(3);
        c.r[a1].d[0] = 0ull;
        co_await g.invoke(0x001CCEB0u, 0x00282FA0u);
        const bool release = positive_half_l29(c, flags);
        g.cycles(4);
        if (release) {
            g.cycles(2);
            c.r[a0].d[0] = self;
            co_await g.invoke(0x00100400u, 0x00282FB8u);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_002830A0 (self en a0, flags en a1): destructor con dos niveles de tablas en +56, +20, +36 y +72.
Task func_002830A0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint64_t flags = c.r[a1].d[0];
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    g.cycles(7);
    if (self != 0ull) {
        set32(c.r[v1], 0x004D0000u - 19792u);
        set32(c.r[v0], 0x004D0000u - 19784u);
        g.write32(base + 56u, c.r[v1].w[0]);
        g.write32(base + 20u, c.r[v0].w[0]);
        set32(c.r[v1], 0x004D0000u - 19772u);
        set32(c.r[v0], 0x004D0000u - 19712u);
        g.write32(base + 36u, c.r[v1].w[0]);
        g.write32(base + 72u, c.r[v0].w[0]);
        const std::uint32_t first = method_l29(g, c.r[a0].w[0], 56u, 116u);
        g.cycles(16);
        co_await g.invoke(first, 0x002830FCu);
        g.cycles(2);
        set32(c.r[v1], 0x004C0000u - 19936u);
        set32(c.r[v0], 0x004C0000u - 19928u);
        g.write32(base + 56u, c.r[v1].w[0]);
        g.write32(base + 20u, c.r[v0].w[0]);
        set32(c.r[v1], 0x004C0000u - 19916u);
        set32(c.r[v0], 0x004C0000u - 19856u);
        g.write32(base + 36u, c.r[v1].w[0]);
        g.write32(base + 72u, c.r[v0].w[0]);
        const std::uint32_t second = method_l29(g, base, 56u, 116u);
        g.cycles(16);
        c.r[a0].d[0] = self;
        co_await g.invoke(second, 0x00283144u);
        set32(c.r[a0], base + 160u);
        g.cycles(3);
        set32(c.r[a1], 0u - 1u);
        co_await g.invoke(0x00161140u, 0x00283150u);
        set32(c.r[a0], base + 104u);
        g.cycles(3);
        c.r[a1].d[0] = 0ull;
        co_await g.invoke(0x00161240u, 0x0028315Cu);
        set32(c.r[a0], base + 60u);
        g.cycles(3);
        c.r[a1].d[0] = 0ull;
        co_await g.invoke(0x0013F430u, 0x00283168u);
        c.r[a0].d[0] = self;
        g.cycles(3);
        c.r[a1].d[0] = 0ull;
        co_await g.invoke(0x00136DC0u, 0x00283174u);
        const bool release = positive_half_l29(c, flags);
        g.cycles(4);
        if (release) {
            g.cycles(2);
            c.r[a0].d[0] = self;
            co_await g.invoke(0x00100400u, 0x0028318Cu);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_001D1A90 (self en a0): arma vectores en la pila a partir del objeto de +248 y los pasa al metodo de +3584.
Task func_001D1A90(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t frame = c.r[sp].w[0];
    set32(c.r[v0], 0x003E0000u);
    const std::uint32_t object = g.read32(c.r[a0].w[0] + 248u);
    set32(c.r[a1], g.read32(c.r[v0].w[0] - 84u));
    g.cycles(8);
    set32(c.r[a0], object + 192u);
    co_await g.invoke(0x0014F080u, 0x001D1AB0u);
    c.r[a1].d[0] = c.r[v0].d[0] & 65535ull;
    g.cycles(3);
    set32(c.r[a0], object + 192u);
    co_await g.invoke(0x0014F060u, 0x001D1ABCu);
    set32(c.r[a1], c.r[v0].w[0] + 64u);
    g.cycles(3);
    set32(c.r[a0], frame + 32u);
    co_await g.invoke(0x00137CA0u, 0x001D1AC8u);
    g.cycles(2);
    set32(c.r[a0], frame + 32u);
    co_await g.invoke(0x00145530u, 0x001D1AD0u);
    g.cycles(2);
    c.r[a0].d[0] = c.r[v0].d[0];
    co_await g.invoke(0x00145500u, 0x001D1AD8u);
    set32(c.r[a0], frame + 176u);
    g.cycles(3);
    set32(c.r[a1], frame + 32u);
    co_await g.invoke(0x00137CA0u, 0x001D1AE4u);
    set32(c.r[v1], 0x3F800000u);
    set32(c.r[v0], 0x3E800000u);
    g.write32(frame + 120u, 0u);
    set32(c.r[a0], frame + 96u);
    g.write32(frame + 112u, c.r[v1].w[0]);
    g.write32(frame + 116u, c.r[v0].w[0]);
    g.write32(frame + 124u, c.r[v1].w[0]);
    ld128((frame + 112u) & ~15u, c.r[v0]);
    g.write32(frame + 108u, c.r[v1].w[0]);
    g.write32(frame + 96u, 0u);
    g.write32(frame + 100u, 0u);
    g.write32(frame + 104u, 0u);
    g.cycles(14);
    st128((frame + 96u) & ~15u, c.r[v0]);
    co_await g.invoke(0x00323F00u, 0x001D1B1Cu);
    set32(c.r[v0], 0x3F800000u);
    g.write32(frame + 128u, 0u);
    g.write32(frame + 140u, c.r[v0].w[0]);
    set32(c.r[a0], frame + 144u);
    ld128((frame + 96u) & ~15u, c.r[v0]);
    set32(c.r[a1], frame + 128u);
    g.write32(frame + 132u, 0u);
    set32(c.r[a2], frame + 176u);
    g.write32(frame + 136u, 0u);
    g.cycles(11);
    st128((frame + 128u) & ~15u, c.r[v0]);
    co_await g.invoke(0x003239D0u, 0x001D1B48u);
    set32(c.r[v1], 0x3F800000u);
    g.write32(frame + 160u, 0u);
    g.write32(frame + 172u, c.r[v1].w[0]);
    ld128((frame + 144u) & ~15u, c.r[v1]);
    g.write32(frame + 164u, 0u);
    g.write32(frame + 168u, 0u);
    st128((frame + 160u) & ~15u, c.r[v1]);
    set32(c.r[a0], g.read32(object + 3584u));
    g.cycles(10);
    if (c.r[a0].d[0] != 0ull) {
        const std::uint32_t table = g.read32(c.r[a0].w[0] + 168u);
        set32(c.r[v0], 0x3F000000u);
        c.f[12] = c.r[v0].w[0];
        const std::uint32_t target = g.read32(table + 44u);
        g.cycles(6);
        set32(c.r[a1], frame + 160u);
        co_await g.invoke(target, 0x001D1B88u);
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_00281CB0 (self en a0): marca +228 en los objetos de +112 y +124 y avisa al resto de los miembros.
Task func_00281CB0(Guest &g) {
    Cpu &c = *g.c;
    set32(c.r[v1], 1u);
    const std::uint32_t base = c.r[a0].w[0];
    set32(c.r[v0], g.read32(base + 112u));
    g.write8(c.r[v0].w[0] + 228u, static_cast<std::uint8_t>(c.r[v1].w[0]));
    set32(c.r[v0], g.read32(base + 124u));
    g.cycles(11);
    g.write8(c.r[v0].w[0] + 228u, static_cast<std::uint8_t>(c.r[v1].w[0]));
    co_await g.invoke(0x001363C0u, 0x00281CDCu);
    set32(c.r[a1], g.read32(c.r[v0].w[0] + 8u));
    g.cycles(3);
    if (c.r[a1].d[0] != 0ull) {
        set32(c.r[a1], c.r[a1].w[0] + 672u);
        g.cycles(1);
    }
    set32(c.r[a0], g.read32(base + 128u));
    std::uint32_t target = method_l29(g, c.r[a0].w[0], 12u, 16u);
    g.cycles(5);
    co_await g.invoke(target, 0x00281D00u);
    set32(c.r[a0], g.read32(base + 132u));
    target = method_l29(g, c.r[a0].w[0], 80u, 16u);
    g.cycles(5);
    c.r[a1].d[0] = 0ull;
    co_await g.invoke(target, 0x00281D14u);
    set32(c.r[v0], g.read32(base + 132u));
    set32(c.r[v0], g.read32(c.r[v0].w[0]));
    set32(c.r[a0], g.read32(c.r[v0].w[0] + 256u));
    target = method_l29(g, c.r[a0].w[0], 16u, 28u);
    g.cycles(7);
    set32(c.r[a1], 1u);
    co_await g.invoke(target, 0x00281D30u);
    set32(c.r[a0], g.read32(base + 1156u));
    target = method_l29(g, c.r[a0].w[0], 56u, 80u);
    g.cycles(5);
    co_await g.invoke(target, 0x00281D44u);
    set32(c.r[a0], g.read32(base + 1160u));
    g.cycles(3);
    if (c.r[a0].d[0] != 0ull) {
        const std::uint32_t table = g.read32(c.r[a0].w[0] + 56u);
        set32(c.r[a2], g.read32(base + 120u));
        target = g.read32(table + 128u);
        g.cycles(5);
        set32(c.r[a1], g.read32(base + 116u));
        co_await g.invoke(target, 0x00281D64u);
    }
    std::uint64_t team = 0ull;
    g.cycles(1);
    for (;;) {
        c.r[v1].d[0] = team & 65535ull;
        set32(c.r[a1], g.read32(base + 120u));
        set32(c.r[v0], c.r[v1].w[0] << 5);
        set32(c.r[v0], c.r[v0].w[0] + c.r[v1].w[0]);
        set32(c.r[v0], c.r[v0].w[0] << 2);
        set32(c.r[v0], base + c.r[v0].w[0]);
        target = method_l29(g, c.r[v0].w[0], 288u, 36u);
        g.cycles(10);
        set32(c.r[a0], c.r[v0].w[0] + 276u);
        co_await g.invoke(target, 0x00281D90u);
        const bool more = advance_l29(c, team, 2);
        g.cycles(5);
        if (!more) break;
        co_await g.loop(0x00281D68u);
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

namespace {

// +18 cuenta las ordenes leidas; el tope esta en +16 de la tabla a la que apunta +0.
bool count_command_l29(Guest &g, std::uint32_t object) {
    Cpu &c = *g.c;
    c.r[v0].d[0] = g.read16(object + 18u);
    set32(c.r[v0], c.r[v0].w[0] + 1u);
    g.write16(object + 18u, static_cast<std::uint16_t>(c.r[v0].w[0]));
    c.r[v1].d[0] = c.r[v0].d[0] & 65535u;
    set32(c.r[v0], g.read32(object));
    set32(c.r[v0], g.read32(c.r[v0].w[0] + 16u));
    c.r[at].d[0] = c.r[v1].d[0] < c.r[v0].d[0] ? 1u : 0u;
    g.cycles(9);
    return c.r[at].d[0] != 0u;
}

// Avanza el puntero de +4 el largo en bytes que la orden guarda en su +2. Deja listos a0 y v0.
void skip_command_l29(Guest &g, std::uint64_t self) {
    Cpu &c = *g.c;
    const std::uint32_t object = static_cast<std::uint32_t>(self);
    set32(c.r[v1], g.read32(object + 4u));
    c.r[a0].d[0] = self;
    c.r[v0].d[0] = g.read16(c.r[v1].w[0] + 2u);
    set32(c.r[v0], c.r[v1].w[0] + c.r[v0].w[0]);
    g.cycles(6);
    g.write32(object + 4u, c.r[v0].w[0]);
}

}  // namespace

// Lote 30 (2026-12-15, pc1).
namespace {

// Avanza un contador de 16 bits; `reg` queda en 1 mientras sea menor que `limit`.
bool advance_l30(Cpu &c, int reg, std::uint64_t &counter, std::int64_t limit) {
    set32(c.r[reg], static_cast<std::uint32_t>(counter) + 1u);
    counter = c.r[reg].d[0] & 65535ull;
    c.r[reg].d[0] = static_cast<std::int64_t>(counter) < limit ? 1ull : 0ull;
    return c.r[reg].d[0] != 0ull;
}

// Cuatro tablas de un nivel de clase (+56, +20, +36 y +208): high - below[i].
void write_level_tables_l30(Guest &g, std::uint64_t self, std::uint32_t high, std::uint32_t t56, std::uint32_t t20,
                            std::uint32_t t36, std::uint32_t t208) {
    Cpu &c = *g.c;
    g.write32(self + 56u, high - t56);
    g.write32(self + 20u, high - t20);
    set32(c.r[v1], high - t36);
    set32(c.r[v0], high - t208);
    g.write32(self + 36u, high - t36);
}

// lote l149.

// fighter_set_action_0029E440: a0 = objeto, a1 = estado, a2 = accion, a3 = variante. Llama por tabla (palabra en
// (palabra en objeto+468)+184) con a0 = objeto+192 y a1 = 0; si la palabra de 16 bits en objeto+luchador::accion es
// 2053, 2052, 2051, 2050, 2049, 2048 o 512 llama call_member_method56_001F9F60 (a0 = objeto+192). Guarda estado, accion y variante,
// inicializa campos del objeto, llama por tabla (palabra en (palabra en objeto+luchador::tabla_virtual)+72), pone a
// cero 14 bytes desde objeto+16940, llama FUN_0029E7B0 y FUN_003BA410, y si la palabra de 16 bits en
// objeto+id_personaje es < 29 llama por tabla (palabra en (palabra en objeto+468)+212, a1 = gp-30544).
// Llama por tabla si la palabra en objeto+3584 es distinta de 0 y FUN_003BC7F0 si la palabra en objeto+16624 es
// distinta de 0. Retorna v0 final.
Task fighter_set_action_0029E440(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t metodo = 0;
    std::uint32_t fp1 = c.f[1];
    const std::uint64_t objeto64 = c.r[a0].d[0];
    const std::uint32_t objeto = static_cast<std::uint32_t>(objeto64);
    const std::uint64_t nuevo_estado = c.r[a1].d[0];
    const std::uint64_t nueva_accion = c.r[a2].d[0];
    const std::uint64_t nueva_variante = c.r[a3].d[0];
    metodo = g.read32(objeto + 468u);
    li(c, a0, objeto + 192u);
    metodo = g.read32(metodo + 184u);
    g.cycles(15);
    { const std::uint32_t t = metodo; c.r[a1].d[0] = 0ull; co_await g.invoke(t, 0x0029E47Cu); }
    // Prueba la palabra de 16 bits en objeto+accion contra 2053, 2052, 2051, 2050, 2049, 2048 y 512 (en ese orden)
    c.r[v1].d[0] = g.read16(objeto + luchador::accion);
    const std::uint32_t claves_accion[7] = {2053u, 2052u, 2051u, 2050u, 2049u, 2048u, 512u};
    bool coincide = false;
    for (std::uint32_t i = 0; i < 7 && !coincide; ++i) {
        li(c, v0, claves_accion[i]);
        g.cycles(i == 0 ? 4 : 3);
        coincide = c.r[v1].d[0] == c.r[v0].d[0];
    }
    g.cycles(2);
    if (coincide) {
        li(c, a0, objeto + 192u);
        co_await g.invoke(0x001F9F60u, 0x0029E4E4u);
    }
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x00470000u);
    g.write16(objeto + luchador::estado_accion, static_cast<std::uint16_t>(static_cast<std::uint32_t>(nuevo_estado)));
    fp1 = g.read32(c.r[v0].w[0] + 176u);
    g.write16(objeto + luchador::accion, static_cast<std::uint16_t>(static_cast<std::uint32_t>(nueva_accion)));
    g.write16(objeto + luchador::variante, static_cast<std::uint16_t>(static_cast<std::uint32_t>(nueva_variante)));
    li(c, a2, 1u);
    g.write32(objeto + luchador::tiempo_accion, 0u);
    c.r[a1].d[0] = 65535ull;
    g.write8(objeto + 15108u, 1u);
    c.r[a0].d[0] = objeto64;
    g.write16(objeto + 17428u, 65535u);
    g.write16(objeto + 17430u, 0u);
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x00470000u);
    g.write8(objeto + 17432u, 1u);
    c.f[0] = g.read32(c.r[v0].w[0] + 184u);
    g.write32(objeto + 17436u, 0u);
    g.write32(objeto + 17440u, 0u);
    g.write32(objeto + 17444u, fp1);
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x3C230000u);
    g.write32(objeto + 17448u, c.f[0]);
    c.r[v1].d[0] = 0x3C23D70Aull;
    g.write8(objeto + 17452u, 1u);
    li(c, v0, 0u - 1u);
    g.write32(objeto + 17456u, 0x3C23D70Au);
    g.write32(objeto + 17460u, 0u);
    g.write32(objeto + 17464u, 0u);
    g.write32(objeto + 17468u, 0u);
    g.write16(objeto + 17472u, 65535u);
    g.write16(objeto + 17476u, 65535u);
    g.write32(objeto + 17480u, 0u);
    g.write8(objeto + 17488u, 0u);
    g.write8(objeto + 17489u, 0u);
    g.write8(objeto + 17620u, 1u);
    g.write8(objeto + 17621u, 0u);
    metodo = g.read32(objeto + luchador::tabla_virtual);
    metodo = g.read32(metodo + 72u);
    g.cycles(38);
    const std::uint64_t accion_16 = nueva_accion & 65535ull;
    { const std::uint32_t t = metodo; co_await g.invoke(t, 0x0029E57Cu); }
    g.write16(objeto + 16916u, 0u);
    li(c, a0, 1u);
    g.write8(objeto + 16918u, 0u);
    c.r[v1].sd[0] = static_cast<std::int32_t>(0x3F800000u);
    g.write32(objeto + 16920u, 0u);
    c.r[v0].d[0] = 0ull;
    g.write8(objeto + 16924u, 0u);
    g.write8(objeto + 16925u, 0u);
    g.write8(objeto + 16926u, 0u);
    g.write8(objeto + 16927u, 0u);
    g.write8(objeto + 16928u, 1u);
    g.write32(objeto + 16932u, 0x3F800000u);
    g.write32(objeto + 16936u, 0x3F800000u);
    g.cycles(13);
    // Pone a cero 7 bytes desde objeto+16940+i por vuelta; i va 0, 7 (sale cuando i >= 14)
    { bool again;
    do {
        const std::uint32_t i = c.r[v0].w[0];
        for (std::uint32_t k = 0; k < 7; ++k) {
            g.write8(objeto + ((i + k) & 0xFFFFu) + 16940u, 0u);
        }
        li(c, a0, objeto + ((i + 4u) & 0xFFFFu));
        c.r[v0].d[0] = static_cast<std::uint64_t>((i + 7u) & 0xFFFFu);
        c.r[v1].d[0] = c.r[v0].sd[0] < 14ll ? 1ull : 0ull;
        g.cycles(32);
        again = c.r[v1].d[0] != 0ull;
        if (again) { co_await g.loop(0x0029E5B0u); }
    } while (again); }
    li(c, a0, objeto + 16955u);
    g.cycles(3);
    g.write8(objeto + 16954u, 0u);
    co_await g.invoke(0x0029E7B0u, 0x0029E63Cu);
    li(c, a2, 1u);
    li(c, a0, 0u - 1u);
    g.write16(objeto + 16958u, 1u);
    c.r[a1].sd[0] = static_cast<std::int32_t>(0x3F800000u);
    g.write8(objeto + 16960u, 0u);
    c.r[v1].sd[0] = static_cast<std::int32_t>(0xC1200000u);
    g.write8(objeto + 16961u, 1u);
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x40400000u);
    g.write16(objeto + luchador::bba_variante, 65535u);
    g.write16(objeto + 16964u, 1u);
    li(c, a0, objeto + 15008u);
    g.write8(objeto + 16966u, 1u);
    g.write32(objeto + 16968u, 0x3F800000u);
    g.write8(objeto + 16972u, 0u);
    g.write32(objeto + 16976u, 0u);
    g.write32(objeto + 16980u, 0u);
    g.write8(objeto + 16984u, 1u);
    g.write8(objeto + 16985u, 0u);
    g.write8(objeto + 16986u, 0u);
    g.write8(objeto + 16987u, 0u);
    g.write8(objeto + 17072u, 1u);
    g.write8(objeto + 17073u, 1u);
    g.write32(objeto + 17108u, 0xC1200000u);
    g.write32(objeto + 17112u, 0x40400000u);
    g.write8(objeto + 16913u, 1u);
    g.write8(objeto + 17638u, 0u);
    g.write8(objeto + 17216u, 0u);
    g.write32(objeto + 17280u, 0u);
    g.write8(objeto + 17296u, 0u);
    g.write32(objeto + 17360u, 0u);
    g.write8(objeto + 17217u, 0u);
    g.write8(objeto + 17297u, 0u);
    g.write8(objeto + 17104u, 0u);
    g.cycles(35);
    g.write8(objeto + 17105u, 0u);
    co_await g.invoke(0x003BA410u, 0x0029E6C8u);
    c.r[v1].sd[0] = static_cast<std::int32_t>(0x40A00000u);
    li(c, a1, 1u);
    g.write32(objeto + 17076u, 0x40A00000u);
    g.write8(objeto + 1064u, 1u);
    c.r[a0].d[0] = g.read16(objeto + luchador::id_personaje);
    c.r[v1].d[0] = c.r[a0].sd[0] < 29ll ? 1ull : 0ull;
    g.cycles(8);
    if (c.r[v1].d[0] != 0ull) {
        g.cycles(2);
        c.r[v1].d[0] = 0ull;
        co_await g.loop(0x0029E700u);
    } else {
        const bool menor_38 = c.r[a0].sd[0] < 38ll;
        g.cycles(3);
        if (menor_38) {
            g.cycles(2);
            c.r[v1].d[0] = c.r[a1].d[0] & 65535ull;
        } else {
            c.r[v1].d[0] = 2ull;
            g.cycles(1);
        }
    }
    c.r[v1].d[0] = c.r[v1].d[0] & 65535ull;
    g.cycles(3);
    if (c.r[v1].d[0] == 0ull) {
        metodo = g.read32(objeto + 468u);
        li(c, a0, objeto + 192u);
        metodo = g.read32(metodo + 212u);
        g.cycles(5);
        { const std::uint32_t t = metodo; li(c, a1, c.r[gp].w[0] - 30544u); co_await g.invoke(t, 0x0029E780u); }
        g.cycles(2);
        c.r[v1].sd[0] = static_cast<std::int32_t>(0x3F800000u);
        co_await g.loop(0x0029E710u);
    } else {
        c.r[v1].sd[0] = static_cast<std::int32_t>(0x3F800000u);
        g.cycles(1);
    }
    g.write32(c.r[sp].w[0] + 96u, 0u);
    g.write32(c.r[sp].w[0] + 100u, 0u);
    c.f[12] = 0u;
    g.write32(c.r[sp].w[0] + 108u, c.r[v1].w[0]);
    g.write32(c.r[sp].w[0] + 104u, 0u);
    li(c, a0, g.read32(objeto + 3584u));
    g.cycles(8);
    if (c.r[a0].d[0] != 0ull) {
        metodo = g.read32(c.r[a0].w[0] + 168u);
        metodo = g.read32(metodo + 44u);
        g.cycles(4);
        { const std::uint32_t t = metodo; li(c, a1, c.r[sp].w[0] + 96u); co_await g.invoke(t, 0x0029E740u); }
    }
    li(c, a0, g.read32(objeto + 16624u));
    g.cycles(3);
    if (c.r[a0].d[0] != 0ull) {
        g.cycles(2);
        { c.r[a1].d[0] = accion_16; co_await g.invoke(0x003BC7F0u, 0x0029E754u); }
    }
    g.write8(objeto + 17688u, 0u);
    li(c, v1, 1u);
    g.cycles(4);
    g.write8(objeto + 16984u, 1u);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// battle_reserve_objects_0028FEC0: llama a FUN_00184280 (a1 = 0, a2 = palabra en a0+532) y lee el byte en
// (palabra en gp-28968)+combate::sin_entrada. Si no es 0 hace 33 llamadas a object_pool_reserve_001838D0 con
// (objeto, indice, tamano) de la tabla primera; si es 0 hace 32 con la tabla segunda. Cada llamada consume 4 ciclos
// antes; la direccion de retorno de la llamada k es 0x0028FEFC + 16*k (primera) o 0x00290114 + 16*k (segunda).
// Al final llama a FUN_0028FEA0 y retorna su v0.
Task battle_reserve_objects_0028FEC0(Guest &g) {
    struct Paso {
        std::uint32_t indice;
        std::uint32_t tamano;
    };
    static const Paso kConSalida[] = {
        {1, 16},
        {2, 8},
        {3, 8},
        {4, 8},
        {5, 8},
        {6, 8},
        {7, 8},
        {8, 8},
        {9, 8},
        {30, 2},
        {31, 16},
        {10, 4},
        {11, 1},
        {13, 64},
        {14, 32},
        {25, 16},
        {16, 2},
        {17, 2},
        {19, 2},
        {21, 2},
        {20, 4},
        {22, 4},
        {23, 4},
        {24, 4},
        {26, 2},
        {27, 10},
        {28, 60},
        {29, 2},
        {39, 1},
        {40, 4},
        {41, 4},
        {42, 1},
        {43, 10}
    };
    static const Paso kSinSalida[] = {
        {1, 8},
        {2, 8},
        {3, 8},
        {4, 8},
        {5, 8},
        {6, 8},
        {7, 8},
        {8, 8},
        {9, 8},
        {30, 2},
        {31, 16},
        {10, 4},
        {11, 1},
        {13, 64},
        {14, 32},
        {25, 16},
        {16, 16},
        {17, 2},
        {19, 2},
        {21, 2},
        {20, 4},
        {15, 32},
        {22, 2},
        {23, 2},
        {24, 2},
        {26, 2},
        {27, 5},
        {28, 30},
        {29, 2},
        {38, 1},
        {44, 1},
        {43, 10}
    };
    Cpu &c = *g.c;
    std::uint64_t objeto = c.r[s0].d[0];
    c.r[a1].d[0] = 0ull;
    li(c, a2, g.read32((c.r[a0].w[0] + 532u)));
    g.cycles(7);
    { objeto = c.r[a0].d[0]; co_await g.invoke(0x00184280u, 0x0028FEDCu); }
    li(c, v0, g.read32((c.r[gp].w[0] - 28968u)));
    c.r[v0].d[0] = g.read8((c.r[v0].w[0] + combate::sin_entrada));
    g.cycles(4);
    const bool con_salida = c.r[v0].d[0] != 0ull;
    const Paso *pasos = con_salida ? kConSalida : kSinSalida;
    const std::uint32_t n_pasos = con_salida ? 33u : 32u;
    const std::uint32_t ret_base = con_salida ? 0x0028FEFCu : 0x00290114u;
    for (std::uint32_t k = 0; k < n_pasos; ++k) {
        c.r[a0].d[0] = objeto;
        li(c, a1, pasos[k].indice);
        g.cycles(4);
        li(c, a2, pasos[k].tamano);
        co_await g.invoke(0x001838D0u, ret_base + 16u * k);
    }
    // ciclos entre la ultima llamada y FUN_0028FEA0: 2 en la primera tabla, 1 en la segunda (mas 2 comunes despues)
    g.cycles(con_salida ? 2 : 1);
    c.r[a0].d[0] = objeto;
    g.cycles(2);
    { co_await g.invoke(0x0028FEA0u, 0x00290310u); }
    g.cycles(4);
    { co_return c.r[v0].d[0]; }
}

}  // namespace

// FUN_0027F980 (self en a0): a los objetos de las 16 ranuras de cada duenio de los dos equipos les llama 002A14B0 y
// 001F61A0(objeto+192); despues 0028FE40(+1976), limpia 32 palabras desde +140 y las de +268/+272 y llama a 001C7660.
Task func_0027F980(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t base = c.r[a0].w[0];
    std::uint64_t team = 0ull, slot = 0ull;
    g.cycles(9);
    for (;;) {
        team_entry_l29(c, team, self);
        slot = 0ull;
        const std::uint64_t owner = word(c.r[v0].w[0] + 276u);
        g.cycles(7);
        for (;;) {
            c.r[a0].d[0] = owner;
            g.cycles(3);
            c.r[a1].d[0] = slot;
            co_await g.invoke(0x0028A510u, 0x0027F9CCu);
            const std::uint64_t object = c.r[v0].d[0];
            g.cycles(3);
            if (object != 0ull) {
                g.cycles(2);
                c.r[a0].d[0] = object;
                co_await g.invoke(0x002A14B0u, 0x0027F9E0u);
                g.cycles(2);
                set32(c.r[a0], static_cast<std::uint32_t>(object) + 192u);
                co_await g.invoke(0x001F61A0u, 0x0027F9E8u);
            }
            const bool more = advance_l30(c, v0, slot, 16);
            g.cycles(5);
            if (!more) break;
            co_await g.loop(0x0027F9C0u);
        }
        const bool more = advance_l30(c, v0, team, 2);
        g.cycles(5);
        if (!more) break;
        co_await g.loop(0x0027F9A4u);
    }
    g.cycles(2);
    set32(c.r[a0], g.read32(base + 1976u));
    co_await g.invoke(0x0028FE40u, 0x0027FA18u);
    c.r[a0].d[0] = 0ull;
    g.cycles(1);
    for (;;) {
        c.r[v1].d[0] = c.r[a0].d[0] & 65535ull;
        set32(c.r[v0], c.r[a0].w[0] + 8u);
        set32(c.r[v1], c.r[v1].w[0] << 2);
        c.r[a0].d[0] = c.r[v0].d[0] & 65535ull;
        set32(c.r[v1], base + c.r[v1].w[0]);
        c.r[v0].d[0] = c.r[a0].sd[0] < 32 ? 1ull : 0ull;
        const std::uint32_t entry = c.r[v1].w[0];
        for (std::uint32_t field = 140u; field < 168u; field += 4u) g.write32(entry + field, 0u);
        g.cycles(15);
        const bool more = c.r[v0].d[0] != 0ull;
        g.write32(entry + 168u, 0u);
        if (!more) break;
        co_await g.loop(0x0027FA1Cu);
    }
    g.write32(base + 268u, 0u);
    g.write32(base + 272u, 0u);
    set32(c.r[v0], g.read32(base + combate::hud));
    g.cycles(5);
    set32(c.r[a0], g.read32(c.r[v0].w[0] + 96u));
    co_await g.invoke(0x001C7660u, 0x0027FA6Cu);
    g.cycles(8);
    co_return c.r[v0].d[0];
}

// FUN_00389010 (self en a0, cuantas en a1): recorre las 16 entradas de 48 bytes; arranca con 0033EF60 las libres que
// tienen objeto en +16 y devuelve cuantas se usaron en total.
Task func_00389010(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t limit = c.r[a1].d[0] & 65535ull;
    const std::uint32_t self = c.r[a0].w[0];
    std::uint64_t used = 0ull, ready = 0ull, index = 0ull;
    g.cycles(14);
    for (;;) {
        c.r[v0].d[0] = used & 65535ull;
        c.r[at].d[0] = c.r[v0].sd[0] < static_cast<std::int64_t>(limit) ? 1ull : 0ull;
        g.cycles(4);
        if (c.r[at].d[0] != 0ull) {
            c.r[v1].d[0] = index & 65535ull;
            set32(c.r[v0], c.r[v1].w[0] << 1);
            set32(c.r[v0], c.r[v0].w[0] + c.r[v1].w[0]);
            set32(c.r[v0], c.r[v0].w[0] << 4);
            set32(c.r[v1], self + c.r[v0].w[0]);
            c.r[v0].d[0] = g.read8(c.r[v1].w[0] + 52u);
            g.cycles(8);
            const std::uint32_t state = c.r[v1].w[0] + 52u;
            if (c.r[v0].d[0] == 0ull) {
                set32(c.r[a0], g.read32(c.r[v1].w[0] + 16u));
                g.cycles(3);
                if (c.r[a0].d[0] != 0ull) {
                    const std::uint32_t slot = c.r[v1].w[0] + 16u;
                    g.cycles(3);
                    set32(c.r[a1], 2u);
                    co_await g.invoke(0x0033EF60u, 0x00389090u);
                    set32(c.r[a0], 1u);
                    set32(c.r[v0], 2u);
                    g.write8(state, static_cast<std::uint8_t>(c.r[a0].w[0]));
                    set32(c.r[v1], g.read32(slot));
                    g.write8(c.r[v1].w[0] + 65u, 0u);
                    set32(c.r[v1], g.read32(slot));
                    g.write8(c.r[v1].w[0] + 66u, static_cast<std::uint8_t>(c.r[a0].w[0]));
                    set32(c.r[v1], g.read32(slot));
                    c.r[v1].d[0] = g.read16(c.r[v1].w[0] + 188u);
                    g.cycles(11);
                    if (c.r[v1].d[0] == c.r[v0].d[0]) {
                        set32(c.r[v0], static_cast<std::uint32_t>(ready) + 1u);
                        ready = c.r[v0].d[0] & 65535ull;
                        g.cycles(2);
                    } else {
                        set32(c.r[v0], static_cast<std::uint32_t>(used) + 1u);
                        g.cycles(3);
                        used = c.r[v0].d[0] & 65535ull;
                    }
                }
            }
        }
        const bool more = advance_l30(c, v0, index, 16);
        g.cycles(5);
        if (!more) break;
        co_await g.loop(0x00389048u);
    }
    c.r[v1].d[0] = used & 65535ull;
    c.r[v0].d[0] = ready & 65535ull;
    set32(c.r[v0], c.r[v1].w[0] + c.r[v0].w[0]);
    c.r[v0].d[0] = c.r[v0].d[0] & 65535ull;
    g.cycles(14);
    co_return c.r[v0].d[0];
}

// FUN_002831B0 (self en a0, banderas en a1): destructor de tres niveles de clase; con los 16 bits bajos de a1 positivos
// libera con 00100400. Devuelve self.
Task func_002831B0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint64_t flags = c.r[a1].d[0];
    g.cycles(7);
    if (self != 0ull) {
        write_level_tables_l30(g, self, 0x004D0000u, 19008u, 19000u, 18988u, 18928u);
        g.cycles(13);
        g.write32(self + 208u, c.r[v0].w[0]);
        co_await g.invoke(0x002AF320u, 0x00283200u);
        g.cycles(2);
        if (self != 0ull) {
            write_level_tables_l30(g, self, 0x004D0000u, 11920u, 11912u, 11900u, 11840u);
            c.r[a0].d[0] = self;
            g.cycles(14);
            g.write32(self + 208u, c.r[v0].w[0]);
            co_await g.invoke(0x00330D70u, 0x00283240u);
            g.cycles(2);
            if (self != 0ull) {
                write_level_tables_l30(g, self, 0x004C0000u, 21424u, 21416u, 21404u, 21344u);
                c.r[a0].d[0] = self;
                g.cycles(14);
                g.write32(self + 208u, c.r[v0].w[0]);
                co_await g.invoke(0x00165560u, 0x00283280u);
                set32(c.r[a0], static_cast<std::uint32_t>(self) + 64u);
                g.cycles(3);
                c.r[a1].d[0] = 0ull;
                co_await g.invoke(0x002B7570u, 0x0028328Cu);
                c.r[a0].d[0] = self;
                g.cycles(3);
                c.r[a1].d[0] = 0ull;
                co_await g.invoke(0x00136DC0u, 0x00283298u);
            }
        }
        c.r[v0].sd[0] = static_cast<std::int64_t>(flags << 48) >> 48;
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            c.r[a0].d[0] = self;
            co_await g.invoke(0x00100400u, 0x002832B0u);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_0027DE90 (self en a0): con +2234 y el estado 1, busca entre los duenios de los dos equipos el primer objeto cuyo
// +16224 pasa 002B3D40 y, si lo hay, ejecuta el metodo +28 del miembro de +132 y las llamadas que le siguen.
Task func_0027DE90(Guest &g) {
    Cpu &c = *g.c;
    c.r[v1].d[0] = g.read8(c.r[a0].w[0] + 2234u);
    g.cycles(9);
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t base = c.r[a0].w[0];
    if (c.r[v1].d[0] != 0ull) {
        c.r[a0].d[0] = g.read16(base);
        set32(c.r[v1], 1u);
        g.cycles(4);
        if (c.r[a0].d[0] == c.r[v1].d[0]) {
            std::uint64_t team = 0ull, slot = 0ull;
            g.cycles(1);
            for (;;) {
                team_entry_l29(c, team, self);
                slot = 0ull;
                const std::uint64_t owner = word(c.r[v0].w[0] + 276u);
                g.cycles(8);
                for (;;) {
                    c.r[a0].d[0] = owner;
                    g.cycles(3);
                    c.r[a1].d[0] = slot;
                    co_await g.invoke(0x0028A510u, 0x0027DEF4u);
                    g.cycles(2);
                    if (c.r[v0].d[0] != 0ull) {
                        g.cycles(2);
                        set32(c.r[a0], c.r[v0].w[0] + 16224u);
                        co_await g.invoke(0x002B3D40u, 0x0027DF04u);
                        g.cycles(2);
                        if (c.r[v0].d[0] != 0ull) {
                            set32(c.r[v0], g.read32(base + 132u));
                            set32(c.r[v0], g.read32(c.r[v0].w[0]));
                            set32(c.r[a0], g.read32(c.r[v0].w[0] + 256u));
                            std::uint32_t target = g.read32(g.read32(c.r[a0].w[0] + 16u) + 28u);
                            g.cycles(7);
                            c.r[a1].d[0] = 0ull;
                            co_await g.invoke(target, 0x0027DF28u);
                            c.r[v0].sd[0] = static_cast<std::int32_t>(0x00470000u);
                            const std::uint64_t member = word(g.read32(base + 132u));
                            c.f[12] = g.read32(c.r[v0].w[0] - 1184u);
                            set32(c.r[v0], g.read32(static_cast<std::uint32_t>(member) + 8u));
                            g.cycles(6);
                            set32(c.r[a0], c.r[v0].w[0] + 192u);
                            co_await g.invoke(0x0015F010u, 0x0027DF40u);
                            set32(c.r[a0], g.read32(static_cast<std::uint32_t>(member) + 8u));
                            target = g.read32(g.read32(c.r[a0].w[0] + 8u) + 36u);
                            g.cycles(5);
                            co_await g.invoke(target, 0x0027DF54u);
                            set32(c.r[a0], g.read32(base + 132u));
                            g.cycles(3);
                            set32(c.r[a1], c.r[gp].w[0] - 30872u);
                            co_await g.invoke(0x0015A280u, 0x0027DF60u);
                            g.cycles(8);
                            co_return c.r[v0].d[0];
                        }
                    }
                    const bool more = advance_l29(c, slot, 16);
                    g.cycles(5);
                    if (!more) break;
                    co_await g.loop(0x0027DEE8u);
                }
                const bool more = advance_l29(c, team, 2);
                g.cycles(5);
                if (!more) break;
                co_await g.loop(0x0027DEC8u);
            }
        }
    }
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_0028A570 (lista en a0, objeto en a1): lo pone en la primera de las 16 ranuras libres de la lista con su metodo +52 y
// 003381C0; si la lista no tiene actual (+128 == -1), deja ahi el indice de la ranura que lo contiene.
Task func_0028A570(Guest &g) {
    Cpu &c = *g.c;
    c.r[v1].d[0] = 0ull;
    const std::uint32_t list = c.r[a0].w[0];
    const std::uint64_t list_full = c.r[a0].d[0];
    const std::uint64_t node = c.r[a1].d[0];
    const std::uint32_t node_address = c.r[a1].w[0];
    std::uint64_t found = 0ull;
    g.cycles(8);
    for (;;) {
        c.r[v0].d[0] = c.r[v1].d[0] & 65535ull;
        set32(c.r[v0], c.r[v0].w[0] << 2);
        set32(c.r[v0], list + c.r[v0].w[0]);
        set32(c.r[v0], g.read32(c.r[v0].w[0] + 64u));
        g.cycles(6);
        if (c.r[v0].d[0] == 0ull) {
            const std::uint64_t shifted = c.r[v1].d[0] << 48;
            g.cycles(3);
            found = static_cast<std::uint64_t>(static_cast<std::int64_t>(shifted) >> 48);
            break;
        }
        set32(c.r[v0], c.r[v1].w[0] + 1u);
        c.r[v1].d[0] = c.r[v0].d[0] & 65535ull;
        c.r[v0].d[0] = c.r[v1].sd[0] < 16 ? 1ull : 0ull;
        g.cycles(5);
        if (c.r[v0].d[0] == 0ull) {
            found = word(0u - 1u);
            g.cycles(1);
            break;
        }
        co_await g.loop(0x0028A590u);
    }
    std::uint32_t target = g.read32(node_address + 12u);
    c.r[a2].d[0] = found & 65535ull;
    c.r[a0].d[0] = node;
    target = g.read32(target + 52u);
    g.cycles(6);
    c.r[a1].d[0] = list_full;
    co_await g.invoke(target, 0x0028A5E4u);
    c.r[v0].d[0] = found << 48;
    set32(c.r[a0], list + 44u);
    c.r[v0].d[0] = static_cast<std::uint64_t>(c.r[v0].sd[0] >> 48);
    set32(c.r[a1], node_address + 60u);
    set32(c.r[v0], c.r[v0].w[0] << 2);
    set32(c.r[v0], c.r[v0].w[0] + list);
    g.cycles(8);
    g.write32(c.r[v0].w[0] + 64u, node_address);
    co_await g.invoke(0x003381C0u, 0x0028A604u);
    c.r[a0].sd[0] = static_cast<std::int16_t>(g.read16(list + 128u));
    set32(c.r[v1], 0u - 1u);
    g.cycles(4);
    if (c.r[a0].d[0] == c.r[v1].d[0]) {
        c.r[a0].d[0] = 0ull;
        g.cycles(1);
        for (;;) {
            c.r[v1].d[0] = c.r[a0].d[0] & 65535ull;
            set32(c.r[v1], c.r[v1].w[0] << 2);
            set32(c.r[v1], list + c.r[v1].w[0]);
            set32(c.r[v1], g.read32(c.r[v1].w[0] + 64u));
            g.cycles(6);
            if (c.r[v1].d[0] == node) {
                c.r[a1].d[0] = c.r[a0].d[0] << 48;
                g.cycles(3);
                c.r[a1].d[0] = static_cast<std::uint64_t>(c.r[a1].sd[0] >> 48);
                break;
            }
            set32(c.r[v1], c.r[a0].w[0] + 1u);
            c.r[a0].d[0] = c.r[v1].d[0] & 65535ull;
            c.r[v1].d[0] = c.r[a0].sd[0] < 16 ? 1ull : 0ull;
            g.cycles(5);
            if (c.r[v1].d[0] == 0ull) {
                set32(c.r[a1], 0u - 1u);
                g.cycles(1);
                break;
            }
            co_await g.loop(0x0028A618u);
        }
        c.r[a0].d[0] = c.r[a1].d[0] << 48;
        set32(c.r[v1], 0u - 1u);
        c.r[a0].d[0] = static_cast<std::uint64_t>(c.r[a0].sd[0] >> 48);
        g.cycles(5);
        if (c.r[a0].d[0] != c.r[v1].d[0]) {
            g.cycles(2);
            g.write16(list + 128u, static_cast<std::uint16_t>(c.r[a1].w[0]));
        } else {
            g.write16(list + 128u, static_cast<std::uint16_t>(c.r[v1].w[0]));
            g.cycles(1);
        }
    }
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_00338040 (salida en a0, lista en a1, f12): llama a 003385A0 con f12 sobre cada entrada de la lista hasta que una
// devuelva un resultado valido y lo copia a la salida; si ninguna, deja la salida vacia.
Task func_00338040(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t out = c.r[a0].w[0];
    const std::uint32_t list = c.r[a1].w[0];
    std::uint64_t index = 0ull;
    c.r[v1].d[0] = g.read16(list);
    c.r[at].d[0] = 0ll < c.r[v1].sd[0] ? 1ull : 0ull;
    g.cycles(13);
    const std::uint32_t value = c.f[12];
    bool found = false;
    if (c.r[at].d[0] != 0ull) {
        for (;;) {
            set32(c.r[v1], g.read32(list + 4u));
            c.r[a0].d[0] = index & 65535ull;
            set32(c.r[a0], c.r[a0].w[0] << 2);
            set32(c.r[v1], c.r[v1].w[0] + c.r[a0].w[0]);
            set32(c.r[a1], g.read32(c.r[v1].w[0]));
            g.cycles(7);
            if (c.r[a1].d[0] != 0ull) {
                set32(c.r[a0], c.r[sp].w[0] + 80u);
                g.cycles(3);
                c.f[12] = value;
                co_await g.invoke(0x003385A0u, 0x0033809Cu);
                c.r[a0].d[0] = g.read16(c.r[sp].w[0] + 80u);
                c.r[v1].d[0] = 65535ull;
                g.cycles(4);
                const bool none = c.r[a0].d[0] == c.r[v1].d[0];
                c.r[a1].d[0] = g.read16(c.r[sp].w[0] + 80u);
                if (!none) {
                    found = true;
                    break;
                }
            }
            c.r[v1].d[0] = g.read16(list);
            set32(c.r[a0], static_cast<std::uint32_t>(index) + 1u);
            index = c.r[a0].d[0] & 65535ull;
            c.r[v1].d[0] = static_cast<std::int64_t>(index) < c.r[v1].sd[0] ? 1ull : 0ull;
            g.cycles(6);
            if (c.r[v1].d[0] == 0ull) break;
            co_await g.loop(0x00338074u);
        }
    }
    if (found) {
        g.write16(out, static_cast<std::uint16_t>(c.r[a1].w[0]));
        set32(c.r[a3], c.r[sp].w[0] + 86u);
        c.r[v1].sd[0] = static_cast<std::int16_t>(g.read16(c.r[sp].w[0] + 82u));
        set32(c.r[a2], out + 6u);
        set32(c.r[a1], 8u);
        g.write16(out + 2u, static_cast<std::uint16_t>(c.r[v1].w[0]));
        c.r[v1].d[0] = g.read16(c.r[sp].w[0] + 84u);
        g.write16(out + 4u, static_cast<std::uint16_t>(c.r[v1].w[0]));
        g.cycles(8);
        for (;;) {
            c.r[a0].sd[0] = static_cast<std::int8_t>(g.read8(c.r[a3].w[0]));
            set32(c.r[a1], c.r[a1].w[0] - 1u);
            c.r[v1].sd[0] = static_cast<std::int8_t>(g.read8(c.r[a3].w[0] + 1u));
            g.write8(c.r[a2].w[0], static_cast<std::uint8_t>(c.r[a0].w[0]));
            set32(c.r[a3], c.r[a3].w[0] + 2u);
            g.write8(c.r[a2].w[0] + 1u, static_cast<std::uint8_t>(c.r[v1].w[0]));
            g.cycles(8);
            const bool more = c.r[a1].sd[0] > 0;
            set32(c.r[a2], c.r[a2].w[0] + 2u);
            if (!more) break;
            co_await g.loop(0x003380CCu);
        }
        c.f[0] = g.read32(c.r[sp].w[0] + 104u);
        g.write32(out + 24u, c.f[0]);
        c.f[0] = g.read32(c.r[sp].w[0] + 108u);
        g.write32(out + 28u, c.f[0]);
        c.f[0] = g.read32(c.r[sp].w[0] + 112u);
        g.cycles(7);
        g.write32(out + 32u, c.f[0]);
    } else {
        c.r[a0].d[0] = 65535ull;
        g.write16(out, static_cast<std::uint16_t>(c.r[a0].w[0]));
        set32(c.r[v1], 0u - 2u);
        g.write16(out + 2u, static_cast<std::uint16_t>(c.r[v1].w[0]));
        g.write16(out + 4u, static_cast<std::uint16_t>(c.r[a0].w[0]));
        g.write32(out + 24u, 0u);
        g.write32(out + 28u, 0u);
        g.write32(out + 32u, 0u);
        g.cycles(8);
    }
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_001D68D0 (self en a0): llama los metodos de salida de los objetos que tiene: +44 (y lo borra), los dos de +24, +56,
// +16, +20 y los ocho bloques de 1136 bytes de +12.
Task func_001D68D0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = c.r[a0].w[0];
    set32(c.r[a0], g.read32(self + 44u));
    g.cycles(9);
    if (c.r[a0].d[0] != 0ull) {
        const std::uint32_t target = method_l29(g, c.r[a0].w[0], 144u, 72u);
        g.cycles(4);
        co_await g.invoke(target, 0x001D6904u);
        g.write32(self + 44u, 0u);
        g.cycles(1);
    }
    std::uint64_t index = 0ull, cursor = word(self);
    g.cycles(2);
    for (;;) {
        set32(c.r[a0], g.read32(static_cast<std::uint32_t>(cursor) + 24u));
        g.cycles(3);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t target = method_l29(g, c.r[a0].w[0], 276u, 24u);
            g.cycles(4);
            set32(c.r[a1], g.read32(self + 48u));
            co_await g.invoke(target, 0x001D692Cu);
            g.cycles(1);
        }
        index = word(static_cast<std::uint32_t>(index) + 1u);
        c.r[v1].d[0] = static_cast<std::int64_t>(index) < 2 ? 1ull : 0ull;
        g.cycles(4);
        cursor = word(static_cast<std::uint32_t>(cursor) + 4u);
        if (c.r[v1].d[0] == 0ull) break;
        co_await g.loop(0x001D6910u);
    }
    set32(c.r[a0], g.read32(self + 56u));
    g.cycles(3);
    if (c.r[a0].d[0] != 0ull) {
        const std::uint32_t target = method_l29(g, c.r[a0].w[0], 80u, 20u);
        g.cycles(4);
        c.r[a1].d[0] = 0ull;
        co_await g.invoke(target, 0x001D695Cu);
    }
    set32(c.r[a0], g.read32(self + 16u));
    g.cycles(3);
    if (c.r[a0].d[0] != 0ull) {
        const std::uint32_t target = method_l29(g, c.r[a0].w[0], 8u, 44u);
        g.cycles(4);
        co_await g.invoke(target, 0x001D6978u);
    }
    set32(c.r[a0], g.read32(self + 20u));
    g.cycles(3);
    if (c.r[a0].d[0] != 0ull) {
        const std::uint32_t target = method_l29(g, c.r[a0].w[0], 8u, 44u);
        g.cycles(4);
        co_await g.invoke(target, 0x001D6994u);
    }
    set32(c.r[v1], g.read32(self + 12u));
    g.cycles(3);
    if (c.r[v1].d[0] != 0ull) {
        std::uint64_t block = 0ull, offset = 0ull;
        g.cycles(2);
        for (;;) {
            set32(c.r[v0], g.read32(self + 12u));
            set32(c.r[a0], c.r[v0].w[0] + static_cast<std::uint32_t>(offset));
            const std::uint32_t target = method_l29(g, c.r[a0].w[0], 16u, 24u);
            g.cycles(6);
            set32(c.r[a1], g.read32(self + 48u));
            co_await g.invoke(target, 0x001D69C8u);
            block = word(static_cast<std::uint32_t>(block) + 1u);
            c.r[v1].d[0] = static_cast<std::int64_t>(block) < 8 ? 1ull : 0ull;
            g.cycles(4);
            offset = word(static_cast<std::uint32_t>(offset) + 1136u);
            if (c.r[v1].d[0] == 0ull) break;
            co_await g.loop(0x001D69B0u);
        }
        g.cycles(2);
        co_await g.loop(0x001D69A0u);
    }
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_001DA960 (self en a0, ids en a1 y a3, a2, t0..t2): traduce los dos ids con la tabla de 0046A2A0 y, si ambos son
// validos, los deja en +80/+82; con t2 nulo crea ademas el objeto de 16 bytes de +76.
Task func_001DA960(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = c.r[a0].w[0];
    c.r[a0].d[0] = c.r[a1].d[0] & 65535ull;
    c.r[v1].d[0] = c.r[a0].sd[0] < 29 ? 1ull : 0ull;
    g.cycles(9);
    for (int pass = 0;; ++pass) {
        if (c.r[v1].d[0] == 0ull) {
            g.cycles(2);
            c.r[v1].d[0] = 65535ull;
        } else {
            c.r[v1].sd[0] = static_cast<std::int32_t>(0x00470000u);
            set32(c.r[a0], c.r[a0].w[0] << 1);
            set32(c.r[v1], c.r[v1].w[0] - 23904u);
            set32(c.r[v1], c.r[v1].w[0] + c.r[a0].w[0]);
            c.r[v1].d[0] = g.read16(c.r[v1].w[0]);
            g.cycles(5);
        }
        if (pass == 1) break;
        c.r[t3].d[0] = c.r[v1].d[0] & 65535ull;
        c.r[a0].d[0] = c.r[a3].d[0] & 65535ull;
        c.r[v1].d[0] = c.r[a0].sd[0] < 29 ? 1ull : 0ull;
        g.cycles(5);
    }
    c.r[a1].d[0] = c.r[v1].d[0] & 65535ull;
    c.r[a0].d[0] = 65535ull;
    c.r[v1].d[0] = c.r[t3].d[0] & 65535ull;
    g.cycles(5);
    bool valid = c.r[v1].d[0] != c.r[a0].d[0];
    if (valid) {
        c.r[v1].d[0] = c.r[a1].d[0] & 65535ull;
        g.cycles(3);
        valid = c.r[v1].d[0] != c.r[a0].d[0];
    }
    if (!valid) {
        set32(c.r[v1], 0u - 1u);
        g.cycles(3);
        g.write32(self + 144u, c.r[v1].w[0]);
    } else {
        g.write32(self + 148u, c.r[t1].w[0]);
        g.write16(self + 80u, static_cast<std::uint16_t>(c.r[t3].w[0]));
        g.write32(self + 84u, c.r[a2].w[0]);
        g.write16(self + 82u, static_cast<std::uint16_t>(c.r[a1].w[0]));
        g.cycles(6);
        const bool create = c.r[t2].d[0] == 0ull;
        g.write32(self + 88u, c.r[t0].w[0]);
        if (!create) {
            set32(c.r[v1], 1u);
            g.write8(self + 72u, static_cast<std::uint8_t>(c.r[v1].w[0]));
            g.write32(self + 76u, c.r[t2].w[0]);
            g.write32(self + 136u, 0u);
            g.cycles(4);
        } else {
            set32(c.r[a0], 16u);
            g.cycles(3);
            g.write8(self + 72u, 0u);
            co_await g.invoke(0x00100590u, 0x001DAA3Cu);
            g.cycles(2);
            const std::uint64_t object = c.r[v0].d[0];
            if (object != 0ull) {
                g.cycles(2);
                c.r[a0].d[0] = object;
                co_await g.invoke(0x0014D940u, 0x001DAA4Cu);
            }
            g.write32(self + 76u, static_cast<std::uint32_t>(object));
            set32(c.r[a1], 256u);
            set32(c.r[a0], g.read32(self + 76u));
            c.r[a2].d[0] = c.r[a1].d[0];
            c.r[a3].d[0] = 0ull;
            g.cycles(7);
            set32(c.r[t0], 1u);
            co_await g.invoke(0x0014D7B0u, 0x001DAA68u);
            g.cycles(2);
            g.write32(self + 136u, 0u);
            co_await g.loop(0x001DAA18u);
        }
        g.write32(self + 144u, 0u);
        g.cycles(3);
        g.write8(self + 128u, 0u);
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_0027AEB0 (destino en a0, origen en a1, a2): copia con 0027AFE0 los bloques de 448 bytes, los dos ids de +14336,
// reinicia los campos de estado y llama a 002AC4B0.
Task match_copy_settings_0027AEB0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = c.r[a0].w[0];
    const std::uint32_t source = c.r[a1].w[0];
    const std::uint32_t third = c.r[a2].w[0];
    std::uint64_t cursor = word(self + partida::participantes), from = c.r[a1].d[0];
    g.cycles(12);
    for (;;) {
        c.r[a0].d[0] = cursor;
        g.cycles(3);
        c.r[a1].d[0] = from;
        co_await g.invoke(0x0027AFE0u, 0x0027AEECu);
        cursor = word(static_cast<std::uint32_t>(cursor) + 448u);
        set32(c.r[v0], self + partida::escenario);
        c.r[v0].d[0] = cursor < c.r[v0].d[0] ? 1ull : 0ull;
        g.cycles(5);
        from = word(static_cast<std::uint32_t>(from) + 448u);
        if (c.r[v0].d[0] == 0ull) break;
        co_await g.loop(0x0027AEE0u);
    }
    c.r[a1].d[0] = g.read16(source + configuracion_partida::escenario);
    set32(c.r[v1], 1u);
    c.r[a0].d[0] = g.read16(source + configuracion_partida::tiempo);
    set32(c.r[v0], 0u - 1u);
    g.write16(self + partida::escenario, static_cast<std::uint16_t>(c.r[a1].w[0]));
    g.write16(self + partida::tiempo, static_cast<std::uint16_t>(c.r[a0].w[0]));
    g.write32(self + 132u, third);
    g.write32(self + 60u, 0u);
    g.write32(self + partida::tipo_partida, 0u);
    g.write8(self + 422u, 0u);
    g.write8(self + 423u, 0u);
    g.write8(self + 424u, 1u);
    g.write8(self + partida::admite_pausa, 1u);
    for (std::uint32_t field = 428u; field <= 430u; ++field) g.write8(self + field, 0u);
    g.write16(self + partida::mando_pausa, 65535u);
    for (std::uint32_t field : {431u, 432u, 434u, 436u, 64u, 65u}) g.write8(self + field, 0u);
    g.write32(self + partida::tipo_fin, 0u);
    g.write32(self + 112u, 0u);
    g.write16(self + 116u, 0u);
    g.write32(self + 120u, 0u);
    g.write16(self + 124u, 0u);
    g.write32(self + 96u, 0u);
    g.write32(self + 92u, 0u);
    for (std::uint32_t field = 86u; field >= 72u; field -= 2u) g.write16(self + field, 0u);
    g.write16(self + 88u, 65535u);
    g.write32(self + 104u, 0u);
    g.write32(self + 100u, 0u);
    g.write8(self + 108u, 0u);
    g.write8(self + 109u, 0u);
    g.cycles(45);
    g.write8(self + 110u, 0u);
    co_await g.invoke(0x002AC4B0u, 0x0027AFB4u);
    g.cycles(8);
    co_return c.r[v0].d[0];
}

// FUN_00282630 (self en a0, id en a1): crea el objeto de 144 bytes de +136, lo arranca con su metodo +12 y 001CCB90, y le
// pone en +140 uno de dos valores segun la tabla de 0048A2C0.
Task func_00282630(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = c.r[a0].w[0];
    const std::uint64_t id = c.r[a1].d[0];
    set32(c.r[a0], 144u);
    g.cycles(9);
    co_await g.invoke(0x00100590u, 0x00282654u);
    g.cycles(2);
    const std::uint64_t object = c.r[v0].d[0];
    if (object != 0ull) {
        const std::uint32_t base = static_cast<std::uint32_t>(object);
        g.cycles(2);
        c.r[a0].d[0] = object;
        co_await g.invoke(0x0021FB40u, 0x002826D4u);
        g.write32(base + 68u, 0x004D0000u - 20384u);
        g.write32(base + 128u, 0x004D0000u - 20364u);
        g.write32(base + 92u, 0x004D0000u - 20356u);
        g.write32(base + 108u, 0x004D0000u - 20344u);
        g.write32(base + 140u, 0x3F800000u);
        g.write32(base + 68u, 0x004D0000u - 20512u);
        g.write32(base + 128u, 0x004D0000u - 20492u);
        set32(c.r[v1], 0x004D0000u - 20484u);
        set32(c.r[v0], 0x004D0000u - 20472u);
        g.write32(base + 92u, c.r[v1].w[0]);
        g.cycles(27);
        g.write32(base + 108u, c.r[v0].w[0]);
        co_await g.loop(0x0028265Cu);
    }
    g.write32(self + 136u, static_cast<std::uint32_t>(object));
    set32(c.r[a0], g.read32(self + 136u));
    const std::uint32_t target = method_l29(g, c.r[a0].w[0], 68u, 12u);
    g.cycles(6);
    set32(c.r[a1], 5u);
    co_await g.invoke(target, 0x00282674u);
    set32(c.r[a0], g.read32(self + 136u));
    set32(c.r[a1], 8211u);
    g.cycles(4);
    set32(c.r[a2], 0u - 1u);
    co_await g.invoke(0x001CCB90u, 0x00282684u);
    c.r[v1].sd[0] = static_cast<std::int32_t>(0x00490000u);
    c.r[a0].d[0] = id & 65535ull;
    set32(c.r[v1], c.r[v1].w[0] - 23872u);
    set32(c.r[v1], c.r[v1].w[0] + c.r[a0].w[0]);
    c.r[v1].d[0] = g.read8(c.r[v1].w[0]);
    g.cycles(7);
    const bool set = c.r[v1].d[0] != 0ull;
    c.r[v1].sd[0] = static_cast<std::int32_t>(0x00470000u);
    set32(c.r[a0], g.read32(self + 136u));
    c.f[0] = g.read32(c.r[v1].w[0] + (set ? 288u : 296u));
    if (set) g.cycles(5);
    g.write32(c.r[a0].w[0] + 140u, c.f[0]);
    if (!set) g.cycles(4);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_001D6AA0 (self en a0): devuelve 1 si todos los objetos que tiene (+24, +12 o +16, y +20) responden que si.
Task func_001D6AA0(Guest &g) {
    Cpu &c = *g.c;
    std::uint64_t index = 0ull;
    const std::uint32_t self = c.r[a0].w[0];
    std::uint64_t cursor = word(self);
    bool ready = true;
    g.cycles(8);
    for (;;) {
        set32(c.r[a0], g.read32(static_cast<std::uint32_t>(cursor) + 24u));
        g.cycles(3);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t target = method_l29(g, c.r[a0].w[0], 276u, 28u);
            g.cycles(4);
            co_await g.invoke(target, 0x001D6ADCu);
            g.cycles(2);
            if (c.r[v0].d[0] == 0ull) {
                ready = false;
                break;
            }
        }
        index = word(static_cast<std::uint32_t>(index) + 1u);
        c.r[v0].d[0] = static_cast<std::int64_t>(index) < 2 ? 1ull : 0ull;
        g.cycles(4);
        cursor = word(static_cast<std::uint32_t>(cursor) + 4u);
        if (c.r[v0].d[0] == 0ull) break;
        co_await g.loop(0x001D6AC0u);
    }
    if (ready) {
        set32(c.r[v0], g.read32(self + 12u));
        g.cycles(3);
        if (c.r[v0].d[0] != 0ull) {
            std::uint64_t block = 0ull, offset = 0ull;
            g.cycles(2);
            for (;;) {
                set32(c.r[v0], g.read32(self + 12u));
                set32(c.r[a0], c.r[v0].w[0] + static_cast<std::uint32_t>(offset));
                const std::uint32_t target = method_l29(g, c.r[a0].w[0], 16u, 28u);
                g.cycles(6);
                co_await g.invoke(target, 0x001D6B58u);
                g.cycles(2);
                if (c.r[v0].d[0] == 0ull) {
                    ready = false;
                    break;
                }
                block = word(static_cast<std::uint32_t>(block) + 1u);
                c.r[v0].d[0] = static_cast<std::int64_t>(block) < 8 ? 1ull : 0ull;
                g.cycles(4);
                offset = word(static_cast<std::uint32_t>(offset) + 1136u);
                if (c.r[v0].d[0] == 0ull) break;
                co_await g.loop(0x001D6B40u);
            }
            if (ready) {
                g.cycles(2);
                set32(c.r[v0], g.read32(self + 16u));
                co_await g.loop(0x001D6B0Cu);
            }
        } else {
            set32(c.r[v0], g.read32(self + 16u));
            g.cycles(1);
        }
        // Desde el bucle de bloques v0 trae el objeto de +16, igual que sin bloques.
        if (ready) {
            g.cycles(2);
            if (c.r[v0].d[0] != 0ull) {
                set32(c.r[a0], g.read32(c.r[v0].w[0] + 12u));
                const std::uint32_t target = method_l29(g, c.r[a0].w[0], 16u, 24u);
                g.cycles(5);
                co_await g.invoke(target, 0x001D6B28u);
                g.cycles(2);
                ready = c.r[v0].d[0] != 0ull;
            }
        }
    }
    if (ready) {
        set32(c.r[v0], g.read32(self + 20u));
        g.cycles(3);
        if (c.r[v0].d[0] != 0ull) {
            set32(c.r[a0], g.read32(c.r[v0].w[0] + 12u));
            const std::uint32_t target = method_l29(g, c.r[a0].w[0], 16u, 24u);
            g.cycles(5);
            co_await g.invoke(target, 0x001D6BA0u);
            g.cycles(2);
            ready = c.r[v0].d[0] != 0ull;
        }
    }
    if (ready) {
        set32(c.r[v0], 1u);
        g.cycles(1);
    } else {
        g.cycles(2);
        c.r[v0].d[0] = 0ull;
    }
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_001D6BD0 (self en a0): con 64 * (+80 / 300) positivo llena los ocho floats del bloque +160 del objeto de +20 (si no,
// con ceros) y le llama el metodo +36.
Task func_001D6BD0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = c.r[a0].w[0];
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x43960000u);
    c.f[3] = c.r[v0].w[0];
    c.f[2] = g.read32(self + 80u);
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x42800000u);
    c.f[1] = c.r[v0].w[0];
    c.f[0] = 0u;
    c.f[2] = fp::ee::div(c.fcr31, c.f[2], c.f[3]);
    c.f[1] = fp::ee::mul(c.fcr31, c.f[1], c.f[2]);
    fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
    g.cycles(14);
    const auto block = [&c, &g, self] {
        set32(c.r[v0], g.read32(self + 20u));
        set32(c.r[v0], g.read32(c.r[v0].w[0] + 160u));
        return c.r[v0].w[0];
    };
    const bool positive = (c.fcr31 & kFpuCondition) == 0u;
    if (positive) {
        set32(c.r[v0], g.read32(self + 20u));
        c.f[0] = c.f[1] ^ fp::kSign;
        c.r[a1].sd[0] = static_cast<std::int32_t>(0xC0800000u);
        c.r[v1].sd[0] = static_cast<std::int32_t>(0x40800000u);
        set32(c.r[v0], g.read32(c.r[v0].w[0] + 160u));
        g.write32(c.r[v0].w[0], c.f[0]);
        std::uint32_t out = block();
        g.write32(out + 4u, c.r[a1].w[0]);
        out = block();
        g.write32(out + 8u, c.f[1]);
        out = block();
        g.write32(out + 12u, c.r[a1].w[0]);
        out = block();
        g.write32(out + 16u, c.f[0]);
        out = block();
        g.write32(out + 20u, c.r[v1].w[0]);
        out = block();
        g.write32(out + 24u, c.f[1]);
        out = block();
        g.write32(out + 28u, c.r[v1].w[0]);
        g.cycles(27);
    } else {
        for (std::uint32_t field = 0u; field < 28u; field += 4u) {
            const std::uint32_t out = block();
            g.write32(out + field, c.f[0]);
        }
        const std::uint32_t out = block();
        g.cycles(25);
        g.write32(out + 28u, c.f[0]);
        co_await g.loop(0x001D6C74u);
    }
    set32(c.r[a0], g.read32(self + 20u));
    const std::uint32_t target = method_l29(g, c.r[a0].w[0], 8u, 36u);
    g.cycles(5);
    co_await g.invoke(target, 0x001D6C88u);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_003528D0 (self en a0): descuenta de +72 el paso de 005116E4; en el estado 4 pone el estado 2, y con las 2 entradas
// de +68 sin nada pendiente (o con el boton 8 de 0013B180) llama a 0027A850.
Task func_003528D0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = c.r[a0].w[0];
    g.cycles(7);
    co_await g.invoke(0x00135C90u, 0x003528ECu);
    c.r[a0].d[0] = c.r[v0].d[0];
    g.cycles(3);
    set32(c.r[a1], 0u - 1u);
    co_await g.invoke(0x0013B180u, 0x003528F8u);
    c.r[v1].d[0] = c.r[v0].d[0] & 65535ull;
    c.r[v1].d[0] = c.r[v1].d[0] & 8ull;
    g.cycles(4);
    if (c.r[v1].d[0] != 0ull) {
        set32(c.r[v1], 1u);
        g.cycles(3);
        g.write8(self + 76u, static_cast<std::uint8_t>(c.r[v1].w[0]));
        co_await g.loop(0x00352908u);
    }
    c.r[v1].sd[0] = static_cast<std::int32_t>(0x00510000u);
    c.f[0] = g.read32(c.r[v1].w[0] + 5860u);
    c.f[1] = g.read32(self + 72u);
    set32(c.r[v1], 4u);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
    g.write32(self + 72u, c.f[0]);
    set32(c.r[a1], g.read32(self + 68u));
    set32(c.r[a0], g.read32(c.r[a1].w[0] + 48u));
    g.cycles(10);
    if (c.r[a0].d[0] == c.r[v1].d[0]) {
        set32(c.r[v1], 2u);
        g.write16(self, static_cast<std::uint16_t>(c.r[v1].w[0]));
        g.cycles(4);
        g.write16(self + 60u, 0u);
        co_await g.loop(0x003529C4u);
    } else {
        c.r[v1].d[0] = g.read8(self + 76u);
        g.cycles(3);
        bool done = false;
        if (c.r[v1].d[0] != 0ull) {
            done = true;
            g.cycles(1);
        }
        set32(c.r[v1], g.read32(c.r[a1].w[0] + 140u));
        g.cycles(3);
        if (c.r[v1].d[0] != 0ull) {
            std::uint64_t index = 0ull;
            g.cycles(1);
            for (;;) {
                set32(c.r[a0], g.read32(self + 68u));
                c.r[v1].d[0] = index & 65535ull;
                set32(c.r[v0], c.r[v1].w[0] << 5);
                c.r[a1].d[0] = 0ull;
                set32(c.r[v0], c.r[v0].w[0] + c.r[v1].w[0]);
                set32(c.r[v1], c.r[v0].w[0] << 2);
                set32(c.r[v0], g.read32(c.r[a0].w[0] + 140u));
                set32(c.r[v0], c.r[v0].w[0] + c.r[v1].w[0]);
                g.cycles(10);
                set32(c.r[a0], c.r[v0].w[0] + 276u);
                co_await g.invoke(0x0028A510u, 0x00352978u);
                const std::uint32_t target = method_l29(g, c.r[v0].w[0], 12u, 96u);
                g.cycles(4);
                c.r[a0].d[0] = c.r[v0].d[0];
                co_await g.invoke(target, 0x00352988u);
                c.r[v1].d[0] = c.r[v0].d[0] & 255ull;
                g.cycles(3);
                if (c.r[v1].d[0] == 0ull) {
                    done = true;
                    g.cycles(1);
                }
                const bool more = advance_l29(c, index, 2);
                g.cycles(5);
                if (!more) break;
                co_await g.loop(0x00352950u);
            }
            g.cycles(1);
        }
        g.cycles(2);
        if (!done) {
            g.cycles(6);
            co_return c.r[v0].d[0];
        }
        set32(c.r[a0], g.read32(self + 68u));
        g.cycles(3);
        c.r[a1].d[0] = 0ull;
        co_await g.invoke(0x0027A850u, 0x003529C4u);
    }
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_0027FE40 (self en a0): para cada par de objetos distintos de las 16 ranuras de los duenios de los dos equipos llama
// a 002AFD80(primero, segundo).
Task func_0027FE40(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    std::uint64_t team = 0ull, slot = 0ull, other_team = 0ull, other_slot = 0ull;
    g.cycles(12);
    for (;;) {
        team_entry_l29(c, team, self);
        slot = 0ull;
        const std::uint64_t owner = word(c.r[v0].w[0] + 276u);
        g.cycles(8);
        for (;;) {
            c.r[a0].d[0] = owner;
            g.cycles(3);
            c.r[a1].d[0] = slot;
            co_await g.invoke(0x0028A550u, 0x0027FE9Cu);
            const std::uint64_t object = c.r[v0].d[0];
            g.cycles(3);
            if (object != 0ull) {
                other_team = 0ull;
                g.cycles(2);
                for (;;) {
                    team_entry_l29(c, other_team, self);
                    other_slot = 0ull;
                    const std::uint64_t other_owner = word(c.r[v0].w[0] + 276u);
                    g.cycles(8);
                    for (;;) {
                        c.r[a0].d[0] = other_owner;
                        g.cycles(3);
                        c.r[a1].d[0] = other_slot;
                        co_await g.invoke(0x0028A550u, 0x0027FEDCu);
                        c.r[a1].d[0] = c.r[v0].d[0];
                        g.cycles(3);
                        if (c.r[a1].d[0] != 0ull) {
                            g.cycles(2);
                            if (object != c.r[a1].d[0]) {
                                g.cycles(2);
                                c.r[a0].d[0] = object;
                                co_await g.invoke(0x002AFD80u, 0x0027FEF8u);
                            }
                        }
                        const bool more = advance_l29(c, other_slot, 16);
                        g.cycles(5);
                        if (!more) break;
                        co_await g.loop(0x0027FED0u);
                    }
                    const bool more = advance_l29(c, other_team, 2);
                    g.cycles(5);
                    if (!more) break;
                    co_await g.loop(0x0027FEB0u);
                }
            }
            const bool more = advance_l29(c, slot, 16);
            g.cycles(5);
            if (!more) break;
            co_await g.loop(0x0027FE90u);
        }
        const bool more = advance_l29(c, team, 2);
        g.cycles(5);
        if (!more) break;
        co_await g.loop(0x0027FE70u);
    }
    g.cycles(11);
    co_return c.r[v0].d[0];
}

// FUN_0027E220 (self en a0): repone el objeto del miembro de +132, limpia sus campos, suelta el recurso de +2200 y llama el
// metodo +116 del objeto de +136.
Task func_0027E220(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = c.r[a0].w[0];
    const std::uint64_t member = word(g.read32(self + 132u));
    const std::uint32_t member_address = static_cast<std::uint32_t>(member);
    c.f[12] = g.read32(c.r[gp].w[0] - 30800u);
    set32(c.r[v0], g.read32(member_address + 8u));
    g.cycles(10);
    set32(c.r[a0], c.r[v0].w[0] + 192u);
    co_await g.invoke(0x0015F010u, 0x0027E248u);
    set32(c.r[a0], g.read32(member_address + 8u));
    std::uint32_t target = method_l29(g, c.r[a0].w[0], 8u, 36u);
    g.cycles(5);
    co_await g.invoke(target, 0x0027E25Cu);
    set32(c.r[v0], g.read32(self + 132u));
    set32(c.r[v0], g.read32(c.r[v0].w[0]));
    set32(c.r[a0], g.read32(c.r[v0].w[0] + 256u));
    target = method_l29(g, c.r[a0].w[0], 16u, 28u);
    g.cycles(7);
    set32(c.r[a1], 1u);
    co_await g.invoke(target, 0x0027E278u);
    set32(c.r[a0], g.read32(self + 132u));
    g.cycles(3);
    set32(c.r[a1], c.r[gp].w[0] - 30876u);
    co_await g.invoke(0x0015A280u, 0x0027E284u);
    g.cycles(2);
    set32(c.r[a0], g.read32(self + combate::hud));
    co_await g.invoke(0x00292140u, 0x0027E28Cu);
    set32(c.r[a0], g.read32(self + combate::hud));
    c.r[v1].sd[0] = static_cast<std::int32_t>(0x00470000u);
    c.f[0] = g.read32(c.r[v1].w[0] + 336u);
    set32(c.r[a1], g.read32(c.r[a0].w[0] + 84u));
    set32(c.r[v1], 0u - 1u);
    c.r[a0].d[0] = g.read16(c.r[a1].w[0] + 66u);
    c.r[a0].d[0] = c.r[a0].d[0] & 65533ull;
    g.write16(c.r[a1].w[0] + 66u, static_cast<std::uint16_t>(c.r[a0].w[0]));
    g.write32(self + 2208u, 0u);
    g.write32(self + 2212u, 0u);
    g.write32(self + 104u, 0u);
    g.write32(self + 100u, 0u);
    g.write8(self + 96u, 0u);
    g.write32(self + 84u, c.f[0]);
    set32(c.r[a0], g.read32(self + 2200u));
    g.cycles(17);
    if (c.r[a0].d[0] != c.r[v1].d[0]) {
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x00460000u);
        c.f[0] = g.read32(c.r[v0].w[0] + 21720u);
        g.write32(c.r[sp].w[0] + 60u, c.f[0]);
        g.cycles(5);
        const std::uint64_t handle = word(g.read32(self + 2200u));
        co_await g.invoke(0x001363C0u, 0x0027E2F8u);
        g.cycles(2);
        co_await g.invoke(0x001363C0u, 0x0027E300u);
        g.cycles(2);
        const bool live = static_cast<std::int64_t>(handle) >= 0;
        set32(c.r[v1], g.read32(c.r[v0].w[0] + 20u));
        if (live) {
            set32(c.r[v0], g.read32(c.r[v1].w[0] + 4u));
            set32(c.r[a1], c.r[sp].w[0] + 60u);
            set32(c.r[v1], static_cast<std::uint32_t>(handle) << 2);
            set32(c.r[v1], c.r[v1].w[0] + static_cast<std::uint32_t>(handle));
            set32(c.r[v1], c.r[v1].w[0] << 3);
            g.cycles(7);
            set32(c.r[a0], c.r[v0].w[0] + c.r[v1].w[0]);
            co_await g.invoke(0x001CF3B0u, 0x0027E330u);
            g.cycles(2);
            set32(c.r[v1], 0u - 1u);
            co_await g.loop(0x0027E30Cu);
        } else {
            set32(c.r[v1], 0u - 1u);
            g.cycles(1);
        }
        g.cycles(2);
        g.write32(self + 2200u, c.r[v1].w[0]);
        co_await g.loop(0x0027E2D0u);
    }
    set32(c.r[a0], g.read32(self + 136u));
    g.cycles(3);
    if (c.r[a0].d[0] != 0ull) {
        target = method_l29(g, c.r[a0].w[0], 68u, 116u);
        g.cycles(4);
        set32(c.r[a1], 1u);
        co_await g.invoke(target, 0x0027E348u);
        g.cycles(2);
        co_await g.loop(0x0027E2DCu);
    }
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_00281900 (self en a0): suelta el recurso de +2200, llama el metodo +116 del objeto de +136 y, con +2196, pide con
// 001CEAA0 un recurso nuevo y lo configura.
Task func_00281900(Guest &g) {
    Cpu &c = *g.c;
    set32(c.r[v1], 0u - 1u);
    const std::uint32_t self = c.r[a0].w[0];
    set32(c.r[a0], g.read32(self + 2200u));
    g.cycles(9);
    if (c.r[a0].d[0] != c.r[v1].d[0]) {
        g.write32(c.r[sp].w[0] + 60u, 0u);
        g.cycles(3);
        const std::uint64_t handle = word(g.read32(self + 2200u));
        co_await g.invoke(0x001363C0u, 0x00281950u);
        g.cycles(2);
        co_await g.invoke(0x001363C0u, 0x00281958u);
        g.cycles(2);
        const bool live = static_cast<std::int64_t>(handle) >= 0;
        set32(c.r[v1], g.read32(c.r[v0].w[0] + 20u));
        if (live) {
            set32(c.r[v0], g.read32(c.r[v1].w[0] + 4u));
            set32(c.r[a1], c.r[sp].w[0] + 60u);
            set32(c.r[v1], static_cast<std::uint32_t>(handle) << 2);
            set32(c.r[v1], c.r[v1].w[0] + static_cast<std::uint32_t>(handle));
            set32(c.r[v1], c.r[v1].w[0] << 3);
            g.cycles(7);
            set32(c.r[a0], c.r[v0].w[0] + c.r[v1].w[0]);
            co_await g.invoke(0x001CF3B0u, 0x00281988u);
            g.cycles(2);
            set32(c.r[v1], 0u - 1u);
            co_await g.loop(0x00281964u);
        } else {
            set32(c.r[v1], 0u - 1u);
            g.cycles(1);
        }
        g.cycles(2);
        g.write32(self + 2200u, c.r[v1].w[0]);
        co_await g.loop(0x00281924u);
    }
    set32(c.r[a0], g.read32(self + 136u));
    g.cycles(3);
    if (c.r[a0].d[0] != 0ull) {
        const std::uint32_t target = method_l29(g, c.r[a0].w[0], 68u, 116u);
        g.cycles(4);
        set32(c.r[a1], 1u);
        co_await g.invoke(target, 0x002819A0u);
        g.cycles(2);
        set32(c.r[v1], g.read32(self + 2196u));
        co_await g.loop(0x00281934u);
    } else {
        set32(c.r[v1], g.read32(self + 2196u));
        g.cycles(1);
    }
    g.cycles(2);
    if (c.r[v1].d[0] != 0ull) {
        g.cycles(2);
        co_await g.invoke(0x001363C0u, 0x002819B0u);
        g.cycles(2);
        co_await g.invoke(0x001363C0u, 0x002819B8u);
        set32(c.r[a1], g.read32(self + 2196u));
        g.cycles(3);
        set32(c.r[a0], g.read32(c.r[v0].w[0] + 20u));
        co_await g.invoke(0x001CEAA0u, 0x002819C4u);
        g.write32(self + 2200u, c.r[v0].w[0]);
        set32(c.r[v1], 0u - 1u);
        const std::uint64_t handle = word(g.read32(self + 2200u));
        g.cycles(5);
        bool live = handle != c.r[v1].d[0];
        std::uint64_t manager = 0ull;
        if (live) {
            g.cycles(2);
            co_await g.invoke(0x001363C0u, 0x002819E0u);
            g.cycles(2);
            co_await g.invoke(0x001363C0u, 0x002819E8u);
            g.cycles(2);
            live = static_cast<std::int64_t>(handle) >= 0;
            manager = word(g.read32(c.r[v0].w[0] + 20u));
        }
        if (!live) {
            g.cycles(5);
            co_return c.r[v0].d[0];
        }
        const std::uint32_t base = static_cast<std::uint32_t>(manager);
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x3F800000u);
        c.r[a0].d[0] = manager;
        c.f[12] = c.r[v0].w[0];
        g.cycles(5);
        c.r[a1].d[0] = handle;
        co_await g.invoke(0x001CE930u, 0x00281A04u);
        set32(c.r[v1], g.read32(base + 4u));
        set32(c.r[v0], static_cast<std::uint32_t>(handle) << 2);
        set32(c.r[a0], c.r[v0].w[0] + static_cast<std::uint32_t>(handle));
        set32(c.r[a1], 1u);
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x40000000u);
        set32(c.r[a0], c.r[a0].w[0] << 3);
        c.f[12] = c.r[v0].w[0];
        g.cycles(9);
        set32(c.r[a0], c.r[v1].w[0] + c.r[a0].w[0]);
        co_await g.invoke(0x001CF5B0u, 0x00281A28u);
        g.cycles(2);
        co_await g.loop(0x0028193Cu);
    }
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_001D4150 (self en a0, a1): gp-29108 y llama los metodos de salida de los objetos de +224,
// +216, +228, +232, +240 y de cada bloque de 384 bytes de +212; termina en 001AFD70.
Task func_001D4150(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = c.r[a0].w[0];
    const std::uint64_t self_full = c.r[a0].d[0];
    set32(c.r[v0], g.read32(self + 64u));
    g.write32(c.r[gp].w[0] - 29108u, c.r[v0].w[0]);
    const std::uint32_t holder = g.read32(self + 224u);
    g.cycles(12);
    const std::uint64_t argument1 = c.r[a1].d[0];
    if (holder != 0u) {
        set32(c.r[a0], g.read32(holder + 12u));
        g.cycles(3);
        if (c.r[a0].d[0] != 0ull) {
            g.cycles(2);
            co_await g.invoke(0x0025DA80u, 0x001D4194u);
        }
        set32(c.r[a0], g.read32(holder + 8u));
        g.cycles(3);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t target = method_l29(g, c.r[a0].w[0], 16u, 24u);
            g.cycles(4);
            c.r[a1].d[0] = argument1;
            co_await g.invoke(target, 0x001D41B0u);
        }
    }
    set32(c.r[a0], g.read32(self + 216u));
    g.cycles(3);
    if (c.r[a0].d[0] != 0ull) {
        const std::uint32_t target = method_l29(g, c.r[a0].w[0], 768u, 376u);
        g.cycles(4);
        co_await g.invoke(target, 0x001D41CCu);
    }
    set32(c.r[a0], g.read32(self + 228u));
    g.cycles(3);
    if (c.r[a0].d[0] != 0ull) {
        const std::uint32_t target = method_l29(g, c.r[a0].w[0], 80u, 20u);
        g.cycles(4);
        c.r[a1].d[0] = 0ull;
        co_await g.invoke(target, 0x001D41E8u);
    }
    set32(c.r[a0], g.read32(self + 232u));
    g.cycles(3);
    if (c.r[a0].d[0] != 0ull) {
        const std::uint32_t target = method_l29(g, c.r[a0].w[0], 12u, 24u);
        g.cycles(4);
        co_await g.invoke(target, 0x001D4204u);
    }
    set32(c.r[a0], g.read32(self + 240u));
    g.cycles(3);
    if (c.r[a0].d[0] != 0ull) {
        const std::uint32_t target = method_l29(g, c.r[a0].w[0], 116u, 16u);
        g.cycles(4);
        co_await g.invoke(target, 0x001D4220u);
    }
    set32(c.r[v0], g.read32(self + 212u));
    g.cycles(3);
    if (c.r[v0].d[0] != 0ull) {
        set32(c.r[v0], g.read32(self + 352u));
        c.r[at].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
        g.cycles(4);
        std::uint64_t index = 0ull;
        if (c.r[at].d[0] != 0ull) {
            std::uint64_t offset = 0ull;
            g.cycles(1);
            for (;;) {
                set32(c.r[v0], g.read32(self + 212u));
                set32(c.r[a0], c.r[v0].w[0] + static_cast<std::uint32_t>(offset));
                const std::uint32_t target = method_l29(g, c.r[a0].w[0], 8u, 44u);
                g.cycles(6);
                co_await g.invoke(target, 0x001D4258u);
                set32(c.r[v0], g.read32(self + 352u));
                index = word(static_cast<std::uint32_t>(index) + 1u);
                c.r[v0].d[0] = static_cast<std::int64_t>(index) < c.r[v0].sd[0] ? 1ull : 0ull;
                g.cycles(5);
                offset = word(static_cast<std::uint32_t>(offset) + 384u);
                if (c.r[v0].d[0] == 0ull) break;
                co_await g.loop(0x001D4240u);
            }
            g.cycles(1);
        }
    }
    c.r[a0].d[0] = self_full;
    g.cycles(3);
    c.r[a1].d[0] = argument1;
    co_await g.invoke(0x001AFD70u, 0x001D427Cu);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_001D5610 (self en a0): deja en +204 un bloque de 72 bytes, crea sus 2 objetos de 36 bytes y pone en cero los campos
// de self; termina con -1 en +284..+300 y en +330/+332.
Task func_001D5610(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    g.cycles(11);
    co_await g.invoke(0x001B5680u, 0x001D563Cu);
    g.cycles(2);
    set32(c.r[a0], 72u);
    co_await g.invoke(0x00100480u, 0x001D5644u);
    g.cycles(2);
    std::uint64_t block = c.r[v0].d[0];
    if (block != 0ull) {
        c.r[a1].sd[0] = static_cast<std::int32_t>(0x001D0000u);
        c.r[a2].sd[0] = static_cast<std::int32_t>(0x001D0000u);
        c.r[a0].d[0] = block;
        set32(c.r[a1], c.r[a1].w[0] + 22448u);
        set32(c.r[a2], c.r[a2].w[0] + 14464u);
        set32(c.r[a3], 28u);
        g.cycles(8);
        set32(c.r[t0], 2u);
        co_await g.invoke(0x001022A0u, 0x001D566Cu);
        block = c.r[v0].d[0];
        g.cycles(1);
    }
    g.write32(base + 204u, static_cast<std::uint32_t>(block));
    std::uint64_t index = 0ull;
    std::uint64_t offset = 0ull;
    std::uint64_t wide = self;
    std::uint64_t narrow = self;
    g.cycles(5);
    for (;;) {
        set32(c.r[v0], g.read32(base + 204u));
        set32(c.r[a0], 160u);
        g.cycles(4);
        const std::uint64_t entry = word(c.r[v0].w[0] + static_cast<std::uint32_t>(offset));
        co_await g.invoke(0x00100480u, 0x001D5694u);
        g.cycles(2);
        std::uint64_t object = c.r[v0].d[0];
        if (object != 0ull) {
            c.r[a1].sd[0] = static_cast<std::int32_t>(0x001D0000u);
            c.r[a2].sd[0] = static_cast<std::int32_t>(0x00140000u);
            c.r[a0].d[0] = object;
            set32(c.r[a1], c.r[a1].w[0] + 22368u);
            set32(c.r[a2], c.r[a2].w[0] - 24448u);
            set32(c.r[a3], 36u);
            g.cycles(8);
            set32(c.r[t0], 4u);
            co_await g.invoke(0x001022A0u, 0x001D5728u);
            g.cycles(2);
            object = c.r[v0].d[0];
            co_await g.loop(0x001D56A0u);
        } else {
            g.cycles(1);
        }
        const std::uint32_t slot = static_cast<std::uint32_t>(entry);
        g.write32(slot, static_cast<std::uint32_t>(object));
        g.write32(slot + 4u, 0u);
        index = word(static_cast<std::uint32_t>(index) + 1u);
        g.write32(slot + 8u, 0u);
        c.r[a0].sd[0] = static_cast<std::int32_t>(0x3F800000u);
        g.write32(slot + 12u, 0u);
        c.r[v1].d[0] = static_cast<std::int64_t>(index) < 2ll ? 1ull : 0ull;
        g.write32(slot + 16u, 0u);
        offset = word(static_cast<std::uint32_t>(offset) + 28u);
        g.write32(slot + 20u, 0u);
        g.write32(static_cast<std::uint32_t>(wide) + 244u, 0u);
        g.write32(static_cast<std::uint32_t>(wide) + 252u, c.r[a0].w[0]);
        g.write16(static_cast<std::uint32_t>(narrow) + 264u, 0u);
        wide = word(static_cast<std::uint32_t>(wide) + 4u);
        g.write16(static_cast<std::uint32_t>(narrow) + 262u, 0u);
        g.write16(static_cast<std::uint32_t>(narrow) + 260u, 0u);
        g.cycles(18);
        narrow = word(static_cast<std::uint32_t>(narrow) + 6u);
        if (c.r[v1].d[0] == 0ull) {
            break;
        }
        co_await g.loop(0x001D5684u);
    }
    set32(c.r[a0], 0u - 1u);
    c.r[v1].d[0] = 65535ull;
    g.write32(base + 288u, c.r[a0].w[0]);
    g.write32(base + 284u, c.r[a0].w[0]);
    g.write32(base + 300u, c.r[a0].w[0]);
    g.write16(base + 332u, static_cast<std::uint16_t>(c.r[v1].w[0]));
    g.cycles(8);
    g.write16(base + 330u, static_cast<std::uint16_t>(c.r[v1].w[0]));
    g.cycles(10);
    co_return c.r[v0].d[0];
}

// FUN_003310F0 (self en a0, a1, a2): guarda en +12 a2 (o 00527570 si es cero) y, segun el tipo (+12, +4) del objeto de
// +0, arma la entrada con 003219E0 y 00321C40 antes de llamar a 00150640; con a1 en cero llama primero a 001363C0.
Task func_003310F0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    g.cycles(8);
    const bool fallback = c.r[a2].d[0] == 0ull;
    std::uint64_t arg = c.r[a1].d[0];
    if (!fallback) {
        g.cycles(2);
        g.write32(base + 12u, c.r[a2].w[0]);
    } else {
        c.r[a2].sd[0] = static_cast<std::int32_t>(0x00520000u);
        set32(c.r[a2], c.r[a2].w[0] + 30064u);
        g.write32(base + 12u, c.r[a2].w[0]);
        g.cycles(3);
    }
    g.cycles(2);
    c.r[a1].d[0] = self;
    if (self != 0ull) {
        set32(c.r[a1], g.read32(base + 8u));
        g.cycles(1);
    }
    g.cycles(2);
    set32(c.r[a0], g.read32(base + 12u));
    co_await g.invoke(0x002B7520u, 0x00331138u);
    g.cycles(2);
    if (arg == 0ull) {
        g.cycles(2);
        co_await g.invoke(0x001363C0u, 0x0033121Cu);
        g.cycles(2);
        arg = word(g.read32(c.r[v0].w[0] + 12u));
        co_await g.loop(0x00331140u);
    }
    set32(c.r[v1], g.read32(base));
    set32(c.r[v0], 2u);
    set32(c.r[v1], g.read32(c.r[v1].w[0] + 12u));
    set32(c.r[v1], g.read32(c.r[v1].w[0] + 4u));
    g.cycles(6);
    std::uint32_t mode = 0u;
    bool build = true;
    if (c.r[v1].d[0] != c.r[v0].d[0]) {
        set32(c.r[v0], 1u);
        g.cycles(3);
        if (c.r[v1].d[0] == c.r[v0].d[0]) {
            mode = 2u;
        } else {
            g.cycles(2);
            if (c.r[v1].d[0] == 0ull) {
                mode = 1u;
            } else {
                g.cycles(2);
                set32(c.r[a0], g.read32(base + 4u));
                build = false;
            }
        }
    }
    if (build) {
        g.cycles(2);
        std::uint64_t source = self;
        if (self != 0ull) {
            source = word(g.read32(base + 8u));
            g.cycles(1);
        }
        set32(c.r[a0], g.read32(static_cast<std::uint32_t>(arg) + 208u));
        g.cycles(3);
        c.r[a1].d[0] = 0ull;
        if (mode != 0u) {
            set32(c.r[a1], mode);
        }
        co_await g.invoke(0x003219E0u, mode == 1u ? 0x0033118Cu : mode == 2u ? 0x003311BCu : 0x003311ECu);
        set32(c.r[a0], g.read32(c.r[v0].w[0]));
        set32(c.r[a2], g.read32(c.r[a0].w[0] + 16u));
        g.cycles(4);
        c.r[a1].d[0] = source;
        co_await g.invoke(0x00321C40u, mode == 1u ? 0x0033119Cu : mode == 2u ? 0x003311CCu : 0x003311FCu);
        if (mode != 0u) {
            g.cycles(2);
        }
        set32(c.r[a0], g.read32(base + 4u));
        g.cycles(1);
    }
    set32(c.r[a2], g.read32(base + 12u));
    g.cycles(3);
    c.r[a1].d[0] = arg;
    co_await g.invoke(0x00150640u, 0x0033120Cu);
    g.cycles(2);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_001D7800 (self en a0, a1): con los 16 bits bajos de a1 en cero solo escribe las tablas y los desplazamientos de las
// partes de self; si no, antes guarda las direcciones de las partes y llama a sus 4 constructores.
Task func_001D7800(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t arg = c.r[a1].d[0];
    c.r[v0].d[0] = arg << 48;
    c.r[v0].d[0] = static_cast<std::uint64_t>(c.r[v0].sd[0] >> 48);
    g.cycles(9);
    const bool build = c.r[v0].d[0] != 0ull;
    const std::uint32_t self = c.r[a0].w[0];
    const std::uint64_t self_wide = c.r[a0].d[0];
    if (build) {
        set32(c.r[a0], self + 20u);
        set32(c.r[a1], self + 48u);
        g.write32(self + 60u, c.r[a0].w[0]);
        set32(c.r[v1], self + 416u);
        g.write32(self + 672u, c.r[a0].w[0]);
        set32(c.r[v0], self + 704u);
        g.write32(self, c.r[a1].w[0]);
        g.write32(self + 4u, c.r[v1].w[0]);
        g.cycles(10);
        g.write32(self + 8u, c.r[v0].w[0]);
        co_await g.invoke(0x0013EF40u, 0x001D790Cu);
        set32(c.r[a0], self + 48u);
        g.cycles(3);
        c.r[a1].d[0] = 0ull;
        co_await g.invoke(0x0014C240u, 0x001D7918u);
        set32(c.r[a0], self + 416u);
        g.cycles(3);
        c.r[a1].d[0] = 0ull;
        co_await g.invoke(0x00151450u, 0x001D7924u);
        set32(c.r[a0], self + 704u);
        g.cycles(3);
        set32(c.r[a1], 1u);
        co_await g.invoke(0x00319160u, 0x001D7930u);
        g.cycles(2);
        co_await g.loop(0x001D7824u);
    }
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x004D0000u);
    const std::uint32_t table_a = 0x004D0000u - 11680u;
    set32(c.r[v0], c.r[v0].w[0] - 11760u);
    const std::uint32_t table_b = 0x004D0000u - 11716u;
    g.write32(self + 16u, c.r[v0].w[0]);
    set32(c.r[t3], 0x004D0000u - 11632u);
    set32(c.r[a3], g.read32(self));
    set32(c.r[t2], 0x004D0000u - 11612u);
    set32(c.r[t1], 0x004D0000u - 11564u);
    set32(c.r[t0], 0x004D0000u - 11492u);
    set32(c.r[a2], self + 20u);
    set32(c.r[a1], self + 48u);
    g.write32(c.r[a3].w[0] + 8u, table_a);
    set32(c.r[a0], self + 416u);
    set32(c.r[a3], g.read32(self));
    set32(c.r[v1], self + 704u);
    c.r[v0].d[0] = self_wide;
    set32(c.r[a3], g.read32(c.r[a3].w[0] + 12u));
    g.write32(c.r[a3].w[0] + 16u, table_b);
    set32(c.r[a3], g.read32(self));
    g.write32(c.r[a3].w[0] + 216u, c.r[t3].w[0]);
    set32(c.r[a3], g.read32(self));
    g.write32(c.r[a3].w[0] + 220u, c.r[t2].w[0]);
    set32(c.r[a3], g.read32(self + 4u));
    g.write32(c.r[a3].w[0] + 276u, c.r[t1].w[0]);
    set32(c.r[a3], g.read32(self + 8u));
    g.write32(c.r[a3].w[0] + 144u, c.r[t0].w[0]);
    set32(c.r[a3], g.read32(self));
    set32(c.r[a3], g.read32(c.r[a3].w[0] + 12u));
    set32(c.r[a2], c.r[a2].w[0] - c.r[a3].w[0]);
    g.write32(c.r[a3].w[0] + 20u, c.r[a2].w[0]);
    set32(c.r[a2], g.read32(self));
    set32(c.r[a1], c.r[a1].w[0] - c.r[a2].w[0]);
    g.write32(c.r[a2].w[0] + 356u, c.r[a1].w[0]);
    set32(c.r[a1], g.read32(self + 4u));
    set32(c.r[a0], c.r[a0].w[0] - c.r[a1].w[0]);
    g.write32(c.r[a1].w[0] + 280u, c.r[a0].w[0]);
    set32(c.r[a0], g.read32(self + 8u));
    set32(c.r[v1], c.r[v1].w[0] - c.r[a0].w[0]);
    g.write32(c.r[a0].w[0] + 416u, c.r[v1].w[0]);
    g.cycles(48);
    g.write32(self + 12u, 0u);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_001D5D50 (self en a0, a1, a2): crea 2 objetos de 7040 bytes en +24, inicia el primero con a1 y el segundo con a2
// (mas los datos del primero) y les llama los metodos +164 (con +32 y +36) y +172.
Task func_001D5D50(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t second = c.r[a2].d[0];
    const std::uint32_t self = c.r[a0].w[0];
    const std::uint64_t first = c.r[a1].d[0];
    std::uint64_t index = 0ull;
    std::uint64_t cursor = c.r[a0].d[0];
    g.cycles(13);
    for (;;) {
        g.cycles(2);
        set32(c.r[a0], 7040u);
        co_await g.invoke(0x00100590u, 0x001D5D8Cu);
        g.cycles(2);
        std::uint64_t object = c.r[v0].d[0];
        if (object != 0ull) {
            c.r[a0].d[0] = object;
            g.cycles(3);
            set32(c.r[a1], 1u);
            co_await g.invoke(0x001FAC30u, 0x001D5E74u);
            g.cycles(2);
            co_await g.loop(0x001D5D98u);
        } else {
            g.cycles(1);
        }
        g.cycles(2);
        const bool is_first = index == 0ull;
        g.write32(static_cast<std::uint32_t>(cursor) + 24u, static_cast<std::uint32_t>(object));
        if (!is_first) {
            set32(c.r[a0], g.read32(static_cast<std::uint32_t>(cursor) + 24u));
            g.cycles(3);
            c.r[a1].d[0] = second;
            co_await g.invoke(0x001F96A0u, 0x001D5DACu);
            set32(c.r[v0], g.read32(static_cast<std::uint32_t>(cursor) + 24u));
            object = word(g.read32(c.r[v0].w[0] + 880u));
            g.cycles(4);
            set32(c.r[a0], c.r[sp].w[0] + 112u);
            co_await g.invoke(0x001599B0u, 0x001D5DBCu);
            c.f[12] = g.read32(c.r[gp].w[0] - 31884u);
            g.cycles(3);
            c.r[a0].d[0] = c.r[v0].d[0];
            co_await g.invoke(0x00322BF0u, 0x001D5DC8u);
            c.r[a1].d[0] = c.r[v0].d[0];
            set32(c.r[a0], c.r[sp].w[0] + 176u);
            g.cycles(4);
            c.r[a2].d[0] = object;
            co_await g.invoke(0x00322740u, 0x001D5DD8u);
            set32(c.r[a0], c.r[sp].w[0] + 240u);
            g.cycles(3);
            set32(c.r[a1], c.r[sp].w[0] + 176u);
            co_await g.invoke(0x00159950u, 0x001D5DE4u);
            c.r[a0].d[0] = object;
            g.cycles(3);
            c.r[a1].d[0] = c.r[v0].d[0];
            co_await g.invoke(0x00159920u, 0x001D5DF0u);
            g.cycles(2);
        } else {
            set32(c.r[a0], g.read32(static_cast<std::uint32_t>(cursor) + 24u));
            g.cycles(3);
            c.r[a1].d[0] = first;
            co_await g.invoke(0x001F96A0u, 0x001D5E04u);
            g.cycles(1);
        }
        set32(c.r[a0], g.read32(static_cast<std::uint32_t>(cursor) + 24u));
        std::uint32_t target = method_l29(g, c.r[a0].w[0], 276u, 164u);
        g.cycles(5);
        set32(c.r[a1], g.read32(self + 32u));
        co_await g.invoke(target, 0x001D5E1Cu);
        set32(c.r[a0], g.read32(static_cast<std::uint32_t>(cursor) + 24u));
        target = method_l29(g, c.r[a0].w[0], 276u, 164u);
        g.cycles(5);
        set32(c.r[a1], g.read32(self + 36u));
        co_await g.invoke(target, 0x001D5E30u);
        set32(c.r[a0], g.read32(static_cast<std::uint32_t>(cursor) + 24u));
        target = method_l29(g, c.r[a0].w[0], 276u, 172u);
        g.cycles(5);
        set32(c.r[a1], 1u);
        co_await g.invoke(target, 0x001D5E44u);
        set32(c.r[a0], g.read32(static_cast<std::uint32_t>(cursor) + 24u));
        index = word(static_cast<std::uint32_t>(index) + 1u);
        set32(c.r[a1], 1u);
        c.r[v1].d[0] = static_cast<std::int64_t>(index) < 2ll ? 1ull : 0ull;
        g.write8(c.r[a0].w[0] + 1568u, static_cast<std::uint8_t>(c.r[a1].w[0]));
        g.cycles(7);
        cursor = word(static_cast<std::uint32_t>(cursor) + 4u);
        if (c.r[v1].d[0] == 0ull) {
            break;
        }
        co_await g.loop(0x001D5D84u);
    }
    g.cycles(2);
    g.cycles(9);
    co_return c.r[v0].d[0];
}

// FUN_001DF300 (self en a0): despues de 001B6880 reinicia +192..+289, prepara las partes de +304, +352 y +416 con
// vectores del stack y les pone su tabla en +32.
Task func_001DF300(Guest &g) {
    Cpu &c = *g.c;
    g.cycles(6);
    const std::uint64_t self_wide = c.r[a0].d[0];
    const std::uint32_t self = c.r[a0].w[0];
    co_await g.invoke(0x001B6880u, 0x001DF318u);
    const std::uint32_t frame = c.r[sp].w[0];
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x004C0000u);
    std::uint64_t part = word(self + 304u);
    set32(c.r[v0], c.r[v0].w[0] - 592u);
    c.r[a0].d[0] = part;
    g.write32(self + 192u, c.r[v0].w[0]);
    set32(c.r[a1], frame + 80u);
    g.write32(self + 224u, 0u);
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x3F800000u);
    for (std::uint32_t field = 228u; field <= 252u; field += 4u) {
        g.write32(self + field, 0u);
    }
    for (std::uint32_t field = 286u; field <= 289u; ++field) {
        g.write8(self + field, 0u);
    }
    g.write32(frame + 92u, c.r[v0].w[0]);
    g.write32(frame + 80u, 0u);
    g.write32(frame + 84u, 0u);
    g.cycles(24);
    g.write32(frame + 88u, 0u);
    co_await g.invoke(0x00329C10u, 0x001DF378u);
    c.r[v1].sd[0] = static_cast<std::int32_t>(0x004C0000u);
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x3F800000u);
    set32(c.r[v1], c.r[v1].w[0] - 10288u);
    set32(c.r[a1], frame + 64u);
    g.write32(static_cast<std::uint32_t>(part) + 32u, c.r[v1].w[0]);
    set32(c.r[a2], frame + 112u);
    part = word(self + 352u);
    g.write32(frame + 124u, c.r[v0].w[0]);
    c.r[a0].d[0] = part;
    g.write32(frame + 112u, 0u);
    g.write32(frame + 116u, 0u);
    g.write32(frame + 120u, 0u);
    g.write32(frame + 64u, 0u);
    g.write32(frame + 68u, 0u);
    g.write32(frame + 72u, 0u);
    g.cycles(17);
    g.write32(frame + 76u, 0u);
    co_await g.invoke(0x00329B50u, 0x001DF3BCu);
    c.r[v1].sd[0] = static_cast<std::int32_t>(0x004C0000u);
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x3F800000u);
    set32(c.r[v1], c.r[v1].w[0] - 10320u);
    set32(c.r[a1], frame + 48u);
    g.write32(static_cast<std::uint32_t>(part) + 32u, c.r[v1].w[0]);
    set32(c.r[a2], frame + 96u);
    part = word(self + 416u);
    g.write32(frame + 108u, c.r[v0].w[0]);
    c.r[a0].d[0] = part;
    g.write32(frame + 96u, 0u);
    g.write32(frame + 100u, 0u);
    g.write32(frame + 104u, 0u);
    g.write32(frame + 48u, 0u);
    g.write32(frame + 52u, 0u);
    g.write32(frame + 56u, 0u);
    g.cycles(17);
    g.write32(frame + 60u, 0u);
    co_await g.invoke(0x00329B50u, 0x001DF400u);
    c.r[v1].sd[0] = static_cast<std::int32_t>(0x004C0000u);
    c.r[v0].d[0] = self_wide;
    set32(c.r[v1], c.r[v1].w[0] - 10320u);
    g.write32(static_cast<std::uint32_t>(part) + 32u, c.r[v1].w[0]);
    for (const std::uint32_t field : {260u, 256u, 268u, 264u, 196u, 200u, 204u, 208u, 212u, 220u, 216u}) {
        g.write32(self + field, 0u);
    }
    g.cycles(20);
    co_return c.r[v0].d[0];
}

// FUN_0027F7B0 (self en a0, a1, a2, a3, f12): con +2231 y +2236 en cero guarda los argumentos en +1992..+2004, prepara el
// bloque +17428 de a1 y de a2 (llamando a 00295660 por cada uno) y llama a 002940A0.
Task battle_start_bba_scene_0027F7B0(Guest &g) {
    Cpu &c = *g.c;
    c.r[v1].d[0] = g.read8(c.r[a0].w[0] + 2231u);
    g.cycles(8);
    const std::uint32_t self = c.r[a0].w[0];
    if (c.r[v1].d[0] == 0ull) {
        c.r[v1].d[0] = g.read8(self + 2236u);
        g.cycles(3);
        if (c.r[v1].d[0] == 0ull) {
            g.write32(self + combate::escena_atacante, c.r[a1].w[0]);
            c.r[v0].sd[0] = static_cast<std::int32_t>(0x00470000u);
            g.write32(self + combate::escena_victima, c.r[a2].w[0]);
            const std::uint32_t x = g.read32(c.r[v0].w[0] + 176u);
            g.write16(self + combate::escena_variante, static_cast<std::uint16_t>(c.r[a3].w[0]));
            set32(c.r[t0], 1u);
            g.write32(self + 2004u, c.f[12]);
            set32(c.r[a0], 2u);
            g.write8(self + combate::control_bloqueado, static_cast<std::uint8_t>(c.r[t0].w[0]));
            c.r[v1].d[0] = 65535ull;
            g.write16(self, static_cast<std::uint16_t>(c.r[a0].w[0]));
            g.write16(self + combate::paso, 0u);
            g.write32(self + 2208u, 0u);
            c.r[v0].sd[0] = static_cast<std::int32_t>(0x00470000u);
            set32(c.r[a0], g.read32(self + combate::escena_atacante));
            const std::uint32_t y = g.read32(c.r[v0].w[0] + 184u);
            g.write8(c.r[a0].w[0] + 15108u, static_cast<std::uint8_t>(c.r[t0].w[0]));
            c.r[v0].sd[0] = static_cast<std::int32_t>(0x3C230000u);
            set32(c.r[a0], g.read32(self + combate::escena_victima));
            c.r[v0].d[0] |= 55050ull;
            g.write8(c.r[a0].w[0] + 15108u, static_cast<std::uint8_t>(c.r[t0].w[0]));
            const auto fill = [&c, &g, x, y](std::uint32_t block, int flag, int id) {
                g.write16(block + 17428u, static_cast<std::uint16_t>(c.r[id].w[0]));
                set32(c.r[a0], block + 17428u);
                g.write16(block + 17430u, 0u);
                set32(c.r[a0], c.r[a0].w[0] + 48u);
                g.write8(block + 17432u, static_cast<std::uint8_t>(c.r[flag].w[0]));
                g.write32(block + 17436u, 0u);
                g.write32(block + 17440u, 0u);
                g.write32(block + 17444u, x);
                g.write32(block + 17448u, y);
                g.write8(block + 17452u, static_cast<std::uint8_t>(c.r[flag].w[0]));
                g.write32(block + 17456u, c.r[v0].w[0]);
                g.write32(block + 17460u, 0u);
                g.write32(block + 17464u, 0u);
                g.write32(block + 17468u, 0u);
            };
            set32(c.r[a1], g.read32(self + combate::escena_atacante));
            std::uint32_t block = c.r[a1].w[0];
            fill(block, t0, v1);
            g.cycles(38);
            g.write16(block + 17472u, static_cast<std::uint16_t>(c.r[v1].w[0]));
            co_await g.invoke(0x00295660u, 0x0027F87Cu);
            set32(c.r[a2], g.read32(self + combate::escena_victima));
            block = c.r[a2].w[0];
            c.r[a1].d[0] = 65535ull;
            c.r[v0].sd[0] = static_cast<std::int32_t>(0x3C230000u);
            set32(c.r[v1], 1u);
            c.r[v0].d[0] |= 55050ull;
            fill(block, v1, a1);
            g.cycles(21);
            g.write16(block + 17472u, static_cast<std::uint16_t>(c.r[a1].w[0]));
            co_await g.invoke(0x00295660u, 0x0027F8D0u);
            set32(c.r[a0], g.read32(self + combate::escena_atacante));
            c.f[12] = g.read32(self + 2004u);
            c.r[v0].sd[0] = static_cast<std::int32_t>(0x3F800000u);
            c.f[13] = c.r[v0].w[0];
            g.cycles(6);
            c.f[14] = c.f[13];
            co_await g.invoke(0x002940A0u, 0x0027F8E8u);
            g.write8(self + 2230u, 0u);
            g.cycles(2);
        } else {
            g.cycles(2);
        }
    } else {
        g.cycles(1);
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_00276500 (self en a0, a1): destructor de self (ignora self en cero): destruye sus partes de +1140, +836, +544, +276
// y +64 y, con los 16 bits bajos de a1 positivos, libera self con 00100400.
Task func_00276500(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    g.cycles(7);
    const std::uint64_t flags = c.r[a1].d[0];
    if (self != 0ull) {
        c.r[v1].sd[0] = static_cast<std::int32_t>(0x004D0000u);
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x004D0000u);
        set32(c.r[v1], c.r[v1].w[0] - 20656u);
        set32(c.r[v0], c.r[v0].w[0] - 20648u);
        g.write32(base + 56u, c.r[v1].w[0]);
        c.r[v1].sd[0] = static_cast<std::int32_t>(0x004D0000u);
        g.write32(base + 20u, c.r[v0].w[0]);
        set32(c.r[v1], c.r[v1].w[0] - 20636u);
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x004D0000u);
        set32(c.r[v0], c.r[v0].w[0] - 20576u);
        g.write32(base + 36u, c.r[v1].w[0]);
        g.cycles(13);
        g.write32(base + 76u, c.r[v0].w[0]);
        co_await g.invoke(0x00282B40u, 0x00276550u);
        set32(c.r[a0], base + 848u);
        g.cycles(3);
        const bool third = c.r[a0].d[0] != 0ull;
        g.write32(c.r[gp].w[0] - 28968u, 0u);
        if (third) {
            c.r[v0].sd[0] = static_cast<std::int32_t>(0x004D0000u);
            set32(c.r[v0], c.r[v0].w[0] - 20680u);
            g.cycles(4);
            g.write32(base + 1140u, c.r[v0].w[0]);
            co_await g.invoke(0x00289940u, 0x002765F4u);
            g.cycles(2);
            set32(c.r[a0], base + 544u);
            co_await g.loop(0x00276560u);
        } else {
            set32(c.r[a0], base + 544u);
            g.cycles(1);
        }
        g.cycles(2);
        if (c.r[a0].d[0] != 0ull) {
            c.r[v0].sd[0] = static_cast<std::int32_t>(0x004D0000u);
            set32(c.r[v0], c.r[v0].w[0] - 20680u);
            g.cycles(4);
            g.write32(base + 836u, c.r[v0].w[0]);
            co_await g.invoke(0x00289940u, 0x0027660Cu);
            g.cycles(2);
            co_await g.loop(0x00276568u);
        }
        c.r[a1].sd[0] = static_cast<std::int32_t>(0x00270000u);
        set32(c.r[a0], base + 276u);
        set32(c.r[a1], c.r[a1].w[0] + 26208u);
        set32(c.r[a2], 132u);
        g.cycles(6);
        set32(c.r[a3], 2u);
        co_await g.invoke(0x00102030u, 0x00276580u);
        set32(c.r[a0], base + 64u);
        g.cycles(3);
        if (c.r[a0].d[0] != 0ull) {
            c.r[v0].sd[0] = static_cast<std::int32_t>(0x004C0000u);
            set32(c.r[v0], c.r[v0].w[0] - 26048u);
            g.write32(base + 76u, c.r[v0].w[0]);
            const std::uint32_t target = method_l29(g, c.r[a0].w[0], 12u, 20u);
            g.cycles(7);
            co_await g.invoke(target, 0x00276630u);
            set32(c.r[v0], base + 64u);
            g.cycles(3);
            if (c.r[v0].d[0] != 0ull) {
                c.r[v0].sd[0] = static_cast<std::int32_t>(0x004C0000u);
                set32(c.r[v0], c.r[v0].w[0] - 26080u);
                g.cycles(4);
                g.write32(base + 76u, c.r[v0].w[0]);
            }
            co_await g.loop(0x0027658Cu);
        }
        g.cycles(2);
        if (self != 0ull) {
            c.r[v0].sd[0] = static_cast<std::int32_t>(0x004C0000u);
            c.r[v1].sd[0] = static_cast<std::int32_t>(0x004C0000u);
            set32(c.r[v0], c.r[v0].w[0] + 14016u);
            set32(c.r[v1], c.r[v1].w[0] + 14024u);
            g.write32(base + 56u, c.r[v0].w[0]);
            c.r[a0].d[0] = self;
            c.r[v0].sd[0] = static_cast<std::int32_t>(0x004C0000u);
            g.write32(base + 20u, c.r[v1].w[0]);
            set32(c.r[v0], c.r[v0].w[0] + 14036u);
            c.r[a1].d[0] = 0ull;
            g.cycles(12);
            g.write32(base + 36u, c.r[v0].w[0]);
            co_await g.invoke(0x00136DC0u, 0x002765C4u);
        }
        c.r[v0].d[0] = flags << 48;
        c.r[v0].d[0] = static_cast<std::uint64_t>(c.r[v0].sd[0] >> 48);
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            c.r[a0].d[0] = self;
            co_await g.invoke(0x00100400u, 0x002765DCu);
        }
    }
    g.cycles(2);
    c.r[v0].d[0] = self;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_00281080 (self en a0): si el float de 0051170C no es cero, por cada uno de los 2 bloques de self (+276, paso 132) y
// sus 16 entradas (0028A510) llama a 0027F7B0 para las que apuntan a un +16818 igual a gp-30828 o gp-30824; despues pone
// en cero +16992 de todas.
Task battle_check_bba_hits_00281080(Guest &g) {
    Cpu &c = *g.c;
    c.r[v1].sd[0] = static_cast<std::int32_t>(0x00510000u);
    c.f[1] = 0u;
    c.f[0] = g.read32(c.r[v1].w[0] + 5900u);
    fpu_compare(c, fp::key(c.f[1]) == fp::key(c.f[0]));
    g.cycles(13);
    const bool skip = (c.fcr31 & kFpuCondition) != 0u;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    if (!skip) {
        std::uint64_t found = 0ull;
        std::uint64_t side = 0ull;
        g.cycles(2);
        for (;;) {
            c.r[v1].d[0] = side & 65535ull;
            std::uint64_t slot = 0ull;
            set32(c.r[v0], c.r[v1].w[0] << 5);
            set32(c.r[v0], c.r[v0].w[0] + c.r[v1].w[0]);
            set32(c.r[v0], c.r[v0].w[0] << 2);
            set32(c.r[v0], base + c.r[v0].w[0]);
            const std::uint64_t block = word(c.r[v0].w[0] + 276u);
            g.cycles(7);
            for (;;) {
                c.r[v0].d[0] = found & 255ull;
                g.cycles(3);
                if (c.r[v0].d[0] == 0ull) {
                    g.cycles(3);
                    c.r[a0].d[0] = block;
                    c.r[a1].d[0] = slot;
                    co_await g.invoke(0x0028A510u, 0x00281184u);
                    g.cycles(2);
                    if (c.r[v0].d[0] != 0ull) {
                        set32(c.r[a1], g.read32(c.r[v0].w[0] + 16992u));
                        g.cycles(3);
                        if (c.r[a1].d[0] != 0ull) {
                            c.r[a0].d[0] = g.read16(c.r[a1].w[0] + 16818u);
                            c.r[v1].d[0] = g.read16(c.r[gp].w[0] - 30828u);
                            g.cycles(4);
                            bool match = c.r[v1].d[0] == c.r[a0].d[0];
                            if (!match) {
                                c.r[v1].d[0] = g.read16(c.r[gp].w[0] - 30824u);
                                g.cycles(3);
                                match = c.r[v1].d[0] == c.r[a0].d[0];
                                if (match) {
                                    g.cycles(1);
                                }
                            }
                            if (match) {
                                c.r[a3].d[0] = g.read16(c.r[v0].w[0] + 16996u);
                                c.f[12] = g.read32(c.r[v0].w[0] + 17000u);
                                c.r[a0].d[0] = self;
                                g.cycles(5);
                                c.r[a2].d[0] = c.r[v0].d[0];
                                co_await g.invoke(0x0027F7B0u, 0x002811CCu);
                                g.cycles(2);
                                found = 1ull;
                            }
                        }
                    }
                    co_await g.loop(0x002810E8u);
                } else {
                    g.cycles(1);
                }
                set32(c.r[v0], static_cast<std::uint32_t>(slot) + 1u);
                slot = c.r[v0].d[0] & 65535ull;
                c.r[v0].d[0] = static_cast<std::int64_t>(slot) < 16ll ? 1ull : 0ull;
                g.cycles(5);
                if (c.r[v0].d[0] == 0ull) {
                    break;
                }
                co_await g.loop(0x002810D8u);
            }
            set32(c.r[v0], static_cast<std::uint32_t>(side) + 1u);
            side = c.r[v0].d[0] & 65535ull;
            c.r[v0].d[0] = static_cast<std::int64_t>(side) < 2ll ? 1ull : 0ull;
            g.cycles(5);
            if (c.r[v0].d[0] == 0ull) {
                break;
            }
            co_await g.loop(0x002810BCu);
        }
        std::uint64_t other = 0ull;
        g.cycles(1);
        for (;;) {
            c.r[v1].d[0] = other & 65535ull;
            std::uint64_t slot = 0ull;
            set32(c.r[v0], c.r[v1].w[0] << 5);
            set32(c.r[v0], c.r[v0].w[0] + c.r[v1].w[0]);
            set32(c.r[v0], c.r[v0].w[0] << 2);
            set32(c.r[v0], base + c.r[v0].w[0]);
            const std::uint64_t block = word(c.r[v0].w[0] + 276u);
            g.cycles(7);
            for (;;) {
                c.r[a0].d[0] = block;
                g.cycles(3);
                c.r[a1].d[0] = slot;
                co_await g.invoke(0x0028A510u, 0x0028113Cu);
                g.cycles(2);
                if (c.r[v0].d[0] != 0ull) {
                    g.write32(c.r[v0].w[0] + 16992u, 0u);
                    g.cycles(1);
                }
                set32(c.r[v1], static_cast<std::uint32_t>(slot) + 1u);
                slot = c.r[v1].d[0] & 65535ull;
                c.r[v1].d[0] = static_cast<std::int64_t>(slot) < 16ll ? 1ull : 0ull;
                g.cycles(5);
                if (c.r[v1].d[0] == 0ull) {
                    break;
                }
                co_await g.loop(0x00281130u);
            }
            set32(c.r[v1], static_cast<std::uint32_t>(other) + 1u);
            other = c.r[v1].d[0] & 65535ull;
            c.r[v1].d[0] = static_cast<std::int64_t>(other) < 2ll ? 1ull : 0ull;
            g.cycles(5);
            if (c.r[v1].d[0] == 0ull) {
                break;
            }
            co_await g.loop(0x00281114u);
        }
        g.cycles(2);
    }
    g.cycles(8);
    co_return c.r[v0].d[0];
}

// FUN_00281A50 (self en a0): devuelve 1 si las consultas de las partes de self (+128, +132, +1156, +1160 o +1976, +1980 y
// los 2 bloques de +276) responden todas distinto de cero.
Task func_00281A50(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    set32(c.r[a0], g.read32(c.r[a0].w[0] + 128u));
    std::uint32_t target = method_l29(g, c.r[a0].w[0], 12u, 32u);
    g.cycles(11);
    std::uint64_t result = 1ull;
    co_await g.invoke(target, 0x00281A7Cu);
    c.r[v0].d[0] &= 255ull;
    g.cycles(3);
    if (c.r[v0].d[0] == 0ull) {
        result = 0ull;
        g.cycles(1);
    }
    set32(c.r[v0], g.read32(base + 132u));
    set32(c.r[a0], g.read32(c.r[v0].w[0]));
    target = method_l29(g, c.r[a0].w[0], 276u, 28u);
    g.cycles(6);
    co_await g.invoke(target, 0x00281AA4u);
    c.r[v0].d[0] &= 255ull;
    g.cycles(3);
    if (c.r[v0].d[0] == 0ull) {
        result = 0ull;
        g.cycles(1);
    }
    set32(c.r[a0], g.read32(base + 1156u));
    target = method_l29(g, c.r[a0].w[0], 56u, 88u);
    g.cycles(5);
    co_await g.invoke(target, 0x00281AC8u);
    c.r[v0].d[0] &= 255ull;
    g.cycles(3);
    if (c.r[v0].d[0] == 0ull) {
        result = 0ull;
        g.cycles(1);
    }
    set32(c.r[a0], g.read32(base + 1160u));
    g.cycles(3);
    if (c.r[a0].d[0] != 0ull) {
        target = method_l29(g, c.r[a0].w[0], 56u, 124u);
        g.cycles(4);
        co_await g.invoke(target, 0x00281AF4u);
        c.r[v0].d[0] &= 255ull;
        g.cycles(3);
        if (c.r[v0].d[0] == 0ull) {
            g.cycles(2);
            result = 0ull;
        }
    }
    set32(c.r[a0], g.read32(base + 1976u));
    target = method_l29(g, c.r[a0].w[0], 56u, 120u);
    g.cycles(5);
    co_await g.invoke(target, 0x00281B98u);
    c.r[v0].d[0] &= 255ull;
    g.cycles(3);
    if (c.r[v0].d[0] == 0ull) {
        g.cycles(2);
        result = 0ull;
    }
    co_await g.loop(0x00281B08u);
    set32(c.r[a0], g.read32(base + 1980u));
    target = method_l29(g, c.r[a0].w[0], 192u, 68u);
    g.cycles(5);
    co_await g.invoke(target, 0x00281B1Cu);
    c.r[v0].d[0] &= 255ull;
    g.cycles(3);
    if (c.r[v0].d[0] == 0ull) {
        result = 0ull;
        g.cycles(1);
    }
    std::uint64_t side = 0ull;
    g.cycles(1);
    for (;;) {
        c.r[v1].d[0] = side & 65535ull;
        set32(c.r[v0], c.r[v1].w[0] << 5);
        set32(c.r[v0], c.r[v0].w[0] + c.r[v1].w[0]);
        set32(c.r[v0], c.r[v0].w[0] << 2);
        set32(c.r[v0], base + c.r[v0].w[0]);
        target = method_l29(g, c.r[v0].w[0], 288u, 44u);
        g.cycles(9);
        set32(c.r[a0], c.r[v0].w[0] + 276u);
        co_await g.invoke(target, 0x00281B54u);
        c.r[v0].d[0] &= 255ull;
        g.cycles(3);
        if (c.r[v0].d[0] == 0ull) {
            result = 0ull;
            g.cycles(2);
        }
        set32(c.r[v0], static_cast<std::uint32_t>(side) + 1u);
        side = c.r[v0].d[0] & 65535ull;
        c.r[v0].d[0] = static_cast<std::int64_t>(side) < 2ll ? 1ull : 0ull;
        g.cycles(5);
        if (c.r[v0].d[0] == 0ull) {
            break;
        }
        co_await g.loop(0x00281B30u);
    }
    g.cycles(2);
    c.r[v0].d[0] = result;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_001D6FB0 (self en a0): con +24 en cero borra los miembros +56, +32, +36, +20, +16 y +4 y libera +12; si no, primero
// llama a +168 de los 2 objetos de +24 (con +32 y +36), los borra y sigue igual.
Task func_001D6FB0(Guest &g) {
    Cpu &c = *g.c;
    set32(c.r[v0], g.read32(c.r[a0].w[0] + 24u));
    g.cycles(8);
    const bool busy = c.r[v0].d[0] != 0ull;
    const std::uint32_t base = c.r[a0].w[0];
    std::uint32_t target = 0u;
    if (!busy) {
        set32(c.r[a0], g.read32(base + 56u));
        g.cycles(1);
    } else {
        std::uint64_t index = 0ull;
        std::uint32_t cursor = base;
        g.cycles(2);
        for (;;) {
            set32(c.r[a0], g.read32(cursor + 24u));
            target = method_l29(g, c.r[a0].w[0], 276u, 168u);
            g.cycles(5);
            set32(c.r[a1], g.read32(base + 32u));
            co_await g.invoke(target, 0x001D70C4u);
            set32(c.r[a0], g.read32(cursor + 24u));
            target = method_l29(g, c.r[a0].w[0], 276u, 168u);
            g.cycles(5);
            set32(c.r[a1], g.read32(base + 36u));
            co_await g.invoke(target, 0x001D70D8u);
            set32(c.r[a0], g.read32(cursor + 24u));
            g.cycles(3);
            if (c.r[a0].d[0] != 0ull) {
                target = method_l29(g, c.r[a0].w[0], 276u, 8u);
                g.cycles(4);
                set32(c.r[a1], 1u);
                co_await g.invoke(target, 0x001D70F4u);
                g.cycles(1);
            }
            index = word(static_cast<std::uint32_t>(index) + 1u);
            g.write32(cursor + 24u, 0u);
            c.r[v0].d[0] = static_cast<std::int64_t>(index) < 2ll ? 1ull : 0ull;
            g.cycles(5);
            cursor += 4u;
            if (c.r[v0].d[0] == 0ull) {
                break;
            }
            co_await g.loop(0x001D70B0u);
        }
        g.cycles(2);
        set32(c.r[a0], g.read32(base + 56u));
        co_await g.loop(0x001D6FD4u);
    }
    g.cycles(2);
    if (c.r[a0].d[0] != 0ull) {
        target = method_l29(g, c.r[a0].w[0], 80u, 8u);
        g.cycles(4);
        set32(c.r[a1], 1u);
        co_await g.invoke(target, 0x001D6FECu);
    }
    g.write32(base + 56u, 0u);
    g.cycles(4);
    if (member_to_delete_l29(g, base + 32u, 32u, 8u, target)) co_await g.invoke(target, 0x001D700Cu);
    g.write32(base + 32u, 0u);
    g.cycles(4);
    if (member_to_delete_l29(g, base + 36u, 32u, 8u, target)) co_await g.invoke(target, 0x001D702Cu);
    g.write32(base + 36u, 0u);
    c.r[a1].sd[0] = static_cast<std::int32_t>(0x001D0000u);
    set32(c.r[a0], g.read32(base + 12u));
    g.cycles(5);
    set32(c.r[a1], c.r[a1].w[0] + 13856u);
    co_await g.invoke(0x00101F90u, 0x001D7040u);
    g.write32(base + 12u, 0u);
    g.cycles(4);
    if (member_to_delete_l29(g, base + 20u, 8u, 8u, target)) co_await g.invoke(target, 0x001D7060u);
    g.write32(base + 20u, 0u);
    g.cycles(4);
    if (member_to_delete_l29(g, base + 16u, 8u, 8u, target)) co_await g.invoke(target, 0x001D7080u);
    g.write32(base + 16u, 0u);
    g.cycles(4);
    if (member_to_delete_l29(g, base + 4u, 16u, 8u, target)) co_await g.invoke(target, 0x001D70A0u);
    g.cycles(2);
    g.write32(base + 4u, 0u);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_0027A8A0 (self en a0): borra los miembros de self: +140, los 32 de +288 y +160 (del ultimo al primero), +144, +148,
// +14824 y +14828, con 001363C0 en el medio.
Task func_0027A8A0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = c.r[a0].w[0];
    std::uint32_t target = 0u;
    set32(c.r[a0], g.read32(c.r[a0].w[0] + 140u));
    g.cycles(10);
    if (c.r[a0].d[0] != 0ull) {
        g.cycles(2);
        target = method_l29(g, c.r[a0].w[0], 56u, 44u);
        g.cycles(4);
        set32(c.r[a1], 1u);
        co_await g.invoke(target, 0x0027A8E0u);
        g.write32(base + 140u, 0u);
        g.cycles(1);
    }
    g.write32(base + 132u, 0u);
    std::uint64_t index = 0ull;
    g.cycles(2);
    for (;;) {
        set32(c.r[v1], 31u);
        c.r[v0].d[0] = index & 65535ull;
        set32(c.r[v0], c.r[v1].w[0] - c.r[v0].w[0]);
        c.r[v0].d[0] &= 65535ull;
        set32(c.r[v0], c.r[v0].w[0] << 2);
        const std::uint32_t entry = base + c.r[v0].w[0];
        set32(c.r[a0], g.read32(entry + 288u));
        g.cycles(9);
        if (c.r[a0].d[0] != 0ull) {
            g.cycles(2);
            target = method_l29(g, c.r[a0].w[0], 56u, 44u);
            g.cycles(4);
            set32(c.r[a1], 1u);
            co_await g.invoke(target, 0x0027A928u);
            g.write32(entry + 288u, 0u);
            g.cycles(2);
        }
        set32(c.r[a0], g.read32(entry + 160u));
        g.cycles(3);
        if (c.r[a0].d[0] != 0ull) {
            g.cycles(2);
            target = method_l29(g, c.r[a0].w[0], 12u, 8u);
            g.cycles(4);
            set32(c.r[a1], 1u);
            co_await g.invoke(target, 0x0027A954u);
            g.cycles(1);
            g.write32(entry + 160u, 0u);
            g.cycles(2);
        }
        set32(c.r[v0], static_cast<std::uint32_t>(index) + 1u);
        index = c.r[v0].d[0] & 65535ull;
        c.r[v0].d[0] = static_cast<std::int64_t>(index) < 32ll ? 1ull : 0ull;
        g.cycles(5);
        if (c.r[v0].d[0] == 0ull) {
            break;
        }
        co_await g.loop(0x0027A8ECu);
    }
    g.cycles(2);
    g.write32(base + 60u, 0u);
    co_await g.invoke(0x001363C0u, 0x0027A97Cu);
    g.write8(c.r[v0].w[0] + 28u, 0u);
    g.cycles(4);
    if (member_to_delete_l29(g, base + 144u, 56u, 44u, target)) co_await g.invoke(target, 0x0027A99Cu);
    g.write32(base + 144u, 0u);
    g.cycles(4);
    if (member_to_delete_l29(g, base + 148u, 56u, 44u, target)) co_await g.invoke(target, 0x0027A9BCu);
    g.write32(base + 148u, 0u);
    g.cycles(4);
    if (member_to_delete_l29(g, base + 14824u, 56u, 44u, target)) co_await g.invoke(target, 0x0027A9DCu);
    g.write32(base + 14824u, 0u);
    g.cycles(4);
    if (member_to_delete_l29(g, base + 14828u, 56u, 44u, target)) co_await g.invoke(target, 0x0027A9FCu);
    g.write32(base + 14828u, 0u);
    g.cycles(8);
    co_return c.r[v0].d[0];
}

// FUN_00283420 (self en a0): arma el objeto (tablas, campos en cero, partes en +276, +544, +848, +1164 y los dos bloques
// de 80 bytes de +2032) y lo guarda en gp-28968.
Task func_00283420(Guest &g) {
    Cpu &c = *g.c;
    set32(c.r[a1], 2048u);
    g.cycles(7);
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    co_await g.invoke(0x00136ED0u, 0x0028343Cu);
    c.r[v1].sd[0] = static_cast<std::int32_t>(0x004C0000u);
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x004C0000u);
    set32(c.r[v1], c.r[v1].w[0] + 14016u);
    c.r[a0].sd[0] = static_cast<std::int32_t>(0x004C0000u);
    g.write32(base + 56u, c.r[v1].w[0]);
    set32(c.r[v0], c.r[v0].w[0] + 14024u);
    c.r[v1].sd[0] = static_cast<std::int32_t>(0x004C0000u);
    g.write32(base + 20u, c.r[v0].w[0]);
    set32(c.r[v1], c.r[v1].w[0] + 14036u);
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x004C0000u);
    g.write32(base + 36u, c.r[v1].w[0]);
    c.r[t2].sd[0] = static_cast<std::int32_t>(0x004D0000u);
    set32(c.r[v0], c.r[v0].w[0] - 26080u);
    g.write16(base + combate::paso, 0u);
    g.write32(base + 76u, c.r[v0].w[0]);
    c.r[t1].sd[0] = static_cast<std::int32_t>(0x004D0000u);
    g.write32(base + 64u, 0u);
    c.r[v1].sd[0] = static_cast<std::int32_t>(0x004D0000u);
    g.write32(base + 68u, 0u);
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x004D0000u);
    set32(c.r[a0], c.r[a0].w[0] - 26048u);
    g.write32(base + 72u, 0u);
    g.write32(base + 76u, c.r[a0].w[0]);
    c.r[a1].sd[0] = static_cast<std::int32_t>(0x00290000u);
    c.r[a2].sd[0] = static_cast<std::int32_t>(0x3F800000u);
    g.write32(base + 80u, 0u);
    g.write32(base + 84u, c.r[a2].w[0]);
    set32(c.r[t2], c.r[t2].w[0] - 20656u);
    g.write32(base + combate::dt, 0u);
    c.r[a2].sd[0] = static_cast<std::int32_t>(0x00270000u);
    g.write32(base + 92u, 0u);
    set32(c.r[t1], c.r[t1].w[0] - 20648u);
    g.write32(base + 104u, 0u);
    set32(c.r[v1], c.r[v1].w[0] - 20636u);
    g.write32(base + 100u, 0u);
    set32(c.r[v0], c.r[v0].w[0] - 20576u);
    g.write8(base + 96u, 0u);
    set32(c.r[a0], base + combate::equipos);
    g.write32(base + 56u, c.r[t2].w[0]);
    set32(c.r[a1], c.r[a1].w[0] - 22224u);
    g.write32(base + 20u, c.r[t1].w[0]);
    set32(c.r[a2], c.r[a2].w[0] + 26208u);
    g.write32(base + 36u, c.r[v1].w[0]);
    set32(c.r[a3], 132u);
    g.write32(base + 76u, c.r[v0].w[0]);
    set32(c.r[t0], 2u);
    for (std::uint32_t off = 112u; off <= 132u; off += 4u) g.write32(base + off, 0u);
    g.cycles(54);
    g.write32(base + 136u, 0u);
    co_await g.invoke(0x001020B0u, 0x00283514u);
    g.cycles(2);
    set32(c.r[a0], base + combate::camara_pelea);
    co_await g.invoke(0x00289950u, 0x0028351Cu);
    g.cycles(2);
    set32(c.r[a0], base + 848u);
    co_await g.invoke(0x00289950u, 0x00283524u);
    g.write32(base + 1152u, 0u);
    set32(c.r[a0], base + 1164u);
    g.write32(base + combate::hud, 0u);
    g.cycles(5);
    g.write32(base + 1160u, 0u);
    co_await g.invoke(0x0028BEA0u, 0x00283538u);
    g.write32(base + 1976u, 0u);
    c.r[v0].d[0] = 65535ull;
    g.write32(base + 1980u, 0u);
    std::uint64_t block = word(base + 2032u);
    g.write32(base + 1984u, 0u);
    g.write32(base + 1988u, 0u);
    g.write32(base + combate::escena_atacante, 0u);
    g.write32(base + combate::escena_victima, 0u);
    g.write16(base + combate::escena_variante, static_cast<std::uint16_t>(c.r[v0].w[0]));
    g.write32(base + combate::ganador, 0u);
    g.write32(base + combate::perdedor, 0u);
    g.cycles(11);
    for (;;) {
        g.cycles(2);
        c.r[a0].d[0] = block;
        co_await g.invoke(0x00322CE0u, 0x0028356Cu);
        block = word(static_cast<std::uint32_t>(block) + 80u);
        set32(c.r[v0], base + 2192u);
        c.r[v0].d[0] = block < c.r[v0].d[0] ? 1ull : 0ull;
        g.cycles(5);
        if (c.r[v0].d[0] == 0ull) {
            break;
        }
        co_await g.loop(0x00283564u);
    }
    g.write32(base + 2196u, 0u);
    c.r[v0].d[0] = self;
    g.write32(base + 2248u, 0u);
    g.write32(base + 2252u, 0u);
    g.write32(base + 2256u, 0u);
    g.write32(base + 2260u, 0u);
    g.write32(c.r[gp].w[0] - 28968u, base);
    g.cycles(12);
    co_return c.r[v0].d[0];
}

// FUN_0028A6D0 (self en a0): a cada uno de los 16 objetos de +64 le llama +56, lo saca de self (+44, casilla y +128),
// despues desengancha self de la lista de su duenio y llama 00338220.
Task func_0028A6D0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    std::uint64_t index = 0ull;
    std::uint64_t object = 0ull;
    std::uint64_t found = 0ull;
    std::uint32_t slot = 0u;
    std::uint32_t target = 0u;
    g.cycles(9);
    for (;;) {
        c.r[v0].d[0] = index & 65535ull;
        set32(c.r[v0], c.r[v0].w[0] << 2);
        set32(c.r[v0], base + c.r[v0].w[0]);
        object = word(g.read32(c.r[v0].w[0] + 64u));
        g.cycles(6);
        slot = c.r[v0].w[0] + 64u;
        if (object != 0ull) {
            target = method_l29(g, static_cast<std::uint32_t>(object), 12u, 56u);
            g.cycles(4);
            c.r[a0].d[0] = object;
            co_await g.invoke(target, 0x0028A71Cu);
            c.r[v1].d[0] = 0ull;
            g.cycles(1);
            for (;;) {
                c.r[v0].d[0] = c.r[v1].d[0] & 65535ull;
                set32(c.r[v0], c.r[v0].w[0] << 2);
                set32(c.r[v0], base + c.r[v0].w[0]);
                set32(c.r[v0], g.read32(c.r[v0].w[0] + 64u));
                g.cycles(6);
                if (c.r[v0].d[0] == object) {
                    c.r[v0].d[0] = c.r[v1].d[0] << 48;
                    g.cycles(3);
                    c.r[v0].sd[0] = c.r[v0].sd[0] >> 48;
                    break;
                }
                set32(c.r[v0], c.r[v1].w[0] + 1u);
                c.r[v1].d[0] = c.r[v0].d[0] & 65535ull;
                c.r[v0].d[0] = c.r[v1].sd[0] < 16ll ? 1ull : 0ull;
                g.cycles(5);
                if (c.r[v0].d[0] == 0ull) {
                    set32(c.r[v0], 0u - 1u);
                    g.cycles(1);
                    break;
                }
                co_await g.loop(0x0028A720u);
            }
            found = c.r[v0].d[0] << 48;
            found = static_cast<std::uint64_t>(static_cast<std::int64_t>(found) >> 48);
            set32(c.r[v0], 0u - 1u);
            g.cycles(5);
            if (found != c.r[v0].d[0]) {
                set32(c.r[v0], static_cast<std::uint32_t>(found) << 2);
                set32(c.r[v0], base + c.r[v0].w[0]);
                g.cycles(4);
                g.write32(c.r[v0].w[0] + 64u, 0u);
                co_await g.loop(0x0028A778u);
            } else {
                g.cycles(1);
            }
            set32(c.r[a1], static_cast<std::uint32_t>(object) + 60u);
            g.cycles(3);
            set32(c.r[a0], base + 44u);
            co_await g.invoke(0x00338160u, 0x0028A784u);
            c.r[v0].sd[0] = static_cast<std::int16_t>(g.read16(base + 128u));
            g.cycles(3);
            if (found == c.r[v0].d[0]) {
                set32(c.r[v0], 0u - 1u);
                g.cycles(3);
                g.write16(base + 128u, static_cast<std::uint16_t>(c.r[v0].w[0]));
                co_await g.loop(0x0028A790u);
            }
            g.write32(slot, 0u);
            g.cycles(2);
        }
        set32(c.r[v0], static_cast<std::uint32_t>(index) + 1u);
        index = c.r[v0].d[0] & 65535ull;
        c.r[v0].d[0] = static_cast<std::int64_t>(index) < 16ll ? 1ull : 0ull;
        g.cycles(5);
        if (c.r[v0].d[0] == 0ull) {
            break;
        }
        co_await g.loop(0x0028A6F4u);
    }
    set32(c.r[v0], 0u - 1u);
    g.write16(base + 128u, static_cast<std::uint16_t>(c.r[v0].w[0]));
    set32(c.r[v0], g.read32(base));
    g.cycles(5);
    if (c.r[v0].d[0] != 0ull) {
        set32(c.r[v1], c.r[v0].w[0] + 8u);
        set32(c.r[v0], g.read32(c.r[v0].w[0] + 8u));
        g.cycles(4);
        if (c.r[v0].d[0] == self) {
            set32(c.r[v0], g.read32(base + 4u));
            g.cycles(3);
            const bool next = c.r[v0].d[0] != 0ull;
            g.cycles(2);
            g.write32(c.r[v1].w[0], next ? c.r[v0].w[0] : 0u);
        } else {
            set32(c.r[v1], c.r[v0].w[0] + 4u);
            set32(c.r[v0], g.read32(c.r[v0].w[0] + 4u));
            g.cycles(4);
            if (c.r[v0].d[0] == self) {
                set32(c.r[v0], g.read32(base + 4u));
                g.cycles(1);
            } else {
                for (;;) {
                    set32(c.r[v1], c.r[v0].w[0] + 4u);
                    set32(c.r[v0], g.read32(c.r[v0].w[0] + 4u));
                    g.cycles(7);
                    if (c.r[v0].d[0] == self) {
                        break;
                    }
                    co_await g.loop(0x0028A7E0u);
                }
                g.cycles(2);
                set32(c.r[v0], g.read32(base + 4u));
            }
            g.write32(c.r[v1].w[0], c.r[v0].w[0]);
            g.cycles(1);
        }
    }
    g.write32(base + 4u, 0u);
    set32(c.r[a0], base + 44u);
    g.cycles(4);
    g.write32(base, 0u);
    co_await g.invoke(0x00338220u, 0x0028A85Cu);
    g.cycles(8);
    co_return c.r[v0].d[0];
}

// FUN_001D6720 (self en a0): descuenta el paso de 0x510000+5904 a los contadores +80, +92 y +96, llama 001D6050 y, segun
// +80 y +84, llama 001D64B0 o el sonido 774 y la llamada de +40; devuelve 0 si termino.
Task func_001D6720(Guest &g) {
    Cpu &c = *g.c;
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x00510000u);
    c.f[0] = 0u;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    c.f[2] = g.read32(c.r[v0].w[0] + 5904u);
    std::uint64_t result = 1ull;
    std::uint32_t target = 0u;
    c.f[1] = g.read32(c.r[a0].w[0] + 80u);
    c.f[1] = fp::ee::sub(c.fcr31, c.f[1], c.f[2]);
    g.write32(c.r[a0].w[0] + 80u, c.f[1]);
    c.f[1] = g.read32(c.r[a0].w[0] + 96u);
    c.f[1] = fp::ee::sub(c.fcr31, c.f[1], c.f[2]);
    fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
    g.cycles(17);
    const bool expired = (c.fcr31 & kFpuCondition) != 0;
    g.write32(c.r[a0].w[0] + 96u, c.f[1]);
    if (expired) {
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x41400000u);
        g.cycles(3);
        g.write32(base + 96u, c.r[v0].w[0]);
        co_await g.loop(0x001D6764u);
    }
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x00510000u);
    c.r[a0].d[0] = self;
    c.f[1] = g.read32(base + 92u);
    c.f[0] = g.read32(c.r[v0].w[0] + 5904u);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
    g.cycles(7);
    g.write32(base + 92u, c.f[0]);
    co_await g.invoke(0x001D6050u, 0x001D6780u);
    c.f[0] = g.read32(base + 80u);
    c.f[2] = 0u;
    fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[2]));
    g.cycles(6);
    if (!(c.fcr31 & kFpuCondition)) {
        c.f[1] = g.read32(base + 84u);
        c.r[v0].d[0] = word(0x3F7D70A4u);
        c.f[0] = c.r[v0].w[0];
        fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
        g.cycles(8);
        if (c.fcr31 & kFpuCondition) {
            fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[2]));
            g.cycles(3);
            if (!(c.fcr31 & kFpuCondition)) {
                g.cycles(2);
                c.r[a0].d[0] = self;
                co_await g.invoke(0x001D64B0u, 0x001D67CCu);
                g.cycles(2);
                c.r[v0].d[0] = result;
                goto leave;
            }
        }
    }
    c.f[1] = g.read32(base + 84u);
    c.f[0] = 0u;
    fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
    g.cycles(6);
    set32(c.r[v0], 1u);
    if (!(c.fcr31 & kFpuCondition)) {
        c.r[v0].d[0] = 0ull;
        g.cycles(1);
    }
    c.r[v0].d[0] = c.r[v0].d[0] ^ 1ull;
    c.r[v0].d[0] = c.r[v0].d[0] & 255ull;
    set32(c.r[v0], c.r[v0].w[0] << 2);
    set32(c.r[v0], c.r[v0].w[0] + base);
    set32(c.r[a0], g.read32(c.r[v0].w[0] + 24u));
    g.cycles(7);
    set32(c.r[a1], 774u);
    co_await g.invoke(0x00155A50u, 0x001D680Cu);
    set32(c.r[a0], g.read32(base + 40u));
    g.cycles(3);
    if (c.r[a0].d[0] != 0ull) {
        target = g.read32(c.r[a0].w[0] + 56u);
        set32(c.r[a1], 42u);
        set32(c.r[a3], g.read32(base + 48u));
        c.r[a2].d[0] = 0ull;
        target = g.read32(target + 128u);
        g.cycles(7);
        c.r[t0].d[0] = 0ull;
        co_await g.invoke(target, 0x001D6834u);
        g.cycles(2);
        if (c.r[v0].d[0] != 0ull) {
            target = g.read32(c.r[v0].w[0] + 144u);
            c.r[a0].d[0] = c.r[v0].d[0];
            target = g.read32(target + 96u);
            g.cycles(5);
            set32(c.r[a1], base + 64u);
            co_await g.invoke(target, 0x001D6850u);
        }
    }
    set32(c.r[v0], g.read32(base + 56u));
    set32(c.r[v0], g.read32(c.r[v0].w[0]));
    g.cycles(4);
    set32(c.r[a0], g.read32(c.r[v0].w[0] + 256u));
    co_await g.invoke(0x0013EE30u, 0x001D6860u);
    set32(c.r[a3], 1u);
    g.cycles(3);
    if (c.r[v0].d[0] == c.r[a3].d[0]) {
        result = 0ull;
        g.cycles(1);
    } else {
        set32(c.r[a0], g.read32(base + 56u));
        set32(c.r[a1], c.r[gp].w[0] - 31896u);
        g.cycles(4);
        set32(c.r[a2], c.r[gp].w[0] - 31892u);
        co_await g.invoke(0x0015A210u, 0x001D6898u);
        g.cycles(2);
        co_await g.invoke(0x001363C0u, 0x001D68A0u);
        set32(c.r[a0], g.read32(base + 56u));
        target = method_l29(g, c.r[a0].w[0], 80u, 16u);
        g.cycles(5);
        set32(c.r[a1], g.read32(c.r[v0].w[0] + 12u));
        co_await g.invoke(target, 0x001D68B4u);
        g.cycles(2);
        result = 0ull;
        co_await g.loop(0x001D6870u);
    }
    c.r[v0].d[0] = result;
    g.cycles(1);
leave:
    g.cycles(2);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_001D3F50 (self en a0): devuelve 1 si el pedido de +224 termino (con estado 4 borra el de +12) y las partes +216,
// +228, +232, +240 y 001AFBF0 estan listas.
Task func_001D3F50(Guest &g) {
    Cpu &c = *g.c;
    std::uint64_t self = 0ull;
    std::uint32_t base = 0u;
    std::uint32_t request = 0u;
    std::uint32_t target = 0u;
    request = g.read32(c.r[a0].w[0] + 224u);
    g.cycles(7);
    self = c.r[a0].d[0];
    base = static_cast<std::uint32_t>(self);
    if (request == 0u) goto parts;
    set32(c.r[a0], g.read32(request + 12u));
    g.cycles(3);
    if (c.r[a0].d[0] == 0ull) goto second;
    g.cycles(2);
    co_await g.invoke(0x0025D9F0u, 0x001D3F80u);
    g.cycles(2);
    if (c.r[v0].d[0] != 0ull) goto arrived;
    g.cycles(2);
    c.r[v0].d[0] = 0ull;
    goto check;
second:
    set32(c.r[a0], g.read32(request + 8u));
    g.cycles(3);
    if (c.r[a0].d[0] == 0ull) goto none;
    target = method_l29(g, c.r[a0].w[0], 16u, 28u);
    g.cycles(4);
    co_await g.invoke(target, 0x001D3FACu);
    g.cycles(2);
    if (c.r[v0].d[0] != 0ull) goto none;
    c.r[v0].d[0] = 0ull;
    g.cycles(1);
check:
    g.cycles(2);
    if (c.r[v0].d[0] != 0ull) goto parts;
    g.cycles(2);
    c.r[v0].d[0] = 0ull;
    goto leave;
none:
    g.cycles(2);
    c.r[v0].d[0] = 1ull;
    co_await g.loop(0x001D3FB8u);
    goto check;
arrived:
    set32(c.r[v0], g.read32(request + 12u));
    set32(c.r[v1], 4u);
    set32(c.r[v0], g.read32(c.r[v0].w[0]));
    g.cycles(3);
    g.write16(c.r[v0].w[0], static_cast<std::uint16_t>(c.r[v1].w[0]));
    set32(c.r[a0], g.read32(request + 12u));
    set32(c.r[v0], g.read32(c.r[a0].w[0]));
    set32(c.r[v0], g.read32(c.r[v0].w[0] + 48u));
    g.cycles(6);
    if (c.r[v0].d[0] != c.r[v1].d[0]) {
        g.cycles(2);
        c.r[v0].d[0] = 0ull;
        co_await g.loop(0x001D3FB8u);
        goto check;
    }
    g.cycles(2);
    if (c.r[a0].d[0] != 0ull) {
        target = method_l29(g, c.r[a0].w[0], 36u, 8u);
        g.cycles(4);
        set32(c.r[a1], 1u);
        co_await g.invoke(target, 0x001D4030u);
    }
    g.cycles(2);
    g.write32(request + 12u, 0u);
    co_await g.loop(0x001D3F90u);
    goto second;
parts:
    set32(c.r[a0], g.read32(base + 216u));
    g.cycles(3);
    if (c.r[a0].d[0] != 0ull) {
        target = method_l29(g, c.r[a0].w[0], 768u, 364u);
        g.cycles(4);
        co_await g.invoke(target, 0x001D3FE4u);
        g.cycles(2);
        if (c.r[v0].d[0] == 0ull) goto failed;
    }
    set32(c.r[v0], g.read32(base + 228u));
    g.cycles(3);
    if (c.r[v0].d[0] != 0ull) {
        set32(c.r[a0], g.read32(c.r[v0].w[0]));
        target = method_l29(g, c.r[a0].w[0], 276u, 28u);
        g.cycles(5);
        co_await g.invoke(target, 0x001D4068u);
        g.cycles(2);
        if (c.r[v0].d[0] == 0ull) goto failed;
    }
    set32(c.r[a0], g.read32(base + 232u));
    g.cycles(3);
    if (c.r[a0].d[0] != 0ull) {
        target = method_l29(g, c.r[a0].w[0], 12u, 32u);
        g.cycles(4);
        co_await g.invoke(target, 0x001D4094u);
        g.cycles(2);
        if (c.r[v0].d[0] == 0ull) goto failed;
    }
    set32(c.r[a0], g.read32(base + 240u));
    g.cycles(3);
    if (c.r[a0].d[0] != 0ull) {
        target = method_l29(g, c.r[a0].w[0], 116u, 20u);
        g.cycles(4);
        co_await g.invoke(target, 0x001D40C0u);
        g.cycles(2);
        if (c.r[v0].d[0] == 0ull) goto failed;
    }
    g.cycles(2);
    c.r[a0].d[0] = self;
    co_await g.invoke(0x001AFBF0u, 0x001D40D8u);
    g.cycles(2);
    if (c.r[v0].d[0] == 0ull) goto failed;
    set32(c.r[v0], 1u);
    g.cycles(1);
    goto leave;
failed:
    g.cycles(2);
    c.r[v0].d[0] = 0ull;
leave:
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_00333410: recorre la lista de ordenes (puntero en +4) hasta un puntero nulo o una orden 9, saltando con FUN_00333520;
// una orden 11 o pasarse del tope anulan el puntero. Despues salta una orden mas y devuelve objeto + 14.
Task func_00333410(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = c.r[a0].w[0];
    g.cycles(4);
    for (;;) {
        set32(c.r[a0], g.read32(object + 4u));
        g.cycles(1);
        for (;;) {
            c.r[v0].d[0] = c.r[a0].d[0] != 0u ? 1u : 0u;
            c.r[v0].d[0] ^= 1u;
            g.cycles(4);
            if (c.r[v0].d[0] != 0u) goto last;
            c.r[v1].d[0] = g.read16(c.r[a0].w[0]);
            set32(c.r[v0], 9u);
            g.cycles(4);
            if (c.r[v1].d[0] == c.r[v0].d[0]) goto last;
            g.cycles(2);
            if (c.r[a0].d[0] == 0u) break;
            set32(c.r[v0], 11u);
            g.cycles(3);
            if (c.r[v1].d[0] == c.r[v0].d[0] || !count_command_l29(g, object)) {
                g.cycles(2);
                g.write32(object + 4u, 0u);
                break;
            }
            skip_command_l29(g, self);
            co_await g.invoke(0x00333520u, 0x00333494u);
            g.cycles(2);
            set32(c.r[a0], g.read32(object + 4u));
            co_await g.loop(0x00333424u);
        }
        co_await g.loop(0x00333420u);
    }
last:
    g.cycles(2);
    if (c.r[a0].d[0] != 0u) {
        c.r[v1].d[0] = g.read16(c.r[a0].w[0]);
        set32(c.r[v0], 11u);
        g.cycles(4);
        if (c.r[v1].d[0] != c.r[v0].d[0] && count_command_l29(g, object)) {
            skip_command_l29(g, self);
            co_await g.invoke(0x00333520u, 0x003334FCu);
            g.cycles(2);
            set32(c.r[v0], object + 14u);
            g.cycles(4);
            co_return c.r[v0].d[0];
        }
        g.write32(object + 4u, 0u);
        g.cycles(1);
    }
    set32(c.r[v0], object + 14u);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_003B2BF0: segun el estado de +0. Con 1, si el metodo +120 del miembro +88 devuelve algo distinto de cero, borra los
// miembros +64 (salvo con +68 puesto), +76, +80, +84 y +88 y llama a FUN_00136940; con otro valor llama a FUN_003B27A0.
// Devuelve v0.
Task func_003B2BF0(Guest &g) {
    Cpu &c = *g.c;
    set32(c.r[v0], 1u);
    c.r[v1].d[0] = g.read16(c.r[a0].w[0]);
    g.cycles(7);
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t object = c.r[a0].w[0];
    if (c.r[v1].d[0] == c.r[v0].d[0]) {
        set32(c.r[a0], g.read32(object + 88u));
        const std::uint32_t poll = method_l29(g, c.r[a0].w[0], 56u, 120u);
        g.cycles(5);
        co_await g.invoke(poll, 0x003B2C30u);
        g.cycles(2);
        if (c.r[v0].d[0] != 0u) {
            set32(c.r[a0], g.read32(object + 64u));
            g.cycles(3);
            if (c.r[a0].d[0] != 0u) {
                c.r[v0].d[0] = g.read8(object + 68u);
                g.cycles(3);
                if (c.r[v0].d[0] == 0u) {
                    g.cycles(2);
                    if (c.r[a0].d[0] != 0u) {
                        const std::uint32_t destroy = method_l29(g, c.r[a0].w[0], 12u, 8u);
                        g.cycles(4);
                        set32(c.r[a1], 1u);
                        co_await g.invoke(destroy, 0x003B2C68u);
                    }
                }
            }
            g.write32(object + 64u, 0u);
            g.cycles(4);
            std::uint32_t destroy = 0;
            if (member_to_delete_l29(g, object + 76u, 16u, 8u, destroy)) co_await g.invoke(destroy, 0x003B2C88u);
            g.write32(object + 76u, 0u);
            g.cycles(3);
            set32(c.r[a0], g.read32(object + 80u));
            co_await g.invoke(0x00100380u, 0x003B2C94u);
            g.write32(object + 80u, 0u);
            g.cycles(3);
            set32(c.r[a0], g.read32(object + 84u));
            co_await g.invoke(0x00100400u, 0x003B2CA0u);
            g.write32(object + 84u, 0u);
            g.cycles(4);
            if (member_to_delete_l29(g, object + 88u, 56u, 44u, destroy)) co_await g.invoke(destroy, 0x003B2CC0u);
            c.r[a0].d[0] = self;
            g.cycles(3);
            g.write32(object + 88u, 0u);
            co_await g.invoke(0x00136940u, 0x003B2CCCu);
            g.cycles(2);
        } else {
            g.cycles(1);
        }
    } else {
        g.cycles(2);
        if (c.r[v1].d[0] != 0u) {
            g.cycles(2);
            c.r[a0].d[0] = self;
        } else {
            c.r[a0].d[0] = self;
            g.cycles(1);
        }
        g.cycles(2);
        co_await g.invoke(0x003B27A0u, 0x003B2CE0u);
        g.cycles(2);
        co_await g.loop(0x003B2CCCu);
        g.cycles(2);
    }
    g.cycles(3);
    co_return c.r[v0].d[0];
}
