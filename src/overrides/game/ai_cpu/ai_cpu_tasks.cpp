// ai_cpu: funciones limpias que llaman a otras del juego (corrutinas con Guest). Lo incluye overrides.cpp; el despacho (start
// con el marco del original), is_clean y los retornos en kCleanReturns estan alla.
// Registros: v0, v1 y f0 quedan como en el original. co_await g.loop(destino) es el punto donde el original salta hacia atras
// (ahi el juego puede cortar la ejecucion).
// Lote 12 (2026-12-14, pc1). Destinos con nombre (config/symbols): ai_control_try_revive_0033B190 y
// ai_control_try_special_0033B880 (F-0149), control_get_fighter_002B15F0 (F-0145), random_next_mt19937_001AF5B0 (F-0153).

namespace {

// Llama a ai_control_try_revive y devuelve su byte bajo. Lo usan los cuatro pasos que siguen (confianza: alta).
template <std::uint32_t Back> Task try_revive_byte(Guest &g) {
    g.cycles(4);
    const std::uint64_t result = co_await g.invoke(0x0033B190u, Back);
    g.cycles(4);
    co_return result & 255u;
}
// FUN_00339A40: paso que solo intenta revivir.
constexpr auto try_revive_step_00339A40 = try_revive_byte<0x00339A50u>;
// FUN_00339BD0: paso que solo intenta revivir.
constexpr auto try_revive_step_00339BD0 = try_revive_byte<0x00339BE0u>;
// FUN_0033A100: paso que solo intenta revivir.
constexpr auto try_revive_step_0033A100 = try_revive_byte<0x0033A110u>;
// FUN_0033A1D0: paso que solo intenta revivir.
constexpr auto try_revive_step_0033A1D0 = try_revive_byte<0x0033A1E0u>;

// Llama a un metodo virtual de a0: la tabla esta en a0+TableAt y el metodo en tabla+Slot. Los argumentos pasan tal cual.
template <std::uint32_t TableAt, std::uint32_t Slot, std::uint32_t Back> Task call_virtual_method(Guest &g) {
    const std::uint32_t table = g.read32(g.arg(0) + TableAt);
    const std::uint32_t method = g.read32(table + Slot);
    g.cycles(6);
    const std::uint64_t result = co_await g.invoke(method, Back);
    g.cycles(3);
    co_return result;
}
// FUN_00339330: metodo +12 de la tabla en +0.
constexpr auto call_method_12_00339330 = call_virtual_method<0u, 12u, 0x00339348u>;
// FUN_00339430: metodo +16 de la tabla en +0.
constexpr auto call_method_16_00339430 = call_virtual_method<0u, 16u, 0x00339448u>;
// FUN_0033A490: metodo +84 de la tabla en +56.
constexpr auto call_method_84_0033A490 = call_virtual_method<56u, 84u, 0x0033A4A8u>;

// FUN_00339A60: toma el luchador del control (control_get_fighter_002B15F0), pone su byte +16960 en 1 y devuelve 1 (v1 queda en 1).
// Que significa ese byte no se sabe. Confianza: alta en lo que hace.
Task set_fighter_byte_16960(Guest &g) {
    g.cycles(4);
    const std::uint64_t fighter = co_await g.invoke(0x002B15F0u, 0x00339A70u);
    g.c->r[v1].d[0] = 1u;
    g.write8(static_cast<std::uint32_t>(fighter) + 16960u, 1u);
    g.cycles(6);
    co_return 1u;
}

// FUN_00339E60, FUN_00339ED0, FUN_00339F40, FUN_00339FB0, FUN_0033A020 (misma forma, `Start` es la direccion de cada una): paso
// de la IA. Si el byte +65 del control es 0, avisa con FUN_00296EF0 al luchador propio; despues intenta revivir y devuelve
// lo que dio. El original tambien comprueba el v0 (siempre 0 aca) antes de revivir. Confianza: alta en lo que hace.
template <std::uint32_t Start> Task notify_then_try_revive(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t control = g.arg(0);
    const std::uint64_t flag = g.read8(static_cast<std::uint32_t>(control) + 65u);
    c.r[v0].d[0] = flag;
    g.cycles(6);
    if (flag == 0u) {
        g.cycles(2);
        const std::uint64_t fighter = co_await g.invoke(0x002B15F0u, Start + 0x38u);
        g.cycles(2);
        co_await g.invoke(0x00296EF0u, Start + 0x40u, static_cast<std::uint64_t>(fighter));
        g.cycles(2);
        c.r[v0].d[0] = 0u;
        co_await g.loop(Start + 0x1Cu);
    } else {
        c.r[v0].d[0] = 0u;
        g.cycles(1);
    }
    c.r[v0].d[0] &= 255u;
    g.cycles(3);
    if (c.r[v0].d[0] == 0u) {
        g.cycles(2);
        const std::uint64_t revived = co_await g.invoke(0x0033B190u, Start + 0x50u, static_cast<std::uint64_t>(control));
        g.cycles(2);
        c.r[v0].d[0] = revived & 255u;
        co_await g.loop(Start + 0x28u);
    }
    g.cycles(2 + 3);
    co_return c.r[v0].d[0];
}
// FUN_00339E60: paso de aviso y revivir.
constexpr auto notify_revive_step_00339E60 = notify_then_try_revive<0x00339E60u>;
// FUN_00339ED0: paso de aviso y revivir.
constexpr auto notify_revive_step_00339ED0 = notify_then_try_revive<0x00339ED0u>;
// FUN_00339F40: paso de aviso y revivir.
constexpr auto notify_revive_step_00339F40 = notify_then_try_revive<0x00339F40u>;
// FUN_00339FB0: paso de aviso y revivir.
constexpr auto notify_revive_step_00339FB0 = notify_then_try_revive<0x00339FB0u>;
// FUN_0033A020: paso de aviso y revivir.
constexpr auto notify_revive_step_0033A020 = notify_then_try_revive<0x0033A020u>;

// FUN_0033A0A0: intenta en orden FUN_0033BAB0, ai_control_try_special y ai_control_try_revive; para en el primero que dio
// distinto de 0 y devuelve su byte. Confianza: alta en lo que hace.
Task try_bab0_special_revive_0033A0A0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t control = g.arg(0);
    g.cycles(5);
    const std::uint64_t first = co_await g.invoke(0x0033BAB0u, 0x0033A0B4u);
    c.r[v0].d[0] = first & 255u;
    g.cycles(3);
    if (c.r[v0].d[0] == 0u) {
        g.cycles(2);
        const std::uint64_t special = co_await g.invoke(0x0033B880u, 0x0033A0DCu, static_cast<std::uint64_t>(control));
        g.cycles(2);
        c.r[v0].d[0] = special & 255u;
        co_await g.loop(0x0033A0C0u);
    }
    c.r[v1].d[0] = c.r[v0].d[0] & 255u;
    g.cycles(3);
    if (c.r[v1].d[0] == 0u) {
        g.cycles(2);
        const std::uint64_t revived = co_await g.invoke(0x0033B190u, 0x0033A0ECu, static_cast<std::uint64_t>(control));
        g.cycles(2);
        c.r[v0].d[0] = revived & 255u;
        co_await g.loop(0x0033A0CCu);
    }
    g.cycles(2 + 3);
    co_return c.r[v0].d[0];
}

// FUN_0033C2B0: un decimal al azar en [0, 1]: random_next_mt19937 sin signo convertido a decimal y dividido por 2^32 (queda en
// f0; v0 queda con 0x4F800000). Confianza: alta.
Task random_unit_float_0033C2B0(Guest &g) {
    Cpu &c = *g.c;
    g.cycles(4);
    co_await g.invoke(0x001AF5B0u, 0x0033C2C0u);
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
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x4F800000u);
    c.f[0] = c.r[v0].w[0];
    c.f[0] = fp::ee::div(c.fcr31, value, c.f[0]);
    g.cycles(8);
    co_return c.r[v0].d[0];
}

// FUN_0033AC30 (Shift 0) y FUN_00339360 (Shift 4, ademas pone en 0 la palabra +196 del control): si el contador +180 del
// control es 0 lo elige de nuevo segun el valor +1078 del luchador propio: menos de 29, FUN_001D8740(+1078) + 19; si no, al
// azar entre 43 y 68 (el original distingue ademas hasta 37 de 38 o mas, pero las dos ramas sortean igual). Siempre deja +178
// en 0xFFFF. Confianza: alta en lo que hace; que es el contador, no.
template <std::uint32_t Start, std::uint32_t Shift> Task choose_counter_180(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t control = g.arg(0);
    const std::uint32_t object = static_cast<std::uint32_t>(control);
    set32(c.r[v1], 0u - 1u);
    if (Shift != 0u) g.write32(object + 196u, 0u);
    g.write16(object + 178u, c.r[v1].w[0]);
    c.r[v1].d[0] = g.read16(object + 180u);
    g.cycles(8 + (Shift != 0u ? 1 : 0));
    if (c.r[v1].d[0] != 0u) {
        g.cycles(2 + 3);
        co_return c.r[v0].d[0];
    }
    g.cycles(2);
    const std::uint64_t fighter = co_await g.invoke(0x002B15F0u, Start + 0x30u + Shift);
    c.r[v1].d[0] = g.read16(static_cast<std::uint32_t>(fighter) + luchador::id_personaje);
    c.r[v0].d[0] = c.r[v1].sd[0] < 29 ? 1u : 0u;
    g.cycles(4);
    if (c.r[v0].d[0] != 0u) {
        g.cycles(2);
        c.r[v0].d[0] = 0u;
        co_await g.loop(Start + 0x58u + Shift);
    } else {
        g.cycles(3);
        if (c.r[v1].sd[0] < 38) {
            g.cycles(2);
            c.r[v0].d[0] = 1u;
        } else {
            c.r[v0].d[0] = 2u;
            g.cycles(1);
        }
    }
    c.r[v0].d[0] &= 0xFFFFu;
    g.cycles(3);
    const bool from_fighter = c.r[v0].d[0] == 0u;
    if (from_fighter) {
        g.cycles(2);
        const std::uint64_t again = co_await g.invoke(0x002B15F0u, Start + 0x6Cu + Shift, static_cast<std::uint64_t>(control));
        g.cycles(2);
        co_await g.invoke(0x001D8740u, Start + 0x74u + Shift,
                          static_cast<std::uint64_t>(g.read16(static_cast<std::uint32_t>(again) + 1078u)));
        c.r[v1].d[0] = c.r[v0].d[0] & 0xFFFFu;
        set32(c.r[v1], c.r[v1].w[0] + 19u);
    } else {
        g.cycles(2);
        co_await g.invoke(0x001AF5B0u, Start + 0x8Cu + Shift);
        set32(c.r[v1], 26u);
        mmi::divu(c, 0, c.r[v0].w[0], c.r[v1].w[0]);
        c.r[v1].d[0] = c.hi.d[0];
        set32(c.r[v1], c.r[v1].w[0] + 43u);
    }
    g.cycles(from_fighter ? 4 : 6);
    g.write16(object + 180u, c.r[v1].w[0]);
    co_await g.loop(Start + 0x20u + Shift);
    g.cycles(2 + 3);
    co_return c.r[v0].d[0];
}
// FUN_0033AC30: elegir el contador +180.
constexpr auto choose_counter_180_0033AC30 = choose_counter_180<0x0033AC30u, 0u>;
// FUN_00339360: elegir el contador +180 y poner en 0 la palabra +196.
constexpr auto choose_counter_180_00339360 = choose_counter_180<0x00339360u, 4u>;

// FUN_0033EFC0: construye el control: despues de FUN_002B19B0 escribe, en orden, los punteros de tabla de cada nivel de clase
// (+116, +80, +56, +20, +36, en varias pasadas; queda el ultimo, el de la clase mas derivada) y pone en 0 +108, +112 y los
// contadores +180..+192. Devuelve a0. Que son las tablas intermedias es inferencia (confianza media); lo que escribe, alta.
Task construct_control_tables(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t object = static_cast<std::uint32_t>(self);
    g.cycles(5);
    co_await g.invoke(0x002B19B0u, 0x0033EFD4u);
    struct Write { std::uint32_t offset, value; };
    static constexpr Write kWrites[] = {
        {116, 0x004CD850u}, {80, 0x004CD740u}, {108, 0}, {112, 0}, {56, 0x004CD950u}, {20, 0x004CD958u}, {36, 0x004CD964u},
        {116, 0x004CDA34u}, {56, 0x004CD860u}, {20, 0x004CD868u}, {36, 0x004CD874u}, {116, 0x004CD944u}};
    for (const Write &w : kWrites) g.write32(object + w.offset, w.value);
    g.write16(object + 180u, 0u);
    g.write32(object + 184u, 0u);
    g.write16(object + 188u, 0u);
    g.write16(object + 190u, 0u);
    g.write16(object + 192u, 0u);
    g.write32(object + 56u, 0x004CD760u);
    g.write32(object + 20u, 0x004CD768u);
    g.write32(object + 36u, 0x004CD774u);
    g.write32(object + 116u, 0x004CD844u);
    c.r[v1].d[0] = 0x004CD844u;
    g.cycles(54);
    co_return self;
}

// FUN_00339950: decide (1 o 0) si conviene actuar. Con f12 <= 0 no. Con el contador +180 entre 70 y 74 mira el decimal +16316
// del luchador: si es menor que 30, si; si no, segun FUN_002B4550 (luchador+16224): sorteo de 2 en 16 si da mas de 150, de 1 en 16 si no. En los otros
// casos, un sorteo de 1 en 16. Confianza: alta en lo que hace; que mide cada valor, no.
Task decide_by_counter_and_chance_00339950(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t control = g.arg(0);
    c.f[0] = 0u;
    fpu_compare(c, fp::key(c.f[12]) <= fp::key(c.f[0]));
    g.cycles(7);
    if ((c.fcr31 & kFpuCondition) != 0) {
        c.r[v0].d[0] = 0u;
        g.cycles(1 + 1 + 3);
        co_return 0u;
    }
    c.r[v1].d[0] = g.read16(static_cast<std::uint32_t>(control) + 180u);
    c.r[v0].d[0] = c.r[v1].sd[0] < 70 ? 1u : 0u;
    g.cycles(4);
    bool in_window = false;
    if (c.r[v0].d[0] == 0u) {
        g.cycles(3);
        in_window = c.r[v1].sd[0] < 75;
    }
    if (in_window) {
        g.cycles(2);
        const std::uint64_t fighter = co_await g.invoke(0x002B15F0u, 0x00339990u);
        const std::uint32_t timer = g.read32(static_cast<std::uint32_t>(fighter) + luchador::estado_vida);
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x41F00000u);
        c.f[0] = c.r[v0].w[0];
        fpu_compare(c, fp::key(timer) < fp::key(c.f[0]));
        g.cycles(7);
        if ((c.fcr31 & kFpuCondition) != 0) {
            g.cycles(2 + 1 + 3);
            set32(c.r[v0], 1u);
            co_return 1u;
        }
        g.cycles(2);
        const std::uint64_t owner = co_await g.invoke(0x002B15F0u, 0x003399D4u, static_cast<std::uint64_t>(control));
        g.cycles(2);
        co_await g.invoke(0x002B4550u, 0x003399DCu, word(static_cast<std::uint32_t>(owner) + 16224u));
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x43160000u);
        fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.r[v0].w[0]));
        g.cycles(6);
        if ((c.fcr31 & kFpuCondition) == 0) {
            g.cycles(2);
            co_await g.invoke(0x001AF5B0u, 0x003399FCu);
            c.r[v0].d[0] &= 15u;
            g.cycles(3);
            c.r[v0].d[0] = c.r[v0].d[0] < 2u ? 1u : 0u;
        } else {
            g.cycles(2);
            co_await g.invoke(0x001AF5B0u, 0x00339A10u);
            c.r[v0].d[0] = (c.r[v0].d[0] & 15u) < 1u ? 1u : 0u;
            g.cycles(3);
        }
        g.cycles(2 + 3);
        co_return c.r[v0].d[0];
    }
    g.cycles(2);
    co_await g.invoke(0x001AF5B0u, 0x003399BCu);
    c.r[v0].d[0] &= 15u;
    g.cycles(4);
    c.r[v0].d[0] = c.r[v0].d[0] < 1u ? 1u : 0u;
    g.cycles(1 + 3);
    co_return c.r[v0].d[0];
}

}  // namespace

// Lote 13 (2026-12-14, pc1): pasos de decision de la maquina. Cada uno prueba acciones en orden y para en la primera que da
// distinto de 0; FUN_0033A120 y
// FUN_0033A4C0 devuelven siempre 0; los demas, el byte de la ultima probada. Los nombres de las acciones son los de config/symbols (F-0145, F-0149).

namespace {

// El tramo comun a estos pasos: si el byte +65 del control no es 0 no ataca (queda 0); si es 0, ai_control_try_attack (y si
// dio distinto de 0, ai_control_pick_attack) y despues ai_control_throw_attack, cuyo byte es el resultado. `attacked`, `picked`
// y `thrown` son los retornos de esas tres llamadas y `back` el destino del salto de vuelta. No devuelve nada: el resultado
// queda en v0 (el que llama sigue en el mismo punto en los dos casos).
#define SS_ATTACK_UNLESS_FLAG(control, attacked, picked, thrown, back)                                         \
    c.r[v0].d[0] = g.read8(static_cast<std::uint32_t>(control) + 65u);                                        \
    g.cycles(3);                                                                                               \
    if (c.r[v0].d[0] == 0u) {                                                                                  \
        g.cycles(2);                                                                                           \
        co_await g.invoke(0x0033C4D0u, attacked, static_cast<std::uint64_t>(control));                         \
        g.cycles(2);                                                                                           \
        if (c.r[v0].d[0] != 0u) {                                                                              \
            g.cycles(2);                                                                                       \
            co_await g.invoke(0x0033BE90u, picked, static_cast<std::uint64_t>(control));                       \
        }                                                                                                      \
        g.cycles(2);                                                                                           \
        co_await g.invoke(0x0033BD80u, thrown, static_cast<std::uint64_t>(control));                           \
        g.cycles(2);                                                                                           \
        c.r[v0].d[0] &= 255u;                                                                                  \
        co_await g.loop(back);                                                                                 \
    } else {                                                                                                   \
        c.r[v0].d[0] = 0u;                                                                                     \
        g.cycles(1);                                                                                           \
    }

// FUN_0033A120: caminar, revivir, atacar, esquivar de costado. Confianza: alta en lo que hace.
Task decide_walk_revive_attack_sidestep_0033A120(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t control = g.arg(0);
    g.cycles(5);
    co_await g.invoke(0x0033E630u, 0x0033A134u);
    c.r[v1].d[0] = c.r[v0].d[0] & 255u;
    g.cycles(3);
    if (c.r[v1].d[0] == 0u) {
        g.cycles(2);
        co_await g.invoke(0x0033B190u, 0x0033A17Cu, static_cast<std::uint64_t>(control));
        g.cycles(2);
        c.r[v1].d[0] = c.r[v0].d[0] & 255u;
        co_await g.loop(0x0033A140u);
    }
    c.r[v0].d[0] = c.r[v1].d[0] & 255u;
    g.cycles(3);
    if (c.r[v0].d[0] == 0u) {
        SS_ATTACK_UNLESS_FLAG(control, 0x0033A18Cu, 0x0033A19Cu, 0x0033A1A4u, 0x0033A15Cu)
        c.r[v1].d[0] = c.r[v0].d[0] & 255u;
        g.cycles(1);
    }
    c.r[v0].d[0] = c.r[v1].d[0] & 255u;
    g.cycles(3);
    if (c.r[v0].d[0] == 0u) {
        g.cycles(3);
        co_await g.invoke(0x0033DA80u, 0x0033A1B8u, static_cast<std::uint64_t>(control), 0);
        g.cycles(2);
        co_await g.loop(0x0033A16Cu);
    }
    g.cycles(2);
    c.r[v0].d[0] = 0u;
    g.cycles(4);
    co_return 0u;
}

// FUN_0033A2F0: cargar cosmos, revivir, atacar, cubrirse, esquivar de costado. Confianza: alta en lo que hace.
Task decide_charge_revive_attack_guard_0033A2F0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t control = g.arg(0);
    g.cycles(5);
    co_await g.invoke(0x0033E760u, 0x0033A304u);
    c.r[v0].d[0] &= 255u;
    g.cycles(3);
    if (c.r[v0].d[0] == 0u) {
        g.cycles(2);
        co_await g.invoke(0x0033B190u, 0x0033A358u, static_cast<std::uint64_t>(control));
        g.cycles(2);
        c.r[v0].d[0] &= 255u;
        co_await g.loop(0x0033A310u);
    }
    c.r[v1].d[0] = c.r[v0].d[0] & 255u;
    g.cycles(3);
    if (c.r[v1].d[0] == 0u) {
        SS_ATTACK_UNLESS_FLAG(control, 0x0033A368u, 0x0033A378u, 0x0033A380u, 0x0033A32Cu)
        c.r[v0].d[0] &= 255u;
        g.cycles(1);
    }
    c.r[v1].d[0] = c.r[v0].d[0] & 255u;
    g.cycles(3);
    if (c.r[v1].d[0] == 0u) {
        g.cycles(2);
        co_await g.invoke(0x0033CFA0u, 0x0033A390u, static_cast<std::uint64_t>(control));
        g.cycles(2);
        c.r[v0].d[0] &= 255u;
        co_await g.loop(0x0033A33Cu);
    }
    c.r[v1].d[0] = c.r[v0].d[0] & 255u;
    g.cycles(3);
    if (c.r[v1].d[0] == 0u) {
        g.cycles(3);
        set32(c.r[a1], 1u);
        co_await g.invoke(0x0033DA80u, 0x0033A3A4u, static_cast<std::uint64_t>(control), 1);
        g.cycles(2);
        c.r[v0].d[0] &= 255u;
        co_await g.loop(0x0033A348u);
    }
    g.cycles(2 + 3);
    co_return c.r[v0].d[0];
}

// FUN_0033A3C0: revivir; segun FUN_0029C120 del luchador, atacar y cubrirse; si nada, carrera (dash). Confianza: alta en lo que
// hace; que comprueba FUN_0029C120, no se sabe.
Task decide_revive_attack_guard_dash_0033A3C0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t control = g.arg(0);
    g.cycles(6);
    co_await g.invoke(0x0033B190u, 0x0033A3D8u);
    std::uint64_t done = c.r[v0].d[0] & 255u;
    g.cycles(3);
    co_await g.invoke(0x002B15F0u, 0x0033A3E4u, static_cast<std::uint64_t>(control));
    g.cycles(2);
    co_await g.invoke(0x0029C120u, 0x0033A3ECu, static_cast<std::uint64_t>(c.r[v0].d[0]));
    g.cycles(2);
    if (c.r[v0].d[0] != 0u) {
        c.r[v0].d[0] = done & 255u;
        g.cycles(3);
        if (c.r[v0].d[0] == 0u) {
            SS_ATTACK_UNLESS_FLAG(control, 0x0033A448u, 0x0033A458u, 0x0033A460u, 0x0033A410u)
            done = c.r[v0].d[0] & 255u;
            g.cycles(1);
        }
        c.r[v0].d[0] = done & 255u;
        g.cycles(3);
        if (c.r[v0].d[0] == 0u) {
            g.cycles(2);
            co_await g.invoke(0x0033CFA0u, 0x0033A428u, static_cast<std::uint64_t>(control));
            done = c.r[v0].d[0] & 255u;
            g.cycles(1);
        }
    }
    c.r[v0].d[0] = done & 255u;
    g.cycles(3);
    if (c.r[v0].d[0] == 0u) {
        g.cycles(2);
        co_await g.invoke(0x0033D720u, 0x0033A470u, static_cast<std::uint64_t>(control));
        g.cycles(2);
        done = c.r[v0].d[0] & 255u;
        co_await g.loop(0x0033A438u);
    }
    g.cycles(2);
    c.r[v0].d[0] = done;
    g.cycles(5);
    co_return done;
}

// FUN_0033A1F0: si el decimal +16868 del luchador no es menor que el global de 0x00470080, FUN_0033CD20; despues cargar cosmos,
// revivir, atacar y usar cosmos. Confianza: alta en lo que hace; que mide el decimal, no.
Task decide_charge_revive_attack_cosmo_0033A1F0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t control = g.arg(0);
    g.cycles(7);
    std::uint64_t done = 0u;
    co_await g.invoke(0x002B15F0u, 0x0033A20Cu);
    const std::uint32_t amount = g.read32(c.r[v0].w[0] + 16868u);
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x00470000u);
    c.f[0] = g.read32(c.r[v0].w[0] + 128u);
    fpu_compare(c, fp::key(amount) < fp::key(c.f[0]));
    g.cycles(6);
    if ((c.fcr31 & kFpuCondition) == 0) {
        g.cycles(2);
        co_await g.invoke(0x0033CD20u, 0x0033A278u, static_cast<std::uint64_t>(control));
        g.cycles(2);
        done = c.r[v0].d[0] & 255u;
        co_await g.loop(0x0033A224u);
    }
    c.r[v0].d[0] = done & 255u;
    g.cycles(3);
    if (c.r[v0].d[0] == 0u) {
        g.cycles(2);
        co_await g.invoke(0x0033E760u, 0x0033A288u, static_cast<std::uint64_t>(control));
        g.cycles(2);
        done = c.r[v0].d[0] & 255u;
        co_await g.loop(0x0033A230u);
    }
    c.r[v0].d[0] = done & 255u;
    g.cycles(3);
    if (c.r[v0].d[0] == 0u) {
        g.cycles(2);
        co_await g.invoke(0x0033B190u, 0x0033A298u, static_cast<std::uint64_t>(control));
        g.cycles(2);
        done = c.r[v0].d[0] & 255u;
        co_await g.loop(0x0033A23Cu);
    }
    c.r[v0].d[0] = done & 255u;
    g.cycles(3);
    if (c.r[v0].d[0] == 0u) {
        SS_ATTACK_UNLESS_FLAG(control, 0x0033A2A8u, 0x0033A2B8u, 0x0033A2C0u, 0x0033A258u)
        done = c.r[v0].d[0] & 255u;
        g.cycles(1);
    }
    c.r[v0].d[0] = done & 255u;
    g.cycles(3);
    if (c.r[v0].d[0] == 0u) {
        g.cycles(2);
        co_await g.invoke(0x0033B530u, 0x0033A2D0u, static_cast<std::uint64_t>(control));
        g.cycles(2);
        done = c.r[v0].d[0] & 255u;
        co_await g.loop(0x0033A268u);
    }
    g.cycles(2);
    c.r[v0].d[0] = done;
    g.cycles(5);
    co_return done;
}
// FUN_0033A4C0: cargar cosmos, caminar, revivir, cubrirse, cosmos, atacar, esquivar de costado y FUN_0033D8B0. Confianza:
// alta en lo que hace.
Task decide_full_list(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t control = g.arg(0);
    g.cycles(5);
    co_await g.invoke(0x0033E760u, 0x0033A4D4u);
    c.r[v1].d[0] = c.r[v0].d[0] & 255u;
    struct Step { std::uint32_t target, back, again; };
    static constexpr Step kSteps[] = {{0x0033E630u, 0x0033A54Cu, 0x0033A4E0u},
                                      {0x0033B190u, 0x0033A55Cu, 0x0033A4ECu},
                                      {0x0033CFA0u, 0x0033A56Cu, 0x0033A4F8u},
                                      {0x0033B530u, 0x0033A57Cu, 0x0033A504u}};
    for (const Step &step : kSteps) {
        g.cycles(3);
        if (c.r[v1].d[0] != 0u) {
            c.r[v0].d[0] = c.r[v1].d[0] & 255u;
            continue;
        }
        c.r[v0].d[0] = 0u;
        g.cycles(2);
        co_await g.invoke(step.target, step.back, static_cast<std::uint64_t>(control));
        g.cycles(2);
        c.r[v1].d[0] = c.r[v0].d[0] & 255u;
        co_await g.loop(step.again);
    }
    c.r[v0].d[0] = c.r[v1].d[0] & 255u;
    g.cycles(3);
    if (c.r[v0].d[0] == 0u) {
        SS_ATTACK_UNLESS_FLAG(control, 0x0033A58Cu, 0x0033A59Cu, 0x0033A5A4u, 0x0033A520u)
        c.r[v1].d[0] = c.r[v0].d[0] & 255u;
        g.cycles(1);
    }
    c.r[v0].d[0] = c.r[v1].d[0] & 255u;
    g.cycles(3);
    if (c.r[v0].d[0] == 0u) {
        g.cycles(3);
        co_await g.invoke(0x0033DA80u, 0x0033A5B8u, static_cast<std::uint64_t>(control), 0);
        g.cycles(2);
        c.r[v1].d[0] = c.r[v0].d[0] & 255u;
        co_await g.loop(0x0033A530u);
    }
    c.r[v0].d[0] = c.r[v1].d[0] & 255u;
    g.cycles(3);
    if (c.r[v0].d[0] == 0u) {
        g.cycles(2);
        co_await g.invoke(0x0033D8B0u, 0x0033A5C8u, static_cast<std::uint64_t>(control));
        g.cycles(2);
        co_await g.loop(0x0033A53Cu);
    }
    g.cycles(2);
    c.r[v0].d[0] = 0u;
    g.cycles(4);
    co_return 0u;
}
// FUN_0033A5E0: cargar cosmos, caminar, revivir, cubrirse, cosmos, atacar (salvo que el byte +65 este puesto) y esquivar de
// costado. Confianza: alta en lo que hace.
Task ai_control_decide_0033A5E0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t control = g.arg(0);
    g.cycles(5);
    co_await g.invoke(0x0033E760u, 0x0033A5F4u);
    c.r[v0].d[0] &= 255u;
    g.cycles(3);
    if (c.r[v0].d[0] == 0u) {
        g.cycles(2);
        co_await g.invoke(0x0033E630u, 0x0033A660u, static_cast<std::uint64_t>(control));
        g.cycles(2);
        c.r[v0].d[0] &= 255u;
        co_await g.loop(0x0033A600u);
    }
    struct Step { std::uint32_t target, back, again; };
    static constexpr Step kSteps[] = {{0x0033B190u, 0x0033A670u, 0x0033A60Cu},
                                      {0x0033CFA0u, 0x0033A680u, 0x0033A618u},
                                      {0x0033B530u, 0x0033A690u, 0x0033A624u}};
    for (const Step &step : kSteps) {
        c.r[v1].d[0] = c.r[v0].d[0] & 255u;
        g.cycles(3);
        if (c.r[v1].d[0] == 0u) {
            g.cycles(2);
            co_await g.invoke(step.target, step.back, static_cast<std::uint64_t>(control));
            g.cycles(2);
            c.r[v0].d[0] &= 255u;
            co_await g.loop(step.again);
        }
    }
    c.r[v1].d[0] = c.r[v0].d[0] & 255u;
    g.cycles(3);
    if (c.r[v1].d[0] == 0u) {
        SS_ATTACK_UNLESS_FLAG(control, 0x0033A6A0u, 0x0033A6B0u, 0x0033A6B8u, 0x0033A640u)
        c.r[v0].d[0] &= 255u;
        g.cycles(1);
    }
    c.r[v1].d[0] = c.r[v0].d[0] & 255u;
    g.cycles(3);
    if (c.r[v1].d[0] == 0u) {
        g.cycles(3);
        co_await g.invoke(0x0033DA80u, 0x0033A6CCu, static_cast<std::uint64_t>(control), 0);
        g.cycles(2);
        c.r[v0].d[0] &= 255u;
        co_await g.loop(0x0033A650u);
    }
    g.cycles(2 + 3);
    co_return c.r[v0].d[0];
}
#undef SS_ATTACK_UNLESS_FLAG

// Destructores de los controles (a1 > 0: ademas libera la memoria con operator_delete). Cada nivel de clase pone sus punteros
// de tabla (+56, +20, +36, +116); los dos ultimos niveles, comunes, llaman antes al metodo +180 de su tabla y el ultimo a
// task_destruct. Devuelven a0. Que son destructores es inferencia por la forma (confianza media); lo que hacen, alta.
struct ClassTables { std::uint32_t at56, at20, at36, at116; };
constexpr ClassTables kTables844{0x004CD760u, 0x004CD768u, 0x004CD774u, 0x004CD844u};
constexpr ClassTables kTables944{0x004CD860u, 0x004CD868u, 0x004CD874u, 0x004CD944u};
constexpr ClassTables kTablesA34{0x004CD950u, 0x004CD958u, 0x004CD964u, 0x004CDA34u};

template <std::uint32_t FirstBack, std::uint32_t SecondBack, std::uint32_t TaskBack, std::uint32_t DeleteBack>
Task destroy_control(Guest &g, const ClassTables *levels, int count) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0), flags = g.arg(1);
    const std::uint32_t object = static_cast<std::uint32_t>(self);
    g.cycles(7);
    if (self != 0u) {
        // v0 y v1 quedan con los punteros que escribe el original.
        for (int i = 0; i < count; ++i) {
            const ClassTables &t = levels[i];
            g.write32(object + 56u, t.at56);
            g.write32(object + 20u, t.at20);
            g.write32(object + 36u, t.at36);
            g.cycles(13);
            g.write32(object + 116u, t.at116);
            c.r[v1].d[0] = t.at36;
            c.r[v0].d[0] = t.at116;
        }
        const auto common = [&](std::uint32_t at56, std::uint32_t at20, std::uint32_t at36) {
            g.write32(object + 56u, at56);
            g.write32(object + 20u, at20);
            g.write32(object + 36u, at36);
            c.r[v1].d[0] = at20;
            c.r[v0].d[0] = at36;
        };
        common(0x004CB7D0u, 0x004CB7D8u, 0x004CB7E4u);
        const std::uint32_t method = g.read32(g.read32(g.arg(0) + 56u) + 180u);
        g.cycles(13);
        co_await g.invoke(method, FirstBack);
        g.cycles(2);
        if (self != 0u) {
            common(0x004CB6E0u, 0x004CB6E8u, 0x004CB6F4u);
            const std::uint32_t second = g.read32(g.read32(object + 56u) + 180u);
            g.cycles(13);
            co_await g.invoke(second, SecondBack, static_cast<std::uint64_t>(self));
            g.cycles(3);
            co_await g.invoke(0x00136DC0u, TaskBack, static_cast<std::uint64_t>(self), 0);
        }
        c.r[v0].d[0] = flags << 48;
        c.r[v0].d[0] = static_cast<std::uint64_t>(c.r[v0].sd[0] >> 48);
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            co_await g.invoke(0x00100400u, DeleteBack, static_cast<std::uint64_t>(self));
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return self;
}
// FUN_0033AD50: destructor del control de la clase con tabla 0x004CDA34.
Task destroy_control_a34(Guest &g) {
    static constexpr ClassTables kLevels[] = {kTablesA34};
    return destroy_control<0x0033ADD4u, 0x0033AE10u, 0x0033AE1Cu, 0x0033AE34u>(g, kLevels, 1);
}
// FUN_0033F0B0: destructor del control de la clase con tabla 0x004CD944.
Task destroy_control_944(Guest &g) {
    static constexpr ClassTables kLevels[] = {kTables944, kTablesA34};
    return destroy_control<0x0033F168u, 0x0033F1A4u, 0x0033F1B0u, 0x0033F1C8u>(g, kLevels, 2);
}
// FUN_00339460: destructor del control de la clase con tabla 0x004CD844.
Task destroy_control_844(Guest &g) {
    static constexpr ClassTables kLevels[] = {kTables844, kTables944, kTablesA34};
    return destroy_control<0x0033954Cu, 0x00339588u, 0x00339594u, 0x003395ACu>(g, kLevels, 3);
}

// El decimal sin signo de v0 (lo que hace el compilador para pasar un u32 a float): deja f0 (y v1 si v0 era negativo) como el
// original y cobra sus ciclos. Devuelve los bits del decimal.
std::uint32_t unsigned_v0_to_float(Guest &g) {
    Cpu &c = *g.c;
    if (c.r[v0].sd[0] >= 0) {
        c.f[0] = c.r[v0].w[0];
        g.cycles(3);
        return fp::cvt_s_w(c.f[0]);
    }
    set32(c.r[v1], c.r[v0].w[0] >> 1);
    c.r[v0].d[0] &= 1u;
    c.r[v1].d[0] |= c.r[v0].d[0];
    c.f[0] = c.r[v1].w[0];
    const std::uint32_t half = fp::cvt_s_w(c.f[0]);
    g.cycles(7);
    return fp::ee::add(c.fcr31, half, half);
}

// Sortea un decimal en [0, 1] (despues de random_next_mt19937) y dice si es menor que el decimal en `limit_address`. Deja v0,
// f0 y la condicion del coprocesador como el original.
bool random_below(Guest &g, std::uint32_t limit_address) {
    Cpu &c = *g.c;
    const std::uint32_t value = unsigned_v0_to_float(g);
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x4F800000u);
    c.f[0] = g.read32(limit_address);
    const std::uint32_t unit = fp::ee::div(c.fcr31, value, c.r[v0].w[0]);
    fpu_compare(c, fp::key(unit) < fp::key(c.f[0]));
    g.cycles(9);
    return (c.fcr31 & kFpuCondition) != 0;
}

// FUN_003395D0: con 1 de 2 sorteos devuelve 0. Si no: 1 si un decimal al azar es menor que +144 del control; si no, 2 si otro
// es menor que +140; si no, 0. Confianza: alta en lo que hace.
Task choose_zero_one_two_003395D0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = static_cast<std::uint32_t>(g.arg(0));
    g.cycles(7);
    std::uint64_t choice = 0u;
    co_await g.invoke(0x001AF5B0u, 0x003395ECu);
    c.r[v0].d[0] &= 1u;
    g.cycles(3);
    if (c.r[v0].d[0] == 0u) {
        g.cycles(2);
        co_await g.invoke(0x001AF5B0u, 0x00339608u);
        g.cycles(2);
        bool below = random_below(g, object + 144u);
        if (below) {
            g.cycles(2);
            choice = 1u;
        } else {
            g.cycles(2);
            co_await g.invoke(0x001AF5B0u, 0x0033966Cu);
            g.cycles(2);
            below = random_below(g, object + 140u);
            if (below) {
                g.cycles(2);
                choice = 2u;
            }
        }
        co_await g.loop(0x003395F8u);
    }
    g.cycles(2);
    c.r[v0].d[0] = choice;
    g.cycles(5);
    co_return choice;
}

// FUN_003396E0: decide (1 o 0) con un sorteo de 1 en N. El tope de N sale de un numero del luchador (+16524) segun el valor
// +180 del control: con 18 o 7, (n+1)/2 + 2; con 6 o 3, n + 2; y N es al azar entre 1 y ese tope. Con otro valor N = 1
// (siempre si). Confianza: alta en lo que hace.
Task decide_by_fighter_value_16524(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t control = g.arg(0);
    // Resto de dividir v0 por `divisor` (queda en v0 y en hi como en el original).
    const auto remainder = [&c](std::uint32_t divisor) {
        mmi::divu(c, 0, c.r[v0].w[0], divisor);
        c.r[v0].d[0] = c.hi.d[0];
    };
    g.cycles(7);
    co_await g.invoke(0x001AF5B0u, 0x003396FCu);
    set32(c.r[v1], 1u);
    remainder(c.r[v1].w[0]);
    set32(c.r[v0], c.r[v0].w[0] + 1u);
    g.cycles(7);
    std::uint64_t range = c.r[v0].d[0] & 0xFFFFu;
    co_await g.invoke(0x002B15F0u, 0x00339718u, static_cast<std::uint64_t>(control));
    const std::uint32_t count = g.read16(c.r[v0].w[0] + 16524u);
    c.r[v1].d[0] = g.read16(static_cast<std::uint32_t>(control) + 180u);
    set32(c.r[v0], 18u);
    g.cycles(5);
    bool halved = c.r[v1].d[0] == 18u, full = false;
    if (!halved) {
        set32(c.r[v0], 7u);
        g.cycles(3);
        halved = c.r[v1].d[0] == 7u;
        if (!halved) {
            set32(c.r[v0], 6u);
            g.cycles(3);
            full = c.r[v1].d[0] == 6u;
            if (!full) {
                set32(c.r[v0], 3u);
                g.cycles(3);
                full = c.r[v1].d[0] == 3u;
                if (!full) g.cycles(2);
            }
        }
    }
    if (halved || full) {
        g.cycles(2);
        co_await g.invoke(0x001AF5B0u, halved ? 0x00339788u : 0x00339760u);
        c.r[v1].d[0] = count & 0xFFFFu;
        if (halved) {
            set32(c.r[v1], c.r[v1].w[0] + 1u);
            set32(c.r[v1], static_cast<std::uint32_t>(static_cast<std::int32_t>(c.r[v1].w[0]) >> 1));
        }
        set32(c.r[v1], c.r[v1].w[0] + 3u);
        set32(c.r[v1], c.r[v1].w[0] - 1u);
        remainder(c.r[v1].w[0]);
        set32(c.r[v0], c.r[v0].w[0] + 1u);
        range = c.r[v0].d[0] & 0xFFFFu;
        g.cycles(halved ? 9 : 8);
    }
    g.cycles(2);
    co_await g.invoke(0x001AF5B0u, 0x003397B4u);
    c.r[v1].d[0] = range & 0xFFFFu;
    remainder(c.r[v1].w[0]);
    c.r[v0].d[0] = c.r[v0].d[0] < 1u ? 1u : 0u;
    g.cycles(11);
    co_return c.r[v0].d[0];
}

}  // namespace

namespace {

// Sorteo que depende del paso de tiempo (despues de random_next_mt19937): v0 como decimal en [0, 1), por 60 / `step`, y dice si
// es menor que el decimal en `chance_address`. Deja v0, v1, f0 y la condicion del coprocesador como el original.
bool roll_per_step(Guest &g, std::uint32_t step, std::uint32_t chance_address) {
    Cpu &c = *g.c;
    const std::uint32_t value = unsigned_v0_to_float(g);
    c.r[v1].sd[0] = static_cast<std::int32_t>(0x4F800000u);
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x42700000u);  // 60.0
    c.f[0] = c.r[v0].w[0];
    std::uint32_t roll = fp::ee::div(c.fcr31, value, c.r[v1].w[0]);
    c.f[0] = fp::ee::div(c.fcr31, c.f[0], step);
    roll = fp::ee::mul(c.fcr31, roll, c.f[0]);
    c.f[0] = g.read32(chance_address);
    fpu_compare(c, fp::key(roll) < fp::key(c.f[0]));
    g.cycles(12);
    return (c.fcr31 & kFpuCondition) != 0;
}

// FUN_00339AA0: si el objetivo (el +96 del luchador o, si es 0, el objetivo del control) esta mas cerca que el parametro +120,
// con una probabilidad que sale del parametro +136 y del paso de tiempo del combate pone al luchador a revivir
// (fighter_enter_revive_0901) y devuelve 1; si no, 0. Confianza: alta en lo que hace.
Task decide_revive_near_target_00339AA0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = static_cast<std::uint32_t>(g.arg(0));
    const std::uint64_t control = g.arg(0);
    const std::uint64_t own_target = word(g.read32(object + ia_luchador::objetivo));
    g.cycles(10);
    std::uint64_t acted = 0u;
    co_await g.invoke(0x002B15F0u, 0x00339AC8u);
    set32(c.r[a0], g.read32(c.r[v0].w[0] + 96u));
    g.cycles(3);
    if (c.r[a0].d[0] != 0u) {
        g.cycles(2);
    } else {
        c.r[a0].d[0] = own_target;
        g.cycles(1);
    }
    g.cycles(2);
    if (c.r[a0].d[0] == 0u) {
        g.cycles(2);
        c.r[v0].d[0] = 0u;
        co_await g.loop(0x00339AF0u);
    } else {
        g.cycles(2);
        co_await g.invoke(0x002B0C30u, 0x00339AF0u);
    }
    g.cycles(2);
    if (c.r[v0].d[0] != 0u) {
        const std::uint32_t reach = g.read32(object + ia_luchador::parametros);
        c.r[a1].d[0] = c.r[v0].d[0];
        g.cycles(4);
        co_await g.invoke(0x0033E9D0u, 0x00339B08u, static_cast<std::uint64_t>(control));
        fpu_compare(c, fp::key(c.f[0]) < fp::key(reach));
        g.cycles(3);
        if ((c.fcr31 & kFpuCondition) != 0) {
            set32(c.r[v0], g.read32(c.r[gp].w[0] - 28968u));
            g.cycles(3);
            const std::uint32_t step = g.read32(c.r[v0].w[0] + combate::dt);
            co_await g.invoke(0x001AF5B0u, 0x00339B20u);
            g.cycles(2);
            if (roll_per_step(g, step, object + 136u)) {
                g.cycles(2);
                co_await g.invoke(0x002B15F0u, 0x00339B88u, static_cast<std::uint64_t>(control));
                c.r[a0].d[0] = c.r[v0].d[0];
                g.cycles(3);
                c.r[a1].d[0] = 0u;
                co_await g.invoke(0x00294800u, 0x00339B94u);
                acted = 1u;
                g.cycles(1);
            }
        }
    }
    g.cycles(2);
    c.r[v0].d[0] = acted;
    g.cycles(7);
    co_return acted;
}

// FUN_0033EE00: preparacion del control en cada actualizacion: FUN_002B1950, el metodo +16 de su tabla en +80 (con el luchador
// y los parametros), en los escenarios sin entrada escala dos valores del luchador por +124 y +128 del control, guarda en +176
// lo que devuelve FUN_0028B1F0 y, si no es 2, lo pone en 2 cuando el objetivo tiene +16816 igual al global y +16820 igual a 5.
// Confianza: alta en lo que hace; que significa el estado +176, no.
Task refresh_control_state_0033EE00(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t control = g.arg(0);
    const std::uint32_t object = static_cast<std::uint32_t>(control);
    g.cycles(6);
    co_await g.invoke(0x002B1950u, 0x0033EE18u);
    g.cycles(2);
    co_await g.invoke(0x002B15F0u, 0x0033EE20u, static_cast<std::uint64_t>(control));
    const std::uint32_t table = g.read32(object + 80u);
    c.r[a1].d[0] = c.r[v0].d[0];
    set32(c.r[a0], object + 80u);
    const std::uint32_t method = g.read32(table + 16u);
    g.cycles(6);
    set32(c.r[a2], object + ia_luchador::parametros);
    co_await g.invoke(method, 0x0033EE38u);
    set32(c.r[v0], g.read32(c.r[gp].w[0] - 28968u));
    c.r[v0].d[0] = g.read8(c.r[v0].w[0] + combate::sin_entrada);
    g.cycles(4);
    if (c.r[v0].d[0] != 0u) {
        struct Scale { std::uint32_t from, factor, target, back[3]; };
        static constexpr Scale kScales[] = {{276u, 124u, 0x002B4330u, {0x0033EE50u, 0x0033EE5Cu, 0x0033EE70u}},
                                            {280u, 128u, 0x002B4320u, {0x0033EE78u, 0x0033EE84u, 0x0033EE98u}}};
        for (const Scale &scale : kScales) {
            g.cycles(2);
            co_await g.invoke(0x002B15F0u, scale.back[0], static_cast<std::uint64_t>(control));
            const std::uint64_t data = word(c.r[v0].w[0] + 16224u);
            g.cycles(3);
            co_await g.invoke(0x002B15F0u, scale.back[1], static_cast<std::uint64_t>(control));
            c.f[0] = g.read32(static_cast<std::uint32_t>(data) + scale.from);
            set32(c.r[a0], c.r[v0].w[0] + 16224u);
            const std::uint32_t factor = g.read32(object + scale.factor);
            g.cycles(5);
            c.f[12] = fp::ee::mul(c.fcr31, factor, c.f[0]);
            co_await g.invoke(scale.target, scale.back[2]);
        }
    }
    g.cycles(2);
    co_await g.invoke(0x002B15F0u, 0x0033EEA0u, static_cast<std::uint64_t>(control));
    g.cycles(2);
    c.r[a0].d[0] = c.r[v0].d[0];
    co_await g.invoke(0x002B0C00u, 0x0033EEA8u);
    set32(c.r[v1], g.read32(c.r[gp].w[0] - 28968u));
    c.r[a1].d[0] = g.read16(c.r[v0].w[0] + 60u);
    g.cycles(4);
    set32(c.r[a0], c.r[v1].w[0] + 1164u);
    co_await g.invoke(0x0028B1F0u, 0x0033EEB8u);
    g.write16(object + 176u, c.r[v0].w[0]);
    set32(c.r[v1], 2u);
    c.r[a0].sd[0] = static_cast<std::int16_t>(g.read16(object + 176u));
    g.cycles(5);
    if (c.r[a0].d[0] != c.r[v1].d[0]) {
        const std::uint64_t own_target = word(g.read32(object + ia_luchador::objetivo));
        g.cycles(3);
        co_await g.invoke(0x002B15F0u, 0x0033EED8u, static_cast<std::uint64_t>(control));
        set32(c.r[a0], g.read32(c.r[v0].w[0] + 96u));
        g.cycles(3);
        if (c.r[a0].d[0] != 0u) {
            g.cycles(2);
        } else {
            c.r[a0].d[0] = own_target;
            g.cycles(1);
        }
        g.cycles(2);
        if (c.r[a0].d[0] == 0u) {
            g.cycles(2);
            c.r[a1].d[0] = 0u;
            co_await g.loop(0x0033EF04u);
        } else {
            g.cycles(2);
            co_await g.invoke(0x002B0C30u, 0x0033EF00u);
            c.r[a1].d[0] = c.r[v0].d[0];
            g.cycles(1);
        }
        g.cycles(2);
        if (c.r[a1].d[0] != 0u) {
            c.r[a0].d[0] = g.read16(c.r[gp].w[0] - 30096u);
            c.r[v1].d[0] = g.read16(c.r[a1].w[0] + 16816u);
            g.cycles(4);
            if (c.r[a0].d[0] == c.r[v1].d[0]) {
                c.r[a0].d[0] = g.read16(c.r[a1].w[0] + 16820u);
                set32(c.r[v1], 5u);
                g.cycles(4);
                if (c.r[a0].d[0] == c.r[v1].d[0]) {
                    set32(c.r[v1], 2u);
                    g.write16(object + 176u, c.r[v1].w[0]);
                    g.cycles(4 + 4);
                    co_return c.r[v0].d[0];
                }
            }
        }
    }
    g.cycles(1 + 4);
    co_return c.r[v0].d[0];
}

// FUN_003397E0: decide (1 o 0). Con el contador +180 entre 70 y 74: siempre 1 si el decimal +16316 del luchador es menor que
// 50, si no 14 de 16. En los otros casos: x = +136 del control (mas 0,08 si es 0,85 o mas, menos 0,4 si no, con piso 0),
// n = x * 9 entero con tope 9, y 1 si un sorteo de 0 a 15 no pasa de n + 5. Confianza: alta en lo que hace.
Task decide_by_parameter_chance_003397E0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = static_cast<std::uint32_t>(g.arg(0));
    c.r[v1].d[0] = g.read16(object + 180u);
    c.r[v0].d[0] = c.r[v1].sd[0] < 70 ? 1u : 0u;
    g.cycles(6);
    bool in_window = false;
    if (c.r[v0].d[0] == 0u) {
        g.cycles(3);
        in_window = c.r[v1].sd[0] < 75;
    }
    if (in_window) {
        g.cycles(2);
        co_await g.invoke(0x002B15F0u, 0x0033980Cu);
        const std::uint32_t timer = g.read32(c.r[v0].w[0] + 16316u);
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x42480000u);  // 50.0
        c.f[0] = c.r[v0].w[0];
        fpu_compare(c, fp::key(timer) < fp::key(c.f[0]));
        g.cycles(7);
        if ((c.fcr31 & kFpuCondition) != 0) {
            g.cycles(2);
            co_await g.invoke(0x001AF5B0u, 0x00339830u);
            c.r[v0].d[0] &= 15u;
            g.cycles(3);
            c.r[v0].d[0] = c.r[v0].d[0] < 16u ? 1u : 0u;
        } else {
            g.cycles(2);
            co_await g.invoke(0x001AF5B0u, 0x00339844u);
            c.r[v0].d[0] &= 15u;
            c.r[v0].d[0] = c.r[v0].d[0] < 14u ? 1u : 0u;
            g.cycles(2);
        }
        g.cycles(2 + 3);
        co_return c.r[v0].d[0];
    }
    const std::uint32_t parameter = g.read32(object + 136u);
    c.r[v0].d[0] = word(0x3F59999Au);  // 0.85
    c.f[0] = c.r[v0].w[0];
    fpu_compare(c, fp::key(parameter) < fp::key(c.f[0]));
    g.cycles(8);
    std::uint32_t x;
    if ((c.fcr31 & kFpuCondition) == 0) {
        c.r[v0].d[0] = word(0x3DA3D70Au);  // 0.08
        c.f[0] = c.r[v0].w[0];
        g.cycles(5);
        x = fp::ee::add(c.fcr31, parameter, c.f[0]);
    } else {
        c.r[v0].d[0] = word(0x3ECCCCCDu);  // 0.4
        c.f[0] = c.r[v0].w[0];
        x = fp::ee::sub(c.fcr31, parameter, c.f[0]);
        g.cycles(5);
    }
    c.f[0] = 0u;
    fpu_compare(c, fp::key(x) < fp::key(c.f[0]));
    g.cycles(5);
    if ((c.fcr31 & kFpuCondition) != 0) {
        x = c.f[0];
        g.cycles(1);
    }
    c.r[v1].sd[0] = static_cast<std::int32_t>(0x41100000u);  // 9.0
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x4F000000u);  // 2^31, para convertir a entero sin signo
    c.f[0] = c.r[v0].w[0];
    const std::uint32_t scaled = fp::ee::mul(c.fcr31, c.r[v1].w[0], x);
    fpu_compare(c, fp::key(c.f[0]) <= fp::key(scaled));
    g.cycles(9);
    if ((c.fcr31 & kFpuCondition) == 0) {
        c.f[0] = fp::cvt_w_s(scaled);
        set32(c.r[v1], c.f[0]);
        g.cycles(4);
        c.r[v1].d[0] &= 0xFFFFu;
    } else {
        c.f[0] = fp::ee::sub(c.fcr31, scaled, c.f[0]);
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x80000000u);
        c.f[0] = fp::cvt_w_s(c.f[0]);
        set32(c.r[v1], c.f[0]);
        c.r[v1].d[0] |= c.r[v0].d[0];
        c.r[v1].d[0] &= 0xFFFFu;
        g.cycles(7);
    }
    std::uint64_t level = c.r[v1].d[0] & 0xFFFFu;
    g.cycles(4);
    if (static_cast<std::int64_t>(level) >= 10) {
        level = 9u;
        g.cycles(1);
    }
    g.cycles(2);
    co_await g.invoke(0x001AF5B0u, 0x00339920u);
    c.r[v1].d[0] = level & 0xFFFFu;
    c.r[a0].d[0] = c.r[v0].d[0] & 15u;
    set32(c.r[v0], c.r[v1].w[0] + 5u);
    c.r[v0].d[0] = c.r[v0].d[0] < c.r[a0].d[0] ? 1u : 0u;
    c.r[v0].d[0] ^= 1u;
    g.cycles(6 + 3);
    co_return c.r[v0].d[0];
}

}  // namespace

namespace {

// Clase del luchador (en v0) segun su valor +1078: 0 si es menor que 29, 1 si es menor que 38, 2 el resto. Devuelve true en la
// clase 0: el que llama tiene que pasar por el punto de vuelta del original.
bool classify_fighter(Guest &g) {
    Cpu &c = *g.c;
    c.r[v1].d[0] = g.read16(c.r[v0].w[0] + 1078u);
    c.r[v0].d[0] = c.r[v1].sd[0] < 29 ? 1u : 0u;
    g.cycles(4);
    if (c.r[v0].d[0] != 0u) {
        g.cycles(2);
        c.r[v0].d[0] = 0u;
        return true;
    }
    const bool middle = c.r[v1].sd[0] < 38;
    g.cycles(3);
    c.r[v0].d[0] = middle ? 1u : 2u;
    g.cycles(middle ? 2 : 1);
    return false;
}

// FUN_0033BD80: lanza el ataque elegido (+178 del control, -1 si no hay) y devuelve 1 si lo anoto o lo inicio. Solo si +178 no
// es -1: pone +76 en -1 y, con el valor +1078 del luchador menor que 29, los numeros 1 a 6 van a
// fighter_enter_technique_00295510 como 2047 + numero (el 1 va como 2053, igual que el 6); los demas, y todos con +1078 de 29 en
// adelante, se anotan en +76 (si sigue en -1). Deja +178 en -1. Confianza: alta en lo que hace; que es +1078, no.
Task ai_control_throw_attack_0033BD80(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = static_cast<std::uint32_t>(g.arg(0));
    const std::uint64_t control = g.arg(0);
    set32(c.r[v0], 0u - 1u);
    c.r[v1].sd[0] = static_cast<std::int16_t>(g.read16(object + 178u));
    g.cycles(10);
    std::uint64_t started = 0u;
    if (c.r[v1].d[0] != c.r[v0].d[0]) {
        g.cycles(2);
        g.write16(object + 76u, c.r[v0].w[0]);
        co_await g.invoke(0x002B15F0u, 0x0033BDB0u);
        if (classify_fighter(g)) co_await g.loop(0x0033BDD8u);
        c.r[a0].sd[0] = static_cast<std::int16_t>(g.read16(object + 178u));
        c.r[v1].d[0] = c.r[v0].d[0] & 0xFFFFu;
        set32(c.r[v0], 6u);
        if (c.r[v1].d[0] != 0u) c.r[v0].d[0] = 0u;
        c.r[v0].d[0] &= 0xFFFFu;
        c.r[v1].d[0] = c.r[a0].d[0] & 0xFFFFu;
        set32(c.r[v1], c.r[v1].w[0] - 1u);
        c.r[v1].d[0] &= 0xFFFFu;
        const bool special = c.r[v1].sd[0] < c.r[v0].sd[0];
        g.cycles(11);
        if (!special) {
            c.r[v1].sd[0] = static_cast<std::int16_t>(g.read16(object + 76u));
            set32(c.r[v0], 0u - 1u);
            g.cycles(4);
            if (c.r[v1].d[0] == c.r[v0].d[0]) {
                g.write16(object + 76u, c.r[a0].w[0]);
                g.cycles(3);
                started = 1u;
            }
            co_await g.loop(0x0033BE40u);
        } else {
            set32(c.r[v1], c.r[v1].w[0] + 2048u);
            set32(c.r[v0], 2048u);
            std::uint64_t command = c.r[v1].d[0] & 0xFFFFu;
            g.cycles(5);
            if (command == c.r[v0].d[0]) {
                command = 2053u;
                g.cycles(1);
            }
            g.cycles(2);
            co_await g.invoke(0x002B15F0u, 0x0033BE24u, static_cast<std::uint64_t>(control));
            const std::uint64_t fighter = c.r[v0].d[0];
            g.cycles(4);
            co_await g.invoke(0x00295510u, 0x0033BE34u, static_cast<std::uint64_t>(fighter),
                              static_cast<std::uint64_t>(static_cast<std::int64_t>(command << 48) >> 48));
            g.cycles(2);
            if (c.r[v0].d[0] != 0u) {
                started = 1u;
                g.cycles(1);
            }
        }
        set32(c.r[v0], 0u - 1u);
        g.write16(object + 178u, c.r[v0].w[0]);
        g.cycles(2);
    }
    g.cycles(2);
    c.r[v0].d[0] = started;
    g.cycles(6);
    co_return started;
}

// FUN_0033D8B0: decide soltar al objetivo: sin objetivo, o con el decimal +16868 del luchador en 45 o mas y un sorteo por paso
// contra +148 del control (y, si el objetivo no esta mas cerca que el parametro +120, un segundo sorteo), pone al luchador en
// reposo (fighter_enter_idle_0100_0029DE50, con 4.0) y devuelve 1; si no, 0. Confianza: alta en lo que hace; que es +16868, no.
Task ai_control_return_to_idle_0033D8B0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = static_cast<std::uint32_t>(g.arg(0));
    const std::uint64_t control = g.arg(0);
    const std::uint64_t own_target = word(g.read32(object + ia_luchador::objetivo));
    g.cycles(11);
    std::uint64_t leave = 0u;
    co_await g.invoke(0x002B15F0u, 0x0033D8DCu);
    std::uint64_t target = word(g.read32(c.r[v0].w[0] + 96u));
    g.cycles(3);
    if (target != 0u) {
        g.cycles(2);
    } else {
        target = own_target;
        g.cycles(1);
    }
    g.cycles(2);
    if (target == 0u) {
        g.cycles(2);
        leave = 1u;
        co_await g.loop(0x0033D9ACu);
    } else {
        g.cycles(2);
        co_await g.invoke(0x002B15F0u, 0x0033D904u, static_cast<std::uint64_t>(control));
        const std::uint32_t amount = g.read32(c.r[v0].w[0] + 16868u);
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x42340000u);  // 45.0
        c.f[0] = c.r[v0].w[0];
        fpu_compare(c, fp::key(amount) < fp::key(c.f[0]));
        g.cycles(7);
        if ((c.fcr31 & kFpuCondition) == 0) {
            set32(c.r[v0], g.read32(c.r[gp].w[0] - 28968u));
            g.cycles(3);
            const std::uint32_t step = g.read32(c.r[v0].w[0] + combate::dt);
            co_await g.invoke(0x001AF5B0u, 0x0033D92Cu);
            g.cycles(2);
            if (roll_per_step(g, step, object + 148u)) {
                const std::uint32_t reach = g.read32(object + ia_luchador::parametros);
                c.r[a1].d[0] = target;
                g.cycles(4);
                co_await g.invoke(0x0033E9D0u, 0x0033D99Cu, static_cast<std::uint64_t>(control));
                fpu_compare(c, fp::key(c.f[0]) < fp::key(reach));
                g.cycles(3);
                if ((c.fcr31 & kFpuCondition) != 0) {
                    leave = 1u;
                    g.cycles(1);
                } else {
                    set32(c.r[v0], g.read32(c.r[gp].w[0] - 28968u));
                    g.cycles(3);
                    const std::uint32_t again = g.read32(c.r[v0].w[0] + combate::dt);
                    co_await g.invoke(0x001AF5B0u, 0x0033D9D0u);
                    g.cycles(2);
                    if (roll_per_step(g, again, object + 148u)) {
                        g.cycles(2);
                        leave = 1u;
                    }
                    co_await g.loop(0x0033D9ACu);
                }
            }
        }
    }
    g.cycles(2);
    if (leave != 0u) {
        g.cycles(2);
        co_await g.invoke(0x002B15F0u, 0x0033DA40u, static_cast<std::uint64_t>(control));
        c.r[a0].d[0] = c.r[v0].d[0];
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x40800000u);  // 4.0
        c.f[12] = c.r[v0].w[0];
        g.cycles(5);
        c.r[a1].d[0] = 0u;
        co_await g.invoke(0x0029DE50u, 0x0033DA54u);
        g.cycles(2);
        co_await g.loop(0x0033D9B4u);
    }
    g.cycles(2);
    c.r[v0].d[0] = leave;
    g.cycles(8);
    co_return leave;
}

}  // namespace

namespace {

// Reposo desde una decision (fighter_enter_idle_0100_0029DE50 con el decimal del global 0x0046F8B0, de 16 bits sin signo).
// Deja en f0 el entero, en f12 el decimal y en a0 el luchador (v0).
void load_idle_time(Guest &g) {
    Cpu &c = *g.c;
    c.r[v1].sd[0] = static_cast<std::int32_t>(0x00470000u);
    c.r[v1].d[0] = g.read16(c.r[v1].w[0] - 1872u);
    g.cycles(4);
    c.f[0] = c.r[v1].w[0];
    g.cycles(3);
    c.f[12] = fp::cvt_s_w(c.f[0]);
    c.r[a0].d[0] = c.r[v0].d[0];
    g.cycles(3);
    c.r[a1].d[0] = 0u;
}

// FUN_00339C00: si FUN_002950D0 lo permite y el byte +67 del control es 0, y solo para la clase 0 de +1078: con el decimal
// +16868 del luchador en mas de 40 puede ponerlo en reposo (si FUN_002B4550 da menos de 200, o por sorteo por paso contra
// +136); si no lo puso en reposo, o con 40 o menos, usa el cosmos (ai_control_try_cosmo). Devuelve 1 si lo puso en reposo, y si
// no, el byte que devuelve el cosmos. Confianza: alta en lo que hace.
Task decide_idle_or_cosmo_00339C00(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = static_cast<std::uint32_t>(g.arg(0));
    const std::uint64_t control = g.arg(0);
    g.cycles(8);
    std::uint64_t acted = 0u;
    co_await g.invoke(0x002B15F0u, 0x00339C20u);
    g.cycles(2);
    c.r[a0].d[0] = c.r[v0].d[0];
    co_await g.invoke(0x002950D0u, 0x00339C28u);
    g.cycles(2);
    if (c.r[v0].d[0] == 0u) {
        g.cycles(2);
        c.r[v0].d[0] = acted;
        g.cycles(6);
        co_return acted;
    }
    c.r[v0].d[0] = g.read8(object + 67u);
    g.cycles(3);
    if (c.r[v0].d[0] != 0u) {
        c.r[v0].d[0] = 0u;
        g.cycles(1);
    } else {
        g.cycles(2);
        co_await g.invoke(0x002B15F0u, 0x00339C60u, static_cast<std::uint64_t>(control));
        if (classify_fighter(g)) co_await g.loop(0x00339C88u);
        c.r[v0].d[0] &= 0xFFFFu;
        g.cycles(3);
        if (c.r[v0].d[0] == 0u) {
            g.cycles(2);
            co_await g.invoke(0x002B15F0u, 0x00339CACu, static_cast<std::uint64_t>(control));
            const std::uint32_t amount = g.read32(c.r[v0].w[0] + 16868u);
            c.r[v0].sd[0] = static_cast<std::int32_t>(0x42200000u);  // 40.0
            c.f[0] = c.r[v0].w[0];
            fpu_compare(c, fp::key(amount) <= fp::key(c.f[0]));
            g.cycles(7);
            if ((c.fcr31 & kFpuCondition) == 0) {
                g.cycles(2);
                co_await g.invoke(0x002B15F0u, 0x00339CECu, static_cast<std::uint64_t>(control));
                g.cycles(2);
                set32(c.r[a0], c.r[v0].w[0] + 16224u);
                co_await g.invoke(0x002B4550u, 0x00339CF4u);
                c.r[v0].sd[0] = static_cast<std::int32_t>(0x43480000u);  // 200.0
                const std::uint32_t limit = c.r[v0].w[0];
                fpu_compare(c, fp::key(c.f[0]) < fp::key(limit));
                g.cycles(6);
                set32(c.r[v1], 1u);
                if ((c.fcr31 & kFpuCondition) != 0) {
                    c.r[v1].d[0] = 0u;
                    g.cycles(1);
                }
                c.r[v0].d[0] = c.r[v1].d[0] & 255u;
                g.cycles(3);
                if (c.r[v0].d[0] == 0u) {
                    g.cycles(2);
                    co_await g.invoke(0x002B15F0u, 0x00339DF0u, static_cast<std::uint64_t>(control));
                    load_idle_time(g);
                    co_await g.invoke(0x0029DE50u, 0x00339E34u);
                    g.cycles(2);
                    acted = 1u;
                    co_await g.loop(0x00339D1Cu);
                }
                c.r[v0].d[0] = acted & 255u;
                g.cycles(3);
                if (c.r[v0].d[0] == 0u) {
                    set32(c.r[v0], g.read32(c.r[gp].w[0] - 28968u));
                    g.cycles(3);
                    const std::uint32_t step = g.read32(c.r[v0].w[0] + combate::dt);
                    co_await g.invoke(0x001AF5B0u, 0x00339D34u);
                    g.cycles(2);
                    if (roll_per_step(g, step, object + 136u)) {
                        g.cycles(2);
                        co_await g.invoke(0x002B15F0u, 0x00339D9Cu, static_cast<std::uint64_t>(control));
                        load_idle_time(g);
                        co_await g.invoke(0x0029DE50u, 0x00339DE0u);
                        g.cycles(2);
                        acted = 1u;
                    }
                }
                co_await g.loop(0x00339CC8u);
            }
            c.r[v0].d[0] = acted & 255u;
            g.cycles(3);
            if (c.r[v0].d[0] == 0u) {
                g.cycles(2);
                co_await g.invoke(0x0033B530u, 0x00339CDCu, static_cast<std::uint64_t>(control));
                g.cycles(2);
                acted = c.r[v0].d[0] & 255u;
            }
            co_await g.loop(0x00339C94u);
        }
        g.cycles(2);
        c.r[v0].d[0] = acted & 255u;
        co_await g.loop(0x00339C40u);
    }
    acted = c.r[v0].d[0] & 255u;
    g.cycles(3);
    if (acted == 0u) g.cycles(1);
    g.cycles(2);
    c.r[v0].d[0] = acted;
    g.cycles(6);
    co_return acted;
}

// FUN_0033CB00: elige al azar uno de los valores de la fila `a1` (16 bytes: cuantos y la lista) de la tabla +17492 del luchador
// y lo devuelve, o -1. Para la clase 0 de +1078 y un valor menor que 6 puede descartarlo: si +17756 del luchador no es 0, o por
// sorteo (contra +144 del control, o +160 si FUN_002B4340 da distinto de 0). Confianza: alta en lo que hace; que son, no.
Task pick_table_value_0033CB00(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = static_cast<std::uint32_t>(g.arg(0));
    const std::uint64_t control = g.arg(0);
    const std::uint64_t row = g.arg(1);
    std::uint64_t value = word(0u - 1u);
    const std::uint64_t index = static_cast<std::uint64_t>(static_cast<std::int64_t>(row << 48) >> 48);
    g.cycles(12);
    co_await g.invoke(0x002B15F0u, 0x0033CB30u);
    c.r[v1].d[0] = index & 0xFFFFu;
    set32(c.r[v1], c.r[v1].w[0] << 4);
    set32(c.r[v0], c.r[v1].w[0] + c.r[v0].w[0]);
    const std::uint64_t count = g.read8(c.r[v0].w[0] + 17492u);
    g.cycles(6);
    if (count != 0u) {
        g.cycles(2);
        co_await g.invoke(0x001AF5B0u, 0x0033CB6Cu);
        c.r[v1].d[0] = count & 0xFFFFu;
        mmi::divu(c, 0, c.r[v0].w[0], c.r[v1].w[0]);
        c.r[v0].d[0] = c.hi.d[0];
        const std::uint64_t again = static_cast<std::uint64_t>(static_cast<std::int64_t>(row << 48) >> 48);
        c.r[a0].d[0] = control;
        g.cycles(8);
        const std::uint64_t slot = c.r[v0].d[0] & 0xFFFFu;
        co_await g.invoke(0x002B15F0u, 0x0033CB8Cu);
        c.r[a0].d[0] = again & 0xFFFFu;
        c.r[v1].d[0] = slot & 0xFFFFu;
        set32(c.r[a0], c.r[a0].w[0] << 4);
        set32(c.r[v0], c.r[a0].w[0] + c.r[v0].w[0]);
        set32(c.r[v0], c.r[v1].w[0] + c.r[v0].w[0]);
        c.r[v0].sd[0] = static_cast<std::int8_t>(g.read8(c.r[v0].w[0] + 17493u));
        c.r[v0].d[0] &= 0xFFFFu;
        value = c.r[v0].d[0] << 48;
        g.cycles(10);
        value = static_cast<std::uint64_t>(static_cast<std::int64_t>(value) >> 48);
        co_await g.loop(0x0033CB48u);
    }
    const std::uint64_t chosen = static_cast<std::uint64_t>(static_cast<std::int64_t>(value << 48) >> 48);
    set32(c.r[v0], 0u - 1u);
    g.cycles(5);
    if (chosen != c.r[v0].d[0]) {
        g.cycles(2);
        co_await g.invoke(0x002B15F0u, 0x0033CBBCu, static_cast<std::uint64_t>(control));
        if (classify_fighter(g)) co_await g.loop(0x0033CBE4u);
        c.r[v0].d[0] &= 0xFFFFu;
        g.cycles(3);
        bool low = false;
        if (c.r[v0].d[0] == 0u) {
            low = static_cast<std::int64_t>(chosen) < 6;
            g.cycles(3);
        }
        if (low) {
            g.cycles(2);
            co_await g.invoke(0x002B15F0u, 0x0033CC04u, static_cast<std::uint64_t>(control));
            c.r[v0].d[0] = g.read8(c.r[v0].w[0] + 17756u);
            g.cycles(3);
            if (c.r[v0].d[0] != 0u) {
                g.cycles(2);
                value = word(0u - 1u);
            } else {
                g.cycles(2);
                co_await g.invoke(0x002B15F0u, 0x0033CC28u, static_cast<std::uint64_t>(control));
                g.cycles(2);
                set32(c.r[a0], c.r[v0].w[0] + 16224u);
                co_await g.invoke(0x002B4340u, 0x0033CC30u);
                c.r[v0].d[0] &= 255u;
                g.cycles(3);
                if (c.r[v0].d[0] == 0u) {
                    g.cycles(2);
                    co_await g.invoke(0x001AF5B0u, 0x0033CC44u);
                    g.cycles(2);
                    if (random_below(g, object + 144u)) {
                        g.cycles(2);
                        value = word(0u - 1u);
                    }
                } else {
                    g.cycles(2);
                    co_await g.invoke(0x001AF5B0u, 0x0033CCA8u);
                    g.cycles(2);
                    const std::uint32_t drawn = unsigned_v0_to_float(g);
                    c.r[v0].sd[0] = static_cast<std::int32_t>(0x4F800000u);
                    c.f[0] = g.read32(object + 160u);
                    const std::uint32_t unit = fp::ee::div(c.fcr31, drawn, c.r[v0].w[0]);
                    fpu_compare(c, fp::key(unit) <= fp::key(c.f[0]));
                    g.cycles(9);
                    if ((c.fcr31 & kFpuCondition) == 0) {
                        g.cycles(2);
                        value = word(0u - 1u);
                    }
                }
            }
            co_await g.loop(0x0033CB5Cu);
        } else {
            co_await g.loop(0x0033CB5Cu);
        }
    }
    g.cycles(2);
    c.r[v0].d[0] = value;
    g.cycles(7);
    co_return value;
}

// FUN_0033CD20: decide soltar al objetivo cuando el decimal +16868 del luchador llega al global 0x00470080: segun los campos
// +108, +112 y +176 del control y los campos +16816 y +16818 del objetivo, con sorteos contra +144; si sale, pone al luchador en
// reposo (fighter_enter_idle_0100_0029DE50, con 4.0) y devuelve 1; si no, 0. Confianza: alta en lo que hace; que son, no.
Task decide_release_by_target_state_0033CD20(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = static_cast<std::uint32_t>(g.arg(0));
    const std::uint64_t control = g.arg(0);
    g.cycles(9);
    std::uint64_t leave = 0u;
    co_await g.invoke(0x002B15F0u, 0x0033CD44u);
    const std::uint32_t amount = g.read32(c.r[v0].w[0] + 16868u);
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x00470000u);
    c.f[0] = g.read32(c.r[v0].w[0] + 128u);
    fpu_compare(c, fp::key(amount) < fp::key(c.f[0]));
    g.cycles(6);
    if ((c.fcr31 & kFpuCondition) != 0) {
        g.cycles(2);
        c.r[v0].d[0] = 0u;
    } else {
        const std::uint64_t own_target = word(g.read32(object + ia_luchador::objetivo));
        g.cycles(3);
        co_await g.invoke(0x002B15F0u, 0x0033CD70u, static_cast<std::uint64_t>(control));
        set32(c.r[a0], g.read32(c.r[v0].w[0] + 96u));
        g.cycles(3);
        if (c.r[a0].d[0] != 0u) {
            g.cycles(2);
        } else {
            c.r[a0].d[0] = own_target;
            g.cycles(1);
        }
        std::uint64_t target = 0u;
        g.cycles(2);
        if (c.r[a0].d[0] == 0u) {
            g.cycles(2);
            co_await g.loop(0x0033CD9Cu);
        } else {
            g.cycles(2);
            co_await g.invoke(0x002B0C30u, 0x0033CD98u);
            target = c.r[v0].d[0];
            g.cycles(1);
        }
        g.cycles(2);
        if (target != 0u) {
            const std::uint32_t first = g.read32(object + 108u);
            c.f[0] = g.read32(object + 112u);
            fpu_compare(c, fp::key(first) <= fp::key(c.f[0]));
            g.cycles(5);
            std::uint64_t drawn = 0u;
            if ((c.fcr31 & kFpuCondition) == 0) {
                g.cycles(2);
                co_await g.invoke(0x001AF5B0u, 0x0033CEB8u);
                g.cycles(2);
                if (random_below(g, object + 144u)) {
                    g.cycles(2);
                    drawn = 1u;
                }
                co_await g.loop(0x0033CDB8u);
            }
            c.r[v0].d[0] = drawn & 255u;
            g.cycles(3);
            if (c.r[v0].d[0] == 0u) {
                leave = 1u;
                g.cycles(1);
            }
            c.r[v1].d[0] = leave & 255u;
            set32(c.r[v0], 1u);
            g.cycles(4);
            if (c.r[v1].d[0] == c.r[v0].d[0]) {
                c.r[v1].d[0] = g.read16(c.r[gp].w[0] - 30052u);
                c.r[v0].d[0] = g.read16(static_cast<std::uint32_t>(target) + 16816u);
                g.cycles(4);
                if (c.r[v1].d[0] == c.r[v0].d[0]) {
                    leave = 0u;
                    g.cycles(1);
                }
            }
            c.r[v1].sd[0] = static_cast<std::int16_t>(g.read16(object + 176u));
            set32(c.r[v0], 2u);
            g.cycles(4);
            if (c.r[v1].d[0] == c.r[v0].d[0]) {
                g.cycles(2);
                co_await g.invoke(0x001AF5B0u, 0x0033CF1Cu);
                g.cycles(2);
                if (random_below(g, object + 144u)) {
                    g.cycles(2);
                    leave = 1u;
                }
                co_await g.loop(0x0033CDFCu);
            }
            c.r[v1].d[0] = leave & 255u;
            set32(c.r[v0], 1u);
            g.cycles(4);
            if (c.r[v1].d[0] == c.r[v0].d[0]) {
                c.r[v0].d[0] = g.read16(static_cast<std::uint32_t>(target) + 16818u);
                c.r[v1].d[0] = g.read16(c.r[gp].w[0] - 30048u);
                g.cycles(4);
                if (c.r[v1].d[0] == c.r[v0].d[0]) {
                    g.cycles(2);
                    co_await g.invoke(0x001AF5B0u, 0x0033CE24u);
                    g.cycles(2);
                    if (random_below(g, object + 144u)) {
                        leave = 0u;
                        g.cycles(1);
                    }
                }
            }
            g.cycles(2);
            if (leave != 0u) {
                g.cycles(2);
                co_await g.invoke(0x002B15F0u, 0x0033CE8Cu, static_cast<std::uint64_t>(control));
                c.r[a0].d[0] = c.r[v0].d[0];
                c.r[v0].sd[0] = static_cast<std::int32_t>(0x40800000u);  // 4.0
                c.f[12] = c.r[v0].w[0];
                g.cycles(5);
                c.r[a1].d[0] = 0u;
                co_await g.invoke(0x0029DE50u, 0x0033CEA0u);
            }
        }
        g.cycles(2);
        c.r[v0].d[0] = leave;
    }
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// lote l150.

// FUN_0033BAB0: a0 = objeto. Si el byte en objeto+ia_luchador::ya_decidio es distinto de 0 retorna v0 = 0. Si es 0,
// el resultado empieza en 0 y pasa a 1 si random_next_mt19937_001AF5B0 (u32 a float entre 0x4F800000) es menor que
// 0x3F400000 por la palabra en objeto+136; si la palabra en objeto+112 es mayor que la de objeto+108 hace una segunda
// tirada contra la palabra en objeto+140 (mismo factor 0x3F400000) que tambien puede dejarlo en 1. Con resultado
// distinto de 0 consulta control_get_fighter_002B15F0, FUN_002B0C30 y la media palabra en (luchador+16816) y puede
// volver a 0 con tiradas contra la palabra en objeto+144 y ai_control_distance_to_0033E9D0. Si sigue distinto de 0
// guarda en objeto+78 el valor 1 + (random & 1). Retorna el resultado.
Task FUN_0033BAB0(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t fp1 = c.f[1];
    std::uint32_t fp2 = c.f[2];
    std::uint64_t luchador = c.r[s0].d[0];
    std::uint64_t resultado = c.r[s1].d[0];
    std::uint64_t ia = c.r[s2].d[0];
    std::uint32_t fp20 = c.f[20];
    ia = c.r[a0].d[0];
    c.r[v0].d[0] = g.read8((c.r[a0].w[0] + ia_luchador::ya_decidio));
    g.cycles(10);
    resultado = 0ull;
    if (c.r[v0].d[0] != 0ull) {
        g.cycles(2);
        c.r[v0].d[0] = 0ull;
        g.cycles(7);
        { co_return c.r[v0].d[0]; }
    }
    g.cycles(2);
    { fp20 = g.read32((static_cast<std::uint32_t>(ia) + 136u)); co_await g.invoke(0x001AF5B0u, 0x0033BAE8u); }
    g.cycles(2);
    if (c.r[v0].sd[0] >= 0) {
        c.f[0] = c.r[v0].w[0];
        g.cycles(3);
        fp2 = fp::cvt_s_w(c.f[0]);
    } else {
        li(c, v1, c.r[v0].w[0] >> 1);
        c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
        c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
        c.f[0] = c.r[v1].w[0];
        fp2 = fp::cvt_s_w(c.f[0]);
        fp2 = fp::ee::add(c.fcr31, fp2, fp2);
        g.cycles(7);
    }
    c.r[v1].sd[0] = static_cast<std::int32_t>(0x4F800000u);
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x3F400000u);
    fp1 = c.r[v1].w[0];
    c.f[0] = c.r[v0].w[0];
    fp1 = fp::ee::div(c.fcr31, fp2, fp1);
    c.f[0] = fp::ee::mul(c.fcr31, c.f[0], fp20);
    fpu_compare(c, fp::key(fp1) < fp::key(c.f[0]));
    g.cycles(11);
    if (c.fcr31 & kFpuCondition) {
        resultado = 0ull + static_cast<std::uint64_t>(1ll);
        g.cycles(1);
    }
    fp1 = g.read32((static_cast<std::uint32_t>(ia) + 112u));
    c.f[0] = g.read32((static_cast<std::uint32_t>(ia) + 108u));
    fpu_compare(c, fp::key(fp1) <= fp::key(c.f[0]));
    g.cycles(5);
    if (!(c.fcr31 & kFpuCondition)) {
        // Rama de L_0033BCD0: segunda tirada aleatoria contra la palabra en objeto+140.
        g.cycles(2);
        { fp20 = g.read32((static_cast<std::uint32_t>(ia) + 140u)); co_await g.invoke(0x001AF5B0u, 0x0033BCD8u); }
        g.cycles(2);
        if (c.r[v0].sd[0] >= 0) {
            c.f[0] = c.r[v0].w[0];
            g.cycles(3);
            fp2 = fp::cvt_s_w(c.f[0]);
        } else {
            li(c, v1, c.r[v0].w[0] >> 1);
            c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
            c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
            c.f[0] = c.r[v1].w[0];
            fp2 = fp::cvt_s_w(c.f[0]);
            fp2 = fp::ee::add(c.fcr31, fp2, fp2);
            g.cycles(7);
        }
        c.r[v1].sd[0] = static_cast<std::int32_t>(0x4F800000u);
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x3F400000u);
        fp1 = c.r[v1].w[0];
        c.f[0] = c.r[v0].w[0];
        fp1 = fp::ee::div(c.fcr31, fp2, fp1);
        c.f[0] = fp::ee::mul(c.fcr31, c.f[0], fp20);
        fpu_compare(c, fp::key(fp1) < fp::key(c.f[0]));
        g.cycles(11);
        if (c.fcr31 & kFpuCondition) {
            g.cycles(2);
            resultado = 0ull + static_cast<std::uint64_t>(1ll);
        }
        co_await g.loop(0x0033BB5Cu);
    }
    // L_0033BB5C
    g.cycles(2);
    if (resultado != 0ull) {
        luchador = word(g.read32((static_cast<std::uint32_t>(ia) + ia_luchador::objetivo)));
        g.cycles(3);
        { c.r[a0].d[0] = ia; co_await g.invoke(0x002B15F0u, 0x0033BB70u); }
        li(c, a0, g.read32((c.r[v0].w[0] + 96u)));
        g.cycles(3);
        if (c.r[a0].d[0] != 0ull) {
            g.cycles(2);
        } else {
            c.r[a0].d[0] = luchador;
            g.cycles(1);
        }
        g.cycles(2);
        if (c.r[a0].d[0] == 0ull) {
            g.cycles(2);
            luchador = 0ull;
            co_await g.loop(0x0033BB9Cu);
        } else {
            g.cycles(2);
            { co_await g.invoke(0x002B0C30u, 0x0033BB98u); }
            luchador = c.r[v0].d[0];
            g.cycles(1);
        }
        g.cycles(2);
        if (luchador != 0ull) {
            c.r[v1].d[0] = g.read16((static_cast<std::uint32_t>(luchador) + 16816u));
            li(c, v0, 5u);
            g.cycles(4);
            bool probar = c.r[v1].d[0] != c.r[v0].d[0];
            if (probar) {
                li(c, v0, 4u);
                g.cycles(3);
                probar = c.r[v1].d[0] != c.r[v0].d[0];
            }
            if (probar) {
                li(c, v0, 2u);
                g.cycles(3);
                probar = c.r[v1].d[0] != c.r[v0].d[0];
            }
            if (probar) {
                g.cycles(2);
                probar = c.r[v1].d[0] != 0ull;
            }
            if (probar) {
                g.cycles(2);
                { co_await g.invoke(0x001AF5B0u, 0x0033BBDCu); }
                g.cycles(2);
                if (c.r[v0].sd[0] >= 0) {
                    c.f[0] = c.r[v0].w[0];
                    g.cycles(3);
                    fp2 = fp::cvt_s_w(c.f[0]);
                } else {
                    li(c, v1, c.r[v0].w[0] >> 1);
                    c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
                    c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
                    c.f[0] = c.r[v1].w[0];
                    fp2 = fp::cvt_s_w(c.f[0]);
                    fp2 = fp::ee::add(c.fcr31, fp2, fp2);
                    g.cycles(7);
                }
                c.r[v0].sd[0] = static_cast<std::int32_t>(0x4F800000u);
                fp1 = c.r[v0].w[0];
                c.f[0] = g.read32((static_cast<std::uint32_t>(ia) + 144u));
                fp1 = fp::ee::div(c.fcr31, fp2, fp1);
                fpu_compare(c, fp::key(fp1) < fp::key(c.f[0]));
                g.cycles(9);
                if (c.fcr31 & kFpuCondition) {
                    resultado = 0ull;
                    g.cycles(1);
                }
            }
            fp20 = g.read32((static_cast<std::uint32_t>(ia) + ia_luchador::parametros));
            c.r[a1].d[0] = luchador;
            g.cycles(4);
            { c.r[a0].d[0] = ia; co_await g.invoke(0x0033E9D0u, 0x0033BC44u); }
            c.r[v0].sd[0] = static_cast<std::int32_t>(0x3FC00000u);
            fp1 = c.r[v0].w[0];
            fp1 = fp::ee::mul(c.fcr31, fp1, fp20);
            fpu_compare(c, fp::key(c.f[0]) <= fp::key(fp1));
            g.cycles(7);
            if ((c.fcr31 & kFpuCondition) == 0) {
                g.cycles(2);
                { co_await g.invoke(0x001AF5B0u, 0x0033BC68u); }
                g.cycles(2);
                if (c.r[v0].sd[0] >= 0) {
                    c.f[0] = c.r[v0].w[0];
                    g.cycles(3);
                    fp2 = fp::cvt_s_w(c.f[0]);
                } else {
                    li(c, v1, c.r[v0].w[0] >> 1);
                    c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
                    c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
                    c.f[0] = c.r[v1].w[0];
                    fp2 = fp::cvt_s_w(c.f[0]);
                    fp2 = fp::ee::add(c.fcr31, fp2, fp2);
                    g.cycles(7);
                }
                c.r[v0].sd[0] = static_cast<std::int32_t>(0x4F800000u);
                fp1 = c.r[v0].w[0];
                c.f[0] = g.read32((static_cast<std::uint32_t>(ia) + 144u));
                fp1 = fp::ee::div(c.fcr31, fp2, fp1);
                fpu_compare(c, fp::key(fp1) < fp::key(c.f[0]));
                g.cycles(9);
                if (c.fcr31 & kFpuCondition) {
                    resultado = 0ull;
                    g.cycles(1);
                }
            }
        }
    }
    g.cycles(2);
    if (resultado != 0ull) {
        g.cycles(2);
        { co_await g.invoke(0x001AF5B0u, 0x0033BD4Cu); }
        c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
        li(c, v0, c.r[v0].w[0] + 1u);
        g.cycles(4);
        g.write16((static_cast<std::uint32_t>(ia) + 78u), static_cast<std::uint16_t>(c.r[v0].w[0]));
        co_await g.loop(0x0033BCC8u);
    }
    g.cycles(2);
    c.r[v0].d[0] = resultado;
    g.cycles(7);
    { co_return c.r[v0].d[0]; }
}

// ai_control_try_cosmo_0033B530: a0 = objeto. Si el byte en objeto+67 es 0, llama control_get_fighter_002B15F0 y toma
// la media palabra en (v0+1078): con valor < 29 la clase es 0, con valor < 38 es 1 y en otro caso es 2. Solo con
// clase 0 continua: llama control_get_fighter_002B15F0 y FUN_002B4550 (arg v0+16224) y sigue si el valor en f0 es
// menor que 0x43480000 (200.0). Entonces usa random_next_mt19937_001AF5B0 contra la palabra en objeto+136 y,
// segun ai_control_distance_to_0033E9D0 y las palabras en objeto+108/112/140/144, decide el resultado (1 o 0);
// si sigue en 0 consulta FUN_002B0C30 y la media palabra en (v0+16816). Con resultado distinto de 0 llama
// control_get_fighter_002B15F0 y fighter_enter_aura_0900_00295120. Retorna el resultado (0 si no hace nada).
Task ai_control_try_cosmo_0033B530(Guest &g) {
    Cpu &c = *g.c;
    std::uint64_t asm_tmp = c.r[at].d[0];
    std::uint32_t fp1 = c.f[1];
    std::uint32_t fp2 = c.f[2];
    std::uint64_t resultado = c.r[s0].d[0];
    std::uint64_t ia = c.r[s1].d[0];
    std::uint64_t objetivo = c.r[s2].d[0];
    std::uint32_t fp20 = c.f[20];
    ia = c.r[a0].d[0];
    c.r[v0].d[0] = g.read8((c.r[a0].w[0] + 67u));
    g.cycles(10);
    resultado = 0ull;
    if (c.r[v0].d[0] == 0ull) {
        g.cycles(2);
        { co_await g.invoke(0x002B15F0u, 0x0033B560u); }
        c.r[v1].d[0] = g.read16((c.r[v0].w[0] + 1078u));
        c.r[v0].d[0] = c.r[v1].sd[0] < 29ll ? 1ull : 0ull;
        g.cycles(4);
        if (c.r[v0].d[0] != 0ull) {
            g.cycles(2);
            c.r[v0].d[0] = 0ull;
            co_await g.loop(0x0033B588u);
        } else {
            asm_tmp = c.r[v1].sd[0] < 38ll ? 1ull : 0ull;
            g.cycles(3);
            if (asm_tmp != 0ull) {
                g.cycles(2);
                c.r[v0].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
            } else {
                c.r[v0].d[0] = 0ull + static_cast<std::uint64_t>(2ll);
                g.cycles(1);
            }
        }
        c.r[v0].d[0] = c.r[v0].d[0] & 65535ull;
        g.cycles(3);
        if (c.r[v0].d[0] == 0ull) {
            g.cycles(2);
            { c.r[a0].d[0] = ia; co_await g.invoke(0x002B15F0u, 0x0033B59Cu); }
            g.cycles(2);
            { li(c, a0, c.r[v0].w[0] + 16224u); co_await g.invoke(0x002B4550u, 0x0033B5A4u); }
            c.r[v0].sd[0] = static_cast<std::int32_t>(0x43480000u);
            fp1 = c.r[v0].w[0];
            fpu_compare(c, fp::key(c.f[0]) < fp::key(fp1));
            g.cycles(6);
            li(c, v1, 1u);
            if (c.fcr31 & kFpuCondition) {
                c.r[v1].d[0] = 0ull;
                g.cycles(1);
            }
            c.r[v0].d[0] = c.r[v1].d[0] & 255ull;
            g.cycles(3);
            if (c.r[v0].d[0] == 0ull) {
                li(c, v0, g.read32((c.r[gp].w[0] - 28968u)));
                g.cycles(3);
                { fp20 = g.read32((c.r[v0].w[0] + combate::dt)); co_await g.invoke(0x001AF5B0u, 0x0033B5D8u); }
                g.cycles(2);
                if (c.r[v0].sd[0] >= 0) {
                    c.f[0] = c.r[v0].w[0];
                    g.cycles(3);
                    fp2 = fp::cvt_s_w(c.f[0]);
                } else {
                    li(c, v1, c.r[v0].w[0] >> 1);
                    c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
                    c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
                    c.f[0] = c.r[v1].w[0];
                    fp2 = fp::cvt_s_w(c.f[0]);
                    fp2 = fp::ee::add(c.fcr31, fp2, fp2);
                    g.cycles(7);
                }
                c.r[v0].sd[0] = static_cast<std::int32_t>(0x4F800000u);
                c.r[v1].sd[0] = static_cast<std::int32_t>(0x42700000u);
                fp1 = c.r[v0].w[0];
                c.f[0] = c.r[v1].w[0];
                fp1 = fp::ee::div(c.fcr31, fp2, fp1);
                c.r[v0].sd[0] = static_cast<std::int32_t>(0x41200000u);
                c.f[0] = fp::ee::div(c.fcr31, c.f[0], fp20);
                fp2 = fp::ee::mul(c.fcr31, fp1, c.f[0]);
                fp1 = c.r[v0].w[0];
                c.f[0] = g.read32((static_cast<std::uint32_t>(ia) + 136u));
                fp1 = fp::ee::mul(c.fcr31, fp1, fp2);
                fpu_compare(c, fp::key(fp1) < fp::key(c.f[0]));
                g.cycles(15);
                if (c.fcr31 & kFpuCondition) {
                    objetivo = word(g.read32((static_cast<std::uint32_t>(ia) + ia_luchador::objetivo)));
                    g.cycles(3);
                    { c.r[a0].d[0] = ia; co_await g.invoke(0x002B15F0u, 0x0033B650u); }
                    li(c, a1, g.read32((c.r[v0].w[0] + 96u)));
                    g.cycles(3);
                    if (c.r[a1].d[0] != 0ull) {
                        g.cycles(2);
                    } else {
                        c.r[a1].d[0] = objetivo;
                        g.cycles(1);
                    }
                    g.cycles(2);
                    if (c.r[a1].d[0] != 0ull) {
                        fp20 = g.read32((static_cast<std::uint32_t>(ia) + ia_luchador::parametros));
                        g.cycles(3);
                        { c.r[a0].d[0] = ia; co_await g.invoke(0x0033E9D0u, 0x0033B67Cu); }
                        fpu_compare(c, fp::key(c.f[0]) <= fp::key(fp20));
                        g.cycles(3);
                        if ((c.fcr31 & kFpuCondition) == 0) {
                            fp1 = g.read32((static_cast<std::uint32_t>(ia) + 112u));
                            c.f[0] = g.read32((static_cast<std::uint32_t>(ia) + 108u));
                            fpu_compare(c, fp::key(fp1) <= fp::key(c.f[0]));
                            g.cycles(5);
                            if ((c.fcr31 & kFpuCondition) == 0) {
                                g.cycles(2);
                                { co_await g.invoke(0x001AF5B0u, 0x0033B6A4u); }
                                g.cycles(2);
                                if (c.r[v0].sd[0] >= 0) {
                                    c.f[0] = c.r[v0].w[0];
                                    g.cycles(3);
                                    fp2 = fp::cvt_s_w(c.f[0]);
                                } else {
                                    li(c, v1, c.r[v0].w[0] >> 1);
                                    c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
                                    c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
                                    c.f[0] = c.r[v1].w[0];
                                    fp2 = fp::cvt_s_w(c.f[0]);
                                    fp2 = fp::ee::add(c.fcr31, fp2, fp2);
                                    g.cycles(7);
                                }
                                c.r[v0].sd[0] = static_cast<std::int32_t>(0x4F800000u);
                                fp1 = c.r[v0].w[0];
                                c.f[0] = g.read32((static_cast<std::uint32_t>(ia) + 140u));
                                fp1 = fp::ee::div(c.fcr31, fp2, fp1);
                                fpu_compare(c, fp::key(fp1) < fp::key(c.f[0]));
                                g.cycles(9);
                                if (c.fcr31 & kFpuCondition) {
                                    g.cycles(2);
                                    resultado = 0ull + static_cast<std::uint64_t>(1ll);
                                }
                            } else {
                                li(c, v0, g.read32((c.r[gp].w[0] - 28968u)));
                                g.cycles(3);
                                { fp20 = g.read32((c.r[v0].w[0] + combate::dt)); co_await g.invoke(0x001AF5B0u, 0x0033B70Cu); }
                                g.cycles(2);
                                if (c.r[v0].sd[0] >= 0) {
                                    c.f[0] = c.r[v0].w[0];
                                    g.cycles(3);
                                    fp2 = fp::cvt_s_w(c.f[0]);
                                } else {
                                    li(c, v1, c.r[v0].w[0] >> 1);
                                    c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
                                    c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
                                    c.f[0] = c.r[v1].w[0];
                                    fp2 = fp::cvt_s_w(c.f[0]);
                                    fp2 = fp::ee::add(c.fcr31, fp2, fp2);
                                    g.cycles(7);
                                }
                                c.r[v1].sd[0] = static_cast<std::int32_t>(0x4F800000u);
                                c.r[v0].sd[0] = static_cast<std::int32_t>(0x42700000u);
                                fp1 = c.r[v1].w[0];
                                c.f[0] = c.r[v0].w[0];
                                fp1 = fp::ee::div(c.fcr31, fp2, fp1);
                                c.f[0] = fp::ee::div(c.fcr31, c.f[0], fp20);
                                fp1 = fp::ee::mul(c.fcr31, fp1, c.f[0]);
                                c.f[0] = g.read32((static_cast<std::uint32_t>(ia) + 144u));
                                fpu_compare(c, fp::key(fp1) <= fp::key(c.f[0]));
                                g.cycles(12);
                                if ((c.fcr31 & kFpuCondition) == 0) {
                                    resultado = 0ull + static_cast<std::uint64_t>(1ll);
                                    g.cycles(1);
                                }
                            }
                        }
                    }
                }
                c.r[v0].d[0] = resultado & 255ull;
                g.cycles(3);
                if (c.r[v0].d[0] == 0ull) {
                    objetivo = word(g.read32((static_cast<std::uint32_t>(ia) + ia_luchador::objetivo)));
                    g.cycles(3);
                    { c.r[a0].d[0] = ia; co_await g.invoke(0x002B15F0u, 0x0033B788u); }
                    li(c, a0, g.read32((c.r[v0].w[0] + 96u)));
                    g.cycles(3);
                    if (c.r[a0].d[0] != 0ull) {
                        g.cycles(2);
                    } else {
                        c.r[a0].d[0] = objetivo;
                        g.cycles(1);
                    }
                    g.cycles(2);
                    if (c.r[a0].d[0] == 0ull) {
                        g.cycles(2);
                        c.r[v0].d[0] = 0ull;
                        co_await g.loop(0x0033B7B0u);
                    } else {
                        g.cycles(2);
                        { co_await g.invoke(0x002B0C30u, 0x0033B7B0u); }
                    }
                    g.cycles(2);
                    if (c.r[v0].d[0] != 0ull) {
                        c.r[v0].d[0] = g.read16((c.r[v0].w[0] + 16816u));
                        c.r[v1].d[0] = g.read16((c.r[gp].w[0] - 30016u));
                        g.cycles(4);
                        if (c.r[v1].d[0] == c.r[v0].d[0]) {
                            g.cycles(2);
                            { co_await g.invoke(0x001AF5B0u, 0x0033B7D0u); }
                            g.cycles(2);
                            if (c.r[v0].sd[0] >= 0) {
                                c.f[0] = c.r[v0].w[0];
                                g.cycles(3);
                                fp2 = fp::cvt_s_w(c.f[0]);
                            } else {
                                li(c, v1, c.r[v0].w[0] >> 1);
                                c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
                                c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
                                c.f[0] = c.r[v1].w[0];
                                fp2 = fp::cvt_s_w(c.f[0]);
                                fp2 = fp::ee::add(c.fcr31, fp2, fp2);
                                g.cycles(7);
                            }
                            c.r[v1].sd[0] = static_cast<std::int32_t>(0x4F800000u);
                            c.r[v0].sd[0] = static_cast<std::int32_t>(0x41200000u);
                            fp1 = c.r[v1].w[0];
                            c.f[0] = c.r[v0].w[0];
                            fp1 = fp::ee::div(c.fcr31, fp2, fp1);
                            fp1 = fp::ee::mul(c.fcr31, c.f[0], fp1);
                            c.f[0] = g.read32((static_cast<std::uint32_t>(ia) + 136u));
                            fpu_compare(c, fp::key(fp1) < fp::key(c.f[0]));
                            g.cycles(11);
                            if (c.fcr31 & kFpuCondition) {
                                resultado = 0ull + static_cast<std::uint64_t>(1ll);
                                g.cycles(1);
                            }
                        }
                    }
                }
                g.cycles(2);
                if (resultado != 0ull) {
                    g.cycles(2);
                    { c.r[a0].d[0] = ia; co_await g.invoke(0x002B15F0u, 0x0033B840u); }
                    g.cycles(2);
                    { c.r[a0].d[0] = c.r[v0].d[0]; co_await g.invoke(0x00295120u, 0x0033B848u); }
                }
            }
        }
    }
    g.cycles(2);
    c.r[v0].d[0] = resultado;
    g.cycles(7);
    { co_return c.r[v0].d[0]; }
}

// FUN_0033F290: corrutina traducida del original; llama a FUN_0033FA00, FUN_0033F980, FUN_0033F820, FUN_0033F6C0,
// FUN_0033F640; tiene saltos hacia atras.
Task FUN_0033F290(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t fp1 = c.f[1];
    std::uint32_t fp2 = c.f[2];
    std::uint64_t saved0 = c.r[s0].d[0];
    std::uint64_t saved1 = c.r[s1].d[0];
    std::uint64_t objeto = c.r[s2].d[0];
    std::uint64_t saved3 = c.r[s3].d[0];
    std::uint32_t fp20 = c.f[20];
    objeto = c.r[a0].d[0];
    saved1 = c.r[a1].d[0];
    c.r[v0].sd[0] = static_cast<std::int8_t>(g.read8((c.r[gp].w[0] - 28628u)));
    g.cycles(12);
    { const bool t = c.r[v0].d[0] == 0ull; fp20 = c.f[12];
        if (t) {
            c.r[v0].sd[0] = static_cast<std::int32_t>(0x3DCC0000u);
            c.r[v1].sd[0] = static_cast<std::int32_t>(0x3F800000u);
            c.r[v0].d[0] = c.r[v0].d[0] | 52429ull;
            c.r[a0].sd[0] = static_cast<std::int32_t>(0x41A00000u);
            saved0 = static_cast<std::uint64_t>(static_cast<std::int32_t>(0x00480000u));
            g.write32((c.r[sp].w[0] + 480u), c.r[a0].w[0]);
            g.write32((c.r[sp].w[0] + 484u), c.r[v1].w[0]);
            saved0 = word(static_cast<std::uint32_t>(saved0) - 27088u);
            g.write32((c.r[sp].w[0] + 488u), c.r[v1].w[0]);
            g.write32((c.r[sp].w[0] + 492u), c.r[v0].w[0]);
            g.write32((c.r[sp].w[0] + 496u), c.r[v0].w[0]);
            g.write32((c.r[sp].w[0] + 500u), c.r[v0].w[0]);
            g.write32((c.r[sp].w[0] + 504u), c.r[v0].w[0]);
            g.write32((c.r[sp].w[0] + 508u), c.r[v0].w[0]);
            g.write32((c.r[sp].w[0] + 512u), c.r[v0].w[0]);
            g.write32((c.r[sp].w[0] + 516u), c.r[v0].w[0]);
            g.write32((c.r[sp].w[0] + 520u), c.r[v0].w[0]);
            g.write32((c.r[sp].w[0] + 524u), c.r[v0].w[0]);
            g.write32((c.r[sp].w[0] + 528u), c.r[v0].w[0]);
            g.write32((c.r[sp].w[0] + 532u), c.r[v0].w[0]);
            g.write32((c.r[sp].w[0] + 544u), c.r[a0].w[0]);
            g.write32((c.r[sp].w[0] + 608u), c.r[a0].w[0]);
            g.write32((c.r[sp].w[0] + 548u), c.r[v1].w[0]);
            g.write32((c.r[sp].w[0] + 552u), c.r[v1].w[0]);
            g.write32((c.r[sp].w[0] + 556u), c.r[v0].w[0]);
            g.write32((c.r[sp].w[0] + 560u), c.r[v0].w[0]);
            g.write32((c.r[sp].w[0] + 564u), c.r[v0].w[0]);
            g.write32((c.r[sp].w[0] + 568u), c.r[v0].w[0]);
            g.write32((c.r[sp].w[0] + 572u), c.r[v0].w[0]);
            g.write32((c.r[sp].w[0] + 576u), c.r[v0].w[0]);
            g.write32((c.r[sp].w[0] + 580u), c.r[v0].w[0]);
            g.write32((c.r[sp].w[0] + 584u), c.r[v0].w[0]);
            g.write32((c.r[sp].w[0] + 588u), c.r[v0].w[0]);
            g.write32((c.r[sp].w[0] + 592u), c.r[v0].w[0]);
            g.write32((c.r[sp].w[0] + 596u), c.r[v0].w[0]);
            g.write32((c.r[sp].w[0] + 612u), c.r[v1].w[0]);
            g.write32((c.r[sp].w[0] + 616u), c.r[v1].w[0]);
            g.write32((c.r[sp].w[0] + 620u), c.r[v0].w[0]);
            g.write32((c.r[sp].w[0] + 624u), c.r[v0].w[0]);
            g.write32((c.r[sp].w[0] + 628u), c.r[v0].w[0]);
            g.write32((c.r[sp].w[0] + 632u), c.r[v0].w[0]);
            g.write32((c.r[sp].w[0] + 636u), c.r[v0].w[0]);
            g.write32((c.r[sp].w[0] + 640u), c.r[v0].w[0]);
            g.write32((c.r[sp].w[0] + 644u), c.r[v0].w[0]);
            g.write32((c.r[sp].w[0] + 648u), c.r[v0].w[0]);
            g.write32((c.r[sp].w[0] + 652u), c.r[v0].w[0]);
            g.write32((c.r[sp].w[0] + 656u), c.r[v0].w[0]);
            g.write32((c.r[sp].w[0] + 660u), c.r[v0].w[0]);
            g.cycles(48);
            { bool again;
            do {
                g.cycles(2);
                { c.r[a0].d[0] = saved0; co_await g.invoke(0x0033FA00u, 0x0033F494u); }
                c.r[v0].sd[0] = static_cast<std::int32_t>(0x00480000u);
                saved0 = word(static_cast<std::uint32_t>(saved0) + 56u);
                li(c, v0, c.r[v0].w[0] - 26920u);
                c.r[v0].d[0] = saved0 < c.r[v0].d[0] ? 1ull : 0ull;
                g.cycles(6);
                again = c.r[v0].d[0] != 0ull;
                if (again) { co_await g.loop(0x0033F48Cu); }
            } while (again); }
            c.r[a0].sd[0] = static_cast<std::int32_t>(0x00480000u);
            li(c, a1, c.r[sp].w[0] + 608u);
            g.cycles(4);
            { li(c, a0, c.r[a0].w[0] - 27088u); co_await g.invoke(0x0033F980u, 0x0033F4BCu); }
            c.r[a0].sd[0] = static_cast<std::int32_t>(0x00480000u);
            li(c, a1, c.r[sp].w[0] + 544u);
            g.cycles(4);
            { li(c, a0, c.r[a0].w[0] - 27032u); co_await g.invoke(0x0033F980u, 0x0033F4CCu); }
            c.r[a0].sd[0] = static_cast<std::int32_t>(0x00480000u);
            li(c, a1, c.r[sp].w[0] + 480u);
            g.cycles(4);
            { li(c, a0, c.r[a0].w[0] - 26976u); co_await g.invoke(0x0033F980u, 0x0033F4DCu); }
            li(c, v0, 1u);
            g.cycles(3);
            g.write8((c.r[gp].w[0] - 28628u), static_cast<std::uint8_t>(c.r[v0].w[0]));
            co_await g.loop(0x0033F2C0u);
        }
    }
    c.r[v0].sd[0] = static_cast<std::int8_t>(g.read8((c.r[gp].w[0] - 28624u)));
    g.cycles(3);
    if (c.r[v0].d[0] == 0ull) {
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x3F660000u);
        c.r[a3].sd[0] = static_cast<std::int32_t>(0x3F800000u);
        c.r[a2].d[0] = c.r[v0].d[0] | 26214ull;
        c.r[t0].sd[0] = static_cast<std::int32_t>(0x41A00000u);
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x3F330000u);
        saved0 = static_cast<std::uint64_t>(static_cast<std::int32_t>(0x00480000u));
        c.r[a1].d[0] = c.r[v0].d[0] | 13107ull;
        g.write32((c.r[sp].w[0] + 288u), c.r[t0].w[0]);
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x3F4C0000u);
        g.write32((c.r[sp].w[0] + 292u), c.r[a3].w[0]);
        c.r[a0].d[0] = c.r[v0].d[0] | 52429ull;
        g.write32((c.r[sp].w[0] + 296u), c.r[a3].w[0]);
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x3DCC0000u);
        g.write32((c.r[sp].w[0] + 300u), c.r[a3].w[0]);
        c.r[v1].d[0] = c.r[v0].d[0] | 52429ull;
        g.write32((c.r[sp].w[0] + 304u), c.r[a3].w[0]);
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x3F000000u);
        g.write32((c.r[sp].w[0] + 308u), c.r[a3].w[0]);
        g.write32((c.r[sp].w[0] + 312u), c.r[a3].w[0]);
        saved0 = word(static_cast<std::uint32_t>(saved0) - 26912u);
        g.write32((c.r[sp].w[0] + 316u), c.r[a2].w[0]);
        g.write32((c.r[sp].w[0] + 320u), c.r[a2].w[0]);
        g.write32((c.r[sp].w[0] + 324u), c.r[a1].w[0]);
        g.write32((c.r[sp].w[0] + 328u), c.r[a2].w[0]);
        g.write32((c.r[sp].w[0] + 332u), c.r[a2].w[0]);
        g.write32((c.r[sp].w[0] + 336u), c.r[a2].w[0]);
        g.write32((c.r[sp].w[0] + 340u), c.r[a2].w[0]);
        g.write32((c.r[sp].w[0] + 352u), c.r[t0].w[0]);
        g.write32((c.r[sp].w[0] + 416u), c.r[t0].w[0]);
        g.write32((c.r[sp].w[0] + 356u), c.r[a3].w[0]);
        g.write32((c.r[sp].w[0] + 360u), c.r[a3].w[0]);
        g.write32((c.r[sp].w[0] + 364u), c.r[a3].w[0]);
        g.write32((c.r[sp].w[0] + 368u), c.r[a2].w[0]);
        g.write32((c.r[sp].w[0] + 372u), c.r[a2].w[0]);
        g.write32((c.r[sp].w[0] + 376u), c.r[a2].w[0]);
        g.write32((c.r[sp].w[0] + 380u), c.r[a1].w[0]);
        g.write32((c.r[sp].w[0] + 384u), c.r[a1].w[0]);
        g.write32((c.r[sp].w[0] + 388u), c.r[a1].w[0]);
        g.write32((c.r[sp].w[0] + 392u), c.r[a0].w[0]);
        g.write32((c.r[sp].w[0] + 396u), c.r[a0].w[0]);
        g.write32((c.r[sp].w[0] + 400u), c.r[a2].w[0]);
        g.write32((c.r[sp].w[0] + 404u), c.r[a0].w[0]);
        g.write32((c.r[sp].w[0] + 456u), c.r[a0].w[0]);
        g.write32((c.r[sp].w[0] + 420u), c.r[a3].w[0]);
        g.write32((c.r[sp].w[0] + 424u), c.r[a3].w[0]);
        g.write32((c.r[sp].w[0] + 428u), c.r[a3].w[0]);
        g.write32((c.r[sp].w[0] + 432u), c.r[a2].w[0]);
        g.write32((c.r[sp].w[0] + 436u), c.r[a2].w[0]);
        g.write32((c.r[sp].w[0] + 440u), c.r[a2].w[0]);
        g.write32((c.r[sp].w[0] + 444u), c.r[v1].w[0]);
        g.write32((c.r[sp].w[0] + 448u), c.r[v1].w[0]);
        g.write32((c.r[sp].w[0] + 452u), c.r[a1].w[0]);
        g.write32((c.r[sp].w[0] + 468u), c.r[a1].w[0]);
        g.write32((c.r[sp].w[0] + 460u), c.r[v0].w[0]);
        g.write32((c.r[sp].w[0] + 464u), c.r[v0].w[0]);
        g.cycles(55);
        { bool again;
        do {
            g.cycles(2);
            { c.r[a0].d[0] = saved0; co_await g.invoke(0x0033FA00u, 0x0033F5CCu); }
            c.r[v0].sd[0] = static_cast<std::int32_t>(0x00480000u);
            saved0 = word(static_cast<std::uint32_t>(saved0) + 56u);
            li(c, v0, c.r[v0].w[0] - 26744u);
            c.r[v0].d[0] = saved0 < c.r[v0].d[0] ? 1ull : 0ull;
            g.cycles(6);
            again = c.r[v0].d[0] != 0ull;
            if (again) { co_await g.loop(0x0033F5C4u); }
        } while (again); }
        c.r[a0].sd[0] = static_cast<std::int32_t>(0x00480000u);
        li(c, a1, c.r[sp].w[0] + 416u);
        g.cycles(4);
        { li(c, a0, c.r[a0].w[0] - 26912u); co_await g.invoke(0x0033F980u, 0x0033F5F4u); }
        c.r[a0].sd[0] = static_cast<std::int32_t>(0x00480000u);
        li(c, a1, c.r[sp].w[0] + 352u);
        g.cycles(4);
        { li(c, a0, c.r[a0].w[0] - 26856u); co_await g.invoke(0x0033F980u, 0x0033F604u); }
        c.r[a0].sd[0] = static_cast<std::int32_t>(0x00480000u);
        li(c, a1, c.r[sp].w[0] + 288u);
        g.cycles(4);
        { li(c, a0, c.r[a0].w[0] - 26800u); co_await g.invoke(0x0033F980u, 0x0033F614u); }
        li(c, v0, 1u);
        g.cycles(3);
        g.write8((c.r[gp].w[0] - 28624u), static_cast<std::uint8_t>(c.r[v0].w[0]));
        co_await g.loop(0x0033F2CCu);
    }
    c.r[a1].d[0] = saved1 & 65535ull;
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x3F000000u);
    li(c, a0, c.r[a1].w[0] << 3);
    c.r[v1].sd[0] = static_cast<std::int32_t>(0x00480000u);
    c.f[0] = c.r[v0].w[0];
    li(c, a0, c.r[a0].w[0] - c.r[a1].w[0]);
    li(c, v1, c.r[v1].w[0] - 16384u);
    li(c, v0, c.r[a0].w[0] << 2);
    li(c, v0, c.r[v0].w[0] - c.r[a0].w[0]);
    li(c, v0, c.r[v0].w[0] << 3);
    fpu_compare(c, fp::key(fp20) < fp::key(c.f[0]));
    g.cycles(13);
    { const bool t = !(c.fcr31 & kFpuCondition); saved3 = word(c.r[v1].w[0] + c.r[v0].w[0]);
        if (!t) {
            fp20 = fp::ee::mul(c.fcr31, c.f[0], fp20);
            saved1 = static_cast<std::uint64_t>(static_cast<std::int32_t>(0x00480000u));
            saved1 = word(static_cast<std::uint32_t>(saved1) - 27088u);
            g.cycles(5);
            saved0 = saved3;
        } else {
            c.r[v1].sd[0] = static_cast<std::int32_t>(0x40000000u);
            c.r[v0].sd[0] = static_cast<std::int32_t>(0x3F800000u);
            fp1 = c.r[v1].w[0];
            saved0 = static_cast<std::uint64_t>(static_cast<std::int32_t>(0x00480000u));
            c.f[0] = c.r[v0].w[0];
            saved1 = saved3;
            fp1 = fp::ee::mul(c.fcr31, fp1, fp20);
            saved0 = word(static_cast<std::uint32_t>(saved0) - 26912u);
            fp20 = fp::ee::sub(c.fcr31, fp1, c.f[0]);
            g.cycles(9);
        }
    }
    li(c, a0, c.r[sp].w[0] + 224u);
    c.r[a1].d[0] = saved1;
    c.r[a2].d[0] = saved0;
    g.cycles(5);
    { c.f[12] = fp20; co_await g.invoke(0x0033F820u, 0x0033F34Cu); }
    li(c, a0, c.r[sp].w[0] + 160u);
    li(c, a1, static_cast<std::uint32_t>(saved1) + 56u);
    li(c, a2, static_cast<std::uint32_t>(saved0) + 56u);
    g.cycles(5);
    { c.f[12] = fp20; co_await g.invoke(0x0033F820u, 0x0033F360u); }
    li(c, a1, static_cast<std::uint32_t>(saved1) + 112u);
    li(c, a2, static_cast<std::uint32_t>(saved0) + 112u);
    c.f[12] = fp20;
    g.cycles(5);
    { li(c, a0, c.r[sp].w[0] + 96u); co_await g.invoke(0x0033F820u, 0x0033F374u); }
    li(c, a0, c.r[sp].w[0] + 672u);
    li(c, a1, c.r[sp].w[0] + 224u);
    li(c, a2, c.r[sp].w[0] + 160u);
    g.cycles(5);
    { li(c, a3, c.r[sp].w[0] + 96u); co_await g.invoke(0x0033F6C0u, 0x0033F388u); }
    fp2 = g.read32((static_cast<std::uint32_t>(saved3)));
    c.r[a0].d[0] = objeto;
    fp1 = g.read32((static_cast<std::uint32_t>(saved3) + 56u));
    li(c, a1, c.r[sp].w[0] + 672u);
    c.f[0] = g.read32((static_cast<std::uint32_t>(saved3) + 112u));
    g.write32((c.r[sp].w[0] + 672u), fp2);
    g.write32((c.r[sp].w[0] + 728u), fp1);
    g.cycles(9);
    { g.write32((c.r[sp].w[0] + 784u), c.f[0]); co_await g.invoke(0x0033F640u, 0x0033F3ACu); }
    li(c, a0, static_cast<std::uint32_t>(objeto) + 56u);
    g.cycles(3);
    { li(c, a1, c.r[sp].w[0] + 728u); co_await g.invoke(0x0033F640u, 0x0033F3B8u); }
    li(c, a0, static_cast<std::uint32_t>(objeto) + 112u);
    g.cycles(3);
    { li(c, a1, c.r[sp].w[0] + 784u); co_await g.invoke(0x0033F640u, 0x0033F3C4u); }
    g.cycles(2);
    g.cycles(7);
    { co_return c.r[v0].d[0]; }
}

}  // namespace
