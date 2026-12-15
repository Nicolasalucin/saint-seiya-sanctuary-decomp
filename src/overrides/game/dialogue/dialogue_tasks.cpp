// dialogue: funciones limpias que llaman a otras del juego (corrutinas con Guest, como las de core_engine_tasks.cpp). Lo
// incluye overrides.cpp; el despacho (start con el marco del original), is_clean y los retornos en kCleanReturns estan alla.
// Registros: v0, v1 y f0 quedan como en el original. Los argumentos que el original pone antes de llamar se ponen igual; los
// que no toca quedan como los dejo la llamada anterior (o quien llamo). Los destinos sin nombre van por su direccion.
// l43 (2026-12-14, pc2).

namespace {

// FUN_00142A20: llama a text_window_update_00140D50 con los registros como llegaron; devuelve lo que devuelve esa
// llamada.
Task call_text_window_update_142a20(Guest &g) {
    Cpu &c = *g.c;
    g.cycles(4);
    co_await g.invoke(0x00140D50u, 0x00142A30u);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_00142BE0: llama a FUN_0014B9A0 con los registros como llegaron; devuelve lo que devuelve esa llamada.
Task forward_142be0(Guest &g) {
    Cpu &c = *g.c;
    g.cycles(4);
    co_await g.invoke(0x0014B9A0u, 0x00142BF0u);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_00142C80: llama a FUN_0014B8E0 con los registros como llegaron; devuelve lo que devuelve esa llamada.
Task forward_142c80(Guest &g) {
    Cpu &c = *g.c;
    g.cycles(4);
    co_await g.invoke(0x0014B8E0u, 0x00142C90u);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_00142CA0: llama a FUN_0014C610 con los registros como llegaron; devuelve lo que devuelve esa llamada.
Task forward_142ca0(Guest &g) {
    Cpu &c = *g.c;
    g.cycles(4);
    co_await g.invoke(0x0014C610u, 0x00142CB0u);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_0018A670: llama a FUN_00140CE0 con los registros como llegaron; devuelve lo que devuelve esa llamada.
Task forward_18a670(Guest &g) {
    Cpu &c = *g.c;
    g.cycles(4);
    co_await g.invoke(0x00140CE0u, 0x0018A680u);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_0018A720: llama a FUN_00143CA0 con a0 + 16 y el resto de los registros como llegaron; devuelve lo que devuelve
// esa llamada.
Task forward_plus16_18a720(Guest &g) {
    Cpu &c = *g.c;
    g.cycles(4);
    co_await g.invoke(0x00143CA0u, 0x0018A730u, static_cast<std::uint32_t>(g.arg(0)) + 16u);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_0018A740: llama a FUN_00140CE0 con los registros como llegaron; devuelve lo que devuelve esa llamada.
Task forward_18a740(Guest &g) {
    Cpu &c = *g.c;
    g.cycles(4);
    co_await g.invoke(0x00140CE0u, 0x0018A750u);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_0018A800: llama a FUN_00143CA0 con a0 + 16 y el resto de los registros como llegaron; devuelve lo que devuelve
// esa llamada.
Task forward_plus16_18a800(Guest &g) {
    Cpu &c = *g.c;
    g.cycles(4);
    co_await g.invoke(0x00143CA0u, 0x0018A810u, static_cast<std::uint32_t>(g.arg(0)) + 16u);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_0018A820: llama a FUN_00140CE0 con los registros como llegaron; devuelve lo que devuelve esa llamada.
Task forward_18a820(Guest &g) {
    Cpu &c = *g.c;
    g.cycles(4);
    co_await g.invoke(0x00140CE0u, 0x0018A830u);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_0015B510: lee la palabra +20 de a0 (queda en v0) y llama a FUN_0031E220 con esa palabra + 160 en a0 y el resto de
// los registros como llegaron; devuelve lo que devuelve esa llamada.
Task forward_field20_15b510(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t field = g.read32(static_cast<std::uint32_t>(g.arg(0)) + 20u);
    li(c, v0, field);
    g.cycles(5);
    co_await g.invoke(0x0031E220u, 0x0015B524u, field + 160u);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// scene_command_12_clear_text_001C35E0: llama a FUN_001BB7B0 con los registros como llegaron y devuelve 0.
Task scene_command_12_clear_text_001C35E0(Guest &g) {
    g.cycles(4);
    co_await g.invoke(0x001BB7B0u, 0x001C35F0u);
    g.cycles(4);
    co_return 0u;
}

}  // namespace
